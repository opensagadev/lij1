// gameapi/gizmoblowups_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>

void *GizmoBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void PlatOnOff(i32 id, i32 on);
extern u32 flagremaptab[32][2];

// FUNCTION: LEGOINDY 0x005bedb0
u32 RemapTypeFlagToBlowupFlag(u32 flag) {
    i32 i;
    for (i = 0; i < 32; ++i) {
        if (flagremaptab[i][0] == flag) {
            return flagremaptab[i][1];
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005bede0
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

struct Unklb1x_5d8_7d0Vec {
    i32 x;
    i32 y;
    i32 z;
};

struct PLAYERITEMTYPE_s {
    char pad0[0x100];
    Unklb1x_5d8_7d0Vec v100;
};

struct Unklb1x_5d8_7d0Type {
    char pad0[0x30];
    Unklb1x_5d8_7d0Vec v30;
    char pad3c[0xdc - 0x3c];
    char name[0x20];
    char pad_fc[0x102 - 0xfc];
    i16 sfx0;
    i16 sfx1;
    i8 b106;
    char pad107[0x10c - 0x107];
};

// FUNCTION: LEGOINDY 0x005bf180
i32 Blowup_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_gizmoblowups : 0;
}

// FUNCTION: LEGOINDY 0x005bf210
char *Blowup_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZMOBLOWUP_s *)gizmo->object)->name : NULL;
}

// GLOBAL: LEGOINDY 0x009346a0
extern char *Blowup_OutputName[4];

// FUNCTION: LEGOINDY 0x005bf2a0
char *Blowup_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return output_index >= 0 && output_index < 4 ? Blowup_OutputName[output_index] : NULL;
}

// FUNCTION: LEGOINDY 0x005bf2c0
i32 Blowup_GetNumOutputs(GIZMO *gizmo) {
    return 4;
}

// FUNCTION: LEGOINDY 0x005bf3a0
i32 Blowup_GetVisibility(GIZMO *gizmo) {
    if (gizmo != NULL && ((GIZMOBLOWUP_s *)gizmo->object)->visible) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005bf3c0
nuvec_s *GizmoBlowup_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((GIZMOBLOWUP_s *)gizmo->object)->position;
}

// FUNCTION: LEGOINDY 0x005bf3d0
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

// FUNCTION: LEGOINDY 0x005bf3f0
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

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 a, i32 b);

typedef struct UNK005d2350_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 blowup_sfx; // 0xec
} UNK005d2350;

UNK005d2350 *Unk005d2350(i32 id);

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 a, i32 b);

// Not paired with a LIJ1 address: the functions here need it.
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
        UNK005d2350 *info = Unk005d2350(blowup->type->b106);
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

// GLOBAL: LEGOINDY 0x00acc584
extern i32 BonusArea;
// GLOBAL: LEGOINDY 0x00acc6cc
extern i32 VehicleArea;

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

int NuSpecialExistsFn(nuhspecial_s *sp);

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);

// FUNCTION: LEGOINDY 0x005bf650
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

// GLOBAL: LEGOINDY 0x0093994c
extern i32 g_unk0093994c; // default explosion debris type, -1 = none
struct APIDEBRISSYS_s;
struct nuvec_s;

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
// GLOBAL: LEGOINDY 0x0081dfe4
extern f32 g_unklb1x009ca98c;

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

// FUNCTION: LEGOINDY 0x005bfb70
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

struct Unk5d9580Buf {
    char d[0x12c];
};

struct Unklb1x_5d9_5e0Obj {
    char pad0[0x12c];

    struct {
        char pad[0xf0];
        u16 f0;
    } *p12c;

    char pad130[0x5224 - 0x130];
    i32 n5224;
    i32 n5228;
    char *p522c;
    Unk5d9580Buf *arr5230;
    char pad5234[0x5258 - 0x5234];
    i32 n5258;
};

struct Unk5d95e0Elem {
    char pad[0xb0];
    char *key;
    char pad2[0x12c - 0xb4];
};

// FUNCTION: LEGOINDY 0x005bfdd0
void BlowupObjEmit_Stop(void *part) {
}

// FUNCTION: LEGOINDY 0x005bfe70
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position) {
    if (g_unk0093994c != -1) {
        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, g_unk0093994c, position);
    }
}

