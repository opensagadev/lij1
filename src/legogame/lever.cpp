// legogame/lever.cpp: ported from lb1.
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"

#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

f32 g_unk009337c4 = 0.1441f;
i32 g_unk009337cc = -1;

typedef struct LEVER_s {
    u8 pad0[0x40 - 0x0];
    nuvec_s v40;     // 0x40
    nuvec_s v4c;     // 0x4c
    char name[0x10]; // 0x58
    nuvec_s pos68;   // 0x68
    f32 f74;         // 0x74
    f32 pull;        // 0x78
    f32 f7c;         // 0x7c
    f32 f80;         // 0x80
    f32 f84;         // 0x84
    u16 rot_y;       // 0x88
    u16 colour;      // 0x8a
    i16 plat;        // 0x8c, -1 = none
    u16 s8e;         // 0x8e
    u16 s90;         // 0x90
    u16 s92;         // 0x92

    union {
        struct {
            u16 b0 : 1;
            u16 being_pulled : 1;
            u16 goodie : 1;
            u16 baddie : 1;
            u16 visible : 1;
            u16 b5 : 1;
            u16 b6 : 1;
            u16 active : 1;
            u16 b8 : 1;
            u16 b9 : 1;
            u16 b10 : 1;
            u16 b11 : 1;
            u16 b12 : 1;
            u16 b13 : 1;
        };

        u16 state;
    };

    char colour_code; // 0x96
    u8 pad97[0xa0 - 0x97];
    nuhspecial_s special; // 0xa0
    f32 fac;              // 0xac
} LEVER;

extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

i32 Levers_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    char name[0x100];
    if (world->lever_count == 0) {
        i32 version = EdFileReadInt();
        world->lever_count = EdFileReadInt();
        for (i32 i = 0; i < world->lever_count; i++) {
            EdFileRead(world->levers[i].name, 0x10);
            EdFileReadNuVec(&world->levers[i].pos68);
            world->levers[i].rot_y = EdFileReadShort();
            world->levers[i].colour_code = EdFileReadChar();
            if (version >= 2) {
                world->levers[i].b5 = EdFileReadChar() & 1;
            }
            if (version >= 3) {
                world->levers[i].f80 = EdFileReadFloat();
            } else {
                world->levers[i].f80 = 2.0f;
            }
            if (version >= 4) {
                world->levers[i].b8 = EdFileReadChar() & 1;
            } else {
                world->levers[i].b8 = 0;
            }
            if (version >= 5) {
                EdFileReadNuVec(&world->levers[i].v4c);
                world->levers[i].f84 = EdFileReadFloat();
            } else {
                world->levers[i].v4c.x = world->levers[i].v4c.y = 0.0f;
                world->levers[i].v4c.z = -g_unk009337c4;
                world->levers[i].f84 = 1.0f;
            }
            if (version >= 6) {
                world->levers[i].b9 = EdFileReadChar() & 1;
            } else {
                world->levers[i].b9 = 0;
            }
            if (version >= 7) {
                i32 len = EdFileReadChar();
                if (len != 0) {
                    memset(name, 0, sizeof(name));
                    EdFileRead(name, len);
                    NuSpecialFind(world->scn140, &world->levers[i].special, name, 0);
                    if (!NuSpecialExistsFn(&world->levers[i].special)) {
                        memset(&world->levers[i].special, 0, sizeof(nuhspecial_s));
                    }
                }
            }
            if (version >= 8) {
                world->levers[i].b13 = EdFileReadChar() & 1;
            } else {
                world->levers[i].b13 = 0;
            }
            world->levers[i].plat = -1;
        }
        return 1;
    }
    return 0;
}

// from lb1 legogame/unk_005b9e30.cpp
void Levers_InitTerrain(WORLDINFO_s *world) {
    if (world->levers == NULL || g_unk009337cc == -1) {
        return;
    }
    for (i32 i = 0; i < world->lever_count; i++) {
        world->levers[i].plat = NewPlatPickupInst(&world->levers[i], g_unk009337cc);
        PlatInstRotate(world->levers[i].plat, 1);
    }
}

// from lb1 legogame/unk_005b9e30.cpp
void *Levers_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->levers = NULL;
    world->lever_count = 0;
    if (world->current_level->max_levers > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->levers = (LEVER *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_levers * sizeof(LEVER);
    }
    return world->levers;
}

