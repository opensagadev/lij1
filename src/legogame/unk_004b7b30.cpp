// legogame/unk_004b7b30.cpp: ported from lb1.
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 ForceThrowSpeed = 5.0f;
f32 g_unk00916740 = -0.5f;
f32 g_unk00916744 = 1.0f;
f32 g_unk00916748 = -2.5f;
f32 g_unk0091674c = 2.5f;
f32 ForcePush_Speed = 2.5f;
f32 g_unk00916754 = 0.1f;
f32 g_unk00916758 = 1.2f;
f32 g_unk0091675c = 0.02f;
f32 g_unk00916760 = 0.1f;
f32 g_unk00916764 = 0.01f;
f32 g_unk00916768 = 0.1f;
f32 g_unk0091676c = 1.2f;
f32 g_unk00916770 = 5.0f;
f32 g_unk00916774 = 15.0f;
f32 g_unk00916778 = 25.0f;
f32 g_unk0091677c = 35.0f;
f32 g_unk00916780 = 0.5f;
f32 g_unk00916784 = 0.25f;
f32 g_unk00916788 = 8.0f;
f32 g_unk0091678c = 1.0f;
f32 g_unk00916790 = 1.0f;
f32 g_unk00916794 = -35.0f;
nuvec_s g_unk00916798 = {0.2f, 0.0f, 0.2f};
f32 g_unk00917ebc = 0.2f;
f32 g_unk009180c8 = 0.2f;
f32 g_unk009180cc = -0.25f;
f32 g_unk009180d0 = 0.2f;
f32 g_unk009180d4 = 20.0f;
f32 g_unk009180d8 = 0.01f;
i32 g_unk009180dc = 3;
i32 g_unk009180e0 = 5;
i32 g_unk009180e4 = 15;
i32 g_unk009180e8 = 15;
f32 g_unk009180ec = 8.0f;
f32 g_unk009180f4 = 10.0f;
i32 g_unk009180f8 = 30;
f32 g_unk009180fc = 6.0f;
f32 g_unk00918100 = 3.0f;
f32 g_unk00918104 = 2.0f;
extern "C" {
    f32 CombatReactionHorizontalScale = 1.5f;
    f32 CombatReactionVerticalScale = 2.0f;
}
i32 g_unk0091813c = 1;
f32 g_unk00918140 = 0.2f;
f32 g_unk00918144 = 0.1f;
f32 g_unk00918148 = 4.0f;
f32 g_unk0091814c = 3.0f;
f32 ForceGlowRadiusMultiplier = 1.125f;
f32 g_unk00918178 = 2.0f;
f32 g_unk00918184 = -2.0f;
f32 g_unk00918188 = -0.4f;
f32 g_unk0091818c = 1.0f;
f32 g_unk00918190 = 10.0f;
f32 g_unk00918194 = 10.0f;
f32 g_unk00918198 = 50.0f;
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
    u32 pad0[19];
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
    u8 pad0[0x4 - 0x0];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u8 padc[0x50 - 0xc];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u8 pada4[0x17c - 0xa4];
    f32 unknown_17c; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 collision_max_y; // 0x188
    u8 pad18c[0x1dc - 0x18c];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u8 pad204[0x208 - 0x204];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x21c - 0x20c];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u8 pad224[0x246 - 0x224];
    u16 movement_angle; // 0x246
    u8 pad248[0x24c - 0x248];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e[0x24f - 0x24e];
    u8 floor_surface; // 0x24f
    u8 pad250[0x253 - 0x250];
    u8 water_intersects; // 0x253
    u8 pad254[0x257 - 0x254];
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259[0x364 - 0x259];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u8 pad36c[0x374 - 0x36c];
    JNearest *ai_opponent; // 0x374
    u8 pad378[0x871 - 0x378];
    i8 sock_index; // 0x871
    u8 pad872[0x878 - 0x872];
    nuvec_s sock_midpoint; // 0x878
    u8 pad884[0x894 - 0x884];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898[0x89a - 0x898];
    u8 candidate_count; // 0x89a
    u8 pad89b[0x8a8 - 0x89b];
    f32 unknown_8a8; // 0x8a8
    u8 pad8ac[0x8b0 - 0x8ac];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u8 pad8c0[0x958 - 0x8c0];
    nuvec_s ai_update_position; // 0x958
    u8 pad964[0x968 - 0x964];
    f32 f968; // 0x968
    u8 pad96c[0x978 - 0x96c];
    f32 f978; // 0x978
    u8 pad97c[0x988 - 0x97c];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u8 pad990[0x994 - 0x990];
    JObj *force_target;   // 0x994
    f32 context_duration; // 0x998
    u8 pad99c[0x9ac - 0x99c];
    u32 blowup_target; // 0x9ac
    u32 b9b0;          // 0x9b0
    u8 pad9b4[0x9bc - 0x9b4];
    JTube *attached_tube; // 0x9bc
    u8 pad9c0[0x9c5 - 0x9c0];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9ca - 0x9c6];
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce[0x9d0 - 0x9ce];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d5 - 0x9d2];
    u8 turn_direction; // 0x9d5
    u8 pad9d6[0x9d7 - 0x9d6];
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da[0x9dd - 0x9da];
    u8 b9dd; // 0x9dd
    u8 pad9de[0x9df - 0x9de];
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1[0x9e4 - 0x9e1];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0xb68 - 0x9e8];
    u32 glow_pending; // 0xb68
    u8 padb6c[0xb78 - 0xb6c];
    f32 glow_radius; // 0xb78
    u8 padb7c[0xb83 - 0xb7c];
    u8 glow_pending_kind; // 0xb83
    u8 padb84[0x1098 - 0xb84];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 plb1x_ad1_0e0[19];        // 0x10e0
    JPad *pad;
    u8 pad1130[0x1138 - 0x1130];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u8 pad1140[0x1144 - 0x1140];
    struct JHeld *held; // 0x1144
    u8 pad1148[0x1158 - 0x1148];
    JObj *takeover_source;  // 0x1158
    u32 plb1x_ad1_15c[16];  // 0x115c
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 plb1x_ad1_1b0[2];   // 0x11b0
    u32 p11b8;              // 0x11b8
    u32 plb1x_ad1_1bc[3];   // 0x11bc
    f32 f11c8;              // 0x11c8
    u8 pad11cc[0x11e4 - 0x11cc];
    f32 f11e4; // 0x11e4
    u8 pad11e8[0x1254 - 0x11e8];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 plb1x_ad1_25c[3];    // 0x125c
    f32 boundary_turn_timer; // 0x1268
    u8 pad126c[0x1288 - 0x126c];
    u32 flags_130c; // 0x1288
    u8 pad128c[0x12f8 - 0x128c];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u8 pad1300[0x1304 - 0x1300];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a[0x1310 - 0x130a];
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b[0x131c - 0x131b];
    u8 b131c; // 0x131c
    u8 pad131d[0x1325 - 0x131d];
    u8 in_narrow_socket; // 0x1325
    u8 pad1326[0x1328 - 0x1326];
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a[0x132e - 0x132a];
    u16 lean_angle_132e; // 0x132e
    u8 pad1330[0x1340 - 0x1330];
    f32 turn_seek; // 0x1340
    u8 pad1344[0x13ec - 0x1344];
    f32 run_speed_override; // 0x13ec
    u8 pad13f0[0x140c - 0x13f0];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u8 pad141c[0x1420 - 0x141c];
    u8 use_action; // 0x1420
    u8 pad1421[0x1440 - 0x1421];
    nuvec_s target_velocity; // 0x1440
    u8 pad144c[0x155c - 0x144c];
    f32 hover_height_override; // 0x155c
    u8 pad1560[0x159c - 0x1560];
    u16 w159c; // 0x159c
    u8 pad159e[0x15aa - 0x159e];
    u16 previous_movement_angle; // 0x15aa
    u32 plb1x_ad1_5ac[1];        // 0x15ac
    i16 id;                      // 0x15b0
    u8 pad15b2[0x15c2 - 0x15b2];
    u8 movement_mode; // 0x15c2
    u8 pad15c3[0x15fc - 0x15c3];
    JPull *pull; // 0x15fc
    u8 pad1600[0x1608 - 0x1600];
    nuvec_s launch_origin; // 0x1608
    u8 pad1614[0x1640 - 0x1614];
    u16 jump_anim; // 0x1640
    u8 pad1642[0x1648 - 0x1642];
};

