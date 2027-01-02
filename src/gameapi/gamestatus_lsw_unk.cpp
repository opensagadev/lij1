// gameapi/gamestatus_lsw_unk.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "legogame/worldmapdefaults.h"
#include "legogame/worldmaptunables.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    f32 jibberlen = 0.1f;
}
f32 g_unk00938cf0 = 0.5f;
i32 g_unk00938cf4 = -1;
extern "C" {
    i32 StatusRed = 255;
    i32 StatusGreen = 191;
}
f32 DrawStatusScaleX = 350.0f;
f32 DrawStatusScaleY = 3e+02f;
f32 g_unk00938d18 = 0.125f;
f32 g_unk00938d1c = 0.39f;
f32 g_unk00938d20 = -0.2f;

struct numtx_s;
struct VUFNT;

extern "C" void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);

extern "C" numtx_s *NuCameraGetMtx(void);

extern "C" void NuQFntSet(VUFNT *font);

void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);

extern "C" void NuQFntPushPrintMode(u32 mode);

i32 NuQFntSetCoordinateSystem(i32 mode);

extern "C" void NuQFntPopPrintMode(void);

extern "C" void NuQFntSetColour(VUFNT *font, u32 colour);

extern "C" void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);

extern "C" f32 NuQFntHeight(VUFNT *font);

f32 NuQFntPrintLenW(VUFNT *font, u16 *text);

extern "C" void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(VUFNT *font, u16 *text);

extern "C" void Text3DStringEncode(void *text, u16 *out);
extern VUFNT *g_unk00ad8398;
extern "C" char *Game_OptionsSave;

static NUMTX RenderStatusMatrixPrivate;

// from saga-pc legogame/legoapi_status.cpp
void DrawStatusText(char *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 alignment) {
    NUVEC origin = {0.0f, 0.0f, 800.0f};
    NUVEC position = {x * DrawStatusScaleX, y * DrawStatusScaleY, 0.0f};
    u16 encoded[512];
    NuQFntSetJustifiedTolerances(1.2f, 1.2f);
    NuMtxSetIdentity(&RenderStatusMatrixPrivate);
    NuMtxSetRotationX(&RenderStatusMatrixPrivate, 0);
    NuMtxRotateY(&RenderStatusMatrixPrivate, 0);
    NuMtxRotateZ(&RenderStatusMatrixPrivate, angle);
    NuMtxTranslate(&RenderStatusMatrixPrivate, &origin);
    NuMtxTranslate(&RenderStatusMatrixPrivate, &position);
    NuMtxMul(&RenderStatusMatrixPrivate, &RenderStatusMatrixPrivate, NuCameraGetMtx());
    NuQFntSet(g_unk00ad8398);
    NuQFntSetMtx(g_unk00ad8398, &RenderStatusMatrixPrivate);
    NuQFntPushPrintMode(4);
    NuQFntSetCoordinateSystem(4);
    NuQFntSetColour(g_unk00ad8398, colour);
    NuQFntSetScale(g_unk00ad8398, scale, scale);
    Text3DStringEncode(text, encoded);
    switch (alignment) {
        case 2:
            NuQFntMove(g_unk00ad8398, 0.0f, (f32)(-NuQFntHeight(g_unk00ad8398) * 0.5), 0.0f);
            break;
        case 8:
            NuQFntMove(g_unk00ad8398, -NuQFntPrintLenW(g_unk00ad8398, encoded), (f32)(-NuQFntHeight(g_unk00ad8398) * 0.5), 0.0f);
            break;
        default:
            NuQFntMove(g_unk00ad8398, (f32)(-NuQFntPrintLenW(g_unk00ad8398, encoded) * 0.5), (f32)(-NuQFntHeight(g_unk00ad8398) * 0.5),
                       0.0f);
            break;
    }
    NuQFntPrintW(g_unk00ad8398, encoded);
    NuQFntPopPrintMode();
    NuQFntSetCoordinateSystem(3);
}

f32 Unk_InlineUser_00620690(f32 a, f32 b) {
    return NuFdiv(a, b);
}

