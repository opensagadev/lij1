// legogame/attracto_0040b220.cpp: ported from saga-pc (tools/mapping/port.py).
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
