// legogame/traffic.cpp: ported from saga-pc.
#include <new>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Vehicle models a traffic system and one animation can name (TRAFFICANIMSYS_s.vehicles, TRAFFICANIM_s.vehicle_indices). */
enum traffic_limits { TRAFFIC_MAX_VEHICLES = 16 };

/* Room mask of a vehicle in every room: a room byte of 0xff in TRAFFICANIM_s.rooms. */
static const u32 TRAFFIC_ALL_ROOMS = 0xffffffffU;
i32 traffic_portalling = 1;

/* Moves an instance from the free list to the active list and starts it on the animation at the given frame; a
   vehicle index outside 0..15 picks a random vehicle of the animation. NULL when there is nothing to spawn. */
static TRAFFICANIMINSTANCE_s *TrafficAnimSys_Spawn(TRAFFICANIMSYS_s *system, TRAFFICANIM_s *animation, i32 vehicle_index, f32 frame) {
    TRAFFICANIMINSTANCE_s *instance = NULL;
    if (system != NULL && animation != NULL && animation->vehicle_count != 0) {
        instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->free_instances));
        if (instance != NULL) {
            NuLinkedListRemove(&system->free_instances, &instance->link);
            NuLinkedListAppend(&system->active_instances, &instance->link);
            instance->frame = frame;
            if (vehicle_index < 0 || vehicle_index >= TRAFFIC_MAX_VEHICLES) {
                vehicle_index = qrand() / (0xffff / animation->vehicle_count + 1);
            }
            instance->animation = animation;
            instance->vehicle_index = vehicle_index;
        }
    }
    return instance;
}

/* Returns an active instance to the free list. */
static TRAFFICANIMINSTANCE_s *TrafficAnimSys_Free(TRAFFICANIMSYS_s *system, TRAFFICANIMINSTANCE_s *instance) {
    if (system != NULL && instance != NULL) {
        NuLinkedListRemove(&system->active_instances, &instance->link);
        instance->link.next = NULL;
        NuLinkedListAppend(&system->free_instances, &instance->link);
    }
    return instance;
}

void TrafficAnimSys_Reset(TRAFFICANIMSYS_s *system) {
    i32 i;
    struct TRAFFICANIM_s *animation;
    i32 animation_index;
    NULISTHDR *free_list;
    NULISTHDR *active_list;
    if (system == NULL) {
        return;
    }
    free_list = &system->free_instances;
    memset(free_list, 0, sizeof(*free_list));
    active_list = &system->active_instances;
    memset(active_list, 0, sizeof(*active_list));
    memset(system->instances, 0, sizeof(system->instances));

    for (i = 0; i < 500; ++i) {
        NuLinkedListAppend(free_list, &system->instances[i].link);
    }

    animation = system->animations;
    for (animation_index = 0; animation_index < system->animation_count; ++animation_index, ++animation) {
        f32 frame = 0.0f;
        while (frame < animation->end_frame) {
            if (TrafficAnimSys_Spawn(system, animation, -1, frame) == NULL) {
                break;
            }
            frame += animation->frame_interval - animation->random_interval + animation->random_interval * 2.0f * NuRandFloat();
        }

        animation->next_spawn_time =
            animation->frame_interval - animation->random_interval + animation->random_interval * 2.0f * NuRandFloat();
    }
}

extern "C" void TrafficAnimSys_Update(TRAFFICANIMSYS_s *system) {
    struct TRAFFICANIMINSTANCE_s *instance;
    struct TRAFFICANIM_s *animation;
    i32 animation_index;
    if (system == NULL) {
        return;
    }

    instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->active_instances));
    while (instance != NULL) {
        TRAFFICANIMINSTANCE_s *next = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetNext(&system->active_instances, &instance->link));
        TRAFFICANIM_s *animation = instance->animation;
        instance->frame += animation->tfactor * FRAMETIME * 60.0f;
        if (instance->frame > animation->end_frame) {
            TrafficAnimSys_Free(system, instance);
        }
        instance = next;
    }

    animation = system->animations;
    for (animation_index = 0; animation_index < system->animation_count; ++animation_index, ++animation) {
        animation->next_spawn_time -= animation->tfactor * FRAMETIME * 60.0f;
        if (animation->next_spawn_time <= 0.0f) {
            TrafficAnimSys_Spawn(system, animation, -1, 0.0f);

            animation->next_spawn_time =
                animation->frame_interval - animation->random_interval + animation->random_interval * 2.0f * NuRandFloat();
        }
    }
}

