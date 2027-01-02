// legogame/techno.cpp: ported from saga-pc.
#include <new>
#include "legoapi/props/objects/techno.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "legoapi/world/level.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

struct TechnoConfig {
    u8 pad0[0xe - 0x0];
    u8 flags;     // 0x0e
    i8 movement;  // 0x0f
    i8 plat_type; // 0x10
    u8 pad11[0x90 - 0x11];
    char *sfx_name_90;
    char *sfx_name_94;
    i16 sfx_98;
    i16 sfx_9a;
};

extern char *g_unk00933234;
extern "C" i32 GetSfxId(char *name);

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 techno_gizmotype_id = -1;
}

f32 Unk_InlineUser_00598ec0(f32 f) {
    return NuFabs(f);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_00598ee0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

u8 Technos_CheckConfigFlags(u8 flags) {
    if (g_unk00933234 != NULL) {
        return ((TechnoConfig *)g_unk00933234)->flags & flags;
    }
    return 0;
}

void Technos_SetConfig(TechnoConfig *config) {
    if (config != NULL) {
        g_unk00933234 = (char *)config;
        ((TechnoConfig *)g_unk00933234)->sfx_98 =
            ((TechnoConfig *)g_unk00933234)->sfx_name_90 != NULL ? GetSfxId(((TechnoConfig *)g_unk00933234)->sfx_name_90) : -1;
        ((TechnoConfig *)g_unk00933234)->sfx_9a =
            ((TechnoConfig *)g_unk00933234)->sfx_name_94 != NULL ? GetSfxId(((TechnoConfig *)g_unk00933234)->sfx_name_94) : -1;
    }
}

f32 Unk_InlineUser_00598f80(i32 angle) {
    return NuCosApprox(angle);
}

TECHNO *Technos_FindControllingTechno(GAMEOBJECT *object) {
    TECHNO *techno;
    i32 i;
    i32 count;
    if (object == NULL) {
        return NULL;
    }
    count = WORLD->techno_count;
    for (i = 0; i < count; ++i) {
        techno = &WORLD->technos[i];
        if (techno->target_mode == TECHNO_TARGET_CHARACTER && techno->controlled_object == object) {
            return techno;
        }
    }
    return NULL;
}

typedef struct TECHNOTYPE {
    char *name;
    i32 i04;
    i32 i08;
    i32 i0c;
    char b15;
} TECHNOTYPE;

struct TechnoTarget_s {
    u8 gap0[0x7f - 0x0];
    u8 target_mode;
    u8 pad80[0x88 - 0x80];
    char target_name[0x20];
    u8 special[0xc];
    void *controlled;
};
struct AISYS_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct TechnoWorld_s {
    u8 gap0[0x140 - 0x0];
    nugscn_s *scene;
    u8 gap144[0x2ad8 - 0x144];
    GIZMOSYS *gizmo_sys;
    u8 pad2adc[0x2bc4 - 0x2adc];
    AISYS_s *ai_sys;
};

void Unk_00598eb0(char *name);

// from lb1 gameapi/unk_005a63c0.cpp
void *Technos_FindTgt(TechnoTarget_s *techno) {
    void *target;
    if (techno == 0) {
        return 0;
    }
    if (techno->controlled != 0) {
        return techno->controlled;
    }
    switch (techno->target_mode) {
        case 1:
            techno->controlled = GetNamedGameObject(((TechnoWorld_s *)WORLD)->ai_sys, techno->target_name);
            if (techno->controlled == 0) {
                techno->target_mode = 0;
                Unk_00598eb0(techno->target_name);
                return 0;
            }
            return techno->controlled;
        case 2:
            techno->controlled = techno->special;
            if (NuSpecialFind((NUGSCN *)((TechnoWorld_s *)WORLD)->scene, (nuhspecial_s *)techno->special, techno->target_name, 0) == 0) {
                techno->controlled = 0;
                techno->target_mode = 0;
                Unk_00598eb0(techno->target_name);
                return 0;
            }
            return techno->controlled;
        case 3:
            techno->controlled = GizmoFindByName(((TechnoWorld_s *)WORLD)->gizmo_sys, -1, techno->target_name);
            if (techno->controlled == 0) {
                techno->target_mode = 0;
                Unk_00598eb0(techno->target_name);
                return 0;
            }
            return techno->controlled;
        case 0:
            target = GetNamedGameObject(((TechnoWorld_s *)WORLD)->ai_sys, techno->target_name);
            if (target == 0) {
                target = GizmoFindByName(((TechnoWorld_s *)WORLD)->gizmo_sys, -1, techno->target_name);
                if (target == 0) {
                    if (NuSpecialFind((NUGSCN *)((TechnoWorld_s *)WORLD)->scene, (nuhspecial_s *)techno->special, techno->target_name, 0) ==
                        0) {
                        techno->target_mode = 0;
                        techno->controlled = 0;
                        return 0;
                    }
                    techno->controlled = techno->special;
                    techno->target_mode = 2;
                    return techno->special;
                }
                techno->controlled = target;
                techno->target_mode = 3;
                return target;
            }
            techno->controlled = target;
            techno->target_mode = 1;
            return target;
        default:
            techno->target_mode = 0;
            Unk_00598eb0(0);
            return 0;
    }
}

extern i32 obstacle_gizmotype_id;
extern u32 g_unk00933130;
extern u32 g_unk0093312c;
extern i32 g_unk009369a0;
extern f32 FRAMETIME;
extern f32 g_unk00a927f0[];
f32 SeekLinearF(f32 current, f32 target, f32 step);
void GizObstacle_SetTechnoControlled(GIZOBSTACLE *obstacle, f32 control);
void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 current, i32 a);
extern GAMECAMERA *GameCam;

