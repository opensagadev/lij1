// legogame/unk_005b31e0.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "legogame/worldmaptunables.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct GameObject_s;

struct nuhspecial_s;

struct BOLT_s;

#include <stdlib.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/sfx_unk.h"
f32 TOGGLEREPEATTIME = 0.25f;
i32 g_unk00933ea0 = -1;
i32 g_unk00933ea4 = -1;
struct GAMECAMERA_s;

extern "C" GameObject_s *Player[8];
struct GAMEMESSAGE_s;
// UpdateGameObjects: the game object and character config as this function
// reads them.
struct UgoObj;

struct UgoCfg {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c; // 0xf0
    u8 padf4[0x100 - 0xf4];

    union {
        u32 flags14c;

        struct {
            u32 : 25;
            u32 b14c_25 : 1;
        };
    };

    u8 pad104[0x130 - 0x104];
    f32 update_distance[4]; // 0x130
    u8 update_interval[4];  // 0x140
    u8 pad144[0x1ca - 0x144];
    i8 ride_locator; // 0x1ca
    u8 pad1cb[0x1db - 0x1cb];
    u8 variant; // 0x1db
    u8 pad1dc[0x1e7 - 0x1dc];
    u8 b1e7; // 0x1e7
}; // 0x14c

struct UgoCharData {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad1[0x24 - 0x8];
    UgoCfg *cfg; // 0x24
    u8 pad2[0x3c - 0x28];
    f32 model_scale; // 0x3c
    u8 pad3[0x4c - 0x40];
};

struct UgoGroup {
    u8 pad0[0x50 - 0x0];
    u8 flags; // 0x50
    u8 pad1[0x54 - 0x51];
};

struct UgoSock {
    u8 pad0[0x1 - 0x0];
    i8 index;    // 0x1
    i16 segment; // 0x2
    u8 pad1[0x38 - 0x4];
};

struct UgoLocator {
    u8 pad0[0x30 - 0x0];
    nuvec_s pos; // 0x30
    u8 pad1[0x40 - 0x3c];
};

struct UgoObj {
    u8 pad0[0x50 - 0x0];
    char *p50;       // 0x50
    UgoCharData *cd; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s v80; // 0x80
    nuvec_s v8c; // 0x8c
    u8 pad98[0xa8 - 0x98];
    f32 scale; // 0xa8
    u8 padac[0x190 - 0xac];
    nuvec_s upper_position; // 0x190
    u8 pad19c[0x1dc - 0x19c];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 : 10;
    u32 b1f8_10 : 1;
    u32 : 7;
    u32 b1f8_18 : 1;
    u32 : 0;
    u32 b1fc_0 : 1;
    u32 : 1;
    u32 b1fc_2 : 1;
    u32 : 4;
    u32 b1fc_7 : 1;
    u32 : 4;
    u32 b1fc_12 : 1;
    u32 : 1;
    u32 jumping : 1;
    u32 : 0;
    u8 pad204[0x24e - 0x204];
    i16 platform;    // 0x24e
    i8 player_index; // 0x250
    i8 b24d;         // 0x251
    u8 pad252[0x258 - 0x252];
    u8 drawn; // 0x258
    u8 pad259[0x25b - 0x259];
    u8 dead; // 0x25b
    u8 pad25c[0x25d - 0x25c];
    u8 index; // 0x25d
    u8 pad25e[0x3d8 - 0x25e];
    UgoGroup *group; // 0x3d8
    u8 pad3dc[0x874 - 0x3dc];
    UgoSock sock; // 0x874
    u8 pad8ac[0x9dd - 0x8ac];
    u8 b9d9; // 0x9dd
    u8 pad9de[0x9df - 0x9de];
    i8 context; // 0x9df
    u8 pad9e0[0x9ec - 0x9e0];
    f32 f9e8; // 0x9ec
    u8 pad9f0[0x9f1 - 0x9f0];
    u8 b9ed; // 0x9f1
    u8 pad9f2[0x9f8 - 0x9f2];
    u8 sock_angles[4]; // 0x9f8
    u8 pad9fc[0xb8c - 0x9fc];
    struct COINPACKET_s *coin_packet; // 0xb8c
    u8 padb90[0xb9c - 0xb90];
    UgoLocator locator[21]; // 0xb9c
    u8 pad10dc[0x10f4 - 0x10dc];
    nuvec_s screen_position; // 0x10f4
    u8 pad1100[0x1118 - 0x1100];
    char *pad112c;          // 0x1118
    UgoSock *previous_sock; // 0x111c
    u8 pad1120[0x1144 - 0x1120];
    void *p1158; // 0x1144
    u8 pad1148[0x1174 - 0x1148];
    f32 f11d0; // 0x1174
    u8 pad1178[0x1198 - 0x1178];
    f32 f11f4; // 0x1198
    f32 f11f8; // 0x119c
    u8 pad11a0[0x11bc - 0x11a0];
    f32 f11fc; // 0x11bc
    f32 f1200; // 0x11c0
    u8 pad11c4[0x11cc - 0x11c4];
    f32 f120c; // 0x11cc
    u8 pad11d0[0x1220 - 0x11d0];
    f32 arrow_blend; // 0x1220
    u8 pad1224[0x1238 - 0x1224];
    f32 f1278; // 0x1238
    u8 pad123c[0x1254 - 0x123c];
    f32 f1284;              // 0x1254
    f32 f1288;              // 0x1258
    nuvec_s reset_velocity; // 0x125c
    u8 pad1268[0x12da - 0x1268];
    u16 looping_sfx; // 0x12da

