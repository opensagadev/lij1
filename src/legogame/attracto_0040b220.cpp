// legogame/attracto_0040b220.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/actions/character/suit.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/shards.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include <stdio.h>
#include "legoapi/items/collect/batarang.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 AttractoFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

ATTRACTO *Attracto_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance);

static SHARD_s *AttractoSelectShard(WORLDINFO *world, GAMEOBJECT *object) {
    SHARD_s *shard;
    SHARD_s *nearest;
    SHARD_s *result;
    NUVEC delta;
    NUVEC origin;
    NUVEC target;
    NUVEC ray;
    f32 best;
    i32 index;

    shard = world->shards;
    if (shard == NULL) {
        return NULL;
    }
    best = 64.0f;
    nearest = NULL;
    for (index = 0; index < world->shard_count; ++index, ++shard) {
        if (shard->active && shard->visible && shard->drawn && !shard->collecting && !shard->collected) {
            f32 dx;
            f32 dy;
            f32 distance;
            dx = AttractoFabs(shard->screen_position.x - object->player.external_force.x);
            if (dx < (f64)0.2f) {
                dy = AttractoFabs(shard->screen_position.y - object->player.external_force.y);
                if (dy < (f64)0.2f) {
                    distance = NuVecDistSqr(&shard->position, &object->collision_position, &delta);
                    if (distance < best) {
                        best = distance;
                        nearest = shard;
                    }
                }
            }
        }
    }
    result = nearest;
    if (nearest != NULL) {
        origin.x = object->collision_position.x;
        origin.y = ((f64)object->upper_position.y + (f64)object->collision_position.y) * 0.5;
        origin.z = object->collision_position.z;
        target.z = 0.0f;
        target.x = 0.0f;
        target.y = 0.05f;
        if (nearest->angle_z != 0) {
            NuVecRotateZ(&target, &target, nearest->angle_z);
        }
        if (nearest->angle_x != 0) {
            NuVecRotateX(&target, &target, nearest->angle_x);
        }
        NuVecAdd(&target, &target, &nearest->position);
        NuVecSub(&ray, &target, &origin);
        if (NewRayCastScaleYMask(&origin, &ray, 0.0f, 1.0f, 0, 0x1f) != 0) {
            result = NULL;
        }
    }
    return result;
}

struct MoveAnimPacket {
    i32 pad[12];
};

struct MoveCharData {
    union {
        i32 anims[1]; // 0x00, indexed by animation
        char pad0[0x14];
    };

    i32 i14; // 0x14
    char pad18[0xac - 0x18];
    i32 i0ac; // 0xac
    char pad0b0[0x104 - 0xb0];
    i32 i104; // 0x104
    char pad108[0x14c - 0x108];
    i32 i14c; // 0x14c
    i32 i150; // 0x150
    char pad154[0x164 - 0x154];
    i32 i164; // 0x164
    char pad168[0x1ac - 0x168];
    i32 i1ac; // 0x1ac
    char pad1b0[0x2d8 - 0x1b0];
    i32 i2d8; // 0x2d8
    char pad2dc[0x2e4 - 0x2dc];
    i32 i2e4; // 0x2e4
};

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};

struct MoveCharConfig {
    u8 pad0[0x64 - 0x0];
    f32 hover_height; // 0x64
    u8 pad68[0xf0 - 0x68];
    u32 flags_13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144; // 0xf8
    u32 flags_148; // 0xfc
    u8 pad100[0x172 - 0x100];
    i8 aim_locator; // 0x172
    u8 pad173[0x194 - 0x173];
    i8 rocket_locator; // 0x194
    u8 pad195[0x196 - 0x195];
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
};

struct MoveGlowPart {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0xe0 - 0x3c];
    f32 glow_radius; // 0xe0
    char pade4[0x148 - 0xe4];
    u32 active; // 0x148
    char pad14c[0x150 - 0x14c];
    i32 special; // 0x150
};

// Local view of the player object: only the fields these functions use.
struct MoveGlow {
    nuvec_s glow_position; // +0xb58
    void *glow_object;     // +0xb64
    void *glow_pending;    // +0xb68
    f32 glow_alpha;        // +0xb6c
    f32 glow_target;       // +0xb70
    f32 glow_recovery;     // +0xb74
    f32 glow_radius;       // +0xb78
    f32 glow_hold;         // +0xb7c
    i16 glow_model;        // +0xb80
    u8 glow_kind;          // +0xb82
    u8 glow_pending_kind;  // +0xb83
};

