// legogame/hub_unk.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/numtl.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

#include "lb1/gameapi/timer_unk.h"

enum HubSwitchMode {};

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

Unk_00491980_s *Unk_00491980_s::Get() {
    return this;
}

i32 Unk_00491990(i32 i) {
    return Customiser_GetSlotState_005f2af0(i) == 2;
}

i32 Hub_AnyCustomiserSlotState2() {
    return Customiser_GetSlotState_005f2af0(0) == 2 || Customiser_GetSlotState_005f2af0(1) == 2;
}

struct Unk_00491b10_s {
    u8 unk_00[0x30];
    i32 mode; // 0x30, 1 = interactive, 2 = playback
    i32 IsInteractiveMode() const;
    i32 IsPlaybackMode() const;
};

i32 Unk_00491b10_s::IsInteractiveMode() const {
    return mode == 1;
}

i32 Unk_00491b10_s::IsPlaybackMode() const {
    return mode == 2;
}

struct Unk_00491b60_s {
    u8 unk_00[0x390];
    i32 state; // 0x390
    i32 IsState1();
    i32 IsState2();
    i32 IsState3();
    i32 IsState4();
    i32 IsState1Or2();
    i32 IsState3Or4();
};

// from lb1 legogame/unk_00679840.cpp
i32 Unk_00491b60_s::IsState1() {
    return state == 2;
}

struct Unk_lb1x00492f80_s {
    u8 unk_00[0x954];
    i32 value; // 0x954
    i32 Get();
};

bool Hub_HasUnk009c2134() {
    return g_unk009c2134 != 0;
}

struct HubAreaEntry {
    i32 active;
    u8 pad4[0x40 - 0x4];
    i32 *key;
    u8 pad44[0x4c - 0x44];
};
typedef struct HUBAREAINFO_s HUBAREAINFO;
HUBAREAINFO_s *HubAreaInfo_Get(void);

// from lb1 legogame/hub_unk.cpp
extern "C" i32 Hub_BonusBuildIt(i32 key) {
    HubAreaEntry *e = (HubAreaEntry *)HubAreaInfo_Get();
    if (e && e->active) {
        do {
            if (e->key && *e->key == key) {
                return 1;
            }
            e++;
        } while (e->active);
    }
    return 0;
}

struct HubE64 {
    int a;
    u8 pad4[0x40 - 0x4];
    void **p40;
    u8 pad44[0x4c - 0x44];
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern "C" GAMESAVE_s Game;
struct GIZBUILDIT_s;
void FUN_00611030(GIZBUILDIT_s *buildit);
extern GIZMO_s *g_unk009c3238[12];

extern u8 g_unk009ad3c8;

// from lb1 legogame/hub_unk.cpp
void HubBuildits_Update() {
    int i = 0;
    int bit = 0;
    HubE64 *info = (HubE64 *)HubAreaInfo_Get();
    if (info != 0 && info[0].a != 0) {
        do {
            void **q = info[i].p40;
            if (q != 0) {
                if (g_unk009ad3c8 & (1 << bit)) {
                    FUN_00611030((GIZBUILDIT_s *)(*q));
                }
                bit++;
            }
            i++;
        } while (info[i].a != 0);
    }
    if (g_unk009ad3c8 & 0x80) {
        if (g_unk009c3238[0] != 0) {
            FUN_00611030(*(GIZBUILDIT_s **)g_unk009c3238[0]);
        }
    }
}

extern void *g_unklb1x009c971c;
extern "C" i32 FreePlay;
extern char *LDataList;
extern char *ADataList;
extern "C" char *EDataList;
extern char *CurLevelData;
extern char *PrevLevelData;

void HubSelectLevelFromEvent(void) {
    if (FreePlay == 0 && CurLevelData[0xab] != -1 && *(ADataList + CurLevelData[0xab] * 0xbc + 0x8f) == 0 && CurLevelData[0xaa] != -1 &&
        *(i32 *)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) != 0) {
        PrevLevelData = CurLevelData;
        CurLevelData = LDataList + *(i16 *)(*(char **)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) + 0x60) * 0x150;
    }
}

extern i32 g_unklb1x009c9f68;
extern i32 g_unklb1x009ca990;
extern f32 g_unk00ac16a4;

extern "C" void *NewCutScene(void *info, void *system, char *name, i32 extra);

extern "C" void BackupMenu(void);

enum HubFadeType { HUBFADE_3 = 3, HUBFADE_6 = 6 };

struct HubFadeSystem {
    u32 direction; // 0x00
    f32 fade;      // 0x04
    i32 SetFade(HubFadeType const &type, u32 frames);
    void SetStage(char stage);
};

extern "C" HubFadeSystem FadeSys;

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
        if (GameMenuLevel != 0) {
            do {
                BackupMenu();
            } while (GameMenuLevel != 0);
        }
    } else {
        g_unklb1x009ca990 = 1;
        HubFadeType t = HUBFADE_6;
        FadeSys.SetFade(t, 2);
        FadeSys.SetStage(2);
        g_unk00ac16a4 = 1.0f;
        g_unklb1x0095f834 = 1;
    }
}

void Arcade_AIKilled(i32);

void Arcade_PlayerKilled(i32 player_index, i32 extra);
extern "C" i32 Arcade;

#include <stddef.h>

extern "C" void ResetForceBack(void);

extern "C" void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type);
extern f32 HubForceBackRadius;
extern NUVEC HubForceBackPosition;

i32 Arcade_BothPlayersActive(void);

extern "C" i32 GetMenuID();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/hub.cpp

struct HubAreaHdr {
    i32 active;
    u8 pad4[0x40 - 0x4];
    i32 *key;
    u8 pad44[0x4c - 0x44];
};

extern "C" char *CDataList;

extern "C" i32 Collection_Got(i32 id);
extern TIMER JoinInTimer;
extern const char *g_unk00accd88;
extern "C" char DoorExitName[];
extern f32 g_unk00ac16a0;
extern i32 bonusmodearcade;
extern i32 g_unklb1x009cac58;

void MenuReset(void);

void ResetTimer(TIMER_s *timer, f32 reset_time);

extern "C" i32 StartDoorPositions(void);

extern "C" void NewGameMode();

struct HubSpecialView {
    u8 pad0[0x14 - 0x0];
    void **specials;        // 0x14
    HubSpecialView *parent; // 0x18
    u8 pad1c[0x6c - 0x1c];
    u8 count; // 0x6c
    u8 pad6d[0x70 - 0x6d];
};

struct HubGizmoEntry {
    HubSpecialView *view;
};

struct HubE70 {
    int a;
    u8 pad4[0x40 - 0x4];
    HubGizmoEntry *p40;
    u8 pad44[0x4c - 0x44];
};

void FUN_lb1x004935c0() {
    MenuReset();
    ResetTimer(&JoinInTimer, 0.0f);
    NuStrCpy(DoorExitName, g_unk00accd88);
    StartDoorPositions();
    NewGameMode();
    g_unk00ac16a0 = 1.0f;
    bonusmodearcade = 0;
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

        struct {
            u16 active_7a : 1;
        };
    }; // 0x7a
} GIZBUILDIT;

extern "C" void NuSpecialSetVisibility(nuhspecial_s_491c50 *, i32);

// from saga-pc legogame/hub.cpp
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

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 b);
void Hub_SetSpecialsVisible(HubSpecialView *obj, i32 limit);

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

extern "C" MENU_491e00 *NewMenu(i32 menu_id, i32 remember, i32 argument);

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

extern "C" char DoorExitName[64];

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
extern "C" void WipeBackToHub(void) {
    NewMenu(-1, -1, -1);
    ResetTimer(&(*(TIMER_491e00 *)&JoinInTimer), 0);
    NuStrCpy(DoorExitName, Door_Last->name);
    StartDoorPositions();
    NewGameMode();
    bonusmodearcade = 0;
    HubMainRenderTimeHack = 1;
}

extern i32 g_unk009c20c0;
extern i32 g_unk009c20b4;

// from lb1 legogame/hub_unk.cpp
static void HubInitSelectMode() {
    i32 area = *(char *)(((char *)LDataList) + hub_new_level * 0x148 + 0xab);
    if ((*(i32 *)((char *)ADataList + area * 0xac + 0x7c) & 0x1000) == 0 && *(char *)((char *)&Game + area * 16 + 0x782f) != 0) {
        g_unk009c20c0 = 1;
    } else {
        g_unk009c20c0 = 0;
    }
    g_unk009c20b4 = 0;
}

struct HubMenuLevel {
    u8 pad0[0xab - 0x0];
    char area_index;
    u8 padac[0x148 - 0xac];
};

struct HubMenuAreaSave { // size 16
    u8 done[2];
    u8 open;
    u8 area_complete;
    u8 minikit_order;
    u8 minikit_count;
    u8 minikit_complete;
    u8 flags;
    u8 pad8[4];
    f32 challenge_time; // 0xc
};

struct HubMenuEpisodeSave { // size 0xc
    f32 superstory_time_limit;
    i32 superstory_score_target;
    u8 superstory_complete; // 0x8
    u8 pad9[3];
};

struct HubMenuGame {
    u8 pad0[0x782c];
    HubMenuAreaSave area_save[72];
    HubMenuEpisodeSave episodes[6]; // 0x7cac
};

extern i16 g_unk009c59c0;
extern i16 g_unk009c59c8;
extern i16 g_unk009c59d0;
extern i16 g_unk009c59d8;
extern i16 g_unk009c59e0;
extern i16 g_unk009c59e8;

extern i16 g_unk009c529c;
extern i16 g_unk009c5288;

struct HubMenuArea {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0xac - 0x80];
};

extern i16 g_unk009c528c;
extern i32 g_unk00aab330;
extern i16 g_unk009c5150;
extern f32 HubSelectMenuY;
extern i32 g_unk009c20c0;
extern "C" i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" char **TTab;

// from lb1 legogame/hub_unk.cpp
void HubDrawSelectModeMenu(i32 selected, f32 alpha) {
    const i32 area = ((HubMenuLevel *)LDataList)[hub_new_level].area_index;
    const i32 complete = ((HubMenuGame *)&Game)->area_save[area].area_complete;
    i32 ids[10];
    i32 opacity[10];
    i32 count;
    ids[0] = complete != 0 ? g_unk009c529c : g_unk009c5288;
    opacity[0] = 128;
    count = 1;
    if ((((HubMenuArea *)(char *)ADataList)[area].flags & 0x1000) == 0) {
        ids[1] = g_unk009c528c;
        opacity[1] = complete != 0 ? 128 : 32;
        count = 2;
        if (g_unk00aab330 != 0 && (((HubMenuArea *)(char *)ADataList)[area].flags & 0x10) != 0) {
            ids[2] = g_unk009c5150;
            opacity[2] = opacity[1];
            count = 3;
        }
    }
    f32 y = (f32)(HubSelectMenuY - (count - 1) * -0.20000000298023224 * 0.5);
    for (i32 i = 0; i < count; ++i) {
        i32 red;
        i32 green;
        i32 blue;
        if (selected != 0 && g_unk009c20c0 == i) {
            if (menu_flash != 0) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
            }
        } else {
            red = MENUENTRYR;
            green = MENUENTRYG;
            blue = MENUENTRYB;
        }
        SmartTextEx(TTab[ids[i]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, blue, 1.7f, 1, NULL, 0, (i32)(opacity[i] * alpha));
        y = (f32)(y - 0.20000000298023224);
    }
}

extern f32 HubArcadeMenuY;

struct HubArcadeEntry {
    i16 *text;
    i8 index;
    u8 count;
};

extern HubArcadeEntry HubArcadeEntries[5];
extern char **HubArcadeLevels[];

struct HubArcadeMode {
    i16 *text;
    u32 target;
    u32 unk8;
};

extern HubArcadeMode Arcade_Mode[7];
extern "C" void Text_MakeScore(u32 score, char *text);
extern i32 HubArcadePointGoals[5];
extern "C" i16 tOFF;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern i16 g_unk009c51e0;
extern "C" i16 g_unk009c5258;
extern "C" i16 g_unk009c5248;
extern i32 HubArcadeScore[2];
struct ArcLevel;
ArcLevel *FUN_0061f110(int *out, ArcLevel **tbl[]);
extern i32 g_unk009c2144;

