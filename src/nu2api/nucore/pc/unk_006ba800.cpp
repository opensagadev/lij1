// nu2api/nucore/pc/unk_006ba800.cpp: ported from lb1 (tools/mapping/port.py).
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
extern i32 nusysdir_count;
// GLOBAL: LEGOINDY 0x00b05828
extern char *nusysdir_names[16];
// GLOBAL: LEGOINDY 0x00b038b8
extern HANDLE nusysdir_handles[16];
extern WIN32_FIND_DATAA nusysdir_finddata[16];

// Not paired with a LIJ1 address: the functions here need it.
static i32 NuSysDirOpen(char *path) {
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

// Not paired with a LIJ1 address: the functions here need it.
static i32 NuSysDirClose(i32 dir) {
    NuMemFreeFn(nusysdir_names[dir], ORIGINAL_FILE, 0x23e);
    nusysdir_names[dir - 1] = NULL; // sic
    FindClose(nusysdir_handles[dir]);
    nusysdir_count--;
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
inline i32 NuSysDirRead(i32 dir, NUSYSDIRENTRY_s *entry) {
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

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);

void Unk_006b90f0(i32 error); // empty in the release build
// GLOBAL: LEGOINDY 0x00970bb4
extern NUFILEDEVICE *nudir_default_device;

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

// FUNCTION: LEGOINDY 0x006ba800
i32 NuFileOpenDir(char *path) {
    char buf[256];
    NUFILEDEVICE *device = NuFileGetDeviceFromPath(path);
    if (device == NULL) {
        device = nudir_default_device;
    }
    device->format_name_fn(device, buf, path, 0x100);
    if (device->id == 2) {
        strcat(buf, ";1");
    }
    if (device->id == 1) {
        return 0x1000;
    }
    i32 dir = NuSysDirOpen(buf);
    if (dir < 0) {
        return 0;
    }
    return dir + 1;
}

// FUNCTION: LEGOINDY 0x006ba8e0
void NuFileCloseDir(i32 file) {
    if (file < 0x1000) {
        NuSysDirClose(file - 1);
    }
}

// FUNCTION: LEGOINDY 0x006ba930
i32 NuFileReadDir(i32 file, NUFILEDIRENTRY_s *out) {
    NUSYSDIRENTRY_s entry;
    i32 len = 0;
    if (file >= 0x1000) {
        return 0;
    }
    i32 result = NuSysDirRead(file - 1, &entry);
    if (result > 0) {
        out->attrib = ((((((entry.mode >> 2) & 0x800) | (entry.mode & 0x100)) >> 2 | (entry.mode & 0x80)) >> 2 | (entry.mode & 0x40)) >> 4);
        out->size = entry.size;
        out->created.second = entry.created.second;
        out->created.minute = entry.created.minute;
        out->created.hour = entry.created.hour;
        out->created.day = entry.created.day;
        out->created.month = entry.created.month;
        out->created.year = entry.created.year + (entry.created.zero << 8);
        out->written.second = entry.written.second;
        out->written.minute = entry.written.minute;
        out->written.hour = entry.written.hour;
        out->written.day = entry.written.day;
        out->written.month = entry.written.month;
        out->written.year = entry.written.year + (entry.written.zero << 8);
        strcpy(out->name, entry.name);
        len = strlen(out->name);
    } else if (result < 0) {
        Unk_006b90f0(result);
    }
    return len;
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

// volatile like the count: other threads change LockCount between two reads.
// GLOBAL: LEGOINDY 0x00b038e8
extern volatile CRITICAL_SECTION g_nuCritSecs[13];

// Not paired with a LIJ1 address: the functions here need it.
static void NuThreadCriticalSectionBegin(i32 cs) {
    if (cs >= 1 && cs <= 12) {
        EnterCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[cs]);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void NuThreadCriticalSectionEnd(i32 cs) {
    if (cs >= 1 && cs <= 12) {
        LeaveCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[cs]);
    }
}

struct nuthread_s {
    HANDLE thread;
    HANDLE signal;
};

// --- NuPSFile ----------------------------------------------------------------

// GLOBAL: LEGOINDY 0x00970bd0
extern HANDLE g_nuPSFileHandles[64];
// GLOBAL: LEGOINDY 0x00970d00
extern volatile i32 g_nuPSFileCritSec; // -1 until the first open

// Not paired with a LIJ1 address: the functions here need it.
static inline i32 NuPSFileFreeSlot(void) {
    i32 i;
    for (i = 0; i < 64; i++) {
        if (g_nuPSFileHandles[i] == INVALID_HANDLE_VALUE) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006baaa0
extern "C" i32 NuPSFileOpen(char *path, i32 mode) {
    DWORD access = 0;
    DWORD disposition = 0;
    i32 fh;
    switch (mode) {
        case 0:
            access = GENERIC_READ;
            disposition = OPEN_EXISTING;
            break;
        case 1:
            access = GENERIC_WRITE;
            disposition = CREATE_ALWAYS;
            break;
        case 2:
            access = GENERIC_WRITE;
            disposition = OPEN_ALWAYS;
            break;
    }
    if (g_nuPSFileCritSec == -1) {
        g_nuPSFileCritSec = NuThreadCreateCriticalSection();
    }
    NuThreadCriticalSectionBegin(g_nuPSFileCritSec);
    fh = NuPSFileFreeSlot();
    g_nuPSFileHandles[fh] = CreateFileA(path, access, FILE_SHARE_READ, NULL, disposition, 0, NULL);
    NuThreadCriticalSectionEnd(g_nuPSFileCritSec);
    if (g_nuPSFileHandles[fh] == INVALID_HANDLE_VALUE) {
        return -1;
    }
    return fh;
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

// FUNCTION: LEGOINDY 0x006bab80
Unk_006bab80_s *Unk_006bab80_s::Get() {
    return this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gamelib/net/NetStats.cpp
// FUNCTION: LEGOINDY 0x006bab90
void NetStatCounters::Clear() {
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
}

// FUNCTION: LEGOINDY 0x006babb0
void Unk_006babb0(...) {
}

// FUNCTION: LEGOINDY 0x006babc0
void Unk_006babc0(void) {
}
