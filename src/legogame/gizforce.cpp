// legogame/gizforce.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/gizbombgen.h"
#include "legoapi/gizmos/trigger/gizrandom.h"
#include "legoapi/gizmos/trigger/giztimer.h"
#include "legoapi/props/doors/doors.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmos/fx/guidelines.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/tightrope.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" void GizForces_Draw(void *world_pointer, void *system_pointer, f32 unused) {
    WORLDINFO *world = (WORLDINFO *)world_pointer;
    GIZFORCESYS *system = (GIZFORCESYS *)system_pointer;
    GIZFORCE *force;
    GAMEANIMOBJ *object;
    NUMTX *draw_matrix;
    NUMTX reflection;
    f32 reflection_height;
    i32 index;
    if (system == NULL) {
        return;
    }
    force = system->forces;
    for (index = 0; index < system->count; ++index, ++force) {
        if (!(force->runtime_flags & GIZFORCE_VISIBLE) || !(force->runtime_flags & GIZFORCE_ON_SCREEN) ||
            (force->room_id >= 0 && world->rooms_visible_ptr[force->room_id] == 0)) {
            continue;
        }
        ResetShadowMapRendering();
        if (force->config_flags & GIZFORCE_CONFIG_REFLECTION) {
            GameAnimSet_DrawReflection(force->anim_set, 2, force->vertical_range, NULL);
        }
        if (!(force->config_flags & GIZFORCE_CONFIG_SHADOW)) {
            EnableShadowMapRendering(0);
        }
        if (!(force->config_flags & GIZFORCE_CONFIG_BASE_SOCKET) || !(force->runtime_flags & GIZFORCE_SOCKET_HIDDEN)) {
            continue;
        }
        object = force->anim_set->objects;
        if (object == NULL) {
            continue;
        }
        draw_matrix = NuSpecialGetDrawMtx(&object->special);
        NuSpecialDrawAt(&force->along_socket, draw_matrix);
        if (force->config_flags & GIZFORCE_CONFIG_REFLECTION) {
            reflection_height = force->vertical_range + draw_matrix->m31;
            if (MatrixReflection(draw_matrix, 2, reflection_height, WORLD->current_level->reflection_y, &reflection)) {
                NuRndrStartReflectionRender(0);
                NuSpecialDrawAt(&force->along_socket, &reflection);
                NuRndrEndReflectionRender();
            }
        }
    }
    ResetShadowMapRendering();
}

struct Unk00487280Cam {
    char pad0[0x7c];
    u8 flags;
};

struct Unk004851f0World {
    char pad0[0x130];
    Unk00487280Cam *cam;
};

struct Unk004851f0Player {
    u8 pad0[0x1fc - 0x0];
    u8 flags;
    u8 pad1fd[0xb4c - 0x1fd];
    i32 b64;
    u8 padb50[0xb54 - 0xb50];
    f32 b6c;
    u8 padb58[0xb6a - 0xb58];
    u8 b82;
    u8 padb6b[0xb6c - 0xb6b];
};

// from lb1 legogame/gizactions_unk.cpp
i32 FUN_004851f0() {
    i32 index;
    i32 found = 0;
    if (((Unk004851f0World *)WORLD)->cam == 0 || !(((Unk004851f0World *)WORLD)->cam->flags & 0x40)) {
        index = 0;
        while (!found && index < 2) {
            Unk004851f0Player *object = (Unk004851f0Player *)Player[index];
            if (object != 0 && (object->flags & 0x80) != 0 && object->b6c > 0.0f && object->b64 != 0 && object->b82 == 0) {
                found = 1;
            } else {
                ++index;
            }
        }
        if (found) {
            return 1;
        }
    }
    return 0;
}

i32 GizForce_StoodOnForce(GIZFORCE *force, GAMEOBJECT *object) {
    GAMEANIMOBJ *animation;
    if (!(force->runtime_flags & GIZFORCE_ON_PLATFORM) || object->terrain_platform_id == -1) {
        return 0;
    }
    for (animation = force->anim_set->objects; animation != NULL; animation = animation->next) {
        if (animation->force_data->platform_id == object->terrain_platform_id) {
            return 1;
        }
    }
    return 0;
}

u16 GizForces_AngleToForce(NUVEC *position, GIZFORCE *force) {
    f32 dz = force->position.z - position->z;
    return NuAtan2D(force->position.x - position->x, dz);
}

i32 GizForce_AnimComplete(char *o) {
    if (o && *(char **)(o + 0x28)) {
        char *p = *(char **)(o + 0x28);
        if (*(u8 *)(o + 0xa0) & 0x40) {
            if (*(i32 *)(p + 0x18) != 0) {
                return 0;
            }
        } else if (*(i32 *)(p + 0x18) != 2) {
            return 0;
        }
    }
    return 1;
}

struct Sub004875b0 {
    char pad0[0x18];
    i32 state;
};

struct Giz00485520 {
    char pad0[0x28];
    Sub004875b0 *sub;
    char pad1[0x4c - 0x2c];
    f32 f4c;
    char pad2[0x74 - 0x50];
    u32 f74;
    char pad3[0xa0 - 0x78];
    u32 fa0;
};

i32 GizForce_Complete(Giz00485520 *g) {
    if (g->f74 & 2) {
        return 0;
    }
    if (g->f4c > 0.0f && !(g->fa0 & 0x2000)) {
        return 0;
    }
    if ((g->f74 & 0x40) && !(g->fa0 & 0x800)) {
        return 0;
    }
    if (g->sub == NULL) {
        return 1;
    }
    if (g->fa0 & 0x40) {
        if (g->sub->state != 0) {
            return 0;
        }
    } else if (g->sub->state != 2) {
        return 0;
    }
    return 1;
}

i32 GizForce_GameObjUsingForce(GAMEOBJECT *object, GIZFORCE *force) {
    return force != NULL && object != NULL && object->player.character_context == CHARACTER_CONTEXT_FORCE &&
           object->gizforce_target == force;
}