    union {
        u32 flags130c;

        struct {
            u32 : 5;
            u32 b130c_5 : 1;
        };
    };

    u32 : 1;
    u32 b1310_1 : 1;
    u32 : 0;
    u8 pad12e8[0x1310 - 0x12e8];
    f32 f133c; // 0x1310
    u8 pad1314[0x1350 - 0x1314];
    void *movement_spline; // 0x1350
    void *p13c4;           // 0x1354
    u8 pad1358[0x1374 - 0x1358];
    f32 f13e4; // 0x1374
    u32 b140c_0 : 5;
    u32 : 13;
    u32 b140c_18 : 1;
    u32 : 7;
    u32 b140c_26 : 1;
    u32 b140c_27 : 1;
    u32 : 3;
    u32 b140c_31 : 1;
    u8 pad137c[0x1380 - 0x137c];

    union {
        u32 flags1414;

        struct {
            u32 : 5;
            u32 b1414_5 : 1;
            u32 b1414_6 : 1;
            u32 b1414_7 : 1;
            u32 b1414_8 : 1;
            u32 : 2;
            u32 b1414_11 : 1;
            u32 : 18;
            u32 b1414_30 : 1;
        };
    };

    u32 : 16;
    u32 b1418_16 : 1;
    u8 pad1388[0x1498 - 0x1388];
    f32 collision_scale; // 0x1498
    u8 pad149c[0x14a0 - 0x149c];
    f32 f1534; // 0x14a0
    u8 pad14a4[0x14a8 - 0x14a4];
    f32 death_timer; // 0x14a8
    f32 death_delay; // 0x14ac
    u8 pad14b0[0x14b8 - 0x14b0];
    f32 flicker_time; // 0x14b8
    u8 pad14bc[0x14cc - 0x14bc];
    f32 scale_override; // 0x14cc
    u8 pad14d0[0x151c - 0x14d0];
    i16 type15b0; // 0x151c
    u8 pad151e[0x1522 - 0x151e];
    i16 room; // 0x1522
    u8 pad1524[0x152d - 0x1524];
    u8 b15c1; // 0x152d
    u8 pad152e[0x1560 - 0x152e];
    void (*move_fn)(UgoObj *object); // 0x15f4
    f32 ai_elapsed;                  // 0x1564
    nuvec_s saved_position;          // 0x1568
    f32 ai_vvel;                     // 0x1574
    u8 pad1578[0x1588 - 0x1578];
    u8 *trigger_set; // 0x1588
    u8 pad158c[0x15a8 - 0x158c];
}; // 0x1414

struct GAMECAMERA_s;

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;

#define UGO_GAME(object) ((GameObject_s *)(object))

// Header static (copies at 0x5129a0, 0x5145f0, 0x60fc10, 0x671e10): dst =
// a * b with an affine result (column 3 = 0, 0, 0, 1), through a 16-byte
// aligned temporary.
// differs: x87 operand order in some products (the open NuMtxMul puzzle).
static void MtxMulAffineUnklb1x005c3b60(f32 *dst, f32 *a, f32 *b) {
    __declspec(align(16)) f32 t[16];
    t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
    t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
    t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
    t[3] = 0.0f;
    t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
    t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
    t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
    t[7] = 0.0f;
    t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
    t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
    t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
    t[11] = 0.0f;
    t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
    t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
    t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
    t[15] = 1.0f;
    NuMtxCopyInline(dst, t);
}

