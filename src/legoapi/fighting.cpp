// legoapi/fighting.cpp: ported from saga-pc.
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legogame/startup.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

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

f32 Unk_InlineUser_005dd210(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox_005dd2b0(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

struct Unk_GameObject50;
struct Unk_GameObject54;
struct Unk_GameObject112c;

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    f32 anim_time;
    u8 padc[0x1c - 0xc];
    f32 blend_target_time;
    u8 pad20[0x38 - 0x20];
    u8 anim_flags;
    u8 anim_blending;
    u8 gap3a[0x3c - 0x3a];
    i16 blend_target_animation;
    i16 animation_index;
    u8 gap40[0x42 - 0x40];
    i16 requested_anim;
    u8 pad44[0x50 - 0x44];
    struct Unk_GameObject50 *p50;
    struct Unk_GameObject54 *p54;
    u8 pad58[0x5a - 0x58];
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s v80;
    u8 pad8c[0xa4 - 0x8c];
    f32 scaled_radius;
    u8 pada8[0xac - 0xa8];
    f32 collision_radius;
    u8 padb0[0x178 - 0xb0];
    nuvec_s collision_min;
    nuvec_s collision_max;
    u8 pad190[0x1dc - 0x190];
    f32 radius;
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    u8 pad200[0x24c - 0x200];
    char b24c;
    u8 pad24d[0x257 - 0x24d];
    char b257;
    u8 pad258[0x980 - 0x258];
    f32 f98c;
    u8 pad984[0x994 - 0x984];
    struct GameObject_s *force_target;
    struct GIZMOBLOWUP_s *blowup_target;
    u8 pad99c[0x9ba - 0x99c];
    i16 s9d0;
    u8 pad9bc[0x9c4 - 0x9bc];
    u8 big_jump_animation;
    char b9db;
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state;
    u8 pad9c9[0x9cc - 0x9c9];
    u32 context_variant_flags;
    u8 pad9d0[0xb70 - 0x9d0];
    struct COINPACKET_s *coin_packet;
    u8 padb74[0x1114 - 0xb74];
    struct Unk_GameObject112c *p112c;
    u8 pad1118[0x11a4 - 0x1118];
    f32 weapon_scale; // 0x11a4
    f32 weapon_scale_rate;
    u8 pad11ac[0x1288 - 0x11ac];
    u32 flags130c; // 0x1288
    u32 flags128c;
    u8 pad1290[0x1299 - 0x1290];
    u8 weapon_scale_state; // 0x1299
    u8 pad129a[0x12a3 - 0x129a];
    u8 attack_locator;
    u8 pad12a4[0x1370 - 0x12a4];

    union {
        u32 flags140c;

        struct {
            u32 : 6;
            u32 keep_weapon_out : 1;
            u32 : 4;
            u32 can_attack : 1;
            u32 : 7;
            u32 predictive_aim : 1;
            u32 : 2;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
            u32 portal_enabled : 1;
            u32 portal_update_room : 1;
            u32 : 1;
            u32 catch_up_forbidden : 1;
            u32 cannot_drop_in : 1;
        };
    }; // 0x1370

    u32 flags1374;
    u8 pad1378[0x13a4 - 0x1378];
    nuvec_s target_velocity;
    u8 pad13b0[0x1498 - 0x13b0];
    f32 f1498;
    u8 pad149c[0x150c - 0x149c];
    i16 type15b0;
    u8 gap150e[0x1598 - 0x150e];
    i16 s162c;
    u8 pad159a[0x15b0 - 0x159a];
};
struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
    union {
        numtx_s matrix; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    nuvec_s initial_position; // 0x40
    nuvec_s screen_pos;       // 0x4c
    nuvec_s mid_position;     // 0x58
    nuvec_s bounds_min;       // 0x64
    nuvec_s bounds_max;       // 0x70
    nuvec_s decal_offset;     // 0x7c
    nuvec_s f88;              // 0x88
    nuvec_s shadow_offset;    // 0x94

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    }; // 0xa0

    u32 draw_flags;                 // 0xa4
    u16 sa8;                        // 0xa8
    u16 saa;                        // 0xaa
    i32 score;                      // 0xac
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    f32 fb8;                        // 0xb8
    f32 fbc;                        // 0xbc
    f32 fc0;                        // 0xc0
    f32 fc4;                        // 0xc4
    f32 fc8;                        // 0xc8
    f32 decal_scale;                // 0xcc
    f32 fd0;                        // 0xd0
    f32 fd4;                        // 0xd4
    f32 respawn_timer;              // 0xd8
    f32 fdc;                        // 0xdc
    f32 reflect_y;                  // 0xe0
    void *antinode;                 // 0xe4
    u16 decal_rot_x;                // 0xe8
    u16 decal_rot_y;                // 0xea
    u16 decal_rot_z;                // 0xec
    u16 shadow_rot_x;               // 0xee
    u16 shadow_rot_y;               // 0xf0
    u16 shadow_rot_z;               // 0xf2
    u16 rot_x;                      // 0xf4
    u16 rot_y;                      // 0xf6
    u16 rot_z;                      // 0xf8
    u16 pickup_x_rotation;          // 0xfa
    u16 pickup_y_rotation;          // 0xfc
    char name[0x10];                // 0xfe
    i16 platform_id;                // 0x10e
    i16 platform_id2;               // 0x110
    u8 pad112[0x118 - 0x112];
    u8 b118;         // 0x118
    i8 score_mult;   // 0x119
    u8 b11a;         // 0x11a
    u8 b11b;         // 0x11b
    i8 b11c;         // 0x11c
    u8 b11d;         // 0x11d
    i8 throw_spin_x; // 0x11e

    union {
        struct {
            u16 b122_0 : 1;         // 0x122
            u16 transform_type : 2; // 0x122 bits 1-2
            u16 b122_3 : 1;         // 0x122 bit 3
            u16 b122_4 : 1;         // 0x122 bit 4
            u16 b122_5 : 1;         // 0x122 bit 5
            u16 b122_6 : 1;         // 0x122 bit 6
            u16 b122_7 : 1;         // 0x122 bit 7
            u16 b122_8 : 1;         // 0x122 bit 8
            u16 b122_9 : 1;         // 0x122 bit 9
            u16 b122_10 : 1;        // 0x122 bit 10
        };

        u16 b122; // 0x122
    }; // 0x11f

    u8 b121; // 0x121
    u16 torpedo_type : 3;
    f32 scale; // 0x124
};

