// gameapi/unk_005c6510.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include <stdlib.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/anim_unk.h"

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s {     // size 0x20
    NUVEC normal;                 // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" nuvec_s ShadNorm;

extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern f32 g_unk00ac9444;

extern u32 g_unk00935634;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 NewRayCastGetImpactTerrainType(void);

void Unk_AdjustVec_005c6510(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9444);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern f32 g_unk00ac9440;

void Unk_AdjustVec_005c6550(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9440);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern u32 g_unk00935634;
extern u32 g_unk00acc314;

// from lb1 gameapi/unk_005e23d0.cpp
static i32 Climb_RayCheck_005c6590(char *obj, i32 type) {
    nuvec_s a;
    nuvec_s b;
    a.x = *(f32 *)(obj + 0x5c);
    a.y = *(f32 *)(obj + 0x60) + *(f32 *)(obj + 0x148c) * *(f32 *)(obj + 0xa8);
    a.z = *(f32 *)(obj + 0x64);
    b.y = b.x = 0.0f;
    b.z = (f32)((f64)0.05f + *(f32 *)(obj + 0x1dc));
    NuVecRotateY(&b, &b, *(u16 *)(obj + 0x5a));
    if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x5f | (g_unk00935634 | g_unk00acc314)) && NewRayCastGetImpactTerrainType() == type) {
        return 1;
    }
    return 0;
}

struct Model005c7280 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

extern i32 g_unk00960494;
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
extern "C" u32 GAMEPAD_JUMP;
void FUN_005b5f40(GameObject_s *obj, i32 type, i32 sfx);
void MakeJumpReachHeight(GameObject_s *obj, f32 a, i32 b);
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
    u32 splat_locators;         // 0x17c
    f32 ai_update_distance[4];  // 0x180
    u8 ai_update_interval[4];   // 0x190
    i16 sfx_misc[6];            // 0x194
    i16 sfx_punch_hit;          // 0x1a0
    i16 sfx_beepbeep;           // 0x1a2
    i16 sfx_phobia;             // 0x1a4
    i16 s1a6;                   // 0x1a6
    i16 weapon_model;           // 0x1a8
    i16 default_items[5];       // 0x1aa
    i16 rider_action;           // 0x1b4
    u16 coin_value;             // 0x1b6
    i8 weapon_locator[4];       // 0x1b8
    i8 weapon_shoot_locator[4]; // 0x1bc
    i8 streak_joints[4][2];     // 0x1c0
    i8 hand_locators[2];        // 0x1c8
    i8 grapple_locator[2];      // 0x1ca
    i8 shield_locator;          // 0x1cc
    i8 head_locator;            // 0x1cd
    i8 collision_locator;       // 0x1ce
    i8 thingy_locator;          // 0x1cf
    i8 helmet_locator;          // 0x1d0
    i8 hat_locator;             // 0x1d1
    i8 throw_locator;           // 0x1d2
    i8 ride_locator;            // 0x1d3
    i8 poo_locator;             // 0x1d4

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1d5

    u8 wheel_pivot;    // 0x1d6
    u8 pad1d7;         // 0x1d7
    u8 phobias;        // 0x1d8
    u8 chatter_delay;  // 0x1d9
    i8 security_guard; // 0x1da
    u8 layer_count;    // 0x1db
};
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
extern f32 FRAMETIME;
void FUN_lb1x005e2dc0(WORLDINFO_s *a, GameObject_s *b, f32 rate);
extern f32 g_unklb1x00960720;
extern "C" void Climb_SetMagnetAction(GameObject_s *obj);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern i16 g_unk00934a04;
extern i16 g_unk00934a08;
extern i16 g_unk00934a00;
extern "C" i32 ZipUpWallShuffleContext;
extern i32 g_unk00933cec;
extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" i32 LEGOCONTEXT_GLIDE;
i32 ClimbType_Allowed(void *obj, u32 type);
void *FUN_006389a0(WORLDINFO_s *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);
extern i32 g_unk00ad2c74;

