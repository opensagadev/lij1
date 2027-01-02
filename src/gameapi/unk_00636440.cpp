// gameapi/unk_00636440.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00939d34 = 0.04f;
i32 g_unk00939d38 = 15;
f32 g_unk00939d44 = 0.75f;
f32 g_unk00939d48 = 1.2f;
f32 g_unk00939d4c = 1.5f;
f32 g_unk00939d50 = 3.0f;

struct GCData00631be0 {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c;
    u8 padf4[0x100 - 0xf4];
    u32 flags14c;
    u8 pad104[0x164 - 0x104];
    u16 sfx;
    u8 pad166[0x1ee - 0x166];
};

struct Unk636440Inner {
    char pad0[0x20];
    f32 f20, f24, f28, f2c;
};

struct Unk636440Mid {
    char pad0[0x24];
    Unk636440Inner *inner;
};

struct Unk636440Obj {
    char pad0[0x54];
    Unk636440Mid *mid;
    char pad58[0x19c - 0x58];
    f32 pos[3];
    char pad1a8[0x246 - 0x1a8];
    u16 rot;
};

#include "lb1/nu2api/numath/nuvec_api.h"

void Unk636440(Unk636440Obj *obj, f32 *m, nuvec_s *out) {
    f32 local[12];
    i32 i;
    if (m == 0) {
        m = local;
    }
    m[0] = -obj->mid->inner->f20;
    m[1] = 0.0f;
    m[2] = obj->mid->inner->f24;
    m[3] = obj->mid->inner->f20;
    m[4] = 0.0f;
    m[5] = obj->mid->inner->f24;
    m[6] = obj->mid->inner->f28;
    m[7] = 0.0f;
    m[8] = obj->mid->inner->f2c;
    m[9] = -obj->mid->inner->f28;
    m[10] = 0.0f;
    m[11] = obj->mid->inner->f2c;
    if (out != 0) {
        for (i = 0; i < 4; i++) {
            NuVecRotateY(&out[i], &((nuvec_s *)m)[i], obj->rot);
            NuVecAdd(&out[i], &out[i], (nuvec_s *)obj->pos);
        }
    }
}

struct Unk00636900Obj {
    char pad0[0x16];
    u8 b16;
};

struct Area00631610 {
    char pad0[0x7c];
    u32 flags;
};

struct WORLDINFO_s {
    char pad0[0x12c];
    void *f12c;
    Area00631610 *area; // 0x130
};

extern WORLDINFO_s *WORLD;

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x50 - 0x8]; // 0x08
    struct CHARACTERMODEL_s *p50;
    struct CHARACTERDATA *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0x1dc - 0x8c];
    f32 radius;
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 movement_angle;
    u8 pad248[0x24c - 0x248];
    char b24c;
    i8 ground_flags;
    u8 pad24e[0x251 - 0x24e];
    i8 surface; // 0x251
    u8 pad252[0x254 - 0x252];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 pad258[0x97c - 0x258];
    f32 f97c;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    struct GameObject_s *force_target;
    u8 pad998[0x9ba - 0x998];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char character_context;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 context_flags; // 0x9cc
    u8 pad9d0[0x1114 - 0x9d0];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x1140 - 0x1118];
    void *p1140;
    u8 pad1144[0x11b0 - 0x1144];
    f32 delayed_turn_timer;
    u8 pad11b4[0x11e8 - 0x11b4];
    f32 f11e8;
    u8 pad11ec[0x128c - 0x11ec];
    u32 flags1310; // 0x128c
    u8 pad1290[0x1298 - 0x1290];
    u8 jump_variant_state;
    u8 pad1299[0x1370 - 0x1299];
    u32 flags1370;
    u8 pad1374[0x13c8 - 0x1374];
    nuvec_s facing_direction;
    u8 pad13d4[0x150c - 0x13d4];
    i16 character_id; // 0x150c
    u8 pad150e[0x15ac - 0x150e];
    i16 jump_animation;
    u8 pad15ae[0x15b0 - 0x15ae];
};

extern GameObject_s *Player[8];

