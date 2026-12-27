// legogame/unk_0051f580.cpp: ported from lb1 (tools/mapping/port.py).
#define _WIN32_WINNT 0x0501 // NOLINT(readability-identifier-naming): SDK-required Windows XP API selector.
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "nu2api/nuwin32/pcapi.h"
#include <shellapi.h>
extern i32 g_nuWin32Unk009cc73c; // launched from Media Center
extern HWND g_nuPCWindow;
extern "C" HWND PCInputInstance;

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
    PCInputInstance = hwnd;
    return 1;
}

void RelaunchMediaCenterIfNecessary() {
    char path[MAX_PATH];
    if (GetSystemMetrics(SM_MEDIACENTER) && g_nuWin32Unk009cc73c &&
        ExpandEnvironmentStringsA("%SystemRoot%\\ehome\\ehshell.exe", path, MAX_PATH) &&
        GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
        ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
    }
}

static i32 NuWindowsConfigValues[19] = {0};
extern u8 g_unk009cc4f8[];

u8 *Unk_0051f690(void) {
    return g_unk009cc4f8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin.c
void NuWindowsSetConfigValue(i32 index, i32 value) {
    NuWindowsConfigValues[index] = value;
}

extern "C" void NudxFw_D3DBeginCriticalSection(void);

extern "C" void NudxFw_D3DEndCriticalSection(void);
extern MSG g_pcWindowMessage;

i32 NuWindowsGetConfigValue(i32 index) {
    return NuWindowsConfigValues[index];
}

i32 NuProcessSystemEvents(void) {
    NudxFw_D3DBeginCriticalSection();
    while (PeekMessageA(&g_pcWindowMessage, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&g_pcWindowMessage);
        DispatchMessageA(&g_pcWindowMessage);
        if (g_pcWindowMessage.message == WM_QUIT) {
            NudxFw_D3DEndCriticalSection();
            return 0;
        }
    }
    NudxFw_D3DEndCriticalSection();
    return 1;
}
