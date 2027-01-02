// legogame/batarang.cpp: ported from saga-pc.
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
f32 BatmanJumpDistance[3] = {0.8f, 1.2f, 1e+04f};
extern "C" {
    i16 ID_DEFAULTCHARACTER_B = -1;
}

extern "C" void Batarang_GetSightInfo(i32 character, i32 *red, i32 *green, i32 *blue, char *text) {
    if (character == ID_DEFAULTCHARACTER_B) {
        *red = 255;
        *green = 0;
        *blue = 31;
        if (text != NULL) {
            NuStrCpy(text, "\xc2\xb1");
        }
    } else {
        *red = 255;
        *green = 223;
        *blue = 0;
        if (text != NULL) {
            NuStrCpy(text, "\xc2\xa7");
        }
    }
}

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

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };

    u8 pad10[4];
    void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
    u8 pad0[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u8 padb4[0xbc - 0xb4];
    f32 fbc;        // 0xbc, GameShadow: 0 = ignore hover layer
    f32 jump_speed; // 0xc0
    u8 pad0c4[0xc8 - 0xc4];
    f32 jump_height;       // 0xc8
    f32 second_jump_speed; // 0xcc
    u8 pad0d0[0xd4 - 0xd0];
    f32 second_jump_height; // 0xd4
    u8 pad0d8[0xdc - 0xd8];
    f32 jump_hold_duration; // 0xdc
    f32 collision_radius;   // 0xe0, GameObjectDimensions (times f152c)
    u8 pad0e4[0x13c - 0xe4];
    u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
    u8 pad140[0x144 - 0x140];
    u32 flags144; // 0x144
    u32 flags148; // 0x148
    u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
    u8 b150;      // 0x150, bit 1: Player_HasFastBuild
    u8 pad1[0x1a0 - 0x151];
    i16 sfx_die;    // 0x1a0
    i16 sfx_hurt;   // 0x1a2
    i16 sfx_doomed; // 0x1a4
    i16 sfx_grunt;  // 0x1a6
    u8 pad1a8[0x1ba - 0x1a8];
    i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
    i16 s1bc; // 0x1bc
    i16 s1be; // 0x1be
    i16 s1c0; // 0x1c0
    u8 pad1c2[0x1d6 - 0x1c2];
    i16 s1d6; // 0x1d6
    u8 pad2[4];
    u8 b1dc[1]; // 0x1dc
    u8 pad1dd[0x1f8 - 0x1dd];
    i8 locators1f8[2]; // 0x1f8, FUN_005cfc30: start and end point, -1 = none
    u8 pad1fa[0x213 - 0x1fa];
    i8 collision_locator; // 0x213, GameObjectDimensions: -1 = none
    u8 pad214[0x215 - 0x214];
    i8 model_origin_locator; // 0x215, GameObjectOrigin: -1 = none (saga
                             // model_origin_joint)
    u8 pad216[0x217 - 0x216];
    i8 hat_locator2; // 0x217, LoseHat fallback locator
    i8 hat_locator;  // 0x218
    u8 pad219[0x226 - 0x219];
    u8 b226;             // 0x226, Action_SetHitPoints default hit points
    u8 shield_hitpoints; // 0x227
    u8 pad228[0x22b - 0x228];
    u8 hover_fall_mode; // 0x22b
    u8 pad22c[0x236 - 0x22c];
    i8 b236; // 0x236
};

struct Unk_GameObject54 {
    i32 name_id;     // 0x00, GameObj_GetName (saga character_data->name_id)
    u32 model_flags; // 0x04
    u8 pad8[0xc - 8];
    char *file; // 0x0c
    u8 pad10[0x24 - 0x10];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x2c - 0x28];
    f32 radius2c; // 0x2c, ScaleGameObject: radius before scaling
    u8 pad30[0x34 - 0x30];
    f32 bottom34; // 0x34, GetTopBot
    f32 top38;    // 0x38, GetTopBot
};

typedef struct SOCKROT_s {
    u16 x;
    u16 y;
} SOCKROT;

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

// FaceOpponent: aim point at +0x58.
struct BlowupTarget_s {
    u8 pad0[0x58];
    nuvec_s mid_position; // 0x58
};
struct nupad_s;

struct Unk_GameObject112c {
    nupad_s *pad0; // 0x00
    u8 pad1[8 - 4];
    u32 buttons8; // 0x08, EngageBlowup ORs the fire button in
    u8 pad0c[0x26 - 0xc];
    u16 input_angle; // 0x26
    f32 f28;         // 0x28, input magnitude
    u8 pad2c[0x54 - 0x2c];
    void *operator_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 flags5a; // 0x5a
};
struct NuDynamicLight;

// FreeGameObjectLights: two 0x2c-byte entries at +0x129c, light first.
struct GameObjectLight_s {
    NuDynamicLight *light;
    u8 pad4[0x2c - 4];
};
struct AILOCATOR_s;
struct CABLE_s;

