// gameapi/unk_005ca4a0.cpp: ported from lb1.
// gameapi/unk_lb1x005dfcf0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Ledge file (Ledges_Load ..
// Ledges_RegisterGizmo 0x5e0750, then the Ledge_* move code); callbacks
// named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i16 g_unk009349e4 = -1;
i16 g_unk009349e8 = -1;
i16 g_unk00934ab4 = -1;

typedef struct LEDGETYPE_s {
    char *name; // 0x00
    u8 pad4[0xa - 0x4];
    char code;            // 0x0a
    u8 straight;          // 0x0b
    nuvec_s v0c;          // 0x0c
    nuvec_s v18;          // 0x18
    u16 exit_angle;       // 0x24
    u16 arc_mid_angle;    // 0x26
    nuhspecial_s special; // 0x28
} LEDGETYPE;

LEDGETYPE LedgeTypes[8] = {{"ledge_5", {172, 248, 130, 0, 255, 255}, '8', 1, {-0.3048f}, {0.3048f}},
                           {"ledge_1", {188, 248, 130, 0, 255, 255}, '4', 1, {-0.1524f}, {0.1524f}},
                           {"ledge_2", {196, 248, 130, 0, 255, 255}, '2', 1, {-0.0762f}, {0.0762f}},
                           {"ledge_3", {80, 86, 131, 0, 255, 255}, 'i', 0, {-0.1524f}, {0.0f, 0.0f, -0.1524f}, 0x4000, 8192},
                           {"ledge_4", {64, 86, 131, 0, 255, 255}, 'o', 0, {-0.1524f}, {0.0f, 0.0f, 0.1524f}, 0xc000, 0x6000},
                           {"ledge_6", {252, 69, 131, 0, 255, 255}, 'e', 1, {-0.03048f}, {0.03048f}},
                           {"ledge_7", {192, 248, 130, 0, 255, 255}, '3', 1, {-0.1143f}, {0.1143f}},
                           {"ledge_8", {200, 248, 130, 0, 255, 255}, '1', 1, {-0.0381f}, {0.0381f}}};
f32 g_unk00934e50 = 2.0f;
i32 g_unk00934e54 = 1;

typedef struct LEDGE_s {
    char name[8];           // 0x00
    nuvec_s position;       // 0x08
    nuvec_s min;            // 0x14
    nuvec_s max;            // 0x20
    nuhspecial_s special;   // 0x2c, the ledge rides on this special
    nuvec_s local_position; // 0x38
    u16 angle;              // 0x44
    char code;              // 0x46
    u8 active : 1;          // 0x47
    u8 visible : 1;         // 0x47 bit 1
    u8 type;                // 0x48

    union {
        struct {
            u8 hot : 1;   // 0x49
            u8 b49_1 : 1; // 0x49 bit 1
            u8 b49_2 : 1; // 0x49 bit 2
        };

        u8 b49; // 0x49
    };

    i16 s4a;         // 0x4a
    i16 s4c;         // 0x4c
    u16 local_angle; // 0x4e
    u16 turn;        // 0x50
    u8 pad52[0x54 - 0x52];
} LEDGE;

typedef struct LEDGEPROGRESS_s {
    u32 active[8];  // 0x00
    u32 visible[8]; // 0x20
} LEDGEPROGRESS;

extern "C" i32 ShadowMode;
extern i32 g_unklb1x0096048c;
extern "C" GameObject_s *Player[8];

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

extern "C" i32 RotDiff(u16 current, u16 target);

struct Unk_GameObject1144 {
    u8 pad0[0x14];
    u8 flags14; // 0x14
};

extern "C" nuvec_s v001;
extern nugscn_s *area_scene;
extern "C" nugscn_s *things_scene;
static char *Ledge_OutputNames[2] = {"CanUse", "Occupied"};

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" u8 EdFileReadUnsignedChar(void);

i32 GizmoFileReadName(char *name);

