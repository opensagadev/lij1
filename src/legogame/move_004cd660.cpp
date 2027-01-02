// legogame/move_004cd660.cpp: ported from saga-pc.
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
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk009187e0[3] = {2, 3, 4};
i32 g_unk009187ec = 0;
f32 g_unk009187f0 = 0.5f;
f32 g_unk009187f4 = 8.0f;

typedef struct CHEAT_s {
    char *name;
    i16 *text_id; // the menu name
    u32 flags;
} CHEAT_s;

extern CHEAT_s g_unk009099e8[53];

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
    if (context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_TELEPORT || context == 0x68 ||
        context == CHARACTER_CONTEXT_ZIP_UP || context == 0x46 || context == 0x6b || context == 0x6c) {
        return 0;
    }
    return (flags & CHARACTER_RUNTIME_GHOST) == 0;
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
        context == 0x68 || context == CHARACTER_CONTEXT_ZIP_UP || context == CHARACTER_CONTEXT_GRAPPLE || context == 0x6b ||
        context == 0x6c || (target->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_090 & CHARACTER_RUNTIME_GHOST) != 0 || (CInfo[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_094 & CHARACTER_OPTION_IMMUNE_TO_FORCEPUSH) == 0;
}

void PlayerItems_Consume(struct JObj *object, u8 count);

static void ShootThisFrame(GAMEOBJECT *object, BOLT *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && (i8)object->player_slot != -1) {
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
        NewBuzzFrames(object->player.pad->bound_pad, 1, 0);
    } else {
        NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
    }
    object->player.quick_shoot_bolt_id = (i8)bolt_id;
    object->player.quick_shoot_flags = (u8)flags;
    object->portal_flags |= APIOBJECT_MADE_NOISE;
    if (bolt != NULL) {
        *((u8 *)object + 0x12a5) = *((u8 *)bolt + 0xf2);
    }
    if ((*(u32 *)object->character_data->game_character->flags_098 & 0x10) != 0) {
        SetWeaponIn(object);
    }
    PlayerItems_Consume((JObj *)object, 1);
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

extern i32 g_unk009c4684;
extern i32 *g_unk00acc2d8;
extern f32 g_unk009354c4;

extern i32 g_unk00933cf0;

static void BurnCode(GAMEOBJECT *object, f32 time) {
    if (object == NULL) {
        return;
    }
    if ((object->flags_ef8_word & 0x1000) == 0 && (g_unk00933cf0 == -1 || object->player.character_context != g_unk00933cf0)) {
        return;
    }
    if ((object->player.pad->runtime_flags & 8) != 0) {
        object->player.context_hover_target_y -= time * 4.0;
    } else {
        object->player.context_hover_target_y -= time;
    }
    AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[162].effect, &object->collision_position, 0x39, FRAMETIME, 0, 0,
                                      NULL);
    if (object->player.context_hover_target_y < 2.0f) {
        AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[161].effect, &object->collision_position, 0x43, FRAMETIME, 0, 0,
                                          NULL);
    }
    if (object->player.context_hover_target_y < 0.0f) {
        if (object->player.character_context == 0x1e) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        object->flags_ef8_word &= ~0x1000;
    }
}

void Unk_InlineUser_004bd7c0(GAMEOBJECT *object, f32 time) {
    BurnCode(object, time);
}

extern i16 id_GAMORREANGUARD;
void FUN_00595b80(GAMEOBJECT *object);
extern i32 g_unk00acc2cc;
struct CHARACTERMODEL_s;
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

// from lb1 legogame/move_unk.cpp
static void BeastHitCode(GAMEOBJECT *object) {
    f32 previous;
    f32 time;
    GAMEOBJECT *target;
    if (object->player.character_context != 0x38) {
        return;
    }
    previous = object->player.context_timer;
    time = object->player.context_timer + FRAMETIME;
    object->player.context_timer = time;
    if (object->player.context_duration <= time || (object->player.context_animation != 0x1f && object->player.force_target == NULL)) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    target = object->player.force_target;
    if (target == NULL || (object->player.context_variant_flags & 0x40) != 0) {
        return;
    }
    if (object->character_model->action_animations[object->player.context_animation] != NULL) {
        f32 *frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        f32 start;
        f32 end;
        if (frame == NULL) {
            return;
        }
        start = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 1);
        if (!(start >= 1.0f)) {
            return;
        }
        if (!(*frame >= start)) {
            return;
        }
        end = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 2);
        if (!(end >= 1.0f)) {
            return;
        }
        if (!(*frame <= end)) {
            return;
        }
    } else {
        f32 halfway = (f32)(object->player.context_duration * 0.5);
        if (!(previous < halfway)) {
            return;
        }
        if (!(halfway <= time)) {
            return;
        }
    }
    i32 joint = object->character_data->game_character->weapon_joints[0];
    if (*((u8 *)object + 0x258) != 0 && joint != -1 && object->character_model->points_of_interest[joint] != NULL &&
        NuVecDistSqr((NUVEC *)&object->player.locator_matrices[joint].m30, &target->collision_position, NULL) > (f64)(0.7f * 0.7f)) {
        return;
    }
    if (target->id == id_GAMORREANGUARD && object->player.context_animation == 0x1f) {
        object->player.context_variant_flags |= 0x40;
        if (target->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED && target->player.force_target != NULL) {
            target->player.force_target->player.force_target = NULL;
        }
        Player_ClearContext(target, 1);
        Player_ResetContexts((PLAYERPACKET *)target);
        target->player.character_context = 0x39;
        target->player.context_animation = 5;
        target->player.force_target = target;
        target->player.force_throw_target = NULL;
        FUN_00595b80(target);
        object->player.flags_e24 |= 2;
        return;
    }
    if ((target->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) == 0) {
        object->player.context_variant_flags |= 0x40;
        GameAudio_PlaySfx(0x5b, &target->collision_position, 0, 0);
        g_unk00acc2cc = 1;
        ObjHitObj(object, target, 2, 0, 0, 1);
        u16 angle = (u16)NuAtan2D(target->collision_position.x - object->collision_position.x,
                                  target->collision_position.z - object->collision_position.z);
        NUVEC direction;
        time = target->character_data->game_character->walk_speed;
        direction.x = NuSinApprox(angle);
        direction.z = NuCosApprox(angle);
        target->velocity.x = direction.x * time + target->velocity.x;
        target->velocity.z = time * direction.z + target->velocity.z;
    }
}

void Unk_InlineUser_004bdc70(GAMEOBJECT *object) {
    BeastHitCode(object);
}

// from lb1 legogame/move_unk.cpp
static void BeastCrushCode(GAMEOBJECT *object) {
    f32 *frame;
    f32 event;
    if (object->player.character_context != 0x3f) {
        return;
    }
    object->player.context_timer -= FRAMETIME;
    if (object->player.context_timer <= 0.0f) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        if ((object->player.context_variant_flags & 0x40) != 0) {
            return;
        }
    } else {
        frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        event = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0);
        if (!(event >= 1.0f && *frame >= event)) {
            return;
        }
    }
    if (object->player.force_target != NULL) {
        KillGameObject(object->player.force_target, 2, 0);
    }
    object->player.flags_e24 &= ~2;
    object->player.context_variant_flags |= 0x40;
}

void Unk_InlineUser_004be050(GAMEOBJECT *object) {
    BeastCrushCode(object);
}

