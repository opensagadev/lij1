// legogame/torpedo.cpp: ported from saga-pc.
#include <new>
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/gizmos/traps/gizturrets.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/fx.h"
#include "legogame/batman_gameai.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "legoapi/misc/utilities.h"
#include "nu2api/numath/nuang.h"
#include "legoapi/characters/motion.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/world/level.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/lib/hub.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 TorpedoFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" f32 TorpedoRatio(f32 numerator, f32 denominator) {
    if (numerator != 0.0f && denominator != 0.0f) {
        return numerator / denominator;
    }
    return 0.0f;
}

/* NuASin polynomial; this unit carries its own instance. */
extern "C" i16 TorpedoArcSine(f32 sin) {
    f32 abs;
    f32 sqrt;
    f32 reduced;
    f32 upper_sign;
    f32 sign;
    f32 base;

    abs = TorpedoFabs(sin);
    sqrt = NuFsqrt(1.0f - sin * sin);

    reduced = MIN(sqrt, abs);

    upper_sign = MAX(MIN((abs - 0.70710677f) * 3.40282e+38f, 1.0f), -1.0f);

    sign = MIN(sin * 3.40282e+38f, 1.0f);
    sign = MAX(sign, -1.0f);

    base = upper_sign * sign + sign;

    return (NEG_3_OVER_40 * POW2(upper_sign * sign * reduced) * POW3(upper_sign * sign * reduced) +
            (base * 0.785398f + (-1.0f * (upper_sign * sign * reduced)) +
             NEG_1_OVER_6 * (upper_sign * sign * reduced) * POW2(upper_sign * sign * reduced)) +
            NEG_5_OVER_112 * POW3(upper_sign * sign * reduced) * POW4(upper_sign * sign * reduced) +
            NEG_35_OVER_1152 * POW4(upper_sign * sign * reduced) * POW5(upper_sign * sign * reduced)) *
           10430.4f;
}

static NUVEC *GetTorpTargetPositionAndRadius(void *target, u8 target_type, f32 *radius) {
    if (target != NULL) {
        switch (target_type) {
            case TORPEDO_TARGET_BLOWUP:
                if (radius != NULL) {
                    *radius = ((GIZMOBLOWUP *)target)->target_scale;
                }
                return &((GIZMOBLOWUP *)target)->mid_position;
            case TORPEDO_TARGET_TURRET:
                if (radius != NULL) {
                    *radius = NuSpecialGetOriginRadius(&((GIZTURRET_s *)target)->primary_anim_obj->special);
                }
                return NuSpecialGetDrawPos(&((GIZTURRET_s *)target)->primary_anim_obj->special);
            case TORPEDO_TARGET_OBSTACLE:
                if (radius != NULL) {
                    *radius = ((GIZOBSTACLE *)target)->evaluated_radius;
                }
                return &((GIZOBSTACLE *)target)->evaluated_position;
        }
    }
    return NULL;
}

static i16 TorpedoACos(f32 cos) {
    return 0x4000 - TorpedoArcSine(cos);
}

static void TorpedoHitDispatch(void *target, NUVEC *position, i32 player, u8 target_type) {
    if (target == NULL) {
        return;
    }
    switch (target_type) {
        case TORPEDO_TARGET_BLOWUP:
            GizmoBlowupBlowup((GIZMOBLOWUP *)target, 1, BLOWUP_HIT_TORPEDO, 1, NULL, 1);
            break;
        case TORPEDO_TARGET_TURRET:
            GizTurrets_Hit(WORLD, (GIZTURRET_s *)target, position, player, -1);
            break;
        case TORPEDO_TARGET_OBSTACLE:
            GizObstacles_Hit(WORLD, (GIZOBSTACLE *)target, position, player, -1);
            break;
    }
}

extern f32 TorpedoStealDistance;
extern f32 TorpedoStealTime;
extern "C" GAMEOBJECT *Player[8];
void GetRotationAngles(nuvec_s *direction, u16 *z, u16 *y);

