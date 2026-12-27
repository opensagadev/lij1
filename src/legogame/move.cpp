// legogame/move.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/actions/character/tagging.h"
#include "legoapi/actions/combat/fighting.h"
#include "legoapi/actions/combat/hits.h"
#include "legoapi/actions/movement/climbing.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/transport/ledge.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/transport/tubes.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/thermaldetonators.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/fx/explosions.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/screens/arcade.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/tightrope.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/rtl.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include <stdlib.h>
#include "legoapi/actions/character/snake.h"
#include "legoapi/actions/combat/whip.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

static f32 MoveFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

i16 id_DODGEM = -1;
i16 id_JAWA = -1;
i16 id_STAP = -1;
i16 id_STAP2 = -1;
i16 id_ZAMSSPEEDER = -1;
u8 TractorBeamEnabled = 0;

f32 GetHoverPosY(GAMEOBJECT *object) {
    f32 offset;
    f32 height;
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0 &&
        (WorldInfo_CurrentlyActive()->current_level->flags & LEVEL_IN_SPACE) == 0) {
        offset = VehicleTurnOrLoopOffset(object);
        if (object->ground_layer != 7 && object->ground_layer != 0x10) {
            height = object->floor_height;
            if (height != GameObjectNearFloorNoFloorHeight) {
                if (object->water_height != GameObjectNearFloorNoFloorHeight && object->water_height > height) {
                    height = object->water_height;
                }
                if (WORLD->current_level->hover_height != 0.0f) {
                    return height + WORLD->current_level->hover_height + offset;
                }
                return height + object->character_data->game_character->hover_height + offset;
            }
            return LevelConfigFarDistance;
        }
        return object->water_height + offset;
    }
    return LevelConfigFarDistance;
}

f32 ForceTowardsMid(GAMEOBJECT *object) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    SOCK *sock;
    f32 inner;
    f32 outer;
    f32 amount;
    i32 planar;
    i32 index;
    f32 ratio;
    if (world->sock_sys == NULL) {
        return 0.0f;
    }
    index = object->sock_position.sock_index;
    if (index == -1) {
        return 0.0f;
    }
    sock = &world->sock_sys->socks[index];
    if ((u8)object->sock_position.candidate_count > 1) {
        return 0.0f;
    }
    inner = sock->mid_force_inner_radius;
    outer = sock->mid_force_outer_radius;
    amount = 0.0f;
    if (sock->flags & SOCK_FLAG_MID_FORCE_Y) {
        f32 dy;
        if (object->movement_mode == 4) {
            return 0.0f;
        }
        if (inner > 0.0f && outer > 0.0f) {
            dy = object->sock_position.midpoint.y - object->position.y;
            if (dy * dy >= inner * inner) {
                ratio = (MoveFabs(dy) - inner) / (outer - inner);
                object->target_velocity.y += (dy * object->character_data->game_character->run_speed) * ratio;
                amount = ratio;
            }
        }
    } else {
        planar = sock->flags & SOCK_FLAG_MID_FORCE_XZ;
        if (inner > 0.0f && outer > 0.0f) {
            NUVEC delta;
            f32 distance_squared;
            f32 inner_squared = inner * inner;
            if (planar != 0) {
                delta.x = object->sock_position.midpoint.x - object->position.x;
                delta.y = 0.0f;
                delta.z = object->sock_position.midpoint.z - object->position.z;
                distance_squared = delta.x * delta.x + delta.z * delta.z;
            } else {
                NuVecSub(&delta, &object->sock_position.midpoint, &object->position);
                distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            }
            if (distance_squared >= inner_squared) {
                f32 inverse;
                f32 speed;
                ratio = (NuFsqrt(distance_squared) - inner) / (outer - inner);
                if (ratio > 3.0f) {
                    ratio = 3.0f;
                }
                if (ratio >= 0.0f) {
                    if (planar == 0 && sock->vertical_scale != 1.0f) {
                        if (object->movement_mode == 4) {
                            NuVecInvMtxRotate(&delta, &delta, &object->player.vehicle_orientation);
                            delta.y *= 1.0f / sock->vertical_scale;
                            NuVecMtxRotate(&delta, &delta, &object->player.vehicle_orientation);
                        } else {
                            i32 pitch = RotDiff(0, object->sock_position.midpoint_pitch);
                            i32 yaw = RotDiff(0, object->sock_heading);
                            NuVecRotateY(&delta, &delta, -yaw);
                            NuVecRotateX(&delta, &delta, -pitch);
                            delta.y *= 1.0f / sock->vertical_scale;
                            NuVecRotateX(&delta, &delta, pitch);
                            NuVecRotateY(&delta, &delta, yaw);
                        }
                    }
                    inverse = 1.0f / NuFsqrt(distance_squared);
                    delta.x *= inverse;
                    if (planar == 0) {
                        delta.y *= inverse;
                    }
                    delta.z *= inverse;
                    speed = object->character_data->game_character->run_speed * ratio;
                    object->target_velocity.x += delta.x * speed;
                    if (planar == 0) {
                        object->target_velocity.y += delta.y * speed;
                    }
                    object->target_velocity.z += delta.z * speed;
                    amount = ratio;
                }
            }
            if (planar == 0) {
                goto done; // MATCH-EXCEPTION: leaves through the function's single return here, not its own
                           // epilogue
            }
        }
        if ((sock->flags & SOCK_FLAG_MID_FORCE_DOWN) != 0 && object->position.y >= object->sock_position.midpoint.y) {
            CHARACTERDATA *data = object->character_data;
            f32 ceiling = data->model_scale * data->collision_radius * 3.0 + object->sock_position.midpoint.y;
            if (object->position.y < ceiling) {
                ratio = (object->position.y - object->sock_position.midpoint.y) / (ceiling - object->sock_position.midpoint.y);
            } else {
                ratio = 1.0f;
            }
            object->target_velocity.y -= ratio * data->game_character->run_speed;
        }
    }
done:
    return amount;
}

