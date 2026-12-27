// gameapi/unk_0060ec30.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005caa40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numath_types.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"

static f32 NuFabs(f32 f);

static f32 NuFdiv(f32 a, f32 b);

static f32 NuSinApprox(i32 angle);

// The rest of this TU is the Mac's GizBuildIt file (saga
// legoapi/gizmo/object/gizbuildit.cpp, .. GizBuildIts_RegisterGizmo
// 0x5ce220); callbacks named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZBUILDIT_s {
    char name[0x10];        // 0x00
    void *parts;            // 0x10
    void *p14;              // 0x14
    void *p18;              // 0x18
    nuvec_s v1c;            // 0x1c
    nuvec_s start_position; // 0x28
    nuvec_s position;       // 0x34
    f32 bounds_radius;      // 0x40
    f32 step_timer;         // 0x44
    f32 step_duration;      // 0x48
    f32 f4c;                // 0x4c
    f32 f50;                // 0x50
    f32 f54;                // 0x54
    i16 s58;                // 0x58
    u16 completion_score;   // 0x5a
    i16 s5c;                // 0x5c
    i16 s5e;                // 0x5e
    nuvec_s v60;            // 0x60
    f32 f6c;                // 0x6c
    u8 anim_object_count;   // 0x70
    u8 build_state;         // 0x71, 2 = complete
    u8 b72;                 // 0x72
    u8 built_object_count;  // 0x73
    u8 b74;                 // 0x74
    u8 b75;                 // 0x75

    union {
        struct {
            u8 b76_0 : 1;
            u8 turn_off_when_complete : 1; // 0x76 bit 1
        };

        u16 flags76; // 0x76
    };

    i16 s78;         // 0x78
    i16 room_index;  // 0x7a
    i16 s7c;         // 0x7c
    u16 active : 1;  // 0x7e
    u16 visible : 1; // 0x7e bit 1
    u16 b2 : 1;      // 0x7e bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1; // 0x7e bit 7, s7c needs resolving in PostLoad
    u16 b8 : 1;
    u16 b9 : 1; // 0x7e bit 9
} GIZBUILDIT;

typedef struct GIZBUILDITSYS_s {
    GIZBUILDIT *buildits; // 0x00
    u16 count;            // 0x04
    u16 max;              // 0x06
    u16 max_parts;        // 0x08
    void *p0c;            // 0x0c
    void *p10;            // 0x10
} GIZBUILDITSYS;

typedef struct GIZBUILDITPROGRESS_s {
    u32 complete[2]; // 0x00
    u32 active[2];   // 0x08
    u32 visible[2];  // 0x10
    u32 b9[2];       // 0x18
    u8 built[0x40];  // 0x20
} GIZBUILDITPROGRESS;

extern i32 g_unklb1x009604c8; // the build-it special move
extern void (*GizBuildIt_FinishFn)(GIZBUILDIT *buildit);

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 Player_HasFastBuild(GameObject_s *player);

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

void GameAnimSet_SetVisibility(void *parts, i32 visible);
struct GAMEANIMOBJPOOL_s;
union variptr_u;

GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
struct GAMEANIMSET_s;
struct GAMEANIMSYS_s;

GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

struct Byte71View {
    char pad0[0x71];
    char v;
};

extern GameObject_s *Player[8];

struct Unklb1x005cab70Table {
    char *entries;
    u16 count;
};

struct Unklb1x005cab70Obj {
    char pad0[0x47b8];
    Unklb1x005cab70Table *table;
};

// Not paired with a LIJ1 address: the functions here need it.
static GameObject_s *BuildItFindActiveBuilder(GIZBUILDIT *buildit) {
    i32 index;
    if (g_unklb1x009604c8 == -1) {
        return NULL;
    }
    for (index = 0; index < 8; ++index) {
        GameObject_s *player = Player[index];
        if (player != NULL && (player->b1fc & 0x80) && player->b9db == g_unklb1x009604c8 && player->techno == (TECHNO_s *)buildit) {
            return player;
        }
    }
    return NULL;
}

extern "C" {
    void NuMtxGetXAxis(numtx_s *m, nuvec_s *axis);

    void NuMtxGetYAxis(numtx_s *m, nuvec_s *axis);

    void NuMtxGetZAxis(numtx_s *m, nuvec_s *axis);

    NUMTX *NuSpecialGetDrawMtx(void *special);

    void NuSpecialSetDrawMtx(void *special, NUMTX *mtx);
}
extern i32 (*GizBuildit_AutoBuildPosFn)(void *context, nuvec_s *position, nuvec_s *result, u16 *angle);
extern nuvec_s g_unk009334b0;

// Not paired with a LIJ1 address: the functions here need it.
static f32 FUN_0060ec30(nuvec_s *axis) {
    nuvec_s normal;
    f32 vertical;
    NuVecNorm(&normal, axis);
    vertical = NuFabs(NuVecDot(&normal, &g_unk009334b0));
    f32 product = (1.0f - NuSinApprox(0x4000 - (i32)(vertical * -16384.0))) * vertical;
    f32 factor = 1.0f - product;
    return factor;
}

void GameAnimSet_SetVisibility(void *set, i32 visibility);

struct Unk5caf40Entry {
    char pad0[0x24];
    char *p24;
};

struct Unklb1x_5ca_f40Obj {
    char pad0[0x14];
    Unk5caf40Entry **entries;
    char pad18[0x70 - 0x18];
    u8 count;
    char pad71[2];
    u8 index;
};

extern WORLDINFO_s *WORLD;

