// legogame/unk_00421f90.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// Mac order: Collection_CheckDrivingVehicleFn, ..Floating.., ..Flying..,
// VehicleArea_GetCollection, FixUpCharacters (after InitDefaultGame).

typedef struct GCDATA_s {
    u8 pad0[0x14c];
    u32 flags_lo : 13; // 0x14c
    u32 floating : 1;
    u32 flying : 1;
    u32 flags_hi : 17;
    u8 pad150[0x240 - 0x150];
} GCDATA;

typedef struct COLLECTION_s COLLECTION;

typedef struct CHARACTERDATA_s {
    i32 type; // 0x00
    u8 pad04[0x14];
    void *move_fn;    // 0x18
    void *animate_fn; // 0x1c
    u8 pad20[0x48 - 0x20];
} CHARACTERDATA;

typedef struct CHARFIXUP_s {
    char *name;
    i16 *id;
} CHARFIXUP;

typedef struct CHARACTER_SHADOW_PACKET CHARACTER_SHADOW_PACKET;

struct Unklb1x0041e150Rec {
    u32 a;
    u16 b;
    u8 c, d, e, f, g;
    u8 pad;
    f32 h;
    u32 i;
};

struct Itemlb1x_41e_6f0 {
    i32 f0;
    u32 flags;
};

struct Setlb1x_41e_6f0 {
    char pad0[8];
    Itemlb1x_41e_6f0 **items;
    i32 *present;
};

struct World0041e4f0 {
    char pad0[0x2bf8];
    void *ai;
};

struct AnimTabs {
    char pad0[8];
    u8 **a;
    i32 *b;
};

struct CharAnimEntlb1x_41e_930 {
    i32 f0;
    u32 flags;
};

struct Unklb1x_41e_b50Plane {
    nuvec_s point;
    nuvec_s normal;
};

// GLOBAL: LEGOINDY 0x00acc6cc
extern i32 VehicleArea;

// MovePlayerSpline
// Fields of GameObject_s that FUN_lb1x0041f150 and MovePlayer use.
struct Unk41f700BoundPad {
    u8 pad00[0x92];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
};

struct Unklb1x_41f_150Pad {
    Unk41f700BoundPad *bound_pad; // 0x00
    u32 buttons_held;             // 0x04
    u32 buttons_pressed;          // 0x08
    u8 pad0c[0x25 - 0xc];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x54 - 0x40];
    void *operator_data;      // 0x54
    u16 previous_input_angle; // 0x58

    union {
        u16 flags5a; // 0x5a

        struct {
            u16 flags5a_0 : 3;
            u16 waggle : 1;
            u16 flags5a_4 : 2;
            u16 magnitude_changed : 1;
            u16 flags5a_7 : 9;
        };
    };

    u16 animation_input_angle; // 0x5c
};

struct Unklb1x_41f_150SplinePos {
    void *spline; // 0x00
    u8 pad04[2];
    i8 looping; // 0x06
    u8 pad07[0x1c - 7];
    f32 along; // 0x1c
};

struct Unklb1x_41f_150GameChar {
    u8 pad00[0xa0];
    f32 stop_speed; // 0xa0
    u8 pada4[4];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u8 padb4[0xbc - 0xb4];
    f32 hover_height; // 0xbc
    u8 padc0[0x130 - 0xc0];
    f32 banking; // 0x130
    u8 pad134[0x13c - 0x134];

    union {
        u32 flags13c; // 0x13c

        struct {
            u32 flags13c_0 : 3;
            u32 no_tiptoe : 1;
            u32 flags13c_4 : 3;
            u32 dont_move : 1;
            u32 flags13c_8 : 24;
        };
    };

    u8 pad140[4];

    union {
        u32 flags144; // 0x144

        struct {
            u32 flags144_0 : 3;
            u32 flag144_8 : 1;
            u32 flags144_4 : 28;
        };
    };

    u32 flags148_0 : 29; // 0x148
    u32 on_rails : 1;
    u32 flags148_30 : 2;
};

struct Unk41f150CharData {
    u8 pad00[4];

    union {
        u32 model_flags; // 0x04

        struct {
            u32 model_flags_0 : 5;
            u32 protocol : 1;
            u32 model_flags_6 : 7;
            u32 vehicle : 1;
            u32 model_flags_14 : 18;
        };
    };

