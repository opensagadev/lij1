// legoapi/pushblocks.cpp: ported from saga-pc.
#include "lb1/nu2api/numath/nutrig_unk.h"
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
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    f32 g_unk0093609c = 10.0f;
    f32 g_unk009360a4 = -0.001f;
    f32 g_unk009360a8 = -0.006f;
}

static f32 PushBlockGapEpsilon = 0.00999999978f;
char *g_unk00935fc8[2] = {"Snap Radius", "Radius = "};
i32 g_unk00935fd0[2] = {-1, -1};

extern "C" {
    static __inline f32 PushblocksFabs(f32 value) {
        f32 result;
        *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
        return result;
    }
}

extern "C" PUSH_BLOCK *NearestFacingPushBlock(WORLDINFO *world, GAMEOBJECT *object, float range) {
    WORLDINFO *push_world = world;
    if (push_world == NULL || push_world->push_blocks == NULL || push_world->push_block_count == 0 || LEGOCONTEXT_PUSH == -1 ||
        object->player.character_context != LEGOCONTEXT_PUSH) {
        return NULL;
    }
    f32 max_y = object->upper_position.y;
    u16 facing = object->movement_facing_angle;
    f32 min_y = object->lower_position.y;
    f32 adjust = max_y - min_y;
    adjust *= 0.25;
    max_y -= adjust;
    min_y += adjust;
    i32 mode;
    PUSH_BLOCK *nearest = NULL;
    if (facing == 0 || facing > 0x10000 - PushBlockFacingTolerance || (facing > 0 && facing < PushBlockFacingTolerance)) {
        mode = 2;
    } else if (facing == 0x4000 || (facing > 0x4000 - PushBlockFacingTolerance && facing < 0x4000 + PushBlockFacingTolerance)) {
        mode = 0;
    } else if (facing == 0x8000 || (facing > 0x8000 - PushBlockFacingTolerance && facing < 0x8000 + PushBlockFacingTolerance)) {
        mode = 3;
    } else if (facing == 0xc000 || (facing > 0xc000 - PushBlockFacingTolerance && facing < 0xc000 + PushBlockFacingTolerance)) {
        mode = 1;
    } else {
        return NULL;
    }
    f32 nearest_dist = 1000000000.0f;
    nearest = NULL;
    f32 gap = 0.0f;
    for (i32 i = 0; i < push_world->push_block_count; ++i) {
        PUSH_BLOCK *block = &push_world->push_blocks[i];
        if (NuSpecialExistsFn(&block->special) != 0) {
            if (NuSpecialGetOnScreenFn(&block->special) == 0) {
                continue;
            }
            if (NuSpecialGetVisibilityFn(&block->special) == 0) {
                continue;
            }
        }
        if ((block->packed_state_flags & 0x6000100) != 0) {
            continue;
        }
        NUVEC bmin = block->bounds_min;
        NUVEC bmax = block->bounds_max;
        f32 top = block->position->y + PushblocksFabs(bmax.y);
        f32 bottom = block->position->y - PushblocksFabs(bmin.y);
        if (top > max_y && bottom > max_y) {
            continue;
        }
        if (min_y > top && min_y > bottom) {
            continue;
        }
        NUVEC pos = *block->position;
        f32 dx = pos.x - object->collision_position.x;
        NUVEC delta;
        delta.x = dx;
        delta.y = pos.y - object->collision_position.y;
        f32 dz = pos.z - object->collision_position.z;
        delta.z = dz;
        switch (mode) {
            case 0: {
                f32 bound;
                gap = delta.x - PushblocksFabs(bmin.x);
                bound = bmin.z + pos.z - PushBlockGapEpsilon;
                if (object->collision_position.z <= bound) {
                    continue;
                }
                bound = pos.z + bmax.z - PushBlockGapEpsilon;
                if (object->collision_position.z >= bound) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_Z_AXIS_ONLY) != 0) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_X_AXIS_ONLY) != 0 &&
                    (block->packed_state_flags & PUSHBLOCK_NO_POSITIVE_PUSH) != 0) {
                    continue;
                }
                break;
            }
            case 1: {
                f32 bound;
                gap = PushblocksFabs(delta.x) - bmax.x;
                bound = bmax.z + pos.z - PushBlockGapEpsilon;
                if (object->collision_position.z >= bound) {
                    continue;
                }
                bound = pos.z + bmin.z - PushBlockGapEpsilon;
                if (object->collision_position.z <= bound) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_Z_AXIS_ONLY) != 0) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_X_AXIS_ONLY) != 0 &&
                    (block->packed_state_flags & PUSHBLOCK_NO_NEGATIVE_PUSH) != 0) {
                    continue;
                }
                break;
            }
            case 2: {
                f32 bound;
                gap = delta.z - PushblocksFabs(bmin.z);
                bound = bmax.x + pos.x - PushBlockGapEpsilon;
                if (object->collision_position.x >= bound) {
                    continue;
                }
                bound = pos.x + bmin.x - PushBlockGapEpsilon;
                if (object->collision_position.x <= bound) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_X_AXIS_ONLY) != 0) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_Z_AXIS_ONLY) != 0 &&
                    (block->packed_state_flags & PUSHBLOCK_NO_POSITIVE_PUSH) != 0) {
                    continue;
                }
                break;
            }
            case 3: {
                f32 bound;
                gap = PushblocksFabs(delta.z) - bmax.z;
                bound = bmin.x + pos.x - PushBlockGapEpsilon;
                if (object->collision_position.x <= bound) {
                    continue;
                }
                bound = pos.x + bmax.x - PushBlockGapEpsilon;
                if (object->collision_position.x >= bound) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_X_AXIS_ONLY) != 0) {
                    continue;
                }
                if ((block->packed_state_flags & PUSHBLOCK_Z_AXIS_ONLY) != 0 &&
                    (block->packed_state_flags & PUSHBLOCK_NO_NEGATIVE_PUSH) != 0) {
                    continue;
                }
                break;
            }
        }
        if (gap > (object->bounds_radius + PushBlockGapEpsilon) * 2.0f) {
            continue;
        }
        u16 yaw = NuAtan2D(dx, dz);
        NuVecRotateY(&delta, &delta, 0x4000 - yaw);
        u16 pitch = NuAtan2D(delta.x, delta.y);
        i32 pitch_diff = 0x4000 - pitch;
        u16 pitch_abs = (u16)abs(pitch_diff);
        i32 yaw_diff = (i16)(yaw - object->movement_facing_angle);
        u16 yaw_abs = (u16)abs(yaw_diff);
        if (yaw_abs > 0x2000) {
            continue;
        }
        if (pitch_abs > 0x4000) {
            continue;
        }
        gap = dx * dx + dz * dz;
        if (gap < range && gap < nearest_dist) {
            nearest_dist = gap;
            nearest = block;
        }
    }
    return nearest;
}

