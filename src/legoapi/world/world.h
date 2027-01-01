#pragma once

#include "nu2api/nucore/common.h"

#include "legoapi/world/sceneprogress.h"
#include "legoapi/ai/core/gameai.h"
#include "legoapi/core/input/timer.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/numath/nuvec.h"

struct AISYS;
struct APIDEBRISSYS;
struct APIOBJECTSYS;
struct GIZMOBLOWUPTYPE;
struct GIZMOBLOWUP;
struct LEDGE_s;
struct LEVEL_OBJECT_RUNTIME;
struct NUGSCN_s;
struct TUBE;
struct ai_helper_system_s;
struct bolt_s;
struct climb_system_s;
struct cutsys_s;
struct edgizshadow_s;
struct gameanimsys_s;
struct level_progress_s;
struct minikit_piece_s;
struct numtx_s;
struct partdebrissys_s;
struct socksys_s;
struct techno_s;
struct zipup_s;

typedef struct level_sfx_entry_s { // size 0x10
    NUVEC position;                // 0x0
    i16 id;                        // 0xc
    u8 references;                 // 0xe
    u8 unknown_000f;               // 0xf
} LEVELSFXENTRY;

typedef struct BOLTTYPE_s { // size 0xa8
    char name[16];          // 0x00
    f32 speed;              // 0x10
    f32 lifetime;           // 0x14
    f32 acceleration_y;     // 0x18
    f32 radius;             // 0x1c
    f32 scale;              // 0x20
    f32 grow_time;          // 0x24

    union { // size 0x14

        struct {                         // size 0x14
            i16 object_ids[3];           // 0x28
            i16 shoot_debris_id;         // 0x2e
            i16 debris_id;               // 0x30
            i16 moving_debris[2];        // 0x32
            u16 moving_debris_counts[2]; // 0x36
            i16 hit_part_debris;         // 0x3a
        };

        struct {                   // size 0x10
            i32 unknown_28;        // 0x28
            i32 hit_debris_packed; // 0x2c
            i32 unknown_30;        // 0x30
            i32 unknown_34;        // 0x34
        };
    }; // 0x28

    u8 damage;                                                     // 0x3c
    i8 reflect_type;                                               // 0x3d
    u16 unknown_3e;                                                // 0x3e
    i32 spread;                                                    // 0x40
    void (*init_callback)(struct bolt_s *bolt);                    // 0x44
    void (*update_callback)(struct bolt_s *bolt);                  // 0x48
    void (*end_callback)(struct bolt_s *bolt);                     // 0x4c
    void (*ricochet_callback)(struct bolt_s *bolt, NUVEC *normal); // 0x50
    f32 (*scale_callback)(struct bolt_s *bolt);                    // 0x54

    union { // size 0x4
        const char *shoot_sound;
        void *unknown_58;
    }; // 0x58

    union { // size 0x4
        const char *hit_sound;
        void *unknown_5c;
    }; // 0x5c

    u64 flags_60; // 0x60

    union { // size 0x2
        i16 shoot_sfx;
        i16 shoot_sound_id;
    }; // 0x68

    union { // size 0x2
        i16 fly_sfx;
        i16 hit_sound_id;
    }; // 0x6a

    struct nuhspecial_s object_special;           // 0x6c
    struct nuhspecial_s glow_special;             // 0x78
    struct nuhspecial_s reference_object_special; // 0x84
    struct nuhspecial_s reference_glow_special;   // 0x90
    struct nuhspecial_s shadow_special;           // 0x9c
} BOLTTYPE;

#ifdef __cplusplus
extern "C" {
#endif
    extern BOLTTYPE GlobalBoltType[44];

    extern BOLTTYPE GlobalBoltType_Default;
#ifdef __cplusplus
}
#endif

/* One group of interchangeable objects of a level (a variable-length record: byte_size leads to the next group
 * in WORLDINFO.equivalent_groups). */
typedef struct EQUIVALENT_GROUP { // size 0x10
    i16 object_count;             // 0x0
    i16 byte_size;                // 0x2
    nuhspecial_s objects[1];      // 0x4
} EQUIVALENT_GROUP;

