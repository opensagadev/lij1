// legogame/unk_005b2150.cpp: ported from lb1.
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

SAGA_DEFINE_VUVEC_CONSTANTS()
struct GameObject_s;

struct nuhspecial_s;

struct BOLT_s;

#include <stdlib.h>
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuplane.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
i32 g_unk00933bf4 = -1;
i32 g_unk00933bf8 = -1;
i32 g_unk00933bfc = -1;
extern "C" {
    i32 LEGOCONTEXT_HOLD = -1;
}
i32 g_unk00933c04 = -1;
i32 g_unk00933c08 = -1;
i32 g_unk00933c0c = -1;
i32 g_unk00960490 = -1;
i32 g_unk00960494 = -1;
i32 g_unk00933c18 = -1;
i32 g_unk00933c1c = -1;
i32 g_unk00933c20 = -1;
extern "C" {
    i32 ZipUpWallShuffleContext = -1;
    i32 LEGOCONTEXT_COMBO = -1;
    i32 g_unk00933c2c = -1;
    i32 LEGOCONTEXT_PUSH = -1;
}
i32 g_unk00933c34 = -1;
i32 g_unk009604bc = -1;
i32 g_unk00933c3c = -1;
i32 g_unk00933c40 = -1;
i32 g_unk009604c8 = -1;
i32 g_unk00933c48 = -1;
extern "C" {
    i32 LEGOCONTEXT_WEAPONIN = -1;
    i32 LEGOCONTEXT_WEAPONOUT = -1;
}
i32 g_unk00933c54 = -1;
u8 g_unk00933c58 = 255;
i32 g_unk00933c5c = -1;
i32 g_unk00933c60 = -1;
i32 g_unk00933c64 = -1;
i32 g_unk00933c74 = -1;
i32 LEGOCONTEXT_SUPERCARRY = -1;
i32 g_unk00933c7c = -1;
i32 g_unk00933c80 = -1;
i32 g_unk00933c84 = -1;
i32 g_unk00933c88 = -1;
i32 g_unk00933c8c = -1;
i32 g_unk00933c90 = -1;
i32 g_unk00933c94 = -1;
i32 g_unk00933c98 = -1;
extern "C" {
    i32 ZipUpLandCombatRollContext = -1;
}
i32 g_unk00933ca0 = -1;
extern "C" {
    i32 LEGOCONTEXT_SPECIALMOVE_ATTACKER = -1;
}
i32 g_unk00933ca8 = -1;
i32 g_unk00933cac = -1;
i32 g_unk00933cb0 = -1;
i32 g_unk00933cb4 = -1;
i32 g_unk00933cb8 = -1;
i32 g_unk00933cbc = -1;
i32 g_unk00933cc0 = -1;
i32 g_unk00933cc4 = -1;
i32 g_unk00933cc8 = -1;
i32 g_playeritem_lb1x_960_550 = -1;
i32 g_unk00933cd0 = -1;
i32 LEGOCONTEXT_TECHNO = -1;
i32 g_unk00933cd8 = -1;
i32 g_unk00933cdc = -1;
i32 g_unk00960564 = -1;
i32 g_unk00933ce4 = -1;
i32 g_unk00933ce8 = -1;
i32 g_unk00933cf0 = -1;
i32 g_unk00933cf4 = -1;
i32 g_unk00933cf8 = -1;
i32 g_unk00933cfc = -1;
extern "C" {
    i32 g_unk00933d00 = -1;
}
i32 g_unk00933d04 = -1;
i32 g_unk00933d08 = -1;
i32 g_unk00933d0c = -1;
i32 g_unk00933d10 = -1;
i32 PlayerID[2] = {-1, -1};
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

struct Unklb1x005c3d40Vec4_5b2150 {
    f32 x, y, z, w;
    Unklb1x005c3d40Vec4_5b2150 &operator=(const Unklb1x005c3d40Vec4_5b2150 &v);
};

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

extern "C" PLAYERSTARTENTRY PlayerStart[8];

extern "C" i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);

// from lb1 legogame/unk_005be5b0.cpp
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room, i16 room, nugscn_s *scene) {
    if (enabled != 0) {
        object->portal_update_room = update_room;
        object->portal_enabled = 1;
        if (room != -1) {
            object->room = room;
        } else {
            object->room = scene != NULL ? NuPortalWhichRoom((nugscn_s *)scene, &object->v80) : -1;
        }
    } else {
        object->portal_enabled = 0;
    }
}

extern nuvec_s plr_lastpos;
void InitSurfaceInfo(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *object, i32 a);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);

