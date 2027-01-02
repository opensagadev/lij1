// legogame/players_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 gizmoerrorlogsize = 2048;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

struct Unklb1x_43d_5b0 {
    char pad0[0x50];
    char **p50;
    char pad54[0x98c - 0x54];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 s9d0;
    char pad9d2[0x9db - 0x9d2];
    char c9db;
    char pad9dc[0x15b0 - 0x9dc];
    i16 s15b0;
};

struct Unklb1x_43d_630Obj {
    char pad0[0x1fc];
    u8 pad1fc : 7;
    u8 player_controlled : 1; // 0x1fc bit 7
    char pad1fd[0x11d8 - 0x1fd];
    f32 weapon_scale; // 0x11d8
    char pad11dc[0x130c - 0x11dc];
    u32 pad130c : 19;
    u32 weapon_animation : 1; // 0x130c bit 19
    char pad1310[0x13e4 - 0x1310];
    f32 timer; // 0x13e4
};
struct GameObject_s;

struct Unklb1x_43d_6a0GameChar {
    char pad0[0x144];
    u32 flags144;
    char pad148[0x158 - 0x148];
    u32 layer_mask;
    u32 layer_mask_medium;
    u32 layer_mask_low;
    u32 layer_mask_dead;
    char pad168[4];
    f32 layer_distance_medium;
    f32 layer_distance_low;
};

struct Unk43d6a0Data {
    char pad0[0x24];
    Unklb1x_43d_6a0GameChar *gc;
    char pad28[0x48 - 0x28];
};

struct Unk43d6a0CharSys {
    char pad0[0x20];
    Unk43d6a0Data *char_data;
};

struct Unklb1x_43d_6a0Level {
    char pad0[0xd9];
    u8 blob_shadow_fade_near;
    u8 blob_shadow_fade_far;
};

struct Unklb1x_43d_6a0Obj {
    char pad0[0x50];
    i16 *model;
    Unk43d6a0Data *data;
    char pad58[0x257 - 0x58];
    u8 dead;
    char pad258[0x1550 - 0x258];
    f32 distance;
    f32 shadow_opacity;
    char pad1558[0x1584 - 0x1558];
    u32 layers;
    u32 extra_layers;
    u32 hidden_layers;
    u8 lod;
};

struct Unklb1x_43e_b20Stat {
    char pad0[0x12c];
    f32 thresh;
};

struct Unklb1x_43e_b20Tgt {
    char pad0[0x54];
};

struct Unklb1x_43e_b20Hold {
    char pad0[0x24];
    Unklb1x_43e_b20Stat *stat;
};

struct Unklb1x_43e_b20Tgt2 {
    char pad0[0x54];
    Unklb1x_43e_b20Hold *hold;
};

struct Unklb1x_43e_b20Obj {
    char pad0[0x24c];
    u8 b24c;
    char pad1[0x9db - 0x24d];
    char b9db;
    char pad2[0x140c - 0x9dc];
    u32 f140c;
    char pad3[0x1418 - 0x1410];
    u32 f1418;
};

struct Unklb1x_43e_ab0Obj {
    char pad0[0x1160];
    void *f1160;
};

struct Unk43d9d0Fx {
    char pad0[0x960];
    i32 f960;
};

struct Unk4380d0P8 {
    char pad0[8];
    Unk43d9d0Fx *p8;
};

struct Unk4380d0World {
    char pad0[0x138];
    Unk4380d0P8 *p138;
};

struct Unk4380d0Obj {
    f32 mtx[12];
    f32 px, py, pz;
    char pad3c[0x80 - 0x3c];
    f32 dx, dy, dz;
    char pad8c[0x140 - 0x8c];
    u16 f140;
};

// KillParts view of the object tree (offsets from the disassembly).
#include "lb1/nu2api/numath/numtx.h"

struct KnPartParams {
    numtx_s *matrix;        // 0x00
    u32 pad04;              // 0x04
    nuvec_s *velocity;      // 0x08
    u32 pad0c[2];           // 0x0c
    f32 f14;                // 0x14
    f32 f18;                // 0x18
    f32 gravity;            // 0x1c
    f32 bounce;             // 0x20
    void *special;          // 0x24
    u32 pad28;              // 0x28
    u32 flags;              // 0x2c
    u32 pad30;              // 0x30
    void *move;             // 0x34
    u32 pad38;              // 0x38
    void (*impact)(void *); // 0x3c
    u32 pad40;              // 0x40
    void (*kill)(void *);   // 0x44
    u32 pad48[2];           // 0x48
    void (*stop)(void *);   // 0x50
    u32 pad54;              // 0x54
    void (*draw)(void *);   // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;  // 0x9c
    u32 pada0;      // 0xa0
    void *lighting; // 0xa4
    u32 pada8[(0xb4 - 0xa8) / 4];
    f32 fade_time; // 0xb4
    u32 padb8[(0xd4 - 0xb8) / 4];
    u8 bd4; // 0xd4
    u8 padd5;
    u16 padd6;
};

struct KnGameChar {
    void *make_layer_list; // 0x00
    u32 pad04[(0x14 - 4) / 4];
    u32 special14[3]; // 0x14
    u8 pad20[0x58 - 0x20];
    f32 run_speed; // 0x58
    u32 pad5c[(0xbc - 0xb4) / 4];
    f32 f64; // 0x64
    u32 pad068[(0x13c - 0xc0) / 4];
    u8 pade4[0xf0 - 0xe4];
    u32 flags13c; // 0xf0
    u32 pad0f4;
    u32 flags144; // 0xf8
    u32 pad0fc;
    u8 pad100[0x114 - 0x100];
    i32 layer_mask_dead; // 0x114
    u32 pad118[(0x228 - 0x168) / 4];
    u8 pad1d8[0x1d9 - 0x1d8];
    i8 b1d9; // 0x1d9
    u8 pad1da[0x1db - 0x1da];
    u8 b1db; // 0x1db
};

struct KnCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad08[(0x24 - 8) / 4];
    KnGameChar *gc; // 0x24
};

struct KnRenderPart {
    u32 pad0;
    void **specials; // 0x04
    u32 pad8[3];
};

struct KnHierarchy {
    u32 pad0[0x168 / 4];
    i32 joint_count; // 0x168
    u32 pad16c[(0x194 - 0x16c) / 4];
    KnRenderPart *render_parts; // 0x194
};

struct KnModel {
    u32 pad0;
    KnHierarchy *hier; // 0x04
};

struct KnMiniPiece {
    u32 special[3]; // 0x00
    numtx_s matrix; // 0x0c
    u32 pad4c[(0x68 - 0x4c) / 4];
};

struct KnMiniKit {
    u32 pad0;
    KnMiniPiece *pieces; // 0x04
    u8 count;            // 0x08
};