struct MovePad {
    nupad_s *bound_pad; // 0x00
    char pad4[8 - 4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    char pad2c[0x5a - 0x2c];

    union {
        u8 runtime_flags; // 0x5a

        struct {
            u8 low_flags : 4;
            u8 forced_flag : 1;
        } bits;

        struct {
            u16 low_flags : 4;
            u16 forced_flag : 1;
        } wbits;
    };
};

struct MoveThrowAnimSet {
    char pad0[8];
    u8 object_count; // 8
    char pad9[0x24 - 9];
    void *objects; // 0x24 (entries hold the special handle at +4)
};
struct MoveObj;

struct MoveThrowForce {
    char pad0[0x28];
    MoveThrowAnimSet *anim_set; // 0x28
    char pad2c[0x38 - 0x2c];
    MoveObj *using_object; // 0x38
    char pad3c[0x74 - 0x3c];
    u8 config_flags; // 0x74
};

struct MoveObj {
    u8 pad0[0x8 - 0x0];
    MoveAnimPacket anim_packet; // 0x08
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    u8 pad3a[0x3e - 0x3a];
    u16 animation_index; // 0x3e
    u8 pad40[0x42 - 0x40];
    i16 requested_animation; // 0x42
    u8 pad44[0x50 - 0x44];
    MoveModel *model;              // 0x50
    MoveCharacter *character_data; // 0x54
    u16 facing_angle;              // 0x58
    u16 move_angle;                // 0x5a
    nuvec_s position;              // 0x5c
    f32 velocity_x;                // 0x68
    f32 velocity_y;                // 0x6c
    f32 velocity_z;                // 0x70
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 f188; // 0x188
    u8 pad18c[0x194 - 0x18c];
    f32 upper_y; // 0x194
    u8 pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    u8 pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0

    union {
        u8 flags_1f8;
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc;

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1;
            u32 mid : 4;
            u32 character : 1;
        } b1fc;
    };

    u8 pad200[0x24c - 0x200];
    i8 player_index;          // 0x24c
    u8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    u8 pad24f[0x254 - 0x24f];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x259 - 0x258];
    u8 object_id; // 0x259
    u8 pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y; // 0x8b8
    u8 pad8bc[0x94c - 0x8bc];
    f32 external_force_x; // 0x94c
    f32 external_force_y; // 0x950
    f32 external_force_z; // 0x954
    u8 pad958[0x97c - 0x958];
    f32 context_hover_target_y; // 0x97c
    f32 context_timer;          // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x994 - 0x98c];
    MoveObj *force_target; // 0x994
    u8 pad998[0x9a8 - 0x998];
    MoveGlowPart *force_throw_part; // 0x9a8
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];

    union {
        u8 character_context;
        i8 context_id;
    };

    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state; // 0x9c8
    u8 pad9c9[0x9cb - 0x9c9];
    i8 hit_variant; // 0x9cb

    union {
        u32 context_variant_flags;

        struct {
            u32 low : 9;
            u32 b9 : 1;
        } v9e4;
    };

    u8 pad9d0[0xb40 - 0x9d0];
    MoveGlow glow; // 0xb40
    u8 padb6c[0x10f0 - 0xb6c];
    nuvec_s attack_target_position; // 0x10f0
    u32 attack_target_velocity[3];  // 0x10fc
    u8 pad1108[0x1114 - 0x1108];
    MovePad *pad; // 0x1114
    u8 pad1118[0x1148 - 0x1118];
    MoveObj *parent_object; // 0x1148
    i32 parent_mode;        // 0x114c
    u8 pad1150[0x1180 - 0x1150];
    MoveObj *force_throw_target; // 0x1180
    u8 pad1184[0x1188 - 0x1184];
    MoveObj *force_action_target;   // 0x1188
    f32 ground_contact_grace_timer; // 0x118c
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer; // 0x1194
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend; // 0x11a0
    u8 pad11a4[0x11c0 - 0x11a4];
    f32 quick_shoot_timer; // 0x11c0
    u8 pad11c4[0x11c8 - 0x11c4];
    f32 hud_icon_timer; // 0x11c8
    u8 pad11cc[0x11f0 - 0x11cc];
    f32 nearby_floor_distance; // 0x11f0
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer; // 0x11fc
    u8 pad1200[0x1240 - 0x1200];
    f32 f1240; // 0x1240
    u8 pad1244[0x1272 - 0x1244];
    u16 force_heading; // 0x1272
    u8 pad1274[0x1288 - 0x1274];

    union {
        u32 flags_e20;

        struct {
            u32 low : 7;
            u32 choke : 1;
            u32 lightning : 1;
            u32 take_over : 1;
            u32 highlight_only : 1;
            u32 mid : 9;
            u32 glowing : 1;
        } e20;
    };

    u32 flags_e24; // 0x128c
    u8 pad1290[0x1297 - 0x1290];
    char rocket_shot_fired; // 0x1297
    u8 jump_variant_state;  // 0x1298
    u8 pad1299[0x129f - 0x1299];
    u8 bolt_fire_phase; // 0x129f
    u8 pad12a0[0x1370 - 0x12a0];
    u32 portal_flags; // 0x1370
    u32 flags_1410;   // 0x1374
    u32 flags_ef0;    // 0x1378
    u8 pad137c[0x13a4 - 0x137c];
    f32 target_velocity_x; // 0x13a4
    u8 pad13a8[0x13ac - 0x13a8];
    f32 target_velocity_z; // 0x13ac
    u8 pad13b0[0x13c8 - 0x13b0];
    f32 facing_x; // 0x13c8
    u8 pad13cc[0x13d0 - 0x13cc];
    f32 facing_z; // 0x13d0
    u8 pad13d4[0x14ac - 0x13d4];
    f32 reflection_height; // 0x14ac
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id; // 0x150c
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count; // 0x151c
    u8 pad151d[0x151e - 0x151d];
    u8 movement_mode;      // 0x151e
    u8 reflection_enabled; // 0x151f
    u8 reflection_active;  // 0x1520
    u8 pad1521[0x1522 - 0x1521];
    u8 max_hitpoints; // 0x1522
    i8 current_hp;    // 0x1523
    u8 pad1524[0x1570 - 0x1524];
    MoveThrowForce *gizforce_target; // 0x1570
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object; // 0x157c
    u8 pad1580[0x1598 - 0x1580];
    u16 default_idle; // 0x1598
    u8 pad159a[0x159c - 0x159a];
};