// from lb1 batman/unk_004fbc90.cpp
void Torpedo_UpdatePickups(GAMEOBJECT *object) {
    GAMEOBJECT *player;
    NUVEC position;
    NUVEC direction;
    f32 distance;
    f32 distance_squared;
    f32 scale;
    f32 cos_y;
    u16 target_z;
    u16 target_y;
    i32 index;
    i32 phase;

    if (object->player.torpedo->steal_timer > 0.0f) {
        object->player.torpedo->steal_timer -= FRAMETIME;
        if (object->player.torpedo->steal_timer < 0.0f) {
            object->player.torpedo->steal_timer = 0.0f;
        }
    }

    for (index = 0; index < object->player.torpedo->count; ++index) {
        cos_y = NuCosApprox(object->player.torpedo->pickup_flags[index]);
        distance = (f32)(index * object->bounds_radius * 1.25 + object->bounds_radius * 1.5);
        position.x = NuSinApprox(object->player.torpedo->pickup_data[index]) * cos_y * distance + object->collision_position.x;
        position.y = NuSinApprox(object->player.torpedo->pickup_flags[index]) * distance + object->collision_position.y;
        position.z = NuCosApprox(object->player.torpedo->pickup_data[index]) * cos_y * distance + object->collision_position.z;

        if (object->player.torpedo->pickup_timer < (f64)0.8f && index + 1 == object->player.torpedo->count) {
            NuVecSub(&direction, &position, &object->player.torpedo->pickup_positions[index]);
            phase = (i32)(-32768.0 * (object->player.torpedo->pickup_timer / (f64)0.8f));
            scale = (f32)(1.0 - (NuSinApprox(0x4000 - phase) + 1.0) * 0.5);
            NuVecScale(&direction, &direction, scale);
            NuVecAdd(&object->player.torpedo->pickup_positions[index], &object->player.torpedo->pickup_positions[index], &direction);
        } else {
            object->player.torpedo->pickup_positions[index] = position;
        }

        if (index != 0) {
            target_z = (u16)object->player.torpedo->pickup_data[index - 1];
            target_y = (u16)object->player.torpedo->pickup_flags[index - 1];
        } else {
            target_z = NuAngAdd(object->movement_angle, 0x8000);
            target_y = (u16) - *(i16 *)((u8 *)object + 0x1282);
        }
        object->player.torpedo->pickup_data[index] = SeekRot((u16)object->player.torpedo->pickup_data[index], target_z, 5.0f);
        object->player.torpedo->pickup_flags[index] = SeekRot((u16)object->player.torpedo->pickup_flags[index], target_y, 5.0f);

        if (index != 0) {
            NuVecSub(&direction, &object->player.torpedo->pickup_positions[index], &object->player.torpedo->pickup_positions[index - 1]);
            GetRotationAngles(&direction, &target_y, &target_z);
            AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[132].effect,
                                              &object->player.torpedo->pickup_positions[index - 1], 90, FRAMETIME, target_y, target_z,
                                              NULL);
        } else {
            AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[132].effect, &object->position, 90, FRAMETIME,
                                              (u16)(object->player.torpedo->pickup_flags[0] - 0x4000),
                                              (u16)(object->player.torpedo->pickup_data[0] - 0x4000), NULL);
        }
    }

    if ((object->player.torpedo->flags & 0x20) == 0 || object->player.torpedo->count == 0 || object->player_index != -1) {
        return;
    }

    for (index = 0; index < 2; ++index) {
        player = Player[index];
        if (player == NULL || (player->flags_1fc_word & 0x1000) == 0 || player->dead != 0 || (player->flags_1fc_word & 0x80) == 0 ||
            (*((u8 *)player + 0x1288) & 0x20) != 0) {
            continue;
        }
        if (player->player.torpedo->count >= 5 || player->player.torpedo->steal_timer != 0.0f) {
            continue;
        }
        distance_squared = NuVecXZDistSqr(&object->player.torpedo->pickup_positions[object->player.torpedo->count - 1],
                                          &player->collision_position, &direction);
        if (distance_squared < TorpedoStealDistance * TorpedoStealDistance) {
            Player[index]->player.torpedo->pickup_positions[Player[index]->player.torpedo->count] =
                object->player.torpedo->pickup_positions[object->player.torpedo->count - 1];
            Player[index]->player.torpedo->pickup_data[Player[index]->player.torpedo->count] =
                object->player.torpedo->pickup_data[object->player.torpedo->count - 1];
            Player[index]->player.torpedo->pickup_flags[Player[index]->player.torpedo->count] =
                object->player.torpedo->pickup_flags[object->player.torpedo->count - 1];
            ++Player[index]->player.torpedo->count;
            Player[index]->player.torpedo->pickup_timer = 0.0f;
            Player[index]->player.torpedo->pickup_state = 1;
            --object->player.torpedo->count;
            Player[index]->player.torpedo->steal_timer = TorpedoStealTime;
            return;
        }
    }
}

