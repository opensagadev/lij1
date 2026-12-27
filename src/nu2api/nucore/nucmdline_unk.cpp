// nu2api/nucore/nucmdline_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct nucmdline_s {
    int argc;
    char **argv;
};

nucmdline_s nucmdline;

// __restrict: without it VC8 reloads through argv after the first store,
// unlike the original.
// from saga-pc nu2api/nucore_includes.c
void NuCommandLine(int *__restrict argc, char ***__restrict argv) {
    nucmdline.argc = *argc;
    nucmdline.argv = *argv;
}

// Mac order after NuTimeScanlines: NuLanguageGet, NuFrameBegin,
// NuFrameSetMinDelay, PrintStartupString, NuPadRecordEndFrame,
// NuRegisterEndFrameCallBackFn, NuTerminateHardware, NuCommandLine,
// NuDisableOSMenuFreeze, NuMultiThreadRender, NuAPI{Get,Set}CurrentGScene,
// NuPadUseCorrectDeadZoning.

extern int nuapi_min_delay;
void (*nuapi_endframe_callbackfn)(void);
char UseCorrectDeadZoning;

void NuFrameSetMinDelay(int delay) {
    nuapi_min_delay = delay;
}

// --- PrintStartupString: one line of the startup log on screen ------------
void NuQFntPushPrintMode(u32 mode);

void NuQFntPushCoordinateSystem(int mode);

void NuQFntSet(void *font);

void NuQFntSetColour(void *font, int colour);

void NuQFntSetScale(void *font, float sx, float sy);

void NuQFntPrintEx(void *font, int x, int y, int size, char *text);

void NuQFntPopPrintMode(void);

void NuQFntPopCoordinateSystem(void);
extern void *g_unk029f3b8c;
int g_nuStartupStringY;

void PrintStartupString(int colour, char *fmt, ...) {
    char buf[256];
    va_list args;

    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    NuQFntPushPrintMode(2);
    NuQFntPushCoordinateSystem(1);
    NuQFntSet(g_unk029f3b8c);
    NuQFntSetColour(g_unk029f3b8c, colour);
    NuQFntSetScale(g_unk029f3b8c, 0.7f, 0.7f);
    NuQFntPrintEx(g_unk029f3b8c, 0x140, g_nuStartupStringY * 8, 0x10, buf);
    NuQFntPopPrintMode();
    NuQFntPopCoordinateSystem();
    g_nuStartupStringY += 0x14;
}

char *GetPCStartupMessage(void);

// Prints a pending message on the startup screen (name unknown).
void NuUnk006ac3e0(void) {
    if (GetPCStartupMessage() != 0) {
        PrintStartupString(-1, GetPCStartupMessage());
    }
}

void NuRegisterEndFrameCallBackFn(void (*callback)(void)) {
    nuapi_endframe_callbackfn = callback;
}

void NuTerminateHardware(void) {
}

void NuDisableOSMenuFreeze(void) {
    nuapi.disable_os_menu_freeze = 1;
}

void NuMultiThreadRender(int state) {
    nuapi.multi_thread_render = state;
}

void *NuAPIGetCurrentGScene(void) {
    return nuapi.current_gscene;
}

void NuAPISetCurrentGScene(void *gsc) {
    nuapi.current_gscene = gsc;
}

void NuPadUseCorrectDeadZoning(int state) {
    UseCorrectDeadZoning = state;
}
