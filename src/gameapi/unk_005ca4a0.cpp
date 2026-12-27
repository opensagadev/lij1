// gameapi/unk_005ca4a0.cpp: ported from lb1 (tools/mapping/port.py).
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

typedef struct LEDGETYPE_s {
    char *name; // 0x00
    u8 pad4[0xa - 0x4];
    char code;                // 0x0a
    u8 straight;              // 0x0b
    nuvec_s v0c;              // 0x0c
    nuvec_s v18;              // 0x18
    u16 exit_angle;           // 0x24
    u16 arc_mid_angle;        // 0x26
    nuhspecial_s special;     // 0x28
    nuhspecial_s hot_special; // 0x34
} LEDGETYPE;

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

extern LEDGETYPE LedgeTypes[8];
extern i32 g_unklb1x0096048c;
extern GameObject_s *g_unk00aae1f0[8];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

int NuSpecialExistsFn(nuhspecial_s *sp);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

i32 RotDiff(u16 current, u16 target);

struct Unk_GameObject1144 {
    u8 pad0[0x14];
    u8 flags14; // 0x14
};

extern nuvec_s v001;
extern nugscn_s *area_scene;
extern nugscn_s *things_scene;
// GLOBAL: LEGOINDY 0x00934e48
static char *Ledge_OutputNames[2] = {"CanUse", "Occupied"};

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" u8 EdFileReadUnsignedChar(void);

