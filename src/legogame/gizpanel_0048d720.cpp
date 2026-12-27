// legogame/gizpanel_0048d720.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/render/core/terrain.h"
#include "legogame/startup.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Terrain helper private to these callers (panel arrives in ESI). */
static void GizPanel_CreateTerrain(PANEL_MOVEMENT *panel) {
    if (panel == NULL) {
        return;
    }
    if (panel->platform_id != -1) {
        DeletePlatinst(panel->platform_id);
    }
    switch (panel->model_variant) {
        case PANEL_VARIANT_ASTROMECH:
            panel->platform_id = NewPlatPickupInst(panel, 4);
            break;
        case PANEL_VARIANT_PROTOCOL_DROID:
            panel->platform_id = NewPlatPickupInst(panel, 7);
            break;
        case PANEL_VARIANT_BOUNTY_HUNTER:
            panel->platform_id = NewPlatPickupInst(panel, 5);
            break;
        case PANEL_VARIANT_STORMTROOPER:
            panel->platform_id = NewPlatPickupInst(panel, 6);
            break;
        default:
            break;
    }
    PlatInstRotate(panel->platform_id, 1);
}

i32 GizPanel_Load(void *world_pointer, void *unused) {
    WORLDINFO *world = (WORLDINFO *)world_pointer;
    PANEL_SYSTEM *system;
    i32 version;
    i32 index;
    i32 length;
    u8 value;
    if (world == NULL || world->giz_panel_sys == NULL) {
        return 0;
    }
    system = world->giz_panel_sys;
    if (world->giz_panel_sys->count == 0) {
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
                system->panels[index].no_models = value & 1;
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
                system->panels[index].no_target = value & 1;
            }
            if (version >= 6) {
                value = (u8)EdFileReadChar();
                system->panels[index].alt_animated = value & 1;
                value = (u8)EdFileReadChar();
                system->panels[index].alt_base = value & 1;
            }
            if (version >= 7) {
                value = (u8)EdFileReadChar();
                system->panels[index].casts_shadow = value & 1;
            }
            if (version >= 8) {
                value = (u8)EdFileReadChar();
                system->panels[index].no_voice_in_story = value != 0;
            } else {
                system->panels[index].no_voice_in_story = 0;
            }
        }
        return 1;
    }
    return 0;
}

void GizPanel_SetVisibility(GIZMO *gizmo, i32 visible) {
    PANEL_MOVEMENT *panel;
    i32 was_visible;
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    panel = (PANEL_MOVEMENT *)gizmo->object;
    was_visible = panel->visible;
    panel->visible = visible != 0;
    if (panel->visible && !was_visible) {
        GizPanel_CreateTerrain(panel);
    } else if (!panel->visible && was_visible) {
        DeletePlatinst(panel->platform_id);
    }
}

// TCS layout, from saga-pc legoapi/gizmos/object/hatmachine.h
struct HATMACHINE {         // size 0xa0
    NUMTX matrix;           // 0x00
    char name[16];          // 0x40
    NUVEC position;         // 0x50
    u16 yaw;                // 0x5c
    u8 configured_hat;      // 0x5e
    u8 displayed_hat;       // 0x5f
    i8 animation_state;     // 0x60
    u8 model_letter;        // 0x61
    i8 model_special_index; // 0x62

    union { // size 0x1
        u8 flags;

        struct {                        // size 0x1
            u8 state_bit0 : 1;          // 0x63:0
            u8 state_bit1 : 1;          // 0x63:1
            u8 visible : 1;             // 0x63:2
            u8 enabled : 1;             // 0x63:3
            u8 reserved_state_bits : 4; // 0x63:4
        };
    }; // 0x63

    NUVEC player_position; // 0x64
    NUVEC target_offset;   // 0x70
    u16 terrain_pitch;     // 0x7c
    u16 terrain_roll;      // 0x7e
    i16 platform_id;       // 0x80
    u16 reserved_82;       // 0x82
    f32 hat_delay;         // 0x84
    f32 state_duration;    // 0x88
    f32 state_elapsed;     // 0x8c
    f32 scale;             // 0x90
    f32 animation_time;    // 0x94
    f32 idle_bounce_timer; // 0x98
    u8 reserved_9c[4];     // 0x9c
};

// from saga-pc legogame/hatmachine.cpp
extern "C" void Hat_GetAbsTargetPos(HATMACHINE *machine, NUVEC *position) {
    if (machine != NULL && position != NULL) {
        NUVEC offset = machine->target_offset;
        NuVecRotateY(&offset, &offset, machine->yaw);
        offset.x += machine->position.x;
        offset.z += machine->position.z;
        *position = offset;
    }
}

PANEL_MOVEMENT *GizPanel_FindByName(WORLDINFO *world, char *name) {
    PANEL_MOVEMENT *panel;
    i32 index;
    if (world == NULL || world->giz_panel_sys == NULL) {
        return NULL;
    }
    panel = world->giz_panel_sys->panels;
    for (index = 0; index < world->giz_panel_sys->count; index++, panel++) {
        if (NuStrICmp(panel->name, name) == 0) {
            return panel;
        }
    }
    return NULL;
}

extern "C" PANEL_MOVEMENT *GizPanel_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance_squared,
                                                i32 check_eligibility) {
    PANEL_SYSTEM *system;
    PANEL_MOVEMENT *nearest = NULL;
    f32 nearest_distance = 1.0e9f;
    i32 index;
    if (world == NULL || world->giz_panel_sys == NULL) {
        return NULL;
    }
    system = world->giz_panel_sys;
    for (index = 0; index < system->count; ++index, system = world->giz_panel_sys) {
        PANEL_MOVEMENT *panel = &system->panels[index];
        f32 distance;
        if (object != NULL) {
            NUVEC target;
            if ((panel->flags & PANEL_ACTIVE) == 0 || (panel->flags & PANEL_VISIBLE) == 0 ||
                (panel->flags & (PANEL_IN_USE | PANEL_USED)) != 0 || panel->floor_position.y == 2000000.0f) {
                continue;
            }
            if (check_eligibility != 0 && GizPanel_CanUsePanel(object, panel) == 0) {
                continue;
            }
            GizPanel_GetAbsTargetPos(panel, &target, 0);
            distance = NuVecDistSqr(position, &target, NULL);
        } else {
            distance = NuVecDistSqr(position, &panel->position, NULL);
        }
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest = panel;
        }
    }
    if (distance_squared != NULL) {
        *distance_squared = nearest_distance;
    }
    return nearest;
}

void GizPanel_Reset(GIZPANEL_s *panel);

void GizPanel_Reset(GIZPANEL_s *o_);