struct KnObj {
    u32 pad0[2];
    u32 packet[(0x50 - 8) / 4];
    KnModel *model; // 0x50
    KnCharData *cd; // 0x54
    u32 pad58[(0x68 - 0x58) / 4];
    f32 vx, vy, vz; // 0x70
    u32 pad74[(0x80 - 0x74) / 4];
    nuvec_s pos80; // 0x80
    u32 pad8c[(0xb8 - 0x8c) / 4];
    numtx_s world; // 0xb8
    u32 pad0f8[(0x22c - 0xf8) / 4];
    f32 speed; // 0x22c
    u32 pad230[(0x530 - 0x230) / 4];
    u32 light_data[1]; // 0x530
    u8 pad534[0x9c2 - 0x534];
    u16 pad9c2;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 b9c5; // 0x9c5
    u8 pad9c6[0x11e8 - 0x9c6];
    f32 rvx, rvy, rvz; // 0x11f0
    u32 pad11f4[(0x140c - 0x1298) / 4];
    u32 f1368; // 0x1368
    u32 pad136c[(0x1418 - 0x1410) / 4];
    u32 f1374; // 0x1374
    u32 pad1378[(0x1574 - 0x141c) / 4];
    u32 f14d0; // 0x14d0
    u32 pad14d4[(0x1584 - 0x1578) / 4];
    u32 layers1584; // 0x14e0
    u32 pad14e4[(0x1590 - 0x1588) / 4];
    u8 b14ec; // 0x14ec
    u8 pad14ed[0x14f0 - 0x14ed];
    u32 pad14f0[(0x15b0 - 0x1594) / 4];
    i16 s150c; // 0x150c
    u8 pad150e[0x1510 - 0x150e];
};

struct nuhspecial_s;

struct BOLT_s;

#include <stdlib.h>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/gameapi/sfx_unk.h"
struct GAMECAMERA_s;

// Item type as the hit sound reads it.
struct Unklb1x0043ee70ItemType {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xf4 - 0x38];
    i16 hit_sfx; // 0xf4, -1 = none
};

struct Unklb1x_5f1_330Mid {
    i32 pad0[2];
    Unklb1x0043ee70ItemType *type; // 0x08
};

struct Unklb1x0043ee70Level {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

struct Unk440960Flags {
    u32 pad0 : 3;
    u32 explodes : 1; // kills instead of exploding
    u32 pad4 : 3;
    u32 crushes : 1;
};

// CollideGameObjects: the techno (context 0x46) as this function reads it.
struct Unklb1x_440_fd0Target {
    u8 pad0[0x1c];
    u8 b1c; // 0x1c
    u8 b1d; // 0x1d
    u8 b1e; // 0x1e
    u8 pad1f[0x54 - 0x1f];
    GameObject_s *user; // 0x54
    u8 pad58[0xe8 - 0x58];
    u8 be8; // 0xe8
};

struct Unk440fd0Data {
    u8 pad0[0x64 - 0x0];
    f32 hover_height; // 0x64
    u8 pad68[0xf0 - 0x68];
    u32 flags13c; // 0xf0
    u8 padf4[0x100 - 0xf4];
    u32 flags14c; // 0x100
    u8 pad104[0x1c2 - 0x104];
    i8 platform_locator; // 0x1c2
    u8 pad1c3[0x1c4 - 0x1c3];
};

struct Unk440fd0CharacterData {
    u8 pad0[0x24];
    Unk440fd0Data *game_character; // 0x24
};

// GameObject_s with the fields CollideGameObjects needs.
struct Unklb1x_440_fd0Obj {
    u8 pad0[0x50];
    Unk_GameObject50 *p50;                  // 0x50
    Unk440fd0CharacterData *character_data; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1f8 - 0x190];
    u32 flags1f8;             // 0x1f8
    u32 flags1fc;             // 0x1fc
    f32 movement_direction_x; // 0x200
    u8 pad204[4];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x24a - 0x20c];
    u16 supporting_platform_id; // 0x24a
    i8 player_index;            // 0x24c
    i8 ground_flags;            // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 model_draw_result; // 0x254
    u8 pad255[2];
    u8 dead; // 0x257
    u8 pad258;
    u8 object_id; // 0x259
    u8 pad25a[0x268 - 0x25a];
    u64 collision_exclusion_bits; // 0x268
    u8 pad270[0x9a8 - 0x270];
    Unklb1x_440_fd0Obj *force_target; // 0x9a8
    u8 pad9ac[0x9bc - 0x9ac];
    Unklb1x_440_fd0Target *context_target; // 0x9bc
    u8 pad9c0[0x9d9 - 0x9c0];
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 context; // 0x9db
    u8 pad9dc[2];
    i8 special_move; // 0x9de
    u8 pad9df[0xb54 - 0x9df];
    i16 sb54; // 0xb54
    u8 padb56;
    u8 bb57; // 0xb57
    u8 padb58[0x1160 - 0xb58];
    Unklb1x_440_fd0Obj *coupled_trailer; // 0x1160
    i32 i1164;                           // 0x1164
    u8 pad1d40[0x11b8 - 0x1168];
    Unklb1x_440_fd0Obj *airborne_collision_target; // 0x11b8
    u8 plb1x_ad1_1bc[0x1250 - 0x11bc];
    f32 platform_push_timer; // 0x1250
    u8 pad1254[0x130c - 0x1254];
    u32 flags130c; // 0x130c
    u8 pad1310[0x1414 - 0x1310];
    u32 flags1414; // 0x1414
    u32 pad1418 : 24;
    u32 no_object_collision : 1; // 0x1418 bit 24
    u8 pad141c[0x15b8 - 0x141c];
    u16 terrain_platform_id; // 0x15b8
    u8 pad15ba[2];
    i16 platform_id; // 0x15bc
    u8 pad15be[0x15c1 - 0x15be];
    u8 b15c1; // 0x15c1
    u8 pad15c2[0x1648 - 0x15c2];
};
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

i32 Unk_005ac850(void) {
    return 0;
}

i32 Unk_005acc90(void) {
    return 0;
}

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
struct Unklb1x005c3d20Vec4 {
    f32 x, y, z, w;
    Unklb1x005c3d20Vec4 &operator=(const Unklb1x005c3d20Vec4 &v);
};

Unklb1x005c3d20Vec4 &Unklb1x005c3d20Vec4::operator=(const Unklb1x005c3d20Vec4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
}

struct Unklb1x005c3d40Vec4 {
    f32 x, y, z, w;
    Unklb1x005c3d40Vec4 &operator=(const Unklb1x005c3d40Vec4 &v);
};

