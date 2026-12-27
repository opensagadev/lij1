// legoapi/hits.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/characters/core/character.h"
#include "legoapi/items/objects/gameobjects.h"
#include <stdlib.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 CannotKill(GAMEOBJECT *object) {
    if ((CInfo[object->player.character_context].flags & 0x02000000) != 0) {
        return 1;
    }
    return (object->character_data->game_character->flags_094 & CHARACTER_OPTION_CANNOT_KILL) != 0 && object->player_index == -1;
}

i32 NoLayerKill(GAMEOBJECT *object) {
    return (object->character_data->game_character->flags_094 & 0x2000000) != 0 && object->ground_layer == 6;
}

GAMEOBJECT *BossKilled(i32 character_id) {
    GAMEOBJECT *object = FindGameObject(character_id, APIOBJECT_SIDE_BADDIE, 1, 1, 0);
    if (object != NULL && (object->portal_flags & APIOBJECT_BOSS) != 0) {
        if (object->dead != 0 || object->current_hp == 0) {
            return object;
        }
    }
    return NULL;
}