void MoveInactiveVehicle(GAMEOBJECT *object, i32 mode, GAMEOBJECT **followed_object) {
    GAMEOBJECT *other;
    NUVEC position;
    f32 count;

    object->target_velocity.x = object->target_velocity.y = object->target_velocity.z = 0.0f;
    if (object == Player[0]) {
        other = Player[1];
        position = other->position;
    } else if (object == Player[1]) {
        other = Player[0];
        position = other->position;
    } else {
        position = v000;
        count = 0.0f;
        if (Player[0] != NULL) {
            NuVecAdd(&position, &position, &Player[0]->position);
            count += 1.0f;
        }
        if (Player[1] != NULL) {
            NuVecAdd(&position, &position, &Player[1]->position);
            count += 1.0f;
        }
        if (count > 0.0f) {
            NuVecScale(&position, &position, 1.0f / count);
        }
        other = NULL;
    }
    SeekVec(&object->position, &object->position, &position, 10.0f);
    object->velocity = object->target_velocity;
    if (other != NULL) {
        object->facing_angle = object->movement_facing_angle = object->movement_angle = other->movement_angle;
    }
    if (followed_object != NULL) {
        *followed_object = other;
    }
    object->player.delayed_turn_timer = 0.0f;
    object->player.boundary_turn_timer = 0.0f;
}

extern "C" void KeepVehicleOnScreen(GAMEOBJECT *object, i32 sides, i32 top, i32 bottom) {
    f32 margin;
    f32 distance;
    object->flags_ef4 |= 0x10000000;
    if (GamePlayTimer.time_elapsed < 1.0f) {
        return;
    }
    margin = WORLD->area == DOGFIGHT_ADATA ? 0.5f : 1.0f;
    if (sides != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[1].point, &PlayPlane[1].normal, NULL, 0.0f, &distance);
        if (distance < margin) {
            object->target_velocity.x += ((distance - margin) / margin * -2.0) * (object->character_data->game_character->run_speed * 2.0f);
        } else {
            OnOrInsidePlane(&object->collision_position, &PlayPlane[2].point, &PlayPlane[2].normal, NULL, 0.0f, &distance);
            if (distance < margin) {
                object->target_velocity.x +=
                    ((distance - margin) / margin * -2.0) * (-object->character_data->game_character->run_speed * 2.0f);
            }
        }
    }
    if (top != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[3].point, &PlayPlane[3].normal, NULL, 0.0f, &distance);
    } else {
        distance = 1000000000.0f;
    }
    if (distance != 1000000000.0 && distance < margin) {
        object->target_velocity.y += ((distance - margin) / margin * -2.0) * (-object->character_data->game_character->run_speed * 2.0f);
        return;
    }
    if (bottom != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[4].point, &PlayPlane[4].normal, NULL, 0.0f, &distance);
        if (distance < margin) {
            object->target_velocity.y += ((distance - margin) / margin * -2.0) * (object->character_data->game_character->run_speed * 2.0f);
        }
    }
}

f32 GetVehicleAreaRememberSpeed(void) {
    f32 speed = 0.0f;
    f32 count;
    GAMEOBJECT *first;
    GAMEOBJECT *second;
    if (VehicleArea != 0) {
        count = 0.0f;
        first = Player[0];
        if (first != NULL && (first->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            speed += first->player.speed_boost;
            count += 1.0f;
        }
        second = Player[1];
        if (second != NULL && (second->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            speed += second->player.speed_boost;
            count += 1.0f;
        }
        if (count > 1.0f) {
            speed /= count;
        }
        if (speed < 0.25f) {
            speed = 0.25f;
        }
    }
    return speed;
}

void AveragePlayerCurrentSpeedMul(void) {
    i32 count = 0;
    avg_currentspeed_mul = 0.0f;
    if (Player[0] != NULL && (Player[0]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        avg_currentspeed_mul = (f32)((f64)Player[0]->player.current_speed_mul + 0.0);
        count = 1;
    }
    if (Player[1] != NULL && (Player[1]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        avg_currentspeed_mul = (f32)((f64)Player[1]->player.current_speed_mul + (f64)avg_currentspeed_mul);
        ++count;
    }
    if (count > 1) {
        avg_currentspeed_mul = (f32)((1.0 / (f64)count) * (f64)avg_currentspeed_mul);
    }
}

extern "C" f32 ForceAlongSock(GAMEOBJECT *object) {
    NUVEC force;
    f32 speed = 0.0f;
    if (object->sock_index != -1 && CurrentSpeed != 0.0f) {
        speed = CurrentSpeed * avg_currentspeed_mul;
        speed = (f32)((1.0 + object->player.current_speed_bias) * speed);
        force.x = force.y = 0.0f;
        force.z = speed;
        NuVecRotateX(&force, &force, object->sock_position.midpoint_pitch);
        NuVecRotateY(&force, &force, object->sock_heading);
        NuVecAdd(&object->target_velocity, &object->target_velocity, &force);
    }
    return speed;
}

i32 VehicleGunshipAngleADefault = 8;
i32 VehicleGunshipAngleAPlayer1 = 10;
i32 VehicleGunshipAngleAPlayer2 = 5;
i32 VehicleGunshipAngleBDefault = 3;
i32 VehicleGunshipAngleBPlayer1 = 4;

struct V3_004baf10 {
    u32 x, y, z;
};

struct EntryPos004baf10 {
    V3_004baf10 cur;
    V3_004baf10 prev;
    char pad[0xa84 - 0x18];
};

struct EntryList004baf10 {
    EntryPos004baf10 *entries;
    char pad0[2];
    i16 count;
};

void Rail_ClearRailSpecials(EntryList004baf10 *list, i32 index) {
    if (list && index > 0 && index < list->count) {
        memset(&list->entries[index].prev, 0, sizeof(V3_004baf10));
        memset(&list->entries[index].cur, 0, sizeof(V3_004baf10));
    }
}

void Rail_SetRailSpecial(EntryList004baf10 *list, i32 index, u32 *pos) {
    if (list && index >= 0 && index <= list->count) {
        if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
            list->entries[index].prev = list->entries[index].cur;
            list->entries[index].cur = *(V3_004baf10 *)pos;
        }
    }
}

struct ListEntry004baf90 {
    char pad0[0xa80];
    u32 bit0 : 1;
    u32 bit1 : 1;
    char pad1[0xa84 - 0xa84 + 0];
};

struct List004baf90 {
    char *entries;
    char pad0[2];
    i16 count;
};

void Rail_SetJump(List004baf90 *list, i32 index, i32 on) {
    if (list && index >= 0 && index <= list->count) {
        ((ListEntry004baf90 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
    }
}

struct Entry004bb050 {
    char pad0[0x18];
    char anim[2][0x24];
    char poi[2][0x500];
    char padA60[0xa68 - 0xa60];
    i32 object[2];
    char padA70[0xa84 - 0xa70];
};

struct List004bb050 {
    Entry004bb050 *entries;
    char pad4[2];
    i16 count;
};

i32 Rail_GetObjectId(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].object[side != 0];
    }
    return -1;
}

char *Rail_GetMiniAnim(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].anim[side != 0];
    }
    return 0;
}

char *Rail_GetPoiMtx(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].poi[side != 0];
    }
    return 0;
}

