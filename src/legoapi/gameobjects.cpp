// legoapi/gameobjects.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/numath/nufloat.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

SAGA_DEFINE_VUVEC_CONSTANTS()

/* A copy of the 33-DWORD script cohort (script processor plus takeover link), without extending the
   packet. Held as words so the copy is one block move and the local is not treated as a /GS buffer. */

/* Bitfield view of flags_1fc: bit 7 marks a player-controlled object, bit 8 an AI-driven one. */

f32 Unk_InlineUser_005af2a0(f32 f) {
    return NuFabs(f);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_005af2c0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_005af360(i32 angle) {
    return NuCosApprox(angle);
}

void ClearGameObjects(APIOBJECTSYS *system) {
    memset(Obj, 0, sizeof(GAMEOBJECT) * 64);
    APIObjectDestroyAll(system);
    HIGHGAMEOBJECT = 0;
}

static void RecomputeHighGameObject(void) {
    i32 index;
    HIGHGAMEOBJECT = 0;
    for (index = 0; index < 64; ++index) {
        if ((Obj[index].flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0) {
            HIGHGAMEOBJECT = index + 1;
        }
    }
}

GAMEOBJECT *AddGameObject(void) {
    GAMEOBJECT *object = APIObjectCreate(WORLD->object_sys);
    u64 identity;
    if (object != NULL) {
        object->flags_1fc_word |= APIOBJECT_FLAG_IN_USE | APIOBJECT_FLAG_CHARACTER;
        object->origin_scale = 1.0f;
        object->collision_scale = 1.0f;
        object->reflection_height = 2000000.0f;
        object->sock_index = -1;
        object->movement_mode = 2;
        identity = (u64)1 << object->object_id;
        object->collision_identity_mask[0] = (u32)identity;
        object->roof_height = 2000000.0f;
        object->collision_identity_mask[1] = (u32)(identity >> 32);
        object->water_height = 2000000.0f;
        object->layer_mask = 1;
        object->floor_height = 2000000.0f;
        object->roof_surface_id = -1;
        object->ground_layer = -1;
        object->floor_surface = -1;
        RecomputeHighGameObject();
        ((APIOBJECT *)object)->owner = object;
        object->ai_packet.owner = object;
        ((APIOBJECT *)object)->ai = &object->ai_packet;
        object->ai_area_mask[0] = 0;
        object->ai_area_mask[1] = 0;
        return object;
    }
    return NULL;
}

struct GameObject_s {
    u8 pad0[0x50 - 0x0];
    struct CHARACTERMODEL_s *p50;
    struct characterdata_s *p54;
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x74 - 0x68];
    nuvec_s previous_velocity;
    nuvec_s collision_position;
    nuvec_s v8c; // 0x8c
    u8 pad98[0xa8 - 0x98];
    f32 scale;
    u8 padac[0xb4 - 0xac];
    f32 scaled_height;
    numtx_s world;
    u8 padf8[0x178 - 0xf8];
    nuvec_s collision_min;
    nuvec_s collision_max;
    nuvec_s upper_position;
    nuvec_s lower_position;
    nuvec_s collision_origin;
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0x1dc - 0x1c0];
    f32 radius;
    f32 height; // 0x1e0
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;
    u32 flags1fc;
    u8 pad200[0x21c - 0x200];
    f32 f21c;
    u8 pad220[0x244 - 0x220];
    u16 pitch_angle;
    u16 movement_angle;
    u16 roll_angle;
    u8 pad24a[0x24c - 0x24a];
    char b24c;
    i8 ground_flags;
    u8 pad24e[0x24f - 0x24e];
    i8 ground_layer;
    u8 pad250[0x251 - 0x250];
    i8 surface;
    u8 pad252[0x257 - 0x252];
    char b257;
    u8 b258;
    u8 pad259[0x3dc - 0x259];
    nuvec_s v3dc;
    u8 pad3e8[0x92c - 0x3e8];
    PLAYERSUSPENSION suspension[4];
    nuvec_s external_force;
    nuvec_s launch_origin;
    u8 pad964[0x9a8 - 0x964];
    struct TECHNO_s *techno;
    u8 pad9ac[0x9b4 - 0x9ac];
    u16 saved_pitch;
    u8 pad9b6[0x9b8 - 0x9b6];
    u16 saved_roll;
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char b9db;
    u8 b9c6;
    u8 pad9c7[0x9cc - 0x9c7];
    u32 context_variant_flags;
    u8 pad9d0[0xb80 - 0x9d0];
    numtx_s locator_matrices[20];
    u8 pad1080[0x1108 - 0x1080];
    nuvec_s suspension_normal;
    u8 pad1114[0x1198 - 0x1114];
    f32 f1198;
    u8 pad119c[0x11e4 - 0x119c];
    f32 terrain_origin_floor_offset;
    u8 pad11e8[0x1288 - 0x11e8];
    u32 flags130c;
    u32 flags128c;
    u8 pad1290[0x1370 - 0x1290];
    u32 flags140c;
    u8 pad1374[0x13b0 - 0x1374];
    nuvec_s surface_normal;
    u8 pad13bc[0x1488 - 0x13bc];
    f32 bottom1488;
    f32 top148c;
    u8 pad1490[0x14fa - 0x1490];
    u16 shadow_pitch;
    u16 shadow_roll;
    u16 surface_pitch;
    u16 surface_roll;
    u16 tilt_target_pitch;
    u16 tilt_target_roll;
    u8 pad1506[0x151d - 0x1506];
    u8 b151d;
    u8 b151e;
    u8 pad151f[0x152e - 0x151f];
    i16 safe_platform_id; // 0x152e
    u8 pad1530[0x1560 - 0x1530];
    nuvec_s saved_position; // 0x1560
    u8 pad156c[0x15b0 - 0x156c];
};

