// legogame/move_unk.cpp: ported from lb1.
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/sfx_unk.h"

typedef struct BLADE { // size 0x10
    i16 model_id;      // 0x0
    i16 glow_model;    // 0x2
    i16 hit_effect;    // 0x4
    i16 effect_6;      // 0x6
    i16 effect_8;      // 0x8
    u8 colour[3];      // 0xa
    u8 padding_d[3];   // 0xd
} BLADE;

extern "C" {
    BLADE BladeTab[4] = {{143, 268, 1, 59, 64, {255, 31}},
                         {145, 266, 2, 60, 65, {30, 191, 15}},
                         {147, 270, 3, 61, 66, {0, 191, 255}},
                         {149, 272, 4, 62, 67, {200, 0, 255}}};
}

struct ACTIONINFO_s {
    char *name; // 0x00
    u32 flags;  // 0x04
};

ACTIONINFO_s g_unk00916f40[495] = {{"walk", 2},
                                   {"idle", 512},
                                   {"fire"},
                                   {"run", 4},
                                   {"tiptoe", 1},
                                   {"fall"},
                                   {"jump", 1024},
                                   {"land", 2048},
                                   {"idle4", 512},
                                   {"jump2", 1024},
                                   {"land2", 2048},
                                   {"force"},
                                   {"flip"},
                                   {"flipland"},
                                   {"jump3", 1024},
                                   {"idle2", 512},
                                   {"weaponin"},
                                   {"weaponout"},
                                   {"combojump"},
                                   {"comboland"},
                                   {"idle3", 512},
                                   {"land3", 2048},
                                   {"shoot", 4096},
                                   {"run2", 4},
                                   {"interface"},
                                   {"weaponidle"},
                                   {"block1", 8},
                                   {"block2", 8},
                                   {"block3", 8},
                                   {"run3", 4},
                                   {"crawl"},
                                   {"lunge"},
                                   {"lungeland"},
                                   {"slam"},
                                   {"slamland"},
                                   {"open"},
                                   {"hover"},
                                   {"fly"},
                                   {"left"},
                                   {"force2"},
                                   {"fall2"},
                                   {"weaponback"},
                                   {"up"},
                                   {"pushed"},
                                   {"in"},
                                   {"out"},
                                   {"combo1_1"},
                                   {"combo1_2a"},
                                   {"combo1_2b"},
                                   {"combo1_3a"},
                                   {"combo1_3b"},
                                   {"combo1_3c"},
                                   {"combo1_3d"},
                                   {"combo2_1"},
                                   {"combo2_2a"},
                                   {"combo2_2b"},
                                   {"combo2_3a"},
                                   {"combo2_3b"},
                                   {"combo2_3c"},
                                   {"combo2_3d"},
                                   {"shoot2", 4096},
                                   {"takehit"},
                                   {"takehit2"},
                                   {"tiptoe2", 1},
                                   {"walk2", 2},
                                   {"deactivated"},
                                   {"deactivated2"},
                                   {"deactivated3"},
                                   {"deactivated4"},
                                   {"interface2"},
                                   {"interface3"},
                                   {"interface4"},
                                   {"hoverup"},
                                   {"hoverdown"},
                                   {"land4", 2048},
                                   {"fall3"},
                                   {"fall4"},
                                   {"fire2"},
                                   {"eat"},
                                   {"right"},
                                   {"walkbackwards"},
                                   {"punch1_1", 64},
                                   {"push"},
                                   {"choked"},
                                   {"zapped"},
                                   {"punch1_2", 64},
                                   {"punch1_3", 64},
                                   {"combatroll_fire"},
                                   {"forwards"},
                                   {"fallland"},
                                   {"shootleft", 8192},
                                   {"shootright", 0x4000},
                                   {"shootback", 0x8000},
                                   {"pulllever"},
                                   {"helmeton"},
                                   {"build"},
                                   {"idle5", 512},
                                   {"idle6", 512},
                                   {"idle7", 512},
                                   {"idle8", 512},
                                   {"attack"},
                                   {"throw"},
                                   {"pickup"},
                                   {"drop"},
                                   {"grabbed"},
                                   {"attacked"},
                                   {"slide"},
                                   {"communicate"},
                                   {"ride"},
                                   {"helmeton2"},
                                   {"throw2"},
                                   {"throw3"},
                                   {"ride2"},
                                   {"extra_tiptoe", 1},
                                   {"extra_walk", 2},
                                   {"extra_run", 4},
                                   {"extra_fall"},
                                   {"extra_idle"},
                                   {"extra_weaponidle"},
                                   {"backflip"},
                                   {"extra_jump"},
                                   {"extra_jump2"},
                                   {"extra_land"},
                                   {"extra_land2"},
                                   {"extra_lunge"},
                                   {"extra_lungeland"},
                                   {"extra_weaponin"},
                                   {"extra_weaponout"},
                                   {"activate"},
                                   {"deactivate"},
                                   {"walk3", 2},
                                   {"ride3"},
                                   {"ride4"},
                                   {"splat"},
                                   {"ride5"},
                                   {"climb_idle"},
                                   {"tightrope_idle"},
                                   {"tightrope_move"},
                                   {"wallshuffle_idle"},
                                   {"wallshuffle_left"},
                                   {"wallshuffle_right"},
                                   {"putdown"},
                                   {"float"},
                                   {"tightrope_geton"},
                                   {"target"},
                                   {"hang_idle"},
                                   {"hang_move"},
                                   {"glide"},
                                   {"punch_behind"},
                                   {"tightrope_getoff"},
                                   {"change"},
                                   {"throw_wait"},
                                   {"catch"},
                                   {"techno"},
                                   {"attract"},
                                   {"transfer"},
                                   {"sonar"},
                                   {"ledge_idle"},
                                   {"ledge_left"},
                                   {"ledge_right"},
                                   {"transform"},
                                   {"walljump_wait"},
                                   {"walljump"},
                                   {"supercarry_pickup"},
                                   {"supercarry_idle"},
                                   {"supercarry_walk"},
                                   {"supercarry_throw"},
                                   {"stun"},
                                   {"stun2"},
                                   {"stun3"},
                                   {"stunned", 256},
                                   {"stunned2", 256},
                                   {"stunned3", 256},
                                   {"security"},
                                   {"superpush_idle"},
                                   {"superpush_push"},
                                   {"superpush_pull"},
                                   {"superpush_fail"},
                                   {"ballooning"},
                                   {"throw_quick"},
                                   {"backpackfallland"},
                                   {"combatroll_jump"},
                                   {"combatroll_fall"},
                                   {"combatroll_land"},
                                   {"recoil"},
                                   {"die_air"},
                                   {"stun_die1", 32},
                                   {"grapple_idle"},
                                   {"grapple_up"},
                                   {"grapple_down"},
                                   {"grapple_hang"},
                                   {"idle9", 512},
                                   {"idle10", 512},
                                   {"ride6"},
                                   {"ride7"},
                                   {"ride8"},
                                   {"ride9"},
                                   {"ride10"},
                                   {"magnet_walk_metal", 2},
                                   {"magnet_tiptoe", 1},
                                   {"magnet_walk", 2},
                                   {"magnet_run", 4},
                                   {"magnet_jump"},
                                   {"magnet_land"},
                                   {"dropin"},
                                   {"dropout"},
                                   {"climb_up"},
                                   {"climb_down"},
                                   {"climb_left"},
                                   {"climb_right"},
                                   {"ai_override1"},
                                   {"ai_override2"},
                                   {"ai_override3"},
                                   {"ai_override4"},
                                   {"supercarry_putdown"},
                                   {"supercarry_bash"},
                                   {"supercarry_jump"},
                                   {"supercarry_land"},
                                   {"supercarry_fallland"},
                                   {"ledge_grab"},
                                   {"teeter"},
                                   {"whip_start"},
                                   {"whip_crack"},
                                   {"whip_grab"},
                                   {"whip_break"},
                                   {"whip_swing_start"},
                                   {"whip_swing_swing"},
                                   {"whip_swing_jump"},
                                   {"crawl_idle"},
                                   {"crawl_move"},
                                   {"swim"},
                                   {"wade"},
                                   {"spade_dig"},
                                   {"winch"},
                                   {"throw_banana"},
                                   {"attack1"},
                                   {"attack2"},
                                   {"attack3"},
                                   {"attack4"},
                                   {"attack5"},
                                   {"attack6"},
                                   {"attack7"},
                                   {"attack8"},
                                   {"attack9"},
                                   {"attack10"},
                                   {"attack11"},
                                   {"attack12"},
                                   {"attacked1"},
                                   {"attacked2"},
                                   {"attacked3"},
                                   {"attacked4"},
                                   {"attacked5"},
                                   {"attacked6"},
                                   {"attacked7"},
                                   {"attacked8"},
                                   {"attacked9"},
                                   {"attacked10"},
                                   {"attacked11"},
                                   {"attacked12"},
                                   {"fight1", 16},
                                   {"fight2", 16},
                                   {"fight3", 16},
                                   {"fight4", 16},
                                   {"fight5", 16},
                                   {"fight6", 16},
                                   {"fight7", 16},
                                   {"fight8", 16},
                                   {"fight9", 16},
                                   {"fight10", 16},
                                   {"fight11", 16},
                                   {"fight12", 16},
                                   {"fight13", 16},
                                   {"fight14", 16},
                                   {"fight15", 16},
                                   {"item_pickup_right"},
                                   {"dual_combo1"},
                                   {"dual_combo2"},
                                   {"dual_combo3"},
                                   {"dual_combo4"},
                                   {"dual_combo5"},
                                   {"dual_combo6"},
                                   {"dual_combo7"},
                                   {"dual_combo8"},
                                   {"jump_trampoline", 1024},
                                   {"phobia_walk", 2},
                                   {"phobia_idle"},
                                   {"stun_die2", 32},
                                   {"stun_die3", 32},
                                   {"throw_bottle"},
                                   {"bash_bottle"},
                                   {"punch2_1", 128},
                                   {"punch2_2", 128},
                                   {"punch2_3", 128},
                                   {"spade_bash"},
                                   {"spade_paddle"},
                                   {"bazooka_idle", 0x20200},
                                   {"bazooka_in"},
                                   {"bazooka_out"},
                                   {"bazooka_shoot"},
                                   {"bazooka_run", 4},
                                   {"bazooka_walk", 2},
                                   {"bazooka_tiptoe", 1},
                                   {"whip_pull_start"},
                                   {"whip_pull_pull"},
                                   {"whip_pull_end"},
                                   {"whip_hang_start"},
                                   {"whip_hang_hang"},
                                   {"whip_hang_end"},
                                   {"item_grab_right"},
                                   {"bazooka_jump", 1024},
                                   {"bazooka_land", 2048},
                                   {"gun_out"},
                                   {"gun_in"},
                                   {"gun_idle", 0x20200},
                                   {"gun_tiptoe", 1},
                                   {"gun_walk", 2},
                                   {"gun_run", 4},
                                   {"gun_shoot", 4096},
                                   {"gun_shootback", 0x8000},
                                   {"gun_shootleft", 8192},
                                   {"gun_shootright", 0x4000},
                                   {"access_yes"},
                                   {"access_no"},
                                   {"mechanic", 0x10000},
                                   {"mechanic2", 0x10000},
                                   {"mechanic3", 0x10000},
                                   {"mechanic4", 0x10000},
                                   {"cannot_paddle"},
                                   {"machinegun_out"},
                                   {"machinegun_in"},
                                   {"machinegun_idle", 0x20200},
                                   {"machinegun_tiptoe", 1},
                                   {"machinegun_walk", 2},
                                   {"machinegun_run", 4},
                                   {"machinegun_shoot", 4096},
                                   {"machinegun_shootback", 0x8000},
                                   {"machinegun_shootleft", 8192},
                                   {"machinegun_shootright", 0x4000},
                                   {"rifle_out"},
                                   {"rifle_in"},
                                   {"rifle_idle", 0x20200},
                                   {"rifle_tiptoe", 1},
                                   {"rifle_walk", 2},
                                   {"rifle_run", 4},
                                   {"rifle_shoot", 4096},
                                   {"rifle_shootback", 0x8000},
                                   {"rifle_shootleft", 8192},
                                   {"rifle_shootright", 0x4000},
                                   {"bow_out"},
                                   {"bow_in"},
                                   {"bow_idle", 0x20200},
                                   {"bow_tiptoe", 1},
                                   {"bow_walk", 2},
                                   {"bow_run", 4},
                                   {"bow_shoot", 4096},
                                   {"bow_shootback", 0x8000},
                                   {"bow_shootleft", 8192},
                                   {"bow_shootright", 0x4000},
                                   {"spear_out"},
                                   {"spear_in"},
                                   {"spear_idle", 0x20200},
                                   {"spear_tiptoe", 1},
                                   {"spear_walk", 2},
                                   {"spear_run", 4},
                                   {"spear_throw", 4096},
                                   {"spear_throwonspot", 4096},
                                   {"item_pickup_left"},
                                   {"item_grab_left"},
                                   {"spade_paddle_idle", 0x20200},
                                   {"electriczap"},
                                   {"mindcontrol"},
                                   {"whip_crack_run"},
                                   {"whip_crack_jump"},
                                   {"spanner_in"},
                                   {"spanner_out"},
                                   {"spanner_bash"},
                                   {"barrel_getin"},
                                   {"barrel_getout"},
                                   {"barrel_idle"},
                                   {"barrel_walk"},
                                   {"bush_getin"},
                                   {"bush_getout"},
                                   {"bush_idle"},
                                   {"bush_walk"},
                                   {"Put_On_Back"},
                                   {"Put_On_Hip"},
                                   {"Put_On_Pocket"},
                                   {"Get_Off_Back"},
                                   {"Get_Off_Hip"},
                                   {"Get_Off_Pocket"},
                                   {"swim_attack"},
                                   {"electricaccess"},
                                   {"wheelie"},
                                   {"whip_bash"},
                                   {"buck"},
                                   {"puzzle"},
                                   {"key_in_crank"},
                                   {"rails_idle"},
                                   {"rails_left"},
                                   {"rails_right"},
                                   {"rails_bash"},
                                   {"rails_attack_left"},
                                   {"rails_attack_right"},
                                   {"rails_left_hold"},
                                   {"rails_right_hold"},
                                   {"supercarry_fall"},
                                   {"item_right_idle", 0x20200},
                                   {"item_right_tiptoe", 1},
                                   {"item_right_walk", 2},
                                   {"item_right_run", 4},
                                   {"truck_getin"},
                                   {"truck_idle"},
                                   {"truck_getout"},
                                   {"ledge_snatch"},
                                   {"pickup_hat"},
                                   {"dive"},
                                   {"whip_stunned", 256},
                                   {"superpunch_punch"},
                                   {"superpunch_windup"},
                                   {"boxer_recoil_right"},
                                   {"boxer_recoil_cycle"},
                                   {"woozy_walk"},
                                   {"woozy_idle"},
                                   {"chair_idle", 0x20200},
                                   {"chair_tiptoe", 1},
                                   {"chair_walk", 2},
                                   {"chair_run", 4},
                                   {"chair_throw"},
                                   {"chair_bash"},
                                   {"book_idle", 0x20200},
                                   {"book_tiptoe", 1},
                                   {"book_walk", 2},
                                   {"book_run", 4},
                                   {"book_bash"},
                                   {"security2"},
                                   {"monkey_catchthroweat"},
                                   {"rockcarry_pickup"},
                                   {"rockcarry_walk", 2},
                                   {"rockcarry_idle", 0x20200},
                                   {"rockcarry_throw"},
                                   {"rockcarry_beenhit"},
                                   {"security3"},
                                   {"ride_wheelie"},
                                   {"grapple_swing"},
                                   {"screamrun"},
                                   {"screamrun2"},
                                   {"ride11"},
                                   {"ride12"},
                                   {"ride13"},
                                   {"ride14"},
                                   {"ride15"},
                                   {"ride16"},
                                   {"ride17"},
                                   {"ride18"},
                                   {"ride19"},
                                   {"ride20"},
                                   {"ride21"},
                                   {"ride22"},
                                   {"ride23"},
                                   {"ride24"},
                                   {"ride25"},
                                   {"ride26"},
                                   {"whip_start_left"},
                                   {"whip_crack_left"},
                                   {"whip_start_right"},
                                   {"whip_crack_right"},
                                   {"spear_bash"},
                                   {"smalltruck_idle"},
                                   {"smalltruck_getout"},
                                   {"getintank"},
                                   {"getouttank"},
                                   {"attack13"},
                                   {"attack14"},
                                   {"attack15"},
                                   {"attack16"},
                                   {"attack17"},
                                   {"attack18"},
                                   {"attack19"},
                                   {"attack20"},
                                   {"attack21"},
                                   {"attack22"},
                                   {"attack23"},
                                   {"attack24"},
                                   {"attacked13"},
                                   {"attacked14"},
                                   {"attacked15"},
                                   {"attacked16"},
                                   {"attacked17"},
                                   {"attacked18"},
                                   {"attacked19"},
                                   {"attacked20"},
                                   {"attacked21"},
                                   {"attacked22"},
                                   {"attacked23"},
                                   {"attacked24"}};

