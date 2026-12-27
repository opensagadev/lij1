// gameapi/unk_005a7ef0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"

// The rest of this TU is the Mac's GizObstacle file (GizObstacles_Load 0x5b6d60
// .. GizObstacles_RegisterGizmo 0x5b9cd0); callbacks named by their
// RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

i32 GameAnimSet_Stop(GAMEANIMSET_s *parts);

extern "C" i16 EdFileReadShort(void);

// FUNCTION: LEGOINDY 0x005a7ef0
void Gizobstacle_ReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u16 fallback;
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        fallback = 0;
        data = &fallback;
    }
    if (version > 7) {
        data[0] = EdFileReadShort();
    } else if (object->flags20 & 2) {
        data[0] |= 1;
    }
}

// FUNCTION: LEGOINDY 0x005a84e0
nuvec_s *GizmoObstacle_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZOBSTACLE *)gizmo->object)->position;
    }
    return NULL;
}

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *pos, f32 *radius, f32 *a, i32 b, i32 c, i32 d);

// from lb1 gameapi/unk_005a7ef0.cpp
// FUNCTION: LEGOINDY 0x005a8500
static void GizObstacle_Unk005a8500(GIZOBSTACLE *obstacle, i32 mode) {
    obstacle->v28 = obstacle->position;
    obstacle->f6c = 1.0f;
    GameAnimSet_GetCentreAndRadius(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0, mode, 1, 1);
}

void Unk_InlineUser_005a8500(GIZOBSTACLE *obstacle, i32 mode) {
    GizObstacle_Unk005a8500(obstacle, mode);
}

// FUNCTION: LEGOINDY 0x005a8800
void GizObstacle_Stop(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL) {
        GameAnimSet_Stop(obstacle->parts);
    }
}

void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);

// FUNCTION: LEGOINDY 0x005a9350
void Unk_005a9350(void) {
}

// FUNCTION: LEGOINDY 0x005a9360
void Unk_005a9360(void) {
}

// FUNCTION: LEGOINDY 0x005a9370
void GizObstacle_ShakeUnk005a9370(void) {
    GameCam_NewShake(g_unk00933024, 1.0f, 1.0f, 1.0f);
}

// FUNCTION: LEGOINDY 0x005a9ab0
i32 GizObstacles_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_obstacles;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005a9b30
char *GizmoObstacle_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZOBSTACLE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x005a9c80
char *GizmoObstacle_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
        case 2:
            return "Proximity";
        case 3:
            return "AtStart";
        case 4:
            return "PlayingForward";
        case 5:
            return "Destroyed";
        case 6:
            return "WithinActiveFrames";
    }
    return NULL;
}
