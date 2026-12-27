// legogame/unk_004b6440.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

struct MISSIONSYS {
    u8 pad00[0x1c];
    u8 count; // 0x1c
};

f32 SeekValF(f32 current, f32 target, f32 rate);
// GLOBAL: LEGOINDY 0x0091655c
extern f32 MissionIconGap;
// GLOBAL: LEGOINDY 0x00916560
extern f32 MissionIconStep;
// GLOBAL: LEGOINDY 0x009c458c
static i32 MissionMenuSelection;
// GLOBAL: LEGOINDY 0x009c4538
static f32 MissionIconTargetX[20];
// GLOBAL: LEGOINDY 0x009c44e8
static f32 MissionIconX[20];
struct MENU;
// GLOBAL: LEGOINDY 0x00acc8b4
extern u8 LevLock[];
// GLOBAL: LEGOINDY 0x00acc8c8
extern f32 LevTime[];

struct GAMEMENU_e0 {
    char pad[0xe0];
};

// GLOBAL: LEGOINDY 0x00ad7928
extern GAMEMENU_e0 GameMenu[];
// GLOBAL: LEGOINDY 0x00a90c54
extern TIMER JoinInTimer;
struct menu_s;

void MenuRememberCursor(menu_s *menu);

void MenuReset(void);
struct TIMER_s;

void ResetTimer(TIMER_s *timer, f32 reset_time);

// FUNCTION: LEGOINDY 0x004b6440
__declspec(noinline) void EndMissionsMenu() {
    LevLock[3] = 1;
    LevTime[3] = 0.6f;
    MenuRememberCursor((menu_s *)&GameMenu[g_unk0096f864]);
    MenuReset();
    ResetTimer((TIMER_s *)&JoinInTimer, 0.0f);
}

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOINDY 0x004b64a0
static void UpdateMissionIconX(MISSIONSYS *system, i32 initialize) {
    i32 index;
    f32 x;
    for (index = 0; index < system->count; ++index) {
        if (index < MissionMenuSelection) {
            x = 0.0f - MissionIconGap - (MissionMenuSelection - index) * MissionIconStep;
        } else if (index == MissionMenuSelection) {
            x = 0.0f;
        } else {
            x = 0.0f + MissionIconGap + (index - MissionMenuSelection) * MissionIconStep;
        }
        MissionIconTargetX[index] = x;
        if (initialize != 0) {
            MissionIconX[index] = x;
        } else {
            MissionIconX[index] = SeekValF(MissionIconX[index], x, 5.0f);
        }
    }
}

struct MS_MISSION {
    i16 find_character; // 0x00
    u8 pad02[2];
    i16 name_id; // 0x04
    u8 pad06[0xa];
    u16 time;
    u8 pad12[6];
};

struct MS_ACTIVE {
    u8 pad00[2];
    i16 level; // 0x02
    u8 pad04[0xe];
    i8 index; // 0x12
};

struct MS_SYS {
    MS_MISSION *missions;
    MS_ACTIVE *active_mission;
    u8 pad08[0x14];
    u8 count; // 0x1c
    u8 state;
};

// GLOBAL: LEGOINDY 0x00ad08cc
extern MS_SYS *MissionSys;
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 menu_flash;
// GLOBAL: LEGOINDY 0x00a90c18
extern f32 g_unk00a90c18;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x009c50cc
extern i16 g_unk009c50cc;

void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center);

struct MS_LDATA {
    u8 pad[0x150];
};

#define MissionActivePlayer MissionPacket
#define MissionSelected(i) MissionPacket[(i) + 2]
// GLOBAL: LEGOINDY 0x009c4588
static f32 MissionsAlpha;
// GLOBAL: LEGOINDY 0x009c4498
static f32 MissionIconScale[20];

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOINDY 0x004b65b0
void MenuInitMissions(MENU *menu) {
    MISSIONSYS *system = (MISSIONSYS *)MissionSys;
    i32 index;
    MissionsAlpha = 0.0f;
    if (system == 0) {
        return;
    }
    for (index = 0; index < system->count; ++index) {
        MissionIconScale[index] = index == MissionMenuSelection ? 1.0f : 0.0f;
    }
    UpdateMissionIconX(system, 1);
}
struct IconDrawName;

struct Unklb1x_4b7_890Player {
    char pad0[0x1e8];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0
    char pad1f8[4];
    u32 b1fc; // 0x1fc
    char pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    char pad258[0x1144 - 0x258];
    IconDrawName *icon_name; // 0x1144
    char pad1148[0x1648 - 0x1148];
};

struct MS_SAVE {
    u8 pad00[0x7c60];
    f32 best_times[20]; // 0x7c60
    u8 completed[20];   // 0x7cb0
};

struct MENU {
    f32 menu_time;
};
struct WORLDINFO_s;

void CompleteLevel(WORLDINFO_s *world);

void PlaySfx(char *name, nuvec_s *position);
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00aab264
extern i32 BonusWinFlag;

// FUNCTION: LEGOINDY 0x004b7020
void MenuUpdateEndMission(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        CompleteLevel(WORLD);
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", 0);
        BonusWinFlag = 1;
    }
}

// FUNCTION: LEGOINDY 0x004b7090
void MenuDrawEndMission(MENU *menu) {
    char text[32];
    i32 index;
    f32 remaining;
    if (MenuStopDraw != 0) {
        return;
    }
    if (MissionSys->state == 2) {
        if ((f64)NuFmod(GameTimer.time_elapsed, 0.3f) < (f64)0.2f) {
            index = MissionSys->active_mission->index;
            remaining = (f32)(i32)MissionSys->missions[index].time - g_unk00a90c18;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            Text_MakeTime(remaining, 0, 1, 1, text);
            Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
        }
    } else {
        i32 colour_a = 255;
        i32 colour_b = 63;
        if (menu_flash != 0) {
            colour_a = 191;
            colour_b = 31;
        }
        SmartText(TTab[g_unk009c50cc], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, colour_a, colour_b, 0, 1.7f, 1);
    }
}

struct Unklb1x_4b7_890Obj {
    char pad0[0x1d];
    u8 mode;
};
struct menu_s;

struct Unk4b7950Arg {
    char pad0[4];
    i16 *p4; // 0x04
    f32 f8;  // 0x08
    char padc[0x11];
    u8 mode; // 0x1d
};