// FUNCTION: LEGOINDY 0x005c0470
void Blowup_ResetAtMtx(GIZMOBLOWUP_s *blowup, numtx_s *mtx) {
    if (blowup != NULL && mtx != NULL) {
        Blowup_Reset(blowup);
        *(numtx_s *)blowup = *mtx;
    }
}

typedef struct BLOWUPPLUG_s {
    u8 pad0[0x28];
    i32 blowup_ix; // 0x28
    u8 pad2c[0x44 - 0x2c];
} BLOWUPPLUG;

typedef struct BLOWUPPLUGSYS_s {
    BLOWUPPLUG *plugs; // 0x00
    i32 count;         // 0x04
} BLOWUPPLUGSYS;

// GLOBAL: LEGOINDY 0x00aaaf9c
extern nuvec_s v000;

typedef struct BLOWUPHITOBJ_s {
    u8 pad0[0x80];
    nuvec_s pos; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u32 flags; // 0x1fc
    u8 pad200[0x257 - 0x200];
    u8 b257; // 0x257
    u8 pad258[0x1544 - 0x258];
    f32 f1544; // 0x1544
} BLOWUPHITOBJ;

f32 SeekLinearF(f32 current, f32 target, f32 step);

#define CABLE_P4(p) (*(u8 **)((u8 *)(p)->cable157c + 4))
#define CABLE_FLAGS(c) ((*(u8 **)(*(u8 **)((c) + 0x54) + 0x24))[0x144])

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

typedef struct BlowupOpponentObj_s {
    u8 pad0[0x50];
    void *anims; // 0x50
    u8 pad54[0x5a - 0x54];
    u16 angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s pos; // 0x80
    u8 pad8c[0x17c - 0x8c];
    f32 top; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 bottom; // 0x188
    u8 pad18c[0x1dc - 0x18c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u8 b1fc; // 0x1fc
    u8 pad1fd[0x24a - 0x1fd];
    i16 platform; // 0x24a
    u8 b24c;      // 0x24c
    u8 pad24d[0x15b8 - 0x24d];
    i16 platform2; // 0x15b8
} BlowupOpponentObj;

typedef struct BlowupBoltType_s {
    u8 pad0[0x3a];
    u8 damage; // 0x3a
    u8 pad3b[0x58 - 0x3b];
    u64 flags; // 0x58
} BlowupBoltType;

typedef struct BlowupBolt_s {
    BlowupBoltType *type; // 0x00
    u8 pad04[0x88 - 0x04];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0xf0 - 0xb8];
    u64 flags; // 0xf0
} BlowupBolt;

typedef struct GizForceBoltSys_s {
    u8 pad0[0xc];
    void (*stop_targeting)(void *owner, nuvec_s *points, i32 flag); // 0x0c
} GizForceBoltSys;

struct Unklb1x_5dd_a90View {
    char pad0[0x5234];
    i32 list_count;
    GIZMOBLOWUP_s **list;
};

f32 SeekLinearF(f32 current, f32 target, f32 step);

struct BoltTypeKw_s {
    u8 pad0[0x58];
    u64 flags; // 0x58
    u8 pad60[0x64 - 0x60];
    f32 near_dist;  // 0x64
    f32 mid_dist;   // 0x68
    u16 near_angle; // 0x6c
    u16 mid_angle;  // 0x6e
    u16 far_angle;  // 0x70
};

// FUNCTION: LEGOINDY 0x005c1460
void PlayAnim(NUINSTANIM_UNK *animation, f32 *playback, f32 speed, i32 backwards) {
    animation->playing = 1;
    if (speed >= 0.0f) {
        *playback = SeekLinearF(*playback, backwards ? 1.0f : -1.0f, speed);
    }
    animation->tfactor = *playback * animation->fparam1;
}

