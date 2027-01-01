// legogame/unk_004bf1b0.cpp: ported from lb1 (tools/mapping/port.py).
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
    f32 f968;                   // 0x964
    u8 pad968[0x96c - 0x968];
    f32 f978; // 0x96c
    u8 pad970[0x97c - 0x970];
    f32 f97c;          // 0x97c
    f32 context_timer; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x994 - 0x98c];
    JObj *force_target; // 0x994
    u32 blowup_target;  // 0x998
    u32 b9b0;           // 0x99c
    u8 pad9a0[0x9a8 - 0x9a0];
    JTube *attached_tube; // 0x9a8
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 start_angle;       // 0x9b6
    u16 w9cc;              // 0x9b8
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9bf - 0x9bc];
    u8 turn_direction; // 0x9bf
    u8 pad9c0[0x9c1 - 0x9c0];
    u8 landing_followup; // 0x9c1
    u8 combo_stage;      // 0x9c2
    u8 context_phase;    // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9c7 - 0x9c6];
    u8 b9dd; // 0x9c7
    u8 pad9c8[0x9c9 - 0x9c8];
    u8 b9df; // 0x9c9
    u8 b9e0; // 0x9ca
    u8 pad9cb[0x9cc - 0x9cb];
    u32 context_flags; // 0x9cc
    u8 pad9d0[0xb50 - 0x9d0];
    u32 glow_pending; // 0xb50
    u8 padb54[0xb60 - 0xb54];
    f32 glow_radius; // 0xb60
    u8 padb64[0xb6b - 0xb64];
    u8 glow_pending_kind; // 0xb6b
    u8 padb6c[0x1080 - 0xb6c];
    u8 vehicle_orientation[0x40]; // 0x1080
    f32 current_speed_mul;        // 0x10c0
    f32 current_speed_bias;       // 0x10c4
    u8 pad10c8[0x1114 - 0x10c8];
    JPad *pad; // 0x1114
    u8 pad1118[0x1120 - 0x1118];
    void *incoming_part; // 0x1120
    void *blocked_part;  // 0x1124
    u8 pad1128[0x112c - 0x1128];
    struct JHeld *held; // 0x112c
    u8 pad1130[0x1140 - 0x1130];
    JObj *takeover_source; // 0x1140
    u8 pad1144[0x1184 - 0x1144];
    JObj *block_attacker;   // 0x1184
    JObj *incoming_melee;   // 0x1188
    JObj *incoming_special; // 0x118c
    JBolt *incoming_bolt;   // 0x1190
    void *blocked_bolt;     // 0x1194
    u8 pad1198[0x11a0 - 0x1198];
    u32 p11b8; // 0x11a0
    u8 pad11a4[0x11ac - 0x11a4];
    f32 f11c8; // 0x11ac
    f32 f11e4; // 0x11b0
    u8 pad11b4[0x1220 - 0x11b4];
    f32 speed_boost;         // 0x1220
    f32 thrust_effect_scale; // 0x1224
    u8 pad1228[0x1234 - 0x1228];
    f32 boundary_turn_timer; // 0x1234
    u8 pad1238[0x1274 - 0x1238];
    u16 current_input_angle;     // 0x1274
    u16 previous_boundary_angle; // 0x1276
    u16 w12fc;                   // 0x1278
    u16 alternate_animation;     // 0x127a
    u8 pad127c[0x1280 - 0x127c];
    u16 lean_angle_1304; // 0x1280
    i16 lean_angle_1306; // 0x1282
    u16 lean_angle_1308; // 0x1284
    u8 pad1286[0x1288 - 0x1286];
    u32 flags_130c;          // 0x1288
    u32 flags_1310;          // 0x128c
    u8 effect_noise[4];      // 0x1290
    u8 blocked_attack_stage; // 0x1294
    u8 block_latch;          // 0x1295
    u8 b131a;                // 0x1296
    u8 pad1297[0x1298 - 0x1297];
    u8 b131c; // 0x1298
    u8 pad1299[0x12a1 - 0x1299];
    u8 in_narrow_socket; // 0x12a1
    u8 pad12a2[0x12a4 - 0x12a2];
    u8 b1328; // 0x12a4
    u8 b1329; // 0x12a5
    u8 pad12a6[0x12aa - 0x12a6];
    u16 lean_angle_132e; // 0x12aa
    u8 pad12ac[0x12bc - 0x12ac];
    f32 turn_seek; // 0x12bc
    u8 pad12c0[0x1354 - 0x12c0];
    f32 run_speed_override; // 0x1354
    u8 pad1358[0x1370 - 0x1358];
    u32 flags_140c; // 0x1370
    u32 flags_1410; // 0x1374
    u32 flags_1414; // 0x1378
    u32 flags_1418; // 0x137c
    u8 pad1380[0x1384 - 0x1380];
    u8 use_action; // 0x1384
    u8 pad1385[0x13a4 - 0x1385];
    nuvec_s target_velocity; // 0x13a4
    u8 pad13b0[0x14c0 - 0x13b0];
    f32 hover_height_override; // 0x14c0
    u8 pad14c4[0x1500 - 0x14c4];
    u16 w159c; // 0x1500
    u8 pad1502[0x150c - 0x1502];
    i16 id;                      // 0x150c
    u16 previous_movement_angle; // 0x150e
    u8 pad1510[0x151e - 0x1510];
    u8 movement_mode; // 0x151e
    u8 pad151f[0x1558 - 0x151f];
    JPull *pull; // 0x1558
    u8 pad155c[0x1564 - 0x155c];
    nuvec_s launch_origin; // 0x1564
    u8 pad1570[0x159c - 0x1570];
    u16 jump_anim; // 0x159c
};