struct __declspec(align(16)) VuVec_4b7b30 {
    f32 x, y, z, w;

    VuVec_4b7b30() {
    }

    VuVec_4b7b30(const nuvec_s &v);
    f32 Length() const;
    f32 Dot(const VuVec_4b7b30 &o) const;
    VuVec_4b7b30 operator-(const VuVec_4b7b30 &o) const;
    VuVec_4b7b30 operator*(f32 s) const;
    void NormaliseXYZ();
};

struct Vec4Rot_lb1x_492_b00 {
    f32 x, y, z, w;
    Vec4Rot_lb1x_492_b00 *Rot(const Vec4Rot_lb1x_492_b00 *o);
};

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

inline VuVec_4b7b30::VuVec_4b7b30(const nuvec_s &v) {
    f32 vy = v.y;
    f32 vz = v.z;
    x = v.x;
    y = vy;
    z = vz;
    w = 1.0f;
}

inline f32 VuVec_4b7b30::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

inline VuVec_4b7b30 VuVec_4b7b30::operator-(const VuVec_4b7b30 &o) const {
    VuVec_4b7b30 out;
    out.x = x - o.x;
    out.y = y - o.y;
    out.z = z - o.z;
    return out;
}

inline void VuVec_4b7b30::NormaliseXYZ() {
    NuVec4NormInline(&x, &x);
}

struct ThisRet {
    void *Self();
};