struct GameObject_s {
    GameObject_s *objptr;       // 0x00, AddGameObject: itself
    struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290
    char anim_packet[0x42 - 8]; // 0x08
    i16 requested_anim;         // 0x42, anim packet: animation to play
    u8 pad44[0x50 - 0x44];
    Unk_GameObject50 *p50;      // 0x50
    Unk_GameObject54 *p54;      // 0x54
    u16 facing_angle;           // 0x58, Action_SetCurrentSpeed rotates velocity by it
    u16 movement_facing_angle;  // 0x5a
    nuvec_s position;           // 0x5c
    nuvec_s velocity;           // 0x68
    nuvec_s previous_velocity;  // 0x74, GameObjectOrigin: times FRAMETIME
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c, SnapToOrigin: copy of collision_position
    nuvec_s v98;                // 0x98, SnapToOrigin: copy of position
    f32 scaled_radius;          // 0xa4, ScaleGameObject
    f32 scale;                  // 0xa8
    f32 collision_radius;       // 0xac, ScaleGameObject
    f32 collision_height;       // 0xb0, ScaleGameObject
    f32 scaled_height;          // 0xb4, ScaleGameObject
    u8 pad2[0x178 - 0xb8];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    // points below (saga names).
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
    u32 flags1f8;     // 0x1f8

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
    };

    nuvec_s v200; // 0x200, Doors_Check: movement
    u8 pad20c[0x21c - 0x20c];
    f32 f21c;                          // 0x21c, AddGameObject: 2000000
    f32 water_height;                  // 0x220, AddGameObject: 2000000
    f32 f224;                          // 0x224, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x228, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
    u8 pad230[0x246 - 0x230];
    u16 movement_angle; // 0x246, MovingBackwards: facing compared with pad input
    u8 pad248[0x24a - 0x248];
    i16 supporting_platform_id; // 0x24a, UpdateLastSafePosition (saga name)
    char b24c;                  // 0x24c
    i8 ground_flags;            // 0x24d, AISysGetCharacterPathPos last argument
    u8 pad24e[0x24f - 0x24e];
    i8 ground_layer;     // 0x24f, 9 = in swamp (Condition_InSwamp)
    i8 b250;             // 0x250, AddGameObject: -1
    i8 surface;          // 0x251, SurfaceTypes index (Hub_CanStartMenu)
    u8 is_underwater;    // 0x252
    u8 intersects_water; // 0x253
    u8 b254;             // 0x254, Action_FollowDirection: drawn (fire only if set)
    u8 pad255[0x257 - 0x255];
    char b257; // 0x257
    u8 b258;   // 0x258, GameObjectDimensions
    u8 b259;   // 0x259, object index (bit in collide_mask)
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;
    u8 pad260[0x270 - 0x260];
    u64 mask270;   // 0x270, bit per object (RemoveGameObject)
    u64 area_mask; // 0x278, bit per AI trigger area
    u8 pad280[0x290 - 0x280];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u8 pad290[4];
            u8 *script294; // 0x294
            u8 pad298[0x360 - 0x298];
            GameObject_s *ai_owner; // 0x360 (process290 + 0xd0), AddGameObject
            u8 pad364[0x394 - 0x364];
            nuvec_s movement_destination;
            f32 movement_stopping_distance;
            u8 pad3a4[0x3b0 - 0x3a4];
            f32 mover_height;
            i16 s3b4; // 0x3b4, ResetPlayerAI: -1
            i16 s3b6; // 0x3b6, ResetPlayerAI: -1
            i16 s3b8; // 0x3b8, ResetPlayerAI: -1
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
    u8 pad7[0x3dc - 0x3d1];
    nuvec_s v3dc; // 0x3dc
    struct AIPATH_s *path;
    struct AIPATHCNX_s *path_connection;
    u8 path_direction;
    u8 pad3f1[0x3f6 - 0x3f1];
    u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
    u8 pad3f8[0x418 - 0x3f8];
    u32 path_target; // 0x418, ResetPlayerAI: 0
    u8 pad41c[0x424 - 0x41c];
    void *p424; // 0x424, ResetPlayerAI: NULL
    void *p428; // 0x428, ResetPlayerAI: NULL
    u8 pad42c[0x47c - 0x42c];
    nuvec_s *look_target; // 0x47c, AI look target (process290 + 0x1ec)

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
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

    u8 pad7a[0x488 - 0x484];
    f32 move_range;   // 0x488
    u32 capabilities; // 0x48c, Action_SetCapability
    u32 u490;         // 0x490, ResetPlayerAI: 0
    u8 pad494[0x870 - 0x494];
    SOCKPOSITION_s sock_position; // 0x870, ComplexSockPosition out
    nuvec_s contact_position;     // 0x8a8
    nuvec_s contact_normal;       // 0x8b4
    i8 contact_material[4];       // 0x8c0
    i32 contact_platform;         // 0x8c4, TerrainPlatId
    u8 pad8c8[0x94c - 0x8c8];
    // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
    nuvec_s external_force;
    // 0x958; the terrain origin in GameObjectOrigin, for one context
    nuvec_s launch_origin;
    u8 pad964[0x978 - 0x964];
    f32 jump_press_timer; // 0x978
    u8 pad97c[0x988 - 0x97c];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u8 pad8[0x998 - 0x990];
    f32 context_duration; // 0x998
    u8 pad9[0x9a4 - 0x99c];
    f32 jump_start_height;         // 0x9a4
    GameObject_s *force_target;    // 0x9a8
    BlowupTarget_s *blowup_target; // 0x9ac
    void *p9b0;                    // 0x9b0, Action_ThrowDetonator clears
    void *p9b4;                    // 0x9b4
    u8 pad9b8[0x9bc - 0x9b8];

    union {
        struct TECHNO_s *techno;       // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad9c0[0x9c5 - 0x9c0];
    char character_context_9c5;
    u8 pad9c6[0x9d0 - 0x9c6];
    i16 context_animation; // 0x9d0
    i16 s9d2;              // 0x9d2
    u8 pad10[0x9d7 - 0x9d4];
    u8 landing_followup;    // 0x9d7
    u8 b9d8;                // 0x9d8
    u8 context_phase;       // 0x9d9
    u8 big_jump_animation;  // 0x9da
    char character_context; // 0x9db
    u8 pad11[0x9dd - 0x9dc];
    u8 b9dd;                  // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                              // launch_origin
    char special_move;        // 0x9de, -1 = none
    u8 action_movement_state; // 0x9df
    u8 jump_sequence;         // 0x9e0
    u8 b9e1;                  // 0x9e1
    u8 pad9e2[0x9e4 - 0x9e2];

    union {
        u32 context_variant_flags; // 0x9e4

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
        };
    };

    f32 f9e8;  // 0x9e8
    char b9ec; // 0x9ec
    u8 b9ed_lo : 1;
    u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
    u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
    u8 b9ed_3 : 1;       // 0x9ed bit 3
    u8 : 4;
    u8 pad9ee[0x9f0 - 0x9ee];
    GameObject_s *pending_tag_target;     // 0x9f0
    SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
    char mini_anim_packet[0xb38 - 0x9f8]; // 0x9f8
    u64 carried_item_flags;               // 0xb38, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb48 - 0xb40];
    u64 ub48; // 0xb48, Condition_GotGun
    u8 padb50[0xb88 - 0xb50];
    struct SCOREMULTIPLIER_s *score_multiplier; // 0xb88
    u8 pad12c[0xb98 - 0xb8c];

    struct {
        f32 m[16];
    } locator_mtx[21]; // 0xb98

    u8 pad10d8[0x10fc - 0x10d8];
    nuvec_s last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
    u8 pad1108[0x1114 - 0x1108];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x112c - 0x1118];
    Unk_GameObject112c *p112c; // 0x112c
    u8 pad13[0x1144 - 0x1130];
    struct Unk_GameObject1144 *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
    i32 i1148;                        // 0x1148
    struct TORPEDOPACKET_s *torpedo;  // 0x114c
    GameObject_s *target1150;         // 0x1150, TargetGameObject: kept only as fallback
    u8 pad1154[0x1158 - 0x1154];
    GameObject_s *p1158;           // 0x1158
    GameObject_s *last_takeover;   // 0x115c, Action_TakeOver "last"
    GameObject_s *coupled_trailer; // 0x1160, Action_UncoupleVehicles
    i32 i1164;                     // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
    u8 pad1168[0x1190 - 0x1168];
    f32 jump_reentry_timer_1190;
    u8 pad1194[0x11b0 - 0x1194];
    i32 i11b0; // 0x11b0
    u8 pad11b4[0x11b8 - 0x11b4];
    void *airborne_collision_target; // 0x11b8
    i32 i11bc;                       // 0x11bc
    f32 ground_contact_grace_timer;  // 0x11c0
    f32 jump_reentry_timer;          // 0x11c4
    f32 airborne_input_timer;        // 0x11c8
    f32 f11cc;                       // 0x11cc
    f32 f11d0;                       // 0x11d0
    f32 communicate_blend;           // 0x11d4
    f32 weapon_scale;                // 0x11d8
    f32 weapon_scale_rate;           // 0x11dc
    u8 pad11e0[0x11e4 - 0x11e0];
    f32 delayed_turn_timer; // 0x11e4
    u8 pad11e8[0x11f0 - 0x11e8];
    f32 f11f0; // 0x11f0
    u8 pad11f4[0x1204 - 0x11f4];
    f32 quick_shoot_timer;  // 0x1204
    f32 f1208;              // 0x1208
    f32 f120c;              // 0x120c, PauseGame clears
    f32 jump_variant_timer; // 0x1210
    f32 jump_chain_timer;   // 0x1214
    u8 pad1218[0x1224 - 0x1218];
    f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
    f32 f1228;                       // 0x1228
    f32 fall_recovery_timer;         // 0x122c, UpdateLastSafePosition (saga name)
    u8 pad1230[0x1234 - 0x1230];
    f32 f1234;                // 0x1234, PauseGame sets the toggle hold time
    f32 f1238;                // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
    f32 fall_animation_timer; // 0x123c
    u8 pad1240[0x1244 - 0x1240];
    f32 fall_hover_height; // 0x1244, UpdateLastSafePosition (saga name)
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250; // 0x1250
    f32 f1254; // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
    u8 pad1258[0x1264 - 0x1258];
    f32 f1264; // 0x1264
    u8 pad1268[0x1270 - 0x1268];
    f32 f1270;        // 0x1270
    f32 f1274;        // 0x1274
    f32 powerup_time; // 0x1278, > 0 grants every Player_Has* power
    f32 f127c;        // 0x127c
    u8 pad14a[0x128c - 0x1280];
    nuvec_s reset_velocity;      // 0x128c, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;        // 0x1298
    GameObjectLight_s lights[2]; // 0x129c
    u8 pad14a2[0x12f8 - 0x12f4];
    u16 current_input_angle; // 0x12f8
    u8 pad12fa[0x12fc - 0x12fa];
    i16 s12fc; // 0x12fc
    u8 pad12fe[0x1300 - 0x12fe];
    i16 s1300; // 0x1300
    i16 s1302; // 0x1302
    u8 pad1304[0x130a - 0x1304];
    u16 looping_sfx; // 0x130a
    u32 flags130c;   // 0x130c
    u32 flags1310;   // 0x1310
    u8 pad14b[0x131c - 0x1314];
    u8 jump_variant_state; // 0x131c
    u8 weapon_scale_state; // 0x131d
    u8 pad131e[0x1321 - 0x131e];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
    u8 pad1323;
    u8 action_suppressed; // 0x1324
    u8 pad1325[0x132a - 0x1325];
    u8 slam_effect; // 0x132a
    u8 b132b;       // 0x132b
    u8 pad132c[0x1350 - 0x132c];
    f32 f1350;
    u8 pad1354[0x135c - 0x1354];
    f32 f135c; // 0x135c
    u8 pad1360[0x1364 - 0x1360];
    nuvec_s aim_target; // 0x1364, EngageBlowup
    u32 flags1370;
    u8 pad1374[0x137c - 0x1374];
    void *movement_spline; // 0x137c
    u8 pad1380[0x1383 - 0x1380];
    u8 movement_spline_finished; // 0x1383
    u8 pad14d[0x13b8 - 0x1384];
    GameObject_s *fire_target13b8; // 0x13b8, Action_FollowDirection
    GameObject_s *takeover_target; // 0x13bc
    u8 pad13c0[0x13c8 - 0x13c0];
    u64 mask13c8;               // 0x13c8, bit per object (RemoveGameObject)
    u64 mask13d0;               // 0x13d0, bit per object (RemoveGameObject)
    GameObject_s *alert_target; // 0x13d8, Action_SetSide clears
    f32 alert_target_timer;     // 0x13dc
    f32 current_speed_mul;      // 0x13e0
    u8 pad13e4[0x13ec - 0x13e4];
    f32 run_speed_override;  // 0x13ec, Action_SetRunSpeed (1e9 = none)
    f32 walk_speed_override; // 0x13f0
    u8 pad13f4[0x13fc - 0x13f4];
    f32 f13fc;               // 0x13fc
    f32 f1400;               // 0x1400, PauseGame clears
    f32 max_y_rot_seek;      // 0x1404
    u32 ignore_trigger_sets; // 0x1408, bit per trigger set 1..31

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 26;
            u32 portal_enabled : 1;     // 0x140c bit 26, PortalGameObject
            u32 portal_update_room : 1; // 0x140c bit 27, PortalGameObject
        };

        struct {
            u32 flags140c_lo : 24;
            u32 respawnable : 1;       // 0x140c bit 24
            u32 respawn_at_origin : 1; // 0x140c bit 25
        };

        struct {
            u32 : 21;
            u32 predictive_aim : 1; // 0x140c bit 21, EngageBlowup "predictive"
        };

        struct {
            u32 : 29;
            u32 catch_up_forbidden : 1; // 0x140c bit 29
        };

        struct {
            u32 : 30;
            u32 cannot_drop_in : 1; // 0x140c bit 30
        };

        struct {
            u32 : 8;
            u32 keep_weapon_out : 1; // 0x140c bit 8
        };

        struct {
            u32 : 13;
            u32 can_attack : 1; // 0x140c bit 13
        };
    };

    union {
        u32 flags1410; // 0x1410

        struct {
            u32 flags1410_lo : 15;
            u32 doomed_take_damage : 1; // 0x1410 bit 15
        };

        struct {
            u32 : 9;
            u32 dont_set_stopped : 1; // 0x1410 bit 9
        };

        struct {
            u32 : 28;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 : 25;
            u32 b1410_25 : 1; // 0x1410 bit 25, ResetPlayerAI clears it
        };

        struct {
            u32 : 8;
            u32 dont_move : 1; // 0x1410 bit 8
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 9;
            u32 invulnerable : 1; // 0x1410 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1414

        struct {
            u32 flags1414_lo : 25;
            u32 item_ignore_los : 1; // 0x1414 bit 25
        };

        struct {
            u32 : 15;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
        };

        struct {
            u32 : 13;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
        };

        struct {
            u32 : 10;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
        };

        struct {
            u32 : 27;
            u32 no_idle_speed : 1; // 0x1414 bit 27
        };

        struct {
            u32 : 8;
            u32 no_time_based_update : 1; // 0x1414 bit 8
        };

        struct {
            u32 : 4;
            u32 can_be_carried : 1; // 0x1414 bit 4
        };

        struct {
            u32 : 26;
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
        };

        struct {
            u32 : 16;
            u32 use_one_at_once : 1; // 0x1414 bit 16
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 flags1418_lo : 13;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
        };

        struct {
            u32 : 22;
            u32 whip_disabled : 1; // 0x1418 bit 22
        };

        struct {
            u32 : 8;
            u32 ignore_phobia : 1; // 0x1418 bit 8
        };

        struct {
            u32 : 7;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
        };

        struct {
            u32 : 10;
            u32 deflect_bolts : 1; // 0x1418 bit 10
        };

        struct {
            u32 : 3;
            u32 process_when_deactivated : 1; // 0x1418 bit 3
        };

        struct {
            u32 : 17;
            u32 woozy : 1; // 0x1418 bit 17
        };

        struct {
            u32 : 9;
            u32 can_be_targetted_by_cable : 1; // 0x1418 bit 9
        };
    };

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    };

    u32 u1428;               // 0x1428
    u32 invulnerable_except; // 0x142c, Action_SetInvulnerable hit-type mask
    u32 flags1430;           // 0x1430
    f32 big_jump_height;     // 0x1434
    u8 pad1438[0x143c - 0x1438];
    struct AILOCATOR_s *doomed_escape_locator; // 0x143c
    u8 pad16[0x1524 - 0x1440];
    f32 bottom1524;        // 0x1524, GetTopBot
    f32 top1528;           // 0x1528, GetTopBot
    f32 f152c;             // 0x152c, AddGameObject: 1
    f32 f1530;             // 0x1530
    f32 f1534;             // 0x1534
    f32 collision_y_scale; // 0x1538, GetTopBot
    f32 f153c;             // 0x153c, ResetAIOverrideCharacter: 0
    u8 pad1540[0x1544 - 0x1540];
    f32 f1544;           // 0x1544, ResetAIOverrideCharacter: 0
    f32 f1548;           // 0x1548, AddGameObject: 2000000
    f32 flicker_time;    // 0x154c
    f32 camera_distance; // 0x1550, GameObjectToCameraDistances
    u8 pad17b[0x155c - 0x1554];
    f32 hover_height_override; // 0x155c
    u8 pad1560[0x1568 - 0x1560];
    f32 anim_speed_mul; // 0x1568
    u8 pad156c[0x1570 - 0x156c];
    f32 fall_acceleration_timer; // 0x1570
    void *hat;                   // 0x1574, LoseHat clears it
    u8 pad1578[0x157c - 0x1578];
    CABLE_s *cable157c; // 0x157c
    u32 flags1580;      // 0x1580, 4 = can shoot off screen
    u32 u1584;          // 0x1584, AddGameObject: 1
    u8 pad18[0x159c - 0x1588];
    i16 terrain_contact_mask; // 0x159c
    u8 pad159e[0x15b0 - 0x159e];
    i16 character_id; // 0x15b0
    u8 pad15b2[0x15b6 - 0x15b2];
    i16 room;  // 0x15b6, PortalGameObject
    i16 s15b8; // 0x15b8, platform id compared with LevSafePlatID
    u8 pad15ba[0x15bc - 0x15ba];
    i16 platform_id; // 0x15bc, -1 = none (PlatOnOff index)
    u8 pad15be[0x15bf - 0x15be];
    u8 dont_draw_frames; // 0x15bf
    u8 contact_count;    // 0x15c0
    u8 b15c1;            // 0x15c1, GameObjectDimensions
    u8 b15c2;            // 0x15c2, AddGameObject: 2
    u8 pad15c3[0x15c6 - 0x15c3];
    u8 hitpoints;  // 0x15c6, max
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x15c9 - 0x15c8];
    u8 attack_override; // 0x15c9, Action_AttackOpponent
    u8 b15ca;           // 0x15ca, ResetPlayerAI: 0
    u8 b15cb;           // 0x15cb
    u8 b15cc;           // 0x15cc
    u8 pad15cd[0x15ce - 0x15cd];
    i16 safe_platform_id; // 0x15ce, SetToLastSafePos: -1 = none
    u32 u15d0;            // 0x15d0
    f32 f15d4;            // 0x15d4
    u8 pad15d8[0x15e8 - 0x15d8];
    GameObject_s *opponent;      // 0x15e8, Action_SetOpponent
    GameObject_s *last_attacker; // 0x15ec, Condition_BeenHitBy
    u8 pad15f0[0x1608 - 0x15f0];
    nuvec_s saved_position; // 0x1608
    u8 pad1614[0x1618 - 0x1614];
    struct GIZFORCE_s *gizforce_target; // 0x1618
    struct GIZDIG_s *dig;               // 0x161c
    u8 pad19[0x1628 - 0x1620];
    struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
    i16 s162c;                                 // 0x162c
    u8 pad20[0x1640 - 0x162e];
    i16 jump_animation; // 0x1640
    i16 land_animation; // 0x1642
    u8 pad1644[0x1648 - 0x1644];
};

