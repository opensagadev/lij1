// legogame/pc/windows.cpp: ported from lb1.
#define _WIN32_WINNT 0x0501
#include "nu2api/nuwin32/pcapi.h"
#include "nu2api/pc_options.h"
#include "legogame/pc/d3dCoreInit.h"
#include "lb1/nu2api/nucore/common.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nutex.h"
#include "nu2api/nucore/nuvuvec.h"
#include <errno.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <rpcsal.h>
#include <gameux.h>
#include <shellapi.h>
#include <shlobj.h>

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

extern char PcExecutableFilename[];
extern char g_unk009cc728[];
static i32 g_00921b54 = 1;
static char g_unk009cc768[260];
static char *g_009cc590[100];
extern "C" HWND PCInputInstance;
extern i32 g_nuWin32Unk009cc73c; // launched from Media Center
extern i32 g_unk009cc724;
extern i32 g_unk00920830;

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

extern "C" i32 g_unk009cc75c;
int NuLanguageGet(void);
void NuRegionSet(int value);
void NuLanguageSet(int value);

// from lb1 batman/pc/windows.cpp
i32 NuPCDetermineLanguage(i32 configuration_name) {
    char path[256];
    DWORD language;
    DWORD bytes = 4;
    HKEY key;

    NuStrCpy(path, "SOFTWARE\\");
    NuStrCat(path, (const char *)configuration_name);
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
        RegQueryValueExA(key, "LanguageVal", NULL, NULL, (LPBYTE)&language, &bytes);
        RegCloseKey(key);
    } else {
        language = GetUserDefaultLangID();
    }
    if (g_unk009cc75c == 0 && language == 0x409) {
        language = 0x809;
    }
    switch (language) {
        case 0x409:
            NuLanguageSet(3);
            break;
        case 0x406:
            NuLanguageSet(0xa);
            break;
        case 0x415:
            NuLanguageSet(0x10);
            break;
        case 0x419:
            NuLanguageSet(0x11);
            break;
        case 0x408:
            NuLanguageSet(0xe);
            break;
        case 0x405:
            NuLanguageSet(0xf);
            break;
        case 0x411:
            NuLanguageSet(0);
            break;
        case 0x412:
            NuLanguageSet(1);
            break;
        case 0x41d:
            NuLanguageSet(0xc);
            break;
        case 0x414:
            NuLanguageSet(0xb);
            break;
        case 0x416:
            NuLanguageSet(0x12);
            break;
        case 0x410:
        case 0x810:
            NuLanguageSet(7);
            break;
        case 0x413:
        case 0x813:
            NuLanguageSet(8);
            break;
        case 0x816:
            NuLanguageSet(9);
            break;
        case 0x40c:
        case 0x80c:
        case 0xc0c:
        case 0x100c:
        case 0x140c:
        case 0x180c:
            NuLanguageSet(5);
            break;
        case 0x407:
        case 0x807:
        case 0xc07:
        case 0x1007:
        case 0x1407:
            NuLanguageSet(4);
            break;
        case 0x809:
        case 0xc09:
        case 0x1009:
        case 0x1409:
        case 0x1809:
        case 0x1c09:
        case 0x2009:
        case 0x2409:
        case 0x2809:
        case 0x2c09:
        case 0x3009:
        case 0x3409:
            NuLanguageSet(2);
            break;
        case 0x40a:
        case 0x80a:
        case 0xc0a:
        case 0x100a:
        case 0x140a:
        case 0x180a:
        case 0x1c0a:
        case 0x200a:
        case 0x240a:
        case 0x280a:
        case 0x2c0a:
        case 0x300a:
        case 0x340a:
        case 0x380a:
        case 0x3c0a:
        case 0x400a:
        case 0x440a:
        case 0x480a:
        case 0x4c0a:
        case 0x500a:
            NuLanguageSet(6);
            break;
        default:
            switch (language & 0x3ff) {
                case 9:
                    return 2;
                case 12:
                    return 5;
                case 16:
                    return 7;
                case 7:
                    return 4;
                case 10:
                    return 6;
                case 6:
                    return 0xa;
                case 25:
                    return 0x11;
                case 21:
                    return 0x10;
                default:
                    return 2;
            }
    }
    switch (GetUserGeoID((GEOCLASS)16)) {
        case 0x27:
        case 0xa6:
        case 0xf4:
            NuRegionSet(2);
            break;
        case 0xf2:
            NuRegionSet(3);
            break;
        default:
            NuRegionSet(3);
            break;
    }
    return NuLanguageGet();
}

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

