// gameapi/unk_00619a40.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdlib.h>

// FUNCTION: LEGOINDY 0x006198d0
static f32 NuSinApprox(i32 angle);

struct Slot00ad1c60 {
    u8 active;
    char pad1[0xf];
    void *ptr;
    char pad14[0xc];
};

// GLOBAL: LEGOINDY 0x00ad1c60
extern Slot00ad1c60 g_unk00ad1c60[1];

// FUNCTION: LEGOINDY 0x00619a40
Slot00ad1c60 *Unk_00619a40(void *p) {
    if (!p) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (g_unk00ad1c60[i].active && g_unk00ad1c60[i].ptr == p) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00619ac0
Slot00ad1c60 *Unk_00619ac0() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk00ad1c60[i].active) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

struct Unk00ad1c60 {
    char active;
    char pad1[7];
    void *p[2];
    char pad2[16];
};

// FUNCTION: LEGOINDY 0x00619a80
Unk00ad1c60 *SuperCarry_FindCoopCarryByObj(void *key) {
    if (!key) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (((Unk00ad1c60 *)g_unk00ad1c60)[i].active &&
            (((Unk00ad1c60 *)g_unk00ad1c60)[i].p[0] == key || ((Unk00ad1c60 *)g_unk00ad1c60)[i].p[1] == key)) {
            return &((Unk00ad1c60 *)g_unk00ad1c60)[i];
        }
    }
    return 0;
}
struct GameObject_s;

i32 ObjLandReady(GameObject_s *obj);
extern i32 (*g_unk00ad1c80)(char *);

struct Unk00619af0Slot {
    u8 active;
    u8 b1;
    char pad2[2];
    f32 f4;
    void *p[2];
    i32 f10;
    char pad14[0xc];
};

#define g_slots ((Unk00619af0Slot *)g_unk00ad1c60)

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
// GLOBAL: LEGOINDY 0x0081dfe4
extern f32 g_unklb1x009ca98c;
// GLOBAL: LEGOINDY 0x00ad1c84
extern i32 g_unk00ad1c84;
extern u32 ClimbTypes[][7];

extern "C" void NewTerrPlatformsOff(void);

extern "C" i32 ShadowInfo(void);

extern "C" i32 EShadowInfo(void);

f32 GameShadow(struct GameObject_s *object, struct nuvec_s *position, f32 probe_height, i32 terrain_mask);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i32 g_unk009383b8;
extern i16 g_unk009383bc[];
extern i32 g_unklb1x00960e14;

struct Unk619dc0Mtx {
    u32 w[16];
};

extern Unk619dc0Mtx g_unk0093b890;

char *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter, u32 mask, void *only);

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

void Plug_MakeDrawMtx(void *plug, void *matrix);

i32 Plug_Plug(void *p, i32 a, i32 b);

void Hint_SetComplete(i32 id);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct GIZMOBLOWUP_s;

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 vis);

void GizmoBlowUp_AddEffects(char *a, char *b, i32 c, i32 d, i32 e);

// Not paired with a LIJ1 address: the functions here need it.
static i32 FUN_00619dc0(f32 *from, char *inner, char *pos, u16 rot, char flag) {
    f32 dist;
    f32 a[3];
    f32 c[3];
    char *hit = Plug_FindNearest(*(void **)(((char *)WORLD) + 0x52f8), (nuvec_s *)pos, &dist, 1, *(u16 *)(inner + 0xaa), 0);
    if (hit != 0 && dist < *(f32 *)(hit + 0x40) * *(f32 *)(hit + 0x40)) {
        if (from != 0) {
            i32 i;
            a[0] = from[0];
            a[1] = from[1] + (f64)0.1f;
            a[2] = from[2];
            i = 0;
            if (g_unk009383b8 > 0) {
                do {
                    f32 t = (f32)i / (g_unk009383b8 - 1);
                    c[0] = t * (*(f32 *)(hit + 0x10) - a[0]) + a[0];
                    c[1] = a[1] + t * (*(f32 *)(hit + 0x14) - a[1]);
                    c[2] = a[2] + (*(f32 *)(hit + 0x18) - a[2]) * t;
                    AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + g_unk009383bc[i] * 0x14),
                                                (nuvec_s *)c, 1, 0, 0);
                    AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + g_unk009383bc[i] * 0x14),
                                                (nuvec_s *)a, 1, 0, 0);
                    i++;
                } while (i < g_unk009383b8);
            }
        }
        Plug_MakeDrawMtx(hit, inner);
        Plug_Plug(hit, 0, *(u16 *)(inner + 0xaa));
        *(i32 *)(hit + 0x28) = (i32)(inner - *(char **)(((char *)WORLD) + 0x5230)) / 300;
        Hint_SetComplete(g_unklb1x00960e14);
        GizmoBlowUp_AddEffects(hit + 0x10, inner, 0, 3, 0);
        GameAudio_PlaySfx(0x51, (nuvec_s *)(hit + 0x10), 0, 0);
        if (*(u8 *)(hit + 0x26) & 8) {
            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
        } else {
            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 0);
        }
        *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x10010000;
        return 1;
    }
    if (flag == 0) {
        if (g_unk00938980 != 0) {
            NuMtxSetRotationY((numtx_s *)inner, rot);
            *(u16 *)(inner + 0xf6) = rot;
        } else {
            *(Unk619dc0Mtx *)inner = g_unk0093b890;
        }
        NuMtxTranslate((numtx_s *)inner, (nuvec_s *)pos);
        *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x800000;
        GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
        *(u32 *)(inner + 0xa0) |= 0x10000;
    }
    return 0;
}
struct nuhspecial_s;
struct numtx_s;

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b, i32 c);

