// gameapi/unk_005bedb0.cpp: ported from lb1.

#include <new>
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 blowup_gizmotype_id = -1;
}
i32 g_unk0093459c = 1;
u32 flagremaptab[32][2] = {{1, 2},
                           {2, 64},
                           {4, 1},
                           {8, 4},
                           {16, 8},
                           {32, 16},
                           {64, 32},
                           {128, 128},
                           {256, 256},
                           {512, 512},
                           {1024, 1024},
                           {2048, 2048},
                           {4096, 4096},
                           {8192, 0x20000000},
                           {0x4000, 0x8000},
                           {0x8000, 0x10000},
                           {0x10000, 0x20000},
                           {0x20000, 0x40000},
                           {0x40000, 0x80000},
                           {0x80000, 0x100000},
                           {0x100000, 0x200000},
                           {0x200000, 0x400000},
                           {0x400000, 0x800000},
                           {0x800000, 0x1000000},
                           {0x1000000, 0x2000000},
                           {0x2000000, 0x4000000},
                           {0x4000000, 0x10000000},
                           {0x8000000, 0x40000000},
                           {0x10000000, 0x4000},
                           {0x20000000, 0x8000000},
                           {0x40000000, 8192},
                           {0x80000000, 0x80000000}};
char *Blowup_OutputName[4] = {"Blownup", "Punched", "Plugging", "BeenPickedUp"};
f32 g_unk009346b4 = 10.0f;
i32 g_unk009346b8 = 1;

extern "C" void *GizmoBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void PlatOnOff(i32 id, i32 on);

static f32 NuSinApprox(i32 angle) {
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

f32 Unk_InlineUser_005bece0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_005bed80(i32 angle) {
    return NuCosApprox(angle);
}

u32 RemapTypeFlagToBlowupFlag(u32 flag) {
    i32 i;
    for (i = 0; i < 32; ++i) {
        if (flagremaptab[i][0] == flag) {
            return flagremaptab[i][1];
        }
    }
    return 0;
}

u32 RemapAllTypeFlagsToBlowupFlags(u32 flags) {
    u32 result = 0;
    i32 bit;
    for (bit = 0; bit < 32; ++bit) {
        u32 flag = flags & (1 << bit);
        if (flag != 0) {
            result |= RemapTypeFlagToBlowupFlag(flag);
        }
    }
    return result;
}

struct Unk5d87d0Vec {
    i32 x;
    i32 y;
    i32 z;
};

struct Unk5d87d0Type {
    char pad0[0x30];
    Unk5d87d0Vec v30;
    char pad3c[0xdc - 0x3c];
    char name[0x20];
    char pad_fc[0x102 - 0xfc];
    i16 sfx0;
    i16 sfx1;
    i8 b106;
    char pad107[0x10c - 0x107];
};

struct PLAYERITEMTYPE_s {
    u8 pad0[0xf4 - 0x0];
    Unk5d87d0Vec v0f4;
};

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

// from lb1 gameapi/gizmoblowups_unk.cpp
void InitPredefinedBlowupTypes(WORLDINFO_s *world) {
    if (world != 0 && world->gizmo_blowup_types != 0) {
        Unk5d87d0Type *types = (Unk5d87d0Type *)world->gizmo_blowup_types + world->current_level->max_gizmoblowuptypes;
        Unk5d87d0Type *t;
        PLAYERITEMTYPE_s *item;
        i32 n;
        i32 j;
        memset(types, 0, 0x4300);
        t = (Unk5d87d0Type *)world->gizmo_blowup_types;
        for (n = 0; n < world->current_level->max_gizmoblowuptypes + 0x40; n++) {
            t->b106 = -1;
            t->sfx0 = -1;
            t->sfx1 = -1;
            t++;
        }
        world->gizmo_blowup_extra_types = 0;
        n = 0;
        item = PlayerItemType_Get005d2350(0);
        if (item != 0) {
            t = types;
            do {
                if (n >= 0x40) {
                    break;
                }
                for (j = 0; j < world->gizmo_blowup_extra_types; j++) {
                    if (NuStrICmp(types[j].name, (const char *)item) == 0) {
                        types[j].b106 = n;
                        types[j].v30 = item->v0f4;
                        goto next;
                    }
                }
                t->b106 = n;
                t->v30 = item->v0f4;
                NuStrNCpy(t->name, (const char *)item, 0x20);
                t++;
                world->gizmo_blowup_extra_types++;
            next:
                n++;
                item = PlayerItemType_Get005d2350(n);
            } while (item != 0);
        }
        *(Unk5d87d0Type **)((char *)world + 0x51e4) = types;
    }
}

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 InitGizmoBlowupTypes(WORLDINFO_s *world) {
    world->gizmo_blowup_types = NULL;
    world->gizmo_blowup_type_count = 0;
    if (world->current_level->max_gizmoblowuptypes == 0) {
        return 0;
    }
    world->gizmo_blowup_types = (GIZMOBLOWUPTYPE_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                                                     (world->current_level->max_gizmoblowuptypes + 0x40) * 0x10c);
    return world->gizmo_blowup_types != NULL;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 InitGizmoBlowups(WORLDINFO_s *world) {
    world->gizmo_blowups = NULL;
    world->gizmo_blowup_count = 0;
    if (world->current_level->max_gizmoblowups == 0) {
        return 0;
    }
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->gizmo_blowups =
        (GIZMOBLOWUP_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_gizmoblowups * sizeof(GIZMOBLOWUP_s));
    return world->gizmo_blowups != NULL;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 InitGizmoBlowupsMtxBuffer(WORLDINFO_s *world) {
    world->gizmo_blowup_mtx_buffer = NULL;
    world->buf104.addr = (world->buf104.addr + 0x7f) & ~0x7f;
    world->gizmo_blowup_mtx_buffer = (numtx_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x8000);
    numtx_s *mtx = world->gizmo_blowup_mtx_buffer;
    for (i32 i = 0x200; i != 0; i--) {
        *mtx++ = numtx_identity;
    }
    return world->gizmo_blowup_mtx_buffer != NULL;
}

i32 InitGizmoBlowups(WORLDINFO_s *world);

// from lb1 gameapi/gizmoblowups_unk.cpp
void *gizmoblowup_reservebuffers(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    InitGizmoBlowupTypes(world);
    InitGizmoBlowups(world);
    InitGizmoBlowupsMtxBuffer(world);
    return world->gizmo_blowups;
}

i32 Blowup_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_gizmoblowups : 0;
}

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/gizmoblowups_unk.cpp
void Blowup_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 index = 0; index < world->gizmo_blowup_count; index++) {
        if (NuStrLen(world->gizmo_blowups[index].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->gizmo_blowups[index]);
        }
    }
}

