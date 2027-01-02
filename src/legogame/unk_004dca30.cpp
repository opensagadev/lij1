// legogame/unk_004dca30.cpp: ported from lb1.

#include <new>
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <string.h>
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "legogame/worldmapdefaults.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static VuVec g_unk00918bd0(1.0f, 1.0f, 0.0f, 1.0f);
static f32 g_unk00918be0 = 0.075f;
static f32 g_unk00918be4 = 4.0f;
f32 g_unk009189c4 = 0.5f;
f32 g_unk009189c8 = 0.4f;
f32 g_unk009189cc = 2.0f;
f32 g_unk009189d0 = 1.0f;
f32 HudNameScale = 0.35f;
i32 HudNameBlue = 255;
i32 HudNameRed = 255;
i32 HudNameGreen = 255;
f32 HudNameWidth = 0.5f;
f32 HudNameWideWidth = 0.7f;
f32 HudNameOffsetX = 0.075f;
f32 HudNameOffsetY = -0.125f;
i32 HudPausePromptEnabled = 1;
f32 HudPausePromptOffsetY = -0.285f;
i32 HudPausePromptRed = 255;
i32 HudPausePromptGreen = 191;
f32 g_unk00918a14 = 0.25f;
f32 g_unk00918a20 = -0.4f;
f32 HudDropInX = 0.685f;
extern "C" {
    f32 MissionDropInAlpha = 0.5f;
}
f32 HudDropInScale = 0.35f;
extern "C" {
    f32 PANEL_COINX = 0.65f;
    f32 PANEL_COINY = 0.045f;
}
f32 g_unk00918a3c = 0.61f;
f32 g_unk00918a40 = 1.0f;
extern "C" {
    f32 PANEL_COINSCALE_END = 0.35f;
}
f32 g_unk00918a48 = 0.375f;
f32 PANEL_HITPOINTSX = 0.65f;
f32 PANEL_HEARTY = -0.045f;
f32 HEARTSIZE = 0.195f;
extern "C" {
    f32 STATSPOSY = 0.745f;
}
f32 g_unk00918a64 = 1.255f;
extern "C" {
    f32 MissionPlayerIconSize = 0.16f;
    f32 ICONX = 0.775f;
}
extern "C" {
    f32 PANEL_REDBRICKSCALE = 0.4f;
    f32 REDBRICKPOSX = 0.725f;
    f32 REDBRICKPOSY = -0.745f;
    f32 REDBRICKPOS2X = 1.275f;
    f32 REDBRICKPOS2Y = -1.255f;
}
f32 g_unk00918a84 = 0.05f;
f32 g_unk00918a88 = 0.8f;
f32 g_unk00918a8c = -0.75f;
f32 g_unk00918a90 = -0.75f;
extern "C" {
    f32 COINTOTAL_COINSIZE = 0.5f;
}
i32 g_unk00918acc[2] = {229, 229};
extern "C" {
    f32 g_unk00918b10 = -0.1f;
}

f32 g_unk009189d4 = 1222.0f;
f32 g_unk009189d8 = 1145.0f;
f32 g_unk00918b14 = 0.75f;
f32 g_unk00918b18 = 1.0f;
f32 g_unk00918b1c = 1.0f;
f32 g_unk00918b20 = 740.0f;
f32 g_unk00918b24 = 387.5f;
f32 g_unk00918a0c = -0.5f;
f32 g_unk00918a10 = 0.5f;
f32 g_unk00918a18 = -0.335f;
f32 g_unk00918a1c = -0.2f;
f32 g_unk00918a38 = -0.006f;
f32 g_unk00918a58 = 0.3f;
f32 g_unk00918a5c = 0.14f;
i32 g_unk00918a94 = 255;
i32 g_unk00918a98 = 255;
i32 g_unk00918a9c = 255;
i32 g_unk00918aa0 = 223;
i32 g_unk00918aa4 = 223;
i32 g_unk00918aa8 = 223;
f32 g_unk00918aac = 0.65f;
f32 g_unk00918ab0 = -0.1f;
f32 g_unk00918ab4 = 0.61f;
f32 g_unk00918ab8 = 0.375f;
f32 g_unk00918abc = 0.5f;
f32 g_unk00918ac4 = 0.05f;
f32 g_unk00965314 = -0.005f;
f32 CoinTotalTargetOffsetY = -0.1f;
f32 g_unk00943860 = 2e+06f;
i32 g_unk00918adc = 10;
f32 g_unk00918ae0 = 0.035f;
f32 g_unk00918ae4 = 0.1f;
f32 g_unk00918ae8 = 0.85f;
f32 g_unk00918aec = 0.85f;
f32 g_unk00918af0 = 0.47f;
f32 g_unk00918af4 = 0.2f;
f32 g_unk00918af8 = 0.6125f;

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
extern f32 g_unk009c1f34[];

extern variptr_u characterbuffer_ptr;
extern VARIPTR characterbuffer_base;

f32 Unk_InlineUser_004dcaf0(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_004dcb40(u32 c) {
    NuPrim2DAddCLR(c);
}

void Unk_InlineUser_004dcbd0(i32 cs) {
    NuPrimPushCoordSystemInline(cs);
}

void Unk_InlineUser_004dcbf0(void) {
    NuPrimPopCoordSystemInline();
}

// from lb1 legogame/unk_004dbbc0.cpp
i32 Unk_004dcc20(void) {
    return (*(i32 *)&characterbuffer_ptr) - (*(i32 *)&characterbuffer_base);
}

extern variptr_u characterbuffer_end;

// from lb1 legogame/unk_004dbbc0.cpp
i32 Unk_004dcc30(void) {
    return (*(i32 *)&characterbuffer_end) - (*(i32 *)&characterbuffer_base);
}

extern i32 g_unk00ad33f0;
extern i32 g_unk00ad33f4;

i32 FUN_004dcc40(void) {
    return g_unk00ad33f0 == 1 && g_unk00ad33f4 == 1;
}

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

struct WorldView04de700 {
    u8 pad0[0x124 - 0x0];
    i32 area_index;
    u8 pad128[0x12c - 0x128];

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

    u8 pad134[0x2ad0 - 0x134];
    char *level_objects;

    struct SplineSet {
        NUGSPLINE *camera_splines[24];
    } *splines;
};

extern "C" WORLDINFO_s *WORLD;

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
extern i32 MiniCutCam;
extern i32 g_unk009cae58;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct GAMECAMERA_s {
    SOCKPOSITION sock_position;
    NUMTX mtx;
    NUMTX target_mtx;
    NUMTX render_mtx;
    NUVEC shaken_right;
    NUVEC shaken_up;
    NUVEC dir;
    NUVEC position;
    NUVEC target;
    NUVEC blend_start_position;
    NUVEC desired_position;
    NUVEC blend_end_position;
    NUVEC blend_destination_position;
    NUVEC blend_start_target;
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;
    NUVEC blend_destination_target;
    NUVEC shake_offset;
    NUVEC shake_direction;
    NUVEC shake_target;
    i32 seek_override;
    f32 blend_time;
    f32 blend_duration;
    f32 blend_curve;
    f32 judder_time;
    f32 judder_duration;
    f32 shake_amplitude;
    f32 shake_intensity;
    f32 shake_decay;
    f32 shake_freq;
    f32 position_seek;
    f32 angle_seek;
    f32 pullback_target;
    f32 pullback;
    f32 lateral_target;
    f32 lateral;
    i32 pitch;

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll;
    u8 pad204[0x21c - 0x204];
    u16 blend_start_pitch;
    u16 desired_pitch;
    u16 blend_start_yaw;
    u16 desired_yaw;
    u16 blend_start_roll;
    u16 desired_roll;
    u8 judder_reverse;
    u8 judder_axis;
    u8 reset_blend;
    u8 blend_mode;
    i8 mode;
    i8 previous_mode;
    i8 previous_camera_mode;
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];
    f32 look_pitch_target;
    f32 look_yaw_target;
    f32 look_pitch;
    f32 look_yaw;
    f32 adjusted_pitch_offset;
    f32 adjusted_yaw_offset;
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
extern GameObject_s *player;
struct GAMEMESSAGE_s;
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player, GAMEMESSAGE_s *a, GAMEMESSAGE_s **b);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;
extern i32 SuperStory;
extern i32 ChallengeMode;
extern i32 NetPaused;
extern i32 screendump;
f32 CurrentHintAlpha(void);
extern f32 minikittime;
extern i32 g_unk00aca420;

struct Unk4dbe70Save {
    char pad0[0x77d8];

    struct {
        u8 true_hero_complete[2];
        char pad2[5];
        u8 red_brick_collected : 1;
        char pad8[4];
    } area_save[1];
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern i32 g_unk00aab22c;
extern i32 GAMEDEMO;
extern i32 FreePlay;
extern i32 g_unk00aab2e0;
extern i32 g_unk00ab086c;

struct Unk4dbe70Coins {
    i32 coins;
};

struct Unk4dbe70Pl {
    u8 pad0[0xb70 - 0x0];
    Unk4dbe70Coins *coin_packet;
    u8 padb74[0x11c8 - 0xb74];
    f32 hud_icon_timer;
};

extern GameObject_s *Player[8];
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type);
extern i16 g_unk009cd6ec;
extern i16 g_unk009cd6f0;
i32 MenuAutosaveBusyCheck(void);
void Arcade_UpdatePanel(i32 paused);
extern u16 g_unk009c8f2c[2];
extern f32 g_unk009c8f24[2];

void FUN_004dcd00(void);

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

// from lb1 legogame/unk_004dca30.cpp
static void GetHubPromptColour(i32 *red, i32 *green, i32 *blue) {
    *red = menu_flash != 0 ? g_unk00918aa0 : g_unk00918a94;
    *green = menu_flash != 0 ? g_unk00918aa4 : g_unk00918a98;
    *blue = menu_flash != 0 ? g_unk00918aa8 : g_unk00918a9c;
}

int PcInput_GetCtrlStringPlayer();
i32 GetMenuID();
extern f32 g_unk00943858;
extern f32 g_unk00943850;
extern "C" i32 PcInput_PortIsUC(i32 port);
i32 NuPadGetPort(i32 i);
void PcInput_SetCtrlStringPlayer(signed char v);
extern f32 g_unk0094384c;
extern f32 g_unk00943854;
extern struct TIMER_s g_unk00a90c38;
extern i32 g_unk00943840;
extern i32 g_unk00943834;
extern i32 g_unk00943844;
extern i32 g_unk00943838;
extern i32 g_unk00943848;
extern i32 g_unk0094383c;
i32 Text_ExpandButtonString(char *input, char *output);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

void Text_MakeScore(u32 score, char *text);
extern f32 g_unk00965308;
extern f32 HudCoinAdjustY;
extern f32 g_unk0096530c;

struct Unk004de2f0Obj {
    char pad0[0xe];
    u8 active;
    u8 padf;
};

extern i32 g_unk00918acc[2];
extern f32 text3d_width;
extern f32 g_unk00965310;
extern f32 g_unk00acd9c4[2];
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
extern i32 g_unk0096531c;
extern i32 g_unk009631d4;

void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions, f32 icon_phase, i32 red, i32 green, i32 blue);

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

extern f32 g_unk0094380c;
extern i32 SuperStoryEpisode;
void FUN_004dd510(f32 y, f32 time, f32 limit, i32 flag, i32 show_hours);
extern TIMER SuperStoryTimer;
extern i32 SuperStoryScore;
extern f32 g_unk0094385c;
extern i32 g_unk00aab248;

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {           // size 0xc
    f32 superstory_time_limit;   // 0x0
    i32 superstory_score_target; // 0x4

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u8 superstory_complete; // 0x8
            u8 reserved_0x9[3];     // 0x9
        };
    }; // 0x8
};

struct OPTIONSSAVE_s { // size 0xd
    u8 rumble[2];
    u8 dolby_surround;
    u8 sfx_volume;    // 0x3
    u8 music_volume;  // 0x4
    u8 master_volume; // 0x5
    u8 music_enabled; // 0x6
    u8 option7[4];    // 0x7
    u8 widescreen;    // 0xb
    u8 brightness;    // 0xc
};