i32 Ledges_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    char name[0x40];
    if (world->ledge_count == 0) {
        i32 version = EdFileReadInt();
        world->ledge_count = EdFileReadInt();
        for (i32 i = 0; i < world->ledge_count; i++) {
            memset(&world->ledges[i], 0, sizeof(LEDGE));
            EdFileRead(world->ledges[i].name, 8);
            EdFileReadNuVec(&world->ledges[i].position);
            world->ledges[i].angle = EdFileReadShort();
            world->ledges[i].code = EdFileReadChar();
            if (version >= 2) {
                world->ledges[i].s4a = EdFileReadShort();
                world->ledges[i].s4c = EdFileReadShort();
            } else {
                world->ledges[i].s4a = -1;
                world->ledges[i].s4c = -1;
            }
            if (version >= 3) {
                world->ledges[i].b49 = EdFileReadUnsignedChar();
            } else {
                world->ledges[i].b49 = 0;
            }
            if (version >= 4 && GizmoFileReadName(name)) {
                NuSpecialFind(world->scn140, &world->ledges[i].special, name, 1);
                EdFileReadNuVec(&world->ledges[i].local_position);
                world->ledges[i].local_angle = EdFileReadShort();
            }
            if (version < 5) {
                world->ledges[i].b49_1 = 1;
                world->ledges[i].b49_2 = 1;
            }
        }
        return 1;
    }
    return 0;
}

void *Ledges_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->ledges = NULL;
    world->ledge_count = 0;
    if (world->current_level->max_ledges > 0) {
        world->ledges = (LEDGE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_ledges * sizeof(LEDGE));
    }
    return world->ledges;
}

static void Ledge_Reset(LEDGE *ledge) {
    nuvec_s v;
    i32 i;
    for (i = 0; i < 8; i++) {
        if (ledge->code == LedgeTypes[i].code) {
            ledge->type = i;
            break;
        }
    }
    if (i == 8) {
        ledge->type = 2;
        ledge->code = LedgeTypes[2].code;
    }
    ledge->min.x = ledge->min.y = ledge->min.z = 999.0f;
    ledge->max.x = ledge->max.y = ledge->max.z = -999.0f;
    for (i = 0; i < 2; i++) {
        NuVecRotateY(&v, i == 0 ? &LedgeTypes[ledge->type].v0c : &LedgeTypes[ledge->type].v18, ledge->angle);
        if (v.x < ledge->min.x) {
            ledge->min.x = v.x;
        }
        if (v.x > ledge->max.x) {
            ledge->max.x = v.x;
        }
        if (v.y < ledge->min.y) {
            ledge->min.y = v.y;
        }
        if (v.y > ledge->max.y) {
            ledge->max.y = v.y;
        }
        if (v.z < ledge->min.z) {
            ledge->min.z = v.z;
        }
        if (v.z > ledge->max.z) {
            ledge->max.z = v.z;
        }
    }
    ledge->min.x -= 0.05f;
    ledge->min.y -= 0.05f;
    ledge->min.z -= 0.05f;
    ledge->max.x += 0.05f;
    ledge->max.y += 0.05f;
    ledge->max.z += 0.05f;
    NuVecAdd(&ledge->min, &ledge->min, &ledge->position);
    NuVecAdd(&ledge->max, &ledge->max, &ledge->position);
    ledge->active = 1;
    ledge->visible = 1;
    ledge->turn = 0;
}

void Ledge_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((LEDGE *)gizmo->object)->visible = visible != 0;
    }
}

void Ledge_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((LEDGE *)gizmo->object)->active = active != 0;
    }
}

void Ledges_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
    if (world == NULL) {
        return;
    }
    for (i32 i = 0; i < 8; i++) {
        LEDGETYPE *type = &LedgeTypes[i];
        memset(&type->special, 0, sizeof(nuhspecial_s));
        if ((world->scn140 == NULL || !NuSpecialFind(world->scn140, &type->special, type->name, 1)) &&
            (area_scene == NULL || !NuSpecialFind(area_scene, &type->special, type->name, 1)) && things_scene != NULL) {
            NuSpecialFind(things_scene, &type->special, type->name, 1);
        }
    }
    LEDGE *ledge = world->ledges;
    if (ledge != NULL) {
        for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
            Ledge_Reset(ledge);
            if (progress != NULL && i < 256) {
                i32 word = i / 32;
                u32 bit = 1 << (i & 31);
                ledge->visible = (progress->visible[word] & bit) != 0;
                ledge->active = (progress->active[word] & bit) != 0;
            }
        }
    }
}