static i32 ForcePushEligible(GAMEOBJECT *candidate, GAMEOBJECT *object, GAMEOBJECT *source) {
    PLAYERCHARACTERCONFIG *character;
    if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        candidate->dead != 0 || candidate == object || candidate == source || candidate->player_index != -1 ||
        (candidate->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(candidate) != 0 ||
        (candidate->character_data->model_flags & (CHARACTER_MODEL_DROID | CHARACTER_MODEL_VEHICLE | CHARACTER_MODEL_MINIKIT)) != 0x10) {
        return 0;
    }
    character = candidate->character_data->game_character;
    if ((character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    return ((character->flags_094 >> 11) & 1) == 0;
}

// from lb1 batman/move_unk.cpp
static void ForcePushed_MoveCode(GAMEOBJECT *object) {
    GAMEOBJECT *source;
    i32 angle;
    if (object->player.character_context != CHARACTER_CONTEXT_FORCE_PUSHED) {
        return;
    }
    source = object->player.force_target;
    if (source == NULL || source->player.character_context != CHARACTER_CONTEXT_FORCE_PUSH || (source->player.flags_e20 & 0x100) != 0 ||
        (object->player.flags_e20 & 0x80) != 0 || (object->player.flags_e20 & 0x200) != 0) {
        return;
    }
    if (object->player.action_movement_state == 4 && Cheat_IsOn((i32)&g_unk009099e8[20])) {
        if ((U64_PAIR(source->collision_identity_mask) & U64_PAIR(object->collision_contact_mask)) != 0) {
            angle = (u16)NuAtan2D(source->collision_position.x - object->collision_position.x,
                                  source->collision_position.z - object->collision_position.z);
            g_unk00acc2d8 = &angle;
            if (ObjHitObj(NULL, object, -1, 0, 0, 1) == 2) {
                NewRumble(source->player.pad->bound_pad, 0.5f, 0);
                NewBuzz(source->player.pad->bound_pad, 0.1f, 0);
                GameCam_HitJudder();
            }
        }
    } else if (g_unk009c4684 != 0) {
        GAMEOBJECT *target = Obj;
        i32 index;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, ++target) {
            if (!ForcePushEligible(target, object, source)) {
                continue;
            }
            if (target->id == id_GONKDROID && target->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                continue;
            }
            if ((U64_PAIR(target->collision_identity_mask) & U64_PAIR(object->collision_contact_mask)) == 0) {
                continue;
            }
            if (target->id == id_GONKDROID) {
                DeactivatePlayer(target, g_unk009354c4, NULL);
            } else {
                angle = (u16)NuAtan2D(target->collision_position.x - object->collision_position.x,
                                      target->collision_position.z - object->collision_position.z);
                g_unk00acc2d8 = &angle;
                if (ObjHitObj(NULL, target, -1, 0, 0, 1) != 2) {
                    continue;
                }
                if ((source->player_slot == 0 || source->player_slot == 1) && (i8)target->player_slot == -1 && Arcade != 0) {
                    Arcade_AIKilled((i8)source->player_slot);
                }
            }
            NewRumble(source->player.pad->bound_pad, 0.5f, 0);
            NewBuzz(source->player.pad->bound_pad, 0.1f, 0);
            GameCam_HitJudder();
        }
    }
}

void Unk_InlineUser_004c75f0(GAMEOBJECT *object) {
    ForcePushed_MoveCode(object);
}
struct GameObject_s;
extern "C" i32 StartupGameFlag1;
extern i16 g_unk00908a78;
i32 FUN_00413190(GameObject_s *object, i32 fallback);
GAMEOBJECT *FUN_005b14d0(GAMEOBJECT *object, NUVEC *origin, NUVEC *direction, f32 range, f32 range_squared, i32 a, i32 mode, i32 b,
                         i32 bolt_id, f32 c, i32 d, i32 e);
GIZMOBLOWUP *FUN_005c3ba0(GAMEOBJECT *object, NUVEC *origin, NUVEC *direction, f32 range, f32 range_squared, i32 mode, i32 a, i32 bolt_id,
                          i32 b);
struct Unk004cb560Obj;
struct Unk004cb560Src;
i32 FUN_004cb560(Unk004cb560Obj *object, Unk004cb560Src *source);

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
         context != CHARACTER_CONTEXT_BARREL_ROLL && context != 0x4b) ||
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
    if ((object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) != 0) {
        bolt_id = FUN_00413190((GameObject_s *)object, 0x15);
    } else if (StartupGameFlag1 != 0) {
        bolt_id = FUN_00413190((GameObject_s *)object, 5);
    } else {
        bolt_id = FUN_00413190((GameObject_s *)object, 0x2d);
    }
    bolt = BoltType_FindByID(bolt_id, WORLD);
    target_mode = (bolt->flags_60 & 0x4000) != 0 ? 0 : 1;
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
                angle = player_index == 0   ? VehicleGunshipAngleAPlayer1
                        : player_index == 1 ? VehicleGunshipAngleAPlayer2
                                            : VehicleGunshipAngleADefault;
                direction.y = direction.x = 0.0f;
                direction.z = 100.0f;
                NuVecRotateX(&direction, &direction, (angle << 16) / 360);
                NuVecRotateY(&direction, &direction, object->movement_facing_angle);
                NuVecAdd(&object->player.attack_target_position, &origin, &direction);
                object->player.attack_target_velocity = v000;
                object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
            }
        } else if ((bolt->flags_60 & 0x800) == 0) {
            target = FUN_005b14d0(object, &origin, &direction, range, range_squared, 0, target_mode, 0, bolt_id, 0.0f, 0, 0);
            if (target != NULL && object->id != g_unk00908a78) {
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
                blowup = FUN_005c3ba0(object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id, 0);
                if (blowup != NULL) {
                    FUN_004cb560((Unk004cb560Obj *)object, (Unk004cb560Src *)blowup);
                } else {
                    part = TargetPart(object, &origin, &direction, range, range_squared, target_mode, bolt_id);
                    if (part != NULL) {
                        SetPartTarget(object, part);
                    } else if ((bolt->flags_60 & 0x400) != 0) {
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
    ShootThisFrame(object, NULL, bolt_id, 3);
    object->player.quick_shoot_timer = fire_delay;
    object->player.bolt_fire_phase = object->player.bolt_fire_phase == 0;
}

extern f32 g_unk009354c4;
struct CHARACTERMODEL_s;
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames);

// from lb1 legogame/move_unk.cpp
static void CommunicateCode(GAMEOBJECT *object, i32 pressed, i32 mode) {
    GAMEOBJECT *target;
    f32 *frame;
    f32 events[4];
    f32 elapsed;
    i32 i;
    i32 random;
    if (object->player.character_context == 0x1a) {
        frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if (mode == 0) {
            AnimListFrameArray((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, events);
            if (events[0] >= 1.0f && events[1] >= 1.0f && events[2] >= 1.0f && events[3] >= 1.0f) {
                if (*frame <= events[0]) {
                    object->player.communicate_blend = 0.0f;
                } else if (*frame < events[1]) {
                    object->player.communicate_blend = (*frame - events[0]) / (events[1] - events[0]);
                } else if (*frame < events[2]) {
                    object->player.communicate_blend = 1.0f;
                } else if (*frame < events[3]) {
                    object->player.communicate_blend = 1.0f - ((*frame - events[2]) / (events[3] - events[2]));
                } else {
                    object->player.communicate_blend = 0.0f;
                }
            }
        }
        elapsed = object->player.context_timer + FRAMETIME;
        object->player.context_timer = elapsed;
        if (elapsed >= object->player.context_duration) {
            object->player.communicate_blend = 0.0f;
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && Cheat_IsOn((i32)&g_unk009099e8[11])) {
                target = Obj;
                for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
                    if (DeactivatedZapFilter(object, target) &&
                        NuVecDistSqr(&object->collision_position, &target->collision_position, NULL) < 9.0f &&
                        DeactivatePlayer(target, g_unk009354c4, object)) {
                        PlaySfx("R2Zap", &target->collision_position);
                        AddGameDebris(WORLD->game_debris_sys, 1, &target->collision_position);
                        GameCam_HitJudder();
                        target->player.action_movement_state = 2;
                        random = qrand();
                        target->player.context_variant_flags |= 0x200;
                        target->player.context_hover_target_y = (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
                        return;
                    }
                }
            }
        }
        return;
    }
    if (pressed == 0 || object->player.character_context != CHARACTER_CONTEXT_NONE ||
        (object->character_data->game_character->flags_094 & 0x200) == 0 || object->character_model->action_animations[0x6b] == NULL) {
        return;
    }
    object->player.context_timer = 0.0f;
    object->player.character_context = 0x1a;
    object->player.context_animation = 0x6b;
    object->player.context_duration = AnimDuration(object->id, 0x6b, 0.0f, 0.0f, 1);
    if (mode != 0) {
        FastWeaponOut(object, 0);
    }
}

void Unk_InlineUser_004cc2e0(GAMEOBJECT *object, i32 pressed, i32 mode) {
    CommunicateCode(object, pressed, mode);
}

i32 FUN_005b6630(struct GameObject_s *obj_, i32 action);

// from lb1 batman/move_unk.cpp
static void BeastStartFallCode(GAMEOBJECT *object) {
    if (object->player.character_context == CHARACTER_CONTEXT_NONE && object->player.jump_variant_state == 0 && object->ground_flags != 0 &&
        object->previous_ground_flags == 0 && *(f32 *)((u8 *)object + 0x1240) <= 0.0f) {
        if ((object->player.fall_animation_timer >= (f64)0.2f || (object->player.flags_e24 & 0x1000) != 0) &&
            ((object->player.flags_e24 & 0x1000) != 0 || object->player.pad->input_magnitude == 0.0f ||
             ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 && object->character_model->action_animations[0x59] != 0))) {
            FUN_005b6630((GameObject_s *)object, -1);
        }
    }
    if (object->ground_flags != 0) {
        object->player.flags_e24 &= ~0x1000;
    }
}

void Unk_InlineUser_004cc960(GAMEOBJECT *object) {
    BeastStartFallCode(object);
}

static u8 disorientAxis = 7;

static void SmartBombCode(GAMEOBJECT *object) {
    i32 old_phase;
    f32 sign;
    GAMEOBJECT *self = object; /* the timer goes through this copy: read through object, VC8 swaps the fadd operands */
    if (!Cheat_IsOn((i32)&g_unk009099e8[21]) || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 ||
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
        GameAudio_PlaySfx(0x70, NULL, 0, 0);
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

struct Unk_GameObject54_24 {
    u8 pad0[0x50 - 0x0];
    f32 f50; // 0x50
    f32 f54;
    f32 f58;
    u8 pad5c[0x228 - 0x5c];
};

struct Unk_GameObject54 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

struct GameObject_s {
    struct GameObject_s *objptr;
    u8 pad4[0x8 - 0x4];
    f32 anim_time;
    u8 padc[0x1c - 0xc];
    f32 blend_target_time;
    u8 pad20[0x38 - 0x20];
    u8 anim_flags;
    u8 anim_blending;
    u8 pad3a[0x3e - 0x3a];
    i16 animation_index;
    u8 pad40[0x42 - 0x40];
    i16 requested_anim; // 0x42
    u8 pad44[0x50 - 0x44];
    struct Unk_GameObject50 *p50;
    struct Unk_GameObject54 *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s previous_velocity;
    nuvec_s v80;
    nuvec_s start_position;
    nuvec_s v98;
    u8 pada4[0xa8 - 0xa4];
    f32 scale;
    u8 padac[0x178 - 0xac];
    nuvec_s collision_min;
    nuvec_s collision_max;
    nuvec_s upper_position;
    nuvec_s lower_position;
    u8 pad1a8[0x1dc - 0x1a8];
    f32 radius;
    u8 pad1e0[0x1f8 - 0x1e0];
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 b1fc_0 : 1;
            u32 : 6;
            u32 player_active : 1;
            u32 : 4;
            u32 is_character : 1;
        };
    };

    u8 pad200[0x218 - 0x200];
    f32 previous_floor_height;
    f32 f21c;
    u8 pad220[0x246 - 0x220];
    u16 movement_angle;
    u8 pad248[0x24c - 0x248];
    char b24c;
    i8 b24d;
    u8 previous_ground_flags;
    u8 pad24f[0x251 - 0x24f];
    i8 surface;
    u8 pad252[0x254 - 0x252];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 b258;
    u8 object_id;
    u8 pad25a[0x364 - 0x25a];
    struct GameObject_s *nearest_opponent;
    f32 nearest_opponent_metric;
    u8 pad36c[0x8b4 - 0x36c];
    nuvec_s contact_normal;
    u8 pad8c0[0x94c - 0x8c0];
    nuvec_s external_force;
    u8 pad958[0x978 - 0x958];
    f32 jump_press_timer;
    f32 f97c;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    struct GameObject_s *force_target;
    struct GIZMOBLOWUP_s *blowup_target;
    void *p99c;
    u8 pad9a0[0x9a8 - 0x9a0];
    struct PART_s *part;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 s9d0;
    i16 s9bc;
    u8 b9be;
    u8 pad9bf[0x9c0 - 0x9bf];
    u8 input_latched;
    u8 landing_followup;
    u8 b9c2;
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char b9db;
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state;
    u8 jump_sequence;
    u8 pad9ca[0x9cb - 0x9ca];
    i8 hit_variant;

    union {
        u32 context_variant_flags;
        u8 b9cc;

        struct {
            u32 : 9;
            u32 grabbing : 1;
        };
    };

    u8 pad9d0[0xb08 - 0x9d0];
    struct PLAYERITEM_s *current_item;
    u8 padb0c[0xb40 - 0xb0c];
    nuvec_s glow_position;
    void *glow_object;
    void *glow_pending;
    f32 glow_alpha;
    f32 glow_target;
    f32 glow_recovery;
    f32 glow_radius;
    f32 glow_hold;
    i16 glow_model;
    u8 glow_kind;
    u8 glow_pending_kind;
    u8 padb6c[0xb80 - 0xb6c];
    numtx_s locator_matrices[20];
    u8 pad1080[0x10d8 - 0x1080];
    nuvec_s camera_screen_position;
    u8 pad10e4[0x1114 - 0x10e4];
    struct Unk_GameObject112c *p112c;
    u8 pad1118[0x1120 - 0x1118];
    struct PART_s *incoming_part;
    u8 pad1124[0x112c - 0x1124];
    struct SUIT_s *p112c_112c;
    u8 pad1130[0x1134 - 0x1130];
    struct TORPEDOPACKET_s *torpedo;
    u8 pad1138[0x1140 - 0x1138];
    struct GameObject_s *p1140;
    u8 pad1144[0x114c - 0x1144];
    i32 i114c;
    u8 pad1150[0x1168 - 0x1150];
    struct GameObject_s *block_attacker;
    struct GameObject_s *incoming_melee;
    struct GameObject_s *incoming_special;
    struct bolt_s *incoming_bolt;
    u8 pad1178[0x1180 - 0x1178];
    struct GameObject_s *force_throw_target;
    struct GameObject_s *airborne_collision_target;
    struct GameObject_s *force_action_target;
    u8 pad118c[0x1194 - 0x118c];
    f32 airborne_input_timer;
    u8 pad1198[0x11a4 - 0x1198];
    f32 weapon_scale;
    u8 pad11a8[0x11ac - 0x11a8];
    f32 sabre_collision_radius;
    f32 delayed_turn_timer;
    f32 combo_input_timer;
    u8 pad11b8[0x11c0 - 0x11b8];
    f32 hit_cooldown[5];
    u8 pad11d4[0x11e8 - 0x11d4];
    f32 f11e8;
    u8 pad11ec[0x11fc - 0x11ec];
    f32 f123c;
    u8 pad1200[0x1228 - 0x1200];
    f32 f1228;
    u8 pad122c[0x123c - 0x122c];
    f32 f1278;
    u8 pad1240[0x1264 - 0x1240];
    i32 dynamic_light_id;
    u8 pad1268[0x1272 - 0x1268];
    u16 force_heading;
    u16 current_input_angle;
    u8 pad1276[0x1288 - 0x1276];

    union {
        u32 flags1288;

        struct {
            u32 : 7;
            u32 force_choke : 1;
            u32 force_lightning : 1;
            u32 force_take_over : 1;
            u32 force_highlight : 1;
            u32 : 9;
            u32 force_glowing : 1;
        };
    };

    u32 flags1310;
    u8 pad1290[0x1294 - 0x1290];
    u8 blocked_attack_stage;
    u8 block_latch;
    u8 pad1296[0x1297 - 0x1296];
    u8 shot_flags;
    u8 jump_variant_state;
    u8 weapon_scale_state;
    u8 sabre_flags;
    u8 pad129b[0x12a0 - 0x129b];
    u8 action_suppressed;
    u8 in_narrow_socket;
    u8 pad12a2[0x12a9 - 0x12a2];
    i8 blade_12a9;
    u8 pad12aa[0x12ae - 0x12aa];
    i8 blade;
    u8 pad12af[0x1370 - 0x12af];
    u32 flags140c;
    u32 flags1374;
    u32 flags1378;
    u32 flags1418;
    u8 pad1380[0x1384 - 0x1380];
    u8 use_action;
    u8 pad1385[0x13a4 - 0x1385];
    nuvec_s target_velocity;
    u8 pad13b0[0x14ac - 0x13b0];
    f32 f14ac;
    u8 pad14b0[0x14e4 - 0x14b0];
    u32 flags14e4;
    u8 pad14e8[0x14f8 - 0x14e8];
    i16 terrain_contact_mask;
    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u8 pad1508[0x150c - 0x1508];
    i16 character_id;
    u8 pad150e[0x1516 - 0x150e];
    i16 excluded_platform_id;
    u8 pad1518[0x151c - 0x1518];
    u8 contact_count;
    u8 pad151d[0x151f - 0x151d];
    u8 reflection_enabled;
    u8 reflection_active;
    u8 pad1521[0x1522 - 0x1521];
    u8 hitpoints;
    i8 current_hp;
    u8 pad1524[0x1570 - 0x1524];
    struct GIZFORCE_s *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object;
    u8 pad1580[0x1598 - 0x1580];
    i16 s162c; // 0x1598
    i16 s159a;
    i16 s159c;
    i16 s159e;
    i16 weapon_anim;
    i16 s15a2;
    i16 shoot_anim;
    i16 s15a6;
    i16 s15a8;
    i16 s15aa;
    u8 pad15ac[0x15b0 - 0x15ac];
};

struct Unk_GameObject50_0c {
    u8 pad0[0x2cc - 0x0];
};

struct Unk_GameObject50 {
    u8 pad0[0xc - 0x0];
    Unk_GameObject50_0c *p0c; // 0xc
    u8 pad10[0x18 - 0x10];
};

struct Unk4cfe00Info {
    char pad0[0x28];
    f32 f28;
    char pad2c[0x5a - 0x2c];
    u8 b5a;
};

static f32 JumpAnimHoldTime = 0.1f;

// from lb1 legogame/move_unk.cpp
// saga-pc JumpAnimCode
static void JumpAnimCode(GAMEOBJECT *object) {
    i32 landing = (object->player.context_variant_flags >> 16) & 1;
    if (landing) {
        i32 animation = -1;
        if (object->player.action_movement_state == 8 && object->character_model->action_animations[0xb6] != NULL) {
            animation = 0xb6;
        } else if (object->character_model->action_animations[5] != NULL) {
            animation = 5;
        }
        if (animation != -1) {
            object->anim_packet.requested_animation = animation;
            return;
        }
    }
    object->anim_packet.requested_animation = object->player.context_animation;
    if (landing || object->player.context_animation == 0x49) {
        return;
    }
    if (object->player.action_movement_state != 0 && object->player.action_movement_state != 1 &&
        object->player.action_movement_state != 6 && object->player.action_movement_state != 7 &&
        object->player.action_movement_state != 9) {
        return;
    }
    if (object->anim_packet.blending == 0 && object->anim_packet.animation_index == object->player.context_animation &&
        (object->anim_packet.flags & 1) != 0) {
        if ((JumpAnimHoldTime > 0.0f) != 0) {
            f32 old = object->player.airborne_input_timer;
            object->player.airborne_input_timer = FRAMETIME + old;
        } else {
            object->player.context_variant_flags |= 0x10000;
        }
    } else {
        object->player.airborne_input_timer = 0.0f;
    }
    if (JumpAnimHoldTime > 0.0f && object->player.airborne_input_timer >= JumpAnimHoldTime &&
        (object->player.nearby_floor_distance == 2000000.0 || object->player.nearby_floor_distance > 0.35f)) {
        object->player.context_variant_flags |= 0x10000;
    }
}

void Unk_InlineUser_004cc6b0(GAMEOBJECT *object) {
    JumpAnimCode(object);
}

// from lb1 legogame/move_unk.cpp
static void StartMoveAnim(GAMEOBJECT *object) {
    object->anim_packet.requested_animation = 5;
    if (object->player.character_context == 0x2b) {
        return;
    }
    if (object->ground_flags != 0 || object->player.ground_contact_grace_timer > 0.0f ||
        object->character_model->action_animations[5] == NULL ||
        (object->player.fall_animation_timer < (f64)0.2f && object->player.nearby_floor_distance != 2000000.0 &&
         object->player.nearby_floor_distance < 0.25f && object->velocity.y < 0.0f)) {
        if (!(object->character_data->game_character->hover_height > 0.0f) || object->ground_flags != 0 ||
            object->character_model->action_animations[5] == NULL) {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->s162c;
        }
    }
}

void Unk_InlineUser_004cc820(GAMEOBJECT *object) {
    StartMoveAnim(object);
}

i32 Unk005cfd70(char *obj);

struct Unk4cfbb0Sub {
    char pad0[0x14];
    i32 f14;
};

struct Unk4cfbb0Res {
    char pad0[0xc];
    Unk4cfbb0Sub *p;
};

struct BeastView {
    u8 gap0[0x42 - 0x0];
    i16 anim;
    u8 pad44[0x50 - 0x44];
    u8 *p50;
    u8 *p54;
    u8 pad58[0x1114 - 0x58];
    u8 *p1114;
    u8 pad1118[0x159c - 0x1118];
    u16 a159c;
    u16 a159e;
};

static __inline i32 Beast_HasAnim(i32 *table, i16 anim) {
    if (table[anim] != 0) {
        return 1;
    }
    return 0;
}

// from lb1 legogame/move_unk.cpp
static void Beast_ChooseAnim(BeastView *obj) {
    i32 *table = *(i32 **)(obj->p50 + 0xc);
    u16 a = obj->a159c;
    u16 b = obj->a159e;
    i32 has_a = Beast_HasAnim(table, a);
    i32 has_b = Beast_HasAnim(table, b);
    if (has_a && !has_b) {
        obj->anim = a;
        return;
    }
    if (!has_a) {
        if (has_b) {
            obj->anim = b;
        }
        return;
    }
    u8 *p24 = *(u8 **)(obj->p54 + 0x24);
    if (*(f32 *)(obj->p1114 + 0x28) <= (*(f32 *)(p24 + 0x58) + *(f32 *)(p24 + 0x54)) * 0.5) {
        obj->anim = a;
    } else {
        obj->anim = b;
    }
}

void FUN_0043a0b0(struct GameObject_s *object, i32 a, f32 b);
extern i16 tSELFDESTRUCT;

static void SelfDestructCode(GAMEOBJECT *object, i32 pressed) {
    if ((object->character_data->model_flags & CHARACTER_MODEL_DROID) == 0 || (object->player.flags_e24 & 0x800) != 0 ||
        !Cheat_IsOn((i32)&g_unk009099e8[33]) || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 || object->dead != 0) {
        return;
    }
    i8 context = object->player.character_context;
    if (context == 0xb || context == 0x16 || context == 0x2b || pressed == 0) {
        return;
    }
    FUN_0043a0b0((GameObject_s *)object, 1, 0.0f);
    EXPLOSION *explosion = Detonate(&object->collision_position, 0, 0.75f);
    if (explosion != NULL && Arcade != 0 && (object->player_slot == 0 || object->player_slot == 1)) {
        *(u32 *)((u8 *)explosion + 0x24) |= 0x10000;
        *(GAMEOBJECT **)((u8 *)explosion + 8) = object;
    }
    KillPlayer(object, 2, 1, 0);
    NUVEC *screen = (NUVEC *)(object->player.unknown_0804 + 0xc);
    if (screen->z > 0.0f) {
        AddFancyMessage(TTab[tSELFDESTRUCT], screen->x, screen->y, 0.25f, 1.0f, 1, 0);
    }
}

void Unk_InlineUser_004cd1b0(GAMEOBJECT *object, i32 pressed) {
    SelfDestructCode(object, pressed);
}

// from lb1 legogame/move_unk.cpp
static void FUN_004cdc90(GameObject_s *obj) {
    i32 *actions = (i32 *)(*(Unk_GameObject50 **)((u8 *)(obj) + 0x50))->p0c;
    if (actions[43] != 0) {
        obj->requested_anim = 0x2b;
    } else if (actions[5] != 0) {
        obj->requested_anim = 5;
    } else {
        obj->requested_anim = obj->s162c;
    }
}

struct Unk4cd9a0Area {
    u8 pad0[0x7c];
    u8 flags; // 0x7c, bit 0: vehicle area
};

enum { CHEAT_TRACTORBEAM = 31 };

typedef struct nupad_s {
    u8 pad0[0xa4 - 0x0];
} NUPAD;

struct Unk4cd9a0Ent {
    u8 gap0[0x1e0 - 0x0];
    i32 f12c;
    u8 pad1e4[0xa3c - 0x1e4];
    i32 fa3c;
};

struct Unk4cd9a0Sys {
    char pad0[8];
    Unk4cd9a0Ent *ent;
};

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance);