// from lb1 gameapi/unk_00631020.cpp
i32 FUN_00636900(Unk00636900Obj *obj) {
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    if (obj->b16 != 0) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        if (((GameObject_s *)Player[i]) != 0 && (((u8 *)Player[i])[0x128f] & 1)) {
            return 1;
        }
    }
    return 0;
}
struct nupad_s;

struct Unk631120Cls {
    u8 pad0[0x100 - 0x0];
    u32 flags14c; // 8 = rides, 0x2000/0x4000 = vehicle kinds
};

struct Unklb1x_631_120Mid {
    char pad0[0x24];
    Unk631120Cls *cls;
};

struct Unk631120Anim {
    char pad0[4];
    u8 flags4; // 2 = looping/none
};

struct Unk631120Anims {
    char pad0[8];
    Unk631120Anim **anims; // 0x08
    i32 *loaded;           // 0x0c
};

struct Unk631120C {
    char pad0[0xe4];
    i32 fe4;
};

struct Unk631120B {
    char pad0[4];
    Unk631120C *c; // 0x04
    char pad8[0x6c - 8];
    f32 f6c;
};

struct Unk631120A {
    char pad0[4];
    Unk631120B *b; // 0x04
};

struct Unk631120Ctl {
    nupad_s *pad; // 0x00
    char pad4[4];
    u32 f8;
};

struct Unklb1x_631_120Obj {
    char pad0[8];
    u8 packet[1]; // 0x08
    char pad9[0x50 - 9];
    Unk631120Anims *anims;   // 0x50
    Unklb1x_631_120Mid *mid; // 0x54
    char pad58[0x6c - 0x58];
    f32 f6c; // 0x6c
    char pad70[0x80 - 0x70];
    nuvec_s pos; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 f1fc; // 0x1fc, 0x80 = player controlled
    char pad200[0x24c - 0x200];
    u8 b24c; // 0x24c
    u8 b24d; // 0x24d
    char pad24e[0x251 - 0x24e];
    i8 b251; // 0x251, climb type index
    char pad252[0x988 - 0x252];
    f32 f988; // 0x988
    f32 f98c; // 0x98c
    char pad990[4];
    f32 f994; // 0x994
    f32 f998; // 0x998
    char pad99c[0x9d0 - 0x99c];
    i16 anim; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 kind; // 0x9db
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4; // 0x9e4, 0x40 = entered, 0x200 = rumble hold
    char pad9e8[0x112c - 0x9e8];
    Unk631120Ctl *ctl; // 0x112c
    char pad1130[0x1228 - 0x1130];
    f32 f1228; // 0x1228
    char pad122c[0x1310 - 0x122c];
    u32 f1310;
    char pad1314[0x157c - 0x1314];
    Unk631120A *a; // 0x157c
    char pad1580[0x15b0 - 0x1580];
    i16 f15b0; // 0x15b0
};

struct Unk631120ClimbType {
    u32 flags;
    char pad[24];
};

#define UNKlb1x_631_120_CLIMB_200(o) ((o)->b251 >= 0 && (o)->b251 < 0x20 && (ClimbTypes[(o)->b251].flags & 0x200))

struct Unklb1x00631610Obj {
    char pad0[0x16];
    u8 b16;
};

struct Unklb1x_631_670Rec {
    char pad0[0xbc];
    f32 fbc;
    char pad0c0[0x13c - 0xc0];
    u32 f13c;
    char pad140[0x14c - 0x140];
    u32 f14c;
};

struct Unklb1x_631_670Mid {
    char pad0[0x24];
    Unklb1x_631_670Rec *inner;
};

struct Unklb1x_631_670Tab {
    char pad0[0xc];
    i32 *slots;
};