Unklb1x005c3d40Vec4 &Unklb1x005c3d40Vec4::operator=(const Unklb1x005c3d40Vec4 &v) {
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

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

// Empty debug hooks (0x5bba50 and 0x5bba60 are lone `ret`s); the Mac has
// _NuError and _NuDebugMsg at this spot.
static void Unk_005ac7e0(...) {
}

static void Unk_005ac7f0(...) {
}

// from saga legoapi/gizmo/base/gizmo.cpp
i32 GizmoFileReadName(char *name) {
    i32 name_length = EdFileReadChar();
    if (name_length != 0) {
        EdFileRead(name, name_length);
        return 1;
    }
    return 0;
}
struct GIZMO_s;

char *DefaultGizmo_GetOutputName(GIZMO_s *gizmo, i32 output) {
    return "default";
}

i32 DefaultGizmo_GetNumOutputs(GIZMO_s *gizmo) {
    return 1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
extern "C" void *GizmoBufferAlloc(variptr_u *buffer, variptr_u *buffer_end, i32 size) {
    void *ptr = NULL;
    if (buffer != NULL && buffer_end != NULL) {
        if (buffer->addr + size < buffer_end->addr) {
            ptr = (void *)((buffer->addr + 15) & ~15);
            buffer->addr = ((buffer->addr + 15) & ~15) + size;
            memset(ptr, 0, size);
        } else {
            Unk_005ac7e0();
        }
    } else {
        Unk_005ac7e0();
    }
    return ptr;
}

extern GIZMOTYPES *gizmotypes;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);
ADDGIZMOTYPE Default_ADDGIZMOTYPE = {
    NULL,
    NULL,
    -1,
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, (GIZMOGETOUTPUTFN)Unk_005ac850, DefaultGizmo_GetOutputName, DefaultGizmo_GetNumOutputs}};
i32 GizmoInfoVersion = 4;
u8 g_unk00933dd0[2][3] = {{0, 127, 255}, {0, 255, 0}};

// from saga legoapi/gizmo/base/gizmo.cpp
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end, REGISTERGIZMOTYPEFN *register_gizmo_type_fns, i32 unknown) {
    i32 ntypes = 0;
    if (gizmotypes != NULL) {
        Unk_005ac7e0();
        return;
    }
    if (register_gizmo_type_fns == NULL || *register_gizmo_type_fns == NULL) {
        return;
    }
    while (register_gizmo_type_fns[ntypes] != NULL) {
        ntypes++;
    }
    if (ntypes == 0) {
        return;
    }
    gizmotypes = (GIZMOTYPES *)GizmoBufferAlloc(buffer, buffer_end, sizeof(GIZMOTYPES));
    if (gizmotypes == NULL) {
        return;
    }
    gizmotypes->unk4 = unknown;
    gizmotypes->types = (GIZMOTYPE *)GizmoBufferAlloc(buffer, buffer_end, ntypes * sizeof(GIZMOTYPE));
    if (gizmotypes->types == NULL) {
        return;
    }
    gizmotypes->count = ntypes;
    GIZMOTYPE *gizmo = gizmotypes->types;
    for (i32 n = 0; n < gizmotypes->count; n++, gizmo++) {
        ADDGIZMOTYPE *addgizmo = register_gizmo_type_fns[n](n);
        if (*addgizmo->prefix != '\0' && n > 0) {
            for (i32 i = 0; i < n; i++) {
                GIZMOTYPE *other = &gizmotypes->types[i];
                if (other->prefix[0] != '\0' && NuStrICmp(addgizmo->prefix, other->prefix) == 0) {
                    Unk_005ac7e0(addgizmo->name, other->name);
                }
            }
        }
        NuStrCpy(gizmo->name, addgizmo->name);
        NuStrNCpy(gizmo->prefix, addgizmo->prefix, sizeof(gizmo->prefix));
        gizmo->progress_size = addgizmo->progress_size;
        gizmo->fns.get_max_gizmos_fn = addgizmo->fns.get_max_gizmos_fn;
        gizmo->fns.add_gizmos_fn = addgizmo->fns.add_gizmos_fn;
        gizmo->fns.early_update_fn = addgizmo->fns.early_update_fn;
        gizmo->fns.late_update_fn = addgizmo->fns.late_update_fn;
        gizmo->fns.draw_fn = addgizmo->fns.draw_fn;
        gizmo->fns.panel_draw_fn = addgizmo->fns.panel_draw_fn;
        gizmo->fns.get_gizmo_name_fn = addgizmo->fns.get_gizmo_name_fn;
        gizmo->fns.get_output_fn = addgizmo->fns.get_output_fn;
        gizmo->fns.get_output_name_fn = addgizmo->fns.get_output_name_fn;
        gizmo->fns.get_num_outputs_fn = addgizmo->fns.get_num_outputs_fn;
        gizmo->fns.activate_fn = addgizmo->fns.activate_fn;
        gizmo->fns.activate_rev_fn = addgizmo->fns.activate_rev_fn;
        gizmo->fns.set_visibility_fn = addgizmo->fns.set_visibility_fn;
        gizmo->fns.get_visibility_fn = addgizmo->fns.get_visibility_fn;
        gizmo->fns.get_pos_fn = addgizmo->fns.get_pos_fn;
        gizmo->fns.using_special_fn = addgizmo->fns.using_special_fn;
        gizmo->fns.bolt_hit_plat_fn = addgizmo->fns.bolt_hit_plat_fn;
        gizmo->fns.get_best_bolt_target_fn = addgizmo->fns.get_best_bolt_target_fn;
        gizmo->fns.bolt_hit_fn = addgizmo->fns.bolt_hit_fn;
        gizmo->fns.allocate_progress_data_fn = addgizmo->fns.allocate_progress_data_fn;
        gizmo->fns.clear_progress_fn = addgizmo->fns.clear_progress_fn;
        gizmo->fns.store_progress_fn = addgizmo->fns.store_progress_fn;
        gizmo->fns.reset_fn = addgizmo->fns.reset_fn;
        gizmo->fns.reserve_buffer_space_fn = addgizmo->fns.reserve_buffer_space_fn;
        gizmo->fns.load_fn = addgizmo->fns.load_fn;
        gizmo->fns.pre_load_fn = addgizmo->fns.pre_load_fn;
        gizmo->fns.post_load_fn = addgizmo->fns.post_load_fn;
        gizmo->fns.add_level_sfx_fn = addgizmo->fns.add_level_sfx_fn;
        if (gizmo->fns.allocate_progress_data_fn != NULL && gizmotypes->unk4 != 0) {
            gizmo->buffer = (void **)GizmoBufferAlloc(buffer, buffer_end, gizmotypes->unk4 * 4);
            if (gizmo->buffer != NULL) {
                for (i32 i = 0; i < gizmotypes->unk4; i++) {
                    gizmo->buffer[i] = gizmo->fns.allocate_progress_data_fn(buffer, buffer_end);
                }
            }
        }
    }
}

// from saga legoapi/gizmo/base/gizmo_sys.cpp
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end) {
    GIZMOSYS_s *gizmo_sys = NULL;
    if (gizmotypes != NULL) {
        gizmo_sys = (GIZMOSYS_s *)GizmoBufferAlloc(buf, buf_end, sizeof(GIZMOSYS_s));
        if (gizmo_sys != NULL) {
            gizmo_sys->sets = (GIZMOSET *)GizmoBufferAlloc(buf, buf_end, gizmotypes->count * sizeof(GIZMOSET));
            if (gizmo_sys->sets != NULL) {
                GIZMOTYPE *type = gizmotypes->types;
                GIZMOSET *set = gizmo_sys->sets;
                for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
                    set->type = type;
                    if (type->fns.get_max_gizmos_fn != NULL) {
                        set->max_count = type->fns.get_max_gizmos_fn(world);
                    }
                    if (set->max_count != 0) {
                        set->gizmos = (GIZMO *)GizmoBufferAlloc(buf, buf_end, set->max_count * sizeof(GIZMO));
                    }
                    if (type->fns.reserve_buffer_space_fn != NULL) {
                        set->data = type->fns.reserve_buffer_space_fn(world);
                    }
                }
            }
            if (gizmoerrorlogsize != 0) {
                gizmo_sys->error_log = (char *)GizmoBufferAlloc(buf, buf_end, gizmoerrorlogsize);
            }
        }
    }
    return gizmo_sys;
}

