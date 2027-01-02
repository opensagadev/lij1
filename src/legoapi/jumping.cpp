// legoapi/jumping.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/animation_ids.h"
#include "legoapi/characters/motion/contexts.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/nu2api/numath/nutrig.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00934074 = 1.14f;
f32 g_unk00934078 = 1.0f;
f32 g_unk0093407c = 0.3f;
f32 g_unk00934080 = 1.0f;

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

extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" i16 LEGOACT_FALL;

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    char anim_packet[0x39 - 8];
    u8 pad39[0x50 - 0x39];
    struct CHARACTERMODEL_s *p50;
    struct Unk_GameObject54 *p54;
    u16 yaw58;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    u8 pad98[0xa8 - 0x98];
    f32 scale;
    u8 padac[0x178 - 0xac];
    nuvec_s collision_min;
    u8 pad184[0x1d8 - 0x184];
    f32 respawn_timer;
    u8 pad1dc[0x1e0 - 0x1dc];
    f32 height;
    u8 pad1e4[0x1fc - 0x1e4];

    union {
        u32 flags1fc;
        u8 b1fc;
    };

    u8 pad200[0x220 - 0x200];
    f32 water_height;
    u8 pad224[0x246 - 0x224];
    u16 u246;
    u8 pad248[0x24d - 0x248];
    i8 ground_flags;
    u8 pad24e[0x24f - 0x24e];
    i8 ground_layer;
    u8 pad250[0x251 - 0x250];
    i8 surface;
    u8 is_underwater;
    u8 intersects_water;
    u8 pad254[0x290 - 0x254];
    u32 u290;
    u8 pad294[0x418 - 0x294];
    u32 u418;
    u8 pad41c[0x480 - 0x41c];
    u32 flags480;
    u8 pad484[0x94c - 0x484];

    union {
        struct {
            nuvec_s external_force;
            nuvec_s v958;
            u8 pad964[0x978 - 0x964];
        };

        nuvec_s carry_basis[3];
    };

    f32 jump_press_timer;
    u8 pad97c[0x980 - 0x97c];
    f32 f98c;
    u8 pad984[0x988 - 0x984];
    f32 f998;
    u8 pad98c[0x990 - 0x98c];
    f32 jump_start_height;
    struct GameObject_s *force_target;
    struct GIZMOBLOWUP_s *blowup_target;
    void *p99c;
    u8 pad9a0[0x9a8 - 0x9a0];
    struct TECHNO_s *techno;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 s9d0;
    u8 pad9bc[0x9c1 - 0x9bc];
    u8 landing_followup;
    u8 pad9c2[0x9c3 - 0x9c2];
    u8 b9d9;
    u8 b9da;
    char b9db;
    u8 pad9c6[0x9c7 - 0x9c6];
    char special_move;
    u8 action_movement_state;
    u8 jump_sequence;
    u8 pad9ca[0x9cc - 0x9ca];
    u32 flags9e4;
    u8 pad9d0[0x9e0 - 0x9d0];
    char mini_anim_packet[280];
    u8 padaf8[0x1114 - 0xaf8];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c;
    u8 pad1130[0x1184 - 0x1130];
    struct GameObject_s *airborne_collision_target;
    u8 pad1188[0x118c - 0x1188];
    f32 ground_contact_grace_timer;
    f32 jump_reentry_timer;
    f32 airborne_input_timer;
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend;
    u8 pad11a4[0x11b0 - 0x11a4];
    f32 delayed_turn_timer;
    u8 pad11b4[0x11c0 - 0x11b4];
    f32 quick_shoot_timer;
    u8 pad11c4[0x11cc - 0x11c4];
    f32 jump_variant_timer;
    f32 jump_chain_timer;
    u8 pad11d4[0x11fc - 0x11d4];
    f32 fall_animation_timer;
    u8 pad1200[0x1240 - 0x1200];
    f32 f1240;
    u8 pad1244[0x1274 - 0x1244];
    u16 current_input_angle;
    u8 pad1276[0x1288 - 0x1276];
    u32 flags1288;
    u32 flags128c;
    u8 pad1290[0x1298 - 0x1290];
    u8 jump_variant_state;
    u8 pad1299[0x12a0 - 0x1299];
    u8 action_suppressed;
    u8 pad12a1[0x12a6 - 0x12a1];
    u8 slam_effect;
    u8 pad12a7[0x1370 - 0x12a7];
    u32 flags1370;
    u32 flags1410;
    u32 flags1378;
    u32 flags137c;
    u8 pad1380[0x1398 - 0x1380];
    f32 big_jump_height;
    u8 pad139c[0x1488 - 0x139c];
    f32 bottom1524;
    u8 pad148c[0x14d4 - 0x148c];
    f32 fall_acceleration_timer;
    u8 pad14d8[0x14f8 - 0x14d8];
    i16 terrain_contact_mask;
    u8 pad14fa[0x150c - 0x14fa];
    i16 type15b0;
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count;
    u8 pad151d[0x15ac - 0x151d];
    i16 jump_animation;
    i16 land_animation;
};

i32 Unk005b6160(char *);

i16 (*g_unk00934084)(GameObject_s *) = (i16(*)(GameObject_s *))Unk005b6160;

i32 Unk005b61b0(char *);

i16 (*g_unk00960bd8)(char *) = (i16(*)(char *))Unk005b61b0;
f32 g_unk0093408c = 3.0f;
f32 g_unk00934090 = -15.0f;

void SuperCarry_Release(struct GameObject_s *object);
extern "C" i32 LEGOCONTEXT_JUMP;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };

    union {
        f32 previous_time;
        f32 field_0x04;
    };

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    };

    union {
        f32 blend_target_time;
        f32 time2;
    };

    u8 pad_0x18[0x20 - 0x18];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u8 pad_0x24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    };

    union {
        i16 requested_animation;
        i16 field_0x3a;
    };

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f[0x42 - 0x3f];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};

extern "C" void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);

extern i32 g_unk00acc2cc;
nuvec_s *FUN_005de5e0(struct Unk63a750Obj *attacker, struct Unk63a750Obj *target, f32 unused, f32 gap);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 c);
extern f32 g_unk00935578;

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

f32 Unk_InlineUser_005b5db0(i32 angle) {
    return NuSinApprox(angle);
}

// from lb1 gameapi/unk_005cf5c0.cpp
static void Unk005b5e70(char *obj) {
    if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf8) & 0x80000000) && !(*(u32 *)(obj + 0x137c) & 0x100000)) {
        i32 sfx;
        g_unk00acc2cc = 1;
        if ((i32)FUN_005de5e0((struct Unk63a750Obj *)obj, (struct Unk63a750Obj *)(*(i32 *)(obj + 0x994)), 1.0f, 1.0f)) {
            NewBuzzFrames((nupad_s *)(**(void ***)(obj + 0x1114)), 2, 0);
            sfx = 0x5e;
        } else {
            NewBuzzFrames((nupad_s *)(**(void ***)(obj + 0x1114)), 1, 0);
            sfx = 0x5f;
        }
        GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80), GameAudio_GetPlrSfxBits(obj), 0);
        g_unk00acc2cc = 0;
    } else {
        FUN_005de5e0((struct Unk63a750Obj *)obj, (struct Unk63a750Obj *)(*(i32 *)(obj + 0x994)), g_unk00935578, g_unk00935578);
    }
}

void Unk_InlineUser_005b5e70(char *obj) {
    Unk005b5e70(obj);
}

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b5f40(char *obj, i32 type, i32 sfx) {
    SuperCarry_Release((struct GameObject_s *)obj);
    i32 g = LEGOCONTEXT_JUMP;
    if (g != -1) {
        *(f32 *)(obj + 0x980) = 0.0f;
        *(u8 *)(obj + 0x9c5) = (u8)g;
        *(u8 *)(obj + 0x9c8) = (u8)type;
        *(i16 *)(obj + 0x9ba) = *(i16 *)(obj + 0x15ac);
        i32 c = (type == 4 || type == 3);
        *(f32 *)(obj + 0x990) = *(f32 *)(obj + 0x17c);
        *(f32 *)(obj + 0x98c) = 0.0f;
        *(u32 *)(obj + 0x9cc) = ((c & 1) << 17) | (*(u32 *)(obj + 0x9cc) & 0xffe4dfff);
        *(u8 *)(obj + 0x9c9) = 1;
        if (sfx != -1) {
            GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
        } else if ((u8)type != 6 && (u8)type != 7) {
            PlayJumpSfx((gameobject_s *)((struct GameObject_s *)obj), 0);
        }
        *(f32 *)(obj + 0x978) = 0.0f;
    }
    *(u8 *)(obj + 0x24d) = 0;
    *(i16 *)(obj + 0x14f8) = 0;
    *(f32 *)(obj + 0x6c) = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x68);
    *(u32 *)(obj + 0x1288) |= 0x200000;
    *(f32 *)(obj + 0x11b0) = 0.0f;
    *(f32 *)(obj + 0x1194) = 0.0f;
    *(i32 *)(obj + 0x1184) = 0;
    ResetAnimPacket((struct ANIMPACKET_s *)(obj + 8), -1);
    *(i16 *)(obj + 0x244) = 0;
    *(i16 *)(obj + 0x248) = 0;
    *(u8 *)(obj + 0x151e) = 2;
}