struct SC_LEVELSAVE { // size 0x54, the minikits picked up in a level
    char minikit_names[10][8];
    u8 minikit_count; // 0x50
    u8 pad51[3];
};

struct GAMESAVE_s { // size 0x7e4c
    u8 b0;
    u8 adaptive_difficulty; // 0x01
    u8 b2;
    u8 b3;
    OPTIONSSAVE_s options;          // 0x04
    u8 pad11[3];                    // 0x11
    SC_LEVELSAVE levels[366];       // 0x14
    AREASAVE_s areas[72];           // 0x782c
    EPISODESAVE_s episodes[6];      // 0x7cac
    u32 shop_hints[3];              // 0x7cf4
    u32 shop_characters[4];         // 0x7d00
    u32 shop_cheats[2];             // 0x7d10
    u32 shop_gold_bricks[1];        // 0x7d18
    u8 pad7d1c[0x7d38 - 0x7d1c];    // 0x7d1c
    u32 coins;                      // 0x7d38
    u16 completion_points;          // 0x7d3c
    u8 gold_bricks;                 // 0x7d3e
    u8 pad7d3f;                     // 0x7d3f
    u8 hub_flags;                   // 0x7d40
    u8 b7bd9;                       // 0x7d41
    u8 pad7d42[2];                  // 0x7d42
    f32 game_time;                  // 0x7d44
    u8 customiser[2][0x38];         // 0x7d48
    u8 missions[0x64];              // 0x7db8
    u8 characters[0x7e4c - 0x7e1c]; // 0x7e1c
};

extern "C" GAMESAVE_s Game;
extern i32 g_unk00ab0870;

// from lb1 legogame/unk_004dbbc0.cpp
static i32 FUN_004de810(i32 source, i32 hide_target) {
    char text[64];
    char auxiliary[64];
    if (FadeSys.fade != 0.0f) {
        return 0;
    }
    if ((((WorldView04de700 *)WORLD)->f12c->flags & 2) == 0) {
        return 0;
    }
    f32 time = source == 2 ? statstime : cointotaltime;
    f32 y = (STATSPOSY - g_unk0094380c) * NuSinApprox((i32)(time * 16384.0)) + g_unk0094380c;
    y += g_unk00965314;
    g_unk00943860 = y;
    i32 red = 255;
    i32 green = 191;
    i32 blue = 0;
    i32 total;
    if (source == 1) {
        f32 neg = -y;
        PanelAddWobble(&neg);
        EPISODESAVE_s *ep = &Game.episodes[SuperStoryEpisode];
        FUN_004dd510(neg, SuperStoryTimer.time_elapsed, ep->superstory_time_limit, 0, 1);
        total = SuperStoryScore;
        u32 target = (u32)Game.episodes[SuperStoryEpisode].superstory_score_target;
        if (target > 0) {
            if (hide_target == 0) {
                Text_MakeScore(target, auxiliary);
                NuStrCpy(text, "(");
                NuStrCat(text, auxiliary);
                NuStrCat(text, ")");
                f32 s = 0.35f;
                Text3DEx(text, 0.0f, y + g_unk0094385c, 1.0f, s, s, s, 0, 255, 255, 255, 48);
            }
            if (SuperStoryScore > (u32)Game.episodes[SuperStoryEpisode].superstory_score_target) {
                red = 63;
                green = 255;
                blue = 31;
            }
        }
    } else {
        total = source == 2 ? g_unk00ab0870 : (i32)Game.coins;
    }
    CoinTotal_Draw(total, y, CoinTotalScale, 1, 1.0f, red, green, blue);
    return 1;
}

i32 Unk_InlineUser_004de810(i32 source, i32 hide_target) {
    return FUN_004de810(source, hide_target);
}

extern TIMER g_unk00a90c38;
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);

// from lb1 legogame/unk_004dbbc0.cpp
void FUN_004deae0(f32 x, f32 y, i32 count, i32 total, f32 scale_x, f32 scale_y, f32 alpha, u16 angle) {
    f32 fraction = (f32)(g_unk00918adc * count) / (f32)total;
    const i32 filled = (i32)fraction;
    fraction = NuFmod(fraction, 1.0f);
    i32 object = 220 - (i32)(g_unk00a90c38.time_elapsed_mod_seconds * 10.0);
    const f32 spacing = g_unk00918ae0 * g_unk00918ae8 * scale_y * NuSinApprox(angle + 16384);
    f32 cursor = (f32)(x - (g_unk00918adc - 1) * spacing * .5);
    for (i32 i = 0; i < g_unk00918adc; ++i) {
        if (count == total) {
            ++object;
            if (object > 220) {
                object = 211;
            }
        } else if (i < filled) {
            object = 220;
        } else if (i == filled) {
            object = (i32)(fraction * 9.0 + 211.0);
        } else {
            object = 211;
        }
        const f32 size = g_unk00918ae4 * g_unk00918ae8 * scale_x * scale_y;
        DrawPanel3DObject(cursor, y, (f32)((g_unk00918adc - i - 1) * .0010000000474974513 + 1.0), size, size, size, 0, 0, 0,
                          (nuhspecial_s *)(((WorldView04de700 *)WORLD)->level_objects + object * 16), 0, alpha);
        cursor += spacing;
    }
}

struct HeartSlot_004ded10 {
    f32 x, y, z;
    f32 scale;
    f32 alpha;
    i32 object;
};

extern i32 g_unk009ccadc;
extern i32 g_unk00ab3990;
extern i16 id_JGOONHELI;
struct Unk4208f0Level;
extern Unk4208f0Level *g_unk009ca870;
extern i32 g_unk009453e8;
extern f32 g_unk009606b0;

struct Save4_00434120 {
    i32 a;
    u8 music_volume;
    u8 master_volume;
    u8 music_enabled;
    u8 pad7[0xb - 0x7];
    u8 widescreen;
    u8 padc[0xf - 0xc];
};

extern Save4_00434120 TempOptions;
extern f32 g_unk00943874;

struct PanelOptions_004ded10 {
    u8 gap0[0xb - 0x0];
    u8 widescreen;
};
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern f32 g_unk009606b4;
extern f32 PANEL3DMULY;
extern struct TIMER_s g_unk00a90c38;
extern HeartSlot_004ded10 g_unk009606c8;
extern HeartSlot_004ded10 g_unk009606e0;
extern HeartSlot_004ded10 g_unk009606f8;
extern f32 PANEL3DMULX;
i32 DrawPanel3DObjectMtx(nuhspecial_s *special, numtx_s *matrix, float alpha);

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

extern "C" i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end, nuvec_s *a, i32 b);

// from lb1 legogame/unk_004dbbc0.cpp
i32 FUN_004df5e0(char *obj) {
    if (((WorldView04de700 *)WORLD)->f12c->flags & 0x800) {
        return 1;
    }
    for (i32 i = 19; i <= 23; ++i) {
        if (((WorldView04de700 *)WORLD)->splines->camera_splines[i] != 0) {
            if (OutSideSplineArea((NUVEC *)(obj + 0x80), (nugspline_s *)((WorldView04de700 *)WORLD)->splines->camera_splines[i], 0, 0, 0) ==
                0) {
                return 1;
            }
        }
    }
    return 0;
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

extern f32 g_unk00918afc;
extern f32 g_unk00918b00;
extern f32 g_unk00918b08;
extern f32 g_unk00918b0c;
extern f32 g_unk00918b04;
struct Unk_GameObject1144;
void FUN_00600cc0(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);

// from lb1 legogame/unk_004dbbc0.cpp
void FUN_004e10a0(i16 *targets, char *defeated, f32 *values, i32 count, f32 y_offset) {
    i32 row_counts[3];
    i32 row;
    i32 i;
    f32 size;
    f32 spacing;
    f32 offset;
    f32 x;
    f32 y;
    if (FadeSys.fade != 0.0f || count <= 0) {
        return;
    }
    memset(row_counts, 0, sizeof(row_counts));
    row = 0;
    for (i = 0; i < count; ++i) {
        if (targets[i] == -1) {
            ++row;
        } else {
            ++row_counts[row];
        }
    }
    size = g_unk00918afc * g_unk00918b00;
    spacing = g_unk00918b08 * g_unk00918b00;
    offset = g_unk00918b00 * g_unk00918b0c;
    x = (f32) - ((row_counts[0] - 1) * (f64)spacing * 0.5);
    y = g_unk00918b04 - offset;
    y += y_offset;
    row = 0;
    for (i = 0; i < count; ++i) {
        if (targets[i] == -1) {
            ++row;
            ++i;
            y += offset;
            x = (f32) - (row_counts[row] * (f64)spacing * 0.5);
            if ((((row_counts[row] - row_counts[row - 1] % 2) + row) & 1) == 0) {
                x = (f32)((f64)spacing * 0.5 + x);
            }
        }
        FUN_00600cc0(targets[i], x, y, 0.0f, size, 0xd1, values[i], values[i], 1, 0);
        x += spacing;
    }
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

extern "C" f32 COINTOTAL_COINSIZE;
extern f32 g_unk009c472c[2];

// from lb1 gameapi/unk_006334c0.cpp
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions, f32 icon_phase, i32 red, i32 green, i32 blue) {
    char text[32];
    f32 size;
    f32 x;
    Text_MakeScore((u32)total, text);
    size = g_unk00918abc * scale;
    Text3DEx(text, 0.0f, y + g_unk00918a38, 1.0f, size, size, size, 0, red, green, blue, (u8)(i32)(icon_phase * 128.0));
    size = COINTOTAL_COINSIZE * scale * NuSinApprox((i32)(icon_phase * 16384.0));
    if (WORLD->lev_objs[g_unk00918acc[0]].active != 0) {
        x = -(text3d_width * 0.5) - g_unk00918ac4 * scale;
        if (remember_positions != 0) {
            g_unk009c472c[0] = x;
        }
        DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0, &WORLD->lev_objs[g_unk00918acc[0]].special, 0, 1.0f);
    }
    i32 object = g_unk00918acc[1];
    if (WORLD->lev_objs[object].active != 0) {
        x = g_unk00918ac4 * scale + text3d_width * 0.5;
        if (remember_positions != 0) {
            g_unk009c472c[1] = x;
        } else {
            object = 0xe5;
        }
        DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0, &WORLD->lev_objs[object].special, 0, 1.0f);
    }
}

extern "C" GameObject_s *g_unk00aae220;
extern i32 g_unk009c4734;
extern u8 g_unk009b5593;
i32 GetMenuID(void);
i32 DrawPanel3DObjectMtx(nuhspecial_s *special, numtx_s *mtx, f32 alpha);

