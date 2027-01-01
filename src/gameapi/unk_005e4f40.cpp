// gameapi/unk_005e4f40.cpp: ported from lb1.
// gameapi/unk_lb1x00605640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Whipper file (.. Whippers_RegisterGizmo
// 0x606240); callbacks named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

typedef struct WHIPPER_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    nuvec_s v1c;      // 0x1c
    numtx_s mtx;      // 0x28
    f32 f68;          // 0x68
    u16 angle;        // 0x6c
    u8 b6e;           // 0x6e
    u8 active : 1;    // 0x6f
    u8 visible : 1;   // 0x6f bit 1
    u8 whipped : 1;   // 0x6f bit 2
    u8 in_use : 1;    // 0x6f bit 3
    i16 sfx;          // 0x70
    u8 b72;           // 0x72, 3 = silent
    u8 pad73[0x74 - 0x73];
    f32 f74;           // 0x74
    f32 f78;           // 0x78
    char name7c[0x10]; // 0x7c
    void *p8c;         // 0x8c

} WHIPPER;

typedef struct WHIPPERSTATE_s {
    u8 pad0[4];
    f32 f4; // 0x04
    f32 f8; // 0x08
    u8 pad0c[0x28 - 0xc];
    i16 sfx; // 0x28
} WHIPPERSTATE;

typedef struct WHIPPERPROGRESS_s {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
    u32 whipped[1]; // 0x08
} WHIPPERPROGRESS;

extern WHIPPERSTATE *Whipper_State;
extern char *Whipper_OutputNames[];
extern i32 g_unklb1x00960534; // the whip special move
extern "C" GameObject_s *Player[8];

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i16 NewPlatPickupInst(numtx_s *mtx, i32 sfx);

extern "C" void DeletePlatinst(i32 handle);

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 Whippers_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->whipper_count == 0) {
        i32 version = EdFileReadInt();
        world->whipper_count = EdFileReadInt();
        for (i32 i = 0; i < world->whipper_count; i++) {
            EdFileRead(world->whippers[i].name, 0x10);
            EdFileReadNuVec(&world->whippers[i].position);
            world->whippers[i].f68 = EdFileReadFloat();
            world->whippers[i].angle = EdFileReadShort();
            world->whippers[i].b6e = EdFileReadChar();
            if (version >= 2) {
                world->whippers[i].b72 = EdFileReadChar();
            } else {
                world->whippers[i].b72 = 0;
            }
            if (version >= 3) {
                world->whippers[i].f74 = EdFileReadFloat();
            } else {
                world->whippers[i].f74 = 0.0f;
            }
            if (version >= 4) {
                EdFileRead(world->whippers[i].name7c, 0x10);
            } else {
                world->whippers[i].name7c[0] = 0;
            }
            world->whippers[i].sfx = -1;
            if (world->whippers[i].f68 < Whipper_State->f4) {
                world->whippers[i].f68 = Whipper_State->f4;
            } else if (world->whippers[i].f68 > Whipper_State->f8) {
                world->whippers[i].f68 = Whipper_State->f8;
            }
        }
        return 1;
    }
    return 0;
}

void Whipper_RestartSfx(WHIPPER *whipper);

void *Whippers_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->whippers = NULL;
    world->whipper_count = 0;
    if (world->current_level->max_whippers > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->whippers = (WHIPPER *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_whippers * sizeof(WHIPPER);
    }
    return world->whippers;
}

extern "C" struct GIZOBSTACLE_s *GizObstacle_FindByName(void *sys, char *name);

// from lb1 gameapi/unk_00605640.cpp
static void Whipper_Place(WHIPPER *w) {
    w->f78 = 0.0f;
    w->active = 1;
    w->visible = 1;
    w->whipped = 0;
    w->in_use = 0;
    if (w->b6e == 0) {
        NuVecRotateY(&w->v1c, (nuvec_s *)((char *)Whipper_State + 0xc), w->angle);
        NuVecAdd(&w->v1c, &w->v1c, &w->position);
    } else {
        NuVecRotateY(&w->v1c, (nuvec_s *)((char *)Whipper_State + 0x18), w->angle);
        NuVecAdd(&w->v1c, &w->v1c, &w->position);
        w->v1c.y -= w->f68;
    }
    NuMtxSetRotationY(&w->mtx, w->angle + 0x8000);
    NuMtxTranslate(&w->mtx, &w->v1c);
    if (w->name7c[0] != 0) {
        w->p8c = GizObstacle_FindByName(WORLD->giz_obstacle_sys, w->name7c);
    } else {
        w->p8c = 0;
    }
}

// from lb1 gameapi/unk_00605640.cpp
void Whippers_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
    if (world == NULL || world->whippers == NULL) {
        return;
    }
    WHIPPER *record = world->whippers;
    for (i32 i = 0; i < world->whipper_count; ++i, ++record) {
        Whipper_Place(&world->whippers[i]);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            record->visible = (progress->visible[word] & bit) != 0;
            record->active = (progress->active[word] & bit) != 0;
            record->whipped = (progress->whipped[word] & bit) != 0;
        }
    }
}

void Whippers_Reset(void *world, void *unused, void *progress);