ACTIONINFO_s *g_unk00917eb8 = g_unk00916f40;

struct EXTRAACTIONDATA_s {
    char *name; // 0x00
    i32 action; // 0x04
};

EXTRAACTIONDATA_s g_unk00917ec0[60] = {{"run1", 3},
                                       {"idle1", 1},
                                       {"interface1", 24},
                                       {"deactivated1", 65},
                                       {"fall1", 5},
                                       {"fire1", 2},
                                       {"force1", 11},
                                       {"walk1"},
                                       {"tiptoe1", 4},
                                       {"jump1", 6},
                                       {"land1", 7},
                                       {"shoot1", 22},
                                       {"block", 26},
                                       {"takehit1", 61},
                                       {"punch", 81},
                                       {"punch1", 81},
                                       {"punch2", 85},
                                       {"punch3", 86},
                                       {"trooperaccess", 69},
                                       {"throw1", 101},
                                       {"hunteraccess", 70},
                                       {"stun1", 167},
                                       {"stunned1", 170},
                                       {"ride", 108},
                                       {"stun_die", 186},
                                       {"ride_buggy", 112},
                                       {"ride_gyrocopter", 131},
                                       {"mechanic1", 323},
                                       {"item_grab", 308},
                                       {"item_pickup", 274},
                                       {"ride_generic", 108},
                                       {"ride_generic_offset", 112},
                                       {"ride_elephant_idle", 131},
                                       {"ride_elephant_walk", 132},
                                       {"ride_elephant_run", 134},
                                       {"ride_horse_idle", 193},
                                       {"ride_horse_walk", 194},
                                       {"ride_horse_run", 195},
                                       {"ride_llama_idle", 196},
                                       {"ride_llama_walk", 197},
                                       {"ride_llama_run", 446},
                                       {"ride_camel_idle", 447},
                                       {"ride_camel_walk", 448},
                                       {"ride_camel_run", 449},
                                       {"ride_motorbike", 450},
                                       {"ride_enemyspeedboat", 451},
                                       {"ride_spdboatvenice", 452},
                                       {"ride_uboatcannon", 453},
                                       {"ride_scooter", 454},
                                       {"ride_flyingwing", 455},
                                       {"ride_rickshaw_idle", 456},
                                       {"ride_rickshaw", 457},
                                       {"ride_gong", 458},
                                       {"ride_launchboat", 459},
                                       {"ride_bicycle_idle", 460},
                                       {"ride_bicycle", 461},
                                       {"post_brick", 434},
                                       {"access_enemysoldier", 173},
                                       {"access_thuggee", 441},
                                       {0}};
