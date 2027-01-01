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
    } extra_terrain_info;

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
        u32 flags;

        struct {
            u32 b0 : 1;
            u32 b1 : 1;
            u32 b2 : 1;
            u32 b3 : 1;
            u32 b4 : 1;
            u32 b5 : 1;
            u32 b6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;
            u32 b10 : 1;
            u32 b11 : 1;
            u32 anim_count : 3;
            u32 snap_index : 3;
            u32 visible : 1;
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
            u32 b23 : 1;
            u32 active : 1;
            u32 b25 : 1;
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        };
    };

    u32 c0 : 1;
    u32 c1 : 1;
    u32 c2 : 1;
    u32 c3 : 1;
    u8 complete;    // 0xec, bit n = target n reached
    u8 num_parts;   // 0xed
    u8 num_outputs; // 0xee
    u8 padef[0xf0 - 0xef];
} PUSHBLOCK;

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

void PushBlocks_ResetUnk005ebb30(void *world, void *progress);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

struct NearBoxEnt {
    u8 pad0[0x58 - 0x0];
    f32 *p58;
    u8 pad5c[0xe4 - 0x5c];
    u32 flagse4;
    u8 pade8[0xf0 - 0xe8];
};

struct NearBoxWorld {
    u8 pad0[0x479c - 0x0];
    NearBoxEnt *ents;
    i32 count;
};

extern "C" NearBoxEnt *NearestPushBlock(NearBoxWorld *world, nuvec_s *position, f32 range);

extern i16 g_unk00934a20;
extern "C" GameObject_s *Player[8];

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

void *PushBlocks_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->pushblocks = NULL;
    world->pushblock_count = 0;
    if (world->current_level->max_pushblocks > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->pushblocks = (PUSHBLOCK *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_pushblocks * sizeof(PUSHBLOCK);
    }
    return world->pushblocks;
}

void PushBlocks_Reset(void *world, void *unused, void *progress) {
    PushBlocks_ResetUnk005ebb30(world, progress);
}

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

// from lb1 legogame/unk_00608b00.cpp
void PushBlock_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    block->active = active != 0;
    if (active) {
        WORLDINFO_s *world = WORLD;
        i32 i;
        for (i = 0; i < world->pushblock_count; i++) {
            if (block == &world->pushblocks[i]) {
                break;
            }
        }
        if (i < world->pushblock_count) {
            PushBlock_ActivateUnk005eba40(world, block, i);
        }
        block->visible = 1;
    }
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

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void PushBlocks_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->pushblock_count; i++) {
        if (NuStrLen(world->pushblocks[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->pushblocks[i]);
        }
    }
}
