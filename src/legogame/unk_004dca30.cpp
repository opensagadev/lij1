// legogame/unk_004dca30.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <string.h>

// FUNCTION: LEGOINDY 0x004dca30
static f32 NuSinApprox(i32 angle);

void Arcade_ResetPanel();
// GLOBAL: LEGOINDY 0x009c4720
extern f32 goldbricktime;
// GLOBAL: LEGOINDY 0x009c46d0
extern f32 CoinTotalScale;
// GLOBAL: LEGOINDY 0x009c4700
extern f32 cointotaltime;
// GLOBAL: LEGOINDY 0x009c46d4
extern f32 DrawCoinTotalTime;
// GLOBAL: LEGOINDY 0x009c46dc
extern f32 RedBrickScale;
// GLOBAL: LEGOINDY 0x009c46d8
extern f32 DrawRedBrickTime;
// GLOBAL: LEGOINDY 0x009c4704
extern f32 redbrickslidetime;
// GLOBAL: LEGOINDY 0x00aab24c
extern f32 BuildUpScale;
// GLOBAL: LEGOINDY 0x00aab228
extern f32 builduptime;
// GLOBAL: LEGOINDY 0x00aab220
extern f32 DrawBuildUpTime;
// GLOBAL: LEGOINDY 0x00ad1ca8
extern f32 MiniKitScale;
// GLOBAL: LEGOINDY 0x00ad1cb8
extern f32 DrawMiniKitTime;
// GLOBAL: LEGOINDY 0x009c46c4
extern f32 statstime;
// GLOBAL: LEGOINDY 0x00acc984
extern i32 dat_00acc984;
// GLOBAL: LEGOINDY 0x00acc918
extern f32 dat_00acc918;
// GLOBAL: LEGOINDY 0x00918a18
extern f32 g_unk00918a18;
// GLOBAL: LEGOINDY 0x00918a1c
extern f32 g_unk00918a1c;
// GLOBAL: LEGOINDY 0x009c1f34
extern f32 g_unk009c1f34[];

// FUNCTION: LEGOINDY 0x004dcc60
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

// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
// GLOBAL: LEGOINDY 0x009c4728
extern i32 g_unk009c4728;

// FUNCTION: LEGOINDY 0x004dccf0
void Unk_004dccf0(void) {
    g_unk009c4728 = 1;
}

// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 g_unk00ad78cc;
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
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unk4dbe70Coins {
    i32 coins;
};

struct Unklb1x_4db_e70Pl {
    char pad[0xb88];
    Unk4dbe70Coins *coin_packet;
    char pad2[0x120c - 0xb8c];
    f32 hud_icon_timer;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;

f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unklb1x_4db_e70Save {
    char pad0[0x77d8];

    struct {
        u8 true_hero_complete[2];
        char pad2[5];
        u8 red_brick_collected : 1;
        char pad8[4];
    } area_save[1];
};

extern i32 g_unk00918aa0;

extern i32 g_unk00918a94;

extern i32 g_unk00918aa4;

extern i32 g_unk00918a98;

extern i32 g_unk00918aa8;

extern i32 g_unk00918a9c;

// from lb1 legogame/unk_004dca30.cpp
// FUNCTION: LEGOINDY 0x004dd690
static void GetHubPromptColour(i32 *red, i32 *green, i32 *blue) {
    *red = g_unk00ad78cc != 0 ? g_unk00918aa0 : g_unk00918a94;
    *green = g_unk00ad78cc != 0 ? g_unk00918aa4 : g_unk00918a98;
    *blue = g_unk00ad78cc != 0 ? g_unk00918aa8 : g_unk00918a9c;
}

void Unk_InlineUser_004dd690(i32 *a, i32 *b, i32 *c) {
    GetHubPromptColour(a, b, c);
    GetHubPromptColour(b, c, a);
    GetHubPromptColour(c, a, b);
}

// FUNCTION: LEGOINDY 0x004de5b0
void PanelAddWobble(f32 *value) {
    if (dat_00acc984 != 0) {
        *value += NuSinApprox((i32)(dat_00acc918 * 16384.0)) * 0.1f;
    }
}
struct NUGSPLINE;
struct nuvec_s;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
// GLOBAL: LEGOINDY 0x00ad1d50
extern i32 Arcade;
// GLOBAL: LEGOINDY 0x00913968
extern i8 g_unk00913968;
// GLOBAL: LEGOINDY 0x00911484
extern i32 g_unk00911484[];
// GLOBAL: LEGOINDY 0x00ad1d40
extern i32 g_unk00ad1d40[];
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 g_unk00ad78cc;

struct PanelObjView_lb1x004dfc30 {
    u8 pad0[0x1fc];
    u8 b1fc;
    u8 pad1fd[0x24c - 0x1fd];
    u8 player_slot; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    char b257;
    u8 pad258[0xb88 - 0x258];
    struct PlayerCoinPacket_lb1x004de8f0 *coin_packet; // 0xb88
    u8 padb8c[0x1144 - 0xb8c];
    struct IconDrawName *name; // 0x1144
    u8 pad1148[0x1158 - 0x1148];
    void *takeover_source; // 0x1158
    u8 plb1x_ad1_15c[0x120c - 0x115c];
    f32 hud_icon_timer; // 0x120c
    u8 pad1210[0x140c - 0x1210];
    u32 flags140c; // 0x140c
    u8 pad1410[0x1418 - 0x1410];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1544 - 0x141c];
    f32 invulnerable_timer; // 0x1544
    u8 pad1548[0x15b0 - 0x1548];
    i16 type15b0; // 0x15b0
    u8 pad15b2[0x15c6 - 0x15b2];
    u8 max_hitpoints;       // 0x15c6
    signed char current_hp; // 0x15c7
};