i32 GizmoFileReadName(char *name);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
void *Ledges_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->ledges = NULL;
    world->ledge_count = 0;
    if (world->current_level->max_ledges > 0) {
        world->ledges = (LEDGE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_ledges * sizeof(LEDGE));
    }
    return world->ledges;
}

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x005ca4a0
void Ledge_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((LEDGE *)gizmo->object)->visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x005ca4c0
void Ledge_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((LEDGE *)gizmo->object)->active = active != 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Ledges_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
    char name[64];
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
        NuMemCpy(&type->hot_special, &type->special, sizeof(nuhspecial_s));
        NuStrCpy(name, type->name);
        NuStrCat(name, "_hot");
        if ((world->scn140 == NULL || !NuSpecialFind(world->scn140, &type->hot_special, name, 1)) &&
            (area_scene == NULL || !NuSpecialFind(area_scene, &type->hot_special, name, 1)) && things_scene != NULL) {
            NuSpecialFind(things_scene, &type->hot_special, name, 1);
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
void Ledges_Draw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    numtx_s mtx;
    LEDGE *ledge = world->ledges;
    if (ledge == NULL) {
        return;
    }
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
        if (ledge->visible) {
            nuhspecial_s *special;
            if (ledge->hot) {
                special = &LedgeTypes[ledge->type].hot_special;
            } else {
                special = &LedgeTypes[ledge->type].special;
            }
            if (NuSpecialExistsFn(special)) {
                NuMtxSetRotationY(&mtx, ledge->angle);
                NuMtxTranslate(&mtx, &ledge->position);
                if (ledge->hot) {
                    NuSpecialDrawAt(special, &mtx);
                } else {
                    NuSpecialDrawAt(special, &mtx);
                }
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x005ca8a0
i32 Ledges_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_ledges;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Ledges_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->ledge_count; i++) {
        if (NuStrLen(world->ledges[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->ledges[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x005ca930
char *Ledge_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((LEDGE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x005ca940
i32 Ledge_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

// FUNCTION: LEGOINDY 0x005ca950
char *Ledge_GetOutputName(GIZMO *gizmo, i32 output) {
    if ((u32)output <= 1) {
        return Ledge_OutputNames[output];
    }
    return NULL;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 Ledge_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    LEDGE *ledge = (LEDGE *)gizmo->object;
    switch (output) {
        case 0:
            if (ledge->visible && ledge->active) {
                return 1;
            }
            break;
        case 1:
            if (ledge->visible && ledge->active && g_unklb1x0096048c != -1) {
                for (i32 i = 0; i < 8; i++) {
                    GameObject_s *obj = g_unk00aae1f0[i];
                    if (obj != NULL && obj->b9db == g_unklb1x0096048c && (LEDGE *)obj->techno == ledge) {
                        return 1;
                    }
                }
            }
            break;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005ca9e0
void *Ledges_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(LEDGEPROGRESS));
}

// FUNCTION: LEGOINDY 0x005caa00
void Ledges_ClearProgress(void *world, void *progress_ptr) {
    LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
    }
}

// Not paired with a LIJ1 address: the functions here need it.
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

// GLOBAL: LEGOINDY 0x00934ca4
i32 ledge_gizmotype_id = -1;

// FUNCTION: LEGOINDY 0x005caaf0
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

struct Unk5e0870Cam {
    char pad0[8];
    nuvec_s pos;
    char pad14[0x44 - 0x14];
    u16 angle;
};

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

extern i32 g_unklb1x0096048c;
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

extern Unk5e0970Cam *GameCam;

extern f32 g_unk00934e50;

// from lb1 gameapi/unk_005ca4a0.cpp
// FUNCTION: LEGOINDY 0x005cad10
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

i32 Unk_InlineUser_005cad10(nuvec_s *pos, Unk5cad10Obj *obj) {
    return Ledge_LateralMiss(pos, obj);
}

// FUNCTION: LEGOINDY 0x005cc1d0
void FUN_005cc1d0(Unk5cc1d0 *p, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    out[0] = p->f958;
    out[1] = p->f95c - (p->f188 - p->f17c);
    out[2] = p->f960;
}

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

struct Unk5e2220Entry {
    i32 id;
    i32 f4;
    i32 f8;
    u8 b0c;
    u8 b0d;
    u8 b0e;
    u8 pad0f;
};
struct Unk5c58f0Table;
struct Unklb1x_5e2_2c0;

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

// FUNCTION: LEGOINDY 0x005cc400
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

f32 Unk_InlineUser_005cc400(i32 angle) {
    return NuSinApprox(angle);
}
struct BoltTypeKw_s;
struct BoltObj_s;

typedef struct bolt_s {          // size 0x138
    struct BoltTypeKw_s *type;   // 0x000
    struct BoltObj_s *owner;     // 0x004
    NUMTX orientation;           // 0x008
    NUMTX effect_orientation;    // 0x048
    NUVEC position;              // 0x088
    NUVEC previous_position;     // 0x094
    NUVEC velocity;              // 0x0a0
    NUVEC direction;             // 0x0ac
    NUVEC ray_end;               // 0x0b8
    f32 scale;                   // 0x0c4
    f32 time;                    // 0x0c8
    f32 speed;                   // 0x0cc
    f32 lifetime;                // 0x0d0
    f32 radius;                  // 0x0d4
    f32 collision_radius;        // 0x0d8
    f32 ray_time;                // 0x0dc
    f32 ray_radius;              // 0x0e0
    f32 floor_height;            // 0x0e4
    f32 reflection_height;       // 0x0e8
    f32 acceleration_y;          // 0x0ec
    unsigned __int64 flags;      // 0x0f0
    u32 hit_flags;               // 0x0f8
    u16 surface_x_rotation;      // 0x0fc
    u16 surface_z_rotation;      // 0x0fe
    i16 hit_platform;            // 0x100
    u8 active;                   // 0x102
    u8 type_id;                  // 0x103
    u8 drawn;                    // 0x104
    u8 index;                    // 0x105
    i8 impact_surface;           // 0x106
    i8 owner_surface;            // 0x107
    NUVEC bounds_min;            // 0x108
    NUVEC bounds_max;            // 0x114
    NUVEC hit_normal;            // 0x120
    NUVEC dogfight_hit_position; // 0x12c
} BOLT;

// from lb1 gameapi/bolts_unk.cpp
// FUNCTION: LEGOINDY 0x005cc8b0
static void Bolt_GeneratePointsPrivate(BOLT *bolt, NUVEC *points) {
    points[1] = bolt->position;
    if (!(bolt->flags & 0x200)) {
        NUVEC offset = {0, 0, bolt->collision_radius + bolt->collision_radius};
        NuVecMtxRotate(&offset, &offset, &bolt->orientation);
        NuVecSub(&points[0], &bolt->position, &offset);
        NuVecAdd(&points[2], &bolt->position, &offset);
    }
}

void Unk_InlineUser_005cc8b0(BOLT *bolt, NUVEC *points) {
    Bolt_GeneratePointsPrivate(bolt, points);
}

struct BoltTypeKw_s;
struct BoltObj_s;
void FindAnglesXY(NUVEC *, u16 *, u16 *);

// from lb1 gameapi/bolts_unk.cpp
// FUNCTION: LEGOINDY 0x005cc930
static void Bolt_OrientationPrivate(BOLT *bolt) {
    u16 x;
    u16 y;
    FindAnglesXY(&bolt->direction, &x, &y);
    NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
    NuMtxRotateY(&bolt->effect_orientation, y);
    NuMtxSetRotationX(&bolt->orientation, x);
    NuMtxRotateY(&bolt->orientation, y);
}

void Unk_InlineUser_005cc930(BOLT *bolt) {
    Bolt_OrientationPrivate(bolt);
}