struct WORLDINFO_s {
    u8 pad0[0x138 - 0x0];
    struct APIDEBRISSYS_s *debris_sys; // 0x138
    u8 pad13c[0x2ad0 - 0x13c];
    struct LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2ad0
    u8 pad2ad4[0x4750 - 0x2ad4];
    void *ai_path_cnx_helper_sys;
    u8 pad4754[0x51b8 - 0x4754];
    i32 gizmo_blowup_count;
    u8 pad51bc[0x51c0 - 0x51bc];
    struct GIZMOBLOWUP_s *gizmo_blowups;
    u8 pad51c4[0x5330 - 0x51c4];
};

struct Unk40f480Obj {
    u8 gap0[0x80 - 0x0];
    char pos[12];
    u8 gap8c[0xb7c - 0x8c];
    u32 *mask;
};

struct TIMER_s {
    union {
        struct {
            f32 time_elapsed;
            f32 last_time_elapsed;
            f32 time_elapsed_mod_seconds;
        };

        nuvec_s elapsed_components;
    };

    i32 update_count;
};

struct Obj0040e910 {
    u8 pad0[0xb74 - 0x0];
    i32 fb8c;
    u8 padb78[0xb7c - 0xb78];
    void *fb94;
};

void *memset(void *, int, unsigned int);

