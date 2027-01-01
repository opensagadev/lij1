// legoapi/specialmoves.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/items/base/apiobject.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void SpecialMove_Cancel(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    if ((LEGOCONTEXT_SPECIALMOVE_ATTACKER != -1 && object->player.character_context == LEGOCONTEXT_SPECIALMOVE_ATTACKER &&
         object->player.special_move != -1) ||
        (LEGOCONTEXT_SPECIALMOVE_VICTIM != -1 && object->player.character_context == LEGOCONTEXT_SPECIALMOVE_VICTIM)) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        other = object->player.force_target;
        if (other != NULL &&
            ((LEGOCONTEXT_SPECIALMOVE_ATTACKER != -1 && other->player.character_context == LEGOCONTEXT_SPECIALMOVE_ATTACKER &&
              other->player.special_move != -1) ||
             (LEGOCONTEXT_SPECIALMOVE_VICTIM != -1 && other->player.character_context == LEGOCONTEXT_SPECIALMOVE_VICTIM))) {
            other->player.character_context = CHARACTER_CONTEXT_NONE;
        }
    }
}

f32 Fabs_0060c8d0(f32 f) {
    f32 result;
    *(i32 *)&result = *(i32 *)&f & 0x7fffffff;
    return result;
}
