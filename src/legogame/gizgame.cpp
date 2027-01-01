// legogame/gizgame.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/props/objects/tightrope.h"
#include <stdio.h>

SAGA_DEFINE_VUVEC_CONSTANTS()

struct GameObject_s;

struct GIZOBSTACLE_s {
    char name[0x10];        // 0x00
    nuvec_s position;       // 0x10
    nuvec_s position2;      // 0x1c
    nuvec_s v28;            // 0x28
    GAMEANIMSET *parts;     // 0x34
    GameObject_s *pusher;   // 0x38
    GameObject_s *object3c; // 0x3c
    char name40[0x10];      // 0x40
    f32 f50;                // 0x50
    f32 f54;                // 0x54
    f32 trigger_radius;     // 0x58
    f32 control;            // 0x5c
    f32 f60;                // 0x60
    f32 f64;                // 0x64
    f32 f68;                // 0x68
    f32 f6c;                // 0x6c
    f32 f70;                // 0x70
    f32 f74;                // 0x74
    f32 f78;                // 0x78
    f32 f7c;                // 0x7c
    nuvec_s v80;            // 0x80
    u32 flags8c;            // 0x8c
    i32 i90;                // 0x90
    u32 u94;                // 0x94
    u32 i98;                // 0x98
    u32 ia0;                // 0x9c
    nuvec_s va4;            // 0xa0
    f32 fb0;                // 0xac
    i16 sb4;                // 0xb0
    i16 sb6;                // 0xb2
    i16 sb8;                // 0xb4
    i16 sba;                // 0xb6
    i16 sbc;                // 0xb8
    i16 sbe;                // 0xba
    i16 sfx[2];             // 0xbc
    u8 bc4;                 // 0xc0
    u8 mode;                // 0xc1
    u8 bc6;                 // 0xc2
    u8 padc3[0xc4 - 0xc3];

    union {
        u32 flags; // 0xc8

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    }; // 0xc4
};

i32 GizObstacle_CheckExcludeFlagsFn_LSW(GIZOBSTACLE *obstacle, GAMEOBJECT *object) {
    if ((obstacle->exclude_flags & 1) != 0 && object->character_data->game_character->variant != CHARVARIANT_TIE) {
        return 1;
    }
    if ((obstacle->exclude_flags & 2) != 0 && object->character_data->move_fn != Move_BEAST) {
        return 1;
    }
    /* A level and a field of the obstacle are tested here, but every path returns zero: both names are guesses. */
    if (WORLD->current_level == DEATHSTAR2BATTLEE_LDATA && obstacle->anim_set == NULL) {
        return 0;
    }
    return 0;
}

u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

i32 FUN_00489120(GIZOBSTACLE_s *obstacle, GameObject_s *object) {
    if (obstacle->i90 & 1) {
        if ((PlayerItems_GetAllCarriedItemFlags(object) & 0x80) && Unk_005d8120((u8 *)object, 0x80, 0, 1, 0) != NULL) {
            return 0;
        }
        return 1;
    }
    return 0;
}

u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);

i32 FUN_004890e0(GIZOBSTACLE_s *obstacle, GameObject_s *object) {
    if ((obstacle->i90 & 2) && !(PlayerItems_GetAllCarriedItemFlags(object) & 0x10000)) {
        return 1;
    }
    return 0;
}

struct GIZOBSTACLE_s;
struct GameObject_s;

// from lb1 batman/unk_0048a7c0.cpp
void Unk_00489180(GIZOBSTACLE_s *obstacle, i32 on) {
    if (on == 1) {
        if (obstacle->i90 & 1) {
            obstacle->flags8c |= 0x800;
        } else {
            obstacle->flags8c &= ~0x800u;
        }
    }
}

struct GIZMOSYS_s;
struct GIZMOTYPE_s;

struct GIZMO_s {
    void *object;   // 0x00
    i16 user_index; // 0x04
    u8 type_id;     // 0x06
    u8 pad7;        // 0x07
};
typedef struct GIZMO_s GIZMO;