typedef struct minikit_s {          // size 0x18
    struct NUGSCN_s *scene;         // 0x00
    struct minikit_piece_s *pieces; // 0x04
    u8 piece_count;                 // 0x08
    i8 area_index;                  // 0x09
    i16 model_id;                   // 0x0a
    nuhspecial_s shadow;            // 0x0c
} MINIKIT;

/* WORLDINFO.camera_splines slots of the level's double score zones (InDoubleScoreZone, SetLevelSfxBits). */
#define CAMERA_SPLINE_DOUBLE_SCORE_FIRST 19
#define CAMERA_SPLINE_DOUBLE_SCORE_LAST 23

typedef struct WORLDINFO_s { // size 0x5330
    char name[0x80];         // 0x0000
    char config_file[0x80];  // 0x0080
    void *buffer_start;      // 0x0100
    VARIPTR giz_buffer;      // 0x0104
    VARIPTR buffer_end;      // 0x0108
    i32 config_count;        // 0x010c
    i32 loaded;              // 0x0110

    union { // size 0x8
        u32 reset_words[2];

        struct {             // size 0x8
            u32 initialized; // 0x0114
            i32 reset_flags; // 0x0118
        };
    }; // 0x0114

    u8 unknown_011c[0x4];                         // 0x011c
    i32 level_idx;                                // 0x0120
    i32 area_index;                               // 0x0124
    i32 episode_index;                            // 0x0128
    struct level_data_s *current_level;           // 0x012c
    struct area_data_s *area;                     // 0x0130
    struct level_progress_s *level_progress;      // 0x0134
    struct APIDEBRISSYS *game_debris_sys;         // 0x0138
    struct partdebrissys_s *part_debris_sys;      // 0x013c
    struct NUGSCN_s *current_gscn;                // 0x0140
    struct NUGSCN_s *secondary_gscn;              // 0x0144
    NUVEC level_min;                              // 0x0148
    NUVEC level_max;                              // 0x0154
    SCENEPROGRESS scene_progress;                 // 0x0160
    u8 unknown_2960[0x4];                         // 0x2960
    void *terrain;                                // 0x2964
    struct gameanimsys_s *game_anim_sys;          // 0x2968
    u8 unknown_296c[0xc];                         // 0x296c
    struct NUGSCN_s *icons_scene;                 // 0x2978
    MINIKIT minikit;                              // 0x297c
    struct KILLPARTS_CHARSCENE *character_scenes; // 0x2994
    MINIKIT **minikit_pieces_by_id;               // 0x2998
    struct socksys_s *sock_sys;                   // 0x299c
    struct APIOBJECTSYS *object_sys;              // 0x29a0
    u8 room_visibility_flag;                      // 0x29a4
    u8 rooms_visible[0x100];                      // 0x29a5
    u8 unknown_2aa5[0x3];                         // 0x2aa5
    u8 *rooms_visible_ptr;                        // 0x2aa8
    i32 page_pp;                                  // 0x2aac
    i32 page_part;                                // 0x2ab0
    i32 page_anim;                                // 0x2ab4
    i32 page_grass;                               // 0x2ab8
    struct BURN_SET *burnset;                     // 0x2abc
    struct cutsys_s *cutscene_sys;                // 0x2ac0
    struct RTL_SET *rtl_set;                      // 0x2ac4
    /* the world light, -1 for none */
    i32 rtl_id;                                          // 0x2ac8
    NUVEC *light_dir;                                    // 0x2acc
    struct LEVEL_OBJECT_RUNTIME *level_objects;          // 0x2ad0
    struct nugspline_s **camera_splines;                 // 0x2ad4
    struct gizmosys_s *gizmo_sys;                        // 0x2ad8
    struct GIZFLOW *giz_flow;                            // 0x2adc
    char filler4[12];                                    // 0x2ae0
    u8 unknown_2aec[0xcc];                               // 0x2aec
    struct CHARPLATFORMSYS_s *shadow_platform_list;      // 0x2bb8
    struct HUBMINIKIT_s *hub_minikits;                   // 0x2bbc
    i32 ai_loaded;                                       // 0x2bc0
    struct AISYS *ai_sys;                                // 0x2bc4
    i32 script_processor_count;                          // 0x2bc8
    LEVEL_SCRIPT_PROCESS script_processors[32];          // 0x2bcc
    struct ai_control_system_s *ai_path_cnx_control_sys; // 0x474c
    struct ai_helper_system_s *ai_connection_helpers;    // 0x4750
    struct AITRIGGERSETSYS_s *ai_trigger_set;            // 0x4754
    struct climb_system_s *climb_objects;                // 0x4758
    struct TELEPORT_CONFIG *teleports;                   // 0x475c
    i32 teleport_count;                                  // 0x4760
    struct zipup_s *zipups;                              // 0x4764
    i32 zipup_count;                                     // 0x4768
    struct TUBE *tubes;                                  // 0x476c
    i32 tube_count;                                      // 0x4770
    struct DOOR_s *doors;                                // 0x4774
    i32 door_count;                                      // 0x4778
    struct DOOR_s *start_door;                           // 0x477c
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;           // 0x4780
    struct GIZBUILDITSYS_s *giz_buildit_sys;             // 0x4784
    struct gizforcesys_s *giz_force_sys;                 // 0x4788
    u8 unknown_478c[0x4];                                // 0x478c
    struct EQUIVALENT_GROUP *equivalent_groups;          // 0x4790
    i32 equivalent_group_count;                          // 0x4794
    struct GIZTURRETSYS_s *giz_turret_sys;               // 0x4798
    struct pushblock_s *push_blocks;                     // 0x479c
    i32 push_block_count;                                // 0x47a0
    struct nuvec_s *push_block_positions;                // 0x47a4
    i32 push_block_position_count;                       // 0x47a8
    i32 special_sfx_count;                               // 0x47ac
    struct SPECIAL_RESOURCE_ENTRY *special_sfx;          // 0x47b0
    i32 special_sfx_event_count;                         // 0x47b4
    struct SPECIAL_RESOURCE_EVENT *special_sfx_events;   // 0x47b8
    u8 unknown_47bc[0x4];                                // 0x47bc
    struct GIZSPINNER_s *spinners;                       // 0x47c0
    i32 spinner_count;                                   // 0x47c4
    struct gameanimobjpool_s *spinner_anim_pool;         // 0x47c8
    struct grabber_s *grabber;                           // 0x47cc
    u8 unknown_47d0[0x4];                                // 0x47d0
    struct ripple_effect_s *ripple_effects;              // 0x47d4
    i32 ripple_effect_count;                             // 0x47d8

    union { // size 0x8

        struct {                     // size 0x8
            i32 water_ripple_effect; // 0x47dc
            i32 sabre_ripple_effect; // 0x47e0
        };

        i32 ripple_effect_of_type[2]; /* indexed by LookupRippleEffectIndex */
    }; // 0x47dc

    u8 unknown_47e4[0xc];                         // 0x47e4
    LEVELSFXENTRY level_sfx[64];                  // 0x47f0
    i32 level_sfx_count;                          // 0x4bf0
    u8 unknown_4bf4[0x4];                         // 0x4bf4
    BOLTTYPE bolt_types[8];                       // 0x4bf8
    struct FADER_s *faders;                       // 0x5138
    i32 fader_count;                              // 0x513c
    void *mini_trooper_packets;                   // 0x5140
    struct minitrooperteam_s *mini_trooper_teams; // 0x5144
    struct numtx_s *mini_trooper_storage;         // 0x5148
    struct PORTALDOOR_s *portal_doors;            // 0x514c
    i32 portal_door_count;                        // 0x5150
    struct level_sfx_pulse_prefix_s *pulses_sys;  // 0x5154
    struct SPECIALMINIKITSYS_s *special_minikits; // 0x5158
    struct TIGHTROPE_s *tightropes;               // 0x515c
    i32 tightrope_count;                          // 0x5160
    struct SIGNAL_s *signals;                     // 0x5164
    i32 signal_count;                             // 0x5168
    struct GIZMO_LEVER *levers;                   // 0x516c
    i32 nlevers;                                  // 0x5170
    struct panel_load_system_s *giz_panel_sys;    // 0x5174
    struct HATMACHINE_SYS *hat_machine_sys;       // 0x5178
    struct techno_s *technos;                     // 0x517c
    i32 techno_count;                             // 0x5180
    struct GRAPPLE_MOTION *grapples;              // 0x5184
    i32 grapple_count;                            // 0x5188
    struct SHARD_s *shards;                       // 0x518c
    i32 shard_count;                              // 0x5190

    union {
        u8 unknown_5194[0x8];

        struct {
            u8 pad5194_5198[0x4];
            i32 whipper_count;
        };
    }; // 0x5194
    struct attracto_s *attractos;                       // 0x519c
    i32 attracto_count;                                 // 0x51a0
    struct LEDGE_s *ledges;                             // 0x51a4
    i32 ledge_count;                                    // 0x51a8
    u8 unknown_51ac[0x4];                               // 0x51ac
    struct GIZMOPICKUPRUNTIMESYS_s *pickup_runtime_sys; // 0x51b0
    i32 gizmo_blowup_type_count;                        // 0x51b4
    i32 gizmo_blowup_count;                             // 0x51b8
    struct GIZMOBLOWUPTYPE *gizmo_blowup_types;         // 0x51bc
    struct GIZMOBLOWUP *gizmo_blowups;                  // 0x51c0
    i32 blowup_target_count;                            // 0x51c4
    struct GIZMOBLOWUP **blowup_targets;                // 0x51c8
    u8 unknown_51cc[0x14];                              // 0x51cc
    struct numtx_s *gizmo_blowup_mtx_buffer;            // 0x51e0
    u8 unknown_51e4[0xc];                               // 0x51e4
    struct minicut_s *minicuts;                         // 0x51f0
    struct minicut_part_s *minicut_parts;               // 0x51f4
    i32 minicut_count;                                  // 0x51f8
    struct giztimer_s *giz_timers;                      // 0x51fc
    i32 giz_timers_count;                               // 0x5200
    struct TORPEDO_MACHINE_SYS *torpedo_machine_sys;    // 0x5204
    struct gizrandomsys_s *giz_randoms;                 // 0x5208
    struct gizspecialsys_s *giz_special_sys;            // 0x520c
    void *game_antinode_sys;                            // 0x5210
    struct edgizshadow_s *shadow_editor;                // 0x5214
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;            // 0x5218
    i32 has_level_specific_data;                        // 0x521c

    union { // size 0x4 the level's own state, from ChrisAllocLevelStuff
        void *level_specific_data;
        struct DOGFIGHT_SPACE *dogfight_space; /* the space levels (chris.cpp) */
        struct podrace_resource_s *podrace;    /* the pod race (episodeI.c) */
    }; // 0x5220

    struct custom_accessory_resource_s *customiser_resources[9]; // 0x5224
    struct NUGSCN_s *customiser_shared_scenes[9];                // 0x5248
    u8 unknown_526c[0xc];                                        // 0x526c
    struct TRAFFICANIMSYS_s *trafficanim_sys;                    // 0x5278
    struct carry_plug_sys_s *plug_sys;                           // 0x527c
    u8 unknown_5280[0x8];                                        // 0x5280
    u32 belt_active;                                             // 0x5288

    union {
        u8 unknown_528c[0xa4];

        struct {
            u8 pad528c_5304[0x78];
            nuvec_s light_ambient;
            f32 light_scale;
        };
    }; // 0x528c
} WORLDINFO;