extern i32 g_unk00933cbc;

// from lb1 batman/unk_005b9e10.cpp
void Lever_Release(GameObject_s *obj) {
    if (obj->b9db == g_unk00933cbc && obj->techno != NULL && !((LEVER *)obj->techno)->being_pulled) {
        ((LEVER *)obj->techno)->b0 = 0;
    }
}

extern "C" void DeletePlatinst(i32 index);

void Lever_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL && gizmo->object != NULL) {
        LEVER *lever = (LEVER *)gizmo->object;
        i32 was_visible = lever->visible;
        lever->visible = visible != 0;
        if (g_unk009337cc != -1) {
            if (lever->visible && !was_visible) {
                lever->plat = NewPlatPickupInst(lever, g_unk009337cc);
                PlatInstRotate(lever->plat, 1);
            } else if (!lever->visible && was_visible) {
                DeletePlatinst(lever->plat);
                lever->plat = -1;
            }
        }
    }
}

extern i32 g_unk0096055c;

typedef struct ZIPUP_s {
    numtx_s lower_mtx;             // 0x00
    numtx_s upper_mtx;             // 0x40
    char name[0x10];               // 0x80
    nuvec_s lower_position;        // 0x90
    nuvec_s hook_origin;           // 0x9c
    nuvec_s upper_position;        // 0xa8
    u16 hook_x_rotation;           // 0xb4
    u16 hook_y_rotation;           // 0xb6
    nuvec_s hook_position;         // 0xb8
    nuvec_s rider_start_offset;    // 0xc4
    nuvec_s rider_target_position; // 0xd0
    GameObject_s *occupant;        // 0xdc
    u16 pitch_adjustment;          // 0xe0
    u16 direction;                 // 0xe2
    u16 facing_angle;              // 0xe4
    u8 pade6[0xe8 - 0xe6];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0xe8 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0xe8 bit 6
    u16 visible : 1; // 0xe8 bit 7
    u16 in_use : 1;  // 0xe8 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0xe8 bit 10
    u8 pade9[0xec - 0xea];
    f32 lower_ground_height; // 0xec
    f32 upper_ground_height; // 0xf0
    u16 lower_x_rotation;    // 0xf4
    u16 upper_x_rotation;    // 0xf6
    u16 lower_z_rotation;    // 0xf8
    u16 upper_z_rotation;    // 0xfa
    i16 lower_sfx;           // 0xfc
    i16 upper_sfx;           // 0xfe
    u8 lower_b100;           // 0x100
    u8 upper_b101;           // 0x101
    u8 pad102[0x104 - 0x102];
} ZIPUP;

struct ZipUpUse_005ab230 {
    u8 pad0[0x94];
    u16 in_use : 1; // 0x94 bit 0
    u16 keep : 1;   // 0x94 bit 1
};

i32 Lever_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL && gizmo->object != NULL) {
        LEVER *lever = (LEVER *)gizmo->object;
        if (query & 1) {
            if (lever->active) {
                return value;
            }
            return value == 0;
        }
        lever->active = value == 0;
    }
    return 1;
}

extern "C" void Lever_GetAbsTargetPos(LEVER *lever, nuvec_s *out) {
    if (lever != NULL && out != NULL) {
        nuvec_s t = lever->v40;
        t.y += 0.005f;
        *out = t;
    }
}
struct nuvec_s;

char *Lever_OutputName = "Down";

typedef struct LEVERPROGRESS_s {
    u32 down[1];    // 0x00
    u32 active[1];  // 0x04
    u32 visible[1]; // 0x08
} LEVERPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" void PlatOnOff(i32 index, i32 enabled);
extern i32 g_unk00936224[9]; // lever colour ids: y o r b g p w u l

static void Lever_SetColour(LEVER *lever) {
    if (lever->colour_code == 'r') {
        lever->colour = g_unk00936224[2];
    } else if (lever->colour_code == 'o') {
        lever->colour = g_unk00936224[1];
    } else if (lever->colour_code == 'y') {
        lever->colour = g_unk00936224[0];
    } else if (lever->colour_code == 'b') {
        lever->colour = g_unk00936224[3];
    } else if (lever->colour_code == 'g') {
        lever->colour = g_unk00936224[4];
    } else if (lever->colour_code == 'p') {
        lever->colour = g_unk00936224[5];
    } else if (lever->colour_code == 'w') {
        lever->colour = g_unk00936224[6];
    } else if (lever->colour_code == 'u') {
        lever->colour = g_unk00936224[7];
    } else if (lever->colour_code == 'l') {
        lever->colour = g_unk00936224[8];
    }
}