static void IsTurnRequested(GAMEOBJECT *object, u16 input_angle, i32 *turn, i32 finish_turn) {
    if (object == Player[0] || object == Player[1]) {
        f32 waggle = object->player.pad->waggle_magnitude;
        f32 magnitude;
        *(u32 *)&magnitude = *(u32 *)&waggle & 0x7fffffff;
        if (magnitude > 0.25f) {
            return;
        }
    }
    if (abs(RotDiff(object->movement_angle, input_angle)) < 0x71c7) {
        return;
    }
    *turn = 1;
    if (object->player.character_context == CHARACTER_CONTEXT_LOOP) {
        if (!finish_turn) {
            *turn = 0;
        }
        object->player.flags_e24 |= APIOBJECT_LOOP_TURN;
    }
}

void TurnCode(GAMEOBJECT *object, i32 mode, GAMEPAD *pad) {
    if (WORLD->area != NULL && (WORLD->area == BATTLEOVERCORUSCANT_ADATA || WORLD->area == PODSPRINT_ADATA)) {
        return;
    }

    if (object->player.character_context == CHARACTER_CONTEXT_TURN) {
        f32 half_duration = object->player.context_duration * 0.5f;
        f32 quarter_duration = half_duration * 0.5f;
        f32 three_quarter_duration = half_duration + quarter_duration;
        f32 phase;
        i32 outside;
        i32 inside;
        i32 i;
        i32 index;

        if ((object->player.flags_e24 & APIOBJECT_LOOP_TURN) != 0) {
            f32 lean = (f32)object->player.secondary_lean_angle * (1.0f / 16384.0f);
            object->player.flags_e24 &= ~APIOBJECT_LOOP_TURN;
            object->player.context_timer = object->player.context_duration - lean * quarter_duration;
        }

        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            outside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[16], NULL, NULL, 0);
            inside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[17], NULL, NULL, 1);
            if (outside != 0 || inside != 0) {
                object->player.context_timer = FRAMETIME;
                return;
            }

            object->player.flags_e24 &= ~APIOBJECT_BOUNDARY_TURN;
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            object->facing_angle = object->movement_facing_angle = object->movement_angle = object->facing_angle + 0x8000;

            if (object->player.torpedo != NULL) {
                for (i = 0; i < object->player.torpedo->count; ++i) {
                    object->player.torpedo->pickup_data[i] += 0x8000;
                    object->player.torpedo->pickup_flags[i] = 0x8000 - object->player.torpedo->pickup_flags[i];
                }
            }

            object->player.secondary_lean_angle = 0;
            object->player.movement_lean_angle = 0;
            object->player.speed_boost = 1.0f;
            object->player.tertiary_lean_angle = 0;
            object->player.flags_e24 &= ~APIOBJECT_LOOP_TURN;
            return;
        }

        if (object->player.context_timer >= three_quarter_duration) {
            phase = object->player.context_timer - three_quarter_duration;
            object->player.secondary_lean_angle = (i32)((1.0f - (1.0f / quarter_duration) * phase) * 16384.0f);
            return;
        }
        if (!(object->player.context_timer >= half_duration)) {
            return;
        }
        phase = object->player.context_timer - half_duration;
        index = ((i32)((1.0f - (1.0f / quarter_duration) * phase) * 16384.0f + 49152.0f + 16384.0f) >> 1) & 0x7fff;
        object->player.secondary_lean_angle = (i32)(20024.0f * NuTrigTable[index] + 16384.0f);
    } else {
        GAMEOBJECT *other;
        i32 finish_turn;
        i32 turn;
        u16 input_angle;
        u16 heading;

        if (object->player.character_context != CHARACTER_CONTEXT_NONE && object->player.character_context != CHARACTER_CONTEXT_LOOP) {
            return;
        }

        other = (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 ? GetOtherActivePlayer(object) : NULL;
        finish_turn = object->player.character_context == CHARACTER_CONTEXT_LOOP && object->player.secondary_lean_angle >= 0 &&
                      object->player.secondary_lean_angle <= 0x4000;

        if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.delayed_turn_timer <= 0.0f &&
            object->player.in_narrow_socket) {
            if ((object->player.character_context != CHARACTER_CONTEXT_LOOP || finish_turn) && other != NULL &&
                other->player.in_narrow_socket) {
                if (GoingForwardsAlongNarrowSock(object) != GoingForwardsAlongNarrowSock(other)) {
                    if (other->player.character_context == CHARACTER_CONTEXT_TURN &&
                        other->player.context_timer >= 0.75f * other->player.context_duration) {
                        return;
                    }
                    StartTurn(object);
                    return;
                }
            }
        }
        if (object->player.in_narrow_socket && other != NULL &&
            (other->player.character_context == CHARACTER_CONTEXT_TURN || other->player.character_context == CHARACTER_CONTEXT_LOOP ||
             other->player.character_context == CHARACTER_CONTEXT_BARREL_ROLL)) {
            return;
        }

        turn = 0;
        if ((object->player.flags_e24 & APIOBJECT_BOUNDARY_TURN) == 0 &&
            (mode == 0 || object->player.character_context != CHARACTER_CONTEXT_NONE)) {
            if ((object->flags_ef0 & APIOBJECT_CAN_TURN) == 0 && UnderPlayerControl(object) == 0) {
                return;
            }
            if (!(pad->input_magnitude > 0.0f)) {
                return;
            }

            input_angle = GamePad_InputAngle(object, pad);
            if (object->player.in_narrow_socket) {
                if (object->player.delayed_turn_timer <= 0.0f) {
                    heading = object->sock_heading;
                    if (abs(RotDiff(heading, object->movement_facing_angle)) <= 0x4000) {
                        if (abs(RotDiff(heading, input_angle)) > 0x6000) {
                            turn = 1;
                        }
                    } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
                        turn = 1;
                    }
                }
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            } else {
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            }
            if (!turn) {
                return;
            }
        }

        StartTurn(object);
    }
}

static void VehicleThrust(GAMEOBJECT *object) {
    f32 speed = GetVehicleSpeedMul(object, object->player.pad->input_magnitude);
    f32 target;
    i32 i;
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    target = speed * 0.75 + 0.75;
    object->player.thrust_effect_scale =
        SeekValF(object->player.thrust_effect_scale, target, object->player.thrust_effect_scale < target ? 8.0f : 3.0f);
    for (i = 0; i < 4; ++i) {
        object->player.effect_noise[i] = (u8)(qrand() >> 8);
    }
}