// from lb1 legogame/move_unk.cpp
void Unk_0040bc20(MoveObj *object, nuvec_s *out) {
    *out = object->collision_position;
}

struct Unk0040bc50Target {
    char pad0[0x64];
    f32 x;
    char pad68[4];
    f32 z;
};

struct Unk0040bc50Obj {
    u8 pad0[0x5c - 0x0];
    f32 x;
    u8 pad60[0x64 - 0x60];
    f32 z;
    u8 pad68[0x9a8 - 0x68];
    Unk0040bc50Target *target;
    u8 pad9ac[0x13a4 - 0x9ac];
    f32 out_x;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 out_z;
};

// from lb1 legogame/unk_0040a860.cpp
i32 Unk_0040bc50(Unk0040bc50Obj *obj) {
    Unk0040bc50Target *t = obj->target;
    obj->out_x = (t->x - obj->x) * 5.0;
    obj->out_z = (t->z - obj->z) * 5.0;
    return 0;
}

// from lb1 gameapi/backdrop_unk.cpp
void FUN_0040bc90(void) {
}

static void AttractoStartSuction(GAMEOBJECT *object) {
    object->player.character_context = CHARACTER_CONTEXT_ATTRACTO_TARGET;
    object->player.context_timer = 0.0f;
    object->player.context_animation = ACTION_ATTRACT;
    object->player.context_duration = 0.2f;
    object->player.external_force.x = object->player.camera_screen_position.x;
    object->player.external_force.y = object->player.camera_screen_position.y;
    object->player.external_force.z = 1.0f;
    object->player.launch_origin = v000;
}

static NUVEC AttractoBackPackCountPos = {0.0f, 0.45f, 0.15f};

