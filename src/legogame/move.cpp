// legogame/move.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/actions/character/tagging.h"
#include "legoapi/actions/combat/fighting.h"
#include "legoapi/actions/combat/hits.h"
#include "legoapi/actions/movement/climbing.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/transport/ledge.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/transport/tubes.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/thermaldetonators.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/fx/explosions.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/screens/arcade.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/tightrope.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/rtl.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include <stdlib.h>
#include "legoapi/actions/character/snake.h"
#include "legoapi/actions/combat/whip.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

// Two of the header's statics, renamed: saga's headers declare the globals.
#define NuFsign NuFsignLocal
#define NuASin NuASinLocal
#include "lb1/nu2api/numath/nuinline_unk.h"
#undef NuASin
#undef NuFsign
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
static f32 g_unk00916770 = 5.0f;
static f32 g_unk00916774 = 15.0f;
static f32 g_unk00916778 = 25.0f;
static f32 g_unk0091677c = 35.0f;
static f32 g_unk00916780 = 0.5f;
static f32 g_unk00916784 = 0.25f;
static f32 g_unk00916788 = 8.0f;
static f32 g_unk0091678c = 1.0f;
f32 g_unk00916790 = 1.0f;
f32 g_unk00916794 = -35.0f;

static nuvec_s g_unk00916798 = {0.2f, 0.0f, 0.2f};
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

// from lb1 batman/hub_unk.cpp
i16 NuACos(f32 cos) {
    return 0x4000 - NuASinLocal(cos);
}

f32 Unk_InlineUser_004b7930(f32 f) {
    return NuFsignLocal(f);
}

void Unk_InlineUser_004b7c10(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

i16 id_GONKDROID = -1;
f32 rocket_speed = 1.2f;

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

struct JCreature {
    u8 pad0[0xe4];
    u32 e4; // 0xe4
};

struct JModelData {
    u8 pad0[0x68 - 0x0];
    void *anim68;
    void *anim6c;
    void *anim70;
    u8 pad74[0x104 - 0x74];
    void *anim104;
    u8 pad108[0x124 - 0x108];
    void *anim124;
};

struct JModel {
    u8 pad0[0xc - 0x0];
    JModelData *model_data_b;
    u8 pad10[0x14 - 0x10];
    void *poi[0x40];
};

struct JGameChar {
    u8 pad0[0x4c - 0x0];
    f32 idle_speed;
    f32 tiptoe_speed;
    f32 walk_speed;
    f32 run_speed;
    u8 pad5c[0x64 - 0x5c];
    f32 unknown_bc;
    f32 jump_speed;
    f32 jump_duration;
    u8 pad70[0x74 - 0x70];
    f32 second_jump_speed;
    u8 pad78[0x80 - 0x78];
    f32 velocity_seek_rate;
    u8 pad84[0xb0 - 0x84];
    f32 turn_rate;
    f32 high_speed_turn_rate;
    f32 acceleration_time;
    f32 deceleration_time;
    u8 padc0[0xd8 - 0xc0];
    f32 lean_factor;
    f32 second_lean_factor;
    u8 pade0[0xf0 - 0xe0];
    u32 flags_13c;
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144;
    u32 flags_148;
    u32 flags_14c;
    u8 pad104[0x188 - 0x104];
    i8 streak_joints[0x20][2];
    u8 pad1c8[0x238 - 0x1c8];
};

struct JCharData {
    u8 pad0[0x4 - 0x0];
    u32 model_flags;
    u8 pad8[0x24 - 0x8];
    JGameChar *game_character;
    u8 pad28[0x30 - 0x28];
    f32 collision_radius;
    u8 pad34[0x3c - 0x34];
    f32 model_scale;
};
struct JObj;

struct JNearest {
    JObj *owner; // 0x0
};

struct JTube {
    u8 pad0[0x28];
    f32 angle; // 0x28, degrees
    u8 pad2c[0x34 - 0x2c];
    f32 momentum_y; // 0x34
    u8 pad38[0x44 - 0x38];
    u8 flags; // 0x44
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

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
};

struct JBolt {
    u32 pad0[1];
    void *owner; // 0x4
    u32 pad8[32];
    nuvec_s position; // 0x88
    u32 pad94[6];
    nuvec_s direction; // 0xac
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

struct JObj {
    u8 pad0[0x4 - 0x0];
    JCreature *creature;
    u32 anim_packet[1];
    u8 padc[0x50 - 0xc];
    JModel *character_model;
    JCharData *character_data;
    u16 movement_facing_angle;
    u16 facing_angle;
    nuvec_s position;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u8 pada4[0x17c - 0xa4];
    f32 unknown_17c;
    u8 pad180[0x188 - 0x180];
    f32 collision_max_y;
    u8 pad18c[0x1dc - 0x18c];
    f32 unknown_1dc;
    f32 unknown_1e0;
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags_1f8;
    u32 flags_1fc;
    f32 movement_direction_x;
    u8 pad204[0x208 - 0x204];
    f32 movement_direction_z;
    u8 pad20c[0x21c - 0x20c];
    f32 unknown_21c;
    f32 water_height;
    u8 pad224[0x244 - 0x224];
    u8 pad244[0x246 - 0x244];
    u16 movement_angle;
    u32 pad248[1];
    u8 player_index;
    u8 b24d;
    u8 pad24e[0x24f - 0x24e];
    u8 floor_surface;
    u8 pad250[0x253 - 0x250];
    u8 water_intersects;
    u8 pad254[0x257 - 0x254];
    u8 dead;
    u8 origin_joint_ready;
    u8 pad259[0x364 - 0x259];
    JNearest *nearest_opponent;
    f32 nearest_opponent_metric;
    u8 pad36c[0x374 - 0x36c];
    JNearest *ai_opponent;
    u8 pad378[0x871 - 0x378];
    i8 sock_index;
    u8 pad872[0x878 - 0x872];
    nuvec_s sock_midpoint;
    u8 pad884[0x894 - 0x884];
    u16 sock_pitch;
    u16 sock_heading;
    u8 pad898[0x89a - 0x898];
    u8 candidate_count;
    u8 pad89b[0x8a8 - 0x89b];
    f32 unknown_8a8;
    u8 pad8ac[0x8b0 - 0x8ac];
    f32 unknown_8b0;
    f32 contact_normal_x;
    f32 unknown_8b8;
    f32 contact_normal_z;
    u8 pad8c0[0x958 - 0x8c0];
    nuvec_s ai_update_position;
    u8 pad964[0x968 - 0x964];
    f32 f968;
    u8 pad96c[0x978 - 0x96c];
    f32 f978;
    u8 gap97c[0x980 - 0x97c];
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x990 - 0x98c];
    u8 gap990[0x994 - 0x990];
    JObj *force_target;
    u32 blowup_target;
    u32 b9b0;
    u8 pad9a0[0x9a8 - 0x9a0];
    JTube *attached_tube;
    u8 pad9ac[0x9b4 - 0x9ac];
    u8 gap9b4[0x9b6 - 0x9b4];
    u16 start_angle;
    u16 w9cc;
    i16 context_animation;
    u8 pad9bc[0x9bf - 0x9bc];
    u8 turn_direction;
    u8 gap9c0[0x9c1 - 0x9c0];
    u8 landing_followup;
    u8 combo_stage;
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 character_context;
    u8 pad9c6[0x9c7 - 0x9c6];
    u8 b9dd;
    u8 b9df;
    u8 b9e0;
    u8 pad9ca[0x9cc - 0x9ca];
    u32 context_flags;
    u8 pad9d0[0xb50 - 0x9d0];
    u32 glow_pending;
    u8 padb54[0xb60 - 0xb54];
    f32 glow_radius;
    u8 padb64[0xb6b - 0xb64];
    u8 glow_pending_kind;
    u8 padb6c[0x1080 - 0xb6c];
    u8 vehicle_orientation[0x40];
    f32 current_speed_mul;
    f32 current_speed_bias;
    u32 plb1x_ad1_0e0[19];
    JPad *pad;
    u8 pad1118[0x1120 - 0x1118];
    void *incoming_part;
    void *blocked_part;
    u8 pad1128[0x112c - 0x1128];
    struct JHeld *held;
    u8 pad1130[0x1140 - 0x1130];
    JObj *takeover_source;
    u8 pad1144[0x1168 - 0x1144];
    JObj *block_attacker;
    JObj *incoming_melee;
    JObj *incoming_special;
    JBolt *incoming_bolt;
    void *blocked_bolt;
    u32 plb1x_ad1_1b0[2];
    u32 p11b8;
    u32 plb1x_ad1_1bc[3];
    f32 f11c8;
    u8 pad1198[0x11b0 - 0x1198];
    f32 f11e4;
    u8 pad11b4[0x1220 - 0x11b4];
    f32 speed_boost;
    f32 thrust_effect_scale;
    u32 plb1x_ad1_25c[3];
    f32 boundary_turn_timer;
    u8 gap1238[0x1274 - 0x1238];
    u16 current_input_angle;
    u16 previous_boundary_angle;
    u16 w12fc;
    u16 alternate_animation;
    u8 pad127c[0x1280 - 0x127c];
    u16 lean_angle_1304;
    i16 lean_angle_1306;
    u16 lean_angle_1308;
    u8 pad1286[0x1288 - 0x1286];
    u32 flags_130c;
    u32 flags_1310;
    u8 effect_noise[4];
    u8 blocked_attack_stage;
    u8 block_latch;
    u8 b131a;
    u8 pad1297[0x1298 - 0x1297];
    u8 b131c;
    u8 pad1299[0x12a1 - 0x1299];
    u8 in_narrow_socket;
    u8 pad12a2[0x12a4 - 0x12a2];
    u8 b1328;
    u8 b1329;
    u8 pad12a6[0x12aa - 0x12a6];
    u16 lean_angle_132e;
    u8 pad12ac[0x12bc - 0x12ac];
    f32 turn_seek;
    u8 pad12c0[0x1368 - 0x12c0];
    f32 run_speed_override;
    u8 pad136c[0x1370 - 0x136c];
    u32 flags_140c;
    u32 flags_1410;
    u32 flags_1414;
    u32 flags_1418;
    u8 pad1380[0x1384 - 0x1380];
    u8 use_action;
    u8 pad1385[0x13a4 - 0x1385];
    nuvec_s target_velocity;
    u8 pad13b0[0x14c0 - 0x13b0];
    f32 hover_height_override;
    u8 pad14c4[0x14f8 - 0x14c4];
    u16 w159c;
    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u32 plb1x_ad1_5ac[1];
    i16 id;
    u8 pad150e[0x151e - 0x150e];
    u8 movement_mode;
    u8 pad151f[0x1558 - 0x151f];
    JPull *pull;
    u8 pad155c[0x1564 - 0x155c];
    nuvec_s launch_origin;
    u8 pad1570[0x15ac - 0x1570];
    u16 jump_anim;
    u8 pad15ae[0x15b0 - 0x15ae];
};

struct JForce {
    u32 pad0[4];
    nuvec_s file_position; // 0x10
    u32 pad1c[21];
    f32 horizontal_range; // 0x70
};
struct HeadObj;
#define JF(T, o) (*(T *)(obj + (o)))
struct Unk_GameObject50;
struct Unk_GameObject54;
struct Unk_GameObject112c;

struct GameObject_s {
    struct GameObject_s *objptr;
    u8 pad4[0x8 - 0x4];
    f32 anim_time;
    u8 padc[0x1c - 0xc];
    f32 blend_target_time;
    u8 pad20[0x38 - 0x20];
    u8 anim_flags;
    u8 anim_blending;
    u8 pad3a[0x3e - 0x3a];
    i16 animation_index;
    u8 pad40[0x42 - 0x40];
    i16 requested_anim;
    u8 pad44[0x4a - 0x44];
    i16 overlay_animation;
    u8 pad4c[0x50 - 0x4c];
    struct Unk_GameObject50 *p50;
    struct Unk_GameObject54 *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s previous_velocity;
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s v98;
    u8 pada4[0xa8 - 0xa4];
    f32 scale;
    u8 padac[0x178 - 0xac];
    nuvec_s collision_min;
    nuvec_s collision_max;
    nuvec_s upper_position;
    nuvec_s lower_position;
    u8 pad1a8[0x1dc - 0x1a8];
    f32 radius;
    u8 pad1e0[0x1e8 - 0x1e0];
    u64 collide_mask;
    u64 collide_with;
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 b1fc_0 : 1;
            u32 : 6;
            u32 player_active : 1;
            u32 : 4;
            u32 is_character : 1;
        };
    };

    u8 pad200[0x218 - 0x200];
    f32 previous_floor_height;
    f32 f21c;
    u8 pad220[0x244 - 0x220];
    u16 pitch_angle;
    u16 movement_angle;
    u16 roll_angle;
    u8 pad24a[0x24c - 0x24a];
    char b24c;
    i8 ground_flags;
    u8 previous_ground_flags;
    u8 pad24f[0x251 - 0x24f];
    i8 surface;
    u8 pad252[0x254 - 0x252];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 b258;
    u8 object_id;
    u8 pad25a[0x364 - 0x25a];
    struct GameObject_s *nearest_opponent;
    f32 nearest_opponent_metric;
    u8 pad36c[0x870 - 0x36c];
    u8 sock_position[0x38];
    u8 pad8a8[0x8b4 - 0x8a8];
    nuvec_s contact_normal;
    u8 pad8c0[0x94c - 0x8c0];
    nuvec_s external_force;
    nuvec_s launch_origin;
    nuvec_s v964;
    u8 pad970[0x978 - 0x970];
    f32 jump_press_timer;
    f32 f97c;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    struct GameObject_s *force_target;
    struct GIZMOBLOWUP_s *blowup_target;
    void *p99c;
    u8 pad9a0[0x9a8 - 0x9a0];
    struct PART_s *part;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation;
    i16 s9bc;
    u8 b9be;
    u8 pad9bf[0x9c0 - 0x9bf];
    u8 input_latched;
    u8 landing_followup;
    u8 b9c2;
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char character_context;
    u8 b9c6;
    u8 pad9c7[0x9c8 - 0x9c7];
    u8 action_movement_state;
    u8 jump_sequence;
    u8 pad9ca[0x9cb - 0x9ca];
    i8 hit_variant;

    union {
        u32 context_variant_flags;
        u8 b9cc;

        struct {
            u32 : 9;
            u32 grabbing : 1;
        };
    };

    u8 pad9d0[0xb08 - 0x9d0];
    struct PLAYERITEM_s *current_item;
    u8 padb0c[0xb40 - 0xb0c];
    nuvec_s glow_position;
    void *glow_object;
    void *glow_pending;
    f32 glow_alpha;
    f32 glow_target;
    f32 glow_recovery;
    f32 glow_radius;
    f32 glow_hold;
    i16 glow_model;
    u8 glow_kind;
    u8 glow_pending_kind;
    u8 padb6c[0xb80 - 0xb6c];
    numtx_s locator_matrices[20];
    u8 pad1080[0x10cc - 0x1080];
    nuvec_s weapon_shake;
    nuvec_s camera_screen_position;
    u8 pad10e4[0x10f0 - 0x10e4];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    u8 pad1108[0x1114 - 0x1108];
    struct Unk_GameObject112c *p1114;
    u8 pad1118[0x1120 - 0x1118];
    struct PART_s *incoming_part;
    u8 pad1124[0x112c - 0x1124];
    struct SUIT_s *p112c;
    u8 pad1130[0x1134 - 0x1130];
    struct TORPEDOPACKET_s *torpedo;
    u8 pad1138[0x1140 - 0x1138];
    struct GameObject_s *p1140;
    u8 pad1144[0x114c - 0x1144];
    i32 i114c;
    u8 pad1150[0x1168 - 0x1150];
    struct GameObject_s *block_attacker;
    struct GameObject_s *incoming_melee;
    struct GameObject_s *incoming_special;
    struct bolt_s *incoming_bolt;
    u8 pad1178[0x1180 - 0x1178];
    struct GameObject_s *force_throw_target;
    struct GameObject_s *airborne_collision_target;
    struct GameObject_s *force_action_target;
    f32 ground_contact_grace_timer;
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer;
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend;
    f32 weapon_scale;
    u8 pad11a8[0x11ac - 0x11a8];
    f32 sabre_collision_radius;
    f32 delayed_turn_timer;
    f32 combo_input_timer;
    u8 pad11b8[0x11c0 - 0x11b8];
    f32 hit_cooldown[5];
    u8 pad11d4[0x11e4 - 0x11d4];
    f32 terrain_origin_floor_offset;
    f32 f11e8;
    u8 pad11ec[0x11f0 - 0x11ec];
    f32 nearby_floor_distance;
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer;
    u8 pad1200[0x1208 - 0x1200];
    f32 f1208;
    u8 pad120c[0x1228 - 0x120c];
    f32 f1228;
    u8 pad122c[0x1234 - 0x122c];
    f32 f1234;
    u8 pad1238[0x123c - 0x1238];
    f32 f1278;
    f32 f1240;
    u8 pad1244[0x1258 - 0x1244];
    nuvec_s reset_velocity;
    i32 dynamic_light_id;
    u8 pad1268[0x1272 - 0x1268];
    u16 force_heading;
    u16 current_input_angle;
    u8 pad1276[0x1282 - 0x1276];
    i16 secondary_lean_angle;
    u8 pad1284[0x1288 - 0x1284];

    union {
        u32 flags1288;

        struct {
            u32 : 7;
            u32 force_choke : 1;
            u32 force_lightning : 1;
            u32 force_take_over : 1;
            u32 force_highlight : 1;
            u32 : 9;
            u32 force_glowing : 1;
        };
    };

    u32 flags128c;
    u8 pad1290[0x1294 - 0x1290];
    u8 blocked_attack_stage;
    u8 block_latch;
    u8 b1296;
    u8 shot_flags;
    u8 jump_variant_state;
    u8 weapon_scale_state;
    u8 sabre_flags;
    u8 pad129b[0x129f - 0x129b];
    u8 gun_side;
    u8 action_suppressed;
    u8 in_narrow_socket;
    u8 batarang_mode;
    u8 attack_locator;
    u8 b12a4;
    u8 b12a5;
    u8 slam_effect;
    u8 pad12a7[0x12a9 - 0x12a7];
    i8 blade_12a9;
    i8 blade_states[4];
    i8 blade;
    u8 pad12af[0x12e4 - 0x12af];
    SPLINEPOS_s movement_spline_position;
    u8 pad1304[0x1314 - 0x1304];
    nuvec_s render_offset;
    u8 pad1320[0x1370 - 0x1320];
    u32 flags1370;
    u32 flags1374;
    u32 flags1378;
    u32 flags1418;
    u8 pad1380[0x1384 - 0x1380];
    u8 use_action;
    u8 pad1385[0x13a4 - 0x1385];
    nuvec_s target_velocity;
    u8 pad13b0[0x13c8 - 0x13b0];
    nuvec_s facing_direction;
    u8 pad13d4[0x14ac - 0x13d4];
    f32 f14ac;
    u8 pad14b0[0x14c8 - 0x14b0];
    f32 terrain_impact_speed;
    u8 pad14cc[0x14d4 - 0x14cc];
    f32 fall_acceleration_timer;
    u8 pad14d8[0x14e4 - 0x14d8];
    u32 flags14e4;
    u8 pad14e8[0x14f8 - 0x14e8];
    i16 terrain_contact_mask;
    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u8 pad1508[0x150c - 0x1508];
    i16 character_id;
    u8 pad150e[0x1516 - 0x150e];
    i16 excluded_platform_id;
    u8 pad1518[0x151c - 0x1518];
    u8 contact_count;
    u8 pad151d[0x151e - 0x151d];
    u8 b151e;
    u8 reflection_enabled;
    u8 reflection_active;
    u8 b1521;
    u8 hitpoints;
    i8 current_hp;
    u8 pad1524[0x1570 - 0x1524];
    struct GIZFORCE_s *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object;
    u8 pad1580[0x1598 - 0x1580];
    i16 idle_anim;
    i16 s159a;
    i16 s159c;
    i16 s159e;
    i16 weapon_anim;
    i16 s15a2;
    i16 shoot_anim;
    i16 s15a6;
    i16 s15a8;
    i16 s15aa;
    u8 pad15ac[0x15b0 - 0x15ac];
};

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

i32 FUN_00489c60(GIZFORCESYS *system, GameObject_s *game_object);
struct level_data_s;
struct GIZMO_s;
struct GAMEANIMSET_s;
extern level_data_s *g_unk009c3b48;
extern i16 g_unk009088c0;
extern GIZMO_s *g_unk009c3238[12];
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);

struct MoveAnimPacket {
    i32 pad[12];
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

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};

struct MoveCharConfig {
    u8 gap0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags_13c;
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144;
    u32 flags_148;
    u8 pad100[0x172 - 0x100];
    i8 aim_locator;
    u8 pad173[0x194 - 0x173];
    i8 rocket_locator;
    u8 pad195[0x198 - 0x195];
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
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

struct MoveThrowAnimSet {
    char pad0[8];
    u8 object_count; // 8
    char pad9[0x24 - 9];
    void *objects; // 0x24 (entries hold the special handle at +4)
};
struct MoveObj;

struct MoveThrowForce {
    char pad0[0x28];
    MoveThrowAnimSet *anim_set; // 0x28
    char pad2c[0x38 - 0x2c];
    MoveObj *using_object; // 0x38
    char pad3c[0x74 - 0x3c];
    u8 config_flags; // 0x74
};

struct MoveObj {
    u8 gap0[0x8 - 0x0];
    MoveAnimPacket anim_packet;
    u8 anim_flags;
    u8 blending;
    u8 gap3a[0x3e - 0x3a];
    u16 animation_index;
    u8 gap40[0x42 - 0x40];
    i16 requested_animation;
    u8 gap44[0x50 - 0x44];
    MoveModel *model;
    MoveCharacter *character_data;
    u16 facing_angle;
    u16 move_angle;
    nuvec_s position;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 gap74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 gap8c[0x17c - 0x8c];
    f32 f17c;
    u8 gap180[0x188 - 0x180];
    f32 f188;
    u8 gap18c[0x194 - 0x18c];
    f32 upper_y;
    u8 gap198[0x1a0 - 0x198];
    f32 lower_y;
    u8 gap1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask;
    u64 collision_contact_mask;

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

    u8 gap200[0x24c - 0x200];
    i8 player_index;
    u8 ground_flags;
    u8 previous_ground_flags;
    u8 gap24f[0x254 - 0x24f];
    u8 model_draw_result;
    u8 gap255[0x257 - 0x255];
    u8 dead;
    u8 gap258[0x259 - 0x258];
    u8 object_id;
    u8 gap25a[0x8b8 - 0x25a];
    f32 contact_normal_y;
    u8 gap8bc[0x94c - 0x8bc];
    f32 external_force_x;
    f32 external_force_y;
    f32 external_force_z;
    u8 gap958[0x97c - 0x958];
    f32 context_hover_target_y;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    MoveObj *force_target;
    u8 pad998[0x9a8 - 0x998];
    MoveGlowPart *force_throw_part;
    u8 gap9ac[0x9ba - 0x9ac];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];

    union {
        u8 character_context;
        i8 context_id;
    };

    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state;
    u8 pad9c9[0x9cb - 0x9c9];
    i8 hit_variant;

    union {
        u32 context_variant_flags;

        struct {
            u32 low : 9;
            u32 b9 : 1;
        } v9e4;
    };

    u8 pad9d0[0xb40 - 0x9d0];
    MoveGlow glow;
    u8 padb6c[0x10f0 - 0xb6c];
    nuvec_s attack_target_position;
    u32 attack_target_velocity[3];
    u8 pad1108[0x1114 - 0x1108];
    MovePad *pad;
    u8 pad1118[0x1148 - 0x1118];
    MoveObj *parent_object;
    i32 parent_mode;
    u8 pad1150[0x1180 - 0x1150];
    MoveObj *force_throw_target;
    u8 pad1184[0x1188 - 0x1184];
    MoveObj *force_action_target;
    f32 ground_contact_grace_timer;
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer;
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend;
    u8 pad11a4[0x11c0 - 0x11a4];
    f32 quick_shoot_timer;
    u8 gap11c4[0x11c8 - 0x11c4];
    f32 hud_icon_timer;
    u8 gap11cc[0x11f0 - 0x11cc];
    f32 nearby_floor_distance;
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer;
    u8 pad1200[0x1240 - 0x1200];
    f32 f127c;
    u8 pad1244[0x1272 - 0x1244];
    u16 force_heading;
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

    u32 flags_e24;
    u8 pad1290[0x1297 - 0x1290];
    char rocket_shot_fired;
    u8 jump_variant_state;
    u8 pad1299[0x129f - 0x1299];
    u8 bolt_fire_phase;
    u8 pad12a0[0x1370 - 0x12a0];
    u32 portal_flags;
    u32 flags_1410;
    u32 flags_ef0;
    u8 pad137c[0x13a4 - 0x137c];
    f32 target_velocity_x;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 target_velocity_z;
    u8 pad13b0[0x13c8 - 0x13b0];
    f32 facing_x;
    u8 pad13cc[0x13d0 - 0x13cc];
    f32 facing_z;
    u8 pad13d4[0x1414 - 0x13d4];
    u32 flags1414;
    u8 pad1418[0x14ac - 0x1418];
    f32 reflection_height;
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id;
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count;
    u8 pad151d[0x151e - 0x151d];
    u8 movement_mode;
    u8 reflection_enabled;
    u8 reflection_active;
    u8 pad1521[0x1522 - 0x1521];
    u8 max_hitpoints;
    i8 current_hp;
    u8 pad1524[0x1570 - 0x1524];
    MoveThrowForce *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object;
    u8 pad1580[0x1598 - 0x1580];
    u16 default_idle;
    u8 pad159a[0x15a0 - 0x159a];
};
struct NetCharView;
i32 NetCharMatches(struct NetCharView *p, i32 v);

struct MoveCInfo {
    char pad0[8];
    u64 flags; // 0x08
};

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
    CHEAT_INVINCIBLE,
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

struct MoveObjectSys {
    char pad0[8];
    u64 line_of_sight[1]; // 0x08
};

typedef struct CHEAT_s {
    char *name;
    i16 *text_id; // the menu name
    u32 flags;
} CHEAT_s;

extern CHEAT_s g_unk009099e8[53];

void Unk_ResetJumpCamera(GameObject_s *obj, i32);

struct ANIMPACKET_s {
    u8 pad0[0x42 - 0x0];

    union {
        i16 overlay_animation;
        u16 frame;
    };

    u8 pad44[0x48 - 0x44];
};

struct GAMEPAD_s {
    struct FRAME_PAD *bound_pad;
    u32 buttons_held;
    u8 pad8[0x28 - 0x8];
    f32 input_magnitude;
    u8 pad2c[0x5a - 0x2c];

    union {
        struct {
            u8 b5a;
            u8 pad5b[0x60 - 0x5b];
        };

        struct {
            u16 : 4;
            u16 forced : 1;
        };
    };
};

extern "C" int abs(int);

union MoveFloatBits {
    f32 f;
    u32 u;
};

extern f32 Unk009612e4;
void FUN_004c5b50(GameObject_s *obj_, i32 arg);
extern i32 g_unk009c4684;

struct MvFaceObj {
    u8 gap0[0x5a - 0x0];
    u16 f5a;
    u8 gap5c[0x68 - 0x5c];
    f32 f68;
    u8 gap6c[0x70 - 0x6c];
    f32 f70;
    u8 gap74[0x994 - 0x74];
    GameObject_s *p994;
    u8 pad998[0x9c8 - 0x998];
    u8 b9df;
};

extern i16 *g_unk00ac7464;
extern i32 Unk009cb0e0;
u32 Move_CanGrab(GameObject_s *o, GameObject_s *a, GameObject_s *b);
struct Part8380 *FindPartBySpecial(nuhspecial_s *special);
i32 FUN_00487c50(struct GIZFORCESYS_s *system, struct GameObject_s *object);
extern f32 ForceThrowGravity;
extern i32 Unk00960e5c;
// from lb1 legogame/move_unk.cpp
// the stack)
static GAMEOBJECT *ForceBackObj = 0;
static NUVEC *ForceBackPos = 0;
static f32 ForceBackRadius = 0;
static f32 ForceBackRadius2 = 0;
static i32 ForceBackType = 0;
extern i32 Unk009c4690;
typedef numtx_s MoveMtx;

struct MoveNuCam {
    char pad0[0x30];
    nuvec_s translation; // 0x30
};

f32 InverseLerpFactor(f32 a, f32 b, f32 c) {
    if (b != c) {
        return (a - b) / (c - b);
    }
    if (c > 0.0f) {
        return a / c;
    }
    return 1.0f;
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

f32 g_unk00918108 = 25.0f;
f32 g_unk0091810c = 3.0f;
f32 g_unk00918110 = 0.4f;
f32 g_unk00918114 = 1.5f;
f32 g_unk00918118 = 2.0f;
i32 g_unk0091811c = 1;
f32 g_unk00918120 = 1.3f;
f32 g_unk00918124 = 0.7f;
f32 g_unk00918128 = 1.0f;
f32 g_unk0091812c = 1.5f;
f32 g_00918130 = 0.95f;
f32 g_unk009187bc = 0.6f;
i32 g_unk009187c0 = 45;
i32 g_unk009187c4 = 10;
f32 g_unk009187c8 = 40.0f;
i16 g_009187cc = 180;
i32 g_009187d0 = 200;

static f32 MoveFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

i16 id_DODGEM = -1;
i16 id_JAWA = -1;
i16 id_STAP = -1;
i16 id_STAP2 = -1;
i16 id_ZAMSSPEEDER = -1;
u8 TractorBeamEnabled = 0;
struct AREADATA_s;
extern i32 VehicleArea;
extern AREADATA_s *g_unk009c3c1c;

// from lb1 legogame/move_unk.cpp
static i32 FUN_004b8080(GameObject_s *object) {
    nuvec_s direction;
    f32 delta;
    f32 threshold;
    f32 delta_x;
    f32 delta_z;
    if (VehicleArea != 0 || (UAT(object, 0x1fc, u8) & 0x80) == 0) {
        return 0;
    }
    if (UAT(object, 0x9c5, u8) == 0 && UAT(object, 0x980, f32) < UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x6c, f32) * 0.5) {
        return 0;
    }
    if (!(UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f) && UAT(object, 0x68, f32) == 0.0f && UAT(object, 0x70, f32) == 0.0f) {
        return 0;
    }
    if ((UAT(object, 0x24d, u8) & 2) != 0 || UAT(object, 0x151c, u8) == 0) {
        return 0;
    }
    if (!(UAT(object, 0x8b8, f32) > NuSinApprox(0x8000)) || !(UAT(object, 0x8b8, f32) < NuSinApprox(0x6000))) {
        return 0;
    }
    delta = UAT(object, 0x17c, f32) - UAT(object, 0x21c, f32);
    threshold = UAT(object, 0x1e0, f32) / (f64)0.21f;
    if (!(delta > threshold * (f64)0.035f)) {
        return 0;
    }
    if (UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f) {
        NuVecRotateY(&direction, &v001, UAT(object, 0x5a, u16));
    } else {
        direction.x = UAT(object, 0x68, f32);
        direction.y = 0.0f;
        direction.z = UAT(object, 0x70, f32);
        NuVecNorm(&direction, &direction);
    }
    delta_x = UAT(object, 0x8b0, f32) - UAT(object, 0x64, f32);
    delta_z = UAT(object, 0x8a8, f32) - UAT(object, 0x5c, f32);
    return delta_x * direction.z + delta_z * direction.x > 0.0;
}

// from lb1 legogame/move_unk.cpp
i32 FUN_004b8270(GameObject_s *object) {
    if (UAT(object, 0x9c5, u8) == 0x42) {
        return 1;
    }
    if (UAT(object, 0x9c5, u8) == 0x1c) {
        GameObject_s *holder = UAT(object, 0x994, GameObject_s *);
        if (holder != NULL && (UAT(holder, 0x1288, u32) & 0x100) != 0) {
            return 1;
        }
    }
    return UAT(object, 0x9c5, u8) == 0x71;
}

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

i32 Unk_InlineUser_004b82c0(i32 animation) {
    return IsAFallAnim(animation);
}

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

f32 GetHoverPosY(GAMEOBJECT *object) {
    f32 offset;
    f32 height;
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0 &&
        (WorldInfo_CurrentlyActive()->current_level->flags & LEVEL_IN_SPACE) == 0) {
        offset = VehicleTurnOrLoopOffset(object);
        if (object->ground_layer != 7 && object->ground_layer != 0x10) {
            height = object->floor_height;
            if (height != GameObjectNearFloorNoFloorHeight) {
                if (object->water_height != GameObjectNearFloorNoFloorHeight && object->water_height > height) {
                    height = object->water_height;
                }
                if (WORLD->current_level->hover_height != 0.0f) {
                    return height + WORLD->current_level->hover_height + offset;
                }
                return height + object->character_data->game_character->hover_height + offset;
            }
            return LevelConfigFarDistance;
        }
        return object->water_height + offset;
    }
    return LevelConfigFarDistance;
}

struct AREADATA_s;
extern AREADATA_s *g_unk009c3b3c;
extern i32 g_unk009c4654;
extern level_data_s *g_unk009c3ae4;
extern i32 disable_narrow_socks;
extern i16 g_unk0090887c;
extern u32 g_unk009359cc[][7];

// from lb1 batman/move_unk.cpp
f32 FUN_004b85e0(GameObject_s *obj, f32 *out) {
    GAMEOBJECT *object = (GAMEOBJECT *)obj;
    f32 height;
    if (object->hover_height_override != 1.0e9) {
        height = object->hover_height_override;
    } else if (WORLD->current_level->hover_height != 0.0f) {
        height = WORLD->current_level->hover_height;
    } else {
        height = object->character_data->game_character->hover_height;
        if (object->id == g_unk0090887c && WORLD->current_level == (level_data_s *)g_unk009c3b3c && disable_narrow_socks != 0) {
            height *= 0.5;
        }
    }
    bool share = false;
    if (WORLD->current_level == (level_data_s *)g_unk009c3b3c) {
        if (disable_narrow_socks == 0 && object->player_index != -1 && object->movement_spline_position.spline == NULL &&
            Player[0] != NULL && Player[0]->player.takeover_source != NULL && Player[0]->id == g_unk0090887c && Player[1] != NULL &&
            Player[1]->player.takeover_source != NULL && Player[1]->id == g_unk0090887c) {
            share = true;
        }
    } else if (object->player_controlled && Player[0] != NULL && (Player[0]->character_data->model_flags & 0x2000) != 0 &&
               (Player[0]->player_controlled || Player[0]->player.character_context == 0x24) && Player[1] != NULL &&
               (Player[1]->character_data->model_flags & 0x2000) != 0 &&
               (Player[1]->player_controlled || Player[1]->player.character_context == 0x24)) {
        share = true;
    }
    if (share) {
        f32 offset = (Player[0]->bounds_half_height + Player[1]->bounds_half_height) * 0.6f;
        f32 near_distance = UAT(Player[0], 0x1dc, f32) + UAT(Player[1], 0x1dc, f32);
        f32 far_distance = near_distance * 3.0;
        near_distance = near_distance * near_distance;
        far_distance = far_distance * far_distance;
        f32 distance = NuVecXZDistSqr(&Player[0]->position, &Player[1]->position, NULL);
        f32 factor;
        if (distance < near_distance) {
            factor = 1.0f;
        } else if (distance < far_distance) {
            factor = 1.0f - (distance - near_distance) / (far_distance - near_distance);
        } else {
            factor = 0.0f;
        }
        offset *= factor;
        f32 lift;
        f32 low = height - offset;
        if (low < offset) {
            lift = offset - low;
        } else {
            lift = 0.0f;
        }
        if (object == Player[0]) {
            height = height + offset;
            if (out != NULL) {
                *out = offset;
            }
        } else {
            height = height - offset;
            if (out != NULL) {
                *out = -offset;
            }
        }
        height = lift + height;
    } else if (out != NULL) {
        *out = 0.0f;
    }
    if (WORLD->current_level == g_unk009c3ae4 && (g_unk009359cc[object->ground_layer][0] & 1) != 0) {
        g_unk009c4654 = 1;
        return 0.0f;
    }
    g_unk009c4654 = 0;
    return height;
}

extern f32 g_unk0082c094;
extern f32 g_unk00ac9440;
extern i16 g_unk00934b74;
extern i16 g_unk009349c0;
extern i32 g_unk00933c18;
extern f32 g_unk00ac9444;

// from lb1 batman/move_unk.cpp
void FUN_004b89d0(GameObject_s *object, i32 reset) {
    nuvec_s delta;
    f32 speed = 0.4f;
    nuvec_s target = v000;
    char *suit = UAT(object, 0x112c, char *);
    if (suit != NULL && UAT(object, 0x9c5, u8) != 0x4e && UAT(object, 0x9c5, u8) != 0x5b && UAT(object, 0x9c5, u8) != 0x55) {
        if (UAT(suit, 0xc, u32) & 0x10) {
            target.y = 0.0076f;
        } else if (UAT(suit, 0xc, u32) & 0x40) {
            target.y = g_unk00ac9440;
            speed = 1.5f;
        }
    }
    if (UAT(object, 0x9c5, u8) == 0x44 && (g_unk00934b74 == -1 || UAT(object, 0x9ba, i16) != g_unk00934b74) &&
        (g_unk009349c0 == -1 || UAT(object, 0x9ba, i16) != g_unk009349c0)) {
        target = UAT(object, 0x964, nuvec_s);
    } else if (UAT(object, 0x9c5, u8) == 0x43 && UAT(object, 0x9c6, u8) == 5) {
        target = UAT(object, 0x964, nuvec_s);
    } else if (UAT(object, 0x9c5, i8) == g_unk00933c18 && suit != NULL && (UAT(suit, 0xc, u8) & 0x40) && UAT(object, 0x9c6, u8) == 5) {
        target.y = g_unk00ac9444;
        speed = 1.5f;
    }
    if (reset != 0) {
        UAT(object, 0x1314, nuvec_s) = target;
        return;
    }
    if (UAT(object, 0x1314, nuvec_s).x == target.x && UAT(object, 0x1314, nuvec_s).y == target.y &&
        UAT(object, 0x1314, nuvec_s).z == target.z) {
        return;
    }
    f32 distance = NuVecDist(&target, &UAT(object, 0x1314, nuvec_s), &delta);
    f32 step = FRAMETIME * speed;
    if (step >= distance) {
        UAT(object, 0x1314, nuvec_s) = target;
        return;
    }
    NuVecNorm(&delta, &delta);
    NuVecScale(&delta, &delta, step);
    NuVecAdd(&UAT(object, 0x1314, nuvec_s), &UAT(object, 0x1314, nuvec_s), &delta);
}
struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *obj);
void GameObjectNearFloor(GameObject_s *o, f32 range, f32 *distance);
extern i32 g_unk00909b20;
extern u32 g_unk0093312c;
f32 FUN_004b8490(GameObject_s *object);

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
    if ((UAT(o, 0x1fc, u8) & 0x80) != 0 && FUN_004b8080(o) != 0) {
        UAT(o, 0x14d4, f32) = 0.1f;
    } else if (UAT(o, 0x14d4, f32) > 0.0f) {
        UAT(o, 0x14d4, f32) -= FRAMETIME;
    }
    GameObjectNearFloor(go, 1.0f, &UAT(o, 0x11f0, f32));
    UAT(o, 0x1208, f32) = FUN_004b8490(o);
    if (UAT(UAT(UAT(o, 0x54, char *), 0x24, char *), 0x1a1, i8) != -1) {
        if (UAT(o, 0x24c, i8) != -1 && Cheat_IsOn((i32)&g_unk00909b20)) {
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

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern i32 g_unk00aca584;

static __inline f32 Unk4b8940Short(f32 a, f32 b) {
    f32 low = a - b;
    if (low < b) {
        return b - low;
    }
    return 0.0f;
}

extern i32 g_unk009cb0c0;

struct Unk4b8c10Suit {
    u32 pad0[5];
    u32 flags; // 0x14
};

extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
void FUN_006302c0(char *obj, f32 *out);
extern i32 g_unk00960498;
extern f32 g_unk00ac74f8;
void FUN_004b8c10(GameObject_s *go, i32 reset);

struct Unk4b8eb0Bits {
    u32 low : 25;
    u32 airborne : 1;
    u32 high : 6;
};

i32 FUN_004b8420(JObj *object);

f32 ForceTowardsMid(GAMEOBJECT *object) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    SOCK *sock;
    f32 inner;
    f32 outer;
    f32 amount;
    i32 planar;
    i32 index;
    f32 ratio;
    if (world->sock_sys == NULL) {
        return 0.0f;
    }
    index = object->sock_position.sock_index;
    if (index == -1) {
        return 0.0f;
    }
    sock = &world->sock_sys->socks[index];
    if ((u8)object->sock_position.candidate_count > 1) {
        return 0.0f;
    }
    inner = sock->mid_force_inner_radius;
    outer = sock->mid_force_outer_radius;
    amount = 0.0f;
    if (sock->flags & SOCK_FLAG_MID_FORCE_Y) {
        f32 dy;
        if (object->movement_mode == 4) {
            return 0.0f;
        }
        if (inner > 0.0f && outer > 0.0f) {
            dy = object->sock_position.midpoint.y - object->position.y;
            if (dy * dy >= inner * inner) {
                ratio = (MoveFabs(dy) - inner) / (outer - inner);
                object->target_velocity.y += (dy * object->character_data->game_character->run_speed) * ratio;
                amount = ratio;
            }
        }
    } else {
        planar = sock->flags & SOCK_FLAG_MID_FORCE_XZ;
        if (inner > 0.0f && outer > 0.0f) {
            NUVEC delta;
            f32 distance_squared;
            f32 inner_squared = inner * inner;
            if (planar != 0) {
                delta.x = object->sock_position.midpoint.x - object->position.x;
                delta.y = 0.0f;
                delta.z = object->sock_position.midpoint.z - object->position.z;
                distance_squared = delta.x * delta.x + delta.z * delta.z;
            } else {
                NuVecSub(&delta, &object->sock_position.midpoint, &object->position);
                distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            }
            if (distance_squared >= inner_squared) {
                f32 inverse;
                f32 speed;
                ratio = (NuFsqrt(distance_squared) - inner) / (outer - inner);
                if (ratio > 3.0f) {
                    ratio = 3.0f;
                }
                if (ratio >= 0.0f) {
                    if (planar == 0 && sock->vertical_scale != 1.0f) {
                        if (object->movement_mode == 4) {
                            NuVecInvMtxRotate(&delta, &delta, &object->player.vehicle_orientation);
                            delta.y *= 1.0f / sock->vertical_scale;
                            NuVecMtxRotate(&delta, &delta, &object->player.vehicle_orientation);
                        } else {
                            i32 pitch = RotDiff(0, object->sock_position.midpoint_pitch);
                            i32 yaw = RotDiff(0, object->sock_heading);
                            NuVecRotateY(&delta, &delta, -yaw);
                            NuVecRotateX(&delta, &delta, -pitch);
                            delta.y *= 1.0f / sock->vertical_scale;
                            NuVecRotateX(&delta, &delta, pitch);
                            NuVecRotateY(&delta, &delta, yaw);
                        }
                    }
                    inverse = 1.0f / NuFsqrt(distance_squared);
                    delta.x *= inverse;
                    if (planar == 0) {
                        delta.y *= inverse;
                    }
                    delta.z *= inverse;
                    speed = object->character_data->game_character->run_speed * ratio;
                    object->target_velocity.x += delta.x * speed;
                    if (planar == 0) {
                        object->target_velocity.y += delta.y * speed;
                    }
                    object->target_velocity.z += delta.z * speed;
                    amount = ratio;
                }
            }
            if (planar == 0) {
                goto done; // MATCH-EXCEPTION: leaves through the function's single return here, not its own
                           // epilogue
            }
        }
        if ((sock->flags & SOCK_FLAG_MID_FORCE_DOWN) != 0 && object->position.y >= object->sock_position.midpoint.y) {
            CHARACTERDATA *data = object->character_data;
            f32 ceiling = data->model_scale * data->collision_radius * 3.0 + object->sock_position.midpoint.y;
            if (object->position.y < ceiling) {
                ratio = (object->position.y - object->sock_position.midpoint.y) / (ceiling - object->sock_position.midpoint.y);
            } else {
                ratio = 1.0f;
            }
            object->target_velocity.y -= ratio * data->game_character->run_speed;
        }
    }
done:
    return amount;
}

void MoveInactiveVehicle(GAMEOBJECT *object, i32 mode, GAMEOBJECT **followed_object) {
    GAMEOBJECT *other;
    NUVEC position;
    f32 count;

    object->target_velocity.x = object->target_velocity.y = object->target_velocity.z = 0.0f;
    if (object == Player[0]) {
        other = Player[1];
        position = other->position;
    } else if (object == Player[1]) {
        other = Player[0];
        position = other->position;
    } else {
        position = v000;
        count = 0.0f;
        if (Player[0] != NULL) {
            NuVecAdd(&position, &position, &Player[0]->position);
            count += 1.0f;
        }
        if (Player[1] != NULL) {
            NuVecAdd(&position, &position, &Player[1]->position);
            count += 1.0f;
        }
        if (count > 0.0f) {
            NuVecScale(&position, &position, 1.0f / count);
        }
        other = NULL;
    }
    SeekVec(&object->position, &object->position, &position, 10.0f);
    object->velocity = object->target_velocity;
    if (other != NULL) {
        object->facing_angle = object->movement_facing_angle = object->movement_angle = other->movement_angle;
    }
    if (followed_object != NULL) {
        *followed_object = other;
    }
    object->player.delayed_turn_timer = 0.0f;
    object->player.boundary_turn_timer = 0.0f;
}

extern "C" void KeepVehicleOnScreen(GAMEOBJECT *object, i32 sides, i32 top, i32 bottom) {
    f32 margin;
    f32 distance;
    object->flags_ef4 |= 0x10000000;
    if (GamePlayTimer.time_elapsed < 1.0f) {
        return;
    }
    margin = WORLD->area == DOGFIGHT_ADATA ? 0.5f : 1.0f;
    if (sides != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[1].point, &PlayPlane[1].normal, NULL, 0.0f, &distance);
        if (distance < margin) {
            object->target_velocity.x += ((distance - margin) / margin * -2.0) * (object->character_data->game_character->run_speed * 2.0f);
        } else {
            OnOrInsidePlane(&object->collision_position, &PlayPlane[2].point, &PlayPlane[2].normal, NULL, 0.0f, &distance);
            if (distance < margin) {
                object->target_velocity.x +=
                    ((distance - margin) / margin * -2.0) * (-object->character_data->game_character->run_speed * 2.0f);
            }
        }
    }
    if (top != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[3].point, &PlayPlane[3].normal, NULL, 0.0f, &distance);
    } else {
        distance = 1000000000.0f;
    }
    if (distance != 1000000000.0 && distance < margin) {
        object->target_velocity.y += ((distance - margin) / margin * -2.0) * (-object->character_data->game_character->run_speed * 2.0f);
        return;
    }
    if (bottom != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[4].point, &PlayPlane[4].normal, NULL, 0.0f, &distance);
        if (distance < margin) {
            object->target_velocity.y += ((distance - margin) / margin * -2.0) * (object->character_data->game_character->run_speed * 2.0f);
        }
    }
}

// from lb1 legogame/move_unk.cpp
static f32 MovementWalkingSpeedPC(JObj *object, f32 scale) {
    f32 speed = (object->character_data->game_character->run_speed * scale) / 3.0;
    if (object->pad->input_magnitude <=
        (object->character_data->game_character->tiptoe_speed + object->character_data->game_character->walk_speed) * 0.5) {
        return speed;
    }
    if (object->pad->input_magnitude <=
        (object->character_data->game_character->walk_speed + object->character_data->game_character->run_speed) * 0.5) {
        speed += speed;
    } else {
        speed *= 3.0;
    }
    return speed;
}

extern AREADATA_s *g_unk009c3b3c;
extern i16 g_unk0090887c;
extern i16 g_unk009088a4;
extern i16 g_unk00908950;
extern f32 g_unk009c46b8;
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
struct APIDEBRISSYS_s;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
i16 FUN_004b7b00(f32 cosine);

f32 Unk_InlineUser_004b9a20(JObj *object, f32 scale) {
    return MovementWalkingSpeedPC(object, scale);
}

static void FUN_004b9ac0(GameObject_s *object, i32 hurt) {
    i32 damage = 0;
    i32 hit = 0;
    if (UAT(object, 0x9c5, i8) != -1 && UAT(object, 0x9c5, i8) != 0x3a) {
        return;
    }
    if (GamePlayTimer.time_elapsed < 1.0f) {
        return;
    }
    i32 race = UAT(WORLD, 0x12c, AREADATA_s *) == g_unk009c3b3c;
    if (UAT(object, 0x24c, i8) == -1 || (UAT(object, 0x1fc, u8) & 0x80) == 0 || UAT(object, 0x151c, u8) == 0) {
        return;
    }
    nuvec_s *normal = &UAT(object, 0x8b4, nuvec_s);
    nuvec_s position = UAT(object, 0x8a8, nuvec_s);
    nuvec_s *point = &UAT(object, 0x8a8, nuvec_s);
    i32 trail;
    i32 burst;
    f32 height = qrand() * (UAT(object, 0x1e0, f32) / 65535.0);
    position.y = UAT(object, 0x8ac, f32) - UAT(object, 0x1e0, f32) * 0.5 + height;
    if (UAT(object, 0x150c, i16) == g_unk0090887c) {
        trail = 0x6f;
        burst = 0x68;
    } else if (UAT(object, 0x150c, i16) == g_unk009088a4 || UAT(object, 0x150c, i16) == g_unk00908950) {
        trail = 0x67;
        burst = 0x68;
    } else {
        trail = -1;
        burst = -1;
    }
    if (trail != -1) {
        if (UAT(object, 0x150c, i16) == g_unk0090887c) {
            qrand();
            qrand();
        }
        AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), trail * 20, i32), &position, 0x34, FRAMETIME, 0, 0,
                                          0);
    }
    if (normal->y <= 0.574f && normal->y >= -0.574f &&
        UAT(object, 0x22c, f32) > UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x4c, f32)) {
        nuvec_s wall;
        nuvec_s heading;
        NuVecNorm(&wall, normal);
        heading = UAT(object, 0x1258, nuvec_s);
        NuVecNorm(&heading, &heading);
        heading.x = -heading.x;
        heading.z = -heading.z;
        f32 cosine = wall.x * heading.x + wall.z * heading.z;
        i32 angle = FUN_004b7b00(cosine);
        if (race && angle < (g_unk009187c4 << 16) / 360 &&
            UAT(object, 0x22c, f32) > (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x54, f32) +
                                       UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x50, f32)) *
                                          0.5) {
            hit = 1;
            damage = UAT(object, 0x1522, u8);
            NewBuzzFrames(UAT(UAT(object, 0x1114, char *), 0, nupad_s *), 2, 0);
        } else if (angle < (g_unk009187c0 << 16) / 360) {
            g_unk009c46b8 = (UAT(object, 0x1250, f32) - UAT(object, 0x1254, f32)) *
                            (1.0f / UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x58, f32));
            if (g_unk009c46b8 > g_unk009187bc) {
                damage = 1;
                hit = 1;
                NewBuzzFrames(UAT(UAT(object, 0x1114, char *), 0, nupad_s *), 1, 0);
            }
        }
        if (hurt && hit > 0) {
            ObjHitObj(NULL, object, damage, 0, 0, 1);
            if (burst != -1) {
                AddGameDebris(UAT(WORLD, 0x138, APIDEBRISSYS *), burst, point);
            }
        }
    }
}

void Unk_InlineUser_004b9ac0(GameObject_s *object, i32 hurt) {
    FUN_004b9ac0(object, hurt);
    FUN_004b9ac0(object, 1);
}

f32 GetVehicleAreaRememberSpeed(void) {
    f32 speed = 0.0f;
    f32 count;
    GAMEOBJECT *first;
    GAMEOBJECT *second;
    if (VehicleArea != 0) {
        count = 0.0f;
        first = Player[0];
        if (first != NULL && (first->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            speed += first->player.speed_boost;
            count += 1.0f;
        }
        second = Player[1];
        if (second != NULL && (second->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            speed += second->player.speed_boost;
            count += 1.0f;
        }
        if (count > 1.0f) {
            speed /= count;
        }
        if (speed < 0.25f) {
            speed = 0.25f;
        }
    }
    return speed;
}

struct SOCKSYS_s;
struct level_data_s;
i32 FUN_00597ba0(GameObject_s *object, socksys_s *system, i32 level_index);
extern level_data_s *g_unk009c3adc;
extern i32 g_unk00ace9a8;

static __inline bool Unk_4b9fd0Lerps(GAMEOBJECT *object) {
    if (!object->player_controlled) {
        return true;
    }
    if (g_unk00ace9a8 != 0 && object->player.in_narrow_socket == 0) {
        return true;
    }
    if ((object->flags_ef4 & 0x2000000) != 0) {
        return true;
    }
    return false;
}

// from lb1 batman/move_unk.cpp
f32 FUN_004b9fd0(GAMEOBJECT *o, f32 speed) {
    GAMEOBJECT *object = o;
    if (object->player.character_context != 0x2a && object->player.character_context != 0x36 && object->player.character_context != 0x3a) {
        if (object->player_controlled && WORLD->current_level == g_unk009c3adc &&
            FUN_00597ba0((GameObject_s *)object, WORLD->sock_sys, WORLD->level_idx)) {
            speed = InverseLerpFactor(speed, object->character_data->game_character->idle_speed,
                                      object->character_data->game_character->run_speed);
            if (speed < 0.0f) {
                speed = 0.0f;
            }
            speed = (speed * 0.5 + 0.5) * object->character_data->game_character->run_speed;
        } else if (Unk_4b9fd0Lerps(object)) {
            speed = InverseLerpFactor(speed, object->character_data->game_character->idle_speed,
                                      object->character_data->game_character->run_speed) *
                    object->character_data->game_character->run_speed;
        } else {
            if (speed < object->character_data->game_character->idle_speed) {
                speed = object->character_data->game_character->idle_speed;
            }
        }
    } else {
        speed = object->character_data->game_character->run_speed;
    }
    if (speed < 0.0f) {
        speed = 0.0f;
    }
    return speed / object->character_data->game_character->run_speed;
}

i32 Unk_004ba1a0(void) {
    return 0;
}

void AveragePlayerCurrentSpeedMul(void) {
    i32 count = 0;
    avg_currentspeed_mul = 0.0f;
    if (Player[0] != NULL && (Player[0]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        avg_currentspeed_mul = (f32)((f64)Player[0]->player.current_speed_mul + 0.0);
        count = 1;
    }
    if (Player[1] != NULL && (Player[1]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        avg_currentspeed_mul = (f32)((f64)Player[1]->player.current_speed_mul + (f64)avg_currentspeed_mul);
        ++count;
    }
    if (count > 1) {
        avg_currentspeed_mul = (f32)((1.0 / (f64)count) * (f64)avg_currentspeed_mul);
    }
}

extern "C" f32 ForceAlongSock(GAMEOBJECT *object) {
    NUVEC force;
    f32 speed = 0.0f;
    if (object->sock_index != -1 && CurrentSpeed != 0.0f) {
        speed = CurrentSpeed * avg_currentspeed_mul;
        speed = (f32)((1.0 + object->player.current_speed_bias) * speed);
        force.x = force.y = 0.0f;
        force.z = speed;
        NuVecRotateX(&force, &force, object->sock_position.midpoint_pitch);
        NuVecRotateY(&force, &force, object->sock_heading);
        NuVecAdd(&object->target_velocity, &object->target_velocity, &force);
    }
    return speed;
}

struct Unk4bc530Obj {
    u8 pad0[0x68 - 0x0];
    nuvec_s v68;
    u8 pad74[0x246 - 0x74];
    u16 s246;
    u8 pad248[0x480 - 0x248];
    u32 f480;
    u8 pad484[0x871 - 0x484];
    i8 b871;
    u8 pad872[0x894 - 0x872];
    u16 s894;
    u16 s896;
    u8 pad898[0x10c0 - 0x898];
    f32 f10c0;
    u8 pad10c4[0x10c8 - 0x10c4];
    f32 f10c8;
    u8 pad10cc[0x1348 - 0x10cc];
    f32 f1348;
    u8 pad134c[0x1378 - 0x134c];
    u32 f1378;
    u8 pad137c[0x13a4 - 0x137c];
    nuvec_s pos;
};

struct Unk4bc530Ent {
    char pad0[0x70];
    f32 f70;
    char pad74[0x184 - 0x74];
};

struct Unk4bc530Tab {
    Unk4bc530Ent *ents;
};

struct Unk4bc530World {
    u8 pad0[0x299c - 0x0];
    Unk4bc530Tab *p299c;
};

// from lb1 legogame/move_unk.cpp
void CurrentStart(GameObject_s *o_, i32 a, i32 b) {
    Unk4bc530Obj *o = (Unk4bc530Obj *)o_;
    void *w = (void *)WorldInfo_CurrentlyActive();
    f32 zero = 0.0f;
    o->f10c8 = zero;
    i32 idx = o->b871;
    if (idx != -1) {
        Unk4bc530Tab *tab = ((Unk4bc530World *)w)->p299c;
        if (tab != 0) {
            if (tab->ents[idx].f70 != zero && a != 0) {
                nuvec_s v;
                o->f10c8 = tab->ents[o->b871].f70;
                v.y = zero;
                v.x = zero;
                v.z = (f32)((o->f1378 & 0x200000 ? (f64)o->f1348 : (f64)o->f10c0) * o->f10c8);
                if (b != 0) {
                    NuVecRotateX(&o->v68, &v, o->s894);
                    NuVecRotateY(&o->v68, &o->v68, o->s896);
                } else {
                    NuVecRotateY(&o->v68, &o->v68, o->s246);
                }
                o->f480 &= 0xfffbffff;
                o->pos = o->v68;
            }
        }
    }
}

i32 VehicleGunshipAngleADefault = 8;
i32 VehicleGunshipAngleAPlayer1 = 10;
i32 VehicleGunshipAngleAPlayer2 = 5;
i32 g_unk00918170 = 3;
i32 g_unk00918174 = 4;
i32 VehicleGunshipAngleBDefault = 3;
i32 VehicleGunshipAngleBPlayer1 = 4;

struct V3_004baf10 {
    u32 x, y, z;
};

struct EntryPos004baf10 {
    V3_004baf10 cur;
    V3_004baf10 prev;
    char pad[0xa84 - 0x18];
};

struct EntryList004baf10 {
    EntryPos004baf10 *entries;
    char pad0[2];
    i16 count;
};

i32 Unk_004ba480(void) {
    return 0;
}

i32 Unk_004ba490(void) {
    return 0;
}

i32 Unk_004ba4a0(void) {
    return 0;
}

i32 FUN_004ba4b0(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

i32 FUN_004ba4c0(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

struct nupad_s;
i32 FUN_005c81f0(GameObject_s *obj);
i32 FUN_005c3fb0(WORLDINFO_s *a, GameObject_s *b);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern i16 g_unk00908850;

// from lb1 batman/move_unk.cpp
void FUN_004ba4d0(GAMEOBJECT *o) {
    GAMEOBJECT *object = o;
    nuvec_s position;
    nuvec_s local_velocity;
    numtx_s matrix;
    i32 pitch;
    i32 yaw;
    i32 roll;
    nuvec_s seek_rates;
    object->player.flags_e20 &= 0xdfffffff;
    if (FUN_005c81f0((GameObject_s *)object)) {
        object->target_velocity.y = 1.25f;
    } else {
        object->target_velocity.y = 0.0f;
    }
    if (object->id == g_unk00908850 && (object->flags_ef4 & 0x400) != 0) {
        seek_rates.x = 1.0f;
    } else {
        seek_rates.x = UAT(object->character_data->game_character, 0x80, f32);
    }
    object->target_velocity.z = object->target_velocity.x = 0.0f;
    if (object->player.character_context == 0x2b) {
        if (object->player.context_timer < 1.0f) {
            f32 displacement = 1.0f - object->player.context_timer;
            object->target_velocity.z = object->target_velocity.x = (f32)(displacement * 0.0);
            if (object->player.action_movement_state == 2) {
                object->target_velocity.z = object->target_velocity.x = (f32)(object->target_velocity.x * 0.5);
            }
        } else {
            object->target_velocity.x = object->target_velocity.z = 0.0f;
        }
        if (object->player.action_movement_state == 2) {
            NewRumble((nupad_s *)object->player.pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5), 0);
            i32 effect = UAT(UAT(WORLD->game_debris_sys, 8, char *), 0x488, i32);
            if (effect != -1) {
                i32 count = ParticlesPerSecond(60.0f, FRAMETIME);
                if (count > 0) {
                    position.x = object->collision_position.x;
                    position.y = object->water_height;
                    position.z = object->collision_position.z;
                    AddVariableShotDebrisEffect(effect, &position, count, 0, 0);
                }
            }
        }
    }
    object->velocity.x = SeekValF(object->velocity.x, object->target_velocity.x, seek_rates.x);
    object->velocity.z = SeekValF(object->velocity.z, object->target_velocity.z, seek_rates.x);
    object->movement_mode = 0;
    matrix = *(numtx_s *)&object->transform;
    matrix.m30 = matrix.m31 = matrix.m32 = 0.0f;
    yaw = NuAtan2D(object->velocity.x, object->velocity.z);
    NuVecRotateY(&local_velocity, &object->velocity, -yaw);
    NuMtxRotateYInline(&matrix.m00, -yaw);
    f32 displacement = FRAMETIME * local_velocity.z / object->collision_radius;
    NuMtxRotateXInline(&matrix.m00, (i32)(displacement * 10430.3779296875));
    NuMtxRotateYInline(&matrix.m00, yaw);
    NuMtxGetEulerXYZ(&matrix, &pitch, &yaw, &roll);
    object->pitch_angle = (u16)pitch;
    object->movement_angle = (u16)yaw;
    object->roll_angle = (u16)roll;
    FUN_005c3fb0(WORLD, (GameObject_s *)object);
}

i32 FUN_004ba880(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}
struct Unk5e5a20Obj;
int FUN_005e5a20(Unk5e5a20Obj *o);
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;
extern i16 id_DRAGBOMBAIR;
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);
void FUN_004ba4d0(GameObject_s *go);

struct FUN_004ba890_sys {
    char *forces;
    i16 count;
    i16 pad6;
};

struct FUN_004ba890_ctx {
    u8 pad0[0x104 - 0x0];
    char buffer_ptr[4];
    char buf108[4];
    u8 pad10c[0x12c - 0x10c];
    char *info;
    u8 pad130[0x521c - 0x130];
    FUN_004ba890_sys *sys;
};

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// from lb1 gameapi/unk_006320d0.cpp
void FUN_004ba890(FUN_004ba890_ctx *w) {
    w->sys = 0;
    if ((u8)w->info[0x11b] > 0) {
        w->sys = (FUN_004ba890_sys *)GameBufferAlloc((variptr_u *)w->buffer_ptr, (variptr_u *)w->buf108, 8);
        w->sys->pad6 = 0;
        w->sys->count = (u8)w->info[0x11b];
        w->sys->forces = (char *)GameBufferAlloc((variptr_u *)w->buffer_ptr, (variptr_u *)w->buf108, w->sys->count * 0xa84);
        for (i32 i = 0; i < w->sys->count; i++) {
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
        }
    }
}

struct RailSys004ba9f0 {
    char *entries;
    u16 count;
    i16 used;
};
struct Rail004ba9f0World;
extern i16 g_unk00908a44;

// from lb1 gameapi/unk_006320d0.cpp
i32 RailSys_CreateRailCreature(RailSys004ba9f0 *sys, char *obj, i32 arg) {
    char name[32];
    Rail004ba9f0World *world = (Rail004ba9f0World *)WorldInfo_CurrentlyActive();
    if (sys != 0 && sys->count != 0 && obj != 0) {
        i32 i;
        char *e = 0;
        for (i = 0; i < (i16)sys->count; i++) {
            if (!(sys->entries[i * 0xa84 + 0xa80] & 1)) {
                e = sys->entries + i * 0xa84;
                if (i >= sys->used) {
                    sys->used = (i16)(i + 1);
                }
                break;
            }
        }
        if (e == 0) {
            return -1;
        }
        memset(e, 0, 0xa84);
        *(u32 *)(e + 0xa80) |= 1;
        *(i32 *)(e + 0xa64) = -1;
        *(i32 *)(e + 0xa68) = -1;
        *(i32 *)(e + 0xa6c) = -1;
        *(i32 *)(e + 0xa64) = (obj - (char *)Obj) / 0x15b0;
        *(i32 *)(e + 0xa68) = *(i16 *)(obj + 0x150c);
        if (arg != -1) {
            *(i32 *)(e + 0xa6c) = arg;
        }
        NewPlayerCharacter((GAMEOBJECT *)obj, g_unk00908a44, *(i16 *)(obj + 0x150c), 1);
        NuSPrintf(name, "rail_%d", i + 1);
        *(void **)(e + 0xa60) = edSpline_SplineFind((NUGSCN_s *)world, name);
        *(u8 *)(obj + 0x1523) = *((u8 *)GCDataList + g_unk00908a44 * 0x1cc + 0x17c);
        return i;
    }
    return -1;
}

struct Entry004babe0 {
    char pad0[0xa60];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    char pad70[0x10];
    i32 flag : 1;
};

struct List004babe0 {
    Entry004babe0 *entries;
    char pad4[2];
    i16 count;
};

struct Entry004babe0_4babe0 {
    char pad0[0xa60];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    char pad70[0x10];
    i32 flag : 1;
};

struct List004babe0_4babe0 {
    Entry004babe0_4babe0 *entries;
    char pad4[2];
    i16 count;
};

// from lb1 gameapi/unk_006320d0.cpp
void Rail_Reset(List004babe0_4babe0 *list) {
    i32 i;
    if (list == 0) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        u32 cd[2];
        u32 a;
        u32 b;
        i8 flag;
        cd[0] = list->entries[i].c;
        cd[1] = list->entries[i].d;
        b = list->entries[i].b;
        a = list->entries[i].a;
        flag = list->entries[i].flag;
        memset(&list->entries[i], 0, sizeof(Entry004babe0_4babe0));
        list->entries[i].c = cd[0];
        list->entries[i].d = cd[1];
        list->entries[i].b = b;
        list->entries[i].a = a;
        list->entries[i].flag = flag;
    }
}

struct List004bad00 {
    char *entries;
    char pad4[2];
    i16 count;
};

struct Entry004bad00 {
    char pad0[0x18];
    char pk1[0x24];
    char pk2[0xa64 - 0x3c];
    i32 obj;
    i32 chr;
    char pad[0xa80 - 0xa6c];
    u32 flags;
};

struct Obj004bad00 {
    u8 gap0[0x1fc - 0x0];
    u32 flags;
    u8 gap200[0x257 - 0x200];
    u8 b257;
    u8 gap258[0x15b0 - 0x258];
};
extern struct TIMER_s g_unk00a90ca8;

struct CharSys004bad00 {
    char pad0[0x18];
    char *models;
    u16 *map;
};

struct CHARACTERMODEL_s {
    u8 pad0[0x2 - 0x0];
    u8 flags;
    u8 pad3[0x8 - 0x3];
    struct CHARACTERANIM_s **animation_configs;
    void **animations;
    u8 pad10[0x14 - 0x10];
    void *points_of_interest[20];
    u8 pad64[0x6c - 0x64];
};

struct MINIANIMPACKET_s {
    u8 pad0[0x18 - 0x0];
    u8 flags; // 0x18
    u8 pad19[0x24 - 0x19];
};

// from lb1 gameapi/unk_006320d0.cpp
void RailSys_Update(List004bad00 *list, f32 blend) {
    i32 i;
    if (list == 0) {
        return;
    }
    Entry004bad00 *e = (Entry004bad00 *)list->entries;
    for (i = 0; i < list->count; i++, e++) {
        if (e->flags & 1) {
            u32 flags = e->flags;
            Obj004bad00 *o;
            i32 oi = e->obj;
            if (oi != -1 && oi < HIGHGAMEOBJECT) {
                o = &((Obj004bad00 *)Obj)[oi];
            } else {
                o = 0;
            }
            if (g_unk00a90ca8.time_elapsed > 0.0f) {
                if (o && (o->flags & 0x1000)) {
                    if ((flags & 4) && o->b257) {
                        e->flags = flags & ~4;
                    } else {
                        i32 c = e->chr;
                        u16 m = ((CharSys004bad00 *)apicharsys)->map[c];
                        if (m != 0xffff) {
                            UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)(((CharSys004bad00 *)apicharsys)->models + (i16)m * 0x6c),
                                                 (MINIANIMPACKET *)e->pk1, FRAMETIME * 30.0, 1.0f, blend);
                            UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)(((CharSys004bad00 *)apicharsys)->models +
                                                                            (i16)((CharSys004bad00 *)apicharsys)->map[c] * 0x6c),
                                                 (MINIANIMPACKET *)e->pk2, FRAMETIME * 30.0, 1.0f, blend);
                        }
                    }
                } else {
                    e->flags = flags & ~1;
                }
            }
        }
    }
}

void Rail_ClearRailSpecials(EntryList004baf10 *list, i32 index) {
    if (list && index > 0 && index < list->count) {
        memset(&list->entries[index].prev, 0, sizeof(V3_004baf10));
        memset(&list->entries[index].cur, 0, sizeof(V3_004baf10));
    }
}

void Rail_SetRailSpecial(EntryList004baf10 *list, i32 index, u32 *pos) {
    if (list && index >= 0 && index <= list->count) {
        if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
            list->entries[index].prev = list->entries[index].cur;
            list->entries[index].cur = *(V3_004baf10 *)pos;
        }
    }
}

struct ListEntry004baf90 {
    char pad0[0xa80];
    u32 bit0 : 1;
    u32 bit1 : 1;
    char pad1[0xa84 - 0xa84 + 0];
};

struct List004baf90 {
    char *entries;
    char pad0[2];
    i16 count;
};

void Rail_SetJump(List004baf90 *list, i32 index, i32 on) {
    if (list && index >= 0 && index <= list->count) {
        ((ListEntry004baf90 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
    }
}

struct List006326a0 {
    char *entries;
    char pad0[2];
    i16 count;
};

struct Big004bafe0 {
    char pad0[0x15b0];
};

struct Entry004bafe0 {
    char pad0[0xa64];
    i32 key;
    char pad1[0xa84 - 0xa68];
};

// from lb1 gameapi/unk_006320d0.cpp
i32 Rail_GetRailId(List006326a0 *list, Big004bafe0 *e) {
    if (list != 0 && e != 0) {
        i32 key = e - ((Big004bafe0 *)Obj);
        i32 i = 0;
        i32 count = list->count;
        if (count > 0) {
            Entry004bafe0 *p = (Entry004bafe0 *)list->entries;
            do {
                if (p->key == key) {
                    return i;
                }
                i++;
                p++;
            } while (i < count);
        }
    }
    return -1;
}

struct Entry004bb050 {
    char pad0[0x18];
    char anim[2][0x24];
    char poi[2][0x500];
    char padA60[0xa68 - 0xa60];
    i32 object[2];
    char padA70[0xa84 - 0xa70];
};

struct List004bb050 {
    Entry004bb050 *entries;
    char pad4[2];
    i16 count;
};

i32 Rail_GetObjectId(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].object[side != 0];
    }
    return -1;
}

char *Rail_GetMiniAnim(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].anim[side != 0];
    }
    return 0;
}

char *Rail_GetPoiMtx(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].poi[side != 0];
    }
    return 0;
}

void ConstantRumble(GameObject_s *object, f32 strength, f32 phase);

struct RailSparkEntry {
    u8 pad0[0xa70];
    f32 lean; // 0xa70
    u8 pada74[0xa7c - 0xa74];
    f32 braking; // 0xa7c
    u32 flags;   // 0xa80
};

struct RailSparkList {
    RailSparkEntry *entries; // 0x00
};

void DrawRailSparks(List006326a0 *list, i32 index, char *obj) {
    i32 flags = 0;
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    if (list != NULL && index >= 0 && index <= list->count && obj != NULL) {
        if (((RailSparkList *)list)->entries[index].lean > 0.4f) {
            flags = 0xc;
        } else if (((RailSparkList *)list)->entries[index].lean < -0.4f) {
            flags = 3;
        }
        if (((RailSparkList *)list)->entries[index].braking > 4.0f) {
            flags |= 6;
        }
        if (flags & 1 && UAT(UAT(obj, 0x50, char *), 0x1c, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xc30, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags & 2 && UAT(UAT(obj, 0x50, char *), 0x20, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xc70, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags & 4 && UAT(UAT(obj, 0x50, char *), 0x24, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xcb0, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags & 8 && UAT(UAT(obj, 0x50, char *), 0x28, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xcf0, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags != 0) {
            ConstantRumble((GameObject_s *)obj, 0.25f, 0.0f);
            PlaySfxById(GetSfxId("sparks"), &UAT(obj, 0x5c, nuvec_s));
            PlaySfxById(GetSfxId("minecart_wheels_squeal"), &UAT(obj, 0x5c, nuvec_s));
        }
    }
}

struct DrawRailSparksWorld {
    char pad0[0x138];
    char *p138;
};

struct Rail00632800Ent {
    char pad[0xa7c];
    f32 f7c;
};

extern i32 g_unk00966644;

struct Unk632a00Rd {
    char pad[0x2c];
    f32 fa;
    f32 fb;
};

struct Unk632a00Ent {
    char pad[0xa70];
    f32 f;
    f32 g;
    f32 h;
    f32 i;
    u32 flags;
};

struct Unk632a00List {
    Unk632a00Ent *entries;
    char pad4[2];
    i16 count;
};

struct Big006326e0 {
    char pad0[0x1648];
};

void DrawRailSparks(List006326a0 *list, i32 index, char *obj);
i32 FUN_005c3fb0(WORLDINFO_s *a, GameObject_s *b);

// from lb1 gameapi/unk_006320d0.cpp
i32 MovePlayer_Rails(GameObject_s *object) {
    i32 idx = -1;
    nuhspecial_s *sp = 0;
    f32 fa = 0.0f;
    f32 fb;
    f32 step;
    char *world = (char *)WorldInfo_CurrentlyActive();
    Unk632a00Rd *rd = *(Unk632a00Rd **)((char *)object + 0x1114);
    Unk632a00List *sys = *(Unk632a00List **)(world + 0x521c);
    nuvec_s v1 = v001;
    if (sys != 0) {
        fa = rd->fa;
        fb = rd->fb;
        if (*(u32 *)(*(char **)(*(char **)((char *)object + 0x54) + 0x24) + 0xfc) & 0x200000) {
            idx = Rail_GetRailId((List006326a0 *)sys, (Big004bafe0 *)object);
            if (idx != -1) {
                nuvec_s v2 = v001;
                nuvec_s neg;
                sp = (nuhspecial_s *)&sys->entries[idx];
                if (*(u8 *)((char *)object + 0x1fc) & 0x80) {
                    f32 f_old = ((Unk632a00Ent *)sp)->f;
                    sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, fa, FRAMETIME * g_unk00918108 * NuFabs(fa));
                    sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 0.0f, g_unk0091810c * FRAMETIME);
                    sys->entries[idx].f = SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
                    if (f_old != 0.0f && sys->entries[idx].f < 0.0005f && sys->entries[idx].f > (-0.0005f)) {
                        PlaySfxById(GetSfxId("minecart_rail_clunk"), (nuvec_s *)((char *)object + 0x5c));
                        sys->entries[idx].f = 0.0f;
                    }
                    if (!(sys->entries[idx].flags & 2)) {
                        step = NuFabs(fb) * g_unk00918110;
                        sys->entries[idx].i = fb * -g_unk009187c8;
                        sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, 4.0f, g_unk00918114);
                        if (sys->entries[idx].h < 0.0f) {
                            sys->entries[idx].h = 0.0f;
                        }
                    }
                } else if (*(u8 *)((char *)object + 0x24c) != 0xff) {
                    nuvec_s d;
                    NuVecDist((nuvec_s *)((char *)object + 0x80), (nuvec_s *)((char *)Player[0] + 0x80), &d);
                    NuVecRotateY(&d, &d, *(u16 *)((char *)object + 0x246));
                    step = g_unk00918108 * FRAMETIME;
                    sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 0.0f, step);
                    sys->entries[idx].f = SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
                    sys->entries[idx].i = 6.0f;
                    sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                    sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                    if (sys->entries[idx].h < 0.0f) {
                        sys->entries[idx].h = 0.0f;
                    }
                } else {
                    nuvec_s d;
                    NuVecDist((nuvec_s *)((char *)object + 0x80), (nuvec_s *)((char *)Player[0] + 0x80), &d);
                    NuVecRotateY(&d, &d, *(u16 *)((char *)object + 0x246));
                    if (d.z < 0.0f) {
                        step = g_unk00918108 * FRAMETIME;
                        sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 1.0f, step);
                    } else {
                        step = g_unk00918108 * FRAMETIME;
                        sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, (-1.0f), step);
                    }
                    sys->entries[idx].f = SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
                    if (d.x < 0.0f) {
                        sys->entries[idx].i = g_unk009187c8;
                        sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, 12.0f, g_unk00918114);
                        if (sys->entries[idx].h < 0.0f) {
                            sys->entries[idx].h = 0.0f;
                        }
                    } else {
                        sys->entries[idx].i = -g_unk009187c8;
                        sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, 9.0f, g_unk00918114);
                        if (sys->entries[idx].h < 0.0f) {
                            sys->entries[idx].h = 0.0f;
                        }
                    }
                }
                if (!(sys->entries[idx].flags & 4) && (sys->entries[idx].flags & 2) && sys->entries[idx].h > 10.0f) {
                    sys->entries[idx].flags |= 4;
                }
                *(u32 *)((char *)object + 0x1fc) |= 0x20;
                *(u8 *)((char *)object + 0x151e) = 5;
                if (NuSpecialExistsFn(sp)) {
                    f32 x;
                    nuinstanim_s *ia = (nuinstanim_s *)NuSpecialGetInstAnim((nuhspecial_s *)&sys->entries[idx]);
                    if (ia != 0) {
                        x = *(f32 *)((char *)ia + 0x4c) - sys->entries[idx].h;
                        if (x < 1.0f) {
                            if (NuSpecialExistsFn((nuhspecial_s *)((char *)&sys->entries[idx] + 0xc))) {
                                sp = (nuhspecial_s *)((char *)&sys->entries[idx] + 0xc);
                                x = (f32)(NuSpecialGetAnimEndFrame(sp) + (x - 2.0));
                            } else {
                                x = 1.0f;
                            }
                        }
                    } else {
                        x = 1.0f;
                    }
                    if (NuSpecialGetVisibilityFn(sp)) {
                        f32 y0 = *(f32 *)((char *)object + 0x10b4);
                        EvalAnim(sp, x, (numtx_s *)((char *)object + 0x1080), 1);
                        NuMtxPreRotateY((numtx_s *)((char *)object + 0x1080), 0x8000);
                        *(nuvec_s *)((char *)object + 0x1c0) = *(nuvec_s *)((char *)object + 0x10b0);
                        if (sys->entries[idx].flags & 4) {
                            *(f32 *)((char *)object + 0x10b4) = *(f32 *)((char *)object + 0x6c) * FRAMETIME + y0;
                        }
                    } else {
                        EvalAnim(sp, x, (numtx_s *)((char *)object + 0x1080), 1);
                        NuMtxPreRotateY((numtx_s *)((char *)object + 0x1080), 0x8000);
                    }
                    nuvec_s *position = (nuvec_s *)((char *)object + 0x10b0);
                    numtx_s mtx = *(numtx_s *)((char *)object + 0x1080);
                    NuVecDist(position, (nuvec_s *)((char *)object + 0x5c), (nuvec_s *)((char *)object + 0x13a4));
                    NuVecScale((nuvec_s *)((char *)object + 0x13a4), (nuvec_s *)((char *)object + 0x13a4), 1.0f / FRAMETIME);
                    *(nuvec_s *)((char *)object + 0x8c) = *position;
                    *(nuvec_s *)((char *)object + 0x5c) = *position;
                    *(nuvec_s *)((char *)object + 0x1b4) = *position;
                    NuVecRotateY(&v1, &v1, *(u16 *)((char *)object + 0x246) + 0x4000);
                    NuVecScale(&v1, &v1, (f32)(sys->entries[idx].f * 0.3330000042915344));
                    NuVecAdd((nuvec_s *)((char *)object + 0x5c), (nuvec_s *)((char *)object + 0x5c), &v1);
                    NuVecNeg(&neg, position);
                    NuMtxPreTranslate(&mtx, &neg);
                    NuVecMtxRotate(&v2, &v2, &mtx);
                    {
                        i32 ang = NuAtan2D(v2.x, v2.z);
                        *(u16 *)((char *)object + 0x246) = (u16)ang;
                        *(u16 *)((char *)object + 0x5a) = (u16)ang;
                        *(u16 *)((char *)object + 0x58) = (u16)ang;
                    }
                    DrawRailSparks((List006326a0 *)sys, idx, (char *)object);
                } else if (NuSpecialExistsFn((nuhspecial_s *)&sys->entries[idx])) {
                    NuSpecialGetVisibilityFn((nuhspecial_s *)&sys->entries[idx]);
                }
            }
            FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
            return 1;
        }
    }
    return 0;
}

extern f32 g_unk009c45f4;

// from lb1 gameapi/unk_006320a0.cpp
void FUN_004bbf50(List006326a0 *list, nuvec_s *target, nuvec_s *pos, GameObject_s **objects, i32 count) {
    nuvec_s delta;
    WorldInfo_CurrentlyActive();
    if (g_unk0091811c != 0 && objects != 0) {
        i32 sum = 0;
        i32 i;
        i32 riders = 0;
        NuVecDist(pos, target, &delta);
        for (i = 0; i < count; i++) {
            GameObject_s *object = objects[i];
            if (object != 0 && UAT(object, 0x1fc, u8) & 0x80) {
                i32 index = Rail_GetRailId(list, (Big004bafe0 *)object);
                if (index != -1) {
                    sum += ((Unk632a00List *)list)->entries[index].h;
                    riders++;
                }
            }
        }
        if (riders != 0) {
            f32 speed;
            sum /= riders;
            if (sum >= 15) {
                speed = g_unk00918120;
            } else if (sum < 7) {
                speed = g_unk00918124;
            } else {
                speed = 1.0f;
            }
            g_unk009c45f4 = SeekLinearF(g_unk009c45f4, speed, FRAMETIME);
            NuVecScale(&delta, &delta, g_unk009c45f4);
            NuVecAdd(&delta, &delta, target);
            f32 y = pos->y;
            *pos = delta;
            pos->y = y;
            GameShadow(0, pos, 5.0f, -1);
        }
    }
}

extern "C" void StartTurn(GAMEOBJECT *object) {
    UAT(object, 0x9c5, u8) = 0x2a;
    UAT(object, 0x9ba, i16) = UAT(object, 0x1598, i16);
    UAT(object, 0x988, f32) = g_unk00918128;
    UAT(object, 0x980, f32) = g_unk00918128;
    UAT(object, 0x984, f32) = UAT(object, 0x980, f32);
    PlaySfx("XWing_LoopDeLoop", &UAT(object, 0x80, nuvec_s));
}

extern "C" void Hint_SetComplete(i32 hint);

// from lb1 batman/move_unk.cpp
void FUN_004bc180(GameObject_s *go, i32 jump_pressed, i32 unused, GAMEPAD_s *pad, i32 allow_loop) {
    GameObject_s *o = go;
    f32 timer;
    if ((u8)o->character_context == 0x3a) {
        timer = o->context_timer - FRAMETIME;
        o->context_timer = timer;
        if (timer <= 0.0f) {
            o->character_context = -1;
        }
        return;
    }
    if ((u8)o->character_context == 0x36) {
        timer = o->context_timer - FRAMETIME;
        o->context_timer = timer;
        if (timer <= 0.0f) {
            o->character_context = -1;
            o->secondary_lean_angle = 0;
            o->delayed_turn_timer = 0.3f;
        } else {
            o->secondary_lean_angle =
                (u16)((1.0 - (NuSinApprox(0x4000 - (i32)((1.0f - timer / o->context_duration) * -32768.0)) + 1.0f) * 0.5) * 65536.0);
        }
        return;
    }
    if (UAT(UAT(o, 0x54, CHARACTERDATA *)->game_character, 0xc4, f32) > 0.0f && (u8)o->character_context == 0xff) {
        GameObject_s *other = (GameObject_s *)GetOtherActivePlayer((struct gameobject_s *)o);
        i32 loop_request = 0;
        i32 roll_request = 0;
        i32 turn_request = 0;
        if (allow_loop != 0 && o->in_narrow_socket != 0 && other != 0 && other->in_narrow_socket != 0 &&
            (u8)other->character_context == 0x36 && other->context_timer < other->context_duration - (f64)0.2f &&
            other->context_timer > 0.3f &&
            GoingForwardsAlongNarrowSock((struct gameobject_s *)other) == GoingForwardsAlongNarrowSock((struct gameobject_s *)go)) {
            loop_request = 2;
            jump_pressed = 1;
        } else if (o->delayed_turn_timer <= 0.0f) {
            i32 difference = RotDiff(UAT(o, 0x246, u16), GamePad_InputAngle((struct gameobject_s *)go, (struct GAMEPAD *)pad));
            if (UAT(o, 0x12e4, i32) == 0 && UAT(pad, 0x28, f32) > 0.0f) {
                roll_request = 0;
                if ((u32)(difference + 0x5fff) <= 0x58e2) {
                    roll_request = 2;
                } else if ((u32)(difference - 0x71d) <= 0x58e2) {
                    roll_request = 1;
                } else if (abs(difference) >= 0x4000) {
                    turn_request = 1;
                } else {
                    loop_request = 1;
                }
            } else {
                loop_request = 1;
            }
        }
        if ((loop_request != 0 || turn_request != 0) && allow_loop == 0) {
            loop_request = 0;
            turn_request = 0;
        }
        if (jump_pressed == 0) {
            return;
        }
        if (loop_request != 0) {
            if (loop_request != 2 && o->in_narrow_socket != 0 && other != 0 &&
                ((u8)other->character_context == 0x2a || (u8)other->character_context == 0x36 || (u8)other->character_context == 0x3a)) {
                return;
            }
            o->character_context = 0x36;
            o->context_animation = o->idle_anim;
            o->context_duration = g_unk0091812c;
            o->context_timer = g_unk0091812c;
            PlaySfx("XWing_LoopDeLoop", &o->collision_position);
            Hint_SetComplete(0x287);
        } else if (roll_request != 0) {
            if (o->in_narrow_socket != 0 && other != 0 && ((u8)other->character_context == 0x2a || (u8)other->character_context == 0x36)) {
                return;
            }
            o->character_context = 0x3a;
            o->context_animation = o->idle_anim;
            o->context_timer = o->context_duration = 0.75f;
            o->context_phase = (u8)(roll_request - 1);
            PlaySfx("XWing_LoopDeLoop", &o->collision_position);
        } else if (turn_request != 0) {
            if (o->in_narrow_socket != 0 && other != 0 &&
                ((u8)other->character_context == 0x2a || (u8)other->character_context == 0x36 || (u8)other->character_context == 0x3a)) {
                return;
            }
            StartTurn((struct gameobject_s *)o);
        }
    }
}

extern i32 g_unk009651f8;
extern f32 g_unk009651fc;
extern f32 g_unk00965200;
extern f32 g_unk00acd99c;
extern f32 g_unk0081dfe4;
f32 NuSinApprox(i32 angle);
i32 FUN_00419f90(GameObject_s *object);
extern f32 g_942e44;

struct Unk4bd420Bits {
    u32 bits0 : 9;
    u32 bit9 : 1;
    u32 bits10 : 22;
};

extern i32 g_unk00960e60;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
void Jump_StartSfx(GameObject_s *o);
extern u16 g_009c46bc;

// from lb1 legogame/move_unk.cpp
void Jump_ContextSway(JObj *o, numtx_s *m) {
    f32 timer;
    f32 pitch_duration;
    f32 turn_duration;
    timer = o->context_timer;
    g_009187d0 = 200;
    g_009c46bc = 0x14;
    pitch_duration = (f32)(*(f32 *)((u8 *)o + 0x988) * 0.5) * 0.5f;
    turn_duration = g_00918130 * *(f32 *)((u8 *)o + 0x988);
    if (!(timer < turn_duration)) {
        return;
    }
    if (pitch_duration > timer) {
        f32 s = NuCosApprox((i32)((1.0f - timer * (1.0f / pitch_duration)) * 16384.0 + 32768.0));
        NuMtxPreRotateX(m, (i16)(i32)((s + 1.0) * -3640.0));
    }
    f32 s = NuSinApprox(0x4000 - (i32)((1.0f - timer * (1.0f / turn_duration)) * -32768.0));
    NuMtxPreRotateZ(m, (i16)(i32)((1.0f - (s + 1.0f) * 0.5f) * (((i32)g_009187cc << 16) / 360)));
}

static void IsTurnRequested(GAMEOBJECT *object, u16 input_angle, i32 *turn, i32 finish_turn) {
    if (object == Player[0] || object == Player[1]) {
        f32 waggle = object->player.pad->waggle_magnitude;
        f32 magnitude;
        *(u32 *)&magnitude = *(u32 *)&waggle & 0x7fffffff;
        if (magnitude > 0.25f) {
            return;
        }
    }
    if (abs(RotDiff(object->movement_angle, input_angle)) < 0x71c7) {
        return;
    }
    *turn = 1;
    if (object->player.character_context == CHARACTER_CONTEXT_LOOP) {
        if (!finish_turn) {
            *turn = 0;
        }
        object->player.flags_e24 |= APIOBJECT_LOOP_TURN;
    }
}

struct LEVELSPLINES_s {
    struct nugspline_s *start;           // 0x00
    struct nugspline_s *start_cam;       // 0x04
    struct nugspline_s *point_cam;       // 0x08
    struct nugspline_s *finish_line;     // 0x0c
    struct nugspline_s *cam_start;       // 0x10
    struct nugspline_s *split;           // 0x14
    struct nugspline_s *map_cam;         // 0x18
    struct nugspline_s *map_look;        // 0x1c
    struct nugspline_s *e_entrances[6];  // 0x20
    struct nugspline_s *jabba_entrance1; // 0x38
    struct nugspline_s *custom_cam;      // 0x3c
    struct nugspline_s *turn_around_1;   // 0x40
    struct nugspline_s *turn_around_2;   // 0x44
    struct nugspline_s *custard;         // 0x48
    struct nugspline_s *bonus_zones[5];  // 0x4c
    struct nugspline_s *mission_cam;     // 0x60
};

void FUN_lb1x00631c40(GameObject_s *obj);
struct CHARLAYER_s;

struct HEADLIGHT_s {
    u8 pad0[0x8 - 0x0];
    f32 colour[3];      // 0x08
    f32 angle;          // 0x14
    f32 flash_on_time;  // 0x18
    f32 flash_off_time; // 0x1c
    u8 pad20[0x24 - 0x20];
    i32 yrot_speed; // 0x24
    u16 xang;       // 0x28
    i8 locator;     // 0x2a
};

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
    HEADLIGHT_s headlights[2];        // 0x44
    f32 tiptoe_speed;                 // 0x9c
    f32 walk_speed;                   // 0xa0
    f32 run_speed;                    // 0xa4
    f32 backwards_factor;             // 0xa8
    f32 air_gravity;                  // 0xac
    f32 hover_height;                 // 0xb0
    f32 jump_speed;                   // 0xb4
    f32 jump_duration;                // 0xb8
    f32 jump_height;                  // 0xbc
    f32 jump_2_speed;                 // 0xc0
    f32 jump_2_duration;              // 0xc4
    f32 jump_2_height;                // 0xc8
    f32 acceleration;                 // 0xcc
    f32 hover_time;                   // 0xd0
    f32 collision_radius;             // 0xd4
    f32 maxheadturn;                  // 0xd8
    f32 maxheadtilt;                  // 0xdc
    f32 headrotrate;                  // 0xe0
    f32 cloak_up_angle;               // 0xe4
    f32 cloak_down_angle;             // 0xe8
    f32 viewrange;                    // 0xec
    f32 heardistance;                 // 0xf0
    f32 max_viewheight;               // 0xf4
    f32 min_viewheight;               // 0xf8
    f32 turn_rate;                    // 0xfc
    f32 high_speed_turn_rate;         // 0x100
    f32 speed_up_time;                // 0x104
    f32 slow_down_time;               // 0x108
    f32 jump_move_speed_scale;        // 0x10c
    f32 loop_height;                  // 0x110
    f32 blobshadow_size;              // 0x114
    f32 weight;                       // 0x118
    f32 stun_die_chance;              // 0x11c
    f32 die_air_punch_chance;         // 0x120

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
    }; // 0x124

    u32 abilities; // 0x128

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
    }; // 0x12c

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0x130

    u32 layer_mask_special;     // 0x134
    u32 layer_mask;             // 0x138
    u32 layer_mask_medium;      // 0x13c
    u32 layer_mask_low;         // 0x140
    u32 layer_mask_dead;        // 0x144
    u32 ride_layers_off;        // 0x148
    f32 mediumres_swapdist;     // 0x14c
    f32 lowres_swapdist;        // 0x150
    u32 shadow_locators;        // 0x154
    u32 thrust_locators;        // 0x158
    u32 splat_locators;         // 0x15c
    f32 ai_update_distance[4];  // 0x160
    u8 ai_update_interval[4];   // 0x170
    i16 sfx_misc[6];            // 0x174
    i16 sfx_punch_hit;          // 0x180
    i16 sfx_beepbeep;           // 0x182
    i16 sfx_phobia;             // 0x184
    i16 s186;                   // 0x186
    i16 weapon_model;           // 0x188
    i16 default_items[5];       // 0x18a
    i16 rider_action;           // 0x194
    u16 coin_value;             // 0x196
    i8 weapon_locator[4];       // 0x198
    i8 weapon_shoot_locator[4]; // 0x19c
    i8 streak_joints[4][2];     // 0x1a0
    i8 hand_locators[2];        // 0x1a8
    i8 grapple_locator[2];      // 0x1aa
    i8 shield_locator;          // 0x1ac
    i8 head_locator;            // 0x1ad
    i8 collision_locator;       // 0x1ae
    i8 thingy_locator;          // 0x1af
    i8 helmet_locator;          // 0x1b0
    i8 hat_locator;             // 0x1b1
    i8 throw_locator;           // 0x1b2
    i8 ride_locator;            // 0x1b3
    i8 poo_locator;             // 0x1b4

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1b5

    u8 pad1b6[0x1c0 - 0x1b6];
    i8 backpack_layers[4]; // 0x1c0
    u8 wheel_pivot;        // 0x1c4
    u8 pad1c5;             // 0x1c5
    u8 phobias;            // 0x1c6
    u8 chatter_delay;      // 0x1c7
    i8 security_guard;     // 0x1c8
    i8 security_access;    // 0x1c9
    i8 detonator_type;     // 0x1ca
    u8 layer_count;        // 0x1cb
};

i32 Unk_lb1x0065c4d0(GameObject_s *obj);
i32 TakeOver_SetAction(GameObject_s *o);
extern i32 g_unklb1x00acc80c;
struct Objlb1x0065c500;

struct Unk_GameObject1134 {
    u8 count; // 0x00
    u8 pad1[0x14 - 1];
    i32 yaw[5];  // 0x14
    i32 roll[5]; // 0x28
};

// from lb1 batman/move_unk.cpp
void FUN_004bc7f0(GameObject_s *object, i32 mode, GAMEPAD_s *pad) {
    if (object->character_context == 0x2a) {
        f32 half = object->context_duration * 0.5f;
        f32 quarter = half * 0.5f;
        f32 three_quarter = half + quarter;
        if (object->flags128c & 0x8) {
            f32 lean = object->secondary_lean_angle * (1.0 / 16384.0);
            object->context_timer = object->context_duration - lean * quarter;
            object->flags128c &= ~0x8;
        }
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
            i32 i;
            i32 outside =
                OutSideSplineArea(&object->collision_position, ((struct LEVELSPLINES_s *)WORLD->camera_splines)->turn_around_1, 0, 0, 0);
            i32 inside =
                OutSideSplineArea(&object->collision_position, ((struct LEVELSPLINES_s *)WORLD->camera_splines)->turn_around_2, 0, 0, 1);
            if (outside != 0 || inside != 0) {
                object->context_timer = FRAMETIME;
                return;
            }
            UAT(object, 0x128c, u32) &= ~4;
            UAT(object, 0x58, u16) = UAT(object, 0x5a, u16) = UAT(object, 0x246, u16) = UAT(object, 0x58, u16) + 0x8000;
            object->character_context = -1;
            if (UAT(object, 0x1134, Unk_GameObject1134 *) != NULL) {
                for (i = 0; i < UAT(object, 0x1134, Unk_GameObject1134 *)->count; i++) {
                    UAT(object, 0x1134, Unk_GameObject1134 *)->yaw[i] += 0x8000;
                    UAT(object, 0x1134, Unk_GameObject1134 *)->roll[i] = 0x8000 - UAT(object, 0x1134, Unk_GameObject1134 *)->roll[i];
                }
            }
            UAT(object, 0x128c, u32) &= ~8;
            UAT(object, 0x1218, f32) = 1.0f;
            UAT(object, 0x1282, i16) = 0;
            UAT(object, 0x1280, i16) = 0;
            UAT(object, 0x1284, i16) = 0;
            return;
        }
        if (object->context_timer >= three_quarter) {
            f32 phase = object->context_timer - three_quarter;
            object->secondary_lean_angle = (i32)((1.0f - (1.0f / quarter) * phase) * 16384.0);
            return;
        }
        if (object->context_timer >= half) {
            f32 phase = object->context_timer - half;
            object->secondary_lean_angle =
                (i32)(NuCosApprox((i32)((1.0f - (1.0f / quarter) * phase) * 16384.0 + 49152.0)) * 20024.0 + 16384.0);
        }
    } else {
        if (object->character_context != -1 && object->character_context != 0x36) {
            return;
        }
        GameObject_s *other;
        if (object->flags1fc & 0x80) {
            other = (GameObject_s *)GetOtherActivePlayer((struct gameobject_s *)object);
        } else {
            other = 0;
        }
        i32 finish_turn = object->character_context == 0x36 && object->secondary_lean_angle >= 0 && object->secondary_lean_angle <= 0x4000;
        if ((object->flags1fc & 0x80) && object->delayed_turn_timer <= 0.0f && object->in_narrow_socket) {
            if ((object->character_context != 0x36 || finish_turn) && other != 0 && other->in_narrow_socket) {
                if (GoingForwardsAlongNarrowSock((struct gameobject_s *)object) !=
                    GoingForwardsAlongNarrowSock((struct gameobject_s *)other)) {
                    if (other->character_context == 0x2a && other->context_timer >= other->context_duration * 0.75f) {
                        return;
                    }
                    StartTurn((struct gameobject_s *)object);
                    return;
                }
            }
        }
        if (object->in_narrow_socket && other != 0 &&
            (other->character_context == 0x2a || other->character_context == 0x36 || other->character_context == 0x3a)) {
            return;
        }
        i32 turn = 0;
        if ((object->flags128c & 4) == 0 && (mode == 0 || object->character_context != -1)) {
            if ((UAT(object, 0x1374, u32) & 0x80000000) == 0 && UnderPlayerControl((struct gameobject_s *)object) == 0) {
                return;
            }
            if (!(pad->input_magnitude > 0.0f)) {
                return;
            }
            u16 input_angle = GamePad_InputAngle((struct gameobject_s *)object, (struct GAMEPAD *)pad);
            if (object->in_narrow_socket) {
                if (object->delayed_turn_timer <= 0.0f) {
                    u16 heading = (*(struct sockrot_s *)&(*(struct sockposition_s *)&object->sock_position).midpoint_rotation).y;
                    if (abs(RotDiff(heading, object->movement_facing_angle)) <= 0x4000) {
                        if (abs(RotDiff(heading, input_angle)) > 0x6000) {
                            turn = 1;
                        }
                    } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
                        turn = 1;
                    }
                }
                IsTurnRequested((struct gameobject_s *)object, input_angle, &turn, finish_turn);
            } else {
                IsTurnRequested((struct gameobject_s *)object, input_angle, &turn, finish_turn);
            }
            if (turn == 0) {
                return;
            }
        }
        StartTurn((struct gameobject_s *)object);
    }
}

void Jump_ContextSway(JObj *object, numtx_s *mtx);

void FUN_004bcd90(GameObject_s *object, numtx_s *mtx) {
    i32 angle;
    switch (UAT(object, 0x9c5, i8)) {
        case 0x2a:
            Jump_ContextSway((JObj *)object, mtx);
            break;
        case 0x3a:
            angle =
                (i32)((1.0 -
                       (1.0f + NuSinApprox(0x4000 - (i32)((1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32)) * -32768.0))) * 0.5) *
                      65536.0);
            if (UAT(object, 0x9c3, u8) == 0) {
                NuMtxPreRotateZ(mtx, angle);
            } else {
                NuMtxPreRotateZ(mtx, -angle);
            }
            break;
        case 0x4e:
            if (UAT(object, 0x112c, char *) != NULL && UAT(UAT(object, 0x112c, char *), 0xc, u8) & 0x40 && UAT(object, 0x9c5, i8) == 0x4e &&
                UAT(object, 0x9c6, u8) == 5) {
                NuMtxPreRotateY(mtx, 0x8000);
            }
            break;
        case 0x45:
            NuMtxPreRotateY(mtx, UAT(object, 0x9b8, u16));
            break;
    }
}

struct TurnAreaSplines {
    char pad0[0x40];
    nugspline_s *outside; // 0x40
    nugspline_s *inside;  // 0x44
};

struct TurnWorldView {
    u8 gap0[0x2ad4 - 0x0];
    TurnAreaSplines *splines;
};
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
i32 Unk_0065c500(char *obj);
extern i32 g_unk00acd80c;
struct Obj0065c530;
void FUN_0065c530(Obj0065c530 *obj);

void TurnCode(GAMEOBJECT *object, i32 mode, GAMEPAD *pad) {
    if (WORLD->area != NULL && (WORLD->area == BATTLEOVERCORUSCANT_ADATA || WORLD->area == PODSPRINT_ADATA)) {
        return;
    }

    if (object->player.character_context == CHARACTER_CONTEXT_TURN) {
        f32 half_duration = object->player.context_duration * 0.5f;
        f32 quarter_duration = half_duration * 0.5f;
        f32 three_quarter_duration = half_duration + quarter_duration;
        f32 phase;
        i32 outside;
        i32 inside;
        i32 i;
        i32 index;

        if ((object->player.flags_e24 & APIOBJECT_LOOP_TURN) != 0) {
            f32 lean = (f32)object->player.secondary_lean_angle * (1.0f / 16384.0f);
            object->player.flags_e24 &= ~APIOBJECT_LOOP_TURN;
            object->player.context_timer = object->player.context_duration - lean * quarter_duration;
        }

        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            outside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[16], NULL, NULL, 0);
            inside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[17], NULL, NULL, 1);
            if (outside != 0 || inside != 0) {
                object->player.context_timer = FRAMETIME;
                return;
            }

            object->player.flags_e24 &= ~APIOBJECT_BOUNDARY_TURN;
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            object->facing_angle = object->movement_facing_angle = object->movement_angle = object->facing_angle + 0x8000;

            if (object->player.torpedo != NULL) {
                for (i = 0; i < object->player.torpedo->count; ++i) {
                    object->player.torpedo->pickup_data[i] += 0x8000;
                    object->player.torpedo->pickup_flags[i] = 0x8000 - object->player.torpedo->pickup_flags[i];
                }
            }

            object->player.secondary_lean_angle = 0;
            object->player.movement_lean_angle = 0;
            object->player.speed_boost = 1.0f;
            object->player.tertiary_lean_angle = 0;
            object->player.flags_e24 &= ~APIOBJECT_LOOP_TURN;
            return;
        }

        if (object->player.context_timer >= three_quarter_duration) {
            phase = object->player.context_timer - three_quarter_duration;
            object->player.secondary_lean_angle = (i32)((1.0f - (1.0f / quarter_duration) * phase) * 16384.0f);
            return;
        }
        if (!(object->player.context_timer >= half_duration)) {
            return;
        }
        phase = object->player.context_timer - half_duration;
        index = ((i32)((1.0f - (1.0f / quarter_duration) * phase) * 16384.0f + 49152.0f + 16384.0f) >> 1) & 0x7fff;
        object->player.secondary_lean_angle = (i32)(20024.0f * NuTrigTable[index] + 16384.0f);
    } else {
        GAMEOBJECT *other;
        i32 finish_turn;
        i32 turn;
        u16 input_angle;
        u16 heading;

        if (object->player.character_context != CHARACTER_CONTEXT_NONE && object->player.character_context != CHARACTER_CONTEXT_LOOP) {
            return;
        }

        other = (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 ? GetOtherActivePlayer(object) : NULL;
        finish_turn = object->player.character_context == CHARACTER_CONTEXT_LOOP && object->player.secondary_lean_angle >= 0 &&
                      object->player.secondary_lean_angle <= 0x4000;

        if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.delayed_turn_timer <= 0.0f &&
            object->player.in_narrow_socket) {
            if ((object->player.character_context != CHARACTER_CONTEXT_LOOP || finish_turn) && other != NULL &&
                other->player.in_narrow_socket) {
                if (GoingForwardsAlongNarrowSock(object) != GoingForwardsAlongNarrowSock(other)) {
                    if (other->player.character_context == CHARACTER_CONTEXT_TURN &&
                        other->player.context_timer >= 0.75f * other->player.context_duration) {
                        return;
                    }
                    StartTurn(object);
                    return;
                }
            }
        }
        if (object->player.in_narrow_socket && other != NULL &&
            (other->player.character_context == CHARACTER_CONTEXT_TURN || other->player.character_context == CHARACTER_CONTEXT_LOOP ||
             other->player.character_context == CHARACTER_CONTEXT_BARREL_ROLL)) {
            return;
        }

        turn = 0;
        if ((object->player.flags_e24 & APIOBJECT_BOUNDARY_TURN) == 0 &&
            (mode == 0 || object->player.character_context != CHARACTER_CONTEXT_NONE)) {
            if ((object->flags_ef0 & APIOBJECT_CAN_TURN) == 0 && UnderPlayerControl(object) == 0) {
                return;
            }
            if (!(pad->input_magnitude > 0.0f)) {
                return;
            }

            input_angle = GamePad_InputAngle(object, pad);
            if (object->player.in_narrow_socket) {
                if (object->player.delayed_turn_timer <= 0.0f) {
                    heading = object->sock_heading;
                    if (abs(RotDiff(heading, object->movement_facing_angle)) <= 0x4000) {
                        if (abs(RotDiff(heading, input_angle)) > 0x6000) {
                            turn = 1;
                        }
                    } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
                        turn = 1;
                    }
                }
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            } else {
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            }
            if (!turn) {
                return;
            }
        }

        StartTurn(object);
    }
}

static void VehicleThrust(GAMEOBJECT *object) {
    f32 speed = GetVehicleSpeedMul(object, object->player.pad->input_magnitude);
    f32 target;
    i32 i;
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    target = speed * 0.75 + 0.75;
    object->player.thrust_effect_scale =
        SeekValF(object->player.thrust_effect_scale, target, object->player.thrust_effect_scale < target ? 8.0f : 3.0f);
    for (i = 0; i < 4; ++i) {
        object->player.effect_noise[i] = (u8)(qrand() >> 8);
    }
}

struct JObj_4bcff0 {
    u8 pad0[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x958 - 0x68];
    nuvec_s ai_update_position; // 0x958
    u8 pad964[0x9c3 - 0x964];
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    u8 character_context; // 0x9c5
    u8 pad9c6[0x1560 - 0x9c6];
    nuvec_s launch_origin; // 0x1560
};

// from lb1 legogame/move_unk.cpp
void StartLaunch(GameObject_s *go) {
    JObj_4bcff0 *object = (JObj_4bcff0 *)go;
    if (object->character_context == 0x2c) {
        return;
    }
    Player_ClearContext((GAMEOBJECT *)go, 1);
    Player_ResetContexts((PLAYERPACKET *)go);
    object->character_context = 0x2c;
    object->context_phase = 0;
    object->launch_origin = object->ai_update_position = object->position;
}

extern void *g_unk009c3c70;
extern void *g_unk009c3cd8;
extern f32 g_unk009c4674;

// from lb1 legogame/move_unk.cpp
static void FUN_004bd070(GameObject_s *go) {
    JObj *object = (JObj *)go;
    f32 hover;
    if (UAT(go, 0x9c5, u8) != 0x2c) {
        return;
    }
    if (g_unk009c3c70 != NULL && UAT(WORLD, 0x130, void *) == g_unk009c3c70) {
        hover = -1.5f;
    } else if (g_unk009c3cd8 != NULL && UAT(WORLD, 0x130, void *) == g_unk009c3cd8 && UAT(go, 0x338, void *) != NULL) {
        hover = UAT(UAT(go, 0x338, void *), 0x14, f32);
        hover += g_unk009c4674;
    } else {
        hover = FUN_004b8490((GameObject_s *)go);
        if (hover == 2000000.0) {
            hover = 0.0f;
        }
    }
    UAT(go, 0x151e, u8) = 0;
    switch (UAT(go, 0x9c3, u8)) {
        case 0:
            if (object->position.y >= hover) {
                UAT(go, 0x9c3, u8) = 1;
            } else {
                *(u16 *)&object->pad244 = 0xc000;
                *(u16 *)&object->pad248[0] = 0;
                object->velocity_x = object->velocity_y = 0.0f;
                object->velocity_z = UAT(object->character_data->game_character, 0x58, f32);
                object->velocity_z *= 0.5f;
                break;
            }
        case 1:
            *(u16 *)&object->pad244 = TurnRot(*(u16 *)&object->pad244, 0, 0x10000, 0);
            *(u16 *)&object->pad248[0] = 0;
            object->velocity_x = object->velocity_y = 0.0f;
            object->velocity_z = (f32)(UAT(object->character_data->game_character, 0x58, f32) * 0.5);
            if (*(u16 *)&object->pad244 == 0) {
                UAT(go, 0x9c3, u8) = 2;
                UAT(go, 0x95c, f32) = object->position.y;
                UAT(go, 0x980, f32) = 0.0f;
            }
            break;
        case 2: {
            f32 time;
            UAT(go, 0x980, f32) += FRAMETIME;
            time = UAT(go, 0x980, f32);
            if (time >= 1.0f) {
                UAT(go, 0x9c5, u8) = 0xff;
                time = 1.0f;
            }
            object->velocity_y = object->velocity_x = 0.0f;
            *(u16 *)&object->pad248[0] = *(u16 *)&object->pad244 = 0;
            object->velocity_z = (f32)((1.0 - time) * ((UAT(object->character_data->game_character, 0x58, f32) * 0.5)) +
                                       (f64)time * UAT(object->character_data->game_character, 0x58, f32));
            time = (f32)(1.0 - (1.0 + (f64)NuSinApprox(0x4000 - (i32)(time * -32768.0))) * 0.5);
            object->position.y = (1.0f - time) * UAT(go, 0x95c, f32) + time * hover;
            break;
        }
        default:
            UAT(go, 0x9c5, u8) = 0xff;
            break;
    }
    NuVecRotateX((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x, *(u16 *)&object->pad244);
    NuVecRotateY((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x, object->movement_angle);
}

struct ACTIONINFO_s {
    char *name; // 0x00
    u32 flags;  // 0x04
};

extern ACTIONINFO_s *g_unk00917eb8;
extern CHEAT_s g_unk00909ab4[];
extern i32 BonusArea;
i32 ReleaseHearts(void);
extern i32 g_unk00933cf0;
extern i32 g_unk00960578;

struct Slot00430f60 {
    u8 pad0[0x40];
    f32 f40;
    char active : 1;
    char sfx_played : 1;
    u8 pad45[0x48 - 0x45];
};

struct List00430f60 {
    u8 pad0[0x5150 - 0x0];
    i32 count;
    Slot00430f60 *items;
};

struct Src00430f60 {
    f32 m[12];
    f32 pos[3];
    f32 pad3c;
};

i32 List00430f60Add(List00430f60 *l, Src00430f60 *src);

// from lb1 batman/move_unk.cpp
extern "C" void TakeHitCode(GAMEOBJECT *object) {
    i32 active = 0;
    i32 mode = 0;
    i32 coins;
    i32 hearts;
    f32 timer;
    if (UAT(object, 0x9ba, i16) != -1) {
        if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), UAT(object, 0x9ba, i16) * 4, i32) == 0 ||
            AnimPlaying(&object->anim_packet, UAT(object, 0x9ba, i16), 1, 0) != 0) {
            active = 1;
        }
    }
    switch (UAT(object, 0x9c5, i8)) {
        case 0x5f:
            if (!active) {
                break;
            }
            timer = UAT(object, 0x980, f32) + FRAMETIME;
            UAT(object, 0x980, f32) = timer;
            if (timer >= UAT(object, 0x988, f32)) {
                mode = 2;
            } else if (timer > 0.5f) {
                if (UAT(object, 0x125c, f32) < 0.0f && UAT(object, 0x24d, u8) != 0) {
                    mode = 2;
                } else if (UAT(object, 0x151c, u8) != 0 && UAT(object, 0x14c8, f32) > (timer / UAT(object, 0x988, f32) * -0.8f) + 0.8f) {
                    mode = 2;
                }
            }
            if (mode != 0 && Arcade != 0 && (UAT(object, 0x9cb, i8) == 0 || UAT(object, 0x9cb, i8) == 1)) {
                Arcade_Kill(UAT(object, 0x9cb, i8), UAT(object, 0x24c, i8));
            }
            break;
        case 0x5a:
            if (!active) {
                break;
            }
            timer = UAT(object, 0x980, f32) - FRAMETIME;
            UAT(object, 0x980, f32) = timer;
            if (!(timer <= 0.0f)) {
                break;
            }
            switch (UAT(object, 0x9c3, u8)) {
                case 0:
                    UAT(object, 0x128c, u32) |= 0x20000;
                    if (g_unk00917eb8[UAT(object, 0x9ba, i16)].flags & 0x20) {
                        mode = 1;
                        break;
                    }
                    if (UAT(object, 0x9ba, i16) == 0x3d) {
                        UAT(object, 0x9c5, i8) = -1;
                        break;
                    }
                    if (UAT(object, 0x9ba, i16) == 0xa7) {
                        UAT(object, 0x9ba, i16) = 0xaa;
                    } else if (UAT(object, 0x9ba, i16) == 0xa8) {
                        UAT(object, 0x9ba, i16) = 0xab;
                    } else if (UAT(object, 0x9ba, i16) == 0xa9) {
                        UAT(object, 0x9ba, i16) = 0xac;
                    } else {
                        UAT(object, 0x9ba, i16) = UAT(object, 0x1598, i16);
                    }
                    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), UAT(object, 0x9ba, i16) * 4, i32) == 0) {
                        UAT(object, 0x9c5, i8) = -1;
                        break;
                    }
                    UAT(object, 0x9c3, u8) = 1;
                    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), UAT(object, 0x9ba, i16) * 4, i32) != 0 &&
                        (UAT(UAT(UAT(UAT(object, 0x50, char *), 8, char *), UAT(object, 0x9ba, i16) * 4, char *), 4, u8) & 2) == 0) {
                        UAT(object, 0x980, f32) = AnimDuration(UAT(object, 0x150c, i16), UAT(object, 0x9ba, i16), 0.0f, 0.0f, 1);
                    } else {
                        UAT(object, 0x980, f32) = UAT(object, 0x97c, f32);
                    }
                    break;
                case 1:
                    UAT(object, 0x9c5, i8) = -1;
                    break;
            }
            break;
        case 0x15:
            if (!active) {
                break;
            }
            timer = UAT(object, 0x980, f32) - FRAMETIME;
            UAT(object, 0x980, f32) = timer;
            if (timer <= 0.0f) {
                UAT(object, 0x9c5, i8) = -1;
            }
            break;
    }
    if (mode == 0) {
        return;
    }
    KillParts(object, -1, -1, 1, 0.0f, mode == 2, 0, 0.0f);
    KillGameObject(object, 2, 0);
    coins = 0;
    if (UAT(object, 0x24c, i8) != -1) {
        return;
    }
    if (BonusArea != 0) {
        coins = UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x17a, u16);
    } else if (Cheat_IsOn((i32)g_unk00909ab4) != 0) {
        coins = 350;
    }
    hearts = ReleaseHearts();
    if (coins > 0 || hearts != 0) {
        AddPickups(coins, hearts, 0, 0, &UAT(object, 0x80, nuvec_s), 0, 2.0f, -1, 1.0f, 2000000.0f, 0, BonusArea == 0 && coins < 2500,
                   BonusArea != 0);
    }
}

static void FUN_004bd7c0(GameObject_s *object, f32 amount) {
    if (object == 0) {
        return;
    }
    if (UAT(object, 0x137c, u32) & 0x1000 || (g_unk00933cf0 != -1 && UAT(object, 0x9c5, i8) == g_unk00933cf0)) {
        if (UAT(UAT(object, 0x1114, char *), 0x5a, u8) & 8) {
            UAT(object, 0x97c, f32) = UAT(object, 0x97c, f32) - amount * 4.0;
        } else {
            UAT(object, 0x97c, f32) = UAT(object, 0x97c, f32) - amount;
        }
        AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xca8, i32), &UAT(object, 0x80, nuvec_s), 0x39,
                                          FRAMETIME, 0, 0, 0);
        if (UAT(object, 0x97c, f32) < 2.0f) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xc94, i32), &UAT(object, 0x80, nuvec_s), 0x43,
                                              FRAMETIME, 0, 0, 0);
        }
        if (UAT(object, 0x97c, f32) < 0.0f) {
            if (UAT(object, 0x9c5, u8) == 0x1e) {
                UAT(object, 0x9c5, u8) = 0xff;
            }
            UAT(object, 0x137c, u32) &= ~0x1000;
        }
    }
}

i32 g_unk009187e0[3] = {2, 3, 4};
i32 g_unk009187ec = 0;
f32 g_unk009187f0 = 0.5f;
f32 g_unk009187f4 = 8.0f;
i16 id_R2Q5 = -1;
f32 GetHoverPosY(GAMEOBJECT *object);
void IsTurnRequested(GAMEOBJECT *object, u16 input_angle, i32 *turn, i32 finish_turn);
void TurnCode(GAMEOBJECT *object, i32 mode, GAMEPAD *pad);
void VehicleThrust(GAMEOBJECT *object);

static void VehicleLaunch(GAMEOBJECT *object) {
    f32 hover;
    f32 time;
    f64 speed;
    f32 blend;
    i32 phase;
    if (object->player.character_context != CHARACTER_CONTEXT_LAUNCH) {
        return;
    }
    if (DEATHSTARBATTLE_ADATA != NULL && WORLD->area == DEATHSTARBATTLE_ADATA) {
        hover = -1.5f;
    } else if (ANAKINSFLIGHT_ADATA != NULL && WORLD->area == ANAKINSFLIGHT_ADATA && object->ai_packet.locator != NULL) {
        hover = object->ai_packet.locator->position.y + VehicleLaunchHoverOffset;
    } else {
        hover = GetHoverPosY(object);
        if (hover == 2000000.0) {
            hover = 0.0f;
        }
    }
    object->movement_mode = 0;
    switch (object->player.context_phase) {
        case 0:
            if (object->position.y >= hover) {
                object->player.context_phase = 1;
            } else {
                object->pitch_angle = 0xc000;
                object->roll_angle = 0;
                object->velocity.x = object->velocity.y = 0.0f;
                object->velocity.z = (f32)(object->character_data->game_character->run_speed * 0.5);
                break;
            }
        case 1:
            object->pitch_angle = TurnRot(object->pitch_angle, 0, 0x10000, NULL);
            object->roll_angle = 0;
            object->velocity.x = object->velocity.y = 0.0f;
            object->velocity.z = (f32)(object->character_data->game_character->run_speed * 0.5);
            if (object->pitch_angle == 0) {
                object->player.context_phase = 2;
                object->player.launch_origin.y = object->position.y;
                object->player.context_timer = 0.0f;
            }
            break;
        case 2:
            object->player.context_timer += FRAMETIME;
            time = object->player.context_timer;
            if (time >= 1.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                time = 1.0f;
            }
            object->velocity.y = object->velocity.x = 0.0f;
            object->roll_angle = object->pitch_angle = 0;
            speed = object->character_data->game_character->run_speed * 0.5;
            speed *= 1.0 - time;
            speed += time * object->character_data->game_character->run_speed;
            object->velocity.z = (f32)speed;
            phase = ((i32)((f64)time * 32768.0 + 16384.0) >> 1) & 0x7fff;
            blend = (f32)(1.0 - (1.0 + (f64)NuTrigTable[phase]) * 0.5);
            object->position.y = (1.0f - blend) * object->player.launch_origin.y + blend * hover;
            break;
        default:
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            break;
    }
    NuVecRotateX(&object->velocity, &object->velocity, object->pitch_angle);
    NuVecRotateY(&object->velocity, &object->velocity, object->movement_angle);
}

void PlayerItems_Consume(struct JObj *object, u8 count);
extern AREA_DATA *PODSPRINT_ADATA;
extern AREA_DATA *BOUNTYHUNTERPURSUIT_ADATA;
AREA_DATA *GUNSHIP_ADATA = 0;
extern AREA_DATA *BATTLEOVERCORUSCANT_ADATA;
extern AREA_DATA *DEATHSTARBATTLE_ADATA;
extern AREA_DATA *ANAKINSFLIGHT_ADATA;
extern void (*VehicleSlowdownCallback)(GAMEOBJECT *);
i32 SetObjTarget(GAMEOBJECT *object, GAMEOBJECT *target);
i32 SetPartTarget(GAMEOBJECT *object, PART *target);
extern i32 *g_unk00acc2d8;
extern f32 g_unk009354c4;

static void BurnCode(GAMEOBJECT *object, f32 time) {
    if (object == NULL) {
        return;
    }
    if ((object->flags_ef8_word & 0x1000) == 0 && (g_unk00933cf0 == -1 || object->player.character_context != g_unk00933cf0)) {
        return;
    }
    if ((object->player.pad->runtime_flags & 8) != 0) {
        object->player.context_hover_target_y -= time * 4.0;
    } else {
        object->player.context_hover_target_y -= time;
    }
    AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[162].effect, &object->collision_position, 0x39, FRAMETIME, 0, 0,
                                      NULL);
    if (object->player.context_hover_target_y < 2.0f) {
        AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[161].effect, &object->collision_position, 0x43, FRAMETIME, 0, 0,
                                          NULL);
    }
    if (object->player.context_hover_target_y < 0.0f) {
        if (object->player.character_context == 0x1e) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        object->flags_ef8_word &= ~0x1000;
    }
}

struct Obj005dfb50;

// from lb1 legogame/move_unk.cpp
static u32 FUN_004bd910(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    JGameChar *data;
    if ((target->flags_1fc & 1) == 0 || (target->flags_1fc & 0x1000) == 0 || target->dead != 0 || target->b24d == 0 ||
        (owner != NULL && go == owner) || target->player_index != 0xff || (target->flags_140c & 0x20000000) != 0 ||
        CannotKill((GAMEOBJECT *)target) != 0 || target->character_model->model_data_b->anim104 == NULL) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x39 || context == 0x3c || context == 0x3b || context == 0x17 || context == 0x41 || context == 0xf || context == 0x68 ||
        context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c || (target->character_data->model_flags & 0x10) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_13c & 0x8000) != 0 || (((CInfoEntry *)CInfo)[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_144 & 0x800) == 0;
}

static i32 DeactivatedMindTrickFilter(GAMEOBJECT *target, GAMEOBJECT *owner) {
    i8 context;
    PLAYERCHARACTERCONFIG *data;
    if ((target->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (target->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        target->dead != 0 || target->ground_flags == 0 || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target) || target->character_model->model_data_b[0x41] == NULL) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_EATEN || context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_BEEN_TAKEN_OVER ||
        context == CHARACTER_CONTEXT_DEACTIVATED || context == CHARACTER_CONTEXT_ACTIVATE || context == CHARACTER_CONTEXT_TELEPORT ||
        context == 0x68 || context == CHARACTER_CONTEXT_ZIP_UP || context == CHARACTER_CONTEXT_GRAPPLE || context == 0x6b ||
        context == 0x6c || (target->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_090 & CHARACTER_RUNTIME_GHOST) != 0 || (CInfo[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_094 & CHARACTER_OPTION_IMMUNE_TO_FORCEPUSH) == 0;
}

u32 Unk_InlineUser_004bd910(GameObject_s *go, GameObject_s *owner) {
    return FUN_004bd910(go, owner);
}
struct Unk0042f410Obj;
i32 FUN_0042b090(Unk0042f410Obj *o);

// from lb1 legogame/move_unk.cpp
static i32 Unk_004bda50(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    u32 flags;
    if (!FUN_0042b090((Unk0042f410Obj *)target) || (owner != NULL && go == owner) || target->player_index != 0xff ||
        (target->flags_140c & 0x20000000) != 0 || CannotKill((GAMEOBJECT *)target) != 0) {
        return 0;
    }
    flags = target->character_data->game_character->flags_13c;
    if ((flags & 0x40) != 0) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x3c || context == 0xf || context == 0x68 || context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c) {
        return 0;
    }
    return (flags & 0x8000) == 0;
}

static i32 DeactivatedZapFilter(GAMEOBJECT *owner, GAMEOBJECT *target) {
    i8 context;
    u32 flags;
    if (!ZapTarget(target) || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target)) {
        return 0;
    }
    flags = target->character_data->game_character->flags_090;
    if ((flags & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_TELEPORT || context == 0x68 ||
        context == CHARACTER_CONTEXT_ZIP_UP || context == 0x46 || context == 0x6b || context == 0x6c) {
        return 0;
    }
    return (flags & CHARACTER_RUNTIME_GHOST) == 0;
}

i32 Unk_InlineUser_004bda50(GameObject_s *go, GameObject_s *owner) {
    return Unk_004bda50(go, owner);
}

void ReleaseEat(GAMEOBJECT *object) {
    GAMEOBJECT *eaten = object->player.force_target;
    if (eaten != NULL && (object->player.flags_e24 & APIOBJECT_GOT_VICTIM) != 0) {
        KillGameObject(eaten, KILL_REASON_KILLED, 0);
        object->player.force_target = NULL;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_EATEN || object->player.character_context == CHARACTER_CONTEXT_GRAB) {
        object->player.force_target = NULL;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
    }
    object->player.flags_e24 &= ~APIOBJECT_GOT_VICTIM;
}

extern i16 g_unk009087b8;

void GrabVictim(GameObject_s *victim, GameObject_s *object) {
    if (UAT(victim, 0x9c5, i8) == -1) {
        UAT(victim, 0x9c5, u8) = 0x38;
        if (UAT(object, 0x150c, i16) == g_unk009087b8 && UAT(object, 0x24c, i8) == -1) {
            UAT(victim, 0x9ba, i16) = 0x1f;
        } else {
            UAT(victim, 0x9ba, i16) = 0x64;
        }
        if (UAT(UAT(UAT(victim, 0x50, char *), 0xc, char *), UAT(victim, 0x9ba, i16) * 4, i32) != 0) {
            UAT(victim, 0x988, f32) = AnimDuration(UAT(victim, 0x150c, i16), UAT(victim, 0x9ba, i16), 0.0f, 0.0f, 1);
        } else {
            UAT(victim, 0x988, f32) = 2.0f;
        }
        UAT(victim, 0x128c, u32) &= ~2;
        UAT(victim, 0x980, f32) = 0.0f;
        UAT(victim, 0x9cc, u32) &= ~0x40;
        UAT(victim, 0x994, GameObject_s *) = object;
        UAT(victim, 0x998, i32) = 0;
        UAT(victim, 0x99c, i32) = 0;
        UAT(victim, 0x1180, i32) = 0;
    }
}

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern i32 g_unk00ac7454;
extern i32 g_unk00acc2cc;
void FUN_00595b80(GameObject_s *object);

// from lb1 legogame/move_unk.cpp
static void FUN_004bdc70(GameObject_s *go) {
    char *o = (char *)go;
    f32 previous;
    f32 time;
    char *target;
    i16 animation;
    if (*(u8 *)(o + 0x9c5) != 0x38) {
        return;
    }
    previous = *(f32 *)(o + 0x980);
    time = *(f32 *)(o + 0x980);
    time += FRAMETIME;
    *(f32 *)(o + 0x980) = time;
    if (*(f32 *)(o + 0x988) <= time || ((animation = *(i16 *)(o + 0x9ba)) != 0x1f && *(char **)(o + 0x994) == NULL)) {
        goto clear;
    }
    target = *(char **)(o + 0x994);
    if (target == NULL || (*(u8 *)(o + 0x9cc) & 0x40) != 0) {
        return;
    }
    if (((void **)*(char **)(*(char **)(o + 0x50) + 0xc))[animation] != NULL) {
        f32 *frame = AnimPlaying((ANIMPACKET *)(o + 8), animation, 1, 0);
        f32 start;
        f32 end;
        if (frame == NULL) {
            return;
        }
        start = AnimListFrame((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9ba), 1);
        if (!(start >= 1.0f)) {
            return;
        }
        if (!(*frame >= start)) {
            return;
        }
        end = AnimListFrame((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9ba), 2);
        if (!(end >= 1.0f)) {
            return;
        }
        if (!(*frame <= end)) {
            return;
        }
    } else {
        f32 halfway = (f32)(*(f32 *)(o + 0x988) * 0.5);
        if (!(previous < halfway)) {
            return;
        }
        if (!(halfway <= time)) {
            return;
        }
    }
    i32 joint = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x180);
    if (*(u8 *)(o + 0x258) != 0 && joint != -1 && *(void **)(*(char **)(o + 0x50) + 0x14 + joint * 4) != NULL &&
        NuVecDistSqr((nuvec_s *)(o + 0xbb0 + joint * 0x40), (nuvec_s *)(target + 0x80), NULL) > (f64)(0.7f * 0.7f)) {
        return;
    }
    if (*(i16 *)(target + 0x150c) == g_unk009087b8 && *(i16 *)(o + 0x9ba) == 0x1f) {
        *(u32 *)(o + 0x9cc) |= 0x40;
        if (*(u8 *)(target + 0x9c5) == 0x1c && *(char **)(target + 0x994) != NULL) {
            *(char **)(*(char **)(target + 0x994) + 0x994) = NULL;
        }
        Player_ClearContext((GAMEOBJECT *)target, 1);
        Player_ResetContexts((PLAYERPACKET *)target);
        *(u8 *)(target + 0x9c5) = 0x39;
        *(i16 *)(target + 0x9ba) = 5;
        *(char **)(target + 0x994) = target;
        *(i32 *)(target + 0x1180) = 0;
        FUN_00595b80((GameObject_s *)target);
        *(u32 *)(o + 0x128c) |= 2;
        return;
    }
    if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0xf0) & 0x8000) == 0) {
        *(u32 *)(o + 0x9cc) |= 0x40;
        GameAudio_PlaySfx(0x5b, (nuvec_s *)(target + 0x80), 0, 0);
        g_unk00acc2cc = 1;
        ObjHitObj((GAMEOBJECT *)go, (GAMEOBJECT *)target, 2, 0, 0, 1);
        u16 angle = (u16)NuAtan2D(*(f32 *)(target + 0x80) - *(f32 *)(o + 0x80), *(f32 *)(target + 0x88) - *(f32 *)(o + 0x88));
        nuvec_s direction;
        time = *(f32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x54);
        direction.x = NuSinApprox(angle);
        direction.z = NuCosApprox(angle);
        *(f32 *)(target + 0x68) = direction.x * time + *(f32 *)(target + 0x68);
        *(f32 *)(target + 0x70) = time * direction.z + *(f32 *)(target + 0x70);
    }
    return;
clear:
    *(u8 *)(o + 0x9c5) = 0xff;
}

extern i16 id_GAMORREANGUARD;
void FUN_00595b80(GAMEOBJECT *object);

// from lb1 legogame/move_unk.cpp
static void BeastHitCode(GAMEOBJECT *object) {
    f32 previous;
    f32 time;
    GAMEOBJECT *target;
    if (object->player.character_context != 0x38) {
        return;
    }
    previous = object->player.context_timer;
    time = object->player.context_timer + FRAMETIME;
    object->player.context_timer = time;
    if (object->player.context_duration <= time || (object->player.context_animation != 0x1f && object->player.force_target == NULL)) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    target = object->player.force_target;
    if (target == NULL || (object->player.context_variant_flags & 0x40) != 0) {
        return;
    }
    if (object->character_model->action_animations[object->player.context_animation] != NULL) {
        f32 *frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        f32 start;
        f32 end;
        if (frame == NULL) {
            return;
        }
        start = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 1);
        if (!(start >= 1.0f)) {
            return;
        }
        if (!(*frame >= start)) {
            return;
        }
        end = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 2);
        if (!(end >= 1.0f)) {
            return;
        }
        if (!(*frame <= end)) {
            return;
        }
    } else {
        f32 halfway = (f32)(object->player.context_duration * 0.5);
        if (!(previous < halfway)) {
            return;
        }
        if (!(halfway <= time)) {
            return;
        }
    }
    i32 joint = object->character_data->game_character->weapon_joints[0];
    if (*((u8 *)object + 0x258) != 0 && joint != -1 && object->character_model->points_of_interest[joint] != NULL &&
        NuVecDistSqr((NUVEC *)&object->player.locator_matrices[joint].m30, &target->collision_position, NULL) > (f64)(0.7f * 0.7f)) {
        return;
    }
    if (target->id == id_GAMORREANGUARD && object->player.context_animation == 0x1f) {
        object->player.context_variant_flags |= 0x40;
        if (target->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED && target->player.force_target != NULL) {
            target->player.force_target->player.force_target = NULL;
        }
        Player_ClearContext(target, 1);
        Player_ResetContexts((PLAYERPACKET *)target);
        target->player.character_context = 0x39;
        target->player.context_animation = 5;
        target->player.force_target = target;
        target->player.force_throw_target = NULL;
        FUN_00595b80(target);
        object->player.flags_e24 |= 2;
        return;
    }
    if ((target->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) == 0) {
        object->player.context_variant_flags |= 0x40;
        GameAudio_PlaySfx(0x5b, &target->collision_position, 0, 0);
        g_unk00acc2cc = 1;
        ObjHitObj(object, target, 2, 0, 0, 1);
        u16 angle = (u16)NuAtan2D(target->collision_position.x - object->collision_position.x,
                                  target->collision_position.z - object->collision_position.z);
        NUVEC direction;
        time = target->character_data->game_character->walk_speed;
        direction.x = NuSinApprox(angle);
        direction.z = NuCosApprox(angle);
        target->velocity.x = direction.x * time + target->velocity.x;
        target->velocity.z = time * direction.z + target->velocity.z;
    }
}

// from lb1 legogame/move_unk.cpp
static void BeastCrushCode(GAMEOBJECT *object) {
    f32 *frame;
    f32 event;
    if (object->player.character_context != 0x3f) {
        return;
    }
    object->player.context_timer -= FRAMETIME;
    if (object->player.context_timer <= 0.0f) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        if ((object->player.context_variant_flags & 0x40) != 0) {
            return;
        }
    } else {
        frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        event = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0);
        if (!(event >= 1.0f && *frame >= event)) {
            return;
        }
    }
    if (object->player.force_target != NULL) {
        KillGameObject(object->player.force_target, 2, 0);
    }
    object->player.flags_e24 &= ~2;
    object->player.context_variant_flags |= 0x40;
}

struct Unk4bfe50Cls {
    char pad0[0x138];
    i32 f138;
};

struct Unk4bfe50Mid {
    char pad0[0xc];
    Unk4bfe50Cls *p0c;
};

struct Unk4bfe50Obj {
    u8 pad0[0x50 - 0x0];
    Unk4bfe50Mid *p50;
    u8 pad54[0x980 - 0x54];
    f32 f980;
    u8 pad984[0x994 - 0x984];
    void *f994;
    u8 pad998[0x9ba - 0x998];
    i16 s9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 b9c5;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 f9cc;
    u8 pad9d0[0x128c - 0x9d0];
    u32 f128c;
    u8 pad1290[0x150c - 0x1290];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

// from lb1 legogame/move_unk.cpp
void EatVictim(GameObject_s *o_) {
    Unk4bfe50Obj *o = (Unk4bfe50Obj *)o_;
    o->b9c5 = 0xff;
    if (o->f994 && (o->f128c & 2)) {
        o->s9ba = 0x4e;
        if (o->p50->p0c->f138) {
            o->b9c5 = 0x3f;
            o->f980 = AnimDuration(o->s150c, 0x4e, 0.0f, 0.0f, 1);
            o->f9cc &= ~0x40;
        }
    }
}

extern i32 g_unk00acc978;
extern i32 g_unk009c4678;
extern i32 g_unk009c4608;
extern i32 g_unk0091813c;
extern i32 g_unk00935584;
extern f32 g_unk009c460c;
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_);
i32 FUN_0060bd60(GameObject_s *obj, GameObject_s *target, i32 flags);
u32 FUN_0060bc20(i32 idx, u32 mask);

// from lb1 batman/move_unk.cpp
extern "C" GAMEOBJECT *ObjOpponent(GAMEOBJECT *object, f32 range, f32 extra_radius, i32 allow_untargeted, i32 mode, i32 player_filter) {
    f32 range_squared = range * range;
    if (g_unk00acc978 != 0) {
        return NULL;
    }
    i32 ignore_ai = g_unk009c4678;
    g_unk009c4678 = 0;
    u16 heading;
    if (object->player.pad->input_magnitude > 0.0f) {
        heading = GamePad_InputAngle(object, object->player.pad);
    } else {
        heading = object->movement_facing_angle;
    }
    nuvec_s forward;
    NuVecRotateY(&forward, &v001, heading);
    f32 nearest_distance = 1.0e8f;
    g_unk009c4608 = 0;
    GAMEOBJECT *nearest = NULL;
    i32 nearest_flag = 0;
    GAMEOBJECT *target = (GAMEOBJECT *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
        if (g_unk0091813c != 0 && !object->player_controlled && object->ai_packet.opponent != NULL &&
            UAT(object->ai_packet.opponent, 0, GAMEOBJECT *) != NULL) {
            i = HIGHGAMEOBJECT;
            target = UAT(object->ai_packet.opponent, 0, GAMEOBJECT *);
        }
        if (target == object || (target->flags_1fc_word & 1) == 0 || (target->flags_1fc_word & 0x1000) == 0 || target->dead != 0 ||
            object->collision_max.y < target->collision_min.y) {
            continue;
        }
        switch (player_filter) {
            case 2:
                if (target->player_index == -1) {
                    continue;
                }
                break;
            case 1:
                if (target->player_index != -1) {
                    continue;
                }
                break;
        }
        i8 context = target->player.character_context;
        if (context == 0x17) {
            if (target->current_hp == 0 || (target->character_data->game_character->flags_090 & 0x40) != 0) {
                continue;
            }
        }
        if ((((CInfoEntry *)CInfo)[context].flags & 0x8000) != 0 || context == 0x3b || context == 0x39 || context == 0x3c) {
            continue;
        }
        if (target->player.character_context == 0 &&
            (target->player.action_movement_state == 4 || target->player.action_movement_state == 3)) {
            continue;
        }
        if (context == 0xe || context == 0xd || context == 0x47 || context == 0x35 || context == 0x46 || context == 0x6b ||
            context == 0x6c) {
            continue;
        }
        if ((target->character_data->game_character->flags_090 & 0x8000) != 0 ||
            (object->player.takeover_source != NULL && target == object->player.takeover_source) || context == 0x72 ||
            SpecialMove_VictimIgnoreAttacks((GameObject_s *)target) != 0) {
            continue;
        }
        if ((object->flags_1f8 & 0x10000) == 0 && (target->flags_1f8 & 0x10000) == 0 && !object->player_controlled &&
            ((object->flags_1f8 ^ target->flags_1f8) & 5) == 0) {
            continue;
        }
        if (mode != 0) {
            if (target->player.character_context == 0x5f || target->player.character_context == 0x60) {
                continue;
            }
            if (target->player.character_context == 0x5a && !object->player_controlled) {
                continue;
            }
            if (target->player.character_context == 0x17 && target->max_hitpoints == 0) {
                continue;
            }
            if (object->player_index != -1) {
                if (!object->player_controlled && target->player_index != -1) {
                    continue;
                }
                if (target->player_index != -1) {
                    if (((object->flags_1f8 ^ target->flags_1f8) & 1) == 0 &&
                        (object->ai_packet.opponent != NULL || target->ai_packet.opponent != NULL)) {
                        continue;
                    }
                    if (g_unk00935584 == 0 && (object->flags_ef4 & 0x1000) == 0 && (target->flags_ef4 & 0x1000) != 0 &&
                        object->id != g_unk009087b8) {
                        i32 move = FUN_0060bd60((GameObject_s *)object, (GameObject_s *)target, 0);
                        if (move == -1 || FUN_0060bc20(move, 1) == 0) {
                            continue;
                        }
                    }
                } else if (UAT(target, 0x12c4, f32) == 0.0f && (WORLD->current_level->flags & 0x1000000) == 0 &&
                           (target->flags_1f8 & 0x10005) == 0) {
                    continue;
                }
            }
            if ((target->character_data->model_flags & 0x2000) != 0) {
                continue;
            }
            if ((target->character_data->game_character->flags_090 & 0x40) != 0 && !target->player_controlled) {
                continue;
            }
        }
        if (!(allow_untargeted != 0 && (ignore_ai != 0 || object->ai_packet.opponent == NULL || mode != 0)) &&
            (target->flags_1f8 & 1) == 0) {
            continue;
        }
        nuvec_s delta;
        f32 distance = NuVecDistSqr(&target->position, &object->position, &delta);
        if (!(distance < range_squared)) {
            continue;
        }
        i32 behind;
        if (mode == 1 && object->player.combo_stage > 0) {
            behind = 0;
        } else {
            behind = forward.x * delta.x + forward.z * delta.z < 0.0;
            if (behind && (mode != 1 || (object->character_model->model_data_b[0x94] == NULL &&
                                         (UAT(object->character_data->game_character, 0xfc, u32) & 0x200000) == 0))) {
                continue;
            }
        }
        if (extra_radius > 0.0f) {
            f32 radius = target->bounds_radius + object->bounds_radius + extra_radius;
            f32 radius_squared = radius * radius;
            if (distance >= radius_squared) {
                continue;
            }
        }
        i32 flag = 0;
        if (target->player.character_context == 0x5a && target->player.context_phase == 0) {
            flag = 1;
        }
        if (nearest != NULL) {
            if (nearest_flag == 0 && flag) {
                continue;
            }
            if ((nearest_flag == 0 || flag) && !(distance < nearest_distance)) {
                continue;
            }
        }
        nearest_distance = distance;
        nearest = target;
        nearest_flag = flag;
        g_unk009c4608 = behind;
    }
    g_unk009c460c = nearest_distance;
    return nearest;
}

extern i32 g_unk00935584;
extern f32 g_unk009c45fc;
extern nuvec_s g_unk009334bc;
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);

// from lb1 batman/move_unk.cpp
JObj *FUN_004be840(JObj *object, f32 range, i32 arc) {
    f32 range2 = range * range;
    nuvec_s forward;
    nuvec_s delta;
    f32 nearest_distance;
    JObj *nearest;
    JObj *target;
    i32 i;
    if (UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f) {
        NuVecRotateY(&forward, &v001, GamePad_InputAngle((GameObject_s *)object, UAT(object, 0x1114, struct GAMEPAD_s *)));
    }
    nearest_distance = 1.0e8f;
    nearest = NULL;
    target = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, target = (JObj *)((char *)target + 0x15b0)) {
        if (target == object || (UAT(target, 0x1fc, u32) & 1) == 0 || (UAT(target, 0x1fc, u32) & 0x1000) == 0 ||
            UAT(target, 0x257, u8) != 0 || (UAT(target, 0x1f8, u8) & 1) != 0 || UAT(target, 0x9c5, i8) == 0x3b ||
            UAT(target, 0x9c5, i8) == 0x39 || UAT(target, 0x9c5, i8) == 0x3c ||
            (UAT(UAT(UAT(target, 0x54, char *), 0x24, char *), 0xf0, u32) & 0x8000) != 0 ||
            (CInfo[UAT(target, 0x9c5, i8)].flags & 0x8000) != 0 ||
            (UAT(object, 0x1140, JObj *) != NULL && target == UAT(object, 0x1140, JObj *))) {
            continue;
        }
        if (g_unk00935584 == 0 && (UAT(object, 0x1378, u32) & 0x1000) == 0 && (UAT(target, 0x1378, u32) & 0x1000) != 0 &&
            UAT(object, 0x150c, i16) != g_unk009087b8) {
            continue;
        }
        range = NuVecDistSqr(&UAT(target, 0x5c, nuvec_s), &UAT(object, 0x5c, nuvec_s), &delta);
        if (range < range2 && !(UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f && forward.x * delta.x + forward.z * delta.z < 0.0f)) {
            if (arc != 0) {
                u16 angle = NuAtan2D(UAT(target, 0x5c, nuvec_s).x - UAT(object, 0x5c, nuvec_s).x,
                                     UAT(target, 0x5c, nuvec_s).z - UAT(object, 0x5c, nuvec_s).z);
                i32 difference = RotDiff(UAT(object, 0x5a, u16), angle);
                if (difference < -arc || difference > arc) {
                    continue;
                }
            }
            if (range < nearest_distance) {
                nearest = target;
                nearest_distance = range;
            }
        }
    }
    g_unk009c45fc = nearest_distance;
    return nearest;
}

extern i32 g_unk00acc978;
extern f32 g_unk009c460c;
extern f32 g_unk00ac9384;
JObj *FUN_004be840(JObj *object, f32 range, i32 arc);

// from lb1 legogame/move_unk.cpp
static i32 FUN_004beb20(JObj *object, f32 range, i32 update_heading, i32 mode) {
    i32 searched = 0;
    i32 result = 0;
    object->force_target = NULL;
    object->blowup_target = 0;
    object->b9b0 = 0;
    if ((object->flags_1fc & 0x80) != 0 && mode == 0 && object->pad->input_magnitude > 0.0f) {
        object->force_target = (JObj *)ObjOpponent((GAMEOBJECT *)object, range, 0.0f, 0, 0, 1);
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
            object->force_target = (JObj *)ObjOpponent((GAMEOBJECT *)object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
        if (object->force_target == NULL) {
            object->blowup_target = (u32)GizmoBlowUpOpponent((GAMEOBJECT *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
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
            object->force_target = (JObj *)ObjOpponent((GAMEOBJECT *)object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
    } else if ((object->flags_140c & 0x100) != 0 || object->use_action == 5) {
        object->blowup_target = (u32)GizmoBlowUpOpponent((GAMEOBJECT *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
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

extern i32 g_unk009cb0d4;
extern i32 g_9cb06c;
extern i32 g_unk00942e54;
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_);
extern i32 DAT_00965618;
i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type);
u32 FUN_0062f2e0(i32 idx, u32 mask);
extern i32 g_unk00965610;
void PlayerItems_Consume(struct JObj *object, u8 amount);

// from lb1 legogame/move_unk.cpp
static void FUN_004bee00(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
        return;
    }
    if ((object->character_data->model_flags & 0x2000) != 0) {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 1, 0);
    } else {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 2, 0);
    }
    object->b1328 = (u8)bolt_id;
    object->b131a = (u8)flags;
    object->flags_140c |= 0x2000;
    if (bolt != NULL) {
        object->b1329 = ((u8 *)bolt)[0xf2];
    }
    if (object->character_data->game_character->flags_148 & 0x10) {
        SetWeaponIn((gameobject_s *)object);
    }
    PlayerItems_Consume(object, 1);
}

static void ShootThisFrame(GAMEOBJECT *object, BOLT *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && (i8)object->player_slot != -1) {
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
        NewBuzzFrames(object->player.pad->bound_pad, 1, 0);
    } else {
        NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
    }
    object->player.quick_shoot_bolt_id = (i8)bolt_id;
    object->player.quick_shoot_flags = (u8)flags;
    object->portal_flags |= APIOBJECT_MADE_NOISE;
    if (bolt != NULL) {
        *((u8 *)object + 0x12a5) = *((u8 *)bolt + 0xf2);
    }
    if ((*(u32 *)object->character_data->game_character->flags_098 & 0x10) != 0) {
        SetWeaponIn(object);
    }
    PlayerItems_Consume((JObj *)object, 1);
}

i16 DefinedLocators_FindIX(char *name);

void Unk_InlineUser_004bee00(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    FUN_004bee00(object, bolt, bolt_id, flags);
}

void FUN_004beed0(GameObject_s *object, u8 mode) {
    UAT(object, 0x9c5, u8) = 0x5d;
    UAT(object, 0x9c3, u8) = mode;
    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), 0x2c8, i32) != 0) {
        UAT(object, 0x9ba, i16) = 0xb2;
    } else {
        UAT(object, 0x9ba, i16) = UAT(object, 0x1598, i16);
    }
    UAT(object, 0x97c, f32) = 1e9f;
    UAT(object, 0x9c4, u8) = DefinedLocators_FindIX("right_backpack");
    if (UAT(object, 0x9c4, u8) != -1) {
        UAT(object, 0x9c4, u8) = UAT(UAT(object, 0x54, char *), 0x24, char *)[UAT(object, 0x9c4, u8) + 0x1b2];
    }
    UAT(object, 0x988, f32) = 1.0f;
    UAT(object, 0x9c3, u8) = 1;
    UAT(object, 0x9bc, i16) = StartupGameFlag0 != 0 ? 0x12d : 0x12b;
}

extern "C" f32 FRAMETIME;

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
    char pad25a[0x9c3 - 0x25a];
    u8 b9c3; // 0x9c3
    char pad9c4;
    u8 b9c5; // 0x9c5
    char pad9c6[0xbb0 - 0x9c6];
    Unk4befc0Slot slot_bb0[1]; // 0xbb0
};

struct MovePart;

struct Unk4c0de0Add {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity;               // 0x08
    void *owner;                     // 0x0c
    void *recipient;                 // 0x10
    f32 radius;                      // 0x14
    f32 radius2;                     // 0x18
    f32 gravity;                     // 0x1c
    u32 pad20;                       // 0x20
    void *special;                   // 0x24
    i32 id;                          // 0x28
    u32 flags;                       // 0x2c
    u32 pad30;                       // 0x30
    PART_MOVE move_fn;               // 0x34
    void (*deflect_fn)(char *part);  // 0x38
    void (*impact_fn)(PART *part);   // 0x3c
    PART_ACTION collision_fn;        // 0x40
    void (*kill_fn)(MovePart *part); // 0x44
    u32 pad48;                       // 0x48
    void (*update_fn)(PART *part);   // 0x4c
    void (*stop_fn)(PART *part);     // 0x50
    u32 pad54;                       // 0x54
    i32 (*draw_fn)(PART *part);      // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;       // 0x9c
    u32 hostility_group; // 0xa0
    u32 pada4[(0xb4 - 0xa4) / 4];
    f32 fade_time; // 0xb4
    u32 padb8;     // 0xb8
    u32 fbc;       // 0xbc
    u32 padc0[(0xd4 - 0xc0) / 4];
    u8 fd4; // 0xd4
    u8 padd5;
    u16 padd6;
};

struct Unk4befc0Part {
    char pad0[0x12c];
    u32 f12c;
    char pad130[0x228 - 0x130];
    u32 f228;
};

struct Unk4befc0World {
    char pad0[0x2ad0];
    LEVEL_OBJECT_RUNTIME *lev_objs;
};

Unk4befc0Part *AddPart(Unk4c0de0Add *part);
u32 ObjHitObj_Flags(void *obj);
extern i32 StartupGameFlag0;

// from lb1 legogame/move_unk.cpp
void SetBallooningHeight(GameObject_s *p, f32 v) {
    if (p->character_context == 0x5d) {
        p->f97c = v;
    }
}

// from lb1 legogame/move_unk.cpp
void LetGoOfBalloon(GAMEOBJECT *object) {
    Unk4befc0Obj *o = (Unk4befc0Obj *)object;
    if (o->b9c5 != 0x5d) {
        return;
    }
    if (StartupGameFlag0 != 0) {
        o->b9c3 = 2;
        return;
    }
    o->b9c5 = 0xff;
    if (((Unk4befc0World *)WORLD)->lev_objs[299].active == 0) {
        return;
    }
    i32 k = UAT(o->character_data->game_character, 0x190, i8);
    if (k == -1) {
        return;
    }
    if (o->p50->slots[k] == 0) {
        return;
    }
    nuvec_s vc[2];
    Unk4c0de0Add p;
    numtx_s m;
    NuMtxSetTranslation(&m, &o->slot_bb0[k].pos);
    vc[0].x = 0.0f;
    vc[0].y = 0.0f;
    vc[0].z = 0.2f;
    NuVecMtxRotate(&vc[0], &vc[0], &m);
    p = (*(Unk4c0de0Add *)&Default_ADDPART);
    p.matrix = &m;
    p.velocity = &vc[0];
    NuSpecialGetRadius(&((Unk4befc0World *)WORLD)->lev_objs[299].special, &vc[1], &p.radius);
    p.radius2 = p.radius;
    p.id = 299;
    p.special = &((Unk4befc0World *)WORLD)->lev_objs[299];
    p.time_step = FRAMETIME;
    p.flags = 0x8000200;
    p.gravity = 0.5f;
    p.owner = o;
    p.hostility_group = o->b259;
    p.collision_fn = PartCollide_3D;
    Unk4befc0Part *part = AddPart(&p);
    if (part != NULL) {
        part->f228 = ObjHitObj_Flags(o);
    }
}

void FUN_004bf1b0(GameObject_s *object) {
    LetGoOfBalloon((GAMEOBJECT *)object);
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

i32 Glide_Start(GAMEOBJECT *object) {
    if (LEGOCONTEXT_GLIDE != -1) {
        object->player.context_timer = 0.0f;
        object->player.character_context = CHARACTER_CONTEXT_GLIDE;
        object->player.context_duration = 0.4f;
        object->player.context_animation = ACTION_GLIDE;
        object->player.context_phase = 0;
        object->player.grapple = NULL;
        return 1;
    }
    return 0;
}

i32 FUN_005b6a20(char *obj, f32 a);
void FUN_005b60f0(void *object);
extern f32 g_unk0093408c;
extern u32 g_unk00933128;

i32 FUN_005b6a20(char *obj, f32 a);
void FUN_005b60f0(void *object);
extern f32 g_unk0093408c;
extern u32 g_unk00933128;

void FUN_004bf280(GAMEOBJECT *object) {
    GAMEOBJECT *self = object;
    if (object->player.character_context == 0x4f) {
        if (object->ground_flags == 0 && object->floor_height != 2.0e6 &&
            object->collision_min.y - object->floor_height > object->bounds_half_height &&
            (object->player.pad->buttons_held & g_unk0093312c) != 0 && object->character_model->model_data_b[0x21] != NULL &&
            Cheat_IsOn((i32)&g_unk009099e8[51]) && FUN_005b6a20((char *)object, g_unk0093408c)) {
            ResetAnimPacket(&object->anim_packet, -1);
            ResetMiniAnimPacket(&object->player.mini_anim_packet, -1);
            return;
        }
        object->player.flags_e24 |= 0x4000;
        if (object->character_model->model_data_b[object->player.context_animation] != NULL &&
            AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        self->player.context_timer += FRAMETIME;
        if (self->ground_flags != 0) {
            object->player.character_context = -1;
            return;
        }
        if ((object->player.pad->buttons_held & g_unk00933128) != 0) {
            if (object->player.context_duration < 0.1f) {
                object->player.context_duration = 0.1f;
            }
        } else {
            object->player.context_duration -= FRAMETIME;
            if (object->player.context_duration <= 0.0f) {
                FUN_005b60f0(object);
            }
        }
        return;
    }
    i32 glide = (object->character_data->game_character->flags_094 >> 8) & 1;
    if ((object->character_data->model_flags & 0x40) == 0 &&
        (glide != 0 || (object->player.suit != NULL && (object->player.suit->flags & 2) != 0)) &&
        (object->player.pad->buttons_pressed & g_unk00933128) != 0 && object->ground_flags == 0 &&
        (glide != 0 || AnimPlaying(&object->anim_packet, 5, 1, 0) != NULL) &&
        (object->player.character_context == -1 || object->player.character_context == 0x11 ||
         (object->player.character_context == 0 &&
          ((glide != 0 && object->player.context_timer > 0.0f) || (object->player.jump_flags & 1) != 0)))) {
        Glide_Start(object);
    }
}

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_004bf520(GAMEOBJECT *object) {
    f32 speed;
    if (object->character_model->model_data_b[object->player.context_animation] != NULL) {
        speed = AnimSpeedZ((CHARACTERMODEL_s *)object->character_model, object->player.context_animation);
    } else {
        speed = object->character_data->game_character->run_speed;
    }
    void *grapple = object->player.grapple;
    if (grapple != NULL) {
        speed *= 0.25f;
    }
    object->target_velocity.x = NuSinApprox(object->movement_facing_angle) * speed;
    object->target_velocity.z = NuSinApprox(object->movement_facing_angle + 0x4000) * speed;
    if (grapple == NULL) {
        if (object->player_controlled) {
            object->target_velocity.y = -0.5f;
        } else {
            object->target_velocity.y = -0.375f;
        }
        if (object->player.context_timer < 0.5f) {
            object->target_velocity.y *= object->player.context_timer * 2.0f;
        }
    }
    return 1;
}

static void JetPackUp(GAMEOBJECT *object) {
    object->player.jump_variant_state = 1;
    PlayJumpSfx(object, 0);
    object->velocity.y = object->character_data->game_character->jump_speed;
    if (object->character_data->game_character->hover_fall_mode == 2 && object->player.character_context != CHARACTER_CONTEXT_WEAPON_OUT) {
        FastWeaponOut(object, 1);
    }
    object->player.jump_variant_timer = 0.0f;
}

// from lb1 legogame/move_unk.cpp
void StartJetPackFall(GameObject_s *go, i32 fall) {
    JObj *object = (JObj *)go;
    object->context_animation = object->jump_anim;
    object->context_timer = 0.0f;
    object->context_flags &= 0xffed5fff;
    object->f978 = 0.0f;
    object->b131c = 0;
    object->character_context = 0;
    object->b9df = 0;
    object->b9e0 = 2;
    object->p11b8 = 0;
    if (fall == 0 && object->character_model->model_data_b->anim124 != 0) {
        object->context_flags &= 0xfffeffff;
        object->velocity_y = object->character_data->game_character->jump_speed;
        object->context_animation = 0x49;
        PlayJumpSfx((gameobject_s *)object, 0);
    } else {
        object->character_context = 0xff;
    }
    if (((u8 *)object->character_data->game_character)[0x1a0] == 2) {
        PlayJumpSfx((gameobject_s *)object, 1);
    }
}

void JetPackCode(GAMEOBJECT *object, i32 jump_pressed, i32 fall, i32 unused) {
    i8 context = object->player.character_context;
    if (context == CHARACTER_CONTEXT_LAND_JUMP_2 || context == CHARACTER_CONTEXT_LAND_SPECIAL ||
        (object->character_data->game_character->hover_fall_mode == 2 && context == CHARACTER_CONTEXT_LAND_JUMP)) {
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        return;
    }
    if (context == CHARACTER_CONTEXT_JUMP) {
        if (object->ground_flags == 0) {
            return;
        }
        object->player.context_timer = 0.0f;
        if (object->player.context_animation == ACTION_HOVERDOWN && object->character_model->model_data_b[0x4a] != NULL) {
            object->player.context_animation = ACTION_LAND4;
            object->player.context_timer = AnimDuration(object->id, 0x4a, 0.0f, 0.0f, 1);
            if (object->player.context_timer > 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_LAND_SPECIAL;
            }
        } else {
            object->player.context_animation = ACTION_LAND2;
            object->player.context_timer = AnimDuration(object->id, 0x0a, 0.0f, 0.0f, 1);
            if (object->player.context_timer > 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_LAND_JUMP_2;
            }
        }
        if (object->player.context_timer > 0.0f) {
            ResetAnimPacket(&object->anim_packet, -1);
        } else {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        PlayLandSfx(object, 0, 0);
        return;
    }
    if (object->player.jump_variant_state == 1) {
        if ((jump_pressed != 0 || fall != 0) && context == CHARACTER_CONTEXT_NONE) {
            StartJetPackFall(object, fall);
        }
        return;
    }
    if (context == CHARACTER_CONTEXT_HOVER_UP) {
        if (AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        object->player.context_timer -= FRAMETIME;
        if (!(object->player.context_timer <= 0.0f)) {
            return;
        }
        JetPackUp(object);
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    if (jump_pressed == 0 || (object->ground_flags == 0 && !(object->player.ground_contact_grace_timer > 0.0f)) ||
        ObjLandReady(object) == 0) {
        return;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_WEAPON_IN) {
        FastWeaponIn(object, 0);
    } else if (object->player.character_context == CHARACTER_CONTEXT_WEAPON_OUT) {
        FastWeaponOut(object, 0);
    }
    object->player.context_animation = ACTION_HOVERUP;
    object->player.context_timer = AnimDuration(object->id, 0x48, 0.0f, 0.0f, 1);
    if (object->player.context_timer <= 0.0f) {
        JetPackUp(object);
    } else {
        object->player.character_context = CHARACTER_CONTEXT_HOVER_UP;
    }
    object->player.fall_hover_height = 2000000.0f;
}

extern "C" void ComboRotateCode(GAMEOBJECT *object, i32 action_held) {
    f32 fraction;

    if (object->player.character_context != CHARACTER_CONTEXT_COMBO_ROTATE) {
        return;
    }
    object->player.context_timer += FRAMETIME;
    if (object->player.context_timer >= object->player.context_timer) {
        if (action_held != 0) {
            StartHold(object);
        } else {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        fraction = 1.0f;
    } else {
        fraction = object->player.context_timer / object->player.context_duration;
    }
    if (object->player.takeover_turn_direction == 1) {
        object->movement_angle = object->player.takeover_start_angle - (i16)(fraction * -32768.0);
    } else {
        object->movement_angle = object->player.takeover_start_angle - (i16)(fraction * 32768.0);
    }
    object->facing_angle = object->movement_facing_angle = object->movement_angle;
}

extern "C" {
    BLADE BladeTab[4] = {{143, 268, 1, 59, 64, {255, 31}},
                         {145, 266, 2, 60, 65, {30, 191, 15}},
                         {147, 270, 3, 61, 66, {0, 191, 255}},
                         {149, 272, 4, 62, 67, {200, 0, 255}}};
}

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
    u32 lightning_col[2] = {0xff808040, 0xff808040};
}
f32 g_unk009187d4 = 10.0f;
f32 g_unk009187d8 = 0.1f;
struct BoltObj_s;

// from lb1 legogame/move_unk.cpp
static JBolt *BlockFindBolt(JObj *object) {
    void **animations = (void **)object->character_model->model_data_b;
    if (animations[0x1a] != NULL || animations[0x1b] != NULL || animations[0x1c] != NULL) {
        return (JBolt *)FindIncomingBolt((GAMEOBJECT *)object, 0, 0);
    }
    return NULL;
}

extern i16 g_unk009087b0;
extern i16 g_unk009087ac;

JBolt *Unk_InlineUser_004bfc40(JObj *object) {
    return BlockFindBolt(object);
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

JObj *Unk_InlineUser_004bfc80(JObj *object) {
    return BlockFindSpecialAttack(object);
}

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
            } else {
                o->block_attacker = o->incoming_melee;
                o->blocked_part = NULL;
                o->context_timer = 0.1f;
                o->blocked_attack_stage = o->incoming_melee->combo_stage + 1;
            }
        }
        return 1;
    }
    o->character_context = 0xff;
    return 0;
}

// from lb1 legogame/move_unk.cpp
u32 ObjBlocking(GameObject_s *object) {
    GameObject_s *o = (GameObject_s *)object;
    u64 f = ((CInfoEntry *)CInfo)[o->character_context].flags;
    if ((f & 0x4000000) != 0 || ((f & 0x8000000) != 0 && (o->context_variant_flags & 0x40000)) ||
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
// from lb1 batman/move_unk.cpp
static void FUN_004c0120(GAMEOBJECT *object, i32 pressed, i32 held, i32 jump_pressed, i32 allow_start) {
    GAMEOBJECT *attacker;
    if ((object->player.flags_e20 & 0x40000) != 0 && object->player.weapon_draw_state == 0) {
        BOLT *bolt;
        GAMEOBJECT *melee;
        bolt = (BOLT *)BlockFindBolt((JObj *)object);
        object->player.incoming_bolt = bolt;
        melee = (GAMEOBJECT *)BlockFindSpecialAttack((JObj *)object);
        object->player.incoming_melee = melee;
        object->player.incoming_special = (GAMEOBJECT *)BlockFindAttack((JObj *)object);
        if (bolt == NULL && melee == NULL) {
            object->player.incoming_part = (PART *)((Unk4bfdf0 *)object)->run();
        }
        if ((object->player.flags_e20 & 0x100000) == 0 &&
            (object->player.incoming_bolt != NULL || object->player.incoming_melee != NULL || object->player.incoming_part != NULL) &&
            object->player.character_context == -1) {
            object->player.flags_e20 |= 0x100000;
        }
    }
    if (object->player.character_context == 0xc) {
        attacker = object->player.block_attacker;
        if (attacker != NULL && jump_pressed != 0 && object->character_model->action_animations[0x12] != NULL) {
            FUN_004beb20((JObj *)object, 1.0f, 0, 1);
            FUN_004bfe80((GameObject_s *)object, 0);
            return;
        }
        if (object->player.block_latch == 0) {
            if (attacker != NULL && object->player.blocked_attack_stage != 0) {
                if ((attacker->flags_1fc_word & 0x1000) != 0 && attacker->dead == 0) {
                    if ((object->player.flags_e20 & 0x40000000) != 0) {
                        if (attacker->player.character_context == 0x26 &&
                            attacker->player.context_animation == (i16)object->player.blocked_attack_stage) {
                            if (attacker->id == g_unk009087b8 && attacker->player.context_animation == 0x56 &&
                                (attacker->player.context_variant_flags & 0x40) != 0) {
                                object->player.blocked_attack_stage = 0;
                            }
                            return;
                        }
                    } else {
                        if (attacker->player.character_context == 5 &&
                            attacker->player.combo_stage + 1 <= object->player.blocked_attack_stage) {
                            return;
                        }
                        object->player.blocked_attack_stage = 0;
                        return;
                    }
                }
                object->player.blocked_attack_stage = 0;
                return;
            }
            object->player.context_timer -= FRAMETIME;
            if (object->player.context_timer <= 0.0f) {
                object->player.block_latch = 1;
                object->player.context_timer = 0.2f;
            }
            return;
        }
        if (object->id == g_unk009087b8 && (object->flags_1fc & 0x80) == 0) {
            object->player.context_timer -= FRAMETIME;
            if (object->player.context_timer <= 0.0f) {
                object->player.character_context = -1;
                object->player.block_cooldown = 1.5f;
            }
            return;
        }
        if (pressed != 0 && (object->player.incoming_bolt != NULL || object->player.incoming_melee != NULL ||
                             object->player.incoming_special != NULL || object->player.incoming_part != NULL)) {
            if (FUN_004bff80((JObj *)object)) {
                return;
            }
        }
        if (held != 0 && object->player.incoming_bolt != NULL) {
            object->player.context_timer = 0.2f;
            return;
        }
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            if (held != 0) {
                attacker = object->player.block_attacker;
                if (attacker == NULL || attacker->id != g_unk009087b8 || attacker->player.character_context != 0x26 ||
                    attacker->player.context_animation != 0x56 || (attacker->player.context_variant_flags & 0x40) == 0) {
                    StartHold(object);
                    return;
                }
            }
            object->player.character_context = -1;
        }
        return;
    }
    if (object->player.block_cooldown > 0.0f) {
        object->player.block_cooldown -= FRAMETIME;
        return;
    }
    if (allow_start != 0 && pressed != 0 && object->ground_flags != 0 &&
        (((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x20) == 0 && (object->combat_flags & 8) != 0 &&
        (object->player.incoming_bolt != NULL || object->player.incoming_melee != NULL || object->player.incoming_special != NULL ||
         object->player.incoming_part != NULL)) {
        FUN_004bff80((JObj *)object);
    }
}

extern "C" i32 StartupGameFlag1;
extern i16 g_unk00908a78;
i32 FUN_00413190(GameObject_s *object, i32 fallback);
GAMEOBJECT *FUN_005b14d0(GAMEOBJECT *object, NUVEC *origin, NUVEC *direction, f32 range, f32 range_squared, i32 a, i32 mode, i32 b,
                         i32 bolt_id, f32 c, i32 d, i32 e);
GIZMOBLOWUP *FUN_005c3ba0(GAMEOBJECT *object, NUVEC *origin, NUVEC *direction, f32 range, f32 range_squared, i32 mode, i32 a, i32 bolt_id,
                          i32 b);
struct Unk004cb560Obj;
struct Unk004cb560Src;
i32 FUN_004cb560(Unk004cb560Obj *object, Unk004cb560Src *source);
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames);
i32 FUN_005b6630(struct GameObject_s *obj_, i32 action);
static u8 disorientAxis = 7;

struct Unk_GameObject54_24 {
    u8 pad0[0x50 - 0x0];
    f32 f50; // 0x50
    f32 f54;
    f32 f58;
    u8 pad5c[0x228 - 0x5c];
};

struct Unk_GameObject54 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

struct Unk_GameObject50_0c {
    u8 pad0[0x2cc - 0x0];
};

struct Unk_GameObject50 {
    u8 pad0[0xc - 0x0];
    Unk_GameObject50_0c *p0c; // 0xc
    u8 pad10[0x18 - 0x10];
};

struct Unk4cfe00Info {
    char pad0[0x28];
    f32 f28;
    char pad2c[0x5a - 0x2c];
    u8 b5a;
};

static f32 JumpAnimHoldTime = 0.1f;
i32 Unk005cfd70(char *obj);

struct Unk4cfbb0Sub {
    char pad0[0x14];
    i32 f14;
};

struct Unk4cfbb0Res {
    char pad0[0xc];
    Unk4cfbb0Sub *p;
};

struct BeastView {
    u8 gap0[0x42 - 0x0];
    i16 anim;
    u8 pad44[0x50 - 0x44];
    u8 *p50;
    u8 *p54;
    u8 pad58[0x1114 - 0x58];
    u8 *p1114;
    u8 pad1118[0x159c - 0x1118];
    u16 a159c;
    u16 a159e;
};

static __inline i32 Beast_HasAnim(i32 *table, i16 anim) {
    if (table[anim] != 0) {
        return 1;
    }
    return 0;
}

void FUN_0043a0b0(struct GameObject_s *object, i32 a, f32 b);
extern i16 tSELFDESTRUCT;

struct Unk4cd9a0Area {
    u8 pad0[0x7c];
    u8 flags; // 0x7c, bit 0: vehicle area
};

struct Unk4cd9a0Ent {
    u8 gap0[0x1e0 - 0x0];
    i32 f12c;
    u8 pad1e4[0xa3c - 0x1e4];
    i32 fa3c;
};

struct Unk4cd9a0Sys {
    char pad0[8];
    Unk4cd9a0Ent *ent;
};

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance);

struct Unk_GameObject112c {
    nupad_s *pad; // 0x0
    u8 pad4[0x5c - 0x4];
};

i32 UseFallAnim(GameObject_s *obj);
void FUN_0041b9f0(GameObject_s *obj);

struct MvAnim004cab90 {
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

void Unk_004cab90(MvAnim004cab90 *o);
void FUN_0041e930(GameObject_s *obj);
void Animate_BEAST(GameObject_s *obj);
extern i32 (*g_unk00ac94c4)(char *, i32);
extern i32 (*g_unk00939a14)(void *);
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);
extern i16 id_YODA_GHOST;
static f32 GunshipHoverHeight = 2.0f;
static f32 g_unk009181a0 = 1.25f;
static f32 GunshipHoverOffset = 0.8f;

static void ShieldCode(GAMEOBJECT *object) {
    f32 target = 0.0f;
    f32 previous;
    i32 animation;
    if (object->player.shield_hitpoints > 0) {
        if (object->id == id_ZAMSSPEEDER && WORLD->area != NULL && WORLD->area == BOUNTYHUNTERPURSUIT_ADATA) {
            target = VehicleShieldTarget;
        } else {
            animation = CurrentAnim(&object->anim_packet);
            if ((object->ground_flags != 0 || object->player.ground_contact_grace_timer > 0.0f) && animation != ACTION_NONE &&
                animation != ACTION_RUN && animation != ACTION_OPEN && animation != ACTION_FALL && animation != ACTION_SLIDE &&
                object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED &&
                object->player.character_context != CHARACTER_CONTEXT_FLATTEN) {
                target = 1.0f;
            }
        }
    }
    previous = object->player.shield_scale;
    object->player.shield_scale = SeekLinearF(object->player.shield_scale, target, FRAMETIME * 5.0);
    if ((previous == 0.0f && object->player.shield_scale > 0.0f) || (previous == 1.0f && object->player.shield_scale < 1.0f)) {
        PlaySfx("DDekaShOn", &object->collision_position);
    }
}

CHARACTER_CONTEXT_INFO *CInfo = &PCContextInfoTable[1];
extern CHARACTER_CONTEXT_INFO PCContextInfoTable[117];
extern i32 getvehiclehoverheight_hothbattlehack;
extern f32 VehicleLaunchHoverOffset;
extern i32 ForcePush_SuperMindTrick;
extern i32 VehicleGunshipAngleBPlayer2;
f32 FUN_004b85e0(GameObject_s *obj, f32 *out);
extern i32 g_unk009c4654;
#define OF5(T, off) (*(T *)(object + (off)))
void FUN_005b5f40(char *o, i32 type, i32 sfx);
i32 FUN_005d5510(GameObject_s *object);

// from lb1 legogame/move_unk.cpp
static void StartDodge(GAMEOBJECT *object) {
    i32 previous_animation = object->player.context_animation;
    BOLT *bolt = object->player.incoming_bolt;
    NUVEC perpendicular = bolt->direction;
    f32 side;
    f32 duration;
    NuVecRotateY(&perpendicular, &perpendicular, 0x4000);
    if ((object->player.flags_e20 & 0x2000) != 0) {
        object->player.context_animation = object->player.alternate_animation == 0x26 ? 0x4f : 0x26;
    } else {
        side = (object->collision_position.x - bolt->position.x) * perpendicular.x +
               (object->collision_position.z - bolt->position.z) * perpendicular.z;
        if (side < 0.0f) {
            object->player.context_animation = 0x4f;
        } else {
            object->player.context_animation = 0x26;
        }
    }
    object->player.alternate_animation = object->player.context_animation;
    if (object->character_model->action_animations[object->player.context_animation] != 0) {
        duration = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 0);
        object->player.context_timer = duration;
        if (duration > 0.0f) {
            object->player.character_context = 0x25;
            object->player.blowup_target = 0;
            *(void **)object->player.unknown_00d4 = NULL;
            object->player.landing_followup = 0;
            ResetAnimPacket(&object->anim_packet, -1);
            if (object->player.context_animation == 0x58 && object->player.pad->input_magnitude > 0.0f) {
                object->player.force_target = 0;
            } else {
                object->player.force_target = bolt->owner;
                if (FaceOpponent(object, 0)) {
                    object->movement_angle = object->movement_facing_angle;
                    object->facing_angle = object->movement_facing_angle;
                }
            }
        }
    }
    if (object->player.character_context != 0x25) {
        object->player.context_animation = previous_animation;
    }
}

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

struct CONTEXTOPPONENT_s {
    GameObject_s *object;  // 0x00
    GIZMOBLOWUP_s *blowup; // 0x04
    i32 pad8[2];
};

// The part of the player state which a new punch sets up at once.
struct PunchMove {
    NUVEC external_force;          // 0x00
    NUVEC launch_origin;           // 0x0c
    NUVEC context_position_offset; // 0x18
    f32 context_animation_timer;   // 0x24
    f32 f28;
    i32 i2c;
    f32 hover_target_y;        // 0x30
    f32 timer;                 // 0x34
    f32 last_countdown_second; // 0x38
    f32 duration;              // 0x3c
    f32 airborne_action_timer; // 0x40
    f32 jump_start_height;     // 0x44
    CONTEXTOPPONENT_s target;  // 0x48
    i32 i58;
    void *grapple;            // 0x5c
    i32 panel_use_request;    // 0x60
    void *panel_request_data; // 0x64
    u16 saved_pitch;          // 0x68
    u16 takeover_start_angle; // 0x6a
    u16 saved_roll;           // 0x6c
    i16 animation;            // 0x6e
    i16 queued;               // 0x70
    u8 branch;                // 0x72
    u8 turn_direction;        // 0x73
    u8 input_latched;         // 0x74
    u8 landing_followup;      // 0x75
    u8 stage;                 // 0x76
    u8 phase;                 // 0x77
    u8 b78;                   // 0x78
    i8 character_context;     // 0x79
    u8 context_variant;       // 0x7a
    i8 special_move;          // 0x7b
    u8 kind;                  // 0x7c
    u8 jump_sequence;         // 0x7d
    i8 whip_action;           // 0x7e
    i8 hit_variant;           // 0x7f
    u32 combo : 1;            // 0x80:0
    u32 : 5;
    u32 hit_done : 1; // 0x80:6
    u32 behind : 1;   // 0x80:7
    u32 : 2;
    u32 special : 1; // 0x80:10
    u32 : 20;
    u32 frame_passed : 1; // 0x80:31
};

struct Unk1288Bits {
    u32 : 31;
    u32 weapon_was_out : 1;
};

struct RailAnimState_004c08f0 {
    i16 animation;           // 0x0
    i16 previous_animation;  // 0x2
    i16 requested_animation; // 0x4
    char pad6[0x24 - 0x6];
};

struct RailCreature_004c08f0 {
    char pad0[0x36];
    RailAnimState_004c08f0 packets[2]; // 0x36
    char pad7e[0xa6c - 0x7e];
    i32 key_a6c; // 0xa6c
    f32 side;    // 0xa70
    char pada74[0xa80 - 0xa74];
    u32 flags; // 0xa80
};

struct RAILSYS_004c08f0 {
    RailCreature_004c08f0 *creatures; // 0x0
    char pad4[2];
    i16 count; // 0x6
};

struct Unk5e7900Obj;
i32 Unk_AnimState(Unk5e7900Obj *object);
extern i16 id_captaintarpals;
struct Unk5c9e20Obj;
struct Unk5e7600Ent;
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode, i32 gizmo_first, CONTEXTOPPONENT_s *ctx);
nuvec_s *FUN_005de5e0(GameObject_s *attacker, GameObject_s *target, f32 unused, f32 gap);
i32 FUN_005deb40(Unk5c9e20Obj *obj, i32 unused, Unk5e7600Ent *ents, i32 n, i16 *out, i32 max);
i32 CollectMatching(Unk5c9e20Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask, i16 *out, i32 max);
i32 PickRandomExcluding_005c9e80(i16 *list, i32 count, i32 exclude);
u32 FUN_0060bc20(i32 idx, u32 mask);
i32 FUN_0060bb20(i32 idx);
i32 FUN_0060bd60(GameObject_s *obj, GameObject_s *target, i32 flags);
void SpecialMove_Start(GameObject_s *obj, GameObject_s *target, i32 idx);
i32 FUN_005e68c0(GameObject_s *obj);
void SetFlicker(GameObject_s *object, f32 duration);
void FUN_00595c80(GameObject_s *obj);
extern "C" void StartHold(GAMEOBJECT *object);
void SetWeaponIn(GameObject_s *object);
void SetWeaponOut(GameObject_s *object);
extern f32 g_unk0093557c;
extern f32 g_unk00935580;
extern i32 g_unk00933cb0;
extern i32 g_unk009b5598;
extern i32 g_unk009c4608;
extern i32 g_unk00ac9380;
extern i32 g_unk00acc2ec;

// from lb1 batman/move_unk.cpp
void FUN_004c08f0(GAMEOBJECT *o, i32 pressed, i32 held, i32 require_target, i32 suppress_combo, f32 cooldown) {
    GAMEOBJECT *object = o;
    i32 on_rails = (UAT(object->character_data->game_character, 0xfc, u32) >> 21) & 1;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    f32 punch_gap;
    f32 punch_charge_gap;
    f32 opponent_range = g_unk00935580;
    FUN_004c0850((GameObject_s *)object, &punch_gap, &punch_charge_gap);
    if (require_target != 0) {
        require_target = StartupGameFlag1 != 0 && object->use_action != 5 ? 2 : 1;
    }
    if (object->attack_override == 7) {
        return;
    }
    if (object->use_action == 5) {
        pressed = 1;
    }
    i32 switched = 0;
    CONTEXTOPPONENT_s opponent;
    i16 list[64];
    f32 duration;
    if (object->player_controlled && object->player.character_context == 0x26 && object->player.action_movement_state == 0 &&
        (object->player.context_flags & 0x40) != 0 &&
        (object->player.context_animation == 0x56 || object->player.context_animation == 0x124) &&
        (object->player.pad->input_magnitude > 0.0f || pressed != 0) && Unk_AnimState((Unk5e7900Obj *)object)) {
        object->player.character_context = -1;
        switched = 1;
    }

    if (object->player.character_context == 0x26) {
        if (object->player.special_move != -1 && object->player.force_target == NULL) {
            if ((object->player.flags_e20 & 0x80000000) != 0) {
                FastWeaponOut(object, 1);
            }
            object->player.character_context = -1;
            if (cooldown != 0.0f) {
                object->player.quick_shoot_timer = cooldown;
            }
            return;
        }
        f32 *frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if (object->player.combo_input_latched == 0 && pressed != 0) {
            if (!object->player_controlled) {
                object->player.combo_input_latched = qrand() / 0x8000 + 1;
            } else if ((object->player.context_flags & 0x40) == 0 && !(object->player.context_timer <= object->player.context_duration)) {
                object->player.combo_input_latched = 1;
            } else {
                object->player.combo_input_latched = 2;
            }
        }
        f32 end_frame;
        if ((object->player.context_variant_flags & 0x80000000) == 0) {
            end_frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 3);
            if (end_frame >= 1.0f && *frame >= end_frame) {
                object->player.context_variant_flags |= 0x80000000;
            }
        }
        if (object->player.action_movement_state == 1 && object->player.combo_input_latched != 0 &&
            (end_frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 3)) >= 1.0f &&
            *frame >= end_frame) {
            object->player.context_timer = 0.0f;
        } else if (object->player.combo_input_latched != 0 && object->player.context_timer <= object->player.context_duration) {
            object->player.context_timer = 0.0f;
        } else {
            object->player.context_timer -= FRAMETIME;
        }
        if (object->player.special_move != -1) {
            object->player.external_force = object->collision_position;
            object->player.takeover_start_angle = object->movement_facing_angle;
        }
        if (object->player.context_timer <= 0.0f) {
            object->player.character_context = -1;
            if (object->player.special_move != -1) {
                if (FUN_0060bc20(object->player.special_move, 8)) {
                    if (object->player.force_target != NULL) {
                        SetFlicker((GameObject_s *)object->player.force_target, 0.4f);
                        if (object->player.force_target->player_controlled) {
                            TakeHitRumble(object, 0.7f);
                        }
                    }
                    HitRumble(object);
                }
            } else {
                if ((object->player.context_flags & 0x40) == 0) {
                    FUN_005de5e0((GameObject_s *)object, (GameObject_s *)object->player.force_target, punch_gap, punch_charge_gap);
                }
                if (suppress_combo == 0 && (object->player.context_flags & 0x80) == 0 && object->player.combo_stage < 2 &&
                    object->player.combo_input_latched != 0 && object->attack_override != 6) {
                    SelectOpponent((GameObject_s *)object, opponent_range, punch_charge_gap, 1, 0, &opponent);
                    if (require_target == 0 || opponent.object != NULL || opponent.blowup != NULL) {
                        i32 reset = 1;
                        object->player.combo_stage++;
                        if (object->player.action_movement_state == 1) {
                            i32 count = FUN_005deb40((Unk5c9e20Obj *)object->character_model, object->player.context_animation,
                                                     (Unk5e7600Ent *)g_unk00917eb8, 0x1ef, list, 0x40);
                            if (count > 0) {
                                object->player.context_animation =
                                    PickRandomExcluding_005c9e80(list, count, object->player.context_animation);
                                object->player.combo_stage = 1;
                                if (object->player.context_phase < 0xff) {
                                    object->player.context_phase++;
                                }
                                if (object->anim_packet.blending == 0) {
                                    reset = 0;
                                }
                            } else {
                                object->player.character_context = -1;
                            }
                        } else if ((object->player.context_flags & 1) != 0) {
                            i32 alternates[4];
                            alternates[1] = -1;
                            alternates[2] = -1;
                            alternates[3] = -1;
                            if (object->player.combo_stage == 1) {
                                if (object->player.combo_input_latched == 2) {
                                    object->player.combo_branch = 2;
                                    alternates[0] = 1;
                                } else {
                                    object->player.combo_branch = 1;
                                    alternates[0] = 2;
                                }
                            } else {
                                if (object->player.combo_branch == 2) {
                                    object->player.combo_branch = (object->player.combo_input_latched == 2) + 5;
                                } else {
                                    object->player.combo_branch = (object->player.combo_input_latched == 2) + 3;
                                }
                                alternates[0] = 6;
                                alternates[1] = 5;
                                alternates[2] = 4;
                                // Filler: both branches are the same and are merged; the two tests of object give the compiler two more
                                // uses there, which keep the constant 1 above out of a register. What the original had here is not known.
                                if ((i32)object == 1 || (i32)object == 2) {
                                    alternates[3] = 3;
                                } else {
                                    alternates[3] = 3;
                                }
                            }
                            object->player.context_animation = object->player.queued_context_animation + object->player.combo_branch;
                            if (object->character_model->model_data_b[object->player.context_animation] == NULL) {
                                for (i32 i = 0; i < 4 && alternates[0] != -1; ++i) {
                                    i32 animation = object->player.queued_context_animation + alternates[i];
                                    if (object->character_model->model_data_b[animation] != NULL) {
                                        object->player.context_animation = animation;
                                        break;
                                    }
                                }
                            }
                        } else if (object->player.combo_stage == 1) {
                            object->player.context_animation = object->player.context_animation == 0x122 ? 0x123 : 0x55;
                        } else {
                            object->player.context_animation = object->player.context_animation == 0x123 ? 0x124 : 0x56;
                        }
                        if (object->character_model->model_data_b[object->player.context_animation] != NULL) {
                            duration = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 0);
                            if ((object->flags_ef8_word & 0x8000) != 0) {
                                duration = 1.0f / g_unk0093557c * duration;
                            }
                            if (duration > 0.0f) {
                                object->player.context_timer = duration;
                                object->player.character_context = 0x26;
                                object->player.force_target = (GAMEOBJECT *)opponent.object;
                                object->player.blowup_target = (GIZMOBLOWUP *)opponent.blowup;
                                UAT(object, 0x99c, i32) = opponent.pad8[0];
                                if ((object->player.context_variant_flags & 1) != 0 && object->player.combo_stage < 2) {
                                    object->player.context_duration = 0.2f;
                                } else {
                                    object->player.context_duration = 0.0f;
                                }
                                object->player.context_variant_flags &= ~0x40;
                                object->player.context_timer += object->player.context_duration;
                                object->player.combo_input_latched = 0;
                                if (reset != 0) {
                                    ResetAnimPacket(&object->anim_packet, -1);
                                }
                                if ((object->character_data->game_character->flags_098[0] & 0x80) == 0) {
                                    FUN_00595c80((GameObject_s *)object);
                                }
                                if (object->player.force_target == NULL && object->player.blowup_target == NULL) {
                                    object->movement_facing_angle = GamePad_InputAngle(object, object->player.pad);
                                }
                            }
                        }
                    }
                } else if (held != 0 || object->attack_override == 6) {
                    if (object->id == g_unk009087b8 || object->id == id_captaintarpals) {
                        StartHold(object);
                    }
                }
            }
            if (g_unk009b5598 == 0 && object->player.character_context == -1) {
                if ((object->player.flags_e20 & 0x80000000) != 0) {
                    FastWeaponOut(object, 1);
                }
                if (cooldown != 0.0f) {
                    object->player.quick_shoot_timer = cooldown;
                }
            }
        } else if ((object->player.context_flags & 0x40) == 0) {
            f32 hit_frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0);
            if (hit_frame > 0.0f && *frame >= hit_frame) {
                FUN_005de5e0((GameObject_s *)object, (GameObject_s *)object->player.force_target, punch_gap, punch_charge_gap);
            }
        }
        return;
    }

    if (cooldown != 0.0f && object->player.quick_shoot_timer > 0.0f) {
        object->player.quick_shoot_timer -= FRAMETIME;
        return;
    }
    if (object->ground_flags == 0 && !on_rails) {
        return;
    }
    if (object->player.character_context != -1 &&
        !(object->player_controlled && g_unk00933cb0 != -1 && object->player.character_context == g_unk00933cb0 &&
          FUN_005e68c0((GameObject_s *)object)) &&
        !NetCharMatches((NetCharView *)object, 0x26)) {
        return;
    }
    if (g_unk00acc2ec != 0 && require_target == 0 && (object->character_data->game_character->flags_090 & 0x20000000) != 0) {
        if (!((object->player_controlled && (object->player.flags_e24 & 0x100) != 0) || (!object->player_controlled && pressed != 0))) {
            return;
        }
    } else if (pressed == 0) {
        return;
    }

    i32 toggle_style = 0;
    i32 previous_style = -1;
    SelectOpponent((GameObject_s *)object, opponent_range, punch_charge_gap, 1, object->use_action == 5, &opponent);
    if (g_unk00933cb0 != -1 && object->player.character_context == g_unk00933cb0) {
        if (opponent.object == NULL && opponent.blowup == NULL && opponent.pad8[0] == 0 && opponent.pad8[1] == 0) {
            return;
        }
        if (opponent.object == (GameObject_s *)object->player.force_target || opponent.blowup == object->player.grapple) {
            return;
        }
    }
    if (opponent.object == NULL && !object->player_controlled && object->attack_override == 0 && object->use_action != 5) {
        return;
    }
    PunchMove move = *(PunchMove *)&object->player.external_force;
    i32 special_move;
    if (opponent.object != NULL && object->player_controlled && ((GAMEOBJECT *)opponent.object)->player.character_context != 0x30 &&
        (special_move = FUN_0060bd60((GameObject_s *)object, opponent.object, 0)) != -1) {
        move.special_move = special_move;
        move.special = 1;
        move.animation = FUN_0060bb20(move.special_move);
        move.stage = 2;
        move.kind = 0;
        move.behind = 0;
    } else if (opponent.blowup != NULL && (UAT(opponent.blowup, 0x11f, u8) & 0x10) != 0) {
        move.special_move = -1;
        move.animation = 3;
    } else {
        i32 count = CollectMatching((Unk5c9e20Obj *)object->character_model, (Unk5e7600Ent *)g_unk00917eb8, 0x1ef, 0x10, list, 0x40);
        if (count > 0) {
            move.special_move = -1;
            move.animation = PickRandomExcluding_005c9e80(list, count, -1);
            move.stage = 0;
            move.kind = 1;
            move.phase = 1;
            move.b78 = 0;
            move.behind = 0;
        } else if (on_rails) {
            RAILSYS_004c08f0 *rails = (RAILSYS_004c08f0 *)world->has_level_specific_data;
            i32 rail = Rail_GetRailId((List006326a0 *)rails, (Big004bafe0 *)object);
            if (rail < 0 || rail >= rails->count) {
                return;
            }
            if (object->player.pad->input_angle > 0x9555 && object->player.pad->input_angle < 0xeaaa) {
                if (!(rails->creatures[rail].side < -0.01f)) {
                    return;
                }
                move.special_move = -1;
                move.animation = 0x191;
                move.behind = g_unk009c4608;
                move.stage = 2;
                move.kind = 0;
            } else if (object->player.pad->input_angle > 0x1555 && object->player.pad->input_angle < 0x6aaa) {
                if (!(rails->creatures[rail].side > 0.01f)) {
                    return;
                }
                move.special_move = -1;
                move.animation = 0x192;
                move.behind = g_unk009c4608;
                move.stage = 2;
                move.kind = 0;
            } else {
                return;
            }
        } else if (opponent.object != NULL && g_unk009c4608 != 0) {
            move.special_move = -1;
            move.animation = 0x94;
            move.behind = 1;
            move.stage = 0;
            move.kind = 0;
        } else if (opponent.blowup != NULL && g_unk00ac9380 != 0) {
            move.special_move = -1;
            move.animation = 0x94;
            move.behind = 1;
            move.stage = 0;
            move.kind = 0;
        } else {
            move.special_move = -1;
            if (object->attack_override != 0) {
                switch (object->attack_override) {
                    case 1:
                        move.animation = 0x51;
                        move.behind = 0;
                        move.stage = 2;
                        move.kind = 0;
                        break;
                    case 2:
                        move.animation = 0x55;
                        move.behind = 0;
                        move.stage = 2;
                        move.kind = 0;
                        break;
                    case 3:
                        move.animation = 0x56;
                        move.behind = 0;
                        move.stage = 2;
                        move.kind = 0;
                        break;
                    case 4:
                        move.animation = 0x94;
                        move.behind = 1;
                        move.stage = 0;
                        move.kind = 0;
                        break;
                    case 5:
                        move.animation = 0x64;
                        move.kind = 0;
                        break;
                    case 6:
                        StartHold(object);
                        return;
                    case 7:
                        return;
                    default:
                        move.kind = 0;
                        move.animation = 0x51;
                        move.behind = 0;
                        move.stage = 0;
                        break;
                }
            } else {
                move.animation = 0x51;
                move.kind = 0;
                move.behind = 0;
                move.stage = 0;
                toggle_style = 1;
                previous_style = (i8)object->player.combo_style;
            }
        }
    }

    // Filler: both branches are the same and are merged; the read of require_target is what keeps it in memory. The
    // original test isn't known.
    if (require_target != 0) {
        move.combo = 0;
    } else {
        move.combo = 0;
    }
    if (g_unk009b5598 != 0 && (move.animation == 0x51 || move.animation == 0x122) && move.stage == 0) {
        CHARACTER_MODEL_LAYERS *model = object->character_model;
        i32 has_first = model->model_data_b[0x2e] != NULL;
        i32 has_second = model->model_data_b[0x35] != NULL;
        if (has_first && has_second) {
            object->player.combo_style = object->player.combo_style == 0;
        } else if (has_first) {
            object->player.combo_style = 0;
        } else if (has_second) {
            object->player.combo_style = 1;
        } else {
            object->player.combo_style = -1;
        }
        if ((i8)object->player.combo_style != -1) {
            i32 selected = object->player.combo_style != 0 ? 0x35 : 0x2e;
            if (model->model_data_b[selected] != NULL) {
                move.queued = selected;
                move.branch = 0;
                move.combo = 1;
                move.animation = selected;
                goto selected_animation;
            }
        }
    }
    if (toggle_style != 0) {
        object->player.combo_style = previous_style == 0;
        if (object->player.combo_style == 1 && object->character_model->model_data_b[0x122] != NULL) {
            move.animation = 0x122;
        }
    }
selected_animation:
    if (require_target == 2 && opponent.object == NULL && opponent.blowup != NULL) {
        return;
    }
    if (object->character_model->model_data_b[move.animation] == NULL) {
        return;
    }
    if (require_target != 0 && opponent.object == NULL && opponent.blowup == NULL) {
        return;
    }

    duration = AnimDuration(object->id, move.animation, 0.0f, 0.0f, 0);
    if ((object->flags_ef8_word & 0x8000) != 0) {
        duration = 1.0f / g_unk0093557c * duration;
    }
    if (duration > 0.0f) {
        *(PunchMove *)&object->player.external_force = move;
        object->player.context_timer = duration;
        *(CONTEXTOPPONENT_s *)&object->player.force_target = opponent;
        object->player.character_context = 0x26;
        object->player.context_variant_flags &= ~0x40;
        object->player.context_variant_flags &= ~0x80000000;
        object->player.combo_input_latched = 0;
        f32 extra = (object->player.context_variant_flags & 1) != 0 ? 0.2f : 0.0f;
        object->player.context_duration = extra;
        if ((object->player.context_variant_flags & 0x80) == 0) {
            object->player.context_timer = duration + extra;
        }
        if (switched == 0 || (UAT(object->character_data->game_character, 0xfc, u32) & 0x80000000) != 0) {
            ResetAnimPacket(&object->anim_packet, -1);
        }
        if ((object->character_data->game_character->flags_098[0] & 0x80) == 0) {
            FUN_00595c80((GameObject_s *)object);
        }
        if ((object->character_data->game_character->flags_090 & 0x20) != 0) {
            object->player.flags_e20 |= 0x80000000;
            SetWeaponOut((GameObject_s *)object);
        } else {
            UAT(object, 0x1288, Unk1288Bits).weapon_was_out =
                (object->player.flags_e20 & 0x40000) != 0 || object->player.weapon_draw_state == 1;
            SetWeaponIn((GameObject_s *)object);
        }
        if (object->player.force_target != NULL && object->player.special_move != -1) {
            SpecialMove_Start((GameObject_s *)object, (GameObject_s *)object->player.force_target, object->player.special_move);
        }
    }
}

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
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i16 g_unk009087b4;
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
        if (UAT(object, 0x150c, i16) == g_unk0090889c && !(UAT(object, 0x24c, i8) != -1 && Cheat_IsOn((i32)&g_unk00909b20)) &&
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
                        AddGameDebris(UAT(WORLD, 0x138, APIDEBRISSYS *), type, &pos[j]);
                    }
                }
            }
        }
    }
}

struct SoundOwnerInfo {
    u8 unk_00[0xe8];
    i16 sfx; // 0xe8
};

extern i32 g_unk00935184;
extern i16 g_unk00908910;
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
extern i16 id_theemperor;
extern i32 g_unk009c467c;
extern f32 g_unk009c462c;
extern i16 g_unk009087b8;
extern i32 g_unk00935584;
extern "C" void AddStreakPoints(NUVEC *points, f32 duration, u32 colour, void **handle, i32 mode, GAMEOBJECT *owner);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 part, i32 alert);
struct bolt_s;
i32 GizmoBlowUp_Hit(GameObject_s *owner, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt,
                    i32 hit_type, u8 *hit);
PART_s *HitParts(GameObject_s *excluded_owner, NUVEC *points, i32 point_count, f32 radius, NUVEC *minimum, NUVEC *maximum, u32 flags);

// from lb1 batman/move_unk.cpp
static void FUN_004c21a0(GAMEOBJECT *object, i32 blade, i32 effect) {
    i32 joints[2];
    i32 streak_blade;
    PLAYERCHARACTERCONFIG *data;
    i32 joint_a;
    i32 joint_b;
    nuvec_s points[3];
    nuvec_s difference;
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s direction;
    f32 length;
    f32 extent;
    GAMEOBJECT *nearest;
    i32 nearest_point;
    f32 nearest_distance;
    i32 i;
    if (object->player.weapon_scale < 1.0f) {
        return;
    }
    if ((object->player.character_context == 0 &&
         (object->player.action_movement_state == 2 || object->player.action_movement_state == 4)) ||
        object->player.character_context == 4 || object->player.character_context == 0x10 ||
        (object->player.character_context == 0xd && object->id != id_theemperor) || object->player.character_context == 0xe ||
        (object->player.character_context == 0x1f && object->player.context_phase == 1) ||
        (object->player_controlled && Cheat_PowerUpActive(object->player_index))) {
        object->player.sabre_flags |= 2;
    }
    if (object->id == g_unk009087ac) {
        object->player.sabre_flags &= ~3;
    }
    if (object->player.sabre_flags == 0) {
        return;
    }
    if (!GetBladeJoints((JObj *)object, joints, blade, &streak_blade)) {
        if (g_unk00935184 == 0) {
            return;
        }
        joint_a = 0;
        joint_b = 1;
    } else {
        joint_b = joints[1];
        joint_a = joints[0];
    }
    object->player.blade_states[blade] = -1;
    nuvec_s *source = (nuvec_s *)&object->player.locator_matrices[joint_a].m30;
    points[0] = *source;
    source = (nuvec_s *)&object->player.locator_matrices[joint_b].m30;
    points[1] = *source;
    if (g_unk009c467c != 0 && (object->player.sabre_flags & 2) != 0) {
        BLADE *info;
        u32 packed;
        if (object->player_index != -1 && Cheat_IsOn((CHEAT_s *)&g_unk00909b20)) {
            object->player.blade_states[blade] = 0;
        } else if (object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object)) {
            object->player.blade_states[blade] = 3;
        } else if (object->id == g_unk0090889c && (blade == 0 || blade == 3)) {
            object->player.blade_states[blade] = 2;
        } else if (AnakinGreenSabre(object) || (object->id == g_unk00908910 && (object->flags_ef0 & 0x800) != 0)) {
            object->player.blade_states[blade] = 1;
        } else {
            object->player.blade_states[blade] = GCDataList[object->id].blade_colour;
        }
        info = &BladeTab[object->player.blade_states[blade]];
        packed = 0xff000000u | info->colour[0] | (info->colour[1] << 8) | (info->colour[2] << 16);
        if (object->model_draw_result != 0) {
            AddStreakPoints(points, 0.25f, packed, &object->player.sabre_streaks[streak_blade][0], 0, object);
            if (object->reflection_enabled != 0 && object->reflection_height != 2000000.0f) {
                f32 plane =
                    WORLD->current_level->reflection_y != 2000000.0f ? WORLD->current_level->reflection_y : object->reflection_height;
                nuvec_s reflected[2] = {{points->x, plane - (points->y - plane), points->z},
                                        {points[1].x, plane - (points[1].y - plane), points[1].z}};
                AddStreakPoints(reflected, 0.25f, packed, &object->player.sabre_streaks[streak_blade][1], 1, object);
            }
        }
    }
    if (g_unk009c467c == 0) {
        object->player.sabre_flags &= ~1;
    }
    if ((object->player.sabre_flags & 7) == 0) {
        return;
    }
    if (object->player_index != -1 && Cheat_IsOn((CHEAT_s *)&g_unk00909b20)) {
        effect = 1;
    } else if (object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object)) {
        effect = 4;
    } else if (object->id == g_unk0090889c) {
        effect = blade == 0 || blade == 3 ? 3 : 2;
    }
    data = object->character_data->game_character;
    if (data->hover_fall_mode == 0xc && object->player.character_context == 5 && object->player.combo_stage == 2 &&
        object->player.context_animation == 0x34 && object->character_model->points_of_interest[4] != NULL) {
        points[0] = *(nuvec_s *)&object->player.locator_matrices[4].m30;
        NuVecAdd(&points[1], &points[0], &object->collision_position);
        NuVecScale(&points[1], &points[1], 0.5f);
    }
    length = NuVecDist(&points[0], &points[1], &difference);
    points[2].x = difference.x * 0.5f + points[1].x;
    points[2].y = difference.y * 0.5f + points[1].y;
    points[2].z = difference.z * 0.5f + points[1].z;
    object->player.sabre_collision_radius = length * 0.25f;
    extent = length * 1.5f;
    minimum.x = points[2].x - extent;
    minimum.y = points[2].y - extent;
    minimum.z = points[2].z - extent;
    maximum.x = points[2].x + extent;
    maximum.y = points[2].y + extent;
    maximum.z = points[2].z + extent;
    if ((object->player.sabre_flags & 4) != 0) {
        NuVecRotateY(&direction, &v001,
                     (u16)(object->player.character_context == 0x10 ? (u16)(object->movement_angle + 0x8000) : object->movement_angle));
        NuVecScale(&difference, &direction, 0.2f);
        NuVecAdd(&points[0], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.5f);
        NuVecAdd(&points[1], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.35f);
        NuVecAdd(&points[2], &object->collision_position, &difference);
        if (object->player.character_context == 0xd) {
            points->y = points[1].y = points[2].y =
                (object->upper_position.y - object->lower_position.y) * 0.333f + object->lower_position.y;
        }
        length = NuVecDist(&points[0], &points[1], &difference);
        points[2].x = difference.x * 0.5f + points[1].x;
        points[2].y = difference.y * 0.5f + points[1].y;
        points[2].z = difference.z * 0.5f + points[1].z;
        object->player.sabre_collision_radius = length * 0.25f;
        extent = length * 1.5f;
        minimum.x = points[2].x - extent;
        minimum.y = points[2].y - extent;
        minimum.z = points[2].z - extent;
        maximum.x = points[2].x + extent;
        maximum.y = points[2].y + extent;
        maximum.z = points[2].z + extent;
    }
    if ((object->player.sabre_flags & 5) != 0) {
        GAMEOBJECT *target;
        nearest = NULL;
        nearest_point = 0;
        nearest_distance = 1000000.0f;
        if (object->player_index != -1 && Cheat_IsOn((CHEAT_s *)&g_unk00909b20)) {
            effect = 1;
        } else if (object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object)) {
            effect = 4;
        } else if (object->id == g_unk0090889c) {
            effect = blade == 0 || blade == 3 ? 3 : 2;
        }
        target = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
            i32 point;
            if (target == object || (target->flags_1fc_word & 1) == 0 || (target->flags_1fc_word & 0x1000) == 0 ||
                target->use_model_origin < 2 || target->dead != 0 || target->player.character_context == 0x3b ||
                target->player.character_context == 0x39 || target->player.character_context == 0x3c ||
                (((CInfoEntry *)CInfo)[target->player.character_context].flags & 0x8000) != 0) {
                continue;
            }
            if ((target->character_data->game_character->flags_090 & 0x8000) != 0) {
                continue;
            }
            if (g_unk00935584 == 0 && (object->flags_ef4 & 0x1000) == 0 && (target->flags_ef4 & 0x1000) != 0 && object->player_index >= 0 &&
                target->player_index >= 0 && object->id != g_unk009087b8) {
                continue;
            }
            if (maximum.x < target->collision_min.x || minimum.x > target->collision_max.x || maximum.z < target->collision_min.z ||
                minimum.z > target->collision_max.z || maximum.y < target->collision_min.y || minimum.y > target->collision_max.y) {
                continue;
            }
            for (point = 2; point >= 0; --point) {
                f32 distance;
                if (!SphereSphereOverlapScaleY(&target->collision_position, target->bounds_radius, target->bounds_half_height,
                                               &points[point], object->player.sabre_collision_radius,
                                               object->player.sabre_collision_radius)) {
                    continue;
                }
                if ((object->player.sabre_flags & 1) != 0) {
                    if ((target->flags_1fc & 2) == 0 && (target->character_data->game_character->flags_090 & 0x1040) == 0) {
                        f32 maximum_speed;
                        f32 magnitude_squared;
                        NuVecSub(&difference, &target->collision_position, &object->collision_position);
                        if (difference.x == 0.0f && difference.z == 0.0f) {
                            difference.x = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                            difference.z = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                        }
                        NuVecNorm(&difference, &difference);
                        target->movement_direction.x =
                            target->character_data->game_character->walk_speed * difference.x + target->velocity.x;
                        target->movement_direction.z =
                            target->velocity.z + (target->character_data->game_character->walk_speed * difference.z);
                        maximum_speed = target->character_data->game_character->run_speed;
                        magnitude_squared = target->movement_direction.x * target->movement_direction.x +
                                            target->movement_direction.z * target->movement_direction.z;
                        if (magnitude_squared > maximum_speed * maximum_speed) {
                            length = maximum_speed / NuFsqrt(magnitude_squared);
                            target->movement_direction.x = length * target->movement_direction.x;
                            target->movement_direction.z = length * target->movement_direction.z;
                        }
                    }
                    AddGameDebrisRot(WORLD->game_debris_sys, effect, &points[point], ParticlesPerSecond(10.0f, FRAMETIME), 0, 0);
                    if (g_unk009c462c <= 0.0f && object->anim_packet.blending == 0 && object->player.character_context != 5 &&
                        object->player.character_context != 0x10 && object->player.character_context != 0xd &&
                        object->player.character_context != 0xe && !ObjBlocking((GameObject_s *)object) &&
                        target->player.character_context != 5 && target->player.character_context != 0x10 &&
                        target->player.character_context != 0xd && target->player.character_context != 0xe &&
                        !ObjBlocking((GameObject_s *)target)) {
                        GameAudio_PlaySfx(0x4d, &points[point], 0, 0);
                        g_unk009c462c = (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.3f + 0.3f);
                        NewRumble(object->player.pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                        NewRumble(target->player.pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                    }
                }
                distance = NuVecDistSqr(&object->collision_position, &target->collision_position, NULL);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = target;
                    nearest_point = point;
                }
            }
        }
        if (nearest != NULL && (object->player.sabre_flags & 4) != 0) {
            AddGameDebris(WORLD->game_debris_sys, effect, &points[nearest_point]);
            if (!CannotKill(nearest) && !ObjBlocking((GameObject_s *)nearest)) {
                i32 damage = object->player.sabre_damage;
                if (damage > 0 && nearest->player_controlled) {
                    damage = 1;
                    if (object->player_controlled && Player_HasDoubleWeaponDamage(object)) {
                        damage = 2;
                    }
                }
                ObjHitObj((GameObject_s *)object, (GameObject_s *)nearest, damage, ObjHitObj_Flags((GameObject_s *)object) | 0x100, 0, 1);
            } else {
                NewRumble(object->player.pad->bound_pad, 0.5f, 0);
                NewRumble(nearest->player.pad->bound_pad, 0.5f, 0);
            }
            return;
        }
        if ((object->player_controlled || (object->portal_flags & 0x100) != 0 || object->use_action == 5) &&
            (object->player.sabre_flags & 4) != 0) {
            if (!object->player_controlled && object->model_draw_result == 0) {
                if (object->player.blowup_target != NULL) {
                    if (GizmoBlowupBlowup(object->player.blowup_target, 1, -1, 1, NULL, 1) && g_unk00935184 != 0) {
                        u8 *found = Unk_005d8120((u8 *)object, 0x100000000ULL, 0, 1, 0);
                        if (found != NULL) {
                            i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                            if (sfx != -1) {
                                GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                            }
                        }
                    }
                    AlertSurroundingCreatures(object, &points[0]);
                }
                return;
            }
            if (GizmoBlowUp_Hit(object, points, 3, object->player.sabre_collision_radius, &minimum, &maximum, NULL, 0, NULL)) {
                for (i = 0; i < 3; ++i) {
                    AddGameDebris(WORLD->game_debris_sys, effect, &points[i]);
                }
                NewRumble(object->player.pad->bound_pad, 0.75f, 0);
                if (g_unk00935184 != 0) {
                    u8 *found = Unk_005d8120((u8 *)object, 0x100000000ULL, 0, 1, 0);
                    if (found != NULL) {
                        i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                        if (sfx != -1) {
                            GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                        }
                    }
                }
                return;
            }
        }
    }
    if ((object->player.sabre_flags & 6) != 0) {
        PART *part =
            (PART *)HitParts((GameObject_s *)object, points, 3, object->player.sabre_collision_radius, &minimum, &maximum, 0x8000008);
        if (part != NULL) {
            if ((part->flags & 8) == 0) {
                KillPart(part, 0);
            } else {
                DeflectPart(part, object, ForceThrowSpeed, GameDeflectPartGravity, 0, effect);
            }
            AlertSurroundingCreatures(object, &points[0]);
        }
    }
}

extern i16 id_countdooku;

static void FUN_004c34e0(GAMEOBJECT *object, i32 effect) {
    i32 spinning = 0;
    if ((object->character_data->game_character->hover_fall_mode == 3 || object->id == g_unk0090889c || object->id == id_countdooku) &&
        object->player.character_context == 0 && object->player.action_movement_state == 3) {
        object->player.sabre_flags |= 2;
    } else if (object->id == g_unk0090889c && (object->player.character_context == 0x18 || object->player.character_context == 0xc) &&
               object->player.context_animation == 0x1a) {
        spinning = 1;
        object->player.sabre_flags |= 2;
    } else if (object->id == g_unk009087b0 && (object->player.character_context == 0x18 || object->player.character_context == 0xc) &&
               (object->player.context_animation == 0x1a || object->player.context_animation == 0x1b)) {
        object->player.sabre_flags |= 2;
    }
    u8 flags[2] = {object->player.sabre_flags, object->player.sabre_flags};
    u8 moving = object->player.sabre_flags & 2;
    u8 hitting = object->player.sabre_flags & 4;
    i32 i;
    if (object->id == g_unk0090889c) {
        i32 second = -1;
        i32 first = -1;
        if (hitting != 0) {
            if (object->player.character_context == 0xd) {
                first = 0;
                second = 2;
            } else if (object->player.character_context == 0x10) {
                first = 2;
                second = 3;
            } else if (object->player.character_context == 5) {
                switch (object->player.context_animation) {
                    case 0x2e:
                        first = 0;
                        break;
                    case 0x2f:
                        first = 3;
                        break;
                    case 0x30:
                        first = 3;
                        break;
                    case 0x31:
                        first = 0;
                        second = 2;
                        break;
                    case 0x32:
                        first = 0;
                        second = 2;
                        break;
                    case 0x33:
                        first = 0;
                        second = 2;
                        break;
                    case 0x34:
                        first = 0;
                        second = 2;
                        break;
                    case 0x35:
                        first = 0;
                        second = 1;
                        break;
                    case 0x36:
                        first = 2;
                        second = 3;
                        break;
                    case 0x37:
                        first = 2;
                        second = 3;
                        break;
                    case 0x38:
                        first = 2;
                        break;
                    case 0x39:
                        first = 2;
                        break;
                    case 0x3a:
                        first = 2;
                        break;
                    case 0x3b:
                        first = 2;
                        break;
                }
            }
        }
        for (i = 0; i < 4; ++i) {
            if (spinning && i == 2) {
                moving = 0;
            }
            object->player.sabre_flags = moving | 1;
            if (hitting != 0 && (i == first || i == second)) {
                object->player.sabre_flags |= hitting;
            }
            if (object->player.character_context == 0x10) {
                if (i == 2 || i == 3) {
                    object->player.sabre_flags |= 2;
                } else {
                    object->player.sabre_flags &= ~2;
                }
            }
            FUN_004c21a0(object, i, effect);
        }
    } else if (object->id == g_unk009087b4) {
        FUN_004c21a0(object, 0, effect);
        object->player.sabre_flags = moving | 1;
        FUN_004c21a0(object, 1, effect);
    } else if (object->id == g_unk009087b0) {
        if (object->player.character_context == 5) {
            if (hitting != 0) {
                if (object->player.combo_stage == 2) {
                    flags[0] &= ~4;
                    flags[1] |= 4;
                } else {
                    flags[0] |= 4;
                    flags[1] &= ~4;
                }
            }
        } else if (object->player.character_context == 0 && object->player.action_movement_state == 4) {
            flags[0] |= 2;
            flags[1] |= 2;
        }
        for (i = 0; i < 2; ++i) {
            object->player.sabre_flags = flags[i];
            FUN_004c21a0(object, i, effect);
        }
    } else {
        FUN_004c21a0(object, 0, effect);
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

// The index of each cheat in the table at 0x9099e8, named after its text.

struct BladeColour {
    u8 pad0[6];
    u8 colour[3];
    u8 pad9[7];
};

extern i16 g_unk00941770[4][8];

// from lb1 legogame/move_unk.cpp
static void FUN_004c3850(GAMEOBJECT *object) {
    if (object->player.dynamic_light_id != -1) {
        nuvec_s colour;
        nuvec_s position;
        nuvec_s delta;
        GAMEOBJECT *target;
        f32 amount;
        if (object->player.character_context == 0x1b && (object->player.flags_e20 & 0x100) != 0 &&
            (object->player.flags_e20 & 0x400) == 0 && (target = object->player.force_target) != 0) {
            rtlDynamicEnable(object->player.dynamic_light_id, 1);
            amount = (f32)(NuVecDist(&target->collision_position, &object->collision_position, &delta) * 0.5);
            rtlDynamicSetRadii(object->player.dynamic_light_id, amount, (f32)(amount + 0.5));
            colour.x = 0.0f;
            colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
            colour.z = colour.y;
            rtlDynamicSetColours(object->player.dynamic_light_id, &colour, 0);
            position.x = (f32)(delta.x * 0.5 + object->collision_position.x);
            position.y = (f32)(delta.y * 0.5 + object->collision_position.y);
            position.z = (f32)(delta.z * 0.5 + object->collision_position.z);
            rtlDynamicSetPos(object->player.dynamic_light_id, &position);
        } else if (object->player.weapon_scale > 0.0f && object->player.sabre_flags != 0) {
            i32 i;
            i32 point_count;
            f32 blend;
            i32 blade;
            position = v000;
            point_count = 0;
            for (i = 0; i < 4; ++i) {
                StreakConfig *data;
                i32 first;
                i32 second;
                if (object->origin_joint_ready == 0 || (object->player.flags_e20 & 0x10000000) == 0) {
                    continue;
                }
                data = (StreakConfig *)object->character_data->game_character;
                first = data->streak_joints[i][0];
                if (first == -1 || object->character_model->points_of_interest[first] == NULL) {
                    continue;
                }
                second = data->streak_joints[i][1];
                if (second == -1 || object->character_model->points_of_interest[second] == NULL) {
                    continue;
                }
                NuVecAdd(&position, &position, &object->player.locator_matrices[first].translation);
                NuVecAdd(&position, &position, &object->player.locator_matrices[second].translation);
                point_count += 2;
            }
            if (point_count <= 0) {
                return;
            }
            NuVecScale(&position, &position, 1.0f / point_count);
            rtlDynamicEnable(object->player.dynamic_light_id, 1);
            amount = (f32)(object->player.sabre_collision_radius * 3.0 * object->player.weapon_scale * object->origin_scale);
            rtlDynamicSetRadii(object->player.dynamic_light_id, (f32)(amount + 0.25), (f32)(amount + 0.5));
            amount = qrand() < 0x8000 ? 0.003921569f : 0.007843138f;
            blade = -1;
            if (object->player_index != -1 && Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE])) {
                blade = 0;
            } else if (object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object)) {
                blade = 3;
            } else if (object->id == g_unk0090889c) {
                nuvec_s end_colour;
                colour.x = BladeTab[1].colour[0];
                colour.y = BladeTab[1].colour[1];
                colour.z = BladeTab[1].colour[2];
                end_colour.x = BladeTab[2].colour[0];
                end_colour.y = BladeTab[2].colour[1];
                end_colour.z = BladeTab[2].colour[2];
                blend = (f32)((NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 2.0f) * 0.5 * 65536.0)) + 1.0) * 0.5);
                colour.x = (end_colour.x - colour.x) * blend + colour.x;
                colour.y = (end_colour.y - colour.y) * blend + colour.y;
                colour.z = (end_colour.z - colour.z) * blend + colour.z;
                colour.x = colour.x * amount;
                colour.y = colour.y * amount;
                colour.z = colour.z * amount;
            } else {
                blade = object->character_data->game_character->blade_colour;
            }
            if (blade != -1) {
                colour.x = BladeTab[blade].colour[0] * amount;
                colour.y = BladeTab[blade].colour[1] * amount;
                colour.z = BladeTab[blade].colour[2] * amount;
            }
            rtlDynamicSetColours(object->player.dynamic_light_id, &colour, 0);
            rtlDynamicSetColours(object->player.dynamic_light_id, &colour, 0);
            rtlDynamicSetPos(object->player.dynamic_light_id, &position);
        }
    }
}

struct Unklb1x_5f2_880Set;
void Unk_005d68d0(Unklb1x_5f2_880Set *set, f32 *pos, f32 radius, u32 color);

void FUN_004c3e70(GameObject_s *object) {
    if (object != NULL) {
        UAT(object, 0x1268, i32) = 0;
        UAT(object, 0x126c, i32) = 0;
    }
}

static void FUN_004c3e90(GameObject_s *object) {
    char *world = (char *)WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < 2; i++) {
        nuvec_s direction = v001;
        if (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x1aa + i, i8) != -1) {
            if ((GAMEOBJECT *)object != Player[0] && (GAMEOBJECT *)object != Player[1]) {
                return;
            }
            direction.z = 1.0f;
            NuVecRotateX(&direction, &direction, UAT(object, 0x1594, i32));
            NuVecRotateY(&direction, &direction, UAT(object, 0x246, u16));
            f32 cosine = UAT(object, 0x1590, f32);
            u16 angle = 0x4000 - NuASinLocal(cosine);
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

// from lb1 legogame/move_unk.cpp
// Weapon streaks, pushes and hits; saga LightSabreStreakCode.
// from lb1 legogame/move_unk.cpp
i32 Unk_004c4170(void) {
    return 0;
}

void FUN_00595d20(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);

// from lb1 batman/move_unk.cpp
i32 FUN_004c4180(GAMEOBJECT *object) {
    if (object->character_model->action_animations[0x2e] == NULL && object->character_model->action_animations[0x35] == NULL) {
        return 0;
    }
    FUN_004beb20((JObj *)object, 1.0f, 1, 0);
    object->player.combo_input_timer = 0.0f;
    object->player.character_context = 5;
    object->player.combo_stage = 0;
    if (object->character_model->action_animations[0x35] == NULL) {
        object->player.combo_style = 1;
    } else if (object->character_model->action_animations[0x2e] == NULL) {
        object->player.combo_style = 0;
    }
    if (object->player.combo_style == 0) {
        object->player.combo_style = 1;
        object->player.queued_context_animation = 0x35;
    } else {
        object->player.combo_style = 0;
        object->player.queued_context_animation = 0x2e;
    }
    object->player.weapon_scale = 1.0f;
    object->player.flags_e20 |= 0x40040;
    object->player.context_variant_flags &= 0xffffffa3;
    object->velocity.y = 0.0f;
    object->player.combo_branch = 0;
    object->player.context_animation = object->player.queued_context_animation;
    object->player.weapon_draw_state = 0;
    object->player.combo_input_latched = 0;
    if (object->id != g_unk009087ac) {
        FUN_00595d20(0, (char *)object, NULL, 1);
    }
    if (object->character_model->action_animations[object->player.context_animation] == NULL) {
        object->player.character_context = -1;
        return 0;
    }
    return 1;
}

void FUN_00595d20(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
i32 GameAudio_GetSfxId_00594f80(i32 sfx);

// from lb1 legogame/move_unk.cpp
static void Unk_PlaySfx59(char *obj) {
    FUN_00595d20(GameAudio_GetSfxId_00594f80(0x4f), obj, (nuvec_s *)(obj + 0x80), 0);
}

struct Unk005de430View;
void FUN_005de430(Unk005de430View *object, i32 variant);
struct Unk5e7900Obj;
i32 Unk_AnimState(Unk5e7900Obj *object);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
struct Unk005de140Obj;
void FUN_005de140(Unk005de140Obj *obj);
extern i32 g_unk00935184;

// from lb1 batman/move_unk.cpp
static void FUN_004c4310(GAMEOBJECT *object, i32 action_pressed, i32 action_held, i32 jump_pressed, i32 special_pressed) {
    if ((object->flags_1fc & 0x80) != 0 && object->player.character_context == 5 && object->player.combo_stage == 2 &&
        (object->player.context_variant_flags & 0x40) != 0 && (object->player.pad->input_magnitude > 0.0f || action_pressed) &&
        Unk_AnimState((Unk5e7900Obj *)object)) {
        object->player.character_context = -1;
    }
    object->player.context_variant_flags &= ~2;
    if (object->player.character_context == 5) {
        if (g_unk00935184 != 0) {
            u8 *found = Unk_005d8120((u8 *)object, 0x100000000ULL, 0, 1, 0);
            if (found != NULL) {
                found[0x27] |= 2;
            }
        }
        object->portal_flags |= 0x2000;
        if ((object->player.context_variant_flags & 4) != 0) {
            if ((action_pressed || object->player.combo_input_latched) && object->player.combo_stage < 2) {
                switch (object->player.combo_stage) {
                    case 1:
                        FUN_004beb20((JObj *)object, 1.0f, 1, 0);
                        object->player.context_variant_flags &= ~4;
                        object->player.combo_stage = 2;
                        if (object->id != g_unk009087ac) {
                            FUN_00595d20(0, (char *)object, NULL, 1);
                        }
                        NewRumble(object->player.pad->bound_pad, 0.35f, 0);
                        if (object->player.combo_branch == 1) {
                            if ((object->player.flags_e20 & 0x40) != 0 &&
                                object->character_model->action_animations[object->player.queued_context_animation + 4] == NULL) {
                                object->player.flags_e20 &= ~0x40;
                            }
                            object->player.combo_branch = (object->player.flags_e20 & 0x40) != 0 ? 4 : 3;
                        } else {
                            if ((object->player.flags_e20 & 0x40) != 0 &&
                                object->character_model->action_animations[object->player.queued_context_animation + 6] == NULL) {
                                object->player.flags_e20 &= ~0x40;
                            }
                            if ((object->player.flags_e20 & 0x40) != 0) {
                                object->player.combo_branch = 6;
                                NewRumble(object->player.pad->bound_pad, 0.6f, 0);
                                Unk_PlaySfx59((char *)object);
                            } else {
                                object->player.combo_branch = 5;
                            }
                        }
                        object->player.context_animation = object->player.queued_context_animation + object->player.combo_branch;
                        object->player.combo_input_latched = 0;
                        object->player.flags_e20 |= 0x40;
                        object->player.context_variant_flags &= ~0x50;
                        break;
                    case 0:
                        FUN_004beb20((JObj *)object, 1.0f, 1, 0);
                        object->player.context_variant_flags &= ~4;
                        object->player.combo_stage = 1;
                        if (object->id != g_unk009087ac) {
                            FUN_00595d20(0, (char *)object, NULL, 1);
                        }
                        if ((object->player.flags_e20 & 0x40) != 0 &&
                            object->character_model->action_animations[object->player.queued_context_animation + 2] == NULL) {
                            object->player.flags_e20 &= ~0x40;
                        }
                        if ((object->player.flags_e20 & 0x40) != 0) {
                            object->player.combo_branch = 2;
                            NewRumble(object->player.pad->bound_pad, 0.5f, 0);
                            Unk_PlaySfx59((char *)object);
                        } else {
                            object->player.combo_branch = 1;
                            NewRumble(object->player.pad->bound_pad, 0.35f, 0);
                        }
                        object->player.context_animation = object->player.queued_context_animation + object->player.combo_branch;
                        object->player.combo_input_latched = 0;
                        object->player.flags_e20 |= 0x40;
                        object->player.context_variant_flags &= ~0x50;
                        break;
                }
            } else {
                object->player.combo_input_timer -= FRAMETIME;
                if (object->player.combo_input_timer <= 0.0f) {
                    object->player.character_context = -1;
                    object->player.context_variant_flags |= 2;
                    if (action_held) {
                        StartHold(object);
                    }
                } else if (object->player.combo_stage < 2 && jump_pressed && object->character_model->action_animations[0x12] != NULL) {
                    FUN_004beb20((JObj *)object, 1.0f, 0, 1);
                    FUN_004bfe80((GameObject_s *)object, 0);
                }
            }
            goto combo_finished;
        }
        if (object->anim_packet.animation_index == object->player.context_animation && object->anim_packet.blending == 0 &&
            object->anim_packet.requested_animation == object->player.context_animation &&
            (object->player.combo_stage == 2 || (object->anim_packet.flags & 1) != 0)) {
            if (object->player.combo_stage == 2) {
                i32 previous_hit = (object->player.context_variant_flags & 0x40) != 0;
                f32 frames[4];
                f32 *time = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
                AnimListFrameArray((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, frames);
                if ((object->player.context_variant_flags & 0x40) == 0) {
                    f32 frame = frames[0];
                    if (frame > 0.0f && object->anim_packet.current_time >= frame) {
                        FUN_005de430((Unk005de430View *)object, object->player.combo_branch == 6 ? 3 : 1);
                    }
                }
                if ((object->player.context_variant_flags & 0x10) == 0) {
                    f32 stop = AnimStopFrame(object->character_model, object->player.context_animation);
                    if (stop > 0.0f && *time >= stop) {
                        object->player.context_variant_flags |= 0x18;
                    }
                }
                if ((object->anim_packet.flags & 1) != 0) {
                    object->player.context_variant_flags |= 2;
                    object->player.character_context = -1;
                } else {
                    f32 blend = object->character_model->animation_configs[object->player.context_animation]->blend_out_time;
                    if (blend > 0.0f &&
                        AnimDuration(object->id, object->player.context_animation, object->anim_packet.current_time, 0.0f, 0) < blend) {
                        object->player.context_variant_flags |= 2;
                        object->player.character_context = -1;
                    }
                }
                object->player.sabre_flags |= 2;
                if ((object->player.context_variant_flags & 0x40) == 0 &&
                    (((object->player.context_variant_flags & 8) != 0 &&
                      AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0) == 0.0f) ||
                     (object->player.context_variant_flags & 2) != 0)) {
                    FUN_005de430((Unk005de430View *)object, object->player.combo_branch == 6 ? 3 : 1);
                }
                if (object->player.character_context == -1 && action_held &&
                    (object->id != g_unk009087ac || object->player.combo_stage != 2)) {
                    StartHold(object);
                }
                if ((object->player.context_variant_flags & 0x40) != 0 && !previous_hit) {
                    f32 strength = object->player.combo_branch == 6 ? 0.7f : 0.35f;
                    NewRumble(object->player.pad->bound_pad, strength, 0);
                }
            } else if ((object->anim_packet.flags & 1) != 0) {
                object->player.context_variant_flags |= 4;
                object->player.combo_input_timer = g_unk00918140;
                FUN_005de140((Unk005de140Obj *)object);
                object->player.sabre_flags |= 2;
                if ((object->player.context_variant_flags & 0x40) == 0) {
                    FUN_005de430((Unk005de430View *)object, 1);
                }
            }
            goto combo_finished;
        }
        {
            i32 can_queue = 0;
            f32 *time = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
            if (time != NULL) {
                if ((object->player.context_variant_flags & 0x40) == 0) {
                    f32 frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0);
                    if (frame > 0.0f && *time >= frame) {
                        FUN_005de430((Unk005de430View *)object, object->player.combo_branch == 2 ? 2 : 1);
                    }
                }
                if ((object->player.context_variant_flags & 0x10) == 0) {
                    f32 frame = AnimStopFrame(object->character_model, object->player.context_animation);
                    if (frame > 0.0f && *time >= frame) {
                        object->player.context_variant_flags |= 0x10;
                    }
                }
                f32 remaining = AnimDuration(object->id, object->player.context_animation, *time, 0.0f, 0);
                if (remaining < g_unk00918144) {
                    object->player.flags_e20 |= 0x100000;
                    can_queue = 1;
                }
            }
            if (action_pressed && !object->player.combo_input_latched) {
                if (can_queue) {
                    object->player.sabre_flags |= 3;
                    object->player.combo_input_latched = 1;
                    goto combo_finished;
                }
                object->player.flags_e20 &= ~0x40;
            }
            object->player.sabre_flags |= 3;
        }
    } else {
        if (g_unk00935184 != 0) {
            return;
        }
        if (action_pressed && object->player.character_context != 0x15 && object->player.character_context != 0x5a &&
            object->player.character_context != 0x13 && object->player.character_context != 0x2e) {
            i32 player_active = (object->flags_1fc_word & 0x80) != 0;
            if (!(!player_active && (object->player.character_context == 6 || object->player.character_context == 7)) &&
                object->player.character_context != 8 && object->player.character_context != 0x1b &&
                object->player.character_context != 0x2d && object->player.character_context != 0x64 &&
                object->player.character_context != 0xf && object->player.character_context != 0x68 &&
                object->player.character_context != 0x27 && object->player.character_context != 0x28 &&
                object->player.character_context != 0x59 && object->player.character_context != 0x30 &&
                object->player.character_context != 0x3d && object->player.character_context != 0x43 &&
                object->player.character_context != 0x4a && object->player.character_context != 0x4b) {
                if ((object->player.flags_e20 & 0x40000) == 0) {
                    if (object->player.weapon_draw_state == 0 && object->ground_flags != 0 && object->player.pad->input_magnitude == 0.0f &&
                        object->character_model->action_animations[object->character_data->game_character->use_standard_idle == 0 &&
                                                                           (object->character_data->model_flags & 0x80) != 0
                                                                       ? 0x7f
                                                                       : UAT(object, 0x15a2, i16)] != NULL &&
                        (object->player.character_context == -1 || object->player.character_context == 1 ||
                         object->player.character_context == 2 || object->player.character_context == 4 ||
                         object->player.character_context == 3)) {
                        SlowWeaponOut(object);
                        return;
                    }
                    FastWeaponOut(object, 1);
                    return;
                }
                if ((object->player.flags_e20 & 4) == 0 && (player_active || object->player.weapon_draw_state == 0) &&
                    object->ground_flags != 0 &&
                    (object->player.character_context == -1 || object->player.character_context == 1 ||
                     object->player.character_context == 2 || object->player.character_context == 4 ||
                     object->player.character_context == 3 || object->player.character_context == 6 ||
                     object->player.character_context == 7)) {
                    SetWeaponOut(object);
                    if (object->player.incoming_bolt != NULL || object->player.incoming_melee != NULL ||
                        object->player.incoming_special != NULL || object->player.incoming_part != NULL) {
                        if (FUN_004bff80((JObj *)object)) {
                            goto combo_finished;
                        }
                    }
                    if ((object->flags_1fc & 0x80) != 0 ||
                        ((object->ai_flags & 4) == 0 && (object->character_data->model_flags & 4) != 0) ||
                        (object->portal_flags & 0x1000) != 0) {
                        FUN_004c4180(object);
                    }
                }
                goto combo_finished;
            }
        }
        if (((object->player.pad->runtime_flags & 4) != 0 || special_pressed) && (object->player.flags_e20 & 0x40000) != 0 &&
            object->player.weapon_draw_state == 0 && object->player.character_context != 6 && object->player.character_context != 7 &&
            object->player.character_context != 0x12 && object->player.character_context != 0x1b &&
            object->player.character_context != 0x1d &&
            !(object->player.character_context == 0 &&
              (object->player.action_movement_state == 3 || object->player.action_movement_state == 4)) &&
            object->player.character_context != 0xd && object->player.character_context != 0xe &&
            object->player.character_context != 0x2e && (object->player.flags_e20 & 0x2000000) == 0 &&
            !ObjBlocking((GameObject_s *)object) && object->player.character_context != 8 && object->player.character_context != 0x1b &&
            object->player.character_context != 0x1d) {
            if (object->ground_flags != 0 && object->player.pad->input_magnitude == 0.0f &&
                object->character_model->action_animations[object->character_data->game_character->use_standard_idle == 0 &&
                                                                   (object->character_data->model_flags & 0x80) != 0
                                                               ? 0x7e
                                                               : UAT(object, 0x15a0, i16)] != NULL &&
                (object->player.character_context == -1 || (((CInfoEntry *)CInfo)[object->player.character_context].flags & 4) != 0)) {
                SlowWeaponIn(object);
            } else {
                FastWeaponIn(object, 1);
            }
        }
    }
combo_finished:
    if (object->player.weapon_scale == 1.0f && (object->player.flags_e20 & 0x100000) == 0 && object->player.character_context == 5 &&
        (object->player.context_variant_flags & 4) != 0) {
        object->player.flags_e20 |= 0x100000;
    }
}

struct Unk005de430View;
void FUN_005de430(Unk005de430View *object, i32 variant);

// from lb1 batman/move_unk.cpp
static void FUN_004c5130(GAMEOBJECT *object, i32 pressed, i32 held) {
    if (object->player.character_context == 0x10) {
        f32 *frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if ((object->player.context_variant_flags & 0x40) == 0) {
            f32 hit = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0);
            if (hit >= 1.0f && hit <= *frame) {
                FUN_005de430((Unk005de430View *)object, 1);
            }
        }
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            object->player.flags_e20 |= 4;
            object->player.character_context = -1;
            if (object->player.context_animation == 0x29) {
                if ((object->player.context_variant_flags & 0x40) == 0) {
                    FUN_005de430((Unk005de430View *)object, 1);
                    object->player.context_timer = 0.001f;
                    object->player.character_context = 0x10;
                } else if (held) {
                    StartHold(object);
                }
            }
        }
    } else if ((object->player.flags_e20 & 0x40000) != 0 && object->player.weapon_draw_state == 0 && pressed && object->ground_flags != 0 &&
               object->character_model != NULL &&
               (object->player.character_context == -1 || object->player.character_context == 1 || object->player.character_context == 2 ||
                object->player.character_context == 4 || object->player.character_context == 3) &&
               FUN_004beb20((JObj *)object, 0.6f, 0, 2) == 1) {
        nuvec_s *position = NULL;
        nuvec_s delta;
        if (object->player.force_target != NULL) {
            position = &object->player.force_target->position;
        } else if (object->player.blowup_target != NULL) {
            position = &object->player.blowup_target->mid_position;
        }
        if (position == NULL) {
            return;
        }
        NuVecSub(&delta, position, &object->position);
        NuVecRotateY(&delta, &delta, -object->movement_facing_angle);
        if (!(object->player.pad->input_magnitude > 0.0f && NuFabs(delta.x) > NuFabs(delta.z)) && delta.z < 0.0f &&
            g_unk009c460c < (f64)0.48999998f) {
            object->player.context_animation = 0x29;
            if (object->character_model->action_animations[0x29] != NULL) {
                object->player.context_timer = AnimDuration(object->id, 0x29, 0.0f, 0.0f, 1);
                if (object->player.context_timer > 0.0f) {
                    object->player.context_variant_flags &= ~0x40;
                    object->player.character_context = 0x10;
                    FUN_00595d20(0, (char *)object, NULL, 1);
                    NewRumble(object->player.pad->bound_pad, 0.4f, 0);
                }
            }
        }
    }
}

void EndForce(GAMEOBJECT *object, i32 mode) {
    if (object != NULL && !(object->flags_1f8 & 0x40000)) {
        object->player.flags_e20 &= ~0x80000;
        object->player.glow_object = NULL;
        object->player.glow_pending = NULL;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
}

// from lb1 legogame/move_unk.cpp
static void FUN_004c5530(JObj *object, JForce *force, u8 *animation) {
    object->flags_130c |= 0x80000;
    if (animation != NULL) {
        object->glow_pending = (u32)animation;
        object->glow_pending_kind = 1;
        if (force != NULL) {
            object->glow_radius = force->horizontal_range;
        } else {
            object->glow_radius = 1.0f;
        }
        nuvec_s *pos = NuSpecialGetDrawPos((nuhspecial_s *)(animation + 4));
        SetHeadTarget((GAMEOBJECT *)object, pos, 2, 2.0f, 5.0f, 10.0f);
    } else {
        object->glow_pending = (u32)force;
        object->glow_pending_kind = 0;
        if (force != NULL) {
            SetHeadTarget((GAMEOBJECT *)object, &force->file_position, 2, 2.0f, 5.0f, 10.0f);
        }
    }
    if (force != NULL) {
        SetHeadTarget((GAMEOBJECT *)object, &force->file_position, 2, 2.0f, 5.0f, 10.0f);
    }
}

// from lb1 legogame/move_unk.cpp
// The "use the Force" move: hold to work the targeted object, otherwise look
// for a target. Shape from saga-pc legogame/move.cpp ForceCode.
static void FUN_004c5620(char *obj, i32 held, i32 pressed) {
    i32 previous = (JF(u32, 0x1378) >> 20) & 1;
    i32 start = 0;
    i32 can_use;
    JForce *force;
    JF(u32, 0x1378) &= ~0x100000u;
    if (JF(i8, 0x9c5) == 8) {
        if ((held || (*(u8 *)(JF(char *, 0x1114) + 0x5a) & 4)) && JF(char *, 0x1570) != NULL) {
            if (GizForce_Complete((GIZFORCE *)JF(char *, 0x1570))) {
                can_use = 0;
            } else {
                can_use = !GizForce_StoodOnForce((GIZFORCE *)JF(char *, 0x1570), (GAMEOBJECT *)obj);
            }
            AlertSurroundingCreatures((gameobject_s *)obj, (nuvec_s *)(obj + 0x80));
            if (can_use) {
                if ((JF(u8, 0x1fc) & 0x80) && JF(u8, 0x254) != 0 && JF(f32, 0x10e0) > 0.0f &&
                    (JF(f32, 0x10d8) < (f64)-0.85f || JF(f32, 0x10d8) > (f64)0.85f)) {
                    can_use = 0;
                } else if (WORLD->current_level == g_unk009c3b48 && JF(i16, 0x150c) == g_unk009088c0 && g_unk009c3238[0] != NULL) {
                    GIZFORCE *level_force = *(GIZFORCE **)g_unk009c3238[0];
                    if (JF(GIZFORCE *, 0x1570) == level_force && GameAnimSet_GetCompletionRatio(level_force->anim_set) > 0.5f) {
                        can_use = 0;
                    }
                }
                if (can_use) {
                    *(char **)(JF(char *, 0x1570) + 0x38) = obj;
                    JF(u16, 0x1272) = GizForces_AngleToForce((nuvec_s *)(obj + 0x5c), (GIZFORCE *)JF(char *, 0x1570));
                    AlertSurroundingCreatures((gameobject_s *)obj, (nuvec_s *)(obj + 0x80));
                    FUN_004c5530((JObj *)obj, JF(JForce *, 0x1570), JF(u8 *, 0x157c));
                }
            }
            if (!can_use) {
                JF(char *, 0x1570) = NULL;
                JF(i8, 0x9c5) = -1;
            }
        } else {
            JF(i8, 0x9c5) = -1;
        }
        if (JF(i8, 0x9c5) == -1) {
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        }
        return;
    }
    if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf8) & 0x20000) != 0 || (JF(u32, 0x1288) & 0x2000000) != 0 ||
        JF(i8, 0x9c5) == 0x12) {
        return;
    }
    if (JF(u8, 0x24d) != 0 && (JF(i8, 0x9c5) == -1 || (((CInfoEntry *)CInfo)[JF(i8, 0x9c5)].flags & 4) != 0)) {
        if (((JF(u8, 0x1fc) & 0x80) && pressed) || (*(u8 *)(JF(char *, 0x1114) + 0x5a) & 4) || (previous && held)) {
            start = 1;
        }
    }
    if (start) {
        if (!(*(u8 *)(JF(char *, 0x1114) + 0x5a) & 4) || JF(char *, 0x1570) == NULL) {
            FUN_00489c60((GIZFORCESYS *)(*(void **)(*(char **)&WORLD + 0x4788)), (GameObject_s *)obj);
        }
        if (JF(char *, 0x1570) != NULL) {
            JF(f32, 0x980) = 0.5f;
            JF(i8, 0x9c5) = 8;
            NewRumble(*(struct nupad_s **)JF(char *, 0x1114), 0.6f, 0);
            *(char **)(JF(char *, 0x1570) + 0x38) = obj;
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
            JF(u16, 0x1272) = GizForces_AngleToForce((nuvec_s *)(obj + 0x5c), (GIZFORCE *)JF(char *, 0x1570));
        }
    } else if (JF(u8, 0x1fc) & 0x80) {
        FUN_00489c60((GIZFORCESYS *)(*(void **)(*(char **)&WORLD + 0x4788)), (GameObject_s *)obj);
    }
    force = JF(JForce *, 0x1570);
    if (force != NULL && (JF(u8, 0x1fc) & 0x80) && (JF(u32, 0x1288) & 0x80000) == 0 && JF(u8, 0x24d) != 0) {
        FUN_004c5530((JObj *)obj, force, JF(u8 *, 0x157c));
    }
}

void ForceLightning_Origin(GAMEOBJECT *object, NUVEC *primary, NUVEC *secondary) {
    i32 joint;
    *primary = object->collision_position;
    if (secondary != NULL) {
        secondary->y = 1000000000.0f;
    }
    if (object->origin_joint_ready == 0) {
        return;
    }
    joint = object->character_data->game_character->hand_locators[0];
    if (joint == -1 || object->character_model->points_of_interest[joint] == NULL) {
        return;
    }
    *primary = *&object->player.locator_matrices[joint].translation;
    if (secondary == NULL || (object->player.weapon_scale != 0.0f && object->player.weapon_draw_state != 2)) {
        return;
    }
    joint = object->character_data->game_character->hand_locators[1];
    if (joint != -1 && object->character_model->points_of_interest[joint] != NULL) {
        *secondary = *&object->player.locator_matrices[joint].translation;
    }
}

void ReleaseForce(GAMEOBJECT *object, i32 mode) {
    switch (object->player.character_context) {
        case CHARACTER_CONTEXT_FORCE_PUSH: {
            GAMEOBJECT *target = object->player.force_target;
            if (target != NULL) {
                if (target->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED) {
                    target->player.character_context = CHARACTER_CONTEXT_NONE;
                    target->player.force_target = NULL;
                }
                object->player.force_target = NULL;
            }
            EndForce(object, mode);
            break;
        }
        case CHARACTER_CONTEXT_FORCE_DEFLECT:
            if (object->player.force_part != NULL) {
                u8 mask = (u8)(1 << object->player_slot);
                object->player.force_part->player_mask = (i8)((u8)object->player.force_part->player_mask & ~mask);
                if (object->player.force_part->player_mask == 0) {
                    object->player.force_part->player_mask = -1;
                }
                object->player.force_part->gravity = GameDeflectPartGravity;
                object->player.force_part = NULL;
            }
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            EndForce(object, mode);
            break;
        case CHARACTER_CONTEXT_FORCE:
            if (object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) {
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            }
            EndForce(object, mode);
            break;
    }
}

// from lb1 legogame/move_unk.cpp
// register-convention static (lightning_index in esi)
static void DrawLightningBolts(MoveObj *object, MoveObj *target, i32 lightning_index) {
    nuvec_s origins[2];
    nuvec_s target_position;
    nuvec_s reflected_origin;
    nuvec_s reflected_target;
    nuvec_s delta;
    f32 height;
    f32 distance;
    f32 plane;
    i32 random;
    i32 index;
    ForceLightning_Origin((gameobject_s *)object, &origins[0], &origins[1]);
    target_position.x = target->collision_position.x;
    target_position.z = target->collision_position.z;
    height = target->upper_y - target->lower_y;
    for (index = 0; index < 2; index++) {
        if ((f64)origins[index].y != 1000000000.0) {
            random = qrand();
            target_position.y = target->lower_y + height * 0.25 + (height * 0.5) * (random * (f64)(1.0f / 65535.0f));
            distance = NuVecDist(&target_position, &origins[index], &delta);
            NuLgtLaser(lightning_type, lightning_sizew[lightning_index], lightning_sizel[lightning_index],
                       lightning_sizewab[lightning_index], &origins[index], &delta, lightning_col[lightning_index],
                       lightning_endw[lightning_index], distance);
            PlaySfx("ForceLightningLp", &target->collision_position);
            if (object->reflection_active != 0 && object->reflection_enabled == 2) {
                reflected_origin = origins[index];
                reflected_target = target_position;
                if ((f64)WORLD->current_level->reflection_y != 2000000.0) {
                    plane = WORLD->current_level->reflection_y;
                } else {
                    plane = object->reflection_height;
                }
                reflected_origin.y = plane - (reflected_origin.y - plane);
                reflected_target.y = plane - (reflected_target.y - plane);
                distance = NuVecDist(&reflected_target, &reflected_origin, &delta);
                NuLgtLaser(lightning_type, lightning_sizew[1], lightning_sizel[1], lightning_sizewab[1], &reflected_origin, &delta,
                           lightning_col[1], lightning_endw[1], distance);
            }
        }
    }
}

void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha, void *unused);

static inline i32 ForceGlow_Dead(MoveObj *object) {
    if (object->dead != 0) {
        return 1;
    }
    return 0;
}
struct Unk0062bf20;
void Unk00609630_Init(Unk0062bf20 *p);
extern f32 ForceGlowTime;

// flags_1fc bit 7 as ForceGlowCode tests it
struct ForceGlowBits {
    char pad0[0x1fc];
    u32 b0 : 7;
    u32 b7 : 1;
};

extern f32 ForceGlowHoldDuration;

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

typedef numtx_s DrawMtx;
void FUN_00669ec0(nuvec_s *out, nuvec_s *v, DrawMtx *m);

struct MoveGlowTarget {
    u8 gap0[0x30 - 0x0];
    nuvec_s position;
    u8 gap3c[0x60 - 0x3c];
    f32 position_y;
    u8 gap64[0x80 - 0x64];
    f32 collision_x;
    u8 gap84[0x88 - 0x84];
    f32 collision_z;
    u8 gap8c[0xa8 - 0x8c];
    f32 origin_scale;
    u8 gapac[0x1dc - 0xac];
    f32 bounds_radius;
    f32 bounds_half_height;
    u8 gap1e4[0x1488 - 0x1e4];
    f32 character_bottom;
    f32 character_top;
};

MoveGlowTarget *FUN_00609670(MoveObj *object);
static f32 rocket_lock_distance = 1.0f;

// PART view for BobaRocket_Move (LB1 PART is 0x250 bytes, saga-pc's 0x220:
// fields from rotation_x on sit 4 bytes later).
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

void PartRandomizeSeedsUnk(char *p);
extern i16 id_CLONEWALKER;
extern i16 id_ATST;
extern i16 id_ATST_LOWRES;

struct Unk004cb560Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unk004cb560Obj {
    u8 pad0[0x10f0 - 0x0];
    u32 pos[3];
    u32 dir[3];
    u8 pad1108[0x1138 - 0x1108];
    Unk004cb560Src *area;
    u8 pad113c[0x1288 - 0x113c];
    u32 flags;
};

extern u32 g_unk00933134;
struct GAMEMESSAGE_s;
i32 FindGameMsgs(i32 type, i32 clear, i32 player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
extern i16 id_ATAT;

struct MoveUnk4cc880Obj {
    void Update();
};

struct MoveUnk4cc9f0Obj {
    void Update();
};

f32 g_unk00916734 = 0.85f;
f32 GameDeflectPartGravity = -2.5f;

struct CanFireBolt_004cb680 {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xbc - 0x38];
    i16 type_id; // 0xbc
    u8 padbe[0xef - 0xbe];
    i8 bolt_id; // 0xef
};

struct GAMEMESSAGE_004cc0d0 {
    u8 pad0[0xf4];
    u8 red;   // 0xf4
    u8 green; // 0xf5
    u8 blue;  // 0xf6
    u8 alpha; // 0xf7
    u8 padf8[0x102 - 0xf8];
    u8 type; // 0x102
    u8 pad103[0x110 - 0x103];
    void (*update)(void *message); // 0x110
};
struct CABLE_s;
extern f32 g_unk00908388;
extern f32 AreaPickupScale;
extern i32 g_unk009b5598;
extern i16 id_batbike;
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags);
GAMEOBJECT *FUN_004159f0(GAMEOBJECT *object, nuvec_s *position, f32 range);
void FUN_00502240(void *message);
extern i32 g_unk009c4680;
extern void *g_unk009c3a7c;
extern i16 id_jawa;
extern i16 id_battledroid_security;
extern i16 id_pkdroid;
extern i16 id_pitdroid;
extern f32 CombatReactionHorizontalScale;
extern f32 CombatReactionVerticalScale;
static f32 ForcePushDuration = 0.8f;
static f32 ForcePushStrongDuration = 1.2f;
static f32 ForcePushMindTrickDuration = 0.4f;
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 priority, f32 a, f32 b, f32 c);
void SetFlicker(GameObject_s *object, f32 duration);
void FUN_00595ae0(MoveObj *object);
i32 FUN_00437b50(MoveObj *object, f32 duration, void *source);

// from lb1 batman/move_unk.cpp
static void ForcePushCode(MoveObj *object, i32 held) {
    MoveObj *initial_target;
    MoveObj *target;
    f32 remaining;
    if (object->character_context == 0x1b) {
        AlertSurroundingCreatures((gameobject_s *)object, &object->collision_position);
        if (object->pad->wbits.forced_flag) {
            held = 1;
        }
        object->flags_e20 |= 0x80000;
        initial_target = object->force_target;
        if (initial_target != NULL) {
            if (initial_target->character_context == 0xf || initial_target->character_context == 0x68) {
                object->force_target = NULL;
                EndForce((GAMEOBJECT *)object, 0);
            } else if (!initial_target->b1fc.in_use || !initial_target->b1fc.character || initial_target->dead != 0) {
                object->force_target = NULL;
            } else if (!object->e20.take_over && !object->e20.highlight_only && initial_target->character_context != 0x1c) {
                object->force_target = NULL;
                EndForce((GAMEOBJECT *)object, 0);
            }
        }
        if (object->force_target != NULL) {
            target = object->force_target;
            SetObjAsHeadTarget((GameObject_s *)object, (GameObject_s *)target, 3, 1.0f, 0.0f, 0.0f);
            SetObjAsHeadTarget((GameObject_s *)target, (GameObject_s *)object, 3, 1.0f, 0.0f, 0.0f);
            if (object->e20.highlight_only) {
                object->glow.glow_pending = target;
                object->glow.glow_pending_kind = 2;
                if (object->glow.glow_pending != NULL && object->e20.lightning) {
                    DrawLightningBolts(object, target, 0);
                }
            } else {
                f32 duration;
                i32 throw_target;
                if (target != NULL) {
                    NewRumble(target->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.4f), 0);
                    if (object->e20.lightning) {
                        DrawLightningBolts(object, target, 1);
                    }
                }
                object->glow.glow_pending = target;
                object->glow.glow_pending_kind = 2;
                if (target->character_context != 0x1c || (target->character_data->model_flags & 0x20) != 0 ||
                    target->model->data->anims[target->context_animation] == 0 ||
                    CurrentAnim((ANIMPACKET *)&target->anim_packet) == target->context_animation) {
                    object->context_timer = object->context_timer + FRAMETIME;
                }
                NewRumble(object->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.4f), 0);
                if (object->e20.take_over) {
                    duration = ForcePushMindTrickDuration;
                } else if (object->e20.choke || object->e20.lightning) {
                    duration = ForcePushStrongDuration;
                } else {
                    duration = ForcePushDuration;
                }
                throw_target = 0;
                object->context_phase = 0;
                if (object->b1fc.player && (object->flags_1f8_word & 0x40000) == 0 && g_unk009c4680 != 0 && !target->b1fc.player &&
                    object->context_timer >= (f64)0.2f && object->pad->input_magnitude > 0.0f &&
                    (!object->e20.lightning || (target->character_data->config->flags_13c & 0x4000) == 0) &&
                    (object->e20.choke || object->e20.lightning)) {
                    i32 difference;
                    object->context_phase = 1;
                    object->external_force_x = NuSinApprox(object->facing_angle) * 0.5 + object->position.x;
                    object->external_force_y = (object->f188 - object->f17c) * 0.75 + object->f17c;
                    object->external_force_z = NuCosApprox(object->facing_angle) * 0.5 + object->position.z;
                    difference = RotDiff(GamePad_InputAngle((GAMEOBJECT *)object, (GAMEPAD *)object->pad),
                                         NuAtan2D(target->position.x - object->position.x, target->position.z - object->position.z));
                    if (abs(difference) < 0xaaa) {
                        throw_target = 1;
                    } else if (object->context_timer >= duration - (f64)0.3f) {
                        object->context_timer = duration - (f64)0.3f;
                    }
                }
                if (object->context_timer >= duration ||
                    (!object->e20.choke && !object->e20.lightning && !object->e20.take_over && object->context_timer >= (f64)0.2f &&
                     initial_target->contact_count != 0 && MoveFabs(initial_target->contact_normal_y) < NuSinApprox(0x6aaa))) {
                    if (throw_target != 0) {
                        i32 angle;
                        f32 speed;
                        object->context_id = -1;
                        object->force_target = NULL;
                        object->pad->wbits.forced_flag = 0;
                        object->force_action_target = NULL;
                        target->force_target = NULL;
                        EndForce((GAMEOBJECT *)target, 0);
                        if (throw_target == 1) {
                            PlaySfx("JForcePush", &object->collision_position);
                            KillRumble((GAMEOBJECT *)object);
                            FUN_00595ae0(target);
                            GameCam_NewShake(NULL, 0.75f, 0.75f, 1.0f);
                            target->character_context = 0x5f;
                            if (target->model->data->anims[0xb9] != 0) {
                                target->context_animation = 0xb9;
                                ResetAnimPacket((ANIMPACKET *)&target->anim_packet, -1);
                            } else if (target->model->data->anims[0x5] != 0) {
                                target->context_animation = 5;
                            }
                            target->current_hp = 1;
                            target->context_timer = 0.0f;
                            target->context_duration = 2.0f;
                            angle = NuAtan2D(target->collision_position.x - object->collision_position.x,
                                             target->collision_position.z - object->collision_position.z);
                            speed = (qrand() * (f64)(1.0f / 65535.0f) * 0.4f + 0.8f) * CombatReactionHorizontalScale;
                            target->external_force_x = NuSinApprox(angle) * speed;
                            target->external_force_z = NuCosApprox(angle) * speed;
                            target->v9e4.b9 = 0;
                            target->velocity_y = (qrand() * (f64)(1.0f / 65535.0f) * 0.4f + 0.8f) * CombatReactionVerticalScale;
                            if (object->player_index != 0 && object->player_index != 1) {
                                target->hit_variant = -1;
                            } else {
                                target->hit_variant = object->player_index;
                            }
                            SetFlicker((GameObject_s *)target, 0.4f);
                        }
                    } else {
                        if (!object->e20.take_over && target->character_id != id_GONKDROID &&
                            ((target->character_data->model_flags & 0x10) == 0 || target->max_hitpoints <= 1)) {
                            i32 immune =
                                FreePlay != 0 && object->e20.lightning && (target->character_data->config->flags_13c & 0x4000) != 0 ? 1 : 0;
                            i32 damage;
                            if (immune != 0) {
                                damage = 0;
                            } else {
                                damage = 1;
                                if (target->player_index == -1) {
                                    damage = target->current_hp;
                                }
                            }
                            if (ObjHitObj((GAMEOBJECT *)object, (GAMEOBJECT *)target, damage,
                                          WORLD->current_level == g_unk009c3a7c && (object->flags_1f8_word & 0x400) != 0 ? 1 : 0, 0,
                                          1) != 2 &&
                                object->e20.choke && immune == 0) {
                                target->fall_animation_timer = 0.2f;
                            }
                            {
                                MoveObj *cleanup_target = object->force_target;
                                if (cleanup_target != NULL) {
                                    cleanup_target->force_target = NULL;
                                    EndForce((GAMEOBJECT *)cleanup_target, 0);
                                }
                            }
                            object->force_target = NULL;
                            object->pad->wbits.forced_flag = 0;
                            object->force_action_target = NULL;
                        } else {
                            if (object->e20.take_over) {
                                if (FUN_00437b50(target, 5.0f, NULL) != 0) {
                                    target->action_movement_state = 1;
                                    target->context_hover_target_y = qrand() * (f64)(1.0f / 65535.0f) * 0.3f + 0.2f;
                                    if (target->character_id == id_jawa) {
                                        PlaySfx("Jawa_Dizzy", &target->collision_position);
                                    }
                                }
                            } else {
                                FUN_00437b50(target, g_unk009354c4, NULL);
                            }
                            NewBuzz(object->pad->bound_pad, 0.1f, 0);
                            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
                        }
                    }
                    object->context_duration = 0.0f;
                    GameCam_HitJudder();
                }
            }
        }
        if (object->context_duration >= (f64)0.2f && held != 0 && object->force_target != NULL) {
            remaining = object->context_duration - FRAMETIME;
            object->context_duration = remaining;
            if (remaining <= (f64)0.2f) {
                object->context_duration = 0.2f;
            }
        } else if ((object->flags_1f8_word & 0x40000) == 0) {
            remaining = object->context_duration - FRAMETIME;
            object->context_duration = remaining;
            if (remaining <= 0.0f) {
                target = object->force_target;
                if (object->context_timer >= (f64)0.4f && target != NULL && target->b1fc.in_use && target->dead == 0 &&
                    (*((u8 *)target->character_data->config + 0x1a0) == 4 || target->character_id == id_battledroid_security ||
                     target->character_id == id_GONKDROID || target->character_id == id_pkdroid || target->character_id == id_pitdroid)) {
                    FUN_00437b50(target, g_unk009354c4 * 0.5, NULL);
                    NewRumble(object->pad->bound_pad, 0.5f, 0);
                }
                FUN_004c5b50((GameObject_s *)object, 0);
                if (object->e20.choke && target != NULL) {
                    target->fall_animation_timer = 0.2f;
                }
            }
        }
    }
}

struct FORCEPUSHOBJ_s;
extern AREADATA_s *g_unk009c3ca0;

// from lb1 batman/move_unk.cpp
void FindForcePushTarget(FORCEPUSHOBJ_s *push_object, i32 activate, i32 target_filter) {
    GAMEOBJECT *object = (GAMEOBJECT *)push_object;
    i32 second_style;
    GAMEOBJECT *best;
    i32 selected_second;
    i32 choke_style;
    i32 selected_direct;
    i32 selected_choke;
    f32 best_distance;
    i32 index;
    u32 candidate_flags;
    i32 super_weirdo;
    nuvec_s delta;
    i32 candidate_choke;
    i32 candidate_direct;
    i32 candidate_second;
    GAMEOBJECT *candidate;
    f32 distance;

    if (object->player.character_context == 0x1b || (object->player.flags_e20 & 0x80000) != 0 ||
        (object->player_index != -1 && MiniCutCam != 0) || (object->player.flags_e20 & 0x2000000) != 0) {
        return;
    }

    if (object->player.pad->forced) {
        activate = 1;
    }
    if (!(object->flags_1fc_word & 0x80) && object->player.pad->forced == 0) {
        return;
    }
    if (object->ground_flags == 0) {
        return;
    }
    if (object->player.character_context != -1 && !NetCharMatches((NetCharView *)object, 0x1b) &&
        (((CInfoEntry *)CInfo)[object->player.character_context].flags & 4) == 0 && object->player.character_context != 6 &&
        object->player.character_context != 7) {
        return;
    }

    choke_style = object->character_data->game_character->flags_090 & 2;
    second_style = object->character_data->game_character->flags_090 & 4;

    if ((object->player.pad->runtime_flags & 0x10) != 0 && object->player.force_action_target != NULL) {
        best = (GAMEOBJECT *)object->player.force_action_target;
        candidate_direct = 0;
        candidate_choke = choke_style;
        candidate_second = second_style;
        if (choke_style == 0 && object->character_data->game_character->hover_fall_mode == 0xc &&
            (object->character_data->model_flags & 8) != 0 && best->id == g_unk009087b8) {
            candidate_choke = 1;
        }
        if ((best->character_data->model_flags & 0x10) == 0 && (best->character_data->game_character->flags_090 & 0x40) != 0 &&
            best->character_model->model_data_b[0x41] != NULL) {
            candidate_direct = 1;
        } else if (candidate_choke == 0 && candidate_second == 0) {
            if ((best->character_data->model_flags & 0x10) == 0 && best->character_model->model_data_b[0x41] != NULL) {
                candidate_direct = 1;
            } else if (best->character_model->model_data_b[0x2b] == NULL &&
                       ((best->character_data->model_flags & 0x10) == 0 || best->character_model->model_data_b[0x5] == NULL)) {
                return;
            }
        } else if (candidate_second != 0) {
            if (best->character_model->model_data_b[0x54] == NULL) {
                if ((best->character_data->model_flags & 0x10) == 0) {
                    return;
                }
                candidate_direct = 0;
                candidate_second = 0;
                candidate_choke = 0;
            }
        } else if (best->character_model->model_data_b[0x53] == NULL) {
            if ((best->character_data->model_flags & 0x10) == 0) {
                return;
            }
            candidate_direct = 0;
            candidate_second = 0;
            candidate_choke = 0;
        }
        selected_direct = candidate_direct;
        selected_second = candidate_second;
        selected_choke = candidate_choke;
    } else {
        super_weirdo = SuperWeirdo(object);
        if (super_weirdo != 0) {
            if (qrand() < 0x8000) {
                choke_style = 1;
                second_style = 0;
            } else {
                choke_style = 0;
                second_style = 1;
            }
        }

        best_distance = 1.5625f;
        candidate = Obj;
        best = NULL;
        selected_choke = 0;
        selected_second = 0;
        selected_direct = 0;
        for (index = 0; index < HIGHGAMEOBJECT; index++, ++candidate) {
            if ((candidate->flags_1fc_word & 1) == 0 || candidate == object || (candidate->flags_1fc_word & 0x1000) == 0 ||
                candidate->dead != 0 || candidate->model_draw_result == 0 || candidate->player.character_context == 0x39 ||
                candidate->player.character_context == 0x3c || candidate->player.character_context == 0x3b ||
                candidate->player.character_context == 0x17 || candidate->player.character_context == 0x41 ||
                candidate->player.character_context == 0xf || candidate->player.character_context == 0x68 ||
                candidate->player.character_context == 0x47 || candidate->player.character_context == 0x46 ||
                candidate->player.character_context == 0x6b || candidate->player.character_context == 0x6c) {
                continue;
            }
            candidate_flags = candidate->character_data->game_character->flags_090;
            if ((candidate_flags & 0x8000) != 0 || (((CInfoEntry *)CInfo)[candidate->player.character_context].flags & 0x8000) != 0 ||
                (candidate->character_data->game_character->flags_094 & 0x800) != 0 || (candidate->flags_ef0 & 0x1000000) != 0 ||
                (candidate->flags_ef0 & 0x40) != 0) {
                continue;
            }
            i16 id = candidate->id;
            if (WORLD->area != NULL && WORLD->area == (area_data_s *)g_unk009c3ca0 &&
                ((candidate->portal_flags & 0x20000000) != 0 || candidate->player_index != -1)) {
                continue;
            }
            if (id == g_unk009087b0) {
                continue;
            }
            if (target_filter == 1) {
                if (candidate->player_index != -1) {
                    continue;
                }
                if ((candidate->flags_1f8 & 5) != 0 &&
                    (((u64)1 << candidate->object_id) & WORLD->object_sys->line_of_sight[object->object_id]) == 0) {
                    continue;
                }
            } else if (target_filter == 2 && candidate->player_index == -1) {
                continue;
            }
            if ((candidate->portal_flags & 0x20000000) != 0) {
                continue;
            }

            candidate_choke = choke_style;
            candidate_second = second_style;
            candidate_direct = 0;
            if (choke_style == 0 && object->character_data->game_character->hover_fall_mode == 0xc &&
                (object->character_data->model_flags & 8) != 0 && id == g_unk009087b8) {
                candidate_choke = 1;
            }
            if ((candidate->character_data->model_flags & 0x10) == 0 && (candidate_flags & 0x40) != 0 &&
                candidate->character_model->model_data_b[0x41] != NULL) {
                candidate_direct = 1;
            } else if (candidate_choke == 0 && candidate_second == 0) {
                if ((candidate->character_data->model_flags & 0x10) == 0 && candidate->character_model->model_data_b[0x41] != NULL) {
                    candidate_direct = 1;
                } else if (candidate->character_model->model_data_b[0x2b] == NULL) {
                    if ((candidate->character_data->model_flags & 0x10) == 0 || candidate->character_model->model_data_b[0x5] == NULL) {
                        continue;
                    }
                }
            } else if (super_weirdo != 0 && qrand() < 0x8000 && (candidate->character_data->model_flags & 0x10) == 0 &&
                       candidate->character_model->model_data_b[0x41] != NULL) {
                candidate_direct = 1;
            } else if (candidate_second != 0) {
                if (candidate->character_model->model_data_b[0x54] == NULL) {
                    if ((candidate->character_data->model_flags & 0x10) == 0) {
                        continue;
                    }
                    candidate_direct = 0;
                    candidate_second = 0;
                    candidate_choke = 0;
                }
            } else if (candidate->character_model->model_data_b[0x53] == NULL) {
                if ((candidate->character_data->model_flags & 0x10) == 0) {
                    continue;
                }
                candidate_direct = 0;
                candidate_second = 0;
                candidate_choke = 0;
            }

            distance = NuVecDistSqr(&object->collision_position, &candidate->collision_position, &delta);
            if (candidate->id == id_ATST) {
                distance *= 0.33333334f;
            }
            if (distance < best_distance) {
                if (delta.x * object->facing_direction.x + delta.z * object->facing_direction.z < 0.0) {
                    best_distance = distance;
                    best = candidate;
                    selected_direct = candidate_direct;
                    selected_second = candidate_second;
                    selected_choke = candidate_choke;
                }
            }
        }
    }
    if (best != NULL && best->player.character_context != 0xf && best->player.character_context != 0x68) {
        object->player.flags_e20 |= 0x80000;
        object->player.glow_pending = best;
        object->player.glow_pending_kind = 2;
        SetObjAsHeadTarget((GameObject_s *)object, (GameObject_s *)best, 3, 1.0f, 0.0f, 0.0f);
        if (activate == 0 && !NetCharMatches((NetCharView *)object, 0x1b)) {
            return;
        }

        object->player.context_timer = 0.0f;
        object->player.force_target = best;
        object->player.context_duration = 0.3f;
        object->player.character_context = 0x1b;
        object->player.context_phase = 0;
        GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        object->player.flags_e20 &= ~0x380;
        if (selected_direct != 0) {
            object->player.flags_e20 |= 0x200;
        } else if (selected_choke != 0 || selected_second != 0) {
            object->player.flags_e20 |= 0x80;
            if (selected_second != 0) {
                object->player.flags_e20 |= 0x100;
            }
        }

        if ((object->player.flags_e20 & 0x400) == 0) {
            FaceOpponent(object, NULL);
            if ((object->player.flags_e20 & 0x200) != 0) {
                PlaySfx("ForceMindTrick", &object->collision_position);
            } else {
                u32 activation_flags;
                Player_ClearContext(best, 1);
                Player_ResetContexts((PLAYERPACKET *)best);
                activation_flags = object->player.flags_e20;
                if ((activation_flags & 0x100) != 0) {
                    best->player.context_animation = 0x54;
                    best->player.action_movement_state = 2;
                } else if ((activation_flags & 0x80) != 0) {
                    PlaySfx("ForceChokeCrunch", &best->collision_position);
                    best->player.context_animation = 0x53;
                    best->player.action_movement_state = 3;
                } else {
                    if (best->character_model->model_data_b[0x2b] == NULL && best->character_model->model_data_b[0x5] != NULL) {
                        best->player.context_animation = 5;
                    } else {
                        best->player.context_animation = 0x2b;
                    }
                    best->player.action_movement_state = 0;
                    if ((object->flags_1fc_word & 0x80) && Cheat_IsOn(&g_unk009099e8[20])) {
                        best->player.action_movement_state = 4;
                    }
                }
                best->player.force_target = object;
                best->player.character_context = 0x1c;
                FastWeaponIn(best, 0);
                FaceOpponent(best, NULL);
            }
        }
        PlaySfx("JForcePush", &object->collision_position);
        PlayGruntSfx(best);
    }
}

static i32 ForcePushEligible(GAMEOBJECT *candidate, GAMEOBJECT *object, GAMEOBJECT *source) {
    PLAYERCHARACTERCONFIG *character;
    if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        candidate->dead != 0 || candidate == object || candidate == source || candidate->player_index != -1 ||
        (candidate->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(candidate) != 0 ||
        (candidate->character_data->model_flags & (CHARACTER_MODEL_DROID | CHARACTER_MODEL_VEHICLE | CHARACTER_MODEL_MINIKIT)) != 0x10) {
        return 0;
    }
    character = candidate->character_data->game_character;
    if ((character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    return ((character->flags_094 >> 11) & 1) == 0;
}

// from lb1 batman/move_unk.cpp
static void ForcePushed_MoveCode(GAMEOBJECT *object) {
    GAMEOBJECT *source;
    i32 angle;
    if (object->player.character_context != CHARACTER_CONTEXT_FORCE_PUSHED) {
        return;
    }
    source = object->player.force_target;
    if (source == NULL || source->player.character_context != CHARACTER_CONTEXT_FORCE_PUSH || (source->player.flags_e20 & 0x100) != 0 ||
        (object->player.flags_e20 & 0x80) != 0 || (object->player.flags_e20 & 0x200) != 0) {
        return;
    }
    if (object->player.action_movement_state == 4 && Cheat_IsOn((i32)&g_unk009099e8[20])) {
        if ((U64_PAIR(source->collision_identity_mask) & U64_PAIR(object->collision_contact_mask)) != 0) {
            angle = (u16)NuAtan2D(source->collision_position.x - object->collision_position.x,
                                  source->collision_position.z - object->collision_position.z);
            g_unk00acc2d8 = &angle;
            if (ObjHitObj(NULL, object, -1, 0, 0, 1) == 2) {
                NewRumble(source->player.pad->bound_pad, 0.5f, 0);
                NewBuzz(source->player.pad->bound_pad, 0.1f, 0);
                GameCam_HitJudder();
            }
        }
    } else if (g_unk009c4684 != 0) {
        GAMEOBJECT *target = Obj;
        i32 index;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, ++target) {
            if (!ForcePushEligible(target, object, source)) {
                continue;
            }
            if (target->id == id_GONKDROID && target->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                continue;
            }
            if ((U64_PAIR(target->collision_identity_mask) & U64_PAIR(object->collision_contact_mask)) == 0) {
                continue;
            }
            if (target->id == id_GONKDROID) {
                DeactivatePlayer(target, g_unk009354c4, NULL);
            } else {
                angle = (u16)NuAtan2D(target->collision_position.x - object->collision_position.x,
                                      target->collision_position.z - object->collision_position.z);
                g_unk00acc2d8 = &angle;
                if (ObjHitObj(NULL, target, -1, 0, 0, 1) != 2) {
                    continue;
                }
                if ((source->player_slot == 0 || source->player_slot == 1) && (i8)target->player_slot == -1 && Arcade != 0) {
                    Arcade_AIKilled((i8)source->player_slot);
                }
            }
            NewRumble(source->player.pad->bound_pad, 0.5f, 0);
            NewBuzz(source->player.pad->bound_pad, 0.1f, 0);
            GameCam_HitJudder();
        }
    }
}

extern "C" i32 ForcePushed_SetTargetMom(GAMEOBJECT *object, f32 *seek_rate) {
    GAMEOBJECT *source = object->player.force_target;
    GAMEOBJECT *nearest;
    f32 candidate_distance;
    nuvec_s vectors[2];
    GAMEOBJECT *candidate;
    f32 distance_squared;
    i32 index;
    u16 angle;
    if (source != NULL) {
        if (!((source->player.flags_e20 & APIOBJECT_FORCE_CHOKE) != 0 || (source->player.flags_e20 & APIOBJECT_FORCE_LIGHTNING) != 0)) {
            if (object->player.action_movement_state == 4 && Cheat_IsOn((i32)&g_unk009099e8[CHEAT_FORCEPULL])) {
                angle = NuAtan2D(object->collision_position.x - source->collision_position.x,
                                 object->collision_position.z - source->collision_position.z);
                object->target_velocity.x = -NuSinApprox(angle) * ForcePush_Speed;
                object->target_velocity.z = -NuCosApprox(angle) * ForcePush_Speed;
                return 0;
            }
            if (g_unk009c4684 != 0 && (object->flags_1fc & 0x80) == 0 && (source->player.flags_e20 & 0x300) == 0 &&
                (source->player.flags_e20 & 0x80) == 0) {
                nearest = NULL;
                distance_squared = 2.25f;
                vectors[1].x = object->position.x - source->position.x;
                vectors[1].z = object->position.z - source->position.z;
                candidate = Obj;
                for (index = 0; index < HIGHGAMEOBJECT; ++index, ++candidate) {
                    if (!ForcePushEligible(candidate, object, source) || candidate->id == id_GONKDROID ||
                        candidate->collision_min.y > object->collision_max.y || candidate->collision_max.y < object->collision_min.y) {
                        continue;
                    }
                    vectors->x = candidate->position.x - object->position.x;
                    vectors->z = candidate->position.z - object->position.z;
                    if (!(vectors[1].x * vectors->x + vectors[1].z * vectors->z < 0.0)) {
                        candidate_distance = vectors->z * vectors->z + vectors->x * vectors->x;
                        if (candidate_distance < distance_squared) {
                            distance_squared = candidate_distance;
                            nearest = candidate;
                        }
                    }
                }
                if (nearest != NULL) {
                    angle = NuAtan2D(nearest->collision_position.x - object->collision_position.x,
                                     nearest->collision_position.z - object->collision_position.z);
                    object->target_velocity.x = NuSinApprox(angle) * ForcePush_Speed;
                    object->target_velocity.z = NuCosApprox(angle) * ForcePush_Speed;
                    return 0;
                }
            }
            angle = NuAtan2D(object->collision_position.x - source->collision_position.x,
                             object->collision_position.z - source->collision_position.z);
            object->target_velocity.x = NuSinApprox(angle) * ForcePush_Speed;
            object->target_velocity.z = NuCosApprox(angle) * ForcePush_Speed;

        } else {
            object->target_velocity.x = object->target_velocity.z = 0.0f;
            if (source->player.character_context == CHARACTER_CONTEXT_FORCE_PUSH && source->player.context_phase == 1) {
                vectors[1].x = source->player.external_force.x;
                vectors[1].y = source->player.external_force.y - object->character_bottom * object->origin_scale;
                vectors[1].z = source->player.external_force.z;
                distance_squared = NuVecDistSqr(&vectors[1], &object->position, &vectors[0]);
                if (!(distance_squared < (f32)(0.1f * 0.1f))) {
                    distance_squared = distance_squared < 0.2f * 0.2f ? (f32)((NuFsqrt(distance_squared) - 0.1f) / 0.1f) : 1.0f;
                    if (distance_squared > 0.0f) {
                        NuVecNorm(&vectors[0], &vectors[0]);
                        NuVecScale(&object->target_velocity, &vectors[0], 1.0f);
                    }
                }
                *seek_rate = 20.0f;
                return 1;
            }
        }
    } else {
        object->target_velocity.x = object->target_velocity.z = 0.0f;
    }
    return 0;
}

// from lb1 legogame/move_unk.cpp
i32 Move_FaceTarget(MvFaceObj *o) {
    GameObject_s *t = o->p994;
    if (t != 0 && t->character_context == 0x1b && !(t->flags1288 & 0x80) && !(t->flags1288 & 0x300) && (o->f68 != 0.0f || o->f70 != 0.0f)) {
        o->f5a = (u16)(NuAtan2D(o->f68, o->f70) + 0x8000);
        if (o->b9df == 4 && Cheat_IsOn((i32)&g_unk009099e8[CHEAT_FORCEPULL])) {
            o->f5a += 0x8000;
        }
        return 0;
    }
    FaceOpponent((gameobject_s *)o, 0);
    return 0;
}

// from lb1 legogame/move_unk.cpp
// build)
i32 ForcePushed_SuperPush_Occurring(GAMEOBJECT *first, GAMEOBJECT *second) {
    GAMEOBJECT *source;
    if (first->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED) {
        if (first->player.action_movement_state == 0) {
            source = first->player.force_target;
            if (source != NULL && source->player.character_context == CHARACTER_CONTEXT_FORCE_PUSH &&
                (source->player.flags_e20 & (APIOBJECT_FORCE_LIGHTNING | APIOBJECT_FORCE_TAKE_OVER)) == 0 &&
                (source->player.flags_e20 & APIOBJECT_FORCE_CHOKE) == 0 && second->id != id_GONKDROID &&
                ForcePushEligible(second, first, source) != 0) {
                return 1;
            }
        }
    } else if (second->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED && second->player.action_movement_state == 0) {
        source = second->player.force_target;
        if (source != NULL && source->player.character_context == CHARACTER_CONTEXT_FORCE_PUSH &&
            (source->player.flags_e20 & (APIOBJECT_FORCE_LIGHTNING | APIOBJECT_FORCE_TAKE_OVER)) == 0 &&
            (source->player.flags_e20 & APIOBJECT_FORCE_CHOKE) == 0 && first->id != id_GONKDROID &&
            ForcePushEligible(first, second, source) != 0) {
            return 1;
        }
    }
    return 0;
}

static void ForceThrowCode(GAMEOBJECT *object, i32 pressed) {
    f32 distance = 1.0e9f;
    PART *part;
    if (object->player.character_context == 0x12) {
        f32 previous;
        f32 remaining;
        f32 speed;
        f32 gravity;
        GIZFORCE *force;
        AlertSurroundingCreatures(object, &object->collision_position);
        if (object->character_model->action_animations[(i16)object->player.context_animation] != 0 &&
            CurrentAnim(&object->anim_packet) != (i16)object->player.context_animation) {
            return;
        }
        previous = object->player.context_timer;
        remaining = object->player.context_timer - FRAMETIME;
        object->player.context_timer = remaining;
        if (remaining <= 0.0f) {
            object->player.character_context = -1;
            object->gizforce_target = NULL;
            return;
        }
        NewRumble(object->player.pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5), 0);
        part = (PART *)object->player.grapple;
        if (part != NULL) {
            if ((part->active & 1) != 0) {
                object->player.force_heading = (u16)NuAtan2D(part->position.x - object->position.x, part->position.z - object->position.z);
                SetHeadTarget(object, &((PART *)object->player.grapple)->position, 3, 1.0f, 0.0f, 0.0f);
            } else {
                object->player.character_context = -1;
            }
        } else {
            force = object->gizforce_target;
            if (force != NULL) {
                if ((object->player.context_variant_flags & 0x40) != 0) {
                    object->player.flags_e20 |= 0x80000;
                    if (force->anim_set != NULL && force->anim_set->object_count == 1) {
                        part = (PART *)FindPartBySpecial(&force->anim_set->objects->special);
                        if (part != NULL) {
                            object->player.glow_pending = part;
                            object->player.glow_pending_kind = 3;
                            SetHeadTarget(object, &part->position, 3, 1.0f, 0.0f, 0.0f);
                            object->player.force_heading =
                                (u16)NuAtan2D(part->position.x - object->position.x, part->position.z - object->position.z);
                            object->player.glow_object = object->player.glow_pending;
                            object->player.glow_kind = object->player.glow_pending_kind;
                        }
                    }
                } else {
                    FUN_004c5530((JObj *)object, (JForce *)force, (u8 *)object->gizforce_target_object);
                    object->player.force_heading = GizForces_AngleToForce(&object->position, object->gizforce_target);
                }
            }
        }
        if (!(previous > 1.0f) || !(object->player.context_timer <= 1.0f)) {
            return;
        }
        speed = ForceThrowSpeed;
        gravity = GameDeflectPartGravity;
        object->player.grapple = GizForce_Throw(object, object->gizforce_target, speed, gravity, 1);
        object->player.context_variant_flags |= 0x40;
        return;
    }
    if (pressed == 0 && (object->player.pad->runtime_flags & 4) == 0) {
        return;
    }
    if ((object->flags_1fc & 0x80) != 0) {
        FUN_00487c50((GIZFORCESYS_s *)WORLD->giz_force_sys, (GameObject_s *)object);
    }
    if (object->gizforce_target == NULL || (object->gizforce_target->config_flags & 0x80) == 0) {
        return;
    }
    object->player.character_context = 0x12;
    object->player.context_animation = 0x27;
    if (object->character_model->action_animations[0x27] == 0) {
        object->player.context_animation = 0xb;
    }
    object->player.context_variant_flags &= ~0x40;
    object->player.context_timer = 2.0f;
    object->player.grapple = NULL;
    object->player.force_throw_target = NULL;
    {
        i32 i;
        for (i = 0; i < 8; ++i) {
            GAMEOBJECT *player = Player[i];
            f32 next;
            if (player == NULL || (player->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 ||
                (player->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 || player->dead != 0 ||
                (player->character_data->model_flags & 0x80000) != 0) {
                continue;
            }
            next = NuVecDistSqr(&object->position, &player->position, NULL);
            if (object->player.force_throw_target != NULL) {
                if (((object->flags_1fc & 0x80) != 0 || (object->player.force_throw_target->flags_1fc & 0x80) == 0) && next < distance) {
                    object->player.force_throw_target = Player[i];
                    distance = next;
                }
            } else {
                object->player.force_throw_target = Player[i];
                distance = next;
            }
        }
    }
    NewRumble(object->player.pad->bound_pad, 0.6f, 0);
    object->gizforce_target->using_object = object;
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    object->player.force_heading = GizForces_AngleToForce(&object->position, object->gizforce_target);
    if (object->flags_1fc & 0x80) {
        Hint_SetComplete(0x259);
    }
}

void ResetForceBack() {
    ForceBackObj = NULL;
    ForceBackPos = NULL;
}

void SetForceBack(GAMEOBJECT *object, NUVEC *position, f32 radius, i32 type) {
    ForceBackObj = object;
    ForceBackPos = object != NULL ? &object->collision_position : position;
    ForceBackRadius = radius;
    ForceBackRadius2 = radius * radius;
    ForceBackType = type;
}

void DrawForceBackEffect(nuhspecial_s *special) {
    if (special == NULL || !NuSpecialExistsFn(special)) {
        return;
    }
    if (ForceBackObj != NULL && ForceBackType != 3) {
        NUMTX matrix;
        NUVEC position;
        NUVEC scale;
        NuSpecialSetVisibility(special, 1);
        matrix = *NuSpecialGetDrawMtx(special);
        position.x = ForceBackObj->lower_position.x;
        position.y = 0.005f + ForceBackObj->floor_height;
        position.z = ForceBackObj->lower_position.z;
        scale.x = scale.y = scale.z = ForceBackRadius;
        NuMtxSetTranslation(&matrix, &position);
        NuMtxPreScale(&matrix, &scale);
        NuSpecialSetDrawMtx(special, &matrix);
        NuSpecialUpdate(special);
    } else {
        NuSpecialSetVisibility(special, 0);
    }
}

// from lb1 batman/move_unk.cpp
extern "C" void ForcedBackCode(GAMEOBJECT *object) {
    f32 radius;
    f32 distance;
    if (ForceBackPos != NULL && (object->flags_ef0 & 0x40000000) == 0) {
        distance = NuVecDistSqr(&object->collision_position, ForceBackPos, NULL);
    } else {
        distance = 1000000.0f;
    }
    if (object->player.character_context == 0x22) {
        object->player.context_hover_target_y += FRAMETIME;
        if (object->player.context_timer > 0.0f) {
            object->player.context_timer -= FRAMETIME;
            if (object->player.context_timer < 0.0f) {
                object->player.context_timer = 0.0f;
            }
        }
        if (ForceBackPos == NULL || distance > (radius = ForceBackRadius + (f64)0.2f) * radius) {
            if (object->player.context_timer <= 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                object->flags_ef0 &= ~0x8000000;
                object->player.ground_contact_grace_timer = 0.0f;
                object->player.flags_e24 |= 0x1000;
            }
        } else if (ForceBackType == 4 && object->player.context_timer < (f64)0.2f) {
            object->player.context_timer = 0.2f;
        }
        if (ForceBackType == 2) {
            AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[114].effect, &object->collision_position, 0x32, FRAMETIME, 0,
                                              0, NULL);
        }
        NewRumble(object->player.pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.6f), 0);
    } else if (ForceBackPos != NULL && object != ForceBackObj &&
               (ForceBackType != 2 || (object->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) &&
               (ForceBackType != 3 || ForceBackObj == NULL || ForceBackObj->player.force_target == object)) {
        radius = (f32)(ForceBackRadius - (f64)0.2f);
        if (distance < radius * radius) {
            Player_ClearContext(object, 1);
            Player_ResetContexts((PLAYERPACKET *)object);
            object->player.context_timer = 0.5f;
            object->player.context_hover_target_y = 0.0f;
            object->player.character_context = 0x22;
            object->player.context_animation = 5;
            PlaySfx("JForcePush", &object->collision_position);
        }
    }
}

void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha, void *unused) {
    WORLDINFO_s *world;
    nuvec_s direction;
    nuvec_s draw_position;
    nuvec_s scale;
    numtx_s matrix;
    f32 distance;
    f32 offset;
    i32 angle;
    world = WorldInfo_CurrentlyActive();
    if (Unk009c4690 != 0 || model == -1 || world->level_objects[model].active == 0) {
        return;
    }
    ResetShadowMapRendering();
    NuVecSub(&direction, position, (nuvec_s *)((u8 *)pNuCam + 0x30));
    offset = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    offset = NuFsqrt(offset);
    distance = offset;
    NuVecNorm(&direction, &direction);
    if (radius < offset - (f64)0.2f) {
        offset = radius;
    } else if (distance < (f64)0.2f) {
        offset = 0.0f;
    } else {
        offset = (f32)(distance - (f64)0.2f);
    }
    NuVecScale(&direction, &direction, offset);
    NuVecSub(&draw_position, position, &direction);
    if (offset == 0.0f) {
        scale.x = scale.y = scale.z = radius;
    } else {
        scale.x = scale.y = scale.z = (f32)(radius * ((f64)distance - offset) / distance);
    }
    NuMtxSetScale(&matrix, &scale);
    angle = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 20.0f) / 20.0 * 65536.0);
    NuMtxRotateZInline(&matrix.m00, -angle);
    NuMtxMulR(&matrix, &matrix, &GameCam->render_mtx);
    NuMtxTranslate(&matrix, &draw_position);
    NuSpecialDrawAtAlpha(&WORLD->level_objects[model].special, &matrix, alpha);
    model++;
    if (WORLD->level_objects[model].active != 0) {
        NuMtxSetScale(&matrix, &scale);
        angle = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 16.777f) / (f64)16.777f * 65536.0);
        NuMtxRotateZInline(&matrix.m00, angle);
        NuMtxMulR(&matrix, &matrix, &GameCam->render_mtx);
        NuMtxTranslate(&matrix, &draw_position);
        NuSpecialDrawAtAlpha(&WORLD->level_objects[model].special, &matrix, alpha);
    }
    EnableShadowMapRendering(0);
}

// from lb1 legogame/move_unk.cpp
// (object in eax), its caller is in this TU.
static void ForceGlowCode(MoveObj *object, i32 model) {
    f32 target;
    f32 previous;
    if (Unk009c4690 != 0) {
        return;
    }
    if (ForceGlow_Dead(object) || FadeSys.fade != 0.0f) {
        Unk00609630_Init((Unk0062bf20 *)&object->glow.glow_position);
        return;
    }
    if (object->glow.glow_recovery > 0.0f) {
        object->glow.glow_recovery -= FRAMETIME;
        return;
    }
    if (object->glow.glow_alpha == 0.0f) {
        object->glow.glow_object = object->glow.glow_pending;
        object->glow.glow_kind = object->glow.glow_pending_kind;
    }
    if (object->glow.glow_object == NULL || object->glow.glow_object != object->glow.glow_pending) {
        if (object->glow.glow_alpha == ForceGlowTime && object->glow.glow_hold > 0.0f) {
            object->glow.glow_hold -= FRAMETIME;
            target = ForceGlowTime;
        } else {
            target = 0.0f;
        }
    } else if (((ForceGlowBits *)object)->b7 == 0 && object->glow.glow_kind == 0 && object->character_context != 8 &&
               AnimPlaying((ANIMPACKET *)&object->anim_packet, 0xb, 1, 1) == NULL &&
               AnimPlaying((ANIMPACKET *)&object->anim_packet, 0x27, 1, 1) == NULL) {
        target = 0.0f;
    } else {
        target = ForceGlowTime;
    }
    if (object->glow.glow_alpha == object->glow.glow_target) {
        object->glow.glow_target = target;
    } else {
        previous = object->glow.glow_alpha;
        if (object->glow.glow_target < object->glow.glow_alpha) {
            object->glow.glow_alpha = (f32)((f64)object->glow.glow_alpha - (f64)FRAMETIME * 0.5);
            if (object->glow.glow_alpha < 0.0f) {
                object->glow.glow_alpha = 0.0f;
            }
        } else {
            object->glow.glow_alpha = object->glow.glow_alpha + FRAMETIME;
            if (object->glow.glow_alpha > object->glow.glow_target) {
                object->glow.glow_alpha = object->glow.glow_target;
            }
        }
        if (object->glow.glow_alpha == ForceGlowTime && previous != ForceGlowTime) {
            object->glow.glow_hold = ForceGlowHoldDuration;
        }
    }
    if (object->glow.glow_alpha > 0.0f && object->glow.glow_object == NULL) {
        Unk00609630_Init((Unk0062bf20 *)&object->glow.glow_position);
    }
    if (!(object->glow.glow_alpha > 0.0f) || object->glow.glow_object == NULL) {
        return;
    }
    switch (object->glow.glow_kind) {
        case 0: {
            MoveGlowForce *force = (MoveGlowForce *)object->glow.glow_object;
            if (((u8)force->runtime_flags & 1) == 0) {
                Unk00609630_Init((Unk0062bf20 *)&object->glow.glow_position);
                return;
            }
            object->glow.glow_radius = force->radius;
            object->glow.glow_radius *= force->horizontal_range;
            object->glow.glow_model = (i16)model;
            object->glow.glow_position = force->position;
            force->runtime_flags |= 0x20000;
            break;
        }
        case 1: {
            MoveGlowAnim *animation = (MoveGlowAnim *)object->glow.glow_object;
            f32 scale = object->glow.glow_radius;
            if (!NuSpecialExistsFn((nuhspecial_s *)&animation->special)) {
                Unk00609630_Init((Unk0062bf20 *)&object->glow.glow_position);
                return;
            }
            NuSpecialGetRadius((nuhspecial_s *)&animation->special, &object->glow.glow_position, &object->glow.glow_radius);
            DrawMtx *mtx = NuSpecialGetDrawMtx((nuhspecial_s *)&animation->special);
            FUN_00669ec0(&object->glow.glow_position, &object->glow.glow_position, mtx);
            object->glow.glow_model = (i16)model;
            object->glow.glow_radius = scale * object->glow.glow_radius;
            if (animation->force_data != NULL) {
                animation->force_data->glow_flags |= 1;
            }
            break;
        }
        case 2: {
            MoveGlowTarget *target_object = FUN_00609670(object);
            f32 radius;
            radius = target_object->bounds_radius > target_object->bounds_half_height ? target_object->bounds_radius
                                                                                      : target_object->bounds_half_height;
            object->glow.glow_model = (i16)model;
            object->glow.glow_radius = radius * 1.75f;
            object->glow.glow_position.x = target_object->collision_x;
            object->glow.glow_position.y =
                (f32)(target_object->character_bottom * target_object->origin_scale + target_object->position_y +
                      ((f64)target_object->character_top - target_object->character_bottom) * 0.5 * target_object->origin_scale);
            object->glow.glow_position.z = target_object->collision_z;
            break;
        }
        case 3: {
            MoveGlowPart *part = (MoveGlowPart *)object->glow.glow_object;
            if ((part->active & 1) == 0) {
                Unk00609630_Init((Unk0062bf20 *)&object->glow.glow_position);
                return;
            }
            if (NuSpecialExistsFn((nuhspecial_s *)&part->special)) {
                nuvec_s center;
                NuSpecialGetRadius((nuhspecial_s *)&part->special, &center, &object->glow.glow_radius);
                object->glow.glow_radius += object->glow.glow_radius;
            } else {
                object->glow.glow_radius = part->glow_radius + part->glow_radius;
            }
            object->glow.glow_model = (i16)model;
            object->glow.glow_position = part->position;
            break;
        }
    }
    object->glow.glow_radius = (f32)((f64)ForceGlowRadiusMultiplier * object->glow.glow_radius);
}

static void ChooseMoveAnim(GameObject_s *obj, f32 magnitude, i32 can_tiptoe) {
    if (can_tiptoe != 0 && magnitude <= (obj->p54->p24->f54 + obj->p54->p24->f50) * 0.5) {
        obj->requested_anim = obj->s159a;
    } else if (magnitude <= (obj->p54->p24->f58 + obj->p54->p24->f54) * 0.5) {
        obj->requested_anim = obj->s159c;
    } else {
        obj->requested_anim = obj->s159e;
    }
    if (obj->p112c != NULL && (*((u8 *)obj->p112c + 0xc) & 0x40) != 0 && (obj->character_context != 0x43 || *((u8 *)obj + 0x9c6) != 5)) {
        if (obj->requested_anim == obj->s159a && ((i32 *)obj->p50->p0c)[199] != 0) {
            obj->requested_anim = 199;
        } else if (obj->requested_anim == obj->s159c && ((i32 *)obj->p50->p0c)[200] != 0) {
            obj->requested_anim = 200;
        } else if (obj->requested_anim == obj->s159e && ((i32 *)obj->p50->p0c)[201] != 0) {
            obj->requested_anim = 201;
        }
    }
    for (i32 i = 0; ((i32 *)obj->p50->p0c)[obj->requested_anim] == 0 && i < 3; i++) {
        if (obj->requested_anim == obj->s159a) {
            obj->requested_anim = obj->s159c;
        } else if (obj->requested_anim == obj->s159c) {
            obj->requested_anim = obj->s159e;
        } else if (obj->requested_anim == obj->s159e) {
            obj->requested_anim = obj->s159c;
        }
    }
}

extern "C" void fun_004a5690(void) {
}

void BobaRocket_Move(PART *part, f32 elapsed) {
    NUVEC delta;
    NUVEC next;
    NUVEC scale;
    GAMEOBJECT *recipient = part->recipient;
    if ((part->active & 0x80) != 0) {
        i32 yaw;
        i32 pitch;
        f32 delta_x;
        NuVecSub(&delta, &part->guided_target, &part->position);
        delta_x = delta.x;
        yaw = NuAtan2D(delta_x, delta.z);
        NuVecRotateY(&delta, &delta, -yaw);
        pitch = -NuAtan2D(delta.y, delta.z);
        part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 8.0f);
        part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 8.0f);
        part->spin_rates[3] = (i32)SeekValF((f32)part->spin_rates[3], 0.0f, 1.0f);
    } else {
        if (recipient != NULL) {
            f32 horizontal_squared;
            i32 yaw;
            i32 pitch;
            NuVecSub(&delta, &recipient->collision_position, &part->position);
            horizontal_squared = delta.x * delta.x + delta.z * delta.z;
            yaw = NuAtan2D(delta.x, delta.z);
            NuVecRotateY(&delta, &delta, -yaw);
            delta.y = (f32)((f64)recipient->collision_position.y + 0.5 - (f64)part->position.y);
            pitch = -NuAtan2D(delta.y, delta.z);
            part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 1.0f);
            part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 4.0f);
            if (horizontal_squared < rocket_lock_distance * rocket_lock_distance) {
                part->active |= 0x80;
                NuVecSub(&delta, &recipient->collision_position, &part->position);
                NuVecScale(&delta, &delta, 5.0f);
                NuVecAdd(&part->guided_target, &part->position, &delta);
                part->recipient = NULL;
                horizontal_squared += delta.y * delta.y;
                horizontal_squared = NuFsqrt(horizontal_squared);
                part->time_remaining = horizontal_squared / rocket_speed;
            }
        }
        part->spin_rates[3] = 60000;
    }
    part->rotation_z += (i32)((f32)part->spin_rates[3] * FRAMETIME);
    part->velocity.x = 0.0f;
    part->velocity.y = 0.0f;
    part->velocity.z = rocket_speed;
    NuVecRotateX(&part->velocity, &part->velocity, part->rotation_x);
    NuVecRotateY(&part->velocity, &part->velocity, part->rotation_y);
    next.x = part->velocity.x * elapsed + part->position.x;
    next.y = part->velocity.y * elapsed + part->position.y + part->gravity * elapsed;
    next.z = part->velocity.z * elapsed + part->position.z;
    NuMtxSetRotationX(&part->transform, NuAngAdd(part->rotation_x, 0x4000));
    NuMtxRotateY(&part->transform, part->rotation_y);
    NuMtxPreRotateY(&part->transform, part->rotation_z);
    NuMtxTranslate(&part->transform, &next);
    if (part->scale_time < (f64)0.2f) {
        scale.x = scale.y = scale.z = (f32)((f64)part->scale_time / (f64)0.2f);
        NuMtxPreScale(&part->transform, &scale);
    }
    if ((part->active & 0x80) != 0) {
        i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
        delta.x = -part->velocity.x;
        delta.y = -part->velocity.y;
        delta.z = -part->velocity.z;
        AddGameDebrisMom(WORLD->game_debris_sys, 11, &next, count, &delta);
    }
}

// from lb1 legogame/move_unk.cpp
void BobaRocket_Kill(MovePart *part) {
    EXPLOSION *explosion = Detonate(&part->position, 0x0, 0.75f);
    GameObject_s *owner;
    if (explosion == 0 || Arcade == 0) {
        return;
    }
    owner = part->owner;
    if (owner != 0 && (owner == (GameObject_s *)Player[0] || owner == (GameObject_s *)Player[1]) && (owner->flags1fc & 1) != 0 &&
        (owner->flags1fc & 0x1000) != 0 && (owner->b24c == 0 || owner->b24c == 1)) {
        explosion->flags |= 0x10000;
        explosion->owner = (gameobject_s *)owner;
    }
}

void Unk_004c9b00(char *part) {
    *(u32 *)(part + 0x10c) = (*(u32 *)(part + 0x10c) & ~0x4000) | 0x80;
    PartRandomizeSeedsUnk(part);
}

void PartUpdate_Basketball(PART *part) {
    GIZMOBLOWUP *blowup;
    if (LevGizmo[0] == NULL) {
        return;
    }
    blowup = (GIZMOBLOWUP *)LevGizmo[0]->object;
    if ((blowup->status_flags & BLOWUP_STATUS_ACTIVE) == 0 && (blowup->status_flags & BLOWUP_STATUS_BLOWN_UP) == 0 &&
        NuVecDistSqr(&blowup->position, &part->position, NULL) < 0.1f * 0.1f) {
        GizmoActivate(WORLD->gizmo_sys, LevGizmo[0], 1, 0);
        GizmoBlowupBlowup(blowup, 1, -1, -1, NULL, 1);
    }
}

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

struct Unk636440Obj;
void Bolt_Shoot(GameObject_s *object, i32 type_id, i32 fire_flags);
void Torpedo_Fire(GAMEOBJECT *object);
i64 PlayerItems_GetField64(char *p);
void FUN_00435170(GameObject_s *obj);
void FUN_0040dd50(GameObject_s *object, i32 mode);
void FUN_0061ae90(char *obj, i32 mode);
void FUN_004ffd90(GameObject_s *object);
nuvec_s *FUN_0042b020(GameObject_s *o);
void FUN_00489870(char *world, nuvec_s *pos);
void Unk636440(Unk636440Obj *obj, f32 *m, nuvec_s *out);
i32 PartDraw_Flickerer(PART *part);
void PartStop_Flickerer(PART *part);
void PartUpdate_Basketball(PART *part);
void PartImpact_Basketball(PART *part);
void BobaRocket_Move(PART *part, f32 elapsed);
void BobaRocket_Kill(MovePart *part);
void Unk_004c9b00(char *part);
extern u32 g_unk00935634;
extern i16 id_speeder_land;
extern i32 g_unk00acc2f0;
extern i32 g_unk00acc2f4;
extern i32 g_unk009c4630;

// from lb1 batman/move_unk.cpp
struct Unk636440Obj;
void Bolt_Shoot(GameObject_s *object, i32 type_id, i32 fire_flags);
void Torpedo_Fire(GAMEOBJECT *object);
i64 PlayerItems_GetField64(char *p);
void FUN_00435170(GameObject_s *obj);
void FUN_0040dd50(GameObject_s *object, i32 mode);
void FUN_0061ae90(char *obj, i32 mode);
void FUN_004ffd90(GameObject_s *object);
nuvec_s *FUN_0042b020(GameObject_s *o);
void FUN_00489870(char *world, nuvec_s *pos);
void Unk636440(Unk636440Obj *obj, f32 *m, nuvec_s *out);
i32 PartDraw_Flickerer(PART *part);
void PartStop_Flickerer(PART *part);
void PartUpdate_Basketball(PART *part);
void PartImpact_Basketball(PART *part);
void BobaRocket_Move(PART *part, f32 elapsed);
void BobaRocket_Kill(MovePart *part);
void Unk_004c9b00(char *part);
extern u32 g_unk00935634;
extern i16 id_speeder_land;
extern i32 g_unk00acc2f0;
extern i32 g_unk00acc2f4;
extern i32 g_unk009c4630;

// from lb1 batman/move_unk.cpp
void FUN_004c9c60(void) {
    nuvec_s points[2];
    nuvec_s point;
    i32 joints[2];
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s corners[4];
    NUMTX matrix;
    nuvec_s delta;
    nuvec_s direction;
    Unk4c0de0Add part;
    i32 i;
    f32 value;
    f32 rate;
    GAMEOBJECT *object = Obj;

    for (i = 0; i < HIGHGAMEOBJECT; ++i, object++) {
        i32 drawn;
        if ((object->flags_1fc_word & 1) == 0 || (object->flags_1fc_word & 0x1000) == 0 || object->dead != 0 ||
            object->origin_joint_ready == 0) {
            continue;
        }
        if (object->model_draw_result != 0) {
            drawn = 1;
        } else {
            drawn = 0;
        }
        if (drawn || (object->flags_1044 & 4) != 0) {
            if (object->aim_target != NULL && (object->aim_target->flags_1fc & 1) == 0) {
                object->aim_target = NULL;
            }
            if (object->player.quick_shoot_bolt_id != -1) {
                if (object->id == id_BASKETCANNON) {
                    GameAudio_PlaySfxById(object->character_data->game_character->shoot_sfx, &object->collision_position, 0, 0);
                    i32 joint = drawn ? object->character_data->game_character->first_shoot_joint : -1;
                    if (joint != -1 && object->character_model->points_of_interest[joint] != NULL) {
                        matrix = object->player.locator_matrices[joint];
                    } else {
                        matrix = object->transform;
                        matrix.m30 = object->collision_position.x;
                        matrix.m31 = object->collision_position.y;
                        matrix.m32 = object->collision_position.z;
                    }
                    velocity.x = 0.0f;
                    velocity.y = qrand() * (f64)(1.0f / 65535.0f) * 2.0;
                    velocity.z = -(qrand() * (f64)(1.0f / 65535.0f) * 2.0 + 3.0);
                    NuVecMtxRotate(&velocity, &velocity, &matrix);
                    part = *(Unk4c0de0Add *)&Default_ADDPART;
                    part.matrix = &matrix;
                    part.velocity = &velocity;
                    part.gravity = -10.0f;
                    part.radius = part.radius2 = 0.05f;
                    part.id = 101;
                    part.special = &WORLD->level_objects[101].special;
                    part.time_step = FRAMETIME;
                    part.flags = 0x10;
                    part.update_fn = PartUpdate_Basketball;
                    part.impact_fn = PartImpact_Basketball;
                    part.stop_fn = PartStop_Flickerer;
                    part.draw_fn = PartDraw_Flickerer;
                    AddPart(&part);
                } else {
                    Bolt_Shoot((GameObject_s *)object, object->player.quick_shoot_bolt_id, object->player.quick_shoot_flags);
                    if (object->player.quick_shoot_bolt_id == 0x1d) {
                        object->player.context_variant_flags |= 0x40;
                    }
                }
            }
            if ((object->player.flags_e20 & 0x8000000) != 0) {
                Torpedo_Fire(object);
            }
        }
        if (drawn) {
            if (g_unk00935184 != 0) {
                if ((PlayerItems_GetField64((char *)object) & 0x100000000) != 0) {
                    FUN_004c34e0(object, object->player.blade_index != -1 ? BladeTab[object->player.blade_index].hit_effect : -1);
                }
            } else if ((object->character_data->model_flags & 8) != 0 || object->id == g_unk009087b0 || object->id == g_unk009087ac) {
                FUN_004c34e0(object, object->player.blade_index != -1 ? BladeTab[object->player.blade_index].hit_effect : -1);
            }
        }
        if (g_unk00acc2f4 != 0 && (object->flags_1fc & 0x80) != 0 && object->player.debris_joint != -1) {
            AddGameDebris(WORLD->game_debris_sys, (object->player.flags_e24 & 0x400) != 0 ? 0x8e : 0x8d,
                          (nuvec_s *)&object->player.locator_matrices[object->player.debris_joint].m30);
        }
        if (g_unk00acc2f0 != 0 && (object->flags_1fc & 0x80) != 0 && object->player.character_context == 0x26) {
            i32 joint;
            if (object->character_model->animation_configs[object->player.context_animation] != NULL &&
                (joint = (i8)object->character_model->animation_configs[object->player.context_animation]->load_group) != -1 &&
                ((object->player.context_flags & 0x40) == 0 || object->player.debris_joint != -1)) {
                i32 r;
                i32 g;
                i32 b;
                i32 colour;
                points[0] = points[1] = *(nuvec_s *)&object->player.locator_matrices[joint].m30;
                points[0].y += object->bounds_half_height * 0.25f;
                points[1].y -= object->bounds_half_height * 0.25f;
                colour = object->character_data->game_character->blade_colour;
                if (colour != -1) {
                    r = BladeTab[colour].colour[0];
                    g = BladeTab[colour].colour[1];
                    b = BladeTab[colour].colour[2];
                } else {
                    r = g = b = 0xff;
                }
                AddStreakPoints(points, 0.25f, ((0xff << 24) | ((b & 0xff) << 16) | ((g & 0xff) << 8) | (r & 0xff)),
                                object->player.sabre_streaks[0], 0, object);
            }
        }
        if (object->player.slam_effect != -1) {
            FUN_00435170((GameObject_s *)object);
        }
        if (object->player.batarang_release != 0) {
            FUN_0040dd50((GameObject_s *)object, object->player.batarang_release);
        }
        if ((object->player.force_flags & 1) != 0) {
            FUN_0061ae90((char *)object, 0);
        }
        if ((object->player.ai_state_flags & 0x10) != 0) {
            i32 joint = drawn ? object->character_data->game_character->rocket_locator : -1;
            if (joint != -1 && object->character_model->points_of_interest[joint] != NULL) {
                matrix = object->player.locator_matrices[joint];
            } else {
                NuMtxSetRotationX(&matrix, 0x1555);
                NuMtxRotateY(&matrix, object->movement_angle + 0x8000);
                matrix.m30 = object->collision_position.x;
                matrix.m31 = object->collision_position.y;
                matrix.m32 = object->collision_position.z;
            }
            velocity.x = 0.0f;
            velocity.y = 0.0f;
            velocity.z = -1.0f;
            NuVecMtxRotate(&velocity, &velocity, &matrix);
            f32 range;
            Unk4befc0Part *created;
            part = *(Unk4c0de0Add *)&Default_ADDPART;
            part.matrix = &matrix;
            part.velocity = &velocity;
            part.radius = 0.1f;
            part.radius2 = 0.1f;
            part.id = 284;
            part.special = &WORLD->level_objects[284].special;
            part.flags = 0xc11b;
            if ((object->flags_1fc & 0x80) == 0) {
                part.flags = 0xc31b;
            }
            part.owner = object;
            part.hostility_group = object->object_id;
            part.kill_fn = BobaRocket_Kill;
            part.move_fn = BobaRocket_Move;
            part.deflect_fn = Unk_004c9b00;
            part.collision_fn = PartCollide_3D;
            part.time_step = FRAMETIME;
            part.gravity = 0.0f;
            part.fade_time = (f32)((object->flags_1fc & 0x80) != 0 ? 4.0 + 2.0 * (qrand() * (f64)(1.0f / 65535.0f)) : 10.0);
            BoltSys->shoot_direction(object, &direction);
            range = part.fade_time * rocket_speed;
            part.recipient = FUN_005b14d0(object, &object->collision_position, &direction, range, range * range, 0, 1, 0, -1, 0.0f, 0, 0);
            created = AddPart(&part);
            if (created != NULL) {
                created->f228 = ObjHitObj_Flags((GameObject_s *)object);
            }
        }
        if ((object->player.hit_side & 1) != 0) {
            FUN_004ffd90((GameObject_s *)object);
        }
        if ((object->player.flags_e20 & 0x4000000) != 0 && object->player.force_target != NULL) {
            GAMEOBJECT *target = object->player.force_target;
            nuvec_s *origin = FUN_0042b020((GameObject_s *)object);
            f32 length = NuVecDist(&target->collision_position, origin, &position);
            u32 colour;
            if (object->id == id_R2Q5) {
                colour = 0xff202080;
            } else {
                colour = 0xff808040;
            }
            NuLgtLaser(g_unk009c4630, g_unk0091675c, g_unk00916760, g_unk00916764, origin, &position, colour, g_unk00916768, length);
        }
        if (drawn && (object->character_data->model_flags & 8) != 0 && object->player.weapon_scale == 1.0f) {
            i32 blade;
            for (blade = 0; blade < 4; ++blade) {
                if (GetBladeJoints((JObj *)object, joints, blade, NULL) != 0) {
                    i32 effect;
                    i32 count;
                    points[0] = *(nuvec_s *)&object->player.locator_matrices[joints[0]].m30;
                    points[1] = *(nuvec_s *)&object->player.locator_matrices[joints[1]].m30;
                    if (object->player.blade_states[blade] != -1 && object->player.character_context == 5 &&
                        (object->player.context_flags & 4) == 0 && (object->player.context_flags & 8) == 0 &&
                        (object->player.context_flags & 0x10) == 0 &&
                        (object->player.combo_branch == 2 || object->player.combo_branch == 6)) {
                        i32 index;
                        if (object->player.combo_branch == 6) {
                            index = BladeTab[object->player.blade_states[blade]].hit_effect;
                        } else {
                            index = BladeTab[object->player.blade_states[blade]].effect_6;
                        }
                        effect = WORLD->game_debris_sys->entries[index].effect;
                        if (effect != -1) {
                            count = ParticlesPerSecond(100.0f, FRAMETIME);
                            if (count > 0) {
                                value = qrand() * (1.0f / 65535.0f);
                                point.x = points->x + (points[1].x - points->x) * value;
                                point.y = points->y + (points[1].y - points->y) * value;
                                point.z = points->z + (points[1].z - points->z) * value;
                                AddVariableShotDebrisEffect(effect, &point, count, 0, 0);
                            }
                        }
                    }
                    if ((object->flags_1fc & 0x80) != 0) {
                        i32 hit = 0;
                        i32 side;
                        for (side = 0; side < 2; ++side) {
                            i32 other = 1 - side;
                            NuVecSub(&delta, &points[other], &points[side]);
                            if (NewRayCastScaleYMask(&points[side], &delta, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f) != 0) {
                                f32 fraction = NewRayCastGetTOFI();
                                point.x = points[side].x + (points[other].x - points[side].x) * fraction;
                                point.y = points[side].y + (points[other].y - points[side].y) * fraction;
                                point.z = points[side].z + (points[other].z - points[side].z) * fraction;
                                if (object->id == g_unk0090889c && (blade == 1 || blade == 2) &&
                                    !(object->player_index != -1 && Cheat_IsOn((CHEAT_s *)&g_unk00909b20)) &&
                                    !(object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object))) {
                                    effect = 0x41;
                                } else {
                                    effect = object->player.blade_index == -1 ? -1 : BladeTab[object->player.blade_index].effect_8;
                                }
                                if (effect != -1) {
                                    effect = WORLD->game_debris_sys->entries[effect].effect;
                                    if (effect != -1) {
                                        count = ParticlesPerSecond(50.0f, FRAMETIME);
                                        if (count > 0) {
                                            AddVariableShotDebrisEffect(effect, &point, count, 0, 0);
                                        }
                                    }
                                }
                                hit = 1;
                            }
                        }
                        if (hit && g_unk009c462c <= 0.0f && object->anim_packet.blending == 0 && object->player.character_context != 5 &&
                            object->player.character_context != 0x10 && object->player.character_context != 0xd &&
                            object->player.character_context != 0xe && !ObjBlocking((GameObject_s *)object)) {
                            FUN_00595d20(GameAudio_GetSfxId_00594f80(0x4d), (char *)object, &point, 1);
                            g_unk009c462c = (qrand() * (1.0f / 65535.0f)) * 0.3f + 0.3f;
                            if (GetMenuID() == -1) {
                                NewRumble(object->player.pad->bound_pad, (qrand() * (1.0f / 65535.0f)) * 0.2f + 0.2f, 0);
                            }
                        }
                    }
                }
            }
        }
        if (object->id == id_speeder_land && drawn) {
            i32 effect;
            i32 index;
            i32 joint;
            i32 count;
            f32 speed = object->player.pad->input_magnitude / object->character_data->game_character->run_speed;
            effect = WORLD->game_debris_sys->entries[108].effect;
            if (effect != -1) {
                AddVariableShotDebrisEffectTimed1(effect, &object->lower_position, 60, FRAMETIME, 0, 0, NULL);
            }
            effect = WORLD->game_debris_sys->entries[107].effect;
            if (effect != -1) {
                for (index = 0; index < 3; ++index) {
                    joint = g_unk009187e0[index];
                    if (object->character_model->points_of_interest[joint] != NULL) {
                        count = (i32)(speed * 60.0);
                        if (count > 0) {
                            AddVariableShotDebrisEffectTimed1(effect, (nuvec_s *)&object->player.locator_matrices[joint].m30, count,
                                                              FRAMETIME, 0, 0, NULL);
                        }
                    }
                }
            }
            effect = WORLD->game_debris_sys->entries[106].effect;
            if (effect != -1 && object->floor_height != 2000000.0) {
                for (index = 0; index < 3; ++index) {
                    joint = g_unk009187e0[index];
                    if (object->character_model->points_of_interest[joint] != NULL) {
                        value = object->player.locator_matrices[joint].m31 - object->floor_height;
                        if (value > 0.0f && value <= 0.2f) {
                            if (value < 0.1f) {
                                value = 0.1f;
                            }
                            count = (i32)((1.0f - (value - 0.1f) / 0.1f) * 25.0 * speed);
                            if (count > 0) {
                                points[0].x = object->player.locator_matrices[joint].m30;
                                points[0].y = object->floor_height;
                                points[0].z = object->player.locator_matrices[joint].m32;
                                AddVariableShotDebrisEffectTimed1(effect, &points[0], 60, FRAMETIME, 0, 0, NULL);
                            }
                        }
                    }
                }
            }
        }
        if (object->player.powerup_time > 0.0f && object->dead == 0) {
            value = object->bounds_radius * (0.5 + qrand() * (1.0f / 65535.0f) * 0.5);
            u16 angle = (u16)qrand();
            position.x = object->position.x + value * NuSinApprox(angle);
            position.y = (object->position.y + object->character_bottom * object->origin_scale) + 0.05f;
            position.z = object->position.z + value * NuCosApprox(angle);
            FUN_00489870((char *)WORLD, &position);
        }
        if (object->ground_flags != 0 && (object->character_data->game_character->flags_090 & 0x200000) != 0) {
            i32 count;
            i32 effect;
            i32 index;
            Unk636440((Unk636440Obj *)object, NULL, corners);
            if ((object->character_data->game_character->unknown_0100[0] & 1) != 0) {
                NuVecAdd(&points[0], &corners[2], &corners[3]);
                NuVecScale(&points[0], &points[0], 0.5f);
                count = 1;
            } else {
                points[0] = corners[2];
                points[1] = corners[3];
                count = 2;
            }
            effect = object->ground_layer == 6 ? 0xb1 : 0xb0;
            if (object->player.character_context == 0x70) {
                rate = 50.0f;
            } else {
                rate = (f32)(abs(RotDiff(object->previous_movement_angle, object->movement_angle)) / (f32)(FRAMETIME * 32768.0) * 50.0);
                if (rate < 10.0f) {
                    rate = 10.0f;
                } else if (rate > 50.0f) {
                    rate = 50.0f;
                }
                rate = object->player.pad->input_magnitude / object->character_data->game_character->run_speed * rate;
                if (count == 2) {
                    rate = (f32)(rate * 0.5);
                }
            }
            for (index = 0; index < count; ++index) {
                AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[effect].effect, &points[index], (i32)rate, FRAMETIME, 0,
                                                  0, NULL);
            }
        }
    }
}

u16 GetObjShootAngle(GAMEOBJECT *object, NUVEC *direction) {
    NUVEC unused;
    NUMTX matrix;
    u16 angle;
    f32 ratio;
    if (direction == NULL) {
        direction = &unused;
    }
    if (object->movement_mode == 4) {
        matrix = object->transform;
        NuMtxPreRotateY(&matrix, 0x8000);
        NuVecMtxRotate(direction, &v001, &matrix);
        return object->facing_angle;
    }
    if (object->character_data->game_character->weapon_shoot_joints[0] != -1 &&
        ((object->id == id_ATAT && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) || object->id == id_CLONEWALKER ||
         object->id == id_ATST || object->id == id_ATST_LOWRES)) {
        direction->x = direction->y = 0.0f;
        direction->z = object->id == id_ATAT ? 1.0f : -1.0f;
        NuVecMtxRotate(direction, direction,
                       &object->player.locator_matrices[object->character_data->game_character->weapon_shoot_joints[0]]);
        return NuAtan2D(direction->x, direction->z);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 &&
        (object->character_data->game_character->flags_090 & 0x80) == 0) {
        angle = object->movement_facing_angle;
    } else {
        angle = object->facing_angle;
        if (object->player.character_context == 0x2a) {
            ratio = 1.0f - object->player.context_timer / object->player.context_duration;
            if (ratio >= 0.25f) {
                angle += 0x8000;
            }
        }
    }
    if (direction != NULL) {
        direction->x = NuSinApprox(angle);
        direction->y = 0.0f;
        direction->z = NuCosApprox(angle);
    }
    return angle;
}

u16 GetObjAimAngle(GAMEOBJECT *object, NUVEC *direction) {
    NUVEC unused;
    NUMTX matrix;
    u16 angle;
    f32 ratio;
    if (direction == NULL) {
        direction = &unused;
    }
    if (object->movement_mode == 4) {
        matrix = object->transform;
        NuMtxPreRotateY(&matrix, 0x8000);
        NuVecMtxRotate(direction, &v001, &matrix);
        return object->facing_angle;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 &&
        (object->character_data->game_character->flags_090 & 0x80) == 0) {
        angle = object->movement_facing_angle;
    } else {
        angle = object->facing_angle;
        if ((*(u32 *)object->character_data->game_character->flags_098 & 0x1000) != 0) {
            angle += 0x8000;
        }
        if (object->player.character_context == 0x2a) {
            ratio = 1.0f - object->player.context_timer / object->player.context_duration;
            if (ratio >= 0.25f) {
                angle += 0x8000;
            }
        }
    }
    if (direction != NULL) {
        direction->x = NuSinApprox(angle);
        direction->y = 0.0f;
        direction->z = NuCosApprox(angle);
    }
    return angle;
}

i32 SetObjTarget(GAMEOBJECT *object, GAMEOBJECT *target) {
    object->player.attack_target_position = target->collision_position;
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 && (object->flags_1f8 & APIOBJECT_SIDE_BADDIE) != 0) {
        object->player.attack_target_position.y += Bolt_ObjTargetPosYAdjust(target);
    }
    object->player.attack_target_velocity = v000;
    object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
    object->player.collision_target = VehicleArea != 0 ? NULL : target;
    return 1;
}

// from lb1 legogame/move_unk.cpp
i32 FUN_004cb560(Unk004cb560Obj *obj, Unk004cb560Src *src) {
    obj->pos[0] = src->pos[0];
    obj->pos[1] = src->pos[1];
    obj->pos[2] = src->pos[2];
    obj->dir[0] = ((u32 *)&v000)[0];
    obj->dir[1] = ((u32 *)&v000)[1];
    obj->dir[2] = ((u32 *)&v000)[2];
    obj->flags |= 0x800;
    obj->area = ((void *)VehicleArea) ? 0 : src;
    return 1;
}

i32 SetPartTarget(GAMEOBJECT *object, PART *target) {
    object->player.attack_target_position = target->position;
    object->player.attack_target_velocity = target->velocity;
    object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
    object->player.collision_target = VehicleArea != 0 ? NULL : (GAMEOBJECT *)target;
    return 1;
}

// from lb1 batman/move_unk.cpp
static i32 FUN_004cb680(GAMEOBJECT *object, CanFireBolt_004cb680 *bolt, i32 allow_airborne, i32 fire_mode) {
    u32 blocked = (object->character_data->game_character->flags_094 >> 24) & 1;
    if (bolt != NULL && bolt->type_id == 0x72) {
        blocked = 1;
    }
    if (fire_mode == 0 && object->ground_flags == 0) {
        if (object->player.character_context != 0 || allow_airborne == 0 || blocked != 0) {
            return 0;
        }
    }
    i8 context = object->player.character_context;
    if (context != 0x25 && (context != 0 || (object->player.jump_sequence <= 1 && object->player.action_movement_state == context))) {
        return 1;
    }
    return 0;
}

// from lb1 legogame/move_unk.cpp
static void FireBountyHunterRocket(MoveObj *object) {
    if (object->character_context == 0x14) {
        f32 *playing = AnimPlaying((ANIMPACKET *)&object->anim_packet, (i16)object->context_animation, 1, 0);
        f32 release_frame;
        f32 remaining;
        if (playing == NULL) {
            return;
        }
        if ((object->rocket_shot_fired & 1) == 0) {
            release_frame = AnimListFrame((CHARACTERMODEL_s *)object->model, (i16)object->context_animation, 0);
            if (release_frame >= 1.0f && *playing >= release_frame) {
                object->rocket_shot_fired |= 1;
                object->flags_e20 |= 0x10;
                PlaySfx("JgRocket", &object->collision_position);
            }
        }
        remaining = object->context_timer - FRAMETIME;
        object->context_timer = remaining;
        if (remaining <= 0.0f) {
            object->character_context = 0xff;
        }
        return;
    }
    if (object->character_context != 0xff || (object->pad->buttons_pressed & g_unk00933134) == 0) {
        return;
    }
    if ((object->character_data->model_flags & 0x1000000) == 0) {
        return;
    }
    {
        i32 locator = object->character_data->config->rocket_locator;
        i16 animation;
        if (locator == -1 || object->model->points_of_interest[locator] == NULL) {
            return;
        }
        if (object->player_index != -1 && ((object->flags_1fc & 0x80) == 0 || Cheat_IsOn((i32)&g_unk009099e8[40]) == 0)) {
            return;
        }
        if (object->hud_icon_timer == 2.0f) {
            object->hud_icon_timer = 0.0f;
            FindGameMsgs(2, 1, -1, NULL, NULL);
        }
        animation = object->ground_flags != 0 ? 2 : 77;
        object->context_animation = animation;
        f32 *timer = &object->context_timer;
        *timer = AnimDuration(object->character_id, animation, 0.0f, 0.0f, 1);
        object->rocket_shot_fired = 0;
        if (*timer > 0.0f) {
            object->character_context = 0x14;
        }
    }
}

void GetObjCentre(GAMEOBJECT *object, NUVEC *position) {
    *position = object->collision_position;
    if (object->id == id_ATAT) {
        position->x += NuSinApprox(object->movement_angle) * object->bounds_radius * 1.5;
        position->z += NuCosApprox(object->movement_angle) * object->bounds_radius * 1.5;
    }
}

static void FireCode(GAMEOBJECT *object, i32 pressed, i32 held, f32 fire_delay, i32 delay_pressed) {
    BOLTTYPE *bolt;
    GAMEOBJECT *target;
    GIZMOBLOWUP *blowup;
    PART *part;
    NUVEC origin;
    NUVEC direction;
    NUVEC lateral;
    NUVEC position;
    f32 range;
    f32 range_squared;
    f32 factor;
    f64 half_factor;
    i32 bolt_id;
    i32 target_mode;
    i32 angle;
    i32 player_index;
    i32 animation;
    i8 context;
    if (object->player.quick_shoot_timer > 0.0f) {
        object->player.quick_shoot_timer -= FRAMETIME;
    }
    if (BonusWinner != -1) {
        return;
    }
    context = object->player.character_context;
    if ((context != CHARACTER_CONTEXT_NONE && context != CHARACTER_CONTEXT_TURN && context != CHARACTER_CONTEXT_LOOP &&
         context != CHARACTER_CONTEXT_BARREL_ROLL && context != 0x4b) ||
        object->dead != 0) {
        return;
    }
    if (context == CHARACTER_CONTEXT_LOOP) {
        factor = 1.0f - object->player.context_timer / object->player.context_duration;
        if (factor > (f64)0.2f && factor < 0.666f) {
            return;
        }
    }
    if ((delay_pressed != 0 && object->player.quick_shoot_timer > 0.0f) ||
        (pressed == 0 && (held == 0 || !(object->player.quick_shoot_timer <= 0.0f)))) {
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) != 0) {
        bolt_id = FUN_00413190((GameObject_s *)object, 0x15);
    } else if (StartupGameFlag1 != 0) {
        bolt_id = FUN_00413190((GameObject_s *)object, 5);
    } else {
        bolt_id = FUN_00413190((GameObject_s *)object, 0x2d);
    }
    bolt = BoltType_FindByID(bolt_id, WORLD);
    target_mode = (bolt->flags_60 & 0x4000) != 0 ? 0 : 1;
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        BoltSys->shoot_direction(object, &direction);
        range = BOLT_OVERRIDE_PLAYERBOLTSPEED != 0.0f && BOLT_OVERRIDE_PLAYERBOLTDURATION != 0.0f
                    ? BOLT_OVERRIDE_PLAYERBOLTSPEED * BOLT_OVERRIDE_PLAYERBOLTDURATION
                    : bolt->speed * bolt->lifetime;
        animation = object->player.context_animation;
        object->player.context_animation = ACTION_FIRE;
        range_squared = range * range;
        BoltSys->shoot_origin(object, &origin);
        if (WORLD->area != NULL && WORLD->area == BONUS_GUNSHIP_ADATA) {
            if (object->id == id_REPUBLICGUNSHIP || object->id == id_REPUBLICGUNSHIP_GREEN) {
                player_index = -1;
                if (player2 != NULL) {
                    if (object == player) {
                        player_index = 0;
                    } else if (object == player2) {
                        player_index = 1;
                    }
                }
                angle = player_index == 0   ? VehicleGunshipAngleAPlayer1
                        : player_index == 1 ? VehicleGunshipAngleAPlayer2
                                            : VehicleGunshipAngleADefault;
                direction.y = direction.x = 0.0f;
                direction.z = 100.0f;
                NuVecRotateX(&direction, &direction, (angle << 16) / 360);
                NuVecRotateY(&direction, &direction, object->movement_facing_angle);
                NuVecAdd(&object->player.attack_target_position, &origin, &direction);
                object->player.attack_target_velocity = v000;
                object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
            }
        } else if ((bolt->flags_60 & 0x800) == 0) {
            target = FUN_005b14d0(object, &origin, &direction, range, range_squared, 0, target_mode, 0, bolt_id, 0.0f, 0, 0);
            if (target != NULL && object->id != g_unk00908a78) {
                SetObjTarget(object, target);
                if (VehicleArea != 0 && (target->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
                    NuVecRotateY(&lateral, &v001, NuAtan2D(target->velocity.x, target->velocity.z) + 0x4000);
                    factor = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
                    half_factor = factor * 0.5;
                    factor = half_factor * bolt->lifetime;
                    position.x = target->collision_position.x + target->velocity.x * factor;
                    position.y = target->collision_position.y + target->velocity.y * factor;
                    position.z = target->collision_position.z + target->velocity.z * factor;
                    NuVecSub(&position, &position, &origin);
                    NuVecNorm(&position, &position);
                    NuVecScale(&position, &position, range);
                    NuVecAdd(&object->player.attack_target_position, &origin, &position);
                }
            } else if (!GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, object, &origin, &direction, range, range_squared, target_mode,
                                                   0, bolt_id)) {
                blowup = FUN_005c3ba0(object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id, 0);
                if (blowup != NULL) {
                    FUN_004cb560((Unk004cb560Obj *)object, (Unk004cb560Src *)blowup);
                } else {
                    part = TargetPart(object, &origin, &direction, range, range_squared, target_mode, bolt_id);
                    if (part != NULL) {
                        SetPartTarget(object, part);
                    } else if ((bolt->flags_60 & 0x400) != 0) {
                        object->player.attack_target_position.x = direction.x * range + origin.x + object->velocity.x * bolt->lifetime;
                        object->player.attack_target_position.z = direction.z * range + origin.z + object->velocity.z * bolt->lifetime;
                        object->player.attack_target_position.y =
                            object->movement_mode == 4 ? direction.y * range + origin.y + object->velocity.y * bolt->lifetime : origin.y;
                        object->player.attack_target_velocity = v000;
                        object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
                    }
                }
            }
        }
        object->player.context_animation = animation;
    }
    ShootThisFrame(object, NULL, bolt_id, 3);
    object->player.quick_shoot_timer = fire_delay;
    object->player.bolt_fire_phase = object->player.bolt_fire_phase == 0;
}

void FUN_004cc0d0(GAMEOBJECT *object, i32 pressed, f32 unused) {
    if ((object->flags_1fc & 0x80) != 0 && object->player.character_context == -1 && object->cable == NULL) {
        GAMEOBJECT *target = FUN_004159f0(object, &object->collision_position, g_unk00908388 * (f64)0.9f);
        if (target != NULL) {
            object->player.flags_e24 |= 0x20;
            if (pressed != 0) {
                if (g_unk009b5598 != 0) {
                    if (object->id == id_batbike) {
                        object->cable = CreateCable((GameObject_s *)object, (GameObject_s *)target, 1, 7);
                    } else {
                        object->cable = CreateCable((GameObject_s *)object, (GameObject_s *)target, 1, 4);
                    }
                } else {
                    object->cable = CreateCable((GameObject_s *)object, (GameObject_s *)target, 1, 0);
                }
                Hint_SetComplete(0x28e);
            } else {
                object->player.glow_pending = target;
                object->player.glow_pending_kind = 2;
            }
        }
    }
    ForceGlowCode((MoveObj *)object, 0x110);
    if ((object->flags_1fc & 0x80) != 0 && object->player.glow_pending_kind != 0) {
        GAMEOBJECT *target = (GAMEOBJECT *)object->player.glow_pending;
        if (target != NULL && object->player.glow_alpha > 0.0f) {
            GAMEMESSAGE_004cc0d0 *message = (GAMEMESSAGE_004cc0d0 *)AddGameMessage(
                "X", &target->collision_position, AreaPickupScale * g_unk00918178, NULL, 0.0f, 255, 0, 0, 0x10c7, 0.0f);
            if (message != NULL) {
                message->type = 5;
                message->update = FUN_00502240;
                message->alpha = (u8)(i32)(object->player.glow_alpha / ForceGlowTime * 128.0);
            }
        }
    }
}

// from lb1 legogame/move_unk.cpp
static void CommunicateCode(GAMEOBJECT *object, i32 pressed, i32 mode) {
    GAMEOBJECT *target;
    f32 *frame;
    f32 events[4];
    f32 elapsed;
    i32 i;
    i32 random;
    if (object->player.character_context == 0x1a) {
        frame = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if (mode == 0) {
            AnimListFrameArray((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, events);
            if (events[0] >= 1.0f && events[1] >= 1.0f && events[2] >= 1.0f && events[3] >= 1.0f) {
                if (*frame <= events[0]) {
                    object->player.communicate_blend = 0.0f;
                } else if (*frame < events[1]) {
                    object->player.communicate_blend = (*frame - events[0]) / (events[1] - events[0]);
                } else if (*frame < events[2]) {
                    object->player.communicate_blend = 1.0f;
                } else if (*frame < events[3]) {
                    object->player.communicate_blend = 1.0f - ((*frame - events[2]) / (events[3] - events[2]));
                } else {
                    object->player.communicate_blend = 0.0f;
                }
            }
        }
        elapsed = object->player.context_timer + FRAMETIME;
        object->player.context_timer = elapsed;
        if (elapsed >= object->player.context_duration) {
            object->player.communicate_blend = 0.0f;
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && Cheat_IsOn((i32)&g_unk009099e8[11])) {
                target = Obj;
                for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
                    if (DeactivatedZapFilter(object, target) &&
                        NuVecDistSqr(&object->collision_position, &target->collision_position, NULL) < 9.0f &&
                        DeactivatePlayer(target, g_unk009354c4, object)) {
                        PlaySfx("R2Zap", &target->collision_position);
                        AddGameDebris(WORLD->game_debris_sys, 1, &target->collision_position);
                        GameCam_HitJudder();
                        target->player.action_movement_state = 2;
                        random = qrand();
                        target->player.context_variant_flags |= 0x200;
                        target->player.context_hover_target_y = (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
                        return;
                    }
                }
            }
        }
        return;
    }
    if (pressed == 0 || object->player.character_context != CHARACTER_CONTEXT_NONE ||
        (object->character_data->game_character->flags_094 & 0x200) == 0 || object->character_model->action_animations[0x6b] == NULL) {
        return;
    }
    object->player.context_timer = 0.0f;
    object->player.character_context = 0x1a;
    object->player.context_animation = 0x6b;
    object->player.context_duration = AnimDuration(object->id, 0x6b, 0.0f, 0.0f, 1);
    if (mode != 0) {
        FastWeaponOut(object, 0);
    }
}

// from lb1 legogame/move_unk.cpp
// saga-pc JumpAnimCode
void MoveUnk4cc880Obj::Update() {
    MoveObj *object = (MoveObj *)this;
    i32 landing = (object->context_variant_flags >> 16) & 1;
    if (landing) {
        i32 animation = -1;
        if (object->action_movement_state == 8 && object->model->data->i2d8 != 0) {
            animation = 0xb6;
        } else if (object->model->data->i14 != 0) {
            animation = 5;
        }
        if (animation != -1) {
            object->requested_animation = animation;
            return;
        }
    }
    object->requested_animation = object->context_animation;
    if (landing || object->context_animation == 0x49) {
        return;
    }
    if (object->action_movement_state != 0 && object->action_movement_state != 1 && object->action_movement_state != 6 &&
        object->action_movement_state != 7 && object->action_movement_state != 9) {
        return;
    }
    if (object->blending == 0 && object->animation_index == (u16)object->context_animation && (object->anim_flags & 1) != 0) {
        if (JumpAnimHoldTime > 0.0f) {
            f32 old = object->airborne_input_timer;
            object->airborne_input_timer = FRAMETIME + old;
        } else {
            object->context_variant_flags |= 0x10000;
        }
    } else {
        object->airborne_input_timer = 0.0f;
    }
    if (JumpAnimHoldTime > 0.0f && object->airborne_input_timer >= JumpAnimHoldTime &&
        (object->nearby_floor_distance == 2000000.0 || object->nearby_floor_distance > 0.35f)) {
        object->context_variant_flags |= 0x10000;
    }
}

// from lb1 legogame/move_unk.cpp
// saga-pc JumpAnimCode
static void JumpAnimCode(GAMEOBJECT *object) {
    i32 landing = (object->player.context_variant_flags >> 16) & 1;
    if (landing) {
        i32 animation = -1;
        if (object->player.action_movement_state == 8 && object->character_model->action_animations[0xb6] != NULL) {
            animation = 0xb6;
        } else if (object->character_model->action_animations[5] != NULL) {
            animation = 5;
        }
        if (animation != -1) {
            object->anim_packet.requested_animation = animation;
            return;
        }
    }
    object->anim_packet.requested_animation = object->player.context_animation;
    if (landing || object->player.context_animation == 0x49) {
        return;
    }
    if (object->player.action_movement_state != 0 && object->player.action_movement_state != 1 &&
        object->player.action_movement_state != 6 && object->player.action_movement_state != 7 &&
        object->player.action_movement_state != 9) {
        return;
    }
    if (object->anim_packet.blending == 0 && object->anim_packet.animation_index == object->player.context_animation &&
        (object->anim_packet.flags & 1) != 0) {
        if ((JumpAnimHoldTime > 0.0f) != 0) {
            f32 old = object->player.airborne_input_timer;
            object->player.airborne_input_timer = FRAMETIME + old;
        } else {
            object->player.context_variant_flags |= 0x10000;
        }
    } else {
        object->player.airborne_input_timer = 0.0f;
    }
    if (JumpAnimHoldTime > 0.0f && object->player.airborne_input_timer >= JumpAnimHoldTime &&
        (object->player.nearby_floor_distance == 2000000.0 || object->player.nearby_floor_distance > 0.35f)) {
        object->player.context_variant_flags |= 0x10000;
    }
}

// from lb1 legogame/move_unk.cpp
// saga-pc SetDefaultCharacterAnim
void MoveUnk4cc9f0Obj::Update() {
    MoveObj *object = (MoveObj *)this;
    object->requested_animation = 5;
    if (object->character_context == 0x2b) {
        return;
    }
    if (object->ground_flags != 0 || object->ground_contact_grace_timer > 0.0f || object->model->data->i14 == 0 ||
        (object->fall_animation_timer < (f64)0.2f && object->nearby_floor_distance != 2000000.0 && object->nearby_floor_distance < 0.25f &&
         object->velocity_y < 0.0f)) {
        if (!(object->character_data->config->hover_height > 0.0f) || object->ground_flags != 0 || object->model->data->i14 == 0) {
            object->requested_animation = object->default_idle;
        }
    }
}

// from lb1 legogame/move_unk.cpp
static void StartMoveAnim(GAMEOBJECT *object) {
    object->anim_packet.requested_animation = 5;
    if (object->player.character_context == 0x2b) {
        return;
    }
    if (object->ground_flags != 0 || object->player.ground_contact_grace_timer > 0.0f ||
        object->character_model->action_animations[5] == NULL ||
        (object->player.fall_animation_timer < (f64)0.2f && object->player.nearby_floor_distance != 2000000.0 &&
         object->player.nearby_floor_distance < 0.25f && object->velocity.y < 0.0f)) {
        if (!(object->character_data->game_character->hover_height > 0.0f) || object->ground_flags != 0 ||
            object->character_model->action_animations[5] == NULL) {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->idle_anim;
        }
    }
}

// from lb1 legogame/move_unk.cpp
// saga-pc UpdateFallAnimationTimer
static void UpdateFallAnimationTimer(MoveObj *object) {
    i16 animation = object->requested_animation;
    if (animation == 5 ||
        ((object->character_data->model_flags & 0x20) != 0 && (animation == 0x28 || animation == 0x4b || animation == 0x4c))) {
        object->fall_animation_timer += FRAMETIME;
    } else {
        object->fall_animation_timer = 0.0f;
    }
}

void Unk_InlineUser_004cc900(MoveObj *object) {
    UpdateFallAnimationTimer(object);
}

// from lb1 batman/move_unk.cpp
static void BeastStartFallCode(GAMEOBJECT *object) {
    if (object->player.character_context == CHARACTER_CONTEXT_NONE && object->player.jump_variant_state == 0 && object->ground_flags != 0 &&
        object->previous_ground_flags == 0 && *(f32 *)((u8 *)object + 0x1240) <= 0.0f) {
        if ((object->player.fall_animation_timer >= (f64)0.2f || (object->player.flags_e24 & 0x1000) != 0) &&
            ((object->player.flags_e24 & 0x1000) != 0 || object->player.pad->input_magnitude == 0.0f ||
             ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 && object->character_model->action_animations[0x59] != 0))) {
            FUN_005b6630((GameObject_s *)object, -1);
        }
    }
    if (object->ground_flags != 0) {
        object->player.flags_e24 &= ~0x1000;
    }
}

extern "C" void PlaySfx(char *name, struct nuvec_s *position);
struct PART_s;
struct nuvec_s;
struct nuhspecial_s;
extern f32 FRAMETIME;

void PartStop_Poo(PART *part) {
    PartStop_Flickerer(part);
    PlaySfx("lego_PLOP", &part->transform.translation);
}

struct GravityLevel {
    char pad0[0x64 - 0x0];
    u32 flags; // 0x64
};

struct PooLevObj {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 pad0f;
};

struct Unk4cd9a0World {
    u8 gap0[0x12c - 0x0];
    GravityLevel *level;
    Unk4cd9a0Area *area;
    u8 gap134[0x138 - 0x134];
    Unk4cd9a0Sys *sys;
    u8 gap13c[0x2ad0 - 0x13c];
    PooLevObj *lev_objs;
};

extern CHEAT_s g_unk00936f10[71];

i32 PartDraw_Flickerer(PART *part);
extern u32 g_unk00933130;
PART *FindPart(nuvec_s *position, i32 player, void *owner);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern nuvec_s poopos[2];

// from lb1 legogame/move_unk.cpp
void FUN_004cca90(GAMEOBJECT *object) {
    i32 poo_object = 24;
    nuvec_s *object_position = &object->collision_position;

    if (((Unk4cd9a0World *)WORLD)->lev_objs[poo_object].active != 0) {
        nuvec_s position;
        i32 locator = object->character_data->game_character->poo_locator;
        if (locator != -1 && object->character_model->points_of_interest[locator] != 0) {
            position = object->player.locator_matrices[locator].translation;
        } else {
            i32 angle = object->movement_angle;
            position.x = object_position->x - NuSinApprox(angle) * object->bounds_radius;
            position.y = object_position->y;
            position.z = object_position->z - NuCosApprox(angle) * object->bounds_radius;
        }

        if (object->player.character_context == 0x37) {
            f32 previous = object->player.context_timer;
            object->player.context_timer = object->player.context_timer + FRAMETIME;
            if (object->player.context_timer >= object->player.context_duration) {
                object->player.character_context = -1;
            } else {
                f32 half = object->player.context_duration * 0.5;
                if (previous < half && object->player.context_timer >= half) {
                    PlaySfx("Lego_Poo", &position);
                    nuvec_s velocity;
                    velocity.x = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5 - NuSinApprox(object->movement_angle);
                    velocity.y = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5;
                    velocity.z = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5 - NuCosApprox(object->movement_angle);
                    if (Cheat_IsOn(&g_unk00936f10[CHEAT_POOMONEY])) {
                        nuvec_s direction;
                        NuVecNorm(&direction, &velocity);
                        f32 random = (f32)qrand() * (f64)(1.0f / 65535.0f);
                        i32 count = random < (f64)0.2f ? 1000 : random < (f64)0.8f ? 100 : 10;
                        AddPickups(count, 0, 0, 0, &position, &direction, 0.0f, -1, 1.0f, 2000000.0f, 0, 0, 0);
                    }
                    if (Cheat_IsOn(&g_unk00936f10[CHEAT_POO])) {
                        Unk4c0de0Add params = (*(Unk4c0de0Add *)&Default_ADDPART);
                        nuvec_s center;
                        numtx_s matrix;
                        NuMtxSetRotationXInline((f32 *)&matrix, qrand());
                        NuMtxRotateYInline((f32 *)&matrix, qrand());
                        NuMtxRotateZInline((f32 *)&matrix, qrand());
                        NuMtxTranslate(&matrix, &position);
                        params.matrix = &matrix;
                        params.velocity = &velocity;
                        NuSpecialGetRadius((nuhspecial_s *)(&((Unk4cd9a0World *)WORLD)->lev_objs[poo_object].special), &center,
                                           &params.radius);
                        params.radius2 = params.radius;
                        params.gravity = -6.0f;
                        params.id = poo_object;
                        params.special = &((Unk4cd9a0World *)WORLD)->lev_objs[poo_object].special;
                        params.time_step = FRAMETIME;
                        params.fade_time = 5.0f;
                        params.flags = 0x390;
                        params.owner = object;
                        params.stop_fn = PartStop_Poo;
                        params.draw_fn = PartDraw_Flickerer;
                        PART *part = (PART *)AddPart(&params);
                        if (part != 0) {
                            *(GAMEOBJECT **)((u8 *)part + 0xd4) = object;
                            *(i32 *)((u8 *)part + 0x228) = ObjHitObj_Flags((GameObject_s *)object);
                        }
                    }
                }
            }
        } else if ((object->player.pad->buttons_pressed & g_unk00933130) != 0 &&
                   (object->character_data->game_character->flags_098[0] & 0x2) != 0 && object->player.character_context == -1 &&
                   object->ground_flags != 0 && (object->flags_1fc & 0x80) != 0 &&
                   (Cheat_IsOn(&g_unk00936f10[CHEAT_POO]) || Cheat_IsOn(&g_unk00936f10[CHEAT_POOMONEY]))) {
            object->player.context_timer = 0.0f;
            object->player.character_context = 0x37;
            object->player.context_animation = ((GameObject_s *)object)->idle_anim;
            object->player.context_duration = 0.6f;
        }

        if (object->player_index != 0 && object->player_index != 1) {
            object->player.force_use_volume = 0.0f;
            return;
        }
        PART *part = FindPart(0, -1, object);
        object->player.force_use_volume = SeekLinearF(object->player.force_use_volume, part != 0 ? 1.0f : 0.0f, FRAMETIME);
        if (object->player.force_use_volume > 0.0f) {
            poopos[object->player_index] = position;
            PlaySfxAndSetVolume("FliesLp", &poopos[object->player_index], object->player.force_use_volume);
        }
    }
}

// from lb1 legogame/move_unk.cpp
static void Beast_ChooseAnim(BeastView *obj) {
    i32 *table = *(i32 **)(obj->p50 + 0xc);
    u16 a = obj->a159c;
    u16 b = obj->a159e;
    i32 has_a = Beast_HasAnim(table, a);
    i32 has_b = Beast_HasAnim(table, b);
    if (has_a && !has_b) {
        obj->anim = a;
        return;
    }
    if (!has_a) {
        if (has_b) {
            obj->anim = b;
        }
        return;
    }
    u8 *p24 = *(u8 **)(obj->p54 + 0x24);
    if (*(f32 *)(obj->p1114 + 0x28) <= (*(f32 *)(p24 + 0x58) + *(f32 *)(p24 + 0x54)) * 0.5) {
        obj->anim = a;
    } else {
        obj->anim = b;
    }
}

static void SelfDestructCode(GAMEOBJECT *object, i32 pressed) {
    if ((object->character_data->model_flags & CHARACTER_MODEL_DROID) == 0 || (object->player.flags_e24 & 0x800) != 0 ||
        !Cheat_IsOn((i32)&g_unk009099e8[33]) || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 || object->dead != 0) {
        return;
    }
    i8 context = object->player.character_context;
    if (context == 0xb || context == 0x16 || context == 0x2b || pressed == 0) {
        return;
    }
    FUN_0043a0b0((GameObject_s *)object, 1, 0.0f);
    EXPLOSION *explosion = Detonate(&object->collision_position, 0, 0.75f);
    if (explosion != NULL && Arcade != 0 && (object->player_slot == 0 || object->player_slot == 1)) {
        *(u32 *)((u8 *)explosion + 0x24) |= 0x10000;
        *(GAMEOBJECT **)((u8 *)explosion + 8) = object;
    }
    KillPlayer(object, 2, 1, 0);
    NUVEC *screen = (NUVEC *)(object->player.unknown_0804 + 0xc);
    if (screen->z > 0.0f) {
        AddFancyMessage(TTab[tSELFDESTRUCT], screen->x, screen->y, 0.25f, 1.0f, 1, 0);
    }
}

static void SmartBombCode(GAMEOBJECT *object) {
    i32 old_phase;
    f32 sign;
    GAMEOBJECT *self = object; /* the timer goes through this copy: read through object, VC8 swaps the fadd operands */
    if (!Cheat_IsOn((i32)&g_unk009099e8[21]) || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 ||
        (object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 || InCollectList_Index(object->id, NULL, 0) == -1) {
        self->player.combo_input_timer = 0.0f;
        return;
    }
    if (self->player.combo_input_timer == 0.0f) {
        if ((object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
            self->player.combo_input_timer += FRAMETIME;
        }
        return;
    }
    if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) == 0) {
        return;
    }
    old_phase = (i32)((f64)self->player.combo_input_timer / (f64)0.2f);
    self->player.combo_input_timer += FRAMETIME;
    if (self->player.combo_input_timer >= 2.0f) {
        self->player.combo_input_timer = 0.0f;
        AddExplosion(&object->collision_position, (f32)((f64)AreaPickupScale * 7.5), 1.0f, NULL, -1,
                     EXPLOSION_HITS_CHARACTERS | EXPLOSION_KILLS | EXPLOSION_SPARES_PLAYERS);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
        sign = qrand() < 0x8000 ? -1.0f : 1.0f;
        GameCam_Judder(GameCam, (f32)((f64)sign * 1.5), 2, NULL);
        GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
        GameAudio_PlaySfx(0x70, NULL, 0, 0);
    } else {
        PlaySfxAndSetVolume("JForceUse", NULL, (f32)((f64)self->player.combo_input_timer * 3.0 * 0.5));
        if ((i32)((f64)self->player.combo_input_timer / (f64)0.2f) != old_phase) {
            NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
        }
    }
}

// from lb1 legogame/move_unk.cpp
static void AnimationWeaponEffect(GameObject_s *object) {
    if (*(i16 *)((u8 *)object + 0x150c) == g_unk009087ac || !(object->weapon_scale > 0.0f)) {
        return;
    }
    i32 sound;
    if (*(i16 *)((u8 *)object + 0x150c) == g_unk009087b0) {
        sound = GetSfxId("Grv_GuardWeaponLp");
    } else if ((object->p54->model_flags & 4) != 0) {
        sound = GetSfxId("SaberLoopB");
    } else {
        sound = GetSfxId("SaberLoopJ");
    }
    PlaySfxByIdAndSetVolume(sound, &object->collision_position, object->weapon_scale);
}

static void DodgemCode(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    NUVEC position;
    i32 i;
    i32 effect;
    i32 count;
    f32 random;
    if (object->current_hp > 1) {
        if (object->player.rider == NULL || object->player_index != -1) {
            return;
        }
        for (i = 0; i < 2; ++i) {
            other = Player[i];
            if (other != NULL && (other->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && other->player.rider != NULL &&
                (U64_PAIR(other->collision_contact_mask) & U64_PAIR(object->collision_identity_mask)) != 0 &&
                object->vehicle_hit_timer <= 0.0f) {
                ObjHitObj(other, object, 1, 1, 0, 1);
            }
        }
        return;
    }
    effect = WORLD->game_debris_sys->entries[24].effect;
    if (effect == -1) {
        return;
    }
    count = ParticlesPerSecond(5.0f, FRAMETIME);
    while (count > 0) {
        random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
        position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
        position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
        position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
        AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
        --count;
    }
}

void Disorientate(GAMEOBJECT *object, NUVEC *unused) {
    i32 elapsed_seconds = (i32)object->player.context_timer;
    NUVEC delta;
    NUVEC velocity;
    f32 speed;
    f32 ratio;
    f64 fraction;
    if ((elapsed_seconds % 2) == 0 && object->player.last_countdown_second != (f32)elapsed_seconds) {
        object->player.last_countdown_second = (f32)elapsed_seconds;
        disorientAxis = 0;
        while ((disorientAxis & 5) == 0) {
            if (NuFloatRand(&GAMERAND) < 0.5f) {
                disorientAxis |= 1;
            }
            if (NuFloatRand(&GAMERAND) < 0.5f) {
                disorientAxis |= 2;
            }
            if (NuFloatRand(&GAMERAND) < 0.5f) {
                disorientAxis |= 4;
            }
        }
    }
    if (disorientAxis & 1) {
        object->pitch_angle = SeekRot(object->pitch_angle, (u16)(object->pitch_angle + 0x4000), 3.0f);
    }
    if (disorientAxis & 2) {
        object->movement_angle = SeekRot(object->movement_angle, (u16)(object->movement_angle + 0x4000), 3.0f);
    }
    if (disorientAxis & 4) {
        object->roll_angle = SeekRot(object->roll_angle, (u16)(object->roll_angle + 0x4000), 3.0f);
    }
    speed = (f32)(75.0 / (NuVecDistSqr(&object->collision_position, &object->player.external_force, &delta) / 6.0 + 1.0));
    ratio = (f32)(((f64)delta.x + (f64)0.01f) / ((f64)delta.z + (f64)0.01f));
    fraction = 1.0 / (f64)ratio;
    velocity.x = (f32)((1.0 - fraction) * speed);
    velocity.y = 0.0f;
    velocity.z = (f32)(fraction * speed);
    if (velocity.x > 100.0f) {
        velocity.x = 100.0f;
    } else if (velocity.z > 100.0f) {
        velocity.z = 100.0f;
    }
    if ((delta.x < 0.0f && velocity.x > 0.0f) || (delta.x > 0.0f && velocity.x < 0.0f)) {
        velocity.x = -velocity.x;
    }
    if ((delta.z < 0.0f && velocity.z > 0.0f) || (delta.z > 0.0f && velocity.z < 0.0f)) {
        velocity.z = -velocity.z;
    }
    object->movement_direction = velocity;
}

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance) {
    if (target != NULL) {
        if (object->player.character_context != CHARACTER_CONTEXT_DISORIENTATE) {
            object->player.context_timer = 0.0f;
        }
        object->player.character_context = CHARACTER_CONTEXT_DISORIENTATE;
        object->player.external_force = *target;
    }
    if (object->player.character_context != CHARACTER_CONTEXT_DISORIENTATE) {
        return;
    }
    Disorientate(object, &object->player.external_force);
    object->player.context_timer += FRAMETIME;
    if (NuVecDistSqr(&object->collision_position, &object->player.external_force, NULL) > (f64)distance * 1.5 &&
        object->player.context_timer > 3.0f) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        StartTurn(object);
    }
}

// from lb1 legogame/move_unk.cpp
static void FUN_004cdc90(GameObject_s *obj) {
    i32 *actions = (i32 *)(*(Unk_GameObject50 **)((u8 *)(obj) + 0x50))->p0c;
    if (actions[43] != 0) {
        obj->requested_anim = 0x2b;
    } else if (actions[5] != 0) {
        obj->requested_anim = 5;
    } else {
        obj->requested_anim = obj->idle_anim;
    }
}

struct Part8380 *FUN_005dbd90(void *owner, nuvec_s *position, f32 radius, u32 flags, f32 range);
extern i32 g_unk00938254;
void FUN_0060e4a0(char *object, i32 flag);
void FUN_00633b50(GAMEOBJECT *object, i32 a, i32 b);
void FUN_0061cf40(WORLDINFO_s *world, GameObject_s *object);
void FUN_004c08f0(GAMEOBJECT *object, i32 a, i32 b, i32 c, i32 d, f32 e);
void FUN_004cca90(GAMEOBJECT *object);
void FUN_00632100(GameObject_s *obj);
void FUN_005dfb80(char *obj);
void FUN_00636c20(GameObject_s *obj);
i32 FUN_005c3fb0(WORLDINFO_s *world, GameObject_s *obj);
extern i16 id_CATAPULT;
extern i16 id_BASKETCANNON;
extern i16 g_unk00908a9c;
extern i16 g_unk009c30f0;
i32 FUN_004d9210(GAMEOBJECT *object, i32 a, i32 b, i32 c, i32 d, i32 e);
void FUN_004be910(GameObject_s *o);
void FUN_0065cc60(char *o);
void FUN_005f9b90(char *obj);
void FUN_00631960(GameObject_s *o);
void ForcePushed_MoveCode(MoveObj *object);
extern i32 g_unk00965498;
void FUN_006386f0(char *object, i32 flag);

struct PlayerPad {
    u32 pad0;
    u32 lo;
    u32 hi;
};

extern u32 g_unk0095f728;
extern u32 g_unk0095f734;
void FUN_004bf320(JObj *object);
void FUN_004317e0(GameObject_s *o, f32 dt);
void BeastStartFallCode(MoveObj *object);
void BeastCrushCode(JObj *object);
void FUN_004bfa00(GameObject_s *go);
void FUN_004c2340(GameObject_s *obj, i32 pressed, i32 held, i32 require_target, i32 suppress_combo, f32 cooldown);
extern u32 g_unk0095f72c;
void FUN_004ccf50(GameObject_s *object);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object);

struct DragWorld {
    char pad0[0x130];
    char *area;
};

void JumpCode(GameObject_s *o, i32 a, i32 b, u32 c, i32 d, i32 e, i32 f);
void Move_BEAST(GameObject_s *go);
void FUN_00500590(struct FzWorld *world, GameObject_s *obj_, i32 flag, f32 radius);
struct BTWorld_s;
extern f32 g_unk00943454;
void Move_CANNON(GameObject_s *go);
#define OF(T, off) (*(T *)(o + (off)))
i32 PlayerItems_GetSlotValue(GameObject_s *obj_, i32 fallback);
extern i32 FireBoltCreatureDefault;
struct BoltTypeKw_s;

struct MoveVehBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
    void (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                            BoltTypeKw_s *bolt); // 0x18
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

i32 FUN_004cb620(char *a, char *b);
void *FUN_005ddcd0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                   i32 bolt_id, i32 require);

struct Unk004cb750Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unk004cb750Obj {
    u8 gap0[0x10f0 - 0x0];
    u32 pos[3];
    u32 dir[3];
    u8 pad1108[0x1138 - 0x1108];
    Unk004cb750Src *area;
    u8 pad113c[0x1288 - 0x113c];
    u32 flags;
};

i32 FUN_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src);
struct Part8380 *FUN_005f80c0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                              i32 bolt_id);

struct Unk004cb7e0Obj {
    u8 gap0[0x10f0 - 0x0];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    u8 pad1108[0x1138 - 0x1108];
    void *collision_target;
    u8 pad113c[0x1288 - 0x113c];
    u32 flags;
};

struct Unk004cb7e0Src {
    char pad0[0x30];
    nuvec_s mid_position;
    char pad3c[0x80 - 0x3c];
    nuvec_s dir;
};

i32 FUN_004cb7e0(Unk004cb7e0Obj *object, Unk004cb7e0Src *target);
void StartQuickShoot(GameObject_s *o, i32 action);
struct Unk43d5b0;
void FUN_0043d5b0(Unk43d5b0 *p);
extern i32 g_unk00aca580;
extern i32 g_unk009cb0e4;
u32 FUN_004bf140(GameObject_s *go, GameObject_s *owner);
i32 Unk_004bf280(GameObject_s *go, GameObject_s *owner);

struct APIDEBRISSYS_s {
    u8 pad0[0x8 - 0x0];
    struct APIDEBRISENTRY_s *entries;
};

void FUN_004d7380(JObj *object);
extern i16 id_bat;
extern i16 id_snake;
static f32 g_unk009c4650;
static f32 g_unk009181a8 = -0.15f;
static f32 g_unk009181ac = 0.2f;
void FUN_005c7f00(GameObject_s *obj, WORLDINFO_s *world);
extern f32 VehicleZamSmokeRate;
extern f32 VehicleShieldTarget;
extern i16 id_PROBEDROID;
extern i16 id_BATTLEDROID;
extern i16 id_SUPERBATTLEDROID;
extern i16 id_BUZZDROID;
extern i16 id_NAFFDROID1;
extern i16 id_NAFFDROID2;
extern i16 id_NAFFDROID4;
extern i16 id_MOUSEDROID;
extern LEVELDATA *g_unk009c3b00;
void FUN_005ddea0(GAMEOBJECT *object);
void FUN_005b6e90(GAMEOBJECT *object, i32 pressed, i32 held, i32 flags, i32 a, i32 b, i32 c);
void FUN_0048f2e0(WORLDINFO *world, GAMEOBJECT *object, i32 pressed);
void FUN_004bf280(GAMEOBJECT *object);
void FUN_005ddfb0(GAMEOBJECT *object);
void FUN_0042b170(GAMEOBJECT *object, i32 pressed, i32 a);
void FUN_005b8cf0(GAMEOBJECT *object);

struct Unk4d9290Cfg {
    u8 gap0[0x15c - 0x0];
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

struct Unk4d9290 {
    u8 gap0[0x54 - 0x0];
    Unk4d9290A *a;
    u8 pad58[0x1284 - 0x58];
    u16 f1284;
    u8 pad1286[0x128c - 0x1286];
    u8 f128c;
    u8 pad128d[0x1529 - 0x128d];
    u8 f1529;
    u8 pad152a[0x152c - 0x152a];
};

void FUN_00609f50(GameObject_s *arg);
f32 InverseLerpFactor(f32 a, f32 b, f32 c);
extern i16 id_ENEMYSPDBOAT;
extern i16 g_unk00908a80;
extern i16 id_TANK;
extern i16 id_JUMBOHOMINGDROID;
extern i16 id_JABBA;
extern i16 id_PENGUIN;
extern i16 id_UMBRELLA;
extern i16 id_GLIDEPACK;
extern f32 g_unk009c2118;

// from lb1 batman/move_unk.cpp
void Animate_CHARACTER(GAMEOBJECT *object) {
    i32 index;

    if (object->id == id_JABBA && (WORLD->current_level->flags & 0x1000000) != 0) {
        object->anim_packet.requested_animation = 1;
        if (object->player.pad->input_magnitude > 0.0f &&
            object->character_model->action_animations[((GameObject_s *)object)->s159c] != NULL) {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->s159c;
        } else if (object->character_model->action_animations[0xf] != NULL && g_unk009c2118 > 0.0f) {
            object->anim_packet.requested_animation = 0xf;
        }
        return;
    }
    if ((CInfo[object->player.character_context].flags & 0x10) != 0) {
        object->anim_packet.requested_animation = object->player.context_animation;
    } else if (object->context_target_position != NULL) {
        FUN_004cdc90((GameObject_s *)object);
    } else if (object->player.character_context == 8) {
        object->anim_packet.requested_animation = 0xb;
    } else if (object->player.character_context == 0x64) {
        object->anim_packet.requested_animation = 0xe8;
    } else {
        StartMoveAnim(object);
        if (object->player.character_context == 0) {
            JumpAnimCode(object);
        } else if (UseFallAnim((GameObject_s *)object) != 0) {
            object->anim_packet.requested_animation = 5;
        } else if (object->player.character_context == -1 && object->player.jump_variant_state == 1) {
            if (object->player.pad->input_magnitude > 0.0f) {
                object->anim_packet.requested_animation = 0x25;
            } else {
                object->anim_packet.requested_animation = 0xf;
            }
        } else if (object->anim_packet.requested_animation != 5) {
            if ((object->player.pad->runtime_flags & 2) == 0 && object->player.pad->input_magnitude > 0.0f) {
                if (g_unk00939a14(object) != 0 && object->character_model->action_animations[0xe7] != NULL) {
                    object->anim_packet.requested_animation = 0xe7;
                } else if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 &&
                           object->character_data->game_character->hover_fall_mode == 1) {
                    ChooseMoveAnim((GameObject_s *)object, object->player.pad->input_magnitude, 0);
                } else {
                    ChooseMoveAnim((GameObject_s *)object, object->player.pad->input_magnitude,
                                   (object->character_data->game_character->flags_090 & 8) == 0);
                }
            }
        }
    }
    FUN_0041b9f0((GameObject_s *)object);
    i16 anim = object->anim_packet.requested_animation;
    if (anim == 5 || ((object->character_data->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
        object->player.fall_animation_timer += FRAMETIME;
    } else {
        object->player.fall_animation_timer = 0.0f;
    }
    if (object->id == id_PENGUIN) {
        index = apicharsys->playermodelids[id_UMBRELLA];
        if (index != -1) {
            if (anim == -1 || apicharsys->models[index].action_animations[anim] == NULL) {
                object->player.mini_anim_packet.requested_animation = ((GameObject_s *)object)->idle_anim;
            } else {
                object->player.mini_anim_packet.requested_animation = anim;
            }
            UpdateMiniAnimPacket(&apicharsys->models[index], &object->player.mini_anim_packet, FRAMETIME * 30.0, 0.0f, FRAMETIME);
        }
    } else if (object->player.suit != NULL && (object->player.suit->flags & 2) != 0) {
        index = apicharsys->playermodelids[id_GLIDEPACK];
        if (index != -1) {
            if (object->player.character_context == 0x4f) {
                object->player.mini_anim_packet.requested_animation = 0x2d;
            } else if (object->player.character_context == 0 && object->player.action_movement_state == 4) {
                object->player.mini_anim_packet.requested_animation = 0x21;
            } else {
                object->player.mini_anim_packet.requested_animation = object->player.character_context == 0xe ? 0x22 : 0x2c;
            }
            UpdateMiniAnimPacket(&apicharsys->models[index], &object->player.mini_anim_packet, FRAMETIME * 30.0, 0.0f, FRAMETIME);
        }
    }
}

// from lb1 legogame/move_unk.cpp
void TractorBeamCode(GameObject_s *object) {
    f32 range;
    f32 range_squared;
    i32 index;
    if (object == 0 || WORLD->area == 0 || (((Unk4cd9a0Area *)WORLD->area)->flags & 1) == 0) {
        return;
    }
    if ((object->flags1fc & 0x80) == 0) {
        return;
    }
    if (!Cheat_IsOn((i32)&g_unk009099e8[30]) && !(object->f1278 > 0.0f)) {
        return;
    }
    if ((object->p54->model_flags & 0x2000) == 0) {
        return;
    }
    range = object->radius * 10.0;
    range_squared = range * range;
    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        GameObject_s *candidate = (GameObject_s *)&Obj[index];
        nuvec_s direction;
        f32 distance;
        f32 collision_range;
        f32 collision_squared;
        if (candidate == 0 || (candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x1000) == 0 ||
            (candidate->p54->model_flags & 4) == 0 || (candidate->flags1418 & 0x8) != 0 || (candidate->flags1370 & 0x20000000) != 0 ||
            candidate->b24c != -1 || candidate->ground_flags != 0) {
            continue;
        }
        distance = NuVecDistSqr(&(*(nuvec_s *)((u8 *)(candidate) + 0x80)), &(*(nuvec_s *)((u8 *)(object) + 0x80)), &direction);
        collision_range = candidate->radius + object->radius;
        collision_squared = collision_range * collision_range;
        if (distance <= collision_squared) {
            ObjHitObj(0, (GAMEOBJECT *)candidate, -1, 0, 0, 1);
            NewRumble((nupad_s *)object->p1114->pad, 0.5f, 0);
            NewBuzz((nupad_s *)object->p1114->pad, 0.1f, 0);
            continue;
        }
        if (range_squared > distance) {
            u16 z;
            u16 y;
            f32 seek_rate;
            GetRotationAngles(&direction, &z, &y);
            AddVariableShotDebrisEffectTimed1(((Unk4cd9a0Sys *)WORLD->game_debris_sys)->ent->fa3c, &object->position, 90, FRAMETIME, z, y,
                                              0);
            seek_rate = (1.0 + NuCosApprox((i32)((1.0 - distance / range_squared) * 16384.0 + 32768.0))) * 25.0;
            NuVecNeg(&direction, &direction);
            NuVecAdd(&direction, &direction, &object->velocity);
            SeekVec(&candidate->velocity, &candidate->velocity, &direction, seek_rate);
            direction.x = 1.0e9f;
            direction.y = 1.0e9f;
            direction.z = 1.0e9f;
            ((void (*)(GameObject_s *obj, u32 *pos, f32 range))DisorientateCode)(candidate, (u32 *)&direction.x, range);
        }
    }
    PlaySfx("env_tractorbeam_lp", &(*(nuvec_s *)((u8 *)(object) + 0x80)));
}

// from lb1 batman/move_unk.cpp
void Animate_VEHICLE(GAMEOBJECT *object) {
    f32 ratio;
    f32 max_turn;

    if ((CInfo[object->player.character_context].flags & 0x10) != 0) {
        object->anim_packet.requested_animation = object->player.context_animation;
        if (object->id == id_ENEMYSPDBOAT && (object->flags_1fc & 0x80) != 0 && object->player.pad->input_magnitude > 0.0f) {
            ratio = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z), 0.0f,
                                      object->character_data->game_character->run_speed);
            max_turn =
                (object->character_data->game_character->high_speed_turn_rate - object->character_data->game_character->turn_rate) * ratio +
                object->character_data->game_character->turn_rate;
            ratio = RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME;
            ratio = (i32)ratio;
            if (ratio < -(max_turn * 16384.0) && object->character_model->action_animations[0x26] != NULL) {
                object->anim_packet.requested_animation = 0x26;
            } else if (ratio > max_turn * 16384.0 && object->character_model->action_animations[0x4f] != NULL) {
                object->anim_packet.requested_animation = 0x4f;
            }
        }
    } else if ((object->character_data->game_character->flags_090 & 0x100000) != 0) {
        if (object->id == g_unk00908a80) {
            if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
                object->anim_packet.requested_animation = ((GameObject_s *)object)->s159c;
            } else {
                object->anim_packet.requested_animation = ((GameObject_s *)object)->s159e;
            }
            return;
        }
        object->anim_packet.requested_animation = ((GameObject_s *)object)->s159e;
        ratio = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z),
                                  object->character_data->game_character->tiptoe_speed, object->character_data->game_character->run_speed);
        max_turn =
            (object->character_data->game_character->high_speed_turn_rate - object->character_data->game_character->turn_rate) * ratio +
            object->character_data->game_character->turn_rate;
        ratio = RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME;
        ratio = (i32)ratio;
        if (ratio < -(max_turn * 16384.0) && object->character_model->action_animations[0x26] != NULL) {
            object->anim_packet.requested_animation = 0x26;
        } else if (ratio > max_turn * 16384.0 && object->character_model->action_animations[0x4f] != NULL) {
            object->anim_packet.requested_animation = 0x4f;
        }
        if (object->id == id_TANK) {
            if (object->player.pad->input_magnitude == 0.0f ||
                (object->anim_packet.requested_animation != 0x26 && object->anim_packet.requested_animation != 0x4f)) {
                object->anim_packet.requested_animation = 3;
            }
        } else if (object->id == g_unk00908a78) {
            if (object->player.takeover_source == NULL) {
                object->anim_packet.requested_animation = 1;
            } else if (object->anim_packet.requested_animation != 0x26 && object->anim_packet.requested_animation != 0x4f) {
                object->anim_packet.requested_animation = 3;
            }
        }
    } else {
        if ((object->id == id_STAP || object->id == id_STAP2 || object->id == id_JUMBOHOMINGDROID) &&
            object->player.pad->input_magnitude > 0.0f &&
            object->character_model->action_animations[((GameObject_s *)object)->s159c] != NULL) {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->s159c;
        } else {
            object->anim_packet.requested_animation = ((GameObject_s *)object)->idle_anim;
        }
    }
}

// from lb1 legogame/move_unk.cpp
void Animate_BEAST(GameObject_s *obj) {
    u64 flags = CInfo[obj->character_context].flags;
    Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
    if ((flags & 0x10) != 0) {
        obj->requested_anim = obj->context_animation;
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else if (obj->requested_anim != 5) {
            if (((*(Unk4cfe00Info **)((char *)obj + 0x1114))->b5a & 2) == 0 && info->f28 > 0.0f) {
                Beast_ChooseAnim((BeastView *)obj);
                if (obj->requested_anim == 0 && (obj->flags128c & 2) != 0) {
                    obj->requested_anim = 0x40;
                }
            }
        }
        if (obj->requested_anim == 5 && (*(Unk4cfbb0Res **)((char *)obj + 0x50))->p->f14 == 0) {
            obj->requested_anim = obj->idle_anim;
        }
    }
    FUN_0041b9f0(obj);
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c) != 0)) {
        obj->fall_animation_timer += FRAMETIME;
    } else {
        obj->fall_animation_timer = 0.0f;
    }
}

// from lb1 legogame/move_unk.cpp
void Animate_CANNON(GameObject_s *obj) {
    if ((CInfo[obj->character_context].flags & 0x10) != 0) {
        obj->requested_anim = obj->context_animation;
    } else {
        obj->requested_anim = obj->idle_anim;
    }
}

// The player who rides in a minecart: the cart and its rider lean together.
void FUN_004ceb10(GAMEOBJECT *o) {
    GAMEOBJECT *object = o;
    RAILSYS_004c08f0 *rails = (RAILSYS_004c08f0 *)WorldInfo_CurrentlyActive()->has_level_specific_data;
    i32 index = Rail_GetRailId((List006326a0 *)rails, (Big004bafe0 *)object);
    if (index != -1) {
        RailCreature_004c08f0 *creature = &rails->creatures[index];
        creature->packets[0].previous_animation = creature->packets[0].animation;
        creature->packets[1].previous_animation = creature->packets[1].animation;
        if ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x10) != 0) {
            if (creature->key_a6c == -1) {
                object->anim_packet.requested_animation = object->player.context_animation;
                creature->packets[0].requested_animation = object->anim_packet.requested_animation;
            } else {
                object->anim_packet.requested_animation = object->player.context_animation;
                creature->packets[1].requested_animation = object->player.context_animation;
            }
        } else if (creature->side > 0.05f) {
            if (object->character_model->model_data_b[0x18f] != NULL) {
                if (object->anim_packet.animation_index != 0x18f) {
                    object->anim_packet.requested_animation = 0x18f;
                    PlaySfxById(GetSfxId("minecart_wheels_squeal"), &object->position);
                }
                if (creature->packets[0].animation != 0x18f) {
                    creature->packets[0].requested_animation = 0x18f;
                }
                if (creature->packets[1].animation != 0x18f) {
                    creature->packets[1].requested_animation = 0x18f;
                }
            } else {
                NUMTX *mtx = &object->player.vehicle_orientation;
                NuMtxPreRotateZ(mtx, (i32)(-rails->creatures[index].side * 5461.0f));
                nuvec_s offset = v000;
                offset.y = NuSinApprox((i32)(NuFabs(rails->creatures[index].side) * 5461.0f)) * 0.2f;
                NuMtxTranslate(mtx, &offset);
            }
        } else if (creature->side < -0.05f) {
            if (object->character_model->model_data_b[0x18e] != NULL) {
                if (object->anim_packet.animation_index != 0x18e) {
                    object->anim_packet.requested_animation = 0x18e;
                    PlaySfxById(GetSfxId("minecart_wheels_squeal"), &object->position);
                }
                if (creature->packets[0].animation != 0x18e) {
                    creature->packets[0].requested_animation = 0x18e;
                }
                if (creature->packets[1].animation != 0x18e) {
                    creature->packets[1].requested_animation = 0x18e;
                }
            } else {
                NUMTX *mtx = &object->player.vehicle_orientation;
                NuMtxPreRotateZ(mtx, (i32)(-rails->creatures[index].side * 5461.0f));
                nuvec_s offset = v000;
                offset.y = NuSinApprox((i32)(NuFabs(-rails->creatures[index].side) * 5461.0f)) * 0.2f;
                NuMtxTranslate(mtx, &offset);
            }
        } else {
            if (object->anim_packet.animation_index != 0x18d) {
                object->anim_packet.requested_animation = 0x18d;
            }
            if (creature->packets[0].animation != 0x18d) {
                creature->packets[0].requested_animation = 0x18d;
            }
            if (creature->packets[1].animation != 0x18d) {
                creature->packets[1].requested_animation = 0x18d;
            }
        }
    }
    if (object->anim_packet.requested_animation == 5 ||
        ((object->character_data->model_flags & 0x20) != 0 &&
         (object->anim_packet.requested_animation == 0x28 || object->anim_packet.requested_animation == 0x4b ||
          object->anim_packet.requested_animation == 0x4c))) {
        object->player.fall_animation_timer += FRAMETIME;
    } else {
        object->player.fall_animation_timer = 0.0f;
    }
}

// from lb1 legogame/move_unk.cpp
void Animate_DEFAULT(GameObject_s *obj) {
    obj->requested_anim = obj->idle_anim;
}

// from lb1 batman/move_unk.cpp
void Animate_JEDI(GameObject_s *object) {
    if ((object->flags1288 & 0x2000000) != 0) {
        if (((object->flags1288 & 0x40000) != 0 || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[39] != 0) {
            object->requested_anim = 0x27;
        } else {
            object->requested_anim = 0xb;
        }
    } else if ((CInfo[object->character_context].flags & 0x10) != 0) {
        object->requested_anim = object->context_animation;
    } else {
        StartMoveAnim((GAMEOBJECT *)object);
        if (object->character_context == 0) {
            JumpAnimCode((GAMEOBJECT *)object);
        } else if (UseFallAnim(object) != 0) {
            object->requested_anim = 5;
        } else if (object->character_context == 0x1b && (object->flags1288 & 0x80) == 0 && (object->flags1288 & 0x500) == 0) {
            object->requested_anim = ((i32 *)object->p50->p0c)[39] != 0 ? 39 : 11;
        } else if (object->character_context == 0x1b || object->character_context == 0x1d || object->character_context == 0x12 ||
                   object->character_context == 8) {
            if (((object->flags1288 & 0x40000) != 0 || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[39] != 0) {
                object->requested_anim = 0x27;
            } else {
                object->requested_anim = 0xb;
            }
        } else if (object->requested_anim != 5) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)object + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                if (g_unk00939a14(object) != 0 && ((i32 *)object->p50->p0c)[231] != 0) {
                    object->requested_anim = 0xe7;
                } else if (*(i16 *)((u8 *)object + 0x150c) == id_YODA || *(i16 *)((u8 *)object + 0x150c) == id_YODA_GHOST) {
                    object->requested_anim =
                        (object->weapon_scale == 1.0f || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[63] != 0 ? 0x3f : 4;
                } else {
                    ChooseMoveAnim(object, (*(Unk4cfe00Info **)((char *)object + 0x1114))->f28,
                                   (*(u32 *)((u8 *)object->p54->p24 + 0xf0) & 8) == 0);
                }
            } else if (((object->flags1288 & 0x40000) != 0 || object->weapon_scale_state == 1) && ((i32 *)object->p50->p0c)[25] != 0) {
                object->requested_anim = 0x19;
            }
        }
        if (g_unk00ac94c4 != 0 && g_unk00ac94c4((char *)object, 0)) {
            switch (object->requested_anim) {
                case 1:
                    object->requested_anim = 0x75;
                    break;
                case 4:
                    object->requested_anim = 0x71;
                    break;
                case 0:
                    object->requested_anim = 0x72;
                    break;
                case 3:
                    object->requested_anim = 0x73;
                    break;
                case 5:
                    object->requested_anim = 0x74;
                    break;
            }
        }
    }
    FUN_0041b9f0(object);
    u16 anim = object->requested_anim;
    if (anim == 5 || ((object->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
        object->fall_animation_timer += FRAMETIME;
    } else {
        object->fall_animation_timer = 0.0f;
    }
    AnimationWeaponEffect(object);
}

void Animate_Unk004cf250(GameObject_s *obj) {
    if ((CInfo[obj->character_context].flags & 0x10) != 0) {
        obj->requested_anim = obj->context_animation;
    } else if (*(nuvec_s **)((char *)obj + 0x132c) != NULL) {
        FUN_004cdc90(obj);
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (obj->character_context == 0) {
            if ((*(Unk4cfe00Info **)((char *)obj + 0x1114))->f28 > 0.0f) {
                obj->requested_anim = 0x25;
            } else {
                obj->requested_anim = 0x24;
            }
        } else if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else if (obj->requested_anim != 5) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                obj->requested_anim = obj->s159c;
            }
        }
    }
    FUN_0041b9f0(obj);
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
        obj->fall_animation_timer += FRAMETIME;
    } else {
        obj->fall_animation_timer = 0.0f;
    }
}

void PostAnimate_ASTROMECH(GAMEOBJECT *object) {
    i32 count;
    i32 effect;
    i32 locator;
    NUVEC position;
    if (object->dead == 0 && object->player.character_context == CHARACTER_CONTEXT_JUMP && object->model_draw_result != 0 &&
        object->origin_joint_ready != 0 &&
        (object->player.jump_variant_state != 3 || (object->player.pad->buttons_held & GAMEPAD_JUMP) != 0)) {
        count = ParticlesPerFrame(object->player.jump_variant_state == 3 ? 0.25f : 1.0f, FRAMETIME);
        if (count > 0) {
            effect = object->id == id_R2Q5 ? 12 : 11;
            if (object->character_model->points_of_interest[2] != NULL) {
                AddGameDebrisRot(WORLD->game_debris_sys, effect, &object->player.locator_matrices[2].translation, count, 0x71c7,
                                 object->facing_angle);
            }
            if (object->character_model->points_of_interest[3] != NULL) {
                AddGameDebrisRot(WORLD->game_debris_sys, effect, &object->player.locator_matrices[3].translation, count, 0x8e38,
                                 object->facing_angle);
            }
        }
        PlaySfxAndSetVolume((char *)"R2Thrust", &object->collision_position, object->player.jump_variant_state == 3 ? 0.5f : 1.0f);
    } else if (object->player.character_context == CHARACTER_CONTEXT_NONE && object->player.pad->input_magnitude > 0.0f) {
        if (object->player.communicate_blend > 0.0f) {
            PlaySfx((char *)"drd_r2_mvt_water_lp", &object->upper_position);
        } else if (object->ground_flags != 0) {
            PlaySfx((char *)"R2Move", &object->collision_position);
        }
    }
    if (object->player.communicate_blend > 0.0f && object->player.communicate_blend < 1.0f) {
        effect = WORLD->game_debris_sys->entries[object->id == id_R2Q5 ? 1 : 3].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(100.0f, FRAMETIME);
            if (count > 0) {
                locator = object->character_data->game_character->thingy_locator;
                if (locator != -1) {
                    position = object->player.locator_matrices[locator].translation;
                    if (object->ground_layer == 9 && position.y < object->water_height) {
                        position.y = object->water_height;
                    }
                    AddVariableShotDebrisEffect(effect, &position, count, 0, 0);
                }
            }
        }
    }
}

void SetProtocolDroidDeactivatedAction(GAMEOBJECT *object) {
    if (object->player.protocol_interface_action == 3) {
        object->player.context_animation = 0x42;
    } else if (object->player.protocol_interface_action == 2) {
        object->player.context_animation = 0x43;
    } else if (object->player.protocol_interface_action == 1) {
        object->player.context_animation = 0x44;
    }
}

void SetProtocolDroidInterfaceAction(GAMEOBJECT *object) {
    if (object->player.protocol_interface_action == 3) {
        object->player.context_animation = ACTION_INTERFACE2;
    } else if (object->player.protocol_interface_action == 2) {
        object->player.context_animation = ACTION_INTERFACE3;
    } else if (object->player.protocol_interface_action == 1) {
        object->player.context_animation = ACTION_INTERFACE4;
    }
}

i32 SetProtocolDroidFallAnim(GAMEOBJECT *object) {
    switch (object->player.saved_hitpoints) {
        case 1:
            return 76;
        case 2:
            return 75;
        case 3:
            return 40;
        default:
            return 5;
    }
}

void Animate_Unk004cf7f0(GameObject_s *obj) {
    i32 falling = 0;
    if ((CInfo[obj->character_context].flags & 0x10) != 0) {
        obj->requested_anim = obj->context_animation;
    } else if (*(nuvec_s **)((char *)obj + 0x132c) != NULL) {
        obj->requested_anim = SetProtocolDroidFallAnim((GAMEOBJECT *)obj);
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (obj->requested_anim == 5) {
            obj->requested_anim = SetProtocolDroidFallAnim((GAMEOBJECT *)obj);
            falling = 1;
        } else {
            switch (((GAMEOBJECT *)obj)->player.protocol_interface_action) {
                case 1:
                    obj->requested_anim = 8;
                    break;
                case 2:
                    obj->requested_anim = 0x14;
                    break;
                case 3:
                    obj->requested_anim = 0xf;
                    break;
                default:
                    obj->requested_anim = 1;
                    break;
            }
        }
        if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else if (falling == 0) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                switch (((GAMEOBJECT *)obj)->player.protocol_interface_action) {
                    case 1:
                        obj->requested_anim = 0x1d;
                        break;
                    case 2:
                        obj->requested_anim = 0x17;
                        break;
                    case 3:
                        obj->requested_anim = 3;
                        break;
                    default:
                        obj->requested_anim = obj->s159c;
                        break;
                }
            }
        }
    }
    if (obj->requested_anim == 5) {
        obj->requested_anim = SetProtocolDroidFallAnim((GAMEOBJECT *)obj);
    }
    FUN_0041b9f0(obj);
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c) != 0)) {
        obj->fall_animation_timer += FRAMETIME;
    } else {
        obj->fall_animation_timer = 0.0f;
    }
}

void Animate_Unk004cfa40(GameObject_s *obj) {
    Unk4cfe00Info *info;
    if ((CInfo[obj->character_context].flags & 0x10) != 0) {
        obj->requested_anim = obj->context_animation;
    } else if (*(nuvec_s **)((char *)obj + 0x132c) != NULL) {
        FUN_004cdc90(obj);
    } else {
        StartMoveAnim((GAMEOBJECT *)obj);
        if (UseFallAnim(obj) != 0) {
            obj->requested_anim = 5;
        } else {
            info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                ChooseMoveAnim(obj, info->f28, (*(u32 *)((u8 *)obj->p54->p24 + 0xf0) & 8) == 0);
            }
        }
    }
    u16 anim = obj->requested_anim;
    if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 && (anim == 0x28 || anim == 0x4b || anim == 0x4c) != 0)) {
        obj->fall_animation_timer += FRAMETIME;
    } else {
        obj->fall_animation_timer = 0.0f;
    }
}

extern "C" f32 FindGunshipHoverHeight(GAMEOBJECT *object) {
    f32 height = GunshipHoverHeight;
    if ((i8)object->player_slot < 2 && Player[0] != NULL && (Player[0]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
        Player[1] != NULL && (Player[1]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        if (object == Player[0]) {
            height += GunshipHoverOffset;
        } else {
            height -= GunshipHoverOffset;
        }
    }
    return height;
}

// from lb1 legogame/move_unk.cpp
void Animate_Unk004cfc20(GameObject_s *obj) {
    obj->requested_anim = obj->idle_anim;
    if (obj->character_context == 0x23) {
        obj->requested_anim = 0x2c;
    } else if (obj->character_context == 0x24) {
        obj->requested_anim = 0x2d;
    }
    FUN_0041b9f0(obj);
}

extern "C" void PeriscodeCode(GAMEOBJECT *object) {
    f32 previous;
    f32 target;
    if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) == 0) {
        return;
    }

    previous = object->player.communicate_blend;
    target = 0.0f;
    if (object->ground_layer == 9 && object->dead == 0 && WORLD->level_objects[0x19].active != 0) {
        i32 locator = object->character_data->game_character->thingy_locator;
        if (locator != -1 && object->character_model->points_of_interest[locator] != NULL &&
            object->player.locator_matrices[locator].m31 < object->water_height) {
            f32 gap;
            if (object->roof_height == 2000000.0f || !((gap = object->roof_height - object->water_height) > 0.0f) || !(gap < 0.26f)) {
                if (object->floor_height == 2000000.0f || !((gap = (f32)(object->floor_height > object->water_height)) > 0.0f) ||
                    !(gap < 0.26f)) {
                    target = 1.0f;
                }
            }
        }
    }
    object->player.communicate_blend = SeekLinearF(object->player.communicate_blend, target, 5.0f * FRAMETIME);
    if (previous == 0.0f && object->player.communicate_blend > 0.0f) {
        PlaySfx("drd_r2_scope_up", &object->upper_position);
    } else if (previous == 1.0f && object->player.communicate_blend < 1.0f) {
        PlaySfx("drd_r2_scope_down", &object->upper_position);
    }

    if (object->player.use_cooldown > 0.0f) {
        object->player.use_cooldown -= FRAMETIME;
        if (object->player.use_cooldown <= 0.0f) {
            if (object->dead == 0) {
                PlaySfx((char *)(object->id == id_R2Q5 ? "R2Q501" : "R2D201"), &object->collision_position);
            }
            object->player.use_cooldown = qrand() * 1.5259022e-05f * 10.0f + 20.0f;
        }
    } else {
        object->player.use_cooldown = qrand() * 1.5259022e-05f * 10.0f + 20.0f;
    }
}

// from lb1 legogame/move_unk.cpp
void Animate_CRITTER(GameObject_s *obj) {
    if ((CInfo[obj->character_context].flags & 0x10) != 0) {
        obj->requested_anim = obj->context_animation;
        return;
    }
    if (obj->character_context == 0x1e && (*(Unk4cfbb0Res **)((char *)obj + 0x50))->p->f14 != 0) {
        obj->requested_anim = 5;
        return;
    }
    StartMoveAnim((GAMEOBJECT *)obj);
    if (Unk005cfd70((char *)obj) != 0) {
        obj->requested_anim = 5;
    } else {
        if (obj->requested_anim != 5) {
            Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
            if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
                Beast_ChooseAnim((BeastView *)obj);
            }
        }
    }
}

// from lb1 legogame/move_unk.cpp
void Animate_SpecialHalf(GameObject_s *obj) {
    Unk4cfe00Info *info;
    obj->requested_anim = obj->idle_anim;
    info = *(Unk4cfe00Info **)((char *)obj + 0x1114);
    if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
        obj->requested_anim = *(u16 *)((char *)obj + 0x159c);
    }
    FUN_0041b9f0(obj);
}

i32 Unk_004d00e0(void) {
    return 0;
}

struct TUBE_s;
struct Unk5e5570Obj;
struct Byte9e1View;
i32 FUN_005e65c0(GameObject_s *object);
i32 Unk_00631a40(GameObject_s *object);
TUBE_s *FUN_005c7e40(WORLDINFO_s *world, Unk5e5570Obj *object, i32 a);
extern i16 g_unk00908850;
extern f32 g_unk00934090;

// from lb1 batman/move_unk.cpp
void ApplyGravity(GAMEOBJECT *o, f32 *gravity, f32 hover_height, f32 seek_rate, f32 *ground_height) {
    GAMEOBJECT *object = o;
    GAMEOBJECT *target;
    f32 acceleration;
    f32 target_ground_height;
    f32 target_velocity;
    f32 floor_height;
    f32 offset;
    f32 middle;
    f32 origin_height;
    f32 previous_velocity;
    f32 duration;
    u32 flags;
    i32 hover_mode = 0;
    i32 hold_jump;

    f32 extra_hover_offset = g_unk009c4650;
    g_unk009c4650 = 0.0f;
    if (object->movement_spline_position.spline != 0 || (object->flags_1fc_word & 0x20) != 0 || object->move_override != 0) {
        return;
    }
    if ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x400) != 0 &&
        (object->player.character_context != 0x44 || ((g_unk00934b74 == -1 || object->player.context_animation != g_unk00934b74) &&
                                                      (g_unk009349c0 == -1 || object->player.context_animation != g_unk009349c0)))) {
        return;
    }
    if (object->player.character_context == 0x5f && (object->player.context_variant_flags & 0x200) != 0) {
        return;
    }
    if (object->player.character_context == 0x62 && !FUN_005e65c0((GameObject_s *)object)) {
        return;
    }
    if (object->player.character_context == 0x4b) {
        if (!Unk_00631a40((GameObject_s *)object)) {
            return;
        }
        if ((object->flags_ef8_word & 0x1000) != 0 || (g_unk00933cf0 != -1 && object->player.character_context == g_unk00933cf0)) {
            return;
        }
        acceleration = -1.0f;
        gravity = &acceleration;
    } else if (Unk_00631a40((GameObject_s *)object) && UAT(object, 0x1240, f32) > 0.0f) {
        if (UAT(object, 0x1240, f32) >= 0.3f && object->player.character_context == -1 &&
            (object->player.pad->buttons_held & g_unk0095f728) != 0) {
            return;
        }
        if (object->ground_flags == 0 && object->velocity.y < 0.0f) {
            if (object->velocity.y < -1.0f) {
                object->velocity.y = -1.0f;
            }
            acceleration = -1.0f;
            gravity = &acceleration;
        }
    }
    flags = object->flags_1fc_word;
    if ((flags & 4) != 0 || (object->bolt_flags & 2) != 0 || object->player.character_context == 0x2c) {
        return;
    }
    if ((object->player.ai_state_flags & 0x20) != 0 ||
        ((object->character_data->model_flags & 0x2000) == 0 &&
         (object->player.character_context == 0x23 || object->player.character_context == 0x24))) {
        object->velocity.y = 0.0f;
        return;
    }
    if ((WORLD->current_level->flags & 0x40000) != 0 && gravity == NULL && object->character_data->game_character->gravity == 0.0f) {
        return;
    }
    if (object->movement_mode == 4) {
        return;
    }

    if (object->player.character_context == 0x22) {
        hover_height = g_unk009180c8;
        seek_rate = 8.0f;
    } else if (object->player.character_context == 0x42) {
        hover_height = g_unk009180d0;
        seek_rate = 8.0f;
    } else if (object->player.character_context == 0x1c && object->player.force_target != NULL &&
               ((object->player.force_target->player.flags_e20 & 0x80) != 0 ||
                (object->player.force_target->player.flags_e20 & 0x100) != 0)) {
        target = object->player.force_target;
        if (target->player.context_phase == 1) {
            return;
        }
        if ((target->player.flags_e20 & 0x400) == 0 &&
            ((target->player.flags_e20 & 0x100) == 0 || (object->character_data->game_character->flags_090 & 0x4000) == 0)) {
            target_ground_height = target->lower_position.y;
            ground_height = &target_ground_height;
            hover_height = (target->upper_position.y - target->lower_position.y) * 0.75;
            seek_rate = 8.0f;
        }
    } else if (object->player.character_context == 0x5d && object->player.context_hover_target_y != 1.0e9 &&
               object->player.context_phase != 2) {
        target_velocity =
            (object->position.y - object->player.context_hover_target_y) * object->character_data->game_character->gravity * 0.333f;
        object->velocity.y = SeekValF(object->velocity.y, target_velocity, 8.0f);
        goto done;
    }

    if (object->hover_height_override != 1.0e9) {
        hover_height = object->hover_height_override;
    }
    if (hover_height != 0.0f && object->player.fall_recovery_timer > 0.0f) {
        if ((GUNSHIP_ADATA != NULL && WORLD->area == (area_data_s *)GUNSHIP_ADATA) ||
            (BONUS_GUNSHIP_ADATA != NULL && WORLD->area == BONUS_GUNSHIP_ADATA)) {
            hover_height = 0.0f;
        } else if (object->character_data->game_character->hover_fall_mode == 2 && (flags & 0x80) != 0) {
            if (object->player.fall_recovery_timer > 0.0f && object->player.fall_hover_height != 2.0e6) {
                hover_mode = 2;
                if (object->player.fall_recovery_timer >= 0.6f) {
                    object->player.fall_hover_height = object->player.fall_hover_height - FRAMETIME * 3.0;
                }
            }
        } else {
            hover_height = hover_height - object->player.fall_recovery_timer * 0.5;
        }
    }
    if (object->player.character_context != 0x33) {
        if ((object->ground_flags & 1) != 0 && object->contact_count == 0 && !object->velocity.y &&
            object->surface_normal.y > NuSinApprox(0x438e)) {
            object->ground_flags &= ~1;
        }
        if (!hover_height && (object->ground_flags & 1) != 0) {
            object->velocity.y = 0.0f;
            return;
        }
    }

    hold_jump = 0;
    if (gravity != NULL) {
        acceleration = *gravity;
    } else {
        if (object->floor_height != 2.0e6 && hover_height != 0.0f) {
            if (object->player.character_context == 0x2b) {
                goto default_gravity;
            }
            if (hover_mode == 2) {
                object->player.terrain_origin_floor_offset = 0.0f;
                target_velocity =
                    (object->position.y - object->player.fall_hover_height) * object->character_data->game_character->gravity * 0.333f;
                object->velocity.y = SeekValF(object->velocity.y, target_velocity, seek_rate);
                return;
            }
            if ((object->ground_layer == 7 || object->ground_layer == 0x10) &&
                (VehicleArea != 0 || (object->character_data->game_character->flags_090 & 0x40) == 0 ||
                 object->player.takeover_source != 0)) {
                f32 hover_offset;
                FUN_004b85e0((GameObject_s *)object, &hover_offset);
                floor_height = object->water_height + hover_offset;
                if (object->hover_height_override != 1.0e9) {
                    floor_height = object->hover_height_override + floor_height;
                }
                floor_height += FUN_004b82f0((GameObject_s *)object);
                if (object->model_draw_result != 0 || FRAMETIME < 0.016666668f) {
                    target_velocity =
                        (object->collision_position.y - floor_height) * object->character_data->game_character->gravity * 0.333f;
                } else {
                    target_velocity = (object->collision_position.y - floor_height) * object->character_data->game_character->gravity /
                                      (FRAMETIME * 180.0);
                }
                object->velocity.y = SeekValF(object->velocity.y, target_velocity, seek_rate);
                return;
            }
            if (g_unk009c3c1c != NULL && WORLD->area == (area_data_s *)g_unk009c3c1c && (flags & 0x80) != 0) {
                TUBE_s *tube = FUN_005c7e40(WORLD, (Unk5e5570Obj *)object, 1);
                if (tube != NULL) {
                    ground_height = &UAT(tube, 0x34, f32);
                }
            }
            floor_height = ground_height != NULL && *ground_height != 2.0e6 ? *ground_height : object->floor_height;
            if (object->water_height != 2.0e6 && object->water_height > floor_height && object->ground_layer != 5 &&
                object->ground_layer != 7 && object->ground_layer != 0x10) {
                floor_height = object->water_height;
            }
            floor_height += extra_hover_offset;
            offset = FUN_004b82f0((GameObject_s *)object);
            floor_height += offset;
            hover_height += offset;
            origin_height = object->collision_origin.y;
            if ((object->character_data->game_character->flags_094 & 0x80) != 0 ||
                (g_unk009c3c1c != NULL && WORLD->area == (area_data_s *)g_unk009c3c1c) || !(GamePlayTimer.time_elapsed >= 1.0f) ||
                !((f32)(hover_height * 5.0) + floor_height < origin_height)) {
                object->player.terrain_origin_floor_offset = hover_height;
                acceleration = g_unk009c3c1c != NULL && WORLD->area == (area_data_s *)g_unk009c3c1c
                                   ? g_unk00916794
                                   : object->character_data->game_character->gravity;
                if (object->model_draw_result != 0 || FRAMETIME < 0.016666668f) {
                    target_velocity = (origin_height - (floor_height + hover_height)) * acceleration * 0.333f;
                } else {
                    target_velocity = (origin_height - (floor_height + hover_height)) * acceleration / (FRAMETIME * 180.0);
                }
                object->velocity.y = SeekValF(object->velocity.y, target_velocity, seek_rate);
                return;
            }
            goto default_gravity;
        }

        if (StartupGameFlag1 != 0 && object->player.character_context == 0 && object->player.action_movement_state == 3) {
            acceleration = -10.0f;
            goto check_fall;
        }
        if (object->player.character_context == 0 && object->player.action_movement_state == 4) {
            acceleration = g_unk00934090;
            goto check_fall;
        }
        if (object->player.character_context == 0 && object->player.action_movement_state == 5) {
            i32 released = 0;
            if (UAT(object, 0x251, u8) == 0x1a) {
                object->player.jump_variant_state = 3;
                released = 1;
            }
            if (released || (object->player.pad->buttons_held & g_unk0095f728) == 0) {
                if (object->player.jump_variant_state == 2) {
                    object->player.jump_variant_state = 3;
                }
                object->player.jump_variant_timer = 0.0f;
            } else if (object->player.jump_variant_state == 3) {
                acceleration = -1.0f;
                goto check_fall;
            } else if (object->player.jump_variant_state == 2) {
                object->velocity.y = 0.0f;
                return;
            } else {
                hold_jump = 1;
            }
        }
    default_gravity:
        if ((object->flags_ef8_word & 0x8000) != 0 && object->contact_count == 1) {
            acceleration = object->character_data->game_character->gravity * 3.0;
        } else {
            acceleration = object->character_data->game_character->gravity;
        }
        if (object->player.character_context == 0x2b) {
            if (object->player.action_movement_state == 3) {
                acceleration = -acceleration;
            } else if (object->player.action_movement_state == 2) {
                acceleration = g_unk009180cc;
            } else if (object->player.action_movement_state == 4) {
                acceleration = -2.0f;
            }
        }
    check_fall:
        if ((object->ground_flags == 0 && object->contact_count != 0 &&
             object->contact_position.y < (middle = (object->position.y - object->origin_scale * object->character_bottom) +
                                                    (object->character_top - object->character_bottom) * 0.5 * object->origin_scale) &&
             object->anim_packet.blending == 0 && object->character_model->model_data_b[object->anim_packet.animation_index] != NULL &&
             IsAFallAnim(object->anim_packet.animation_index) != 0) ||
            object->fall_acceleration_timer > 0.0f) {
            acceleration += acceleration;
            if (acceleration > -5.0f) {
                acceleration = -5.0f;
            }
        }
    }
    previous_velocity = object->velocity.y;
    if (object->ground_flags == 0 || object->ground_flags == 2 || object->id == g_unk00908850) {
        object->velocity.y = FRAMETIME * acceleration + object->velocity.y;
    }
    if (object->player.character_context == 0x2b) {
        if (object->player.action_movement_state == 3) {
            if (object->velocity.y < (f64)0.1f) {
                object->velocity.y = 0.1f;
            }
        } else if (object->velocity.y > (f64)-0.1f) {
            object->velocity.y = -0.1f;
        }
    }
    if (hold_jump && previous_velocity > 0.0f && object->velocity.y <= 0.0f) {
        if (object->character_data->game_character->jump_hold_duration > 0.0f) {
            object->velocity.y = 0.0f;
            duration = object->character_data->game_character->jump_hold_duration;
            object->player.jump_variant_timer = duration;
            if ((object->flags_1fc & 0x80) == 0) {
                object->player.jump_variant_timer = duration * 1.5;
            }
            object->player.jump_variant_state = 2;
        } else {
            object->player.jump_variant_state = 3;
        }
    }
done:
    return;
}

// from lb1 legogame/move_unk.cpp
void FUN_004d0ec0(GameObject_s *obj) {
    Unk_GameObject54 *character = obj->p54;
    if (character->model_flags == 0x2000) {
        u8 *data = (u8 *)character->p24;
        if ((*(u32 *)(data + 0xf8) & 0x80) == 0) {
            if (*(f32 *)(data + 0x64) > 0.0f) {
                f32 height = FUN_004b85e0((GameObject_s *)obj, 0);
                if (height != 0.0f || g_unk009c4654 != 0) {
                    ApplyGravity((gameobject_s *)obj, 0, height, 10.0f, 0);
                    return;
                }
            }
            f32 height = obj->character_context == 0x17 ? 0.0f : *(f32 *)((u8 *)obj->p54->p24 + 0x64);
            ApplyGravity((gameobject_s *)obj, 0, height, 8.0f, 0);
        }
    } else if (obj->ground_flags != 0 || *(f32 *)((char *)obj + 0x11cc) >= *(f32 *)((u8 *)character->p24 + 0x84) || obj->surface == 0x1a) {
        u8 *data = (u8 *)character->p24;
        if (data[0x1a0] == 2 && *(u8 *)((char *)obj + 0x1298) == 1) {
            ApplyGravity((gameobject_s *)obj, 0, *(f32 *)(data + 0x64), 8.0f, 0);
        } else {
            ApplyGravity((gameobject_s *)obj, 0, 0.0f, 8.0f, 0);
        }
    }
}

const f32 g_unk0082c344 = 0.333f;

struct GrabberTurn {
    char pad0[0x660];
    u16 min_rot; // 0x660
    u16 max_rot; // 0x662
    char pad664[0x674 - 0x664];
    u32 flags; // 0x674
};

struct Context6dTarget {
    char pad0[0x58];
    nuvec_s position; // 0x58
};

struct Context64Target {
    char pad0[0x28];
    nuvec_s position; // 0x28
    char pad34[0x72 - 0x34];
    u16 state; // 0x72
};

struct TurnSurface {
    f32 movement_scale; // 0x00
    u32 flags;          // 0x04
    char pad8[0x1c - 0x8];
};

struct PushSpline {
    void *spline; // 0x00
    char pad4[0x14 - 0x4];
    i16 kind; // 0x14
};

struct RotSeekView;
struct GRABBER_s;
struct numtx_s;
struct Unk659c10Obj;
struct WhipObjView;
struct Unk005d6030Obj;
struct Unk005c6330Obj;
struct Unk005e8200Obj;
struct Unk5e1e80;
struct Unk0060d230Obj;
struct TechnoView_0059fd60;
struct Unk678170Obj;
struct Unk0040bc50Obj;
struct SteerObj;
struct Unk004f8470;
struct Unk42fec0Obj;
struct Obj005dfc80;
struct Unk6757a0Obj;
struct Obj006320b0;
extern level_data_s *g_unk009c38a4;
extern level_data_s *g_unk009c38fc;
extern i16 id_Boss_Spider;
extern i16 id_c3po;
extern i16 id_tc14;
extern i16 id_destroyer;
extern i32 g_unk009333b4;
extern i32 g_unk009c4644;
extern i32 g_unk00ad2c70;
extern f32 g_unk00939a08;
extern i32 BonusWinner;
extern ACTIONINFO_s *APIActionInfo;
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
i32 FUN_0059a4f0(Unk678170Obj *o);
i32 FUN_004f8470(Unk004f8470 *p);
i32 FUN_004f99b0(char *obj);
i32 FUN_00642a10(GameObject_s *o);
i32 FUN_005c6330(Unk005c6330Obj *o);
i32 FUN_0059fbd0(char *self);
void Techno_SetUnk15c2(TechnoView_0059fd60 *t);
i32 SteerTowardsTarget(SteerObj *o);
i32 WhipObjCheck(WhipObjView *o);
i32 FUN_005e8200(Unk005e8200Obj *o);
void *FUN_00629490(GRABBER_s *grabber, numtx_s *out);
i32 FUN_005c6cd0(GameObject_s *o, u16 input);
i32 FUN_005c7280(GameObject_s *obj);
i32 Unk_0040bc50(Unk0040bc50Obj *obj);
void FUN_006337a0(Unk6757a0Obj *obj, NUVEC *out);
i32 FUN_00631430(char *o);
void FUN_0042baa0(Unk42fec0Obj *obj);
void FUN_0062dca0(Unk659c10Obj *obj);
i32 FUN_0062dd60(GameObject_s *obj, u16 input);
i32 SuperCarry_Carrying(GAMEOBJECT *object);
void FUN_005dfdd0(struct JObj *object, f32 *vec);
i32 Unk005d6030(Unk005d6030Obj *obj);
i32 FUN_005d6080(char *o);
i32 FUN_005d6470(char *obj);
i32 FUN_005d64b0(char *obj);
i32 Unk_00631a40(GameObject_s *obj);
f32 Unk_00631a70(struct JObj *object);
i32 FUN_00631f90(struct JObj *object);
f32 Obj_GetAnimSpeed(Obj006320b0 *obj);
i32 FUN_0061be20(GameObject_s *obj, f32 speed, u16 target);
i32 FUN_0061c210(GameObject_s *obj, i32 target);
i32 Unk5e1e80_Calc(Unk5e1e80 *p);
i32 FUN_0060d230(Unk0060d230Obj *o);
void SeekRotToBack(RotSeekView *o);
void FUN_0060c390(GameObject_s *obj);
void FUN_0060c520(GameObject_s *obj);
i32 FUN_005dfc80(Obj005dfc80 *o, u16 input_angle, f32 speed);
i32 FUN_005050e0(GAMEOBJECT *object);
f32 FUN_00638800(void *spline, nuvec_s *point, nuvec_s *nearest, i32 *a, i32 *b);

// from lb1 batman/move_unk.cpp
void FUN_004d1050(GAMEOBJECT *object) {
    GAMEPAD *pad;
    GAMEOBJECT *operator_object;
    i32 current_animation;
    u16 input_angle;
    f32 desired_speed;
    f32 turn_override;
    i32 heading_handled;
    u64 context_flags;
    i32 direct_turn;
    i32 move_vertical;
    i32 separate_seek_rates;
    nuvec_s seek_rates;
    GAMEOBJECT *self = object;
    i32 lean;
    f32 turn_rate;
    f32 speed;
    f32 stop_frame;
    f32 speed_x;
    f32 speed_z;
    u16 pitch;
    u16 roll;
    nuvec_s position;
    nuvec_s *focus;
    nuvec_s target;

    pad = object->player.pad;
    operator_object = object;
    current_animation = CurrentAnim(&object->anim_packet);
    turn_override = 0.0f;
    speed_x = 0.0f;
    speed_z = 0.0f;
    heading_handled = 0;
    direct_turn = 0;
    separate_seek_rates = 0;
    Techno_FindOperator(object, &pad, &operator_object);
    desired_speed = pad->input_magnitude / operator_object->character_data->game_character->run_speed *
                    object->character_data->game_character->run_speed;

    if ((object->player.flags_e20 & 0x20) != 0 && object->player.character_context != 0x23 && object->player.character_context != 0x24) {
        GAMEOBJECT *vehicle;
        MoveInactiveVehicle(object, 0, &vehicle);
        if (vehicle != NULL) {
            object->facing_angle = object->movement_facing_angle = object->movement_angle = vehicle->movement_angle;
            object->velocity = vehicle->velocity;
            object->player.speed_boost = vehicle->player.speed_boost;
            object->player.movement_lean_angle = 0;
            object->player.tertiary_lean_angle = 0;
            object->player.secondary_lean_angle = 0;
            object->roll_angle = 0;
            object->pitch_angle = 0;
        }
        return;
    }

    object->player.flags_e20 &= ~0x20000000;
    if (MovingBackwards(object) || (object->flags_ef0 & 0x20000) != 0) {
        object->flags_ef0 |= 0x10000;
    }
    if (object->player.character_context == 0x35) {
        if (object->ground_flags != 0) {
            object->player.character_context = -1;
        } else {
            PlaySfxById(GameAudio_GetSfxId(0x79), &object->collision_position);
            object->player.context_variant_flags |= 0x200;
        }
    }
    turn_rate = 8.0f;
    input_angle = GamePad_InputAngle((GameObject_s *)object, (GAMEPAD_s *)pad);
    object->player.flags_e20 |= 0x400000;
    object->player.current_input_angle = input_angle;

    if (object->player.delayed_turn_timer > 0.0f) {
        if (pad->input_magnitude > 0.0f) {
            UAT(object, 0x1270, u16) = input_angle;
        }
        object->player.delayed_turn_timer -= FRAMETIME;
        if (object->player.delayed_turn_timer <= 0.0f) {
            object->movement_facing_angle = UAT(object, 0x1270, u16);
        }
    } else if (object->character_model != NULL &&
               (object->character_model->model_data_b[0xc] != NULL || object->character_model->model_data_b[0x77] != NULL) &&
               (object->player.character_context == -1 || object->player.character_context == 1) && pad->input_magnitude > 0.0f) {
        if (abs(RotDiff(object->movement_facing_angle, input_angle)) > 0x6aaa) {
            object->player.delayed_turn_timer = 0.2f;
            UAT(object, 0x1270, u16) = input_angle;
        }
    }

    if (object->player.character_context == 0x33 && (object->character_data->game_character->flags_090 & 0x200) != 0) {
        object->movement_mode = 2;
    } else if (object->player.character_context == 0x43 && object->player.context_variant == 5) {
        Climb_UpdateMagnetRotation(object);
    } else if (object->player.character_context == g_unk00933c18 && object->player.context_variant == 5 && object->player.suit != NULL &&
               (object->player.suit->flags & 0x40) != 0) {
        SeekRotToBack((RotSeekView *)object);
    } else if ((object->character_data->model_flags & 0x100100) == 0x100000) {
        if (object->player.action_movement_state == 1) {
            object->pitch_angle = 0;
            object->roll_angle = 0;
        } else {
            if (object->player.character_context == 0x44 || object->player.character_context == 0x6e ||
                object->player.character_context == 0x6f) {
                object->pitch_angle = SeekRot(object->pitch_angle, object->player.saved_pitch, 8.0f);
                object->roll_angle = SeekRot(object->roll_angle, 0, 8.0f);
            } else {
                object->movement_mode = 0;
                if (object->player.character_context == 0x47) {
                    zipup_s *zipup;
                    pitch = object->player.saved_pitch;
                    zipup = object->player.attached_zipup;
                    if (zipup != NULL && (zipup->flags & 1) != 0) {
                        pitch -= (i16)((f32)(object->player.context_timer / 1.5) * zipup->pitch_adjustment);
                    }
                } else {
                    pitch = 0;
                }
                object->pitch_angle = SeekRot(object->pitch_angle, pitch, 8.0f);
                object->roll_angle = SeekRot(object->roll_angle, 0, 8.0f);
            }
        }
    } else if ((*(u32 *)object->character_data->game_character->flags_098 & 0x80000) != 0) {
        object->movement_mode = 2;
        if (pad->input_magnitude > 0.0f && WORLD->grabber != NULL && (((GrabberTurn *)WORLD->grabber)->flags & 0x200) == 0) {
            NuVecRotateX(&position, &v010, (i32)(desired_speed / object->character_data->game_character->run_speed * 2730.0f));
            NuVecRotateY(&position, &position, input_angle);
            FindAnglesZX(&position, &pitch, &roll);
        } else {
            roll = 0;
            pitch = 0;
        }
        object->pitch_angle = SeekRot(object->pitch_angle, pitch, 8.0f);
        object->roll_angle = SeekRot(object->roll_angle, roll, 8.0f);
    }

    context_flags = ((CInfoEntry *)CInfo)[object->player.character_context].flags;
    if ((context_flags & 0x40) != 0) {
        if (object->velocity.x != 0.0f || object->velocity.z != 0.0f) {
            object->movement_facing_angle = NuAtan2D(object->velocity.x, object->velocity.z);
        }
    } else if ((context_flags & 0x4000) != 0) {
        object->movement_facing_angle = GameCam->input_yaw + 0x8000;
    } else if ((*(u32 *)object->character_data->game_character->flags_098 & 0x80000) != 0) {
        if (WORLD->grabber != NULL) {
            if ((((GrabberTurn *)WORLD->grabber)->flags & 0x200) != 0) {
                u16 low = ((GrabberTurn *)WORLD->grabber)->min_rot;
                u16 high = ((GrabberTurn *)WORLD->grabber)->max_rot;
                if (WorldInfo_CurrentlyActive()->current_level == g_unk009c38a4) {
                    if (pad->input_angle > 0x91c7 && pad->input_angle < 0xee38) {
                        input_angle = object->facing_angle + 0x4fa;
                    } else if (pad->input_angle > 0x11c7 && pad->input_angle < 0x6e38) {
                        input_angle = object->facing_angle - 0x4fa;
                    } else {
                        input_angle = object->movement_facing_angle;
                    }
                }
                if (pad->input_magnitude > 0.0f) {
                    u16 wanted;
                    u16 current;
                    i32 to_low;
                    i32 to_high;
                    if (low > high) {
                        u16 offset = -low;
                        high += offset;
                        wanted = input_angle + offset;
                        low = 0;
                        current = object->facing_angle + offset;
                    } else {
                        wanted = input_angle;
                        current = object->facing_angle;
                    }
                    to_low = (u16)RotDiff(wanted, low);
                    to_high = (u16)RotDiff(high, wanted);
                    if (low == 0 && high == 0) {
                        object->movement_facing_angle = input_angle;
                    } else if (wanted >= low && wanted <= high && current >= low && current <= high) {
                        if ((wanted > current && wanted - current < 0x8000) || (wanted < current && current - wanted < 0x8000)) {
                            object->movement_facing_angle = input_angle;
                        } else {
                            object->movement_facing_angle = object->facing_angle;
                        }
                    } else if (to_low > to_high && high - current < 0x638e) {
                        object->movement_facing_angle = ((GrabberTurn *)WORLD->grabber)->max_rot;
                    } else if (to_low != 0 && current - low < 0x638e) {
                        object->movement_facing_angle = ((GrabberTurn *)WORLD->grabber)->min_rot;
                    } else {
                        object->movement_facing_angle = object->facing_angle;
                    }
                }
            } else {
                focus = (nuvec_s *)FUN_00629490((GRABBER_s *)WORLD->grabber, NULL);
                object->movement_facing_angle = NuAtan2D(focus->x - object->collision_position.x, focus->z - object->collision_position.z);
            }
        }
    } else if ((object->character_data->game_character->flags_094 & 4) == 0 && object->player.character_context != 0x3d &&
               object->player.character_context != 0x15 && object->player.character_context != 0x5a &&
               object->player.character_context != 0xf && object->player.character_context != 0x68 &&
               object->player.character_context != 0x64 && object->player.character_context != 0x1f &&
               object->player.character_context != 0x3c &&
               (object->player.character_context != 0x17 || (object->flags_ef8_word & 1) != 0) &&
               object->player.character_context != 0x41 && object->player.character_context != 0xb &&
               (object->player.character_context != 0 ||
                (object->player.action_movement_state != 6 && object->player.action_movement_state != 7 &&
                 object->player.action_movement_state != 9) ||
                (object->player.jump_flags & 1) != 0) &&
               object->player.character_context != 0x47 &&
               (object->player.character_context != 0x29 || object->character_model->model_data_b[0x57] != NULL ||
                (object->character_data->game_character->flags_094 & 0x400000) != 0) &&
               ((object->flags_ef0 & 0x8000000) != 0 || CurrentAnim(&object->anim_packet) != 5) &&
               object->player.character_context != 0x35) {
        if ((object->player.character_context == 0x46 || object->player.character_context == 0x6b ||
             object->player.character_context == 0x6c) &&
            (object->player.context_phase == 1 || g_unk009333b4 == 1)) {
        } else if ((object->flags_1fc & 0x80) != 0 && object->player.character_context == 0x1b && (object->player.flags_e20 & 0x200) == 0) {
            if (object->player.context_phase == 1) {
                object->movement_facing_angle = input_angle;
            } else {
                FaceOpponent(object, NULL);
            }
            turn_override = g_unk0082c344;
        } else if (object->player.character_context == 0x54) {
            heading_handled = FUN_004f99b0((char *)object);
        } else if (object->player.character_context == 0x1c) {
            heading_handled = Move_FaceTarget((MvFaceObj *)object);
        } else if ((StartupGameFlag1 != 0 && object->player.character_context == 0x16) || object->player.character_context == 0x1b) {
            FaceOpponent(object, NULL);
        } else if (object->player.character_context == 0x22) {
            if (ForceBackPos != NULL) {
                FaceOpponent(object, ForceBackPos);
            }
        } else if (object->player.character_context == 0x1d) {
            if (object->player.force_part != NULL && (object->player.force_part->active & 1) != 0) {
                object->movement_facing_angle = NuAtan2D(object->player.force_part->position.x - object->collision_position.x,
                                                         object->player.force_part->position.z - object->collision_position.z);
            }
        } else if (object->player.character_context == 8 || object->player.character_context == 0x12) {
            if ((object->flags_1f8 & 0x40000) == 0) {
                object->movement_facing_angle = object->player.force_heading;
            }
        } else if (object->player.character_context == 0x2d) {
            if ((object->flags_1f8 & 0x40000) == 0) {
                GizGetBuildItPlayerPos(object, NULL, &position);
                if ((object->player.buildit->state_flags & 0x20) != 0) {
                    GizBuildItPushAwayFromStart(object, object->player.buildit);
                }
                object->movement_facing_angle = NuAtan2D(position.x - object->position.x, position.z - object->position.z);
            }
        } else if (object->player.character_context == 0x10 && (object->player.context_variant_flags & 0x40) == 0) {
            if (FaceOpponent(object, NULL) != 0) {
                object->movement_facing_angle += 0x8000;
            }
        } else if (object->player.character_context == 0x33) {
            if (object->velocity.x != 0.0f || object->velocity.z != 0.0f) {
                object->movement_facing_angle = NuAtan2D(object->velocity.x, object->velocity.z);
            }
        } else if (object->player.character_context == 5) {
            if ((object->player.context_variant_flags & 0xc) == 0) {
                FaceOpponent(object, NULL);
            }
        } else if (object->player.character_context == 0x26) {
            if (object->player.special_move == -1 && FaceOpponent(object, NULL) != 0 &&
                (object->player.context_variant_flags & 0x80) != 0) {
                object->movement_facing_angle += 0x8000;
            }
        } else if (object->player.character_context == 0x4b && object->player.context_phase == 1 && FaceOpponent(object, NULL) != 0) {
        } else if (object->player.character_context == 0x58) {
            heading_handled = ((i32(*)(GameObject_s *, u16))FUN_0061c210)((GameObject_s *)object, input_angle);
        } else if (object->player.character_context == 0x6d && object->player.context_phase == 0 && object->player.grapple != NULL) {
            position.x = ((Context6dTarget *)object->player.grapple)->position.x - object->position.x;
            position.y = 0.0f;
            position.z = ((Context6dTarget *)object->player.grapple)->position.z - object->position.z;
            if (position.x * position.x + position.z * position.z > 0.0001f) {
                object->movement_facing_angle = NuAtan2D(position.x, position.z);
            }
        } else if ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x2000) != 0) {
            FUN_0062dca0((Unk659c10Obj *)object);
        } else if (object->player.character_context == 0xa && (g_unk00917eb8[object->player.context_animation].flags & 0xe000) != 0) {
            object->movement_facing_angle = NuAtan2D(object->player.attack_target_position.x - object->position.x,
                                                     object->player.attack_target_position.z - object->position.z);
            u32 action_flags = APIActionInfo[object->player.context_animation].flags;
            if ((action_flags & 0x2000) != 0) {
                object->movement_facing_angle += 0x4000;
            } else if ((action_flags & 0x4000) != 0) {
                object->movement_facing_angle -= 0x4000;
            } else {
                object->movement_facing_angle += 0x8000;
            }
        } else if (object->player.character_context == 0xc) {
            if (object->player.block_latch == 0) {
                focus = NULL;
                if (object->player.blocked_bolt != NULL) {
                    if (object->player.blocked_bolt->active != 0) {
                        focus = &object->player.blocked_bolt->position;
                    }
                } else if (object->player.block_attacker != NULL) {
                    if ((object->player.block_attacker->flags_1fc_word & 0x1000) != 0 && object->player.block_attacker->dead == 0) {
                        focus = &object->player.block_attacker->position;
                    }
                } else if (object->player.blocked_part != NULL && (object->player.blocked_part->active & 1) != 0) {
                    focus = &object->player.blocked_part->position;
                }
                if (focus != NULL) {
                    object->movement_facing_angle = NuAtan2D(focus->x - object->position.x, focus->z - object->position.z);
                }
            }
        } else if (object->player.character_context == 0x18) {
            focus = NULL;
            if (object->player.incoming_bolt != NULL) {
                if (object->player.incoming_bolt->active != 0) {
                    focus = &object->player.incoming_bolt->position;
                }
            } else if (object->player.incoming_melee != NULL) {
                if ((object->player.incoming_melee->flags_1fc_word & 0x1000) != 0 && object->player.incoming_melee->dead == 0) {
                    focus = &object->player.incoming_melee->position;
                }
            } else if (object->player.incoming_part != NULL && (object->player.incoming_part->active & 1) != 0) {
                focus = &object->player.incoming_part->position;
            }
            if (focus != NULL) {
                object->movement_facing_angle = NuAtan2D(focus->x - object->position.x, focus->z - object->position.z);
            }
        } else if (object->player.character_context == 0x25 && object->player.context_animation != 0x58) {
            FaceOpponent(object, NULL);
        } else if (object->player.character_context == 0 && object->player.action_movement_state == 3) {
            FaceOpponent(object, NULL);
        } else if (object->player.character_context == 0x66 && FUN_005d64b0((char *)object) != 0) {
        } else if (object->player.character_context == 0x6d && Unk005d6030((Unk005d6030Obj *)object) != 0) {
        } else if (object->context_target_position != NULL) {
            FaceOpponent(object, object->context_target_position);
            object->movement_facing_angle += 0x8000;
        } else if (pad->operator_data != NULL && (((CInfoEntry *)CInfo)[object->player.character_context].flags & 1) == 0) {
            focus = pad->operator_data;
            object->movement_facing_angle = NuAtan2D(focus->x - object->position.x, focus->z - object->position.z);
        } else if (object->player_index != -1 && object->player_index == BonusWinner) {
            object->movement_facing_angle = NuAtan2D(GameCam->position.x - object->position.x, GameCam->position.z - object->position.z);
        } else if (pad->input_magnitude > 0.0f &&
                   ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 1) == 0 || SuperCarry_Carrying(object) ||
                    WhipObjCheck((WhipObjView *)object) ||
                    (object->player.character_context == 0x20 && (object->portal_flags & 0x400) != 0)) &&
                   object->player.delayed_turn_timer <= 0.0f && object->player.character_context != 0x13 &&
                   (object->flags_ef4 & 0x400) == 0 &&
                   (object->player.character_context != 0 || (object->player.jump_flags & 1) != 0 ||
                    object->player.action_movement_state == 0 || object->player.action_movement_state == 5 ||
                    object->player.action_movement_state == 8)) {
            if ((object->flags_1fc & 0x80) != 0 || object->player.character_context != -1 || object->ground_flags != 0 ||
                IsAFallAnim(CurrentAnim(&object->anim_packet)) == 0) {
                object->movement_facing_angle = input_angle;
            }
            if (object->player.character_context == 0x20 && (object->portal_flags & 0x400) != 0) {
                object->movement_facing_angle += 0x8000;
            }
        }
    }

    if (heading_handled == 0) {
        if (object->player.character_context == 0x33 || (object->flags_ef0 & 0x1000) != 0 ||
            (object->id == id_Boss_Spider && object->player.character_context == 0x26 &&
             (object->player.context_variant_flags & 0x80000000) == 0)) {
            direct_turn = 1;
        } else {
            direct_turn = 0;
        }
        if (object->id == id_Boss_Spider && object->player.character_context == 0x26 &&
            (object->player.context_variant_flags & 0x80000000) != 0) {
            turn_rate = 0.0f;
        }
        if (SuperCarry_Carrying(object)) {
            turn_rate = object->player.context_hover_target_y * turn_rate;
        } else if (object->player.character_context != 0x1c && object->player.character_context != 0x33) {
            if (turn_override != 0.0f) {
                turn_rate *= turn_override;
            } else {
                f32 factor = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z),
                                               object->character_data->game_character->tiptoe_speed,
                                               object->character_data->game_character->run_speed);
                factor =
                    (object->character_data->game_character->turn_rate_2 - object->character_data->game_character->turn_rate) * factor +
                    object->character_data->game_character->turn_rate;
                turn_rate = factor * turn_rate;
            }
        }
        if ((object->flags_ef0 & 0x20000) != 0 && (((CInfoEntry *)CInfo)[object->player.character_context].flags & 1) == 0) {
            object->movement_facing_angle += 0x8000;
        }
        if ((object->flags_ef0 & 0x1000) != 0) {
            object->movement_angle = object->facing_angle = object->movement_facing_angle;
        } else if (direct_turn == 0 &&
                   (turn_override != 0.0f || (((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x200000000ULL) != 0 ||
                    (object->character_data->game_character->flags_090 & 0x100) != 0 || SuperCarry_Carrying(object) ||
                    WhipObjCheck((WhipObjView *)object))) {
            if ((object->character_data->game_character->flags_090 & 0x100) == 0) {
                if (object->player.character_context == 0x4b) {
                    turn_rate *= 0.333f;
                } else if (object->player.character_context == 0x62) {
                    turn_rate *= 0.5f;
                }
            }
            object->facing_angle = TurnRot(object->facing_angle, object->movement_facing_angle, (i32)(turn_rate * 16384.0f), NULL);
            object->movement_angle = SeekRot(object->movement_angle, object->facing_angle, 10.0f);
            object->movement_facing_angle = object->facing_angle;
        } else if ((*(u32 *)object->character_data->game_character->flags_098 & 0x80000) != 0 && WORLD->grabber != NULL &&
                   (((GrabberTurn *)WORLD->grabber)->flags & 0x200) != 0 && WORLD->current_level == g_unk009c38a4) {
            object->facing_angle = SeekRot(object->facing_angle, object->movement_facing_angle, 5.0f);
            object->movement_angle = object->facing_angle;
        } else {
            object->facing_angle = SeekRot(object->facing_angle, object->movement_facing_angle, turn_rate);
            object->movement_angle = object->facing_angle;
        }
    }

    if (FUN_005c81f0((GameObject_s *)object)) {
        object->target_velocity.y = object->player.attached_tube->momentum_y;
    } else {
        object->target_velocity.y = 0.0f;
    }
    move_vertical = 0;
    seek_rates.x = object->character_data->game_character->slow_down_time;
    if (object->movement_direction.x != 0.0f || object->movement_direction.z != 0.0f) {
        object->target_velocity.x = object->movement_direction.x;
        object->target_velocity.z = object->movement_direction.z;
        object->movement_direction.z = 0.0f;
        object->movement_direction.x = 0.0f;
        object->player.flags_e20 |= 0x20000000;
    } else if ((object->flags_ef8_word & 0x1000) != 0 || (g_unk00933cf0 != -1 && object->player.character_context == g_unk00933cf0)) {
        object->position = object->start_position;
        object->collision_position = object->initial_position;
        object->target_velocity.x = SeekValF(object->target_velocity.x, 0.0f, 5.0f);
        object->target_velocity.z = SeekValF(object->target_velocity.z, 0.0f, 5.0f);
    } else if (object->player.character_context == 0x57) {
        object->position = object->start_position;
        object->collision_position = object->initial_position;
        object->velocity = v000;
    } else if (object->player.character_context == 0x45) {
        move_vertical = FUN_0062dd60((GameObject_s *)object, input_angle);
    } else if (object->player.character_context == 0x55) {
        move_vertical = FUN_005c6330((Unk005c6330Obj *)object);
    } else if (object->player.character_context == 0x69) {
        move_vertical = FUN_00642a10((GameObject_s *)object);
    } else if (object->player.character_context == 0x62 && (object->player.context_variant_flags & 0x200000) != 0) {
        move_vertical = FUN_005e8200((Unk005e8200Obj *)object);
    } else if (object->player.character_context == 0x5b) {
        move_vertical = Unk5e1e80_Calc((Unk5e1e80 *)object);
    } else if (object->player.character_context == 0x67) {
        move_vertical = FUN_0060d230((Unk0060d230Obj *)object);
    } else if (object->player.character_context == 0x27 || object->player.character_context == 0x28 ||
               object->player.character_context == 0x59) {
        object->velocity.x = object->target_velocity.x = NuSinApprox(object->movement_facing_angle);
        object->velocity.z = object->target_velocity.z = NuCosApprox(object->movement_facing_angle);
        if (UAT(object, 0x14dc, PushSpline *) != NULL && UAT(object, 0x14dc, PushSpline *)->kind == g_unk00ad2c70) {
            nuvec_s nearest;
            nuvec_s offset;
            i32 a;
            i32 b;
            f32 distance;
            f32 length;
            FUN_00638800(UAT(object, 0x14dc, PushSpline *)->spline, &object->collision_position, &nearest, &a, &b);
            NuVecSub(&offset, &nearest, &object->collision_position);
            distance = NuVecMag(&offset);
            NuVecScale(&offset, &offset, 10.0f);
            length = NuVecMag(&offset);
            if (length * FRAMETIME > distance) {
                NuVecScale(&offset, &offset, distance / length);
            }
            NuVecAdd(&object->target_velocity, &object->target_velocity, &offset);
            UAT(object, 0x14dc, PushSpline *) = NULL;
        }
    } else if (object->player.character_context == 0x4e) {
        move_vertical = FUN_005c7280((GameObject_s *)object);
    } else if (object->player.character_context == 0x43) {
        move_vertical = FUN_005c6cd0((GameObject_s *)object, input_angle);
        if (object->player.context_variant != 5) {
            seek_rates.x = seek_rates.y = seek_rates.z = 10.0f;
        }
    } else if (object->player.character_context == 0x46 || object->player.character_context == 0x6b ||
               object->player.character_context == 0x6c) {
        Techno_SetUnk15c2((TechnoView_0059fd60 *)object);
        move_vertical = FUN_0059fbd0((char *)object);
    } else if (object->player.character_context == 0x4a) {
        if ((object->flags_1f8 & 0x40000) == 0) {
            target = object->player.lever->floor_position;
            speed = object->player.context_hover_target_y * 10.0f + 5.0f;
            object->target_velocity.x = (target.x - object->position.x) * speed;
            object->target_velocity.z = (target.z - object->position.z) * speed;
        }
    } else if (object->player.character_context == 0xb) {
        if ((object->flags_1f8 & 0x40000) == 0) {
            GizPanel_GetAbsTargetPos(object->player.panel, &target, 1);
            speed = object->player.context_hover_target_y * 10.0f + 5.0f;
            object->target_velocity.x = (target.x - object->position.x) * speed;
            object->target_velocity.z = (target.z - object->position.z) * speed;
        }
    } else if (object->player.character_context == 0x51) {
        move_vertical = FUN_0059a4f0((Unk678170Obj *)object);
    } else if (object->player.character_context == 0x53) {
        move_vertical = Unk_0040bc50((Unk0040bc50Obj *)object);
    } else if (object->player.character_context == 0x5c) {
        move_vertical = SteerTowardsTarget((SteerObj *)object);
    } else if (object->player.character_context == 0x4c) {
        move_vertical = FUN_004f8470((Unk004f8470 *)object);
    } else if (object->player.character_context == 0x56) {
        move_vertical = FUN_005050e0(object);
    } else if (object->player.character_context == 0x44 || object->player.character_context == 0x6e ||
               object->player.character_context == 0x6f) {
        move_vertical = FUN_00631430((char *)object);
    } else if (object->player.character_context == 0x4f) {
        move_vertical = FUN_004bf520(object);
        seek_rates.y = seek_rates.x;
        seek_rates.x = seek_rates.z = 2.0f;
        separate_seek_rates = 1;
    } else if (object->player.character_context == 0x58) {
        move_vertical = FUN_0061be20((GameObject_s *)object, desired_speed, input_angle);
    } else if (object->player.character_context == 0x6d) {
        move_vertical = FUN_005d6080((char *)object);
    } else if ((object->player.character_context == 0x26 || object->player.character_context == 0x62) &&
               object->player.special_move != -1 && object->player.force_target != NULL) {
        FUN_0060c390((GameObject_s *)object);
    } else if (object->player.character_context == 0x30 && object->player.special_move != -1 && object->player.force_target != NULL) {
        FUN_0060c520((GameObject_s *)object);
    } else if (object->player.character_context == 0x71) {
        FUN_0042baa0((Unk42fec0Obj *)object);
    } else if (object->player.character_context != 5 &&
               !((object->flags_ef8_word & 0x8000) != 0 && object->player.character_context == -1) &&
               AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, current_animation, &speed_x, &speed_z)) {
        if (!(CanStepBack(object) && StepBackFromTarget(object))) {
            f32 *frame;
            position.x = object->animation_speed_multiplier * speed_x;
            position.z = object->animation_speed_multiplier * speed_z;
            if ((object->flags_ef8_word & 0x8000) != 0 && object->player.character_context == 0x26) {
                position.x *= g_unk0093557c;
                position.z *= g_unk0093557c;
            }
            stop_frame = AnimStopFrame(object->character_model, current_animation);
            frame = AnimPlaying(&object->anim_packet, current_animation, 1, 0);
            if ((stop_frame > 1.0f && frame != NULL && *frame >= stop_frame) ||
                (frame != NULL && object->ground_flags != 0 && object->character_model->model_data_b[current_animation] != NULL &&
                 (object->character_model->animation_configs[current_animation]->flags & 2) == 0 && (object->anim_packet.flags & 1) != 0)) {
                object->target_velocity.x = 0.0f;
                object->target_velocity.z = 0.0f;
                if (!(object->ground_flags != 0 && object->floor_surface >= 0 && object->floor_surface < 32 &&
                      (((TurnSurface *)TerSurface)[object->floor_surface].movement_scale < 1.0f || Cheats_CheckFlags(0x20000000) != 0))) {
                    object->velocity.x = 0.0f;
                    object->velocity.z = 0.0f;
                }
            } else {
                u16 angle;
                angle = (object->character_data->game_character->flags_090 & 0x100) != 0 && direct_turn == 0
                            ? object->facing_angle
                            : object->movement_facing_angle;
                position.y = object->target_velocity.y;
                NuVecRotateY(&object->target_velocity, &position, angle);
            }
        }
    } else if (object->player.character_context == 0x33) {
        move_vertical = FUN_005dfc80((Obj005dfc80 *)object, input_angle, desired_speed);
    } else if (object->player.character_context == 0x5a) {
        if (object->player.context_phase > 0 || (object->flags_1fc & 2) != 0 || g_unk009c4644 == 0) {
            object->target_velocity.x = 0.0f;
            object->target_velocity.z = 0.0f;
        } else {
            object->target_velocity.x = -NuSinApprox(object->movement_facing_angle) * object->player.external_force.z;
            object->target_velocity.z = -NuCosApprox(object->movement_facing_angle) * object->player.external_force.z;
        }
    } else if (object->player.character_context == 0x66 && FUN_005d6470((char *)object) != 0) {
    } else {
        context_flags = ((CInfoEntry *)CInfo)[object->player.character_context].flags;
        if ((context_flags & 2) != 0) {
            object->target_velocity.x = 0.0f;
            object->target_velocity.z = 0.0f;
        } else if (object->player.character_context == 0x21) {
            object->target_velocity.x = -NuSinApprox(object->movement_facing_angle) * g_unk00916758;
            object->target_velocity.z = -NuCosApprox(object->movement_facing_angle) * g_unk00916758;
        } else if (object->player.character_context == 0x5f) {
            object->target_velocity.x = object->player.external_force.x;
            object->target_velocity.z = object->player.external_force.z;
        } else if (object->player.character_context == 0x22) {
            object->target_velocity.x = -NuSinApprox(object->movement_facing_angle) * g_unk0091676c;
            object->target_velocity.z = -NuCosApprox(object->movement_facing_angle) * g_unk0091676c;
        } else if (object->player.character_context == 0 && object->player.action_movement_state == 3) {
            if (StepBackFromTarget(object) == 0) {
                object->target_velocity.x = NuSinApprox(object->movement_facing_angle) * object->player.context_hover_target_y;
                object->target_velocity.z = NuCosApprox(object->movement_facing_angle) * object->player.context_hover_target_y;
            }
        } else if (object->player.character_context == 0xc || object->player.character_context == 0x18) {
            if (object->player.incoming_bolt != NULL && desired_speed > 0.0f && (pad->runtime_flags & 2) == 0 &&
                (object->player.character_context == 0x18 || object->player.block_latch == 0)) {
                object->target_velocity.x = NuSinApprox(input_angle) * object->character_data->game_character->run_speed;
                object->target_velocity.z = NuCosApprox(input_angle) * object->character_data->game_character->run_speed;
            } else {
                object->target_velocity.x = object->target_velocity.z = 0.0f;
            }
        } else if (object->player.character_context == 0x17 || object->player.character_context == 0x41 ||
                   object->player.character_context == 0x1f || object->player.character_context == 0x3c ||
                   (object->player.character_context == 0x29 && object->character_model->model_data_b[0x57] == NULL)) {
            object->target_velocity.x = 0.0f;
            object->target_velocity.z = 0.0f;
        } else if (object->player.character_context == 0x2d) {
            position = object->position;
            GizGetBuildItPlayerPos(object, &position, NULL);
            object->target_velocity.x = (position.x - object->position.x) * 3.0f;
            object->target_velocity.z = (position.z - object->position.z) * 3.0f;
        } else if (object->player.character_context == 0x64) {
            NuVecSub(&position, &((Context64Target *)object->player.grapple)->position, &object->position);
            object->movement_facing_angle = NuAtan2D(position.x, position.z);
            if (position.x * position.x + position.z * position.z < 0.09f) {
                object->target_velocity.x = -NuSinApprox(object->movement_facing_angle);
                object->target_velocity.z = -NuCosApprox(object->movement_facing_angle);
            } else if (((Context64Target *)object->player.grapple)->state == 0) {
                object->target_velocity.x = 0.0f;
                object->target_velocity.z = 0.0f;
            } else if (((Context64Target *)object->player.grapple)->state == 1) {
                object->target_velocity.x = 0.0f;
                object->target_velocity.z = 0.0f;
            }
        } else if (object->player.character_context == 0x1c) {
            move_vertical = ForcePushed_SetTargetMom(object, &seek_rates.x);
        } else if (object->player.character_context == 0x19 || object->player.character_context == 1 ||
                   object->player.character_context == 2 || object->player.character_context == 3 ||
                   object->player.character_context == 4 || object->player.character_context == 0xd ||
                   object->player.character_context == 0xe || object->player.character_context == 9 ||
                   object->player.character_context == 0xa || object->player.character_context == 0x16 ||
                   object->player.character_context == 0x1d || object->player.character_context == 0x1b ||
                   object->player.character_context == 0x12 || object->player.character_context == 8 ||
                   object->player.character_context == 0x13 || object->player.character_context == 0x14 ||
                   (object->player.character_context == 0 && object->player.action_movement_state == 4)) {
            if ((context_flags & 0x10) != 0) {
                AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, &position.x, &position.z);
                position.y = object->target_velocity.y;
                NuVecRotateY(&object->target_velocity, &position, object->movement_facing_angle);
            } else {
                object->target_velocity.x = object->target_velocity.z = 0.0f;
            }
        } else if (object->player.character_context == 5) {
            if ((object->player.context_variant_flags & 0x1c) == 0) {
                if (StepBackFromTarget(object) == 0) {
                    AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, &position.x, &position.z);
                    position.y = object->target_velocity.y;
                    NuVecRotateY(&object->target_velocity, &position, object->movement_facing_angle);
                }
            } else {
                object->target_velocity.x = 0.0f;
                object->velocity.x = 0.0f;
                object->target_velocity.z = 0.0f;
                object->velocity.z = 0.0f;
            }
        } else if (object->player.character_context == 0 &&
                   (object->player.action_movement_state == 2 ||
                    ((object->player.jump_flags & 1) == 0 &&
                     (object->player.action_movement_state == 6 || object->player.action_movement_state == 7 ||
                      object->player.action_movement_state == 9)))) {
            if (object->player.action_movement_state == 6 &&
                object->player.context_timer >= object->character_data->game_character->jump_duration) {
                speed = object->velocity.x = object->velocity.z = 0.0f;
            } else if (object->player.action_movement_state == 6 || object->player.action_movement_state == 7 ||
                       object->player.action_movement_state == 9) {
                speed = object->player.airborne_action_timer;
            } else {
                speed = (object->player.context_variant_flags & 0x4000) != 0 ? -object->character_data->game_character->run_speed
                                                                             : object->character_data->game_character->run_speed;
            }
            object->target_velocity.x = NuSinApprox(object->movement_facing_angle) * speed;
            object->target_velocity.z = NuCosApprox(object->movement_facing_angle) * speed;
        } else if (object->player.character_context == 0x15) {
            AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, &position.x, &position.z);
            position.y = object->target_velocity.y;
            NuVecRotateY(&object->target_velocity, &position, object->movement_facing_angle);
        } else if (object->player.character_context == 0x49) {
            object->target_velocity.x = (object->player.launch_origin.x - object->position.x) * 8.0f;
            object->target_velocity.z = (object->player.launch_origin.z - object->position.z) * 8.0f;
        } else if (object->player.character_context == 0xf) {
        } else if (object->player.character_context == 0x47) {
            if (object->player.action_movement_state == 1) {
                object->target_velocity = v000;
                object->velocity = object->target_velocity;
            } else {
                zipup_s *zipup = object->player.attached_zipup;
                if ((zipup->flags & 1) != 0) {
                    SeekVec(&object->position, &object->position, &zipup->rider_target_position, g_unk009187f4);
                } else {
                    NuVecSub(&object->target_velocity, &zipup->hook_origin, &object->position);
                    NuVecNorm(&object->target_velocity, &object->target_velocity);
                    NuVecScale(&object->target_velocity, &object->target_velocity, 2.0f);
                }
            }
            move_vertical = 1;
        } else if (object->player.character_context == 0x10) {
            if (object->player.context_animation == 0x29) {
                AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, 0x29, &position.x, &position.z);
                position.y = object->target_velocity.y;
                NuVecRotateY(&object->target_velocity, &position, object->movement_facing_angle);
            } else {
                speed = object->character_data->game_character->run_speed;
                object->target_velocity.x = NuSinApprox(object->movement_facing_angle) * speed;
                object->target_velocity.z = NuCosApprox(object->movement_facing_angle) * speed;
            }
        } else if (object->player.character_context == 0x31 && (object->flags_1fc & 0x80) != 0) {
            object->target_velocity.x = NuSinApprox(object->movement_facing_angle) * object->character_data->game_character->run_speed;
            object->target_velocity.z = NuCosApprox(object->movement_facing_angle) * object->character_data->game_character->run_speed;
        } else if ((pad->runtime_flags & 2) != 0) {
            object->target_velocity.x = 0.0f;
            object->target_velocity.z = 0.0f;
        } else if (object->player.character_context == 0x35) {
            object->target_velocity.x = 0.0f;
            object->target_velocity.z = 0.0f;
        } else if (pad->input_magnitude > 0.0f ||
                   (object->player.character_context == 0x4b && object->player.context_position_offset.x > 0.0f) ||
                   CurrentAnim(&object->anim_packet) == 0 || CurrentAnim(&object->anim_packet) == 0 ||
                   CurrentAnim(&object->anim_packet) == 0x40) {
            u16 angle;
            if ((object->flags_ef0 & 0x8000000) == 0 && IsAFallAnim(CurrentAnim(&object->anim_packet)) != 0) {
                speed = 0.0f;
            } else if ((object->flags_ef8_word & 0x8000) != 0 &&
                       (speed = AnimSpeedZ((CHARACTERMODEL_s *)object->character_model, 0x1a5)) > 0.0f) {
            } else if (object->player.character_context == 0x4b) {
                speed = Obj_GetAnimSpeed((Obj006320b0 *)object);
            } else if (g_unk00939a14(object) != 0) {
                speed = AnimSpeedZ((CHARACTERMODEL_s *)object->character_model, 0xe7);
                if (speed <= 0.0f) {
                    speed = object->character_data->game_character->run_speed * 0.5f;
                }
            } else {
                speed = desired_speed;
                if (object->id == id_YODA || object->id == id_YODA_GHOST) {
                    i32 armed;
                    if (object->player.weapon_scale == 1.0f || object->player.weapon_draw_state == 1) {
                        armed = 1;
                    } else {
                        armed = 0;
                    }
                    if (object->player.character_context == 0 && object->player.action_movement_state == 0) {
                        speed = 1.2f;
                    } else if (armed != 0 && pad->input_magnitude > 0.0f) {
                        speed = object->character_data->game_character->run_speed;
                    } else if (AnimPlaying(&object->anim_packet, 5, 1, 0) != NULL) {
                        speed = MovementWalkingSpeedPC((JObj *)object, 0.7f);
                    } else if (armed == 0 && pad->input_magnitude > 0.0f && object->player.character_context != 0) {
                        speed = object->character_data->game_character->tiptoe_speed;
                    }
                } else if ((object->character_data->game_character->flags_094 & 0x40000000) != 0) {
                    if (object->player.jump_variant_state == 1) {
                        speed = MovementWalkingSpeedPC((JObj *)object, 1.0f);
                    } else {
                        speed = object->character_data->game_character->walk_speed;
                    }
                } else if (object->id == id_GONKDROID) {
                    if (Cheat_IsOn(&g_unk009099e8[9]) == 0) {
                        if (CurrentAnim(&object->anim_packet) == 5) {
                            speed = object->character_data->game_character->run_speed * 0.5f;
                        } else {
                            speed = object->character_data->game_character->walk_speed;
                        }
                    }
                } else if (object->id == id_c3po || object->id == id_tc14) {
                    if (object->player.character_context == -1 && object->player.use_cooldown > 0.0f) {
                        speed = MovementWalkingSpeedPC((JObj *)object, 0.6f);
                    }
                } else if (object->id == id_destroyer) {
                    if (object->anim_packet.requested_animation == 5) {
                        speed *= 0.5f;
                    }
                }
            }
            if (object->player.character_context == 0 && object->player.action_movement_state == 0) {
                speed *= object->character_data->game_character->jump_move_speed_scale;
            }
            if ((object->turning_flags & 1) != 0) {
                speed *= object->character_data->game_character->backwards_factor;
            }
            angle = direct_turn == 0 && ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x200000000ULL) != 0 ||
                                         (object->character_data->game_character->flags_090 & 0x100) != 0)
                        ? object->facing_angle
                        : input_angle;
            object->target_velocity.x = NuSinApprox(angle) * speed;
            object->target_velocity.z = NuCosApprox(angle) * speed;
        } else if (object->anim_packet.blending != 0 &&
                   ((object->flags_ef8_word & 0x8000) == 0 || object->player.character_context != -1) &&
                   AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, object->anim_packet.blend_source_animation, &speed_x,
                               &speed_z) &&
                   ((object->character_model->animation_configs[object->anim_packet.blend_source_animation]->flags & 2) != 0 ||
                    object->anim_packet.blend_source_time <
                        NuAnimEndFrame(object->character_model->model_data_b[object->anim_packet.blend_source_animation]))) {
            if ((object->anim_packet.blend_source_animation >= 0x2e && object->anim_packet.blend_source_animation <= 0x3b) ||
                ((stop_frame = AnimStopFrame(object->character_model, object->anim_packet.blend_source_animation)) > 0.0f &&
                 object->anim_packet.blend_source_time >= stop_frame)) {
                object->target_velocity.x = 0.0f;
                object->target_velocity.z = 0.0f;
                if (!(object->ground_flags != 0 && object->floor_surface >= 0 && object->floor_surface < 32 &&
                      (((TurnSurface *)TerSurface)[object->floor_surface].movement_scale < 1.0f || Cheats_CheckFlags(0x20000000) != 0))) {
                    object->velocity.x = 0.0f;
                    object->velocity.z = 0.0f;
                }
            } else {
                u16 angle;
                angle = direct_turn == 0 && ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 0x200000000ULL) != 0 ||
                                             (object->character_data->game_character->flags_090 & 0x100) != 0)
                            ? object->facing_angle
                            : object->movement_facing_angle;
                position.x = object->animation_speed_multiplier * speed_x;
                position.y = object->target_velocity.y;
                position.z = object->animation_speed_multiplier * speed_z;
                NuVecRotateY(&object->target_velocity, &position, angle);
            }
        } else {
            object->target_velocity.x = 0.0f;
            object->target_velocity.z = 0.0f;
        }
    }

    if ((object->flags_ef0 & 0x20000) != 0) {
        NuVecRotateY(&object->target_velocity, &object->target_velocity, 0x8000);
    } else if ((object->flags_1fc & 0x80) != 0 && (object->character_data->game_character->flags_090 & 0x100) != 0) {
        FUN_006337a0((Unk6757a0Obj *)object, &object->target_velocity);
    }

    if (object->player.character_context == 0x4b) {
        f32 height;
        height = (object->collision_max.y - object->collision_min.y) * Unk_00631a70((JObj *)object) + object->collision_min.y;
        height += object->player.context_position_offset.y;
        object->target_velocity.y = (object->water_height - height) * 3.0f;
        if (Unk_00631a40((GameObject_s *)object) != 0 && (object->flags_ef8_word & 0x1000) == 0 &&
            (g_unk00933cf0 == -1 || object->player.character_context != g_unk00933cf0)) {
            if ((object->player.pad->buttons_held & g_unk00933130) != 0) {
                if (object->upper_position.y < object->water_height) {
                    object->target_velocity.y = 0.6f;
                }
                move_vertical = 1;
            } else {
                object->target_velocity.y = 0.0f;
            }
        } else {
            move_vertical = 1;
        }
        seek_rates.y = object->character_data->game_character->slow_down_time;
        seek_rates.x = seek_rates.z = g_unk00939a08;
    } else if (separate_seek_rates == 0) {
        if (move_vertical != 0) {
            seek_rates.y = seek_rates.z = seek_rates.x;
        } else {
            seek_rates.y = object->character_data->game_character->slow_down_time;
            seek_rates.z = seek_rates.x;
        }
    }
    if (!(StartupGameFlag0 != 0 && g_unk009c38fc != NULL && WORLD->current_level == g_unk009c38fc && object->ground_flags != 0 &&
          object->position.y < 1.25f && (object->floor_surface == 0x11 || object->ground_layer == 8))) {
        FUN_005dfdd0((JObj *)object, &seek_rates.x);
    }

    if (object->player.character_context == 0x2b) {
        if (object->player.context_timer < 0.5f) {
            speed = 1.0f - object->player.context_timer * 2.0f;
            object->target_velocity.x = object->target_velocity.x * speed;
            object->target_velocity.z *= speed;
            if (object->player.action_movement_state == 2 || object->player.action_movement_state == 4) {
                object->target_velocity.x *= 0.5f;
                object->target_velocity.z *= 0.5f;
            }
        } else {
            object->target_velocity.x = object->target_velocity.z = 0.0f;
        }
        if (object->player.action_movement_state == 2 || object->player.action_movement_state == 4) {
            i32 effect;
            NewRumble(pad->bound_pad, qrand() * (1.0f / 65535.0f) * 0.25f, 0);
            effect = WORLD->game_debris_sys->entries[58].effect;
            if (effect != -1) {
                i32 count;
                count = ParticlesPerSecond(60.0f, FRAMETIME);
                if (count > 0) {
                    position.x = object->collision_position.x;
                    position.y = object->water_height;
                    position.z = object->collision_position.z;
                    AddVariableShotDebrisEffect(effect, &position, count, 0, 0);
                }
            }
        }
    }
    if ((object->flags_ef8_word & 0x200000) == 0 && (object->player.flags_e20 & 0x20000000) == 0 && object->ground_flags != 0 &&
        object->floor_surface != -1 && (((TurnSurface *)TerSurface)[object->floor_surface].flags & 0x100) != 0) {
        Conveyor_AdjustSpeed(&object->target_velocity);
    }
    FUN_00631f90((JObj *)object);

    if (!(move_vertical != 0 || FUN_005c81f0((GameObject_s *)object))) {
        if ((object->player.flags_e20 & 8) != 0 && object->ground_flags != 0) {
            f32 current_speed;
            f32 target_speed;
            current_speed = NuVecMag(&object->velocity);
            target_speed = NuVecMag(&object->target_velocity);
            if (target_speed > 0.0f) {
                speed = current_speed / target_speed;
                if (speed > 1.0f) {
                    speed = 1.0f - (speed - 1.0f);
                }
            } else {
                speed = 0.0f;
            }
            if (speed < 0.7f) {
                speed = 5.0f;
            } else if (speed < 0.8f) {
                speed = 4.0f;
            } else if (speed < 0.9f) {
                speed = 3.0f;
            } else if (speed < 1.0f) {
                speed = 2.0f - (speed - 0.9f) / 0.1f;
            } else {
                speed = 1.0f;
            }
            object->player.directional_seek_multiplier = SeekLinearF(object->player.directional_seek_multiplier, speed, FRAMETIME * 5.0f);
            if (object->player.directional_seek_multiplier > 1.0f) {
                seek_rates.x *= object->player.directional_seek_multiplier;
                seek_rates.z *= object->player.directional_seek_multiplier;
            }
        } else {
            object->player.directional_seek_multiplier = 1.0f;
        }
        if (object->player.character_context == 0x26) {
            object->velocity.x = object->target_velocity.x;
            object->velocity.z = object->target_velocity.z;
        } else {
            object->velocity.x = SeekValF(object->velocity.x, object->target_velocity.x, UAT(self, 0x12b4, f32) * seek_rates.x);
            object->velocity.z = SeekValF(object->velocity.z, object->target_velocity.z, UAT(self, 0x12b4, f32) * seek_rates.z);
        }
    } else {
        if (object->player.character_context == 0x47 && object->player.attached_zipup != NULL &&
            (object->player.attached_zipup->flags & 1) != 0) {
            seek_rates.x *= g_unk009187f0;
            seek_rates.y *= g_unk009187f0;
            seek_rates.z *= g_unk009187f0;
        }
        object->velocity.x = SeekValF(object->velocity.x, object->target_velocity.x, seek_rates.x);
        object->velocity.y = SeekValF(object->velocity.y, object->target_velocity.y, seek_rates.y);
        object->velocity.z = SeekValF(object->velocity.z, object->target_velocity.z, seek_rates.z);
    }

    if ((object->character_data->game_character->flags_090 & 1) != 0) {
        lean = (i32)((f32)RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME);
        if (lean < -0x10000) {
            lean = -0x10000;
        } else if (lean > 0x10000) {
            lean = 0x10000;
        }
        lean /= 4;
        if (lean < -0x2000) {
            lean = -0x2000;
        } else if (lean > 0x2000) {
            lean = 0x2000;
        }
        object->player.movement_lean_angle = SeekRot(object->player.movement_lean_angle, lean, 8.0f);
    } else {
        object->player.movement_lean_angle = 0;
    }
    if (object->player.character_context == 0x3d && object->player.context_animation != 0x85) {
        lean = object->player.context_phase == 0 ? -0x31c7 : 0x3c71;
    } else if (object->player.character_context == 0x2f && object->player.context_animation == 5) {
        lean = -0x4000;
    } else {
        lean = 0;
    }
    object->player.secondary_lean_angle = SeekRot(object->player.secondary_lean_angle, lean, 5.0f);
    FUN_005c3fb0(WORLD, (GameObject_s *)object);
}

struct TUBE_s;
struct Unk5e5570Obj;
struct Obj00631e50;

/* the vehicle bits of a player object that the shared struct leaves unnamed */
struct VehicleMoveView {
    char pad0[0x128c];
    u32 : 25;
    u32 dust_kicked : 1; // 0x128c:25 (the debris of the ridden vehicle's start was made)
    u32 : 6;
    char pad1290[0x12b8 - 0x1290];
    f32 turn_blend; // 0x12b8
    char pad12bc[0x159a - 0x12bc];
    i16 back_animation;    // 0x159a
    i16 side_animation;    // 0x159c
    i16 forward_animation; // 0x159e
};

extern AREADATA_s *g_unk009c3cd4;
extern level_data_s *g_unk009c3a9c;
extern level_data_s *g_unk009c3b60;
extern level_data_s *g_unk009c3b64;
extern level_data_s *g_unk009c3b68;
extern i32 g_unk00933174;
extern f32 g_unk00939a04;
extern f32 g_unk00ac16a0;
extern f32 g_unk009c4628;
extern i16 id_wookieflyer;
extern i16 id_speeder_land;
extern i16 id_UBOATCANNON;
u64 PlayerItems_GetAllCarriedItemFlags(GAMEOBJECT *object);
i32 Unk_00631e50(Obj00631e50 *o);
TUBE_s *FUN_005c7e40(WORLDINFO_s *world, Unk5e5570Obj *object, i32 mode);

// from lsw2 legogame/move.cpp
void FUN_004d4b30(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    GAMEOBJECT *operator_object = object;
    i32 inside = 0;
    i32 lean = 0;
    i32 stopped = 0;
    i32 ridden = 0;
    i32 ride_moves = 0;
    i32 in_tube;
    u16 narrow_angle;
    u16 input_angle;
    f32 desired_speed;
    f32 turn_scale;
    f32 speed = 0.0f;
    f32 rate;
    f32 blend;
    f32 scale;
    nuvec_s seek_rates;
    nuvec_s position;
    nuvec_s start;
    nuvec_s end;
    nuvec_s separation;
    nuvec_s delta;

    if ((*(u32 *)object->character_data->game_character->flags_098 & 0x20000) != 0 && object->player.takeover_source != NULL) {
        if ((PlayerItems_GetAllCarriedItemFlags(object->player.takeover_source) & 0x40) != 0) {
            Unk_005d8120((u8 *)object->player.takeover_source, 0x40, 0, 1, 0);
            if (object->player.pad->input_magnitude > 0.0f) {
                object->player.takeover_source->player.context_animation = 0x126;
                if (StartupGameFlag0 != 0 && object->player_controlled) {
                    Hint_SetComplete(900);
                }
            } else {
                object->player.takeover_source->player.context_animation = 0x170;
            }
            ridden = 1;
            ride_moves = Unk_00631e50((Obj00631e50 *)object->player.takeover_source);
        } else {
            stopped = 1;
            object->player.takeover_source->player.context_animation = 0x147;
        }
        if (object->character_model->model_data_b[object->player.takeover_source->player.context_animation] == NULL) {
            object->player.context_animation = 0x6c;
        }
    }
    if (object->id == id_speeder_land && WORLD->current_level == g_unk009c3a9c && NuSpecialExistsFn(&LevHSpecial[0])) {
        nuvec_s *draw_position = NuSpecialGetDrawPos(&LevHSpecial[0]);
        NuVecXZDistSqr(draw_position, &object->collision_position, &delta);
    }
    if (object->id == id_wookieflyer && object->player.character_context == 0x17) {
        ApplyGravity(object, NULL, 0.0f, 10.0f, NULL);
    }
    object->player.flags_e20 &= ~0x20000000;
    narrow_angle = (object->player.in_narrow_socket = FUN_00597ba0((GameObject_s *)object, WORLD->sock_sys, WORLD->level_idx))
                       ? object->sock_heading
                       : 0;
    if (object->player.character_context != 0x2a) {
        object->player.flags_e24 &= ~4;
    }
    object->player.previous_block_animation = -1;
    if (object->player.delayed_turn_timer > 0.0f && object->player.character_context != 0x2a && object->player.character_context != 0x36 &&
        object->player.character_context != 0x3a) {
        object->player.delayed_turn_timer -= FRAMETIME;
    }
    if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c && object->player_controlled &&
        FUN_005c7e40(WORLD, (Unk5e5570Obj *)object, 1) != NULL) {
        in_tube = 1;
        NewRumble((nupad_s *)object->player.pad->bound_pad, qrand() * 1.5259021893143654e-05, 0);
    } else {
        in_tube = 0;
    }
    Techno_FindOperator(object, &pad, &operator_object);
    if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
        desired_speed = pad->input_magnitude / operator_object->character_data->game_character->run_speed * g_unk0091677c;
    } else {
        desired_speed = pad->input_magnitude / operator_object->character_data->game_character->run_speed *
                        object->character_data->game_character->run_speed;
    }
    if ((pad->buttons_held & g_unk00933174) != 0) {
        desired_speed += UAT(object->character_data->game_character, 0xd8, f32);
    }

    if ((object->player.flags_e20 & 0x20) != 0 && object->player.character_context != 0x23 && object->player.character_context != 0x24) {
        GAMEOBJECT *vehicle;
        MoveInactiveVehicle(object, 0, &vehicle);
        if (vehicle != NULL) {
            object->facing_angle = object->movement_facing_angle = object->movement_angle = vehicle->movement_angle;
            object->velocity = vehicle->velocity;
            object->player.speed_boost = vehicle->player.speed_boost;
            object->player.movement_lean_angle = 0;
            object->player.tertiary_lean_angle = 0;
            object->player.secondary_lean_angle = 0;
        }
    } else {
        input_angle = GamePad_InputAngle((GameObject_s *)object, (GAMEPAD_s *)pad);
        object->player.flags_e20 |= 0x400000;
        object->target_velocity.y = 0.0f;
        object->player.current_input_angle = input_angle;
        if (object->player.boundary_turn_timer > 0.0f) {
            object->player.boundary_turn_timer -= FRAMETIME;
        }
        turn_scale = 0.0f;
        if ((object->flags_ef0 & 0x1000) != 0) {
            object->movement_angle = object->facing_angle = object->movement_facing_angle = input_angle;
        } else {
            if (!stopped) {
                if (desired_speed > 0.0f && object->player.character_context != 0x2a && object->player.character_context != 0x36 &&
                    object->player.character_context != 0x3a && object->player.character_context != 0x23 &&
                    object->player.character_context != 0x24 &&
                    (object->player.character_context != 0x17 || (object->flags_ef8_word & 1) != 0) &&
                    !AnimPlaying(&object->anim_packet, 0xc, 1, 1) && !AnimPlaying(&object->anim_packet, 6, 1, 1)) {
                    if (object->player.in_narrow_socket != 0 && object->player_controlled && WORLD->current_level == g_unk009c3adc &&
                        FUN_00597ba0((GameObject_s *)object, WORLD->sock_sys, WORLD->level_idx) != 0) {
                        turn_scale = 0.5f;
                    } else if (object->player.in_narrow_socket != 0 &&
                               (WORLD->current_level == g_unk009c3b60 || WORLD->current_level == g_unk009c3b64 ||
                                WORLD->current_level == g_unk009c3b68)) {
                        turn_scale = 0.5f;
                    } else if ((AREADATA_s *)WORLD->current_level == g_unk009c3b3c && disable_narrow_socks == 0) {
                        turn_scale = 0.75f;
                    } else if (object->player_controlled && g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                        turn_scale = 0.25f;
                    }
                    scale = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z),
                                              object->character_data->game_character->tiptoe_speed,
                                              object->character_data->game_character->run_speed);
                    if (scale < 0.0f) {
                        scale = 0.0f;
                    } else if (scale > 1.0f) {
                        scale = 1.0f;
                    }
                    blend =
                        (object->character_data->game_character->turn_rate_2 - object->character_data->game_character->turn_rate) * scale +
                        object->character_data->game_character->turn_rate;
                    if (ridden && !ride_moves) {
                        blend *= 0.333f;
                    }
                    if (object->player.in_narrow_socket != 0) {
                        f64 slow_down = object->player.speed_boost * -0.25;
                        blend *= slow_down + 1.0;
                        if (turn_scale != 0.0f &&
                            (!object->player_controlled || g_unk009c3c1c == NULL || (AREADATA_s *)WORLD->area != g_unk009c3c1c)) {
                            blend *= turn_scale;
                        }
                    }
                    if (object->player.character_context == 0x70) {
                        blend *= 0.7f;
                    }
                    if ((object->character_data->game_character->flags_098[3] & 1) != 0) {
                        i32 difference = RotDiff(object->facing_angle, input_angle);
                        scale = difference / 2730.0f;
                        if (scale < -1.0f) {
                            scale = -1.0f;
                        } else if (scale > 1.0f) {
                            scale = 1.0f;
                        }
                        difference = abs(difference);
                        if (difference < 0xaaa) {
                            blend *= difference / 2730.0f;
                        }
                        ((VehicleMoveView *)object)->turn_blend =
                            SeekLinearF(((VehicleMoveView *)object)->turn_blend, scale, FRAMETIME * 3.0f);
                        object->movement_facing_angle =
                            (i32)(object->movement_facing_angle + blend * 65536.0f * ((VehicleMoveView *)object)->turn_blend * FRAMETIME);
                    } else {
                        object->movement_facing_angle = TurnRot(object->movement_facing_angle, input_angle, (i32)(blend * 65536.0f), 0);
                    }
                    if (object->player.in_narrow_socket != 0) {
                        i32 difference = RotDiff(narrow_angle, object->movement_facing_angle);
                        f64 narrowing = object->player.speed_boost * -30.0;
                        i32 degrees = (i32)(narrowing + 60.0);
                        if (degrees < 0) {
                            degrees = 0;
                        }
                        if (object->player_controlled && g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                            degrees = 0;
                        } else if (turn_scale != 0.0f) {
                            degrees = (i32)(degrees * turn_scale);
                        }
                        if (abs(difference) <= 0x4000) {
                            if (difference < -degrees * 65536 / 360) {
                                object->movement_facing_angle = narrow_angle - degrees * 65536 / 360;
                            } else if (difference > degrees * 65536 / 360) {
                                object->movement_facing_angle = narrow_angle + degrees * 65536 / 360;
                            }
                        } else if (difference > 0 && difference < (180 - degrees) * 65536 / 360) {
                            object->movement_facing_angle = narrow_angle + (180 - degrees) * 65536 / 360;
                        } else if (difference < 0 && difference > (degrees - 180) * 65536 / 360) {
                            object->movement_facing_angle = narrow_angle + (degrees - 180) * 65536 / 360;
                        }
                    }
                } else if (pad->operator_data != NULL && (((CInfoEntry *)CInfo)[object->player.character_context].flags & 1) == 0) {
                    object->movement_facing_angle =
                        NuAtan2D(pad->operator_data->x - object->position.x, pad->operator_data->z - object->position.z);
                } else if (object->player.in_narrow_socket != 0 &&
                           (desired_speed == 0.0f || object->player.character_context == 0x2a || object->player.character_context == 0x36 ||
                            object->player.character_context == 0x3a)) {
                    u16 wanted = abs(RotDiff(narrow_angle, object->movement_facing_angle)) <= 0x4000 ? narrow_angle : narrow_angle + 0x8000;
                    if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                        blend = g_unk0091678c;
                    } else {
                        blend = object->character_data->game_character->turn_rate;
                    }
                    if (object->player.character_context != 0x2a && object->player.character_context != 0x36 &&
                        object->player.character_context != 0x3a) {
                        blend *= 0.25f;
                    }
                    object->movement_facing_angle = TurnRot(object->movement_facing_angle, wanted, (i32)(blend * 65536.0f), 0);
                } else if ((object->character_data->game_character->flags_098[3] & 1) != 0) {
                    scale = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z),
                                              object->character_data->game_character->tiptoe_speed,
                                              object->character_data->game_character->run_speed);
                    if (scale < 0.0f) {
                        scale = 0.0f;
                    } else if (scale > 1.0f) {
                        scale = 1.0f;
                    }
                    blend =
                        (object->character_data->game_character->turn_rate_2 - object->character_data->game_character->turn_rate) * scale +
                        object->character_data->game_character->turn_rate;
                    ((VehicleMoveView *)object)->turn_blend = SeekLinearF(((VehicleMoveView *)object)->turn_blend, 0.0f, FRAMETIME * 2.0f);
                    object->movement_facing_angle =
                        (i32)(object->movement_facing_angle + blend * 65536.0f * ((VehicleMoveView *)object)->turn_blend * FRAMETIME);
                }
            }
            if (object->player.character_context == -1 && object->contact_count != 0 &&
                MoveFabs(object->contact_normal.y) < NuSinApprox(0x7555)) {
                if (object->player_controlled && (object->character_data->game_character->flags_090 & 0x10000) == 0) {
                    u16 normal_angle = NuAtan2D(object->contact_normal.x, object->contact_normal.z);
                    if (desired_speed == 0.0f || abs(RotDiff(normal_angle, object->player.current_input_angle)) > 0x4000) {
                        i32 difference = RotDiff(normal_angle, object->movement_angle);
                        if (abs(difference) > 0x4000) {
                            u16 tangent = difference < 0 ? normal_angle - 0x4000 : normal_angle + 0x4000;
                            if (object->player.boundary_turn_timer > 0.0f &&
                                RotDiff(object->player.previous_boundary_angle, normal_angle) > 0x2aaa &&
                                abs(RotDiff(object->movement_angle, normal_angle)) >= 0x4000) {
                                object->movement_facing_angle =
                                    (i32)(object->player.previous_boundary_angle +
                                          RotDiff(object->player.previous_boundary_angle, normal_angle) * 0.5f + 32768.0f);
                                object->player.flags_e24 |= 4;
                                object->player.boundary_turn_timer = 0.1f;
                            } else {
                                object->movement_facing_angle = tangent;
                                object->player.boundary_turn_timer = 0.1f;
                                object->player.previous_boundary_angle = normal_angle;
                            }
                        }
                    }
                }
            } else if (object->player_controlled && (object->character_data->game_character->flags_090 & 0x10000) == 0 &&
                       (object->flags_ef4 & 0x80000000) == 0) {
                i32 outside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[16], &end, &start, 0);
                if (!outside) {
                    inside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[17], &end, &start, 1);
                }
                if ((object->flags_1f8 & 0x400) == 0 && (object->player.flags_e24 & 4) == 0 && (outside || inside)) {
                    nuvec_s edge;
                    edge.x = -(start.z - end.z);
                    edge.z = start.x - end.x;
                    object->movement_facing_angle = NuAtan2D(edge.x, edge.z);
                    object->player.flags_e24 |= 4;
                    object->player.boundary_turn_timer = 0.1f;
                }
            }
            if ((((CInfoEntry *)CInfo)[object->player.character_context].flags & 1) != 0 &&
                (object->id == id_STAP || object->id == id_STAP2)) {
                object->movement_angle = object->movement_facing_angle = object->facing_angle;
            } else {
                object->movement_angle = object->facing_angle = SeekRot(object->facing_angle, object->movement_facing_angle, 10.0f);
            }
        }
        if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
            seek_rates.x = g_unk00916788;
        } else if (ridden && !ride_moves) {
            seek_rates.x = 1.0f;
        } else {
            seek_rates.x = object->character_data->game_character->slow_down_time;
        }
        if ((object->character_data->game_character->flags_090 & 0x40) != 0 && object->player.takeover_source == NULL) {
            seek_rates.x = 5.0f;
        }
        if (object->movement_direction.x == 0.0f && object->movement_direction.z == 0.0f) {
            if (stopped) {
                object->target_velocity.x = object->target_velocity.z = 0.0f;
            } else {
                if (object->player.character_context == 0x70) {
                    object->player.speed_boost = object->player.context_hover_target_y;
                    scale = 1.0f;
                } else if (object->player.character_context == 0x3a) {
                    object->player.speed_boost = scale = 1.0f;
                } else if (object->player.character_context == 0x36) {
                    object->player.speed_boost =
                        NuSinApprox(0x4000 - (i32)((1.0f - object->player.context_timer / object->player.context_duration) * -65536.0f));
                    scale = 1.0f;
                } else if (object->player.character_context == 0x2a) {
                    f32 half = object->player.context_duration * 0.5f;
                    if (object->player.context_timer >= half) {
                        scale = 1.0f - (object->player.context_duration - object->player.context_timer) / half;
                    } else {
                        scale = -(1.0f - object->player.context_timer / half);
                    }
                    object->player.speed_boost = scale;
                    scale = 1.0f;
                } else {
                    scale = 1.0f;
                    if (object->player_index != -1 && g_unk00ac16a0 > 0.0f && (MiniCutCam == 0 || !object->ai_controlled)) {
                        object->player.speed_boost = g_unk009c4628;
                    } else {
                        f32 time;
                        if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                            time = g_unk00916784;
                        } else {
                            time = UAT(object->character_data->game_character, 0xbc, f32);
                        }
                        if ((AREADATA_s *)WORLD->area == g_unk009c3cd4 && object->run_speed_override != 1.0e9f) {
                            speed = FUN_004b9fd0(object, object->run_speed_override);
                        } else if (object->player_controlled && g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c &&
                                   object->player.in_narrow_socket != 0) {
                            if (pad->input_magnitude == 0.0f) {
                                speed = g_unk00916778;
                                object->player.previous_block_animation = ((VehicleMoveView *)object)->side_animation;
                            } else if (pad->input_angle < 0x3555 || pad->input_angle > 0xcaaa) {
                                speed = g_unk0091677c;
                                object->player.previous_block_animation = ((VehicleMoveView *)object)->forward_animation;
                            } else if (pad->input_angle > 0x4aaa && pad->input_angle < 0xb555) {
                                speed = g_unk00916774;
                                object->player.previous_block_animation = ((VehicleMoveView *)object)->back_animation;
                            } else {
                                speed = g_unk00916778;
                                object->player.previous_block_animation = ((VehicleMoveView *)object)->side_animation;
                            }
                            speed /= g_unk0091677c;
                            scale = 1.0f;
                        } else if (desired_speed > 0.0f && object->player.character_context != 0x23 &&
                                   object->player.character_context != 0x24) {
                            if (ridden) {
                                scale = ride_moves ? 1.0f : 0.0f;
                            } else if (object->water_intersects != 0) {
                                scale = (object->water_height - object->collision_min.y) / object->bounds_half_height;
                                if (scale < 0.0f) {
                                    scale = 0.0f;
                                } else if (scale > 0.5f) {
                                    scale = g_unk00939a04;
                                } else {
                                    scale = 1.0f - scale * 2.0f * (1.0f - g_unk00939a04);
                                }
                            }
                            if (object->run_speed_override != 1.0e9f) {
                                speed = FUN_004b9fd0(object, object->run_speed_override);
                            } else {
                                if ((AREADATA_s *)WORLD->current_level == g_unk009c3b3c && object->player_controlled &&
                                    disable_narrow_socks == 0) {
                                    speed = pad->input_magnitude / object->character_data->game_character->run_speed;
                                    speed = speed * (object->character_data->game_character->run_speed * 0.25f) +
                                            object->character_data->game_character->run_speed * 0.75f;
                                    speed = FUN_004b9fd0(object, speed);
                                } else {
                                    speed = FUN_004b9fd0(object, desired_speed);
                                }
                                if (speed > object->player.speed_boost) {
                                    if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                                        time = g_unk00916780;
                                    } else {
                                        time = object->character_data->game_character->speed_up_time;
                                    }
                                }
                            }
                        } else if ((AREADATA_s *)WORLD->current_level == g_unk009c3b3c && object->player_controlled &&
                                   disable_narrow_socks == 0) {
                            speed = FUN_004b9fd0(object, object->character_data->game_character->run_speed * 0.75f);
                        } else if (object->player_controlled && g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                            speed = g_unk00916778;
                        } else {
                            speed = 0.0f;
                            if ((g_unk00ace9a8 == 0 || object->player.in_narrow_socket != 0) && object->player_controlled &&
                                (object->flags_ef4 & 0x2000000) == 0) {
                                speed =
                                    object->character_data->game_character->idle_speed / object->character_data->game_character->run_speed;
                            }
                        }
                        rate = 1.0f / time * FRAMETIME;
                        if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                            speed *= object->player.current_speed_mul;
                        }
                        object->player.speed_boost = SeekLinearF(object->player.speed_boost, speed, rate);
                    }
                }
                if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                    speed = object->player.speed_boost * g_unk0091677c;
                } else {
                    speed = object->character_data->game_character->run_speed * object->player.speed_boost;
                }
                if (object->player.in_narrow_socket != 0) {
                    GAMEOBJECT *other = GetOtherActivePlayer(object);
                    if (other != NULL && other->player.in_narrow_socket != 0) {
                        i32 forwards = GoingForwardsAlongNarrowSock(object);
                        if (forwards == GoingForwardsAlongNarrowSock(other)) {
                            nuvec_s direction;
                            f32 along;
                            f32 distance;
                            f32 inner;
                            NuVecRotateY(&direction, &v001, object->sock_heading);
                            NuVecSub(&separation, &other->position, &object->position);
                            along = separation.x * direction.x + separation.z * direction.z;
                            distance = MoveFabs(along);
                            inner = (other->bounds_radius + object->bounds_radius) * 2.0f;
                            if (distance > inner) {
                                f32 outer = (other->bounds_radius + object->bounds_radius) * 5.0f + 0.1f;
                                f32 amount = distance > outer ? 1.0f : (distance - inner) / (outer - inner);
                                i32 ahead = forwards ? along > 0.0f : along < 0.0f;
                                f32 factor = other->dead ? 1.0f : 0.75f;
                                if (!ahead) {
                                    speed *= 1.0f - factor * amount;
                                }
                            }
                        }
                    }
                }
                object->target_velocity.z = speed * scale;
                i32 turned = 0;
                if (object->player.character_context == 0x3a) {
                    if (object->player.context_phase == 0) {
                        object->target_velocity.x = 0.4f;
                    } else {
                        object->target_velocity.x = -0.4f;
                    }
                    if (g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c) {
                        f32 roll_speed = object->target_velocity.x * 0.4f;
                        object->target_velocity.x = roll_speed * g_unk0091677c;
                    } else {
                        object->target_velocity.x *= object->character_data->game_character->run_speed;
                    }
                } else if (object->player_controlled && g_unk009c3c1c != NULL && (AREADATA_s *)WORLD->area == g_unk009c3c1c &&
                           object->player.in_narrow_socket != 0) {
                    lean = (i32)(pad->input_direction_z * 8192.0f);
                    object->target_velocity.x = pad->input_direction_z * g_unk0091677c * 0.25f;
                    NuVecRotateY(&object->target_velocity, &object->target_velocity, object->sock_heading);
                    turned = 1;
                } else {
                    object->target_velocity.x = 0.0f;
                }
                if (!turned) {
                    NuVecRotateY(&object->target_velocity, &object->target_velocity, object->facing_angle);
                }
            }
        } else {
            object->player.flags_e20 |= 0x20000000;
            object->target_velocity.x = object->movement_direction.x;
            object->target_velocity.z = object->movement_direction.z;
            object->movement_direction.x = object->movement_direction.z = 0.0f;
        }
        if (object->player_controlled) {
            FUN_006337a0((Unk6757a0Obj *)object, &object->target_velocity);
        }
        FUN_00631f90((JObj *)object);
        if ((AREADATA_s *)WORLD->current_level == g_unk009c3b3c && object->id == g_unk0090887c) {
            if (MiniCutCam == 0 && disable_narrow_socks == 0 && object->player_controlled) {
                GAMEOBJECT *other = GetOtherActivePlayer(object);
                if (other != NULL && other->dead != 0) {
                    object->target_velocity.x = 0.0f;
                    object->target_velocity.z = 0.0f;
                }
            } else if (MiniCutCam != 0) {
                object->target_velocity.x = 0.0f;
                object->target_velocity.z = 0.0f;
            }
        }
        if (object->ground_layer == 6) {
            object->target_velocity.x *= 0.6f;
            object->target_velocity.z *= 0.6f;
        }
        seek_rates.y = seek_rates.z = seek_rates.x;
        FUN_005dfdd0((JObj *)object, &seek_rates.x);
        object->velocity.x = SeekValF(object->velocity.x, object->target_velocity.x, seek_rates.x);
        object->velocity.z = SeekValF(object->velocity.z, object->target_velocity.z, seek_rates.z);
        if (in_tube) {
            object->target_velocity.y = g_unk00916770;
            object->velocity.y = SeekValF(object->velocity.y, g_unk00916770, 10.0f);
        } else if (FUN_005c81f0((GameObject_s *)object) != 0) {
            f32 climb = UAT(object->player.grapple, 0x30, f32);
            object->target_velocity.y = climb;
            object->velocity.y = SeekValF(object->velocity.y, climb, 10.0f);
        } else if (object->character_data->game_character->can_communicate && (pad->buttons_held & g_unk00933128) != 0) {
            f32 climb = object->character_data->game_character->run_speed * 0.7f;
            object->target_velocity.y = climb;
            object->velocity.y = SeekValF(object->velocity.y, climb, 3.0f);
        } else if (object->player.character_context == 0x4b) {
            f32 height = Unk_00631a70((JObj *)object) * (object->collision_max.y - object->collision_min.y) + object->collision_min.y;
            height += object->player.context_position_offset.y;
            f32 climb = (object->water_height - height) * 3.0f;
            object->target_velocity.y = climb;
            object->velocity.y = SeekValF(object->velocity.y, climb, 10.0f);
        } else if (object->character_data->game_character->can_communicate && (pad->buttons_held & g_unk00933128) == 0) {
            object->target_velocity.y = -object->character_data->game_character->run_speed * 0.7f;
            object->velocity.y = SeekValF(object->velocity.y, object->target_velocity.y, 3.0f);
        }
        if (lean != 0) {
            object->player.movement_lean_angle = SeekRot(object->player.movement_lean_angle, lean, 3.0f);
        } else if ((object->character_data->game_character->flags_090 & 1) == 0 && !ridden) {
            object->player.movement_lean_angle = SeekRot(object->player.movement_lean_angle, 0, 10.0f);
        } else {
            i32 roll;
            rate = 8.0f;
            if (ridden) {
                if (ride_moves && object->player.pad->input_magnitude > 0.0f) {
                    rate = 3.0f;
                    roll = 0x71c;
                } else {
                    rate = 3.0f;
                    roll = 0;
                }
            } else {
                if (object->player.character_context != 0x2a && object->player.character_context != 0x36 &&
                    object->player.character_context != 0x3a) {
                    roll = (i32)((f32)RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME);
                } else {
                    roll = 0;
                }
                if ((object->character_data->game_character->flags_090 & 0x10000) != 0) {
                    roll /= 4;
                    rate = 4.0f;
                } else if (turn_scale != 0.0f) {
                    roll = (i32)((1.0f / turn_scale) * roll);
                }
                if (roll < -0x10000) {
                    roll = -0x10000;
                } else if (roll > 0x10000) {
                    roll = 0x10000;
                }
                roll /= 4;
                if (roll < -0x2000) {
                    roll = -0x2000;
                } else if (roll > 0x2000) {
                    roll = 0x2000;
                }
            }
            object->player.movement_lean_angle = SeekRot(object->player.movement_lean_angle, roll, rate);
        }
        if (object->id == id_wookieflyer) {
            lean = 0;
            if (object->player.character_context != 0x17) {
                lean = (i32)(object->player.speed_boost * -2730.0f);
            }
            object->player.secondary_lean_angle = SeekRot(object->player.secondary_lean_angle, lean, 5.0f);
        }
    }
    if (object->id == id_UBOATCANNON) {
        object->flags_ef8_word |= 0x10000;
        *(u32 *)object->character_data->game_character->flags_098 &= ~0x800000;
    }
    FUN_005c3fb0(WORLD, (GameObject_s *)object);
    if (VehicleArea != 0) {
        FUN_004b9ac0((GameObject_s *)object, StartupGameFlag1 != 0);
    }
    if (ride_moves && (object->player.flags_e24 & 0x2000000) == 0) {
        NuVecRotateY(&position, &g_unk00916798, object->movement_angle);
        NuVecAdd(&position, &position, &object->position);
        if (object->water_height != 2000000.0f) {
            position.y = object->water_height;
        }
        AddGameDebris((APIDEBRISSYS *)WORLD->game_debris_sys, 0xd, &position);
        GameAudio_PlaySfx(0x56, &position, 0, 0);
        NewBuzzFrames((nupad_s *)object->player.pad->bound_pad, 1, 0);
    }
    ((VehicleMoveView *)object)->dust_kicked = ride_moves;
}

i32 Unk_004d6e70(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

i32 FUN_00597ba0(GameObject_s *object, socksys_s *system, i32 level_index);
void Torpedo_UpdateJobbies(GAMEOBJECT *object);
void TorpedoCode(GAMEOBJECT *object, i32 fire, f32 fire_cooldown);
void FUN_0060c240(GAMEOBJECT *object);
void FUN_00435570(GAMEOBJECT *object);
void Unk_00644340(void);
i32 SuperCarry_Carrying(GAMEOBJECT *object);
extern "C" void PeriscodeCode(GAMEOBJECT *object);
extern "C" void Tag_Check(GAMEOBJECT *object);

// from lb1 batman/move_unk.cpp
void MovePlayer_NETWORK(GAMEOBJECT *object) {
    f32 turn_override = 0.0f;
    f32 turn_rate = 8.0f;
    i32 direct_turn;
    i32 glow_model;
    if (object->character_data->model_flags & 0x2000) {
        object->player.in_narrow_socket = (u8)FUN_00597ba0((GameObject_s *)object, WORLD->sock_sys, WORLD->level_idx);
    }
    if ((object->flags_1fc & 0x80) && object->player.character_context == 0x1b && !(object->player.flags_e20 & 0x200)) {
        if (object->player.context_phase != 1) {
            FaceOpponent(object, 0);
        }
        turn_override = g_unk0082c344;
    }
    if (object->player.character_context == 0x33 || (object->flags_ef0 & 0x1000)) {
        direct_turn = 1;
    } else {
        direct_turn = 0;
    }
    if (SuperCarry_Carrying(object)) {
        turn_rate = object->player.context_hover_target_y * 8.0f;
    } else if (object->player.character_context != 0x1c && object->player.character_context != 0x33) {
        if (turn_override != 0.0f) {
            turn_rate = turn_override * 8.0f;
        } else {
            turn_rate = object->character_data->game_character->turn_rate * 8.0f;
        }
    }
    if ((object->flags_ef0 & 0x20000) && !(CInfo[object->player.character_context].flags & 1)) {
        object->movement_facing_angle += 0x8000;
    }
    if (object->flags_ef0 & 0x1000) {
        object->facing_angle = object->movement_facing_angle;
        object->movement_angle = object->movement_facing_angle;
    } else if (!direct_turn && (turn_override != 0.0f || (CInfo[object->player.character_context].flags & 0x200000000ULL) ||
                                (object->character_data->game_character->flags_090 & 0x100) || SuperCarry_Carrying(object))) {
        if (object->player.character_context == 0x4b && !(object->character_data->game_character->flags_090 & 0x100)) {
            turn_rate *= 0.333f;
        }
        object->facing_angle = TurnRot(object->facing_angle, object->movement_facing_angle, (i32)(turn_rate * 16384.0f), 0);
        object->movement_angle = SeekRot(object->movement_angle, object->facing_angle, 10.0f);
        object->movement_facing_angle = object->facing_angle;
    } else {
        object->facing_angle = SeekRot(object->facing_angle, object->movement_facing_angle, turn_rate);
        object->movement_angle = object->facing_angle;
    }
    if (object->player.torpedo != NULL && (object->flags_1fc_word & 0x1000) && object->dead == 0 && !(object->player.flags_e20 & 0x20)) {
        Torpedo_UpdateJobbies(object);
    }
    FUN_0060c240(object);
    if (SuperWeirdo(object) && !(object->character_data->model_flags & 8)) {
        glow_model = 0x10c;
    } else {
        glow_model = object->player.blade_index == -1 ? 0x10c : BladeTab[object->player.blade_index].glow_model;
        if (glow_model == -1) {
            glow_model = 0x10c;
        }
    }
    Tag_Check(object);
    ForcePushCode((MoveObj *)object, 0);
    object->player.glow_radius = 1.0f;
    ForceGlowCode((MoveObj *)object, glow_model);
    TorpedoCode(object, 0, 0.0f);
    PeriscodeCode(object);
    WorldInfo_CurrentlyActive();
    if (object->id == id_SNAKE) {
        if (object->snake_body == NULL) {
            CreateSnakeBody(object, 11);
        }
        if (object->snake_body != NULL) {
            UpdateSnakeBody(object);
        }
    }
    object->previous_floor_height = object->floor_height;
    object->flags_ef0 &= ~0x10000;
    object->start_position = object->position;
    object->initial_position = object->collision_position;
    object->previous_ground_flags = object->ground_flags;
    object->previous_movement_angle = object->movement_angle;
    ((void (*)(GAMEOBJECT *))Unk_00644340)(object);
    if ((i8)object->player_slot != -1) {
        TractorBeamCode(object);
    }
    {
        u32 flags = object->flags_1fc_word;
        object->previous_velocity.x = object->velocity.x;
        object->previous_velocity.y = object->velocity.y;
        object->previous_velocity.z = object->velocity.z;
        object->flags_ef0 &= ~0x1000;
        object->flags_1fc_word = (flags & ~4) | 0x10000;
        object->excluded_platform_id = -1;
        object->target_velocity = object->velocity;
    }
    APIObjectVelocities(object);
    GameObjectOrigin(object);
    FUN_00435570(object);
}

static void DeactivatedCode(GAMEOBJECT *object) {
    i32 controlled = 0;
    i32 i;
    i32 kind;
    i32 count;
    i32 selected;
    i32 valid;
    f32 duration;
    f32 range;
    f32 *playing;
    GAMEOBJECT *targets[10];
    GAMEOBJECT *candidate;
    GAMEOBJECT *target;
    GAMEOBJECT *player;
    if (object->player.character_context == CHARACTER_CONTEXT_ACTIVATE) {
        if (AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        object->player.context_duration += FRAMETIME;
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_ONLY_ACTIVE_WHEN_TAKEN_OVER) != 0) {
        for (i = 0; i < 8; ++i) {
            player = Player[i];
            if (player != NULL && player->player.character_context == CHARACTER_CONTEXT_TECHNO && player->player.techno != NULL &&
                player->player.techno->controlled_object == object) {
                controlled = 1;
            }
        }
        if (controlled || object->player.takeover_source != NULL || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                ActivatePlayer(object);
            }
        } else if (object->player.character_context != CHARACTER_CONTEXT_BUCK && object->player.character_context != 0x2b &&
                   object->player.character_context != 0x4b) {
            if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                object->player.context_timer = 1000000000.0f;
            } else {
                DeactivatePlayer(object, 1000000000.0f, NULL);
            }
        }
    }
    if (object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED) {
        return;
    }
    playing = NULL;
    if (object->character_model->model_data_b[object->player.context_animation] != NULL) {
        playing = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (playing == NULL) {
            return;
        }
    }
    object->player.context_duration = object->player.context_duration + FRAMETIME;
    if (playing != NULL) {
        if (object->player.context_animation == ACTION_DEACTIVATE) {
            if (object->player.context_duration >= AnimDuration(object->id, 0x81, 0.0f, 0.0f, 1)) {
                if (object->character_model->model_data_b[0x41] == NULL) {
                    ActivatePlayer(object);
                    return;
                }
                object->player.context_animation = ACTION_DEACTIVATED;
                if (object->player.context_timer != 1000000000.0) {
                    object->player.context_timer -= object->player.context_duration;
                }
                object->player.context_duration = 0.0f;
            }
        } else if ((object->character_model->animation_configs[object->player.context_animation]->flags & CHARANIM_CYCLE) == 0 &&
                   object->player.context_duration >= AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 1)) {
            ActivatePlayer(object);
            return;
        }
    }
    if (object->player.context_timer != 1000000000.0 && object->player.context_duration > object->player.context_timer) {
        ActivatePlayer(object);
    } else if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) != 0) {
        SetProtocolDroidDeactivatedAction(object);
    }
    if (!(object->player.context_hover_target_y > 0.0f)) {
        return;
    }
    object->player.context_hover_target_y -= FRAMETIME;
    if (!(object->player.context_hover_target_y <= 0.0f)) {
        return;
    }
    if (object->player.action_movement_state == 2) {
        range = 3.0f;
        kind = 2;
        duration = DEACTIVATEDTIME;
    } else {
        if (!ForcePush_SuperMindTrick || object->player.action_movement_state != 1) {
            return;
        }
        range = 1.0f;
        kind = 1;
        duration = 5.0f;
    }
    range *= range;
    count = 0;
    candidate = Obj;
    for (i = 0; i < HIGHGAMEOBJECT && count < 10; ++i, ++candidate) {
        target = candidate;
        valid = 0;
        if (kind == 1) {
            valid = DeactivatedMindTrickFilter(target, object);
        } else if (kind == 2) {
            valid = DeactivatedZapFilter(object, target);
        }
        if (valid != 0 && NuVecDistSqr(&target->collision_position, &object->collision_position, NULL) < range) {
            targets[count++] = target;
        }
    }
    if (count > 1) {
        selected = qrand() / (0xffff / count + 1);
    } else if (count == 1) {
        selected = 0;
    } else {
        selected = -1;
    }
    if (selected == -1) {
        return;
    }
    target = targets[selected];
    if (DeactivatePlayer(target, duration, NULL)) {
        target->player.action_movement_state = (u8)kind;
        target->player.context_variant_flags =
            (target->player.context_variant_flags & ~0x200) | (object->player.context_variant_flags & 0x200);
        if (target->player.action_movement_state == 2) {
            PlaySfx("R2Zap", &object->collision_position);
            AddGameDebris(WORLD->game_debris_sys, ((target->player.context_variant_flags >> 9) & 1) != 0 ? 1 : 3,
                          &target->collision_position);
            GameCam_HitJudder();
        }
        target->player.context_hover_target_y = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.3f + 0.2f);
        if (target->id == id_JAWA) {
            PlaySfx("Jawa_Dizzy", &target->collision_position);
        }
    }
}

// from lb1 legogame/move_unk.cpp
extern "C" void StartQuickShoot(GAMEOBJECT *object, i32 action) {
    i32 bolt_id;
    NUVEC direction;
    f32 range;
    f32 range_squared;
    GAMEOBJECT *target;
    object->player.flags_e20 &= ~0x800;
    bolt_id = FUN_00413190((GameObject_s *)object, 0);
    BoltSys->shoot_direction(object, &direction);
    range = BoltType_FindByID(bolt_id, WORLD)->lifetime * (f64)BoltType_FindByID(bolt_id, WORLD)->speed;
    range_squared = range * range;
    target = FUN_005b14d0(object, &object->collision_position, &direction, range, range_squared, 0, 1, 0, bolt_id, 0.0f, 0, 0);
    if (target != NULL) {
        SetObjTarget(object, target);
    } else if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
               GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, object, &object->collision_position, &direction, range, range_squared, 1,
                                          0, bolt_id) == 0) {
        GIZMOBLOWUP *blowup = FUN_005c3ba0(object, &object->collision_position, &direction, range, range_squared, 1, 0, bolt_id, 0);
        if (blowup != NULL) {
            FUN_004cb560((Unk004cb560Obj *)object, (Unk004cb560Src *)blowup);
        } else {
            PART *part = TargetPart(object, &object->collision_position, &direction, range, range_squared, 1, bolt_id);
            if (part != NULL) {
                SetPartTarget(object, part);
            } else {
                target =
                    FUN_005b14d0(object, &object->collision_position, &direction, range, range_squared, 0x200, 1, 0, bolt_id, 0.0f, 0, 0);
                if (target != NULL) {
                    SetObjTarget(object, target);
                }
            }
        }
    }
    object->player.character_context = 0xa;
    object->player.context_animation = action;
    object->player.context_timer = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, action != 0x57);
    ResetAnimPacket(&object->anim_packet, -1);
    object->anim_packet.flags |= 0x10;
    ShootThisFrame(object, NULL, FUN_00413190((GameObject_s *)object, 0),
                   AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 1) > 1.0f ? 1 : 3);
    object->player.quick_shoot_timer = 0.0f;
    ++object->player.action_suppressed;
    SetWeaponOut(object);
}

// from lb1 legogame/move_unk.cpp
static void DodgeCode(char *object, i32 action_pressed, i32 jump_pressed) {
    if (OF5(u8, 0x9c5) == 0x25) {
        if (action_pressed != 0) {
            OF5(u8, 0x9c1) = 2;
        } else if (jump_pressed != 0 && OF5(i16, 0x9ba) == 0x58) {
            OF5(u8, 0x9c1) = 1;
        }
        if (AnimPlaying((ANIMPACKET *)(object + 8), OF5(i16, 0x9ba), 1, 0) == NULL) {
            return;
        }
        f32 remaining = OF5(f32, 0x980) - FRAMETIME;
        OF5(f32, 0x980) = remaining;
        if (!(remaining <= 0.0f)) {
            return;
        }
        OF5(u8, 0x9c5) = 0xff;
        ResetAnimPacket((ANIMPACKET *)(object + 8), -1);
        OF5(f32, 0x70) = 0.0f;
        OF5(f32, 0x68) = 0.0f;
        if (FaceOpponent((gameobject_s *)object, NULL) != 0) {
            OF5(u16, 0x246) = OF5(u16, 0x5a);
            OF5(u16, 0x58) = OF5(u16, 0x5a);
        }
        if (OF5(u8, 0x9c1) == 2 && FUN_005d5510((GameObject_s *)object) != 0) {
            if (OF5(i16, 0x9ba) == 0x58 && *(f32 *)(OF5(char *, 0x1114) + 0x28) > 0.0f) {
                SetWeaponOut((gameobject_s *)object);
                ShootThisFrame((GAMEOBJECT *)object, NULL, FUN_00413190((GameObject_s *)object, 0), 3);
            } else {
                StartQuickShoot((gameobject_s *)object, OF5(i16, 0x15a4));
            }
            OF5(f32, 0x11c0) = AnimDuration(OF5(i16, 0x150c), OF5(i16, 0x9ba), 0.0f, 0.0f, 1);
            return;
        }
        if (OF5(u8, 0x9c1) == 1 && OF5(u8, 0x24d) != 0) {
            FUN_005b5f40(object, 0, -1);
        }
        return;
    }
    if ((OF5(u8, 0x1fc) & 0x80) == 0 || OF5(u8, 0x24d) == 0 ||
        (OF5(u8, 0x9c5) != 0xff && (OF5(u8, 0x9c5) != 0xa || OF5(i16, 0x9ba) == 0x57))) {
        return;
    }
    char *data = *(char **)(OF5(char *, 0x54) + 0x24);
    if (!((f64) * (f32 *)(OF5(char *, 0x1114) + 0x28) <= ((f64) * (f32 *)(data + 0x58) + *(f32 *)(data + 0x54)) * 0.5)) {
        return;
    }
    void *bolt = FindIncomingBolt((gameobject_s *)object, 1, 1);
    OF5(void *, 0x1174) = bolt;
    if (bolt != NULL && action_pressed != 0) {
        StartDodge((GAMEOBJECT *)object);
    }
}

// from lb1 legogame/move_unk.cpp
static void ForceDeflectCode(char *object, i32 pressed, i32 held) {
    char *assist = NULL;
    i32 waiting = NetCharMatches((NetCharView *)object, 0x1d);
    char *part;
    if (OF5(u8, 0x9c5) == 0x1d) {
        OF5(u32, 0x1288) |= 0x80000;
        OF5(f32, 0x980) += FRAMETIME;
        if (OF5(u8, 0x1fc) & 0x80) {
            NewRumble(*OF5(nupad_s **, 0x1114), (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.6f), 0);
        }
        if (OF5(char *, 0x1128) != NULL) {
            nuvec_s direction;
            nuvec_s velocity;
            *(u32 *)(OF5(char *, 0x1128) + 0x228) |= 1;
            *(u32 *)(OF5(char *, 0x1128) + 0x10c) &= ~0x4000;
            if ((f64)OF5(f32, 0x980) < (f64)0.2f) {
                *(f32 *)(OF5(char *, 0x1128) + 0x84) =
                    SeekValF(*(f32 *)(OF5(char *, 0x1128) + 0x84), g_unk00918148 * 0.5, g_unk0091814c + g_unk0091814c);
            }
            part = OF5(char *, 0x1128);
            if (*(char **)(part + 0xd4) != NULL && *(i8 *)(*(char **)(part + 0xd4) + 0x24c) == -1) {
                NuVecSub(&direction, (nuvec_s *)(*(char **)(part + 0xd4) + 0x80), (nuvec_s *)(part + 0x30));
                NuVecNorm(&direction, &direction);
            } else {
                NuVecRotateY(&direction, &v001, OF5(u16, 0x58));
            }
            NuVecScale(&velocity, &direction, g_unk00918148);
            SeekVec((nuvec_s *)(OF5(char *, 0x1128) + 0x80), (nuvec_s *)(OF5(char *, 0x1128) + 0x80), &velocity, g_unk0091814c);
            OF5(char *, 0xb50) = OF5(char *, 0x1128);
            OF5(u8, 0xb6b) = 3;
            SetHeadTarget((GAMEOBJECT *)object, (nuvec_s *)(OF5(char *, 0x1128) + 0x30), 3, 1.0f, 0.0f, 0.0f);
            if (*(void **)(OF5(char *, 0x1128) + 0x1b4) == (void *)&BobaRocket_Move) {
                *(void **)(OF5(char *, 0x1128) + 0x1b4) = NULL;
                *(void **)(OF5(char *, 0x1128) + 0x1b8) = NULL;
                *(u32 *)(OF5(char *, 0x1128) + 0x10c) &= ~0x4000;
                *(u32 *)(OF5(char *, 0x1128) + 0x10c) |= 0x80;
                PartRandomizeSeedsUnk(OF5(char *, 0x1128));
            }
        }
        if ((held != 0 || (OF5(u32, 0x1374) & 0x400) != 0) && OF5(char *, 0x1128) != NULL && (f64)OF5(f32, 0x988) >= (f64)0.2f &&
            OF5(f32, 0x980) < 1.5f) {
            f32 remaining = OF5(f32, 0x988) - FRAMETIME;
            OF5(f32, 0x988) = remaining;
            if ((f64)remaining <= (f64)0.2f) {
                OF5(f32, 0x988) = 0.2f;
            }
            return;
        }
        OF5(f32, 0x988) -= FRAMETIME;
        if (OF5(f32, 0x988) <= 0.0f) {
            FUN_004c5b50((GameObject_s *)object, 0);
        }
        return;
    }
    if (((OF5(u32, 0x1fc) >> 7) & 1) == 0 && (OF5(u32, 0x1374) & 0x400) != 0 && player != NULL) {
        assist = *(char **)((char *)player + 0x1128);
    }
    if (((OF5(u32, 0x1fc) >> 7) & 1) == 0 && assist == NULL) {
        return;
    }
    if (OF5(u8, 0x24d) == 0) {
        return;
    }
    if (OF5(i8, 0x9c5) != -1 && (((CInfoEntry *)CInfo)[OF5(i8, 0x9c5)].flags & 4) == 0 && OF5(i8, 0x9c5) != 6 && OF5(i8, 0x9c5) != 7 &&
        !NetCharMatches((NetCharView *)object, 0x1d)) {
        return;
    }
    if (waiting) {
        part = OF5(char *, 0x1128);
    } else if (assist != NULL) {
        part = assist;
    } else {
        f32 radius = OF5(f32, 0x1e0) > OF5(f32, 0x1dc) ? OF5(f32, 0x1e0) : OF5(f32, 0x1dc);
        part = (char *)FUN_005dbd90(object, (nuvec_s *)(object + 0x80), radius, 0x800au, 4.0f);
    }
    if (part == NULL) {
        return;
    }
    OF5(u32, 0x1288) |= 0x80000;
    OF5(char *, 0xb50) = part;
    OF5(u8, 0xb6b) = 3;
    SetHeadTarget((GAMEOBJECT *)object, (nuvec_s *)(part + 0x30), 3, 1.0f, 0.0f, 0.0f);
    if (pressed == 0 && assist == NULL && !waiting) {
        return;
    }
    OF5(char *, 0x1128) = part;
    *(f32 *)(part + 0xe8) = 0.0f;
    *(u32 *)(OF5(char *, 0x1128) + 0x10c) |= 0x10000;
    OF5(f32, 0x980) = 0.0f;
    OF5(f32, 0x988) = 0.3f;
    OF5(void *, 0x994) = NULL;
    OF5(void *, 0x998) = NULL;
    OF5(void *, 0x99c) = NULL;
    OF5(u8, 0x9c5) = 0x1d;
    {
        i32 mask = 1 << OF5(u8, 0x24c);
        if (*(i8 *)(OF5(char *, 0x1128) + 0x216) == -1) {
            *(i8 *)(OF5(char *, 0x1128) + 0x216) = (i8)mask;
        } else {
            *(i8 *)(OF5(char *, 0x1128) + 0x216) |= mask;
        }
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    PlaySfx("JForcePush", (nuvec_s *)(object + 0x80));
}

// from lb1 legogame/move_unk.cpp
extern "C" void Move_BEAST(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    KeepWeaponOut(object);
    TakeHitCode(object);
    FUN_00632100((GameObject_s *)object);
    FUN_005dfb80((char *)object);
    FUN_00636c20((GameObject_s *)object);
    ForcePushed_MoveCode(object);
    ForcedBackCode(object);
    if (g_unk00938254 != 0) {
        FUN_0060e4a0((char *)object, object->player.pad->buttons_pressed & GAMEPAD_JUMP);
    } else {
        FUN_0060e4a0((char *)object, object->player.pad->buttons_pressed & GAMEPAD_TAG);
    }
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    BeastStartFallCode(object);
    BeastCrushCode(object);
    BeastHitCode(object);
    FUN_004c08f0(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 1,
                 (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 ? 1.0f : 2.0f);
    FUN_004cca90(object);
    FUN_00633b50(object, 0, 0);
    FUN_0061cf40((WORLDINFO_s *)WORLD, (GameObject_s *)object);
    FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
}

void Move_TURRET(GAMEOBJECT *object) {
    f32 hover;
    KeepWeaponOut(object);
    if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
        hover = 0.0f;
    } else {
        hover = object->character_data->game_character->hover_height;
    }
    ApplyGravity(object, NULL, hover, 8.0f, NULL);
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    if ((object->portal_flags & 0x20) != 0) {
        if (object->id == id_CATAPULT || object->id == id_BASKETCANNON) {
            FUN_004d9210(object, object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL), 0, 0, 0, 0);
        } else if (object->id == g_unk00908a9c) {
            g_unk009c30f0 = 0x4fa;
            FireCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, object->player.pad->buttons_held & GAMEPAD_ACTION, 0.4f,
                     1);
        }
        FireCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0.4f, 1);
    }
    FUN_00633b50(object, 0, 0);
    if (object->player.pad->input_magnitude > 0.0f) {
        if (abs(RotDiff(object->previous_movement_angle, object->movement_angle)) > FRAMETIME * 910.0) {
            if (object->id == id_CATAPULT || object->id == id_BASKETCANNON) {
                PlaySfx("fly_paddle_rotate_lp", &object->collision_position);
            } else {
                PlaySfx("R2Move", &object->collision_position);
            }
        }
    }
}

void Move_DEFAULT(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) == 0) {
        ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
    }
}

struct SignalObject_4f8010;
struct FORCEPUSHOBJ_s;
struct DETWORLD_s;
void FUN_0059adb0(WORLDINFO_s *world, GAMEOBJECT *object);
void Signal_MoveCode(WORLDINFO_s *world, SignalObject_4f8010 *object);
void FUN_005c7060(GameObject_s *object);
void FUN_005cb810(WORLDINFO_s *world, GAMEOBJECT *object);
void FUN_005c5cb0(GameObject_s *object);
void FUN_005c6630(GameObject_s *object);
void FUN_00630e20(GAMEOBJECT *object, i32 jump_pressed);
void FUN_0062e0c0(GAMEOBJECT *object, i32 startup);
void FUN_005b68e0(char *object);
void TakeOverCode(GameObject_s *object, i32 pressed);
void FUN_005e0ce0(GameObject_s *object, u32 special_pressed, u32 jump_pressed);
void FUN_00612500(GAMEOBJECT *object);
void Lever_MoveCode(WORLDINFO_s *world, GameObject_s *object);
void FindForcePushTarget(FORCEPUSHOBJ_s *object, i32 pressed, i32 mode);
void FUN_00644350(GameObject_s *object, i32 pressed);
i32 FUN_005004f0(GameObject_s *object);
void Detonator_MoveCode(DETWORLD_s *world, GameObject_s *object);
extern "C" void Fighting_UpdateHoldContext(GAMEOBJECT *object);
void HeadMovement(GameObject_s *object);
void CloakMovement(GAMEOBJECT *object);
extern i16 g_unk00908910;
extern i32 g_unk00ac9438;

// from lb1 batman/move_unk.cpp
void Move_JEDI(GameObject_s *go) {
    GAMEOBJECT *object = (GAMEOBJECT *)go;
    u32 action_pressed = object->player.pad->buttons_pressed & g_unk0093312c;
    u32 action_held = object->player.pad->buttons_held & g_unk0093312c;
    u32 jump_pressed = object->player.pad->buttons_pressed & g_unk0095f728;
    u32 jump_held = object->player.pad->buttons_held & g_unk0095f728;
    u32 special_pressed = object->player.pad->buttons_pressed & g_unk00933130;
    u32 special_held = object->player.pad->buttons_held & g_unk00933130;
    i32 glow_model;
    i32 hit_effect;
    u32 jump_animations;
    f32 force_volume;
    i32 effect;
    if (object->id == g_unk009087b0) {
        KeepWeaponOut(object);
    }
    DropInOutCode(object);
    if ((object->player.flags_e20 & 0x20) != 0) {
        return;
    }
    ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    if (object->id == g_unk00908910) {
        if ((object->flags_ef0 & 0x800) != 0) {
            hit_effect = 2;
            glow_model = 0x10a;
        } else {
            hit_effect = 3;
            glow_model = 0x10e;
        }
    } else if (AnakinGreenSabre(object)) {
        hit_effect = 2;
        glow_model = 0x10a;
    } else {
        hit_effect = object->player.blade_index != -1 ? BladeTab[object->player.blade_index].hit_effect : -1;
        glow_model = SuperWeirdo(object) && (object->character_data->model_flags & 8) == 0 ? 0x10c
                     : object->player.blade_index != -1                                    ? BladeTab[object->player.blade_index].glow_model
                                                                                           : -1;
    }
    FUN_0059adb0(WORLD, object);
    if (object->player.suit != NULL) {
        Signal_MoveCode(WORLD, (SignalObject_4f8010 *)object);
    }
    TakeHitCode(object);
    FUN_00632100(go);
    FUN_005dfb80((char *)object);
    FUN_00636c20(go);
    FUN_005c7060(go);
    FUN_005cb810(WORLD, object);
    if (g_unk00ac9438 != 0) {
        FUN_005c5cb0(go);
    }
    FUN_005c6630(go);
    FUN_00630e20(object, jump_pressed);
    ForcePushed_MoveCode(object);
    ForcedBackCode(object);
    FUN_005c7f00(go, WORLD);
    DeactivatedCode(object);
    FUN_004bd7c0(go, FRAMETIME);
    FUN_0062e0c0(object, StartupGameFlag1 != 0 && StartupGameFlag0 == 0);
    FUN_005b68e0((char *)object);
    if (object->id != g_unk0090889c && object->id != g_unk009087b0) {
        TakeOverCode(go, object->player.pad->buttons_pressed & g_unk00933134);
    }
    FUN_004bf280(object);
    jump_animations = 0x10;
    if (object->id != g_unk009087ac && object->id != g_unk009087b0) {
        jump_animations = 0x1b;
    }
    if ((UAT(object->character_data->game_character, 0xf0, u32) & 0x400000) != 0) {
        jump_animations |= 0x100;
    }
    FUN_005b6e90(object, jump_pressed, jump_held, jump_animations, action_pressed, action_held, hit_effect);
    FUN_0048f2e0(WORLD, object, special_pressed);
    FUN_005e0ce0(go, special_pressed, jump_pressed);
    FUN_00612500(object);
    Lever_MoveCode(WORLD, go);
    if ((UAT(object->character_data->game_character, 0xf8, u32) & 0x20000) == 0) {
        ForceDeflectCode((char *)object, special_pressed, special_held);
        ForcePushCode((MoveObj *)object, special_held);
        FindForcePushTarget((FORCEPUSHOBJ_s *)object, special_pressed, 1);
        ForceThrowCode(object, special_pressed);
        FUN_004c5620((char *)object, special_held, special_pressed);
        FindForcePushTarget((FORCEPUSHOBJ_s *)object, special_pressed, 2);
        ForceGlowCode((MoveObj *)object, glow_model);
    }
    if ((object->character_data->model_flags & 0x40000) != 0) {
        FUN_00644350(go, special_pressed);
    }
    FUN_005004f0(go);
    if (object->player.suit != NULL && (UAT(object->player.suit, 0xc, u8) & 4) != 0) {
        Detonator_MoveCode((DETWORLD_s *)WORLD, go);
    }
    ComboRotateCode(object, action_held);
    WeaponOutCode(object);
    WeaponInCode(object);
    FUN_005ddfb0(object);
    Fighting_UpdateHoldContext(object);
    FUN_004c0120(object, action_pressed, action_held, jump_pressed, 0);
    FUN_004c5130(object, action_pressed, action_held);
    FUN_004c4310(object, action_pressed, action_held, jump_pressed, special_pressed);
    FUN_004c3850(object);
    if ((UAT(object->character_data->game_character, 0xf0, u32) & 0x8000) != 0) {
        effect = WORLD->game_debris_sys->entries[127].effect;
        if (effect != -1) {
            AddVariableShotDebrisEffectTimed1(effect, &object->collision_position, 6, FRAMETIME, 0, 0, NULL);
        }
    }
    BeastStartFallCode(object);
    HeadMovement(go);
    CloakMovement(object);
    HairMovement(object);
    force_volume = ((u8)object->player.character_context == 0x1b && object->player.context_phase == 1) ||
                           (u8)object->player.character_context == 0x1d || (u8)object->player.character_context == 8
                       ? 1.0f
                       : 0.0f;
    object->player.engine_level = SeekLinearF(object->player.engine_level, force_volume, FRAMETIME);
    if (object->player.engine_level > 0.0f) {
        PlaySfxAndSetVolume("JForceUse", &object->collision_position, object->player.engine_level);
    }
    if ((object->flags_1fc & 0x80) != 0 && force_volume == 1.0f && !Cheat_PowerUpActive((i8)object->player_slot)) {
        ConstantRumble(go, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5f), (f32)((f64)object->object_id * 0.3f));
    }
}

// from lb1 batman/move_unk.cpp
extern "C" void Move_CRITTER(GAMEOBJECT *object) {
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
        ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    } else if (object->id == id_snake && object->ground_layer == 9) {
        g_unk009c4650 = g_unk009181a8;
        ApplyGravity(object, NULL, 0.01f, 8.0f, NULL);
    } else if (object->id == id_bat && object->ground_layer == 3) {
        g_unk009c4650 = g_unk009181ac;
        ApplyGravity(object, NULL, object->character_data->game_character->hover_height, 8.0f, NULL);
    } else {
        ApplyGravity(object, NULL, object->character_data->game_character->hover_height, 8.0f, NULL);
    }
    FUN_00632100((GameObject_s *)object);
    if (object->id != id_bat) {
        FUN_005dfb80((char *)object);
    }
    FUN_00636c20((GameObject_s *)object);
    ForcePushed_MoveCode(object);
    ForcedBackCode(object);
    FUN_005c7f00((GameObject_s *)object, (WORLDINFO_s *)WORLD);
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    BeastStartFallCode(object);
    if (object->id == id_snake) {
        if (object->snake_body == NULL) {
            CreateSnakeBody(object, 0xb);
        }
        if (object->snake_body != NULL) {
            UpdateSnakeBody(object);
        }
    }
    FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
}

void Move_BARMAN(GAMEOBJECT *object) {
    DropInOutCode(object);
    ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
}

struct PLAYERITEM_s;
struct Unk005d6670Msg;

struct ShootItemPlace {
    u8 pad0[0x1c];
    f32 scale; // 0x1c
};

struct ShootItem {
    u8 pad0[8];
    CanFireBolt_004cb680 *type; // 0x08
    u8 padc[8];
    ShootItemPlace *place; // 0x14
    f32 hold_timer;        // 0x18
    f32 scale;             // 0x1c
};

i32 GetUnk5f1090(GameObject_s *object);
i64 FUN_005d5180(GameObject_s *object);
PLAYERITEM_s *FUN_005d52f0(GameObject_s *object, u64 mask);
void FUN_005d6670(Unk005d6670Msg *message, nuvec_s *position, f32 scale);
void FUN_00420080(GameObject_s *object, i32 flag);
void SlowWeaponOut(GameObject_s *object);
void SlowWeaponIn(GameObject_s *object);
extern i16 id_geonosian;
u64 PlayerItems_GetAllCarriedItemFlags(GAMEOBJECT *object);
extern i16 id_UBOATCANNON;
extern i16 id_sentrydroid;
extern i16 g_unk00908a08;
extern u8 g_unk00933dd0[2][3];
extern ACTIONINFO_s *APIActionInfo;

// from lb1 batman/move_unk.cpp ShootCode
i32 FUN_004d9210(GAMEOBJECT *o, i32 pressed, i32 special_pressed, i32 weapon_mode, i32 allow_airborne, i32 fire_mode) {
    GAMEOBJECT *object = o;
    CanFireBolt_004cb680 *weapon = NULL;
    i32 bolt_id;
    i32 previous_animation;
    i8 context;
    nuvec_s position;
    nuvec_s direction;
    nuvec_s forward;
    f32 range;
    f32 range_squared;
    f32 time;
    if (object->id == id_geonosian && (object->flags_ef0 & 0x800) != 0) {
        bolt_id = 0x13;
    } else {
        bolt_id = FUN_00413190((GameObject_s *)o, 0);
    }
    if (object->player.quick_shoot_timer > 0.0f) {
        object->player.quick_shoot_timer -= FRAMETIME;
    }
    context = object->player.character_context;
    if (context == 0xa) {
        i32 ammunition;
        if (g_unk00935184 != 0 && (UAT(object->character_data->game_character, 0xfc, u32) & 0x800000) == 0) {
            if (weapon_mode != 0) {
                ShootItem *item;
                if ((PlayerItems_GetAllCarriedItemFlags(o) & 1) == 0 ||
                    (item = (ShootItem *)Unk_005d8120((u8 *)object, 1, 0, 1, 1)) == NULL) {
                    object->player.character_context = -1;
                    return 0;
                }
                weapon = item->type;
                bolt_id = GetUnk5f1090((GameObject_s *)object);
            }
        } else if ((object->character_data->model_flags & 0x80) == 0 &&
                   (UAT(object->character_data->game_character, 0xfc, u32) & 0x800000) == 0) {
            object->player.character_context = -1;
            return 0;
        }
        if (AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return 0;
        }
        ammunition = 1;
        if (g_unk00935184 != 0 && (UAT(object->character_data->game_character, 0xfc, u32) & 0x800000) == 0) {
            ammunition = FUN_005d5510((GameObject_s *)o);
        }
        if (pressed != 0 && ammunition != 0) {
            if (object->player.quick_shoot_timer <= 0.0f && object->player.context_animation == 0x57 &&
                object->player.action_suppressed < 3) {
                if (object->player.pad->input_magnitude > 0.0f) {
                    object->facing_angle = object->movement_facing_angle = object->movement_angle =
                        GamePad_InputAngle((GameObject_s *)o, (GAMEPAD_s *)object->player.pad);
                }
                StartQuickShoot(o, 0x57);
                if (object->player.action_suppressed == 3) {
                    object->player.quick_shoot_timer = 0.5f;
                }
                return 0;
            }
        }
        if ((g_unk00917eb8[object->player.context_animation].flags & 0xe000) != 0) {
            for (i32 i = 0; i < 4; i++) {
                if ((object->player.shot_latched & (1 << i)) == 0) {
                    f32 frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, i);
                    if (frame > 1.0f) {
                        time = object->anim_packet.blending != 0 ? object->anim_packet.blend_target_time : object->anim_packet.current_time;
                        if (time >= frame) {
                            if (ammunition != 0) {
                                ShootThisFrame(object, (BOLT *)weapon, bolt_id, i != 0 ? 2 : 1);
                                object->player.flags_e20 |= 0x800;
                            }
                            object->player.shot_latched |= 1 << i;
                            break;
                        }
                    }
                }
            }
        } else {
            for (i32 i = 1; i < 4; i++) {
                if ((object->player.shot_latched & (1 << i)) == 0) {
                    f32 frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, i);
                    if (frame > 1.0f) {
                        time = object->anim_packet.blending != 0 ? object->anim_packet.blend_target_time : object->anim_packet.current_time;
                        if (time >= frame) {
                            if (ammunition != 0) {
                                ShootThisFrame(object, (BOLT *)weapon, bolt_id, 2);
                            }
                            object->player.shot_latched |= 1 << i;
                            break;
                        }
                    }
                }
            }
        }
        f32 remaining = object->player.context_timer - FRAMETIME;
        object->player.context_timer = remaining;
        if (!(remaining <= 0.0f)) {
            return 0;
        }
        object->player.flags_e20 &= ~0x800;
        object->player.character_context = -1;
        if ((g_unk00917eb8[object->player.context_animation].flags & 0xe000) != 0 && (object->player.shot_latched & 1) == 0 &&
            ammunition != 0) {
            ShootThisFrame(object, (BOLT *)weapon, bolt_id, 1);
        }
        return 0;
    }

    if ((object->portal_flags & 0x20) != 0 && pressed != 0 && (((CInfoEntry *)CInfo)[context].flags & 0x20) == 0 &&
        (((object->flags_1fc_word >> 7) & 1) != 0 || (context != 6 && context != 7)) &&
        (((object->flags_1fc_word >> 7) & 1) != 0 || context != 1 ||
         (object->player.context_animation != 0x59 && object->player.context_animation != 0xb4))) {
        if (context == -1 && object->player.jump_variant_state == 1) {
            fire_mode = 2;
        }
        if (g_unk00935184 != 0) {
            if (weapon_mode != 0) {
                if (FUN_004cb680(object, NULL, allow_airborne, fire_mode) != 0 && (PlayerItems_GetAllCarriedItemFlags(o) & 1) != 0 &&
                    (PlayerItems_GetField64((char *)object) & 0x100000000) == 0) {
                    ShootItem *item;
                    if (object->ground_flags != 0 && ObjLandReady(object) != 0 && object->player.pad->input_magnitude == 0.0f) {
                        item = (ShootItem *)Unk_005d8120((u8 *)object, 1, 0, 1, 1);
                    } else {
                        ShootItem *held = UAT(object, 0xb08, ShootItem *);
                        item = (ShootItem *)Unk_005d8120((u8 *)object, 1, 0, 1, 0);
                        if (item == NULL) {
                            return 0;
                        }
                        if (g_unk00939a14(o) != 0) {
                            if (item->place != NULL) {
                                item->scale = item->place->scale;
                            }
                            FUN_00420080((GameObject_s *)object, 0);
                        } else if (item == held && item->place != NULL) {
                            item->scale = item->place->scale;
                        }
                    }
                    if (item == NULL) {
                        return 0;
                    }
                    weapon = item->type;
                    bolt_id = GetUnk5f1090((GameObject_s *)object);
                } else {
                    if ((UAT(object->character_data->game_character, 0xfc, u32) & 0x800000) == 0) {
                        return 0;
                    }
                    bolt_id = FUN_00413190((GameObject_s *)o, 0);
                }
            }
        } else if ((object->character_data->model_flags & 0x80) == 0) {
            return 0;
        }
        if ((object->player.character_context == 6 || object->player.character_context == 7) &&
            (object->character_data->game_character->flags_094 & 0x4000) != 0) {
            return 0;
        }
        if (BonusWinner != -1) {
            return 0;
        }
        if ((UAT(object->character_data->game_character, 0xfc, u32) & 0x10) != 0 && object->player.character_context == 0xa) {
            goto set_weapon_in;
        }
        if (g_unk00935184 == 0 && weapon_mode != 0 && (object->player.flags_e20 & 0x40000) == 0) {
            if (weapon_mode == 2) {
                SetWeaponOut(o);
            } else {
                if (object->player.weapon_draw_state == 0 && object->ground_flags != 0 && object->player.pad->input_magnitude == 0.0f &&
                    object->character_model->model_data_b[object->character_data->game_character->hover_fall_mode == 0 &&
                                                                  (object->character_data->model_flags & 0x80) != 0
                                                              ? 0x7f
                                                              : UAT(object, 0x15a2, i16)] != NULL &&
                    (object->player.character_context == -1 || (((CInfoEntry *)CInfo)[object->player.character_context].flags & 4) != 0)) {
                    SlowWeaponOut((GameObject_s *)o);
                    if ((object->character_data->game_character->flags_094 & 0x4000) != 0) {
                        return 0;
                    }
                } else {
                    FastWeaponOut(o, 1);
                }
                return 0;
            }
        }
        if (StartupGameFlag0 != 0 && FUN_005d5510((GameObject_s *)o) == 0 &&
            (UAT(object->character_data->game_character, 0xfc, u32) & 0x800000) == 0) {
            return 0;
        }
        if (!(object->player.quick_shoot_timer <= 0.0f) || object->dead != 0) {
            return 0;
        }
        if (FUN_004cb680(object, weapon, allow_airborne, fire_mode) == 0) {
            return 0;
        }
        if (Cheat_IsOn(&g_unk009099e8[16])) {
            if (StartupGameFlag0 != 0) {
                if (object->player_index == -1 && object->id != id_UBOATCANNON) {
                    return 0;
                }
            } else {
                u8 kind = object->character_data->game_character->hover_fall_mode;
                if (kind == 1 || kind == 8) {
                    if ((object->flags_1fc & 0x80) != 0) {
                        GameAudio_PlaySfx(0x3b, &object->collision_position, 0, 0);
                    }
                    return 0;
                }
            }
        }
        previous_animation = object->player.context_animation;
        object->player.context_animation = UAT(object, 0x15a4, i16);
        if (object->id == g_unk00908a08 && (object->flags_1fc & 0x80) == 0 && object->character_model->model_data_b[0x3c] != NULL) {
            object->player.context_animation = 0x3c;
        }
        if (fire_mode == 2) {
            object->player.context_animation = 0x3c;
        }
        if (UnderPlayerControl(o) != 0) {
            position = object->collision_position;
            GAMEOBJECT *target;
            void *blowup;
            BoltSys->shoot_direction(o, &direction);
            forward = direction;
            range = BoltType_FindByID(bolt_id, WORLD)->lifetime * BoltType_FindByID(bolt_id, WORLD)->speed;
            range_squared = range * range;
            if (weapon != NULL && (weapon->flags & 0x10000000000) != 0 &&
                (blowup = FUN_005c3ba0(o, &position, &forward, range, range_squared, 1, 0, bolt_id, 0x42)) != NULL) {
                FUN_004cb560((Unk004cb560Obj *)o, (Unk004cb560Src *)blowup);
            } else {
                target = FUN_005b14d0(o, &position, &direction, range, range_squared, 0, 1, 0, bolt_id, 0.0f, 0, 0);
                if (target == NULL && (object->flags_1fc & 0x80) != 0 && object->player.pad->input_magnitude == 0.0f &&
                    object->ground_flags != 0 && object->player.character_context != 0) {
                    if (object->character_model->model_data_b[UAT(object, 0x15aa, i16)] != NULL &&
                        AnimPlaying(&object->anim_packet, UAT(object, 0x15aa, i16), 1, 1) == NULL) {
                        direction.x = forward.z;
                        direction.z = -forward.x;
                        target = FUN_005b14d0(o, &position, &direction, range, range_squared, 0, 1, 1, bolt_id, 0.0f, 0, 0);
                        if (target != NULL) {
                            object->player.context_animation = UAT(object, 0x15aa, i16);
                        }
                    }
                    if (target == NULL && object->character_model->model_data_b[UAT(object, 0x15a8, i16)] != NULL &&
                        AnimPlaying(&object->anim_packet, UAT(object, 0x15a8, i16), 1, 1) == NULL) {
                        direction.x = -forward.z;
                        direction.z = forward.x;
                        target = FUN_005b14d0(o, &position, &direction, range, range_squared, 0, 1, 1, bolt_id, 0.0f, 0, 0);
                        if (target != NULL) {
                            object->player.context_animation = UAT(object, 0x15a8, i16);
                        }
                    }
                    if (target == NULL && object->character_model->model_data_b[UAT(object, 0x15a6, i16)] != NULL &&
                        AnimPlaying(&object->anim_packet, UAT(object, 0x15a6, i16), 1, 1) == NULL) {
                        direction.x = -forward.x;
                        direction.z = -forward.z;
                        target = FUN_005b14d0(o, &position, &direction, range, range_squared, 0, 1, 1, bolt_id, 0.0f, 0, 0);
                        if (target != NULL) {
                            object->player.context_animation = UAT(object, 0x15a6, i16);
                        }
                    }
                }
                if (target != NULL) {
                    SetObjTarget(object, target);
                } else if (GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, o, &position, &forward, range, range_squared, 1, 0,
                                                      bolt_id) == 0) {
                    blowup = FUN_005c3ba0(o, &position, &forward, range, range_squared, 1, 0, bolt_id, 0);
                    if (blowup != NULL) {
                        FUN_004cb560((Unk004cb560Obj *)o, (Unk004cb560Src *)blowup);
                    } else {
                        PART *part = TargetPart(o, &position, &forward, range, range_squared, 1, bolt_id);
                        if (part != NULL) {
                            SetPartTarget(o, part);
                        } else {
                            target = FUN_005b14d0(o, &position, &forward, range, range_squared, 0x200, 1, 0, bolt_id, 0.0f, 0, 0);
                            if (target != NULL) {
                                SetObjTarget(object, target);
                            }
                        }
                    }
                }
            }
        }
        object->player.quick_shoot_timer = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 0);
        object->player.shot_latched = 0;
        if (object->player.quick_shoot_timer == 0.0f) {
            goto immediate_shot;
        }
        if ((g_unk00917eb8[object->player.context_animation].flags & 0xe000) == 0) {
            PLAYERCHARACTERCONFIG *config = object->character_data->game_character;
            if ((UAT(config, 0xfc, u32) & 0x20) == 0 &&
                ((config->hover_fall_mode == 4 && object->anim_packet.animation_index == 3) ||
                 (object->anim_packet.animation_index == 0x17 && object->character_model->model_data_b[0x17] != NULL) ||
                 ((FUN_005d5180((GameObject_s *)object) & 0x400000000) != 0 &&
                  (g_unk00917eb8[object->anim_packet.animation_index].flags & 4) != 0) ||
                 (object->character_data->game_character->hover_fall_mode == 0 && object->anim_packet.animation_index == 0x73 &&
                  object->character_model->model_data_b[0x73] != NULL) ||
                 ((APIActionInfo[object->anim_packet.animation_index].flags & 0x400) != 0 &&
                  object->character_model->model_data_b[object->anim_packet.animation_index] != NULL))) {
            immediate_shot:
                if (g_unk00939a14(o) == 0) {
                    if ((UAT(object->character_data->game_character, 0xfc, u32) & 0x40) == 0 || object->player.quick_shoot_timer == 0.0f) {
                        ShootThisFrame(object, (BOLT *)weapon, bolt_id, 3);
                        object->velocity.x = object->velocity.x * 0.5;
                        object->velocity.z = 0.5 * object->velocity.z;
                    }
                    goto cooldown;
                }
            }
        }
        if ((g_unk00917eb8[object->player.context_animation].flags & 0xe000) != 0 &&
            AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0) > 1.0f) {
            f32 duration = object->player.quick_shoot_timer - animduration_blendouttime;
            object->player.context_timer = duration;
            if (duration > 0.0f) {
                object->player.character_context = 0xa;
                goto cooldown;
            }
            object->player.quick_shoot_timer = 0.0f;
            goto finish;
        }
        time = object->player.quick_shoot_timer - animduration_blendouttime;
        if (time > 0.0f) {
            object->player.context_timer = time;
            object->player.character_context = 0xa;
            if ((UAT(object->character_data->game_character, 0xfc, u32) & 0x40000000) == 0) {
                ResetAnimPacket((ANIMPACKET_s *)&object->anim_packet, -1);
            }
            object->anim_packet.flags |= 0x10;
            SetWeaponOut(o);
            if (object->id == id_CATAPULT) {
                NewRumble(object->player.pad->bound_pad, 0.6f, 0);
                GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
            }
        }
        if ((UAT(object->character_data->game_character, 0xfc, u32) & 0x40) == 0) {
            i32 flags;
            if (time > 0.0f && AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 1) > 1.0f) {
                flags = 1;
            } else {
                flags = 3;
            }
            ShootThisFrame(object, (BOLT *)weapon, bolt_id, flags);
        }
    cooldown:
        if (object->player.quick_shoot_timer <= 0.0f) {
            object->player.quick_shoot_timer = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f);
            if (object->id == id_sentrydroid) {
                object->player.quick_shoot_timer *= 5.0;
            }
        }
    finish:
        if (object->player.character_context != 0xa) {
            object->player.context_animation = previous_animation;
        } else {
            object->player.context_variant_flags &= ~0x40;
            if (object->character_data->move_fn == (void (*)(GAMEOBJECT *))Move_CANNON) {
                object->facing_angle = object->movement_angle;
                object->movement_facing_angle = object->movement_angle;
            }
        }
        return 1;
    }
    if (g_unk00935184 != 0 && UnderPlayerControl(o) != 0 && (PlayerItems_GetField64((char *)object) & 0x10000000000) != 0) {
        ShootItem *item = (ShootItem *)FUN_005d52f0((GameObject_s *)o, 0x10000000000);
        if (item != NULL && item->type != NULL) {
            i32 item_bolt_id = item->type->bolt_id;
            position = object->collision_position;
            BoltSys->shoot_direction(o, &direction);
            forward = direction;
            range = BoltType_FindByID(item_bolt_id, WORLD)->lifetime * BoltType_FindByID(item_bolt_id, WORLD)->speed;
            range_squared = range * range;
            GIZMOBLOWUP *blowup = FUN_005c3ba0(o, &position, &forward, range, range_squared, 1, 0, item_bolt_id, 0x42);
            if (blowup != NULL && (UAT(blowup, 0xa4, u8) & 0x42) != 0) {
                GAMEMESSAGE_004cc0d0 *message = (GAMEMESSAGE_004cc0d0 *)AddGameMessage("X", &UAT(blowup, 0x58, NUVEC), 2.0f, NULL, 0.0f,
                                                                                       0xff, 0xff, 0xff, 0x10c7, 0.0f);
                if (message != NULL) {
                    message->update = (void (*)(void *))FUN_005d6670;
                    if (object->player_index == 0 || object->player_index == 1) {
                        message->red = g_unk00933dd0[object->player_index][0];
                        message->green = g_unk00933dd0[object->player_index][1];
                        message->blue = g_unk00933dd0[object->player_index][2];
                    }
                    message->alpha =
                        (u8)(NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 48.0 + 80.0);
                }
            }
        }
        return 0;
    }
    if (g_unk00935184 != 0 || weapon_mode == 0 || ((object->player.pad->runtime_flags & 4) == 0 && special_pressed == 0) ||
        (object->player.flags_e20 & 0x40000) == 0 || object->player.weapon_draw_state != 0) {
        return 0;
    }
    context = object->player.character_context;
    if (context == 6 || context == 7 || context == 0x47 || context == 0x46 || context == 0xb || context == 0x2e || context == 0x6b ||
        context == 0x6c || (object->character_data->game_character->hover_fall_mode == 2 && object->player.jump_variant_state == 1) ||
        context == 8 || context == 0x1b || context == 0x1d) {
        return 0;
    }
    if (weapon_mode == 2) {
    set_weapon_in:
        SetWeaponIn(o);
        return 0;
    } else if (object->ground_flags != 0 && object->player.pad->input_magnitude == 0.0f &&
               object->character_model->model_data_b[object->character_data->game_character->hover_fall_mode == 0 &&
                                                             (object->character_data->model_flags & 0x80) != 0
                                                         ? 0x7e
                                                         : UAT(object, 0x15a0, i16)] != NULL &&
               (context == -1 || (((CInfoEntry *)CInfo)[context].flags & 4) != 0)) {
        SlowWeaponIn((GameObject_s *)o);
    } else {
        FastWeaponIn(o, 1);
    }
    return 0;
}

struct Unk637200Obj;
struct Unk4e8c10World;
struct DoorUser;
struct AttractoWorld;
void SleepDartUpdate(GameObject_s *object);
void FUN_0060d000(Unk637200Obj *object);
void FUN_0063cb50(void *world, GameObject_s *object);
void FUN_0061c6b0(GameObject_s *object, i32 mode);
void Grapple_MoveObject(GameObject_s *object);
void FUN_004f8c60(WORLDINFO_s *world, GameObject_s *object);
void Transform_Code(WORLDINFO_s *world, GAMEOBJECT *object);
void FUN_004e9750(Unk4e8c10World *world, DoorUser *object);
void FUN_005e6b00(GAMEOBJECT *object, i32 stage);
void FUN_005d9710(GameObject_s *object, u32 action_pressed, u32 special_pressed, i32 stage);
void HatTimerUpdate(GameObject_s *object);
void FUN_00482c50(GameObject_s *object);
void FUN_00641860(GameObject_s *object, i32 special_pressed);
u64 PlayerItems_GetAllCarriedItemFlags(GAMEOBJECT *object);
void FUN_0040ed30(GAMEOBJECT *object);
void ElectricShock_MoveCode(GameObject_s *object, i32 action_pressed, i32 special_pressed);
void FUN_004b5e10(GAMEOBJECT *object, i32 special_pressed);
extern i16 id_ewok;
extern i16 id_wicket;
extern i16 id_captaintarpals;
extern i16 id_skeleton;
extern i16 id_Rancor;
extern i16 g_unk00908a14;
extern i16 g_unk00908a18;
extern i32 g_unk00933cec;

// from lb1 batman/move_unk.cpp
extern "C" void Move_CHARACTER(GAMEOBJECT *object) {
    GameObject_s *go = (GameObject_s *)object;
    GAMEPAD *pad = object->player.pad;
    u32 action_pressed = pad->buttons_pressed & g_unk0093312c;
    u32 action_held = pad->buttons_held & g_unk0093312c;
    u32 jump_pressed = pad->buttons_pressed & g_unk0095f728;
    u32 jump_held = pad->buttons_held & g_unk0095f728;
    u32 special_pressed = pad->buttons_pressed & g_unk00933130;
    u32 takeover_pressed = pad->buttons_pressed & g_unk00933134;
    u32 jump_animations;
    i32 carried;
    if (object->id == g_unk009087b8 || object->id == id_ewok || object->id == id_wicket || object->id == id_captaintarpals) {
        KeepWeaponOut(object);
    }
    DropInOutCode(object);
    SleepDartUpdate(go);
    FUN_0060d000((Unk637200Obj *)object);
    if (object->player.character_context == 0x73) {
        object->player.context_timer -= FRAMETIME;
    }
    if (BonusArea != 0 && VehicleArea != 0 && (object->character_data->model_flags & 0x4000000) != 0 && object->player.torpedo != NULL) {
        *(u8 *)object->player.torpedo = 0;
    }
    if ((object->player.flags_e20 & 0x20) != 0) {
        return;
    }
    if ((object->flags_1fc & 0x80) != 0 && object->character_data->game_character->use_standard_idle == 2 &&
        object->player.character_context != 0x2b && object->player.jump_variant_state == 1) {
        object->player.jump_variant_timer =
            object->horizontal_velocity_magnitude / UAT(object->character_data->game_character, 0x58, f32) * FRAMETIME +
            object->player.jump_variant_timer;
        if (object->ground_flags != 0) {
            object->player.jump_variant_state = 0;
            object->player.character_context = -1;
        } else {
            if (object->player.jump_variant_timer >= UAT(object->character_data->game_character, 0x84, f32) ||
                object->jump_animation_state == 0x1a) {
                StartJetPackFall(go, 0);
            } else {
                object->velocity.y = 0.0f;
                goto after_move;
            }
        }
    }
    if (object->character_data->game_character->use_standard_idle == 2 && object->player.jump_variant_state == 1) {
        ApplyGravity(object, NULL, UAT(object->character_data->game_character, 0x64, f32), 8.0f, NULL);
    } else {
        ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    }
after_move:
    if (object->id == g_unk00908a14 && object->player.character_context == 0x35) {
        f32 limit = g_unk00918184;
        if (object->floor_height != 2000000.0) {
            f32 height = object->lower_position.y - object->floor_height;
            if (height > g_unk0091818c) {
                height = g_unk0091818c;
            }
            height = height / g_unk0091818c;
            limit = (1.0f - height) * g_unk00918188 + height * g_unk00918184;
        }
        if (object->velocity.y < limit) {
            object->velocity.y = limit;
        }
    }
    FUN_0063cb50(WORLD, go);
    if (object->player.suit != NULL) {
        Signal_MoveCode(WORLD, (SignalObject_4f8010 *)object);
    }
    TakeHitCode(object);
    FUN_00632100(go);
    if (StartupGameFlag0 != 0 && (object->flags_1fc & 0x80) != 0 && object->player.character_context == 0x58 &&
        SuperCarry_Carrying(object)) {
        FUN_0061c6b0(go, 1);
    }
    FUN_005dfb80((char *)object);
    FUN_00636c20(go);
    FUN_005c7060(go);
    FUN_005cb810(WORLD, object);
    if (g_unk00ac9438 != 0) {
        FUN_005c5cb0(go);
    }
    FUN_005c6630(go);
    FUN_00630e20(object, jump_pressed);
    ForcePushed_MoveCode(object);
    ForcedBackCode(object);
    FUN_005c7f00(go, WORLD);
    DeactivatedCode(object);
    FUN_004bd7c0(go, FRAMETIME);
    FUN_0062e0c0(object, StartupGameFlag1 != 0 && StartupGameFlag0 == 0);
    FUN_005b68e0((char *)object);
    if (object->id != id_skeleton && object->player.character_context != 0x72) {
        TakeOverCode(go, takeover_pressed);
    }
    FUN_004bf280(object);
    FUN_005e0ce0(go, special_pressed, jump_pressed);
    if ((UAT(object->character_data->game_character, 0xf8, u32) & 8) == 0) {
        jump_animations = object->id == g_unk009087b8 ? 0x20 : 8;
        if ((UAT(object->character_data->game_character, 0xf0, u32) & 0x400000) != 0) {
            jump_animations |= 0x101;
        }
        FUN_005b6e90(object, jump_pressed, jump_held, jump_animations, action_pressed, action_held, -1);
    }
    FUN_0048f2e0(WORLD, object, special_pressed);
    if ((object->character_data->model_flags & 0x100000) != 0) {
        Grapple_MoveObject(go);
    }
    FUN_005004f0(go);
    if (StartupGameFlag1 == 0 && StartupGameFlag0 == 0) {
        if ((object->player.suit != NULL && (UAT(object->player.suit, 0xc, u8) & 4) != 0) || object->id == id_PENGUIN) {
            Detonator_MoveCode((DETWORLD_s *)WORLD, go);
        }
        if (object->player.suit != NULL && (UAT(object->player.suit, 0xc, u8) & 8) != 0) {
            FUN_004f8c60(WORLD, go);
        }
        if ((object->character_data->model_flags & 8) == 0) {
            Transform_Code(WORLD, object);
        }
    }
    FUN_0061cf40(WORLD, (GameObject_s *)object);
    FUN_005c3fb0(WORLD, (GameObject_s *)object);
    if (object->id == g_unk00908a18) {
        if ((object->portal_flags & 0x40) != 0) {
            if (object->player.weapon_scale == 0.0f && object->player.character_context != 0x26) {
                SlowWeaponOut(object);
            }
        } else if (object->player.weapon_scale == 1.0f) {
            SlowWeaponIn(object);
        }
    }
    WeaponOutCode(object);
    WeaponInCode(object);
    FUN_005ddfb0(object);
    FUN_0060c240(object);
    Fighting_UpdateHoldContext(object);
    FUN_004e9750((Unk4e8c10World *)WORLD, (DoorUser *)object);
    if (StartupGameFlag0 != 0 && (UAT(object->character_data->game_character, 0xf8, u32) & 0x80000000) != 0 &&
        (object->flags_ef8_word & 0x100000) == 0) {
        FUN_005e6b00(object, 0);
    }
    FUN_004c4310(object, action_pressed, action_held, jump_pressed, special_pressed);
    FUN_005d9710(go, action_pressed, special_pressed, 0);
    HatTimerUpdate(go);
    FUN_0059adb0(WORLD, object);
    FUN_00612500(object);
    FUN_00482c50(go);
    FUN_00641860(go, special_pressed);
    Lever_MoveCode(WORLD, go);
    FUN_00644350(go, special_pressed);
    FUN_005d9710(go, action_pressed, special_pressed, 1);
    if ((UAT(object->character_data->game_character, 0xfc, u32) & 0x2000) != 0) {
        FUN_004f8c60(WORLD, go);
    }
    carried = 0;
    if (g_unk00935184 != 0) {
        if ((PlayerItems_GetAllCarriedItemFlags(object) & 1) != 0) {
            carried = 1;
        }
    } else {
        carried = (object->portal_flags >> 4) & 1;
    }
    FUN_004c0120(object, action_pressed, action_held, 0, carried);
    FUN_004c08f0(object, action_pressed, action_held, carried, 0, 0.0f);
    DodgeCode((char *)object, action_pressed, jump_pressed);
    Attracto_MoveCode(WORLD, object);
    if (!FUN_004d9210(object, action_pressed, special_pressed, 1, 1, 0) && UAT(object, 0x1130, void *) != NULL) {
        FUN_0040ed30(object);
    }
    if ((UAT(object->character_data->game_character, 0xf8, u32) & 0x200) != 0) {
        CommunicateCode(object, object->player.pad->buttons_pressed & g_unk00933130, 0);
    }
    FireBountyHunterRocket((MoveObj *)object);
    BeastStartFallCode(object);
    BeastCrushCode(object);
    FUN_004bdc70((GameObject_s *)object);
    if (object->id == id_Rancor) {
        FUN_00633b50(object, 0, 0);
    }
    ElectricShock_MoveCode(go, action_pressed, special_pressed);
    FUN_004b5e10(object, special_pressed);
    ForceGlowCode((MoveObj *)object, 0x114);
    if (StartupGameFlag0 != 0 && (UAT(object->character_data->game_character, 0xf8, u32) & 0x80000000) != 0 &&
        (object->flags_ef8_word & 0x100000) == 0) {
        FUN_005e6b00(object, 1);
    }
    FUN_005d9710(go, action_pressed, special_pressed, 2);
    if (StartupGameFlag0 != 0 && (UAT(object->character_data->game_character, 0xf8, u32) & 0x80000000) != 0 &&
        (object->flags_ef8_word & 0x100000) == 0) {
        FUN_005e6b00(object, 2);
    }
    if ((object->flags_1fc & 0x80) != 0 && g_unk00933cec != -1 && object->player.character_context == g_unk00933cec) {
        FUN_00633b50(object, 0, 1);
    }
    HeadMovement(go);
    CloakMovement(object);
    HairMovement(object);
    if (object->player.character_context == 0x5d && object->player.context_phase == 2) {
        object->player.context_duration -= FRAMETIME * 2.0f;
        if (object->player.context_duration <= 0.0f) {
            object->player.character_context = -1;
        }
    }
}

void PlayMoveSfx(GAMEOBJECT *object, i32 deactivated);
void FUN_00636520(GameObject_s *obj);
struct GRAPPLE_s;
GRAPPLE_s *DynamicGrapple_Attach(void *object, u8 value);
i32 GCData_GetSfxId(i32 index);
extern i16 id_SnowMob;
extern i16 id_UBOATCANNON;
extern i16 g_unk00908778;
extern i16 g_unk00908aa0;
extern i16 id_dodgem;
extern void (*g_unk009c4640)(GAMEOBJECT *object);

// from lb1 batman/move_unk.cpp
void Move_VEHICLE(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    nuvec_s position;
    f32 hover;
    f32 random;
    i32 effect;
    i32 count;
    if (FreePlay != 0 && WORLD->area != NULL && WORLD->area == (area_data_s *)g_unk009c3c1c) {
        return;
    }
    KeepWeaponOut(object);
    DropInOutCode(object);
    if ((object->player.ai_state_flags & 0x20) != 0) {
        return;
    }
    if ((object->character_data->game_character->flags_094 & 0x80) == 0) {
        if (object->character_data->game_character->hover_height > 0.0f) {
            hover = FUN_004b85e0((GameObject_s *)object, NULL);
            if (hover != 0.0f || g_unk009c4654 != 0) {
                ApplyGravity(object, NULL, hover, 10.0f, NULL);
                goto gravity_done;
            }
        }
        hover = object->player.character_context != 0x17 ? object->character_data->game_character->hover_height : 0.0f;
        ApplyGravity(object, NULL, hover, 8.0f, NULL);
    }
gravity_done:
    DeactivatedCode(object);
    if (object->id == id_SnowMob) {
        FUN_0060e4a0((char *)object, pad->buttons_pressed & (g_unk0093312c | g_unk00933130));
    }
    if (object->character_data->game_character->hover_height > 0.0f && (object->character_data->game_character->flags_090 & 0x10000) == 0) {
        FUN_004bc180((GameObject_s *)object, pad->buttons_pressed & g_unk0095f728, pad->buttons_held & g_unk0095f728, (GAMEPAD_s *)pad, 1);
        FUN_004bc7f0((GameObject_s *)object, 0, (GAMEPAD_s *)pad);
        DisorientateCode(object, NULL, 225.0f);
    }
    if ((object->character_data->model_flags & 0x10000000) != 0 && (object->character_data->game_character->flags_094 & 0x10) == 0) {
        if (object->id == id_STAP || object->id == id_STAP2 || object->id == id_UBOATCANNON) {
            if (object->character_model->model_data_b[UAT(object, 0x15a4, i16)] != NULL) {
                FUN_004d9210(object, object->player.pad->buttons_pressed & g_unk0093312c, 0, 0, 0, 1);
            } else {
                FireCode(object, pad->buttons_pressed & g_unk0093312c, pad->buttons_held & g_unk0093312c, 0.25f, 1);
            }
        } else if (object->id == g_unk00908778) {
            FireCode(object, pad->buttons_pressed & g_unk0093312c, pad->buttons_held & g_unk0093312c, 0.25f, 1);
        } else if (object->id == g_unk00908a78) {
            FireCode(object, pad->buttons_pressed & g_unk0093312c, pad->buttons_held & g_unk0093312c, 0.5f, 1);
        } else {
            FireCode(object, pad->buttons_pressed & g_unk0093312c, pad->buttons_held & g_unk0093312c, 0.15f, 0);
        }
    }
    if ((object->character_data->game_character->flags_090 & 0x400) != 0) {
        FUN_004cc0d0(object, pad->buttons_pressed & g_unk00933130, 0.5f);
    }
    if (WORLD->area != NULL && (WORLD->area->flags & 1) != 0 && (object->flags_1fc & 0x80) != 0 &&
        (Cheat_IsOn(&g_unk009099e8[CHEAT_TRACTORBEAM]) || object->player.powerup_time > 0.0f)) {
        TractorBeamCode((GameObject_s *)object);
    }
    VehicleThrust(object);
    FUN_004bd070((GameObject_s *)object);
    FUN_00632100((GameObject_s *)object);
    FUN_005c7f00((GameObject_s *)object, WORLD);
    TorpedoCode(object, pad->buttons_held & g_unk00933130, 0.5f);
    SmartBombCode(object);
    FUN_00636520((GameObject_s *)object);
    f32 time = (object->flags_1fc & 0x80) != 0 ? 1.0f : 2.0f;
    FUN_004c08f0(object, object->player.pad->buttons_pressed & g_unk0093312c, 0, 0, 1, time);
    FUN_00633b50(object, 0, 0);
    PlayMoveSfx(object, object->player.character_context == 0x17);
    if (((((object->flags_1fc_word >> 7) & 1) != 0 && object->current_hp == 1) ||
         (((object->flags_1fc_word >> 7) & 1) == 0 && object->current_hp < 2)) &&
        object->character_data->game_character->hover_fall_mode == 0xa && (object->character_data->model_flags & 0x4000000) == 0) {
        effect = WORLD->game_debris_sys->entries[99].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(50.0f, FRAMETIME);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    if (object->id == g_unk00908aa0 && object->player.takeover_source != NULL) {
        nuvec_s smoke_position;
        effect = WORLD->game_debris_sys->entries[182].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(g_unk00918198, FRAMETIME);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                smoke_position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                smoke_position.y =
                    object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random - 0.15f;
                smoke_position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &smoke_position, 1, 0, 0);
                --count;
            }
        }
        if ((object->player.takeover_source->portal_flags & 0x20000000) != 0) {
            if ((pad->buttons_held & g_unk00933130) != 0) {
                object->player.speed_boost = UAT(object->character_data->game_character, 0xd8, f32);
            }
            if (object->current_hp == 3) {
                effect = WORLD->game_debris_sys->entries[179].effect;
                if (effect != -1) {
                    count = ParticlesPerSecond(g_unk00918194, FRAMETIME) * (object->current_hp + 2);
                    while (count > 0) {
                        random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                        position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                        position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                        position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                        AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                        --count;
                    }
                }
            }
            if (object->current_hp == 2) {
                effect = WORLD->game_debris_sys->entries[180].effect;
                if (effect != -1) {
                    count = ParticlesPerSecond(g_unk00918194, FRAMETIME) * (object->current_hp + 2);
                    while (count > 0) {
                        random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                        position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                        position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                        position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                        AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                        --count;
                    }
                }
            }
            if (object->current_hp == 1) {
                PlaySfxAndSetVolume("IJ_FireRoarLoop", &object->collision_position, 10.0f);
                effect = WORLD->game_debris_sys->entries[181].effect;
                if (effect != -1) {
                    count = ParticlesPerSecond(g_unk00918194, FRAMETIME) * (object->current_hp + 2);
                    while (count > 0) {
                        random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                        position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                        position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                        position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                        AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                        --count;
                    }
                }
            }
        }
    }
    if (Cheat_IsOn(&g_unk009099e8[CHEAT_BEEPBEEP]) && (pad->buttons_pressed & (g_unk0093312c | g_unk00933130)) != 0) {
        i32 sfx = GCData_GetSfxId(object->id);
        if (sfx != -1) {
            GameAudio_PlaySfxById(sfx, &object->collision_position,
                                  (((object->flags_1fc & 0x80) != 0 && (object->player_slot == 0 || object->player_slot == 1))
                                       ? (1 << object->player_slot)
                                       : 0),
                                  0);
        }
    }
    if ((GCDataList[object->id].flags_090 & 0x100000) != 0) {
        object->joint_overrides[0].rotation.x = 0.0f;
        object->joint_overrides[0].joint_index = 0;
        object->joint_overrides[0].flags = 1;
        object->joint_overrides[0].rotation.y =
            (f32)(-((f64)RotDiff(object->previous_movement_angle, object->movement_angle) * 9.58738019107841e-05 / (6.0 * (f64)FRAMETIME)));
        object->joint_overrides[0].rotation.z = 0.0f;
        object->joint_overrides[1] = object->joint_overrides[0];
        object->joint_overrides[1].joint_index = 1;
        object->joint_override_count = 2;
    }
    if (object->player_index == -1 && (object->character_data->game_character->flags_090 & 0x40) != 0 &&
        (object->character_data->game_character->flags_094 & 0x20000000) != 0) {
        DynamicGrapple_Attach(object, 0);
    }
    if (object->id == id_dodgem) {
        DodgemCode(object);
    }
    if (FUN_005c3fb0(WORLD, (GameObject_s *)object) != 0 && g_unk009c4640 != NULL) {
        g_unk009c4640(object);
    }
    FUN_004c3e90((GameObject_s *)object);
}

void FUN_005146f0(GameObject_s *obj, i32 pressed, i32 held, f32 delay);

void FUN_004dc100(GAMEOBJECT *object) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    i32 pressed = object->player.pad->buttons_pressed & g_unk0093312c;
    i32 held = object->player.pad->buttons_held & g_unk0093312c;
    RAILSYS_004c08f0 *rails = (RAILSYS_004c08f0 *)world->has_level_specific_data;
    i32 index = Rail_GetRailId((List006326a0 *)rails, (Big004bafe0 *)object);
    if (rails == NULL) {
        Move_VEHICLE(object);
        return;
    }
    DropInOutCode(object);
    FUN_005146f0((GameObject_s *)object, pressed, held, 0.0f);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    if (index == -1 || (((RAILSYS_004c08f0 *)world->has_level_specific_data)->creatures[index].flags & 4) != 0) {
        ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
    }
    if ((((RAILSYS_004c08f0 *)world->has_level_specific_data)->creatures[index].flags & 4) != 0) {
        if (object->player.character_context == 0x2b) {
            object->player.context_timer -= FRAMETIME;
            if (object->player.context_timer < 0.0f) {
                ObjHitObj((GameObject_s *)object, NULL, -1, 0, 0, 1);
                ((RAILSYS_004c08f0 *)world->has_level_specific_data)->creatures[index].flags &= ~4;
            }
        } else {
            object->player.context_timer = 2.0f;
            object->player.character_context = 0x2b;
            object->player.action_movement_state = 1;
        }
    }
    FUN_004c3e90((GameObject_s *)object);
    if (object == Player[0]) {
        GameAudio_PlaySfxById(object->character_data->game_character->sfx_engine, &object->collision_position, 0, 0);
    }
}

AREA_DATA *PODSPRINT_ADATA = 0;
AREA_DATA *BOUNTYHUNTERPURSUIT_ADATA = 0;
AREA_DATA *DOGFIGHT_ADATA = 0;
AREA_DATA *BATTLEOVERCORUSCANT_ADATA = 0;
AREA_DATA *DEATHSTARBATTLE_ADATA = 0;
AREA_DATA *ANAKINSFLIGHT_ADATA = 0;
f32 avg_currentspeed_mul = 0;
void (*VehicleSlowdownCallback)(GAMEOBJECT *) = 0;
void DodgemCode(GAMEOBJECT *object);
f32 CurrentSpeed = 10.0f;
extern CHARACTER_CONTEXT_INFO *CInfo;

CHARACTER_CONTEXT_INFO PCContextInfoTable[117] = {
    {"NoContext", -1, 0x1000},
    {"Jump", -1, 0x8001000000ULL},
    {"LandJump", -1, 0x15},
    {"LandJump2", -1, 0x15},
    {"LandFlip", -1, 0x15},
    {"LandComboJump", -1, 0x15},
    {"Combo", -1, 0x100800010ULL},
    {"WeaponIn", -1, 0x1013},
    {"WeaponOut", -1, 0x1013},
    {"Force", -1, 0x222},
    {"ComboRotate", -1, 0x11},
    {"Shoot", -1, 0x11},
    {"Interface", -1, 0x33},
    {"Block", -1, 0x4000010},
    {"LandLunge", -1, 0x800011},
    {"LandSlam", -1, 0x800011},
    {"Teleport", -1, 0xc000009b3ULL},
    {"Swipe", -1, 0x800010},
    {"Tube", -1, 0x408},
    {"ForceThrow", -1, 0x12},
    {"HoverUp", -1, 0x30},
    {"Rocket", -1, 0x11},
    {"TakeHit", -1, 0x10000031},
    {"Zap", -1, 0x11},
    {"Deactivated", -1, 0x10200031},
    {"Hold", -1, 0x4000010},
    {"LandSpecial", -1, 0x15},
    {"Communicate", -1, 0x33},
    {"ForcePush", -1, 0x2},
    {"ForcePushed", -1, 0x231},
    {"ForceDeflect", -1, 0x2},
    {"Frozen", -1, 0x10b},
    {"BigJump", -1, 0x2400111},
    {"BackFlip", -1, 0x91},
    {"Recoil", -1, 0x9},
    {"ForcedBack", -1, 0x8},
    {"DropIn", -1, 0x40113},
    {"DropOut", -1, 0x40113},
    {"Dodge", -1, 0x100000092ULL},
    {"Punch", -1, 0x100010032ULL},
    {"Push", -1, 0x2030},
    {"PushSpinner", -1, 0x3010},
    {"LandCombatRoll", -1, 0xb4},
    {"Turn", -1, 0x190},
    {"Doomed", -1, 0x400110},
    {"Launch", -1, 0x0},
    {"BuildIt", -1, 0x10},
    {"ThrowDetonator", -1, 0x33},
    {"Grabbed", -1, 0x13},
    {"SpecialMoveVictim", -1, 0x80000033},
    {"Roll", -1, 0x1000000010ULL},
    {"UnRoll", -1, 0x1000000013ULL},
    {"Slide", -1, 0x40000030},
    {"BeenDragged", -1, 0x0},
    {"ZipDown", -1, 0x30},
    {"Loop", -1, 0x190},
    {"Poo", -1, 0x33},
    {"Grab", -1, 0x33},
    {"Eaten", -1, 0x60020933},
    {"BarrelRoll", -1, 0x190},
    {"BeenTakenOver", -1, 0x600209b0},
    {"GetIn", -1, 0x60400130},
    {"Flatten", -1, 0x33},
    {"Buck", -1, 0x33},
    {"Eat", -1, 0x33},
    {"Disorientate", -1, 0x100},
    {"Activate", -1, 0x200033},
    {"ZappedByFloor", -1, 0x31},
    {"Climb", -1, 0x8000000431ULL},
    {"Tightrope", -1, 0x4000080431ULL},
    {"WallShuffle", -1, 0x8000003031ULL},
    {"Grapple", -1, 0x40000430},
    {"ZipUp", -1, 0x40000430},
    {"PlaceDetonator", -1, 0x33},
    {"PickUpDetonator", -1, 0x31},
    {"PullLever", -1, 0x131},
    {"Float", -1, 0x4200000030ULL},
    {"Signal", -1, 0x4000433},
    {"Batarang", -1, 0x8000033},
    {"Hang", -1, 0xc000080430ULL},
    {"Glide", -1, 0x430},
    {"Catch", -1, 0x13},
    {"Techno", -1, 0x80000031},
    {"AttractoTarget", -1, 0x4000033},
    {"AttractoDeposit", -1, 0x33},
    {"Sonar", -1, 0x33},
    {"LedgeTerrain", -1, 0x8000080431ULL},
    {"Transform", -1, 0x33},
    {"WallJumpWait", -1, 0x2431},
    {"SuperCarry", -1, 0x33},
    {"PushObstacle", -1, 0x3010},
    {"Stunned", -1, 0x10000031},
    {"Ledge", -1, 0xe000000431ULL},
    {"Security", -1, 0x133},
    {"Ballooning", -1, 0x100010},
    {"ThrowQuick", -1, 0x33},
    {"DieAir", -1, 0x80b1},
    {"DieGround", -1, 0x80b1},
    {"PickingUpHat", -1, 0x33},
    {"Whip", -1, 0x100000033ULL},
    {"NetWait", -1, 0x23},
    {"DigIt", -1, 0x10},
    {"RoofHang", -1, 0x0},
    {"ThrowPlayeritem", -1, 0x33},
    {"Phobia", -1, 0x10},
    {"DoorTeleport", -1, 0x10},
    {"Puzzle", -1, 0x84000831},
    {"MindControl", -1, 0x84000033},
    {"GrappleBatarang", -1, 0x8000433},
    {"GrappleCatch", -1, 0x8000433},
    {"InBarrel", -1, 0x1000000030ULL},
    {"TightropeBatarang", -1, 0x4000080433ULL},
    {"TightropeCatch", -1, 0x4000080433ULL},
    {"wheelie", -1, 0x10},
    {"ZappedByFloor", -1, 0x33},
    {"RideObject", -1, 0x402000933ULL},
    {"AIScriptAnimation", -1, 0x2000932},
};
i32 getvehiclehoverheight_hothbattlehack = 0;
f32 VehicleLaunchHoverOffset = 0;
i32 ForcePush_SuperMindTrick = 0;
i32 VehicleGunshipAngleBPlayer2 = 0;
f32 VehicleZamSmokeRate = 10.0f;
f32 VehicleShieldTarget = 5.0f;

void Unk_InlineUser_004db430(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    PLAYERCHARACTERCONFIG *character;
    NUVEC position;
    f32 hover;
    f32 random;
    i32 effect;
    i32 count;
    if (FreePlay != 0 && WORLD->area != NULL && WORLD->area == PODSPRINT_ADATA) {
        Move_POD(object);
        return;
    }
    KeepWeaponOut(object);
    DropInOutCode(object);
    if (object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) {
        return;
    }
    character = object->character_data->game_character;
    if ((character->flags_094 & CHARACTER_OPTION_LIFT_HOVER) == 0) {
        if (character->variant == 0x15) {
            ApplyGravity(object, NULL, FindGunshipHoverHeight(object), 8.0f, NULL);
        } else {
            if (character->hover_height > 0.0f) {
                hover = GetVehicleHoverHeight(object, NULL);
                if (hover != 0.0f || getvehiclehoverheight_hothbattlehack != 0) {
                    ApplyGravity(object, NULL, hover, 10.0f, NULL);
                    goto gravity_done;
                }
            }
            hover = object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED ? object->character_data->game_character->hover_height
                                                                                      : 0.0f;
            ApplyGravity(object, NULL, hover, 8.0f, NULL);
        }
    }
gravity_done:
    DeactivatedCode(object);
    if (object->id == id_SNOWMOB) {
        Buck_MoveCode(object, pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
    } else if (object->id == id_ZAMSSPEEDER && WORLD->current_level == BOUNTYHUNTERPURSUITE_LDATA &&
               object->current_hp < object->max_hitpoints) {
        effect = WORLD->game_debris_sys->entries[134].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(VehicleZamSmokeRate, FRAMETIME) * ((object->max_hitpoints - object->current_hp) / 2);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    character = object->character_data->game_character;
    if (character->hover_height > 0.0f && (character->flags_090 & CHARACTER_RUNTIME_HAS_NO_TURN) == 0) {
        LoopCode(object, pad->buttons_pressed & GAMEPAD_JUMP, pad->buttons_held & GAMEPAD_JUMP, pad, 1);
        TurnCode(object, 0, pad);
        DisorientateCode(object, NULL, 225.0f);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_CAN_FIRE) &&
        (object->character_data->game_character->flags_094 & CHARACTER_OPTION_NO_SHOOT) == 0) {
        if (object->id != id_STAP && object->id != id_STAP2) {
            FireCode(object, pad->buttons_pressed & GAMEPAD_ACTION, pad->buttons_held & GAMEPAD_ACTION, 0.15f, 0);
        } else if (object->character_model->model_data_b[0x16] != NULL) {
            ShootCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 0, 1);
        } else {
            FireCode(object, pad->buttons_pressed & GAMEPAD_ACTION, pad->buttons_held & GAMEPAD_ACTION, 0.25f, 1);
        }
    }
    if (WORLD->current_level == DOGFIGHTA_LDATA) {
        CatchUpCode(object, 0.01f, 2.0f, 0);
    }
    if (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_DRAG_BOMBS) {
        CableCode(object, pad->buttons_pressed & GAMEPAD_SPECIAL, 0.5f);
    }
    if (WORLD->area != NULL && (WORLD->area->flags & AREAFLAG_VEHICLE_AREA) && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) &&
        (TractorBeamEnabled || object->player.powerup_time > 0.0f)) {
        TractorBeamCode(object);
    }
    VehicleThrust(object);
    VehicleLaunch(object);
    FloatCode(object);
    TorpedoCode(object, pad->buttons_held & GAMEPAD_SPECIAL, 0.5f);
    if (object->id == id_ZAMSSPEEDER && WORLD->area != NULL && WORLD->area == BOUNTYHUNTERPURSUIT_ADATA) {
        ShieldCode(object);
    }
    SmartBombCode(object);
    AwkwardShapeCode(object, 0);
    EngineNoiseCode(object, object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED);
    if (((((object->flags_1fc_word >> 7) & 1) && object->current_hp == 1) ||
         (((object->flags_1fc_word >> 7) & 1) == 0 && object->current_hp < 2)) &&
        object->character_data->game_character->variant == CHARVARIANT_TIE &&
        (object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) == 0) {
        effect = WORLD->game_debris_sys->entries[96].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(50.0f, FRAMETIME);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    if (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAR_WHEELS) {
        if (Cheat_IsOn(7) && (pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL))) {
            GameAudio_PlaySfx(0x4b, &object->collision_position, 0, 0);
        }
        object->joint_overrides[0].rotation.x = 0.0f;
        object->joint_overrides[0].joint_index = 0;
        object->joint_overrides[0].flags = 1;
        object->joint_overrides[0].rotation.y =
            (f32)(-(f64)RotDiff(object->previous_movement_angle, object->movement_angle) * PCAtan2RadianScale / (6.0 * (f64)FRAMETIME));
        object->joint_overrides[0].rotation.z = 0.0f;
        object->joint_overrides[1] = object->joint_overrides[0];
        object->joint_overrides[1].joint_index = 1;
        object->joint_override_count = 2;
    }
    if (object->player_index == -1 && (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) &&
        object->character_model->model_data_b[0x2a] != NULL &&
        (object->character_data->game_character->flags_094 & CHARACTER_OPTION_HAS_GRAPPLE)) {
        Grapple_AddDynamic(object, 0);
    }
    if (object->id == id_DODGEM) {
        DodgemCode(object);
    }
    if (GizmoBlowupCheckProximity(WORLD, object) != 0 && VehicleSlowdownCallback != NULL) {
        VehicleSlowdownCallback(object);
    }
}

void Move_REPUBLICGUNSHIP(GAMEOBJECT *object) {
    GAMEPAD *pad;
    if (WORLD->area == NULL || (WORLD->area != GUNSHIP_ADATA && WORLD->area != BONUS_GUNSHIP_ADATA)) {
        Move_VEHICLE(object);
        return;
    }
    pad = object->player.pad;
    KeepWeaponOut(object);
    DropInOutCode(object);
    if ((object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) != 0) {
        return;
    }
    ApplyGravity(object, NULL, FindGunshipHoverHeight(object), 8.0f, NULL);
    TakeHitCode(object);
    FireCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, object->player.pad->buttons_held & GAMEPAD_ACTION, 0.3f, 0);
    if ((object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_DRAG_BOMBS) != 0) {
        CableCode(object, pad->buttons_pressed & GAMEPAD_SPECIAL, 0.5f);
    }
}

void Move_DROID(GAMEOBJECT *object) {
    f32 fall_speed;
    i32 jump_pressed = object->player.pad->buttons_pressed & GAMEPAD_JUMP;
    i32 jump_held = object->player.pad->buttons_held & GAMEPAD_JUMP;
    i32 use_pressed = object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL);
    if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
        if (Cheat_IsOn((i32)&g_unk009099e8[33])) {
            use_pressed = object->player.pad->buttons_pressed & GAMEPAD_ACTION;
        }
        FUN_005ddea0(object);
    } else if (object->character_data->game_character->hover_fall_mode == 4 || object->id == id_PROBEDROID) {
        KeepWeaponOut(object);
    }
    DropInOutCode(object);
    if (object->id == id_BATTLEDROID) {
        fall_speed = 0.0f;
    } else {
        fall_speed = 8.0f;
    }
    ApplyGravity(object, NULL, 0.0f, fall_speed, NULL);
    if ((object->character_data->model_flags & CHARACTER_MODEL_DROID) != 0 || VehicleArea == 0) {
        TakeHitCode(object);
        FUN_00632100((GameObject_s *)object);
        if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
            FUN_00632100((GameObject_s *)object);
        }
        FUN_005dfb80((char *)object);
        FUN_00636c20((GameObject_s *)object);
        ForcePushed_MoveCode(object);
        ForcedBackCode(object);
        FUN_005c7f00((GameObject_s *)object, (WORLDINFO_s *)WORLD);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
        FUN_005b6e90(object, jump_pressed, jump_held, 4, 0, 0, -1);
        FUN_0048f2e0(WORLD, object, object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
    } else {
        FUN_004bf280(object);
        i32 jump_handled = 0;
        if (object->id == id_SUPERBATTLEDROID) {
            WeaponOutCode(object);
            WeaponInCode(object);
            FUN_005ddfb0(object);
            FUN_004d9210(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION,
                         object->player.pad->buttons_pressed & GAMEPAD_SPECIAL, 1, 0, 0);
        } else if (object->id == id_GONKDROID) {
            if (Cheat_IsOn((i32)&g_unk009099e8[9])) {
                FUN_005b6e90(object, jump_pressed, jump_held, 0x40, 0, 0, -1);
                jump_handled = 1;
            }
        } else if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) == 0 &&
                   (object->character_data->game_character->flags_094 & 0x10) == 0) {
            FUN_004d9210(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 0, 0);
        }
        if (jump_handled == 0) {
            FUN_005b6e90(object, 0, 0, 0x80, 0, 0, -1);
        }
    }
    if (object->id == id_BUZZDROID) {
        FUN_004c08f0(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 1, 0.0f);
    }
    FUN_0042b170(object, use_pressed, 0);
    DeactivatedCode(object);
    BurnCode(object, FRAMETIME);
    BeastStartFallCode(object);
    if ((object->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        if ((object->character_data->model_flags & CHARACTER_MODEL_ASTROMECH) != 0) {
            PeriscodeCode(object);
        } else {
            if (VehicleArea == 0) {
                BeastStartFallCode(object);
            }
            if (object->id == id_NAFFDROID1 || object->id == id_NAFFDROID2 || object->id == id_NAFFDROID4 || object->id == id_MOUSEDROID) {
                if (object->ground_flags != 0 && object->player.character_context == CHARACTER_CONTEXT_NONE &&
                    object->player.pad->input_magnitude > 0.0f) {
                    PlaySfx(object->id == id_MOUSEDROID ? (char *)"drd_mousebot_lp" : (char *)"R2Move", &object->collision_position);
                }
            } else if (object->id == id_PROBEDROID) {
                PlaySfx("Probot_EngLp", &object->collision_position);
                i32 fire_pressed = object->player.pad->buttons_pressed & GAMEPAD_ACTION;
                FireCode(object, fire_pressed, fire_pressed, 0.5f, 1);
            }
        }
    }
    if ((object->character_data->game_character->flags_094 & 0x200) != 0) {
        CommunicateCode(object, object->player.pad->buttons_pressed & GAMEPAD_SPECIAL, 0);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) != 0) {
        FUN_0048f2e0(WORLD, object, object->player.pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
        if (WORLD->current_level == g_unk009c3b00) {
            FUN_005b8cf0(object);
        }
    }
    SelfDestructCode(object, object->player.pad->buttons_pressed & GAMEPAD_SPECIAL);
    FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
}

// from lb1 legogame/move_unk.cpp
void FUN_004dc920(GameObject_s *o_) {
    Unk4d9290 *o = (Unk4d9290 *)o_;
    FUN_00609f50((GameObject_s *)o);
    o->f1529 = 0;
    if (o->a->c->f15c != -1) {
        ChatterSfx((GAMEOBJECT *)o, o->a->c->f15c, (f32)o->a->c->f1c7);
    }
    if (o->a->f18 != (i32)Move_VEHICLE && o->f1284 != 0 && !(*(u32 *)&o->f128c & 0x8000)) {
        o->f1284 = 0;
    }
}
