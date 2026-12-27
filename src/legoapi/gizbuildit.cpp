// legoapi/gizbuildit.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/startup_dats.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuquat.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct buildit_reset_progress_s { // size 0x60
    u32 completed[2];                     // 0x00
    u32 active[2];                        // 0x08
    u32 visible[2];                       // 0x10
    u32 reward_released[2];               // 0x18
    u8 built_object_count[64];            // 0x20
} BUILDIT_RESET_PROGRESS;

extern "C" {
    GIZBUILDIT *GizBuildIt_AnyReacting(WORLDINFO *world) {
        GIZBUILDITSYS_s *system = world->giz_buildit_sys;
        if (system != NULL) {
            GIZBUILDIT *buildit = system->buildits;
            i32 count = system->count;
            i32 index;
            for (index = 0; index < count; ++index, ++buildit) {
                u16 flags = buildit->availability_flags;
                if ((flags & 2) != 0 && (flags & 4) != 0 && buildit->builders_active == 0 && (flags & 1) != 0) {
                    return buildit;
                }
            }
        }
        return NULL;
    }

    i32 GizBuildIt_AtStart(GIZBUILDIT *buildit) {
        if (buildit != NULL && buildit->built_object_count == 0 && buildit->builders_active == 0) {
            return 1;
        }
        return 0;
    }

    i32 GizBuildIt_AtEnd(void *buildit_pointer) {
        GIZBUILDIT *buildit = (GIZBUILDIT *)buildit_pointer;
        if (buildit != NULL && buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    void GizBuildIt_TurnOff(GIZBUILDIT *buildit) {
        if (buildit != NULL) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= ~2;
        }
    }
}

extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *buildit, GAMEOBJECT *player) {
    if (buildit->anim_object_count != 0) {
        i32 index = buildit->built_object_count;
        if (index >= buildit->anim_object_count) {
            index = buildit->anim_object_count - 1;
        }
        GIZBUILDITANIMDATA_s *data = buildit->anim_objects[index]->buildit_data;
        SetHeadTarget(player, &data->start_mtx.translation, 0, 2.0f, 1.0f, 2.0f);
    }
}

