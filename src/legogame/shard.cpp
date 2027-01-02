// legogame/shard.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/traps/shards.h"
#include "legoapi/world/level.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct shard_progress_recovered_s { // size 0x30
    u32 collected[4];                       // 0x00
    u32 active[4];                          // 0x10
    u32 visible[4];                         // 0x20
} SHARD_PROGRESS;

extern "C" i32 Shards_Load(WORLDINFO *world, void *unused) {
    i32 index;
    i32 version;
    if (world->shard_count == 0) {
        version = EdFileReadInt();
        world->shard_count = EdFileReadInt();
        for (index = 0; index < world->shard_count; ++index) {
            EdFileRead(world->shards[index].name, 16);
            EdFileReadNuVec(&world->shards[index].position);
            if (version >= 2) {
                world->shards[index].angle_x = EdFileReadShort();
                world->shards[index].angle_z = EdFileReadShort();
            } else {
                world->shards[index].angle_x = 0;
                world->shards[index].angle_z = 0;
            }
        }
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005c9ac0.cpp
void *Shards_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->shards = NULL;
    world->shard_count = 0;
    if (world->current_level->max_spinneranim_objs > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
        world->shards = (SHARD_s *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += world->current_level->max_spinneranim_objs * sizeof(SHARD_s);
    }
    return world->shards;
}

typedef struct SHARDSYS_s {
    i16 *level_objects;                                          // 0x00, one for each model
    void (*get_target)(struct gameobject_s *obj, NUVEC *target); // 0x04
    i32 model_count;                                             // 0x08
} SHARDSYS;

extern SHARDSYS g_unk00934358;

SHARDSYS *ShardSys = &g_unk00934358;

static void ShardInitRecord(WORLDINFO *world, SHARD_s *shard) {
    i32 attempt;
    shard->state_flags = (shard->state_flags & ~(SHARD_COLLECTED | SHARD_DRAWN)) | SHARD_ACTIVE | SHARD_VISIBLE;
    shard->model_index = (i16)(qrand() / (0xffff / ShardSys->model_count + 1));
    for (attempt = 0; attempt < ShardSys->model_count; ++attempt) {
        if (world->level_objects[ShardSys->level_objects[shard->model_index]].active != 0) {
            break;
        }
        ++shard->model_index;
        if (shard->model_index == ShardSys->model_count) {
            shard->model_index = 0;
        }
    }
    shard->spin_angle = (u16)qrand();
    shard->collection_time = 0.0f;
    shard->state_flags &= ~(SHARD_COLLECTING | SHARD_RANDOM_OFFSET);
    shard->current_position = shard->position;
    shard->collector = NULL;
}

extern "C" void Shards_Reset(WORLDINFO *world, void *unused, SHARD_PROGRESS *progress) {
    SHARD_s *progress_record;
    i32 index;
    if (world == NULL || world->shards == NULL) {
        return;
    }
    progress_record = world->shards;
    for (index = 0; index < world->shard_count; ++index, ++progress_record) {
        ShardInitRecord(world, &world->shards[index]);
        if (progress != NULL && index < 128) {
            i32 word = index / 32;
            u32 mask = 1u << (index & 31);
            progress_record->collected = (progress->collected[word] & mask) != 0;
            progress_record->visible = (progress->visible[word] & mask) != 0;
            progress_record->active = (progress->active[word] & mask) != 0;
        }
    }
}

extern "C" void Shard_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        SHARD_s *shard = (SHARD_s *)gizmo->object;
        shard->active = active != 0;
    }
}

extern "C" void Shard_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        SHARD_s *shard = (SHARD_s *)gizmo->object;
        shard->visible = visible != 0;
    }
}

extern "C" void Shards_UpdateBeforeCharacters(void *data, void *unused, f32 delta_time) {
    WORLDINFO *world = (WORLDINFO *)data;
    i32 index;
    for (index = 0; index < world->shard_count; ++index) {
        world->shards[index].state_flags &= ~SHARD_RANDOM_OFFSET;
    }
}

typedef struct SHARDCOLLECTOR_s {
    u8 pad0[0x1508];
    u16 shards; // 0x1508
} SHARDCOLLECTOR;

extern "C" {
    extern f32 FRAMETIME;
    extern NUVEC v010;
    f32 SeekValF(f32 current, f32 target, f32 rate);
    void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix);
}

void Shards_UpdateAfterCharacters(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SHARD_s *shard = world->shards;
    nuvec_s target;
    nuvec_s velocity;
    nuvec_s offset;
    for (i32 i = 0; i < world->shard_count; i++, shard++) {
        if (shard->visible) {
            NuCameraTransformScreenClip(&shard->screen_position, &shard->current_position, 1, NULL);
        }
        if (shard->collecting) {
            if (shard->collector == NULL) {
                shard->state_flags &= ~(SHARD_COLLECTING | SHARD_RANDOM_OFFSET | SHARD_COLLECTED);
                shard->collection_time = 0.0f;
                continue;
            }
            if (ShardSys->get_target != NULL) {
                // where the collector sucks shards to
                ShardSys->get_target(shard->collector, &target);
            } else {
                target = ((GameObject_s *)shard->collector)->v80;
            }
            NuVecSub(&velocity, &target, &shard->current_position);
            NuVecScale(&velocity, &velocity, 3.0f);
            shard->collection_time += FRAMETIME;
            f32 rate = shard->collection_time < 1.0f   ? 5.0f
                       : shard->collection_time < 2.0f ? (f32)((shard->collection_time - 1.0) * 5.0 + 5.0)
                                                       : 10.0f;
            shard->collection_velocity.x = SeekValF(shard->collection_velocity.x, velocity.x, rate);
            shard->collection_velocity.y = SeekValF(shard->collection_velocity.y, velocity.y, rate);
            shard->collection_velocity.z = SeekValF(shard->collection_velocity.z, velocity.z, rate);
            shard->current_position.x += shard->collection_velocity.x * FRAMETIME;
            shard->current_position.y += shard->collection_velocity.y * FRAMETIME;
            shard->current_position.z += shard->collection_velocity.z * FRAMETIME;
            if (NuVecDistSqr(&shard->current_position, &target, NULL) < 0.2f * 0.2f) {
                shard->collecting = 0;
                shard->collected = 1;
                ((SHARDCOLLECTOR *)shard->collector)->shards++;
                NewBuzzFrames(((GameObject_s *)shard->collector)->p112c->pad, 1, 0);
            }
        } else if (shard->random_offset) {
            NuVecRotateZ(&offset, &v010, shard->angle_z);
            NuVecRotateZ(&offset, &offset, shard->angle_x);
            NuVecScale(&offset, &offset, (f32)qrand() * (1.0f / 65535.0f) * 0.0333f);
            NuVecAdd(&shard->current_position, &shard->position, &offset);
        } else {
            shard->current_position = shard->position;
        }
    }
}

extern "C" SHARD_s *Shard_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance_squared) {
    SHARD_s *shard = world->shards;
    SHARD_s *nearest = NULL;
    f32 best_distance = 1000000000.0f;
    f32 distance;
    i32 i;
    for (i = 0; i < world->shard_count; ++i, ++shard) {
        if (object != NULL) {
            if (!shard->active || !shard->visible || (shard->state_flags & (SHARD_COLLECTING | SHARD_COLLECTED)) != 0) {
                continue;
            }
        }
        distance = NuVecDistSqr(position, &shard->current_position, NULL);
        if (distance < best_distance) {
            best_distance = distance;
            nearest = shard;
        }
    }
    if (distance_squared != NULL) {
        *distance_squared = best_distance;
    }
    return nearest;
}
