// legogame/dropinout.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/characters/core/character.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" void CheckForPlayersTurnedOff(void) {
    i32 source_index;
    for (source_index = 0; source_index < 2; ++source_index) {
        GAMEOBJECT *source = Player[source_index];
        if (source != NULL && !(source->flags_1fc_word & APIOBJECT_FLAG_CHARACTER)) {
            i32 target_index;
            for (target_index = 2; target_index < 8; ++target_index) {
                GAMEOBJECT *target = Player[target_index];
                if (target == NULL || (target->player.tag_flags & APIOBJECT_TAG_DISABLED) ||
                    (target->portal_flags & APIOBJECT_CANNOT_DROP_IN) || target->player.character_context == CHARACTER_CONTEXT_DROP_OUT ||
                    target->player.character_context == CHARACTER_CONTEXT_BIG_JUMP) {
                    continue;
                }
                if (target->ground_flags != 0 ||
                    (target->player.jump_variant_state == 1 && target->character_data->game_character->hover_height > 0.0f)) {
                    TagCharacter(Player[source_index], target, 1);
                }
            }
        }
    }
}