extern "C" void TrafficAnimSys_Draw(TRAFFICANIMSYS_s *system) {
    i32 room;
    NUMTX matrix;
    if (system == NULL) {
        return;
    }

    if (traffic_portalling != 0) {
        struct TRAFFICANIMINSTANCE_s *instance;
        u32 visible_rooms = 0;
        for (room = 0; room < WORLD->current_gscn->portal_info.num_rooms && room < 32; ++room) {
            if (WORLD->rooms_visible_ptr[room] != 0) {
                visible_rooms |= 1U << room;
            }
        }

        instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->active_instances));
        while (instance != NULL) {
            i32 frame_index = (i32)((instance->frame - 1.0f) / instance->animation->room_frame_interval);
            if (frame_index < 256) {
                u32 animation_rooms;
                u8 room = instance->animation->rooms[frame_index];
                if (room == 0xff) {
                    animation_rooms = TRAFFIC_ALL_ROOMS;
                } else {
                    animation_rooms = 1U << room;
                }
                room = instance->animation->rooms[frame_index + 1];
                if (room == 0xff) {
                    animation_rooms = TRAFFIC_ALL_ROOMS;
                } else {
                    animation_rooms |= 1U << room;
                }

                if (animation_rooms == TRAFFIC_ALL_ROOMS || (visible_rooms & animation_rooms) != 0) {
                    EvalAnim(&instance->animation->special, instance->frame, &matrix, 1);
                    matrix.m31 += instance->animation->y_offset;
                    NuSpecialDrawAt(&system->vehicles[instance->vehicle_index], &matrix);
                }
            }

            instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetNext(&system->active_instances, &instance->link));
        }
    } else {
        TRAFFICANIMINSTANCE_s *instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->active_instances));
        while (instance != NULL) {
            TRAFFICANIM_s *animation = instance->animation;
            if (animation->disabled == 0) {
                EvalAnim(&animation->special, instance->frame, &matrix, 1);
                matrix.m31 += instance->animation->y_offset;
                NuSpecialDrawAt(&system->vehicles[instance->vehicle_index], &matrix);
            }
            instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetNext(&system->active_instances, &instance->link));
        }
    }
}

struct Unk659c10Inner {
    char pad0[0x84];
    u32 flags;
};

struct Unk659c10Obj {
    u8 pad0[0x5a - 0x0];
    i16 f5a;
    u8 pad5c[0x9a8 - 0x5c];
    Unk659c10Inner *f9a8;
    u8 pad9ac[0x9c5 - 0x9ac];
    char b9c5;
};

struct Unk_GameObject112c {
    u8 pad0[0x26 - 0x0];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x5c - 0x2c];
};

struct GameObject_s {
    u8 pad0[0x50 - 0x0];
    struct CHARACTERMODEL_s *p50;
    u8 pad54[0x5a - 0x54];
    i16 facing_angle; // 0x5a
    u8 pad5c[0x24c - 0x5c];
    char b24c; // 0x24c
    u8 pad24d[0x8b4 - 0x24d];
    nuvec_s contact_normal; // 0x8b4
    i8 contact_material[4]; // 0x8c0
    u8 pad8c4[0x988 - 0x8c4];
    f32 context_duration;
    u8 pad98c[0x9a8 - 0x98c];
    void *context_object;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 s9d0; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    char b9db; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 b9df; // 0x9c8
    u8 pad9c9[0x1114 - 0x9c9];
    Unk_GameObject112c *p112c; // 0x1114
    u8 pad1118[0x1214 - 0x1118];
    f32 f1214;
    u8 pad1218[0x1378 - 0x1218];