extern f32 g_unk009337c4;
extern i32 g_unk009337cc;
extern "C" void DeletePlatinst(i32 index);
extern "C" void PlatInstRotate(i32 index, i32 rotate);

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

i32 Levers_Load(void *world_ptr, void *unused);

void *Levers_ReserveBufferSpace(void *world_ptr);

void Lever_SetVisibility(GIZMO *gizmo, i32 visible);

i32 Lever_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

// from lb1 batman/unk_005b9e10.cpp
LEVER *Lever_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj, f32 *out) {
    LEVER *nearest = NULL;
    f32 d;
    LEVER *lever = world->levers;
    f32 best = 1000000000.0f;
    for (i32 i = 0; i < world->lever_count; i++, lever++) {
        if (obj != NULL) {
            if (!lever->active || !lever->visible || (lever->state & 3) || lever->pull != 0.0f || lever->v40.y == 2000000.0) {
                continue;
            }
            nuvec_s t;
            Lever_GetAbsTargetPos(lever, &t);
            d = NuVecDistSqr(pos, &t, NULL);
        } else {
            d = NuVecDistSqr(pos, &lever->pos68, NULL);
        }
        if (d < best) {
            best = d;
            nearest = lever;
        }
    }
    if (out != NULL) {
        *out = best;
    }
    return nearest;
}

extern i32 g_unk00936218; // lever animated special ids
extern i32 g_unk0093621c;
extern i32 g_unk00936220; // base
extern i32 g_unk00936248; // ready
extern i32 g_unk0093624c; // complete
extern i32 g_unk00936250; // incomplete
extern i32 g_unk00939944; // debris type
extern "C" f32 FRAMETIME;
extern "C" i32 editor_active;

extern "C" void EnableShadowMapRendering(i32 enable);

extern "C" void ResetShadowMapRendering(void);

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

f32 Unk_AnimEndFrame006e3390(void *anim);

extern "C" void EvalAnim(nuhspecial_s *sp, f32 frame, numtx_s *m, i32 a);

extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);

extern "C" i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
struct APIDEBRISSYS_s;
struct nuvec_s;

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *pos, u16 rx, u16 rz, f32 scale, f32 alpha, i32 a, i32 b);

