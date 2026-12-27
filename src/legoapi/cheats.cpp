// legoapi/cheats.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/players.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static f32 Cheat_PowerUpTime = 0;
i32 ONEPLAYERPOWERUPS = 1;

extern "C" i32 Cheat_PowerUpActive(i32 index) {
    i32 player;
    if (ONEPLAYERPOWERUPS != 0) {
        if (index != 0 && index != 1) {
            return 0;
        }
        for (player = 0; player < 2; ++player) {
            GAMEOBJECT *object = Player[player];
            if (object != NULL && object->player.powerup_time > 0.0f && (index == -1 || object->player_index == index)) {
                return 1;
            }
        }
    } else if (Cheat_PowerUpTime > 0.0f) {
        return 1;
    }
    return 0;
}
