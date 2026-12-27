// legogame/unk_004dca30.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <string.h>

void Arcade_ResetPanel();
extern f32 goldbricktime;
extern f32 CoinTotalScale;
extern f32 cointotaltime;
extern f32 DrawCoinTotalTime;
extern f32 RedBrickScale;
extern f32 DrawRedBrickTime;
extern f32 redbrickslidetime;
extern f32 BuildUpScale;
extern f32 builduptime;
extern "C" f32 DrawBuildUpTime;
extern f32 MiniKitScale;
extern f32 DrawMiniKitTime;
extern f32 statstime;
extern i32 dat_00acc984;
extern f32 g_unk00acc918;
extern f32 g_unk00918a18;
extern f32 g_unk00918a1c;
extern f32 g_unk009c1f34[];

f32 FUN_004dcc60(i32 index) {
    if (index == -1) {
        return g_unk00918a18;
    }
    if (index != 0 && index != 1) {
        return g_unk00918a18;
    }
    return g_unk00918a18 +
           (g_unk00918a1c - g_unk00918a18) * (1.0f - (NuSinApprox(0x4000 - (i32)(g_unk009c1f34[index] * -32768.0)) + 1.0f) * 0.5);
}

extern "C" char **TTab;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern i32 g_unk009c4728;

void Unk_004dccf0(void) {
    g_unk009c4728 = 1;
}

extern "C" i32 menu_flash;
struct NUGSPLINE;

struct WorldViewlb1x_04d_e700 {
    char pad0[0x124];
    i32 area_index;
    char pad0b[4];

    struct {
        char pad[0x64];
        u32 flags;
    } *f12c;

    struct {
        char pad[0x7c];
        u32 flags;
        char pad2[0x98 - 0x80];
        u32 true_hero_targets[2];
    } *f130;

    char pad1[0x2b04 - 0x134];
    char *level_objects;

    struct SplineSet {
        NUGSPLINE *camera_splines[24];
    } *splines;
};
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;

extern i32 g_unk00918aa0;

extern i32 g_unk00918a94;

extern i32 g_unk00918aa4;

extern i32 g_unk00918a98;

extern i32 g_unk00918aa8;

extern i32 g_unk00918a9c;

// from lb1 legogame/unk_004dca30.cpp
static void GetHubPromptColour(i32 *red, i32 *green, i32 *blue) {
    *red = menu_flash != 0 ? g_unk00918aa0 : g_unk00918a94;
    *green = menu_flash != 0 ? g_unk00918aa4 : g_unk00918a98;
    *blue = menu_flash != 0 ? g_unk00918aa8 : g_unk00918a9c;
}

void Unk_InlineUser_004dd690(i32 *a, i32 *b, i32 *c) {
    GetHubPromptColour(a, b, c);
    GetHubPromptColour(b, c, a);
    GetHubPromptColour(c, a, b);
}

void PanelAddWobble(f32 *value) {
    if (dat_00acc984 != 0) {
        *value += NuSinApprox((i32)(g_unk00acc918 * 16384.0)) * 0.1f;
    }
}
struct NUGSPLINE;
struct nuvec_s;

extern "C" i32 Arcade;
extern i8 g_unk00913968;
extern i32 g_unk00911484[];
extern i32 g_unk00ad1d40[];

extern f32 CoinTotalTargetOffsetY;

extern "C" void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

void DrawSuperStoryTime(f32 y, f32 timer, f32 target, i32 target_above, i32 show_hours) {
    char text[256];
    char auxiliary[256];
    i32 green;
    Text_MakeTime(timer, show_hours, 1, 1, text);
    if (!(target <= 0.0f) && !(target > timer)) {
        green = 31;
    } else {
        green = 191;
    }
    Text3DEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, green, 0, 128);
    if (target > 0.0f) {
        f32 offset;
        Text_MakeTime(target, show_hours, 1, 1, text);
        NuStrCpy(auxiliary, const_cast<char *>("("));
        NuStrCat(auxiliary, text);
        NuStrCat(auxiliary, const_cast<char *>(")"));
        offset = target_above != 0 ? CoinTotalTargetOffsetY : -CoinTotalTargetOffsetY;
        Text3DEx(auxiliary, 0.0f, y + offset, 1.0f, 0.35f, 0.35f, 0.35f, 0, 255, 255, 255, 48);
    }
}