struct Unk_GameObject112c {
    nupad_s *pad; // 0x0
    u8 pad4[0x5c - 0x4];
};

// from lb1 legogame/move_unk.cpp
void TractorBeamCode(GameObject_s *object) {
    f32 range;
    f32 range_squared;
    i32 index;
    if (object == 0 || WORLD->area == 0 || (((Unk4cd9a0Area *)WORLD->area)->flags & 1) == 0) {
        return;
    }
    if ((object->flags1fc & 0x80) == 0) {
        return;
    }
    if (!Cheat_IsOn((i32)&g_unk009099e8[30]) && !(object->f1278 > 0.0f)) {
        return;
    }
    if ((object->p54->model_flags & 0x2000) == 0) {
        return;
    }
    range = object->radius * 10.0;
    range_squared = range * range;
    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        GameObject_s *candidate = (GameObject_s *)&Obj[index];
        nuvec_s direction;
        f32 distance;
        f32 collision_range;
        f32 collision_squared;
        if (candidate == 0 || (candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x1000) == 0 ||
            (candidate->p54->model_flags & 4) == 0 || (candidate->flags1418 & 0x8) != 0 || (candidate->flags140c & 0x20000000) != 0 ||
            candidate->b24c != -1 || candidate->b24d != 0) {
            continue;
        }
        distance = NuVecDistSqr(&(*(nuvec_s *)((u8 *)(candidate) + 0x80)), &(*(nuvec_s *)((u8 *)(object) + 0x80)), &direction);
        collision_range = candidate->radius + object->radius;
        collision_squared = collision_range * collision_range;
        if (distance <= collision_squared) {
            ObjHitObj(0, (GAMEOBJECT *)candidate, -1, 0, 0, 1);
            NewRumble((nupad_s *)object->p112c->pad, 0.5f, 0);
            NewBuzz((nupad_s *)object->p112c->pad, 0.1f, 0);
            continue;
        }
        if (range_squared > distance) {
            u16 z;
            u16 y;
            f32 seek_rate;
            GetRotationAngles(&direction, &z, &y);
            AddVariableShotDebrisEffectTimed1(((Unk4cd9a0Sys *)WORLD->game_debris_sys)->ent->fa3c, &object->position, 90, FRAMETIME, z, y,
                                              0);
            seek_rate = (1.0 + NuCosApprox((i32)((1.0 - distance / range_squared) * 16384.0 + 32768.0))) * 25.0;
            NuVecNeg(&direction, &direction);
            NuVecAdd(&direction, &direction, &object->velocity);
            SeekVec(&candidate->velocity, &candidate->velocity, &direction, seek_rate);
            direction.x = 1.0e9f;
            direction.y = 1.0e9f;
            direction.z = 1.0e9f;
            ((void (*)(GameObject_s *obj, u32 *pos, f32 range))DisorientateCode)(candidate, (u32 *)&direction.x, range);
        }
    }
    PlaySfx("env_tractorbeam_lp", &(*(nuvec_s *)((u8 *)(object) + 0x80)));
}

i32 UseFallAnim(GameObject_s *obj);
void FUN_0041b9f0(GameObject_s *obj);

// from lb1 legogame/move_unk.cpp
void Animate_BEAST(GameObject_s *obj) {
    u64 flags = CInfo[obj->b9db].flags;
    Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
    if ((flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else if (obj->requested_anim != 5) {
            if (((*(Unk4cfe00Info **)((char *)obj + 0x1114))->b5a & 2) == 0 && info->f28 > 0.0f) {
                Beast_ChooseAnim((BeastView *)obj);
                if (obj->requested_anim == 0 && (obj->flags1310 & 2) != 0) {
                    obj->requested_anim = 0x40;
                }
            }
        }
        if (obj->requested_anim == 5 && (*(Unk4cfbb0Res **)((char *)obj + 0x50))->p->f14 == 0) {
            obj->requested_anim = obj->s162c;
        }
    }
    FUN_0041b9f0(obj);
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c) != 0)) {
        obj->f123c += FRAMETIME;
    } else {
        obj->f123c = 0.0f;
    }
}

void Unk_InlineUser_004cdc90(GameObject_s *obj) {
    FUN_004cdc90(obj);
}

