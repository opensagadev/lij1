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

extern i32 editor_active;

// One panel model's objects and sounds, at this game's offsets.
struct GizPanelModelInfo { // size 0x38
    i32 base;              // 0x00
    i32 i4;                // 0x04
    i32 lid;               // 0x08
    i32 handle;            // 0x0c
    i32 animated;          // 0x10
    i32 i14;               // 0x14
    i32 transition;        // 0x18
    i32 state_on;          // 0x1c
    i32 state_off;         // 0x20
    i32 target;            // 0x24
    i32 arm;               // 0x28
    f32 arm_y;             // 0x2c
    f32 arm_z;             // 0x30
    char *sfx;             // 0x34
};

// The moving part of a panel, at this game's offsets.
struct GizPanelArm { // size 0x94
    u8 pad0[0x50];
    nuvec_s position; // 0x50
    u16 y_rotation;   // 0x5c
    u8 pad5e[0x61 - 0x5e];
    u8 model_variant; // 0x61
    u8 b62_0 : 1;     // 0x62
    u8 output : 1;
    u8 b62_2 : 1;
    u8 b62_3 : 1;
    u8 b62_4 : 1;
    u8 hide_base : 1;
    u8 hide_target : 1;
    u8 : 1;
    u8 : 1; // 0x63
    u8 casts_shadow : 1;
    u8 pad64[0x70 - 0x64];
    nuvec_s target_offset; // 0x70
    u16 arm_pitch;         // 0x7c
    u16 arm_roll;          // 0x7e
    u16 arm_x_rotation;    // 0x80
    u16 target_pitch;      // 0x82
    u16 target_roll;       // 0x84
    u8 pad86[0x88 - 0x86];
    f32 active_time;     // 0x88
    f32 target_scale;    // 0x8c
    f32 activation_time; // 0x90
};

typedef struct GIZPANEL_s GIZPANEL;
extern GizPanelModelInfo g_unk00911114[1];

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 padf;              // 0x0f
};

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
struct nugscn_s;
f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene, nuinstanim_s *anim);
struct nugscn_s;
void PlaySfx(char *name, nuvec_s *position);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);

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

struct nugscn_s;

extern nugscn_s *things_scene;
extern f32 FRAMETIME;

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

void EnableShadowMapRendering(i32 mode);
void ResetShadowMapRendering(void);
void GizPanel_GetAbsTargetPos(struct GIZPANEL_s *panel, nuvec_s *position, i32 alternate);
void EvalAnim(nuhspecial_s *special, float frame, numtx_s *matrix, i32 include_instance_translation);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  numtx_s *particle_orientation);
extern "C" f32 NuAtanf(i32 dx, i32 dy);
static f32 panel_picture_z = -0.123f;
static f32 panel_picture_y = 0.0775f;

struct PanelDebris { // size 0x14
    i32 effect;
    u8 pad4[0x14 - 0x4];
};

struct PanelDebrisSys {
    u8 pad0[0x8];
    PanelDebris *entries; // 0x08
};

