// gameapi/unk_005f7e50.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/nustring.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00936944 = 1;
extern "C" {
    i32 g_unk00936948 = -1;
    i32 PushBlockHintId = -1;
}
i32 g_unk00936950 = -1;
i32 g_unk00936954 = -1;
i32 g_unk00936958 = -1;
i32 LEGOHINT_FREEPLAYTOGGLE = -1;
i32 g_unk00960dc0 = -1;
i32 g_unk00936964 = -1;
i32 g_unk00936968 = -1;
i32 g_unk0093696c = -1;
i32 g_unk00936970 = -1;
i32 g_unk00936974 = -1;
i32 g_unk00936978 = -1;
i32 g_unk0093697c = -1;
i32 g_unk00936980 = -1;
i32 g_unk00936984 = -1;
i32 g_unk00936988 = -1;
i32 g_unk0093698c = -1;
i32 g_unk00936990 = -1;
i32 g_unk00936994 = -1;
i32 g_unk00936998 = -1;
i32 g_unk0093699c = -1;
i32 g_unk009369a0 = -1;
i32 g_unk009369a4 = -1;
i32 g_unk009369a8 = -1;
i32 g_unk009369ac = -1;
i32 g_unk009369b0 = -1;
i32 g_unk009369b4 = -1;
i32 g_unk009369b8 = -1;
i32 g_unk009369bc = -1;
i32 g_unk00960e20 = -1;
i32 g_unk00960e24 = -1;
i32 g_unk00960e28 = -1;
i32 g_unk009369cc = -1;
i32 g_unk009369d0 = -1;
i32 g_unk009369d4 = -1;
i32 g_unk009369d8 = -1;
i32 g_unk009369dc = -1;
i32 g_unk009369e0 = -1;
i32 g_unk009369e4 = -1;
i32 g_unk009369e8 = -1;
i32 g_unk009369ec = -1;
i32 g_unk009369f0 = -1;
i32 g_unk009369f4 = -1;
i32 g_unk009369f8 = -1;
u8 g_unk009369fc[5][3] = {{255}, {0, 255}, {0, 127, 255}, {127, 0, 255}, {255, 255}};

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// Partial view of a menu; only the fields this file touches.
struct MENU_s {
    u8 pad0[0xa];
    i16 selected_row; // 0x0a
    u8 pad0c[2];
    i16 first_row; // 0x0e
    u8 pad10[2];
    i16 last_row; // 0x12
    u8 pad14[0x64 - 0x14];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
    u8 pad6c[0x90 - 0x6c];
    f32 scale; // 0x90
    u8 pad94[4];
    f32 y; // 0x98
    u8 pad9c[0xa4 - 0x9c];
    f32 row_step; // 0xa4
};

typedef struct DOORSPLINE_s {
    i16 length; // 0x00
    u16 pad2;
    u32 pad4;
    nuvec_s *pts; // 0x08
} DOORSPLINE_s;

typedef struct nuplane_s {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} NUPLANE;

typedef struct DOOR_s {
    char name[0x80];               // 0x00
    char camera_spline_name[0x20]; // 0x80
    DOORSPLINE_s *spline;          // 0xa0
    nuvec_s point0;                // 0xa4
    nuvec_s point1;                // 0xb0
    nuvec_s opposite_midpoint;     // 0xbc
    nuvec_s point3;                // 0xc8
    nuvec_s pos;                   // 0xd4
    f32 radius;                    // 0xe0
    nuvec_s normal;                // 0xe4
    i16 level;                     // 0xf0
    i16 level_f2;                  // 0xf2
    i16 freeplay_level;            // 0xf4
    u8 teleport_in;                // 0xf6, 0 = "air"
    u8 teleport_out;               // 0xf7, 0 = "air"
    i8 next_sock;                  // 0xf8
    u8 flags;                      // 0xf9
    i8 vehicle;                    // 0xfa
    u8 locked;                     // 0xfb, set from "FALSE" by the ActivateDoor action
    DOORSPLINE_s *camera_spline;   // 0xfc
    f32 camera_wait;               // 0x100
    f32 camera_blend_time;         // 0x104
    u64 takeover_character_mask;   // 0x108
    NUPLANE plane;                 // 0x110
    void *cutscene;                // 0x120
    u32 pad124;
} DOOR_s;

typedef struct LEVELDATA_s {
    char dir[0x40];                  // 0x00
    char name[0x20];                 // 0x40
    i16 name_id;                     // 0x60
    i16 index;                       // 0x62
    u32 flags;                       // 0x64
    void (*fns[10])(void);           // 0x68; per-level callbacks set by Levels_FixUp
    f32 farclip_hack;                // 0x90
    f32 nearclip;                    // 0x94
    i16 farclip;                     // 0x98
    u8 backr_top;                    // 0x9a
    u8 backr_bottom;                 // 0x9b
    u8 backg_top;                    // 0x9c
    u8 backg_bottom;                 // 0x9d
    u8 backb_top;                    // 0x9e
    u8 backb_bottom;                 // 0x9f
    i16 sfx_ambient;                 // 0xa0
    u16 max_ter_platforms;           // 0xa2
    u16 max_ter_groups;              // 0xa4
    i16 music_other_index;           // 0xa6
    u8 mipmapmode;                   // 0xa8
    u8 blobshadow_alpha;             // 0xa9
    char dfs_mode;                   // 0xaa
    i8 area_index;                   // 0xab
    f32 cam_tilt;                    // 0xac
    f32 hover_height;                // 0xb0
    u8 waterripple_startcol_r;       // 0xb4
    u8 waterripple_startcol_g;       // 0xb5
    u8 waterripple_startcol_b;       // 0xb6
    u8 waterripple_startcol_a;       // 0xb7
    u8 waterripple_endcol_r;         // 0xb8
    u8 waterripple_endcol_g;         // 0xb9
    u8 waterripple_endcol_b;         // 0xba
    u8 waterripple_endcol_a;         // 0xbb
    f32 waterripple_life;            // 0xbc
    f32 cam_pullback_dist;           // 0xc0
    f32 cam_lateral_dist;            // 0xc4
    f32 cam_look_rot_mul_x;          // 0xc8
    f32 cam_look_rot_mul_y;          // 0xcc
    f32 reflect_y;                   // 0xd0
    i32 shadowtype;                  // 0xd4
    i8 area_level_index;             // 0xd8
    u8 blob_shadow_fade_near;        // 0xd9
    u8 blob_shadow_fade_far;         // 0xda
    u8 campos_seek;                  // 0xdb
    u8 camang_seek;                  // 0xdc
    u8 reflect_range;                // 0xdd
    u8 raycaststep;                  // 0xde
    u8 plat_scan_dist;               // 0xdf
    f32 conveyor_x_speed;            // 0xe0
    f32 conveyor_z_speed;            // 0xe4
    f32 char_clip_dist;              // 0xe8
    i16 max_gameantinodes;           // 0xec
    u16 max_gizmoblowups;            // 0xee
    u16 max_gizmoblowuptypes;        // 0xf0
    i16 max_pickups;                 // 0xf2
    i16 max_obstacle_objects;        // 0xf4
    i16 max_buildit_objects;         // 0xf6
    i16 max_force_objects;           // 0xf8
    i16 max_bombgen_objects;         // 0xfa
    u8 max_tightropes;               // 0xfc
    u8 max_timers;                   // 0xfd
    u8 max_signals;                  // 0xfe
    u8 max_levers;                   // 0xff
    u8 max_technos;                  // 0x100
    u8 max_zipups;                   // 0x101
    u8 max_grapples;                 // 0x102
    u8 max_obstacles;                // 0x103
    u8 max_buildits;                 // 0x104
    u8 max_shards;                   // 0x105
    u8 max_spinners;                 // 0x106
    u8 max_minicuts;                 // 0x107
    u8 max_minicutParts;             // 0x108
    u8 max_gizspecials;              // 0x109
    u8 max_attractos;                // 0x10a
    u8 max_climb_objects;            // 0x10b
    u8 max_ledges;                   // 0x10c
    u8 max_securitydoors;            // 0x10d
    u8 max_tubes;                    // 0x10e
    u8 max_gizpanels;                // 0x10f
    u8 max_force;                    // 0x110
    u8 max_pushblocks;               // 0x111
    u8 max_pushblock_endpos;         // 0x112
    u8 max_doors;                    // 0x113
    u8 max_teleports;                // 0x114
    u8 max_gizrandoms;               // 0x115
    u8 max_torpmachines;             // 0x116
    u8 max_spinneranim_objs;         // 0x117
    u8 max_turrets;                  // 0x118
    u8 max_bombgens;                 // 0x119
    u8 max_plugs;                    // 0x11a
    u8 max_railcreatures;            // 0x11b
    i16 max_flock_creatures;         // 0x11c
    u8 max_flocks;                   // 0x11e
    u8 max_flock_antinodes;          // 0x11f
    i16 max_dynamic_flock_creatures; // 0x120
    u8 max_dynamic_flocks;           // 0x122
    u8 max_dynamic_flock_antinodes;  // 0x123
    u8 max_whippers;                 // 0x124
    u8 maxdig_objects;               // 0x125
    u8 maxdig;                       // 0x126
    u8 max_puzzles;                  // 0x127
    f32 wind_speed;                  // 0x128
    f32 wind_size;                   // 0x12c
    i32 music_tracks[3][2];          // 0x130
    f32 slide_speed;                 // 0x148
    f32 lateral_slide_speed;         // 0x14c
} LEVELDATA;