struct GIZMOSET_s {
    struct GIZMOTYPE_s *type; // 0x00
    i32 count;                // 0x04
    i32 max_count;            // 0x08
    GIZMO *gizmos;            // 0x0c
    void *data;               // 0x10
};
typedef struct GIZMOSET_s GIZMOSET;

struct GIZMOSYS_s {
    GIZMOSET *sets;  // 0x00
    char *error_log; // 0x04
    u16 flags;       // 0x08
};

typedef i32 (*GIZMOGETMAXGIZMOSFN)(void *world);
typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef char *(*GIZMOGETGIZMONAMEFN)(GIZMO *gizmo);
typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef i32 (*GIZMOGETNUMOUTPUTSFN)(GIZMO *gizmo);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);
typedef i32 (*GIZMOGETVISIBILITYFN)(GIZMO *gizmo);
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);
typedef void *(*GIZMOALLOCATEPROGRESSDATAFN)(VARIPTR *buffer, VARIPTR *buffer_end);
typedef void (*GIZMOCLEARPROGRESSFN)(void *world, void *progress);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef void *(*GIZMORESERVEBUFFERSPACEFN)(void *world);
typedef i32 (*GIZMOLOADFN)(void *world, void *data);
typedef void (*GIZMOPOSTLOADFN)(void *world, void *data);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

struct GIZMOFNS_s {
    GIZMOGETMAXGIZMOSFN get_max_gizmos_fn;                 // 0x00
    GIZMOADDGIZMOSFN add_gizmos_fn;                        // 0x04
    GIZMOUPDATEFN early_update_fn;                         // 0x08
    GIZMOUPDATEFN late_update_fn;                          // 0x0c
    GIZMOUPDATEFN draw_fn;                                 // 0x10
    GIZMOUPDATEFN panel_draw_fn;                           // 0x14
    GIZMOGETGIZMONAMEFN get_gizmo_name_fn;                 // 0x18
    GIZMOGETOUTPUTFN get_output_fn;                        // 0x1c
    GIZMOGETOUTPUTNAMEFN get_output_name_fn;               // 0x20
    GIZMOGETNUMOUTPUTSFN get_num_outputs_fn;               // 0x24
    GIZMOACTIVATEFN activate_fn;                           // 0x28
    GIZMOACTIVATEREVFN activate_rev_fn;                    // 0x2c
    GIZMOSETVISIBILITYFN set_visibility_fn;                // 0x30
    GIZMOGETVISIBILITYFN get_visibility_fn;                // 0x34
    GIZMOGETPOSFN get_pos_fn;                              // 0x38
    GIZMOUSINGSPECIALFN using_special_fn;                  // 0x3c
    GIZMOBOLTHITPLATFN bolt_hit_plat_fn;                   // 0x40
    void *get_best_bolt_target_fn;                         // 0x44
    void *bolt_hit_fn;                                     // 0x48
    GIZMOALLOCATEPROGRESSDATAFN allocate_progress_data_fn; // 0x4c
    GIZMOCLEARPROGRESSFN clear_progress_fn;                // 0x50
    GIZMOPROGRESSFN store_progress_fn;                     // 0x54
    GIZMOPROGRESSFN reset_fn;                              // 0x58
    GIZMORESERVEBUFFERSPACEFN reserve_buffer_space_fn;     // 0x5c
    GIZMOLOADFN load_fn;                                   // 0x60
    GIZMOPOSTLOADFN pre_load_fn;                           // 0x64
    GIZMOPOSTLOADFN post_load_fn;                          // 0x68
    GIZMOADDLEVELSFXFN add_level_sfx_fn;                   // 0x6c
};
typedef struct GIZMOFNS_s GIZMOFNS;

struct GIZMOTYPE_s {
    char name[0x20];   // 0x00
    char prefix[8];    // 0x20
    i16 progress_size; // 0x28
    u16 pad2a;         // 0x2a
    GIZMOFNS fns;      // 0x2c
    void **buffer;     // 0x9c
};
typedef struct GIZMOTYPE_s GIZMOTYPE;