void Whipper_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((WHIPPER *)gizmo->object)->active = active != 0;
    }
}

i32 Whipper_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL && gizmo->object != NULL) {
        WHIPPER *whipper = (WHIPPER *)gizmo->object;
        if (query & 1) {
            if (whipper->active) {
                return value;
            }
            return value == 0;
        }
        whipper->active = value == 0;
    }
    return 1;
}

static void Whipper_SetVisible(WHIPPER *whipper, i32 visible) {
    whipper->visible = visible != 0;
    if (whipper->visible) {
        if (Whipper_State->sfx != -1 && whipper->sfx == -1 && whipper->b72 != 3) {
            whipper->sfx = NewPlatPickupInst(&whipper->mtx, Whipper_State->sfx);
        }
    } else if (whipper->sfx != -1) {
        DeletePlatinst(whipper->sfx);
        whipper->sfx = -1;
    }
}

void Whipper_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        WHIPPER *whipper = (WHIPPER *)gizmo->object;
        if (whipper != NULL) {
            Whipper_SetVisible(whipper, visible);
        }
    }
}

// from lb1 gameapi/unk_00605640.cpp
u8 *FindNearestEntry_005e5660(u8 *ctx, nuvec_s *pos, u8 *obj, f32 *out) {
    u8 *e = *(u8 **)(ctx + 0x5194);
    u8 *best = 0;
    f32 bestDist;
    if (obj) {
        f32 r = *(f32 *)(obj + 0x1dc) + 0.25;
        bestDist = r * r;
    } else {
        bestDist = 1e9f;
    }
    for (i32 i = 0; i < *(i32 *)(ctx + 0x5198); i++, e += 0x90) {
        f32 d;
        if (obj) {
            u8 fl = e[0x6f];
            if (!(fl & 1) || !(fl & 2) || (fl & 0xc)) {
                continue;
            }
            u8 *q = *(u8 **)(e + 0x8c);
            if (q) {
                u8 *r = *(u8 **)(q + 0x34);
                if ((r[0xa] & 1) || *(i32 *)(r + 0x18) != 0) {
                    continue;
                }
            }
            d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x1c), 0);
        } else {
            d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x10), 0);
        }
        if (d < bestDist) {
            bestDist = d;
            best = e;
        }
    }
    if (out) {
        *out = bestDist;
    }
    return best;
}

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

// from lb1 gameapi/unk_00605640.cpp
void Whippers_Draw(WORLDINFO_s *world, void *unused0, f32 unused1) {
    WHIPPER *w = world->whippers;
    if (w != NULL) {
        for (i32 i = 0; i < world->whipper_count; i++, w++) {
            if (w->visible) {
                numtx_s m;
                if (w->b72 != 3 && *(i16 *)Whipper_State != -1 && world->lev_objs[(i16) * (u16 *)Whipper_State].active != 0) {
                    m = w->mtx;
                    NuSpecialDrawAt((nuhspecial_s *)&world->lev_objs[(i16) * (u16 *)Whipper_State], &m);
                    if (w->b72 == 0 && *(i16 *)((char *)Whipper_State + 2) != -1 &&
                        world->lev_objs[(i16) * (u16 *)((char *)Whipper_State + 2)].active != 0) {
                        NuSpecialDrawAt((nuhspecial_s *)&world->lev_objs[(i16) * (u16 *)((char *)Whipper_State + 2)], &m);
                    }
                }
                if (w->active && !w->whipped && (*((u8 *)Whipper_State + 0x2e) & 1)) {
                    nuvec_s p;
                    p.x = w->v1c.x;
                    p.y = w->v1c.y + (double)0.005f;
                    p.z = w->v1c.z;
                    FloorTarget_Draw(world, &p, 0, 0, 1.0f, 1.0f, -1, -1);
                }
            }
        }
    }
}

extern i32 g_unk00933cb0;

// from lb1 gameapi/unk_00605640.cpp
void Whippers_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    WHIPPER *whipper = world->whippers;
    if (whipper == NULL) {
        return;
    }
    for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
        if (whipper->whipped) {
            whipper->in_use = 1;
            continue;
        }
        whipper->in_use = 0;
        if (g_unk00933cb0 != -1) {
            for (i32 j = 0; j < 8; j++) {
                GameObject_s *obj = Player[j];
                if (obj != NULL && obj->b9db == g_unk00933cb0 && (obj->b9e1 == 7 || obj->b9e1 == 8) && (WHIPPER *)obj->techno == whipper) {
                    whipper->in_use = 1;
                    break;
                }
            }
        }
    }
}

i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void AddPartDebris(struct partdebrissys_s *sys, i32 index, NUVEC *position);

