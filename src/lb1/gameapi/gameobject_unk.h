#pragma once
// GameObject_s: only fields with evidence; size 0x15b0 from the stride of the
// object array walked in Condition_CharacterTypeExists.

#include "lb1/nu2api/numath/nuvec.h"

struct CABLE_s;
struct nupad_s;

struct Unk_GameObject50_08_204 {
    u8 pad0[4];
    u32 flags4; // 0x04
};

struct Unk_GameObject50_08 {
    u8 pad0[0x204];
    Unk_GameObject50_08_204 *p204; // 0x204
};

struct Unk_GameObject50_0c {
    u8 pad0[0x104];
    void *p104; // 0x104
    u8 pad1[0x204 - 0x108];
    void *p204; // 0x204
    u8 pad2[0x2c8 - 0x208];
    i32 i2c8; // 0x2c8
};

struct Unk_GameObject50 {
    u8 pad0[8];
    Unk_GameObject50_08 *p08; // 0x08
    Unk_GameObject50_0c *p0c; // 0x0c
    u8 pad10[4];
    void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
    u8 pad0[0x20];
    f32 f20; // 0x20, where the hooks and tail lights are: x, then z
    f32 f24; // 0x24
    f32 f28; // 0x28
    f32 f2c; // 0x2c
    u8 pad30[0x50 - 0x30];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    f32 run_speed;    // 0x58
    u8 pad5c[0x60 - 0x5c];
    f32 air_gravity; // 0x60
    u8 pad64[0x68 - 0x64];
    f32 jump_speed; // 0x68
    u8 pad6c[0xb0 - 0x6c];
    f32 turn_rate; // 0xb0
    u8 padb4[0xf0 - 0xb4];
    u32 flags13c; // 0xf0, ability bits (Condition_HasAbility)
    u8 padf4[0xf8 - 0xf4];
    u32 flags144; // 0xf8
    u32 flags148; // 0xfc
    u32 flags14c; // 0x100
    u8 pad104[0x192 - 0x104];
    i8 grapple_locator[2]; // 0x192
    u8 pad194[0x199 - 0x194];
    i8 hat_locator2; // 0x199, LoseHat fallback locator
    i8 hat_locator;  // 0x19a
};

struct Unk_GameObject54 {
    i32 name_id;     // 0x00, GameObj_GetName (saga character_data->name_id)
    u32 model_flags; // 0x04
    char *name;      // 0x08
    char *file;      // 0x0c
    u8 pad10[0x24 - 0x10];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x2c - 0x28];
    f32 radius2c; // 0x2c, ScaleGameObject: radius before scaling
    u8 pad30[0x34 - 0x30];
    f32 bottom34; // 0x34, GetTopBot
    f32 top38;    // 0x38, GetTopBot
};

struct Unk_GameObject112c {
    nupad_s *pad;                  // 0x00
    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08, EngageBlowup ORs the fire button in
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
    u8 pad40[0x54 - 0x40];
    void *operator_data;      // 0x54
    u16 previous_input_angle; // 0x58

    union {
        u16 flags5a; // 0x5a
        u16 runtime_flags;
    };
};

// FaceOpponent: aim point at +0x58.
struct BlowupTarget_s {
    u8 pad0[0x58];
    nuvec_s mid_position; // 0x58
};

struct NuDynamicLight;

struct AIOPPONENT_s {
    struct GameObject_s *object; // 0x00
};

// FreeGameObjectLights: two 0x2c-byte entries at +0x129c, light first.
struct GameObjectLight_s {
    NuDynamicLight *light;
    u8 pad4[0x2c - 4];
};

struct GameObject_s {
    GameObject_s *objptr;       // 0x00, AddGameObject: itself
    struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290

    union {
        char anim_packet[0x39 - 8];

        struct {
            u8 pad8_38[0x30];
            u8 anim_flags;
        };
    }; // 0x8

