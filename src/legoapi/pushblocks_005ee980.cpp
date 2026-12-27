// legoapi/pushblocks_005ee980.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/actions/movement/pushblocks.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/render/core/terrain.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    static __inline f32 PushblocksFabs(f32 value) {
        f32 result;
        *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
        return result;
    }
}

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

char *GizPush_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL) {
        return gizmo->push_block->name;
    }
    return NULL;
}

i32 PushBlock_IsCompleteUnk005ee9a0(PUSHBLOCK *block, i32 target) {
    if (block != NULL) {
        if (target == 0) {
            if (block->complete != 0) {
                return 1;
            }
            return 0;
        }
        if (block->complete & (1 << target)) {
            return 1;
        }
        return 0;
    }
    return -1;
}

i32 PushBlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    if (block != NULL) {
        if (PushBlock_IsCompleteUnk005ee9a0(block, output) > 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

extern char PushBlock_OutputNameBuf[];

char *NuIToA(i32 value, char *buffer, i32 radix);

char *PushBlock_GetOutputName(GIZMO *gizmo, i32 output) {
    if (output < 0 || output > ((PUSHBLOCK *)gizmo->object)->num_outputs) {
        return NULL;
    }
    if (output == 0) {
        return "Any Complete";
    }
    NuIToA(output, PushBlock_OutputNameBuf, 10);
    NuStrCat(PushBlock_OutputNameBuf, " Complete");
    return PushBlock_OutputNameBuf;
}

i32 PushBlock_GetNumOutputs(GIZMO *gizmo) {
    return ((PUSHBLOCK *)gizmo->object)->num_outputs;
}

typedef struct PUSHBLOCKPROGRESS_s {
    u8 a0[0x10];        // 0x00, complete per block
    u32 f10[1];         // 0x10, visible bits
    u32 f14[1];         // 0x14, b25 bits
    u32 f18[1];         // 0x18, stored bits
    nuvec_s pos[3][16]; // 0x1c, block then its parts
} PUSHBLOCKPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *PushBlocks_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(PUSHBLOCKPROGRESS));
}

void Push_ClearProgress(void *world, void *progress_ptr) {
    PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->f14, 0, sizeof(progress->f14));
        memset(progress->f10, -1, sizeof(progress->f10));
        memset(progress->f18, 0, sizeof(progress->f18));
        memset(progress->pos[0], 0, 0);
        memset(progress->a0, 0, sizeof(progress->a0));
        memset(progress->pos[1], 0, sizeof(progress->pos[1]) * 2);
    }
}

i32 Pushblocks_BoltHitPlat(void *world_ptr, void *blocks_ptr, BOLT *bolt, u8 *) {
    WORLDINFO *world = static_cast<WORLDINFO *>(world_ptr);
    PUSH_BLOCK *block = static_cast<PUSH_BLOCK *>(blocks_ptr);
    if (block != NULL) {
        for (i32 index = 0; index < world->push_block_count; ++index, ++block) {
            if ((block->packed_state_flags & PUSHBLOCK_PUSH_VISIBLE) == 0 || (block->packed_state_flags & PUSHBLOCK_PUSH_ACTIVE) == 0 ||
                (block->packed_state_flags & PUSHBLOCK_PROGRESS_STATE) != 0) {
                continue;
            }
            i32 platform = FindPlatInst(NuSpecialGetInstanceix(&block->special));
            if (platform == -1 || platform != bolt->hit_platform) {
                continue;
            }
            if (bolt->owner != NULL) {
                NUVEC direction;
                NuVecSub(&direction, &bolt->owner->collision_position, block->position);
                if (direction.x == direction.z) {
                    if (direction.x < 0.0f) {
                        direction.x = -(static_cast<f64>(qrand()) * 0.000015259021893143654);
                        direction.z = -(static_cast<f64>(qrand()) * 0.000015259021893143654);
                    } else {
                        direction.x = static_cast<f64>(qrand()) * 0.000015259021893143654;
                        direction.z = static_cast<f64>(qrand()) * 0.000015259021893143654;
                    }
                }
                if (PushblocksFabs(direction.x) > PushblocksFabs(direction.z)) {
                    direction.z = 0.0f;
                } else {
                    direction.x = 0.0f;
                }
                NuVecNorm(&direction, &direction);
                KnockPushBlock(block, &direction);
            }
            return 1;
        }
    }
    return 0;
}
