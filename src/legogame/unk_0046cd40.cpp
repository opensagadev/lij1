// legogame/unk_0046cd40.cpp: ported from lb1.

#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include "lb1/gameapi/sfx_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nustring.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legogame/gamehint.cpp
f32 CurrentHintAlpha(void) {
    f32 alpha;
    f32 fade_start;
    if (hintsys.active_hint == NULL) {
        return 0.0f;
    }
    alpha = 1.0f;
    if (hintsys.active_hint->display_duration > 0.0f) {
        fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
        if (hintsys.display_elapsed >= fade_start) {
            alpha = 1.0f - (hintsys.display_elapsed - fade_start) / (hintsys.active_hint->display_duration - fade_start);
            if (alpha <= 0.0f) {
                alpha = 0.0f;
            }
        }
    }
    return alpha * hintsys.alpha;
}

extern u32 g_unk009bc550;

extern i32 FreePlay;
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct LevelData004afd60;

struct Unk434000Obj {
    char pad0[0x12c];
    LevelData004afd60 *level;
};

extern LEVELDATA_s *TITLES_LDATA;
extern i32 g_unk009cae58;

// from lb1 legogame/unk_00431950.cpp
i32 FUN_0046cf20(void) {
    Unk434000Obj *obj = (Unk434000Obj *)WorldInfo_CurrentlyActive();
    if (obj != 0) {
        if (obj->level == ((LevelData004afd60 *)TITLES_LDATA) && FreePlay == 0) {
            return 1;
        }
    }
    return 0;
}

extern i32 g_unk00960578;
extern GameObject_s *player;
extern GameObject_s *player2;

// from lb1 gameapi/gamelib/terrain.c
void Unk_0046d0e0(void) {
    g_unk009bc550 = 0;
}

extern f32 g_unk009c61ec;
extern f32 g_unk0093d774;
extern i32 g_unk00965318[];
extern i32 g_unk0096531c;
extern f32 g_unk009c61f0;
extern f32 g_unk0093d778;
extern f32 g_unk009c61f4;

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
extern f32 ICONX;
extern char **TTab;
void Batman_Text_ExpandAllButtonStrings(char *src, char *dst);
extern struct TIMER_s g_unk00a90c38;
extern u8 g_unk00960ed8[62][3];
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 SmartTextLongestWidth;
extern i32 g_unk009631e0;
extern i32 g_unk009631e4;
extern i32 g_unk009631e8;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

static void VuVecSet_0046d720(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

static void Unk_lb1x00478190(void) {
}
struct IndexEntryView;
void edSpline_RegisterSplineTypes(struct IndexEntryView *entries);

struct IndexEntryView {
    char *name; // 0x00
    i32 *idx;   // 0x04
};

extern IndexEntryView dat_lb1x0093c674[5];
extern i32 g_unk00ad2c74;
extern i32 dat_lb1x009c51d8[4];
extern i32 dat_00ad2c68;
extern i32 g_unk00ad2c70;
extern i32 g_unklb1x00ad0fd4;

// from lb1 batman/status_unk.cpp
void Status_LoadVec(void) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_lb1x00478190();
    }
    edSpline_RegisterSplineTypes(dat_lb1x0093c674);
    g_unk00ad2c74 = dat_lb1x009c51d8[1];
    dat_00ad2c68 = dat_lb1x009c51d8[2];
    g_unk00ad2c70 = dat_lb1x009c51d8[0];
    g_unklb1x00ad0fd4 = dat_lb1x009c51d8[3];
}

void Unk_InlineUser_0046d720(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0046d720(v, x, y, z, w);
}