extern "C" {
    f32 lightning_sizew[2] = {0.02f, 0.02f};
    f32 lightning_sizel[2] = {0.1f, 0.1f};
    f32 lightning_sizewab[2] = {0.01f, 0.01f};
    f32 lightning_endw[2] = {0.1f, 0.1f};
    i32 lightning_col[2] = {-8355776, -8355776};
}
f32 g_unk009187d4 = 10.0f;
f32 g_unk009187d8 = 0.1f;
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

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
    f32 idle_speed;   // 0x4c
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
    u32 pad138[4];
    u32 flags_13c; // 0x13c
    u32 pad140[1];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    u32 flags_14c; // 0x14c
    u32 pad150[33];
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
    u8 pad244[0x246 - 0x244];
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e[0x24f - 0x24e];
    u8 floor_surface; // 0x24f
    u8 pad250[0x253 - 0x250];
    u8 water_intersects; // 0x253
    u8 pad254[0x257 - 0x254];
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259[0x25c - 0x259];
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870[0x871 - 0x870];
    i8 sock_index; // 0x871
    u8 pad872[0x874 - 0x872];
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898[0x89a - 0x898];
    u8 candidate_count; // 0x89a
    u8 pad89b[0x89c - 0x89b];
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
    u8 gap97c[0x980 - 0x97c];
    f32 context_timer; // 0x980
    u32 pad990[2];
    f32 context_duration; // 0x98c
    u8 gap990[0x994 - 0x990];
    JObj *force_target; // 0x994
    u32 blowup_target;  // 0x998
    u32 b9b0;           // 0x99c
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9a8
    u32 pad9c0[2];
    u8 gap9b4[0x9b6 - 0x9b4];
    u16 start_angle;       // 0x9b6
    u16 w9cc;              // 0x9b8
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9bf - 0x9bc];
    u8 turn_direction; // 0x9bf
    u8 gap9c0[0x9c1 - 0x9c0];
    u8 landing_followup; // 0x9c1
    u8 combo_stage;      // 0x9c2
    u8 context_phase;    // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9c7 - 0x9c6];
    u8 b9dd; // 0x9c7
    u8 b9df; // 0x9c8
    u8 b9e0; // 0x9c9
    u8 pad9ca[0x9cc - 0x9ca];
    u32 context_flags; // 0x9cc
    u32 pad9e8[96];
    u32 glow_pending; // 0xb50
    u32 padb6c[3];
    f32 glow_radius; // 0xb60
    u32 padb7c[1];
    u8 padb68[0xb6b - 0xb68];
    u8 glow_pending_kind; // 0xb6b
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1080
    f32 current_speed_mul;        // 0x10c0
    f32 current_speed_bias;       // 0x10c4
    u32 plb1x_ad1_0e0[19];
    JPad *pad; // 0x1114
    u32 pad1130[2];
    void *incoming_part; // 0x1120
    void *blocked_part;  // 0x1124
    u32 pad1140[1];
    struct JHeld *held; // 0x112c
    u32 pad1148[4];
    JObj *takeover_source; // 0x1140
    u8 pad1144[0x1168 - 0x1144];
    JObj *block_attacker;   // 0x1168
    JObj *incoming_melee;   // 0x116c
    JObj *incoming_special; // 0x1170
    JBolt *incoming_bolt;   // 0x1174
    void *blocked_bolt;     // 0x1178
    u32 plb1x_ad1_1b0[2];
    u32 p11b8; // 0x1184
    u32 plb1x_ad1_1bc[3];
    f32 f11c8; // 0x1194
    u32 pad1da4[6];
    f32 f11e4; // 0x11b0
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1220
    f32 thrust_effect_scale; // 0x1224
    u32 plb1x_ad1_25c[3];
    f32 boundary_turn_timer; // 0x1234
    u8 pad1238[0x127a - 0x1238];
    u16 alternate_animation; // 0x127a
    u32 pad1300[1];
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
    u8 pad1299[0x129c - 0x1299];
    u32 pad1320[1];
    u8 pad12a0[0x12a1 - 0x12a0];
    u8 in_narrow_socket; // 0x12a1
    u8 pad12a2[0x12a4 - 0x12a2];
    u8 b1328; // 0x12a4
    u8 b1329; // 0x12a5
    u8 pad12a6[0x12aa - 0x12a6];
    u16 lean_angle_132e; // 0x12aa
    u32 pad1330[4];
    f32 turn_seek; // 0x12bc
    u32 pad1344[42];
    f32 run_speed_override; // 0x1368
    u8 pad136c[0x1370 - 0x136c];
    u32 flags_140c; // 0x1370
    u32 flags_1410; // 0x1374
    u32 flags_1414; // 0x1378
    u32 flags_1418; // 0x137c
    u32 pad141c[1];
    u8 use_action; // 0x1384
    u8 pad1385[0x1388 - 0x1385];
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x13a4
    u32 pad144c[68];
    f32 hover_height_override; // 0x14c0
    u8 pad14c4[0x14f8 - 0x14c4];
    u16 w159c; // 0x14f8
    u8 pad14fa[0x14fc - 0x14fa];
    u32 pad15a0[2];
    u8 pad1504[0x1506 - 0x1504];
    u16 previous_movement_angle; // 0x1506
    u32 plb1x_ad1_5ac[1];
    i16 id; // 0x150c
    u8 pad150e[0x1510 - 0x150e];
    u32 pad15b4[3];
    u8 pad151c[0x151e - 0x151c];
    u8 movement_mode; // 0x151e
    u8 pad151f[0x1520 - 0x151f];
    u32 pad15c4[14];
    JPull *pull; // 0x1558
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1564
    u32 pad1614[11];
    u16 jump_anim; // 0x159c
    u8 pad159e[0x15b0 - 0x159e];
};

