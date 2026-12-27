// legoapi/gamestructure.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "batman.h"
#include "gameframework/saveload.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/misc/buffers.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvideo.h"
#include "nu2api/nuwin32/nu2api_windows.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    i32 SuperStoryEpisode = -1;
    i32 reset_load = 1;
}

extern "C" {}
extern "C" {}

extern "C" void NewGameMode() {
    NewMode = 1;
    reset_load = 1;
}

extern "C" {
    void RestoreOptions(void) {
        GameSetSoundVolume(Game_OptionsSave);
        GameSetMusicVolume(Game_OptionsSave);
        if (Game_OptionsSave != NULL) {
            NuVideoSetBrightness((f64)Game_OptionsSave->brightness / 10.0);
        }
    }

    OPTIONSSAVE *Game_OptionsSave = 0;
    u32 SuperStoryScore = 0;
    i32 NextArea_FreePlay = 0;
    i32 FreePlay = 0;
    i32 SuperStory = 0;

    void InitSuperStory(i32 episode) {
        SuperStory = 1;
        SuperStoryEpisode = episode;
        ResetTimer(&SuperStoryTimer, 0.0f);
        SuperStoryScore = 0;
        NextArea_FreePlay = 0;
        FreePlay = 0;
        Cheats_TurnOff(0);
    }
}

extern "C" {
    i32 Arcade = 0;
}

extern "C" i32 InStory(void) {
    if (FreePlay != 0 || ChallengeMode != CHALLENGE_OFF || Mission_Active(NULL) != NULL || Arcade != 0) {
        return 0;
    }
    return 1;
}

extern "C" {
    NUGSCN *save_icon_scene = 0;
}

i32 Game_Exit(i32 last_area) {
    if (PcWindowQuit != 0) {
        if (WorldInfo[0].initialized != 0) {
            WorldInfo_Dump(&WorldInfo[0]);
        }
        if (WorldInfo[1].initialized != 0) {
            WorldInfo_Dump(&WorldInfo[1]);
        }
        DumpAreaData(1, last_area);
        if (save_icon_scene != NULL) {
            NuGScnRemove(save_icon_scene);
        }
        if (big_icon_scene != NULL) {
            NuGScnRemove(big_icon_scene);
        }
        if (area_scene != NULL) {
            NuGScnRemove(area_scene);
        }
        if (things_scene != NULL) {
            NuGScnRemove(things_scene);
        }
        if (vehicle_scene != NULL) {
            NuGScnRemove(vehicle_scene);
        }
        BackDrop_Dump();
        return last_area;
    }
    return 0;
}

extern "C" {
    STATUSCOLLECT_s *CustomiserCompletionSave = NULL;
    i32 HubCompletionPoints = 0;
}

extern "C" void AddToCompletionPoints(u32 points) {
    if (CustomiserCompletionSave != NULL && CustomiserCompletionSave->completion_points < HubCompletionPoints) {
        CustomiserCompletionSave->completion_points += points;
        if (CustomiserCompletionSave->completion_points >= HubCompletionPoints) {
            CustomiserCompletionSave->completion_points = (u16)HubCompletionPoints;
            if ((CustomiserCompletionSave->flags & SAVE_REWARD_100_PERCENT) == 0) {
                if (Game_100PercentFn != NULL) {
                    Game_100PercentFn();
                }
                CustomiserCompletionSave->flags |= SAVE_REWARD_100_PERCENT;
            }
        }
    }
}

extern "C" {
    i32 Game_100PercentComplete(void) {
        if (CustomiserCompletionSave != NULL && (CustomiserCompletionSave->flags & SAVE_REWARD_100_PERCENT) != 0) {
            return 1;
        }
        return 0;
    }
}

extern "C" {}

typedef struct STATUSCOLLECT_s_5aec80 {
    u16 completion_points; // 0x00
    u8 gold_bricks;        // 0x02
    u8 flags;              // 0x03, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s_5aec80;

// from lb1 legogame/unk_005ae9d0.cpp
void AddToGoldBricks() {
    if (GOLDBRICKPOINTS > 0 && (*(STATUSCOLLECT_s **)&CustomiserCompletionSave) != NULL &&
        (*(STATUSCOLLECT_s **)&CustomiserCompletionSave)->gold_bricks < GOLDBRICKPOINTS) {
        (*(STATUSCOLLECT_s **)&CustomiserCompletionSave)->gold_bricks++;
        if ((*(STATUSCOLLECT_s **)&CustomiserCompletionSave)->gold_bricks == GOLDBRICKPOINTS &&
            ((*(STATUSCOLLECT_s **)&CustomiserCompletionSave)->flags & 2) == 0) {
            if (Game_AllGoldBricksFn != NULL) {
                Game_AllGoldBricksFn();
            }
            (*(STATUSCOLLECT_s **)&CustomiserCompletionSave)->flags |= 2;
        }
    }
}

extern "C" i32 Game_AllGoldBricksComplete() {
    if (CustomiserCompletionSave != NULL && (CustomiserCompletionSave->flags & SAVE_REWARD_ALL_GOLD_BRICKS) != 0) {
        return 1;
    }
    return 0;
}

extern "C" i32 Memcard_AutosaveBusy() {
    if (memcard_autosaveneeded != 0 || memcard_autosaveinprogress != 0) {
        return 1;
    }
    return 0;
}