extern char *g_unk00933234;

// from lb1 gameapi/unk_005a63c0.cpp
// Per-frame update of a techno's analogue control value (t+0x74) from the
// controlling object's pad.
void FUN_00599240(char *t, char *o) {
    *(f32 *)(t + 0x74) = 0.0f;
    i32 linked = 0;
    i32 hold = 0;
    if (o != 0) {
        if ((o[0x1fc] & 0x80) == 0 && o[0x1384] == 2) {
            *(f32 *)(t + 0x74) = 1.0f;
        } else {
            i32 **gizmo = *(i32 ***)(t + 0xb4);
            if (gizmo != 0 && t[0x7f] == 3 && ((u8 *)gizmo)[6] == obstacle_gizmotype_id) {
                char *g = *(char **)gizmo;
                linked = *(i32 *)(*(char **)(g + 0x34) + 0x18);
                if ((t[0x80] & 1) == 0 && g[0xc0] == 4) {
                    hold = 1;
                }
            }
            switch (*(u8 *)(t + 0x7e)) {
                case 0: {
                    u32 b = g_unk00933130;
                    u32 m = *(u32 *)(*(char **)(o + 0x1114) + 4) & (g_unk0093312c | b);
                    if (m == b) {
                        *(f32 *)(t + 0x74) = 1.0f;
                    } else if (m == g_unk0093312c) {
                        *(f32 *)(t + 0x74) = -1.0f;
                        if ((t[0x80] & 1) == 0) {
                            Hint_SetComplete(g_unk009369a0);
                        }
                    } else if (hold && linked != 0) {
                        *(f32 *)(t + 0x74) = -1.0f;
                        t[0x87] |= 0x20;
                    }
                    break;
                }
                case 1:
                    *(f32 *)(t + 0x74) = (*(char **)(o + 0x1114))[0x5a] & 8 ? 1.0f : 0.0f;
                    break;
                case 2:
                    if ((*(u8 *)(g_unk00933234 + 0xe) & 0x10) != 0) {
                        u32 m = *(u32 *)(*(char **)(o + 0x1114) + 4) & (g_unk0093312c | g_unk00933130);
                        if (m == g_unk00933130) {
                            *(f32 *)(t + 0x74) = 1.0f;
                        } else if (m == g_unk0093312c) {
                            *(f32 *)(t + 0x74) = -1.0f;
                            if ((t[0x80] & 1) == 0) {
                                Hint_SetComplete(g_unk009369a0);
                            }
                        }
                    }
                    if (*(f32 *)(t + 0x74) == 0.0f) {
                        f32 a = *(f32 *)(*(char **)(o + 0x1114) + 0x3c);
                        *(f32 *)(t + 0x74) = a;
                        if (a == 0.0f && hold && linked != 0) {
                            t[0x87] |= 0x20;
                            *(f32 *)(t + 0x74) = -1.0f;
                        }
                        if ((*(u32 *)(o + 0x9cc) & 0x400000) != 0) {
                            *(f32 *)(t + 0x74) = -*(f32 *)(t + 0x74);
                        }
                    }
                    break;
                case 3:
                    *(f32 *)(t + 0x74) = *(f32 *)(*(char **)(o + 0x1114) + 0x30);
                    break;
                case 4:
                    *(f32 *)(t + 0x74) = *(f32 *)(*(char **)(o + 0x1114) + 0x2c);
                    break;
            }
        }
    }
    if ((t[0x80] & 1) != 0 && *(f32 *)(t + 0x74) < 0.0f) {
        *(f32 *)(t + 0x74) = 0.0f;
    }
    if (*(char **)(t + 0xb4) == 0) {
        Technos_FindTgt((TechnoTarget_s *)t);
    }
    if (t[0x7f] == 3 && (*(u8 *)(*(char **)(t + 0xb4) + 6)) == obstacle_gizmotype_id) {
        char *g = **(char ***)(t + 0xb4);
        if (t[0x7e] == 2 && o != 0 && (o[0x24c] == 0 || o[0x24c] == 1)) {
            f32 step;
            if (((*(u8 *)(g_unk00933234 + 0xe) & 0x10) != 0 &&
                 (*(u32 *)(*(char **)(o + 0x1114) + 4) & (g_unk0093312c | g_unk00933130)) != 0) ||
                *(f32 *)(*(char **)(o + 0x1114) + 0x3c) != 0.0f) {
                step = FRAMETIME * 3.0;
            } else {
                step = FRAMETIME + FRAMETIME;
            }
            g_unk00a927f0[o[0x24c]] = SeekLinearF(g_unk00a927f0[o[0x24c]], *(f32 *)(t + 0x74), step);
            GizObstacle_SetTechnoControlled((GIZOBSTACLE *)g, g_unk00a927f0[o[0x24c]]);
        } else {
            GizObstacle_SetTechnoControlled((GIZOBSTACLE *)g, *(f32 *)(t + 0x74));
        }
        if (g[0xc0] != 4 && o != 0 && *(i32 *)(*(char **)(g + 0x34) + 0x18) == 2) {
            o[0x9c5] = -1;
            if (*(f32 *)(t + 0x6c) > 0.0f) {
                GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
            }
            if ((t[0x80] & 8) != 0) {
                t[0x87] &= 0xfe;
            }
        }
    }
}

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *data, i32 size);
extern "C" void EdFileReadNuVec(NUVEC *vector);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 NuStrCpy(char *dst, const char *src);

