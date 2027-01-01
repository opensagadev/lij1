// gameapi/unk_005f70c0.cpp: ported from lb1.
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
DOOR_s *LastDoorPointer;
struct GameObject_s;
extern WORLDINFO_s *WORLD;
char DoorExitName[64];
i32 Door_Start;

extern PLAYERSTARTENTRY PlayerStart[8];

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/menu_unk.h"

extern "C" i32 StartDoorPositions(void);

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
    u8 pad3e8[0x9c5 - 0x3e8];
    char character_context;
    u8 pad9c6[0x9db - 0x9c6];
    i8 context; // 0x9db
    u8 pad9dc[0x1298 - 0x9dc];
    u8 jump_variant_state;
    u8 pad1299[0x129e - 0x1299];
    u8 shield_state;
    u8 pad129f[0x131c - 0x129f];
    u8 b131c; // 0x131c
    u8 pad131d[5];
    u8 b1322; // 0x1322
    u8 pad1323[0x137c - 0x1323];
    u32 flags137c;
    u8 pad1380[0x1418 - 0x1380];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1488 - 0x141c];
    f32 bottom1488;
    f32 top148c;
    u8 pad1490[0x1524 - 0x1490];
    f32 bottom; // 0x1524
    f32 top;    // 0x1528
};

struct AREADATA_s {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};
struct AISYS_s;

typedef void (*DoorCallback)(WORLDINFO_s *world, DOOR_s *door);
extern DOOR_s *Door_Last;

typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object);

void Doors_SetLastDoor(DOOR_s *door) {
    if (door != NULL && door != LastDoorPointer) {
        NuStrCpy(DoorExitName, door->name);
        StartDoorPositions();
        LastDoorPointer = door;
        Door_Last = door;
    }
}

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

void FUN_005f7d30(char *input, char *output);

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

// from lb1 gameapi/unk_005d4570.cpp
void Text_ExpandAllButtonStrings(char *input, char *output);

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

struct nugspline_s;

i32 Door_GetMaxGizmos(void *door) {
    WORLDINFO_s *world = (WORLDINFO_s *)door;
    return world != NULL ? world->current_level->max_doors : 0;
}

i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name, char *result, i32 result_size);
extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/doors_unk.cpp
void Door_AddGizmos(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL && world->doors != NULL) {
        for (i32 i = 0; i < world->door_count; i++) {
            GizmoGetUniqueName(world->gizmo_sys, "Door_", world->doors[i].name, &world->doors[i].name[0x40], 0x40);
            AddGizmo(gizmo_sys, type_id, NULL, &world->doors[i]);
        }
    }
}

char *Door_GetGizmoName(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    return &door->name[0x40];
}

i32 Door_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    return door->active == 0;
}

i32 Door_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

char *Door_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

void Door_Activate(GIZMO *gizmo, i32 value) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    door->active = value == 0;
}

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

extern f32 g_unk00936110;
extern "C" f32 MENUDY;
extern "C" f32 dme_sy;
extern "C" LEVELDATA *LDataList;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

// from lb1 gameapi/doors_unk.cpp
void MenuDrawGotoDoor(MENU_s *menu) {
    char text[0x80];
    i32 i;
    menu->scale = g_unk00936110;
    menu->row_step = (menu->last_row - menu->first_row) * MENUDY * menu->scale * 0.5;
    menu->y = -menu->selected_row * MENUDY * menu->scale;
    for (i = 0; i < WORLD->door_count; i++) {
        dme_sy = menu->scale;
        NuStrCpy(text, WORLD->doors[i].name);
        if ((u16)WORLD->doors[i].level != 0xffff && WORLD->doors[i].level != WORLD->level_idx) {
            NuStrCat(text, "~2 >>> ~0");
            NuStrCat(text, LDataList[WORLD->doors[i].level].name);
        }
        GameDrawMenuEntry((struct menu_s *)menu, text);
    }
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