// Two 16-byte float types with their copy assignment out of line.
struct Unklb1x005c3d20Vec4_5b2150 {
    f32 x, y, z, w;
    Unklb1x005c3d20Vec4_5b2150 &operator=(const Unklb1x005c3d20Vec4_5b2150 &v);
};

Unklb1x005c3d20Vec4_5b2150 &Unklb1x005c3d20Vec4_5b2150::operator=(const Unklb1x005c3d20Vec4_5b2150 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
}

struct Unklb1x005c3d40Vec4_5b2150 {
    f32 x, y, z, w;
    Unklb1x005c3d40Vec4_5b2150 &operator=(const Unklb1x005c3d40Vec4_5b2150 &v);
};

Unklb1x005c3d40Vec4_5b2150 &Unklb1x005c3d40Vec4_5b2150::operator=(const Unklb1x005c3d40Vec4_5b2150 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
}

// The NUVEC4 of saga-pc's nuvec4.h, which has the operators.
struct Unk0064f750Vec4 {
    f32 x, y, z, w;

    Unk0064f750Vec4 &operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    Unk0064f750Vec4 &operator/=(f32 s);
};

Unk0064f750Vec4 &Unk0064f750Vec4::operator/=(f32 s) {
    return *this *= 1.0f / s;
}

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);
struct BOLT_s;
struct nuhspecial_s;

extern GameObject_s *player;

struct GAMECAMERA_s {
    u8 pad0[0x1fc];
    u16 input_yaw; // 0x1fc
};
struct GAMECHARACTERDATA_s;

struct HINT_s {
    i16 id; // 0x00
    u8 pad2[0x16 - 2];
    u8 b16; // 0x16
};

extern "C" i32 FreePlay;
extern "C" GameObject_s *player2;

struct Unk005c2250Area {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};

struct Unk005b29e0World {
    u8 pad0[0x130];
    Unk005c2250Area *area; // 0x130
};

struct Unk005c2250Block {
    u32 words[0x27];
};

extern i32 FULLDEBUGTOGGLE;
i32 Customiser_GetSlotState_00610300(i32 i);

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
    i32 i34;            // 0x2c
};

extern FadeSystem FadeSys;
extern CHARCONTEXTINFO *CInfo;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern i32 MiniCutCam;
i32 GetUnk0093618c(void);
extern f32 TOGGLEHOLDTIME;
extern i32 LEGOCONTEXT_SUPERCARRY;
extern i32 g_unk00933c1c;
extern u32 GAMEPAD_TOGGLELEFT;
extern u32 g_unk0095f73c;
extern i32 LIFTPLAYER;
extern u32 GAMEPAD_LIFT;

struct Unk005b29e0Pad {
    u32 pad0;
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

extern f32 FRAMETIME;
extern i32 (*Player_ToggleSubCharacterFn)(GameObject_s *, i32, i32);
void Hint_SetComplete(i32 id);
extern i32 LEGOHINT_FREEPLAYTOGGLE;

struct Unk005b29e0Model {
    i16 id;     // 0x00
    u8 flags02; // 0x02
    u8 pad3[0x6c - 3];
};

struct Unk005c2250CharSys {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[4];
    Unk005b29e0Model *models; // 0x18
};

struct Unk00a94740Entry {
    u8 pad0[0xc];
    i32 *abilities; // 0x0c
    u8 pad10[0x6c - 0x10];
};

struct Unk00a94740 {
    i32 count;
    u8 pad4[0x18 - 0x4];
    Unk00a94740Entry *entries;
    i16 *character_entry;
    u8 pad20[0x8000000 - 0x20];
};
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;

struct Unk005c2250CharData {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[4];
    char *file; // 0x0c
    u8 pad10[0x34 - 0x10];
    f32 bottom; // 0x34
    f32 top;    // 0x38
    u8 pad3c[0x48 - 0x3c];
};

struct CHARACTERDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x16 - 8];
    i16 icon_special; // 0x16
    u8 pad18[0x48 - 0x18];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern i32 FreePlayModelCount;

struct Unk005c2250FreePlay {
    i16 id;
    i16 pad2;
};
struct APICHARACTERMODELLIST;
extern APICHARACTERMODELLIST FreePlayModelList[];
struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);