void Levers_Draw(void *world_ptr, void *unused, f32 dt) {
    static i32 anim_ids[2] = {g_unk00936218, g_unk0093621c};
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    nuhspecial_s *special[2];
    nuinstanim_s *ia[2];
    f32 frames[2];
    numtx_s mtx_a;
    numtx_s mtx_b;
    numtx_s mtx_c;
    numtx_s mtx_d;
    nuvec_s pos;
    i32 i;

    if (!world->lev_objs[anim_ids[0]].active) {
        return;
    }
    LEVER *lever = world->levers;
    if (lever == NULL) {
        return;
    }

    NuFmod(GameTimer.time_elapsed, 5.0f);
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    f32 ready_alpha = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0f)) * 0.15f + 0.85f;

    EnableShadowMapRendering(0);

    for (i = 0; i < 2; i++) {
        frames[i] = 0.0f;
        if (world->lev_objs[anim_ids[i]].active) {
            special[i] = &world->lev_objs[anim_ids[i]].special;
            ia[i] = NuSpecialGetInstAnim(special[i]);
            if (special[i] != NULL && ia[i] != NULL) {
                frames[i] = Unk_AnimEndFrame006e3390(special[i]->scene->instance_animation_data[ia[i]->anim_ix]);
            }
        } else {
            special[i] = NULL;
            ia[i] = NULL;
        }
    }

    for (i = 0; i < world->lever_count; i++, lever++) {
        if (editor_active == 0) {
            if (NuSpecialExistsFn(&lever->special)) {
                if (!NuSpecialGetVisibilityFn(&lever->special)) {
                    continue;
                }
            } else if (!(lever->state & 0x10)) {
                continue;
            }
        }

        if (special[0] != NULL) {
            if (ia[0] != NULL) {
                f32 frame;
                if (lever->pull > 0.0f) {
                    if (lever->f7c > 0.0f) {
                        frame = 17.0f;
                    } else {
                        frame = lever->pull;
                    }
                } else {
                    frame = 0.0f;
                    if (lever->active && !(lever->state & 3)) {
                        if (lever->f74 > 0.0f) {
                            lever->f74 -= FRAMETIME;
                            if (lever->f74 < 0.0f) {
                                lever->f74 = 0.0f;
                            } else {
                                f32 wave = NuFabs(NuCosApprox(-(i32)(-32768.0f * (lever->f74 / 0.15f))));
                                frame = (1.0f - wave) * 1.5f + 1.0f;
                            }
                        } else if (qrand() < 0x800) {
                            lever->f74 = 0.15f;
                        }
                    }
                }
                EvalAnim(special[0], frame, &mtx_a, 0);
                NuMtxMulVU0(&mtx_a, &mtx_a, (numtx_s *)lever);
                NuSpecialDrawAt(special[0], &mtx_a);
                if (special[1] != NULL && ia[1] != NULL) {
                    nuvec_s v;
                    v.x = v.y = 0.0f;
                    v.z = 0.1143f;
                    EvalAnim(special[1], frame, &mtx_b, 0);
                    NuMtxTranslate(&mtx_b, &v);
                    NuMtxMulVU0(&mtx_b, &mtx_b, (numtx_s *)lever);
                    NuSpecialDrawAt(special[1], &mtx_b);
                }
            } else {
                NuMtxSetRotationX(&mtx_a, lever->s8e);
                NuMtxRotateY(&mtx_a, lever->rot_y);
                NuMtxTranslate(&mtx_a, &lever->pos68);
                NuSpecialDrawAt(special[0], &mtx_a);
            }
        }

        mtx_c = mtx_a;
        NuMtxSetRotationY(&mtx_d, lever->rot_y);
        NuMtxTranslate(&mtx_d, &lever->pos68);

        if (world->lev_objs[(i16)lever->colour].active) {
            NuSpecialDrawAt(&world->lev_objs[(i16)lever->colour].special, &mtx_a);
        }

        if (world->lev_objs[g_unk00936220].active && !lever->b8) {
            NuSpecialDrawAt(&world->lev_objs[g_unk00936220].special, (numtx_s *)lever);
        }

        i32 status;
        if (lever->active) {
            status = g_unk0093624c;
            if (!(lever->pull >= 0.6f)) {
                status = g_unk00936250;
            }
            if (!(lever->state & 3) && lever->pull == 0.0f) {
                if (world->lev_objs[g_unk00936248].active) {
                    NuSpecialDrawAtAlpha(&world->lev_objs[g_unk00936248].special, &mtx_c, ready_alpha);
                }
            }
        } else {
            status = g_unk00936250;
            if (lever->pull == 0.0f && ParticlesPerSecond(0.5f, FRAMETIME) > 0) {
                AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, g_unk00939944, &lever->pos68);
            }
        }

        if (world->lev_objs[status].active && !lever->b8) {
            NuSpecialDrawAt(&world->lev_objs[status].special, &mtx_d);
        }

        if (lever->fac > 0.0f) {
            nuvec_s raised = lever->v40;
            raised.y += 0.005f;
            pos = raised;
            FloorTarget_Draw(world, &pos, lever->s90, lever->s92, lever->fac, 1.0f, -1, -1);
        }
    }

    ResetShadowMapRendering();
}

i32 Levers_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_levers;
    }
    return 0;
}

void Levers_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->lever_count; i++) {
        if (NuStrLen(world->levers[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->levers[i]);
        }
    }
}

char *Lever_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((LEVER *)gizmo->object)->name : NULL;
}

i32 Lever_FullyPulledDown(LEVER *lever) {
    if (lever->visible && lever->being_pulled && lever->pull >= 0.6f) {
        return 1;
    }
    return 0;
}

i32 Lever_BeingPulled(LEVER *lever) {
    return lever->being_pulled;
}