struct __declspec(align(16)) VuVec_4bf1b0 {
    f32 x, y, z, w;

    VuVec_4bf1b0() {
    }

    VuVec_4bf1b0(const nuvec_s &v);
    f32 Length() const;
    f32 Dot(const VuVec_4bf1b0 &o) const;
    VuVec_4bf1b0 operator-(const VuVec_4bf1b0 &o) const;
    VuVec_4bf1b0 operator*(f32 s) const;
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

inline VuVec_4bf1b0::VuVec_4bf1b0(const nuvec_s &v) {
    f32 vy = v.y;
    f32 vz = v.z;
    x = v.x;
    y = vy;
    z = vz;
    w = 1.0f;
}

inline f32 VuVec_4bf1b0::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

inline VuVec_4bf1b0 VuVec_4bf1b0::operator-(const VuVec_4bf1b0 &o) const {
    VuVec_4bf1b0 out;
    out.x = x - o.x;
    out.y = y - o.y;
    out.z = z - o.z;
    return out;
}

inline void VuVec_4bf1b0::NormaliseXYZ() {
    NuVec4NormInline(&x, &x);
}
struct TurnView;

// Fall-animation action ids; values from saga-pc
// legoapi/characters/core/character.h. No shared character header yet.
#define ACTION_FALL 5
#define ACTION_FALL2 40
#define ACTION_FALL3 75
#define ACTION_FALL4 76
#define ACTION_EXTRA_FALL 116

extern "C" f32 FRAMETIME;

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

#define OF(T, off) (*(T *)(o + (off)))
#undef OF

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

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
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
extern "C" AddPartParams Default_ADDPART;

extern "C" void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);

Unk4befc0Part *AddPart(Unk4c0de0Add *part);

u32 ObjHitObj_Flags(void *obj);
struct PART_s;

extern "C" void PartCollide_3D(PART_s *part);