// from lb1 legogame/unk_0040d270.cpp
void FUN_0040e910(GameObject_s *o_) {
    Obj0040e910 *o = (Obj0040e910 *)o_;
    if (o->fb8c != 0) {
        memset(o->fb94, 0, 0x630);
    }
}

struct BATARANGTARGET_s { // size 0x14
    void *object;         // 0x00
    u8 type;              // 0x04
    u8 lost;              // 0x05
    u8 pad6[2];
    nuvec_s fallback; // 0x08
};

struct BATARANG_s {              // size 0x11c
    BATARANGTARGET_s targets[5]; // 0x00
    nuvec_s position;            // 0x64
    nuvec_s velocity;            // 0x70
    u8 count;                    // 0x7c
    u8 active;                   // 0x7d
    u8 current;                  // 0x7e
    u8 pad7f;
    f32 flight_time;      // 0x80
    GameObject_s *owner;  // 0x84
    nuvec_s aim;          // 0x88
    nuvec_s aim_trail[8]; // 0x94
    nuvec_s aim_velocity; // 0xf4
    nuvec_s normal;       // 0x100
    i16 object;           // 0x10c
    i8 bounces;           // 0x10e
    u8 flags;             // 0x10f
    f32 bounce_timer;     // 0x110
    i32 ribbon;           // 0x114
    i32 aim_trail_count;  // 0x118
};