f32 Unk_InlineUser_004b7bf0(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_004b7c10(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

void Unk_InlineUser_004b7d20(f32 *m, i32 a) {
    NuMtxRotateXInline(m, a);
}

void Unk_InlineUser_004b7e20(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

void Unk_InlineUser_004b7f20(f32 *m, i32 a) {
    NuMtxRotateZInline(m, a);
}

f32 InverseLerpFactor(f32 a, f32 b, f32 c) {
    if (b != c) {
        return (a - b) / (c - b);
    }
    if (c > 0.0f) {
        return a / c;
    }
    return 1.0f;
}

extern i32 VehicleArea;

struct JObj_4b8080 {
    u32 pad0[1];
    JCreature *creature;
    u32 anim_packet[1];
    u32 padc[17];
    JModel *character_model;
    JCharData *character_data;
    u16 movement_facing_angle;
    u16 facing_angle;
    nuvec_s position;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u32 pad74[3];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u32 pada4[54];
    f32 unknown_17c;
    u32 pad180[2];
    f32 collision_max_y;
    u32 pad18c[20];
    f32 unknown_1dc;
    f32 unknown_1e0;
    u32 pad1e4[5];
    u32 flags_1f8;
    u32 flags_1fc;
    f32 movement_direction_x;
    u32 pad204[1];
    f32 movement_direction_z;
    u32 pad20c[4];
    f32 unknown_21c;
    f32 water_height;
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle;
    u32 pad248[1];
    u8 player_index;
    u8 b24d;
    u8 pad24e;
    u8 floor_surface;
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects;
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;
    u8 origin_joint_ready;
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;
    f32 nearest_opponent_metric;
    u32 pad36c[2];
    JNearest *ai_opponent;
    u32 pad378[318];
    u8 pad870;
    i8 sock_index;
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint;
    u32 pad884[4];
    u16 sock_pitch;
    u16 sock_heading;
    u8 pad898;
    u8 pad899;
    u8 candidate_count;
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8;
    u32 pad8ac[1];
    f32 unknown_8b0;
    f32 contact_normal_x;
    f32 unknown_8b8;
    f32 contact_normal_z;
    u32 pad8c0[38];
    nuvec_s ai_update_position;
    u32 pad964[1];
    f32 f968;
    u32 pad96c[3];
    f32 f978;
    f32 f988;
    f32 context_timer;
    u32 pad990[2];
    f32 context_duration;
    u32 pad99c[1];
    JObj_4b8080 *force_target;
    u32 blowup_target;
    u32 b9b0;
    u32 pad9b4[2];
    JTube *attached_tube;
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle;
    u16 w9cc;
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation;
    u8 pad9d4;
    u8 turn_direction;
    u8 pad9d6;
    u8 landing_followup;
    u8 combo_stage;
    u8 context_phase;
    u8 pad9da;
    u8 character_context;
    u8 pad9dc;
    u8 b9dd;
    u8 pad9de;
    u8 b9df;
    u8 b9e0;
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags;
    u32 pad9e8[95];
    u32 glow_pending;
    u32 padb6c[3];
    f32 glow_radius;
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind;
    u32 padb84[325];
    u8 vehicle_orientation[0x40];
    f32 current_speed_mul;
    f32 current_speed_bias;
    u32 pad10e0[19];
    JPad *pad;
    u32 pad1130[2];
    void *incoming_part;
    void *blocked_part;
    u32 pad1140[1];
    struct JHeld *held;
    u32 pad1148[4];
    JObj_4b8080 *takeover_source;
    u32 pad115c[16];
    JObj_4b8080 *block_attacker;
    JObj_4b8080 *incoming_melee;
    JObj_4b8080 *incoming_special;
    JBolt *incoming_bolt;
    void *blocked_bolt;
    u32 pad11b0[2];
    u32 p11b8;
    u32 pad11bc[3];
    f32 f11c8;
    u32 pad11cc[6];
    f32 f11e4;
    u32 pad11e8[27];
    f32 speed_boost;
    f32 thrust_effect_scale;
    u32 pad125c[3];
    f32 boundary_turn_timer;
    u32 pad126c[35];
    u16 current_input_angle;
    u16 previous_boundary_angle;
    u16 w12fc;
    u16 alternate_animation;
    u32 pad1300[1];
    u16 lean_angle_1304;
    i16 lean_angle_1306;
    u16 lean_angle_1308;
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;
    u32 flags_1310;
    u8 effect_noise[4];
    u8 blocked_attack_stage;
    u8 block_latch;
    u8 b131a;
    u8 pad131b;
    u8 b131c;
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket;
    u8 pad1326;
    u8 pad1327;
    u8 b1328;
    u8 b1329;
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e;
    u32 pad1330[4];
    f32 turn_seek;
    u32 pad1344[7];
    f32 run_speed_override;
    u32 pad13f0[7];
    u32 flags_140c;
    u32 flags_1410;
    u32 flags_1414;
    u32 flags_1418;
    u32 pad141c[1];
    u8 use_action;
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity;
    u32 pad144c[68];
    f32 hover_height_override;
    u32 pad1560[15];
    u16 w159c;
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle;
    u32 pad15ac[1];
    i16 id;
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0;
    u8 pad15c1;
    u8 movement_mode;
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull;
    u32 pad1600[2];
    nuvec_s launch_origin;
    u32 pad1614[11];
    u16 jump_anim;
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

// from lb1 legogame/move_unk.cpp
static i32 FUN_004b8080(JObj_4b8080 *object) {
    nuvec_s direction;
    f32 delta;
    f32 threshold;
    f32 delta_x;
    f32 delta_z;
    if (VehicleArea != 0 || (object->flags_1fc & 0x80) == 0) {
        return 0;
    }
    if (object->character_context == 0 && object->context_timer < object->character_data->game_character->jump_duration * 0.5) {
        return 0;
    }
    if (!(object->pad->input_magnitude > 0.0f) && object->velocity_x == 0.0f && object->velocity_z == 0.0f) {
        return 0;
    }
    if ((object->b24d & 2) != 0 || object->unknown_15c0 == 0) {
        return 0;
    }
    if (!(object->unknown_8b8 > NuSinApprox(0x8000)) || !(object->unknown_8b8 < NuSinApprox(0x6000))) {
        return 0;
    }
    delta = object->unknown_17c - object->unknown_21c;
    threshold = object->unknown_1e0 / (f64)0.21f;
    if (!(delta > threshold * (f64)0.035f)) {
        return 0;
    }
    if (object->pad->input_magnitude > 0.0f) {
        NuVecRotateY(&direction, &v001, object->facing_angle);
    } else {
        direction.x = object->velocity_x;
        direction.y = 0.0f;
        direction.z = object->velocity_z;
        NuVecNorm(&direction, &direction);
    }
    delta_x = object->unknown_8b0 - object->position.z;
    delta_z = object->unknown_8a8 - object->position.x;
    return delta_x * direction.z + delta_z * direction.x > 0.0;
}

// from lb1 legogame/move_unk.cpp
i32 FUN_004b8270(JObj *object) {
    if (object->character_context == 0x42) {
        return 1;
    }
    if (object->character_context == 0x1c) {
        JObj *holder = object->force_target;
        if (holder != NULL && (holder->flags_130c & 0x100) != 0) {
            return 1;
        }
    }
    return object->character_context == 0x71;
}

struct JumpLinkView {
    char pad0[0x1160];
    i32 f1160;
    i32 f1164;
    i32 f1168;
    i32 f116c;
};
struct TurnView;

struct AvgView {
    u8 pad0[0x1fc - 0x0];
    u8 b1fc;
    u8 pad1fd[0x10c0 - 0x1fd];
    f32 f10c0;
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
    u64 flags; // 0x08
};

struct VehicleSplines {
    u8 pad0[0x40];
    struct nugspline_s *outside; // 0x40
    struct nugspline_s *inside;  // 0x44
};

struct VehicleWorld {
    u8 pad0[0x120 - 0x0];
    i32 level_idx; // 0x120
    u8 pad124[0x12c - 0x124];
    LEVELDATA_s *current_level; // 0x12c
    void *area;                 // 0x130
    u8 pad134[0x299c - 0x134];
    void *sock_sys; // 0x299c
    u8 pad29a0[0x2ad4 - 0x29a0];
    VehicleSplines *splines; // 0x2ad4
};

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.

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
    u8 pad0[0x58 - 0x0];
    i16 s58;
    u8 pad5a[0x80 - 0x5a];
    nuvec_s pos80;
    u8 pad8c[0x246 - 0x8c];
    i16 s246;
    u8 pad248[0xb98 - 0x248];
    char mtx[0x1160 - 0xb98];
    void *link;
    i32 state;
    i32 f1168;
    i32 f116c;
    nuvec_s v1170;
    u8 pad117c[0x150c - 0x117c];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

struct V3I {
    i32 x, y, z;
};

struct SetupView {
    u8 pad0[0x5c - 0x0];
    V3I pos;
    u8 pad68[0x958 - 0x68];
    V3I v958;
    u8 pad964[0x9c3 - 0x964];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 b9c5;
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
    u8 pad0[0x2ad4 - 0x0];
    TurnAreaSplines *splines; // 0x2ad4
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

struct JumpAnimData {
    u8 pad0[0x68 - 0x0];
    f32 jump_speed;
    u8 pad6c[0x1a0 - 0x6c];
    u8 mode;
};

struct JumpAnim {
    char pad0[0x24];
    JumpAnimData *data;
};

struct JumpObj {
    u8 pad0[0x54 - 0x0];
    JumpAnim *anim;
    u8 pad58[0x6c - 0x58];
    f32 speed;
    u8 pad70[0x9c5 - 0x70];
    u8 state;
    u8 pad9c6[0x11cc - 0x9c6];
    f32 timer;
    u8 pad11d0[0x1298 - 0x11d0];
    u8 jumping;
    u8 pad1299[0x129c - 0x1299];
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
struct PART_s;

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
    u8 pad0[0x54 - 0x0];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x13c];
            u32 f13c;
        } *p24;
    } *p54;

    u8 pad58[0x150c - 0x58];
    u16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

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
    u8 pad0[0xf0 - 0x0];
    u32 flags13c; // 0xf0
    u8 padf4[0xfc - 0xf4];

    union {
        u32 flags148;

        struct {
            u32 : 29;
            u32 rail_fighter : 1;
        };
    };

    u32 flags14c; // 0x100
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
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x39 - 8]; // 0x08
    u8 anim_blending;         // 0x39
    u8 pad3a[0x50 - 0x3a];
    PunchModel *model; // 0x50
    PunchData *data;   // 0x54
    u8 pad58[0x5a - 0x58];
    u16 movement_angle; // 0x5a
    u8 pad5c[0x1fc - 0x5c];

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 player : 1;
        };
    };

    u8 pad200[0x24d - 0x200];
    u8 ground_flags; // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 draw_result; // 0x254
    u8 pad255[0x94c - 0x255];

    union {
        PunchMove move;

        struct {
            char pad94c[0x9db - 0x94c];
            i8 context;
        };
    };

    u8 pad9e8[0x10f8 - 0x9e8];
    f32 f10f8; // 0x10f8
    u8 pad10fc[0x1114 - 0x10fc];
    PunchPad *pad; // 0x1114
    u8 pad1118[0x1130 - 0x1118];
    char *p1130; // 0x1130
    u8 pad1134[0x11c0 - 0x1134];
    f32 quick_shoot_timer; // 0x11c0
    u8 pad11c4[0x1288 - 0x11c4];
    u32 flags130c; // 0x1288

    union {
        u32 flags1310;

        struct {
            u32 weapon_out : 1;
        };
    };

    u8 pad1290[0x1299 - 0x1290];
    u8 b1299; // 0x1299
    u8 pad129a[0x12a7 - 0x129a];
    i8 combo_style; // 0x12a7
    u8 pad12a8[0x137c - 0x12a8];
    u32 flags1418; // 0x137c
    u8 pad1380[0x1384 - 0x1380];
    u8 use_action; // 0x1384
    u8 pad1385[0x150c - 0x1385];
    i16 character; // 0x150c
    u8 pad150e[0x151d - 0x150e];
    u8 b151d; // 0x151d
    u8 pad151e[0x1529 - 0x151e];
    u8 attack_override; // 0x1529
    u8 pad152a[0x152c - 0x152a];
};

