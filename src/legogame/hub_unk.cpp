// legogame/hub_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>

static i16 NuASin(f32 sin);

static f32 NuSinApprox(i32 angle);

enum HubSwitchMode {};

struct __declspec(align(16)) NUVEC4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    void NormaliseXYZ();
};

struct Unk004e6920 {
    Unk004e6920();
};

struct Vec4FromVec3 {
    f32 x, y, z, w;
    Vec4FromVec3 *Set(f32 *v);
};

struct Vec4Rot_lb1x_492_b00 {
    f32 x, y, z, w;
    Vec4Rot_lb1x_492_b00 *Rot(const Vec4Rot_lb1x_492_b00 *o);
};

struct Byte5Setter {
    char pad0[5];
    char v;
    void Set(char c);
};

struct Vec4Copy_522500 {
    float x, y, z, w;
    Vec4Copy_522500 *Assign(const Vec4Copy_522500 *o);
};

struct Vec3Add_5f2910 {
    float x, y, z;
    Vec3Add_5f2910 *Add(const Vec3Add_5f2910 *o);
};
struct nuvec_s;
struct numtx_s;

struct Unk_lb1x00492bd0_s {
    Unk_lb1x00492bd0_s *Get();
};

struct Unk_lb1x00492be0_s {
    void Set(i32 a);
};

struct Unk_lb1x00492c80_s {
    i32 value; // 0x0
    void Set(i32 v);
};

struct Unk_lb1x00492c90_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

// GLOBAL: LEGOINDY 0x009c2134
static i32 g_unk009c2134;

struct Unklb1x00492d90 {
    char pad0[0x38];
    f32 angle;
    char pad1[4];
    f32 one;
    void SetFromSin(f32 s);
};

struct Unk_lb1x00492d70_s {
    u8 unk_00[0x38];
    f32 value; // 0x38
    void Set(f32 v);
};

struct Unk_lb1x00492d80_s {
    u8 unk_00[0x40];
    f32 value; // 0x40
    void Set(f32 v);
};

// Not paired with a LIJ1 address: the functions here need it.
inline void Unklb1x00492d90::SetFromSin(f32 s) {
    i16 a = 0x4000 - NuASin(s);
    angle = (f32)a * 0.0054931640625;
    one = 1.0f;
}

struct __declspec(align(16)) Vec3Tmp_lb1x_492_cb0 {
    f32 x, y, z, w;
};

struct Unklb1x00492cb0 {
    char pad0[0x10];
    f32 x, y, z, w;
    void SetPos(const f32 *v);
};

// Not paired with a LIJ1 address: the functions here need it.
inline void Unklb1x00492cb0::SetPos(const f32 *v) {
    Vec3Tmp_lb1x_492_cb0 t;
    t.x = v[0];
    t.y = v[1];
    t.z = v[2];
    x = t.x;
    y = t.y;
    z = t.z;
    w = 1.0f;
}

struct Unklb1x00492d00 {
    char pad0[0x20];
    f32 x, y, z, w;
    void SetPos(const f32 *v);
};

// Not paired with a LIJ1 address: the functions here need it.
inline void Unklb1x00492d00::SetPos(const f32 *v) {
    Vec3Tmp_lb1x_492_cb0 t;
    t.x = v[0];
    t.y = v[1];
    t.z = v[2];
    x = t.x;
    y = t.y;
    z = t.z;
    w = 1.0f;
}

struct Unk_lb1x00492d50_s {
    u8 unk_00[0x30];
    f32 a; // 0x30
    f32 b; // 0x34
    void Set(f32 x, f32 y);
};

struct Unk_lb1x00492de0_s {
    u8 unk_00[0x48];
    nuvec_s value; // 0x48
    void Set(const nuvec_s *v);
};

i32 Customiser_GetSlotState_005f2af0(i32 i);

struct Unk_lb1x00492e00_s {
    u8 unk_00[0x8];
    f32 value; // 0x8
    void Set(f32 v);
};

struct Unk_00491980_s {
    Unk_00491980_s *Get();
};

// FUNCTION: LEGOINDY 0x00491980
Unk_00491980_s *Unk_00491980_s::Get() {
    return this;
}

// FUNCTION: LEGOINDY 0x00491990
i32 Unk_00491990(i32 i) {
    return Customiser_GetSlotState_005f2af0(i) == 2;
}

// FUNCTION: LEGOINDY 0x004919b0
i32 Hub_AnyCustomiserSlotState2() {
    return Customiser_GetSlotState_005f2af0(0) == 2 || Customiser_GetSlotState_005f2af0(1) == 2;
}

struct Unk_lb1x00492f80_s {
    u8 unk_00[0x954];
    i32 value; // 0x954
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00491b70
bool Hub_HasUnk009c2134() {
    return g_unk009c2134 != 0;
}

extern void *g_unklb1x009c971c;
// GLOBAL: LEGOINDY 0x00aab26c
extern i32 FreePlay;
extern char *LDataList;
extern char *ADataList;
extern char *EDataList;
extern char *CurLevelData;
extern char *PrevLevelData;

// Not paired with a LIJ1 address: the functions here need it.
void HubSelectLevelFromEvent(void) {
    if (FreePlay == 0 && CurLevelData[0xab] != -1 && *(char *)(ADataList + CurLevelData[0xab] * 0xbc + 0x8f) == 0 &&
        CurLevelData[0xaa] != -1 && *(i32 *)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) != 0) {
        PrevLevelData = CurLevelData;
        CurLevelData = LDataList + *(i16 *)(*(char **)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) + 0x60) * 0x150;
    }
}

extern i32 g_unklb1x009c9f68;
extern i32 g_unklb1x009ca990;
extern f32 g_unk00ac16a4;

void *NewCutScene(void *info, void *system, char *name, i32 extra);

void BackupMenu(void);

enum HubFadeType { HUBFADE_3 = 3, HUBFADE_6 = 6 };

struct HubFadeSystem {
    i32 SetFade(HubFadeType const &type, u32 frames);
    void SetStage(char stage);
};

extern HubFadeSystem g_unk00ac169c;

// Not paired with a LIJ1 address: the functions here need it.
void Hub_StartLevelEntry(char *level) {
    i32 flag = 0;
    if (level[0xab] >= 0) {
        flag = *(i32 *)(ADataList + level[0xab] * 0xbc + 0x7c) & 0x800000;
    }
    CurLevelData = level;
    HubSelectLevelFromEvent();
    g_unklb1x009c9f68 = 0;
    if (flag == 0 && g_unklb1x009c971c != 0) {
        *(i16 *)((char *)g_unklb1x009c971c + 0xf4) = *(i16 *)(CurLevelData + 0x62);
        CurLevelData = 0;
        NewCutScene(g_unklb1x009c971c, *(void **)((char *)WORLD + 0x2af0), 0, 0);
        if (g_unk0096f864 != 0) {
            do {
                BackupMenu();
            } while (g_unk0096f864 != 0);
        }
    } else {
        g_unklb1x009ca990 = 1;
        HubFadeType t = HUBFADE_6;
        g_unk00ac169c.SetFade(t, 2);
        g_unk00ac169c.SetStage(2);
        g_unk00ac16a4 = 1.0f;
        g_unklb1x0095f834 = 1;
    }
}

void Arcade_AIKilled(i32);

void Arcade_PlayerKilled(i32 player_index, i32 extra);
// GLOBAL: LEGOINDY 0x00ad1d50
extern i32 Arcade;

#include <stddef.h>

void ResetForceBack(void);

void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type);
// GLOBAL: LEGOINDY 0x009136ac
extern f32 HubForceBackRadius;
// GLOBAL: LEGOINDY 0x009123bc
extern NUVEC HubForceBackPosition;

i32 Arcade_BothPlayersActive(void);

i32 GetMenuID();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/hub.cpp

struct HubAreaEntry {
    i32 active;
    char pad4[0x30];
    i32 *key;
    char pad38[8];
};

struct HubAreaHdr {
    i32 active;
    char pad4[0x30];
    i32 *key;
    char pad38[8];
};

extern char *CDataList;

