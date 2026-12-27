// legoapi/gizturret.cpp: ported from saga-pc (tools/mapping/port.py).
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

typedef struct TURRET_ANIM_DATA { // size 0x4
    u8 flags;                     // 0x0
    u8 role;                      // 0x1
    i16 platform_id;              // 0x2
} TURRET_ANIM_DATA;

typedef struct {      // size 0x70
    u32 enabled[2];   // 0x00
    u32 visible[2];   // 0x08
    u32 reward[2];    // 0x10
    u32 fired[2];     // 0x18
    u32 stopped[2];   // 0x20
    u32 completed[2]; // 0x28
    u8 timers[64];    // 0x30
} TURRET_PROGRESS;

extern "C" {
    void GizTurrets_ClearProgress(void *owner, void *progress_ptr) {
        TURRET_PROGRESS *progress = (TURRET_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->reward, 0, sizeof(progress->reward));
        memset(progress->fired, 0, sizeof(progress->fired));
        memset(progress->stopped, 0, sizeof(progress->stopped));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->timers, 255, sizeof(progress->timers));
    }

    GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name) {
        GIZTURRET_s *turret = NULL;
        if (system != NULL && name != NULL) {
            turret = system->turrets;
            for (i32 i = 0; i < system->count; ++i, ++turret) {
                if (NuStrICmp(turret->name, name) == 0) {
                    return turret;
                }
            }
        }
        return turret;
    }

    void GizTurrets_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        TURRET_PROGRESS *progress = (TURRET_PROGRESS *)progress_ptr;
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)data;
        GIZTURRET_s *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->reward, 0, sizeof(progress->reward));
        memset(progress->fired, 0, sizeof(progress->fired));
        memset(progress->stopped, 0, sizeof(progress->stopped));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->timers, 255, sizeof(progress->timers));

        record = system->turrets;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (!record->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!record->active) {
                progress->enabled[word] &= ~bit;
            }
            if (record->aim_locked) {
                progress->reward[word] |= bit;
            }
            if (record->aim_at_fixed_angles) {
                progress->fired[word] |= bit;
            }
            if (record->update_disabled) {
                progress->stopped[word] |= bit;
            }
            if (record->reward_released) {
                progress->completed[word] |= bit;
            }
            progress->timers[index] = record->state;
        }
    }

    i32 GizTurrets_BoltHitPlat(WORLDINFO *world, void *system_pointer, BOLT *bolt, u8 *hit_flags) {
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_pointer;
        GIZTURRET_s *turret;
        GAMEANIMOBJ *animation;
        BOLTTYPE *type;
        i32 count;
        i32 index;
        i32 damage;
        i32 player;

        if (system != NULL) {
            count = system->count;
            turret = system->turrets;
            for (index = 0; index < count; ++index, ++turret) {
                if (!turret->visible || !turret->active ||
                    (turret->flags & (TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED)) != 0 || !turret->has_platform) {
                    continue;
                }
                animation = turret->anim_set->objects;
                while (animation != NULL) {
                    if (animation->turret_data->platform_id == bolt->hit_platform) {
                        type = BoltType_FindByID(bolt->type_id, world);
                        if (bolt->owner != NULL && (turret->behavior_flags & TURRET_RIDER_BOLTS_ONLY) != 0 &&
                            bolt->owner->player.rider == NULL) {
                            damage = 0;
                        } else if (bolt->owner != NULL && (turret->behavior_flags & TURRET_PLAYER_BOLTS_ONLY) != 0 &&
                                   (bolt->owner->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
                            damage = 0;
                        } else {
                            damage = type->damage;
                        }
                        player = bolt->owner != NULL ? bolt->owner->player_index : -1;
                        GizTurrets_Hit(world, turret, &bolt->position, player, damage);
                        return 1;
                    }
                    animation = animation->next;
                }
            }
        }
        return 0;
    }

    i32 GizTurrets_BoltHit(WORLDINFO *world, void *system_pointer, GAMEOBJECT *object, NUVEC *points, i32 point_count, f32 radius,
                           NUVEC *minimum, NUVEC *maximum, BOLT *bolt, i32 hit_type, u8 *hit_flags) {
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_pointer;
        GIZTURRET_s *turret;
        GIZTURRET_s *best = NULL;
        BOLTTYPE *type;
        GAMEOBJECT *owner;
        NUVEC *centre;
        NUVEC *origin;
        NUVEC normal;
        f32 turret_radius;
        f32 distance;
        f32 best_distance = 1000000000.0f;
        i32 index;
        i32 point;
        i32 player;
        if (system != NULL) {
            turret = system->turrets;
            for (index = 0; index < system->count; ++index, ++turret) {
                if (!turret->visible || !turret->active ||
                    (turret->flags & (TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED)) != 0 ||
                    turret->primary_anim_obj == NULL || turret->has_platform) {
                    continue;
                }
                turret_radius = NuSpecialGetOriginRadius(&turret->primary_anim_obj->special);
                centre = NuSpecialGetDrawPos(&turret->primary_anim_obj->special);
                if (maximum->x < centre->x - turret_radius) {
                    continue;
                }
                if (minimum->x > centre->x + turret_radius) {
                    continue;
                }
                if (maximum->z < centre->z - turret_radius) {
                    continue;
                }
                if (minimum->z > centre->z + turret_radius) {
                    continue;
                }
                if (maximum->y < centre->y - turret_radius) {
                    continue;
                }
                if (minimum->y > centre->y + turret_radius) {
                    continue;
                }
                for (point = point_count - 1; point >= 0; --point) {
                    if (SphereSphereOverlap(centre, turret_radius, &points[point], radius) != 0) {
                        origin = object != NULL ? &object->collision_position : &points[point];
                        distance = NuVecDistSqr(origin, centre, NULL);
                        if (distance < best_distance) {
                            best_distance = distance;
                            best = turret;
                        }
                        break;
                    }
                }
            }
        }
        if (best != NULL) {
            if (hit_type != BLOWUP_HIT_BATARANG && hit_type != BLOWUP_HIT_CARRIED && bolt != NULL) {
                (void)BoltType_FindByID(bolt->type_id, WORLD);
                (void)Cheats_CheckFlags(CHEAT_DOUBLE_BOLT_DAMAGE);
            }
            type = BoltType_FindByID(bolt->type_id, world);
            owner = bolt->owner;
            player = owner != NULL ? owner->player_index : -1;
            if (GizTurrets_Hit(world, best, &bolt->position, player, type->damage) != 0) {
                if (object != NULL) {
                    NewRumble(object->player.pad->bound_pad, 0.4f, 0);
                    GameCam_HitJudder();
                }
            } else {
                NuVecSub(&normal, &best->position, &bolt->position);
                NuVecNorm(&normal, &normal);
                Bolt_AddDeflectedBolt(bolt, &bolt->direction, &normal, hit_flags);
            }
            if (BoltSys->stop_targeting != NULL) {
                BoltSys->stop_targeting(object, points);
            }
            return 1;
        }
        return 0;
    }
}
