// gameapi/doors_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>

#include "lb1/nu2api/nufile/nufpar.h"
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
struct GameObject_s;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
static WORLDINFO_s *D_worldinfo;
static DOOR_s *D_door;

#include "lb1/legogame/leveldata_unk.h"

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

struct AREADATA_s {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};
struct AISYS_s;

typedef void (*DoorCallback)(WORLDINFO_s *world, DOOR_s *door);

typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object);

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

extern "C" LEVELDATA *Level_FindByName(char *name, i32 *idx_out);
struct nugspline_s;

extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

void D_level(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        i32 index;
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
            D_door->level = (i16)index;
        }
    }
}

void D_level_again(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        i32 index;
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
            D_door->level_f2 = (i16)index;
        }
    }
}

static i32 D_ParseGround(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "air") == 0) {
        return 0;
    }
    return 1;
}

void D_teleport_player(NUFPAR *parser) {
    D_door->flags |= 0x20;
    D_door->teleport_in = 1;
    D_door->teleport_out = 1;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "in") == 0) {
            D_door->teleport_in = D_ParseGround(parser);
        } else if (NuStrICmp(parser->word_buf, "out") == 0) {
            D_door->teleport_out = D_ParseGround(parser);
        }
    }
}

void D_cam_spline(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(D_door->camera_spline_name, parser->word_buf);
        D_door->camera_spline = (DOORSPLINE_s *)NuSplineFind(D_worldinfo->scn140, D_door->camera_spline_name);
        if (D_door->camera_spline != 0 && D_door->camera_spline->length != 2) {
            D_door->camera_spline = 0;
            D_door->camera_spline_name[0] = '\0';
        }
    }
}

void D_cam_wait(NUFPAR *parser) {
    D_door->camera_wait = NuFParGetFloat(parser);
}

void D_cam_blend_time(NUFPAR *parser) {
    D_door->camera_blend_time = NuFParGetFloat(parser);
}

void D_cam_lookatplayers(NUFPAR *parser) {
    D_door->flags |= 2;
}

void D_one_way(NUFPAR *parser) {
    D_door->flags |= 1;
}

void D_two_player_only(NUFPAR *parser) {
    D_door->flags |= 0x10;
}

void D_do_not_use(NUFPAR *parser) {
    D_door->flags |= 4;
}

void D_next_sock(NUFPAR *parser) {
    i32 next_sock = NuFParGetInt(parser);
    if ((u32)next_sock <= 31) {
        D_door->next_sock = next_sock;
    }
}

void D_use_as_start(NUFPAR *parser) {
    D_door->flags |= 8;
}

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

#define MINICAM_MODE_SPLINE 2

#define MINICAM_MODE_STATIC 1

#define MINICAM_MODE_FOLLOW 0

#include <string.h>