// Register-convention statics (sys in edx), only called by LoadGizmoSys.
static void GizmoSysUnk005acca0(GIZMOSYS_s *gizmo_sys, void *world) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.pre_load_fn != NULL) {
            type->fns.pre_load_fn(world, set->data);
        }
    }
}

static void GizmoSysPostLoadUnk005acd00(GIZMOSYS_s *gizmo_sys, void *world) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.post_load_fn != NULL) {
            type->fns.post_load_fn(world, set->data);
        }
    }
}

// from saga legoapi/audio/sfx.cpp
void AddLevelSfxGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx_count) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.add_level_sfx_fn != NULL) {
            type->fns.add_level_sfx_fn(world, set->data, sfx_ids, sfx_count, max_sfx_count);
        }
    }
}

void GizmoSysClearLevelProgress(void *world, i32 progress_index) {
    if (gizmotypes == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    for (i32 i = 0; i < gizmotypes->count; i++, type++) {
        if (type->fns.clear_progress_fn != NULL) {
            type->fns.clear_progress_fn(world, type->buffer != NULL && progress_index >= 0 && progress_index < gizmotypes->unk4
                                                   ? type->buffer[progress_index]
                                                   : NULL);
        }
    }
}

// from saga legoapi/gizmo/base/gizflow.cpp
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index) {
    GizmoSysClearLevelProgress(world, progress_index);
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.store_progress_fn != NULL) {
            if (type->buffer != NULL && progress_index >= 0) {
                type->fns.store_progress_fn(world, set->data, type->buffer[progress_index]);
            } else {
                type->fns.store_progress_fn(world, set->data, NULL);
            }
        }
    }
}

void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.reset_fn != NULL) {
            if (type->buffer != NULL && progress_index >= 0) {
                type->fns.reset_fn(world, set->data, type->buffer[progress_index]);
            } else {
                type->fns.reset_fn(world, set->data, NULL);
            }
        }
    }
}

// from saga legoapi/gizmo/base/gizmo.cpp
void GizmoSysEarlyUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.early_update_fn != NULL) {
            type->fns.early_update_fn(world, set->data, delta_time);
        }
    }
}

void GizmoSysLateUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.late_update_fn != NULL) {
            type->fns.late_update_fn(world, set->data, delta_time);
        }
    }
}

void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.draw_fn != NULL) {
            type->fns.draw_fn(world, set->data, delta_time);
        }
    }
}

void GizmoSysPanelDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return;
    }
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
        if (type->fns.panel_draw_fn != NULL) {
            type->fns.panel_draw_fn(world, set->data, delta_time);
        }
    }
}

extern "C" i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name) {
    if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
        for (i32 i = 0; i < gizmotypes->count; i++) {
            if (NuStrCmp(gizmotypes->types[i].name, name) == 0) {
                return i;
            }
        }
    }

    return -1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
i32 ResetGizmoType(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
    if (type_id == -1 && name != NULL) {
        type_id = GizmoGetTypeIDByName(gizmo_sys, name);
    }
    if (type_id != -1) {
        GIZMOSET *set = &gizmo_sys->sets[type_id];
        set->count = 0;
        memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
        return 1;
    }
    return 0;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object) {
    if (gizmotypes == NULL || gizmo_sys == NULL) {
        return NULL;
    }
    if (name != NULL) {
        type_id = GizmoGetTypeIDByName(gizmo_sys, name);
    }
    if (type_id >= 0 && type_id < gizmotypes->count) {
        GIZMOSET *set = &gizmo_sys->sets[type_id];
        if (set->count < set->max_count) {
            GIZMO *gizmo = &set->gizmos[set->count];
            if (gizmo != NULL) {
                if (object != NULL) {
                    gizmo->object = object;
                }
                gizmo->user_index = 0;
                gizmo->type_id = (u8)type_id;
                set->count++;
                return gizmo;
            }
        }
    }
    return NULL;
}

GIZMO *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data) {
    if (gizmotypes != NULL && gizmo_sys != NULL && data != NULL) {
        if (type_id >= 0 && type_id <= gizmotypes->count) {
            GIZMOTYPE &type = gizmotypes->types[type_id];
            GIZMOSET &set = gizmo_sys->sets[type_id];
            if (type.fns.get_gizmo_name_fn != NULL) {
                GIZMO *gizmo = set.gizmos;
                for (i32 i = 0; i < set.count; ++i, ++gizmo) {
                    if (gizmo->object == data) {
                        return gizmo;
                    }
                }
                return NULL;
            }
        } else {
            GIZMOTYPE *type = gizmotypes->types;
            GIZMOSET *set = gizmo_sys->sets;
            for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index, ++type, ++set) {
                if (type->fns.get_gizmo_name_fn != NULL) {
                    GIZMO *gizmo = set->gizmos;
                    for (i32 i = 0; i < set->count; ++i, ++gizmo) {
                        if (gizmo->object == data) {
                            return gizmo;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
    if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
        if (type_id >= 0 && type_id <= gizmotypes->count) {
            GIZMOTYPE &type = gizmotypes->types[type_id];
            GIZMOSET &set = gizmo_sys->sets[type_id];
            if (type.fns.get_gizmo_name_fn != 0) {
                GIZMO *gizmo = set.gizmos;
                for (i32 i = 0; i < set.count; ++i, ++gizmo) {
                    char *gizmo_name = type.fns.get_gizmo_name_fn(gizmo);
                    if (NuStrICmp(gizmo_name, name) == 0) {
                        return gizmo;
                    }
                }
            }
        } else {
            GIZMOTYPE *type = gizmotypes->types;
            GIZMOSET *set = gizmo_sys->sets;
            for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index, ++type, ++set) {
                if (type->fns.get_gizmo_name_fn != 0) {
                    GIZMO *gizmo = set->gizmos;
                    for (i32 gizmo_index = 0; gizmo_index < set->count; ++gizmo_index, ++gizmo) {
                        char *gizmo_name = type->fns.get_gizmo_name_fn(gizmo);
                        if (NuStrICmp(gizmo_name, name) == 0) {
                            return gizmo;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

char *GizmoGetName(GIZMO *gizmo) {
    GIZMOTYPES *types = gizmotypes;
    if (types != NULL && gizmo != NULL && gizmo->type_id < types->count) {
        GIZMOGETGIZMONAMEFN get_name = types->types[gizmo->type_id].fns.get_gizmo_name_fn;
        if (get_name != NULL) {
            return get_name(gizmo);
        }
    }
    return NULL;
}

i32 GizmoGetNumOutputs(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL) {
        return 0;
    }
    if (gizmo->type_id >= gizmotypes->count || gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn == NULL) {
        return 1;
    }
    return gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn(gizmo);
}

extern "C" i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 a, i32 b) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL) {
        return 0;
    }
    if (gizmo->type_id >= gizmotypes->count || gizmotypes->types[gizmo->type_id].fns.get_output_fn == NULL) {
        return 0;
    }
    return gizmotypes->types[gizmo->type_id].fns.get_output_fn(gizmo, a, b);
}

char *GizmoGetOutputName(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 output) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL) {
        return NULL;
    }
    if (gizmo->type_id >= gizmotypes->count || gizmotypes->types[gizmo->type_id].fns.get_output_name_fn == NULL) {
        return "default";
    }
    return gizmotypes->types[gizmo->type_id].fns.get_output_name_fn(gizmo, output);
}

extern "C" void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 active, i32 b) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL || gizmo->type_id >= gizmotypes->count) {
        return;
    }
    if (gizmotypes->types[gizmo->type_id].fns.activate_fn == NULL) {
        return;
    }
    GIZMOTYPE *type = &gizmotypes->types[gizmo->type_id];
    if (active != 0 && type->fns.set_visibility_fn != NULL) {
        type->fns.set_visibility_fn(gizmo, 1);
    }
    type->fns.activate_fn(gizmo, active);
}

void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 visible, i32 b) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL || gizmo->type_id >= gizmotypes->count ||
        gizmotypes->types[gizmo->type_id].fns.set_visibility_fn == NULL) {
        return;
    }
    if (visible == 0 && gizmotypes->types[gizmo->type_id].fns.activate_fn != NULL) {
        gizmotypes->types[gizmo->type_id].fns.activate_fn(gizmo, visible);
    }
    gizmotypes->types[gizmo->type_id].fns.set_visibility_fn(gizmo, visible);
}