extern "C" i32 NuAtan2D(f32 dx, f32 dy);

// from lb1 gameapi/unk_00639300.cpp
extern "C" i32 FaceOpponent(struct gameobject_s *object_, nuvec_s *position) {
    struct GameObject_s *object = (struct GameObject_s *)object_;
    if (position == 0) {
        GameObject_s *target = object->force_target;
        if (target != 0) {
            if (!(target->flags1fc & 1) || !(target->flags1fc & 0x1000)) {
                return 0;
            }
            if (target->b257 != 0) {
                return 0;
            }
            position = &target->position;
        } else {
            if (object->blowup_target == 0) {
                return 0;
            }
            position = &object->blowup_target->mid_position;
        }
    }
    if (position != 0) {
        object->movement_facing_angle = NuAtan2D(position->x - object->position.x, position->z - object->position.z);
        return 1;
    }
    return 0;
}

f32 Unk_InlineUser_005dd2b0(i32 angle) {
    return NuCosApprox_005dd2b0(angle);
}

i32 ObjOpponentStillThere(GAMEOBJECT *object, GAMEOBJECT *opponent, f32 gap) {
    NUVEC forward;
    NUVEC difference;
    f32 distance;
    f32 dot;
    f32 radius;
    f32 radius_squared;
    if (object->player.force_target == NULL) {
        return 0;
    }
    NuVecRotateY(&forward, &v001, object->movement_angle);
    distance = NuVecDistSqr(&opponent->position, &object->position, &difference);
    dot = forward.x * difference.x + forward.z * difference.z;
    if ((!((object->player.context_variant_flags >> 7) & 1) && dot >= 0.0f) ||
        (((object->player.context_variant_flags >> 7) & 1) && dot <= 0.0f)) {
        radius = object->bounds_radius + opponent->bounds_radius;
        radius += gap;
        radius_squared = radius * radius;
        if (distance < radius_squared) {
            return 1;
        }
    }
    return 0;
}

struct Obj005ddfb0 {
    u8 pad0[0x11a4 - 0x0];
    f32 f11a4;
    f32 f11a8;
    u8 pad11ac[0x1288 - 0x11ac];
    u32 f1288;
    u8 pad128c[0x1299 - 0x128c];
    u8 f1299;
    u8 pad129a[0x129c - 0x129a];
};

extern i32 g_unk00935184;
extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

extern i32 g_unk00935184;

extern i32 g_unk00935184;

