// legoapi/gamestructure.cpp: from saga-pc's file of that name.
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
#include "lb1/nu2api/nucore/nustring.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 pause_i_pad = -1;
}
i32 g_unk0096030c = 1;
extern "C" {
    i32 g_unk00933a90 = 1;
    i32 BonusWinner = -1;
}

extern "C" {
    i32 SuperStoryEpisode = -1;
    i32 reset_load = 1;
}

extern "C" i32 Paused;

class InteractiveDisplay;

class InteractiveDisplayManager {
  public:
    InteractiveDisplayManager();
    static void AddDisplay(InteractiveDisplay *display);
    static void InitializeLevel(WORLDINFO_s *world);
    static void ActivateLevel(WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
    void UpdateInputs();
    void UpdateInternal(f32 dt);
    static InteractiveDisplay *GetTransitioningDisplay();
    static InteractiveDisplay *GetCameraTarget();
    void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
    static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
    static i32 NumDisplaysOfClassRegistered(char const *name);
    static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
    static void Render(i32 scene);
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x00aca638
    static InteractiveDisplayManager m_oSingleton;

    InteractiveDisplay *displays[16]; // 0x00
    i32 count;                        // 0x40
    f32 time;                         // 0x44
    f32 f48;                          // 0x48
    f32 f4c;                          // 0x4c
    f32 f50;                          // 0x50
    i32 i54;                          // 0x54, confirm pressed
    i32 i58;                          // 0x58, cancel pressed
    i32 level_load_render;            // 0x5c
    i32 i60;                          // 0x60
};

void NuSound3StopRumble(void);
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
extern i32 g_unk0096308c;
extern TIMER PauseTimer;
extern GameObject_s *Player[8];
extern f32 TOGGLEHOLDTIME;
extern i32 g_unk00ab0944;

void NeedScreenGrab(i32 needed);
extern i32 g_unk009360d0;

// from lb1 legogame/unk_005bd720.cpp
i32 Customiser_GetSlotState_005f2af0(i32 slot);

extern i32 g_unk009360cc;

f32 Unk_InlineUser_005ae490(f32 f) {
    return NuFabs(f);
}

void PauseGame(i32 pad_index) {
    Paused = 1;
    NuPause(1);
    music_man.SetFader(0.0f, 0.5f);
    music_man.PauseTrack(0x10);
    NuSound3StopRumble();
    if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0) {
        NewMenuBatte(0x3f3, 0, -1);
    } else if (Customiser_GetSlotState_005f2af0(0) != 2 && Customiser_GetSlotState_005f2af0(1) != 2) {
        NewMenuBatte(g_unk009360cc, 0, -1);
    }
    ResetTimer(&PauseTimer, 0.0f);
    GameAudio_PlaySfx(0x3f, NULL, 0, 0);
    DoubleScoreTime = 0.0f;
    ResetTimer(&JoinInTimer, 0.0f);
    pause_i_pad = pad_index;
    PcInput_SetCtrlStringPlayer(pad_index);
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL) {
            Player[i]->f120c = 0.0f;
            Player[i]->f1234 = TOGGLEHOLDTIME;
            Player[i]->f1400 = 0.0f;
        }
    }
    if ((*(void (*(*))(void)) & PauseGame_ExtraCodeFn) != NULL) {
        (*(void (*(*))(void)) & PauseGame_ExtraCodeFn)();
    }
}

// from lb1 legogame/unk_005bd720.cpp
void NetworkSyncPause() {
    if (Paused == 0) {
        NeedScreenGrab(1);
    }
    Paused = 1;
    CutInstEndCount = 0;
    NuPause(1);
    NewMenuBatte(g_unk009360d0, 0, -1);
    ResetTimer(&PauseTimer, 0.0f);
    music_man.SetFader(0.0f, 0.5f);
    music_man.PauseTrack(0x10);
    NuSound3StopRumble();
    DoubleScoreTime = 0.0f;
    ResetTimer(&JoinInTimer, 0.0f);
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL) {
            Player[i]->f120c = 0.0f;
            Player[i]->f1234 = TOGGLEHOLDTIME;
            Player[i]->f1400 = 0.0f;
        }
    }
    if ((*(void (*(*))(void)) & PauseGame_ExtraCodeFn) != NULL) {
        (*(void (*(*))(void)) & PauseGame_ExtraCodeFn)();
    }
}

