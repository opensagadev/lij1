// gameapi/unk_00648ef0.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Portal gizmo file (saga
// legoapi/gizmos/transport/gizportal.cpp, Portal_GetMaxGizmos ..
// Portal_RegisterGizmo 0x66f460).

#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/area_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char *g_unk0093a614 = "portal_";
char *edGizShadow_Name = "ShadowDirection";
char *edGizShadow_OutputName = "Dont Use Me!";

typedef struct NUPORTAL_s {
    u8 pad0[0x1a];
    i8 id; // 0x1a
    u8 pad1b;
    u8 is_active; // 0x1c, bit 0
    u8 pad1d[0x20 - 0x1d];
} NUPORTAL;

struct nugscn_s {
    u8 pad0[0x6c];
    i32 max_portals;   // 0x6c
    NUPORTAL *portals; // 0x70
};

typedef struct GIZPORTALPROGRESS_s {
    u32 progress_mask[1];
} GIZPORTALPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void NuPortalSetActiveDirect(NUPORTAL *portal, i32 active);

extern "C" void PortalDoors_Reset(WORLDINFO_s *world);

extern "C" int sprintf(char *buf, const char *fmt, ...);
i32 portal_gizmotype_id;

extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
void *FUN_005e4da0(void *set, void *scene, char *name, f32 a, f32 b, i32 c, void *ptr, char *prefix, char *suffix, i32 d);
void GameAnimSet_GetFrameRangeUnk005e36e0(GAMEANIMSET *set);

i32 Portal_GetMaxGizmos(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world == NULL || world->scn140 == NULL) {
        return 0;
    }
    return world->scn140->max_portals;
}

void Portal_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world == NULL || world->scn140 == NULL) {
        return;
    }
    for (i32 i = 0; i < world->scn140->max_portals; i++) {
        if (world->scn140->portals[i].id == 0) {
            continue;
        }
        AddGizmo(gizmo_sys, type_id, NULL, &world->scn140->portals[i]);
    }
}

char *Portal_GetGizmoName(GIZMO *gizmo) {
    static char name[16];
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    NUPORTAL *portal = (NUPORTAL *)gizmo->object;
    sprintf(name, "%s%d", g_unk0093a614, portal->id);
    return name;
}

i32 Portal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL && (((NUPORTAL *)gizmo->object)->is_active & 1)) {
        return 1;
    }
    return 0;
}

i32 Portal_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

char *Portal_GetOutputName(GIZMO *gizmo, i32 output_index) {
    static char name[64] = "Active";
    return name;
}

void Portal_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    NuPortalSetActiveDirect((NUPORTAL *)gizmo->object, active);
}

i32 Portal_ActivateRev(GIZMO *gizmo, i32 is_inactive, i32 query) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    NUPORTAL *portal = (NUPORTAL *)gizmo->object;
    if ((query & 1) != 0) {
        if (is_inactive != 0 && is_inactive != (portal->is_active & 1)) {
            return 0;
        }
        return 1;
    }
    NuPortalSetActiveDirect(portal, is_inactive == 0);
    return 1;
}

void Portals_Reset(void *world_info, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    GIZPORTALPROGRESS *progress = (GIZPORTALPROGRESS *)progress_ptr;
    if (world == NULL || world->scn140 == NULL) {
        return;
    }
    PortalDoors_Reset(world);
    i32 index = 0;
    for (i32 i = 0; i < world->scn140->max_portals; i++) {
        if (world->scn140->portals[i].id == 0) {
            continue;
        }
        NuPortalSetActiveDirect(&world->scn140->portals[i], 1);
        if (progress != NULL && index < 32) {
            i32 word = index / 32;
            u32 bit = 1 << (index & 31);
            if (world->scn140->portals[i].is_active & 1) {
                progress->progress_mask[word] |= bit;
            }
        }
        index++;
    }
}

void *Portals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZPORTALPROGRESS));
}

