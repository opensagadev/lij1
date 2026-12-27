// legogame/move_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
struct nupad_s;
struct GameObject_s;
// JOBJ-BEGIN
struct JPad;
struct JModelData;
struct JModel;
struct JGameChar;
struct JCharData;
struct JSock;
struct JSockSys;
struct JWorld;
struct JNearest;
struct JBolt;
struct JForce;
struct JObj;

struct JCreature {
    u8 pad0[0xe4];
    u32 e4; // 0xe4
};

struct JTube {
    u8 pad0[0x28];
    f32 angle; // 0x28, degrees
    u8 pad2c[0x34 - 0x2c];
    f32 momentum_y; // 0x34
    u8 pad38[0x44 - 0x38];
    u8 flags; // 0x44
};

// A round zone that turns or pulls a vehicle.
struct JPull {
    nuvec_s position; // 0x00
    f32 radius;       // 0x0c
    f32 pull_scale;   // 0x10
    f32 turn_rate;    // 0x14
    u16 angle;        // 0x18
    u8 flags;         // 0x1a, bit 0: pull, bit 1: turn
};

struct JPad {
    u32 pad0[1];
    u32 buttons_held; // 0x4
    u32 pad8[8];
    f32 input_magnitude; // 0x28
    u32 pad2c[4];
    f32 waggle_magnitude; // 0x3c
    u32 pad40[5];
    nuvec_s *operator_data; // 0x54
};

struct JModelData {
    u32 pad0[26];
    void *anim68; // 0x68
    void *anim6c; // 0x6c
    void *anim70; // 0x70
    u32 pad74[36];
    void *anim104; // 0x104
    u32 pad108[7];
    void *anim124; // 0x124
};

struct JModel {
    u32 pad0[3];
    JModelData *model_data_b; // 0xc
    u32 pad10[1];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u32 pad0[41];
    f32 idle_speed;   // 0xa4
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u32 padb4[2];
    f32 unknown_bc;    // 0xbc
    f32 jump_speed;    // 0xc0
    f32 jump_duration; // 0xc4
    u32 padc8[1];
    f32 second_jump_speed; // 0xcc
    u32 padd0[2];
    f32 velocity_seek_rate; // 0xd8
    u32 paddc[11];
    f32 turn_rate;            // 0x108
    f32 high_speed_turn_rate; // 0x10c
    f32 acceleration_time;    // 0x110
    f32 deceleration_time;    // 0x114
    u32 pad118[6];
    f32 lean_factor;        // 0x130
    f32 second_lean_factor; // 0x134
    u32 pad138[1];
    u32 flags_13c; // 0x13c
    u32 pad140[1];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    u32 flags_14c; // 0x14c
    u32 pad150[42];
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u32 pad0[1];
    u32 model_flags; // 0x4
    u32 pad8[7];
    JGameChar *game_character; // 0x24
    u32 pad28[2];
    f32 collision_radius; // 0x30
    u32 pad34[2];
    f32 model_scale; // 0x3c
};

struct JSock {
    u32 pad0[26];
    u16 flags; // 0x68
    u8 pad6a;
    u8 pad6b;
    u32 pad6c[2];
    f32 mid_force_inner_radius; // 0x74
    f32 mid_force_outer_radius; // 0x78
    f32 vertical_scale;         // 0x7c
    u32 pad80[65];
};

struct JSockSys {
    JSock *socks; // 0x0
};

struct JWorld {
    u32 pad0[2675];
    JSockSys *sock_sys; // 0x29cc
};

struct JNearest {
    JObj *owner; // 0x0
};

struct JBolt {
    u32 pad0[1];
    void *owner; // 0x4
    u32 pad8[32];
    nuvec_s position; // 0x88
    u32 pad94[6];
    nuvec_s direction; // 0xac
};

struct JForce {
    u32 pad0[4];
    nuvec_s file_position; // 0x10
    u32 pad1c[21];
    f32 horizontal_range; // 0x70
};

struct JObj {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObj *force_target; // 0x9a8
    u32 blowup_target;  // 0x9ac
    u32 b9b0;           // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 plb1x_ad1_0e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObj *takeover_source; // 0x1158
    u32 plb1x_ad1_15c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 plb1x_ad1_1b0[2];
    u32 p11b8; // 0x11b8
    u32 plb1x_ad1_1bc[3];
    f32 f11c8; // 0x11c8
    u32 pad1da4[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 plb1x_ad1_25c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 plb1x_ad1_5ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

static f32 NuSinApprox(i32 angle);

static void NuVec4NormInline(f32 *out, f32 *v);

struct __declspec(align(16)) NUVEC4 {
    f32 x, y, z, w;

    NUVEC4() {
    }

    NUVEC4(const nuvec_s &v);
    f32 Length() const;
    f32 Dot(const NUVEC4 &o) const;
    NUVEC4 operator-(const NUVEC4 &o) const;
    NUVEC4 operator*(f32 s) const;
    void NormaliseXYZ();
};

struct Vec4Rot_lb1x_492_b00 {
    f32 x, y, z, w;
    Vec4Rot_lb1x_492_b00 *Rot(const Vec4Rot_lb1x_492_b00 *o);
};

// Not paired with a LIJ1 address: the functions here need it.
inline Vec4Rot_lb1x_492_b00 *Vec4Rot_lb1x_492_b00::Rot(const Vec4Rot_lb1x_492_b00 *o) {
    f32 a = o->y;
    f32 b = o->z;
    f32 c = o->w;
    x = o->x;
    y = a;
    z = b;
    w = c;
    return this;
}

// Not paired with a LIJ1 address: the functions here need it.
inline NUVEC4::NUVEC4(const nuvec_s &v) {
    f32 vy = v.y;
    f32 vz = v.z;
    x = v.x;
    y = vy;
    z = vz;
    w = 1.0f;
}

// Not paired with a LIJ1 address: the functions here need it.
inline f32 NUVEC4::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

// Not paired with a LIJ1 address: the functions here need it.
inline NUVEC4 NUVEC4::operator-(const NUVEC4 &o) const {
    NUVEC4 out;
    out.x = x - o.x;
    out.y = y - o.y;
    out.z = z - o.z;
    return out;
}

// Not paired with a LIJ1 address: the functions here need it.
inline void NUVEC4::NormaliseXYZ() {
    NuVec4NormInline(&x, &x);
}

struct ThisRet {
    void *Self();
};

struct JumpLinkView {
    char pad0[0x1160];
    i32 f1160;
    i32 f1164;
    i32 f1168;
    i32 f116c;
};
struct TurnView;

struct AvgView {
    char pad0[0x1fc];
    u8 b1fc;
    char pad1fd[0x10d8 - 0x1fd];
    f32 f10d8;
};

struct JumpScaleInner {
    char pad0[0xa8];
    f32 fa8;
    f32 fac;
    f32 fb0;
};

struct JumpScaleMid {
    char pad0[0x24];
    JumpScaleInner *f24;
};

struct JumpScaleAux {
    char pad0[0x28];
    f32 f28;
};

struct JumpScalePlayer {
    char pad0[0x54];
    JumpScaleMid *f54;
    char pad58[0x112c - 0x58];
    JumpScaleAux *f112c;
};

struct Unklb1x_4b8_690Inner {
    char pad0[0x11c];
    f32 f11c;
};

struct Unklb1x_4b8_690Mid {
    char pad0[0x24];
    Unklb1x_4b8_690Inner *f24;
};

struct Unklb1x_4b8_690Obj {
    char pad0[0x54];
    Unklb1x_4b8_690Mid *f54;
    char pad58[0x98c - 0x58];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9db - 0x99c];
    u8 b9db;
};

struct Unklb1x_4b8_420Inner {
    char pad0[0x28];
    f32 f28;
};

struct Unklb1x_4b8_420Mid {
    char pad0[0xc4];
    f32 fc4;
};

struct Unklb1x_4b8_420Mid2 {
    char pad0[0x24];
    Unklb1x_4b8_420Mid *f24;
};

struct Unklb1x_4b8_420Obj {
    char pad0[0x54];
    Unklb1x_4b8_420Mid2 *f54;
    u16 s58;
    u16 s5a;
    f32 f5c;
    char pad60[4];
    f32 f64;
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x17c - 0x74];
    f32 f17c;
    char pad180[0x1e0 - 0x180];
    f32 f1e0;
    char pad1e4[0x1fc - 0x1e4];
    u32 f1fc;
    char pad200[0x21c - 0x200];
    f32 f21c;
    char pad220[0x24d - 0x220];
    u8 b24d;
    char pad24e[0x8a8 - 0x24e];
    f32 f8a8;
    char pad8ac[4];
    f32 f8b0;
    char pad8b4[4];
    f32 f8b8;
    char pad8bc[0x98c - 0x8bc];
    f32 f98c;
    char pad990[0x9db - 0x990];
    u8 b9db;
    char pad9dc[0x112c - 0x9dc];
    Unklb1x_4b8_420Inner *f112c;
    char pad1130[0x15c0 - 0x1130];
    u8 b15c0;
};

// Fall-animation action ids; values from saga-pc
// legoapi/characters/core/character.h. No shared character header yet.
#define ACTION_FALL 5
#define ACTION_FALL2 40
#define ACTION_FALL3 75
#define ACTION_FALL4 76
#define ACTION_EXTRA_FALL 116

struct Unklb1x_4c3_920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern WORLDINFO_s *WORLD;

struct Unklb1x_4b9_810Obj {
    char pad0[0x58];
    u16 s58;
    u16 s5a;
    nuvec_s pos;
    nuvec_s vel;
    char pad74[0x246 - 0x74];
    u16 s246;
    char pad248[0x11e4 - 0x248];
    f32 f11e4;
    char pad11e8[0x1268 - 0x11e8];
    f32 f1268;
    char pad126c[0x1440 - 0x126c];
    nuvec_s dir;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unklb1x_4b8_c10Suit {
    u32 pad0[5];
    u32 flags; // 0x14
};

struct Unk4b8eb0Bits {
    u32 low : 25;
    u32 airborne : 1;
    u32 high : 6;
};

struct Unk4b9a00Data {
    u8 pad0[0xb0];
    f32 fb0;
};

struct Unk4b9a00CharData {
    u8 pad0[0x24];
    Unk4b9a00Data *game_character; // 0x24
};

struct Unklb1x_4b9_a00Obj {
    u8 pad0[0x54];
    Unk4b9a00CharData *data; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s pos; // 0x80
    u8 pad8c[0x1414 - 0x8c];
    u32 flags; // 0x1414
    u8 pad1418[0x1440 - 0x1418];
    f32 f1440;
    f32 f1444;
};

struct Unklb1x_4b9_f70Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x1254 - 0x200];
    f32 f1254;
};

struct Innerlb1x_4b9_d10 {
    char pad0[0xb0];
    f32 fb0;
};

struct Mid4b9d10 {
    char pad0[0x24];
    Innerlb1x_4b9_d10 *f24;
};

struct Pad4b9d10 {
    u32 *pad;
};

struct Objlb1x_4b9_d10 {
    char pad0[0x54];
    Mid4b9d10 *f54;
    char pad1[0x1e0 - 0x58];
    f32 f1e0;
    char pad2[0x1fc - 0x1e4];
    u8 f1fc;
    char pad3[0x24c - 0x1fd];
    u8 f24c;
    char pad4[0x8a8 - 0x24d];
    nuvec_s f8a8;
    nuvec_s f8b4;
    char pad5[0x9db - 0x8c0];
    u8 f9db;
    char pad6[0x112c - 0x9dc];
    u32 **f112c;
    char pad7[0x128c - 0x1130];
    f32 f128c;
    char pad8[0x1294 - 0x1290];
    f32 f1294;
    char pad9[0x15c0 - 0x1298];
    u8 f15c0;
};

struct Unklb1x_4ba_060Lim {
    char pad0[0xa4];
    f32 fa4;
    char pada8[0xb0 - 0xa8];
    f32 fb0;
};

struct Unklb1x_4ba_060Mid {
    char pad0[0x24];
    Unklb1x_4ba_060Lim *p24;
};

struct Unklb1x_4ba_060Obj {
    char pad0[0x54];
    Unklb1x_4ba_060Mid *p54;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x9db - 0x200];
    i8 b9db;
    char pad9dc[0x1325 - 0x9dc];
    char b1325;
    char pad1326[0x1414 - 0x1326];
    u32 f1414;
};

struct VehiclePadAnim {
    u8 pad0[0x18];
    u8 flags; // 0x18
};

struct VehiclePadObstacle {
    VehiclePadAnim *anim_set; // 0x00
    u8 pad4[0x1c - 0x04];
    nuvec_s position; // 0x1c
};

struct VehicleContextInfo {
    u8 pad0[8];
    unsigned __int64 flags; // 0x08
};

struct VehicleSplines {
    u8 pad0[0x40];
    struct nugspline_s *outside; // 0x40
    struct nugspline_s *inside;  // 0x44
};