struct Unk005b29e0GameChar {
    u8 pad0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags13c;
    u8 padf4[0xf8 - 0xf4];
    u32 flags148;
    u8 padfc[0x1cc - 0xfc];
};

extern GAMECHARACTERDATA_s *GCDataList;
extern i32 VehicleArea;
u32 Cheats_CheckFlags(u32 flags);
i32 AreaFromMiniKitID(i32 minikitId);
extern AREASAVE_s *Game_AreaSave;

struct Unk005c2250AreaSave {
    u8 pad0[6];
    u8 minikit_complete; // 0x06
    u8 pad7[5];
};

extern TERRSURFACE_s LayerTypes[17];
i32 Collection_Got(i32 id);

struct Unk005c2250CharData54 {
    u8 pad0[0x18];
    void (*move_fn)(GameObject_s *); // 0x18
};

void Move_DEFAULT(GameObject_s *object);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern GAMECAMERA_s *GameCam;
extern i32 g_unk00933c5c;
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
extern void (*Player_ToggledCharacterFn)(GameObject_s *, i32);

typedef struct GAMECHARACTERDATA_s {
    u8 pad0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags144; // 0xf8
    u32 flags148; // 0xfc
    u8 pad100[0x1cc - 0x100];
} GCDATA;

i32 Customiser_GetSlotState_005f2af0(i32 i);
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};
struct GAMEPAD_s;
i32 GetUnk009084e0(void);
extern u32 g_unk0093313c;

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};
struct CHARACTERMODEL_s;
struct APIANIMATION_s;

struct APICHARSYS_s {
    i32 character_count;        // 0x00
    i32 model_capacity;         // 0x04
    i32 model_id_capacity;      // 0x08
    i32 permanent_model_count;  // 0x0c
    i32 loaded_model_count;     // 0x10
    i32 animation_capacity;     // 0x14
    CHARACTERMODEL_s *models;   // 0x18
    i16 *playermodelids;        // 0x1c
    CHARACTERDATA *char_data;   // 0x20
    APIANIMATION_s *animations; // 0x24
    i32 i28;                    // 0x28
    i32 animation_count;        // 0x2c
    i32 i30;                    // 0x30
    void *set_creature_lights;  // 0x34
};
struct NUHGOBJ_EVAL;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

struct Unklb1x005c2230FreePlay {
    i16 id;   // 0x00
    i16 pad2; // 0x02
};

extern TERRSURFACE_s g_unk009359b8[17];