struct Unklb1x_631_670Obj {
    char pad0[0x50];
    Unklb1x_631_670Tab *tab;
    Unklb1x_631_670Mid *mid;
    u16 f58;
    u16 f5a;
    nuvec_s position;
    f32 f68;
    char pad6c[0x70 - 0x6c];
    f32 f70;
    char pad74[0x80 - 0x74];
    nuvec_s pos;
    char pad8c[0x1dc - 0x8c];
    f32 radius;
    char pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    char pad200[0x246 - 0x200];
    u16 f246;
    char pad248[0x24c - 0x248];
    i8 b24c;
    u8 b24d;
    char pad24e[0x254 - 0x24e];
    u8 b254;
    char pad255[0x257 - 0x255];
    u8 dead;
    char pad258[0x98c - 0x258];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9a8 - 0x99c];
    Unklb1x_631_670Obj *f9a8;
    char pad9ac[0x9d0 - 0x9ac];
    i16 f9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x112c - 0x9dc];
    nupad_s **pads;
    char pad1130[0x11e4 - 0x1130];
    f32 f11e4;
    char pad11e8[0x131c - 0x11e8];
    u8 b131c;
    char pad131d[0x140c - 0x131d];
    u32 f140c;
    char pad1410[0x1464 - 0x1410];
    f32 f1464;
    char pad1468[4];
    f32 f146c;
    char pad1470[0x1640 - 0x1470];
    i16 anim;
    char pad1642[0x1648 - 0x1642];
};
struct nuvec_s;

typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;

struct Unklb1x_631_c30Obj {
    char pad0[0x9d9];
    u8 b9d9;
    char pad9da;
    signed char b9db;
};

struct Animlb1x_631_c70 {
    u8 n;
    char pad1[0x13];
    i32 a[5];
    i32 b[16];
};

struct Objlb1x_631_c70 {
    char pad0[0x58];
    u16 f58;
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
    char pad248[0x114c - 0x248];
    Animlb1x_631_c70 *anim;
    char pad1150[0x1254 - 0x1150];
    f32 f1254;
    char plb1x_ad1_258[0x1304 - 0x1258];
    u16 f1304;
    u16 f1306;
    u16 f1308;
    char pad130a[6];
    u32 flags;
};

struct GAMECHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1c4 - 0x1a5];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};
struct CHARACTERDATA;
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

extern i32 g_unk00933c2c;
extern i32 g_unk00933c08;
extern i32 g_unk00933d08;
extern i32 g_unk00933c74;
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 mode);
struct FRAME_PAD;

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

void FUN_0043a0b0(GameObject_s *o, int a, f32 f);
i32 KillPlayer(GameObject_s *o, i32 a, i32 b, nuvec_s *c);
extern i16 g_unk00934bbc;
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

extern "C" i16 LEGOACT_FALL;
void Player_ClearContext(GameObject_s *o, i32 mode);
void Player_ResetContexts(GameObject_s *o);
i32 qrand(void);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
void PlayHurtSfx(GameObject_s *o);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