static void ChooseMoveAnim(GameObject_s *obj, f32 magnitude, i32 can_tiptoe) {
    if (can_tiptoe != 0 && magnitude <= (obj->p54->p24->f54 + obj->p54->p24->f50) * 0.5) {
        obj->requested_anim = obj->s159a;
    } else if (magnitude <= (obj->p54->p24->f58 + obj->p54->p24->f54) * 0.5) {
        obj->requested_anim = obj->s159c;
    } else {
        obj->requested_anim = obj->s159e;
    }
    if (obj->p112c_112c != NULL && (*((u8 *)obj->p112c_112c + 0xc) & 0x40) != 0 && (obj->b9db != 0x43 || *((u8 *)obj + 0x9c6) != 5)) {
        if (obj->requested_anim == obj->s159a && ((i32 *)obj->p50->p0c)[199] != 0) {
            obj->requested_anim = 199;
        } else if (obj->requested_anim == obj->s159c && ((i32 *)obj->p50->p0c)[200] != 0) {
            obj->requested_anim = 200;
        } else if (obj->requested_anim == obj->s159e && ((i32 *)obj->p50->p0c)[201] != 0) {
            obj->requested_anim = 201;
        }
    }
    for (i32 i = 0; ((i32 *)obj->p50->p0c)[obj->requested_anim] == 0 && i < 3; i++) {
        if (obj->requested_anim == obj->s159a) {
            obj->requested_anim = obj->s159c;
        } else if (obj->requested_anim == obj->s159c) {
            obj->requested_anim = obj->s159e;
        } else if (obj->requested_anim == obj->s159e) {
            obj->requested_anim = obj->s159c;
        }
    }
}

struct MvAnim004cab90 {
    char pad0[0x39];
    u8 b39;
    char pad3a[0x40 - 0x3a];
    i16 cur40;
    i16 req42;
    char pad44[0x1218 - 0x44];
    f32 f1218;
    f32 f121c;
    char pad1220[0x1300 - 0x1220];
    i16 s1300;
    i16 s1302;
};

void Unk_004cab90(MvAnim004cab90 *o);
void FUN_0041e930(GameObject_s *obj);

void Animate_BEAST(GameObject_s *obj);

// from lb1 legogame/move_unk.cpp
void Animate_CANNON(GameObject_s *obj) {
    if ((CInfo[obj->b9db].flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
    } else {
        obj->requested_anim = obj->s162c;
    }
}

// from lb1 legogame/move_unk.cpp
void Animate_DEFAULT(GameObject_s *obj) {
    obj->requested_anim = obj->s162c;
}

i32 UseFallAnim(GameObject_s *obj);
extern i32 (*g_unk00ac94c4)(char *, i32);
extern i32 (*g_unk00939a14)(void *);
void FUN_0041b9f0(GameObject_s *obj);
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);
extern i16 id_YODA_GHOST;
extern i16 g_unk009087ac;
extern i16 g_unk009087b0;

// from lb1 legogame/move_unk.cpp
static void AnimationWeaponEffect(GameObject_s *object) {
    if (*(i16 *)((u8 *)object + 0x150c) == g_unk009087ac || !(object->weapon_scale > 0.0f)) {
        return;
    }
    i32 sound;
    if (*(i16 *)((u8 *)object + 0x150c) == g_unk009087b0) {
        sound = GetSfxId("Grv_GuardWeaponLp");
    } else if ((object->p54->model_flags & 4) != 0) {
        sound = GetSfxId("SaberLoopB");
    } else {
        sound = GetSfxId("SaberLoopJ");
    }
    PlaySfxByIdAndSetVolume(sound, &object->v80, object->weapon_scale);
}

// from lb1 batman/move_unk.cpp
void Animate_JEDI(GameObject_s *object) {
    if ((object->flags1288 & 0x2000000) != 0) {
        if (((object->flags1288 & 0x40000) != 0 || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[39] != 0) {
            object->requested_anim = 0x27;
        } else {
            object->requested_anim = 0xb;
        }
    } else if ((CInfo[object->b9db].flags & 0x10) != 0) {
        object->requested_anim = object->s9d0;
    } else {
        StartMoveAnim((GAMEOBJECT *)object);
        if (object->b9db == 0) {
            JumpAnimCode((GAMEOBJECT *)object);
        } else if (UseFallAnim(object) != 0) {
            object->requested_anim = 5;
        } else if (object->b9db == 0x1b && (object->flags1288 & 0x80) == 0 && (object->flags1288 & 0x500) == 0) {
            object->requested_anim = ((i32 *)object->p50->p0c)[39] != 0 ? 39 : 11;
        } else if (object->b9db == 0x1b || object->b9db == 0x1d || object->b9db == 0x12 || object->b9db == 8) {
            if (((object->flags1288 & 0x40000) != 0 || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[39] != 0) {
                object->requested_anim = 0x27;
            } else {
                object->requested_anim = 0xb;
            }
        } else if (object->requested_anim != 5) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)object + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                if (g_unk00939a14(object) != 0 && ((i32 *)object->p50->p0c)[231] != 0) {
                    object->requested_anim = 0xe7;
                } else if (*(i16 *)((u8 *)object + 0x150c) == id_YODA || *(i16 *)((u8 *)object + 0x150c) == id_YODA_GHOST) {
                    object->requested_anim =
                        (object->weapon_scale == 1.0f || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[63] != 0 ? 0x3f : 4;
                } else {
                    ChooseMoveAnim(object, (*(Unk4cfe00Info **)((char *)object + 0x1114))->f28,
                                   (*(u32 *)((u8 *)object->p54->p24 + 0xf0) & 8) == 0);
                }
            } else if (((object->flags1288 & 0x40000) != 0 || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[25] != 0) {
                object->requested_anim = 0x19;
            }
        }
        if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0)) {
            switch (object->requested_anim) {
                case 1:
                    object->requested_anim = 0x75;
                    break;
                case 4:
                    object->requested_anim = 0x71;
                    break;
                case 0:
                    object->requested_anim = 0x72;
                    break;
                case 3:
                    object->requested_anim = 0x73;
                    break;
                case 5:
                    object->requested_anim = 0x74;
                    break;
            }
        }
    }
    FUN_0041b9f0(object);
    u16 anim = object->requested_anim;
    if (anim == 5 || ((object->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
        object->f123c += FRAMETIME;
    } else {
        object->f123c = 0.0f;
    }
    AnimationWeaponEffect(object);
}

i32 UseFallAnim(GameObject_s *obj);
void FUN_0041b9f0(GameObject_s *obj);

void Animate_Unk004cf250(GameObject_s *obj) {
    if ((CInfo[obj->b9db].flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
    } else if (*(nuvec_s **)((char *)obj + 0x132c) != NULL) {
        FUN_004cdc90(obj);
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (obj->b9db == 0) {
            if ((*(Unk4cfe00Info **)((char *)obj + 0x1114))->f28 > 0.0f) {
                obj->requested_anim = 0x25;
            } else {
                obj->requested_anim = 0x24;
            }
        } else if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else if (obj->requested_anim != 5) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                obj->requested_anim = obj->s159c;
            }
        }
    }
    FUN_0041b9f0(obj);
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
        obj->f123c += FRAMETIME;
    } else {
        obj->f123c = 0.0f;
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

void SetProtocolDroidDeactivatedAction(GAMEOBJECT *object) {
    if (object->player.protocol_interface_action == 3) {
        object->player.context_animation = 0x42;
    } else if (object->player.protocol_interface_action == 2) {
        object->player.context_animation = 0x43;
    } else if (object->player.protocol_interface_action == 1) {
        object->player.context_animation = 0x44;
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

i32 UseFallAnim(GameObject_s *obj);
void FUN_0041b9f0(GameObject_s *obj);

void Animate_Unk004cf7f0(GameObject_s *obj) {
    i32 falling = 0;
    if ((CInfo[obj->b9db].flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
    } else if (*(nuvec_s **)((char *)obj + 0x132c) != NULL) {
        obj->requested_anim = SetProtocolDroidFallAnim((GAMEOBJECT *)obj);
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (obj->requested_anim == 5) {
            obj->requested_anim = SetProtocolDroidFallAnim((GAMEOBJECT *)obj);
            falling = 1;
        } else {
            switch (((GAMEOBJECT *)obj)->player.protocol_interface_action) {
                case 1:
                    obj->requested_anim = 8;
                    break;
                case 2:
                    obj->requested_anim = 0x14;
                    break;
                case 3:
                    obj->requested_anim = 0xf;
                    break;
                default:
                    obj->requested_anim = 1;
                    break;
            }
        }
        if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else if (falling == 0) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                switch (((GAMEOBJECT *)obj)->player.protocol_interface_action) {
                    case 1:
                        obj->requested_anim = 0x1d;
                        break;
                    case 2:
                        obj->requested_anim = 0x17;
                        break;
                    case 3:
                        obj->requested_anim = 3;
                        break;
                    default:
                        obj->requested_anim = obj->s159c;
                        break;
                }
            }
        }
    }
    if (obj->requested_anim == 5) {
        obj->requested_anim = SetProtocolDroidFallAnim((GAMEOBJECT *)obj);
    }
    FUN_0041b9f0(obj);
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c) != 0)) {
        obj->f123c += FRAMETIME;
    } else {
        obj->f123c = 0.0f;
    }
}

static f32 GunshipHoverHeight = 2.0f;
static f32 GunshipHoverOffset = 0.8f;

extern "C" f32 FindGunshipHoverHeight(GAMEOBJECT *object) {
    f32 height = GunshipHoverHeight;
    if ((i8)object->player_slot < 2 && Player[0] != NULL && (Player[0]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
        Player[1] != NULL && (Player[1]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        if (object == Player[0]) {
            height += GunshipHoverOffset;
        } else {
            height -= GunshipHoverOffset;
        }
    }
    return height;
}

i32 UseFallAnim(GameObject_s *obj);

void Animate_Unk004cfa40(GameObject_s *obj) {
    Unk4cfe00Info *info;
    if ((CInfo[obj->b9db].flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
    } else if (*(nuvec_s **)((char *)obj + 0x132c) != NULL) {
        FUN_004cdc90(obj);
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else {
            info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                ChooseMoveAnim(obj, info->f28, (*(u32 *)((u8 *)obj->p54->p24 + 0xf0) & 8) == 0);
            }
        }
    }
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c) != 0)) {
        obj->f123c += FRAMETIME;
    } else {
        obj->f123c = 0.0f;
    }
}

void FUN_0041b9f0(GameObject_s *obj);

// from lb1 legogame/move_unk.cpp
void Animate_Unk004cfc20(GameObject_s *obj) {
    obj->requested_anim = obj->s162c;
    if (obj->b9db == 0x23) {
        obj->requested_anim = 0x2c;
    } else if (obj->b9db == 0x24) {
        obj->requested_anim = 0x2d;
    }
    FUN_0041b9f0(obj);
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

i32 Unk005cfd70(char *obj);

void Unk_004cab90(MvAnim004cab90 *o);

// from lb1 legogame/move_unk.cpp
void Animate_CRITTER(GameObject_s *obj) {
    if ((CInfo[obj->b9db].flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
        return;
    }
    if (obj->b9db == 0x1e && (*(Unk4cfbb0Res **)((char *)obj + 0x50))->p->f14 != 0) {
        obj->requested_anim = 5;
        return;
    }
    StartMoveAnim((GAMEOBJECT *)obj);
    if (Unk005cfd70((char *)obj) != 0) {
        obj->requested_anim = 5;
    } else {
        if (obj->requested_anim != 5) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                Beast_ChooseAnim((BeastView *)obj);
            }
        }
    }
}

void FUN_0041b9f0(GameObject_s *obj);

