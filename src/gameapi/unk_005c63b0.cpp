// gameapi/unk_005c63b0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include <stdlib.h>

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s {     // size 0x20
    NUVEC normal;                 // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

i32 ClimbType_Allowed(void *obj, u32 type);

// how hard the surface pulls: GOG's is a third of Steam's
#define UNKlb1x005E4080_PULL 3.0f

void ClimbObject_FindNormal(CLIMB_SLOT *object);

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

extern ClimbType_s ClimbTypes[32];

void ClimbObject_FindNormal(char *p);

extern i32 (*ClimbCheckFn)(void *obj);

i32 ClimbType_Allowed(void *obj, u32 type) {
    if (type <= 0x1f && (ClimbTypes[type].flags & 0x10000)) {
        if (type == 5) {
            if (ClimbCheckFn == NULL) {
                return 0;
            }
            if (ClimbCheckFn(obj) == 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
