// legogame/torpedo.cpp: ported from saga-pc (tools/mapping/port.py).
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

static i16 TorpedoACos(f32 cos) {
    return 0x4000 - TorpedoArcSine(cos);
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