struct __declspec(align(16)) VuVec_move {
    f32 x, y, z, w;

    VuVec_move() {
    }

    VuVec_move(const nuvec_s &v);
    f32 Length() const;
    f32 Dot(const VuVec_move &o) const;
    VuVec_move operator-(const VuVec_move &o) const;
    VuVec_move operator*(f32 s) const;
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

inline VuVec_move::VuVec_move(const nuvec_s &v) {
    f32 vy = v.y;
    f32 vz = v.z;
    x = v.x;
    y = vy;
    z = vz;
    w = 1.0f;
}

inline f32 VuVec_move::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

inline VuVec_move VuVec_move::operator-(const VuVec_move &o) const {
    VuVec_move out;
    out.x = x - o.x;
    out.y = y - o.y;
    out.z = z - o.z;
    return out;
}

inline void VuVec_move::NormaliseXYZ() {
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
struct AddPartParams;

extern "C" void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);

Unk4befc0Part *AddPart(Unk4c0de0Add *part);
struct PART_s;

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

struct bolt_s;

struct BoltObj_s;

extern "C" bolt_s *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit);

// from lb1 legogame/move_unk.cpp
static JBolt *BlockFindBolt(JObj *object) {
    void **animations = (void **)object->character_model->model_data_b;
    if (animations[0x1a] != NULL || animations[0x1b] != NULL || animations[0x1c] != NULL) {
        return (JBolt *)FindIncomingBolt((BoltObj_s *)object, 0, 0);
    }
    return NULL;
}

// from lb1 legogame/move_unk.cpp
static JObj *BlockFindSpecialAttack(JObj *object) {
    i32 i;
    JObj *candidate;
    JModelData *animations;
    animations = object->character_model->model_data_b;
    if (animations->anim68 == NULL && animations->anim6c == NULL && animations->anim70 == NULL) {
        return NULL;
    }
    candidate = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        if (candidate != object && (candidate->flags_1fc & 0x1000) != 0 && candidate->dead == 0 && candidate->character_context == 0x5 &&
            (candidate->context_flags & 0xc) == 0 && candidate->force_target == object) {
            return candidate;
        }
    }
    return NULL;
}

extern i16 g_unk009087b0;
extern i16 g_unk009087ac;
extern i16 g_unk009087b8;

// from lb1 legogame/move_unk.cpp
static JObj *BlockFindAttack(JObj *object) {
    i32 i;
    JObj *candidate;
    JModelData *animations;
    if ((object->character_data->model_flags & 8) == 0 && UAT(object, 0x150c, i16) != g_unk009087b0 &&
        UAT(object, 0x150c, i16) != g_unk009087ac) {
        return NULL;
    }
    animations = object->character_model->model_data_b;
    if (animations->anim68 == NULL && animations->anim6c == NULL && animations->anim70 == NULL) {
        return NULL;
    }
    candidate = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        if (candidate != object && (candidate->flags_1fc & 0x1000) != 0 && candidate->dead == 0 && candidate->character_context == 0x26 &&
            candidate->force_target == object) {
            if (UAT(candidate, 0x150c, i16) != g_unk009087b8 || candidate->context_animation != 0x56 ||
                (candidate->context_flags & 0x40) == 0) {
                return candidate;
            }
        }
    }
    return NULL;
}