struct GIZMOTYPES_s {
    i32 count;        // 0x00
    i32 unk4;         // 0x04
    GIZMOTYPE *types; // 0x08
};
typedef struct GIZMOTYPES_s GIZMOTYPES;
extern GIZMOTYPES *gizmotypes;
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
extern "C" void NuStrCat(char *str, const char *ext);
struct Unk_WorldInfo5220;
struct GIZMOPICKUP_s;

struct Unk_WorldInfo5220 {
    GIZMOPICKUP_s *list;      // 0x00
    GIZMOPICKUP_s *temp_list; // 0x04
    i32 count;                // 0x08
    i32 cursor;               // 0x0c
    i32 f10;                  // 0x10
    f32 draw_distance;        // 0x14
    f32 pickup_scale;         // 0x18
    f32 gravity;              // 0x1c
};
struct SECURITYDOORSYS_s;
struct PLUGSYS_s;
struct GIZPANELSYS_s;
struct sGizFlockSys;

struct GIZFLOCKCREATURE_s {
    nuvec_s pos; // 0x00
    nuvec_s dir; // 0x0c
    f32 angle;   // 0x18
    f32 speed;   // 0x1c
    f32 dist2;   // 0x20
    f32 frac;    // 0x24
    u8 flags;    // 0x28
    u8 segment;  // 0x29
    u8 pad2a[0x2c - 0x2a];
    f32 turn;       // 0x2c
    f32 climb;      // 0x30
    f32 rest_timer; // 0x34
};
typedef struct GIZFLOCKCREATURE_s GIZFLOCKCREATURE;

struct sGizFlockAntinode {
    nuvec_s pos;    // 0x00
    nuvec_s vc;     // 0x0c
    f32 radius;     // 0x18
    u8 type;        // 0x1c
    u8 flags;       // 0x1d
    u16 pad1e;      // 0x1e
    u32 name[0x10]; // 0x20
};
typedef struct sGizFlockAntinode GIZFLOCKANTINODE;

struct GIZFLOCKSPLINE_s {
    nugspline_s *spline; // 0x00
    f32 *lengths;        // 0x04
};
typedef struct GIZFLOCKSPLINE_s GIZFLOCKSPLINE;

struct MINIANIMPACKET_s {
    f32 current_time;           // 0x00
    f32 previous_time;          // 0x04
    f32 blend_elapsed;          // 0x08
    f32 blend_duration;         // 0x0c
    f32 blend_source_time;      // 0x10
    f32 blend_target_time;      // 0x14
    u8 flags;                   // 0x18
    u8 blending;                // 0x19
    i16 blend_animation_a;      // 0x1a
    i16 blend_animation_b;      // 0x1c
    i16 current_animation_id;   // 0x1e
    i16 previous_animation_id;  // 0x20
    i16 requested_animation_id; // 0x22
};

