// legogame/unk_lb1x0060ce80.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_lb1x0060ce80(f32 *v, f32 a, i32 i) {
    NuVec4Set(v, a, a, a, a);
    v[0] = NuSinApprox(i);
}