    u8 pad08[0x18 - 8];
    void (*move_fn)(GameObject_s *obj); // 0x18
    u8 pad1c[0x24 - 0x1c];
    Unklb1x_41f_150GameChar *game_character; // 0x24
};
struct Unklb1x_41f_150Obj;

struct Unklb1x_41f_700Techno {
    u8 pad00[0x83];
    u8 target_mode; // 0x83
    u8 pad84[0xb8 - 0x84];
    Unklb1x_41f_150Obj *controlled_player; // 0xb8
};
struct Unklb1x_420_8f0Path;
struct Unklb1x_420_8f0PathCnx;

struct Unklb1x_41f_150Model {
    u8 pad00[0xc];
    void **animations; // 0x0c, indexed by animation
};

struct Unk41f150Coins {
    u32 coins; // 0x00
    f32 scale; // 0x04
};

struct Unklb1x_41f_150Obj {
    u8 pad00[8];
    u8 anim_packet[0x42 - 8]; // 0x08
    i16 requested_animation;  // 0x42
    u8 pad44[0x50 - 0x44];
    Unklb1x_41f_150Model *character_model; // 0x50
    Unk41f150CharData *character_data;     // 0x54
    u16 facing_angle;                      // 0x58
    u16 movement_facing_angle;             // 0x5a
    nuvec_s position;                      // 0x5c
    nuvec_s velocity;                      // 0x68
    nuvec_s previous_velocity;             // 0x74
    nuvec_s collision_position;            // 0x80
    nuvec_s start_position;                // 0x8c
    nuvec_s initial_position;              // 0x98
    u8 pada4[0xa8 - 0xa4];
    f32 origin_scale;     // 0xa8
    f32 collision_radius; // 0xac
    u8 padb0[0x17c - 0xb0];
    f32 collision_min_y; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 collision_max_y; // 0x188
    u8 pad18c[0x190 - 0x18c];
    nuvec_s upper_position; // 0x190

    union {
        nuvec_s lower_position; // 0x19c

        struct {
            f32 lower_position_x;
            f32 lower_position_y; // 0x1a0
        };
    };

    u8 pad1a8[0x1d8 - 0x1a8];
    f32 respawn_timer; // 0x1d8
    f32 radius;        // 0x1dc
    f32 height;        // 0x1e0
    u8 pad1e4[0x1f8 - 0x1e4];

    union {
        u32 flags1f8; // 0x1f8

        struct {
            u32 flags1f8_0 : 10;
            u32 creature : 1;
            u32 flags1f8_11 : 21;
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 flags1fc_0 : 7;
            u32 player_active : 1;
            u32 flag1fc_100 : 1;
            u32 flags1fc_9 : 7;
            u32 flag1fc_10000 : 1;
            u32 flags1fc_17 : 15;
        };

        struct {
            u32 : 3;
            u32 flag1fc_3 : 1;
            u32 flag1fc_4 : 1;
            u32 : 1;
            u32 flag1fc_6 : 1;
        };
    };

    f32 movement_direction_x; // 0x200
    u8 pad204[0x208 - 0x204];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height; // 0x218
    f32 floor_height;          // 0x21c
    f32 water_height;          // 0x220
    u8 pad224[0x244 - 0x224];
    u16 pitch_angle;    // 0x244
    u16 movement_angle; // 0x246
    u8 pad248[0x24a - 0x248];
    i16 supporting_platform_id; // 0x24a
    i8 player_index;            // 0x24c
    u8 ground_flags;            // 0x24d
    u8 previous_ground_flags;   // 0x24e
    i8 ground_layer;            // 0x24f
    u8 pad250;
    i8 floor_surface;     // 0x251
    u8 is_underwater;     // 0x252
    u8 water_intersects;  // 0x253
    u8 model_draw_result; // 0x254
    u8 pad255[2];
    u8 dead; // 0x257
    u8 pad258[0x3a4 - 0x258];
    nuvec_s ai_movement_position; // 0x3a4
    u8 pad3b0[0x3cf - 0x3b0];
    u8 ai_goal_speed_mode;  // 0x3cf
    u8 ai_movement_stopped; // 0x3d0
    u8 pad3d1[0x3e8 - 0x3d1];
    Unklb1x_420_8f0Path *path;               // 0x3e8
    Unklb1x_420_8f0PathCnx *path_connection; // 0x3ec
    u8 path_direction;                       // 0x3f0
    u8 pad3f1[0x3f6 - 0x3f1];
    u16 path_flags; // 0x3f6
    u8 pad3f8[0x418 - 0x3f8];
    void *ai_path_target; // 0x418
    u8 pad41c[0x47c - 0x41c];
    void *ai_movement_look_target; // 0x47c

