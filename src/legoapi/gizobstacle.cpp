// legoapi/gizobstacle.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static i32 ngizobstacletriggers = 0;
i32 (*GizObstacleExcludeFn)(GIZOBSTACLE *, GAMEOBJECT *) = 0;

typedef struct gizobstacle_object_data_s { // size 0x4
    i16 flags;                             // 0x0
    i16 platform_id;                       // 0x2
} GIZOBSTACLE_OBJECT_DATA;

i32 GizObstacle_PosWithinBox(GIZOBSTACLE *obstacle, NUVEC *position) {
    NUVEC local;
    if (obstacle->mode != OBSTACLE_TRIGGER_IN_BOX && obstacle->mode != OBSTACLE_TRIGGER_IN_BOX_AND_GROUND) {
        return 1;
    }
    NuVecSub(&local, position, &obstacle->secondary_position);
    NuVecRotateY(&local, &local, -(u16)obstacle->trigger_box_yaw);
    if (local.x > obstacle->trigger_box_half_extents.x) {
        return 0;
    }
    if (local.x < -obstacle->trigger_box_half_extents.x) {
        return 0;
    }
    if (local.y > obstacle->trigger_box_half_extents.y) {
        return 0;
    }
    if (local.y < 0.0f) {
        return 0;
    }
    if (local.z > obstacle->trigger_box_half_extents.z) {
        return 0;
    }
    if (local.z < -obstacle->trigger_box_half_extents.z) {
        return 0;
    }
    return 1;
}

