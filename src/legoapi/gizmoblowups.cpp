// legoapi/gizmoblowups.cpp: ported from saga-pc.
#include <new>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

GIZMOBLOWUP *GizmoBlowUp_FindFromPlatID(WORLDINFO *world, i32 platform) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    i32 index;
    if (blowup) {
        for (index = 0; index < world->gizmo_blowup_count; ++index, ++blowup) {
            if (blowup->platform_id == platform) {
                return blowup;
            }
        }
    }
    return NULL;
}

struct GIZMOBLOWUP_s;

struct GIZMOBLOWUPTYPE_s {
    nuhspecial_s emit_specials[4]; // 0x00
    nuhspecial_s animated_special; // 0x30
    nuhspecial_s decal_special;    // 0x3c
    nuhspecial_s shadow_special;   // 0x48
    nuhspecial_s burst_special;    // 0x54
    u8 pad60[0x78 - 0x60];
    f32 f78;                              // 0x78
    u32 animation_flags;                  // 0x7c
    i32 effect_flags;                     // 0x80
    f32 f84;                              // 0x84
    f32 animation_start_frame;            // 0x88
    f32 animation_end_frame;              // 0x8c
    f32 animation_base_frame;             // 0x90
    f32 f94;                              // 0x94
    f32 f98;                              // 0x98
    f32 f9c;                              // 0x9c
    i32 (*filter)(GIZMOBLOWUP_s *blowup); // 0xa0
    i16 particle_types[9];                // 0xa4
    u16 count;                            // 0xb6
    u8 anti_node_data[0xdc - 0xb8];       // 0xb8
    char name[0x20];                      // 0xdc
    u8 bfc;                               // 0xfc
    u8 bfd;                               // 0xfd
    u8 bfe;                               // 0xfe
    i8 bff;                               // 0xff
    u8 b100;                              // 0x100
    u8 pad101[0x102 - 0x101];
    i16 sfx0; // 0x102
    i16 sfx1; // 0x104
    i8 b106;  // 0x106
    u8 pad107[0x10c - 0x107];
};

typedef struct NUINSTANIM_UNK_s {
    u8 pad0[0x40];
    f32 tfactor; // 0x40
    f32 tfirst;  // 0x44
    u8 pad48[0x4c - 0x48];
    f32 ltime;         // 0x4c
    u32 playing : 1;   // 0x50
    u32 bits1 : 2;     // 0x50 bits 1-2
    u32 repeating : 1; // 0x50 bit 3
    f32 fparam1;       // 0x54
    u8 pad58[0x5c - 0x58];
    u16 anim_ix; // 0x5c
} NUINSTANIM_UNK;

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;
    void (*fn[5])(struct bolt_s *);
    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};

struct GIZMOBLOWUP_s {
    u8 pad0[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x40 - 0x3c];
    nuvec_s initial_position; // 0x40
    nuvec_s screen_pos;       // 0x4c
    nuvec_s mid_position;     // 0x58
    nuvec_s bounds_min;       // 0x64
    nuvec_s bounds_max;       // 0x70
    nuvec_s decal_offset;     // 0x7c
    nuvec_s f88;              // 0x88
    nuvec_s shadow_offset;    // 0x94

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    };

    u32 draw_flags;                 // 0xa4
    u16 sa8;                        // 0xa8
    u16 saa;                        // 0xaa
    i32 score;                      // 0xac
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    f32 fb8;                        // 0xb8
    f32 fbc;                        // 0xbc
    f32 fc0;                        // 0xc0
    f32 fc4;                        // 0xc4
    f32 fc8;                        // 0xc8
    f32 decal_scale;                // 0xcc
    f32 fd0;                        // 0xd0
    f32 fd4;                        // 0xd4
    f32 respawn_timer;              // 0xd8
    f32 fdc;                        // 0xdc
    f32 reflect_y;                  // 0xe0
    void *antinode;                 // 0xe4
    u16 decal_rot_x;                // 0xe8
    u16 decal_rot_y;                // 0xea
    u16 decal_rot_z;                // 0xec
    u16 shadow_rot_x;               // 0xee
    u16 shadow_rot_y;               // 0xf0
    u16 shadow_rot_z;               // 0xf2
    u16 rot_x;                      // 0xf4
    u16 rot_y;                      // 0xf6
    u16 rot_z;                      // 0xf8
    u16 pickup_x_rotation;          // 0xfa
    u16 pickup_y_rotation;          // 0xfc
    char name[0x10];                // 0xfe
    i16 platform_id;                // 0x10e
    i16 platform_id2;               // 0x110
    u8 pad112[0x118 - 0x112];
    u8 b118;       // 0x118
    i8 score_mult; // 0x119
    u8 b11a;       // 0x11a
    u8 b11b;       // 0x11b
    i8 b11c;       // 0x11c
    u8 b11d;       // 0x11d
    u8 b11e;       // 0x11e
    u8 b11f;       // 0x11f

    union {
        struct {
            u8 b120; // 0x120
            i8 b121;
        };

        struct {
            u16 : 2;
            u16 b122_10_120 : 1;
        };
    }; // 0x121

    union {
        struct {
            u16 b122_0 : 1;         // 0x122
            u16 transform_type : 2; // 0x122 bits 1-2
            u16 b122_3 : 1;         // 0x122 bit 3
            u16 b122_4 : 1;         // 0x122 bit 4
            u16 b122_5 : 1;         // 0x122 bit 5
            u16 b122_6 : 1;         // 0x122 bit 6
            u16 b122_7 : 1;         // 0x122 bit 7
            u16 b122_8 : 1;         // 0x122 bit 8
            u16 b122_9 : 1;         // 0x122 bit 9
            u16 b122_10 : 1;        // 0x122 bit 10
        };

        u16 b122; // 0x122
    };

    u8 b124; // 0x124
    u8 pad125[0x126 - 0x125];
    u16 torpedo_type : 3; // 0x126
};

