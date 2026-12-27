// gameapi/gizmoblowups_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>

extern "C" void PlatOnOff(i32 id, i32 on);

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

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

typedef struct UNK005d2350_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 blowup_sfx; // 0xec
} UNK005d2350;

UNK005d2350 *Unk005d2350(i32 id);

void Blowup_Reset(GIZMOBLOWUP_s *blowup);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern i32 g_unk0093994c; // default explosion debris type, -1 = none
struct APIDEBRISSYS_s;
struct nuvec_s;

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern f32 g_unklb1x009ca98c;

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

f32 GizmoBlowup_SetAutoSetReflectY(GIZMOBLOWUP_s *blowup, nuvec_s *position) {
    if (blowup == NULL) {
        return 0.0f;
    }
    if (blowup->platform_id) {
        PlatOnOff(blowup->platform_id, 0);
    }
    f32 ground = GameShadow(NULL, position, g_unklb1x009ca98c, -1);
    if (blowup->platform_id) {
        PlatOnOff(blowup->platform_id, 1);
    }
    if (ground != 2000000.0) {
        return ground - 0.0f;
    }
    return 0.0f;
}

void BlowupObjEmit_Stop(void *part) {
}

void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position) {
    if (g_unk0093994c != -1) {
        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, g_unk0093994c, position);
    }
}

void Blowup_ResetAtMtx(GIZMOBLOWUP_s *blowup, numtx_s *mtx) {
    if (blowup != NULL && mtx != NULL) {
        Blowup_Reset(blowup);
        *(numtx_s *)blowup = *mtx;
    }
}

extern "C" nuvec_s v000;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

#define CABLE_P4(p) (*(u8 **)((u8 *)(p)->cable157c + 4))
#define CABLE_FLAGS(c) ((*(u8 **)(*(u8 **)((c) + 0x54) + 0x24))[0x144])

extern "C" void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

void PlayAnim(NUINSTANIM_UNK *animation, f32 *playback, f32 speed, i32 backwards) {
    animation->playing = 1;
    if (speed >= 0.0f) {
        *playback = SeekLinearF(*playback, backwards ? 1.0f : -1.0f, speed);
    }
    animation->tfactor = *playback * animation->fparam1;
}

i32 GizmoBlowupTypeNameBlank(char *name) {
    for (i32 i = 0; i < 8; i++) {
        if (((i32 *)name)[i] != 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" i32 DeletePlatinst(i32 index);

void GizBlowup_DeleteSingleTerrain(GIZMOBLOWUP_s *blowup) {
    if (blowup == NULL) {
        return;
    }
    if (blowup->platform_id != -1) {
        DeletePlatinst(blowup->platform_id);
        blowup->platform_id = -1;
    }
    if (blowup->platform_id2 != -1) {
        DeletePlatinst(blowup->platform_id2);
        blowup->platform_id2 = -1;
    }
}

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern nuvec_s g_unk009334c8;

// the third angle goes through NuMtxPreRotateY here and in the decal/shadow
// matrices (0x686180 in all three)
extern "C" void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup) {
    if (blowup == NULL || blowup->type == NULL || !NuSpecialExistsFn(&blowup->type->animated_special)) {
        return;
    }
    nuvec_s position = blowup->position;
    *(numtx_s *)blowup = *NuSpecialGetDrawMtx(&blowup->type->animated_special);
    blowup->position = v000;
    NuMtxRotateY((numtx_s *)blowup, blowup->rot_y);
    NuMtxPreRotateX((numtx_s *)blowup, blowup->rot_x);
    NuMtxPreRotateY((numtx_s *)blowup, blowup->rot_z);
    NuMtxTranslate((numtx_s *)blowup, &position);
}

void GizmoBlowupGenDecalMatrix(GIZMOBLOWUP_s *blowup, numtx_s *m, i32 alternate) {
    if (blowup == NULL) {
        return;
    }
    NuMtxSetIdentity(m);
    if (alternate != 0) {
        NuMtxScaleU(m, blowup->decal_scale);
    } else {
        NuMtxScaleU(m, (1.0f - 10.0f * blowup->fc8) * blowup->decal_scale);
    }
    m->m32 = m->m31 = m->m30 = 0.0f;
    NuMtxRotateY(m, blowup->decal_rot_y);
    NuMtxPreRotateX(m, blowup->decal_rot_x);
    NuMtxPreRotateY(m, blowup->decal_rot_z);
    nuvec_s v;
    v.x = blowup->decal_offset.x + blowup->position.x;
    v.y = blowup->decal_offset.y + blowup->position.y;
    v.z = blowup->decal_offset.z + blowup->position.z;
    NuMtxTranslate(m, &v);
}

void GizmoBlowupGenShadowMatrix(GIZMOBLOWUP_s *blowup, numtx_s *m) {
    if (blowup == NULL) {
        return;
    }
    NuMtxSetIdentity(m);
    NuMtxSetScale(m, &g_unk009334c8);
    m->m32 = m->m31 = m->m30 = 0.0f;
    NuMtxRotateY(m, blowup->shadow_rot_y);
    NuMtxPreRotateX(m, blowup->shadow_rot_x);
    NuMtxPreRotateY(m, blowup->shadow_rot_z);
    nuvec_s v;
    v.x = blowup->shadow_offset.x + blowup->position.x;
    v.y = blowup->shadow_offset.y + blowup->position.y;
    v.z = blowup->shadow_offset.z + blowup->position.z;
    NuMtxTranslate(m, &v);
}

#define CAM_F(o) (*(f32 *)((u8 *)GameCam + (o)))
struct GameObject_s;