// Draws the hearts of a character, in two rows after a boss icon.
static void Panel_DrawHearts(GameObject_s *object, f32 x, f32 y, f32 scale, f32 size_factor, i32 alignment, f32 alpha, i32 pulse) {
    i32 rows;
    if (object->flags140c & 0x20000000) {
        rows = g_unk009c4734 != 0;
        g_unk009c4734 = 0;
    } else {
        rows = 0;
    }
    i32 icon = (object->p1158 != NULL) + 0xf6;
    if (WORLD->lev_objs[icon].active == 0) {
        return;
    }
    i32 current;
    i32 count;
    if (object->hitpoints > 0) {
        current = object->current_hp;
        count = object->hitpoints;
        if (g_unk00aae220 != NULL && (object->flags1fc & 0x80)) {
            i32 odd = count & 1;
            current = current / 2 + (odd && count == current ? 0 : current & 1);
            count = odd ? count / 2 + 1 : count / 2;
        }
    } else {
        count = 1;
        current = 1;
    }
    i32 dying = 0;
    if (rows != 0 && count < 2) {
        rows = 0;
    }
    if ((object->b24c == 0 || object->b24c == 1) && count > 1 && object->b257 != 0 && object->f1544 > 0.0f && object->f1544 < 1.0f) {
        dying = 1;
        current = (i32)((1.0f - object->f1544) * object->hitpoints);
    }
    f32 step = g_unk00918a58 * scale;
    if (GetMenuID() == 4) {
        if (g_unk009b5593 != 0) {
            step = g_unk00918aec * step;
        }
    } else if (Game_OptionsSave != NULL && Game_OptionsSave->widescreen != 0) {
        step = g_unk00918aec * step;
    }
    if (alignment == 0) {
        if (rows != 0) {
            x -= (count / 2 - 1) * step * 0.5;
        } else {
            x -= (count - 1) * step * 0.5;
        }
    } else if (alignment == 8) {
        step = -step;
    }
    nuvec_s position;
    nuvec_s size;
    nuvec_s scaled;
    numtx_s matrix;
    position.y = PANEL3DMULY * y;
    size.z = scaled.z = scale;
    f32 start_x = x;
    for (i32 i = 0; i < count; i++) {
        f32 heart_alpha;
        if (rows == 1 && i >= count / 2) {
            rows = 2;
            position.y -= g_unk00918a5c * scale;
            x = start_x;
        }
        position.z = 1.001f;
        size.x = size.y = scale;
        if (i < current) {
            heart_alpha = 1.0f;
            if (pulse != 0 && dying == 0 && current > 0 && i == current - 1) {
                f32 beat = i == 0 && current == 1 ? 0.5f : 0.2f;
                beat = beat - NuFmod(g_unk00a90c38.time_elapsed, 0.5f) * 2.0 * beat;
                beat = beat + 1.0;
                size.x *= beat;
                size.y *= beat;
                position.z = 0.999f;
            }
        } else {
            heart_alpha = 0.5f;
        }
        if (size_factor != 1.0f) {
            scaled.x = size.x * size_factor;
            scaled.y = size.y * size_factor;
            NuMtxSetScale(&matrix, &scaled);
        } else {
            NuMtxSetScale(&matrix, &size);
        }
        position.x = PANEL3DMULX * x;
        NuMtxTranslate(&matrix, &position);
        heart_alpha = heart_alpha * alpha > (f64)0.99f ? (f64)0.99f : heart_alpha * alpha;
        DrawPanel3DObjectMtx(&WORLD->lev_objs[icon].special, &matrix, heart_alpha);
        x += step;
    }
}

extern f32 g_unk00ac16a0;
extern f32 g_unk00918afc;
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);

static i32 Panel_DrawBossHearts(GameObject_s *object) {
    if (object != NULL && object->b257 == 0 && !(object->flags1fc & 0x80)) {
        if (g_unk00ac16a0 == 0.0f) {
            f32 alpha = statstime;
            DrawCharIcon(object->type15b0, 0.0f, g_unk00918af8, 0.0f, g_unk00918afc, 0xd1, alpha, alpha, 1, 0);
            Panel_DrawHearts(object, 0.0f, g_unk00918af0, g_unk00918af4, 1.0f, 0, alpha, 1);
            return 1;
        }
        g_unk009c4734 = 0;
    }
    return 0;
}

i32 Unk_InlineUser_004e0cd0(GameObject_s *object) {
    return Panel_DrawBossHearts(object);
}

extern f32 g_unk00918b08;
extern f32 g_unk00938a80;

void Panel_DrawCharIconRow(i16 *ids, u8 *dimmed, i32 count, i32 flags) {
    if (g_unk00ac16a0 == 0.0f && count > 0) {
        f32 alpha = statstime;
        f32 scale = g_unk00918afc;
        f32 spacing = g_unk00918b08;
        f32 time = SuperStory != 0 ? 1.0f : minikittime;
        i32 half = (count + 1) / 2;
        f32 columns = (f32)half;
        f32 left;
        f32 right;
        i32 angle = (i32)(time * -32768.0);
        if (count & 1) {
            f64 hidden = 1.0 - (NuCosApprox(-angle) + 1.0) * 0.5;
            left = 0.0f - (g_unk00918b08 * 0.5 + (f64)0.4f - columns * (f64)0.05f) * hidden;
            f32 steps = columns - 1.0f;
            right = ((f64)0.4f - g_unk00918b08 * 0.5 - steps * (f64)0.05f) * hidden + g_unk00918b08;
        } else {
            f64 offset = ((f64)0.4f - columns * (f64)0.05f) * (1.0 - (NuCosApprox(-angle) + 1.0) * 0.5);
            f32 centre = -g_unk00918b08 * 0.5;
            left = centre - offset;
            centre = g_unk00918b08 * 0.5;
            right = offset + centre;
        }
        alpha = (1.0f - CurrentHintAlpha()) * alpha;
        for (i32 i = 0; i < count; i++) {
            f32 icon_alpha = (dimmed[i] != 0 ? 0.25f : 1.0f) * alpha;
            if (i < half) {
                DrawCharIcon(ids[i], left, g_unk00938a80, 0.0f, scale, 0xd1, icon_alpha, icon_alpha, 1, (nuhspecial_s *)flags);
                left -= spacing;
            } else {
                DrawCharIcon(ids[i], right, g_unk00938a80, 0.0f, scale, 0xd1, icon_alpha, icon_alpha, 1, (nuhspecial_s *)flags);
                right += spacing;
            }
        }
    }
}

struct AREADATA_s {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x88 - 0x80];
    u16 challenge_trial_time; // 0x88
    u8 pad8a[0x90 - 0x8a];
    u32 true_hero_targets[2]; // 0x90
    u8 pad98[0xac - 0x98];
};

extern i32 newgamecam;
extern i32 g_unk00acc660;
extern i32 g_unk00aab244;
extern i16 g_unk009c50b0;
extern u16 g_unk009c1f3c[2];

void FUN_004dcd00(void) {
    f32 target;
    i32 freeplay;
    u32 maximum;
    i32 i;
    if ((WORLD->current_level->flags & 2) == 0) {
        return;
    }
    if (FadeSys.fade == 0.0f && CUTSTOPGAME == 0 && newgamecam == 0 &&
        !(WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0 && GameCam->mode == 4)) {
        target = 1.0f;
    } else {
        target = 0.0f;
    }
    statstime = SeekLinearF(statstime, target, FRAMETIME);
    if (SuperStory != 0) {
        DrawMiniKitTime = 0.0f;
        MiniKitScale = 1.0f;
        BuildUpScale = 1.0f;
        RedBrickScale = 1.0f;
        DrawBuildUpTime = 0.0f;
        builduptime = 0.0f;
        redbrickslidetime = 0.0f;
        DrawRedBrickTime = 0.0f;
    } else {
        if (ChallengeMode != 0) {
            DrawMiniKitTime = 2.0f;
        }
        if (DrawMiniKitTime > 0.0f) {
            DrawMiniKitTime -= FRAMETIME;
        }
        if (FadeSys.fade == 0.0f && CUTSTOPGAME == 0 && (Paused != 0 || NetPaused != 0 || DrawMiniKitTime > 0.0f) && screendump == 0) {
            target = 1.0f;
        } else {
            target = 0.0f;
        }
        if (ChallengeMode != 0) {
            f32 hint_alpha = CurrentHintAlpha();
            if (hint_alpha > 0.0f) {
                target *= 1.0f - hint_alpha;
            }
        }
        minikittime = SeekLinearF(minikittime, target, FRAMETIME);
        MiniKitScale = SeekLinearF(MiniKitScale, 1.0f, (f32)(5.0 * (f64)FRAMETIME));
        if (ChallengeMode != 0) {
            DrawBuildUpTime = 0.0f;
            builduptime = 0.0f;
            BuildUpScale = 1.0f;
            RedBrickScale = 1.0f;
            redbrickslidetime = 0.0f;
            DrawRedBrickTime = 0.0f;
        } else {
            if (DrawRedBrickTime > 0.0f) {
                DrawRedBrickTime -= FRAMETIME;
            }
            if (FadeSys.fade == 0.0f && CUTSTOPGAME == 0 &&
                (Paused != 0 || (NetPaused != 0 && (g_unk00acc660 != 0 || (WORLD->i124 != -1 && Game.areas[WORLD->i124].flags7 & 1))) ||
                 DrawRedBrickTime > 0.0f) &&
                screendump == 0) {
                target = 1.0f;
            } else {
                target = 0.0f;
            }
            redbrickslidetime = SeekLinearF(redbrickslidetime, target, FRAMETIME);
            RedBrickScale = SeekLinearF(RedBrickScale, 1.0f, (f32)(5.0 * (f64)FRAMETIME));
            if (DrawBuildUpTime > 0.0f) {
                DrawBuildUpTime -= FRAMETIME;
            }
            if (FadeSys.fade == 0.0f && CUTSTOPGAME == 0 &&
                (Paused != 0 || NetPaused != 0 || DrawBuildUpTime > 0.0f || g_unk00aab22c != 0) && screendump == 0) {
                target = 1.0f;
            } else {
                target = 0.0f;
            }
            builduptime = SeekLinearF(builduptime, target, FRAMETIME);
            freeplay = GAMEDEMO != 0 ? 0 : FreePlay;
            if (WORLD->area != 0 && (WORLD->area->flags & 0x10) != 0) {
                if ((g_unk00aab2e0 != 0 && Game.areas[WORLD->i124].done[freeplay] == 0) ||
                    (g_unk00aab2e0 == 0 && Game.areas[WORLD->i124].done[0] == 0 && Game.areas[WORLD->i124].done[1] == 0)) {
                    maximum = WORLD->area->true_hero_targets[freeplay];
                    if (maximum > 0) {
                        if (g_unk00aab22c == 0) {
                            g_unk00aab244 = 0;
                            if (Player[0] != 0 && ((struct COINPACKET_s *)Player[0]->score_multiplier) != 0) {
                                g_unk00aab244 = (i32)((struct COINPACKET_s *)Player[0]->score_multiplier)->coins;
                            }
                            if (Player[1] != 0 && ((struct COINPACKET_s *)Player[1]->score_multiplier) != 0) {
                                g_unk00aab244 += (i32)((struct COINPACKET_s *)Player[1]->score_multiplier)->coins;
                            }
                            if ((u32)g_unk00aab244 >= maximum) {
                                BuildUpScale = 2.5f;
                                g_unk00aab22c = 1;
                                AddFancyMessage(TTab[g_unk009c50b0], 0.0f, 0.0f, 1.0f, 1.0f, 1, 0);
                            }
                        }
                        BuildUpScale = SeekLinearF(BuildUpScale, 1.0f, (f32)(3.0 * (f64)FRAMETIME));
                    }
                }
            }
        }
    }
    if (SuperStory != 0 && (WORLD->current_level->flags & 0x2000) != 0) {
        DrawCoinTotalTime = 1.0f;
    }
    if (DrawCoinTotalTime > 0.0f) {
        DrawCoinTotalTime -= FRAMETIME;
    }
    if (FadeSys.fade == 0.0f && CUTSTOPGAME == 0 && (Paused != 0 || NetPaused != 0 || DrawCoinTotalTime > 0.0f) && screendump == 0) {
        target = 1.0f;
    } else {
        target = 0.0f;
    }
    cointotaltime = SeekLinearF(cointotaltime, target, FRAMETIME);
    CoinTotalScale = SeekLinearF(CoinTotalScale, 1.0f, (f32)(3.0 * (f64)FRAMETIME));
    if (WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0) {
        target = (Paused != 0 || NetPaused != 0) && MenuAutosaveBusyCheck() == 0 ? 1.0f : 0.0f;
        goldbricktime = SeekLinearF(goldbricktime, target, FRAMETIME);
    } else {
        goldbricktime = 0.0f;
    }
    Arcade_UpdatePanel(Paused != 0 || NetPaused != 0);
    if (Paused == 0 && NetPaused == 0) {
        g_unk009c1f3c[0] = (u16)(i32)((f64)g_unk009c1f3c[0] + (f64)FRAMETIME * 16384.0);
        g_unk009c1f3c[1] = (u16)(i32)((f64)g_unk009c1f3c[1] + (f64)FRAMETIME * 16384.0);
    }
    for (i = 0; i < 2; ++i) {
        target = 0.0f;
        if (Paused == 0 && Player[i] != 0 && Player[i]->f120c <= 0.0f) {
            target = 1.0f;
        }
        g_unk009c1f34[i] = SeekLinearF(g_unk009c1f34[i], target, FRAMETIME + FRAMETIME);
    }
}