struct Attracto005ca5e0 { // size 0x54
    u8 pad0[8];
    nuvec_s position; // 0x08
    u8 pad14[0x47 - 0x14];
    u8 active : 1;  // 0x47
    u8 visible : 1; // 0x47 bit 1
    u8 pad48;
    u8 b49_0 : 1; // 0x49
    u8 pad4a[0x54 - 0x4a];
};

struct World005ca5e0 {
    u8 pad0[0x51a4];
    Attracto005ca5e0 *attractos; // 0x51a4
    i32 attracto_count;          // 0x51a8
};

extern i32 g_unk009c48d4;

// from lb1 batman/unk_0040a860.cpp
Attracto005ca5e0 *Attracto_FindNearest(World005ca5e0 *world, nuvec_s *position, GameObject_s *object, f32 *distance) {
    Attracto005ca5e0 *attracto = world->attractos;
    Attracto005ca5e0 *nearest = NULL;
    f32 best = 1.0e9f;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
        f32 candidate;
        if (object != NULL) {
            if (!attracto->visible || !attracto->active || (attracto->b49_0 && g_unk009c48d4 == 0)) {
                continue;
            }
            candidate = NuVecDistSqr(position, &attracto->position, NULL);
        } else {
            candidate = NuVecDistSqr(position, &attracto->position, NULL);
        }
        if (candidate < best) {
            best = candidate;
            nearest = attracto;
        }
    }
    if (distance != NULL) {
        *distance = best;
    }
    return nearest;
}

void Ledges_Update(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    numtx_s mtx;
    nuvec_s dir;
    if (world->ledges == NULL) {
        return;
    }
    LEDGE *ledge = world->ledges;
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
        if (NuSpecialExistsFn(&ledge->special)) {
            u16 old_angle = ledge->angle;
            u8 visible = ledge->visible;
            u8 active = ledge->active;
            NuMtxSetRotationY(&mtx, ledge->local_angle);
            NuMtxTranslate(&mtx, &ledge->local_position);
            NuMtxMul(&mtx, &mtx, NuSpecialGetDrawMtx(&ledge->special));
            ledge->position = *(nuvec_s *)&mtx.m30;
            NuVecMtxRotate(&dir, &v001, &mtx);
            ledge->angle = NuAtan2D(dir.x, dir.z);
            Ledge_Reset(ledge);
            ledge->visible = visible;
            ledge->active = active;
            ledge->turn = RotDiff(old_angle, ledge->angle);
        }
    }
}

void Ledges_Draw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    numtx_s mtx;
    LEDGE *ledge = world->ledges;
    if (ledge == NULL) {
        return;
    }
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
        if (ledge->visible) {
            if (NuSpecialExistsFn(&LedgeTypes[ledge->type].special)) {
                NuMtxSetRotationY(&mtx, ledge->angle);
                NuMtxTranslate(&mtx, &ledge->position);
                if (ledge->hot && ShadowMode == 0) {
                    NuSpecialDrawAt(&LedgeTypes[ledge->type].special, &mtx);
                } else {
                    NuSpecialDrawAt(&LedgeTypes[ledge->type].special, &mtx);
                }
            }
        }
    }
}

i32 Ledges_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_ledges;
    }
    return 0;
}

void Ledges_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->ledge_count; i++) {
        if (NuStrLen(world->ledges[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->ledges[i]);
        }
    }
}

char *Ledge_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((LEDGE *)gizmo->object)->name : NULL;
}

i32 Ledge_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

char *Ledge_GetOutputName(GIZMO *gizmo, i32 output) {
    if ((u32)output <= 1) {
        return Ledge_OutputNames[output];
    }
    return NULL;
}

extern i32 g_unk00933c0c;