i32 Lever_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    LEVER *lever = (LEVER *)gizmo->object;
    if ((lever->active && lever->visible) || b != 0) {
        switch (output) {
            case 0:
                if (Lever_FullyPulledDown(lever)) {
                    return 1;
                }
                break;
            case 1:
                if (lever->goodie && Lever_FullyPulledDown(lever)) {
                    return 1;
                }
                break;
            case 2:
                if (lever->baddie && Lever_FullyPulledDown(lever)) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

char *Lever_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return Lever_OutputName;
        case 1:
            return "Down(Goodie)";
        case 2:
            return "Down(Baddie)";
    }
    return NULL;
}

i32 Lever_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

void *Levers_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(LEVERPROGRESS));
}

void Levers_ClearProgress(void *world, void *progress_ptr) {
    LEVERPROGRESS *progress = (LEVERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->down[0] = 0;
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

static void Lever_NewPos(LEVER *lever, nuvec_s *pos) {
    nuvec_s p;
    lever->pos68 = *pos;
    lever->v40.x = lever->v40.y = 0.0f;
    lever->v40.z = g_unk009337c4;
    NuVecRotateY(&lever->v40, &lever->v40, lever->rot_y + 0x8000);
    NuVecAdd(&lever->v40, &lever->v40, &lever->pos68);
    Lever_GetAbsTargetPos(lever, &p);
    p.y = lever->pos68.y;
    lever->v40.y = GameShadow(NULL, &lever->v40, 0.2f, -1);
    lever->v4c.y = GameShadow(NULL, &p, 0.2f, -1);
    if (lever->v4c.y != 2000000.0) {
        lever->v4c.y += 0.005f;
        FindAnglesZX(&ShadNorm, &lever->s90, &lever->s92);
    }
    NuMtxSetRotationY((numtx_s *)lever, lever->rot_y);
    NuMtxTranslate((numtx_s *)lever, &lever->pos68);
}

static void Lever_Reset(LEVER *lever) {
    Lever_SetColour(lever);
    Lever_NewPos(lever, &lever->pos68);
    lever->state |= 0x90;
    lever->s8e = 0;
    lever->fac = 0.0f;
    if (!(lever->state & 2) || !(lever->state & 0x20)) {
        lever->state &= 0xe7b0;
        lever->pull = 0.0f;
        lever->f7c = 0.0f;
    }
}

void Lever_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        LEVER *lever = (LEVER *)gizmo->object;
        lever->active = active != 0;
        if (active) {
            Lever_Reset(lever);
        }
    }
}

void Levers_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    LEVER *lever = world->levers;
    if (lever == NULL) {
        return;
    }
    LEVERPROGRESS *progress = (LEVERPROGRESS *)progress_ptr;
    for (i32 i = 0; i < world->lever_count; i++, lever++) {
        Lever_Reset(lever);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (progress->down[word] & bit) {
                lever->being_pulled = 1;
                lever->pull = 49.0f;
                lever->s8e = 0x8000;
            }
            lever->visible = (progress->visible[word] & bit) != 0;
            lever->active = (progress->active[word] & bit) != 0;
        }
    }
}

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

void Levers_Update(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    nuvec_s p;
    LEVER *lever = world->levers;
    if (lever == NULL) {
        return;
    }
    for (i32 i = 0; i < world->lever_count; i++, lever++) {
        if (NuSpecialExistsFn(&lever->special)) {
            Lever_NewPos(lever, NuSpecialGetDrawPos(&lever->special));
        }
        if ((lever->state & 0x2000) && lever->active) {
            Lever_GetAbsTargetPos(lever, &p);
            p.y = lever->pos68.y;
            lever->v4c.y = GameShadow(NULL, &p, 0.25f, -1);
            if (lever->v4c.y != 2000000.0) {
                lever->v4c.y += 0.005f;
                FindAnglesZX(&ShadNorm, &lever->s90, &lever->s92);
            }
        }
        if (lever->being_pulled || (lever->state & 0x1800)) {
            if (!lever->being_pulled) {
                lever->being_pulled = 1;
            }
            if (lever->f7c > 0.0f) {
                if ((lever->f7c -= FRAMETIME) <= 0.0f) {
                    lever->f7c = 0.0f;
                    lever->state = (lever->state & ~0x800) | 0x1040;
                }
            } else if (!lever->b6 && !(lever->state & 0x1000)) {
                if (lever->pull < 17.0f) {
                    if ((lever->pull += FRAMETIME * 30.0f) >= 17.0f) {
                        lever->pull = 17.0f;
                        GameAudio_PlaySfx(0x7c, &lever->pos68, 0, 0);
                        if (lever->b5) {
                            lever->f7c = lever->f80 + 0.001f;
                        }
                    }
                }
            } else {
                if (!lever->b6) {
                    lever->b6 = 1;
                }
                if ((lever->pull += FRAMETIME * 30.0f) >= 49.0f) {
                    lever->state &= 0xefb0;
                    lever->pull = 0.0f;
                    lever->f7c = 0.0f;
                    lever->f74 = 0.0f;
                }
            }
            lever->s8e = (u16)(lever->pull / 0.6f * -32768.0f);
        } else if (!lever->b0) {
            lever->s8e = 0;
        }
        f32 target;
        if (editor_active != 0 || (lever->active && lever->visible && !(lever->state & 3) && lever->pull == 0.0f)) {
            target = 1.0f;
        } else {
            target = 0.0f;
        }
        if (lever->fac != target) {
            lever->fac = SeekLinearF(lever->fac, target, FRAMETIME * 4.0f);
        }
    }
}