f32 Unk_InlineUser_0046d7f0(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_0046d810(f32 a, f32 b) {
    return NuFdiv(a, b);
}

f32 Unk_InlineUser_0046d860(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_0046d920(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_0046d940(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0046d940(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0046d940(v, x, y, z, w);
}

// from lb1 legogame/unk_004782f0.cpp
i32 Unk_0046d9f0(void) {
    return 0;
}

struct Unk478810Obj {
    u8 gap0[0x80 - 0x0];
    u8 b80;
};

struct Unk478810Ent {
    u16 w[12];
    u8 b18;
    u8 b19;
    u8 b1a;
    u8 flags1b;
};
struct EDATA_s;
extern EDATA_s *EDataList;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

struct Unk0046e0b0Episode { // size 0x1c
    i16 unk_00[2];
    i16 areas[12]; // 0x04
};

struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;

// from lb1 legogame/unk_004782f0.cpp
void FUN_0046e0b0(Unk478810Obj *obj) {
    i32 k;
    i32 i;
    i32 n;
    if (obj == 0) {
        return;
    }
    n = EPISODECOUNT;
    i = 0;
    k = -1;
    for (; i < n; i++) {
        if (((Unk478810Ent *)EDataList)[i].flags1b & 1) {
            k++;
            if ((i16)((Unk478810Ent *)EDataList)[i].w[((Unk478810Ent *)EDataList)[i].b19 + 1] == obj->b80) {
                i32 j = -1;
                for (i = 0; i < n; i++) {
                    if (((Unk478810Ent *)EDataList)[i].flags1b & 2) {
                        j++;
                        if (j == k) {
                            ((u8 *)&Game)[((Unk0046e0b0Episode *)EDataList)[i].areas[0] * 16 + 0x782e] = 1;
                            return;
                        }
                    }
                }
                return;
            }
        }
    }
}

struct STATUSPACKET_s;
typedef struct STATUSPACKET_s STATUSPACKET_s;
struct MISSIONDATA_s;

struct STATUS_STAGE_s {                                                                          // size 0x20
    void (*draw_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, i32 arg2);   // 0x00
    void (*update_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, f32 arg2); // 0x04
    void (*skip_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1);             // 0x08
    i32 type;                                                                                    // 0x0c
    i16 panel_object;  // 0x10 level object drawn on the background grid
    u8 shown;          // 0x12
    u8 pad_13;         // 0x13
    i32 step;          // 0x14
    f32 step_time;     // 0x18
    f32 step_duration; // 0x1c
};

struct STATUSPACKET_s {
    void *lsw_packet;                                         // 0x00
    i32 (*init_callback)(void *world, STATUSPACKET_s *p);     // 0x04
    void *callback_8;                                         // 0x08
    void *callback_c;                                         // 0x0c
    void (*draw_background_callback)(STATUSPACKET_s *packet); // 0x10
    void (*area_callback)(struct AREADATA_s *area);           // 0x14
    void (*completed_callback)(STATUSPACKET_s *p);            // 0x18
    void (*final_callback)(STATUSPACKET_s *p);                // 0x1c
    struct AREADATA_s *area;                                  // 0x20
    struct EDATA_s *episode;                                  // 0x24
    u32 *score;                                               // 0x28
    struct MISSIONDATA_s *mission;                            // 0x2c
    char rumble0[0x14];                                       // 0x30
    char rumble1[0x14];                                       // 0x44
    f32 area_time;                                            // 0x58
    f32 collected_score;                                      // 0x5c
    f32 true_hero_target;                                     // 0x60
    f32 true_hero_percent;                                    // 0x64
    f32 previous_best_time;                                   // 0x68
    f32 new_best_time;                                        // 0x6c
    f32 elapsed_time;                                         // 0x70
    f32 f74;                                                  // 0x74
    u32 previous_best_score;                                  // 0x78
    u32 new_best_score;                                       // 0x7c
    u32 original_score;                                       // 0x80
    u32 reward_score;                                         // 0x84
    u32 time_reward_score;                                    // 0x88
    u32 final_reward_score;                                   // 0x8c
    u32 coins_remaining[2];                                   // 0x90
    u32 coins_collected[2];                                   // 0x98
    i32 new_minikits;                                         // 0xa0
    i32 fa4;                                                  // 0xa4
    u32 fa8;                                                  // 0xa8
    i16 player_models[2];                                     // 0xac
    u8 player_active[2];                                      // 0xb0
    u8 challenge_state;                                       // 0xb2
    u8 mission_state;                                         // 0xb3
    f32 superstory_time;                                      // 0xb4
    u32 superstory_score;                                     // 0xb8

    union { // 0xbc

        struct {
            u32 init : 1;
            u32 f1 : 1;
            u32 true_hero : 1;
            u32 next_in_chapter : 1;
            u32 minikit_gold : 1;
            u32 bonus_winner : 1;
            u32 free_play : 1;
            u32 vehicle : 1;
            u32 bonus : 1;
            u32 super_bonus : 1;
            u32 super_story : 1;
            u32 paused : 1;
            u32 f12 : 1;
        } flags;

        u32 flag_bits;
    }; // 0xbc

    u8 status_flags;          // 0xc0
    u8 minikit_count;         // 0xc1
    u8 minikit_current;       // 0xc2
    u8 minikit_max;           // 0xc3
    u8 fc4;                   // 0xc4
    u8 stage_count;           // 0xc5
    i8 current;               // 0xc6
    char padc7;               // 0xc7
    u8 choice;                // 0xc8
    u8 newly_completed;       // 0xc9
    u8 previous_completion;   // 0xca
    u8 previous_gold_bricks;  // 0xcb
    u8 displayed_gold_bricks; // 0xcc
    u8 completion_shown;      // 0xcd
    i8 pending_area;          // 0xce
    u8 padcf[0xd0 - 0xcf];
    i8 stage_types[0x28];   // 0xd0
    u8 stage_enabled[0x28]; // 0xf8
    i8 chapter;             // 0x120
    char pad121;            // 0x121
    i16 area_id;            // 0x122
    i16 next_area;          // 0x124
    i8 episode_id;          // 0x126
    u8 pad127[0x12a - 0x127];
    STATUS_STAGE_s *previous2;  // 0x12a
    STATUS_STAGE_s *previous;   // 0x12e
    STATUS_STAGE_s *stage;      // 0x132
    STATUS_STAGE_s *next_stage; // 0x136
    i16 messages[16];           // 0x13a
};
struct StatusPacket64;
extern "C" void NextStatusStage(StatusPacket64 *packet);

// from lb1 batman/unk_004782f0.cpp
void FUN_0046e6c0(i32 unused, STATUSPACKET_s *packet) {
    NextStatusStage((struct StatusPacket64 *)packet);
}

struct Unk478900Sel {
    i32 pad0[3];
    i32 id;
    i16 s10;
    u8 gap12[0x14 - 0x12];
    i32 i14;
    f32 f18;
};

struct Unk478900Obj {
    char pad0[0xbc];
    u8 flagsbc;
    char padbd[0x130 - 0xbd];
    Unk478900Sel *p130;
    Unk478900Sel *p134;
    Unk478900Sel *p138;
};

struct Unk4785a0Special {
    i32 a;
    i32 b;
    i32 c;
};

struct Unk4785a0Ent {
    void *draw;                // 0x00
    void *update;              // 0x04
    void *reset;               // 0x08
    i32 id;                    // 0x0c
    i32 f10;                   // 0x10
    char *name;                // 0x14
    Unk4785a0Special *special; // 0x18
    u8 pad1c[0x2c - 0x1c];
};

extern Unk4785a0Ent g_unk0093d7b0[23];
extern i32 g_unk0093d784;
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 g_unk0093d780;

struct Unk47e300State {
    u8 pad0[0x14 - 0x0];
    i32 state;
    f32 time;
    f32 duration;
};

struct Unk479990Flags {
    u32 pad0[0x1f];
    u32 flags; // 0x7c
};

struct Unk479990World {
    u32 pad0[0x4c];
    Unk479990Flags *p130; // 0x130
};

extern f32 g_unk0093d788;
extern f32 g_unk0093d78c;
extern u16 g_unk009bc594;
extern f32 g_unk00966b48;
extern f32 g_unk0093d79c;
extern i16 g_unk009cd6ec;
extern i16 g_unk009cd6f0;
// Packs an alpha byte and the panel's three colour bytes.
#define PACK_COLOUR(a, r, g, b) ((((((((u32)(a)) << 8) | ((r) & 0xff)) << 8) | ((g) & 0xff)) << 8) | ((b) & 0xff))
extern i32 g_unk00ad1a08;
extern i32 g_unk00966b5c;
extern i32 g_unk00966b58;
#define PANEL_COLOUR(a) PACK_COLOUR(a, g_unk00ad1a08, g_unk00966b5c, g_unk00966b58)
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 mode);
extern f32 g_unk009c6204;
extern f32 g_unk00966b50;
extern i16 g_unk009c528c;
extern i16 g_unk009c5288;
extern "C" int sprintf(char *buf, const char *fmt, ...);

struct Unk47e300Char {
    u32 pad0[0x21];
    u8 index; // 0x84
};

struct Unk47e300Player {
    u8 gap0[0x14 - 0x0];
    Unk47e300Char *chr;
    u32 pad24;
    u32 *total;
    u32 pad2c[(0xa0 - 0x2c) / 4];
    i32 f94;
    u32 pada4[(0xb0 - 0xa4) / 4];
    u8 prompt0;
    u8 prompt1;
    u8 pada6[0xa8 - 0xa6];
};

void FUN_00650790(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index, Unk47e300Player *player, f32 f, i32 g);
extern const f32 kPanelZ;
extern i32 g_unk00ad12b4;
extern i16 g_unk009cd908;
extern i16 g_unk009cd90c;
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);

void TrueHero_Draw(Unk47e300State *stage, void *pkt, i32 current);

extern f32 g_unk00ad1278;
extern i32 g_unk00ad125c;
extern i32 g_unk00ad1274;
extern f32 g_unk009c622c;
extern f32 g_unk00ad1280;

struct Unk478f40Type {
    u32 pad0[3];
    i32 type; // 0xc
};

#define KIND(r) ((*(Unk478f40Type **)((r) + 0x138))->type)
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);
int FUN_0064e810(int unused, f32 *p);
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type);
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red, unsigned char green, unsigned char blue, float field_0xd4);
extern nuvec_s g_unk0093dd50;

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad0[0x14 - 0x0];
    u8 *area; // 0x14
    u8 pad18[0x1c - 0x18];
    u32 *score; // 0x1c
    u8 pad20[0x84 - 0x20];
    u32 remaining[2]; // 0x84
    u32 collected[2]; // 0x8c
    u8 pad94[0xae - 0x94];
    u8 challenge; // 0xae
    u8 mission;   // 0xaf
    u8 padb0[0xb8 - 0xb0];
    u32 flags; // 0xb8
    u8 padbc[0xbd - 0xbc];
    u8 count_c1; // 0xbd
    u8 padbe[0x134 - 0xbe];
    Unk47c410Kind *kind; // 0x134
};

