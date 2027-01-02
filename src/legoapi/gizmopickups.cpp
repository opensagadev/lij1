// legoapi/gizmopickups.cpp: ported from saga-pc.
#include <new>
#include "batman.h"
#include "gameapi/edptl.h"
#include "gameapi/edtools/edfile.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    f32 COINMSGTIME = 1.0f;
}

extern "C" {
    char *GizmoPickup_OutputName = "Collected";
}

typedef struct PICKUP_RESET_PROGRESS { // size 0x100
    u32 collected[16];                 // 0x00
    u32 enabled[16];                   // 0x40
    u32 visible[16];                   // 0x80
    u32 activated[16];                 // 0xc0
} PICKUP_RESET_PROGRESS;

f32 COINMAGNETSCALE = 3.0f;
static PICKUP_TYPE_SYSTEM *GizmoPickupSys = &GizmoPickupSys_Game;
char g_unk009386d4[4] = "sgb";
char g_unk009386d8[3] = "hm";
char g_unk009386dc[8] = "sgbhmrp";
char g_unk009386e4[4] = "\0c";
i32 g_unk009386e8 = 1;

static i32 FindPickupTypeIndex(u8 type_code) {
    i32 index;
    for (index = 0; index < GizmoPickupSys->type_count; ++index) {
        if (GizmoPickupSys->types[index].letter == type_code) {
            return index;
        }
    }
    return 0;
}

extern "C" i32 GizmoPickup_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    return (gizmo->pickup->flags >> 3) & 1;
}

extern "C" char *GizmoPickup_GetOutputName(GIZMO *gizmo, i32 output) {
    return GizmoPickup_OutputName;
}

extern "C" i32 GizmoPickup_GetNumOutputs(GIZMO *unused) {
    return 1;
}

extern "C" void GizmoPickup_Activate(GIZMO *gizmo, i32 active) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    GIZMOPICKUP *pickup;
    GIZMOPICKUP *group_pickup;
    GIZMO_PICKUP_TYPE *type;
    i32 index;
    if (gizmo == NULL) {
        return;
    }
    pickup = (GIZMOPICKUP *)gizmo->object;
    pickup->state_enabled = active != 0;
    if (active != 0) {
        SuperCounter_ActivateGizmoPickup(gizmo, pickup);
        if (pickup->state_enabled) {
            pickup->state_activated = 1;
            if (pickup->state_alternate_type && GizmoPickupSys->alternate_type != -1) {
                type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
            } else {
                type = &GizmoPickupSys->types[pickup->type_index];
            }
            if (!(ChallengeMode && !(type->flags & 0x20)) && !(!ChallengeMode && (type->flags & 0x20)) && Mission_Active(NULL) == NULL) {
                if (type->activation_sfx_name != NULL) {
                    PlaySfx(type->activation_sfx_name, &pickup->position);
                }
                if (type->debris_id != -1) {
                    if (pickup->state_alternate_type) {
                        AddGameDebris(world->game_debris_sys, GizmoPickupSys->types[GizmoPickupSys->gizmo_type_id].debris_id,
                                      &pickup->position);
                    } else {
                        AddGameDebris(world->game_debris_sys, type->debris_id, &pickup->position);
                    }
                }
            }
        }
    }
    if (pickup->activation_group == 0) {
        return;
    }
    group_pickup = world->pickup_runtime_sys->pickups;
    for (index = 0; index < world->pickup_runtime_sys->pickup_count; ++index, ++group_pickup) {
        if (group_pickup->activation_group == pickup->activation_group) {
            group_pickup->state_enabled = active;
            group_pickup->state_visible = active;
        }
    }
}

extern "C" void *GizmoPickups_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
    return GizmoBufferAlloc(buffer, end, 0x100);
}

extern "C" void GizmoPickups_ClearProgress(void *owner, void *progress_ptr) {
    PICKUP_PROGRESS *progress = (PICKUP_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->reserved, 0, sizeof(progress->reserved));
}

