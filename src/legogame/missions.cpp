// legogame/missions.cpp: ported from saga-pc (tools/mapping/port.py).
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