    u8 anim_blending;
    u8 pad3a[0x3e - 0x3a];
    i16 animation_index;
    u8 pad40[0x42 - 0x40];
    i16 requested_anim; // 0x42, anim packet: animation to play
    u8 pad44[0x48 - 0x44];
    u8 b48;
    u8 pad49[0x50 - 0x49];
    Unk_GameObject50 *p50;     // 0x50
    Unk_GameObject54 *p54;     // 0x54
    u16 yaw58;                 // 0x58, Action_SetCurrentSpeed rotates velocity by it
    i16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    nuvec_s previous_velocity; // 0x74, GameObjectOrigin: times FRAMETIME
    nuvec_s v80;               // 0x80
    nuvec_s v8c;               // 0x8c, SnapToOrigin: copy of v80
    nuvec_s v98;               // 0x98, SnapToOrigin: copy of position
    f32 scaled_radius;         // 0xa4, ScaleGameObject
    f32 scale;                 // 0xa8
    f32 collision_radius;      // 0xac, ScaleGameObject
    f32 collision_height;      // 0xb0, ScaleGameObject
    f32 scaled_height;         // 0xb4, ScaleGameObject
    u8 mtxb8[0x40];            // 0xb8, numtx_s: turns the character's hooks to world space
    u8 shadow_matrix[0x40];
    u8 reflected_matrix[0x40];
    // GameObjectOrigin: v80 -/+ radius and height, then the three points below
    // (saga names).
    nuvec_s collision_min;      // 0x178
    nuvec_s collision_max;      // 0x184
    nuvec_s upper_position;     // 0x190
    nuvec_s lower_position;     // 0x19c
    nuvec_s collision_origin;   // 0x1a8
    nuvec_s last_safe_position; // 0x1b4, SetToLastSafePos
    nuvec_s v1c0;               // 0x1c0, UpdateLastSafePosition: copy of position
    nuvec_s respawn_position;   // 0x1cc, SnapCreaturePos (saga respawn_position)
    f32 respawn_timer;
    f32 radius; // 0x1dc, PartyMemberInWay: sphere radius - 0.125
    f32 height; // 0x1e0, GameObjectDimensions
    u8 pad1e4[0x1e8 - 0x1e4];
    u64 collide_mask; // 0x1e8, CollidingWithObject: what I am
    u64 collide_with; // 0x1f0, CollidingWithObject: what I touch

    union {
        u32 flags1f8;