extern "C" i32 GizmoGetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL || gizmo->type_id >= gizmotypes->count ||
        gizmotypes->types[gizmo->type_id].fns.get_visibility_fn == NULL) {
        return 0;
    }
    return gizmotypes->types[gizmo->type_id].fns.get_visibility_fn(gizmo);
}

extern "C" void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
    if (gizmotypes != NULL && gizmo != NULL) {
        GIZMOGETPOSFN get_pos = gizmotypes->types[gizmo->type_id].fns.get_pos_fn;
        if (get_pos != NULL) {
            return get_pos(gizmo);
        }
    }
    return NULL;
}

i32 GizmoGetGizmosUsingSpecial(GIZMOSYS_s *gizmo_sys, void *world, GIZMO **result, i32 capacity, char *name) {
    i32 count = 0;
    if (gizmo_sys != NULL && gizmotypes != NULL && result != NULL) {
        for (i32 i = 0; i < gizmotypes->count && count < capacity; i++) {
            i32 (*using_special)(void *, void *, i32, char *) = gizmotypes->types[i].fns.using_special_fn;
            if (using_special != NULL) {
                i32 added = using_special(result + count, world, capacity - count, name);
                if (added == -1) {
                    count = capacity;
                } else {
                    count += added;
                    if (count > capacity) {
                        Unk_005ac7e0();
                        return capacity;
                    }
                }
            }
        }
    }
    return count;
}

i32 GizmoGetGuid(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
    return -1;
}

extern "C" void EdFileSetMedia(i32 media);

extern "C" i32 EdFileOpen(char *filepath, i32 mode);

extern "C" void EdFileWrite(void *data, i32 len);

extern "C" void EdFileWriteInt(i32 value);

extern "C" void EdFileWriteChar(char value);

extern "C" i32 EdFileClose(void);

extern "C" i32 NuFileExists(char *name);

i32 NuFileCopy(char *dst, char *src);
struct RiaScene;

struct PortalRefOut {
    RiaScene *scene;
    char *a;
    char *b;
};

i32 NuGScnNumSpecials(RiaScene *scene);

extern "C" void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);

extern "C" char *NuSpecialGetName(nuhspecial_s *sp);

struct GIZACTIONDEFN_s {
    char *name; // 0x00
    u8 pad4[8];
};

extern "C" GIZACTIONDEFN_s *gizactiondefs;
extern "C" i32 gizspecial_gizmotype_id;

// from saga-pc legoapi/gizmo.cpp
i32 GizmoSysWriteInfo(GIZMOSYS_s *gizmo_sys, char *path, nugscn_s *scene) {
    nuhspecial_s special;
    char backup[256];
    GIZMOTYPE *type;
    GIZMOSET *set;
    GIZMO *entry;
    GIZACTIONDEFN_s *definition;
    char *name;
    i32 type_index;
    i32 gizmo_index;
    i32 output_index;
    i32 length;
    i32 outputs;
    i32 count;
    if (gizmotypes != NULL) {
        if (NuFileExists(path)) {
            sprintf(backup, "%s.bak", path);
            NuFileCopy(backup, path);
        }
        EdFileSetMedia(1);
        if (EdFileOpen(path, 1)) {
            EdFileWriteInt(GizmoInfoVersion);
            EdFileWriteInt(gizmotypes->count);
            if (gizmotypes->count != 0) {
                type = gizmotypes->types;
                set = gizmo_sys->sets;
                for (type_index = 0; type_index < gizmotypes->count; ++type_index, ++type, ++set) {
                    length = strlen(type->name) + 1;
                    EdFileWriteInt(length);
                    if (length != 0) {
                        EdFileWrite(type->name, length);
                    }
                    if (GizmoInfoVersion >= 4) {
                        length = NuStrLen(type->prefix) + 1;
                        EdFileWriteChar((char)length);
                        if (length != 0) {
                            EdFileWrite(type->prefix, length);
                        }
                    }
                    EdFileWriteInt(set->count);
                    entry = set->gizmos;
                    for (gizmo_index = 0; gizmo_index < set->count; ++gizmo_index, ++entry) {
                        name = GizmoGetName(entry);
                        length = name != NULL ? strlen(name) + 1 : 0;
                        EdFileWriteInt(length);
                        if (length != 0) {
                            EdFileWrite(name, length);
                        }
                        outputs = GizmoGetNumOutputs(gizmo_sys, entry);
                        EdFileWriteInt(outputs);
                        for (output_index = 0; output_index < outputs; ++output_index) {
                            name = GizmoGetOutputName(gizmo_sys, entry, output_index);
                            length = name != NULL ? strlen(name) + 1 : 0;
                            EdFileWriteInt(length);
                            if (length != 0) {
                                EdFileWrite(name, length);
                            }
                        }
                    }
                }
            }
            if (GizmoInfoVersion == 1) {
                if (gizactiondefs != NULL) {
                    definition = gizactiondefs;
                    while (definition->name != NULL) {
                        GIZACTIONDEFN_s *cursor;
                        count = 0;
                        for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
                            ++count;
                        }
                        EdFileWriteInt(count);
                        for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
                            length = strlen(cursor->name) + 1;
                            EdFileWriteInt(length);
                            if (length != 0) {
                                EdFileWrite(cursor->name, length);
                            }
                        }
                    }
                }
            }
            if (GizmoInfoVersion >= 3) {
                if (GizmoInfoVersion >= 4 && gizspecial_gizmotype_id != -1) {
                    GIZMO gizmo;
                    type = &gizmotypes->types[gizspecial_gizmotype_id];
                    length = NuStrLen(type->prefix) + 1;
                    EdFileWriteChar((char)length);
                    if (length != 0) {
                        EdFileWrite(type->prefix, length);
                    }
                    gizmo.type_id = (u8)gizspecial_gizmotype_id;
                    outputs = GizmoGetNumOutputs(gizmo_sys, &gizmo);
                    EdFileWriteChar((char)outputs);
                    for (output_index = 0; output_index < outputs; ++output_index) {
                        name = GizmoGetOutputName(gizmo_sys, &gizmo, output_index);
                        length = name != NULL ? NuStrLen(name) + 1 : 0;
                        EdFileWriteInt(length);
                        if (length != 0) {
                            EdFileWrite(name, length);
                        }
                    }
                }
                count = NuGScnNumSpecials((RiaScene *)scene);
                EdFileWriteInt(count);
                for (output_index = 0; output_index < count; ++output_index) {
                    NuGScnGetSpecial((PortalRefOut *)&special, (RiaScene *)scene, output_index);
                    name = NuSpecialGetName(&special);
                    length = strlen(name) + 1;
                    EdFileWriteInt(length);
                    EdFileWrite(name, length);
                }
            }
            EdFileClose();
            return 1;
        }
    }
    return 0;
}