// from lb1 gameapi/gizmoblowups_unk.cpp
void FUN_005c3120(WORLDINFO_s *world) {
    nuvec_s centre;
    i32 index;
    for (index = 0; index < world->gizmo_blowup_type_count; ++index) {
        GIZMOBLOWUPTYPE_s *type = (GIZMOBLOWUPTYPE_s *)&world->gizmo_blowup_types[index];
        type->b100 &= ~1;
        NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&type->animated_special);
        if (anim) {
            type->animation_base_frame = anim->ltime;
        } else {
            type->animation_base_frame = 1.0f;
        }
        if (NuSpecialExistsFn(&type->decal_special)) {
            NuSpecialSetVisibility(&type->decal_special, 0);
        }
    }
    for (index = 0; index < world->gizmo_blowup_count; ++index) {
        GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)&world->gizmo_blowups[index];
        blowup->flags = (blowup->flags & ~1) | 0x810000;
        UpdateMidPos((GIZMOBLOWUP *)blowup);
        blowup->fc8 = 1.0f;
        blowup->flags &= 0xf7b7fc01;
        if (NuSpecialExistsFn(&blowup->type->animated_special)) {
            if (NuSpecialExistsFn(&blowup->type->burst_special)) {
                NuSpecialSetVisibility(&blowup->type->burst_special, 0);
            }
            if (blowup->type->animation_flags & 0x2000) {
                blowup->position = *NuSpecialGetDrawPos(&blowup->type->animated_special);
            }
            NuSpecialGetRadius(&blowup->type->animated_special, &centre, &blowup->fb4);
            centre.x = blowup->position.x + centre.x;
            centre.y = blowup->position.y + centre.y;
            centre.z = blowup->position.z + centre.z;
            blowup->bounds_min.x = centre.x - blowup->fb4;
            blowup->bounds_min.y = centre.y - blowup->fb4;
            blowup->bounds_min.z = centre.z - blowup->fb4;
            blowup->bounds_max.x = centre.x + blowup->fb4;
            blowup->bounds_max.y = centre.y + blowup->fb4;
            blowup->bounds_max.z = centre.z + blowup->fb4;
            NUINSTANIM_UNK *playing = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
            if (playing && playing->playing) {
                blowup->flags |= 0x100000;
                if (playing->repeating) {
                    blowup->flags |= 0x480000;
                }
            }
        } else {
            centre = v000;
            blowup->bounds_max = v000;
            blowup->bounds_min = blowup->bounds_max;
        }
        GizmoBlowupUpdateMatrix((GIZMOBLOWUP *)blowup);
    }
    GizBlowup_DeleteTerrain();
    GizBlowup_InitTerrain();
}

extern i32 g_unk009c48d4;
extern i32 g_unk00ac9380;
extern i32 g_unk00ac9390;
struct PLAYERITEMTYPE_s;

struct PLAYERITEMPLACE_s {
    i16 id;    // 0x00
    u16 mask;  // 0x02
    f32 off0;  // 0x04
    f32 off1;  // 0x08
    f32 off2;  // 0x0c
    i32 rot0;  // 0x10
    i32 rot1;  // 0x14
    i32 rot2;  // 0x18
    f32 scale; // 0x1c
    u8 flags;  // 0x20
    u8 pad21;  // 0x21
    u8 pad22;  // 0x22
    u8 pad23;  // 0x23
};