// from lb1 legogame/move_unk.cpp
void Animate_SpecialHalf(GameObject_s *obj) {
    Unk4cfe00Info *info;
    obj->requested_anim = obj->s162c;
    info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
    if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
        obj->requested_anim = *(u16 *)((char *)obj + 0x159c);
    }
    FUN_0041b9f0(obj);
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
        } else if (object->player.character_context != CHARACTER_CONTEXT_BUCK && object->player.character_context != 0x2b &&
                   object->player.character_context != 0x4b) {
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
            (target->player.context_variant_flags & ~0x200) | (object->player.context_variant_flags & 0x200);
        if (target->player.action_movement_state == 2) {
            PlaySfx("R2Zap", &object->collision_position);
            AddGameDebris(WORLD->game_debris_sys, ((target->player.context_variant_flags >> 9) & 1) != 0 ? 1 : 3,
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

f32 FUN_004b85e0(GameObject_s *obj, f32 *out);
extern i32 g_unk009c4654;

// from lb1 legogame/move_unk.cpp
void FUN_004d0ec0(GameObject_s *obj) {
    Unk_GameObject54 *character = obj->p54;
    if (character->model_flags == 0x2000) {
        u8 *data = (u8 *)character->p24;
        if ((*(u32 *)(data + 0xf8) & 0x80) == 0) {
            if (*(f32 *)(data + 0x64) > 0.0f) {
                f32 height = FUN_004b85e0((GameObject_s *)obj, 0);
                if (height != 0.0f || g_unk009c4654 != 0) {
                    ApplyGravity((gameobject_s *)obj, 0, height, 10.0f, 0);
                    return;
                }
            }
            f32 height = obj->b9db == 0x17 ? 0.0f : *(f32 *)((u8 *)obj->p54->p24 + 0x64);
            ApplyGravity((gameobject_s *)obj, 0, height, 8.0f, 0);
        }
    } else if (obj->b24d != 0 || *(f32 *)((char *)obj + 0x11cc) >= *(f32 *)((u8 *)character->p24 + 0x84) || obj->surface == 0x1a) {
        u8 *data = (u8 *)character->p24;
        if (data[0x1a0] == 2 && *(u8 *)((char *)obj + 0x1298) == 1) {
            ApplyGravity((gameobject_s *)obj, 0, *(f32 *)(data + 0x64), 8.0f, 0);
        } else {
            ApplyGravity((gameobject_s *)obj, 0, 0.0f, 8.0f, 0);
        }
    }
}

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;

i32 Unk_004d6e70(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

struct CHARACTERMODEL_s;
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

// from lb1 legogame/move_unk.cpp
extern "C" void StartQuickShoot(GAMEOBJECT *object, i32 action) {
    i32 bolt_id;
    NUVEC direction;
    f32 range;
    f32 range_squared;
    GAMEOBJECT *target;
    object->player.flags_e20 &= ~0x800;
    bolt_id = FUN_00413190((GameObject_s *)object, 0);
    BoltSys->shoot_direction(object, &direction);
    range = BoltType_FindByID(bolt_id, WORLD)->lifetime * (f64)BoltType_FindByID(bolt_id, WORLD)->speed;
    range_squared = range * range;
    target = FUN_005b14d0(object, &object->collision_position, &direction, range, range_squared, 0, 1, 0, bolt_id, 0.0f, 0, 0);
    if (target != NULL) {
        SetObjTarget(object, target);
    } else if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
               GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, object, &object->collision_position, &direction, range, range_squared, 1,
                                          0, bolt_id) == 0) {
        GIZMOBLOWUP *blowup = FUN_005c3ba0(object, &object->collision_position, &direction, range, range_squared, 1, 0, bolt_id, 0);
        if (blowup != NULL) {
            FUN_004cb560((Unk004cb560Obj *)object, (Unk004cb560Src *)blowup);
        } else {
            PART *part = TargetPart(object, &object->collision_position, &direction, range, range_squared, 1, bolt_id);
            if (part != NULL) {
                SetPartTarget(object, part);
            } else {
                target =
                    FUN_005b14d0(object, &object->collision_position, &direction, range, range_squared, 0x200, 1, 0, bolt_id, 0.0f, 0, 0);
                if (target != NULL) {
                    SetObjTarget(object, target);
                }
            }
        }
    }
    object->player.character_context = 0xa;
    object->player.context_animation = action;
    object->player.context_timer = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, action != 0x57);
    ResetAnimPacket(&object->anim_packet, -1);
    object->anim_packet.flags |= 0x10;
    ShootThisFrame(object, NULL, FUN_00413190((GameObject_s *)object, 0),
                   AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 1) > 1.0f ? 1 : 3);
    object->player.quick_shoot_timer = 0.0f;
    ++object->player.action_suppressed;
    SetWeaponOut(object);
}

#define OF5(T, off) (*(T *)(object + (off)))

struct ANIMPACKET_s {
    u8 pad0[0x48 - 0x0];
};

struct JCreature {
    u8 pad0[0xe4];
    u32 e4; // 0xe4
};

struct JModelData {
    u32 pad0[26];
    void *anim68; // 0x68
    void *anim6c; // 0x6c
    void *anim70; // 0x70
    u32 pad74[36];
    void *anim104; // 0x104
    u32 pad108[7];
    void *anim124; // 0x124
};

struct JModel {
    u32 pad0[3];
    JModelData *model_data_b; // 0xc
    u32 pad10[1];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u32 pad0[41];
    f32 idle_speed;   // 0xa4
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u32 padb4[2];
    f32 unknown_bc;    // 0xbc
    f32 jump_speed;    // 0xc0
    f32 jump_duration; // 0xc4
    u32 padc8[1];
    f32 second_jump_speed; // 0xcc
    u32 padd0[2];
    f32 velocity_seek_rate; // 0xd8
    u32 paddc[11];
    f32 turn_rate;            // 0x108
    f32 high_speed_turn_rate; // 0x10c
    f32 acceleration_time;    // 0x110
    f32 deceleration_time;    // 0x114
    u32 pad118[6];
    f32 lean_factor;        // 0x130
    f32 second_lean_factor; // 0x134
    u32 pad138[1];
    u32 flags_13c; // 0x13c
    u32 pad140[1];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    u32 flags_14c; // 0x14c
    u32 pad150[42];
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u32 pad0[1];
    u32 model_flags; // 0x4
    u32 pad8[7];
    JGameChar *game_character; // 0x24
    u32 pad28[2];
    f32 collision_radius; // 0x30
    u32 pad34[2];
    f32 model_scale; // 0x3c
};
struct JObj;

struct JNearest {
    JObj *owner; // 0x0
};

struct JTube {
    u8 pad0[0x28];
    f32 angle; // 0x28, degrees
    u8 pad2c[0x34 - 0x2c];
    f32 momentum_y; // 0x34
    u8 pad38[0x44 - 0x38];
    u8 flags; // 0x44
};

struct JPad {
    u32 pad0[1];
    u32 buttons_held; // 0x4
    u32 pad8[8];
    f32 input_magnitude; // 0x28
    u32 pad2c[4];
    f32 waggle_magnitude; // 0x3c
    u32 pad40[5];
    nuvec_s *operator_data; // 0x54
};

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
};

struct JBolt {
    u32 pad0[1];
    void *owner; // 0x4
    u32 pad8[32];
    nuvec_s position; // 0x88
    u32 pad94[6];
    nuvec_s direction; // 0xac
};

// A round zone that turns or pulls a vehicle.
struct JPull {
    nuvec_s position; // 0x00
    f32 radius;       // 0x0c
    f32 pull_scale;   // 0x10
    f32 turn_rate;    // 0x14
    u16 angle;        // 0x18
    u8 flags;         // 0x1a, bit 0: pull, bit 1: turn
};

struct JObj {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObj *force_target; // 0x9a8
    u32 blowup_target;  // 0x9ac
    u32 b9b0;           // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 pad10e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObj *takeover_source; // 0x1158
    u32 pad115c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 pad15ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

void FUN_005b5f40(char *o, i32 type, i32 sfx);
i32 FUN_005d5510(GameObject_s *object);

// from lb1 legogame/move_unk.cpp
static void StartDodge(GAMEOBJECT *object) {
    i32 previous_animation = object->player.context_animation;
    BOLT *bolt = object->player.incoming_bolt;
    NUVEC perpendicular = bolt->direction;
    f32 side;
    f32 duration;
    NuVecRotateY(&perpendicular, &perpendicular, 0x4000);
    if ((object->player.flags_e20 & 0x2000) != 0) {
        object->player.context_animation = object->player.alternate_animation == 0x26 ? 0x4f : 0x26;
    } else {
        side = (object->collision_position.x - bolt->position.x) * perpendicular.x +
               (object->collision_position.z - bolt->position.z) * perpendicular.z;
        if (side < 0.0f) {
            object->player.context_animation = 0x4f;
        } else {
            object->player.context_animation = 0x26;
        }
    }
    object->player.alternate_animation = object->player.context_animation;
    if (object->character_model->action_animations[object->player.context_animation] != 0) {
        duration = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 0);
        object->player.context_timer = duration;
        if (duration > 0.0f) {
            object->player.character_context = 0x25;
            object->player.blowup_target = 0;
            *(void **)object->player.unknown_00d4 = NULL;
            object->player.landing_followup = 0;
            ResetAnimPacket(&object->anim_packet, -1);
            if (object->player.context_animation == 0x58 && object->player.pad->input_magnitude > 0.0f) {
                object->player.force_target = 0;
            } else {
                object->player.force_target = bolt->owner;
                if (FaceOpponent(object, 0)) {
                    object->movement_angle = object->movement_facing_angle;
                    object->facing_angle = object->movement_facing_angle;
                }
            }
        }
    }
    if (object->player.character_context != 0x25) {
        object->player.context_animation = previous_animation;
    }
}

// from lb1 legogame/move_unk.cpp
static void DodgeCode(char *object, i32 action_pressed, i32 jump_pressed) {
    if (OF5(u8, 0x9c5) == 0x25) {
        if (action_pressed != 0) {
            OF5(u8, 0x9c1) = 2;
        } else if (jump_pressed != 0 && OF5(i16, 0x9ba) == 0x58) {
            OF5(u8, 0x9c1) = 1;
        }
        if (AnimPlaying((ANIMPACKET *)(object + 8), OF5(i16, 0x9ba), 1, 0) == NULL) {
            return;
        }
        f32 remaining = OF5(f32, 0x980) - FRAMETIME;
        OF5(f32, 0x980) = remaining;
        if (!(remaining <= 0.0f)) {
            return;
        }
        OF5(u8, 0x9c5) = 0xff;
        ResetAnimPacket((ANIMPACKET *)(object + 8), -1);
        OF5(f32, 0x70) = 0.0f;
        OF5(f32, 0x68) = 0.0f;
        if (FaceOpponent((gameobject_s *)object, NULL) != 0) {
            OF5(u16, 0x246) = OF5(u16, 0x5a);
            OF5(u16, 0x58) = OF5(u16, 0x5a);
        }
        if (OF5(u8, 0x9c1) == 2 && FUN_005d5510((GameObject_s *)object) != 0) {
            if (OF5(i16, 0x9ba) == 0x58 && *(f32 *)(OF5(char *, 0x1114) + 0x28) > 0.0f) {
                SetWeaponOut((gameobject_s *)object);
                ShootThisFrame((GAMEOBJECT *)object, NULL, FUN_00413190((GameObject_s *)object, 0), 3);
            } else {
                StartQuickShoot((gameobject_s *)object, OF5(i16, 0x15a4));
            }
            OF5(f32, 0x11c0) = AnimDuration(OF5(i16, 0x150c), OF5(i16, 0x9ba), 0.0f, 0.0f, 1);
            return;
        }
        if (OF5(u8, 0x9c1) == 1 && OF5(u8, 0x24d) != 0) {
            FUN_005b5f40(object, 0, -1);
        }
        return;
    }
    if ((OF5(u8, 0x1fc) & 0x80) == 0 || OF5(u8, 0x24d) == 0 ||
        (OF5(u8, 0x9c5) != 0xff && (OF5(u8, 0x9c5) != 0xa || OF5(i16, 0x9ba) == 0x57))) {
        return;
    }
    char *data = *(char **)(OF5(char *, 0x54) + 0x24);
    if (!((f64) * (f32 *)(OF5(char *, 0x1114) + 0x28) <= ((f64) * (f32 *)(data + 0x58) + *(f32 *)(data + 0x54)) * 0.5)) {
        return;
    }
    void *bolt = FindIncomingBolt((gameobject_s *)object, 1, 1);
    OF5(void *, 0x1174) = bolt;
    if (bolt != NULL && action_pressed != 0) {
        StartDodge((GAMEOBJECT *)object);
    }
}

void Unk_InlineUser_004d7ce0(char *object, i32 action_pressed, i32 jump_pressed) {
    DodgeCode(object, action_pressed, jump_pressed);
}

struct NetCharView;
i32 NetCharMatches(struct NetCharView *p, i32 v);

extern f32 g_unk00918148;
extern f32 g_unk0091814c;
struct HeadObj;
void PartRandomizeSeedsUnk(char *p);
void FUN_004c5b50(GameObject_s *obj_, i32 arg);

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};
struct Part8380 *FUN_005dbd90(void *owner, nuvec_s *position, f32 radius, u32 flags, f32 range);

