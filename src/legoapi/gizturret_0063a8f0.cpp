// legoapi/gizturret_0063a8f0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <stdio.h>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "legoapi/gizmos/traps/gizturrets.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    static i32 GizTurretPointWithinBounds(GIZTURRET_s *turret, NUVEC *position) {
        NUVEC local;
        if (turret->behavior_flags & TURRET_BOUNDED) {
            NuVecSub(&local, position, &turret->opponent_origin);
            NuVecRotateY(&local, &local, -turret->y_rotation);
            if (local.x > turret->opponent_bounds.x) {
                return 0;
            }
            if (local.x < -turret->opponent_bounds.x) {
                return 0;
            }
            if (local.y > turret->opponent_bounds.y) {
                return 0;
            }
            if (local.y < 0.0f) {
                return 0;
            }
            if (local.z > turret->opponent_bounds.z) {
                return 0;
            }
            if (local.z < -turret->opponent_bounds.z) {
                return 0;
            }
        }
        return 1;
    }

    void GizTurrets_OpponentSelection(GIZTURRETSYS_s *system, i32 goody_count, APIOBJECT **goodies, i32 baddy_count, APIOBJECT **baddies) {
        GIZTURRET_s *turret;
        APIOBJECT **candidates;
        GAMEOBJECT *candidate;
        GAMEOBJECT *selected;
        i32 count;
        i32 index;
        f32 distance;
        f32 selected_distance = 1000000000.0f;
        u32 flags;
        u32 candidate_flag;
        if (system == NULL || system->count == 0) {
            return;
        }
        system->opponent_cursor = (i8)(system->opponent_cursor + 1);
        if (system->opponent_cursor >= system->count) {
            system->opponent_cursor = 0;
        }
        turret = &system->turrets[system->opponent_cursor];
        if (turret->flags & 1) {
            return;
        }
        turret->opponent = NULL;
        if (!turret->visible || !turret->active ||
            (turret->flags & (TURRET_FLAG_AIM_LOCKED | TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED))) {
            return;
        }
        if (turret->behavior_flags & TURRET_TARGETS_BADDIES) {
            count = baddy_count;
            candidates = baddies;
        } else {
            count = goody_count;
            candidates = goodies;
        }
        if (count == 0 || candidates == NULL) {
            return;
        }
        selected = NULL;
        for (index = 0; index < count; ++index) {
            candidate = candidates[index]->owner;
            flags = turret->behavior_flags;
            if (!(flags & TURRET_CAMERA) && (candidate->character_data->model_flags & CHARACTER_MODEL_UNTARGETABLE)) {
                continue;
            }
            if ((flags & TURRET_TARGETS_RIDERS) && candidate->player.rider == NULL) {
                continue;
            }
            distance = NuVecDistSqr(&candidate->collision_position, &turret->opponent_origin, NULL);
            if (!(distance < turret->opponent_range * turret->opponent_range)) {
                continue;
            }
            if (!GizTurretPointWithinBounds(turret, &candidate->collision_position)) {
                continue;
            }
            flags = turret->behavior_flags;
            if (flags & 0x10) {
                if (selected != NULL) {
                    candidate_flag = candidate->character_data->model_flags & CHARACTER_MODEL_DROID;
                    if (!candidate_flag || (selected->character_data->model_flags & CHARACTER_MODEL_DROID)) {
                        if (candidate_flag != (selected->character_data->model_flags & CHARACTER_MODEL_DROID)) {
                            continue;
                        }
                        if (!(distance < selected_distance)) {
                            continue;
                        }
                    }
                }
            } else if (flags & 8) {
                if (selected != NULL) {
                    candidate_flag = (candidate->flags_1fc_word >> 7) & 1;
                    if (!candidate_flag || (selected->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE)) {
                        if (candidate_flag != ((selected->flags_1fc_word >> 7) & 1)) {
                            continue;
                        }
                        if (!(distance < selected_distance)) {
                            continue;
                        }
                    }
                }
            } else if (!(distance < selected_distance)) {
                continue;
            }
            selected = candidate;
            selected_distance = distance;
        }
        if (selected != NULL) {
            turret->opponent = selected;
            turret->opponent_type = 0;
        }
    }

    GIZTURRET_s *GizTurret_FindNearest(GIZTURRETSYS_s *system, NUVEC *position, GAMEOBJECT *object, f32 *distance_squared) {
        if (system != NULL) {
            GIZTURRET_s *turret = system->turrets;
            GIZTURRET_s *nearest = NULL;
            f32 best_distance = 1000000000.0f;
            f32 distance;
            for (i32 i = 0; i < system->count; ++i, ++turret) {
                if (!turret->visible) {
                    continue;
                }
                if (!turret->active) {
                    continue;
                }
                distance = NuVecDistSqr(position, &turret->position, NULL);
                if (distance < best_distance) {
                    nearest = turret;
                    best_distance = distance;
                }
            }
            if (distance_squared != NULL) {
                *distance_squared = best_distance;
            }
            return nearest;
        }
        return NULL;
    }

    void GizTurrets_Draw(WORLDINFO *world_pointer, void *system_pointer, f32 unused) {
        WORLDINFO *world = world_pointer;
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_pointer;
        GIZTURRET_s *turret;
        i32 index;
        if (system == NULL) {
            return;
        }
        turret = system->turrets;
        for (index = 0; index < system->count; ++index, ++turret) {
            if (!turret->visible || (turret->room_id >= 0 && world->rooms_visible_ptr[turret->room_id] == 0)) {
                continue;
            }
            if (turret->behavior_flags & TURRET_REFLECTION) {
                GameAnimSet_DrawReflection(turret->anim_set, 2, turret->reflection_alpha, NULL);
            }
        }
    }
}
