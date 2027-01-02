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

i32 FUN_0046ce00(void);
i32 FUN_0046ce20(void);
extern "C" i32 FUN_006108a0(HINT *);
i32 FUN_00636900(struct Unk00636900Obj *);
i32 PlayerToggle_UpdateHint(struct HINT_s *);
i32 ZipUps_UpdateHint(struct HINT_s *);
i32 FUN_005e6690(struct WhipTargetObj *);
i32 FUN_004a7140(HINT *);
i32 GizDig_UpdateHint(struct HINT_s *);
i32 FUN_0059a590(struct HINT_0059a590 *);
i32 Levers_UpdateHint(void *);
i32 Unk_0061c540(void);
i32 FUN_0061def0(struct Unk646ee0Obj *);
i32 FUN_005b6ad0(void);
i32 FUN_004f9910(void);
i32 FUN_00644bc0(i16 *);
i32 FUN_004b78a0(void);
i32 Unk_00643140(struct Unk00643140Item *);
i32 FUN_005ee700(void);
i32 FUN_005aa7a0(void);
i32 FUN_005bdcb0(struct Unk5d75d0Obj_s *);
i32 FUN_0060d2b0(void);
i32 FUN_005e6890(void);
i32 Spinners_UpdateHint(struct HINT_s *);
i32 FUN_0060e600(i16 *);
i32 SecurityDoors_UsesGuard(i16 *);
i32 FUN_0046ce40(void);
i32 FUN_0046ced0(void);
i32 FUN_005aa840(void);
i32 FUN_0061ef50(void);
i32 FUN_0046cf20(void);
i32 FUN_0046cf60(void);
i32 FUN_005108c0(struct HINT *);
i32 FUN_0046cf80(void);
i32 FUN_0046cfe0(struct HINT *);