// Reads the level's technos.
i32 Technos_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    i32 loaded;
    if (world->techno_count == 0) {
        i32 version = EdFileReadInt();
        world->techno_count = EdFileReadInt();
        for (i32 i = 0; i < world->techno_count; i++) {
            EdFileRead(world->technos[i].unknown_0010 + 0x30, 0x10);
            EdFileReadNuVec(&world->technos[i].position);
            world->technos[i].s78 = EdFileReadShort();
            if (version >= 2) {
                world->technos[i].target_mode = EdFileReadChar();
                EdFileRead(world->technos[i].unknown_0098, EdFileReadInt());
                NuStrCpy(world->technos[i].target_name, (char *)world->technos[i].unknown_0098);
                if (version >= 3) {
                    world->technos[i].movement = EdFileReadChar();
                    if (version < 6) {
                        if (world->technos[i].movement & TECHNO_MOVE_WAGGLE) {
                            world->technos[i].movement = 1;
                        } else if (world->technos[i].movement & TECHNO_MOVE_SPIN) {
                            world->technos[i].movement = 2;
                        } else if (world->technos[i].movement & TECHNO_MOVE_VERTICAL) {
                            world->technos[i].movement = 3;
                        } else if (world->technos[i].movement & TECHNO_MOVE_HORIZONTAL) {
                            world->technos[i].movement = 4;
                        }
                    }
                } else {
                    world->technos[i].movement = 1;
                }
            }
            if (version >= 4) {
                world->technos[i].scale = EdFileReadFloat();
            } else {
                world->technos[i].scale = 1.0f;
            }
            if (version >= 5) {
                world->technos[i].output = EdFileReadInt();
            } else {
                world->technos[i].output = 0;
            }
            if (((TechnoConfig *)g_unk00933234)->movement != -1) {
                world->technos[i].movement = ((TechnoConfig *)g_unk00933234)->movement;
            }
        }
        loaded = 1;
    } else {
        loaded = 0;
    }
    return loaded;
}

extern "C" i16 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 plat, i32 rotate);

// from lb1 batman/unk_005b9e10.cpp
void Technos_InitTerrain(WORLDINFO_s *world) {
    if (world->technos == NULL || g_unk00933234 == NULL || ((TechnoConfig *)g_unk00933234)->plat_type == -1) {
        return;
    }
    for (i32 i = 0; i < world->techno_count; i++) {
        world->technos[i].inst = NewPlatPickupInst(&world->technos[i], ((TechnoConfig *)g_unk00933234)->plat_type);
        PlatInstRotate(world->technos[i].inst, 1);
    }
}