f32 Unk_InlineUser_00620770(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_006207a0(f32 *m, i32 a) {
    NuMtxRotateXInline(m, a);
}

void Unk_InlineUser_00620870(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

void Unk_InlineUser_00620940(f32 *m, i32 a) {
    NuMtxRotateZInline(m, a);
}

void FUN_00620cb0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration) {
    char text[16];
    u16 encoded[64];
    NUMTX matrix;
    NUVEC origin = {0.0f, 0.0f, 800.0f};
    NUVEC position = {(f32)((f64)x * 400.0), (f32)((f64)y * 250.0), 0.0f};
    f32 height;
    f32 full_width;
    NuQFntSetJustifiedTolerances(1.2f, 1.2f);
    NuMtxSetIdentity(&matrix);
    NuMtxSetRotationX(&matrix, 0);
    NuMtxRotateY(&matrix, 0);
    NuMtxRotateZ(&matrix, angle);
    NuMtxTranslate(&matrix, &origin);
    NuMtxTranslate(&matrix, &position);
    NuMtxMul(&matrix, &matrix, NuCameraGetMtx());
    NuQFntSet(g_unk00ad8398);
    NuQFntSetMtx(g_unk00ad8398, &matrix);
    NuQFntPushPrintMode(4);
    NuQFntSetCoordinateSystem(4);
    NuQFntSetColour(g_unk00ad8398, colour);
    NuQFntSetScale(g_unk00ad8398, scale, scale);
    sprintf(text, "%i/%i", current, total);
    Text3DStringEncode(text, encoded);
    full_width = NuQFntPrintLenW(g_unk00ad8398, encoded);
    height = NuQFntHeight(g_unk00ad8398);
    NuQFntMove(g_unk00ad8398, (f32)(-full_width * 0.5), (f32)(-height * 0.5), 0.0f);
    if (animation > 0.0f) {
        f64 blend = 1.0 - ((f64)NuSinApprox(0x4000 - (i32)((animation / animation_duration) * -32768.0)) + 1.0) * 0.5;
        f64 wave = 1.0 - blend;
        f64 half_wave = wave * 0.5;
        f32 large_scale = (f32)(((f64)scale + 0.5) - half_wave);
        f32 small_scale = (f32)(((f64)scale - 0.5) + half_wave);
        f64 half_full_width;
        f64 current_center;
        sprintf(text, "/%i", total);
        Text3DStringEncode(text, encoded);
        half_full_width = full_width * 0.5;
        f32 suffix_x = (f32)((full_width - NuQFntPrintLenW(g_unk00ad8398, encoded)) - half_full_width);
        NuQFntMove(g_unk00ad8398, suffix_x, (f32)(-NuQFntHeight(g_unk00ad8398) * 0.5), 0.0f);
        NuQFntPrintW(g_unk00ad8398, encoded);
        sprintf(text, "%i", current);
        Text3DStringEncode(text, encoded);
        f32 current_width = NuQFntPrintLenW(g_unk00ad8398, encoded);
        NuQFntSetScale(g_unk00ad8398, large_scale, large_scale);
        current_center = (f64)current_width * 0.5 - half_full_width;
        full_width = (f32)(current_center - NuQFntPrintLenW(g_unk00ad8398, encoded) * 0.5);
        NuQFntMove(g_unk00ad8398, full_width, (f32)(-NuQFntHeight(g_unk00ad8398) * 0.5), 0.0f);
        NuQFntPrintW(g_unk00ad8398, encoded);
        NuQFntSetScale(g_unk00ad8398, small_scale, small_scale);
        full_width = (f32)(current_center - NuQFntPrintLenW(g_unk00ad8398, encoded) * 0.5);
        NuQFntMove(g_unk00ad8398, full_width, (f32)(-NuQFntHeight(g_unk00ad8398) * 0.5), 0.0f);
        NuQFntPrintW(g_unk00ad8398, encoded);
    } else {
        Text3DStringEncode(text, encoded);
        NuQFntPrintW(g_unk00ad8398, encoded);
    }
    NuQFntPopPrintMode();
    NuQFntSetCoordinateSystem(3);
}

struct Unk0064cdd0Entry {
    char pad0[0xc];
    i32 id;
    char pad1[0x2c - 0x10];
};

struct RumbleSlot621300 {
    f32 f0; // amount
    f32 f1; // time left
    f32 f2; // duration
    f32 f3; // buzz time
    u8 b;   // buzz frames
    u8 pad[3];
};

extern RumbleSlot621300 g_unk00ad2424[];
extern u8 g_unk00ad24a4[];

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

extern "C" struct STATUS_STAGE_s *StatusStages;

struct STATUS_STAGE_s *StatusStages = 0;

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

STATUS_STAGE_s *FindStatusStage(i32 type) {
    i32 index;
    for (index = 0; StatusStages[index].type != -1; ++index) {
        if (StatusStages[index].type == type) {
            return &StatusStages[index];
        }
    }
    return NULL;
}

/* STATUS_STAGE_s.step: StatusStage_Reset sets STATUS_STEP_WAITING until the status background starts the stage
 * (DrawStatusBG_*); each update callback sets itself up in STATUS_STEP_START. The stages with one timed step run
 * it as STATUS_STEP_RUNNING; the others name their steps in gamestatus.c and status_alternate.cpp. The prompt
 * stage waits for the choice in PROMPT_STEP_CHOOSE. */
#define STATUS_STEP_WAITING -1

void StatusStage_Reset(STATUS_STAGE_s *stage) {
    if (stage != NULL) {
        stage->step = STATUS_STEP_WAITING;
        stage->step_time = 0.0f;
        stage->shown = 0;
        stage->step_duration = 1.0f;
    }
}

void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 buzz, i32 priority) {
    RumbleSlot621300 *r = g_unk00ad2424;
    for (i32 i = 0; i < 2; i++, r++) {
        if (g_unk00ad24a4[i] != 0 && (pad == -1 || pad == i)) {
            if (duration > 0.0f) {
                if (r->f1 <= 0.0f || r->f1 / r->f2 * r->f0 < duration) {
                    r->f1 = r->f2 = r->f0 = duration;
                }
            }
            if (buzz > r->f3) {
                r->f3 = buzz;
            }
            if (priority > 0 && ++priority > r->b) {
                r->b = (u8)priority;
            }
        }
    }
}
// Status stage and packet, at the offsets this file's functions use.
struct StatusPacket64;

