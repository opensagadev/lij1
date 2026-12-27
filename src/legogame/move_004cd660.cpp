// legogame/move_004cd660.cpp: ported from saga-pc (tools/mapping/port.py).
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

extern i16 id_DODGEM;
extern i16 id_JAWA;
extern i16 id_STAP;
extern i16 id_STAP2;
i16 id_R2Q5 = -1;
extern i16 id_ZAMSSPEEDER;
extern u8 TractorBeamEnabled;

f32 GetHoverPosY(GAMEOBJECT *object);
extern i32 VehicleGunshipAngleADefault;
extern i32 VehicleGunshipAngleAPlayer1;
extern i32 VehicleGunshipAngleAPlayer2;
extern i32 VehicleGunshipAngleBDefault;
extern i32 VehicleGunshipAngleBPlayer1;

void IsTurnRequested(GAMEOBJECT *object, u16 input_angle, i32 *turn, i32 finish_turn);

void TurnCode(GAMEOBJECT *object, i32 mode, GAMEPAD *pad);

void VehicleThrust(GAMEOBJECT *object);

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
extern AREA_DATA *PODSPRINT_ADATA;
extern AREA_DATA *BOUNTYHUNTERPURSUIT_ADATA;
AREA_DATA *GUNSHIP_ADATA = 0;
extern AREA_DATA *BATTLEOVERCORUSCANT_ADATA;
extern AREA_DATA *DEATHSTARBATTLE_ADATA;
extern AREA_DATA *ANAKINSFLIGHT_ADATA;
extern void (*VehicleSlowdownCallback)(GAMEOBJECT *);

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

static u8 disorientAxis = 7;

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

static void DodgemCode(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    NUVEC position;
    i32 i;
    i32 effect;
    i32 count;
    f32 random;
    if (object->current_hp > 1) {
        if (object->player.rider == NULL || object->player_index != -1) {
            return;
        }
        for (i = 0; i < 2; ++i) {
            other = Player[i];
            if (other != NULL && (other->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && other->player.rider != NULL &&
                (U64_PAIR(other->collision_contact_mask) & U64_PAIR(object->collision_identity_mask)) != 0 &&
                object->vehicle_hit_timer <= 0.0f) {
                ObjHitObj(other, object, 1, 1, 0, 1);
            }
        }
        return;
    }
    effect = WORLD->game_debris_sys->entries[24].effect;
    if (effect == -1) {
        return;
    }
    count = ParticlesPerSecond(5.0f, FRAMETIME);
    while (count > 0) {
        random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
        position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
        position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
        position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
        AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
        --count;
    }
}

void Disorientate(GAMEOBJECT *object, NUVEC *unused) {
    i32 elapsed_seconds = (i32)object->player.context_timer;
    NUVEC delta;
    NUVEC velocity;
    f32 speed;
    f32 ratio;
    f64 fraction;
    if ((elapsed_seconds % 2) == 0 && object->player.last_countdown_second != (f32)elapsed_seconds) {
        object->player.last_countdown_second = (f32)elapsed_seconds;
        disorientAxis = 0;
        while ((disorientAxis & 5) == 0) {
            if (NuFloatRand(&GAMERAND) < 0.5f) {
                disorientAxis |= 1;
            }
            if (NuFloatRand(&GAMERAND) < 0.5f) {
                disorientAxis |= 2;
            }
            if (NuFloatRand(&GAMERAND) < 0.5f) {
                disorientAxis |= 4;
            }
        }
    }
    if (disorientAxis & 1) {
        object->pitch_angle = SeekRot(object->pitch_angle, (u16)(object->pitch_angle + 0x4000), 3.0f);
    }
    if (disorientAxis & 2) {
        object->movement_angle = SeekRot(object->movement_angle, (u16)(object->movement_angle + 0x4000), 3.0f);
    }
    if (disorientAxis & 4) {
        object->roll_angle = SeekRot(object->roll_angle, (u16)(object->roll_angle + 0x4000), 3.0f);
    }
    speed = (f32)(75.0 / (NuVecDistSqr(&object->collision_position, &object->player.external_force, &delta) / 6.0 + 1.0));
    ratio = (f32)(((f64)delta.x + (f64)0.01f) / ((f64)delta.z + (f64)0.01f));
    fraction = 1.0 / (f64)ratio;
    velocity.x = (f32)((1.0 - fraction) * speed);
    velocity.y = 0.0f;
    velocity.z = (f32)(fraction * speed);
    if (velocity.x > 100.0f) {
        velocity.x = 100.0f;
    } else if (velocity.z > 100.0f) {
        velocity.z = 100.0f;
    }
    if ((delta.x < 0.0f && velocity.x > 0.0f) || (delta.x > 0.0f && velocity.x < 0.0f)) {
        velocity.x = -velocity.x;
    }
    if ((delta.z < 0.0f && velocity.z > 0.0f) || (delta.z > 0.0f && velocity.z < 0.0f)) {
        velocity.z = -velocity.z;
    }
    object->movement_direction = velocity;
}

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance) {
    if (target != NULL) {
        if (object->player.character_context != CHARACTER_CONTEXT_DISORIENTATE) {
            object->player.context_timer = 0.0f;
        }
        object->player.character_context = CHARACTER_CONTEXT_DISORIENTATE;
        object->player.external_force = *target;
    }
    if (object->player.character_context != CHARACTER_CONTEXT_DISORIENTATE) {
        return;
    }
    Disorientate(object, &object->player.external_force);
    object->player.context_timer += FRAMETIME;
    if (NuVecDistSqr(&object->collision_position, &object->player.external_force, NULL) > (f64)distance * 1.5 &&
        object->player.context_timer > 3.0f) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        StartTurn(object);
    }
}