extern "C" i32 Collection_Got(i32 id);
struct TIMER;
extern TIMER JoinInTimer;
extern const char *g_unk00accd88;
extern char Door_ExitName[];
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
// GLOBAL: LEGOINDY 0x009c20ac
extern i32 g_unk009c20ac;
extern i32 g_unklb1x009cac58;

void MenuReset(void);
struct TIMER_s;

void ResetTimer(TIMER_s *timer, f32 reset_time);

i32 StartDoorPositions(void);

void NewGameMode();

struct HubSpecialView {
    char pad0[0x14];
    void **specials;        // 0x14
    HubSpecialView *parent; // 0x18
    char pad1c[0x70 - 0x1c];
    u8 count; // 0x70
};

struct HubE64 {
    int a;
    char pad[0x30];
    void **p34;
    char pad2[0x8];
};

struct HubGizmoEntry {
    HubSpecialView *view;
};

struct HubE70 {
    int a;
    char pad[0x30];
    HubGizmoEntry *p34;
    char pad2[0x8];
};

// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x004935c0() {
    MenuReset();
    ResetTimer((TIMER_s *)&JoinInTimer, 0.0f);
    NuStrCpy(Door_ExitName, g_unk00accd88);
    StartDoorPositions();
    NewGameMode();
    g_unk00ac16a0 = 1.0f;
    g_unk009c20ac = 0;
    g_unklb1x009cac58 = 1;
}
struct AREADATA_s;
struct COLLECTION_s;

COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);

struct Unklb1x_49b_2e0Inner {
    i16 f0;
    char pad2[0x1c - 2];
    i16 f1c;
};

struct Unk49b2e0Area {
    Unklb1x_49b_2e0Inner *f0;
    char pad4[0x16 - 4];
    u8 f16;
};

extern Unk49b2e0Area g_unklb1x009c58b8;
extern i32 hub_new_level;
extern char *LDataList;
extern char *ADataList;
extern i32 g_unklb1x009c90b8;

struct GIZFORCEANIMDATA_s;
struct GIZBUILDITANIMDATA_s;
struct nuinstanim_s;
struct gameanimset_s;
struct NUGSCN_s;
struct nudisplay_special_s;

struct nuhspecial_s_491c50 {                     // size 0xc
    struct NUGSCN_s *scene;                      // 0x0
    NUMTX *special;                              // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {                // size 0x28
    GAMEANIMOBJ *next;                // 0x00
    nuhspecial_s_491c50 special;      // 0x04
    nuinstanim_s *instance_animation; // 0x10
    void *animation;                  // 0x14
    f32 start_frame;                  // 0x18
    f32 end_frame;                    // 0x1c

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    /* The owning gizmo type's data for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

/* A build-it: a pile of bricks the players build into the anim_objects, one batch per step. Indexed by the
 * GIZBUILDITSYS_s; the gizmo system's buildit gizmos point at these records. */
typedef struct GIZBUILDIT {              // size 0x7c
    char name[16];                       // 0x00
    struct gameanimset_s *anim_set;      // 0x10
    struct gameanimobj_s **anim_objects; // 0x14
    struct GIZBUILDIT *linked_buildit;   // 0x18
    NUVEC file_position;                 // 0x1c
    NUVEC start_position;                // 0x28
    NUVEC position;                      // 0x34
    f32 bounds_radius;                   // 0x40
    f32 step_timer;                      // 0x44
    f32 step_duration;                   // 0x48
    f32 interaction_radius;              // 0x4c
    f32 reflection_height;               // 0x50
    i16 wobble_parameter;                // 0x54
    u16 completion_score;                // 0x56
    i16 reward_pitch;                    // 0x58
    i16 reward_yaw;                      // 0x5a
    NUVEC effect_position;               // 0x5c
    f32 activation_radius;               // 0x68
    u8 anim_object_count;                // 0x6c
    u8 build_state;                      // 0x6d
    u8 builders_active;                  // 0x6e
    u8 built_object_count;               // 0x6f
    u8 batch_size;                       // 0x70
    u8 progress;                         // 0x71
    u16 state_flags;                     // 0x72
    u16 linked_rotation;                 // 0x74
    i16 room_index;                      // 0x76
    i16 blowup_type;                     // 0x78

    union { // size 0x2
        u16 availability_flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x7a:0
            u16 visible : 1;         // 0x7a:1
            u16 flag_04 : 1;         // 0x7a:2
            u16 unknown_bits_3 : 4;  // 0x7a:3
            u16 flag_80 : 1;         // 0x7a:7
            u16 unknown_bit_8 : 1;   // 0x7a:8
            u16 reward_released : 1; // 0x7a:9
        } availability;
    }; // 0x7a
} GIZBUILDIT;

void NuSpecialSetVisibility(nuhspecial_s_491c50 *, i32);

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00491c50
static void HubSetBuildItPiecesVisible(GIZBUILDIT *buildit, i32 count) {
    if (buildit->linked_buildit != NULL) {
        buildit = buildit->linked_buildit;
    }
    for (i32 i = 0; i < buildit->anim_object_count; ++i) {
        if (buildit->anim_objects[i] != NULL) {
            if (i < count) {
                NuSpecialSetVisibility(&buildit->anim_objects[i]->special, 1);
            } else {
                NuSpecialSetVisibility(&buildit->anim_objects[i]->special, 0);
            }
        }
    }
}

void Unk_InlineUser_00491c50(GIZBUILDIT *buildit, i32 count) {
    HubSetBuildItPiecesVisible(buildit, count);
}

struct nugspline_s;

typedef struct TIMER_s_491e00 {   // size 0x10
    f32 time_elapsed;             // 0x0
    f32 last_time_elapsed;        // 0x4
    f32 time_elapsed_mod_seconds; // 0x8
    u32 update_count;             // 0xc
} TIMER_491e00;

void ResetTimer(TIMER_491e00 *timer, f32 reset_time);

typedef struct NUVEC4_491e00 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_491e00;

void NewGameMode(void);

typedef struct menu_s_491e00 { // size 0xe0
    f32 menu_time;             // 0x00
    f32 time_04;               // 0x04
    i16 selected_column;       // 0x08
    i16 selected_row;          // 0x0a
    i16 first_column;          // 0x0c
    i16 first_row;             // 0x0e
    i16 last_column;           // 0x10
    i16 last_row;              // 0x12
    i16 menu;                  // 0x14
    i8 previous_menu;          // 0x16
    i8 flags_17;               // 0x17
    f32 transition_time;       // 0x18
    f32 transition_duration;   // 0x1c
    f32 repeat_up_time;        // 0x20
    f32 repeat_down_time;      // 0x24
    f32 repeat_left_time;      // 0x28
    f32 repeat_right_time;     // 0x2c
    u8 repeat_up_count;        // 0x30
    u8 repeat_down_count;      // 0x31
    u8 repeat_left_count;      // 0x32
    u8 repeat_right_count;     // 0x33
    i32 selected_item;         // 0x34
    i32 selected_item_column;  // 0x38
    i32 previous_item;         // 0x3c
    u32 buttons_held;          // 0x40
    u32 buttons_pressed;       // 0x44
    i32 column_count;          // 0x48
    i32 row_count;             // 0x4c
    i32 enter_state;           // 0x50
    i32 up_pressed;            // 0x54
    i32 down_pressed;          // 0x58
    i32 left_pressed;          // 0x5c
    i32 right_pressed;         // 0x60
    i32 confirm_pressed;       // 0x64
    i32 cancel_pressed;        // 0x68
    i32 up_held;               // 0x6c
    i32 down_held;             // 0x70
    i32 left_held;             // 0x74
    i32 right_held;            // 0x78
    u32 start_pressed;         // 0x7c
    u32 select_pressed;        // 0x80
    u32 action_04_pressed;     // 0x84
    u32 action_08_pressed;     // 0x88
    i32 draw_item;             // 0x8c
    f32 item_scale;            // 0x90
    f32 draw_x;                // 0x94
    f32 draw_y;                // 0x98
    f32 draw_z;                // 0x9c
    f32 draw_offset;           // 0xa0
    f32 centre_offset;         // 0xa4
    u8 reserved_a8[4];         // 0xa8
    i32 paused;                // 0xac
    i32 state_b0;              // 0xb0
    i32 state_b4;              // 0xb4
    i32 state_b8;              // 0xb8
    i32 state_bc;              // 0xbc
    i32 state_c0;              // 0xc0
    f32 *item_offsets;         // 0xc4
    f32 item_offset_scale;     // 0xc8
    u8 unknown_00cc[4];        // 0xcc
    f32 item_scale_x;          // 0xd0
    f32 item_spacing;          // 0xd4
    i32 input_disabled;        // 0xd8
    i32 state;                 // 0xdc
} MENU_491e00;