static void VehicleLaunch(GAMEOBJECT *object) {
    f32 hover;
    f32 time;
    f64 speed;
    f32 blend;
    i32 phase;
    if (object->player.character_context != CHARACTER_CONTEXT_LAUNCH) {
        return;
    }
    if (DEATHSTARBATTLE_ADATA != NULL && WORLD->area == DEATHSTARBATTLE_ADATA) {
        hover = -1.5f;
    } else if (ANAKINSFLIGHT_ADATA != NULL && WORLD->area == ANAKINSFLIGHT_ADATA && object->ai_packet.locator != NULL) {
        hover = object->ai_packet.locator->position.y + VehicleLaunchHoverOffset;
    } else {
        hover = GetHoverPosY(object);
        if (hover == 2000000.0) {
            hover = 0.0f;
        }
    }
    object->movement_mode = 0;
    switch (object->player.context_phase) {
        case 0:
            if (object->position.y >= hover) {
                object->player.context_phase = 1;
            } else {
                object->pitch_angle = 0xc000;
                object->roll_angle = 0;
                object->velocity.x = object->velocity.y = 0.0f;
                object->velocity.z = (f32)(object->character_data->game_character->run_speed * 0.5);
                break;
            }
        case 1:
            object->pitch_angle = TurnRot(object->pitch_angle, 0, 0x10000, NULL);
            object->roll_angle = 0;
            object->velocity.x = object->velocity.y = 0.0f;
            object->velocity.z = (f32)(object->character_data->game_character->run_speed * 0.5);
            if (object->pitch_angle == 0) {
                object->player.context_phase = 2;
                object->player.launch_origin.y = object->position.y;
                object->player.context_timer = 0.0f;
            }
            break;
        case 2:
            object->player.context_timer += FRAMETIME;
            time = object->player.context_timer;
            if (time >= 1.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                time = 1.0f;
            }
            object->velocity.y = object->velocity.x = 0.0f;
            object->roll_angle = object->pitch_angle = 0;
            speed = object->character_data->game_character->run_speed * 0.5;
            speed *= 1.0 - time;
            speed += time * object->character_data->game_character->run_speed;
            object->velocity.z = (f32)speed;
            phase = ((i32)((f64)time * 32768.0 + 16384.0) >> 1) & 0x7fff;
            blend = (f32)(1.0 - (1.0 + (f64)NuTrigTable[phase]) * 0.5);
            object->position.y = (1.0f - blend) * object->player.launch_origin.y + blend * hover;
            break;
        default:
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            break;
    }
    NuVecRotateX(&object->velocity, &object->velocity, object->pitch_angle);
    NuVecRotateY(&object->velocity, &object->velocity, object->movement_angle);
}