struct OPTIONSSAVE_s { // size 0xd
    u8 rumble[2];
    u8 dolby_surround;
    u8 sfx_volume;    // 0x3
    u8 music_volume;  // 0x4
    u8 master_volume; // 0x5
    u8 music_enabled; // 0x6
    u8 option7[4];    // 0x7
    u8 widescreen;    // 0xb
    u8 brightness;    // 0xc
};

// from lb1 legogame/hub_unk.cpp
void HubDrawArcadeMenu(i32 selected, f32 alpha) {
    const i32 full_opacity = (i32)(alpha * 128.0);
    f32 y = (f32)(HubArcadeMenuY - -0.3499999940395355);
    for (i32 i = 0; i < 5; ++i, y = (f32)(y - 0.17499999701976776)) {
        i32 opacity = full_opacity;
        char text[100];
        char number[32];
        if (HubArcadeEntries[i].text != NULL) {
            NuStrCpy(text, TTab[*HubArcadeEntries[i].text]);
        } else {
            text[0] = 0;
        }
        switch (i) {
            case 0: {
                if (text[0] != 0) {
                    NuStrCat(text, ": ");
                }
                char *area = *HubArcadeLevels[HubArcadeEntries[i].index];
                if (area != NULL && *(u16 *)(area + 0x78) != 0 && TTab[*(i16 *)(area + 0x78)] != NULL) {
                    NuStrCat(text, TTab[*(i16 *)(area + 0x78)]);
                } else {
                    NuStrCat(text, "?");
                }
                if (((HubMenuGame *)&Game)->area_save[*(u8 *)(area + 0x80)].open == 0) {
                    opacity /= 3;
                }
                break;
            }
            case 1: {
                if (text[0] != 0) {
                    NuStrCat(text, ": ");
                }
                char *mode_name = TTab[*Arcade_Mode[HubArcadeEntries[i].index].text];
                if (mode_name != NULL) {
                    NuStrCat(text, mode_name);
                } else {
                    NuStrCat(text, "?");
                }
                if (Arcade_Mode[HubArcadeEntries[i].index].target > 0) {
                    NuStrCat(text, " (");
                    Text_MakeScore(Arcade_Mode[HubArcadeEntries[i].index].target, number);
                    NuStrCat(text, number);
                    NuStrCat(text, ")");
                }
                break;
            }
            case 2: {
                NuStrCat(text, ": ");
                const i32 target = HubArcadePointGoals[HubArcadeEntries[i].index];
                if (target == 0) {
                    NuStrCat(text, TTab[tOFF]);
                } else {
                    sprintf(number, "%i", target);
                    NuStrCat(text, number);
                    if (TTab[g_unk009c51e0] != NULL) {
                        NuStrCat(text, " ");
                        NuStrCat(text, TTab[g_unk009c51e0]);
                    }
                }
                break;
            }
            case 3:
                NuStrCat(text, ": ");
                NuStrCat(text, TTab[HubArcadeEntries[i].index == 0 ? g_unk009c5258 : g_unk009c5248]);
                if (HubArcadeScore[0] == 0 && HubArcadeScore[1] == 0) {
                    opacity /= 3;
                }
                break;
            case 4:
                if (((void *(*)(int *, char ***))FUN_0061f110)(NULL, HubArcadeLevels) == NULL) {
                    opacity /= 3;
                }
                break;
        }
        i32 red;
        i32 green;
        i32 blue;
        if (selected != 0 && g_unk009c2144 == i) {
            if (menu_flash != 0) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
            }
        } else {
            red = MENUENTRYR;
            green = MENUENTRYG;
            blue = MENUENTRYB;
        }
        SmartTextEx(text, 0.0f, y, 1.0f, .7f, .7f, .7f, 0, red, green, blue, 1.7f, 1, NULL, 0, opacity);
    }
}

extern f32 HubArcadeMenuY;

extern HubArcadeEntry HubArcadeEntries[5];
extern char **HubArcadeLevels[];

extern HubArcadeMode HubArcadeModes[7];
void Text_MakeScore(u32 score, char *text);
extern i32 HubArcadePointGoals[5];
extern i16 tOFF;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern i16 g_unk009cd828;
extern i16 g_unk009c5258;
extern i16 g_unk009c5248;
extern i32 HubArcadeScore[2];
struct ArcLevel;
ArcLevel *FUN_00648170(int *out, ArcLevel **tbl[]);
extern i32 g_unk009c9170;

void fun_lb1x00476210() {
    if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
        SetForceBack(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
    } else {
        ResetForceBack();
    }
}

// from saga-pc legogame/hub.cpp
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

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" i32 menu_flash;
extern "C" i16 g_unk009c5140;
extern "C" char **TTab;

// from saga-pc legogame/hub.cpp
extern "C" void PlaySfx(char *name, struct nuvec_s *position);
extern "C" char *NewLData;

void Unk_00492b20(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        NewLData = (char *)WORLD->current_level;
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", NULL);
        BonusWinFlag = 1;
    }
}

extern i32 g_unk009c2144;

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

extern u8 net_recievedFreePlayList;
extern i8 net_FreePlayModelCount;
extern APICHARACTERMODELLIST NetFreePlayModelList[];
extern APICHARACTERMODELLIST FreePlayModelList[];
extern APICHARACTERMODELLIST fplist[];
static i32 fpcount;
extern "C" i32 NextArea_FreePlay;

// from saga-pc legogame/hub.cpp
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

struct HubFreeLevel { // size 0x148
    u8 pad0[0xab];
    i8 area_index; // 0xab
    u8 padac[0x148 - 0xac];
};

struct HubFreeArea { // size 0xac
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xac - 0x80];
};

struct HubFreeChar { // size 0x48
    u32 unknown_00;
    u32 model_flags; // 0x4
    u8 pad8[0x48 - 8];
};

