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

struct GIZMOBLOWUPTYPE_s {
    nuhspecial_s emit_specials[4]; // 0x00
    nuhspecial_s animated_special; // 0x30
    nuhspecial_s decal_special;    // 0x3c
    nuhspecial_s shadow_special;   // 0x48
    nuhspecial_s burst_special;    // 0x54
    u8 pad60[0x78 - 0x60];
    f32 f78;                   // 0x78
    u32 animation_flags;       // 0x7c
    i32 effect_flags;          // 0x80
    f32 f84;                   // 0x84
    f32 animation_start_frame; // 0x88
    f32 animation_end_frame;   // 0x8c
    f32 animation_base_frame;  // 0x90
    f32 f94;                   // 0x94
    f32 f98;                   // 0x98
    f32 f9c;                   // 0x9c
    u8 pada0_a0[4];
    i16 particle_types[9];          // 0xa4
    u16 count;                      // 0xb6
    u8 anti_node_data[0xdc - 0xb8]; // 0xb8
    char name[0x20];                // 0xdc
    u8 bfc;                         // 0xfc
    u8 bfd;                         // 0xfd
    u8 bfe;                         // 0xfe
    i8 bff;                         // 0xff
    u8 b100;                        // 0x100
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

struct MoveObj;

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
    i16 debris_moving[66];
    u16 debris_moving_count[66];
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
