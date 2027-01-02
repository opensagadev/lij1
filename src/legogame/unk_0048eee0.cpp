// legogame/unk_0048eee0.cpp: ported from lb1.

#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

extern const f32 g_unk0091110c = 0.001f;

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

i32 GizPanels_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_gizpanels;
    }
    return 0;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

typedef struct GIZPANELSYS_s {
    i32 count;        // 0x00
    GIZPANEL *panels; // 0x04
} GIZPANELSYS;

// from lb1 legogame/unk_0048eee0.cpp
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

char *GizPanel_GetGizmoName(GIZMO *gizmo) {
    GIZPANEL *panel;
    if (gizmo != NULL && (panel = (GIZPANEL *)gizmo->object) != NULL) {
        return panel->name;
    }
    return NULL;
}

#define PANEL_IN_USE 0x1 /* a character works the panel */

void GizPanel_Reset(GIZPANEL_s *panel);

void GizPanel_Reset(GIZPANEL_s *o_);
