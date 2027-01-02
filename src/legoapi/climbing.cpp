// legoapi/climbing.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/animation_ids.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i16 LEGOACT_IDLE = -1;
    i16 LEGOACT_WALK = -1;
}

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

struct RotSeekView {
    u8 pad0[0x244 - 0x0];
    u16 r244;
    u16 r246;
    u16 r248;
    u8 pad24a[0x9b4 - 0x24a];
    u16 f9b4;
    u8 pad9b6[0x151e - 0x9b6];
    u8 b151e;
    u8 pad151f[0x1520 - 0x151f];
};

// from lb1 gameapi/unk_005e23d0.cpp
void SeekRotToBack(RotSeekView *o) {
    o->b151e = 0;
    o->r244 = SeekRot(o->r244, 0x8000 - o->f9b4, 6.0f);
    o->r248 = SeekRot(o->r248, 0, 10.0f);
}
