// legoapi/players.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/levels/levels.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
u8 g_unk00933dc4 = 4;
f32 TOGGLEHOLDTIME = 1.0f;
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

struct Unk_GameObject54_24 {
    u8 pad0[0x58 - 0x0];
    f32 run_speed; // 0x58
    u8 pad5c[0xf0 - 0x5c];
    u32 flags13c; // 0xf0
    u8 padf4[0x19c - 0xf4];
};

struct Unk_GameObject54 {
    u8 pad0[0x24 - 0x0];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

struct GameObject_s {
    u8 pad0[0x54 - 0x0];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x178 - 0x74];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x24c - 0x200];
    char b24c; // 0x24c
    i8 b24d;   // 0x24d
    u8 pad24e[0x257 - 0x24e];
    char b257; // 0x257
    u8 pad258[0x9c5 - 0x258];
    char b9db; // 0x9c5
    u8 pad9c6[0x1288 - 0x9c6];
    u32 flags130c; // 0x1288
    u8 pad128c[0x15b0 - 0x128c];
};

i32 qrand(void);
i32 NuAtan2D(f32 dx, f32 dy);
f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 SeekValF(f32 current, f32 target, f32 rate);

void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum, i32 object_, i32 excluded, i32 excluded_count, f32 speed_multiplier,
              i32 flags);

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
