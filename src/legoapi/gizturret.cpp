// legoapi/gizturret.cpp: ported from saga-pc.
#include <stdio.h>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "legoapi/gizmos/traps/gizturrets.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct TURRET_ANIM_DATA { // size 0x4
    u8 flags;                     // 0x0
    u8 role;                      // 0x1
    i16 platform_id;              // 0x2
} TURRET_ANIM_DATA;

typedef struct {      // size 0x70
    u32 enabled[2];   // 0x00
    u32 visible[2];   // 0x08
    u32 reward[2];    // 0x10
    u32 fired[2];     // 0x18
    u32 stopped[2];   // 0x20
    u32 completed[2]; // 0x28
    u8 timers[64];    // 0x30
} TURRET_PROGRESS;

extern "C" {
    void GizTurrets_ClearProgress(void *owner, void *progress_ptr) {
        TURRET_PROGRESS *progress = (TURRET_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->reward, 0, sizeof(progress->reward));
        memset(progress->fired, 0, sizeof(progress->fired));
        memset(progress->stopped, 0, sizeof(progress->stopped));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->timers, 255, sizeof(progress->timers));
    }

    GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name) {
        GIZTURRET_s *turret = NULL;
        if (system != NULL && name != NULL) {
            turret = system->turrets;
            for (i32 i = 0; i < system->count; ++i, ++turret) {
                if (NuStrICmp(turret->name, name) == 0) {
                    return turret;
                }
            }
        }
        return turret;
    }

    void GizTurrets_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        TURRET_PROGRESS *progress = (TURRET_PROGRESS *)progress_ptr;
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)data;
        GIZTURRET_s *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->reward, 0, sizeof(progress->reward));
        memset(progress->fired, 0, sizeof(progress->fired));
        memset(progress->stopped, 0, sizeof(progress->stopped));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->timers, 255, sizeof(progress->timers));

        record = system->turrets;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (!record->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!record->active) {
                progress->enabled[word] &= ~bit;
            }
            if (record->aim_locked) {
                progress->reward[word] |= bit;
            }
            if (record->aim_at_fixed_angles) {
                progress->fired[word] |= bit;
            }
            if (record->update_disabled) {
                progress->stopped[word] |= bit;
            }
            if (record->reward_released) {
                progress->completed[word] |= bit;
            }
            progress->timers[index] = record->state;
        }
    }

    struct Unklb1x_661_d60Obj {
        Unklb1x_661_d60Obj *next;
        char pad4[0x20];
        char *data;
    };

    extern "C" i32 FUN_005a0050(void);
    void GameCam_Judder(void *camera, f32 amount, i32 axis, nuvec_s *source);

    struct Unklb1x_661_d60Set {
        char pad0[0x24];
        Unklb1x_661_d60Obj *objects;
    };
    struct GAMEANIMSET_s;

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
        u8 pad0[0x50];
        f32 tiptoe_speed; // 0x50
        f32 walk_speed;   // 0x54
        f32 run_speed;    // 0x58
        u8 pad5c[0x68 - 0x5c];
        f32 jump_speed; // 0x68
        u8 pad6c[0xf0 - 0x6c];
        u32 flags13c; // 0xf0, ability bits (Condition_HasAbility)
        u8 padf4[0xf8 - 0xf4];
        u32 flags144; // 0xf8
        u32 flags148; // 0xfc
        u32 flags14c; // 0x100
        u8 pad104[0x199 - 0x104];
        i8 hat_locator2; // 0x199, LoseHat fallback locator
        i8 hat_locator;  // 0x19a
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

    // FaceOpponent: aim point at +0x58.
    struct BlowupTarget_s {
        u8 pad0[0x58];
        nuvec_s mid_position; // 0x58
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
    struct AILOCATOR_s;

    struct GameObject_s {
        GameObject_s *objptr;       // 0x00, AddGameObject: itself
        struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290
        char anim_packet[0x39 - 8]; // 0x8
        u8 pad39[0x42 - 0x39];
        i16 requested_anim; // 0x42, anim packet: animation to play
        u8 pad44[0x50 - 0x44];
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
        u8 pad2[0x178 - 0xb8];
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
        u8 pad1d8[0x1dc - 0x1d8];
        f32 radius; // 0x1dc, PartyMemberInWay: sphere radius - 0.125
        f32 height; // 0x1e0, GameObjectDimensions
        u8 pad1e4[0x1e8 - 0x1e4];
        unsigned __int64 collide_mask; // 0x1e8, CollidingWithObject: what I am
        unsigned __int64 collide_with; // 0x1f0, CollidingWithObject: what I touch
        u32 flags1f8;                  // 0x1f8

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

        nuvec_s v200; // 0x200
        u8 pad20c[0x21c - 0x20c];
        f32 f21c;                          // 0x21c, AddGameObject: 2000000
        f32 f220;                          // 0x220, AddGameObject: 2000000
        f32 f224;                          // 0x224, AddGameObject: 2000000
        f32 velocity_magnitude;            // 0x228, APIObjectVelocities
        f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
        f32 view_distance;                 // 0x230
        f32 hear_distance;                 // 0x234
        f32 max_view_height;               // 0x238
        f32 min_view_height;               // 0x23c
        u8 pad240[0x244 - 0x240];
        u16 pitch_angle; // 0x244
        u16 u246;        // 0x246, MovingBackwards: facing compared with pad input
        u8 pad248[0x24a - 0x248];
        i16 supporting_platform_id; // 0x24a, UpdateLastSafePosition (saga name)
        char b24c;                  // 0x24c
        i8 b24d;                    // 0x24d, AISysGetCharacterPathPos last argument
        u8 b24e;                    // 0x24e
        i8 b24f;                    // 0x24f, 9 = in swamp (Condition_InSwamp)
        i8 b250;                    // 0x250, AddGameObject: -1
        i8 surface;                 // 0x251, TerSurface index (Hub_CanStartMenu)
        u8 pad4[0x254 - 0x252];
        u8 b254; // 0x254, Action_FollowDirection: drawn (fire only if set)
        u8 pad255[0x257 - 0x255];
        char b257; // 0x257
        u8 b258;   // 0x258, GameObjectDimensions
        u8 b259;   // 0x259, object index (bit in collide_mask)
        u8 pad5b[0x270 - 0x25a];
        unsigned __int64 mask270;   // 0x270, bit per object (RemoveGameObject)
        unsigned __int64 area_mask; // 0x278, bit per AI trigger area
        u8 pad280[0x290 - 0x280];

        union {
            u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

            struct {
                u8 pad290[0x360 - 0x290];
                GameObject_s *ai_owner; // 0x360 (process290 + 0xd0), AddGameObject
                u8 pad364[0x3b4 - 0x364];
                i16 s3b4; // 0x3b4, ResetPlayerAI: -1
                i16 s3b6; // 0x3b6, ResetPlayerAI: -1
                i16 s3b8; // 0x3b8, ResetPlayerAI: -1
            };
        };

        u8 b3c8; // 0x3c8
        u8 pad6[0x3cc - 0x3c9];
        u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
        u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
        u8 b3ce;               // 0x3ce
        u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
        u8 control_rotational; // 0x3d0, Action_SetControlSystem
        u8 pad3d1[0x3e8 - 0x3d1];
        struct AIPATH_s *path;               // 0x3e8
        struct AIPATHCNX_s *path_connection; // 0x3ec
        u8 path_direction;                   // 0x3f0
        u8 pad3f1[0x3f6 - 0x3f1];
        u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        u8 pad3f8[0x418 - 0x3f8];
        u32 u418; // 0x418, ResetPlayerAI: 0
        u8 pad41c[0x420 - 0x41c];
        f32 antinode_timer; // 0x420
        void *p424;         // 0x424, ResetPlayerAI: NULL
        void *p428;         // 0x428, ResetPlayerAI: NULL
        u8 pad42c[0x47c - 0x42c];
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

        u8 pad7a[0x488 - 0x484];
        f32 move_range;   // 0x488
        u32 capabilities; // 0x48c, Action_SetCapability
        u32 u490;         // 0x490, ResetPlayerAI: 0
        u8 pad494[0x870 - 0x494];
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
        u8 pad8c4[0x950 - 0x8c4];
        f32 f950; // 0x950, GameObjectOrigin: terrain origin y for one context
        u8 pad954[0x958 - 0x954];
        nuvec_s v958;          // 0x958, GameObjectOrigin: terrain origin for one context
        nuvec_s v964;          // 0x964
        nuvec_s attach_offset; // 0x970
        f32 f988;              // 0x97c
        f32 f98c;              // 0x980
        u8 pad8[0x988 - 0x984];
        f32 f998; // 0x988
        u8 pad9[0x994 - 0x98c];
        GameObject_s *force_target;    // 0x994
        BlowupTarget_s *blowup_target; // 0x998
        void *p9b0;                    // 0x99c, Action_ThrowDetonator clears
        void *p9b4;                    // 0x9a0
        u8 pad_9a4[0x9a8 - 0x9a4];
        struct TECHNO_s *techno; // 0x9a8
        u8 pad9ac[0x9b6 - 0x9ac];
        u16 start_angle; // 0x9b6
        u8 pad9b8[0x9ba - 0x9b8];
        i16 s9d0; // 0x9ba
        i16 s9d2; // 0x9bc
        u8 b9d4;  // 0x9be
        u8 pad9bf[0x9c2 - 0x9bf];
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
        };

        f32 f9e8;  // 0x9d0
        char b9ec; // 0x9d4
        u8 b9ed_lo : 1;
        u8 tag_disabled : 1; // 0x9d5 bit 1, Action_SetTaggable
        u8 b9ed_hi : 6;
        u8 pad9ee[0x9dc - 0x9d6];
        u8 sock_angles[4]; // 0x9dc, ComplexSockAngles out
        u8 pad12[0xb20 - 0x9e0];
        unsigned __int64 carried_item_flags; // 0xb20, PlayerItems_GetAllCarriedItemFlags
        u8 pad12b[0xb30 - 0xb28];
        unsigned __int64 ub48; // 0xb30, Condition_GotGun
        u8 padb50[0xb6c - 0xb38];
        f32 picked_up_weapon_timer;                 // 0xb6c, Condition_OpponentJustPickedUpWeapon
        struct SCOREMULTIPLIER_s *score_multiplier; // 0xb70
        u8 pad12c[0xb80 - 0xb74];

        struct {
            f32 m[16];
        } locator_mtx[21]; // 0xb80

        u8 pad10c0[0x10d8 - 0x10c0];
        nuvec_s camera_screen_position;    // 0x10d8
        nuvec_s last_safe_camera_position; // 0x10e4, UpdateLastSafePosition
        u8 pad1108[0x1114 - 0x10f0];
        Unk_GameObject112c *p112c; // 0x1114
        u8 pad13[0x1128 - 0x1118];
        void *deflecting_part;            // 0x1128, Condition_PlayerDeflectingPart
        struct Unk_GameObject1144 *p1144; // 0x112c, byte 0x14 bit 2: Player_HasDeflectBolts
        u8 pad1148[0x1134 - 0x1130];
        struct TORPEDOPACKET_s *torpedo; // 0x1134
        GameObject_s *target1150;        // 0x1138, TargetGameObject: kept only as fallback
        u8 pad1154[0x1140 - 0x113c];
        GameObject_s *p1158;           // 0x1140
        GameObject_s *last_takeover;   // 0x1144, Action_TakeOver "last"
        GameObject_s *coupled_trailer; // 0x1148, Action_UncoupleVehicles
        i32 i1164;                     // 0x114c, TargetGameObject: 1 or 2 = skip coupled vehicles
        u8 pad13b[0x117c - 0x1150];
        i32 i11b0; // 0x117c
        u8 plb1x_ad1_1b4[0x1188 - 0x1180];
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
        u8 pad11b4[0x11c0 - 0x11b4];
        f32 f1204; // 0x11c0
        f32 f1208; // 0x11c4
        f32 f120c; // 0x11c8, PauseGame clears
        u8 pad1210[0x11e0 - 0x11cc];
        f32 terrain_origin_floor_offset; // 0x11e0, GameObjectOrigin (saga name)
        u8 pad11e4[0x11e8 - 0x11e4];
        f32 f1228;               // 0x11e8
        f32 fall_recovery_timer; // 0x11ec, UpdateLastSafePosition (saga name)
        u8 pad1230[0x11f4 - 0x11f0];
        f32 f1234; // 0x11f4, PauseGame sets the toggle hold time
        f32 f1238; // 0x11f8, UpdateLastSafePosition: camera copy needs <= 0
        f32 f123c; // 0x11fc
        u8 pad1240[0x1204 - 0x1200];
        f32 fall_hover_height; // 0x1204, UpdateLastSafePosition (saga name)
        u8 pad1248[0x1214 - 0x1208];
        f32 f1250; // 0x1214
        f32 f1254; // 0x1218, Action_SetCurrentSpeed sets 1 for RUN
        u8 plb1x_ad1_258[0x1228 - 0x121c];
        f32 f1264; // 0x1228
        u8 pad122c[0x1234 - 0x122c];
        f32 f1270; // 0x1234
        f32 f1274; // 0x1238
        f32 f1278; // 0x123c, > 0 grants every Player_Has* power
        f32 f127c; // 0x1240
        u8 pad1244[0x1258 - 0x1244];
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
        u32 flags130c;            // 0x1288
        u32 flags1310;            // 0x128c
        u8 pad14b[0x1298 - 0x1290];
        u8 b131c;              // 0x1298
        u8 weapon_scale_state; // 0x1299
        u8 pad131e[0x129d - 0x129a];
        u8 shield_hitpoints; // 0x129d
        u8 shield_state;     // 0x129e, ResetAIOverrideCharacter: 4
        u8 pad1323[0x12a7 - 0x129f];
        u8 b132b; // 0x12a7
        u8 pad14c[0x12c4 - 0x12a8];
        f32 f135c; // 0x12c4
        u8 pad1360[0x12cc - 0x12c8];
        nuvec_s aim_target; // 0x12cc, EngageBlowup
        u8 pad1370[0x12e4 - 0x12d8];
        void *movement_spline; // 0x12e4
        u8 pad1380[0x12eb - 0x12e8];
        u8 movement_spline_finished; // 0x12eb
        u8 pad14d[0x1320 - 0x12ec];
        GameObject_s *fire_target13b8; // 0x1320, Action_FollowDirection
        GameObject_s *takeover_target; // 0x1324
        u8 pad1328[0x132c - 0x1328];
        nuvec_s *context_target_position; // 0x132c
        unsigned __int64 mask13c8;        // 0x1330, bit per object (RemoveGameObject)
        unsigned __int64 mask13d0;        // 0x1338, bit per object (RemoveGameObject)
        GameObject_s *alert_target;       // 0x1340, Action_SetSide clears
        f32 alert_target_timer;           // 0x1344
        f32 current_speed_mul;            // 0x1348
        f32 f13e4;                        // 0x134c
        u8 pad1350[0x1354 - 0x1350];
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
                u32 : 4;
                u32 whip_disabled : 1; // 0x137c bit 20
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
        u8 pad13a4[0x13c8 - 0x13a4];
        nuvec_s facing_direction; // 0x13c8
        u8 pad13d4[0x1488 - 0x13d4];
        f32 bottom1524;        // 0x1488, GetTopBot
        f32 top1528;           // 0x148c, GetTopBot
        f32 f152c;             // 0x1490, AddGameObject: 1
        f32 f1530;             // 0x1494
        f32 f1534;             // 0x1498
        f32 collision_y_scale; // 0x149c, GetTopBot
        f32 f153c;             // 0x14a0, ResetAIOverrideCharacter: 0
        u8 pad1540[0x14a8 - 0x14a4];
        f32 f1544;           // 0x14a8, ResetAIOverrideCharacter: 0
        f32 f1548;           // 0x14ac, AddGameObject: 2000000
        f32 flicker_time;    // 0x14b0
        f32 camera_distance; // 0x14b4, GameObjectToCameraDistances
        u8 pad17b[0x14c0 - 0x14b8];
        f32 hover_height_override; // 0x14c0
        u8 pad14c4[0x14c8 - 0x14c4];
        f32 terrain_impact_speed; // 0x14c8
        f32 anim_speed_mul;       // 0x14cc
        u8 pad156c[0x14d8 - 0x14d0];
        void *hat;          // 0x14d8, LoseHat clears it
        void *p1578;        // 0x14dc
        CABLE_s *cable157c; // 0x14e0
        u32 flags1580;      // 0x14e4, 4 = can shoot off screen
        u32 u1584;          // 0x14e8, AddGameObject: 1
        u8 pad18[0x150c - 0x14ec];
        i16 type15b0; // 0x150c
        u8 pad15b2[0x1512 - 0x150e];
        i16 room;  // 0x1512, PortalGameObject
        i16 s15b8; // 0x1514, platform id compared with LevSafePlatID
        u8 pad15ba[0x1518 - 0x1516];
        i16 platform_id; // 0x1518, -1 = none (PlatOnOff index)
        u8 pad15be[0x151b - 0x151a];
        u8 dont_draw_frames; // 0x151b
        u8 contact_count;    // 0x151c
        u8 b15c1;            // 0x151d, GameObjectDimensions
        u8 b15c2;            // 0x151e, AddGameObject: 2
        u8 pad15c3[0x1522 - 0x151f];
        u8 hitpoints;  // 0x1522, max
        i8 current_hp; // 0x1523
        u8 pad15c8[0x1529 - 0x1524];
        u8 attack_override; // 0x1529, Action_AttackOpponent
        u8 b15ca;           // 0x152a, ResetPlayerAI: 0
        u8 b15cb;           // 0x152b
        u8 b15cc;           // 0x152c
        u8 pad15cd[0x152e - 0x152d];
        i16 safe_platform_id; // 0x152e, SetToLastSafePos: -1 = none
        u32 u15d0;            // 0x1530
        f32 f15d4;            // 0x1534
        u8 pad15d8[0x1548 - 0x1538];
        GameObject_s *opponent;      // 0x1548, Action_SetOpponent
        GameObject_s *last_attacker; // 0x154c, Condition_BeenHitBy
        u8 pad15f0[0x1560 - 0x1550];
        nuvec_s saved_position; // 0x1560
        u8 pad1614[0x1570 - 0x156c];
        struct GIZFORCE_s *gizforce_target; // 0x1570
        struct GIZDIG_s *dig;               // 0x1574
        u8 pad19[0x1580 - 0x1578];
        struct AITRIGGERSET_s *active_trigger_set; // 0x1580, Action_UseTriggerSet
        u8 pad1584[0x1598 - 0x1584];
        i16 s162c; // 0x1598
        u8 pad159a[0x15ac - 0x159a];
        i16 jump_animation; // 0x15ac
        u8 pad15ae[0x15b0 - 0x15ae];
    };

    void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                    f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
    extern i32 g_unk00936948;

    struct Unklb1x_661_d60Pad {
        void *bound_pad;
    };

    i32 GizTurrets_Hit(WORLDINFO *world_, GIZTURRET_s *turret, NUVEC *hit_position_, i32 player, i32 damage) {
        void *world = (void *)world_;
        nuvec_s *hit_position = (nuvec_s *)hit_position_;
        f32 judder;
        Unklb1x_661_d60Obj *object;
        nuvec_s centre;
        nuvec_s position;
        nuvec_s direction;
        char *t = (char *)turret;
        if ((i8)t[0x12e] > 0) {
            if (damage == -1) {
                t[0x12e] = 0;
            } else {
                t[0x12e] = (u8)(t[0x12e] - (u8)damage);
            }
        } else {
            return 0;
        }
        if ((i8)t[0x12e] <= 0) {
            t[0x12e] = 0;
            judder = FUN_005a0050() < 0x8000 ? 0.4f : -0.4f;
            GameCam_Judder(GameCam, judder, 2, NULL);
            NewRumbleAllPlayers(1.0f, 0.0f, 0, 0);
            if (*(u32 *)(t + 0x108) & 0x2000) {
                *(u16 *)(t + 0x13a) |= 0x10;
            } else {
                *(u16 *)(t + 0x13a) |= 0x20;
                GameAnimSet_SetVisibility((GAMEANIMSET *)*(void **)(t + 0x18), 0);
                Unklb1x_661_d60Set *set = *(Unklb1x_661_d60Set **)(t + 0x18);
                if (set != NULL) {
                    for (object = set->objects; object != NULL; object = object->next) {
                        if (object->data[1] == 3) {
                            NuSpecialSetVisibility((nuhspecial_s *)((char *)object + 4), 1);
                        }
                    }
                }
            }
            if (*(i16 *)(t + 0x124) != -1) {
                GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, *(i16 *)(t + 0x124),
                                      NuSpecialGetDrawPos((nuhspecial_s *)(*(char **)(t + 0x1c) + 4)));
            }
            centre = *(nuvec_s *)(t + 0x24);
            GameAnimSet_GetCentreAndRadius((GAMEANIMSET *)(*(void **)(t + 0x18)), &centre, NULL, 0, 2, 1, 1);
            if (*(u16 *)(t + 0x138) != 0xffff) {
                GameAudio_PlaySfxById(*(i16 *)(t + 0x138), &centre, 0, 0);
            }
            if (*(u16 *)(t + 0x10c) != 0 && ((*(u16 *)(t + 0x13a) & 0x400) == 0 || (*(u32 *)(t + 0x108) & 0x40000) != 0)) {
                NuVecAdd(&position, &centre, (nuvec_s *)(t + 0x114));
                NuVecRotateX(&direction, &v010, *(u16 *)(t + 0x110));
                NuVecRotateY(&direction, &direction, *(u16 *)(t + 0x112));
                AddPickups(*(u16 *)(t + 0x10c), 0, 0, 0, &position, &direction, 2.0f, -1, *(f32 *)(t + 0x120), 2000000.0f, NULL, 1, 0);
                *(u16 *)(t + 0x13a) |= 0x400;
            }
            if ((*(u32 *)(t + 0x108) & 0x4000) && !(*(u32 *)(t + 0x108) & 0x10) && g_unk00936948 != -1) {
                Hint_SetComplete(g_unk00936948);
            }
        } else if (player != -1 && ((*(u32 *)((u8 *)(Player[player]) + 0x1fc)) & 0x80) != 0) {
            NewBuzz((nupad_s *)(*(Unklb1x_661_d60Pad **)((u8 *)(Player[player]) + 0x1114))->bound_pad, 0.1f, 0);
        }
        return 1;
    }

    i32 GizTurrets_BoltHitPlat(WORLDINFO *world, void *system_pointer, BOLT *bolt, u8 *hit_flags) {
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_pointer;
        GIZTURRET_s *turret;
        GAMEANIMOBJ *animation;
        BOLTTYPE *type;
        i32 count;
        i32 index;
        i32 damage;
        i32 player;

        if (system != NULL) {
            count = system->count;
            turret = system->turrets;
            for (index = 0; index < count; ++index, ++turret) {
                if (!turret->visible || !turret->active ||
                    (turret->flags & (TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED)) != 0 || !turret->has_platform) {
                    continue;
                }
                animation = turret->anim_set->objects;
                while (animation != NULL) {
                    if (animation->turret_data->platform_id == bolt->hit_platform) {
                        type = BoltType_FindByID(bolt->type_id, world);
                        if (bolt->owner != NULL && (turret->behavior_flags & TURRET_RIDER_BOLTS_ONLY) != 0 &&
                            bolt->owner->player.rider == NULL) {
                            damage = 0;
                        } else if (bolt->owner != NULL && (turret->behavior_flags & TURRET_PLAYER_BOLTS_ONLY) != 0 &&
                                   (bolt->owner->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
                            damage = 0;
                        } else {
                            damage = type->damage;
                        }
                        player = bolt->owner != NULL ? bolt->owner->player_index : -1;
                        GizTurrets_Hit(world, turret, &bolt->position, player, damage);
                        return 1;
                    }
                    animation = animation->next;
                }
            }
        }
        return 0;
    }

    i32 GizTurrets_BoltHit(WORLDINFO *world, void *system_pointer, GAMEOBJECT *object, NUVEC *points, i32 point_count, f32 radius,
                           NUVEC *minimum, NUVEC *maximum, BOLT *bolt, i32 hit_type, u8 *hit_flags) {
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_pointer;
        GIZTURRET_s *turret;
        GIZTURRET_s *best = NULL;
        BOLTTYPE *type;
        GAMEOBJECT *owner;
        NUVEC *centre;
        NUVEC *origin;
        NUVEC normal;
        f32 turret_radius;
        f32 distance;
        f32 best_distance = 1000000000.0f;
        i32 index;
        i32 point;
        i32 player;
        if (system != NULL) {
            turret = system->turrets;
            for (index = 0; index < system->count; ++index, ++turret) {
                if (!turret->visible || !turret->active ||
                    (turret->flags & (TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED)) != 0 ||
                    turret->primary_anim_obj == NULL || turret->has_platform) {
                    continue;
                }
                turret_radius = NuSpecialGetOriginRadius(&turret->primary_anim_obj->special);
                centre = NuSpecialGetDrawPos(&turret->primary_anim_obj->special);
                if (maximum->x < centre->x - turret_radius) {
                    continue;
                }
                if (minimum->x > centre->x + turret_radius) {
                    continue;
                }
                if (maximum->z < centre->z - turret_radius) {
                    continue;
                }
                if (minimum->z > centre->z + turret_radius) {
                    continue;
                }
                if (maximum->y < centre->y - turret_radius) {
                    continue;
                }
                if (minimum->y > centre->y + turret_radius) {
                    continue;
                }
                for (point = point_count - 1; point >= 0; --point) {
                    if (SphereSphereOverlap(centre, turret_radius, &points[point], radius) != 0) {
                        origin = object != NULL ? &object->collision_position : &points[point];
                        distance = NuVecDistSqr(origin, centre, NULL);
                        if (distance < best_distance) {
                            best_distance = distance;
                            best = turret;
                        }
                        break;
                    }
                }
            }
        }
        if (best != NULL) {
            if (hit_type != BLOWUP_HIT_BATARANG && hit_type != BLOWUP_HIT_CARRIED && bolt != NULL) {
                (void)BoltType_FindByID(bolt->type_id, WORLD);
                (void)Cheats_CheckFlags(CHEAT_DOUBLE_BOLT_DAMAGE);
            }
            type = BoltType_FindByID(bolt->type_id, world);
            owner = bolt->owner;
            player = owner != NULL ? owner->player_index : -1;
            if (GizTurrets_Hit(world, best, &bolt->position, player, type->damage) != 0) {
                if (object != NULL) {
                    NewRumble(object->player.pad->bound_pad, 0.4f, 0);
                    GameCam_HitJudder();
                }
            } else {
                NuVecSub(&normal, &best->position, &bolt->position);
                NuVecNorm(&normal, &normal);
                Bolt_AddDeflectedBolt(bolt, &bolt->direction, &normal, hit_flags);
            }
            if (BoltSys->stop_targeting != NULL) {
                BoltSys->stop_targeting(object, points);
            }
            return 1;
        }
        return 0;
    }
}