void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0, i32 back0, i32 alternate0, i32 selecting0, i32 active1,
                           i32 select1, f32 alpha1, i32 other1, i32 back1, i32 alternate1, i32 selecting1) {
    if (FadeSys.fade != 0.0f) {
        return;
    }
    const i32 active[2] = {active0, active1};
    const i32 select[2] = {select0, select1};
    const i32 other[2] = {other0, other1};
    const i32 back[2] = {back0, back1};
    const i32 alternate[2] = {alternate0, alternate1};
    const f32 alpha[2] = {alpha0, alpha1};
    GetMenuID();
    const f32 max_width = g_unk00918ab8;
    const i32 selecting[2] = {-1, -1};
    const f32 spacing = g_unk00918ab0;
    const i32 last_device = PcInput_GetCtrlStringPlayer();
    for (i32 player = 0; player < 2; ++player) {
        const i32 is_uc = (u32)NuPadGetPort(player) <= 3;
        PcInput_SetCtrlStringPlayer(player);
        f32 y = STATSPOSY;
        i32 count = 0;
        if (select[player] != -1) {
            count = 1;
        }
        if (other[player] != -1) {
            count++;
        }
        if (back[player] != -1) {
            count++;
        }
        if (alternate[player] != -1) {
            count++;
        }
        if (selecting[player] != -1) {
            count++;
        }
        if (count == 5) {
            y = (f32)(spacing * 3.5 + y);
        } else if (count == 4) {
            y = (f32)(spacing * 2.5 + y);
        } else if (count == 3) {
            y = (f32)(spacing * 1.5 + y);
        } else if (count == 2) {
            y = (f32)(spacing * 0.5 + y);
        }
        f32 x;
        f32 x2;
        i32 align;
        if (player == 0) {
            x = -g_unk00918aac;
            align = 2;
            x2 = -g_unk00918ab4;
        } else {
            x = g_unk00918aac;
            align = 8;
            x2 = g_unk00918ab4;
        }
        const f32 scale =
            (f32)(NuSinApprox((u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * (f64)0.05f + 0.5);
        if (active[player] == 0) {
            continue;
        }
        y += spacing;
        char text[256];
        char label[256];
        if (select[player] != -1) {
            const i32 green = menu_flash != 0 ? 191 : 255;
            y -= spacing;
            NuStrCpy(text, "[[accept]]");
            if (!is_uc) {
                NuSPrintf(label, "%s ~0%s", TTab[select[player]], text);
                SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, 0, green, 0, max_width, 1, NULL, 0,
                            (u8)(i32)(alpha[player] * 128.0));
            } else {
                Text3DEx(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255, (u8)(i32)(alpha[player] * 128.0));
                SmartTextEx(TTab[select[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align, 0, green, 0, max_width, 1, NULL, 0,
                            (u8)(i32)(alpha[player] * 128.0));
            }
        }
        if (alternate[player] != -1) {
            y -= spacing;
            i32 red;
            i32 green;
            i32 blue;
            red = menu_flash != 0 ? g_unk00918aa0 : g_unk00918a94;
            green = menu_flash != 0 ? g_unk00918aa4 : g_unk00918a98;
            blue = menu_flash != 0 ? g_unk00918aa8 : g_unk00918a9c;
            Text_ExpandButtonString("[O]", text);
            if (!is_uc) {
                NuSPrintf(label, "%s ~0%s", TTab[alternate[player]], text);
                SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, green, blue, max_width, 1, NULL, 0,
                            (u8)(i32)(alpha[player] * 128.0));
            } else {
                Text3D(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255);
                SmartTextEx(TTab[alternate[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, green, blue, max_width, 1, NULL, 0, 128);
            }
        }
        if (other[player] != -1) {
            y -= spacing;
            const i32 red = menu_flash != 0 ? 192 : 255;
            const i32 green = menu_flash != 0 ? 143 : 191;
            Text_ExpandButtonString("[S]", text);
            if (!is_uc) {
                NuSPrintf(label, "%s ~0%s", TTab[other[player]], text);
                SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, green, 0, max_width, 1, NULL, 0,
                            (u8)(i32)(alpha[player] * 128.0));
            } else {
                Text3D(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255);
                SmartTextEx(TTab[other[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, green, 0, max_width, 1, NULL, 0,
                            (u8)(i32)(alpha[player] * 128.0));
            }
        }
        if (back[player] != -1) {
            const i32 red = menu_flash != 0 ? 191 : 255;
            y -= spacing;
            NuStrCpy(text, "[[back]]");
            if (!is_uc) {
                NuSPrintf(label, "%s ~0%s", TTab[back[player]], text);
                SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, 0, 0, max_width, 1, NULL, 0, (u8)(i32)(alpha[player] * 128.0));
            } else {
                Text3D(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255);
                SmartTextEx(TTab[back[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, 0, 0, max_width, 1, NULL, 0, 128);
            }
        }
        if (selecting[player] != -1) {
            y -= spacing;
            SmartTextEx(TTab[selecting[player]], x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, menu_flash != 0 ? 196 : 255, 0,
                        menu_flash != 0 ? 196 : 255, max_width, 1, NULL, 0, 128);
        }
    }
    PcInput_SetCtrlStringPlayer(last_device);
}

struct NUGSPLINE;

struct WORLDINFO_s;

struct NUGSPLINE;
struct nuvec_s;
struct WORLDINFO_s;

extern i32 g_unk009207e0;
extern i32 g_unk009cc2fc;

extern "C" {
    extern f32 HudBossIconScale;
    extern f32 MeleeRowsScale;
    extern f32 MeleeRowsYOffset;
    static f32 MeleeRowsSpacing = 0.15f;
    f32 MeleeRowsScale = 0.8f;
    f32 MeleeRowsY = 0.25f;
    f32 MeleeRowsYOffset = -0.175f;
    /* Melee target counter state. */
    static i8 meleeTarg_maxCount[4] = {0};
    static f32 meleeTarg_alpha[4] = {0};
    static f32 meleeTarg_flashTime[4] = {0};
    static i8 meleeTarg_localCount[4] = {0};
    static f32 meleeTarg_scaleSize[4] = {0};

    void DrawMeleeTargetsNumber(i16 *targets, u8 *counts, i32 count, u8 reset, nuhspecial_s *special) {
        char text[4];
        f32 icon_scale;
        f32 step;
        f32 text_offset;
        f32 x;
        f32 y;
        f32 alpha_target;
        i32 red;
        i32 green;
        i32 i;
        u8 target_count;
        if (count < 1 || count > 4) {
            return;
        }
        if (reset != 0) {
            memset(meleeTarg_localCount, 0, sizeof(meleeTarg_localCount));
            memset(meleeTarg_flashTime, 0, sizeof(meleeTarg_flashTime));
            memset(meleeTarg_scaleSize, 0, sizeof(meleeTarg_scaleSize));
            memset(meleeTarg_alpha, 0, sizeof(meleeTarg_alpha));
            memset(meleeTarg_maxCount, 0, sizeof(meleeTarg_maxCount));
            for (i = 0; i < count; i++) {
                target_count = counts[i];
                meleeTarg_localCount[i] = target_count;
                meleeTarg_maxCount[i] = target_count;
                meleeTarg_scaleSize[i] = 0.5f;
                meleeTarg_alpha[i] = 1.0f;
            }
            return;
        }
        if (FadeSys.fade != 0.0f) {
            return;
        }
        icon_scale = HudBossIconScale * MeleeRowsScale;
        step = MeleeRowsSpacing * MeleeRowsScale * 2.0f;
        text_offset = (f32)(MeleeRowsYOffset * MeleeRowsScale * 1.0099999904632568);
        x = (f32) - ((count - 1) * step * 0.5);
        y = (f32)(0.550000011920929 - MeleeRowsYOffset * 0.6000000238418579 * MeleeRowsScale);
        for (i = 0; i < count; i++) {
            NuSPrintf(text, "%i", meleeTarg_localCount[i]);
            if (counts[i] != meleeTarg_localCount[i] && meleeTarg_flashTime[i] == 0.0f) {
                meleeTarg_flashTime[i] = 0.01f;
            }
            if (meleeTarg_flashTime[i] != 0.0f) {
                meleeTarg_flashTime[i] += FRAMETIME;
                if (meleeTarg_flashTime[i] < 0.375) {
                    green = (i32)(meleeTarg_flashTime[i] / 0.375 * 255.0);
                    red = (i32)(255.0 - meleeTarg_flashTime[i] / 0.375 * 255.0);
                    meleeTarg_scaleSize[i] = SeekLinearF(meleeTarg_scaleSize[i], 0.0f, 0.1f);
                } else if (meleeTarg_flashTime[i] < 0.625f) {
                    green = 255;
                    red = 0;
                    meleeTarg_localCount[i] = counts[i];
                } else if (meleeTarg_flashTime[i] < 1.0f) {
                    green = (i32)(255.0 - (meleeTarg_flashTime[i] - 0.5) * 2.0 * 255.0);
                    red = (i32)((meleeTarg_flashTime[i] - 0.5) * 2.0 * 255.0);
                    meleeTarg_scaleSize[i] = SeekLinearF(meleeTarg_scaleSize[i], 0.5f, 0.1f);
                } else {
                    green = 0;
                    meleeTarg_flashTime[i] = 0.0f;
                    red = 255;
                    meleeTarg_scaleSize[i] = SeekLinearF(meleeTarg_scaleSize[i], 0.5f, 0.1f);
                }
            } else {
                green = 0;
                red = 255;
            }
            if (meleeTarg_localCount[i] > 0) {
                Text3D(text, x, y + text_offset, 0.0f, meleeTarg_scaleSize[i], meleeTarg_scaleSize[i], meleeTarg_scaleSize[i], 0, red,
                       green, 0);
            }
            alpha_target = (f32)meleeTarg_localCount[i] / (f32)meleeTarg_maxCount[i] * 2.0f;
            meleeTarg_alpha[i] = SeekLinearF(meleeTarg_alpha[i], alpha_target, 0.005f);
            if (special != NULL) {
                DrawCharIcon(targets[i], x, y, 0.0f, icon_scale, 0xd1, meleeTarg_alpha[i], meleeTarg_alpha[i], 1, special);
            } else {
                DrawCharIcon(targets[i], x, y, 0.0f, icon_scale, 0xd1, meleeTarg_alpha[i], meleeTarg_alpha[i], 1, NULL);
            }
            x += step;
        }
    }

    void DrawMeleeTargetsAlpha(i16 *targets, u8 *dimmed, f32 *values, i32 count) {
        f32 size;
        f32 spacing;
        f32 offset;
        f32 x;
        i32 i;
        if (FadeSys.fade != 0.0f || count <= 0) {
            return;
        }
        size = HudBossIconScale * MeleeRowsScale;
        spacing = MeleeRowsSpacing * 0.5 * MeleeRowsScale;
        offset = MeleeRowsYOffset * 0.5 * MeleeRowsScale;
        x = (f64)(1 - count) * spacing * 0.5;
        for (i = 0; i < count; ++i) {
            f32 y = (i & 1) != 0 ? offset + MeleeRowsY : MeleeRowsY - offset;
            if (values != NULL) {
                DrawCharIcon(targets[i], x, y, 0.0f, size, 0xd1, values[i], values[i], 1, NULL);
            } else {
                f32 alpha = dimmed[i] != 0 ? 0.25f : 1.0f;
                DrawCharIcon(targets[i], x, y, 0.0f, size, 0xd1, alpha, alpha, 1, NULL);
            }
            x += spacing;
        }
    }

    i32 NuSpecialExistsFn(nuhspecial_s *special);
    i32 TrueHeroBarActive(void);

    // from lb1 legogame/unk_004dbbc0.cpp
    void FUN_004e1a20(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count, void *normal, void *special) {
        u8 *flags = (u8 *)flags_;
        i32 i = 0;
        i32 has_special = 0;
        f32 y;
        f32 base;
        f32 x;
        f32 step;
        f32 icon_scale;
        if (FadeSys.fade == 0.0f && count > 0) {
            if (special != 0 && NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
                has_special = 1;
            }

            icon_scale = HudBossIconScale * MeleeRowsScale;
            step = MeleeRowsScale * MeleeRowsSpacing;
            base = STATSPOSY;
            y = base;
            if (((u32(*)())TrueHeroBarActive)() > 0) {
                f32 sine = NuSinApprox(0x4000 - (i32)(builduptime * -32768.0));
                y = (f32)((1.0 - (sine + 1.0) * 0.5) * ((f32)(g_unk00918b10 + STATSPOSY) - base) + base);
            }
            x = (f32)((1 - count) * step * 0.5);
            for (; i < count; i++) {
                if (alphas != 0) {
                    if (has_special != 0 && flags[i] != 0) {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, alphas[i], alphas[i], 1, (nuhspecial_s *)special);
                    } else {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, alphas[i], alphas[i], 1, (nuhspecial_s *)normal);
                    }
                } else {
                    f32 a = flags[i] != 0 ? 0.25f : 1.0f;
                    DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, a, a, 1, 0);
                    if (has_special != 0 && flags[i] != 0) {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, a, a, 1, (nuhspecial_s *)special);
                    } else {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, a, a, 1, (nuhspecial_s *)normal);
                    }
                }
                x += step;
            }
        }
    }

    f32 HudBossIconScale = 0.16f;
}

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

extern i32 VehicleArea;
extern i32 g_unk00ab0938;

// Starts with the FADEINFO_s handed to every fade.

struct GameObject_s;
void FUN_004e2000(GameObject_s *object, i32 alpha);
struct AISYS_s;

struct Unk432480World {
    u8 gap0[0x12c - 0x0];
    char *level;
    void *area;
    u8 gap134[0x2bc4 - 0x134];
    AISYS_s *aiSys;
};

extern i32 (*g_unk00ad1098)(void *obj);
extern f32 g_unk00a90cc0;

void FUN_004e2780(char *obj) {
    if (VehicleArea == 0 && g_unk00ac16a0 == 0.0f) {
        if ((*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
            (g_unk00ad1098 == 0 || !g_unk00ad1098(obj))) {
            if ((*(u32 *)(obj + 0x1374) & 0x400000) ||
                (*(f32 *)(obj + 0x11c8) > 0.0f && (*(f32 *)(obj + 0x11c8) >= 2.0f || NuFmod(*(f32 *)(obj + 0x11c8), 0.4f) >= (f64)0.2f))) {
                FUN_004e2000((GameObject_s *)obj, (i32)((g_unk00a90cc0 * (f64)0.2f + (f64)0.8f) * 128.0 * *(f32 *)(obj + 0x1368)));
            }
        }
    }
}

// from lb1 legogame/unk_00431950.cpp
void FUN_004e28b0(char *obj) {
    if (VehicleArea != 0) {
        return;
    }
    if (g_unk00ac16a0 == 0.0f && (*(u8 *)(obj + 0x1fc) & 0x80)) {
        if (*(f32 *)(obj + 0x11c8) > 0.0f) {
            if (*(f32 *)(obj + 0x11c8) >= 2.0f || NuFmod(*(f32 *)(obj + 0x11c8), 0.4f) >= (f64)0.2f) {
                FUN_004e2000((GameObject_s *)obj, 0x80);
                return;
            }
        }
        if (*(f32 *)(obj + 0x1368) > 0.0f && !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
            (g_unk00ad1098 == 0 || !g_unk00ad1098(obj))) {
            FUN_004e2000((GameObject_s *)obj, (i32)((g_unk00a90cc0 * (f64)0.2f + (f64)0.8f) * 128.0 * *(f32 *)(obj + 0x1368)));
        }
    }
}

struct Unk00acad34;

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active; // 0x24
    f32 f28;    // 0x28
    u8 pad2c[0x30 - 0x2c];
    f32 position[3]; // 0x30
    i32 unknown_3c[5];
    i32 angle; // 0x50
    i32 unknown_54[3];
};

struct Cust006130b0Obj {   // size 0x278
    u8 *saved;             // 0x00
    Unk00acad34 *chars;    // 0x04
    i32 unknown_08[8];     // 0x08
    f32 f28;               // 0x28
    i32 f2c[2];            // 0x2c
    i32 f34;               // 0x34
    f32 f38[2];            // 0x38
    i32 f40[2];            // 0x40
    i32 f48;               // 0x48
    u8 pad4c[0x7c - 0x4c]; // Unk672490View's selections
    i32 f7c;               // 0x7c
    u8 pad80[0xc8 - 0x80];
    i32 fc8[2];                          // 0xc8
    f32 mtx[32];                         // 0xd0, two matrices
    f32 f150[2][4];                      // 0x150
    i32 rot[6];                          // 0x170, two sets of angles
    f32 f188[2];                         // 0x188
    CustomiserRecord00acaec0 records[2]; // 0x190
    void *material;                      // 0x250
    u32 buffer_start;                    // 0x254
    u32 buffer;                          // 0x258
    u32 buffer_end;                      // 0x25c
    u32 load_state;                      // 0x260
    u8 pad264[0x270 - 0x264];
    f32 f270; // 0x270
    i32 f274; // 0x274

    Cust006130b0Obj();
};

extern "C" Cust006130b0Obj g_obj0093665c;

// from lb1 legogame/unk_004dbbc0.cpp
i32 Unk_004e2c60(void) {
    return g_obj0093665c.f34;
}

struct CHARDATA_004e29f0 { // size 0x48
    u8 pad0[0x8];
    char *dir;  // 0x08
    char *file; // 0x0c
    u8 pad10[0x16 - 0x10];
    i16 icon; // 0x16
    u8 pad18[0x48 - 0x18];
};

struct CHARSYS_004e29f0 {
    u8 pad0[0x20];
    CHARDATA_004e29f0 *char_data; // 0x20
};

struct GCDATA_004e29f0 { // size 0x1cc
    u8 pad0[0x1a0];
    u8 b1a0;
    u8 pad1a1[0x1cc - 0x1a1];
};

extern "C" CHARSYS_004e29f0 *apicharsys;
extern "C" GCDATA_004e29f0 *GCDataList;
extern f32 MissionPlayerIconSize;
extern i32 g_unk009361f8;
extern ADDGAMEMSG AddGameMsg_Default;
GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

void FUN_004e29f0(GameObject_s *object) {
    nuvec_s position;
    ADDGAMEMSG message;

    if (VehicleArea != 0 || FadeSys.fade != 0.0f) {
        return;
    }
    if ((object->flags1fc & 0x80) == 0 || (WORLD->current_level->flags & 0x800000) != 0 ||
        (g_unk00ad1098 != NULL && g_unk00ad1098(object))) {
        return;
    }
    if ((object->flags1410 & 0x400000) != 0 ||
        (object->f120c > 0.0f && (object->f120c >= 2.0f || NuFmod(object->f120c, 0.4f) >= (f64)0.2f))) {
        position.x = object->v80.x;
        position.y = object->top1528 * object->scale + object->position.y + 0.1f;
        position.z = object->v80.z;
        message = AddGameMsg_Default;
        message.position = &position;
        message.scale = MissionPlayerIconSize * 2.0f;
        message.c8 = 0.0f;
        message.b4e = 2;
        message.flags = 0x87;
        if (object->b24c == 1) {
            message.c8 += 0.002f;
        }
        message.icon = apicharsys->char_data[object->type15b0].icon;
        if (message.icon != -1 && GCDataList[object->type15b0].b1a0 == 0 && message.icon != g_unk009361f8) {
            message.icon++;
        }
        message.special = &WORLD->lev_objs[message.icon].special;
        AddGameMsg(&message);
        message.icon = object->b24c != 0 ? 0xcf : 0xd0;
        message.special = &WORLD->lev_objs[message.icon].special;
        AddGameMsg(&message);
    }
}

extern "C" CHARDATA_004e29f0 *CDataList;
extern char *g_unk00909960;

void FUN_004e2000(GameObject_s *object, i32 alpha) {
    nuvec_s position;
    nuvec_s total;
    nuvec_s min;
    nuvec_s max;
    ADDGAMEMSG message = AddGameMsg_Default;
    i32 icon;
    i32 red;
    i32 green;
    i32 blue;
    i32 count;
    i32 i;
    f32 depth;
    f32 scale;

    if (object->b24c == 0) {
        depth = 0.002f;
        red = 0;
        green = 0x7f;
        blue = 0xff;
        icon = 0xd0;
    } else {
        depth = 0.0f;
        red = 0x3f;
        green = 0xff;
        blue = 0;
        icon = 0xcf;
    }
    if (object->p1158 != NULL && object->p1158->b9db == 0x3b) {
        object = object->p1158;
    }
    position.x = object->upper_position.x;
    position.y = object->top1528 * object->scale + object->position.y + 0.05f;
    position.z = object->upper_position.z;
    if (object->flags1310 & 0x10) {
        min.x = object->collision_min.x - 1.0f;
        min.y = object->collision_min.y - 1.0f;
        min.z = object->collision_min.z - 1.0f;
        max.x = object->collision_min.x + 1.0f;
        max.y = object->collision_min.y + 1.0f;
        max.z = object->collision_min.z + 1.0f;
        total.z = 0.0f;
        total.x = 0.0f;
        total.y = object->v80.y;
        count = 0;
        for (i = 0; i < 20; i++) {
            if (object->p50->locator_present[i] != NULL &&
                !(total.x < min.x || total.x > max.x || total.y < min.y || total.y > max.y || total.z < min.z || total.z > max.z)) {
                count++;
                total.x += object->locator_mtx[i].m[12];
                total.z += object->locator_mtx[i].m[14];
                if (object->locator_mtx[i].m[13] > total.y) {
                    total.y = object->locator_mtx[i].m[13];
                }
            }
        }
        if (count > 0) {
            scale = 1.0f / count;
            position.x = (total.x * scale + position.x) * 0.5f;
            position.z = (total.z * scale + position.z) * 0.5f;
            position.y = (total.y + 0.05f + position.y) * 0.5f;
        }
    }
    message = AddGameMsg_Default;
    message.position = &position;
    message.red = red;
    message.green = green;
    message.blue = blue;
    message.c8 = depth;
    message.scale = 2.0f;
    message.b4e = 2;
    message.alpha = alpha;
    message.text = g_unk00909960;
    message.flags = 0x1087;
    AddGameMsg(&message);
    position.y += 0.1175f;
    message.text = NULL;
    message.flags = 0x11087;
    message.scale = MissionPlayerIconSize * 2.0f;
    message.icon = CDataList[object->type15b0].icon;
    if (message.icon != -1) {
        message.special = &WORLD->lev_objs[message.icon].special;
        AddGameMsg(&message);
    }
    message.icon = icon;
    message.special = &WORLD->lev_objs[message.icon].special;
    AddGameMsg(&message);
}

struct SfxThingManager_004e4550 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void Render(i32 pass); // 0x28
};

