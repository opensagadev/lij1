// legoapi/players.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/levels/levels.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
GAMEOBJECT *player = 0;

i32 MovingBackwards(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    i32 difference;
    if (pad->operator_data != NULL && pad->input_magnitude != 0.0f) {
        difference = RotDiff(object->player.pad->input_angle + GameCam->input_yaw, object->movement_angle);
        if (difference < -0x4000 || difference > 0x4000) {
            return 1;
        }
    }
    return 0;
}

u8 FindNearestPlayerToVec(NUVEC *position, GAMEOBJECT **nearest_player, f32 *distance_squared, u8 require_character_flags,
                          u32 character_flags) {
    i32 index;
    *nearest_player = NULL;
    *distance_squared = 0.0f;
    for (index = 0; index < 8; ++index) {
        GAMEOBJECT *candidate = Player[index];
        if (candidate != NULL && (candidate->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            f32 candidate_distance = NuVecDistSqr(&candidate->position, position, NULL);
            if (candidate_distance < *distance_squared || *nearest_player == NULL) {
                if (require_character_flags == 0 || (Player[index]->character_data->game_character->flags_090 & character_flags) != 0) {
                    *distance_squared = candidate_distance;
                    *nearest_player = Player[index];
                }
            }
        }
    }
    if (*nearest_player != NULL) {
        return 1;
    }
    return 0;
}

extern "C" u8 FindFurthestPlayerFromVec(NUVEC *position, GAMEOBJECT **furthest_player, f32 *distance_squared, u8 require_character_flags,
                                        u32 character_flags) {
    i32 index;
    // Bug in the original: clears the parameter, not *furthest_player, so the loop dereferences NULL.
    furthest_player = NULL;
    *distance_squared = 0.0f;
    for (index = 0; index < 8; ++index) {
        GAMEOBJECT *candidate = Player[index];
        if (candidate != NULL && (candidate->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            f32 candidate_distance = NuVecDistSqr(&candidate->position, position, NULL);
            if (candidate_distance > *distance_squared || *furthest_player == NULL) {
                if (require_character_flags == 0 || (Player[index]->character_data->game_character->flags_090 & character_flags) != 0) {
                    *distance_squared = candidate_distance;
                    *furthest_player = Player[index];
                }
            }
        }
    }
    if (*furthest_player != NULL) {
        return 1;
    }
    return 0;
}
