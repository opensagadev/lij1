// legogame/pc/windows.cpp: ported from lb1.

#include "lb1/nu2api/nucore/common.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00921c04 = 8;
i32 g_unk00921c08 = 16;
f32 g_unk00921c0c = 2.0f;
f32 g_unk00921c10 = 10.0f;
f32 g_unk00921c14 = 10.0f;
f32 g_unk00921c18 = 0.05f;
u32 g_unk00921c1c[17] = {0xffffffff, 0x88000000, 0x88444444, 0x88008800, 0x8800ff00, 0x88000088, 0x880000ff, 0x88008888, 0x8800ffff,
                         0x88880000, 0x88ff0000, 0xff888800, 0xffffff00, 0xff880088, 0xffff00ff, 0xff888888, 0xffffffff};
u32 g_unk00921b20 = 800;
u32 g_unk00921b24 = 600;

extern u8 g_unk00000001;

void *g_00921b54 = (void *)1;

struct CURSORTEX_s {
    u8 pad0[0x74];
    void *bits; // 0x74
    i32 size;   // 0x78
    u8 pad7c[0x80 - 0x7c];
};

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

extern "C" f32 PcInputMouseX(void);

extern "C" f32 PcInputMouseY(void);

extern "C" f32 PcInputAspectRatio(void);

void NuPrimSetCoordinateSystem(i32 cs);

void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 col, void *mtl);
extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];

extern "C" void PCRenderMouseCursor(f32 size) {
    f32 x = PcInputMouseX();
    f32 y = PcInputMouseY();
    f32 width;
    size = (f32)(size * (f64)0.025f);
    width = size / PcInputAspectRatio();
    ++NuPrimCSPos;
    NuPrimSetCoordinateSystem(2);
    NuRndrRectUV2dNoScale(x, y, 0.0f, width, size, 0.0f, 0.0f, 1.0f, 1.0f, -1, g_mouseCursorMtl);
    NuPrimSetCoordinateSystem(NuPrimCoordSystemStack[--NuPrimCSPos]);
}

// from saga-pc nu2api/pc_window.cpp
const char *GetPCStartupMessage(void) {
    return NULL;
}

struct PcSettingsSaveView {
    void FUN_0051ca30();
};

extern "C" PcSettingsSaveView PcWindowOptions;
extern "C" void *PCInputInstance;
extern u32 g_pcScreenSaverEnabled;

struct PC_STICKYKEYS_V {
    u32 cbSize;
    u32 dwFlags;
};

struct PC_FILTERKEYS_V {
    u32 cbSize;
    u32 dwFlags;
    u32 iWaitMSec;
    u32 iDelayMSec;
    u32 iRepeatMSec;
    u32 iBounceMSec;
};

extern PC_STICKYKEYS_V PcStickyKeys;
extern PC_STICKYKEYS_V PcToggleKeys;
extern PC_FILTERKEYS_V PcFilterKeys;

__declspec(dllimport) i32 __stdcall DestroyWindow(void *hwnd);

__declspec(dllimport) void __stdcall CoUninitialize(void);

__declspec(dllimport) i32 __stdcall SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);

__declspec(dllimport) u32 __stdcall SetThreadExecutionState(u32 flags);

void NudxFw_ReleaseThumbnailScreenshotData();

void NuRndrShutdown_00521400(void);

extern "C" void PcDestroyPlatform(void);

void RelaunchMediaCenterIfNecessary();

extern "C" __declspec(noinline) void FUN_00520460(void) {
    PcWindowOptions.FUN_0051ca30();
    DestroyWindow(PCInputInstance);
    NudxFw_ReleaseThumbnailScreenshotData();
    NuRndrShutdown_00521400();
    PcDestroyPlatform();
    CoUninitialize();
    SystemParametersInfoA(0x11, g_pcScreenSaverEnabled, 0, 2);
    SystemParametersInfoA(0x3b, 8, &PcStickyKeys, 0);
    SystemParametersInfoA(0x35, 8, &PcToggleKeys, 0);
    SystemParametersInfoA(0x33, 0x18, &PcFilterKeys, 0);
    RelaunchMediaCenterIfNecessary();
    SetThreadExecutionState(0x80000000);
}

extern void *g_hinst_00ad4ea0;
extern i32 g_ncmdshow_00ad4ea8;
extern char g_009cc590[];

extern "C" void SetAccessibility(u8 restore);

extern void NuPCProcessCommandLineArguments(char *);

extern "C" i32 PcPlatformPolicy(u8 report_error);

extern "C" void CpuDetectFeatures(void);

extern void NuLanguageSet(i32 value);

extern "C" void FUN_lb1x00401668(void *, void *);
extern void *(__stdcall *g_fn_lb1x02a17908)(i32);
extern void(__stdcall *g_fn_02a178f4)(void *);
extern void(__stdcall *g_fn_02a17d60)(i32, i32);