struct Unk609660Src {
    u8 gap0[0x9c5 - 0x0];
    char b9c5;
};

struct Unk609660Obj {
    char pad0[0x30];
    void *p30;
    char pad1[0xe4 - 0x34];
    u32 flags;
};

struct Unk608fc0Obj {
    u8 gap0[0x5a - 0x0];
    u16 facing;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s collision;
    u8 gap8c[0x194 - 0x8c];
    f32 upper_y;
    u8 gap198[0x1a0 - 0x198];
    f32 lower_y;
    u8 gap1a4[0x1dc - 0x1a4];
    f32 radius;
    u8 gap1e0[0x9c5 - 0x1e0];
    char context;
};

extern "C" PUSH_BLOCK *NearestFacingPushBlock(WORLDINFO *world, GAMEOBJECT *object, float range);

// from lb1 legogame/unk_00608b00.cpp
i32 FUN_005ec460(Unk609660Src *src) {
    Unk609660Obj *o = ((Unk609660Obj * (*)(WORLDINFO_s * world, Unk608fc0Obj * object, f32 range))
                           NearestFacingPushBlock)(WORLD, (Unk608fc0Obj *)src, 2.0f);
    if (o != 0) {
        u32 f = o->flags;
        if ((f & 0x1000000) != 0) {
            o->flags = f | 1;
            o->p30 = src;
            AlertSurroundingCreatures((gameobject_s *)src, (nuvec_s *)((char *)src + 0x80));
            return 1;
        }
    } else {
        src->b9c5 = (char)0xff;
    }
    return 0;
}