struct PLAYERITEMTYPE_s {
    char name[0x20];              // 0x00
    char bolt_type[0x10];         // 0x20
    u64 flags;                    // 0x30
    f32 hold_time;                // 0x38
    f32 respawn_time;             // 0x3c
    f32 lifetime;                 // 0x40
    nuvec_s shoot_offset;         // 0x44
    PLAYERITEMPLACE_s hold;       // 0x50
    PLAYERITEMPLACE_s putaway[2]; // 0x74
    i16 level_object;             // 0xbc
    i16 throw_action;             // 0xbe
    i16 bash_action;              // 0xc0
    i16 idle_action;              // 0xc2
    i16 in_action;                // 0xc4
    i16 out_action;               // 0xc6
    i16 shoot_action;             // 0xc8
    i16 shootback_action;         // 0xca
    i16 shootleft_action;         // 0xcc
    i16 shootright_action;        // 0xce
    i16 run_action;               // 0xd0
    i16 walk_action;              // 0xd2
    i16 tiptoe_action;            // 0xd4
    i16 jump_action;              // 0xd6
    i16 land_action;              // 0xd8
    i16 sfx_pickup;               // 0xda
    i16 sfx_putdown;              // 0xdc
    i16 sfx_shoot;                // 0xde
    i16 sfx_smash;                // 0xe0
    i16 sfx_update;               // 0xe2
    i16 sfx_putaway;              // 0xe4
    i16 sfx_takeout;              // 0xe6
    i16 sfx_bash;                 // 0xe8
    u16 plug_mask;                // 0xea
    i16 terrain_id;               // 0xec
    u8 max_ammo;                  // 0xee
    u8 bolt_id;                   // 0xef
    i8 rating;                    // 0xf0
    i8 putaway_count;             // 0xf1
    u8 index;                     // 0xf2
    u8 padff;                     // 0xf3
    nuhspecial_s special;         // 0xf4
    i16 gdeb_kill[3];             // 0x100
    i16 pdeb_kill[3];             // 0x106
};

PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
extern i16 g_unk009349d0;
struct CHARACTERANIM_s;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

extern f32 g_unk00ac9384;

