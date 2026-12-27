// legoapi/surfaces.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/world/levels/levels.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 SetObjOnSurface(GAMEOBJECT *object, i32 mode) {
    f32 y;
    i32 placed;

    placed = 0;
    if (object->floor_height != GameObjectNearFloorNoFloorHeight &&
        (WorldInfo_CurrentlyActive()->current_level->flags & LEVEL_IN_SPACE) == 0) {
        if (mode == 2) {
            y = (f64)object->collision_min.y - (f64)object->character_bottom * object->origin_scale + 0.10000000149011612;
            object->position.y = y;
            object->initial_position.y = y;
            object->collision_position.y = y;
        }
        if (mode == 0 || !((f64)object->position.y + (f64)object->character_bottom * object->origin_scale >
                           (f64)object->floor_height + 0.10000000149011612)) {
            y = (f64)object->floor_height - (f64)object->character_bottom * object->origin_scale + 0.10000000149011612;
            object->position.y = y;
            object->initial_position.y = y;
            object->collision_position.y = y;
            placed = 1;
        }
        object->velocity.y = -1.0f;
    }
    return placed;
}

i32 Conveyor_AdjustSpeed(NUVEC *velocity) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    if (world != NULL && world->belt_active != 0) {
        velocity->x += world->current_level->conveyor_x_speed;
        velocity->z += world->current_level->conveyor_z_speed;
    }
    return 0;
}

i32 UnderWater(GAMEOBJECT *object) {
    return (object->ground_layer == 1 || object->ground_layer == 9) && object->collision_position.y <= object->water_height;
}

i32 IntersectWater(GAMEOBJECT *object) {
    if (object->ground_layer != 1 && object->ground_layer != 9) {
        return 0;
    }
    if (object->collision_max.y < object->water_height) {
        return 0;
    }
    if (object->collision_min.y > object->water_height) {
        return 0;
    }
    return 1;
}