extern "C" void NextStatusStage(StatusPacket64 *packet);
typedef struct STATUSPACKET_s STATUSPACKET_s;
char *SetDrawGoldBrick(struct STATUSPACKET_s *packet, i32 unused);
int AllMiniKitsDone(char *p, u32 mask);
extern AREASAVE_s *Game_AreaSave;
void FUN_0064ef10(i32 count, i32 id);
struct GAMEMESSAGE_s;
int FindGameMsgs(int type, int unused, int clear, int player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);

extern "C" void NextStatusStage(StatusPacket64 *packet);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

// from lb1 legogame/unk_004782f0.cpp
void FUN_004702a0(Unk47e300State *stage, void *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->time = 0.0f;
            stage->duration = 6.5f;
            break;
        case 1: {
            f32 previous = stage->time;
            stage->time = stage->time + elapsed;
            if (stage->time >= stage->duration) {
                NextStatusStage((StatusPacket64 *)packet);
            } else if (previous < 0.5f && stage->time >= 0.5f) {
                GameAudio_PlaySfx(0x34, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (previous < 4.0f && stage->time >= 4.0f) {
                PlaySfx("Char_Icon_App", 0);
            }
            break;
        }
    }
}

struct Unk47ea60Name {
    i16 text;
};

struct Unk_GameObject1144 {
    char pad0[0x10];
    Unk47ea60Name *name; // 0x10
    char pad14[0x18 - 0x14];
    u8 type; // 0x18
    char pad19[0x50 - 0x19];
};

void FUN_00600cc0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern char **TTab;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern i32 g_unk00966b58;
extern i32 g_unk00966b5c;
extern i32 g_unk00ad1a08;
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 mode);
extern i16 g_unk009cd764;
extern u16 g_unk009bc594;
extern f32 g_unk0093d7ac;