extern i32 GameMenuLevel;
void Unk_ClearHintFloat_005f82a0(void);
void FUN_0061eea0(void);

// from lb1 legogame/unk_005bd720.cpp
void ResumeGame(i32 play_sound) {
    Paused = 0;
    NetPaused = 0;
    NuPause(0);
    MenuRememberCursor((menu_s *)&GameMenu[GameMenuLevel]);
    MenuReset();
    music_man.SetFader(1.0f, 0.5f);
    music_man.ResumeTrack(0x10);
    if (play_sound != 0) {
        GameAudio_PlaySfx(0x40, NULL, 0, 0);
    }
    if (ResumeGame_ExtraCodeFn != NULL) {
        ResumeGame_ExtraCodeFn();
    }
    Unk_ClearHintFloat_005f82a0();
    FUN_0061eea0();
}

// from lb1 legogame/unk_005bd720.cpp
void ClearPause() {
    Paused = 0;
    NetPaused = 0;
}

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

extern i32 GAMEDEMO;
extern i32 g_unk00acc670;
extern i32 g_unk00acc67c;
extern "C" LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);

// from lb1 legogame/unk_005bd720.cpp
struct level_data_s *CanSaveAndExit(WORLDINFO_s *world) {
    if (GAMEDEMO == 0 && SuperStory == 0 && world->area != NULL && (world->area->flags & 0x146) == 0 && Mission_Active(NULL) == NULL &&
        ChallengeMode == 0 && Arcade == 0 && CutScenePlayer_Active() == 0 && Game_AreaSave != NULL &&
        Game_AreaSave[world->area_index].area_complete != 0 && (g_unk00acc670 > 0 || g_unk00acc67c != 0)) {
        return (level_data_s *)Area_FindStatusLevel((AREADATA_s *)world->area, NULL);
    }
    return NULL;
}

extern i32 GAMEDEMO;
extern i32 g_unk00aca430;
extern i32 g_unk00aca43c;
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);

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

extern "C" void Cheats_TurnOff(i32 cheat);

extern "C" void ResetTimer(TIMER *timer, f32 reset_time);
struct nuvec_s;

extern "C" i32 ChallengeMode;
struct GAMECAMERA_s;

extern "C" void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern "C" i32 netclient;
extern "C" GAMECAMERA_s *GameCam;
extern i32 LookAtBoth;

extern "C" void SetBonusWinner(i32 player) {
    BonusWinner = player;
    GameCam_Blend(GameCam, 1.5f, 0.0f, 1);
    LookAtBoth = 1;
}

extern i32 g_unk00acc674;

void InitChallenge(i32 area) {
    ChallengeMode = 1;
    ResetTimer(&ChallengeTimer, 0.0f);
    Cheats_TurnOff(0);
    g_unk00acc674 = 0;
}

extern GameObject_s *Player[8];
extern "C" i32 BonusWinFlag;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
extern i32 g_unk00936100;
void ResetGameMessages(void);

// from lb1 legogame/unk_005bd720.cpp
void EndChallenge(i32 mode, i32 b) {
    if (netclient == 0 || b == 0) {
        ChallengeMode = mode;
        SetBonusWinner(qrand() / 0x8000);
        if (Player[BonusWinner] == NULL || !(Player[BonusWinner]->b1fc & 0x80)) {
            BonusWinner = BonusWinner == 0;
        }
        BonusWinFlag = 0;
        NewMenuBatte(g_unk00936100, -1, -1);
        ResetGameMessages();
        if (mode == 3) {
            PlaySfx("MK-Panel", NULL);
        }
    }
}

extern "C" i32 BonusWinFlag;

typedef struct MENU_s {
    f32 menu_time; // 0x00
} MENU_s;

extern "C" void CompleteLevel(WORLDINFO_s *world);

extern "C" void PlaySfx(char *name, nuvec_s *position);

// from saga legoapi/menus/screens/gamemenuall.cpp
void MenuUpdateEndChallenge(MENU_s *menu) {
    if (menu->menu_time >= 5.0f) {
        CompleteLevel(WORLD);
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", NULL);
        BonusWinFlag = 1;
    }
}

extern "C" i32 MenuStopDraw;
extern "C" float NuFmod(float a, float b);

extern "C" AREADATA_s *ADataList;
extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);
extern "C" f32 STATSPOSY;
extern i16 *g_unk00a902e8;
extern "C" i32 menu_flash;
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center);
extern "C" char **TTab;
void DrawMiniKitCount(f32 time, f32 scale, i32 count, i32 max);
extern "C" f32 minikittime;
extern i32 g_unk00acc678;

