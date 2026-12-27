// nu2api/nucore/pc/nufile_pc.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nuthread.h"
#include <math.h>
#include <string.h>
#include <windows.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\pc\\nufile_pc.cpp"

// --- NuSysDir ---------------------------------------------------------------

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// One NuSysDirRead result. Times are local, one byte per field.
struct NUSYSDIRTIME_s {
    u8 second; // 0x0
    u8 minute; // 0x1
    u8 hour;   // 0x2
    u8 day;    // 0x3
    u8 month;  // 0x4
    u8 year;   // 0x5, low byte of the full year
    u8 zero;   // 0x6
};

struct NUSYSDIRENTRY_s {
    u32 mode; // 0x00, 0x100 read, 0x180 read-only (sic), +0x2000 directory
    u8 pad4[8 - 4];
    u32 size; // 0x08
    u8 pad0c;
    NUSYSDIRTIME_s created; // 0x0d
    u8 pad14;
    NUSYSDIRTIME_s accessed; // 0x15
    u8 pad1c;
    NUSYSDIRTIME_s written; // 0x1d
    u32 u24;                // 0x24
    u8 pad28[0x40 - 0x28];
    char name[MAX_PATH]; // 0x40
};

// GLOBAL: LEGOINDY 0x00b05820
i32 nusysdir_count;
// GLOBAL: LEGOINDY 0x00b05828
char *nusysdir_names[16];
// GLOBAL: LEGOINDY 0x00b038b8
HANDLE nusysdir_handles[16];
// GLOBAL: LEGOINDY 0x00b03bb8
WIN32_FIND_DATAA nusysdir_finddata[16];

// FUNCTION: LEGOINDY 0x006b9f70
i32 NuSysDirOpen(char *path) {
    char buf[200];
    i32 i;
    if (nusysdir_count == 16) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        if (nusysdir_names[i] == NULL) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    strcpy(buf, path);
    if (buf[strlen(buf) - 1] != '\\') {
        strcat(buf, "\\");
    }
    strcat(buf, "*.*");
    nusysdir_names[i] = (char *)NuMemAllocFn(strlen(buf) + 4, ORIGINAL_FILE, 0x22a);
    strcpy(nusysdir_names[i], buf);
    nusysdir_count++;
    nusysdir_handles[i] = FindFirstFileA(nusysdir_names[i], &nusysdir_finddata[i]);
    if (nusysdir_handles[i] == INVALID_HANDLE_VALUE) {
        NuMemFreeFn(nusysdir_names[i], ORIGINAL_FILE, 0x232);
        nusysdir_count--;
        nusysdir_names[i - 1] = NULL; // sic (Mac too)
        return -1;
    }
    return i;
}

// FUNCTION: LEGOINDY 0x006ba150
i32 NuSysDirClose(i32 dir) {
    NuMemFreeFn(nusysdir_names[dir], ORIGINAL_FILE, 0x23e);
    nusysdir_names[dir - 1] = NULL; // sic
    FindClose(nusysdir_handles[dir]);
    nusysdir_count--;
    return 0;
}

// FUNCTION: LEGOINDY 0x006ba1a0
i32 NuSysDirRead(i32 dir, NUSYSDIRENTRY_s *entry) {
    FILETIME local;
    SYSTEMTIME st;
    WIN32_FIND_DATAA *data = &nusysdir_finddata[dir];
    u32 mode = 0x100;
    if (data->dwFileAttributes & FILE_ATTRIBUTE_READONLY) {
        mode = 0x180;
    }
    if (data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        mode += 0x2000;
    }
    entry->mode = mode;
    entry->size = nusysdir_finddata[dir].nFileSizeLow;
    entry->u24 = 0;
    strcpy(entry->name, nusysdir_finddata[dir].cFileName);
    FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftCreationTime, &local);
    FileTimeToSystemTime(&local, &st);
    entry->created.second = (u8)st.wSecond;
    entry->created.minute = (u8)st.wMinute;
    entry->created.hour = (u8)st.wHour;
    entry->created.day = (u8)st.wDay;
    entry->created.month = (u8)st.wMonth;
    entry->created.year = (u8)st.wYear;
    entry->created.zero = 0;
    FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftLastWriteTime, &local);
    FileTimeToSystemTime(&local, &st);
    entry->written.second = (u8)st.wSecond;
    entry->written.minute = (u8)st.wMinute;
    entry->written.hour = (u8)st.wHour;
    entry->written.day = (u8)st.wDay;
    entry->written.month = (u8)st.wMonth;
    entry->written.year = (u8)st.wYear;
    entry->written.zero = 0;
    FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftLastAccessTime, &local);
    FileTimeToSystemTime(&local, &st);
    entry->accessed.second = (u8)st.wSecond;
    entry->accessed.minute = (u8)st.wMinute;
    entry->accessed.hour = (u8)st.wHour;
    entry->accessed.day = (u8)st.wDay;
    entry->accessed.month = (u8)st.wMonth;
    entry->accessed.year = (u8)st.wYear;
    entry->accessed.zero = 0;
    if (data->dwFileAttributes == 0xffffffff) {
        return 0;
    }
    if (FindNextFileA(nusysdir_handles[dir], data) != 1) {
        data->dwFileAttributes = 0xffffffff;
    }
    return strlen(entry->name);
}