struct PART_s;
struct GameObject_s;
struct GIZMOBLOWUP_s;

struct BLOWUPREF_s {
    u32 flags;      // 0x00
    u32 plug_flags; // 0x04
};
struct CHARACTERDATA;
struct PLAYERITEMTYPE_s;

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    numtx_s previous_transform; // 0x40
    nuvec_s velocity;           // 0x80
    nuvec_s collision_min;      // 0x8c
    nuvec_s collision_max;      // 0x98
    nuvec_s impact_position;    // 0xa4
    nuvec_s impact_normal;      // 0xb0
    nuvec_s guided_target;      // 0xbc
    nuvec_s previous_position;  // 0xc8
    GameObject_s *owner;        // 0xd4
    GameObject_s *recipient;    // 0xd8
    f32 radius;                 // 0xdc
    f32 glow_radius;            // 0xe0
    f32 collision_radius;       // 0xe4
    f32 gravity;                // 0xe8
    f32 bounce;                 // 0xec
    f32 cutoff_height;          // 0xf0
    f32 time_of_impact;         // 0xf4
    f32 time_step;              // 0xf8
    f32 scale_time;             // 0xfc
    f32 time_remaining;         // 0x100
    f32 initial_time;           // 0x104
    f32 f108;                   // 0x108

    union {
        u32 flags10c; // 0x10c, KillPart: 0x20000 = owns debris

        struct {
            u32 : 10;
            u32 ignore_terrain : 1; // bit 10
            u32 : 8;
            u32 record_platform_impact : 1; // bit 19
            u32 : 12;
        };
    }; // 0x10c

    union {
        struct {
            i32 pickup_data;  // 0x110
            i32 pickup_flags; // 0x114
            i32 i118;         // 0x118
        };

        i32 rotation_parameters[6]; // values, then ranges
    }; // 0x110

    union {
        struct {
            i32 rotation[3]; // 0x128
            i32 spin_rate;   // 0x134
        };

        i32 spin_rates[5]; // [3] and [4] about rotation_axes
    }; // 0x128

    u16 rotation_x;      // 0x13c
    u16 rotation_y;      // 0x13e
    u16 rotation_z;      // 0x140
    i16 type;            // 0x142
    u16 u144;            // 0x144
    u8 rotation_axes[2]; // 0x146

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 1;
            u32 stopped : 1;        // bit 1
            u32 impact_pending : 1; // bit 2
            u32 : 1;
            u32 impact_on_platform : 1; // bit 4
            u32 : 27;
        };
    }; // 0x148
    struct nuhspecial_s *source_special;                    // 0x14c
    nuhspecial_s special;                                   // 0x150
    nuvec_s lighting[7];                                    // 0x15c
    void (*callback1b0)(struct PART_s *part);               // 0x1b0
    void *move_callback;                                    // 0x1b4
    void (*deflect_callback)(struct PART_s *part);          // 0x1b8
    void *impact_callback;                                  // 0x1bc
    void (*collision_callback)(struct PART_s *part);        // 0x1c0
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
    void (*callback1c8)(struct PART_s *part);               // 0x1c8
    void (*update_callback)(struct PART_s *part);           // 0x1cc
    void (*stop_callback)(struct PART_s *part);             // 0x1d0
    void (*destroy_callback)(struct PART_s *part);          // 0x1d4
    i32 (*draw_callback)(struct PART_s *part);              // 0x1d8
    i32 inline_debris_handle;                               // 0x1dc
    i32 *debris_key;                                        // 0x1e0
    i32 *lighting_template;                                 // 0x1e4
    i32 trail_effects[2];                                   // 0x1e8
    f32 trail_rates[2];                                     // 0x1f0
    i32 impact_effect;                                      // 0x1f8
    i32 kill_effect;                                        // 0x1fc
    i32 impact_part;                                        // 0x200
    i32 i204;                                               // 0x204
    i32 i208;                                               // 0x208
    f32 kill_effect_scale;                                  // 0x20c
    u32 platform_id;                                        // 0x210
    u16 damage;                                             // 0x214
    i8 force_player_mask;                                   // 0x216
    i8 hostility;                                           // 0x217
    u8 first_frame;                                         // 0x218
    u8 surface219;                                          // 0x219
    u8 b21a;                                                // 0x21a
    i8 effect_slot;                                         // 0x21b
    f32 item_lifetime;                                      // 0x21c
    struct GIZMOBLOWUP_s *carried_blowup;                   // 0x220
    f32 f224;                                               // 0x224

    union {
        i32 force_flags;                     // 0x228
        struct GIZMOBLOWUP_s *thrown_blowup; // 0x228, what a super carry throws (FUN_lb1x00643e90)
    }; // 0x228

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    }; // 0x22c

    BLOWUPREF_s blowup; // 0x230
    void *target;       // 0x238
    u8 target_kind;     // 0x23c
    u8 b23d;            // 0x23d
    u8 pad23e[0x240 - 0x23e];
    CHARACTERDATA *hat;          // 0x240
    PLAYERITEMTYPE_s *item_type; // 0x244
    f32 item_timer;              // 0x248
    u8 pad24c[0x250 - 0x24c];
};
struct AIPACKET_s;
struct CHARACTERMODEL_s;
struct AIGROUP_s;
struct AIPATH_s;
struct AIPATHCNX_s;
struct AIPATHNODE_s;
struct PLUG_s;
struct ATTRACTO_s;
struct GIZDIG_s;
struct PLAYERITEM_s;
struct SPINNER_s;
struct GRAPPLE_s;
struct TECHNO_s;
struct TUBE_s;
struct ZIPUP_s;
struct COINPACKET_s;
struct GAMEPAD_s;
struct SUIT_s;
struct BATARANG_s;
struct TORPEDOPACKET_s;

