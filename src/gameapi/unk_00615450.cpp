// gameapi/unk_00615450.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include <string.h>

// TCS layout, from saga-pc legoapi/menus/screens/store.h

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {       // size 0x18
    struct COLLECTID *list; // 0x00
    u16 count_x;            // 0x04
    u16 count_y;            // 0x06
    void *unknown_8;        // 0x08
    void *field_c;          // 0x0c
    f32 unknown_10;         // 0x10
    f32 unknown_14;         // 0x14
};

struct CollectEntry_s {
    i16 id;
    char pad2[0x1c - 2];
};

struct GCDataView_s {
    char pad0[0x13c];
    u32 f13c;
    char pad140[0x1c8 - 0x140];
    i16 s1c8;
    char pad1ca[0x240 - 0x1ca];
};

// GLOBAL: LEGOINDY 0x00ad1744
static CollectEntry_s *g_unk00ad1744;
extern GCDataView_s *GCDataList;

struct CollectCfg_s {
    i16 id;        // 0x00
    u8 type;       // 0x02
    u8 area_index; // 0x03
    i32 price;     // 0x04
    u8 flags;      // 0x08, bit0 debug, bit1 buy, bit2 counts
    u8 pad9;
    u16 gold_bricks;     // 0x0a
    char cheat_code[16]; // 0x0c
};

struct Unklb1x_640_420View {
    CollectEntry_s *list; // 0x00
    u16 count_x;          // 0x04
    u16 count_y;          // 0x06
    void *p8;             // 0x08
    void *pc;             // 0x0c
    f32 f10;              // 0x10
    u16 w14;              // 0x14
    u8 b16;               // 0x16
};

struct APICHARDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x48 - 8];
};

struct APICHARSYS_s {
    u8 pad0[0x20];
    APICHARDATA_s *char_data; // 0x20
};

struct CDATA48_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x48 - 8];
};

// GLOBAL: LEGOINDY 0x00ace978
extern CDATA48_s *CDataList;

struct UnkCollectionlb1x_4f7_920 {
    COLLECTID *list; // 0x00
    u16 columns;     // 0x04
    u16 count;       // 0x06
    void *title;     // 0x08
    char *name;      // 0x0c
    f32 scale;       // 0x10
    u16 unlisted;    // 0x14
    u8 flags;        // 0x16
};

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOINDY 0x00615450
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
    i32 i;

    for (i = 0; i < collection->count_y; i++) {
        if (collection->list[i].id == id) {
            *x = ((float *)&collection->list[i].cheat_code[8])[0];
            *y = ((float *)&collection->list[i].cheat_code[8])[1];
            return;
        }
    }
}

struct Rec6 {
    char pad0[4];
    u8 b4;
    char pad5;
};

struct CompletionView {
    char pad0[2];
    u8 b2;
};

extern AREASAVE_s *Game_AreaSave;

i32 AreaFromMiniKitID(i32 minikitId);

