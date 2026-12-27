// legoapi/doors_005f6ed0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/players.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern WORLDINFO_s *WORLD;

i32 StartDoorPositions(void) {
    DOOR_s *door;
    i32 index;
    i32 player;
    Door_Start = 0;
    if (DoorExitName[0] != '\0') {
        door = WORLD->doors;
        if (door != NULL) {
            for (index = 0; index < WORLD->door_count; ++index, ++door) {
                if (door->spline != NULL && NuStrICmp(door->name, DoorExitName) == 0) {
                    for (player = 0; player < 8; ++player) {
                        i32 point = player * 2 + 4;
                        if (door->spline->length > point + 1) {
                            NUVEC direction;
                            PlayerStart[player].position = &door->spline->pts[point];
                            NuVecSub(&direction, &door->spline->pts[point + 1], PlayerStart[player].position);
                            PlayerStart[player].angle = NuAtan2D(direction.x, direction.z);
                        } else {
                            /* A spline too short for the first start reads PlayerStart[-1], the
                               PlayerList words before PlayerStart. */
                            PlayerStart[player].position = PlayerStart[player - 1].position;
                            PlayerStart[player].angle = PlayerStart[player - 1].angle;
                        }
                    }
                    Door_Start = 1;
                    return 1;
                }
            }
        }
        DoorExitName[0] = '\0';
    }
    return 0;
}

void *Door_FindByIndex(WORLDINFO *world, i32 area, i32 level, NUVEC *position) {
    DOOR_s *door = world->doors;
    DOOR_s *nearest;
    f32 nearest_distance;
    f32 distance;
    i32 index;
    if (door == NULL) {
        return NULL;
    }
    nearest_distance = 1000000.0f;
    nearest = NULL;
    for (index = 0; index < world->door_count; ++index, ++door) {
        if ((door->flags & DOOR_FLAG_DO_NOT_USE) == 0 && door->level != -1) {
            if (level != -1 && door->level == level) {
                if (position == NULL) {
                    return door;
                }
            } else if (area != -1 && LDataList[door->level].area_index == area) {
                if (position == NULL) {
                    return door;
                }
            } else {
                continue;
            }
            distance = NuVecDistSqr(position, &door->pos, NULL);
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest = door;
            }
        }
    }
    return nearest;
}

extern char DoorExitName[64];
extern i32 Door_Start;
