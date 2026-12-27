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
// GLOBAL: LEGOINDY 0x00acce10
DOOR_s *setlastdoor_last;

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
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00accd90
char Door_ExitName[64];
// GLOBAL: LEGOINDY 0x00accdf0
i32 Door_Start;
// GLOBAL: LEGOINDY 0x009367e4
i32 Door_NextSock = -1;

i32 NuFParGetWord(NUFPAR *parser);
// GLOBAL: LEGOINDY 0x00accd8c
static WORLDINFO_s *D_worldinfo;
// GLOBAL: LEGOINDY 0x00accd70
static DOOR_s *D_door;

// name is a Mac pairing hint (order): verify
// from saga legoapi/props/doors/doors.cpp
// FUNCTION: LEGOINDY 0x005f6a60
void Door_Reset() {
    Door_ExitName[0] = '\0';
    Door_Start = 0;
    Door_NextSock = -1;
}

// GLOBAL: LEGOINDY 0x00accdf8
extern i32 Door_UseCutCam;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00accdd0
extern char Door_ExitCameraSplineName[];
// GLOBAL: LEGOINDY 0x00accd64
extern nuvec_s Door_CutCamPos0;
// GLOBAL: LEGOINDY 0x00accd78
extern nuvec_s Door_CutCamPos1;
// GLOBAL: LEGOINDY 0x00accd58
extern f32 Door_CutCamWaitTime;
// GLOBAL: LEGOINDY 0x00accd74
extern f32 Door_CutCamWait;
// GLOBAL: LEGOINDY 0x00accd84
extern f32 Door_CutCamBlendTime;
// GLOBAL: LEGOINDY 0x00accdfc
extern i32 Door_CutLookAtPlayers;

// FUNCTION: LEGOINDY 0x005f6d20
void Door_SetCutCam(DOOR_s *door) {
    Door_UseCutCam = 0;
    if (door->camera_spline != 0) {
        Door_UseCutCam = 1;
        Door_CutCamPos0 = door->camera_spline->pts[0];
        Door_CutCamPos1 = door->camera_spline->pts[1];
    } else {
        if (door->camera_spline_name[0] == '\0' || door->level == WORLD->level_idx) {
            return;
        }
        Door_UseCutCam = 1;
        NuStrCpy(Door_ExitCameraSplineName, door->camera_spline_name);
    }
    Door_CutCamWait = Door_CutCamWaitTime = door->camera_wait;
    Door_CutCamBlendTime = door->camera_blend_time;
    Door_CutLookAtPlayers = door->flags & 2;
}

extern PLAYERSTARTENTRY PlayerStart[8];

#include "lb1/legogame/leveldata_unk.h"

// 0x2e90 bytes per entry; only the completion flag byte is evidenced.
struct Unklb1x009ca958 {
    u8 pad0000[0x2800];
    u8 flags2800; // 0x2800, bit 0 = completed
    u8 pad2801[0x2e90 - 0x2801];
};

// Not paired with a LIJ1 address: the functions here need it.
i32 StartDoorPositions(void) {
    Door_Start = 0;
    if (Door_ExitName[0] != '\0') {
        DOOR_s *door = WORLD->doors;
        if (door != 0) {
            for (i32 i = 0; i < WORLD->door_count; i++, door++) {
                if (door->spline != 0 && NuStrICmp(door->name, Door_ExitName) == 0) {
                    for (i32 i = 0; i < 8; i++) {
                        i32 k = i * 2 + 4;
                        if (door->spline->length > k + 1) {
                            nuvec_s tmp;
                            PlayerStart[i].pos = &door->spline->pts[k];
                            NuVecSub(&tmp, &door->spline->pts[k + 1], PlayerStart[i].pos);
                            PlayerStart[i].angle = NuAtan2D(tmp.x, tmp.z);
                        } else {
                            PlayerStart[i].pos = PlayerStart[i - 1].pos;
                            PlayerStart[i].angle = PlayerStart[i - 1].angle;
                        }
                    }
                    Door_Start = 1;
                    return 1;
                }
            }
        }
        Door_ExitName[0] = '\0';
    }
    return 0;
}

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
// GLOBAL: LEGOINDY 0x00accd88
extern DOOR_s *g_unk00accd88;

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;

typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object);

i32 FUN_005fd4f0(i32 *key);

extern i32 g_unk00accd5c;

// from lb1 gameapi/doors_unk.cpp
// FUNCTION: LEGOINDY 0x005f6e00
static void *Door_UnplayedCutScene(DOOR_s *door) {
    if (door->cutscene != NULL && FUN_005fd4f0((i32 *)door->cutscene) == 0) {
        return door->cutscene;
    }
    g_unk00accd5c = 0;
    return NULL;
}

void *Unk_InlineUser_005f6e00(DOOR_s *a, DOOR_s *b) {
    void *first = Door_UnplayedCutScene(a);
    if (first != NULL) {
        return first;
    }
    return Door_UnplayedCutScene(b);
}

// FUNCTION: LEGOINDY 0x005f77f0
void Doors_SetLastDoor(DOOR_s *door) {
    if (door != NULL && door != setlastdoor_last) {
        NuStrCpy(Door_ExitName, door->name);
        StartDoorPositions();
        setlastdoor_last = door;
        g_unk00accd88 = door;
    }
}

i32 NuFParGetInt(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

LEVELDATA *Level_FindByName(char *name, i32 *idx_out);
struct nugspline_s;

nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// FUNCTION: LEGOINDY 0x005f6450
void D_level(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        i32 index;
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
            D_door->level = (i16)index;
        }
    }
}

// FUNCTION: LEGOINDY 0x005f6490
void D_level_again(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        i32 index;
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
            D_door->level_f2 = (i16)index;
        }
    }
}

// FUNCTION: LEGOINDY 0x005f6730
static i32 D_ParseGround(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "air") == 0) {
        return 0;
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x005f6760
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

// FUNCTION: LEGOINDY 0x005f6530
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

// FUNCTION: LEGOINDY 0x005f65c0
void D_cam_wait(NUFPAR *parser) {
    D_door->camera_wait = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f65e0
void D_cam_blend_time(NUFPAR *parser) {
    D_door->camera_blend_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f6600
void D_cam_lookatplayers(NUFPAR *parser) {
    D_door->flags |= 2;
}

// FUNCTION: LEGOINDY 0x005f6610
void D_one_way(NUFPAR *parser) {
    D_door->flags |= 1;
}

// FUNCTION: LEGOINDY 0x005f6620
void D_two_player_only(NUFPAR *parser) {
    D_door->flags |= 0x10;
}

// FUNCTION: LEGOINDY 0x005f6630
void D_do_not_use(NUFPAR *parser) {
    D_door->flags |= 4;
}

// FUNCTION: LEGOINDY 0x005f6640
void D_next_sock(NUFPAR *parser) {
    i32 next_sock = NuFParGetInt(parser);
    if ((u32)next_sock <= 31) {
        D_door->next_sock = next_sock;
    }
}

// FUNCTION: LEGOINDY 0x005f66e0
void D_use_as_start(NUFPAR *parser) {
    D_door->flags |= 8;
}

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

// FUNCTION: LEGOINDY 0x005f70c0
i32 Door_GetMaxGizmos(void *door) {
    WORLDINFO_s *world = (WORLDINFO_s *)door;
    return world != NULL ? world->current_level->max_doors : 0;
}

// FUNCTION: LEGOINDY 0x005f7160
char *Door_GetGizmoName(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    return &door->name[0x40];
}

// FUNCTION: LEGOINDY 0x005f7180
i32 Door_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    return door->active == 0;
}

// FUNCTION: LEGOINDY 0x005f71a0
i32 Door_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x005f71b0
char *Door_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

// FUNCTION: LEGOINDY 0x005f71c0
void Door_Activate(GIZMO *gizmo, i32 value) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    door->active = value == 0;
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