// from lb1 gameapi/unk_005cf5c0.cpp
void Unk005b60f0(char *obj) {
    i32 v = LEGOCONTEXT_JUMP;
    if (v != -1) {
        *(u8 *)(obj + 0x9c5) = (u8)v;
        *(u8 *)(obj + 0x9c8) = 0;
        *(i16 *)(obj + 0x9ba) = LEGOACT_FALL;
        *(f32 *)(obj + 0x978) = 0.0f;
        u32 f = *(u32 *)(obj + 0x9cc);
        f = (f & 0xffed5fff) | 0x90000;
        *(u8 *)(obj + 0x9c9) = 2;
        *(u32 *)(obj + 0x9cc) = f;
        *(i32 *)(obj + 0x1184) = 0;
    } else {
        *(i32 *)(obj + 0x1184) = 0;
    }
}

extern i16 g_unk009349b8;
extern i16 g_unk009349a8;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 Unk005b6160(char *obj) {
    i16 a = g_unk009349b8;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    a = g_unk009349a8;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    return *(i16 *)(obj + 0x15ac);
}

extern i16 g_unk009349bc;
extern i16 g_unk009349b0;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 Unk005b61b0(char *obj) {
    i16 a = g_unk009349bc;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    a = g_unk009349b0;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    return *(i16 *)(obj + 0x15ae);
}

extern i32 g_unk00933c20;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern i16 g_unk009349c0;

struct JumpCharacterConfig {
    u8 pad0[0x68 - 0x0];
    f32 jump_speed; // 0x68
    u8 pad6c[0x70 - 0x6c];
    f32 jump_height;  // 0x70
    f32 jump_2_speed; // 0x74
    u8 pad78[0x7c - 0x78];
    f32 jump_2_height; // 0x7c
    u8 pad80[0x84 - 0x80];
    f32 hover_time; // 0x84
    u8 pad88[0xf0 - 0x88];
    u32 flagsf0; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flagsf8; // 0xf8
    u32 flagsfc; // 0xfc
    u8 pad100[0x1a0 - 0x100];
    u8 hover_fall_mode; // 0x1a0
};

struct Unk_GameObject54 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    JumpCharacterConfig *game_character; // 0x24
    u8 pad28[0x3c - 0x28];
};

// from lb1 gameapi/unk_005cf5c0.cpp
i32 StartBigJump(GameObject_s *object, nuvec_s *destination, i32 mode, f32 height, f32 duration_scale, i32 animation, i32 use_dest) {
    if (g_unk00933c20 == -1) {
        return 0;
    }
    if ((object->p54->model_flags & 0x200000) != 0) {
        return 0;
    }
    Player_ClearContext((GAMEOBJECT *)object, 0);
    Player_ResetContexts((PLAYERPACKET *)object);
    object->b9da = (u8)animation;
    object->b9db = (i8)g_unk00933c20;
    object->b9d9 = 1;
    object->s9d0 = (i16)g_unk00934084(object);
    object->f998 = AnimDuration((i16)object->type15b0, object->s9d0, 0.0f, 0.0f, 0);
    if (object->f998 == 0.0f) {
        object->f998 = 1.0f;
        object->s9d0 = g_unk009349c0;
    } else {
        ResetAnimPacket((ANIMPACKET_s *)&object->anim_packet, -1);
    }
    object->f998 *= duration_scale;
    object->external_force = object->position;
    object->f98c = 0.0f;
    object->v958 = *destination;
    object->techno = (TECHNO_s *)(use_dest ? destination : 0);
    object->v958.y -= object->bottom1524 * object->scale;
    object->u246 = object->yaw58 = *(u16 *)((u8 *)object + 0x5a) =
        NuAtan2D(destination->x - object->external_force.x, destination->z - object->external_force.z);
    object->flags1410 = (object->flags1410 & ~0x8000) | ((mode & 1) << 15);
    PlayJumpSfx((gameobject_s *)object, 2);
    object->flags480 |= 0x2000000;
    object->u418 = 0;
    (*(f32 *)((u8 *)(object) + 0x1398)) = height;
    if (height < 0.0f) {
        (*(f32 *)((u8 *)(object) + 0x1398)) = 0.0f;
    }
    object->flags9e4 &= ~0x200;
    return 1;
}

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

extern i32 g_unk00933c80;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6590(char *obj) {
    f32 zero = 0.0f;
    i16 a = *(i16 *)(obj + 0x15ae);
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        i32 b = g_unk00933c80;
        if (b != -1) {
            if (!(*(f32 *)(*(char **)(obj + 0x1114) + 0x28) != zero)) {
                *(i16 *)(obj + 0x9ba) = a;
                *(u8 *)(obj + 0x9c5) = (u8)b;
                *(f32 *)(obj + 0x980) = AnimDuration(*(i16 *)(obj + 0x150c), a, zero, zero, 1);
                *(f32 *)(obj + 0x1190) = 0.2f;
                ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
                return 1;
            }
        }
    }
    *(u8 *)(obj + 0x9c5) = 0xff;
    return 0;
}

extern i32 g_unk00933c80;
#define HASANIM005b6630(obj, a) ((*(i32 **)(*(char **)((obj) + 0x50) + 0xc))[a] != 0)

struct Vehicle005cfe60 {
    u8 pad0[0x14];
    u8 b14_0 : 1;
    u8 b14_1 : 1;
    u8 b14_2 : 1; // 0x14 bit 2
    u8 b14_3 : 1; // 0x14 bit 3
    u8 b14_4 : 3;
    u8 b14_7 : 1; // 0x14 bit 7
};

#define VEH005b6630(obj) (*(Vehicle005cfe60 **)((obj) + 0x1144))
extern i16 g_unk009619a8;
extern i16 g_unk009619ac;
extern i16 g_unk009619b0;
extern i32 (*g_unk00aae22c)(char *);
extern i16 g_unk009349c8;
extern i32 (*g_unk00ac94c4)(char *, i32);
extern i16 g_unk00934ad0;
extern i16 g_unk009349c4;
extern i16 g_unk009349b0;

struct MINIANIMPACKET_s {
    u8 pad0[0x18 - 0x0];
    u8 flags; // 0x18
    u8 pad19[0x24 - 0x19];
};

extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, nuvec_s *source);
extern "C" GAMECAMERA *GameCam;
extern "C" void NewRumble(struct nupad_s *pad, f32 strength, i32 a);

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6630(struct MoveObj *obj_, i32 action) {
    char *obj = (char *)obj_;
    PlayLandSfx((gameobject_s *)obj, 0, 0);
    if (g_unk00933c80 != -1) {
        if (action != -1 && HASANIM005b6630(obj, action)) {
            *(i16 *)(obj + 0x9ba) = (i16)action;
        } else if (g_unk00aae22c != 0 && g_unk00aae22c(obj) && g_unk009349c8 != -1 && HASANIM005b6630(obj, g_unk009349c8)) {
            *(i16 *)(obj + 0x9ba) = g_unk009349c8;
        } else if (g_unk00ac94c4 != 0 && g_unk00ac94c4(obj, 0) && g_unk00934ad0 != -1 && HASANIM005b6630(obj, g_unk00934ad0)) {
            *(i16 *)(obj + 0x9ba) = g_unk00934ad0;
        } else if (g_unk009349c4 != -1 && HASANIM005b6630(obj, g_unk009349c4)) {
            *(i16 *)(obj + 0x9ba) = g_unk009349c4;
        } else if (g_unk009349b0 != -1 && HASANIM005b6630(obj, g_unk009349b0)) {
            *(i16 *)(obj + 0x9ba) = g_unk009349b0;
        } else {
            *(i16 *)(obj + 0x9ba) = *(i16 *)(obj + 0x15ae);
        }
        if (HASANIM005b6630(obj, *(i16 *)(obj + 0x9ba))) {
            *(u8 *)(obj + 0x9c5) = (u8)g_unk00933c80;
            ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
            ResetMiniAnimPacket((MINIANIMPACKET *)(obj + 0x9e0), -1);
            *(f32 *)(obj + 0x11fc) = 0.0f;
            *(f32 *)(obj + 0x980) = AnimDuration(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x9ba), 0.0f, 0.0f, 1);
            u32 flags = *(u32 *)(obj + 0x128c);
            *(u32 *)(obj + 0x128c) = (flags & ~0x2000) | ((flags & 0x1000) << 1);
            if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf0) & 0x800000) {
                GameCam_Judder(GameCam, 0.5f, 0, (nuvec_s *)(obj + 0x80));
                NewRumble((nupad_s *)(**(void ***)(obj + 0x1114)), 0.4f, 0);
            }
            return 1;
        }
    }
    *(u32 *)(obj + 0x128c) &= ~0x1000;
    return 0;
}

