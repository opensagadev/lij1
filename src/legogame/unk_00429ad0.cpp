// legogame/unk_00429ad0.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameapi_types.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct AISYS_s;

struct Unk0042Area {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct Unk0042World {
    u8 pad0[0x12c - 0x0];
    void *level;       // 0x12c
    Unk0042Area *area; // 0x130
    u8 pad134[0x138 - 0x134];
    void *debris; // 0x138
    u8 pad13c[0x2ac4 - 0x13c];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x2bc4 - 0x2ac8];
    AISYS_s *ai_sys; // 0x2bc4
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
#define WORLD ((Unk0042World *)WORLD)

struct Unklb1x_42d_220Torpedo {
    u8 count;
};

struct Unklb1x_42d_220Score {
    i32 coins;
    i32 pad4;
    u16 last_coin; // 8
    char padA[0x10 - 0xa];
};

struct Unklb1x_42d_220Obj {
    char pad0[0x230];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    char pad240[0x24c - 0x240];
    i8 player_index; // 0x24c
    char pad24d[0x259 - 0x24d];
    u8 object_id; // 0x259
    char pad25a[0x270 - 0x25a];
    i32 awareness;      // 0x270
    i32 seen_opponents; // 0x274
    char pad278[0x364 - 0x278];
    void *nearest_opponent; // 0x364
    char pad368[4];
    void *pending_nearest_opponent; // 0x36c
    f32 pending_nearest_metric;     // 0x370
    void *opponent;                 // 0x374
    char pad378[4];
    void *pending_opponent;      // 0x37c
    f32 pending_opponent_metric; // 0x380
    char pad384[0x420 - 0x384];
    f32 antinode_timer; // 0x420
    char pad424[0x480 - 0x424];
    u32 ai_flags; // 0x480
    char pad484[0xb88 - 0x484];
    Unklb1x_42d_220Score *score; // 0xb88
    void *fb8c;
    char padb90[4];
    void *fb94;
    char padb98[0x1130 - 0xb98];
    void *batarang; // 0x1130
    char pad1134[0x1144 - 0x1134];
    i32 suit;                        // 0x1144
    void *sock_pos;                  // 0x1148
    Unklb1x_42d_220Torpedo *torpedo; // 0x114c
    char pad1150[0x1278 - 0x1150];
    f32 powerup_time; // 0x1278
    char plb1x_ad1_27c[0x130c - 0x127c];
    u32 : 19;
    u32 weapon_out : 1; // 0x130c bit 19
    u32 : 12;
    char pad1310[0x134c - 0x1310];
    char *items; // 0x134c
    char pad1350[0x13c8 - 0x1350];
    void *ai_opponent;   // 0x13c8
    void *last_attacker; // 0x13cc
    void *f13d0;
    void *f13d4;
    void *f13d8;
    f32 alert_timer; // 0x13dc
    char pad13e0[4];
    f32 timer_13e4; // 0x13e4
    char pad13e8[0x140c - 0x13e8];
    u32 portal_flags; // 0x140c
    char pad1410[4];
    u32 flags1414;
    char pad1418[0x1574 - 0x1418];
    i32 attract_count; // 0x1574
    char pad1578[0x1580 - 0x1578];
    u32 flags1580;
    char pad1584[0x15ac - 0x1584];
    u16 helmet; // 0x15ac
    char pad15ae[0x15b0 - 0x15ae];
    i16 id; // 0x15b0
    char pad15b2[0x15c6 - 0x15b2];
    i8 max_hitpoints; // 0x15c6
    u8 hitpoints;     // 0x15c7
    char pad15c8[0x15e8 - 0x15c8];
    void *f15e8;
    void *f15ec;
};

extern "C" void *memset(void *dst, int c, unsigned int n);
struct Unk429e20;
extern "C" Unk429e20 *Player[8];
#define PLAYER(i) (((Unklb1x_42d_220Obj **)Player)[i])

struct Unk42de40Flags {
    int pad0;
    unsigned int flags;
};

struct Unk429e20 {
    char pad0[0x54];
    Unk42de40Flags *fl;
    char pad58[4];
    nuvec_s pos;
    f32 f68;
    f32 f6c;
    char pad70[0x24d - 0x70];
    char f24d;
    char pad24e[0x98c - 0x24e];
    f32 timer;
    char pad990[8];
    f32 limit;
    char pad99c[0x9db - 0x99c];
    unsigned char type;
};

struct Unk42def0Fl {
    char pad0[0xbc];
    f32 f_bc;
};

struct Unklb1x_42d_ef0Mid {
    char pad0[0x24];
    Unk42def0Fl *p24;
};

struct Unk42def0A {
    char pad0[0x1fc];
    u32 f1fc;
};

// from saga-pc legogame/dropinout.cpp
i32 GetNumLocalPlayers(void) {
    i32 count = 0;
    if (Player[0] != 0 && (((Unk42def0A *)Player[0])->f1fc & 0x80)) {
        count = 1;
    }
    if (Player[1] != 0 && (((Unk42def0A *)Player[1])->f1fc & 0x80)) {
        count++;
    }
    return count < 0 ? 0 : count;
}

struct Unk0042Char24 {
    u8 gap0[0x58 - 0x0];
    f32 run_speed;
};

struct Unk0042Char {
    char pad0[0x24];
    Unk0042Char24 *game; // 0x24
};

struct Unk0042Obj {
    u8 pad0[0x54 - 0x0];
    Unk0042Char *character;
    u16 f58;
    u16 f5a;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position;
    u8 pad1c0[0x1cc - 0x1c0];
    nuvec_s respawn_position;
    f32 respawn_timer;
    u8 pad1dc[0x1e0 - 0x1dc];
    f32 radius;
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 angle;
    u8 pad248[0x254 - 0x248];
    u8 draw_result;
    u8 pad255[0x334 - 0x255];
    i32 area334;
    i32 locator338;
    u8 pad33c[0x344 - 0x33c];
    u8 area;
    u8 pad345[0x3c8 - 0x345];
    u8 creature_index;
    u8 pad3c9[0x444 - 0x3c9];
    i32 creature_set;
    u8 pad448[0x9c5 - 0x448];
    i8 context;
    u8 pad9c6[0x9d5 - 0x9c6];
    u8 tag_flags;
    u8 pad9d6[0x1140 - 0x9d6];
    void *takeover;
    u8 pad1144[0x1274 - 0x1144];
    nuvec_s reset_velocity;
    u8 pad1280[0x1568 - 0x1280];
    u32 flags1580;
    u8 pad156c[0x1598 - 0x156c];
    u16 f1598;
    u8 pad159a[0x15f0 - 0x159a];
    nuvec_s ai_update_position;
};

extern i32 FreePlay;
extern i32 g_unk00909754;
extern i32 VehicleArea;
extern i32 g_unk00ab0938;
extern i32 Arcade;
extern i32 g_unk00909758;
extern CHARCONTEXTINFO_s *CInfo;
extern GameObject_s *player;
i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void ResetPlayerMoves(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void GameObjectOrigin(GameObject_s *object);
i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern i32 g_unk00966620;

extern void *g_unk009c38dc;

// from lb1 legogame/unk_0042dc90.cpp
i32 FUN_00429b20(Unk0042Obj *object) {
    if (WORLD != NULL && WORLD->level == g_unk009c38dc) {
        return 0;
    }
    if (FreePlay != 0 && g_unk00909754 >= 2 && VehicleArea == 0 && (Arcade != 0 || g_unk00909758 != 0) && object->takeover == 0 &&
        (((CHARCONTEXTINFO *)CInfo)[object->context].flags & 0x8000) == 0 && object->context != 0x2b && object->draw_result == 0 &&
        (object->tag_flags & 2) == 0) {
        nuvec_s position = ((Unk0042Obj *)player)->last_safe_position;
        if (position.x == ((Unk0042Obj *)player)->position.x && position.y == ((Unk0042Obj *)player)->position.y &&
            position.z == ((Unk0042Obj *)player)->position.z) {
            position.z = (f32)((f64)position.z + (f64)0.01f);
        }
        if (NuCameraClipTestSphere(&position, object->radius, &numtx_identity) == 0) {
            ResetPlayerMoves((GameObject_s *)object);
            Player_ClearContext((GameObject_s *)object, 1);
            Player_ResetContexts((GameObject_s *)object);
            object->start_position = position;
            object->position = position;
            object->velocity = v000;
            object->angle = ((Unk0042Obj *)player)->angle;
            ResetPlayerMoves((GameObject_s *)object);
            object->respawn_timer = 0.0f;
            InitSurfaceInfo((GameObject_s *)object);
            SetObjOnSurface((GameObject_s *)object, 1);
            GameObjectOrigin((GameObject_s *)object);
            AddGameDebris((struct APIDEBRISSYS_s *)WORLD->debris, 0x5f, &object->collision_position);
            return 1;
        }
    }
    return 0;
}

struct Unk42e480 {
    u8 pad0[0x980 - 0x0];
    f32 a;
    u8 pad984[0x988 - 0x984];
    f32 b;
    u8 pad98c[0x9c5 - 0x98c];
    char kind;
};

// from lb1 legogame/unk_0042dc90.cpp
f32 FUN_00429da0(Unk42e480 *o) {
    if (o->kind == 0x23) {
        return NuSinApprox((i32)(o->a / o->b * 16384.0));
    }
    if (o->kind == 0x24) {
        return NuCosApprox(-(i32)(o->a / o->b * -16384.0));
    }
    return 1.0f;
}

struct Unk42de40 {
    u8 pad0[0x54 - 0x0];
    Unk42de40Flags *fl;
    u8 pad58[0x5c - 0x58];
    nuvec_s pos;
    f32 f68;
    f32 f6c;
    u8 pad70[0x24d - 0x70];
    char f24d;
    u8 pad24e[0x980 - 0x24e];
    f32 timer;
    u8 pad984[0x988 - 0x984];
    f32 limit;
    u8 pad98c[0x9c5 - 0x98c];
    unsigned char type;
};

extern "C" f32 FRAMETIME;

// from lb1 legogame/unk_0042dc90.cpp
extern "C" void DropInOutCode(Unk42de40 *o) {
    if (o->type == 0x23 || o->type == 0x24) {
        o->timer = o->timer + FRAMETIME;
        if (o->timer >= o->limit) {
            if (o->type == 0x24) {
                Unk42de40 *p = (Unk42de40 *)Player[0];
                if (o == p) {
                    p = (Unk42de40 *)Player[1];
                }
                o->pos = p->pos;
            }
            o->type = 0xff;
            if (!(o->fl->flags & 0x2000)) {
                o->f6c = -0.1f;
                o->f24d = 0;
            }
        }
    }
}

struct CHARACTERDATA;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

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

// from lb1 batman/unk_0042dc90.cpp
void FUN_00429ed0(GameObject_s *o) {
    CHARACTERDATA *fl = (CHARACTERDATA *)o->p54;
    o->b9db = 0x23;
    if (fl->model_flags & 0x2000) {
        o->s9d0 = 1;
    } else {
        o->s9d0 = 5;
    }
    o->f98c = 0.0f;
    o->f998 = 0.5f;
}

i32 CurrentAnim(ANIMPACKET_s *packet);

// from lb1 legogame/unk_0042dc90.cpp
void FUN_00429f20(GameObject_s *o) {
    o->b9db = 0x24;
    i32 anim = CurrentAnim((ANIMPACKET_s *)o->anim_packet);
    o->f98c = 0.0f;
    o->f998 = 0.5f;
    o->s9d0 = (u16)anim;
}

struct Unk42f3a0Tab {
    char pad0[0x14];
    i32 v[1];
};

struct Unk42fe30Cfg {
    u8 pad0[0x180 - 0x0];
    signed char idxC;
    u8 pad181[0x190 - 0x181];
    signed char idxA;
    signed char idxB;
};

struct Unk42fe30Ref {
    char pad0[0x24];
    Unk42fe30Cfg *cfg;
};

struct Unk42fe30 {
    char pad0[0x50];
    Unk42f3a0Tab *tab;
    Unk42fe30Ref *ref;
    char pad58[0x80 - 0x58];
    char base[0x258 - 0x80];
    char enabled;
};

static f32 NuSinApprox_0042af10(i32 angle) {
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

// from lb1 batman/unk_0042f290.cpp
nuvec_s *FUN_0042b020(GameObject_s *o) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        NuSinApprox(0);
        NuCosApprox(0);
    }
    if (o->b258 != 0) {
        GAMECHARACTERDATA_s *c = ((struct CHARACTERDATA *)o->p54)->game_character;
        int a = c->weapon_shoot_locator[0];
        if (a == -1 || ((struct CHARACTERMODEL_s *)o->p50)->points_of_interest[a] == 0) {
            a = c->weapon_locator[0];
            if (a == -1 || ((struct CHARACTERMODEL_s *)o->p50)->points_of_interest[a] == 0) {
                return &o->v80;
            }
        }
        return (nuvec_s *)&(*(numtx_s(*)[20]) & o->locator_mtx)[a].m30;
    }
    return &o->v80;
}

struct Unk0042f410Obj;

struct Model_0042b090 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct CharacterData_0042b090 {
    i32 name_id;
    u32 model_flags; // 0x04
};

struct Object_0042b090 {
    u8 pad0[0x50];
    Model_0042b090 *model;        // 0x50
    CharacterData_0042b090 *data; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    i8 dead; // 0x257
    u8 pad258[0x9c5 - 0x258];
    i8 context; // 0x9c5
};

// from lb1 batman/unk_0042f290.cpp
i32 FUN_0042b090(Unk0042f410Obj *object_) {
    Object_0042b090 *object = (Object_0042b090 *)object_;
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->dead == 0 && (object->data->model_flags & 0x10)) {
        void **animations = object->model->animations;
        if (animations[0x41] != 0) {
            i8 context = object->context;
            if ((CInfo[context].flags & 0x8000) == 0) {
                if (object->data->model_flags & 0x20) {
                    if (animations[0x42] == 0 || animations[0x43] == 0 || animations[0x44] == 0) {
                        return 0;
                    }
                }
                if (context != 0x15 && context != 0x17 && context != 0x41 && context != 0x33 && context != 0x3b && context != 0x39) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

f32 Unk_InlineUser_0042af10(i32 angle) {
    return NuSinApprox_0042af10(angle);
}

// from lb1 legogame/unk_0042f290.cpp
char *FUN_0042ba10(Unk42fe30 *o) {
    if (o->enabled != 0) {
        Unk42fe30Cfg *c = o->ref->cfg;
        int a = c->idxA;
        if (a == -1 || o->tab->v[a] == 0) {
            a = c->idxB;
            if (a == -1 || o->tab->v[a] == 0) {
                a = c->idxC;
                if (a == -1 || o->tab->v[a] == 0) {
                    goto fail;
                }
            }
        }
        return (char *)o + 0xbb0 + a * 64;
    }
fail:
    return o->base;
}

struct Unk42fec0Target {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
};

struct Unk42fec0Obj {
    u8 pad0[0x5a - 0x0];
    u16 f5a;
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    f32 f68;
    f32 f6c;
    f32 f70;
    u8 pad74[0x994 - 0x74];
    Unk42fec0Target *f994;
    u8 pad998[0x13a4 - 0x998];
    f32 f13a4;
    f32 f13a8;
    f32 f13ac;
};

extern i32 g_unk00909844[3];

// from lb1 legogame/unk_0042f290.cpp
void FUN_0042baa0(Unk42fec0Obj *obj) {
    Unk42fec0Target *t = obj->f994;
    if (t != 0) {
        i32 iv[3];
        iv[0] = g_unk00909844[0];
        iv[1] = g_unk00909844[1];
        iv[2] = g_unk00909844[2];
        f32 *v = (f32 *)iv;
        NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, t->f246);
        NuVecAdd((nuvec_s *)v, (nuvec_s *)v, (nuvec_s *)((char *)t + 0x5c));
        obj->f68 = obj->f13a4 = (v[0] - obj->f5c) * 10.0;
        obj->f6c = obj->f13a8 = 0.0f;
        obj->f70 = obj->f13ac = (v[2] - obj->f64) * 10.0;
        obj->f5a = t->f5a + 0x8000;
    } else {
        obj->f68 = obj->f13a4 = 0.0f;
        obj->f6c = obj->f13a8 = 0.0f;
        obj->f70 = obj->f13ac = 0.0f;
    }
}

struct NUHSPECIAL_0042c450;

struct LevelObject_0042c450 { // size 0x10
    i32 special[3];
    u8 pad0c[0x2];
    u8 active; // 0x0e
    u8 pad0f;
};

struct World_0042c450 {
    u8 pad0[0x2ad0];
    LevelObject_0042c450 *level_objects; // 0x2ad0
};

struct Object_0042c450 {
    u8 pad0[0x8];
    f32 anim_time; // 0x08
    u8 padc[0x80 - 0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x246 - 0x8c];
    u16 movement_angle; // 0x246
    u8 pad248[0x9c5 - 0x248];
    i8 context; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u8 flags9cc;
};
struct nuhspecial_s;
extern i32 g_unk00909844[3];
extern "C" void EvalAnim(nuhspecial_s *special, f32 time, numtx_s *matrix, i32 mode);
extern "C" void NuMtxRotateY(numtx_s *m, i32 a);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *special, numtx_s *matrix, f32 alpha);

// from lb1 batman/unk_0042f290.cpp
void FUN_0042c450(Object_0042c450 *obj) {
    if (obj != NULL && obj->context == 0x16 && ((World_0042c450 *)WORLD)->level_objects[0x178].active != 0 && (obj->flags9cc & 1) != 0) {
        nuvec_s position = *(nuvec_s *)g_unk00909844;
        numtx_s matrix;
        EvalAnim((nuhspecial_s *)&((World_0042c450 *)WORLD)->level_objects[0x178], obj->anim_time, &matrix, 0);
        NuMtxRotateY(&matrix, obj->movement_angle + 0x8000);
        NuVecRotateY(&position, &position, obj->movement_angle);
        NuVecAdd(&position, &position, &obj->collision_position);
        NuMtxTranslate(&matrix, &position);
        NuSpecialDrawAtAlpha((nuhspecial_s *)&((World_0042c450 *)WORLD)->level_objects[0x178], &matrix, 0.5f);
    }
}

#include "lb1/gameapi/gamepads_unk.h"

struct Unklb1x_42e_500Obj {
    char pad0[0x54];
    Unklb1x_42d_ef0Mid *f54;
    char pad1[0x80 - 0x58];
    nuvec_s pos80;
    char pad2[0x1fc - 0x8c];

    union {
        u32 flags1fc;
        u8 b1fc;

        struct {
            u32 : 7;
            u32 active : 1;
        };
    };

    char pad3[0x24d - 0x200];
    u8 f24d;
    char pad4[0x254 - 0x24e];
    u8 f254;
    char pad5[0x257 - 0x255];
    u8 f257;
    char pad6[0x9db - 0x258];
    u8 context;
    char pad7[0x9ed - 0x9dc];
    u8 tag_flags;
    char pad8[0x10f0 - 0x9ee];
    f32 screen_x; // 0x10f0
    f32 screen_y;
    f32 screen_z;
    char pad9[0x120c - 0x10fc];
    f32 f120c;
    char pad10[0x1234 - 0x1210];
    f32 f1234;
    f32 keep_time; // 0x1238
    char pad11[0x131c - 0x123c];
    u8 f131c;
    char pad12[0x13fc - 0x131d];
    f32 f13fc;
    f32 f1400;
    char pad13[0x140c - 0x1404];
    u32 flags140c;
    u32 flags1410;
};

#define PLAYERS ((Unklb1x_42e_500Obj **)Player)
#define ON_SCREEN(o)                                                                                                                       \
    ((o)->screen_x > -0.8500000238418579 && (o)->screen_x < 0.8500000238418579 && (o)->screen_y > -0.8500000238418579 &&                   \
     (o)->screen_y < 0.8500000238418579)
#define OFF_SCREEN(o) ((o)->screen_x < -1.0f || (o)->screen_x > 1.0f || (o)->screen_y < -1.0f || (o)->screen_y > 1.0f)

struct ADAPTIVEDIFFICULTY {
    i32 level;
    f32 accumulator;
    f32 time_elapsed;
};

extern ADAPTIVEDIFFICULTY adaptivedifficulty;

struct Unk_0042c6b0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0042c6b0_s::Get() {
    return value;
}

struct Unk00acad34 {
    u8 pad0[0x78 - 0x0];
    i16 id_weirdo1; // 0x78
    i16 id_weirdo2; // 0x7a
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

extern Cust006130b0Obj g_unk00936660;

static f32 NuSinApprox_0042c5a0(i32 angle) {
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

f32 Unk_InlineUser_0042c5a0(i32 angle) {
    return NuSinApprox_0042c5a0(angle);
}

static f32 NuCosApprox_0042c660(i32 angle) {
    return NuSinApprox_0042c5a0(angle + 0x4000);
}

f32 Unk_InlineUser_0042c660(i32 angle) {
    return NuCosApprox_0042c660(angle);
}

static void VuVecSet_0042c680(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0042c680(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0042c680(v, x, y, z, w);
}

// from lb1 legogame/unk_00431950.cpp
u8 *Unk_0042c6c0(void) {
    return ((u8 *)&g_unk00936660);
}

void AdaptiveDifficultyReset(void) {
    memset(&adaptivedifficulty, 0, sizeof(adaptivedifficulty));
    adaptivedifficulty.level = 0;
    adaptivedifficulty.accumulator = 0.5f;
    adaptivedifficulty.time_elapsed = 0.0f;
}

struct CHEAT_s;

i32 Cheat_IsOn(CHEAT_s *cheat);

extern "C" i32 GAMEDEMO;

extern "C" i32 BonusArea;

struct CHEAT_s;

extern CHEAT_s g_unk00909c28;

struct Unk431ac0Ctr {
    i32 i;
    f32 f;
    f32 g;
};

f32 FUN_0042c710(Unk431ac0Ctr *c, f32 delta) {
    if (c) {
        if (Cheat_IsOn(&g_unk00909c28) && BonusArea == 0 && GAMEDEMO == 0) {
            f32 v = delta + c->f;
            c->f = v;
            if (v >= 1.0f) {
                if (c->i < 4) {
                    c->i++;
                    c->f = 0.5f;
                    c->g = 0.0f;
                }
            } else if (v <= 0.0f) {
                if (c->i > -4) {
                    c->i--;
                    c->f = 0.5f;
                    c->g = 0.0f;
                }
            }
        }
        return c->f;
    }
    return 0.0f;
}

struct Unk431d20Options {
    u8 rumble_player1;
    u8 rumble_player2;
    u8 dolby_surround : 1;
    u8 flag2_1 : 1;
    u8 flag2_rest : 6;
    u8 sound_volume;
    u8 music_volume;
    u8 master_volume;
    u8 music_enabled;
    u8 option_0008;
    u8 option_0009;
    u8 pad9[0xb - 0x9];
    u8 widescreen;
    u8 brightness;
};

i32 NuVideoGetAspect(void);

// from lb1 legogame/unk_00431950.cpp
static void InitOptionsSaveDefaults_0042c900(Unk431d20Options *options) {
    i32 aspect = NuVideoGetAspect();

    options->rumble_player1 = 0;
    options->rumble_player2 = 0;
    options->dolby_surround = 0;
    options->music_volume = 10;
    options->sound_volume = 10;
    options->option_0008 = 0;
    options->option_0009 = 0;
    options->master_volume = 10;
    options->music_enabled = 1;
    if (aspect == 0 || aspect == 3) {
        options->widescreen = 0;
    } else {
        options->widescreen = 1;
    }
    options->brightness = 10;
}

void Unk_InlineUser_0042c900(Unk431d20Options *options) {
    InitOptionsSaveDefaults_0042c900(options);
}

extern CHEAT_s g_unk009098d8[71];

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
    CHEAT_HITBUBBLES,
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
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

extern f32 g_unk0090ca0c;
extern f32 g_unk0090ca08;

extern CHEAT_s g_unk009099ac[71];
extern f32 g_unk0090ca0c;
extern f32 g_unk0090ca08;

extern CHEAT_s g_unk009099ac[71];
extern f32 g_unk0090ca0c;
extern f32 g_unk0090ca08;

extern CHEAT_s g_unk009099ac[71];
extern f32 g_unk0090ca0c;
extern f32 g_unk0090ca08;

// from lb1 legogame/unk_00431950.cpp
f32 FUN_0042c7e0(ADAPTIVEDIFFICULTY *c) {
    if (c != 0 && Cheat_IsOn(&g_unk009099ac[CHEAT_ADAPTIVEDIFFICULTY]) && BonusArea == 0 && GAMEDEMO == 0) {
        i32 inc;
        if (c->accumulator < 1.0f && c->accumulator > 1.0f - g_unk0090ca0c) {
            inc = 1;
        } else {
            inc = 0;
            if (!(c->accumulator > 0.0f && c->accumulator < g_unk0090ca0c + 0.0)) {
                return c->accumulator;
            }
        }
        c->time_elapsed += FRAMETIME;
        if (c->time_elapsed >= g_unk0090ca08) {
            c->accumulator = 0.5f;
            if (inc) {
                c->level += 1;
            } else {
                c->level += -1;
            }
            c->time_elapsed = 0.0f;
        }
    }
    return c->accumulator;
}