struct LEVEL_OBJECT_RUNTIME_s { // size 0x10
    i32 special[3];             // 0x00
    i16 platform_id;            // 0x0c
    u8 active;                  // 0x0e
    u8 pad0f;
};

struct Obj0040eb40 {
    u8 pad0[0x54];
    struct CHARACTERDATA *data; // 0x54
    u8 pad58[0x980 - 0x58];
    f32 context_timer; // 0x980
    u8 pad984[0x9ba - 0x984];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c1 - 0x9bc];
    u8 landing_followup; // 0x9c1
    u8 pad9c2;
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u32 context_variant_flags; // 0x9cc
    u8 pad9d0[0x10d8 - 0x9d0];
    nuvec_s camera_screen_position; // 0x10d8
    u8 pad10e4[0x1130 - 0x10e4];
    BATARANG_s *batarang; // 0x1130
    u8 pad1134[0x150c - 0x1134];
    i16 character_id; // 0x150c
};

struct Character0040eb40 {
    u8 pad0[0xf0];
    u32 abilities; // 0xf0
};

struct CHARACTERDATA {
    u8 pad0[0x24];
    Character0040eb40 *game_character; // 0x24
};

extern WORLDINFO_s *WORLD;
void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);

static inline i32 SelectObject(i32 character_id) {
    if (character_id == ID_DEFAULTCHARACTER_B) {
        return 0x36;
    }
    return 0x35;
}