    union {
        u32 flags1414;

        struct {
            u32 : 2;
            u32 can_be_carried : 1;
            u32 : 3;
            u32 no_time_based_update : 1;
            u32 : 1;
            u32 awkward_shape_override : 1;
            u32 : 2;
            u32 ignore_slide_terrain : 1;
            u32 : 1;
            u32 spline_follow_terrain : 1;
            u32 use_one_at_once : 1;
            u32 : 8;
            u32 item_ignore_los : 1;
            u32 ignore_last_safe_path_pos : 1;
            u32 no_idle_speed : 1;
        };
    }; // 0x1378

    u8 pad137c[0x13a4 - 0x137c];
    nuvec_s target_velocity;
    u8 pad13b0[0x151c - 0x13b0];
    u8 contact_count; // 0x151c
    u8 pad151d[0x15b0 - 0x151d];
};

extern i32 g_unk009604bc;
extern i32 g_unk009604b8;
extern i32 g_unk00933c1c;
i32 ClimbType_Allowed(void *obj, u32 type);

struct Unk659a20Climb {
    u32 flags;
    char pad4[0x1c - 4];
};
struct ClimbType_s;

struct TERRSURFACE_s {
    u8 pad0[0x4 - 0x0];
    u32 flags; // 0x4
    u8 pad8[0x14 - 0x8];
    u32 flags_14;
    u8 pad18[0x1c - 0x18];
};
extern struct TERRSURFACE_s SurfaceTypes[32];
// The terrain code addresses the surface flags on their own (0x009623cc).
#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

f32 NuSinApprox(i32 angle);

struct GAMEPAD_s {
    u8 pad0[0x26 - 0x0];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x60 - 0x2c];
};

u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 NuAtan2D(f32 dx, f32 dy);
i32 RotDiff(u16 current, u16 target);
extern i16 g_unk0096192c;
extern i16 g_unk00961928;

// from lb1 gameapi/unk_00659930.cpp
i32 FUN_0062dad0(Unk659c10Obj *o, i32 *out_angle, i32 *out_type, i32 *out_diff, i32 force) {
    GameObject_s *obj = (GameObject_s *)o;
    i32 pushing_obstacle;
    i32 difference;
    u16 input_angle;
    u16 angle;
    if ((g_unk009604bc != -1 && obj->b9db == g_unk009604bc) || (g_unk009604b8 != -1 && obj->b9db == g_unk009604b8) ||
        (g_unk00933c1c != -1 && obj->b9db == g_unk00933c1c && obj->b9df == 9)) {
        pushing_obstacle = 1;
    } else {
        pushing_obstacle = 0;
    }
    if (((u8)obj->b24c != 0xff || (obj->flags1414 & 0x30000)) && (obj->p112c->input_magnitude > 0.0f || pushing_obstacle) &&
        obj->contact_count && ClimbType_Allowed(obj, obj->contact_material[0]) == 0 &&
        !(obj->contact_material[0] >= 0 && obj->contact_material[0] < 0x20 &&
          (((Unk659a20Climb *)ClimbTypes)[obj->contact_material[0]].flags & 0x800000)) &&
        NuFabs(obj->contact_normal.y) < NuSinApprox(0x78e3)) {
        input_angle = pushing_obstacle ? obj->facing_angle : GamePad_InputAngle((GameObject_s *)obj, (GAMEPAD_s *)obj->p112c);
        angle = NuAtan2D(obj->contact_normal.x, obj->contact_normal.z);
        difference = RotDiff(input_angle, angle);
        if (out_diff != NULL) {
            *out_diff = difference;
        }
        if (force || (difference = abs(difference)) > 0x4e38 ||
            (difference > 0x1555 && (u16)obj->s9d0 != 0xffff &&
             ((u16)obj->s9d0 == (u16)g_unk0096192c || (u16)obj->s9d0 == (u16)g_unk00961928))) {
            if (out_angle != NULL) {
                *(u16 *)out_angle = angle;
            }
            if (out_type != NULL) {
                *out_type = obj->contact_material[0];
            }
            return 1;
        }
    }
    if (out_type != NULL) {
        *out_type = -1;
    }
    return 0;
}