extern "C" {
    static f32 PushBlockOverlapShrink = 0.0f;

    PUSH_BLOCK *BlockInBlock(WORLDINFO *opaque_world, PUSH_BLOCK *opaque_block, i32 excluded, PUSH_BLOCK **support) {
        WORLDINFO *world = opaque_world;
        PUSH_BLOCK *block = opaque_block;
        NUVEC *position = block->position;
        i32 i;
        if (support != NULL) {
            *support = NULL;
        }
        for (i = 0; i < world->push_block_count; ++i) {
            PUSH_BLOCK *other;
            NUVEC *other_position;
            NUVEC offset;
            NUVEC minimum;
            NUVEC maximum;
            i32 overlap_x;
            i32 overlap_y;
            i32 overlap_z;
            f32 shrink;
            f32 epsilon;
            if (i == excluded) {
                continue;
            }
            other = &world->push_blocks[i];
            if ((other->packed_state_flags & PUSHBLOCK_PROGRESS_STATE) != 0) {
                continue;
            }
            if (NuSpecialGetVisibilityFn(&other->special) == 0) {
                continue;
            }
            other_position = other->position;
            offset = *position;
            offset.x -= other_position->x;
            offset.y -= other_position->y;
            offset.z -= other_position->z;
            minimum = other->bounds_min;
            maximum = other->bounds_max;
            minimum.x -= block->bounds_max.x;
            minimum.y -= block->bounds_max.y;
            minimum.z -= block->bounds_max.z;
            maximum.x -= block->bounds_min.x;
            maximum.y -= block->bounds_min.y;
            maximum.z -= block->bounds_min.z;
            shrink = PushBlockOverlapShrink;
            if (shrink > 0.0f) {
                minimum.x += shrink;
                minimum.y += shrink;
                minimum.z += shrink;
                maximum.x -= shrink;
                maximum.y -= shrink;
                maximum.z -= shrink;
            }
            epsilon = PushBlockGapEpsilon;
            overlap_x = offset.x > minimum.x + epsilon && offset.x < maximum.x - epsilon;
            overlap_y = offset.y > minimum.y && offset.y < maximum.y;
            overlap_z = offset.z > minimum.z + epsilon && offset.z < maximum.z - epsilon;
            if (support != NULL && overlap_x && overlap_z) {
                f32 gap = offset.y - maximum.y;
                if (gap > 0.0f) {
                    if (*support != NULL) {
                        PUSH_BLOCK *previous = *support;
                        f32 previous_gap;
                        offset = *position;
                        offset.y -= previous->position->y;
                        maximum = previous->bounds_max;
                        maximum.y -= block->bounds_min.y;
                        if (shrink > 0.0f) {
                            maximum.y -= shrink;
                        }
                        previous_gap = offset.y - maximum.y;
                        if (previous_gap > gap) {
                            other->supporting_block = previous;
                            *support = other;
                        }
                    } else {
                        *support = other;
                    }
                }
            }
            if (overlap_x && overlap_y && overlap_z) {
                return other;
            }
        }
        return NULL;
    }

    void MoveBlocksOverBlock(WORLDINFO *opaque_world, PUSH_BLOCK *opaque_block, i32 excluded, NUVEC *delta) {
        WORLDINFO *world = opaque_world;
        PUSH_BLOCK *block = opaque_block;
        NUVEC *position;
        NUVEC box_min;
        NUVEC box_max;
        i32 index;
        if ((block->packed_state_flags & 0x400u) != 0) {
            return;
        }
        position = block->position;
        box_min = block->bounds_min;
        box_max = block->bounds_max;
        box_min.x = position->x + box_min.x;
        box_min.y += position->y;
        box_min.z = position->z + box_min.z;
        box_max.x = position->x + box_max.x;
        box_max.y += position->y;
        box_max.z = position->z + box_max.z;
        for (index = 0; index < world->push_block_count; ++index) {
            PUSH_BLOCK *other;
            NUVEC *other_position;
            NUVEC other_min;
            NUVEC other_max;
            NUVEC test_min;
            NUVEC test_max;
            if (index == excluded) {
                continue;
            }
            other = &world->push_blocks[index];
            if ((other->packed_state_flags & 0x04000000u) != 0 || (other->packed_state_flags & PUSHBLOCK_PUSH_VISIBLE) == 0) {
                continue;
            }
            other_position = other->position;
            if (other_position->y <= position->y) {
                continue;
            }
            other_min = other->bounds_min;
            other_max = other->bounds_max;
            test_min = box_min;
            test_max = box_max;
            test_min.x -= other_max.x;
            test_min.z -= other_max.z;
            test_max.x -= other_min.x;
            test_max.z -= other_min.z;
            if (PushBlockGapEpsilon > 0.0f) {
                test_min.x = PushBlockGapEpsilon + test_min.x;
                test_min.z += PushBlockGapEpsilon;
                test_max.x = test_max.x - PushBlockGapEpsilon;
                test_max.z = test_max.z - PushBlockGapEpsilon;
            }
            if (!(other_position->x >= test_min.x) || !(other_position->x <= test_max.x) || !(other_position->z >= test_min.z) ||
                !(other_position->z <= test_max.z)) {
                continue;
            }
            other->snap_origin = *other_position;
            other_position->x += delta->x;
            other_position->y -= delta->y;
            other->ground_offset -= delta->y;
            other_position->z = delta->z + other_position->z;
            other->packed_state_flags |= 4u;
            if (BlockInBlock(opaque_world, other, index, &other->supporting_block) != NULL) {
                other->packed_state_flags |= 0x400u;
            }
            NuSpecialUpdate(&other->special);
        }
    }

    struct PUSHBOUNDS {
        nuvec_s min;
        nuvec_s max;
    };

    typedef struct PUSHBLOCK_s {
        f32 ground_offset;
        f32 ground_height;
        f32 snap_timer;
        f32 settled_height;
        i8 terrain_info[4];

        union {
            i8 bytes[4];
            u32 word;
        } extra_terrain_info;

        u32 previous_extra_terrain_info;
        struct PUSHBLOCK_s *supporting_block;
        struct PUSHBLOCK_s *previous_supporting_block;
        nuhspecial_s special;
        void *pushing_object;
        i32 platform_id;
        u8 gap38[0x40 - 0x38];
        f32 f40;
        char name[0x10];
        nuvec_s *snap_positions;
        nuvec_s *position;
        nuhspecial_s parts[1];
        u8 gap68[0x74 - 0x68];
        nuvec_s origins[2];
        nuvec_s snap_origins[2];
        nuvec_s velocity;
        nuvec_s target_velocity;
        nuvec_s snap_origin;
        PUSHBOUNDS bounds;
        f32 fe0;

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
        u8 complete;
        u8 num_parts;
        u8 num_outputs;
        u8 gapef[0xf0 - 0xef];
    } PUSHBLOCK;

    extern f32 g_unk00936098;
    extern f32 g_unk00936094;
    void NewRumble(nupad_s *pad, f32 strength, i32 frames);

    struct Unk609cc0Pad {
        void *pad0;
    };

    struct Unk609cc0Pl {
        u8 gap0[0x1114 - 0x0];
        Unk609cc0Pad *p1114;
    };

    // from lb1 legogame/unk_00608b00.cpp
    void FUN_005ecac0(void *world_ptr, void *block_ptr, i32 index, nuvec_s *velocity) {
        PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
        nuvec_s delta;
        nuvec_s *velocity_local = velocity;
        PUSHBLOCK *hit;
        i32 j;
        delta.x = velocity->x;
        delta.y = 0.0f;
        delta.z = velocity->z;
        block->position->x += delta.x;
        block->position->z += delta.z;
        NuSpecialUpdate(&block->special);
        for (j = 0; j < block->num_parts; ++j) {
            nuvec_s *translation = (nuvec_s *)&NuSpecialGetInstanceMtx(&block->parts[j])->m30;
            nuvec_s position = *block->position;
            translation->x = block->origins[j].x + position.x;
            translation->y = block->origins[j].y + position.y;
            translation->z = block->origins[j].z + position.z;
            NuSpecialUpdate(&block->parts[j]);
        }
        if (BlockInBlock((WORLDINFO *)world_ptr, (PUSH_BLOCK *)block_ptr, index, (PUSH_BLOCK **)&block->supporting_block) != NULL) {
            block->flags |= 0x400u;
        } else {
            MoveBlocksOverBlock((WORLDINFO *)world_ptr, (PUSH_BLOCK *)block_ptr, index, &delta);
            if (block->pushing_object != NULL && (PushblocksFabs(delta.x) > 0.001f || PushblocksFabs(delta.z) > 0.001f) &&
                NuFmod(GameTimer.time_elapsed, g_unk00936098) < g_unk00936094) {
                NewRumble((nupad_s *)(((Unk609cc0Pl *)block->pushing_object)->p1114->pad0),
                          (f32)((f64)qrand() * 0.000015259021893143654 * (f64)0.05f), 0);
            }
        }
        if ((block->flags & 8u) != 0) {
            delta.x = 0.0f;
            delta.y = velocity_local->y;
            delta.z = 0.0f;
            block->position->y -= delta.y;
            block->ground_offset -= delta.y;
            hit =
                (PUSHBLOCK *)BlockInBlock((WORLDINFO *)world_ptr, (PUSH_BLOCK *)block_ptr, index, (PUSH_BLOCK **)&block->supporting_block);
            if (hit != NULL) {
                PUSHBLOCK *other = hit;
                block->settled_height = other->position->y + other->bounds.max.y;
                block->flags |= 0x800u;
            } else {
                MoveBlocksOverBlock((WORLDINFO *)world_ptr, (PUSH_BLOCK *)block_ptr, index, &delta);
            }
            NuSpecialUpdate(&block->special);
        }
    }

    i32 TerrainBlockOnBlock(WORLDINFO *opaque_world, PUSH_BLOCK *block, NUVEC *points, f32 *heights) {
        i32 i;
        i32 j;
        if (points == NULL || heights == NULL) {
            return 0;
        }
        WORLDINFO *world = opaque_world;
        heights[0] = -10000.0f;
        heights[1] = -10000.0f;
        heights[2] = -10000.0f;
        heights[3] = -10000.0f;
        for (i = 0; i < world->push_block_count; ++i) {
            PUSH_BLOCK *other = &world->push_blocks[i];
            NUVEC min;
            NUVEC max;
            if (other == block) {
                continue;
            }
            max = min = *other->position;
            min.x -= PushblocksFabs(other->bounds_min.x);
            min.z -= PushblocksFabs(other->bounds_min.z);
            max.x += PushblocksFabs(other->bounds_max.x);
            max.y += PushblocksFabs(other->bounds_max.y);
            max.z += PushblocksFabs(other->bounds_max.z);
            for (j = 0; j < 4; ++j) {
                if (points[j].x > min.x && points[j].x < max.x && points[j].z > min.z && points[j].z < max.z) {
                    heights[j] = max.y;
                }
            }
        }
        return 1;
    }
}

