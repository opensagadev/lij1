// legoapi/gizspecial.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/world/world.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct gizspecial_progress_s { // size 0x40
    u32 active[8];                     // 0x00
    u32 reversed[8];                   // 0x20
} GIZSPECIAL_PROGRESS;

i32 GizSpecial_UsingSpecial(GIZMO **results, void *world_ptr, i32 capacity, const char *name) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    i32 index;
    i32 count = 0;
    GIZSPECIAL_s *special;
    if (world == NULL || world->giz_special_sys->specials == NULL) {
        return 0;
    }
    for (index = 0; index < world->giz_special_sys->count; ++index) {
        if (world->giz_special_sys->specials[index].anim_set != NULL) {
            special = &world->giz_special_sys->specials[index];
            if (NuStrICmp(name, special->name) == 0) {
                results[count++] = GizmoFindByName(world->gizmo_sys, -1, special->name);
                if (count == capacity) {
                    return -1;
                }
            }
        }
    }
    return count;
}

typedef struct GIZSPECIALPROGRESS_s {
    u32 active[8];   // 0x00
    u32 reversed[8]; // 0x20
} GIZSPECIALPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *GizSpecial_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZSPECIALPROGRESS));
}

void GizSpecial_ClearProgress(void *world_ptr, void *progress_ptr) {
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->reversed, 0, sizeof(progress->reversed));
}

void GizSpecial_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    GIZSPECIAL_s *special;
    i32 index;
    i32 word;
    u32 bit;
    if (progress == NULL) {
        return;
    }
    GizSpecial_ClearProgress(world_ptr, progress_ptr);
    if (world == NULL || world->giz_special_sys == NULL || world->giz_special_sys->count == 0) {
        return;
    }
    special = world->giz_special_sys->specials;
    for (index = 0; index < world->giz_special_sys->count; ++index, ++special) {
        word = index / 32;
        bit = 1u << (index & 31);
        if (!special->is_active) {
            progress->active[word] &= ~bit;
        }
        if (special->is_reversed) {
            progress->reversed[word] |= bit;
        }
    }
}

void GizSpecial_Reset(void *world_ptr, void *data, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    GIZSPECIAL_s *special;
    i32 index;
    i32 word;
    u32 bit;
    if (world == NULL || world->giz_special_sys == NULL || world->giz_special_sys->count == 0) {
        return;
    }
    special = world->giz_special_sys->specials;
    for (index = 0; index < world->giz_special_sys->count; ++index, ++special) {
        special->is_reversed = 0;
        special->is_active = 1;
        if (progress != NULL && index < 256) {
            word = index / 32;
            bit = 1u << (index & 31);
            special->is_active = (progress->active[word] & bit) != 0;
            special->is_reversed = (progress->reversed[word] & bit) != 0;
        }
    }
}
