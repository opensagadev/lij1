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