extern "C" i32 OtherBlockInRange(WORLDINFO *opaque_world, PUSH_BLOCK *opaque_block, NUVEC *position, i32 excluded) {
    WORLDINFO *world = opaque_world;
    PUSH_BLOCK *block = opaque_block;
    NUVEC centre;
    f32 radius;
    NuSpecialGetRadius(&block->special, &centre, &radius);
    radius *= radius;
    for (i32 i = 0; i < world->push_block_count; ++i) {
        PUSH_BLOCK *other;
        NUVEC minimum;
        NUVEC maximum;
        f32 other_radius;
        f32 x;
        f32 z;
        f32 sum;
        f32 distance;
        if (i == excluded) {
            continue;
        }
        other = &world->push_blocks[i];
        if ((other->packed_state_flags & PUSHBLOCK_PUSH_VISIBLE) == 0 || (other->packed_state_flags & PUSHBLOCK_PUSH_ACTIVE) == 0 ||
            (other->packed_state_flags & 0x04000000u) != 0) {
            continue;
        }
        if (NuSpecialGetVisibilityFn(&other->special) == 0) {
            continue;
        }
        NuSpecialGetBounds(&other->special, &minimum, &maximum);
        NuSpecialGetRadius(&other->special, &centre, &other_radius);
        centre = *other->position;
        x = centre.x - position->x;
        z = centre.z - position->z;
        sum = x * x + z * z;
        distance = sum - other_radius * other_radius;
        if (distance <= radius || distance <= 0.0f) {
            return 1;
        }
    }
    return 0;
}

