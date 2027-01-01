#pragma once
// WORLDINFO_s: only fields with evidence.

#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"

struct nugscn_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct AISYS_s;
struct AILOCATOR_s;
struct GAMECAMERA_s;
struct GIZTORPMACHINESYS_s;

// 0x2c-byte entries of the list at WORLDINFO_s+0x5220.
struct Unk_WorldInfo5220Entry { // GIZMOPICKUP_s
    char name[8];               // 0x00
    nuvec_s position;           // 0x08
    char type_code;             // 0x14
    u8 b15;                     // 0x15, bit 1: add as a gizmo
    u8 b16;

    union {
        struct {
            u8 state_bit0 : 1;  // 0x17
            u8 enabled : 1;     // bit 1
            u8 visible : 1;     // bit 2
            u8 collected : 1;   // bit 3
            u8 state_bits4 : 3; //
            u8 activated : 1;   // bit 7
        };

        u8 state; // 0x17
    };

    u8 pad18[0x1c - 0x18];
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

// One per level object (0x10 bytes), after saga's LEVEL_OBJECT_RUNTIME: a
// special handle, then what the loader adds. Indexed by level-object id.
struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c, saga name
    u8 active;            // 0x0e, nonzero: the level has this object
    u8 pad0f;
};

struct WORLDINFO_s { // size 0x5330, the stride of WorldInfo[]
    u8 pad0[0x80];
    char config_file[0x80]; // 0x80
    variptr_u buffer_start;
    variptr_u buf104;    // 0x104
    variptr_u bufEnd108; // 0x108
    i32 config_count;    // 0x10c
    i32 f110;
    i32 i114; // 0x114, nonzero: Game_Exit dumps this world
    u8 pad118[0x11c - 0x118];
    u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
    u8 pad11d[0x120 - 0x11d];
    i32 level_idx; // 0x120
    i32 i124;      // 0x124, SuperCounter_AreaCheck area
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    struct LEVELPROGRESS_s *level_progress;
    void *p138;                  // 0x138
    struct APIDEBRISSYS_s *p13c; // 0x13c
    nugscn_s *scn140;            // 0x140
    struct nugscn_s *scn144;
    nugscn_s *scn148; // 0x148
    u8 pad14c[0x164 - 0x14c];
    u8 scene_progress[10240];
    void *terrain;                       // 0x2964
    struct GAMEANIMSYS_s *game_anim_sys; // 0x2968
    u32 terrain_buffer_used;
    u32 u2970;
    i32 i2974; // 0x2974
    void *icons_scene;
    u8 minikit[0x18];
    struct CHARSCENE_s *character_scenes;
    struct MINIKIT **minikits;
    struct SOCKSYS_s *sock_sys;                // 0x299c
    struct Unk_WorldApiObjSys *api_object_sys; // 0x29a0, APIOBJECTSYS_s
    u8 pad5x[0x2aa8 - 0x29a4];
    u8 *p2ad8;     // 0x2aa8, one byte per portal room (GizObstacles_Draw)
    i32 page_pp;   // 0x2aac
    i32 page_part; // 0x2ab0
    u8 pad2ab4[0x2ab8 - 0x2ab4];
    i32 page_grass;
    void *burnset;      // 0x2abc
    void *cutscene_sys; // 0x2ac0
    void *rtl_set;      // 0x2ac4
    i32 rtl_direction_id;
    struct nuvec_s *rtl_direction;
    LEVEL_OBJECT_RUNTIME_s *lev_objs;    // 0x2ad0, saga name
    struct nugspline_s **camera_splines; // 0x2ad4
    GIZMOSYS_s *gizmoSys2b0c;            // 0x2ad8
    void *p2b10;                         // 0x2adc
    u8 pad7[0x2bb8 - 0x2ae0];
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bb8
    struct HubMiniKit *hub_minikits;
    i32 i2bc0;
    AISYS_s *aiSys2bf8;                           // 0x2bc4
    i32 processor_count;                          // 0x2bc8
    u8 processors[0x474c - 0x2bcc];               // 0x2bcc, 0xdc-byte LEVELSCRIPTPROCESS
    void *ai_path_cnx_control_sys;                // 0x474c
    void *ai_path_cnx_helper_sys;                 // 0x4750
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x4754
    struct climb_system_s *climb_sys;
    struct TELEPORT_s *teleports; // 0x475c
    i32 teleport_count;           // 0x4760
    struct ZIPUP_s *zipups;       // 0x4764
    i32 zipup_count;              // 0x4768
    struct TUBE_s *tubes;         // 0x476c
    i32 tube_count;               // 0x4770
    u8 pad4774[0x477c - 0x4774];
    struct DOOR_s *start_door;                         // 0x477c
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;         // 0x4780
    struct GIZBUILDITSYS_s *giz_buildit_sys;           // 0x4784
    struct GIZFORCESYS_s *giz_force_sys;               // 0x4788
    struct GIZDIGSYS_s *giz_dig_sys;                   // 0x478c
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x4790
    i32 equivalent_group_count;                        // 0x4794
    struct GIZTURRETSYS_s *giz_turret_sys;
    struct PUSHBLOCK_s *pushblocks; // 0x479c
    i32 pushblock_count;            // 0x47a0
    u8 pad47d8[0x47c0 - 0x47a4];
    struct SPINNER_s *spinners;       // 0x47c0
    i32 spinner_count;                // 0x47c4
    void *spinner_pool;               // 0x47c8
    struct GRABBERSYS_s *grabber_sys; // 0x47cc
    u8 pad4804[0x47d4 - 0x47d0];
    struct RIPPLEEFFECT_s *ripple_effects; // 0x47d4
    i32 ripple_effect_count;               // 0x47d8