struct StatusStage64 {
    void (*draw_callback)(StatusStage64 *stage, StatusPacket64 *packet, i32 current);
    u8 pad4[0xc - 0x4];
    i32 type;
    u8 pad10[0x12 - 0x10];
    u8 shown;
    u8 pad13[0x14 - 0x13];
    i32 step;
    f32 step_time;
    f32 f1c;
};
struct RUMBLE_PACKET_RESOURCE;

struct StatusPacket64 {
    u8 pad0[0x10 - 0x0];
    void (*draw_background_callback)(StatusPacket64 *packet);
    u8 pad14[0x20 - 0x14];
    void *area;
    u8 pad24[0x2c - 0x24];
    char rumble0[0x14];
    char rumble1[0x14];
    u8 pad54[0x64 - 0x54];
    f32 previous_best;
    f32 new_best;
    f32 elapsed;
    f32 stage_delay;
    u8 pad74[0xae - 0x74];
    u8 challenge;
    u8 mission;
    u8 padb0[0xb8 - 0xb0];
    u32 flags;
    u8 status_flags;    // 0xbc
    u8 minikit_current; // 0xbd
    u8 minikit_max;
    u8 minikit_count; // 0xbf
    i8 current;
    u8 padc1[0xc3 - 0xc1];
    u8 newly_completed;
    u8 padc4[0xd0 - 0xc4];
    i8 stage_types[0x28];
    u8 stage_enabled[0x28];
    u8 pad120[0x122 - 0x120];
    i16 area_id;
    i16 next_area;
    u8 pad126[0x128 - 0x126];
    StatusStage64 *previous2;
    StatusStage64 *previous;
    StatusStage64 *stage;
    StatusStage64 *next;
};