extern i32 g_unk00933c54;
extern i16 g_unk00934a44;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6800(char *obj) {
    if (g_unk00933c54 == -1 || g_unk00934a44 == -1 || (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[g_unk00934a44] == 0) {
        return 0;
    }
    *(i8 *)(obj + 0x9c5) = (i8)g_unk00933c54;
    ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
    *(i16 *)(obj + 0x9ba) = g_unk00934a44;
    *(f32 *)(obj + 0x980) = AnimDuration(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x9ba), 0.0f, 0.0f, 1);
    if (*(f32 *)(obj + 0x980) <= 0.0f) {
        *(f32 *)(obj + 0x980) = 1.0f;
    }
    *(u32 *)(obj + 0x1288) |= 0x200000;
    *(f32 *)(obj + 0x11b0) = 0.0f;
    *(u32 *)(obj + 0x9cc) &= ~0x10000;
    *(f32 *)(obj + 0x1194) = 0.0f;
    PlayJumpSfx((gameobject_s *)obj, 2);
    return 1;
}

extern i32 g_unk00933c54;
extern "C" u32 GAMEPAD_JUMP;

i32 CurrentAnim(ANIMPACKET_s *packet);
extern "C" f32 FRAMETIME;
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, nuvec_s *source);
extern "C" GAMECAMERA *GameCam;
struct nupad_s;
extern "C" void NewRumble(struct nupad_s *pad, f32 strength, i32 a);
i32 FUN_005b6800(char *obj);

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b68e0(char *obj) {
    if (g_unk00933c54 != -1) {
        if (*(i8 *)(obj + 0x9c5) == g_unk00933c54) {
            if ((*(u32 *)(obj + 0x1288) & 0x200000) && !(*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_JUMP)) {
                *(u32 *)(obj + 0x1288) &= ~0x200000;
            }
            *(f32 *)(obj + 0x980) = *(f32 *)(0x980 + obj);
            if ((*(i32 **)(*(char **)(obj + 0x50) + 0xc))[*(i16 *)(obj + 0x9ba)] != 0 &&
                CurrentAnim((ANIMPACKET_s *)(obj + 8)) != *(i16 *)(obj + 0x9ba)) {
                return;
            }
            *(f32 *)(obj + 0x980) -= FRAMETIME;
            if (!(*(f32 *)(obj + 0x980) <= 0.0f)) {
                return;
            }
            *(u8 *)(obj + 0x9c5) = 0xff;
            if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf0) & 0x800000) {
                GameCam_Judder(GameCam, 0.25f, 0, (nuvec_s *)(obj + 0x80));
                NewRumble((nupad_s *)(*(void **)(*(char **)(obj + 0x1114))), 0.3f, 0);
            }
            if ((*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_JUMP) && !(*(u32 *)(obj + 0x1288) & 0x200000)) {
                FUN_005b6800(obj);
            } else {
                *(f32 *)(obj + 0x68) = 0.0f;
                *(f32 *)(obj + 0x70) = 0.0f;
            }
        }
    }
}

extern "C" i32 LEGOCONTEXT_JUMP;
extern i16 g_unk00934aac;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6a20(char *obj, f32 a) {
    if (LEGOCONTEXT_JUMP != -1) {
        u32 v;
        *(u8 *)(obj + 0x9c5) = (u8)LEGOCONTEXT_JUMP;
        *(u8 *)(obj + 0x9c8) = 4;
        *(i16 *)(obj + 0x9ba) = g_unk00934aac;
        *(f32 *)(obj + 0x980) = 0.0f;
        if (*(u8 *)(obj + 0x1fc) & 0x80) {
            *(u32 *)(obj + 0x1370) |= 0x2000;
        }
        *(f32 *)(obj + 0x6c) = a;
        *(u8 *)(obj + 0x9c9) = 0;
        PlayJumpSfx((gameobject_s *)obj, 4);
        NewRumble((nupad_s *)(**(void ***)(obj + 0x1114)), 0.5f, 0);
        v = *(u32 *)(obj + 0x9cc);
        *(f32 *)(obj + 0x978) = 0.0f;
        v &= 0xffefffff;
        v |= 0xa0000;
        *(u32 *)(obj + 0x9cc) = v;
        return 1;
    }
    return 0;
}

extern "C" i32 LookupDebrisEffect(char *name);
extern "C" i32 DebrisFindAllOfType(i32 effect_index, NUVEC *positions, i32 *handles, i32 capacity, i32 skip, i32 active_only);
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

// The players stand on a flower.
i32 FUN_005b6ad0(void) {
    i32 type = LookupDebrisEffect("FLOWER1");
    if (type != -1) {
        NUVEC position;
        i32 handle;
        i32 i = 0;
        while (DebrisFindAllOfType(type, &position, &handle, 1, i, 0) > 0) {
            if (player != NULL && NuVecDistSqr((NUVEC *)((u8 *)player + 0x19c), &position, NULL) < 1.0f) {
                return 1;
            }
            if (player2 != NULL && NuVecDistSqr((NUVEC *)((u8 *)player2 + 0x19c), &position, NULL) < 1.0f) {
                return 1;
            }
            i++;
        }
    }
    return 0;
}

extern "C" i32 LEGOCONTEXT_JUMP;

struct ClimbTypeEnt {
    u32 flags;
    char pad4[0x18];
};
struct ClimbType_s;

struct TERRSURFACE_s {
    u8 pad0[0x4 - 0x0];
    u32 flags; // 0x4
    u8 pad8[0x14 - 0x8];
    u32 flags_14;
    u8 pad18[0x1c - 0x18];
};
extern struct TERRSURFACE_s TerSurface[32];
// The terrain code addresses the surface flags on their own (0x009623cc).
#define ClimbTypes ((struct ClimbType_s *)&TerSurface[0].flags)
void FUN_005b5f40(char *obj, i32 type, i32 sfx);
extern i16 g_unk00934b30;
extern "C" u32 GAMEPAD_JUMP;
void MakeJumpReachHeight(char *obj, f32 a, i32 b);

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6ba0(char *obj) {
    i32 g = LEGOCONTEXT_JUMP;
    if (g == -1) {
        return 0;
    }
    if ((*(u8 *)(obj + 0x24d) & 2) && *(i8 *)(obj + 0x251) >= 0 && *(i8 *)(obj + 0x251) < 0x20 &&
        (((ClimbTypeEnt *)ClimbTypes)[*(i8 *)(obj + 0x251)].flags & 0x40000)) {
        i32 r;
        if (*(i8 *)(obj + 0x9c5) == g && *(f32 *)(obj + 0x978) > 0.0f) {
            r = 1;
        } else {
            r = 0;
        }
        Player_ClearContext((GAMEOBJECT *)obj, 0);
        FUN_005b5f40(obj, 0, -1);
        *(u32 *)(obj + 0x9cc) |= 0x80000;
        if (g_unk00934b30 != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[g_unk00934b30] != 0) {
            *(i16 *)(obj + 0x9ba) = g_unk00934b30;
        }
        if ((*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_JUMP) && !r) {
            MakeJumpReachHeight(obj, g_unk0093407c, 1);
            GameAudio_PlaySfx(0x7d, (nuvec_s *)(obj + 0x19c), r, r);
            return r + 1;
        }
        MakeJumpReachHeight(obj, g_unk00934078, 1);
        GameAudio_PlaySfx(0x7e, (nuvec_s *)(obj + 0x19c), 0, 0);
        return 1;
    }
    return 0;
}

extern i32 g_unk00933c1c;
extern i32 g_unk009604dc;
extern i16 g_unk00934aa4;

struct CHARACTERMODEL_s {
    u8 pad0[0xc - 0x0];
    void **animations;
    u8 pad10[0x6c - 0x10];
};