typedef struct AREADATA_s {
    char dir[0x40];
    char file[0x20];
    i16 levels[0xe];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x88 - 0x82];
    u16 challenge_trial_time;
    u8 episode_index;
    u8 area_index;
    u8 pad8c[0x8e - 0x8c];
    i16 minikit_id;
    i32 true_hero_targets[2];
    u8 pad98[0xac - 0x98];
} AREADATA;
struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
    struct nugscn_s *scene;
    struct nuspecial_s *special;
    struct NUDISPLAYSPECIAL *display_special;
};

// One per level object (0x10 bytes), after saga's LEVEL_OBJECT_RUNTIME: a
// special handle, then what the loader adds. Indexed by level-object id.
struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c, saga name
    u8 active;            // 0x0e, nonzero: the level has this object
    u8 pad0f;
};

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
struct AISYS_s;

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 pad0f;
};

// 0x2c-byte entries of the list at WORLDINFO_s+0x5220.
struct Unk_WorldInfo5220Entry { // GIZMOPICKUP_s
    char name[8];               // 0x00
    nuvec_s position;           // 0x08
    char type_code;             // 0x14
    u8 b15;                     // 0x15, bit 1: add as a gizmo
    u8 b16;
    u8 b17; // 0x17

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    };

    u8 pad1[0x1c - 0x1a];
    f32 shadow_y;  // 0x1c
    u16 rot_x;     // 0x20
    u16 rot_z;     // 0x22
    u8 b24;        // 0x24, room
    u8 type_index; // 0x25
    u16 s26;       // 0x26
    f32 f28;       // 0x28
};

struct Unk_WorldInfo5220 {
    Unk_WorldInfo5220Entry *list;      // 0x00
    Unk_WorldInfo5220Entry *temp_list; // 0x04
    i32 count;                         // 0x08
    u8 padc[0x10 - 0xc];
    i32 f10;           // 0x10
    f32 draw_distance; // 0x14
    f32 pickup_scale;  // 0x18
    f32 gravity;       // 0x1c
};
struct GIZMOBLOWUP_s;
struct GIZTORPMACHINESYS_s;

struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x80];
    variptr_u buffer_start;
    variptr_u buffer_ptr;
    variptr_u buffer_end;
    i32 config_count;
    u8 pad110[0x114 - 0x110];
    i32 loaded;
    i32 initialized;
    u8 reset_flags;
    u8 pad11d[0x120 - 0x11d];
    i32 level_idx;
    i32 area_index;
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level;
    struct AREADATA_s *area;
    struct LEVELPROGRESS_s *level_progress;
    struct APIDEBRISSYS_s *debris_sys;
    void *part_debris_sys;
    nugscn_s *current_gscn;
    u8 pad144[0x148 - 0x144];
    nugscn_s *scn148;
    u8 pad14c[0x164 - 0x14c];
    u8 scene_progress[0x2800];
    void *terrain;
    struct GAMEANIMSYS_s *game_anim_sys;
    u8 pad296c[0x2974 - 0x296c];
    i32 i2974;
    void *icons_scene;
    u8 pad297c[0x299c - 0x297c];
    struct SOCKSYS_s *sock_sys;
    struct Unk_WorldApiObjSys *api_object_sys;
    u8 room_visibility_flag;
    u8 rooms_visible[0x100];
    u8 pad2aa5[0x2aa8 - 0x2aa5];
    u8 *rooms_visible_ptr;
    i32 page_pp;
    i32 page_part;
    i32 page_anim;
    i32 page_grass;
    void *burnset;
    void *cutscene_sys;
    void *rtl_set;
    u8 pad2ac8[0x2ad0 - 0x2ac8];
    LEVEL_OBJECT_RUNTIME_s *lev_objs;
    struct nugspline_s **camera_splines;
    GIZMOSYS_s *gizmo_sys;
    void *p2adc;
    u8 pad2ae0[0x2aec - 0x2ae0];
    u16 sfx_bits[100];
    u8 pad2bb4[0x2bb8 - 0x2bb4];
    struct CHARPLATFORMSYS_s *char_platform_sys;
    u8 pad2bbc[0x2bc4 - 0x2bbc];
    AISYS_s *aisys;
    i32 processor_count;
    u8 processors[0x4780 - 0x2c00];
    void *ai_path_cnx_control_sys;
    void *ai_path_cnx_helper_sys;
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys;
    u8 pad4758[0x475c - 0x4758];
    struct TELEPORT_s *teleports;
    i32 teleport_count;
    struct ZIPUP_s *zipups;
    i32 zipup_count;
    struct TUBE_s *tubes;
    i32 tube_count;
    struct DOOR_s *doors;
    i32 door_count;
    struct DOOR_s *start_door;
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;
    struct GIZBUILDITSYS_s *giz_buildit_sys;
    u8 pad4788[0x478c - 0x4788];
    struct GIZFORCESYS_s *giz_force_sys;
    struct GIZDIGSYS_s *giz_dig_sys;
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups;
    i32 equivalent_group_count;
    struct PUSHBLOCK_s *pushblocks;
    i32 pushblock_count;
    u8 pad47a4[0x47c0 - 0x47a4];
    struct SPINNER_s *spinners;
    i32 spinner_count;
    void *spinner_pool;
    struct GRABBERSYS_s *grabber_sys;
    u8 pad47d0[0x47d4 - 0x47d0];
    struct RIPPLEEFFECT_s *ripple_effects;
    i32 ripple_effect_count;
    i32 ripple_effect_indices[2];
    struct sGizFlockSys *gizflock_sys;
    struct SpecialObj0065e720 *splines;
    i32 spline_count;
    LEVELSFXENTRY_s level_sfx[64];
    i32 level_sfx_count;
    u8 pad4bf4[0x5138 - 0x4bf4];
    struct FADER_s *faders;
    i32 fader_count;
    u8 pad5140[0x514c - 0x5140];
    struct PORTALDOOR_s *portal_doors;
    i32 portal_door_count;
    u8 pad5154[0x515c - 0x5154];
    struct TIGHTROPE_s *tightropes;
    i32 tightrope_count;
    struct SIGNAL_s *signals;
    i32 signal_count;
    struct LEVER_s *levers;
    i32 lever_count;
    struct GIZPANELSYS_s *gizpanel_sys;
    u8 pad5178[0x517c - 0x5178];
    struct TECHNO_s *technos;
    i32 techno_count;
    struct GRAPPLE_s *grapples;
    i32 grapple_count;
    struct SHARD_s *shards;
    i32 shard_count;
    struct WHIPPER_s *whippers;
    i32 whipper_count;
    struct ATTRACTO_s *attractos;
    i32 attracto_count;
    struct LEDGE_s *ledges;
    i32 ledge_count;
    struct SECURITYDOORSYS_s *securitydoor_sys;
    Unk_WorldInfo5220 *p51b0;
    i32 gizmo_blowup_type_count;
    i32 gizmo_blowup_count;
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types;
    GIZMOBLOWUP_s *gizmo_blowups;
    u8 pad51c4[0x51e0 - 0x51c4];
    struct numtx_s *gizmo_blowup_mtx_buffer;
    u8 pad51e4[0x51e8 - 0x51e4];
    i32 gizmo_blowup_extra_types;
    f32 f51ec;
    struct MINICUT_s *minicuts;
    struct MINICUTPART_s *minicut_parts;
    i32 minicut_count;
    struct GIZTIMER_s *giz_timers;
    i32 giz_timer_count;
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys;
    struct GIZRANDOMSYS_s *giz_randoms;
    struct GIZSPECIALSYS_s *giz_special_sys;
    struct GAMEANTINODESYS_s *game_antinode_sys;
    struct EDGIZSHADOW_s *shadow_editor;
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;
    u8 pad521c[0x5280 - 0x521c];
    struct PLUGSYS_s *plug_sys;
    struct PUZZLESYS_s *puzzle_sys;
    u8 pad5288[0x528c - 0x5288];
    i32 belt_active;
    u32 ripple_mtls;
    u8 pad5294[0x5328 - 0x5294];
    struct vufnt_s *font;
    void *shop;
    void *lightning;
    u8 pad5334[0x5344 - 0x5334];
};