// from lb1 batman/pc/windows.cpp
void NuPCProcessCommandLineArguments(char *cmd) {
    i32 i;
    char c;
    g_00921b54 = 1;
    GetModuleFileNameA(GetModuleHandleA(0), g_unk009cc768, 0x104);
    g_009cc590[0] = g_unk009cc768;
    i = 0;
    do {
        c = g_unk009cc768[i];
        PcExecutableFilename[i] = c;
        i++;
    } while (c != 0);
    g_nuWin32Unk009cc73c = 0;
    g_unk009cc724 = 0;
    char *cursor = cmd;
    while (*cursor != 0) {
        cursor = (char *)SkipArgumentSpaces(cursor);
        if (*cursor == '"') {
            cursor = ParseArgumentToken(cursor, '"', &g_009cc590[g_00921b54]);
        } else {
            cursor = ParseArgumentToken(cursor, ' ', &g_009cc590[g_00921b54]);
        }
        if (NuStrICmp(g_009cc590[g_00921b54], "-RelaunchMCE") == 0) {
            g_nuWin32Unk009cc73c = 1;
        } else if (NuStrICmp(g_009cc590[g_00921b54], "-NoFocus_Pause") == 0) {
            g_unk009cc724 = 0;
        } else if (NuStrICmp(g_009cc590[g_00921b54], "-NoFocus_Process") == 0) {
            g_unk009cc724 = 1;
        } else if (NuStrIStr(g_009cc590[g_00921b54], "/timeout:") != 0) {
            i32 t;
            if (NuStrICmp(g_009cc590[g_00921b54], "/timeout:") == 0) {
                cursor = ParseArgumentToken(cursor, ' ', &g_009cc590[g_00921b54]);
            } else {
                g_009cc590[g_00921b54] += 9;
            }
            t = 0x5a;
            if (g_009cc590[g_00921b54] != 0) {
                t = NuAToI(g_009cc590[g_00921b54]);
            }
            if (errno == ERANGE || t > 0x5a || t < 0) {
                t = 0x5a;
            }
            g_unk00920830 = t;
        } else if (NuStrICmp(g_009cc590[g_00921b54], "-AllowCrashDump") != 0) {
            if (g_009cc590[g_00921b54] != 0) {
                g_00921b54++;
            }
        }
    }
}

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

