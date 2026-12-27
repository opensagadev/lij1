// nu2api/nucore/nutime_unk.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nucore/nutime.cpp (saga), between the gcutscn.cpp and nupad_gen.cpp
// anchors; identified by saga's bodies (no Mac symbols).

#include "lb1/nu2api/nucore/nuapi_unk.h"

void NuTimeGetTicksPS(u32 *low, u32 *high);

void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high);
// GLOBAL: LEGOINDY 0x00b03814
static u32 g_nuTimeStartFrame;

extern "C" unsigned int NuTimeGetTime(void);

// FUNCTION: LEGOINDY 0x006abee0
extern "C" u32 NuTimeGetSinceStartFrame(void) {
    return NuTimeGetTime() - g_nuTimeStartFrame;
}

// FUNCTION: LEGOINDY 0x006abef0
f32 NuTimeGetFrameTime(void) {
    return nuapi.frametime;
}

// FUNCTION: LEGOINDY 0x006abf00
void NuTimeForceFrameTime(f32 frame_time) {
    nuapi.forced_frame_time = frame_time;
}

// FUNCTION: LEGOINDY 0x006abf10
void NuTimeGet(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
}

// FUNCTION: LEGOINDY 0x006abf30
void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

// FUNCTION: LEGOINDY 0x006abf70
f32 NuTimeSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 seconds;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4.294967295e+09;
    ticks_per_second = low + high * 4.294967295e+09;

    seconds = ticks / ticks_per_second;

    return seconds;
}

// FUNCTION: LEGOINDY 0x006abfe0
f32 NuTimeMicroSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 micros;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4.294967295e+09;
    ticks_per_second = low + high * 4.294967295e+09;

    micros = ticks / ticks_per_second * 1000000.0;

    return micros;
}

// FUNCTION: LEGOINDY 0x006ac050
f32 NuTimeMilliSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 millis;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4.294967295e+09;
    ticks_per_second = low + high * 4.294967295e+09;

    millis = ticks / ticks_per_second * 1000.0;

    return millis;
}

// FUNCTION: LEGOINDY 0x006ac0c0
f32 NuTimeScanlines(NUTIME *t) {
    return NuTimeSeconds(t) * 272.0f * 60.0f;
}

void bgSuspendMain(int lines);

// Scanlines left in this frame at the current refresh (name unknown):
// returns 1 when fewer than min_lines remain, else lets the background
// thread run and returns 0.
extern struct nulight_s;

class NuShadowLightManagerUnk {
  public:
    u8 pad_0x0[0x1];
    void AddUnk006e1e20(void *light);
    void AddUnk006e1e20(nulight_s *light);
    void ResetUnk006e1e70();
};

extern NuShadowLightManagerUnk nuspecial_shadow_manager;

void NuOcclusionManagerBeginFrame(void);

extern "C" void NuKeyboardRead(void);

void NuMouseRead(void);

void NuTexUnk006bd6e0(void); // NuWaterReset

// --- NuFrameBegin (Mac body: NuPortalInit, NuWaterReset, NuMouseRead,
// NuKeyboardRead, NuOcclusionManagerBeginFrame, NuRndrFrameLights::Reset).
void NuPortalInit(void);

// FUNCTION: LEGOINDY 0x006ac1d0
void NuFrameBegin(void) {
    nuapi.nuframe_begin_cnt++;
    NuPortalInit();
    NuTexUnk006bd6e0();
    NuMouseRead();
    NuKeyboardRead();
    NuOcclusionManagerBeginFrame();
    nuspecial_shadow_manager.ResetUnk006e1e70();
}

// FUNCTION: LEGOINDY 0x006ac200
int NuTimeUnk006ac200(int min_lines) {
    NUTIME now;
    NUTIME diff;
    int remaining = 0;
    int lines;
    f32 x;

    NuTimeGet(&now);
    NuTimeSub(&diff, &now, &nuapi.time2);
    x = NuTimeSeconds(&diff) * 272.0f * 60.0f;
    lines = (int)x;
    if (nuapi.fps == 60.0f) {
        remaining = 0xff - lines;
    } else if (nuapi.fps == 50.0f) {
        remaining = 0x131 - lines;
    } else if (nuapi.fps == 30.0f) {
        remaining = 0x1e0 - lines;
    } else if (nuapi.fps == 25.0f) {
        remaining = 0x244 - lines;
    }
    if (remaining >= min_lines) {
        bgSuspendMain(remaining);
        return 0;
    }
    return 1;
}
