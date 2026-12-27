// legogame/unk_005ae9d0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

extern "C" void Cheats_TurnOff(i32 cheat);
#include "lb1/gameapi/timer_unk.h"

extern "C" void ResetTimer(TIMER *timer, f32 reset_time);
struct nuvec_s;

typedef struct OPTIONSSAVE_s {
    u8 pad0[0xd];
    u8 brightness; // 0x0d, tenths
} OPTIONSSAVE_s;

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;
extern "C" i32 ChallengeMode;
struct GAMECAMERA_s;

extern "C" void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern "C" i32 BonusWinner;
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

typedef struct SUPERCOUNTER {
    u8 data[0x51c];
} SUPERCOUNTER;
