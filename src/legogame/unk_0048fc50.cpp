// legogame/unk_0048fc50.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZPANEL_s {
    u8 pad0[0x40];
    char name[0x10];  // 0x40
    nuvec_s position; // 0x50
    u16 y_rotation;   // 0x5c
    u8 pad5e[0x61 - 0x5e];
    u8 model_variant;       // 0x61
    u8 b62_0 : 1;           // 0x62
    u8 output : 1;          // 0x62 bit 1
    u8 b62_2 : 1;           // 0x62 bit 2
    u8 b62_3 : 1;           // 0x62 bit 3
    u8 b62_4 : 1;           // 0x62 bit 4
    u8 hide_base : 1;       // 0x62 bit 5
    u8 hide_target : 1;     // 0x62 bit 6
    u8 baddie : 1;          // 0x62 bit 7
    u8 alt_model : 1;       // 0x63
    u8 no_shadow_reset : 1; // 0x63 bit 1
    u8 legacy : 1;          // 0x63 bit 2
    u8 pad64[0x70 - 0x64];
    nuvec_s target_offset; // 0x70
    u16 arm_pitch;         // 0x7c
    u16 arm_roll;          // 0x7e
    u16 arm_x_rotation;    // 0x80
    u16 target_pitch;      // 0x82
    u16 target_roll;       // 0x84
    i16 platform_id;       // 0x86
    f32 activation_time;   // 0x88
    f32 target_scale;      // 0x8c
    f32 anim_time;         // 0x90
} GIZPANEL;

typedef struct GIZPANELSYS_s {
    i32 count;        // 0x00
    GIZPANEL *panels; // 0x04
} GIZPANELSYS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" i32 EdFileReadInt(void);

extern "C" u16 EdFileReadUnsignedShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 GizPanels_Load(void *world_pointer, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
    GIZPANELSYS *system;
    i32 version;
    i32 index;
    i32 length;
    u8 value;
    if (world == NULL || world->gizpanel_sys == NULL) {
        return 0;
    }
    system = world->gizpanel_sys;
    if (world->gizpanel_sys->count == 0) {
        version = EdFileReadInt();
        system->count = EdFileReadInt();
        for (index = 0; index < system->count; ++index) {
            length = EdFileReadInt();
            EdFileRead(system->panels[index].name, length);
            EdFileReadNuVec(&system->panels[index].position);
            system->panels[index].y_rotation = EdFileReadUnsignedShort();
            value = (u8)EdFileReadChar();
            system->panels[index].model_variant = value;
            if (version >= 3) {
                value = (u8)EdFileReadChar();
                system->panels[index].hide_base = value & 1;
            }
            if (version >= 4) {
                EdFileReadNuVec(&system->panels[index].target_offset);
                system->panels[index].target_scale = EdFileReadFloat();
            } else {
                system->panels[index].target_offset.y = 0.0f;
                system->panels[index].target_offset.x = 0.0f;
                system->panels[index].target_offset.z = -0.4f;
                system->panels[index].target_scale = 1.0f;
            }
            if (version >= 5) {
                value = (u8)EdFileReadChar();
                system->panels[index].hide_target = value & 1;
            }
            if (version >= 6) {
                value = (u8)EdFileReadChar();
                system->panels[index].baddie = value & 1;
                value = (u8)EdFileReadChar();
                system->panels[index].alt_model = value & 1;
            }
            if (version >= 7) {
                value = (u8)EdFileReadChar();
                system->panels[index].no_shadow_reset = value & 1;
            }
            if (version >= 8) {
                value = (u8)EdFileReadChar();
                system->panels[index].legacy = value != 0;
            } else {
                system->panels[index].legacy = 0;
            }
        }
        return 1;
    }
    return 0;
}

void GizPanel_SetVisibility(GIZMO *gizmo, i32 visible);

extern char *g_unklb1x0093e74c;

i32 GizPanels_GetMaxGizmos(void *world_ptr);

void GizPanels_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->gizpanel_sys == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
        if (NuStrLen(world->gizpanel_sys->panels[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->gizpanel_sys->panels[i]);
        }
    }
}

char *GizPanel_GetGizmoName(GIZMO *gizmo);