// from lb1 gameapi/unk_005dfcf0.cpp
i32 Ledge_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    LEDGE *ledge = (LEDGE *)gizmo->object;
    switch (output) {
        case 0:
            if (ledge->visible && ledge->active) {
                return 1;
            }
            break;
        case 1:
            if (ledge->visible && ledge->active && g_unk00933c0c != -1) {
                for (i32 i = 0; i < 8; i++) {
                    GameObject_s *obj = Player[i];
                    if (obj != NULL && obj->b9db == g_unk00933c0c && (LEDGE *)obj->techno == ledge) {
                        return 1;
                    }
                }
            }
            break;
    }
    return 0;
}

void *Ledges_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(LEDGEPROGRESS));
}

void Ledges_ClearProgress(void *world, void *progress_ptr) {
    LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
    }
}

void Ledges_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Ledges_ClearProgress(NULL, progress);
    if (world != NULL && world->ledges != NULL) {
        LEDGE *ledge = world->ledges;
        for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
            if (i >= 256) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!ledge->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!ledge->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

i32 ledge_gizmotype_id = -1;

ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id) {
    static char *name = "Ledge";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(LEDGEPROGRESS);
    addtype.fns.get_max_gizmos_fn = Ledges_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Ledges_AddGizmos;
    addtype.fns.early_update_fn = Ledges_Update;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = Ledges_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Ledge_GetGizmoName;
    addtype.fns.get_output_fn = Ledge_GetOutput;
    addtype.fns.get_output_name_fn = Ledge_GetOutputName;
    addtype.fns.get_num_outputs_fn = Ledge_GetNumOutputs;
    addtype.fns.activate_fn = Ledge_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = Ledge_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Ledges_AllocateProgressData;
    addtype.fns.clear_progress_fn = Ledges_ClearProgress;
    addtype.fns.store_progress_fn = Ledges_StoreProgress;
    addtype.fns.reset_fn = Ledges_Reset;
    addtype.fns.reserve_buffer_space_fn = Ledges_ReserveBufferSpace;
    addtype.fns.load_fn = Ledges_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    ledge_gizmotype_id = type_id;
    return &addtype;
}

struct Unk5e0870Cam {
    char pad0[8];
    nuvec_s pos;
    char pad14[0x44 - 0x14];
    u16 angle;
};

struct Unk5e0870Obj {
    u8 pad0[0x5a - 0x0];
    u16 angle;
    u8 pad5c[0x1dc - 0x5c];
    f32 f1dc;
    u8 pad1e0[0x94c - 0x1e0];
    nuvec_s p94c;
    nuvec_s p958;
    nuvec_s p964;
    nuvec_s p970;
    u8 pad97c[0x9a8 - 0x97c];
    Unk5e0870Cam *cam;
};

f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

// from lb1 gameapi/unk_005dfcf0.cpp
void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle) {
    o->angle = angle;
    o->p94c = *pos;
    nuvec_s d;
    d.x = -NuSinApprox(angle) * o->f1dc;
    d.z = -NuCosApprox(angle) * o->f1dc;
    o->p958.x = d.x + o->p94c.x;
    o->p958.y = o->p94c.y;
    o->p958.z = o->p94c.z + d.z;
    o->p964.x = o->p958.x - o->cam->pos.x;
    o->p964.y = 0.0f;
    o->p964.z = o->p958.z - o->cam->pos.z;
    NuVecRotateY(&o->p964, &o->p964, -o->cam->angle);
    NuVecSub(&o->p970, &o->p94c, &o->cam->pos);
    NuVecRotateY(&o->p970, &o->p970, -o->cam->angle);
}

static f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

struct Unk5cc1d0 {
    char pad0[0x17c];
    f32 f17c;
    char pad1[0x8];
    f32 f188;
    char pad2[0x7cc];
    f32 f958;
    f32 f95c;
    f32 f960;
};

struct Unklb1x_5e1_e80 {
    char pad0[0x190];
    f32 f190, f194, f198;
    char pad1[0x958 - 0x19c];
    f32 f958, f95c, f960;
    char pad2[0x1440 - 0x964];
    f32 o1440, o1444, o1448;
};

struct Unk5cad10Obj {
    char pad0[0x5c];
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x1dc - 0x68];
    f32 f1dc;
};

struct Unk5e0970Cam {
    char pad0[0x1fc];
    i32 angle;
};

#include <math.h>
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

