// legoapi/gizmoblowups_005bf7d0.cpp: ported from saga-pc.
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

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Studs the level's blowups release (TotalLevelCoinTally). */
u32 GizmoBlowups_TotalScore(WORLDINFO *world) {
    GIZMOBLOWUP *blowup = world->gizmo_blowups;
    u32 total = 0;
    i32 i;
    if (blowup != NULL) {
        for (i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
            total += blowup->score_multiplier * blowup->score;
        }
    }
    return total;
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
    u8 pada0[0xa4 - 0xa0];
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

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowups_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZMOBLOWUPTYPE_s *type = (GIZMOBLOWUPTYPE_s *)world->gizmo_blowup_types;
    for (i32 i = 0; i < world->gizmo_blowup_type_count; i++, type++) {
        if (type->sfx0 != -1) {
            AddLevelSfxFromId(type->sfx0, sfx_ids, sfx_count, max_sfx);
        }
        if (type->sfx1 != -1) {
            AddLevelSfxFromId(type->sfx1, sfx_ids, sfx_count, max_sfx);
        }
    }
}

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

// from lb1 gameapi/gizmoblowups_unk.cpp
GIZMOBLOWUPTYPE *GizmoBlowupTypeAdd(WORLDINFO_s *world, nuhspecial_s *special, i32 flags, i32 *result) {
    i32 i;
    GIZMOBLOWUPTYPE_s *type;
    NUINSTANIM_UNK *anim;
    for (i = 0; i < world->gizmo_blowup_type_count; ++i) {
        if (NuSpecialCompare(&world->gizmo_blowup_types[i].animated_special, special) != 0 &&
            ((world->gizmo_blowup_types[i].animation_flags & 0x2000) || flags != 0)) {
            *result = 0;
            return NULL;
        }
    }
    if (world->gizmo_blowup_type_count >= world->current_level->max_gizmoblowuptypes) {
        return NULL;
    }
    type = (GIZMOBLOWUPTYPE_s *)&world->gizmo_blowup_types[world->gizmo_blowup_type_count];
    if (special != NULL && NuSpecialExistsFn(special)) {
        type->animated_special = *special;
        NuStrCpy(type->name, NuSpecialGetName(&type->animated_special));
    }
    for (i = 0; i < 2; ++i) {
        type->particle_types[i] = -1;
    }
    for (i = 4; i < 7; ++i) {
        type->particle_types[i] = -1;
    }
    for (i = 2; i < 4; ++i) {
        type->particle_types[i] = -1;
    }
    type->effect_flags = 100;
    type->bff = 1;
    type->animation_flags = 0xc000;
    type->b106 = -1;
    if (flags != 0) {
        type->animation_flags = 0xe000;
    }
    type->animation_start_frame = 1.0f;
    anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&type->animated_special);
    if (anim != NULL) {
        type->animation_end_frame = NuAnimEndFrameOld((*(void ***)((u8 *)type->animated_special.scene + 0x54))[anim->anim_ix]);
    } else {
        type->animation_end_frame = 1.0f;
    }
    type->animation_base_frame = 1.0f;
    type->f9c = 0.0f;
    type->sfx0 = -1;
    type->f84 = 1.0f;
    type->sfx1 = -1;
    GameAntiNodeData_Init(type->anti_node_data, special);
    world->gizmo_blowup_type_count++;
    return (GIZMOBLOWUPTYPE *)type;
}

void GizmoBlowupTypeRemove(GIZMOBLOWUPTYPE *type, WORLDINFO *world) {
    GIZMOBLOWUPTYPE *types;
    GIZMOBLOWUPTYPE *last_allocated_type;
    GIZMOBLOWUPTYPE *moved_type;
    GIZMOBLOWUPTYPE *slot;
    i32 i;
    if (world == NULL || world->gizmo_blowup_type_count <= 0 || type == NULL) {
        return;
    }
    types = world->gizmo_blowup_types;
    if (type < types) {
        return;
    }
    if (type > types + world->current_level->max_gizmoblowuptypes) {
        return;
    }
    last_allocated_type = types + world->current_level->max_gizmoblowuptypes - 1;
    if (type < last_allocated_type) {
        for (moved_type = type + 1; moved_type <= last_allocated_type; ++moved_type) {
            for (i = 0; i < world->gizmo_blowup_count; ++i) {
                GIZMOBLOWUP *instance = &world->gizmo_blowups[i];
                GIZMOBLOWUPTYPE *assigned = instance->type;
                if (assigned == moved_type) {
                    instance->type = assigned - 1;
                }
            }
        }
    }
    slot = type;
    while (slot != world->gizmo_blowup_types + (world->gizmo_blowup_type_count - 1)) {
        *slot = *(slot + 1);
        ++slot;
    }
    memset(slot, 0, sizeof(*slot));
    --world->gizmo_blowup_type_count;
}
