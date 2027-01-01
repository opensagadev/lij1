// legogame/gizpanel_0048d720.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/render/core/terrain.h"
#include "legogame/startup.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/world/level.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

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

typedef struct GIZPANELSYS_s {
    i32 count;          // 0x00
    GIZPANEL_s *panels; // 0x04
} GIZPANELSYS;

// The level's object counts, at this game's offsets.
struct PanelLevelCounts {
    u8 pad0[0xff];
    u8 max_levers; // 0xff
    u8 pad100[0x10f - 0x100];
    u8 max_gizpanels; // 0x10f
};

// from lb1 legogame/unk_0048eee0.cpp
void *GizPanels_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->giz_panel_sys = NULL;
    if (((PanelLevelCounts *)world->current_level)->max_levers > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 0xf) & ~0xf;
        world->giz_panel_sys = (panel_load_system_s *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += sizeof(GIZPANELSYS);
        memset(world->giz_panel_sys, 0, sizeof(GIZPANELSYS));
        world->giz_buffer.addr = (world->giz_buffer.addr + 0xf) & ~0xf;
        world->giz_panel_sys->panels = (PANEL_MOVEMENT *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += ((PanelLevelCounts *)world->current_level)->max_gizpanels * sizeof(PANEL_MOVEMENT);
        memset(world->giz_panel_sys->panels, 0, ((PanelLevelCounts *)world->current_level)->max_gizpanels * sizeof(PANEL_MOVEMENT));
    }
    return world->giz_panel_sys;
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

struct SwObjFlags {
    char pad0[0xfc];
    u8 flags;
};

struct SwObjInner {
    char pad0[0x24];
    SwObjFlags *f;
};

struct SwObj {
    char pad0[0x54];
    SwObjInner *inner;
};

struct SwOther {
    char pad0[0x61];
    u8 f61;
};

struct GameObject_s {
    u8 pad0[0x80 - 0x0];
    nuvec_s collision_position;
    u8 pad8c[0x1fc - 0x8c];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    char b257;
    u8 pad258[0x15b0 - 0x258];
};

i32 SuperWeirdo(GameObject_s *object);

// from lb1 legogame/unk_0048eee0.cpp
i32 GizPanel_CanUsePanel(SwObj *obj, SwOther *other) {
    if (other != 0 && obj != 0) {
        if (SuperWeirdo((GameObject_s *)obj) != 0) {
            return 1;
        }
        if (other->f61 == 0 && (obj->inner->f->flags & 8)) {
            return 1;
        }
    }
    return 0;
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

struct GizPanelDrawInfo {
    i32 base;       // 0x00
    i32 i4;         // 0x04
    i32 lid;        // 0x08
    i32 handle;     // 0x0c
    i32 animated;   // 0x10
    i32 i14;        // 0x14
    i32 transition; // 0x18
    i32 state_on;   // 0x1c
    i32 state_off;  // 0x20
    i32 target;     // 0x24
    i32 arm;        // 0x28
    f32 arm_y;      // 0x2c
    f32 arm_z;      // 0x30
    char *use_sfx;  // 0x34
    char *sfx;      // 0x38
};

extern GizPanelDrawInfo g_unk0093e714[1];
extern i32 editor_active;
void EnableShadowMapRendering(i32 mode);
void ResetShadowMapRendering(void);
extern f32 g_unk0093e708;
extern f32 g_unk0093e704;
void EvalAnim(nuhspecial_s *special, float frame, numtx_s *matrix, i32 include_instance_translation);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

typedef struct GIZPANEL_s_48e1d0 {
    u8 pad0[0x40];
    char name[0x10];
    nuvec_s position;
    u16 y_rotation;
    u8 pad5e[0x61 - 0x5e];
    u8 model_variant;
    u8 b62_0 : 1;
    u8 output : 1;
    u8 b62_2 : 1;
    u8 b62_3 : 1;
    u8 b62_4 : 1;
    u8 hide_base : 1;
    u8 hide_target : 1;
    u8 baddie : 1;
    u8 alt_model : 1;
    u8 no_shadow_reset : 1;
    u8 legacy : 1;
    u8 pad64[0x70 - 0x64];
    nuvec_s target_offset;
    u16 arm_pitch;
    u16 arm_roll;
    u16 arm_x_rotation;
    u16 target_pitch;
    u16 target_roll;
    i16 platform_id;
    f32 activation_time;
    f32 target_scale;
    f32 anim_time;
} GIZPANEL_s_48e1d0;

void GizPanels_Draw(void *world_pointer, void *unused, f32 unused_time);

struct GizPanelPlayerData {
    u8 pad0[0x22b];
    u8 b22b; // 0x22b
};

struct GizPanelPlayerChar {
    u8 pad0[0x24];
    GizPanelPlayerData *data; // 0x24
};

struct GizPanelPlayer {
    u8 pad0[0x58 - 0x0];
    GizPanelPlayerChar *character;
    u8 pad5c[0x60 - 0x5c];
    nuvec_s position;
    u8 pad6c[0x84 - 0x6c];
    nuvec_s coll_pos;
    u8 pad90[0x1e0 - 0x90];
    f32 f1e0;
    u8 pad1e4[0x1fc - 0x1e4];
    u32 flags;
    u8 pad200[0x257 - 0x200];
    u8 dead;
};

extern GizPanelDrawInfo g_unk0093e714[1];
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene, nuinstanim_s *anim);
extern nugscn_s *things_scene;
extern i32 g_unk00960e90;
void PlaySfx(char *name, nuvec_s *position);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern f32 FRAMETIME;

typedef struct GIZPANEL_s_48dd50 {
    u8 pad0[0x40];
    char name[0x10];
    nuvec_s position;
    u16 y_rotation;
    u8 pad5e[0x61 - 0x5e];
    u8 model_variant;
    u8 b62_0 : 1;
    u8 output : 1;
    u8 b62_2 : 1;
    u8 b62_3 : 1;
    u8 b62_4 : 1;
    u8 hide_base : 1;
    u8 hide_target : 1;
    u8 baddie : 1;
    u8 alt_model : 1;
    u8 no_shadow_reset : 1;
    u8 legacy : 1;
    u8 pad64[0x70 - 0x64];
    nuvec_s target_offset;
    u16 arm_pitch;
    u16 arm_roll;
    u16 arm_x_rotation;
    u16 target_pitch;
    u16 target_roll;
    i16 platform_id;
    f32 activation_time;
    f32 target_scale;
    f32 anim_time;
} GIZPANEL_s_48dd50;

void GizPanel_Reset(GIZPANEL_s *panel);

void GizPanel_Reset(GIZPANEL_s *o_);