MENU_491e00 *NewMenu(i32 menu_id, i32 remember, i32 argument);

typedef union nuplane_s { // size 0x10

    struct {   // size 0x10
        f32 a; // 0x0
        f32 b; // 0x4
        f32 c; // 0x8
        f32 d; // 0xc
    };

    struct {          // size 0x10
        NUVEC normal; // 0x0
        f32 distance; // 0xc
    };

    NUVEC4_491e00 equation;
} NUPLANE;

extern i32 bonusmodearcade;

extern i32 HubMainRenderTimeHack;

extern char DoorExitName[64];

struct DOOR_s {                        // size 0x128
    char name[64];                     // 0x000
    char gizmo_name[64];               // 0x040
    char camera_spline_name[32];       // 0x080
    struct nugspline_s *spline;        // 0x0a0
    NUVEC point0;                      // 0x0a4
    NUVEC point1;                      // 0x0b0
    NUVEC opposite_midpoint;           // 0x0bc
    NUVEC point3;                      // 0x0c8
    NUVEC pos;                         // 0x0d4
    f32 radius;                        // 0x0e0
    NUVEC normal;                      // 0x0e4
    i16 level;                         // 0x0f0
    i16 freeplay_level;                // 0x0f2
    i8 next_sock;                      // 0x0f4
    u8 flags;                          // 0x0f5
    i8 vehicle;                        // 0x0f6
    u8 active;                         // 0x0f7
    struct nugspline_s *camera_spline; // 0x0f8
    f32 camera_wait;                   // 0x0fc
    f32 camera_blend_time;             // 0x100

    union { // size 0x8
        u64 takeover_character_mask;

        struct {                    // size 0x8
            u32 takeover_mask_low;  // 0x108
            u32 takeover_mask_high; // 0x10c
        };
    }; // 0x108

    NUPLANE plane;  // 0x110
    void *cutscene; // 0x120
};

extern struct DOOR_s *Door_Last;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00491e00
extern "C" void WipeBackToHub(void) {
    NewMenu(-1, -1, -1);
    ResetTimer(&(*(TIMER_491e00 *)&JoinInTimer), 0);
    NuStrCpy(DoorExitName, Door_Last->name);
    StartDoorPositions();
    NewGameMode();
    bonusmodearcade = 0;
    HubMainRenderTimeHack = 1;
}

// FUNCTION: LEGOINDY 0x00492a80
void fun_lb1x00476210() {
    if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
        SetForceBack(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
    } else {
        ResetForceBack();
    }
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00492ac0
void Arcade_Kill(i32 player_index, i32 killed_player) {
    if (Arcade != 0 && (player_index == 0 || player_index == 1)) {
        if ((killed_player == 0 || killed_player == 1)) {
            Arcade_PlayerKilled(player_index, 0);
        } else if (killed_player == -1) {
            Arcade_AIKilled(player_index);
        }
    }
}

#include "lb1/gameapi/menu_unk.h"
#include <stddef.h>

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 menu_flash;
// GLOBAL: LEGOINDY 0x009c5140
extern i16 g_unk009c5140;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;

// from saga-pc legogame/hub.cpp
void PlaySfx(char *name, struct nuvec_s *position);
// GLOBAL: LEGOINDY 0x00acc924
extern char *g_unk00acc924;

// FUNCTION: LEGOINDY 0x00492b20
void Unk_00492b20(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        g_unk00acc924 = (char *)WORLD->current_level;
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", NULL);
        BonusWinFlag = 1;
    }
}

// GLOBAL: LEGOINDY 0x009c2144
extern i32 g_unk009c2144;

// FUNCTION: LEGOINDY 0x00492b90
extern "C" void Arcade_DrawEndMenu(MENU *menu) {
    if (MenuStopDraw != 0) {
        return;
    }
    SmartTextEx(TTab[g_unk009c5140], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, menu_flash ? 191 : 255, 0, 1.7f, 1, NULL, 0, 128);
}

struct APICHARACTERMODELLIST { // size 0x4
    i16 model_id;              // 0x0
    i16 unknown_02;            // 0x2
};

extern "C" i32 Collection_Got(i32 id);
// GLOBAL: LEGOINDY 0x00acd554
extern u8 net_recievedFreePlayList;
// GLOBAL: LEGOINDY 0x00acd555
extern i8 net_FreePlayModelCount;
// GLOBAL: LEGOINDY 0x00acd310
extern APICHARACTERMODELLIST NetFreePlayModelList[];
// GLOBAL: LEGOINDY 0x009c30f8
extern APICHARACTERMODELLIST FreePlayModelList[];
// GLOBAL: LEGOINDY 0x009c2160
extern APICHARACTERMODELLIST fplist[];
// GLOBAL: LEGOINDY 0x009c2154
static i32 fpcount;
// GLOBAL: LEGOINDY 0x00aab25c
extern i32 NextArea_FreePlay;
// GLOBAL: LEGOINDY 0x00aab26c
extern i32 FreePlay;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x004934d0
i32 HubCopyNetworkFreePlayList(void) {
    if (net_recievedFreePlayList == 0) {
        return 0;
    }
    fpcount = 0;
    for (i32 i = 0; i < net_FreePlayModelCount; ++i) {
        FreePlayModelList[i] = NetFreePlayModelList[i];
        if (Collection_Got(NetFreePlayModelList[i].model_id) != 0) {
            fplist[fpcount++] = NetFreePlayModelList[i];
        }
    }
    fplist[fpcount].model_id = -1;
    if (fpcount > 3) {
        for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
            i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
            const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
            const i32 second_index = (second + first) % (fpcount - 2) + 2;
            first += 2;
            const APICHARACTERMODELLIST saved = fplist[first];
            fplist[first] = fplist[second_index];
            fplist[second_index] = saved;
        }
    }
    NextArea_FreePlay = 1;
    FreePlay = 1;
    return 1;
}

extern i32 FreePlayModelCount;
extern i32 FreePlayResidentCount;
extern i32 FreePlayBonusCount;

struct HubCollectionView {
    void *list;
    u16 pad4;
    u16 count;
};

extern HubCollectionView MiniKitCollection;
extern i16 PlayerList[2];

i32 InCollectList_Index(i32 id, void *list, i32 count);

void MakeFreePlayModelList(i32 first, i32 second, i32 area, i32 a, i32 b);

struct HubFreeLevel { // size 0x150
    u8 pad0[0xab];
    i8 area_index; // 0xab
    u8 padac[0x150 - 0xac];
};

struct HubFreeArea { // size 0xbc
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xbc - 0x80];
};

struct HubFreeChar { // size 0x48
    u32 unknown_00;
    u32 model_flags; // 0x4
    u8 pad8[0x48 - 8];
};

