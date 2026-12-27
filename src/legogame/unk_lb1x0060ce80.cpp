// legogame/unk_lb1x0060ce80.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOINDY 0x005efce0
static f32 NuSinApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_lb1x0060ce80(f32 *v, f32 a, i32 i) {
    NuVec4Set(v, a, a, a, a);
    v[0] = NuSinApprox(i);
}