// from lb1 legogame/move_unk.cpp
static void ForceDeflectCode(char *object, i32 pressed, i32 held) {
    char *assist = NULL;
    i32 waiting = NetCharMatches((NetCharView *)object, 0x1d);
    char *part;
    if (OF5(u8, 0x9c5) == 0x1d) {
        OF5(u32, 0x1288) |= 0x80000;
        OF5(f32, 0x980) += FRAMETIME;
        if (OF5(u8, 0x1fc) & 0x80) {
            NewRumble(*OF5(nupad_s **, 0x1114), (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.6f), 0);
        }
        if (OF5(char *, 0x1128) != NULL) {
            nuvec_s direction;
            nuvec_s velocity;
            *(u32 *)(OF5(char *, 0x1128) + 0x228) |= 1;
            *(u32 *)(OF5(char *, 0x1128) + 0x10c) &= ~0x4000;
            if ((f64)OF5(f32, 0x980) < (f64)0.2f) {
                *(f32 *)(OF5(char *, 0x1128) + 0x84) =
                    SeekValF(*(f32 *)(OF5(char *, 0x1128) + 0x84), g_unk00918148 * 0.5, g_unk0091814c + g_unk0091814c);
            }
            part = OF5(char *, 0x1128);
            if (*(char **)(part + 0xd4) != NULL && *(i8 *)(*(char **)(part + 0xd4) + 0x24c) == -1) {
                NuVecSub(&direction, (nuvec_s *)(*(char **)(part + 0xd4) + 0x80), (nuvec_s *)(part + 0x30));
                NuVecNorm(&direction, &direction);
            } else {
                NuVecRotateY(&direction, &v001, OF5(u16, 0x58));
            }
            NuVecScale(&velocity, &direction, g_unk00918148);
            SeekVec((nuvec_s *)(OF5(char *, 0x1128) + 0x80), (nuvec_s *)(OF5(char *, 0x1128) + 0x80), &velocity, g_unk0091814c);
            OF5(char *, 0xb50) = OF5(char *, 0x1128);
            OF5(u8, 0xb6b) = 3;
            SetHeadTarget((GAMEOBJECT *)object, (nuvec_s *)(OF5(char *, 0x1128) + 0x30), 3, 1.0f, 0.0f, 0.0f);
            if (*(void **)(OF5(char *, 0x1128) + 0x1b4) == (void *)&BobaRocket_Move) {
                *(void **)(OF5(char *, 0x1128) + 0x1b4) = NULL;
                *(void **)(OF5(char *, 0x1128) + 0x1b8) = NULL;
                *(u32 *)(OF5(char *, 0x1128) + 0x10c) &= ~0x4000;
                *(u32 *)(OF5(char *, 0x1128) + 0x10c) |= 0x80;
                PartRandomizeSeedsUnk(OF5(char *, 0x1128));
            }
        }
        if ((held != 0 || (OF5(u32, 0x1374) & 0x400) != 0) && OF5(char *, 0x1128) != NULL && (f64)OF5(f32, 0x988) >= (f64)0.2f &&
            OF5(f32, 0x980) < 1.5f) {
            f32 remaining = OF5(f32, 0x988) - FRAMETIME;
            OF5(f32, 0x988) = remaining;
            if ((f64)remaining <= (f64)0.2f) {
                OF5(f32, 0x988) = 0.2f;
            }
            return;
        }
        OF5(f32, 0x988) -= FRAMETIME;
        if (OF5(f32, 0x988) <= 0.0f) {
            FUN_004c5b50((GameObject_s *)object, 0);
        }
        return;
    }
    if (((OF5(u32, 0x1fc) >> 7) & 1) == 0 && (OF5(u32, 0x1374) & 0x400) != 0 && player != NULL) {
        assist = *(char **)((char *)player + 0x1128);
    }
    if (((OF5(u32, 0x1fc) >> 7) & 1) == 0 && assist == NULL) {
        return;
    }
    if (OF5(u8, 0x24d) == 0) {
        return;
    }
    if (OF5(i8, 0x9c5) != -1 && (((CInfoEntry *)CInfo)[OF5(i8, 0x9c5)].flags & 4) == 0 && OF5(i8, 0x9c5) != 6 && OF5(i8, 0x9c5) != 7 &&
        !NetCharMatches((NetCharView *)object, 0x1d)) {
        return;
    }
    if (waiting) {
        part = OF5(char *, 0x1128);
    } else if (assist != NULL) {
        part = assist;
    } else {
        f32 radius = OF5(f32, 0x1e0) > OF5(f32, 0x1dc) ? OF5(f32, 0x1e0) : OF5(f32, 0x1dc);
        part = (char *)FUN_005dbd90(object, (nuvec_s *)(object + 0x80), radius, 0x800au, 4.0f);
    }
    if (part == NULL) {
        return;
    }
    OF5(u32, 0x1288) |= 0x80000;
    OF5(char *, 0xb50) = part;
    OF5(u8, 0xb6b) = 3;
    SetHeadTarget((GAMEOBJECT *)object, (nuvec_s *)(part + 0x30), 3, 1.0f, 0.0f, 0.0f);
    if (pressed == 0 && assist == NULL && !waiting) {
        return;
    }
    OF5(char *, 0x1128) = part;
    *(f32 *)(part + 0xe8) = 0.0f;
    *(u32 *)(OF5(char *, 0x1128) + 0x10c) |= 0x10000;
    OF5(f32, 0x980) = 0.0f;
    OF5(f32, 0x988) = 0.3f;
    OF5(void *, 0x994) = NULL;
    OF5(void *, 0x998) = NULL;
    OF5(void *, 0x99c) = NULL;
    OF5(u8, 0x9c5) = 0x1d;
    {
        i32 mask = 1 << OF5(u8, 0x24c);
        if (*(i8 *)(OF5(char *, 0x1128) + 0x216) == -1) {
            *(i8 *)(OF5(char *, 0x1128) + 0x216) = (i8)mask;
        } else {
            *(i8 *)(OF5(char *, 0x1128) + 0x216) |= mask;
        }
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    PlaySfx("JForcePush", (nuvec_s *)(object + 0x80));
}

extern i32 g_unk00938254;
void FUN_0060e4a0(char *object, i32 flag);
void FUN_00633b50(GAMEOBJECT *object, i32 a, i32 b);
void FUN_0061cf40(WORLDINFO_s *world, GameObject_s *object);
void FUN_004c08f0(GAMEOBJECT *object, i32 a, i32 b, i32 c, i32 d, f32 e);
void FUN_004cca90(GAMEOBJECT *object);
void FUN_00632100(GameObject_s *obj);
void FUN_005dfb80(char *obj);
void FUN_00636c20(GameObject_s *obj);
i32 FUN_005c3fb0(WORLDINFO_s *world, GameObject_s *obj);

// from lb1 legogame/move_unk.cpp
extern "C" void Move_BEAST(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    KeepWeaponOut(object);
    TakeHitCode(object);
    FUN_00632100((GameObject_s *)object);
    FUN_005dfb80((char *)object);
    FUN_00636c20((GameObject_s *)object);
    ForcePushed_MoveCode(object);
    ForcedBackCode(object);
    if (g_unk00938254 != 0) {
        FUN_0060e4a0((char *)object, object->player.pad->buttons_pressed & GAMEPAD_JUMP);
    } else {
        FUN_0060e4a0((char *)object, object->player.pad->buttons_pressed & GAMEPAD_TAG);
    }
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    BeastStartFallCode(object);
    BeastCrushCode(object);
    BeastHitCode(object);
    FUN_004c08f0(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 1,
                 (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 ? 1.0f : 2.0f);
    FUN_004cca90(object);
    FUN_00633b50(object, 0, 0);
    FUN_0061cf40((WORLDINFO_s *)WORLD, (GameObject_s *)object);
    FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
}

extern i16 id_CATAPULT;
extern i16 id_BASKETCANNON;
extern i16 g_unk00908a9c;
extern i16 g_unk009c30f0;
void FUN_004d9210(GAMEOBJECT *object, i32 a, i32 b, i32 c, i32 d, i32 e);
void FUN_00633b50(GAMEOBJECT *object, i32 a, i32 b);

void Move_TURRET(GAMEOBJECT *object) {
    f32 hover;
    KeepWeaponOut(object);
    if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
        hover = 0.0f;
    } else {
        hover = object->character_data->game_character->hover_height;
    }
    ApplyGravity(object, NULL, hover, 8.0f, NULL);
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    if ((object->portal_flags & 0x20) != 0) {
        if (object->id == id_CATAPULT || object->id == id_BASKETCANNON) {
            FUN_004d9210(object, object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL), 0, 0, 0, 0);
        } else if (object->id == g_unk00908a9c) {
            g_unk009c30f0 = 0x4fa;
            FireCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, object->player.pad->buttons_held & GAMEPAD_ACTION, 0.4f,
                     1);
        }
        FireCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0.4f, 1);
    }
    FUN_00633b50(object, 0, 0);
    if (object->player.pad->input_magnitude > 0.0f) {
        if (abs(RotDiff(object->previous_movement_angle, object->movement_angle)) > FRAMETIME * 910.0) {
            if (object->id == id_CATAPULT || object->id == id_BASKETCANNON) {
                PlaySfx("fly_paddle_rotate_lp", &object->collision_position);
            } else {
                PlaySfx("R2Move", &object->collision_position);
            }
        }
    }
}

void Unk_InlineUser_004d7f40(char *object, i32 pressed, i32 held) {
    ForceDeflectCode(object, pressed, held);
}

void FUN_004be910(GameObject_s *o);
void FUN_0065cc60(char *o);
void FUN_005f9b90(char *obj);
void FUN_00631960(GameObject_s *o);

struct MoveAnimPacket {
    i32 pad[12];
};

struct MoveCharData {
    union {
        i32 anims[1]; // 0x00, indexed by animation
        char pad0[0x14];
    };

    i32 i14; // 0x14
    char pad18[0xac - 0x18];
    i32 i0ac; // 0xac
    char pad0b0[0x104 - 0xb0];
    i32 i104; // 0x104
    char pad108[0x14c - 0x108];
    i32 i14c; // 0x14c
    i32 i150; // 0x150
    char pad154[0x164 - 0x154];
    i32 i164; // 0x164
    char pad168[0x1ac - 0x168];
    i32 i1ac; // 0x1ac
    char pad1b0[0x2d8 - 0x1b0];
    i32 i2d8; // 0x2d8
    char pad2dc[0x2e4 - 0x2dc];
    i32 i2e4; // 0x2e4
};

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};

struct MoveCharConfig {
    u8 gap0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags_13c;
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144;
    u32 flags_148;
    u8 pad100[0x172 - 0x100];
    i8 aim_locator;
    u8 pad173[0x194 - 0x173];
    i8 rocket_locator;
    u8 pad195[0x196 - 0x195];
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
};

struct MoveGlowPart {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0xe0 - 0x3c];
    f32 glow_radius; // 0xe0
    char pade4[0x148 - 0xe4];
    u32 active; // 0x148
    char pad14c[0x150 - 0x14c];
    i32 special; // 0x150
};

// Local view of the player object: only the fields these functions use.
struct MoveGlow {
    nuvec_s glow_position; // +0xb58
    void *glow_object;     // +0xb64
    void *glow_pending;    // +0xb68
    f32 glow_alpha;        // +0xb6c
    f32 glow_target;       // +0xb70
    f32 glow_recovery;     // +0xb74
    f32 glow_radius;       // +0xb78
    f32 glow_hold;         // +0xb7c
    i16 glow_model;        // +0xb80
    u8 glow_kind;          // +0xb82
    u8 glow_pending_kind;  // +0xb83
};

