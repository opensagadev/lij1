// gameapi/unk_00648ef0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Portal gizmo file (saga
// legoapi/gizmos/transport/gizportal.cpp, Portal_GetMaxGizmos ..
// Portal_RegisterGizmo 0x66f460).

#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>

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

// GLOBAL: LEGOINDY 0x0093a614
extern char *g_unk0093a614; // "portal_"

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void NuPortalSetActiveDirect(NUPORTAL *portal, i32 active);

void PortalDoors_Reset(WORLDINFO_s *world);

int sprintf(char *buf, const char *fmt, ...);
// GLOBAL: LEGOINDY 0x00ad4750
i32 portal_gizmotype_id;

// FUNCTION: LEGOINDY 0x00648ef0
i32 Portal_GetMaxGizmos(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world == NULL || world->scn140 == NULL) {
        return 0;
    }
    return world->scn140->max_portals;
}

// FUNCTION: LEGOINDY 0x00648f10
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

// FUNCTION: LEGOINDY 0x00648f70
char *Portal_GetGizmoName(GIZMO *gizmo) {
    static char name[16];
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    NUPORTAL *portal = (NUPORTAL *)gizmo->object;
    sprintf(name, "%s%d", g_unk0093a614, portal->id);
    return name;
}

// FUNCTION: LEGOINDY 0x00648fb0
i32 Portal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL && (((NUPORTAL *)gizmo->object)->is_active & 1)) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00648fd0
i32 Portal_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00648fe0
char *Portal_GetOutputName(GIZMO *gizmo, i32 output_index) {
    static char name[64] = "Active";
    return name;
}

// FUNCTION: LEGOINDY 0x00648ff0
void Portal_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    NuPortalSetActiveDirect((NUPORTAL *)gizmo->object, active);
}

// FUNCTION: LEGOINDY 0x00649010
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

// FUNCTION: LEGOINDY 0x00649060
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

// FUNCTION: LEGOINDY 0x00649110
void *Portals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZPORTALPROGRESS));
}

// FUNCTION: LEGOINDY 0x00649130
void Portals_ClearProgress(void *world, void *progress_ptr) {
    GIZPORTALPROGRESS *progress = (GIZPORTALPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    progress->progress_mask[0] = ~0u;
}

// FUNCTION: LEGOINDY 0x00649140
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

// FUNCTION: LEGOINDY 0x006491d0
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