    union {
        u32 ai_flags; // 0x480

        struct {
            u32 ai_flags_0 : 3;
            u32 ai_following_formation : 1;
            u32 ai_flags_4 : 14;
            u32 ai_zero_acceleration : 1;
            u32 ai_intermediate_target : 1;
            u32 ai_flags_20 : 12;
        };
    };

    u8 pad484[0x8a8 - 0x484];
    nuvec_s contact_position; // 0x8a8
    nuvec_s contact_normal;   // 0x8b4
    i8 contact_material[4];   // 0x8c0
    i32 i8c4;                 // 0x8c4, TerrainPlatId
    u8 pad8c8[0x958 - 0x8c8];
    nuvec_s context_position; // 0x958
    u8 pad964[0x988 - 0x964];
    f32 f988;         // 0x988
    f32 turn_braking; // 0x98c
    u8 pad990[0x9bc - 0x990];
    Unklb1x_41f_700Techno *techno; // 0x9bc
    u8 pad9c0[0x9d0 - 0x9c0];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    u8 pad9dc;
    u8 context_state; // 0x9dd
    u8 pad9de;
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0x9ed - 0x9e0];
    u8 tag_flags_0 : 1; // 0x9ed
    u8 tag_disabled : 1;
    u8 tag_flags_2 : 6;
    u8 pad9ee[0xb54 - 0x9ee];
    i16 sb54; // 0xb54, a platform id
    u8 padb56[0xb88 - 0xb56];
    Unk41f150Coins *coin_packet; // 0xb88
    u8 padb8c[0x112c - 0xb8c];
    Unklb1x_41f_150Pad *pad; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    u8 *p1144; // 0x1144
    u8 pad1148[0x1158 - 0x1148];
    void *takeover_source; // 0x1158
    u8 plb1x_ad1_15c[0x11b8 - 0x115c];
    Unklb1x_41f_150Obj *p11b8; // 0x11b8
    i32 i11bc;                 // 0x11bc
    u8 plb1x_ad1_1c0[0x11cc - 0x11c0];
    f32 shield_scale; // 0x11cc
    u8 plb1x_ad1_1d0[0x11e4 - 0x11d0];
    f32 delayed_turn_timer; // 0x11e4
    u8 pad11e8[0x1280 - 0x11e8];
    f32 f1280; // 0x1280
    u8 pad1284[0x1304 - 0x1284];
    u16 movement_lean_angle; // 0x1304
    u8 pad1306[0x130c - 0x1306];
    u32 flags130c; // 0x130c
    u8 pad1310[0x131c - 0x1310];
    u8 jump_variant_state; // 0x131c
    u8 pad131d[0x1322 - 0x131d];
    u8 vehicle_secondary_hp; // 0x1322
    u8 pad1323[0x137c - 0x1323];
    Unklb1x_41f_150SplinePos movement_spline_position; // 0x137c
    nuvec_s movement_spline_offset;                    // 0x139c
    f32 movement_spline_lateral_speed;                 // 0x13a8
    u8 pad13ac[0x13c4 - 0x13ac];
    void *context_target_position; // 0x13c4
    u8 pad13c8[0x13ec - 0x13c8];
    f32 run_speed_override;  // 0x13ec
    f32 walk_speed_override; // 0x13f0
    u8 pad13f4[0x140c - 0x13f4];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 portal_flags_0 : 29;
            u32 catch_up_forbidden : 1;
            u32 portal_flags_30 : 2;
        };
    };

    union {
        u32 flags_ef0; // 0x1410

        struct {
            u32 flags1410_0 : 8;
            u32 dont_move : 1;
            u32 flags1410_9 : 5;
            u32 catch_up : 1;
            u32 flags1410_15 : 17;
        };
    };

    union {
        u32 flags_ef4; // 0x1414

        struct {
            u32 flags1414_0 : 24;
            u32 flag1414_24 : 1;
            u32 flags1414_25 : 3;
            u32 flag1414_10000000 : 1;
            u32 flags1414_29 : 3;
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u8 flags1418_0 : 2;
            u8 can_move_when_deactivated : 1;
            u8 flags1418_3 : 5;
        };

        struct {
            u32 : 14;
            u32 flag1418_14 : 1;
            u32 : 13;
            u32 flag1418_28 : 1; // FUN_lb1x005f9060
        };
    };

    u8 pad141c[0x1438 - 0x141c];
    f32 offscreen_time;          // 0x1438
    char *doomed_escape_locator; // 0x143c
    u8 pad1440[0x144c - 0x1440];
    nuvec_s surface_normal; // 0x144c
    u8 pad1458[0x1464 - 0x1458];
    f32 facing_direction[3]; // 0x1464
    u8 pad1470[0x1524 - 0x1470];
    f32 character_bottom; // 0x1524
    f32 character_top;    // 0x1528
    u8 pad152c[0x1534 - 0x152c];
    f32 f1534;             // 0x1534
    f32 collision_y_scale; // 0x1538
    u8 pad153c[0x1548 - 0x153c];
    f32 reflection_height; // 0x1548
    f32 flicker_time;      // 0x154c
    u8 pad1550[0x1564 - 0x1550];
    f32 terrain_impact_speed; // 0x1564
    u8 pad1568[0x1578 - 0x1568];
    void *p1578; // 0x1578
    u8 pad157c[0x159c - 0x157c];

    union {
        u16 lift_clear_state;  // 0x159c
        u8 terrain_contact[2]; // 0x159c, NewTerrainScaleYMask hit flags
    };

    u8 pad159e[0x15aa - 0x159e];
    u16 previous_movement_angle; // 0x15aa
    u8 plb1x_ad1_5ac[0x15b8 - 0x15ac];
    i16 terrain_platform_id;  // 0x15b8
    i16 excluded_platform_id; // 0x15ba
    i16 platform_id;          // 0x15bc
    u8 pad15be[0x15c0 - 0x15be];
    u8 contact_count; // 0x15c0
    u8 b15c1;         // 0x15c1
    u8 movement_mode; // 0x15c2
    u8 b15c3;         // 0x15c3
    u8 pad15c4[0x15c7 - 0x15c4];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x15f4 - 0x15c8];
    void *p15f4; // 0x15f4
};
struct CHARCONTEXTINFO_s;

typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;

extern struct {
    u32 flags;
    char pad[24];
} ClimbTypes[];

struct Unklb1x_420_8f0Impact { // one TerrainSetImpactData record
    nuvec_s position;          // 0x00
    nuvec_s normal;            // 0x0c
    i8 material[4];            // 0x18, [0] = surface
};

struct Unklb1x_420_8f0PathNode {
    u8 pad00[0x2b];
    u8 runtime_flags; // 0x2b
    u8 pad2c[0x5c - 0x2c];
};

struct Unklb1x_420_8f0Path {
    u8 pad00[0x7c];
    Unklb1x_420_8f0PathNode *nodes; // 0x7c
};

struct Unklb1x_420_8f0PathCnx {
    u32 traversal_flags; // 0x00
    u8 pad04[4];
    u32 original_traversal_flags; // 0x08
    u8 pad0c[4];
    u8 node_indices[2]; // 0x10
};

struct Unk4208f0CharPlatform {
    u8 pad00[0x10];
    Unklb1x_41f_150Obj *object; // 0x10
};

struct Unk4208f0CharPlatformSys {
    i32 pad0;
    i32 count;                          // 0x04
    Unk4208f0CharPlatform platforms[1]; // 0x08
};

struct Unklb1x_420_8f0Grabber {
    u8 pad00[0x670];
    f32 platform_contact_timer; // 0x670
    u8 pad674[0x67e - 0x674];
    i16 platform_id; // 0x67e
};

struct Unklb1x_420_8f0Level {
    u8 pad00[0x64];
    u32 flags; // 0x64
};

struct Unk4208f0DebrisTab {
    u8 pad00[0xa50];
    i32 ida50; // 0xa50
};

struct Unk4208f0Debris {
    u8 pad00[8];
    Unk4208f0DebrisTab *p08; // 0x08
};

struct Unklb1x_420_8f0Terrain {
    u8 pad00[0x1bac];
    i32 minimum_height; // 0x1bac
};

