// legogame/nuwin32_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/numem.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "lb1/legogame/game_types.h"
#include <shellapi.h>

extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void *NuHwParameter33;
extern i32 g_unk00921b10;

i32 Unk_00520050(void) {
    return 1;
}

void SetSaveFolderParam(i32 v) {
    g_unk00921b04 = v;
}

extern i32 g_unk009cc754;

void PcRegisterSaveMetadata(void *src) {
    if (src) {
        NuMemCpy(g_unk009cc728, src, 0x10);
    }
}

void SetUnk009cc754(i32 v) {
    g_unk009cc754 = v;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/save_folder.cpp
extern "C" void NuHwCallParameter33(void) {
    if (NuHwParameter33 != NULL) {
        ((void (*)(void))NuHwParameter33)();
    }
}

extern i32 g_unk00921b08;
extern i32 g_unk00921b0c;
extern i32 g_unk00921b04;
extern i32 g_unk00921b10;
extern i32 g_unk009cc738;

extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d) {
    g_unk00921b08 = a;
    g_unk00921b0c = b;
    g_unk00921b04 = c;
    g_unk00921b10 = d;
    g_unk009cc738 = 1;
}

extern "C" i32 PCDeviceShowCursor(i32 show);
extern i32 g_unk00921b00;
extern void *g_unk009cc560;
extern i32 g_unk009cc758;
extern i32(__stdcall *g_unk02a17b84)(i32);
extern i32(__stdcall *g_unk02a17b74)(void *);
extern u8 g_unk009cc544[];

u8 *Unk_005200f0(void) {
    return g_unk009cc544;
}

void Unk_00520100(i32 value) {
    g_unk009cc758 = value;
}

extern i32 g_unk009cc720;

void Unk_00520110(i32 value) {
    g_unk009cc720 = value;
}

void NuPCShowWinCursor(i32 show) {
    g_unk009cc758 = show;
    if (show == 1) {
        g_unk02a17b74(g_unk009cc560);
        if (g_unk00921b00 != 0) {
            PCDeviceShowCursor(1);
            return;
        }
        i32(__stdcall * sc)(i32) = g_unk02a17b84;
        if (sc(1) <= 0) {
            while (sc(1) <= 0) {
            }
        }
    } else {
        g_unk02a17b74(NULL);
        if (g_unk00921b00 != 0) {
            PCDeviceShowCursor(0);
            return;
        }
        i32(__stdcall * sc)(i32) = g_unk02a17b84;
        if (sc(0) > 0) {
            while (sc(0) > 0) {
            }
        }
    }
}

extern f32 g_unk009cc740;
extern f32 g_unk009cc744;

void Unk_005201b0(f32 *a, f32 *b) {
    if (a) {
        *a = g_unk009cc740;
    }
    if (b) {
        *b = g_unk009cc744;
    }
}

extern i32 g_pcClientX;
extern i32 g_pcClientY;
extern u32 g_unk00921b20;
extern u32 g_unk00921b24;

extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y);

// Moves the system and device cursors to a position given as screen fractions.
void Unk_005201e0(f32 x, f32 y) {
    g_unk009cc740 = x;
    g_unk009cc744 = y;
    i32 px = (u32)(g_unk00921b20 * x) + g_pcClientX;
    i32 py = (u32)(g_unk00921b24 * y) + g_pcClientY;
    SetCursorPos(px, py);
    PCDeviceSetCursorPosition(px, py);
}