JObj *Unk_InlineUser_004bfd10(JObj *object) {
    return BlockFindAttack(object);
}

JObj *Unk_InlineUser_004bfc80(JObj *object) {
    return BlockFindSpecialAttack(object);
}

JBolt *Unk_InlineUser_004bfc40(JObj *object) {
    return BlockFindBolt(object);
}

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
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

void PlayJumpSfx(GameObject_s *object_, i32 type);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

// from lb1 legogame/move_unk.cpp
static void FUN_004bfe80(GameObject_s *go, i32 variant) {
    JObj *object = (JObj *)go;
    object->velocity_y = object->character_data->game_character->second_jump_speed;
    object->context_flags &= 0xfffdffff;
    object->character_context = 0;
    object->b9df = 2;
    if (variant) {
        object->context_animation = 0xc;
        object->context_flags |= 0x4000;
    } else {
        object->context_animation = 0x12;
        object->context_flags &= 0xffffbfff;
    }
    object->flags_130c |= 0x200000;
    object->context_timer = 0.0f;
    object->f11e4 = 0.0f;
    object->context_flags &= 0xffeedfff;
    object->f11c8 = 0.0f;
    object->b24d = 0;
    object->w159c = 0;
    object->p11b8 = 0;
    PlayJumpSfx((GameObject_s *)object, 2);
    ResetAnimPacket((ANIMPACKET_s *)((u8 *)object + 8), object->context_animation);
    object->f978 = 0.0f;
    if ((object->flags_1fc & 0x80) != 0) {
        object->flags_140c |= 0x2000;
    }
}

struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);

// from lb1 legogame/move_unk.cpp
static i32 FUN_004bff80(JObj *o) {
    if (NewBlockAction((Unk63a200Obj *)o) != 0) {
        o->character_context = 0xc;
        o->block_latch = 0;
        if (o->incoming_bolt != NULL) {
            o->blocked_bolt = o->incoming_bolt;
            o->blocked_part = NULL;
            o->context_timer = 0.3f;
            o->block_attacker = NULL;
            o->blocked_attack_stage = 0;
        } else {
            o->blocked_bolt = NULL;
            if (o->incoming_part != NULL) {
                o->blocked_part = o->incoming_part;
                o->context_timer = 0.3f;
                o->block_attacker = NULL;
                o->blocked_attack_stage = 0;
            } else if (o->incoming_special != NULL) {
                o->blocked_part = NULL;
                o->context_timer = 0.1f;
                o->block_attacker = o->incoming_special;
                o->blocked_attack_stage = (u8)o->incoming_special->context_animation;
                o->flags_130c |= 0x40000000;
            } else if (o->incoming_melee != NULL) {
                o->block_attacker = o->incoming_melee;
                o->blocked_part = NULL;
                o->context_timer = 0.1f;
                o->blocked_attack_stage = o->incoming_melee->combo_stage + 1;
            } else {
                o->blocked_part = NULL;
                o->context_timer = 0.3f;
                o->block_attacker = NULL;
                o->blocked_attack_stage = 0;
            }
        }
        return 1;
    }
    o->character_context = 0xff;
    return 0;
}

i32 Unk_InlineUser_004bff80(JObj *o) {
    return FUN_004bff80(o);
}

void Unk_InlineUser_004bfe80(GameObject_s *go, i32 variant) {
    FUN_004bfe80(go, variant);
}

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

extern "C" CHARCONTEXTINFO *CInfo;
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_);

// from lb1 legogame/move_unk.cpp
u32 ObjBlocking(GameObject_s *object) {
    GameObject_s *o = (GameObject_s *)object;
    u64 f = ((CInfoEntry *)CInfo)[o->b9db].flags;
    if ((f & 0x4000000) != 0 || ((f & 0x8000000) != 0 && (o->flags9e4 & 0x40000)) ||
        SpecialMove_VictimIgnoreAttacks((GameObject_s *)o) != 0) {
        return 1;
    }
    return (o->flags1418 >> 8) & 1;
}

JObj *BlockFindAttack(JObj *object);