struct Unklb1x_5e0_870Obj {
    char pad0[0x5a];
    u16 angle;
    char pad5c[0x1dc - 0x5c];
    f32 f1dc;
    char pad1e0[0x94c - 0x1e0];
    nuvec_s p94c;
    nuvec_s p958;
    nuvec_s p964;
    nuvec_s p970;
    char pad97c[0x9bc - 0x97c];
    Unk5e0870Cam *cam;
};

struct Unklb1x_5e0_9e0Obj {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x1144 - 0x200];
    Unk_GameObject1144 *p1144;
    char pad1148[0x141c - 0x1148];
    LEDGE *p141c;
    u8 b1420;
};

struct Unklb1x_5e0_9e0World {
    char pad0[0x5214];
    LEDGE *ledges;
    i32 count;
};

struct Unklb1x_5e1_230Model {
    char pad0[0xc];
    i32 *anims;
};

struct Unklb1x_5e1_230Pad {
    i32 *pad;
};

struct Unklb1x_5e1_230Obj {
    char pad0[8];
    f32 f8;
    char padc[0x50 - 0xc];
    Unklb1x_5e1_230Model *model;
    char pad54[0x58 - 0x54];
    u16 f58;
    u16 f5a;
    char pad5c[0x68 - 0x5c];
    u32 f68, f6c, f70;
    char pad74[0x988 - 0x74];
    f32 f988;
    char pad98c[0x9bc - 0x98c];
    u32 f9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad9e8[0x112c - 0x9e8];
    Unklb1x_5e1_230Pad *pad112c;
    char pad1130[0x15b0 - 0x1130];
    i16 s15b0;
    char pad15b2[2];
};

struct GameObject_s;

struct Unklb1x_5e1_490Type {
    char pad0[0xb8];
    f32 gravity; // 0xb8
    char padbc[0x13c - 0xbc];
    u32 flags13c; // 0x13c
    char pad140[0x14c - 0x140];
    u32 flags14c; // 0x14c
};

struct Unk5e1490Data {
    char pad0[0x24];
    Unklb1x_5e1_490Type *type; // 0x24
};

struct Unklb1x_5e1_490Pad {
    char pad0[8];
    u32 pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 magnitude; // 0x28
};

struct Unklb1x_5e1_490Obj {
    char pad0[8];
    f32 anim_packet[(0x50 - 0x8) / 4]; // 0x08
    Unklb1x_5e1_230Model *model;       // 0x50
    Unk5e1490Data *data;               // 0x54
    char pad58[0x5a - 0x58];
    u16 angle;        // 0x5a
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    char pad74[0xa8 - 0x74];
    f32 scale; // 0xa8
    char padac[0x17c - 0xac];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x190 - 0x18c];
    nuvec_s p190;
    char pad19c[0x1dc - 0x19c];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    char pad1e4[0x1fc - 0x1e4];
    u32 b1fc_0 : 7;
    u32 is_player : 1; // 0x1fc bit 7
    u32 b1fc_8 : 24;
    char pad200[0x246 - 0x200];
    u16 facing; // 0x246
    char pad248[0x24a - 0x248];
    i16 platform; // 0x24a
    char pad24c;
    i8 ground; // 0x24d
    char pad24e[0x94c - 0x24e];
    nuvec_s attach; // 0x94c
    nuvec_s body;   // 0x958
    nuvec_s body_offset;
    nuvec_s attach_offset;
    char pad97c[0x988 - 0x97c];
    f32 grab_time; // 0x988
    f32 f98c;
    char pad990[0x9a4 - 0x990];
    f32 jump_y; // 0x9a4
    char pad9a8[0x9bc - 0x9a8];
    LEDGE *ledge; // 0x9bc
    char pad9c0[0x9d0 - 0x9c0];
    i16 anim; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 context; // 0x9db
    char pad9dc[0x9e4 - 0x9dc];
    u32 b9e4_0 : 9;
    u32 grabbing : 1; // 0x9e4 bit 9
    u32 b9e4_10 : 13;
    u32 end_right : 1; // 0x9e4 bit 23
    u32 end_left : 1;  // 0x9e4 bit 24
    u32 b9e4_25 : 7;
    char pad9e8[0x112c - 0x9e8];
    Unklb1x_5e1_490Pad *pad; // 0x112c
    char pad1130[0x1144 - 0x1130];
    Unk_GameObject1144 *p1144;
    char pad1148[0x1310 - 0x1148];
    u32 flags1310; // 0x1310
    char pad1314[0x141c - 0x1314];
    LEDGE *ai_ledge; // 0x141c
    u8 ai_state;     // 0x1420
    char pad1421[0x1528 - 0x1421];
    f32 f1528;
    char pad152c[0x15c0 - 0x152c];
    u8 b15c0;
};