// from lb1 batman/unk_0040d270.cpp
i32 Unk_0040eb40(GameObject_s *object) {
    Obj0040eb40 *obj = (Obj0040eb40 *)object;
    if (!(obj->data->game_character->abilities & 0x20000000)) {
        return 0;
    }
    obj->batarang->object = SelectObject(obj->character_id);
    if (WORLD->lev_objs[obj->batarang->object].active) {
        if (obj->character_context == 0x46 || obj->character_context == 0x6b || obj->character_context == 0x6c ||
            obj->character_context == 0x6e || obj->character_context == 0x44 || obj->character_context == 0x6f) {
            if (obj->character_context == 0x6e || obj->character_context == 0x44) {
                obj->character_context = 0x6e;
            } else {
                obj->character_context = 0x6b;
            }
        } else {
            obj->character_context = 0x4d;
        }
        if (obj->character_context != 0x6e && obj->character_context != 0x6f) {
            obj->context_animation = 0x90;
        }
        obj->context_timer = 0.0f;
        obj->context_variant_flags |= 0x40000;
        obj->context_phase = 0;
        obj->landing_followup = 0;
        obj->batarang->owner = object;
        obj->batarang->count = 0;
        obj->batarang->aim.x = obj->camera_screen_position.x;
        obj->batarang->aim.y = obj->camera_screen_position.y;
        obj->batarang->aim.z = 1.0f;
        obj->batarang->aim_velocity.x = obj->batarang->aim_velocity.y = obj->batarang->aim_velocity.z = 0.0f;
        obj->batarang->aim_trail_count = 0;
        memset(obj->batarang->aim_trail, 0, sizeof(obj->batarang->aim_trail));
        KeepPointOnScreen(&obj->batarang->aim, &obj->batarang->aim_velocity);
        return 1;
    }
    return 0;
}

struct GIZMOBLOWUP_s { // size 0x128
    u8 pad0[0x58];
    nuvec_s mid_position; // 0x58
    u8 pad64[0xa0 - 0x64];

    union {
        u32 flags; // 0xa0
        u8 output_flags;
    };

    u32 draw_flags; // 0xa4
    u8 pada8[0x10e - 0xa8];
    i16 platform_id; // 0x10e
    u8 pad110[0x128 - 0x110];
};

extern struct TIMER_s g_unk00a90ca8;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);