i32 FUN_0062dad0(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type, i32 *out_diff, i32 force);
extern i32 g_unk00933c34;
extern i32 g_unk009396d4;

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

f32 Unk_InlineUser_0062da00(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox_0062daa0(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0062daa0(i32 angle) {
    return NuCosApprox_0062daa0(angle);
}

// from lb1 gameapi/unk_00659930.cpp
void FUN_0062dca0(Unk659c10Obj *obj) {
    i32 base;
    if (FUN_0062dad0(obj, &base, 0, 0, 0)) {
        i32 v = 0;
        if (obj->f9a8 && g_unk00933c34 != -1 && obj->b9c5 == g_unk00933c34) {
            u32 fl = obj->f9a8->flags;
            if (fl & 0x40) {
                v = g_unk009396d4;
                if (fl & 1) {
                    v = -v;
                }
            }
        }
        obj->f5a = base + ((v + 180) << 16) / 360;
    }
}

struct Unk659d40Model {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct Unk659d40Part {
    char pad0[0x24];

    struct {
        char pad0[0xfc];
        u32 ffc;
    } *f24;
};

struct Unk659d40Obj {
    u8 gap0[0x50 - 0x0];
    Unk659d40Model *f50;
    Unk659d40Part *f54;
    u16 f58;
    u16 f5a;
    u8 gap5c[0x246 - 0x5c];
    u16 f246;
    u8 gap248[0x988 - 0x248];
    f32 f988;
    u8 pad98c[0x9ba - 0x98c];
    i16 f9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 b9c5;
    u8 pad9c6[0x1114 - 0x9c6];
    f32 *f1114;
    u8 pad1118[0x13a4 - 0x1118];
    f32 f13a4;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 f13ac;
    u8 pad13b0[0x151c - 0x13b0];
    u8 b151c;
    u8 pad151d[0x1520 - 0x151d];
};

// from lb1 gameapi/unk_00659930.cpp
static void FUN_0062dd20(Unk659d40Obj *obj) {
    if ((obj->f54->f24->ffc & 0x4000000) == 0) {
        obj->f5a = obj->f58 = obj->f246 = obj->f5a + 0x8000;
    }
    obj->b9c5 = (i8)0xff;
}

static f32 NuCosApprox(i32 angle);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
extern i16 g_unk00934a1c;

struct CHARACTERMODEL_s {
    u8 pad0[0xc - 0x0];
    void **animations;
    u8 pad10[0x6c - 0x10];
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern i16 g_unk00934a18;
extern i16 g_unk00934a14;
extern "C" i32 ZipUpWallShuffleContext;

// from lb1 gameapi/unk_00659900.cpp
i32 FUN_0062dd60(GameObject_s *obj, u16 input) {
    u16 ang = (*(u16 *)&obj->facing_angle);
    obj->target_velocity.x = NuSinApprox(ang);
    obj->target_velocity.z = NuCosApprox(ang);
    u16 side = (u16)(ang + 0x4000);
    f32 a = PushingTowardsAngle(input, side);
    f32 b = PushingTowardsAngle(input, (*(u16 *)&obj->facing_angle));
    f32 speed;
    if (((struct GAMEPAD_s *)obj->p112c)->input_magnitude != 0.0f) {
        f32 lim = NuSinApprox(0x6aaa);
        if (a > lim) {
            if (g_unk00934a1c != -1 && obj->p50->animations[g_unk00934a1c] != 0) {
                obj->s9d0 = g_unk00934a1c;
                speed = AnimSpeedZ(obj->p50, g_unk00934a1c);
            } else {
                speed = 0.5f;
            }
            obj->context_duration = 0.0f;
        } else if (a < -lim) {
            if (g_unk00934a18 != -1 && obj->p50->animations[g_unk00934a18] != 0) {
                obj->s9d0 = g_unk00934a18;
                speed = -AnimSpeedZ(obj->p50, g_unk00934a18);
            } else {
                speed = (-0.5f);
            }
            obj->context_duration = 0.0f;
        } else {
            if ((f64)b < NuSinApprox(0x5555)) {
                speed = 0.0f;
                obj->s9d0 = g_unk00934a14;
                obj->context_duration = obj->context_duration + FRAMETIME;
                if (obj->context_duration > 0.075f) {
                    FUN_0062dd20((struct Unk659d40Obj *)obj);
                    obj->context_duration = 0.0f;
                    return 0;
                }
            } else {
                speed = 0.0f;
                obj->s9d0 = g_unk00934a14;
                obj->context_duration = 0.0f;
            }
        }
    } else {
        speed = 0.0f;
        obj->s9d0 = g_unk00934a14;
        obj->context_duration = 0.0f;
    }
    if (obj->b9db == ZipUpWallShuffleContext && obj->contact_count == 0) {
        FUN_0062dd20((struct Unk659d40Obj *)obj);
    }
    if (speed != 0.0f) {
        obj->target_velocity.x = NuSinApprox(side) * speed + obj->target_velocity.x;
        obj->target_velocity.z = NuCosApprox(side) * speed + obj->target_velocity.z;
    }
    return 0;
}

struct PushCharacter {
    u8 gap0[0x54 - 0x0];
    f32 walk_speed;
    f32 run_speed;
    u8 pad5c[0xf0 - 0x5c];

    union {
        u32 flags13c;

        struct {
            u32 : 12;
            u32 b13c_12 : 1;
            u32 : 18;
            u32 b13c_31 : 1;
        };
    };

    u8 padf4[0x100 - 0xf4];

    union {
        u32 flags14c;

        struct {
            u32 : 21;
            u32 b14c_21 : 1;
        };
    };
};

struct PushCharacterData {
    char pad0[0x24];
    PushCharacter *character; // 0x24
};

struct PushAnimSet {
    char pad0[0x18];
    i32 state; // 0x18: 0 = at start, 2 = at end
};

struct PushObstacle {
    char pad0[0x34];
    PushAnimSet *anim_set; // 0x34
    char pad38[0x94 - 0x38];
    u32 flags94;
};

struct PushSpinner {
    char pad0[0x84];
    u32 state_flags; // 0x84
    char pad88[0x89 - 0x88];
    i8 room_index; // 0x89
    char pad8a[0x90 - 0x8a];
    f32 spin_timer; // 0x90
    char pad94[0xaa - 0x94];
    u8 baa;
};

typedef struct nupad_s {
    u8 pad0[0xa4 - 0x0];
} NUPAD;

struct PushPad {
    struct nupad_s *pad; // 0x00
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
};

struct PushObj {
    u8 gap0[0x8 - 0x0];
    char anim_packet[0x50 - 0x8];
    Unk659d40Model *model;
    PushCharacterData *data;
    u16 facing_angle;
    u16 movement_facing_angle;
    u8 gap5c[0x68 - 0x5c];
    nuvec_s velocity;
    u8 gap74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 gap8c[0x17c - 0x8c];
    f32 collision_min_y;
    u8 gap180[0x1fc - 0x180];

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 player_active : 1;
        };
    };

    u8 gap200[0x21c - 0x200];
    f32 floor_height;
    u8 gap220[0x22c - 0x220];
    f32 horizontal_velocity_magnitude;
    u8 gap230[0x246 - 0x230];
    u16 movement_angle;
    u8 gap248[0x24a - 0x248];
    i16 supporting_platform_id;
    i8 player_index;
    u8 ground_flags;
    u8 gap24e[0x251 - 0x24e];
    i8 floor_surface;
    u8 gap252[0x96c - 0x252];
    f32 obstacle_timer;
    u8 gap970[0x980 - 0x970];
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 f988;
    f32 airborne_action_timer;
    u8 gap990[0x9a8 - 0x990];

    union {
        PushObstacle *obstacle;
        PushSpinner *spinner;
    };

    u8 pad9ac[0x9b6 - 0x9ac];
    u16 takeover_start_angle;
    u16 h9b8;
    i16 context_animation;
    u8 pad9bc[0x9c1 - 0x9bc];
    u8 landing_followup;
    u8 pad9c2[0x9c5 - 0x9c2];
    i8 character_context;
    i8 context_variant;
    u8 pad9c7[0x9c8 - 0x9c7];
    u8 action_movement_state;
    u8 jump_sequence;
    u8 pad9ca[0x1114 - 0x9ca];
    PushPad *pad;
    u8 pad1118[0x1214 - 0x1118];
    f32 platform_push_timer;
    u8 pad1218[0x128c - 0x1218];
    u32 flags1310;
    u8 pad1290[0x1378 - 0x1290];
    u32 flags1414;
    u8 pad137c[0x1384 - 0x137c];
    u8 use_action;
    u8 pad1385[0x14dc - 0x1385];
    void *p14dc;
    u8 pad14e0[0x150c - 0x14e0];
    i16 character_id;
    u8 pad150e[0x1510 - 0x150e];
};

extern i32 g_unk009604a4;
void FUN_00659c90(Unk659d40Obj *obj);
i32 FUN_00659a20(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type, i32 *out_diff, i32 force);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);

struct Unk659fb0Info {
    char pad0[8];
    u64 flags;
};

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    u64 flags;
} CHARCONTEXTINFO;

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk009604dc;
extern u32 g_unk00933128;
extern u32 g_unk0095f72c;
extern i16 g_unk009619b4;

