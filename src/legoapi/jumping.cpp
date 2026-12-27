// legoapi/jumping.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/animation_ids.h"
#include "legoapi/characters/motion/contexts.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void MakeJumpReachHeight(GAMEOBJECT *object, f32 height, i32 force) {
    f32 remaining_height = height - ((f64)object->collision_min.y - object->player.jump_start_height);
    if (remaining_height > 0.0f) {
        f32 radicand = (f64)object->character_data->game_character->gravity * -2.0 * remaining_height;
        f32 speed = NuFsqrt(radicand);
        if (force != 0 || speed > object->velocity.y) {
            object->velocity.y = speed;
        }
    } else if (force != 0) {
        object->velocity.y = 0.0f;
    }
}

i32 (*FindSlamOrigin_UseCPosFn)(GAMEOBJECT *) = 0;

void FindSlamOrigin(GAMEOBJECT *object, NUVEC *start, NUVEC *end) {
    i32 joint;
    if (FindSlamOrigin_UseCPosFn != NULL && FindSlamOrigin_UseCPosFn(object)) {
        start->x = object->collision_position.x;
        start->z = object->collision_position.z;
    } else {
        joint = object->character_data->game_character->streak_joints[0][0];
        if (joint == -1 || object->origin_joint_ready == 0 || object->character_model == NULL ||
            object->character_model->points_of_interest[joint] == NULL) {
            start->x = object->position.x;
            start->z = object->position.z;
        } else {
            start->x = object->player.locator_matrices[joint].m30;
            start->z = object->player.locator_matrices[joint].m32;
        }
    }
    start->y = object->floor_height;
    if (end != NULL) {
        joint = object->character_data->game_character->streak_joints[0][1];
        if (joint == -1 || object->origin_joint_ready == 0 || object->character_model == NULL ||
            object->character_model->points_of_interest[joint] == NULL) {
            *end = *start;
        } else {
            *end = object->player.locator_matrices[joint].translation;
        }
    }
}

extern "C" i32 ObjLandReady(GAMEOBJECT *object) {
    i32 context = object->player.character_context;
    if ((CInfo[context].flags & 0x1004) != 0 &&
        (ZipUpLandCombatRollContext == -1 || context != ZipUpLandCombatRollContext || object->player.context_phase >= 1)) {
        if (ZipUpWallShuffleContext != -1 && context == ZipUpWallShuffleContext) {
            return 0;
        }
        return 1;
    }
    return 0;
}

i32 UseFallAnim(GAMEOBJECT *object) {
    if ((CInfo[object->player.character_context].flags & 8) != 0 && LEGOACT_FALL != -1 &&
        object->character_model->model_data_b[LEGOACT_FALL] != NULL) {
        return 1;
    }
    return 0;
}