extern f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode, i32 gizmo_first, CONTEXTOPPONENT_s *ctx);
void SetWeaponOut(GameObject_s *object);

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b6ce0(char *obj, f32 x, f32 y) {
    i32 g = g_unk00933c1c;
    if (g == -1) {
        return;
    }
    f32 zero = 0.0f;
    *(u8 *)(obj + 0x9c5) = (u8)g;
    *(u8 *)(obj + 0x9c8) = 3;
    *(i16 *)(obj + 0x9ba) = g_unk00934aa4;
    *(f32 *)(obj + 0x980) = zero;
    *(u32 *)(obj + 0x9cc) &= 0xffffff7f;
    if (*(u8 *)(obj + 0x1fc) & 0x80) {
        *(u32 *)(obj + 0x1370) |= 0x2000;
    }
    *(f32 *)(obj + 0x6c) = x;
    *(u32 *)(obj + 0x9cc) = (*(u32 *)(obj + 0x9cc) & 0xffefffff) | 0x20000;
    *(f32 *)(obj + 0x978) = zero;
    *(u8 *)(obj + 0x9c9) = 0;
    if (y > zero) {
        f32 t = y - (*(f32 *)(obj + 0x17c) - *(f32 *)(obj + 0x990));
        if (t > zero) {
            f64 k = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x60) * -2.0;
            t = NuFsqrt(k * t);
            if (t > *(f32 *)(obj + 0x6c)) {
                *(f32 *)(obj + 0x6c) = t;
            }
        }
    }
    if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf8) & 0x80000000) && !(*(u32 *)(obj + 0x137c) & 0x100000)) {
        GameAudio_PlaySfx(0x5d, (nuvec_s *)(obj + 0x80), GameAudio_GetPlrSfxBits(obj), 0);
    } else {
        PlayJumpSfx((gameobject_s *)obj, 3);
    }
    NewBuzzFrames((nupad_s *)(**(void ***)(obj + 0x1114)), 1, 0);
    i32 anim = *(i16 *)(obj + 0x9ba);
    if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + anim * 4) != 0) {
        *(f32 *)(obj + 0x97c) = AnimSpeedZ((CHARACTERMODEL_s *)(*(void **)(obj + 0x50)), anim);
    } else {
        *(f32 *)(obj + 0x97c) = 1.5f;
    }
    SelectOpponent((GameObject_s *)obj, 2.0f, 1.0f, 2, 0, (CONTEXTOPPONENT_s *)(obj + 0x994));
    if (*(u8 *)(*(char **)(obj + 0x54) + 4) & 8) {
        SetWeaponOut((GameObject_s *)obj);
    }
}

struct WORLDINFO_s {
    u8 pad0[0x138 - 0x0];
    struct APIDEBRISSYS_s *debris_sys; // 0x138
};

struct GAMEPAD_s {
    struct nupad_s *bound_pad; // 0x00
    u32 buttons_held;          // 0x04
    u32 buttons_pressed;       // 0x08
    u8 pad0c[0x28 - 0xc];
    f32 input_magnitude; // 0x28
};

struct SUIT_s {
    u8 pad0[0xc - 0x0];
    i32 flags14; // 0x0c
};

struct CHARCONTEXTINFO_s {
    u8 pad0[0x8 - 0x0];
    u64 flags; // 0x08
};

