// legogame/unk_005ae9d0.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

extern "C" void Cheats_TurnOff(i32 cheat);
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/gameapi_types.h"

extern "C" void ResetTimer(TIMER *timer, f32 reset_time);
struct nuvec_s;

typedef struct OPTIONSSAVE_s {
    u8 pad0[0xc - 0x0];
    u8 brightness; // 0x0c, tenths
} OPTIONSSAVE_s;

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;
extern "C" i32 ChallengeMode;
struct GAMECAMERA_s;

extern "C" void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern i32 BonusWinner;
extern "C" GAMECAMERA_s *GameCam;
extern i32 LookAtBoth;

extern "C" void SetBonusWinner(i32 player) {
    BonusWinner = player;
    GameCam_Blend(GameCam, 1.5f, 0.0f, 1);
    LookAtBoth = 1;
}

extern TIMER ChallengeTimer;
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

typedef struct AREADATA_s {
    char dir[0x40];
    char file[0x20];
    i16 levels[0xe];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x88 - 0x82];
    u16 challenge_trial_time;
    u8 episode_index;
    u8 area_index;
    u8 pad8c[0x8e - 0x8c];
    i16 minikit_id;
    i32 true_hero_targets[2];
    u8 pad98[0xac - 0x98];
} AREADATA;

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
extern f32 MiniKitScale;
extern i32 g_unk00acc678;

// from lb1 legogame/unk_005bd720.cpp
void MenuDrawEndChallenge(MENU_s *menu) {
    if (MenuStopDraw != 0) {
        return;
    }
    if (ChallengeMode == 2) {
        if (NuFmod(GameTimer.time_elapsed, 0.3f) < 0.2f) {
            char text[64];
            f32 remaining = (f32)(i32)ADataList[WORLD->i124].challenge_trial_time - ChallengeTimer.time_elapsed;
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
        if (NuFParGetLine(parser) != 0 && NuStrLen(parser->line_buf) < 64) {
            NuStrCpy(VersionName, parser->line_buf);
        }
        NuFParDestroy(parser);
    }
}

extern i32 GAMEDEMO;
extern i32 FreePlay;
extern i32 SuperStory;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
extern i32 Arcade;
extern AREASAVE_s *Game_AreaSave;
extern i32 g_unk00aab2e0;

// from lb1 legogame/unk_005bd720.cpp
i32 TrueHeroBarActive() {
    i32 mode = GAMEDEMO == 0 ? FreePlay : 0;
    if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(NULL) == NULL && Arcade == 0 && WORLD->area != NULL &&
        (WORLD->area->flags & 0x10) != 0 && Game_AreaSave != NULL) {
        if (g_unk00aab2e0 != 0) {
            if (Game_AreaSave[WORLD->i124].done[mode] != 0) {
                return 0;
            }
        } else if (Game_AreaSave[WORLD->i124].done[0] != 0 || Game_AreaSave[WORLD->i124].done[1] != 0) {
            return 0;
        }
        return WORLD->area->true_hero_targets[mode];
    }
    return 0;
}

typedef struct SUPERCOUNTER {
    u8 pad0[0x210 - 0x0];
} SUPERCOUNTER;

#include "lb1/nu2api/numath/nuinline_unk.h"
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
            } else if (NuStrICmp(parser->word_buf, "supercounter_start") == 0) {
                if (g_unk00aab334 != NULL && supercounter_count < g_unk00aab37c) {
                    SuperCounterConfig_Reset(&g_unk00aab334[supercounter_count]);
                    in_supercounter = 1;
                }
            } else if (NuStrICmp(parser->word_buf, "buck_clearance") == 0) {
                g_unk00938258 = NuFabs(NuFParGetFloat(parser));
            }
        }
        NuFParDestroy(parser);
    }
}