#undef OB

extern "C" Unk5e0970Cam *GameCam;

// from lb1 gameapi/unk_005ca4a0.cpp
static i32 Ledge_LateralMiss(nuvec_s *pos, Unk5cad10Obj *obj) {
    nuvec_s v;
    v.x = pos->x - obj->f5c;
    v.z = pos->z - obj->f64;
    NuVecRotateY(&v, &v, -GameCam->angle);
    f32 a = v.x;
    u32 bits = *(u32 *)&a;
    bits &= 0x7fffffff;
    a = *(f32 *)&bits;
    if (a > obj->f1dc * g_unk00934e50) {
        return 1;
    }
    return 0;
}

struct Unk5e09e0Obj {
    u8 gap0[0x1fc - 0x0];
    u32 f1fc;
    u8 gap200[0x112c - 0x200];
    Unk_GameObject1144 *p112c;
    u8 pad1130[0x1380 - 0x1130];
    LEDGE *p1380;
    u8 b1384;
    u8 pad1385[0x1388 - 0x1385];
};

struct Unk5e09e0World {
    u8 gap0[0x51a4 - 0x0];
    LEDGE *ledges;
    i32 count;
};

extern i32 g_unk00ac7468;

struct Unk5e0970Obj {
    char pad0[0x5c];
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x1dc - 0x68];
    f32 f1dc;
};

static f32 LedgeFabs(f32 value) {
    f32 result;
    *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
    return result;
}

struct Unk5e1230Model {
    char pad0[0xc];
    i32 *anims;
};

struct Unk5e1230Pad {
    i32 *pad;
};

struct Unk5e1230Obj {
    u8 pad0[0x8 - 0x0];
    f32 f8;
    u8 padc[0x50 - 0xc];
    Unk5e1230Model *model;
    u8 pad54[0x58 - 0x54];
    u16 f58;
    u16 f5a;
    u8 pad5c[0x68 - 0x5c];
    u32 f68, f6c, f70;
    u8 pad74[0x97c - 0x74];
    f32 f97c;
    u8 pad980[0x9a8 - 0x980];
    u32 f9a8;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 s9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 b9c5;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 f9cc;
    u8 pad9d0[0x1114 - 0x9d0];
    Unk5e1230Pad *pad1114;
    u8 pad1118[0x150c - 0x1118];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern i16 g_unk009349ec;
extern i32 g_unk00933c0c;
extern "C" nuvec_s v000;

void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle);
extern "C" void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
void PlayGruntSfx(GameObject_s *obj);

