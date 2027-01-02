// legoapi/status_alternate.cpp: ported from saga-pc and lb1.

#include <new>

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

f32 g_unk0090fa84 = 1.2f;

f32 g_unk0090fa98 = 0.333f;

f32 g_unk0090fa9c = -0.5f;

f32 g_unk0090faa0 = -0.6f;

f32 g_unk0090faa4 = 1.1f;
f32 g_unk0090faa8 = -0.25f;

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
    u8 pad00[2];
    u8 complete; // 0x02
    u8 pad03[2];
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

extern char **TTab;

struct Unk0046d970Value {
    u32 unk_00;
    u8 pad04[3];
    u8 flags_07;
};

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

extern "C" void NextStatusStage(STATUSPACKET_s *packet);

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

extern GameObject_s *player;

extern struct TIMER_s g_unk00a90c38;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

extern i32 g_unk00918acc[2];

struct Unk0046d970Flags {
    i32 unk_00;
    i32 unk_04;
};

i32 FUN_0046d970(Unk0046d970Flags **entry) {
    memset(*entry, 0, sizeof(**entry));
    return 0;
}

i32 FUN_0046d990(i32 unused, Unk0046d970Value **entry) {
    (*entry)->flags_07 |= 1;
    g_unk009bc580 = -g_unk0090fabc;
    g_unk00918acc[1] = 0xed;
    g_unk00918acc[0] = 0xed;
    g_unk009bc584 = -g_unk0090fac0 * 2.0f;
    g_unk009bc588 = -3.0f;
    return 0;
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

struct Unk0046e0b0Episode { // size 0x1c
    i16 unk_00[2];
    i16 areas[12]; // 0x04
};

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

void FUN_004740f0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00473c80(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
extern "C" void FUN_00473c20(struct STATUS_STAGE_s *stage, struct STATUSPACKET_s *packet);
void FUN_00470aa0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00470730(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_00470720(i32, struct StatusPacket64 *);
void FUN_00473160(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00472eb0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
extern "C" void FUN_00472ea0(i32 unused, struct STATUSPACKET_s *packet);
extern "C" void Unk_00473c10(void);
extern "C" void Unk_00473c00(void);
extern "C" void Stage6_Alt_Skip(struct STATUS_STAGE_s *, struct STATUSPACKET_s *);
void FUN_00471340(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00471030(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
extern "C" void Coins_Alt_Skip(struct STATUS_STAGE_s *, struct STATUSPACKET_s *);
void FUN_0046ec90(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0046e6d0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0046e6c0(i32, struct STATUSPACKET_s *);
void FUN_0046fb90(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0046f650(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0046f5d0(struct Unk47e300State *, struct StatusPacket64 *);
void FUN_004703d0(struct STATUS_STAGE_s *, void *, i32);
void FUN_004702a0(struct Unk47e300State *, void *, f32);
void FUN_00470270(i32, struct StatusPacket64 *);
void FUN_004723b0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00471ce0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_00471cc0(i32, struct STATUSPACKET_s *);
extern "C" void BonusComplete_Alt_Draw(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
extern "C" void FUN_00474ab0(struct STATUS_STAGE_s *stage, struct STATUSPACKET_s *packet, f32 elapsed);
extern "C" void FUN_00474aa0(i32 unused, struct STATUSPACKET_s *packet);
void FUN_00472d60(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
extern "C" void FUN_00472ac0(struct STATUS_STAGE_s *ctx, struct STATUSPACKET_s *packet, f32 elapsed);
extern "C" void FUN_00474d50(struct STATUS_STAGE_s *stage, struct STATUSPACKET_s *packet, f32 elapsed);
extern "C" void FUN_00474dd0(struct STATUS_STAGE_s *s, struct STATUSPACKET_s *p, f32 dt);
extern "C" void Fade_Alt_Update(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);

StatusStageType g_unk0090faf0[20] = {{(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 13, 3},
                                     {(void *)FUN_00470aa0, (void *)FUN_00470730, (void *)FUN_00470720, 18, 4},
                                     {(void *)FUN_00473160, (void *)FUN_00472eb0, (void *)FUN_00472ea0, 5, 5},
                                     {(void *)Unk_00473c10, (void *)Unk_00473c00, (void *)Stage6_Alt_Skip, 6, 6},
                                     {(void *)FUN_00471340, (void *)FUN_00471030, (void *)Coins_Alt_Skip, 3, 7},
                                     {(void *)FUN_0046ec90, (void *)FUN_0046e6d0, (void *)FUN_0046e6c0, 1, 8},
                                     {(void *)FUN_0046ec90, (void *)FUN_0046e6d0, (void *)FUN_0046e6c0, 2, 3},
                                     {(void *)FUN_0046fb90, (void *)FUN_0046f650, (void *)FUN_0046f5d0, 4, 4},
                                     {(void *)FUN_004703d0, (void *)FUN_004702a0, (void *)FUN_00470270, 17, 5},
                                     {(void *)FUN_004723b0, (void *)FUN_00471ce0, (void *)FUN_00471cc0, 19, 6},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 8, 7},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 14, 8},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 23, 3},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 26, 4},
                                     {(void *)BonusComplete_Alt_Draw, (void *)FUN_00474ab0, (void *)FUN_00474aa0, 22, 5},
                                     {(void *)FUN_00472d60, (void *)FUN_00472ac0, NULL, 9, 6},
                                     {NULL, (void *)FUN_00474d50, NULL, 10, -1},
                                     {NULL, (void *)FUN_00474dd0, NULL, 11, -1},
                                     {NULL, (void *)Fade_Alt_Update, NULL, 12, -1},
                                     {NULL, NULL, NULL, -1, -1}};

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

struct StatusPacket64;

// from lb1 batman/unk_004782f0.cpp
void FUN_0046e6c0(i32 unused, STATUSPACKET_s *packet) {
    NextStatusStage(packet);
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
                NextStatusStage(packet);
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
                    NextStatusStage(packet);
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
                NextStatusStage(packet);
            }
            break;
    }
}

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
    NextStatusStage((STATUSPACKET_s *)packet);
}

extern i16 g_unk00908890;

i32 AddToCollection(i32 id);

void FUN_00470270(i32 unused, StatusPacket64 *packet) {
    AddToCollection(g_unk00908890);
    NextStatusStage((STATUSPACKET_s *)packet);
}

void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type);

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
                NextStatusStage((STATUSPACKET_s *)packet);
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
        DrawStatusTextA(TTab[g_unk009c5124], g_unk009bc594, 0.0f, 0.225f, g_unk0090fae8,
                        ((u32)(title_alpha * 255.0) << 24) | ((u32)(u8)StatusBlue << 16) | ((u32)(u8)StatusGreen << 8) | (u8)StatusRed, 0);
    }
}

// from lb1 legogame/unk_004782f0.cpp
void FUN_00470720(i32 unused, StatusPacket64 *packet) {
    NextStatusStage((STATUSPACKET_s *)packet);
}

extern u8 g_unk009ad3c6;

// from lb1 batman/unk_004782f0.cpp
void FUN_00471cc0(i32 unused, STATUSPACKET_s *packet) {
    if (g_unk009ad3c6 <= 0x3c) {
        NextStatusStage(packet);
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
        if (WORLD->lev_objs[g_unk00918acc[0]].active != 0) {
            DrawPanel3DObject(-(g_unk00ad81e8 * 0.5) - coin_scale * g_unk00918ac4, 0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                              &WORLD->lev_objs[g_unk00918acc[0]].special, 0, 1.0f);
        }
        if (WORLD->lev_objs[g_unk00918acc[1]].active != 0) {
            DrawPanel3DObject(coin_scale * g_unk00918ac4 + g_unk00ad81e8 * 0.5, 0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                              &WORLD->lev_objs[g_unk00918acc[1]].special, 0, 1.0f);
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
                NextStatusStage(packet);
            }
            break;
    }
}

struct Unk00473160Item { // size 0x44
    u8 unknown_00[8];
    i16 *name_id; // 0x08
    u8 unknown_0c[0x44 - 0xc];
};

struct Unk00473160Table {
    Unk00473160Item *items; // 0x00
    i32 count;              // 0x04
};
struct SuitRouteList;
extern SuitRouteList *g_itemTable;
f32 g_unk0090fec8 = 0.75f;

// from lb1 batman/unk_004782f0.cpp
void FUN_00473160(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
    f32 x;
    f32 y;
    f32 alpha;
    f32 radius;
    f64 turn;
    i32 i;

    if (!draw) {
        return;
    }
    switch (stage->step) {
        case -1:
        case 0:
            return;
        case 1:
            for (i = 0; i <= g_unk009bc5a0; i++) {
                i32 found = (1 << i) & g_unk009bc58c;
                if (i == g_unk009bc5a0) {
                    alpha = stage->step_time / stage->step_duration;
                    radius = (1.0 - (NuSinApprox(0x4000 - (i32)((f32)(stage->step_time / stage->step_duration) * -32768.0)) + 1.0) * 0.5) *
                             g_unk0090fec8;
                    turn = i / 10.0;
                    x = NuSinApprox((i32)(turn * 65536.0)) * radius;
                    y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * radius;
                    DrawCharIcon(found ? i : -1, x, y, 0.0f, alpha * 0.3f, 0xd1, alpha, alpha, 1, 0);
                } else {
                    turn = i / 10.0;
                    x = NuSinApprox((i32)(turn * 65536.0)) * g_unk0090fec8;
                    y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * g_unk0090fec8;
                    DrawCharIcon(found ? i : -1, x, y, 0.0f, 0.3f, 0xd1, 1.0f, 1.0f, 1, 0);
                }
            }
            break;
        case 2: {
            radius = g_unk0090fec8;
            for (i = 0; i < 10; i++) {
                i32 found = (1 << i) & g_unk009bc58c;
                turn = i / 10.0;
                x = NuSinApprox((i32)(turn * 65536.0)) * radius;
                y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * radius;
                if (i != g_unk009bc5a0 || stage->step_time < 1.0f) {
                    DrawCharIcon(found ? i : -1, x, y, 0.0f, 0.3f, 0xd1, 1.0f, 1.0f, 1, 0);
                }
            }
            i32 id = g_unk009bc5a0;
            f32 fade;
            if (stage->step_time < 0.5f) {
                f32 scale;
                scale = alpha = stage->step_time * 2.0;
                alpha = NuCosApprox((i32)(alpha * 16384.0 + 32768.0)) + 1.0;
                DrawCharIcon(id, 0.0f, 0.0f, 0.0f, scale * 0.3f, 0xd1, alpha, alpha, 1, 0);
                f32 time = stage->step_time / 0.8333333730697632;
                fade = 1.0f - time;
                if (fade < 0.0f) {
                    fade = 0.0f;
                }
                SmartTextEx(TTab[*((Unk00473160Table *)g_itemTable)->items[g_unk009bc5a0].name_id], 0.0f, g_unk0090faa8, 1.0f,
                            g_unk0090faac, g_unk0090faac, g_unk0090faac, 0, StatusRed, StatusGreen, StatusBlue, 1.7f, 1, 0, 0,
                            (u16)(fade * 128.0));
            } else if (stage->step_time < 1.0f) {
                f32 time = stage->step_time - 0.5;
                time = time * 2.0;
                radius = (1.0 - (NuSinApprox(0x4000 - (i32)(time * -32768.0)) + 1.0) * 0.5) * g_unk0090fec8;
                DrawCharIcon(id, NuSinApprox((i32)((g_unk009bc5a0 / 10.0) * 65536.0)) * radius,
                             NuSinApprox(0x4000 - (i32)((g_unk009bc5a0 / 10.0) * -65536.0)) * radius, 0.0f, 0.3f, 0xd1, 1.0f, 1.0f, 1, 0);
                time = stage->step_time / 0.8333333730697632;
                fade = 1.0f - time;
                if (fade < 0.0f) {
                    fade = 0.0f;
                }
                SmartTextEx(TTab[*((Unk00473160Table *)g_itemTable)->items[g_unk009bc5a0].name_id], 0.0f, g_unk0090faa8, 1.0f,
                            g_unk0090faac, g_unk0090faac, g_unk0090faac, 0, StatusRed, StatusGreen, StatusBlue, 1.7f, 1, 0, 0,
                            (u16)(fade * 128.0));
                if (!g_unk009bc5a8) {
                    PlaySfx("Char_Icon_Slide", 0);
                    g_unk009bc5a8 = 1;
                }
            } else {
                x = NuSinApprox((i32)((g_unk009bc5a0 / 10.0) * 65536.0)) * g_unk0090fec8;
                y = NuSinApprox(0x4000 - (i32)((g_unk009bc5a0 / 10.0) * -65536.0)) * g_unk0090fec8;
                f32 scale = stage->step_time - 1.0;
                scale *= 2.0f;
                scale = 1.0 - NuFabs(NuSinApprox(0x4000 - (i32)(scale * -32768.0)));
                scale = scale * 0.1f + 0.3f;
                if (!g_unk009bc5a4) {
                    PlaySfx("Char_Icon_App", 0);
                    g_unk009bc5a4 = 1;
                }
                DrawCharIcon(g_unk009bc5a0, x, y, 0.0f, scale, 0xd1, 1.0f, 1.0f, 1, 0);
            }
            break;
        }
        case 3:
            for (i = 0; i < 10; i++) {
                alpha = 1.0f - stage->step_time / stage->step_duration;
                turn = i / 10.0;
                x = NuSinApprox((i32)(turn * 65536.0)) * g_unk0090fec8;
                y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * g_unk0090fec8;
                DrawCharIcon((1 << i) & g_unk009bc58c ? i : -1, x, y, 0.0f, 0.3f, 0xd1, alpha, alpha, 1, 0);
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
                NextStatusStage(packet);
            }
            break;
    }
}

extern i32 g_unk00ad20f4;

static i32 g_unk009bc5c8;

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
                NextStatusStage(packet);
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

extern f32 STATSPOSY;

extern "C" void NuStrCat(char *str, const char *ext);

extern "C" struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale,
                                                unsigned char red, unsigned char green, unsigned char blue, u32 flags, float duration);

extern f32 CoinTotalScale;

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
                NextStatusStage(packet);
            }
            break;
    }
}