struct VehicleWorld {
    u8 pad0[0x120];
    i32 level_idx; // 0x120
    u8 pad124[0x12c - 0x124];
    LEVELDATA_s *current_level; // 0x12c
    void *area;                 // 0x130
    u8 pad134[0x29cc - 0x134];
    void *sock_sys; // 0x29cc
    u8 pad29d0[0x2b08 - 0x29d0];
    VehicleSplines *splines; // 0x2b08
};

extern "C" f32 NuFsqrt(f32 f);

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.
struct __declspec(align(16)) VuVec {
    f32 x, y, z, w;

    VuVec() {
    }

    VuVec(const nuvec_s &v, f32 w) : x(v.x), y(v.y), z(v.z), w(w) {
    }

    VuVec(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
        w = 1.0f;
    }

    void Norm() {
        NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
        w = 1.0f;
    }

    VuVec operator*(f32 s) const {
        return VuVec(x * s, y * s, z * s);
    }

    VuVec &operator=(const VuVec &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
};

#define VEHICLE_WORLD ((VehicleWorld *)WORLD)
#undef VEHICLE_WORLD

struct Unklb1x_4bc_450Obj {
    char pad0[0x871];
    u8 b871;
    char pad872[0x894 - 0x872];
    u16 s894;
    u16 s896;
    char pad898[0x10dc - 0x898];
    f32 f10dc;
    char plb1x_ad1_0e0[0x1440 - 0x10e0];
    nuvec_s pos;
};

struct Unklb1x_4bc_530Obj {
    char pad0[0x68];
    nuvec_s v68;
    char pad74[0x246 - 0x74];
    u16 s246;
    char pad248[0x480 - 0x248];
    u32 f480;
    char pad484[0x871 - 0x484];
    i8 b871;
    char pad872[0x894 - 0x872];
    u16 s894;
    u16 s896;
    char pad898[0x10d8 - 0x898];
    f32 f10d8;
    char pad1cbc[0x10e0 - 0x10dc];
    f32 f10e0;
    char pad10e4[0x13e0 - 0x10e4];
    f32 f13e0;
    char pad13e4[0x1414 - 0x13e4];
    u32 f1414;
    char pad1418[0x1440 - 0x1418];
    nuvec_s pos;
};

struct Unk4bc530Ent {
    char pad0[0x70];
    f32 f70;
    char pad74[0x184 - 0x74];
};

struct Unklb1x_4bc_530Tab {
    Unk4bc530Ent *ents;
};

struct Unklb1x_4bc_530World {
    char pad0[0x29cc];
    Unklb1x_4bc_530Tab *p29cc;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

#define OF(T, off) (*(T *)(o + (off)))
#undef OF

struct JumpSlotTab {
    char pad0[0x14];
    i32 slots[20];
};

struct JumpLinkA {
    char pad0[0x50];
    JumpSlotTab *tab;
    char pad54[0x1160 - 0x54];
    void *link;
    i32 state;
    i32 f1168;
};

struct JumpLinkB {
    char pad0[0x58];
    i16 s58;
    char pad5a[0x80 - 0x5a];
    nuvec_s pos80;
    char pad8c[0x246 - 0x8c];
    i16 s246;
    char pad248[0xb98 - 0x248];
    char mtx[0x1160 - 0xb98];
    void *link;
    i32 state;
    i32 f1168;
    i32 f116c;
    nuvec_s v1170;
    char pad1d54[0x15b0 - 0x117c];
    i16 s15b0;
};

struct V3I {
    i32 x, y, z;
};

struct SetupView {
    char pad0[0x5c];
    V3I pos;
    char pad68[0x958 - 0x68];
    V3I v958;
    char pad964[0x9d9 - 0x964];
    u8 b9d9;
    char pad9da;
    u8 b9db;
    char pad9dc[0x1608 - 0x9dc];
    V3I v1608;
};

struct SfxView {
    char pad0[0x80];
    f32 pos[3];
    char pad8c[0x98c - 0x8c];
    f32 f98c;
    f32 f990;
    char pad994[0x998 - 0x994];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 s9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 b9db;
    char pad9dc[0x162c - 0x9dc];
    i16 s162c;
};

struct Unk4bd420Bits {
    u32 bits0 : 9;
    u32 bit9 : 1;
    u32 bits10 : 22;
};

struct TurnView {
    char pad0[0x246];
    u16 u246;
    char pad248[0x9db - 0x248];
    u8 b9db;
    char pad9dc[0x112c - 0x9dc];
    f32 *p112c;
    char pad1130[0x1310 - 0x1130];
    u32 f1310;
};
struct nugspline_s;

struct TurnAreaSplines {
    char pad0[0x40];
    nugspline_s *outside; // 0x40
    nugspline_s *inside;  // 0x44
};

struct TurnWorldView {
    char pad0[0x2b08];
    TurnAreaSplines *splines; // 0x2b08
};

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
};

struct Unklb1x_4be_500Obj {
    char pad0[0x9db];
    i8 b9db;
    char pad9dc[0x112c - 0x9dc];
    f32 **p112c;
    char pad1130[0x1258 - 0x1130];
    f32 f1258;
    char plb1x_ad1_25c[0x1314 - 0x125c];
    u8 b1314[4];
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unk4be910Config {
    i32 pad0;
    u8 flags; // 0x4
};

struct Unklb1x_4be_910Model {
    i32 pad0[2];
    Unk4be910Config **animation_configs; // 0x8
    void **model_data_b;                 // 0xc
};

struct Unklb1x_4be_910GameChar {
    char pad0[0x1d8];
    u16 coin_value; // 0x1d8
};

struct Unk4be910CharData {
    char pad0[0x24];
    Unklb1x_4be_910GameChar *game_character; // 0x24
};

struct Unklb1x_4be_910Obj {
    char pad0[0x8];
    char anim_packet[0x48];                // 0x8
    Unklb1x_4be_910Model *character_model; // 0x50
    Unk4be910CharData *character_data;     // 0x54
    char pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    char pad1e0[0x24c - 0x1e0];
    i8 player_index; // 0x24c
    i8 ground_flags; // 0x24d
    char pad24e[0x988 - 0x24e];
    f32 context_hover_target_y; // 0x988
    f32 context_timer;          // 0x98c
    char pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    char pad99c[0x9d0 - 0x99c];
    i16 context_animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    char pad9dc[0x9e2 - 0x9dc];
    i8 hit_variant; // 0x9e2
    char pad9e3[0x1290 - 0x9e3];
    f32 reset_velocity_y; // 0x1290
    char pad1294[0x1310 - 0x1294];
    u32 flags_1310; // 0x1310
    char pad1314[0x1564 - 0x1314];
    f32 terrain_impact_speed; // 0x1564
    char pad1568[0x15b0 - 0x1568];
    i16 id; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1[0x162c - 0x15c1];
    i16 w162c; // 0x162c
};

struct Unklb1x004bf280Ref {
    char pad0[0x24];
    struct Unk004bf280Ext *ext;
};

struct Unk004bf280Ext {
    char pad0[0x13c];
    u32 f13c;
};

struct Unklb1x004bf280View {
    char pad0[0x54];
    Unklb1x004bf280Ref *p54;
    char pad58[0x24c - 0x58];
    u8 b24c;
    char pad24d[0x9db - 0x24d];
    signed char b9db;
    char pad9dc[0x140c - 0x9dc];
    u32 f140c;
};

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

struct Unklb1x_4bf_140Lim {
    char pad0[0x13c];
    u32 f13c;
    char pad140[4];
    u32 f144;
};

struct Unklb1x_4bf_140Mid {
    char pad0[4];
    u8 f4;
    char pad5[0x24 - 5];
    Unklb1x_4bf_140Lim *p24;
};

struct Unklb1x_4bf_140Obj {
    char pad0[0x50];
    char *p50;
    Unklb1x_4bf_140Mid *p54;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    u8 b24d;
    char pad24e[0x257 - 0x24e];
    u8 b257;
    char pad258[0x9db - 0x258];
    u8 b9db;
    char pad9dc[0x140c - 0x9dc];
    u32 f140c;
};

struct Unklb1x_4be_e60Msg {
    u8 pad0[0x28];
    f32 value; // 0x28
};

struct Unklb1x_4be_e60Held {
    u8 pad0[0x257];
    u8 dead; // 0x257
};

struct Unklb1x_4be_e60Sub {
    u8 pad0[0xe4];
    Unklb1x_4be_e60Held *held; // 0xe4
};

struct Unk4bee60Data {
    u8 pad0[0x148];
    u32 f148;
    u8 pad14c[0x22b - 0x14c];
    u8 b22b;
};

struct Unk4bee60CharData {
    u8 pad0[0x24];
    Unk4bee60Data *game_character; // 0x24
};

struct Unklb1x_4be_e60Obj {
    u8 pad0[4];
    Unklb1x_4be_e60Sub *p4; // 0x04
    u8 pad8[0x54 - 8];
    Unk4bee60CharData *data; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x374 - 0x200];
    void *ai_opponent; // 0x374
    u8 pad378[0x15b0 - 0x378];
    i16 id; // 0x15b0
};

void PlaySfx(char *name, struct nuvec_s *position);

struct Unk4bdaf0Obj {
    char pad0[0x9a8];
    void *f9a8;
    char pad1[0x9db - 0x9ac];
    u8 b9db;
    char pad2[0x1310 - 0x9dc];
    u32 f1310;
};

struct Unk4bfe50Cls {
    char pad0[0x138];
    i32 f138;
};

struct Unk4be150Mid {
    char pad0[0xc];
    Unk4bfe50Cls *p0c;
};

struct Unk4be150Obj {
    char pad0[0x50];
    Unk4be150Mid *p50;
    char pad1[0x98c - 0x54];
    f32 f98c;
    char pad2[0x9a8 - 0x990];
    void *f9a8;
    char pad3[0x9d0 - 0x9ac];
    i16 s9d0;
    char pad4[0x9db - 0x9d2];
    u8 b9db;
    char pad5[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad6[0x1310 - 0x9e8];
    u32 f1310;
    char pad7[0x15b0 - 0x1314];
    i16 s15b0;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct JumpAnimData {
    char pad0[0xc0];
    f32 jump_speed;
    char pad1[0x22b - 0xc4];
    u8 mode;
};

struct JumpAnim {
    char pad0[0x24];
    JumpAnimData *data;
};

struct JumpObj {
    char pad0[0x54];
    JumpAnim *anim;
    char pad1[0x6c - 0x58];
    f32 speed;
    char pad2[0x9db - 0x70];
    u8 state;
    char pad3[0x1210 - 0x9dc];
    f32 timer;
    char pad4[0x131c - 0x1214];
    u8 jumping;
};

struct Unklb1x_4c0_dc0View {
    char pad0[0x988];
    f32 f988;
    char pad98c[0x9db - 0x98c];
    u8 b9db;
};

struct Unk4befc0Slots {
    u32 pad0[5];
    u32 slots[1]; // 0x14
};

struct Unk4befc0Slot {
    nuvec_s pos;
    u32 pad[13];
};

struct Unk4befc0Obj {
    char pad0[0x50];
    Unk4befc0Slots *p50;
    JCharData *character_data; // 0x54
    char pad58[0x259 - 0x58];
    u8 b259;
    char pad25a[0x9d2 - 0x25a];
    i16 s9d2;
    char pad9d4[0x9db - 0x9d4];
    u8 b9db;
    char pad9dc[0xbc8 - 0x9dc];
    Unk4befc0Slot slot_bc8[1];
};

struct Unk4c0de0Add {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity; // 0x08
    void *object;      // 0x0c
    u32 pad10;
    f32 f14;
    f32 f18;
    f32 gravity; // 0x1c
    u32 pad20;
    void *special; // 0x24
    i32 slot;      // 0x28
    u32 flags;     // 0x2c
    u32 pad30[4];
    void *collide; // 0x40
    u32 pad44[(0x9c - 0x44) / 4];
    f32 time_step; // 0x9c
    u32 fa0;       // 0xa0
    u32 pada4[(0xbc - 0xa4) / 4];
    u32 fbc; // 0xbc
    u32 padc0[(0xd8 - 0xc0) / 4];
};

struct Unk4befc0Part {
    char pad0[0x12c];
    u32 f12c;
    char pad130[0x228 - 0x130];
    u32 f228;
};

struct Unk4befc0World {
    char pad0[0x2b04];
    LEVEL_OBJECT_RUNTIME_s *lev_objs;
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;

extern "C" void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);

Unk4befc0Part *AddPart(Unk4c0de0Add *part);

u32 ObjHitObj_Flags(void *obj);
struct PART_s;

void PartCollide_3D(PART_s *part);

// Not paired with a LIJ1 address: the functions here need it.
void LetGoOfBalloon(Unk4befc0Obj *o) {
    if (o->b9db != 0x5d) {
        return;
    }
    i16 idx = o->s9d2;
    o->b9db = 0xff;
    if (((Unk4befc0World *)WORLD)->lev_objs[idx].active == 0) {
        return;
    }
    i32 k = o->character_data->game_character->streak_joints[8][0];
    if (k == -1) {
        return;
    }
    if (o->p50->slots[k] == 0) {
        return;
    }
    nuvec_s vc[2];
    Unk4c0de0Add p;
    numtx_s m;
    NuMtxSetTranslation(&m, &o->slot_bc8[k].pos);
    vc[0].x = 0.0f;
    vc[0].y = 0.0f;
    vc[0].z = 0.2f;
    NuVecMtxRotate(&vc[0], &vc[0], &m);
    p = (*(Unk4c0de0Add *)&Default_ADDPART);
    p.matrix = &m;
    p.velocity = &vc[0];
    NuSpecialGetRadius(&((Unk4befc0World *)WORLD)->lev_objs[o->s9d2], &vc[1], &p.f14);
    p.f18 = p.f14;
    p.slot = o->s9d2;
    p.special = &((Unk4befc0World *)WORLD)->lev_objs[o->s9d2];
    p.time_step = FRAMETIME;
    p.flags = 0x8100200;
    p.gravity = 0.5f;
    p.object = o;
    p.fa0 = o->b259;
    p.collide = (void *)PartCollide_3D;
    if (((Unk4befc0World *)WORLD)->lev_objs[215].active != 0) {
        p.fbc = (u16)(NuFmod(GameTimer.time_elapsed, 0.4f) / (f64)0.4f * 65536.0);
    } else if (((Unk4befc0World *)WORLD)->lev_objs[216].active == 0 && ((Unk4befc0World *)WORLD)->lev_objs[217].active != 0) {
        p.fbc = (u16)(NuFmod(GameTimer.time_elapsed, 3.0f) / 3.0 * 65536.0);
    }
    Unk4befc0Part *part = AddPart(&p);
    if (part == 0) {
        return;
    }
    part->f228 = ObjHitObj_Flags(o);
    if (((Unk4befc0World *)WORLD)->lev_objs[215].active != 0) {
        part->f12c = 0x28000;
        return;
    }
    if (((Unk4befc0World *)WORLD)->lev_objs[216].active == 0 && ((Unk4befc0World *)WORLD)->lev_objs[217].active != 0) {
        part->f12c = 0x5555;
    }
}

// FUNCTION: LEGOINDY 0x004bf1b0
void FUN_004bf1b0(GameObject_s *object) {
    LetGoOfBalloon((Unk4befc0Obj *)object);
}

struct FlagView {
    char pad0[0x9db];
    i8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad9e8[0x1418 - 0x9e8];
    u32 f1418;
};

struct Unk4c11f0B {
    char pad0[0x124];
    i32 f124;
};

struct Unk4c11f0A {
    char pad0[0xc];
    Unk4c11f0B *b;
};

struct Unk4c11f0C {
    char pad0[0xc0];
    f32 f0c0;
    char pad1[0x22b - 0xc4];
    u8 f22b;
};

struct Unk4c11f0D {
    char pad0[0x24];
    Unk4c11f0C *c;
};

struct Unklb1x_4c1_1f0 {
    char pad0[0x50];
    Unk4c11f0A *a;
    Unk4c11f0D *d;
    char pad58[0x6c - 0x58];
    f32 f6c;
    char pad70[0x978 - 0x70];
    f32 f978;
    char pad97c[0x98c - 0x97c];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    u16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 f9db;
    char pad9dc[0x9df - 0x9dc];
    u8 f9df;
    u8 f9e0;
    char pad9e1[0x9e4 - 0x9e1];
    u32 f9e4;
    char pad9e8[0x11b8 - 0x9e8];
    i32 f11b8;
    char plb1x_ad1_1bc[0x131c - 0x11bc];
    u8 f131c;
    char pad131d[0x1640 - 0x131d];
    u16 f1640;
};

struct Unk4c1990C {
    char pad0[0xcc];
    f32 fcc;
};

struct Unk4c1990B {
    char pad0[0x24];
    Unk4c1990C *c;
};

struct Unklb1x_4c1_990 {
    char pad0[0x54];
    Unk4c1990B *a;
    char pad58[0x6c - 0x58];
    f32 f6c;
    char pad70[0x978 - 0x70];
    f32 f978;
    char pad97c[0x98c - 0x97c];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    i16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 f9db;
    char pad9dc[0x9df - 0x9dc];
    u8 f9df;
    char pad9e0[0x9e4 - 0x9e0];
    u32 f9e4;
    char pad9e8[0x11b8 - 0x9e8];
    i32 f11b8;
    char plb1x_ad1_1bc[0x11c8 - 0x11bc];
    f32 f11c8;
    char pad1da4[0x11e4 - 0x11cc];
    f32 f11e4;
    char pad11e8[0x130c - 0x11e8];
    u32 f130c;
    char pad1310[0x140c - 0x1310];
    u32 f140c;
    char pad1410[0x159c - 0x1410];
    u16 f159c;
};

struct Unklb1x_4c1_650Obj {
    char pad0[0x58];
    u16 f58;
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
    char pad248[0x98c - 0x248];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9ca - 0x99c];
    u16 f9ca;
    char pad9cc[0x9d5 - 0x9cc];
    u8 b9d5;
    char pad9d6[0x9db - 0x9d6];
    u8 b9db;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// write it here

struct Unk4c1900Cfg {
    char pad0[0x68];
    i32 f68;
    i32 f6c;
    i32 f70;
};

struct Unk4c1900A {
    char pad0[0xc];
    Unk4c1900Cfg *c;
};

struct Unk4bfdf0 {
    char pad0[0x50];
    Unk4c1900A *a;
    char pad1[0x80 - 0x54];
    char f80[0x1dc - 0x80];
    f32 f1dc;
    f32 f1e0;
    char pad2[0x24c - 0x1e4];
    u8 f24c;
    i32 run();
};

extern "C" void FUN_005dbd90(void *, void *, f32, i32, f32);

extern struct bolt_s;

extern struct BoltObj_s;

bolt_s *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit);

// from lb1 legogame/move_unk.cpp
// FUNCTION: LEGOINDY 0x004bfc40
static JBolt *BlockFindBolt(JObj *object) {
    void **animations = (void **)object->character_model->model_data_b;
    if (animations[0x1a] != NULL || animations[0x1b] != NULL || animations[0x1c] != NULL) {
        return (JBolt *)FindIncomingBolt((BoltObj_s *)object, 0, 0);
    }
    return NULL;
}

JBolt *Unk_InlineUser_004bfc40(JObj *object) {
    return BlockFindBolt(object);
}

// FUNCTION: LEGOINDY 0x004bfdf0
i32 Unk4bfdf0::run() {
    Unk4bfdf0 *p = this;
    if (p->f24c == 0xff) {
        return 0;
    }
    Unk4c1900Cfg *c = p->a->c;
    if (c->f68 == 0 && c->f6c == 0 && c->f70 == 0) {
        return 0;
    }
    f32 m = p->f1e0 > p->f1dc ? p->f1e0 : p->f1dc;
    FUN_005dbd90(p, p->f80, m, 10, 0.0f);
}

struct Unklb1x_4c1_a90Obj {
    char pad0[0x98c];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    u8 b9d0;
    char pad9d1[0x9d8 - 0x9d1];
    u8 b9d8;
    char pad9d9[0x9db - 0x9d9];
    u8 b9db;
    char pad9dc[0x1138 - 0x9dc];
    Unklb1x_4c1_a90Obj *p1138;
    Unklb1x_4c1_a90Obj *p113c;
    char pad1140[0x119c - 0x1140];
    Unklb1x_4c1_a90Obj *p119c;
    Unklb1x_4c1_a90Obj *p11a0;
    Unklb1x_4c1_a90Obj *p11a4;
    Unklb1x_4c1_a90Obj *p11a8;
    Unklb1x_4c1_a90Obj *p11ac;
    char plb1x_ad1_1b0[0x130c - 0x11b0];
    u32 f130c;
    char pad1310[0x1318 - 0x1310];
    u8 b1318;
    u8 b1319;
};

struct HighObjView {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x9a8 - 0x258];
    void *f9a8;
    char pad9ac[0x9db - 0x9ac];
    u8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u8 b9e4;
    char pad9e5[0x1648 - 0x9e5];
};

struct JumpTgtInner {
    char pad0[0x68];
    i32 f68, f6c, f70;
};

struct JumpTgtView {
    char pad0[0x50];