// from lb1 gameapi/unk_005c1260.cpp
void FUN_005b29e0(GameObject_s *object, i32 direction, i32 sound) {
    f32 hold_time = object->f1234;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    i32 old_id;
    i32 left;
    i32 right;
    i32 index;
    i32 attempts;
    i32 id;
    i32 collected;
    i32 area;
    i32 allowed;
    u32 left_mask;
    u32 right_mask;

    FULLDEBUGTOGGLE = 0;
    if ((world->area != NULL && (world->area->flags & 0x40) && Customiser_GetSlotState_005f2af0(0) != 2 &&
         Customiser_GetSlotState_005f2af0(1) != 2) ||
        FadeSys.fade != 0.0f || (CInfo[object->b9db].flags & 0x100) != 0 || object->p1158 != NULL ||
        (((struct CHARACTERDATA *)object->p54)->game_character->flags148 & 0x200000) != 0 || FreePlay == 0) {
        return;
    }
    if ((MiniCutCam != 0 && (object->flags1fc & 0x80) && !(object->flags1fc & 0x100)) || object->b257 != 0 ||
        (i32)((struct GAMEPAD_s *)object->p112c) == GetUnk009084e0()) {
        object->f1234 = TOGGLEHOLDTIME;
        return;
    }
    if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY &&
        (object->b9d9 == 1 || object->b9d9 == 0 || object->b9d9 == 4)) {
        return;
    }
    old_id = object->type15b0;
    if (direction != 0) {
        left = 0;
        right = 0;
        if (direction >= 1) {
            right = 1;
        } else {
            left = 1;
        }
    } else {
        left_mask = GAMEPAD_TOGGLELEFT;
        right_mask = g_unk0093313c;
        if (LIFTPLAYER != 0) {
            left_mask &= ~GAMEPAD_LIFT;
            right_mask &= ~GAMEPAD_LIFT;
        }
        left = ((struct GAMEPAD_s *)object->p112c)->buttons_pressed & left_mask;
        right = ((struct GAMEPAD_s *)object->p112c)->buttons_pressed & right_mask;
        if (left != 0 && right != 0) {
            right = 0;
            left = 0;
        }
        if (left == 0 && right == 0 && (object->flags1fc & 0x80)) {
            left = ((struct GAMEPAD_s *)object->p112c)->buttons_held & left_mask;
            right = ((struct GAMEPAD_s *)object->p112c)->buttons_held & right_mask;
            if (left != 0 && right != 0) {
                right = 0;
                left = 0;
            }
            if (left == 0 && right == 0) {
                object->f1234 = TOGGLEHOLDTIME;
            } else {
                hold_time = object->f1234 - FRAMETIME;
                object->f1234 = hold_time;
                if (object->f1234 <= 0.0f) {
                    object->f1234 = TOGGLEREPEATTIME;
                } else {
                    right = 0;
                    left = 0;
                }
            }
        }
        hold_time = object->f1234;
        if (left == 0 && right == 0) {
            return;
        }
    }
    allowed = 0;
    if (Player_ToggleSubCharacterFn != NULL && Player_ToggleSubCharacterFn(object, left, sound) != 0) {
        return;
    }
    for (index = 0; index < apicharsys->loaded_model_count; ++index) {
        if (object->type15b0 == apicharsys->models[index].model_id) {
            break;
        }
    }
    if (index == apicharsys->loaded_model_count) {
        return;
    }
    attempts = 0;
    do {
        if (left != 0) {
            if (--index == -1) {
                index = apicharsys->loaded_model_count - 1;
            }
        } else if (++index == apicharsys->loaded_model_count) {
            index = 0;
        }
        id = apicharsys->models[index].model_id;
        ++attempts;
        collected = InCollectList_Index(id, (struct CollectEntry_s *)NULL, 0);
        if (!(apicharsys->models[index].flags & 1)) {
            continue;
        }
        if (collected == -1 && !(GCDataList[id].flags13c & 0x80000000) && !(GCDataList[id].flags144 & 0x4000000) &&
            !(VehicleArea != 0 && BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 && (GCDataList[id].flags144 & 0x8000000))) {
            continue;
        }
        if (VehicleArea != 0) {
            if (!(CDataList[id].model_flags & 0x2000) && !(BonusArea != 0 && (CDataList[id].model_flags & 0x4000000)) &&
                !(GCDataList[id].flags13c & 0x80000000) &&
                !(BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 && (GCDataList[id].flags144 & 0x8000000))) {
                continue;
            }
            if (BonusArea != 0) {
                area = AreaFromMiniKitID(id);
                if (area != -1) {
                    if (Game_AreaSave == NULL || Game_AreaSave[area].minikit_complete == 0) {
                        continue;
                    }
                } else if (!(GCDataList[id].flags13c & 0x80000000) &&
                           !(BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 && (GCDataList[id].flags144 & 0x8000000))) {
                    continue;
                }
                if (object->b24f >= 0 && object->b24f < 17 && (g_unk009359b8[object->b24f].flags_14 & 1) &&
                    GCDataList[id].hover_height <= 0.0f) {
                    continue;
                }
            }
        } else if ((CDataList[id].model_flags & 0x2000) || (GCDataList[id].flags13c & 0x40)) {
            continue;
        }
        if (BonusArea == 0 || VehicleArea == 0) {
            if (GCDataList[id].flags13c & 0x80000000) {
                if (!(object->flags1fc & 0x80)) {
                    continue;
                }
                if (Cheats_CheckFlags(0x100) == 0) {
                    continue;
                }
            } else {
                if (!(object->flags1fc & 0x80) && collected == -1 && !(GCDataList[id].flags144 & 0x4000000)) {
                    continue;
                }
                if (!(GCDataList[id].flags144 & 0x4000000) && (collected == -1 || Collection_Got(id) == 0)) {
                    continue;
                }
            }
        }
        if (object->f21c != 2000000.0f && object->f224 != 2000000.0f && ((struct CHARACTERDATA *)object->p54)->move_fn != Move_DEFAULT &&
            CDataList[id].top - CDataList[id].bottom >= (f32)((f64)object->f224 - object->f21c)) {
            GameAudio_PlaySfx(0x3b, &object->v80, 0, 0);
            continue;
        }
        allowed = 1;
    } while (attempts <= apicharsys->loaded_model_count && allowed == 0 && id != object->type15b0);
    if (attempts >= apicharsys->loaded_model_count || allowed == 0) {
        return;
    }
    if (object->flags1fc & 0x80) {
        Hint_SetComplete(LEGOHINT_FREEPLAYTOGGLE);
        if (VehicleArea == 0) {
            GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        }
    }
    NewPlayerCharacter((char *)object, id, old_id, 1);
    RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
    if (Player_ToggledCharacterFn != NULL) {
        Player_ToggledCharacterFn(object, left);
    }
    object->f1234 = hold_time;
    if (sound != 0) {
        if (left != 0) {
            GameAudio_PlaySfx(0x2c, &object->v80, 0, 0);
        } else if (right != 0) {
            GameAudio_PlaySfx(0x2d, &object->v80, 0, 0);
        }
    }
}

