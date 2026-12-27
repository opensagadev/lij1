// gameapi/unk_005f8660.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>
#include "lb1/nu2api/numath/nuplane.h"

typedef struct DOORSPLINE_s {
    i16 length; // 0x00
    u16 pad2;
    u32 pad4;
    nuvec_s *pts; // 0x08
} DOORSPLINE_s;

typedef struct DOOR_s {
    char name[0x80];               // 0x00
    char camera_spline_name[0x20]; // 0x80
    DOORSPLINE_s *spline;          // 0xa0
    nuvec_s point0;                // 0xa4
    nuvec_s point1;                // 0xb0
    nuvec_s opposite_midpoint;     // 0xbc
    nuvec_s point3;                // 0xc8
    nuvec_s pos;                   // 0xd4
    f32 radius;                    // 0xe0
    nuvec_s normal;                // 0xe4
    i16 level;                     // 0xf0
    i16 level_f2;                  // 0xf2
    i16 freeplay_level;            // 0xf4
    u8 teleport_in;                // 0xf6, 0 = "air"
    u8 teleport_out;               // 0xf7, 0 = "air"
    i8 next_sock;                  // 0xf8
    u8 flags;                      // 0xf9
    i8 vehicle;                    // 0xfa
    u8 active;                     // 0xfb
    DOORSPLINE_s *camera_spline;   // 0xfc
    f32 camera_wait;               // 0x100
    f32 camera_blend_time;         // 0x104
    u64 takeover_character_mask;   // 0x108
    NUPLANE plane;                 // 0x110
    void *cutscene;                // 0x120
    u32 pad124;
} DOOR_s;

typedef struct WORLDINFO_s {
    u8 pad0[0x104];
    VARIPTR buf104; // 0x104
    u8 pad108[0x120 - 0x108];
    i32 level_idx; // 0x120
    i32 area_idx;  // 0x124
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    u8 pad134[0x140 - 0x134];
    struct nugscn_s *scn140; // 0x140
    u8 pad144[0x2af0 - 0x144];
    void *cutscene_sys; // 0x2af0
    u8 plb1x_ad2_af4[0x2b0c - 0x2af4];
    struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
    u8 pad2b10[0x2bf8 - 0x2b10];
    struct AISYS_s *aisys; // 0x2bf8
    u8 pad2bfc[0x47a8 - 0x2bfc];
    DOOR_s *doors;      // 0x47a8
    i32 door_count;     // 0x47ac
    DOOR_s *start_door; // 0x47b0
} WORLDINFO_s;

#define DOOR_FLAG_USE_AS_START 0x8

// Partial view of a menu; only the fields this file touches.
struct MENU_s {
    u8 pad0[0xa];
    i16 selected_row; // 0x0a
    u8 pad0c[2];
    i16 first_row; // 0x0e
    u8 pad10[2];
    i16 last_row; // 0x12
    u8 pad14[0x64 - 0x14];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
    u8 pad6c[0x90 - 0x6c];
    f32 scale; // 0x90
    u8 pad94[4];
    f32 y; // 0x98
    u8 pad9c[0xa4 - 0x9c];
    f32 row_step; // 0xa4
};
struct GameObject_s;

// FUNCTION: LEGOINDY 0x005f8660
void Unk_005f8660(void) {
}

// FUNCTION: LEGOINDY 0x005f8670
void Unk_005f8670(void) {
}

// 0x2e90 bytes per entry; only the completion flag byte is evidenced.
struct Unklb1x009ca958 {
    u8 pad0000[0x2800];
    u8 flags2800; // 0x2800, bit 0 = completed
    u8 pad2801[0x2e90 - 0x2801];
};

// Partial view of a player/NPC object; only the fields this file touches.
struct GameObject_s {
    u8 pad0[0x58];
    i16 angle58; // 0x58
    i16 angle5a; // 0x5a
    nuvec_s pos; // 0x5c
    f32 vel_x;   // 0x68
    f32 vel_y;   // 0x6c
    f32 vel_z;   // 0x70
    u8 pad74[0x8c - 0x74];
    nuvec_s start_pos; // 0x8c
    u8 pad98[0xa8 - 0x98];
    f32 origin_scale; // 0xa8
    u8 padac[0x1f8 - 0xac];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    f32 move_x;   // 0x200
    f32 move_y;   // 0x204
    f32 move_z;   // 0x208
    u8 pad20c[0x246 - 0x20c];
    i16 angle246; // 0x246
    u8 pad248[5];
    u8 b24d; // 0x24d
    u8 pad24e[9];
    u8 b257; // 0x257
    u8 pad258[0x290 - 0x258];
    u8 packet[1]; // 0x290
    u8 pad291[0x3dc - 0x291];
    nuvec_s pos3dc; // 0x3dc
    u8 pad3e8[0x9db - 0x3e8];
    i8 context; // 0x9db
    u8 pad9dc[0x131c - 0x9dc];
    u8 b131c; // 0x131c
    u8 pad131d[5];
    u8 b1322; // 0x1322
    u8 pad1323[0x1418 - 0x1323];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1524 - 0x141c];
    f32 bottom; // 0x1524
    f32 top;    // 0x1528
};

// Same layout as LEVELDATA_s, but the name Hub_ActivateDoorMenu mangles.
struct HIDOORLEVEL_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xab - 0x68];
    i8 area_index; // 0xab
};

struct AREADATA_s {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};

