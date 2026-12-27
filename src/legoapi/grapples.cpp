// legoapi/grapples.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include <stdio.h>
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 Grapple_LookAtPos(GAMEOBJECT *object, NUVEC *position) {
    position->x = object->player.grapple_motion->hook_position.x;
    position->y = object->player.grapple_motion->hook_position.y - object->player.context_hover_target_y;
    position->z = object->player.grapple_motion->hook_position.z;
    return 1;
}
