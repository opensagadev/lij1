// legoapi/gizmoblowups_005bf7d0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Studs the level's blowups release (TotalLevelCoinTally). */
u32 GizmoBlowups_TotalScore(WORLDINFO *world) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    u32 total = 0;
    i32 i;
    if (blowup != NULL) {
        for (i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
            total += blowup->score_multiplier * blowup->score;
        }
    }
    return total;
}

void GizmoBlowupTypeRemove(GIZMOBLOWUPTYPE *type, WORLDINFO *world) {
    GIZMOBLOWUPTYPE *types;
    GIZMOBLOWUPTYPE *last_allocated_type;
    GIZMOBLOWUPTYPE *moved_type;
    GIZMOBLOWUPTYPE *slot;
    i32 i;
    if (world == NULL || world->gizmo_blowup_type_count <= 0 || type == NULL) {
        return;
    }
    types = world->gizmo_blowup_types;
    if (type < types) {
        return;
    }
    if (type > types + world->current_level->max_gizmoblowuptypes) {
        return;
    }
    last_allocated_type = types + world->current_level->max_gizmoblowuptypes - 1;
    if (type < last_allocated_type) {
        for (moved_type = type + 1; moved_type <= last_allocated_type; ++moved_type) {
            for (i = 0; i < world->gizmo_blowup_count; ++i) {
                GIZMOBLOWUP *instance = &world->gizmo_blowups[i];
                GIZMOBLOWUPTYPE *assigned = instance->type;
                if (assigned == moved_type) {
                    instance->type = assigned - 1;
                }
            }
        }
    }
    slot = type;
    while (slot != world->gizmo_blowup_types + (world->gizmo_blowup_type_count - 1)) {
        *slot = *(slot + 1);
        ++slot;
    }
    memset(slot, 0, sizeof(*slot));
    --world->gizmo_blowup_type_count;
}