struct GameObjectLight_s {
    NuDynamicLight *light; // 0x00
    u8 pad4[0x2c - 0x4];
};
struct AILOCATOR_s;

struct NUJOINTANIM_s {
    f32 rx; // 0x00
    f32 ry; // 0x04
    f32 rz; // 0x08
    u8 padc[0x24 - 0xc];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u16 pad32;      // 0x32
};
struct AIPATHCNXHELPER_s;
struct GIZFORCE_s;

struct GameObject_s {
    GameObject_s *objptr;  // 0x00
    struct AIPACKET_s *p4; // 0x04

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    }; // 0x08

    i16 blend_target_animation; // 0x3c
    i16 animation_index;        // 0x3e
    i16 previous_animation;     // 0x40
    i16 requested_anim;         // 0x42
    u8 blend_source_reversed;   // 0x44
    u8 blend_target_reversed;   // 0x45
    u8 current_reversed;        // 0x46
    u8 pad47[0x48 - 0x47];
    u8 b48; // 0x48
    u8 pad49[0x4a - 0x49];
    i16 overlay_animation;      // 0x4a
    f32 f4c;                    // 0x4c
    CHARACTERMODEL_s *p50;      // 0x50
    CHARACTERDATA *p54;         // 0x54
    u16 facing_angle;           // 0x58
    u16 movement_facing_angle;  // 0x5a
    nuvec_s position;           // 0x5c
    nuvec_s velocity;           // 0x68
    nuvec_s previous_velocity;  // 0x74
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s v98;                // 0x98
    f32 scaled_radius;          // 0xa4
    f32 scale;                  // 0xa8
    f32 collision_radius;       // 0xac
    f32 collision_height;       // 0xb0
    f32 scaled_height;          // 0xb4
    numtx_s world;              // 0xb8
    numtx_s shadow_matrix;      // 0xf8
    numtx_s reflected_matrix;   // 0x138
    nuvec_s collision_min;      // 0x178
    nuvec_s collision_max;      // 0x184
    nuvec_s upper_position;     // 0x190
    nuvec_s lower_position;     // 0x19c
    nuvec_s collision_origin;   // 0x1a8
    nuvec_s last_safe_position; // 0x1b4
    nuvec_s v1c0;               // 0x1c0
    nuvec_s respawn_position;   // 0x1cc
    f32 respawn_timer;          // 0x1d8
    f32 radius;                 // 0x1dc
    f32 height;                 // 0x1e0
    u8 pad1e4[0x1e8 - 0x1e4];
    u64 collide_mask; // 0x1e8
    u64 collide_with; // 0x1f0

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    }; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    }; // 0x1fc

    nuvec_s v200; // 0x200
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;         // 0x218
    f32 f21c;                          // 0x21c
    f32 water_height;                  // 0x220
    f32 f224;                          // 0x224
    f32 velocity_magnitude;            // 0x228
    f32 horizontal_velocity_magnitude; // 0x22c
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;       // 0x240
    u16 pitch_angle;                   // 0x244
    u16 movement_angle;                // 0x246
    u16 roll_angle;                    // 0x248
    i16 supporting_platform_id;        // 0x24a
    char b24c;                         // 0x24c
    i8 ground_flags;                   // 0x24d
    u8 previous_ground_flags;          // 0x24e
    i8 ground_layer;                   // 0x24f
    i8 b250;                           // 0x250
    i8 surface;                        // 0x251
    u8 is_underwater;                  // 0x252
    u8 intersects_water;               // 0x253
    u8 b254;                           // 0x254
    u8 effect_flags;                   // 0x255
    u8 pad256[0x257 - 0x256];
    char b257;    // 0x257
    u8 b258;      // 0x258
    u8 object_id; // 0x259
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;          // 0x25e
    u16 resolved_collision_priority; // 0x260
    u8 pad262[0x264 - 0x262];
    u32 u264;                     // 0x264
    u64 collision_exclusion_bits; // 0x268

    union {
        u64 awareness; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness_lo; // 0x270
            i32 awareness_hi; // 0x274
        };
    }; // 0x270

    u64 area_mask;           // 0x278
    f32 idle_total_time;     // 0x280
    f32 idle_time;           // 0x284
    f32 idle_end_time;       // 0x288
    i16 idle_animation;      // 0x28c
    i16 last_idle_animation; // 0x28e

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                      // 0x2e4
            u32 u2f4;                                // 0x2f4
            u8 action_data_1;                        // 0x2f8
            u8 action_data_2;                        // 0x2f9
            u16 action_data_6;                       // 0x2fa
            void *action_data_3;                     // 0x2fc
            f32 action_data_4;                       // 0x300
            f32 action_data_5;                       // 0x304
            nuvec_s script_action_position;          // 0x308
            AIPATHINFO script_destination_path_info; // 0x314
            f32 action_timer;                        // 0x330
            i32 ai_area;                             // 0x334
            void *ai_locator;                        // 0x338
            void *locator_set;                       // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;             // 0x358
            void *alternate_processor;              // 0x35c
            GameObject_s *ai_owner;                 // 0x360 (process290 + 0xd0), AddGameObject
            GameObject_s *nearest_opponent;         // 0x364
            f32 nearest_opponent_metric;            // 0x368
            GameObject_s *pending_nearest_opponent; // 0x36c
            f32 pending_nearest_metric;             // 0x370
            GameObject_s *ai_opponent;              // 0x374
            f32 ai_opponent_metric;                 // 0x378
            GameObject_s *pending_opponent;         // 0x37c
            f32 pending_opponent_metric;            // 0x380
            GameObject_s *dont_avoid_character;     // 0x384
            nuvec_s creature_origin;                // 0x388
            nuvec_s movement_destination;           // 0x394
            f32 movement_stopping_distance;         // 0x3a0
            nuvec_s movement_position;              // 0x3a4
            f32 mover_height;                       // 0x3b0
            i16 s3b4;                               // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                               // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                               // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            u64 route_mask; // 0x3c0
        };
    }; // 0x290

    u8 b3c8;             // 0x3c8
    u8 path_update_flag; // 0x3c9
    u8 pad3ca[0x3cc - 0x3ca];
    u8 b3cc;               // 0x3cc
    u8 b3cd;               // 0x3cd
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf
    u8 control_rotational; // 0x3d0
    u8 pad3d1[0x3d4 - 0x3d1];
    struct AIGROUP_s *group; // 0x3d4
    u8 group_member_index;   // 0x3d8
    u8 group_column;         // 0x3d9
    u8 group_row;            // 0x3da
    u8 pad3db[0x3dc - 0x3db];
    nuvec_s v3dc; // 0x3dc

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    }; // 0x3e8

    nuvec_s last_path_position;         // 0x404
    void *current_path_node;            // 0x410
    f32 movement_instruction_parameter; // 0x414
    struct AIPATHNODE_s *path_target;   // 0x418
    void *movement_target;              // 0x41c
    f32 antinode_timer;                 // 0x420
    void *p424;                         // 0x424
    void *p428;                         // 0x428
    nuvec_s right_diversion;            // 0x42c
    nuvec_s left_diversion;             // 0x438
    void *respawn_locator;              // 0x444
    nuvec_s fallback_destination;       // 0x448
    f32 fallback_stopping_distance;     // 0x454
    f32 movement_parameter;             // 0x458
    u8 pad45c[0x460 - 0x45c];
    AIPATHINFO fallback_path_info; // 0x460
    nuvec_s *look_target;          // 0x47c

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    }; // 0x480

    u32 navigation_flags; // 0x484
    f32 move_range;       // 0x488
    u32 capabilities;     // 0x48c
    u32 u490;             // 0x490
    i32 respawn_count;    // 0x494
    f32 spawn_delay;      // 0x498
    u8 pad49c[0x4a0 - 0x49c];
    f32 time_off_path; // 0x4a0
    f32 turn_x;        // 0x4a4
    f32 turn_z;        // 0x4a8
    i32 route_count;   // 0x4ac
    u8 pad4b0[0x530 - 0x4b0];
    u8 lighting_packet; // 0x530
    u8 pad531[0x5e0 - 0x531];
    nuvec_s light_intensity[3]; // 0x5e0
    nuvec_s light_direction[3]; // 0x604
    nuvec_s light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s old_light_ambient;       // 0x81c
    nuvec_s old_light_intensity[3];  // 0x828
    nuvec_s old_light_direction[3];  // 0x84c
    sockposition_s sock_position;    // 0x870
    nuvec_s contact_position;        // 0x8a8
    nuvec_s contact_normal;          // 0x8b4
    i8 contact_material[4];          // 0x8c0
    i32 contact_platform;            // 0x8c4
    CHARACTER_SHADOW_PACKET shadows; // 0x8c8
    PLAYERSUSPENSION suspension[4];  // 0x92c

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_s external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_s launch_origin;
            nuvec_s v964; // 0x964
        };

        nuvec_s carry_basis[3]; // 0x94c, the held character's axes
    }; // 0x94c

    union {
        nuvec_s attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    }; // 0x970

    f32 f97c;                     // 0x97c
    f32 context_timer;            // 0x980
    f32 f984;                     // 0x984
    f32 context_duration;         // 0x988
    f32 airborne_action_timer;    // 0x98c
    f32 jump_start_height;        // 0x990
    GameObject_s *force_target;   // 0x994
    GIZMOBLOWUP_s *blowup_target; // 0x998
    void *p99c;                   // 0x99c
    struct PLUG_s *plug_target;   // 0x9a0
    void *p9a4;                   // 0x9a4

    union {
        void *context_object;           // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;    // 0x9bc
        struct DETONATOR_s *detonator;  // 0x9bc
        struct GIZMOBLOWUP_s *blowup;   // 0x9bc
        struct GIZPANEL_s *gizpanel;    // 0x9bc
        struct GIZDIG_s *context_dig;   // 0x9bc
        struct gizobstacle_s *obstacle; // 0x9bc
        PLAYERITEM_s *item;             // 0x9bc
        struct PART_s *part;            // 0x9bc
        struct SPINNER_s *spinner;      // 0x9bc
        struct GRAPPLE_s *grapple;      // 0x9bc
        struct LEDGE_s *ledge;          // 0x9bc
        struct LEVER_s *lever;          // 0x9bc
        struct SIGNAL_s *signal;        // 0x9bc
        struct TECHNO_s *techno;        // 0x9bc
        struct TIGHTROPE_s *tightrope;  // 0x9bc
        struct TUBE_s *tube;            // 0x9bc
        struct ZIPUP_s *zipup;          // 0x9bc
        nuvec_s *big_jump_destination;  // 0x9bc, StartBigJump
    }; // 0x9a8

    i32 i9ac;                 // 0x9ac
    void *p9b0;               // 0x9b0
    u16 saved_pitch;          // 0x9b4
    u16 start_angle;          // 0x9b6
    u16 saved_roll;           // 0x9b8
    i16 context_animation;    // 0x9ba
    i16 s9bc;                 // 0x9bc
    u8 b9be;                  // 0x9be
    u8 turn_direction;        // 0x9bf
    u8 input_latched;         // 0x9c0
    u8 landing_followup;      // 0x9c1
    u8 b9c2;                  // 0x9c2
    u8 context_phase;         // 0x9c3
    u8 big_jump_animation;    // 0x9c4
    char character_context;   // 0x9c5
    u8 b9c6;                  // 0x9c6
    char special_move;        // 0x9c7
    u8 action_movement_state; // 0x9c8
    u8 jump_sequence;         // 0x9c9
    u8 b9ca;                  // 0x9ca
    i8 hit_variant;           // 0x9cb

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
            u32 : 4;
            u32 b9e4_30 : 1; // 0x9e4 bit 30
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    }; // 0x9cc

    f32 f9d0;  // 0x9d0
    char b9d4; // 0x9d4

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    }; // 0x9d5

    u8 pad9d6[0x9d7 - 0x9d6];
    u8 b9d7;                              // 0x9d7
    GameObject_s *pending_tag_target;     // 0x9d8
    sockrot_s sock_angles;                // 0x9dc
    char mini_anim_packet[0xb10 - 0x9f8]; // 0x9e0
    nulisthdr_s free_items;               // 0xaf8
    nulisthdr_s items;                    // 0xb00
    PLAYERITEM_s *current_item;           // 0xb08
    void *item_aim_target;                // 0xb0c
    u8 item_aim_type;                     // 0xb10
    u8 padb11[0xb14 - 0xb11];
    nuvec_s hand_position;  // 0xb14
    u64 carried_item_flags; // 0xb20
    u64 held_item_flags;    // 0xb28

    union {
        u64 ub48; // 0xb48, Condition_GotGun

        struct {
            u32 ub48_lo; // 0xb48
            u32 ub48_hi; // 0xb4c
        };
    }; // 0xb30

    u16 plug_flags;                   // 0xb38
    u16 sb52;                         // 0xb3a
    i16 sb54;                         // 0xb3c
    u8 bb56;                          // 0xb3e
    u8 bb57;                          // 0xb3f
    nuvec_s glow_position;            // 0xb40
    void *glow_object;                // 0xb4c
    void *glow_pending;               // 0xb50
    f32 glow_alpha;                   // 0xb54
    f32 glow_target;                  // 0xb58
    f32 glow_recovery;                // 0xb5c
    f32 glow_radius;                  // 0xb60
    f32 glow_hold;                    // 0xb64
    i16 glow_model;                   // 0xb68
    u8 glow_kind;                     // 0xb6a
    u8 glow_pending_kind;             // 0xb6b
    f32 fb84;                         // 0xb6c
    struct COINPACKET_s *coin_packet; // 0xb70
    void *los_info;                   // 0xb74
    u8 padb78[0xb7c - 0xb78];
    void *pb94;                        // 0xb7c
    numtx_s locator_matrices[20];      // 0xb80
    numtx_s vehicle_orientation;       // 0x1080
    f32 f10c0;                         // 0x10c0
    f32 f10c4;                         // 0x10c4
    f32 f10c8;                         // 0x10c8
    nuvec_s weapon_shake;              // 0x10cc
    nuvec_s camera_screen_position;    // 0x10d8
    nuvec_s last_safe_camera_position; // 0x10e4
    nuvec_s attack_target_position;    // 0x10f0
    nuvec_s attack_target_velocity;    // 0x10fc
    nuvec_s suspension_normal;         // 0x1108
    GAMEPAD_s *p1114;                  // 0x1114
    sockposition_s *previous_sock;     // 0x1118
    u8 pad111c[0x1120 - 0x111c];
    struct PART_s *incoming_part;    // 0x1120
    struct PART_s *blocked_part;     // 0x1124
    struct PART_s *force_throw_part; // 0x1128
    struct SUIT_s *p112c;            // 0x112c
    struct BATARANG_s *batarang;     // 0x1130
    struct TORPEDOPACKET_s *torpedo; // 0x1134
    GameObject_s *target1138;        // 0x1138
    u8 pad113c[0x1140 - 0x113c];
    GameObject_s *p1140;           // 0x1140
    GameObject_s *last_takeover;   // 0x1144
    GameObject_s *coupled_trailer; // 0x1148
    i32 i114c;                     // 0x114c
    i32 link_locator;              // 0x1150
    i32 own_link_locator;          // 0x1154
    u8 pad1158[0x1168 - 0x1158];
    GameObject_s *block_attacker;            // 0x1168
    GameObject_s *incoming_melee;            // 0x116c
    GameObject_s *incoming_special;          // 0x1170
    struct bolt_s *incoming_bolt;            // 0x1174
    struct bolt_s *blocked_bolt;             // 0x1178
    i32 i117c;                               // 0x117c
    GameObject_s *force_throw_target;        // 0x1180
    GameObject_s *airborne_collision_target; // 0x1184
    GameObject_s *force_action_target;       // 0x1188
    f32 ground_contact_grace_timer;          // 0x118c
    f32 jump_reentry_timer;                  // 0x1190
    f32 airborne_input_timer;                // 0x1194
    f32 f1198;                               // 0x1198
    f32 f119c;                               // 0x119c
    f32 communicate_blend;                   // 0x11a0
    f32 weapon_scale;                        // 0x11a4
    f32 weapon_scale_rate;                   // 0x11a8
    f32 sabre_collision_radius;              // 0x11ac
    f32 delayed_turn_timer;                  // 0x11b0
    f32 combo_input_timer;                   // 0x11b4
    u8 pad11b8[0x11bc - 0x11b8];
    f32 f11bc; // 0x11bc
    u8 pad11c0[0x11c4 - 0x11c0];
    f32 f11c4;              // 0x11c4
    f32 f11c8;              // 0x11c8
    f32 jump_variant_timer; // 0x11cc
    f32 jump_chain_timer;   // 0x11d0
    u8 pad11d4[0x11dc - 0x11d4];
    f32 directional_seek_multiplier; // 0x11dc
    u8 pad11e0[0x11e4 - 0x11e0];
    f32 terrain_origin_floor_offset; // 0x11e4
    f32 f11e8;                       // 0x11e8
    f32 fall_recovery_timer;         // 0x11ec
    f32 nearby_floor_distance;       // 0x11f0
    f32 f11f4;                       // 0x11f4
    f32 f11f8;                       // 0x11f8
    f32 fall_animation_timer;        // 0x11fc
    f32 panel_delay;                 // 0x1200
    f32 fall_hover_height;           // 0x1204
    f32 f1208;                       // 0x1208
    f32 f120c;                       // 0x120c
    u8 pad1210[0x1214 - 0x1210];
    f32 f1214;               // 0x1214
    f32 f1218;               // 0x1218
    f32 thrust_effect_scale; // 0x121c
    f32 takeover_timer;      // 0x1220
    f32 f1224;               // 0x1224
    f32 f1228;               // 0x1228
    f32 boundary_turn_timer; // 0x122c
    f32 f1230;               // 0x1230
    f32 f1234;               // 0x1234
    f32 f1238;               // 0x1238
    f32 powerup_time;        // 0x123c
    f32 f1240;               // 0x1240
    f32 f1244;               // 0x1244
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250;                   // 0x1250
    f32 f1254;                   // 0x1254
    nuvec_s reset_velocity;      // 0x1258
    i32 dynamic_light_id;        // 0x1264
    GameObjectLight_s lights[2]; // 0x1268
    u16 force_heading;           // 0x12c0
    u16 current_input_angle;     // 0x12c2
    u16 previous_boundary_angle; // 0x12c4
    i16 s12c6;                   // 0x12c6
    i16 alternate_animation;     // 0x12c8
    i16 s12ca;                   // 0x12ca
    i16 s12cc;                   // 0x12cc
    u16 movement_lean_angle;     // 0x12ce
    i16 secondary_lean_angle;    // 0x12d0
    u16 tertiary_lean_angle;     // 0x12d2
    u16 looping_sfx;             // 0x12d4

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 1;
            u32 force_choke : 1;     // 0x130c bit 7
            u32 force_lightning : 1; // 0x130c bit 8
            u32 force_take_over : 1; // 0x130c bit 9
            u32 force_highlight : 1; // 0x130c bit 10
            u32 : 8;
            u32 weapon_animation : 1; // 0x130c bit 19
            u32 force_glowing : 1;    // 0x130c bit 20
        };
    }; // 0x12d6

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    }; // 0x12da

    u8 thrust_noise[4];                      // 0x12de
    u8 blocked_attack_stage;                 // 0x12e2
    u8 block_latch;                          // 0x12e3
    u8 b12e4;                                // 0x12e4
    u8 shot_flags;                           // 0x12e5
    u8 jump_variant_state;                   // 0x12e6
    u8 weapon_scale_state;                   // 0x12e7
    u8 sabre_flags;                          // 0x12e8
    u8 sabre_damage;                         // 0x12e9
    u8 shield_hitpoints;                     // 0x12ea
    u8 shield_state;                         // 0x12eb
    u8 gun_side;                             // 0x12ec
    u8 action_suppressed;                    // 0x12ed
    u8 in_narrow_socket;                     // 0x12ee
    u8 batarang_mode;                        // 0x12ef
    u8 attack_locator;                       // 0x12f0
    u8 b12f1;                                // 0x12f1
    u8 b12f2;                                // 0x12f2
    u8 slam_effect;                          // 0x12f3
    i8 combo_style;                          // 0x12f4
    u8 raw_surface_id;                       // 0x12f5
    i8 blade_states[4];                      // 0x12f6
    f32 seek_scale133c;                      // 0x12fa
    f32 f12fe;                               // 0x12fe
    nuvec_s aim_target;                      // 0x1302
    nuvec_s previous_script_target_position; // 0x130e

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    }; // 0x131a

    nuvec_s movement_spline_offset;             // 0x133a
    f32 movement_spline_lateral_speed;          // 0x1346
    nuvec_s render_offset;                      // 0x134a
    GameObject_s *fire_target13b8;              // 0x1356
    GameObject_s *takeover_target;              // 0x135a
    void (*tag_callback)(GameObject_s *object); // 0x135e
    nuvec_s *context_target_position;           // 0x1362

    union {
        u64 seen_opponents; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 seen_opponents_lo; // 0x13c8
            u32 seen_opponents_hi; // 0x13cc
        };
    }; // 0x1366

    union {
        u64 excluded_opponents; // 0x13d0, bit per object (RemoveGameObject)

        struct {
            u32 excluded_opponents_lo; // 0x13d0
            u32 excluded_opponents_hi; // 0x13d4
        };
    }; // 0x136e

    GameObject_s *alert_target; // 0x1376
    f32 alert_target_timer;     // 0x137a
    f32 current_speed_mul;      // 0x137e
    f32 f1382;                  // 0x1382
    f32 f1386;                  // 0x1386
    f32 run_speed_override;     // 0x138a
    f32 walk_speed_override;    // 0x138e
    f32 f1392;                  // 0x1392
    f32 f1396;                  // 0x1396
    u32 ignore_trigger_sets;    // 0x139a

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    }; // 0x139e

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 6;
            u32 out_of_view : 1;         // 0x1410 bit 23, the camera can't see it
            u32 out_of_view_settled : 1; // 0x1410 bit 24
            u32 b1410_25 : 1;            // 0x1410 bit 25
            u32 invulnerable : 1;        // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    }; // 0x13a2

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    }; // 0x13a6

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    }; // 0x13aa

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    }; // 0x13ae

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    }; // 0x13b2

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    }; // 0x13b6

    u32 u13ba;                                 // 0x13ba
    u32 invulnerable_except;                   // 0x13be
    u32 flags13c2;                             // 0x13c2
    f32 big_jump_height;                       // 0x13c6
    f32 offscreen_time;                        // 0x13ca
    struct AILOCATOR_s *doomed_escape_locator; // 0x13ce
    nuvec_s target_velocity;                   // 0x13d2
    nuvec_s surface_normal;                    // 0x13de
    nuvec_s water_normal;                      // 0x13ea
    nuvec_s facing_direction;                  // 0x13f6
    NUJOINTANIM_s joint_overrides[3];          // 0x1402
    nuvec_s *p149e;                            // 0x149e
    nuvec_s v14a2;                             // 0x14a2
    f32 f14ae;                                 // 0x14ae
    f32 f14b2;                                 // 0x14b2
    f32 bottom14b6;                            // 0x14b6
    f32 top14ba;                               // 0x14ba
    f32 f14be;                                 // 0x14be
    f32 f14c2;                                 // 0x14c2
    f32 f14c6;                                 // 0x14c6
    f32 collision_y_scale;                     // 0x14ca
    f32 f14ce;                                 // 0x14ce
    f32 death_delay;                           // 0x14d2
    f32 f14d6;                                 // 0x14d6
    f32 f14da;                                 // 0x14da
    f32 flicker_time;                          // 0x14de
    f32 camera_distance;                       // 0x14e2
    f32 shadow_opacity;                        // 0x14e6
    f32 shadow_radius;                         // 0x14ea
    f32 hover_height_override;                 // 0x14ee
    f32 scale_override;                        // 0x14f2
    f32 terrain_impact_speed;                  // 0x14f6
    f32 anim_speed_mul;                        // 0x14fa
    f32 f14fe;                                 // 0x14fe
    f32 fall_acceleration_timer;               // 0x1502
    CHARACTERDATA *hat;                        // 0x1506
    void *p150a;                               // 0x150a
    CABLE_s *cable150e;                        // 0x150e

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    }; // 0x1512

    u32 u1516;             // 0x1516
    i32 shadow_joint_mask; // 0x151a
    u32 u151e;             // 0x151e

    union {
        i16 terrain_contact_mask; // 0x159c
        u8 terrain_contact[2];    // 0x159c, NewTerrainScaleYMask's hit flags
    }; // 0x1522

    u16 shadow_pitch;            // 0x1524
    u16 shadow_roll;             // 0x1526
    u16 surface_pitch;           // 0x1528
    u16 surface_roll;            // 0x152a
    u16 tilt_target_pitch;       // 0x152c
    u16 tilt_target_roll;        // 0x152e
    u16 previous_movement_angle; // 0x1530
    u16 s1532;                   // 0x1532
    u8 b1534;                    // 0x1534
    u8 b1535;                    // 0x1535
    i16 character_id;            // 0x1536
    i16 route_character_id;      // 0x1538
    i16 route_item_index;        // 0x153a
    i16 room;                    // 0x153c
    i16 s153e;                   // 0x153e
    i16 excluded_platform_id;    // 0x1540
    i16 platform_id;             // 0x1542

    union {
        u8 ai_frame_event; // 0x15be

        struct {
            u8 b15be_0 : 1; // 0x15be bit 0
            u8 b15be_1 : 1; // 0x15be bit 1
        };
    }; // 0x1544

    u8 dont_draw_frames;                         // 0x1545
    u8 contact_count;                            // 0x1546
    u8 b1547;                                    // 0x1547
    u8 b1548;                                    // 0x1548
    u8 reflection_enabled;                       // 0x1549
    u8 reflection_active;                        // 0x154a
    u8 b154b;                                    // 0x154b
    u8 hitpoints;                                // 0x154c
    i8 current_hp;                               // 0x154d
    u8 b154e;                                    // 0x154e
    u8 attack_override;                          // 0x154f
    u8 b1550;                                    // 0x1550
    u8 b1551;                                    // 0x1551
    u8 b1552;                                    // 0x1552
    u8 route_search_index;                       // 0x1553
    i16 safe_platform_id;                        // 0x1554
    struct AIPATHCNXHELPER_s *path_helper;       // 0x1556
    f32 f155a;                                   // 0x155a
    struct AIPATHNODE_s *previous_path_target;   // 0x155e
    nuvec_s v1562;                               // 0x1562
    GameObject_s *opponent;                      // 0x156e
    GameObject_s *last_attacker;                 // 0x1572
    u32 u1576;                                   // 0x1576
    void (*move_callback)(GameObject_s *object); // 0x157a
    u32 u157e;                                   // 0x157e
    f32 ai_elapsed_time;                         // 0x1582
    nuvec_s saved_position;                      // 0x1586
    f32 f1592;                                   // 0x1592
    struct GIZFORCE_s *gizforce_target;          // 0x1596
    struct GIZDIG_s *dig;                        // 0x159a
    void *gizforce_target_object;                // 0x159e
    struct AITRIGGERSET_s *active_trigger_set;   // 0x15a2
    i16 idle_anim;                               // 0x15a6
    i16 s15a8;                                   // 0x15a8
    i16 walk_anim;                               // 0x15aa
    i16 run_anim;                                // 0x15ac
    i16 weapon_anim;                             // 0x15ae
    i16 s15b0;                                   // 0x15b0
    i16 shoot_anim;                              // 0x15b2
    i16 s15b4;                                   // 0x15b4
    i16 s15b6;                                   // 0x15b6
    i16 s15b8;                                   // 0x15b8
    i16 jump_animation;                          // 0x15ba
    i16 land_animation;                          // 0x15bc
    u16 s15be;                                   // 0x15be
};
struct GfGroup;