void Levers_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    LEVERPROGRESS *progress = (LEVERPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    progress->down[0] = 0;
    memset(progress->active, 0xff, 8);
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    LEVER *lever = world->levers;
    if (lever == NULL) {
        return;
    }
    for (i32 i = 0; i < world->lever_count; i++, lever++) {
        if (i >= 32) {
            break;
        }
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        if (lever->being_pulled && lever->pull >= 0.6f) {
            progress->down[word] |= bit;
        }
        if (!lever->visible) {
            progress->visible[word] &= ~bit;
        }
        if (!lever->active) {
            progress->active[word] &= ~bit;
        }
    }
}

extern i32 g_unk00933cbc;
struct SUIT_s;
i32 ObjHitObj(GameObject_s *a, GameObject_s *obj, i32 b, i32 c, i32 d, i32 e);
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

extern i16 g_unk00934b34;
extern i32 g_unklb1x0095f5c0;
i32 ObjLandReady(GameObject_s *obj);
struct NetCharView;
i32 NetCharMatches(struct NetCharView *p, i32 v);
struct NetCharView;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x1dc - 0x17e];
    i8 defined_locators[0x10];  // 0x1dc
    i8 weapon_locator[4];       // 0x1ec
    i8 weapon_shoot_locator[4]; // 0x1f0
    i8 streak_joints[4][2];     // 0x1f4
    i8 hand_locators[2];        // 0x1fc
    i8 grapple_locator[2];      // 0x1fe
    i8 shield_locator;          // 0x200
    i8 head_locator;            // 0x201
    i8 collision_locator;       // 0x202
    i8 thingy_locator;          // 0x203
    i8 helmet_locator;          // 0x204
    i8 hat_locator;             // 0x205
    i8 throw_locator;           // 0x206
    i8 ride_locator;            // 0x207
    i8 poo_locator;             // 0x208

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x209

    u8 wheel_pivot;    // 0x20a
    u8 pad20b;         // 0x20b
    u8 phobias;        // 0x20c
    u8 chatter_delay;  // 0x20d
    i8 security_guard; // 0x20e
    u8 layer_count;    // 0x20f
};

NULISTLNK *NuListGetHead(NULISTHDR *list);
struct Unk0062bf50;
bool IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);
struct Unklb1x0062bf20;
LEVER *Lever_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj, f32 *out);
void FUN_00609ef0(GameObject_s *obj, int a, int b);
struct Unklb1x0062c310;
struct LEVER_s *Unk006099d0_Func(struct Unklb1x0062c310 *p);
struct NetCharView;
extern "C" u32 GAMEPAD_SPECIAL;
struct NetCharView;
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void Hint_SetComplete(i32 hint);
extern i32 g_unk009369a8;