i32 GizmoIsNameUnique(GIZMOSYS_s *gizmo_sys, char *name) {
    if (gizmo_sys != NULL && name != NULL) {
        GIZMOTYPE *type = gizmotypes->types;
        GIZMOSET *set = gizmo_sys->sets;
        for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index, ++type, ++set) {
            if (type->fns.get_gizmo_name_fn == NULL) {
                continue;
            }
            GIZMO *gizmo = set->gizmos;
            for (i32 gizmo_index = 0; gizmo_index < set->count; ++gizmo_index, ++gizmo) {
                if (NuStrICmp(name, type->fns.get_gizmo_name_fn(gizmo)) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

unsigned char NuToUpper(unsigned char c);

i32 GizmoNameUsesPrefix(char *name, char *prefix) {
    if (name == NULL || prefix == NULL) {
        return 0;
    }
    while (*name != '\0') {
        if (NuToUpper(*name) != NuToUpper(*prefix)) {
            return 0;
        }
        ++prefix;
        ++name;
    }
    return 1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name, char *result, i32 result_size) {
    i32 suffix_number = 1;
    if (gizmo_sys != NULL && name != NULL && result != NULL) {
        for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index) {
            if (NuStrICmp(prefix, gizmotypes->types[type_index].prefix) != 0 &&
                GizmoNameUsesPrefix(name, gizmotypes->types[type_index].prefix)) {
                return 0;
            }
        }
        char suffix[16];
        char shortened_name[64];
        i32 name_length = NuStrLen(name);
        for (; suffix_number < 999; ++suffix_number) {
            sprintf(suffix, "%d", suffix_number);
            i32 suffix_length = NuStrLen(suffix);
            if (name_length + suffix_length >= result_size) {
                name_length = result_size - suffix_length;
                if (name_length <= 0) {
                    return 0;
                }
                NuStrNCpy(shortened_name, name, name_length);
                name = shortened_name;
            }
            sprintf(result, "%s%s", name, suffix);
            if (GizmoIsNameUnique(gizmo_sys, result)) {
                return 1;
            }
        }
    }
    return 0;
}
struct BOLT_s;

i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, BOLT_s *bolt, unsigned char *hit) {
    if (gizmotypes != NULL && gizmo_sys != NULL && bolt != NULL) {
        GIZMOTYPE *type = gizmotypes->types;
        GIZMOSET *set = gizmo_sys->sets;
        for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
            if (type->fns.bolt_hit_plat_fn != NULL && type->fns.bolt_hit_plat_fn(world, set->data, bolt, hit) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// Register-convention static (sys in esi), inlined into LoadGizmoSys.
static void GizmoSysUnk005adf40(GIZMOSYS_s *gizmo_sys) {
    if (gizmo_sys != NULL && gizmo_sys->error_log != NULL) {
        memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
    }
    gizmo_sys->flags &= ~3;
}

int NuStrNCat(char *dst, const char *src, int n);

// Register-convention static: text in edi, gizmo_sys on the stack (ebx is
// never a parameter register, see common.h). The two length locals put
// gizmo_sys in ebx instead of esi.
static void GizmoSys_WriteToErrorLog(GIZMOSYS_s *gizmo_sys, char *text) {
    if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || text == NULL) {
        return;
    }
    i32 log_len = NuStrLen(gizmo_sys->error_log);
    i32 text_len = NuStrLen(text);
    if (log_len + text_len < gizmoerrorlogsize) {
        NuStrNCat(gizmo_sys->error_log, text, gizmoerrorlogsize);
    } else {
        gizmo_sys->flags |= 1;
    }
}
struct nugscn_s;
struct nuhspecial_s;

// from saga legoapi/gizmo/base/gizmo.cpp
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name, i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix, char *suffix) {
    if (NuSpecialFind(scene, special, name, flags) != 0) {
        return 1;
    }
    if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || (gizmo_sys->flags & 4) == 0) {
        return 0;
    }
    GizmoSys_WriteToErrorLog(gizmo_sys, name);
    if (prefix != NULL) {
        GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
        GizmoSys_WriteToErrorLog(gizmo_sys, prefix);
    }
    if (suffix != NULL) {
        GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
        GizmoSys_WriteToErrorLog(gizmo_sys, suffix);
    }
    GizmoSys_WriteToErrorLog(gizmo_sys, "\n");
    return 0;
}

extern "C" i32 EdFileReadInt(void);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file) {
    char gizmo_name[32];
    char path[256];
    if (gizmo_sys == NULL) {
        return;
    }
    GizmoSysUnk005acca0(gizmo_sys, world);
    gizmo_sys->flags |= 4;
    GizmoSysUnk005adf40(gizmo_sys);
    if (gizmotypes != NULL) {
        sprintf(path, "%s.giz", config_file);
        EdFileSetMedia(1);
        if (EdFileOpen(path, 0) != 0) {
            EdFileReadInt();
            i32 name_length = EdFileReadInt();
            while (name_length != 0) {
                if (name_length > 31) {
                    Unk_005ac7e0();
                }
                memset(gizmo_name, 0, sizeof(gizmo_name));
                EdFileRead(gizmo_name, name_length);
                Unk_005ac7f0(gizmo_name);
                i32 data_length = EdFileReadInt();
                i32 type_id = GizmoGetTypeIDByName(gizmo_sys, gizmo_name);
                if (type_id >= 0 && data_length > 0 && type_id < gizmotypes->count && gizmotypes->types[type_id].fns.load_fn != NULL) {
                    GIZMOSET *set = &gizmo_sys->sets[type_id];
                    if (gizmotypes->types[type_id].fns.load_fn(world, set->data) != 0) {
                        Unk_005ac7f0(gizmo_name);
                        name_length = EdFileReadInt();
                        continue;
                    }
                }
                Unk_005ac7f0(gizmo_name);
                while (data_length != 0) {
                    EdFileReadChar();
                    data_length--;
                }
                name_length = EdFileReadInt();
            }
            EdFileClose();
        }
    }
    GizmoSysPostLoadUnk005acd00(gizmo_sys, world);
    gizmo_sys->flags &= ~4;
}

struct GIZFLOW_s {
    u8 pad0[0xd];
    u8 pointers_need_reset; // 0x0d
};

void ResetGizFlowPointers(GIZFLOW_s *giz_flow);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow, WORLDINFO_s *world) {
    if (gizmotypes != NULL && gizmo_sys != NULL) {
        GIZMOTYPE *type = gizmotypes->types;
        GIZMOSET *set = gizmo_sys->sets;
        for (i32 type_id = 0; type_id < gizmotypes->count; ++type_id, ++set, ++type) {
            ResetGizmoType(gizmo_sys, type_id, NULL);
            if (type->fns.add_gizmos_fn != NULL) {
                type->fns.add_gizmos_fn(gizmo_sys, type_id, world, set->data);
            }
        }
    }
    if (giz_flow != NULL && giz_flow->pointers_need_reset != 0) {
        ResetGizFlowPointers(giz_flow);
    }
}