// from lb1 gameapi/unk_005e23b0.cpp
void FUN_005c6630(GameObject_s *o) {
    i32 ok;
    i32 type;
    u16 ang;
    void *entry = NULL;
    if (g_unk00960494 == -1) {
        return;
    }
    if (o->b9db == g_unk00960494) {
        ok = 1;
        if ((i8)o->b9dd != 5) {
            if (!(((struct GAMEPAD_s *)o->p112c)->buttons_pressed & GAMEPAD_JUMP)) {
                if (!(o->b1fc & 0x80)) {
                    goto read_input;
                }
                ok = Climb_RayCheck_005c6590((char *)o, (i8)o->b9dd);
                if (ok) {
                    goto read_input;
                }
            }
            FUN_005b5f40(o, 0, -1);
            if (ok == 0) {
                MakeJumpReachHeight(o, o->collision_max.y - o->collision_min.y + (f64)0.2f, 1);
                o->flags9e4 |= 0x80000;
            }
            o->flags1310 |= 0x4000;
            o->velocity.x = -NuSinApprox((*(u16 *)&o->facing_angle)) * ((struct CHARACTERDATA *)o->p54)->game_character->run_speed;
            o->velocity.z = -NuCosApprox((*(u16 *)&o->facing_angle)) * ((struct CHARACTERDATA *)o->p54)->game_character->run_speed;
            return;
        }
    read_input:
        ang = GamePad_InputAngle(o, ((struct GAMEPAD_s *)o->p112c));
        if (((u8)o->b24d & 2) && o->surface == (i8)o->b9dd) {
            o->b9db = -1;
        } else if (((u8)o->b24d & 2) && o->surface != (i8)o->b9dd && ((struct GAMEPAD_s *)o->p112c)->input_magnitude > 0.0f &&
                   PushingTowardsAngle(ang, (*(u16 *)&o->facing_angle)) < 0.0f) {
            o->b9db = -1;
        } else {
            if (o->contact_count && o->contact_material[0] == (i8)o->b9dd) {
                o->f998 = 0.25f;
                (*(u16 *)&o->facing_angle) = NuAtan2D(o->contact_position.x - o->position.x, o->contact_position.z - o->position.z);
                o->external_force = o->contact_normal;
                o->v958 = o->contact_position;
                FindAnglesXY(&o->external_force, &o->saved_pitch, 0);
            } else {
                o->f998 -= FRAMETIME;
                if (o->f998 <= 0.0f) {
                    o->b9db = -1;
                }
            }
        }
        if (o->b9db != g_unk00960494) {
            return;
        }
        if ((i8)o->b9dd == 5) {
            Climb_SetMagnetAction(o);
            Unk_AdjustVec_005c6550((char *)o, &o->v964);
            o->flags1310 |= 0x8000;
            if (((struct GAMEPAD_s *)o->p112c)->input_magnitude > 0.0f) {
                u16 r = RotDiff((*(u16 *)&o->facing_angle), ang);
                o->tertiary_lean_angle = SeekRot(o->tertiary_lean_angle, r, 9.0f);
            }
            return;
        }
        if (((struct GAMEPAD_s *)o->p112c)->input_magnitude > 0.0f) {
            if (o->p1578 != 0) {
                f32 pa = PushingTowardsAngle(GamePad_InputAngle(o, ((struct GAMEPAD_s *)o->p112c)), (*(u16 *)&o->facing_angle));
                f32 s = NuSinApprox(0x6aaa);
                if (pa > s) {
                    o->s9d0 = g_unk00934a04;
                } else if (pa < -s) {
                    o->s9d0 = g_unk00934a08;
                } else {
                    o->s9d0 = g_unk00934a00;
                }
            } else {
                i32 d = abs(RotDiff((*(u16 *)&o->facing_angle), GamePad_InputAngle(o, ((struct GAMEPAD_s *)o->p112c))));
                if (d <= 0x4000) {
                    o->s9d0 = g_unk00934a04;
                } else {
                    o->s9d0 = g_unk00934a08;
                }
            }
            if (((Model005c7280 *)o->p50)->animations[o->s9d0] == 0) {
                o->s9d0 = g_unk00934a00;
            }
            return;
        }
        o->s9d0 = g_unk00934a00;
        return;
    }
    if (o->b9db != -1) {
        if (ZipUpWallShuffleContext == -1 || o->b9db != ZipUpWallShuffleContext) {
            if (LEGOCONTEXT_JUMP != -1 && o->b9db == LEGOCONTEXT_JUMP) {
                if (o->f98c >= 1.0f || (o->f98c >= (f64)0.1f && o->velocity.y <= 0.0f)) {
                    goto try_enter;
                }
            }
            if (LEGOCONTEXT_GLIDE == -1) {
                return;
            }
            if (o->b9db != LEGOCONTEXT_GLIDE) {
                return;
            }
            if (((void *)o->techno) != 0) {
                return;
            }
        }
    }
try_enter:
    if (!(((struct GAMEPAD_s *)o->p112c)->input_magnitude > 0.0f)) {
        return;
    }
    if (!o->contact_count) {
        return;
    }
    {
        f32 y = o->contact_normal.y;
        if (!(NuFabs(y) < NuSinApprox(0x6000))) {
            return;
        }
    }
    if (!ClimbType_Allowed(o, o->contact_material[0])) {
        return;
    }
    {
        nuvec_s saved = o->contact_normal;
        type = o->contact_material[0];
        nuvec_s t;
        f32 x;
        f32 z;
        f32 dist;
        u16 newang;
        NuVecRotateY(&t, &v001, (*(u16 *)&o->facing_angle));
        x = o->contact_position.x - o->position.x;
        z = o->contact_position.z - o->position.z;
        if (!(t.x * x + t.z * z > 0.0)) {
            return;
        }
        newang = NuAtan2D(x, z);
        if (!Climb_RayCheck_005c6590((char *)o, type)) {
            return;
        }
        o->velocity.y = 0.0f;
        (*(u16 *)&o->facing_angle) = newang;
        o->b9db = g_unk00960494;
        o->f998 = 0.25f;
        o->b9dd = type;
        if ((i8)o->b9dd == 5) {
            Climb_SetMagnetAction(o);
            Unk_AdjustVec_005c6550((char *)o, &o->v964);
        } else {
            o->s9d0 = g_unk00934a00;
        }
        o->external_force = saved;
        o->v958 = o->contact_position;
        FindAnglesXY(&o->external_force, &o->saved_pitch, 0);
        o->velocity.x = o->velocity.z = 0.0f;
        if (FUN_006389a0(WORLD, &o->v80, &dist, 0, g_unk00ad2c74, &entry) && dist < (f64)0.2f) {
            o->p1578 = entry;
        } else {
            o->p1578 = 0;
        }
    }
}

