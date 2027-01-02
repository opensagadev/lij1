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
extern "C" {
    i32 g_unk00933c68 = -1;
    i32 g_unk00933c6c = -1;
    i32 g_unk00933c70 = -1;
}
i32 g_unk00933cec = -1;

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

struct CharConfig5afe30 {
    u8 pad0[0x195];
    i8 shield_locator;    // 0x195
    u8 pad196;            // 0x196
    i8 collision_locator; // 0x197
};

struct CHARACTERMODEL_s {
    i16 model_id;                   // 0x00
    u8 flags;                       // 0x02
    u8 load_state;                  // 0x03
    struct NUHGOBJ_EVAL *hierarchy; // 0x04
    void **animation_configs;       // 0x08
    void **animations;              // 0x0c
    void **model_data_c;            // 0x10
    void *points_of_interest[20];   // 0x14
};

extern f32 FRAMETIME;

// from lb1 batman/unk_005be590.cpp
extern "C" void GameObjectOrigin(struct gameobject_s *object_) {
    GameObject_s *object = (GameObject_s *)object_;
    i32 locator;
    object->flags1f8 |= 0x100;
    if (object->b151d > 0 && (locator = ((CharConfig5afe30 *)object->p54->game_character)->collision_locator) != -1 &&
        object->p50 != NULL && object->p50->points_of_interest[locator] != NULL) {
        if (object->flags128c & 0x10) {
            object->collision_position.x = object->locator_matrices[locator].m30 + object->previous_velocity.x * FRAMETIME;
            object->collision_position.y = object->locator_matrices[locator].m31 + object->previous_velocity.y * FRAMETIME +
                                           (object->bottom1488 + object->top148c) * object->scale * 0.5f;
            object->collision_position.z = object->locator_matrices[locator].m32 + object->previous_velocity.z * FRAMETIME;
        } else {
            object->collision_position.x = 0.0f;
            object->collision_position.y = -object->bottom1488;
            object->collision_position.z = 0.0f;
            NuVecMtxRotate(&object->collision_position, &object->collision_position, &object->world);
            NuVecAdd(&object->collision_position, &object->collision_position, &object->position);
        }
        object->collision_position.x += object->previous_velocity.x * FRAMETIME;
        object->collision_position.y += object->previous_velocity.y * FRAMETIME;
        object->collision_position.z += object->previous_velocity.z * FRAMETIME;
    } else if (object->b151d > 0 && object->f1198 == 1.0f && ((CharConfig5afe30 *)object->p54->game_character)->shield_locator != -1 &&
               object->p50->points_of_interest[((CharConfig5afe30 *)object->p54->game_character)->shield_locator] != NULL &&
               object->b258 != 0) {
        object->collision_position =
            *(nuvec_s *)&object->locator_matrices[((CharConfig5afe30 *)object->p54->game_character)->shield_locator].m30;
    } else {
        object->flags1f8 ^= 0x100;
        object->collision_position.x = object->position.x + object->previous_velocity.x * FRAMETIME;
        object->collision_position.y =
            object->position.y + object->previous_velocity.y * FRAMETIME + (object->bottom1488 + object->top148c) * object->scale * 0.5f;
        object->collision_position.z = object->position.z + object->previous_velocity.z * FRAMETIME;
    }
    object->collision_min.x = object->collision_position.x - object->radius;
    object->collision_max.x = object->radius + object->collision_position.x;
    object->collision_min.z = object->collision_position.z - object->radius;
    object->collision_max.z = object->radius + object->collision_position.z;
    f32 bottom = ((GameObject_s *)object_)->collision_position.y - object->height;
    object->collision_min.y = bottom;
    f32 top = object->height + object->collision_position.y;
    object->collision_max.y = top;
    object->upper_position.x = object->position.x + object->previous_velocity.x * FRAMETIME;
    object->upper_position.y = top;
    object->upper_position.z = object->position.z + object->previous_velocity.z * FRAMETIME;
    object->lower_position.x = object->position.x + object->previous_velocity.x * FRAMETIME;
    object->lower_position.y = bottom;
    object->lower_position.z = object->position.z + object->previous_velocity.z * FRAMETIME;
    object->collision_origin.x = object->position.x + object->previous_velocity.x * FRAMETIME;
    object->collision_origin.y = bottom + object->previous_velocity.y * FRAMETIME;
    object->collision_origin.z = object->position.z + object->previous_velocity.z * FRAMETIME;
    object->v3dc = object->collision_origin;
    u64 flags = CInfo[object->b9db].flags;
    if (flags & 0x2000000000) {
        object->v3dc.y = object->external_force.y;
    } else if ((flags & 0x80000) && !(object->context_variant_flags & 0x1000)) {
        object->v3dc.y += (f32)(top - bottom);
    } else if (flags & 0x100000) {
        object->v3dc = object->position;
    } else {
        object->v3dc.y = object->v3dc.y - object->terrain_origin_floor_offset;
        if (object->v3dc.y < object->f21c && object->f21c < object->collision_origin.y + object->scaled_height) {
            object->v3dc.y = object->f21c;
        }
    }
}