// Not paired with a LIJ1 address: the functions here need it.
static void Hub_MakeFreePlayList(i32 first_model, i32 second_model) {
    fpcount = 0;
    const i32 area = ((HubFreeLevel *)LDataList)[hub_new_level].area_index;
    MakeFreePlayModelList(first_model, second_model, area, -1, 1);
    if ((((HubFreeArea *)ADataList)[area].flags & 5) == 5) {
        for (i32 index = 0; index < FreePlayModelCount; ++index) {
            const i32 model = FreePlayModelList[index].model_id;
            if ((((HubFreeChar *)CDataList)[model].model_flags & 0x4000000) == 0 ||
                InCollectList_Index(model, MiniKitCollection.list, MiniKitCollection.count) == -1 || model == PlayerList[0] ||
                model == PlayerList[1] || Collection_Got(model) == 0) {
                continue;
            }
            fplist[fpcount++] = FreePlayModelList[index];
        }
    } else {
        const i32 count = FreePlayResidentCount + FreePlayBonusCount;
        for (i32 offset = 0; offset < count; ++offset) {
            const i32 index = offset + 2;
            const i32 model = FreePlayModelList[index].model_id;
            if (model == -1) {
                break;
            }
            if (area != -1) {
                if ((((HubFreeArea *)ADataList)[area].flags & 1) != 0) {
                    if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) == 0) {
                        continue;
                    }
                } else if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) != 0) {
                    continue;
                }
            }
            if (Collection_Got(model) != 0) {
                fplist[fpcount++] = FreePlayModelList[index];
            }
        }
    }
    fplist[fpcount].model_id = -1;
    if (fpcount > 3) {
        for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
            i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
            const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
            const i32 second_index = (second + first) % (fpcount - 2) + 2;
            first += 2;
            const APICHARACTERMODELLIST saved = fplist[first];
            fplist[first] = fplist[second_index];
            fplist[second_index] = saved;
        }
    }
}

struct Customiser {
    static i32 LoadAll(WORLDINFO_s *);
    static void Draw3D();
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x009c2720
extern u16 HubIconWibbleAngle[4];
// GLOBAL: LEGOINDY 0x009c2728
extern f32 HubIconWibbleTime[4];
// GLOBAL: LEGOINDY 0x009c2094
extern i32 HubIconWibbleRate[4];

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00493670
void HubUpdateIconWibble(void) {
    for (i32 i = 0; i < 4; ++i) {
        const f32 remaining = HubIconWibbleTime[i] - FRAMETIME;
        HubIconWibbleTime[i] = remaining;
        if (remaining <= 0) {
            HubIconWibbleRate[i] = (i32)(qrand() * (1.0f / 65535.0f) * 262144.0 - 131072.0);
            HubIconWibbleTime[i] = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + 1.0);
        }
        HubIconWibbleAngle[i] = (u16)(i32)((f64)HubIconWibbleAngle[i] + (f64)HubIconWibbleRate[i] * FRAMETIME);
    }
}

struct HubFreePlayEntry {
    i16 id;
    u8 pad2[0x1c - 2];
};

struct HubFreePlayCollection {
    HubFreePlayEntry *list;
    u16 columns;
    u16 count;
};

#include "lb1/gameapi/gamepads_unk.h"
struct AREADATA_s;
struct COLLECTION_s;
struct LEVELDATA;

COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);

LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx);

int DivCeil(int a, int b);

void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count, f32 interval, f32 elapsed);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void InitChallenge(i32 area);

float SeekLinearF(float current, float target, float step);

void BackupMenu(void);
extern i32 hub_new_level;
extern char *LDataList;
extern char *ADataList;
extern i32 g_unklb1x009c96b0;
extern i32 g_unk009c2128;
extern f32 g_unklb1x009c90bc;
extern f32 g_unklb1x009c90a0;
extern f32 g_unklb1x009c96b8[2];
extern f32 g_unklb1x009c9104[2];
extern i32 g_unklb1x009c9174[2];
extern i32 g_unk009c2120[2];
extern i16 HubFreePlayModel[2];
extern u8 g_unk00acc8a0[];
extern u32 g_unklb1x0095f740;
extern u32 g_unklb1x0095f744;
extern u32 g_unklb1x0095f748;
extern u32 g_unklb1x0095f74c;
extern u32 g_unk00933178;
extern u32 g_unk0093317c;
extern f32 g_unklb1x009cacb0[2];
extern f32 g_unklb1x009caca8[2];
extern f32 g_unklb1x009cacdc[2];
extern f32 g_unklb1x009cac94[2];
extern u8 g_unklb1x009cacd8[2];
extern u8 g_unklb1x009cade8[2];
extern u8 g_unklb1x009cacc8[2];
extern u8 g_unklb1x009cac8c[2];
extern f32 g_unklb1x0093f584;
extern i32 netclient;
extern i32 g_unk009c2154;
extern i32 g_unklb1x009c96ac;
extern i32 g_unklb1x009c90b8;
// GLOBAL: LEGOINDY 0x009c20ac
extern i32 g_unk009c20ac;
// GLOBAL: LEGOINDY 0x00acc924
extern char *g_unk00acc924;
extern i32 g_unklb1x009c5974;
// GLOBAL: LEGOINDY 0x00aab25c
extern i32 NextArea_FreePlay;
// GLOBAL: LEGOINDY 0x00aab26c
extern i32 FreePlay;
// GLOBAL: LEGOINDY 0x00ad1d50
extern i32 Arcade;
extern i32 g_unk00ad1d40[2];

