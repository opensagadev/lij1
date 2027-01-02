// legogame/nuwin32_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/numem.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "lb1/legogame/game_types.h"
#include <shellapi.h>
#include "lb1/nu2api/nu3d/nutex.h"
extern u8 g_mouseCursorBits[4224];
char *g_unk00921b04 = "TitleNotSet";
i32 g_mouseCursorTid = -1;

extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void *NuHwParameter33;
extern i32 PcUsePersonalFolder;

i32 Unk_00520050(void) {
    return 1;
}

void SetSaveFolderParam(i32 v) {
    g_unk00921b04 = (char *)v;
}

extern "C" void *NuHwParameter33;

void PcRegisterSaveMetadata(void *src) {
    if (src) {
        PCByteCopy(g_unk009cc728, src, 0x10);
    }
}

void SetUnk009cc754(i32 v) {
    NuHwParameter33 = (void *)v;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/save_folder.cpp
extern "C" void NuHwCallParameter33(void) {
    if (NuHwParameter33 != NULL) {
        ((void (*)(void))NuHwParameter33)();
    }
}

extern i32 g_unk009cc738;

extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d) {
    PcCompanyName = a;
    PcProductName = b;
    g_unk00921b04 = (char *)c;
    PcUsePersonalFolder = d;
    g_unk009cc738 = 1;
}

extern "C" i32 SoundVoiceEnabledGate;
extern void *g_unk009cc560;
extern i32 g_unk009cc758;
extern i32(__stdcall *g_unk02a17b84)(i32);
extern i32(__stdcall *g_unk02a17b74)(void *);
extern u8 g_pcWindowClass[];

u8 *Unk_005200f0(void) {
    return g_pcWindowClass;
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
        if (SoundVoiceEnabledGate != 0) {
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
        if (SoundVoiceEnabledGate != 0) {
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

extern f32 g_pcMouseX;
extern f32 g_pcMouseY;

void Unk_005201b0(f32 *a, f32 *b) {
    if (a) {
        *a = g_pcMouseX;
    }
    if (b) {
        *b = g_pcMouseY;
    }
}

extern i32 g_pcClientX;
extern i32 g_pcClientY;
extern u32 g_unk00921b20;
extern u32 g_unk00921b24;

extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y);

// Moves the system and device cursors to a position given as screen fractions.
void Unk_005201e0(f32 x, f32 y) {
    g_pcMouseX = x;
    g_pcMouseY = y;
    i32 px = (u32)(g_unk00921b20 * x) + g_pcClientX;
    i32 py = (u32)(g_unk00921b24 * y) + g_pcClientY;
    SetCursorPos(px, py);
    PCDeviceSetCursorPosition(px, py);
}

// from lb1 legogame/pc/windows.cpp
f32 Unk_005202a0(void) {
    return g_pcMouseX;
}

// from lb1 legogame/pc/windows.cpp
f32 Unk_005202b0(void) {
    return g_pcMouseY;
}

struct CURSORTEX_s {
    u8 pad0[0x74];
    void *bits; // 0x74
    i32 size;   // 0x78
    u8 pad7c[0x80 - 0x7c];
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
i32 NuTexCreateNative(nunativetex_s *tex);

struct CURSORMTL_s {
    u8 pad0[0x40];
    u32 filter_mode : 4; // 0x40
    u32 alpha_mode : 2;
    u32 attrib6 : 2;
    u32 attrib8 : 2;
    u32 attrib10 : 2;
    u32 attrib12 : 2;
    u32 z_mode : 2;
    u32 attrib16 : 2;
    u32 attrib18 : 1;
    u32 attrib19 : 13;
    u8 pad44[0x54 - 0x44];
    f32 f54; // 0x54
    f32 f58; // 0x58
    f32 f5c; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 f70; // 0x70
    u16 tid; // 0x74
};

extern CURSORMTL_s *g_mouseCursorMtl;
numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(numtl_s *mtl);

// from lb1 legogame/pc/windows.cpp
void PCCreateMouseCursorMaterial() {
    if (g_mouseCursorTid == -1) {
        CURSORTEX_s *tex = (CURSORTEX_s *)NuMemAllocFn(0x80, ".\\windows.cpp", 0x64a);
        memset(tex, 0, 0x80);
        tex->bits = g_mouseCursorBits;
        tex->size = 0x1080;
        g_mouseCursorTid = NuTexCreateNative((nunativetex_s *)tex);
    }
    g_mouseCursorMtl = (CURSORMTL_s *)NuMtlCreate(1);
    g_mouseCursorMtl->f54 = 1.0f;
    g_mouseCursorMtl->f58 = 1.0f;
    g_mouseCursorMtl->f5c = 1.0f;
    g_mouseCursorMtl->attrib12 = 2;
    g_mouseCursorMtl->z_mode = 3;
    g_mouseCursorMtl->f70 = 1.0f;
    g_mouseCursorMtl->filter_mode = 1;
    g_mouseCursorMtl->attrib18 = 1;
    g_mouseCursorMtl->tid = g_mouseCursorTid;
    NuMtlUpdate((numtl_s *)g_mouseCursorMtl);
}
