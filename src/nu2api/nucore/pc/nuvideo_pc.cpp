// nu2api/nucore/pc/nuvideo_pc.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/nuapi_unk.h"

void SetGamma_00521f10(f32 brightness);

// FUNCTION: LEGOINDY 0x006b95f0
void NuVideoSetSwapModePS(i32 mode) {
}

// FUNCTION: LEGOINDY 0x006b9600
void NuVideoSetBrightnessPS(void) {
    SetGamma_00521f10(nuapi.video_brightness);
}

// FUNCTION: LEGOINDY 0x006b9620
f32 NuVideoGetRetraceRatePS(void) {
    return 60.0f;
}