struct TORPEDOPACKET_s {
    u8 count;
    u8 flags;
    u8 ricochet_count;
    u8 pickup_state;
    u8 target_type;
    u8 pad5[0x8 - 0x5];
    f32 pickup_timer;
    f32 ricochet_time;
    f32 steal_timer;
    u32 pickup_data[5];
    u8 pad28[0x58 - 0x28];
    u32 pickup_flags[5];
    nuvec_s pickup_positions[5];
    nuvec_s ricochet_position;

    union {
        void *target;
        struct GIZMOBLOWUP *target_blowup;
        struct GIZTURRET_s *target_turret;
        struct gizobstacle_s *target_obstacle;
    };
};

struct TorpBoltOwner {
    u8 gap0[0x80 - 0x0];
    NUVEC position;
    u8 gap8c[0x1dc - 0x8c];
    f32 bounds_radius;
    u8 gap1e0[0x24c - 0x1e0];
    i8 player_index;
    u8 gap24d[0x964 - 0x24d];
    f32 f964;
    u8 gap968[0x1134 - 0x968];
    TORPEDOPACKET_s *packet;
};

struct TorpBolt {
    u8 gap0[0x4 - 0x0];
    TorpBoltOwner *owner;
    f32 orientation[16];
    u8 gap48[0x88 - 0x48];
    NUVEC position;
    u8 gap94[0xa0 - 0x94];
    NUVEC velocity;
    NUVEC direction;
    u8 gapb8[0xc8 - 0xb8];
    f32 time;
    f32 speed;
    f32 lifetime;
    u8 gapd4[0xd8 - 0xd4];
    f32 collision_radius;
    u8 gapdc[0xf0 - 0xdc];
    i32 target_arg;
    u32 target_mask;
    u8 gapf8[0x118 - 0xf8];
    NUVEC bounds_min;
    NUVEC bounds_max;
};

struct TorpBoltType {
    char pad0[0x14];
    f32 lifetime; // 0x14
};

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    u8 pad28[0x58 - 0x28];
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad60[0x62 - 0x60];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad6e[0x70 - 0x6e];
    i32 rand_angle;
    void (*fn[5])(struct bolt_s *);
    u8 pad88[0x90 - 0x88];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};
struct BTWorld_s;
struct BoltTypeKw_s *BoltType_FindByName(char *name, struct BTWorld_s *world);

// 0x13c-byte entries of the list at world+0x47cc
struct Unk004fcca0Anim {
    char pad0[0x1c];
    char *f1c; // 0x1c, special at +4
    char pad20[0x108 - 0x20];
    u32 f108; // 0x108
    char pad10c[0x13a - 0x10c];
    u16 f13a; // 0x13a
};

struct Unk004fcca0AnimList {
    Unk004fcca0Anim *items; // 0x00
    char pad4[4];
    u16 count; // 0x08
};

