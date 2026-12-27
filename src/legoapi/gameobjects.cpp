// legoapi/gameobjects.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/numath/nufloat.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* A copy of the 33-DWORD script cohort (script processor plus takeover link), without extending the
   packet. Held as words so the copy is one block move and the local is not treated as a /GS buffer. */

/* Bitfield view of flags_1fc: bit 7 marks a player-controlled object, bit 8 an AI-driven one. */

void ClearGameObjects(APIOBJECTSYS *system) {
    memset(Obj, 0, sizeof(GAMEOBJECT) * 64);
    APIObjectDestroyAll(system);
    HIGHGAMEOBJECT = 0;
}

static void RecomputeHighGameObject(void) {
    i32 index;
    HIGHGAMEOBJECT = 0;
    for (index = 0; index < 64; ++index) {
        if ((Obj[index].flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0) {
            HIGHGAMEOBJECT = index + 1;
        }
    }
}

GAMEOBJECT *AddGameObject(void) {
    GAMEOBJECT *object = APIObjectCreate(WORLD->object_sys);
    u64 identity;
    if (object != NULL) {
        object->flags_1fc_word |= APIOBJECT_FLAG_IN_USE | APIOBJECT_FLAG_CHARACTER;
        object->origin_scale = 1.0f;
        object->collision_scale = 1.0f;
        object->reflection_height = 2000000.0f;
        object->sock_index = -1;
        object->movement_mode = 2;
        identity = (u64)1 << object->object_id;
        object->collision_identity_mask[0] = (u32)identity;
        object->roof_height = 2000000.0f;
        object->collision_identity_mask[1] = (u32)(identity >> 32);
        object->water_height = 2000000.0f;
        object->layer_mask = 1;
        object->floor_height = 2000000.0f;
        object->roof_surface_id = -1;
        object->ground_layer = -1;
        object->floor_surface = -1;
        RecomputeHighGameObject();
        ((APIOBJECT *)object)->owner = object;
        object->ai_packet.owner = object;
        ((APIOBJECT *)object)->ai = &object->ai_packet;
        object->ai_area_mask[0] = 0;
        object->ai_area_mask[1] = 0;
        return object;
    }
    return NULL;
}

i32 HIGHGAMEOBJECT = 0;
void (*GameObjectDimensionsExtraFn)(GAMEOBJECT *) = 0;

void GameObjectDimensions(GAMEOBJECT *object) {
    PLAYERCHARACTERCONFIG *config;
    if (object->use_model_origin > 0 && object->player.shield_scale == 1.0f) {
        config = object->character_data->game_character;
        if (config->collision_origin_joint != -1 && object->character_model->points_of_interest[config->collision_origin_joint] != NULL &&
            object->origin_joint_ready != 0) {
            f32 radius = object->character_data->game_character->collision_origin_radius * object->collision_scale;
            object->bounds_half_height = radius;
            object->bounds_radius = radius;
            goto extra;
        }
    }
    object->bounds_radius = object->collision_radius;
    object->bounds_half_height = object->collision_half_height;
extra:
    if (GameObjectDimensionsExtraFn != NULL) {
        GameObjectDimensionsExtraFn(object);
    }
}

void ScaleGameObject(GAMEOBJECT *object) {
    CHARACTERDATA *character = object->character_data;
    object->scaled_radius = character->scaled_radius * object->origin_scale;
    object->collision_radius = object->collision_radius_unscaled * object->origin_scale;
    object->collision_half_height = object->collision_radius * object->collision_y_scale;
    object->scaled_height = (character->top - character->bottom) * object->collision_scale;
}

void GetTopBot(GAMEOBJECT *object) {
    CHARACTERDATA *character = object->character_data;
    object->character_bottom = character->bottom;
    object->character_top = character->top;
    if (object->collision_radius_unscaled == 0.0f) {
        object->collision_y_scale = 0.0f;
    } else {
        object->collision_y_scale =
            (f32)((f64)(object->character_top - object->character_bottom) / ((f64)object->collision_radius_unscaled * 2.0));
    }
}

i32 UnderPlayerControl(GAMEOBJECT *object) {
    if ((object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return 1;
    }
    if (object->player.takeover_source != NULL && (object->player.takeover_source->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return 1;
    }
    return 0;
}

GAMEOBJECT *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only) {
    GAMEOBJECT *object = Obj;
    i32 i;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0) {
            continue;
        }
        if (vehicle_only != 0 && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0) {
            continue;
        }
        if (required_flags != 0 && (object->flags_1f8 & required_flags) != required_flags) {
            continue;
        }
        if (character_id != -1 && object->id != character_id) {
            continue;
        }
        if (alive_only != 0 && (object->dead != 0 || (CInfo[object->player.character_context].flags & 0x8000) != 0)) {
            continue;
        }
        if (non_level_only != 0 && object->level_object_index != -1) {
            continue;
        }
        return object;
    }
    return NULL;
}

