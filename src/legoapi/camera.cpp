// legoapi/camera.cpp: from saga-pc's file of that name.
#include <new>
#include "gameapi/edtools/edui.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern gamecamera_s g_unk00a90d70;

extern "C" {
    struct gamecamera_s *GameCam = &g_unk00a90d70;
}
static i32 g_unk00933030 = 10;
static i32 g_unk00933034 = 15;

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
struct SndRec {
    char pad0[0x68];
    u16 flags;
    char pad6a[0x184 - 0x6a];
};

struct SndBank {
    SndRec *recs;
};

struct SndInst {
    char pad0[1];
    i8 slot;
    char pad2[0x2c - 2];
    f32 f2c;
};

struct NARROWSOCKEXCEPTION_597b20 {
    const char *level_name; // 0x0
    i16 level_index;        // 0x4
    i16 sock_index;         // 0x6
    f32 start_distance;     // 0x8
    f32 end_distance;       // 0xc
};

extern NARROWSOCKEXCEPTION_597b20 *NarrowSockException_597b20;

// from lb1 nu2api/nusound/nusound3_include_unk.cpp
static i32 NarrowSockPositionAllowed(SndBank *system, SndInst *position, i32 level_index) {
    NARROWSOCKEXCEPTION_597b20 *exception;
    NARROWSOCKEXCEPTION_597b20 *list;
    if (system == 0 || position->slot == -1) {
        return 0;
    }
    if ((system->recs[position->slot].flags & 0x800) == 0) {
        return 0;
    }
    list = NarrowSockException_597b20;
    if (list != 0) {
        for (exception = list; exception->level_name != 0; ++exception) {
            if (exception->level_index == -1 || exception->level_index != level_index || position->slot != exception->sock_index) {
                continue;
            }
            if (position->f2c >= exception->start_distance && position->f2c <= exception->end_distance) {
                return 0;
            }
        }
    }
    return 1;
}

i32 Unk_InlineUser_00597b20(SndBank *system, SndInst *position, i32 level_index) {
    return NarrowSockPositionAllowed(system, position, level_index);
}

struct nugscn_s;
struct GIZMOSYS_s;
struct GIZMOBLOWUP_s;
struct AISYS_s;
struct GIZTORPMACHINESYS_s;
struct Unk_WorldInfo5220;
struct LEVEL_OBJECT_RUNTIME_s;
struct SndRec;

typedef struct LEVELDATA_s_597ba0 {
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
} LEVELDATA_597ba0;