extern "C" f32 NuFmod(f32 a, f32 b);
extern "C" i16 LEGOACT_MAGNET_WALK_METAL;
extern i16 g_unk00934a04;
extern i16 g_unk00934a08;
extern i16 g_unk00934a0c;
extern i16 g_unk00934a10;
extern i32 g_unk00935404;
extern CHEAT_s g_unk009099e8[53];
f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
i32 Cheat_IsOn(CHEAT_s *cheat);
f32 FUN_00638800(struct nugspline_s *spline, nuvec_s *point, nuvec_s *nearest, i32 *point_1, i32 *point_2);

struct ClimbSpline005c6cd0 {
    u8 pad0[8];
    nuvec_s *points; // 0x08
};

i32 FUN_005c6cd0(GameObject_s *o, u16 input) {
    f32 speed;
    nuvec_s position;
    nuvec_s delta;
    nuvec_s edge;
    f32 push;
    i32 point_1;
    i32 point_2;
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    if (o->s9d0 != -1 &&
        (o->s9d0 == g_unk00934a04 || o->s9d0 == g_unk00934a08 || o->s9d0 == g_unk00934a0c || o->s9d0 == g_unk00934a10 ||
         o->s9d0 == LEGOACT_MAGNET_WALK_METAL) &&
        ((Model005c7280 *)o->p50)->animations[o->s9d0] != NULL &&
        (speed = NuFabs(AnimSpeedZ((CHARACTERMODEL_s *)o->p50, o->s9d0))) != 0.0f) {
        if (Cheat_IsOn(&g_unk009099e8[g_unk00935404])) {
            speed = 1.0f;
        }
    } else {
        speed = 0.5f;
    }
    o->v13a4.x = NuSinApprox((u16)o->facing_angle) * speed;
    o->v13a4.y = 0.0f;
    o->v13a4.z = NuCosApprox((u16)o->facing_angle) * speed;
    if (o->p112c->input_magnitude > 0.0f) {
        if (o->p1578 != NULL && (o->s9d0 != LEGOACT_MAGNET_WALK_METAL || !(o->b1fc & 0x80))) {
            FUN_00638800(*(nugspline_s **)o->p1578, (nuvec_s *)&o->v80, &position, &point_1, &point_2);
            NuVecSub(&delta, &position, (nuvec_s *)&o->v80);
            NuVecScale(&delta, &delta, 3.0f);
            NuVecAdd(&o->v13a4, &o->v13a4, &delta);
            NuVecSub(&edge, &(*(ClimbSpline005c6cd0 **)o->p1578)->points[point_1], &(*(ClimbSpline005c6cd0 **)o->p1578)->points[point_2]);
            o->v13a4.x += NuSinApprox((u16)o->facing_angle) * speed;
            o->v13a4.z += NuCosApprox((u16)o->facing_angle) * speed;
            push = PushingTowardsAngle(input, (u16)o->facing_angle);
            f32 threshold = NuSinApprox(0x6aaa);
            if (push > threshold) {
                o->v13a4.y = speed;
            } else if (push < -threshold) {
                o->v13a4.y = -speed;
            } else {
                o->velocity.x = o->v13a4.x;
                o->velocity.z = o->v13a4.z;
            }
        } else {
            if (o->p1578 != NULL) {
                FUN_00638800(*(nugspline_s **)o->p1578, (nuvec_s *)&o->v80, &position, &point_1, &point_2);
                NuVecSub(&delta, &position, (nuvec_s *)&o->v80);
                NuVecScale(&delta, &delta, 3.0f);
                NuVecAdd(&o->v13a4, &o->v13a4, &delta);
                NuVecSub(&edge, &(*(ClimbSpline005c6cd0 **)o->p1578)->points[point_1],
                         &(*(ClimbSpline005c6cd0 **)o->p1578)->points[point_2]);
            }
            u16 side = (u16)o->facing_angle + 0x4000;
            push = PushingTowardsAngle(input, side);
            o->v13a4.x += NuSinApprox(side) * push * speed;
            o->v13a4.z += NuCosApprox(side) * push * speed;
            o->v13a4.y += PushingTowardsAngle(input, (u16)o->facing_angle) * speed;
        }
    }
    return 1;
}

