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

    u8 pad1374[0x13a4 - 0x1374];
    nuvec_s target_velocity;
    u8 pad13b0[0x1498 - 0x13b0];
    f32 f1498;
    u8 pad149c[0x150c - 0x149c];
    i16 type15b0;
    u8 gap150e[0x1598 - 0x150e];
    i16 s162c;
    u8 pad159a[0x15b0 - 0x159a];
};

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

extern i32 g_unk00935184;
extern "C" void FastWeaponOut(GameObject_s *object, i32 force_sound);

struct CHARACTERMODEL_s {
    u8 pad0[0x2 - 0x0];
    u8 flags; // 0x2
    u8 pad3[0x8 - 0x3];
    struct CHARACTERANIM_s **animation_configs;
    u8 padc[0x6c - 0xc];
};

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
