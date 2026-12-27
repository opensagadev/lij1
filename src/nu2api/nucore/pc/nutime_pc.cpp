// nu2api/nucore/pc/nutime_pc.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nucore/pc/nutime_pc.cpp: the QueryPerformanceCounter layer under
// nutime.cpp (saga's nutime_android.c names the *PS entry points).

#include "lb1/nu2api/nucore/common.h"
#include <windows.h>

typedef struct nutime_s {
    u32 low;
    i32 high;
} NUTIME;

void NuTimeGet(NUTIME *t);

float NuTimeSeconds(NUTIME *t);

extern "C" unsigned int PCThreadMilliseconds(void) {
    NUTIME t;
    NuTimeGet(&t);
    return (unsigned int)(NuTimeSeconds(&t) * 1000.0f);
}

extern LARGE_INTEGER g_nuTimeStart;
extern LARGE_INTEGER g_nuTimeFrequency;

// Ticks since NuTimeInitPS, wrapping past the 63-bit limit.
void NuTimeGetTicksPS(u32 *low, u32 *high) {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    if (counter.QuadPart > g_nuTimeStart.QuadPart) {
        counter.QuadPart -= g_nuTimeStart.QuadPart;
    } else {
        counter.QuadPart += 0x7fffffffffffffffLL - g_nuTimeStart.QuadPart;
    }
    *low = (u32)counter.QuadPart;
    *high = (u32)(counter.QuadPart >> 32);
}

void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high) {
    *low = (u32)g_nuTimeFrequency.QuadPart;
    *high = (u32)(g_nuTimeFrequency.QuadPart >> 32);
}

// Samples the counter pinned to CPU 0, then restores the affinity.
void NuTimeInitPS(void) {
    DWORD_PTR process_mask = 1;
    DWORD_PTR system_mask = 1;
    if (!GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask)) {
        process_mask = 1;
    }
    SetProcessAffinityMask(GetCurrentProcess(), 1);
    QueryPerformanceCounter(&g_nuTimeStart);
    QueryPerformanceFrequency(&g_nuTimeFrequency);
    SetProcessAffinityMask(GetCurrentProcess(), process_mask);
}

// Mac order after NuTimeInitPS: NuLanguageInitPS, NuLanguageSetPS,
// NuRegionSetPS, NuLanguageConsoleSelectable.

extern i32 g_nuPCLanguageDefault;

i32 NuPCDetermineLanguage(i32 language);

void NuLanguageInitPS(void) {
    NuPCDetermineLanguage(g_nuPCLanguageDefault);
}

void NuLanguageSetPS(void) {
}

void NuRegionSetPS(void) {
}

i32 NuLanguageConsoleSelectable(i32 *unused) {
    return 1;
}