struct NuDynamicLight {
    unsigned int data[0x12f0 / 4];
    static void destroy(NuDynamicLight *light);
};

extern "C" void DestroySnakeBody(GameObject_s *object);

struct Unk_AIPacketObj {
    u8 pad0[0x25c - 0x0];
};

typedef Unk_AIPacketObj APIOBJECT_s;
void RecomputeHighGameObject();

struct GameObjectLight_s {
    NuDynamicLight *light;
};

struct Unk_GameObject112c {
    u8 pad0[0x5a - 0x0];

    union {
        u16 flags5a;
        u16 runtime_flags;
    }; // 0x5a
};

// from lb1 legogame/unk_005be5b0.cpp
void RemoveGameObject(GameObject_s *object, i32 unused) {
    if (object == NULL) {
        return;
    }
    GameObject_s *other = (GameObject_s *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other++) {
        (*(u64 *)((u8 *)(other) + 0x1f0)) &= ~(*(u64 *)((u8 *)(object) + 0x1e8));
        (*(u64 *)((u8 *)(other) + 0x270)) &= ~((u64)1 << (*(u8 *)((u8 *)(object) + 0x259)));
        (*(u64 *)((u8 *)(other) + 0x1330)) &= ~((u64)1 << (*(u8 *)((u8 *)(object) + 0x259)));
        (*(u64 *)((u8 *)(other) + 0x1338)) &= ~((u64)1 << (*(u8 *)((u8 *)(object) + 0x259)));
        if ((*(GameObject_s **)((u8 *)(other) + 0x1144)) == object) {
            (*(GameObject_s **)((u8 *)(other) + 0x1144)) = NULL;
        }
    }
    if ((*(Unk_GameObject112c **)((u8 *)(object) + 0x1114)) != NULL) {
        (*(Unk_GameObject112c **)((u8 *)(object) + 0x1114))->runtime_flags &= ~1;
    }
    for (i32 j = 0; j < 2; j++) {
        if (((GameObjectLight_s *)((u8 *)(object) + 0x1268))[j].light != NULL) {
            NuDynamicLight::destroy(((GameObjectLight_s *)((u8 *)(object) + 0x1268))[j].light);
            ((GameObjectLight_s *)((u8 *)(object) + 0x1268))[j].light = NULL;
        }
    }
    if ((*(i32 *)((u8 *)(object) + 0x1264)) != -1) {
        rtlDynamicFree((*(i32 *)((u8 *)(object) + 0x1264)));
        (*(i32 *)((u8 *)(object) + 0x1264)) = -1;
    }
    DestroySnakeBody(object);
    APIObjectDestroy(WORLD->object_sys, (GAMEOBJECT *)object);
    RecomputeHighGameObject();
}

