// legoapi/gizmoblowups.cpp: ported from saga-pc (tools/mapping/port.py).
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

GIZMOBLOWUP *GizmoBlowUp_FindFromPlatID(WORLDINFO *world, i32 platform) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    i32 index;
    if (blowup) {
        for (index = 0; index < world->gizmo_blowup_count; ++index, ++blowup) {
            if (blowup->platform_id == platform) {
                return blowup;
            }
        }
    }
    return NULL;
}

GIZMOBLOWUP *GizmoBlowUp_FindByName(WORLDINFO *world, char *name) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    i32 index;
    if (blowup) {
        for (index = 0; index < world->gizmo_blowup_count; ++index, ++blowup) {
            if (!NuStrICmp(blowup->name, name)) {
                return blowup;
            }
        }
    }
    return NULL;
}

void GizmoBlowupVisibilityOverrides(WORLDINFO *world) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    GIZMOBLOWUPTYPE *type;
    i32 index;
    for (index = 0; index < world->gizmo_blowup_count; ++index, ++blowup) {
        if ((blowup->type->animation_flags & GIZMOBLOWUPTYPE_AT_SPECIAL) && !(blowup->draw_flags & BLOWUP_OPTION_SPECIAL_ANIMATION)) {
            NuSpecialSetVisibility(&blowup->type->animated_special, 0);
        }
    }
    for (index = 0; index < world->gizmo_blowup_type_count; ++index) {
        type = &world->gizmo_blowup_types[index];
        if (NuSpecialExistsFn(&type->decal_special)) {
            NuSpecialSetVisibility(&type->decal_special, 0);
        }
    }
}

extern "C" char *GizmoBlowupTypeGetNameFromIndex(WORLDINFO *world, i32 index) {
    GIZMOBLOWUPTYPE *type;
    if (world == NULL || index == -1 || index > world->gizmo_blowup_type_count) {
        return NULL;
    }
    type = &world->gizmo_blowup_types[index];
    return NuStrLen(type->name) != 0 ? type->name : NULL;
}

void GizmoBlowupResetNameTable(void) {
    memset(GizmoBlowupNameTable, 0, sizeof(GizmoBlowupNameTable));
    GizmoBlowupNameCount = 0;
}

i32 GizmoBlowupGetNameTableId(char *name) {
    i32 i;
    for (i = 0; i < GizmoBlowupNameCount; ++i) {
        if (!NuStrICmp(GizmoBlowupNameTable[i], name)) {
            return i;
        }
    }
    if (GizmoBlowupNameCount < 32) {
        NuStrNCpy(GizmoBlowupNameTable[GizmoBlowupNameCount], name, sizeof(GizmoBlowupNameTable[GizmoBlowupNameCount]));
        GizmoBlowupNameCount++;
        return GizmoBlowupNameCount - 1;
    }
    return -1;
}

i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO *world, i32 id) {
    char *name;
    GIZMOBLOWUPTYPE *type;
    i32 i;
    if (id >= 0 && id < GizmoBlowupNameCount && (name = GizmoBlowupNameTable[id]) != NULL) {
        type = world->gizmo_blowup_types;
        for (i = 0; i < world->gizmo_blowup_type_count; ++i, ++type) {
            if (!NuStrICmp(type->name, name)) {
                return i;
            }
        }
    }
    return -1;
}

GIZMOBLOWUP *FindNearestGizmoBlowUp(WORLDINFO *world, NUVEC *position, f32 max_distance_squared) {
    GIZMOBLOWUP *nearest;
    f32 nearest_distance;
    i32 index;
    i32 count;
    if (world == NULL) {
        return NULL;
    }
    count = world->gizmo_blowup_count;
    if (count <= 0) {
        return NULL;
    }
    if (position == NULL) {
        return NULL;
    }
    nearest_distance = max_distance_squared;
    nearest = NULL;
    for (index = 0; index < count; ++index) {
        GIZMOBLOWUP *blowup = &world->gizmo_blowups[index];
        if ((blowup->status_flags & BLOWUP_STATUS_ACTIVE) != 0 && (blowup->status_flags & BLOWUP_STATUS_BLOWN_UP) == 0 &&
            (blowup->status_flags & BLOWUP_STATUS_VISIBLE) != 0) {
            f32 dx = blowup->position.x - position->x;
            f32 dy = blowup->position.y - position->y;
            f32 dz = blowup->position.z - position->z;
            f32 distance = dx * dx + dy * dy + dz * dz;
            if (distance < max_distance_squared && distance < nearest_distance) {
                nearest_distance = distance;
                nearest = blowup;
            }
        }
    }
    return nearest;
}

i32 GizmoBlowupNameCount = 0;
char GizmoBlowupNameTable[32][32] = {0};
