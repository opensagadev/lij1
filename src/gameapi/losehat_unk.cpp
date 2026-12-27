// gameapi/losehat_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"

static f32 NuFabs(f32 f);

i32 NuAngSub(i32 a, i32 b);

void PartRandomizeSeedsUnk(char *p);

// FUNCTION: LEGOINDY 0x00490920
void FUN_00490920(char *p) {
    *(u32 *)(p + 0x10c) |= 0x80;
    PartRandomizeSeedsUnk(p);
    i32 ang = NuAngSub(0xa000, qrand() / 4);
    f32 *v = (f32 *)(p + 0x80);
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
    f64 q = 0.25;
    ((f32 *)(p + 0x80))[0] *= q;
    *(u32 *)(p + 0x1c0) = 0;
    *(f32 *)(p + 0x88) *= q;
    *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}

// FUNCTION: LEGOINDY 0x00491370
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

f32 Unk_InlineUser_00491370(i32 angle) {
    return NuSinApprox(angle);
}

extern u32 g_unk009207e0;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x630];       // 0x000
    f32 custom_aspect;     // 0x630

    f32 GetActiveAspect();
};

// FUNCTION: LEGOINDY 0x00491920
// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
f32 PC_DEVICE_BACKEND::GetActiveAspect() {
    switch (g_unk009207e0) {
        case 0:
            return 4.0f / 3.0f;
        case 1:
            return 16.0f / 9.0f;
        case 2:
            return 1.6f;
        case 3:
            return custom_aspect;
        default:
            return 4.0f / 3.0f;
    }
}
