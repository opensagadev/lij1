// legogame/unk_00462900.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/numath/nutrig_unk.h"
f32 g_unk0090d6b0 = 1.0f;
extern "C" i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

extern "C" i32 NuRand(void *seed);
extern "C" GameObject_s *player;

extern "C" i32 NuAngAdd(i32 a, i32 b);

typedef i16 (*GlobalTypeFn_lb1x0045c1d0)(i16 id);

// from saga-pc legogame/gameaiscript.cpp
struct gameobject_s;

typedef struct zipup_s ZIPUP;

struct zipup_s {   // size 0x7c
    char name[16]; // 0x00

    union { // size 0x24
        NUVEC endpoints[3];

        struct {                  // size 0x24
            NUVEC lower_position; // 0x10
            NUVEC hook_origin;    // 0x1c
            NUVEC upper_position; // 0x28
        };
    }; // 0x10

    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    NUVEC hook_position;           // 0x38
    NUVEC rider_start_offset;      // 0x44
    NUVEC rider_target_position;   // 0x50
    struct gameobject_s *occupant; // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 unknown_66[2];              // 0x66

    union { // size 0x2
        u16 flags_word;

        struct {              // size 0x2
            u8 flags;         // 0x68
            u8 runtime_flags; // 0x69
        };

        struct {            // size 0x2
            u16 bit_01 : 1; // 0x68:0
            u16 bit_02 : 1; // 0x68:1
            u16 bit_04 : 1; // 0x68:2
            u16 bit_08 : 1; // 0x68:3
            u16 bit_10 : 1; // 0x68:4
            u16 bit_20 : 1; // 0x68:5
        } config;

        struct {                  // size 0x2
            u16 unknown_bits : 6; // 0x68:0
            u16 active : 1;       // 0x68:6
            u16 visible : 1;      // 0x68:7
        };
    }; // 0x68

    u8 unknown_6a[2]; // 0x6a

    union { // size 0x10

        struct {                         // size 0x10
            f32 lower_ground_height;     // 0x6c
            f32 upper_ground_height;     // 0x70
            u16 lower_ground_x_rotation; // 0x74
            u16 upper_ground_x_rotation; // 0x76
            u16 lower_ground_z_rotation; // 0x78
            u16 upper_ground_z_rotation; // 0x7a
        };

        struct {                       // size 0x10
            f32 ground_heights[2];     // 0x6c
            u16 ground_x_rotations[2]; // 0x74
            u16 ground_z_rotations[2]; // 0x78
        };
    }; // 0x6c
};

struct GFPPacket {
    u8 pad0[0xd0];
    u8 *owner;
    u8 pad1[0x13f - 0xd4];
    u8 goal_speed[0x45];
    f32 param;
};

struct GFPProc {
    u8 pad0[0x68];
    u8 data1;
    u8 data2;
    u8 pad6a[2];
    void *data3;
};

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)
#undef packet
#undef processor

i32 Action_MoveForward(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 count, i32 first_time,
                       f32 elapsed) {
    GameObject_s *object;
    i32 random_direction = 0;
    i32 minimum_turn = 0;
    i32 maximum_turn = 0;
    i32 turn;
    i32 index;
    char *value;
    nuvec_s destination;
    if ((player != NULL) && (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)) {
        object = packet->pd0->obj;
        if (first_time != 0) {
            *(f32 *)((u8 *)processor + 0x70) = (f32) * (u16 *)((u8 *)object + 0x246);
            turn = 0;
            for (index = 0; index < count; index++) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                value = NuStrIStr(params[index], "min_turn");
                if (value != NULL) {
                    minimum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) * (f64)(65536.0f / 360.0f));
                    continue;
                }
                value = NuStrIStr(params[index], "max_turn");
                if (value != NULL) {
                    maximum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) * (f64)(65536.0f / 360.0f));
                    continue;
                }
                if (NuStrIStr(params[index], "rand_turn_dir") != NULL) {
                    random_direction = 1;
                    continue;
                }
                value = NuStrIStr(params[index], "turn");
                if (value != NULL) {
                    turn = (i32)((i32)AIParamToFloat(processor, value + 5) * (f64)(65536.0f / 360.0f));
                }
            }
            if (maximum_turn != 0) {
                turn = (i32)((f32)(maximum_turn - minimum_turn) * NuRandFloat()) + minimum_turn;
            }
            if (turn != 0) {
                if (random_direction != 0 && (NuRand(NULL) & 1) != 0) {
                    turn = -turn;
                }
                *(f32 *)((u8 *)processor + 0x70) = (f32)NuAngAdd((i32) * (f32 *)((u8 *)processor + 0x70), turn);
            }
        }
        if ((*((u8 *)packet + 0x166) & 1) != 0) {
            destination.x = 0.0f;
            destination.y = 0.0f;
            destination.z = 10.0f;
            NuVecRotateY(&destination, &destination, (i32) * (f32 *)((u8 *)processor + 0x70));
            NuVecAdd(&destination, &destination, (nuvec_s *)((u8 *)object + 0x5c));
            AIMoveInstruction(packet, &destination, 0.0f, (AIPATHINFO *)((u8 *)packet + 0x158), 1, 0.01f);
        }
    }
    return 0;
}