struct Unk004fcca0Ent {
    u8 pad0[0x58 - 0x0];
    f32 pos[3];
    u8 pad64[0xa0 - 0x64];
    u32 fa0;
    u32 fa4;
    u8 pada8[0x126 - 0xa8];
    u16 f126;
    u8 pad128[0x12c - 0x128];
};

struct Unk004fcca0World {
    u8 gap0[0x12c - 0x0];
    u32 f12c;
    u8 gap130[0x47cc - 0x130];
    Unk004fcca0AnimList *anims;
    u8 gap47d0[0x51b8 - 0x47d0];
    i32 count;
    u8 pad51bc[0x51c0 - 0x51bc];
    Unk004fcca0Ent *list;
};

void *Unk_004fcca0(Unk004fcca0World *world, nuvec_s *pos, f32 radius, u8 *out_type, u64 mask, GameObject_s *self);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);
void FUN_006921e0(numtx_s *m, i32 *a);
float SeekLinearF(float current, float target, float step);
extern f32 g_unk009450dc;

void HomeNearestTorpTarget(TorpBolt *bolt, TORPEDOPACKET_s *packet);

void HomeNearestTorpTarget(BOLT *bolt, TORPEDOPACKET *packet);

void Torpedo_InitRicochet(BOLT *bolt, NUVEC *position) {
    if (bolt != NULL && bolt->owner != NULL && bolt->owner->player.torpedo != NULL) {
        TORPEDOPACKET *packet = bolt->owner->player.torpedo;
        if (packet->target != NULL) {
            if (packet->ricochet_count > 4) {
                packet->flags |= 0x10;
            } else {
                packet->flags |= 8;
                packet->ricochet_position = *position;
                packet->ricochet_time = 0.0f;
                ++packet->ricochet_count;
            }
        }
    }
}

void Torpedo_Ricochet(BOLT *bolt, TORPEDOPACKET *packet) {
    NUVEC axis;
    NUMTX matrix;
    f32 lengths;
    f32 dot;
    f32 ratio;
    f64 velocity_length;
    i32 angle;
    u8 flags;
    if (bolt == NULL || packet == NULL) {
        return;
    }
    flags = packet->flags;
    if ((flags & 8) != 0 && packet->ricochet_time == 0.0f) {
        NuVecCross(&axis, &packet->ricochet_position, &bolt->velocity);
        NuVecNorm(&axis, &axis);
        NuMtxSetIdentity(&matrix);
        velocity_length = NuVecMag(&bolt->velocity);
        lengths = (f32)(NuVecMag(&packet->ricochet_position) * velocity_length);
        dot = NuVecDot(&packet->ricochet_position, &bolt->velocity);
        ratio = TorpedoRatio(dot, lengths);
        angle = TorpedoACos(ratio);
        NuMtxSetRotationAxis(&matrix, 2 * (0x4000 - angle), &axis);
        NuVecMtxRotate(&bolt->velocity, &bolt->velocity, &matrix);
        NuVecScale(&bolt->velocity, &bolt->velocity, 0.8f);
        bolt->speed = (f32)(bolt->speed * (f64)0.8f);
        AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[71].effect, &bolt->position, 60, FRAMETIME, 0, 0, NULL);
        packet->ricochet_time += FRAMETIME;
        packet->flags |= 0x10;
    } else if ((flags & 8) != 0 && packet->ricochet_time < (f64)0.2f) {
        packet->ricochet_time += FRAMETIME;
    } else if ((flags & 8) != 0) {
        packet->flags = flags & ~0x18;
        packet->ricochet_position = v000;
    }
    bolt->lifetime = (f32)(bolt->time + (f64)0.0001f);
}