// from lb1 gameapi/unk_00605640.cpp
static void Whipper_Smash(char *w) {
    w[0x6f] &= 0xfc;
    if (w[0x6f] & 2) {
        u16 t = *(u16 *)((char *)Whipper_State + 0x28);
        if (t != (u16)-1 && *(i16 *)(w + 0x70) == -1 && w[0x72] != 3) {
            *(i16 *)(w + 0x70) = NewPlatPickupInst((numtx_s *)(w + 0x28), (i16)t);
        }
    } else if (*(u16 *)(w + 0x70) != (u16)-1) {
        DeletePlatinst(*(i16 *)(w + 0x70));
        *(u16 *)(w + 0x70) = 0xffff;
    }
    u16 d = *(u16 *)((char *)Whipper_State + 0x2a);
    if (d != (u16)-1) {
        AddGameDebris((struct APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), (i16)d, (nuvec_s *)(w + 0x58));
    }
    u16 p = *(u16 *)((char *)Whipper_State + 0x2c);
    if (p != (u16)-1) {
        AddPartDebris((struct partdebrissys_s *)(*(void **)((char *)WORLD + 0x13c)), (i16)p, (nuvec_s *)(w + 0x58));
    }
    GameAudio_PlaySfx(0x60, (nuvec_s *)(w + 0x58), 0, 0);
}

struct WhipperAttached {
    u8 pad0[0x34 - 0x0];

    struct WhipperAttachedInfo {
        char pad0[0x18];
        i32 type;
    } *info;

    u8 pad38[0xc0 - 0x38];
    u8 bc0;
    u8 padc1[0xc4 - 0xc1];
};

extern f32 FRAMETIME;

// from lb1 gameapi/unk_00605640.cpp
void Whippers_LateUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    WHIPPER *w = world->whippers;
    if (w != NULL) {
        for (i32 i = 0; i < world->whipper_count; i++, w++) {
            if (w->visible && w->active) {
                WhipperAttached *obj = (WhipperAttached *)w->p8c;
                if (obj != NULL) {
                    if (obj->info->type == 2) {
                        w->whipped = 1;
                        if (!obj->bc0) {
                            Whipper_Smash((char *)w);
                        }
                    } else {
                        w->whipped = 0;
                    }
                } else if (w->f78 > 0.0f) {
                    f32 t = w->f78 - FRAMETIME;
                    w->f78 = t;
                    if (t <= 0.0f) {
                        w->f78 = 0.0f;
                        w->whipped = 0;
                    }
                }
            }
        }
    }
}

void Unk_InlineUser_005e54e0(char *w) {
    Whipper_Smash(w);
}

void Whippers_LateUpdate(void *world, void *unused, f32 dt);

void Whippers_Draw(void *world, void *unused, f32 dt);

i32 Whippers_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_whippers;
    }
    return 0;
}

void Whippers_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->whipper_count; i++) {
        if (NuStrLen(world->whippers[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->whippers[i]);
        }
    }
}

char *Whipper_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((WHIPPER *)gizmo->object)->name : NULL;
}

i32 Whipper_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    return ((WHIPPER *)gizmo->object)->whipped;
}

char *Whipper_GetOutputName(GIZMO *gizmo, i32 output) {
    return Whipper_OutputNames[output];
}

i32 Whipper_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *Whippers_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(WHIPPERPROGRESS));
}

void Whippers_ClearProgress(void *world, void *progress_ptr) {
    WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
        progress->whipped[0] = 0;
    }
}

void Whippers_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Whippers_ClearProgress(NULL, progress);
    if (world != NULL && world->whippers != NULL) {
        WHIPPER *whipper = world->whippers;
        for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!whipper->active) {
                progress->active[word] &= ~bit;
            }
            if (!whipper->visible) {
                progress->visible[word] &= ~bit;
            }
            if (whipper->p8c == NULL && whipper->whipped && whipper->f74 <= 0.0f) {
                progress->whipped[word] |= bit;
            }
        }
    }
}

i32 whipper_gizmotype_id;

ADDGIZMOTYPE *Whippers_RegisterGizmo(i32 type_id) {
    static char *name = "Whipper";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(WHIPPERPROGRESS);
    addtype.fns.get_max_gizmos_fn = Whippers_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Whippers_AddGizmos;
    addtype.fns.early_update_fn = Whippers_EarlyUpdate;
    addtype.fns.late_update_fn = Whippers_LateUpdate;
    addtype.fns.draw_fn = Whippers_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Whipper_GetGizmoName;
    addtype.fns.get_output_fn = Whipper_GetOutput;
    addtype.fns.get_output_name_fn = Whipper_GetOutputName;
    addtype.fns.get_num_outputs_fn = Whipper_GetNumOutputs;
    addtype.fns.activate_fn = Whipper_Activate;
    addtype.fns.activate_rev_fn = Whipper_ActivateRev;
    addtype.fns.set_visibility_fn = Whipper_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Whippers_AllocateProgressData;
    addtype.fns.clear_progress_fn = Whippers_ClearProgress;
    addtype.fns.store_progress_fn = Whippers_StoreProgress;
    addtype.fns.reset_fn = Whippers_Reset;
    addtype.fns.reserve_buffer_space_fn = Whippers_ReserveBufferSpace;
    addtype.fns.load_fn = Whippers_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    whipper_gizmotype_id = type_id;
    return &addtype;
}

struct SmashTarget {
    char pad0[0x74];
    f32 f74;
    char pad78[0x14];
    i32 f8c;
};

extern const f32 g_unk0081e4b0;

