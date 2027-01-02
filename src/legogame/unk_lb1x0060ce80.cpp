// legogame/unk_lb1x0060ce80.cpp: ported from lb1.

#include <new>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 g_unk009361d0 = -1;
}
i32 PlayerStartSplineIndex = -1;
i32 g_unk009361e8 = -1;
i32 g_unk009361ec = -1;
i32 g_unk009361f4 = -1;
i32 g_unk009361f8 = -1;
i32 g_unk009361fc = -1;
i32 g_unk00936200 = -1;
i32 g_unk00936204 = -1;
i32 g_unk00936208 = -1;
i32 g_unk0093620c = -1;
i32 g_unk00936210 = -1;
i32 g_unk00936214 = -1;
i32 g_unk00936218 = -1;
i32 g_unk0093621c = -1;
i32 g_unk00936220 = -1;
i32 g_unk00936224[9] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};
i32 g_unk00936248 = -1;
i32 g_unk0093624c = -1;
i32 g_unk00936250 = -1;
i32 g_unk00936254 = -1;
i32 g_unk00936258 = -1;
i32 g_unk0093625c = -1;
i32 LevSafePlatID[2] = {-1, -1};
i32 g_unk00936458 = -1;
extern "C" {
    i32 g_unk0093645c = -1;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_lb1x0060ce80(f32 *v, f32 a, i32 i) {
    NuVec4Set(v, a, a, a, a);
    v[0] = NuSinApprox(i);
}
