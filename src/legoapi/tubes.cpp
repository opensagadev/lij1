// legoapi/tubes.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/transport/tubes.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/world/world.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void Tubes_Draw(void *world, void *unused, f32 dt) {
}

typedef struct tube_progress_s { // size 0x8
    /* Indexes both masks by tube / 32, although only 32 tubes are stored. */
    u32 visible_mask[1]; // 0x0
    u32 active_mask[1];  // 0x4
} TUBE_PROGRESS;

i32 Tube_ActivateRev(GIZMO *gizmo, i32 reverse, i32 check_only) {
    TUBE *tube;
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    tube = (TUBE *)gizmo->object;
    if (check_only & 1) {
        return reverse != (((tube->flags >> 3) & 1));
    }
    if (reverse) {
        tube->flags = (u8)((tube->flags & ~TUBE_ACTIVE) | TUBE_REVERSED);
    } else {
        tube->flags = (u8)((tube->flags & ~TUBE_REVERSED) | TUBE_ACTIVE);
    }
    return 1;
}

/* Derived cylinder values; an out-of-line copy is kept before Tubes_Reset. */
static void Tube_ResetDerived(TUBE *tube) {
    tube->top = tube->position.y + tube->height;
    tube->radius_squared = tube->radius * tube->radius;
    tube->flags |= TUBE_ACTIVE | TUBE_VISIBLE;
}

void Tubes_Reset(void *world_ptr, void *data, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    TUBE_PROGRESS *progress = (TUBE_PROGRESS *)progress_ptr;
    TUBE *tube;
    i32 i;
    if (world == NULL || world->tubes == NULL) {
        return;
    }
    tube = world->tubes;
    for (i = 0; i < world->tube_count; ++i, ++tube) {
        Tube_ResetDerived(tube);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1u << (i & 31);
            tube->bits.visible = (progress->visible_mask[word] & bit) != 0;
            tube->bits.active = (progress->active_mask[word] & bit) != 0;
        }
    }
}
