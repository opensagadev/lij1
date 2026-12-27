// gameapi/gamestatus_lsw_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include <stdio.h>

// FUNCTION: LEGOINDY 0x006206d0
static f32 NuSinApprox(i32 angle);
struct numtx_s;
struct nuvec_s;
struct VUFNT;

void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);

numtx_s *NuCameraGetAxes2(void);

void NuQFntSet(VUFNT *font);

void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);

void NuQFntPushPrintMode(u32 mode);

i32 NuQFntSetCoordinateSystem(i32 mode);

void NuQFntPopPrintMode(void);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);

f32 NuQFntHeight(VUFNT *font);

f32 NuQFntPrintLenW(VUFNT *font, u16 *text);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(VUFNT *font, u16 *text);

void Text3DStringEncode(void *text, u16 *out);
// GLOBAL: LEGOINDY 0x00ad8398
extern VUFNT *g_unk00ad8398;
// GLOBAL: LEGOINDY 0x00aaafa8
extern char *Game_OptionsSave;

// GLOBAL: LEGOINDY 0x00938d0c
extern f32 DrawStatusScaleX;
// GLOBAL: LEGOINDY 0x00938d10
extern f32 DrawStatusScaleY;
// GLOBAL: LEGOINDY 0x00ad2558
static NUMTX RenderStatusMatrixPrivate;

// from saga-pc legogame/legoapi_status.cpp
// FUNCTION: LEGOINDY 0x00620a60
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
    NuMtxMul(&RenderStatusMatrixPrivate, &RenderStatusMatrixPrivate, NuCameraGetAxes2());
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

// FUNCTION: LEGOINDY 0x00620cb0
void FUN_00620cb0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration) {
    char text[16];
    u16 encoded[64];
    NUMTX matrix;
    NUVEC origin = {0.0f, 0.0f, 800.0f};
    NUVEC position = {(f32)((f64)x * 400.0), (f32)((f64)y * 250.0), 0.0f};
    f32 height;
    f32 full_width;
    NuQFntSetJustifiedTolerances(1.2f, 1.2f);
    NuMtxSetIdentity((struct numtx_s *)&matrix);
    NuMtxSetRotationX((struct numtx_s *)&matrix, 0);
    NuMtxRotateY((struct numtx_s *)&matrix, 0);
    NuMtxRotateZ((struct numtx_s *)&matrix, angle);
    NuMtxTranslate((struct numtx_s *)&matrix, (struct nuvec_s *)&origin);
    NuMtxTranslate((struct numtx_s *)&matrix, (struct nuvec_s *)&position);
    NuMtxMul((struct numtx_s *)&matrix, (struct numtx_s *)&matrix, (struct numtx_s *)NuCameraGetAxes2());
    NuQFntSet(g_unk00ad8398);
    NuQFntSetMtx(g_unk00ad8398, (struct numtx_s *)&matrix);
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

struct Unklb1x0064ce10Obj {
    u8 pad0[0x1c];
    u8 f1c;
    u8 pad1d[3];
    i32 f20;
    f32 f24;
    f32 f28;
};

struct RumbleSlot621300 {
    f32 f0; // amount
    f32 f1; // time left
    f32 f2; // duration
    f32 f3; // buzz time
    u8 b;   // buzz frames
    u8 pad[3];
};

// GLOBAL: LEGOINDY 0x00ad2424
extern RumbleSlot621300 g_unk00ad2424[];
// GLOBAL: LEGOINDY 0x00ad24a4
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

extern struct STATUS_STAGE_s *StatusStages;

// GLOBAL: LEGOINDY 0x00ad23cc
struct STATUS_STAGE_s *StatusStages = 0;

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

// FUNCTION: LEGOINDY 0x00621150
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

// FUNCTION: LEGOINDY 0x00621190
void StatusStage_Reset(STATUS_STAGE_s *stage) {
    if (stage != NULL) {
        stage->step = STATUS_STEP_WAITING;
        stage->step_time = 0.0f;
        stage->shown = 0;
        stage->step_duration = 1.0f;
    }
}

// FUNCTION: LEGOINDY 0x006211b0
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
    char pad4[0xc - 4];
    i32 type;
    char pad10[0x1c - 0x10];
    u8 shown;
    char pad1d[0x20 - 0x1d];
    i32 step;
    f32 step_time;
    f32 f28;
};
struct RUMBLE_PACKET_RESOURCE;

struct StatusPacket64 {
    char pad0[0x10];
    void (*draw_background_callback)(StatusPacket64 *packet);
    char pad14[0x20 - 0x14];
    void *area;
    char pad24[0x30 - 0x24];
    char rumble0[0x14];
    char rumble1[0x14];
    char pad58[0x68 - 0x58];
    f32 previous_best;
    f32 new_best;
    f32 elapsed;
    f32 stage_delay;
    char pad78[0xb2 - 0x78];
    u8 challenge;
    u8 mission;
    char padb4[0xbc - 0xb4];
    u32 flags;
    u8 status_flags; // 0xc0
    char padc1[0xc2 - 0xc1];
    u8 minikit_current; // 0xc2
    u8 minikit_max;
    u8 minikit_count; // 0xc4
    u8 stage_count;
    i8 current;
    char padc7[0xc9 - 0xc7];
    u8 newly_completed;
    char padca[0xd6 - 0xca];
    i8 stage_types[0x128 - 0xd6];
    i16 area_id;
    i16 next_area;
    char pad12c[0x130 - 0x12c];
    StatusStage64 *previous2;
    StatusStage64 *previous;
    StatusStage64 *stage;
    StatusStage64 *next;
};

