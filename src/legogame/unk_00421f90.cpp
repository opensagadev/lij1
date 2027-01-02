// legogame/unk_00421f90.cpp: ported from lb1.
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/numath/nurand.h"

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

#define PAD_BOUND(object) ((nupad_s *)(object)->pad->bound_pad)
#define CTX_FLAGS(object) CInfo[(object)->character_context].flags
#define GAMECHAR(object) (object)->character_data->game_character

#define UNKlb1x_423_780_TBL (*(i32 **)(*(char **)(obj + 0x50) + 0xc))
#define UNKlb1x_423_780_SET(slot, off) Setlb1x_423_780(obj, (i16 *)(obj + (slot)), *(u16 *)(mid->f8 + (off)));
#undef tp
#undef UNKlb1x_423_780_TBL
#undef UNKlb1x_423_780_SET
struct GameObject_s;

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

struct numtx_s;
extern numtx_s vumtx_identity;

extern "C" i32 NuFParGetWord(NUFPAR *parser);

struct CHARCONFIG_RUNTIME_s {
    u8 pad0[0x1a0 - 0x0];
    i8 variant;
    u8 pad1a1[0x1a9 - 0x1a1];
    u8 security_guard;
    u8 security_access;
};

// The parser state (charconfig_unk.cpp).
struct CCState00628a70 {
    void *character;
    CHARCONFIG_RUNTIME_s *runtime;
};

extern CCState00628a70 g_unk00ace9b8;
extern "C" i32 CharVariant_Find(char *name);

extern CCState00628a70 g_unk00ace9b8;

// 0x0041a3c0's body, from lb1.
static void NuMtxCopyInline(f32 *dst, f32 *src) {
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

struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id;                 // 0x00
    u32 model_flags;             // 0x04
    char *dir;                   // 0x08
    char *file;                  // 0x0c
    CHARACTERANIM_s *animations; // 0x10
    i16 animation_count;         // 0x14
    i16 icon_model;              // 0x16
    void *move_fn;               // 0x18
    void *animate_fn;            // 0x1c
    void *post_animate_fn;       // 0x20
    void *game_character;        // 0x24
    void *effects;               // 0x28
    f32 scaled_radius;           // 0x2c
    f32 collision_radius;        // 0x30
    f32 bottom;                  // 0x34
    f32 top;                     // 0x38
    f32 model_scale;             // 0x3c
    u32 ai_path_capabilities;    // 0x40
    u32 extra_flags;             // 0x44
};

extern CHARACTERDATA *CDataList;

template <class T> static inline T &At(void *base, int off) {
    return *(T *)((char *)base + off);
}

void Player_ResetContexts(GameObject_s *object);

typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVEC position;                          // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet);
struct Unk0062bf20;
void Unk0062bf20_Init(Unk0062bf20 *p);

extern i16 id_DRAGBOMBGROUND;
struct CHARACTERANIM_s;

extern CHARACTERDATA *CDataList;
void Move_DRAGBOMB(GameObject_s *object);
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;

void SetFlicker(GameObject_s *object, float duration);

void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj, AIPACKET_s *ai, i32 a, i32 b);

extern "C" void ResetPlayerAI(GameObject_s *obj);

extern variptr_u characterbuffer_end;
extern VARIPTR characterbuffer_base;

extern variptr_u characterbuffer_end;
extern VARIPTR characterbuffer_base;

struct Unk426f80Obj {
    u8 pad0[0x123c - 0x0];
    f32 powerup_time;
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x936f10, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};

// from lb1 legogame/unk_0041d1c0.cpp
i32 FUN_00422bb0(Unk426f80Obj *obj) {
    if (Cheat_IsOn(&g_unk009099e8[CHEAT_SUPERSABRES])) {
        return 1;
    }
    if (obj != NULL && obj->powerup_time > 0.0f) {
        return 1;
    }
    return 0;
}

extern variptr_u characterbuffer_end;
extern VARIPTR characterbuffer_base;

void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj, AIPACKET_s *ai, i32 a, i32 b);

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

static void Unk_00422bf0(f32 *dst) {
    NuMtxCopyInline(dst, (f32 *)&vumtx_identity);
}

void FUN_00420080(GameObject_s *object, i32 a);
void FUN_0041aac0(GameObject_s *object, void *data);
void FUN_004b89d0(GameObject_s *object, i32 a);
struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct COINPACKET_s;
struct gameobject_s;

struct Model_00422c00 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