struct Object_004350d0;
struct APIDEBRISSYS_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern i16 g_unk00934a3c;
extern i32 g_unk00933c84;
extern i32 g_unk00933c88;
extern i32 g_unk00933c8c;
extern i32 g_unk00933c90;
extern i32 g_unk00933c94;
extern i32 (*ClimbCheckFn)(void *obj);
extern i16 g_unk00934a9c;
i32 Unk_AnimState(GameObject_s *c);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void FUN_005de430(GameObject_s *o, u8 v);
extern i16 g_unk00934ac0;
extern void (*g_unk00ac14f4)(GameObject_s *);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
extern "C" void StartHold(GameObject_s *obj);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation);
i32 qrand(void);
extern i16 g_unk00934ab8;
i32 RotDiff(u16 current, u16 target);
extern i16 g_unk00934aa8;
extern f32 g_unk00ac14e0;
extern i16 g_unk00934ab0;
extern i32 (*g_unk00ac1500)(GameObject_s *, i32);
extern i16 g_unk00934a40;
extern i16 g_unk00934abc;
extern i16 g_unk009349b4;
extern i16 g_unk00934acc;
void UpdateLastSafePosition(GameObject_s *object);
extern "C" u32 GAMEPAD_SPECIAL;
extern i32 g_unk00ac14ec;
extern i32 g_unk00933c08;
extern "C" void FastWeaponOut(GameObject_s *object, i32 force_sound);
extern i32 g_unk009369b8;
extern i32 g_unk00ac14e8;
extern i32 (*g_unk00ac1504)(GameObject_s *);
extern i16 g_unk009349ac;
extern i16 g_unk00934ac8;
extern i16 g_unk00934ab4;
extern i32 LEGOCONTEXT_TECHNO;
u8 Technos_CheckConfigFlags(u8 flags);
extern i32 g_unk00933c2c;
extern i32 g_unk00933cb0;
i32 FUN_005e68c0(GameObject_s *obj);
extern i32 (*g_unk00ac14f0)(GameObject_s *);
void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 curve, i32 mode);
void FUN_00599240(char *t, char *o);
void FUN_0062dfd0(GameObject_s *object);
extern i32 g_unk00933c18;
extern i32 g_unk00ac14e4;
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern i16 g_unk00934ac4;
void FUN_004350d0(Object_004350d0 *obj, nuvec_s *pos);
f32 AnimStopFrame(CHARACTERMODEL_s *model, i32 animation);

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b6e90(GameObject_s *object, i32 jump_pressed, i32 jump_held, u32 animation_set, i32 action_pressed, i32 action_held,
                  i32 hit_effect) {
    WORLDINFO_s *world;
    i32 player_flag;
    i32 flip_kind;
    i32 force_flip;
    f32 frame;
    if (FUN_005b6ba0((char *)object)) {
        return;
    }
    if ((object->flags128c & 0x4000) != 0) {
        return;
    }
    force_flip = -1;
    world = WorldInfo_CurrentlyActive();
    flip_kind = 0;
    player_flag = (object->flags1fc >> 7) & 1;
    if (player_flag != 0 || (object->flags1370 & 0x400) != 0) {
        if (g_unk00934a44 != -1 && object->p50->animations[g_unk00934a44] != 0) {
            flip_kind = 1;
        } else if ((animation_set & 2) != 0 && g_unk00934a3c != -1 && object->p50->animations[g_unk00934a3c] != 0) {
            flip_kind = 2;
        }
    }
    if (object->jump_reentry_timer > 0.0f) {
        object->jump_reentry_timer -= FRAMETIME;
    }
    if (object->jump_chain_timer > 0.0f) {
        object->jump_chain_timer -= FRAMETIME;
    }

    if (object->b9db != -1 &&
        (object->b9db == g_unk00933c80 || object->b9db == g_unk00933c84 || object->b9db == g_unk00933c88 || object->b9db == g_unk00933c8c ||
         object->b9db == g_unk00933c90 || object->b9db == g_unk00933c94 || object->b9db == ZipUpLandCombatRollContext)) {
        if (object->f1240 != 0.0f) {
            object->b9db = -1;
        }
        if (object->b9db == g_unk00933c90 && (object->flags9e4 & 0x40) == 0) {
            frame = AnimListFrame(object->p50, object->s9d0, 0);
            if (frame > 0.0f) {
                f32 *time = AnimPlaying((animpacket_s *)object->anim_packet, object->s9d0, 1, 0);
                if (time != 0 && *time >= frame) {
                    if ((object->p54->model_flags & 8) != 0) {
                        FUN_005de430(object, 1);
                    } else {
                        Unk005b5e70((char *)object);
                    }
                }
            }
        } else if (object->b9db == ZipUpLandCombatRollContext) {
            frame = AnimStopFrame(object->p50, object->s9d0);
            if (frame > 0.0f) {
                f32 *time = AnimPlaying((animpacket_s *)object->anim_packet, object->s9d0, 1, 0);
                if (time != 0 && *time >= frame) {
                    object->b9d9 = 1;
                }
            }
        }
        if (object->b9db == ZipUpLandCombatRollContext && object->b9d9 == 1 && object->landing_followup == 1 && object->ground_flags != 0) {
            goto jump_takeoff;
        }
        if (jump_pressed != 0 && (g_unk00933c90 == -1 || object->b9db != g_unk00933c90) &&
            (g_unk00933c94 == -1 || object->b9db != g_unk00933c94) &&
            (ZipUpLandCombatRollContext == -1 || object->b9db != ZipUpLandCombatRollContext)) {
            goto jump_takeoff;
        }
        if ((object->flags1fc & 0x80) != 0 && object->p1114->input_magnitude > 0.0f && (object->flags128c & 0x2000) == 0 &&
            object->landing_followup == 0 && ZipUpLandCombatRollContext != -1 && object->b9db == ZipUpLandCombatRollContext &&
            object->b9d9 == 1 && Unk_AnimState(object)) {
            object->b9db = -1;
            return;
        }
        if (object->p1114->input_magnitude > 0.0f && (object->flags128c & 0x2000) == 0 &&
            ((object->flags1fc & 0x80) != 0 || object->b9db != g_unk00933c80 || object->s9d0 == -1 ||
             (object->s9d0 != g_unk009349c4 && object->s9d0 != g_unk009349c8)) &&
            (g_unk00933c90 == -1 || object->b9db != g_unk00933c90) && (g_unk00933c94 == -1 || object->b9db != g_unk00933c94) &&
            (ZipUpLandCombatRollContext == -1 || object->b9db != ZipUpLandCombatRollContext ||
             ((object->p54->game_character->flagsf8 & 0x200000) != 0 && !(object->b9d9 == 1 && object->landing_followup == 0)))) {
            object->b9db = -1;
            return;
        }
        if (object->b9db == ZipUpLandCombatRollContext) {
            if (jump_pressed != 0) {
                object->landing_followup = 1;
            } else if (action_pressed != 0 && g_unk00934ac0 != -1 && object->p50->animations[g_unk00934ac0] != 0) {
                object->landing_followup = 2;
            }
        }
        object->f98c -= FRAMETIME;
        if (object->f98c <= 0.0f) {
            if (g_unk00ac14f4 != 0) {
                g_unk00ac14f4(object);
            }
            if (object->b9db == ZipUpLandCombatRollContext) {
                if (object->landing_followup == 2) {
                    object->action_suppressed = 0;
                    object->yaw58 = object->movement_facing_angle = object->u246 = GamePad_InputAngle(object, object->p1114);
                    StartQuickShoot((gameobject_s *)object, g_unk00934ac0);
                    object->quick_shoot_timer = 0.1f;
                    return;
                }
                if (object->landing_followup == 1 && object->ground_flags != 0) {
                    goto jump_takeoff;
                }
                object->b9db = -1;
                return;
            }
            if (g_unk00933c90 != -1 && object->b9db == g_unk00933c90 && (object->flags9e4 & 0x40) == 0 &&
                (object->p54->model_flags & 8) != 0) {
                FUN_005de430(object, 1);
            }
            if ((object->b9db == g_unk00933c90 || object->b9db == g_unk00933c94) && action_held != 0) {
                StartHold(object);
                return;
            }
            object->b9db = -1;
        } else if (object->b9db == g_unk00933c94) {
            i32 count = ParticlesPerSecond(25.0f, FRAMETIME);
            nuvec_s start;
            nuvec_s end;
            FindSlamOrigin((gameobject_s *)object, &start, &end);
            AddGameDebrisRot(world->debris_sys, hit_effect, &start, ParticlesPerSecond(20.0f, FRAMETIME), 0, 0);
            while (count > 0) {
                const f32 t = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f));
                nuvec_s position;
                position.x = (end.x - start.x) * t + start.x;
                position.y = (end.y - start.y) * t + start.y;
                position.z = (end.z - start.z) * t + start.z;
                AddGameDebrisRot(world->debris_sys, hit_effect, &position, 1, 0, 0);
                --count;
            }
        }
    } else if (LEGOCONTEXT_JUMP != -1 && object->b9db == LEGOCONTEXT_JUMP) {
        if ((object->flags9e4 & 0x2000) != 0) {
            object->flags128c |= 0x20000;
        }
        if (jump_pressed != 0) {
            object->jump_press_timer = 0.25f;
        } else if (object->jump_press_timer > 0.0f) {
            object->jump_press_timer -= FRAMETIME;
        }
        if ((object->flags1288 & 0x200000) != 0 && jump_held == 0) {
            object->flags1288 &= ~0x200000;
        }
        if (object->velocity.y < 0.0f) {
            object->airborne_collision_target = 0;
        }
        if (object->action_movement_state == 5 && object->jump_variant_state == 2 && object->jump_variant_timer > 0.0f) {
            object->jump_variant_timer -= FRAMETIME;
            if (object->jump_variant_timer <= 0.0f) {
                object->jump_variant_state = 3;
            }
        }
        object->f98c += FRAMETIME;
        if (object->action_movement_state == 8 && (object->flags9e4 & 0x10000) == 0 && object->p50->animations[object->s9d0] != 0 &&
            object->f98c >= object->f998 && g_unk00934ab8 != -1 && object->p50->animations[g_unk00934ab8] != 0) {
            object->flags9e4 |= 0x10000;
        }
        if ((object->action_movement_state == 8 || object->action_movement_state == 2 || object->action_movement_state == 0) &&
            object->f98c >= 2.0f && object->position.y >= object->start_position.y && object->ground_flags == 0) {
            object->b9db = -1;
            object->jump_reentry_timer = 0.0f;
            object->fall_animation_timer = 0.2f;
            return;
        }

        if ((object->action_movement_state == 5 &&
             ((object->ground_flags & 1) != 0 || (player_flag == 0 && object->contact_count != 0 && object->jump_variant_state == 3))) ||
            (object->action_movement_state != 5 && object->ground_flags != 0 && object->f98c >= (f64)0.1f) ||
            ((object->action_movement_state == 4 || object->action_movement_state == 3) && object->f98c >= 2.5f)) {
            i32 restart_jump = 0;
            i32 no_judder = 0;
            i32 land_sfx;
            if (player_flag != 0) {
                object->flags1370 |= 0x2000;
            }
            if (jump_held != 0 && (object->flags1288 & 0x200000) == 0 && object->action_movement_state != 3 &&
                object->action_movement_state != 4 && object->action_movement_state != 5 && object->action_movement_state != 8) {
                if ((object->action_movement_state == 1 && object->p1114->input_magnitude > 0.0f && (object->flags1288 & 0x400000) != 0 &&
                     abs(RotDiff(object->movement_facing_angle, object->current_input_angle)) > 0x6aaa) ||
                    (object->action_movement_state == 2 && object->p1114->input_magnitude > 0.0f && (object->flags1288 & 0x400000) != 0 &&
                     abs(RotDiff(object->movement_facing_angle, object->current_input_angle)) < 0x1555)) {
                    force_flip = 1;
                }
                restart_jump = 1;
            }
            land_sfx = 0;
            if (object->action_movement_state == 3) {
                if (g_unk00933c90 != -1 && g_unk00934aa8 != -1 && object->p50->animations[g_unk00934aa8] != 0) {
                    if ((object->p54->game_character->flagsf0 & 0x800000) != 0) {
                        GameCam_Judder(GameCam, 0.5f, 0, &object->collision_position);
                    }
                    NewRumble((nupad_s *)object->p1114->bound_pad, 0.3f, 0);
                    object->b9db = (i8)g_unk00933c90;
                    object->s9d0 = g_unk00934aa8;
                    object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                    object->flags9e4 &= ~0x40;
                    object->jump_reentry_timer = 0.0f;
                    if (!restart_jump) {
                        ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    }
                    if ((object->p54->game_character->flagsf8 & 0x80000000) != 0 && (object->flags137c & 0x100000) == 0) {
                        if (object->ground_flags != 0) {
                            PlayLandSfx((gameobject_s *)object, 0, 0);
                        }
                        land_sfx = -1;
                    } else {
                        land_sfx = 1;
                    }
                    if ((object->p54->model_flags & 8) == 0 && AnimListFrame(object->p50, object->s9d0, 0) == 0.0f) {
                        Unk005b5e70((char *)object);
                    }
                    no_judder = 1;
                } else {
                    if ((object->p54->model_flags & 8) == 0) {
                        FUN_005de5e0((struct Unk63a750Obj *)object, (struct Unk63a750Obj *)object->force_target, g_unk00935578,
                                     g_unk00935578);
                    }
                    object->b9db = -1;
                    object->jump_reentry_timer = 0.2f;
                    if (object->action_movement_state == 5) {
                        object->jump_chain_timer = g_unk00ac14e0;
                    }
                }
            } else if (object->action_movement_state == 4 && g_unk00933c94 != -1 && g_unk00934ab0 != -1 &&
                       object->p50->animations[g_unk00934ab0] != 0) {
                GameCam_Judder(GameCam, 0.5f, 0, &object->collision_position);
                NewRumble((nupad_s *)object->p1114->bound_pad, 0.75f, 0);
                object->slam_effect = (u8)hit_effect;
                if (g_unk00ac1500 != 0) {
                    object->slam_effect = (u8)g_unk00ac1500(object, hit_effect);
                }
                object->b9db = (i8)g_unk00933c94;
                object->s9d0 = g_unk00934ab0;
                object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                if (object->f98c <= 0.0f) {
                    object->f98c = 0.75f;
                }
                object->jump_reentry_timer = 0.0f;
                if (!restart_jump) {
                    ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    ResetMiniAnimPacket((minianimpacket_s *)object->mini_anim_packet, -1);
                }
                land_sfx = 2;
                no_judder = 1;
            } else if (object->action_movement_state == 2 && g_unk00933c8c != -1 && g_unk009349bc != -1 &&
                       object->p50->animations[g_unk009349bc] != 0) {
                if ((object->flags9e4 & 0x4000) == 0) {
                    object->u246 += 0x8000;
                    object->yaw58 += 0x8000;
                    object->movement_facing_angle += 0x8000;
                    if (!restart_jump) {
                        ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    }
                }
                object->jump_reentry_timer = 0.0f;
                if (object->p1114->input_magnitude == 0.0f) {
                    object->b9db = (i8)g_unk00933c8c;
                    if ((object->flags9e4 & 0x4000) != 0 && g_unk00934a40 != -1 && object->p50->animations[g_unk00934a40] != 0) {
                        object->s9d0 = g_unk00934a40;
                    } else {
                        object->s9d0 = g_unk009349bc;
                    }
                    object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                } else {
                    object->b9db = -1;
                }
            } else if (object->action_movement_state == 1 && g_unk00933c88 != -1 && g_unk00934a40 != -1 &&
                       object->p50->animations[g_unk00934a40] != 0) {
                object->jump_reentry_timer = 0.0f;
                if (object->p1114->input_magnitude == 0.0f) {
                    object->b9db = (i8)g_unk00933c88;
                    object->s9d0 = g_unk00934a40;
                    object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                    if (!restart_jump) {
                        ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    }
                } else {
                    object->b9db = -1;
                }
            } else if (object->action_movement_state == 8 && ZipUpLandCombatRollContext != -1 &&
                       object->p50->animations[g_unk00934abc] != 0) {
                NewRumble((nupad_s *)object->p1114->bound_pad, 0.4f, 0);
                object->b9db = (i8)ZipUpLandCombatRollContext;
                object->b9d9 = 0;
                object->s9d0 = g_unk00934abc;
                object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                object->flags9e4 &= ~0x40;
                object->jump_reentry_timer = 0.0f;
                if (!restart_jump) {
                    ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                }
                land_sfx = 4;
                object->landing_followup = 0;
                if (jump_held != 0 && (object->flags1288 & 0x200000) == 0) {
                    object->landing_followup = 1;
                } else if (action_held != 0 && g_unk00934ac0 != -1 && object->p50->animations[g_unk00934ac0] != 0) {
                    object->landing_followup = 2;
                }
            } else if (object->action_movement_state == 0 && object->jump_sequence > 1 && g_unk00933c84 != -1 &&
                       ((((object->flags9e4 >> 15) & 1) == 0 && g_unk009349b0 != -1 && object->p50->animations[g_unk009349b0] != 0) ||
                        (((object->flags9e4 >> 15) & 1) != 0 && ((g_unk009349b0 != -1 && object->p50->animations[g_unk009349b0] != 0) ||
                                                                 (g_unk009349b4 != -1 && object->p50->animations[g_unk009349b4] != 0))))) {
                object->jump_reentry_timer = 0.0f;
                if (object->p1114->input_magnitude == 0.0f) {
                    if (object->fall_animation_timer >= (f64)0.2f && (object->flags9e4 & 0x100000) == 0) {
                        FUN_005b6630((struct MoveObj *)object, -1);
                        no_judder = 1;
                    } else {
                        object->b9db = (i8)g_unk00933c84;
                        if (((object->flags9e4 >> 15) & 1) != 0 && g_unk009349b4 != -1 && object->p50->animations[g_unk009349b4] != 0) {
                            object->s9d0 = g_unk009349b4;
                        } else if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0) && g_unk00934ad0 != -1 &&
                                   object->p50->animations[g_unk00934ad0] != 0) {
                            object->s9d0 = g_unk00934ad0;
                        } else {
                            object->s9d0 = g_unk009349b0;
                        }
                        object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                        if (!restart_jump) {
                            ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                        }
                    }
                } else {
                    object->b9db = -1;
                }
            } else if ((object->action_movement_state == 0 || object->action_movement_state == 6 || object->action_movement_state == 7 ||
                        object->action_movement_state == 9) &&
                       g_unk00933c80 != -1 && object->land_animation != -1 && object->p50->animations[object->land_animation] != 0 &&
                       object->p1114->input_magnitude == 0.0f) {
                if (object->fall_animation_timer >= (f64)0.2f && (object->flags9e4 & 0x100000) == 0) {
                    FUN_005b6630((struct MoveObj *)object, -1);
                    no_judder = 1;
                } else {
                    object->b9db = (i8)g_unk00933c80;
                    if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0) && g_unk00934acc != -1 &&
                        object->p50->animations[g_unk00934acc] != 0) {
                        object->s9d0 = g_unk00934acc;
                    } else {
                        object->s9d0 = object->land_animation;
                    }
                    if (ClimbCheckFn != 0 && ClimbCheckFn(object) && g_unk00934a9c != -1 && object->p50->animations[g_unk00934a9c] != 0) {
                        object->s9d0 = g_unk00934a9c;
                    }
                    object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                    if (object->jump_sequence > 1) {
                        object->jump_reentry_timer = 0.0f;
                    } else {
                        object->jump_reentry_timer = 0.2f;
                    }
                    if (!restart_jump) {
                        ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    }
                }
            } else {
                object->b9db = -1;
                object->jump_reentry_timer = 0.2f;
                if (object->action_movement_state == 5) {
                    object->jump_chain_timer = g_unk00ac14e0;
                }
            }
            PlayLandSfx((gameobject_s *)object, land_sfx, 0);
            if (!no_judder && (object->p54->game_character->flagsf0 & 0x800000) != 0) {
                GameCam_Judder(0, 0.25f, 0, 0);
                NewRumble((nupad_s *)object->p1114->bound_pad, 0.3f, 0);
            }
            if (restart_jump) {
                UpdateLastSafePosition(object);
                goto jump_takeoff;
            }
            return;
        }
        if (((action_pressed != 0 && ((object->p54->game_character->flagsf8 >> 31) & 1) == 0) ||
             ((object->p1114->buttons_pressed & GAMEPAD_SPECIAL) != 0 && ((object->p54->game_character->flagsf8 >> 31) & 1) != 0 &&
              (object->flags137c & 0x100000) == 0)) &&
            object->velocity.y > -1.25f && (object->flags137c & 0x8000) == 0 && (object->flags9e4 & 0x80000) == 0 &&
            ((((object->p54->game_character->flagsf8 >> 31) & 1) != 0 && (object->flags137c & 0x100000) == 0) ||
             object->p54->game_character->hover_fall_mode != 0 || (object->p54->model_flags & 8) != 0) &&
            object->action_movement_state == 0 && (object->flags9e4 & 0x10000) == 0 && object->jump_sequence < 2 && g_unk00934aa4 != -1 &&
            object->p50->animations[g_unk00934aa4] != 0) {
            object->force_target = 0;
            object->blowup_target = 0;
            object->p99c = 0;
            if ((object->p54->model_flags & 8) != 0) {
                FUN_005b6ce0((char *)object, 0.0f, object->height);
            } else {
                FUN_005b6ce0((char *)object, 0.0f, object->velocity.y > 0.0f ? object->p54->game_character->jump_2_height : 0.0f);
            }
            return;
        }
        if (g_unk00ac14ec != 0 && (animation_set & 0x10) != 0 && action_pressed != 0 && object->velocity.y > -1.25f &&
            (object->flags9e4 & 0x90000) == 0 && (object->flags137c & 0x8000) == 0 &&
            ((object->action_movement_state == 0 && (object->jump_sequence == 2 || (object->p54->game_character->flagsfc & 0x100) != 0)) ||
             object->action_movement_state == 1 || object->action_movement_state == 2) &&
            g_unk00934aac != -1 && object->p50->animations[g_unk00934aac] != 0) {
            if (FUN_005b6a20((char *)object, g_unk0093408c) != 0) {
                PlaySabreSfx((char *)0, (gameobject_s *)object, 0, 0);
                if (object->action_movement_state == 1 || object->action_movement_state == 2) {
                    ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    if (object->action_movement_state == 2 && (object->flags9e4 & 0x4000) == 0) {
                        object->u246 += 0x8000;
                        object->yaw58 += 0x8000;
                        object->movement_facing_angle += 0x8000;
                    }
                }
                return;
            }
        }
        if (jump_pressed != 0 && (animation_set & 8) != 0 && (object->flags9e4 & 0x80000) == 0 && (object->flags137c & 0x8000) == 0 &&
            object->action_movement_state == 0 && object->jump_sequence < 2 && object->velocity.y > -1.25f) {
            if (g_unk00933c08 != -1 && object->b9db == g_unk00933c08) {
                return;
            }
            if ((object->p54->game_character->flagsf8 & 0x8000) != 0) {
                object->jump_variant_timer = 0.0f;
                object->b9db = -1;
                object->jump_variant_state = 1;
                FastWeaponOut(object, 1);
                return;
            }
            if ((animation_set & 0x110) == 0 && (object->p54->game_character->flagsf0 & 0x40400000) == 0) {
                return;
            }
            if ((animation_set & 0x100) != 0) {
                MakeJumpReachHeight((gameobject_s *)object, g_unk00934074, 1);
                if ((object->flags1fc & 0x80) != 0) {
                    Hint_SetComplete(g_unk009369b8);
                }
            } else if ((animation_set & 0x200) != 0) {
                MakeJumpReachHeight((gameobject_s *)object, object->p54->game_character->jump_height, 0);
            } else if ((g_unk00ac14e8 != 0 || object->velocity.y > 0.0f) != 0) {
                MakeJumpReachHeight((gameobject_s *)object, object->p54->game_character->jump_2_height, 0);
            } else {
                object->velocity.y = 0.0f;
            }
            if (g_unk00ac1504 != 0 && g_unk00ac1504(object) && Glide_Start((gameobject_s *)object)) {
                return;
            }
            object->flags9e4 |= 0x8000;
            object->jump_sequence++;
            if ((animation_set & 0x110) != 0 || (object->p54->game_character->flagsf0 & 0x400000) != 0) {
                object->action_movement_state = 0;
                if (g_unk009349ac != -1 && object->p50->animations[g_unk009349ac] != 0) {
                    object->s9d0 = g_unk009349ac;
                } else if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0) && g_unk00934ac8 != -1 &&
                           object->p50->animations[g_unk00934ac8] != 0) {
                    object->s9d0 = g_unk00934ac8;
                } else if (g_unk009349a8 != -1 && object->p50->animations[g_unk009349a8] != 0) {
                    object->s9d0 = g_unk009349a8;
                } else {
                    object->s9d0 = object->jump_animation;
                }
            } else if ((object->p54->game_character->flagsf0 & 0x40000000) != 0 && (object->flags137c & 0x8000) == 0) {
                object->action_movement_state = 8;
                object->s9d0 = g_unk00934ab4;
                object->flags9e4 &= ~0x10000;
                object->f998 = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
            }
            object->f98c = 0.0f;
            object->flags1288 |= 0x200000;
            PlayJumpSfx((gameobject_s *)object, 1);
            if ((animation_set & 0x10) == 0) {
                object->flags9e4 |= 0x2000;
            }
        }
    } else if ((animation_set & 0x80) == 0 && LEGOCONTEXT_JUMP != -1 && object->f1240 == 0.0f && object->fall_acceleration_timer <= 0.0f &&
               (jump_pressed != 0 || ((object->flags1370 & 0x400) != 0 && flip_kind != 0)) &&
               (object->ground_flags != 0 || object->ground_contact_grace_timer > 0.0f) &&
               ((((CHARCONTEXTINFO_s *)CInfo)[object->b9db].flags & 0x1000) != 0 ||
                (LEGOCONTEXT_TECHNO != -1 && object->b9db == LEGOCONTEXT_TECHNO && Technos_CheckConfigFlags(8)) ||
                (((object->flags1fc >> 7) & 1) != 0 && g_unk00933c2c != -1 && object->b9db == g_unk00933c2c &&
                 object->special_move == -1) ||
                (((object->flags1fc >> 7) & 1) != 0 && g_unk00933cb0 != -1 && object->b9db == g_unk00933cb0 && FUN_005e68c0(object)) ||
                ((object->flags1fc & 0x80) != 0 && LEGOCONTEXT_COMBO != -1 && object->b9db == LEGOCONTEXT_COMBO &&
                 (g_unk009349b8 == -1 || object->p50->animations[g_unk009349b8] == 0))) &&
               ((animation_set & 4) == 0 ||
                (!(object->jump_chain_timer > 0.0f) && (object->is_underwater == 0 || object->communicate_blend == 0.0f)))) {
    jump_takeoff:
        if (g_unk00ac14f0 != 0 && g_unk00ac14f0(object)) {
            return;
        }
        if (LEGOCONTEXT_TECHNO != -1 && object->b9db == LEGOCONTEXT_TECHNO) {
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
            if (object->techno != 0) {
                FUN_00599240((char *)object->techno, 0);
            }
        }
        FUN_0062dfd0(object);
        if ((object->surface == 5 || object->surface == 4) && object->p112c != 0 && (object->p112c->flags14 & 0x40) != 0 &&
            object->b9db == g_unk00933c18) {
            return;
        }
        if (g_unk00ac14e4 != 0 && (object->flags1fc & 0x80) != 0) {
            Hint_SetComplete(g_unk009369b8);
        }
        if (LEGOCONTEXT_WEAPONOUT != -1 && object->b9db == LEGOCONTEXT_WEAPONOUT) {
            FastWeaponOut(object, 0);
        } else if (LEGOCONTEXT_WEAPONIN != -1 && object->b9db == LEGOCONTEXT_WEAPONIN) {
            FastWeaponIn(object, 0);
        }
        if (object->ground_flags != 0) {
            object->flags1378 |= 0x20000000;
        }
        if (object->jump_reentry_timer <= 0.0f) {
            object->jump_sequence = 0;
        }
        if (flip_kind == 0 || (!(object->delayed_turn_timer > 0.0f) && force_flip != 1 && (object->flags1370 & 0x400) == 0)) {
            if ((animation_set & 4) != 0) {
                object->action_movement_state = 5;
            } else {
                object->action_movement_state = 0;
            }
            if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0) && g_unk00934ac4 != -1 &&
                object->p50->animations[g_unk00934ac4] != 0) {
                object->s9d0 = g_unk00934ac4;
            } else {
                object->s9d0 = object->jump_animation;
            }
            if (ClimbCheckFn != 0 && ClimbCheckFn(object) && g_unk00934a9c != -1 && object->p50->animations[g_unk00934a9c] != 0) {
                object->s9d0 = g_unk00934a9c;
            }
            object->jump_start_height = object->collision_min.y;
            if ((animation_set & 1) == 0) {
                object->jump_sequence = 0;
            }
            object->jump_sequence++;
            if (object->jump_sequence > 1) {
                if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0) && g_unk00934ac8 != -1 &&
                    object->p50->animations[g_unk00934ac8] != 0) {
                    object->s9d0 = g_unk00934ac8;
                } else if (g_unk009349a8 != -1 && object->p50->animations[g_unk009349a8] != 0) {
                    object->s9d0 = g_unk009349a8;
                } else {
                    object->s9d0 = object->jump_animation;
                }
                object->velocity.y = object->p54->game_character->jump_2_speed;
                ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, object->s9d0);
                object->flags9e4 &= ~0x8000;
                if ((animation_set & 0x100) != 0) {
                    MakeJumpReachHeight((gameobject_s *)object, g_unk00934074, 1);
                    if ((object->flags1fc & 0x80) != 0) {
                        Hint_SetComplete(g_unk009369b8);
                    }
                }
            } else {
                if ((animation_set & 0x40) != 0 && (object->s9d0 == -1 || object->p50->animations[object->s9d0] == 0)) {
                    object->s9d0 = LEGOACT_FALL;
                }
                if (object->action_movement_state != 5) {
                    ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, object->s9d0);
                }
                if ((object->flags137c & 0x8000) != 0) {
                    object->velocity.y = 0.85f;
                } else {
                    object->velocity.y = object->p54->game_character->jump_speed;
                    if ((animation_set & 0x101) == 0x100) {
                        MakeJumpReachHeight((gameobject_s *)object, g_unk00934074, 1);
                        if ((object->flags1fc & 0x80) != 0) {
                            Hint_SetComplete(g_unk009369b8);
                        }
                    }
                }
            }
        } else {
            if (flip_kind == 1 && FUN_005b6800((char *)object)) {
                return;
            }
            object->action_movement_state = 1;
            object->s9d0 = g_unk00934a3c;
            ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, object->s9d0);
            object->velocity.y = object->p54->game_character->jump_2_speed;
        }
        object->b9db = (i8)LEGOCONTEXT_JUMP;
        object->f98c = 0.0f;
        object->flags9e4 &= ~0x22000;
        if (object->action_movement_state == 1 && g_unk00934a3c != -1 && object->p50->animations[g_unk00934a3c] != 0) {
            object->s9d0 = g_unk00934a3c;
        }
        object->flags1288 |= 0x200000;
        object->ground_flags = 0;
        object->terrain_contact_mask = 0;
        object->delayed_turn_timer = 0.0f;
        object->flags9e4 &= ~0x180000;
        if ((animation_set & 4) != 0) {
            object->jump_variant_timer = object->p54->game_character->hover_time;
            if ((object->flags1fc & 0x80) == 0) {
                object->jump_variant_timer = object->jump_variant_timer * 1.5f;
            }
            object->jump_variant_state = 1;
        }
        object->airborne_input_timer = 0.0f;
        object->airborne_collision_target = 0;
        object->flags9e4 &= ~0x10000;
        PlayJumpSfx((gameobject_s *)object, object->jump_sequence > 1);
        object->jump_press_timer = 0.0f;
        object->flags128c &= ~0x400000;
        if (object->ground_layer == 1 && object->collision_min.y < object->water_height && object->intersects_water != 0) {
            FUN_004350d0((Object_004350d0 *)object, &object->collision_position);
        }
    }
}