char *Blowup_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZMOBLOWUP_s *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 Blowup_GetOutput(GIZMO *gizmo, i32 output_index, i32 unused) {
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)gizmo->object;
    switch (output_index) {
        case 0:
            if (blowup->blown_up) {
                return 1;
            }
            break;
        case 1:
            if (blowup->punched) {
                return 1;
            }
            break;
        case 2:
            if (blowup->secondary) {
                return 1;
            }
            break;
        case 3:
            if (blowup->b122_0) {
                return 1;
            }
            break;
    }
    return 0;
}

char *Blowup_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return output_index >= 0 && output_index < 4 ? Blowup_OutputName[output_index] : NULL;
}

i32 Blowup_GetNumOutputs(GIZMO *gizmo) {
    return 4;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
void gizmoblowup_PreLoad(void *world_ptr, f32 value) {
    *(f32 *)((u8 *)world_ptr + 0x124) = value;
}

void GameAntinode_UnregisterAntiNode(void *system, void *node);

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible) {
    blowup->visible = visible != 0;
    if (blowup->platform_id != -1) {
        PlatOnOff(blowup->platform_id, visible);
    }
    if (!blowup->visible && blowup->antinode != NULL) {
        GameAntinode_UnregisterAntiNode(WORLD->game_antinode_sys, blowup->antinode);
        blowup->antinode = NULL;
    } else if (blowup->visible && blowup->antinode == NULL) {
        blowup->b16 = 1;
    }
}

// from lb1 gameapi/unk_005b2cc0.cpp
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);

void GizmoBlowup_GizmoSetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)gizmo->object, visible);
    }
}

i32 Blowup_GetVisibility(GIZMO *gizmo) {
    if (gizmo != NULL && ((GIZMOBLOWUP_s *)gizmo->object)->visible) {
        return 1;
    }
    return 0;
}

nuvec_s *GizmoBlowup_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((GIZMOBLOWUP_s *)gizmo->object)->position;
}

void *Blowup_AllocateProgressData(variptr_u *buffer, variptr_u *buffer_end) {
    return GizmoBufferAlloc(buffer, buffer_end, 0x180);
}

typedef struct BLOWUPPROGRESS_s {
    u32 blown_up[16];  // 0x00
    u32 activated[16]; // 0x40
    u32 visible[16];   // 0x80
    u32 secondary[16]; // 0xc0
    u32 b122[16];      // 0x100
    u32 f140[16];      // 0x140
} BLOWUPPROGRESS;

void Blowup_ClearProgress(void *world, void *progress_ptr) {
    BLOWUPPROGRESS *progress = (BLOWUPPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->blown_up, 0, sizeof(progress->blown_up));
        memset(progress->activated, -1, sizeof(progress->activated));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->secondary, 0, sizeof(progress->secondary));
        memset(progress->b122, 0, sizeof(progress->b122));
        memset(progress->f140, -1, sizeof(progress->f140));
    }
}