// from lb1 gameapi/unk_005c1280.cpp
i32 PlayerToggle_UpdateHint(HINT_s *hint) {
    if ((WORLD->area != NULL && (WORLD->area->flags & 0x40)) || hint->b16 != 0 || FreePlay == 0 ||
        (player != NULL && (player->b1fc & 0x80) && player->p1158 != NULL) ||
        (player2 != NULL && (player2->b1fc & 0x80) && player2->p1158 != NULL)) {
        return 0;
    }
    return 1;
}

i32 Players_BothActive() {
    if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 && (Player[1]->flags1fc & 0x80)) {
        return 1;
    }
    return 0;
}

i32 FUN_005b33c0(GameObject_s *obj) {
    if (Cheats_CheckFlags(0x8000000)) {
        return 1;
    }
    if (obj != NULL && obj->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

i32 FUN_005b3380(GameObject_s *obj) {
    if (Cheats_CheckFlags(0x400)) {
        return 1;
    }
    if (obj != NULL && obj->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

i32 FUN_005b32d0(GameObject_s *obj) {
    if (Cheats_CheckFlags(2)) {
        return 1;
    }
    if (obj != NULL && obj->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005c1260.cpp
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt) {
    i32 player;
    u64 flags = *(u64 *)((u8 *)bolt + 0xf0);
    if (flags & 1) {
        player = 0;
    } else if (flags & 2) {
        player = 1;
    } else {
        return 0;
    }
    return FUN_005b32d0(Player[player]);
}

i32 FUN_005b3290(GameObject_s *obj) {
    if (Cheats_CheckFlags(0x80000)) {
        return 1;
    }
    if (obj != NULL && obj->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

i32 FUN_005b3250(GameObject_s *obj) {
    if (Cheats_CheckFlags(0x4000)) {
        return 1;
    }
    if (obj != NULL && obj->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

i32 FUN_005b3210(GameObject_s *obj) {
    if (Cheats_CheckFlags(0x80)) {
        return 1;
    }
    if (obj != NULL && obj->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

typedef struct bolt {
    u8 pad0[0xf0];
    u64 flags; // 0xf0
} bolt;

i32 Player_HasDoubleBoltDamage(GameObject_s *object);

// from lb1 gameapi/unk_005c1280.cpp
i32 Player_HasFastMech(GameObject_s *object) {
    if (Cheats_CheckFlags(0x10000000) != 0) {
        return 1;
    }
    if (object != 0 && object->f1278 > 0.0f) {
        return 1;
    }
    return 0;
}

i32 ActivePlayerInRange(nuvec_s *position, float range_squared, float *distance_squared) {
    f32 distance;
    i32 i;
    for (i = 0; i < 8; i++) {
        if (Player[i] != 0 && (Player[i]->flags1fc & 0x80) && (distance = NuVecDistSqr(&Player[i]->v80, position, 0)) < range_squared) {
            if (distance_squared != 0) {
                *distance_squared = distance;
            }
            return 1;
        }
    }
    return 0;
}

struct CHARFILTER_s {
    u8 pad0[4];
    u32 flags4; // 0x04
    u8 pad8[0x24 - 8];
    u8 *game_character; // 0x24
};

extern "C" GameObject_s *Player[8];

struct FilterCharSys {
    i32 count; // 0x00
    u8 pad4[0x1c - 4];
    i16 *ids; // 0x1c
};

struct FilterGameChar {
    u8 pad0[0xf0];
    u32 flags; // 0xf0
    u8 padf4[0x1a0 - 0xf4];
    i8 movement_type; // 0x1a0
    u8 pad1a1[0x1cc - 0x1a1];
};

struct FilterChar {
    u8 pad0[4];
    u32 flags; // 0x04
    u8 pad8[0x48 - 8];
};

i32 Players_HaveCharacter(u32 model_flags, u32 flags, u32 carry_flags, i32 movement_type, i32 unused, i32 all) {
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *player = Player[i];
        if (player != 0 && player->p54 != 0) {
            CHARFILTER_s *data = (CHARFILTER_s *)player->p54;
            if (carry_flags != 0) {
                u8 *carry = *(u8 **)((u8 *)player + 0x112c);
                if (carry != 0 && (*(u32 *)(carry + 0xc) & carry_flags) == carry_flags) {
                    if (all == 0) {
                        return 1;
                    }
                } else if (all != 0) {
                    continue;
                }
            }
            if (model_flags != 0) {
                if ((data->flags4 & model_flags) == model_flags) {
                    if (all == 0) {
                        return 1;
                    }
                } else if (all != 0) {
                    continue;
                }
            }
            if (flags != 0) {
                if ((*(u32 *)(data->game_character + 0xf0) & flags) == flags) {
                    if (all == 0) {
                        return 1;
                    }
                } else if (all != 0) {
                    continue;
                }
            }
            if (movement_type == -1 || *(i8 *)(data->game_character + 0x1a0) == movement_type || all == 0) {
                return 1;
            }
        }
    }
    if (FreePlay != 0) {
        for (i32 i = 0; i < ((FilterCharSys *)apicharsys)->count; i++) {
            if (((FilterCharSys *)apicharsys)->ids[i] == -1) {
                continue;
            }
            if ((((FilterGameChar *)GCDataList)[i].flags & 0x80000000) && !Cheats_CheckFlags(0x100)) {
                continue;
            }
            if (model_flags != 0) {
                if ((((FilterChar *)CDataList)[i].flags & model_flags) == model_flags) {
                    if (all == 0) {
                        return 1;
                    }
                } else if (all != 0) {
                    continue;
                }
            }
            if (flags != 0) {
                if ((((FilterGameChar *)GCDataList)[i].flags & flags) == flags) {
                    if (all == 0) {
                        return 1;
                    }
                } else if (all != 0) {
                    continue;
                }
            }
            if (movement_type == -1 || ((FilterGameChar *)GCDataList)[i].movement_type == movement_type) {
                return 1;
            }
        }
    }
    return 0;
}

extern i32 g_unk00aae248;
extern "C" STATUSCOLLECT_s *CustomiserCompletionSave;

struct Unk00acad34 {
    u8 pad0[0x78 - 0x0];
    i16 id_weirdo1;
    i16 id_weirdo2;
};

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active; // 0x24
    f32 f28;    // 0x28
    u8 pad2c[0x30 - 0x2c];
    f32 position[3]; // 0x30
    i32 unknown_3c[5];
    i32 angle; // 0x50
    i32 unknown_54[3];
};

struct Cust006130b0Obj {
    u8 *saved;          // 0x00
    Unk00acad34 *chars; // 0x04
    i32 unknown_08[8];  // 0x08
    f32 f28;            // 0x28
    i32 f2c[2];         // 0x2c
    u8 pad34[0x40 - 0x34];
    i32 f40;    // 0x40
    f32 f44[2]; // 0x44
    i32 f4c[2]; // 0x4c
    i32 f54;    // 0x54
    u8 pad58[0x88 - 0x58];
    i32 f88; // 0x88
    u8 pad8c[0xd4 - 0x8c];
    i32 fd4[2];                          // 0xd4
    f32 mtx[32];                         // 0xdc, two matrices
    f32 f15c[2][4];                      // 0x15c
    i32 rot[6];                          // 0x17c, two sets of angles
    f32 f194[2];                         // 0x194
    CustomiserRecord00acaec0 records[2]; // 0x19c
    void *material;                      // 0x25c
    u32 buffer_start;                    // 0x260
    u32 buffer;                          // 0x264
    u32 buffer_end;                      // 0x268
    u32 load_state;                      // 0x26c
    u8 pad270[0x27c - 0x270];
    f32 f27c; // 0x27c
    i32 f280; // 0x280
    Cust006130b0Obj();
};

extern "C" Cust006130b0Obj g_obj0093665c;

i32 CanPullLevers(i32 character_id);

// from lb1 gameapi/unk_005c1260.cpp
i32 FUN_005b3650(i32 character_id) {
    if (GCDataList[character_id].flags13c & 0x10) {
        return 0;
    }
    return CanPullLevers(character_id) != 0;
}

// from lb1 gameapi/unk_005c1280.cpp
i32 SuperWeirdo(GameObject_s *object) {
    if (g_unk00aae248 != 0 && (object->b1fc & 0x80) && CustomiserCompletionSave != NULL && (CustomiserCompletionSave->flags & 1) &&
        g_obj0093665c.chars != NULL &&
        (object->type15b0 == g_obj0093665c.chars->id_weirdo1 || object->type15b0 == g_obj0093665c.chars->id_weirdo2)) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/terrain_unk.cpp
void Unk_005b36d0(void) {
}

typedef struct FLIGHTWORLD_s WORLDINFO;

struct FLIGHTTURRET {
    u8 pad0[0xe4];
    nuvec_s *pe4; // 0xe4
    u8 pade8[0xf8 - 0xe8];
    f32 ff8; // 0xf8
    u8 padfc[0x12c - 0xfc];
    u8 b12c; // 0x12c
    u8 b12d; // 0x12d
    u8 pad12e[0x13a - 0x12e];
    u16 flags; // 0x13a
};

struct FLIGHTBLOWUP {
    u8 pad0[0xa0];
    u32 flags; // 0xa0
};

struct FLIGHTTURRETENT {
    FLIGHTTURRET *turret; // 0x00
    FLIGHTBLOWUP *blowup; // 0x04
    u16 count;            // 0x08
    u16 index;            // 0x0a
    nuvec_s *vecs;        // 0x0c
    u16 state;            // 0x10
    f32 timer;            // 0x14
};
typedef struct GIZAIMESSAGE_s GIZAIMESSAGE;
typedef struct FLIGHTOBJ_s FLIGHTOBJ;

typedef struct FLIGHTDATA_s {
    i32 count;
    FLIGHTTURRETENT ent[3];
    i32 vcount;
    nuvec_s vecs[10];
    GIZAIMESSAGE *mad_turret[2];
    FLIGHTOBJ *boss_chopper;
    u8 padd4[0xa660 - 0xd4];
} FLIGHTDATA;

extern "C" FLIGHTDATA WorldInfo;

// from lb1 legogame/unk_0050bda0.cpp
void Flight_Init(WORLDINFO *world) {
    memset(&WorldInfo, 0, sizeof(WorldInfo));
}

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.

struct GAMEMESSAGE_s {
    u8 pad000[0x101];
    i8 player; // 0x101, 0/1 = that player's pad, else all players
};
struct VuVec;

struct __declspec(align(16)) IDVEC2_s {
    f32 x, y, z, w;
};

// Mac: class VuVec; the clipper's operators (xyz only).
struct __declspec(align(16)) ClipVec {
    f32 x, y, z, w;

    ClipVec operator-(const ClipVec &o) const {
        ClipVec r;
        r.x = x - o.x;
        r.y = y - o.y;
        r.z = z - o.z;
        return r;
    }

    ClipVec operator*(f32 s) const {
        ClipVec r;
        r.x = x * s;
        r.y = y * s;
        r.z = z * s;
        return r;
    }

    ClipVec operator/(f32 s) const {
        ClipVec r;
        f32 inv = 1.0f / s;
        r.x = x * inv;
        r.y = y * inv;
        r.z = z * inv;
        return r;
    }

    ClipVec operator+(const ClipVec &o) const {
        ClipVec r;
        r.x = o.x + x;
        r.y = o.y + y;
        r.z = o.z + z;
        return r;
    }

    ClipVec &operator=(const ClipVec &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct __declspec(align(16)) IDVec {
    f32 x, y, z, w;

    IDVec operator*(f32 s) const {
        IDVec r;
        f32 rx = x * s;
        f32 ry = y * s;
        f32 rz = z * s;
        r.x = rx;
        r.y = ry;
        r.z = rz;
        return r;
    }

    IDVec &operator+=(const IDVec &o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }

    IDVec &operator-=(const IDVec &o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }

    void SetCopy(const f32 *src) {
        x = src[0];
        y = src[1];
        z = src[2];
        w = src[3];
    }
};

struct __declspec(align(16)) Unklb1x005c63c0V {
    f32 x, y, z, w;
};

// Mac: class VuVec (16 bytes, 16-aligned) and its inline operators, as far as
// they are used here.

// A 16-byte vector member viewed as the class.
#define IDV(v) (*(VuVec *)(v))