extern i32 g_unk00933c20;

struct V3_5d0400 {
    f32 x;
    f32 y;
    f32 z;
};

extern void *g_unk00abe2e0;
extern i16 g_unk009349c0;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern i16 g_unk009618c8;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unk0081dfe4;
void Unk005cf920(char *obj);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
void FUN_005cfc30(GameObject_s *obj, nuvec_s *start, nuvec_s *end);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);
struct AISYS_s;

struct AIPACKET_s {
    u8 pad0[0x200 - 0x0];
};

f32 NuSinApprox(i32 angle);

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b8cf0(char *obj) {
    WORLDINFO_s *world;
    f32 fraction;
    f32 height;
    f32 origin[3];
    if (g_unk00933c20 == -1 || *(i8 *)(obj + 0x9c5) != g_unk00933c20) {
        return;
    }
    if (*(V3_5d0400 **)(obj + 0x9a8) != 0) {
        char *height;
        *(V3_5d0400 *)(obj + 0x958) = **(V3_5d0400 **)(obj + 0x9a8);
        height = obj + 0x95c;
        *(f32 *)height = *(f32 *)(obj + 0x95c) - *(f32 *)(obj + 0x1488) * *(f32 *)(obj + 0xa8);
    }
    *(f32 *)(obj + 0x1d8) = 0.0f;
    if (*(u8 *)(obj + 0x9c4) != 0 && *(u8 *)(obj + 0x151c) != 0) {
        *(i8 *)(obj + 0x9c5) = -1;
        return;
    }
    if (*(u8 *)(obj + 0x9c3) == 2) {
        *(f32 *)(obj + 0x980) += FRAMETIME;
        if (*(f32 *)(obj + 0x980) >= *(f32 *)(obj + 0x988)) {
            *(i8 *)(obj + 0x9c5) = -1;
            if ((*(void (*(*))(char *)) & g_unk00abe2e0) != 0) {
                (*(void (*(*))(char *)) & g_unk00abe2e0)(obj);
            }
        }
    } else if (*(u8 *)(obj + 0x9c3) == 1) {
        *(f32 *)(obj + 0x980) += FRAMETIME;
        if (*(f32 *)(obj + 0x980) >= *(f32 *)(obj + 0x988)) {
            if (g_unk009349c0 != -1 && *(i16 *)(obj + 0x9ba) == g_unk009349c0) {
                *(i8 *)(obj + 0x9c5) = -1;
            } else {
                world = WorldInfo_CurrentlyActive();
                if (g_unk009618c8 != -1 && *(i16 *)(obj + 0x9ba) == g_unk009618c8) {
                    *(u16 *)(obj + 0x58) += 0x8000;
                    *(u16 *)(obj + 0x5a) += 0x8000;
                    *(u16 *)(obj + 0x246) += 0x8000;
                    ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
                }
                if ((*(u32 *)(obj + 0x9cc) & 0x200) && *(u8 *)(obj + 0x24d) == 0) {
                    height = GameShadow(0, (nuvec_s *)(obj + 0x958), g_unk0081dfe4, -1);
                    if (height != 2000000.0f && *(f32 *)(obj + 0x95c) - height >= 0.1f) {
                        Unk005cf920(obj);
                        return;
                    }
                }
                ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
                *(u8 *)(obj + 0x9c3) = 2;
                *(i16 *)(obj + 0x9ba) = g_unk00960bd8(obj);
                *(f32 *)(obj + 0x988) = AnimDuration(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x9ba), 0.0f, 0.0f, 1);
                if (*(f32 *)(obj + 0x988) == 0.0f) {
                    *(f32 *)(obj + 0x988) = 1.0f;
                }
                *(f32 *)(obj + 0x980) = 0.0f;
                if ((*(u32 *)(obj + 0x1370) & 0x20000000) || (*(u32 *)(obj + 0x1374) & 0x8000)) {
                    GameCam_Judder(GameCam, -0.3f, 0, (nuvec_s *)(obj + 0x80));
                    PlayLandSfx((gameobject_s *)obj, 3, 0);
                    NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
                } else if (*(u8 *)(obj + 0x1fc) & 0x80) {
                    GameCam_Judder(GameCam, -0.2f, 0, (nuvec_s *)(obj + 0x80));
                    PlayLandSfx((gameobject_s *)obj, 3, 0);
                } else {
                    PlayLandSfx((gameobject_s *)obj, 0, 0);
                }
                *(V3_5d0400 *)(obj + 0x94c) = *(V3_5d0400 *)(obj + 0x5c);
                *(f32 *)(obj + 0x68) = *(f32 *)(obj + 0x6c) = *(f32 *)(obj + 0x70) = 0.0f;
                if (*(u32 *)(obj + 0x1374) & 0x8000) {
                    FUN_005cfc30((GameObject_s *)obj, (nuvec_s *)origin, 0);
                    AddExplosion((nuvec_s *)origin, 2.0f, 0.4f, (GameObject_s *)obj, *(i8 *)(obj + 0x12a6), 0x19);
                }
                AISysGetCharacterPathPos((AISYS *)*(AISYS_s **)((char *)world + 0x2bc4), (APIOBJECT *)obj, (AIPACKET *)(obj + 0x290), 0xff,
                                         1);
            }
        } else {
            fraction = *(f32 *)(obj + 0x980) / *(f32 *)(obj + 0x988);
            *(f32 *)(obj + 0x5c) = *(f32 *)(obj + 0x94c) + (*(f32 *)(obj + 0x958) - *(f32 *)(obj + 0x94c)) * fraction;
            height = *(f32 *)(obj + 0x950) + (*(f32 *)(obj + 0x95c) - *(f32 *)(obj + 0x950)) * fraction;
            *(f32 *)(obj + 0x60) = height;
            *(f32 *)(obj + 0x64) = *(f32 *)(obj + 0x954) + (*(f32 *)(obj + 0x960) - *(f32 *)(obj + 0x954)) * fraction;
            *(f32 *)(obj + 0x60) = height + NuSinApprox((i32)(fraction * 32768.0)) *
                                                *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x7c) * 2.0f * *(f32 *)(obj + 0x1398);
            NuVecSub((nuvec_s *)(obj + 0x68), (nuvec_s *)(obj + 0x5c), (nuvec_s *)(obj + 0x8c));
            NuVecScale((nuvec_s *)(obj + 0x68), (nuvec_s *)(obj + 0x68), 1.0f / FRAMETIME);
        }
    }
    if (*(i8 *)(obj + 0x9c5) != -1) {
        *(u32 *)(obj + 0x480) |= 0x2000000;
    }
}