// from lb1 gameapi/unk_00605640.cpp
static void Whipper_CheckSmash(char *s) {
    SmashTarget *d = *(SmashTarget **)(s + 0x9a8);
    if (d->f8c == 0 && *(void **)(s + 0x9a8) != 0 && d->f74 <= 0.0f) {
        Whipper_Smash((char *)d);
        *(f32 *)(s + 0x6c) = g_unk0081e4b0;
        s[0x24d] = 0;
    }
}

typedef struct GIZOBSTACLE_s {
    u8 pad0[0x74 - 0x0];
    f32 f74; // 0x74
    f32 f78; // 0x78
    u8 pad7c[0xc4 - 0x7c];

    union {
        u32 flags;

        struct {
            u32 active : 1;
            u32 visible : 1;
            u32 techno_controlled : 1;
            u32 push_controlled : 1;
            u32 b4 : 7;
            u32 b11 : 1;
            u32 b12 : 1;
            u32 stay_open : 1;
            u32 stay_shut : 1;
            u32 b15 : 1;
            u32 b16 : 1;
            u32 b17 : 1;
            u32 b18 : 1;
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
        };
    }; // 0xc4
} GIZOBSTACLE;

struct WhipperObstacleData {
    char pad0[0x6f];
    unsigned char flags;
    char pad1[4];
    f32 f74;
    f32 f78;
    char pad2[0x8c - 0x7c];
    GIZOBSTACLE *obstacle;
};

struct WhipperView {
    u8 pad0[0x9a8 - 0x0];
    struct WhipperObstacleData *data;
};

void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);

// from lb1 gameapi/unk_00605640.cpp
static void Whipper_PlayObstacle(WhipperView *w) {
    if (w->data->obstacle) {
        GizObstacle_PlayForwards((GIZOBSTACLE_s *)w->data->obstacle);
        return;
    }
    w->data->flags |= 4;
    w->data->f78 = w->data->f74;
}

void Unk_InlineUser_005e5be0(WhipperView *w) {
    Whipper_PlayObstacle(w);
}

void Unk_InlineUser_005e5ba0(char *s) {
    Whipper_CheckSmash(s);
}

struct HitObjView {
    u8 pad0[0x1370 - 0x0];
    u32 flags140c;
};

i32 FUN_005d85a0(struct Unk5f4550Obj *a, u8 *b, i32 c);
i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 flags, i32 e, i32 f);
i32 ObjHitObj_Flags(GameObject_s *obj);

// from lb1 gameapi/unk_00605640.cpp
static void FUN_005e5c20(HitObjView *a, HitObjView *b) {
    if (a == 0 || b == 0) {
        return;
    }
    FUN_005d85a0((struct Unk5f4550Obj *)a, (u8 *)b, -1);
    ObjHitObj((GameObject_s *)a, (GameObject_s *)b, 1, ObjHitObj_Flags((GameObject_s *)a) | 0x8000, 0, 1);
    b->flags140c |= 4;
}

void Unk_InlineUser_005e5c20(HitObjView *a, HitObjView *b) {
    FUN_005e5c20(a, b);
}

struct Byte9e1View {
    u8 pad0[0x9ca - 0x0];
    char v;
};

extern i32 (*g_unk00acc3c4)(i32, i32);
extern i32 g_unk0093698c;

extern "C" void Hint_SetComplete(i32 id);

struct PickSub00606430 {
    char pad0[0xc];
    i32 *tbl;
};

struct PickView005e5c60 {
    char pad0[0x50];
    PickSub00606430 *p50;
};

struct PickViewlb1x00606520 {
    char pad0[0x50];
    PickSub00606430 *p50;
    char pad54[0x9d0 - 0x54];
    i16 f9d0;
};

struct Unklb1x_606_640Tbl {
    char pad0[0xc];
    i32 *tbl; // 0x0c
};

struct Unklb1x_606_640Target {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x30 - 0x1c];
    f32 x30;
    char pad34[4];
    f32 z38;
    char pad3c[0x58 - 0x3c];
    f32 x58;
    char pad5c[4];
    f32 z60;
    char pad64[0x6f - 0x64];
    u8 flags6f;
    char pad70[0x80 - 0x70];
    f32 x80;
    char pad84[4];
    f32 z88;
    char pad8c[0xa0 - 0x8c];
    u32 flagsa0;
    char pada4[0x148 - 0xa4];
    u8 flags148;
    char pad149[0x21a - 0x149];
    u8 flags21a;
};
struct nupad_s;

struct Unklb1x_606_640View {
    char pad0[0x50];
    Unklb1x_606_640Tbl *p50;
    char pad54[0x5a - 0x54];
    u16 angle5a;
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x98c - 0x68];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9a8 - 0x99c];
    Unklb1x_606_640Target *p9a8;
    char pad9ac[0x9bc - 0x9ac];
    Unklb1x_606_640Target *p9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 f9d9;
    char pad9da[0x9e1 - 0x9da];
    i8 f9e1;
    char pad9e2[2];
    u32 f9e4;
    char pad9e8[0x112c - 0x9e8];
    nupad_s **pad112c;
    char pad1130[0x15b0 - 0x1130];
    i16 s15b0;
};