void TorpedoHitTarget(BOLT *bolt) {
    TORPEDOPACKET *packet;
    NUVEC *target_position;
    NUVEC delta;
    f32 radius;
    i32 player;
    if (bolt == NULL || bolt->owner == NULL) {
        return;
    }
    if (bolt->owner->player.torpedo == NULL) {
        return;
    }
    packet = bolt->owner->player.torpedo;
    if (bolt->owner->player.torpedo->target != NULL) {
        target_position =
            GetTorpTargetPositionAndRadius(bolt->owner->player.torpedo->target, bolt->owner->player.torpedo->target_type, &radius);
        if (target_position != NULL) {
            NuVecSub(&delta, target_position, &bolt->position);
            if (NuVecMagSqr(&delta) < radius * radius) {
                player = bolt->owner != NULL ? bolt->owner->player_index : -1;
                TorpedoHitDispatch(bolt->owner->player.torpedo->target, &bolt->position, player, bolt->owner->player.torpedo->target_type);
            }
        }
    }
    packet->flags = 1;
}

struct GAMEMESSAGE_s;

struct TorpedoMessage {
    u8 pad0[0xf4];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha; // 0xf7
};

extern char *g_unk00909960_s;
extern char *g_unk0090995c;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// from lb1 gameapi/gamemessages_unk.cpp
void TorpTarget_Draw(TorpedoMessage *v, NUVEC *pos, f32 scale) {
    i32 alpha = (i32)((NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.25f) * 4.0 * 65536.0)) * (f64)0.2f + (f64)0.8f) *
                      v->alpha);
    f64 rise = scale * (f64)0.3f;
    f64 width;
    Text3DEx(g_unk00909960_s, pos->x, pos->y + rise, pos->z, scale, scale, scale, 0, v->red, v->green, v->blue, alpha);
    Text3DEx(g_unk0090995c, pos->x, pos->y - rise, pos->z, scale, scale, scale, 0, v->red, v->green, v->blue, alpha);
    width = scale * 0.25;
    Text3DEx(">", pos->x - width, pos->y, pos->z, scale, scale, scale, 0, v->red, v->green, v->blue, alpha);
    Text3DEx("<", pos->x + width, pos->y, pos->z, scale, scale, scale, 0, v->red, v->green, v->blue, alpha);
}