struct WORLDINFO_s_597ba0 {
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
    struct LEVELDATA_s_597ba0 *current_level; // 0x12c
    struct AREADATA_s *area;                  // 0x130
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

extern i32 disable_narrow_socks;

struct NarrowSockObj {
    u8 pad0[0x1fc];
    u8 flags_1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player_index; // 0x24c
    u8 pad24d[0x870 - 0x24d];
    SndInst sock_position; // 0x870
};

// from lb1 nu2api/nusound/nusound3_include_unk.cpp
i32 FUN_00597ba0(u8 *obj, SndBank *system, i32 level_index) {
    NarrowSockObj *object = (NarrowSockObj *)obj;
    NarrowSockObj *other = 0;
    if (((*(WORLDINFO_s_597ba0 **)&WORLD)->current_level->flags & 0x200000) == 0 && VehicleArea == 0) {
        return 0;
    }
    if (disable_narrow_socks != 0) {
        return 0;
    }
    if (object->player_index != -1) {
        if ((object->flags_1fc & 0x80) != 0) {
            if (object == (NarrowSockObj *)((u8 **)Player)[0]) {
                other = (NarrowSockObj *)((u8 **)Player)[1];
            } else if (object == (NarrowSockObj *)((u8 **)Player)[1]) {
                other = (NarrowSockObj *)((u8 **)Player)[0];
            }
            if (other != 0 && (other->flags_1fc & 0x80) != 0 && !NarrowSockPositionAllowed(system, &other->sock_position, level_index)) {
                return 0;
            }
        }
        if (NarrowSockPositionAllowed(system, &object->sock_position, level_index)) {
            return 1;
        }
    }
    return 0;
}

struct CamResetLevel {
    u8 pad0[0xdb];
    u8 b0db;
    u8 b0dc;
};

struct CamResetWorld {
    u8 pad0[0x12c];
    CamResetLevel *level;
};

extern void CamResetFloats_005a1720(GAMECAMERA *cam);
extern void FUN_005f8790(void);

// from lb1 nu2api/nusound/nusound3_include_unk.cpp
void GameCam_Reset(GAMECAMERA *cam_) {
    GAMECAMERA *cam = cam_;
    if (cam == 0) {
        cam = GameCam;
    }
    cam->judder_time = 0.0f;
    cam->previous_mode = -1;
    cam->shake_amplitude = 0.0f;
    cam->mode = -1;
    cam->shake_intensity = 0.0f;
    cam->sock_position.segment = -1;
    cam->shake_decay = 0.0f;
    cam->sock_position.sock_index = -1;
    cam->shake_freq = 1.0f;
    cam->blend_duration = 0.0f;
    cam->blend_time = 0.0f;
    ObstacleCamSpl = 0;
    MiniCutCam = 0;
    cam->position_seek = (f32)((CamResetWorld *)WORLD)->level->b0db;
    cam->angle_seek = (f32)((CamResetWorld *)WORLD)->level->b0dc;
    cam->seek_override = 0;
    cam->pullback = 0.0f;
    cam->pullback_target = 0.0f;
    cam->lateral = 0.0f;
    cam->lateral_target = 0.0f;
    *(f32 *)((u8 *)cam + 0x214) = 0.0f;
    *(f32 *)((u8 *)cam + 0x218) = 0.0f;
    *(f32 *)((u8 *)cam + 0x20c) = 0.0f;
    *(f32 *)((u8 *)cam + 0x210) = 0.0f;
    *(f32 *)((u8 *)cam + 0x204) = 0.0f;
    *(f32 *)((u8 *)cam + 0x208) = 0.0f;
    FUN_005f8790();
}

void Unk_00597eb0(void) {
}

void Unk_00597ec0(void) {
}

static f32 LegoapiCameraFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *source) {
    union {
        f32 value;
        u32 bits;
    } magnitude;

    f32 distance;
    f32 maximum_distance;
    if (camera == NULL) {
        camera = GameCam;
    }
    magnitude.value = LegoapiCameraFabs(amount);
    if (magnitude.value > camera->judder_time) {
        if (source != NULL) {
            distance = NuVecDist(&camera->position, source, NULL);
            maximum_distance = (f32)WORLD->current_level->reflection_range;
            if (distance < maximum_distance) {
                magnitude.value *= (maximum_distance - distance) / maximum_distance;
                if (magnitude.value > camera->judder_time) {
                    camera->judder_duration = magnitude.value;
                    camera->judder_time = magnitude.value;
                    if (amount < 0.0f) {
                        camera->judder_reverse = 1;
                    } else {
                        camera->judder_reverse = 0;
                    }
                }
            }
        } else {
            camera->judder_duration = magnitude.value;
            camera->judder_time = magnitude.value;
            if (amount < 0.0f) {
                camera->judder_reverse = 1;
            } else {
                camera->judder_reverse = 0;
            }
        }
        camera->judder_axis = (u8)axis;
    }
}

f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 curve, i32 mode) {
    if (camera == NULL) {
        camera = GameCam;
    }
    if (!(duration > 0.0f) || camera->mode == GAMECAM_MODE_NONE) {
        return;
    }
    camera->blend_start_pitch = camera->desired_pitch;
    camera->blend_curve = curve;
    camera->blend_time = 0.0f;
    camera->blend_duration = duration;
    camera->blend_start_yaw = camera->desired_yaw;
    camera->blend_start_roll = camera->desired_roll;
    camera->blend_mode = mode != 0 ? 2 : 1;
    camera->previous_camera_mode = camera->previous_mode;
    camera->blend_start_position = camera->desired_position;
    camera->blend_start_target = camera->target;
    camera->blend_end_position = camera->desired_position;
    camera->reset_blend = 1;
    camera->blend_end_target = camera->target;
}