// Not paired with a LIJ1 address: the functions here need it.
static inline i32 Unk_InList(i32 id) {
    if (id == -1 || g_unk00ad1744 == 0) {
        return -1;
    }
    return GCDataList[id].s1c8;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 Collection_Got(i32 id) {
    i32 result;
    i32 area;
    if ((CDataList[id].model_flags & 0x4000000) && (area = AreaFromMiniKitID(id)) != -1) {
        if (Game_AreaSave == 0 || Game_AreaSave[area].minikit_complete == 0) {
            return 0;
        }
        result = 2;
    } else {
        if (Game_CharacterSave != 0 && (Game_CharacterSave[id] & 1) == 0) {
            return 0;
        }
        result = 1;
    }
    if (Unk_InList(id) == -1) {
        return 0;
    }
    return result;
}

i32 AddToCollection(i32);

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOINDY 0x00615750
extern "C" void CollectAllCharacters(i32 only_story) {
    i32 i;

    for (i = 0; i < g_unk00ad1740; i++) {
        if (only_story == 0 || ((COLLECTID *)g_unk00ad1744)[i].type == 1) {
            AddToCollection(((COLLECTID *)g_unk00ad1744)[i].id);
        }
    }
}

struct Unk6157a0List {
    char *entries;
    char pad4[2];
    u16 count;
};

// FUNCTION: LEGOINDY 0x006157a0
i32 FUN_006157a0(Unk6157a0List *list, u32 mask, u32 value, i16 *out, i32 *first, i32 *second, i32 unused) {
    i32 n = 0;
    if (first != NULL) {
        *first = -1;
    }
    if (second != NULL) {
        *second = -1;
    }
    for (i32 i = 0; i < list->count; i++) {
        i32 id = *(i16 *)(list->entries + i * 0x1c);
        if ((*(u32 *)((char *)CDataList + id * 0x48 + 4) & mask) == value && Collection_Got(id) != 0) {
            if (out != NULL) {
                out[n] = (i16)id;
            }
            n++;
            if (first != NULL) {
                if (*first == -1) {
                    *first = id;
                } else if (second != NULL && *second == -1) {
                    *second = id;
                }
            }
        }
    }
    if (out != NULL) {
        out[n] = -1;
    }
    return n;
}

struct PC_DEVICE_BACKEND {
    f32 GetActiveAspect();
};

struct Unk00640b80Collection {
    COLLECTID *list;
    u16 columns; // 0x04
    u16 count;   // 0x06
    u8 pad8[0x14 - 0x8];
    u16 layout_count; // 0x14
};

typedef struct GIZMOPICKUP { // size 0x2c
    char name[8];            // 0x00
    NUVEC position;          // 0x08

    union { // size 0x2
        u8 type_flags[2];

        struct {             // size 0x2
            u8 type_code;    // 0x14
            u8 config_flags; // 0x15
        };
    }; // 0x14

    u8 model_variant; // 0x16

    union { // size 0x1
        u8 flags;

        struct {                         // size 0x1
            u8 state_active : 1;         // 0x17:0
            u8 state_enabled : 1;        // 0x17:1
            u8 state_visible : 1;        // 0x17:2
            u8 state_collected : 1;      // 0x17:3
            u8 state_drawn : 1;          // 0x17:4
            u8 state_draw_visible : 1;   // 0x17:5
            u8 state_alternate_type : 1; // 0x17:6
            u8 state_activated : 1;      // 0x17:7
        };
    }; // 0x17

    u8 activation_group; // 0x18
    u8 unknown_19[3];    // 0x19
    f32 floor;           // 0x1c
    u16 shadow_x;        // 0x20
    u16 shadow_z;        // 0x22

    union { // size 0x1
        i8 room;
        u8 collected;
    }; // 0x24

    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
} GIZMOPICKUP;

/* The record of the gizmo's type, one member per type. */
typedef struct gizmo_s { // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    i16 user_index; // 0x4
    u8 type_id;     // 0x6
    u8 unknown_07;  // 0x7
} GIZMO;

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

struct AREADATA_s;
struct GIZMOSYS_s;
struct Unk_WorldInfo5220;
struct LEVEL_OBJECT_RUNTIME_s;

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

extern struct nugscn_s;

extern struct GIZMOBLOWUP_s;

extern struct AISYS_s;

extern struct GIZTORPMACHINESYS_s;

struct WORLDINFO_s {
    u8 pad0[0x80];
    char config_file[0x84]; // 0x80
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    i32 config_count;       // 0x10c
    u8 pad1[0x114 - 0x110];
    i32 i114; // 0x114, nonzero: Game_Exit dumps this world
    u8 pad118[0x11c - 0x118];
    u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
    u8 pad11d[0x120 - 0x11d];
    i32 level_idx; // 0x120
    i32 i124;      // 0x124, SuperCounter_AreaCheck area
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    u8 pad1b[0x138 - 0x134];
    void *p138; // 0x138
    u8 pad2[0x140 - 0x13c];
    nugscn_s *scn140; // 0x140
    u8 pad3[0x148 - 0x144];
    nugscn_s *scn148; // 0x148
    u8 pad4[0x2964 - 0x14c];
    void *terrain;                       // 0x2964
    struct GAMEANIMSYS_s *game_anim_sys; // 0x2968
    u8 pad296c[0x2974 - 0x296c];
    i32 i2974; // 0x2974
    u8 pad5[0x29cc - 0x2978];
    struct SOCKSYS_s *sock_sys;                // 0x29cc
    struct Unk_WorldApiObjSys *api_object_sys; // 0x29d0, APIOBJECTSYS_s
    u8 pad5x[0x2ad8 - 0x29d4];
    u8 *p2ad8;     // 0x2ad8, one byte per portal room (GizObstacles_Draw)
    i32 page_pp;   // 0x2adc
    i32 page_part; // 0x2ae0
    u8 pad5a[0x2aec - 0x2ae4];
    void *burnset;      // 0x2aec
    void *cutscene_sys; // 0x2af0
    void *rtl_set;      // 0x2af4
    u8 pad5c[0x2b04 - 0x2af8];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2b04, saga name
    u8 pad6[0x2b0c - 0x2b08];
    GIZMOSYS_s *gizmoSys2b0c; // 0x2b0c
    void *p2b10;              // 0x2b10
    u8 pad7[0x2bec - 0x2b14];
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bec
    u8 pad7b[0x2bf8 - 0x2bf0];
    AISYS_s *aiSys2bf8;                           // 0x2bf8
    i32 processor_count;                          // 0x2bfc
    u8 processors[0x4780 - 0x2c00];               // 0x2c00, 0xdc-byte LEVELSCRIPTPROCESS
    void *ai_path_cnx_control_sys;                // 0x4780
    void *ai_path_cnx_helper_sys;                 // 0x4784
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x4788
    u8 pad478c[0x4790 - 0x478c];
    struct TELEPORT_s *teleports; // 0x4790
    i32 teleport_count;           // 0x4794
    struct ZIPUP_s *zipups;       // 0x4798
    i32 zipup_count;              // 0x479c
    struct TUBE_s *tubes;         // 0x47a0
    i32 tube_count;               // 0x47a4
    u8 pad47a8[0x47b4 - 0x47a8];
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;         // 0x47b4
    struct GIZBUILDITSYS_s *giz_buildit_sys;           // 0x47b8
    struct GIZFORCESYS_s *giz_force_sys;               // 0x47bc
    struct GIZDIGSYS_s *giz_dig_sys;                   // 0x47c0
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x47c4
    i32 equivalent_group_count;                        // 0x47c8
    u8 pad47cc[0x47d0 - 0x47cc];
    struct PUSHBLOCK_s *pushblocks; // 0x47d0
    i32 pushblock_count;            // 0x47d4
    u8 pad47d8[0x47f4 - 0x47d8];
    struct SPINNER_s *spinners;       // 0x47f4
    i32 spinner_count;                // 0x47f8
    void *spinner_pool;               // 0x47fc
    struct GRABBERSYS_s *grabber_sys; // 0x4800
    u8 pad4804[0x4808 - 0x4804];
    struct RIPPLEEFFECT_s *ripple_effects; // 0x4808
    i32 ripple_effect_count;               // 0x480c
    i32 ripple_effect_indices[2];          // 0x4810
    struct sGizFlockSys *gizflock_sys;     // 0x4818
    u8 pad8b1[0x51a8 - 0x481c];
    struct FADER_s *faders; // 0x51a8
    i32 fader_count;        // 0x51ac
    u8 pad8b2[0x51bc - 0x51b0];
    struct PORTALDOOR_s *portal_doors; // 0x51bc
    i32 portal_door_count;             // 0x51c0
    u8 pad51c4[0x51cc - 0x51c4];
    struct TIGHTROPE_s *tightropes;     // 0x51cc
    i32 tightrope_count;                // 0x51d0
    struct SIGNAL_s *signals;           // 0x51d4
    i32 signal_count;                   // 0x51d8
    struct LEVER_s *levers;             // 0x51dc
    i32 lever_count;                    // 0x51e0
    struct GIZPANELSYS_s *gizpanel_sys; // 0x51e4
    u8 pad51e8[0x51ec - 0x51e8];
    struct TECHNO_s *technos;                     // 0x51ec
    i32 techno_count;                             // 0x51f0
    struct GRAPPLE_s *grapples;                   // 0x51f4
    i32 grapple_count;                            // 0x51f8
    struct SHARD_s *shards;                       // 0x51fc
    i32 shard_count;                              // 0x5200
    struct WHIPPER_s *whippers;                   // 0x5204
    i32 whipper_count;                            // 0x5208
    struct ATTRACTO_s *attractos;                 // 0x520c
    i32 attracto_count;                           // 0x5210
    struct LEDGE_s *ledges;                       // 0x5214
    i32 ledge_count;                              // 0x5218
    struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x521c
    Unk_WorldInfo5220 *p5220;                     // 0x5220
    i32 gizmo_blowup_type_count;                  // 0x5224
    i32 gizmo_blowup_count;                       // 0x5228
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x522c
    GIZMOBLOWUP_s *gizmo_blowups;                 // 0x5230
    u8 pad5234[0x5250 - 0x5234];
    struct numtx_s *gizmo_blowup_mtx_buffer; // 0x5250
    u8 pad5254[0x5258 - 0x5254];
    i32 gizmo_blowup_extra_types;                     // 0x5258
    f32 f525c;                                        // 0x525c
    struct MINICUT_s *minicuts;                       // 0x5260
    struct MINICUTPART_s *minicut_parts;              // 0x5264
    i32 minicut_count;                                // 0x5268
    struct GIZTIMER_s *giz_timers;                    // 0x526c
    i32 giz_timer_count;                              // 0x5270
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x5274, saga name
    struct GIZRANDOMSYS_s *giz_randoms;               // 0x5278
    struct GIZSPECIALSYS_s *giz_special_sys;          // 0x527c
    struct GAMEANTINODESYS_s *game_antinode_sys;      // 0x5280
    struct EDGIZSHADOW_s *shadow_editor;              // 0x5284
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;          // 0x5288
    u8 pad528c[0x52f8 - 0x528c];
    struct PLUGSYS_s *plug_sys;     // 0x52f8
    struct PUZZLESYS_s *puzzle_sys; // 0x52fc
    u8 pad5300[0x53b0 - 0x5300];
    void *shop;
    u8 pad53b4[0x53c8 - 0x53b4]; // TCS's layout; LIJ1's WorldInfo[] stride is 0x5330
};

// from lb1 gameapi/unk_00616130.cpp
struct GIZMOPICKUPSYS_s_616130 {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0x8 - 0x4];
    u16 count; // 0x08
    u8 pada;
    i8 type_b; // 0x0b
    i8 type_c; // 0x0c
    i8 type_d; // 0x0d
    i8 type_e; // 0x0e
};

