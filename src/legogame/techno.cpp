// legogame/techno.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/props/objects/techno.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

TECHNO *Technos_FindControllingTechno(GAMEOBJECT *object) {
    TECHNO *techno;
    i32 i;
    i32 count;
    if (object == NULL) {
        return NULL;
    }
    count = WORLD->techno_count;
    for (i = 0; i < count; ++i) {
        techno = &WORLD->technos[i];
        if (techno->target_mode == TECHNO_TARGET_CHARACTER && techno->controlled_object == object) {
            return techno;
        }
    }
    return NULL;
}

extern "C" TECHNO *Techno_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance) {
    TECHNO *nearest = NULL;
    TECHNO *techno = world->technos;
    f32 nearest_distance = 1000000000.0f;
    f32 candidate_distance;
    i32 index;
    for (index = 0; index < world->techno_count; ++index, ++techno) {
        if (object != NULL) {
            if (!techno->visible || !techno->active || techno->ground_position.y == 2000000.0f) {
                continue;
            }
            candidate_distance = NuVecDistSqr(position, &techno->ground_position, NULL);
        } else {
            candidate_distance = NuVecDistSqr(position, &techno->position, NULL);
        }
        if (candidate_distance < nearest_distance) {
            nearest_distance = candidate_distance;
            nearest = techno;
        }
    }
    if (distance != NULL) {
        *distance = nearest_distance;
    }
    return nearest;
}