struct HeartSlot_lb1x004ddc80 {
    f32 x, y, z;
    f32 scale;
    f32 alpha;
    i32 object;
};

struct PanelOptions_lb1x004ddc80 {
    u8 pad0[0xc];
    u8 widescreen;
};

extern f32 CoinTotalTargetOffsetY;

void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

// FUNCTION: LEGOINDY 0x004de5f0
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

// FUNCTION: LEGOINDY 0x004df250
void FUN_004df250(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores) {
    i32 in_arcade =
        Arcade != 0 && (((WorldViewlb1x_04d_e700 *)WORLD)->f130 == 0 || (((WorldViewlb1x_04d_e700 *)WORLD)->f130->flags & 0x40) == 0);
    i32 goal = in_arcade ? g_unk00911484[g_unk00913968] : 0;
    char text[32];
    if (!(in_arcade != 0 && goal > 0 && g_unk00ad1d40[0] == goal - 1 && g_unk00ad78cc != 0)) {
        NuSPrintf(text, "%i", scores[0]);
        Text3DEx(text, -0.015f, y, 1.0f, .7f, .7f, .7f, 8, 255, 255, 255, (u8)(i32)((active0 != 0 ? 128 : 32) * alpha));
    }
    Text3DEx(":", 0.0f, y, 1.0f, .7f, .7f, .7f, 0, 255, 191, 0, (u8)(i32)(alpha * 128.0));
    if (!(in_arcade != 0 && goal > 0 && g_unk00ad1d40[1] == goal - 1 && g_unk00ad78cc != 0)) {
        NuSPrintf(text, "%i", scores[1]);
        Text3DEx(text, 0.015f, y, 1.0f, .7f, .7f, .7f, 2, 255, 255, 255, (u8)(i32)((active1 != 0 ? 128 : 32) * alpha));
    }
    if (in_arcade != 0 && goal > 0) {
        NuSPrintf(text, "(%i)", goal);
        Text3DEx(text, 0.0f, (f32)(y - .125), 1.0f, .5f, .5f, .5f, 0, 255, 255, 255, 64);
    }
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
// GLOBAL: LEGOINDY 0x00918a10
extern f32 g_unk00918a0c, g_unk00918a10;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x009c537c
extern i16 g_unk009c537c;

// FUNCTION: LEGOINDY 0x004df680
f32 FUN_004df680(void) {
    i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0);
    return (f32)(NuSinApprox(angle) * (f64)0.2f + 0.5);
}

// FUNCTION: LEGOINDY 0x004df6e0
void FUN_004df6e0(f32 a) {
    i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0);
    f32 s = (f32)(NuSinApprox(angle) * (f64)0.2f + 0.5);
    i32 alpha = (i32)(s * 128.0 * a);
    SmartTextEx(TTab[g_unk009c537c], 0.0f, g_unk00918a0c, 1.0f, g_unk00918a10, g_unk00918a10, g_unk00918a10, 0, 0xff, 0xff, 0xff, 1.5f, 1,
                0, 0, alpha);
}

struct PlayerCoinPacket_lb1x004de8f0 {
    u32 coins;
    f32 scale;
    i16 last_coin;
};

struct ArcadeMode_lb1x004de8f0 {
    i32 target;
    i32 unk4[2];
};
struct IconDrawName;
struct WORLDINFO_s;

// from saga-pc legogame/panel.cpp
// FUNCTION: LEGOINDY 0x004e0c60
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

