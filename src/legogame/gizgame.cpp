// legogame/gizgame.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/props/objects/tightrope.h"
#include <stdio.h>

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 GizObstacle_CheckExcludeFlagsFn_LSW(GIZOBSTACLE *obstacle, GAMEOBJECT *object) {
    if ((obstacle->exclude_flags & 1) != 0 && object->character_data->game_character->variant != CHARVARIANT_TIE) {
        return 1;
    }
    if ((obstacle->exclude_flags & 2) != 0 && object->character_data->move_fn != Move_BEAST) {
        return 1;
    }
    /* A level and a field of the obstacle are tested here, but every path returns zero: both names are guesses. */
    if (WORLD->current_level == DEATHSTAR2BATTLEE_LDATA && obstacle->anim_set == NULL) {
        return 0;
    }
    return 0;
}