// from lb1 batman/unk_0040d270.cpp
void Unk_0040e940(WORLDINFO_s *sys, Unk40f480Obj *obj) {
    f32 best = 1e9f;
    GIZMOBLOWUP_s *bestEnt = 0;
    i32 bestIdx = -1;
    u32 *mask = obj->mask;
    if (mask != 0) {
        GIZMOBLOWUP_s *e = sys->gizmo_blowups;
        if (e != 0) {
            for (i32 i = 0; i < sys->gizmo_blowup_count; i++, e++) {
                u32 fl = e->flags;
                if (!(fl & 1) && (fl & 0x800000) && (fl & 0x4000)) {
                    if ((fl & 0x8000) && (e->draw_flags & 1)) {
                        u32 u = obj->mask[i + 0x10];
                        f32 v = (f32)u;
                        if (v < best) {
                            best = v;
                            bestEnt = e;
                            bestIdx = i;
                        }
                    }
                } else {
                    mask[i >> 5] &= ~(1 << (i & 0x1f));
                }
            }
            if (bestEnt != 0) {
                nuvec_s tmp;

                mask[bestIdx + 0x10] = g_unk00a90ca8.update_count;
                mask[bestIdx >> 5] &= ~(1 << (bestIdx & 0x1f));
                NuVecSub(&tmp, &bestEnt->mid_position, (nuvec_s *)obj->pos);
                if (!NewRayCastScaleYMask((nuvec_s *)obj->pos, &tmp, 0.0f, 1.0f, 0, 0) ||
                    (bestEnt->platform_id != -1 && TerrainPlatId() == bestEnt->platform_id)) {
                    mask[bestIdx >> 5] |= 1 << (bestIdx & 0x1f);
                }
            }
        }
    }
}

struct Unk40f480Sys {
    u8 gap0[0x51b8 - 0x0];
    i32 count;
    u8 pad51bc[0x51c0 - 0x51bc];
    char *ents;
};

