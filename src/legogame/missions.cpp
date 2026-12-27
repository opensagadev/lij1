// legogame/missions.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/menus/screens/missions.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/core/render.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "nu2api/nucore/nucore_includes.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x004b7270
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