    struct {
        char pad0[0xc];
        JumpTgtInner *p;
    } *f50;
};

struct JumpAnimView {
    char pad0[0x50];

    struct {
        char pad0[0x14];
        i32 f14[1];
    } *f50;

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x1f8];
            i8 a[1];
        } *p24;
    } *f54;

    char pad58[0x258 - 0x58];
    u8 b258;
    char pad259[0x130c - 0x259];
    u32 f130c;
};

struct SpdView {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x13c];
            u32 f13c;
        } *p24;
    } *p54;

    char pad58[0x15b0 - 0x58];
    u16 s15b0;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct J2340Opp {
    i32 a, b, c, d;
};

#define CLS (*(char **)(*(char **)(o + 0x54) + 0x24))

struct PunchRail {
    char pad0[0xa70 - 0x0];
    f32 side; // 0xa70
    char pada74[0xa84 - 0xa74];
};

struct PunchRails {
    PunchRail *rails; // 0x0
    char pad4[0x6 - 0x4];
    i16 count; // 0x6
};

struct PunchWorld {
    char pad0[0x528c - 0x0];
    PunchRails *rails; // 0x528c
};

struct PunchType {
    char pad0[0x13c - 0x0];
    u32 flags13c; // 0x13c
    char pad140[0x148 - 0x140];

    union {
        u32 flags148;

        struct {
            u32 : 29;
            u32 rail_fighter : 1;
        };
    };

    u32 flags14c; // 0x14c
};

struct PunchData {
    char pad0[0x24 - 0x0];
    PunchType *type; // 0x24
};

struct PunchModel {
    char pad0[0xc - 0x0];
    void **anims; // 0xc
};

struct PunchPad {
    char pad0[0x26 - 0x0];
    u16 input_angle; // 0x26
    f32 magnitude;   // 0x28
};

struct PunchMove {
    char pad0[0x40 - 0x0];
    f32 timer; // 0x40
    char pad44[0x4c - 0x44];
    f32 duration; // 0x4c
    char pad50[0x5c - 0x50];
    i32 target;   // 0x5c
    i32 blowup;   // 0x60
    i32 target_c; // 0x64
    i32 target_d; // 0x68
    char pad6c[0x70 - 0x6c];
    i32 target_b; // 0x70
    char pad74[0x84 - 0x74];
    i16 animation; // 0x84
    i16 queued;    // 0x86
    u8 branch;     // 0x88
    char pad89[0x8a - 0x89];
    u8 input_latched; // 0x8a
    char pad8b[0x8c - 0x8b];
    u8 stage; // 0x8c
    u8 b8d;   // 0x8d
    u8 b8e;   // 0x8e
    char pad8f[0x92 - 0x8f];
    u8 b92;  // 0x92
    u8 kind; // 0x93
    char pad94[0x98 - 0x94];

    union {
        u32 flags;

        struct {
            u32 combo : 1;
            u32 : 5;
            u32 event_done : 1;
            u32 behind : 1;
            u32 : 22;
            u32 hit_done : 1;
        };
    };
};

struct PunchObj {
    char pad0[0x8 - 0x0];
    u8 anim_packet[0x39 - 8]; // 0x08
    u8 anim_blending;         // 0x39
    char pad3a[0x50 - 0x3a];
    PunchModel *model; // 0x50
    PunchData *data;   // 0x54
    char pad58[0x5a - 0x58];
    u16 movement_angle; // 0x5a
    char pad5c[0x1fc - 0x5c];

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 player : 1;
        };
    };

    char pad200[0x24d - 0x200];
    u8 ground_flags; // 0x24d
    char pad24e[0x254 - 0x24e];
    u8 draw_result; // 0x254
    char pad255[0x94c - 0x255];

    union {
        PunchMove move; // 0x94c

        struct {
            char pad94c[0x9db - 0x94c];
            i8 context; // 0x9db
        };
    };

    char pad9e8[0x10f8 - 0x9e8];
    f32 f10f8; // 0x10f8
    char pad10fc[0x112c - 0x10fc];
    PunchPad *pad; // 0x112c
    char pad1130[0x1148 - 0x1130];
    char *p1148; // 0x1148
    char pad114c[0x11f0 - 0x114c];
    f32 quick_shoot_timer; // 0x11f0
    char pad11f4[0x130c - 0x11f4];
    u32 flags130c; // 0x130c

    union {
        u32 flags1310;

        struct {
            u32 weapon_out : 1;
        };
    };

    char pad1314[0x131d - 0x1314];
    u8 b131d; // 0x131d
    char pad131e[0x132b - 0x131e];
    i8 combo_style; // 0x132b
    char pad132c[0x1418 - 0x132c];
    u32 flags1418; // 0x1418
    char pad141c[0x1420 - 0x141c];
    u8 use_action; // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character; // 0x15b0
    char pad15b2[0x15c1 - 0x15b2];
    u8 b15c1; // 0x15c1
    char pad15c2[0x15c9 - 0x15c2];
    u8 attack_override; // 0x15c9
};

#undef O
#undef R
#undef CLS