struct Unk4c1900 {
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

i32 FUN_004c0900(JObj *object, f32 range, i32 update_heading, i32 mode);
void FUN_004c1990(GameObject_s *go, i32 variant);
i32 FUN_004c1a90(JObj *o);
void FUN_0063a620(char *obj);

struct JObj_4c0120 {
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
    u32 pad97c[3];
    f32 f988;
    f32 context_timer;
    u32 pad990[2];
    f32 context_duration;
    u32 pad99c[3];
    JObj_4c0120 *force_target;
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
    u8 pad9d2;
    u8 pad9d3;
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
    u32 pad9e8[96];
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
    JObj_4c0120 *takeover_source;
    u32 pad115c[16];
    JObj_4c0120 *block_attacker;
    JObj_4c0120 *incoming_melee;
    JObj_4c0120 *incoming_special;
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
    u32 pad1344[42];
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
static void FUN_004c0120(JObj_4c0120 *object, i32 pressed, i32 held, i32 jump_pressed, i32 allow_start) {
    JObj_4c0120 *attacker;
    f32 remaining;
    if ((object->flags_130c & 0x40000) != 0 && object->pad131d == 0) {
        JBolt *bolt;
        JObj_4c0120 *melee;
        bolt = BlockFindBolt((JObj *)object);
        object->incoming_bolt = bolt;
        melee = (JObj_4c0120 *)BlockFindAttack((JObj *)object);
        object->incoming_melee = melee;
        object->incoming_special = (JObj_4c0120 *)BlockFindSpecialAttack((JObj *)object);
        if (bolt == NULL && melee == NULL) {
            object->incoming_part = (void *)((Unk4c1900 *)object)->run();
        }
        if ((object->flags_130c & 0x100000) == 0 &&
            (object->incoming_bolt != NULL || object->incoming_melee != NULL || object->incoming_part != NULL) &&
            object->character_context == 0xff) {
            object->flags_130c |= 0x100000;
        }
    }
    if (object->character_context == 0xc) {
        attacker = object->block_attacker;
        if (attacker != NULL && jump_pressed != 0 && ((void **)object->character_model->model_data_b)[0x12] != NULL) {
            FUN_004c0900((JObj *)object, 1.0f, 0, 1);
            FUN_004c1990((GameObject_s *)object, 0);
            return;
        }
        if (object->block_latch == 0) {
            if (attacker != NULL && object->blocked_attack_stage != 0) {
                if ((*(u32 *)((char *)attacker + 0x1fc) & 0x1000) != 0 && *((u8 *)attacker + 0x257) == 0) {
                    if ((object->flags_130c & 0x40000000) != 0) {
                        if (attacker->character_context == 0x26 && attacker->context_animation == (i16)object->blocked_attack_stage) {
                            return;
                        }
                        object->blocked_attack_stage = 0;
                        return;
                    } else {
                        if (attacker->character_context == 5 && *((u8 *)attacker + 0x9c2) + 1 <= object->blocked_attack_stage) {
                            return;
                        }
                        object->blocked_attack_stage = 0;
                        return;
                    }
                }
                object->blocked_attack_stage = 0;
                return;
            }
            remaining = object->context_timer - FRAMETIME;
            object->context_timer = remaining;
            if (remaining <= 0.0f) {
                object->block_latch = 1;
                object->context_timer = 0.2f;
            }
            return;
        }
        if (pressed != 0 && (object->incoming_bolt != NULL || object->incoming_melee != NULL || object->incoming_special != NULL ||
                             object->incoming_part != NULL)) {
            if (FUN_004c1a90((JObj *)object)) {
                return;
            }
        }
        if (held != 0 && object->incoming_bolt != NULL) {
            object->context_timer = 0.2f;
            return;
        }
        remaining = object->context_timer - FRAMETIME;
        object->context_timer = remaining;
        if (remaining <= 0.0f) {
            if (held != 0) {
                FUN_0063a620((char *)object);
                return;
            }
            object->character_context = 0xff;
        }
        return;
    }
    if (*(f32 *)((char *)object + 0x1228) > 0.0f) {
        *(f32 *)((char *)object + 0x1228) -= FRAMETIME;
        return;
    }
    if (allow_start == 0 || pressed == 0 || object->b24d == 0 || (((CInfoEntry *)CInfo)[(i8)object->character_context].flags & 0x20) != 0 ||
        (object->flags_140c & 0x20) == 0 ||
        (object->incoming_bolt == NULL && object->incoming_melee == NULL && object->incoming_special == NULL &&
         object->incoming_part == NULL)) {
        return;
    }
    FUN_004c1a90((JObj *)object);
}

void Unk_InlineUser_004c0120(JObj_4c0120 *object, i32 pressed, i32 held, i32 jump_pressed, i32 allow_start) {
    FUN_004c0120(object, pressed, held, jump_pressed, allow_start);
}

f32 AnimDuration(i32, i32, f32, f32, i32);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// from lb1 legogame/move_unk.cpp
static void FUN_004c05b0(JObj *object) {
    i32 previous_animation = object->context_animation;
    JBolt *bolt = object->incoming_bolt;
    nuvec_s perpendicular = bolt->direction;
    f32 side;
    f32 duration;
    NuVecRotateY(&perpendicular, &perpendicular, 0x4000);
    if ((object->flags_130c & 0x2000) != 0) {
        object->context_animation = object->alternate_animation == 0x26 ? 0x4f : 0x26;
    } else {
        side = (object->collision_position.x - bolt->position.x) * perpendicular.x +
               (object->collision_position.z - bolt->position.z) * perpendicular.z;
        if (side < 0.0f) {
            object->context_animation = 0x4f;
        } else {
            object->context_animation = 0x26;
        }
    }
    object->alternate_animation = object->context_animation;
    if (((void **)object->character_model->model_data_b)[object->context_animation] != 0) {
        duration = AnimDuration((i16)object->id, object->context_animation, 0.0f, 0.0f, 0);
        object->context_timer = duration;
        if (duration > 0.0f) {
            object->character_context = 0x25;
            object->blowup_target = 0;
            object->b9b0 = 0;
            object->landing_followup = 0;
            ResetAnimPacket((ANIMPACKET_s *)((u8 *)object + 8), -1);
            if (object->context_animation == 0x58 && object->pad->input_magnitude > 0.0f) {
                object->force_target = 0;
            } else {
                object->force_target = (JObj *)bolt->owner;
                if (FaceOpponent((GameObject_s *)object, 0)) {
                    object->movement_angle = object->facing_angle;
                    object->movement_facing_angle = object->facing_angle;
                }
            }
        }
    }
    if (object->character_context != 0x25) {
        object->context_animation = previous_animation;
    }
}

void Unk_InlineUser_004c05b0(JObj *object) {
    FUN_004c05b0(object);
}

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern "C" GameObject_s *Player[8];

// from lb1 legogame/move_unk.cpp
i32 FUN_004c07c0() {
    if (((Unk4c3920World *)WORLD)->p130 != 0 && (((Unk4c3920World *)WORLD)->p130[0x7c] & 0x40) != 0) {
        return 0;
    }
    for (i32 index = 0; index < 8; ++index) {
        JObj *object = (JObj *)Player[index];
        if (object != 0) {
            if ((object->character_data->model_flags & 0x2000) != 0) {
                return 0;
            }
            if ((object->flags_1fc & 0x80) != 0 && (object->flags_140c & 1) != 0 &&
                (((void **)object->character_model->model_data_b)[0x4f] != 0 ||
                 ((void **)object->character_model->model_data_b)[0x26] != 0)) {
                return 1;
            }
        }
    }
    return 0;
}

extern i16 g_unk009089d8;
extern i16 g_unk00908730;
extern i16 g_unk0090872c;
extern i16 g_unk00908a44;
extern f32 g_unk00935574;
extern f32 g_unk00935578;
struct CHARACTER_MODEL_LAYERS;
CHARACTER_MODEL_LAYERS *APICharacterLoaded(i32 character_id);

static void FUN_004c0850(GameObject_s *object, f32 *low, f32 *high) {
    if (UAT(object, 0x150c, i16) == g_unk009089d8) {
        CHARACTER_MODEL_LAYERS *model = APICharacterLoaded(g_unk00908730);
        if (model != NULL && UAT(UAT(model, 0xc, char *), 0xb8, i32) != 0) {
            *low = 0.6f;
            *high = 0.6f;
            return;
        }
    }
    if (UAT(object, 0x150c, i16) == g_unk0090872c) {
        *low = 1.0f;
        *high = 1.0f;
    } else if (UAT(object, 0x150c, i16) == g_unk00908a44) {
        *low = 0.0f;
        *high = 0.0f;
    } else {
        *low = g_unk00935574;
        *high = g_unk00935578;
    }
}

void Unk_InlineUser_004c0850(GameObject_s *object, f32 *low, f32 *high) {
    FUN_004c0850(object, low, high);
    FUN_004c0850(object + 1, low + 1, high + 1);
}

#define CLS (*(char **)(*(char **)(o + 0x54) + 0x24))

#undef O
#undef R
#undef CLS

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
        NuVecSub((nuvec_s *)d, &cur, (nuvec_s *)horizontal);
        time = NuVecMag((nuvec_s *)d) / spd;
        NuVecAddScale(&cur, (nuvec_s *)q, (nuvec_s *)r, time);
    }
    xz = NuVecXZDist(&cur, (nuvec_s *)p, 0);
    time = xz / spd;
    vertical_delta = cur.y - p[1];
    vertical_speed = vertical_delta / (FRAMETIME + time) - grav * 0.5 * time;
    angle = NuAtan2D(cur.x - p[0], cur.z - p[2]);
    out[0] = spd * NuSinApprox(angle);
    out[1] = vertical_speed;
    out[2] = spd * NuSinApprox(angle + 0x4000);
}

// from lb1 legogame/move_unk.cpp
static i32 GetBladeJoints(JObj *object, i32 joints[2], i32 blade, i32 *streak_blade) {
    i32 local_blade;
    if (object->origin_joint_ready == 0 || (object->flags_130c & 0x10000000) == 0) {
        return 0;
    }
    i32 *out = streak_blade ? streak_blade : &local_blade;
    streak_blade = out;
    *streak_blade = blade;
    joints[0] = object->character_data->game_character->streak_joints[*out][0];
    if (joints[0] == -1 || object->character_model->poi[joints[0]] == NULL) {
        return 0;
    }
    joints[1] = object->character_data->game_character->streak_joints[*streak_blade][1];
    if (joints[1] == -1 || object->character_model->poi[joints[1]] == NULL) {
        return 0;
    }
    return 1;
}