static i32 DeactivatedMindTrickFilter(GAMEOBJECT *target, GAMEOBJECT *owner) {
    i8 context;
    PLAYERCHARACTERCONFIG *data;
    if ((target->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (target->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        target->dead != 0 || target->ground_flags == 0 || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target) || target->character_model->model_data_b[0x41] == NULL) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_EATEN || context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_BEEN_TAKEN_OVER ||
        context == CHARACTER_CONTEXT_DEACTIVATED || context == CHARACTER_CONTEXT_ACTIVATE || context == CHARACTER_CONTEXT_TELEPORT ||
        context == CHARACTER_CONTEXT_ZIP_UP || context == CHARACTER_CONTEXT_GRAPPLE ||
        (target->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_090 & CHARACTER_RUNTIME_GHOST) != 0 || (CInfo[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_094 & CHARACTER_OPTION_IMMUNE_TO_FORCEPUSH) == 0;
}

void ReleaseEat(GAMEOBJECT *object) {
    GAMEOBJECT *eaten = object->player.force_target;
    if (eaten != NULL && (object->player.flags_e24 & APIOBJECT_GOT_VICTIM) != 0) {
        KillGameObject(eaten, KILL_REASON_KILLED, 0);
        object->player.force_target = NULL;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_EATEN || object->player.character_context == CHARACTER_CONTEXT_GRAB) {
        object->player.force_target = NULL;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
    }
    object->player.flags_e24 &= ~APIOBJECT_GOT_VICTIM;
}

static void ShootThisFrame(GAMEOBJECT *object, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != -1) {
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
        NewBuzzFrames(object->player.pad->bound_pad, 1, 0);
    } else {
        NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
    }
    object->portal_flags |= APIOBJECT_MADE_NOISE;
    object->player.quick_shoot_bolt_id = (i8)bolt_id;
    object->player.quick_shoot_flags = (u8)flags;
    if (object->character_data->game_character->put_weapon_away_on_shoot) {
        SetWeaponIn(object);
    }
    if (object->player.weapon.type != NULL && object->player.weapon.type->type == 2 && object->player.weapon.ammo > 0) {
        --object->player.weapon.ammo;
    }
}

// write it here

struct Unk4c1900Cfg {
    char pad0[0x68];
    i32 f68;
    i32 f6c;
    i32 f70;
};

struct Unk4c1900A {
    char pad0[0xc];
    Unk4c1900Cfg *c;
};

struct Unk4bfdf0 {
    char pad0[0x50];
    Unk4c1900A *a;
    char pad1[0x80 - 0x54];
    char f80[0x1dc - 0x80];
    f32 f1dc;
    f32 f1e0;
    char pad2[0x24c - 0x1e4];
    u8 f24c;
    i32 run();
};

extern "C" void FUN_005dbd90(void *, void *, f32, i32, f32);
AREA_DATA *PODSPRINT_ADATA = 0;
AREA_DATA *BOUNTYHUNTERPURSUIT_ADATA = 0;
AREA_DATA *DOGFIGHT_ADATA = 0;
AREA_DATA *BATTLEOVERCORUSCANT_ADATA = 0;
AREA_DATA *DEATHSTARBATTLE_ADATA = 0;
AREA_DATA *ANAKINSFLIGHT_ADATA = 0;
f32 avg_currentspeed_mul = 0;
void (*VehicleSlowdownCallback)(GAMEOBJECT *) = 0;

i32 SetObjTarget(GAMEOBJECT *object, GAMEOBJECT *target);

i32 SetPartTarget(GAMEOBJECT *object, PART *target);

static void FireCode(GAMEOBJECT *object, i32 pressed, i32 held, f32 fire_delay, i32 delay_pressed) {
    BOLTTYPE *bolt;
    GAMEOBJECT *target;
    GIZMOBLOWUP *blowup;
    PART *part;
    NUVEC origin;
    NUVEC direction;
    NUVEC lateral;
    NUVEC position;
    f32 range;
    f32 range_squared;
    f32 factor;
    f64 half_factor;
    i32 bolt_id;
    i32 target_mode;
    i32 angle;
    i32 player_index;
    i32 animation;
    i8 context;
    if (object->player.quick_shoot_timer > 0.0f) {
        object->player.quick_shoot_timer -= FRAMETIME;
    }
    if (BonusWinner != -1) {
        return;
    }
    context = object->player.character_context;
    if ((context != CHARACTER_CONTEXT_NONE && context != CHARACTER_CONTEXT_TURN && context != CHARACTER_CONTEXT_LOOP &&
         context != CHARACTER_CONTEXT_BARREL_ROLL) ||
        object->dead != 0) {
        return;
    }
    if (context == CHARACTER_CONTEXT_LOOP) {
        factor = 1.0f - object->player.context_timer / object->player.context_duration;
        if (factor > (f64)0.2f && factor < 0.666f) {
            return;
        }
    }
    if ((delay_pressed != 0 && object->player.quick_shoot_timer > 0.0f) ||
        (pressed == 0 && (held == 0 || !(object->player.quick_shoot_timer <= 0.0f)))) {
        return;
    }
    bolt_id = (object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) != 0 ? BoltType_FindIDByCreature(object, 0x15)
                                                                                   : BoltType_FindIDByCreature(object, 5);
    bolt = BoltType_FindByID(bolt_id, WORLD);
    target_mode = ((bolt->flags_60 >> 14) ^ 1) & 1;
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        BoltSys->shoot_direction(object, &direction);
        range = BOLT_OVERRIDE_PLAYERBOLTSPEED != 0.0f && BOLT_OVERRIDE_PLAYERBOLTDURATION != 0.0f
                    ? BOLT_OVERRIDE_PLAYERBOLTSPEED * BOLT_OVERRIDE_PLAYERBOLTDURATION
                    : bolt->speed * bolt->lifetime;
        animation = object->player.context_animation;
        object->player.context_animation = ACTION_FIRE;
        range_squared = range * range;
        BoltSys->shoot_origin(object, &origin);
        if (WORLD->area != NULL && WORLD->area == BONUS_GUNSHIP_ADATA) {
            if (object->id == id_REPUBLICGUNSHIP || object->id == id_REPUBLICGUNSHIP_GREEN) {
                player_index = -1;
                if (player2 != NULL) {
                    if (object == player) {
                        player_index = 0;
                    } else if (object == player2) {
                        player_index = 1;
                    }
                }
                if (WORLD->current_level == BONUS_GUNSHIPB_LDATA) {
                    angle = player_index == 0   ? VehicleGunshipAngleBPlayer1
                            : player_index == 1 ? VehicleGunshipAngleBPlayer2
                                                : VehicleGunshipAngleBDefault;
                } else {
                    angle = player_index == 0   ? VehicleGunshipAngleAPlayer1
                            : player_index == 1 ? VehicleGunshipAngleAPlayer2
                                                : VehicleGunshipAngleADefault;
                }
                direction.y = direction.x = 0.0f;
                direction.z = 100.0f;
                NuVecRotateX(&direction, &direction, (angle << 16) / 360);
                NuVecRotateY(&direction, &direction, object->movement_facing_angle);
                NuVecAdd(&object->player.attack_target_position, &origin, &direction);
                object->player.attack_target_velocity = v000;
                object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
            }
        } else if ((bolt->flags_60 & 0x800) == 0 && (WORLD->area == NULL || WORLD->area != BATTLEOVERCORUSCANT_ADATA)) {
            target = TargetGameObject(object, &origin, &direction, range, range_squared, 0, target_mode, 0, bolt_id);
            if (target != NULL) {
                SetObjTarget(object, target);
                if (VehicleArea != 0 && (target->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
                    NuVecRotateY(&lateral, &v001, NuAtan2D(target->velocity.x, target->velocity.z) + 0x4000);
                    factor = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
                    half_factor = factor * 0.5;
                    factor = half_factor * bolt->lifetime;
                    position.x = target->collision_position.x + target->velocity.x * factor;
                    position.y = target->collision_position.y + target->velocity.y * factor;
                    position.z = target->collision_position.z + target->velocity.z * factor;
                    NuVecSub(&position, &position, &origin);
                    NuVecNorm(&position, &position);
                    NuVecScale(&position, &position, range);
                    NuVecAdd(&object->player.attack_target_position, &origin, &position);
                }
            } else if (!GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, object, &origin, &direction, range, range_squared, target_mode,
                                                   0, bolt_id)) {
                blowup = GizmoBlowUp_Target(object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id);
                if (blowup != NULL) {
                    SetGizmoBlowUpTarget(object, blowup);
                } else {
                    part = TargetPart(object, &origin, &direction, range, range_squared, target_mode, bolt_id);
                    if (part != NULL) {
                        SetPartTarget(object, part);
                    } else if ((bolt->flags_60 & BOLT_CONVERGE) != 0) {
                        object->player.attack_target_position.x = direction.x * range + origin.x + object->velocity.x * bolt->lifetime;
                        object->player.attack_target_position.z = direction.z * range + origin.z + object->velocity.z * bolt->lifetime;
                        object->player.attack_target_position.y =
                            object->movement_mode == 4 ? direction.y * range + origin.y + object->velocity.y * bolt->lifetime : origin.y;
                        object->player.attack_target_velocity = v000;
                        object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
                    }
                }
            }
        }
        object->player.context_animation = animation;
    }
    ShootThisFrame(object, bolt_id, 3);
    object->player.quick_shoot_timer = fire_delay;
    object->player.bolt_fire_phase = object->player.bolt_fire_phase == 0;
}

