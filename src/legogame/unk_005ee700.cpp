// legogame/unk_005ee700.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include <stdlib.h>

// The rest of this TU is the Mac's PushBlocks file (.. PushBlocks
// RegisterGizmo 0x60c5d0); callbacks named by their RegisterGizmo slot.

#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct PUSHBOUNDS {
    nuvec_s min;
    nuvec_s max;
};

typedef struct PUSHBLOCK_s {
    f32 ground_offset;  // 0x00
    f32 ground_height;  // 0x04
    f32 snap_timer;     // 0x08
    f32 settled_height; // 0x0c
    i8 terrain_info[4]; // 0x10

    union {
        i8 bytes[4];
        u32 word;
    } extra_terrain_info; // 0x14

    u32 previous_extra_terrain_info;               // 0x18
    struct PUSHBLOCK_s *supporting_block;          // 0x1c
    struct PUSHBLOCK_s *previous_supporting_block; // 0x20
    nuhspecial_s special;                          // 0x24
    void *pushing_object;                          // 0x30
    i32 platform_id;                               // 0x34
    u8 pad38[0x40 - 0x38];
    f32 f40;                 // 0x40
    char name[0x10];         // 0x44
    nuvec_s *snap_positions; // 0x54
    nuvec_s *position;       // 0x58
    nuhspecial_s parts[1];   // 0x5c, num_parts of them
    u8 pad68[0x74 - 0x68];
    nuvec_s origins[2];      // 0x74
    nuvec_s snap_origins[2]; // 0x8c, where the parts were when a snap began
    nuvec_s velocity;        // 0xa4
    nuvec_s target_velocity; // 0xb0
    nuvec_s snap_origin;     // 0xbc
    PUSHBOUNDS bounds;       // 0xc8
    f32 fe0;                 // 0xe0

    union {
        u32 flags; // 0xe4

        struct {
            u32 b0 : 1; // 0xe4 bit 0, pushed this frame
            u32 b1 : 1; // pushed last frame
            u32 b2 : 1;
            u32 b3 : 1; // falling
            u32 b4 : 1;
            u32 b5 : 1;
            u32 b6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;         // snapping
            u32 b10 : 1;        // back to snap_origin
            u32 b11 : 1;        // landed
            u32 anim_count : 3; // 0xe4 bits 12-14
            u32 snap_index : 3; // 0xe4 bits 15-17
            u32 visible : 1;    // 0xe4 bit 18
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
            u32 b23 : 1;
            u32 active : 1; // 0xe4 bit 24
            u32 b25 : 1;
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        };
    };

    u32 c0 : 1; // 0xe8
    u32 c1 : 1;
    u32 c2 : 1;
    u32 c3 : 1;
    u8 complete;    // 0xec, bit n = target n reached
    u8 num_parts;   // 0xed
    u8 num_outputs; // 0xee
    u8 padef[0xf4 - 0xef];
} PUSHBLOCK;

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

void PushBlocks_ResetUnk005ebb30(void *world, void *progress);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

struct NearBoxEnt {
    char pad0[0x58];
    f32 *p58;
    char pad5c[0x88];
    u32 flagse4;
    char pade8[0xc];
};

struct NearBoxWorld {
    char pad0[0x47d0];
    NearBoxEnt *ents;
    i32 count;
};

NearBoxEnt *NearestPushBlock(NearBoxWorld *world, nuvec_s *position, f32 range) {
    if (world == NULL || position == NULL) {
        return NULL;
    }
    nuvec_s maximum;
    nuvec_s minimum;
    minimum.x = position->x - range;
    minimum.y = position->y - range;
    minimum.z = position->z - range;
    maximum.x = position->x + range;
    maximum.y = position->y + range;
    maximum.z = position->z + range;
    NearBoxEnt *nearest = NULL;
    f32 nearest_distance = 1e9f;
    NearBoxEnt *block = world->ents;
    for (i32 index = 0; index < world->count; ++index, ++block) {
        if ((block->flagse4 & 0x40000) == 0 || (block->flagse4 & 0x1000000) == 0 || (block->flagse4 & 0x100) != 0) {
            continue;
        }
        nuvec_s *candidate = (nuvec_s *)block->p58;
        if (candidate->x < minimum.x || candidate->x > maximum.x || candidate->z < minimum.z || candidate->z > maximum.z ||
            candidate->y < minimum.y || candidate->y > maximum.y) {
            continue;
        }
        f32 distance = NuVecDistSqr(position, candidate, NULL);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest = block;
        }
    }
    return nearest;
}

extern i16 g_unk00934a20;
extern GameObject_s *Player[8];

i32 FUN_005ee700(void) {
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    if (g_unk00934a20 == -1) {
        return 0;
    }
    for (i32 index = 0; index < 8; ++index) {
        if (Player[index] != NULL && (Player[index]->b1fc & 0x80) && ((void **)Player[index]->p50->p0c)[g_unk00934a20] != NULL &&
            NearestPushBlock((NearBoxWorld *)WORLD, &Player[index]->v80, 2.0f) != NULL) {
            return 1;
        }
    }
    return 0;
}

void PushBlocks_Reset(void *world, void *unused, void *progress) {
    PushBlocks_ResetUnk005ebb30(world, progress);
}

void PushBlock_SetVisibility(GIZMO *gizmo, i32 visible) {
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    block->visible = visible != 0;
    NuSpecialSetVisibility(&block->special, visible);
    for (i32 i = 0; i < block->num_parts; i++) {
        NuSpecialSetVisibility(&block->parts[i], block->visible);
    }
}

i32 PushBlocks_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_pushblocks;
    }
    return 0;
}