// from lb1 gameapi/gizmoblowups_unk.cpp
extern "C" struct GIZMOBLOWUP *GizmoBlowUpOpponent(struct gameobject_s *game_object_, f32 range, f32 extra_radius, f32 minimum_radius,
                                                   i32 mode, i32 mask, i32 value, i32 require, i32 exclude, i32 no_sa8, i32 only) {
    GIZMOBLOWUP_s *blowup = ((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups);
    GIZMOBLOWUP_s *nearest;
    f32 nearest_distance;
    f32 distance;
    nuvec_s delta;
    i32 i;
    f32 limit;
    i32 behind;
    if (blowup == NULL) {
        return NULL;
    }
    g_unk00ac9380 = 0;
    nearest_distance = range * range;
    nearest = NULL;
    for (i = 0; i < WORLD->gizmo_blowup_count; ++i, ++blowup) {
        if (only != 0) {
            blowup = (GIZMOBLOWUP_s *)only;
            i = WORLD->gizmo_blowup_count;
        }
        u32 status = blowup->flags;
        if ((status & 1) || !(status & 0x4000) || !(status & 0x800000) || !(status & 0x8000)) {
            continue;
        }
        if ((((GameObject_s *)game_object_)->b1fc & 0x80) && blowup->platform_id != -1 &&
            blowup->platform_id == ((GameObject_s *)game_object_)->supporting_platform_id &&
            blowup->platform_id == ((GameObject_s *)game_object_)->s15b8) {
            continue;
        }
        if ((blowup->draw_flags & 0x20) && g_unk009c48d4 == 0) {
            continue;
        }
        if (g_unk00ac9390 == 0 && mode != 5 && blowup->sa8 != 0) {
            continue;
        }
        if (mode == 5) {
            PLAYERITEMTYPE_s *item = PlayerItemType_FindFromIx(blowup->type->b106);
            if (item != NULL) {
                if (((GameObject_s *)game_object_)->b24c != -1 && (item->flags & 0x2000000000ULL)) {
                    continue;
                }
                if (item->flags & 0x40000000) {
                    continue;
                }
            }
        }
        if (no_sa8 != 0 && blowup->sa8 != 0) {
            continue;
        }
        if (mask != 0) {
            if (value != 0) {
                if ((mask & blowup->draw_flags) != value) {
                    continue;
                }
            } else if (!(blowup->draw_flags & mask)) {
                continue;
            }
        }
        if (require != 0 && !(blowup->sa8 & require)) {
            continue;
        }
        if (exclude != 0 && (blowup->draw_flags & exclude)) {
            continue;
        }
        if (mode == 4 && !(blowup->draw_flags & 0x80)) {
            continue;
        }
        if (mode == 5) {
            if (((GameObject_s *)game_object_)->collision_max.y < blowup->bounds_min.y ||
                ((GameObject_s *)game_object_)->collision_min.y > blowup->bounds_max.y) {
                continue;
            }
            distance = NuVecXZDistSqr(&((GameObject_s *)game_object_)->v80, &blowup->mid_position, &delta);
        } else {
            if (((GameObject_s *)game_object_)->collision_max.y < blowup->bounds_min.y) {
                continue;
            }
            distance = NuVecDistSqr(&((GameObject_s *)game_object_)->v80, &blowup->mid_position, &delta);
        }
        if (!(distance < nearest_distance)) {
            continue;
        }
        if (mode == 2) {
            nearest_distance = distance;
            nearest = blowup;
            g_unk00ac9380 = 0;
            continue;
        }
        if (extra_radius > 0.0f) {
            limit = ((GameObject_s *)game_object_)->radius + blowup->fb4 + extra_radius;
            if (distance >= limit * limit) {
                continue;
            }
            if (minimum_radius > 0.0f) {
                limit = ((GameObject_s *)game_object_)->radius + blowup->fb4 + minimum_radius;
                if (distance < limit * limit) {
                    continue;
                }
            }
        }
        NuVecRotateY(&delta, &delta, -(*(u16 *)&((GameObject_s *)game_object_)->facing_angle));
        if (delta.z >= 0.0f) {
            behind = 1;
            if (mode != 4 || g_unk009349d0 == -1 ||
                ((struct CHARACTERMODEL_s *)((GameObject_s *)game_object_)->p50)->animations[g_unk009349d0] == NULL) {
                continue;
            }
        } else {
            behind = 0;
        }
        if (distance < nearest_distance) {
            nearest = blowup;
            nearest_distance = distance;
            g_unk00ac9380 = behind;
        }
    }
    g_unk00ac9384 = nearest_distance;
    return (GIZMOBLOWUP *)nearest;
}

struct bolt_s {
    struct BoltTypeKw_s *type;  // 0x00
    struct GameObject_s *owner; // 0x04
    NUMTX orientation;          // 0x08
    NUMTX effect_orientation;   // 0x48
    NUVEC position;             // 0x88
    NUVEC previous_position;    // 0x94
    NUVEC velocity;             // 0xa0
    NUVEC direction;            // 0xac
    NUVEC ray_end;              // 0xb8
    f32 scale;                  // 0xc4
    f32 time;                   // 0xc8
    f32 speed;                  // 0xcc
    f32 lifetime;               // 0xd0
    f32 radius;                 // 0xd4
    f32 collision_radius;       // 0xd8
    f32 ray_time;               // 0xdc
    f32 ray_radius;             // 0xe0
    f32 floor_height;           // 0xe4
    f32 reflection_height;      // 0xe8
    f32 acceleration_y;         // 0xec
    u64 flags;                  // 0xf0
    u32 hit_flags;              // 0xf8
    u16 surface_x_rotation;     // 0xfc
    u16 surface_z_rotation;     // 0xfe
    i16 hit_platform;           // 0x100
    u8 pad102[0x106 - 0x102];
    u8 active;                   // 0x106
    u8 type_id;                  // 0x107
    u8 drawn;                    // 0x108
    u8 index;                    // 0x109
    i8 impact_surface;           // 0x10a
    i8 owner_surface;            // 0x10b
    NUVEC bounds_min;            // 0x10c
    NUVEC bounds_max;            // 0x118
    NUVEC hit_normal;            // 0x124
    NUVEC dogfight_hit_position; // 0x130
};
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);
extern "C" i32 Cheats_CheckFlags(u32 flags);
extern i32 g_unk009369cc;
extern i32 g_unk009c48d4;
extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 unused);
void GameCam_HitJudder(void);
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