void Portals_ClearProgress(void *world, void *progress_ptr) {
    GIZPORTALPROGRESS *progress = (GIZPORTALPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    progress->progress_mask[0] = ~0u;
}

void Portals_StoreProgress(void *world_info, void *unused, void *progress_ptr) {
    GIZPORTALPROGRESS *progress = (GIZPORTALPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->progress_mask[0] = ~0u;
    }
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world == NULL || world->scn140 == NULL || progress == NULL) {
        return;
    }
    i32 index = 0;
    for (i32 i = 0; i < world->scn140->max_portals; i++) {
        if (world->scn140->portals[i].id != 0 && index < 32) {
            i32 word = index / 32;
            u32 bit = 1 << (index & 31);
            if (world->scn140->portals[i].is_active & 1) {
                progress->progress_mask[word] |= bit;
            }
            index++;
        }
    }
}

ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "Portal";
    addtype.prefix = g_unk0093a614;
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = Portal_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Portal_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Portal_GetGizmoName;
    addtype.fns.get_output_fn = Portal_GetOutput;
    addtype.fns.get_output_name_fn = Portal_GetOutputName;
    addtype.fns.get_num_outputs_fn = Portal_GetNumOutputs;
    addtype.fns.activate_fn = Portal_Activate;
    addtype.fns.activate_rev_fn = Portal_ActivateRev;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Portals_AllocateProgressData;
    addtype.fns.clear_progress_fn = Portals_ClearProgress;
    addtype.fns.store_progress_fn = Portals_StoreProgress;
    addtype.fns.reset_fn = Portals_Reset;
    addtype.fns.reserve_buffer_space_fn = NULL;
    addtype.fns.load_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    portal_gizmotype_id = type_id;
    return &addtype;
}

static void VuVecSet_006492e0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_006492e0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_006492e0(v, x, y, z, w);
}

// from lb1 gameapi/unk_0066f570.cpp
i32 edGizShadow_GetMaxGizmos(void *world) {
    return 1;
}

// from lb1 gameapi/unk_0066f570.cpp
void edGizShadow_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    AddGizmo(gizmo_sys, type_id, NULL, &world->shadow_editor);
}

// from lb1 gameapi/unk_0066f570.cpp
char *edGizShadow_GetGizmoName(GIZMO *gizmo) {
    return edGizShadow_Name;
}

// from lb1 gameapi/unk_0066f570.cpp
i32 edGizShadow_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    return 0;
}

// from lb1 gameapi/unk_0066f570.cpp
char *edGizShadow_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return edGizShadow_OutputName;
}

// from lb1 gameapi/unk_0066f570.cpp
i32 edGizShadow_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

typedef struct EDGIZSHADOW_s {
    nuvec_s direction; // 0x00
    f32 f0c;           // 0x0c
    f32 f10;           // 0x10
    f32 f14;           // 0x14
    f32 f18;           // 0x18
    f32 f1c;           // 0x1c
    f32 f20;           // 0x20
    f32 f24;           // 0x24

    union {
        struct {
            f32 f28; // 0x28
            f32 f2c; // 0x2c
            f32 f30;
        };

        f32 coefficients[3];
    }; // 0x30

    f32 f34;    // 0x34
    i32 preset; // 0x38
} EDGIZSHADOW;

extern "C" void EdFileReadNuVec(nuvec_s *out);

// from lb1 gameapi/unk_0066f540.cpp
static void edGizShadow_SetPreset(EDGIZSHADOW *shadow, i32 preset) {
    switch (preset) {
        case 0:
            shadow->preset = 0;
            break;
        case 1:
            shadow->f10 = 2.0f;
            shadow->f14 = 0.5f;
            shadow->f18 = 0.0001f;
            shadow->f1c = 0.0005f;
            shadow->f20 = 35.0f;
            shadow->f24 = 0.9f;
            shadow->coefficients[0] = 1.2f;
            shadow->coefficients[1] = 0.48f;
            shadow->coefficients[2] = 0.0f;
            shadow->f34 = -0.5f;
            shadow->preset = 1;
            break;
        case 2:
            shadow->f10 = 2.0f;
            shadow->f14 = 0.1f;
            shadow->f18 = 0.0005f;
            shadow->f1c = 0.01f;
            shadow->f20 = 25.0f;
            shadow->f24 = 0.9f;
            shadow->coefficients[0] = 0.5f;
            shadow->coefficients[1] = 0.0f;
            shadow->coefficients[2] = 0.5f;
            shadow->f34 = -15.0f;
            shadow->preset = 2;
            break;
    }
}