extern WORLDINFO_s *WORLD;
extern i32 pause_i_pad;

// What a character model has per animation.
struct Unk_CharAnimConfig {
    u8 pad0[4];

    union {
        u32 flags4; // 0x04
        u8 b4;      // 0x04 low byte
    };

    u8 pad8[0xa - 8];
    u8 locator; // 0x0a
    u8 padb[0x24 - 0xb];
    u8 event[4]; // 0x24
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
    Unk_CharAnimConfig **animation_configs; // 0x08, indexed by animation

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };

    u8 pad10[4];
    void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
    u8 pad0[0x14 - 0x0];
    u32 special14[3]; // 0x14
    f32 min_x;        // 0x20
    f32 min_z;        // 0x24
    f32 max_x;        // 0x28
    f32 max_z;        // 0x2c
    u8 pad30[0xa0 - 0x30];
    f32 stop_speed;        // 0xa0
    f32 idle_speed;        // 0xa4
    f32 tiptoe_speed;      // 0xa8
    f32 walk_speed;        // 0xac
    f32 run_speed;         // 0xb0
    f32 backwards_factor;  // 0xb4
    f32 gravity;           // 0xb8
    f32 fbc;               // 0xbc, GameShadow: 0 = ignore hover layer
    f32 jump_speed;        // 0xc0
    f32 jump_duration;     // 0xc4
    f32 jump_height;       // 0xc8
    f32 second_jump_speed; // 0xcc
    u8 pad0d0[0xd4 - 0xd0];
    f32 second_jump_height; // 0xd4
    f32 velocity_seek_rate; // 0xd8
    f32 jump_hold_duration; // 0xdc
    f32 collision_radius;   // 0xe0, GameObjectDimensions (times f152c)
    f32 head_yaw_limit;     // 0xe4
    f32 head_pitch_limit;   // 0xe8
    f32 head_turn_rate;     // 0xec
    f32 lean_max;           // 0xf0
    f32 lean_min;           // 0xf4
    u8 padf8[0x108 - 0xf8];
    f32 turn_rate;             // 0x108
    f32 high_speed_turn_rate;  // 0x10c
    f32 acceleration_time;     // 0x110
    f32 deceleration_time;     // 0x114
    f32 jump_move_speed_scale; // 0x118
    f32 f11c;                  // 0x11c
    f32 shadow_radius;         // 0x120
    u8 pad124[0x130 - 0x124];
    f32 lean_factor;        // 0x130
    f32 second_lean_factor; // 0x134
    u8 pad138[0x13c - 0x138];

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
    };

    u8 pad140[0x144 - 0x140];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 b150; // 0x150, bit 1: Player_HasFastBuild
    u8 pad151[0x164 - 0x151];
    i32 layer_mask_dead; // 0x164
    u32 mask168;         // 0x168
    u8 pad16c[0x174 - 0x16c];
    i32 shadow_locators; // 0x174
    u8 pad178[0x180 - 0x178];
    f32 update_distance[4]; // 0x180
    u8 update_interval[4];  // 0x190
    u8 pad194[0x1a0 - 0x194];
    i16 sfx_die;    // 0x1a0
    i16 sfx_hurt;   // 0x1a2
    i16 sfx_doomed; // 0x1a4
    i16 sfx_grunt;  // 0x1a6
    u8 pad1a8[0x1aa - 0x1a8];
    i16 sfx_shoot; // 0x1aa
    u16 sfx1ac;    // 0x1ac
    u8 pad1ae[0x1b4 - 0x1ae];
    u16 sfx1b4; // 0x1b4
    u8 pad1b6[0x1ba - 0x1b6];
    i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
    i16 s1bc; // 0x1bc
    i16 s1be; // 0x1be
    i16 s1c0; // 0x1c0
    u8 pad1c2[0x1ca - 0x1c2];
    i16 s1ca; // 0x1ca
    u8 pad1cc[0x1d6 - 0x1cc];
    i16 s1d6;             // 0x1d6
    u16 coin_value;       // 0x1d8
    u8 blob_shadow_alpha; // 0x1da
    u8 pad1db[0x1dc - 0x1db];
    u8 b1dc[1]; // 0x1dc
    u8 pad1dd[0x1ec - 0x1dd];
    i8 weapon_joints[4];       // 0x1ec
    i8 weapon_shoot_joints[4]; // 0x1f0
    u8 pad1f4[0x1f8 - 0x1f4];
    i8 locators1f8[2]; // 0x1f8, FUN_005cfc30: start and end point, -1 = none
    u8 pad1fa[0x208 - 0x1fa];
    i8 b208; // 0x208
    u8 pad209[0x212 - 0x209];
    i8 rocket_locator;       // 0x212
    i8 collision_locator;    // 0x213, GameObjectDimensions: -1 = none
    i8 head_locator;         // 0x214
    i8 model_origin_locator; // 0x215, GameObjectOrigin: -1 = none (saga
                             // model_origin_joint)
    u8 pad216[0x217 - 0x216];
    i8 hat_locator2; // 0x217, LoseHat fallback locator
    i8 hat_locator;  // 0x218
    u8 pad219[0x21a - 0x219];
    i8 ride_locator; // 0x21a
    i8 poo_locator;  // 0x21b
    u8 pad21c[0x21d - 0x21c];
    i8 head_joint;    // 0x21d
    i8 cloak_joint;   // 0x21e
    i8 cloak_joint_2; // 0x21f
    u8 pad220[0x222 - 0x220];
    i8 platform_locator; // 0x222
    u8 pad223[0x226 - 0x223];
    u8 b226;             // 0x226, Action_SetHitPoints default hit points
    u8 shield_hitpoints; // 0x227
    i8 b228;             // 0x228
    i8 b229;             // 0x229
    i8 b22a;             // 0x22a
    u8 hover_fall_mode;  // 0x22b
    i8 b22c;             // 0x22c
    i8 b22d;             // 0x22d
    i8 b22e;             // 0x22e
    i8 b22f;             // 0x22f
    u8 pad230[0x236 - 0x230];
    i8 b236; // 0x236
};