struct AITRIGGERSET_s;
struct FLOWBOX;

struct AILOCATOR_s {
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[0x44 - 0x40];
};

struct AITRIGGERSET_s {
    FLOWBOX *flowbox;       // 0x00
    GIZMO_s *triggers[8];   // 0x04
    AILOCATOR_s targets[8]; // 0x24
    i8 trigger_indices[8];  // 0x244
    u8 trigger_count;       // 0x24c
    u8 pad24d[0x24e - 0x24d];
    u16 occupied; // 0x24e
    u16 flags;    // 0x250
};

struct GIZMO_s {
    void *object;   // 0x00
    i16 user_index; // 0x04
    u8 type_id;     // 0x06
    u8 pad7;        // 0x07
};

struct AITRIGGERSETSYS_s {
    AITRIGGERSET_s sets[32]; // 0x00
    i8 assigned_set[64];     // 0x4a80
    i8 assigned_trigger[64]; // 0x4ac0
    u8 pad4b00[0x4b04 - 0x4b00];
};

extern i32 spinner_gizmotype_id;
struct SPINNER_s;
typedef struct SPINNER_s SPINNER;
extern "C" f32 GizSpinner_GetNearestTargetPoint(SPINNER *spinner, nuvec_s *origin, nuvec_s *position, nuvec_s *direction,
                                                i32 check_direction);
extern i32 grapple_gizmotype_id;
extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
void ClearSpecialMove(GameObject_s *o);
extern GameObject_s *Player[8];
extern i32 lever_gizmotype_id;
struct NUHGOBJ_EVAL;
struct CHARACTERANIM_s;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

extern "C" f32 ai_moveradius;

struct GAMEPAD_s {
    u8 pad0[0x8];
    u32 buttons_pressed; // 0x08
    u8 padc[0x5a - 0xc];
    u16 runtime_flags; // 0x5a
};

extern i32 FreePlay;
extern u32 g_unk0093313c;
extern i32 force_gizmotype_id;
struct GIZFORCE_s;

struct GIZFORCE_s {
    u8 pad0[0x1c];
    nuvec_s position; // 0x1c
};

struct GRAPPLE_s {
    u8 pad0[0x24];
    nuvec_s ground_position; // 0x24
};

extern i32 techno_gizmotype_id;
struct TECHNO_s;
i32 FUN_00599af0(struct GameObject_s *object);
extern u32 g_unk00933130;
extern u32 g_unk00933128;