extern "C" i32 __stdcall FUN_005204e0(void *hinst, void *prev, char *cmdline, i32 ncmdshow) {
    g_hinst_00ad4ea0 = hinst;
    g_ncmdshow_00ad4ea8 = ncmdshow;
    SystemParametersInfoA(0x3a, 8, &PcStickyKeys, 0);
    SystemParametersInfoA(0x34, 8, &PcToggleKeys, 0);
    SystemParametersInfoA(0x32, 0x18, &PcFilterKeys, 0);
    SetAccessibility(0);
    SystemParametersInfoA(0x10, 0, &g_pcScreenSaverEnabled, 2);
    SystemParametersInfoA(0x11, 0, 0, 2);
    SetThreadExecutionState(0x80000003);
    CpuDetectFeatures();
    g_fn_02a17d60(0, 2);
    NuLanguageSet(2);
    NuPCProcessCommandLineArguments(cmdline);
    if ((u8)PcPlatformPolicy(1)) {
        g_fn_02a178f4(g_fn_lb1x02a17908(1));
        FUN_lb1x00401668(g_00921b54, g_009cc590);
    }
    FUN_00520460();
    return 0;
}

extern "C" __declspec(noreturn) void exit(int);

// from saga-pc nu2api/pc_window.cpp
extern "C" void PcQuitToWindows(void) {
    FUN_00520460();
    exit(0);
}

typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam, u32 lparam, i32 *handled);

struct Unk00518bf0 {
    void Set(float a, int b);
};

extern PcWindowCallback g_pcWindowCallbacks[];
extern i32 g_pcWindowCallbackCount;
extern "C" i32 PcWindowQuit;
extern "C" i32 SoundVoiceEnabledGate;
extern i32 g_pcClientX;
extern i32 g_pcClientY;
extern i32 g_unk009207c4;
extern i32 g_unk009207c8;
extern f32 g_pcMouseX;
extern f32 g_pcMouseY;
extern i32 g_unk009cc758;
extern void *g_unk009cc560;
extern "C" Unk00518bf0 nu_keyboard_owner;

__declspec(dllimport) void __stdcall PostQuitMessage(i32 code);

__declspec(dllimport) i32 __stdcall DefWindowProcA(void *hwnd, u32 msg, u32 wparam, u32 lparam);

extern "C" __declspec(noreturn) void __cdecl exit(int);

i32 FUN_00527f90();

extern "C" i32 PCDeviceShowCursor(i32 show);

extern "C" void PcKeyUp(i32 scan_code);

extern "C" void PcKeyDown(i32 scan_code);

i32 __stdcall FUN_005205c0(void *hwnd, u32 msg, u32 wparam, u32 lparam) {
    for (i32 i = 0; i < g_pcWindowCallbackCount; i++) {
        i32 handled = 0;
        i32 r = g_pcWindowCallbacks[i](hwnd, msg, wparam, lparam, &handled);
        if (handled != 0) {
            return r;
        }
    }
    switch (msg) {
        case 8:
            SoundVoiceEnabledGate = 0;
            return 0;
        case 3: {
            u32 w = (u16)lparam;
            u32 h = lparam >> 16;
            g_pcClientX = w;
            g_pcClientY = h;
        }
            return 0;
        case 5: {
            u32 w = (u16)lparam;
            u32 h = lparam >> 16;
            g_unk00921b20 = w;
            g_unk00921b24 = h;
            g_unk009207c4 = w;
            g_unk009207c8 = h;
        }
            return 0;
        case 2:
            PcWindowQuit = 1;
            PostQuitMessage(0);
            return 0;
        case 0x10:
            PcWindowQuit = 1;
            FUN_00520460();
            exit(0);
        case 0x1c:
            if (wparam == 0) {
                wparam = 0;
            } else {
                wparam = 1;
            }
        case 6:
            if ((u16)wparam != 0) {
                SoundVoiceEnabledGate = 1;
                if (FUN_00527f90()) {
                    return 0;
                }
                if (g_unk009cc758 == 1) {
                    SetCursor((HCURSOR)g_unk009cc560);
                    PCDeviceShowCursor(1);
                    return 0;
                }
                SetCursor(0);
                PCDeviceShowCursor(0);
                return 0;
            }
            SoundVoiceEnabledGate = 0;
            return 0;
        case 0x20:
            if (FUN_00527f90()) {
                return 0;
            }
            if (g_unk009cc758 == 1) {
                SetCursor((HCURSOR)g_unk009cc560);
                PCDeviceShowCursor(1);
                return 0;
            }
            SetCursor(0);
            PCDeviceShowCursor(0);
            return 0;
        case 0x101:
            PcKeyUp((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
            return 0;
        case 0x100:
            PcKeyDown((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wparam, lparam);
        case 0x281:
            return DefWindowProcA(hwnd, 0x281, wparam, 0);
        case 0x219:
            if (wparam == 7 || wparam == 0x8000) {
                nu_keyboard_owner.Set(2.0f, 3);
            }
        case 0x104:
            return 1;
        case 0x200:
            g_pcMouseX = (f32)(u16)lparam / (f32)g_unk00921b20;
            g_pcMouseY = (f32)(u16)(lparam >> 16) / (f32)g_unk00921b24;
            return 0;
    }
}
struct HINSTANCE__;
struct HWND__;

struct PC_WNDCLASSEXA {
    u32 cbSize;
    u32 style;
    i32(__stdcall *lpfnWndProc)(void *hwnd, u32 msg, u32 wparam, u32 lparam);
    i32 cbClsExtra;
    i32 cbWndExtra;
    HINSTANCE__ *hInstance;
    void *hIcon;
    void *hCursor;
    void *hbrBackground;
    const char *lpszMenuName;
    const char *lpszClassName;
    void *hIconSm;
};

struct PC_MSG {
    u32 data[7];
};

struct PC_RECT {
    i32 left;
    i32 top;
    i32 right;
    i32 bottom;
};

__declspec(dllimport) u16 __stdcall RegisterClassExA(const PC_WNDCLASSEXA *window_class);

__declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text, const char *caption, u32 type);

__declspec(dllimport) i32 __stdcall AdjustWindowRect(PC_RECT *rect, u32 style, i32 menu);

__declspec(dllimport)
HWND__ *__stdcall CreateWindowExA(u32 ex_style, const char *class_name, const char *window_name, u32 style, i32 x, i32 y, i32 width,
                                  i32 height, HWND__ *parent, void *menu, HINSTANCE__ *instance, void *param);

__declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);

__declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);