typedef struct BOLTSYS_HIT_s {
    BoltTypeKw_s *types;                                           // 0x00
    i32 count;                                                     // 0x04
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points); // 0x08
} BOLTSYS_HIT;

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 GizmoBlowUp_Hit(GameObject_s *owner, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt,
                    i32 as_bolt, u8 *hit_flags) {
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)WORLD->gizmo_blowups;
    GIZMOBLOWUP_s *nearest;
    f32 nearest_distance;
    i32 index;
    if (blowup == NULL) {
        return 0;
    }
    nearest_distance = 1000000.0f;
    nearest = NULL;
    for (index = 0; index < WORLD->gizmo_blowup_count; ++index, ++blowup) {
        if (blowup->blown_up || !blowup->activated || !blowup->visible) {
            continue;
        }
        if (g_unk00ac9390 == 0 && blowup->sa8 != 0) {
            continue;
        }
        if (blowup->type->filter != NULL && blowup->type->filter(blowup)) {
            continue;
        }
        if (blowup->draw_flags & 0x42) {
            if (bolt != NULL) {
                if (!(bolt->type->flags & 0x200000000ULL)) {
                    continue;
                }
            } else if (as_bolt != 8 && as_bolt != 2) {
                continue;
            }
        }
        if (as_bolt == 0 && !(blowup->draw_flags & 0x10000)) {
            continue;
        }
        if (bolt != NULL) {
            if (blowup->platform_id != -1 || !(blowup->draw_flags & 0x8000)) {
                continue;
            }
            if ((blowup->draw_flags & 0x80000) && (owner == NULL || owner->p1158 == NULL)) {
                continue;
            }
        }
        if (as_bolt == 0) {
            if (!(blowup->draw_flags & 0x10000)) {
                continue;
            }
        } else if (as_bolt == 3 && (blowup->draw_flags & 0x200000)) {
            continue;
        }
        if (blowup->draw_flags & 0x20) {
            if (g_unk009c48d4 == 0) {
                continue;
            }
        }
        if ((blowup->draw_flags & 0x40) && as_bolt != 7 && as_bolt != 8) {
            continue;
        }
        if (maximum->x < blowup->mid_position.x - blowup->fb4 || minimum->x > blowup->fb4 + blowup->mid_position.x ||
            maximum->z < blowup->mid_position.z - blowup->fb4 || minimum->z > blowup->mid_position.z + blowup->fb4 ||
            maximum->y < blowup->mid_position.y - blowup->fb4 || minimum->y > blowup->mid_position.y + blowup->fb4) {
            continue;
        }
        for (i32 point = count - 1; point >= 0; --point) {
            if (SphereSphereOverlap(&blowup->mid_position, blowup->fb4, &points[point], radius)) {
                nuvec_s *origin = owner != NULL ? &owner->v80 : &points[point];
                f32 distance = NuVecDistSqr(origin, &blowup->mid_position, NULL);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = blowup;
                }
                break;
            }
        }
    }
    if (nearest != NULL) {
        i32 damage;
        i32 cause;
        if (as_bolt == 2 || as_bolt == 7) {
            damage = -1;
        } else {
            damage = 1;
            if (bolt != NULL) {
                damage = BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD)->damage;
                if (Cheats_CheckFlags(2) && (bolt->flags & 3)) {
                    damage *= 2;
                }
            }
        }
        if (as_bolt == 3) {
            cause = 10;
        } else if (as_bolt == 2 || as_bolt == 7) {
            cause = 9;
        } else {
            cause = as_bolt == 0 ? 13 : 3;
        }
        if (GizmoBlowupBlowup(nearest, 1, cause, damage, NULL, 1)) {
            if ((nearest->draw_flags & 2) && (as_bolt == 8 || as_bolt == 2)) {
                Hint_SetComplete(g_unk009369cc);
            }
            if (owner != NULL) {
                NewRumble(*(nupad_s **)owner->p112c, 0.4f, 0);
                GameCam_HitJudder();
            }
        } else if (bolt != NULL) {
            nuvec_s normal;
            NuVecSub(&normal, &nearest->position, &bolt->position);
            NuVecNorm(&normal, &normal);
            Bolt_AddDeflectedBolt(bolt, &bolt->direction, &normal, hit_flags);
        }
        if (((BOLTSYS_HIT *)BoltSys)->stop_targeting != NULL) {
            ((BOLTSYS_HIT *)BoltSys)->stop_targeting(owner, points);
        }
    }
    return (i32)nearest;
}

GIZMOBLOWUP *GizmoBlowUp_FindByName(WORLDINFO *world, char *name) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    i32 index;
    if (blowup) {
        for (index = 0; index < world->gizmo_blowup_count; ++index, ++blowup) {
            if (!NuStrICmp(blowup->name, name)) {
                return blowup;
            }
        }
    }
    return NULL;
}

extern i32 g_unk009c48d4;
extern f32 g_unk009c31e0;
extern f32 g_unk009c3314;
extern u16 g_unk009c3214;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;
extern i32 g_unk00934f14;
extern "C" i32 StartupGameFlag0;
struct BTWorld_s;
extern i32 (*g_unk00ac93a8)(WORLDINFO_s *world, GameObject_s *object);
struct SUIT_s;