extern "C" void ResetCharacterIdle(gameobject_s *object, i32 mode, i32 animation);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet);
extern "C" void ScaleGameObject(GameObject_s *object);
void ResetCoinPacket(COINPACKET_s *packet);
extern f32 TOGGLEHOLDTIME;
extern "C" nuvec_s v000;

// from lb1 batman/unk_0041d1c0.cpp
void ResetPlayerMoves(GameObject_s *object) {
    CHARACTERDATA *character_data;
    FUN_00420080(object, 1);
    FUN_0041aac0(object, OF(CHARACTERDATA *, object, 0x54));
    OF(f32, object, 0x14d4) = 0.0f;
    OF(nuvec_s, object, 0x200) = v000;
    OF(f32, object, 0x11c8) = 0.0f;
    OF(f32, object, 0x11f4) = TOGGLEHOLDTIME;
    OF(u32, object, 0x1374) |= 0x200;
    ResetCharacterIdle((gameobject_s *)object, 2, OF(i16, object, 0x1598));
    if (OF(Model_00422c00 *, object, 0x50)->animations[OF(i16, object, 0x1598)] != NULL) {
        ResetAnimPacket(&OF(ANIMPACKET_s, object, 0x8), OF(i16, object, 0x1598));
        SetAnimTimeRandom(OF(CHARACTERMODEL_s *, object, 0x50), &OF(ANIMPACKET_s, object, 0x8));
    } else {
        ResetAnimPacket(&OF(ANIMPACKET_s, object, 0x8), -1);
    }
    character_data = OF(CHARACTERDATA *, object, 0x54);
    OF(u8, object, 0x24e) = 0;
    OF(u8, object, 0x24d) = 0;
    OF(f32, object, 0xa8) = character_data->model_scale;
    OF(f32, object, 0x1494) = character_data->collision_radius;
    OF(f32, object, 0x1488) = character_data->bottom;
    OF(f32, object, 0x148c) = character_data->top;
    ScaleGameObject(object);
    OF(f32, object, 0x1498) = 0.0f;
    OF(f32, object, 0x14b0) = 0.0f;
    OF(u32, object, 0x128c) &= ~0x1c0000;
    ResetCoinPacket(OF(COINPACKET_s *, object, 0xb70));
    OF(u32, object, 0x1fc) &= ~0x2000;
    OF(f32, object, 0x1d8) = 0.0f;
    FUN_004b89d0(object, 1);
    OF(i32, object, 0x14f4) = 0;
}

void BuildObjectStateFlags(void *object);
i32 NuSpecialExistsFn(nuhspecial_s *special);

struct Unk427150Bits {
    u32 lo : 10;
    u32 b10 : 1;
    u32 mid : 16;
    u32 b27 : 1;
    u32 hi : 4;
};

i32 CanPullLevers(i32 character_id);
extern i32 FreePlay;
extern u64 CharacterMaskAll;
extern u8 (*SpecialRouteCharacterTypeIDFn)(char *name);
extern i32 g_unk00962144;
extern f32 DEFAULT_MOVE_RANGE;

struct InitConfig_00422d90 {
    u8 pad0[0x14 - 0x0];
    u8 icon_special[0xc]; // 0x14
    u8 pad20[0xf0 - 0x20];
    u32 flagsf0; // 0xf0
    u8 padf4[0xfc - 0xf4];

    union {
        u32 flagsfc;

        struct {
            u32 : 14;
            u32 bfc_14 : 1;
        };
    }; // 0xfc
};

struct InitCharacter_00422d90 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0xc - 0x8];
    char *file; // 0xc
    u8 pad10[0x24 - 0x10];
    InitConfig_00422d90 *game_character; // 0x24
};

struct InitSuit_00422d90 {
    u8 pad0[0x4 - 0x0];
    char *name; // 0x4
};