// from lb1 legogame/unk_005be5b0.cpp
// Mac order between PortalGameObject and UpdateLastSafePosition; saga body.
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle, AIPATHINFO *path_info, i32 set_on_surface) {
    object->position = *position;
    object->u246 = angle;
    *(u16 *)((char *)object + 0x58) = angle;
    object->facing_angle = angle;
    object->facing_angle = angle;
    object->v80 = object->position;
    object->v98 = object->position;
    plr_lastpos = object->v80;
    object->v8c = object->v80;
    object->respawn_position = object->position;
    object->last_safe_position = object->position;
    object->saved_position = object->position;
    object->reset_velocity = v000;
    object->velocity = object->reset_velocity;
    InitSurfaceInfo(object);
    if (set_on_surface != 0) {
        SetObjOnSurface(object, 0);
    }
    if (path_info != NULL) {
        *(AIPATHINFO *)((u8 *)object + 0x3e8) = *path_info;
    } else {
        AISysGetCharacterPathPos(WORLD->aiSys2bf8, (GameObject_s *)object, (AIPACKET_s *)object->process290, 0xff, 1);
    }
}

// from lb1 legogame/unk_005be5b0.cpp
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter) {
    object->can_use_object = target;
    object->use_action_parameter = parameter;
    object->use_action = action;
    object->use_action2 = action2;
}

extern i32 g_unk00aca8f8;

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;

    union {
        void (*fn[5])(struct bolt_s *);

        struct {
            u8 pad44_48[0x4];
            u16 target_deg_near;
        };
    };

    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;

    union {
        nuhspecial_s obj;

        struct {
            u8 pad6c_70[0x4];
            f32 target_dist_mid;
            u16 target_deg_near_74;
            u16 target_deg_mid;
        };
    };

    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 Arcade_GetMode(u32 *flags);
extern i32 g_unk009604c0;
extern i32 g_unk00960524;
extern i32 g_unk009604c4;
extern CHARCONTEXTINFO *CInfo;

struct Unk_WorldApiObjSys {
    u8 pad0[8];
    u64 line_of_sight[64]; // 0x8, bit per object index
    u8 pad208[0x210 - 0x208];
    u32 flags210; // 0x210
};

i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *object);

GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id, f32 min_range_squared, GameObject_s *only, i32 any_side);

// from lb1 legogame/unk_005be5b0.cpp
void GameObjectGetRealPos(GameObject_s *object, nuvec_s *position) {
    position->x = object->position.x;
    position->y = object->bottom1524 * object->scale + object->position.y + (object->collision_max.y - object->collision_min.y) * 0.5f;
    position->z = object->position.z;
}

extern i32 PlayerStartSplineIndex;
extern i32 g_unk00acc650;
extern "C" i32 RenderHubFromCutscenePlayer;
extern i32 g_unk00ace83c;
extern "C" i32 hub_from_superstory;

struct EDATA_s {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
};

i32 FUN_0061fcd0(EDATA_s *o, u32 mask, u32 value);
extern EDATA_s *EDataList;
extern "C" u8 *Door_FindByIndex(WORLDINFO_s *ctx, i32 level, i32 id, nuvec_s *pos);
extern "C" i32 g_unk00936ca0;

typedef struct DOOR_s {
    char name[0x80];               // 0x00
    char camera_spline_name[0x20]; // 0x80
    nugspline_s *spline;           // 0xa0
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
    u8 locked;                     // 0xfb, set from "FALSE" by the ActivateDoor action
    nugspline_s *camera_spline;    // 0xfc
    f32 camera_wait;               // 0x100
    f32 camera_blend_time;         // 0x104
    u64 takeover_character_mask;   // 0x108
    NUPLANE plane;                 // 0x110
    void *cutscene;                // 0x120
    u32 pad124;
} DOOR_s;

extern "C" DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
extern i32 hub_from_arcade;
extern i32 hub_startoutsidebonusdoor_area;
extern AREADATA_s *ADataList;
extern char DoorExitName[];
extern "C" i32 StartDoorPositions(void);
extern nugspline_s *Door_CutSpline;
extern char Door_ExitCameraSplineName[];
extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
extern "C" nuvec_s Door_CutCamPos0;
extern "C" nuvec_s Door_CutCamPos1;
extern "C" i32 Door_UseCutCam;
extern __declspec(align(16)) NUVEC4 g_unk00acb6f0[2];

struct PLAYER_SOCK_START {
    i32 f0;
    i32 f4;
};

union PLAYER_POSITION_SOCK {
    i32 sock[14];
    PLAYER_SOCK_START start;
};

typedef struct SOCKSEGMENT_s { // size 0x80
    NUVEC min;                 // 0x00
    NUVEC max;                 // 0x0c
    NUVEC planes[6];           // 0x18
    NUVEC midpoint;            // 0x60
    NUVEC next_midpoint;       // 0x6c
    f32 length;                // 0x78
    f32 distance_from_start;   // 0x7c
} SOCKSEGMENT;