struct TECHNO_s {
    u8 pad0[0x50];
    nuvec_s position; // 0x50
};

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                       f32 time) {
    AITRIGGERSET_s *set;
    i32 trigger_index;
    GameObject_s *object;
    AILOCATOR_s *target;
    GIZMO_s *gizmo;
    nuvec_s *spinner_origin;
    nuvec_s offset;
    f32 dist;
    nuvec_s spinner_position;
    nuvec_s spinner_direction;
    if (WORLD->ai_trigger_set_sys != NULL && packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        if (WORLD->ai_trigger_set_sys->assigned_trigger[packet->pd0->b259] == -1) {
            return 0;
        }
        object = packet->pd0->obj;
        set = &WORLD->ai_trigger_set_sys->sets[WORLD->ai_trigger_set_sys->assigned_set[packet->pd0->b259]];
        trigger_index = WORLD->ai_trigger_set_sys->assigned_trigger[packet->pd0->b259];
        target = &set->targets[trigger_index];
        gizmo = set->triggers[trigger_index];
        spinner_origin = NULL;
        if (gizmo->type_id == spinner_gizmotype_id) {
            SPINNER *spinner = (SPINNER *)gizmo->object;
            spinner_origin = &packet->pd0->collision_position;
            if (GizSpinner_GetNearestTargetPoint(spinner, spinner_origin, &spinner_position, &spinner_direction, 1) != -1.0f) {
                NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction, 0.5f);
                AIMoveInstruction(packet, &spinner_position, 0.0f, &set->targets[trigger_index].path_info, 1, 0.0f);
            } else if (GizSpinner_GetNearestTargetPoint(spinner, spinner_origin, &spinner_position, &spinner_direction, 0) != -1.0f) {
                NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction, 0.5f);
                AIMoveInstruction(packet, &spinner_position, 0.0f, &set->targets[trigger_index].path_info, 1, 0.0f);
            }
        } else if (gizmo->type_id == grapple_gizmotype_id) {
            void *grapple = gizmo->object;
            if (g_unk00933c5c != -1 && (object->b9db == g_unk00933c5c || object->b9db == g_unk00933c60 || object->b9db == g_unk00933c64) &&
                (void *)object->techno == grapple) {
                GameObject_s *found;
                i32 i;
                object->b15cc = 5;
                GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
                ClearSpecialMove(object);
                found = NULL;
                for (i = 0; i < 2; ++i) {
                    GameObject_s *other;
                    if (found != NULL) {
                        break;
                    }
                    other = Player[i];
                    if (other != NULL && (other->b9db == 0x46 || other->b9db == 0x6b)) {
                        i32 j;
                        for (j = 0; j < set->trigger_count; ++j) {
                            if (set->triggers[j] != NULL && set->triggers[j]->object == (void *)other->techno) {
                                found = other;
                                break;
                            }
                        }
                    }
                }
                if (found != NULL) {
                    if (player->position.y > object->position.y + (f64)0.05f) {
                        object->ai_frame_event = 1;
                    } else if (player->position.y < object->position.y - (f64)0.05f) {
                        object->ai_frame_event = 2;
                    }
                }
                return 0;
            }
            GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
            AIMoveInstruction(packet, &target->position, 0.0f, &set->targets[trigger_index].path_info, 1, 0.0f);
        } else {
            AIMoveInstruction(packet, &target->position, 0.0f, &set->targets[trigger_index].path_info, 1, 0.0f);
        }
        gizmo = set->triggers[trigger_index];
        if (gizmo == NULL) {
            return 0;
        }
        if (gizmo->type_id == lever_gizmotype_id) {
            if (((struct CHARACTERMODEL_s *)object->p50)->animations[0x5d] != NULL) {
                u8 *lever = (u8 *)gizmo->object;
                dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
                if (dist < ai_moveradius * ai_moveradius) {
                    packet->look_target = (nuvec_s *)(lever + 0x68);
                    ((struct GAMEPAD_s *)object->p112c)->buttons_pressed |= g_unk00933130;
                }
            } else if (FreePlay != 0) {
                process->action_timer -= time;
                if (process->action_timer < 0.0f) {
                    process->action_timer = 0.5f;
                    ((struct GAMEPAD_s *)object->p112c)->buttons_pressed |= g_unk0093313c;
                }
            }
        } else if (gizmo->type_id == spinner_gizmotype_id) {
            if (object->b24d != 0 && NuVecXZDistSqr(spinner_origin, &spinner_position, NULL) < packet->mover_height) {
                NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction, -0.5f);
                AIMoveInstruction(packet, &spinner_position, 0.0f, &set->targets[trigger_index].path_info, 1, 0.0f);
                object->flags1414 |= 0x20000;
                object->respawn_timer = 0.0f;
            }
        } else if (gizmo->type_id == force_gizmotype_id) {
            GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
            dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
            if (dist < ai_moveradius * ai_moveradius) {
                packet->look_target = &force->position;
                ((struct GAMEPAD_s *)object->p112c)->runtime_flags |= 4;
                object->gizforce_target = force;
            }
        } else if (gizmo->type_id == grapple_gizmotype_id) {
            void *grapple = gizmo->object;
            if (process->action_data_1 != 0) {
                if (object->b9db == 0) {
                    GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
                    AIMoveInstruction(packet, &((GRAPPLE_s *)grapple)->ground_position, 0.0f, &set->targets[trigger_index].path_info, 7,
                                      packet->movement_param);
                } else {
                    process->action_data_1 = 1;
                    if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
                        process->action_data_1 = 0;
                    } else if ((void *)object->techno != grapple) {
                        process->action_data_1 = 0;
                    }
                }
                if (process->action_data_1 != 0) {
                    return 0;
                }
            }
            dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
            if (dist < ai_moveradius * ai_moveradius) {
                process->action_data_1 = 1;
                GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
                ((struct GAMEPAD_s *)object->p112c)->buttons_pressed |= g_unk00933128;
            }
        } else if (gizmo->type_id == techno_gizmotype_id) {
            FUN_00599af0(object);
            if (((struct CHARACTERMODEL_s *)object->p50)->animations[0x5d] != NULL) {
                TECHNO_s *techno = (TECHNO_s *)set->triggers[trigger_index]->object;
                dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
                if (dist < ai_moveradius * ai_moveradius) {
                    packet->look_target = &techno->position;
                    GameObjectSetCanUse(object, techno, 2, 1, 0.0f);
                }
            } else if (FreePlay != 0) {
                process->action_timer -= time;
                if (process->action_timer < 0.0f) {
                    process->action_timer = 0.5f;
                    ((struct GAMEPAD_s *)object->p112c)->buttons_pressed |= g_unk0093313c;
                }
            }
        }
    }
    return 0;
}