GAMEOBJECT *FindNearestGameObject(NUVEC *position, GAMEOBJECT *exclude, u32 required_flags, f32 radius, f32 extra_radius, i32 animation,
                                  i32 character_id, i32 player_index, f32 *distance_squared, i32 horizontal_only,
                                  i32 (*filter)(GAMEOBJECT *)) {
    f32 radius_squared = radius * radius;
    GAMEOBJECT *nearest = NULL;
    f32 nearest_distance = 100000000.0f;
    GAMEOBJECT *object = Obj;
    i32 i;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        f32 x;
        f32 y;
        f32 z;
        f32 distance;
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
            object->dead != 0 || (object->player.flags_e20 & 0x20) || (CInfo[object->player.character_context].flags & 0x8000)) {
            continue;
        }
        if (character_id != -1 && object->id != character_id) {
            continue;
        }
        if (player_index >= 0) {
            if (player_index < 2) {
                if ((object->player_index) != player_index) {
                    continue;
                }
            } else if (player_index == 99) {
                if ((object->player_index) == -1) {
                    continue;
                }
            } else if (player_index == 100) {
                if ((object->player_index) != -1) {
                    continue;
                }
            }
        }
        if (exclude && object == exclude) {
            continue;
        }
        if (required_flags && (object->character_data->model_flags & required_flags) != required_flags) {
            continue;
        }
        if (animation != -1 && object->character_model->model_data_b[animation] == NULL) {
            continue;
        }
        if (filter && !filter(object)) {
            continue;
        }
        x = object->collision_position.x - position->x;
        y = object->collision_position.y - position->y;
        z = object->collision_position.z - position->z;
        if (horizontal_only) {
            distance = x * x + z * z;
        } else {
            distance = x * x + y * y + z * z;
        }
        if (exclude) {
            if (radius_squared <= 0.0f || distance < radius_squared) {
                f32 combined_radius = exclude->collision_radius + object->collision_radius + extra_radius;
                if (distance < combined_radius * combined_radius && distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = object;
                }
            }
        } else if ((radius_squared <= 0.0f || distance < radius_squared) && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = object;
        }
    }
    if (nearest && distance_squared) {
        *distance_squared = nearest_distance;
    }
    return nearest;
}

i32 GameObjectNearFloor(GAMEOBJECT *object, f32 height, f32 *distance) {
    f32 tolerance;
    f32 floor_distance;

    if (!(height > 0.0f)) {
        height = 0.0f;
    }
    tolerance = height * NuTimeBarSlotWidth;
    if ((f64)object->floor_height != GameObjectNearFloorNoFloorHeight) {
        height = (f32)(((f64)object->collision_radius / 0.22499999403953552) * tolerance);
        if (height < tolerance) {
            height = tolerance;
        }
        floor_distance = object->collision_min.y - object->floor_height;
        if (distance != NULL) {
            *distance = floor_distance;
        }
        return height > floor_distance;
    }
    if (distance != NULL) {
        *distance = LevelConfigFarDistance;
    }
    return 0;
}

void GameObjectToCameraDistances() {
    i32 object_index;
    const NUVEC camera_position = GameCam->position;
    GAMEOBJECT *object = Obj;
    for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index, ++object) {
        f32 dx;
        f32 dy;
        f32 dz;
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0) {
            continue;
        }
        if ((object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0) {
            continue;
        }

        dx = camera_position.x - object->position.x;
        dy = camera_position.y - object->position.y;
        dz = camera_position.z - object->position.z;
        object->ai_update_distance = NuFsqrt(dx * dx + dy * dy + dz * dz);
    }
}