#undef O
#undef R
#undef CLS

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

// Player/creature fields the sabre (weapon) streak code reads.
struct StreakModel {
    u32 pad0[5];
    void *poi[0x40]; // 0x14
};

struct StreakData {
    u8 pad0[0x54 - 0x0];
    f32 walk_speed; // 0x54
    f32 run_speed;  // 0x58
    u8 pad5c[0xf0 - 0x5c];
    u32 flags_13c; // 0xf0
    u8 padf4[0x200 - 0xf4];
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
    u8 pad0[0x39 - 0x0];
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
    u32 in_use : 1;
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
    u8 pad258[0x998 - 0x258];
    void *blowup_target; // 0x998
    u8 pad99c[0x9ba - 0x99c];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c2 - 0x9bc];
    u8 combo_stage;   // 0x9c2
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state; // 0x9c8
    u8 pad9c9[0xb80 - 0x9c9];
    StreakMatrix locator_matrices[0x15]; // 0xb80
    u8 pad10c0[0x1114 - 0x10c0];
    StreakPad *pad; // 0x1114
    u8 pad1118[0x1164 - 0x1118];
    struct Unklb1x_5d7_ee0Node *streaks[4][2]; // 0x1164
    u8 pad1184[0x11a4 - 0x1184];
    f32 weapon_scale; // 0x11a4
    f32 pad11a8;
    f32 sabre_collision_radius; // 0x11ac
    u8 pad11b0[0x129a - 0x11b0];
    u8 sabre_flags;  // 0x129a
    u8 sabre_damage; // 0x129b
    u8 pad129c[0x12ac - 0x129c];
    i8 blade_states[4]; // 0x12ac
    u8 pad12b0[0x1370 - 0x12b0];
    u32 flags_140c; // 0x1370
    u8 pad1374[0x1378 - 0x1374];
    u32 flags_1414; // 0x1378
    u8 pad137c[0x1384 - 0x137c];
    u8 use_action; // 0x1384
    u8 pad1385[0x14ac - 0x1385];
    f32 reflection_height; // 0x14ac
    u8 pad14b0[0x150c - 0x14b0];
    i16 id; // 0x150c
    u8 pad150e[0x151d - 0x150e];
    u8 use_model_origin; // 0x151d
    u8 pad151e[0x151f - 0x151e];
    u8 reflection_enabled; // 0x151f
    u8 pad1520[0x15b0 - 0x1520];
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
    u8 pad0[0xe8 - 0x0];
    i16 sfx; // 0xe8
};
struct Unklb1x_5d7_ee0Node;
struct PART_s;