i32 GizObstacle_SatisfyingTerrainChecks(GIZOBSTACLE *obstacle, GAMEOBJECT *object) {
    GAMEANIMOBJ *anim_object;
    if ((i8)obstacle->trigger_mode >= 0) {
        if ((!object->ground_flags && !(object->flags_ef4 & 0x20000000)) || object->jump_animation_state != obstacle->trigger_mode) {
            return 0;
        }
    } else if (obstacle->config_flags & GIZOBSTACLE_CONFIG_STAND_ON) {
        if (!object->ground_flags && !(object->flags_ef4 & 0x20000000)) {
            return 0;
        }
        if (object->supporting_platform_id >= 0 && obstacle->anim_set && (obstacle->runtime_flags & GIZOBSTACLE_ON_PLATFORM)) {
            for (anim_object = obstacle->anim_set->objects; anim_object; anim_object = anim_object->next) {
                if (((GIZOBSTACLE_OBJECT_DATA *)anim_object->object_data)->platform_id == object->supporting_platform_id) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return 1;
}

NUVEC *GizObstacleTriggers[16] = {0};

static void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle) {
    i32 state;
    u32 players = 0;
    obstacle->proximity_output = 0;
    if (!(obstacle->runtime_flags & GIZOBSTACLE_LOCKED_SHUT)) {
        f32 closest = obstacle->trigger_radius * obstacle->trigger_radius;
        NUVEC *closest_position = NULL;
        GAMEOBJECT *closest_object = NULL;
        f32 distance;
        i32 i;
        GAMEOBJECT *object;
        if (obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY || obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY_GROUND ||
            obstacle->mode == OBSTACLE_TRIGGER_IN_BOX || obstacle->mode == OBSTACLE_TRIGGER_IN_BOX_AND_GROUND) {
            if ((obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY || obstacle->mode == OBSTACLE_TRIGGER_IN_BOX) &&
                GameCam->mode != GAMECAM_MODE_NONE && obstacle->trigger_mode == 0xff &&
                !(obstacle->config_flags &
                  (GIZOBSTACLE_CONFIG_INVERTED | GIZOBSTACLE_CONFIG_PLAYERS_ONLY | GIZOBSTACLE_CONFIG_STAND_ON |
                   GIZOBSTACLE_CONFIG_ACTIVE_PLAYERS_ONLY | GIZOBSTACLE_CONFIG_RIDERS_ONLY | GIZOBSTACLE_CONFIG_BADDIES_ONLY))) {
                distance = NuVecDistSqr(&GameCam->position, &obstacle->secondary_position, NULL);
                if (distance < closest && GizObstacle_PosWithinBox(obstacle, &GameCam->position)) {
                    closest = distance;
                    closest_position = &GameCam->position;
                }
            }
            if (!(obstacle->config_flags & GIZOBSTACLE_CONFIG_INVERTED)) {
                for (i = 0; i < ngizobstacletriggers; ++i) {
                    distance = NuVecDistSqr(&obstacle->secondary_position, GizObstacleTriggers[i], NULL);
                    if (distance < closest && GizObstacle_PosWithinBox(obstacle, GizObstacleTriggers[i])) {
                        closest_position = GizObstacleTriggers[i];
                        closest = distance;
                    }
                }
            }
        }
        for (i = 0, object = Obj; i < HIGHGAMEOBJECT; ++i, ++object) {
            i8 player;
            if (!(object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) || !(object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) || object->dead ||
                (LEGOCONTEXT_DOOMED != -1 && object->player.character_context == LEGOCONTEXT_DOOMED) || !(object->flags_1044 & 1) ||
                (object->player.flags_e20 & 0x20)) {
                continue;
            }
            player = object->player_index;
            if (player != -1) {
                players |= 1 << player;
            }
            if ((obstacle->config_flags & GIZOBSTACLE_CONFIG_PLAYERS_ONLY) && player == -1) {
                continue;
            }
            if (((obstacle->config_flags & GIZOBSTACLE_CONFIG_ACTIVE_PLAYERS_ONLY) &&
                 !(object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE)) ||
                (CInfo[object->player.character_context].flags & 0x8000) ||
                ((obstacle->config_flags & GIZOBSTACLE_CONFIG_RIDERS_ONLY) && !object->player.rider) ||
                ((obstacle->config_flags & GIZOBSTACLE_CONFIG_BADDIES_ONLY) &&
                 !(object->character_data->model_flags & CHARACTER_MODEL_BADDIE)) ||
                ((obstacle->config_flags & GIZOBSTACLE_CONFIG_VEHICLES_ONLY) &&
                 !(object->character_data->model_flags & CHARACTER_MODEL_VEHICLE)) ||
                (GizObstacleExcludeFn && GizObstacleExcludeFn(obstacle, object))) {
                continue;
            }
            if ((obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY_GROUND || obstacle->mode == OBSTACLE_TRIGGER_IN_BOX_AND_GROUND) &&
                !object->ground_flags && !(object->flags_ef4 & 0x20000000) && object->player.jump_variant_state != 1) {
                GAMEANIMOBJ *anim_object = obstacle->anim_set ? obstacle->anim_set->objects : NULL;
                while (anim_object) {
                    i16 platform = ((GIZOBSTACLE_OBJECT_DATA *)anim_object->object_data)->platform_id;
                    if (platform != -1 && object->supporting_platform_id == platform) {
                        break;
                    }
                    anim_object = anim_object->next;
                }
                if (!anim_object) {
                    continue;
                }
            }
            distance = NuVecDistSqr(&obstacle->secondary_position, &object->lower_position, NULL);
            if (distance < closest) {
                if (GizObstacle_PosWithinBox(obstacle, &object->collision_position) &&
                    GizObstacle_SatisfyingTerrainChecks(obstacle, object)) {
                    closest = distance;
                    closest_position = &object->lower_position;
                    closest_object = object;
                    if (object->player_index != -1) {
                        players &= ~(1 << object->player_index);
                    }
                }
            } else if ((obstacle->config_flags & GIZOBSTACLE_CONFIG_ALL_PLAYERS) && object->player_index != -1 &&
                       distance < obstacle->trigger_radius * obstacle->trigger_radius &&
                       GizObstacle_PosWithinBox(obstacle, &object->collision_position) &&
                       GizObstacle_SatisfyingTerrainChecks(obstacle, object)) {
                players &= ~(1 << object->player_index);
            }
        }
        if (obstacle->config_flags & GIZOBSTACLE_CONFIG_INVERTED) {
            if (!closest_position) {
                obstacle->triggering_object = closest_object;
                obstacle->proximity_output = 1;
            }
        } else if (closest_position && (!(obstacle->config_flags & GIZOBSTACLE_CONFIG_ALL_PLAYERS) || !players)) {
            obstacle->triggering_object = closest_object;
            obstacle->proximity_output = 1;
        }
    }
    state = obstacle->anim_set->state;
    if (state != GAMEANIMSET_STATE_AT_START && state != GAMEANIMSET_STATE_AT_END &&
        !(WORLD->current_level == ObstacleReturnLevel && obstacle == LevGizObst[0] && state == GAMEANIMSET_STATE_PART_WAY)) {
        return;
    }
    if (state == GAMEANIMSET_STATE_AT_END && !obstacle->playback_state) {
        return;
    }
    if (!state) {
        if (obstacle->proximity_output || (obstacle->runtime_flags & (GIZOBSTACLE_LOCKED_OPEN | GIZOBSTACLE_TRIGGER_LATCHED))) {
            GizObstacle_PlayForwards(obstacle);
            obstacle->auto_return_timer = obstacle->auto_return_delay;
        }
    } else if (!obstacle->proximity_output && !(obstacle->runtime_flags & (GIZOBSTACLE_LOCKED_OPEN | GIZOBSTACLE_TRIGGER_LATCHED))) {
        if (obstacle->auto_return_timer > 0.0f) {
            if (state == GAMEANIMSET_STATE_AT_END) {
                obstacle->auto_return_timer -= FRAMETIME;
            }
        } else {
            GizObstacle_PlayBackwards(obstacle);
        }
    }
}

void GizObstacleUpdate_AutoStart(GIZOBSTACLE *obstacle) {
    if (obstacle->config_flags & 0x800) {
        obstacle->runtime_flags |= GIZOBSTACLE_LOCKED_SHUT;
        GizObstacleUpdate_Proximity(obstacle);
    } else if (!obstacle->anim_set->state || obstacle->anim_set->state == GAMEANIMSET_STATE_BACKWARD) {
        GizObstacle_PlayForwards(obstacle);
    }
}