// from lb1 gameapi/gizmoblowups_unk.cpp
void *FUN_005c3ba0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                   i32 bolt_id, i32 require) {
    GameObject_s *object = object_;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    BoltTypeKw_s *bolt = (struct BoltTypeKw_s *)BoltType_FindByID(bolt_id, (struct WORLDINFO_s *)(BTWorld_s *)world);
    GIZMOBLOWUP_s *blowup = ((struct GIZMOBLOWUP_s *)world->gizmo_blowups);
    GIZMOBLOWUP_s *nearest;
    GIZMOBLOWUP_s *fallback;
    f32 nearest_distance;
    f32 near_range = g_unk009c31e0;
    u16 near_angle = g_unk009c3214;
    f32 far_range = g_unk009c3314;
    u16 mid_angle = g_unk009c30ec;
    u16 far_angle = g_unk009c30f0;
    nuvec_s aim;
    nuvec_s delta;
    nuvec_s min;
    nuvec_s max;
    i32 count;
    i32 i;
    if (blowup == NULL) {
        return NULL;
    }
    if (g_unk00ac93a8 != NULL && g_unk00ac93a8(world, object) != 0) {
        return NULL;
    }
    nearest_distance = 100000000.0f;
    nearest = NULL;
    fallback = NULL;
    aim = *direction;
    min.x = position->x - radius;
    min.z = position->z - radius;
    max.x = position->x + radius;
    max.z = position->z + radius;
    if (directional != 0 && ((*(u64 *)((u8 *)bolt + 0x60)) & 0x20000)) {
        aim.y = 0.0f;
        NuVecNorm(&aim, &aim);
    }
    i32 target_count = world->blowup_target_count;
    if (target_count > 0) {
        count = target_count;
    } else {
        count = world->gizmo_blowup_count;
    }
    if (target_count == 0) {
        blowup = ((struct GIZMOBLOWUP_s *)world->gizmo_blowups);
    }
    for (i = 0; i < count; ++i, ++blowup) {
        f32 distance;
        f32 dot;
        u16 angle;
        if (world->blowup_target_count != 0) {
            blowup = ((struct GIZMOBLOWUP_s **)world->blowup_targets)[i];
        }
        if (require != 0 && !(blowup->draw_flags & require)) {
            continue;
        }
        if (!(blowup->draw_flags & 0x8000) && (g_unk00934f14 == -1 || !(blowup->draw_flags & 0x42) || bolt_id != g_unk00934f14)) {
            continue;
        }
        if (blowup->sa8 != 0 || blowup->type->b106 != -1) {
            continue;
        }
        if (StartupGameFlag0 != 0 && (blowup->draw_flags & 0x42) && !((*(u64 *)((u8 *)bolt + 0x60)) & 0x200000000ULL)) {
            continue;
        }
        u32 status = blowup->flags;
        if ((status & 1) || !(status & 0x8800000) || !(status & 0x4000)) {
            continue;
        }
        if ((blowup->draw_flags & 0x20) && g_unk009c48d4 == 0) {
            continue;
        }
        if (blowup->mid_position.x < min.x || blowup->mid_position.x > max.x || blowup->mid_position.z < min.z ||
            blowup->mid_position.z > max.z) {
            continue;
        }
        distance =
            planar == 0 ? NuVecDistSqr(&blowup->mid_position, position, &delta) : NuVecXZDistSqr(&blowup->mid_position, position, &delta);
        if (!(distance < range_squared)) {
            continue;
        }
        if (directional == 0) {
            NuVecRotateY(&aim, &v001, NuAtan2D(blowup->mid_position.x - position->x, blowup->mid_position.z - position->z));
        }
        if ((*(u64 *)((u8 *)bolt + 0x60)) & 0x20000) {
            delta.y = 0.0f;
        }
        NuVecNorm(&delta, &delta);
        dot = NuVecDot(&delta, &aim);
        if (distance < near_range && directional != 0) {
            angle = near_angle;
        } else if (distance < far_range) {
            angle = mid_angle;
        } else {
            angle = far_angle;
        }
        if (!(dot > NuCosApprox(angle)) || !(distance < nearest_distance)) {
            continue;
        }
        if (object != NULL && blowup == (GIZMOBLOWUP_s *)object->target1150) {
            fallback = blowup;
        } else {
            nearest_distance = distance;
            nearest = blowup;
        }
    }
    if (nearest == NULL && fallback != NULL) {
        nearest = fallback;
    }
    return nearest;
}

struct GameChar005c3fb0 {
    u8 pad0[0x30];
    i8 awkward_locator[4]; // 0x30
    u8 pad34[0xf0 - 0x34];
    u32 flags_f0; // 0xf0
    u8 padf4[0xfc - 0xf4];
    u32 flags_fc; // 0xfc
};

struct CharData005c3fb0 {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 0x8];
    GameChar005c3fb0 *game_character; // 0x24
};

struct Pad005c3fb0 {
    struct nupad_s *pad; // 0x00
};

extern i32 g_unk00ac93ac;
extern i32 g_unk0093459c;
extern i32 g_unk009369d0;
void GameCam_HitJudder(void);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
struct Unk675ab0Obj;
i32 FUN_00633aa0(Unk675ab0Obj *obj, void **positions, i32 *indices, f32 *radii, i32 max_count);
void *NuSpecialGetInstAnim(nuhspecial_s *special);
extern "C" void Hint_SetComplete(i32 hint);
extern "C" void NewBuzzFrames(struct nupad_s *pad, i32 frames, i32 a);
extern "C" void NewRumble(struct nupad_s *pad, f32 strength, i32 a);