extern struct TIMER_s g_unk00a96060;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern i32 g_unk0096048c;
struct TeleportNodeView;
i32 FUN_0044c150(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

enum { AIJUMP_NONE, AIJUMP_APPROACH, AIJUMP_BACK_UP, AIJUMP_RUN_UP, AIJUMP_TAKE_OFF, AIJUMP_JUMP };
struct BugPitCyl;
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
extern f32 ai_moveradius;
extern f32 jump_stuck_time;

struct nuhspecial_s {
    u8 pad0[0xc - 0x0];
};

int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

struct Flags00411d90 { // GameObject +0x140c
    u32 low : 14;
    u32 jump_pending : 1;
    u32 high : 17;
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;
struct UnkAIResetView;
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c);
extern u32 g_unk00933128;

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004107d0(void *self, void *p2, void *p3) {
    Packet00411d90 *packet = (Packet00411d90 *)self;
    i32 index;
    char *owner;
    u32 flags;
    i32 destination_index = 0;
    PathNode00411d90 *source = 0;
    PathNode00411d90 *destination = 0;
    nuvec_s offset;
    Connection00411d90 *connection;
    f32 distance;
    f32 radius;
    i32 ready = 0;
    f32 jump_distance;
    char *other;

    owner = UAT(p2, 0, char *);
    flags = packet->connection->traversal_flags[packet->direction] & packet->capabilities;
    if (packet->path_flags & 1) {
        source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        destination_index = packet->connection->node_indices[packet->direction == 0];
        destination = &packet->path->nodes[destination_index];
        if ((flags & 0x1000000) == 0 && UAT(owner, 0x9c5, i8) != g_unk0096048c) {
            distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x5c), &destination->position, &offset);
            if (!(distance < destination->radius_squared)) {
                if ((packet->connection->traversal_flags[packet->direction] & 0x200) == 0 &&
                    packet->inside_path_node != destination_index &&
                    (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                    if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                        return 1;
                    }
                    packet->path_connection_state = AIJUMP_APPROACH;
                } else if (packet->path_connection_state == AIJUMP_NONE) {
                    distance = packet->path_distance * packet->connection->horizontal_distance;
                    packet->path_connection_state = AIJUMP_APPROACH;
                    if (packet->direction != 0) {
                        if (distance < source->radius) {
                            packet->path_connection_state = AIJUMP_NONE;
                        }
                    } else if (distance > packet->connection->horizontal_distance - destination->radius) {
                        packet->path_connection_state = AIJUMP_NONE;
                    }
                }
            } else {
                packet->path_connection_state = AIJUMP_NONE;
            }
        } else {
            if (UAT(owner, 0x9c5, i8) == g_unk0096048c) {
                nuvec_s pos;
                pos.x = UAT(owner, 0x5c, f32);
                pos.y = UAT(owner, 0x950, f32);
                pos.z = UAT(owner, 0x64, f32);
                if (BugPitPosInCylinder(&pos, (BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            if (packet->path_connection_state == AIJUMP_NONE) {
                packet->path_connection_state = AIJUMP_APPROACH;
            }
        }
    } else {
        packet->path_connection_state = AIJUMP_NONE;
    }
    if (packet->path_connection_state != AIJUMP_NONE) {
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &source->position, &offset);
        distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x5c), &packet->movement_destination, &offset);
        if (p3 != 0 && (distance < ai_moveradius * ai_moveradius || UAT(owner, 0x1d8, f32) > jump_stuck_time || (flags & 0x1000000) != 0 ||
                        UAT(owner, 0x9c5, i8) == g_unk0096048c || UAT(owner, 0x9c5, i8) == 0x44)) {
            ready = 1;
            packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
        }
        packet->movement_stopping_distance = 0.0f;
        if (flags & 4) {
            jump_distance = BatmanJumpDistance[2];
        } else if (flags & 2) {
            jump_distance = BatmanJumpDistance[1];
        } else if (flags & 0x20) {
            jump_distance = BatmanJumpDistance[1];
        } else {
            jump_distance = BatmanJumpDistance[0];
        }
        if (packet->connection->traversal_flags[packet->direction] & 0x800) {
            packet->flags |= 0x800000;
            packet->path_connection_state = AIJUMP_APPROACH;
        }
        switch (packet->path_connection_state) {
            case AIJUMP_APPROACH:
                if (ready != 0) {
                    u32 traversal = packet->connection->traversal_flags[packet->direction];
                    if ((traversal & 0x200) == 0 && packet->inside_path_node != destination_index &&
                        (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                        if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                            return 1;
                        }
                    } else if ((traversal & 0x800) == 0) {
                        if ((traversal & 0x400) != 0 || ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
                            NuSpecialCompare((nuhspecial_s *)source->special_handle, (nuhspecial_s *)destination->special_handle) != 0) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                        } else {
                            packet->path_connection_state = AIJUMP_BACK_UP;
                        }
                    }
                }
                break;
            case AIJUMP_BACK_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x400) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist((nuvec_s *)((char *)p2 + 0x5c), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius > jump_distance) {
                        packet->path_connection_state = AIJUMP_RUN_UP;
                        if ((destination->runtime_flags & 2) == 0) {
                            UAT(owner, 0x1350, f32) = distance;
                        } else {
                            UAT(owner, 0x1350, f32) = 0.0f;
                        }
                    }
                }
                break;
            case AIJUMP_RUN_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x400) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist((nuvec_s *)((char *)p2 + 0x5c), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius < jump_distance) {
                        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0) {
                            UAT(owner, 0x1350, f32) = 0.0f;
                        }
                        if (distance > UAT(owner, 0x1350, f32)) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                            UAT(owner, 0x1350, f32) = 0.0f;
                        } else {
                            UAT(owner, 0x1350, f32) = distance;
                        }
                    }
                }
                break;
            case AIJUMP_TAKE_OFF:
                if (packet->connection->traversal_flags[packet->direction] & 0x26) {
                    if (UAT(owner, 0x1190, f32) <= 0.0f) {
                        packet->path_connection_state = AIJUMP_JUMP;
                        UAT(owner, 0x1370, Flags00411d90).jump_pending = 1;
                    }
                    break;
                }
                packet->path_connection_state = AIJUMP_JUMP;
                UAT(owner, 0x1370, Flags00411d90).jump_pending = 0;
            case AIJUMP_JUMP:
                if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                    return 1;
                }
                connection = packet->connection;
                if ((connection->traversal_flags[packet->direction] & 0x200) == 0) {
                    other = (char *)Obj;
                    for (index = 0; index < HIGHGAMEOBJECT; ++index, other += 0x15b0) {
                        if ((UAT(other, 0x1fc, u32) & 1) == 0 || other == owner || (UAT(other, 0x1fc, u32) & 0x1000) == 0 ||
                            UAT(other, 0x257, u8) != 0) {
                            continue;
                        }
                        if (other != (char *)player && UAT(other, 0x3ec, Connection00411d90 *) == connection &&
                            UAT(other, 0x418, void *) == 0 && UAT(other, 0x3c9, u8) < packet->path_connection_state) {
                            continue;
                        }
                        if (UAT(owner, 0x17c, f32) > destination->position.y + 0.5 * ai_moveradius) {
                            if (UAT(other, 0x17c, f32) > destination->position.y + 0.5 * ai_moveradius) {
                                continue;
                            }
                        } else if (destination->position.y - 0.5 * ai_moveradius > UAT(owner, 0x17c, f32) &&
                                   destination->position.y - 0.5 * ai_moveradius > UAT(other, 0x17c, f32)) {
                            continue;
                        }
                        radius = UAT(other, 0x3b0, f32) + UAT(other, 0x3b0, f32) + packet->mover_height;
                        offset.x = UAT(other, 0x5c, f32) - destination->position.x;
                        if (!(offset.x < radius && offset.x > -radius)) {
                            continue;
                        }
                        offset.z = UAT(other, 0x64, f32) - destination->position.z;
                        if (!(offset.z < radius && offset.x > -radius) || !(UAT(other, 0x188, f32) >= destination->position.y) ||
                            !(UAT(other, 0x17c, f32) <= destination->position.y + UAT(owner, 0xb4, f32))) {
                            continue;
                        }
                        distance = offset.x * offset.x + offset.z * offset.z;
                        if (!(distance < radius * radius)) {
                            continue;
                        }
                        packet->path_connection_state = AIJUMP_APPROACH;
                        UAT(p2, 0x25e, u16) |= 0x2000;
                        return 1;
                    }
                }
                UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 1);
                UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
                break;
        }
        UAT(p2, 0x25e, u16) |= 0x2000;
        return 1;
    }
    return 0;
}

struct Owner00412f80 {
    u8 pad0[0x418 - 0x0];
    char *node;
    u8 pad41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 pad964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct UnkAIResetView;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
extern "C" u32 GAMEPAD_SPECIAL;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

f32 Unk_InlineUser_004102e0(f32 f) {
    return NuFabs(f);
}

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004111c0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(owner, 0x1534, f32) <= 0.0f) {
        PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
        if (UAT(owner, 0x9c5, u8) == 0xf) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, 0, 2);
            object->flags |= 0x2000;
            return 1;
        }
        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination = packet->path->nodes[packet->connection->node_indices[packet->direction]].position;
        packet->movement_stopping_distance = 0.0f;
        UAT(UAT(owner, 0x1114, char *), 4, u32) |= GAMEPAD_SPECIAL;
        UAT(UAT(owner, 0x1114, char *), 8, u32) |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse((GameObject_s *)owner, 0, 3, 1, 0.0f);
        object->flags |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = UAT(object, 0x5c, nuvec_s);
        packet->movement_stopping_distance = 0.0f;
        object->flags |= 0x2000;
        return 1;
    }
}

extern "C" {}