struct InitObject_00422d90 {
    u8 pad0[0x54 - 0x0];
    InitCharacter_00422d90 *character; // 0x54
    u8 pad58[0x1f8 - 0x58];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    u8 pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    u8 pad24d[0x264 - 0x24d];
    u32 u264;    // 0x264
    u64 mask268; // 0x268
    u64 mask270; // 0x270
    u8 pad278[0x344 - 0x278];
    u8 creature_set; // 0x344
    u8 pad345[0x364 - 0x345];
    u32 alert_target; // 0x364
    u8 pad368[0x36c - 0x368];
    u32 nearest_opponent; // 0x36c
    f32 nearest_metric;   // 0x370
    u32 pending_opponent; // 0x374
    u8 pad378[0x37c - 0x378];
    u32 opponent;        // 0x37c
    f32 opponent_metric; // 0x380
    u32 u384;            // 0x384
    u8 pad388[0x3c0 - 0x388];
    u64 mask3c0; // 0x3c0
    u8 pad3c8[0x420 - 0x3c8];
    f32 alert_target_timer; // 0x420
    u8 pad424[0x480 - 0x424];
    u32 flags480; // 0x480
    u8 pad484[0x488 - 0x484];
    f32 move_range; // 0x488
    u8 pad48c[0x9d5 - 0x48c];
    u8 flags9d5; // 0x9d5
    u8 pad9d6[0x112c - 0x9d6];
    InitSuit_00422d90 *suit; // 0x112c
    u8 pad1130[0x1140 - 0x1130];
    GameObject_s *rider; // 0x1140
    u8 pad1144[0x1330 - 0x1144];
    u64 mask1330;          // 0x1330
    u64 mask1338;          // 0x1338
    u32 u1340;             // 0x1340
    f32 f1344;             // 0x1344
    f32 current_speed_mul; // 0x1348
    f32 f134c;             // 0x134c
    u8 pad1350[0x1354 - 0x1350];
    f32 run_speed_override;  // 0x1354
    f32 walk_speed_override; // 0x1358
    u8 pad135c[0x136c - 0x135c];
    u32 u136c;     // 0x136c
    u32 flags1370; // 0x1370

    union {
        u32 flags1374;

        struct {
            u32 : 25;
            u32 can_pull_levers : 1;
        };
    }; // 0x1374

    u32 flags1378; // 0x1378

    union {
        u32 flags137c;

        struct {
            u32 : 8;
            u32 b137c_8 : 1;
        };
    }; // 0x137c

    u8 pad1380[0x1390 - 0x1380];
    u32 u1390; // 0x1390
    u32 u1394; // 0x1394
    u8 pad1398[0x13a0 - 0x1398];
    u32 u13a0; // 0x13a0
    u8 pad13a4[0x13d4 - 0x13a4];
    u8 joint_animation[0x68]; // 0x13d4
    u8 pad143c[0x1470 - 0x143c];
    u32 u1470; // 0x1470
    u8 pad1474[0x14c0 - 0x1474];
    f32 hover_height_override; // 0x14c0
    f32 scale_override;        // 0x14c4
    u8 pad14c8[0x14cc - 0x14c8];
    f32 anim_speed_mul; // 0x14cc
    f32 f14d0;          // 0x14d0
    u8 pad14d4[0x14d8 - 0x14d4];
    InitCharacter_00422d90 *hat; // 0x14d8
    u8 pad14dc[0x14ec - 0x14dc];
    u32 shadow_joint_mask; // 0x14ec
    u8 pad14f0[0x150c - 0x14f0];
    i16 character_id; // 0x150c
    u8 pad150e[0x1521 - 0x150e];
    u8 b1521; // 0x1521
    u8 pad1522[0x1527 - 0x1522];
    u8 b1527; // 0x1527
    u8 pad1528[0x152e - 0x1528];
    i16 safe_platform_id; // 0x152e
    u8 pad1530[0x1548 - 0x1530];
    u32 last_attacker; // 0x1548
    u32 u154c;         // 0x154c
    u8 pad1550[0x1558 - 0x1550];
    u32 u1558; // 0x1558
    u8 pad155c[0x1570 - 0x155c];
    u32 u1570; // 0x1570
};

extern "C" i32 StartupGameFlag0;
extern "C" i32 StartupGameFlag1;
extern i16 g_unk00908774;
extern i16 g_unk00908778;
extern i32 g_unk00935184;
extern u8 (*Unk_ad784c)(char *name);
void FUN_004a3d80(GameObject_s *object);
void SetPathCapabilities(GameObject_s *object);
void SleepDartWake(GameObject_s *object);

