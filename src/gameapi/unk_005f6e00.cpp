// gameapi/unk_005f6e00.cpp: ported from lb1.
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
    u8 pad0[0x104 - 0x0];
    VARIPTR buf104; // 0x104
    u8 pad108[0x120 - 0x108];
    i32 level_idx; // 0x120
    i32 area_idx;  // 0x124
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    u8 pad134[0x140 - 0x134];
    struct nugscn_s *scn140; // 0x140
    u8 pad144[0x2ac0 - 0x144];
    void *cutscene_sys; // 0x2ac0
    u8 pad2ac4[0x2ad8 - 0x2ac4];
    struct GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x2bc4 - 0x2adc];
    struct AISYS_s *aisys; // 0x2bc4
    u8 pad2bc8[0x4774 - 0x2bc8];
    DOOR_s *doors;      // 0x4774
    i32 door_count;     // 0x4778
    DOOR_s *start_door; // 0x477c
} WORLDINFO_s;

#define DOOR_FLAG_USE_AS_START 0x8
struct GameObject_s;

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

i32 FUN_005fd4f0(i32 *key);

extern i32 g_unk00accd5c;

// from lb1 gameapi/doors_unk.cpp
static void *Door_UnplayedCutScene(DOOR_s *door) {
    if (door->cutscene != NULL && FUN_005fd4f0((i32 *)door->cutscene) == 0) {
        return door->cutscene;
    }
    g_unk00accd5c = 0;
    return NULL;
}

extern "C" i32 InStory(void);
extern "C" LEVELDATA *LDataList;

struct Unk009ca958 {
    u8 pad0[0x2800 - 0x0];
    u8 flags2800;
    u8 gap2801[0x2e40 - 0x2801];
};
struct GRVLevelEnt;
extern "C" GRVLevelEnt *LevelProgressData;

// from lb1 gameapi/doors_unk.cpp
i32 Door_DestinationLevel(DOOR_s *door) {
    if (InStory() == 0 && door->freeplay_level != -1) {
        return door->freeplay_level;
    }
    if (door->level_f2 != -1) {
        if (LDataList[door->level].area_index != -1 && LDataList[door->level_f2].area_index == LDataList[door->level].area_index &&
            LDataList[door->level].area_level_index != -1 &&
            (((Unk009ca958 *)LevelProgressData)[LDataList[door->level].area_level_index].flags2800 & 1)) {
            return door->level_f2;
        }
    }
    return door->level;
}

void *Unk_InlineUser_005f6e00(DOOR_s *a, DOOR_s *b) {
    void *first = Door_UnplayedCutScene(a);
    if (first != NULL) {
        return first;
    }
    return Door_UnplayedCutScene(b);
}
struct nugspline_s;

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