extern "C" {
    void GizBuildItPushAwayFromStart(GAMEOBJECT *player, GIZBUILDIT *buildit) {
        GIZBUILDITANIMDATA_s *data;
        GAMEANIMOBJ *object;
        NUVEC maximum = v000;
        NUVEC minimum = v000;
        NUVEC start_position;
        NUVEC centre;
        NUVEC radius_centre;
        NUVEC player_position;
        NUVEC position;
        f32 radius;
        f32 nearest_distance;
        f32 dx;
        f32 dz;
        f32 distance;
        i32 nearest = 0;
        i32 i;
        if (player == NULL || buildit == NULL || buildit->anim_set == NULL || buildit->anim_object_count == 0) {
            return;
        }
        minimum.x = 1.0e9f;
        minimum.z = 1.0e9f;
        player_position = player->collision_position;
        maximum.x = -1.0e9f;
        maximum.z = -1.0e9f;
        start_position = buildit->start_position;
        if (buildit->state_flags & 0x10) {
            nearest_distance = 1.0e9f;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - player_position.x;
                dz = position.z - player_position.z;
                distance = dz * dz + dx * dx;
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    centre = position;
                    nearest = i;
                }
            }
            object = buildit->anim_objects[nearest];
            NuSpecialGetBounds(&object->special, &minimum, &maximum);
            NuSpecialGetRadius(&object->special, &radius_centre, &radius);
        } else {
            centre = start_position;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - start_position.x;
                dz = position.z - start_position.z;
                if (!(maximum.x > dx)) {
                    maximum.x = dx;
                }
                if (!(maximum.z > dz)) {
                    maximum.z = dz;
                }
                if (!(minimum.x < dx)) {
                    minimum.x = dx;
                }
                if (!(minimum.z < dz)) {
                    minimum.z = dz;
                }
            }
            radius = maximum.z * maximum.z + maximum.x * maximum.x;
            radius = NuFsqrt(radius);
        }
        maximum.x += centre.x;
        maximum.z += centre.z;
        minimum.x += centre.x;
        minimum.z += centre.z;
        PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
    }

    void GizBuildItPushAwayFromEnd(GAMEOBJECT *player) {
        GIZBUILDIT *buildit;
        GIZBUILDITANIMDATA_s *data;
        NUVEC centre;
        NUVEC end_position;
        NUVEC minimum;
        NUVEC maximum;
        NUVEC radius_centre;
        NUVEC player_position;
        NUVEC position;
        GAMEANIMOBJ *object;
        f32 radius;
        f32 radius_squared = -1.0e9f;
        f32 nearest_distance;
        f32 dx;
        f32 dz;
        f32 distance;
        i32 i;
        i32 j;
        i32 nearest = 0;
        if (WORLD->giz_buildit_sys == NULL) {
            return;
        }
        player_position = player->collision_position;
        buildit = WORLD->giz_buildit_sys->buildits;
        for (i = 0; i < WORLD->giz_buildit_sys->count; ++i, ++buildit) {
            centre = v000;
            if ((buildit->state_flags & 8) == 0 || (buildit->availability_flags & 2) == 0 || buildit->built_object_count <= 0) {
                continue;
            }
            end_position = buildit->position;
            minimum.x = 1.0e9f;
            minimum.z = 1.0e9f;
            maximum.x = -1.0e9f;
            maximum.z = -1.0e9f;
            if ((buildit->state_flags & 0x10) != 0) {
                nearest_distance = 1.0e9f;
                for (j = 0; j < buildit->built_object_count; ++j) {
                    data = buildit->anim_objects[j]->buildit_data;
                    position = data->end_mtx.translation;
                    dx = position.x - player_position.x;
                    dz = position.z - player_position.z;
                    distance = dz * dz + dx * dx;
                    if (distance < nearest_distance) {
                        nearest_distance = distance;
                        centre = position;
                        nearest = j;
                    }
                }
                object = buildit->anim_objects[nearest];
                NuSpecialGetBounds(&object->special, &minimum, &maximum);
                NuSpecialGetRadius(&object->special, &radius_centre, &radius);
            } else {
                centre.y = end_position.y;
                for (j = 0; j < buildit->built_object_count; ++j) {
                    data = buildit->anim_objects[j]->buildit_data;
                    position = data->end_mtx.translation;
                    centre.x += position.x;
                    centre.z += position.z;
                    dx = position.x - end_position.x;
                    dz = position.z - end_position.z;
                    if (!(maximum.x > dx)) {
                        maximum.x = dx;
                    }
                    if (!(maximum.z > dz)) {
                        maximum.z = dz;
                    }
                    if (!(minimum.x < dx)) {
                        minimum.x = dx;
                    }
                    if (!(minimum.z < dz)) {
                        minimum.z = dz;
                    }
                    distance = dx * dx + dz * dz;
                    if (distance > radius_squared) {
                        radius_squared = distance;
                    }
                }
                centre.x /= buildit->built_object_count;
                centre.z /= buildit->built_object_count;
                radius = NuFsqrt(radius_squared);
            }
            maximum.x += centre.x;
            maximum.y = centre.y + 0.01f;
            maximum.z += centre.z;
            minimum.x += centre.x;
            minimum.y = centre.y;
            minimum.z += centre.z;
            PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
        }
    }

    f32 GizBuildItMul(GAMEOBJECT *player) {
        GIZBUILDIT *buildit;
        i32 amount;
        i32 completed;
        i32 total;
        if ((player->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && Player_HasFastBuild(player)) {
            return 3.0f;
        }
        amount = player->player.big_jump_animation;
        buildit = player->player.buildit;
        completed = buildit->built_object_count - amount;
        total = buildit->anim_object_count;
        if (completed + amount >= (total + completed) / 2) {
            amount = total - completed - amount;
        }
        if (amount > 10) {
            amount = 10;
        } else if (amount < 0) {
            amount = 0;
        }
        return (f64)amount / 10.0 + 1.0;
    }

    void ReleaseBuildIt(GAMEOBJECT *player, i32 completed) {
        f32 completion_blend;
        if (LEGOCONTEXT_BUILDIT == -1 || player->player.character_context != LEGOCONTEXT_BUILDIT) {
            return;
        }
        player->player.character_context = CHARACTER_CONTEXT_NONE;
        completion_blend = completed != 0 ? 0.6f : 0.0f;
        GameCam_Blend(GameCam, 0.5f, completion_blend, 1);
    }

    void GizBuildIts_PostLoad(WORLDINFO *world, void *pointer) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            if (buildit->availability_flags & 0x80) {
                i32 type_id = GizmoBlowupGetTypeFromNameTableId(world, buildit->blowup_type);
                buildit->availability_flags &= ~0x80;
                buildit->blowup_type = (i16)type_id;
            }
        }
    }

    void *GizBuildIts_ReserveBufferSpace(WORLDINFO *pointer) {
        WORLDINFO *world = pointer;
        GIZBUILDITSYS_s *system;
        i32 i;
        system = (GIZBUILDITSYS_s *)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, sizeof(*system));
        system->capacity = world->current_level->max_buildits;
        system->max_animation_objects = (u16)world->current_level->max_buildit_objects;
        system->buildits =
            (GIZBUILDIT *)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, system->capacity * sizeof(*system->buildits));
        system->anim_pool = GameAnimSet_CreateObjectPool(&world->giz_buffer, &world->buffer_end, 200, system->max_animation_objects);
        system->anim_objects =
            (GAMEANIMOBJ **)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, system->max_animation_objects * sizeof(void *));
        for (i = 0; i < system->capacity; ++i) {
            system->buildits[i].anim_set =
                GameAnimSet_Create(&world->giz_buffer, &world->buffer_end, system->anim_pool, world->game_anim_sys);
        }
        world->giz_buildit_sys = system;
        return system;
    }

    void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
        if (buildit != NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, visible);
            buildit->availability.visible = visible != 0;
        }
    }

    void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
        GIZBUILDIT *buildit;
        if (gizmo == NULL) {
            return;
        }
        buildit = gizmo->buildit;
        if (buildit == NULL) {
            return;
        }
        GameAnimSet_SetVisibility(buildit->anim_set, visible);
        buildit->availability.visible = visible != 0;
    }

    NUVEC *GizmoBuildit_GetPos(GIZMO *gizmo) {
        if (gizmo == NULL || gizmo->object == NULL) {
            return NULL;
        }
        return &gizmo->buildit->position;
    }

    void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO *world_ptr);

    void GizBuildIts_Reset(WORLDINFO *world, void *system_pointer, void *progress_pointer) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        BUILDIT_RESET_PROGRESS *progress = (BUILDIT_RESET_PROGRESS *)progress_pointer;
        GIZBUILDIT *buildit = system->buildits;
        i32 index;
        for (index = 0; index < system->count; ++index, ++buildit) {
            GizBuildit_Reset(buildit, world);
            if (progress != NULL && index < 64) {
                i32 word = index / 32;
                u32 bit = 1u << (index & 31);
                buildit->build_state = (progress->completed[word] & bit) != 0 ? GIZBUILDIT_BUILD_BUILT : GIZBUILDIT_BUILD_IDLE;
                buildit->availability.visible = (progress->visible[word] & bit) != 0;
                buildit->availability.active = (progress->active[word] & bit) != 0;
                buildit->availability.reward_released = (progress->reward_released[word] & bit) != 0;
                buildit->built_object_count = progress->built_object_count[index];
            }
        }
    }

    void GizBuildIts_EarlyUpdate(void *world, void *pointer, f32 delta_time) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            buildit->availability_flags &= ~4;
            buildit->builders_active = 0;
        }
    }
}