// from saga legoapi/gizmo/base/gizflow.cpp
i32 GizmoTypeGetProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index, i32 type_id, char *name, void **result) {
    if (type_id == -1 && name != NULL) {
        type_id = GizmoGetTypeIDByName(gizmo_sys, name);
    }
    if (type_id == -1) {
        return 0;
    }
    GIZMOTYPE *type = &gizmotypes->types[type_id];
    if (type->buffer != NULL && progress_index >= 0 && progress_index < gizmotypes->unk4) {
        *result = type->buffer[progress_index];
    } else {
        *result = NULL;
    }
    if (type->progress_size == -1) {
        Unk_005ac7e0();
        return 0;
    }
    return type->progress_size;
}

// from saga legoapi/gizmo/base/gizflow.cpp
extern "C" void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index, i32 type_id, char *name) {
    if (type_id == -1 && name != NULL) {
        type_id = GizmoGetTypeIDByName(gizmo_sys, name);
    }
    if (type_id == -1) {
        return;
    }
    GIZMOTYPE *type = &gizmotypes->types[type_id];
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    void *progress;
    if (type->buffer != NULL && progress_index >= 0 && progress_index < gizmotypes->unk4) {
        progress = type->buffer[progress_index];
    } else {
        progress = NULL;
    }
    if (type->fns.clear_progress_fn != NULL) {
        type->fns.clear_progress_fn(world, progress);
    }
    if (type->fns.store_progress_fn != NULL) {
        type->fns.store_progress_fn(world, set->data, progress);
    }
}

// from saga legoapi/gizmo/base/gizmo.cpp
void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 reverse, i32 visibility, i32 c) {
    i32 command = 2;
    if (visibility != 0) {
        command = 6;
    }
    if (gizmo == NULL || gizmotypes == NULL || gizmotypes->types[gizmo->type_id].fns.activate_rev_fn == NULL) {
        return;
    }
    command |= 1;
    if (gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse, command) == 0) {
        return;
    }
    command &= ~1;
    gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse, command);
    if (visibility != 0) {
        GizmoSetVisibility(gizmo_sys, gizmo, reverse == 0, 1);
    }
}

extern "C" void NeedScreenGrab(i32 needed);
extern i32 CutInstEndCount;
void NuPause(i32 a);
extern "C" menu_s *NewMenu(i32 a, i32 b, i32 c);
extern i32 g_unk009360d0;
void ResetTimer(TIMER *timer, f32 reset_time);
extern TIMER PauseTimer;
extern "C" void NuSound3StopRumble(void);
extern f32 DoubleScoreTime;
extern TIMER_s JoinInTimer;
extern "C" GameObject_s *Player[8];
extern f32 TOGGLEHOLDTIME;
extern void *PauseGame_ExtraCodeFn;

extern "C" i32 NetPaused;
extern "C" void MenuRememberCursor(menu_s *menu);
extern GAMEMENU_s GameMenu[10];
extern i32 GameMenuLevel;
void MenuReset(void);
extern void (*ResumeGame_ExtraCodeFn)(void);
void Unk_ClearHintFloat_005f82a0(void);
void FUN_0061eea0(void);

struct CHARACTERDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x16 - 8];
    i16 icon_special; // 0x16
    u8 pad18[0x48 - 0x18];
};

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

struct Flags1fc {
    u32 low : 7;
    u32 active : 1; // bit 7
    u32 high : 24;
};

struct GAMECAMERA_s {
    u8 pad0[0x1fc];
    u16 input_yaw; // 0x1fc
};

struct Unk005c2250Area {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};

struct Unklb1x005c2250World {
    u8 pad0[0x130];
    Unk005c2250Area *area; // 0x130
};

struct Unklb1x005c2250Pad {
    u32 pad0;
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

struct Unklb1x005c2250Model {
    i16 id;     // 0x00
    u8 flags02; // 0x02
    u8 pad3[0x6c - 3];
};

struct Unk005c2250CharSys {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[4];
    Unklb1x005c2250Model *models; // 0x18
};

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

struct Unklb1x005c2250GameChar {
    u8 pad0[0xbc];
    f32 hover_height; // 0xbc
    u8 padc0[0x13c - 0xc0];
    u32 flags13c; // 0x13c
    u8 pad140[0x148 - 0x140];
    u32 flags148; // 0x148
    u8 pad14c[0x240 - 0x14c];
};

struct Unk005c2250CharData54 {
    u8 pad0[0x18];
    void (*move_fn)(GameObject_s *); // 0x18
};

struct Unklb1x005c2250TerLayer {
    u32 flags;
    u32 pad4[6];
};

struct Unk005c2250AreaSave {
    u8 pad0[6];
    u8 minikit_complete; // 0x06
    u8 pad7[5];
};

struct Unk005c2250FreePlay {
    i16 id;
    i16 pad2;
};

struct Unk005c2250Block {
    u32 words[0x27];
};
struct GAMECHARACTERDATA_s;

struct HINT_s {
    u8 pad0[0x16];
    u8 b16; // 0x16, PlayerToggle_UpdateHint: nonzero = no toggle hint
};

struct Unk_GameObject1144 {
    u8 pad0[0x14];
    u8 flags14; // 0x14
};

typedef struct BOLT_s {
    u8 pad0[0xf0];
    u64 flags; // 0xf0
} BOLT_s;

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c; // 0xf0
    u8 padf4[0x1df - 0xf4];
    i8 weapon22b; // 0x1df
    u8 pad1e0[0x1f4 - 0x1e0];
} GCDATA;

struct GAMEMESSAGE_s {
    u8 pad000[0x101];
    i8 player; // 0x101, 0/1 = that player's pad, else all players
};

// Mac: struct HEARTPOS (0x18 bytes: the heart LoseHitPoints sends flying).
typedef struct HEARTPOS_s {
    u32 pad00[3];
    f32 scale; // 0x0c
    u32 pad10;
    i32 index; // 0x14, into WORLD->lev_objs
} HEARTPOS;