// from lb1 batman/unk_005b9e10.cpp
void Lever_MoveCode(WORLDINFO_s *world, GameObject_s *object) {
    GameObject_s *obj = object;
    f32 distance = 1000000000.0f;
    if (obj->b9db == g_unk00933cbc) {
        obj->f988 += FRAMETIME;
        if (obj->f988 > 1.0f) {
            obj->f988 = 1.0f;
        }
        i32 done = 0;
        f32 time = obj->f98c + FRAMETIME;
        obj->f98c = time;
        if (time >= obj->f998) {
            obj->b9db = -1;
            if (obj->flags9e4 & 0x40) {
                return;
            }
        } else {
            if (obj->flags9e4 & 0x40) {
                return;
            }
            if (((struct CHARACTERMODEL_s *)obj->p50)->model_data_b[obj->s9d0] != NULL) {
                f32 end = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
                if (end > 0.0f) {
                    f32 *playing = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
                    if (playing != NULL && *playing >= end) {
                        done = 1;
                    }
                }
            } else if (time >= 0.25f) {
                done = 1;
            }
            if (!done) {
                return;
            }
        }
        if (((struct CHARACTERDATA *)obj->p54)->model_flags & 4) {
            ((struct LEVER_s *)obj->techno)->baddie = 1;
        } else if (!(((struct CHARACTERDATA *)obj->p54)->model_flags & 0x200)) {
            ((struct LEVER_s *)obj->techno)->goodie = 1;
        }
        ((struct LEVER_s *)obj->techno)->state |= 0x800;
        obj->flags9e4 |= 0x40;
        return;
    }
    if (((struct CHARACTERMODEL_s *)obj->p50)->model_data_b[g_unk00934b34] == NULL) {
        return;
    }
    if (obj->b24d == 0) {
        return;
    }
    if (!ObjLandReady(obj) && !NetCharMatches((struct NetCharView *)obj, g_unk00933cbc)) {
        return;
    }
    if (!(((struct CHARACTERDATA *)obj->p54)->game_character->flags148 & 0x800000)) {
        NULISTLNK *head = NuLinkedListGetHead(&(*(struct nulisthdr_s *)&obj->items));
        if (head != NULL && ((u8 *)head)[0x26] == 2) {
            return;
        }
    }
    if (((i32(*)(void *, i32))(bool (*)(struct Unklb1x0062bf20 *, i32))IsUnk0062bf50Clear)(obj, 0x1b)) {
        LEVER *nearest = Lever_FindNearest(world, &obj->lower_position, object, &distance);
        if (nearest != NULL) {
            f32 range = (obj->radius + 0.25f) * nearest->f84;
            range = range * range;
            if (distance < range) {
                FUN_00609ef0(obj, (i32)nearest, 0x1b);
            }
        }
    }
    LEVER *lever = NULL;
    if (obj->glow_object != NULL && obj->glow_kind == 0x1b) {
        lever = Unk006099d0_Func((struct Unklb1x0062c310 *)obj);
    }
    if (NetCharMatches((struct NetCharView *)obj, g_unk00933cbc)) {
        obj->f98c -= FRAMETIME;
        if (obj->f98c <= 0.0f) {
            obj->b9db = -1;
            obj->p9b0_9b0 = NULL;
        }
    }
    if (lever == NULL) {
        return;
    }
    if (!(((struct GAMEPAD_s *)obj->p112c)->buttons_pressed & GAMEPAD_SPECIAL) &&
        !NetCharMatches((struct NetCharView *)obj, g_unk00933cbc)) {
        return;
    }
    obj->b9db = g_unk00933cbc;
    (*(struct LEVER_s **)&obj->techno) = lever;
    obj->s9d0 = g_unk00934b34;
    obj->f98c = 0.0f;
    obj->f988 = 0.0f;
    obj->f998 = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
    if (obj->f998 <= 0.0f) {
        obj->f998 = 1.0f;
    }
    obj->flags9e4 &= ~0x40;
    (*(u16 *)&obj->facing_angle) = ((struct LEVER_s *)obj->techno)->rot_y;
    ((struct LEVER_s *)obj->techno)->state |= 1;
    ((struct LEVER_s *)obj->techno)->pull = 0.0f;
    ((struct LEVER_s *)obj->techno)->f7c = 0.0f;
    if (obj->b1fc & 0x80) {
        Hint_SetComplete(g_unk009369a8);
    }
}

