// legoapi/doors.cpp: ported from saga-pc (tools/mapping/port.py).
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

void Door_Reset(void) {
    DoorExitName[0] = '\0';
    Door_Start = 0;
    Door_NextSock = -1;
}

void Doors_Init(WORLDINFO *world) {
    DOOR_s *door;
    i32 index;
    LastDoorPointer = NULL;
    world->start_door = NULL;
    door = world->doors;
    if (door == NULL) {
        return;
    }
    for (index = 0; index < world->door_count; ++index, ++door) {
        f32 distance;
        NuVecAdd(&door->pos, &door->spline->pts[0], &door->spline->pts[1]);
        NuVecAdd(&door->pos, &door->pos, &door->spline->pts[2]);
        NuVecAdd(&door->pos, &door->pos, &door->spline->pts[3]);
        NuVecScale(&door->pos, &door->pos, 0.25f);
        door->radius = NuVecDist(&door->pos, &door->spline->pts[0], NULL);
        distance = NuVecDist(&door->pos, &door->spline->pts[1], NULL);
        if (distance > door->radius) {
            door->radius = distance;
        }
        distance = NuVecDist(&door->pos, &door->spline->pts[2], NULL);
        if (distance > door->radius) {
            door->radius = distance;
        }
        distance = NuVecDist(&door->pos, &door->spline->pts[3], NULL);
        if (distance > door->radius) {
            door->radius = distance;
        }
        door->radius *= 1.01f;
        NuVecSurfaceNormal(&door->normal, &door->spline->pts[0], &door->spline->pts[1], &door->spline->pts[3]);
        door->point0 = door->spline->pts[0];
        door->point1 = door->spline->pts[1];
        door->point3 = door->spline->pts[3];
        NuVecAdd(&door->opposite_midpoint, &door->point1, &door->point3);
        NuVecScale(&door->opposite_midpoint, &door->opposite_midpoint, 0.5f);
        NuVecSub(&door->opposite_midpoint, &door->opposite_midpoint, &door->point0);
        NuVecScale(&door->opposite_midpoint, &door->opposite_midpoint, 2.0f);
        NuVecAdd(&door->opposite_midpoint, &door->opposite_midpoint, &door->point0);
        NuVecSurfaceNormal(&door->normal, &door->point0, &door->point1, &door->point3);
        NuPlnEqn(&door->plane, &door->point0, &door->point1, &door->point3);
        if (world->start_door == NULL && (door->flags & DOOR_FLAG_USE_AS_START) != 0 && door->spline->length >= 6) {
            world->start_door = door;
        }
    }
}

void *Door_FindByName(WORLDINFO *world, char *name) {
    DOOR_s *door = world->doors;
    i32 index;
    if (door != NULL) {
        for (index = 0; index < world->door_count; ++index, ++door) {
            if (NuStrICmp(name, door->name) == 0) {
                return door;
            }
        }
    }
    return NULL;
}

extern WORLDINFO_s *WORLD;

extern i32 Door_UseCutCam;

extern char Door_ExitCameraSplineName[];

extern nuvec_s Door_CutCamPos0;

extern nuvec_s Door_CutCamPos1;

extern f32 Door_CutCamWaitTime;

extern f32 Door_CutCamWait;

extern f32 Door_CutCamBlendTime;

extern i32 Door_CutLookAtPlayers;

void Door_SetCutCam(DOOR_s *door) {
    Door_UseCutCam = 0;
    if (door->camera_spline != 0) {
        Door_UseCutCam = 1;
        Door_CutCamPos0 = door->camera_spline->pts[0];
        Door_CutCamPos1 = door->camera_spline->pts[1];
    } else {
        if (door->camera_spline_name[0] == '\0' || door->level == WORLD->level_idx) {
            return;
        }
        Door_UseCutCam = 1;
        NuStrCpy(Door_ExitCameraSplineName, door->camera_spline_name);
    }
    Door_CutCamWait = Door_CutCamWaitTime = door->camera_wait;
    Door_CutCamBlendTime = door->camera_blend_time;
    Door_CutLookAtPlayers = door->flags & 2;
}

char DoorExitName[64] = {0};
i32 Door_Start = 0;
void *LastDoorPointer = 0;
i32 Door_NextSock = -1;