// from lb1 gameapi/gizmoblowups_unk.cpp
void Blowup_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    BLOWUPPROGRESS *progress = (BLOWUPPROGRESS *)progress_ptr;
    Blowup_ClearProgress(world, progress);
    if (progress == NULL || world == NULL || world->gizmo_blowups == NULL) {
        return;
    }
    GIZMOBLOWUP_s *blowup = world->gizmo_blowups;
    for (i32 i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
        if (i >= 512) {
            break;
        }
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        if (blowup->blown_up) {
            progress->blown_up[word] |= bit;
        }
        if (!blowup->visible) {
            progress->visible[word] &= ~bit;
        }
        if (!blowup->activated) {
            progress->activated[word] &= ~bit;
        }
        if (blowup->secondary) {
            progress->secondary[word] |= bit;
        }
        if (blowup->b122_0) {
            progress->b122[word] |= bit;
        }
        if (blowup->b122_5) {
            progress->f140[word] |= bit;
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

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

typedef struct UNK005EE1A0_s {
    u8 gap0[0x30 - 0x0];
    u64 flags;
    u8 gap38[0xe0 - 0x38];
    i16 blowup_sfx;
    u8 pade2[0xe4 - 0xe2];
} UNK005EE1A0;

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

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
void Blowup_Reset(GIZMOBLOWUP_s *blowup) {
    blowup->scale = 1.0f;
    blowup->b122_5 = 1;
    blowup->blown_up = 0;
    blowup->b15 = 0;
    blowup->b24 = 0;
    blowup->b29 = 0;
    blowup->visible = 1;
    blowup->activated = 1;
    blowup->b11c = blowup->b11d;
    blowup->b11a = blowup->b11b;
    NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
    if (anim != NULL && anim->playing) {
        blowup->anim_playing = 1;
        if (anim->repeating) {
            blowup->b19 = 1;
            blowup->b22 = 1;
        }
    }
    blowup->position = blowup->initial_position;
    blowup->b16 = 1;
    if (blowup->type != NULL && blowup->type->b106 != -1) {
        blowup->sa8 = 0;
        UNK005EE1A0 *info = (UNK005EE1A0 *)PlayerItemType_Get005d2350(blowup->type->b106);
        if (info != NULL) {
            if (info->flags & 0x80000) {
                blowup->sa8 = 1;
            } else {
                blowup->sa8 = 4;
            }
        }
    } else {
        blowup->sa8 &= ~4;
    }
}

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

typedef struct UNK005d2350_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 blowup_sfx; // 0xec
} UNK005d2350;

UNK005d2350 *Unk005d2350(i32 id);

void Blowup_Reset(GIZMOBLOWUP_s *blowup);

extern "C" i32 BonusArea;
extern "C" i32 VehicleArea;

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);

void GizBlowup_Respawn(GIZMOBLOWUP_s *blowup) {
    if (blowup == NULL) {
        return;
    }
    Blowup_Reset(blowup);
    if (BonusArea != 0 && VehicleArea != 0 && (blowup->draw_flags & 0x1000000)) {
        if (NuSpecialExistsFn(&blowup->type->animated_special)) {
            NuSpecialSetVisibility(&blowup->type->animated_special, 0);
        }
    } else if (blowup->visible) {
        NuSpecialSetVisibility(&blowup->type->animated_special, 1);
    }
    if (NuSpecialExistsFn(&blowup->type->decal_special)) {
        NuSpecialSetVisibility(&blowup->type->decal_special, 0);
    }
    blowup->fc8 = 0.0f;
    blowup->flags &= 0xfdf1e401;
    blowup->b11a = blowup->b11b;
    blowup->b11c = blowup->b11d;
    NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
    if (anim != NULL) {
        if (BonusArea != 0 && VehicleArea != 0 && (blowup->draw_flags & 0x1000000) && blowup->anim_playing) {
            anim->playing = 1;
        }
        if (anim->playing && anim->repeating) {
            blowup->b19 = 1;
            blowup->b22 = 1;
        }
    }
    if (blowup->platform_id != -1) {
        PlatOnOff(blowup->platform_id, 1);
    }
    for (i32 i = 2; i < 4; i++) {
        if (blowup->type->particle_types[i] != -1) {
            i32 handle = -1;
            AddFiniteShotDebrisEffect(&handle, blowup->type->particle_types[i], &blowup->mid_position, 1);
        }
    }
}
struct nuvec_s;

#define CABLE_P4(p) (*(u8 **)((u8 *)(p)->cable157c + 4))
#define CABLE_FLAGS(c) ((*(u8 **)(*(u8 **)((c) + 0x54) + 0x24))[0x144])

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

#define CAM_F(o) (*(f32 *)((u8 *)GameCam + (o)))