extern i32 g_unk00933c18;
extern "C" u32 GAMEPAD_JUMP;
struct SUIT_s;

struct SUIT_s {
    char *character;       // 0x00
    char *other_character; // 0x04
    char *name;            // 0x08

    union {
        i32 flags14; // 0x14
        u8 b14;      // 0x14 low byte

        struct {
            u32 : 7;
            u32 b14_7 : 1; // 0x14 bit 7
        };
    }; // 0x0c

    u8 type;                  // 0x10
    char key;                 // 0x11
    i16 model_id;             // 0x12
    u32 layer_masks[5];       // 0x14
    u32 other_layer_masks[4]; // 0x28
    i32 i38;                  // 0x38
    u32 character_flags;      // 0x3c
    i16 character_id;         // 0x40
    i16 other_character_id;   // 0x42
    u8 b44;                   // 0x44
};

extern "C" void Climb_SetMagnetAction(GameObject_s *obj);
extern i16 g_unk009349fc;
extern i16 g_unk009349f8;
extern f32 FRAMETIME;
i32 ClimbType_Allowed(void *obj, u32 type);
extern i32 g_unk00960494;
extern "C" i32 LEGOCONTEXT_JUMP;
void *FUN_006389a0(WORLDINFO_s *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);
extern i32 g_unk00ad2c74;