// --- NuFile directory API over NuSysDir
// ---------------------------------------

// The fields of nupad_gen.cpp's NUFILEDEVICE these use.
struct NUFILEDEVICE {
    i32 id; // 0x0, 1 = no directories (NuFileOpenDir returns 0x1000), 2 = ";1"
    u8 pad4[0x22c - 4];
    i32 (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          i32 size); // 0x22c
};

// What NuFileReadDir returns (saga saveload reads it as raw bytes).
struct NUFILEDIRTIME_s {
    u8 second; // 0x0
    u8 minute; // 0x1
    u8 hour;   // 0x2
    u8 day;    // 0x3
    u8 month;  // 0x4
    u8 pad5;
    u16 year; // 0x6
};

struct NUFILEDIRENTRY_s {
    u32 attrib;              // 0x00, 1 read, 2 write, 4 exec, 8 directory
    u32 size;                // 0x04
    NUFILEDIRTIME_s created; // 0x08
    NUFILEDIRTIME_s written; // 0x10
    char name[MAX_PATH];     // 0x18
};

// FUNCTION: LEGOINDY 0x006ba360
i32 NuFileCreateDir(char *path) {
    SECURITY_ATTRIBUTES sa;

    sa.bInheritHandle = TRUE;
    sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    return CreateDirectoryA(path, &sa);
}

// FUNCTION: LEGOINDY 0x006ba390
i32 NuFileCreatePath(char *path) {
    return 0;
}

struct NuFileInfo {
    u32 flags;
    u32 size;
    u8 created_second;
    u8 created_minute;
    u8 created_hour;
    u8 created_day;
    u8 created_month;
    i16 created_year;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    i16 year;
    char name[1];
};

// FUNCTION: LEGOINDY 0x006ba3a0
i32 NuFileGetInfo(char *path, NuFileInfo *info) {
    WIN32_FILE_ATTRIBUTE_DATA attributes;
    SYSTEMTIME time;
    u32 flags;

    GetFileAttributesExA(path, GetFileExInfoStandard, &attributes);
    flags = (attributes.dwFileAttributes & FILE_ATTRIBUTE_ENCRYPTED) | 0x400;
    flags >>= 9;
    flags |= attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
    flags >>= 1;
    flags |= ~(attributes.dwFileAttributes << 1) & 2;
    info->flags = flags;
    info->name[0] = 0;
    info->size = attributes.nFileSizeLow;
    FileTimeToSystemTime(&attributes.ftCreationTime, &time);
    info->created_year = (i16)time.wYear;
    info->created_month = (u8)time.wMonth;
    info->created_day = (u8)time.wDay;
    info->created_hour = (u8)time.wHour;
    info->created_minute = (u8)time.wMinute;
    info->created_second = (u8)time.wSecond;
    FileTimeToSystemTime(&attributes.ftLastWriteTime, &time);
    info->year = (i16)time.wYear;
    info->month = (u8)time.wMonth;
    info->day = (u8)time.wDay;
    info->hour = (u8)time.wHour;
    info->minute = (u8)time.wMinute;
    info->second = (u8)time.wSecond;
    return 1;
}

// FUNCTION: LEGOINDY 0x006ba480
i32 NuFileDelete(char *path) {
    return DeleteFileA(path);
}