struct FancyView_005d4480 {
    char pad0[0xf4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    char pad1[0x100 - 0xf8];
    u8 f100;
};

struct Unk00502240Opts {
    char pad0[0xc];
    u8 fc;
};
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern char *g_unk00a95800;
extern char *g_unk00a957fc;

extern "C" void fun_004d3450(void) {
}

void Torpedo_InitBolt(BOLT *bolt) {
    if (bolt->owner != NULL && bolt->owner->player.torpedo != NULL) {
        HomeNearestTorpTarget(bolt, bolt->owner->player.torpedo);
        bolt->flags &= ~4ull;
    }
}

void Torpedo_UpdateBolt(BOLT *bolt) {
    if (bolt->owner == NULL || bolt->owner->player.torpedo == NULL) {
        return;
    }
    HomeNearestTorpTarget(bolt, bolt->owner->player.torpedo);
    if (bolt->owner->player.torpedo->target != NULL) {
        NUVEC *target_position;
        f32 target_radius;
        target_position =
            GetTorpTargetPositionAndRadius(bolt->owner->player.torpedo->target, bolt->owner->player.torpedo->target_type, &target_radius);
        if (target_position != NULL) {
            NUVEC direction;
            NuVecSub(&direction, target_position, &bolt->position);
            if (NuVecMagSqr(&direction) < target_radius * target_radius) {
                Bolt_End(bolt, 1);
            }
        }
    }
    if (bolt->time >= bolt->lifetime && bolt->owner->player.torpedo != NULL && (bolt->owner->player.torpedo->flags & 8) != 0) {
        NUVEC offset;
        NUVEC points;
        offset.x = offset.y = 0.0f;
        offset.z = 2.0f * bolt->collision_radius;
        NuVecMtxRotate(&offset, &offset, &bolt->orientation);
        NuVecSub(&points, &bolt->position, &offset);
        if (Bolt_HitGameObjects(bolt, &points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius, NULL) == 0) {
            Torpedo_Ricochet(bolt, bolt->owner->player.torpedo);
        }
    }
}

f32 Torpedo_Scale(BOLT *bolt) {
    if (bolt != NULL && bolt->owner != NULL) {
        f32 scale = 2.0f * bolt->owner->bounds_radius;
        return scale;
    }
    return 3.0f;
}

#include "nu2api/numath/numtx.h"

static void NuMtxSetIdentityInline(f32 *m) {
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
}

void Torpedo_DrawPickups(GAMEOBJECT *object) {
    i32 index;
    u16 angle;
    f32 scale;
    i32 phase;
    f64 base;
    NUMTX matrix;
    if (object->player.torpedo == NULL) {
        return;
    }
    for (index = 0; index < object->player.torpedo->count; index++) {
        angle = 0xc000 - object->player.torpedo->pickup_flags[index];
        if (object->player.torpedo->pickup_timer < (f64)0.8f && index == object->player.torpedo->count - 1) {
            f64 blend = NuSinApprox((i32)(object->player.torpedo->pickup_timer / (f64)0.8f * 16384.0));
            angle = (u16)(i32)(RotDiff(0, angle) * blend);
        }
        NuMtxSetIdentityInline((f32 *)&matrix);
        NuMtxPreRotateX(&matrix, angle);
        NuMtxRotateYInline((f32 *)&matrix, object->player.torpedo->pickup_data[index]);
        NuMtxTranslate(&matrix, &object->player.torpedo->pickup_positions[index]);
        if (object->player.torpedo->pickup_state == 0 && index + 1 == object->player.torpedo->count) {
            phase = (i32)(-32768.0 * (object->player.torpedo->pickup_timer / (f64)0.8f));
            scale = (f32)(1.0 - (NuSinApprox(0x4000 - phase) + 1.0) * 0.5);
        } else {
            scale = 1.0f;
        }
        base = WORLD->torpedo_machine_sys->scale * 4.0;
        NuMtxPreScaleU(&matrix, base + (object->bounds_radius + object->bounds_radius - base) * scale);
        if (WORLD->level_objects[163].active != 0) {
            NuSpecialDrawAt(&WORLD->level_objects[163].special, &matrix);
        }
        if (WORLD->level_objects[164].active != 0) {
            NuSpecialDrawAt(&WORLD->level_objects[164].special, &matrix);
        }
    }
}

// from lb1 batman/unk_004fbc90.cpp
i32 PartDraw_TorpedoPickup(PART *part) {
    i32 drawn = PartDraw_Flickerer(part);
    if (drawn != 0 && WORLD->level_objects[165].active != 0) {
        NUMTX matrix = *(NUMTX *)part;
        NuMtxPreScaleU(&matrix, WORLD->torpedo_machine_sys->scale * 4.0);
        NuSpecialDrawAt(&WORLD->level_objects[165].special, &matrix);
    }
    return drawn;
}

void Torpedo_Fire(GAMEOBJECT *object) {
    NUVEC position;
    NUVEC origin;
    NUMTX matrix;
    u16 angle;
    position = object->player.torpedo->pickup_positions[object->player.torpedo->count - 1];
    angle = BoltSys->shoot_direction(object, &origin);
    NuMtxSetRotationYInline((f32 *)&matrix, angle);
    if (WORLD != NULL && WORLD->area != NULL && (WORLD->area->flags & 4) != 0) {
        Bolt_Add(object, &position, &matrix, 0x10, 0);
    } else {
        Bolt_Add(object, &position, &matrix, 0xf, 0);
    }
    object->player.torpedo->count--;
    object->player.torpedo->flags |= 2;
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        Hint_SetComplete(0x289);
    }
}

#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/items/collect/bolts.h"

struct TorpTargetMessage {
    u8 pad0[0xf7];
    u8 alpha; // 0xf7
    u8 padf8[0x102 - 0xf8];
    u8 type; // 0x102
    u8 pad103[0x110 - 0x103];
    void (*draw_fn)(void *message); // 0x110
};

struct CHEAT_s { // size 0xc
    char *name;
    i16 *text_id; // the menu name
    u32 flags;
};