// LB1 layout: 0x184 bytes, 32 per system. Offsets up to 0xd8 follow saga-pc
// socksys.h; from 0xdc LB1 has a single overlap mask dword.
struct SockObject {
    u8 pad[0xc];
};

typedef struct SOCK_s {
    struct nugspline_s *cam;     // 0x00
    struct nugspline_s *a;       // 0x04
    struct nugspline_s *b;       // 0x08
    struct nugspline_s *c;       // 0x0c
    struct nugspline_s *d;       // 0x10
    struct nugspline_s *mid;     // 0x14
    struct nugspline_s *left;    // 0x18
    struct nugspline_s *right;   // 0x1c
    struct nugspline_s *look;    // 0x20
    struct nugspline_s *lateral; // 0x24
    struct nugspline_s *trackin; // 0x28
    struct nugspline_s *limit;   // 0x2c
    u16 length;                  // 0x30
    u8 valid;                    // 0x32

    union {
        u8 looped;
        u8 looping; // 0x33
    };

    SOCKSEGMENT *segments;          // 0x34
    SOCKROT *cam_rotations;         // 0x38
    SOCKROT *mid_rotations;         // 0x3c
    NUVEC min;                      // 0x40
    NUVEC max;                      // 0x4c
    NUVEC center;                   // 0x58
    f32 extent;                     // 0x64
    u16 flags;                      // 0x68 (0x100 = turned off)
    u16 player_flags;               // 0x6a, 1 = one player only, 2 = two only
    u8 pad6c;                       // 0x6c
    u8 look_ahead_segments;         // 0x6d
    u16 input_yaw;                  // 0x6e
    u8 pad70[0x74 - 0x70];          // 0x70
    f32 mid_force_inner_radius;     // 0x074, saga-pc socksys.h
    f32 mid_force_outer_radius;     // 0x078, saga-pc socksys.h
    f32 look_scale;                 // 0x07c
    f32 look_width;                 // 0x080
    f32 look_height;                // 0x084
    f32 look_ratio_xz;              // 0x088
    f32 look_ratio_y;               // 0x08c
    f32 camera_position_seek;       // 0x090
    f32 camera_angle_seek;          // 0x094
    f32 loop_length;                // 0x098
    f32 camera_local_x_ratio;       // 0x09c
    f32 camera_vertical_ratio;      // 0x0a0
    f32 camera_lateral_ratio;       // 0x0a4
    NUVEC camera_arena_offset;      // 0x0a8, saga-pc socksys.h
    f32 camera_rail_offset;         // 0x0b4, saga-pc socksys.h
    NUVEC camera_arena_blend;       // 0x0b8, saga-pc socksys.h
    f32 camera_distance_to_target;  // 0x0c4
    f32 camera_pullback_ratio;      // 0x0c8
    f32 single_player_pullback;     // 0x0cc
    f32 two_player_pullback;        // 0x0d0
    f32 camera_height_above_ground; // 0x0d4
    f32 camera_shake;               // 0x0d8
    u32 overlap_exclusion_mask[1];  // 0xdc
    char name[0x10];                // 0xe0
    f32 overlap_blend_ratio;        // 0xf0
    struct SockObject *objects;     // 0xf4
    u16 object_count;               // 0xf8
    u8 pad3[0xfc - 0xfa];

    struct {
        u8 value;
        i8 edge;
    } blend_entries[4]; // 0xfc

    i32 blend_count; // 0x104
    f32 f108;
    f32 f10c;
    f32 f110;
    f32 f114;
    f32 f118;
    f32 f11c;
    f32 camera_tilt_angle_change; // 0x120, saga-pc socksys.h
    f32 camera_tilt_angle_rate;   // 0x124, saga-pc socksys.h
    f32 f128;
    i32 f12c;
    f32 f130;
    i32 f134;
    i32 f138;
    u8 pad4[0x184 - 0x13c];
} SOCK;

typedef struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
} SOCKSYS;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

extern "C" void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);