struct BladeColour {
    u8 pad0[6];
    u8 colour[3];
    u8 pad9[7];
};

struct StreakConfig {
    u8 pad0[0x188 - 0x0];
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

struct MvInner {
    u8 pad0[0xf0 - 0x0];
    u8 b0f0;
    u8 padf1[0xf8 - 0xf1];
    u32 f0f8;
};

struct MvLink {
    char pad0[4];
    u32 f4;
    char pad8[0x24 - 8];
    MvInner *p24;
};

struct MvObj {
    u8 pad0[0x54 - 0x0];
    MvLink *p54;
    u8 pad58[0x1fc - 0x58];
    u32 f1fc;
    u8 pad200[0x24c - 0x200];
    u8 b24c;
    u8 pad24d[0x257 - 0x24d];
    u8 b257;
    u8 pad258[0x1370 - 0x258];
    u32 f1370;
};

struct MvFaceTarget {
    char pad0[0x9db];
    u8 b9db;
    char pad9dc[0x130c - 0x9dc];
    u32 f130c;
};

struct MvFaceObj {
    u8 pad0[0x5a - 0x0];
    u16 f5a;
    u8 pad5c[0x68 - 0x5c];
    f32 f68;
    u8 pad6c[0x70 - 0x6c];
    f32 f70;
    u8 pad74[0x994 - 0x74];
    MvFaceTarget *p994;
    u8 pad998[0x9c8 - 0x998];
    u8 b9c8;
};

struct MvPair {
    u8 pad0[0x994 - 0x0];
    MvFaceTarget *p994;
    u8 pad998[0x9c5 - 0x998];
    u8 b9c5;
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 b9c8;
};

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

struct MoveObjectSys {
    char pad0[8];
    u64 line_of_sight[1]; // 0x08
};

typedef numtx_s MoveMtx;

struct MoveGameCam {
    char pad0[0xb8];
    MoveMtx render_mtx; // 0xb8
};

struct MoveNuCam {
    char pad0[0x30];
    nuvec_s translation; // 0x30
};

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
    u8 pad0[0x64 - 0x0];
    f32 hover_height; // 0x64
    u8 pad68[0xf0 - 0x68];
    u32 flags_13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144; // 0xf8
    u32 flags_148; // 0xfc
    u8 pad100[0x172 - 0x100];
    i8 aim_locator; // 0x172
    u8 pad173[0x194 - 0x173];
    i8 rocket_locator; // 0x194
    u8 pad195[0x196 - 0x195];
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
    u8 pad0[0x8 - 0x0];
    MoveAnimPacket anim_packet; // 0x08
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    u8 pad3a[0x3e - 0x3a];
    u16 animation_index; // 0x3e
    u8 pad40[0x42 - 0x40];
    i16 requested_animation; // 0x42
    u8 pad44[0x50 - 0x44];
    MoveModel *model;              // 0x50
    MoveCharacter *character_data; // 0x54
    u16 facing_angle;              // 0x58
    u16 move_angle;                // 0x5a
    nuvec_s position;              // 0x5c
    f32 velocity_x;                // 0x68
    f32 velocity_y;                // 0x6c
    f32 velocity_z;                // 0x70
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 f188; // 0x188
    u8 pad18c[0x194 - 0x18c];
    f32 upper_y; // 0x194
    u8 pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    u8 pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0