// from lb1 legogame/unk_005bd720.cpp
void MenuDrawEndChallenge(MENU_s *menu) {
    if (MenuStopDraw != 0) {
        return;
    }
    if (ChallengeMode == 2) {
        if (NuFmod(GameTimer.time_elapsed, 0.3f) < 0.2f) {
            char text[64];
            f32 remaining = (f32)(i32)ADataList[WORLD->area_index].challenge_trial_time - ChallengeTimer.time_elapsed;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            Text_MakeTime(remaining, 0, 1, 1, text);
            Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
        }
    } else if (g_unk00a902e8 != NULL) {
        i32 red = 255;
        i32 green = 63;
        if (menu_flash != 0) {
            red = 191;
            green = 31;
        }
        SmartText(TTab[*g_unk00a902e8], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0, 1.7f, 1);
    }
    DrawMiniKitCount(minikittime, MiniKitScale, g_unk00acc678, 10);
}

extern "C" NUFPAR *NuFParCreate(char *filename);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" void NuFParDestroy(NUFPAR *parser);
extern char VersionName[64];

void LoadVersionName(char *file) {
    NUFPAR *parser = NuFParCreate(file);
    if (parser != NULL) {
        if (NuFParGetLine(parser) != 0 && NuStrLen(parser->line_buffer_ptr) < 64) {
            NuStrCpy(VersionName, parser->line_buffer_ptr);
        }
        NuFParDestroy(parser);
    }
}

extern i32 GAMEDEMO;
extern i32 FreePlay;
extern i32 SuperStory;
extern i32 Arcade;
extern i32 g_unk00aab2e0;

// from lb1 legogame/unk_005bd720.cpp
i32 TrueHeroBarActive() {
    i32 mode = GAMEDEMO == 0 ? FreePlay : 0;
    if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(NULL) == NULL && Arcade == 0 && WORLD->area != NULL &&
        (WORLD->area->flags & 0x10) != 0 && Game_AreaSave != NULL) {
        if (g_unk00aab2e0 != 0) {
            if (Game_AreaSave[WORLD->area_index].done[mode] != 0) {
                return 0;
            }
        } else if (Game_AreaSave[WORLD->area_index].done[0] != 0 || Game_AreaSave[WORLD->area_index].done[1] != 0) {
            return 0;
        }
        return WORLD->area->true_hero_targets[mode];
    }
    return 0;
}

typedef struct SUPERCOUNTER {
    u8 pad0[0x210 - 0x0];
} SUPERCOUNTER;

union variptr_u;
extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern "C" f32 NuFParGetFloat(NUFPAR *parser);
i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser);
void SuperCounterConfig_Reset(SUPERCOUNTER *counter);
extern SUPERCOUNTER *g_unk00aab334;
extern i32 g_unk00aab37c;
extern f32 g_unk00938258;

// from lb1 batman/unk_005bd700.cpp
void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end, i32 max_supercounters) {
    NUFPAR *parser = NuFParCreate(file);
    i32 in_supercounter = 0;
    if (parser != NULL) {
        i32 supercounter_count = 0;
        g_unk00aab334 = NULL;
        g_unk00aab37c = max_supercounters;
        if (max_supercounters > 0) {
            buf->addr = (buf->addr + 3) & ~3;
            g_unk00aab334 = (SUPERCOUNTER *)buf->addr;
            i32 size = g_unk00aab37c * sizeof(SUPERCOUNTER);
            memset(g_unk00aab334, 0, size);
            buf->addr += size;
        }
        while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) == 0) {
                continue;
            }
            if (in_supercounter) {
                i32 result = SuperCounterConfig_ParseLine(&g_unk00aab334[supercounter_count], parser);
                if (result != 0) {
                    if (result == 2) {
                        supercounter_count++;
                    }
                    in_supercounter = 0;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "supercounter_start") == 0) {
                if (g_unk00aab334 != NULL && supercounter_count < g_unk00aab37c) {
                    SuperCounterConfig_Reset(&g_unk00aab334[supercounter_count]);
                    in_supercounter = 1;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "buck_clearance") == 0) {
                g_unk00938258 = NuFabs(NuFParGetFloat(parser));
            }
        }
        NuFParDestroy(parser);
    }
}