struct GAMECHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special; // 0x104
    u32 layer_mask;         // 0x108
    u32 layer_mask_medium;  // 0x10c
    u32 layer_mask_low;     // 0x110
    u32 layer_mask_dead;    // 0x114
    u32 ride_layers_off;    // 0x118
    f32 mediumres_swapdist; // 0x11c
    f32 lowres_swapdist;    // 0x120
    u32 shadow_locators;    // 0x124
    u32 thrust_locators;    // 0x128
    u8 pad12c[0x17c - 0x12c];
    u32 splat_locators;        // 0x17c
    f32 ai_update_distance[4]; // 0x180
    u8 ai_update_interval[4];  // 0x190
    i16 sfx_misc[6];           // 0x194
    i16 sfx_punch_hit;         // 0x1a0
    i16 sfx_beepbeep;          // 0x1a2
    i16 sfx_phobia;            // 0x1a4
    i16 s1a6;                  // 0x1a6
    i16 weapon_model;          // 0x1a8
    i16 default_items[5];      // 0x1aa
    i16 rider_action;          // 0x1b4
    u16 coin_value;            // 0x1b6
    u8 pad1b8[0x1dc - 0x1b8];
    i8 defined_locators[0x10];  // 0x1dc
    i8 weapon_locator[4];       // 0x1ec
    i8 weapon_shoot_locator[4]; // 0x1f0
    i8 streak_joints[4][2];     // 0x1f4
    i8 hand_locators[2];        // 0x1fc
    i8 grapple_locator[2];      // 0x1fe
    i8 shield_locator;          // 0x200
    i8 head_locator;            // 0x201
    i8 collision_locator;       // 0x202
    i8 thingy_locator;          // 0x203
    i8 helmet_locator;          // 0x204
    i8 hat_locator;             // 0x205
    i8 throw_locator;           // 0x206
    i8 ride_locator;            // 0x207
    i8 poo_locator;             // 0x208
    u8 pad209[0x21c - 0x209];
    i8 boost_locator; // 0x21c

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x21d

    u8 wheel_pivot;    // 0x21e
    u8 pad21f;         // 0x21f
    u8 phobias;        // 0x220
    u8 chatter_delay;  // 0x221
    i8 security_guard; // 0x222
    u8 layer_count;    // 0x223
};

extern f32 FRAMETIME;
void Unk636440(GameObject_s *obj, f32 *m, nuvec_s *out);
struct ClimbType_s;

struct TERRSURFACE_s {
    char name[16]; // 0x00
    f32 f0;        // 0x10
    u32 flags;     // 0x14
    i16 sfx;       // 0x18
    i16 padA;      // 0x1a
};
extern struct TERRSURFACE_s SurfaceTypes[32];
extern i32 g_unk00933c74;
extern i32 g_unklb1x00ac9580;
extern i32 g_unk00933d00;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;
extern i16 g_unk009349c0;
extern i16 g_unk00934b74;
f32 FUN_004b85e0(GameObject_s *obj, f32 *out);
i32 RotDiff(u16 current, u16 target);
void FUN_0059fe20(GameObject_s *obj, f32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)

