// legoapi/gizbuildit.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/startup_dats.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct buildit_reset_progress_s { // size 0x60
    u32 completed[2];                     // 0x00
    u32 active[2];                        // 0x08
    u32 visible[2];                       // 0x10
    u32 reward_released[2];               // 0x18
    u8 built_object_count[64];            // 0x20
} BUILDIT_RESET_PROGRESS;

extern "C" {}
extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x0060ef00
    i32 GizBuildIt_AtStart(GIZBUILDIT *buildit) {
        if (buildit != NULL && buildit->built_object_count == 0 && buildit->builders_active == 0) {
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0060ef20
    i32 GizBuildIt_AtEnd(void *buildit_pointer) {
        GIZBUILDIT *buildit = (GIZBUILDIT *)buildit_pointer;
        if (buildit != NULL && buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0060ef40
    void GizBuildIt_TurnOff(GIZBUILDIT *buildit) {
        if (buildit != NULL) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= ~2;
        }
    }
}

// FUNCTION: LEGOINDY 0x0060ef70
extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *buildit, GAMEOBJECT *player) {
    if (buildit->anim_object_count != 0) {
        i32 index = buildit->built_object_count;
        if (index >= buildit->anim_object_count) {
            index = buildit->anim_object_count - 1;
        }
        GIZBUILDITANIMDATA_s *data = buildit->anim_objects[index]->buildit_data;
        SetHeadTarget(player, &data->start_mtx.translation, 0, 2.0f, 1.0f, 2.0f);
    }
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0060f630
    void GizBuildItPushAwayFromStart(GAMEOBJECT *player, GIZBUILDIT *buildit) {
        GIZBUILDITANIMDATA_s *data;
        GAMEANIMOBJ *object;
        NUVEC maximum = v000;
        NUVEC minimum = v000;
        NUVEC start_position;
        NUVEC centre;
        NUVEC radius_centre;
        NUVEC player_position;
        NUVEC position;
        f32 radius;
        f32 nearest_distance;
        f32 dx;
        f32 dz;
        f32 distance;
        i32 nearest = 0;
        i32 i;
        if (player == NULL || buildit == NULL || buildit->anim_set == NULL || buildit->anim_object_count == 0) {
            return;
        }
        minimum.x = 1.0e9f;
        minimum.z = 1.0e9f;
        player_position = player->collision_position;
        maximum.x = -1.0e9f;
        maximum.z = -1.0e9f;
        start_position = buildit->start_position;
        if (buildit->state_flags & 0x10) {
            nearest_distance = 1.0e9f;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - player_position.x;
                dz = position.z - player_position.z;
                distance = dz * dz + dx * dx;
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    centre = position;
                    nearest = i;
                }
            }
            object = buildit->anim_objects[nearest];
            NuSpecialGetBounds(&object->special, &minimum, &maximum);
            NuSpecialGetRadius(&object->special, &radius_centre, &radius);
        } else {
            centre = start_position;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - start_position.x;
                dz = position.z - start_position.z;
                if (!(maximum.x > dx)) {
                    maximum.x = dx;
                }
                if (!(maximum.z > dz)) {
                    maximum.z = dz;
                }
                if (!(minimum.x < dx)) {
                    minimum.x = dx;
                }
                if (!(minimum.z < dz)) {
                    minimum.z = dz;
                }
            }
            radius = maximum.z * maximum.z + maximum.x * maximum.x;
            radius = NuFsqrt(radius);
        }
        maximum.x += centre.x;
        maximum.z += centre.z;
        minimum.x += centre.x;
        minimum.z += centre.z;
        PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
    }

    // FUNCTION: LEGOINDY 0x006101b0
    void GizBuildIts_PostLoad(WORLDINFO *world, void *pointer) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            if (buildit->availability_flags & 0x80) {
                i32 type_id = GizmoBlowupGetTypeFromNameTableId(world, buildit->blowup_type);
                buildit->availability_flags &= ~0x80;
                buildit->blowup_type = (i16)type_id;
            }
        }
    }

    // FUNCTION: LEGOINDY 0x006102e0
    void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
        if (buildit != NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, visible);
            buildit->availability.visible = visible != 0;
        }
    }

    // FUNCTION: LEGOINDY 0x00610320
    void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
        GIZBUILDIT *buildit;
        if (gizmo == NULL) {
            return;
        }
        buildit = gizmo->buildit;
        if (buildit == NULL) {
            return;
        }
        GameAnimSet_SetVisibility(buildit->anim_set, visible);
        buildit->availability.visible = visible != 0;
    }

    // FUNCTION: LEGOINDY 0x00610360
    NUVEC *GizmoBuildit_GetPos(GIZMO *gizmo) {
        if (gizmo == NULL || gizmo->object == NULL) {
            return NULL;
        }
        return &gizmo->buildit->position;
    }

    // Not paired with a LIJ1 address: the functions here need it.
    void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO *world_ptr) {
        buildit->availability.active = 1;
        buildit->availability.visible = 1;
        buildit->availability.reward_released = 0;

        buildit->start_position = buildit->position = buildit->file_position;
        buildit->bounds_radius = NuTrigTable[0x3000];

        if (buildit->anim_set != NULL && buildit->anim_set->objects != NULL) {
            struct gameanimobj_s *object;
            f32 span;
            f32 span_z;
            NUVEC start_max;
            NUVEC start_min;
            NUVEC end_min;
            NUVEC end_max;
            start_min.x = end_min.x = 1000000000.0f;
            start_max.x = end_max.x = -1000000000.0f;
            start_min.y = end_min.y = 1000000000.0f;
            start_max.y = end_max.y = -1000000000.0f;
            start_min.z = end_min.z = 1000000000.0f;
            start_max.z = end_max.z = -1000000000.0f;

            for (object = buildit->anim_set->objects; object != NULL; object = object->next) {
                NUMTX evaluated;
                GIZBUILDITANIMDATA_s *data = object->buildit_data;
                memset(data, 0, sizeof(*data));

                EvalAnim(&object->special, object->start_frame, &evaluated, 1);
                data->start_mtx = evaluated;
                if (buildit->linked_buildit != NULL) {
                    data->start_mtx.m30 -= buildit->linked_buildit->file_position.x;
                    data->start_mtx.m31 -= buildit->linked_buildit->file_position.y;
                    data->start_mtx.m32 -= buildit->linked_buildit->file_position.z;
                    NuMtxRotateY(&data->start_mtx, buildit->linked_rotation);
                    data->start_mtx.m30 += buildit->file_position.x;
                    data->start_mtx.m31 += buildit->file_position.y;
                    data->start_mtx.m32 += buildit->file_position.z;
                    data->draw_mtx = data->start_mtx;
                }

                EvalAnim(&object->special, object->end_frame, &evaluated, 1);
                data->end_mtx = evaluated;
                if (buildit->linked_buildit != NULL) {
                    data->end_mtx.m30 -= buildit->linked_buildit->file_position.x;
                    data->end_mtx.m31 -= buildit->linked_buildit->file_position.y;
                    data->end_mtx.m32 -= buildit->linked_buildit->file_position.z;
                    NuMtxRotateY(&data->end_mtx, buildit->linked_rotation);
                    data->end_mtx.m30 += buildit->file_position.x;
                    data->end_mtx.m31 += buildit->file_position.y;
                    data->end_mtx.m32 += buildit->file_position.z;
                }

                if (data->start_mtx.m30 < start_min.x) {
                    start_min.x = data->start_mtx.m30;
                }
                if (data->start_mtx.m30 > start_max.x) {
                    start_max.x = data->start_mtx.m30;
                }
                if (data->start_mtx.m31 < start_min.y) {
                    start_min.y = data->start_mtx.m31;
                }
                if (data->start_mtx.m31 > start_max.y) {
                    start_max.y = data->start_mtx.m31;
                }
                if (data->start_mtx.m32 < start_min.z) {
                    start_min.z = data->start_mtx.m32;
                }
                if (data->start_mtx.m32 > start_max.z) {
                    start_max.z = data->start_mtx.m32;
                }

                if (data->end_mtx.m30 < end_min.x) {
                    end_min.x = data->end_mtx.m30;
                }
                if (data->end_mtx.m30 > end_max.x) {
                    end_max.x = data->end_mtx.m30;
                }
                if (data->end_mtx.m31 < end_min.y) {
                    end_min.y = data->end_mtx.m31;
                }
                if (data->end_mtx.m31 > end_max.y) {
                    end_max.y = data->end_mtx.m31;
                }
                if (data->end_mtx.m32 < end_min.z) {
                    end_min.z = data->end_mtx.m32;
                }
                if (data->end_mtx.m32 > end_max.z) {
                    end_max.z = data->end_mtx.m32;
                }

                data->wobble_time = 0.2f;
            }

            buildit->start_position.x = (start_min.x + start_max.x) * 0.5;
            buildit->start_position.y = (start_min.y + start_max.y) * 0.5;
            buildit->start_position.z = (start_min.z + start_max.z) * 0.5;
            span = start_max.x - start_min.x;
            span_z = start_max.z - start_min.z;
            if (span > span_z) {
                buildit->bounds_radius = span;
            } else {
                buildit->bounds_radius = span_z;
            }
            buildit->bounds_radius *= NuTrigTable[0x3000];
            buildit->position.x = (end_min.x + end_max.x) * 0.5;
            buildit->position.y = (end_min.y + end_max.y) * 0.5;
            buildit->position.z = (end_min.z + end_max.z) * 0.5;
        }

        if (buildit->wobble_parameter != 0) {
            buildit->state_flags |= GIZBUILDIT_STATE_ROTATING_WOBBLE;
        } else {
            buildit->state_flags &= (u16)(~GIZBUILDIT_STATE_ROTATING_WOBBLE);
        }
        buildit->build_state = GIZBUILDIT_BUILD_IDLE;
        buildit->built_object_count = 0;

        if (world_ptr != NULL) {
            WORLDINFO *world = world_ptr;
            buildit->room_index = world->current_gscn != NULL ? NuPortalWhichRoom(world->current_gscn, &buildit->file_position) : -1;
        }
    }

    // FUNCTION: LEGOINDY 0x00610780
    void GizBuildIts_Reset(WORLDINFO *world, void *system_pointer, void *progress_pointer) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        BUILDIT_RESET_PROGRESS *progress = (BUILDIT_RESET_PROGRESS *)progress_pointer;
        GIZBUILDIT *buildit = system->buildits;
        i32 index;
        for (index = 0; index < system->count; ++index, ++buildit) {
            GizBuildit_Reset(buildit, world);
            if (progress != NULL && index < 64) {
                i32 word = index / 32;
                u32 bit = 1u << (index & 31);
                buildit->build_state = (progress->completed[word] & bit) != 0 ? GIZBUILDIT_BUILD_BUILT : GIZBUILDIT_BUILD_IDLE;
                buildit->availability.visible = (progress->visible[word] & bit) != 0;
                buildit->availability.active = (progress->active[word] & bit) != 0;
                buildit->availability.reward_released = (progress->reward_released[word] & bit) != 0;
                buildit->built_object_count = progress->built_object_count[index];
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00610860
    void GizBuildIts_EarlyUpdate(void *world, void *pointer, f32 delta_time) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            buildit->availability_flags &= ~4;
            buildit->builders_active = 0;
        }
    }

    struct AREADATA_s;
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

    struct WORLDINFO_s_610bb0 {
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
        GIZMOSYS *gizmoSys2b0c; // 0x2b0c
        void *p2b10;            // 0x2b10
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

    extern struct GAMEANIMSYS_s;

    // from lb1 gameapi/unk_0060ec30.cpp
    struct LEVELDATA_s;
    struct nugscn_s;
    struct GIZMOBLOWUP_s;
    struct AISYS_s;
    struct GIZTORPMACHINESYS_s;
    struct Unk_WorldInfo5220;
    struct LEVEL_OBJECT_RUNTIME_s;
    struct GIZBUILDITSYS_s;
    struct GAMEANIMSYS_s;

    typedef struct AREADATA_s_6108a0 {
        char dir[0x40];           // 0x00
        char file[0x20];          // 0x40
        i16 levels[0xe];          // 0x60, level ids into LDataList
        u32 flags;                // 0x7c, bit 0x40: keep area models in cutscenes
        f32 object_scale;         // 0x80, ScaleGameObject's radius multiplier
        u8 index;                 // 0x84
        u8 level_count;           // 0x85
        u8 pad86[0x8c - 0x86];    // 0x86
        u16 challenge_trial_time; // 0x8c
        u8 episode_index;         // 0x8e, set by InitGameAfterConfig
        u8 area_index;            // 0x8f, its place in that episode
        u8 pad90[0x92 - 0x90];    // 0x90
        i16 minikit_id;           // 0x92
        u8 pad94[0x98 - 0x94];    // 0x94
        i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
        u8 pada0[0xbc - 0xa0];    // 0xa0
    } AREADATA_6108a0;

    struct WORLDINFO_s_6108a0 {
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
        struct AREADATA_s_6108a0 *area;    // 0x130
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
        GIZMOSYS *gizmoSys2b0c; // 0x2b0c
        void *p2b10;            // 0x2b10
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

    typedef struct GIZBUILDIT_s_6108a0 {
        char name[0x10];        // 0x00
        void *parts;            // 0x10
        void *p14;              // 0x14
        void *p18;              // 0x18
        nuvec_s v1c;            // 0x1c
        nuvec_s start_position; // 0x28
        nuvec_s position;       // 0x34
        f32 bounds_radius;      // 0x40
        f32 step_timer;         // 0x44
        f32 step_duration;      // 0x48
        f32 f4c;                // 0x4c
        f32 f50;                // 0x50
        f32 f54;                // 0x54
        i16 s58;                // 0x58
        u16 completion_score;   // 0x5a
        i16 s5c;                // 0x5c
        i16 s5e;                // 0x5e
        nuvec_s v60;            // 0x60
        f32 f6c;                // 0x6c
        u8 anim_object_count;   // 0x70
        u8 build_state;         // 0x71, 2 = complete
        u8 b72;                 // 0x72
        u8 built_object_count;  // 0x73
        u8 b74;                 // 0x74
        u8 b75;                 // 0x75

        union {
            struct {
                u8 b76_0 : 1;
                u8 turn_off_when_complete : 1; // 0x76 bit 1
            };

            u16 flags76; // 0x76
        };

        i16 s78;         // 0x78
        i16 room_index;  // 0x7a
        i16 s7c;         // 0x7c
        u16 active : 1;  // 0x7e
        u16 visible : 1; // 0x7e bit 1
        u16 b2 : 1;      // 0x7e bit 2
        u16 b3 : 1;
        u16 b4 : 1;
        u16 b5 : 1;
        u16 b6 : 1;
        u16 b7 : 1; // 0x7e bit 7, s7c needs resolving in PostLoad
        u16 b8 : 1;
        u16 b9 : 1; // 0x7e bit 9
    } GIZBUILDIT_6108a0;

    GIZBUILDIT_6108a0 *FUN_0060eeb0(WORLDINFO_s_6108a0 *world);

    struct Unk6108a0Obj {
        char pad0[0x16];
        u8 b16;
    };

    // from lb1 gameapi/unk_0060ec30.cpp
    // FUNCTION: LEGOINDY 0x006108a0
    i32 FUN_006108a0(Unk6108a0Obj *obj) {
        if (obj->b16 != 0) {
            return 0;
        }
        if ((*(WORLDINFO_s_6108a0 **)&WORLD)->area != NULL && ((*(WORLDINFO_s_6108a0 **)&WORLD)->area->flags & 0x40)) {
            return 0;
        }
        return FUN_0060eeb0(((WORLDINFO_s_6108a0 * (*)(void)) WorldInfo_CurrentlyActive)()) != NULL;
    }

    struct GameObject_s;
    struct AddPartParams;
    struct PART_s;
    int qrand(void);

    // PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
    struct PART_s {
        u8 pad0[0x30];
        nuvec_s pos; // 0x30
        u8 pad1[0x80 - 0x3c];
        nuvec_s v80; // 0x80
        u8 pad2[0xa4 - 0x8c];
        nuvec_s impact_position; // 0xa4
        nuvec_s impact_normal;   // 0xb0
        u8 pad2b[0xd4 - 0xbc];
        GameObject_s *objd4; // 0xd4
        u8 padd8[0xe0 - 0xd8];
        f32 radius; // 0xe0
        u8 pade4[0x100 - 0xe4];
        f32 f100; // 0x100, ThermalDetonator: beep while in (0, 1)
        u8 pad104[0x10c - 0x104];
        u32 flags10c; // 0x10c, KillPart: 0x20000 = owns debris
        u8 pad110[0x148 - 0x110];
        u32 flags148;         // 0x148
        void *source_special; // 0x14c

        struct {
            void *scene; // 0x150
            u32 pad[2];
        } special; // 0x150

        u8 pad15c[0x1c4 - 0x15c];
        void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
        u8 pad1c8[0x1d0 - 0x1c8];
        void (*stop_callback)(struct PART_s *part); // 0x1d0
        u8 pad1d4[0x1e0 - 0x1d4];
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
        u8 pad21a[0x22c - 0x21a];
        f32 reflection_height; // 0x22c
        u8 pad230[0x250 - 0x230];
    };

    typedef struct GIZBUILDIT_s_6108e0 {
        char name[0x10];        // 0x00
        void *parts;            // 0x10
        void *p14;              // 0x14
        void *p18;              // 0x18
        nuvec_s v1c;            // 0x1c
        nuvec_s start_position; // 0x28
        nuvec_s position;       // 0x34
        f32 bounds_radius;      // 0x40
        f32 step_timer;         // 0x44
        f32 step_duration;      // 0x48
        f32 f4c;                // 0x4c
        f32 f50;                // 0x50
        f32 f54;                // 0x54
        i16 s58;                // 0x58
        u16 completion_score;   // 0x5a
        i16 s5c;                // 0x5c
        i16 s5e;                // 0x5e
        nuvec_s v60;            // 0x60
        f32 f6c;                // 0x6c
        u8 anim_object_count;   // 0x70
        u8 build_state;         // 0x71, 2 = complete
        u8 b72;                 // 0x72
        u8 built_object_count;  // 0x73
        u8 b74;                 // 0x74
        u8 b75;                 // 0x75

        union {
            struct {
                u8 b76_0 : 1;
                u8 turn_off_when_complete : 1; // 0x76 bit 1
            };

            u16 flags76; // 0x76
        };

        i16 s78;         // 0x78
        i16 room_index;  // 0x7a
        i16 s7c;         // 0x7c
        u16 active : 1;  // 0x7e
        u16 visible : 1; // 0x7e bit 1
        u16 b2 : 1;      // 0x7e bit 2
        u16 b3 : 1;
        u16 b4 : 1;
        u16 b5 : 1;
        u16 b6 : 1;
        u16 b7 : 1; // 0x7e bit 7, s7c needs resolving in PostLoad
        u16 b8 : 1;
        u16 b9 : 1; // 0x7e bit 9
    } GIZBUILDIT_6108e0;

    struct KPAnimData {
        char pad0[0x40];
        numtx_s end_mtx;
    };

    struct KPObj {
        KPObj *next;
        u32 special;
        char pad8[0x24 - 8];
        KPAnimData *data;
    };

    struct KPAnimSet {
        char pad0[0x24];
        KPObj *objects;
    };

    struct KPAddPart {
        numtx_s *matrix;
        u32 pad4;
        nuvec_s *velocity;
        u32 padc[2];
        f32 start_radius;
        f32 end_radius;
        f32 gravity;
        u32 pad20;
        void *special;
        u32 pad28;
        u32 flags;
        u32 pad30[3];
        void *impact_fn;
        u32 pad40[(0x50 - 0x40) / 4];
        void *stop_fn;
        u32 pad54;
        void *draw_fn;
        u32 pad5c[(0x9c - 0x5c) / 4];
        f32 time_step;
        u32 pada0[(0xd4 - 0xa0) / 4];
        u8 flicker_flags;
        u8 padd5a;
        u8 padd5b;
        u8 padd5c;
    };

    struct KPPart {
        char pad0[0x100];
        f32 time_remaining;
    };

    extern KPAddPart Default_ADDPART;

    extern f32 FRAMETIME;

    PART_s *AddPart(AddPartParams *part);

    extern void PartStop_Flickerer(PART_s *part);

    extern "C" void PartDraw_Flickerer(void);

    extern "C" void PartImpact_Brick(void);

    // from lb1 gameapi/unk_0060ec30.cpp
    // FUNCTION: LEGOINDY 0x006108e0
    void GizBuildIt_KillParts(GIZBUILDIT *buildit_) {
        GIZBUILDIT_6108e0 *buildit = (GIZBUILDIT_6108e0 *)buildit_;
        nuvec_s velocity;
        KPObj *object;
        if (buildit == NULL) {
            return;
        }
        velocity = (*(nuvec_s *)&v000);
        if (buildit->parts == NULL) {
            return;
        }
        object = ((KPAnimSet *)buildit->parts)->objects;
        while (object != NULL) {
            KPPart *part;
            numtx_s matrix;
            KPAddPart params = Default_ADDPART;
            KPAnimData *data = object->data;
            matrix = data->end_mtx;
            params.matrix = &matrix;
            params.velocity = &velocity;
            params.special = &object->special;
            params.start_radius = 0.2f;
            params.end_radius = 0.2f;
            params.gravity = -4.0f;
            params.flags = 0x90;
            params.flicker_flags = 1;
            params.stop_fn = (void *)PartStop_Flickerer;
            params.draw_fn = (void *)PartDraw_Flickerer;
            params.impact_fn = (void *)PartImpact_Brick;
            params.time_step = FRAMETIME;
            part = (KPPart *)AddPart((AddPartParams *)&params);
            if (part != NULL) {
                part->time_remaining = qrand() * 1.5259021893143654e-05 * 2.0 + 7.0;
            }
            object = object->next;
        }
    }

    // FUNCTION: LEGOINDY 0x00610bb0
    i32 GizBuildIts_GetMaxGizmos(void *world_ptr) {
        WORLDINFO_s_610bb0 *world = (WORLDINFO_s_610bb0 *)world_ptr;
        if (world != NULL) {
            return world->current_level->max_buildits;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00610bd0
    void GizBuildIts_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
        GIZBUILDITSYS_s *s = (GIZBUILDITSYS_s *)data;
        i32 i;
        if (s == NULL) {
            return;
        }
        for (i = 0; i < s->count; ++i) {
            if (NuStrLen(s->buildits[i].name) != 0) {
                AddGizmo(giz, type, NULL, &s->buildits[i]);
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00610c30
    char *GizmoBuildit_GetGizmoName(GIZMO *gizmo) {
        return gizmo != NULL ? (char *)gizmo->object : NULL;
    }

    // FUNCTION: LEGOINDY 0x00610c40
    i32 GizmoBuildit_GetOutput(GIZMO *gizmo, i32 output_index, i32 force_read) {
        GIZBUILDIT *buildit = gizmo->buildit;
        if (((buildit->availability.visible && buildit->availability.active) || force_read != 0) &&
            buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00610c70
    char *GizmoBuildit_GetOutputName(GIZMO *gizmo, i32 output) {
        return "Finished";
    }

    // FUNCTION: LEGOINDY 0x00610c80
    i32 GizmoBuildit_GetNumOutputs(GIZMO *gizmo) {
        return 1;
    }

    // FUNCTION: LEGOINDY 0x00610c90
    void *GizBuildIts_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
        return GizmoBufferAlloc(buffer, end, 0x60);
    }

    // FUNCTION: LEGOINDY 0x00610cb0
    void GizBuildIts_ClearProgress(void *owner, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));
    }

    // FUNCTION: LEGOINDY 0x00610cf0
    void GizBuildIts_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        BUILD_PROGRESS_SYSTEM *system = (BUILD_PROGRESS_SYSTEM *)data;
        BUILD_PROGRESS_RECORD *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));

        record = system->records;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (record->build_state != 0) {
                progress->built[word] |= bit;
            }
            if (!(record->flags & 2)) {
                progress->visible[word] &= ~bit;
            }
            if (!(record->flags & 1)) {
                progress->enabled[word] &= ~bit;
            }
            if (record->flags & 0x200) {
                progress->completed[word] |= bit;
            }
            progress->object_count[index] = record->built_object_count;
        }
    }

    // FUNCTION: LEGOINDY 0x00610df0
    void GizBuildIt_Finish(GIZBUILDIT *buildit) {
        buildit->build_state = GIZBUILDIT_BUILD_BUILT;
        if ((buildit->state_flags & 2) != 0) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= (u16)~2u;
        }
        if (GizBuildIt_FinishFn != NULL) {
            GizBuildIt_FinishFn(buildit);
        }
    }

    // FUNCTION: LEGOINDY 0x00610e30
    void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GAMEOBJECT *player) {
        buildit->step_duration = 0.3f;
        if (player != NULL) {
            buildit->step_duration = (f64)0.3f / GizBuildItMul(player);
        }
        buildit->step_timer = buildit->step_duration;
    }
}

// FUNCTION: LEGOINDY 0x00611030
extern "C" void GizBuildIt_SetToEnd(GIZBUILDIT *buildit) {
    if (buildit == NULL) {
        return;
    }
    buildit->availability_flags |= 2;
    if (buildit->linked_buildit != NULL) {
        for (i32 i = 0; i < buildit->anim_object_count; ++i) {
            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
            data->draw_mtx = data->start_mtx;
        }
    } else {
        GameAnimSet_SetVisibility(buildit->anim_set, 1);
        GameAnimSet_JumpToEnd(buildit->anim_set);
        buildit->step_duration = 0.3f;
        buildit->step_timer = 0.3f;
    }
    buildit->built_object_count = 0;
    if (buildit->anim_set != NULL) {
        buildit->built_object_count = buildit->anim_object_count;
    }
    buildit->availability_flags &= ~4U;
    buildit->builders_active = 0;
    buildit->build_state = 2;
    if ((buildit->state_flags & 2) != 0) {
        if (buildit->linked_buildit == NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, 0);
        }
        buildit->availability_flags &= ~2U;
    }
    if (GizBuildIt_FinishFn != NULL) {
        GizBuildIt_FinishFn(buildit);
    }
}

extern "C" {}