extern CHEAT_s g_unk009099e8[53];
extern u8 g_unk009c66f0;
extern "C" void PlaySfx(char *name, NUVEC *position);
extern f32 g_unk00911224;
extern "C" f32 AreaPickupScale;
void FUN_00502240(void *message);
void *FUN_00501820(WORLDINFO *world, NUVEC *position, f32 range, u8 *target_type);

// from lb1 batman/unk_004fbc90.cpp
void TorpedoCode(GAMEOBJECT *object, i32 fire, f32 fire_cooldown) {
    f32 distance;
    if (object->player.torpedo == NULL) {
        return;
    }
    if (object->player.torpedo_fire_cooldown > 0.0f) {
        object->player.torpedo_fire_cooldown -= FRAMETIME;
    }
    if (WORLD != NULL && WORLD->area != NULL && (WORLD->area->flags & 4) != 0 && Bolt_Find(0x10, NULL, object) != NULL) {
        object->player.torpedo->flags |= 2;
    } else if (Bolt_Find(0xf, NULL, object) != NULL) {
        object->player.torpedo->flags |= 2;
    } else {
        object->player.torpedo->flags &= ~2;
    }
    if (fire != 0 && object->player.character_context == -1 && object->player.torpedo_fire_cooldown <= 0.0f && object->dead == 0 &&
        (object->player.torpedo->flags & 2) == 0 && object->player.torpedo->pickup_timer >= (f64)0.8f &&
        object->player.torpedo->count > 0 && object->player.torpedo->pickup_timer >= (f64)0.8f) {
        PlaySfx("XWing_Torpedo", &object->collision_position);
        NewRumble(object->player.pad->bound_pad, 0.5f, 0);
        NewBuzz(object->player.pad->bound_pad, 0.1f, 0);
        object->player.flags_e20 |= 0x8000000;
        object->player.torpedo_fire_cooldown = fire_cooldown;
        object->portal_flags |= 0x2000;
        object->player.torpedo->ricochet_count = 0;
        if ((object->flags_1fc & 0x80)) {
            Hint_SetComplete(0x289);
        }
    }
    i32 maximum = 3;
    while (object->player.torpedo->count > maximum) {
        if (WORLD != NULL && WORLD->area != NULL && (WORLD->area->flags & 4) != 0) {
            AddVariableShotDebrisEffect(WORLD->game_debris_sys->entries[72].effect,
                                        &object->player.torpedo->pickup_positions[object->player.torpedo->count], 30, 0, 0);
        } else {
            AddVariableShotDebrisEffect(WORLD->game_debris_sys->entries[71].effect,
                                        &object->player.torpedo->pickup_positions[object->player.torpedo->count], 30, 0, 0);
        }
        --object->player.torpedo->count;
    }
    if (object->player.torpedo->pickup_timer < (f64)0.8f) {
        object->player.torpedo->pickup_timer += FRAMETIME;
        if (object->player.torpedo->pickup_timer >= (f64)0.8f) {
            object->player.torpedo->pickup_state = 0;
        }
    } else if (g_unk009c66f0 != 0 && (object->flags_1fc & 0x80) != 0 && object->player.torpedo_fire_cooldown <= 0.0f && object->dead == 0 &&
               (object->player.torpedo->flags & 2) == 0 && object->player.torpedo->count < maximum) {
        object->player.torpedo->pickup_positions[object->player.torpedo->count] = object->position;
        ++object->player.torpedo->count;
        object->player.torpedo->pickup_timer = 0.0f;
    } else if (Cheat_IsOn((i32)&g_unk009099e8[43]) != 0 && (object->flags_1fc & 0x80) != 0 &&
               object->player.torpedo_fire_cooldown <= 0.0f && object->dead == 0 && (object->player.torpedo->flags & 2) == 0 &&
               object->player.torpedo->count < maximum) {
        object->player.torpedo->pickup_positions[object->player.torpedo->count] = object->position;
        ++object->player.torpedo->count;
        object->player.torpedo->pickup_timer = 0.0f;
        object->player.torpedo->pickup_state = 0;
    } else if (object->player.torpedo->count < maximum) {
        GIZTORPMACHINE_s *machine = (GIZTORPMACHINE_s *)GizTorpMachine_FindNearest(WORLD, &object->collision_position, &distance);
        if (machine != NULL && (machine->flags & 1) != 0 && distance < g_unk00911224) {
            NewRumble(object->player.pad->bound_pad, (f64)0.4f * (qrand() * (f64)(1.0f / 65535.0f)), 0);
            if (object->player.torpedo->count < maximum) {
                NewBuzz(object->player.pad->bound_pad, 0.1f, 0);
                object->player.torpedo->pickup_positions[object->player.torpedo->count] = machine->position;
                ++object->player.torpedo->count;
                machine->activation_time = 0.0f;
                object->player.torpedo->pickup_timer = 0.0f;
                object->player.torpedo->pickup_state = 0;
            }
        }
    }
    Torpedo_UpdatePickups(object);
    if (object->player.torpedo->count == 0) {
        return;
    }
    BOLTTYPE_s *type;
    if (WORLD != NULL && WORLD->area != NULL && (WORLD->area->flags & 4) != 0) {
        type = BoltType_FindByID(0x10, WORLD);
    } else {
        type = BoltType_FindByID(0xf, WORLD);
    }
    f32 range = type->lifetime * type->speed;
    range *= range;
    void *target;
    u8 target_type;
    if ((object->player.torpedo->flags & 2) != 0 && object->player.torpedo->target != NULL) {
        target = object->player.torpedo->target;
        target_type = object->player.torpedo->target_type;
    } else {
        u8 nearest_type;
        target = FUN_00501820(WORLD, &object->position, range, &nearest_type);
        target_type = nearest_type;
    }
    if (target != NULL) {
        if (target == object->player.torpedo->target) {
            f32 timer = FRAMETIME + object->player.glow_alpha;
            object->player.glow_alpha = timer;
            if (object->player.glow_alpha > 0.25f) {
                object->player.glow_alpha = 0.25f;
            }
        } else if (!(object->player.glow_alpha > 0.0f) || object->player.torpedo->target == NULL) {
            object->player.torpedo->target = target;
            object->player.torpedo->target_type = target_type;
            object->player.glow_alpha = 0.0f;
        } else {
            f32 timer = object->player.glow_alpha - 2.0f * FRAMETIME;
            object->player.glow_alpha = timer;
            if (timer < 0.0f) {
                object->player.glow_alpha = 0.0f;
            }
        }
    } else if ((object->player.torpedo->flags & 6) == 0) {
        if (object->player.glow_alpha > 0.0f) {
            f32 timer = object->player.glow_alpha - 2.0f * FRAMETIME;
            object->player.glow_alpha = timer;
            if (timer < 0.0f) {
                object->player.glow_alpha = 0.0f;
            }
        } else {
            object->player.torpedo->target = NULL;
        }
    }
    if ((object->flags_1fc & 0x80) != 0 && object->player.torpedo->target != NULL && object->player.glow_alpha > 0.0f) {
        NUVEC *position = NULL;
        switch (object->player.torpedo->target_type) {
            case 0:
                position = &object->player.torpedo->target_blowup->mid_position;
                break;
            case 1:
                position = NuSpecialGetDrawPos(&object->player.torpedo->target_turret->primary_anim_obj->special);
                break;
            case 2:
                position = &object->player.torpedo->target_obstacle->evaluated_position;
                break;
        }
        if (position != NULL) {
            TorpTargetMessage *message =
                (TorpTargetMessage *)AddGameMessage("X", position, AreaPickupScale * 5.0, NULL, 0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
            if (message != NULL) {
                message->type = 4;
                message->draw_fn = FUN_00502240;
                message->alpha = (u8)(i32)(object->player.glow_alpha * 4.0 * 128.0);
            }
        }
    }
}