void Attracto_MoveCode(WORLDINFO *world, GAMEOBJECT *object) {
    i32 available;
    char text[32];
    NUVEC position;
    available = (object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.suit != NULL &&
                (object->player.suit->flags & SUIT_ATTRACT) != 0;
    if (available) {
        GAME_MESSAGE *message;
        sprintf(text, "%i", object->attract_count);
        NuVecMtxRotate(&position, &AttractoBackPackCountPos, &object->transform);
        NuVecAdd(&position, &position, &object->position);
        message = AddGameMessage(text, &position, 1.3f, NULL, 0.0f, 255, 255, 255,
                                 GAMEMSG_WORLD_POSITION | GAMEMSG_FOLLOW | GAMEMSG_WORLD_SCALE | GAMEMSG_ONE_FRAME | GAMEMSG_KEEP, 0.0f);
        if (message != NULL) {
            message->alpha = (u8)(i32)(((f64)game_pulse * (f64)0.2f + (f64)0.6f) * 128.0);
        }
    }
    if (object->player.character_context == CHARACTER_CONTEXT_ATTRACTO_DEPOSIT) {
        if (object->character_model->action_animations[object->player.context_animation] != NULL &&
            AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
            i32 finished;
            object->player.context_timer = (f64)object->player.context_timer + (f64)FRAMETIME;
            object->player.context_duration = (f64)object->player.context_duration - (f64)FRAMETIME;
            if (!(object->player.context_duration <= 0.0f)) {
                return;
            }
            finished = 1;
            if (object->attract_count > 0) {
                ATTRACTO *attracto = (ATTRACTO *)object->player.grapple;
                if (attracto->collected_count < attracto->capacity) {
                    --object->attract_count;
                    ++attracto->collected_count;
                    object->player.context_duration = 0.2f;
                    attracto = (ATTRACTO *)object->player.grapple;
                    if (attracto->collected_count == attracto->capacity) {
                        attracto->filled = 1;
                    } else if (object->attract_count != 0) {
                        finished = 0;
                    }
                }
            }
            if (finished) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
            }
            if (object->player.character_context == CHARACTER_CONTEXT_NONE) {
                AttractoStartSuction(object);
            }
        } else {
            object->player.context_duration = (f64)object->player.context_duration - (f64)FRAMETIME;
            if (object->player.context_duration <= 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
            }
        }
    } else {
        i32 red;
        i32 green;
        i32 blue;
        if (object->player.character_context == CHARACTER_CONTEXT_ATTRACTO_TARGET) {
            if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) == 0 && !(object->player.context_timer < 0.3f)) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                return;
            }
            if (object->character_model->action_animations[object->player.context_animation] == NULL ||
                AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) != NULL) {
                f32 x;
                f32 y;
                SHARD_s *nearest;
                object->player.context_timer = (f64)object->player.context_timer + (f64)FRAMETIME;
                x = (f64)object->player.pad->input_direction_z * 1.25;
                y = (f64)object->player.pad->input_direction_x * 1.25;
                if (object->player.context_timer < 0.25f) {
                    f32 ramp = (f64)object->player.context_timer * 4.0;
                    x = (f64)x * (f64)ramp;
                    y = (f64)y * (f64)ramp;
                }
                object->player.launch_origin.x = SeekValF(object->player.launch_origin.x, x, 10.0f);
                object->player.launch_origin.y = SeekValF(object->player.launch_origin.y, y, 10.0f);
                object->player.external_force.x =
                    (f64)object->player.external_force.x + (f64)object->player.launch_origin.x * (f64)FRAMETIME;
                object->player.external_force.y =
                    (f64)object->player.external_force.y + (f64)object->player.launch_origin.y * (f64)FRAMETIME;
                nearest = AttractoSelectShard(world, object);
                if (nearest != NULL) {
                    object->movement_facing_angle = NuAtan2D((f64)nearest->position.x - (f64)object->collision_position.x,
                                                             (f64)nearest->position.z - (f64)object->collision_position.z);
                    if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
                        Shard_Collect(nearest, object);
                    } else {
                        nearest->state_flags |= SHARD_RANDOM_OFFSET;
                        NewRumble(object->player.pad->bound_pad, (f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f, 0);
                    }
                }
            }
            KeepPointOnScreen(&object->player.external_force, &object->player.launch_origin);
            Batarang_GetSightInfo(object->id, &red, &green, &blue, NULL);
            AddGameMessage("[  ]", &object->player.external_force, 1.0f, NULL, 0.0f, red, green, blue, GAMEMSG_ONE_FRAME | GAMEMSG_KEEP,
                           0.0f);
        } else if (available && object->ground_flags != 0 && ObjLandReady(object)) {
            f32 radius = (f64)object->bounds_radius + 0.25;
            f32 distance;
            ATTRACTO *attracto = Attracto_FindNearest(world, &object->lower_position, object, &distance);
            if (attracto != NULL) {
                radius = (f64)radius * (f64)radius;
                if (distance < radius && object->attract_count > 0 && (object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
                    object->player.character_context = CHARACTER_CONTEXT_ATTRACTO_DEPOSIT;
                    object->player.context_timer = 0.0f;
                    object->player.grapple = attracto;
                    object->player.context_animation = ACTION_TRANSFER;
                    object->movement_facing_angle = attracto->angle;
                    return;
                }
            }
            if (object->model_draw_result != 0 && object->player.camera_screen_position.z > 0.0f &&
                (object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
                AttractoStartSuction(object);
            }
        }
    }
}