struct Unk4208f0Blowup {
    u8 pada[0xa0];
    u32 flagsa0; // 0xa0
    u8 pada4[0x10e - 0xa4];
    i16 platform_id; // 0x10e
};

struct Unk4208f0Context9bc {
    u8 pad00[0x78];

    struct {
        u8 pad00[0x12];
        u8 b12; // 0x12
    } *p78;     // 0x78
};

struct Unklb1x_420_8f0Surface {
    f32 movement_scale; // 0x00
    u32 flags;          // 0x04
    u8 pad08[0x1c - 8];
};

struct Unklb1x_420_8f0Layer {
    u32 flags; // 0x00
    u8 pad04[0x1c - 4];
};

#define PAD_BOUND(object) ((nupad_s *)(object)->pad->bound_pad)
#define CTX_FLAGS(object) CInfo[(object)->character_context].flags
#define GAMECHAR(object) (object)->character_data->game_character

struct Unklb1x_423_780Mid {
    i32 pad0[2];
    char *f8;
};

#define UNKlb1x_423_780_TBL (*(i32 **)(*(char **)(obj + 0x50) + 0xc))
#define UNKlb1x_423_780_SET(slot, off) Setlb1x_423_780(obj, (i16 *)(obj + (slot)), *(u16 *)(mid->f8 + (off)));
#undef tp
#undef UNKlb1x_423_780_TBL
#undef UNKlb1x_423_780_SET

struct Unk00424090Flags {
    u32 low : 15;
    u32 parity : 1;
};

struct AnimModelView {
    char pad0[0xc];
    void **anims;
};

struct AnimObjView {
    char pad0[0x50];
    AnimModelView *model;
};

struct Unk424a20Ch {
    char pad0[0x213];
    signed char f213;
    char pad214[0x227 - 0x214];
    u8 f227;
};

struct Unklb1x_424_a20Pl {
    char pad0[0x24];
    Unk424a20Ch *f24;
};

struct Unklb1x_424_a20Obj {
    char pad0[0x50];
    char *f50;
    Unklb1x_424_a20Pl *f54;
    char pad58[0x80 - 0x58];
    nuvec_s f80;
    char pad8c[0xbc8 - 0x8c];
    numtx_s fbc8[1];
    char pad_after[0x11cc - 0xbc8 - sizeof(numtx_s)];
    f32 f11cc;
    f32 f11d0;
    char plb1x_ad1_1d4[0x1321 - 0x11d4];
    u8 f1321;
    char pad1322[0x1548 - 0x1322];
    f32 f1548;
    char pad154c[0x15c3 - 0x154c];
    u8 f15c3;
};

struct Unklb1x_424_a20Pw {
    char pad0[0xd0];
    f32 fd0;
};

struct Unklb1x_424_a20World {
    char pad0[0x12c];
    Unklb1x_424_a20Pw *f12c;
};

struct Unklb1x_424_bf0Noise {
    char pad0[0x1314];
    u8 noise[4];
};

void ResetPlayer(struct gameobject_s *arg0, i32 arg1, struct nuvec_s *arg2, i32 arg3);
// GLOBAL: LEGOINDY 0x00aae1f0
extern struct gameobject_s *Player[8];
// GLOBAL: LEGOINDY 0x00aae218
extern i32 PLAYERCOUNT;

struct UnkShadowObj {
    char pad0[0x84];
    f32 y;
    char pad1[0x21c - 0x88];
    f32 floor_height;
};

// GLOBAL: LEGOINDY 0x00909300
extern f32 ComplexShadowBase;
// GLOBAL: LEGOINDY 0x00acc6cc
extern i32 VehicleArea;

void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance, f32 far_distance);