extern "C" {} // GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x004c1c90
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav) {
    nuvec_s cur;
    f32 horizontal[3];
    f32 d[3];
    f32 time;
    f32 vertical_delta;
    f32 vertical_speed;
    u16 angle;
    volatile f32 xz;
    i32 i;
    cur = *(nuvec_s *)q;
    for (i = 3; i != 0; i--) {
        horizontal[0] = p[0];
        horizontal[1] = 0.0f;
        horizontal[2] = p[2];
        NuVecSub((nuvec_s *)d, (nuvec_s *)&cur, (nuvec_s *)horizontal);
        time = NuVecMag((nuvec_s *)d) / spd;
        NuVecAddScale((nuvec_s *)&cur, (nuvec_s *)q, (nuvec_s *)r, time);
    }
    xz = NuVecXZDist((nuvec_s *)&cur, (nuvec_s *)p, 0);
    time = xz / spd;
    vertical_delta = cur.y - p[1];
    vertical_speed = vertical_delta / (FRAMETIME + time) - grav * 0.5 * time;
    angle = NuAtan2D(cur.x - p[0], cur.z - p[2]);
    out[0] = spd * NuSinApprox(angle);
    out[1] = vertical_speed;
    out[2] = spd * NuSinApprox(angle + 0x4000);
}

struct Unklb1x_4c5_1b0 {
    char pad0[0x129c];
    i32 a;
    char pad12a0[0x12c4 - 0x12a0];
    i32 b;
    i32 c;
    char pad12cc[0x12f0 - 0x12cc];
    i32 d;
};

struct Unklb1x_4c4_d10 {
    char pad0[0x9db];
    u8 f9db;
    char pad9dc[3];
    u8 f9df;
    char pad9e0[0x131e - 0x9e0];
    u8 f131e;
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// Player/creature fields the sabre (weapon) streak code reads.
struct StreakModel {
    u32 pad0[5];
    void *poi[0x40]; // 0x14
};

struct StreakData {
    u8 pad0[0xac];
    f32 walk_speed; // 0xac
    f32 run_speed;  // 0xb0
    u8 padb4[0x13c - 0xb4];
    u32 flags_13c; // 0x13c
    u8 pad140[0x200 - 0x140];
    u8 streak_time[0x2b]; // 0x200
    u8 variant;           // 0x22b
};

struct StreakCharData {
    u32 pad0[9];
    StreakData *game_character; // 0x24
};

struct StreakMatrix {
    f32 rotation[12];
    nuvec_s translation; // 0x30
    f32 w;
};

struct StreakPad {
    struct nupad_s *bound_pad;
};

struct StreakObj {
    u8 pad0[0x39];
    u8 anim_blending; // 0x39
    u8 pad3a[0x50 - 0x3a];
    StreakModel *character_model;   // 0x50
    StreakCharData *character_data; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x178 - 0x8c];
    nuvec_s collision_min;  // 0x178
    nuvec_s collision_max;  // 0x184
    f32 pad190;             // 0x190
    nuvec_s upper_position; // 0x194
    nuvec_s lower_position; // 0x1a0
    u8 pad1ac[0x1dc - 0x1ac];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x1fc - 0x1e4];
    u32 in_use : 1; // 0x1fc
    u32 push_immune : 1;
    u32 flag_bits_2 : 5;
    u32 player_active : 1;
    u32 flag_bits_8 : 4;
    u32 on_screen : 1;
    u32 flag_bits_13 : 19;
    f32 movement_direction_x; // 0x200
    f32 pad204;
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x246 - 0x20c];
    u16 movement_angle; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 pad24d[0x254 - 0x24d];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x9ac - 0x258];
    void *blowup_target; // 0x9ac
    u8 pad9b0[0x9d0 - 0x9b0];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d8 - 0x9d2];
    u8 combo_stage;   // 0x9d8
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    u8 pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0xb98 - 0x9e0];
    StreakMatrix locator_matrices[0x15]; // 0xb98
    u8 pad1cb8[0x112c - 0x10d8];
    StreakPad *pad; // 0x112c
    u8 pad1130[0x117c - 0x1130];
    struct Unklb1x_5d7_ee0Node *streaks[4][2]; // 0x117c
    u8 plb1x_ad1_19c[0x11d8 - 0x119c];
    f32 weapon_scale; // 0x11d8
    f32 pad11dc;
    f32 sabre_collision_radius; // 0x11e0
    u8 pad11e4[0x131e - 0x11e4];
    u8 sabre_flags;  // 0x131e
    u8 sabre_damage; // 0x131f
    u8 pad1320[0x1330 - 0x1320];
    i8 blade_states[4]; // 0x1330
    u8 pad1334[0x140c - 0x1334];
    u32 flags_140c; // 0x140c
    u8 pad1410[0x1414 - 0x1410];
    u32 flags_1414; // 0x1414
    u8 pad1418[0x1420 - 0x1418];
    u8 use_action; // 0x1420
    u8 pad1421[0x1548 - 0x1421];
    f32 reflection_height; // 0x1548
    u8 pad154c[0x15b0 - 0x154c];
    i16 id; // 0x15b0
    u8 pad15b2[0x15c1 - 0x15b2];
    u8 use_model_origin; // 0x15c1
    u8 pad15c2;
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x1648 - 0x15c4];
};

struct StreakClass {
    u8 pad0[0x1f4];
    i8 blade_colour[4]; // 0x1f4
    u8 pad1f8[0x240 - 0x1f8];
};

struct BladeInfo {
    u8 pad0[4];
    i16 hit_effect; // 0x4
    u8 pad6[4];
    u8 colour[3]; // 0xa
    u8 pad0d[3];
};

struct SoundOwnerInfo {
    u8 pad0[0xf4];
    i16 sfx; // 0xf4
};
struct Unklb1x_5d7_ee0Node;
struct PART_s;

struct BladeColour {
    u8 pad0[6];
    u8 colour[3];
    u8 pad9[7];
};

struct StreakConfig {
    u8 pad0[0x1f8];
    i8 streak_joints[4][2];
};

struct Unklb1x_4c5_2d0Sub {
    char pad0[4];
    u8 flag;
};

struct Unklb1x_4c5_2d0 {
    char pad0[0x129c];
    Unklb1x_4c5_2d0Sub *a;
    char pad1[0x12c8 - 0x12a0];
    Unklb1x_4c5_2d0Sub *b;
};

struct Unklb1x_4c5_1e0V3 {
    i32 a, b, c;
};

struct Unklb1x_4c5_1e0Src {
    Unklb1x_4c5_1e0V3 v;
    f32 d, e, f;
    char pad1[4];
    i32 g;
    u16 h;
    u8 i;
    char pad2[0x2c - 0x23];
};

struct Unk4c51e0Dst {
    Unklb1x_4c5_1e0V3 v;
    f32 d, e, f;
    u16 g;
    char pad0[2];
    i32 h;
    u16 i;
    u8 j;
    char pad1;
    i32 k;
    char pad2[4];
};

struct Unklb1x_4c5_1e0Table {
    char pad0[0x4c];
    Unklb1x_4c5_1e0Src src[2];
};

struct Unklb1x_4c5_1e0Inner {
    char pad0[0x24];
    Unklb1x_4c5_1e0Table *table;
};

struct Unklb1x_4c5_1e0 {
    char pad0[0x54];
    Unklb1x_4c5_1e0Inner *inner;
    char pad1[0x12a0 - 0x58];
    Unk4c51e0Dst dst[2];
};

struct Unklb1x_4c6_980Obj {
    u8 pad0[0x1f8];
    u32 flags1f8;
    u8 pad1fc[0x9db - 0x1fc];
    u8 b9db;
    u8 pad9dc[0xb64 - 0x9dc];
    i32 ib64;
    i32 ib68;
    u8 padb6c[0x130c - 0xb6c];
    u32 flags130c;
};
struct nuvec_s;

struct Unk4c5300Fx {
    i32 kind;
    u8 b4;
    u8 b5;
    u8 pad6[0xa];
    VuVec pos10;
    VuVec dir20;
    f32 f30;
    f32 f34;
    f32 f38;
    u32 pad3c;
    f32 f40;
    u32 pad44;
    nuvec_s v48;
};

struct Unklb1x_4c5_300Slot {
    Unk4c5300Fx *fx; // 0x00
    nuvec_s v;       // 0x04
    f32 f10;         // 0x10, asin argument
    f32 a;           // 0x14
    f32 b;           // 0x18
    u16 ang;         // 0x1c
    u16 pad1e;
    i32 spin; // 0x20
    u16 rotx; // 0x24
    i8 idx;   // 0x26
    u8 pad27;
    nuvec_s *target; // 0x28
};

struct Unklb1x_4c5_300Joint {
    u32 m[12];
    nuvec_s pos;
    u32 pad3c;
};

struct Unklb1x_4c5_300Obj {
    char pad0[0x50];
    u32 *p50;
    char pad54[0x80 - 0x54];
    nuvec_s pos80;
    char pad8c[0x246 - 0x8c];
    u16 s246;
    char pad248[0x9db - 0x248];
    u8 b9db;
    char pad9dc[0xb98 - 0x9dc];
    Unklb1x_4c5_300Joint joints[1];
    char padbd8[0x129c - 0xbd8];
    Unklb1x_4c5_300Slot slots[2];
};

#define JF(T, o) (*(T *)(obj + (o)))
#undef JF

#define OF(T, off) (*(T *)((char *)object + (off)))
#define ANIMS ((void **)object->character_model->model_data_b)
// The hit strength is passed as a whole int here.
#define COMBO_HIT(o, v) ((void (*)(Unklb1x0063a5a0View *, i32))FUN_lb1x0063a5a0)((Unklb1x0063a5a0View *)(o), (v))
#undef COMBO_HIT
#undef ANIMS
#undef OF

struct Unk4c5a40Pos {
    f32 x, y, z, w;
};

struct Unk4c5a40Slot {
    char pad0[0x14];
    i32 v14[1];
};

struct Unk4c5a40Info {
    char pad0[0x208];
    char i208;
    char i209;
};

struct Unk4c5a40Mid {
    char pad0[0x24];
    Unk4c5a40Info *p24;
};

struct Unk4c5a40Obj {
    char pad0[0x50];
    i32 *p50;
    Unk4c5a40Mid *p54;
    char pad58[0x28];
    Unk4c5a40Pos v80;
    char pad8c[0xbc8 - 0x8c];
    Unk4c5a40Pos tab[1];
};

struct Unk4c5a40V3 {
    i32 a, b, c;
};

#define JF(T, o) (*(T *)(obj + (o)))
#undef JF

struct Unklb1x_4c6_fa0Tgt {
    char pad0[0xe8];
    f32 fe8;
    char padec[0x216 - 0xec];
    u8 b216;
};

struct Unklb1x_4c6_fa0Obj {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    char pad24d[0x9a8 - 0x24d];
    Unklb1x_4c6_fa0Obj *p9a8;
    char pad9ac[0x9db - 0x9ac];
    i8 b9db;
    char pad9dc[0x1140 - 0x9dc];
    Unklb1x_4c6_fa0Tgt *p1140;
};

#include <stddef.h>
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/legogame/worldinfo_unk.h"
// GLOBAL: LEGOINDY 0x009c4634
static GameObject_s *ForceBackObj = NULL;
// GLOBAL: LEGOINDY 0x009c4638
static NUVEC *ForceBackPos = NULL;
// GLOBAL: LEGOINDY 0x009c4600
static f32 ForceBackRadius = 0.0f;
// GLOBAL: LEGOINDY 0x009c4604
static f32 ForceBackRadius2 = 0.0f;
// GLOBAL: LEGOINDY 0x009c463c
static i32 ForceBackType = 0;

struct MvInner {
    char pad0[0x13c];
    u8 b13c;
    char pad13d[0x144 - 0x13d];
    u32 f144;
};

struct MvLink {
    char pad0[4];
    u32 f4;
    char pad8[0x24 - 8];
    MvInner *p24;
};

struct MvObj {
    char pad0[0x54];
    MvLink *p54;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    char pad24d[0x257 - 0x24d];
    u8 b257;
    char pad258[0x140c - 0x258];
    u32 f140c;
};

struct MvFaceTarget {
    char pad0[0x9db];
    u8 b9db;
    char pad9dc[0x130c - 0x9dc];
    u32 f130c;
};

struct MvFaceObj {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x68 - 0x5c];
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x9a8 - 0x74];
    MvFaceTarget *p9a8;
    char pad9ac[0x9df - 0x9ac];
    u8 b9df;
};

struct MvPair {
    char pad0[0x9a8];
    MvFaceTarget *p9a8;
    char pad9ac[0x9db - 0x9ac];
    u8 b9db;
    char pad9dc[0x9df - 0x9dc];
    u8 b9df;
};

// FUNCTION: LEGOINDY 0x004c85f0
void ClearForceBack() {
    ForceBackObj = NULL;
    ForceBackPos = NULL;
}

// from saga-pc legogame/move.cpp (exact there, same size)
// FUNCTION: LEGOINDY 0x004c8600
void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type) {
    ForceBackObj = object;
    ForceBackPos = object != NULL ? &object->v80 : position;
    ForceBackRadius = radius;
    ForceBackRadius2 = radius * radius;
    ForceBackType = type;
}