// from lb1 gameapi/unk_00639330.cpp
void SetWeaponOut(GameObject_s *object) {
    if (g_unk00935184 == 0) {
        char context = object->b9db;
        if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
            object->b9db = -1;
        }
        object->weapon_scale = 1.0f;
        object->flags130c |= 0x40000;
        object->weapon_scale_state = 0;
    }
}

struct ANIMPACKET_s;
i32 CurrentAnim(ANIMPACKET_s *packet);

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    }; // 0x00

    union {
        f32 previous_time;
        f32 field_0x04;
    }; // 0x04

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    }; // 0x10

    union {
        f32 blend_target_time;
        f32 time2;
    }; // 0x14

    u8 pad18[0x20 - 0x18];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u8 pad24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    }; // 0x38

    union {
        i16 requested_animation;
        i16 field_0x3a;
    }; // 0x3a

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f;              // 0x3f
    u8 event_mask;            // 0x40
    u8 pad_0x41;              // 0x41

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};

struct CHARACTERMODEL_s {
    u8 pad0[0x2 - 0x0];
    u8 flags; // 0x2
    u8 pad3[0x8 - 0x3];
    struct CHARACTERANIM_s **animation_configs;
    u8 padc[0x6c - 0xc];
};

struct CHARACTERANIM_s {
    char *name; // 0x00

    union {
        u32 flags; // 0x04
        u8 b4;     // 0x04 low byte
    }; // 0x04

    i16 animation_id;       // 0x08
    u8 locator;             // 0x0a
    u8 stop_frame;          // 0x0b
    u8 minimum_repetitions; // 0x0c
    u8 maximum_repetitions; // 0x0d
    i8 playback_rate;       // 0x0e
    i8 movement_rate_cap;   // 0x0f
    f32 blend_in_time;      // 0x10
    f32 blend_out_time;     // 0x14
    f32 movement_speed;     // 0x18
    f32 speed_x;            // 0x1c
    f32 action_speed;       // 0x20
    u8 event_frames[4];     // 0x24
};

// from lb1 gameapi/unk_00639300.cpp
extern "C" void FastWeaponOut(GameObject_s *object, i32 force_sound) {
    if (g_unk00935184 == 0) {
        char context = object->b9db;
        if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
            object->b9db = -1;
        }
        if (force_sound != 0 && object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
            i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
            if (current_animation == -1 || ((struct CHARACTERMODEL_s *)object->p50)->animation_configs[current_animation] == 0 ||
                (((struct CHARACTERMODEL_s *)object->p50)->animation_configs[current_animation]->flags & 0x100000) == 0) {
                u32 model_flags = ((CHARACTERDATA *)object->p54)->model_flags;
                if ((model_flags & 8) != 0) {
                    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
                        GameAudio_PlaySfx(0x49, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
                    }
                } else if ((model_flags & 0x80) != 0) {
                    GameAudio_PlaySfx(0x51, &object->v80, 0, 1);
                }
            }
        }
        object->weapon_scale_rate = 5.0f;
        object->weapon_scale_state = 1;
    }
}

extern i32 g_unk00935184;
extern "C" void FastWeaponOut(GameObject_s *object, i32 force_sound);

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern "C" void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation);

struct Unk_GameObject54 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    struct Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

struct Unk_GameObject112c {
    u8 pad0[0x28 - 0x0];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x5c - 0x2c];
};