// from lb1 legogame/hub_unk.cpp
static void Hub_MakeFreePlayList(i32 first_model, i32 second_model) {
    fpcount = 0;
    const i32 area = ((HubFreeLevel *)LDataList)[hub_new_level].area_index;
    MakeFreePlayModelList(first_model, second_model, area, -1, 1);
    if ((((HubFreeArea *)(char *)ADataList)[area].flags & 5) == 5) {
        for (i32 index = 0; index < FreePlayModelCount; ++index) {
            const i32 model = FreePlayModelList[index].model_id;
            if ((((HubFreeChar *)CDataList)[model].model_flags & 0x4000000) == 0 ||
                InCollectList_Index(model, (struct CollectEntry_s *)MiniKitCollection.list, MiniKitCollection.count) == -1 ||
                model == PlayerList[0] || model == PlayerList[1] || Collection_Got(model) == 0) {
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
                if ((((HubFreeArea *)(char *)ADataList)[area].flags & 1) != 0) {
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

extern "C" f32 FRAMETIME;
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 HubIconWibbleRate[4];

// from saga-pc legogame/hub.cpp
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

struct CollectEntry_s {
    i16 id;
    char pad2[0x1c - 2];
};

extern u8 MissionPacket[];
extern f32 g_unk0091146c;
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern f32 g_unk009c26b8[2];
extern f32 g_unk00913980;
extern i32 g_unk009c2120[2];
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
extern f32 MissionPlayerIconSize;

// from lb1 legogame/hub_unk.cpp
static void HubDrawIconCursors(HubCursorCollection *collection, i32 active_cursors, f32 alpha, f32 scale) {
    if (alpha <= 0.0f || scale < -0.0f) {
        return;
    }
    f32 z = 0.0f;
    for (i32 player = 1; player >= 0; --player) {
        const i32 wibble = player << 1;
        i32 model = HubFreePlayModel[player];
        i32 index = InCollectList_Index(model, (CollectEntry_s *)collection->list, collection->count);
        if (index == -1) {
            continue;
        }
        if (!Collection_Got(model)) {
            model = -1;
        }
        const i32 frame = player != 0 ? 0xcf : 0xd0;
        if (active_cursors != 0 && ((u8 *)MissionPacket)[player] != 0) {
            z = (f32)(z - 0.0024999999441206455);
            f32 size = g_unk0091146c;
            f32 amount;
            if ((u8 *)Game_OptionsSave != NULL && ((u8 *)Game_OptionsSave)[0xb] != 0) {
                size = (f32)(g_unk0091146c * 0.875);
            }
            size = (f32)(size * (collection->scale / 0.675000011920929));
            if (g_unk009c26b8[player] > 0.0f) {
                amount = g_unk009c26b8[player] / g_unk00913980;
                if (g_unk009c2120[player] == 0) {
                    amount = 1.0f - amount;
                }
                size = (f32)(size * (1.0 - (NuSinApprox(0x4000 - (i32)(amount * -32768.0)) + 1.0) * 0.5));
            } else if (g_unk009c2120[player] != 0) {
                size = 0.0f;
            }
            size *= scale;
            if (size > 0.0f) {
                amount = (f32)((collection->scale / 0.675000011920929) * (f64)0.01f);
                DrawCharIcon(model, collection->list[index].grid_x + amount * NuSinApprox(HubIconWibbleAngle[wibble]),
                             collection->list[index].grid_y + amount * NuSinApprox(HubIconWibbleAngle[wibble + 1]), z, size, frame, alpha,
                             alpha, 1, NULL);
            }
        } else {
            DrawCharIcon(model, collection->list[index].grid_x, collection->list[index].grid_y, 0.0f,
                         collection->scale * MissionPlayerIconSize * scale, frame, alpha, alpha, 1, NULL);
        }
    }
}

void Unk_InlineUser_004942f0(HubCursorCollection *collection, i32 active_cursors, f32 alpha, f32 scale) {
    HubDrawIconCursors(collection, active_cursors, alpha, scale);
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
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/gamelib/listman.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "nu2api/nucore/nuvuvectype.h"
struct AREADATA_s;
struct COLLECTION_s;
struct LEVELDATA;

LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx);

int DivCeil(int a, int b);

void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count, f32 interval, f32 elapsed);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void InitChallenge(i32 area);

extern "C" float SeekLinearF(float current, float target, float step);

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
extern i32 fpcount;
extern i32 g_unklb1x009c96ac;
extern i32 g_unklb1x009c5974;
extern i32 g_unk00ad1d40[2];

// from saga-pc legogame/hub.cpp
void Unk_00493790(void) {
    HubFreePlayCollection *collection;
    const i32 area = g_unklb1x009c96b0;
    if (*(u8 *)(ADataList + area * 0xac + 0x7c) & 1) {
        collection = (HubFreePlayCollection *)VehicleArea_GetCollection((AREADATA_s *)(ADataList + area * 0xac));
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
                    if (GamePadStorage[player].bound_pad->digital_buttons_pressed & g_unk00933178) {
                        select = 1;
                    } else if (GamePadStorage[player].bound_pad->digital_buttons_pressed & g_unk0093317c) {
                        cancel = 1;
                    } else if (g_unk009c2120[player] == 0) {
                        const u32 held = GamePadStorage[player].left_held | GamePadStorage[player].buttons_held;
                        const u32 pressed = GamePadStorage[player].left_pressed | GamePadStorage[player].buttons_pressed;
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
                                    GameAudio_PlaySfx(0x39, NULL, 0, 0);
                                }
                                break;
                            case 0:
                                if (g_unklb1x009c96b8[player] <= 0.0f && g_unk009c2120[player] == 0) {
                                    const i32 model = collection->list[g_unklb1x009c9174[player]].id;
                                    if (Collection_Got(model) != 0) {
                                        g_unk009c2120[player] = 1;
                                        g_unklb1x009c96b8[player] = g_unklb1x0093f584;
                                        GameAudio_PlaySfx(0x39, NULL, 0, 0);
                                    } else {
                                        GameAudio_PlaySfx(0x3b, NULL, 0, 0);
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
                                    GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                                }
                                break;
                            case 1:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    g_unklb1x009c9104[player] = 0.0f;
                                    g_unk009c2120[player] = 0;
                                    g_unklb1x009c96b8[player] = g_unklb1x0093f584;
                                    GameAudio_PlaySfx(0x3a, NULL, 0, 0);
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
                        GameAudio_PlaySfx(0x38, NULL, 0, 0);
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
                fpcount = 0;
                GameAudio_PlaySfx(0x3a, NULL, 0, 0);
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
                        InitChallenge(*(i8 *)(NewLData + 0xab));
                    }
                } else if (g_unklb1x009c96ac == 1 && bonusmodearcade != 0) {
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

void FUN_00494630(WORLDINFO_s *wi, i32 unused) {
    Customiser::LoadAll(wi);
}

// Raw view of the hub's WORLDINFO_s: only what the mini-kit code touches.
struct HubMkLevel {
    u16 pad0[0x62 / 2];
    i16 id; // 0x62
};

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

struct HubMkWorld {
    u32 pad0[0x12c / 4];
    HubMkLevel *current_level; // 0x12c
    u8 pad130[0x2998 - 0x130];
    MINIKIT **minikits; // 0x2998, one per area
    u8 pad299c[0x2ad8 - 0x299c];
    void *gizmo_sys; // 0x2ad8
    u32 pad2adc[(0x2bf0 - 0x2b10) / 4];
    f32 *area_entries; // 0x2bbc, 0x80 bytes per area
};

extern "C" i32 AREACOUNT;
extern LEVELDATA_s *BatcaveLevels[6];
struct nulstnode_s *bgGetProcActive(void);

struct StreamState00ab39d0 {
    i32 abort;   // 0x0
    f32 timer;   // 0x4
    i32 target;  // 0x8
    i32 current; // 0xc, waiting_for_level
};

extern StreamState00ab39d0 g_unk00aae250;
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *end, i32 unused);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *end);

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

extern "C" i32 AREACOUNT;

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

struct HubAreaInfo95f40 {
    u32 pad0[0xe];
    u8 pad38[0x44 - 0x38];
    HubAreaBoxRef *gizmo; // 0x44
    HubPosHolder *holder; // 0x48
};

HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
extern "C" void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
extern "C" const f64 GameObjectNearFloorNoFloorHeight;
extern "C" i32 ShadowInfo(void);

// from lb1 legogame/hub_unk.cpp
void Unk_004947d0(HubMkWorld *w) {
    HubAreaEnt *e = (HubAreaEnt *)w->area_entries;
    i32 i;
    if (e != 0 && (i = 0, 0 < AREACOUNT)) {
        do {
            HubAreaInfo95f40 *info = (HubAreaInfo95f40 *)HubAreaInfo_FindFromAreaIndex(i);
            u32 *p;
            i32 ang;
            f32 h;
            e->y = 2000000.0f;
            e->f0c = 0.0f;
            e->f10 = 0.0f;
            e->shadow = -1;
            if (info != 0 && info->gizmo != 0) {
                HubAreaBox *b = info->gizmo->box;
                ang = NuAtan2D(b->a1c - b->a10, b->a24 - b->a18) + 0x8000;
            } else {
                ang = qrand();
            }
            e->ang = (i16)ang;
            if (g_unk009c2134 == 0 && info != 0) {
                if (info->gizmo != 0) {
                    p = (u32 *)GizmoGetPos((GIZMOSYS_s *)w->gizmo_sys, (GIZMO_s *)info->gizmo);
                    if (p != 0) {
                        ((u32 *)e)[0] = p[0];
                        ((u32 *)e)[1] = p[1];
                        ((u32 *)e)[2] = p[2];
                    }
                } else if (info->holder != 0) {
                    p = (u32 *)(info->holder->pos + 3);
                    ((u32 *)e)[0] = p[0];
                    ((u32 *)e)[1] = p[1];
                    ((u32 *)e)[2] = p[2];
                }
            }
            h = GameShadow(0, (nuvec_s *)e, 5.0f, -1);
            if (h != GameObjectNearFloorNoFloorHeight) {
                e->y = h;
                e->shadow = (i8)ShadowInfo();
                if (e->shadow < 0 || e->shadow >= 0x20) {
                    e->shadow = -1;
                }
            }
            e->r14 = qrand();
            e->r1c = qrand();
            e->r24 = qrand();
            e->r2c = qrand();
            e->r18 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r20 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r28 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r30 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 10922.0 + 10922.0);
            e->f74 = 0.0f;
            e->f6c = 0.0f;
            e->f78 = 0.0f;
            e->s3a = e->ang;
            e->f70 = 0.0f;
            e->s36 = 0;
            e->s38 = 0;
            e->b3d = 0;
            e->b3c = 0;
            i++;
            e++;
        } while (i < AREACOUNT);
    }
}

struct HubMiniKit {
    nuvec_s position;
    f32 scale;
    f32 scale_target;
    i32 phase_x_14;
    i32 phase_x;
    i32 rate_x;
    i32 phase_y;
    i32 rate_y;
    i32 phase_z;
    i32 rate_z;
    i32 phase_rotation;

    union {
        i32 rate_rotation;

        struct {
            u8 pad34_36[0x2];
            u16 rotation_velocity_36;
        };
    };

    u16 rotation;
    u16 rotation_velocity;

    union {
        u16 tilt;

        struct {
            u8 pad3c_3d[0x1];
            u8 target_count_3d;
        };
    };

    u16 target_rotation;
    u8 displayed_count;
    u8 target_count;
    i8 shadow_surface;
    u8 pad43[0x44 - 0x43];

    union {
        struct {
            nuvec_s center;
            nuvec_s min;
            nuvec_s max;
        };

        struct {
            u8 pad44_4c[0x8];
            nuvec_s min_4c;
            nuvec_s max_58;
            f32 radius_64;
        };
    };

    f32 radius;
    f32 height;
    f32 offset_x;
    f32 offset_z;
    f32 velocity_x;
    f32 velocity_z;
    f32 glow;
};

extern f32 g_unk0096685c;

// from lb1 legogame/hub_unk.cpp
// index in eax in the original.

extern i32 g_unk009c26f4;
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
extern i32 HubMiniKitArea;

// from lb1 legogame/hub_unk.cpp
i32 Unk_00494c70(void) {
    if (g_unk009c2134 != 0) {
        return g_unk009c26f4;
    }
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(HubMiniKitArea);
    if (info) {
        return *(i32 *)((char *)info + 0x48);
    }
    return 0;
}

struct MINIKIT;

struct GameObject_s;

struct nuhspecial_s;

void Unk_00494cb0(void) {
}
struct nuhspecial_s;

i32 Unk_00494cc0(void) {
    return GetMenuID();
}

extern i32 g_unk009c2738;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 g_unk00938a94;
extern f32 g_unk00911418;
extern struct TIMER_s g_unk00a90c38;
extern const f32 g_unk0081e574;
extern f32 g_unk00938a8c;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);
extern f32 g_unk00938a90;
extern f32 g_unk00938a98;

// from lb1 legogame/hub_unk.cpp
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha) {
    char buf[128];
    u16 ang;
    f32 v;
    const i32 idx = g_unk009c2738 != 0 ? 0xfc : 0xf8;
    g_unk009c2738 = 0;
    if (total == 1) {
        NuStrCpy(buf, count == total ? "$" : "X");
    } else {
        sprintf(buf, "%i/%i", count, total);
    }
    Text3DEx(buf, x, y, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
    ang = (u16)(i32)((f64)NuFmod(g_unk00a90c38.time_elapsed, g_unk0081e574) * 0.25 * 65536.0);
    v = NuSinApprox((i32)(alpha * 16384.0)) * g_unk00938a8c;
    DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, v, v, v, (u16)(i32)(NuSinApprox(ang * 2) * 1820.0), ang, 0,
                             (nuhspecial_s *)((char *)WORLD->lev_objs + idx * 16), 2);
    if (idx == 0xf8) {
        char *p = (char *)WORLD->lev_objs;
        if (*(u8 *)(p + 0xf9e) != 0) {
            DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, v, v, v, 0, 0,
                                     (u16)(i32)((f64)(NuFmod(GameTimer.time_elapsed, 15.0f)) / 15.0 * -65536.0),
                                     (nuhspecial_s *)(p + 0xf90), 2);
        }
        p = (char *)WORLD->lev_objs;
        if (*(u8 *)(p + 0xfae) != 0) {
            DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, v, v, v, 0, 0,
                                     (u16)(i32)((f64)(NuFmod(GameTimer.time_elapsed, 15.0f)) / 15.0 * 65536.0), (nuhspecial_s *)(p + 0xfa0),
                                     2);
        }
    }
}

// TCS layout, from saga-pc legoapi/core/input/timer.h
extern struct TIMER_s g_unk00a90c38;
extern const f32 g_unklb1x008513fc;
extern f32 PANEL_REDBRICKSCALE;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);
extern f32 g_unk00938a90;
extern f32 g_unk00938a98;
extern "C" int sprintf(char *buf, const char *fmt, ...);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 g_unk00938a94;
extern f32 g_unk00911418;

// from lb1 legogame/hub_unk.cpp
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total) {
    char text[32];
    u16 rotation = (u16)(i32)((f64)NuFmod(g_unk00a90c38.time_elapsed, g_unklb1x008513fc) * 0.25 * 65536.0);
    f32 scale = NuSinApprox((i32)(alpha * 16384.0)) * PANEL_REDBRICKSCALE;
    if (object != -1) {
        DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, scale, scale, scale,
                                 (u16)(-910 - (i32)(NuSinApprox(rotation * 2) * -1820.0)), rotation, 0,
                                 (nuhspecial_s *)((char *)WORLD->lev_objs + object * 16), 2);
    }
    if (count > -1 && total > -1) {
        if (total == 1) {
            NuStrCpy(text, count == total ? "$" : "X");
        } else {
            sprintf(text, "%i/%i", count, total);
        }
        Text3DEx(text, x, y, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
    }
}

struct HubWmArea {
    u32 pad0[0x60 / 4];
    i16 levels[0xe];
    u32 pad7c;
    u8 area; // 0x80
    u8 pad81[0x84 - 0x81];
};

struct HubWmDisp {
    u32 pad0[0x954 / 4];
    HubWmArea *sel; // 0x954
};
class InteractiveDisplay;

struct InteractiveDisplayManager {
    static HubWmDisp *IsDisplayOfClassInteractiveMode(char const *name);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
};

extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
i32 Episode_CountOpenAreas(i32 episode, i32 area);
extern i32 g_unk00aab2e0;
extern f32 *HubAreaPanelX;
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);
extern f32 HubEpisodeTitleY;
extern i16 g_unk009c5288;
extern f32 HubTrueJediLabelOffset;
extern f32 HubTrueJediLabelScale;
extern u8 HubTrueJediLabelRed;
extern u8 HubTrueJediLabelGreen;
extern u8 HubTrueJediLabelBlue;
extern f32 HubTrueJediLabelWidth;
extern i32 HubTrueJediTypeAlpha;
extern i16 g_unk009c528c;
extern i32 GOLDBRICKPOINTS;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 g_unk00aab330;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
extern i16 g_unk009c50e8;
extern f32 HubEpisodeTitleSize;