struct Unklb1x004cb750Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unklb1x004cb750Obj {
    char pad0[0x1108];
    u32 pos[3];
    u32 dir[3];
    char pad1114[0x1150 - 0x1120];
    Unklb1x004cb750Src *area;
    char pad1154[0x130c - 0x1154];
    u32 flags;
};

struct Unklb1x004caa70Lim {
    char pad0[0xa8];
    f32 a8;
    f32 ac;
    f32 b0;
};

struct Unklb1x004caa70Inner {
    char pad0[0x24];
    Unklb1x004caa70Lim *lim;
};

struct Unklb1x004caa70Tbl {
    char pad0[0xc];
    i32 *table;
};

struct Unklb1x004caa70 {
    char pad0[0x42];
    i16 state;
    char pad44[0x50 - 0x44];
    Unklb1x004caa70Tbl *tbl;
    Unklb1x004caa70Inner *inner;
    char pad58[0x162e - 0x58];
    i16 s0;
    i16 s1;
    i16 s2;
};
struct nuhspecial_s;

typedef numtx_s DrawMtx;

int NuSpecialExistsFn(nuhspecial_s *sp);

void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

DrawMtx *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct SetMtxSpecial;
struct SetMtxM;

void NuSpecialSetDrawMtx(SetMtxSpecial *sp, SetMtxM *m);

void NuSpecialUpdate(nuhspecial_s *sp);

// FUNCTION: LEGOINDY 0x004c8650
void DrawForceBackEffect(nuhspecial_s *special) {
    if (special == NULL || !NuSpecialExistsFn(special)) {
        return;
    }
    if (ForceBackObj != NULL && ForceBackType != 3) {
        DrawMtx matrix;
        NUVEC position;
        NUVEC scale;
        NuSpecialSetVisibility(special, 1);
        matrix = *NuSpecialGetDrawMtx(special);
        position.x = *(f32 *)((char *)ForceBackObj + 0x19c);
        position.y = 0.005f + *(f32 *)((char *)ForceBackObj + 0x21c);
        position.z = *(f32 *)((char *)ForceBackObj + 0x1a4);
        scale.x = scale.y = scale.z = ForceBackRadius;
        NuMtxSetTranslation(&matrix, &position);
        NuMtxPreScale(&matrix, &scale);
        NuSpecialSetDrawMtx((SetMtxSpecial *)special, (SetMtxM *)&matrix);
        NuSpecialUpdate(special);
    } else {
        NuSpecialSetVisibility(special, 0);
    }
}

struct MoveObjectSys {
    char pad0[8];
    u64 line_of_sight[1]; // 0x08
};

extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
#include "lb1/nu2api/numath/nutrig_unk.h"

typedef numtx_s MoveMtx;

struct MoveGameCam {
    char pad0[0xb8];
    MoveMtx render_mtx; // 0xb8
};

struct MoveNuCam {
    char pad0[0x30];
    nuvec_s translation; // 0x30
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

f32 NuFmod(f32 a, f32 b);

struct MovePart {
    nuvec_s mtx_rows[3]; // 0x00
    nuvec_s pad_rows;    // 0x24..0x30
    nuvec_s position;    // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0xbc - 0x8c];
    nuvec_s guided_target; // 0xbc
    char padc8[0xd4 - 0xc8];
    GameObject_s *owner;     // 0xd4
    GameObject_s *recipient; // 0xd8
    char padd8[0xe8 - 0xdc];
    f32 gravity; // 0xe8
    char padec[0xfc - 0xec];
    f32 scale_time;     // 0xfc
    f32 time_remaining; // 0x100
    char pad104[0x134 - 0x104];
    i32 spin_rate; // 0x134 (saga spin_rates[3])
    char pad138[0x13c - 0x138];
    u16 rotation_x; // 0x13c
    u16 rotation_y; // 0x13e
    u16 rotation_z; // 0x140
    char pad142[0x148 - 0x142];
    u32 active; // 0x148
};

extern "C" f32 NuFsqrt(f32 f);

struct MoveCharData {
    union {
        i32 anims[1]; // 0x00, indexed by animation
        char pad0[0x14];
    };

    i32 i14; // 0x14
    char pad18[0xac - 0x18];
    i32 i0ac; // 0xac
    char pad0b0[0x104 - 0xb0];
    i32 i104; // 0x104
    char pad108[0x14c - 0x108];
    i32 i14c; // 0x14c
    i32 i150; // 0x150
    char pad154[0x164 - 0x154];
    i32 i164; // 0x164
    char pad168[0x1ac - 0x168];
    i32 i1ac; // 0x1ac
    char pad1b0[0x2d8 - 0x1b0];
    i32 i2d8; // 0x2d8
    char pad2dc[0x2e4 - 0x2dc];
    i32 i2e4; // 0x2e4
};

struct MoveCharConfig {
    char pad0[0xbc];
    f32 hover_height; // 0xbc
    char padc0[0x13c - 0xc0];
    u32 flags_13c; // 0x13c
    char pad140[4];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    char pad14c[0x1f0 - 0x14c];
    i8 aim_locator; // 0x1f0
    char pad1f1[0x212 - 0x1f1];
    i8 rocket_locator; // 0x212
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
};

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};
struct nupad_s;

struct MovePad {
    nupad_s *bound_pad; // 0x00
    char pad4[8 - 4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    char pad2c[0x5a - 0x2c];

    union {
        u8 runtime_flags; // 0x5a

        struct {
            u8 low_flags : 4;
            u8 forced_flag : 1;
        } bits;

        struct {
            u16 low_flags : 4;
            u16 forced_flag : 1;
        } wbits;
    };
};
struct MoveObj;

struct MoveThrowAnimSet {
    char pad0[8];
    u8 object_count; // 8
    char pad9[0x24 - 9];
    void *objects; // 0x24 (entries hold the special handle at +4)
};

struct MoveThrowForce {
    char pad0[0x28];
    MoveThrowAnimSet *anim_set; // 0x28
    char pad2c[0x38 - 0x2c];
    MoveObj *using_object; // 0x38
    char pad3c[0x74 - 0x3c];
    u8 config_flags; // 0x74
};
struct MoveGlowPart;

// Local view of the player object: only the fields these functions use.
struct MoveGlow {
    nuvec_s glow_position; // +0xb58
    void *glow_object;     // +0xb64
    void *glow_pending;    // +0xb68
    f32 glow_alpha;        // +0xb6c
    f32 glow_target;       // +0xb70
    f32 glow_recovery;     // +0xb74
    f32 glow_radius;       // +0xb78
    f32 glow_hold;         // +0xb7c
    i16 glow_model;        // +0xb80
    u8 glow_kind;          // +0xb82
    u8 glow_pending_kind;  // +0xb83
};

struct MoveAnimPacket {
    i32 pad[12];
};

struct MoveObj {
    char pad0[0x8];
    MoveAnimPacket anim_packet; // 0x08
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    char pad3a[0x3e - 0x3a];
    u16 animation_index; // 0x3e
    char pad40[0x42 - 0x40];
    i16 requested_animation; // 0x42
    char pad44[0x50 - 0x44];
    MoveModel *model;              // 0x50
    MoveCharacter *character_data; // 0x54
    u16 facing_angle;              // 0x58
    u16 move_angle;                // 0x5a
    nuvec_s position;              // 0x5c
    f32 velocity_x;                // 0x68
    f32 velocity_y;                // 0x6c
    f32 velocity_z;                // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x194 - 0x18c];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0

    union {
        u8 flags_1f8; // 0x1f8
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc; // 0x1fc

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1; // 0x80
            u32 mid : 4;
            u32 character : 1; // 0x1000
        } b1fc;
    };

    char pad200[0x24c - 0x200];
    i8 player_index;          // 0x24c
    u8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    char pad24f[0x254 - 0x24f];
    u8 model_draw_result; // 0x254
    char pad255[2];
    u8 dead; // 0x257
    char pad258[1];
    u8 object_id; // 0x259
    char pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y; // 0x8b8
    char pad8bc[0x94c - 0x8bc];
    f32 external_force_x; // 0x94c
    f32 external_force_y; // 0x950
    f32 external_force_z; // 0x954
    char pad958[0x988 - 0x958];
    f32 context_hover_target_y; // 0x988
    f32 context_timer;          // 0x98c
    char pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    char pad99c[0x9a8 - 0x99c];
    MoveObj *force_target; // 0x9a8
    char pad9ac[0x9bc - 0x9ac];
    MoveGlowPart *force_throw_part; // 0x9bc
    char pad9c0[0x9d0 - 0x9c0];
    i16 context_animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    char pad9da[0x9db - 0x9da];

    union {
        u8 character_context; // 0x9db
        i8 context_id;
    };

    char pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    char pad9e0[0x9e2 - 0x9e0];
    i8 hit_variant; // 0x9e2
    char pad9e3;

    union {
        u32 context_variant_flags; // 0x9e4

        struct {
            u32 low : 9;
            u32 b9 : 1; // 0x200
        } v9e4;
    };

    char pad9e8[0xb58 - 0x9e8];
    MoveGlow glow; // 0xb58
    char padb84[0x1108 - 0xb84];
    nuvec_s attack_target_position; // 0x1108
    u32 attack_target_velocity[3];  // 0x1114
    char pad1120[0x112c - 0x1120];
    MovePad *pad; // 0x112c
    char pad1130[0x1160 - 0x1130];
    MoveObj *parent_object; // 0x1160
    i32 parent_mode;        // 0x1164
    char pad1d40[0x11b4 - 0x1168];
    MoveObj *force_throw_target; // 0x11b4
    char plb1x_ad1_1b8[4];
    MoveObj *force_action_target; // 0x11bc

    f32 ground_contact_grace_timer; // 0x11c0
    char pad1d9c[0x11c8 - 0x11c4];
    f32 airborne_input_timer; // 0x11c8
    char pad1da4[0x11d4 - 0x11cc];
    f32 communicate_blend; // 0x11d4
    char plb1x_ad1_1d8[0x1204 - 0x11d8];
    f32 quick_shoot_timer; // 0x1204
    char pad1208[0x120c - 0x1208];
    f32 hud_icon_timer; // 0x120c
    char pad1210[0x1230 - 0x1210];
    f32 nearby_floor_distance; // 0x1230
    char pad1234[0x123c - 0x1234];
    f32 fall_animation_timer; // 0x123c
    char pad1240[0x127c - 0x1240];
    f32 f127c; // 0x127c
    char plb1x_ad1_280[0x12f6 - 0x1280];
    u16 force_heading; // 0x12f6
    char pad12f8[0x130c - 0x12f8];

    union {
        u32 flags_e20; // 0x130c

        struct {
            u32 low : 7;
            u32 choke : 1;          // 0x80
            u32 lightning : 1;      // 0x100
            u32 take_over : 1;      // 0x200
            u32 highlight_only : 1; // 0x400
            u32 mid : 9;
            u32 glowing : 1; // 0x100000
        } e20;
    };

    u32 flags_e24; // 0x1310
    char pad1314[0x131b - 0x1314];
    char rocket_shot_fired; // 0x131b
    u8 jump_variant_state;  // 0x131c
    char pad131d[0x1323 - 0x131d];
    u8 bolt_fire_phase; // 0x1323
    char pad1324[0x140c - 0x1324];
    u32 portal_flags; // 0x140c
    u32 flags_1410;   // 0x1410
    u32 flags_ef0;    // 0x1414
    char pad1418[0x1440 - 0x1418];
    f32 target_velocity_x; // 0x1440
    char pad1444[4];
    f32 target_velocity_z; // 0x1448
    char pad144c[0x1464 - 0x144c];
    f32 facing_x; // 0x1464
    char pad1468[4];
    f32 facing_z; // 0x146c
    char pad1470[0x1548 - 0x1470];
    f32 reflection_height; // 0x1548
    char pad154c[0x15b0 - 0x154c];
    i16 character_id; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1;
    u8 movement_mode;      // 0x15c2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    char pad15c5;
    u8 max_hitpoints; // 0x15c6
    i8 current_hp;    // 0x15c7
    char pad15c8[0x1618 - 0x15c8];
    MoveThrowForce *gizforce_target; // 0x1618
    char pad161c[0x1624 - 0x161c];
    void *gizforce_target_object; // 0x1624
    char pad1628[0x162c - 0x1628];
    u16 default_idle; // 0x162c
};

struct MoveGlowForce {
    char pad0[0x1c];
    nuvec_s position; // 0x1c
    char pad28[0x68 - 0x28];
    f32 radius; // 0x68
    char pad6c[0x70 - 0x6c];
    f32 horizontal_range; // 0x70
    char pad74[0xa0 - 0x74];
    u32 runtime_flags; // 0xa0
};

struct MoveGlowForceData {
    char pad0[4];
    u32 glow_flags; // 4
};

struct MoveGlowAnim {
    char pad0[4];
    i32 special; // 4
    char pad8[0x24 - 0x8];
    MoveGlowForceData *force_data; // 0x24
};

