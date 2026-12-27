// legoapi/fighting.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legogame/startup.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 ObjOpponentStillThere(GAMEOBJECT *object, GAMEOBJECT *opponent, f32 gap) {
    NUVEC forward;
    NUVEC difference;
    f32 distance;
    f32 dot;
    f32 radius;
    f32 radius_squared;
    if (object->player.force_target == NULL) {
        return 0;
    }
    NuVecRotateY(&forward, &v001, object->movement_angle);
    distance = NuVecDistSqr(&opponent->position, &object->position, &difference);
    dot = forward.x * difference.x + forward.z * difference.z;
    if ((!((object->player.context_variant_flags >> 7) & 1) && dot >= 0.0f) ||
        (((object->player.context_variant_flags >> 7) & 1) && dot <= 0.0f)) {
        radius = object->bounds_radius + opponent->bounds_radius;
        radius += gap;
        radius_squared = radius * radius;
        if (distance < radius_squared) {
            return 1;
        }
    }
    return 0;
}

i32 NewBlockAction(GAMEOBJECT *object) {
    i32 actions[3];
    i32 count = 0;
    i32 action;
    for (action = 0; count < 3 && action < apicharsys->model_id_capacity; ++action) {
        if ((((API_ACTION_INFO *)PlayerBlockActionInfo)[action].flags & 8) != 0 && object->character_model->model_data_b[action] != NULL) {
            actions[count++] = action;
        }
    }
    if (count == 0) {
        return 0;
    }
    if (count > 1) {
        do {
            action = actions[qrand() / (0xffff / count + 1)];
        } while (action == object->player.previous_block_animation);
    } else {
        action = actions[0];
    }
    object->player.previous_block_animation = (i16)action;
    object->player.context_animation = (i16)action;
    return 1;
}

i32 CanStepBack(GAMEOBJECT *object) {
    i8 context = object->player.character_context;
    if ((CInfo[context].flags & 0x10000) != 0) {
        return 1;
    }
    if (LEGOCONTEXT_JUMP != -1 && context == LEGOCONTEXT_JUMP && object->player.action_movement_state == JUMP_KIND_LUNGE) {
        return 1;
    }
    if ((object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) && LEGOCONTEXT_COMBO != 0 &&
        context == LEGOCONTEXT_COMBO) {
        return 1;
    }
    return 0;
}

i32 (*CanStartHoldFn)(GAMEOBJECT *) = 0;

extern "C" void StartHold(GAMEOBJECT *object) {
    if (CanStartHoldFn == NULL) {
        return;
    }
    if (CanStartHoldFn(object) == 2) {
        object->player.hold_timer = 0.0f;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    if (LEGOCONTEXT_HOLD != -1 && NewBlockAction(object)) {
        object->player.character_context = (i8)LEGOCONTEXT_HOLD;
        object->player.context_timer = 0.3f;
        PlaySabreSfx(NULL, object, NULL, 1);
        return;
    }
    object->player.character_context = CHARACTER_CONTEXT_NONE;
}

extern "C" void Fighting_UpdateHoldContext(GAMEOBJECT *object) {
    if (LEGOCONTEXT_HOLD != -1 && object->player.character_context == LEGOCONTEXT_HOLD) {
        if (object->player.context_timer > 0.0f) {
            object->player.context_timer -= FRAMETIME;
        } else if ((object->player.pad->buttons_held & GAMEPAD_ACTION) == 0) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
    }
}