// from lb1 gameapi/unk_005dfcf0.cpp
i32 Ledge_AttachTo(Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle) {
    i32 has8 = g_unk009349e8 != -1 && obj->model->anims[g_unk009349e8] != 0;
    obj->f9a8 = a;
    if (g_unk009349e4 == -1 || obj->model->anims[g_unk009349e4] == 0) {
        if (has8) {
            goto use8;
        }
    } else {
        if (LEGOCONTEXT_JUMP != -1 && (i8)obj->b9c5 == LEGOCONTEXT_JUMP && g_unk00934ab4 != -1 && obj->s9ba == g_unk00934ab4) {
            obj->s9ba = g_unk009349e4;
            obj->f97c = AnimDuration(obj->s150c, obj->s9ba, 0.0f, 0.0f, 1);
            ResetAnimPacket((ANIMPACKET_s *)&obj->f8, -1);
            obj->f9cc |= 0x200;
            goto done;
        }
        if (has8) {
            goto use8;
        }
        f32 frame = AnimListFrame((CHARACTERMODEL_s *)obj->model, g_unk009349e4, 0);
        if (frame >= 1.0f) {
            f32 dur = AnimDuration(obj->s150c, g_unk009349e4, frame, 0.0f, 1);
            if (dur > 0.0f) {
                obj->s9ba = g_unk009349e4;
                ResetAnimPacket((ANIMPACKET_s *)&obj->f8, obj->s9ba);
                obj->f9cc |= 0x200;
                obj->f97c = dur;
                obj->f8 = frame;
                goto done;
            }
        }
    }
    obj->s9ba = g_unk009349ec;
    obj->f9cc &= 0xfffffdff;
    ResetAnimPacket((ANIMPACKET_s *)&obj->f8, -1);
    goto done;
use8:
    obj->s9ba = g_unk009349e8;
    obj->f97c = AnimDuration(obj->s150c, obj->s9ba, 0.0f, 0.0f, 1);
    obj->f9cc |= 0x200;
    ResetAnimPacket((ANIMPACKET_s *)&obj->f8, -1);
done:
    obj->b9c5 = (u8)g_unk00933c0c;
    obj->f68 = ((u32 *)&v000)[0];
    obj->f6c = ((u32 *)&v000)[1];
    obj->f70 = ((u32 *)&v000)[2];
    Ledge_SetPlayerAttach((Unk5e0870Obj *)obj, pos, (u16)(angle + 0x8000));
    *(u16 *)((char *)obj + 0x246) = obj->f5a;
    obj->f58 = obj->f5a;
    NewBuzzFrames((nupad_s *)obj->pad1114->pad, 2, 0);
    PlayGruntSfx((GameObject_s *)obj);
    return 0;
}

struct Unk5e1e80 {
    u8 pad0[0x190 - 0x0];
    f32 f190, f194, f198;
    u8 pad19c[0x958 - 0x19c];
    f32 f958, f95c, f960;
    u8 pad964[0x13a4 - 0x964];
    f32 o13a4, o13a8, o13ac;
};

// from lb1 gameapi/unk_005dfcf0.cpp
i32 Unk5e1e80_Calc(Unk5e1e80 *p) {
    p->o13a4 = (f32)((p->f958 - p->f190) * 20.0);
    p->o13a8 = (f32)((p->f95c - p->f194) * 20.0);
    p->o13ac = (f32)((p->f960 - p->f198) * 20.0);
    return 1;
}

i32 Unk_InlineUser_005cad10(nuvec_s *pos, Unk5cad10Obj *obj) {
    return Ledge_LateralMiss(pos, obj);
}

void FUN_005cc1d0(Unk5cc1d0 *p, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    out[0] = p->f958;
    out[1] = p->f95c - (p->f188 - p->f17c);
    out[2] = p->f960;
}

struct Unk5e1f10Link {
    u8 pad0[0x10];
    u8 a10;
    u8 a11;
    u16 angle12;
};

struct Unklb1x_5e1_f10Node {
    u32 f0;
    f32 f4, f8, fc;
    u32 f10;
    u32 f14;
    f32 f18;
    u32 f1c;
    f32 f20;
    u8 pad24[0x5c - 0x24];
};

struct Unklb1x_5e1_f10Tbl {
    u8 pad0[0x7c];
    Unklb1x_5e1_f10Node *nodes;
};

struct Unklb1x_5e1_f10Mid {
    u8 pad0[8];
    Unklb1x_5e1_f10Tbl *tbl;
};

struct Unk5e1f10Ai {
    u8 pad0[0x21c];
    Unklb1x_5e1_f10Mid *mid;
};
struct Unk5e2220Table;

struct Unk5e1f10World {
    u8 pad0[0x2bc4 - 0x0];
    Unk5e1f10Ai *ai;
    u8 pad2bc8[0x4750 - 0x2bc8];
    struct Unk5e2220Table *tbl4750;
};

struct Unk5e1f10Node {
    u32 f0;
    f32 f4, f8, fc;
    u32 f10;
    u32 f14;
    f32 f18;
    u32 f1c;
    f32 f20;
    u8 pad24[0x5c - 0x24];
};

