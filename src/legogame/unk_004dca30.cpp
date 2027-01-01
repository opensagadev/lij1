// legogame/unk_004dca30.cpp: ported from lb1.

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

SAGA_DEFINE_VUVEC_CONSTANTS()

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

extern variptr_u characterbuffer_ptr;
extern VARIPTR characterbuffer_base;

f32 Unk_InlineUser_004dcaf0(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_004dcb10(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_004dcb10(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_004dcb10(v, x, y, z, w);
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

extern i32 g_unk00918acc[1];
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

extern f32 g_unk0094380c;
extern f32 g_unk00965314;
extern f32 g_unk00943860;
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

extern i32 g_unk00918adc;
extern TIMER g_unk00a90c38;
extern f32 g_unk00918ae0;
extern f32 g_unk00918ae8;
extern f32 g_unk00918ae4;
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