static void SmartBombCode(GAMEOBJECT *object) {
    i32 old_phase;
    f32 sign;
    GAMEOBJECT *self = object; /* the timer goes through this copy: read through object, VC8 swaps the fadd operands */
    if (!Cheat_IsOn(20) || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 ||
        (object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 || InCollectList_Index(object->id, NULL, 0) == -1) {
        self->player.combo_input_timer = 0.0f;
        return;
    }
    if (self->player.combo_input_timer == 0.0f) {
        if ((object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
            self->player.combo_input_timer += FRAMETIME;
        }
        return;
    }
    if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) == 0) {
        return;
    }
    old_phase = (i32)((f64)self->player.combo_input_timer / (f64)0.2f);
    self->player.combo_input_timer += FRAMETIME;
    if (self->player.combo_input_timer >= 2.0f) {
        self->player.combo_input_timer = 0.0f;
        AddExplosion(&object->collision_position, (f32)((f64)AreaPickupScale * 7.5), 1.0f, NULL, -1,
                     EXPLOSION_HITS_CHARACTERS | EXPLOSION_KILLS | EXPLOSION_SPARES_PLAYERS);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
        sign = qrand() < 0x8000 ? -1.0f : 1.0f;
        GameCam_Judder(GameCam, (f32)((f64)sign * 1.5), 2, NULL);
        GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
        PlaySfx("Explode1", NULL);
    } else {
        PlaySfxAndSetVolume("JForceUse", NULL, (f32)((f64)self->player.combo_input_timer * 3.0 * 0.5));
        if ((i32)((f64)self->player.combo_input_timer / (f64)0.2f) != old_phase) {
            NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
        }
    }
}

void DodgemCode(GAMEOBJECT *object);

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance);

static void ShieldCode(GAMEOBJECT *object) {
    f32 target = 0.0f;
    f32 previous;
    i32 animation;
    if (object->player.shield_hitpoints > 0) {
        if (object->id == id_ZAMSSPEEDER && WORLD->area != NULL && WORLD->area == BOUNTYHUNTERPURSUIT_ADATA) {
            target = VehicleShieldTarget;
        } else {
            animation = CurrentAnim(&object->anim_packet);
            if ((object->ground_flags != 0 || object->player.ground_contact_grace_timer > 0.0f) && animation != ACTION_NONE &&
                animation != ACTION_RUN && animation != ACTION_OPEN && animation != ACTION_FALL && animation != ACTION_SLIDE &&
                object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED &&
                object->player.character_context != CHARACTER_CONTEXT_FLATTEN) {
                target = 1.0f;
            }
        }
    }
    previous = object->player.shield_scale;
    object->player.shield_scale = SeekLinearF(object->player.shield_scale, target, FRAMETIME * 5.0);
    if ((previous == 0.0f && object->player.shield_scale > 0.0f) || (previous == 1.0f && object->player.shield_scale < 1.0f)) {
        PlaySfx("DDekaShOn", &object->collision_position);
    }
}

f32 CurrentSpeed = 10.0f;
extern CHARACTER_CONTEXT_INFO *CInfo;
CHARACTER_CONTEXT_INFO PCContextInfoTable[117] = {
    {"NoContext", -1, 0x1000},
    {"Jump", -1, 0x8001000000ULL},
    {"LandJump", -1, 0x15},
    {"LandJump2", -1, 0x15},
    {"LandFlip", -1, 0x15},
    {"LandComboJump", -1, 0x15},
    {"Combo", -1, 0x100800010ULL},
    {"WeaponIn", -1, 0x1013},
    {"WeaponOut", -1, 0x1013},
    {"Force", -1, 0x222},
    {"ComboRotate", -1, 0x11},
    {"Shoot", -1, 0x11},
    {"Interface", -1, 0x33},
    {"Block", -1, 0x4000010},
    {"LandLunge", -1, 0x800011},
    {"LandSlam", -1, 0x800011},
    {"Teleport", -1, 0xc000009b3ULL},
    {"Swipe", -1, 0x800010},
    {"Tube", -1, 0x408},
    {"ForceThrow", -1, 0x12},
    {"HoverUp", -1, 0x30},
    {"Rocket", -1, 0x11},
    {"TakeHit", -1, 0x10000031},
    {"Zap", -1, 0x11},
    {"Deactivated", -1, 0x10200031},
    {"Hold", -1, 0x4000010},
    {"LandSpecial", -1, 0x15},
    {"Communicate", -1, 0x33},
    {"ForcePush", -1, 0x2},
    {"ForcePushed", -1, 0x231},
    {"ForceDeflect", -1, 0x2},
    {"Frozen", -1, 0x10b},
    {"BigJump", -1, 0x2400111},
    {"BackFlip", -1, 0x91},
    {"Recoil", -1, 0x9},
    {"ForcedBack", -1, 0x8},
    {"DropIn", -1, 0x40113},
    {"DropOut", -1, 0x40113},
    {"Dodge", -1, 0x100000092ULL},
    {"Punch", -1, 0x100010032ULL},
    {"Push", -1, 0x2030},
    {"PushSpinner", -1, 0x3010},
    {"LandCombatRoll", -1, 0xb4},
    {"Turn", -1, 0x190},
    {"Doomed", -1, 0x400110},
    {"Launch", -1, 0x0},
    {"BuildIt", -1, 0x10},
    {"ThrowDetonator", -1, 0x33},
    {"Grabbed", -1, 0x13},
    {"SpecialMoveVictim", -1, 0x80000033},
    {"Roll", -1, 0x1000000010ULL},
    {"UnRoll", -1, 0x1000000013ULL},
    {"Slide", -1, 0x40000030},
    {"BeenDragged", -1, 0x0},
    {"ZipDown", -1, 0x30},
    {"Loop", -1, 0x190},
    {"Poo", -1, 0x33},
    {"Grab", -1, 0x33},
    {"Eaten", -1, 0x60020933},
    {"BarrelRoll", -1, 0x190},
    {"BeenTakenOver", -1, 0x600209b0},
    {"GetIn", -1, 0x60400130},
    {"Flatten", -1, 0x33},
    {"Buck", -1, 0x33},
    {"Eat", -1, 0x33},
    {"Disorientate", -1, 0x100},
    {"Activate", -1, 0x200033},
    {"ZappedByFloor", -1, 0x31},
    {"Climb", -1, 0x8000000431ULL},
    {"Tightrope", -1, 0x4000080431ULL},
    {"WallShuffle", -1, 0x8000003031ULL},
    {"Grapple", -1, 0x40000430},
    {"ZipUp", -1, 0x40000430},
    {"PlaceDetonator", -1, 0x33},
    {"PickUpDetonator", -1, 0x31},
    {"PullLever", -1, 0x131},
    {"Float", -1, 0x4200000030ULL},
    {"Signal", -1, 0x4000433},
    {"Batarang", -1, 0x8000033},
    {"Hang", -1, 0xc000080430ULL},
    {"Glide", -1, 0x430},
    {"Catch", -1, 0x13},
    {"Techno", -1, 0x80000031},
    {"AttractoTarget", -1, 0x4000033},
    {"AttractoDeposit", -1, 0x33},
    {"Sonar", -1, 0x33},
    {"LedgeTerrain", -1, 0x8000080431ULL},
    {"Transform", -1, 0x33},
    {"WallJumpWait", -1, 0x2431},
    {"SuperCarry", -1, 0x33},
    {"PushObstacle", -1, 0x3010},
    {"Stunned", -1, 0x10000031},
    {"Ledge", -1, 0xe000000431ULL},
    {"Security", -1, 0x133},
    {"Ballooning", -1, 0x100010},
    {"ThrowQuick", -1, 0x33},
    {"DieAir", -1, 0x80b1},
    {"DieGround", -1, 0x80b1},
    {"PickingUpHat", -1, 0x33},
    {"Whip", -1, 0x100000033ULL},
    {"NetWait", -1, 0x23},
    {"DigIt", -1, 0x10},
    {"RoofHang", -1, 0x0},
    {"ThrowPlayeritem", -1, 0x33},
    {"Phobia", -1, 0x10},
    {"DoorTeleport", -1, 0x10},
    {"Puzzle", -1, 0x84000831},
    {"MindControl", -1, 0x84000033},
    {"GrappleBatarang", -1, 0x8000433},
    {"GrappleCatch", -1, 0x8000433},
    {"InBarrel", -1, 0x1000000030ULL},
    {"TightropeBatarang", -1, 0x4000080433ULL},
    {"TightropeCatch", -1, 0x4000080433ULL},
    {"wheelie", -1, 0x10},
    {"ZappedByFloor", -1, 0x33},
    {"RideObject", -1, 0x402000933ULL},
    {"AIScriptAnimation", -1, 0x2000932},
};
i32 getvehiclehoverheight_hothbattlehack = 0;
f32 VehicleLaunchHoverOffset = 0;
i32 ForcePush_SuperMindTrick = 0;
i32 VehicleGunshipAngleBPlayer2 = 0;