// from lb1 gameapi/unk_006334c0.cpp
void GizmoPickups_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    PICKUP_RESET_PROGRESS *progress = (PICKUP_RESET_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->activated, 0, sizeof(progress->activated));
    if (world == NULL) {
        return;
    }
    GIZMOPICKUP *pickup = world->pickup_runtime_sys->pickups;
    if (pickup != NULL) {
        for (i32 i = 0; i < world->pickup_runtime_sys->pickup_count; i++, pickup++) {
            if (i >= 512) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!pickup->state_visible) {
                progress->visible[word] &= ~bit;
            }
            if (!pickup->state_enabled) {
                progress->enabled[word] &= ~bit;
            }
            if (pickup->state_collected) {
                progress->collected[word] |= bit;
            }
            if (pickup->state_activated) {
                progress->activated[word] |= bit;
            }
        }
    }
}

static void SetAreaPickupScale(i32 area) {
    u32 flags;
    AreaPickupScale = 1.0f;
    if (area < 0 || area >= AREACOUNT) {
        return;
    }
    flags = ADataList[area].flags;
    if ((flags & AREAFLAG_NOPICKUPGRAVITY) != 0) {
        AreaPickupScale = 6.0f;
        return;
    }
    if ((flags & AREAFLAG_VEHICLE_AREA) != 0) {
        AreaPickupScale = BonusArea != 0 ? 3.0f : 5.0f;
    }
}

static void AdjustPickupDrawDistance(i32 version, i32 area, f32 *distance) {
    if (version > 6) {
        return;
    }
    if (version <= 5 && *distance < 10.0f) {
        *distance = 10.0f;
    }
    if (area >= 0 && area < AREACOUNT && (ADataList[area].flags & AREAFLAG_VEHICLE_AREA) != 0 && (f64)*distance < 100.0) {
        *distance = 100.0f;
    }
}

// from lb1 gameapi/unk_006334c0.cpp
extern "C" void SetAreaPickupGravity(i32 area, i32 level) {
    AreaPickupGravity = -6.0f;
    if (area >= 0 && area < AREACOUNT) {
        u32 flags = ADataList[area].flags;
        if ((flags & 0x200) && !(LDataList[level].flags & 0x400000)) {
            AreaPickupGravity = 0.0f;
        } else if (flags & 1) {
            AreaPickupGravity = -20.0f;
        }
    }
}

extern "C" void *GizmoPickups_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    world->giz_buffer.addr = (world->giz_buffer.addr + 3u) & ~3u;
    world->pickup_runtime_sys = (struct GIZMOPICKUPRUNTIMESYS_s *)world->giz_buffer.addr;
    world->giz_buffer.addr += sizeof(struct GIZMOPICKUPRUNTIMESYS_s);
    memset(world->pickup_runtime_sys, 0, sizeof(struct GIZMOPICKUPRUNTIMESYS_s));
    world->pickup_runtime_sys->draw_distance = 10.0f;
    SetAreaPickupScale(world->area_index);
    world->pickup_runtime_sys->pickup_scale = AreaPickupScale;
    SetAreaPickupGravity(world->area_index, world->level_idx);
    if (world->current_level->max_pickups > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 3u) & ~3u;
        world->pickup_runtime_sys->pickups = (GIZMOPICKUP *)world->giz_buffer.addr;
        world->giz_buffer.addr += world->current_level->max_pickups * sizeof(GIZMOPICKUP);
    }
    world->giz_buffer.addr = (world->giz_buffer.addr + 3u) & ~3u;
    world->pickup_runtime_sys->temporary_pickups = (GIZMOPICKUP *)world->giz_buffer.addr;
    world->giz_buffer.addr += 64 * sizeof(GIZMOPICKUP);
    return world->pickup_runtime_sys;
}

extern "C" void GizmoPickup_SetVisibility(GIZMO *gizmo, i32 visible) {
    GIZMOPICKUP *pickup;
    if (gizmo != NULL) {
        pickup = (GIZMOPICKUP *)gizmo->object;
        pickup->state_visible = visible != 0;
    }
}