extern "C" {
    i32 SnapPosTaken(WORLDINFO *opaque_world, PUSH_BLOCK *block, NUVEC *position, i32 excluded) {
        WORLDINFO *world = opaque_world;
        i32 count = world->push_block_count;
        i32 i;
        for (i = 0; i < count; ++i) {
            PUSH_BLOCK *other;
            f32 x;
            f32 y;
            f32 z;
            if (i == excluded) {
                continue;
            }
            other = &world->push_blocks[i];
            if ((other->packed_state_flags & 0x100u) == 0 && (other->packed_state_flags & 0x200u) == 0 &&
                (other->packed_state_flags & PUSHBLOCK_PROGRESS_STATE) == 0) {
                continue;
            }
            x = other->position->x - position->x;
            y = other->position->y - position->y;
            z = other->position->z - position->z;
            if (x * x + y * y + z * z <= (f64)0.0025000002f) {
                return 1;
            }
        }
        return 0;
    }

    struct Unk60a3a0Pad {
        void *pad0;
    };

    struct Unk60a3a0Pl {
        u8 pad0[0x1114 - 0x0];
        Unk60a3a0Pad *p1114;
    };

    struct Unk60a3a0 {
        char pad0[0x30];
        Unk60a3a0Pl *player;
        char pad1[0xe4 - 0x34];
        u32 flags;
        char pad2[4];
        u8 bits;
    };

    void GameCam_HitRoll(void);
    void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

    // from lb1 legogame/unk_00608b00.cpp
    void FUN_005ed1a0(Unk60a3a0 *o, i32 bit) {
        o->bits |= (u8)(1 << bit);
        o->flags &= ~0x200u;
        if ((o->flags & 0x20000000u) == 0) {
            o->flags |= 0x02000100u;
        }
        if (o->player != NULL) {
            GameCam_HitRoll();
            NewBuzz((nupad_s *)o->player->p1114->pad0, 0.1f, 0);
        }
    }

    void GizObstacles_AddTrigger(nuvec_s *pos);
    extern f32 FRAMETIME;
    struct Unk60a370;
    struct Unk60a370Pl;

    struct Unk60a370 {
        u8 pad0[0x30 - 0x0];
        Unk60a370Pl *player; // 0x30
        u8 pad34[0xe4 - 0x34];
        u32 flags; // 0xe4
        u8 pade8[0xec - 0xe8];
        u8 bits; // 0xec
    };

    struct TERRSURFACE_s {
        char name[16]; // 0x00
        f32 f0;        // 0x10
        u32 flags;     // 0x14
        i16 sfx;       // 0x18
        i16 padA;      // 0x1a
    };

    extern TERRSURFACE_s SurfaceTypes[32];
    struct PushBlockPusher;

    struct PushBlockPusher {
        u8 pad0[0x13a4 - 0x0];
        nuvec_s target_velocity; // 0x13a4
    };

    extern f32 g_unklb1x00961f98;
    f32 SeekValF(f32 current, f32 target, f32 rate);
    static f32 g_unk009360a0 = 1.0f;
    f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

    union PushBlockTerrainInfo {
        i8 bytes[4];
        i32 word;
    };

    extern TERRSURFACE_s g_unk009359b8[17];
    struct PushBlockAnim;

    struct PushBlockAnim {
        u8 pad0[0x40 - 0x0];
        f32 tfactor; // 0x40
        u8 pad44[0x4c - 0x44];
        f32 ltime;         // 0x4c
        u32 flags;         // 0x50
        f32 saved_tfactor; // 0x54
    };

    void AddShoveObject(nuhspecial_s *special, i16 platform_id);

    // from lb1 batman/unk_00608ad0.cpp
    void PushBlocks_Update(void *world_ptr, void *unused, f32 dt) {
        static f32 snap_time = 0.5f;
        WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
        i32 target_seen = 0;
        f32 direction = -1.0f;
        if (world == NULL || world->push_block_count == 0 || ((struct PUSHBLOCK_s *)world->push_blocks) == NULL) {
            return;
        }
        PUSHBLOCK *p;
        i32 index;
        f32 z;
        f32 x;
        i32 safe;
        snap_time = 0.25f;
        for (index = 0; index < world->push_block_count; ++index) {
            p = &((struct PUSHBLOCK_s *)world->push_blocks)[index];
            p->visible = NuSpecialGetVisibilityFn(&p->special);
            if (p->visible == 0) {
                continue;
            }
            GizObstacles_AddTrigger(p->position);
            if (p->b0 != 0 && p->b7 != 0) {
                p->b6 = 0;
                p->b7 = 0;
            }
            if (p->b7) {
                p->b6 = 1;
            }
            if ((p->b8 || p->b25)) {
                continue;
            }
            if (p->snap_positions != NULL) {
                if (p->b9) {
                    if (p->snap_timer <= snap_time) {
                        f32 fraction = p->snap_timer / snap_time;
                        nuvec_s *position = p->position;
                        fraction = NuSinApprox((i32)(fraction * 16384.0 + 49152.0) + 0x4000);
                        position->x = p->snap_origin.x + (p->snap_positions[p->snap_index].x - p->snap_origin.x) * fraction;
                        position->y = p->snap_origin.y + (p->snap_positions[p->snap_index].y - p->snap_origin.y) * fraction;
                        position->z = p->snap_origin.z + (p->snap_positions[p->snap_index].z - p->snap_origin.z) * fraction;
                        NuSpecialUpdate(&p->special);
                        for (i32 j = 0; j < p->num_parts; ++j) {
                            nuvec_s *translation = (nuvec_s *)&NuSpecialGetInstanceMtx(&p->parts[j])->m30;
                            nuvec_s *target = &p->snap_positions[p->snap_index];
                            z = (target->z - p->snap_origins[j].z) * fraction;
                            x = (target->x - p->snap_origins[j].x) * fraction;
                            translation->x = x + p->snap_origins[j].x;
                            translation->z = p->snap_origins[j].z + z;
                            NuSpecialUpdate(&p->parts[j]);
                        }
                        p->snap_timer += FRAMETIME;
                        continue;
                    }
                    FUN_005ed1a0((struct Unk60a3a0 *)(Unk60a370 *)p, p->snap_index);
                } else {
                    for (i32 j = 1; j < (i32)p->anim_count; ++j) {
                        nuvec_s *position = p->position;
                        x = p->snap_positions[j].x - position->x;
                        f32 y = p->snap_positions[j].y - position->y;
                        z = p->snap_positions[j].z - position->z;
                        f32 y_squared = y * y;
                        if (((f64)x * x + y_squared + (f64)z * z < (f64)p->f40 * p->f40) == 0) {
                            continue;
                        }
                        if (SnapPosTaken(world, (struct pushblock_s *)p, &p->snap_positions[j], index) != 0) {
                            continue;
                        }
                        target_seen = 1;
                        if (p->b28 || OtherBlockInRange(world, (struct pushblock_s *)p, &p->snap_positions[j], index) != 0) {
                            continue;
                        }
                        p->b9 = 1;
                        if ((p->flags & 0x20000000u) != 0) {
                            p->b28 = 1;
                        }
                        p->snap_origin.x = position->x;
                        p->snap_origin.z = position->z;
                        for (i32 k = 0; k < p->num_parts; ++k) {
                            p->snap_origins[k] = *NuSpecialGetDrawPos(&p->parts[k]);
                        }
                        p->snap_index = j;
                        p->snap_timer = FRAMETIME;
                        break;
                    }
                    if (target_seen == 0) {
                        if (p->b29) {
                            p->b28 = 0;
                            p->snap_index = 0;
                        }
                        if (!p->b30) {
                            p->complete = 0;
                        }
                    }
                }
            }
            nuvec_s *position = p->position;
            if (p->b6 == 0 && ((p->b1 && p->b0 == 0) || p->snap_origin.x != position->x || p->snap_origin.z != position->z)) {
                p->velocity.x = p->velocity.z = p->target_velocity.x = p->target_velocity.z = 0.0f;
            }
            if (p->b0 == 0 && !p->b3 && p->b6 == 0) {
                continue;
            }
            if (p->b0 != 0 || p->b6 != 0) {
                u32 surface = p->terrain_info[0];
                if (p->terrain_info[1] == surface && p->terrain_info[2] == surface && p->terrain_info[3] == surface) {
                    if (surface <= 31 && (SurfaceTypes[surface].flags & 0x20000) != 0) {
                        p->b6 = 1;
                    } else {
                        p->b6 = 0;
                    }
                }
                if (p->pushing_object != NULL) {
                    PushBlockPusher *pusher = (PushBlockPusher *)p->pushing_object;
                    if (!p->b6) {
                        p->target_velocity.x = p->target_velocity.z = 0.0f;
                    }
                    if (PushblocksFabs(pusher->target_velocity.x) > PushblocksFabs(pusher->target_velocity.z)) {
                        p->target_velocity.x = FRAMETIME * pusher->target_velocity.x;
                        p->target_velocity.z = p->velocity.z = 0.0f;
                        direction = p->target_velocity.x < 0.0f ? -1.0f : 1.0f;
                    } else {
                        p->target_velocity.x = p->velocity.x = 0.0f;
                        p->target_velocity.z = FRAMETIME * pusher->target_velocity.z;
                        direction = p->target_velocity.z < 0.0f ? -1.0f : 1.0f;
                    }
                } else {
                    i8 type = p->terrain_info[0];
                    if (type == p->terrain_info[1] && type == p->terrain_info[2] && type == p->terrain_info[3]) {
                        f32 rate = SurfaceTypes[type].f0;
                        p->target_velocity.x = p->target_velocity.x * rate;
                        p->target_velocity.z = p->target_velocity.z * rate;
                    } else {
                        p->velocity.z = p->target_velocity.z = p->velocity.x = p->target_velocity.x = 0.0f;
                    }
                }
                f32 seek = g_unk009360a0;
                p->velocity.x = SeekValF(p->velocity.x, p->target_velocity.x, seek);
                p->velocity.z = SeekValF(p->velocity.z, p->target_velocity.z, seek);
                f32 stop_speed = (30.0 / (1.0 / (f64)FRAMETIME)) * (f64)0.00001f;
                if (p->velocity.x == 0.0f) {
                    if (PushblocksFabs(p->velocity.z) <= stop_speed) {
                        p->target_velocity.z = p->velocity.z = 0.0f;
                        p->b6 = 0;
                        p->b7 = 0;
                    }
                } else {
                    if (PushblocksFabs(p->velocity.x) <= stop_speed) {
                        p->target_velocity.x = p->velocity.x = 0.0f;
                        p->b6 = 0;
                        p->b7 = 0;
                    }
                }
            }
            if (p->b3) {
                p->target_velocity.x = 0.0f;
                p->target_velocity.y = g_unk0093609c * FRAMETIME;
                p->velocity.x = p->target_velocity.z = 0.0f;
                p->velocity.y = SeekValF(p->velocity.y, p->target_velocity.y, g_unk009360a0);
                p->velocity.z = 0.0f;
            } else {
                p->target_velocity.y = 0.0f;
            }
        }
        for (index = 0; index < world->push_block_count; ++index) {
            p = &((struct PUSHBLOCK_s *)world->push_blocks)[index];
            if (!p->visible || (p->b8 || p->b25 || p->b26)) {
                continue;
            }
            if ((p->b0 || p->b3 || p->b5 || p->b6)) {
                FUN_005ecac0(world, p, index, &p->velocity);
            }
            for (i32 j = 0; j < p->num_parts; ++j) {
                nuvec_s *part = NuSpecialGetDrawPos(&p->parts[j]);
                nuvec_s position = *p->position;
                part->x = p->origins[j].x + position.x;
                part->y = p->origins[j].y + position.y;
                part->z = p->origins[j].z + position.z;
            }
        }
        for (index = 0; index < world->push_block_count; ++index) {
            p = &((struct PUSHBLOCK_s *)world->push_blocks)[index];
            if (!p->visible || p->b25) {
                continue;
            }
            if (NuSpecialGetVisibilityFn(&p->special) == 0 || !p->b0 && !p->b2 && !p->b3 && !p->b6) {
                continue;
            }
            f32 left = PushblocksFabs(p->bounds.min.x) + g_unk009360a8;
            f32 right = PushblocksFabs(p->bounds.max.x) + g_unk009360a8;
            f32 back = PushblocksFabs(p->bounds.min.z) + g_unk009360a8;
            f32 front = PushblocksFabs(p->bounds.max.z) + g_unk009360a8;
            nuvec_s corners[4];
            corners[1] = corners[2] = corners[3] = corners[0] = *p->position;
            corners[0].y = (corners[0].y - PushblocksFabs(p->bounds.min.y)) - g_unk009360a4;
            corners[1].y = corners[2].y = corners[3].y = corners[0].y;
            for (i32 j = 0; j < 4; ++j) {
                corners[j].y += 0.025f;
            }
            corners[0].x -= left;
            corners[0].z -= back;
            corners[1].x += right;
            corners[1].z = corners[1].z - back;
            corners[2].x += right;
            corners[2].z += front;
            corners[3].x -= left;
            corners[3].z += front;
            PlatOnOff(p->platform_id, 0);
            bool platforms_off = p->supporting_block != NULL || p->previous_supporting_block != NULL;
            f32 heights[4];
            if (!platforms_off) {
                heights[0] = GameShadow(NULL, &corners[0], 0.1f, -1);
                p->terrain_info[0] = (i8)ShadowInfo();
                (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[0] = (i8)EShadowInfo();
                heights[1] = GameShadow(NULL, &corners[1], 0.1f, -1);
                p->terrain_info[1] = (i8)ShadowInfo();
                (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[1] = (i8)EShadowInfo();
                heights[2] = GameShadow(NULL, &corners[2], 0.1f, -1);
                p->terrain_info[2] = (i8)ShadowInfo();
                (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[2] = (i8)EShadowInfo();
                heights[3] = GameShadow(NULL, &corners[3], 0.1f, -1);
            } else {
                NewTerrPlatformsOff();
                heights[0] = GameShadow(NULL, &corners[0], 0.1f, -1);
                p->terrain_info[0] = (i8)ShadowInfo();
                (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[0] = (i8)EShadowInfo();
                NewTerrPlatformsOff();
                heights[1] = GameShadow(NULL, &corners[1], 0.1f, -1);
                p->terrain_info[1] = (i8)ShadowInfo();
                (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[1] = (i8)EShadowInfo();
                NewTerrPlatformsOff();
                heights[2] = GameShadow(NULL, &corners[2], 0.1f, -1);
                p->terrain_info[2] = (i8)ShadowInfo();
                (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[2] = (i8)EShadowInfo();
                NewTerrPlatformsOff();
                heights[3] = GameShadow(NULL, &corners[3], 0.1f, -1);
            }
            p->terrain_info[3] = (i8)ShadowInfo();
            (*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[3] = (i8)EShadowInfo();
            PlatOnOff(p->platform_id, 1);
            (struct PUSHBLOCK_s *)BlockInBlock(world, (struct pushblock_s *)p, index, (struct pushblock_s **)&p->supporting_block);
            PUSHBLOCK *below = p->supporting_block;
            if (below != NULL || p->previous_supporting_block != NULL) {
                p->previous_supporting_block = below;
                f32 support[4];
                TerrainBlockOnBlock(world, (struct pushblock_s *)p, corners, support);
                for (i32 j = 0; j < 4; ++j) {
                    if (support[j] != -10000.0f) {
                        heights[j] = support[j];
                    }
                }
            } else {
                p->previous_supporting_block = NULL;
            }
            nuvec_s *position = p->position;
            f32 ground = p->ground_height;
            if ((heights[0] < ground - PushBlockGapEpsilon && heights[1] < ground - PushBlockGapEpsilon &&
                 heights[2] < ground - PushBlockGapEpsilon && heights[3] < ground - PushBlockGapEpsilon) ||
                (heights[0] > ground + PushBlockGapEpsilon && heights[1] > ground + PushBlockGapEpsilon &&
                 heights[2] > ground + PushBlockGapEpsilon && heights[3] > ground + PushBlockGapEpsilon)) {
                f32 height = ((heights[0] + heights[1]) + heights[2] + heights[3]) * 0.25 + PushBlockGapEpsilon;
                p->ground_height = height;
                p->ground_offset = (position->y + p->bounds.min.y) - height;
                p->b3 = 1;
            }
            if (below != NULL) {
                p->ground_height = below->bounds.max.y + position->y;
                p->ground_offset = (p->bounds.min.y + position->y) - p->ground_height;
            }
            if (p->ground_offset > PushBlockGapEpsilon + 0.0) {
                p->b3 = 1;
            } else if (p->b3) {
                p->settled_height = p->ground_height;
                p->b3 = 0;
                p->b11 = 1;
            }
            safe = 0;
            for (i32 j = 0; j < 4; ++j) {
                if ((*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[j] == 8 || p->terrain_info[j] == 0xe) {
                    ++safe;
                }
            }
            if (safe < 4) {
                p->b10 = 1;
            }
        }
        for (index = 0; index < world->push_block_count; ++index) {
            p = &((struct PUSHBLOCK_s *)world->push_blocks)[index];
            if (p->c1) {
                continue;
            }
            i32 playing;
            if ((p->c3 && p->b0 && !p->b10) || p->c0 || (p->c2 && p->complete != 0)) {
                playing = 1;
            } else {
                playing = 0;
            }
            for (i32 j = 0; j < p->num_parts; ++j) {
                PushBlockAnim *anim = (PushBlockAnim *)(struct nuinstanim_s *)NuSpecialGetInstAnim(&p->parts[j]);
                if (anim != NULL) {
                    if (playing) {
                        f32 end = NuSpecialGetAnimEndFrame(&p->parts[j]);
                        f32 speed = direction;
                        if (p->c0) {
                            if (p->b31) {
                                speed = -1.0f;
                            } else {
                                speed = 1.0f;
                            }
                        } else if (speed < 0.0f) {
                            if (p->b31) {
                                speed = 1.0f;
                            }
                        } else if (p->b31) {
                            speed = -1.0f;
                        }
                        if (speed < 0.0f) {
                            if (anim->ltime <= 1.0f) {
                                anim->ltime = end;
                            }
                        } else {
                            if (anim->ltime >= end) {
                                anim->ltime = 1.0f;
                            }
                        }
                        anim->flags |= 1;
                        anim->tfactor = anim->saved_tfactor * p->fe0 * speed;
                    } else {
                        anim->flags &= ~1;
                        anim->tfactor = 0.0f;
                    }
                }
            }
        }
        for (index = 0; index < world->push_block_count; ++index) {
            p = &((struct PUSHBLOCK_s *)world->push_blocks)[index];
            if (!p->visible || (p->b8 || p->b25)) {
                continue;
            }
            if (!p->b10 && p->b0) {
                GameAudio_PlaySfx(0x58, p->position, GameAudio_GetPlrSfxBits((GameObject_s *)p->pushing_object), 0);
            }
            const u32 snapped = p->b10;
            if (snapped != 0 || p->b11) {
                nuvec_s *position = p->position;
                if (snapped != 0) {
                    position->x = p->snap_origin.x;
                    position->z = p->snap_origin.z;
                    (*(PushBlockTerrainInfo *)&p->extra_terrain_info).word = p->previous_extra_terrain_info;
                    p->b6 = 0;
                    p->b7 = 0;
                    p->velocity.z = p->velocity.x = p->target_velocity.z = p->target_velocity.x = 0.0f;
                    NuSpecialUpdate(&p->special);
                    for (i32 j = 0; j < p->num_parts; ++j) {
                        if (NuSpecialExistsFn(&p->parts[j]) != 0) {
                            nuvec_s *translation = (nuvec_s *)&NuSpecialGetInstanceMtx(&p->parts[j])->m30;
                            if (translation != NULL) {
                                translation->x = p->origins[j].x + p->position->x;
                                translation->z = p->position->z + p->origins[j].z;
                                NuSpecialUpdate(&p->parts[j]);
                            }
                        }
                    }
                    p->b0 = 0;
                    p->b10 = 0;
                }
                if (p->b11) {
                    p->velocity.y = p->target_velocity.y = 0.0f;
                    p->b3 = 0;
                    p->b11 = 0;
                    f32 settled = p->settled_height;
                    p->ground_height = settled;
                    f32 settled_y = settled - p->bounds.min.y;
                    position->y = settled_y;
                    p->ground_offset = (settled_y + p->bounds.min.y) - p->ground_height;
                    NuSpecialUpdate(&p->special);
                }
            } else if (p->b0) {
                if (!p->b1 && p->pushing_object != NULL) {
                    GameAudio_PlaySfx(0x57, &((GameObject_s *)p->pushing_object)->v80,
                                      GameAudio_GetPlrSfxBits((GameObject_s *)p->pushing_object), 0);
                }
                if (PushBlockHintId != -1 && p->pushing_object != NULL && (((GameObject_s *)p->pushing_object)->flags1fc & 1) != 0 &&
                    (((GameObject_s *)p->pushing_object)->flags1fc & 0x80) != 0) {
                    Hint_SetComplete(PushBlockHintId);
                }
            }
        }
        for (index = 0; index < world->push_block_count; ++index) {
            p = &((struct PUSHBLOCK_s *)world->push_blocks)[index];
            if (!p->visible) {
                continue;
            }
            if (p->pushing_object != NULL) {
                if (p->platform_id != -1 && (p->b0 || p->b3)) {
                    ((GameObject_s *)p->pushing_object)->flags1410 |= 0x4;
                    AddShoveObject(&p->special, (i16)p->platform_id);
                } else {
                    ((GameObject_s *)p->pushing_object)->flags1410 &= ~0x4;
                }
            }
            if (!p->b5 && !p->b9) {
                safe = 0;
                for (i32 j = 0; j < 4; ++j) {
                    if ((*(PushBlockTerrainInfo *)&p->extra_terrain_info).bytes[j] == 8 || p->terrain_info[j] == 0xe) {
                        ++safe;
                    }
                }
                if (safe == 4) {
                    p->previous_extra_terrain_info = (*(PushBlockTerrainInfo *)&p->extra_terrain_info).word;
                    p->snap_origin = *p->position;
                }
            }
            p->b1 = p->b0;
            p->b4 = p->b3;
            p->b0 = 0;
            p->b2 = 0;
            p->pushing_object = NULL;
        }
    }
}

extern "C" PUSH_BLOCK *NearestPushBlock(WORLDINFO *opaque_world, NUVEC *position, f32 range) {
    WORLDINFO *world = opaque_world;
    if (world == NULL || position == NULL) {
        return NULL;
    }
    NUVEC minimum = {position->x - range, position->y - range, position->z - range};
    NUVEC maximum = {position->x + range, position->y + range, position->z + range};
    PUSH_BLOCK *nearest = NULL;
    f32 nearest_distance = 1000000000.0f;
    PUSH_BLOCK *block = world->push_blocks;
    for (i32 index = 0; index < world->push_block_count; ++index, ++block) {
        if ((block->packed_state_flags & PUSHBLOCK_PUSH_VISIBLE) == 0 || (block->packed_state_flags & PUSHBLOCK_PUSH_ACTIVE) == 0 ||
            (block->packed_state_flags & 0x100u) != 0) {
            continue;
        }
        NUVEC *candidate = block->position;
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

extern "C" {
    u16 PushBlockFacingTolerance = 910;
}
