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
#include "lb1/legogame/leveldata_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00918a0c = -0.5f;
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
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon, i32 unused);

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
                DrawCharIcon(ids[i], left, g_unk00938a80, 0.0f, scale, 0xd1, icon_alpha, icon_alpha, 1, flags);
                left -= spacing;
            } else {
                DrawCharIcon(ids[i], right, g_unk00938a80, 0.0f, scale, 0xd1, icon_alpha, icon_alpha, 1, flags);
                right += spacing;
            }
        }
    }
}

struct AREADATA_s {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x90 - 0x80];
    u32 true_hero_targets[2]; // 0x90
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

struct AREADATA_s;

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
