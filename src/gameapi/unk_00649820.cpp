// gameapi/unk_00649820.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's GizRandom file (saga
// legoapi/gizmos/trigger/gizrandom.cpp, GizRandom_GetMaxGizmos ..
// GizRandom_RegisterGizmo 0x66fd30).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>

typedef struct GIZRANDOM_s {
    char name[0x10];       // 0x00
    i32 output_count;      // 0x10
    i32 output_weights[8]; // 0x14
    i32 selected_output;   // 0x34
    u8 active : 1;         // 0x38
} GIZRANDOM;

typedef struct GIZRANDOMSYS_s {
    GIZRANDOM *randoms; // 0x00
    i32 count;          // 0x04
    i32 capacity;       // 0x08
} GIZRANDOMSYS;

// FUNCTION: LEGOINDY 0x00649820
i32 GizRandom_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->current_level == NULL) {
        return 0;
    }
    return world->current_level->max_gizrandoms;
}

// FUNCTION: LEGOINDY 0x006498b0
char *GizRandom_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZRANDOM *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x006498c0
i32 GizRandom_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
    GIZRANDOM *random = (GIZRANDOM *)gizmo->object;
    if (!random->active) {
        return 0;
    }
    return output_index == random->selected_output;
}

// FUNCTION: LEGOINDY 0x006498e0
char *GizRandom_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return "Random Output";
}

// FUNCTION: LEGOINDY 0x006498f0
i32 GizRandom_GetNumOutputs(GIZMO *gizmo) {
    return ((GIZRANDOM *)gizmo->object)->output_count;
}

// FUNCTION: LEGOINDY 0x00649900
void GizRandom_Activate(GIZMO *gizmo, i32 active) {
    GIZRANDOM *random = (GIZRANDOM *)gizmo->object;
    i32 cumulative = 0;
    if (active != 0) {
        random->active = 1;
        random->selected_output = -1;
        i32 roll = 1 - (i32)((qrand() * (1.0f / 65535.0f)) * -100.0f);
        for (i32 i = 0; i < random->output_count; i++) {
            if (roll >= cumulative && roll <= cumulative + random->output_weights[i]) {
                random->selected_output = i;
                break;
            }
            cumulative += random->output_weights[i];
        }
    } else {
        random->active = 0;
    }
}