struct GIZFORCE_s {
    char name[0x10];            // 0x00
    nuvec_s v10;                // 0x10
    nuvec_s position;           // 0x1c
    gameanimset_s *anim_set;    // 0x28
    u32 special2c[3];           // 0x2c
    GameObject_s *using_object; // 0x38
    i32 reset_word;             // 0x3c
    struct GfGroup *group;      // 0x40
    f32 f44;                    // 0x44
    f32 f48;                    // 0x48
    f32 f4c;                    // 0x4c
    f32 f50;                    // 0x50
    f32 f54;                    // 0x54
    f32 animation_speed;        // 0x58
    f32 start_frame;            // 0x5c
    f32 end_frame;              // 0x60
    f32 f64;                    // 0x64
    f32 f68;                    // 0x68
    f32 f6c;                    // 0x6c
    f32 f70;                    // 0x70
    u32 flags74;                // 0x74
    u8 pad78[0x7c - 0x78];
    u8 b7c;           // 0x7c
    u8 b7d;           // 0x7d
    u8 b7e;           // 0x7e
    u8 pad7f;         // 0x7f
    i16 room_id;      // 0x80
    i16 sfx_process;  // 0x82
    i16 sfx_complete; // 0x84
    i16 sfx_return;   // 0x86
    i16 s88;          // 0x88
    u16 score;        // 0x8a
    u16 s8c;          // 0x8c
    u16 s8e;          // 0x8e
    nuvec_s v90;      // 0x90
    f32 f9c;          // 0x9c