typedef struct TORPEDO_MACHINE { // size 0x2c
    char name[16];               // 0x00
    NUVEC position;              // 0x10
    f32 activation_time;         // 0x1c
    u16 y_rotation;              // 0x20
    u8 unknown_0022[0x9];        // 0x0022

    union { // size 0x1
        u8 flags;

        struct {              // size 0x1
            u8 active : 1;    // 0x2b:0
            u8 visible : 1;   // 0x2b:1
            u8 alternate : 1; // 0x2b:2
            u8 : 5;           // 0x2b:3
        };
    }; // 0x2b
} TORPEDO_MACHINE;

typedef struct TORPEDO_MACHINE_SYS { // size 0xc
    TORPEDO_MACHINE *machines;       // 0x0
    i32 count;                       // 0x4
    f32 scale;                       // 0x8
} TORPEDO_MACHINE_SYS;

#ifdef __cplusplus
extern "C" {
#endif

    extern TIMER LevelTimer;
    void WorldInfo_ReArrangeBuffers(i32 area1, i32 area2);
    extern WORLDINFO WorldInfo[2];
    extern WORLDINFO *WORLD;
    extern volatile i32 level_already_loaded;
    extern i32 next_level;
    extern i32 no_more_loads;
    extern volatile i32 waiting_for_level;
    extern i32 waiting_for_new_level;
    extern const char EpisodeConfigKeyword_area[5];
    extern const char EpisodeConfigKeyword_episode_start[14];
    extern const char EpisodeConfigKeyword_episode_end[12];
    void WorldInfo_InitOnce(void);
    WORLDINFO *WorldInfo_CurrentlyActive(void);
    WORLDINFO *WorldInfo_CurrentlyLoading(void);
    i32 WorldInfo_OtherLevel(WORLDINFO *world);
    void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param);
    void StoreLevelProgressFn(WORLDINFO *world, struct level_progress_s *progress, i32 area_progress);
    void WorldInfo_Dump(WORLDINFO *);
    i32 WorldInfo_Reset(WORLDINFO *, i32);
    void WorldInfo_Load(WORLDINFO *);
    void WorldInfo_Init(WORLDINFO *);
    void WorldInfo_LoadObjectAnimFile(WORLDINFO *);
    void WorldInfo_Register(WORLDINFO *world);

    /* WORLDINFO existing unknown_2960 first DWORD -> struct gameanimsys_s *game_anim_sys @2960; retain next9 unknown
     * DWORDs. Existing unknown_4698 split at46a4 -> void *giz_obstacle_sys; retain preceding0xc/following0x68 opaque.
     * Existing unknown_50bc -> i32 gizmo_blowup_type_count; unknown_50c4 -> struct GIZMOBLOWUPTYPE
     * *gizmo_blowup_types. Existing GIZMOBLOWUPTYPE tail90..d8 opaque, char name[32]@d8, tailf8..100 opaque,
     * sizeof100. Preserve all previously asserted offsets. Authoritative actual reader/store spans in full ASM. */

    extern void (*WorldInfo_InitMenuFn)(WORLDINFO *, i32 *, i32 *);
    extern void (*WorldInfo_InitLastFn)(WORLDINFO *);

    void WorldInfo_Init(WORLDINFO *);

    void WorldInfo_StreamLevel(BGPROCINFO *);
    i32 EquivalentObject_Find(struct WORLDINFO_s *, nuhspecial_s *);
    void LoadBridgeFile(struct WORLDINFO_s *world);
    void LoadGrassFile(struct WORLDINFO_s *world);
    void LoadTerrainFile(struct WORLDINFO_s *world);