// Build-it anim pieces: the object list of a GIZBUILDIT's anim set.
struct BuildItAnimData {
    NUMTX start_mtx; // 0x00
    NUMTX end_mtx;   // 0x40
    NUMTX draw_mtx;  // 0x80
    f32 wobble_time; // 0xc0
    u8 wobble_axis;  // 0xc4
    u8 pad_c5;
    u8 was_drawn; // 0xc6
    u8 pad_c7;
};

struct BuildItPiece {
    BuildItPiece *next; // 0x00
    u32 special;        // 0x04, nuhspecial_s starts here
    u8 pad8[0x24 - 8];
    BuildItAnimData *data; // 0x24
};

extern "C" {
    void NuMtxToQuat(numtx_s *m, nuquat_s *q);

    void NuQuatSlerp(nuquat_s *out, nuquat_s *from, nuquat_s *to, f32 t);

    void NuQuatToMtx(nuquat_s *quat, numtx_s *out);
}

// Flies a piece towards its place while the player builds.
// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x005caf90(GIZBUILDIT *buildit, BuildItPiece *piece) {
    BuildItAnimData *data = piece->data;
    f32 progress = 1.0f - NuFdiv(buildit->step_timer, buildit->step_duration);
    NUMTX *draw;
    NUMTX result;
    NUMTX from;
    NUMTX to;
    NUQUAT rotation;
    NUQUAT from_rotation;
    NUQUAT to_rotation;
    nuvec_s from_position;
    nuvec_s to_position;
    nuvec_s position;
    if (GizBuildit_AutoBuildPosFn != NULL) {
        draw = NuSpecialGetDrawMtx(&piece->special);
        GizBuildit_AutoBuildPosFn(NULL, &buildit->start_position, &position, NULL);
        draw->m30 = position.x;
        draw->m31 = position.y;
        draw->m32 = position.z;
    } else {
        draw = NuSpecialGetDrawMtx(&piece->special);
    }
    if (progress > 0.0f) {
        from = *draw;
        from.m30 = from.m31 = from.m32 = 0.0f;
        to = data->end_mtx;
        to.m30 = to.m31 = to.m32 = 0.0f;
        NuMtxToQuat(&from, &from_rotation);
        NuMtxToQuat(&to, &to_rotation);
        NuQuatSlerp(&rotation, &from_rotation, &to_rotation, progress);
        NuQuatToMtx(&rotation, &result);
        from_position = *(nuvec_s *)&draw->m30;
        to_position = *(nuvec_s *)&data->end_mtx.m30;
        result.m30 = (to_position.x - from_position.x) * progress + from_position.x;
        result.m31 = (to_position.y - from_position.y) * progress + from_position.y + NuSinApprox((i32)(progress * 32768.0)) * (f64)0.1f;
        result.m32 = (to_position.z - from_position.z) * progress + from_position.z;
        *draw = result;
    }
    if (buildit->p18 != NULL) {
        data->draw_mtx = *draw;
    } else {
        NuSpecialSetDrawMtx(&piece->special, draw);
    }
}

#define BUILDIT_OF(o) ((GIZBUILDIT *)(o)->techno)

#define BUILDIT_DATA(o, i) (((BuildItPiece **)BUILDIT_OF(o)->p14)[i]->data)

// Register swap: the original keeps player in edi and build_amount in esi.
// Not paired with a LIJ1 address: the functions here need it.
f32 GizBuildItMul(GameObject_s *player) {
    if ((player->b1fc & 0x80) && Player_HasFastBuild(player)) {
        return 3.0f;
    }
    GIZBUILDIT *buildit;
    i32 amount;
    i32 completed;
    i32 total;
    amount = player->b9da;
    buildit = (GIZBUILDIT *)player->techno;
    completed = buildit->built_object_count - amount;
    total = buildit->anim_object_count;
    if (completed + amount >= (total + completed) / 2) {
        amount = total - completed - amount;
    }
    if (amount > 10) {
        amount = 10;
    } else if (amount < 0) {
        amount = 0;
    }
    return (f64)amount / 10.0 + 1.0;
}

// Not paired with a LIJ1 address: the functions here need it.
void ReleaseBuildIt(GameObject_s *player, i32 blend) {
    if (g_unklb1x009604c8 != -1 && player->b9db == g_unklb1x009604c8) {
        player->b9db = -1;
        GameCam_Blend(g_unk00933024, 0.5f, blend ? 0.6f : 0.0f, 1);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_PostLoad(void *world, void *sys_ptr) {
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZBUILDIT *buildit = sys->buildits;
    for (i32 i = 0; i < sys->count; i++, buildit++) {
        if (buildit->b7) {
            buildit->s7c = GizmoBlowupGetTypeFromNameTableId((WORLDINFO_s *)world, buildit->s7c);
            buildit->b7 = 0;
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void *GizBuildIts_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZBUILDITSYS));
    sys->max = world->current_level->max_buildits;
    sys->max_parts = world->current_level->max_buildit_objects;
    sys->buildits = (GIZBUILDIT *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZBUILDIT));
    sys->p0c = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 200, sys->max_parts);
    sys->p10 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max_parts * 4);
    for (i32 i = 0; i < sys->max; i++) {
        sys->buildits[i].parts = GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->p0c, world->game_anim_sys);
    }
    world->giz_buildit_sys = sys;
    return sys;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
    if (buildit != NULL) {
        GameAnimSet_SetVisibility(buildit->parts, visible);
        buildit->visible = visible != 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizBuildit_SetVisibility((GIZBUILDIT *)gizmo->object, visible);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
nuvec_s *GizmoBuildit_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZBUILDIT *)gizmo->object)->position;
    }
    return NULL;
}