struct sGizFlock {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];
    GIZFLOCKCREATURE *creatures; // 0x40
    u16 creature_count;          // 0x44
    u16 pad46;                   // 0x46

    union {
        u32 flags; // 0x18

        struct {
            u32 flags_lo : 16;
            u32 extra_special : 1; // bit 16
            u32 char_special : 1;  // bit 17
            u32 flags_hi : 14;
        };
    }; // 0x48

    nuvec_s position;            // 0x4c
    nuvec_s center;              // 0x58
    f32 turn_rate;               // 0x64
    f32 turn_max;                // 0x68
    f32 climb_rate;              // 0x6c
    f32 climb_max;               // 0x70
    f32 rest_min;                // 0x74
    f32 rest_max;                // 0x78
    f32 f7c;                     // 0x7c
    f32 f80;                     // 0x80
    u16 crowd_count;             // 0x84
    u16 pad86;                   // 0x86
    f32 cohesion;                // 0x88
    f32 cohesion_radius;         // 0x8c
    f32 away_radius;             // 0x90
    f32 alignment;               // 0x94
    f32 alignment_radius;        // 0x98
    f32 max_speed;               // 0x9c
    f32 slow_factor;             // 0xa0
    f32 scared_factor;           // 0xa4
    f32 look_time;               // 0xa8
    f32 radius;                  // 0xac
    f32 spawn_interval;          // 0xb0
    f32 spawn_timer;             // 0xb4
    u32 spawned_count;           // 0xb8
    u32 finished_count;          // 0xbc
    f32 area_radius;             // 0xc0
    nuvec_s area_size;           // 0xc4
    f32 center_pull;             // 0xd0
    GIZFLOCKANTINODE *points;    // 0xd4
    u16 point_count;             // 0xd8
    u16 padaa;                   // 0xda
    GIZFLOCKSPLINE spline;       // 0xdc
    f32 spline_speed;            // 0xe4
    f32 spline_radius;           // 0xe8
    nuhspecial_s special;        // 0xec
    f32 anim_speed;              // 0xf8
    f32 anim_time;               // 0xfc
    u16 char_id;                 // 0x100
    u16 padd2;                   // 0x102
    MINIANIMPACKET_s packets[5]; // 0x104
    f32 f1b8;                    // 0x1b8
    f32 f1bc;                    // 0x1bc
    u8 trigger_type;             // 0x1c0
    u8 trigger_mask;             // 0x1c1
    u8 pad1c2[0x1c4 - 0x1c2];
    nuvec_s trigger_offset; // 0x1c4
    f32 trigger_radius;     // 0x1d0

    union {
        nuvec_s trigger_size; // 0x1a4

        struct {
            f32 trigger_size_x;
            f32 trigger_size_y;
            f32 trigger_size_z;
        };
    }; // 0x1d4

    nuvec_s trigger_position; // 0x1e0
    u16 hit_count;            // 0x1ec
    u16 pad1ee;               // 0x1ee
    f32 min_dist;             // 0x1f0
    nuvec_s min_pos;          // 0x1f4

    union {
        u16 state_flags; // 0x1d0

        struct {
            u16 visible : 1;
            u16 active : 1;      // bit 1
            u16 triggered : 1;   // bit 2
            u16 finished : 1;    // bit 3
            u16 has_trigger : 1; // bit 4
        };
    }; // 0x200

    u16 pad202; // 0x202
};
typedef struct sGizFlock GIZFLOCK;

struct GIZFLOCKEXTRASCENE_s {
    NUGSCN_s *scene; // 0x00
    f32 anim_speed;  // 0x04
};
typedef struct GIZFLOCKEXTRASCENE_s GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
    GIZFLOCK *flocks;                // 0x00
    u16 count;                       // 0x04
    u16 pad6;                        // 0x06
    GIZFLOCKCREATURE *creatures;     // 0x08
    GIZFLOCK *dyn_flocks;            // 0x0c
    u16 dyn_count;                   // 0x10
    u16 pad12;                       // 0x12
    GIZFLOCKCREATURE *dyn_creatures; // 0x14
    GIZFLOCKANTINODE *points;        // 0x18
    u16 point_count;                 // 0x1c
    u16 pad1e;                       // 0x1e
    GIZFLOCKANTINODE *points_end;    // 0x20
    u16 moved_count;                 // 0x24
    u16 pad26;                       // 0x26
    GIZFLOCKANTINODE *dyn_antinodes; // 0x28
    u16 dyn_antinode_count;          // 0x2c
    u16 pad2e;                       // 0x2e
    GIZFLOCKEXTRASCENE extras[5];    // 0x30
    u8 extra_count;                  // 0x58
    u8 pad59;                        // 0x59
    u16 dyn_flock_cap;               // 0x5a
    u16 dyn_creature_cap;            // 0x5c
    u16 dyn_antinode_cap;            // 0x5e
};

extern "C" void EdFileWrite(void *data, i32 len);
i32 NuStrLen(const char *str);
extern "C" i32 EdFileClose(void);