// The WorldMapBase of legogame/unk_00645200.cpp.
struct WorldMapBase_004e4550 {
    void FUN_006486c0(AREADATA_s *from, AREADATA_s *to, f32 time, i32 flags);
    void FUN_00647de0(f32 dt);

    u8 pad0[0x30];
    i32 mode; // 0x30
    i32 i34;  // 0x34
    u8 pad38[0x390 - 0x38];
    i32 fade_mode; // 0x390
    u8 pad394[0x3e8 - 0x394];
    f32 f3e8; // 0x3e8
    f32 f3ec; // 0x3ec
    u8 pad3f0[0x700 - 0x3f0];
    i32 i700; // 0x700
};

extern WorldMapBase_004e4550 g_unk00ad33c0;
extern "C" i32 g_unk0099561c;
extern i32 g_unk00915eb0;
extern "C" i32 StartupGameFlag0;
extern "C" LEVELDATA_s *STATUS_LDATA;
extern "C" LEVELDATA_s *TITLES_LDATA;
extern i32 g_unk00ace83c;
extern "C" f32 newgamealpha;
extern struct PrimMtl *g_unk00ac161c;
extern SfxThingManager_004e4550 *g_sfxThingManager;
extern "C" i32 NuRndrBeginScene(i32 flags);
extern "C" void NuRndrEndScene(void);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
extern "C" void SetQFont2D(void);
extern "C" void DrawPauseFade(void);
void FUN_00613100(f32 scale);
void DrawPanel(void);
void FUN_006cc500(u32 type, u32 flags, PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

static i32 WorldMapActive(void) {
    return g_unk0099561c == 0 && g_unk00915eb0 != 0;
}

static i32 WorldMapAllowed(void) {
    return WorldMapActive() && StartupGameFlag0 != 0;
}

// from lb1 batman/unk_004dbbc0.cpp
void FUN_004e4550(void) {
    bool show = WorldMapAllowed() && (WORLD->current_level == STATUS_LDATA || (WORLD->current_level->flags & 0x400) != 0);
    if (show && g_unk00ad33c0.mode != 1) {
        g_unk00ad33c0.FUN_006486c0(WORLD->area, WORLD->area, 0.0f, 0);
        f32 alpha = GAMEDEMO != 0 ? 1.0f : 0.8f;
        g_unk00ad33c0.f3ec = 0.0f;
        g_unk00ad33c0.f3e8 = alpha;
    }
    if (WorldMapActive() || WorldMapAllowed()) {
        if (((g_unk00ad33c0.mode == 1 && g_unk00ad33c0.fade_mode != 2 && g_unk00ad33c0.i34 != 1) ? show : true) &&
            (g_unk00ace83c == 0 || (g_unk00ad33c0.mode == 1 && g_unk00ad33c0.i34 == 1))) {
            NuRndrBeginScene(1);
            SetQFont2D();
            FUN_00613100(1.0f);
            g_unk00ad33c0.i700 = 0;
            g_unk00ad33c0.FUN_00647de0(FRAMETIME);
            NuRndrEndScene();
        }
    }
    NuRndrBeginScene(1);
    SetQFont2D();
    FUN_00613100(1.0f);
    NuRndrClear(0xe00, 0xff000000, 1.0f);
    DrawPauseFade();
    DrawPanel();
    FadeSys.Update();
    g_sfxThingManager->Render(0);
    NuRndrEndScene();
    FadeSys.Draw();
    if (WORLD != NULL && WORLD->current_level == TITLES_LDATA) {
        i32 colour = (i32)((1.0f - newgamealpha) * 255.0);
        NuRndrBeginScene(1);
        NuPrimPushCoordSystemInline(2);
        FUN_006cc500(16, 5, g_unk00ac161c);
        colour <<= 24;
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
        NuPrimFlushCount();
        NuPrimPopCoordSystemInline();
        NuRndrEndScene();
    }
}

struct MISSIONDATA_s {  // size 0x18
    i16 find_character; // 0x00
    u8 pad02[0x10 - 0x2];
    u16 time; // 0x10
    i8 index; // 0x12
    u8 pad13[0x18 - 0x13];
};

struct MISSIONSYS_s {
    MISSIONDATA_s *missions;       // 0x00
    MISSIONDATA_s *active_mission; // 0x04
    TIMER_s timer;                 // 0x08
};

struct PADDEVICE_004e2c70 {
    i32 device; // 0x00
};

struct GAMEPAD_s {                 // size 0x60
    PADDEVICE_004e2c70 *bound_pad; // 0x00
    u8 pad04[0x60 - 0x4];
};

struct STREAMSTATE_004e2c70 {
    i32 aborting;       // 0x00
    TIMER_s load_timer; // 0x04
};

struct MODEL_004e2c70 { // size 0x6c
    i16 model_id;       // 0x00
    u8 pad02[0x64 - 0x2];
    i32 geometry_size;  // 0x64
    i32 animation_size; // 0x68
};

struct MODELSYS_004e2c70 {
    u8 pad00[0x10];
    i32 loaded_model_count; // 0x10
    u8 pad14[0x18 - 0x14];
    MODEL_004e2c70 *models; // 0x18
};

struct LEVELPANEL_004e2c70 {
    u8 pad00[0x84];
    void (*draw_panel)(WORLDINFO_s *world); // 0x84
};

extern MISSIONSYS_s *MissionSys;
extern "C" nuvec_s v000;
extern "C" GameObject_s *Mission_FindTarget(MISSIONSYS_s *ms, u64 *mask);
extern "C" i32 GamePad_InputAllowed(i32 player, i32 check_active);
extern "C" void *pNuCam;
extern "C" void CutScene_DrawSubtitles(void);
extern "C" i32 waiting_for_level;
extern "C" i32 g_unk00aae250;
extern "C" f32 g_unk00aae254;
extern "C" LEVELDATA_s *LDataList;
extern i32 g_unk009c41a4;
extern i32 g_unk00accd60;
extern i32 bgGetProcActive(void);
extern AREADATA_s *ADataList;
extern GAMEPAD_s GamePad[64];
extern GameObject_s *g_unk009c473c;
extern GameObject_s *player2;
extern GameObject_s *player;
extern TIMER_s ChallengeTimer;
extern TIMER_s g_unk00a90c18;
extern f32 g_unk00918a64;
extern f32 g_unk00a90c70;
extern f32 g_unk00918a84;
extern f32 g_unk00918a88;
extern f32 g_unk00918a8c;
extern f32 g_unk00918a90;
extern f32 g_unk00acce0c;
extern i16 g_unk009c5420;
extern i32 FPSDISPLAY;
extern i32 dat_00acc984;
extern i32 editor_active;
extern i32 g_unk009c41ac;
extern i32 g_unk009c4398;
extern i32 g_unk009c43e0;
extern i32 g_unk00aab260;
extern i32 g_unk00ace994;
extern i32 g_unk00ace998;
extern i32 BonusWinner;
extern i32 screendump;
extern u32 g_unk00aab258;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern u8 MENUNORMALB;
extern char *apitxt_GAMESAVING;
extern char *g_txt_PC_CONTROLLERREMOVED;
extern variptr_u characterbuffer_base;
extern variptr_u characterbuffer_ptr;
extern variptr_u characterbuffer_end;
i32 FUN_00698390(void);
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
void Arcade_DrawPanel(i32 paused);
void DebrisDraw(i32 unused, i32 pass);
void DrawGameMessages(void);
void DrawMenu(i32 paused);
void FUN_004acf90(void);
void FUN_005b5530(nuvec_s *camera_position, nuvec_s *camera_right, nuvec_s *camera_direction);
void FUN_005f22a0(void);
void FUN_005fead0(void);
void GizmoSysPanelDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void Hint_Draw(i32 viewport);
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);
void Panel_Draw(i32 paused);
extern "C" void NuQFntPushCoordinateSystem(i32 system);
extern "C" void NuQFntPopCoordinateSystem(void);
void NuCameraSet(i32 camera);