struct Unk_GameObject54 {
    i32 name_id; // 0x00, GameObj_GetName (saga character_data->name_id)

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad8[0xc - 8];
    char *file; // 0x0c
    u8 pad10[0x24 - 0x10];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x2c - 0x28];
    f32 radius2c;         // 0x2c, ScaleGameObject: radius before scaling
    f32 collision_radius; // 0x30
    f32 bottom34;         // 0x34, GetTopBot
    f32 top38;            // 0x38, GetTopBot
    f32 model_scale;      // 0x3c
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
    u8 pad64[0x68 - 0x64];
    f32 min_y; // 0x68
    u8 pad6c[0x74 - 0x6c];
    f32 max_y; // 0x74
    u8 pad78[0xa0 - 0x78];
    u32 status; // 0xa0
};
struct GAMEPAD_s;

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

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;   // 0x08
            f32 anim_time_b; // 0x0c
            u8 pad10[0x18 - 0x10];
            f32 blend_source_time; // 0x18
            u8 pad1c[0x38 - 0x1c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    i16 blend_target_animation; // 0x3c
    i16 animation_index;        // 0x3e
    u8 pad40[2];
    i16 requested_anim; // 0x42, anim packet: animation to play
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
    f32 respawn_timer;          // 0x1d8
    f32 radius;                 // 0x1dc, PartyMemberInWay: sphere radius - 0.125
    f32 height;                 // 0x1e0, GameObjectDimensions
    u8 pad1e4[0x1e8 - 0x1e4];
    u64 collide_mask; // 0x1e8, CollidingWithObject: what I am
    u64 collide_with; // 0x1f0, CollidingWithObject: what I touch

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc
        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    nuvec_s v200; // 0x200, Doors_Check: movement
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;         // 0x218
    f32 f21c;                          // 0x21c, AddGameObject: 2000000
    f32 water_height;                  // 0x220, AddGameObject: 2000000
    f32 f224;                          // 0x224, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x228, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;       // 0x240
    u16 pitch_angle;                   // 0x244
    u16 movement_angle;                // 0x246, MovingBackwards: facing compared with pad input
    u16 roll_angle;                    // 0x248
    i16 supporting_platform_id;        // 0x24a, UpdateLastSafePosition (saga name)
    char b24c;                         // 0x24c
    i8 ground_flags;                   // 0x24d, AISysGetCharacterPathPos last argument
    u8 previous_ground_flags;          // 0x24e
    i8 ground_layer;                   // 0x24f, 9 = in swamp (Condition_InSwamp)
    i8 b250;                           // 0x250, AddGameObject: -1
    i8 surface;                        // 0x251, SurfaceTypes index (Hub_CanStartMenu)
    u8 is_underwater;                  // 0x252
    u8 intersects_water;               // 0x253
    u8 b254;                           // 0x254, Action_FollowDirection: drawn (fire only if set)
    u8 effect_flags;                   // 0x255
    u8 pad256[0x257 - 0x256];
    char b257; // 0x257
    u8 b258;   // 0x258, GameObjectDimensions
    u8 b259;   // 0x259, object index (bit in collide_mask)
    u8 pad25a[0x25e - 0x25a];
    i16 collision_priority;          // 0x25e
    i16 resolved_collision_priority; // 0x260
    u8 pad262[0x268 - 0x262];
    u64 collision_exclusion_bits; // 0x268
    u64 mask270;                  // 0x270, bit per object (RemoveGameObject)
    u64 area_mask;                // 0x278, bit per AI trigger area
    u8 pad280[0x290 - 0x280];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u8 pad290[4];
            u8 *script294; // 0x294
            u8 pad298[0x2a4 - 0x298];
            f32 f2a4; // 0x2a4
            u8 pad2a8[0x2f4 - 0x2a8];
            u32 u2f4; // 0x2f4
            u8 pad2f8[0x334 - 0x2f8];
            i32 ai_area;      // 0x334
            void *ai_locator; // 0x338
            u8 pad33c[0x344 - 0x33c];
            u8 creature_set; // 0x344
            u8 pad345[0x360 - 0x345];
            GameObject_s *ai_owner;         // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;         // 0x364
            f32 nearest_opponent_metric;    // 0x368
            void *pending_nearest_opponent; // 0x36c
            f32 pending_nearest_metric;     // 0x370
            void *ai_opponent;              // 0x374
            f32 ai_opponent_metric;         // 0x378
            void *pending_opponent;         // 0x37c
            f32 pending_opponent_metric;    // 0x380
            u8 pad384[0x3a4 - 0x384];
            nuvec_s movement_position; // 0x3a4
            u8 pad3b0[0x3b4 - 0x3b0];
            i16 s3b4; // 0x3b4, ResetPlayerAI: -1
            i16 s3b6; // 0x3b6, ResetPlayerAI: -1
            i16 s3b8; // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            u64 route_mask; // 0x3c0
        };
    };

    u8 b3c8; // 0x3c8
    u8 pad6[0x3cc - 0x3c9];
    u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
    u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
    u8 control_rotational; // 0x3d0, Action_SetControlSystem
    u8 pad3d1[0x3d4 - 0x3d1];
    void *group;           // 0x3d4
    u8 group_member_index; // 0x3d8
    u8 group_column;       // 0x3d9
    u8 group_row;          // 0x3da
    u8 pad3db[0x3dc - 0x3db];
    nuvec_s v3dc;          // 0x3dc
    void *path;            // 0x3e8
    void *path_connection; // 0x3ec
    u8 path_direction;     // 0x3f0
    u8 pad3f1[0x3f6 - 0x3f1];
    u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
    u8 pad3f8[0x418 - 0x3f8];
    u32 path_target; // 0x418, ResetPlayerAI: 0
    u8 pad41c[0x420 - 0x41c];
    f32 antinode_timer; // 0x420
    void *p424;         // 0x424, ResetPlayerAI: NULL
    void *p428;         // 0x428, ResetPlayerAI: NULL
    u8 pad42c[0x444 - 0x42c];
    void *respawn_locator; // 0x444
    u8 pad448[0x47c - 0x448];
    nuvec_s *look_target; // 0x47c, AI look target (process290 + 0x1ec)

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad7a[0x488 - 0x484];
    f32 move_range;    // 0x488
    u32 capabilities;  // 0x48c, Action_SetCapability
    u32 u490;          // 0x490, ResetPlayerAI: 0
    i32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x5e0 - 0x49c];
    nuvec_s light_intensity[3]; // 0x5e0
    nuvec_s light_direction[3]; // 0x604
    nuvec_s light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s old_light_ambient;      // 0x81c
    nuvec_s old_light_intensity[3]; // 0x828
    nuvec_s old_light_direction[3]; // 0x84c
    SOCKPOSITION_s sock_position;   // 0x870, ComplexSockPosition out
    nuvec_s contact_position;       // 0x8a8
    nuvec_s contact_normal;         // 0x8b4
    i8 contact_material[4];         // 0x8c0
    i32 contact_platform;           // 0x8c4, TerrainPlatId
    u8 pad8c8[0x94c - 0x8c8];
    // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
    nuvec_s external_force;
    // 0x958; the terrain origin in GameObjectOrigin, for one context
    nuvec_s launch_origin;
    nuvec_s v964; // 0x964

    union {
        nuvec_s attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    };

    u8 pad97c[0x988 - 0x97c];
    f32 f988;             // 0x988
    f32 context_timer;    // 0x98c
    f32 f990;             // 0x990
    f32 f994;             // 0x994
    f32 context_duration; // 0x998
    u8 pad99c[0x9a0 - 0x99c];
    f32 airborne_action_timer;     // 0x9a0
    f32 jump_start_height;         // 0x9a4
    GameObject_s *force_target;    // 0x9a8
    BlowupTarget_s *blowup_target; // 0x9ac
    void *p9b0;                    // 0x9b0, Action_ThrowDetonator clears
    void *p9b4;                    // 0x9b4
    void *p9b8;                    // 0x9b8

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    i32 i9c0;        // 0x9c0
    void *p9c4;      // 0x9c4
    u16 saved_pitch; // 0x9c8
    u16 start_angle; // 0x9ca
    u16 saved_roll;  // 0x9cc
    u8 pad9ce[0x9d0 - 0x9ce];
    i16 context_animation; // 0x9d0
    i16 s9d2;              // 0x9d2
    u8 b9d4;               // 0x9d4
    u8 turn_direction;     // 0x9d5
    u8 pad9d6[0x9d7 - 0x9d6];
    u8 landing_followup;      // 0x9d7
    u8 b9d8;                  // 0x9d8
    u8 context_phase;         // 0x9d9
    u8 big_jump_animation;    // 0x9da
    char character_context;   // 0x9db
    u8 b9dc;                  // 0x9dc
    u8 b9dd;                  // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                              // launch_origin
    char special_move;        // 0x9de, -1 = none
    u8 action_movement_state; // 0x9df
    u8 jump_sequence;         // 0x9e0
    u8 b9e1;                  // 0x9e1
    u8 hit_variant;           // 0x9e2
    u8 b9e3;                  // 0x9e3

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    f32 f9e8;  // 0x9e8
    char b9ec; // 0x9ec

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad9ee[0x9ef - 0x9ee];
    u8 b9ef;                              // 0x9ef
    GameObject_s *pending_tag_target;     // 0x9f0
    SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
    char mini_anim_packet[0xb18 - 0x9f8]; // 0x9f8
    nulisthdr_s items;                    // 0xb18
    void *current_item;                   // 0xb20
    void *item_aim_target;                // 0xb24
    u8 item_aim_type;                     // 0xb28
    u8 padb29[0xb2c - 0xb29];
    nuvec_s hand_position;  // 0xb2c
    u64 carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb48 - 0xb40];
    u64 ub48; // 0xb48, Condition_GotGun
    u8 padb50[0xb54 - 0xb50];
    i16 sb54;          // 0xb54
    u8 bb56;           // 0xb56
    u8 bb57;           // 0xb57
    nuvec_s vb58;      // 0xb58
    void *queued_glow; // 0xb64
    i32 ib68;          // 0xb68
    f32 target_timer;  // 0xb6c
    u8 padb70[0xb78 - 0xb70];
    f32 fb78; // 0xb78
    u8 padb7c[0xb82 - 0xb7c];
    u8 queued_type;       // 0xb82
    u8 glow_pending_kind; // 0xb83
    f32 fb84;             // 0xb84

    union {
        struct SCOREMULTIPLIER_s *score_multiplier; // 0xb88
        struct COINPACKET_s *coin_packet;           // 0xb88
    };

    void *los_info; // 0xb8c
    u8 padb90[0xb94 - 0xb90];
    void *pb94;                   // 0xb94
    numtx_s locator_matrices[20]; // 0xb98
    numtx_s vehicle_orientation;  // 0x1098
    f32 f10d8;                    // 0x10d8
    f32 f10dc;                    // 0x10dc
    f32 f10e0;                    // 0x10e0
    u8 pad10e4[0x10f0 - 0x10e4];
    nuvec_s camera_screen_position;    // 0x10f0
    nuvec_s last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
    nuvec_s attack_target_position;    // 0x1108
    nuvec_s attack_target_velocity;    // 0x1114
    nuvec_s suspension_normal;         // 0x1120
    GAMEPAD_s *p112c;                  // 0x112c
    void *p1130;                       // 0x1130
    u8 pad1134[0x1138 - 0x1134];
    void *incoming_part;              // 0x1138
    void *blocked_part;               // 0x113c
    void *p1140;                      // 0x1140
    struct Unk_GameObject1144 *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
    void *p1148;                      // 0x1148
    struct TORPEDOPACKET_s *torpedo;  // 0x114c
    GameObject_s *target1150;         // 0x1150, TargetGameObject: kept only as fallback
    u8 pad1154[0x1158 - 0x1154];
    GameObject_s *p1158;           // 0x1158
    GameObject_s *last_takeover;   // 0x115c, Action_TakeOver "last"
    GameObject_s *coupled_trailer; // 0x1160, Action_UncoupleVehicles
    i32 i1164;                     // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
    u8 pad1168[0x119c - 0x1168];
    GameObject_s *block_attacker;     // 0x119c
    GameObject_s *incoming_melee;     // 0x11a0
    GameObject_s *incoming_special;   // 0x11a4
    void *incoming_bolt;              // 0x11a8
    void *blocked_bolt;               // 0x11ac
    i32 i11b0;                        // 0x11b0
    GameObject_s *force_throw_target; // 0x11b4
    void *airborne_collision_target;  // 0x11b8
    i32 i11bc;                        // 0x11bc
    f32 ground_contact_grace_timer;   // 0x11c0
    f32 jump_reentry_timer;           // 0x11c4
    f32 airborne_input_timer;         // 0x11c8
    f32 f11cc;                        // 0x11cc
    f32 f11d0;                        // 0x11d0
    f32 communicate_blend;            // 0x11d4
    f32 weapon_scale;                 // 0x11d8
    f32 weapon_scale_rate;            // 0x11dc
    f32 sabre_collision_radius;       // 0x11e0
    f32 delayed_turn_timer;           // 0x11e4
    f32 combo_input_timer;            // 0x11e8
    u8 pad11ec[0x11f0 - 0x11ec];
    f32 f11f0; // 0x11f0

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    f32 f1208;              // 0x1208
    f32 f120c;              // 0x120c, PauseGame clears
    f32 jump_variant_timer; // 0x1210
    f32 jump_chain_timer;   // 0x1214
    u8 pad1218[0x1220 - 0x1218];
    f32 directional_seek_multiplier; // 0x1220
    f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
    f32 f1228;                       // 0x1228
    f32 fall_recovery_timer;         // 0x122c, UpdateLastSafePosition (saga name)
    f32 nearby_floor_distance;       // 0x1230
    f32 f1234;                       // 0x1234, PauseGame sets the toggle hold time
    f32 f1238;                       // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
    f32 fall_animation_timer;        // 0x123c
    f32 panel_delay;                 // 0x1240
    f32 fall_hover_height;           // 0x1244, UpdateLastSafePosition (saga name)
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250;                     // 0x1250
    f32 f1254;                     // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
    f32 thrust_effect_scale;       // 0x1258
    f32 takeover_timer;            // 0x125c
    f32 f1260;                     // 0x1260
    f32 f1264;                     // 0x1264
    f32 boundary_turn_timer;       // 0x1268
    f32 f126c;                     // 0x126c
    f32 f1270;                     // 0x1270
    f32 f1274;                     // 0x1274
    f32 powerup_time;              // 0x1278, > 0 grants every Player_Has* power
    f32 f127c;                     // 0x127c
    f32 f1280;                     // 0x1280
    f32 f1284;                     // 0x1284
    f32 f1288;                     // 0x1288
    nuvec_s reset_velocity;        // 0x128c, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;          // 0x1298
    GameObjectLight_s lights[2];   // 0x129c
    u16 delayed_turn_target_angle; // 0x12f4
    u16 force_heading;             // 0x12f6
    u16 current_input_angle;       // 0x12f8
    u16 previous_boundary_angle;   // 0x12fa
    i16 s12fc;                     // 0x12fc
    i16 alternate_animation;       // 0x12fe
    i16 s1300;                     // 0x1300
    i16 s1302;                     // 0x1302
    u16 movement_lean_angle;       // 0x1304
    u16 secondary_lean_angle;      // 0x1306
    u16 tertiary_lean_angle;       // 0x1308
    u16 looping_sfx;               // 0x130a

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0x1318 - 0x1314];
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 shot_flags;           // 0x131b
    u8 jump_variant_state;   // 0x131c
    u8 weapon_scale_state;   // 0x131d
    u8 sabre_flags;          // 0x131e
    u8 sabre_damage;         // 0x131f
    u8 pad1320[0x1321 - 0x1320];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
    u8 pad1323;
    u8 action_suppressed; // 0x1324
    u8 in_narrow_socket;  // 0x1325
    u8 pad1326[0x1327 - 0x1326];
    u8 attack_locator; // 0x1327
    u8 b1328;          // 0x1328
    u8 b1329;          // 0x1329
    u8 slam_effect;    // 0x132a
    u8 b132b;          // 0x132b
    u8 pad132c[0x132e - 0x132c];
    u16 lean_angle_132e; // 0x132e
    u8 pad1330[0x1334 - 0x1330];
    i8 blade; // 0x1334
    u8 pad1335[0x133c - 0x1335];
    f32 seek_scale133c; // 0x133c
    f32 turn_seek;      // 0x1340
    u8 pad1344[0x134c - 0x1344];
    char *p134c; // 0x134c
    void *p1350; // 0x1350
    u8 pad1354[0x135c - 0x1354];
    f32 f135c; // 0x135c
    u8 pad1360[0x1364 - 0x1360];
    nuvec_s aim_target;                      // 0x1364, EngageBlowup
    nuvec_s previous_script_target_position; // 0x1370
    void *movement_spline;                   // 0x137c
    u8 pad1380[0x1383 - 0x1380];
    u8 movement_spline_finished; // 0x1383
    u8 pad1384[0x139c - 0x1384];
    nuvec_s movement_spline_offset;    // 0x139c
    f32 movement_spline_lateral_speed; // 0x13a8
    u8 pad13ac[0x13b8 - 0x13ac];
    GameObject_s *fire_target13b8;    // 0x13b8, Action_FollowDirection
    GameObject_s *takeover_target;    // 0x13bc
    void *tag_callback;               // 0x13c0
    nuvec_s *context_target_position; // 0x13c4
    u64 mask13c8;                     // 0x13c8, bit per object (RemoveGameObject)
    u64 mask13d0;                     // 0x13d0, bit per object (RemoveGameObject)
    GameObject_s *alert_target;       // 0x13d8, Action_SetSide clears
    f32 alert_target_timer;           // 0x13dc
    f32 current_speed_mul;            // 0x13e0
    f32 f13e4;                        // 0x13e4
    u8 pad13e8[0x13ec - 0x13e8];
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
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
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

    u32 u1428;                                 // 0x1428
    u32 invulnerable_except;                   // 0x142c, Action_SetInvulnerable hit-type mask
    u32 flags1430;                             // 0x1430
    f32 big_jump_height;                       // 0x1434
    f32 offscreen_time;                        // 0x1438
    struct AILOCATOR_s *doomed_escape_locator; // 0x143c
    nuvec_s target_velocity;                   // 0x1440
    nuvec_s surface_normal;                    // 0x144c
    u8 pad1458[0x1464 - 0x1458];
    nuvec_s facing_direction; // 0x1464
    u8 pad1470[0x150c - 0x1470];
    nuvec_s *p150c;            // 0x150c
    nuvec_s v1510;             // 0x1510
    f32 f151c;                 // 0x151c
    f32 f1520;                 // 0x1520
    f32 bottom1524;            // 0x1524, GetTopBot
    f32 top1528;               // 0x1528, GetTopBot
    f32 f152c;                 // 0x152c, AddGameObject: 1
    f32 f1530;                 // 0x1530
    f32 f1534;                 // 0x1534
    f32 collision_y_scale;     // 0x1538, GetTopBot
    f32 f153c;                 // 0x153c, ResetAIOverrideCharacter: 0
    f32 death_delay;           // 0x1540
    f32 f1544;                 // 0x1544, ResetAIOverrideCharacter: 0
    f32 f1548;                 // 0x1548, AddGameObject: 2000000
    f32 flicker_time;          // 0x154c
    f32 camera_distance;       // 0x1550, GameObjectToCameraDistances
    f32 shadow_opacity;        // 0x1554
    f32 shadow_radius;         // 0x1558
    f32 hover_height_override; // 0x155c
    f32 scale_override;        // 0x1560
    f32 terrain_impact_speed;  // 0x1564
    f32 anim_speed_mul;        // 0x1568
    u8 pad156c[0x1570 - 0x156c];
    f32 fall_acceleration_timer; // 0x1570
    void *hat;                   // 0x1574, LoseHat clears it
    void *p1578;                 // 0x1578
    CABLE_s *cable157c;          // 0x157c

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    };

    u32 u1584; // 0x1584, AddGameObject: 1
    u8 pad1588[0x1590 - 0x1588];
    u8 b1590;              // 0x1590
    u8 b1591;              // 0x1591
    u8 route_start_index;  // 0x1592
    u8 b1593;              // 0x1593, counts up to g_unk0093ae6c
    u32 shadow_joint_mask; // 0x1594
    u8 pad1598[0x159c - 0x1598];
    i16 terrain_contact_mask;    // 0x159c
    u16 shadow_pitch;            // 0x159e
    u16 shadow_roll;             // 0x15a0
    u16 surface_pitch;           // 0x15a2
    u16 surface_roll;            // 0x15a4
    u16 tilt_target_pitch;       // 0x15a6
    u16 tilt_target_roll;        // 0x15a8
    u16 previous_movement_angle; // 0x15aa
    i16 s15ac;                   // 0x15ac
    u8 b15ae;                    // 0x15ae
    u8 b15af;                    // 0x15af
    i16 character_id;            // 0x15b0
    i16 route_character_id;      // 0x15b2
    i16 route_item_index;        // 0x15b4
    i16 room;                    // 0x15b6, PortalGameObject
    i16 s15b8;                   // 0x15b8, platform id compared with LevSafePlatID
    i16 excluded_platform_id;    // 0x15ba
    i16 platform_id;             // 0x15bc, -1 = none (PlatOnOff index)
    u8 ai_frame_event;           // 0x15be
    u8 dont_draw_frames;         // 0x15bf
    u8 contact_count;            // 0x15c0
    u8 b15c1;                    // 0x15c1, GameObjectDimensions
    u8 b15c2;                    // 0x15c2, AddGameObject: 2
    u8 reflection_enabled;       // 0x15c3
    u8 reflection_active;        // 0x15c4
    u8 b15c5;                    // 0x15c5
    u8 hitpoints;                // 0x15c6, max
    i8 current_hp;               // 0x15c7
    u8 b15c8;                    // 0x15c8
    u8 attack_override;          // 0x15c9, Action_AttackOpponent
    u8 b15ca;                    // 0x15ca, ResetPlayerAI: 0
    u8 b15cb;                    // 0x15cb
    u8 b15cc;                    // 0x15cc
    u8 route_search_index;       // 0x15cd
    i16 safe_platform_id;        // 0x15ce, SetToLastSafePos: -1 = none
    u32 u15d0;                   // 0x15d0
    f32 f15d4;                   // 0x15d4
    u8 pad15d8[0x15e8 - 0x15d8];
    GameObject_s *opponent;      // 0x15e8, Action_SetOpponent
    GameObject_s *last_attacker; // 0x15ec, Condition_BeenHitBy
    u8 pad15f0[0x15f4 - 0x15f0];
    void *p15f4; // 0x15f4
    u8 pad15f8[0x15fc - 0x15f8];
    void *p15fc;   // 0x15fc
    i16 bolt_type; // 0x1600
    u8 pad1602[0x1604 - 0x1602];
    f32 ai_elapsed_time;                // 0x1604
    nuvec_s saved_position;             // 0x1608
    f32 f1614;                          // 0x1614
    struct GIZFORCE_s *gizforce_target; // 0x1618
    struct GIZDIG_s *dig;               // 0x161c
    u8 pad1620[0x1624 - 0x1620];
    void *gizforce_target_object;              // 0x1624
    struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
    i16 s162c;                                 // 0x162c
    u8 pad162e[0x1634 - 0x162e];
    i16 weapon_anim; // 0x1634
    u8 pad1636[0x1638 - 0x1636];
    i16 shoot_anim; // 0x1638
    u8 pad163a[0x1640 - 0x163a];
    i16 jump_animation; // 0x1640
    i16 land_animation; // 0x1642
    u8 pad1644[0x1648 - 0x1644];
};

