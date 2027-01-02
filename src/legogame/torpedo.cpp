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
#include "lb1/nu2api/numath/nuinline_unk.h"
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
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/items/collect/bolts.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 TorpedoStealTime = 2.0f;
f32 TorpedoStealDistance = 2.0f;

extern "C" f32 TorpedoRatio(f32 numerator, f32 denominator) {
    if (numerator != 0.0f && denominator != 0.0f) {
        return numerator / denominator;
    }
    return 0.0f;
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *position);
extern "C" GAMECAMERA *GameCam;
void FUN_006697e0(numtx_s *m, i32 *a);

static void FUN_00500cd0(numtx_s *m, i32 x, i32 y) {
    i32 angles[3];

    angles[0] = x;
    angles[1] = y;
    FUN_006697e0(m, angles);
}

void Unk_InlineUser_00500d00(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

static TORPEDOPACKET TorpedoPackets[16] = {0};

extern "C" void InitTorpedoPackets(void) {
    memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

extern "C" TORPEDOPACKET *GetTorpedoPacket(void) {
    i32 index;
    for (index = 0; index < 16; ++index) {
        if ((TorpedoPackets[index].flags & 1) == 0) {
            TorpedoPackets[index].flags |= 1;
            return &TorpedoPackets[index];
        }
    }
    return NULL;
}

extern "C" void FreeTorpedoPacket(TORPEDOPACKET **packet) {
    i32 index;
    if (packet == NULL || *packet == NULL) {
        return;
    }
    for (index = 0; index < 16; ++index) {
        if (*packet == &TorpedoPackets[index] && (TorpedoPackets[index].flags & 1) != 0) {
            memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
            *packet = NULL;
            return;
        }
    }
}

void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
    i32 index;
    if (packet == NULL || count == 0) {
        return;
    }
    if (count > packet->count) {
        count = packet->count;
    } else if (count < 0) {
        return;
    }
    for (index = 1; index <= count; ++index) {
        AddPickups(0, 0, 1, 0, &packet->pickup_positions[packet->count - index], &v010, 5.0f, -1, 1.0f, 2000000.0f, NULL, 1, 0);
    }
    packet->count = (u8)(packet->count - count);
}

i32 Unk_00501120(void) {
    return 3;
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

static i16 NuACos(f32 cos) {
    return 0x4000 - NuASin(cos);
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

extern struct AREADATA_s *g_unk009c3c28;

// from lb1 batman/unk_004fbc90.cpp
void *FUN_00501820(WORLDINFO *world, NUVEC *position, f32 range, u8 *target_type) {
    void *result;
    u8 type;
    f32 best;
    f32 distance;
    NUVEC delta;
    i32 i;
    if (world->gizmo_blowup_count == 0) {
        return NULL;
    }
    result = NULL;
    type = TORPEDO_TARGET_BLOWUP;
    best = range;
    for (i = 0; i < world->gizmo_blowup_count; i++) {
        GIZMOBLOWUP *blowup = &world->gizmo_blowups[i];
        if ((blowup->status_flags & 0x4000) != 0 && (blowup->status_flags & 0x8000) != 0 && (blowup->status_flags & 1) == 0 &&
            (blowup->status_flags & 0x800000) != 0 && (blowup->draw_flags & 0x1000000) != 0) {
            distance = NuVecDistSqr(&blowup->mid_position, position, &delta);
            if (distance < best) {
                best = distance;
                result = blowup;
                type = TORPEDO_TARGET_BLOWUP;
            }
        }
    }
    if (WORLD->area != NULL && WORLD->area == (area_data_s *)g_unk009c3c28 && world->giz_turret_sys != NULL) {
        GIZTURRET_s *turret = world->giz_turret_sys->turrets;
        for (i = 0; i < world->giz_turret_sys->count; i++, turret++) {
            if ((turret->flags & 4) != 0 && (turret->flags & 2) != 0 && (turret->flags & 0x30) == 0 && turret->primary_anim_obj != NULL) {
                NUVEC *draw_position = NuSpecialGetDrawPos(&turret->primary_anim_obj->special);
                if (draw_position != NULL) {
                    distance = NuVecDistSqr(draw_position, position, &delta);
                    if (distance < best) {
                        best = distance;
                        result = turret;
                        type = TORPEDO_TARGET_TURRET;
                    }
                }
            }
        }
    }
    if (WORLD->area != NULL && WORLD->area == (area_data_s *)g_unk009c3c28 && world->giz_obstacle_sys != NULL) {
        for (i = 0; i < world->giz_obstacle_sys->active_gizmo_count; i++) {
            GIZOBSTACLE *obstacle = world->giz_obstacle_sys->active_gizmos[i]->obstacle;
            if ((obstacle->runtime_flags & 2) != 0 && (obstacle->runtime_flags & 1) != 0 && (obstacle->runtime_flags & 0x40000) == 0) {
                distance = NuVecDistSqr(&obstacle->evaluated_position, position, &delta);
                if (distance < best) {
                    best = distance;
                    result = obstacle;
                    type = TORPEDO_TARGET_OBSTACLE;
                }
            }
        }
    }
    if (result != NULL) {
        if (target_type != NULL) {
            *target_type = type;
        }
        return result;
    }
    return NULL;
}

// from lb1 batman/unk_004fbc90.cpp
void HomeNearestTorpTarget(BOLT *bolt, TORPEDOPACKET *packet) {
    BOLTTYPE_s *type = BoltType_FindByID(0xf, WORLD);
    void *target;
    u8 target_type;
    NUVEC delta;
    NUMTX matrix;
    u16 target_x;
    u16 target_y;
    u16 current_x;
    u16 current_y;
    f32 range;
    f32 seek;
    f32 height;
    NUVEC *target_position = NULL;

    if (bolt == NULL || packet == NULL || (packet->flags & 8) != 0) {
        return;
    }
    range = (bolt->lifetime - bolt->time) * bolt->speed;
    if (packet->target != NULL) {
        target = packet->target;
        target_type = packet->target_type;
    } else {
        target = FUN_00501820(WORLD, &bolt->position, range * range, &target_type);
    }
    if (target != NULL) {
        switch (target_type) {
            case TORPEDO_TARGET_BLOWUP:
                target_position = &((GIZMOBLOWUP *)target)->mid_position;
                break;
            case TORPEDO_TARGET_TURRET:
                target_position = NuSpecialGetDrawPos(&((GIZTURRET_s *)target)->primary_anim_obj->special);
                break;
            case TORPEDO_TARGET_OBSTACLE:
                target_position = &((GIZOBSTACLE *)target)->evaluated_position;
                break;
        }
        if (target_position != NULL) {
            NuVecSub(&delta, target_position, &bolt->position);
        }
        height = (f32)(delta.y + (f64)0.1f);
        delta.y = 0.0f;
        f32 travel_time = (f32)(NuVecMag(&delta) / bolt->speed + (f64)0.05f);
        if (bolt->time == 0.0f) {
            bolt->velocity.y = (f32)(bolt->velocity.y + 6.0);
        } else if ((packet->flags & 0x10) == 0) {
            FindAnglesXY(&bolt->velocity, &current_x, &current_y);
            bolt->velocity.x = 0.0f;
            bolt->velocity.y = 0.0f;
            bolt->velocity.z = bolt->speed;
            delta.y = height;
            NuVecNorm(&delta, &delta);
            FindAnglesXY(&delta, &target_x, &target_y);
            seek = (f32)((NuCosApprox((i32)(bolt->time / type->lifetime * 16384.0 + 32768.0)) + 1.0) * 15.0);
            target_x = SeekRot(current_x, target_x, seek);
            target_y = SeekRot(current_y, target_y, seek);
            NuMtxSetIdentity(&matrix);
            FUN_00500cd0(&matrix, target_x, target_y);
            NuVecMtxRotate(&bolt->velocity, &bolt->velocity, &matrix);
            NuVecNorm(&bolt->direction, &bolt->velocity);
            f64 lifetime = (f64)bolt->time + (f64)travel_time;
            if (bolt->lifetime < lifetime && (packet->flags & 8) == 0) {
                bolt->lifetime = (f32)lifetime;
            }
        }
        packet->flags |= 4;
        packet->target = target;
    } else if (bolt->time == 0.0f) {
        bolt->velocity.y = (f32)(bolt->velocity.y + 6.0);
    }
}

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
        angle = NuACos(ratio);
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

void Torpedo_EndBolt(BOLT *bolt) {
    f32 judder;
    TorpedoHitTarget(bolt);
    judder = qrand() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, judder, 2, NULL);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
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