typedef struct LEVERUSER_s {
    u8 gap0[0x8 - 0x0];
    u8 anim_packet[1];
    u8 gap9[0x50 - 0x9];
    Unk_GameObject50 *model;
    Unk_GameObject54 *model_data;
    u8 gap58[0x5a - 0x58];
    i16 rot_y;
    u8 gap5c[0x19c - 0x5c];
    nuvec_s lower_pos;
    u8 gap1a8[0x1dc - 0x1a8];
    f32 radius;
    u8 gap1e0[0x1fc - 0x1e0];
    u8 b1fc;
    u8 gap1fd[0x24d - 0x1fd];
    i8 b24d;
    u8 gap24e[0x97c - 0x24e];
    f32 f97c;
    f32 f980;
    u8 pad984[0x988 - 0x984];
    f32 f988;
    u8 pad98c[0x9a8 - 0x98c];
    LEVER *lever;
    u8 pad9ac[0x9b0 - 0x9ac];
    void *p9b0;
    u8 pad9b4[0x9ba - 0x9b4];
    i16 anim;
    u8 pad9bc[0x9c5 - 0x9bc];
    char context;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 flags9e4;
    u8 pad9d0[0xb00 - 0x9d0];
    NULISTHDR items;
    u8 padb08[0xb4c - 0xb08];
    void *pb64;
    u8 padb50[0xb6a - 0xb50];
    u8 bb82;
    u8 padb6b[0x1114 - 0xb6b];
    GAMEPAD_s *pad;
    u8 pad1118[0x112c - 0x1118];
    u8 *p112c;
    u8 gap1130[0x1384 - 0x1130];
    u8 b1384;
    u8 pad1385[0x150c - 0x1385];
    i16 character_id;
    u8 pad150e[0x1510 - 0x150e];
} LEVERUSER;

extern i32 g_unk00960540;
i32 ObjHitObj(GameObject_s *a, GameObject_s *obj, i32 b, i32 c, i32 d, i32 e);
extern i16 g_unk00961a44;
extern i32 g_unk009605c0;
i32 ObjLandReady(GameObject_s *obj);
i32 NetCharMatches(struct NetCharView *p, i32 v);
NULISTLNK *NuListGetHead(NULISTHDR *list);
bool IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);
LEVER *Lever_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj, f32 *out);
void FUN_0062c880(char *obj, int a, int b);
struct LEVER_s *Unk0062c340_Func(struct Unk0062c340 *p);
extern u32 g_unk00933130;
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void Hint_SetComplete(i32 hint);
extern i32 g_unk00960e08;

i32 ActivePlayerInRange(nuvec_s *position, f32 range_squared, f32 *out);

// from lb1 legogame/unk_005b9e30.cpp
i32 Levers_UpdateHint(void *hint) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    LEVER *lever = (LEVER *)world->levers;
    if (lever == NULL) {
        return 0;
    }
    for (i32 i = 0; i < world->lever_count; i++, lever++) {
        if (lever->active && lever->visible && !(lever->state & 3) && lever->pull == 0.0f &&
            ActivePlayerInRange(&lever->v40, 0.4f * 0.4f, NULL)) {
            return 1;
        }
    }
    return 0;
}

i32 lever_gizmotype_id = -1;

ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id) {
    static char *name = "Lever";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(LEVERPROGRESS);
    addtype.fns.get_max_gizmos_fn = Levers_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Levers_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Levers_Update;
    addtype.fns.draw_fn = Levers_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Lever_GetGizmoName;
    addtype.fns.get_output_fn = Lever_GetOutput;
    addtype.fns.get_output_name_fn = Lever_GetOutputName;
    addtype.fns.get_num_outputs_fn = Lever_GetNumOutputs;
    addtype.fns.activate_fn = Lever_Activate;
    addtype.fns.activate_rev_fn = Lever_ActivateRev;
    addtype.fns.set_visibility_fn = Lever_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Levers_AllocateProgressData;
    addtype.fns.clear_progress_fn = Levers_ClearProgress;
    addtype.fns.store_progress_fn = Levers_StoreProgress;
    addtype.fns.reset_fn = Levers_Reset;
    addtype.fns.reserve_buffer_space_fn = Levers_ReserveBufferSpace;
    addtype.fns.load_fn = Levers_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    lever_gizmotype_id = type_id;
    return &addtype;
}

void Unk_005ac7e0(void) {
}

void Unk_005ac7f0(void) {
}