// from lb1 gameapi/unk_00639330.cpp
void WeaponOutCode(GameObject_s *object) {
    f32 start;
    f32 end;
    f32 *time;
    if (g_unk00935184 != 0 || LEGOCONTEXT_WEAPONOUT == -1 || object->b9db != LEGOCONTEXT_WEAPONOUT) {
        return;
    }
    if (object->p112c->input_magnitude > 0.0f && (*(u32 *)((u8 *)object->p54->p24 + 0xf8) & 0x4000) == 0) {
        if (object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
            FastWeaponOut(object, 0);
        }
        object->b9db = -1;
        return;
    }
    if ((object->anim_blending && object->blend_target_animation != object->s9d0) ||
        (!object->anim_blending && object->animation_index != object->s9d0)) {
        object->weapon_scale = 0.0f;
        return;
    }
    start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
    object->f98c -= FRAMETIME;
    if (object->f98c <= 0.0f) {
        object->b9db = -1;
        if (object->weapon_scale != 0.0f) {
            return;
        }
    } else {
        if (object->weapon_scale != 0.0f || object->weapon_scale_state == 1 || object->requested_anim != object->s9d0) {
            return;
        }
        time = object->anim_blending ? &object->blend_target_time : ((f32 *)((u8 *)(object) + 0x8));
        if (!(*time >= start)) {
            return;
        }
    }
    end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
    object->weapon_scale_state = 1;
    object->weapon_scale_rate = 1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
    if ((object->p54->model_flags & 8) != 0) {
        if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x49, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else {
        GameAudio_PlaySfx(0x51, &object->v80, 0, 1);
    }
    ResetCharacterIdle(object, 1, object->s162c);
}

extern i32 g_unk00935184;
extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
extern "C" float NuAnimEndFrame(void *animation_data);

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern "C" void FastWeaponOut(GameObject_s *object, i32 force_sound);

struct Unk_GameObject50 {
    u8 pad0[0xc - 0x0];
    struct Unk_GameObject50_0c *p0c; // 0xc
    u8 pad10[0x18 - 0x10];
};

// from lb1 gameapi/unk_00639330.cpp
void SlowWeaponOut(GameObject_s *object) {
    i32 action;
    f32 end;
    f32 start;
    f32 finish;
    if (g_unk00935184 == 0) {
        if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
            action = Fighting_WeaponOutActionFn(object);
            if (action != -1 && ((void **)object->p50->p0c)[action] != NULL) {
                end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
                start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
                if (start < 1.0f) {
                    start = 1.0f;
                }
                if (start >= 1.0f && start < end) {
                    finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
                    if (finish > end) {
                        finish = end;
                    }
                    if (finish > start) {
                        object->b9db = (i8)LEGOCONTEXT_WEAPONOUT;
                        object->s9d0 = (i16)action;
                        object->f98c = AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
                        object->weapon_scale = 0.0f;
                        return;
                    }
                }
            }
        }
        FastWeaponOut(object, 1);
    }
}

// from lb1 gameapi/unk_00639330.cpp
void KeepWeaponOut(GameObject_s *object) {
    if (g_unk00935184 == 0) {
        object->weapon_scale = 1.0f;
        object->flags130c |= 0x40000;
        object->weapon_scale_state = 0;
        object->flags140c |= 0x40;
    }
}

extern i32 g_unk00935184;

// from lb1 gameapi/unk_00639330.cpp
void SetWeaponIn(GameObject_s *object) {
    if (g_unk00935184 == 0) {
        char context = object->b9db;
        if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
            object->b9db = -1;
        }
        object->weapon_scale = 0.0f;
        object->flags130c &= ~0x40000;
        object->weapon_scale_state = 0;
    }
}

// from lb1 gameapi/unk_00639300.cpp
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound) {
    if (g_unk00935184 == 0) {
        char context = object->b9db;
        if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
            object->b9db = -1;
        }
        if (force_sound != 0 && object->weapon_scale == 1.0f && object->weapon_scale_state != 2) {
            i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
            if (current_animation == -1 || ((struct CHARACTERMODEL_s *)object->p50)->animation_configs[current_animation] == 0 ||
                (((struct CHARACTERMODEL_s *)object->p50)->animation_configs[current_animation]->flags & 0x200000) == 0) {
                u32 model_flags = ((CHARACTERDATA *)object->p54)->model_flags;
                if ((model_flags & 8) != 0) {
                    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
                        GameAudio_PlaySfx(0x48, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
                    }
                } else if ((model_flags & 0x80) != 0) {
                    GameAudio_PlaySfx(0x50, &object->v80, 0, 1);
                }
            }
        }
        object->weapon_scale_rate = 5.0f;
        object->weapon_scale_state = 2;
    }
}

extern i32 g_unk00935184;
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern "C" void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation);