struct MoveGlowTarget {
    char pad0[0x30];
    nuvec_s position; // 0x30 (y at 0x34)
    char pad3c[0x60 - 0x3c];
    f32 position_y; // 0x60
    char pad64[0x80 - 0x64];
    f32 collision_x; // 0x80
    char pad84[0x88 - 0x84];
    f32 collision_z; // 0x88
    char pad8c[0xa8 - 0x8c];
    f32 origin_scale; // 0xa8
    char padac[0x1dc - 0xac];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    char pad1e4[0x1524 - 0x1e4];
    f32 character_bottom; // 0x1524
    f32 character_top;    // 0x1528
};

struct MoveGlowPart {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0xe0 - 0x3c];
    f32 glow_radius; // 0xe0
    char pade4[0x148 - 0xe4];
    u32 active; // 0x148
    char pad14c[0x150 - 0x14c];
    i32 special; // 0x150
};

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

// flags_1fc bit 7 as ForceGlowCode tests it
struct ForceGlowBits {
    char pad0[0x1fc];
    u32 b0 : 7;
    u32 b7 : 1;
};
struct nupad_s;

void PlaySfx(char *name, nuvec_s *position);

void PartRandomizeSeedsUnk(char *p);

extern "C" f32 NuFsqrt(f32 f);

struct MoveCInfo {
    char pad0[8];
    u64 flags; // 0x08
};
struct Unklb1x_4c6_fa0Obj;

union MoveFloatBits {
    f32 f;
    u32 u;
};

struct MvActInfolb1x004cab90 {
    u32 f0;
    u32 flags;
};

struct MvAnimlb1x004cab90 {
    char pad0[0x39];
    u8 b39;
    char pad3a[0x40 - 0x3a];
    i16 cur40;
    i16 req42;
    char pad44[0x1218 - 0x44];
    f32 f1218;
    f32 f121c;
    char pad1220[0x1300 - 0x1220];
    i16 s1300;
    i16 s1302;
};

struct EXPLOSION {
    u8 pad0[8];
    GameObject_s *owner; // 0x08
    u8 pad0c[0x24 - 0xc];
    u32 flags; // 0x24
};

struct Unklb1x004cb7e0Src {
    char pad0[0x30];
    nuvec_s mid_position;
    char pad3c[0x80 - 0x3c];
    nuvec_s dir;
};

struct Unklb1x004cb7e0Obj {
    char pad0[0x1108];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    char pad1114[0x1150 - 0x1120];
    void *collision_target;
    char pad1154[0x130c - 0x1154];
    u32 flags;
};

struct MoveBolt {
    char pad0[0x10];
    f32 speed;    // 0x10
    f32 duration; // 0x14
    char pad18[0x58 - 0x18];
    u64 flags; // 0x58
};

struct MoveBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(MoveObj *object, nuvec_s *origin); // 0x14
    i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction,
                           MoveBolt *bolt); // 0x18
};
struct BoltTypeKw_s;

#define MFO(T, off) (*(T *)((u8 *)object + (off)))
#undef MFO

// FUNCTION: LEGOINDY 0x004c9570
extern "C" void fun_004a5690(void) {
}

// FUNCTION: LEGOINDY 0x004c9b00
void Unk_004c9b00(char *part) {
    *(u32 *)(part + 0x10c) = (*(u32 *)(part + 0x10c) & ~0x4000) | 0x80;
    PartRandomizeSeedsUnk(part);
}

struct MoveUnklb1x_4cc_880Obj {
    void Update();
};

#include "lb1/nu2api/numath/nuinline_unk.h"
#include <stddef.h>
#include <stdlib.h>

void PartStop_Flickerer(PART_s *part);

struct NUGSCN_s;
struct nudisplay_special_s;
struct gameobject_s;
struct GIZMOBLOWUP;
struct PART;
f32 NuVecMag(NUVEC *vec);