typedef struct BUILDITANIMOBJ_s {
    struct BUILDITANIMOBJ_s *next; // 0x00
    u32 special;                   // 0x04, inline nuhspecial_s
    u8 pad8[0x10 - 8];
    void *p10;       // 0x10
    void *p14;       // 0x14
    f32 start_frame; // 0x18
    f32 end_frame;   // 0x1c
    u32 pad20;
    BuildItAnimData *data; // 0x24
} BUILDITANIMOBJ;

typedef struct BUILDITANIMSET_s {
    u8 pad0[0x24];
    BUILDITANIMOBJ *objects; // 0x24
} BUILDITANIMSET;

extern "C" void *memset(void *, int, unsigned int);

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);
struct NUGSCN_s;
struct nuvec_s;

i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *pos);

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO_s *world) {
    buildit->active = 1;
    buildit->visible = 1;
    buildit->b9 = 0;
    buildit->start_position = buildit->position = buildit->v1c;
    buildit->bounds_radius = NuSinApprox(0x6000);
    if (buildit->parts != NULL && ((BUILDITANIMSET *)buildit->parts)->objects != NULL) {
        BUILDITANIMOBJ *object;
        f32 span;
        f32 span_z;

        struct {
            nuvec_s start_max;
            nuvec_s start_min;
            nuvec_s end_max;
            nuvec_s end_min;
        } box;

        box.start_min.x = box.end_min.x = 1000000000.0f;
        box.start_max.x = box.end_max.x = -1000000000.0f;
        box.start_min.y = box.end_min.y = 1000000000.0f;
        box.start_max.y = box.end_max.y = -1000000000.0f;
        box.start_min.z = box.end_min.z = 1000000000.0f;
        box.start_max.z = box.end_max.z = -1000000000.0f;
        for (object = ((BUILDITANIMSET *)buildit->parts)->objects; object != NULL; object = object->next) {
            NUMTX evaluated;
            BuildItAnimData *data = object->data;
            memset(data, 0, 0xc8);
            EvalAnim((nuhspecial_s *)&object->special, object->start_frame, &evaluated, 1);
            data->start_mtx = evaluated;
            if (buildit->p18 != NULL) {
                data->start_mtx.m30 -= ((GIZBUILDIT *)buildit->p18)->v1c.x;
                data->start_mtx.m31 -= ((GIZBUILDIT *)buildit->p18)->v1c.y;
                data->start_mtx.m32 -= ((GIZBUILDIT *)buildit->p18)->v1c.z;
                NuMtxRotateY(&data->start_mtx, (u16)buildit->s78);
                data->start_mtx.m30 = buildit->v1c.x + data->start_mtx.m30;
                data->start_mtx.m31 = buildit->v1c.y + data->start_mtx.m31;
                data->start_mtx.m32 = buildit->v1c.z + data->start_mtx.m32;
                data->draw_mtx = data->start_mtx;
            }
            EvalAnim((nuhspecial_s *)&object->special, object->end_frame, &evaluated, 1);
            data->end_mtx = evaluated;
            if (buildit->p18 != NULL) {
                data->end_mtx.m30 -= ((GIZBUILDIT *)buildit->p18)->v1c.x;
                data->end_mtx.m31 -= ((GIZBUILDIT *)buildit->p18)->v1c.y;
                data->end_mtx.m32 -= ((GIZBUILDIT *)buildit->p18)->v1c.z;
                NuMtxRotateY(&data->end_mtx, (u16)buildit->s78);
                data->end_mtx.m30 = buildit->v1c.x + data->end_mtx.m30;
                data->end_mtx.m31 = buildit->v1c.y + data->end_mtx.m31;
                data->end_mtx.m32 = buildit->v1c.z + data->end_mtx.m32;
            }
            if (data->start_mtx.m30 < box.start_min.x) {
                box.start_min.x = data->start_mtx.m30;
            }
            if (data->start_mtx.m30 > box.start_max.x) {
                box.start_max.x = data->start_mtx.m30;
            }
            if (data->start_mtx.m31 < box.start_min.y) {
                box.start_min.y = data->start_mtx.m31;
            }
            if (data->start_mtx.m31 > box.start_max.y) {
                box.start_max.y = data->start_mtx.m31;
            }
            if (data->start_mtx.m32 < box.start_min.z) {
                box.start_min.z = data->start_mtx.m32;
            }
            if (data->start_mtx.m32 > box.start_max.z) {
                box.start_max.z = data->start_mtx.m32;
            }
            if (data->end_mtx.m30 < box.end_min.x) {
                box.end_min.x = data->end_mtx.m30;
            }
            if (data->end_mtx.m30 > box.end_max.x) {
                box.end_max.x = data->end_mtx.m30;
            }
            if (data->end_mtx.m31 < box.end_min.y) {
                box.end_min.y = data->end_mtx.m31;
            }
            if (data->end_mtx.m31 > box.end_max.y) {
                box.end_max.y = data->end_mtx.m31;
            }
            if (data->end_mtx.m32 < box.end_min.z) {
                box.end_min.z = data->end_mtx.m32;
            }
            if (data->end_mtx.m32 > box.end_max.z) {
                box.end_max.z = data->end_mtx.m32;
            }
            data->wobble_time = 0.2f;
        }
        buildit->start_position.x = (box.start_max.x + box.start_min.x) * 0.5;
        buildit->start_position.y = (box.start_min.y + box.start_max.y) * 0.5;
        buildit->start_position.z = (box.start_min.z + box.start_max.z) * 0.5;
        span = box.start_max.x - box.start_min.x;
        span_z = box.start_max.z - box.start_min.z;
        if (span > span_z) {
            buildit->bounds_radius = span;
        } else {
            buildit->bounds_radius = span_z;
        }
        buildit->bounds_radius *= NuSinApprox(0x6000);
        buildit->position.x = (box.end_max.x + box.end_min.x) * 0.5;
        buildit->position.y = (box.end_min.y + box.end_max.y) * 0.5;
        buildit->position.z = (box.end_min.z + box.end_max.z) * 0.5;
    }
    if (buildit->s58 != 0) {
        buildit->flags76 |= 1;
    } else {
        buildit->flags76 &= 0xfffe;
    }
    buildit->build_state = 0;
    buildit->built_object_count = 0;
    if (world != NULL) {
        buildit->room_index = world->scn140 != NULL ? NuPortalWhichRoom((NUGSCN_s *)world->scn140, &buildit->v1c) : -1;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_Reset(void *world, void *sys_ptr, void *progress_ptr) {
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
    GIZBUILDIT *buildit = sys->buildits;
    for (i32 i = 0; i < sys->count; i++, buildit++) {
        GizBuildit_Reset(buildit, (WORLDINFO_s *)world);
        if (progress != NULL && i < 64) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            buildit->build_state = (progress->complete[word] & bit) ? 2 : 0;
            buildit->visible = (progress->visible[word] & bit) != 0;
            buildit->active = (progress->active[word] & bit) != 0;
            buildit->b9 = (progress->b9[word] & bit) != 0;
            buildit->built_object_count = progress->built[i];
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZBUILDIT *buildit = sys->buildits;
    for (i32 i = 0; i < sys->count; i++, buildit++) {
        buildit->b2 = 0;
        buildit->b72 = 0;
    }
}

void GizBuildIts_Draw(void *world, void *sys, f32 dt);

struct Unk6108a0Obj {
    char pad0[0x16];
    u8 b16;
};

struct KPAnimData {
    char pad0[0x40];
    numtx_s end_mtx;
};

struct KPObj {
    KPObj *next;
    u32 special;
    char pad8[0x24 - 8];
    KPAnimData *data;
};

struct KPAnimSet {
    char pad0[0x24];
    KPObj *objects;
};

struct KPAddPart {
    numtx_s *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc[2];
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    u32 pad20;
    void *special;
    u32 pad28;
    u32 flags;
    u32 pad30[3];
    void *impact_fn;
    u32 pad40[(0x50 - 0x40) / 4];
    void *stop_fn;
    u32 pad54;
    void *draw_fn;
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;
    u32 pada0[(0xd4 - 0xa0) / 4];
    u8 flicker_flags;
    u8 padd5a;
    u8 padd5b;
    u8 padd5c;
};

struct KPPart {
    char pad0[0x100];
    f32 time_remaining;
};

extern f32 FRAMETIME;

// Not paired with a LIJ1 address: the functions here need it.
i32 GizBuildIts_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_buildits;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->buildits[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->buildits[i]);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
char *GizmoBuildit_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZBUILDIT *)gizmo->object)->name : NULL;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 GizmoBuildit_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    GIZBUILDIT *buildit = (GIZBUILDIT *)gizmo->object;
    if (((buildit->visible && buildit->active) || b != 0) && buildit->build_state == 2) {
        return 1;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
char *GizmoBuildit_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Finished";
}

// Not paired with a LIJ1 address: the functions here need it.
i32 GizmoBuildit_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// Not paired with a LIJ1 address: the functions here need it.
void *GizBuildIts_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZBUILDITPROGRESS));
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_ClearProgress(void *world, void *progress_ptr) {
    GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->complete, 0, sizeof(progress->complete));
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
        memset(progress->b9, 0, sizeof(progress->b9));
        memset(progress->built, 0, sizeof(progress->built));
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    GizBuildIts_ClearProgress(NULL, progress);
    GIZBUILDIT *buildit = sys->buildits;
    for (i32 i = 0; i < sys->count; i++, buildit++) {
        if (i >= 64) {
            break;
        }
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        if (buildit->build_state != 0) {
            progress->complete[word] |= bit;
        }
        if (!buildit->visible) {
            progress->visible[word] &= ~bit;
        }
        if (!buildit->active) {
            progress->active[word] &= ~bit;
        }
        if (buildit->b9) {
            progress->b9[word] |= bit;
        }
        progress->built[i] = buildit->built_object_count;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIt_Finish(GIZBUILDIT *buildit) {
    buildit->build_state = 2;
    if (buildit->turn_off_when_complete) {
        if (buildit->p18 == NULL) {
            GameAnimSet_SetVisibility(buildit->parts, 0);
        }
        buildit->visible = 0;
    }
    if (GizBuildIt_FinishFn != NULL) {
        GizBuildIt_FinishFn(buildit);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GameObject_s *player) {
    buildit->step_duration = 0.3f;
    if (player != NULL) {
        buildit->step_duration /= GizBuildItMul(player);
    }
    buildit->step_timer = buildit->step_duration;
}

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

void GizmoFileReadGameAnimSet(void *set, void *world, void *fn, u8 version, char *type_name, char *name);

i32 GizmoBlowupGetNameTableId(char *name);

struct Unklb1x_5cd_0b0Mat {
    u8 b[0x40];
};

struct Unklb1x_5cd_0b0Obj {
    u8 pad0[0x24];
    Unklb1x_5cd_0b0Mat *mat;
};

struct Unklb1x_5cc_ee0InstAnim {
    u8 pad0[0x4c];
    f32 ltime; // 0x4c
    u32 flags; // 0x50, 1 playing
};

struct Unklb1x_5cc_ee0Part {
    u8 pad0[0x10];
    Unklb1x_5cc_ee0InstAnim *instance_animation; // 0x10
    u8 pad14[4];
    f32 start_frame; // 0x18
    u8 pad1c[0x24 - 0x1c];
    BuildItAnimData *data; // 0x24
};

struct Unklb1x_5cc_ee0Obj {
    u8 pad0[0x10];
    void *set;
    Unklb1x_5cc_ee0Part **parts;
    u32 p18;
    u8 pad1c[0x44 - 0x1c];
    f32 f44;
    f32 f48;
    u8 pad4c[0x70 - 0x4c];
    u8 count;
    u8 b71;
    u8 b72;
    u8 cur;
    u8 pad74[0x7e - 0x74];
    u16 flags;
};

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

// Not paired with a LIJ1 address: the functions here need it.
i32 GizBuildIts_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    char name[0x10];
    char blowup_name[32];
    i32 total = 0;
    u8 version = EdFileReadChar();
    sys->count = EdFileReadShort();
    if (sys->count != 0) {
        GIZBUILDIT *b = sys->buildits;
        for (i32 i = 0; i < sys->count; i++, b++) {
            EdFileRead(b->name, 0x10);
            EdFileReadNuVec(&b->v1c);
            GizmoFileReadGameAnimSet(b->parts, world, NULL, version, "GizBuildit", b->name);
            b->f4c = EdFileReadFloat();
            if (version <= 6) {
                EdFileReadFloat();
            }
            b->completion_score = EdFileReadShort();
            b->s58 = EdFileReadShort();
            b->b74 = EdFileReadChar();
            b->b75 = EdFileReadChar();
            if (version > 9) {
                b->f54 = EdFileReadFloat();
            } else {
                b->f54 = 1.0f;
            }
            if (version >= 6) {
                b->f50 = EdFileReadFloat();
            }
            b->s7c = -1;
            if (version >= 7) {
                if (version >= 8) {
                    i32 len = EdFileReadChar();
                    if (len != 0) {
                        EdFileRead(blowup_name, len);
                        b->s7c = GizmoBlowupGetNameTableId(blowup_name);
                        if (b->s7c != -1) {
                            b->b7 = 1;
                        }
                    }
                } else {
                    b->s7c = EdFileReadShort();
                }
                b->s5c = EdFileReadShort();
                b->s5e = EdFileReadShort();
                EdFileReadNuVec(&b->v60);
            }
            if (version >= 9) {
                b->f6c = EdFileReadFloat();
            } else if (world->area != NULL && (world->area->flags & 1)) {
                b->f6c = 12.0f;
            } else {
                b->f6c = 1.75f;
            }
            if (version < 4) {
                b->flags76 = EdFileReadChar();
                if (version >= 2) {
                    if (EdFileReadChar()) {
                        b->flags76 |= 0x40;
                    }
                    if (version >= 3 && EdFileReadChar()) {
                        b->flags76 |= 0x80;
                    }
                }
            } else {
                b->flags76 = EdFileReadShort();
            }
            if (version > 4) {
                b->s78 = EdFileReadShort();
                if (EdFileReadChar()) {
                    EdFileRead(name, 0x10);
                    for (i32 j = 0; j < sys->count; j++) {
                        if (!NuStrICmp(sys->buildits[j].name, name)) {
                            b->p18 = &sys->buildits[j];
                            b->active = 1;
                            b->visible = 1;
                            break;
                        }
                    }
                }
            }
            b->anim_object_count = 0;
            b->p14 = &((void **)sys->p10)[total];
            for (BUILDITANIMOBJ *obj = ((BUILDITANIMSET *)b->parts)->objects; obj != NULL; obj = obj->next) {
                if ((obj->p14 != NULL && obj->p10 != NULL) || (b->flags76 & 0x40)) {
                    ((void **)b->p14)[b->anim_object_count] = obj;
                    b->anim_object_count++;
                    total++;
                }
            }
            GizBuildit_Reset(b, world);
        }
    }
    return 1;
}
struct SetPosSpecial;

void NuSpecialSetDrawPos(SetPosSpecial *special, f32 *position);

i32 GameAnimSet_JumpToStart(struct GAMEANIMSET_s *set);

// Not paired with a LIJ1 address: the functions here need it.
void GizmoBuildit_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    GIZBUILDIT *buildit = (GIZBUILDIT *)gizmo->object;
    buildit->active = active != 0;
    if (!buildit->active) {
        return;
    }
    if (buildit->flags76 & 0x200) {
        buildit->b9 = 0;
    }
    if (buildit->p18 == NULL) {
        GameAnimSet_JumpToStart((struct GAMEANIMSET_s *)buildit->parts);
    }
    i32 reward_released = buildit->b9;
    GizBuildit_Reset(buildit, NULL);
    buildit->b9 = reward_released != 0;
    if (!(buildit->flags76 & 0x40) || GizBuildit_AutoBuildPosFn == NULL) {
        return;
    }
    nuvec_s position;
    if (!GizBuildit_AutoBuildPosFn(NULL, &buildit->start_position, &position, NULL)) {
        return;
    }
    buildit->step_timer = buildit->step_duration = 0.3f;
    for (i32 i = 0; i < buildit->anim_object_count; i++) {
        if (buildit->p18 != NULL) {
            BuildItAnimData *data = ((BUILDITANIMOBJ **)buildit->p14)[i]->data;
            *(nuvec_s *)&data->draw_mtx.m30 = position;
        } else {
            NuSpecialSetDrawPos((SetPosSpecial *)&((BUILDITANIMOBJ **)buildit->p14)[i]->special, &position.x);
        }
        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], &position);
    }
}