// from lb1 gameapi/unk_00630ff0.cpp
i32 FUN_00636950(GameObject_s *a, GameObject_s *b) {
    GAMECHARACTERDATA_s *rec;
    u32 fl = a->flags1fc;
    if ((fl & 0x80) && (b->flags1fc & 0x80) == 0 && (b->flags1370 & 0x20000000) == 0 &&
        (g_unk00933c08 == -1 || b->character_context != g_unk00933c08) && (g_unk00933d08 == -1 || b->character_context != g_unk00933d08) &&
        (g_unk00933c74 == -1 || b->character_context != g_unk00933c74)) {
        CHARACTERDATA *mid = b->p54;
        rec = mid->game_character;
        if ((rec->flags13c & 0x40) == 0 && (rec->hover_height == 0.0f || b->jump_variant_state != 1) && (fl & 4) == 0 &&
            b->ground_flags != 0) {
            if (b->p54->game_character->flags148 & 0x10000000) {
                NewBuzzFrames((nupad_s *)a->p1114->bound_pad, 1, 0);
                if (b->b254 != 0) {
                    FUN_0043a0b0(b, 1, 0.0f);
                }
                KillPlayer(b, 2, 1, 0);
            } else {
                if ((g_unk00934bbc != -1 && b->p50->animations[g_unk00934bbc] != 0) ||
                    (LEGOACT_FALL != -1 && b->p50->animations[LEGOACT_FALL] != 0)) {
                    nuvec_s d;
                    u16 ang;
                    Player_ClearContext(b, 0);
                    Player_ResetContexts(b);
                    b->character_context = (i8)g_unk00933d08;
                    if (g_unk00934bbc == -1 || b->p50->animations[g_unk00934bbc] == 0) {
                        b->context_animation = LEGOACT_FALL;
                    } else {
                        b->context_animation = g_unk00934bbc;
                    }
                    b->velocity.x = b->velocity.x * 0.5;
                    b->velocity.z = 0.5 * b->velocity.z;
                    b->context_timer = 0.0f;
                    b->context_duration = (f32)qrand() * 1.5259021893143654e-05 + 1.0;
                    if (b->b24c == -1) {
                        b->context_duration = (f32)qrand() * 1.5259021893143654e-05 + b->context_duration;
                    }
                    NuVecSub(&d, &b->collision_position, &a->collision_position);
                    ang = NuAtan2D(d.x, d.z);
                    if (b->facing_direction.x * d.x + b->facing_direction.z * d.z < 0.0) {
                        ang += 0x8000;
                        b->context_phase = 1;
                    } else {
                        b->context_phase = 0;
                    }
                    i32 yaw = (u16)ang;
                    if (g_unk00934bbc == -1 || b->context_animation != g_unk00934bbc) {
                        b->movement_angle = yaw;
                        b->facing_angle = yaw;
                        b->movement_facing_angle = yaw;
                    }
                    b->delayed_turn_timer = 0.0f;
                    NewBuzzFrames((nupad_s *)a->p1114->bound_pad, 1, 0);
                    PlayHurtSfx(b);
                    NewBuzz((nupad_s *)b->p1114->bound_pad, 0.1f, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct ANIMPACKET_s;

struct CHARACTERANIM_s {
    char *name; // 0x00
    u8 b4;      // 0x04, 2 = looping
    u8 pad5[0x28 - 0x5];
};

extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void NewRumble(nupad_s *pad, f32 intensity, i32 mode);
i32 ObjLandReady(GameObject_s *obj);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 a, i32 b);
void Hint_SetComplete(i32 id);
extern f32 FRAMETIME;
extern i32 g_unk00933d00;
extern u32 g_unk0093312c;
extern u32 g_unk00933130;
extern i16 g_unk00934bac;
extern i16 g_unk0093499c;
extern i32 g_unk00936980;

struct TERRSURFACE_s {
    u32 f0;    // 0x00
    u32 flags; // 0x04
    u8 pad8[0x1c - 0x8];
};

extern TERRSURFACE_s TerSurface[32];

#define ON_SURFACE(obj, mask) ((obj)->surface >= 0 && (obj)->surface < 0x20 && (TerSurface[(obj)->surface].flags & (mask)))

// from lb1 gameapi/unk_00630ff0.cpp
void FUN_00636520(GameObject_s *obj) {
    i32 kind;
    if (g_unk00933d00 == -1) {
        return;
    }
    if (obj->character_context == g_unk00933d00) {
        if (obj->p50->animations[obj->context_animation] != 0 &&
            AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->context_animation, 1, 0) == 0) {
            return;
        }
        if (!(obj->context_flags & 0x200) && ON_SURFACE(obj, 0x200)) {
            NewRumble(obj->p1114->pad, 0.3f, 0);
            obj->f97c = g_unk00939d4c;
            obj->context_flags |= 0x200;
        }
        if ((obj->context_flags & 0x200) && !(obj->context_flags & 0x40) && !ON_SURFACE(obj, 0x200)) {
            obj->velocity.y = g_unk00939d50;
            obj->context_flags |= 0x40;
            NewRumble(obj->p1114->pad, 0.5f, 0);
        }
        obj->context_timer += FRAMETIME;
        if (obj->context_flags & 0x40) {
            if ((obj->ground_flags & 2) && !ON_SURFACE(obj, 0x200)) {
                obj->character_context = -1;
            }
            return;
        }
        if (obj->context_duration <= obj->context_timer) {
            obj->character_context = -1;
            NewBuzzFrames(obj->p1114->pad, 2, 0);
            return;
        }
        f32 rate = obj->f97c == g_unk00939d4c ? 6.0f : 4.0f;
        if (ParticlesPerSecond(rate, FRAMETIME) > 0) {
            NewBuzzFrames(obj->p1114->pad, 1, 0);
        }
        return;
    }
    if (obj->ground_flags == 0 || ObjLandReady(obj) == 0 || obj->p1140 == NULL || !(obj->p54->game_character->flags148 & 0x8000000)) {
        return;
    }
    if (obj->flags1fc & 0x80) {
        obj->flags1310 |= 0x1000000;
    }
    if (ON_SURFACE(obj, 0x200)) {
        kind = 2;
    } else {
        if (!(obj->p1114->buttons_pressed & (g_unk00933130 | g_unk0093312c))) {
            return;
        }
        kind = 1;
    }
    obj->character_context = (i8)g_unk00933d00;
    if (g_unk00934bac != -1 && obj->p50->animations[g_unk00934bac] != 0) {
        obj->context_animation = g_unk00934bac;
    } else {
        obj->context_animation = g_unk0093499c;
    }
    if (obj->p50->animations[obj->context_animation] != 0 && !(obj->p50->animation_configs[obj->context_animation]->b4 & 2)) {
        obj->context_duration = AnimDuration(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
    } else {
        obj->context_duration = g_unk00939d44;
    }
    obj->context_flags &= ~0x40;
    obj->context_timer = 0.0f;
    obj->f11e8 = 1.0f;
    GameAudio_PlaySfx(0x89, &obj->collision_position, 0, 0);
    NewRumble(obj->p1114->pad, 0.4f, 0);
    if (kind == 2) {
        obj->f97c = g_unk00939d4c;
        obj->context_flags |= 0x200;
    } else {
        obj->f97c = g_unk00939d48;
        obj->context_flags &= ~0x200;
    }
    if ((obj->flags1fc & 0x80) && g_unk00936980 != -1) {
        Hint_SetComplete(g_unk00936980);
    }
}

extern "C" GameObject_s *Obj;
extern "C" i32 HIGHGAMEOBJECT;

struct CONTEXTINFO_s {
    char *name; // 0x00
    u32 f4;
    u64 flags; // 0x08
};

extern CONTEXTINFO_s *CInfo;
void FUN_005b5f40(GameObject_s *obj, i32 a, i32 b);

// from lb1 gameapi/unk_00630ff0.cpp
void FUN_00636c20(GameObject_s *object) {
    GameObject_s *nearest = NULL;
    if (object->character_context != g_unk00933d08) {
        return;
    }
    f32 nearest_distance = 1000000000.0f;
    GameObject_s *candidate = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if ((candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x1000) == 0 || candidate->b257 != 0 ||
            (candidate->p54->game_character->flags13c & 0x1000) == 0 || (CInfo[candidate->character_context].flags & 0x8000) != 0) {
            continue;
        }
        f32 radius = object->radius + candidate->radius + (f64)0.1f;
        f32 distance = NuVecDistSqr(&object->collision_position, &candidate->collision_position, NULL);
        if (distance < radius * radius && (object->flags1fc & 0x80) == 0) {
            object->context_timer = 0.0f;
            return;
        }
        if (distance < nearest_distance && candidate != object) {
            nearest_distance = distance;
            nearest = candidate;
        }
    }
    object->context_timer += FRAMETIME;
    if (object->context_duration <= object->context_timer) {
        object->character_context = -1;
        if (object->p50->animations[object->jump_animation] != 0) {
            FUN_005b5f40(object, 0, -1);
            if (nearest != NULL && (object->flags1fc & 0x80) != 0) {
                nuvec_s direction;
                NuVecSub(&direction, &object->position, &nearest->position);
                direction.y = 0.0f;
                NuVecNorm(&direction, &direction);
                NuVecScale(&direction, &direction, 12.0f);
                NuVecAdd(&object->velocity, &object->velocity, &direction);
            }
        }
    } else {
        NewRumble(object->p1114->pad, qrand() * 1.5259021893143654e-05 * (f64)0.4f, 0);
    }
}