struct ANIMPACKET_s {
    u8 pad0[0x30 - 0x0];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 pad31[0x42 - 0x31];

    union {
        i16 overlay_animation;
        u16 frame;
    }; // 0x42

    u8 pad44[0x48 - 0x44];
};

void FUN_005cf760(char *obj, i32 type, i32 sfx);
void NewBuzzFrames(struct nupad_s *pad, i32 frames, i32);
void FUN_005d0bf0(char *obj, f32 x, f32 y);
void Unk005cf920(char *obj);
void FUN_00659fb0(GameObject_s *object);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern i16 g_unk00961930;
extern i32 g_unk009604b4;
typedef struct SPINNER_s SPINNER;
struct SPINNER_s *GizSpinner_Find(WORLDINFO_s *world, nuvec_s *position, i32 include_pushed);
struct Unk00659cc0Sys;

struct Unk00659cc0World {
    u8 gap0[0x2ad8 - 0x0];
    Unk00659cc0Sys *gizmoSys;
};

void FastWeaponIn(GameObject_s *object, i32 force_sound);
void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 curve, i32 mode);
extern i32 g_unk00960e40;
GIZOBSTACLE *GizObstacle_FindNearest(struct GIZOBSTACLESYS_s *sys, nuvec_s *position, GameObject_s *use_average, f32 *distance_out,
                                     i32 type);