extern "C" {
    nuvec_s *NuSpecialGetPos(void *special);

    nuvec_s *NuSpecialGetDrawPos(void *special);

    NUMTX *NuSpecialGetMtx(void *special);

    void NuSpecialSetVisibility(void *special, i32 visible);

    i32 NuSpecialGetOnScreenFn(void *special);

    void NuSpecialUpdate(void *special);
}
void EvalAnim2(nuhspecial_s *special, f32 frame);

void Hint_SetComplete(i32 id);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32);

void NewBuzz(nupad_s *pad, f32 duration, i32);

void NewBuzzFrames(nupad_s *pad, i32 frames, i32);

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

i32 ReleaseHearts(void); // Mac: ReleaseHearts

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 flags);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *position);

i32 ObjHitObj(GameObject_s *a, GameObject_s *obj, i32 b, i32 c, i32 d, i32 e);
extern i32 g_unklb1x00960da4; // the build-it hint
extern u32 g_unk00933130;     // special button
extern f32 GIZBUILDITWOBBLEJUMPHEIGHT;
extern f32 BuilditHopSfxWait;
extern void (*g_unklb1x00abe20c)(GIZBUILDIT *buildit);

// A set piece with its running animation (Unklb1x_5cc_ee0Part with the special).
struct BuildItAnimPiece {
    BuildItAnimPiece *next;                      // 0x00
    u32 special;                                 // 0x04, nuhspecial_s starts here
    u8 pad8[0x10 - 8];                           // 0x08
    Unklb1x_5cc_ee0InstAnim *instance_animation; // 0x10
    u8 pad14[0x1c - 0x14];                       // 0x14
    f32 end_frame;                               // 0x1c
    u8 pad20[4];                                 // 0x20
    BuildItAnimData *data;                       // 0x24
};