// from lb1 batman/unk_0048eee0.cpp
void GizPanels_Draw(void *world_pointer, void *unused, f32 unused_time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
    if (world == NULL) {
        return;
    }
    GIZPANELSYS *system = ((struct GIZPANELSYS_s *)world->giz_panel_sys);
    if (system == NULL || system->count == 0) {
        return;
    }
    u16 target_spin = (u16)((f64)NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
    f32 target_alpha =
        (f64)NuSinApprox((i32)((f64)NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * (f64)0.2f + (f64)0.8f;
    numtx_s base_matrix;
    for (i32 i = 0; i < system->count; i++) {
        GizPanelArm *panel = &((GizPanelArm *)system->panels)[i];
        GizPanelModelInfo *info = &g_unk00911114[panel->model_variant];
        if (!panel->b62_2 && editor_active == 0) {
            continue;
        }
        if (!panel->casts_shadow) {
            EnableShadowMapRendering(0);
        } else {
            ResetShadowMapRendering();
        }
        NuMtxSetRotationY(&base_matrix, panel->y_rotation);
        NuMtxTranslate(&base_matrix, &panel->position);
        if (!panel->hide_base && info->base != -1 && ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->base].active) {
            NuSpecialDrawAt(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->base].special, &base_matrix);
        }
        if (!panel->hide_base) {
            i32 state = panel->output ? info->state_on : info->state_off;
            if (state != -1 && ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[state].active) {
                NuSpecialDrawAt(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[state].special, &base_matrix);
            }
        }
        if (!panel->hide_base && (panel->active_time > 0.0f || editor_active != 0) && info->animated != -1 &&
            ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->animated].active) {
            nuvec_s picture_offset;
            nuvec_s transition_offset;
            numtx_s transition_base;
            numtx_s animated_matrix;
            f32 frame;
            picture_offset.x = 0.0f;
            picture_offset.y = panel_picture_y;
            picture_offset.z = panel_picture_z;
            transition_offset.x = 0.0f;
            transition_offset.y = panel_picture_y;
            transition_offset.z = (f64)panel_picture_z - (f64)0.0005f;
            NuVecRotateY(&picture_offset, &picture_offset, panel->y_rotation);
            NuVecRotateY(&transition_offset, &transition_offset, panel->y_rotation);
            transition_base = base_matrix;
            NuMtxTranslate(&base_matrix, &picture_offset);
            NuMtxTranslate(&transition_base, &transition_offset);
            if (panel->active_time < 1.2f && editor_active == 0 && info->transition != -1 &&
                ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->transition].active) {
                f32 progress = panel->active_time / 1.2f;
                frame = panel->active_time / 1.2f * 23.0 + 1.0;
                EvalAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->transition].special, frame, &animated_matrix, 0);
                animated_matrix.m32 = 0.0f;
                animated_matrix.m31 = 0.0f;
                animated_matrix.m30 = 0.0f;
                NuMtxMulVU0(&animated_matrix, &animated_matrix, &transition_base);
                f32 alpha = 1.0f - progress;
                NuSpecialDrawAtAlpha(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->transition].special, &animated_matrix, alpha);
                frame = (f64)panel->active_time / (f64)0.8f * 24.0 + 1.0;
                EvalAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->animated].special, frame, &animated_matrix, 0);
                animated_matrix.m32 = 0.0f;
                animated_matrix.m31 = 0.0f;
                animated_matrix.m30 = 0.0f;
                NuMtxMulVU0(&animated_matrix, &animated_matrix, &base_matrix);
                NuSpecialDrawAtAlpha(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->animated].special, &animated_matrix, 1.0f);
            } else {
                frame = (f64)panel->active_time / (f64)0.8f * 24.0 + 1.0;
                EvalAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->animated].special, frame, &animated_matrix, 0);
                animated_matrix.m32 = 0.0f;
                animated_matrix.m31 = 0.0f;
                animated_matrix.m30 = 0.0f;
                NuMtxMulVU0(&animated_matrix, &animated_matrix, &base_matrix);
                NuSpecialDrawAtAlpha(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->animated].special, &animated_matrix, 1.0f);
            }
        }
        if (!panel->hide_target && panel->b62_3 && panel->target_offset.y != 2000000.0 && info->target != -1 &&
            ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->target].active) {
            nuvec_s target_position;
            GizPanel_GetAbsTargetPos((struct GIZPANEL_s *)panel, &target_position, 0);
            NuMtxSetRotationY(&base_matrix, target_spin);
            if (panel->target_roll != 0) {
                NuMtxRotateZ(&base_matrix, panel->target_roll);
            }
            if (panel->target_pitch != 0) {
                NuMtxRotateX(&base_matrix, panel->target_pitch);
            }
            NuMtxTranslate(&base_matrix, &target_position);
            NuMtxPreScaleU(&base_matrix, panel->target_scale);
            NuSpecialDrawAtAlpha(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->target].special, &base_matrix,
                                 panel->b62_0 ? 0.0f : target_alpha);
        }
        if (!panel->hide_base && info->arm != -1 && ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->arm].active) {
            nuvec_s arm_offset;
            arm_offset.x = 0.0f;
            arm_offset.y = info->arm_y;
            arm_offset.z = info->arm_z;
            NuVecRotateX(&arm_offset, &arm_offset, panel->arm_x_rotation);
            NuVecRotateY(&arm_offset, &arm_offset, panel->y_rotation);
            NuMtxSetRotationX(&base_matrix, panel->arm_x_rotation);
            NuMtxRotateY(&base_matrix, panel->y_rotation);
            NuMtxPreRotateX(&base_matrix, panel->arm_pitch);
            NuMtxRotateY(&base_matrix, panel->arm_roll);
            NuMtxTranslate(&base_matrix, &panel->position);
            NuMtxTranslate(&base_matrix, &arm_offset);
            NuSpecialDrawAt(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->arm].special, &base_matrix);
        }
        if (!panel->hide_base && info->lid != -1 && ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->lid].active) {
            nuvec_s offset;
            offset.x = 0.0381f;
            offset.y = 0.2438f;
            offset.z = 0.0f;
            if (NuSpecialGetInstAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->lid].special) != NULL) {
                nuvec_s position;
                nuvec_s spark;
                i32 angle;
                EvalAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->lid].special, panel->activation_time, &base_matrix, 0);
                position = v010;
                NuVecMtxTranslate(&position, &position, &base_matrix);
                angle = (i32)NuAtanf((i32)position.y, (i32)position.z);
                NuMtxTranslate(&base_matrix, &offset);
                NuMtxRotateY(&base_matrix, panel->y_rotation);
                NuMtxTranslate(&base_matrix, &panel->position);
                NuSpecialDrawAt(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->lid].special, &base_matrix);
                NuMtxGetTranslation(&base_matrix, &position);
                f32 radius = (f64)NuFmod(GameTimer.time_elapsed, 3.0f) / 3.0 * (f64)0.15f;
                spark.x = NuSinApprox(angle) * radius;
                spark.y = NuSinApprox(angle + 0x4000) * radius;
                spark.z = 0.0f;
                NuVecRotateY(&spark, &spark, panel->y_rotation);
                NuVecAdd(&position, &position, &spark);
                AddVariableShotDebrisEffectTimed1(((PanelDebrisSys *)WORLD->game_debris_sys)->entries[171].effect, &position, 40, FRAMETIME,
                                                  0, 0, NULL);
                NuMtxPreRotateZ(&base_matrix, 0x1555);
                NuVecNeg(&offset, &offset);
                NuMtxPreTranslate(&base_matrix, &offset);
            }
        }
        if (!panel->hide_base && info->handle != -1 && ((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->handle].active) {
            nuvec_s offset;
            nuvec_s position;
            nuvec_s spark;
            offset.x = -0.0381f;
            offset.y = 0.2438f;
            offset.z = 0.0f;
            NuSpecialGetInstAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->handle].special);
            EvalAnim(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->handle].special, panel->activation_time, &base_matrix, 0);
            NuMtxTranslate(&base_matrix, &offset);
            NuMtxRotateY(&base_matrix, panel->y_rotation);
            NuMtxTranslate(&base_matrix, &panel->position);
            NuSpecialDrawAt(&((LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[info->handle].special, &base_matrix);
            NuMtxGetTranslation(&base_matrix, &position);
            f32 radius = (f64)NuFmod(GameTimer.time_elapsed, 3.0f) / 3.0 * (f64)0.15f;
            spark.x = NuSinApprox(-0x1555) * radius;
            spark.y = NuSinApprox(-0x1555 + 0x4000) * radius;
            spark.z = 0.0f;
            NuVecRotateY(&spark, &spark, panel->y_rotation);
            NuVecAdd(&position, &position, &spark);
            AddVariableShotDebrisEffectTimed1(((PanelDebrisSys *)WORLD->game_debris_sys)->entries[171].effect, &position, 40, FRAMETIME, 0,
                                              0, NULL);
        }
    }
    ResetShadowMapRendering();
}