// from lb1 gameapi/unk_00639330.cpp
void WeaponInCode(GameObject_s *object) {
    f32 start;
    f32 left;
    f32 *time;
    if (g_unk00935184 != 0 || LEGOCONTEXT_WEAPONIN == -1 || object->b9db != LEGOCONTEXT_WEAPONIN) {
        return;
    }
    if (object->p112c->input_magnitude > 0.0f && (*(u32 *)((u8 *)object->p54->p24 + 0xf8) & 0x4000) == 0) {
        if (object->weapon_scale == 1.0f && object->weapon_scale_state != 2) {
            FastWeaponIn(object, 0);
        }
        object->b9db = -1;
        return;
    }
    if ((object->anim_blending && object->blend_target_animation != object->s9d0) ||
        (!object->anim_blending && object->animation_index != object->s9d0)) {
        object->weapon_scale = 1.0f;
        return;
    }
    start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
    left = object->f98c - FRAMETIME;
    object->f98c = left;
    if (left <= 0.0f) {
        object->b9db = -1;
        if (object->weapon_scale != 1.0f) {
            return;
        }
    } else {
        if (object->weapon_scale != 1.0f || object->weapon_scale_state == 2 || object->requested_anim != object->s9d0) {
            return;
        }
        time = object->anim_blending ? &object->blend_target_time : ((f32 *)((u8 *)(object) + 0x8));
        if (!(*time >= start)) {
            return;
        }
    }
    f32 end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
    object->weapon_scale_state = 2;
    object->weapon_scale_rate = 1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
    if ((object->p54->model_flags & 8) != 0) {
        if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x48, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else {
        GameAudio_PlaySfx(0x50, &object->v80, 0, 1);
    }
    ResetCharacterIdle(object, 1, object->s162c);
}

extern i32 g_unk00935184;
extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound);

// from lb1 gameapi/unk_00639330.cpp
void SlowWeaponIn(GameObject_s *object) {
    i32 action;
    f32 end;
    f32 start;
    f32 finish;
    if (g_unk00935184 == 0) {
        if (LEGOCONTEXT_WEAPONIN != -1) {
            action = -1;
            if (Fighting_WeaponInActionFn != NULL) {
                action = Fighting_WeaponInActionFn(object);
            }
            if (((void **)object->p50->p0c)[action] != NULL) {
                end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
                start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
                if (start < 1.0f) {
                    start = 1.0f;
                }
                if (start >= 1.0f && start < end) {
                    finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
                    if (finish > end) {
                        finish = end;
                    }
                    if (finish > start) {
                        object->b9db = (i8)LEGOCONTEXT_WEAPONIN;
                        object->s9d0 = (i16)action;
                        object->f98c = AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
                        object->weapon_scale = 1.0f;
                        return;
                    }
                }
            }
        }
        FastWeaponIn(object, 1);
    }
}

extern i32 g_unk00935184;

// from lb1 gameapi/unk_00639330.cpp
void FUN_005ddea0(GameObject_s *object) {
    if (g_unk00935184 != 0) {
        return;
    }
    object->flags130c &= ~0x40000;
    object->weapon_scale = 0.0f;
    object->flags140c &= ~0x40;
    object->weapon_scale_state = 0;
}

// from lb1 gameapi/unk_00639330.cpp
void FUN_005ddfb0(Obj005ddfb0 *o) {
    if (g_unk00935184 != 0) {
        return;
    }
    switch (o->f1299) {
        case 1:
            o->f11a4 = SeekLinearF(o->f11a4, 1.0f, o->f11a8 * FRAMETIME);
            if (o->f11a4 >= 1.0f) {
                o->f1288 |= 0x40000;
                o->f1299 = 0;
            }
            break;
        case 2:
            o->f11a4 = SeekLinearF(o->f11a4, 0.0f, o->f11a8 * FRAMETIME);
            if (o->f11a4 <= 0.0f) {
                o->f1288 &= ~0x40000;
                o->f1299 = 0;
            }
            break;
    }
}

i32 NewBlockAction(GAMEOBJECT *object) {
    i32 actions[3];
    i32 count = 0;
    i32 action;
    for (action = 0; count < 3 && action < apicharsys->model_id_capacity; ++action) {
        if ((((API_ACTION_INFO *)PlayerBlockActionInfo)[action].flags & 8) != 0 && object->character_model->model_data_b[action] != NULL) {
            actions[count++] = action;
        }
    }
    if (count == 0) {
        return 0;
    }
    if (count > 1) {
        do {
            action = actions[qrand() / (0xffff / count + 1)];
        } while (action == object->player.previous_block_animation);
    } else {
        action = actions[0];
    }
    object->player.previous_block_animation = (i16)action;
    object->player.context_animation = (i16)action;
    return 1;
}

struct Unk005de140Obj {
    u8 gap0[0x80 - 0x0];
    nuvec_s v80;
    u8 gap8c[0x994 - 0x8c];
    void *p994;
};

u32 ObjBlocking(GameObject_s *object);

// from lb1 gameapi/unk_00639330.cpp
void FUN_005de140(Unk005de140Obj *obj) {
    if (obj->p994 != NULL && ObjBlocking((GameObject_s *)obj->p994) != 0) {
        GameAudio_PlaySfx(0x4a, &obj->v80, GameAudio_GetPlrSfxBits(obj->p994), 0);
    }
}

