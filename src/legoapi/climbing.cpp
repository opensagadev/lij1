// legoapi/climbing.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/animation_ids.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" void Climb_SetMagnetAction(GAMEOBJECT *object) {
    object->player.context_animation = LEGOACT_IDLE;
    if (object->player.pad->input_magnitude > 0.0f) {
        if (LEGOACT_MAGNET_WALK_METAL != -1) {
            object->player.context_animation = LEGOACT_MAGNET_WALK_METAL;
        } else if (LEGOACT_WALK != -1) {
            object->player.context_animation = LEGOACT_WALK;
        }
    }
}

void Climb_UpdateMagnetRotation(GAMEOBJECT *object) {
    object->movement_mode = 0;
    object->pitch_angle = SeekRot(object->pitch_angle, (u16)(-0x4000 - object->player.saved_pitch), 6.0f);
    object->roll_angle = SeekRot(object->roll_angle, 0, 10.0f);
}