f32 Unk_InlineUser_005b1b30(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_005b1bd0(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_005b1be0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_005b1be0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_005b1be0(v, x, y, z, w);
}

// from lb1 gameapi/unk_005c1280.cpp
void Players_InitPositions(WORLDINFO_s *world) {
    i32 bonus = world->area != NULL && (world->area->flags & 4) != 0;
    nugspline_s *spline;
    i32 first_pair;
    i32 index;
    for (index = 0; index < 8; ++index) {
        PlayerStart[index].pos = &v000;
        PlayerStart[index].angle = 0;
    }
    if (world->start_door != NULL && !bonus) {
        spline = world->start_door->spline;
        first_pair = 2;
    } else {
        if (PlayerStartSplineIndex != -1) {
            spline = world->camera_splines[PlayerStartSplineIndex];
        } else {
            spline = NULL;
        }
        first_pair = 0;
    }
    if (spline != NULL) {
        i32 pair = first_pair;
        for (index = 0; index < 8; ++index) {
            nuvec_s direction;
            i32 point = pair * 2;
            PlayerStart[index].pos = &spline->pts[point];
            NuVecSub(&direction, &spline->pts[point + 1], PlayerStart[index].pos);
            PlayerStart[index].angle = NuAtan2D(direction.x, direction.z);
            ++pair;
            if (pair * 2 + 2 > spline->length) {
                pair = first_pair;
            }
        }
        if (bonus && spline->length >= 4) {
            i32 count = spline->length / 4;
            i32 start = qrand() / (65535 / count + 1) * 4;
            PlayerStart->pos = &spline->pts[start];
            PlayerStart->angle = NuAtan2D(spline->pts[start + 1].x - PlayerStart->pos->x, spline->pts[start + 1].z - PlayerStart->pos->z);
            PlayerStart[1].pos = &spline->pts[start + 2];
            PlayerStart[1].angle =
                NuAtan2D(spline->pts[start + 3].x - PlayerStart->pos->x, spline->pts[start + 3].z - PlayerStart[1].pos->z);
        }
    }
    if ((world->area != NULL && (world->area->flags & 0x40) != 0 && g_unk00acc650 != world->i124 && RenderHubFromCutscenePlayer == 0) ||
        g_unk00ace83c != 0) {
        void *door = NULL;
        if (hub_from_superstory != -1) {
            i32 area = FUN_0061fcd0(&EDataList[hub_from_superstory], 5, 5);
            door = Door_FindByIndex(world, area, -1, NULL);
        } else if (g_unk00936ca0 != -1) {
            door = Door_FindByName(world, "mission_door");
        } else if (hub_from_arcade != -1) {
            door = Door_FindByName(world, "door_to_network");
        } else if (hub_startoutsidebonusdoor_area != -1) {
            door = Door_FindByIndex(world, hub_startoutsidebonusdoor_area, -1, NULL);
        } else if (g_unk00ace83c != 0) {
            door = Door_FindByName(world, "door_from_cutscene");
        } else if (g_unk00acc650 != -1) {
            i32 area;
            i32 episode;
            if ((ADataList[g_unk00acc650].flags & 4) != 0 && (episode = (i8)ADataList[g_unk00acc650].episode_index) != -1) {
                area = FUN_0061fcd0(&EDataList[episode], 5, 5);
                if (area == -1) {
                    area = g_unk00acc650;
                }
            } else {
                area = g_unk00acc650;
            }
            door = Door_FindByIndex(world, area, -1, NULL);
        }
        if (door != NULL) {
            NuStrCpy(DoorExitName, (const char *)door);
        }
    }
    StartDoorPositions();
    Door_CutSpline = NULL;
    if (Door_ExitCameraSplineName[0] != '\0') {
        nugspline_s *camera = NuSplineFind(world->scn140, Door_ExitCameraSplineName);
        Door_CutSpline = camera;
        if (camera != NULL) {
            Door_CutCamPos0 = camera->pts[0];
            Door_CutCamPos1 = camera->pts[1];
        } else {
            Door_UseCutCam = 0;
        }
    }
    Door_ExitCameraSplineName[0] = '\0';
    for (index = 0; index < 8; ++index) {
        PLAYER_POSITION_SOCK position;
        ComplexSockPosition(world->sock_sys, PlayerStart[index].pos, -1, -1, (SOCKPOSITION *)&position);
        *(PLAYER_SOCK_START *)PlayerStart[index].pad_0x4 = position.start;
    }
    if (world->area != NULL && (world->area->flags & 0x40) != 0) {
        hub_from_superstory = -1;
        g_unk00936ca0 = -1;
        hub_from_arcade = -1;
        RenderHubFromCutscenePlayer = 0;
    }
}

extern i32 g_unk00acb6c0;
extern i32 VehicleArea;
extern i32 GAMEDEMO;

struct RememberLevelData_s {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

struct RememberCharData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x48 - 8];
};

struct CHARACTERDATA_s {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
    u8 pad8[0xc - 8];
    char *file; // 0x0c
    u8 pad10[0x16 - 0x10];
    i16 icon_special; // 0x16
    u8 pad18[0x48 - 0x18];
};

extern "C" CHARACTERDATA_s *CDataList;
i32 Collection_Got(i32 id);

struct RememberGameCharData_s {
    u8 gap0[0xf8 - 0x0];
    u32 flags148;
    u8 padfc[0x1a0 - 0xfc];
    u8 b22b;
    u8 pad1dc[0x1cc - 0x1a1];
};

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
    u8 pad0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags13c; // 0xf0
    u8 padf4[0x1df - 0xf4];
    i8 weapon22b; // 0x1df
    u8 pad1e0[0x1f4 - 0x1e0];
} GCDATA;