    union {
        u8 flags_1f8;
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc;

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1;
            u32 mid : 4;
            u32 character : 1;
        } b1fc;
    };

    u8 pad200[0x24c - 0x200];
    i8 player_index;          // 0x24c
    u8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    u8 pad24f[0x254 - 0x24f];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x259 - 0x258];
    u8 object_id; // 0x259
    u8 pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y; // 0x8b8
    u8 pad8bc[0x94c - 0x8bc];
    f32 external_force_x; // 0x94c
    f32 external_force_y; // 0x950
    f32 external_force_z; // 0x954
    u8 pad958[0x97c - 0x958];
    f32 context_hover_target_y; // 0x97c
    f32 context_timer;          // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x994 - 0x98c];
    MoveObj *force_target; // 0x994
    u8 pad998[0x9a8 - 0x998];
    MoveGlowPart *force_throw_part; // 0x9a8
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];

    union {
        u8 character_context;
        i8 context_id;
    };

    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state; // 0x9c8
    u8 pad9c9[0x9cb - 0x9c9];
    i8 hit_variant; // 0x9cb

    union {
        u32 context_variant_flags;

        struct {
            u32 low : 9;
            u32 b9 : 1;
        } v9e4;
    };

    u8 pad9d0[0xb40 - 0x9d0];
    MoveGlow glow; // 0xb40
    u8 padb6c[0x10f0 - 0xb6c];
    nuvec_s attack_target_position; // 0x10f0
    u32 attack_target_velocity[3];  // 0x10fc
    u8 pad1108[0x1114 - 0x1108];
    MovePad *pad; // 0x1114
    u8 pad1118[0x1148 - 0x1118];
    MoveObj *parent_object; // 0x1148
    i32 parent_mode;        // 0x114c
    u8 pad1150[0x1180 - 0x1150];
    MoveObj *force_throw_target; // 0x1180
    char plb1x_ad1_1b8[4];
    MoveObj *force_action_target;   // 0x1188
    f32 ground_contact_grace_timer; // 0x118c
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer; // 0x1194
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend; // 0x11a0
    u8 pad11a4[0x11c0 - 0x11a4];
    f32 quick_shoot_timer; // 0x11c0
    u8 pad11c4[0x11c8 - 0x11c4];
    f32 hud_icon_timer; // 0x11c8
    u8 pad11cc[0x11f0 - 0x11cc];
    f32 nearby_floor_distance; // 0x11f0
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer; // 0x11fc
    u8 pad1200[0x1240 - 0x1200];
    f32 f1240; // 0x1240
    u8 pad1244[0x1272 - 0x1244];
    u16 force_heading; // 0x1272
    u8 pad1274[0x1288 - 0x1274];

    union {
        u32 flags_e20;

        struct {
            u32 low : 7;
            u32 choke : 1;
            u32 lightning : 1;
            u32 take_over : 1;
            u32 highlight_only : 1;
            u32 mid : 9;
            u32 glowing : 1;
        } e20;
    };

    u32 flags_e24; // 0x128c
    u8 pad1290[0x1297 - 0x1290];
    char rocket_shot_fired; // 0x1297
    u8 jump_variant_state;  // 0x1298
    u8 pad1299[0x129f - 0x1299];
    u8 bolt_fire_phase; // 0x129f
    u8 pad12a0[0x1370 - 0x12a0];
    u32 portal_flags; // 0x1370
    u32 flags_1410;   // 0x1374
    u32 flags_ef0;    // 0x1378
    u8 pad137c[0x13a4 - 0x137c];
    f32 target_velocity_x; // 0x13a4
    u8 pad13a8[0x13ac - 0x13a8];
    f32 target_velocity_z; // 0x13ac
    u8 pad13b0[0x13c8 - 0x13b0];
    f32 facing_x; // 0x13c8
    u8 pad13cc[0x13d0 - 0x13cc];
    f32 facing_z; // 0x13d0
    u8 pad13d4[0x14ac - 0x13d4];
    f32 reflection_height; // 0x14ac
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id; // 0x150c
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count; // 0x151c
    u8 pad151d[0x151e - 0x151d];
    u8 movement_mode;      // 0x151e
    u8 reflection_enabled; // 0x151f
    u8 reflection_active;  // 0x1520
    u8 pad1521[0x1522 - 0x1521];
    u8 max_hitpoints; // 0x1522
    i8 current_hp;    // 0x1523
    u8 pad1524[0x1570 - 0x1524];
    MoveThrowForce *gizforce_target; // 0x1570
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object; // 0x157c
    u8 pad1580[0x1598 - 0x1580];
    u16 default_idle; // 0x1598
    u8 pad159a[0x159c - 0x159a];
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
    u8 pad0[0x30 - 0x0];
    nuvec_s position; // 0x30 (y at 0x34)
    u8 pad3c[0x60 - 0x3c];
    f32 position_y; // 0x60
    u8 pad64[0x80 - 0x64];
    f32 collision_x; // 0x80
    u8 pad84[0x88 - 0x84];
    f32 collision_z; // 0x88
    u8 pad8c[0xa8 - 0x8c];
    f32 origin_scale; // 0xa8
    u8 padac[0x1dc - 0xac];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x1488 - 0x1e4];
    f32 character_bottom; // 0x1488
    f32 character_top;    // 0x148c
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

// flags_1fc bit 7 as ForceGlowCode tests it
struct ForceGlowBits {
    char pad0[0x1fc];
    u32 b0 : 7;
    u32 b7 : 1;
};
struct nupad_s;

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

struct MoveUnklb1x_4cc_880Obj {
    void Update();
};