#define PANEL_IN_USE 0x1 /* a character works the panel */

i32 GizPanel_GetOutput(GIZMO *gizmo, i32 a, i32 b);

char *GizPanel_GetOutputName(GIZMO *gizmo, i32 output_index);

i32 GizPanel_GetNumOutputs(GIZMO *gizmo);

void *GizPanels_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);

void GizPanels_ClearProgress(void *world, void *progress_ptr);

void GizPanel_Update(void *world, void *unused, f32 dt);

void GizPanels_Draw(void *world, void *unused, f32 dt);

void *GizPanels_ReserveBufferSpace(void *world);
i32 panel_gizmotype_id = -1;

void GizPanels_StoreProgress(void *world_ptr, void *unused, void *data) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    u32 *progress = (u32 *)data;
    if (progress == NULL) {
        return;
    }
    progress[0] = 0;
    memset(&progress[1], 0xff, 8);
    if (world == NULL || world->gizpanel_sys == NULL || world->gizpanel_sys->panels == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
        if (i >= 32) {
            break;
        }
        GIZPANEL *panel = &world->gizpanel_sys->panels[i];
        i32 word = i / 32;
        u32 bit = 1 << (i % 32);
        if (panel->output) {
            progress[word] |= bit;
        }
        if (!panel->b62_2) {
            progress[word + 2] &= ~bit;
        }
        if (!panel->b62_3) {
            progress[word + 1] &= ~bit;
        }
    }
}

extern char *g_unklb1x0093e748;

void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx_count);

void GizPanels_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->gizpanel_sys == NULL || world->gizpanel_sys->count == 0) {
        return;
    }
    if (g_unklb1x0093e748 != NULL) {
        AddLevelSfxFromName(g_unklb1x0093e748, sfx_ids, sfx_count, max_sfx);
    }
    if (g_unklb1x0093e74c != NULL) {
        AddLevelSfxFromName(g_unklb1x0093e74c, sfx_ids, sfx_count, max_sfx);
    }
}

void GizPanel_Reset(GIZPANEL_s *panel);

void GizPanel_Reset(GIZPANEL_s *o_);

void GizPanels_Reset(void *world_ptr, void *unused, void *data) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    u32 *progress = (u32 *)data;
    if (world == NULL) {
        return;
    }
    GIZPANELSYS *sys = world->gizpanel_sys;
    if (sys == NULL || sys->panels == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        GIZPANEL *panel = &sys->panels[i];
        GizPanel_Reset(panel);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i % 32);
            if (progress[word] & bit) {
                panel->output = 1;
            }
            panel->b62_2 = (progress[word + 2] & bit) != 0;
            panel->b62_3 = (progress[word + 1] & bit) != 0;
        }
    }
}

void GizPanel_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZPANEL *panel = (GIZPANEL *)gizmo->object;
        panel->b62_3 = active != 0;
        if (active) {
            GizPanel_Reset(panel);
        }
    }
}

ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    panel_gizmotype_id = type_id;
    addtype.name = "Panel";
    addtype.prefix = "";
    addtype.progress_size = 0xc;
    addtype.fns.get_max_gizmos_fn = GizPanels_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizPanels_AddGizmos;
    addtype.fns.late_update_fn = GizPanel_Update;
    addtype.fns.draw_fn = GizPanels_Draw;
    addtype.fns.get_gizmo_name_fn = GizPanel_GetGizmoName;
    addtype.fns.get_output_fn = GizPanel_GetOutput;
    addtype.fns.get_output_name_fn = GizPanel_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizPanel_GetNumOutputs;
    addtype.fns.activate_fn = GizPanel_Activate;
    addtype.fns.set_visibility_fn = GizPanel_SetVisibility;
    addtype.fns.allocate_progress_data_fn = GizPanels_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizPanels_ClearProgress;
    addtype.fns.store_progress_fn = GizPanels_StoreProgress;
    addtype.fns.reset_fn = GizPanels_Reset;
    addtype.fns.reserve_buffer_space_fn = GizPanels_ReserveBufferSpace;
    addtype.fns.load_fn = GizPanels_Load;
    addtype.fns.add_level_sfx_fn = GizPanels_AddLevelSfx;
    return &addtype;
}
