// legogame/game.cpp: ported from saga-pc (tools/mapping/port.py).
#include "batman.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamehint.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/menus/screens/gamestructure.h"
#include "legoapi/menus/screens/menu.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/screen.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episode.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/hub.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvideo.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/Stubs.h"
#include <string.h>
#include <stdio.h>
#include "legoapi/characters/motion/charplatforms.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/items/objects/grabber.h"
#include "legoapi/items/objects/legoapi_traffic.h"
#include "legoapi/world/world_shared.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nu3d/nurndr.h"
#include "legoapi/characters/motion/chris.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" { /* character id fixed up from "PenguinBomb" */
}

struct GIZBUILDIT;

i32 GizBuildit_AutoBuildPos_Game(void *context, NUVEC *position, NUVEC *result, u16 *angle) {
    WORLDINFO *world = (WORLDINFO *)context;
    ATTRACTO *attracto;
    if (world == NULL) {
        world = WorldInfo_CurrentlyActive();
    }
    attracto = Attracto_FindNearest(world, position, NULL, NULL);
    if (attracto != NULL) {
        Attracto_GetPos_Top(attracto, result);
        if (angle != NULL) {
            *angle = attracto->angle;
        }
        return 1;
    }
    return 0;
}

struct WORLDINFO_s;

struct AISYS_s;

struct Unk42d2e0World {
    char pad0[0x12c];
    char *level;
    void *area;
    char pad134[0x2bf8 - 0x134];
    AISYS_s *aiSys;
};

extern WORLDINFO_s *WORLD;

extern i32 g_unk009c3c04;

extern f32 nusound_fade_end;

extern f32 nusound_fade_start;

struct WORLDINFO_s;

i32 Unk_0042dc00(void) {
    if ((i32)((Unk42d2e0World *)WORLD)->area == g_unk009c3c04) {
        nusound_fade_start = 400.0f;
        nusound_fade_end = 500.0f;
        return 1;
    }
    return 0;
}

void FUN_0042dc50(void) {
    Hub_ResetPanel();
}

i32 Unk_0042dcd0(void) {
    return 0;
}

i32 GizBuildIt_CanStartBuildingFn_Game(GIZBUILDIT *input, GAMEOBJECT *object) {
    if (WORLD->area != NULL && (WORLD->area->flags & AREAFLAG_HUB_AREA) != 0) {
        if (input == HubBuildIt) {
            if (Game.gold_bricks < 2 * input->anim_object_count) {
                return 0;
            }
        } else if (Game.gold_bricks < input->anim_object_count && Hub_BonusBuildIt(input) != 0) {
            return 0;
        }
    }
    return 1;
}

void BackDrop_Alpha(f32 *alpha) {
    if (WORLD != NULL) {
        if (WORLD->current_level == TITLES_LDATA) {
            *alpha *= newgamealpha;
            return;
        }
        if (WORLD->current_level == CREDITS_LDATA && CreditsFlag == 3) {
            *alpha *= CreditsAlpha;
            return;
        }
        if ((WORLD->current_level->flags & LEVEL_STATUS) != 0 && StatusPacket.status_flags != 0 &&
            StatusPacket.stage->type == STATUS_STAGE_FADE && (StatusPacket.flags_word & STATUSPACKET_CONTINUE_STORY) == 0) {
            if (StatusPacket.stage->step_time < 0.5f) {
                *alpha = 1.0f - StatusPacket.stage->step_time * 2.0f;
            } else {
                *alpha = 0.0f;
            }
            return;
        }
    }
    if (GetMenuID() == 0x11 && selectmodemode == 4) {
        if (selectmodetime < 0.5f) {
            *alpha = 1.0f - selectmodetime * 2.0f;
        } else {
            *alpha = 0.0f;
        }
    }
}

void LEGO_AllGoldBricksFn(void) {
}

int ReturnZero_0042dfc0(i32 unused) {
    return 0;
}

i32 PauseRenderOff(void) {
    GetMenuID();
    return 0;
}

i32 Unk_0042e1f0(void) {
    return 0;
}

i32 MatrixReflection_CanOverride(void) {
    if (WORLD->current_level == DEATHSTARESCAPEA_LDATA && GameCam->sock_position.sock_index != 0 &&
        GameCam->sock_position.sock_index != 3) {
        return 0;
    }
    return 1;
}

i32 Unk_0042e250(void) {
    return 0;
}

extern f32 minikittime;

extern i32 ChallengeMode;

extern f32 g_unk00acc918;

f32 Unk_0042e360(void) {
    if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk00acc918 > 0.0f) {
        return 0.0f;
    }
    return 1.0f;
}

i32 Tag_NoHiddenIcon(GAMEOBJECT *object) {
    if (WorldInfo_CurrentlyActive()->current_level == DEATHSTARESCAPEB_LDATA && GameCam->sock_position.sock_index == 5) {
        return 1;
    }
    return 0;
}

i32 GetMenuID();

extern i32 g_unk009c2128;

extern i32 g_unk009c2120[2];

extern i16 HubFreePlayModel[2];

extern u8 HubMissionActive0;

extern u8 HubMissionActive1;

void FUN_0042e3f0(i16 *ids) {
    i32 count;
    if (((Unk42d2e0World *)WORLD)->area == 0 || (((u8 *)((Unk42d2e0World *)WORLD)->area)[0x7c] & 0x40) == 0 || GetMenuID() != 0x13 ||
        !(g_unk009c2128 == 0 || g_unk009c2128 == 1 || g_unk009c2128 == 2 || g_unk009c2128 == 3)) {
        return;
    }
    count = 0;
    if (HubMissionActive0 != 0 && g_unk009c2120[0] <= 2) {
        ids[0] = HubFreePlayModel[0];
        count = 1;
    }
    if (HubMissionActive1 != 0 && g_unk009c2120[1] <= 2) {
        ids[count] = HubFreePlayModel[1];
    }
}

i32 Game_IgnoreInput(void) {
    return newgamecam != 0;
}