static i32 DeactivatedZapFilter(GAMEOBJECT *owner, GAMEOBJECT *target) {
    i8 context;
    u32 flags;
    if (!ZapTarget(target) || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target)) {
        return 0;
    }
    flags = target->character_data->game_character->flags_090;
    if ((flags & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_TELEPORT || context == CHARACTER_CONTEXT_ZIP_UP ||
        context == 0x68) {
        return 0;
    }
    return (flags & CHARACTER_RUNTIME_GHOST) == 0;
}

static void DeactivatedCode(GAMEOBJECT *object) {
    i32 controlled = 0;
    i32 i;
    i32 kind;
    i32 count;
    i32 selected;
    i32 valid;
    f32 duration;
    f32 range;
    f32 *playing;
    GAMEOBJECT *targets[10];
    GAMEOBJECT *candidate;
    GAMEOBJECT *target;
    GAMEOBJECT *player;
    if (object->player.character_context == CHARACTER_CONTEXT_ACTIVATE) {
        if (AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        object->player.context_duration += FRAMETIME;
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_ONLY_ACTIVE_WHEN_TAKEN_OVER) != 0) {
        for (i = 0; i < 8; ++i) {
            player = Player[i];
            if (player != NULL && player->player.character_context == CHARACTER_CONTEXT_TECHNO && player->player.techno != NULL &&
                player->player.techno->controlled_object == object) {
                controlled = 1;
            }
        }
        if (controlled || object->player.takeover_source != NULL || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                ActivatePlayer(object);
            }
        } else if (object->player.character_context != CHARACTER_CONTEXT_BUCK && object->player.character_context != 0x4b) {
            if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                object->player.context_timer = 1000000000.0f;
            } else {
                DeactivatePlayer(object, 1000000000.0f, NULL);
            }
        }
    }
    if (object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED) {
        return;
    }
    playing = NULL;
    if (object->character_model->model_data_b[object->player.context_animation] != NULL) {
        playing = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (playing == NULL) {
            return;
        }
    }
    object->player.context_duration = object->player.context_duration + FRAMETIME;
    if (playing != NULL) {
        if (object->player.context_animation == ACTION_DEACTIVATE) {
            if (object->player.context_duration >= AnimDuration(object->id, 0x81, 0.0f, 0.0f, 1)) {
                if (object->character_model->model_data_b[0x41] == NULL) {
                    ActivatePlayer(object);
                    return;
                }
                object->player.context_animation = ACTION_DEACTIVATED;
                if (object->player.context_timer != 1000000000.0) {
                    object->player.context_timer -= object->player.context_duration;
                }
                object->player.context_duration = 0.0f;
            }
        } else if ((object->character_model->animation_configs[object->player.context_animation]->flags & CHARANIM_CYCLE) == 0 &&
                   object->player.context_duration >= AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 1)) {
            ActivatePlayer(object);
            return;
        }
    }
    if (object->player.context_timer != 1000000000.0 && object->player.context_duration > object->player.context_timer) {
        ActivatePlayer(object);
    } else if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) != 0) {
        SetProtocolDroidDeactivatedAction(object);
    }
    if (!(object->player.context_hover_target_y > 0.0f)) {
        return;
    }
    object->player.context_hover_target_y -= FRAMETIME;
    if (!(object->player.context_hover_target_y <= 0.0f)) {
        return;
    }
    if (object->player.action_movement_state == 2) {
        range = 3.0f;
        kind = 2;
        duration = DEACTIVATEDTIME;
    } else {
        if (!ForcePush_SuperMindTrick || object->player.action_movement_state != 1) {
            return;
        }
        range = 1.0f;
        kind = 1;
        duration = 5.0f;
    }
    range *= range;
    count = 0;
    candidate = Obj;
    for (i = 0; i < HIGHGAMEOBJECT && count < 10; ++i, ++candidate) {
        target = candidate;
        valid = 0;
        if (kind == 1) {
            valid = DeactivatedMindTrickFilter(target, object);
        } else if (kind == 2) {
            valid = DeactivatedZapFilter(object, target);
        }
        if (valid != 0 && NuVecDistSqr(&target->collision_position, &object->collision_position, NULL) < range) {
            targets[count++] = target;
        }
    }
    if (count > 1) {
        selected = qrand() / (0xffff / count + 1);
    } else if (count == 1) {
        selected = 0;
    } else {
        selected = -1;
    }
    if (selected == -1) {
        return;
    }
    target = targets[selected];
    if (DeactivatePlayer(target, duration, NULL)) {
        target->player.action_movement_state = (u8)kind;
        target->player.context_variant_flags =
            (target->player.context_variant_flags & ~0x100) | (object->player.context_variant_flags & 0x100);
        if (target->player.action_movement_state == 2) {
            PlaySfx("R2Zap", &object->collision_position);
            AddGameDebris(WORLD->game_debris_sys, ((target->player.context_variant_flags >> 8) & 1) != 0 ? 1 : 3,
                          &target->collision_position);
            GameCam_HitJudder();
        }
        target->player.context_hover_target_y = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.3f + 0.2f);
        if (target->id == id_JAWA) {
            PlaySfx("Jawa_Dizzy", &target->collision_position);
        }
    }
}

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;
f32 VehicleZamSmokeRate = 10.0f;
f32 VehicleShieldTarget = 5.0f;