u16 GameCam_GetAdjustedYRot(GAMECAMERA *camera) {
    if (camera == NULL) {
        camera = GameCam;
    }
    return (u16)(camera->input_yaw + (u16)camera->adjusted_yaw_offset);
}

void GameCam_HitRoll(void) {
    f32 amount = qrand() < 0x8000 ? -0.25f : 0.25f;
    GameCam_Judder(GameCam, amount, 2, NULL);
}

static NARROWSOCKEXCEPTION *NarrowSockException = 0;

void NarrowSockExceptions_Init(NARROWSOCKEXCEPTION *exceptions) {
    i32 level_index;
    if (exceptions == NULL) {
        return;
    }
    NarrowSockException = exceptions;
    for (; exceptions->level_name != NULL; ++exceptions) {
        Level_FindByName(exceptions->level_name, &level_index);
        exceptions->level_index = level_index;
    }
}

void GameCam_HitJudder(void) {
    f32 amount = VehicleArea != 0 ? -0.3f : -0.2f;
    if (qrand() < 0x8000) {
        amount = -amount;
    }
    GameCam_Judder(GameCam, amount, qrand() / 0x5556, NULL);
}

extern "C" NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f}, {0.85f, 0.85f, 1.0f}, {-0.85f, -0.85f, 1.0f}, {0.85f, -0.85f, 1.0f}};
extern "C" f32 PP_dist = 5.0f;
extern "C" f32 GameCamShakeRadius = 0.1f;
extern "C" f32 GameCamShakeRetarget = 0.025f;
extern "C" f32 GameCamShakeDirSeek = 10.0f;
extern "C" f32 GameCamShakeOffsetSeek = 2.0f;

void GameCam_ResetLookRot(GAMECAMERA *camera) {
    if (camera == NULL) {
        camera = GameCam;
    }
    camera->adjusted_pitch_offset = 0.0f;
    camera->adjusted_yaw_offset = 0.0f;
    camera->look_pitch = 0.0f;
    camera->look_yaw = 0.0f;
    camera->look_pitch_target = 0.0f;
    camera->look_yaw_target = 0.0f;
}

extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern u32 g_unk00933148;
extern u32 g_unk0093314c;

struct CameraPlayer {
    u8 pad0[0x1fc];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x1114 - 0x200];
    GAMEPAD *pad; // 0x1114
};

extern i32 (*g_unk00a90d68)(CameraPlayer *object);