struct MovePad {
    nupad_s *bound_pad; // 0x00
    char pad4[8 - 4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    char pad2c[0x5a - 0x2c];

    union {
        u8 runtime_flags; // 0x5a

        struct {
            u8 low_flags : 4;
            u8 forced_flag : 1;
        } bits;

        struct {
            u16 low_flags : 4;
            u16 forced_flag : 1;
        } wbits;
    };
};

struct MoveThrowAnimSet {
    char pad0[8];
    u8 object_count; // 8
    char pad9[0x24 - 9];
    void *objects; // 0x24 (entries hold the special handle at +4)
};
struct MoveObj;

struct MoveThrowForce {
    char pad0[0x28];
    MoveThrowAnimSet *anim_set; // 0x28
    char pad2c[0x38 - 0x2c];
    MoveObj *using_object; // 0x38
    char pad3c[0x74 - 0x3c];
    u8 config_flags; // 0x74
};

struct MoveObj {
    u8 gap0[0x8 - 0x0];
    MoveAnimPacket anim_packet;
    u8 anim_flags;
    u8 blending;
    u8 gap3a[0x3e - 0x3a];
    u16 animation_index;
    u8 gap40[0x42 - 0x40];
    i16 requested_animation;
    u8 gap44[0x50 - 0x44];
    MoveModel *model;
    MoveCharacter *character_data;
    u16 facing_angle;
    u16 move_angle;
    nuvec_s position;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 gap74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 gap8c[0x17c - 0x8c];
    f32 f17c;
    u8 gap180[0x188 - 0x180];
    f32 f188;
    u8 gap18c[0x194 - 0x18c];
    f32 upper_y;
    u8 gap198[0x1a0 - 0x198];
    f32 lower_y;
    u8 gap1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask;
    u64 collision_contact_mask;

    union {
        u8 flags_1f8;
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc;

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1;
            u32 mid : 4;
            u32 character : 1;
        } b1fc;
    };

    u8 gap200[0x24c - 0x200];
    i8 player_index;
    u8 ground_flags;
    u8 previous_ground_flags;
    u8 gap24f[0x254 - 0x24f];
    u8 model_draw_result;
    u8 gap255[0x257 - 0x255];
    u8 dead;
    u8 gap258[0x259 - 0x258];
    u8 object_id;
    u8 gap25a[0x8b8 - 0x25a];
    f32 contact_normal_y;
    u8 gap8bc[0x94c - 0x8bc];
    f32 external_force_x;
    f32 external_force_y;
    f32 external_force_z;
    u8 gap958[0x97c - 0x958];
    f32 context_hover_target_y;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    MoveObj *force_target;
    u8 pad998[0x9a8 - 0x998];
    MoveGlowPart *force_throw_part;
    u8 gap9ac[0x9ba - 0x9ac];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];

    union {
        u8 character_context;
        i8 context_id;
    };

    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state;
    u8 pad9c9[0x9cb - 0x9c9];
    i8 hit_variant;

    union {
        u32 context_variant_flags;

        struct {
            u32 low : 9;
            u32 b9 : 1;
        } v9e4;
    };

    u8 pad9d0[0xb40 - 0x9d0];
    MoveGlow glow;
    u8 padb6c[0x10f0 - 0xb6c];
    nuvec_s attack_target_position;
    u32 attack_target_velocity[3];
    u8 pad1108[0x1114 - 0x1108];
    MovePad *pad;
    u8 pad1118[0x1148 - 0x1118];
    MoveObj *parent_object;
    i32 parent_mode;
    u8 pad1150[0x1180 - 0x1150];
    MoveObj *force_throw_target;
    u8 pad1184[0x1188 - 0x1184];
    MoveObj *force_action_target;
    f32 ground_contact_grace_timer;
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer;
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend;
    u8 pad11a4[0x11c0 - 0x11a4];
    f32 quick_shoot_timer;
    u8 gap11c4[0x11c8 - 0x11c4];
    f32 hud_icon_timer;
    u8 gap11cc[0x11f0 - 0x11cc];
    f32 nearby_floor_distance;
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer;
    u8 pad1200[0x1240 - 0x1200];
    f32 f127c;
    u8 pad1244[0x1272 - 0x1244];
    u16 force_heading;
    u8 pad1274[0x1288 - 0x1274];

    union {
        u32 flags_e20;

        struct {
            u32 low : 7;
            u32 choke : 1;
            u32 lightning : 1;
            u32 take_over : 1;
            u32 highlight_only : 1;
            u32 mid : 9;
            u32 glowing : 1;
        } e20;
    };

    u32 flags_e24;
    u8 pad1290[0x1297 - 0x1290];
    char rocket_shot_fired;
    u8 jump_variant_state;
    u8 pad1299[0x129f - 0x1299];
    u8 bolt_fire_phase;
    u8 pad12a0[0x1370 - 0x12a0];
    u32 portal_flags;
    u32 flags_1410;
    u32 flags_ef0;
    u8 pad137c[0x13a4 - 0x137c];
    f32 target_velocity_x;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 target_velocity_z;
    u8 pad13b0[0x13c8 - 0x13b0];
    f32 facing_x;
    u8 pad13cc[0x13d0 - 0x13cc];
    f32 facing_z;
    u8 pad13d4[0x14ac - 0x13d4];
    f32 reflection_height;
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id;
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count;
    u8 pad151d[0x151e - 0x151d];
    u8 movement_mode;
    u8 reflection_enabled;
    u8 reflection_active;
    u8 pad1521[0x1522 - 0x1521];
    u8 max_hitpoints;
    i8 current_hp;
    u8 pad1524[0x1570 - 0x1524];
    MoveThrowForce *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object;
    u8 pad1580[0x1598 - 0x1580];
    u16 default_idle;
    u8 pad159a[0x159c - 0x159a];
};

void ForcePushed_MoveCode(MoveObj *object);
extern i32 g_unk00965498;
void FUN_006386f0(char *object, i32 flag);

struct PlayerPad {
    u32 pad0;
    u32 lo;
    u32 hi;
};

extern u32 g_unk0095f728;
extern u32 g_unk0095f734;
void FUN_004bf320(JObj *object);
void FUN_004317e0(GameObject_s *o, f32 dt);
void BeastStartFallCode(MoveObj *object);
void BeastCrushCode(JObj *object);
void FUN_004bfa00(GameObject_s *go);
void FUN_004c2340(GameObject_s *obj, i32 pressed, i32 held, i32 require_target, i32 suppress_combo, f32 cooldown);
extern u32 g_unk0095f72c;
void FUN_004ccf50(GameObject_s *object);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object);

struct DragWorld {
    char pad0[0x130];
    char *area;
};

void JumpCode(GameObject_s *o, i32 a, i32 b, u32 c, i32 d, i32 e, i32 f);
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);

void Move_BEAST(GameObject_s *go);

void FUN_00500590(struct FzWorld *world, GameObject_s *obj_, i32 flag, f32 radius);
extern u32 g_unk00933130;
struct BTWorld_s;
extern f32 g_unk00943454;
extern "C" int abs(int);

void Move_CANNON(GameObject_s *go);

#define OF(T, off) (*(T *)(o + (off)))
i32 PlayerItems_GetSlotValue(GameObject_s *obj_, i32 fallback);
extern i32 FireBoltCreatureDefault;
struct BoltTypeKw_s;
struct BTWorld_s;

struct MoveVehBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
    void (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                            BoltTypeKw_s *bolt); // 0x18
};

struct MoveObj;

struct MoveBolt {
    char pad0[0x10];
    f32 speed;    // 0x10
    f32 duration; // 0x14
    char pad18[0x58 - 0x18];
    u64 flags; // 0x58
};

struct MoveBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(MoveObj *object, nuvec_s *origin); // 0x14
    i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction,
                           MoveBolt *bolt); // 0x18
};

i32 FUN_004cb620(char *a, char *b);

void *FUN_005ddcd0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                   i32 bolt_id, i32 require);

struct Unk004cb750Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unk004cb750Obj {
    u8 gap0[0x10f0 - 0x0];
    u32 pos[3];
    u32 dir[3];
    u8 pad1108[0x1138 - 0x1108];
    Unk004cb750Src *area;
    u8 pad113c[0x1288 - 0x113c];
    u32 flags;
};

i32 FUN_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src);
struct Part8380 *FUN_005f80c0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                              i32 bolt_id);

struct Unk004cb7e0Obj {
    u8 gap0[0x10f0 - 0x0];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    u8 pad1108[0x1138 - 0x1108];
    void *collision_target;
    u8 pad113c[0x1288 - 0x113c];
    u32 flags;
};

struct Unk004cb7e0Src {
    char pad0[0x30];
    nuvec_s mid_position;
    char pad3c[0x80 - 0x3c];
    nuvec_s dir;
};

i32 FUN_004cb7e0(Unk004cb7e0Obj *object, Unk004cb7e0Src *target);

struct JObj;

struct CHARACTERMODEL_s {
    u8 pad0[0x8 - 0x0];
    struct CHARACTERANIM_s **animation_configs;
    void **animations;
    u8 pad10[0x14 - 0x10];
    void *points_of_interest[20];
    u8 pad64[0x6c - 0x64];
};

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

void StartQuickShoot(GameObject_s *o, i32 action);

struct JObj;

struct Unk43d5b0;
void FUN_0043d5b0(Unk43d5b0 *p);
extern i32 g_unk00aca580;
extern f32 Unk009612e4;
extern i32 g_unk009cb0e4;
u32 FUN_004bf140(GameObject_s *go, GameObject_s *owner);
i32 Unk_004bf280(GameObject_s *go, GameObject_s *owner);

struct Unk4bd420Bits {
    u32 bits0 : 9;
    u32 bit9 : 1;
    u32 bits10 : 22;
};

struct APIDEBRISSYS_s {
    u8 pad0[0x8 - 0x0];
    struct APIDEBRISENTRY_s *entries;
};

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern i16 g_unk00941770[4][8];

void FUN_004d7380(JObj *object);

void Move_DEFAULT(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) == 0) {
        ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
    }
}

extern i16 id_bat;
extern i16 id_snake;
static f32 g_unk009c4650;
static f32 g_unk009181a8 = -0.15f;
static f32 g_unk009181ac = 0.2f;
void FUN_00632100(GameObject_s *obj);
void FUN_005dfb80(char *obj);
void FUN_00636c20(GameObject_s *obj);
void FUN_005c7f00(GameObject_s *obj, WORLDINFO_s *world);
i32 FUN_005c3fb0(WORLDINFO_s *world, GameObject_s *obj);

// from lb1 batman/move_unk.cpp
extern "C" void Move_CRITTER(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
        ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    } else if (object->id == id_snake && object->ground_layer == 9) {
        g_unk009c4650 = g_unk009181a8;
        ApplyGravity(object, NULL, 0.01f, 8.0f, NULL);
    } else if (object->id == id_bat && object->ground_layer == 3) {
        g_unk009c4650 = g_unk009181ac;
        ApplyGravity(object, NULL, object->character_data->game_character->hover_height, 8.0f, NULL);
    } else {
        ApplyGravity(object, NULL, object->character_data->game_character->hover_height, 8.0f, NULL);
    }
    FUN_00632100((GameObject_s *)object);
    if (object->id != id_bat) {
        FUN_005dfb80((char *)object);
    }
    FUN_00636c20((GameObject_s *)object);
    ForcePushed_MoveCode(object);
    ForcedBackCode(object);
    FUN_005c7f00((GameObject_s *)object, (WORLDINFO_s *)WORLD);
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    BeastStartFallCode(object);
    if (object->id == id_snake) {
        if (object->snake_body == NULL) {
            CreateSnakeBody(object, 0xb);
        }
        if (object->snake_body != NULL) {
            UpdateSnakeBody(object);
        }
    }
    FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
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

extern i16 id_PROBEDROID;
extern i16 id_BATTLEDROID;
extern i16 id_SUPERBATTLEDROID;
extern i16 id_BUZZDROID;
extern i16 id_NAFFDROID1;
extern i16 id_NAFFDROID2;
extern i16 id_NAFFDROID4;
extern i16 id_MOUSEDROID;
extern LEVELDATA *g_unk009c3b00;
void FUN_005ddea0(GAMEOBJECT *object);
void FUN_005b6e90(GAMEOBJECT *object, i32 pressed, i32 held, i32 flags, i32 a, i32 b, i32 c);
void FUN_0048f2e0(WORLDINFO *world, GAMEOBJECT *object, i32 pressed);
void FUN_004bf280(GAMEOBJECT *object);
void FUN_005ddfb0(GAMEOBJECT *object);
void FUN_0042b170(GAMEOBJECT *object, i32 pressed, i32 a);
void FUN_005b8cf0(GAMEOBJECT *object);

