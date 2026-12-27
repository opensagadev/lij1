// legogame/pursuit.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Bounty hunter pursuit level callbacks (original pursuit.cpp). */

typedef struct ZAMARROW {
    GAMEOBJECT *object;
    f32 timer;
} ZAMARROW;

static f32 zamarrow_message_size = 0.05f;
static f32 zamarrow_height = 1.0f;
/* Zam Wesell locator arrow. */
static ZAMARROW zamarrow;

// Not paired with a LIJ1 address: the functions here need it.
static void UpdateZamArrow(WORLDINFO *world) {
    NUVEC position;
    GAME_MESSAGE *message;
    if (zamarrow.object == NULL || (zamarrow.object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 || zamarrow.object->dead != 0) {
        return;
    }
    if (FadeSys.fade != 0.0f || pause_rndr_on != 0) {
        zamarrow.timer = 0.0f;
        return;
    }
    zamarrow.timer = (FRAMETIME + FRAMETIME) + zamarrow.timer;
    if (zamarrow.timer > 1.0f) {
        zamarrow.timer = 1.0f;
    }
    if (NuFmod(GameTimer.time_elapsed_mod_seconds, 0.2f) < (f64)0.1f) {
        position = zamarrow.object->upper_position;
        position.y += zamarrow_height;
        message = AddGameMessage(" ", &position, zamarrow_message_size, NULL, 0.0f, 0xff, 0x3f, 0x3f,
                                 GAMEMSG_WORLD_POSITION | GAMEMSG_FOLLOW | GAMEMSG_ONE_FRAME | GAMEMSG_OBJECT_ALPHA, 0.0f);
        if (message != NULL) {
            message->alpha = (u8)(i32)(NU_SIN_LUT(zamarrow.timer * 16384.0) * 128.0);
            message->icon = 0x134;
            if (world->level_objects[0x134].active != 0) {
                message->special = world->level_objects[0x134].special;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x004e5e30
extern "C" void BountyHunterPursuitB_Update(WORLDINFO *world) {
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        UpdateZamArrow(world);
    }
}