struct Unk00ad1080 {
    u8 active;
    u8 busy;
    u8 pad2[2];
    f32 f4;
    GameObject_s *p[2];
    void *blowup;
    nuvec_s position;
};
struct Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj);
extern f32 g_unk0090d6b4;
extern "C" i32 RotDiff(u16 current, u16 target);
extern void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate);

// from lb1 legogame/aiactions_unk.cpp
i32 FUN_00463400(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet) {
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 0;
    }
    u8 *obj = (u8 *)packet->pd0->obj;
    u8 *other = (u8 *)Obj;
    if (obj == other) {
        other += 0x15b0;
    }
    Unk00ad1080 *carry = SuperCarry_FindCoopCarryByObj((GameObject_s *)other);
    if (carry == NULL) {
        return 0;
    }
    if (carry->busy != 0) {
        if (*(f32 *)(*(u8 **)(other + 0x1114) + 0x28) != 0.0f) {
            u16 angle = *(u16 *)(other + 0x246) + 0x8000;
            *(f32 *)(obj + 0x13a4) = NuSinApprox(angle) * *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0x58) * 0.5;
            *(f32 *)(obj + 0x13ac) = NuCosApprox(angle) * *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0x58) * 0.5;
        }
    } else {
        nuvec_s delta;
        NuVecSub(&delta, (nuvec_s *)(obj + 0x80), &carry->position);
        f32 distance = NuVecMagSqr(&delta);
        if (distance < g_unk0090d6b4) {
            if ((u16)RotDiff(*(u16 *)(obj + 0x58), *(u16 *)(other + 0x58) + 0x8000) > 0x2d8) {
                *(u16 *)(obj + 0x5a) = *(u16 *)(other + 0x58) + 0x8000;
            } else {
                SuperCarry_Start((GameObject_s *)obj, carry->blowup, 0);
            }
        } else {
            AIMoveInstruction(packet, &carry->position, 0.0f, NULL, 7, packet->movement_param);
        }
    }
    return 0;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