i32 CanStepBack(GAMEOBJECT *object) {
    i8 context = object->player.character_context;
    if ((CInfo[context].flags & 0x10000) != 0) {
        return 1;
    }
    if (LEGOCONTEXT_JUMP != -1 && context == LEGOCONTEXT_JUMP && object->player.action_movement_state == JUMP_KIND_LUNGE) {
        return 1;
    }
    if ((object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) && LEGOCONTEXT_COMBO != 0 &&
        context == LEGOCONTEXT_COMBO) {
        return 1;
    }
    return 0;
}

struct Unk0063a2f0Def {
    u8 gap0[0xf0 - 0x0];
    u32 flags;
};

struct Unk0063a2f0Inner {
    char pad0[0x24];
    Unk0063a2f0Def *def;
};

struct Unk005de200Obj {
    u8 gap0[0x50 - 0x0];
    void *model;
    Unk0063a2f0Inner *p54;
    u8 gap58[0x5a - 0x58];
    u16 facing;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s v80;
    u8 gap8c[0xac - 0x8c];
    f32 radius;
    u8 gapb0[0x1dc - 0xb0];
    f32 bounds_radius;
    u8 gap1e0[0x994 - 0x1e0];
    Unk005de200Obj *force_target;
    char *blowup;
    u8 pad99c[0x9ba - 0x99c];
    i16 s9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 b9c5;
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 b9c8;
    u8 pad9c9[0x13a4 - 0x9c9];
    f32 velocity_x;
    f32 f13a8;
    f32 velocity_z;
};

extern i32 g_unk009604a8;
extern i32 g_unk00933c1c;

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern "C" f32 NuFsqrt(f32 f);
f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

i32 StepBackFromTarget(Unk005de200Obj *object);

struct Unk005de430View {
    u8 gap0[0x80 - 0x0];
    nuvec_s v80;
    u8 gap8c[0x994 - 0x8c];
    void *p994;
    u8 pad998[0x9cc - 0x998];
    u32 f9cc;
    u8 pad9d0[0x129a - 0x9d0];
    u8 b129a;
    u8 b129b;
};

// from lb1 gameapi/unk_00639330.cpp
void FUN_005de430(Unk005de430View *o, u8 v) {
    o->f9cc |= 0x40;
    o->b129a |= 5;
    o->b129b = v;
    if (*((u8 *)o + 0x1fc) & 0x80) {
        if (Player_HasDoubleWeaponDamage((GAMEOBJECT *)o) != 0) {
            o->b129b += o->b129b;
        }
    }
    if (o->p994 != NULL && ObjBlocking((GameObject_s *)o->p994) != 0) {
        GameAudio_PlaySfx(0x4a, &o->v80, GameAudio_GetPlrSfxBits(o->p994), 0);
    }
}

i32 (*CanStartHoldFn)(GAMEOBJECT *) = 0;

extern "C" void StartHold(GAMEOBJECT *object) {
    if (CanStartHoldFn == NULL) {
        return;
    }
    if (CanStartHoldFn(object) == 2) {
        object->player.hold_timer = 0.0f;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    if (LEGOCONTEXT_HOLD != -1 && NewBlockAction(object)) {
        object->player.character_context = (i8)LEGOCONTEXT_HOLD;
        object->player.context_timer = 0.3f;
        PlaySabreSfx(NULL, object, NULL, 1);
        return;
    }
    object->player.character_context = CHARACTER_CONTEXT_NONE;
}

extern "C" void Fighting_UpdateHoldContext(GAMEOBJECT *object) {
    if (LEGOCONTEXT_HOLD != -1 && object->player.character_context == LEGOCONTEXT_HOLD) {
        if (object->player.context_timer > 0.0f) {
            object->player.context_timer -= FRAMETIME;
        } else if ((object->player.pad->buttons_held & GAMEPAD_ACTION) == 0) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
    }
}

extern "C" i32 LEGOCONTEXT_HOLD;
extern "C" u32 GAMEPAD_ACTION;

// from lb1 gameapi/unk_00639330.cpp
void FUN_005de580(char *obj) {
    if (LEGOCONTEXT_HOLD != -1 && *(i8 *)(obj + 0x9c5) == LEGOCONTEXT_HOLD) {
        if (*(f32 *)(obj + 0x980) > 0.0f) {
            *(f32 *)(obj + 0x980) = *(f32 *)(obj + 0x980) - FRAMETIME;
        } else if ((*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_ACTION) == 0) {
            *(i8 *)(obj + 0x9c5) = -1;
        }
    }
}
