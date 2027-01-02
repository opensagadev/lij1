// nu2api/nucore/nutime_unk.cpp: ported from lb1.
// nu2api/nucore/nutime.cpp (saga), between the gcutscn.cpp and nupad_gen.cpp
// anchors; identified by saga's bodies (no Mac symbols).

#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/nucore/numem.h"
int nuapi_padrec_buffersize = 0x500000;

void NuTimeGetTicksPS(u32 *low, u32 *high);

void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high);
static u32 NuTimeStartMilliseconds;

extern "C" unsigned int PCThreadMilliseconds(void);

extern "C" u32 NuTimeGetSinceStartFrame(void) {
    return PCThreadMilliseconds() - NuTimeStartMilliseconds;
}

extern "C" f32 NuTimeGetFrameTime(void) {
    return nuapi.frametime;
}

void NuTimeForceFrameTime(f32 frame_time) {
    nuapi.forced_frame_time = frame_time;
}

void NuTimeGet(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
}

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

f32 NuTimeSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 seconds;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4294967295.0;
    ticks_per_second = low + high * 4294967295.0;

    seconds = ticks / ticks_per_second;

    return seconds;
}

f32 NuTimeMicroSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 micros;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4294967295.0;
    ticks_per_second = low + high * 4294967295.0;

    micros = ticks / ticks_per_second * 1000000.0;

    return micros;
}

f32 NuTimeMilliSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 millis;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4294967295.0;
    ticks_per_second = low + high * 4294967295.0;

    millis = ticks / ticks_per_second * 1000.0;

    return millis;
}

f32 NuTimeScanlines(NUTIME *t) {
    return NuTimeSeconds(t) * 272.0f * 60.0f;
}

extern i32 nuapi_forced_frame_time;

// from lb1 nu2api/nucore/nuapi.cpp
// The whole struct, for the memset (its fields are declared above).
void NuAPIInit(void) {
    memset(&nuapi, 0, sizeof(nuapi));
    nuapi.video_mode = 2;
    nuapi.fps = 60.0f;
    nuapi.video_swap_mode = 5;
    nuapi.unk50 = nuapi_forced_frame_time;
    nuapi.language = 2;
    nuapi.unk04 = 0;
    nuapi.video_aspect = 0;
    nuapi.disable_os_menu_freeze = 0;
    nuapi.multi_thread_render = 1;
    nuapi.unkb4 = 0;
    nuapi.pad_record.end_record_buttons = 0;
    nuapi.pad_record.end_play_buttons = 0;
    nuapi.wind = 0;
    nuapi.current_gscene = 0;
    nuapi.pad_record.buf_size = nuapi_padrec_buffersize;
    nuapi.unka8 = 4;
    nuapi.unka4 = 8;
    for (i32 i = 0; i < 4; i++) {
        nuapi.unkb8[i] = 0.0f;
    }
    memset(nuapi.unke0, 0, sizeof(nuapi.unke0));
}

void bgSuspendMain(int lines);

// Scanlines left in this frame at the current refresh (name unknown):
// returns 1 when fewer than min_lines remain, else lets the background
// thread run and returns 0.
struct nulight_s;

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

void NuFrameBegin(void) {
    nuapi.nuframe_begin_cnt++;
    NuPortalInit();
    NuTexUnk006bd6e0();
    NuMouseRead();
    NuKeyboardRead();
    NuOcclusionManagerBeginFrame();
    nuspecial_shadow_manager.ResetUnk006e1e70();
}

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