struct Unk4cd9a0Ent {
    u8 pad0[0x1e0 - 0x0];
    i32 f1e0;
    u8 pad1e4[0xa3c - 0x1e4];
    i32 fa3c; // 0xa3c, tractor beam debris effect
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

struct BeastView {
    u8 pad0[0x42 - 0x0];
    i16 anim; // 0x42
    u8 pad44[0x50 - 0x44];
    u8 *p50;
    u8 *p54;
    u8 pad58[0x1114 - 0x58];
    u8 *p1114;
    u8 pad1118[0x159c - 0x1118];
    u16 a159c;
    u16 a159e;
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

struct GravityLevel {
    char pad0[0x64 - 0x0];
    u32 flags; // 0x64
};

struct GravityType {
    u8 pad0[0x60 - 0x0];
    f32 gravity; // 0x60
    u8 pad64[0x84 - 0x64];
    f32 jump_hold_duration; // 0x84
    u8 pad88[0xf0 - 0x88];
    u32 flags13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags144; // 0xf8
    u8 padfc[0x100 - 0xfc];
    u32 flags14c; // 0x100
    u8 pad104[0x1df - 0x104];
    i8 hover_fall_mode; // 0x1df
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
    u8 pad0[0x39 - 0x0];
    u8 anim_blending; // 0x39
    u8 pad3a[0x3e - 0x3a];
    i16 animation; // 0x3e
    u8 pad40[0x50 - 0x40];
    GravityModel *model; // 0x50
    GravityData *data;   // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x84 - 0x74];
    f32 collision_y; // 0x84
    u8 pad88[0xa8 - 0x88];
    f32 scale; // 0xa8
    u8 padac[0x194 - 0xac];
    f32 upper_y; // 0x194
    u8 pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    u8 pad1a4[0x1ac - 0x1a4];
    f32 origin_y; // 0x1ac
    u8 pad1b0[0x1fc - 0x1b0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x21c - 0x200];
    f32 floor_height; // 0x21c
    f32 water_height; // 0x220
    u8 pad224[0x24c - 0x224];
    u8 b24c;         // 0x24c
    u8 ground_flags; // 0x24d
    u8 pad24e[0x24f - 0x24e];
    u8 ground_layer; // 0x24f
    u8 pad250[0x251 - 0x250];
    i8 surface; // 0x251
    u8 pad252[0x254 - 0x252];
    u8 draw_result; // 0x254
    u8 pad255[0x8ac - 0x255];
    f32 contact_y; // 0x8ac
    u8 pad8b0[0x97c - 0x8b0];
    f32 hover_target_y; // 0x97c
    f32 f980;           // 0x980
    u8 pad984[0x994 - 0x984];
    GravityObj *force_target; // 0x994
    u8 pad998[0x9ba - 0x998];
    u16 action; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 context; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 jump_kind; // 0x9c8
    u8 pad9c9[0x9cc - 0x9c9];
    u32 flags9e4; // 0x9cc
    u8 pad9d0[0x1114 - 0x9d0];
    SmartBombPads *pad; // 0x1114
    u8 pad1118[0x1140 - 0x1118];
    i32 takeover_source; // 0x1140
    char plb1x_ad1_15c[0x1160 - 0x115c];
    GravityObj *p1148; // 0x1148
    i32 i114c;         // 0x114c
    u8 pad1150[0x11cc - 0x1150];
    f32 jump_timer; // 0x11cc
    u8 pad11d0[0x11e4 - 0x11d0];
    f32 terrain_offset; // 0x11e4
    u8 pad11e8[0x11ec - 0x11e8];
    f32 fall_recovery_timer; // 0x11ec
    u8 pad11f0[0x1204 - 0x11f0];
    f32 fall_hover_height; // 0x1204
    u8 pad1208[0x1240 - 0x1208];
    f32 f1240; // 0x1240
    u8 pad1244[0x1288 - 0x1244];
    u32 flags130c; // 0x1288
    u8 pad128c[0x1298 - 0x128c];
    u8 jump_state; // 0x1298
    u8 pad1299[0x12f8 - 0x1299];
    i32 i12f8; // 0x12f8
    u8 pad12fc[0x1374 - 0x12fc];
    u8 b1374; // 0x1374
    u8 pad1375[0x137c - 0x1375];
    u32 flags1418; // 0x137c
    u8 pad1380[0x13b4 - 0x1380];
    f32 surface_normal_y; // 0x13b4
    u8 pad13b8[0x1488 - 0x13b8];
    f32 bottom; // 0x1488
    f32 top;    // 0x148c
    u8 pad1490[0x14c0 - 0x1490];
    f32 hover_override; // 0x14c0
    u8 pad14c4[0x14d4 - 0x14c4];
    f32 fall_timer; // 0x14d4
    u8 pad14d8[0x150c - 0x14d8];
    u16 character; // 0x150c
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count; // 0x151c
    u8 pad151d[0x151e - 0x151d];
    u8 movement_mode; // 0x151e
    u8 pad151f[0x1554 - 0x151f];
    i32 i1554; // 0x1554
};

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
    u8 pad0[0x88 - 0x0];
    nuvec_s position; // 0x88
    u8 pad94[0x106 - 0x94];
    u8 active; // 0x106
    u8 pad107[0x108 - 0x107];
};

struct Unklb1x_4d1_100Part {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x148 - 0x3c];
    u8 active; // 0x148, 1 = in use
};

struct Unk4d1100Climb {
    u8 pad0[0xc - 0x0];
    u8 flags14; // 0x0c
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
struct Unklb1x_5d7_ee0Node;

struct BeastWalkChar {
    u8 pad0[0x50 - 0x0];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    f32 run_speed;    // 0x58
};

struct BeastWalkCharData {
    u8 pad00[0x24];
    BeastWalkChar *game_character; // 0x24
};

struct BeastWalkView {
    u8 pad0[0x54 - 0x0];
    BeastWalkCharData *character_data; // 0x54
    u8 pad58[0x1114 - 0x58];
    Unklb1x_4d1_100Pad *pad; // 0x1114
};

#define WORLD_4D1100 ((Unklb1x_4d1_100World *)WORLD)
struct GameObject_s;
struct GameObject_s;

struct DragWorld {
    char pad0[0x130];
    char *area;
};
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
struct PART_s;
struct JObj;
struct FlagView;
struct Unklb1x_5d7_ee0Node;

struct Unklb1x004d6360Special {
    u32 words[4];
};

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

struct VehCharData {
    u8 pad0[0xf0 - 0x0];
    u32 flags; // 0xf0
    u8 padf4[0x1f4 - 0xf4];
};

struct VehJoint {
    f32 rotation_x, rotation_y, rotation_z;
    char pad0c[0x24];
    u8 joint_index; // 0x30
    u8 flags;       // 0x31
    char pad32[2];
};
struct EXPLOSION;

#define VEH_DATA (*(char **)(OF(char *, 0x54) + 0x24))

#define VEH_JOINT ((VehJoint *)(object + 0x1470))
#undef VEH_JOINT
#undef VEH_DATA

struct Unk4d9290Cfg {
    u8 pad0[0x15c - 0x0];
    i16 f15c;
    u8 pad15e[0x1c7 - 0x15e];
    u8 f1c7;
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

// from lb1 legogame/move_unk.cpp
static i32 IsAFallAnim(i32 animation) {
    if (animation == ACTION_FALL) {
        return 1;
    }
    if (animation == ACTION_FALL2) {
        return 1;
    }
    if (animation == ACTION_FALL3) {
        return 1;
    }
    if (animation == ACTION_FALL4) {
        return 1;
    }
    return animation == ACTION_EXTRA_FALL;
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern AREADATA_s *g_unk009c3c1c;

f32 FUN_004b82f0(GameObject_s *object) {
    f32 t;
    if (UAT(object, 0x9c5, u8) == 0x2a) {
        t = 1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32);
        t = 1.0f - NuSinApprox(0x4000 - (i32)(t * -65536.0));
        t *= 0.5;
        return t * UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xc4, f32) * 0.5;
    }
    if (UAT(object, 0x9c5, u8) == 0x36) {
        t = 1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32);
        t = 1.0f - NuSinApprox(0x4000 - (i32)(t * -65536.0));
        t *= 0.5;
        return t * UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xc4, f32);
    }
    if (UAT(object, 0x9c5, u8) == 0x3a && UAT(object, 0x1fc, u8) & 0x80 && g_unk009c3c1c != 0 &&
        UAT(WORLD, 0x130, AREADATA_s *) == g_unk009c3c1c) {
        t = 1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32);
        return NuSinApprox((i32)(t * 32768.0)) * UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xc4, f32);
    }
    return 0.0f;
}