void FUN_004df250(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores) {
    i32 in_arcade =
        Arcade != 0 && (((WorldViewlb1x_04d_e700 *)WORLD)->f130 == 0 || (((WorldViewlb1x_04d_e700 *)WORLD)->f130->flags & 0x40) == 0);
    i32 goal = in_arcade ? g_unk00911484[g_unk00913968] : 0;
    char text[32];
    if (!(in_arcade != 0 && goal > 0 && g_unk00ad1d40[0] == goal - 1 && menu_flash != 0)) {
        NuSPrintf(text, "%i", scores[0]);
        Text3DEx(text, -0.015f, y, 1.0f, .7f, .7f, .7f, 8, 255, 255, 255, (u8)(i32)((active0 != 0 ? 128 : 32) * alpha));
    }
    Text3DEx(":", 0.0f, y, 1.0f, .7f, .7f, .7f, 0, 255, 191, 0, (u8)(i32)(alpha * 128.0));
    if (!(in_arcade != 0 && goal > 0 && g_unk00ad1d40[1] == goal - 1 && menu_flash != 0)) {
        NuSPrintf(text, "%i", scores[1]);
        Text3DEx(text, 0.015f, y, 1.0f, .7f, .7f, .7f, 2, 255, 255, 255, (u8)(i32)((active1 != 0 ? 128 : 32) * alpha));
    }
    if (in_arcade != 0 && goal > 0) {
        NuSPrintf(text, "(%i)", goal);
        Text3DEx(text, 0.0f, (f32)(y - .125), 1.0f, .5f, .5f, .5f, 0, 255, 255, 255, 64);
    }
}

extern f32 g_unk00918a0c, g_unk00918a10;
extern i16 g_unk009c537c;

f32 FUN_004df680(void) {
    i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0);
    return (f32)(NuSinApprox(angle) * (f64)0.2f + 0.5);
}

void FUN_004df6e0(f32 a) {
    i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0);
    f32 s = (f32)(NuSinApprox(angle) * (f64)0.2f + 0.5);
    i32 alpha = (i32)(s * 128.0 * a);
    SmartTextEx(TTab[g_unk009c537c], 0.0f, g_unk00918a0c, 1.0f, g_unk00918a10, g_unk00918a10, g_unk00918a10, 0, 0xff, 0xff, 0xff, 1.5f, 1,
                0, 0, alpha);
}
struct WORLDINFO_s;

// from saga-pc legogame/panel.cpp
void Panel_Clear() {
    statstime = 0.0f;
    DrawMiniKitTime = 0.0f;
    MiniKitScale = 1.0f;
    DrawBuildUpTime = 0.0f;
    builduptime = 0.0f;
    BuildUpScale = 1.0f;
    redbrickslidetime = 0.0f;
    DrawRedBrickTime = 0.0f;
    RedBrickScale = 1.0f;
    DrawCoinTotalTime = 0.0f;
    cointotaltime = 0.0f;
    CoinTotalScale = 1.0f;
    goldbricktime = 0.0f;
    Arcade_ResetPanel();
}

struct GameObject_s;
extern GameObject_s *g_unk009c473c;

// from saga-pc legogame/panel.cpp
extern "C" void DrawBossHitPoints(GameObject_s *object) {
    g_unk009c473c = object;
}

struct Unklb1x004e0d90Player {
    char pad0[0x5c];
    nuvec_s position; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u8 flags_1fc;
};

struct Unklb1x004e0d90Level {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0x84 - 0x68];
    void (*draw_panel)(WorldViewlb1x_04d_e700 *world); // 0x84
};

#define PLAYER(object) ((Unklb1x004e0d90Player *)(object))
#define LEVEL (*(Unklb1x004e0d90Level **)((char *)WORLD + 0x12c))
#define ACTIVE_MISSION (MissionSys->missions[MissionSys->active_mission->index])
