// nu2api/nucore/unk_006a9af0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nufile/nupsfile.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct NuPad {
    unsigned char connected;
    unsigned char pad0[3];
    int i4;
    unsigned char pad1[0x10 - 8];
    int i10;
    int i14;
    unsigned char pad2[0x1c - 0x18];
    int i1c;
    unsigned char pad3[0x84 - 0x20];
};

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnkaedab0 {
    int pad;
    int value; // port
    int valid; // is_active
};

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

// FUNCTION: LEGOINDY 0x006a9b10
void Unk_006a9b10(void) {
}

struct FILEBUFINFO_6a9fa0;

typedef struct fileinfo_s_6a9fa0 {
    int handle;                     // 0x00
    __int64 pos;                    // 0x08, read position
    __int64 file_pos;               // 0x10
    __int64 file_len;               // 0x18
    __int64 buf_start;              // 0x20
    int buf_len;                    // 0x28
    int use_buf;                    // 0x2c
    int unused;                     // 0x30
    int i34;                        // 0x34
    int mode;                       // 0x38
    struct FILEBUFINFO_6a9fa0 *buf; // 0x3c
} FILEINFO_6a9fa0;

struct FILEBUFINFO_6a9fa0 {
    FILEINFO_6a9fa0 *file_info_6a9fa0;
    int time;
    char data[0x400];
};

// GLOBAL: LEGOINDY 0x00af40e0
static FILEBUFINFO_6a9fa0 file_buff[4];

// GLOBAL: LEGOINDY 0x00b037d4
static int file_time_count;

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006a9fa0
static void AquireFileBuffer(FILEINFO_6a9fa0 *info) {
    int i;
    int buf_idx;
    int time;
    FILEBUFINFO_6a9fa0 *buf;

    buf_idx = 0;
    time = file_time_count;
    for (i = 0; i < 4; i++) {
        if (file_buff[i].time < time) {
            time = file_buff[i].time;
            buf_idx = i;
        }
    }
    buf = &file_buff[buf_idx];
    if (buf->file_info_6a9fa0 != 0) {
        buf->file_info_6a9fa0->buf = 0;
    }
    buf->file_info_6a9fa0 = info;
    buf->time = file_time_count++;
    info->buf = buf;
    if (info->buf_len != 0) {
        NuPSFileLSeek(info->handle, -info->buf_len, 1);
        NuPSFileRead(info->handle, buf->data, info->buf_len);
    }
}

void Unk_InlineUser_006a9fa0(FILEINFO_6a9fa0 *info) {
    AquireFileBuffer(info);
}

// FUNCTION: LEGOINDY 0x006aa0c0
void Unk_006aa0c0(void) {
}

// FUNCTION: LEGOINDY 0x006aa9e0
void Unk_006aa9e0(void) {
}

struct NuPadUnk006ae2e0 {
    unsigned char b0;
    unsigned char pad[3];
    int i4;
    int i8;
    int ic;

    NuPadUnk006ae2e0 *Clear();
    NuPadUnk006ae2e0(int start, int length);
    NuPadUnk006ae2e0(int *pool, int size);
    NuPadUnk006ae2e0(int size);
    ~NuPadUnk006ae2e0();
    void setExternalMemoryPool(void *pool, unsigned long size);
    void SetPool(int *pool, int size);
};

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

struct NuPadUnk006b4360 {
    int a;
    int b;
};

typedef unsigned short NUWCHAR;

typedef struct nustring_s {
    char *id;
    NUWCHAR *str_utf16;
} NUSTRING;

typedef struct nustringbank_s {
    NUSTRING *strings;
    int string_count;
    int max_strings;
} NUSTRINGBANK;

// Not paired with a LIJ1 address: the functions here need it.
static char *NuStrRChr(char *s, char c) {
    char *p = s;
    while (*p) {
        p++;
    }
    while (p >= s) {
        if (*p == c) {
            return p;
        }
        p--;
    }
    return 0;
}

#pragma auto_inline(off)
#pragma auto_inline(on)

// Not paired with a LIJ1 address: the functions here need it.
static char *NuStrStr(char *haystack, const char *needle) {
    while (*haystack) {
        char *h = haystack;
        const char *n = needle;
        while (*n && *h && *h == *n) {
            h++;
            n++;
        }
        if (!*n) {
            return haystack;
        }
        haystack++;
    }
    return 0;
}
// --- probably nufile: handle tables by id range -----------------------------

// ids 1..0x3ff: saga's FILEINFO (file_info[id - 1])
struct FILEBUFINFO;

typedef struct fileinfo_s {
    int handle;              // 0x00
    __int64 pos;             // 0x08, read position
    __int64 file_pos;        // 0x10
    __int64 file_len;        // 0x18
    __int64 buf_start;       // 0x20
    int buf_len;             // 0x28
    int use_buf;             // 0x2c
    int unused;              // 0x30
    int i34;                 // 0x34
    int mode;                // 0x38
    struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
    static FILEINFO *file_info;
    int time;
    char data[0x400];
};

// ids 0x400..0x7ff
struct NuFileUnkafaff0 {
    int start;
    int end;
    int i8;
    int ic;
    int i10;
};

// ids 0x800..0xfff
struct NuFileUnkae4ed0 {
    int *p0;
    int i4;
    __int64 i8;
    __int64 i10;
    int i18;
    int i1c;
    int i20;
    volatile int i24; // is_used
    int i28;
    unsigned char pad[0x30 - 0x2c];
};

// ids 0x2000..
struct NuFileUnklb1x_0b0_0878 {
    int i0;
    int i4;
    int i8;
    int ic;
};

extern FILEINFO file_info[0x21];
// GLOBAL: LEGOINDY 0x00afaff0
extern NuFileUnkafaff0 g_nuFileUnkafaff0[20];
// GLOBAL: LEGOINDY 0x00ae4ed0
extern NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];