__declspec(dllimport) i32 __stdcall SendMessageA(HWND__ *hwnd, u32 msg, u32 wparam, void *lparam);

i32 NuPCCreateWindowFromHWnd(HWND__ *hwnd, i32 show);
extern PC_WNDCLASSEXA g_pcWindowClass;
extern PC_MSG g_pcWindowMessage;
extern i32 g_unk009cbe30;
extern i32 g_unk009cc2d8;
extern i32 g_unk009cc2dc;
extern i32 g_unk009207cc;
extern i32 g_unk009207d0;
extern char *g_unk00921b04;

// from saga-pc nu2api/pc_window.cpp (CreateGameWindow)
i32 NuPCCreateWindow(HINSTANCE__ *instance, i32 show, i32 icon_resource) {
    void *icon = LoadIconA(instance, (const char *)(u32)(u16)icon_resource);
    memset(&g_pcWindowMessage, 0, sizeof(g_pcWindowMessage));
    g_pcWindowClass.cbSize = sizeof(g_pcWindowClass);
    g_pcWindowClass.style = 3;
    g_pcWindowClass.lpfnWndProc = FUN_005205c0;
    g_pcWindowClass.cbClsExtra = 0;
    g_pcWindowClass.cbWndExtra = 0;
    g_pcWindowClass.hInstance = instance;
    g_pcWindowClass.hIcon = icon;
    g_pcWindowClass.hIconSm = icon;
    g_pcWindowClass.hCursor = LoadCursorA(0, (const char *)0x7f00);
    g_pcWindowClass.hbrBackground = (void *)6;
    g_pcWindowClass.lpszMenuName = 0;
    g_pcWindowClass.lpszClassName = "TTalesWindow";
    if (!RegisterClassExA(&g_pcWindowClass)) {
        MessageBoxA(0, "Window Registration Failed!", "Error!", 0x30);
        return 0;
    }
    u32 style = g_unk009cbe30 == 1 ? 0xcf0000 : 0x90000000;
    PC_RECT rect;
    rect.left = g_unk009207cc;
    rect.top = g_unk009207d0;
    i32 width = g_unk009207c4;
    i32 height = g_unk009207c8;
    if (rect.left < 0) {
        rect.left = (u32)(g_unk009cc2d8 - width) >> 1;
    }
    if (rect.top < 0) {
        rect.top = (u32)(g_unk009cc2dc - height) >> 1;
    }
    rect.right = rect.left + width;
    rect.bottom = rect.top + height;
    AdjustWindowRect(&rect, style, 0);
    rect.right -= rect.left;
    rect.bottom -= rect.top;
    HWND__ *window = CreateWindowExA(0, "TTalesWindow", (const char *)g_unk00921b04, style, rect.left, rect.top, rect.right, rect.bottom, 0,
                                     0, instance, 0);
    if (!window) {
        MessageBoxA(window, "Window Creation Failed!", "Error!", 0x30);
        return 0;
    }
    i32 result = NuPCCreateWindowFromHWnd(window, show);
    if (result == 1) {
        ShowWindow(window, show);
        UpdateWindow(window);
    }
    SendMessageA(window, 0x80, 1, icon);
    SendMessageA(window, 0x80, 0, icon);
    return result;
}

// from lb1 legogame/pc/windows.cpp
void Unk_00520bc0(void) {
}

// from lb1 legogame/pc/windows.cpp
void Unk_00520bd0(void) {
}

// from lb1 legogame/pc/windows.cpp
void Unk_00520be0(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c10(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c20(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c30(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c40(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
i32 Unk_00520c50(void) {
    return 0;
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c60(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c70(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c80(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520c90(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520ca0(void) {
}

// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp
void Unk_00520cb0(void) {
}