// from lb1 legogame/hub_unk.cpp
void FUN_004953f0(f32 phase, i32 area_index, i32 flag) {
    char *area = (char *)ADataList + area_index * 0xac;
    const i32 alpha = (i32)(phase * 128.0);
    SmartTextEx(TTab[*(i16 *)(area + 0x78)], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    if (((HubMenuGame *)&Game)->area_save[area_index].area_complete != 0 && (*(u8 *)(area + 0x7c) & 4) == 0) {
        char text[128];
        f32 x;
        Episode_CountOpenAreas(*(i8 *)(area + 0x8a), area_index);
        if ((*(u8 *)(area + 0x7c) & 0x10) != 0) {
            if (g_unk00aab2e0 != 0) {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, ((HubMenuGame *)&Game)->area_save[area_index].done[0] != 0 ? "$" : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
                    SmartTextEx(TTab[g_unk009c5288], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
                }
                x = HubAreaPanelX[4];
                if (x > -99.0f) {
                    FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, ((HubMenuGame *)&Game)->area_save[area_index].done[1] != 0 ? "$" : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
                    SmartTextEx(TTab[g_unk009c528c], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
                }
            } else {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, ((HubMenuGame *)&Game)->area_save[area_index].done[0] != 0 ||
                                           ((HubMenuGame *)&Game)->area_save[area_index].done[1] != 0
                                       ? "$"
                                       : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f,
                             (u8)(phase * 128.0));
                }
            }
            x = HubAreaPanelX[0];
            if (x > -99.0f) {
                Hub_DrawMiniKitCount(((HubMenuGame *)&Game)->area_save[area_index].minikit_count, x, HubEpisodeTitleY, 10, phase);
            }
            x = HubAreaPanelX[2];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(0xff, x, HubEpisodeTitleY, phase, ((HubMenuGame *)&Game)->area_save[area_index].flags & 1, 1);
            }
        }
        if (GOLDBRICKPOINTS > 0) {
            x = HubAreaPanelX[3];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(0x100, x, HubEpisodeTitleY, phase, EpGoldBrickCount, EpGoldBrickTotal);
            }
        }
        if (g_unk00aab330 != 0) {
            x = HubAreaPanelX[5];
            if (x > -99.0f) {
                g_unk009c2738 = 1;
                Hub_DrawMiniKitCount(EpCharKitCount, x, HubEpisodeTitleY, EpCharKitTotal, phase);
            }
        }
    } else if (*(i8 *)(area + 0x8b) != -1 && (*(i32 *)(area + 0x7c) & 0x14) == 0x10) {
        char text[128];
        sprintf(text, "%s %i", TTab[g_unk009c50e8], *(i8 *)(area + 0x8b) + 1);
        SmartTextEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize, 0, HubEpisodeRed,
                    HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    }
}

extern f32 HubEpisodeTitleSize;
extern i16 tUNKNOWN;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha);
extern i32 g_unk009c9130;
extern i16 g_unk009c50e8;
extern f32 HubEpisodeSubtitleY;

extern f32 g_unk009c26fc;
extern GAMEPAD_s GamePad[64];
extern u32 g_unk0093317c;
void MakeMenuPacket();
void Hint_CancelCurrent(void);
extern i32 g_unk009c2700;
extern i32 g_unk009c26cc;
extern AREASAVE_s *Game_AreaSave;
extern f32 CoinTotalScale;
extern i32 g_unk009c2708;

// from lb1 legogame/hub_unk.cpp
void FUN_00496130(MENU *menu) {
    if (g_unk009c26fc <= 0.0f) {
        for (i32 i = 0; i < 2; i++) {
            if (((u8 *)MissionPacket)[i] == 0) {
                continue;
            }
            if ((GamePad[i].buttons_pressed & g_unk0093317c) != 0) {
                MakeMenuPacket();
                Hint_CancelCurrent();
                BackupMenu();
                g_unk009c2700 = 0;
            }
            if (menu->confirm_pressed != 0) {
                if (menu->selected_item == 0) {
                    *(i32 *)(((u8 *)&Game) + 0x7d38) -= g_unk009c26cc;
                    ((u8 *)Game_AreaSave)[HubMiniKitArea * 16 + 8] = 1;
                    *(u16 *)(((u8 *)&Game) + 0x7d48) += 1;
                    CoinTotalScale = 1.5f;
                    g_unk009c2708 += 1;
                    PlaySfx("Shop_BuyCheat", 0);
                    g_unk009c2700 = 0;
                    BackupMenu();
                } else {
                    g_unk009c2700 = 0;
                    BackupMenu();
                }
            }
        }
    }
}

struct InteractiveDisplay;

extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
i32 Episode_CountOpenAreas(i32 episode, i32 area);
extern i32 g_unk00aab2e0;
extern f32 *HubAreaPanelX;
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);
extern f32 HubEpisodeTitleY;
extern f32 g_unk00938a90;
extern f32 g_unk00938a98;
extern f32 g_unk00938a94;
extern f32 HubTrueJediLabelOffset;
extern f32 HubTrueJediLabelScale;
extern u8 HubTrueJediLabelRed;
extern u8 HubTrueJediLabelGreen;
extern u8 HubTrueJediLabelBlue;
extern f32 HubTrueJediLabelWidth;
extern i32 HubTrueJediTypeAlpha;
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha);
extern i32 GOLDBRICKPOINTS;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 g_unk009c2738;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
extern i16 g_unk009c50e8;
extern f32 HubEpisodeTitleSize;

struct InteractiveDisplay;
struct HubWmDisp;

extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
extern f32 goldbricktime;
extern f32 cointotaltime;
extern f32 statstime;

struct HubResetAreaData {
    u8 pad0[0x80 - 0x0];
    u8 area; // 0x80
    u8 pad81[0x8a - 0x81];
    i8 episode; // 0x8a
};

struct HubResetGizObj {
    u8 pad0[0xc4 - 0x0];
    u32 flags; // 0xc4
};

struct HubResetGizRef {
    HubResetGizObj *obj;
};

// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubResetArea {
    char *area; // 0x00
    u8 pad4[0x10 - 0x4];
    char *special; // 0x10
    u8 pad14[0x2c - 0x14];
    HubResetAreaData *areadata; // 0x2c
    HubResetGizRef *gizmo;      // 0x30
    nuhspecial_s sp;            // 0x34
    u8 pad40[0x4c - 0x40];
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
extern "C" void Hub_ClearStats(void) {
    statstime = 0.0f;
    cointotaltime = 0.0f;
    goldbricktime = 0.0f;
}

extern i32 HubMiniKitArea;
extern f32 HubMiniKitPanelTime;
extern i32 HubEpisode;
extern f32 HubStatsTime;
extern i32 HubLastArea;
extern f32 HubEpisodeTime;
extern i32 HubArea;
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

extern "C" LEVELDATA_s *HUB_LDATA;

struct STATUSCOLLECT_s {
    u16 completion_points; // 0x00
};

extern "C" STATUSCOLLECT_s *CustomiserCompletionSave;
extern "C" i32 HubCompletionPoints;
extern "C" GameObject_s *Player[8];
extern nuvec_s g_unk009139e8;

