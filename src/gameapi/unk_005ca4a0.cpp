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

extern i32 g_unk00ac94cc;
static f32 LedgeFabs(f32 value);

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f) {
    GameObject_s *obj = (GameObject_s *)a;
    WORLDINFO_s *world = (WORLDINFO_s *)b;
    nuvec_s *position = (nuvec_s *)pos;
    nuvec_s *bounds_min = (nuvec_s *)dir;
    nuvec_s *bounds_max = (nuvec_s *)c;
    u16 *angle = (u16 *)out;
    i32 *can_right = (i32 *)d;
    i32 *can_left = (i32 *)e;
    LEDGE *forced = (LEDGE *)f;
    LEDGE *ledge = world->ledges;
    LEDGE *nearest_segment;
    LEDGE *nearest_endpoint;
    f32 segment_distance;
    f32 endpoint_distance;
    f32 distance;
    nuvec_s segment_position;
    nuvec_s endpoint_position;
    nuvec_s attach;
    nuvec_s point;
    u16 segment_angle;
    u16 endpoint_angle;
    u16 local_angle;
    i32 check_start;
    i32 check_end;
    i32 snapped;
    i32 check_camera;
    LEDGETYPE *type;

    check_camera = g_unk00ac94cc;
    g_unk00ac94cc = 0;
    if (ledge != NULL) {
        endpoint_distance = segment_distance = 100000.0f;
        nearest_segment = NULL;
        nearest_endpoint = NULL;
        segment_angle = 0;
        endpoint_angle = 0;
        if (can_right) {
            *can_right = 0;
        }
        if (can_left) {
            *can_left = 0;
        }
        for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
            nuvec_s local;
            if (forced) {
                if (i != 0) {
                    break;
                }
                ledge = forced;
            } else if (obj) {
                if (!(obj->flags1fc & 0x80) && obj->use_action == 6 && obj->can_use_object) {
                    if (i != 0) {
                        break;
                    }
                    ledge = (LEDGE_s *)obj->can_use_object;
                }
                if (!ledge->visible || !ledge->active) {
                    continue;
                }
                if (ledge->hot && g_unk009c48d4 == 0) {
                    continue;
                }
            }
            if (bounds_min && bounds_max) {
                if (bounds_min->x > ledge->max.x || bounds_max->x < ledge->min.x || bounds_min->z > ledge->max.z ||
                    bounds_max->z < ledge->min.z || bounds_min->y > ledge->max.y || bounds_max->y < ledge->min.y) {
                    continue;
                }
            }
            type = &LedgeTypes[ledge->type];
            local.x = position->x - ledge->position.x;
            local.y = 0.0f;
            local.z = position->z - ledge->position.z;
            NuVecRotateY(&local, &local, -ledge->angle);
            check_start = 0;
            check_end = 0;
            if (type->straight != 0) {
                nuvec_s start = local;
                snapped = 0;
                if (obj && (obj->flags1fc & 0x80)) {
                    if (ledge->s4a == -1 && ledge->s4c == -1 && type->v18.x - type->v0c.x <= (f64)0.2f) {
                        if (ledge->b49 & 6) {
                            snapped = 1;
                            local.x = (type->v18.x + type->v0c.x) * 0.5;
                            if (can_right) {
                                *can_right = 1;
                            }
                            if (can_left) {
                                *can_left = 1;
                            }
                        }
                    } else {
                        if (can_right && ledge->b49_2 && ledge->s4c == -1 && local.x + (f64)0.11f > type->v18.x) {
                            *can_right = 1;
                        }
                        if (can_left && ledge->b49_1 && ledge->s4a == -1 && local.x - (f64)0.11f < type->v0c.x) {
                            *can_left = 1;
                        }
                        if (ledge->b49_2 && ledge->s4c == -1 && local.x + (f64)0.1f > type->v18.x) {
                            snapped = 1;
                            local.x = type->v18.x - (f64)0.1f;
                            if (local.x < type->v0c.x + (f64)0.1f) {
                                local.x = type->v0c.x + (f64)0.1f;
                            }
                        } else if (ledge->b49_1 && ledge->s4a == -1 && local.x - (f64)0.1f < type->v0c.x) {
                            snapped = 1;
                            local.x = type->v0c.x + (f64)0.1f;
                            if (local.x > type->v18.x - (f64)0.1f) {
                                local.x = type->v18.x - (f64)0.1f;
                            }
                        }
                    }
                }
                if (local.x >= type->v0c.x && local.x <= type->v18.x) {
                    distance = NuVecMag(&start);
                    if (distance < segment_distance) {
                        local.z = 0.0f;
                        NuVecRotateY(&local, &local, ledge->angle);
                        NuVecAdd(&attach, &local, &ledge->position);
                        if (!check_camera || !Ledge_LateralMiss(&attach, (Unk5cad10Obj *)obj)) {
                            segment_distance = distance;
                            segment_position = attach;
                            nearest_segment = ledge;
                            segment_angle = ledge->angle;
                        }
                    }
                    continue;
                }
                if (snapped) {
                    continue;
                }
                if (local.x < type->v0c.x) {
                    check_start = 1;
                } else {
                    check_end = 1;
                }
            } else {
                if (obj && (obj->flags1fc & 0x80)) {
                    if (ledge->s4a == -1 && ledge->s4c != -1) {
                        continue;
                    }
                    if (ledge->s4a != -1 && ledge->s4c == -1) {
                        continue;
                    }
                }
                local_angle = NuAtan2D(local.x - type->v0c.x, local.z - type->v18.z);
                i32 off_arc = RotDiff(type->arc_mid_angle, local_angle);
                if (off_arc >= -0x2000 && off_arc <= 0x2000) {
                    point.x = LedgeFabs(type->v0c.x) * NuSinApprox(local_angle) + type->v0c.x;
                    point.y = 0.0f;
                    point.z = LedgeFabs(type->v0c.x) * NuSinApprox(local_angle + 0x4000) + type->v18.z;
                    distance = NuVecDist(&local, &point, NULL);
                    if (distance < segment_distance) {
                        NuVecRotateY(&local, &point, ledge->angle);
                        NuVecAdd(&attach, &local, &ledge->position);
                        if (!check_camera || !Ledge_LateralMiss(&attach, (Unk5cad10Obj *)obj)) {
                            segment_distance = distance;
                            segment_position = attach;
                            nearest_segment = ledge;
                            segment_angle = ledge->angle + local_angle;
                            if (type->exit_angle > 0x8000) {
                                segment_angle += 0x8000;
                            }
                        }
                    }
                    continue;
                }
                check_start = 1;
                check_end = 1;
            }
            if (check_start != 0) {
                distance = NuVecDistSqr(&local, &type->v0c, NULL);
                if (distance < endpoint_distance) {
                    NuVecRotateY(&local, &type->v0c, ledge->angle);
                    NuVecAdd(&attach, &local, &ledge->position);
                    if (check_camera && Ledge_LateralMiss(&attach, (Unk5cad10Obj *)obj)) {
                        continue;
                    }
                    endpoint_distance = distance;
                    endpoint_position = attach;
                    nearest_endpoint = ledge;
                    endpoint_angle = ledge->angle;
                }
            }
            if (check_end != 0) {
                distance = NuVecDistSqr(&local, &type->v18, NULL);
                if (distance < endpoint_distance) {
                    NuVecRotateY(&local, &type->v18, ledge->angle);
                    NuVecAdd(&attach, &local, &ledge->position);
                    if (check_camera && Ledge_LateralMiss(&attach, (Unk5cad10Obj *)obj)) {
                        continue;
                    }
                    endpoint_distance = distance;
                    endpoint_position = attach;
                    nearest_endpoint = ledge;
                    endpoint_angle = ledge->angle;
                    if (type->straight == 0) {
                        endpoint_angle += type->exit_angle;
                    }
                }
            }
        }
        if (nearest_segment != NULL) {
            *position = segment_position;
            *angle = segment_angle;
            return (i32)nearest_segment;
        }
        if (nearest_endpoint != NULL) {
            *position = endpoint_position;
            *angle = endpoint_angle;
            return (i32)nearest_endpoint;
        }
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

struct GAMECHARACTERDATA_s {
    u8 pad0[0x60];
    f32 air_gravity; // 0x60
};
struct CHARACTERANIM_s;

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

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};

