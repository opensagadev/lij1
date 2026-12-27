// gameapi/unk_005bedb0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>

extern "C" void *GizmoBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void PlatOnOff(i32 id, i32 on);
extern u32 flagremaptab[32][2];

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

i32 Blowup_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_gizmoblowups : 0;
}

char *Blowup_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZMOBLOWUP_s *)gizmo->object)->name : NULL;
}

extern char *Blowup_OutputName[4];

char *Blowup_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return output_index >= 0 && output_index < 4 ? Blowup_OutputName[output_index] : NULL;
}

i32 Blowup_GetNumOutputs(GIZMO *gizmo) {
    return 4;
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