void PostAnimate_ASTROMECH(GAMEOBJECT *object) {
    i32 count;
    i32 effect;
    i32 locator;
    NUVEC position;
    if (object->dead == 0 && object->player.character_context == CHARACTER_CONTEXT_JUMP && object->model_draw_result != 0 &&
        object->origin_joint_ready != 0 &&
        (object->player.jump_variant_state != 3 || (object->player.pad->buttons_held & GAMEPAD_JUMP) != 0)) {
        count = ParticlesPerFrame(object->player.jump_variant_state == 3 ? 0.25f : 1.0f, FRAMETIME);
        if (count > 0) {
            effect = object->id == id_R2Q5 ? 12 : 11;
            if (object->character_model->points_of_interest[2] != NULL) {
                AddGameDebrisRot(WORLD->game_debris_sys, effect, &object->player.locator_matrices[2].translation, count, 0x71c7,
                                 object->facing_angle);
            }
            if (object->character_model->points_of_interest[3] != NULL) {
                AddGameDebrisRot(WORLD->game_debris_sys, effect, &object->player.locator_matrices[3].translation, count, 0x8e38,
                                 object->facing_angle);
            }
        }
        PlaySfxAndSetVolume((char *)"R2Thrust", &object->collision_position, object->player.jump_variant_state == 3 ? 0.5f : 1.0f);
    } else if (object->player.character_context == CHARACTER_CONTEXT_NONE && object->player.pad->input_magnitude > 0.0f) {
        if (object->player.communicate_blend > 0.0f) {
            PlaySfx((char *)"drd_r2_mvt_water_lp", &object->upper_position);
        } else if (object->ground_flags != 0) {
            PlaySfx((char *)"R2Move", &object->collision_position);
        }
    }
    if (object->player.communicate_blend > 0.0f && object->player.communicate_blend < 1.0f) {
        effect = WORLD->game_debris_sys->entries[object->id == id_R2Q5 ? 1 : 3].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(100.0f, FRAMETIME);
            if (count > 0) {
                locator = object->character_data->game_character->thingy_locator;
                if (locator != -1) {
                    position = object->player.locator_matrices[locator].translation;
                    if (object->ground_layer == 9 && position.y < object->water_height) {
                        position.y = object->water_height;
                    }
                    AddVariableShotDebrisEffect(effect, &position, count, 0, 0);
                }
            }
        }
    }
}