i32 HIGHGAMEOBJECT = 0;
void (*GameObjectDimensionsExtraFn)(GAMEOBJECT *) = 0;

void GameObjectDimensions(GAMEOBJECT *object) {
    PLAYERCHARACTERCONFIG *config;
    if (object->use_model_origin > 0 && object->player.shield_scale == 1.0f) {
        config = object->character_data->game_character;
        if (config->collision_origin_joint != -1 && object->character_model->points_of_interest[config->collision_origin_joint] != NULL &&
            object->origin_joint_ready != 0) {
            f32 radius = object->character_data->game_character->collision_origin_radius * object->collision_scale;
            object->bounds_half_height = radius;
            object->bounds_radius = radius;
            goto extra;
        }
    }
    object->bounds_radius = object->collision_radius;
    object->bounds_half_height = object->collision_half_height;
extra:
    if (GameObjectDimensionsExtraFn != NULL) {
        GameObjectDimensionsExtraFn(object);
    }
}

void ScaleGameObject(GAMEOBJECT *object) {
    CHARACTERDATA *character = object->character_data;
    object->scaled_radius = character->scaled_radius * object->origin_scale;
    object->collision_radius = object->collision_radius_unscaled * object->origin_scale;
    object->collision_half_height = object->collision_radius * object->collision_y_scale;
    object->scaled_height = (character->top - character->bottom) * object->collision_scale;
}

void GetTopBot(GAMEOBJECT *object) {
    CHARACTERDATA *character = object->character_data;
    object->character_bottom = character->bottom;
    object->character_top = character->top;
    if (object->collision_radius_unscaled == 0.0f) {
        object->collision_y_scale = 0.0f;
    } else {
        object->collision_y_scale =
            (f32)((f64)(object->character_top - object->character_bottom) / ((f64)object->collision_radius_unscaled * 2.0));
    }
}

extern "C" void TerrainPlatGetMtx(i32 index, numtx_s **previous, numtx_s **current);
extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unklb1x009ca98c;

// from lb1 legogame/unk_005be5b0.cpp
void SetToLastSafePos(GameObject_s *object) {
    nuvec_s position;
    if (object->safe_platform_id != -1) {
        numtx_s *previous = NULL;
        numtx_s *current = NULL;
        TerrainPlatGetMtx(object->safe_platform_id, &previous, &current);
        position = *(nuvec_s *)&current->m30;
        position.y += 5.0f;
        f32 height = GameShadow(NULL, &position, g_unklb1x009ca98c, -1);
        if (height != 2000000.0f) {
            position.y = height;
        }
    } else {
        position = object->last_safe_position;
    }
    object->v8c = position;
    object->saved_position = object->position = object->v8c;
}

i32 UnderPlayerControl(GAMEOBJECT *object) {
    if ((object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return 1;
    }
    if (object->player.takeover_source != NULL && (object->player.takeover_source->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return 1;
    }
    return 0;
}

GAMEOBJECT *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only) {
    GAMEOBJECT *object = Obj;
    i32 i;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0) {
            continue;
        }
        if (vehicle_only != 0 && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0) {
            continue;
        }
        if (required_flags != 0 && (object->flags_1f8 & required_flags) != required_flags) {
            continue;
        }
        if (character_id != -1 && object->id != character_id) {
            continue;
        }
        if (alive_only != 0 && (object->dead != 0 || (CInfo[object->player.character_context].flags & 0x8000) != 0)) {
            continue;
        }
        if (non_level_only != 0 && object->level_object_index != -1) {
            continue;
        }
        return object;
    }
    return NULL;
}

