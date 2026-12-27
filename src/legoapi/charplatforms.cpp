// legoapi/charplatforms.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x0060ea00
GAMEOBJECT *CharPlatform_FindObjFromPlatID(CHARPLATFORMSYS_s *platforms, i32 id) {
    i32 i;
    if (platforms == NULL) {
        return NULL;
    }
    for (i = 0; i < platforms->platform_count; ++i) {
        if (platforms->platforms[i].object != NULL && platforms->platforms[i].platform_id == id) {
            return platforms->platforms[i].object;
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0060eac0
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

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

float NuVecDot(nuvec_s *a, nuvec_s *b);

extern nuvec_s g_unk009334b0;

// from lb1 gameapi/unk_0060ec30.cpp
// FUNCTION: LEGOINDY 0x0060ec30
static f32 FUN_0060ec30(nuvec_s *axis) {
    nuvec_s normal;
    f32 vertical;
    NuVecNorm(&normal, axis);
    vertical = NuFabs(NuVecDot(&normal, &g_unk009334b0));
    f32 product = (1.0f - NuSinApprox(0x4000 - (i32)(vertical * -16384.0))) * vertical;
    f32 factor = 1.0f - product;
    return factor;
}

f32 Unk_InlineUser_0060ec30(nuvec_s *axis) {
    return FUN_0060ec30(axis);
}