// from lb1 gameapi/unk_0066f570.cpp
static i32 edGizShadow_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->shadow_editor == NULL) {
        return 0;
    }
    EDGIZSHADOW *shadow = world->shadow_editor;
    i32 version = EdFileReadChar();
    i32 count = EdFileReadChar();
    for (i32 i = 0; i < count; i++) {
        EdFileReadNuVec(&shadow->direction);
        shadow->f0c = EdFileReadFloat();
        if (version >= 2) {
            shadow->f10 = EdFileReadFloat();
            shadow->f14 = EdFileReadFloat();
        } else {
            shadow->f10 = 2.0f;
            shadow->f14 = 0.5f;
        }
        if (version >= 3) {
            shadow->f18 = EdFileReadFloat();
            shadow->f1c = EdFileReadFloat();
        } else {
            shadow->f18 = 0.0005f;
            shadow->f1c = 0.01f;
        }
        if (version >= 4) {
            shadow->f20 = EdFileReadFloat();
        } else {
            shadow->f20 = 22.0f;
        }
        if (version >= 5) {
            EdFileReadFloat();
            EdFileReadFloat();
        }
        if (version >= 6) {
            shadow->f28 = EdFileReadFloat();
            shadow->f2c = EdFileReadFloat();
            shadow->f30 = EdFileReadFloat();
        }
        if (version >= 7) {
            shadow->f34 = EdFileReadFloat();
        }
        if (version >= 8) {
            shadow->preset = EdFileReadInt();
        }
        if (version >= 9) {
            shadow->f24 = EdFileReadFloat();
            if (version == 9) {
                shadow->f24 = 0.9f;
            }
        } else {
            shadow->f24 = 0.9f;
        }
        if (version < 8) {
            if (world->area != NULL) {
                shadow->preset = (*(u8 *)&world->area->flags & 1) ? 2 : 1;
            }
        } else if (version < 9) {
            shadow->f0c = 0.4f;
            edGizShadow_SetPreset(shadow, 1);
            shadow->preset = 0;
        }
        edGizShadow_SetPreset(shadow, shadow->preset);
    }
    return 1;
}

i32 Unk_InlineUser_00649450(void *world_ptr, void *unused) {
    return edGizShadow_Load(world_ptr, unused);
}

// from lb1 gameapi/unk_0066f570.cpp
void *edGizShadow_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->shadow_editor = (EDGIZSHADOW *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(EDGIZSHADOW);
    memset(world->shadow_editor, 0, sizeof(EDGIZSHADOW));
    world->shadow_editor->direction.x = -2.0f;
    world->shadow_editor->direction.y = -10.0f;
    world->shadow_editor->direction.z = -2.0f;
    // Preset 1 of edGizShadow_SetPreset.
    EDGIZSHADOW *shadow = world->shadow_editor;
    shadow->f10 = 2.0f;
    shadow->f14 = 0.5f;
    shadow->f18 = 0.0001f;
    shadow->f1c = 0.0005f;
    shadow->f20 = 35.0f;
    shadow->f24 = 0.9f;
    shadow->f28 = 1.2f;
    shadow->f2c = 0.48f;
    shadow->f30 = 0.0f;
    shadow->f34 = -0.5f;
    shadow->preset = 1;
    world->shadow_editor->preset = 0;
    return world->shadow_editor;
}

extern i32 edGizShadow_gizmotype_id;

// from lb1 gameapi/unk_0066f570.cpp
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "ShadowEditor";
    addtype.prefix = "";
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = edGizShadow_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = edGizShadow_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = edGizShadow_GetGizmoName;
    addtype.fns.get_output_fn = edGizShadow_GetOutput;
    addtype.fns.get_output_name_fn = edGizShadow_GetOutputName;
    addtype.fns.get_num_outputs_fn = edGizShadow_GetNumOutputs;
    addtype.fns.activate_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = NULL;
    addtype.fns.reserve_buffer_space_fn = edGizShadow_ReserveBufferSpace;
    addtype.fns.load_fn = edGizShadow_Load;
    edGizShadow_gizmotype_id = type_id;
    return &addtype;
}

// from lb1 gameapi/unk_0066f570.cpp
void Unk_006497f0(void) {
}
