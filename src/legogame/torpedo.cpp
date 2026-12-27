// legogame/torpedo.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/items/collect/torpedo.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x005026f0
f32 Torpedo_Scale(BOLT *bolt) {
    if (bolt != NULL && bolt->owner != NULL) {
        f32 scale = 2.0f * bolt->owner->bounds_radius;
        return scale;
    }
    return 3.0f;
}