// from lb1 gameapi/unk_005e23b0.cpp
void FUN_005c7060(GameObject_s *o) {
    if (g_unk00933c18 == -1) {
        return;
    }
    if (o->b9db == g_unk00933c18) {
        if ((((struct GAMEPAD_s *)o->p112c)->buttons_pressed & GAMEPAD_JUMP) != 0 && o->b9dd != 5) {
            o->velocity.y = 0.0f;
            o->b9db = -1;
            return;
        }
        if ((u8)o->b24d != 0) {
            o->b9db = -1;
            return;
        }
        if ((u8)o->b250 != o->b9dd) {
            o->velocity.y = 0.0f;
            o->b9db = -1;
            return;
        }
        if (o->b9dd == 5 && ((struct SUIT_s *)o->p1144) != 0 && (((struct SUIT_s *)o->p1144)->b14 & 0x40) != 0) {
            o->saved_pitch = 0;
            Climb_SetMagnetAction(o);
            Unk_AdjustVec_005c6510((char *)o, &o->v964);
            return;
        }
        if (((struct GAMEPAD_s *)o->p112c)->input_magnitude > 0.0f && g_unk009349fc != -1) {
            o->s9d0 = g_unk009349fc;
        } else {
            o->s9d0 = g_unk009349f8;
        }
        if (o->contact_count != 0 && (u8)o->contact_material[0] == o->b9dd) {
            o->f998 = 0.25f;
            (*(nuvec_s *)((u8 *)o + 0x94c)) = o->contact_normal;
            return;
        }
        o->f998 -= FRAMETIME;
        if (o->f998 <= 0.0f) {
            o->b9db = -1;
        }
        return;
    }
    if ((u8)o->b24d != 0 || o->contact_count == 0 || !ClimbType_Allowed(o, (i8)o->contact_material[0]) ||
        !(o->contact_normal.y < -NuSinApprox(0x6000))) {
        return;
    }
    if (o->b9db != -1 && !(g_unk00960494 != -1 && o->b9db == g_unk00960494) &&
        !(LEGOCONTEXT_JUMP != -1 && o->b9db == LEGOCONTEXT_JUMP && o->f98c >= 0.1f)) {
        return;
    }
    o->b9db = g_unk00933c18;
    o->f998 = 0.25f;
    o->s9d0 = g_unk009349f8;
    o->b9dd = o->contact_material[0];
    (*(nuvec_s *)((u8 *)o + 0x94c)) = o->contact_normal;
}

extern i16 g_unk009349fc;

f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);

i32 FUN_005c7280(GameObject_s *obj) {
    if (*(f32 *)((u8 *)obj->p112c + 0x28) > 0.0f) {
        f32 speed;
        if (g_unk009349fc != -1 && ((Model005c7280 *)obj->p50)->animations[g_unk009349fc] != NULL) {
            speed = AnimSpeedZ((struct CHARACTERMODEL_s *)obj->p50, g_unk009349fc);
            if (speed < 0.25f) {
                speed = 0.25f;
            }
        } else {
            speed = 0.5f;
        }
        obj->v13a4.x = NuSinApprox((u16)obj->facing_angle) * speed;
        obj->v13a4.z = NuCosApprox((u16)obj->facing_angle) * speed;
        obj->v13a4.y = 0.5f;
        return 1;
    }
    obj->v13a4.z = 0.0f;
    obj->v13a4.x = 0.0f;
    obj->v13a4.y = 0.5f;
    return 1;
}

extern i32 g_unk00960494;
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
extern u32 g_unk0095f728;
i32 Climb_RayCheck_005e37b0(char *obj, i32 type);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void FUN_005cf890(char *obj, f32 a, i32 b);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
extern f32 FRAMETIME;

struct Unk5e2de0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk5e2de0A {
    char pad0[0x138];
    Unk5e2de0P138 *p138;
};

struct Unk5e2de0Inner {
    char pad0[0x174];
    u32 mask;
};

struct Unk5e2de0Mid {
    char pad0[0x24];
    Unk5e2de0Inner *inner;
};

struct Unk5e2de0B {
    u8 gap0[0x50 - 0x0];
    i32 *flags;
    Unk5e2de0Mid *mid;
    u8 gap58[0xbb0 - 0x58];
    f32 pos[20][16];
};

void FUN_005e2de0(Unk5e2de0A *a, Unk5e2de0B *b, f32 rate);
extern f32 g_unk00961720;

struct ClimbInfo_s {
    u8 pad0[0x28];
    f32 f28;
};

struct ClimbObj_s {
    u8 gap0[0x9ba - 0x0];
    i16 s9ba;
    u8 pad9bc[0x1114 - 0x9bc];
    ClimbInfo_s *info;
};

