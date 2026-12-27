// legogame/unk_0051f580.cpp: ported from lb1 (tools/mapping/port.py).
#define _WIN32_WINNT 0x0501 // NOLINT(readability-identifier-naming): SDK-required Windows XP API selector.
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "nu2api/nuwin32/pcapi.h"
#include <shellapi.h>
// GLOBAL: LEGOINDY 0x009cc73c
extern i32 g_nuWin32Unk009cc73c; // launched from Media Center
// GLOBAL: LEGOINDY 0x02a1a000
extern HWND g_nuPCWindow;
// GLOBAL: LEGOINDY 0x00ad4ea4
extern HWND g_hwnd_ad4ea4;

// FUNCTION: LEGOINDY 0x0051f580
int NuPCCreateWindowFromHWnd(HWND hwnd, int show) {
    HANDLE mutex = CreateMutexA(NULL, TRUE, "TTales-{BB049982-BDFA-42a0-8584-3917255CBA0E} ");
    bool already_running = GetLastError() == ERROR_ALREADY_EXISTS;
    if (mutex) {
        ReleaseMutex(mutex);
    }
    if (already_running) {
        HWND other = g_nuPCWindow;
        if (other) {
            SetForegroundWindow(other);
            if (IsIconic(other)) {
                ShowWindow(other, SW_RESTORE);
            }
        }
        CoUninitialize();
        return 0;
    }
    g_nuPCWindow = hwnd;
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    g_hwnd_ad4ea4 = hwnd;
    return 1;
}

// FUNCTION: LEGOINDY 0x0051f610
void RelaunchMediaCenterIfNecessary() {
    char path[MAX_PATH];
    if (GetSystemMetrics(SM_MEDIACENTER) && g_nuWin32Unk009cc73c &&
        ExpandEnvironmentStringsA("%SystemRoot%\\ehome\\ehshell.exe", path, MAX_PATH) &&
        GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
        ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
    }
}

// GLOBAL: LEGOINDY 0x009cc4f8
static i32 NuWindowsConfigValues[19] = {0};
// GLOBAL: LEGOINDY 0x009cc4f8
extern u8 g_unk009cc4f8[];

// FUNCTION: LEGOINDY 0x0051f690
u8 *Unk_0051f690(void) {
    return g_unk009cc4f8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin.c
// FUNCTION: LEGOINDY 0x0051f6a0
void NuWindowsSetConfigValue(i32 index, i32 value) {
    NuWindowsConfigValues[index] = value;
}

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);
// GLOBAL: LEGOINDY 0x009cc574
extern MSG g_unk009cc574;

// FUNCTION: LEGOINDY 0x0051f6b0
i32 NuWindowsGetConfigValue(i32 index) {
    return NuWindowsConfigValues[index];
}

// FUNCTION: LEGOINDY 0x0051f6c0
i32 NuProcessSystemEvents(void) {
    NudxFw_D3DBeginCriticalSection();
    while (PeekMessageA(&g_unk009cc574, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&g_unk009cc574);
        DispatchMessageA(&g_unk009cc574);
        if (g_unk009cc574.message == WM_QUIT) {
            NudxFw_D3DEndCriticalSection();
            return 0;
        }
    }
    NudxFw_D3DEndCriticalSection();
    return 1;
}