// Asks the game explorer of Windows Vista whether the parental controls allow the game.
extern "C" i32 PcPlatformPolicy(u8 report_error) {
    BOOL allowed = TRUE;
    IGameExplorer *explorer = NULL;
    u8 initialized_com = CoInitialize(NULL) >= 0;
    HRESULT result = CoCreateInstance(__uuidof(GameExplorer), NULL, CLSCTX_INPROC_SERVER, __uuidof(IGameExplorer), (void **)&explorer);
    if (result >= 0 && explorer != NULL) {
        WCHAR executable[260] = {0};
        MultiByteToWideChar(0, 0, PcExecutableFilename, 260, executable, 260);
        BSTR name = SysAllocString(executable);
        HRESULT check_result = explorer->VerifyAccess(name, &allowed);
        if (name != NULL) {
            SysFreeString(name);
        }
        if (check_result < 0) {
            allowed = FALSE;
        }
    } else {
        allowed = TRUE;
    }
    if (explorer != NULL) {
        explorer->Release();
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

HWND g_nuPCWindow = NULL;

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

i32 PcUsePersonalFolder = 1;
i32 g_unk00921b14 = 800;
i32 g_unk00921b18 = 600;
f32 g_unk00921b1c = 1.0f;
char PcUserFolder[260] = {};

extern "C" char *PcGetUserFolder(const char *unused_company, const char *unused_product) {
    i32 folder = CSIDL_LOCAL_APPDATA;
    if (PcUsePersonalFolder) {
        folder = CSIDL_PERSONAL;
    }
    HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, PcUserFolder);
    if (FAILED(result)) {
        return NULL;
    }
    return PcUserFolder;
}

const char *PcCompanyName = "TTales";
const char *PcProductName = "GameTitle";

extern "C" i32 PcReadUserFile(const char *name, const char *prefix, i32 use_user_folder, void *buffer, i32 size) {
    char path[256];
    if (use_user_folder == 1) {
        strcpy(path, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(path, "\\");
        strcat(path, PcCompanyName);
        strcat(path, "\\");
        strcat(path, PcProductName);
        strcat(path, "\\");
        strcat(path, prefix);
    } else {
        strcpy(path, prefix);
    }
    strcat(path, name);
    FILE *file = fopen(path, "rb");
    if (!file) {
        return 0;
    }
    fread(buffer, size, 1, file);
    fclose(file);
    return 1;
}

extern "C" i32 PcWriteUserFile(const char *name, const char *prefix, i32 use_user_folder, const void *buffer, i32 size) {
    char path[256];
    if (use_user_folder == 1) {
        strcpy(path, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(path, "\\");
        strcat(path, PcCompanyName);
        strcat(path, "\\");
        strcat(path, PcProductName);
        strcat(path, "\\");
        strcat(path, prefix);
    } else {
        strcpy(path, prefix);
    }
    strcat(path, name);
    FILE *file = fopen(path, "wb");
    if (!file) {
        return 0;
    }
    fwrite(buffer, size, 1, file);
    fclose(file);
    return 1;
}

char PcFileDirectory[128] = {};
char PcFilePath[128] = {};

extern "C" void PCOptionsBuildFolder(char *destination) {
    i32 folder = CSIDL_LOCAL_APPDATA;
    if (PcUsePersonalFolder != 0) {
        folder = CSIDL_PERSONAL;
    }
    HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, PcUserFolder);
    const char *source = result < 0 ? NULL : PcUserFolder;
    // MATCH-EXCEPTION: copied by hand; the original walks both pointers, which the strcpy intrinsic never emits
    char *target = destination;
    char c;
    do {
        c = *source++;
        *target++ = c;
    } while (c != 0);
    strcat(destination, "\\");
    strcat(destination, PcCompanyName);
    strcat(destination, "\\");
    strcat(destination, PcProductName);
    DWORD attributes = GetFileAttributesA(destination);
    strcat(destination, "\\");
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        SHCreateDirectoryExA(NULL, destination, NULL);
    }
}

extern "C" FILE *PcOpenPlatformFile(const char *name, const char *prefix, i32 use_user_folder, const char *mode) {
    if (use_user_folder == 1) {
        strcpy(PcFileDirectory, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcCompanyName);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcProductName);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, prefix);
    } else {
        strcpy(PcFileDirectory, prefix);
    }
    strcpy(PcFilePath, PcFileDirectory);
    strcat(PcFilePath, name);
    FILE *file = fopen(PcFilePath, mode);
    if (!file) {
        strcpy(PcFileDirectory, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcCompanyName);
        CreateDirectoryA(PcFileDirectory, NULL);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcProductName);
        CreateDirectoryA(PcFileDirectory, NULL);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, prefix);
        CreateDirectoryA(PcFileDirectory, NULL);
        file = fopen(PcFilePath, mode);
    }
    return file;
}

extern u8 g_mouseCursorBits[4224];
char *g_unk00921b04 = "TitleNotSet";
i32 g_mouseCursorTid = -1;

extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void *NuHwParameter33;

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

extern "C" void PcRegisterSaveFolder(const char *company, const char *product, const char *title, i32 personal) {
    PcCompanyName = company;
    PcProductName = product;
    g_unk00921b04 = (char *)title;
    PcUsePersonalFolder = personal;
    g_unk009cc738 = 1;
}

extern "C" i32 SoundVoiceEnabledGate;
extern void *g_unk009cc560;
extern i32 g_unk009cc758;
extern i32(__stdcall *g_unk02a17b84)(i32);
extern i32(__stdcall *g_unk02a17b74)(void *);
extern WNDCLASSEXA g_pcWindowClass;