struct Unk3661Entry {
    u8 value;
    u8 flag;
    u8 pad2[0x12];
};
struct AISYS_s;

typedef void (*DoorCallback)(WORLDINFO_s *world, DOOR_s *door);

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;

typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object);
struct nugspline_s;

struct MINICAM_ADDSUBTITLE_s {
    i16 id;     // 0x00
    u8 b2;      // 0x02
    u8 b3;      // 0x03
    u8 b4;      // 0x04
    u8 b5;      // 0x05
    u8 b6;      // 0x06
    u8 flags;   // 0x07, 1/2: start/end times are relative
    f32 start;  // 0x08
    f32 end;    // 0x0c
    f32 f10[6]; // 0x10
};

struct MINICAM_SUBTITLE_s {
    i16 id; // 0x00
    u8 b2;  // 0x02
    u8 b3;  // 0x03
    u8 b4;  // 0x04
    u8 b5;  // 0x05
    u8 b6;  // 0x06
    u8 pad7;
    f32 start;  // 0x08
    f32 end;    // 0x0c
    f32 f10[6]; // 0x10
};

// One block: writing a subtitle may alias the count and the clock.
struct MINICAM_s {
    MINICAM_SUBTITLE_s subtitles[8]; // 0x000
    i8 subtitle_count;               // 0x140
    u8 pad141[0x1b4 - 0x141];
    f32 time; // 0x1b4
};

#define MINICAM_COMMAND_SPLINE 17

#define MINICAM_COMMAND_ROLL_RATE 15

#define MINICAM_COMMAND_YAW_RATE 14

#define MINICAM_COMMAND_PITCH_RATE 13

#define MINICAM_COMMAND_POSITION 16

#define MINICAM_COMMAND_ROLL 12

#define MINICAM_COMMAND_YAW 11

#define MINICAM_COMMAND_PITCH 10

#define MINICAM_COMMAND_DISTANCE 9

#define MINICAM_COMMAND_FOCUS 8

#define MINICAM_COMMAND_HOLD 5

#define MINICAM_COMMAND_BLEND 4

#define MINICAM_COMMAND_END_TIME 3

#define MINICAM_COMMAND_START 1 /* blend in */

#define MINICAM_COMMAND_EASING 7

#define MINICAM_COMMAND_MODE 6

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

// TCS layout, from saga-pc legoapi/cutscenes/minicamcut.h
typedef struct MINICAM_COMMAND { // size 0x1c
    i32 type;                    // 0x00
    f32 duration;                // 0x04
    i32 argument;                // 0x08
    NUVEC position;              // 0x0c
    NUVEC *target;               // 0x18
} MINICAM_COMMAND;

// TCS layout, from saga-pc legoapi/cutscenes/minicamcut.h
typedef union MINICAM { // size 0x540

    struct {                          // size 0x540
        MINICAM_COMMAND commands[32]; // 0x000
        u8 command_count;             // 0x380
        u8 current_command;           // 0x381
        u8 mode;                      // 0x382
        u8 easing;                    // 0x383
        u8 borders;                   // 0x384
        u8 unknown_385_b[0x4cc - 0x385];
        f32 distance;                  // 0x4cc
        u16 pitch;                     // 0x4d0
        u16 yaw;                       // 0x4d2
        u16 roll;                      // 0x4d4
        u8 unknown_4d6[0x2];           // 0x4d6
        f32 target_distance;           // 0x4d8
        u16 target_pitch;              // 0x4dc
        u16 target_yaw;                // 0x4de
        u16 target_roll;               // 0x4e0
        u8 unknown_4e2[0x2];           // 0x4e2
        NUVEC focus_velocity;          // 0x4e4
        NUVEC position_velocity;       // 0x4f0
        f32 start_distance;            // 0x4fc
        u16 start_pitch;               // 0x500
        u16 start_yaw;                 // 0x502
        u16 start_roll;                // 0x504
        u8 unknown_506[0x508 - 0x506]; // 0x506
        NUVEC *focus;                  // 0x508
        NUVEC focus_offset;            // 0x50c
        NUVEC target;                  // 0x518
        NUVEC position;                // 0x524
        NUGSPLINE *position_spline;    // 0x530
        f32 delta_time;                // 0x534
        f32 duration;                  // 0x538
        f32 elapsed_time;              // 0x53c
    };

    MINICAM_COMMAND duplicate_search[33];
} MINICAM;

#define MINICAM_MODE_SPLINE 2

#define MINICAM_MODE_STATIC 1

#define MINICAM_MODE_FOLLOW 0

#include <string.h>

struct ObsCamGameCamView {
    char pad0[0xe8];
    NUVEC fe8;
    char padf4[0x11c - 0xf4];
    NUVEC f11c;
    char pad128[0x1bc - 0x128];
    f32 f1bc;
    f32 f1c0;
    char pad1c4[0x1f8 - 0x1c4];
    u16 f1f8;
    char pad1fa[0x1fc - 0x1fa];
    u16 f1fc;
    char pad1fe[0x214 - 0x1fe];
    u8 b214;
};

struct DoorCamState {
    i16 w0;
    i16 w2;
    i32 pad4;
    nuvec_s *pts;
    i32 v;
};

// FUNCTION: LEGOINDY 0x005f8680
static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

f32 Unk_InlineUser_005f8680(f32 a, f32 b) {
    return NuFdiv(a, b);
}

// FUNCTION: LEGOINDY 0x005f86c0
static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_005f86c0(i32 angle) {
    return NuSinApprox(angle);
}