extern GAMECHARACTERDATA_s *GCDataList;
extern i32 g_unk00960684[2];
extern i32 g_unk0096068c[2];

// from lb1 gameapi/unk_005c1280.cpp
void RememberPlayerIDs(i32 a, i32 b, i32 c) {
    if (VehicleArea != 0 || GAMEDEMO != 0) {
        return;
    }
    if (a == 0) {
        u32 flags = ((RememberLevelData_s *)WORLD->current_level)->flags;
        if (!(flags & 2) || (flags & 0x4e0)) {
            return;
        }
    }
    i32 ids[2];
    ids[0] = b;
    ids[1] = c;
    for (i32 i = 0; i < 2; i++) {
        i32 id = ids[i];
        if (id != -1 && !(((RememberCharData_s *)CDataList)[id].model_flags & 0x2000) && id != PlayerID[i]) {
            i32 got = Collection_Got(id);
            if (got != 0 && got == 1) {
                if (((RememberGameCharData_s *)GCDataList)[id].b22b != 0 && id != PlayerID[(i - 1) & 1]) {
                    PlayerID[i] = id;
                }
            }
        }
    }
    if (b != c && b == PlayerID[1] && c == PlayerID[0]) {
        i32 tmp = PlayerID[0];
        PlayerID[0] = PlayerID[1];
        PlayerID[1] = tmp;
    }
}

// from lb1 gameapi/unk_005c1280.cpp
GameObject_s *Player_FindByID(i32 id) {
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *object = Player[i];
        if (object != 0 && (object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->type15b0 == id) {
            return object;
        }
    }
    return 0;
}

nuvec_s *Player_StartPos(GameObject_s *obj) {
    i32 index;
    if (obj->b24c >= 0 && obj->b24c < 8) {
        index = obj->b24c;
    } else {
        index = obj->b259;
    }
    index %= 8;
    return PlayerStart[index].pos != 0 ? PlayerStart[index].pos : PlayerStart[0].pos;
}

extern "C" void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);

// from lb1 gameapi/unk_005c1280.cpp
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position) {
    nuvec_s total = {0.0f, 0.0f, 0.0f};
    f32 player_count = 0.0f;

    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && (Player[i]->flags1fc & 0x80)) {
            NuVecAdd(&total, &total, &Player[i]->position);
            player_count += 1.0f;
        }
    }

    if (player_count > 0.0f) {
        NuVecScale(position, &total, 1.0f / player_count);
        if (socket_position != 0) {
            ComplexSockPosition(WORLD->sock_sys, position, -1, -1, socket_position);
        }
        return 1;
    }

    if (socket_position != 0) {
        socket_position->sock_index = -1;
    }
    return 0;
}

extern "C" CHARACTERDATA_s *CDataList;

struct Unk00a94740Entry {
    u8 pad0[0xc];
    i32 *abilities; // 0x0c
    u8 pad10[0x6c - 0x10];
};

struct Unk00a8f1ac {
    i32 count; // 0x00, AvailableToPlayer loop bound
    u8 pad4[0x18 - 4];
    Unk00a94740Entry *entries; // 0x18
    i16 *character_entry;      // 0x1c, -1 = none
};

extern "C" Unk00a8f1ac *apicharsys;
extern i16 g_unk00934b34;

extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

// from saga-pc legoapi/players.cpp
extern "C" void SetPlayer(void) {
    if (Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0) {
        player = Player[0];
        if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0) {
            player2 = Player[1];
            return;
        }
    } else if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0) {
        player = Player[1];
    } else {
        player = NULL;
        return;
    }
    player2 = NULL;
}

i32 CanPullLevers(i32 character_id) {
    u32 flags = CDataList[character_id].model_flags;
    if ((flags & 0x01000010) == 0x01000010) {
        return 0;
    }
    if (flags & 0x00040088) {
        return 1;
    }
    if (g_unk00934b34 != 0) {
        i16 entry = apicharsys->character_entry[character_id];
        if (entry != -1 && apicharsys->entries[entry].abilities[g_unk00934b34] != 0) {
            return 1;
        }
    }
    return 0;
}

void ReleaseBuildIt(GameObject_s *object, i32 a);
void FUN_0062dfd0(GameObject_s *object);
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);
void FUN_005e64a0(GameObject_s *object);
void SuperCarry_Release(GameObject_s *object);
i32 FUN_0060c120(GameObject_s *object);
void ClearInnerFlag4(GameObject_s *object);
void Unk005d5fe0(GameObject_s *object);
void Lever_Release(GameObject_s *object);
void ZipUp_Release(GameObject_s *object);