void Unk_InlineUser_004db430(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    PLAYERCHARACTERCONFIG *character;
    NUVEC position;
    f32 hover;
    f32 random;
    i32 effect;
    i32 count;
    if (FreePlay != 0 && WORLD->area != NULL && WORLD->area == PODSPRINT_ADATA) {
        Move_POD(object);
        return;
    }
    KeepWeaponOut(object);
    DropInOutCode(object);
    if (object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) {
        return;
    }
    character = object->character_data->game_character;
    if ((character->flags_094 & CHARACTER_OPTION_LIFT_HOVER) == 0) {
        if (character->variant == 0x15) {
            ApplyGravity(object, NULL, FindGunshipHoverHeight(object), 8.0f, NULL);
        } else {
            if (character->hover_height > 0.0f) {
                hover = GetVehicleHoverHeight(object, NULL);
                if (hover != 0.0f || getvehiclehoverheight_hothbattlehack != 0) {
                    ApplyGravity(object, NULL, hover, 10.0f, NULL);
                    goto gravity_done;
                }
            }
            hover = object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED ? object->character_data->game_character->hover_height
                                                                                      : 0.0f;
            ApplyGravity(object, NULL, hover, 8.0f, NULL);
        }
    }
gravity_done:
    DeactivatedCode(object);
    if (object->id == id_SNOWMOB) {
        Buck_MoveCode(object, pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
    } else if (object->id == id_ZAMSSPEEDER && WORLD->current_level == BOUNTYHUNTERPURSUITE_LDATA &&
               object->current_hp < object->max_hitpoints) {
        effect = WORLD->game_debris_sys->entries[134].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(VehicleZamSmokeRate, FRAMETIME) * ((object->max_hitpoints - object->current_hp) / 2);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    character = object->character_data->game_character;
    if (character->hover_height > 0.0f && (character->flags_090 & CHARACTER_RUNTIME_HAS_NO_TURN) == 0) {
        LoopCode(object, pad->buttons_pressed & GAMEPAD_JUMP, pad->buttons_held & GAMEPAD_JUMP, pad, 1);
        TurnCode(object, 0, pad);
        DisorientateCode(object, NULL, 225.0f);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_CAN_FIRE) &&
        (object->character_data->game_character->flags_094 & CHARACTER_OPTION_NO_SHOOT) == 0) {
        if (object->id != id_STAP && object->id != id_STAP2) {
            FireCode(object, pad->buttons_pressed & GAMEPAD_ACTION, pad->buttons_held & GAMEPAD_ACTION, 0.15f, 0);
        } else if (object->character_model->model_data_b[0x16] != NULL) {
            ShootCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 0, 1);
        } else {
            FireCode(object, pad->buttons_pressed & GAMEPAD_ACTION, pad->buttons_held & GAMEPAD_ACTION, 0.25f, 1);
        }
    }
    if (WORLD->current_level == DOGFIGHTA_LDATA) {
        CatchUpCode(object, 0.01f, 2.0f, 0);
    }
    if (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_DRAG_BOMBS) {
        CableCode(object, pad->buttons_pressed & GAMEPAD_SPECIAL, 0.5f);
    }
    if (WORLD->area != NULL && (WORLD->area->flags & AREAFLAG_VEHICLE_AREA) && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) &&
        (TractorBeamEnabled || object->player.powerup_time > 0.0f)) {
        TractorBeamCode(object);
    }
    VehicleThrust(object);
    VehicleLaunch(object);
    FloatCode(object);
    TorpedoCode(object, pad->buttons_held & GAMEPAD_SPECIAL, 0.5f);
    if (object->id == id_ZAMSSPEEDER && WORLD->area != NULL && WORLD->area == BOUNTYHUNTERPURSUIT_ADATA) {
        ShieldCode(object);
    }
    SmartBombCode(object);
    AwkwardShapeCode(object, 0);
    EngineNoiseCode(object, object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED);
    if (((((object->flags_1fc_word >> 7) & 1) && object->current_hp == 1) ||
         (((object->flags_1fc_word >> 7) & 1) == 0 && object->current_hp < 2)) &&
        object->character_data->game_character->variant == CHARVARIANT_TIE &&
        (object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) == 0) {
        effect = WORLD->game_debris_sys->entries[96].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(50.0f, FRAMETIME);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    if (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAR_WHEELS) {
        if (Cheat_IsOn(7) && (pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL))) {
            GameAudio_PlaySfx(0x4b, &object->collision_position, 0, 0);
        }
        object->joint_overrides[0].rotation.x = 0.0f;
        object->joint_overrides[0].joint_index = 0;
        object->joint_overrides[0].flags = 1;
        object->joint_overrides[0].rotation.y =
            (f32)(-(f64)RotDiff(object->previous_movement_angle, object->movement_angle) * PCAtan2RadianScale / (6.0 * (f64)FRAMETIME));
        object->joint_overrides[0].rotation.z = 0.0f;
        object->joint_overrides[1] = object->joint_overrides[0];
        object->joint_overrides[1].joint_index = 1;
        object->joint_override_count = 2;
    }
    if (object->player_index == -1 && (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) &&
        object->character_model->model_data_b[0x2a] != NULL &&
        (object->character_data->game_character->flags_094 & CHARACTER_OPTION_HAS_GRAPPLE)) {
        Grapple_AddDynamic(object, 0);
    }
    if (object->id == id_DODGEM) {
        DodgemCode(object);
    }
    if (GizmoBlowupCheckProximity(WORLD, object) != 0 && VehicleSlowdownCallback != NULL) {
        VehicleSlowdownCallback(object);
    }
}
