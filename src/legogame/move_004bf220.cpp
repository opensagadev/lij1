// legogame/move_004bf220.cpp: ported from saga-pc.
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

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 Glide_Start(GAMEOBJECT *object) {
    if (LEGOCONTEXT_GLIDE != -1) {
        object->player.context_timer = 0.0f;
        object->player.character_context = CHARACTER_CONTEXT_GLIDE;
        object->player.context_duration = 0.4f;
        object->player.context_animation = ACTION_GLIDE;
        object->player.context_phase = 0;
        object->player.grapple = NULL;
        return 1;
    }
    return 0;
}

static void JetPackUp(GAMEOBJECT *object) {
    object->player.jump_variant_state = 1;
    PlayJumpSfx(object, 0);
    object->velocity.y = object->character_data->game_character->jump_speed;
    if (object->character_data->game_character->hover_fall_mode == 2 && object->player.character_context != CHARACTER_CONTEXT_WEAPON_OUT) {
        FastWeaponOut(object, 1);
    }
    object->player.jump_variant_timer = 0.0f;
}

struct GameObject_s {
    u8 pad0[0x9c8 - 0x0];
    u8 b9df; // 0x9c8
    u8 b9e0; // 0x9c9
    u8 pad9ca[0x1298 - 0x9ca];
    u8 b131c; // 0x1298
    u8 pad1299[0x15b0 - 0x1299];
};

struct JGameChar {
    u8 pad0[0x68];
    f32 jump_speed; // 0x68
};

struct JCharData {
    u8 pad0[0x24];
    JGameChar *game_character; // 0x24
};

struct JModelData {
    u8 pad0[0x124];
    void *anim124; // 0x124
};

struct JModel {
    u8 pad0[0xc];
    JModelData *model_data_b; // 0xc
};

struct JObj {
    u8 pad0[0x50];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u8 pad58[0x6c - 0x58];
    f32 velocity_y; // 0x6c
    u8 pad70[0x978 - 0x70];
    f32 f978; // 0x978
    u8 pad97c[0x980 - 0x97c];
    f32 context_timer; // 0x980
    u8 pad984[0x9ba - 0x984];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 b9df; // 0x9c8
    u8 b9e0; // 0x9c9
    u8 pad9ca[0x9cc - 0x9ca];
    u32 context_flags; // 0x9cc
    u8 pad9d0[0x1184 - 0x9d0];
    u32 p11b8; // 0x1184
    u8 pad1188[0x1298 - 0x1188];
    u8 b131c; // 0x1298
    u8 pad1299[0x15ac - 0x1299];
    u16 jump_anim; // 0x15ac
};

// from lb1 legogame/move_unk.cpp
void StartJetPackFall(GameObject_s *go, i32 fall) {
    JObj *object = (JObj *)go;
    object->context_animation = object->jump_anim;
    object->context_timer = 0.0f;
    object->context_flags &= 0xffed5fff;
    object->f978 = 0.0f;
    object->b131c = 0;
    object->character_context = 0;
    object->b9df = 0;
    object->b9e0 = 2;
    object->p11b8 = 0;
    if (fall == 0 && object->character_model->model_data_b->anim124 != 0) {
        object->context_flags &= 0xfffeffff;
        object->velocity_y = object->character_data->game_character->jump_speed;
        object->context_animation = 0x49;
        PlayJumpSfx((gameobject_s *)object, 0);
    } else {
        object->character_context = 0xff;
    }
    if (((u8 *)object->character_data->game_character)[0x1a0] == 2) {
        PlayJumpSfx((gameobject_s *)object, 1);
    }
}

void JetPackCode(GAMEOBJECT *object, i32 jump_pressed, i32 fall, i32 unused) {
    i8 context = object->player.character_context;
    if (context == CHARACTER_CONTEXT_LAND_JUMP_2 || context == CHARACTER_CONTEXT_LAND_SPECIAL ||
        (object->character_data->game_character->hover_fall_mode == 2 && context == CHARACTER_CONTEXT_LAND_JUMP)) {
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        return;
    }
    if (context == CHARACTER_CONTEXT_JUMP) {
        if (object->ground_flags == 0) {
            return;
        }
        object->player.context_timer = 0.0f;
        if (object->player.context_animation == ACTION_HOVERDOWN && object->character_model->model_data_b[0x4a] != NULL) {
            object->player.context_animation = ACTION_LAND4;
            object->player.context_timer = AnimDuration(object->id, 0x4a, 0.0f, 0.0f, 1);
            if (object->player.context_timer > 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_LAND_SPECIAL;
            }
        } else {
            object->player.context_animation = ACTION_LAND2;
            object->player.context_timer = AnimDuration(object->id, 0x0a, 0.0f, 0.0f, 1);
            if (object->player.context_timer > 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_LAND_JUMP_2;
            }
        }
        if (object->player.context_timer > 0.0f) {
            ResetAnimPacket(&object->anim_packet, -1);
        } else {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        PlayLandSfx(object, 0, 0);
        return;
    }
    if (object->player.jump_variant_state == 1) {
        if ((jump_pressed != 0 || fall != 0) && context == CHARACTER_CONTEXT_NONE) {
            StartJetPackFall(object, fall);
        }
        return;
    }
    if (context == CHARACTER_CONTEXT_HOVER_UP) {
        if (AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        object->player.context_timer -= FRAMETIME;
        if (!(object->player.context_timer <= 0.0f)) {
            return;
        }
        JetPackUp(object);
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    if (jump_pressed == 0 || (object->ground_flags == 0 && !(object->player.ground_contact_grace_timer > 0.0f)) ||
        ObjLandReady(object) == 0) {
        return;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_WEAPON_IN) {
        FastWeaponIn(object, 0);
    } else if (object->player.character_context == CHARACTER_CONTEXT_WEAPON_OUT) {
        FastWeaponOut(object, 0);
    }
    object->player.context_animation = ACTION_HOVERUP;
    object->player.context_timer = AnimDuration(object->id, 0x48, 0.0f, 0.0f, 1);
    if (object->player.context_timer <= 0.0f) {
        JetPackUp(object);
    } else {
        object->player.character_context = CHARACTER_CONTEXT_HOVER_UP;
    }
    object->player.fall_hover_height = 2000000.0f;
}

extern "C" void ComboRotateCode(GAMEOBJECT *object, i32 action_held) {
    f32 fraction;

    if (object->player.character_context != CHARACTER_CONTEXT_COMBO_ROTATE) {
        return;
    }
    object->player.context_timer += FRAMETIME;
    if (object->player.context_timer >= object->player.context_timer) {
        if (action_held != 0) {
            StartHold(object);
        } else {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        fraction = 1.0f;
    } else {
        fraction = object->player.context_timer / object->player.context_duration;
    }
    if (object->player.takeover_turn_direction == 1) {
        object->movement_angle = object->player.takeover_start_angle - (i16)(fraction * -32768.0);
    } else {
        object->movement_angle = object->player.takeover_start_angle - (i16)(fraction * 32768.0);
    }
    object->facing_angle = object->movement_facing_angle = object->movement_angle;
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

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;