// from lb1 gameapi/unk_005c1280.cpp
void Player_ClearContext(GameObject_s *object, i32 mode) {
    ReleaseBuildIt(object, 0);
    FUN_0062dfd0(object);
    if (Player_ClearContextFn != 0) {
        Player_ClearContextFn(object, mode);
    }
    FUN_005e64a0(object);
    SuperCarry_Release(object);
    FUN_0060c120(object);
    object->flags1310 &= ~0x3000;
    ClearInnerFlag4(object);
    Unk005d5fe0(object);
}

void ReleaseTakeOver(GameObject_s *object, i32 unk);

// from lb1 gameapi/unk_005c1280.cpp
void Player_ResetContexts(GameObject_s *object) {
    object->f9e8 = 0.0f;
    object->b9ec = -1;
    if (object->flags130c & 0x40000) {
        object->weapon_scale = 1.0f;
    } else {
        object->weapon_scale = 0.0f;
    }
    object->weapon_scale_rate = 5.0f;
    object->f11cc = 0.0f;
    object->weapon_scale_state = 0;
    object->f11d4 = 0.0f;
    object->b9db = -1;
    object->f11c4 = 0.0f;
    object->b9e0 = 0;
    object->b9df = 0;
    object->p112c->runtime_flags &= ~4;
    object->p112c->runtime_flags &= ~0x10;
    object->flags130c &= ~0x400;
    object->i11bc = 0;
    object->i11b0 = 0;
    i32 r = qrand();
    object->f1204 = 0.0f;
    object->f1208 = 0.0f;
    object->f11d0 = 0.0f;
    object->b132b = r / 0x8000;
    object->f1228 = 0.0f;
    object->f123c = 0.0f;
    object->s12fc = -1;
    object->s1300 = -1;
    object->s1302 = -1;
    object->s9d2 = 0;
    object->b9d8 = 0;
    object->b131c = 0;
    if (object->b9db == g_unk00933c3c) {
        ReleaseTakeOver(object, 1);
    }
    object->f1250 = 0.0f;
    object->f1264 = 0.0f;
    object->f1270 = 0.0f;
    object->f1274 = 0.0f;
}

struct Flags1fc {
    u32 pad : 7;
    u32 active : 1;
};

struct SetControlObject {
    u8 pad0[0x1fc];
    Flags1fc flags; // 0x1fc
};

extern "C" void (*SetPlayerControlFn)(GameObject_s *object);

// from lb1 gameapi/unk_005c1260.cpp
void SetPlayerControl(GameObject_s *object, i32 on) {
    ((SetControlObject *)object)->flags.active = on;
    if (SetPlayerControlFn != 0) {
        SetPlayerControlFn(object);
    }
}

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern CHARCONTEXTINFO_s *CInfo;
i32 NuAtan2D(f32 dx, f32 dy);
f32 SeekValF(f32 current, f32 target, f32 rate);

// from lb1 gameapi/unk_005c1260.cpp
void PushAway(nuvec_s *position, f32 radius, nuvec_s *minimum, nuvec_s *maximum, GameObject_s *object, GameObject_s *excluded,
              f32 speed_multiplier, u32 flags) {
    i32 count;
    nuvec_s bounds_min;
    nuvec_s bounds_max;
    nuvec_s target;
    if (object == NULL) {
        object = Obj;
        count = HIGHGAMEOBJECT;
    } else {
        count = 1;
    }
    if (minimum == NULL || maximum == NULL) {
        bounds_min.x = position->x - radius;
        bounds_min.y = position->y - radius;
        bounds_min.z = position->z - radius;
        bounds_max.x = position->x + radius;
        bounds_max.y = position->y + radius;
        bounds_max.z = position->z + radius;
        minimum = &bounds_min;
        maximum = &bounds_max;
    }
    for (i32 i = 0; i < count; ++i, ++object) {
        if (object == excluded) {
            continue;
        }
        u32 state = object->flags1fc;
        if (!(state & 1) || !(state & 0x1000) || object->b257 != 0 || (object->flags130c & 0x20) != 0) {
            continue;
        }
        if (flags & 4) {
            if (!(state & 0x80)) {
                continue;
            }
        } else if (flags & 8) {
            if (state & 0x80) {
                continue;
            }
        }
        if (flags & 0x10) {
            if (object->b24c == -1) {
                continue;
            }
        } else if (flags & 0x20) {
            if (object->b24c != -1) {
                continue;
            }
        }
        if ((flags & 2) && object->b24d == 0) {
            continue;
        }
        if (CInfo[object->b9db].flags & 0x40000000) {
            continue;
        }
        if (object->p54->p24->flags13c & 0x8000) {
            continue;
        }
        if (minimum->x > object->collision_max.x || maximum->x < object->collision_min.x || minimum->z > object->collision_max.z ||
            maximum->z < object->collision_min.z) {
            continue;
        }
        if ((flags & 1) && (minimum->y > object->collision_max.y || maximum->y < object->collision_min.y)) {
            continue;
        }
        f32 combined_radius = object->radius + radius;
        f32 dx = object->position.x - position->x;
        f32 dz = object->position.z - position->z;
        combined_radius *= combined_radius;
        if (dx * dx + dz * dz < combined_radius) {
            u16 angle;
            if (dx == 0.0f && dz == 0.0f) {
                angle = qrand();
            } else {
                angle = NuAtan2D(dx, dz);
            }
            f32 speed = object->p54->p24->run_speed * speed_multiplier;
            if (speed < 1.0f) {
                speed = 1.0f;
            } else if (speed > 3.0f) {
                speed = 3.0f;
            }
            target.x = speed * NuSinApprox(angle);
            target.z = speed * NuCosApprox(angle);
            object->velocity.x = SeekValF(object->velocity.x, target.x, 10.0f);
            object->velocity.z = SeekValF(object->velocity.z, target.z, 10.0f);
        }
    }
}