// from lb1 batman/unk_005be590.cpp
extern "C" void GameObjectRotation(struct gameobject_s *object_, i32 mode) {
    struct GameObject_s *object = (struct GameObject_s *)object_;
    GAMECHARACTERDATA_s *game;
    u16 x;
    u16 z;
    u16 target_x;
    u16 target_z;
    u32 flags;
    i32 vehicle;
    i32 magnet;
    i32 sliding;
    i32 grapple;
    i32 alignment;
    i32 reflection;
    nuvec_s direction;

    if (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->four_point_suspension) {
        nuvec_s normal;
        nuvec_s corner[3];
        nuvec_s first_edge;
        nuvec_s second_edge;
        nuvec_s points[4];
        nuvec_s offsets[4];
        nuvec_s base;
        nuvec_s sample;
        PLAYERSUSPENSION *suspension = &object->suspension[0];
        f32 drop = object->position.y - object->v8c.y;
        f32 rate = drop / FRAMETIME;
        f32 height;
        f32 size;
        f32 width;
        i32 index;
        Unk636440(object, (f32 *)offsets, NULL);
        size = NuFabs(((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->wheel_front_z -
                      ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->wheel_back_z);
        width = NuFabs(((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->wheel_front_x -
                       ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->wheel_back_x);
        if (width > size) {
            size = width;
        }
        size *= 0.5;
        base.x = object->position.x;
        base.y = object->bottom1488 * object->scale + object->position.y;
        base.z = object->position.z;
        for (index = 0; index < 4; ++index, ++suspension) {
            NuVecRotateY(&points[index], &offsets[index], object->movement_angle);
            NuVecAdd(&points[index], &points[index], &base);
            sample.x = points[index].x;
            sample.y = base.y;
            sample.z = points[index].z;
            height = GameShadow(object, &sample, size, -1);
            if (height == 2000000.0f) {
                suspension->height = base.y;
                suspension->velocity = drop / FRAMETIME;
            } else {
                suspension->height = suspension->height + drop;
                f64 gravity = FRAMETIME * -5.0;
                suspension->velocity += gravity;
                suspension->height += suspension->velocity * FRAMETIME;
                if (suspension->height < height) {
                    suspension->height = height;
                    suspension->velocity = rate;
                }
                height = base.y - object->radius * 2.0f;
                if (suspension->height < height) {
                    suspension->height = height;
                    suspension->velocity = rate;
                } else {
                    height = object->radius * 3.0 + base.y;
                    if (suspension->height > height) {
                        suspension->height = height;
                        suspension->velocity = rate;
                    }
                }
            }
            corner->x = points[index].x;
            corner->y = suspension->height;
            corner->z = points[index].z;
        }
        normal = v000;
        for (index = 0; index < 4;) {
            i32 next_index = (index + 1) % 4;
            i32 after_index = (next_index + 1) % 4;
            corner->x = points[index].x;
            corner->y = object->suspension[index].height;
            corner->z = points[index].z;
            corner[1].x = points[next_index].x;
            corner[1].y = object->suspension[next_index].height;
            corner[1].z = points[next_index].z;
            corner[2].x = points[after_index].x;
            corner[2].y = object->suspension[after_index].height;
            corner[2].z = points[after_index].z;
            NuVecSub(&first_edge, &corner[1], &corner[0]);
            NuVecSub(&second_edge, &corner[2], &corner[0]);
            NuVecCross(&first_edge, &first_edge, &second_edge);
            NuVecAdd(&normal, &normal, &first_edge);
            index++;
        }
        NuVecScale(&normal, &normal, 0.25f);
        if (normal.y > 0.0f) {
            NuVecNorm(&object->suspension_normal, &normal);
        }
    }

    if (g_unk00933cec != -1 && object->b9db == g_unk00933cec) {
        vehicle = 1;
    } else {
        vehicle = 0;
    }

    if (((*(u8 *)&object->flags1fc) & 4) == 0) {
        if (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->four_point_suspension && !vehicle) {
            FindAnglesZX(&object->suspension_normal, &object->surface_pitch, &object->surface_roll);
        } else if (object->surface_normal.x != 0.0f || object->surface_normal.y != 1.0f || object->surface_normal.z != 0.0f) {
            FindAnglesZX(&object->surface_normal, &object->surface_pitch, &object->surface_roll);
        } else {
            object->surface_roll = 0;
            object->surface_pitch = 0;
        }
    }

    temp_zrot = object->surface_pitch;
    temp_xrot = object->surface_roll;
    x = temp_zrot;
    z = temp_xrot;
    game = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character);
    flags = game->flags13c;
    sliding = (flags & 0x200) != 0 && g_unk00933c74 != -1 && object->b9db == g_unk00933c74;
    magnet = (flags & 0x10000000) != 0 && (g_unk00933c68 != -1 || g_unk00933c6c != -1 || g_unk00933c70 != -1) &&
             object->b9db == g_unk00933c68 && (g_unk00934b74 == -1 || object->context_animation != g_unk00934b74) &&
             (g_unk009349c0 == -1 || object->context_animation != g_unk009349c0);
    grapple = g_unk00933c5c != -1 && (object->b9db == g_unk00933c5c || object->b9db == g_unk00933c60 || object->b9db == g_unk00933c64) &&
              object->context_phase == 0;
    alignment = 0;
    if (object->b151e == 2 &&
        (((((CHARACTERDATA *)object->p54)->model_flags & 0x100) != 0 && !vehicle) || ((flags & 0x200000) != 0 && !vehicle) || sliding)) {
        f32 hover = (((CHARACTERDATA *)object->p54)->model_flags & 0x2000) != 0 ? FUN_004b85e0(object, NULL) : game->hover_height;
        if (hover > 0.0f) {
            if (object->f21c != 2000000.0) {
                f32 limit = 2.5 * hover;
                f32 fraction = object->collision_min.y - object->f21c;
                if (fraction < hover) {
                    fraction = 1.0f;
                } else if (limit > fraction) {
                    fraction = 1.0f - (fraction - hover) / (limit - hover);
                } else {
                    fraction = 0.0f;
                }
                x = (u16)((f32)RotDiff(0, temp_zrot) * fraction);
                z = (u16)((f32)RotDiff(0, temp_xrot) * fraction);
            } else {
                x = z = 0;
            }
            alignment = 2;
        } else if (object->ground_flags != 0 ||
                   (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->four_point_suspension && !vehicle) ||
                   sliding) {
            alignment = 1;
        } else if ((((CHARACTERDATA *)object->p54)->model_flags & 0x100) != 0 && (g_unk00933cec == 0 || object->b9db != g_unk00933cec) &&
                   ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->hover_height == 0.0f &&
                   (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->flags13c & 0x100) != 0 &&
                   object->f21c != 2000000.0) {
            f32 vertical_gap = object->collision_min.y - object->f21c;
            if (vertical_gap < object->height) {
                alignment = 1;
            }
        }
    }

    reflection = (((CHARACTERDATA *)object->p54)->model_flags & 0x2000) != 0 &&
                 ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->hover_height > 0.0f &&
                 (object->ground_layer == 7 || object->ground_layer == 0x10) && object->b24c == -1;

    if (mode == 1) {
        object->shadow_pitch = x;
        object->shadow_roll = z;
        if (alignment != 0) {
            if (magnet) {
                if ((g_unk00934b74 != -1 && object->context_animation == g_unk00934b74) ||
                    (g_unk009349c0 != -1 && object->context_animation == g_unk009349c0)) {
                    object->pitch_angle = 0;
                    object->roll_angle = 0;
                } else {
                    object->pitch_angle = object->saved_pitch;
                    object->roll_angle = object->saved_roll;
                }
            } else if (grapple) {
                FUN_0059fe20(object, &direction.x);
                NuVecSub(&direction, &direction, &object->collision_position);
                FindAnglesZX(&direction, &object->pitch_angle, &object->roll_angle);
            } else if (reflection) {
                object->pitch_angle = object->tilt_target_pitch;
                object->roll_angle = object->tilt_target_roll;
            } else if (!(alignment == 2 || object->surface_normal.y > NuCosApprox(0x2000))) {
                object->pitch_angle = 0;
                object->roll_angle = 0;
            } else {
                object->pitch_angle = x;
                object->roll_angle = z;
            }
        } else {
            object->pitch_angle = object->roll_angle = 0;
        }
    } else if (mode == 2) {
        if (object->shadow_pitch != object->surface_pitch) {
            object->shadow_pitch = SeekRot(object->shadow_pitch, x, 8.0f);
        }
        if (object->shadow_roll != object->surface_roll) {
            object->shadow_roll = SeekRot(object->shadow_roll, z, 8.0f);
        }
        if (object->b151e == 2) {
            if (magnet) {
                if ((g_unk00934b74 != -1 && object->context_animation == g_unk00934b74) ||
                    (g_unk009349c0 != -1 && object->context_animation == g_unk009349c0)) {
                    object->pitch_angle = target_x = 0;
                    object->roll_angle = target_z = 0;
                } else {
                    target_x = object->saved_pitch;
                    target_z = object->saved_roll;
                }
            } else if (grapple) {
                FUN_0059fe20(object, &direction.x);
                NuVecSub(&direction, &direction, &object->collision_position);
                FindAnglesZX(&direction, &target_x, &target_z);
            } else if (reflection) {
                target_x = object->tilt_target_pitch;
                target_z = object->tilt_target_roll;
            } else if (alignment == 2 || (alignment != 0 && object->surface_normal.y > NuCosApprox(0x2000))) {
                target_x = x;
                target_z = z;
            } else {
                target_z = 0;
                target_x = 0;
            }

            if (object->pitch_angle != target_x) {
                object->pitch_angle = SeekRot(object->pitch_angle, target_x, 8.0f);
            }
            if (object->roll_angle != target_z) {
                object->roll_angle = SeekRot(object->roll_angle, target_z, 8.0f);
            }
        }
    }
}