struct Unk5e2220Entry {
    i32 id;
    i32 f4;
    i32 f8;
    u8 b0c;
    u8 b0d;
    u8 b0e;
    u8 pad0f;
};

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
struct Unk5e22c0;
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
extern i32 g_unk00934774;
struct AIPATHCNXHELPER_s *FUN_005c5850(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);

// from lb1 gameapi/unk_005dfcf0.cpp
void AddLedgeHelper(WORLDINFO_s *world_, Unk5e1f10Link *link, i32 id, i32 a, i32 b, i32 mode) {
    Unk5e1f10World *world = (Unk5e1f10World *)world_;
    f32 pos[3];
    f32 dir[3];
    f32 c[3];
    i32 angle;
    Unk5e1f10Node *nodes;
    Unk5e1f10Node *n1;
    Unk5e1f10Node *n0;
    Unk5e2220Entry *e;
    if (link != 0) {
        nodes = (Unk5e1f10Node *)world->ai->mid->tbl->nodes;
        n0 = &nodes[link->a10];
        n1 = &nodes[link->a11];
        pos[0] = (n1->f4 + n0->f4) * 0.5;
        pos[1] = (n1->f8 + n0->f8) * 0.5;
        pos[2] = (n1->fc + n0->fc) * 0.5;
        dir[0] = -1e9f;
        dir[1] = (n1->f18 + n0->f18) * 0.5;
        dir[2] = -1e9f;
        c[0] = 1e9f;
        c[1] = (n1->f20 + n0->f20) * 0.5;
        c[2] = 1e9f;
        if (mode < 0 || mode > 1) {
            mode = 0;
            i32 hit;
            if (a != 0) {
                hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, a);
            } else if (b != 0) {
                hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, b);
            } else {
                hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, 0);
            }
            if (hit != 0 && RotDiff(link->angle12, (u16)angle) < 0) {
                mode = 1;
            }
        }
        e = (Unk5e2220Entry *)FUN_005c58f0(world->tbl4750, 0, (i32)link, id, g_unk00934774, 0);
        if (e != 0 || (e = (Unk5e2220Entry *)FUN_005c5850(world->tbl4750, (i32)link, id, a, g_unk00934774)) != 0) {
            e->b0e = (u8)mode;
            e->f4 = a;
            e->f8 = b;
        }
    }
}

struct Unklb1x_5e1_f10World {
    u8 pad0[0x2bf8];
    Unk5e1f10Ai *ai;
    u8 pad2bfc[0x4784 - 0x2bfc];
    struct Unk5c58f0Table *tbl4784;
};

struct Unklb1x_5e1_f10Link {
    u8 pad0[0x10];
    u8 a10;
    u8 a11;
    u16 angle12;
};

struct Unk5c58f0Table;
struct Unklb1x_5e2_2c0;

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

void Unk_005cc3b0(void) {
}

void FUN_006697e0(NUMTX *m, i32 *a);

void FUN_006697e0(NUMTX *m, i32 *a);

// from lb1 gameapi/bolts_unk.cpp
static inline void BoltsMtxSetRotationXY(NUMTX *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    FUN_006697e0(m, a);
}

void Unk_InlineUser_005cc4b0(NUMTX *m, i32 x, i32 y) {
    BoltsMtxSetRotationXY(m, x, y);
}

extern "C" bolt_s Bolt[32];
extern f32 BoltOverridePlayerSpeed;
extern f32 BoltOverridePlayerDuration;
extern i32 g_unk00acbd78;

extern "C" void Bolts_Reset();

extern "C" void PlatOnOff(i32 index, i32 enabled);
extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);

f32 Unk_InlineUser_005ca040(f32 f) {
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

f32 Unk_InlineUser_005ca060(i32 angle) {
    return NuSinApprox(angle);
}

// The last word of this file's data: the bolts file's own data begins after it, and there the compiler would
// have put the pointer behind what it points to.
extern "C" {
    extern struct BOLTSYS_s GlobalBoltSystem_Default;
    struct BOLTSYS_s *BoltSys = &GlobalBoltSystem_Default;
}