        struct {
            u32 : 10;
            u32 creature : 1;
            u32 : 7;
            u32 network_controlled : 1;
        };
    }; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)

        struct {
            u32 b1fc_0 : 1;
            u32 : 1;
            u32 b1fc_2 : 1;
            u32 : 4;
            u32 player_active : 1;
            u32 : 4;
            u32 is_character : 1;
            u32 b1fc_13 : 1;
            u32 jumping : 1;
        };
    };

    nuvec_s v200; // 0x200
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;
    f32 f21c;                          // 0x21c, AddGameObject: 2000000
    f32 f220;                          // 0x220, AddGameObject: 2000000
    f32 f224;                          // 0x224, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x228, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;
    u16 pitch_angle; // 0x244
    u16 u246;        // 0x246, MovingBackwards: facing compared with pad input
    u16 roll_angle;
    i16 supporting_platform_id; // 0x24a, UpdateLastSafePosition (saga name)
    char b24c;                  // 0x24c
    i8 b24d;                    // 0x24d, AISysGetCharacterPathPos last argument
    u8 b24e;                    // 0x24e
    i8 b24f;                    // 0x24f, 9 = in swamp (Condition_InSwamp)
    i8 b250;                    // 0x250, AddGameObject: -1
    i8 surface;                 // 0x251, TerSurface index (Hub_CanStartMenu)
    u8 is_underwater;
    u8 intersects_water;
    u8 b254; // 0x254, Action_FollowDirection: drawn (fire only if set)
    u8 effect_flags;
    u8 pad256[0x257 - 0x256];
    char b257; // 0x257
    u8 b258;   // 0x258, GameObjectDimensions
    u8 b259;   // 0x259, object index (bit in collide_mask)
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;
    u16 resolved_collision_priority;
    u8 pad262[0x268 - 0x262];
    u64 collision_exclusion_bits;
    u64 mask270;   // 0x270, bit per object (RemoveGameObject)
    u64 area_mask; // 0x278, bit per AI trigger area
    u8 pad280[0x290 - 0x280];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u8 pad290[0x294 - 0x290];
            u8 *script294;
            u8 pad298[0x338 - 0x298];
            void *ai_locator;
            u8 pad33c[0x344 - 0x33c];
            u8 creature_set;
            u8 pad345[0x360 - 0x345];
            GameObject_s *ai_owner; // 0x360 (process290 + 0xd0), AddGameObject
            struct GameObject_s *nearest_opponent;
            u8 pad368[0x36c - 0x368];
            struct GameObject_s *pending_nearest_opponent;
            f32 pending_nearest_metric;
            struct AIOPPONENT_s *p374; // 0x374, the object the AI fights
            f32 ai_opponent_metric;
            struct GameObject_s *pending_opponent;
            f32 pending_opponent_metric;
            u8 pad384[0x394 - 0x384];
            nuvec_s movement_destination;
            f32 movement_stopping_distance;
            nuvec_s movement_position;
            f32 mover_height;
            i16 s3b4; // 0x3b4, ResetPlayerAI: -1
            i16 s3b6; // 0x3b6, ResetPlayerAI: -1
            i16 s3b8; // 0x3b8, ResetPlayerAI: -1
        };

        struct {
            u8 pad290_3c0[0x130];
            u64 route_mask;
        };
    };

    u8 b3c8; // 0x3c8
    u8 path_update_flag;
    u8 pad3ca[0x3cc - 0x3ca];
    u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
    u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
    u8 control_rotational; // 0x3d0, Action_SetControlSystem
    u8 pad3d1[0x3d4 - 0x3d1];
    struct AIGROUP_s *group;
    u8 group_member_index;
    u8 group_column;
    u8 group_row;
    u8 pad3db[0x3dc - 0x3db];
    nuvec_s v3dc;
    struct AIPATH_s *path;               // 0x3e8
    struct AIPATHCNX_s *path_connection; // 0x3ec
    u8 path_direction;                   // 0x3f0
    u8 pad3f1[0x3f6 - 0x3f1];
    u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
    u8 pad3f8[0x404 - 0x3f8];
    nuvec_s last_path_position;
    u8 pad410[0x418 - 0x410];
    u32 u418; // 0x418, ResetPlayerAI: 0
    u8 pad41c[0x420 - 0x41c];
    f32 antinode_timer; // 0x420
    void *p424;         // 0x424, ResetPlayerAI: NULL
    void *p428;         // 0x428, ResetPlayerAI: NULL
    u8 pad42c[0x444 - 0x42c];
    void *respawn_locator;
    nuvec_s fallback_destination;
    u8 pad454[0x458 - 0x454];
    f32 movement_parameter;
    u8 pad45c[0x47c - 0x45c];
    nuvec_s *look_target; // 0x47c, AI look target (process290 + 0x1ec)

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u32 navigation_flags;
    f32 move_range;   // 0x488
    u32 capabilities; // 0x48c, Action_SetCapability
    u32 u490;         // 0x490, ResetPlayerAI: 0
    i32 respawn_count;
    f32 spawn_delay;
    u8 pad49c[0x530 - 0x49c];
    u8 lighting_packet;
    u8 pad531[0x870 - 0x531];
    u8 sock_pos870;   // 0x870, ComplexSockPosition out
    char sock_id;     // 0x871, -1 = none
    i16 sock_segment; // 0x872
    u8 pad874[0x878 - 0x874];
    nuvec_s sock_mid; // 0x878, ComplexSockPosition midpoint
    u8 pad884[0x896 - 0x884];
    u16 sock_mid_rot_y; // 0x896
    u8 pad898[0x89c - 0x898];
    f32 sock_distance; // 0x89c, distance along the current sock
    u8 pad8a0[0x8a8 - 0x8a0];
    nuvec_s contact_position; // 0x8a8
    nuvec_s contact_normal;   // 0x8b4
    i8 contact_material[4];   // 0x8c0
    u8 pad8c4[0x8c8 - 0x8c4];
    u8 shadows[0x64];

    union {
        struct {
            u8 pad92c[0x950 - 0x92c];
            f32 f950; // 0x950, GameObjectOrigin: terrain origin y for one context
            u8 pad954[0x958 - 0x954];
            nuvec_s v958; // 0x958, GameObjectOrigin: terrain origin for one context
            nuvec_s v964;
        };

        struct {
            u8 pad92c_94c[0x20];
            nuvec_s external_force;
        };

        struct {
            u8 pad92c_94c_2[0x20];
            nuvec_s carry_basis[3];
        };
    }; // 0x964

    nuvec_s attach_offset; // 0x970
    f32 f988;              // 0x97c
    f32 f98c;              // 0x980
    u8 pad8[0x988 - 0x984];
    f32 f998; // 0x988
    f32 airborne_action_timer;
    f32 jump_start_height;
    GameObject_s *force_target;    // 0x994
    BlowupTarget_s *blowup_target; // 0x998
    void *p9b0;                    // 0x99c, Action_ThrowDetonator clears
    void *p9b4;                    // 0x9a0
    void *p9a4;
    struct TECHNO_s *techno; // 0x9a8
    i32 i9ac;
    void *p9b0_9b0;
    u16 saved_pitch;
    u16 start_angle; // 0x9b6
    u16 saved_roll;
    i16 s9d0; // 0x9ba
    i16 s9d2; // 0x9bc
    u8 b9d4;  // 0x9be
    u8 pad9bf;
    u8 b9c0; // 0x9c0
    u8 pad9c1;
    u8 b9d8;           // 0x9c2
    u8 b9d9;           // 0x9c3
    u8 b9da;           // 0x9c4
    char b9db;         // 0x9c5
    u8 b9dd;           // 0x9c6, GameObjectOrigin: 5 with context 0x960494 = use v958
    char special_move; // 0x9c7, -1 = none
    u8 b9df;           // 0x9c8
    u8 b9e0;           // 0x9c9
    u8 b9e1;           // 0x9ca
    u8 hit_variant;    // 0x9cb

    union {
        u32 flags9e4; // 0x9cc

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9cc bit 7, ObjOpponentStillThere
        };

        struct {
            u32 : 3;
            u32 smashed : 1;
            u32 : 1;
            u32 on_zipup : 1;
            u32 hit_done : 1;
            u32 : 1;
            u32 b9e4_8 : 1;
            u32 grabbing : 1;
            u32 b9e4_10 : 1;
            u32 b9e4_11 : 1;
            u32 : 8;
            u32 placed : 1;
            u32 : 3;
            u32 end_right : 1;
            u32 end_left : 1;
        };

        struct {
            u8 pad9cc_9ce[0x2];
            u8 b9ce;
        };
    };

    f32 f9e8;  // 0x9d0
    char b9ec; // 0x9d4
    u8 b9ed_lo : 1;
    u8 tag_disabled : 1; // 0x9d5 bit 1, Action_SetTaggable
    u8 b9ed_hi : 6;
    u8 pad9d6[0x9d7 - 0x9d6];
    u8 b9d7;
    struct GameObject_s *pending_tag_target;
    u8 sock_angles[4]; // 0x9dc, ComplexSockAngles out
    char mini_anim_packet[280];
    u8 padaf8[0xb00 - 0xaf8];
    u8 items[0x8];
    struct PLAYERITEM_s *current_item;
    void *item_aim_target;
    u8 item_aim_type;
    u8 padb11[0xb14 - 0xb11];
    nuvec_s hand_position;
    u64 carried_item_flags; // 0xb20, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb30 - 0xb28];

    union {
        u64 ub48;

        struct {
            u8 padb30_b34[0x4];
            u32 ub48_hi;
        };
    }; // 0xb30, Condition_GotGun

    u8 padb38[0xb3c - 0xb38];
    i16 sb54;
    u8 padb3e[0xb3f - 0xb3e];
    u8 bb57;
    nuvec_s glow_position;
    void *glow_object;
    u8 padb50[0xb6a - 0xb50];
    u8 glow_kind;
    u8 padb6b[0xb6c - 0xb6b];
    f32 picked_up_weapon_timer;                 // 0xb6c, Condition_OpponentJustPickedUpWeapon
    struct SCOREMULTIPLIER_s *score_multiplier; // 0xb70
    void *los_info;
    u8 padb78[0xb7c - 0xb78];
    void *pb94;

    struct {
        f32 m[16];
    } locator_mtx[21]; // 0xb80

    u8 pad10c0[0x10d8 - 0x10c0];
    nuvec_s camera_screen_position;    // 0x10d8
    nuvec_s last_safe_camera_position; // 0x10e4, UpdateLastSafePosition
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    u8 pad1108[0x1114 - 0x1108];
    Unk_GameObject112c *p112c; // 0x1114
    struct SOCKPOSITION_s *previous_sock;
    u8 pad111c[0x1120 - 0x111c];
    struct PART_s *incoming_part;
    u8 pad1124[0x1128 - 0x1124];
    void *deflecting_part;            // 0x1128, Condition_PlayerDeflectingPart
    struct Unk_GameObject1144 *p1144; // 0x112c, byte 0x14 bit 2: Player_HasDeflectBolts
    struct BATARANG_s *batarang;
    struct TORPEDOPACKET_s *torpedo; // 0x1134
    GameObject_s *target1150;        // 0x1138, TargetGameObject: kept only as fallback
    u8 pad1154[0x1140 - 0x113c];
    GameObject_s *p1158;           // 0x1140
    GameObject_s *last_takeover;   // 0x1144, Action_TakeOver "last"
    GameObject_s *coupled_trailer; // 0x1148, Action_UncoupleVehicles
    i32 i1164;                     // 0x114c, TargetGameObject: 1 or 2 = skip coupled vehicles

    union {
        struct {
            u8 pad1150[0x1168 - 0x1150];
            struct GameObject_s *block_attacker;
            struct GameObject_s *incoming_melee;
            struct GameObject_s *incoming_special;
            struct bolt_s *incoming_bolt;
            u8 pad1178[0x117c - 0x1178];
            i32 i11b0; // 0x117c
            u8 plb1x_ad1_1b4[0x1188 - 0x1180];
        };

        struct {
            u8 pad1150_1164[0x14];
            struct Unk5d7ec0Node *streaks[4][2];
            struct GameObject_s *airborne_collision_target;
        };
    };

    i32 i11bc; // 0x1188
    f32 f11c0; // 0x118c
    f32 f11c4; // 0x1190
    u8 pad1da0[0x1198 - 0x1194];
    f32 f11cc;              // 0x1198
    f32 f11d0;              // 0x119c
    f32 f11d4;              // 0x11a0
    f32 weapon_scale;       // 0x11a4
    f32 weapon_scale_rate;  // 0x11a8
    f32 f11f0;              // 0x11ac
    f32 delayed_turn_timer; // 0x11b0
    f32 combo_input_timer;
    u8 pad11b8[0x11bc - 0x11b8];
    f32 f11bc;

    union {
        struct {
            f32 f1204; // 0x11c0
            f32 f1208; // 0x11c4
            f32 f120c; // 0x11c8, PauseGame clears
            f32 f11cc_11cc;
            u8 pad11d0[0x11d4 - 0x11d0];
            f32 f11d4_11d4;
            u8 pad11d8[0x11e0 - 0x11d8];
        };

        f32 hit_cooldown[5];
    };

    f32 terrain_origin_floor_offset; // 0x11e0, GameObjectOrigin (saga name)
    u8 pad11e4[0x11e8 - 0x11e4];
    f32 f1228;               // 0x11e8
    f32 fall_recovery_timer; // 0x11ec, UpdateLastSafePosition (saga name)
    f32 nearby_floor_distance;
    f32 f1234; // 0x11f4, PauseGame sets the toggle hold time
    f32 f1238; // 0x11f8, UpdateLastSafePosition: camera copy needs <= 0
    f32 f123c; // 0x11fc
    f32 panel_delay;
    f32 fall_hover_height; // 0x1204, UpdateLastSafePosition (saga name)
    u8 pad1248[0x1210 - 0x1208];
    f32 ripple_sfx_timer; // 0x1210
    f32 f1250;            // 0x1214
    f32 f1254;            // 0x1218, Action_SetCurrentSpeed sets 1 for RUN

    union {
        u8 plb1x_ad1_258[0x1228 - 0x121c];

        struct {
            u8 pad121c_1220[0x4];
            f32 takeover_timer;
            f32 f1224;
        };
    };

    f32 f1264; // 0x1228
    u8 pad122c[0x1234 - 0x122c];
    f32 f1270; // 0x1234
    f32 f1274; // 0x1238
    f32 f1278; // 0x123c, > 0 grants every Player_Has* power
    f32 f127c; // 0x1240
    u8 pad1244[0x1250 - 0x1244];
    f32 f1250_1250;
    f32 f1254_1254;
    nuvec_s reset_velocity; // 0x1258, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;   // 0x1264
    u8 pad1268[0x1278 - 0x1268];
    i16 s12fc; // 0x1278
    u8 pad12fe[0x127c - 0x127a];
    i16 s1300;                // 0x127c
    i16 s1302;                // 0x127e
    u16 movement_lean_angle;  // 0x1280
    u16 secondary_lean_angle; // 0x1282
    u16 tertiary_lean_angle;  // 0x1284
    u16 looping_sfx;          // 0x1286

    union {
        u32 flags130c; // 0x1288

        struct {
            u32 : 31;
            u32 weapon_out : 1; // 0x1288 bit 31
        };

        struct {
            u32 : 5;
            u32 update_skipped : 1;
            u32 : 13;
            u32 weapon_animation : 1;
        };
    };

    union {
        u32 flags1310;

        struct {
            u32 : 1;
            u32 b1310_1 : 1;
        };

        struct {
            u32 : 22;
            u32 b1310_22 : 1;
            u32 b1310_23 : 1;
        };
    }; // 0x128c

    u8 pad1290[0x1294 - 0x1290];
    u8 blocked_attack_stage;
    u8 block_latch;
    u8 pad1296[0x1297 - 0x1296];
    u8 shot_flags;
    u8 b131c;              // 0x1298
    u8 weapon_scale_state; // 0x1299
    u8 sabre_flags;
    u8 sabre_damage;
    u8 pad129c[0x129d - 0x129c];
    u8 shield_hitpoints; // 0x129d
    u8 shield_state;     // 0x129e, ResetAIOverrideCharacter: 4
    u8 gun_side;
    u8 pad12a0[0x12a5 - 0x12a0];
    u8 b12a5;
    u8 slam_effect;
    u8 b132b; // 0x12a7
    u8 b12a8; // 0x12a8
    u8 b12a9;
    i8 blade_states[4];
    u8 pad12ae[0x12b4 - 0x12ae];
    f32 seek_scale133c;
    u8 pad12b8[0x12c4 - 0x12b8];
    f32 f135c; // 0x12c4
    u8 pad1360[0x12cc - 0x12c8];
    nuvec_s aim_target; // 0x12cc, EngageBlowup
    nuvec_s previous_script_target_position;
    void *movement_spline; // 0x12e4
    u8 pad1380[0x12eb - 0x12e8];
    u8 movement_spline_finished; // 0x12eb
    u8 pad12ec[0x1304 - 0x12ec];
    nuvec_s movement_spline_offset;
    u8 pad1310[0x1314 - 0x1310];
    nuvec_s render_offset;
    GameObject_s *fire_target13b8; // 0x1320, Action_FollowDirection
    GameObject_s *takeover_target; // 0x1324
    void *tag_callback;
    nuvec_s *context_target_position; // 0x132c

    union {
        u64 mask13c8;

        struct {
            u8 pad1330_1334[0x4];
            u32 seen_opponents_hi;
        };
    }; // 0x1330, bit per object (RemoveGameObject)

    union {
        u64 mask13d0;

        struct {
            u8 pad1338_133c[0x4];
            u32 excluded_opponents_hi;
        };
    }; // 0x1338, bit per object (RemoveGameObject)

    GameObject_s *alert_target; // 0x1340, Action_SetSide clears
    f32 alert_target_timer;     // 0x1344
    f32 current_speed_mul;      // 0x1348
    f32 f13e4;                  // 0x134c
    f32 f1350;
    f32 run_speed_override;  // 0x1354, Action_SetRunSpeed (1e9 = none)
    f32 walk_speed_override; // 0x1358
    u8 pad135c[0x1364 - 0x135c];
    f32 f13fc;               // 0x1364
    f32 f1400;               // 0x1368, PauseGame clears
    u32 ignore_trigger_sets; // 0x136c, bit per trigger set 1..31

    union {
        u32 flags140c; // 0x1370

        struct {
            u32 : 6;
            u32 keep_weapon_out : 1; // 0x1370 bit 6
            u32 : 4;
            u32 can_attack : 1; // 0x1370 bit 11
            u32 : 7;
            u32 predictive_aim : 1; // 0x1370 bit 19, EngageBlowup "predictive"
            u32 : 2;
            u32 respawnable : 1;        // 0x1370 bit 22
            u32 respawn_at_origin : 1;  // 0x1370 bit 23
            u32 portal_enabled : 1;     // 0x1370 bit 24, PortalGameObject
            u32 portal_update_room : 1; // 0x1370 bit 25, PortalGameObject
            u32 : 1;
            u32 catch_up_forbidden : 1; // 0x1370 bit 27
            u32 cannot_drop_in : 1;     // 0x1370 bit 28
        };

        struct {
            u32 : 15;
            u32 made_noise : 1;
            u32 : 2;
            u32 b140c_18 : 1;
            u32 : 7;
            u32 portal_enabled_1370 : 1;
            u32 : 4;
            u32 sees_hidden : 1;
        };
    };

    union {
        u32 flags1410; // 0x1374

        struct {
            u32 : 6;
            u32 dont_move : 1;        // 0x1374 bit 6
            u32 dont_set_stopped : 1; // 0x1374 bit 7
            u32 : 5;
            u32 doomed_take_damage : 1;     // 0x1374 bit 13
            u32 still_do_take_hit_anim : 1; // 0x1374 bit 14
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1374 bit 23, ResetPlayerAI clears it
            u32 invulnerable : 1; // 0x1374 bit 24
            u32 : 1;
            u32 not_with_party : 1; // 0x1374 bit 26
        };

        struct {
            u32 : 2;
            u32 prefers_players : 1;
            u32 : 2;
            u32 cannot_be_seen : 1;
        };
    };

    union {
        u32 flags1414; // 0x1378

        struct {
            u32 : 2;
            u32 can_be_carried : 1; // 0x1378 bit 2
            u32 : 3;
            u32 no_time_based_update : 1; // 0x1378 bit 6
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1378 bit 8
            u32 : 2;
            u32 ignore_slide_terrain : 1; // 0x1378 bit 11
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1378 bit 13
            u32 use_one_at_once : 1;       // 0x1378 bit 14
            u32 : 8;
            u32 item_ignore_los : 1;           // 0x1378 bit 23
            u32 ignore_last_safe_path_pos : 1; // 0x1378 bit 24
            u32 no_idle_speed : 1;             // 0x1378 bit 25
        };

        struct {
            u32 : 5;
            u32 b1414_5 : 1;
            u32 : 1;
            u32 b1414_7 : 1;
            u32 : 8;
            u32 use_one_at_once_1378 : 1;
            u32 : 13;
            u32 b1414_30 : 1;
        };

        struct {
            u8 pad1378_137a[0x2];
            u8 b137a;
        };
    };

    union {
        u32 flags1418; // 0x137c

        struct {
            u32 : 1;
            u32 process_when_deactivated : 1; // 0x137c bit 1
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x137c bit 5
            u32 ignore_phobia : 1;               // 0x137c bit 6
            u32 can_be_targetted_by_cable : 1;   // 0x137c bit 7
            u32 deflect_bolts : 1;               // 0x137c bit 8
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x137c bit 11
            u32 : 3;
            u32 woozy : 1; // 0x137c bit 15
            u32 : 3;
            u32 near_techno : 1;   // 0x137c bit 19
            u32 whip_disabled : 1; // 0x137c bit 20
        };

        struct {
            u32 : 16;
            u32 b1418_16 : 1;
            u32 : 5;
            u32 whip_disabled_137c : 1;
            u32 : 1;
            u32 no_object_collision : 1;
        };
    };

    union {
        u32 u141c;            // 0x1380, ResetPlayerAI: 0
        void *can_use_object; // 0x1380, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1384, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1384, GameObjectSetCanUse
            u8 use_action2; // 0x1385, GameObjectSetCanUse 4th argument
        };
    };

    union {
        u32 u1424;                // 0x1388, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1388, GameObjectSetCanUse
    };

    u32 u1428;               // 0x138c
    u32 invulnerable_except; // 0x1390, Action_SetInvulnerable hit-type mask
    u32 flags1430;           // 0x1394
    u8 pad1398[0x139c - 0x1398];
    f32 off_screen_timer;                      // 0x139c, Condition_OffScreenTimer
    struct AILOCATOR_s *doomed_escape_locator; // 0x13a0
    nuvec_s v13a4;                             // 0x13a4
    nuvec_s surface_normal;
    u8 pad13bc[0x13c8 - 0x13bc];
    nuvec_s facing_direction; // 0x13c8
    u8 pad13d4[0x1488 - 0x13d4];
    f32 bottom1524;        // 0x1488, GetTopBot
    f32 top1528;           // 0x148c, GetTopBot
    f32 f152c;             // 0x1490, AddGameObject: 1
    f32 f1530;             // 0x1494
    f32 f1534;             // 0x1498
    f32 collision_y_scale; // 0x149c, GetTopBot
    f32 f153c;             // 0x14a0, ResetAIOverrideCharacter: 0
    f32 death_delay;
    f32 f1544;           // 0x14a8, ResetAIOverrideCharacter: 0
    f32 f1548;           // 0x14ac, AddGameObject: 2000000
    f32 flicker_time;    // 0x14b0
    f32 camera_distance; // 0x14b4, GameObjectToCameraDistances
    f32 shadow_opacity;
    f32 shadow_radius;
    f32 hover_height_override; // 0x14c0
    f32 scale_override;
    f32 terrain_impact_speed; // 0x14c8
    f32 anim_speed_mul;       // 0x14cc
    u8 pad14d0[0x14d4 - 0x14d0];
    f32 fall_acceleration_timer;
    void *hat;          // 0x14d8, LoseHat clears it
    void *p1578;        // 0x14dc
    CABLE_s *cable157c; // 0x14e0
    u32 flags1580;      // 0x14e4, 4 = can shoot off screen
    u32 u1584;          // 0x14e8, AddGameObject: 1
    u32 extra_layers;   // 0x14ec
    i32 shadow_joint_mask;
    u32 u14f4;
    i16 terrain_contact_mask;
    u16 shadow_pitch;
    u16 shadow_roll;
    u8 pad14fe[0x1506 - 0x14fe];
    u16 previous_movement_angle;
    u16 s1508;
    u8 pad150a[0x150c - 0x150a];
    i16 type15b0; // 0x150c
    i16 route_character_id;
    i16 route_item_index;
    i16 room;  // 0x1512, PortalGameObject
    i16 s15b8; // 0x1514, platform id compared with LevSafePlatID
    u8 pad15ba[0x1518 - 0x1516];
    i16 platform_id; // 0x1518, -1 = none (PlatOnOff index)
    u8 ai_frame_event;
    u8 dont_draw_frames; // 0x151b
    u8 contact_count;    // 0x151c
    u8 b15c1;            // 0x151d, GameObjectDimensions
    u8 b15c2;            // 0x151e, AddGameObject: 2
    u8 reflection_enabled;
    u8 reflection_active;
    u8 b1521;
    u8 hitpoints;  // 0x1522, max
    i8 current_hp; // 0x1523
    u8 pad1524[0x1525 - 0x1524];
    u8 route_start_index;
    u8 pad1526[0x1528 - 0x1526];
    u8 b1528;
    u8 attack_override; // 0x1529, Action_AttackOpponent
    u8 b15ca;           // 0x152a, ResetPlayerAI: 0
    u8 b15cb;           // 0x152b
    u8 b15cc;           // 0x152c
    u8 route_search_index;
    i16 safe_platform_id; // 0x152e, SetToLastSafePos: -1 = none
    u32 u15d0;            // 0x1530
    f32 f15d4;            // 0x1534
    struct AIPATHNODE_s *previous_path_target;
    nuvec_s v153c;
    GameObject_s *opponent;      // 0x1548, Action_SetOpponent
    GameObject_s *last_attacker; // 0x154c, Condition_BeenHitBy
    u8 pad1550[0x1554 - 0x1550];
    void *move_callback;
    u32 u1558;
    f32 ai_elapsed_time;
    nuvec_s saved_position; // 0x1560
    f32 f156c;
    struct GIZFORCE_s *gizforce_target; // 0x1570
    struct GIZDIG_s *dig;               // 0x1574
    u8 pad19[0x1580 - 0x1578];
    struct AITRIGGERSET_s *active_trigger_set; // 0x1580, Action_UseTriggerSet
    u8 pad1584[0x1598 - 0x1584];
    i16 s162c; // 0x1598
    u8 pad159a[0x15a0 - 0x159a];
    i16 weapon_anim;
    i16 s15a2;
    u8 pad15a4[0x15ac - 0x15a4];
    i16 jump_animation; // 0x15ac
    i16 land_animation;
};

// PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
struct PART_s {
    u8 pad0[0x30];
    nuvec_s pos; // 0x30
    u8 pad1[0x80 - 0x3c];
    nuvec_s v80; // 0x80
    nuvec_s collision_min;
    nuvec_s collision_max;
    nuvec_s impact_position; // 0xa4
    nuvec_s impact_normal;   // 0xb0
    u8 padbc[0xc8 - 0xbc];
    nuvec_s previous_position;
    GameObject_s *objd4; // 0xd4
    struct GameObject_s *recipient;
    u8 paddc[0xe0 - 0xdc];
    f32 radius; // 0xe0
    f32 collision_radius;
    u8 pade8[0xfc - 0xe8];
    f32 scale_time;
    f32 f100; // 0x100, ThermalDetonator: beep while in (0, 1)
    u8 pad104[0x10c - 0x104];
    u32 flags10c; // 0x10c, KillPart: 0x20000 = owns debris
    u8 pad110[0x134 - 0x110];
    i32 spin_rate;
    u8 pad138[0x13e - 0x138];
    u16 rotation_y;
    u16 rotation_z;
    u8 pad142[0x148 - 0x142];
    u32 flags148;         // 0x148
    void *source_special; // 0x14c

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0x1b4 - 0x15c];
    void *move_callback;
    u8 pad1b8[0x1c4 - 0x1b8];
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
    u8 pad1c8[0x1cc - 0x1c8];
    void *update_callback;
    void (*stop_callback)(struct PART_s *part); // 0x1d0
    u8 pad1d4[0x1d8 - 0x1d4];
    void *draw_callback;
    u8 pad1dc[0x1e0 - 0x1dc];
    void *debris_key;       // 0x1e0
    i32 *lighting_template; // 0x1e4
    u8 pad1e8[0x1fc - 0x1e8];
    i32 kill_effect; // 0x1fc
    u8 pad200[0x20c - 0x200];
    f32 kill_effect_scale; // 0x20c
    u8 pad210[0x216 - 0x210];
    i8 force_player_mask; // 0x216
    u8 pad217[0x219 - 0x217];
    u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
    u8 b21a;
    u8 pad21b[0x21c - 0x21b];
    f32 item_lifetime;
    u8 pad220[0x228 - 0x220];
    i32 force_flags;
    f32 reflection_height; // 0x22c
    u8 blowup[0x8];
    u8 pad238[0x244 - 0x238];
    struct PLAYERITEMTYPE_s *item_type;
    u8 pad248[0x250 - 0x248];
};

extern "C" GameObject_s *Obj;
extern "C" i32 HIGHGAMEOBJECT;