struct IDMTL_s {
    u8 pad0[0x74];
    u16 tid; // 0x74
};
struct VuVec;
struct numtl_s;

struct IDVEC_s {
    f32 x, y, z, w;
};

struct __declspec(align(16)) IDVEC2_s {
    f32 x, y, z, w;
};

struct IDSub0 {
    f32 Unklb1x00401e97();
    u8 pad[0x10];
};

struct InteractiveDisplay {
    void Unklb1x005c6df0(f32 *pos, f32 *target);
    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderRectangle(VuVec const &pos, f32 width, f32 height, u32 const &colour, numtl_s *mtl, f32 depth) const;
    void RenderSquare(VuVec const &pos, f32 size, u32 const &colour, numtl_s *mtl, f32 depth) const;
    i32 Unklb1x005c3ed0(WORLDINFO_s *world);
    void UpdateWhiteNoise(f32 dt);
    void RenderWhiteNoise(f32 alpha) const;
    void UpdateInGameSurfaceData();

    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
    virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
    virtual void DumpLevel(WORLDINFO_s *world);                              // 3
    virtual i32 GetDoesLevelLoadRender() const;                              // 4
    virtual const char *GetClassNameA() const;                               // 5
    virtual i32 GetUsesStrobePattern() const;                                // 6
    virtual i32 GetUsesWhiteNoise() const;                                   // 7
    virtual i32 GetUsesInterlacePattern() const;                             // 8
    virtual i32 GetUsesOverlayTexture() const;                               // 9
    virtual void Update(f32 dt);                                             // 10
    virtual void Render();                                                   // 11
    virtual i32 ShouldUpdate() const;                                        // 12
    virtual i32 IsVisible() const;                                           // 13
    virtual i32 RenderWhenPaused() const;                                    // 14
    virtual i32 IsCameraTarget() const;                                      // 15
    virtual i32 IsInteractiveMode() const;                                   // 16
    virtual f32 GetDisplayAspectRatio() const;                               // 17
    virtual void LoadSettings(char *name);                                   // 18
    virtual f32 GetTextScaleMultiplier() const;                              // 19
    virtual void Vfn20();                                                    // 20
    virtual i32 IsCameraTransitioning() const;                               // 21

    void UpdateBackgroundAlpha(f32 dt);
    void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character, i32 alt) const;
    void Unklb1x005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame, f32 alpha, f32 alpha2, i32 u0, i32 u1);
    i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw);
    void Unklb1x005c5070(f32 *c, f32 r, i32 p4, i32 segs, void *mtl, u32 colour);
    void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
    void Unklb1x005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl, u32 colour, i32 closed, i32 aspect, f32 *cap_a,
                         f32 *cap_b);
    void Unklb1x005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
    void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
    void Unklb1x005c3f20(const IDVEC_s &v);
    static const char *Unklb1x005c3f50();
    char *Unklb1x005c3f60();
    IDMTL_s *Unklb1x005c3f70() const;
    char *Unklb1x005c3f80();
    void RenderStrobePattern();
    void RenderInterlacePattern();
    void RenderOverlay();
    void RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl);
    u8 Unklb1x005c3f90() const;
    void Unklb1x005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl, f32 depth, i32 flag) const;
    void RenderRectangle(IDVEC2_s *pos, f32 a, f32 b, u32 *colour, numtl_s *mtl, f32 depth) const;
    void Unklb1x005c3fd0(void *a, void *b);
    __declspec(noinline) void Unklb1x005c45a0(f32 x, f32 y, f32 z) const;

    u8 pad4[0x10 - 4];
    char level_name[0x40];      // 0x010
    char transition_name[0x40]; // 0x050
    nuhspecial_s special90;     // 0x090
    f32 f9c;                    // 0x09c
    f32 fa0;                    // 0x0a0
    u8 pad0a4[0xb0 - 0xa4];
    f32 vb0[4];    // 0x0b0
    f32 vc0[4];    // 0x0c0
    IDSub0 sub0d0; // 0x0d0
    f32 e0[4];     // 0x0e0
    f32 f0[4];     // 0x0f0
    IDVEC_s v100;  // 0x100
    f32 v110[4];   // 0x110
    f32 m120[16];  // 0x120
    f32 m160[16];  // 0x160
    f32 f1a0;      // 0x1a0
    u8 pad1a4[0x1b0 - 0x1a4];
    f32 v1b0[4];               // 0x1b0
    f32 v1c0[4];               // 0x1c0
    f32 v1d0[4];               // 0x1d0
    f32 v1e0[4];               // 0x1e0
    f32 v1f0[4];               // 0x1f0
    IDVEC_s v200;              // 0x200
    IDVEC_s v210;              // 0x210
    f32 f220;                  // 0x220
    i32 i224;                  // 0x224
    i32 i228;                  // 0x228
    f32 f22c;                  // 0x22c
    i32 i230;                  // 0x230
    f32 f234;                  // 0x234
    f32 f238;                  // 0x238, strobe phase
    char texture_name_a[0x40]; // 0x23c
    char texture_name_b[0x40]; // 0x27c
    IDMTL_s *mtl_a;            // 0x2bc
    IDMTL_s *mtl_b;            // 0x2c0
    IDMTL_s *interlace_mtl;    // 0x2c4
    IDMTL_s *strobe_mtl;       // 0x2c8
    IDMTL_s *white_noise_mtl;  // 0x2cc
    u16 noise[50];             // 0x2d0
    f32 f334;                  // 0x334
    f32 f338;                  // 0x338
    i32 i33c;                  // 0x33c
};

struct IDWorldScene_s {
    u8 pad0[0x140];
    nugscn_s *scene; // 0x140
};

struct IDProj {
    u32 pad0[0x9c / 4];
    f32 f9c, fa0;
    u32 pad1[3];
    f32 pos[3];
    u32 pad2;
    f32 c[3];
    u32 pad3;
    f32 d[3];
    u32 pad4;
    f32 e[3];
    u32 pad5;
    f32 fallback[4];
    u32 pad6[4];
    f32 g[3];
    u32 pad7[0x94 / 4];
    f32 pos2[3];
    u32 pad8;
    f32 c2[3];
    u32 pad9;
    f32 d2[3];
    u32 pad10;
    f32 e2[3];
    u32 pad11;
    f32 g2[3];
    void Unklb1x005c40b0(f32 *out, f32 *in);
    void Unklb1x005c4310(f32 *out, f32 x, f32 y, f32 z);
    void Unklb1x005c4550(f32 *screen, f32 x, f32 y, f32 z);
};

struct IDV4 {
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

struct NearestPlayerView {
    char pad0[0xb0];
    NUVEC pos;
    f32 NearestPlayerDist();
};

struct __declspec(align(16)) Unklb1x005c63c0V {
    f32 x, y, z, w;
};

struct IDSTROBEMTL_s {
    u8 pad0[0x54];
    f32 r, g, b;
};

struct IDU4 {
    u32 a, b, c, d;
};

// Mac: class VuVec (16 bytes, 16-aligned) and its inline operators, as far as
// they are used here.

// A 16-byte vector member viewed as the class.
#define IDV(v) (*(VuVec *)(v))