// GLOBAL: LEGOINDY 0x00918af8
extern f32 g_unk00918af8;
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
// GLOBAL: LEGOINDY 0x009207e0
extern i32 g_unk009207e0;
// GLOBAL: LEGOINDY 0x009cc2fc
extern i32 g_unk009cc2fc;
// GLOBAL: LEGOINDY 0x009189d4
extern f32 g_unk009189d4;
// GLOBAL: LEGOINDY 0x009189d8
extern f32 g_unk009189d8;
// GLOBAL: LEGOINDY 0x00918b20
extern f32 g_unk00918b20;
// GLOBAL: LEGOINDY 0x00918b24
extern f32 g_unk00918b24;
// GLOBAL: LEGOINDY 0x009c46cc
extern f32 PANEL3DMULX;
// GLOBAL: LEGOINDY 0x009c471c
extern f32 PANEL3DMULY;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

f32 SeekLinearF(f32 current, f32 target, f32 step);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00918b14
extern f32 g_unk00918b14;
// GLOBAL: LEGOINDY 0x00918b18
extern f32 g_unk00918b18;
// GLOBAL: LEGOINDY 0x00918b1c
extern f32 g_unk00918b1c;
// GLOBAL: LEGOINDY 0x00918af8
extern f32 g_unk00918af8;
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;

struct GameObject_s;
extern GameObject_s *g_unk009c473c;

// from saga-pc legogame/panel.cpp
// FUNCTION: LEGOINDY 0x004e0de0
void DrawBossHitPoints(GameObject_s *object) {
    g_unk009c473c = object;
}

// FUNCTION: LEGOINDY 0x004e1d70
void DrawTimer(i32 value, i32 flag, i32 reset) {
    char buf[16];
    if (reset != 0) {
        g_unk00918b18 = 1.0f;
        g_unk00918b1c = 0.0f;
        return;
    }
    if (flag != 0) {
        g_unk00918b18 = 2.0f;
    }
    g_unk00918b18 = SeekLinearF(g_unk00918b18, 1.0f, FRAMETIME + FRAMETIME);
    if (g_unk00ac16a0 == 0.0f) {
        if (g_unk00918b1c < 1.0f) {
            g_unk00918b1c = g_unk00918b1c + (FRAMETIME + FRAMETIME);
            if (g_unk00918b1c > 1.0f) {
                g_unk00918b1c = 1.0f;
            }
        }
        NuSPrintf(buf, "%d", value);
        f32 t = g_unk00918b14 * g_unk00918b18;
        Text3DEx(buf, 0.0f, g_unk00918af8, 1.0f, t, t, t, 0, 0xff, 0, 0xff, (u8)(i32)(g_unk00918b1c * 128.0));
    }
}

// FUNCTION: LEGOINDY 0x004e1f40
void InitPanel(i32 flag) {
    f32 w;
    f32 h;
    if (flag) {
        i32 mode = g_unk009207e0;
        if (mode == 3) {
            mode = g_unk009cc2fc;
        }
        if (mode == 2) {
            w = 700.0f;
            h = 407.0f;
        } else {
            w = g_unk00918b20;
            h = g_unk00918b24;
        }
    } else {
        w = 640.0f;
        h = 448.0f;
    }
    PANEL3DMULX = (f32)(640.0 / (640.0 / w * g_unk009189d4));
    PANEL3DMULY = (f32)(224.0 / (224.0 / h * g_unk009189d8));
}

struct FadeSystem {
    void Update();
    void Draw();
};

struct Unk4e2520Disp {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(i32 a);
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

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

struct Unk004e0d90Area {
    char pad0[0x8c];
    u16 challenge_trial_time; // 0x8c
    char pad8e[0xbc - 0x8e];
};

struct Unklb1x004e0d90Mission { // size 0x18
    i16 find_character;
    char pad2[0xe];
    u16 time; // 0x10
    char pad12[6];
};

struct Unk004e0d90ActiveMission {
    char pad0[0x12];
    i8 index; // 0x12
};

struct Unklb1x004e0d90MissionSys {
    Unklb1x004e0d90Mission *missions;
    Unk004e0d90ActiveMission *active_mission;
    f32 time_elapsed; // 0x08
};

struct Unk004e0d90CharModel { // size 0x6c
    i16 character_id;
    char pad2[0x62];
    u32 model_size; // 0x64
    u32 anim_size;  // 0x68
};

struct Unk004e0d90CharSys {
    char pad0[0x10];
    i32 count; // 0x10
    char pad14[4];
    Unk004e0d90CharModel *models; // 0x18
};

struct Unk004e0d90CharData { // size 0x48
    char pad0[8];
    char *directory; // 0x08
    char *file;      // 0x0c
    char pad10[0x38];
};

// GLOBAL: LEGOINDY 0x00ad1d50
extern i32 Arcade;

#define PLAYER(object) ((Unklb1x004e0d90Player *)(object))
#define LEVEL (*(Unklb1x004e0d90Level **)((char *)WORLD + 0x12c))
#define ACTIVE_MISSION (MissionSys->missions[MissionSys->active_mission->index])
