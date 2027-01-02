// nu2api/numath/nufloat_unk.cpp: ported from lb1.

#include <math.h>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk0093bd90[4] = {-1, -1, -1, 0};
f32 g_unk0093bda0[4] = {0.0f, 0.0f, 0.0f, 1.0f};
u32 g_unk0093bdb0[4] = {0x7fffffff, 0x7fffffff, 0x7fffffff, 0x7fffffff};

extern "C" f32 NuFsqrt(f32 f) {
    if (f < 0.0f) {
        return 0.0f;
    }
    return sqrtf(f);
}

// Mac order: NuFsqrt, NuFmin, NuFmax, NuFrsqrt; here NuFrsqrt comes first.
f32 NuFrsqrt(f32 f) {
    if (f <= 0.0f) {
        return 0.0f;
    }
    return 1.0f / sqrtf(f);
}

f32 NuFmax(f32 a, f32 b) {
    return a > b ? a : b;
}

f32 NuFmin(f32 a, f32 b) {
    return a < b ? a : b;
}