// from lb1 gameapi/unk_005a63c0.cpp
void *Technos_ReserveBufferSpace(WORLDINFO_s *world) {
    world->technos = NULL;
    world->techno_count = 0;
    if (world->current_level->max_technos > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 0xf) & ~0xfu;
        world->technos = (TECHNO *)world->giz_buffer.addr;
        world->giz_buffer.addr += world->current_level->max_technos * sizeof(TECHNO);
    }
    return world->technos;
}

// from lb1 gameapi/unk_005a63c0.cpp
void Techno_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((TECHNO *)gizmo->object)->active = active != 0;
    }
}

void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern "C" f32 _real;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
int qrand(void);
extern "C" i32 NuStrCpy(char *dst, const char *src);

// from lb1 gameapi/unk_005a63a0.cpp
static void FUN_00599840(TECHNO *t) {
    t->ground_position = *(nuvec_s *)g_unk00933234;
    NuVecRotateY(&t->ground_position, &t->ground_position, (u16)t->s78);
    NuVecAdd(&t->ground_position, &t->ground_position, &t->position);
    NewTerrPlatformsOff();
    f32 h = GameShadow(NULL, &t->ground_position, 5.0f, -1);
    t->ground_position.y = h;
    if (h != 2000000.0f) {
        t->ground_position.y = h + 0.005f;
        FindAnglesZX(&ShadNorm, &t->s7a, &t->s7c);
    }
    t->ground_offset = 0.0f;
    t->active = 1;
    t->visible = 1;
    t->used_this_frame = 0;
    t->done = (t->output & 2) == 0;
    (*(u16 *)&t->unknown_0084) = qrand();
    NuStrCpy(t->target_name, (*(char(*)[28]) & t->unknown_0098));
    (*(f32 *)&t->unknown_00b8) = 0.0f;
    t->fc0 = 0.0f;
    NuMtxSetRotationY((numtx_s *)t, (u16)t->s78);
    NuMtxTranslate((numtx_s *)t, &t->position);
}

extern "C" i32 DeletePlatinst(i32 index);

// from lb1 gameapi/unk_005a63a0.cpp
void Techno_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    TECHNO *t = (TECHNO *)gizmo->object;
    i32 was_visible = t->visible;
    t->visible = visible != 0;
    if (g_unk00933234 != NULL && ((TechnoConfig *)g_unk00933234)->plat_type != -1) {
        if (t->visible && !was_visible) {
            t->inst = NewPlatPickupInst(t, ((TechnoConfig *)g_unk00933234)->plat_type);
            PlatInstRotate(t->inst, 1);
        } else if (!t->visible && was_visible) {
            DeletePlatinst(t->inst);
            t->inst = -1;
        }
    }
}

// from lb1 gameapi/unk_005a63a0.cpp
void Technos_Reset(WORLDINFO_s *world, i32 unused, u32 *mask) {
    if (world) {
        TECHNO *t = ((struct techno_s *)world->technos);
        if (t) {
            for (i32 i = 0; i < world->techno_count; i++, t++) {
                FUN_00599840(t);
                if (mask && i < 0x20) {
                    u32 bit = 1 << (i & 0x1f);
                    i32 w = i / 32;
                    t->visible = (mask[w + 1] & bit) != 0;
                    t->active = (mask[w] & bit) != 0;
                    i32 d = ((t->output & 2) && !(mask[w + 2] & bit)) ? 0 : 1;
                    t->done = d;
                }
            }
        }
    }
}

struct TechnoPlayerView {
    u8 pad0[0x112c];

    struct {
        u8 pad0[0xc];
        u8 flags;   // 0x0c
    } *pad_gamepad; // 0x112c
};

i32 FUN_00599af0(struct GameObject_s *object) {
    if (!(((TechnoConfig *)g_unk00933234)->flags & 2) ||
        ((TechnoPlayerView *)object)->pad_gamepad != NULL && (((TechnoPlayerView *)object)->pad_gamepad->flags & 0x20)) {
        return 1;
    }
    return 0;
}

extern "C" TECHNO *Techno_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance) {
    TECHNO *nearest = NULL;
    TECHNO *techno = world->technos;
    f32 nearest_distance = 1000000000.0f;
    f32 candidate_distance;
    i32 index;
    for (index = 0; index < world->techno_count; ++index, ++techno) {
        if (object != NULL) {
            if (!techno->visible || !techno->active || techno->ground_position.y == 2000000.0f) {
                continue;
            }
            candidate_distance = NuVecDistSqr(position, &techno->ground_position, NULL);
        } else {
            candidate_distance = NuVecDistSqr(position, &techno->position, NULL);
        }
        if (candidate_distance < nearest_distance) {
            nearest_distance = candidate_distance;
            nearest = techno;
        }
    }
    if (distance != NULL) {
        *distance = nearest_distance;
    }
    return nearest;
}