// from lb1 batman/unk_0048a7c0.cpp
i32 GizmoSysWriteWastage(GIZMOSYS_s *sys, char *path) {
    char line[0x40];
    char text[0x200];
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (gizmotypes != 0) {
        EdFileSetMedia(1);
        if (EdFileOpen(path, 1) != 0) {
            NuStrCpy(text, "Current actual usage:\n\n");
            NuSPrintf(line, "maxgizmoblowups %d\n", world->gizmo_blowup_count);
            NuStrCat(text, line);
            NuSPrintf(line, "maxgizmoblowuptypes %d\n", world->gizmo_blowup_type_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_pickups %d\n",
                      (char *)((struct Unk_WorldInfo5220 *)world->pickup_runtime_sys)
                          ? ((struct Unk_WorldInfo5220 *)world->pickup_runtime_sys)->count
                          : 0);
            NuStrCat(text, line);
            NuSPrintf(line, "max_obstacles %d\n", (char *)world->giz_obstacle_sys ? *(u16 *)((char *)world->giz_obstacle_sys + 8) : 0);
            NuStrCat(text, line);
            NuSPrintf(line, "max_levers %d\n", world->nlevers);
            NuStrCat(text, line);
            NuSPrintf(line, "max_technos %d\n", world->techno_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_zipups %d\n", world->zipup_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_grapples %d\n", world->grapple_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_ledges %d\n", world->ledge_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_securitydoors %d\n",
                      (char *)(*(struct SECURITYDOORSYS_s **)&world->unknown_51ac)
                          ? *(i32 *)((char *)(*(struct SECURITYDOORSYS_s **)&world->unknown_51ac) + 4)
                          : 0);
            NuStrCat(text, line);
            NuSPrintf(line, "max_tubes %d\n", world->tube_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_teleports %d\n", world->teleport_count);
            NuStrCat(text, line);
            NuSPrintf(line, "max_plugs %d\n",
                      (char *)(*(struct PLUGSYS_s **)&world->unknown_5280)
                          ? *(i32 *)((char *)(*(struct PLUGSYS_s **)&world->unknown_5280) + 4)
                          : 0);
            NuStrCat(text, line);
            NuSPrintf(line, "max_whippers %d\n", world->whipper_count);
            NuStrCat(text, line);
            sGizFlockSys *flocks = (*(struct sGizFlockSys **)&world->unknown_47e4);
            if (flocks != 0) {
                NuSPrintf(line, "max_flocks %d\n", flocks->count);
                NuStrCat(text, line);
                NuStrCat(text, line);
                NuStrCat(text, line);
            } else {
                NuStrCat(text, "max_flocks 0\n");
                NuStrCat(text, "max_flock_antinodes 0\n");
                NuStrCat(text, "max_flock_creatures 0\n");
            }
            EdFileWrite(text, NuStrLen(text));
            EdFileClose();
            return 1;
        }
    }
    return 0;
}

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
extern i8 g_unk009c68a6;

void FUN_004891c0(void *world, GIZOBSTACLE_s *obstacle) {
    if ((obstacle->i90 & 2) && (obstacle->flags & 1) && ((i32 *)obstacle->parts)[6] != 2 && !(obstacle->u94 & 1)) {
        Transform_DrawTarget(g_unk009c68a6, 0, &obstacle->v28, obstacle->f6c * 1.4f, 0.4f);
    }
    obstacle->u94 = 0;
}

i32 FUN_004890e0(GIZOBSTACLE_s *obstacle, GameObject_s *object);
i32 FUN_00489120(GIZOBSTACLE_s *obstacle, GameObject_s *object);
void FUN_004891c0(void *world, GIZOBSTACLE_s *obstacle);
extern "C" i32 StartupGameFlag0;
extern "C" i32 StartupGameFlag1;
extern i32 (*g_unk00aab0b4)(GIZOBSTACLE_s *obstacle, GameObject_s *object);
extern i32 (*g_unk00aab0b8)(GIZOBSTACLE_s *obstacle, GameObject_s *object);
extern void (*g_unk00aab0c0)(void *world, GIZOBSTACLE_s *obstacle);

void FUN_00489250(void) {
    if (StartupGameFlag0 != 0) {
        g_unk00aab0b4 = FUN_004890e0;
        g_unk00aab0b8 = FUN_00489120;
    } else if (StartupGameFlag1 != 0) {
        g_unk00aab0b4 = (i32(*)(GIZOBSTACLE_s *, GameObject_s *))GizObstacle_CheckExcludeFlagsFn_LSW;
    } else {
        g_unk00aab0b4 = NULL;
        g_unk00aab0c0 = FUN_004891c0;
    }
}

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_00489760(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

// from lb1 batman/aiactions_unk.cpp
f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}
