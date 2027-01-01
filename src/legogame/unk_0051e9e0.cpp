// legogame/unk_0051e9e0.cpp: ported from lb1.
#include "nu2api/nuwin32/pcapi.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <windows.h>
#include "lb1/nu2api/nucore/nustring.h"

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
void PC_WINDOW_OPTIONS::SetClientWidth(i32 value) {
    client_width = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
void PC_WINDOW_OPTIONS::SetClientHeight(i32 value) {
    client_height = value;
}

struct PC_STICKYKEYS { // size 0x8
    u32 cbSize;
    u32 dwFlags;
};

struct PC_FILTERKEYS { // size 0x18
    u32 cbSize;
    u32 dwFlags;
    u32 iWaitMSec;
    u32 iDelayMSec;
    u32 iRepeatMSec;
    u32 iBounceMSec;
};

PC_STICKYKEYS PcStickyKeys = {sizeof(PC_STICKYKEYS)};
PC_STICKYKEYS PcToggleKeys = {sizeof(PC_STICKYKEYS)};
PC_FILTERKEYS PcFilterKeys = {sizeof(PC_FILTERKEYS)};

struct Unk_lb1x00526370_s {
    u8 unk_00[0x484];
    i32 value; // 0x484
    void Set(i32 v);
};

struct Unk_0051ea10_s {
    u8 unk_00[0x160];
    i32 value; // 0x160
    i32 IsOne() const;
};

struct Unk_0051ea00_s {
    u8 unk_00[0x480];
    i32 value; // 0x480
    void Set(i32 v);
};

void Unk_0051ea00_s::Set(i32 v) {
    value = v;
}

i32 Unk_0051ea10_s::IsOne() const {
    return value == 1;
}

typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam, u32 lparam, i32 *handled);
extern PcWindowCallback g_pcWindowCallbacks[];
extern i32 g_pcWindowCallbackCount;

// from saga-pc nu2api/pc_window.cpp
extern "C" void RegisterWindowCallback(PcWindowCallback callback) {
    g_pcWindowCallbacks[g_pcWindowCallbackCount++] = callback;
}

// from saga-pc nu2api/pc_window.cpp
extern "C" void PCUnmaskFloatExceptions(u32 mask) {
    u32 control = _controlfp(0, 0);
    control &= ~mask;
    _controlfp(control, _MCW_EM);
}

// from saga-pc nu2api/pc_window.cpp
extern "C" void SetAccessibility(u8 restore) {
    if (restore) {
        SystemParametersInfoA(0x3b, sizeof(PcStickyKeys), &PcStickyKeys, 0);
        SystemParametersInfoA(0x35, sizeof(PcToggleKeys), &PcToggleKeys, 0);
        SystemParametersInfoA(0x33, sizeof(PcFilterKeys), &PcFilterKeys, 0);
    } else {
        PC_STICKYKEYS sticky = PcStickyKeys;
        if (!(sticky.dwFlags & 1)) {
            sticky.dwFlags &= ~12;
            SystemParametersInfoA(0x3b, sizeof(sticky), &sticky, 0);
        }
        PC_STICKYKEYS toggle = PcToggleKeys;
        if (!(toggle.dwFlags & 1)) {
            toggle.dwFlags &= ~12;
            SystemParametersInfoA(0x35, sizeof(toggle), &toggle, 0);
        }
        PC_FILTERKEYS filter = PcFilterKeys;
        if (!(filter.dwFlags & 1)) {
            filter.dwFlags &= ~12;
            SystemParametersInfoA(0x33, sizeof(filter), &filter, 0);
        }
    }
}

extern u32 g_unk009d1374;
void NuRegionSet(int value);
void NuLanguageSet(int value);
extern u32 g_unk009d1378;
int NuLanguageGet(void);

// from lb1 legogame/pc/windows.cpp
// saga-pc PcNativeSelectLanguage; the caller (nufile_pc.cpp) declares the
// argument as i32, it is really the registry configuration name.

int NuLanguageGet(void);

const char *SkipArgumentSpaces(const char *p) {
    while (*p == ' ') {
        p++;
    }
    return p;
}

char *ParseArgumentToken(char *p, char delim, char **out) {
    int n = 0;
    if (*p == delim) {
        p++;
    }
    *out = p;
    if (*p) {
        do {
            if (*p == delim) {
                *p = 0;
                p++;
                break;
            }
            p++;
            n++;
        } while (*p);
    }
    if (!n) {
        *out = 0;
    }
    return p;
}

extern i32 g_unk0094d3f4;
extern char g_unk009d1388[264];
extern char g_009d11a0[400];
extern char PcExecutableFilename[];
extern i32 g_nuWin32Unk009d1354;
extern i32 g_unk009d1334;
extern i32 g_unk0094c0c4;
extern i32 g_unk009d1338;
extern i32 g_unk009d133c;

#include <errno.h>
extern const GUID PcPlatformPolicyClassId;
extern const GUID PcPlatformPolicyInterfaceId;
extern char PcExecutableFilename[];
extern "C" HWND PCInputInstance;

extern "C" BOOL PcIsWindowsVistaOrLater(void) {
    OSVERSIONINFOEXA info;
    DWORDLONG condition;
    memset(&info, 0, sizeof(info));
    info.dwOSVersionInfoSize = sizeof(info);
    info.dwMajorVersion = 6;
    info.dwMinorVersion = 0;
    condition = VerSetConditionMask(0, VER_MAJORVERSION, VER_GREATER_EQUAL);
    condition = VerSetConditionMask(condition, VER_MINORVERSION, VER_GREATER_EQUAL);
    return VerifyVersionInfoA(&info, VER_MAJORVERSION | VER_MINORVERSION, condition);
}
struct PC_PLATFORM_POLICY;

struct PC_PLATFORM_POLICY_METHODS {
    void *query_interface;
    void *add_ref;
    ULONG(__stdcall *release)(PC_PLATFORM_POLICY *self);
    void *pad0c;
    void *pad10;
    void *pad14;
    HRESULT(__stdcall *check)(PC_PLATFORM_POLICY *self, BSTR name, BOOL *out);
};

struct PC_PLATFORM_POLICY {
    PC_PLATFORM_POLICY_METHODS *methods;
};

extern "C" i32 PcPlatformPolicy(u8 report_error) {
    BOOL allowed = TRUE;
    PC_PLATFORM_POLICY *policy = NULL;
    u8 initialized_com = CoInitialize(NULL) >= 0;
    HRESULT result = CoCreateInstance(PcPlatformPolicyClassId, NULL, 1, PcPlatformPolicyInterfaceId, (void **)&policy);
    if (result >= 0 && policy != NULL) {
        WCHAR executable[260] = {0};
        MultiByteToWideChar(0, 0, PcExecutableFilename, 260, executable, 260);
        BSTR name = SysAllocString(executable);
        HRESULT check_result = policy->methods->check(policy, name, &allowed);
        if (name != NULL) {
            SysFreeString(name);
        }
        if (check_result < 0) {
            allowed = FALSE;
        }
    } else {
        allowed = TRUE;
    }
    if (policy != NULL) {
        policy->methods->release(policy);
    }
    if (initialized_com) {
        CoUninitialize();
    }
    if (!allowed && report_error) {
        NuLanguageGet();
        MessageBoxA(PCInputInstance, "You do not have sufficient permissions to play this game.", "Insufficient Permissions", MB_ICONERROR);
    }
    return allowed == TRUE;
}
