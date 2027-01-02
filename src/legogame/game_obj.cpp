// legogame/game_obj.cpp: ported from saga-pc.
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/gameanim.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct DeactivateConfig_00437b50 {
    u8 pad0[0x1a0 - 0x0];
    u8 b1a0; // 0x1a0
};

struct DeactivateCharacter_00437b50 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    DeactivateConfig_00437b50 *game_character; // 0x24
};

struct DeactivateAnimConfig_00437b50 {
    u8 pad0[0x4 - 0x0];
    u32 flags; // 0x4
};

struct DeactivateModel_00437b50 {
    u8 pad0[0x8 - 0x0];
    DeactivateAnimConfig_00437b50 **animation_configs; // 0x8
    void **animations;                                 // 0xc
};

struct DeactivatePad_00437b50 {
    struct nupad_s *pad; // 0x0
};

struct DeactivateWorld_00437b50 {
    u8 pad0[0x2bc4 - 0x0];
    struct AISYS *ai_system; // 0x2bc4
};

struct DeactivateObject_00437b50 {
    u8 pad0[0x50 - 0x0];
    DeactivateModel_00437b50 *model;         // 0x50
    DeactivateCharacter_00437b50 *character; // 0x54
    u8 pad58[0x290 - 0x58];
    u8 ai_script[4]; // 0x290
    u8 pad294[0x97c - 0x294];
    f32 f97c;          // 0x97c
    f32 context_timer; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x9ba - 0x98c];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 b9c8; // 0x9c8
    u8 pad9c9[0x1114 - 0x9c9];
    DeactivatePad_00437b50 *pad; // 0x1114
    u8 pad1118[0x1198 - 0x1118];
    f32 shield_scale; // 0x1198
    u8 pad119c[0x1598 - 0x119c];
    i16 idle_animation; // 0x1598
};

struct GameObject_s;
struct AISYS;
struct APIOBJECT;
struct AIPACKET;
struct AISCRIPTPROCESS;
struct gameobject_s;
struct PLAYERPACKET;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern "C" void Player_ClearContext(gameobject_s *object, i32 a);
extern "C" void Player_ResetContexts(PLAYERPACKET *packet);
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS *process, char *name);
extern "C" void AIScriptProcess(AISYS *system, APIOBJECT *object, AIPACKET *packet, AISCRIPTPROCESS *process, f32 time);
extern "C" void NewBuzz(nupad_s *pad, f32 time, i32 a);
void SetProtocolDroidDeactivatedAction(gameobject_s *object);
extern "C" f32 FRAMETIME;

// from lb1 batman/players_unk.cpp
i32 DeactivatePlayer(GameObject_s *object_, f32 time, GameObject_s *by_) {
    DeactivateObject_00437b50 *object = (DeactivateObject_00437b50 *)object_;
    DeactivateObject_00437b50 *by = (DeactivateObject_00437b50 *)by_;
    f32 saved;
    u8 *process;
    if (object->character_context != 0x17 || object->context_timer < time) {
        saved = object->shield_scale;
        Player_ClearContext((gameobject_s *)object, 1);
        if (object->character_context != 0x3e) {
            Player_ResetContexts((PLAYERPACKET *)object);
            object->shield_scale = saved;
            process = object->ai_script;
            object->character_context = 0x17;
            if (AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS *)process, (char *)"BeenDeactivated")) {
                AIScriptProcess(((DeactivateWorld_00437b50 *)WORLD)->ai_system, (APIOBJECT *)object, (AIPACKET *)process,
                                (AISCRIPTPROCESS *)process, FRAMETIME);
            }
            if (by != NULL && (by->character->model_flags & 0x40) != 0 && object->character->game_character->b1a0 == 1 &&
                object->model->animations[0x62] != NULL) {
                object->context_animation = 0x62;
                time = 4.0f;
            } else if (object->model->animations[0x81] != NULL && !(object->model->animation_configs[0x81]->flags & 2)) {
                object->context_animation = 0x81;
            } else if (object->model->animations[0x41] != NULL) {
                object->context_animation = 0x41;
            } else {
                object->context_animation = object->idle_animation;
            }
            if (object->character->model_flags & 0x20) {
                SetProtocolDroidDeactivatedAction((gameobject_s *)object);
            }
            object->context_timer = time;
            object->context_duration = 0.0f;
            object->b9c8 = 0;
            object->f97c = 0.0f;
            NewBuzz(object->pad->pad, 0.1f, 0);
            return 1;
        }
    }
    return 0;
}

void ActivatePlayer(GAMEOBJECT *object) {
    object->player.character_context = CHARACTER_CONTEXT_NONE;
    if (object->character_model->model_data_b[0x80] != NULL) {
        object->player.character_context = CHARACTER_CONTEXT_ACTIVATE;
        object->player.context_animation = ACTION_ACTIVATE;
        object->player.context_timer = AnimDuration(object->id, 0x80, 0.0f, 0.0f, 1);
        object->player.context_duration = 0.0f;
    }
}