extern "C" i16 dat_00880728;

extern i16 g_unk009c5110;

extern i16 g_unk009c5a84;

extern "C" i16 g_unk009c5248;

extern i16 g_unk009c50b8;

extern i16 g_unk009c50cc;

extern "C" f32 StatusAltTextScale;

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

extern i16 g_unk009c515c;

extern "C" float NuFmod(float a, float b);

extern TIMER_s g_unk00a90c38;

extern void DrawStatusTextA(char *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 mode);

extern i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                                    nuhspecial_s *special, i32 rotate_order);

extern void FUN_00620cb0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration);

extern void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red, i32 green, i32 blue);

extern "C" i32 GOLDBRICKPOINTS;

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
                NextStatusStage(packet);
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

extern "C" {
    void FinishStatusPacket(i32 choice);
    struct menu_s *NewMenu(i32 menu_id, i32 menu_y, i32 unused);
    static f32 StatusAltTitleY = 0.5f;

    void Coins_Alt_Skip(STATUS_STAGE_s *, STATUSPACKET_s *);

    void Stage6_Alt_Skip(STATUS_STAGE_s *, STATUSPACKET_s *);

    void BonusComplete_Alt_Draw(STATUS_STAGE_s *, STATUSPACKET_s *, i32);

    void Fade_Alt_Update(STATUS_STAGE_s *, STATUSPACKET_s *, f32);

    void Unk_00473c00(void) {
    }

    void Unk_00473c10(void) {
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00473c20(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        if (stage->type == 0x1a && packet->mission_state == 2) {
            *packet->score = packet->reward_score;
        }
        if (stage->type == 0x17 && packet->challenge_state == 2) {
            *packet->score = packet->reward_score;
        }
        NextStatusStage(packet);
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474ab0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
        switch (stage->step) {
            case 0:
                stage->step_time = 0.0f;
                stage->step = 1;
                stage->step_duration = packet->newly_completed != 0 ? 4.0f : 0.5f;
                g_unk00ad20f4 = 1;
                break;
            case 1: {
                f32 previous = stage->step_time;
                f32 now = stage->step_time + elapsed;
                stage->step_time = now;
                if (stage->step_duration <= now) {
                    NextStatusStage(packet);
                } else if (packet->newly_completed != 0 && previous < 0.5f && now >= 0.5f) {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                    NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                }
                break;
            }
        }
    }

    static f32 StatusAltTextScale = StatusAltScale;

    /* Stage type 6. */
    void Stage6_Alt_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        if (stage->step == 0) {
            stage->step = 1;
        }
        NextStatusStage(packet);
        if (packet->stage->type == 7) {
            NextStatusStage(packet);
        }
    }

    /* Stage type 12. */
    void Fade_Alt_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
        switch (stage->step) {
            case 0:
                stage->step = 1;
                stage->step_time = 0.0f;
                stage->step_duration = 0.6f;
                break;
            case 1: {
                f32 accumulated = stage->step_time;
                accumulated += elapsed;
                stage->step_time = accumulated;
                if (stage->step_time >= stage->step_duration) {
                    FinishStatusPacket(packet->prompt_choice);
                }
                break;
            }
        }
    }

    struct Unk0064cdd0Entry;
    extern "C++" void FUN_00624840(Unk0064cdd0Entry *entry, i32 count, u32 *src);
    extern "C++" i32 FUN_0046d990(i32 unused, struct Unk0046d970Value **entry);
    extern "C++" i32 Unk_0046d9f0(void);
    extern "C++" i32 FUN_0046d970(struct Unk0046d970Flags **entry);
    extern "C++" void FUN_0046e0b0(struct Unk478810Obj *obj);
    extern "C++" i32 FUN_0046e1a0(struct Unk0046d970Value **entry);
    extern "C++" void FUN_0046e1f0(STATUSPACKET_s *packet);
    extern u8 g_unk009bc5ac[];

    void FUN_00474fd0(void) {
        u32 buf[11];
        memset(buf, 0, sizeof(buf));
        *(f32 *)&buf[7] = 2.0f;
        buf[0] = (u32)g_unk009bc5ac;
        buf[1] = (u32)FUN_0046d990;
        buf[3] = (u32)FUN_0046d970;
        buf[2] = (u32)Unk_0046d9f0;
        buf[5] = (u32)FUN_0046e0b0;
        buf[6] = (u32)FUN_0046e1a0;
        buf[4] = (u32)FUN_0046e1f0;
        FUN_00624840((struct Unk0064cdd0Entry *)g_unk0090faf0, 0, buf);
    }

    /* Stage type 3. */
    void Coins_Alt_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        u32 remaining;
        remaining = packet->coins_remaining[0] + packet->coins_remaining[1];
        IncreaseScore(packet->score, remaining, 0);
        packet->coins_remaining[0] = 0;
        packet->coins_remaining[1] = 0;
        NextStatusStage(packet);
    }

    struct GAMEPAD_s { // size 0x60
        u8 pad0[0x8 - 0x0];
        u32 buttons_pressed; // 0x8
        u8 padc[0x10 - 0xc];
        u32 left_pressed; // 0x10
        u8 pad14[0x60 - 0x14];
    };

    struct Unk00472ac0Area {
        u8 pad0[0x7c - 0x0];
        u32 flags;
        u8 pad80[0xac - 0x80];
    };

    extern "C++" GAMEPAD_s GamePad[64];
    extern "C++" u32 g_unk00933178;
    extern "C" i32 status_prompt;
    extern "C" u32 GAMEPAD_DUP;
    extern "C" u32 GAMEPAD_DDOWN;

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00472ac0(STATUS_STAGE_s *ctx, STATUSPACKET_s *packet, f32 elapsed) {
        i32 selected = 0;
        i32 moved_up = 0;
        i32 moved_down = 0;
        f32 t;
        if (ctx->step == 0) {
            t = elapsed + ctx->step_time;
            ctx->step_time = t;
            if (t >= 0.5f) {
                for (i32 i = 0; i < 2 && selected == 0 && moved_up == 0 && moved_down == 0; i++) {
                    GAMEPAD_s *pad = &GamePad[i];
                    if (packet->player_active[i] != 0) {
                        if (pad->buttons_pressed & g_unk00933178) {
                            selected = 1;
                        } else if ((!(packet->flags_word & 0x40) && (packet->flags_word & 8) &&
                                    (packet->next_area == -1 || (((Unk00472ac0Area *)packet->area)->flags & 2) != 0 ||
                                     g_unk009aceb4[packet->next_area].complete != 0)) ||
                                   (packet->flags_word & 0x100) || packet->challenge_state != 0 || packet->mission_state != 0) {
                            if (status_prompt > 0 && ((pad->left_pressed & GAMEPAD_DUP) || (pad->buttons_pressed & GAMEPAD_DUP))) {
                                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                                status_prompt--;
                                moved_up = 1;
                            } else if (status_prompt < 1 &&
                                       ((pad->left_pressed & GAMEPAD_DDOWN) || (pad->buttons_pressed & GAMEPAD_DDOWN))) {
                                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                                status_prompt++;
                                moved_down = 1;
                            }
                        }
                    }
                }
                if (selected != 0) {
                    if ((packet->flags_word & 8) && packet->next_area != -1 && !(((Unk00472ac0Area *)packet->area)->flags & 2) &&
                        g_unk009aceb4[packet->next_area].complete == 0) {
                        packet->prompt_choice = 1;
                    } else {
                        packet->prompt_choice = (u8)status_prompt;
                    }
                    GameAudio_PlaySfx(0x39, NULL, 0, 0);
                    ctx->step_time = 0.0f;
                    ctx->step = 1;
                    ctx->step_duration = 0.5f;
                }
            }
        } else if (ctx->step == 1) {
            t = elapsed + ctx->step_time;
            ctx->step_time = t;
            if (t > ctx->step_duration) {
                NextStatusStage(packet);
            }
        }
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00472ea0(i32 unused, STATUSPACKET_s *packet) {
        NextStatusStage(packet);
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474aa0(i32 unused, STATUSPACKET_s *packet) {
        NextStatusStage(packet);
    }

    void BonusComplete_Alt_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
        if (current == 0) {
            return;
        }
        if (stage->step > 0 && packet->newly_completed != 0) {
            f32 alpha;
            if (stage->step_time < 0.5f) {
                alpha = (f64)stage->step_time * 2.0;
            } else if (stage->step_time < 3.5) {
                alpha = 1.0f;
            } else {
                alpha = 1.0 - ((f64)stage->step_time - 3.5) * 2.0;
            }
            if (alpha > 0.0f) {
                i32 opacity = (i32)((f64)alpha * 128.0);
                SmartTextEx(TTab[dat_00880728], 0.0f, StatusAltTitleY, 1.0f, StatusAltTextScale, StatusAltTextScale, StatusAltTextScale, 0,
                            (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (u32)opacity);
            }
        }
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474d50(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
        if (stage->step >= 0) {
            stage->step_time = (f64)elapsed + (f64)stage->step_time;
        }
        if (stage->step_time >= stage->step_duration) {
            NextStatusStage(packet);
            if (packet->current_gold_brick < packet->stage_count - 1) {
                stage->step_duration = 0.1f;
            } else {
                FinishStatusPacket(packet->prompt_choice);
            }
        }
    }

    i32 MenuAutosaveBusyCheck(void);
    void Text_FillInExtendedSaveInfo(void);
    i32 TriggerAutoSave(void);

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474dd0(STATUS_STAGE_s *s, STATUSPACKET_s *p, f32 dt) {
        f32 x;
        switch (s->step) {
            case 0:
                s->step = 1;
                s->step_time = 0.0f;
                s->step_duration = 0.5f;
                return;
            case 1:
                x = dt + s->step_time;
                s->step_time = x;
                if (s->step_duration < x) {
                    if (MenuAutosaveBusyCheck() == 0) {
                        s->step = 2;
                        Text_FillInExtendedSaveInfo();
                        if (TriggerAutoSave() == 0) {
                            s->step = 3;
                            NewMenu(1000, -1, -1);
                        }
                    }
                }
                return;
            case 2:
            case 3:
                if (MenuAutosaveBusyCheck() == 0) {
                    s->step = 4;
                    s->step_time = 0.0f;
                    s->step_duration = 1.0f;
                }
                return;
            case 4:
                x = dt + s->step_time;
                s->step_time = x;
                if (s->step_duration <= x) {
                    u32 f = p->flags_word;
                    if (!(f & 0x400) && p->prompt_choice == 0 && !(f & 0x40) && p->mission_state == 0 && p->challenge_state == 0) {
                        p->flags_word = f | 0x1000;
                    }
                    NextStatusStage(p);
                }
                return;
        }
    }
}