void ClimbObj_SelectAnim(ClimbObj_s *obj);
void Unk_AdjustVec_005e3770(char *obj, nuvec_s *vec);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern i16 g_unk00961914;
extern i16 g_unk00961918;
extern i16 g_unk00961910;
extern i32 g_unk009604a4;
extern i32 g_unk00933cec;
extern i32 g_unk0096049c;
extern i32 g_unk00960478;
i32 ClimbType_Allowed(void *obj, u32 type);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);
extern i32 g_unk00ad1fdc;

struct Unk5e4790Hit {
    char pad0[8];
    nuvec_s *verts;
};

struct Unk5e4080Obj {
    u8 gap0[0x50 - 0x0];
    void *model;
    u8 gap54[0x5a - 0x54];
    u16 angle;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s pos;
    u8 gap8c[0x1fc - 0x8c];
    u32 flags;
    u8 gap200[0x3a4 - 0x200];
    nuvec_s pos3a4;
    u8 gap3b0[0x958 - 0x3b0];
    nuvec_s pos958;
    u8 gap964[0x9ba - 0x964];
    u16 anim;
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 b9c5;
    u8 b9dd;
    u8 pad9c7[0x1114 - 0x9c7];
    ClimbInfo_s *info;
    u8 pad1118[0x13a4 - 0x1118];
    nuvec_s vel;
    u8 pad13b0[0x14dc - 0x13b0];
    Unk5e4790Hit **surf;
};

extern i16 g_unk0096191c;
extern i16 g_unk00961920;
extern i16 ClimbOverride;

struct Unk5e4790Anims {
    char pad0[0xc];
    i32 *slots;
};

f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00936f10[71];
extern i32 g_unk00960b04;
extern f32 g_unk00961714;
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c, f32 *d, f32 *e);
#define UNK005c6cd0_PULL2 3.0f

i32 FUN_005c6cd0(Unk5e4080Obj *o, u16 input);

i32 Unk_InlineUser_005c6590(char *obj, i32 type) {
    return Climb_RayCheck_005c6590(obj, type);
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

i32 ClimbType_Allowed(void *obj, u32 type);

// how hard the surface pulls: GOG's is a third of Steam's
#define UNKlb1x005E4080_PULL 3.0f

// from saga-pc legoapi/climbing.cpp
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
    CLIMB_SYSTEM *system = NULL;
    if (count != 0) {
        system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
        if (system != NULL) {
            system->capacity = (u16)count;
            system->objects = (CLIMB_SLOT *)GameBufferAlloc(buffer, end, system->capacity * sizeof(CLIMB_SLOT));
        }
    }
    return system;
}

void ClimbObject_FindNormal(CLIMB_SLOT *object);

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

extern ClimbType_s ClimbTypes[32];
extern i32 g_unk0093482c;

void ClimbObject_FindNormal(char *p) {
    u8 *info = *(u8 **)(p + 0x14);
    char *tab = *(char **)(*(char **)(p + 0x18) + 0x7c);
    char *e0 = tab + info[0x10] * 0x5c;
    char *e1 = tab + info[0x11] * 0x5c;
    char *s = e1;
    if (*(f32 *)(e0 + 8) < *(f32 *)(e1 + 8)) {
        s = e0;
    }
    for (i32 i = 0; i < g_unk0093482c; i++) {
        nuvec_s v;
        nuvec_s w;
        nuvec_s o;
        v.x = (f32)(*(f32 *)(s + 0x10) + 0.5);
        v.y = 0.0f;
        v.z = 0.0f;
        NuVecRotateY(&v, &v, (i * 0x10000) / g_unk0093482c);
        w.x = *(f32 *)(s + 4);
        w.y = (f32)((*(f32 *)(s + 0x20) + *(f32 *)(s + 0x18)) * 0.5);
        w.z = *(f32 *)(s + 0xc);
        NuVecAdd(&o, &v, &w);
        if (NewRayCastScaleYMask(&w, &v, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f)) {
            i32 t = (i8)NewRayCastGetImpactTerrainType();
            if (ClimbTypes[t].flags & 0x10000) {
                *(u32 *)(p + 0x1c) |= 1;
                *(nuvec_s *)p = ShadNorm;
                *(f32 *)(p + 0xc) = w.x + v.x;
                *(f32 *)(p + 0x10) = w.z + v.z;
                return;
            }
        }
    }
}