extern "C" GameObject_s *Player[8];
void FUN_005f7430(WORLDINFO_s *world, DOOR_s *door, struct GameObject_s *object, i32 mode);
void MenuReset(void);
extern "C" void ResumeGame(i32 play_sound);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern "C" void BackupMenu(void);

extern i32 g_unk00933c08;

// Same layout as LEVELDATA_s, but the name Hub_ActivateDoorMenu mangles.
struct HIDOORLEVEL_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xab - 0x68];
    i8 area_index; // 0xab
};

extern LEVELDATA *NewLData;
extern i32 g_unk00933cc0;
extern i32 g_unk00960548;
typedef struct MISSIONDATA_s MISSIONDATA;
typedef struct MISSIONSYS_s MISSIONSYS;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane);
typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object);
extern DoorCheckCallback g_unk00acb074;
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, struct GameObject_s *object, i32 mode);

void Doors_Check(WORLDINFO_s *world, GameObject_s *object);

// from lb1 gameapi/doors_unk.cpp
void FUN_005f7c70(MENU_s *menu) {
    if (menu->confirm != 0) {
        DOOR_s *door = &WORLD->doors[menu->selected_row - menu->first_row];
        if (door->flags & 0x20) {
            if (Paused != 0 && pause_i_pad != -1 && Player[pause_i_pad] != NULL) {
                FUN_005f7430(WORLD, door, Player[pause_i_pad], 1);
                MenuReset();
                ResumeGame(0);
            } else {
                GameAudio_PlaySfx(0x3b, NULL, 0, 0);
            }
        } else {
            FUN_005f7430(WORLD, door, NULL, 1);
        }
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

// from lb1 gameapi/unk_005d4570.cpp
void FUN_005f7d30(char *input, char *output) {
    char token[256];
    char expanded[64];

    *output = '\0';
    while (*input != '\0') {
        i32 token_length;
        if (*input == '[') {
            token[0] = *input;
            token_length = 1;
            while (input[token_length] != '\0' && input[token_length] != ']') {
                token[token_length] = input[token_length];
                ++token_length;
            }
            if (input[token_length] != '\0') {
                token[token_length++] = ']';
                token[token_length] = '\0';
                token_length = NuStrLen(token);
                if (token_length > 0 && Text_ExpandButtonString(token, expanded) != 0) {
                    char *character = expanded;
                    while (*character != '\0') {
                        *output = *character;
                        output[1] = '\0';
                        ++character;
                        ++output;
                    }
                    NuStrCat(output, expanded);
                    input += token_length;
                    continue;
                }
            }
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        } else {
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        }
    }
    *output = '\0';
}

// from saga-pc legoapi/hint.cpp
i32 Hint_CurrentId(void) {
    return hintsys.active_hint != NULL ? hintsys.active_hint->id : -1;
}

HINT *Hint_FindHint(i32 id) {
    HINT *h;
    if (id != -1) {
        h = hintsys.hints;
        if (h != NULL) {
            while (h->id != -1) {
                if (h->id == id) {
                    return h;
                }
                h++;
            }
        }
    }
    return NULL;
}

extern HINT *g_unk00acce9c;
extern "C" char **TTab;

i32 Hint_isAvailable(i32 id) {
    HINT *h;
    if (g_unk00acce9c == NULL || g_unk00acce9c->id != id) {
        if (id >= 0 && TTab[id] != NULL) {
            h = Hint_FindHint(id);
            if (h != NULL && h->unknown_15[1] == 0 && !(h->cooldown > 0.0f)) {
                return 1;
            }
        }
    }
    return 0;
}

extern i32 g_unk00acce98;

u32 Hint_isComplete(i32 id) {
    if (g_unk00acce98 != 0) {
        HINT *h = Hint_FindHint(id);
        if (h != NULL) {
            return ((u8 *)h)[0x16];
        }
    }
    return 0;
}

unsigned int Unk_GetByte16_005f7f30(const unsigned char *p) {
    return p[0x16];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/hint.cpp
extern "C" void HintSys_Dismiss(void) {
    hintsys.state = 2;
    hintsys.display_elapsed = 0.0f;
    hintsys.active_hint = NULL;
}

// from saga-pc legoapi/hint.cpp
extern void *g_unk00acce94;
extern i32 g_unk00acce98, g_unk00accea4, g_unk00accea8;
extern u8 g_unk00accea1;
extern f32 g_unk00acceac;

// from saga-pc legoapi/hint.cpp
void RegisterWithHintSys(void (*draw_fn)(HINT *, i32), HINT *hints, u32 *save_bits, i32 save_word_count) {
    hintsys.display_elapsed = 0.0f;
    hintsys.draw_fn = draw_fn;
    hintsys.hints = hints;
    hintsys.save_bits = save_bits;
    hintsys.save_word_count = save_word_count;
    hintsys.state = 2;
    hintsys.active_hint = NULL;
}

extern "C" void Hint_CancelCurrent(void) {
    HINT *hint = hintsys.active_hint;
    if (hint != NULL) {
        if (hint->display_duration != 0.0f && (f64)hint->display_duration - 0.5 > hintsys.display_elapsed) {
            hintsys.display_elapsed = (f32)((f64)hint->display_duration - 0.5);
        }
        hint->cooldown = 0.0f;
    }
}

// from saga-pc legoapi/hint.cpp
void Hint_Reset(void) {
    HINT *hint = hintsys.hints;
    if (hint == NULL) {
        return;
    }
    while (hint->id != -1) {
        hint->cooldown = 0.0f;
        ++hint;
    }
    hintsys.display_elapsed = 0.0f;
    hintsys.state = 2;
    hintsys.alpha = 0.0f;
    hintsys.active_hint = NULL;
}

struct HintEnt005f8060 {
    i16 id;
    char pad2[0x12];
    i16 f14;
    u8 f16;
    char pad17[5];
};

void Hint_ResetHint(i32 hint_id, i32 reset_completed) {
    HintEnt005f8060 *hint = (HintEnt005f8060 *)g_unk00acce98;
    if (hint == 0) {
        return;
    }
    while (hint->id != -1) {
        if (hint->id == hint_id) {
            if (reset_completed == 1) {
                hint->f16 = 0;
            }
            g_unk00acceac = 0.0f;
            return;
        }
        ++hint;
    }
}

void Unk_005f8060() {
    HintEnt005f8060 *e = (HintEnt005f8060 *)g_unk00acce98;
    g_unk009c3080 = 0;
    g_unk009c307c = 0;
    if (e != 0) {
        while (e->id != -1) {
            e->f16 = 0;
            e->f14 = 0;
            e++;
        }
    }
}

struct HintEnt005f80a0 {
    i16 id;
    u8 b2_0 : 1;
    u8 b2_1 : 1;
    char pad3[0x11];
    i16 f14;
    u8 f16;
    char pad17[5];
};

void Unk_005f80a0() {
    HintEnt005f80a0 *e = (HintEnt005f80a0 *)g_unk00acce98;
    g_unk009c3080 = 0;
    g_unk009c307c = 0;
    if (e != 0) {
        while (e->id != -1) {
            e->b2_1 = 0;
            e->f16 = 0;
            e->f14 = 0;
            e++;
        }
    }
}

// from saga-pc legoapi/hint.cpp
extern "C" void Hint_SaveBits(i32 index, i32 set) {
    i32 word = index / 32;
    if (word < hintsys.save_word_count) {
        if (set == 1) {
            hintsys.save_bits[word] |= 1 << (index & 31);
        } else {
            hintsys.save_bits[word] &= ~(1 << (index & 31));
        }
    }
}

// from saga-pc legoapi/hint.cpp
void Hint_SaveGameState(HINT *hint) {
    HINT *candidate;
    i32 index;
    if (hintsys.hints == NULL || hintsys.save_bits == NULL) {
        return;
    }
    for (candidate = hintsys.hints, index = 0; candidate->id != -1; ++candidate, ++index) {
        if ((u16)candidate->id == (u16)hint->id) {
            if (index / 32 < hintsys.save_word_count) {
                hintsys.save_bits[index / 32] |= 1u << (index & 31);
            }
            return;
        }
    }
}

// from saga-pc legoapi/hint.cpp
void Hint_SaveAllGameState(void) {
    HINT *hint = hintsys.hints;
    i32 index;
    if (hint == NULL || hintsys.save_bits == NULL) {
        return;
    }
    for (index = 0; hint->id != -1; ++hint, ++index) {
        if (((u8 *)hint)[0x16]) {
            Hint_SaveBits(index, 1);
        } else {
            Hint_SaveBits(index, 0);
        }
    }
}

void Unk_005f8210() {
    HintEnt005f8060 *e = (HintEnt005f8060 *)g_unk00acce98;
    if (e != 0 && g_unk00accea4 != 0) {
        i32 i = 0;
        while (e->id != -1) {
            i32 word = i / 32;
            if (word >= g_unk00accea8) {
                break;
            }
            e->f16 = (((u32 *)g_unk00accea4)[word] & (1 << (i % 32))) != 0;
            e++;
            i++;
        }
    }
}

// from saga-pc legoapi/hint.cpp
void Hint_Draw(i32 viewport) {
    if (hintsys.active_hint != NULL && g_unk00acce94 != NULL) {
        ((void (*)(HINT *, i32))g_unk00acce94)(hintsys.active_hint, viewport);
    }
}

void Hint_SetHint(HINT *, i32, i32);

extern float g_unk00acceb0;

void Unk_ClearHintFloat_005f82a0(void) {
    g_unk00acceb0 = 0.0f;
}

struct Unk5f82b0Hint {
    char pad0[2];
    u8 flags;
    char pad3[0x9];
    f32 repeat_delay;
    char pad10[4];
    u16 count;
    u8 completed;
    char pad17;
    f32 cooldown;
};

extern f32 g_unk00acceb0;

struct Sellb1x005d5150 {
    char pad0[2];
    char kind;
    char pad1;
    void *p;
};

// write it here

void Hint_SetHint(Unk5f82b0Hint *h, i32 force, i32 arg3) {
    if (g_unk00acce9c != NULL && (Unk5f82b0Hint *)g_unk00acce9c == h) {
        return;
    }
    if (h != NULL) {
        if (force == 0) {
            if (h->completed != 0 && arg3 == 0) {
                return;
            }
            if (h->cooldown > 0.0f) {
                return;
            }
        }
        g_unk00acceb0 = g_unk00acceac = 0.0f;
    } else {
        g_unk00acce9c = NULL;
        return;
    }
    g_unk00acce9c = (HINT *)h;
    if (force == 0) {
        h->count += 1;
        if (h->flags & 1) {
            h->completed = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
    i32 r;
    do {
        r = qrand() / 0x4000;
    } while (r == g_unk00accea1);
    g_unk00accea1 = (u8)r;
    g_unk00acceb0 = 0.0f;
    h->cooldown = h->repeat_delay;
}

// from saga-pc legoapi/hint.cpp
extern "C" void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
    HINT *hint;
    if (hintsys.active_hint != NULL && hintsys.active_hint->id == hint_id) {
        return;
    }
    if (hint_id < 0 || TTab[hint_id] == NULL) {
        hintsys.active_hint = NULL;
        return;
    }
    hint = Hint_FindHint(hint_id);
    if (hint != NULL) {
        Hint_SetHint(hint, force, allow_completed);
    }
}

struct Unk005f8400View {
    char pad[0x14];
    u16 f14;
    u8 f16;
};

extern "C" void Hint_SetComplete(i32 id) {
    if (id != -1) {
        Unk005f8400View *h = (Unk005f8400View *)Hint_FindHint(id);
        if (h != NULL && h->f16 == 0 && h->f14 != 0) {
            h->f16 = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
}

void Unk_005f8400(Unk005f8400View *h) {
    if (h != NULL && h->f16 == 0 && h->f14 != 0) {
        h->f16 = 1;
        Hint_SaveGameState((HINT *)h);
    }
}

WORLDINFO_s *WorldInfo_CurrentlyActive();
extern i32 MiniCutCam;
extern i32 SuperStory;
extern "C" i32 GetMenuID();

struct FADEINFO_s {
    i32 mask;  // 0x00
    f32 fade;  // 0x04
    f32 rate;  // 0x08
    i32 busy;  // 0x0c
    u32 flags; // 0x10
};
class FadeBase;

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
extern i32 (*g_unk00ace854)(void);
extern i32 ChallengeMode;
extern f32 g_unk00acc918;
extern f32 (*g_unk00acceb8)(void);
extern f32 FRAMETIME;
float SeekLinearF(float current, float target, float step);

// from lb1 gameapi/unk_005d4550.cpp
void FUN_005f8430(f32 elapsed) {
    i32 available = 1;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    HINT *hint;
    f32 target;
    f32 step;

    if (((struct HINT *)(*(struct HINTSYS *)&g_unk00acce98).draw_fn) == NULL) {
        return;
    }

    if (g_unk00936944 == 0 || CUTSTOPGAME != 0 || MiniCutCam == 1 || MiniCutCam == 2 || MiniCutCam == 3 || SuperStory != 0 ||
        BonusArea != 0 || (world->area != NULL && (world->area->flags & 0x104) != 0) || GetMenuID() != -1 || FadeSys.fade != 0.0f ||
        (world->area != NULL && (world->area->flags & 0x40) != 0 && g_unk00ace854 != NULL && g_unk00ace854() != 0)) {
        available = 0;
    }
    if (ChallengeMode != 0) {
        available = 0;
    } else if (Mission_Active(NULL) != NULL) {
        available = 0;
    } else if (g_unk00acc918 > 0.0f) {
        available = 0;
    }
    if (FadeSys.fade != 0.0f) {
        available = 0;
    }

    hint = ((struct HINT *)(*(struct HINTSYS *)&g_unk00acce98).draw_fn);
    while (hint->id != -1) {
        if ((*(struct HINTSYS *)&g_unk00acce98).hints != hint && hint->cooldown > 0.0f) {
            hint->cooldown -= elapsed;
        }
        if (available && (*(struct HINTSYS *)&g_unk00acce98).hints == NULL && hint->unknown_15[1] == 0 && hint->update_fn != NULL &&
            hint->update_fn(hint) != 0) {
            if (hint->cooldown > 0.0f || hint->unknown_15[1] == 1 ||
                ((world->current_level->flags & 0x1000000) != 0 && (hint->flags & 8) == 0)) {
                ++hint;
                continue;
            }
            Hint_SetHint(hint, 0, 0);
        }
        ++hint;
    }

    target = g_unk00acc918 > 0.0f ? 0.0f : (g_unk00acceb8 != NULL ? g_unk00acceb8() : 1.0f);
    step = FRAMETIME * 3.0;
    (*(struct HINTSYS *)&g_unk00acce98).display_elapsed = SeekLinearF((*(struct HINTSYS *)&g_unk00acce98).display_elapsed, target, step);
    hint = (*(struct HINTSYS *)&g_unk00acce98).hints;
    if (hint != NULL) {
        (*(f32 *)&(*(struct HINTSYS *)&g_unk00acce98).save_word_count) += elapsed;
        if (hint->display_duration > 0.0f && (*(f32 *)&(*(struct HINTSYS *)&g_unk00acce98).save_word_count) >= hint->display_duration) {
            (*(struct HINTSYS *)&g_unk00acce98).hints = NULL;
        }
    }
}