i32 Unk_InlineUser_004c1e20(JObj *object, i32 joints[2], i32 blade, i32 *streak_blade) {
    return GetBladeJoints(object, joints, blade, streak_blade);
}

// from lb1 legogame/move_unk.cpp
i32 Unk_JumpSlotFromId(i32 id, i32 *next_out) {
    i32 slot = -1;
    i32 next = -1;
    if (id == 0x8f) {
        slot = 0;
        next = id + 1;
    } else if (id == 0x91) {
        slot = 1;
        next = id + 1;
    } else if (id == 0x93) {
        slot = 2;
        next = id + 1;
    } else if (id == 0x95) {
        slot = 3;
        next = id + 1;
    }
    if (next_out != 0) {
        *next_out = next;
    }
    return slot;
}

struct WeaponEffect {
    i16 effect; // 0x00
    u8 unk_02[14];
};

extern WeaponEffect g_unk009167ac[];
extern i16 g_unk0090889c;
struct CHEAT_s;
struct APIDEBRISSYS_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern i16 g_unk009087b4;
extern CHEAT_s g_unk00909b20;
struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *object);

void FUN_004c1f20(GameObject_s *object) {
    i32 effect = UAT(object, 0x12a9, i8) != -1 ? g_unk009167ac[UAT(object, 0x12a9, i8)].effect : -1;
    i32 count;
    if (UAT(object, 0x150c, i16) == g_unk0090889c) {
        count = 4;
    } else {
        count = UAT(object, 0x150c, i16) == g_unk009087b4 ? 2 : 1;
    }
    for (i32 i = 0; i < count; i++) {
        i32 type = effect;
        if (UAT(object, 0x150c, i16) == g_unk0090889c && !(UAT(object, 0x24c, i8) != -1 && Cheat_IsOn(&g_unk00909b20)) &&
            !(UAT(object, 0x24c, i8) != -1 && FUN_00422bb0((Unk426f80Obj *)object))) {
            if (i == 0 || i == 3) {
                type = 3;
            } else {
                type = 2;
            }
        } else if (effect == -1) {
            continue;
        }
        if (UAT(object, 0x258, u8) != 0 && UAT(object, 0x1288, u32) & 0x10000000) {
            char *data = UAT(UAT(object, 0x54, char *), 0x24, char *);
            i32 a = UAT(data, 0x188 + i * 2, i8);
            if (a != -1 && UAT(UAT(object, 0x50, char *), 0x14 + a * 4, i32) != 0) {
                i32 b = UAT(data, 0x189 + i * 2, i8);
                if (b != -1 && UAT(UAT(object, 0x50, char *), 0x14 + b * 4, i32) != 0) {
                    nuvec_s pos[3];
                    pos[0] = UAT(object, 0xbb0 + a * 0x40, nuvec_s);
                    pos[2] = UAT(object, 0xbb0 + b * 0x40, nuvec_s);
                    NuVecAdd(&pos[1], &pos[0], &pos[2]);
                    NuVecScale(&pos[1], &pos[1], 0.5f);
                    for (i32 j = 0; j < 3; j++) {
                        AddGameDebris(UAT(WORLD, 0x138, APIDEBRISSYS_s *), type, &pos[j]);
                    }
                }
            }
        }
    }
}

i32 rtlDynamicEnable(i32 id, i32 enabled);
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
i32 rtlDynamicSetColours(i32 id, nuvec_s *colour, nuvec_s *secondary);
i32 rtlDynamicSetPos(i32 id, nuvec_s *position);

struct StreakConfig {
    u8 gap0[0x188 - 0x0];
    i8 streak_joints[4][2];
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x9099e8, named after its text.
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
struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *obj);

struct BladeColour {
    u8 pad0[6];
    u8 colour[3];
    u8 pad9[7];
};

extern i16 g_unk00941770[4][8];

extern i16 g_unk0090889c;

// from lb1 legogame/move_unk.cpp
static void FUN_004c3850(GameObject_s *go) {
    char *o = (char *)go;
    if (*(i32 *)(o + 0x1264) != -1) {
        nuvec_s colour;
        nuvec_s position;
        nuvec_s delta;
        char *target;
        if (*(u8 *)(o + 0x9c5) == 0x1b && (*(u32 *)(o + 0x1288) & 0x100) != 0 && (*(u32 *)(o + 0x1288) & 0x400) == 0 &&
            (target = *(char **)(o + 0x994)) != 0) {
            f32 radius;
            rtlDynamicEnable(*(i32 *)(o + 0x1264), 1);
            radius = (f32)(NuVecDist((nuvec_s *)(target + 0x80), (nuvec_s *)(o + 0x80), &delta) * 0.5);
            rtlDynamicSetRadii(*(i32 *)(o + 0x1264), radius, (f32)(radius + 0.5));
            colour.x = 0.0f;
            colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
            colour.z = colour.y;
            rtlDynamicSetColours(*(i32 *)(o + 0x1264), &colour, 0);
            position.x = (f32)(delta.x * 0.5 + *(f32 *)(o + 0x80));
            position.y = (f32)(delta.y * 0.5 + *(f32 *)(o + 0x84));
            position.z = (f32)(delta.z * 0.5 + *(f32 *)(o + 0x88));
            rtlDynamicSetPos(*(i32 *)(o + 0x1264), &position);
        } else if (*(f32 *)(o + 0x11a4) > 0.0f && *(u8 *)(o + 0x129a) != 0) {
            i32 i;
            i32 point_count;
            f32 radius;
            f32 brightness;
            f32 blend;
            i32 blade;
            position = v000;
            point_count = 0;
            for (i = 0; i < 4; ++i) {
                StreakConfig *data;
                i32 first;
                i32 second;
                if (*(u8 *)(o + 0x258) == 0 || (*(u32 *)(o + 0x1288) & 0x10000000) == 0) {
                    continue;
                }
                data = *(StreakConfig **)(*(char **)(o + 0x54) + 0x24);
                first = data->streak_joints[i][0];
                if (first == -1 || *(i32 *)(*(char **)(o + 0x50) + 0x14 + first * 4) == 0) {
                    continue;
                }
                second = data->streak_joints[i][1];
                if (second == -1 || *(i32 *)(*(char **)(o + 0x50) + 0x14 + second * 4) == 0) {
                    continue;
                }
                NuVecAdd(&position, &position, (nuvec_s *)(o + 0xbb0 + first * 64));
                NuVecAdd(&position, &position, (nuvec_s *)(o + 0xbb0 + second * 64));
                point_count += 2;
            }
            if (point_count <= 0) {
                return;
            }
            NuVecScale(&position, &position, 1.0f / point_count);
            rtlDynamicEnable(*(i32 *)(o + 0x1264), 1);
            radius = (f32)(*(f32 *)(o + 0x11ac) * 3.0 * *(f32 *)(o + 0x11a4) * *(f32 *)(o + 0xa8));
            rtlDynamicSetRadii(*(i32 *)(o + 0x1264), (f32)(radius + 0.25), (f32)(radius + 0.5));
            brightness = qrand() < 0x8000 ? 0.003921569f : 0.007843138f;
            blade = -1;
            if (*(i8 *)(o + 0x24c) != -1 && Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE])) {
                blade = 0;
            } else if (*(i8 *)(o + 0x24c) != -1 && FUN_00422bb0((Unk426f80Obj *)go)) {
                blade = 3;
            } else if (*(i16 *)(o + 0x150c) == g_unk0090889c) {
                nuvec_s end_colour;
                colour.x = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[1].colour[0];
                colour.y = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[1].colour[1];
                colour.z = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[1].colour[2];
                end_colour.x = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[2].colour[0];
                end_colour.y = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[2].colour[1];
                end_colour.z = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[2].colour[2];
                blend = (f32)((NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 2.0f) * 0.5 * 65536.0)) + 1.0) * 0.5);
                colour.x = (end_colour.x - colour.x) * blend + colour.x;
                colour.y = (end_colour.y - colour.y) * blend + colour.y;
                colour.z = (end_colour.z - colour.z) * blend + colour.z;
                colour.x *= brightness;
                colour.y *= brightness;
                colour.z *= brightness;
            } else {
                blade = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x1a1);
            }
            if (blade != -1) {
                colour.x = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[0] * brightness;
                colour.y = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[1] * brightness;
                colour.z = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[2] * brightness;
            }
            rtlDynamicSetColours(*(i32 *)(o + 0x1264), &colour, 0);
            rtlDynamicSetColours(*(i32 *)(o + 0x1264), &colour, 0);
            rtlDynamicSetPos(*(i32 *)(o + 0x1264), &position);
        }
    }
}