GAMEOBJECT *FindNearestGameObject(NUVEC *position, GAMEOBJECT *exclude, u32 required_flags, f32 radius, f32 extra_radius, i32 animation,
                                  i32 character_id, i32 player_index, f32 *distance_squared, i32 horizontal_only,
                                  i32 (*filter)(GAMEOBJECT *)) {
    f32 radius_squared = radius * radius;
    GAMEOBJECT *nearest = NULL;
    f32 nearest_distance = 100000000.0f;
    GAMEOBJECT *object = Obj;
    i32 i;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        f32 x;
        f32 y;
        f32 z;
        f32 distance;
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
            object->dead != 0 || (object->player.flags_e20 & 0x20) || (CInfo[object->player.character_context].flags & 0x8000)) {
            continue;
        }
        if (character_id != -1 && object->id != character_id) {
            continue;
        }
        if (player_index >= 0) {
            if (player_index < 2) {
                if ((object->player_index) != player_index) {
                    continue;
                }
            } else if (player_index == 99) {
                if ((object->player_index) == -1) {
                    continue;
                }
            } else if (player_index == 100) {
                if ((object->player_index) != -1) {
                    continue;
                }
            }
        }
        if (exclude && object == exclude) {
            continue;
        }
        if (required_flags && (object->character_data->model_flags & required_flags) != required_flags) {
            continue;
        }
        if (animation != -1 && object->character_model->model_data_b[animation] == NULL) {
            continue;
        }
        if (filter && !filter(object)) {
            continue;
        }
        x = object->collision_position.x - position->x;
        y = object->collision_position.y - position->y;
        z = object->collision_position.z - position->z;
        if (horizontal_only) {
            distance = x * x + z * z;
        } else {
            distance = x * x + y * y + z * z;
        }
        if (exclude) {
            if (radius_squared <= 0.0f || distance < radius_squared) {
                f32 combined_radius = exclude->collision_radius + object->collision_radius + extra_radius;
                if (distance < combined_radius * combined_radius && distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = object;
                }
            }
        } else if ((radius_squared <= 0.0f || distance < radius_squared) && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = object;
        }
    }
    if (nearest && distance_squared) {
        *distance_squared = nearest_distance;
    }
    return nearest;
}

// from lb1 legogame/unk_005be5b0.cpp
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range, GameObject_s *exclude) {
    range *= range;
    GameObject_s *nearest = NULL;
    GameObject_s *object = (GameObject_s *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->b257 == 0 && !(object->flags130c & 0x20) &&
            object != exclude && (object->flags140c & 0x20000000) && !(CInfo[object->b9db].flags & 0x8000)) {
            f32 distance = NuVecXZDistSqr(&object->position, position, NULL);
            if (distance < range) {
                range = distance;
                nearest = object;
            }
        }
    }
    return nearest;
}

i32 GameObjectNearFloor(GAMEOBJECT *object, f32 height, f32 *distance) {
    f32 tolerance;
    f32 floor_distance;

    if (!(height > 0.0f)) {
        height = 0.0f;
    }
    tolerance = height * NuTimeBarSlotWidth;
    if ((f64)object->floor_height != GameObjectNearFloorNoFloorHeight) {
        height = (f32)(((f64)object->collision_radius / 0.22499999403953552) * tolerance);
        if (height < tolerance) {
            height = tolerance;
        }
        floor_distance = object->collision_min.y - object->floor_height;
        if (distance != NULL) {
            *distance = floor_distance;
        }
        return height > floor_distance;
    }
    if (distance != NULL) {
        *distance = LevelConfigFarDistance;
    }
    return 0;
}

void GameObjectToCameraDistances() {
    i32 object_index;
    const NUVEC camera_position = GameCam->position;
    GAMEOBJECT *object = Obj;
    for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index, ++object) {
        f32 dx;
        f32 dy;
        f32 dz;
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0) {
            continue;
        }
        if ((object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0) {
            continue;
        }

        dx = camera_position.x - object->position.x;
        dy = camera_position.y - object->position.y;
        dz = camera_position.z - object->position.z;
        object->ai_update_distance = NuFsqrt(dx * dx + dy * dy + dz * dz);
    }
}