    union {
        i32 ripple_effect_indices[2];

        struct {
            u8 pad47dc_47e0[0x4];
            i32 sabre_ripple_effect;
        };
    }; // 0x47dc
    struct sGizFlockSys *gizflock_sys; // 0x47e4
    u8 pad8b1[0x5138 - 0x47e8];
    struct FADER_s *faders; // 0x5138
    i32 fader_count;        // 0x513c
    u8 pad8b2[0x514c - 0x5140];
    struct PORTALDOOR_s *portal_doors; // 0x514c
    i32 portal_door_count;             // 0x5150
    struct level_sfx_pulse_prefix_s *pulses_sys;
    u8 pad5158[0x515c - 0x5158];
    struct TIGHTROPE_s *tightropes;     // 0x515c
    i32 tightrope_count;                // 0x5160
    struct SIGNAL_s *signals;           // 0x5164
    i32 signal_count;                   // 0x5168
    struct LEVER_s *levers;             // 0x516c
    i32 lever_count;                    // 0x5170
    struct GIZPANELSYS_s *gizpanel_sys; // 0x5174
    u8 pad51e8[0x517c - 0x5178];
    struct TECHNO_s *technos;                     // 0x517c
    i32 techno_count;                             // 0x5180
    struct GRAPPLE_s *grapples;                   // 0x5184
    i32 grapple_count;                            // 0x5188
    struct SHARD_s *shards;                       // 0x518c
    i32 shard_count;                              // 0x5190
    struct WHIPPER_s *whippers;                   // 0x5194
    i32 whipper_count;                            // 0x5198
    struct ATTRACTO_s *attractos;                 // 0x519c
    i32 attracto_count;                           // 0x51a0
    struct LEDGE_s *ledges;                       // 0x51a4
    i32 ledge_count;                              // 0x51a8
    struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x51ac
    Unk_WorldInfo5220 *p5220;                     // 0x51b0
    i32 gizmo_blowup_type_count;                  // 0x51b4
    i32 gizmo_blowup_count;                       // 0x51b8
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x51bc
    GIZMOBLOWUP_s *gizmo_blowups;                 // 0x51c0
    u8 pad5234[0x51e0 - 0x51c4];
    struct numtx_s *gizmo_blowup_mtx_buffer; // 0x51e0
    u8 pad5254[0x51e8 - 0x51e4];
    i32 gizmo_blowup_extra_types;                     // 0x51e8
    f32 f525c;                                        // 0x51ec
    struct MINICUT_s *minicuts;                       // 0x51f0
    struct MINICUTPART_s *minicut_parts;              // 0x51f4
    i32 minicut_count;                                // 0x51f8
    struct GIZTIMER_s *giz_timers;                    // 0x51fc
    i32 giz_timer_count;                              // 0x5200
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x5204, saga name
    struct GIZRANDOMSYS_s *giz_randoms;               // 0x5208
    struct GIZSPECIALSYS_s *giz_special_sys;          // 0x520c
    struct GAMEANTINODESYS_s *game_antinode_sys;      // 0x5210
    struct EDGIZSHADOW_s *shadow_editor;              // 0x5214
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;          // 0x5218
    struct RAILSYS_s *rail_sys;                       // 0x521c
    class BugPitLevel_0064ed50 *bug_pits;             // 0x5220
    u8 pad5224[0x5278 - 0x5224];
    struct TRAFFICANIMSYS_s *trafficanim_sys;
    struct BDSYS_s *bd_sys;
    struct PLUGSYS_s *plug_sys;     // 0x5280
    struct PUZZLESYS_s *puzzle_sys; // 0x5284
    struct Listlb1x00430f60 *f5288;
    u8 pad528c[0x5324 - 0x528c];
    struct Unk5f3600Set *f5324;
    struct vufnt_s *font; // 0x5328
    void *shop;           // 0x532c
};

extern "C" WORLDINFO_s *WORLD;
extern GAMECAMERA_s *g_unk00933024;
extern "C" i32 Text_Language; // language
extern i32 g_unk00a90cb8;

extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
extern "C" GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *wi, char *name);
extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);
extern "C" AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