struct Unk65a100World {
    u8 gap0[0x4780 - 0x0];
    void *obstacles;
};

extern u32 g_unk00ab06d4;
extern i32 g_unk009604b0;
void FUN_00659c10(Unk659c10Obj *obj);
extern i32 g_unk0096049c;
extern i16 g_unk00961958;

struct Unk00659cc0Data {
    char pad0[0xc4];
    char f_c4;
};

i32 FUN_00659cc0(void *a, Unk00659cc0Data *data, void **out);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);
extern i32 g_unk00ad1fd8;
extern i16 g_unk00961934;
extern i16 g_unk00961938;
extern i16 g_unk0096193c;
extern u32 g_unk00933130;
extern i16 g_unk00961940;

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void GameCam_NewShake(GAMECAMERA *camera, f32 amount, f32 duration, f32 unk);
extern GAMECAMERA *GameCam;
void NewRumble(struct nupad_s *pad, f32 strength, i32);
extern i32 g_unk00960da0;
typedef void *(*Unk00659cc0Fn)(void *, void *);
extern Unk00659cc0Fn g_unk00ad1d58;
void GizObstacle_SetPushControlled(GIZOBSTACLE *obstacle, GameObject_s *pusher, f32 speed);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 FUN_005b46a0(SPINNER *spinner, i32 context);
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused);
struct Unk609660Src;
i32 FUN_00609660(Unk609660Src *src);
extern i16 g_unk00961924;

