// legogame/move_004c54c0.cpp: ported from saga-pc.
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
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i16 id_GONKDROID = -1;
f32 rocket_speed = 1.2f;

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

void EndForce(GAMEOBJECT *object, i32 mode) {
    if (object != NULL && !(object->flags_1f8 & 0x40000)) {
        object->player.flags_e20 &= ~0x80000;
        object->player.glow_object = NULL;
        object->player.glow_pending = NULL;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
}

struct JCreature {
    u8 pad0[0xe4];
    u32 e4; // 0xe4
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
    u32 pad9e8[90];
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
    u32 pad10e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObj *takeover_source; // 0x1158
    u32 pad115c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[8];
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
    u32 pad15ac[1];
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

struct JForce {
    u32 pad0[4];
    nuvec_s file_position; // 0x10
    u32 pad1c[21];
    f32 horizontal_range; // 0x70
};
struct HeadObj;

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

#define JF(T, o) (*(T *)(obj + (o)))
i32 Unk_HasMatchingListId(struct UnkIdObj *obj, struct UnkIdSrc *src);

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    f32 anim_time;
    u8 padc[0x38 - 0xc];
    u8 anim_flags;
    u8 anim_blending;
    u8 pad3a[0x3e - 0x3a];
    i16 animation_index;
    u8 pad40[0x42 - 0x40];
    i16 requested_anim;
    u8 pad44[0x50 - 0x44];
    struct CHARACTERMODEL_s *p50;
    CHARACTERDATA *p54;
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0x178 - 0x8c];
    nuvec_s collision_min;
    nuvec_s collision_max;
    u8 pad190[0x1e8 - 0x190];
    u64 collide_mask;
    u64 collide_with;
    u8 b1f8;
    u8 pad1f9[0x1fc - 0x1f9];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x24c - 0x200];
    char b24c; // 0x24c
    i8 ground_flags;
    u8 previous_ground_flags;
    u8 pad24f[0x254 - 0x24f];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 pad258[0x259 - 0x258];
    u8 object_id;
    u8 pad25a[0x94c - 0x25a];
    nuvec_s external_force;
    u8 pad958[0x97c - 0x958];
    f32 f97c;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    struct GameObject_s *force_target;
    u8 pad998[0x9a8 - 0x998];
    struct PART_s *part;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char b9db;
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state;
    u8 jump_sequence;
    u8 pad9ca[0x9cc - 0x9ca];
    u32 context_variant_flags;
    u8 pad9d0[0xb4c - 0x9d0];
    void *glow_object;
    void *glow_pending;
    u8 padb54[0xb6a - 0xb54];
    u8 glow_kind;
    u8 glow_pending_kind;
    u8 padb6c[0x10d8 - 0xb6c];
    nuvec_s camera_screen_position;
    u8 pad10e4[0x10f0 - 0x10e4];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    u8 pad1108[0x1114 - 0x1108];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x114c - 0x1118];
    i32 i114c;
    u8 pad1150[0x1180 - 0x1150];
    struct GameObject_s *force_throw_target;
    u8 pad1184[0x1188 - 0x1184];
    struct GameObject_s *force_action_target;
    f32 ground_contact_grace_timer;
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer;
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend;
    u8 pad11a4[0x11c0 - 0x11a4];
    f32 quick_shoot_timer_11c0;
    u8 pad11c4[0x11d0 - 0x11c4];
    f32 quick_shoot_timer;
    u8 pad11d4[0x11f0 - 0x11d4];
    f32 nearby_floor_distance;
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer;
    u8 pad1200[0x1240 - 0x1200];
    f32 f1240;
    u8 pad1244[0x1272 - 0x1244];
    u16 force_heading;
    u8 pad1274[0x1288 - 0x1274];
    u32 flags130c;
    u32 flags128c;
    u8 pad1290[0x1296 - 0x1290];
    u8 b1296;
    u8 pad1297[0x1298 - 0x1297];
    u8 jump_variant_state;
    u8 pad1299[0x129f - 0x1299];
    u8 gun_side;
    u8 pad12a0[0x12a4 - 0x12a0];
    u8 b12a4;
    u8 b12a5;
    u8 pad12a6[0x1370 - 0x12a6];
    u32 flags1370;
    u32 flags1374;
    u32 flags1378;
    u8 pad137c[0x13a4 - 0x137c];
    nuvec_s target_velocity;
    u8 pad13b0[0x13c8 - 0x13b0];
    nuvec_s facing_direction;
    u8 pad13d4[0x150c - 0x13d4];
    i16 character_id;
    u8 pad150e[0x151e - 0x150e];
    u8 b151e;
    u8 pad151f[0x1570 - 0x151f];
    struct GIZFORCE_s *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object;
    u8 pad1580[0x15b0 - 0x1580];
};