// from saga-pc legogame/hub.cpp
// Not paired with a LIJ1 address: the functions here need it.
void Unk_00493790(void) {
    HubFreePlayCollection *collection;
    const i32 area = g_unklb1x009c96b0;
    if (*(u8 *)(ADataList + area * 0xbc + 0x7c) & 1) {
        collection = (HubFreePlayCollection *)VehicleArea_GetCollection((AREADATA_s *)(ADataList + area * 0xbc));
    } else {
        collection = (HubFreePlayCollection *)&g_unklb1x009c58b8;
    }
    const i32 count = collection->count;
    const i32 columns = collection->columns;
    i32 player;
    if (g_unklb1x009c96b8[0] > 0.0f) {
        g_unklb1x009c96b8[0] -= FRAMETIME;
    }
    if (g_unklb1x009c96b8[1] > 0.0f) {
        g_unklb1x009c96b8[1] -= FRAMETIME;
    }
    HubUpdateIconWibble();
    switch (g_unk009c2128) {
        case 0:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                g_unklb1x009c90bc = 0.0f;
                g_unk009c2128 = 1;
                g_unklb1x009c90a0 = 0.0f;
                for (player = 0; player < 2; ++player) {
                    g_unklb1x009c9174[player] = InCollectList_Index(HubFreePlayModel[player], collection->list, collection->count);
                    if (g_unklb1x009c9174[player] == -1) {
                        g_unklb1x009c9174[player] = player;
                        if (player == 1 && g_unklb1x009c9174[0] == 1) {
                            g_unklb1x009c9174[1] = 0;
                        }
                    }
                    g_unk009c2120[player] = 0;
                }
            }
            break;
        case 1: {
            i32 exit = 0;
            const i32 rows = DivCeil(count, columns);
            i32 confirmed = 0;
            i32 active = 0;
            for (player = 0; player < 2; ++player) {
                const i32 other = (player - 1) & 1;
                i32 select = 0;
                i32 cancel = 0;
                const i32 previous = g_unklb1x009c9174[player];
                i32 index = previous;
                if (g_unk00acc8a0[player] != 0) {
                    if (GamePad[player].bound_pad->digital_buttons_pressed & g_unk00933178) {
                        select = 1;
                    } else if (GamePad[player].bound_pad->digital_buttons_pressed & g_unk0093317c) {
                        cancel = 1;
                    } else if (g_unk009c2120[player] == 0) {
                        const u32 held = GamePad[player].left_held | GamePad[player].buttons_held;
                        const u32 pressed = GamePad[player].left_pressed | GamePad[player].buttons_pressed;
                        i32 up = g_unklb1x0095f740 & pressed;
                        i32 up_held = g_unklb1x0095f740 & held;
                        i32 down = g_unklb1x0095f744 & pressed;
                        i32 down_held = g_unklb1x0095f744 & held;
                        i32 left = g_unklb1x0095f748 & pressed;
                        i32 left_held = g_unklb1x0095f748 & held;
                        i32 right = g_unklb1x0095f74c & pressed;
                        i32 right_held = g_unklb1x0095f74c & held;
                        if (up && down) {
                            up = down = 0;
                        }
                        if (left && right) {
                            left = right = 0;
                        }
                        if (up_held && down_held) {
                            up_held = down_held = 0;
                        }
                        if (left_held && right_held) {
                            left_held = right_held = 0;
                        }
                        MenuRepeat(&up_held, &up, &g_unklb1x009cacb0[player], &g_unklb1x009cacd8[player], 0.1f, FRAMETIME);
                        MenuRepeat(&down_held, &down, &g_unklb1x009caca8[player], &g_unklb1x009cade8[player], 0.1f, FRAMETIME);
                        MenuRepeat(&left_held, &left, &g_unklb1x009cacdc[player], &g_unklb1x009cacc8[player], 0.1f, FRAMETIME);
                        MenuRepeat(&right_held, &right, &g_unklb1x009cac94[player], &g_unklb1x009cac8c[player], 0.1f, FRAMETIME);
                        if (up) {
                            do {
                                index -= columns;
                                if (index < 0) {
                                    index += rows * columns;
                                    if (index >= count) {
                                        index -= columns;
                                    }
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        } else if (down) {
                            do {
                                index += columns;
                                if (index >= count) {
                                    if (index < rows * columns) {
                                        index += columns;
                                    }
                                    index -= rows * columns;
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        } else if (left) {
                            do {
                                i32 column = index % columns - 1;
                                if (column < 0) {
                                    column += columns;
                                }
                                index = index / columns * columns + column;
                                if (index >= count) {
                                    index = count - 1;
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        } else if (right) {
                            do {
                                i32 column = index % columns + 1;
                                if (column >= columns) {
                                    column -= columns;
                                }
                                const i32 start = index / columns * columns;
                                index = start + column;
                                if (index >= count) {
                                    index = start;
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        }
                    }
                    ++active;
                    if (g_unk009c2120[player] >= 2) {
                        ++confirmed;
                    }
                    if (select) {
                        switch (g_unk009c2120[player]) {
                            case 1:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    g_unk009c2120[player] = 2;
                                    GameAudio_PlaySfx(0x43, NULL, 0, 0);
                                }
                                break;
                            case 0:
                                if (g_unklb1x009c96b8[player] <= 0.0f && g_unk009c2120[player] == 0) {
                                    const i32 model = collection->list[g_unklb1x009c9174[player]].id;
                                    if (Collection_Got(model) != 0) {
                                        g_unk009c2120[player] = 1;
                                        g_unklb1x009c96b8[player] = g_unklb1x0093f584;
                                        GameAudio_PlaySfx(0x43, NULL, 0, 0);
                                    } else {
                                        GameAudio_PlaySfx(0x45, NULL, 0, 0);
                                    }
                                }
                                break;
                        }
                    }
                    if (cancel) {
                        switch (g_unk009c2120[player]) {
                            case 2:
                                if (g_unk00acc8a0[other] != 0 && g_unk009c2120[other] < g_unk009c2120[player]) {
                                    g_unk009c2120[player] = 1;
                                    GameAudio_PlaySfx(0x44, NULL, 0, 0);
                                }
                                break;
                            case 1:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    g_unklb1x009c9104[player] = 0.0f;
                                    g_unk009c2120[player] = 0;
                                    g_unklb1x009c96b8[player] = g_unklb1x0093f584;
                                    GameAudio_PlaySfx(0x44, NULL, 0, 0);
                                }
                                break;
                            case 0:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    exit = 1;
                                }
                                break;
                        }
                    }
                    if (index != previous) {
                        g_unklb1x009c9174[player] = index;
                        HubFreePlayModel[player] = collection->list[index].id;
                        GameAudio_PlaySfx(0x42, NULL, 0, 0);
                        g_unklb1x009c9104[player] = 0.0f;
                    }
                }
            }
            if (confirmed == active) {
                if (netclient == 0) {
                    Hub_MakeFreePlayList(HubFreePlayModel[0], HubFreePlayModel[1]);
                } else if (HubCopyNetworkFreePlayList() == 0) {
                    break;
                }
                g_unklb1x009c90bc = 0.0f;
                g_unk009c2128 = 3;
                g_unklb1x009c90a0 = 1.0f;
            } else if (exit) {
                g_unklb1x009c90bc = 0.0f;
                g_unklb1x009c90a0 = 0.6f;
                g_unk009c2128 = 2;
                g_unk009c2154 = 0;
                GameAudio_PlaySfx(0x44, NULL, 0, 0);
                BackupMenu();
            }
            break;
        }
        case 3:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                g_unk009c2128 = 4;
                g_unklb1x009c90bc = 0.0f;
                g_unklb1x009c90a0 = 1.5f;
            }
            break;
        case 4:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                g_unklb1x009c5974 = 1;
                NextArea_FreePlay = 1;
                FreePlay = 1;
                if (g_unklb1x009c96ac == 0) {
                    if (g_unklb1x009c90b8 == 2) {
                        InitChallenge(*(i8 *)(g_unk00acc924 + 0xab));
                    }
                } else if (g_unklb1x009c96ac == 1 && g_unk009c20ac != 0) {
                    Arcade = 1;
                    g_unk00ad1d40[0] = 0;
                    g_unk00ad1d40[1] = 0;
                }
                Hub_StartLevelEntry((char *)Area_FindNextPlayLevel(*(i16 *)(LDataList + hub_new_level * 0x150 + 0x62)));
            }
            break;
        case 2:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                FUN_lb1x004935c0();
            }
            break;
    }
    for (player = 0; player < 2; ++player) {
        if (g_unk009c2128 == 1) {
            g_unklb1x009c9104[player] = SeekLinearF(g_unklb1x009c9104[player], 1.0f, FRAMETIME + FRAMETIME);
        } else {
            g_unklb1x009c9104[player] = 0.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x00494630
void FUN_00494630(WORLDINFO_s *wi, i32 unused) {
    Customiser::LoadAll(wi);
}

// Raw view of the hub's WORLDINFO_s: only what the mini-kit code touches.
struct HubMkLevel {
    u16 pad0[0x62 / 2];
    i16 id; // 0x62
};
struct MINIKIT;

struct HubMkWorld {
    u32 pad0[0x12c / 4];
    HubMkLevel *current_level; // 0x12c
    u32 pad130[(0x29c8 - 0x130) / 4];
    MINIKIT **minikits; // 0x29c8, one per area
    u32 pad29cc[(0x2b0c - 0x29cc) / 4];
    void *gizmo_sys; // 0x2b0c
    u32 pad2b10[(0x2bf0 - 0x2b10) / 4];
    f32 *area_entries; // 0x2bf0, 0x80 bytes per area
};

extern char *CDataList;
struct GameObject_s;

// Raw views for the hub area entry setup.
struct HubAreaBox {
    u32 pad0[4];
    f32 a10;
    f32 pad14;
    f32 a18;
    f32 a1c;
    u32 pad20;
    f32 a24;
};

struct HubAreaBoxRef {
    HubAreaBox *box;
};

struct HubPosHolder {
    u32 pad0[2];
    f32 *pos; // 0x8, position at +0xc
};

struct HubAreaEnt {
    f32 x, y, z; // 0x00
    f32 f0c, f10;
    i32 r14, r18, r1c, r20, r24, r28, r2c, r30;
    i16 ang; // 0x34
    i16 s36, s38, s3a;
    u8 b3c, b3d;
    i8 shadow; // 0x3e
    u8 pad3f;
    u32 pad40[(0x6c - 0x40) / 4];
    f32 f6c, f70, f74, f78;
    u32 pad7c;
};

struct HubAreaInfo95f40 {
    u32 pad0[0xe];
    HubAreaBoxRef *gizmo; // 0x38
    HubPosHolder *holder; // 0x3c
};
struct nuhspecial_s;

i32 InCollectList_Index(i32 id, struct CollectEntry_s *list, i32 count);

struct HubCursorIcon {
    u8 pad0[0x14];
    f32 grid_x; // 0x14
    f32 grid_y; // 0x18
};

struct HubCursorCollection {
    HubCursorIcon *list; // 0x0
    u8 pad4[2];
    u16 count; // 0x6
    u8 pad8[8];
    f32 scale; // 0x10
};

extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOINDY 0x009c2720
extern u16 HubIconWibbleAngle[4];
extern u8 g_unk00acc8a0[];
extern i32 g_unk009c2120[2];
extern f32 g_unklb1x009c96b8[2];
extern f32 g_unklb1x0093f584;

struct HubMiniKit {
    nuvec_s position;      // 0x00
    f32 scale;             // 0x0c
    f32 scale_target;      // 0x10
    i32 phase_x;           // 0x14
    i32 rate_x;            // 0x18
    i32 phase_y;           // 0x1c
    i32 rate_y;            // 0x20
    i32 phase_z;           // 0x24
    i32 rate_z;            // 0x28
    i32 phase_rotation;    // 0x2c
    i32 rate_rotation;     // 0x30
    u16 rotation;          // 0x34
    u16 rotation_velocity; // 0x36
    u16 tilt;              // 0x38
    u16 target_rotation;   // 0x3a
    u8 displayed_count;    // 0x3c
    u8 target_count;       // 0x3d
    i8 shadow_surface;     // 0x3e
    u8 pad3f;
    nuvec_s center; // 0x40
    nuvec_s min;    // 0x4c
    nuvec_s max;    // 0x58
    f32 radius;     // 0x64
    f32 height;     // 0x68
    f32 offset_x;   // 0x6c
    f32 offset_z;   // 0x70
    f32 velocity_x; // 0x74
    f32 velocity_z; // 0x78
    f32 glow;       // 0x7c
};

// FUNCTION: LEGOINDY 0x00494cb0
void Unk_00494cb0(void) {
}
struct nuhspecial_s;

// FUNCTION: LEGOINDY 0x00494cc0
i32 Unk_00494cc0(void) {
    return GetMenuID();
}
struct InteractiveDisplay;
struct HubWmDisp;

struct InteractiveDisplayManager {
    static HubWmDisp *IsDisplayOfClassInteractiveMode(char const *name);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
};

extern char *ADataList;
// GLOBAL: LEGOINDY 0x009113f4
extern f32 HubEpisodeTitleY;
// GLOBAL: LEGOINDY 0x009113f8
extern f32 HubEpisodeTitleSize;
// GLOBAL: LEGOINDY 0x009113fc
extern f32 HubEpisodeSubtitleY;
// GLOBAL: LEGOINDY 0x00911400
extern f32 HubEpisodeSubtitleSize;
// GLOBAL: LEGOINDY 0x00911404
extern u8 HubEpisodeRed;
// GLOBAL: LEGOINDY 0x00911408
extern u8 HubEpisodeGreen;
// GLOBAL: LEGOINDY 0x009c26d4
extern u8 HubEpisodeBlue;
// GLOBAL: LEGOINDY 0x009113f4
extern f32 HubEpisodeTitleY;
// GLOBAL: LEGOINDY 0x009113f8
extern f32 HubEpisodeTitleSize;
// GLOBAL: LEGOINDY 0x009113fc
extern f32 HubEpisodeSubtitleY;
// GLOBAL: LEGOINDY 0x00911400
extern f32 HubEpisodeSubtitleSize;
// GLOBAL: LEGOINDY 0x00911404
extern u8 HubEpisodeRed;
// GLOBAL: LEGOINDY 0x00911408
extern u8 HubEpisodeGreen;
// GLOBAL: LEGOINDY 0x009c26d4
extern u8 HubEpisodeBlue;
extern u32 g_unk0093317c;
// GLOBAL: LEGOINDY 0x009c4720
extern f32 goldbricktime;
// GLOBAL: LEGOINDY 0x009c4700
extern f32 cointotaltime;
// GLOBAL: LEGOINDY 0x009c46c4
extern f32 statstime;

struct HubResetAreaData {
    u8 pad0[0x84];
    u8 area; // 0x84
    u8 pad85[0x8e - 0x85];
    i8 episode; // 0x8e
};

struct HubResetGizObj {
    u8 pad0[0xc8];
    u32 flags; // 0xc8
};

struct HubResetGizRef {
    HubResetGizObj *obj;
};

// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubResetArea {
    char *area; // 0x00
    u8 pad4[0x10 - 4];
    char *special; // 0x10
    u8 pad14[0x20 - 0x14];
    HubResetAreaData *areadata; // 0x20
    HubResetGizRef *gizmo;      // 0x24
    nuhspecial_s sp;            // 0x28
    u8 pad34[0x40 - 0x34];
};

// HubEpisodeInfo_Get's entries, 0x3c bytes each.
struct HubResetEpisode {
    i16 episode; // 0x00
    u8 pad2[0x14 - 2];
    u8 b14; // 0x14
    u8 pad15[0x1c - 0x15];
    HubResetGizRef *gizmo; // 0x1c
    nuhspecial_s sp;       // 0x20
    u8 pad2c[0x3c - 0x2c];
};

struct HubResetLight {
    i32 type; // 0x00
    u8 pad4;
    u8 b5; // 0x05
};

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00496230
extern "C" void Hub_ClearStats(void) {
    statstime = 0.0f;
    cointotaltime = 0.0f;
    goldbricktime = 0.0f;
}

// GLOBAL: LEGOINDY 0x009c2114
extern i32 HubMiniKitArea;
// GLOBAL: LEGOINDY 0x009c20b8
extern f32 HubMiniKitPanelTime;
// GLOBAL: LEGOINDY 0x009c211c
extern i32 HubEpisode;
// GLOBAL: LEGOINDY 0x009c2150
extern f32 HubStatsTime;
// GLOBAL: LEGOINDY 0x00ace844
extern i32 HubLastArea;
// GLOBAL: LEGOINDY 0x00ace834
extern f32 HubEpisodeTime;
// GLOBAL: LEGOINDY 0x00ace838
extern i32 HubArea;
// GLOBAL: LEGOINDY 0x00ace840
extern f32 HubAreaTime;

struct Hub4988f0Inner {
    char pad0[4];
    i16 areas[10]; // 0x04
    u8 pad18;
    u8 count;   // 0x19
    u8 episode; // 0x1a
};

struct Hub4988f0Obj {
    char pad0[0x15];
    u8 cursor; // 0x15
    char pad16[2];
    Hub4988f0Inner *inner; // 0x18
};

// GLOBAL: LEGOINDY 0x00acc938
extern LEVELDATA_s *g_unk00acc938;

struct STATUSCOLLECT_s {
    u16 completion_points; // 0x00
};

// GLOBAL: LEGOINDY 0x00aab280
extern STATUSCOLLECT_s *Game_CompletionSave;
// GLOBAL: LEGOINDY 0x00aab2d8
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];
// GLOBAL: LEGOINDY 0x009139e8
extern nuvec_s g_unk009139e8;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00496250
i32 Percent_UpdateHint(HINT *hint) {
    if (hint->unknown_15[1] == 0 && WORLD->current_level == g_unk00acc938 && g_unk00ac16a0 == 0.0f && Game_CompletionSave != NULL &&
        Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
        i32 nearby = 0;
        i32 active = 0;
        i32 index;
        for (index = 0; index < 2; ++index) {
            GameObject_s *object = Player[index];
            if (object != NULL && (object->flags1fc & 0x80) != 0) {
                ++active;
                if (NuVecXZDistSqr(&object->position, &g_unk009139e8, NULL) < 4.0f) {
                    ++nearby;
                }
            }
        }
        if (active > 0 && nearby == active) {
            hint->colour_index = 4;
            return 1;
        }
    }
    return 0;
}

// Episode data entries (32 bytes).
struct EDATA_s {
    i16 name_id; // 0x00
    i16 text_id; // 0x02
    u8 pad4[0x20 - 0x4];
};

// FUNCTION: LEGOINDY 0x00496bd0
i32 Unk_00496bd0() {
    i32 id = GetMenuID();
    if (id == 13 || id == 12 || id == 14 || id == 15 || id == 17 || id == 18 || id == 19 || id == 16 || id == 8) {
        return 1;
    }
    return 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00496c20
extern "C" void Hub_ResetPanel(void) {
    HubAreaTime = 0.0f;
    HubArea = -1;
    HubEpisodeTime = 0.0f;
    HubLastArea = -1;
    HubStatsTime = 0.0f;
    HubEpisode = -1;
    HubMiniKitPanelTime = 0.0f;
    HubMiniKitArea = -1;
}
struct HubWmArea;

struct HubWmArea {
    u32 pad0[0x60 / 4];
    i16 levels[0xe];
    u32 pad7c;
    u32 pad80;
    u8 area; // 0x84
};

struct HubWmDisp {
    u32 pad0[0x954 / 4];
    HubWmArea *sel; // 0x954
};

// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];
// GLOBAL: LEGOINDY 0x00acc8a0
extern u8 HubMissionActive0;
// GLOBAL: LEGOINDY 0x00acc8a1
extern u8 HubMissionActive1;
// GLOBAL: LEGOINDY 0x00918a60
extern f32 STATSPOSY;

void HubInitSelectMode(void);

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x004972f0
extern "C" void MenuInitSelectMode(MENU *) {
    HubInitSelectMode();
}

void HubInitBonusMode(void);

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00497300
extern "C" void MenuInitBonusMode(MENU *) {
    HubInitBonusMode();
}

// FUNCTION: LEGOINDY 0x00497310
void Unk_00497310(void) {
}

// FUNCTION: LEGOINDY 0x00497320
void Unk_00497320(void) {
    Unk_00493790();
}

struct HubCharInfo {
    char pad0[0x64];
    i32 flags;
    i32 bit;
};

struct HubObjView {
    char pad0[0x12c];
    HubCharInfo *info;
};

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x00497480
extern "C" i32 Hub_PanelBusy(void) {
    return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 || HubEpisode != -1;
}

extern u32 g_unk009207e0;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x630];       // 0x000
    f32 custom_aspect;     // 0x630

    f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
// Not paired with a LIJ1 address: the functions here need it.
inline f32 PC_DEVICE_BACKEND::GetActiveAspect() {
    switch (g_unk009207e0) {
        case 0:
            return 4.0f / 3.0f;
        case 1:
            return 16.0f / 9.0f;
        case 2:
            return 1.6f;
        case 3:
            return custom_aspect;
        default:
            return 4.0f / 3.0f;
    }
}

// GLOBAL: LEGOINDY 0x009c2720
extern u16 g_unk009c2720[4];
// GLOBAL: LEGOINDY 0x009c2728
extern f32 g_unk009c2728[4];

// FUNCTION: LEGOINDY 0x00493630
void fun_lb1x00476b70() {
    for (i32 i = 0; i < 4; i++) {
        g_unk009c2720[i] = qrand();
        g_unk009c2728[i] = 0.0f;
    }
}

struct HubAreaSaveView {
    char pad0[5];
    u8 b5;
    char pad6;
    u8 flags7;
    char pad8[4];
};

struct HubAreaInfoView {
    char pad0[0x20];
    char *obj;
};

struct Area00499f20 {
    char pad0[0x7c];
    u32 flags;
};

struct World00499f20 {
    char pad0[0x130];
    Area00499f20 *area;
};

// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct HubMenuLevel { // size 0x150
    u8 pad0[0xab];
    char area_index;
    u8 padac[0x150 - 0xac];
};

struct HubMenuArea { // size 0xbc
    u8 pad0[0x7c];
    u32 flags;
    u8 pad80[0xbc - 0x80];
};

struct HubMenuAreaSave { // size 12
    u8 pad0[3];
    u8 area_complete;
    u8 pad4[8];
};

struct HubMenuGame {
    u8 pad0[0x77d8];
    HubMenuAreaSave area_save[1];
};

struct HubArcadeEntry {
    i16 *text;
    i8 index;
    u8 count;
};

struct HubArcadeMode {
    i16 *text;
    u32 target;
    u32 unk8;
};

// GLOBAL: LEGOINDY 0x009138cc
extern char **HubArcadeLevels[];
// GLOBAL: LEGOINDY 0x009c2144
extern i32 g_unk009c2144;
// GLOBAL: LEGOINDY 0x00ad1d48
extern i32 HubArcadeScore[2];

void *FUN_0061f110(i32 *out, char ***tbl);
// GLOBAL: LEGOINDY 0x009113f4
extern f32 HubEpisodeTitleY;
// GLOBAL: LEGOINDY 0x009113f8
extern f32 HubEpisodeTitleSize;
// GLOBAL: LEGOINDY 0x009113fc
extern f32 HubEpisodeSubtitleY;
// GLOBAL: LEGOINDY 0x00911400
extern f32 HubEpisodeSubtitleSize;
// GLOBAL: LEGOINDY 0x00911404
extern u8 HubEpisodeRed;
// GLOBAL: LEGOINDY 0x00911408
extern u8 HubEpisodeGreen;
// GLOBAL: LEGOINDY 0x009c26d4
extern u8 HubEpisodeBlue;
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];
// GLOBAL: LEGOINDY 0x00acc8a0
extern u8 HubMissionActive0;
// GLOBAL: LEGOINDY 0x00acc8a1
extern u8 HubMissionActive1;
// GLOBAL: LEGOINDY 0x00918a60
extern f32 STATSPOSY;
// GLOBAL: LEGOINDY 0x009c20ac
extern i32 g_unk009c20ac;
// GLOBAL: LEGOINDY 0x009c519c
extern i16 g_unk009c519c;
// GLOBAL: LEGOINDY 0x009c51a8
extern i16 g_unk009c51a8;
// GLOBAL: LEGOINDY 0x00ad1d54
extern i16 *g_unk00ad1d54;
// GLOBAL: LEGOINDY 0x00a90c40
extern f32 g_unk00a90c40;