// from lb1 batman/unk_0041d1c0.cpp
void InitPlayerAI(GameObject_s *object_) {
    InitObject_00422d90 *object = (InitObject_00422d90 *)object_;
    u8 type;
    if (StartupGameFlag0 != 0) {
        FUN_004a3d80(object_);
    } else if (StartupGameFlag1 != 0) {
        SetPathCapabilities(object_);
    } else {
        BuildObjectStateFlags(object_);
    }
    SleepDartWake(object_);
    object->hat = NULL;
    if (NuSpecialExistsFn((nuhspecial_s *)object->character->game_character->icon_special)) {
        object->hat = object->character;
    }
    object->b137c_8 = object->character->game_character->bfc_14;
    if (object->character_id == g_unk00908774 || object->character_id == g_unk00908778) {
        object->b137c_8 = 1;
    }
    object->can_pull_levers = CanPullLevers(object->character_id);
    object->flags480 &= ~0x10000;
    object->mask3c0 = 0;
    if (FreePlay != 0 && (object->flags1f8 & 0x400) == 0) {
        object->mask3c0 = CharacterMaskAll;
    } else if (Unk_ad784c != NULL) {
        if (object->suit != NULL) {
            type = Unk_ad784c(object->suit->name);
        } else {
            type = Unk_ad784c(object->character->file);
        }
        if (type != 0xff) {
            if (type < 64) {
                object->mask3c0 = (u64)1 << type;
            } else {
                object->mask3c0 = CharacterMaskAll;
            }
        }
    }
    object->run_speed_override = 1000000000.0f;
    object->walk_speed_override = 1000000000.0f;
    object->creature_set = 0;
    object->flags1370 |= 8;
    if (g_unk00935184 == 0 && (object->character->model_flags & 0x80) != 0) {
        object->flags1370 |= 0x10;
    } else {
        object->flags1370 &= ~0x10;
    }
    object->u13a0 = 0;
    object->flags1370 = (object->flags1370 & 0x97fff0bf) | 0x20;
    object->flags137c &= ~0x40;
    object->hover_height_override = 1000000000.0f;
    object->flags1374 &= 0x1fff9b00;
    object->scale_override = 1000000000.0f;
    object->flags1378 &= 0x31f7d2b9;
    object->flags137c &= ~5;
    if ((object->flags1f8 & 0x400) != 0) {
        object->flags1378 &= ~0x40000;
    } else {
        object->flags1378 |= 0x40000;
    }
    object->shadow_joint_mask = 0;
    object->move_range = DEFAULT_MOVE_RANGE;
    object->flags480 &= ~0x10000000;
    if (object->move_range > 0.0f) {
        object->flags480 = (object->flags480 & ~0x8000000) | 0x4000000;
    } else {
        object->flags480 &= ~0xc000000;
    }
    object->current_speed_mul = 1.0f;
    object->flags1378 &= 0xfe5fffff;
    object->flags1370 &= 0xffcfffff;
    if ((object->character->model_flags & 0x8000000) != 0) {
        object->flags1370 |= 0x400000;
    } else {
        object->flags1370 &= ~0x400000;
    }
    object->flags9d5 &= ~2;
    object->f1344 = 0.0f;
    object->flags480 &= 0xffffafff;
    object->nearest_metric = 1000000000.0f;
    object->opponent_metric = 1000000000.0f;
    object->flags137c &= 0xffcfffff;
    object->alert_target_timer = 0.0f;
    object->f134c = 0.0f;
    object->flags1374 &= ~0x4000000;
    object->u1340 = 0;
    object->alert_target = 0;
    object->nearest_opponent = 0;
    object->pending_opponent = 0;
    object->opponent = 0;
    object->mask270 = 0;
    object->mask1330 = 0;
    object->last_attacker = 0;
    object->u154c = 0;
    object->mask1338 = 0;
    object->flags1370 &= 0xeb7fdff8;
    memset(object->joint_animation, 0, sizeof(object->joint_animation));
    object->b1521 = 0;
    object->u1470 = 0;
    object->u384 = 0;
    object->u264 = 0;
    object->mask268 = 0;
    if ((object->character->model_flags & 0x4000) != 0 && (object->player_index == -1 || object->rider != NULL)) {
        object->flags1fc |= 2;
    } else {
        object->flags1fc &= ~2;
    }
    if ((object->character->game_character->flagsf0 & 0x2000) != 0) {
        object->flags1378 |= 1;
    } else {
        object->flags1378 &= ~1;
    }
    object->flags1fc &= 0xffe7f7ff;
    object->flags1378 &= ~8;
    object->anim_speed_mul = 1.0f;
    object->flags137c &= 0xffffefe7;
    object->flags1374 &= 0xeeffffff;
    object->f14d0 = 0.0f;
    object->flags137c &= 0xfff91fff;
    object->u1390 = 0;
    object->u1394 = 0;
    object->u1558 = 0;
    object->b1527 = 0;
    object->u1570 = 0;
    object->u136c = 0;
    object->safe_platform_id = -1;
    ResetPlayerAI(object_);
}