    union {
        u32 flags; // 0xa0

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 flags_lo : 2;
            u32 bit4 : 1;
            u32 in_stack : 1;
            u32 bit6 : 1;
            u32 on_screen : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 bit14 : 1;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 flags_17 : 4;
            u32 being_used : 1; // bit 21
        };
    }; // 0xa0
};

void Jump_CalcLaunchVel(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel, f32 spd, f32 grav);
struct AddPartLightData;

struct AddPartParams {
    NUMTX *matrix;                   // 0x00
    NUVEC *position;                 // 0x04
    NUVEC *velocity;                 // 0x08
    struct GameObject_s *owner;      // 0x0c
    struct GameObject_s *recipient;  // 0x10
    f32 start_radius;                // 0x14
    f32 end_radius;                  // 0x18
    f32 gravity;                     // 0x1c
    f32 bounce;                      // 0x20
    nuhspecial_s *special;           // 0x24
    i32 part_id;                     // 0x28
    u32 flags;                       // 0x2c
    PART_ACTION callback_30;         // 0x30
    PART_MOVE move_fn;               // 0x34
    PART_ACTION deflect_fn;          // 0x38
    PART_ACTION impact_fn;           // 0x3c
    PART_ACTION collision_fn;        // 0x40
    PART_KILL kill_fn;               // 0x44
    PART_ACTION unknown_fn_48;       // 0x48
    PART_ACTION update_fn;           // 0x4c
    PART_ACTION stop_fn;             // 0x50
    PART_ACTION destroy_fn;          // 0x54
    PART_DRAW draw_fn;               // 0x58
    i32 effect_id_5c;                // 0x5c
    i32 *debris_handle;              // 0x60
    i32 trail_effect_a;              // 0x64
    i32 trail_effect_b;              // 0x68
    f32 trail_rate_a;                // 0x6c
    f32 trail_rate_b;                // 0x70
    i32 impact_effect;               // 0x74
    i32 impact_part;                 // 0x78
    i32 kill_effect;                 // 0x7c
    f32 effect_scale;                // 0x80
    i32 word_84;                     // 0x84
    i32 word_88;                     // 0x88
    f32 float_8c;                    // 0x8c
    i32 *lighting_handle;            // 0x90
    i32 lighting_id;                 // 0x94
    f32 lifetime;                    // 0x98
    f32 time_step;                   // 0x9c
    u32 hostility_group;             // 0xa0
    AddPartLightData *lighting_data; // 0xa4
    f32 lighting_scale_x;            // 0xa8
    f32 lighting_scale_y;            // 0xac
    f32 lighting_scale_z;            // 0xb0
    f32 fade_time;                   // 0xb4
    u32 rotation_parameters[6];      // 0xb8
    f32 model_scale;                 // 0xd0
    u8 flicker_flags;                // 0xd4
};

extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
void PartCollide_3D(PART_s *part);
void PartKill_ForceThrow(PART_s *part, i32 reason);
PART_s *AddPart(AddPartParams *params);
struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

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

void PlaySfx(char *name, nuvec_s *position);

// from lb1 batman/gizactions_unk.cpp
extern "C" struct PART *GizForce_Throw(struct gameobject_s *object_, struct gizforce_s *force_, f32 speed, f32 gravity, i32 unused) {
    struct GameObject_s *object = (struct GameObject_s *)object_;
    struct GIZFORCE_s *force = (struct GIZFORCE_s *)force_;
    nuhspecial_s *special = &((struct gameanimobj_s *)force->anim_set->objects)->special;
    numtx_s *matrix = NuSpecialGetMtx(special);
    if (object == NULL || object->force_throw_target == NULL) {
        return NULL;
    }
    nuvec_s velocity;
    Jump_CalcLaunchVel(&velocity, (nuvec_s *)&matrix->m30, &object->force_throw_target->collision_position, &v000, speed, gravity);
    AddPartParams params = Default_ADDPART;
    params.start_radius = params.end_radius = 0.15f;
    params.gravity = gravity;
    params.time_step = FRAMETIME;
    params.matrix = matrix;
    params.velocity = &velocity;
    params.special = special;
    params.flags = 0xc39b;
    params.owner = object;
    params.hostility_group = object->object_id;
    params.collision_fn = (PART_ACTION)PartCollide_3D;
    params.kill_fn = (PART_KILL)PartKill_ForceThrow;
    PART_s *part = AddPart(&params);
    NewRumble((nupad_s *)object->p1114->bound_pad, 0.5f, 0);
    PlaySfx("JForcePush", &object->collision_position);
    GameAnimSet_SetVisibility((struct gameanimset_s *)force->anim_set, 0);
    force->flags |= 0x10000;
    return (PART *)part;
}

i32 GizForces_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_force;
    }
    return 0;
}

extern "C" void GizForces_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
    GIZFORCESYS *s = (GIZFORCESYS *)data;
    i32 i;
    if (s == NULL) {
        return;
    }
    for (i = 0; i < s->count; ++i) {
        if (NuStrLen(s->forces[i].name) != 0) {
            AddGizmo(giz, type, NULL, &s->forces[i]);
        }
    }
}