// from lb1 batman/unk_004dbbc0.cpp
static i32 Unk_004dbdc0(void) {
    return characterbuffer_end.addr - characterbuffer_base.addr;
}

// from lb1 batman/unk_004dbbc0.cpp
static i32 Unk_004dbdb0(void) {
    return characterbuffer_ptr.addr - characterbuffer_base.addr;
}

// from lb1 batman/unk_004dbbc0.cpp
void DrawPanel(void) {
    nuvec_s coordinate_positions[8] = {v000, v000};
    char text[512];
    char bonus_score[128];
    char first_text[256];
    char second_text[256];
    u8 red;
    u8 green;
    f32 alpha;
    f32 remaining;
    f32 y;
    i32 paused;
    i32 player_index;
    i32 removed_controller;
    i32 menu = GetMenuID();
    SetQFont2D();
    if (CUTSTOPGAME == 0) {
        FUN_005b5530(&GameCam->position, &GameCam->shaken_right, &GameCam->dir);
    }
    if (screendump != 0) {
        paused = g_unk00aab260;
    } else {
        paused = Paused;
    }
    if (g_unk009c41ac != 0 && paused == 0 && (WORLD->current_level->flags & 2) != 0) {
        return;
    }
    const i32 loading_level = waiting_for_level;
    if (loading_level != -1) {
        if (g_unk009c41a4 != 0 && bgGetProcActive() != 0) {
            if (g_unk00aae250 != 0) {
                NuSPrintf(bonus_score, "Aborting ''%s''", LDataList[loading_level].name);
                red = 255;
                green = 0;
            } else {
                NuSPrintf(bonus_score, "Loading ''%s''", LDataList[loading_level].name);
                red = 0;
                green = 255;
            }
            Text3D(bonus_score, NuSinApprox((u16)(NuFmod(g_unk00aae254, 0.479f) / 0.479f * 65536.0)) * 0.035f,
                   NuSinApprox((u16)(NuFmod(g_unk00aae254, 0.43f) / 0.43f * 65536.0)) * 0.035f - STATSPOSY, 1.0f, 0.3f, 0.3f, 0.3f, 0, red,
                   green, 0);
        }
        if (g_unk00accd60 != 0) {
            goto draw_menu;
        }
    }
    removed_controller = -1;
    alpha = NuSinApprox((i32)(g_unk00a90c38.time_elapsed_mod_seconds * 65536.0)) * 0.25;
    if (Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 && GamePad_InputAllowed(0, 1) != 0 &&
        (WORLD->current_level == NULL || (WORLD->current_level->flags & 0xe0) == 0) && FUN_00698390() == 0) {
        removed_controller = GamePad->bound_pad->device;
        NuSPrintf(first_text, (char *)g_txt_PC_CONTROLLERREMOVED, removed_controller + 1, removed_controller + 1);
        SmartTextEx(first_text, 0.0f, 0.5f, 1.0f, 0.4f, 0.4f, 0.4f, 0, 63, 127, 255, 1.5f, 4, NULL, 0, (u8)((alpha + 0.75) * 128.0));
    }
    if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 && GamePad_InputAllowed(1, 1) != 0 &&
        (WORLD->current_level == NULL || (WORLD->current_level->flags & 0xe0) == 0) && FUN_00698390() == 0) {
        removed_controller = GamePad[1].bound_pad->device;
        NuSPrintf(second_text, (char *)g_txt_PC_CONTROLLERREMOVED, removed_controller + 1, removed_controller + 1);
        SmartTextEx(second_text, 0.0f, -0.5f, 1.0f, 0.4f, 0.4f, 0.4f, 0, 0, 255, 0, 1.5f, 4, NULL, 0, (u8)((0.75 - alpha) * 128.0));
    }
    if (removed_controller == -1) {
        if (WORLD->current_level == STATUS_LDATA || (WORLD->current_level->flags & 0x400) != 0) {
            if (((LEVELPANEL_004e2c70 *)WORLD->current_level)->draw_panel != NULL) {
                ((LEVELPANEL_004e2c70 *)WORLD->current_level)->draw_panel(WORLD);
            }
            if (GAMEDEMO != 0) {
                FUN_004acf90();
            }
            DrawGameMessages();
            goto draw_menu;
        }
        if (BonusWinner != -1) {
            goto draw_menu;
        }
        if (menu != 0x11 && menu != 0x12 && menu != 0x13 && menu != 0x10 && CUTSTOPGAME == 0) {
            i32 hide_target;
            if ((menu != 0xc || g_obj0093665c.f34 != 0) && (menu != 0xd || g_unk009c43e0 != 0) && menu != 0xe && menu != 8 && menu != 0xf) {
                Panel_Draw(paused);
            }
            if (dat_00acc984 != 0) {
                FUN_005f22a0();
            }
            if (g_unk00acce0c > 0.0f) {
                alpha = (NuSinApprox((i32)(NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.25f) * 4.0 * 65536.0)) * 0.25 + 0.75) *
                        g_unk00acce0c;
                SmartTextEx(TTab[g_unk009c5420], 0.0f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 255, 255, 1.7f, 1, NULL, 0,
                            (i32)(alpha * 96.0));
            }
            hide_target = g_unk009c473c != NULL ? Panel_DrawBossHearts(g_unk009c473c) : 0;
            if (WORLD->area != NULL && (WORLD->area->flags & 0x40) != 0) {
                FUN_004de810(0, hide_target);
            } else if (SuperStory != 0) {
                if ((WORLD->current_level->flags & 0x2000) != 0) {
                    FUN_004de810(1, hide_target);
                }
            } else if (BonusArea != 0) {
                if (Arcade != 0) {
                    Arcade_DrawPanel(Paused != 0 || NetPaused != 0);
                } else {
                    if ((WORLD->area->flags & 0x100) != 0 && FUN_004de810(2, hide_target) != 0 && g_unk00943860 != 2000000.0) {
                        f32 scale;
                        Text_MakeScore(g_unk00aab258, bonus_score);
                        NuStrCpy(text, "(");
                        NuStrCat(text, bonus_score);
                        NuStrCat(text, ")");
                        scale = 0.35f;
                        Text3DEx(text, 0.0f, CoinTotalTargetOffsetY + g_unk00943860, 1.0f, scale, scale, scale, 0, 255, 255, 255, 48);
                    }
                    if (FadeSys.fade == 0.0f && (WORLD->current_level->flags & 2) != 0) {
                        y = -((STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(statstime * 16384.0)) + g_unk00918a64);
                        PanelAddWobble(&y);
                        DrawSuperStoryTime(y, g_unk00a90c18.time_elapsed, Game.areas[WORLD->i124].challenge_trial_time, 0, 1);
                    }
                }
            } else if (ChallengeMode != 0) {
                remaining = (f32)ADataList[WORLD->i124].challenge_trial_time - ChallengeTimer.time_elapsed;
                if (remaining < 0.0f) {
                    remaining = 0.0f;
                }
                Text_MakeTime(remaining, 0, 1, 1, text);
                Text3D(text, 0.0f, (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(statstime * 16384.0)) + g_unk00918a64, 1.0f, 0.6f, 0.6f,
                       0.6f, 0, 255, 191, 0);
            } else if (Mission_Active(NULL) != NULL) {
                f32 panel_y = (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(statstime * 16384.0)) + g_unk00918a64;
                remaining = (f32)MissionSys->missions[MissionSys->active_mission->index].time - MissionSys->timer.time_elapsed;
                if (remaining < 0.0f) {
                    remaining = 0.0f;
                }
                Text_MakeTime(remaining, 0, 1, 1, text);
                Text3D(text, 0.0f, panel_y, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
                if (paused == 0) {
                    GameObject_s *target = Mission_FindTarget(MissionSys, NULL);
                    if (target != NULL && player != NULL) {
                        alpha = NuSinApprox((u16)(NuFmod(g_unk00a90c70, 0.5f) * 2.0f * 65536.0)) * 0.2f + 0.8f;
                        y = NuVecDistSqr(&player->v80, &target->v80, NULL);
                        if (player2 != NULL) {
                            f32 second = NuVecDistSqr(&player2->v80, &target->v80, NULL);
                            if (second < y) {
                                y = second;
                            }
                        }
                        y = NuFsqrt(y);
                        if (y > 10.0f) {
                            y = 10.0f;
                        }
                        alpha = (1.0 - y / 10.0) * alpha;
                        DrawCharIcon(MissionSys->missions[MissionSys->active_mission->index].find_character, 0.0f, 0.055f - panel_y, 0.0f,
                                     0.25f, 0xd1, alpha, alpha, 1, 0);
                    }
                }
            }
        }
    }
    if (FPSDISPLAY != 0) {
        NuSPrintf(text, "fps: %d", (i32)(1.0f / FRAMETIME));
        Text3D(text, 0.85f, -0.85f, 1.0f, 0.4f, 0.4f, 0.4f, 12, 255, 255, 255);
    }
    if (CUTSTOPGAME != 0) {
        FUN_005fead0();
        CutScene_DrawSubtitles();
    } else {
        if (((LEVELPANEL_004e2c70 *)WORLD->current_level)->draw_panel != NULL || (WORLD->current_level->flags & 2) != 0) {
            for (player_index = 0; player_index < 8; ++player_index) {
                if (Player[player_index] != NULL && (Player[player_index]->flags1fc & 0x80) != 0 && g_unk009c4398 != 0) {
                    NuSPrintf(text, "X:%.2f Y:%.2f Z:%.2f", Player[player_index]->position.x, Player[player_index]->position.y,
                              Player[player_index]->position.z);
                    Text3DEx(text, coordinate_positions[player_index].x, coordinate_positions[player_index].y, 1.0f, 0.4f, 0.5f, 0.5f, 0,
                             255, 191, 0, 48);
                }
            }
            if (g_unk00ace994 != 0) {
                u8 opacity;
                i32 index;
                u32 model_size;
                u32 anim_size;
                i32 level_used;
                i32 level_size;
                f32 used;
                f32 total;
                y = 0.0f;
                y -= -0.2f;
                used = (f32)(g_unk00ace998 > Unk_004dbdc0() ? g_unk00ace998 : Unk_004dbdb0());
                total = (f32)Unk_004dbdc0();
                if (used > total) {
                    red = 255;
                    green = 0;
                } else {
                    red = 0;
                    green = 255;
                }
                NuSPrintf(text, "Character Buffer Used: %.2fMB / %.2fMB", used / 1048576.0, total / 1048576.0);
                opacity = NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.25f) < 0.125f ? 0x50 : 0x30;
                SmartTextEx(text, 0.0f, y, 1.0f, 0.6f, 0.6f, 0.6f, 0, red, green, 0, 1.7f, 1, NULL, 0, opacity);
                y -= 0.1f;
                if (g_unk00ace998 > Unk_004dbdc0()) {
                    CHARDATA_004e29f0 *character =
                        &CDataList
                            [((MODELSYS_004e2c70 *)apicharsys)->models[((MODELSYS_004e2c70 *)apicharsys)->loaded_model_count - 1].model_id];
                    NuSPrintf(text, "Last Character Loaded: ''%s\\%s''", character->dir, character->file);
                } else {
                    NuStrCpy(text, "All Characters Loaded");
                }
                SmartTextEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, 0, 1.7f, 1, NULL, 0, opacity);
                y -= 0.1f;
                model_size = 0;
                anim_size = 0;
                for (index = 0; index < ((MODELSYS_004e2c70 *)apicharsys)->loaded_model_count; ++index) {
                    model_size += ((MODELSYS_004e2c70 *)apicharsys)->models[index].geometry_size;
                    anim_size += ((MODELSYS_004e2c70 *)apicharsys)->models[index].animation_size;
                }
                NuSPrintf(text, "Model Data Size: %.2fMB", (f32)model_size / 1048576.0);
                SmartTextEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, 0, 1.7f, 1, NULL, 0, opacity);
                y -= 0.1f;
                NuSPrintf(text, "Anim Data Size: %.2fMB", (f32)anim_size / 1048576.0);
                SmartTextEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, 0, 1.7f, 1, NULL, 0, opacity);
                y -= 0.1f;
                level_used = WORLD != NULL ? (i32)WORLD->buf104.addr - (i32)WORLD->buffer_start.addr : 0;
                level_size = WORLD != NULL ? (i32)WORLD->bufEnd108.addr - (i32)WORLD->buffer_start.addr : 0;
                NuSPrintf(text, "Level Buffer Used: %.2fMB / %.2fMB", level_used / 1048576.0, level_size / 1048576.0);
                y -= 0.1f;
                SmartTextEx(text, 0.0f, y, 1.0f, 0.6f, 0.6f, 0.6f, 0, red, green, 0, 1.7f, 1, NULL, 0, opacity);
            }
            DebrisDraw(paused, 4);
            if (removed_controller == -1 && ((LEVELPANEL_004e2c70 *)WORLD->current_level)->draw_panel != NULL) {
                ((LEVELPANEL_004e2c70 *)WORLD->current_level)->draw_panel(WORLD);
            }
            GizmoSysPanelDraw(WORLD->gizmoSys2b0c, WORLD, FRAMETIME);
            if (paused == 0) {
                Hint_Draw(-1);
                DrawGameMessages();
            }
        }
    }