#include "lb1/gameapi/gamepads_unk.h"

extern "C" void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);

void NuPadSetMotors(void *pad, i32 a, i32 b);

void Unk_UpdateAllRumble() {
    RumbleSlot621300 *packet = g_unk00ad2424;
    i32 player;
    for (player = 0; player < 2; ++player, ++packet) {
        i32 motor1;
        UpdateRumble((RUMBLE_PACKET_RESOURCE *)packet);
        if (Game_OptionsSave[player] != 0 && g_unk00ad24a4[player] != 0) {
            if (packet->f1 > 0.0f) {
                motor1 = (i32)((packet->f0 * packet->f1) * 255.0f / packet->f2);
            } else {
                motor1 = 0;
            }
            NuPadSetMotors(GamePadStorage[player].bound_pad, packet->f3 > 0.0f || packet->b > 0, motor1);
        } else {
            NuPadSetMotors(GamePadStorage[player].bound_pad, 0, 0);
        }
    }
}

extern i32 g_pcStringsInit;
void PCInitStrings(void);
extern const char *g_pcStringTable[40];

// from lb1 batman/unk_004b18d0.cpp
static const char *PCGetString(i32 index) {
    if (g_pcStringsInit == 0) {
        PCInitStrings();
    }
    return g_pcStringTable[index];
}

const char *Unk_InlineUser_00620a10(i32 index) {
    return PCGetString(index);
}

extern i32 g_unk00ad12b8;
extern i32 g_unk00ad12bc;

// from lb1 gameapi/gamestatus_lsw_unk.cpp
char *SetDrawGoldBrick(struct STATUSPACKET_s *packet, i32 unused) {
    char *result = (char *)packet;
    i32 index = ((StatusPacket64 *)packet)->current;
    if (((StatusPacket64 *)packet)->stage_enabled[index] != 0) {
        result = (char *)((StatusPacket64 *)packet)->stage;
        g_unk00ad12b8 = index;
        g_unk00ad12bc = ((StatusStage64 *)result)->step;
    }
    return result;
}

// The status screen packet, as InitStatusScreen (saga name) fills it.
struct StatusAreaData64d2c0 {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0x82 - 0x80];
    i8 cheat;
    u8 pad83[0x88 - 0x83];
    u16 trial_time;
    i8 episode_index;
    i8 area_index;
    u8 pad8c[0x94 - 0x8c];
    u32 true_hero_targets[2];
    u8 pad9c[0xac - 0x9c];
};

struct StatusEpisode64d2c0 {
    char pad0[4];
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    char pad1a[0x20 - 0x1a];
};

struct StatusAreaSave64d2c0 {
    u8 true_hero[2];  // 0x0
    u8 complete;      // 0x2
    u8 area_complete; // 0x3
    u8 minikits;      // 0x4
    u8 minikit_count; // 0x5
    u8 minikit_done;  // 0x6
    u8 flags;         // 0x7
    f32 best_time;    // 0x8
};
struct StatusPacketlb1x_64d_2c0;