void FUN_004df250(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);

// FUNCTION: LEGOINDY 0x004927b0
void HubDrawArcadeStats(f32 alpha) {
    const i32 menu = GetMenuID();
    const f64 alpha_scaled = alpha * 128.0;
    SmartTextEx(TTab[g_unk009c519c], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, (i32)alpha_scaled);
    i32 first;
    i32 second;
    if (menu == -1) {
        first = Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0;
        second = Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0;
    } else {
        first = HubMissionActive0;
        second = HubMissionActive1;
    }
    FUN_004df250(STATSPOSY, first, second, alpha, HubArcadeScore);
    i32 text;
    if (GetMenuID() == 0x12) {
        if (g_unk009c20ac == 0 || g_unk009c2144 != 4) {
            return;
        }
        i32 unavailable;
        if (FUN_0061f110(&unavailable, HubArcadeLevels) != NULL || unavailable != 1) {
            return;
        }
        text = g_unk009c51a8;
    } else {
        if (menu != -1 || Arcade_BothPlayersActive() != 0) {
            return;
        }
        if (g_unk00ad1d54 == NULL) {
            return;
        }
        text = *g_unk00ad1d54;
    }
    if (text == -1) {
        return;
    }
    const f64 pulse = (f64)NuSinApprox((u16)(i32)((f64)(NuFmod(g_unk00a90c40, .5f) * 2.0f) * 65536.0)) * .25 + .75;
    SmartTextEx(TTab[text], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize, 0, 255, 0, 0, 1.7f,
                1, NULL, 0, (i32)(pulse * alpha_scaled));
}