i32 qrand(void);
extern "C" f32 FRAMETIME;
i32 rtlDynamicEnable(i32 id, i32 on);
i32 Cheat_IsOn(i32 *cheat);
extern i32 g_unk00909b20;
f32 FUN_004b8490(GameObject_s *o);
struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *obj);
void FUN_004b89d0(GameObject_s *object, i32 reset);
void GameObjectNearFloor(GameObject_s *o, f32 range, f32 *distance);
extern u32 g_unk0093312c;

struct MoveFlags128c {
    u32 low : 23;
    u32 airborne : 1;
    u32 high : 8;
};

// from lb1 batman/move_unk.cpp
void FUN_004b8c70(GameObject_s *go) {
    GameObject_s *o = go;
    UAT(o, 0x1288, u32) &= 0xf07fffef;
    UAT(o, 0x128c, u32) &= 0xfefebf1f;
    UAT(o, 0x1378, u32) &= 0xdfffffff;
    UAT(o, 0x12a4, i8) = -1;
    UAT(o, 0x12a5, i8) = -1;
    UAT(o, 0x12a6, i8) = -1;
    UAT(o, 0x12a2, u8) = 0;
    UAT(o, 0x12a3, i8) = -1;
    FUN_004b89d0(go, 0);
    if ((UAT(o, 0x1378, u8) & 0x10) == 0) {
        return;
    }
    UAT(o, 0x1288, u32) &= 0xffefffff;
    UAT(o, 0x10cc, f32) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    UAT(o, 0x10d0, f32) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    UAT(o, 0x10d4, f32) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    UAT(o, 0x1288, u32) &= 0xfffffffb;
    UAT(o, 0x1174, void *) = NULL;
    UAT(o, 0x116c, void *) = NULL;
    UAT(o, 0x1170, void *) = NULL;
    UAT(o, 0x1120, void *) = NULL;
    if (UAT(o, 0x9c5, u8) != 0xa) {
        UAT(o, 0x1288, u32) &= 0xfffff7ff;
    }
    UAT(o, 0x1288, u32) &= 0xfff7dfff;
    UAT(o, 0x11e4, f32) = 0.0f;
    UAT(o, 0x129a, u8) = 1;
    UAT(o, 0xb50, void *) = NULL;
    UAT(o, 0x12ad, i8) = -1;
    UAT(o, 0x12ac, i8) = -1;
    UAT(o, 0x12ab, i8) = -1;
    UAT(o, 0x12aa, i8) = -1;
    UAT(o, 0x4a, i16) = -1;
    if ((UAT(UAT(o, 0x54, char *), 4, u32) & 0x8040) == 0) {
        UAT(o, 0x1298, u8) = 0;
    }
    UAT(o, 0x128c, u32) &= 0xfffffffe;
    if (UAT(o, 0x1264, i32) != -1) {
        rtlDynamicEnable(UAT(o, 0x1264, i32), 0);
    }
    UAT(o, 0x128c, u32) &= 0xfffff6ff;
    UAT(o, 0x1521, u8) = 0;
    UAT(o, 0x128c, MoveFlags128c).airborne = UAT(o, 0x1240, f32) > 0.0f;
    if (UAT(o, 0x9c5, u8) == 0x33) {
        UAT(o, 0x118c, f32) = 0.0f;
    } else if (UAT(o, 0x24d, u8) != 0) {
        UAT(o, 0x118c, f32) = 0.2f;
    } else if (UAT(o, 0x118c, f32) > 0.0f) {
        UAT(o, 0x118c, f32) -= FRAMETIME;
    }
    if ((UAT(o, 0x1fc, u8) & 0x80) != 0 && FUN_004b8080((JObj_4b8080 *)o) != 0) {
        UAT(o, 0x14d4, f32) = 0.1f;
    } else if (UAT(o, 0x14d4, f32) > 0.0f) {
        UAT(o, 0x14d4, f32) -= FRAMETIME;
    }
    GameObjectNearFloor(go, 1.0f, &UAT(o, 0x11f0, f32));
    UAT(o, 0x1208, f32) = FUN_004b8490(o);
    if (UAT(UAT(UAT(o, 0x54, char *), 0x24, char *), 0x1a1, i8) != -1) {
        if (UAT(o, 0x24c, i8) != -1 && Cheat_IsOn(&g_unk00909b20)) {
            UAT(o, 0x12a9, u8) = 0;
        } else if (UAT(o, 0x24c, i8) != -1 && FUN_00422bb0((Unk426f80Obj *)go)) {
            UAT(o, 0x12a9, u8) = 3;
        } else {
            UAT(o, 0x12a9, i8) = UAT(UAT(UAT(o, 0x54, char *), 0x24, char *), 0x1a1, i8);
        }
    } else {
        UAT(o, 0x12a9, i8) = -1;
    }
    if ((UAT(UAT(o, 0x1114, char *), 4, u32) & g_unk0093312c) != 0) {
        UAT(o, 0x1234, f32) += FRAMETIME;
        UAT(o, 0x128c, u32) &= 0xfffd7fff;
    } else {
        if (UAT(o, 0x1234, f32) > 0.0f && UAT(o, 0x1234, f32) < 0.25f) {
            UAT(o, 0x128c, u32) |= 0x100;
        }
        UAT(o, 0x128c, u32) &= 0xfffd7fff;
        UAT(o, 0x1234, f32) = 0.0f;
    }
}

i32 Unk_InlineUser_004b82c0(i32 animation) {
    return IsAFallAnim(animation);
}