nuvec_s *Player_StartPos(GameObject_s *object);
void ResetPlayerMoves(GameObject_s *object);
extern nuvec_s plr_lastpos;
void GetTopBot(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
void FUN_00613220(void *position, void *lighting, void *rtl);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 anim);
extern i32 Door_NextSock;
extern i32 complexsockposition_forcesock;
extern i32 movegamecamera_forcesock;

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

void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);
void ComplexSockAngles(SOCKROT *angles);
extern PLAYERSTARTENTRY PlayerStart[8];
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void CurrentStart(GameObject_s *object, i32 a, i32 b);
void InitSurfaceInfo(GameObject_s *obj);
f32 FUN_004b8490(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void FUN_00484090(GameObject_s *object);
void FUN_0040e910(GameObject_s *object);
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room, i16 room, nugscn_s *scene);
extern u32 ResetBits;
void SetHitPoints(GameObject_s *object, i32 hp);
i32 GetMaxHitPoints(GameObject_s *object);

typedef struct PLAYERPROGRESS_s { // size 0x14
    i32 coins;                    // 0x00
    u16 helmet;                   // 0x04
    u8 active;                    // 0x06
    u8 weapon_out;                // 0x07
    u8 hitpoints;                 // 0x08
    u8 saved_hitpoints;           // 0x09
    u8 jump_variant;              // 0x0a
    u8 pad0b;
    f32 powerup_time;  // 0x0c
    i32 attract_count; // 0x10
} PLAYERPROGRESS;

extern PLAYERPROGRESS PlayerProgress[8];
i32 FUN_00597ba0(GameObject_s *obj_, SOCKSYS_s *system, i32 level_index);
f32 FUN_004b9fd0(GameObject_s *object, f32 a);
f32 FUN_0041a260(i32 angle);

extern u8 g_unk00933dc4;

