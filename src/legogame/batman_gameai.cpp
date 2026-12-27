// legogame/batman_gameai.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    i32 Batman_MidSpecialMove_SpecialUse(AISYS *system, AIPACKET *packet, APIOBJECT *object) {
        GAMEOBJECT *owner = object->owner;
        switch ((i8)owner->helper_wait) {
            case 0:
                if (owner->player.character_context == CHARACTER_CONTEXT_TELEPORT) {
                    owner->ai_packet.movement_destination = owner->ai_packet.special_move_node->position;
                    owner->ai_packet.movement_stopping_distance = 0.0f;
                    ((GAMEOBJECT *)object)->ai_collision_priority |= 0x4000;
                    return 1;
                }
                owner->helper_wait = 1;
                owner->special_move_timer = 1.0f;
            case 1:
                owner->ai_packet.movement_destination = owner->ai_packet.special_move_node->position;
                owner->ai_packet.movement_stopping_distance = 0.0f;
                if (owner->ai_packet.inside_path_node == owner->ai_packet.special_move_node - owner->ai_packet.path_info.path->nodes ||
                    owner->special_move_timer == 0.0f) {
                    ClearSpecialMove(owner);
                    return 0;
                }
                ((GAMEOBJECT *)object)->ai_collision_priority |= 0x4000;
                return 1;
        }
        return 0;
    }
}