void FUN_004c3e70(GameObject_s *object) {
    if (object != NULL) {
        UAT(object, 0x1268, i32) = 0;
        UAT(object, 0x126c, i32) = 0;
    }
}

extern "C" GameObject_s *Player[8];
struct Unklb1x_5f2_880Set;
void Unk_005d68d0(Unklb1x_5f2_880Set *set, f32 *pos, f32 radius, u32 color);

static void FUN_004c3e90(GameObject_s *object) {
    char *world = (char *)WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < 2; i++) {
        nuvec_s direction = v001;
        if (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x1aa + i, i8) != -1) {
            if (object != Player[0] && object != Player[1]) {
                return;
            }
            direction.z = 1.0f;
            NuVecRotateX(&direction, &direction, UAT(object, 0x1594, i32));
            NuVecRotateY(&direction, &direction, UAT(object, 0x246, u16));
            f32 cosine = UAT(object, 0x1590, f32);
            u16 angle = 0x4000 - NuASin(cosine);
            f32 slope = NuSinApprox(angle) / NuSinApprox(angle + 0x4000);
            i32 locator = UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x1aa + i, i8);
            f32 distance = g_unk009187d8 / slope;
            while (distance < g_unk009187d4) {
                nuvec_s position;
                f32 radius = distance * slope;
                distance = distance + radius;
                NuVecScale(&position, &direction, distance);
                NuVecAdd(&position, &position, &UAT(object, 0xbb0 + locator * 0x40, nuvec_s));
                Unk_005d68d0(UAT(world, 0x5324, Unklb1x_5f2_880Set *), &position.x, radius,
                             0xff000000 | ((u32)UAT(object, 0x158c, f32) * 255 & 0xff) << 16 |
                                 ((u32)UAT(object, 0x1588, f32) * 255 & 0xff) << 8 | ((u32)UAT(object, 0x1584, f32) * 255 & 0xff));
                distance = distance + radius;
            }
        }
    }
}

void Unk_InlineUser_004c3e90(GameObject_s *object) {
    FUN_004c3e90(object);
    FUN_004c3e90(object + 1);
}

void Unk_InlineUser_004c3850(GameObject_s *go) {
    FUN_004c3850(go);
}

typedef struct GIZFLOCKPROGRESS_s {
    u32 a0[1];
    u32 a4[1];
    u8 pad8[0x1268 - 0x8];
    u32 a8[1];
    u32 ac[1];
} GIZFLOCKPROGRESS;

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_ClearProgress(void *progress_ptr) {
    GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->a8[0] = 0;
        progress->ac[0] = 0;
    }
}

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
struct Unklb1x_5d7_ee0Node;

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

i32 Cheat_PowerUpActive(i32 index);
extern i32 g_unk00962144;
extern i32 g_unk009cb0d8;

struct BladeInfo {
    u8 pad0[4];
    i16 hit_effect; // 0x4
    u8 pad6[4];
    u8 colour[3]; // 0xa
    u8 pad0d[3];
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *obj);

struct StreakClass {
    u8 pad0[0x1f4];
    i8 blade_colour[4]; // 0x1f4
    u8 pad1f8[0x240 - 0x1f8];
};
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern i16 g_unk00941770[4][8];
f32 StreakTimeFloatFromChar(u8 time);
struct Unk5d7ee0Node;
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour, Unk5d7ee0Node **handle, i32 mode, void *owner);
extern i32 DAT_00965618;
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b, float y_radius_b);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 g_unk009cb094;
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
struct Obj005dfb50;
i32 CannotKill(struct Obj005dfb50 *obj);
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

struct SoundOwnerInfo {
    u8 gap0[0xe8 - 0x0];
    i16 sfx;
};

void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, int flag);
extern int GizmoBlowUp_Hit(GameObject_s *p, nuvec_s *pos, i32 a, f32 r, nuvec_s *lo, nuvec_s *hi, bolt_s *b, i32 c, unsigned char *d);
PART_s *HitParts(GameObject_s *excluded_owner, nuvec_s *points, i32 point_count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, u32 flags);
void KillPart(PART_s *part, i32 reason);
struct Deflector00435ea0;
void DeflectPart(PART_s *part, Deflector00435ea0 *object, f32 speed, f32 gravity, i32 deflect, i32 debris);
extern f32 ForceThrowSpeed;
extern f32 ForceThrowGravity;

// from lb1 legogame/move_unk.cpp
// Weapon streaks, pushes and hits; saga LightSabreStreakCode.

// from lb1 legogame/move_unk.cpp
i32 Unk_004c4170(void) {
    return 0;
}

void FUN_00595d20(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
i32 GameAudio_GetSfxId_00594f80(i32 sfx);

// from lb1 legogame/move_unk.cpp
static void Unk_PlaySfx59(char *obj) {
    FUN_00595d20(GameAudio_GetSfxId_00594f80(0x4f), obj, (nuvec_s *)(obj + 0x80), 0);
}

struct Unk0063a5a0View;
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v);
extern f32 g_unk009c460c;

struct JObj_4c5130 {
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
    u32 pad97c[3];
    f32 f988;
    f32 context_timer;
    u32 pad990[2];
    f32 context_duration;
    u32 pad99c[3];
    JObj_4c5130 *force_target;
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
    u8 pad9d2;
    u8 pad9d3;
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
    u32 pad9e8[96];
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
    JObj_4c5130 *takeover_source;
    u32 pad115c[16];
    JObj_4c5130 *block_attacker;
    JObj_4c5130 *incoming_melee;
    JObj_4c5130 *incoming_special;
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
    u32 pad1344[42];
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

void FUN_004c5130(JObj_4c5130 *object, i32 pressed, i32 held);

void Unk_InlineUser_004c42e0(char *obj) {
    Unk_PlaySfx59(obj);
}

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