// from lb1 gameapi/unk_00616130.cpp
// FUNCTION: LEGOINDY 0x00616130
static i32 FindPickupTypeIndex(u8 type_code) {
    i32 index;
    for (index = 0; index < (*(GIZMOPICKUPSYS_s_616130 **)&GizmoPickupSys)->count; ++index) {
        if ((u8)(*(GIZMOPICKUPSYS_s_616130 **)&GizmoPickupSys)->types[index].code == type_code) {
            return index;
        }
    }
    return 0;
}

void Unk_InlineUser_00616130(u8 *codes, i32 *out) {
    out[0] = FindPickupTypeIndex(codes[0]);
    out[1] = FindPickupTypeIndex(codes[1]);
}

// FUNCTION: LEGOINDY 0x00616710
i32 GizmoPickups_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return (u16)world->current_level->max_pickups;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00616790
char *GizmoPickup_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((Unk_WorldInfo5220Entry *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x006167a0
extern "C" i32 GizmoPickup_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    return (gizmo->pickup->flags >> 3) & 1;
}

char *GizmoPickup_OutputName = "Collected";

// FUNCTION: LEGOINDY 0x006167c0
extern "C" char *GizmoPickup_GetOutputName(GIZMO *gizmo, i32 output) {
    return GizmoPickup_OutputName;
}

// FUNCTION: LEGOINDY 0x006167d0
extern "C" i32 GizmoPickup_GetNumOutputs(GIZMO *unused) {
    return 1;
}

void *GizmoBufferAlloc(VARIPTR *, VARIPTR *, u32);

// FUNCTION: LEGOINDY 0x00616930
extern "C" void *GizmoPickups_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
    return GizmoBufferAlloc(buffer, end, 0x100);
}

typedef struct {       // size 0x100
    u32 collected[16]; // 0x00
    u32 enabled[16];   // 0x40
    u32 visible[16];   // 0x80
    u32 reserved[16];  // 0xc0
} PICKUP_PROGRESS;

// FUNCTION: LEGOINDY 0x00616950
extern "C" void GizmoPickups_ClearProgress(void *owner, void *progress_ptr) {
    PICKUP_PROGRESS *progress = (PICKUP_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->reserved, 0, sizeof(progress->reserved));
}

// FUNCTION: LEGOINDY 0x00616c90
extern "C" void GizmoPickup_SetVisibility(GIZMO *gizmo, i32 visible) {
    GIZMOPICKUP *pickup;
    if (gizmo != NULL) {
        pickup = (GIZMOPICKUP *)gizmo->object;
        pickup->state_visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x00616fd0
extern "C" NUVEC *GizmoPickup_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &gizmo->pickup->position;
}

// FUNCTION: LEGOINDY 0x00617250
i32 GizmoPickup_BeenTurnedOn(GIZMOPICKUP *pickup) {
    return pickup != NULL ? pickup->flags >> 7 : 0;
}