struct nuhspecial_s_4c9bc0 {                     // size 0xc
    struct NUGSCN_s *scene;                      // 0x0
    NUMTX *special;                              // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

typedef void (*PART_ACTION)(struct PART *);

typedef void (*PART_MOVE)(struct PART *, f32);

typedef i32 (*PART_DRAW)(struct PART *);

typedef void (*PART_KILL)(struct PART *, i32);

typedef struct PART { // size 0x220

    union { // size 0x40
        NUMTX transform;

        struct {                       // size 0x40
            u8 transform_prefix[0x30]; // 0x000
            NUVEC position;            // 0x030
            f32 transform_m33;         // 0x03c
        };
    }; // 0x000

    NUMTX previous_transform;       // 0x040
    NUVEC velocity;                 // 0x080
    NUVEC collision_min;            // 0x08c
    NUVEC collision_max;            // 0x098
    NUVEC impact_position;          // 0x0a4
    NUVEC impact_normal;            // 0x0b0
    NUVEC guided_target;            // 0x0bc
    NUVEC previous_position;        // 0x0c8
    struct gameobject_s *owner;     // 0x0d4
    struct gameobject_s *recipient; // 0x0d8
    f32 radius;                     // 0x0dc
    f32 glow_radius;                // 0x0e0
    f32 collision_radius;           // 0x0e4
    f32 gravity;                    // 0x0e8
    f32 bounce;                     // 0x0ec
    f32 cutoff_height;              // 0x0f0
    f32 time_of_impact;             // 0x0f4
    f32 time_step;                  // 0x0f8
    f32 scale_time;                 // 0x0fc
    f32 time_remaining;             // 0x100
    f32 initial_time;               // 0x104

    union { // size 0x4
        u32 flags;

        struct {                       // size 0x4
            u32 : 3;                   // 0x108:0
            u32 damage_characters : 1; // 0x108:3 (PART_FLAG_DAMAGE_CHARACTERS)
            u32 : 28;                  // 0x108:4
        };
    }; // 0x108

    union { // size 0x18
        u32 pickup_data[6];
        i32 rotation_parameters[6];
    }; // 0x10c

    /* rotation speeds (x, y, z) and the random spin of the part */
    i32 spin_rates[5];   // 0x124
    u16 rotation_x;      // 0x138
    u16 rotation_y;      // 0x13a
    u16 rotation_z;      // 0x13c
    i16 part_id;         // 0x13e
    u16 unknown_140;     // 0x140
    u8 rotation_axes[2]; // 0x142

    union { // size 0x4
        u32 active;

        struct {                        // size 0x4
            u32 : 1;                    // 0x144:0
            u32 stopped : 1;            // 0x144:1 it has stopped moving
            u32 impact_pending : 1;     // 0x144:2 CastPart found an impact within this step
            u32 : 1;                    // 0x144:3
            u32 impact_on_platform : 1; // 0x144:4 the pending impact is on a platform (platform_id)
            u32 scale_state : 2;        // 0x144:5 1: growing, 2: shrinking
            u32 : 1;                    // 0x144:7
            u32 below_cutoff : 1;       // 0x144:8 fell below its cutoff height
            u32 : 23;                   // 0x144:9
        };
    }; // 0x144

    nuhspecial_s_4c9bc0 special;         // 0x148
    nuhspecial_s_4c9bc0 *source_special; // 0x154
    NUVEC lighting[7];                   // 0x158
    PART_ACTION callback_1ac;            // 0x1ac
    PART_MOVE move_fn;                   // 0x1b0
    PART_ACTION deflect_fn;              // 0x1b4
    PART_ACTION impact_fn;               // 0x1b8
    PART_ACTION collision_fn;            // 0x1bc
    PART_KILL kill_fn;                   // 0x1c0
    PART_ACTION update_fn;               // 0x1c4
    PART_ACTION stop_fn;                 // 0x1c8
    PART_ACTION destroy_fn;              // 0x1cc
    PART_DRAW draw_fn;                   // 0x1d0
    i32 inline_debris_handle;            // 0x1d4
    i32 *debris_handle;                  // 0x1d8
    i32 *lighting_handle;                // 0x1dc
    i32 effect_id_1e0;                   // 0x1e0
    i32 effect_id_1e4;                   // 0x1e4
    f32 trail_rate_a;                    // 0x1e8
    f32 trail_rate_b;                    // 0x1ec
    i32 effect_id_1f0;                   // 0x1f0
    i32 effect_id_1f4;                   // 0x1f4
    i32 effect_id_1f8;                   // 0x1f8
    f32 effect_scale;                    // 0x1fc
    u32 platform_id;                     // 0x200
    u16 damage;                          // 0x204
    i8 player_mask;                      // 0x206
    u8 hostility_group;                  // 0x207
    u8 first_frame;                      // 0x208
    i8 surface_type;                     // 0x209
    u8 flicker_flags;                    // 0x20a
    i8 effect_slot;                      // 0x20b

    union { // size 0x4
        f32 crate_spawn_delay;
        f32 speeder_index; /* the speeder chase bike parts: the KillPartsBikes slot, -1 for none */
    }; // 0x20c

    union { // size 0x4
        u32 user_word;
        struct GIZMOBLOWUP *carried_blowup; /* the blowup the grabber drops (Grabber_Drop) */
    }; // 0x210

    f32 particle_scale; // 0x214

    union { // size 0x4
        u32 force_flags;
        struct GIZMOBLOWUP *supercarry_blowup; /* the carried blowup a thrown part stands for (SuperCarry_Throw) */
    }; // 0x218

    union { // size 0x4
        u32 trail_state;
        f32 reflection_height;
    }; // 0x21c
} PART;

void PlaySfxAndSetVolume(char *, NUVEC *, f32);

// from saga-pc legogame/move.cpp
// FUNCTION: LEGOINDY 0x004c9bc0
void PartImpact_Basketball(PART *part) {
    f32 volume = NuVecMag(&part->velocity);
    if (volume >= 2.5f) {
        volume = 1.0f;
    } else if (volume >= (f64)0.1f) {
        volume = (f32)(((f64)volume - (f64)0.1f) / (f64)2.4f);
    } else {
        return;
    }
    if (volume > 0.0f) {
        PlaySfxAndSetVolume("BBounce", &part->position, volume);
    }
}

// FUNCTION: LEGOINDY 0x004cca60
void PartStop_Poo(PART_s *part) {
    PartStop_Flickerer(part);
    PlaySfx("lego_PLOP", &part->pos);
}

struct Unk4cd9a0Ent {
    char pad0[0x12c];
    i32 f12c;
    char pad130[0x528 - 0x130];
    i32 f528; // 0x528, tractor beam debris effect
};

struct Unklb1x_4cd_9a0Sys {
    char pad0[8];
    Unk4cd9a0Ent *ent;
};

struct PooLevObj {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 pad0f;
};

struct Unk4cd9a0Area {
    u8 pad0[0x7c];
    u8 flags; // 0x7c, bit 0: vehicle area
};
struct GravityLevel;

struct Unklb1x_4cd_9a0World {
    char pad0[0x12c];
    GravityLevel *level; // 0x12c
    Unk4cd9a0Area *area; // 0x130
    char pad134[4];
    Unklb1x_4cd_9a0Sys *sys;
    char pad13c[0x2b04 - 0x13c];
    PooLevObj *lev_objs; // 0x2b04
};

extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct SmartBombPads {
    nupad_s *bound_pad;
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

struct PooGameCharData {
    u8 pad0[0x148];
    u32 flags148; // 0x148
    u8 pad14c[0x21b - 0x14c];
    i8 poo_locator; // 0x21b
};

struct PooTopData {
    u8 pad0[0x24];
    PooGameCharData *game_character; // 0x24
};

struct PooModel {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

struct PooObj {
    u8 pad0[0x50];
    PooModel *model;  // 0x50
    PooTopData *data; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u8 flags_1fc; // 0x1fc
    u8 pad1fd[0x246 - 0x1fd];
    u16 angle; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 on_ground;    // 0x24d
    u8 pad24e[0x98c - 0x24e];
    f32 context_timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 duration; // 0x998
    u8 pad99c[0x9d0 - 0x99c];
    i16 context_anim; // 0x9d0
    u8 pad9d2[0x9db - 0x9d2];
    i8 context; // 0x9db
    u8 pad9dc[0xb98 - 0x9dc];
    numtx_s joint_matrices[16]; // 0xb98
    u8 padf98[0x112c - 0xf98];
    SmartBombPads *pad; // 0x112c
    u8 pad1130[0x1228 - 0x1130];
    f32 volume; // 0x1228
    u8 pad122c[0x162c - 0x122c];
    i16 anim162c; // 0x162c
};

struct PooAddPart {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity; // 0x08
    void *owner;       // 0x0c
    u32 pad10;
    f32 radius;  // 0x14
    f32 radius2; // 0x18
    f32 gravity; // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    i32 id;                // 0x28
    u32 flags;             // 0x2c
    u32 pad30[8];
    void (*stop_fn)(PART_s *part); // 0x50
    u32 pad54;
    i32 (*draw_fn)(PART_s *part); // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step; // 0x9c
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fb4; // 0xb4
    u32 padb8[(0xd4 - 0xb8) / 4];
    u8 fd4; // 0xd4
    u8 padd5;
    u16 padd6;
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

PART_s *AddPart(PooAddPart *params);

i32 ObjHitObj_Flags(GameObject_s *object);

struct BeastView {
    u8 pad0[0x42];
    i16 anim; // 0x42
    u8 pad1[0x50 - 0x44];
    u8 *p50;
    u8 *p54;
    u8 pad2[0x112c - 0x58];
    u8 *p112c;
    u8 pad3[0x1630 - 0x1130];
    u16 a1630;
    u16 a1632;
};

struct Unk4cdfd0Anim {
    char pad0[8];
    u32 f8[1];
};

struct Unklb1x_4cd_fd0Info {
    char pad0[8];
    u32 **anims;
};

struct Unklb1x_4cd_fd0Obj {
    char pad0[8];
    char packet[0x48];
    Unklb1x_4cd_fd0Info *info;
    char pad54[0x10f0];
    i32 f1144;
    char pad1148[0x8c];
    f32 f11d4;
    char plb1x_ad1_1d8[0x3d8];
    u16 f15b0;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unklb1x_4cd_ef0Obj {
    char pad0[0x80];
    f32 v80[3];
    char pad8c[0x200 - 0x8c];
    nuvec_s velocity; // 0x200
    char pad20c[0x244 - 0x20c];
    u16 pitch_angle; // 0x244
    u16 angle_246;
    u16 roll_angle; // 0x248
    char pad24a[0x94c - 0x24a];
    u32 v94c[3];
    char pad958[0x98c - 0x958];
    f32 f98c;
    f32 f990;
    char pad994[0x9db - 0x994];
    u8 b9db;
};

struct SmartBombCharData {
    u8 pad0[4];
    u32 model_flags; // 0x04
};

struct SmartBombObj {
    char pad0[0x54];
    SmartBombCharData *character_data; // 0x54
    char pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u8 flags_1fc; // 0x1fc
    char pad1fd[0x112c - 0x1fd];
    SmartBombPads *pad; // 0x112c
    char pad1130[0x11e8 - 0x1130];
    f32 combo_input_timer; // 0x11e8
    char pad11ec[0x15b0 - 0x11ec];
    i16 id; // 0x15b0
};
struct EXPLOSION;

struct Unklb1x_4cd_9a0Obj {
    char pad0[0x80];
    f32 v80[3];
    char pad8c[0x98 - 0x8c];
    f32 v98[3];
    char padA4[0x1e8 - 0xa4];
    u64 f1e8;
    u64 f1f0;
    char pad1f8[4];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    u8 b24c;
    char pad24d[0x1158 - 0x24d];
    i32 f1158;
    char plb1x_ad1_15c[0x154c - 0x115c];
    f32 f154c;
    char pad1550[0x15c7 - 0x1550];
    i8 b15c7;
};
struct MvAnimlb1x004cab90;
struct Unklb1x004caa70;

struct Unklb1x_4ce_100Model {
    u8 pad0[0xc];
    i32 *action_animations; // 0x0c
    u8 pad10[0x6c - 0x10];
};

struct Unk4ce100CharSys {
    u8 pad0[0x18];
    Unklb1x_4ce_100Model *models; // 0x18
    i16 *model_index;             // 0x1c
};

extern "C" f32 NuFsqrt(f32 f);

struct Unk4ceac0Effect {
    i32 effect; // 0x00
    u8 pad4[0x14 - 4];
};

struct Unklb1x_4cf_e00Info {
    char pad0[0x28];
    f32 f28;
    char pad2c[0x5a - 0x2c];
    u8 b5a;
};

struct Unklb1x_4cf_bb0Sub {
    char pad0[0x14];
    i32 f14;
};

struct Unklb1x_4cf_bb0Res {
    char pad0[0xc];
    Unklb1x_4cf_bb0Sub *p;
};

extern "C" f32 NuFsqrt(f32 f);

f32 NuSinApprox(i32 angle);

struct GravityLevel {
    char pad0[0x64 - 0x0];
    u32 flags; // 0x64
};

struct GravityType {
    char pad0[0xb8 - 0x0];
    f32 gravity; // 0xb8
    char padbc[0xdc - 0xbc];
    f32 jump_hold_duration; // 0xdc
    char pade0[0x13c - 0xe0];
    u32 flags13c; // 0x13c
    char pad140[0x144 - 0x140];
    u32 flags144; // 0x144
    char pad148[0x14c - 0x148];
    u32 flags14c; // 0x14c
    char pad150[0x22b - 0x150];
    i8 hover_fall_mode; // 0x22b
};

struct GravityData {
    char pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    char pad8[0x24 - 0x8];
    GravityType *type; // 0x24
};

struct GravityModel {
    char pad0[0xc - 0x0];
    void **anims; // 0xc
};

struct GravityObj {
    char pad0[0x39 - 0x0];
    u8 anim_blending; // 0x39
    char pad3a[0x3e - 0x3a];
    i16 animation; // 0x3e
    char pad40[0x50 - 0x40];
    GravityModel *model; // 0x50
    GravityData *data;   // 0x54
    char pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    char pad74[0x84 - 0x74];
    f32 collision_y; // 0x84
    char pad88[0xa8 - 0x88];
    f32 scale; // 0xa8
    char padac[0x194 - 0xac];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1ac - 0x1a4];
    f32 origin_y; // 0x1ac
    char pad1b0[0x1fc - 0x1b0];
    u32 flags1fc; // 0x1fc
    char pad200[0x21c - 0x200];
    f32 floor_height; // 0x21c
    f32 water_height; // 0x220
    char pad224[0x24c - 0x224];
    u8 b24c;         // 0x24c
    u8 ground_flags; // 0x24d
    char pad24e[0x24f - 0x24e];
    u8 ground_layer; // 0x24f
    char pad250[0x251 - 0x250];
    i8 surface; // 0x251
    char pad252[0x254 - 0x252];
    u8 draw_result; // 0x254
    char pad255[0x8ac - 0x255];
    f32 contact_y; // 0x8ac
    char pad8b0[0x988 - 0x8b0];
    f32 hover_target_y; // 0x988
    f32 f98c;           // 0x98c
    char pad990[0x9a8 - 0x990];
    GravityObj *force_target; // 0x9a8
    char pad9ac[0x9d0 - 0x9ac];
    u16 action; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    char pad9da[0x9db - 0x9da];
    i8 context; // 0x9db
    char pad9dc[0x9df - 0x9dc];
    u8 jump_kind; // 0x9df
    char pad9e0[0x9e4 - 0x9e0];
    u32 flags9e4; // 0x9e4
    char pad9e8[0x112c - 0x9e8];
    SmartBombPads *pad; // 0x112c
    char pad1130[0x1158 - 0x1130];
    i32 takeover_source; // 0x1158
    char plb1x_ad1_15c[0x1160 - 0x115c];
    GravityObj *p1160; // 0x1160
    i32 i1164;         // 0x1164
    char pad1d40[0x1210 - 0x1168];
    f32 jump_timer; // 0x1210
    char pad1214[0x1224 - 0x1214];
    f32 terrain_offset; // 0x1224
    char pad1228[0x122c - 0x1228];
    f32 fall_recovery_timer; // 0x122c
    char pad1230[0x1244 - 0x1230];
    f32 fall_hover_height; // 0x1244
    char pad1248[0x127c - 0x1248];
    f32 f127c; // 0x127c
    char plb1x_ad1_280[0x130c - 0x1280];
    u32 flags130c; // 0x130c
    char pad1310[0x131c - 0x1310];
    u8 jump_state; // 0x131c
    char pad131d[0x137c - 0x131d];
    i32 i137c; // 0x137c
    char pad1380[0x1410 - 0x1380];
    u8 b1410; // 0x1410
    char pad1411[0x1418 - 0x1411];
    u32 flags1418; // 0x1418
    char pad141c[0x1450 - 0x141c];
    f32 surface_normal_y; // 0x1450
    char pad1454[0x1524 - 0x1454];
    f32 bottom; // 0x1524
    f32 top;    // 0x1528
    char pad152c[0x155c - 0x152c];
    f32 hover_override; // 0x155c
    char pad1560[0x1570 - 0x1560];
    f32 fall_timer; // 0x1570
    char pad1574[0x15b0 - 0x1574];
    u16 character; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1[0x15c2 - 0x15c1];
    u8 movement_mode; // 0x15c2
    char pad15c3[0x15f4 - 0x15c3];
    i32 i15f4; // 0x15f4
};

// FUNCTION: LEGOINDY 0x004d00e0
i32 Unk_004d00e0(void) {
    return 0;
}

struct __declspec(align(16)) Unklb1x_4d1_100VuVec {
    f32 x, y, z, w;

    Unklb1x_4d1_100VuVec(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
        w = 1.0f;
    }

    void Norm() {
        NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
        w = 1.0f;
    }

    Unklb1x_4d1_100VuVec operator*(f32 s) const {
        return Unklb1x_4d1_100VuVec(x * s, y * s, z * s);
    }
};

struct Unklb1x_4d1_100GameChar {
    u8 pad00[0xac];
    f32 walk_speed;       // 0xac
    f32 run_speed;        // 0xb0
    f32 backwards_factor; // 0xb4
    u8 padb8[0xc4 - 0xb8];
    f32 jump_duration; // 0xc4
    u8 padc8[0xd8 - 0xc8];
    f32 velocity_seek_rate; // 0xd8
    u8 paddc[0x108 - 0xdc];
    f32 turn_rate; // 0x108
    f32 f10c;      // 0x10c, turn rate at run speed
    u8 pad110[0x118 - 0x110];
    f32 jump_move_speed_scale; // 0x118
    u8 pad11c[0x130 - 0x11c];
    f32 banking; // 0x130
    f32 f134;    // 0x134, the same for 0x132e in a vehicle area
    u8 pad138[0x13c - 0x138];
    u32 flags13c; // 0x13c
    u8 pad140[0x144 - 0x140];
    u32 flags144; // 0x144
    u32 flags148; // 0x148
    u32 flags14c; // 0x14c
};

struct Unk4d1100CharData {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    Unklb1x_4d1_100GameChar *game_character; // 0x24
};

struct Unk4d1100AnimConfig {
    u8 pad00[4];
    u8 flags; // 0x04, 2 = cycles
};

struct Unklb1x_4d1_100Model {
    u8 pad00[8];
    Unk4d1100AnimConfig **animation_configs; // 0x08
    void **animation_data;                   // 0x0c
};

struct Unklb1x_4d1_100Pad {
    nupad_s *bound_pad; // 0x00
    u32 buttons_held;   // 0x04
    u8 pad08[0x26 - 8];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x54 - 0x2c];
    nuvec_s *operator_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u8 flags5a; // 0x5a
};

// What +0x9bc points at; its type goes with the context.
union Unk4d1100Attached {
    struct {
        u8 pad00[0x28];
        f32 yaw28; // 0x28, degrees
        u8 pad2c[0x34 - 0x2c];
        f32 speed34; // 0x34
        u8 pad38[0x44 - 0x38];
        u8 flags44; // 0x44
    } tube;

    struct {
        u8 pad00[0x40];
        nuvec_s floor_position; // 0x40
    } lever;

    struct {
        u8 pad00[0x76];
        u8 flags76; // 0x76
    } buildit;

    struct {
        u8 pad00[0x58];
        nuvec_s position; // 0x58
    } context6d;

    struct {
        u8 pad00[0x28];
        nuvec_s position; // 0x28
        u8 pad34[0x72 - 0x34];
        u16 state72; // 0x72
    } context64;

    struct {
        u8 pad00[0x9c];
        nuvec_s hook_origin; // 0x9c
        u8 pada8[0xd0 - 0xa8];
        nuvec_s rider_target_position; // 0xd0
        u8 paddc[0xe0 - 0xdc];
        u16 pitch_adjustment; // 0xe0
        u8 pade2[0xe8 - 0xe2];
        u8 flagse8; // 0xe8
    } zipup;
};

struct Unk4d1100Bolt {
    u8 pad00[0x88];
    nuvec_s position; // 0x88
    u8 pad94[0x102 - 0x94];
    u8 active; // 0x102
};

struct Unklb1x_4d1_100Part {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x148 - 0x3c];
    u8 active; // 0x148, 1 = in use
};

struct Unk4d1100Climb {
    u8 pad00[0x14];
    u8 flags14; // 0x14
};

struct Unklb1x_4d1_100Push {
    void *surface; // 0x00
    u8 pad04[0x14 - 4];
    i16 kind14; // 0x14
};

struct Unklb1x_4d1_100Grabber {
    u8 pad00[0x654];
    f32 turn_scale; // 0x654
    u8 pad658[0x680 - 0x658];
    u16 angle_min; // 0x680
    u16 angle_max; // 0x682
    u8 pad684[0x68a - 0x684];
    u16 last_angle; // 0x68a
    u8 pad68c[0x694 - 0x68c];
    u32 flags694; // 0x694
};

struct Unk4d1100Debris {
    u8 pad00[0x1e0];
    i32 effect1e0; // 0x1e0
};

struct Unk4d1100DebrisSys {
    u8 pad00[8];
    Unk4d1100Debris *entries; // 0x08
};

struct Unklb1x_4d1_100World {
    u8 pad00[0x138];
    Unk4d1100DebrisSys *debris; // 0x138
    u8 pad13c[0x4800 - 0x13c];
    Unklb1x_4d1_100Grabber *grabber; // 0x4800
};

struct Unk4d1100Camera {
    u8 pad00[0x11c];
    nuvec_s position; // 0x11c
    u8 pad128[0x1fc - 0x128];
    u16 input_yaw; // 0x1fc
};

struct Unklb1x_4d1_100Level {
    u8 pad00[0x148];
    f32 f148; // 0x148
    f32 f14c; // 0x14c
};

struct Unk4d1100Action {
    u8 pad00[4];
    u32 flags; // 0x04
};

struct Unklb1x_4d1_100Obj {
    u8 pad00[8];
    u8 anim_packet[0x10];  // 0x08
    f32 blend_source_time; // 0x18
    u8 pad1c[0x38 - 0x1c];
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    i16 blend_source_animation; // 0x3a
    u8 pad3c[0x50 - 0x3c];
    Unklb1x_4d1_100Model *character_model; // 0x50
    Unk4d1100CharData *character_data;     // 0x54
    u16 facing_angle;                      // 0x58
    u16 movement_facing_angle;             // 0x5a
    nuvec_s position;                      // 0x5c
    nuvec_s velocity;                      // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u8 pada4[0xac - 0xa4];
    f32 collision_radius; // 0xac
    u8 padb0[0x178 - 0xb0];
    nuvec_s collision_min;  // 0x178
    nuvec_s collision_max;  // 0x184
    nuvec_s upper_position; // 0x190
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x1f8 - 0x1a8];
    u32 flags1f8;               // 0x1f8
    u32 flags1fc;               // 0x1fc
    nuvec_s movement_direction; // 0x200
    u8 pad20c[0x220 - 0x20c];
    f32 water_height; // 0x220
    u8 pad224[0x244 - 0x224];
    u16 pitch_angle;    // 0x244
    u16 movement_angle; // 0x246
    u16 roll_angle;     // 0x248
    u8 pad24a[0x24c - 0x24a];
    i8 player_index; // 0x24c
    u8 ground_flags; // 0x24d
    u8 pad24e[0x251 - 0x24e];
    i8 floor_surface; // 0x251
    u8 pad252[0x257 - 0x252];
    u8 dead; // 0x257
    u8 pad258[0x94c - 0x258];
    nuvec_s external_force;   // 0x94c
    nuvec_s context_position; // 0x958
    f32 f964;                 // 0x964
    f32 f968;                 // 0x968
    u8 pad96c[0x988 - 0x96c];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u8 pad990[0x9a0 - 0x990];
    f32 airborne_action_timer; // 0x9a0
    u8 pad9a4[0x9a8 - 0x9a4];
    void *force_target; // 0x9a8
    u8 pad9ac[0x9bc - 0x9ac];
    Unk4d1100Attached *attached; // 0x9bc
    u8 pad9c0[0x9c8 - 0x9c0];
    u16 saved_pitch; // 0x9c8
    u8 pad9ca[0x9d0 - 0x9ca];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 context_phase;     // 0x9d9
    u8 pad9da;            // 0x9da
    i8 character_context; // 0x9db
    u8 pad9dc;            // 0x9dc
    u8 context_variant;   // 0x9dd
    i8 special_move;      // 0x9de
    u8 movement_state;    // 0x9df
    u8 pad9e0[4];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0x1108 - 0x9e8];
    nuvec_s attack_target_position; // 0x1108
    u8 pad1114[0x112c - 0x1114];
    Unklb1x_4d1_100Pad *pad; // 0x112c
    u8 pad1130[0x1138 - 0x1130];
    Unklb1x_4d1_100Part *incoming_part; // 0x1138
    Unklb1x_4d1_100Part *blocked_part;  // 0x113c
    Unklb1x_4d1_100Part *force_part;    // 0x1140
    Unk4d1100Climb *p1144;              // 0x1144
    u8 pad1148[0x119c - 0x1148];
    Unklb1x_4d1_100Obj *block_attacker; // 0x119c
    Unklb1x_4d1_100Obj *incoming_melee; // 0x11a0
    u8 plb1x_ad1_1a4[0x11a8 - 0x11a4];
    Unk4d1100Bolt *incoming_bolt; // 0x11a8
    Unk4d1100Bolt *blocked_bolt;  // 0x11ac
    u8 plb1x_ad1_1b0[0x11e4 - 0x11b0];
    f32 delayed_turn_timer; // 0x11e4
    u8 pad11e8[0x1220 - 0x11e8];
    f32 directional_seek_multiplier; // 0x1220
    u8 pad1224[0x1254 - 0x1224];
    f32 speed_boost; // 0x1254
    u8 plb1x_ad1_258[0x127c - 0x1258];
    f32 f127c; // 0x127c
    u8 plb1x_ad1_280[0x12f4 - 0x1280];
    u16 delayed_turn_target_angle; // 0x12f4
    u16 force_heading;             // 0x12f6
    u16 current_input_angle;       // 0x12f8
    u8 pad12fa[0x1304 - 0x12fa];
    u16 movement_lean_angle;  // 0x1304
    u16 secondary_lean_angle; // 0x1306
    u16 tertiary_lean_angle;  // 0x1308
    u8 pad130a[0x130c - 0x130a];
    u32 flags130c; // 0x130c
    u8 pad1310[0x1319 - 0x1310];
    u8 block_latch; // 0x1319
    u8 pad131a[0x131c - 0x131a];
    u8 jump_variant_state; // 0x131c
    u8 pad131d[0x132e - 0x131d];
    u16 lean132e; // 0x132e
    u8 pad1330[0x133c - 0x1330];
    f32 seek_scale133c; // 0x133c
    u8 pad1340[0x1350 - 0x1340];
    void *p1350; // 0x1350
    u8 pad1354[0x13c4 - 0x1354];
    nuvec_s *context_target_position; // 0x13c4
    u8 pad13c8[0x1404 - 0x13c8];
    f32 max_y_rot_seek; // 0x1404
    u8 pad1408[0x140c - 0x1408];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u32 flags1414; // 0x1414
    u32 flags1418; // 0x1418
    u8 pad141c[0x1440 - 0x141c];
    nuvec_s target_velocity; // 0x1440
    u8 pad144c[0x1568 - 0x144c];
    f32 animation_speed_multiplier; // 0x1568
    u8 pad156c[0x1578 - 0x156c];
    Unklb1x_4d1_100Push *push1578; // 0x1578
    u8 pad157c[0x15aa - 0x157c];
    u16 previous_movement_angle; // 0x15aa
    u8 plb1x_ad1_5ac[0x15b0 - 0x15ac];
    u16 id15b0; // 0x15b0
    u8 pad15b2[0x15c2 - 0x15b2];
    u8 movement_mode; // 0x15c2
};

