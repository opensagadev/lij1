// gameapi/unk_005c4a60.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>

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

extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 a, i32 b);

typedef struct UNK005d2350_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 blowup_sfx; // 0xec
} UNK005d2350;

UNK005d2350 *Unk005d2350(i32 id);

void Blowup_Reset(GIZMOBLOWUP_s *blowup);
struct nuvec_s;

#define CABLE_P4(p) (*(u8 **)((u8 *)(p)->cable157c + 4))
#define CABLE_FLAGS(c) ((*(u8 **)(*(u8 **)((c) + 0x54) + 0x24))[0x144])

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

typedef struct TRANSFORM_TYPE_s {
    char *name; // 0x00
    u8 *id;     // 0x04
} TRANSFORM_TYPE_s;

TRANSFORM_TYPE_s *TransformTypes;
i32 NumTransformTypes;

void RegisterTransformTypes(TRANSFORM_TYPE_s *types, i32 count) {
    NumTransformTypes = 0;
    if (types != NULL && count >= 1 && count <= 3) {
        TransformTypes = types;
        for (; types->name != NULL; types++) {
            NumTransformTypes++;
            *types->id = NumTransformTypes;
        }
    }
}

void Blowup_Activate(GIZMO *gizmo, i32 enabled) {
    if (gizmo == NULL) {
        return;
    }
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)gizmo->object;
    if (!blowup->activated && enabled) {
        blowup->b122_0 = 0;
        blowup->secondary = 0;
    }
    blowup->activated = enabled != 0;
    blowup->b122_5 = enabled != 0;
    NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
    if (anim != NULL) {
        if (!enabled) {
            anim->playing = 0;
            return;
        }
        if (blowup->anim_playing) {
            anim->playing = 1;
        }
    }
    if (enabled) {
        Blowup_Reset(blowup);
        if (blowup->type->sfx1 != -1) {
            GameAudio_PlaySfxById(blowup->type->sfx1, &blowup->mid_position, 0, 0);
        }
    }
}

i32 Blowup_ActivateRev(GIZMO *gizmo, i32 active, i32 flags) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 1;
    }
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)gizmo->object;
    if (flags & 1) {
        if (blowup->activated) {
            return active;
        }
        return active == 0;
    }
    Blowup_Activate(gizmo, active == 0);
    return 1;
}

#define CAM_F(o) (*(f32 *)((u8 *)GameCam + (o)))