draw_menu:
    if (removed_controller == -1) {
        if (editor_active == 0) {
            DrawMenu(paused);
        }
    }
    if (g_unk009c4728 != 0 && WORLD->lev_objs->active != 0) {
        f32 x = NuSinApprox((u16)(NuFmod(g_unk00a90c38.time_elapsed, 1.1f) / 1.1f * 65536.0)) * 0.005f + g_unk00918a8c;
        f32 bob = NuSinApprox((u16)(NuFmod(g_unk00a90c38.time_elapsed, 0.77f) / 0.77f * 65536.0) + 0x4000);
        DrawPanel3DObject(x, bob * 0.005f - 0.05f + g_unk00918a90, 1.0f, g_unk00918a84, g_unk00918a84, g_unk00918a84, 0, 0, 0,
                          &WORLD->lev_objs->special, 0, g_unk00918a88);
        NuQFntPushCoordinateSystem(3);
        Text3DEx(apitxt_GAMESAVING, -0.65f, -0.79f, 1.0f, 0.4f, 0.4f, 0.4f, 2, MENUNORMALR, MENUNORMALG, MENUNORMALB, 128);
        NuQFntPopCoordinateSystem();
    }
    g_unk009c4728 = 0;
    if (GameCam != NULL) {
        *(NUMTX *)pNuCam = GameCam->render_mtx;
    }
    NuCameraSet((i32)(NUMTX *)pNuCam);
}

struct ARCADE_MODE_004df7d0 {
    i16 *text;
    i32 target;
    u32 flags;
};

struct ARCADEITEM_004df7d0 {
    char pad0[0xc];
    i8 mode;
};