extern "C" int qrand(void);

extern i16 *g_unk00935e40;

extern i16 *g_unk00935e44;

extern i16 *g_unk00935e48;

extern i16 *g_unk00935e4c;

extern i16 *g_unk00935e50;

extern i16 *g_unk00935e54;

// from lb1 gameapi/unk_005e4f40.cpp
static i32 FUN_005e5c60(PickView005e5c60 *v, i32 dflt) {
    i32 cand[3];
    i32 n = 0;
    i32 a;
    i32 b;
    if (g_unk00935e40 && g_unk00935e4c && (a = *g_unk00935e40) != -1 && v->p50->tbl[a] != 0 && (b = *g_unk00935e4c) != -1 &&
        v->p50->tbl[b] != 0) {
        cand[n++] = a;
    }
    if (g_unk00935e44 && g_unk00935e50 && (a = *g_unk00935e44) != -1 && v->p50->tbl[a] != 0 && (b = *g_unk00935e50) != -1 &&
        v->p50->tbl[b] != 0) {
        cand[n++] = a;
    }
    if (g_unk00935e48 && g_unk00935e54 && (a = *g_unk00935e48) != -1 && v->p50->tbl[a] != 0 && (b = *g_unk00935e54) != -1 &&
        v->p50->tbl[b] != 0) {
        cand[n++] = a;
    }
    if (n > 0) {
        return cand[qrand() / (0xffff / n + 1)];
    }
    return dflt;
}

i32 Unk_InlineUser_005e5c60(PickView005e5c60 *v, i32 a, i32 b) {
    return FUN_005e5c60(v, a) + FUN_005e5c60(v, b);
}

void __fastcall FUN_005e6470(i32 a, i32 b) {
    if (g_unk00acc3c4 == NULL || g_unk00acc3c4(b, a) != 0) {
        Hint_SetComplete(g_unk0093698c);
    }
}

struct WhipObjView0 {
    u8 pad0[0x9a8 - 0x0];
    i32 f9a8;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 f9c5;
    u8 pad9c6[0x9ca - 0x9c6];
    u8 f9ca;
    u8 pad9cb[0x9cd - 0x9cb];
};

extern i32 g_unk00933cb0;
void FUN_0061ae90(char *obj, i32 mode);

// from lb1 gameapi/unk_00605640.cpp
void FUN_005e64a0(GameObject_s *o_) {
    WhipObjView0 *o = (WhipObjView0 *)o_;
    if (g_unk00933cb0 != -1) {
        if (o->f9c5 == g_unk00933cb0 && o->f9ca == 6 && o->f9a8 != 0) {
            FUN_0061ae90((char *)o, 2);
            o->f9c5 = -1;
        }
    }
}

struct CamPosView {
    u8 pad0[0x5c - 0x0];
    f32 f5c, f60, f64;
    u8 pad68[0x94c - 0x68];
    f32 f94c[3];
    f32 f958, f95c, f960, f964[3];
    u8 pad970[0x980 - 0x970];
    f32 f980;
    u8 pad984[0x988 - 0x984];
    f32 f988;
    u8 pad98c[0x9c3 - 0x98c];
    u8 f9c3;
    u8 pad9c4[0x9ca - 0x9c4];
    u8 f9ca;
    u8 pad9cb[0x9cc - 0x9cb];
    u8 f9cc;
    u8 pad9cd[0x9d0 - 0x9cd];
};

// from lb1 gameapi/unk_00605640.cpp
void FUN_005e64e0(CamPosView *p, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    if (p->f9c3 == 7 && !(p->f9cc & 8)) {
        out[0] = p->f958;
        out[2] = p->f960;
        out[1] = p->f60;
        return;
    }
    if (p->f9ca == 8) {
        f32 t;
        f32 *from;
        f32 *to;
        if (p->f9c3 == 0) {
            t = p->f980 / p->f988;
            from = p->f94c;
            to = &p->f958;
        } else if (p->f9cc & 8) {
            t = p->f980 / p->f988;
            from = &p->f958;
            to = p->f964;
        } else {
            t = 1.0f;
            to = &p->f958;
            from = to;
        }
        out[0] = (to[0] - from[0]) * t + from[0];
        out[1] = (to[1] - from[1]) * t + from[1];
        out[2] = (to[2] - from[2]) * t + from[2];
        return;
    }
    ((u32 *)out)[0] = ((u32 *)&p->f5c)[0];
    ((u32 *)out)[1] = ((u32 *)&p->f5c)[1];
    ((u32 *)out)[2] = ((u32 *)&p->f5c)[2];
}

// from lb1 gameapi/unk_00605640.cpp
bool IsByte9e1NotEight(Byte9e1View *p) {
    return p->v != 8;
}

struct WhipObjView {
    u8 pad0[0x994 - 0x0];
    i32 f9a8;
    u8 pad998[0x9a8 - 0x998];
    i32 f9bc;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 f9db;
    u8 pad9c6[0x9c7 - 0x9c6];
    i8 f9c7;
    u8 pad9c8[0x9ca - 0x9c8];
    u8 f9e1;
    u8 pad9cb[0x9cd - 0x9cb];
};