// --- NuThread ---------------------------------------------------------------

// GLOBAL: LEGOINDY 0x00b05824
volatile i32 g_nuCritSecCount;
// volatile like the count: other threads change LockCount between two reads.
// GLOBAL: LEGOINDY 0x00b038e8
volatile CRITICAL_SECTION g_nuCritSecs[13];
// LockCount of a freshly initialised section.
// GLOBAL: LEGOINDY 0x00970c54
extern LONG g_nuCritSecUnlocked;

// FUNCTION: LEGOINDY 0x006ba490
i32 NuThreadCreateCriticalSection(void) {
    if (g_nuCritSecCount <= 12) {
        g_nuCritSecCount++;
        InitializeCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[g_nuCritSecCount]);
        g_nuCritSecUnlocked = g_nuCritSecs[g_nuCritSecCount].LockCount;
        return g_nuCritSecCount;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006ba4e0
void NuThreadDestroyCriticalSection(i32 cs) {
}

// FUNCTION: LEGOINDY 0x006ba4f0
void NuThreadCriticalSectionBegin(i32 cs) {
    if (cs >= 1 && cs <= 12) {
        EnterCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[cs]);
    }
}

// FUNCTION: LEGOINDY 0x006ba510
void NuThreadCriticalSectionEnd(i32 cs) {
    if (cs >= 1 && cs <= 12) {
        LeaveCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[cs]);
    }
}

// FUNCTION: LEGOINDY 0x006ba530
bool NuIsCriticalSectionLocked(i32 cs) {
    if (cs >= 1 && cs <= 12) {
        return g_nuCritSecs[cs].LockCount != g_nuCritSecUnlocked;
    }
    return true;
}

struct nuthread_s {
    HANDLE thread;
    HANDLE signal;
};

// GLOBAL: LEGOINDY 0x00b03b28
extern nuthread_s g_nuThreads[];
// GLOBAL: LEGOINDY 0x00b05868
extern u8 g_nuThreadUsed[16];

// Not paired with a LIJ1 address: the functions here need it.
static inline i32 NuThreadFindFree(void) {
    i32 i = 0;
    do {
        if (g_nuThreadUsed[i] == 0) {
            return i;
        }
        i++;
    } while (i < 16);
    return -1;
}

// FUNCTION: LEGOINDY 0x006ba560
i32 NuThreadCreate(LPTHREAD_START_ROUTINE func, void *param, i32 priority) {
    i32 i = NuThreadFindFree();
    if (i == -1) {
        return -1;
    }
    g_nuThreads[i].signal = CreateSemaphoreA(NULL, 0, 8, NULL);
    g_nuThreads[i].thread = CreateThread(NULL, 4, func, param, 0, NULL);
    HANDLE h = g_nuThreads[i].thread;
    switch (priority) {
        case -2:
            SetThreadPriority(h, THREAD_PRIORITY_LOWEST);
            break;
        case -1:
            SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL);
            break;
        case 0:
            SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
            break;
        case 1:
            SetThreadPriority(h, THREAD_PRIORITY_ABOVE_NORMAL);
            break;
        case 2:
            SetThreadPriority(h, THREAD_PRIORITY_HIGHEST);
            break;
    }
    ResumeThread(g_nuThreads[i].thread);
    g_nuThreadUsed[i] = 1;
    return i;
}

// FUNCTION: LEGOINDY 0x006ba610
void NuThreadSignalSend(i32 thread) {
    ReleaseSemaphore(g_nuThreads[thread].signal, 1, NULL);
}

// FUNCTION: LEGOINDY 0x006ba630
void NuThreadSignalRecieve(i32 thread) {
    WaitForSingleObject(g_nuThreads[thread].signal, INFINITE);
}

// FUNCTION: LEGOINDY 0x006ba650
void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout) {
    WaitForSingleObject(g_nuThreads[thread].signal, timeout);
}

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
struct NetStatCounters { // size 0x10
    u32 values[4];       // 0x0
    NetStatCounters();
    void Clear();
    NetStatCounters &KeepMax(const NetStatCounters &other);
    NetStatCounters &operator+=(const NetStatCounters &other);
    NetStatCounters &operator-=(const NetStatCounters &other);
};

struct Unk_006bab80_s {
    Unk_006bab80_s *Get();
};