int Unklb1x006d2fe0(int file, int offset, int whence);

struct NUFILEDEVICE {
    int id;      // 0x0
    int unit_id; // 0x4
    unsigned char pad8[0x10 - 0x8];
    char separator; // 0x10
    unsigned char pad11[0x34 - 0x11];
    char name[16];      // 0x34
    int match_len;      // 0x44
    int name_len;       // 0x48
    char root[0x20];    // 0x4c
    char desc[0x40];    // 0x6c
    char app_dir[0x80]; // 0xac (saga cur_dir)
    char sys_dir[0x80]; // 0x12c
    char dll_dir[0x80]; // 0x1ac
    int (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          int size);             // 0x22c
    int (*interrogate_fn)(NUFILEDEVICE *device); // 0x230
};

// GLOBAL: LEGOINDY 0x00970768
extern NUFILEDEVICE *g_unk00970768;
// GLOBAL: LEGOINDY 0x00af7450
extern NUFILEDEVICE devices[];
// GLOBAL: LEGOINDY 0x00af40d8
extern int numdevices;

int NuStrNICmp(const char *a, const char *b, int n);

// Not paired with a LIJ1 address: the functions here need it.
static NUFILEDEVICE *NuFileGetDeviceFromPath(char *path) {
    NUFILEDEVICE *device;
    int i;
    int device_idx;

    device = NULL;
    for (i = 0; i < 8; i++) {
        if (path[i] == ':') {
            break;
        }
    }
    if (i < 8) {
        for (device_idx = 0; device_idx < numdevices; device_idx++) {
            if (NuStrNICmp(path, devices[device_idx].name, devices[device_idx].match_len) == 0) {
                device = &devices[device_idx];
                break;
            }
        }
    }
    return device;
}

// GLOBAL: LEGOINDY 0x00af5108
extern NUFILEDEVICE enum_devices[];
// GLOBAL: LEGOINDY 0x00b0179c
int enum_numdevices;
// GLOBAL: LEGOINDY 0x00b037ec
extern int nufile_lasterror_6a9af0;

// FUNCTION: LEGOINDY 0x006a9d00
extern "C" int NuFileGetLastError(void) {
    return nufile_lasterror_6a9af0;
}