// FUNCTION: LEGOINDY 0x005c1ac0
i32 GizmoBlowupTypeNameBlank(char *name) {
    for (i32 i = 0; i < 8; i++) {
        if (((i32 *)name)[i] != 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" i32 DeletePlatinst(i32 index);

typedef struct UNKlb1x005EE030_s {
    u8 pad0[0xf8];
    i16 pickup_type; // 0xf8
} UNKlb1x005EE030;

// FUNCTION: LEGOINDY 0x005c1cc0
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

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
// GLOBAL: LEGOINDY 0x009334c8
extern nuvec_s g_unk009334c8;

// the third angle goes through NuMtxPreRotateY here and in the decal/shadow
// matrices (0x686180 in all three)
// FUNCTION: LEGOINDY 0x005c1da0
void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup) {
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

// FUNCTION: LEGOINDY 0x005c1e60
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

// FUNCTION: LEGOINDY 0x005c1f30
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

typedef struct TRANSFORM_TYPE_s {
    char *name; // 0x00
    u8 *id;     // 0x04
} TRANSFORM_TYPE_s;

typedef struct TORPEDO_TYPE_s {
    char *name; // 0x00
    u8 *id;     // 0x04
} TORPEDO_TYPE_s;

// GLOBAL: LEGOINDY 0x00ac93b0
TRANSFORM_TYPE_s *TransformTypes;
// GLOBAL: LEGOINDY 0x00ac93b4
i32 NumTransformTypes;
// GLOBAL: LEGOINDY 0x00ac8f70
static i32 gizmoblowupnametable_numids;
// GLOBAL: LEGOINDY 0x00ac8f80
static char gizmoblowupnametable[32][32];

// FUNCTION: LEGOINDY 0x005c4610
void GizmoBlowupResetNameTable() {
    memset(gizmoblowupnametable, 0, sizeof(gizmoblowupnametable));
    gizmoblowupnametable_numids = 0;
}

// FUNCTION: LEGOINDY 0x005c4630
i32 GizmoBlowupGetNameTableId(char *name) {
    for (i32 id = 0; id < gizmoblowupnametable_numids; id++) {
        if (NuStrICmp(gizmoblowupnametable[id], name) == 0) {
            return id;
        }
    }
    if (gizmoblowupnametable_numids < 32) {
        NuStrNCpy(gizmoblowupnametable[gizmoblowupnametable_numids], name, sizeof(gizmoblowupnametable[0]));
        gizmoblowupnametable_numids++;
        return gizmoblowupnametable_numids - 1;
    }
    return -1;
}

struct Unklb1x_5de_c50Obj {
    char pad0[0x30];
    f32 x;
    f32 y;
    f32 z;
    char pad3c[0x64];
    u32 flags;
    char padA4[0x10];
    f32 radius;
    char padB8[0x74];
};

struct Unklb1x_5de_c50World {
    char pad0[0x5228];
    i32 count;
    char pad522c[4];
    Unklb1x_5de_c50Obj *objs;
};

// FUNCTION: LEGOINDY 0x005c4a60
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

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x005c4b80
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

#define CAM_F(o) (*(f32 *)((u8 *)g_unk00933024 + (o)))

struct Obj005dfba0C {
    u8 pad0[0x148];
    u8 f148;
};

struct Obj005dfba0B {
    u8 pad0[0x24];
    Obj005dfba0C *f24;
};

struct Objlb1x005dfba0 {
    u8 pad0[0x54];
    Obj005dfba0B *f54;
    u8 pad58[0x24f - 0x58];
    u8 f24f;
};
struct GameObject_s;

struct Unk5dd1d0 {
    char pad0[0x257];
    char c257;
    char pad1[0x140c - 0x258];
    u32 f140c;
    char pad2[0x15c7 - 0x1410];
    char c15c7;
};

struct CInfoViewlb1x005dfb50 {
    char pad0[8];
    unsigned __int64 flags;
};

struct Sub24_lb1x005dfb50 {
    char pad0[0x144];
    u32 f144;
};

struct Sub54_lb1x005dfb50 {
    char pad0[0x24];
    Sub24_lb1x005dfb50 *p24;
};

struct Objlb1x005dfb50 {
    char pad0[0x54];
    Sub54_lb1x005dfb50 *p54;
    char pad58[0x24c - 0x58];
    u8 b24c;
    char pad24d[0x9db - 0x24d];
    signed char b9db;
};

struct Objlb1x005dfad0 {
    char pad0[0x80];
    nuvec_s v80;
    char pad8c[0x1534 - 0x8c];
    f32 f1534;
    char pad1538[0x154c - 0x1538];
    f32 f154c;
    char pad1550[0x15c6 - 0x1550];
    u8 b15c6;
    signed char b15c7;
};