// from lb1 legogame/unk_0041d1c0.cpp
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface) {
    GameObject_s *object_ = (GameObject_s *)object;
    i32 restore_hitpoints;
    i32 player_index;
    f32 surface_y;
    u16 facing;
    if (object == NULL) {
        return;
    }
    restore_hitpoints = OF(i8, object, 0x24c) != -1 && OF(u8, object, 0x9c5) == 0x2b;
    if (reset_moves != 0) {
        if (position == NULL) {
            position = (nuvec_s *)Player_StartPos((GameObject_s *)object);
        }
        if (position != NULL) {
            OF(nuvec_s, object, 0x5c) = *position;
        }
        if (OF(i8, object, 0x24c) != -1) {
            OF(u32, object, 0x1378) |= 0x80;
        }
        ResetPlayerMoves(object_);
        OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
        OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
        plr_lastpos = OF(nuvec_s, object, 0x80);
        OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
        OF(nuvec_s, object, 0x1258) = v000;
        OF(nuvec_s, object, 0x68) = OF(nuvec_s, object, 0x1258);
        GetTopBot((GameObject_s *)object);
        GameObjectDimensions((GameObject_s *)object);
        OF(u32, object, 0x1288) &= ~0x10000000u;
        OF(u8, object, 0x151d) = 0;
        OF(u8, object, 0x258) = 0;
        GameObjectOrigin((GameObject_s *)object);
        ResetRumble((RUMBLE_PACKET_RESOURCE *)(OF(char *, object, 0x1114) + 0x40));
        FUN_00613220(object + 0x5c, object + 0x530, WORLD->rtl_set);
        ResetMiniAnimPacket((MINIANIMPACKET_s *)(object + 0x9e0), -1);
        OF(i8, object, 0x871) = -1;
        OF(i16, object, 0x872) = -1;
        if (WORLD->sock_sys != NULL) {
            if (Door_NextSock != -1 && WORLD->sock_sys->socks[Door_NextSock].valid != 0) {
                complexsockposition_forcesock = Door_NextSock;
                movegamecamera_forcesock = Door_NextSock;
            }
            ComplexSockPosition(WORLD->sock_sys, (nuvec_s *)(object + 0x5c), OF(i8, object, 0x871), OF(i16, object, 0x872),
                                (SOCKPOSITION_s *)(object + 0x870));
            ComplexSockAngles((SOCKROT_s *)(object + 0x9dc));
        }
        if (OF(i8, object, 0x24c) >= 0 && OF(i8, object, 0x24c) < 8) {
            player_index = OF(i8, object, 0x24c);
        } else {
            player_index = OF(u8, object, 0x259);
        }
        OF(u16, object, 0x244) = 0;
        facing = PlayerStart[player_index].angle;
        OF(u16, object, 0x5a) = facing;
        OF(u16, object, 0x58) = facing;
        OF(u16, object, 0x246) = facing;
        OF(u16, object, 0x248) = 0;
        NuVecSinCosScale(&OF(f32, object, 0x13c8), 1.0f, facing);
        OF(f32, object, 0x10c0) = 1.0f;
        OF(f32, object, 0x10c4) = 0.0f;
        CurrentStart(object_, 0, 1);
        OF(u32, object, 0x1288) &= ~0x10000000u;
        OF(u32, object, 0x1374) &= 0xf7efffff;
        OF(u8, object, 0x254) = 1;
        OF(u8, object, 0x151d) = 0;
        OF(u8, object, 0x258) = 0;
        OF(u8, object, 0x151c) = 0;
        InitSurfaceInfo(object_);
        surface_y = FUN_004b8490(object_);
        if (snap_to_surface != 0 && (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) == 0) {
            SetObjOnSurface((GameObject_s *)object, 0);
        } else if ((f64)surface_y != 2000000.0) {
            OF(f32, object, 0x60) = surface_y;
            OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
            OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
            plr_lastpos = OF(nuvec_s, object, 0x80);
            OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
        }
        FUN_00484090(object_);
        FUN_0040e910(object_);
        PortalGameObject(object_, 1, 1, -1, WORLD->scn140);
        if ((ResetBits & 2) != 0 || OF(u8, object, 0x257) != 0 || restore_hitpoints != 0) {
            OF(u8, object, 0x1523) = g_unk00933dc4;
            if (OF(i8, object, 0x1523) > OF(u8, object, 0x1522)) {
                OF(u8, object, 0x1523) = OF(u8, object, 0x1522);
            }
            OF(u8, object, 0x129e) = 4;
        }
        if ((ResetBits & 8) != 0) {
            player_index = OF(i8, object, 0x24c);
            if (PlayerProgress[player_index].jump_variant != 0) {
                OF(u8, object, 0x1298) = 1;
            }
            OF(u8, object, 0x129e) = PlayerProgress[player_index].saved_hitpoints;
        }
        ResetPlayerAI((GameObject_s *)object);
        OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
        OF(nuvec_s, object, 0x1560) = OF(nuvec_s, object, 0x5c);
        if ((OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
            OF(u8, object, 0x12a1) = (u8)FUN_00597ba0(object_, WORLD->sock_sys, WORLD->level_idx);
            OF(f32, object, 0x1218) = FUN_004b9fd0(object_, 0.0f);
        } else {
            OF(f32, object, 0x1218) = 0.0f;
        }
        if (OF(f32, object, 0x1218) > 0.0f) {
            OF(f32, object, 0x68) = FUN_0041a260(OF(u16, object, 0x58)) * OF(f32, object, 0x1218);
            OF(f32, object, 0x70) = FUN_0041a260(OF(u16, object, 0x58) + 0x4000) * OF(f32, object, 0x1218);
        }
    } else {
        OF(f32, object, 0x1218) = 0.0f;
    }
    OF(u32, object, 0x1fc) &= 0xfffdfa83;
    OF(f32, object, 0x1490) = 1.0f;
    OF(u32, object, 0x1374) |= 0x200;
    OF(u32, object, 0x1288) |= 0x10000;
    OF(f32, object, 0x14a8) = 0.0f;
    OF(f32, object, 0x11f8) = 0.0f;
    OF(f32, object, 0x11e0) = 1.0f;
    OF(u8, object, 0x257) = 0;
    OF(f32, object, 0x218) = 2000000.0f;
    OF(u8, object, 0x255) = 0;
    OF(u32, object, 0x1f8) |= 0x100;
    OF(u32, object, 0x1f8) ^= 0x100;
    OF(u32, object, 0x137c) &= 0xffffefff;
    OF(i16, object, 0x152e) = -1;
    OF(f32, object, 0x120c) = 0.0f;
    OF(f32, object, 0x139c) = 0.0f;
    OF(f32, object, 0x10e0) = -1.0f;
    OF(f32, object, 0x1230) = 0.0f;
    OF(f32, object, 0xb6c) = 0.0f;
    OF(f32, object, 0x12b4) = 0.0f;
    OF(f32, object, 0x12b8) = 0.0f;
}

void Unk_InlineUser_00422bf0(f32 *dst) {
    Unk_00422bf0(dst);
}
struct GameObject_s;

typedef void (*PostAnimateFn)(char *);