extern "C" void LetGoOfBalloon(Unk4befc0Obj *o) {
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

JObj *ObjOpponent(JObj *object, f32 range, f32 extra_radius, i32 allow_untargeted, i32 mode, i32 player_filter);
extern i32 g_unk00acc978;
extern f32 g_unk009c460c;
BlowupTarget_s *GizmoBlowUpOpponent(GameObject_s *game_object, f32 range, f32 extra_radius, f32 minimum_radius, i32 mode, i32 mask,
                                    i32 value, i32 require, i32 exclude, i32 no_sa8, i32 only);
extern f32 g_unk00ac9384;
JObj *FUN_004be840(JObj *object, f32 range, i32 arc);
extern f32 g_unk009c45fc;

extern i32 g_unk00acc978;
extern f32 g_unk009c460c;
extern f32 g_unk00ac9384;
JObj *FUN_004be840(JObj *object, f32 range, i32 arc);
extern f32 g_unk009c45fc;

// from lb1 legogame/move_unk.cpp
static i32 FUN_004beb20(JObj *object, f32 range, i32 update_heading, i32 mode) {
    i32 searched = 0;
    i32 result = 0;
    object->force_target = NULL;
    object->blowup_target = 0;
    object->b9b0 = 0;
    if ((object->flags_1fc & 0x80) != 0 && mode == 0 && object->pad->input_magnitude > 0.0f) {
        object->force_target = ObjOpponent(object, range, 0.0f, 0, 0, 1);
        if (object->force_target != NULL) {
            result = 1;
        }
        searched = 1;
    }
    if (g_unk00acc978 == 0 && object->force_target == NULL && object->nearest_opponent != NULL && object->nearest_opponent_metric < range) {
        object->force_target = object->nearest_opponent->owner;
        g_unk009c460c = object->nearest_opponent_metric;
        result = 1;
        goto finished;
    }
    if ((object->flags_1fc & 0x80) != 0) {
        if (!searched) {
            object->force_target = ObjOpponent(object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
        if (object->force_target == NULL) {
            object->blowup_target = (u32)GizmoBlowUpOpponent((GameObject_s *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
            if (object->blowup_target != 0) {
                g_unk009c460c = g_unk00ac9384;
                result = 4;
                goto finished;
            }
            object->force_target = FUN_004be840(object, range, 0x2000);
            if (object->force_target != NULL) {
                g_unk009c460c = g_unk009c45fc;
                result = 2;
                goto finished;
            }
        }
        if (!result && !searched) {
            object->force_target = ObjOpponent(object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
    } else if ((object->flags_140c & 0x100) != 0 || object->use_action == 5) {
        object->blowup_target = (u32)GizmoBlowUpOpponent((GameObject_s *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
        if (object->blowup_target != 0) {
            g_unk009c460c = g_unk00ac9384;
            result = 4;
        }
    }
finished:
    if (update_heading != 0 && object->force_target == NULL && object->pad->input_magnitude > 0.0f &&
        (object->flags_130c & 0x400000) != 0) {
        object->facing_angle = object->current_input_angle;
    }
    return result;
}

i32 Unk_InlineUser_004beb20(JObj *object, f32 range, i32 update_heading, i32 mode) {
    return FUN_004beb20(object, range, update_heading, mode);
}

// from lb1 legogame/move_unk.cpp
void SetBallooningHeight(GameObject_s *p, f32 v) {
    if (p->b9db == 0x5d) {
        p->f988 = v;
    }
}

void FUN_004bf1b0(GameObject_s *object) {
    LetGoOfBalloon((Unk4befc0Obj *)object);
}

// from lb1 legogame/move_unk.cpp
void FUN_004bf1c0(JObj *o, f32 elapsed) {
    if (o->character_context != 0x5d || o->context_phase != 2) {
        return;
    }
    f32 remaining = o->context_duration - elapsed * 2.0f;
    o->context_duration = remaining;
    if (remaining <= 0.0f) {
        o->character_context = 0xff;
    }
}

struct FlagView {
    char pad0[0x9db];
    i8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad9e8[0x1418 - 0x9e8];
    u32 f1418;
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

extern "C" void FUN_005dbd90(void *, void *, f32, i32, f32);

#define CLS (*(char **)(*(char **)(o + 0x54) + 0x24))

#undef O
#undef R
#undef CLS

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
struct Unklb1x_5d7_ee0Node;
struct PART_s;
struct nuvec_s;

#define JF(T, o) (*(T *)(obj + (o)))
#undef JF

#define OF(T, off) (*(T *)((char *)object + (off)))
#define ANIMS ((void **)object->character_model->model_data_b)
// The hit strength is passed as a whole int here.
#define COMBO_HIT(o, v) ((void (*)(Unklb1x0063a5a0View *, i32))FUN_lb1x0063a5a0)((Unklb1x0063a5a0View *)(o), (v))
#undef COMBO_HIT
#undef ANIMS
#undef OF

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
struct nupad_s;
struct Unklb1x_4c6_fa0Obj;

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
struct BoltTypeKw_s;

#define MFO(T, off) (*(T *)((u8 *)object + (off)))
#undef MFO

struct NUGSCN_s;
struct nudisplay_special_s;
struct gameobject_s;
struct GIZMOBLOWUP;
struct PART;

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
struct GravityLevel;
struct AddPartParams;
struct EXPLOSION;
struct MvAnimlb1x004cab90;
struct Unklb1x004caa70;

struct GravityLevel {
    char pad0[0x64 - 0x0];
    u32 flags; // 0x64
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

struct WORLDINFO_s;
struct Unklb1x_5d7_ee0Node;

#define WORLD_4D1100 ((Unklb1x_4d1_100World *)WORLD)
struct WORLDINFO_s;

struct GameObject_s;
struct GameObject_s;
struct BoltTypeKw_s;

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

PART_s *AddPart(AddPartParams *parameters);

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

#define SHOOT_CONFIG (*(char **)(OF(char *, 0x54) + 0x24))
#define SHOOT_HAS_ANIM(anim) ((*(void ***)(OF(char *, 0x50) + 0xc))[anim] != NULL)

#undef SHOOT_HAS_ANIM
#undef SHOOT_CONFIG