HINT g_unk0090f0b8[56] = {{{{900, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))FUN_0046ce00}},
                          {{{901, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))FUN_0046ce20}},
                          {{{902, 0, -1, 0, 6.0f}}, 4.0f, {FUN_006108a0}},
                          {{{903, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_00636900}},
                          {{{904, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))PlayerToggle_UpdateHint}},
                          {{{905, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))ZipUps_UpdateHint}},
                          {{{906, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005e6690}},
                          {{{907, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005e6690}},
                          {{{908, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{909, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{910, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))GizDig_UpdateHint}},
                          {{{911, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))GizDig_UpdateHint}},
                          {{{912, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0059a590}},
                          {{{913, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0059a590}},
                          {{{914, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Levers_UpdateHint}},
                          {{{915, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_0061c540}},
                          {{{916, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0061def0}},
                          {{{917, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005b6ad0}},
                          {{{918, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_004f9910}},
                          {{{919, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_00644bc0}},
                          {{{949, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_00644bc0}},
                          {{{920, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_004b78a0}},
                          {{{921, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_00643140}},
                          {{{922, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_00643140}},
                          {{{923, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_00643140}},
                          {{{924, 0, -1, 0, 6.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_005ee700}},
                          {{{925, 0, -1, 0, 6.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_005aa7a0}},
                          {{{926, 0, -1, 0, 6.0f}}, 5.0f, {(i32(*)(struct HINT *))FUN_005bdcb0}},
                          {{{927, 0, -1, 0, 6.0f}}, 5.0f, {(i32(*)(struct HINT *))FUN_005bdcb0}},
                          {{{928, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0060d2b0}},
                          {{{929, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{930, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{931, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{932, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{933, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{934, 0, -1, 0, 6.0f}}, 4.0f},
                          {{{935, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_005e6890}},
                          {{{936, 0, -1, 0, 5.0f}}, 3.0f},
                          {{{937, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Spinners_UpdateHint}},
                          {{{938, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0060e600}},
                          {{{939, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0060e600}},
                          {{{940, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_0060e600}},
                          {{{941, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))SecurityDoors_UsesGuard}},
                          {{{942, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))SecurityDoors_UsesGuard}},
                          {{{943, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_0046ce40}},
                          {{{944, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046ced0}},
                          {{{945, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005aa840}},
                          {{{946, 9, -1, 0, 9.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_0061ef50}},
                          {{{947, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046cf20}},
                          {{{948, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046cf60}},
                          {{{950, 1, -1, 0, 6.0f}}, 4.0f, {FUN_005108c0}},
                          {{{951, 0, -1, 0, 6.0f}}, 4.0f, {FUN_005108c0}},
                          {{{952, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046cf80}},
                          {{{953, 4, -1, 0, 4.0f}}, 2.0f},
                          {{{918, 0, -1, 0, 6.0f}}, 4.0f, {FUN_0046cfe0}},
                          {{{-1, 0, -1, 1000, 1.0f}}, 1.0f}};
HINT g_unk0090f6d8[3] = {{{{400, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))PlayerToggle_UpdateHint}},
                         {{{400, 0, -1, 100, 10.0f}}, 3.0f},
                         {{{-1, 0, -1, 1000, 1.0f}}, 1.0f}};
f32 g_unk0090fa84 = 1.2f;
f32 g_unk0090fa98 = 0.333f;
f32 g_unk0090fa9c = -0.5f;
f32 g_unk0090faa0 = -0.6f;
f32 g_unk0090faa4 = 1.1f;
f32 g_unk0090faac = 0.5f;
f32 g_unk0090fab0 = 0.3f;
f32 g_unk0090fab4 = 1.1f;
f32 g_unk0090fab8 = 0.4f;
f32 g_unk0090fabc = 2.3f;
f32 g_unk0090fac0 = 2.3f;
f32 g_unk0090fac4 = -0.2f;
f32 g_unk0090fac8 = 1.5f;
i32 g_unk0090facc = 3;
f32 g_unk0090fad0 = 0.333f;
f32 g_unk0090fad4 = 0.7f;
f32 g_unk0090fad8 = 5.0f;
f32 g_unk0090fadc = 10.0f;
f32 g_unk0090fae0 = 0.7f;
f32 g_unk0090fae4 = 1.0f;
f32 g_unk0090fae8 = 0.7f;

extern f32 g_unk00918a64;

struct Unk0046f650AreaSave { // size 0x10
    u8 pad00[5];
    u8 minikit_count;    // 0x05
    u8 minikit_complete; // 0x06
    u8 pad07[9];
};

extern Unk0046f650AreaSave g_unk009aceb4[];

struct Unk0046f650Area {
    u8 pad00[0x80];
    u8 index; // 0x80
};

extern f32 pop_timer;
extern i32 currentminikit;
extern f32 jibberlen;

struct Unk47be50Text {
    u32 pad0;
    i16 *id;
    u8 pad8[0x18 - 0x8];
};

struct CHEATENTRY_s {
    Unk47be50Text *text; // 0x00
    u8 pad04[0x14];
};

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    u64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;

struct Unk47c860Panel {
    u8 pad0[0xe];
    u8 on; // 0xe
    u8 pad0f;
};

struct Unk47c860World {
    u8 gap0[0x2ad0 - 0x0];
    Unk47c860Panel *panels;
};

extern "C" i32 StatusRed;
extern "C" i32 StatusGreen;
extern "C" i32 StatusBlue;
void DrawStatusTextA(char *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 mode);

void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);
char *SetDrawGoldBrick(struct STATUSPACKET_s *packet, i32 unused);
extern f32 g_unk009bc580;
extern f32 g_unk009bc584;
extern f32 g_unk009bc588;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk004723b0Object { // size 0x10
    u8 special[0xe];
    u8 active; // 0x0e
    u8 pad0f;
};

struct Unk004723b0World {
    u8 pad0000[0x2ad0];
    Unk004723b0Object *level_objects; // 0x2ad0
};

static u16 g_unk009bc594;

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

struct Unk0046cf60Flags {
    u8 bit_0 : 1;
    u8 bit_1 : 1;
    u8 bit_2 : 1;
};

struct Unk0046d970Value {
    u32 unk_00;
    u8 pad04[3];
    u8 flags_07;
};

struct STATUSPACKET_s;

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

struct STATUSPACKET_s {                                                                      // size 0x158
    struct STATUSPACKET_LSW_s *lsw_packet;                                                   // 0x000
    i32 (*init_callback)(struct WORLDINFO_s *arg0, struct STATUSPACKET_s *arg1);             // 0x004
    i32 (*finish_callback)(struct WORLDINFO_s *arg0, struct STATUSPACKET_s *arg1, i32 arg2); // 0x008
    void (*reset_callback)(struct STATUSPACKET_s *arg0);                                     // 0x00c
    void (*draw_background_callback)(struct STATUSPACKET_s *arg0);                           // 0x010

    union {
        u8 unknown_0014[0x8];

        struct {
            u8 pad14_18[0x4];
            void *completed_callback;
        };
    }; // 0x0014
    struct AREADATA_s *area;        // 0x01c
    struct episode_data_s *episode; // 0x020
    u32 *score;                     // 0x024
    struct mission_data_s *mission; // 0x028

    union {
        struct {
            char rumble0[20];
            char rumble1[20];
        };
    }; // 0x02c

    f32 area_time;           // 0x054
    f32 collected_score;     // 0x058
    f32 true_hero_target;    // 0x05c
    f32 true_hero_percent;   // 0x060
    f32 previous_best_time;  // 0x064
    f32 new_best_time;       // 0x068
    f32 elapsed_time;        // 0x06c
    f32 stage_delay;         // 0x070
    u32 previous_best_score; // 0x074
    u32 new_best_score;      // 0x078
    u32 original_score;      // 0x07c
    u32 reward_score;        // 0x080
    u32 time_reward_score;   // 0x084
    u32 final_reward_score;  // 0x088

    union {
        struct {
            u32 coins_remaining[2]; // 0x08c
            u32 coins_collected[2];
        };

        struct {
            u8 pad8c_90[0x4];
            u32 coins_collected_90[2];
        };
    }; // 0x094

    i32 new_minikits;     // 0x09c
    u32 unknown_98;       // 0x0a0
    u8 unknown_00a4[0x4]; // 0x00a4

    union { // size 0x4
        i16 player_models[2];

        struct {               // size 0x4
            i16 player0_model; // 0x0a8
            i16 player1_model; // 0x0aa
        };
    }; // 0x0a8

    union { // size 0x2
        u8 player_active[2];

        struct {               // size 0x2
            u8 player0_active; // 0x0ac
            u8 player1_active; // 0x0ad
        };
    }; // 0x0ac

    u8 challenge_state;   // 0x0ae
    u8 mission_state;     // 0x0af
    f32 superstory_time;  // 0x0b0
    u32 superstory_score; // 0x0b4

    union { // size 0x4
        u32 flags_word;

        struct { // size 0x4

            union { // size 0x1
                u8 result_flags;

                struct {                         // size 0x1
                    u8 : 2;                      // 0x0b8:0
                    u8 true_hero_complete : 1;   // 0x0b8:2
                    u8 next_area_unlocked : 1;   // 0x0b8:3
                    u8 new_minikit_complete : 1; // 0x0b8:4
                    u8 bonus_winner : 1;         // 0x0b8:5
                    u8 free_play : 1;            // 0x0b8:6
                    u8 vehicle_area : 1;         // 0x0b8:7
                };
            }; // 0x0b8

            union { // size 0x1
                u8 mode_flags;

                struct {                     // size 0x1
                    u8 bonus_mode : 1;       // 0x0b9:0
                    u8 super_bonus_mode : 1; // 0x0b9:1
                    u8 super_story_mode : 1; // 0x0b9:2
                    u8 saved_and_exited : 1; // 0x0b9:3
                    u8 continue_story : 1;   // 0x0b9:4
                    u8 : 3;                  // 0x0b9:5
                };
            }; // 0x0b9

            u8 reserved_flags_b2[2]; // 0x0ba
        };
    }; // 0x0b8

    u8 status_flags;           // 0x0bc
    u8 minikit_count;          // 0x0bd
    u8 minikit_max;            // 0x0be
    u8 stage_count;            // 0x0bf
    i8 current_gold_brick;     // 0x0c0
    u8 save_state;             // 0x0c1
    u8 prompt_choice;          // 0x0c2
    u8 newly_completed;        // 0x0c3
    u8 previous_completion;    // 0x0c4
    u8 previous_gold_bricks;   // 0x0c5
    u8 displayed_gold_bricks;  // 0x0c6
    u8 completion_shown;       // 0x0c7
    i8 pending_area;           // 0x0c8
    u8 field_0xbf[7];          // 0x0c9
    i8 stage_types[40];        // 0x0d0
    u8 gold_brick_enabled[40]; // 0x0f8
    u8 unknown_0120[0x2];      // 0x0120

    i16 area_id;                             // 0x122
    i16 next_area;                           // 0x124
    i8 chapter;                              // 0x126
    u8 unknown_0127[0x1];                    // 0x0127
    struct STATUS_STAGE_s *previous_stage_2; // 0x128
    struct STATUS_STAGE_s *previous_stage;   // 0x12c
    struct STATUS_STAGE_s *stage;            // 0x130
    struct STATUS_STAGE_s *next_stage;       // 0x134
    i16 gold_brick_messages[16];             // 0x138
};

static f32 StatusAltScale = 1.0f;
static f32 g_unk0090fa90 = 0.5f;
static f32 g_unk0090fa94 = 0.5f;
static i32 g_unk009bc5a0;
static u32 g_unk009bc58c;
static i32 g_unk009bc5a4;
static i32 g_unk009bc5a8;

struct Unk47e300State {
    u8 pad0[0x14 - 0x0];
    i32 state;
    f32 time;
    f32 duration;
};

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad0[0x14 - 0x0];
    u8 *area; // 0x14
    u8 pad18[0x24 - 0x18];
    u32 *score; // 0x24
    u8 pad28[0x8c - 0x28];
    u32 remaining[2]; // 0x8c
    u32 collected[2]; // 0x94
    u8 pad9c[0xae - 0x9c];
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

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

extern u32 g_unk009bc550;
extern i32 FreePlay;
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct LevelData004afd60;

struct Unk434000Obj {
    char pad0[0x12c];
    LevelData004afd60 *level;
};

extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *g_unk009c38b0;
extern GameObject_s *player;
extern GameObject_s *player2;
extern i32 g_unk00933d0c;
extern i32 g_unk00ad2e90;

struct Unk0046ce40Player {
    u8 pad000[0x9c3];
    u8 state_9c3; // 0x9c3
    u8 pad9c4;
    i8 action_9c5; // 0x9c5
};

struct Unk0046ced0State {
    u8 pad00[0x28];
    f32 time; // 0x28
};

extern Unk0046ced0State *g_unk009c9c54;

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

i32 FUN_0046ced0(void) {
    Unk434000Obj *world = (Unk434000Obj *)WorldInfo_CurrentlyActive();
    if (world != 0 && world->level == (LevelData004afd60 *)TITLES_LDATA && g_unk009c9c54->time != 3.0f) {
        return 1;
    }
    return 0;
}

i32 FUN_0046ce40(void) {
    Unk434000Obj *world = (Unk434000Obj *)WorldInfo_CurrentlyActive();
    if (world != 0 && world->level == (LevelData004afd60 *)g_unk009c38b0 && player != NULL && player2 != NULL) {
        if ((((Unk0046ce40Player *)player)->action_9c5 == g_unk00933d0c && ((Unk0046ce40Player *)player)->state_9c3 == 2) ||
            (((Unk0046ce40Player *)player2)->action_9c5 == g_unk00933d0c && ((Unk0046ce40Player *)player2)->state_9c3 == 2)) {
            if (g_unk00ad2e90 != 0) {
                return 1;
            }
        }
    }
    return 0;
}

i32 FUN_0046ce20(void) {
    if (g_unk009bc550 & 1) {
        g_unk009bc550 &= ~1;
        return 1;
    }
    return 0;
}

i32 FUN_0046ce00(void) {
    if (g_unk009bc550 & 8) {
        g_unk009bc550 &= ~8;
        return 1;
    }
    return 0;
}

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

extern LEVELDATA_s *g_unk009c38c8;
struct AIAREA_s;
struct GIZMOBLOWUP_s;
extern "C" AIAREA_s *AISysFindArea(void *system, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
struct HINT;
void Unk_005f8400(HINT *hint);
extern GameObject_s *Player[8];

struct Unk0046cfe0AreaSys {
    u8 pad000[0x244];
    u8 *areas; // 0x244
};

struct Unk0046cfe0Area { // size 0x40
    u8 pad00[0x38];
    Unk0046cfe0AreaSys *system; // 0x38
    u8 pad3c[4];
};

struct Unk0046cfe0Player {
    u8 pad000[0x1fc];
    u8 flags_1fc; // 0x1fc
    u8 pad1fd[0x278 - 0x1fd];
    u64 areas_inside; // 0x278
};

i32 FUN_0046cfe0(HINT *hint) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    i32 i;
    if (world != NULL && ((Unk434000Obj *)world)->level == (LevelData004afd60 *)g_unk009c38c8) {
        Unk0046cfe0Area *area = (Unk0046cfe0Area *)AISysFindArea(WORLD->aiSys2bf8, "Glass_Area");
        GIZMOBLOWUP_s *cabinet = GizmoBlowUp_FindByName(world, "cabinet1");
        if (cabinet != NULL && (((u8 *)cabinet)[0xa0] & 1)) {
            Unk_005f8400(hint);
            return 0;
        }
        if (area != NULL) {
            for (i = 0; i < 8; i++) {
                Unk0046cfe0Player *object = (Unk0046cfe0Player *)Player[i];
                if (object != NULL && (object->flags_1fc & 0x80)) {
                    if (object->areas_inside & ((u64)1 << (area - (Unk0046cfe0Area *)area->system->areas))) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

i32 FUN_0046cf60(void) {
    return ((Unk0046cf60Flags *)&g_unk009bc550)->bit_2;
}

i32 FUN_0046cf80(void) {
    if ((player != NULL && ((Unk0046ce40Player *)player)->action_9c5 == g_unk00933d0c && ((Unk0046ce40Player *)player)->state_9c3 == 2) ||
        (player2 != NULL && ((Unk0046ce40Player *)player2)->action_9c5 == g_unk00933d0c &&
         ((Unk0046ce40Player *)player2)->state_9c3 == 2)) {
        return 1;
    }
    return 0;
}

extern i32 g_unk00960578;

// from lb1 gameapi/gamelib/terrain.c
void Unk_0046d0e0(void) {
    g_unk009bc550 = 0;
}

void Text_ExpandAllButtonStrings(char *src, char *dst);
extern struct TIMER_s g_unk00a90c38;
extern HINTSYS g_unk00acce98;
extern u8 g_unk009369fc[5][3];
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 SmartTextLongestWidth;
extern i32 g_unklb1x009621e4;
extern i32 g_unklb1x009621e8;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

// from lb1 gameapi/unk_005d4550.cpp
void DrawHint_0046d0f0(HINT *hint, i32 max_lines) {
    f32 alpha;
    nuvec_s position;
    f32 icon_x;
    f32 pulse;
    f32 base;
    f32 wave_x;
    i32 alignment;
    i32 colour_index;
    i32 red;
    i32 green;
    i32 blue;
    char expanded[1024];
    if (hint == NULL || FadeSys.fade != 0.0f) {
        return;
    }
    alpha = CurrentHintAlpha();
    if (!(alpha > 0.0f)) {
        return;
    }
    position.y = (WORLD->current_level->flags & 0x400) != 0 ? 0.0f : -0.7f;
    if ((hint->flags & 4) != 0) {
        alignment = 0;
        position.x = 0.0f;
    } else {
        alignment = 2;
        position.x = (f32)((f64)(-ICONX) + (f64)0.09f);
    }
    icon_x = -ICONX;
    if (TTab[hint->id] != NULL) {
        Text_ExpandAllButtonStrings(TTab[hint->id], expanded);
        pulse = NuSinApprox((u16)(i32)((f64)NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 0.5 + 0.5;
        colour_index = hint->colour_index;
        if (hint->colour_index == -1) {
            colour_index = g_unk00acce98.state_9;
        }
        base = (f32)g_unk009369fc[colour_index][0];
        red = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        base = (f32)g_unk009369fc[colour_index][1];
        green = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        base = (f32)g_unk009369fc[colour_index][2];
        blue = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        if (max_lines == -1) {
            max_lines = 3;
        }
        if (alignment == 0) {
            SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, blue, 1.4f, max_lines, NULL, 0,
                        (u8)(i32)((f64)alpha * 128.0));
            icon_x = (f32)(-((f64)SmartTextLongestWidth * 0.5) - (f64)0.075f);
        } else {
            SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, alignment, red, green, blue,
                        (f32)(2.0 - (1.0 + (f64)position.x) - (f64)0.15f), max_lines, NULL, 0, (u8)(i32)((f64)alpha * 128.0));
        }
    }
    if (WORLD->lev_objs[257].active == 0) {
        return;
    }
    wave_x = (f32)(((f64)icon_x - (f64)-1.1f) * (f64)NuSinApprox((i32)((f64)alpha * 16384.0)) - (f64)1.1f);
    DrawPanel3DObjectNoAlpha(wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                             (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0, &WORLD->lev_objs[257].special, 2);
    if (alignment == 0) {
        DrawPanel3DObjectNoAlpha(-wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                                 (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0, &WORLD->lev_objs[257].special,
                                 2);
    }
}

extern "C" void RegisterWithHintSys(void (*draw_fn)(HINT *, i32), HINT *hints, u32 *save_bits, i32 save_word_count);
extern u32 g_unk009ad3b4[3];
void DrawHint_0046d0f0(HINT *hint, i32 max_lines);

void FUN_0046d700(void) {
    RegisterWithHintSys(DrawHint_0046d0f0, g_unk0090f6d8, g_unk009ad3b4, 3);
}

extern "C" void RegisterWithHintSys(void (*draw_fn)(HINT *, i32), HINT *hints, u32 *save_bits, i32 save_word_count);
extern u32 g_unk009ad3b4[3];
extern void (*g_unk00acceb4)(void);
void Unk_0046d0e0(void);
void DrawHint_0046d0f0(HINT *hint, i32 max_lines);

void FUN_0046d6c0(void) {
    RegisterWithHintSys(DrawHint_0046d0f0, g_unk0090f0b8, g_unk009ad3b4, 3);
    g_unk009bc550 = 0;
    g_unk00acceb4 = Unk_0046d0e0;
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

extern i32 g_unk00939ebc;
i32 g_unk009bc56c = g_unk00939ebc;
i32 g_unk009bc568 = g_unk00939ebc;
i32 g_unk009bc558 = g_unk00939ebc;
i32 g_unk009bc574 = g_unk00939ebc;
i32 g_unk009bc560 = g_unk00939ebc;
i32 g_unk009bc564 = g_unk00939ebc;
i32 g_unk009bc570 = g_unk00939ebc;
i32 g_unk009bc55c = g_unk00939ebc;
i32 g_unk009bc554 = g_unk00939ebc;
extern i32 dat_00ad2c68;
extern i32 g_unk00ad2c70;
extern i32 g_unklb1x00ad0fd4;

// from lb1 batman/status_unk.cpp
extern i32 g_unk009bc558;
extern i32 g_unk009bc568;
extern i32 g_unk009bc56c;
extern i32 g_unk009bc574;

// from lb1 batman/status_unk.cpp
void Status_LoadVec(void) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_lb1x00478190();
    }
    edSpline_RegisterSplineTypes(dat_lb1x0093c674);
    g_unk00ad2c74 = g_unk009bc568;
    dat_00ad2c68 = g_unk009bc56c;
    g_unk00ad2c70 = g_unk009bc558;
    g_unklb1x00ad0fd4 = g_unk009bc574;
}

extern IndexEntryView g_unk0090f96c[];
extern i32 g_unk009bc564;
extern i32 g_unk009bc560;
extern i32 g_unk009bc570;
extern i32 g_unk009bc554;
extern i32 g_unk00ad2c78;

// from lb1 batman/status_unk.cpp
void FUN_0046d7a0(void) {
    edSpline_RegisterSplineTypes(g_unk0090f96c);
    g_unk00ad2c74 = g_unk009bc564;
    dat_00ad2c68 = g_unk009bc560;
    g_unk00ad2c70 = g_unk009bc570;
    g_unk00ad2c78 = g_unk009bc554;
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

extern i32 g_unk00918ad0;
extern i32 g_unk00918acc;

i32 FUN_0046d990(i32 unused, Unk0046d970Value **entry) {
    (*entry)->flags_07 |= 1;
    g_unk009bc580 = -g_unk0090fabc;
    g_unk00918ad0 = 0xed;
    g_unk00918acc = 0xed;
    g_unk009bc584 = -g_unk0090fac0 * 2.0f;
    g_unk009bc588 = -3.0f;
    return 0;
}

void Unk_InlineUser_0046d940(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0046d940(v, x, y, z, w);
}

// from lb1 legogame/unk_004782f0.cpp
i32 Unk_0046d9f0(void) {
    return 0;
}

struct WHEELITEM_s {
    u8 pad0[0x10];
    i16 icon; // 0x10
    u8 pad12[0x14 - 0x12];
    i32 state; // 0x14
    f32 timer; // 0x18
};

struct ITEMWHEEL_s {
    u8 pad0[0xb8];
    u8 flags; // 0xb8
    u8 padb9[0x128 - 0xb9];
    WHEELITEM_s *after_next; // 0x128
    WHEELITEM_s *next;       // 0x12c
    WHEELITEM_s *current;    // 0x130
    WHEELITEM_s *previous;   // 0x134
};

// Slides the item icons of the panel one place on while the current item changes.
void FUN_0046da00(ITEMWHEEL_s *wheel) {
    f32 offset;
    f32 next_x;
    f32 after_next_x;
    f32 blend;
    f32 time;
    numtx_s matrix;
    NuMtxSetIdentity(&matrix);
    if (wheel == NULL || wheel->current == NULL) {
        return;
    }
    if (wheel->current->state == -1) {
        wheel->current->timer += FRAMETIME;
        if (wheel->current->timer < 1.0f) {
            offset = g_unk0090fabc;
            if (g_unk0090fac8 == 1.5f) {
                wheel->current->timer = 1.0f;
            } else {
                blend = 1.0 - (NuCosApprox(-(i32)(wheel->current->timer * -32768.0)) + 1.0) * 0.5;
                blend = blend * 0.25;
                g_unk0090fac8 = SeekLinearF(g_unk0090fac8, 1.5f, blend);
            }
        } else if (wheel->current->timer < 2.0f) {
            offset = wheel->current->timer - 1.0f;
            offset = 1.0f - offset;
            offset = NuCosApprox((i32)(offset * 16384.0 + 32768.0)) + 1.0;
            offset = (g_unk0090fabc + 0.1f) * offset - 0.1f;
        } else if (wheel->current->timer < 2.1f && !(wheel->flags & 2)) {
            offset = wheel->current->timer - 2.0f;
            offset = 1.0f - offset / 0.1f;
            offset = NuCosApprox((i32)(offset * 16384.0 + 49152.0)) * -0.1f;
        } else if (wheel->current->timer < 3.1f && !(wheel->flags & 2)) {
            time = wheel->current->timer - 2.1f;
            offset = 0.0f;
            if (g_unk0090fac8 == 1.1f) {
                wheel->current->timer = 3.1f;
            } else {
                blend = 1.0 - (NuCosApprox(-(i32)(time * -32768.0)) + 1.0) * 0.5;
                blend = blend * 0.25;
                g_unk0090fac8 = SeekLinearF(g_unk0090fac8, 1.1f, blend);
            }
        } else {
            wheel->current->timer = 0.0f;
            wheel->current->state = 0;
            wheel->after_next = NULL;
            offset = 0.0f;
        }
        next_x = offset - g_unk0090fabc;
        after_next_x = next_x - g_unk0090fabc;
        DrawPanel3DObjectNoAlpha(offset, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                 (nuhspecial_s *)&WORLD->lev_objs[wheel->current->icon], 0);
        if (wheel->after_next != NULL) {
            DrawPanel3DObjectNoAlpha(after_next_x, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                     (nuhspecial_s *)&WORLD->lev_objs[wheel->after_next->icon], 0);
        }
        if (wheel->next != NULL) {
            DrawPanel3DObjectNoAlpha(next_x, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                     (nuhspecial_s *)&WORLD->lev_objs[wheel->next->icon], 0);
        }
        if (wheel->previous != NULL) {
            offset = g_unk0090fabc + offset;
            DrawPanel3DObjectNoAlpha(offset, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                     (nuhspecial_s *)&WORLD->lev_objs[wheel->previous->icon], 0);
        }
    } else {
        if (wheel->next != NULL) {
            DrawPanel3DObjectNoAlpha(-g_unk0090fabc, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                     (nuhspecial_s *)&WORLD->lev_objs[wheel->next->icon], 0);
        }
        if (wheel->current != NULL) {
            DrawPanel3DObjectNoAlpha(0.0f, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                     (nuhspecial_s *)&WORLD->lev_objs[wheel->current->icon], 0);
        }
        if (wheel->previous != NULL) {
            DrawPanel3DObjectNoAlpha(g_unk0090fabc, g_unk0090fac4, g_unk0090fac8, 3.0f, 3.0f, 3.0f, 0xc000, 0, 0,
                                     (nuhspecial_s *)&WORLD->lev_objs[wheel->previous->icon], 0);
        }
    }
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

struct StatusStageType {
    void *draw;     // 0x00
    void *update;   // 0x04
    void *skip;     // 0x08
    i32 type;       // 0x0c
    i16 object;     // 0x10
    i32 special[3]; // 0x14, an nuhspecial_s
};

extern StatusStageType g_unk0090faf0[20];

void FUN_0046e1f0(STATUSPACKET_s *packet) {
    i32 selected = -1;
    i32 index;
    f32 time;
    f32 blend;
    for (index = 0; g_unk0090faf0[index].type != -1; index++) {
        if (g_unk0090faf0[index].type == packet->stage_types[packet->current_gold_brick]) {
            selected = index;
        }
        DrawPanel3DObjectNoAlpha((index % g_unk0090facc) * g_unk0090fabc + g_unk009bc580,
                                 -(index / g_unk0090facc) * g_unk0090fac0 - g_unk009bc584, 1.5 - g_unk009bc588, 3.0f, 3.0f, 3.0f, 0xc000, 0,
                                 0, (nuhspecial_s *)&((Unk004723b0World *)WORLD)->level_objects[g_unk0090faf0[index].object], 0);
    }
    if (packet->stage->step != -1) {
        return;
    }
    packet->stage->step_time += FRAMETIME;
    if (packet->stage->step_time < 1.0f) {
        if (g_unk009bc588 == 1.5f) {
            packet->stage->step_time = 1.0f;
            return;
        }
        blend = 1.0 - (NuSinApprox(0x4000 - (i32)(packet->stage->step_time * -32768.0)) + 1.0) * 0.5;
        blend = blend * 0.25;
        g_unk009bc588 = SeekLinearF(g_unk009bc588, 0.0f, blend);
    } else if (packet->stage->step_time < 2.0f) {
        time = packet->stage->step_time - 1.0;
        blend = NuSinApprox((i32)(time * 16384.0 + 32768.0) + 0x4000) + 1.0;
        g_unk009bc580 += (-selected % g_unk0090facc * g_unk0090fabc - g_unk009bc580) * blend;
        g_unk009bc584 += (-(selected / g_unk0090facc) * g_unk0090fac0 - g_unk009bc584) * blend;
    } else if (packet->stage->step_time < 2.1f && !(packet->flags_word & 2)) {
        time = packet->stage->step_time - 2.0;
        time = 1.0 - time / 0.1f;
        blend = NuSinApprox((i32)(time * 16384.0 + 49152.0) + 0x4000);
        g_unk009bc580 += (-selected % g_unk0090facc * g_unk0090fabc - g_unk009bc580) * blend;
        g_unk009bc584 += (-(selected / g_unk0090facc) * g_unk0090fac0 - g_unk009bc584) * blend;
    } else if (packet->stage->step_time < 3.1f && !(packet->flags_word & 2)) {
        time = packet->stage->step_time - 2.1f;
        if (g_unk0090fac8 == 1.1f) {
            packet->stage->step_time = 3.1f;
            return;
        }
        blend = 1.0 - (NuSinApprox(0x4000 - (i32)(time * -32768.0)) + 1.0) * 0.5;
        blend = blend * 0.25;
        g_unk009bc588 = SeekLinearF(g_unk009bc588, 0.5f, blend);
    } else {
        packet->stage->step_time = 0.0f;
        packet->stage->step = 0;
        packet->previous_stage_2 = NULL;
    }
}

extern i32 g_unk009ad3a8;
extern i32 g_unk00acc690;
extern u32 *g_unk00ad17f4;

i32 FUN_0046e1a0(Unk0046d970Value **entry) {
    i32 result = 0;
    if (((*entry)->flags_07 & 1) && g_unk009ad3a8 != g_unk00acc690) {
        result = 1;
    }
    if (g_unk00ad17f4 != NULL) {
        (*entry)->unk_00 = *g_unk00ad17f4;
        *g_unk00ad17f4 = g_unk00acc690;
    }
    return result;
}

struct STATUSPACKET_s;
typedef struct STATUSPACKET_s STATUSPACKET_s;
struct MISSIONDATA_s;

struct StatusPacket64;

// from lb1 batman/unk_004782f0.cpp
void FUN_0046e6c0(i32 unused, STATUSPACKET_s *packet) {
    NextStatusStage((struct StatusPacket64 *)packet);
}

extern f32 g_unk009bc590;
extern f32 g_unk009bc59c;
extern f32 g_unk00938cf0;
extern i16 g_unk009c52b4;
void FUN_00622b50(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, STATUSPACKET_s *packet, f32 phase);
void FUN_00620cb0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration);

// from lb1 batman/unk_004782f0.cpp
void FUN_0046fb90(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 title_alpha = 1.0f;
    f32 count_alpha = 1.0f;
    f32 scale = 0.0f;
    f32 phase;
    u32 colour;
    if (current == 0) {
        return;
    }
    switch (stage->step) {
        case -1:
            return;
        case 0:
            title_alpha = 0.0f;
            g_unk0090fab4 = 1.3f;
            g_unk009bc59c = 0.0f;
            g_unk0090fae0 = 0.7f;
            g_unk0090fae4 = g_unk0090fadc;
            break;
        case 1:
            count_alpha = stage->step_time / stage->step_duration;
            title_alpha = count_alpha;
            count_alpha = 1.0 - (NuSinApprox(0x4000 - (i32)(count_alpha * -32768.0)) + 1.0) * 0.5;
            scale = count_alpha;
            g_unk0090fae4 =
                1.0 + (1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(NuFdiv(stage->step_time, stage->step_duration) * -32768.0)) + 1.0) * 0.5)) *
                          g_unk0090fadc;
            break;
        case 2:
            count_alpha = 1.0f;
            title_alpha = 1.0f;
            scale = 1.0f;
            if (stage->step_time < stage->step_duration - 0.25) {
                g_unk0090fae4 =
                    NuSinApprox((i32)(NuFdiv(stage->step_time, stage->step_duration - 0.25) * 16384.0 + 49152.0) + 0x4000) * g_unk0090fa98;
            } else {
                g_unk0090fae4 = g_unk0090fa98;
            }
            break;
        case 3:
            scale = 1.0f;
            count_alpha = 1.0f;
            title_alpha = 1.0f;
            if (stage->step_time > stage->step_duration - jibberlen) {
                g_unk0090fae4 = (stage->step_time - (stage->step_duration - jibberlen)) / jibberlen;
            } else {
                g_unk0090fae4 = 0.0f;
            }
            phase = NuSinApprox(0x4000 - (i32)(g_unk0090fae4 * -32768.0));
            phase = NuFabs(phase);
            phase = 1.0 - phase;
            g_unk0090fae4 = phase * 0.25 + 1.0;
            break;
        case 4:
            title_alpha = 1.0f;
            phase = stage->step_time / (stage->step_duration * 0.5);
            phase = phase - 1.0;
            count_alpha = NuFabs(phase);
            scale = 1.0f;
            if (currentminikit == 0) {
                g_unk0090fae4 = 1.0f;
            } else {
                g_unk0090fae4 = 1.0 - (NuSinApprox(0x4000 - (i32)(NuFdiv(stage->step_time, stage->step_duration) * -32768.0)) + 1.0) * 0.5;
            }
            break;
        case 5:
            count_alpha = 1.0f;
            scale = 1.0f;
            title_alpha = 1.0 - stage->step_time / stage->step_duration;
            g_unk0090fae4 = 1.0f;
            if (stage->step_time < stage->step_duration) {
                FUN_00622b50(g_unk009bc590, g_unk009bc59c, g_unk0090faa4, g_unk0090fa98, 1.0f,
                             g_unk009aceb4[((Unk0046f650Area *)packet->area)->index].minikit_count, packet, 0.0f);
            }
            break;
    }
    if (stage->step <= 0) {
        return;
    }
    colour = ((u32)(u8)(title_alpha * 255.0) << 24) | 0xffffff;
    DrawStatusTextA(TTab[g_unk009c52b4], g_unk009bc594, 0.0f, scale * g_unk00938cf0, scale * StatusAltScale, colour, 0);
    if (currentminikit == 0) {
        DrawStatusTextA("?", 0, 0.0f, 0.0f, scale * g_unk0090fa84, ((u32)(u8)(count_alpha * 255.0) << 24) | 0xffffff, 0);
    } else {
        FUN_00622b50(0.0f, 0.0f, 1.0f, g_unk0090fa98 * g_unk0090fae4, 0.0f, currentminikit, packet, 0.0f);
    }
    if (pop_timer <= 0.0f) {
        FUN_00620cb0(currentminikit, packet->minikit_max, 0.0f, scale * -g_unk00938cf0, -g_unk009bc594, scale * StatusAltScale, colour,
                     0.0f, 0.0f);
    } else {
        FUN_00620cb0(currentminikit, packet->minikit_max, 0.0f, scale * -g_unk00938cf0, -g_unk009bc594, scale * StatusAltScale, colour,
                     0.5 - pop_timer, 0.5f);
    }
}

extern i32 g_unk00ad1db4;
extern f32 slideseek;
extern u32 PickupFlickerFrame;
static f32 g_unk009bc5c4;
i32 UpdateNewMiniKits(STATUSPACKET_s *packet, STATUS_STAGE_s *stage);
void FUN_006231c0(i32 count);
struct GAMEMESSAGE_s;
int FindGameMsgs(int type, int clear, int player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
void PlaySfx(char *name, nuvec_s *pos);

// from lb1 batman/unk_004782f0.cpp
void FUN_0046f650(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 now;
    if (pop_timer > 0.0f) {
        pop_timer -= elapsed;
    } else {
        pop_timer = 0.0f;
    }
    switch (stage->step) {
        case 0:
            g_unk00ad1db4 = packet->new_minikits;
            if (g_unk00ad1db4 <= 0) {
                currentminikit = g_unk009aceb4[((Unk0046f650Area *)packet->area)->index].minikit_count;
            } else {
                currentminikit = g_unk009aceb4[((Unk0046f650Area *)packet->area)->index].minikit_count - g_unk00ad1db4;
            }
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = 1.0f;
            g_unk009bc594 = 0;
            break;
        case 1:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            stage->step_time += elapsed;
            if (stage->step_duration <= stage->step_time) {
                stage->step_time = 0.0f;
                if (g_unk00ad1db4 == 0 && g_unk009aceb4[((Unk0046f650Area *)packet->area)->index].minikit_complete == 0) {
                    PlaySfx("TrueJedi_NOT", 0);
                    stage->step_duration = 1.0f;
                    stage->step = 4;
                    g_unk009bc5c4 = 0.0f;
                } else {
                    stage->step = 2;
                    stage->step_duration = 0.5f;
                    slideseek = 1.0f;
                }
            }
            break;
        case 2:
            now = stage->step_time + elapsed;
            g_unk009bc594 = 0;
            stage->step_time = now;
            if (stage->step_duration <= now) {
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fab8;
                stage->step = 3;
                PlaySfx("Jump", 0);
            }
            break;
        case 3:
            if (g_unk00ad1db4 > 0) {
                f32 previous = stage->step_time;
                stage->step_time += elapsed;
                now = stage->step_duration - jibberlen;
                if (previous < now && stage->step_time >= now) {
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("MK-Panel", 0);
                }
                if (UpdateNewMiniKits(packet, stage) == 1) {
                    if (currentminikit >= packet->minikit_count + packet->new_minikits) {
                        stage->step_duration = 1.0f;
                        stage->step_time = 0.0f;
                        g_unk009bc5c4 = 0.0f;
                        stage->step = 4;
                    } else {
                        stage->step = 2;
                        stage->step_duration = 0.5f;
                        stage->step_time = 0.0f;
                    }
                }
            } else {
                stage->step_time = 0.0f;
                stage->step_duration = 3.0f;
                g_unk009bc5c4 = 0.0f;
                stage->step = 4;
            }
            if (stage->step == 4) {
                if (packet->flags_word & 0x10) {
                    stage->step_duration = 1.0f;
                    stage->step = 5;
                } else {
                    PlaySfx("TrueJedi_NOT", 0);
                }
            }
            break;
        case 4:
            g_unk009bc594 = 0;
            stage->step_time += elapsed;
            if (stage->step_duration <= stage->step_time) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
        case 5: {
            f32 previous;
            SetDrawGoldBrick(packet, 5);
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_duration <= stage->step_time) {
                if (previous < stage->step_duration) {
                    FUN_006231c0(10);
                    NewStatusRumbleBuzz(-1, 1.0f, 0.1f, 0);
                    GameAudio_PlaySfx(0x70, 0, 0, 0);
                } else if (!FindGameMsgs(1, 0, -1, (GAMEMESSAGE_s *)NULL, (GAMEMESSAGE_s **)NULL)) {
                    PlaySfx("Shop_BuyCheat", 0);
                    NextStatusStage((StatusPacket64 *)packet);
                }
            } else {
                u32 frame = PickupFlickerFrame;
                if (frame % 6 < 3 && (frame - 1) % 6 >= 3) {
                    NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 2);
                }
            }
            break;
        }
    }
}

extern f32 g_unk009bc598;
extern f32 g_unk00938cf0;
extern i16 g_unk009c50b0;
extern i16 g_unk009c528c;
extern i16 g_unk009c5288;
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" int sprintf(char *buf, const char *fmt, ...);
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);

// from lb1 batman/unk_004782f0.cpp
void FUN_0046ec90(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    char text[32];
    f32 full_fade = 1.0f;
    f32 scale_in = 1.0f;
    f32 scale_out = 1.0f;
    f32 title_alpha;
    f32 bar_alpha;
    f32 percent_alpha;
    f32 percent_scale;
    f32 mode_scale;
    f32 title_scale;
    u16 title_angle;
    u16 mode_angle;
    u32 percent_angle;
    u32 colour;
    if (current == 0) {
        return;
    }
    title_alpha = 0.0f;
    bar_alpha = 0.0f;
    percent_alpha = 0.0f;
    percent_scale = 0.0f;
    mode_scale = 0.0f;
    title_scale = 0.0f;
    mode_angle = 0;
    title_angle = 0;
    percent_angle = 0;
    switch (stage->step) {
        case -1:
            return;
        case 0:
            percent_angle = 0;
            mode_angle = 0;
            g_unk0090fad0 = 0.33f;
            title_angle = 0;
            g_unk0090fab4 = 1.3f;
            g_unk0090fad4 = -0.7f;
            title_scale = 0.0f;
            mode_scale = 0.0f;
            bar_alpha = 0.0f;
            title_alpha = 0.0f;
            break;
        case 1:
            bar_alpha = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(NuFdiv(stage->step_time, stage->step_duration) * -32768.0)) + 1.0) * 0.5);
            percent_angle = g_unk009bc594;
            mode_angle = 0;
            title_angle = 0;
            title_alpha = bar_alpha;
            percent_scale = bar_alpha;
            title_scale = 0.0f;
            mode_scale = 0.0f;
            break;
        case 2:
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            title_scale = (f32)(NuSinApprox((i32)(stage->step_time / stage->step_duration * 16384.0 + 32768.0) + 0x4000) + 1.0);
            title_angle = g_unk009bc594;
            mode_angle = 0;
            percent_angle = 0;
            mode_scale = 0.0f;
            break;
        case 3:
            mode_angle = 0;
            title_angle = 0;
            bar_alpha = 1.0f;
            percent_angle = 0;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            title_scale = 1.0f;
            mode_scale = 0.0f;
            break;
        case 4:
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            title_scale = 1.0f;
            mode_scale = (f32)(NuSinApprox((i32)(stage->step_time / stage->step_duration * 16384.0 + 32768.0) + 0x4000) + 1.0);
            percent_angle = 0;
            title_angle = 0;
            mode_angle = (u16)-g_unk009bc594;
            break;
        case 5:
            percent_angle = 0;
            mode_angle = 0;
            title_angle = 0;
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            full_fade = stage->step_time;
            if (full_fade > 1.0f) {
                full_fade = 1.0f;
            }
            full_fade = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
            break;
        case 6:
            percent_angle = 0;
            mode_angle = 0;
            title_angle = 0;
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            if (stage->step_time < 1.0f) {
                full_fade = stage->step_time;
            } else {
                full_fade = stage->step_time < stage->step_duration ? 1.0f : 1.0f;
            }
            full_fade = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
            if (full_fade < 1.0f) {
                scale_in = (f32)(1.0 + full_fade * 0.5);
                scale_out = (f32)(1.0 - full_fade * 0.5);
            }
            break;
        case 7:
            percent_angle = 0;
            mode_angle = 0;
            title_angle = 0;
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_alpha =
                (f32)(1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5));
            break;
        case 8:
            if (stage->step_time < 1.0f) {
                full_fade = 1.0f - stage->step_time;
            } else {
                full_fade = 0.0f;
            }
            percent_angle = g_unk009bc594;
            title_angle = g_unk009bc594;
            mode_angle = (u16)-g_unk009bc594;
            full_fade = NuCosApprox((i32)(full_fade * 16384.0 + 49152.0));
            bar_alpha = full_fade;
            title_alpha = full_fade;
            percent_scale = full_fade;
            mode_scale = full_fade;
            title_scale = full_fade;
            break;
    }
    if (stage->step <= 0) {
        return;
    }
    title_scale *= StatusAltScale;
    mode_scale *= StatusAltScale;
    percent_scale *= StatusAltScale;
    NuStrCpy(text, TTab[g_unk009c50b0]);
    colour = ((u32)(u8)(title_alpha * 128.0) << 24) | 0xffffff;
    DrawStatusTextA(text, title_angle, title_scale * g_unk009bc598, title_scale * g_unk00938cf0, title_scale, colour, 0);
    NuStrCpy(text, TTab[(packet->flags_word & 0x40) ? g_unk009c528c : g_unk009c5288]);
    DrawStatusTextA(text, mode_angle, mode_scale * g_unk009bc598, -g_unk00938cf0 * mode_scale, mode_scale, colour, 0);
    if (stage->step == 6) {
        colour = ((u32)(u8)((1.0f - full_fade) * 64.0) << 24) | 0xbfff;
        DrawStatusTextA("100%", 0, 0.0f, -0.2f, StatusAltScale * scale_in, colour, 0);
        DrawStatusTextA("100%", 0, 0.0f, -0.2f, StatusAltScale * scale_out, colour, 0);
    } else if (stage->step == 7) {
        sprintf(text, "%i%%", (i32)packet->true_hero_percent);
        DrawStatusTextA(text, percent_angle, 0.0f, -0.2f, percent_scale, ((u32)(u8)(percent_alpha * 255.0) << 24) | 0xbfff, 0);
    } else if (stage->step < 6) {
        sprintf(text, "%i%%", (i32)packet->true_hero_percent);
        DrawStatusTextA(text, percent_angle, 0.0f, -0.2f, percent_scale, ((u32)(u8)(title_alpha * 255.0) << 24) | 0xbfff, 0);
    }
    FUN_004deae0(0.0f, percent_scale * -0.0, (i32)packet->true_hero_percent, 100, 1.0f, (f32)(percent_scale * 1.5), bar_alpha,
                 percent_angle);
}

void FUN_0046e6d0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case -1:
            return;
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = g_unk0090fa90;
            g_unk009bc594 = 0;
            packet->true_hero_percent = 0.0f;
            break;
        case 1:
            stage->step_time += elapsed;
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                stage->step = 2;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 2:
            stage->step_time += elapsed;
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->step = 3;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa94;
                packet->true_hero_percent = 0.0f;
                g_unk0090fad8 = 5.0f;
            }
            break;
        case 3:
            stage->step_time += elapsed;
            g_unk009bc594 = 0;
            if (stage->step_time >= stage->step_duration) {
                stage->step = 4;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 4:
            stage->step_time += elapsed;
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->step = 5;
                stage->step_time = 0.0f;
                stage->step_duration = 3.0f;
            }
            break;
        case 5: {
            f32 target;
            f32 percent;
            SetDrawGoldBrick(packet, 3);
            if (!(packet->flags_word & 4)) {
                target = packet->collected_score * 100.0f / packet->true_hero_target;
                if (target > 99.0f) {
                    target = 99.0f;
                }
            } else {
                target = 100.0f;
            }
            stage->step_time += elapsed;
            percent = packet->true_hero_percent + 100.0 / stage->step_duration * elapsed;
            packet->true_hero_percent = percent;
            if (target < percent) {
                packet->true_hero_percent = target;
            } else if (g_unk0090fad8 <= percent) {
                PlaySfx("Status_GoldBarDec", 0);
                g_unk0090fad8 += 10.0f;
            }
            if (stage->step_time > stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step_duration = 1.0f;
                if (packet->stage->type == 2) {
                    stage->step = 7;
                    PlaySfx("TrueJedi_NOT", 0);
                } else {
                    stage->step = 6;
                    GameAudio_PlaySfx(0x35, 0, 0, 0);
                }
            }
            break;
        }
        case 6:
            if (stage->step_time == 0.0f) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            g_unk009bc594 = 0;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 8;
                stage->step_duration = 1.0f;
            }
            break;
        case 7:
            g_unk009bc594 = 0;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                stage->step = 8;
                stage->step_time = 0.0f;
                stage->step_duration = 1.0f;
            }
            break;
        case 8:
            stage->step_time += elapsed;
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

extern i32 g_unk00ad1db4;
extern i32 currentminikit;
extern "C" void IncreaseScore(u32 *score, u64 amount, i32 apply_multiplier);

void FUN_0046f5d0(Unk47e300State *stage, StatusPacket64 *packet) {
    if (!(packet->flags & 2)) {
        currentminikit += g_unk00ad1db4;
        if (packet->flags & 0x10) {
            if (!(stage->state == 6 && stage->time >= stage->duration)) {
                IncreaseScore(packet->score, 50000, 0);
            }
        }
    }
    NextStatusStage(packet);
}

extern i16 g_unk00908890;
i32 AddToCollection(i32 id);

void FUN_00470270(i32 unused, StatusPacket64 *packet) {
    AddToCollection(g_unk00908890);
    NextStatusStage(packet);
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
extern f32 g_unk0093d780;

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
int FUN_0064e810(int unused, f32 *p);
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type);
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red, unsigned char green, unsigned char blue, float field_0xd4);
extern nuvec_s g_unk0093dd50;

extern "C" void NextStatusStage(StatusPacket64 *packet);
typedef struct STATUSPACKET_s STATUSPACKET_s;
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

void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon, void *special);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern i16 g_unk00908890;
extern i16 g_unk009c5124;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

struct Unk004703d0Character { // size 0x48
    i32 name_id;              // 0x00
    u8 pad04[0x44];
};

// from lb1 batman/unk_004782f0.cpp
void FUN_004703d0(STATUS_STAGE_s *stage, void *packet, i32 current) {
    f32 icon_alpha = 0.0f;
    f32 title_alpha;
    i32 sliding;
    if (current == 0 || stage->step <= 0) {
        return;
    }
    sliding = 1;
    if (stage->step_time < 0.5f) {
        title_alpha = stage->step_time * 2.0f;
    } else if (stage->step_time < 3.5) {
        title_alpha = 1.0f;
    } else if (stage->step_time < 4.0f) {
        icon_alpha = (stage->step_time - 3.5) * 2.0;
        title_alpha = 1.0f - icon_alpha;
    } else {
        title_alpha = 0.0f;
        if (stage->step_time < 6.0f) {
            icon_alpha = 1.0f;
        } else if (stage->step_time < 6.5) {
            icon_alpha = 1.0f - (stage->step_time - 6.0) * 2.0;
            sliding = 0;
        } else {
            return;
        }
    }
    if (icon_alpha > 0.0f) {
        DrawCharIcon(g_unk00908890, 0.0f, (sliding ? (1.0f - NuSinApprox((i32)(icon_alpha * 16384.0f))) * -0.5f : 0.0f) + 0.225f, 0.0f,
                     0.4f, 0xd1, icon_alpha, icon_alpha, 1, 0);
        SmartTextEx(TTab[((Unk004703d0Character *)CDataList)[g_unk00908890].name_id], 0.0f, -0.1f, 1.0f, g_unk0090faac, g_unk0090faac,
                    g_unk0090faac, 0, (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (i32)(icon_alpha * 128.0f));
    }
    if (title_alpha > 0.0f) {
        DrawStatusTextA(TTab[g_unk009c5124], g_unk009bc594, 0.0f, 0.225f, 0.7f,
                        ((u32)(title_alpha * 255.0) << 24) | ((u32)(u8)StatusBlue << 16) | ((u32)(u8)StatusGreen << 8) | (u8)StatusRed, 0);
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
extern f32 g_unk0093d7ac;

extern "C" void NextStatusStage(StatusPacket64 *packet);

// from lb1 legogame/unk_004782f0.cpp
void FUN_00470720(i32 unused, StatusPacket64 *packet) {
    NextStatusStage(packet);
}

extern u8 g_unk009ad3c6;

// from lb1 batman/unk_004782f0.cpp
void FUN_00471cc0(i32 unused, STATUSPACKET_s *packet) {
    if (g_unk009ad3c6 <= 0x3c) {
        NextStatusStage((StatusPacket64 *)packet);
    }
}

extern i16 g_unk009c52b8;
extern "C" f32 COINTOTAL_COINSIZE;
extern f32 g_unk00918abc;
extern f32 g_unk00918ac4;
extern "C" f32 StatusIconY;
extern "C" f32 StatusIconsOnOff(f32 blend);
extern "C" void Text_MakeScore(u32 score, char *text);
extern f32 g_unk00ad81e8;
extern i32 g_unk00918acc;
extern i32 g_unk00918ad0;
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red, i32 green, i32 blue);
extern "C" void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                         u8 alpha);
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);

// from lb1 batman/unk_004782f0.cpp
void FUN_00471340(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 players_scale = 0.0f;
    f32 total_scale = 0.0f;
    f32 total_ratio = 0.0f;
    f32 title_alpha = 1.0f;
    f32 y_offset = g_unk00918a64;
    u16 title_angle = 0;
    u16 right_angle = 0;
    u16 left_angle = 0;
    f32 players_y;
    i32 player;
    char text[8];
    if (current == 0) {
        return;
    }
    switch (stage->step) {
        case 0:
            title_alpha = 0.0f;
            break;
        case 1:
            if (stage->step_time < g_unk0090fa90) {
                total_scale = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / g_unk0090fa90 * -32768.0)) + 1.0) * 0.5;
                title_alpha = total_scale;
                players_scale = 0.0f;
                right_angle = 0;
                left_angle = 0;
                title_angle = g_unk009bc594;
            } else if (stage->step_time < g_unk0090fa90 * 2.0) {
                total_scale = 1.0f;
                title_alpha = 1.0f;
                players_scale =
                    1.0 - (NuSinApprox(0x4000 - (i32)((stage->step_time - g_unk0090fa90) / g_unk0090fa90 * -32768.0)) + 1.0) * 0.5;
                right_angle = g_unk009bc594;
                left_angle = -g_unk009bc594;
                title_angle = 0;
            } else {
                left_angle = 0;
                total_scale = 1.0f;
                right_angle = 0;
                players_scale = 1.0f;
                title_alpha = 1.0f;
                title_angle = 0;
            }
            StatusIconY = StatusIconsOnOff(NuFdiv(stage->step_time, stage->step_duration));
            y_offset = -g_unk00938cf0;
            break;
        case 2:
            left_angle = 0;
            title_angle = 0;
            right_angle = 0;
            y_offset = -g_unk00938cf0;
            players_scale = 1.0f;
            total_scale = 1.0f;
            break;
        case 3:
            left_angle = 0;
            title_angle = 0;
            right_angle = 0;
            y_offset = -g_unk00938cf0;
            players_scale = 1.0f;
            total_scale = 1.0f;
            total_ratio = stage->step_time / stage->step_duration;
            break;
        case 4:
            title_angle = g_unk009bc594;
            right_angle = g_unk009bc594;
            title_alpha = 1.0f - stage->step_time;
            left_angle = -g_unk009bc594;
            players_scale = 1.0 - (NuSinApprox(0x4000 - (i32)((1.0f - stage->step_time / stage->step_duration) * -32768.0)) + 1.0) * 0.5;
            total_scale = players_scale;
            y_offset = -g_unk00938cf0;
            break;
    }
    if (stage->step <= 0) {
        return;
    }
    players_y = y_offset * players_scale;
    for (player = 0; player < 2; player++) {
        f32 alpha;
        f32 coin_x;
        f32 text_x;
        u32 coins;
        i32 object_index;
        Text_MakeScore(packet->coins_remaining[player], text);
        if (packet->player_active[player] != 0) {
            alpha = 1.0f;
        } else {
            alpha = title_alpha * 0.25;
        }
        coins = packet->coins_remaining[player];
        object_index = coins >= 10000 ? 0x106 : coins >= 1000 ? 0xed : coins >= 100 ? 0xe5 : 0xdd;
        if (player == 0) {
            coin_x = -0.75f;
            text_x = -0.75f;
        } else {
            coin_x = 0.75f;
            text_x = 0.75f;
        }
        if (WORLD->lev_objs[object_index].active != 0) {
            DrawPanel3DObject(players_scale * coin_x, players_y, 1.0f, players_scale * StatusAltScale, players_scale * StatusAltScale,
                              players_scale * StatusAltScale, 0, 0, player != 0 ? right_angle : left_angle,
                              &WORLD->lev_objs[object_index].special, 0, alpha);
        }
        DrawStatusTextA(text, player != 0 ? right_angle : left_angle, players_scale * text_x, players_y, players_scale * StatusAltScale,
                        ((u32)(alpha * 255.0) << 24) | 0xbfff, player != 0 ? 8 : 2);
    }
    if (stage->step == 3) {
        char total[32];
        f64 size;
        f32 grow;
        f32 shrink;
        f32 coin_scale;
        f32 coin_size;
        Text_MakeScore(*packet->score, total);
        size = g_unk00918abc * players_scale * StatusAltScale * total_scale * 1.5;
        grow = 1.0f + total_ratio * 0.5;
        grow = grow * size;
        shrink = 1.0f - total_ratio * 0.5;
        shrink = shrink * size;
        Text3DEx(total, 0.0f, 0.0f, 1.0f, shrink, shrink, shrink, 0, 0xff, 0xbf, 0, (u8)(i32)((1.0f - total_ratio) * 128.0));
        Text3DEx(total, 0.0f, 0.0f, 1.0f, grow, grow, grow, 0, 0xff, 0xbf, 0, (u8)(i32)((1.0f - total_ratio) * 128.0));
        coin_scale = total_scale * StatusAltScale * 1.5;
        coin_size = COINTOTAL_COINSIZE * coin_scale * NuSinApprox((i32)(title_alpha * 16384.0));
        if (WORLD->lev_objs[g_unk00918acc].active != 0) {
            DrawPanel3DObject(-(g_unk00ad81e8 * 0.5) - coin_scale * g_unk00918ac4, 0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                              &WORLD->lev_objs[g_unk00918acc].special, 0, 1.0f);
        }
        if (WORLD->lev_objs[g_unk00918ad0].active != 0) {
            DrawPanel3DObject(coin_scale * g_unk00918ac4 + g_unk00ad81e8 * 0.5, 0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                              &WORLD->lev_objs[g_unk00918ad0].special, 0, 1.0f);
        }
    } else {
        CoinTotal_Draw(*packet->score, 0.0f, total_scale * StatusAltScale * 1.5, 1, title_alpha, 0xff, 0xbf, 0);
    }
    if (title_alpha < 0.0f) {
        title_alpha = 0.0f;
    } else if (title_alpha > 1.0f) {
        title_alpha = 1.0f;
    }
    DrawStatusTextA(TTab[g_unk009c52b8], title_angle, 0.0f, total_scale * g_unk00938cf0, total_scale * StatusAltScale,
                    ((u32)(title_alpha * 255.0) << 24) | 0xffffff, 0);
}

// from lb1 batman/unk_004782f0.cpp
void FUN_00472eb0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous = stage->step_time;
    if (stage->step >= 0) {
        stage->step_time = elapsed + stage->step_time;
    }
    switch (stage->step) {
        case 0:
            g_unk009bc5a0 = 0;
            g_unk009bc58c = *(u32 *)packet->lsw_packet;
            stage->step_duration = 0.15f;
            stage->step = 1;
            break;
        case 1:
            if (stage->step_time >= stage->step_duration) {
                g_unk009bc5a0++;
                stage->step_time = 0.0f;
            }
            if (g_unk009bc5a0 < 10) {
                break;
            }
            stage->step_time = 0.0f;
            stage->step_duration = 1.5f;
            stage->step = 2;
            g_unk009bc5a0 = 0;
            do {
                if ((g_unk009bc58c & (1 << g_unk009bc5a0)) == 0 && (g_unk00acc690 & (1 << g_unk009bc5a0)) != 0) {
                    stage->step_time = 0.0f;
                    PlaySfx("LegoClicks", 0);
                    g_unk009bc5a4 = 0;
                    break;
                }
                g_unk009bc5a0++;
            } while (g_unk009bc5a0 < 10);
            if (g_unk009bc5a0 == 10) {
                stage->step_duration = 1.0f;
                stage->step = 3;
                stage->step_time = 0.0f;
            }
            break;
        case 2:
            if (previous < 1.0f && stage->step_time >= 1.0f) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (stage->step_time > stage->step_duration) {
                g_unk009bc58c |= 1 << g_unk009bc5a0;
                for (g_unk009bc5a0++; g_unk009bc5a0 < 10; g_unk009bc5a0++) {
                    if ((g_unk009bc58c & (1 << g_unk009bc5a0)) == 0 && (g_unk00acc690 & (1 << g_unk009bc5a0)) != 0) {
                        stage->step_time = 0.0f;
                        PlaySfx("LegoClicks", 0);
                        g_unk009bc5a4 = 0;
                        break;
                    }
                }
            }
            if (g_unk009bc5a0 == 10) {
                stage->step_duration = 1.0f;
                stage->step = 3;
                stage->step_time = 0.0f;
            }
            break;
        case 3:
            if (stage->step_time > stage->step_duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

struct Unk00470aa0Area {
    u8 pad00[0x82];
    i8 cheat; // 0x82
};

extern i16 g_unk009c512c;

// from lb1 batman/unk_004782f0.cpp
void FUN_00470aa0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    if (current == 0 || stage->step <= 0) {
        return;
    }
    f32 title_scale = 0.0f;
    f32 cheat_scale = 0.0f;
    f32 title_alpha = 0.0f;
    f32 cheat_alpha = 0.0f;
    f32 brick_scale = 1.0f;
    i32 title_angle = 0;
    i32 cheat_angle = 0;
    switch (stage->step) {
        case 1:
            brick_scale = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5;
            title_angle = 0;
            cheat_angle = 0;
            cheat_alpha = 0.0f;
            cheat_scale = 0.0f;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            break;
        case 2:
            cheat_alpha = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5;
            cheat_angle = g_unk009bc594;
            title_angle = 0;
            cheat_scale = cheat_alpha;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            break;
        case 3:
            cheat_alpha = 1.0f;
            title_angle = 0;
            cheat_scale = 1.0f;
            cheat_angle = 0;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            break;
        case 4:
            cheat_alpha = 1.0f;
            cheat_scale = 1.0f;
            title_alpha = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5;
            cheat_angle = 0;
            title_angle = (u16)-g_unk009bc594;
            title_scale = title_alpha;
            break;
        case 5:
            cheat_alpha = 1.0f;
            title_angle = 0;
            cheat_scale = 1.0f;
            cheat_angle = 0;
            title_alpha = 1.0f;
            title_scale = 1.0f;
            break;
        case 6:
            title_alpha = 1.0f;
            title_angle = 0;
            title_scale = 1.0f;
            cheat_angle = 0;
            cheat_alpha = 1.0f;
            cheat_scale = 1.0f;
            brick_scale = NuSinApprox((i32)(stage->step_time / stage->step_duration * 32768.0)) * 0.25 + 1.0;
            break;
        case 7:
            title_alpha = 1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5);
            cheat_angle = g_unk009bc594;
            title_angle = (u16)-g_unk009bc594;
            cheat_alpha = title_alpha;
            title_scale = title_alpha;
            cheat_scale = title_alpha;
            brick_scale = title_alpha;
            break;
    }
    cheat_scale *= StatusAltScale;
    title_scale *= StatusAltScale;
    DrawStatusTextA(TTab[*CheatSystem->cheats[((Unk00470aa0Area *)packet->area)->cheat].text->id], cheat_angle, 0.0f,
                    cheat_scale * g_unk00938cf0, cheat_scale, ((u32)(cheat_alpha * 255.0) << 24) | 0xa0af5, 0);
    u16 rotation = (u16)(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25 * 65536.0);
    DrawPanel3DObjectNoAlpha(0.0f, 0.0f, 1.0f, brick_scale, brick_scale, brick_scale, (u16)(NuSinApprox(rotation * 2) * 1820.0), rotation,
                             0, (nuhspecial_s *)(((Unk47c860World *)WORLD)->panels + 255), 2);
    DrawStatusTextA(TTab[g_unk009c512c], title_angle, 0.0f, title_scale * -g_unk00938cf0, title_scale,
                    ((u32)(title_alpha * 255.0) << 24) | 0xa0af5, 0);
}

struct Unk47be50Area {
    u8 pad0[0x86];
    i8 cheat; // 0x86
};

struct Unk47be50Packet {
    u8 gap0[0x14 - 0x0];
    Unk47be50Area *area;
};

extern f32 g_unk00966b50;
extern const f32 kPanelZ;

extern i16 g_unk009cd76c;

// from lb1 legogame/unk_004782f0.cpp
// from lb1 batman/unk_004782f0.cpp
void FUN_00470730(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    if (stage->step >= 0) {
        stage->step_time = elapsed + stage->step_time;
    }
    switch (stage->step) {
        case 0:
            g_unk009bc594 = 0;
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = g_unk0090fa90;
            break;
        case 1:
            g_unk009bc594 = 0;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 2;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 2:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa94;
                stage->step = 3;
            }
            break;
        case 3:
            g_unk009bc594 = 0;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 4;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 4:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa94;
                stage->step = 5;
            }
            break;
        case 5:
            g_unk009bc594 = 0;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 6;
                stage->step_duration = g_unk0090fa94;
            }
            break;
        case 6:
            g_unk009bc594 = 0;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 7;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 7:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

extern i32 g_unk00ad20f4;
static i32 g_unk009bc5c8;
extern "C" void IncreaseScore(u32 *score, u64 amount, i32 apply_multiplier);
void PlaySfx(char *name, nuvec_s *pos);

void FUN_00471030(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    i32 i;
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = g_unk0090fa90 * 2.0 + g_unk0090fa94;
            g_unk009bc594 = 0;
            g_unk00ad20f4 = 1;
            break;
        case 1:
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                stage->step = 2;
            }
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 8.0);
            break;
        case 2:
            g_unk009bc5c8 = 0;
            g_unk009bc594 = 0;
            for (i = 0; i < 2; i++) {
                u32 remaining = packet->coins_remaining[i];
                if (remaining > 0) {
                    u32 limit = 100;
                    i32 rate = 40;
                    i32 amount;
                    while (packet->coins_remaining[i] >= limit) {
                        limit *= 10;
                        rate *= 10;
                    }
                    amount = (i32)(rate * elapsed);
                    if ((u32)amount > remaining) {
                        amount = remaining;
                    } else if (amount < 1) {
                        amount = 1;
                    }
                    packet->coins_remaining[i] = remaining - amount;
                    IncreaseScore(packet->score, amount, 0);
                    if (packet->coins_remaining[i] == 0) {
                        g_unk009bc5c8++;
                    }
                } else {
                    g_unk009bc5c8++;
                }
            }
            PlaySfx("PickupCoin", 0);
            if (g_unk009bc5c8 == 2) {
                stage->step = 3;
                stage->step_time = 0.0f;
                stage->step_duration = 1.0f;
                if (packet->coins_collected[0] + packet->coins_collected[1] == 0) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                    NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                } else {
                    PlaySfx("Shop_BuyCheat", 0);
                    NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                }
            }
            break;
        case 3:
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                stage->step = 4;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 4:
            stage->step_time += elapsed;
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

void FUN_00623690(STATUSPACKET_s *packet, i32 current, f32 alpha);
extern i16 g_unk009c526c;
void DrawPlayerIconPrompts(i32 active0, i32 text0, f32 alpha0, i32 a3, i32 a4, i32 a5, i32 a6, i32 active1, i32 text1, f32 alpha1, i32 a10,
                           i32 a11, i32 a12, i32 a13);

void FUN_00472d60(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    if (current == 0) {
        return;
    }
    switch (stage->step) {
        case -1:
            return;
        case 0:
            if (stage->step_time < 0.5f) {
                FUN_00623690(packet, 0, NuSinApprox((i32)((stage->step_time + stage->step_time) * 16384.0)));
            } else {
                FUN_00623690(packet, 1, 1.0f);
                DrawPlayerIconPrompts(packet->player_active[0], g_unk009c526c, 1.0f, -1, -1, -1, -1, packet->player_active[1],
                                      g_unk009c526c, 1.0f, -1, -1, -1, -1);
            }
            break;
        case 1:
        case 2:
            alpha = 1.0f - NuSinApprox((i32)(stage->step_time / stage->step_duration * 16384.0));
            FUN_00623690(packet, 0, alpha);
            break;
    }
}

extern f32 pop_timer;
extern "C" void IncreaseScore(u32 *score, u64 amount, i32 apply_multiplier);
extern "C" void Text_MakeScore(u32 score, char *text);
extern f32 STATSPOSY;
extern u8 g_unk009ad3c6;
extern i16 g_unk009c50b0;
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);
extern i16 g_unk009c528c;
extern i16 g_unk009c5288;
struct GAMEMESSAGE_s;
extern "C" struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale,
                                                unsigned char red, unsigned char green, unsigned char blue, u32 flags, float duration);
extern f32 CoinTotalScale;
void PlaySfx(char *name, nuvec_s *pos);
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type);

// from lb1 batman/unk_004782f0.cpp
void FUN_00471ce0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous = stage->step_time;
    char text[256];
    nuvec_s position;
    f32 accumulated = elapsed + stage->step_time;
    stage->step_time = accumulated;
    switch (stage->step) {
        case 0:
            g_unk009bc594 = 0;
            stage->step_time = pop_timer = 0.0f;
            stage->step = 1;
            stage->step_duration = g_unk0090fa90;
            break;
        case 1:
            g_unk009bc594 = 0;
            if (stage->step_duration <= accumulated) {
                stage->step = 2;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 2:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_duration <= accumulated) {
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa94;
                stage->step = 3;
            }
            break;
        case 3:
            g_unk009bc594 = 0;
            if (stage->step_duration <= accumulated) {
                stage->step = 4;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa90;
            }
            break;
        case 4:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_duration <= accumulated) {
                stage->step = 5;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa94;
            }
            break;
        case 5:
            g_unk009bc594 = 0;
            if (stage->step_duration <= accumulated) {
                stage->step_time = 0.0f;
                stage->step = 6;
                stage->step_duration = 2.5f;
            }
            break;
        case 6:
            g_unk009bc594 = 0;
            if (stage->step_duration <= accumulated) {
                if (packet->displayed_gold_bricks < g_unk009ad3c6) {
                    stage->step_time = 0.0f;
                    stage->step_duration = 2.5f;
                    stage->step = 6;
                } else {
                    stage->step_time = 0.0f;
                    stage->step_duration = g_unk0090fa94;
                    stage->step = 7;
                }
            } else if (previous == 0.0f) {
                i16 message_id;
                char *message;
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                packet->displayed_gold_bricks++;
                position.x = 0.0f;
                position.y = 0.0375f;
                position.z = 1.0f;
                message_id = packet->gold_brick_messages[packet->displayed_gold_bricks];
                if (message_id == g_unk009c50b0) {
                    NuStrCpy(text, TTab[message_id]);
                    NuStrCat(text, " - ");
                    NuStrCat(text, TTab[(packet->flags_word & 0x40) != 0 ? g_unk009c528c : g_unk009c5288]);
                    message = text;
                } else {
                    message = TTab[message_id];
                }
                AddGameMessage(message, &position, 0.7f, &position, 0.7f, 255, 0, 127, 0x4020, 2.0f);
                if (packet->displayed_gold_bricks > 60) {
                    IncreaseScore(packet->score, 100000, 0);
                    CoinTotalScale = 1.5f;
                    PlaySfx("Shop_BuyCheat", 0);
                    Text_MakeScore(100000, text);
                    AddFancyMessage(text, 0.0f, -STATSPOSY, 0.5f, 1.25f, 0, 0);
                }
            }
            break;
        case 7:
            g_unk009bc594 = 0;
            if (stage->step_duration <= accumulated) {
                stage->step = 8;
                stage->step_time = 0.0f;
                stage->step_duration = g_unk0090fa90;
            }
        case 8:
            g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

extern f32 g_unk00938cf0;
extern "C" i16 dat_00880728;
extern i16 g_unk009c5110;
extern i16 g_unk009c5a84;
extern "C" i16 g_unk009c5248;
extern i16 g_unk009c50b8;
extern i16 g_unk009c50cc;
extern "C" f32 StatusAltTextScale;
extern f32 CoinTotalScale;
extern f32 STATSPOSY;
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red, i32 green, i32 blue);
extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);
extern struct AREADATA_s *ADataList;

struct Unk004740f0Mission {
    u8 pad00[0x10];
    u16 time; // 0x10
};

struct Unk004740f0Area { // size 0xac
    u8 pad00[0x88];
    u16 challenge_trial_time; // 0x88
    u8 pad8a[0xac - 0x8a];
};

#define STATUS_RGBA(r, g, b, a) (((((((b) & 0xff) | ((a) << 8)) << 8) | ((g) & 0xff)) << 8) | ((r) & 0xff))

// from lb1 batman/unk_004782f0.cpp
void FUN_004740f0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    char text[256];
    if (current == 0) {
        return;
    }
    if (stage->step > 0) {
        f32 alpha1;
        f32 scale1;
        f32 alpha2;
        f32 scale2;
        u16 angle1;
        u16 angle2;
        if (stage->step_time < g_unk0090fa90) {
            scale1 = alpha1 = stage->step_time / g_unk0090fa90;
            angle1 = g_unk009bc594;
            angle2 = 0;
            alpha2 = 0.0f;
            scale2 = 0.0f;
        } else if (stage->step_time < g_unk0090fa90 + g_unk0090fa94) {
            angle1 = 0;
            angle2 = 0;
            alpha1 = 1.0f;
            scale1 = 1.0f;
            alpha2 = 0.0f;
            scale2 = 0.0f;
        } else if (stage->step_time < g_unk0090fa90 * 2.0 + g_unk0090fa94) {
            alpha1 = 1.0f;
            angle1 = 0;
            scale1 = 1.0f;
            angle2 = (u16)-g_unk009bc594;
            scale2 = alpha2 = (stage->step_time - (g_unk0090fa90 + g_unk0090fa94)) / g_unk0090fa90;
        } else if (stage->step_time > stage->step_duration - g_unk0090fa90) {
            alpha2 = stage->step_duration - stage->step_time;
            angle1 = g_unk009bc594;
            angle2 = (u16)-g_unk009bc594;
            alpha2 = alpha2 / g_unk0090fa90;
            scale2 = alpha2;
            alpha1 = alpha2;
            scale1 = alpha2;
        } else {
            angle2 = 0;
            angle1 = 0;
            alpha2 = 1.0f;
            scale2 = 1.0f;
            alpha1 = 1.0f;
            scale1 = 1.0f;
        }
        if (alpha1 > 0.0f) {
            scale1 *= StatusAltScale;
            scale2 *= StatusAltScale;
            i32 a1 = alpha1 * 255.0;
            i32 a2 = alpha2 * 255.0;
            if (stage->type == 0xd) {
                DrawStatusTextA(TTab[dat_00880728], angle1, 0.0f, scale1 * g_unk00938cf0, scale1,
                                STATUS_RGBA(StatusRed, StatusGreen, StatusBlue, a1), 0);
                DrawStatusTextA(TTab[g_unk009c5110], angle2, 0.0f, -g_unk00938cf0 * scale2, scale2,
                                STATUS_RGBA(StatusRed, StatusGreen, StatusBlue, a2), 0);
            } else if (stage->type == 8) {
                DrawStatusTextA(TTab[g_unk009c5a84], angle1, 0.0f, scale1 * g_unk00938cf0, scale1,
                                STATUS_RGBA(StatusRed, StatusGreen, StatusBlue, a1), 0);
                DrawStatusTextA(TTab[g_unk009c5a84], angle2, 0.0f, -g_unk00938cf0 * scale2, scale2,
                                STATUS_RGBA(StatusRed, StatusGreen, StatusBlue, a2), 0);
            } else if (stage->type == 0x17) {
                i32 red;
                i32 green;
                i32 blue;
                if (packet->challenge_state == 2) {
                    red = green = blue = 0xff;
                } else {
                    red = StatusRed;
                    green = StatusGreen;
                    blue = StatusBlue;
                }
                DrawStatusTextA(TTab[g_unk009c5248], angle2, 0.0f, scale2 * g_unk00938cf0, scale2, STATUS_RGBA(red, green, blue, a2), 0);
            } else if (stage->type == 0x1a) {
                i32 red;
                i32 green;
                i32 blue;
                i32 id;
                if (packet->mission_state == 2) {
                    id = g_unk009c50b8;
                    red = green = blue = 0xff;
                } else {
                    red = StatusRed;
                    green = StatusGreen;
                    blue = StatusBlue;
                    id = g_unk009c50cc;
                }
                DrawStatusTextA(TTab[id], angle2, 0.0f, 0.0f, StatusAltTextScale, STATUS_RGBA(red, green, blue, a2), 0);
            }
        }
    }
    if (stage->type == 0x17 || stage->type == 0x1a) {
        if ((stage->type == 0x1a && packet->mission_state == 2) || (stage->type == 0x17 && packet->challenge_state == 2)) {
            f32 progress;
            f32 slide;
            f32 coin_slide;
            u32 score;
            f32 time;
            if (stage->step_time < 0.75f) {
                slide = stage->step_time / 0.7f;
                progress = 0.0f;
            } else {
                time = stage->step_duration - 0.75f;
                if (stage->step_time < time) {
                    slide = 1.0f;
                    progress = (stage->step_time - 0.75f) / (time - 0.75f);
                } else {
                    slide = 1.0f - (stage->step_time - time) / 0.75f;
                    progress = 1.0f;
                }
            }
            coin_slide = slide;
            if (stage->step_time >= 0.75f) {
                coin_slide = 1.0f;
            }
            score = packet->original_score;
            IncreaseScore(&score, (i64)((u32)(packet->reward_score - packet->original_score) * progress), 0);
            CoinTotal_Draw(score, (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(coin_slide * 16384.0)) + g_unk00918a64, CoinTotalScale, 1,
                           1.0f, 0xff, 0xbf, 0);
            if (stage->type == 0x1a) {
                time = ((Unk004740f0Mission *)packet->mission)->time - packet->elapsed_time;
                if (time < 0.0f) {
                    time = 0.0f;
                }
                Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
                Text3D(text, 0.0f, -((STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(slide * 16384.0)) + g_unk00918a64), 1.0f, 0.6f, 0.6f,
                       0.6f, 0, 0xff, 0xbf, 0);
            }
            if (stage->type == 0x17) {
                time = ((Unk004740f0Area *)ADataList)[packet->area_id].challenge_trial_time - packet->elapsed_time;
                if (time < 0.0f) {
                    time = 0.0f;
                }
                Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
                Text3D(text, 0.0f, -((STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(slide * 16384.0)) + g_unk00918a64), 1.0f, 0.6f, 0.6f,
                       0.6f, 0, 0xff, 0xbf, 0);
            }
        }
    }
}

extern i16 g_unk009c5160;
extern f32 g_unk00938cf0;
extern i16 g_unk009c515c;
extern "C" float NuFmod(float a, float b);
extern TIMER_s g_unk00a90c38;
extern void DrawStatusTextA(char *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 mode);
extern i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                                    nuhspecial_s *special, i32 rotate_order);
extern void FUN_00620cb0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration);
extern void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red, i32 green, i32 blue);

extern f32 g_unk00918a64;
extern f32 CoinTotalScale;
extern "C" i32 GOLDBRICKPOINTS;
extern u8 g_unk009ad3c6;

// from lb1 batman/unk_004782f0.cpp
void FUN_004723b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    if (current == 0 || stage->step <= 0) {
        return;
    }
    f32 brick_scale = 0.0f;
    f32 count_scale = 0.0f;
    f32 title_scale = 0.0f;
    f32 count_alpha = 0.0f;
    f32 title_alpha = 0.0f;
    i32 count_angle = 0;
    i32 title_angle = 0;
    switch (stage->step) {
        case 1:
            brick_scale = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5;
            count_angle = 0;
            title_angle = 0;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            count_alpha = 0.0f;
            count_scale = 0.0f;
            break;
        case 2:
            brick_scale = 1.0f;
            title_alpha = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5;
            title_angle = g_unk009bc594;
            count_angle = 0;
            title_scale = title_alpha;
            count_alpha = 0.0f;
            count_scale = 0.0f;
            break;
        case 3:
            brick_scale = 1.0f;
            count_angle = 0;
            title_alpha = 1.0f;
            title_angle = 0;
            title_scale = 1.0f;
            count_alpha = 0.0f;
            count_scale = 0.0f;
            break;
        case 4:
            brick_scale = 1.0f;
            title_alpha = 1.0f;
            title_scale = 1.0f;
            count_alpha = 1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5;
            title_angle = 0;
            count_angle = (u16)-g_unk009bc594;
            count_scale = count_alpha;
            break;
        case 5:
            brick_scale = 1.0f;
            count_angle = 0;
            title_alpha = 1.0f;
            title_angle = 0;
            title_scale = 1.0f;
            count_alpha = 1.0f;
            count_scale = 1.0f;
            break;
        case 6:
        case 7:
            title_alpha = 1.0f;
            count_angle = 0;
            title_scale = 1.0f;
            title_angle = 0;
            count_alpha = 1.0f;
            count_scale = 1.0f;
            if (stage->step_time < g_unk0090fa94) {
                brick_scale = NuSinApprox((i32)(stage->step_time / g_unk0090fa94 * 32768.0)) * 0.25 + 1.0;
            } else {
                brick_scale = 1.0f;
            }
            break;
        case 8:
            count_alpha = 1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->step_time / stage->step_duration * -32768.0)) + 1.0) * 0.5);
            title_angle = g_unk009bc594;
            count_angle = (u16)-g_unk009bc594;
            title_alpha = count_alpha;
            count_scale = count_alpha;
            title_scale = count_alpha;
            brick_scale = count_alpha;
            break;
    }
    i32 displayed = packet->displayed_gold_bricks;
    if (displayed > 1) {
        DrawStatusTextA((char *)TTab[g_unk009c5160], title_angle, 0.0f, title_scale * g_unk00938cf0, title_scale * StatusAltScale,
                        ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
    } else {
        DrawStatusTextA((char *)TTab[g_unk009c515c], title_angle, 0.0f, title_scale * g_unk00938cf0, title_scale * StatusAltScale,
                        ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
    }
    u16 rotation = (u16)(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25 * 65536.0);
    DrawPanel3DObjectNoAlpha(0.0f, 0.0f, 1.0f, brick_scale, brick_scale, brick_scale, (u16)(NuSinApprox(rotation * 2) * 1820.0), rotation,
                             0, (nuhspecial_s *)&((Unk004723b0World *)WORLD)->level_objects[256], 2);
    if (stage->step == 6 && stage->step_time < 1.0f) {
        FUN_00620cb0(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00938cf0 * count_scale, count_angle, count_scale * StatusAltScale, 0xbf00c8ff,
                     stage->step_time, 1.0f);
    } else {
        FUN_00620cb0(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00938cf0 * count_scale, count_angle, count_scale * StatusAltScale,
                     ((u32)(count_alpha * 255.0) << 24) | 0xc8ff, 0.0f, 0.0f);
    }
    if (g_unk009ad3c6 > 0x3c) {
        CoinTotal_Draw(*packet->score, (STATSPOSY - g_unk00918a64) * title_alpha + g_unk00918a64, CoinTotalScale, 1, 1.0f, 0xff, 0xbf, 0);
    }
}

extern f32 CoinTotalScale;
void PlaySfx(char *name, nuvec_s *pos);

// from lb1 batman/unk_004782f0.cpp
void FUN_00473c80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            g_unk009bc594 = 0;
            stage->step_duration = g_unk0090fa90 * 3.0 + 3.0;
            break;
        case 1: {
            SetDrawGoldBrick(packet, 1);
            f32 previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time < g_unk0090fa90) {
                g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            } else if (stage->step_time < g_unk0090fa90 + g_unk0090fa94) {
                g_unk009bc594 = 0;
            } else if (stage->step_time < g_unk0090fa90 * 2.0 + g_unk0090fa94) {
                g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            } else if (stage->step_time > stage->step_duration - g_unk0090fa90) {
                g_unk009bc594 += (i16)((f64)elapsed * 65536.0 * 4.0);
            } else {
                g_unk009bc594 = 0;
            }
            if (stage->step_time >= stage->step_duration) {
                if (packet->stage->type == 0x1a && packet->mission_state == 2) {
                    *packet->score = packet->reward_score;
                }
                if (packet->stage->type == 0x17 && packet->challenge_state == 2) {
                    *packet->score = packet->reward_score;
                }
                NextStatusStage((StatusPacket64 *)packet);
                return;
            }
            if (previous < g_unk0090fa90 && stage->step_time >= g_unk0090fa90) {
                if (packet->stage->type == 0x17 && packet->challenge_state == 3) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else if (packet->stage->type == 0x1a && packet->mission_state == 3) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                return;
            }
            if (previous < g_unk0090fa90 * 2.0 + g_unk0090fa94 && stage->step_time >= g_unk0090fa90 * 2.0 + g_unk0090fa94) {
                if (packet->stage->type == 0x17 && packet->challenge_state == 3) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else if (packet->stage->type == 0x1a && packet->mission_state == 3) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                return;
            }
            if ((packet->stage->type == 0x1a && packet->mission_state == 2) || (stage->type == 0x17 && packet->challenge_state == 2)) {
                f32 reward_end = stage->step_duration - 0.75f;
                if (previous < reward_end && stage->step_time >= reward_end) {
                    CoinTotalScale = 1.5f;
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("Shop_BuyCheat", 0);
                } else if (stage->step_time >= 0.75f && stage->step_time < reward_end) {
                    PlaySfx("PickupCoin", 0);
                }
            }
            break;
        }
    }
}

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

#define STATUS_STEP_RUNNING 1

#define STATUS_STEP_START 0
