// legogame/game_obj.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/gameanim.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void ActivatePlayer(GAMEOBJECT *object) {
    object->player.character_context = CHARACTER_CONTEXT_NONE;
    if (object->character_model->model_data_b[0x80] != NULL) {
        object->player.character_context = CHARACTER_CONTEXT_ACTIVATE;
        object->player.context_animation = ACTION_ACTIVATE;
        object->player.context_timer = AnimDuration(object->id, 0x80, 0.0f, 0.0f, 1);
        object->player.context_duration = 0.0f;
    }
}