static void GizmoPickups_Reset(WORLDINFO *world, GIZMOPICKUP *pickup) {
    f32 floor;
    pickup->type_index = (u8)FindPickupTypeIndex(pickup->type_code);
    NewTerrPlatformsOff();
    floor = GameShadow(NULL, &pickup->position, 5.0f, -1);
    pickup->floor = floor;
    if ((f64)pickup->floor != GameObjectNearFloorNoFloorHeight) {
        if (pickup->floor >= pickup->position.y) {
            pickup->floor = LevelConfigFarDistance;
        } else {
            FindAnglesZX(&ShadNorm, &pickup->shadow_x, &pickup->shadow_z);
        }
    }
    pickup->flags = (pickup->flags & ~0x18) | 7;
    if (GizmoPickupSys->types[pickup->type_index].random_model_count > 0) {
        i32 random = qrand();
        pickup->model_variant = (u8)(random / (65535 / GizmoPickupSys->types[pickup->type_index].random_model_count + 1));
    } else {
        pickup->model_variant = 0;
    }
    pickup->room = world->current_gscn != NULL ? NuPortalWhichRoom(world->current_gscn, &pickup->position) : -1;
    pickup->rotation = (u16)qrand();
    pickup->timer = 0.0f;
    pickup->flags = (pickup->flags & ~GIZMOPICKUP_STATE_ALTERNATE_TYPE) | GIZMOPICKUP_STATE_DRAW_VISIBLE;
}

