// nu2api/numath/nufloat_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include <math.h>
#include "lb1/nu2api/numath/nuinline_unk.h"

// FUNCTION: LEGOINDY 0x00669130
extern "C" f32 NuFsqrt(f32 f) {
    if (f < 0.0f) {
        return 0.0f;
    }
    return sqrtf(f);
}

// Mac order: NuFsqrt, NuFmin, NuFmax, NuFrsqrt; here NuFrsqrt comes first.
// FUNCTION: LEGOINDY 0x00669160
f32 NuFrsqrt(f32 f) {
    if (f <= 0.0f) {
        return 0.0f;
    }
    return 1.0f / sqrtf(f);
}

// FUNCTION: LEGOINDY 0x00669190
f32 NuFmax(f32 a, f32 b) {
    return a > b ? a : b;
}

// FUNCTION: LEGOINDY 0x006691c0
f32 NuFmin(f32 a, f32 b) {
    return a < b ? a : b;
}