// from saga-pc legogame/hub.cpp
i32 Percent_UpdateHint(HINT *hint) {
    if (hint->unknown_15[1] == 0 && WORLD->current_level == HUB_LDATA && g_unk00ac16a0 == 0.0f && CustomiserCompletionSave != NULL &&
        CustomiserCompletionSave->completion_points >= HubCompletionPoints) {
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

extern LEVELDATA_s *BatcaveLevelE;

extern u8 g_unk009ad3c9;

// from lb1 legogame/hub_unk.cpp
i32 Unk_00496330(HINT *hint) {
    if (hint->unknown_15[1] == 0 && WORLD->current_level == BatcaveLevelE && FadeSys.fade == 0.0f && g_unk009ad3c9 != 0) {
        hint->colour_index = 4;
        return 1;
    }
    return 0;
}

// Episode data entries (32 bytes).
struct EDATA_s {
    i16 name_id; // 0x00
    i16 text_id; // 0x02
    i16 area_ids[10];
    u8 pad18[0x19 - 0x18];
    u8 regular_areas;
    u8 pad1a[0x20 - 0x1a];
};

extern i32 EpCompleteCount;
extern i32 EpStoryBuildUpCount;
extern i32 EpStoryBuildUpTotal;
extern i32 EpFreePlayBuildUpCount;
extern i32 EpFreePlayBuildUpTotal;
extern i32 EpBuildUpCount;
extern i32 EpBuildUpTotal;
extern i32 EpMiniKitCount;
extern i32 EpMiniKitTotal;
extern i32 EpRedBrickCount;
extern i32 EpRedBrickTotal;

void Hub_DrawEpisodeStats(i32 index, f32 phase);

i32 Unk_00496bd0() {
    i32 id = GetMenuID();
    if (id == 13 || id == 12 || id == 14 || id == 15 || id == 17 || id == 18 || id == 19 || id == 16 || id == 8) {
        return 1;
    }
    return 0;
}

// from saga-pc legogame/hub.cpp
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

extern i32 g_unk009c5870;
extern HubWmArea *g_unk009c9768;
extern i32 g_unk009c98cc;
extern f32 g_unk009c98d0;
extern f32 g_unk009c9764;
extern f32 g_unk0093f924;
void FUN_00496b60(f32 alpha, i32 area, i32 flag);
extern Hub4988f0Obj *g_unk00acb6c8;
extern f32 MissionDropInAlpha;
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, nuhspecial_s *special);
extern i32 PlayerID[2];
extern f32 ICONX;
extern u8 *const pMissionPacket1;
void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g, i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
extern i16 g_unk009c526c;
extern i16 tBACK;
extern i16 g_unk009c58ac;

struct HubWmArea;

extern u8 HubMissionActive0;
extern u8 HubMissionActive1;

void HubInitSelectMode(void);

// from saga-pc legogame/hub.cpp
extern "C" void MenuInitSelectMode(MENU *) {
    HubInitSelectMode();
}

void HubInitBonusMode(void);

// from saga-pc legogame/hub.cpp
extern "C" void MenuInitBonusMode(MENU *) {
    HubInitBonusMode();
}

void Unk_00497310(void) {
}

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
extern "C" i32 Hub_PanelBusy(void) {
    return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 || HubEpisode != -1;
}

f32 NuPowCached(f32 base, f32 exponent);

struct HubAreaSaveView {
    char pad0[5];
    u8 b5;
    char pad6[2];
    u8 flags7; // 0x08
    char pad9[7];
};

// from lb1 legogame/hub_unk.cpp
i32 FUN_004974c0() {
    i32 mult;
    i16 n = *(i16 *)(((u8 *)&Game) + 0x7d48);
    if (n != 0) {
        if (n >= 4) {
            mult = (i32)NuPowCached(5.0f, 4.0f);
        } else {
            mult = (i32)NuPowCached(5.0f, (f32)n);
        }
    } else {
        mult = 1;
    }
    u32 cost = (10 - ((HubAreaSaveView *)Game_AreaSave)[HubMiniKitArea].b5) * mult * 1000;
    g_unk009c26cc = cost;
    if (*(u8 *)(((u8 *)&Game) + HubMiniKitArea * 16 + 0x7832) == 0 && ((HubAreaSaveView *)Game_AreaSave)[HubMiniKitArea].flags7 == 0 &&
        *(u32 *)(((u8 *)&Game) + 0x7d38) > cost) {
        return 1;
    }
    return 0;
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

extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];

void fun_lb1x00476b70() {
    for (i32 i = 0; i < 4; i++) {
        HubIconWibbleAngle[i] = qrand();
        HubIconWibbleTime[i] = 0.0f;
    }
}

struct HubAreaInfoView {
    u8 pad0[0x2c - 0x0];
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

extern char **HubArcadeLevels[];
extern i32 HubArcadeScore[2];

void *FUN_0061f110(i32 *out, char ***tbl);
extern i16 g_unk009c519c;
extern i16 g_unk009c51a8;
extern i16 *g_unk00ad1d54;
extern f32 g_unk00a90c40;

void FUN_004df250(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);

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
        if (bonusmodearcade == 0 || g_unk009c2144 != 4) {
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
    u8 pad0[0x78 - 0x0];
    i16 name_id; // 0x78
    u8 pad7a[0x80 - 0x7a];
    u8 index; // 0x80
    u8 pad81[0xd1 - 0x81];
};

struct HubGameAreaSave { // size 0xc
    u8 pad0[3];
    u8 area_complete; // 0x3
    u8 pad4[8];
    f32 challenge_trial_time; // 0x8
};

struct HubGameSave {
    u8 pad0[0x782c];
    HubGameAreaSave area_save[1]; // 0x77d8
};

struct Unk_lb1x00499ff0_s {
    f32 m[16];
    void CopyFromGlobal();
};

enum HubFreePlayMenuMode {
    FREEPLAY_MENU_OPENING,
    FREEPLAY_MENU_CHOOSING,
    FREEPLAY_MENU_CANCELLED,
    FREEPLAY_MENU_CONFIRMED,
    FREEPLAY_MENU_STARTING
};

struct Unklb1x009c96b4 {
    u8 pad0[0x28];
    f32 f28;
};

struct HubLightState {
    i32 d[0xbb];
};

struct HubTerSurface {
    u32 f0;
    u32 flags; // 0x4
    u32 pad8[5];
};

extern u8 g_unk00acc8a0[2];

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

struct HubPanelArea {
    u8 pad0[0x7c - 0x0];
    i32 flags; // 0x7c
    u8 pad80[0x8c - 0x80];
    u16 challenge_trial_time; // 0x8c
    i8 episode_index;         // 0x8e
    u8 pad8f[0xac - 0x8f];
};

struct HubPanelSave {
    u8 pad0[3];
    u8 area_complete; // 0x03
    u8 pad4[4];
    f32 challenge_trial_time; // 0x08
};

struct HubAreaAnchor {
    u8 pad0[0x1c - 0x0];
    nuvec_s position; // 0x1c
    u8 pad28[0x34 - 0x28];
};

struct HubAreaAnchorRef {
    HubAreaAnchor *anchor;
};

// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubUpdateArea {
    char *area; // 0x00
    u8 pad4[0x20 - 0x4];
    HubResetAreaData *areadata; // 0x20
    HubResetGizRef *gizmo;      // 0x24
    nuhspecial_s special;       // 0x28
    u8 pad34[0x40 - 0x34];
    HubGizmoEntry *buildit;   // 0x40
    HubAreaAnchorRef *anchor; // 0x44
    u8 pad48[0x4c - 0x48];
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
    u8 pad0[0x4 - 0x0];
    u8 on; // 0x04
    u8 pad5[0x30 - 0x5];
    f32 f30;
    u8 pad34[0x40 - 0x34];
    f32 f40;
    u8 pad44[0x54 - 0x44];
    nuvec_s colour; // 0x54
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

#define HUB_SAVE_AREA(area, field) (*(u8 *)(g_unklb1x009c59cc + (area) * 12 + 0x77d8 + (field)))
#define HUB_IS_PLAYER(object) ((object) != 0 && ((object)->flags1fc & 0x80))
struct LEVELDATA;

extern "C" void ReleaseTakeOver(GameObject_s *object, i32 a);

extern i32 g_unk009c26cc;

i32 Unk_00497590(void) {
    return g_unk009c26cc;
}

extern i32 g_unk00936690;

void Unk_004978e0(i32 value) {
    g_unk00936690 = value;
}

i32 FUN_00648d80(struct Unk00648d80Obj *o, u32 mask, u32 value);
extern i16 g_unk009cd734;
extern i16 g_unk009c50f0;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
extern i32 EpisodeGoldBrickForSuperStory;

extern i16 g_unk009cd730;

// from lb1 legogame/hub_unk.cpp
static void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode) {
    char text[64];
    char score[64];
    if (episode == -1) {
        if (area == -1) {
            return;
        }
        episode = *(i8 *)((char *)ADataList + area * 0xac + 0x8a);
        if (episode == -1) {
            return;
        }
    }
    const i32 opacity = (i32)(alpha * 128.0);
    const i32 character_area = FUN_00648d80((Unk00648d80Obj *)(*(char **)&EDataList + episode * 0x1c), 5, 4);
    const i32 vehicle_area = FUN_00648d80((Unk00648d80Obj *)(*(char **)&EDataList + episode * 0x1c), 5, 5);
    i32 title;
    if (episode == 0) {
        title = g_unk009c59c0;
    } else if (episode == 1) {
        title = g_unk009c59c8;
    } else if (episode == 2) {
        title = g_unk009c59d0;
    } else if (episode == 3) {
        title = g_unk009c59d8;
    } else if (episode == 4) {
        title = g_unk009c59e0;
    } else {
        title = g_unk009c59e8;
    }
    SmartTextEx(TTab[title], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    f32 x;
    f32 time;
    switch (mode) {
        case 0:
            x = -0.4f;
            time = ((HubMenuGame *)&Game)->episodes[episode].superstory_time_limit;
            SmartTextEx(TTab[g_unk009cd734], 0.4f, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                        HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
            Text_MakeScore(((HubMenuGame *)&Game)->episodes[episode].superstory_score_target, score);
            Text3DEx(score, 0.4f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255,
                     255, 255, opacity);
            break;
        case 1:
            if (character_area == -1) {
                return;
            }
            time = ((HubMenuGame *)&Game)->area_save[character_area].challenge_time;
            x = 0.0f;
            break;
        case 2:
            if (vehicle_area == -1) {
                return;
            }
            time = ((HubMenuGame *)&Game)->area_save[vehicle_area].challenge_time;
            x = 0.0f;
            break;
        default:
            time = 0.0f;
            x = 0.0f;
            break;
    }
    if (mode != -1) {
        SmartTextEx(TTab[g_unk009cd730], x, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                    HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
        Text_MakeTime(time, 1, 1, 1, text);
        Text3DEx(text, x, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255, 255,
                 opacity);
    } else {
        i32 total = 0;
        i32 count = 0;
        if (character_area != -1) {
            total++;
            if (((HubMenuGame *)&Game)->area_save[character_area].challenge_time <
                *(u16 *)((char *)ADataList + character_area * 0xac + 0x88)) {
                count++;
            }
        }
        if (vehicle_area != -1) {
            total++;
            if (((HubMenuGame *)&Game)->area_save[vehicle_area].challenge_time < *(u16 *)((char *)ADataList + vehicle_area * 0xac + 0x88)) {
                count++;
            }
        }
        if (EpisodeGoldBrickForSuperStory != 0) {
            total++;
            if (((HubMenuGame *)&Game)->episodes[episode].superstory_complete != 0) {
                count++;
            }
        }
        Hub_DrawImportantBrick(256, 0.0f, HubEpisodeTitleY, alpha, count, total);
    }
}

struct CustomiserOwnerView;
i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
void FUN_004efba0(char *w);
void Hub_DrawMiniKits(WORLDINFO_s *wi);
extern i32 g_unk0093f5c8;
extern f32 g_unk0093f5cc;
extern f32 g_unk009c96dc;
extern i32 COMPLETIONPOINTS;
extern nuvec_s g_unk0093ea00;
void NuQFntPushPrintMode(u32 mode);
void NuQFntSet(struct vufnt_s *font);
void NuQFntSetMtx(struct vufnt_s *font, numtx_s *mtx);
i32 NuQFntSetCoordinateSystem(i32 mode);
extern u32 g_unk0093f5d4;
extern u32 g_unk0093f5d0;
extern u8 g_unk009c9760;
void NuQFntSetColour(struct vufnt_s *font, u32 colour);
void NuQFntSetScale(struct vufnt_s *font, f32 x_scale, f32 y_scale);
void NuQFntMove(struct vufnt_s *font, f32 x, f32 y, f32 z);
f32 NuQFntStringWidthUTF8Unk(vufnt_s *font_, char *str);
void NuQFntPrintU(struct vufnt_s *font, char *text);
void NuQFntPopPrintMode(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern nuhspecial_s LevHSpecial[88];
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

extern i16 g_unk009c50f0;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
extern i32 EpisodeGoldBrickForSuperBonus;

// from lb1 legogame/hub_unk.cpp
static void HubDrawSuperBonusStats(HubStatsArea *area, f32 alpha) {
    const i32 opacity = (i32)(alpha * 128.0);
    if (area == NULL) {
        SmartTextEx((char *)"?", 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                    HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
        return;
    }
    SmartTextEx(TTab[area->name_id], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    if (((HubGameSave *)&Game)->area_save[area->index].area_complete != 0) {
        char text[64];
        SmartTextEx(TTab[g_unk009c50f0], 0.0f, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                    HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
        Text_MakeTime(((HubGameSave *)&Game)->area_save[area->index].challenge_trial_time, 1, 1, 1, text);
        Text3DEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255,
                 255, opacity);
        if (EpisodeGoldBrickForSuperBonus != 0) {
            Hub_DrawImportantBrick(256, 0.0f, (f32)(HubEpisodeTitleY + 0.125), alpha, -1, -1);
        }
    }
}

extern i32 g_unk009c26c4;
extern f32 g_unk009c20b0;
extern f32 g_unk009c26d0;
extern i32 bonusmodearcade;
extern i32 g_unk009c2090;
extern i32 g_unk009c2140;
extern "C" f32 MainRenderTime;
void HubDrawBonusModeMenu(i32 selected, f32 alpha);
extern f32 HubBlipL[8];
extern char *g_unk0090995c[5];

// from lb1 legogame/hub_unk.cpp
static void HubDrawBonusMode(void) {
    const i32 state = g_unk009c26c4;
    if ((state == 1 || state == 2 || state == 3 || state == 4) && FadeSys.fade > 0.0f) {
        return;
    }
    f32 alpha = 1.0f;
    if (state == 1 || state == 2 || state == 3 || state == 4) {
        if (!(g_unk009c20b0 < 0.5f)) {
            return;
        }
        alpha = 1.0f - NuSinApprox((i32)(g_unk009c20b0 / g_unk009c26d0 * 16384.0));
        if (!(alpha > 0.0f)) {
            return;
        }
    }
    if (bonusmodearcade != 0) {
        HubDrawArcadeStats(alpha);
    } else if (g_unk009c2090 != -1) {
        HubDrawBonusStats(alpha, -1, g_unk009c2090, g_unk009c2144);
    } else {
        HubDrawSuperBonusStats((HubStatsArea *)(g_unk009c2140 != -1 ? (char *)ADataList + g_unk009c2140 * 0xac : NULL), alpha);
    }

    f32 icon_alpha = (HubMissionActive0 != 0 ? 1.0f : MissionDropInAlpha) * alpha;
    DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, icon_alpha, icon_alpha, 1, 0);
    icon_alpha = (HubMissionActive1 != 0 ? 1.0f : MissionDropInAlpha) * alpha;
    DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, icon_alpha, icon_alpha, 1, 0);

    if (MainRenderTime <= 0.0f) {
        HubDrawBonusModeMenu(1, alpha);
    } else if (MainRenderTime < 1.0f) {
        HubDrawBonusModeMenu(0, (1.0f - NuSinApprox(0x4000 - (i32)((1.0f - MainRenderTime) * -16384.0))) * alpha);
    }
    if (MainRenderTime > 0.0f || g_unk009c26c4 != 0 || alpha != 1.0f) {
        return;
    }
    f32 prompt_alpha = 1.0f;
    if (bonusmodearcade != 0) {
        prompt_alpha = 0.333f;
        if ((g_unk009c2144 == 4 && ((void *(*)(int *, char ***))FUN_0061f110)(NULL, HubArcadeLevels) != NULL) ||
            (g_unk009c2144 == 3 && HubArcadeEntries[3].index == 1)) {
            prompt_alpha = 1.0f;
        }
        const i32 colour = menu_flash != 0 ? 191 : 255;
        const f32 y = (f32)(STATSPOSY - 0.22499999403953552);
        for (i32 player = 0; player < 2; ++player) {
            if (((u8 *)MissionPacket)[player] == 0) {
                continue;
            }
            const f32 x = player == 0 ? -ICONX : ICONX;
            i32 horizontal_alpha;
            if (g_unk009c2144 == 4) {
                horizontal_alpha = 32;
            } else if (g_unk009c2144 == 3 && HubArcadeScore[0] == 0 && HubArcadeScore[1] == 0) {
                horizontal_alpha = 32;
            } else {
                horizontal_alpha = 128;
            }
            const f32 left = HubBlipL[player] > 0.0f ? 0.015000001f : 0.0f;
            Text3DEx("<", (f32)(x - 0.05000000074505806 - left), y, 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour, horizontal_alpha);
            const f32 right = HubBlipL[player + 2] > 0.0f ? 0.015000001f : 0.0f;
            Text3DEx(">", (f32)(x + 0.05000000074505806 + right), y, 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour, horizontal_alpha);
            const f32 up = HubBlipL[player + 4] > 0.0f ? -0.021000002f : 0.0f;
            Text3DEx(g_unk0090995c[0], x, (f32)(y - (-0.07000000029802322) - up), 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour,
                     g_unk009c2144 != 0 ? 128 : 32);
            const f32 down = HubBlipL[player + 6] > 0.0f ? -0.021000002f : 0.0f;
            Text3DEx(g_unk0090995c[1], x, (f32)(y - 0.07000000029802322 + down), 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour,
                     g_unk009c2144 >= 4 ? 32 : 128);
        }
    }
    DrawPlayerIconPrompts(HubMissionActive0, g_unk009c526c, prompt_alpha, -1, tBACK, -1, -1, HubMissionActive1, g_unk009c526c, prompt_alpha,
                          -1, tBACK, -1, -1);
}

extern i32 g_unk009c90ac;

// Starts with the FADEINFO_s handed to every fade.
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

extern FadeSystem *g_unk009cabec;
extern f32 g_unk009c9184;
extern f32 g_unk009c909c;
extern i32 last_hub_area;
extern i32 g_unk009c9088;
extern i32 g_unk009c90b8;
i32 GetParentMenuID(void);
extern f32 MainRenderTime;
extern i16 g_unk009cd8bc;
extern i16 g_unk009cda70;

extern i32 g_unk009c96c4;
extern f32 g_unk009c90a8;
extern f32 g_unk009c96d0;
extern i32 g_unk009c90a4;
extern i32 g_unk009c916c;
void HubDrawBonusModeMenu(i32 selected, f32 alpha);
extern f32 HubBlipL[8];
extern char *g_unk00936e6c[5];

extern i32 g_unk009c96b0;
extern COLLECTION_s g_unk009c58b8;
extern i32 g_unk009c9124;
extern f32 g_unk009c90bc;
extern f32 g_unk009c90a0;
extern f32 g_unk009c96b8[2];
extern f32 g_unk0093f584;
extern i32 g_unk009c911c[2];
extern f32 g_unk009c9104[2];
extern f32 HubFreePlayBigY;
extern f32 HubFreePlayBigSize;
extern f32 g_unk00965960;
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer, i32 use_file_name);
extern f32 HubFreePlayNameY;
extern f32 HubFreePlayNameSize;
extern i32 HubFreePlayNameAlign;
extern APICHARACTERMODELLIST HubFreePlayDrawList[398];
extern f32 g_unk00965964;
struct Unk00640b80Collection;
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale, APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);
extern "C" i16 g_unk009cd878;
extern i16 g_unk009cd898;
extern i16 g_unk009cd8a8;
extern i16 g_unk009cda6c;
extern i16 g_unk009cd8c4;
extern i16 g_unk009cda94;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
extern f32 HubFreePlayFinalSize;
extern f32 g_unk00965954;
extern CD3DCoreGrab g_d3dCoreGrab;
extern f32 g_unk00965958;

void HubDrawSelectMode(void);

// from lb1 legogame/hub_unk.cpp
static char *FUN_0049aa00(i32 area, i32 mode) {
    char *list[72];
    i32 count;
    i32 i;
    i32 j;
    if (*(u8 *)((char *)Game_ + area * 12 + 0x77de) == 0 &&
        (*(u8 *)((char *)((HubAreaSaveView *)Game_AreaSave) + area * 12 + 7) & 4) == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < AREACOUNT; i++) {
        char *a = (char *)ADataList + i * 0xac;
        if (*(u8 *)(a + 0xa4) > 0) {
            list[count++] = a;
        }
    }
    if (count > 1) {
        for (i = 0; i < count - 1; i++) {
            for (j = 0; j < count - 1; j++) {
                if (*(u8 *)(list[j] + 0xa4) > *(u8 *)(list[j + 1] + 0xa4)) {
                    i32 t = *(u8 *)(list[j] + 0xa4);
                    *(u8 *)(list[j] + 0xa4) = *(u8 *)(list[j + 1] + 0xa4);
                    *(u8 *)(list[j + 1] + 0xa4) = t;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        if (*(u8 *)((char *)Game_ + area * 12 + 0x77dc) < *(u8 *)(list[i] + 0xa4) &&
            (i == 0 || *(u8 *)((char *)Game_ + area * 12 + 0x77dc) >= *(u8 *)(list[i - 1] + 0xa4))) {
            if (mode == 0) {
                if (i == 0) {
                    return (char *)&LevHSpecial[16];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[17];
                }
                return i == 2 ? (char *)&LevHSpecial[18] : 0;
            } else if (mode == 1) {
                if (i == 0) {
                    return (char *)&LevHSpecial[23];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[19];
                }
                return i == 2 ? (char *)&LevHSpecial[21] : 0;
            } else if (mode == 2) {
                if (i == 0) {
                    return (char *)&LevHSpecial[24];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[20];
                }
                return i == 2 ? (char *)&LevHSpecial[22] : 0;
            }
        }
    }
    return 0;
}

char *Unk_InlineUser_0049aa00(i32 area, i32 mode) {
    return FUN_0049aa00(area, mode);
}

void Unk_InlineUser_00497ea0(HubStatsArea *area, f32 alpha) {
    HubDrawSuperBonusStats(area, alpha);
}

struct Unk009c96b4 {
    u8 pad0[0x24 - 0x0];
    f32 f24;
};

extern Unk009c96b4 *g_unk009c96b4;
extern f32 g_unk009c26fc;
extern f32 g_unk00acb6b4[2];
i32 RotDiff(u16 current, u16 target);
extern u16 g_unk00acb6a0[2];
extern GAMECAMERA_s *GameCam;
extern f32 g_unk009c96f0;
extern f32 g_unk009c96f8;
extern nuvec_s g_unk0093ea38;
i32 Hub_GetAreaValue(i32 area);
extern AREASAVE_s *Game_AreaSave;
extern i32 g_unk009c9130;
extern i32 g_unk009c96ec;
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
extern GAMEPAD_s GamePad[64];
extern u32 g_unk00933128;
extern u32 g_unk0093312c;
extern u8 *const pMissionPacket1;
u16 SeekRot(u16 current, u16 target, f32 rate);
int NuSpecialExistsFn(nuhspecial_s *sp);
i32 Unk_004961e0(i32 idx, HubMkWorld *w);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum, i32 object_, i32 excluded, i32 excluded_count, f32 speed_multiplier,
              i32 flags);
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);

extern f32 *g_unk009c9718;
void EnableShadowMapRendering(i32 enable);
extern f32 HubMiniKitViewerStep;
extern f32 g_unk00966860;
void FUN_0063e330(void *position, f32 scale, void *set, void *buf);
extern i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);
extern f32 HubMiniKitViewerReflectY;
extern TERRSURFACE_s SurfaceTypes[32];
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
extern i32 g_unk00964e54;
extern f32 HubMiniKitViewerBaseY;
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
char *FUN_0049d190(i32 area, i32 mode);
extern nuvec_s g_unk0093ea74;
void ResetShadowMapRendering(void);
void SetLevelLights(void *set, f32 scale);
extern f32 g_unk009c90b4;
extern f32 g_unk0093ea70;

void Hub_DrawMiniKits(WORLDINFO_s *wi);

extern i32 g_unk009c9704;
extern i32 g_unk009c2700;
extern i32 g_unk009c2708;
extern u32 GAMEPAD_TOGGLELEFT;
extern u32 g_unk0095f73c;
extern u32 g_unk0093317c;
i32 TriggerAutoSave(void);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
extern i32 g_unk00acb6dc;
extern u32 g_unk00933178;
i32 FUN_004974c0();
void MakeMenuPacket();
void Hint_CancelCurrent(void);
extern f32 CoinTotalScale;
extern f32 g_unk009c912c;
extern u8 LevLock[16];
extern f32 LevTime[16];

extern i32 g_unk009cae58;
extern f32 g_unk009cae5c;
extern i16 g_unk009cd710;
void Unk004ecb50();
extern f32 g_unk00911418;
extern f32 g_unk0093ea10;
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 g_unk00ab092c;
struct UnkMissionSysView;
struct UnkMissionSave;
i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save, i32 complete);
extern i16 g_unk009cd79c;
static void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode);
void FUN_00496b60(f32 alpha, i32 area, i32 flag);
void Hub_DrawMiniKitPanel(i32 index, f32 phase);
void Hub_DrawSuperBonusStats(i32 index, f32 phase);
extern HubSpecialView *g_unk009c3098[12];

void HubDrawFreePlaySelect(void);

// from lb1 legogame/hub_unk.cpp
void FUN_0049f5a0(void) {
    if (MenuStopDraw == 0) {
        HubDrawFreePlaySelect();
    }
}

void HubDrawBonusMode(void);

// from lb1 legogame/hub_unk.cpp
void FUN_0049f5c0(void) {
    if (MenuStopDraw == 0) {
        HubDrawBonusMode();
    }
}

void HubDrawSelectMode(void);

// from lb1 legogame/hub_unk.cpp
void FUN_0049f5e0(void) {
    if (MenuStopDraw == 0) {
        HubDrawSelectMode();
    }
}

#include "legoapi/actions/movement/climbing.h"
struct climb_slot_s;
struct AIPATHCNX_s;

struct AIPATHNODE_s {
    char *name;                 // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    f32 radius_squared;         // 0x14
    f32 min_height;             // 0x18
    f32 min_height_offset;      // 0x1c
    f32 max_height;             // 0x20
    f32 max_height_offset;      // 0x24
    u8 connection_count;        // 0x28
    u8 flags;                   // 0x29
    u8 has_special;             // 0x2a
    u8 runtime_flags;           // 0x2b
    i16 path_flags;             // 0x2c
    u8 distance_cache_nodes[2]; // 0x2e
    u8 special_route_index;     // 0x30
    u8 pad31[0x34 - 0x31];
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

void ClearSpecialMove(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1240(void *system, AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    climb_slot_s *zip = (climb_slot_s *)(*(char **)&owner->u1558);
    if (zip != 0 && (AIPATHCNX_s *)zip->connection == packet->path_info.connection) {
        if ((u8)owner->b9db == 0x43) {
            packet->movement_destination.x = zip->impact_x + zip->normal.x;
            packet->movement_destination.y = owner->position.y;
            climb_slot_s *zip2 = (climb_slot_s *)(*(char **)&owner->u1558);
            packet->movement_destination.z = zip2->impact_z + zip2->normal.z;
            packet->movement_stopping_distance = 0.0f;
            return 1;
        }
        u8 b = (u8)owner->b24d;
        if (b != 0 && owner->position.y < owner->previous_path_target->min_height) {
            goto reset;
        }
        if (owner->b24d != 0) {
            owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
            owner->movement_stopping_distance = 0.0f;
            return 1;
        }
        AIPATHNODE_s *node = (struct AIPATHNODE_s *)owner->u418;
        owner->movement_destination.x = zip->impact_x;
        owner->movement_destination.y = node->position.y;
        owner->movement_destination.z = zip->impact_z;
        owner->movement_stopping_distance = 0.0f;
        return 1;
    }
reset:
    ClearSpecialMove(owner);
    return 0;
}

struct UnkAIResetView;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1d30(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0) {
        SetSpecialMove((struct UnkAIResetView *)owner, (u32)(struct AIPATHNODE_s *)owner->u418, (u32)0, 0);
        owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
    } else {
        ((struct GAMEPAD_s *)owner->p112c)->buttons_pressed |= g_unk00933128;
        object->collision_priority |= 0x4000;
    }
    return 1;
}

extern u32 g_unk0095f778;
extern u32 g_unk0095f77c;
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk0095f748;
extern u32 g_unk0095f74c;
void Arcade_AwardPoint(i32 player_index, i32 reset_streak, i32 amount);
extern i32 g_unk009c96ac;
void FUN_0049b2e0(i32 area, i32 a, i32 b);
extern i32 SuperStoryEpisode;
struct Unk640aa0List;
i32 FUN_00640aa0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, int *a, int *b, i32 c);
void InitSuperStory(i32 episode);
extern i32 g_unk009ca990;
extern i32 g_unk0095f834;
extern i32 g_unk009c5974;
void FUN_004935c0();

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

struct Owner00412f80 {
    u8 pad0[0x418 - 0x0];
    char *node;
    u8 pad41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 pad964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);
struct UnkAIResetView;
extern "C" void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a27b0(AISYS_s *system, Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(owner, 0x9c5, u8) == 0xf) {
        char *node = UAT(owner, 0x418, char *);
        UAT(owner, 0x394, nuvec_s) = *(nuvec_s *)(node + 4);
        UAT(owner, 0x3a0, f32) = 0.0f;
        object->flags |= 0x4000;
        return 1;
    }
    UAT(owner, 0x1534, f32) = 1.0f;
    u32 flags = UAT(owner, 0x48c, u32);
    UAT(owner, 0x152b, u8) = 1;
    UAT(owner, 0x48c, u32) = flags & ~0x4000;
    AISysGetCharacterPathPos(system, (GameObject_s *)owner, (AIPACKET_s *)(owner + 0x290), 0xff, 1);
    UAT(owner, 0x48c, u32) = flags;
    ((void (*)(UnkAIResetView *o))ClearSpecialMove)((UnkAIResetView *)owner);
    return 0;
}

struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct AIPATH_s {
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

struct AIPATHCNX_s {
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    f32 extra_cost;                  // 0x24
};
struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2880(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80) != 0) {
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_event_flags |= 0x800000;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (FUN_00447e80(owner, (struct TeleportNodeView *)destination, 0, 0) != 0) {
        return 1;
    }
    StartBigJump(owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
    SetSpecialMove((struct UnkAIResetView *)owner, (u32)destination, (u32)0, 2);
    return 0;
}

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2990(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0x1f) {
        owner->v958 = ((struct AIPATHNODE_s *)owner->u418)->position;
        object->collision_priority |= 0x4000;
        return 1;
    }
    ClearSpecialMove(owner);
    return 0;
}

extern "C" f32 ai_moveradius;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a29f0(AIPACKET_s *packet, GameObject_s *object) {
    i32 far_index;
    if (packet->path_info.dist > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    AIPATHNODE_s *near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    AIPATHNODE_s *far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];
    nuvec_s offset;
    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    f32 radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    f32 distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        AIPATHCNX_s *current = packet->path_info.connection;
        i32 reset = 0;
        if (packet->fallback_path_info.connection == current) {
            f32 edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.dist < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.dist > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_update_flag = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_update_flag) {
                case 0:
                    if (current->open == 0) {
                        packet->path_update_flag = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove((struct UnkAIResetView *)object->objptr, (u32)far_node, (u32)0, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_update_flag = 0;
    }
    object->collision_priority |= 0x2000;
    return 1;
}

extern "C" u32 GAMEPAD_SPECIAL;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2c50(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *destination =
            &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if (((u8)owner->b9db) == 0x47) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((struct UnkAIResetView *)owner, (u32)destination, (u32)0, 8);
            object->collision_priority |= 0x2000;
            return 1;
        }
        if (FUN_00447e80(owner, (struct TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_stopping_distance = 0.0f;
        ((struct GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
        ((struct GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse(owner, 0, 4, 1, 0.0f);
        object->collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
}

void HubDrawSelectMode(void);

void HubDrawSelectMode(void);

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
struct UnkAIResetView;
extern "C" void ClearSpecialMove(UnkAIResetView *o);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a2f40(void *system, Packet00411d90 *packet, Object00412f80 *object) {
    Owner00412f80 *owner = object->owner;
    if (owner->context == 0x1f && UAT(owner, 0x9c3, u8) == 1) {
        owner->launch_origin = *(nuvec_s *)(owner->node + 4);
        owner->launch_origin.y = owner->launch_origin.y - (UAT(owner, 0x194, f32) - UAT(owner, 0x60, f32));
        object->flags |= 0x4000;
        return 1;
    }
    GameObjectSetCanUse((GameObject_s *)owner, UAT(UAT(owner, 0x1530, char *), 4 + (packet->direction == 0) * 4, void *), 6, 0, 1.0f);
    ClearSpecialMove((UnkAIResetView *)owner);
    nuvec_s pos = UAT(owner, 0x80, nuvec_s);
    i32 angle;
    i32 hit = Ledge_AttachPoint(owner, WORLD, &pos.x, 0, 0, &angle, 0, 0, 0);
    if (hit != 0) {
        Ledge_AttachTo((struct Unk5e1230Obj *)owner, hit, (nuvec_s *)&pos.x, angle);
    }
    return 0;
}

extern f32 g_unk009142c8;
#define STOP004a3080(packet, p2)                                                                                                           \
    {                                                                                                                                      \
        (packet)->movement_stopping_distance = 0.0f;                                                                                       \
        UAT(p2, 0x25e, u16) |= 0x2000;                                                                                                     \
        return 1;                                                                                                                          \
    }
struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 FUN_004a08e0(GameObject_s *o);
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v);
struct Unk5e2220Entry;
struct Unk5e2220Table;
struct Unk5e22c0;
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
extern i32 g_unk00933c0c;
struct BugPitCyl;
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern f32 g_unk009142b8;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
extern i32 g_unk009142c4;
extern f32 g_unk009142bc;
extern f32 g_unk009142c0;
i32 FUN_004a1dd0(void *self, void *p2, void *p3);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a3080(Packet00411d90 *packet, void *p2, void *p3) {
    char *go = UAT(p2, 0, char *);
    nuvec_s pos;
    if (UAT(go, 0x1534, f32) <= g_unk009142c8) {
        Connection00411d90 *connection = packet->connection;
        u8 dir = packet->direction;
        PathNode00411d90 *source = &packet->path->nodes[connection->node_indices[dir]];
        PathNode00411d90 *destination = &packet->path->nodes[connection->node_indices[dir == 0]];
        if (connection->traversal_flags[dir] & 0x80) {
            packet->movement_destination = source->position;
            packet->flags |= 0x800000;
            STOP004a3080(packet, p2);
        }
        if (FUN_00447e80((GameObject_s *)go, (TeleportNodeView *)destination, 0, FUN_004a08e0)) {
            return 1;
        }
        if (UAT(go, 0x1530, i32) != 0) {
            if (FUN_005c5990((struct Ai445Obj *)go, 2) == 0) {
                UAT(go, 0x1530, i32) = 0;
            }
        }
        if (UAT(go, 0x1530, i32) == 0) {
            UAT(go, 0x1530, void *) = (Unk5e2220Entry *)FUN_005c58f0(UAT(WORLD, 0x4750, Unk5e2220Table *), (struct Ai445Obj *)go,
                                                                     UAT(go, 0x3ec, i32), UAT(go, 0x3f0, u8), 2, 0);
        }
        if (UAT(go, 0x1530, i32) != 0) {
            void *other = UAT(UAT(go, 0x1530, char *), 4 + (packet->direction == 0) * 4, void *);
            if (UAT(go, 0x9c5, i8) == g_unk00933c0c && (other == UAT(go, 0x9a8, void *) || other == 0)) {
                pos.x = UAT(go, 0x5c, f32);
                pos.y = UAT(go, 0x950, f32);
                pos.z = UAT(go, 0x64, f32);
                if (BugPitPosInCylinder((nuvec_s *)&pos, (BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            pos = destination->position;
            pos.y = pos.y - (UAT(go, 0x194, f32) - UAT(go, 0x60, f32));
            StartBigJump((GameObject_s *)go, &pos, 0, g_unk009142b8, 1.0f, 0, 0);
            if (UAT(go, 0x9c5, i8) == 0x1f) {
                if (other != 0) {
                    UAT(go, 0x246, i16) = UAT(go, 0x58, i16) = UAT(go, 0x5a, i16) = UAT(other, 0x44, i16) + (i16)0x8000;
                }
                SetSpecialMove((UnkAIResetView *)go, (u32)destination, 0, 10);
                f32 d = g_unk009142c4 != 0 ? NuVecDist(&source->position, &pos, 0) : NuVecDist((nuvec_s *)(go + 0x80), &pos, 0);
                if (g_unk009142bc > 0.0f) {
                    d = NuFdiv(d, g_unk009142bc * UAT(UAT(UAT(go, 0x54, char *), 0x24, char *), 0x58, f32));
                    UAT(go, 0x988, f32) = d;
                    if (UAT(go, 0x988, f32) < g_unk009142c0) {
                        UAT(go, 0x988, f32) = g_unk009142c0;
                    }
                }
            }
        } else {
            return FUN_004a1dd0(packet, p2, p3);
        }
    }
    packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
    STOP004a3080(packet, p2);
}

struct AIPATHNODE_s;

extern "C" u32 GAMEPAD_SPECIAL;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a3520(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *destination =
            &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if ((u8)owner->b9db == 0xf) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)0, 9);
            object->collision_priority |= 0x2000;
            return 1;
        }
        if (FUN_00447e80(owner, (TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_stopping_distance = 0.0f;
        ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse(owner, 0, 3, 1, 0.0f);
        object->collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
}

struct AIPATHCNXHELPER_s *AIPathCnxHelperSys_AddHelper(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);

void Unk_InlineUser_004a45e0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

i32 Unk_004a4910(void) {
    return 0;
}

void Unk_004a4920(void) {
}

extern i32 StartupGameFlag0;
extern i16 g_unk00908a64;
extern i16 g_unk00908a68;
extern i16 g_unk00908a6c;
extern i16 g_unk00908a70;
extern i16 g_unk00908a84;
extern i16 g_unk00908a88;
extern i16 g_unk00908a8c;
extern i32 g_unk00933d00;
u64 PlayerItems_GetAllCarriedItemFlags(struct GameObject_s *obj);

static f32 NuSinApprox_004a5160(i32 angle) {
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

f32 Unk_InlineUser_004a5160(i32 angle) {
    return NuSinApprox_004a5160(angle);
}

f32 Unk_InlineUser_004a5220(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_004a5240(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_004a5240(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_004a5240(v, x, y, z, w);
}

// from lb1 batman/gameobjects_unk.cpp
static void TakeOver_SetAction(char *rider, char *vehicle) {
    char *data = *(char **)(*(char **)(vehicle + 0x54) + 0x24);
    i32 action = *(i16 *)(data + 0x178);
    if (action == -1) {
        if (*(u32 *)(data + 0xfc) & 0x20000) {
            if (PlayerItems_GetAllCarriedItemFlags((struct GameObject_s *)rider) & 0x40) {
                if (*(f32 *)(*(char **)(vehicle + 0x1114) + 0x28) > 0.0f) {
                    action = 0x126;
                } else {
                    action = 0x170;
                }
            } else {
                action = 0x147;
            }
        }
    }
    if (StartupGameFlag0 != 0) {
        i16 type = *(i16 *)(vehicle + 0x150c);
        if (type == g_unk00908a64) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0x86;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0x84;
            }
        } else if (type == g_unk00908a70) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0xc3;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0xc2;
            }
        } else if (type == g_unk00908a68) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0x1be;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0xc5;
            }
        } else if (type == g_unk00908a6c) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0x1c1;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0x1c0;
            }
        } else if (type == g_unk00908a8c) {
            if (g_unk00933d00 != -1 && *(i8 *)(vehicle + 0x9c5) == g_unk00933d00) {
                action = 0x1ba;
            }
        } else if (type == g_unk00908a84) {
            if (*(f32 *)(*(char **)(vehicle + 0x1114) + 0x28) > 0.0f) {
                action = 0x1c9;
            }
        } else if (type == g_unk00908a88) {
            if (*(f32 *)(*(char **)(vehicle + 0x1114) + 0x28) == 0.0f) {
                action = 0x1cc;
            }
        }
    }
    if (action != -1 && (*(void ***)(*(char **)(rider + 0x50) + 0xc))[action] != 0) {
        *(i16 *)(rider + 0x9ba) = (i16)action;
        return;
    }
    *(i16 *)(rider + 0x9ba) = 0x6c;
}

#define UNK4A3E80_OK(o, a)                                                                                                                 \
    ((o) && (*(u32 *)((o) + 0x1fc) & 1) && (*(u32 *)((o) + 0x1fc) & 0x1000) && (o) != (a) && *(u8 *)((o) + 0x257) == 0 &&                  \
     ((*(u32 *)((o) + 0x1fc) & 0x80) == 0) && !(*(u8 *)((o) + 0x9d5) & 2))
i32 TagCode(GameObject_s *source_in, GameObject_s *destination_in, i32 takeover, i32 blend_camera, i32 unused);
void SetPlayerControl(struct GameObject_s *object, i32 on);

// from lb1 legogame/gameobjects_unk.cpp
i32 TagCharacter(char *a, char *b, i32 c) {
    i32 index;
    i32 found;
    char *candidate;
    u32 source_active;
    u32 target_active;
    i32 result;
    found = 0;
    if (UNK4A3E80_OK(b, a)) {
        found = 1;
    } else {
        for (index = 0; index < 8; ++index) {
            candidate = (char *)Player[index];
            if (UNK4A3E80_OK(candidate, a)) {
                b = candidate;
                found = 1;
                break;
            }
        }
    }
    if (found != 0) {
        source_active = (*(u32 *)(a + 0x1fc) >> 7) & 1;
        target_active = (*(u32 *)(b + 0x1fc) >> 7) & 1;
        result = TagCode((GameObject_s *)a, (GameObject_s *)b, 0, 0, c);
        if (result == 2) {
            *(f32 *)(a + 0x9d0) = 3.0f;
            *(char **)(a + 0x9d8) = b;
            *(u8 *)(a + 0x9d5) = (*(u8 *)(a + 0x9d5) & ~8) | 4;
            return 0;
        }
        if (result != 0) {
            SetPlayerControl((struct GameObject_s *)b, source_active);
            SetPlayerControl((struct GameObject_s *)a, target_active);
            return 1;
        }
    }
    return 0;
}

struct Tab_004a5e10 {
    char pad0[0x14];
    i32 present[1];
};

struct Inner_004a5e10 {
    u8 pad0[0x19c - 0x0];
    char slot;
};

struct Mid_004a5e10 {
    char pad0[0x24];
    Inner_004a5e10 *inner;
};

struct Obj_004a5e10 {
    u8 pad0[0x50 - 0x0];
    Tab_004a5e10 *tab;
    Mid_004a5e10 *mid;
    u8 pad58[0x5c - 0x58];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    u8 pad68[0x194 - 0x68];
    f32 f194;
    u8 pad198[0xbb0 - 0x198];

    struct {
        nuvec_s v;
        char pad[0x40 - 12];
    } slots[1];
};

// from lb1 legogame/gameobjects_unk.cpp
void Obj_GetSlotPos_004a5e10(Obj_004a5e10 *o, nuvec_s *out) {
    i32 s = o->mid->inner->slot;
    if (s != -1 && o->tab->present[s] != 0) {
        *out = o->slots[s].v;
    } else {
        out->x = o->f5c;
        out->y = o->f194;
        out->z = o->f64;
    }
}

struct Tab_004a3fc0 {
    char pad0[0x14];
    i32 present[1];
};

struct Inner_004a3fc0 {
    u8 gap0[0x19c - 0x0];
    char slot;
};

struct Mid_004a3fc0 {
    char pad0[0x24];
    Inner_004a3fc0 *inner;
};

struct Obj_004a3fc0 {
    u8 gap0[0x50 - 0x0];
    Tab_004a3fc0 *tab;
    Mid_004a3fc0 *mid;
    u8 pad58[0x5c - 0x58];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    u8 pad68[0x194 - 0x68];
    f32 f194;
    u8 pad198[0xbb0 - 0x198];

    struct {
        nuvec_s v;
        char pad[0x40 - 12];
    } slots[1];
};

struct Obj_004a5e90 {
    u8 gap0[0x58 - 0x0];
    i16 s58;
    i16 s5a;
    nuvec_s v5c;
    u8 pad68[0xb8 - 0x68];
    char mtx[0x244 - 0xb8];
    i16 s244;
    i16 s246;
    i16 s248;
    u8 pad24a[0x1140 - 0x24a];
    Obj_004a3fc0 *p1140;
};

void Obj_GetSlotPos_004a5e10(Obj_004a3fc0 *o, nuvec_s *out);

struct Obj_004a5e90Src {
    char pad0[0x58];
    i16 s58;
};

void GameObjectOrigin(GameObject_s *);

// from lb1 legogame/gameobjects_unk.cpp
static void FUN_004a5e90(nuvec_s *v, Obj_004a5e90 *o) {
    if (o->p1140 != 0) {
        if (v != 0) {
            o->v5c = *v;
        } else {
            Obj_GetSlotPos_004a5e10(o->p1140, &o->v5c);
        }
        o->s244 = 0;
        o->s248 = 0;
        o->s246 = ((Obj_004a5e90Src *)o->p1140)->s58;
        o->s58 = ((Obj_004a5e90Src *)o->p1140)->s58;
        o->s5a = ((Obj_004a5e90Src *)o->p1140)->s58;
        NuMtxSetTranslation((numtx_s *)o->mtx, &o->v5c);
        NuMtxPreRotateY((numtx_s *)o->mtx, (u16)o->s246);
    }
    GameObjectOrigin((GameObject_s *)o);
}

void Unk_InlineUser_004a5e90(nuvec_s *v, Obj_004a5e90 *o) {
    FUN_004a5e90(v, o);
}

void Unk_004a5150(void) {
}

// from saga-pc legogame/legoapi_tag.cpp
void ReleaseAllTakeOvers(void) {
    i32 index;
    for (index = 0; index < 8; ++index) {
        if (Player[index] != NULL) {
            ReleaseTakeOver(Player[index], 0);
        }
    }
}

void FUN_004c5b50(GameObject_s *obj_, i32 arg);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_0062dfd0(GameObject_s *object);
void Player_ResetContexts(struct GameObject_s *object);
void SetWeaponIn(struct GameObject_s *object);
extern f32 g_unk00938250;
void NewBuzz(nupad_s *pad, f32 time, i32);
void Hint_SetComplete(i32 id);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);

// from lb1 legogame/gameobjects_unk.cpp
i32 TakeOverStart_004a6360(char *obj, char *other, i32 blend, i32 unused) {
    FUN_004c5b50((GameObject_s *)obj, 0);
    ReleaseBuildIt((GameObject_s *)obj, 0);
    FUN_0062dfd0((GameObject_s *)obj);
    Player_ResetContexts((GameObject_s *)obj);
    if ((*(u32 *)(obj + 0x1370) & 0x40) == 0) {
        SetWeaponIn((GameObject_s *)obj);
    }
    *(char **)(obj + 0x1140) = other;
    *(char **)(other + 0x1140) = obj;
    *(i32 *)(obj + 0x1324) = 0;
    *(i32 *)(other + 0x1324) = 0;
    *(char **)(obj + 0x1144) = other;
    *(char *)(obj + 0x9c5) = 0x3b;
    TakeOver_SetAction(obj, *(char **)(obj + 0x1140));
    *(f32 *)(obj + 0x1220) = g_unk00938250;
    *(nuvec_s *)(obj + 0x94c) = *(nuvec_s *)(obj + 0x5c);
    if (blend != 0) {
        GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
    }
    NewBuzz((nupad_s *)(**(void ***)(other + 0x1114)), 0.1f, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, 0.1f, 0, 0);
    Hint_SetComplete(0x28c);
    return 1;
}

i32 TakeOverStart_004a6360(char *a, char *b, i32 c, i32 d);
extern void RegisterTakeOverObject(GameObject_s *obj);
extern f32 g_unk00938248;

extern LEVELDATA_s *g_unk009c3b3c;
extern i32 disable_narrow_socks;

// from lb1 legogame/gameobjects_unk.cpp
void TakeOverGameObject2(GameObject_s *rider, GameObject_s *vehicle, i32 c) {
    char *a = (char *)rider;
    char *b = (char *)vehicle;
    if (a && (*(u32 *)(a + 0x1fc) & 1)) {
        if (b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1140) == 0 && *(i32 *)(b + 0x1140) == 0) {
            i32 r;
            if (*(u32 *)(a + 0x1378) & 0x4) {
                r = TakeOverStart_004a6360(a, b, c, 1);
            } else {
                if (WORLD->current_level == g_unk009c3b3c && disable_narrow_socks == 0 && (*(u32 *)(a + 0x1fc) & 0x80)) {
                    c = 1;
                }
                RegisterTakeOverObject((GameObject_s *)b);
                r = TagCode((GameObject_s *)a, (GameObject_s *)b, 1, c, 1);
            }
            if (r == 2) {
                a[0x9d5] |= 4;
                *(f32 *)(a + 0x9d0) = g_unk00938248;
                a[0x9d5] |= 8;
                *(char **)(a + 0x9d8) = b;
            }
        }
    }
}

extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern "C" void PlayJumpSfx(struct GameObject_s *object_, i32 type);

// from lb1 legogame/gameobjects_unk.cpp
void TakeOver2GetIn(GameObject_s *rider, GameObject_s *vehicle) {
    char *a = (char *)rider;
    char *b = (char *)vehicle;
    i32 i;
    char *o = (char *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
        if ((*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) && o[0x9c5] == 0x3c && *(char **)(o + 0x994) == b) {
            return;
        }
        o += 0x15b0;
    }
    if (a && (a[0x1fc] & 1) && b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1140) == 0 && *(i32 *)(b + 0x1140) == 0) {
        a[0x9c5] = 0x3c;
        if (*(i32 *)(*(char **)(*(char **)(a + 0x50) + 0xc) + *(i16 *)(a + 0x15ac) * 4) != 0) {
            ResetAnimPacket((ANIMPACKET_s *)(a + 8), -1);
            *(i16 *)(a + 0x9ba) = *(u16 *)(a + 0x15ac);
            *(f32 *)(a + 0x988) = AnimDuration(*(i16 *)(a + 0x150c), *(i16 *)(a + 0x15ac), 0.0f, 0.0f, 1);
        } else {
            *(f32 *)(a + 0x988) = 0.5f;
            *(i16 *)(a + 0x9ba) = 5;
        }
        *(f32 *)(a + 0x980) = 0.0f;
        *(nuvec_s *)(a + 0x94c) = *(nuvec_s *)(a + 0x5c);
        *(u16 *)(a + 0x9b6) = *(u16 *)(a + 0x246);
        *(char **)(a + 0x994) = b;
        *(i32 *)(a + 0x1324) = 0;
        *(i32 *)(b + 0x1324) = 0;
        PlayJumpSfx((struct GameObject_s *)a, 0);
    }
}

void TakeOverGameObject2(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera);

void TakeOver2GetIn(GameObject_s *rider, GameObject_s *vehicle);

// from saga-pc legogame/legoapi_tag.cpp
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate) {
    if (immediate != 0) {
        TakeOverGameObject2(rider, vehicle, blend_camera);
    } else {
        TakeOver2GetIn(rider, vehicle);
    }
}

extern i32 g_unk00960dd4;
extern i32 g_unk00960dd0;
extern i32 g_unk00960dc8;

struct World004a4b70 {
    u8 gap0[0x12c - 0x0];
    void *current_level;
    u8 gap130[0x47cc - 0x130];
    i32 grabber;
};

void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, nuvec_s *out);

struct ActInfo004a67e0 {
    u32 f0;
    u32 flags; // 0x04
};
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern i32 g_unk00965498;
extern u32 g_unk0095f728;
extern u32 g_unk0095f734;

struct Obj_004a4040 {
    u8 gap0[0x58 - 0x0];
    i16 s58;
    i16 s5a;
    nuvec_s v5c;
    u8 pad68[0xb8 - 0x68];
    char mtx[0x244 - 0xb8];
    i16 s244;
    i16 s246;
    i16 s248;
    u8 pad24a[0x1140 - 0x24a];
    Obj_004a3fc0 *p1140;
};

void FUN_004a4040(nuvec_s *v, Obj_004a4040 *o);
extern f32 g_unk00965494;
struct TagObj;
i32 TagHasEntry(TagObj *obj);
extern i32 g_unk00960dcc;
extern i32 MiniCutCam;
i32 Unk_0065c4c0(char *obj);
i32 ObjLandReady(GameObject_s *obj);
i32 TurnOnCraneDirtyHack();
extern CHARCONTEXTINFO *CInfo;
i32 Grabber_IsActiveGrabber(GameObject_s *object);
typedef struct FLIGHTOBJ_s FLIGHTOBJ;
i32 CraneDirtyHackCheck(FLIGHTOBJ *obj, FLIGHTOBJ *other);
extern i32 g_unk009ca868;
extern u16 id_WATER_CANNON;

// from lb1 legogame/gameobjects_unk.cpp
void Unk_004a7cc0(void) {
}

// from lb1 legogame/gameobjects_unk.cpp
void Unk_004a7cd0(i32 a, i32 b) {
}
