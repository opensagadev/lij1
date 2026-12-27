// legogame/camera.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/misc/utilities.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 GoingForwardsAlongNarrowSock(GAMEOBJECT *object) {
    i32 forwards;
    if (object->player.in_narrow_socket != 0) {
        i32 context;
        u16 heading = object->sock_heading;
        forwards = abs(RotDiff(heading, object->movement_angle)) < 0x4000;
        context = object->player.character_context;
        if (context == CHARACTER_CONTEXT_TURN && object->player.context_timer < object->player.context_duration * (f64)0.8f) {
            forwards = 1 - forwards;
        }
        return forwards;
    }
    return 0;
}