#ifdef __cplusplus
}
#endif

typedef struct HUBMINIKIT_s HUBMINIKIT_s;
typedef struct PORTALDOOR_s PORTALDOOR_s;

struct HUBMINIKIT_s {         // size 0x7c
    NUVEC position;           // 0x00
    f32 scale;                // 0x0c
    f32 display_timer;        // 0x10
    i32 phase_x;              // 0x14
    i32 rate_x;               // 0x18
    i32 phase_y;              // 0x1c
    i32 rate_y;               // 0x20
    i32 phase_z;              // 0x24
    i32 rate_z;               // 0x28
    i32 phase_rotation;       // 0x2c
    i32 rate_rotation;        // 0x30
    u16 rotation;             // 0x34
    u16 rotation_velocity;    // 0x36
    u16 tilt;                 // 0x38
    u16 target_rotation;      // 0x3a
    u8 displayed_piece_count; // 0x3c
    u8 target_piece_count;    // 0x3d
    u8 reserved_0x3e[2];      // 0x3e
    NUVEC collision_center;   // 0x40
    NUVEC bounds_min;         // 0x4c
    NUVEC bounds_max;         // 0x58
    f32 radius;               // 0x64
    f32 height_ratio;         // 0x68
    f32 offset_x;             // 0x6c
    f32 offset_z;             // 0x70
    f32 velocity_x;           // 0x74
    f32 velocity_z;           // 0x78
};

struct PORTALDOOR_s {            // size 0x10
    struct nuhspecial_s special; // 0x0
    u16 flags;                   // 0xc
    u8 portal_id;                // 0xe
    u8 pad_0f;                   // 0xf
};