// from lb1 gameapi/unk_00605610.cpp
i32 WhipObjCheck(WhipObjView *o) {
    if (g_unk00933cb0 != -1 && o->f9db == g_unk00933cb0 && o->f9e1 == 2 && o->f9a8 == 0 && o->f9bc == 0) {
        return 1;
    }
    return 0;
}

struct Unk005e6620Inner {
    char pad0[0x1c];
    i32 v[3];
};

struct Unk005e6620Obj {
    u8 pad0[0x9a8 - 0x0];
    Unk005e6620Inner *inner9bc;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 b9c5;
    u8 pad9c6[0x9ca - 0x9c6];
    u8 b9ca;
    u8 pad9cb[0x9cc - 0x9cb];
    u8 b9cc;
    u8 pad9cd[0x9d0 - 0x9cd];
};

extern i32 g_unk00933cb0;

// from lb1 gameapi/unk_00605640.cpp
Unk005e6620Inner *FUN_005e6620(Unk005e6620Obj *obj, i32 *out) {
    Unk005e6620Inner *in;
    if (g_unk00933cb0 != -1 && obj->b9c5 == g_unk00933cb0 && (obj->b9ca == 7 || obj->b9ca == 8) && (in = obj->inner9bc) != NULL &&
        (obj->b9cc & 8) == 0) {
        if (out != NULL && obj->b9ca == 8) {
            out[0] = in->v[0];
            out[1] = in->v[1];
            out[2] = in->v[2];
        }
        return obj->inner9bc;
    }
    return NULL;
}

struct WhipTargetObj {
    i16 id; // 0x00
    char pad2[0x16 - 2];
    u8 b16; // 0x16
};

extern i32 g_unk00936984;
extern i32 g_unk00936988;

struct WhipPlayerPart {
    u8 pad0[0xf8 - 0x0];
    u32 flags;
};

struct WhipPlayerInner {
    char pad0[0x24];
    WhipPlayerPart *part; // 0x24
};

struct WhipPlayerObj {
    u8 pad0[0x54 - 0x0];
    WhipPlayerInner *inner;
    u8 pad58[0x19c - 0x58];
    nuvec_s pos;
    u8 pad1a8[0x1fc - 0x1a8];
    u8 b1fc;
    u8 pad1fd[0x137c - 0x1fd];
    u32 f137c;
};