// FUNCTION: LEGOINDY 0x006a9d10
NUFILEDEVICE *NuFileFindDevice(int id, int unit) {
    if (id == -3) {
        return g_unk00970768;
    }
    if (id == 1 || id == 3) {
        id = 2;
    }
    for (int index = 0; index < numdevices; ++index) {
        if (devices[index].id == id && (unit < 0 || unit == devices[index].unit_id)) {
            return &devices[index];
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x006a9d80
int NuFileEnumerateDevices(NUFILEDEVICE **result) {
    int count = 0;
    for (int index = 0; index < numdevices; ++index) {
        if ((devices[index].interrogate_fn(&devices[index]) & 2) != 0) {
            continue;
        }
        enum_devices[count] = devices[index];
        ++count;
    }
    *result = enum_devices;
    enum_numdevices = count;
    return count;
}

// FUNCTION: LEGOINDY 0x006a9e00
int NuFileGetDevices(NUFILEDEVICE **result) {
    if (result != NULL) {
        *result = enum_devices;
    }
    return enum_numdevices;
}

// FUNCTION: LEGOINDY 0x006a9e20
int NuFileRefreshDevices(NUFILEDEVICE **result) {
    for (int index = 0; index < numdevices; ++index) {
        if (devices[index].id == 1) {
            devices[index].id = -1;
        }
    }
    if (result != NULL) {
        *result = devices;
    }
    return numdevices;
}

// FUNCTION: LEGOINDY 0x006a9e60
void DebugHandler(void) {
    printf("Waiting for restart...\n");
}

// FUNCTION: LEGOINDY 0x006a9e70
int NuFileGetMediaMode(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006a9e80
NUFILEDEVICE *NuFileGetCurrentDevice(void) {
    return g_unk00970768;
}

// FUNCTION: LEGOINDY 0x006a9e90
void NuFileSetCurrentDevice(NUFILEDEVICE *device) {
    g_unk00970768 = device;
}

// FUNCTION: LEGOINDY 0x006a9ea0
int NuFileGetCurrentPath(char *dest) {
    return g_unk00970768->format_name_fn(g_unk00970768, dest, "", 0x7fff);
}

// FUNCTION: LEGOINDY 0x006a9ed0
int NuFileGetCurrentSysPath(char *dest) {
    return g_unk00970768->format_name_fn(g_unk00970768, dest, "", 0x7fff);
}

// FUNCTION: LEGOINDY 0x006a9f00
int NuFileFormatName(char *dest, char *name, int capacity) {
    return g_unk00970768->format_name_fn(g_unk00970768, dest, name, capacity);
}

// FUNCTION: LEGOINDY 0x006a9f30
int NuMemFileOpenSize(int file) {
    file -= 0x400;
    return g_nuFileUnkafaff0[file].end - g_nuFileUnkafaff0[file].start;
}

// FUNCTION: LEGOINDY 0x006a9f50
int NuMcFileOpenSize(int file) {
    return 0;
}

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

int NuFileWrite(int file, void *data, int size);

// Same range tests as NuToUpper above (ASCII plus the Latin-1 letters).
#define NU_IS_LOWER(c) ((unsigned char)((c) - 'a') <= 'z' - 'a' || (unsigned char)(c) >= 0xe0)
#define NU_IS_UPPER(c) ((unsigned char)((c) - 'A') <= 'Z' - 'A' || (unsigned char)((c) + 0x40) <= 0x1f)

// File extension table (saga nu2api/nufile/nufile.cpp, PC order).
typedef struct fileextinfo_s {
    char extension[13];
    char type;
    char platform;
    char len;
} FILEEXTINFO;

// GLOBAL: LEGOINDY 0x00aedad0
static FILEEXTINFO extensions[0x60];

// FUNCTION: LEGOINDY 0x006aaa10
int NuFileExtGetExt(char *dst, int dst_size, int type) {
    FILEEXTINFO *info;
    char *src;
    int i;

    for (info = extensions; info != 0; info++) {
        if (info->platform == 4 && info->type == type) {
            if (dst_size < info->len) {
                return 0;
            }
            src = info->extension + info->len;
            for (i = 0; i < info->len; i++) {
                dst[i] = *--src;
            }
            dst[i] = 0;
            return 1;
        }
    }
    return 0;
}

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

// Not paired with a LIJ1 address: the functions here need it.
inline __int64 NuFileSeek(int file, __int64 offset, int whence) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return Unklb1x006d2fe0(file, (int)offset, whence);
    }
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeek(file, (int)offset, whence);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        switch (whence) {
            default:
                info->pos = offset;
                break;
            case 1:
                info->pos += offset;
                break;
            case 2:
                info->pos = info->file_len - offset;
                break;
        }
    } else {
        return NuPSFileLSeek(file, offset, whence);
    }
    return info->pos;
}

struct NUDATOPENFILEINFO {
    int dat_file; // 0x0
    int info_idx; // 0x4
    __int64 pos;  // 0x8
};

// FUNCTION: LEGOINDY 0x006aa790
__int64 NuDatFileSeek(int file, __int64 offset, int whence) {
    NuFileUnkae4ed0 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &g_nuFileUnkae4ed0[file];
    open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    switch (whence) {
        default:
            offset_in_dat = offset + info->i8;
            break;
        case 1:
            offset_in_dat = offset + info->i10;
            break;
        case 2:
            offset_in_dat = info->i8 + info->i18 - offset;
            break;
    }
    info->i10 = NuFileSeek(open_info->dat_file, offset_in_dat, 0);
    open_info->pos = info->i10;
    return info->i10;
}

// GLOBAL: LEGOINDY 0x00ad8590
extern int file_criticalsection;
// GLOBAL: LEGOINDY 0x00b017a0
static volatile NuFileUnkae4ed0 *unpack_file_info;
// GLOBAL: LEGOINDY 0x00afb180
static volatile NUDATOPENFILEINFO *unpack_file_odi;
// GLOBAL: LEGOINDY 0x00ad8588
static volatile __int64 unpack_file_pos;
// GLOBAL: LEGOINDY 0x00aee0d0
static int decode_buffer_left;

// FUNCTION: LEGOINDY 0x006a9af0
void NuDatFileDecodeInit(void) {
    unpack_file_info = 0;
    unpack_file_odi = 0;
    unpack_file_pos = -1;
}

// FUNCTION: LEGOINDY 0x006a9b20
static void NuDatFileDecodeNewFile(NuFileUnkae4ed0 *file, NUDATOPENFILEINFO *open_file) {
    unpack_file_info = file;
    unpack_file_odi = open_file;
    unpack_file_pos = file->i8;
    decode_buffer_left = 0;
}

// FUNCTION: LEGOINDY 0x006aa040
int NuMemFileOpen(void *buf, int buf_size, int mode) {
    int i;

    if (buf_size > 0 && (mode == 0 || mode == 1)) {
        for (i = 0; i < 20; i++) {
            if (!g_nuFileUnkafaff0[i].i10) {
                g_nuFileUnkafaff0[i].start = (int)buf;
                g_nuFileUnkafaff0[i].end = (int)buf + buf_size - 1;
                g_nuFileUnkafaff0[i].i8 = g_nuFileUnkafaff0[i].start;
                g_nuFileUnkafaff0[i].ic = mode;
                g_nuFileUnkafaff0[i].i10 = 1;
                return i + 0x400;
            }
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006aa0d0
void *NuMemFileAddr(int file) {
    return (void *)g_nuFileUnkafaff0[file - 0x400].i8;
}

// FUNCTION: LEGOINDY 0x006aa0f0
int NuMemFileWrite(int file, void *data, int size) {
    file -= 0x400;
    size = g_nuFileUnkafaff0[file].end - g_nuFileUnkafaff0[file].i8 + 1 < size
               ? g_nuFileUnkafaff0[file].end - g_nuFileUnkafaff0[file].i8 + 1
               : size;
    if (size != 0) {
        memcpy((void *)g_nuFileUnkafaff0[file].i8, data, size);
        g_nuFileUnkafaff0[file].i8 += size;
    }
    return size;
}

// FUNCTION: LEGOINDY 0x006aa140
int NuFileWrite(int file, void *data, int size) {
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileWrite(file, data, size);
    }
    file -= 1;
    return NuPSFileWrite(file, data, size);
}

// FUNCTION: LEGOINDY 0x006aa400
int NuFileWriteString(int file, char *str) {
    return NuFileWrite(file, str, strlen(str));
}

// FUNCTION: LEGOINDY 0x006aa450
int NuFileWriteStringV(int file, const char *format, ...) {
    int length;
    va_list args;
    char text[1024];

    va_start(args, format);
    vsprintf(text, format, args);
    va_end(args);
    length = strlen(text);
    return NuFileWrite(file, text, length);
}

// Copies the directory part of path (up to the last '\\' or '/', inclusive)
// into dest; returns its length.
// FUNCTION: LEGOINDY 0x006aa520
int NuFileExtractPath(char *dest, char *path) {
    char *p;
    char *q;
    int len;

    p = strrchr(path, '\\');
    q = strrchr(path, '/');
    if (q > p) {
        p = q;
    }
    if (p != NULL) {
        p++;
    } else {
        p = path;
    }
    len = p - path;
    strncpy(dest, path, len);
    dest[len] = '\0';
    return len;
}

// Copies the file name of path without its extension into dest; returns its
// length.
// FUNCTION: LEGOINDY 0x006aa570
int NuFileExtractFile(char *dest, char *path) {
    char *start;
    char *q;
    char *end;
    int len;

    start = strrchr(path, '\\');
    q = strrchr(path, '/');
    if (q > start) {
        start = q;
    }
    if (start != NULL) {
        start++;
    } else {
        start = path;
    }
    end = strrchr(path, '.');
    if (end == NULL) {
        end = path + strlen(path);
    }
    len = end - start;
    strncpy(dest, start, len);
    dest[len] = '\0';
    return len;
}

// FUNCTION: LEGOINDY 0x006aa760
__int64 NuDatFilePos(int file) {
    NuFileUnkae4ed0 *info;

    file -= 0x800;
    info = g_nuFileUnkae4ed0 + file;
    return info->i10 - info->i8;
}

// FUNCTION: LEGOINDY 0x006aa850
void NuDatFileClose(int file) {
    NuFileUnkae4ed0 *info;

    file -= 0x800;
    info = g_nuFileUnkae4ed0 + file;
    if (info->i20 >= 0) {
        info->p0[info->i20 * 4 + 0xd] = -1;
    }
    info->i24 = 0;
}

// FUNCTION: LEGOINDY 0x006aa9b0
int NuDatFileOpenSize(int file) {
    NuFileUnkae4ed0 *info;

    file -= 0x800;
    info = &g_nuFileUnkae4ed0[file];
    if (info->i28 != 0) {
        return info->i1c;
    }
    return info->i18;
}

struct NuFileAddress {
    void *address;
    __int64 position;
};

int NuFileWrite(int file, void *data, int size);

struct nufile_info_s {
    unsigned char pad0[0x10];
    char second; // 0x10
    char minute; // 0x11
    char hour;   // 0x12
    char day;    // 0x13
    char month;  // 0x14
    char pad15;
    short year; // 0x16
};

// FUNCTION: LEGOINDY 0x006aa6d0
int NuFileIsNewer(nufile_info_s *first, nufile_info_s *second) {
    if (second->year > first->year) {
        return 1;
    }
    if (second->year < first->year) {
        return 0;
    }
    if (second->month > first->month) {
        return 1;
    }
    if (second->month < first->month) {
        return 0;
    }
    if (second->day > first->day) {
        return 1;
    }
    if (second->day < first->day) {
        return 0;
    }
    if (second->hour > first->hour) {
        return 1;
    }
    if (second->hour < first->hour) {
        return 0;
    }
    if (second->minute > first->minute) {
        return 1;
    }
    if (second->minute < first->minute) {
        return 0;
    }
    if (second->second > first->second) {
        return 1;
    }
    if (second->second < first->second) {
        return 0;
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00b037e8
int NuFile_SwapEndianOnWrite;

// FUNCTION: LEGOINDY 0x006a9ba0
int NuFileSwapEndianOnWrite(int enabled) {
    int previous = NuFile_SwapEndianOnWrite;
    NuFile_SwapEndianOnWrite = enabled;
    return previous;
}

// FUNCTION: LEGOINDY 0x006a9bb0
int NuFileGetEndianSwap(void) {
    return NuFile_SwapEndianOnWrite;
}

// FUNCTION: LEGOINDY 0x006a9b50
static void NuFileEndianSwap16(void *value) {
    unsigned char *value_ptr;
    unsigned short swapped;
    unsigned char *swap_ptr;

    value_ptr = (unsigned char *)value;
    swap_ptr = (unsigned char *)&swapped;
    swap_ptr[0] = value_ptr[1];
    swap_ptr[1] = value_ptr[0];
    *((unsigned short *)value) = swapped;
}

// FUNCTION: LEGOINDY 0x006a9b70
static void NuFileEndianSwap32(void *value) {
    unsigned char *value_ptr;
    unsigned int swapped;
    unsigned char *swap_ptr;

    value_ptr = (unsigned char *)value;
    swap_ptr = (unsigned char *)&swapped;
    swap_ptr[0] = value_ptr[3];
    swap_ptr[1] = value_ptr[2];
    swap_ptr[2] = value_ptr[1];
    swap_ptr[3] = value_ptr[0];
    *((unsigned int *)value) = swapped;
}

// FUNCTION: LEGOINDY 0x006aa170
int NuFileWriteFloat(int file, float value) {
    float tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap32(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(tmp));
}

// FUNCTION: LEGOINDY 0x006aa1e0
int NuFileWriteInt(int file, int value) {
    int tmp;

    tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap32(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(int));
}

// FUNCTION: LEGOINDY 0x006aa250
unsigned int NuFileWriteUnsignedInt(int file, unsigned int value) {
    unsigned int tmp;

    tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap32(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(unsigned int));
}

// FUNCTION: LEGOINDY 0x006aa2c0
int NuFileWriteShort(int file, short value) {
    short tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap16(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(tmp));
}

// FUNCTION: LEGOINDY 0x006aa320
int NuFileWriteUnsignedShort(int file, unsigned short value) {
    unsigned short tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap16(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(tmp));
}

// FUNCTION: LEGOINDY 0x006aa380
int NuFileWriteChar(int file, char value) {
    return NuFileWrite(file, &value, sizeof(value));
}

// FUNCTION: LEGOINDY 0x006aa3c0
int NuFileWriteUnsignedChar(int file, unsigned char value) {
    return NuFileWrite(file, &value, sizeof(value));
}

// GLOBAL: LEGOINDY 0x00ae5290
static int old_line_pos;

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)
#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)

// --- nufilepak (saga nufilepak.cpp) -----------------------------------------

typedef struct nufilepakhdr_s_6aaac0 {
    u32 type;
    u32 item_count;
    u32 file_size;
    u32 checksum;
    u32 flags;
    u32 decrypted_checksum;
} NUFILEPAKHDR_6aaac0;

// from lb1 nu2api/nucore/nupad_gen.cpp

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006aaa90
static u32 CalcChecksum(void *data, i32 len) {
    unsigned char *bytes;
    u32 sum;

    sum = 0x12345678;
    bytes = (unsigned char *)data;
    while (len != 0) {
        len--;
        sum += *(bytes++);
    }
    return sum;
}

u32 Unk_InlineUser_006aaa90(void *data, i32 len) {
    return CalcChecksum(data, len);
}

// FUNCTION: LEGOINDY 0x006aaac0
static void DecryptData(NUFILEPAKHDR_6aaac0 *hdr, u32 data_len, unsigned char *key, i32 key_len) {
    unsigned char *bytes;
    i32 i;

    data_len -= sizeof(NUFILEPAKHDR_6aaac0);
    i = 0;
    bytes = (unsigned char *)(hdr + 1);
    while (data_len != 0) {
        data_len--;
        *bytes = *bytes - key[i++];
        if (i >= key_len) {
            i = 0;
        }
        bytes++;
    }
    hdr->flags &= ~1;
}

void Unk_InlineUser_006aaac0(NUFILEPAKHDR_6aaac0 *hdr, u32 data_len, unsigned char *key, i32 key_len) {
    DecryptData(hdr, data_len, key, key_len);
}

// FUNCTION: LEGOINDY 0x006aad00
void NuFParUnGetWord(NUFPAR *parser) {
    parser->line_pos = old_line_pos;
}
struct NUDATHDR;
// GLOBAL: LEGOINDY 0x00b037d0
static NUDATHDR *curr_dat;

int NuFileOpenDF_6a9af0(char *filepath, int mode, NUDATHDR *header, int quiet);

// FUNCTION: LEGOINDY 0x006aa9f0
extern "C" NUDATHDR *NuDatSet(NUDATHDR *header) {
    NUDATHDR *dat = curr_dat;
    curr_dat = header;
    return dat;
}

// FUNCTION: LEGOINDY 0x006aaa00
extern "C" NUDATHDR *NuDatGet(void) {
    return curr_dat;
}

struct NUDATFILEINFO {
    int i0;
    int i4;
    int len; // 0x8
    int ic;
};

struct NUDFNODE {
    short child_idx;   // 0x0
    short sibling_idx; // 0x2
    char *name;        // 0x4
};

struct NUDATHDR {
    int version;
    int file_count;
    NUDATFILEINFO *file_info;        // 0x8
    int tree_node_count;             // 0xc
    NUDFNODE *file_tree;             // 0x10
    int leaf_names_len;              // 0x14
    char *leaf_names;                // 0x18
    unsigned int *hash_idxs;         // 0x1c
    int hash_count;                  // 0x20
    int hashes_len;                  // 0x24
    char *hashes;                    // 0x28
    NUDATOPENFILEINFO open_files[8]; // 0x30
    short unknown;                   // 0xb0
    short mode;                      // 0xb2
    int unknown2;                    // 0xb4
    int unknown3;                    // 0xb8
    char *name;                      // 0xbc
};

extern int nufile_buffering_enabled;

// Not paired with a LIJ1 address: the functions here need it.
static bool NuFileIsTxt(char *path) {
    if (NuStrICmp(NuStrRChr(path, '.'), ".txt") == 0) {
        return true;
    }
    return false;
}

int NuFileSmallFileOpen(char *path);

static int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);

void Unk006a9510(...);

// FUNCTION: LEGOINDY 0x006a9f60
int NuFileStatus(int file) {
    int _unused = 0;

    if (file >= 0x400) {
        return 0;
    }
    if (file >= 0x800) {
        file -= 0x800;
        NuFileUnkae4ed0 *info = g_nuFileUnkae4ed0 + file;
        NUDATOPENFILEINFO *open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
        return NuFileStatus(open_info->dat_file);
    }
    file -= 1;
    return _unused;
}

// Not paired with a LIJ1 address: the functions here need it.
int NuFileOpenDF_6a9af0(char *filepath, int mode, NUDATHDR *header, int quiet) {
    char buf[256];
    __int64 len;
    NUFILEDEVICE *device;
    int file_index;
    int file_handle;

    if (NuFileIsTxt(filepath)) {
        file_handle = NuFileSmallFileOpen(filepath);
        if (file_handle != 0) {
            return file_handle;
        }
    }

    device = NuFileGetDeviceFromPath(filepath);
    if (device == NULL) {
        if (header != NULL && mode != 1 && mode != 2) {
            file_handle = NuDatFileOpen(header, filepath, mode);
            if (file_handle != 0) {
                return file_handle;
            }
        }
        device = g_unk00970768;
    }

    device->format_name_fn(device, buf, filepath, 0x100);

    if (device->id == 1) {
        return 0x1000;
    }

    file_index = NuPSFileOpen(buf, mode);
    if (file_index < 0) {
        return 0;
    }

    memset(&file_info[file_index], 0, sizeof(FILEINFO));
    file_info[file_index].handle = file_index;
    file_info[file_index].mode = mode;

    if (mode != 1) {
        if (file_index <= 16) {
            do {
                len = NuFileSeek(file_index + 1, 0, 2);
                if (len < 0 && !quiet) {
                    Unk006a9510();
                }
            } while (len < 0);
            file_info[file_index].file_len = len;
            if (mode == 3) {
                while (NuFileStatus(file_index + 1) != 0) {
                }
            }
            do {
                len = NuFileSeek(file_index + 1, 0, 0);
                if (len < 0 && !quiet) {
                    Unk006a9510();
                }
            } while (len < 0);
            if (mode == 3) {
                while (NuFileStatus(file_index + 1) != 0) {
                }
            }
        }
    } else {
        file_info[file_index].file_len = 0;
    }

    if (mode == 0) {
        file_info[file_index].use_buf = nufile_buffering_enabled;
    }
    file_info[file_index].unused = 0;
    return file_index + 1;
}

// FUNCTION: LEGOINDY 0x006aa820
static unsigned int NameToHash(char *name) {
    unsigned int hash = 0x811c9dc5;
    while (*name != '\0') {
        hash = (*name ^ hash) * 0x199933;
        name++;
    }
    return hash;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline int NuStrCmpInline(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
static int NuDatFileFindHash(NUDATHDR *header, char *name) {
    unsigned int hash = NameToHash(name);
    int i;

    for (i = 0; i < header->file_count; i++) {
        if (header->hash_idxs[i] == hash) {
            return i;
        }
    }
    if (header->hash_count != 0) {
        VARIPTR ptr;
        ptr.char_ptr = header->hashes;
        for (i = 0; i < header->hash_count; i++) {
            if (NuStrCmpInline(ptr.char_ptr, name) == 0) {
                ptr.addr += NuStrLen(ptr.char_ptr) + 1;
                if ((ptr.addr & 1) != 0) {
                    ptr.addr++;
                }
                return *ptr.i16_ptr;
            }
            ptr.addr += NuStrLen(ptr.char_ptr) + 3;
            if ((ptr.addr & 1) != 0) {
                ptr.addr++;
            }
        }
    }
    return -1;
}

// GLOBAL: LEGOINDY 0x00b037cc
int DontDoFileUpperCaseHack;

// FUNCTION: LEGOINDY 0x006a9bc0
void NuFileUpCase(NUFILEDEVICE *device, char *filepath) {
    char separator;

    if (device != NULL) {
        separator = device->separator;
    } else {
        separator = '\\';
    }

    if (DontDoFileUpperCaseHack) {
        for (; *filepath != '\0'; filepath++) {
            if (*filepath == '\\' || *filepath == '/') {
                *filepath = separator;
            }
        }
    } else {
        for (; *filepath != '\0'; filepath++) {
            switch (*filepath) {
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                case 'g':
                case 'h':
                case 'i':
                case 'j':
                case 'k':
                case 'l':
                case 'm':
                case 'n':
                case 'o':
                case 'p':
                case 'q':
                case 'r':
                case 's':
                case 't':
                case 'u':
                case 'v':
                case 'w':
                case 'x':
                case 'y':
                case 'z':
                    *filepath -= 0x20;
                    break;
                case '/':
                case '\\':
                    *filepath = separator;
                    break;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a9c90
void NuFileReldirFix(NUFILEDEVICE *device, char *path) {
    char *cursor;
    char *inner;

    cursor = inner = path;
    while (*cursor != '\0') {
        if (*cursor == device->separator && cursor[1] == '.' && cursor[2] == '.' && cursor[3] == device->separator) {
            inner = cursor;
            while (inner > path) {
                inner--;
                if (*inner == device->separator) {
                    cursor += 3;
                    break;
                }
                if (*inner == ':') {
                    inner++;
                    cursor += 4;
                    break;
                }
            }
        }
        *inner = *cursor;
        inner++;
        cursor++;
    }
    *inner = '\0';
}

// Not paired with a LIJ1 address: the functions here need it.
static int NuDatFileFindTree(NUDATHDR *header, char *name) {
    char buf[256];
    char *backslash;
    int node_idx;

    if (*name == '@') {
        name = name + 4;
    }
    NuStrCpy(buf, name);
    NuFileUpCase(0, buf);
    name = buf;
    if (header->file_tree == 0) {
        return NuDatFileFindHash(header, name);
    }
    node_idx = header->file_tree->child_idx;
    backslash = NuStrStr(name, "\\");
    if (backslash != 0) {
        *backslash = '\0';
    }
    do {
        if (NuStrICmp(header->file_tree[node_idx].name, name) == 0) {
            if (backslash == 0) {
                if (header->file_tree[node_idx].child_idx <= 0) {
                    return -header->file_tree[node_idx].child_idx;
                }
                return -1;
            }
            node_idx = header->file_tree[node_idx].child_idx;
            name = backslash + 1;
            backslash = NuStrStr(name, "\\");
            if (backslash != 0) {
                *backslash = '\0';
            }
        } else {
            node_idx = header->file_tree[node_idx].sibling_idx;
        }
    } while (node_idx != 0);
    return -1;
}

// GLOBAL: LEGOINDY 0x00b037e4
int datsys_offset;

// FUNCTION: LEGOINDY 0x006aa730
__int64 NuDatCalcPos(NUDATHDR *header, int index) {
    __int64 pos = index;

    if (header->version <= -2) {
        pos <<= 8;
    }
    pos += datsys_offset;
    return pos;
}

// FUNCTION: LEGOINDY 0x006aa880
int NuDatFileGetFreeInfo(void) {
    int found;
    int i;

    found = -1;
    NuThreadCriticalSectionBegin(file_criticalsection);
    for (i = 0; i < 20; i++) {
        if (!g_nuFileUnkae4ed0[i].i24) {
            g_nuFileUnkae4ed0[i].i24 = 1;
            found = i;
            break;
        }
    }
    NuThreadCriticalSectionEnd(file_criticalsection);
    return found;
}

// FUNCTION: LEGOINDY 0x006aa8f0
int NuDatFileGetFreeHandleIX(NUDATHDR *hdr, int info_idx) {
    int file_idx;
    int i;

    file_idx = -1;
    NuThreadCriticalSectionBegin(file_criticalsection);
    for (i = 0; i < 8; i++) {
        if (hdr->open_files[i].info_idx == -1) {
            hdr->open_files[i].info_idx = info_idx;
            file_idx = i;
            break;
        }
    }
    NuThreadCriticalSectionEnd(file_criticalsection);
    return file_idx;
}

// FUNCTION: LEGOINDY 0x006aa960
static int OpenDatFileBase(NUDATHDR *hdr, int file_idx) {
    NUDATOPENFILEINFO *open_file;

    open_file = hdr->open_files + file_idx;
    if (open_file->dat_file == 0) {
        open_file->dat_file = NuFileOpenDF_6a9af0(hdr->name, hdr->mode, NULL, 0);
        open_file->pos = 0;
    }
    return open_file->dat_file;
}

// Not paired with a LIJ1 address: the functions here need it.
static int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode) {
    int node_idx;
    int info_idx;
    int file_idx;
    NUDATOPENFILEINFO *open_info;
    __int64 seek_pos;

    if (mode == 0) {
        node_idx = NuDatFileFindTree(hdr, filepath);
        if (node_idx >= 0 && hdr->file_info[node_idx].i4 != 0) {
            info_idx = NuDatFileGetFreeInfo();
            if (info_idx != -1) {
                file_idx = NuDatFileGetFreeHandleIX(hdr, info_idx);
                if (file_idx != -1) {
                    open_info = &hdr->open_files[file_idx];
                    OpenDatFileBase(hdr, file_idx);

                    g_nuFileUnkae4ed0[info_idx].p0 = (int *)hdr;
                    g_nuFileUnkae4ed0[info_idx].i8 = NuDatCalcPos(hdr, hdr->file_info[node_idx].i0);
                    g_nuFileUnkae4ed0[info_idx].i10 = g_nuFileUnkae4ed0[info_idx].i8;

                    g_nuFileUnkae4ed0[info_idx].i18 = hdr->file_info[node_idx].i4;
                    g_nuFileUnkae4ed0[info_idx].i1c = hdr->file_info[node_idx].len;
                    g_nuFileUnkae4ed0[info_idx].i28 = hdr->file_info[node_idx].ic;
                    g_nuFileUnkae4ed0[info_idx].i20 = file_idx;

                    open_info->pos = g_nuFileUnkae4ed0[info_idx].i10;

                    do {
                        seek_pos = NuFileSeek(open_info->dat_file, g_nuFileUnkae4ed0[info_idx].i8, 0);
                        if (seek_pos < 0) {
                            Unk006a9510();
                        }
                    } while (seek_pos < 0);

                    Unk006a9510(filepath);

                    if (g_nuFileUnkae4ed0[info_idx].i28 == 2) {
                        NuDatFileDecodeNewFile(&g_nuFileUnkae4ed0[info_idx], open_info);
                    }

                    return info_idx + 0x800;
                }

                g_nuFileUnkae4ed0[info_idx].i24 = 0;
            } else {
                Unk006a9510();
            }
        } else {
            Unk006a9510(filepath);
        }
    }

    return 0;
}

__int64 NuFileSeek(int file, __int64 offset, int whence);

int NuFileWriteInt(int file, int value);

int NuFileWrite(int file, void *data, int size);

unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);

int NuFileWrite(int file, void *data, int size);

typedef struct _nugenericpad_s {
    unsigned char is_valid;
    int mapped_to_pad;
    unsigned char analog_left_x;
    unsigned char analog_left_y;
    unsigned char analog_right_x;
    unsigned char analog_right_y;
    unsigned char analog_l1;
    unsigned char analog_l2;
    unsigned char analog_r1;
    unsigned char analog_r2;
    unsigned int digital_buttons;
    unsigned int digital_buttons_pressed;
    unsigned int digital_buttons_released;
    unsigned int digital_buttons_prev;
    int analog_button_flags;
    int digital_left_x;
    int digital_left_y;
    int digital_right_x;
    int digital_right_y;
    int deadzone;
    float left_x_normal;
    float left_y_normal;
    float left_x_unknown;
    float left_y_unknown;
    float left_x_unknown2;
    float left_y_unknown2;
    float right_x_unknown2;
    float right_y_unknown2;
    float right_x_normal;
    float right_y_normal;
    float right_x_unknown;
    float right_y_unknown;
    float left_up_ramp;
    float left_down_ramp;
    float left_left_ramp;
    float left_right_ramp;
    unsigned char analog_left_pad_left;
    unsigned char analog_left_pad_right;
    unsigned char analog_left_pad_up;
    unsigned char analog_left_pad_down;
    unsigned char unknown_7c;
    unsigned char unknown_7d;
    unsigned char unknown_7e;
    unsigned char unknown_7f;
    unsigned char unknown_80;
    unsigned char unknown_81;
    unsigned char unknown_82;
    unsigned char unknown_83;
} NUGENERICPAD;

#define ANALOG_CENTER 0x80
#define NUPAD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define NUPAD_MAX(a, b) ((a) > (b) ? (a) : (b))

#define SCANNED ((NUGENERICPAD *)g_nuPads)

// --- nustring_c.cpp wide helpers (saga bodies; Mac order NuToUpperW,
// NuToLowerW, NuStrCatW, NuStrNCatW, NuStrCpyW, NuStrNCpyW, NuStrChrW,
// NuStrRChrW, NuStrLenW, NuStrStrW, NuStrCmpW) -------------------------------

typedef unsigned short NUWCHAR;

// Integer expression parser (saga nu2api/nucore/nurdpi.cpp).
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

// Float expression parser (saga nu2api/nucore/nurdpf.cpp).
typedef struct rdpfctxt_s {
    int cur_tok;
    float cur_val;
    char *buf;
    int pos;
    nurdpgetvarfn *get_var_fn;
} RDPFCTXT;

// One register of the 68000 routine this decoder was translated from, viewed at
// each operand size.
typedef union REG {
    i32 sl;
    u8 b;
    u16 h;
    u32 l;
    u8 *b_ptr;
    u16 *h_ptr;
    u32 *l_ptr;
} REG;

typedef struct rdpictxt_s {
    int cur_tok;
    int cur_val;
    char *buf;
    int pos;
    nurdpgetvarfn *get_var_fn;
} RDPICTXT;

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

// GLOBAL: LEGOINDY 0x00aee0d8
static NuFileReadBlock nufile_blkinfo[1024];
// GLOBAL: LEGOINDY 0x00970754
static int blkcnt = 1;

// FUNCTION: LEGOINDY 0x006aa510
int NuFileGetBlkSize(void) {
    return nufile_blkinfo[blkcnt - 1].size;
}

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

// --- nufilepak (saga nufilepak.cpp) -----------------------------------------

typedef struct nufilepakhdr_s {
    u32 type;
    u32 item_count;
    u32 file_size;
    u32 checksum;
    u32 flags;
    u32 decrypted_checksum;
} NUFILEPAKHDR;

typedef struct nufilepakitemattr_s {
    u32 required : 1;
    u32 removed : 1;
} NUFILEPAKITEMATTR;

typedef struct nufilepakitem_s {
    i32 name_offset;
    i32 data_offset;
    i32 size;
    i32 alignment;
    NUFILEPAKITEMATTR attr;
    void *pre_move_fn;
    void *post_move_fn;
} NUFILEPAKITEM;

// GLOBAL: LEGOINDY 0x00b037fc
static i32 fpk_err;

// FUNCTION: LEGOINDY 0x006aab00
i32 NuFilePakGetLastError(void) {
    return fpk_err;
}

// FUNCTION: LEGOINDY 0x006aace0
u32 NuFilePakGetSize(void *hdr_ptr) {
    fpk_err = 0;
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    return hdr->file_size;
}

// FUNCTION: LEGOINDY 0x006aabc0
void NuFilePakRelocate(void *hdr_ptr, void *dest) {
    fpk_err = 0;
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    NuMemCpy((unsigned char *)dest, (unsigned char *)hdr_ptr, hdr->file_size);
}

// FUNCTION: LEGOINDY 0x006aaa70
static NUFILEPAKITEM *GetItems(NUFILEPAKHDR *hdr) {
    switch (hdr->type) {
        case 0x12345678:
            return (NUFILEPAKITEM *)((char *)hdr + 0xc);
        default:
            return (NUFILEPAKITEM *)((char *)hdr + 0x14);
        case 0x1234567a:
            return (NUFILEPAKITEM *)(hdr + 1);
    }
}

// FUNCTION: LEGOINDY 0x006aab10
i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf) {
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    NUFILEPAKITEM *items;
    u32 i;

    if (hdr->item_count == 0) {
        return 0;
    }
    items = GetItems(hdr);
    fpk_err = 0;
    for (i = 0; i < hdr->item_count; i++) {
        if (!items[i].attr.removed) {
            if (items[i].attr.required) {
                if (items[i].alignment != 0) {
                    buf->addr = (buf->addr + items[i].alignment - 1) & ~(items[i].alignment - 1);
                }
                if (buf->addr != (u32)items[i].data_offset) {
                    NuMemCpy(buf->u8_ptr, (unsigned char *)hdr + items[i].data_offset, items[i].size);
                    items[i].data_offset = buf->addr - (u32)hdr;
                }
                buf->addr += items[i].size;
            } else {
                items[i].attr.removed = 1;
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x006aabf0
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr, i32 *size) {
    NUFILEPAKHDR *hdr;
    NUFILEPAKITEM *item;

    fpk_err = 0;
    hdr = (NUFILEPAKHDR *)hdr_ptr;
    item_handle -= 1;
    if (item_handle >= 0 && item_handle < hdr->item_count) {
        item = GetItems(hdr);
        item = &item[item_handle];
        if (!item->attr.removed) {
            if (addr != NULL) {
                *addr = (void *)((char *)hdr_ptr + item->data_offset);
            }
            if (size != NULL) {
                *size = item->size;
            }
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006aac70
i32 NuFilePakSetItemRequired(void *hdr_ptr, i32 item_handle, i32 required) {
    fpk_err = 0;
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    --item_handle;
    if (item_handle >= 0 && item_handle < hdr->item_count) {
        NUFILEPAKITEM *items = GetItems(hdr);
        items = &items[item_handle];
        if (!items->attr.removed) {
            items->attr.required = required;
        }
        return 1;
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00b037ec
int nufile_lasterror_6a9af0;

struct NUPPHEADER {
    unsigned int magic;
    unsigned int unpacked_size;
    unsigned int packed_size;
};

#define NUPP_SWAP32(value) (((value) >> 24) | (((value) & 0x00ff0000) >> 8) | (((value) & 0x0000ff00) << 8) | ((value) << 24))

int NuFileStatus(int file);

// --- nuqt (saga nu2api/nucore/nuqt.cpp) -------------------------------------

struct nuqtdim_s {
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
};

struct nuqtentry_s {
    i16 count;
    i16 child;

    union {
        struct {
            u8 *data;
            u32 field_08;
        };

        u16 children[4];
    };
};

struct nuqthdr_s {
    union {
        u32 field_00[5];
        f32 bounds_values[5];
    };

    nuqtentry_s *entries;
    i32 entry_count;
    i32 entry_capacity;
    u8 *data;
    i32 data_used;
    i32 data_capacity;
    i32 element_size;
    i32 field_30;
    i32 field_34;
};