void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
struct GIZMOBLOWUP_s;
struct GameObject_s;

void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count, i32 flags, GameObject_s *object);

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.

// from lb1 gameapi/unk_00619a40.cpp
// FUNCTION: LEGOINDY 0x00619af0
static i32 FUN_00619af0(void *key) {
    i32 i;
    i32 which;
    for (i = 0; i < 1; i++) {
        if (g_slots[i].active) {
            if (g_slots[i].p[0] == key) {
                which = 0;
                goto found;
            }
            if (g_slots[i].p[1] == key) {
                which = 1;
                goto found;
            }
        }
    }
    return 0;
found:
    g_slots[i].p[which] = 0;
    g_slots[i].b1 = 0;
    if (g_slots[i].p[which == 0] == 0) {
        g_slots[i].active = 0;
        g_slots[i].f4 = 0.0f;
        g_slots[i].f10 = 0;
    }
    return 1;
}

i32 Unk_InlineUser_00619af0(void *key) {
    return FUN_00619af0(key);
}

// FUNCTION: LEGOINDY 0x0061a3b0
i32 FUN_0061a3b0(char *obj) {
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    char *special = *(char **)(*(char **)(obj + 0x228) + 0xb0) + 0x30;
    NuSpecialGetBounds(special, &mn, &mx);
    NuMemCpy(m, obj, 0x40);
    f32 y = *(f32 *)(obj + 0xe0) + mn.y;
    m[13] -= y;
    NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
    return 0;
}

i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b, i32 c);

void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

// FUNCTION: LEGOINDY 0x0061a420
void FUN_0061a420(char *obj) {
    char *inner = *(char **)(obj + 0x228);
    i32 layer = -1;
    i32 info = 0;
    char *pos;
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unklb1x009ca98c, -1) != 2000000.0) {
        info = ShadowInfo();
        layer = EShadowInfo();
    }
    if ((*(u32 *)(obj + 0x148) & 0x10) || ((u32)info <= 0x1f && (ClimbTypes[info][0] & 0x1001)) || layer == 3 || layer == 6) {
        *(f32 *)(inner + 0xdc) = 5.0f;
        *(u32 *)(inner + 0xa0) |= 0x800000;
        FUN_00619dc0(0, inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
        GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
        GizmoBlowUp_AddEffects(pos, inner, 1, 3, 0);
        GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
        return;
    }
    if (g_unk00ad1c84 == 0 && !(*(u8 *)(inner + 0xa8) & 4) && !(*(u32 *)(inner + 0xa0) & 0x40000000)) {
        FUN_00619dc0((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
        return;
    }
    FUN_00619dc0((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
    if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad1c84 != 0) {
        GizmoBlowUp_AddEffects(pos, inner, 0, 0xf, 0);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void FUN_0061ace0(char *obj, f32 *out, f32 offset) {
    char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
    i32 a = *(signed char *)(p + 0x208);
    if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
        u32 *s = (u32 *)(obj + 0xbc8 + (a << 6));
        ((u32 *)out)[0] = s[0];
        ((u32 *)out)[1] = s[1];
        ((u32 *)out)[2] = s[2];
        i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
        if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
            char *t = obj + (b << 6);
            out[0] = (*(f32 *)(t + 0xbc8) - out[0]) * 0.5 + out[0];
            out[1] = (*(f32 *)(t + 0xbcc) - out[1]) * 0.5 + out[1];
            out[2] = (*(f32 *)(t + 0xbd0) - out[2]) * 0.5 + out[2];
        }
    } else {
        ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
        ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
        ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
    }
    if (offset != 0.0f) {
        out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
        out[2] = NuSinApprox(*(u16 *)(obj + 0x246) + 0x4000) * offset + out[2];
    }
}
struct nuvec_s;

// FUNCTION: LEGOINDY 0x0061adf0
void FUN_0061adf0(char *obj, f32 *out, f32 *add) {
    f32 v[3];
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
    FUN_0061ace0(obj, out, 0.0f);
    if (g_unk00938980 != 0) {
        if (add != 0) {
            NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x958), *(u16 *)(obj + 0x246));
            NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
        }
        NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
        NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
    }
}
struct GameObject_s;

struct ADDPART_s {
    u32 w[0x36];
};

i32 FUN_0061a3b0(char *obj);

// FUNCTION: LEGOINDY 0x0061b520
i32 FUN_0061b520(char *obj, i32 flag) {
    if (g_unk00ad1c80 != 0 && g_unk00ad1c80(obj) != 0 && (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
        if (flag == 0 || (*(u8 *)(obj + 0x24d) != 0 && ObjLandReady((GameObject_s *)obj) != 0)) {
            return 1;
        }
    }
    return 0;
}