#include "lb1/gameapi/gamepads_unk.h"
// GLOBAL: LEGOINDY 0x00aaafa8
extern char *Game_OptionsSave;

void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);

void NuPadSetMotors(void *pad, i32 a, i32 b);

// FUNCTION: LEGOINDY 0x00621300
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
            NuPadSetMotors(GamePad[player].bound_pad, packet->f3 > 0.0f || packet->b > 0, motor1);
        } else {
            NuPadSetMotors(GamePad[player].bound_pad, 0, 0);
        }
    }
}

struct Unklb1x0064d220Obj {
    int f0, f4, f8;
    void (*cb)(Unklb1x0064d220Obj *);
    int f10, f14, f18, f1c;
    char pad20[0x74 - 0x20];
    f32 f74;
    char pad78[0x160 - 0x78];
};

// The status screen packet, as InitStatusScreen (saga name) fills it.
struct StatusAreaData64d2c0 {
    char pad0[0x7c];
    u32 flags;
    char pad80[0x86 - 0x80];
    i8 cheat;
    char pad87[0x8c - 0x87];
    u16 trial_time;
    i8 episode_index;
    i8 area_index;
    char pad90[0x98 - 0x90];
    u32 true_hero_targets[2];
    char pada0[0xbc - 0xa0];
};

struct StatusEpisode64d2c0 {
    char pad0[4];
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    char pad1a[0x20 - 0x1a];
};

struct StatusEpisodeSave64d2c0 {
    f32 time;
    u32 score;
    u8 complete;
    u8 pad[3];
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

struct StatusMissionSyslb1x_64d_2c0 {
    char pad0[4];

    struct {
        char pad0[0x12];
        i8 index;
    } *active;