i32 FUN_005c3fb0(WORLDINFO_s *world, GameObject_s *obj) {
    i32 heavy = 0;
    i32 on_foot = 0;
    i32 smash = 0;
    i32 keep = 0;
    i32 hits = 0;
    i32 special_hits = 0;
    i32 count = 0;
    nuvec_s *positions[5];
    f32 radii[5];
    i32 i;
    i32 no_soft;
    GIZMOBLOWUP_s *blowup;
    if (obj == NULL || (!(obj->b1fc & 0x80) && !(((u8 *)obj)[0x137e] & 1))) {
        return 0;
    }
    no_soft = (((CharData005c3fb0 *)obj->p54)->game_character->flags_fc >> 25) & 1;
    if (!(((CharData005c3fb0 *)obj->p54)->model_flags & 0x2000) && obj->p1158 == NULL) {
        on_foot = 1;
    } else {
        if (g_unk00ac93ac == 0 || (((CharData005c3fb0 *)obj->p54)->game_character->flags_f0 & 0x1000)) {
            smash = 1;
        }
        heavy = 1;
    }
    if (g_unk0093459c != 0) {
        positions[0] = (nuvec_s *)&obj->v80;
        radii[0] = obj->radius;
        count = 1;
        if (((CharData005c3fb0 *)obj->p54)->game_character->awkward_locator[0] != -1) {
            count = FUN_00633aa0((Unk675ab0Obj *)obj, (void **)&positions[1], NULL, &radii[1], 4) + 1;
        }
    }
    blowup = (GIZMOBLOWUP_s *)world->gizmo_blowups;
    for (i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
        i32 type;
        if ((blowup->flags & 1) || !(blowup->flags & 0x800000) || !(blowup->flags & 0x4000)) {
            continue;
        }
        if ((blowup->draw_flags & 0x200) && no_soft) {
            continue;
        }
        if (heavy && !(blowup->draw_flags & 0x200)) {
            continue;
        }
        if (on_foot && !(blowup->draw_flags & 8)) {
            continue;
        }
        if (!smash && (blowup->draw_flags & 0x202) == 0x202) {
            continue;
        }
        if (blowup->flags & 0x2040000) {
            continue;
        }
        i32 hit = 0;
        if (blowup->fb8 != 0.0f) {
            if (g_unk0093459c != 0) {
                for (i32 j = 0; !hit && j < count; j++) {
                    f32 distance = NuVecDistSqr(&blowup->mid_position, positions[j], NULL);
                    f32 radius = radii[j] + blowup->fb8;
                    if (distance < radius * radius) {
                        hit = 1;
                    }
                }
            } else {
                f32 dx = obj->v80.x - blowup->mid_position.x;
                f32 dy = obj->v80.y - blowup->mid_position.y;
                f32 dz = obj->v80.z - blowup->mid_position.z;
                if (dx * dx + dy * dy + dz * dz < blowup->fb8 * blowup->fb8) {
                    hit = 1;
                }
            }
        } else {
            hit = 1;
        }
        if (blowup->fb8 == 0.0f || hit) {
            if (heavy) {
                blowup->flags |= 0x10;
                type = 5;
            } else {
                blowup->flags |= 0x20;
                type = 4;
            }
            void *anim = NuSpecialGetInstAnim(&blowup->type->animated_special);
            if (blowup->fc4 > 0.0f) {
                blowup->flags |= 0x40000;
                blowup->fc0 = blowup->fc4;
            } else if (anim != NULL) {
                if (!(blowup->flags & 0x80000)) {
                    blowup->flags |= 0x2080000;
                    blowup->fc8 = 0.0f;
                } else {
                    keep = 1;
                }
            } else {
                keep = 1;
            }
            if (keep) {
                GizmoBlowupBlowup(blowup, 1, type, 1, obj, 1);
                hits++;
                if ((blowup->draw_flags & 0x202) == 0x202) {
                    special_hits++;
                }
            }
        }
    }
    if (special_hits > 0) {
        Hint_SetComplete(g_unk009369d0);
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        GameCam_HitJudder();
        NewBuzzFrames(((Pad005c3fb0 *)obj->p112c)->pad, 2, 0);
        NewRumble(((Pad005c3fb0 *)obj->p112c)->pad, 0.7f, 0);
    } else if (hits > 0) {
        GameCam_HitJudder();
        NewBuzzFrames(((Pad005c3fb0 *)obj->p112c)->pad, 2, 0);
    }
    return hits;
}

struct MoveObj;

struct BTWorld_s;
extern i32 (*g_unk00ac73b0)(WORLDINFO_s *world, MoveObj *object);

void *FUN_005c3ba0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                   i32 bolt_id, i32 require);

extern i32 g_unk00ac73b4;
extern i32 g_unk0096110c;
struct Unk675ab0Obj;
int FUN_00675ab0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals, int count);
extern i32 g_unk00960e30;
void GameCam_HitJudder(void);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);