extern "C" void GizmoPickups_ResetAll(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    PICKUP_RESET_PROGRESS *progress = (PICKUP_RESET_PROGRESS *)progress_ptr;
    struct GIZMOPICKUPRUNTIMESYS_s *system;
    GIZMOPICKUP *pickup;
    i32 index;
    for (index = 0; index < GizmoPickupSys->type_count; ++index) {
        GizmoPickupSys->types[index].shadow_extent_x =
            GizmoPickupSys->types[index].draw_distance * GizmoPickupSys->types[index].shadow_radius_x;
        GizmoPickupSys->types[index].shadow_extent_z =
            GizmoPickupSys->types[index].draw_distance * GizmoPickupSys->types[index].shadow_radius_z;
    }
    if (world == NULL) {
        return;
    }
    system = world->pickup_runtime_sys;
    pickup = system->pickups;
    if (pickup != NULL) {
        for (index = 0; index < world->pickup_runtime_sys->pickup_count; ++index, ++pickup) {
            GizmoPickups_Reset(world, pickup);
            if (progress != NULL && index < 512) {
                i32 word = index / 32;
                u32 bit = 1u << (index & 31);
                pickup->state_visible = (progress->visible[word] & bit) != 0;
                pickup->state_enabled = (progress->enabled[word] & bit) != 0;
                pickup->state_collected = (progress->collected[word] & bit) != 0;
                pickup->state_activated = (progress->activated[word] & bit) != 0;
                if ((pickup->config_flags & 1) != 0 && !pickup->state_activated) {
                    pickup->state_enabled = 0;
                    pickup->state_visible = 0;
                }
            } else if ((pickup->config_flags & 1) != 0) {
                pickup->state_enabled = 0;
                pickup->state_visible = 0;
            }
            if (GizmoPickupSys->gizmo_type_id != -1 && pickup->type_index == GizmoPickupSys->gizmo_type_id && Game_LevelSave != NULL) {
                if (SuperStory != 0) {
                    pickup->flags |= GIZMOPICKUP_STATE_ALTERNATE_TYPE;
                } else {
                    i32 saved_index;
                    for (saved_index = 0; saved_index < Game_LevelSave[world->level_idx].minikit_count; ++saved_index) {
                        if (NuStrICmp(pickup->name, Game_LevelSave[world->level_idx].minikit_names[saved_index]) == 0) {
                            pickup->flags |= GIZMOPICKUP_STATE_ALTERNATE_TYPE;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (world->pickup_runtime_sys->temporary_pickups != NULL) {
        memset(world->pickup_runtime_sys->temporary_pickups, 0, 0xb00);
    }
}

extern "C" NUVEC *GizmoPickup_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &gizmo->pickup->position;
}

extern "C" i32 GizmoPickups_Load(void *world_ptr, void *unused) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    GIZMOPICKUP *pickup;
    i32 version;
    i32 index;
    if (world->pickup_runtime_sys->pickup_count == 0) {
        version = EdFileReadInt();
        world->pickup_runtime_sys->pickup_count = EdFileReadInt();
        if (version >= 3) {
            world->pickup_runtime_sys->total_score = EdFileReadInt();
        }
        if (version >= 5) {
            world->pickup_runtime_sys->draw_distance = EdFileReadFloat();
            world->pickup_runtime_sys->pickup_scale = EdFileReadFloat();
            if (version > 5) {
                AreaPickupScale = world->pickup_runtime_sys->pickup_scale;
            } else {
                SetAreaPickupScale(world->area_index);
                world->pickup_runtime_sys->pickup_scale = AreaPickupScale;
            }
        } else {
            AreaPickupScale = 1.0f;
            world->pickup_runtime_sys->pickup_scale = 1.0f;
        }
        AdjustPickupDrawDistance(version, world->area_index, &world->pickup_runtime_sys->draw_distance);
        SetAreaPickupGravity(world->area_index, world->level_idx);
        pickup = world->pickup_runtime_sys->pickups;
        for (index = 0; index < world->pickup_runtime_sys->pickup_count; ++index, ++pickup) {
            EdFileRead(pickup->name, sizeof(pickup->name));
            EdFileReadNuVec(&pickup->position);
            pickup->type_flags[0] = (u8)EdFileReadChar();
            if (version >= 2) {
                pickup->type_flags[1] = (u8)EdFileReadChar();
            }
            if (version >= 4) {
                pickup->activation_group = (u8)EdFileReadChar();
            }
        }
        return 1;
    }
    return 0;
}

/* Studs the level's placed pickups are worth (TotalLevelCoinTally). */
u32 GizmoPickups_TotalScore(WORLDINFO *world) {
    struct GIZMOPICKUPRUNTIMESYS_s *system = world->pickup_runtime_sys;
    GIZMOPICKUP *pickup = system->pickups;
    u32 score = 0;
    i32 i;
    if (pickup != NULL) {
        for (i = 0; i < system->pickup_count; i++, pickup++) {
            score += GizmoPickupSys->types[pickup->type_index].score;
        }
    }
    return score;
}

i32 GizmoPickup_NumberOfType(WORLDINFO *world, i32 type, u8 filter) {
    GIZMOPICKUPRUNTIMESYS_s *system = world->pickup_runtime_sys;
    GIZMOPICKUP *pickup = system->pickups;
    i32 count = 0;
    i32 i;
    if (filter == 0 && type == -1) {
        return 0;
    }
    i = system->pickup_count;
    if (i > 0) {
        do {
            if (filter != 0) {
                if (pickup->type_code == filter) {
                    ++count;
                }
            } else if (pickup->type_index == type) {
                ++count;
            }
            ++pickup;
        } while (--i != 0);
    }
    return count;
}

GIZMOPICKUP *GizmoPickup_FindByName(WORLDINFO *world, char *name) {
    GIZMOPICKUP *pickup;
    i32 index;
    if (world != NULL && name != NULL) {
        pickup = world->pickup_runtime_sys->pickups;
        if (pickup != NULL) {
            for (index = 0; index < world->pickup_runtime_sys->pickup_count; ++index, ++pickup) {
                if (NuStrICmp(pickup->name, name) == 0) {
                    return pickup;
                }
            }
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_006334c0.cpp
extern "C" void GizmoPickup_TurnOnPickup(GIZMOPICKUP *pickup, i32 on) {
    if (pickup != NULL) {
        if (on != 0) {
            pickup->state_enabled = 1;
            pickup->state_visible = 1;
            pickup->state_activated = 1;
        } else {
            pickup->state_enabled = 0;
            pickup->state_visible = 0;
        }
    }
}

i32 GizmoPickup_BeenTurnedOn(GIZMOPICKUP *pickup) {
    return pickup != NULL ? pickup->flags >> 7 : 0;
}

void GizmoPickups_PostLoad(void *a, void *b) {
}

GIZMOPICKUP *GizmoPickup_InBox(WORLDINFO *world, i32 type_index, NUVEC *minimum, NUVEC *maximum) {
    GIZMOPICKUPRUNTIMESYS_s *runtime = world->pickup_runtime_sys;
    GIZMOPICKUP *pickup = runtime->pickups;
    GIZMO_PICKUP_TYPE *type;
    f32 radius;
    NUVEC low;
    NUVEC high;
    i32 index;
    if (pickup == NULL) {
        return NULL;
    }
    type = &GizmoPickupSys->types[type_index];
    if (type->disabled != 0) {
        return NULL;
    }
    radius = type->shadow_extent_x * AreaPickupScale;
    low.x = minimum->x - radius;
    high.x = maximum->x + radius;
    low.y = minimum->y - radius;
    high.y = maximum->y + radius;
    low.z = minimum->z - radius;
    high.z = maximum->z + radius;
    for (index = 0; index < runtime->pickup_count; ++index, ++pickup) {
        if (pickup->type_index != type_index) {
            continue;
        }
        if ((pickup->flags & GIZMOPICKUP_STATE_ENABLED) == 0) {
            continue;
        }
        if ((pickup->flags & GIZMOPICKUP_STATE_VISIBLE) == 0) {
            continue;
        }
        if ((pickup->flags & GIZMOPICKUP_STATE_COLLECTED) != 0) {
            continue;
        }
        if (low.x > pickup->position.x || pickup->position.x > high.x || low.z > pickup->position.z || pickup->position.z > high.z ||
            low.y > pickup->position.y || pickup->position.y > high.y) {
            continue;
        }
        return pickup;
    }
    return NULL;
}

static GIZMOPICKUP *GizmoPickups_CollideList(GAMEOBJECT *object, GIZMOPICKUP *pickups, i32 count) {
    i32 collide_2d;
    i32 coin_magnet;
    i32 index;
    f32 collide_scale;
    f32 scaled_pickup;
    f32 normal_pickup;
    f32 radius_x;
    f32 radius_y;
    f32 dx;
    f32 dz;
    f32 radius;
    GIZMO_PICKUP_TYPE *type;
    GIZMOPICKUP *pickup;
    if (pickups == NULL) {
        return NULL;
    }
    collide_2d = (object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0 && VehicleArea != 0;
    collide_scale = 0.0f;
    if (GizmoPickups_Collide2DFn != NULL) {
        collide_scale = GizmoPickups_Collide2DFn(object);
        if (collide_scale != 0.0f) {
            collide_2d = 1;
        }
    }
    coin_magnet = Cheats_CheckFlags(CHEAT_STUD_MAGNET) != 0 || object->player.powerup_time > 0.0f;
    normal_pickup = AreaPickupScale;
    scaled_pickup = normal_pickup;
    if (coin_magnet) {
        scaled_pickup = COINMAGNETSCALE * normal_pickup;
    }
    if (collide_scale != 0.0f) {
        scaled_pickup *= collide_scale;
    }
    if (collide_2d && VehicleArea != 0) {
        scaled_pickup += scaled_pickup;
    }
    pickup = pickups;
    for (index = 0; index < count; ++index, ++pickup) {
        type = &GizmoPickupSys->types[pickup->type_index];
        if ((type->flags & 0x10) != 0 || (pickup->flags & GIZMOPICKUP_STATE_ACTIVE) == 0 ||
            (pickup->flags & GIZMOPICKUP_STATE_COLLECTED) != 0 || (pickup->flags & GIZMOPICKUP_STATE_ENABLED) == 0 ||
            (pickup->state_drawn == 0 && (pickup->type_flags[1] & 4) == 0)) {
            continue;
        }
        if (pickup->state_alternate_type != 0 && GizmoPickupSys->alternate_type != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
        }
        if (type->disabled != 0) {
            continue;
        }
        if ((pickup->type_flags[1] & 4) != 0) {
            return pickup;
        }
        if (type->score > 0) {
            radius_x = type->shadow_extent_x * scaled_pickup;
            if (coin_magnet) {
                radius_y = type->shadow_extent_z * scaled_pickup;
            } else {
                radius_y = type->shadow_radius_z * scaled_pickup;
            }
        } else {
            radius_x = type->shadow_extent_x * normal_pickup;
            if (coin_magnet) {
                radius_y = type->shadow_extent_z * normal_pickup;
            } else {
                radius_y = type->shadow_radius_z * normal_pickup;
            }
        }
        if (object->collision_min.x > pickup->position.x + radius_x || object->collision_max.x < pickup->position.x - radius_x ||
            object->collision_min.z > pickup->position.z + radius_x || object->collision_max.z < pickup->position.z - radius_x) {
            continue;
        }
        if (!collide_2d) {
            if (object->collision_min.y > pickup->position.y + radius_y || object->collision_max.y < pickup->position.y - radius_y) {
                continue;
            }
            if (object->player.rider == NULL) {
                if (SphereSphereOverlapScaleY(&pickup->position, radius_x, radius_y, &object->collision_position, object->collision_radius,
                                              object->bounds_half_height)) {
                    return pickup;
                }
                continue;
            }
        }
        dx = pickup->position.x - object->collision_position.x;
        dz = pickup->position.z - object->collision_position.z;
        radius = radius_x + object->bounds_radius;
        if (!(dx * dx + dz * dz >= radius * radius)) {
            return pickup;
        }
    }
    return NULL;
}

GIZMOPICKUP *GizmoPickups_Collide(WORLDINFO *world, GAMEOBJECT *object, i32 unused) {
    GIZMOPICKUP *pickup;
    i32 temporary;
    i32 type_index;
    if (world == NULL || (object->flags_1f8 & 0x40000) != 0) {
        return NULL;
    }
    pickup = GizmoPickups_CollideList(object, world->pickup_runtime_sys->temporary_pickups, 64);
    if (pickup != NULL) {
        temporary = 1;
    } else {
        temporary = 0;
        pickup = GizmoPickups_CollideList(object, world->pickup_runtime_sys->pickups, world->pickup_runtime_sys->pickup_count);
    }
    if (pickup != NULL) {
        pickup->flags |= GIZMOPICKUP_STATE_COLLECTED;
        if (temporary) {
            pickup->flags &= ~GIZMOPICKUP_STATE_ACTIVE;
        }
        type_index = (pickup->flags & GIZMOPICKUP_STATE_ALTERNATE_TYPE) != 0 && GizmoPickupSys->alternate_type != -1
                         ? GizmoPickupSys->alternate_type
                         : pickup->type_index;
        if (GizmoPickupSys->types[type_index].collection_sfx_name != NULL) {
            PlaySfx(GizmoPickupSys->types[type_index].collection_sfx_name, &pickup->position);
        }
        if (GizmoPickupSys->types[type_index].collect_fn != NULL) {
            GizmoPickupSys->types[type_index].collect_fn(world, pickup, type_index, object, 0);
        }
        if ((GizmoPickupSys->types[type_index].flags & 0x40) != 0) {
            ++AreaGlobals.special_pickups_collected;
        }
        return pickup;
    }
    return NULL;
}

struct nuvec_s;

struct nuvec_s;

struct nuvec_s;
f32 AreaPickupScale = 0;
f32 (*GizmoPickups_Collide2DFn)(GAMEOBJECT *) = NULL;