struct GameObject_s {
    u8 pad0[0x50 - 0x0];
    struct CHARACTERMODEL_s *p50;
    CHARACTERDATA *p54;
    u8 pad58[0x1fc - 0x58];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x257 - 0x200];
    char b257;
    u8 pad258[0x11a4 - 0x258];
    f32 weapon_scale; // 0x11a4
    u8 pad11a8[0x1288 - 0x11a8];
    u32 flags1288_0 : 18; // 0x1288
    u32 weapon_out : 1;   // 0x1288 bit 18
    u32 flags1288_19 : 13;
    u8 pad128c[0x134c - 0x128c];
    f32 f13e4; // 0x134c
    u8 pad1350[0x14b4 - 0x1350];
    f32 camera_distance;
    f32 shadow_opacity;
    u8 pad14bc[0x14e8 - 0x14bc];
    u32 u14e8;
    u32 u14ec;
    u32 u14f0;
    u8 b14f4;
    u8 pad14f5[0x15b0 - 0x14f5];
};

GameObject_s *Player_FindByID(i32 id);

// from lb1 legogame/players_unk.cpp
void FindPlayerAndSetWeapon(i32 id, i32 weapon) {
    GameObject_s *object = (GameObject_s *)Player_FindByID(id);
    if (object == NULL) {
        return;
    }
    object->weapon_out = weapon;
    if (weapon != 0) {
        object->weapon_scale = 1.0f;
        if (!(object->flags1fc & 0x80)) {
            object->f13e4 = DEFENDTIME;
        }
    } else {
        object->weapon_scale = 0.0f;
    }
}

struct LevelData_00437e30 {
    u8 pad0[0xd9];
    u8 blob_shadow_fade_near; // 0xd9
    u8 blob_shadow_fade_far;  // 0xda
};

struct World_00437e30 {
    u8 pad0[0x12c];
    LevelData_00437e30 *current_level; // 0x12c
};

struct GameCharacter_00437e30 {
    u8 pad0[0xf8];
    u32 flagsf8;
    u8 padfc[0x108 - 0xfc];
    u32 layer_mask;        // 0x108
    u32 layer_mask_medium; // 0x10c
    u32 layer_mask_low;    // 0x110
    u32 layer_mask_dead;   // 0x114
    u8 pad118[0x11c - 0x118];
    f32 mediumres_swapdist; // 0x11c
    f32 lowres_swapdist;    // 0x120
};

struct CharacterData_00437e30 { // size 0x48
    u8 pad0[0x24];
    GameCharacter_00437e30 *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct CharSys_00437e30 {
    u8 pad0[0x20];
    CharacterData_00437e30 *characters; // 0x20
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern u32 PickupFlickerFrame;
u32 FUN_004227a0(u32 mask, GameObject_s *object);

// from lb1 batman/players_unk.cpp
void FUN_00437e30(GameObject_s *object) {
    GameCharacter_00437e30 *data;
    u32 mask;

    if (PickupFlickerFrame != 0 && object->camera_distance < ((World_00437e30 *)WORLD)->current_level->blob_shadow_fade_far) {
        if (object->camera_distance > ((World_00437e30 *)WORLD)->current_level->blob_shadow_fade_near) {
            object->shadow_opacity = 1.0f - (object->camera_distance - ((World_00437e30 *)WORLD)->current_level->blob_shadow_fade_near) /
                                                (((World_00437e30 *)WORLD)->current_level->blob_shadow_fade_far -
                                                 ((World_00437e30 *)WORLD)->current_level->blob_shadow_fade_near);
        } else {
            object->shadow_opacity = 1.0f;
        }
    } else {
        object->shadow_opacity = 0.0f;
    }
    if (PickupFlickerFrame > 0) {
        data = ((CharacterData_00437e30 *)object->p54)->game_character;
        if ((data->flagsf8 & 0x20) == 0) {
            if (object->b257 != 0 &&
                (mask = ((CharSys_00437e30 *)apicharsys)->characters[*(i16 *)object->p50].game_character->layer_mask_dead) != 0) {
                object->u14e8 = mask;
            } else if (object->camera_distance > data->lowres_swapdist) {
                object->u14e8 = data->layer_mask_low;
            } else if (object->camera_distance > data->mediumres_swapdist) {
                object->u14e8 = data->layer_mask_medium;
            } else {
                object->u14e8 = data->layer_mask;
            }
            object->u14e8 |= object->u14ec;
            object->u14e8 = FUN_004227a0(object->u14e8, object);
        }
    }
}