struct StatusPacketlb1x_64d_2c0 {
    void *lsw_packet;
    i32 (*init_callback)(void *world, StatusPacketlb1x_64d_2c0 *p);
    char pad8[0x14 - 8];
    void (*area_callback)(StatusAreaData64d2c0 *area);       // 0x14
    void (*completed_callback)(StatusPacketlb1x_64d_2c0 *p); // 0x18
    void (*final_callback)(StatusPacketlb1x_64d_2c0 *p);     // 0x1c
    StatusAreaData64d2c0 *area;                              // 0x20
    StatusEpisode64d2c0 *episode;                            // 0x24
    u32 *score;                                              // 0x28
    struct MISSIONDATA_s *mission;                           // 0x2c
    char rumble0[0x14];                                      // 0x30
    char rumble1[0x14];                                      // 0x44
    f32 area_time;                                           // 0x58
    f32 collected_score;                                     // 0x5c
    f32 true_hero_target;                                    // 0x60
    f32 true_hero_percent;                                   // 0x64
    f32 previous_best_time;                                  // 0x68
    f32 new_best_time;                                       // 0x6c
    f32 elapsed_time;                                        // 0x70
    f32 f74;
    u32 previous_best_score; // 0x78
    u32 new_best_score;      // 0x7c
    u32 original_score;      // 0x80
    u32 reward_score;        // 0x84
    u32 time_reward_score;   // 0x88
    u32 final_reward_score;  // 0x8c
    u32 coins_remaining[2];  // 0x90
    u32 coins_collected[2];  // 0x98
    i32 new_minikits;        // 0xa0
    i32 fa4;                 // 0xa4
    i32 fa8;
    i16 player_models[2]; // 0xac
    u8 player_active[2];  // 0xb0
    u8 challenge_state;   // 0xb2
    u8 mission_state;     // 0xb3
    f32 superstory_time;  // 0xb4
    u32 superstory_score; // 0xb8

    struct { // 0xbc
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

    u8 status_flags;  // 0xc0
    u8 minikit_count; // 0xc1
    u8 fc2;           // 0xc2
    u8 minikit_max;   // 0xc3
    u8 fc4;           // 0xc4
    u8 stage_count;   // 0xc5
    i8 current;       // 0xc6
    char padc7[0xc9 - 0xc7];
    u8 newly_completed;       // 0xc9
    u8 previous_completion;   // 0xca
    u8 previous_gold_bricks;  // 0xcb
    u8 displayed_gold_bricks; // 0xcc
    u8 completion_shown;      // 0xcd
    i8 pending_area;          // 0xce
    char padcf[0xd6 - 0xcf];
    i8 stage_types[0x28];   // 0xd6
    u8 stage_enabled[0x28]; // 0xfe
    i8 chapter;             // 0x126
    char pad127;
    i16 area_id;   // 0x128
    i16 next_area; // 0x12a
    i8 episode_id; // 0x12c
    char pad12d[0x13c - 0x12d];
    Unk0064cdd0Entry *next_stage; // 0x13c
};

struct StatusWorld64d2c0 {
    char pad0[0x114];
    i32 loaded;
    char pad118[0x12c - 0x118];
    i32 current_level;
    StatusAreaData64d2c0 *area;
};

struct StatusInitObjectlb1x_64d_2c0 {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0xb88 - 0x200];
    u32 *coin_packet;
    char padb8c[0x15b0 - 0xb8c];
    i16 id;
};
struct MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;
struct StatusWorld64;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct StatusArea64;

#define STATUS_AREA(i) (((StatusAreaData64d2c0 *)g_unklb1x00aca554)[i])
#define STATUS_EPISODE(i) (((StatusEpisode64d2c0 *)g_unklb1x00ad11c0)[i])
#define STATUS_SAVE ((StatusAreaSave64d2c0 *)g_unklb1x00aca594)
#define STATUS_WORLD ((StatusWorld64d2c0 *)WORLD)
#define STATUS_PLAYER(i) ((StatusInitObjectlb1x_64d_2c0 *)Player[i])
struct StatusWorld64;
struct StatusWorld64;

void FUN_00623150(void *message);

void FUN_00623150(void *message);

struct StatusArea64 {
    u8 pad0[0x60 - 0x0];
    i16 level;
    u8 pad62[0x7c - 0x62];
    u8 flags;
    u8 pad7d[0x80 - 0x7d];
    u8 index;
    u8 pad81[0x8a - 0x81];
    u8 episode;
    u8 area_index;
    u8 pad8c[0xac - 0x8c];
};
struct StatusWorld64;
struct WORLDINFO_s;

struct StatusWorld64 {
    char pad0[0x12c];
    i32 f12c;
};

struct StatusMission64 {
    char pad0[2];
    i16 level;
    char pad4[0x12 - 4];
    i8 index;
};

struct MISSIONSYS {
    char pad0[4];
    StatusMission64 *active;
};