// from lb1 gameapi/unk_005a16e0.cpp
void FUN_00596f10(GAMECAMERA *camera) {
    GAMECAMERA *cam = camera;
    if (cam == NULL) {
        cam = GameCam;
    }
    cam->look_pitch_target = 0.0f;
    cam->look_yaw_target = 0.0f;
    if (MiniCutCam == 0) {
        f32 n = 0.0f;
        for (i32 i = 0; i < 2; i++) {
            CameraPlayer *object = (CameraPlayer *)Player[i];
            if (object != NULL && (object->flags1fc & 0x80) && object->pad->bound_pad != NULL) {
                f32 xv;
                f32 yv;
                i32 mode = 1;
                if (g_unk00a90d68 != NULL) {
                    mode = g_unk00a90d68(object);
                }
                if (mode == 2) {
                    GAMEPAD *pad = ((CameraPlayer *)Player[i])->pad;
                    if (pad->input_mode == 1) {
                        u32 held = pad->buttons_held;
                        u32 m = held & (g_unk00933148 | g_unk0093314c);
                        if (m == g_unk00933148) {
                            xv = -1.0f;
                        } else if (m == g_unk0093314c) {
                            xv = 1.0f;
                        } else {
                            xv = 0.0f;
                        }
                        m = held & (GAMEPAD_DUP | GAMEPAD_DDOWN);
                        if (m == GAMEPAD_DUP) {
                            yv = -1.0f;
                        } else if (m == GAMEPAD_DDOWN) {
                            yv = 1.0f;
                        } else {
                            yv = 0.0f;
                        }
                    } else {
                        xv = (f32)(((CameraPlayer *)Player[i])->pad->bound_pad->analog_left_x - 127.5);
                        xv = xv * (1.0f / 127.5f);
                        yv = (f32)(((CameraPlayer *)Player[i])->pad->bound_pad->analog_left_y - 127.5);
                        yv = yv * (1.0f / 127.5f);
                    }
                    LEVELDATA_s_597ba0 *level = ((WORLDINFO_s_597ba0 *)WORLD)->current_level;
                    cam->look_pitch_target = (f32)((g_unk00933030 << 16) / 360) * yv * level->cam_look_rot_mul_x + cam->look_pitch_target;
                    cam->look_yaw_target = (f32)((g_unk00933034 << 16) / 360) * xv * level->cam_look_rot_mul_y + cam->look_yaw_target;
                    n = n + 1.0;
                } else if (mode == 1) {
                    FRAME_PAD *raw = ((CameraPlayer *)Player[i])->pad->bound_pad;
                    xv = (f32)(raw->analog_right_x - 127.5);
                    xv = xv * (1.0f / 127.5f);
                    yv = (f32)(raw->analog_right_y - 127.5);
                    yv = yv * (1.0f / 127.5f);
                    LEVELDATA_s_597ba0 *level = ((WORLDINFO_s_597ba0 *)WORLD)->current_level;
                    cam->look_pitch_target = yv * (f32)((g_unk00933030 << 16) / 360) * level->cam_look_rot_mul_x + cam->look_pitch_target;
                    cam->look_yaw_target = (f32)((g_unk00933034 << 16) / 360) * xv * level->cam_look_rot_mul_y + cam->look_yaw_target;
                    n = n + 1.0;
                }
            }
            if (n > 1.0f) {
                f32 inv = 1.0f / n;
                cam->look_pitch_target = cam->look_pitch_target * inv;
                cam->look_yaw_target = cam->look_yaw_target * inv;
            }
        }
    }
    cam->look_pitch = SeekLinearF(cam->look_pitch, cam->look_pitch_target, ((g_unk00933030 << 16) / 360) * FRAMETIME * 2.0f);
    cam->look_yaw = SeekLinearF(cam->look_yaw, cam->look_yaw_target, ((g_unk00933034 << 16) / 360) * FRAMETIME * 2.0f);
    cam->adjusted_pitch_offset = SeekValF(cam->adjusted_pitch_offset, cam->look_pitch, 3.0f);
    cam->adjusted_yaw_offset = SeekValF(cam->adjusted_yaw_offset, cam->look_yaw, 3.0f);
}

typedef struct PLAY_CORNER {
    NUVEC near_point;
    NUVEC far_point;
} PLAY_CORNER;

static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
    NUVEC first_edge;
    NUVEC second_edge;
    plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
    plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
    plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
    NuVecSub(&first_edge, b, a);
    NuVecSub(&second_edge, c, a);
    NuVecCross(&plane->normal, &first_edge, &second_edge);
    NuVecNorm(&plane->normal, &plane->normal);
}

i32 PlayPlanesUseRenderMtx = 0;

void MakePlayPlanes(GAMECAMERA *camera) {
    NUVEC ray;
    PLAY_CORNER corners[4];
    i32 i;
    for (i = 0; i < 4; i++) {
        ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
        ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
        ray.z = PlayPlaneCorners[i].z;
        NuVecMtxRotate(&ray, &ray, PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx : &camera->target_mtx);
        NuVecAdd(&corners[i].near_point, &ray, &camera->position);
        NuVecNorm(&ray, &ray);
        corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
        corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
        corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
    }
    // Plane order is near, left, right, top, bottom, far.
    MakePlayPlane(&PlayPlane[1], &corners[0].near_point, &corners[0].far_point, &corners[2].far_point, &corners[2].near_point);
    MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point, &corners[3].near_point, &corners[3].far_point);
    MakePlayPlane(&PlayPlane[3], &corners[0].near_point, &corners[1].near_point, &corners[1].far_point, &corners[0].far_point);
    MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point, &corners[3].far_point, &corners[3].near_point);
    MakePlayPlane(&PlayPlane[0], &corners[0].near_point, &corners[2].near_point, &corners[3].near_point, &corners[1].near_point);
    MakePlayPlane(&PlayPlane[5], &corners[0].far_point, &corners[1].far_point, &corners[3].far_point, &corners[2].far_point);
}