// GLOBAL: LEGOINDY 0x009c4638
extern nuvec_s *ForceBackPos;
struct WORLDINFO_s;
struct Unklb1x_5d7_ee0Node;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

extern "C" f32 NuFsqrt(f32 f);

i32 NuAtan2D(f32 dx, f32 dy);

struct BeastWalkChar {
    u8 pad00[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
};

struct BeastWalkCharData {
    u8 pad00[0x24];
    BeastWalkChar *game_character; // 0x24
};

struct BeastWalkView {
    u8 pad00[0x54];
    BeastWalkCharData *character_data; // 0x54
    u8 pad58[0x112c - 0x58];
    Unklb1x_4d1_100Pad *pad; // 0x112c
};

#define WORLD_4D1100 ((Unklb1x_4d1_100World *)WORLD)
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <stdlib.h>
struct WORLDINFO_s;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct GameObject_s;

// FUNCTION: LEGOINDY 0x004d6e70
i32 Unk_004d6e70(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}
struct GameObject_s;

struct DragWorld {
    char pad0[0x130];
    char *area;
};

extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

void DropInOutCode(GameObject_s *o);

void ApplyGravity(void *o, f32 *a, f32 b, f32 c, f32 *d);
struct BoltTypeKw_s;

struct MoveVehBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
    void (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                            BoltTypeKw_s *bolt); // 0x18
};

struct MoveVehCInfoEntry {
    u64 pad0;
    u64 flags; // 0x08
};

struct MoveVehBladeInfo {
    i16 glow; // 0x02 from table start
    i16 hit_effect;
    i16 effect_6;
    i16 effect_8;
    u8 colour[3];
    u8 padb[5];
};

#define OF(T, off) (*(T *)(object + (off)))
struct Unklb1x_4c6_fa0Obj;
struct MovePart;
struct nupad_s;
extern char *player;

void PartRandomizeSeedsUnk(char *p);

void *FUN_005dbd90(char *object, nuvec_s *position, f32 radius, i32 flags, f32 range);

void PlaySfx(char *name, nuvec_s *position);
struct PART_s;
struct JObj;
struct FlagView;
struct Unklb1x_5d7_ee0Node;

struct Unklb1x004d6360Special {
    u32 words[4];
};

extern AddPartParams Default_ADDPART;

void Unk_004c9b00(char *part);

PART_s *AddPart(AddPartParams *parameters);

i32 ObjHitObj_Flags(GameObject_s *object);

struct GameDebrisEntry {
    i32 effect;
    char pad4[0x10];
};

struct GameDebrisSys {
    char pad0[8];
    GameDebrisEntry *entries; // 0x08
};

// The game's own character data (character_data + 0x24).
struct Unklb1x004d6360GameChar {
    char pad0[0xb0];
    f32 run_speed; // 0xb0
    char padb4[0x13c - 0xb4];
    u32 flags_13c;
    char pad140[4];
    u32 flags_144;
    char pad148[4];
    u32 flags_14c;
    char pad150[0x178 - 0x150];
    u32 spark_joints; // 0x178: one bit per point of interest
    char pad17c[0x1f4 - 0x17c];
    i8 streak_colours[4];
    i8 streak_joints[4][2];
    u8 streak_times[4];
    char pad204[0x210 - 0x204];
    i8 foot_joints[2]; // 0x210
    i8 rocket_joint;   // 0x212
};

struct Unk004d6360CharData {
    char pad0[4];
    u32 model_flags;
    char pad8[0x24 - 8];
    Unklb1x004d6360GameChar *game_character;
};

struct Unk004d6360Anim {
    char pad0[0xa];
    i8 locator;
};

struct Unklb1x004d6360Model {
    char pad0[8];
    Unk004d6360Anim **animations;
    char padc[8];
    void *points_of_interest[20]; // 0x14
};

#define GAMECHAR (OF(Unk004d6360CharData *, 0x54)->game_character)
#define POI(joint) (OF(Unklb1x004d6360Model *, 0x50)->points_of_interest[joint])
#define LOCATOR(joint) (((NUMTX *)(object + 0xb98))[joint])
#define LOCATOR_POS(joint) (*(nuvec_s *)&LOCATOR(joint).m30)
#define DEBRIS_SYS (*(GameDebrisSys **)((char *)WORLD + 0x138))
#define DEBRIS_EFFECT(index) (DEBRIS_SYS->entries[index].effect)
#define LEVEL_OBJECTS (*(Unklb1x004d6360Special **)((char *)WORLD + 0x2b04))
struct StreakObj;

struct PlayerPad {
    u32 pad0;
    u32 lo;
    u32 hi;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct VehCharData {
    char pad0[0x13c];
    u32 flags; // 0x13c
    char pad140[0x240 - 0x140];
};

struct VehJoint {
    f32 rotation_x, rotation_y, rotation_z;
    char pad0c[0x24];
    u8 joint_index; // 0x30
    u8 flags;       // 0x31
    char pad32[2];
};

void DropInOutCode(GameObject_s *o);
struct EXPLOSION;

#define VEH_DATA (*(char **)(OF(char *, 0x54) + 0x24))

#define VEH_JOINT ((VehJoint *)(object + 0x1470))
#undef VEH_JOINT
#undef VEH_DATA

i32 NuAtan2D(f32 x, f32 z);

void DropInOutCode(GameObject_s *o);

// FUNCTION: LEGOINDY 0x004d91d0
void Move_BARMAN(GameObject_s *object) {
    DropInOutCode(object);
    ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
}

struct Unk4d9290Cfg {
    char pad0[0x1ae];
    i16 f1ae;
    char pad1[0x233 - 0x1b0];
    u8 f233;
};

struct Unk4d9290A {
    char pad0[0x18];
    i32 f18;
    char pad1[0x24 - 0x1c];
    Unk4d9290Cfg *c;
};

struct Unklb1x_4d9_290 {
    char pad0[0x54];
    Unk4d9290A *a;
    char pad1[0x1308 - 0x58];
    u16 f1308;
    char pad2[0x1312 - 0x130a];
    u8 f1312;
    char pad3[0x15c9 - 0x1313];
    u8 f15c9;
};

#define SHOOT_CONFIG (*(char **)(OF(char *, 0x54) + 0x24))
#define SHOOT_HAS_ANIM(anim) ((*(void ***)(OF(char *, 0x50) + 0xc))[anim] != NULL)

#undef SHOOT_HAS_ANIM
#undef SHOOT_CONFIG