#define BUILDIT_PIECES(b) ((BuildItAnimPiece **)(b)->p14)

// Runs the finish hop, the building itself and the wobble of loose pieces.
// Not paired with a LIJ1 address: the functions here need it.
void GizBuildIts_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
    static i32 shown_piece = -1;
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
    GIZBUILDIT *buildit;
    nuvec_s displacement;
    nuvec_s reward_direction;
    nuvec_s finish_position;
    nuvec_s axis;
    nuvec_s centre;
    NUMTX matrix;
    i32 index;
    if (sys == NULL) {
        return;
    }
    if (BuilditHopSfxWait > 0.0f) {
        BuilditHopSfxWait -= FRAMETIME;
    }
    buildit = sys->buildits;
    for (index = 0; index < sys->count; ++index, ++buildit) {
        if (!buildit->visible || !buildit->active || buildit->parts == NULL || buildit->anim_object_count == 0) {
            continue;
        }
        f32 progress;
        f32 amount;
        if (buildit->build_state == 1) {
            f32 timer = buildit->step_timer + FRAMETIME;
            i32 i;
            buildit->step_timer = timer;
            if (timer >= 0.6f) {
                i32 hearts;
                Hint_SetComplete(g_unklb1x00960da4);
                GizBuildIt_Finish(buildit);
                NuVecAdd(&finish_position, &buildit->position, &buildit->v60);
                GameAudio_PlaySfx(0x4d, &finish_position, 0, 0);
                NewRumbleAllPlayers(0.75f, 0.1f, 0, 0);
                GameCam_Judder(g_unk00933024, -0.4f, 0, NULL);
                if (!buildit->b9) {
                    buildit->b9 = 1;
                    hearts = ReleaseHearts();
                    if (buildit->completion_score > 0 || hearts != 0) {
                        NuVecRotateX(&reward_direction, &g_unk009334b0, (u16)buildit->s5c);
                        NuVecRotateY(&reward_direction, &reward_direction, (u16)buildit->s5e);
                        AddPickups(buildit->completion_score, hearts, 0, 0, &finish_position, &reward_direction, 2.0f, -1, 1.75f,
                                   2000000.0f, NULL, 1, 0);
                    }
                }
                if (buildit->s7c != -1) {
                    GizmoBlowUpTypeBlowUp(world, buildit->s7c, &buildit->position);
                    GameAnimSet_SetVisibility(buildit->parts, 0);
                }
                progress = 1.0f;
            } else {
                f32 ratio = (f64)timer / (f64)0.6f;
                progress = ratio;
            }
            for (i = 0; i < buildit->anim_object_count; ++i) {
                BuildItAnimPiece *piece = BUILDIT_PIECES(buildit)[i];
                BuildItAnimData *data = piece->data;
                if (buildit->p18 != NULL) {
                    finish_position = *(nuvec_s *)&data->end_mtx.m30;
                } else {
                    finish_position = *NuSpecialGetPos(&piece->special);
                }
                amount = NuSinApprox((i32)(progress * 32768.0)) * (f64)0.2f;
                if (buildit->flags76 & 1) {
                    displacement.x = displacement.y = 0.0f;
                    displacement.z = amount;
                    NuVecRotateY(&displacement, &displacement, (i32)((u32)(u16)buildit->s58 << 16) / 360);
                } else {
                    displacement.x = displacement.z = 0.0f;
                    displacement.y = amount;
                }
                NuVecAdd(&finish_position, &finish_position, &displacement);
                if (buildit->p18 != NULL) {
                    *(nuvec_s *)&data->draw_mtx.m30 = finish_position;
                } else {
                    NuSpecialSetDrawPos((SetPosSpecial *)&piece->special, &finish_position.x);
                }
            }
        } else if (buildit->build_state == 0) {
            f32 buzz_time = 0.0f;
            i32 buzz_frames = 0;
            f32 previous_timer;
            f32 timer;
            if (buildit->flags76 & 0x40) {
                if (GizBuildit_AutoBuildPosFn != NULL) {
                    u16 facing;
                    if (GizBuildit_AutoBuildPosFn(world, &buildit->start_position, &centre, &facing) != 0) {
                        i32 i;
                        for (i = buildit->anim_object_count - 1; i >= buildit->built_object_count; --i) {
                            if (buildit->p18 != NULL) {
                                BuildItAnimData *data = BUILDIT_PIECES(buildit)[i]->data;
                                *(nuvec_s *)&data->draw_mtx.m30 = buildit->start_position;
                            } else if (i == buildit->built_object_count) {
                                if (i != shown_piece) {
                                    NuSpecialSetVisibility(&BUILDIT_PIECES(buildit)[i]->special, 1);
                                    shown_piece = i;
                                }
                            } else {
                                NuSpecialSetVisibility(&BUILDIT_PIECES(buildit)[i]->special, 0);
                            }
                        }
                        buildit->b72 = 1;
                    }
                }
                previous_timer = buildit->step_timer;
                timer = buildit->step_timer - FRAMETIME;
                buildit->step_timer = timer;
                if (timer <= 0.0f) {
                    BuildItAnimPiece *piece = BUILDIT_PIECES(buildit)[buildit->built_object_count];
                    if (buildit->p18 != NULL) {
                        BuildItAnimData *data = piece->data;
                        data->draw_mtx = data->end_mtx;
                        GameAudio_PlaySfx(0x4e, (nuvec_s *)&data->draw_mtx.m30, 0, 0);
                    } else {
                        NuSpecialSetVisibility(&piece->special, 1);
                        if (piece->instance_animation != NULL) {
                            piece->instance_animation->flags &= ~1;
                            piece->instance_animation->ltime = piece->end_frame;
                            EvalAnim2((nuhspecial_s *)&piece->special, piece->instance_animation->ltime);
                        }
                        GameAudio_PlaySfx(0x4e, NuSpecialGetDrawPos(&piece->special), 0, 0);
                        NuSpecialSetDrawPos((SetPosSpecial *)&piece->special, &NuSpecialGetPos(&piece->special)->x);
                    }
                    ++buildit->built_object_count;
                    if (buildit->built_object_count == buildit->anim_object_count) {
                        i32 i;
                        buildit->step_timer = 0.0f;
                        buildit->b72 = 0;
                        buildit->build_state = 1;
                        for (i = 0; i < buildit->anim_object_count; ++i) {
                            BuildItAnimData *data = BUILDIT_PIECES(buildit)[i]->data;
                            AddGameDebris((APIDEBRISSYS_s *)world->p138, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                          (nuvec_s *)&data->end_mtx.m30);
                        }
                    } else if (g_unklb1x00abe20c != NULL) {
                        g_unklb1x00abe20c(buildit);
                    }
                } else {
                    BuildItAnimPiece *piece = BUILDIT_PIECES(buildit)[buildit->built_object_count];
                    if (previous_timer == buildit->step_duration) {
                        AddGameDebris((APIDEBRISSYS_s *)world->p138, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                      NuSpecialGetDrawPos(&piece->special));
                    }
                    FUN_lb1x005caf90(buildit, (BuildItPiece *)piece);
                }
            } else if (buildit->b72 != 0) {
                GameObject_s *builder = BuildItFindActiveBuilder(buildit);
                previous_timer = buildit->step_timer;
                timer = buildit->step_timer - FRAMETIME;
                buildit->step_timer = timer;
                if (timer <= 0.0f) {
                    BuildItAnimPiece *piece = BUILDIT_PIECES(buildit)[buildit->built_object_count];
                    if (buildit->p18 != NULL) {
                        BuildItAnimData *data = piece->data;
                        data->draw_mtx = data->end_mtx;
                        GameAudio_PlaySfx(0x4e, (nuvec_s *)&data->draw_mtx.m30, 0, 0);
                    } else {
                        NuSpecialSetVisibility(&piece->special, 1);
                        piece->instance_animation->flags &= ~1;
                        piece->instance_animation->ltime = piece->end_frame;
                        EvalAnim2((nuhspecial_s *)&piece->special, piece->instance_animation->ltime);
                        GameAudio_PlaySfx(0x4e, NuSpecialGetDrawPos(&piece->special), 0, 0);
                    }
                    ++buildit->built_object_count;
                    if (buildit->built_object_count == buildit->anim_object_count) {
                        i32 i;
                        buildit->step_timer = 0.0f;
                        buildit->build_state = 1;
                        for (i = 0; i < buildit->anim_object_count; ++i) {
                            BuildItAnimData *data = BUILDIT_PIECES(buildit)[i]->data;
                            AddGameDebris((APIDEBRISSYS_s *)world->p138, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                          (nuvec_s *)&data->end_mtx.m30);
                        }
                        buzz_time = 0.1f;
                    } else {
                        GizBuildIt_SetStepTime(buildit, builder);
                        buzz_frames = 1;
                    }
                    if (builder != NULL) {
                        if (buzz_time > 0.0f) {
                            NewBuzz((nupad_s *)(*(void **)builder->p112c), buzz_time, 0);
                        } else if (buzz_frames != 0) {
                            NewBuzzFrames((nupad_s *)(*(void **)builder->p112c), buzz_frames, 0);
                        }
                        if (buildit->build_state == 0 &&
                            ((*(u32 *)((u8 *)builder->p112c + 4) & g_unk00933130) || (*(u32 *)((u8 *)builder + 0x1f8) & 0x40000))) {
                            builder->flags130c = ((~builder->flags130c ^ builder->flags130c) & 0x8000) ^ builder->flags130c;
                            if (builder->b9da < 10) {
                                ++builder->b9da;
                            }
                        } else {
                            ReleaseBuildIt(builder, buildit->build_state);
                            if ((BUILDIT_OF(builder)->flags76 & 0x80) &&
                                (builder->p1144 == NULL || !(*((u8 *)builder->p1144 + 0x14) & 1))) {
                                BUILDIT_OF(builder)->b72 = 0;
                                --BUILDIT_OF(builder)->built_object_count;
                                ObjHitObj(NULL, builder, 1, 0, 0, 1);
                            }
                        }
                    }
                } else {
                    BuildItAnimPiece *piece = BUILDIT_PIECES(buildit)[buildit->built_object_count];
                    if (previous_timer == buildit->step_duration) {
                        AddGameDebris((APIDEBRISSYS_s *)world->p138, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                      NuSpecialGetDrawPos(&piece->special));
                    }
                    if (buildit->p18 == NULL) {
                        NuSpecialSetVisibility(&piece->special, 0);
                    }
                }
            } else {
                GizBuildIt_SetStepTime(buildit, NULL);
                if (buildit->p18 == NULL) {
                    NuSpecialSetVisibility(&BUILDIT_PIECES(buildit)[buildit->built_object_count]->special, 1);
                }
            }
        }
        if (buildit->build_state != 0 || (buildit->flags76 & 0x40)) {
            continue;
        }
        {
            amount = (f64)0.1f - (buildit->anim_object_count - buildit->built_object_count) * (f64)0.002f;
            i32 i;
            if (amount < 0.01f) {
                amount = 0.01f;
            }
            if (!buildit->b2) {
                amount = (f64)amount * (f64)0.1f;
            }
            for (i = 0; i < buildit->anim_object_count; ++i) {
                BuildItAnimPiece *piece;
                BuildItAnimData *data;
                if (buildit->p18 != NULL && i < buildit->built_object_count) {
                    continue;
                }
                piece = BUILDIT_PIECES(buildit)[i];
                data = piece->data;
                if (buildit->p18 != NULL) {
                    matrix = data->start_mtx;
                } else {
                    matrix = *NuSpecialGetMtx(&piece->special);
                }
                if (data->wobble_time > 0.0f) {
                    f32 wobble_time = data->wobble_time - FRAMETIME;
                    data->wobble_time = wobble_time;
                    if (wobble_time <= 0.0f && BuilditHopSfxWait <= 0.0f && (buildit->b2 || qrand() < 0x8000)) {
                        GameAudio_PlaySfx(0x4f, &buildit->start_position, 0, 0);
                        BuilditHopSfxWait = (f64)qrand() * 1.5259021893143654e-05 * (f64)0.2f + (f64)0.1f;
                    }
                } else if (i >= buildit->built_object_count && ((buildit->p18 != NULL && data->was_drawn != 0) ||
                                                                (buildit->p18 == NULL && NuSpecialGetOnScreenFn(&piece->special) != 0))) {
                    if (qrand() * 1.5259021893143654e-05 < amount) {
                        data->wobble_time = 0.2f;
                        data->wobble_axis = (u8)(qrand() / 0x2aab);
                    }
                }
                if (data->wobble_time > 0.0f) {
                    progress = (f64)data->wobble_time / (f64)0.2f;
                    i32 angle = (i32)(NuSinApprox((i32)((1.0f - progress) * 65536.0)) * 3640.0);
                    if (data->wobble_axis & 1) {
                        angle = -angle;
                    }
                    if (data->wobble_axis == 0 || data->wobble_axis == 1) {
                        NuMtxGetXAxis(&matrix, &axis);
                        NuMtxPreRotateX(&matrix, (i32)(angle * FUN_0060ec30(&axis)));
                    } else if (data->wobble_axis == 2 || data->wobble_axis == 3) {
                        NuMtxGetYAxis(&matrix, &axis);
                        NuMtxPreRotateY(&matrix, (i32)(angle * FUN_0060ec30(&axis)));
                    } else {
                        NuMtxGetZAxis(&matrix, &axis);
                        NuMtxPreRotateZ(&matrix, (i32)(angle * FUN_0060ec30(&axis)));
                    }
                    matrix.m31 += NuSinApprox((i32)(progress * 32768.0)) * GIZBUILDITWOBBLEJUMPHEIGHT * buildit->f4c;
                }
                if (buildit->p18 != NULL) {
                    data->draw_mtx = matrix;
                } else {
                    NuSpecialSetDrawMtx(&piece->special, &matrix);
                    NuSpecialUpdate(&piece->special);
                }
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x009383cc
i32 buildit_gizmotype_id = -1;

// FUNCTION: LEGOINDY 0x006123d0
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id) {
    static char *name = "GizBuildit";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZBUILDITPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizBuildIts_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizBuildIts_AddGizmos;
    addtype.fns.early_update_fn = GizBuildIts_EarlyUpdate;
    addtype.fns.late_update_fn = GizBuildIts_LateUpdate;
    addtype.fns.draw_fn = GizBuildIts_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizmoBuildit_GetGizmoName;
    addtype.fns.get_output_fn = GizmoBuildit_GetOutput;
    addtype.fns.get_output_name_fn = GizmoBuildit_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizmoBuildit_GetNumOutputs;
    addtype.fns.activate_fn = GizmoBuildit_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = GizmoBuildit_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizmoBuildit_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = GizBuildIts_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizBuildIts_ClearProgress;
    addtype.fns.store_progress_fn = GizBuildIts_StoreProgress;
    addtype.fns.reset_fn = GizBuildIts_Reset;
    addtype.fns.reserve_buffer_space_fn = GizBuildIts_ReserveBufferSpace;
    addtype.fns.load_fn = GizBuildIts_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizBuildIts_PostLoad;
    addtype.fns.add_level_sfx_fn = NULL;
    buildit_gizmotype_id = type_id;
    return &addtype;
}

struct BuildItMoveBoltSys {
    char pad0[0xc];
    void (*stop_targeting)(GameObject_s *player, nuvec_s *position,
                           i32 flag); // 0x0c
};

#define BI_OFS(T, p, o) (*(T *)((u8 *)(p) + (o)))