void Move_DROID(GAMEOBJECT *object) {
    f32 fall_speed;
    i32 jump_pressed = object->player.pad->buttons_pressed & GAMEPAD_JUMP;
    i32 jump_held = object->player.pad->buttons_held & GAMEPAD_JUMP;
    i32 use_pressed = object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL);
    if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
        if (Cheat_IsOn((i32)&g_unk009099e8[33])) {
            use_pressed = object->player.pad->buttons_pressed & GAMEPAD_ACTION;
        }
        FUN_005ddea0(object);
    } else if (object->character_data->game_character->hover_fall_mode == 4 || object->id == id_PROBEDROID) {
        KeepWeaponOut(object);
    }
    DropInOutCode(object);
    if (object->id == id_BATTLEDROID) {
        fall_speed = 0.0f;
    } else {
        fall_speed = 8.0f;
    }
    ApplyGravity(object, NULL, 0.0f, fall_speed, NULL);
    if ((object->character_data->model_flags & CHARACTER_MODEL_DROID) != 0 || VehicleArea == 0) {
        TakeHitCode(object);
        FUN_00632100((GameObject_s *)object);
        if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
            FUN_00632100((GameObject_s *)object);
        }
        FUN_005dfb80((char *)object);
        FUN_00636c20((GameObject_s *)object);
        ForcePushed_MoveCode(object);
        ForcedBackCode(object);
        FUN_005c7f00((GameObject_s *)object, (WORLDINFO_s *)WORLD);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
        FUN_005b6e90(object, jump_pressed, jump_held, 4, 0, 0, -1);
        FUN_0048f2e0(WORLD, object, object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
    } else {
        FUN_004bf280(object);
        i32 jump_handled = 0;
        if (object->id == id_SUPERBATTLEDROID) {
            WeaponOutCode(object);
            WeaponInCode(object);
            FUN_005ddfb0(object);
            FUN_004d9210(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION,
                         object->player.pad->buttons_pressed & GAMEPAD_SPECIAL, 1, 0, 0);
        } else if (object->id == id_GONKDROID) {
            if (Cheat_IsOn((i32)&g_unk009099e8[9])) {
                FUN_005b6e90(object, jump_pressed, jump_held, 0x40, 0, 0, -1);
                jump_handled = 1;
            }
        } else if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) == 0 &&
                   (object->character_data->game_character->flags_094 & 0x10) == 0) {
            FUN_004d9210(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 0, 0);
        }
        if (jump_handled == 0) {
            FUN_005b6e90(object, 0, 0, 0x80, 0, 0, -1);
        }
    }
    if (object->id == id_BUZZDROID) {
        FUN_004c08f0(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 1, 0.0f);
    }
    FUN_0042b170(object, use_pressed, 0);
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    BeastStartFallCode(object);
    if ((object->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
            PeriscodeCode(object);
        } else {
            if (VehicleArea == 0) {
                BeastStartFallCode(object);
            }
            if (object->id == id_NAFFDROID1 || object->id == id_NAFFDROID2 || object->id == id_NAFFDROID4 || object->id == id_MOUSEDROID) {
                if (object->ground_flags != 0 && object->player.character_context == CHARACTER_CONTEXT_NONE &&
                    object->player.pad->input_magnitude > 0.0f) {
                    PlaySfx(object->id == id_MOUSEDROID ? (char *)"drd_mousebot_lp" : (char *)"R2Move", &object->collision_position);
                }
            } else if (object->id == id_PROBEDROID) {
                PlaySfx("Probot_EngLp", &object->collision_position);
                i32 fire_pressed = object->player.pad->buttons_pressed & GAMEPAD_ACTION;
                FireCode(object, fire_pressed, fire_pressed, 0.5f, 1);
            }
        }
    }
    if ((object->character_data->game_character->flags_094 & 0x200) != 0) {
        CommunicateCode(object, object->player.pad->buttons_pressed & GAMEPAD_SPECIAL, 0);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) != 0) {
        FUN_0048f2e0(WORLD, object, object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
        if (WORLD->current_level == g_unk009c3b00) {
            FUN_005b8cf0(object);
        }
    }
    SelfDestructCode(object, object->player.pad->buttons_pressed & GAMEPAD_SPECIAL);
    FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
}

struct Unk4d9290Cfg {
    u8 gap0[0x15c - 0x0];
    i16 f15c;
    u8 pad15e[0x1c7 - 0x15e];
    u8 f1c7;
};

struct Unk4d9290A {
    char pad0[0x18];
    i32 f18;
    char pad1[0x24 - 0x1c];
    Unk4d9290Cfg *c;
};

struct Unk4d9290 {
    u8 gap0[0x54 - 0x0];
    Unk4d9290A *a;
    u8 pad58[0x1284 - 0x58];
    u16 f1284;
    u8 pad1286[0x128c - 0x1286];
    u8 f128c;
    u8 pad128d[0x1529 - 0x128d];
    u8 f1529;
    u8 pad152a[0x152c - 0x152a];
};

void FUN_00609f50(GameObject_s *arg);

// from lb1 legogame/move_unk.cpp
void FUN_004dc920(GameObject_s *o_) {
    Unk4d9290 *o = (Unk4d9290 *)o_;
    FUN_00609f50((GameObject_s *)o);
    o->f1529 = 0;
    if (o->a->c->f15c != -1) {
        ChatterSfx((GAMEOBJECT *)o, o->a->c->f15c, (f32)o->a->c->f1c7);
    }
    if (o->a->f18 != (i32)Move_VEHICLE && o->f1284 != 0 && !(*(u32 *)&o->f128c & 0x8000)) {
        o->f1284 = 0;
    }
}

// from lb1 legogame/unk_004db840.cpp
void Unk_004dc9f0(void) {
}

f32 InverseLerpFactor(f32 a, f32 b, f32 c);
extern i16 id_ENEMYSPDBOAT;
extern i16 g_unk00908a80;
extern i16 id_TANK;
extern i16 id_JUMBOHOMINGDROID;

// from lb1 batman/move_unk.cpp
void Animate_VEHICLE(GAMEOBJECT *object) {
    f32 ratio;
    f32 max_turn;

    if ((CInfo[object->player.character_context].flags & 0x10) != 0) {
        object->anim_packet.requested_animation = object->player.context_animation;
        if (object->id == id_ENEMYSPDBOAT && (object->flags_1fc & 0x80) != 0 && object->player.pad->input_magnitude > 0.0f) {
            ratio = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z), 0.0f,
                                      object->character_data->game_character->run_speed);
            max_turn =
                (object->character_data->game_character->high_speed_turn_rate - object->character_data->game_character->turn_rate) * ratio +
                object->character_data->game_character->turn_rate;
            ratio = RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME;
            ratio = (i32)ratio;
            if (ratio < -(max_turn * 16384.0) && object->character_model->action_animations[0x26] != NULL) {
                object->anim_packet.requested_animation = 0x26;
            } else if (ratio > max_turn * 16384.0 && object->character_model->action_animations[0x4f] != NULL) {
                object->anim_packet.requested_animation = 0x4f;
            }
        }
    } else if ((object->character_data->game_character->flags_090 & 0x100000) != 0) {
        if (object->id == g_unk00908a80) {
            if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
                object->anim_packet.requested_animation = ((GameObject_s *)object)->s159c;
            } else {
                object->anim_packet.requested_animation = ((GameObject_s *)object)->s159e;
            }
            return;
        }
        object->anim_packet.requested_animation = ((GameObject_s *)object)->s159e;
        ratio = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z),
                                  object->character_data->game_character->tiptoe_speed, object->character_data->game_character->run_speed);
        max_turn =
            (object->character_data->game_character->high_speed_turn_rate - object->character_data->game_character->turn_rate) * ratio +
            object->character_data->game_character->turn_rate;
        ratio = RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME;
        ratio = (i32)ratio;
        if (ratio < -(max_turn * 16384.0) && object->character_model->action_animations[0x26] != NULL) {
            object->anim_packet.requested_animation = 0x26;
        } else if (ratio > max_turn * 16384.0 && object->character_model->action_animations[0x4f] != NULL) {
            object->anim_packet.requested_animation = 0x4f;
        }
        if (object->id == id_TANK) {
            if (object->player.pad->input_magnitude == 0.0f ||
                (object->anim_packet.requested_animation != 0x26 && object->anim_packet.requested_animation != 0x4f)) {
                object->anim_packet.requested_animation = 3;
            }
        } else if (object->id == g_unk00908a78) {
            if (object->player.takeover_source == NULL) {
                object->anim_packet.requested_animation = 1;
            } else if (object->anim_packet.requested_animation != 0x26 && object->anim_packet.requested_animation != 0x4f) {
                object->anim_packet.requested_animation = 3;
            }
        }
    } else {
        if ((object->id == id_STAP || object->id == id_STAP2 || object->id == id_JUMBOHOMINGDROID) &&
            object->player.pad->input_magnitude > 0.0f &&
            object->character_model->action_animations[((GameObject_s *)object)->s159c] != NULL) {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->s159c;
        } else {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->s162c;
        }
    }
}

extern i16 id_JABBA;
extern i16 id_PENGUIN;
extern i16 id_UMBRELLA;
extern i16 id_GLIDEPACK;
extern f32 g_unk009c2118;

// from lb1 batman/move_unk.cpp
void Animate_CHARACTER(GAMEOBJECT *object) {
    i32 index;

    if (object->id == id_JABBA && (WORLD->current_level->flags & 0x1000000) != 0) {
        object->anim_packet.requested_animation = 1;
        if (object->player.pad->input_magnitude > 0.0f &&
            object->character_model->action_animations[((GameObject_s *)object)->s159c] != NULL) {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->s159c;
        } else if (object->character_model->action_animations[0xf] != NULL && g_unk009c2118 > 0.0f) {
            object->anim_packet.requested_animation = 0xf;
        }
        return;
    }
    if ((CInfo[object->player.character_context].flags & 0x10) != 0) {
        object->anim_packet.requested_animation = object->player.context_animation;
    } else if (object->context_target_position != NULL) {
        FUN_004cdc90((GameObject_s *)object);
    } else if (object->player.character_context == 8) {
        object->anim_packet.requested_animation = 0xb;
    } else if (object->player.character_context == 0x64) {
        object->anim_packet.requested_animation = 0xe8;
    } else {
        StartMoveAnim(object);
        if (object->player.character_context == 0) {
            JumpAnimCode(object);
        } else if (UseFallAnim((GameObject_s *)object) != 0) {
            object->anim_packet.requested_animation = 5;
        } else if (object->player.character_context == -1 && object->player.jump_variant_state == 1) {
            if (object->player.pad->input_magnitude > 0.0f) {
                object->anim_packet.requested_animation = 0x25;
            } else {
                object->anim_packet.requested_animation = 0xf;
            }
        } else if (object->anim_packet.requested_animation != 5) {
            if ((object->player.pad->runtime_flags & 2) == 0 && object->player.pad->input_magnitude > 0.0f) {
                if (g_unk00939a14(object) != 0 && object->character_model->action_animations[0xe7] != NULL) {
                    object->anim_packet.requested_animation = 0xe7;
                } else if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 &&
                           object->character_data->game_character->hover_fall_mode == 1) {
                    ChooseMoveAnim((GameObject_s *)object, object->player.pad->input_magnitude, 0);
                } else {
                    ChooseMoveAnim((GameObject_s *)object, object->player.pad->input_magnitude,
                                   (object->character_data->game_character->flags_090 & 8) == 0);
                }
            }
        }
    }
    FUN_0041b9f0((GameObject_s *)object);
    i16 anim = object->anim_packet.requested_animation;
    if (anim == 5 || ((object->character_data->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
        object->player.fall_animation_timer += FRAMETIME;
    } else {
        object->player.fall_animation_timer = 0.0f;
    }
    if (object->id == id_PENGUIN) {
        index = apicharsys->playermodelids[id_UMBRELLA];
        if (index != -1) {
            if (anim == -1 || apicharsys->models[index].action_animations[anim] == NULL) {
                object->player.mini_anim_packet.requested_animation = ((GameObject_s *)object)->s162c;
            } else {
                object->player.mini_anim_packet.requested_animation = anim;
            }
            UpdateMiniAnimPacket(&apicharsys->models[index], &object->player.mini_anim_packet, FRAMETIME * 30.0, 0.0f, FRAMETIME);
        }
    } else if (object->player.suit != NULL && (object->player.suit->flags & 2) != 0) {
        index = apicharsys->playermodelids[id_GLIDEPACK];
        if (index != -1) {
            if (object->player.character_context == 0x4f) {
                object->player.mini_anim_packet.requested_animation = 0x2d;
            } else if (object->player.character_context == 0 && object->player.action_movement_state == 4) {
                object->player.mini_anim_packet.requested_animation = 0x21;
            } else {
                object->player.mini_anim_packet.requested_animation = object->player.character_context == 0xe ? 0x22 : 0x2c;
            }
            UpdateMiniAnimPacket(&apicharsys->models[index], &object->player.mini_anim_packet, FRAMETIME * 30.0, 0.0f, FRAMETIME);
        }
    }
}
