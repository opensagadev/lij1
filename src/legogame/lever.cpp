// legogame/lever.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/object/lever.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

GIZMO_LEVER *Lever_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance) {
    GIZMO_LEVER *nearest = NULL;
    GIZMO_LEVER *lever = world->levers;
    f32 nearest_distance = 1.0e9f;
    i32 index;
    for (index = 0; index < world->nlevers; ++index, ++lever) {
        f32 candidate_distance;
        if (object != NULL) {
            NUVEC target;
            if ((lever->flags & LEVER_FLAG_ENABLED) == 0 || (lever->flags & LEVER_FLAG_VISIBLE) == 0 ||
                (lever->flags & (LEVER_FLAG_INTERACTING | LEVER_FLAG_BEING_PULLED)) != 0 || lever->pull_progress != 0.0f ||
                lever->floor_position.y == 2000000.0f) {
                continue;
            }
            Lever_GetAbsTargetPos(lever, &target);
            candidate_distance = NuVecDistSqr(position, &target, NULL);
        } else {
            candidate_distance = NuVecDistSqr(position, &lever->position, NULL);
        }
        if (candidate_distance < nearest_distance) {
            nearest = lever;
            nearest_distance = candidate_distance;
        }
    }
    if (distance != NULL) {
        *distance = nearest_distance;
    }
    return nearest;
}