extern ARCADE_MODE_004df7d0 Arcade_Mode[];
extern ARCADEITEM_004df7d0 ArcadeItem;
extern char VersionName[64];
extern i32 pause_i_pad;
extern "C" i32 CUTSTOPGAME;
extern "C" i32 BonusArea;
extern "C" i32 HubCompletionPoints;
extern "C" f32 STATSPOSY;
extern f32 ICONX;
extern f32 MissionDropInAlpha;
extern f32 MissionPlayerIconSize;
extern f32 PANEL_COINX;
extern f32 PANEL_COINY;
extern f32 PANEL_COINSCALE_END;
extern f32 PANEL_REDBRICKSCALE;
extern f32 REDBRICKPOSX;
extern f32 REDBRICKPOSY;
extern f32 DoubleScoreTime;
extern i32 GOLDBRICKPOINTS;
extern i32 ONEPLAYERPOWERUPS;
extern u32 PickupFlickerFrame;
extern "C" i32 DoubleScore;
extern i32 StartupGameFlag0;
extern "C" i32 StartupGameFlag1;
extern TIMER_s JoinInTimer;
extern char *g_txt_GEN_PCPRESSSTARTP1;
extern char *g_txt_GEN_PCPRESSSTARTP2;
extern i32 g_unk00acc688[2];
extern i32 g_unk00acc66c;
extern i32 g_unk00acc678;
extern i32 g_unk00aab250[2];
extern i32 drawcharicon_i_panel;
extern f32 g_unk00918a14;
extern f32 g_unk00918a20;
extern f32 g_unk00918a24;
extern f32 g_unk00918a2c;
extern f32 g_unk00918a3c;
extern f32 g_unk00918a48;
extern f32 g_unk00918a4c;
extern f32 g_unk00918a50;
extern f32 g_unk00918a54;
extern f32 g_unk00918a64;
extern f32 g_unk00918a7c;
extern f32 g_unk00918a80;
extern f32 HudNameScale;
extern i32 HudNameRed;
extern i32 HudNameGreen;
extern i32 HudNameBlue;
extern f32 HudNameWidth;
extern f32 HudNameWideWidth;
extern f32 HudNameOffsetX;
extern f32 HudNameOffsetY;
extern i32 HudPausePromptEnabled;
extern f32 HudPausePromptOffsetY;
extern i32 HudPausePromptRed;
extern i32 HudPausePromptGreen;
extern i32 HudPausePromptBlue;
extern i16 g_unk009c5218;
i32 Arcade_GetMode(u32 *flags);
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
i32 GizmoPickup_NumberOfType(WORLDINFO_s *world, i32 type, u8 filter);
void DrawMiniKitCount(f32 time, f32 scale, i32 count, i32 max);
extern "C" i32 TrueHeroBarActive(void);
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 flags);
char *FUN_005b1990(i32 model, GameObject_s *object, char *buffer, i32 a4);
int FindGameMsgs(int type, int clear, int player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
i32 FUN_005dc710(i32 a);

// from lb1 legogame/unk_004dbbc0.cpp
void Panel_Draw(i32 paused) {
    f32 y;
    f32 x;
    f32 status_y;
    f32 base_alpha;
    u32 arcade_flags;
    i32 raised_hearts;
    i32 flash_alpha;
    i32 old_input_device;
    i32 player;
    i32 arcade;
    char text[256];
    char auxiliary[64];

    if (FadeSys.fade != 0.0f || (WORLD->current_level->flags & 2) == 0) {
        return;
    }
    arcade = Arcade_GetMode(&arcade_flags);
    status_y = (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(statstime * 16384.0)) + g_unk00918a64;
    raised_hearts = (WORLD->area != NULL && ((WORLD->area->flags & 0x40) != 0 || (WORLD->area->flags & 0x100) != 0)) || SuperStory != 0 ||
                    ChallengeMode != 0 || Mission_Active(NULL) != NULL || arcade == 0;
    GetMenuID();
    flash_alpha = (i32)(NuSinApprox((u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 16.0 + 96.0);
    if (paused != 0 && VersionName[0] != 0) {
        Text3DEx(VersionName, -0.85f, status_y + g_unk00918a20, 1.0f, 0.3f, 0.3f, 0.3f, 2, 255, 255, 255, flash_alpha);
    }
    old_input_device = PcInput_GetCtrlStringPlayer();
    for (player = 0; player < 2; ++player) {
        GameObject_s *object;
        i32 alignment;
        i32 frame_model;
        i32 visible;
        i32 icon_alpha;
        f32 alpha;
        PcInput_SetCtrlStringPlayer(player);
        object = Player[player];
        if (object != NULL) {
            base_alpha = paused != 0 && player != pause_i_pad && (object->flags1fc & 0x80) != 0 ? 0.5f : 1.0f;
            if (player == 0) {
                alignment = 2;
                x = -ICONX;
                frame_model = 0xd0;
            } else {
                alignment = 8;
                x = ICONX;
                frame_model = 0xcf;
            }
            alpha = (object->flags1fc & 0x80) != 0 ? 1.0f : MissionDropInAlpha;
            alpha *= base_alpha;
            icon_alpha = (i32)(alpha * 128.0);
            drawcharicon_i_panel = player;
            visible = object->f120c <= 0.0f || (object->f120c < 2.0f && NuFmod(object->f120c, 0.4f) < (f64)0.2f);
            DrawCharIcon(object->p1158 != NULL ? object->p1158->type15b0 : object->type15b0, x, status_y, 0.0f, MissionPlayerIconSize,
                         frame_model, alpha, alpha, visible, 0);
            if (player == 0) {
                x = -(HudNameOffsetX + ICONX);
            } else {
                x = HudNameOffsetX + ICONX;
            }
            if ((object->flags1fc & 0x80) != 0 &&
                (paused != 0 || (object->f120c > 0.0f && object->f120c < 2.0f && NuFmod(object->f120c, 0.4f) < (f64)0.2f))) {
                y = status_y + HudNameOffsetY;
                i32 name_alpha = (i32)(base_alpha * 128.0);
                f32 width = Game.options.widescreen != 0 ? HudNameWideWidth : HudNameWidth;
                SmartTextEx(FUN_005b1990(-1, object, auxiliary, 1), x, y, 1.0f, HudNameScale, HudNameScale, HudNameScale, alignment | 1,
                            HudNameBlue, HudNameRed, HudNameGreen, width, 2, NULL, 0, name_alpha);
            }
            if (HudPausePromptEnabled != 0 && paused != 0 && player == pause_i_pad) {
                f32 width = Game.options.widescreen != 0 ? HudNameWideWidth : HudNameWidth;
                SmartTextEx(TTab[g_unk009c5218], x, status_y + HudPausePromptOffsetY, 1.0f, HudNameScale, HudNameScale, HudNameScale,
                            alignment | 1, HudPausePromptRed, HudPausePromptGreen, HudPausePromptBlue, width, 1, NULL, 0, flash_alpha);
            }
            if ((StartupGameFlag1 != 0 || StartupGameFlag0 != 0) && paused == 0 && FadeSys.fade == 0.0f && (object->flags1fc & 0x80) != 0) {
                if (ONEPLAYERPOWERUPS != 0 && object->f1278 > 0.0f) {
                    if (FindGameMsgs(8, 0, object->b24c, NULL, NULL) == 0) {
                        if (object->f1278 >= 3.0f || PickupFlickerFrame % 6 < 3) {
                            DrawPanel3DObject(player == 0 ? -ICONX : ICONX, FUN_004dcc60(player) + status_y, 1.0f, g_unk00918a14,
                                              g_unk00918a14, g_unk00918a14, 0, g_unk009c1f3c[player], 0, &WORLD->lev_objs[0xfd].special, 0,
                                              1.0f);
                            DrawPanel3DObject(player == 0 ? -ICONX : ICONX, FUN_004dcc60(player) + status_y, 1.0f, g_unk00918a14,
                                              g_unk00918a14, g_unk00918a14, 0, g_unk009c1f3c[player], 0, &WORLD->lev_objs[0xfe].special, 0,
                                              1.0f);
                        }
                    }
                } else {
                    u32 multiplier = FUN_005dc710(1);
                    if ((DoubleScore & (1 << player)) != 0) {
                        multiplier *= 2;
                    }
                    if (multiplier > 1) {
                        NuSPrintf(text, "x%i", multiplier);
                        Text3DEx(text, player == 0 ? -ICONX : ICONX, status_y + HudPausePromptOffsetY, 1.0f, 0.3f, 0.35f, 0.35f, 1, 255, 0,
                                 255, flash_alpha);
                    }
                }
            }
            if ((object->flags1fc & 0x80) != 0) {
                x = player == 0 ? -g_unk00918a4c : g_unk00918a4c;
                if (raised_hearts != 0) {
                    y = status_y;
                } else {
                    y = status_y + g_unk00918a50;
                }
                Panel_DrawHearts(object, x, y, g_unk00918a54, 1.0f, alignment, alpha, 1);
            } else if (paused == 0 && CUTSTOPGAME == 0) {
                y = NuFmod(JoinInTimer.time_elapsed, 1.5f) >= 0.5f ? MissionDropInAlpha : 0.0f;
                i32 drop_alpha = (i32)(y * 128.0);
                if (drop_alpha > 0) {
                    x = player == 0 ? -g_unk00918a24 : g_unk00918a24;
                    if (raised_hearts != 0) {
                        y = status_y;
                    } else {
                        y = status_y + g_unk00918a50;
                    }
                    SmartTextEx(player == 0 ? g_txt_GEN_PCPRESSSTARTP1 : g_txt_GEN_PCPRESSSTARTP2, x, y, 1.0f, g_unk00918a2c, g_unk00918a2c,
                                g_unk00918a2c, alignment, 255, 255, 255, 0.375f, 1, NULL, 0, drop_alpha);
                }
            }
            if (raised_hearts == 0) {
                COINPACKET_s *packet;
                i32 model;

                if ((arcade_flags & 2) != 0) {
                    f32 scale;
                    NuSPrintf(text, "%i/%i", g_unk00acc688[player], Arcade_Mode[ArcadeItem.mode].target);
                    base_alpha = player == 0 ? -g_unk00918a3c : g_unk00918a3c;
                    x = player == 0 ? -PANEL_COINX : PANEL_COINX;
                    scale = ((struct COINPACKET_s *)object->score_multiplier)->scale * g_unk00918a48;
                    y = status_y + PANEL_COINY;
                    Text3DEx(text, base_alpha, y + g_unk00918a38, 1.0f, scale, scale, scale, alignment, 255, 191, 0, icon_alpha);
                    model = 56;
                    if (WORLD->lev_objs[model].active != 0) {
                        packet = ((struct COINPACKET_s *)object->score_multiplier);
                        scale = packet->scale * PANEL_COINSCALE_END;
                        DrawPanel3DObject(x, y, 1.0f, scale, scale, scale, 0, 0, 0, &WORLD->lev_objs[model].special, 0, alpha);
                    }
                } else if (((struct COINPACKET_s *)object->score_multiplier) != NULL) {
                    f32 scale;
                    Text_MakeScore(((struct COINPACKET_s *)object->score_multiplier)->coins, text);
                    base_alpha = player == 0 ? -g_unk00918a3c : g_unk00918a3c;
                    x = player == 0 ? -PANEL_COINX : PANEL_COINX;
                    scale = ((struct COINPACKET_s *)object->score_multiplier)->scale * g_unk00918a48;
                    y = status_y + PANEL_COINY;
                    Text3DEx(text, base_alpha, y + g_unk00918a38, 1.0f, scale, scale, scale, alignment, 255, 191, 0, icon_alpha);
                    packet = ((struct COINPACKET_s *)object->score_multiplier);
                    model = (i16)packet->lastcoin;
                    if (model >= 225 && model <= 228) {
                        model -= 4;
                    } else if (model >= 233 && model <= 236) {
                        model -= 4;
                    } else if (model >= 241 && model <= 244) {
                        model -= 4;
                    } else if (model >= 258 && model <= 261) {
                        model += 4;
                    }
                    if (WORLD->lev_objs[model].active != 0) {
                        scale = packet->scale * PANEL_COINSCALE_END;
                        DrawPanel3DObject(x, y, 1.0f, scale, scale, scale, 0, 0, 0, &WORLD->lev_objs[model].special, 0, alpha);
                    }
                }
            }
        }
    }
    if (MenuAutosaveBusyCheck() == 0) {
        if (WORLD->area != NULL) {
            u32 maximum = TrueHeroBarActive();
            if (maximum > 0) {
                status_y = (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(builduptime * 16384.0)) + g_unk00918a64;
                y = status_y + PANEL_COINY;
                FUN_004deae0(0.0f, y, g_unk00aab22c != 0 ? maximum : g_unk00aab244, maximum, 1.0f, BuildUpScale, 1.0f, 0);
            }
            if (SuperStory == 0) {
                if (Mission_Active(NULL) == NULL && Arcade == 0 &&
                    ((WORLD->area->flags & 0x10) != 0 ||
                     ((WORLD->current_level->flags & 0x200) != 0 && GizmoPickup_NumberOfType(WORLD, 4, 0) > 0))) {
                    if (ChallengeMode != 0) {
                        DrawMiniKitCount(minikittime, MiniKitScale, g_unk00acc678, 10);
                    } else {
                        DrawMiniKitCount(minikittime, MiniKitScale, g_unk00acc66c, 10);
                    }
                }
                if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(NULL) == NULL && Arcade == 0 &&
                    (WORLD->area->flags & 0x10) != 0 && (g_unk00acc660 == 2 || (Game.areas[WORLD->i124].flags7 & 1) != 0) &&
                    redbrickslidetime > 0.0f) {
                    y = NuSinApprox((i32)(redbrickslidetime * 16384.0));
                    f32 brick_x = (REDBRICKPOSX - g_unk00918a7c) * y + g_unk00918a7c;
                    status_y = (REDBRICKPOSY - g_unk00918a80) * y + g_unk00918a80;
                    u16 angle = (u16)(0x1555 - (u16)(i32)(-(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25) * 65536.0));
                    y = PANEL_REDBRICKSCALE * RedBrickScale;
                    DrawPanel3DObjectNoAlpha(brick_x, status_y, 1.0f, y, y, y, (u16)(i32)(NuSinApprox(angle * 2) * 1820.0), angle, 0,
                                             &WORLD->lev_objs[0xff].special, 2);
                }
            }
        }
        if (DoubleScoreTime > 0.0f) {
            FUN_004df6e0(DoubleScoreTime);
        }
    }
    if (BonusArea != 0 && WORLD->area != NULL && (WORLD->area->flags & 0x104) == 4) {
        FUN_004df250(status_y, Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0,
                     Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0, 1.0f, Arcade != 0 ? g_unk00ad1d40 : g_unk00aab250);
    }
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40) != 0 && goldbricktime > 0.0f) {
        if (GOLDBRICKPOINTS > 0) {
            y = (-STATSPOSY - -g_unk00918a64) * NuSinApprox((i32)(goldbricktime * 16384.0)) - g_unk00918a64;
            Hub_DrawImportantBrick(0x100, 0.0f, y, 1.0f, Game.gold_bricks, GOLDBRICKPOINTS);
        } else {
            NuSPrintf(text, "%.1f%%", (f32)(Game.completion_points * 100) / HubCompletionPoints);
            f32 percent_y = dat_00acc984 != 0 ? 0.1f : 0.0f;
            flash_alpha = (i32)(NuSinApprox((i32)(goldbricktime * 16384.0)) * 96.0);
            Text3DEx(text, 0.0f, percent_y - STATSPOSY, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 255, 255, flash_alpha);
        }
    }
    PcInput_SetCtrlStringPlayer(old_input_device);
}
