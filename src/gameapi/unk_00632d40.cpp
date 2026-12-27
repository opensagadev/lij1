// gameapi/unk_00632d40.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x0066e490.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gizmo_unk.h"

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct PLUG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 s1c;          // 0x1c
    u16 s1e;          // 0x1e
    u16 s20;          // 0x20
    u16 s22;          // 0x22
    u16 s24;          // 0x24
    u8 active : 1;    // 0x26
    u8 visible : 1;   // 0x26 bit 1
    u8 plugged : 1;   // 0x26 bit 2
    u8 b3 : 1;        // 0x26 bit 3
    u8 pad27;
    i32 i28; // 0x28
    u16 w2c; // 0x2c
    u8 pad2e[0x3c - 0x2e];
    f32 f3c; // 0x3c
    f32 f40; // 0x40
} PLUG;

typedef struct PLUGSYS_s {
    PLUG *plugs; // 0x00
    i32 count;   // 0x04
} PLUGSYS;

typedef struct PLUGPROGRESS_s {
    u32 visible_mask; // 0x00
    u32 active_mask;  // 0x04
    u16 b08[0x20];    // 0x08
    i32 b48[0x20];    // 0x48
} PLUGPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
// GLOBAL: LEGOINDY 0x00939ac4
i32 plug_gizmotype_id = -1;
// GLOBAL: LEGOINDY 0x00939ac8
static char *Plug_OutputNames[7] = {"Plugged", "ID1", "ID2", "ID3", "ID4", "ID5", "NotPlugged"};
// GLOBAL: LEGOINDY 0x00939b90
static char *Plug_Name = "Plug";

// Not paired with a LIJ1 address: the functions here need it.
static void *Plugs_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->plug_sys = NULL;
    if (world->current_level->max_plugs > 0) {
        PLUGSYS sys;
        memset(&sys, 0, sizeof(sys));
        world->buf104.addr = (world->buf104.addr + 3) & ~3u;
        sys.plugs = (PLUG *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_plugs * sizeof(PLUG);
        world->buf104.addr = (world->buf104.addr + 3) & ~3u;
        world->plug_sys = (PLUGSYS *)world->buf104.void_ptr;
        world->buf104.addr += sizeof(PLUGSYS);
        *world->plug_sys = sys;
    }
    return world->plug_sys;
}

// FUNCTION: LEGOINDY 0x00632d40
void Plug_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    PLUG *plug = (PLUG *)gizmo->object;
    if (!plug->active && active != 0) {
        plug->w2c = 0;
    }
    plug->active = active != 0;
}

// FUNCTION: LEGOINDY 0x00632d70
void Plug_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo == NULL) {
        return;
    }
    PLUG *plug = (PLUG *)gizmo->object;
    plug->visible = visible != 0;
}

// FUNCTION: LEGOINDY 0x00632d90
i32 Plug_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL) {
        PLUG *plug = (PLUG *)gizmo->object;
        if (plug != NULL) {
            if (query & 1) {
                if (plug->active) {
                    return value;
                }
                return value == 0;
            }
            plug->active = value == 0;
        }
    }
    return 1;
}

#include "lb1/nu2api/numath/numtx_api.h"

// TCS layout, from saga-pc legoapi/gizmos/door/plugs.h
typedef struct carry_plug_s { // size 0x34
    char name[16];            // 0x00
    NUVEC position;           // 0x10
    u16 rotation_x;           // 0x1c
    u16 rotation_y;           // 0x1e
    u16 rotation_z;           // 0x20
    u8 enabled;               // 0x22
    u8 active : 1;            // 0x23:0
    u8 visible : 1;           // 0x23:1
    u8 plugged : 1;           // 0x23:2
    u8 unknown_23 : 5;        // 0x23:3
    u8 unknown_24[0x10];      // 0x24
} CARRY_PLUG;

struct Unk66e8b0Ent {
    char pad0[0x10];
    nuvec_s pos;
    char pad1c[0x22 - 0x1c];
    u16 mask;
    char pad24[2];
    u8 flags;
    char pad27[1];
    i32 f28;
    u16 f2c;
    char pad2e[0x3c - 0x2e];
    f32 f3c;
    char pad40[4];
};

struct Unklb1x_66e_8b0List {
    Unk66e8b0Ent *items;
    i32 count;
};

// FUNCTION: LEGOINDY 0x00632dd0
static void Unk_00632dd0(Unk66e8b0Ent *e) {
    e->f3c = 0.0f;
    e->f2c = 0;
    e->flags = (e->flags & ~4) | 3;
    e->f28 = -1;
}

// Keeps Unk_00632dd0 alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_00632dd0(Unk66e8b0Ent *e) {
    Unk_00632dd0(e);
    Unk_00632dd0(e + 1);
}

// from saga-pc legoapi/plugs.cpp
// FUNCTION: LEGOINDY 0x00632ec0
void Plug_MakeDrawMtx(CARRY_PLUG *plug, NUMTX *matrix) {
    NuMtxSetRotationY(matrix, plug->rotation_y);
    NuMtxRotateZ(matrix, plug->rotation_z);
    NuMtxRotateX(matrix, plug->rotation_x);
    NuMtxTranslate(matrix, &plug->position);
}

