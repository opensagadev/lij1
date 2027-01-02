// legogame/missions.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 MissionIconBaseSize = 0.125f;
f32 MissionIconSelectedSize = 0.2f;
f32 MissionIconY = -0.725f;
f32 MissionNameY = -0.525f;
f32 MissionNameScale = 0.625f;
f32 MissionBestBrickX = -0.15f;
f32 MissionBestTimeX = 0.15f;
f32 MissionBestTimeY = -0.365f;
f32 MissionBestTimeScale = 0.5f;

void EndMission(MISSIONSYS *system, i32 state, i32 show_message) {
    if (netclient == 0 || show_message == 0) {
        system->state = (u8)state;
        SetBonusWinner(qrand() / 0x8000);
        if (Player[BonusWinner] == NULL || ((Player[BonusWinner]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0)) {
            BonusWinner = BonusWinner == 0;
        }
        BonusWinFlag = 0;
        NewMenu(MENU_END_MISSION, -1, -1);
        ResetGameMessages();
        if (state == MISSION_STATE_TIME_UP) {
            PlaySfx("MK-Panel", NULL);
        }
    }
}

void CheckMissionEnd(MISSIONSYS *system) {
    GAMEOBJECT *target;
    GAMEOBJECT *candidate;
    u64 mask;
    i32 index;
    target = FindGameObject(system->active_mission->find_character, 0, 0, 1, 0);
    if (system->timer.time_elapsed < 3.0f) {
        return;
    }
    if (GetMenuID() == MENU_END_MISSION) {
        return;
    }
    if (target != NULL) {
        mask = U64_PAIR(target->collision_identity_mask);
    } else {
        mask = 0;
        for (index = 0; index < HIGHGAMEOBJECT; ++index) {
            candidate = &Obj[index];
            if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0 && (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) != 0 &&
                candidate->dead == 0 && candidate->player_index == -1) {
                mask |= U64_PAIR(candidate->collision_identity_mask);
            }
        }
    }
    for (index = 0; index < 8; ++index) {
        candidate = Player[index];
        if (candidate != NULL && (candidate->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
            (U64_PAIR(candidate->collision_contact_mask) & mask) != 0) {
            if (netclient != 0) {
                return;
            }
            system->state = MISSION_STATE_COMPLETE;
            SetBonusWinner(qrand() / 0x8000);
            if (Player[BonusWinner] == NULL || ((Player[BonusWinner]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0)) {
                BonusWinner = BonusWinner == 0;
            }
            BonusWinFlag = 0;
            NewMenu(MENU_END_MISSION, -1, -1);
            ResetGameMessages();
            return;
        }
    }
}

struct SuperCarrySlot {
    i32 active;   // 0x00
    void *object; // 0x04
    i32 value;    // 0x08
    void *blowup; // 0x0c
};

extern SuperCarrySlot SuperCarrySlots[2];

void FUN_004b7500(void *object) {
    for (i32 i = 0; i < 2; i++) {
        if (object == SuperCarrySlots[i].object) {
            SuperCarrySlots[i].value = 0;
            SuperCarrySlots[i].active = 0;
            return;
        }
    }
}

struct Unk6addf0Ent {
    char pad0[4];
    nuvec_s pos;
    char pad1[0x14 - 0x10];
    f32 radius;
    char pad2[0x5c - 0x18];
};

struct Unk6addf0Set {
    char pad0[0x7c];
    Unk6addf0Ent *ents;
};

struct Unk6addf0Sel {
    char pad0[0x10];
    u8 a;
    u8 b;
};

struct Unk6addf0Obj {
    char pad0[0x104];
    nuvec_s v104;
    f32 f110;
    char pad1[0x158 - 0x114];
    Unk6addf0Set *set;
    Unk6addf0Sel *cur;
    char pad2[0x1b8 - 0x160];
    nuvec_s v1b8;
    f32 f1c4;
    char pad3[0x1d4 - 0x1c8];
    Unk6addf0Sel *sel;
};

extern i32 g_unk009c45c4;
extern i32 g_unk009c45c8;
extern i32 g_unk009c45cc;
extern i32 g_unk009c45d0;
extern i32 g_unk009c45d4;
extern i32 g_unk009c45d8;
extern i32 g_unk009c45dc;
extern i32 g_unk009c45e0;
extern i32 g_unk009c45e4;
extern i32 g_unk009c45e8;

void Unk_004b7550(void) {
    g_unk009c45c8 = 0;
    g_unk009c45cc = 0;
    g_unk009c45c4 = 0;
    g_unk009c45d0 = 0;
    g_unk009c45e4 = 0;
    g_unk009c45d8 = 0;
    g_unk009c45dc = 0;
    g_unk009c45d4 = 0;
    g_unk009c45e0 = 0;
    g_unk009c45e8 = 0;
}

i32 FUN_004b75a0(void *object, void *blowup) {
    for (i32 i = 0; i < 2; i++) {
        if (SuperCarrySlots[i].object == 0 || SuperCarrySlots[i].object == object) {
            SuperCarrySlots[i].object = object;
            SuperCarrySlots[i].blowup = blowup;
            return 1;
        }
    }
    return 0;
}