u8 *Unk_005200f0(void) {
    return (u8 *)&g_pcWindowClass;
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
struct numtl_s;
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
extern u32 g_pcScreenSaverEnabled;

void NudxFw_ReleaseThumbnailScreenshotData();

void NuRndrShutdown_00521400(void);

extern "C" void PcDestroyPlatform(void);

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

extern "C" void CpuDetectFeatures(void);

extern "C" void NuMain(i32 argc, char **argv);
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
        NuMain(g_00921b54, g_009cc590);
    }
    FUN_00520460();
    return 0;
}

// from saga-pc nu2api/pc_window.cpp
extern "C" void PcQuitToWindows(void) {
    FUN_00520460();
    exit(0);
}

struct NuKeyboardOwner { // size 0x44
    u8 state[0x44];
    NuKeyboardOwner();
    ~NuKeyboardOwner();
    void ScheduleRescan(f32 interval, i32 repetitions);
};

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
CD3DCoreInit g_d3dCoreGrab;
extern "C" {
    NuKeyboardOwner nu_keyboard_owner;
}

i32 FUN_00527f90();

extern "C" i32 PCDeviceShowCursor(i32 show);

extern "C" void PcKeyUp(i32 scan_code);

extern "C" void PcKeyDown(i32 scan_code);

LRESULT CALLBACK FUN_005205c0(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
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
            u32 h = (u32)lparam >> 16;
            g_pcClientX = w;
            g_pcClientY = h;
        }
            return 0;
        case 5: {
            u32 w = (u16)lparam;
            u32 h = (u32)lparam >> 16;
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
            PcKeyUp((i32)(((i32)lparam >> 1 & 0xff80ffff) | (u32)lparam) >> 16 & 0xff);
            return 0;
        case 0x100:
            PcKeyDown((i32)(((i32)lparam >> 1 & 0xff80ffff) | (u32)lparam) >> 16 & 0xff);
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wparam, lparam);
        case 0x281:
            return DefWindowProcA(hwnd, 0x281, wparam, 0);
        case 0x219:
            if (wparam == 7 || wparam == 0x8000) {
                nu_keyboard_owner.ScheduleRescan(2.0f, 3);
            }
        case 0x104:
            return 1;
        case 0x200:
            g_pcMouseX = (f32)(u16)lparam / (f32)g_unk00921b20;
            g_pcMouseY = (f32)(u16)((u32)lparam >> 16) / (f32)g_unk00921b24;
            return 0;
    }
}

extern i32 g_unk009cbe30;
extern i32 g_unk009cc2d8;
extern i32 g_unk009cc2dc;
extern i32 g_unk009207cc;
extern i32 g_unk009207d0;

// from saga-pc nu2api/pc_window.cpp (CreateGameWindow)
i32 NuPCCreateWindow(HINSTANCE instance, i32 show, i32 icon_resource) {
    HICON icon = LoadIconA(instance, (const char *)(u32)(u16)icon_resource);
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
    g_pcWindowClass.hbrBackground = (HBRUSH)6;
    g_pcWindowClass.lpszMenuName = 0;
    g_pcWindowClass.lpszClassName = "TTalesWindow";
    if (!RegisterClassExA(&g_pcWindowClass)) {
        MessageBoxA(0, "Window Registration Failed!", "Error!", 0x30);
        return 0;
    }
    u32 style = g_unk009cbe30 == 1 ? 0xcf0000 : 0x90000000;
    RECT rect;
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
    HWND window = CreateWindowExA(0, "TTalesWindow", (const char *)g_unk00921b04, style, rect.left, rect.top, rect.right, rect.bottom, 0, 0,
                                  instance, 0);
    if (!window) {
        MessageBoxA(window, "Window Creation Failed!", "Error!", 0x30);
        return 0;
    }
    i32 result = NuPCCreateWindowFromHWnd(window, show);
    if (result == 1) {
        ShowWindow(window, show);
        UpdateWindow(window);
    }
    SendMessageA(window, 0x80, 1, (LPARAM)icon);
    SendMessageA(window, 0x80, 0, (LPARAM)icon);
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