// from lb1 gameapi/unk_00605640.cpp
i32 FUN_005e6690(WhipTargetObj *obj) {
    if (obj->b16 != 0) {
        return 0;
    }
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    WHIPPER *ws;
    i32 which;
    if (world == NULL || (ws = world->whippers) == NULL) {
        return 0;
    }
    if (world->area != NULL && (*(u8 *)((char *)world->area + 0x7c) & 0x40) != 0) {
        return 0;
    }
    if (g_unk00936984 != -1 && obj->id == g_unk00936984) {
        which = g_unk00936984;
    } else if (g_unk00936988 != -1 && obj->id == g_unk00936988) {
        which = g_unk00936988;
    } else {
        return 0;
    }
    {
        WhipPlayerObj *list[8];
        i32 n = 0;
#define WHIP_COLLECT(e)                                                                                                                    \
    {                                                                                                                                      \
        WhipPlayerObj *p = (WhipPlayerObj *)(e);                                                                                           \
        if (p != NULL && (p->b1fc & 0x80) != 0 && (p->inner->part->flags & 0x80000000) != 0 && (p->f137c & 0x100000) == 0) {               \
            list[n++] = p;                                                                                                                 \
        }                                                                                                                                  \
    }
        for (i32 i = 0; i < 8; i += 4) {
            WHIP_COLLECT(Player[i]);
            WHIP_COLLECT(Player[i + 1]);
            WHIP_COLLECT(Player[i + 2]);
            WHIP_COLLECT(Player[i + 3]);
        }
#undef WHIP_COLLECT
        if (n != 0) {
            WHIPPER *w = ws;
            for (i32 k = 0; k < world->whipper_count; k++, w++) {
                if ((which == g_unk00936984 && w->b6e == 0) || (which == g_unk00936988 && w->b6e == 1)) {
                    for (i32 j = 0; j < n; j++) {
                        if (NuVecDistSqr(&list[j]->pos, &w->v1c, 0) < 0.0625f) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// write it here

struct Unklb1x00606ea0Inner {
    char pad0[0x1c];
    i32 v[3];
};

struct Unklb1x00606ea0Obj {
    char pad0[0x9bc];
    Unklb1x00606ea0Inner *inner9bc;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
    char pad9dc[5];
    u8 b9e1;
    char pad9e2[2];
    u8 b9e4;
};

extern i32 g_unk00acc3bc;
extern i32 g_unk00acc3c0;

i32 FUN_005e6890(void) {
    return g_unk00acc3bc != 0 && (g_unk00acc3c4 == NULL || g_unk00acc3c4(g_unk00acc3bc, g_unk00acc3c0) != 0);
}

struct WhipDrawInner {
    numtx_s mtx; // 0x00, rotation part used; translation at 0x30
    char pad40[0xb0 - 0x40];
    char *special; // 0xb0, +0x30 is the special handle
};

void FUN_0061aa70(GameObject_s *obj, void *m, nuvec_s *out);
void FUN_0061ace0(GameObject_s *obj, f32 *out, f32 offset);
void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second, f32 fraction);

// from lb1 gameapi/unk_00605610.cpp
void FUN_005e6910(GameObject_s *o) {
    numtx_s scratch;
    numtx_s rotY;
    numtx_s res;
    numtx_s A;
    nuvec_s add;
    nuvec_s start;
    nuvec_s off;
    if (o->b9d9 == 6 && ((*(u8 *)&o->flags9e4) & 0x40) != 0 && (WhipDrawInner *)o->techno != NULL) {
        FUN_0061aa70(o, &scratch, &add);
        start = *(nuvec_s *)&((WhipDrawInner *)o->techno)->mtx.m30;
        NuMtxSetIdentity(&A);
        u32 *src = (u32 *)&((WhipDrawInner *)o->techno)->mtx;
        u32 *dst = (u32 *)&A.m00;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        FUN_0061ace0(o, &off.x, 0.0f);
        NuVecAdd(&off, &off, &add);
        NuMtxSetRotationY(&rotY, o->start_angle + o->u246);
        f32 t;
        if (o->f998 > o->f988) {
            t = (o->f98c - o->f988) / (o->f998 - o->f988);
        } else {
            t = 1.0f;
        }
        QuatInterpolateRotationMatrix(&res, &A, &rotY, t);
        res.m30 = t * (off.x - start.x) + start.x;
        res.m31 = t * (off.y - start.y) + start.y + NuSinApprox((i32)(t * 32768.0)) * 0.25;
        res.m32 = start.z + (off.z - start.z) * t;
        NuSpecialDrawAt((nuhspecial_s *)(((WhipDrawInner *)o->techno)->special + 0x30), &res);
    }
}

void FUN_00643d10(char *obj, f32 *out, f32 offset);

void FUN_005e6910(char *o, f32 *m);

extern i32 g_unk00962ec8;
extern i32 g_unk00962ecc;

struct Unk005e8200Obj {
    u8 gap0[0x50 - 0x0];
    CHARACTERMODEL_s *model;

    struct {
        char pad[0x24];
        char *p24;
    } *f54;

    u8 gap58[0x5a - 0x58];
    u16 angle;
    f32 x;
    f32 y;
    f32 z;
    u8 gap68[0x958 - 0x68];
    f32 f958;
    u8 gap95c[0x960 - 0x95c];
    f32 f960;
    u8 gap964[0x9ba - 0x964];
    i16 anim;
    u8 pad9bc[0x9ca - 0x9bc];
    u8 mode;
    u8 pad9cb[0x9cc - 0x9cb];
    u8 f9cc;
    u8 pad9cd[0x13a4 - 0x9cd];
    f32 vx;
    f32 vy;
    f32 vz;
};

i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
void FUN_005e64e0(GameObject_s *p, nuvec_s *out_);

// from lb1 gameapi/unk_00605640.cpp
i32 FUN_005e8200(Unk005e8200Obj *o) {
    nuvec_s v;
    f32 out[3];
    u8 m = o->mode;
    if (m == 7) {
        if (o->f9cc & 8) {
            AnimSpeedXZ(o->model, o->anim, &v.x, &v.z);
            v.y = o->vy;
            NuVecRotateY((nuvec_s *)&o->vx, &v, o->angle);
            return 0;
        }
        o->vx = (o->f958 - o->x) * 6.0;
        o->vz = (o->f960 - o->z) * 6.0;
        return 0;
    }
    if (m == 8) {
        FUN_005e64e0((GameObject_s *)o, (nuvec_s *)out);
        o->vx = (out[0] - o->x) * 20.0;
        o->vy = (out[1] - o->y) * 20.0;
        o->vz = (out[2] - o->z) * 20.0;
        return 1;
    }
    if (m == 2) {
        if (AnimSpeedXZ(o->model, o->anim, &v.x, &v.z) == 0) {
            v.x = 0.0f;
            v.z = *(f32 *)(*(char **)((char *)o->f54 + 0x24) + 0x58);
        }
        NuVecRotateY(&v, &v, o->angle);
        o->vx = v.x;
        o->vz = v.z;
        return 0;
    }
    o->vx = 0.0f;
    o->vz = 0.0f;
    return 0;
}

// from lb1 gameapi/unk_005f8a40.cpp
void Unk_005e8370(void) {
}

typedef struct AREADATA_s {
    char dir[0x40];
    char file[0x20];
    i16 levels[0xe];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x88 - 0x82];
    u16 challenge_trial_time;
    u8 episode_index;
    u8 area_index;
    u8 pad8c[0x8e - 0x8c];
    i16 minikit_id;
    i32 true_hero_targets[2];
    u8 pad98[0xa4 - 0x98];
} AREADATA;

extern "C" i32 AREACOUNT;
extern "C" AREADATA_s *ADataList;

struct Unklb1x00607140Obj {
    char pad0[0x9d9];
    u8 b9d9;
    char pad9da[0x9e1 - 0x9da];
    i8 b9e1;
    char pad9e2[2];
    u8 b9e4;
};

struct WhipDrawObj {
    u8 pad0[0x246 - 0x0];
    u16 f246; // 0x246
    u8 pad248[0x97c - 0x248];
    f32 f988;
    f32 f98c;
    u8 pad984[0x988 - 0x984];
    f32 f998;
    u8 pad98c[0x9a8 - 0x98c];
    WhipDrawInner *inner; // 0x9a8
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 f9ca; // 0x9b6
    u8 pad9b8[0x9c3 - 0x9b8];
    u8 mode; // 0x9c3
    u8 pad9c4[0x9cc - 0x9c4];
    u8 flags; // 0x9cc
    u8 pad9cd[0x9d0 - 0x9cd];
};
struct CHARACTERMODEL_s;

// A blowup gizmo as the whip sees it.
struct WhipBlowup {
    char pad0[0x20];
    f32 x20; // 0x20
    char pad24[4];
    f32 z28; // 0x28
    char pad2c[4];
    f32 x30; // 0x30
    char pad34[4];
    f32 z38; // 0x38
    char pad3c[0x58 - 0x3c];
    f32 x58; // 0x58
    char pad5c[4];
    f32 z60; // 0x60
    char pad64[0xa8 - 0x64];
    u16 kind_flags; // 0xa8, 1 = throw, 4 = pull
    char padaa[0xb0 - 0xaa];
    char *special; // 0xb0
};

struct WhipPad {
    nupad_s *pad; // 0x00
    char pad4[4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 stick; // 0x28
};

struct WhipUser {
    char pad0[0x8];
    char anim_packet[0x50 - 0x8]; // 0x08
    Unklb1x_606_640Tbl *model;    // 0x50
    char pad54[0x5a - 0x54];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    nuvec_s vel; // 0x68
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x19c - 0x8c];
    nuvec_s lower_position; // 0x19c
    char pad1a8[0x1fc - 0x1a8];
    u32 flags; // 0x1fc
    char pad200[0x246 - 0x200];
    u16 facing; // 0x246
    char pad248[0x24d - 0x248];
    u8 ground_flags; // 0x24d
    char pad24e[0x257 - 0x24e];
    u8 b257; // 0x257
    char pad258[0x94c - 0x258];
    nuvec_s v94c; // 0x94c
    nuvec_s v958; // 0x958
    nuvec_s v964; // 0x964
    char pad970[0x988 - 0x970];
    f32 f988;  // 0x988
    f32 timer; // 0x98c
    char pad990[0x998 - 0x990];
    f32 duration; // 0x998
    char pad99c[0x9a8 - 0x99c];
    WhipUser *target; // 0x9a8
    char pad9ac[0x9bc - 0x9ac];
    void *gizmo; // 0x9bc, whipper, blowup or opponent
    char pad9c0[0x9ca - 0x9c0];
    u16 angle9ca; // 0x9ca
    char pad9cc[0x9d0 - 0x9cc];
    i16 anim; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 stage; // 0x9d9
    char pad9da;
    i8 context; // 0x9db
    char pad9dc[0x9de - 0x9dc];
    i8 b9de; // 0x9de
    char pad9df[0x9e1 - 0x9df];
    u8 kind; // 0x9e1
    char pad9e2[0x9e4 - 0x9e2];
    u32 b0 : 3;       // 0x9e4
    u32 smashed : 1;  // bit 3
    u32 b4 : 2;       // bit 4
    u32 hit_done : 1; // bit 6
    u32 b7 : 1;       // bit 7
    u32 whole : 1;    // bit 8
    u32 b9 : 1;       // bit 9
    u32 b10 : 10;     // bit 10
    u32 placed : 1;   // bit 20
    u32 b21 : 11;     // bit 21
    char pad9e8[0xb64 - 0x9e8];
    void *queued; // 0xb64
    char padb68[0xb82 - 0xb68];
    u8 queued_type; // 0xb82
    char padb83[0x112c - 0xb83];
    WhipPad *pad; // 0x112c
    char pad1130[0x1440 - 0x1130];
    nuvec_s v1440; // 0x1440
    char pad144c[0x1534 - 0x144c];
    f32 f1534; // 0x1534
    char pad1538[0x15b0 - 0x1538];
    i16 character; // 0x15b0
};

#define WHIP(object) ((WhipUser *)(object))

struct Unklb1x00608980Obj {
    char pad0[0x50];
    CHARACTERMODEL_s *model;

    struct {
        char pad[0x24];
        char *p24;
    } *f54;

    char pad58[2];
    u16 angle;
    f32 x;
    f32 y;
    f32 z;
    char pad68[0x958 - 0x68];
    f32 f958;
    char pad95c[4];
    f32 f960;
    char pad964[0x9d0 - 0x964];
    i16 anim;
    char pad9d2[0x9e1 - 0x9d2];
    u8 mode;
    char pad9e2[2];
    u8 f9e4;
    char pad9e5[0x1440 - 0x9e5];
    f32 vx;
    f32 vy;
    f32 vz;
};