struct HubStatsArea {
    char pad0[0x78];
    i16 name_id; // 0x78
    char pad7a[0x84 - 0x7a];
    u8 index; // 0x84
};

struct HubGameAreaSave { // size 0xc
    u8 pad0[3];
    u8 area_complete; // 0x3
    u8 pad4[4];
    f32 challenge_trial_time; // 0x8
};

struct HubGameSave {
    u8 pad0[0x77d8];
    HubGameAreaSave area_save[1]; // 0x77d8
};

struct Unk_lb1x00499ff0_s {
    f32 m[16];
    void CopyFromGlobal();
};

extern u32 g_unk00933178;
extern u32 g_unk0093317c;
extern u8 g_unk00acc8a0[];

void PlaySfx(char *name, struct nuvec_s *position);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

Unk49b2e0Area *VehicleArea_GetCollection(char *area);
extern f32 g_unklb1x009c90bc;
extern i32 g_unk009c2128;
extern f32 g_unklb1x009c90a0;
extern i32 g_unklb1x009c96b0;

enum HubFreePlayMenuMode {
    FREEPLAY_MENU_OPENING,
    FREEPLAY_MENU_CHOOSING,
    FREEPLAY_MENU_CANCELLED,
    FREEPLAY_MENU_CONFIRMED,
    FREEPLAY_MENU_STARTING
};

// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;

struct HubMkPiece {
    nuhspecial_s special;
    numtx_s matrix; // 0x0c
    u8 pad4c[0x66 - 0x4c];
    u8 enabled; // 0x66
    u8 pad67;
};