extern "C" u32 GAMEPAD_JUMP;
void FUN_005b5f40(GameObject_s *obj, i32 type, i32 sfx);
extern "C" u32 GAMEPAD_SPECIAL;
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern f32 FRAMETIME;
extern i32 g_unk00934e54;
u16 GamePad_InputAngle(GameObject_s *obj, GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 a, u16 b);
extern i16 g_unk00961904;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
extern i16 g_unk00961900;
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
extern i32 g_unk00960494;
extern "C" i32 LEGOCONTEXT_GLIDE;
extern i32 g_unk00ac94cc;
extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern u32 g_unk00935634;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

void FUN_005cb810(WORLDINFO_s *world, GameObject_s *obj) {
    // Filler: a loop whose body is gone, turns round the fadd of maximum.x. The original isn't known.
    for (i32 jj = 0; jj < 1; jj++) {
    }
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s position;
    i32 angle;
    i32 heading;
    i32 is_player;
    i32 ground;
    LEDGE *ledge;
    nuvec_s ray;
    i32 can_left;
    i32 can_right;
    f32 radius;

    if (g_unk00933c0c == -1) {
        return;
    }
    if (obj->b9db == g_unk00933c0c && !obj->player_active && obj->use_action != 6) {
        obj->b9db = -1;
    }
    is_player = obj->player_active;
    ground = is_player ? obj->b24d : 0;
    if (obj->b9db == g_unk00933c0c) {
        if (is_player) {
            GameObjectSetCanUse(obj, 0, 6, 0, 1.0f);
        }
        f32 magnitude = ((struct GAMEPAD_s *)obj->p112c)->input_magnitude;
        i32 held = 0;
        if (GAMEPAD_JUMP & ((struct GAMEPAD_s *)obj->p112c)->buttons_pressed) {
            FUN_005b5f40(obj, 0, -1);
            obj->flags1310 |= 0x4000;
            obj->velocity.x = 0.0f;
            obj->velocity.z = 0.0f;
            f32 height = obj->external_force.y + (f64)0.2f - obj->jump_start_height;
            if (height > 0.0f) {
                obj->velocity.y = NuFsqrt(((struct CHARACTERDATA *)obj->p54)->game_character->air_gravity * -2.0 * height);
            }
            return;
        }
        if (!(GAMEPAD_SPECIAL & ((struct GAMEPAD_s *)obj->p112c)->buttons_pressed)) {
            if (ground & 2) {
                obj->b9db = -1;
                return;
            }
            held = 1;
            if (obj->player_active && (((struct LEDGE_s *)obj->techno)->b49 & 8) && obj->contact_count != 0 &&
                NuSpecialExistsFn(&((struct LEDGE_s *)obj->techno)->special)) {
                i32 platform = FindPlatInst(NuSpecialGetInstanceix(&((struct LEDGE_s *)obj->techno)->special));
                if (platform == -1 || obj->supporting_platform_id != platform) {
                    held = 0;
                }
            }
        }
        if (!held) {
            obj->b9db = -1;
            obj->flags1310 |= 0x200000;
            obj->velocity.x = 0.0f;
            obj->velocity.y = 0.0f;
            obj->velocity.z = 0.0f;
            return;
        }
        if (obj->grabbing) {
            if (AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0)) {
                obj->f988 -= FRAMETIME;
                if (obj->f988 <= 0.0f) {
                    obj->grabbing = 0;
                } else {
                    magnitude = 0.0f;
                }
            } else {
                magnitude = 0.0f;
            }
        }
        if (!(magnitude > 0.0f) && g_unk00934e54 == 0) {
            obj->s9d0 = g_unk009349ec;
            return;
        }
        f32 push;
        f32 speed;
        if (magnitude > 0.0f && !obj->grabbing) {
            u16 input = GamePad_InputAngle(obj, ((struct GAMEPAD_s *)obj->p112c));
            heading = (u16)((*(u16 *)&obj->facing_angle) + 0x4000);
            angle = heading;
            push = PushingTowardsAngle(input, heading);
        } else {
            if (((struct LEDGE_s *)obj->techno)) {
                (*(u16 *)&obj->facing_angle) += ((struct LEDGE_s *)obj->techno)->turn;
            }
            heading = (*(u16 *)&obj->facing_angle);
            angle = heading;
            push = 0.0f;
        }
        if (!obj->grabbing && push > NuSinApprox(0x6aaa)) {
            if (g_unk00961904 != -1 && ((struct CHARACTERMODEL_s *)obj->p50)->model_data_b[g_unk00961904] != 0) {
                if (obj->end_left) {
                    obj->s9d0 = g_unk009349ec;
                } else {
                    obj->s9d0 = g_unk00961904;
                }
                speed = AnimSpeedZ(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0);
            } else {
                speed = 0.5f;
            }
        } else if (!obj->grabbing && push < -NuSinApprox(0x6aaa)) {
            if (g_unk00961900 != -1 && ((struct CHARACTERMODEL_s *)obj->p50)->model_data_b[g_unk00961900] != 0) {
                if (obj->end_right) {
                    obj->s9d0 = g_unk009349ec;
                } else {
                    obj->s9d0 = g_unk00961900;
                }
                speed = -AnimSpeedZ(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0);
            } else {
                speed = -0.5f;
            }
        } else {
            if (!obj->grabbing) {
                obj->s9d0 = g_unk009349ec;
            }
            speed = 0.0f;
        }
        if (speed == 0.0f && g_unk00934e54 == 0) {
            return;
        }
        nuvec_s offset;
        NuVecRotateY(&offset, &obj->v964, ((struct LEDGE_s *)obj->techno)->angle);
        NuVecAdd(&obj->v958, &offset, &((struct LEDGE_s *)obj->techno)->position);
        NuVecRotateY(&offset, &obj->attach_offset, ((struct LEDGE_s *)obj->techno)->angle);
        NuVecAdd(&obj->external_force, &offset, &((struct LEDGE_s *)obj->techno)->position);
        radius = obj->radius;
        minimum.x = obj->v958.x;
        minimum.x -= radius;
        maximum.x = obj->v958.x;
        maximum.x += radius;
        minimum.y = obj->v958.y - (obj->collision_max.y - obj->collision_min.y) * 0.5;
        maximum.y = obj->v958.y;
        minimum.z = obj->v958.z;
        minimum.z -= radius;
        maximum.z = obj->v958.z;
        maximum.z += radius;
        nuvec_s move = {NuSinApprox((u16)heading) * (FRAMETIME * speed), 0.0f, NuSinApprox((u16)heading + 0x4000) * (FRAMETIME * speed)};
        NuVecAdd(&position, &obj->external_force, &move);
        NuVecAdd(&minimum, &minimum, &move);
        NuVecAdd(&maximum, &maximum, &move);
        nuvec_s previous = obj->external_force;
        ledge = (LEDGE *)Ledge_AttachPoint(obj, world, &position.x, &minimum.x, &maximum.x, &angle, &can_right, &can_left, 0);
        if (ledge != NULL) {
            (*(struct LEDGE_s **)&obj->techno) = ledge;
            Ledge_SetPlayerAttach((struct Unk5e0870Obj *)obj, &position, angle + 0x8000);
            obj->end_right = can_right != 0;
            obj->end_left = can_left != 0;
            if (speed != 0.0f) {
                f32 limit = LedgeFabs(speed) * FRAMETIME * 0.75;
                if (LedgeFabs(obj->external_force.x - previous.x) < limit && LedgeFabs(obj->external_force.z - previous.z) < limit) {
                    if ((g_unk009349e4 == -1 || obj->s9d0 != g_unk009349e4) && (g_unk009349e8 == -1 || obj->s9d0 != g_unk009349e8)) {
                        obj->s9d0 = g_unk009349ec;
                    }
                }
            }
        } else {
            obj->s9d0 = g_unk009349ec;
        }
        return;
    }
    if (g_unk00933c0c == -1 || g_unk009349ec == -1 || ground != 0) {
        return;
    }
    if (!(obj->velocity.y <= 0.0f) && is_player) {
        return;
    }
    if (obj->b9db != -1 && (g_unk00960494 == -1 || obj->b9db != g_unk00960494) &&
        (LEGOCONTEXT_JUMP == -1 || obj->b9db != LEGOCONTEXT_JUMP || !(obj->f98c >= (f64)0.1f)) &&
        (LEGOCONTEXT_GLIDE == -1 || obj->b9db != LEGOCONTEXT_GLIDE)) {
        return;
    }
    if (!is_player && obj->use_action != 6) {
        return;
    }
    radius = obj->radius * 3.0;
    minimum.x = obj->position.x - radius;
    maximum.x = obj->position.x + radius;
    maximum.y = obj->top1528 * obj->scale + obj->position.y;
    minimum.y = maximum.y - obj->height;
    minimum.z = obj->position.z - radius;
    maximum.z = obj->position.z + radius;
    position.x = (maximum.x + minimum.x) * 0.5;
    position.y = (maximum.y + minimum.y) * 0.5;
    position.z = (maximum.z + minimum.z) * 0.5;
    if (is_player) {
        g_unk00ac94cc = 1;
    }
    ledge = (LEDGE *)Ledge_AttachPoint(obj, world, &position.x, &minimum.x, &maximum.x, &angle, &can_right, &can_left, 0);
    if (ledge != NULL) {
        if (obj->flags1310 & 0x200000) {
            return;
        }
        heading = angle;
        if (!obj->player_active && obj->can_use_object == NULL) {
            if (abs(RotDiff(obj->u246 + 0x8000, heading)) > 0x2000) {
                return;
            }
        }
        if ((ledge->b49 & 8) && obj->player_active) {
            NuVecSub(&ray, &position, &obj->upper_position);
            if (NewRayCastScaleYMask(&obj->upper_position, &ray, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f)) {
                return;
            }
        }
        Ledge_AttachTo((struct Unk5e1230Obj *)obj, (u32)ledge, &position, heading);
        obj->end_right = can_right != 0;
        obj->end_left = can_left != 0;
        GameCam_Blend(((struct GAMECAMERA_s *)GameCam), 0.4f, 0.0f, 1);
    } else {
        obj->flags1310 &= 0xffdfffff;
    }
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
