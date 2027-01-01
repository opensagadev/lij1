// legoapi/pushblocks.cpp: ported from saga-pc.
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

static f32 PushBlockGapEpsilon = 0.00999999978f;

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

    PUSHBLOCK *FUN_006096c0(void *world_ptr, void *block_ptr, i32 excluded, PUSHBLOCK **support);
    void FUN_00609a00(void *world_ptr, void *block_ptr, i32 excluded, nuvec_s *delta);
    extern f32 g_unk00963058;
    extern f32 g_unk00963054;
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
        if (FUN_006096c0(world_ptr, block_ptr, index, &block->supporting_block) != NULL) {
            block->flags |= 0x400u;
        } else {
            FUN_00609a00(world_ptr, block_ptr, index, &delta);
            if (block->pushing_object != NULL && (PushblocksFabs(delta.x) > 0.001f || PushblocksFabs(delta.z) > 0.001f) &&
                NuFmod(GameTimer.time_elapsed, g_unk00963058) < g_unk00963054) {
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
            hit = FUN_006096c0(world_ptr, block_ptr, index, &block->supporting_block);
            if (hit != NULL) {
                PUSHBLOCK *other = hit;
                block->settled_height = other->position->y + other->bounds.max.y;
                block->flags |= 0x800u;
            } else {
                FUN_00609a00(world_ptr, block_ptr, index, &delta);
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