struct MINIKIT {
    u32 pad0;
    HubMkPiece *pieces; // 4
    u8 piece_count;     // 8
    u8 pad9[3];
    nuhspecial_s shadow; // 0xc
};

struct Unklb1x009c96b4 {
    u8 pad0[0x28];
    f32 f28;
};

// GLOBAL: LEGOINDY 0x00acc8a0
extern u8 HubMissionActive0;
// GLOBAL: LEGOINDY 0x00acc8a1
extern u8 HubMissionActive1;

struct HubLightState {
    i32 d[0xbb];
};

struct HubTerSurface {
    u32 f0;
    u32 flags; // 0x4
    u32 pad8[5];
};

extern u8 g_unk00acc8a0[2];
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
extern u32 g_unklb1x0095f740;
extern u32 g_unklb1x0095f744;
extern u32 g_unklb1x0095f748;
extern u32 g_unklb1x0095f74c;
extern u32 g_unk00933178;
extern u32 g_unk0093317c;
extern i32 g_unklb1x009c96ac;
extern i32 g_unklb1x0095f834;
// GLOBAL: LEGOINDY 0x00acc924
extern char *g_unk00acc924;
extern i32 g_unklb1x009ca990;
extern i32 g_unklb1x009c5974;
extern i16 HubFreePlayModel[2];

void MakeFreePlayModelList(i32 a, i32 b, i32 area, i32 c, i32 d);

struct Unklb1x_49e_860Slot {
    GameObject_s *obj;
    nuhspecial_s sp;
};

struct Unklb1x_49e_860Vec4 {
    f32 x, y, z, w;

    Unklb1x_49e_860Vec4(f32 a, f32 b, f32 c, f32 d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
struct HubUpdateView9114;
// GLOBAL: LEGOINDY 0x00ace838
extern i32 HubArea;
// GLOBAL: LEGOINDY 0x00ace840
extern f32 HubAreaTime;
// GLOBAL: LEGOINDY 0x00ace844
extern i32 HubLastArea;
// GLOBAL: LEGOINDY 0x00ace834
extern f32 HubEpisodeTime;
// GLOBAL: LEGOINDY 0x009c211c
extern i32 HubEpisode;
// GLOBAL: LEGOINDY 0x009c2150
extern f32 HubStatsTime;

struct HubPanelArea {
    u8 pad0[0x7c];
    i32 flags; // 0x7c
    u8 pad80[0x8c - 0x80];
    u16 challenge_trial_time; // 0x8c
    i8 episode_index;         // 0x8e
    u8 pad8f[0xbc - 0x8f];
};

struct HubPanelSave {
    u8 pad0[3];
    u8 area_complete; // 0x03
    u8 pad4[4];
    f32 challenge_trial_time; // 0x08
};

struct HubAreaAnchor {
    u8 pad0[0x1c];
    nuvec_s position; // 0x1c
};

struct HubAreaAnchorRef {
    HubAreaAnchor *anchor;
};

// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubUpdateArea {
    char *area; // 0x00
    u8 pad4[0x20 - 4];
    HubResetAreaData *areadata; // 0x20
    HubResetGizRef *gizmo;      // 0x24
    nuhspecial_s special;       // 0x28
    HubGizmoEntry *buildit;     // 0x34
    HubAreaAnchorRef *anchor;   // 0x38
    u8 pad3c[0x40 - 0x3c];
};

// HubEpisodeInfo_Get's entries, 0x3c bytes each.
struct HubUpdateEpisode {
    i16 episode; // 0x00
    u16 output;  // 0x02
    u8 pad4[0x14 - 4];
    u8 b14; // 0x14
    u8 pad15[0x18 - 0x15];
    struct AreaListlb1x00648de0 *areas; // 0x18
    HubResetGizRef *gizmo;              // 0x1c
    nuhspecial_s special;               // 0x20
    u8 pad2c[0x3c - 0x2c];
};

struct HubLight {
    u8 pad0[4];
    u8 on; // 0x04
    u8 pad5[0x30 - 5];
    f32 f30;
    f32 f34;
    u8 pad38[0x48 - 0x38];
    nuvec_s colour; // 0x48
};

struct HubUpdateView9114 {
    u8 pad0[0x28];
    f32 f28;
};

struct HubCustomiserSlot {
    i32 words[15];
};

struct HubAreaFlagsEntry {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xbc - 0x80];
};

struct HubPlayerPad {
    u8 pad0[4];
    i32 held; // 0x04
    u8 pad8[0x28 - 8];
    f32 stick; // 0x28
};

// GLOBAL: LEGOINDY 0x00aab2d8
extern i32 COMPLETIONPOINTS;

#define HUB_SAVE_AREA(area, field) (*(u8 *)(g_unklb1x009c59cc + (area) * 12 + 0x77d8 + (field)))
#define HUB_IS_PLAYER(object) ((object) != 0 && ((object)->flags1fc & 0x80))
struct LEVELDATA;

LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx);

void ReleaseTakeOver(GameObject_s *object, i32 a);

extern GameObject_s *Player[8];

// from saga-pc legogame/legoapi_tag.cpp
// FUNCTION: LEGOINDY 0x004a6330
void ReleaseAllTakeOvers(void) {
    i32 index;
    for (index = 0; index < 8; ++index) {
        if (Player[index] != NULL) {
            ReleaseTakeOver(Player[index], 0);
        }
    }
}

void TakeOverGameObject2(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera);

void TakeOver2GetIn(GameObject_s *rider, GameObject_s *vehicle);

// from saga-pc legogame/legoapi_tag.cpp
// FUNCTION: LEGOINDY 0x004a67a0
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate) {
    if (immediate != 0) {
        TakeOverGameObject2(rider, vehicle, blend_camera);
    } else {
        TakeOver2GetIn(rider, vehicle);
    }
}

// FUNCTION: LEGOINDY 0x004a7ce0
static f32 NuSinApprox(i32 angle);
extern i32 Text_Language;

// from lb1 legogame/credits_unk.cpp
struct Unk4a64e0Entry {
    i16 id;
    u8 b2;
    u8 b3;
};

extern Unk4a64e0Entry g_unk009c30f8[];

extern i32 g_unk009c3d08;

extern i16 g_unk00aadf90[];

// from lb1 legogame/credits_unk.cpp
// FUNCTION: LEGOINDY 0x004a7e90
static i32 Unk_AddCreditEntry(i32 id, u8 flag) {
    i32 count;
    i32 i;
    if (id == -1) {
    full:
        return 0;
    }
    count = g_unk009c3d08;
    if (count >= 0x30) {
        goto full;
    }
    if (count < 2) {
        g_unk00aadf90[count] = (i16)id;
    }
    for (i = 0; i < count; i++) {
        if (g_unk009c30f8[i].id == id) {
            return 0;
        }
    }
    g_unk009c30f8[count].id = (i16)id;
    g_unk009c30f8[count].b2 = 1;
    g_unk009c30f8[count].b3 = flag;
    count++;
    g_unk009c3d08 = count;
    g_unk009c30f8[count].id = -1;
    return 1;
}

i32 Unk_InlineUser_004a7e90(i32 id, u8 flag) {
    return Unk_AddCreditEntry(id, flag);
}

// FUNCTION: LEGOINDY 0x004a87a0
static void Titles_GetName(char *name, char *name2) {
    switch (Text_Language) {
        case 5:
            NuStrCpy(name, "titles_french");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_french");
            }
            break;
        case 4:
            NuStrCpy(name, "titles_german");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_german");
            }
            break;
        case 7:
            NuStrCpy(name, "titles_italian");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_italian");
            }
            break;
        case 6:
            NuStrCpy(name, "titles_spanish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_spanish");
            }
            break;
        case 10:
            NuStrCpy(name, "titles_danish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_danish");
            }
            break;
        default:
            if (Text_Language == 3) {
                NuStrCpy(name, "titles_us");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_us");
                }
            } else {
                NuStrCpy(name, "titles_uk");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_uk");
                }
            }
            break;
    }
}

void Unk_InlineUser_004a87a0(char *name, char *name2) {
    Titles_GetName(name, name2);
}