// FUNCTION: LEGOINDY 0x00421f90
void ConfigureComplexShadow(UnkShadowObj *object) {
    NUVEC direction;
    f32 distance;
    if (object != NULL) {
        direction.x = 65536.0f;
        direction.y = object->y;
        direction.z = object->floor_height - 0.1f;
    } else {
        direction.x = 0.0f;
        direction.y = -ComplexShadowBase * 0.25;
        direction.z = 0.0f;
    }
    distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct Unk426270Ent {
    i16 id;
    u8 flag;
    u8 pad3;
};

struct Unklb1x_426_270Model {
    char pad0[3];
    u8 loaded;
};

struct Unklb1x_426_270Sc {
    u8 type;
    char pad1[3];
    char *name;
};

struct Unklb1x_426_270Spec {
    u8 special[0xe];
    u8 found;
    u8 padf;
};

struct Unklb1x_426_510Model {
    u8 pad0[0x148];
    u32 flags;
    u8 pad14c[0x240 - 0x14c];
};

struct Unk426510Char {
    u32 pad0;
    u32 flags;
    u8 pad8[0x14 - 8];
    u16 size;
    u8 pad16[0x48 - 0x16];
};

struct Unklb1x_426_f80Obj {
    char pad0[0x1278];
    f32 f1278;
};

struct CharSysView2 {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

struct GCDataView2 {
    char pad0[4];
    char *layers;
    char pad8[0x234];
    u8 layer_count;
    char pad23d[3];
};

// FUNCTION: LEGOINDY 0x00422760
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object) {
    struct gameobject_s *other = 0;
    if (object == Player[0]) {
        other = Player[1];
    } else if (object == Player[1]) {
        other = Player[0];
    } else {
        return 0;
    }
    if (other != 0) {
        if (((unsigned char *)other)[0x1fc] & 0x80) {
            return other;
        }
    }
    return 0;
}

struct Unk4269a0Data {
    char pad0[0x168];
    u32 mask168;
    char pad16c[0x228 - 0x16c];
    signed char b228;
    signed char b229;
    signed char b22a;
    signed char b22b;
    signed char b22c;
    signed char b22d;
    signed char b22e;
    signed char b22f;
};

struct Unklb1x_426_9a0P54 {
    char pad0[0x24];
    Unk4269a0Data *data;
};

struct Unklb1x_426_9a0P1144 {
    char pad0[0x14];
    u32 flags14;
    char pad18[4];
    u32 v1c;
    u32 v20;
    u32 v24;
    u32 v28;
    u32 v2c;
};

struct Unklb1x_426_9a0Obj {
    char pad0[0x54];
    Unklb1x_426_9a0P54 *p54;
    char pad58[0x9db - 0x58];
    char b9db;
    char pad9dc[0x1144 - 0x9dc];
    Unklb1x_426_9a0P1144 *p1144;
    char pad1148[0x1158 - 0x1148];
    void *p1158;
    char plb1x_ad1_15c[0x1418 - 0x115c];
    u32 flags1418;
    char pad141c[0x1574 - 0x141c];
    i32 v1574;
    char pad1578[0x1590 - 0x1578];
    u8 b1590;
    char pad1591[0x15b0 - 0x1591];
    i16 s15b0;
};
struct GameObject_s;

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

struct numtx_s;
extern numtx_s vumtx_identity;

// 0x0041a3c0's body, from lb1.
static void NuMtxCopyInline_422bf0(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

// FUNCTION: LEGOINDY 0x00422bf0
static void Unk_00422bf0(f32 *dst) {
    NuMtxCopyInline_422bf0(dst, (f32 *)&vumtx_identity);
}

void Unk_InlineUser_00422bf0(f32 *dst) {
    Unk_00422bf0(dst);
}

// from saga-pc legogame/creature.cpp
// FUNCTION: LEGOINDY 0x004239a0
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
    i32 i;
    NUVEC offset = {0.0f, 0.0f, 0.2f};
    for (i = 0; i < PLAYERCOUNT; i++) {
        NUVEC position = {x, y, z};
        NuVecAdd(&position, &position, &offset);
        ResetPlayer(Player[i], 1, &position, 1);
        NuVecRotateY(&offset, &offset, 0x2000);
    }
}
struct GameObject_s;

struct AICreatureView {
    char pad0[0x10];
    char script_name[0x54 - 0x10];
    u8 count;
    char pad55[0x84 - 0x55];
    u8 activation_difficulty;
    char pad85[0x87 - 0x85];
    u8 activation_type;
    char pad88[0x90 - 0x88];
    f32 start_stagger;
    char pad94[0xa8 - 0x94];
};

struct AIStateView {
    char pad0[0x18];
    char *name;
};

struct AIObjView {
    char pad0[0x1f8];
    u32 flags_1f8_lo : 10;
    u32 creature : 1;
    u32 flags_1f8_hi : 21;
    u32 flags_1fc_word;
    char pad200[0x257 - 0x200];
    u8 dead;
    char pad258[0x290 - 0x258];
    char ai_packet[8];
    AIStateView *state;
    char pad29c[0x3c8 - 0x29c];
    u8 creature_index;
    char pad3c9[0x3ce - 0x3c9];
    u8 reset_mode;
    char pad3cf[0x3d8 - 0x3cf];
    u8 group_member_index;
    char pad3d9[0x494 - 0x3d9];
    u32 respawn_count;
    f32 spawn_delay;
    char pad49c[0x1648 - 0x49c];
};

struct AILevelProgressView {
    char pad0[0x2808];
    u64 disabled_ai_objects;
};

struct AIWorldView {
    char pad0[0x134];
    AILevelProgressView *level_progress;
};

struct AISystemView {
    char pad0[0x224];
    AICreatureView *creatures;
    char pad228[0x1692 - 0x228];
    u16 reset_flags;
};

struct Unklb1x_428_3a0PathInfo {
    u32 d[7];
};

struct Unk427150Bits {
    u32 lo : 10;
    u32 b10 : 1;
    u32 mid : 16;
    u32 b27 : 1;
    u32 hi : 4;
};

struct Unk428c70Bits {
    u32 lo : 14;
    u32 b14 : 1;
    u32 hi : 17;
};

struct Unk427de0Flags {
    u32 lo : 25;
    u32 b25 : 1;
    u32 hi : 6;
};

struct Unk427de0F1fc {
    u32 lo : 13;
    u32 b13 : 1;
    u32 hi : 18;
};

struct Unklb1x_427_de0Path {
    u32 d[7];
};

struct Unklb1x_429_060Out {
    u32 d[0x400];
};

struct Unklb1x_429_060TerLayer {
    u32 flags;
    u32 pad4[6];
};

struct Unk429ab0Bits {
    u32 lo : 11;
    u32 b11 : 1;
    u32 mid : 17;
    u32 b29 : 1;
    u32 hi : 2;
};

// Player item holders (4 slots): draws each held item's object at its joint
// matrix, plus an optional reflection pass.
struct Unklb1x_42a_440P24 {
    char pad0[0x148];
    u8 f148;
    char pad149[0x1ca - 0x149];
    i16 f1ca;
    char pad1cc[0x1ec - 0x1cc];
    i8 slots[4]; // 0x1ec
};

struct Unklb1x_42a_440P54 {
    char pad0[4];
    u8 f4;
    char pad5[0x24 - 5];
    Unklb1x_42a_440P24 *f24;
};

struct Unklb1x_42a_440Obj {
    char pad0[0x50];
    char *f50;
    Unklb1x_42a_440P54 *f54;
    char pad58[0x24c - 0x58];
    u8 f24c;
    char pad24d[0x9db - 0x24d];
    u8 f9db;
    char pad9dc[0x10e4 - 0x9dc];
    f32 f10e4[3];
    char pad10f0[0x1548 - 0x10f0];
    f32 f1548;
    char pad154c[0x15b0 - 0x154c];
    u16 f15b0;
    char pad15b2[0x15c3 - 0x15b2];
    u8 f15c3;
};

struct Unklb1x_42a_440World {
    char pad0[0x12c];

    struct {
        char pad[0xd0];
        f32 fd0;
    } *f12c;

    char pad130[0x2b04 - 0x130];
    char *f2b04;
};

struct Unklb1x_42a_990Obj {
    char pad0[0x50];
    char *f50;
    char pad54[0x1548 - 0x54];
    f32 f1548;
    char pad154c[0x15c3 - 0x154c];
    u8 f15c3;
    u8 f15c4;
};

struct Unk42a990CharSys {
    char pad0[0x18];
    char *f18;
    u16 *f1c;
};

struct Unklb1x_42a_990WorldPlayer {
    char padd[0xd0];
    f32 fd0;
};

struct Unklb1x_42a_990World {
    char pad0[0x12c];
    Unklb1x_42a_990WorldPlayer *f12c;
};

struct Unklb1x_42a_b30Packet {
    u32 w[0x12];
};

struct RemoteNumberText_unk {
    i16 *character; // 0x00
    f32 y;          // 0x04
    f32 z;          // 0x08
    f32 scale;      // 0x0c
    f32 scale_add;  // 0x10
};

typedef void (*PostAnimateFn)(char *);

struct Unk428900Locators {
    u32 unknown_0 : 5;
    u32 locators_updated : 1;
};