void FUN_004c69f0(JObj *object, JForce *force, u8 *animation);

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

i32 FUN_00489c60(GIZFORCESYS *system, GameObject_s *game_object);

// from lb1 legogame/move_unk.cpp
// The "use the Force" move: hold to work the targeted object, otherwise look
// for a target. Shape from saga-pc legogame/move.cpp ForceCode.
static void FUN_004c5620(char *obj, i32 held, i32 pressed) {
    i32 previous = (JF(u32, 0x1378) >> 20) & 1;
    i32 start = 0;
    i32 can_use;
    JForce *force;
    JF(u32, 0x1378) &= ~0x400000u;
    if (JF(i8, 0x9c5) == 8) {
        if ((held || (*(u8 *)(JF(char *, 0x1114) + 0x5a) & 4)) && JF(char *, 0x1570) != NULL) {
            if (GizForce_Complete((GIZFORCE *)JF(char *, 0x1570))) {
                can_use = 0;
            } else {
                can_use = !Unk_HasMatchingListId((struct UnkIdObj *)JF(char *, 0x1570), (struct UnkIdSrc *)obj);
            }
            AlertSurroundingCreatures((gameobject_s *)obj, (nuvec_s *)(obj + 0x80));
            if (can_use) {
                if ((JF(u8, 0x1fc) & 0x80) && JF(u8, 0x254) != 0 && JF(f32, 0x10e0) > 0.0f &&
                    (JF(f32, 0x10d8) < (f64)-0.85f || JF(f32, 0x10d8) > (f64)0.85f)) {
                    can_use = 0;
                }
                if (can_use) {
                    *(char **)(JF(char *, 0x1570) + 0x38) = obj;
                    JF(u16, 0x1272) = GizForces_AngleToForce((nuvec_s *)(obj + 0x5c), (GIZFORCE *)JF(char *, 0x1570));
                    AlertSurroundingCreatures((gameobject_s *)obj, (nuvec_s *)(obj + 0x80));
                    FUN_004c69f0((JObj *)obj, JF(JForce *, 0x1570), JF(u8 *, 0x1624));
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
        FUN_004c69f0((JObj *)obj, force, JF(u8 *, 0x1624));
    }
}

void Unk_InlineUser_004c5620(char *obj, i32 held, i32 pressed) {
    FUN_004c5620(obj, held, pressed);
}

void Unk_InlineUser_004c5530(JObj *object, JForce *force, u8 *animation) {
    FUN_004c5530(object, force, animation);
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
    u8 pad0[0x64 - 0x0];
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
    u8 pad195[0x196 - 0x195];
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
    u8 pad0[0x8 - 0x0];
    MoveAnimPacket anim_packet;
    u8 anim_flags;
    u8 blending;
    u8 pad3a[0x3e - 0x3a];
    u16 animation_index;
    u8 pad40[0x42 - 0x40];
    i16 requested_animation;
    u8 pad44[0x50 - 0x44];
    MoveModel *model;
    MoveCharacter *character_data;
    u16 facing_angle;
    u16 move_angle;
    nuvec_s position;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0x17c - 0x8c];
    f32 f17c;
    u8 pad180[0x188 - 0x180];
    f32 f188;
    u8 pad18c[0x194 - 0x18c];
    f32 upper_y;
    u8 pad198[0x1a0 - 0x198];
    f32 lower_y;
    u8 pad1a4[0x1e8 - 0x1a4];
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

    u8 pad200[0x24c - 0x200];
    i8 player_index;
    u8 ground_flags;
    u8 previous_ground_flags;
    u8 pad24f[0x254 - 0x24f];
    u8 model_draw_result;
    u8 pad255[0x257 - 0x255];
    u8 dead;
    u8 pad258[0x259 - 0x258];
    u8 object_id;
    u8 pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y;
    u8 pad8bc[0x94c - 0x8bc];
    f32 external_force_x;
    f32 external_force_y;
    f32 external_force_z;
    u8 pad958[0x97c - 0x958];
    f32 context_hover_target_y;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    MoveObj *force_target;
    u8 pad998[0x9a8 - 0x998];
    MoveGlowPart *force_throw_part;
    u8 pad9ac[0x9ba - 0x9ac];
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
    u8 pad11c4[0x11c8 - 0x11c4];
    f32 hud_icon_timer;
    u8 pad11cc[0x11f0 - 0x11cc];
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
    u8 pad159a[0x159c - 0x159a];
};
struct NetCharView;
i32 NetCharMatches(struct NetCharView *p, i32 v);

struct MoveCInfo {
    char pad0[8];
    u64 flags; // 0x08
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

enum { CHEAT_FORCEPULL = 20 };

struct MoveObj;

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

void Unk_ResetJumpCamera(GameObject_s *obj, i32);

struct ANIMPACKET_s {
    u8 pad0[0x48 - 0x0];
};

f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

struct GAMEPAD_s {
    struct FRAME_PAD *bound_pad; // 0x0
    u8 pad4[0x28 - 0x4];
    f32 input_magnitude; // 0x28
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

static inline f32 MoveFabs(f32 value) {
    MoveFloatBits in;
    MoveFloatBits out;
    in.f = value;
    out.u = in.u & 0x7fffffff;
    return out.f;
}

extern f32 Unk009612e4;
void FUN_004c5b50(GameObject_s *obj_, i32 arg);

// from lb1 legogame/move_unk.cpp
// push here too (saga does that in FindForcePushTarget)

void Unk_InlineUser_004c5c90(MoveObj *object, MoveObj *target, i32 lightning_index) {
    DrawLightningBolts(object, target, lightning_index);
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

extern CHEAT_s g_unk009099e8[53];

// from lb1 legogame/move_unk.cpp
i32 Move_FaceTarget(MvFaceObj *o) {
    GameObject_s *t = o->p994;
    if (t != 0 && t->b9db == 0x1b && !(t->flags130c & 0x80) && !(t->flags130c & 0x300) && (o->f68 != 0.0f || o->f70 != 0.0f)) {
        o->f5a = (u16)(NuAtan2D(o->f68, o->f70) + 0x8000);
        if (o->b9df == 4 && Cheat_IsOn((i32)&g_unk009099e8[CHEAT_FORCEPULL])) {
            o->f5a += 0x8000;
        }
        return 0;
    }
    FaceOpponent((gameobject_s *)o, 0);
    return 0;
}

extern i16 *g_unk00ac7464;
extern i32 Unk009cb0e0;
u32 Move_CanGrab(GameObject_s *o, GameObject_s *a, GameObject_s *b);

extern CHEAT_s g_unk009099e8[53];

f32 NuSinApprox(i32 angle);
extern f32 ForcePush_Speed;

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

extern i32 Unk009cb0e0;
u32 Move_CanGrab(GameObject_s *o, GameObject_s *a, GameObject_s *b);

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

struct Part8380 *FindPartBySpecial(nuhspecial_s *special);
extern f32 ForceThrowSpeed;
extern f32 ForceThrowGravity;
extern i32 Unk00960e5c;

// from lb1 legogame/move_unk.cpp
// the stack)

static GAMEOBJECT *ForceBackObj = 0;
static NUVEC *ForceBackPos = 0;
static f32 ForceBackRadius = 0;
static f32 ForceBackRadius2 = 0;
static i32 ForceBackType = 0;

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

typedef numtx_s MoveMtx;
extern i32 Unk009c4690;

struct MoveNuCam {
    char pad0[0x30];
    nuvec_s translation; // 0x30
};

static void NuMtxRotateZInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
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
extern f32 ForceGlowRadiusMultiplier;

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

void Unk_InlineUser_004c8df0(MoveObj *object, i32 model) {
    ForceGlowCode(object, model);
}

static f32 rocket_lock_distance = 1.0f;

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

void PartRandomizeSeedsUnk(char *p);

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

struct CHARACTERMODEL_s {
    u8 pad0[0xc - 0x0];
    void **animations;
    u8 pad10[0x6c - 0x10];
};

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern u32 g_unk00933134;
struct GAMEMESSAGE_s;
i32 FindGameMsgs(i32 type, i32 clear, i32 player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);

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

void Unk_InlineUser_004cb710(MoveObj *object) {
    FireBountyHunterRocket(object);
}

struct MoveUnk4cc880Obj {
    void Update();
};

extern f32 JumpAnimHoldTime;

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

struct MoveUnk4cc9f0Obj {
    void Update();
};

struct MoveObj;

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

f32 GameDeflectPartGravity = -2.5f;

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;
