// nu2api/nufile/pc/nufile_ps_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include <windows.h>
// GLOBAL: LEGOINDY 0x00b0581c
static int g_nuFileEarlyInit;
// GLOBAL: LEGOINDY 0x00b053c0
CRITICAL_SECTION g_nuFileCritSec;

// FUNCTION: LEGOINDY 0x006b9b90
void NuFileInitEarly(void) {
    if (!g_nuFileEarlyInit) {
        InitializeCriticalSection(&g_nuFileCritSec);
        g_nuFileEarlyInit = 1;
    }
}

int NuFileExistQuiet(char *name);

// FUNCTION: LEGOINDY 0x006b9bb0
int NuFileExists(char *name) {
    return NuFileExistQuiet(name);
}

// saga NUFILE_DEVICE
struct nudev_s {
    u8 pad00[0xc];
    i32 present;       // 0x0c
    u8 pad10[0x24];    // 0x10
    char name[16];     // 0x34
    u8 pad44[8];       // 0x44
    char root[32];     // 0x4c
    char desc[64];     // 0x6c
    char cur_dir[128]; // 0xac
};

char *NuStrStr(char *haystack, const char *needle);

int NuStrNICmp(const char *a, const char *b, int n);

void NuFileUpCase(nudev_s *device, char *filepath);

void NuFileReldirFix(nudev_s *device, char *path);

// FUNCTION: LEGOINDY 0x006b9bc0
i32 DEV_FormatName(nudev_s *device, char *formatted_name, char *path, i32 buf_size) {
    char buf[512];
    i32 device_name_len;
    char *subpath;

    device_name_len = NuStrLen(device->name);
    if (NuStrStr(path, ":")) {
        NuStrCpy(buf, path);
    } else if (NuStrNICmp(path, device->name, device_name_len) == 0) {
        subpath = &path[NuStrLen(device->name)];
        if (*subpath == '\\' || *subpath == '/') {
            NuStrCpy(buf, path);
        } else {
            NuStrCpy(buf, device->root);
            NuStrCat(buf, device->cur_dir);
            NuStrCat(buf, subpath);
        }
    } else {
        NuStrCpy(buf, device->root);
        NuStrCat(buf, device->cur_dir);
        NuStrCat(buf, path);
    }
    NuFileUpCase(device, buf + NuStrLen(device->root));
    NuFileReldirFix(device, buf);
    if (NuStrLen(buf) < buf_size) {
        NuStrCpy(formatted_name, buf);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006b9d10
i32 DEVCDDVDROM_Interrogate(nudev_s *dev) {
    dev->present = 1;
    return 1;
}

// FUNCTION: LEGOINDY 0x006b9d20
i32 DEVHOST_Interrogate(nudev_s *dev) {
    dev->present = 1;
    return 1;
}

// FUNCTION: LEGOINDY 0x006b9d30
i32 DEVMEMORYCARD_Interrogate(nudev_s *dev) {
    dev->present = 1;
    return 1;
}

// FUNCTION: LEGOINDY 0x006b9d40
void NuFileSetBadGameDisc(void) {
}

// FUNCTION: LEGOINDY 0x006b9d50
i32 NuFileCheckBadGameDiscStatus(void) {
    return 0;
}

// GLOBAL: LEGOINDY 0x00970bd0
extern HANDLE g_nuPSFileHandles[64];

// FUNCTION: LEGOINDY 0x006b9d60
i32 getpointer(void) {
    i32 i;
    for (i = 0; i < 64; i++) {
        if (g_nuPSFileHandles[i] == INVALID_HANDLE_VALUE) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006b9d80
i32 NuPSFileClose(i32 fh) {
    BOOL ok = CloseHandle(g_nuPSFileHandles[fh]);
    g_nuPSFileHandles[fh] = INVALID_HANDLE_VALUE;
    return ok == FALSE;
}

// FUNCTION: LEGOINDY 0x006b9db0
i32 NuPSFileRead(i32 fh, void *buf, i32 size) {
    DWORD read = 0;
    ReadFile(g_nuPSFileHandles[fh], buf, size, &read, NULL);
    return read;
}

// FUNCTION: LEGOINDY 0x006b9df0
i32 NuPSFileWrite(i32 fh, void *buf, i32 size) {
    DWORD written = 0;
    if (WriteFile(g_nuPSFileHandles[fh], buf, size, &written, NULL)) {
        return written;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006b9e30
__int64 NuPSFileLSeek(i32 fh, __int64 offset, i32 whence) {
    LARGE_INTEGER dist;
    LARGE_INTEGER pos;
    DWORD method;

    switch (whence) {
        case 0:
            method = FILE_BEGIN;
            break;
        case 1:
            method = FILE_CURRENT;
            break;
        default:
            method = FILE_END;
            break;
    }
    pos.QuadPart = 0;
    dist.QuadPart = offset;
    if (SetFilePointerEx(g_nuPSFileHandles[fh], dist, &pos, method)) {
        return pos.QuadPart;
    }
    return -1;
}

// Mac order after NuPSFileLSeek: NuPSFileInitDevices, NuFileSetAppDirectory,
// NuFileGetAppDirectory, NuFileRename.

// FUNCTION: LEGOINDY 0x006b9ea0
void NuPSFileInitDevices(i32 unused0, i32 unused1, i32 unused2) {
}

// GLOBAL: LEGOINDY 0x00b03a20
static char g_nuFileAppDirectory[256];

extern "C" char *strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

// FUNCTION: LEGOINDY 0x006b9eb0
void NuFileSetAppDirectory(char *dir) {
    strcpy(g_nuFileAppDirectory, dir);
}

// FUNCTION: LEGOINDY 0x006b9ed0
void NuFileGetAppDirectory(char *dir) {
    strcpy(dir, g_nuFileAppDirectory);
}

// Expands a file name through the device layer (dst, src, size).
i32 NuFileFormatName(char *dst, char *src, i32 size);

// FUNCTION: LEGOINDY 0x006b9ef0
void NuFileRename(char *to, char *from) {
    char new_name[256];
    char old_name[256];

    NuFileFormatName(old_name, from, 0x100);
    NuFileFormatName(new_name, to, 0x100);
    DeleteFileA(new_name);
    MoveFileA(old_name, new_name);
}