struct GAMECAMERA_s {
    u8 pad0[0x1bc - 0x0];
    f32 blend_time;
    f32 blend_duration;
    u8 pad1c4[0x1fc - 0x1c4];
    u16 input_yaw; // 0x1fc
};
struct GAMECHARACTERDATA_s;

typedef struct BOLT_s {
    u8 pad0[0xf0];
    u64 flags; // 0xf0
} BOLT_s;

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

#include "lb1/legogame/leveldata_unk.h"
extern TERRSURFACE_s SurfaceTypes[32];
extern TERRSURFACE_s g_unk009359b8[17];
extern i32 VehicleArea;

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
    struct CHARACTERANIM_s *animations;    // 0x10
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

extern CHARCONTEXTINFO *CInfo;
extern i32 g_unk00933cec;
extern i32 LevSafePlatID[2];
extern i32 (*LastSafePosExtraFn)(GameObject_s *object);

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

i32 NoLayerKill(GameObject_s *object);
extern f32 FRAMETIME;

// from lb1 batman/unk_005be590.cpp
void UpdateLastSafePosition(GameObject_s *object) {
    object->flags1414 &= ~0x400000;
    if (object->b257 == 0 && (g_unk00933c08 == -1 || object->b9db != g_unk00933c08) && !(object->b1fc & 4)) {
        object->v1c0 = object->position;
        GameObject_s *terrain_object =
            object->p1158 != NULL && g_unk00933c3c != -1 && object->b9db == g_unk00933c3c ? object->p1158 : object;
        i8 surface = terrain_object->surface;
        i32 unsafe;
        if (surface != -1 && (SurfaceTypes[surface].flags_14 & 0x8e041)) {
            unsafe = 1;
        } else {
            i8 layer = terrain_object->b24f;
            if (layer != -1 && ((g_unk009359b8[layer].flags_14 & 1) || layer == 9 || layer == 7)) {
                unsafe = 1;
            } else if (g_unk009359b8[layer].flags_14 & 0x700000) {
                unsafe = 1;
            } else {
                unsafe = 0;
            }
        }
        if (unsafe && VehicleArea != 0 && BonusArea != 0 &&
            ((struct CHARACTERDATA *)terrain_object->p54)->game_character->hover_height > 0.0f) {
            unsafe = 0;
        }
        i16 platform;
        if (!(object->flags1414 & 0x8) && !(CInfo[(char)object->b9db].flags & 0x800000000) &&
            (object->b24d != 0 ||
             (object->b9db != -1 && (object->b9db == g_unk00933c3c || object->b9db == g_unk00933ca0 || object->b9db == g_unk00933c40 ||
                                     object->b9db == g_unk00933cec)) ||
             VehicleArea != 0 ||
             ((((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000) &&
              ((struct CHARACTERDATA *)object->p54)->game_character->hover_height > 0.0f) ||
             ((((struct CHARACTERDATA *)object->p54)->model_flags & 0x8000) && object->b131c == 1)) &&
            object->f21c != 2000000.0f &&
            ((((platform = object->s15b8) == -1 || platform == LevSafePlatID[0] || platform == LevSafePlatID[1]) &&
              ((platform = object->supporting_platform_id) == -1 || platform == LevSafePlatID[0] || platform == LevSafePlatID[1])) ||
             (LastSafePosExtraFn != NULL && LastSafePosExtraFn(object))) &&
            object->lower_position.y > object->f21c - 0.1f && !unsafe) {
            object->flags1414 |= 0x400000;
            object->last_safe_position = object->position;
            object->fall_recovery_timer = 0.0f;
            if (((*(struct AIPATHINFO_s *)&object->path).flags & 1) &&
                (object->path_connection->traversal_flags[1] | object->path_connection->traversal_flags[0]) == 0) {
                if (object->last_takeover != NULL && !(object->flags1580 & 8) && (g_unk00933c40 == -1 || object->b9db != g_unk00933c40) &&
                    (g_unk00933c3c == -1 || object->b9db != g_unk00933c3c)) {
                    object->last_takeover = NULL;
                }
                object->respawn_position = object->position;
                object->flags1fc |= 0x2000;
            }
            if ((object->b24c == 0 || object->b24c == 1) && object->f1238 <= 0.0f &&
                g_unk00933024->blend_time >= g_unk00933024->blend_duration &&
                (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index != -1) {
                if (object->last_takeover != NULL && !(object->flags1580 & 8) && (g_unk00933c40 == -1 || object->b9db != g_unk00933c40) &&
                    (g_unk00933c3c == -1 || object->b9db != g_unk00933c3c)) {
                    object->last_takeover = NULL;
                }
                object->last_safe_camera_position = object->position;
            }
        } else {
            i8 edge_layer;
            if ((object->b1fc & 0x80) && (edge_layer = object->b24f) != -1 && (g_unk009359b8[edge_layer].flags_14 & 1) &&
                !NoLayerKill(object)) {
                if (object->fall_recovery_timer <= 0.0f) {
                    object->fall_hover_height = object->position.y;
                }
                object->fall_recovery_timer = object->fall_recovery_timer + FRAMETIME;
            } else {
                object->fall_recovery_timer = 0.0f;
            }
            if (WORLD->current_level->flags & 0x40000) {
                object->last_safe_position = object->position;
            }
        }
    }
    if (!(object->flags1414 & 0x1000000) && !(object->flags1fc & 0x80) && (g_unk00933ca0 == -1 || object->b9db != g_unk00933ca0) &&
        (object->flags1fc & 0x2000)) {
        if ((*(struct AIPATHINFO_s *)&object->path).flags & 1) {
            if (object->last_takeover != NULL && !(object->flags1580 & 8) && (g_unk00933c40 == -1 || object->b9db != g_unk00933c40) &&
                (g_unk00933c3c == -1 || object->b9db != g_unk00933c3c)) {
                object->last_takeover = NULL;
            }
        }
        object->last_safe_position = object->respawn_position;
    }
    object->flags1414 &= ~0x8;
}

extern char *txt_UNKNOWN;

struct CustomiserChars {
    u8 pad0[0x78];
    i16 id_weirdo1; // 0x78
    i16 id_weirdo2; // 0x7a
};

struct CUSTOMISERSLOT_s {
    u8 pad0[0x14];
    char name[0x20];   // 0x14
    u8 use_saved_name; // 0x34
};

extern CustomiserChars *g_unk00936660;
u8 *Unk_005f2b40(i32 index, i32 b);
extern "C" CHARACTERDATA_s *CDataList;
extern "C" i32 Text_GetMaxOverallStrings(void);
extern char **TTab;
extern i16 *g_unk00a9028c;

// from lb1 batman/unk_005be590.cpp
char *FUN_005b1990(i32 model, GameObject_s *object, char *buffer, i32 use_file_name) {
    if (object != NULL) {
        if (object->p1158 != NULL && ((struct CHARACTERDATA *)object->p1158->p54)->name_id != -1) {
            model = object->p1158->type15b0;
        } else {
            model = object->type15b0;
        }
    } else if (model == -1) {
        return txt_UNKNOWN;
    }
    if (buffer != NULL && g_unk00936660 != NULL) {
        i32 index = -1;
        if (model == g_unk00936660->id_weirdo1) {
            if (((CUSTOMISERSLOT_s *)Unk_005f2b40(0, 0))->use_saved_name) {
                index = 0;
            }
        } else if (model == g_unk00936660->id_weirdo2) {
            if (((CUSTOMISERSLOT_s *)Unk_005f2b40(1, 0))->use_saved_name) {
                index = 1;
            }
        }
        if (index != -1) {
            NuStrCpy(buffer, ((CUSTOMISERSLOT_s *)Unk_005f2b40(index, 0))->name);
            i32 i = 14;
            while (i >= 0 && buffer[i] == ' ') {
                buffer[i] = '\0';
                --i;
            }
            if (i < 0) {
                NuStrCpy(buffer, "?");
            }
            return buffer;
        }
    }
    if (use_file_name && buffer != NULL) {
        if (CDataList[model].name_id < 0 || CDataList[model].name_id >= Text_GetMaxOverallStrings() ||
            TTab[CDataList[model].name_id] == NULL || (g_unk00a9028c != NULL && CDataList[model].name_id == *g_unk00a9028c)) {
            NuStrCpy(buffer, CDataList[model].file);
            return buffer;
        }
    }
    if (CDataList[model].name_id < 0 || CDataList[model].name_id >= Text_GetMaxOverallStrings() || TTab[CDataList[model].name_id] == NULL) {
        return txt_UNKNOWN;
    }
    return TTab[CDataList[model].name_id];
}