// from lb1 batman/unk_0048eee0.cpp
extern "C" void GizPanel_Update(void *world_pointer, void *unused, f32 delta_time) {
    nuvec_s position;
    nuvec_s direction;
    u16 target_x;
    u16 target_y;
    WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
    GIZPANELSYS *system = ((struct GIZPANELSYS_s *)world->giz_panel_sys);
    GameObject_s *nearest_player = NULL;
    nuvec_s nearest_direction;
    i32 index;
    if (system == NULL) {
        return;
    }
    for (index = 0; index < system->count; ++index) {
        GizPanelArm *panel = &((GizPanelArm *)system->panels)[index];
        nuinstanim_s *anim =
            NuSpecialGetInstAnim(&((struct LEVEL_OBJECT_RUNTIME_s *)world->level_objects)[g_unk00911114[panel->model_variant].lid].special);
        if (anim != NULL) {
            f32 end = NuGScnInstanceAnimEndFrame(things_scene, anim);
            f32 t = anim->tfactor * delta_time + panel->activation_time;
            panel->activation_time = t;
            if (end < t) {
                panel->activation_time = 1.0f;
            }
        }
        if (panel->b62_3) {
            f32 nearest_distance = 1000000000.0f;
            f32 maximum_distance;
            i32 player_index;
            nearest_player = NULL;
            maximum_distance = panel->b62_4 ? 1.21f : 0.80999994f;
            for (player_index = 0; player_index < 8; ++player_index) {
                GameObject_s *player = ((struct GameObject_s **)Player)[player_index];
                if (player != NULL && (player->flags1fc & 0x1000) != 0 && player->b257 == 0) {
                    f32 distance;
                    position = panel->position;
                    distance = NuVecDistSqr(&position, &player->collision_position, &direction);
                    if (distance < nearest_distance && distance < maximum_distance) {
                        nearest_distance = distance;
                        nearest_direction = direction;
                        nearest_player = ((struct GameObject_s **)Player)[player_index];
                    }
                }
            }
        }
        if (nearest_player != NULL) {
            u16 previous_x = panel->arm_pitch;
            u16 previous_y = panel->arm_roll;
            FindAnglesXY(&nearest_direction, &target_x, &target_y);
            target_y -= panel->y_rotation;
            if (previous_y <= 0x4000 && target_y > 0x4000 && target_y < 0xc000) {
                target_y = 0x4000;
            } else if (previous_y >= 0xc000 && target_y > 0x4000 && target_y < 0xc000) {
                target_y = 0xc000;
            }
            if (previous_x <= 0x4000 && target_x > 0x4000 && target_x < 0xc000) {
                target_x = (u16)(panel->y_rotation + 0x4000);
            } else if (previous_x >= 0xc000 && target_x > 0x4000 && target_x < 0xc000) {
                target_x = 0xc000;
            }
            panel->arm_pitch = SeekRot(panel->arm_pitch, target_x, 5.0f);
            panel->arm_roll = SeekRot(panel->arm_roll, target_y, 5.0f);
            if (!panel->b62_4) {
                panel->active_time = 0.0f;
                panel->b62_4 = 1;
                PlaySfx("DPanelAct", &panel->position);
            } else {
                f32 time = panel->active_time + FRAMETIME;
                panel->active_time = time;
                if ((f64)time > (f64)0.8f) {
                    panel->active_time = 0.8f;
                }
            }
        } else {
            panel->arm_pitch = SeekRot(panel->arm_pitch, 0xe000, 10.0f);
            panel->arm_roll = SeekRot(panel->arm_roll, 0, 10.0f);
            if (panel->b62_4) {
                PlaySfx("DPanelDis", &panel->position);
            }
            panel->b62_4 = 0;
            if (panel->active_time > 0.0f) {
                f32 time = panel->active_time - delta_time;
                panel->active_time = time;
                if (time < 0.0f) {
                    panel->active_time = 0.0f;
                }
            }
        }
    }
}

extern GizPanelDrawInfo g_unk0093e714[1];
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
extern i32 g_unk00960e90;
void PlaySfx(char *name, nuvec_s *position);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);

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