// from lb1 gameapi/unk_00659930.cpp
// context, slopes that force a push and the obstacle animation while pushing

void Unk_InlineUser_0062dd20(Unk659d40Obj *obj) {
    FUN_0062dd20(obj);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 PushingTowardsAngle(u16 input_angle, u16 direction);

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern i16 g_unk00961924;
void FUN_00659c90(Unk659d40Obj *obj);
extern i32 g_unk009604a4;

i32 FUN_0062dd60(Unk659d40Obj *obj, u16 input);

struct Unk659fb0Inner {
    char pad0[0xaa];
    u8 faa;
};

struct Unk659fb0Obj {
    u8 gap0[0x9a8 - 0x0];
    Unk659fb0Inner *f9a8;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 b9c5;
    u8 pad9c6[0x1214 - 0x9c6];
    f32 f1214;
};

extern CHARCONTEXTINFO_s *CInfo;
void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 curve, i32 mode);
extern i32 g_unk00933c34;
extern i32 g_unk009604a4;

void FUN_00659c90(Unk659d40Obj *obj);

// from lb1 gameapi/unk_00659930.cpp
void FUN_0062dfd0(GameObject_s *object) {
    Unk659fb0Obj *obj = (Unk659fb0Obj *)object;
    i32 id = obj->b9c5;
    if (((Unk659fb0Info *)CInfo)[id].flags & 0x2000) {
        if (g_unk009604bc != -1 && id == g_unk009604bc) {
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (g_unk00933c34 != -1 && id == g_unk00933c34) {
            if (obj->f9a8 && (obj->f9a8->faa & 0x80)) {
                GameCam_Blend(0, 1.0f, 0.0f, 1);
            }
        } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
            FUN_00659c90((Unk659d40Obj *)obj);
        }
        obj->f1214 = 0.0f;
        obj->b9c5 = -1;
    }
}

static void VuVecSet_0062f2b0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0062f2b0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0062f2b0(v, x, y, z, w);
}

// from lb1 gameapi/unk_00648950.cpp
void Unk_0062f2d0(void) {
}

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

static void NuVecZeroInline(f32 *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" char EdFileReadChar(void);

typedef struct TIGHTROPE_s {
    nuvec_s position; // 0x00
    nuvec_s end;      // 0x0c
    nuvec_s v18;      // 0x18
    nuvec_s v24;      // 0x24
    nuvec_s dir;      // 0x30
    char name[0x10];  // 0x3c
    u16 s4c;          // 0x4c
    u16 s4e;          // 0x4e
    u16 s50;          // 0x50
    u16 s52;          // 0x52
    u8 b54;           // 0x54
    u8 b55;           // 0x55
    i8 b56;           // 0x56
    u8 pad57;
    f32 length;     // 0x58
    u16 angle;      // 0x5c
    u8 visible : 1; // 0x5e
    u8 active : 1;  // 0x5e bit 1
    u8 steep : 1;   // 0x5e bit 2
    u8 users;       // 0x5f
    f32 appear;     // 0x60
} TIGHTROPE;