struct Unk632f00Plug {
    u8 pad0[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[0x22 - 0x1c];
    u16 s22;
    u8 pad24[2];
    u8 active : 1;  // 0x26
    u8 visible : 1; // 0x26 bit 1
    u8 plugged : 1; // 0x26 bit 2
    u8 pad27;
    u8 pad28[4];
    u16 w2c;
    u8 pad2e[0x3c - 0x2e];
    f32 f3c;
    u8 pad40[0x44 - 0x40];
};

struct Unk632f00Sys {
    Unk632f00Plug *plugs;
    i32 count;
};

struct Unk632f00World {
    u8 pad0[0x52f8];
    Unk632f00Sys *plugs;
};

struct Unk632f00Techno {
    u8 pad0[0xaa];
    u16 mask;
};

struct Unk633130 {
    char pad0[0x22];
    u16 f22;
    char pad1[8];
    u16 f2c;
};

extern void (*lbl_00ad29b8)(Unk633130 *, i32, i32);

// FUNCTION: LEGOINDY 0x00633130
i32 Plug_Plug(Unk633130 *p, i32 a, i32 b) {
    if (p != 0) {
        p->f2c |= p->f22 & b;
        if (lbl_00ad29b8 != 0) {
            lbl_00ad29b8(p, a, b);
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00633170
void Plugs_Draw(void *world, void *unused, f32 dt) {
}

// FUNCTION: LEGOINDY 0x00633180
i32 Plugs_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_plugs : 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Plugs_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->plug_sys == NULL) {
        return;
    }
    for (i32 i = 0; i < world->plug_sys->count; i++) {
        if (NuStrLen(world->plug_sys->plugs[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->plug_sys->plugs[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x00633210
char *Plug_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((PLUG *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x00633220
i32 Plug_GetNumOutputs(GIZMO *gizmo) {
    return 7;
}

// FUNCTION: LEGOINDY 0x00633230
char *Plug_GetOutputName(GIZMO *gizmo, i32 output_index) {
    if ((u32)output_index <= 6) {
        return Plug_OutputNames[output_index];
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00633250
i32 Plug_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
    PLUG *plug = (PLUG *)gizmo->object;
    switch (output_index) {
        case 0:
            if (plug->w2c != 0) {
                return 1;
            }
            break;
        case 1:
            if (plug->w2c & 1) {
                return 1;
            }
            break;
        case 2:
            if (plug->w2c & 2) {
                return 1;
            }
            break;
        case 3:
            if (plug->w2c & 4) {
                return 1;
            }
            break;
        case 4:
            if (plug->w2c & 8) {
                return 1;
            }
            break;
        case 5:
            if (plug->w2c & 0x10) {
                return 1;
            }
            break;
        case 6:
            if (plug->w2c == 0) {
                return 1;
            }
            break;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006332e0
void *Plugs_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(PLUGPROGRESS));
}

// FUNCTION: LEGOINDY 0x00633300
void Plugs_ClearProgress(void *world, void *progress_ptr) {
    PLUGPROGRESS *progress = (PLUGPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(&progress->visible_mask, -1, sizeof(progress->visible_mask));
    memset(&progress->active_mask, -1, sizeof(progress->active_mask));
    memset(progress->b48, -1, sizeof(progress->b48));
    memset(progress->b08, 0, sizeof(progress->b08));
}

// FUNCTION: LEGOINDY 0x00633420
nuvec_s *Plug_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((PLUG *)gizmo->object)->position;
}

i32 Plugs_Load(void *world, void *unused);

void Plugs_Update(void *world, void *unused, f32 dt);

i32 Plug_GetOutput(GIZMO *gizmo, i32 output_index, i32 b);

void Plugs_StoreProgress(void *world, void *unused, void *progress);

void Plugs_Reset(void *world, void *unused, void *progress);

// FUNCTION: LEGOINDY 0x00633550
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = Plug_Name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(PLUGPROGRESS);
    addtype.fns.get_max_gizmos_fn = Plugs_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Plugs_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Plugs_Update;
    addtype.fns.draw_fn = Plugs_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Plug_GetGizmoName;
    addtype.fns.get_output_fn = Plug_GetOutput;
    addtype.fns.get_output_name_fn = Plug_GetOutputName;
    addtype.fns.get_num_outputs_fn = Plug_GetNumOutputs;
    addtype.fns.activate_fn = Plug_Activate;
    addtype.fns.activate_rev_fn = Plug_ActivateRev;
    addtype.fns.set_visibility_fn = Plug_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = Plug_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Plugs_AllocateProgressData;
    addtype.fns.clear_progress_fn = Plugs_ClearProgress;
    addtype.fns.store_progress_fn = Plugs_StoreProgress;
    addtype.fns.reset_fn = Plugs_Reset;
    addtype.fns.reserve_buffer_space_fn = Plugs_ReserveBufferSpace;
    addtype.fns.load_fn = Plugs_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    plug_gizmotype_id = type_id;
    return &addtype;
}