extern "C" void GameCam_NewShake(GAMECAMERA *camera, f32 intensity, f32 decay, f32 freq) {
    if (camera == NULL) {
        camera = GameCam;
    }
    camera->shake_intensity = intensity;
    camera->shake_decay = decay;
    camera->shake_freq = freq;
}

void GameCam_UpdateShake(GAMECAMERA *camera, f32 ambient_amount) {
    NUVEC offset;
    f32 amount;
    f32 rate;
    if (camera == NULL) {
        camera = GameCam;
    }
    if (camera->shake_decay > 0.0f) {
        camera->shake_decay -= FRAMETIME;
    }
    if (camera->shake_decay > 0.0f) {
        amount = camera->shake_intensity;
    } else {
        amount = ambient_amount > 0.0f ? ambient_amount : 0.0f;
    }
    camera->shake_amplitude = SeekLinearF(camera->shake_amplitude, amount, FRAMETIME * 2.0f);
    if (NuVecDistSqr(&camera->shake_direction, &camera->shake_target, NULL) < GameCamShakeRetarget * GameCamShakeRetarget) {
        camera->shake_target.x = 0.0f;
        camera->shake_target.y = qrand() * (1.0f / 65535.0f) * GameCamShakeRadius;
        camera->shake_target.z = 0.0f;
        NuVecRotateZ(&camera->shake_target, &camera->shake_target, qrand());
        camera->shake_target.x *= 4.0f / 3.0f;
    }
    rate = GameCamShakeDirSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeDirSeek * camera->shake_freq;
    }
    SeekVec(&camera->shake_direction, &camera->shake_direction, &camera->shake_target, rate);
    rate = GameCamShakeOffsetSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeOffsetSeek * camera->shake_freq;
    }
    SeekVec(&camera->shake_offset, &camera->shake_offset, &camera->shake_direction, rate);
    NuVecScale(&offset, &camera->shake_offset, camera->shake_amplitude);
    NuMtxPreRotateX(&camera->render_mtx, (i32)(offset.y / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
    NuMtxPreRotateY(&camera->render_mtx, (i32)(offset.x / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
}

void CentreTwoPlayerCamera(NUVEC *center, NUVEC *player_a, NUVEC *player_b, NUVEC *reference) {
    f32 distances[2];
    f32 blend;
    distances[0] = NuVecDist(reference, player_a, NULL);
    distances[1] = NuVecDist(reference, player_b, NULL);
    blend = distances[0] / (distances[1] + distances[0]);
    center->x = (player_b->x - player_a->x) * blend + player_a->x;
    center->y = (player_b->y - player_a->y) * blend + player_a->y;
    center->z = (player_b->z - player_a->z) * blend + player_a->z;
}

static void SetCameraEffectMatrix(void) {
    NUMTX effect_matrix;
    NUVEC scale;
    scale.x = 0.5f;
    scale.y = 0.5f;
    scale.z = 0.5f;
    NuMtxInvR(&effect_matrix, &global_camera.mtx);
    NuMtxScale(&effect_matrix, &scale);
    effect_matrix.m30 = 0.5f;
    effect_matrix.m31 = 0.5f;
    effect_matrix.m32 = 0.0f;
    effect_matrix.m33 = 1.0f;
    effect_matrix.m23 = 0.0f;
    effect_matrix.m13 = 0.0f;
    effect_matrix.m03 = 0.0f;
    NuRndrSetFxMtx(&effect_matrix);
}

/* The specular light both in the PC lighting state and in the pixel shader constants; NULL turns a part off. */
static void CameraSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        PCGlobalLightingState.specular_direction = *direction;
        PCGlobalLightingState.specular_direction_missing = 0;
    } else {
        PCGlobalLightingState.specular_direction_missing = 1;
    }
    if (intensity != NULL) {
        PCGlobalLightingState.specular_intensity = *intensity;
        PCGlobalLightingState.specular_intensity_present = 1;
    } else {
        PCGlobalLightingState.specular_intensity_present = 0;
    }
    NuRndrSetSpecularLightPS(direction, intensity);
}

void SetCameraMatrices(void) {
    CameraSetSpecularLight(NULL, NULL);
    SetCameraEffectMatrix();
}