struct Unk5e4b30Item {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    u32 *entries;
};

struct Unk5e4b30List {
    u8 n;
    char pad1[3];
    Unk5e4b30Item **items;
};

struct Unk5e4b30Sys {
    char pad0[0x21c];
    Unk5e4b30List *list;
};

struct Unk5e4b30Buf {
    char *data;
    u16 count;
    u16 cap;
};

struct Unk5e4b30World {
    u8 pad0[0x2bc4 - 0x0];
    Unk5e4b30Sys *sys;
    u8 pad2bc8[0x4758 - 0x2bc8];
    Unk5e4b30Buf *buf;
};

extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;

// from lb1 gameapi/unk_005e23d0.cpp
void FUN_005c7500(Unk5e4b30World *w) {
    if (w && w->sys && w->sys->list && w->buf) {
        w->buf->count = 0;
        memset(w->buf->data, 0, w->buf->cap << 5);
        for (i32 i = 0; i < w->sys->list->n; i++) {
            Unk5e4b30Item *it = w->sys->list->items[i];
            if (it) {
                u32 *e = it->entries;
                for (i32 j = 0; j < it->count; j++, e += 10) {
                    if (w->buf->count < w->buf->cap && ((LEGO_AIPATHCNX_VARIANT_FLAG0 | LEGO_AIPATHCNX_VARIANT_FLAG1) & (e[1] | e[0]))) {
                        char *slot = w->buf->data + (w->buf->count << 5);
                        w->buf->count++;
                        *(u32 **)(slot + 0x14) = e;
                        *(Unk5e4b30Item **)(slot + 0x18) = it;
                        ClimbObject_FindNormal((climb_slot_s *)slot);
                    }
                }
            }
        }
    }
}

struct AIPATHCNX_s;

struct World005e4c60 {
    u8 gap0[0x2bc4 - 0x0];
    i32 f2bc4;
    u8 pad2bc8[0x4758 - 0x2bc8];
    CLIMB_SYSTEM *climb;
};
struct AIPATH_s;

struct ClimbInfo005c7630 {
    char pad0[0x10];
    f32 f10;
    char pad14[4];
    f32 f18;
    i32 f1c;
    AIPATH_s *f20;
};

extern "C" nuvec_s v001;

// from lb1 gameapi/unk_005e23d0.cpp
void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection, struct AILOCATOR_s *locator) {
    World005e4c60 *world = (World005e4c60 *)world_;
    ClimbInfo005c7630 *info = (ClimbInfo005c7630 *)locator;
    if (world != 0 && world->f2bc4 != 0 && world->climb != 0) {
        if (connection != 0 && info != 0) {
            CLIMB_SLOT *object = 0;
            for (i32 i = 0; i < world->climb->count; i++) {
                if (world->climb->objects[i].connection == (AIPATHCNX *)connection) {
                    object = &world->climb->objects[i];
                    break;
                }
            }
            if (object == 0) {
                if (world->climb->count < world->climb->capacity) {
                    object = &world->climb->objects[world->climb->count++];
                }
            }
            if (object != 0) {
                object->flags = (object->flags & ~2) | 1;
                object->connection = (AIPATHCNX *)connection;
                object->path = (AIPATH *)info->f20;
                object->impact_x = info->f10;
                object->impact_z = info->f18;
                object->normal = v001;
                NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
            }
        }
    }
}

// from saga-pc legoapi/climbing.cpp
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX *connection) {
    i32 index;
    CLIMB_SLOT *object;
    if (system != NULL) {
        object = system->objects;
        for (index = 0; index < system->count; ++index, ++object) {
            if (object->connection != connection) {
                continue;
            }
            if (object->flags & 2) {
                return NULL;
            }
            if (object->flags & 1) {
                return object;
            }
            ClimbObject_FindNormal(object);
            if (object->flags & 1) {
                return object;
            }
            object->flags |= 2;
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_005e23d0.cpp
void Unk_005c7790(void) {
}

i32 ClimbType_Allowed(void *obj, u32 type);