    f32 time_elapsed;
};

struct StatusMissionSave64d2c0 {
    f32 best_times[20];
    u8 completed[20];
};

struct StatusMissionData64d2c0 {
    char pad0[0x10];
    u16 time;
};

struct StatusCollectlb1x_64d_2c0 {
    u8 completion_points;
    u8 pad1;
    u8 gold_bricks;
};
struct MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;
struct StatusWorld64;
struct WORLDINFO_s;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
struct StatusArea64;
// GLOBAL: LEGOINDY 0x00918a60
extern f32 STATSPOSY;

#define STATUS_AREA(i) (((StatusAreaData64d2c0 *)g_unklb1x00aca554)[i])
#define STATUS_EPISODE(i) (((StatusEpisode64d2c0 *)g_unklb1x00ad11c0)[i])
#define STATUS_SAVE ((StatusAreaSave64d2c0 *)g_unklb1x00aca594)
#define STATUS_WORLD ((StatusWorld64d2c0 *)WORLD)
#define STATUS_PLAYER(i) ((StatusInitObjectlb1x_64d_2c0 *)Player[i])
// GLOBAL: LEGOINDY 0x00ad4ea4
extern void *g_hwnd_ad4ea4;
extern i32(__stdcall *g_unk02a17b60)(void *, i32, i32, i32);

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x006229b0
void fun_lb1x00485010(void) {
    g_unk02a17b60(g_hwnd_ad4ea4, 0x10, 0, 0);
}

struct Objlb1x_64e_720 {
    char pad0[0xac];
    i16 anim[2];
    u8 flags[2];
};

// GLOBAL: LEGOINDY 0x00918a64
extern f32 g_unk00918a64;

// FUNCTION: LEGOINDY 0x00622a80
f32 FUN_00622a80(f32 blend) {
    i32 angle = (i32)((f64)blend * 16384.0);
    f32 position = (STATSPOSY - g_unk00918a64) * NuSinApprox(angle) + g_unk00918a64;
    return position;
}

struct StatusMtx64 {
    f32 m[4][4];
};

struct StatusPiece64 {
    char pad0[0xc];
    StatusMtx64 matrix; // 0x0c
    char pad4c[0x64 - 0x4c];
    i8 direction; // 0x64
    u8 pad65[2];
    u8 direction_index; // 0x67
};

struct StatusMiniKitCache64 {
    StatusMtx64 matrix;
    StatusPiece64 *piece;
    i32 active;
};

struct StatusObject64 {
    char pad0[0xe];
    u8 exists;
    u8 padf;
};

struct StatusWorldMiniKit64 {
    char pad0[0x297c];
    void *scene;
    StatusPiece64 *pieces;
    u8 piece_count;
    char pad2985[0x2b04 - 0x2985];
    StatusObject64 *objects;
};
struct StatusWorld64;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unk0064f380Entry {
    char pad0[8];
    u8 flags;
};

struct StatusLighting64 {
    char pad0[0xb0];
    NUVEC colour[3];
    NUVEC direction[3];
    NUVEC ambient;
};

struct StatusPart64 {
    void *matrix;    // 0x00
    u32 pad4;        // 0x04
    NUVEC *velocity; // 0x08
    u32 padc[4];     // 0x0c
    f32 gravity;     // 0x1c
    u32 pad20;       // 0x20
    void *special;   // 0x24
    u32 pad28;       // 0x28
    u32 flags;       // 0x2c
    u32 pad30[(0x9c - 0x30) / 4];
    f32 time_step; // 0x9c
    u32 pada0;
    void *lighting; // 0xa4
    u32 pada8[(0xd8 - 0xa8) / 4];
};

struct StatusWorldObjects64 {
    char pad0[0x138];
    void *debris;
    char pad13c[0x2b04 - 0x13c];
    StatusObject64 *objects;
};

struct StatusMiniKitRow64 {
    i16 icon;
    u16 score;
    char pad4[0x3c - 4];
};

// GLOBAL: LEGOINDY 0x00918a60
extern f32 STATSPOSY;
// GLOBAL: LEGOINDY 0x00939940
extern i32 g_unk00939940;
struct StatusWorld64;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

extern "C" i32 AddGameDebris(void *system, i32 type, NUVEC *position);

void FUN_00623150(void *message);

// GLOBAL: LEGOINDY 0x00938cec
f32 slidetime = 0.25f;

extern f32 jibberlen;

extern f32 slideseek;

// GLOBAL: LEGOINDY 0x00ad1dcc
f32 pop_timer = 0.0f;

// GLOBAL: LEGOINDY 0x00ad1dc8
i32 currentminikit = 0;

// FUNCTION: LEGOINDY 0x00622ac0
i32 UpdateNewMiniKits(STATUSPACKET_s *packet, STATUS_STAGE_s *stage) {
    if (stage->step_time > stage->step_duration) {
        stage->step_time = 0.0f;
        currentminikit = (i32)((u32)currentminikit + 1u);
        pop_timer = 0.5f;
        slideseek = 1.0f;
        return 1;
    }
    if (stage->step_time > stage->step_duration - jibberlen - slidetime && stage->step_time <= stage->step_duration - jibberlen) {
        slideseek = (stage->step_duration - stage->step_time - jibberlen) / slidetime;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00623150
void FUN_00623150(void *message) {
    NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 1);
    AddGameDebris(*(void **)((char *)WORLD + 0x138), g_unk00939940, (NUVEC *)((char *)message + 0x7c));
}

struct StatusArea64 {
    char pad0[0x60];
    i16 level;
    char pad62[0x7c - 0x62];
    u8 flags;
    char pad7d[0x84 - 0x7d];
    u8 index;
    char pad85[0x8e - 0x85];
    u8 episode;
    u8 area_index;
    char pad90[0xbc - 0x90];
};
struct StatusWorld64;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unklb1x0064f480Info {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};
struct WORLDINFO_s;

struct Unklb1x0064f480Obj {
    u8 pad0[0xa8];
    u32 fa8; // 0xa8
    u8 pada[0xc5 - 0xac];
    u8 count; // 0xc5
    u8 padc6[0xd6 - 0xc6];
    u8 state[0x28]; // 0xd6
    u8 timer[0x28]; // 0xfe
};

struct StatusLevel64 {
    char pad0[0x64];
    u32 flags;
    char pad68[0xab - 0x68];
    i8 area;
    char padac[0x150 - 0xac];
};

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

struct FadeSystem {
    i32 SetFade(FADETYPE const &type, u32 frames);
};

// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

// One minikit model set of the world, 0x18 each from 0x2994.
struct StatusMiniKitSet64 {
    void *scene;
    StatusPiece64 *pieces;
    u8 piece_count;
    char pad9[0x18 - 9];
};

struct StatusWorldMiniKitSets64 {
    char pad0[0x2994];
    StatusMiniKitSet64 minikit[1];
};

struct Unklb1x00650720Obj {
    u8 pad0[0x84];
    u8 type; // 0x84
};

struct Unk00650720Episode {
    u8 pad0[4];
    i16 type; // 0x4
    u8 pad6[0x20 - 6];
};

// GLOBAL: LEGOINDY 0x00ad24a4
extern u8 g_unk00ad24a4[];
// GLOBAL: LEGOINDY 0x00918a60
extern f32 STATSPOSY;
// GLOBAL: LEGOINDY 0x00918a64
extern f32 g_unk00918a64;

void Unk_UpdateAllRumble();

struct StatusArea650df0 {
    u8 pad0[4];
    u16 id;
};

struct StatusStage650df0 {
    u8 pad0[4];
    void (*update)(StatusStage650df0 *stage, void *packet, f32 elapsed);
    void (*skip)(StatusStage650df0 *stage, void *packet);
};