extern "C" void NextStatusStage(StatusPacket64 *packet);

// from lb1 legogame/unk_004782f0.cpp
void FUN_00470720(i32 unused, StatusPacket64 *packet) {
    NextStatusStage(packet);
}

struct Unk47be50Area {
    u8 pad0[0x86];
    i8 cheat; // 0x86
};

struct Unk47be50Packet {
    u8 gap0[0x14 - 0x0];
    Unk47be50Area *area;
};

struct Unk47be50Text {
    u32 pad0;
    i16 *id;
    u8 pad8[0x18 - 0x8];
};

struct CHEATENTRY_s {
    Unk47be50Text *text; // 0x00
    u8 pad04[0x18];
};

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    u64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;
extern f32 g_unk00966b50;
extern const f32 kPanelZ;

struct Unk47c860Panel {
    u8 pad0[0xe];
    u8 on; // 0xe
    u8 pad0f;
};

struct Unk47c860World {
    u8 gap0[0x2ad0 - 0x0];
    Unk47c860Panel *panels;
};

extern i16 g_unk009cd76c;

// from lb1 legogame/unk_004782f0.cpp
void FUN_00470730(Unk47e300State *stage, void *packet, f32 elapsed) {
    if (stage->state >= 0) {
        stage->time = elapsed + stage->time;
    }
    switch (stage->state) {
        case 0:
            g_unk009bc594 = 0;
            stage->time = 0.0f;
            stage->state = 1;
            stage->duration = 0.5f;
            break;
        case 1:
            g_unk009bc594 = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 2;
                stage->duration = 0.5f;
            }
            break;
        case 2:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->time = 0.0f;
                stage->duration = 0.5f;
                stage->state = 3;
            }
            break;
        case 3:
            g_unk009bc594 = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 4;
                stage->duration = 0.5f;
            }
            break;
        case 4:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->time = 0.0f;
                stage->duration = 0.5f;
                stage->state = 5;
            }
            break;
        case 5:
            g_unk009bc594 = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 6;
                stage->duration = 0.5f;
            }
            break;
        case 6:
            g_unk009bc594 = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 7;
                stage->duration = 0.5f;
            }
            break;
        case 7:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

#define STATUS_STEP_RUNNING 1

#define STATUS_STEP_START 0
