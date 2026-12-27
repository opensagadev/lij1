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