void GizmoBlowupVisibilityOverrides(WORLDINFO *world) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    GIZMOBLOWUPTYPE *type;
    i32 index;
    for (index = 0; index < world->gizmo_blowup_count; ++index, ++blowup) {
        if ((blowup->type->animation_flags & GIZMOBLOWUPTYPE_AT_SPECIAL) && !(blowup->draw_flags & BLOWUP_OPTION_SPECIAL_ANIMATION)) {
            NuSpecialSetVisibility(&blowup->type->animated_special, 0);
        }
    }
    for (index = 0; index < world->gizmo_blowup_type_count; ++index) {
        type = &world->gizmo_blowup_types[index];
        if (NuSpecialExistsFn(&type->decal_special)) {
            NuSpecialSetVisibility(&type->decal_special, 0);
        }
    }
}

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 GizmoBlowupTypeGetCount(WORLDINFO_s *world) {
    if (world == NULL) {
        return -1;
    }
    return world->gizmo_blowup_type_count;
}

extern "C" char *GizmoBlowupTypeGetNameFromIndex(WORLDINFO *world, i32 index) {
    GIZMOBLOWUPTYPE *type;
    if (world == NULL || index == -1 || index > world->gizmo_blowup_type_count) {
        return NULL;
    }
    type = &world->gizmo_blowup_types[index];
    return NuStrLen(type->name) != 0 ? type->name : NULL;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 GizmoBlowupTypeGetIndexFromName(WORLDINFO_s *world, char *name) {
    if (name == NULL || world == NULL) {
        return -1;
    }
    GIZMOBLOWUPTYPE_s *type = (GIZMOBLOWUPTYPE_s *)world->gizmo_blowup_types;
    for (i32 i = 0; i < world->gizmo_blowup_type_count; i++, type++) {
        if (NuStrICmp(name, type->name) == 0) {
            return i;
        }
    }
    return -1;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *position) {
    char *name = GizmoBlowupTypeGetNameFromIndex(world, type_index);
    if (name != NULL) {
        GIZMOBLOWUPTYPE_s *type = (GIZMOBLOWUPTYPE_s *)GizmoBlowup_FindType(name, world);
        if (type != NULL) {
            GIZMOBLOWUP_s blowup;
            memset(&blowup, 0, sizeof(blowup));
            blowup.type = type;
            i32 flags = 7;
            if (blowup.fbc > 0.0f) {
                flags = 15;
            }
            GizmoBlowUp_AddEffects(position, (GIZMOBLOWUP *)&blowup, 0, flags, NULL);
            GameAudio_PlaySfx(0x3c, position, 0, 0);
        }
    }
}

void GizmoBlowupResetNameTable(void) {
    memset(GizmoBlowupNameTable, 0, sizeof(GizmoBlowupNameTable));
    GizmoBlowupNameCount = 0;
}

i32 GizmoBlowupGetNameTableId(char *name) {
    i32 i;
    for (i = 0; i < GizmoBlowupNameCount; ++i) {
        if (!NuStrICmp(GizmoBlowupNameTable[i], name)) {
            return i;
        }
    }
    if (GizmoBlowupNameCount < 32) {
        NuStrNCpy(GizmoBlowupNameTable[GizmoBlowupNameCount], name, sizeof(GizmoBlowupNameTable[GizmoBlowupNameCount]));
        GizmoBlowupNameCount++;
        return GizmoBlowupNameCount - 1;
    }
    return -1;
}

i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO *world, i32 id) {
    char *name;
    GIZMOBLOWUPTYPE *type;
    i32 i;
    if (id >= 0 && id < GizmoBlowupNameCount && (name = GizmoBlowupNameTable[id]) != NULL) {
        type = world->gizmo_blowup_types;
        for (i = 0; i < world->gizmo_blowup_type_count; ++i, ++type) {
            if (!NuStrICmp(type->name, name)) {
                return i;
            }
        }
    }
    return -1;
}

GIZMOBLOWUP *FindNearestGizmoBlowUp(WORLDINFO *world, NUVEC *position, f32 max_distance_squared) {
    GIZMOBLOWUP *nearest;
    f32 nearest_distance;
    i32 index;
    i32 count;
    if (world == NULL) {
        return NULL;
    }
    count = world->gizmo_blowup_count;
    if (count <= 0) {
        return NULL;
    }
    if (position == NULL) {
        return NULL;
    }
    nearest_distance = max_distance_squared;
    nearest = NULL;
    for (index = 0; index < count; ++index) {
        GIZMOBLOWUP *blowup = &world->gizmo_blowups[index];
        if ((blowup->status_flags & BLOWUP_STATUS_ACTIVE) != 0 && (blowup->status_flags & BLOWUP_STATUS_BLOWN_UP) == 0 &&
            (blowup->status_flags & BLOWUP_STATUS_VISIBLE) != 0) {
            f32 dx = blowup->position.x - position->x;
            f32 dy = blowup->position.y - position->y;
            f32 dz = blowup->position.z - position->z;
            f32 distance = dx * dx + dy * dy + dz * dz;
            if (distance < max_distance_squared && distance < nearest_distance) {
                nearest_distance = distance;
                nearest = blowup;
            }
        }
    }
    return nearest;
}

i32 GizmoBlowupNameCount = 0;
char GizmoBlowupNameTable[32][32] = {0};