void SetProtocolDroidInterfaceAction(GAMEOBJECT *object) {
    if (object->player.protocol_interface_action == 3) {
        object->player.context_animation = ACTION_INTERFACE2;
    } else if (object->player.protocol_interface_action == 2) {
        object->player.context_animation = ACTION_INTERFACE3;
    } else if (object->player.protocol_interface_action == 1) {
        object->player.context_animation = ACTION_INTERFACE4;
    }
}

i32 SetProtocolDroidFallAnim(GAMEOBJECT *object) {
    switch (object->player.saved_hitpoints) {
        case 1:
            return 76;
        case 2:
            return 75;
        case 3:
            return 40;
        default:
            return 5;
    }
}

extern "C" void PeriscodeCode(GAMEOBJECT *object) {
    f32 previous;
    f32 target;
    if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) == 0) {
        return;
    }

    previous = object->player.communicate_blend;
    target = 0.0f;
    if (object->ground_layer == 9 && object->dead == 0 && WORLD->level_objects[0x19].active != 0) {
        i32 locator = object->character_data->game_character->thingy_locator;
        if (locator != -1 && object->character_model->points_of_interest[locator] != NULL &&
            object->player.locator_matrices[locator].m31 < object->water_height) {
            f32 gap;
            if (object->roof_height == 2000000.0f || !((gap = object->roof_height - object->water_height) > 0.0f) || !(gap < 0.26f)) {
                if (object->floor_height == 2000000.0f || !((gap = (f32)(object->floor_height > object->water_height)) > 0.0f) ||
                    !(gap < 0.26f)) {
                    target = 1.0f;
                }
            }
        }
    }
    object->player.communicate_blend = SeekLinearF(object->player.communicate_blend, target, 5.0f * FRAMETIME);
    if (previous == 0.0f && object->player.communicate_blend > 0.0f) {
        PlaySfx("drd_r2_scope_up", &object->upper_position);
    } else if (previous == 1.0f && object->player.communicate_blend < 1.0f) {
        PlaySfx("drd_r2_scope_down", &object->upper_position);
    }

    if (object->player.use_cooldown > 0.0f) {
        object->player.use_cooldown -= FRAMETIME;
        if (object->player.use_cooldown <= 0.0f) {
            if (object->dead == 0) {
                PlaySfx((char *)(object->id == id_R2Q5 ? "R2Q501" : "R2D201"), &object->collision_position);
            }
            object->player.use_cooldown = qrand() * 1.5259022e-05f * 10.0f + 20.0f;
        }
    } else {
        object->player.use_cooldown = qrand() * 1.5259022e-05f * 10.0f + 20.0f;
    }
}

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

CHARACTER_CONTEXT_INFO *CInfo = &PCContextInfoTable[1];
extern CHARACTER_CONTEXT_INFO PCContextInfoTable[117];
extern i32 getvehiclehoverheight_hothbattlehack;
extern f32 VehicleLaunchHoverOffset;
extern i32 ForcePush_SuperMindTrick;
extern i32 VehicleGunshipAngleBPlayer2;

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

i32 Unk_004d00e0(void) {
    return 0;
}

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;

i32 Unk_004d6e70(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

void Move_DEFAULT(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) == 0) {
        ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
    }
}

void Move_BARMAN(GAMEOBJECT *object) {
    DropInOutCode(object);
    ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
}

extern f32 VehicleZamSmokeRate;
extern f32 VehicleShieldTarget;

void Move_VEHICLE(GAMEOBJECT *object) {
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

void Move_REPUBLICGUNSHIP(GAMEOBJECT *object) {
    GAMEPAD *pad;
    if (WORLD->area == NULL || (WORLD->area != GUNSHIP_ADATA && WORLD->area != BONUS_GUNSHIP_ADATA)) {
        Move_VEHICLE(object);
        return;
    }
    pad = object->player.pad;
    KeepWeaponOut(object);
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    ApplyGravity(object, NULL, FindGunshipHoverHeight(object), 8.0f, NULL);
    TakeHitCode(object);
    FireCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, object->player.pad->buttons_held & GAMEPAD_ACTION, 0.3f, 0);
    if ((object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_DRAG_BOMBS) != 0) {
        CableCode(object, pad->buttons_pressed & GAMEPAD_SPECIAL, 0.5f);
    }
}
