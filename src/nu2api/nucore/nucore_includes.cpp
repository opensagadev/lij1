// nu2api/nucore/nucore_includes.cpp: ported from lb1.

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nufile/nupsfile.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "lb1/nu2api/nucore/nufile.h"

extern const i32 g_unk0083d1d0 = 100;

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

void Unk_006a9b10(void) {
}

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
    FILEINFO *file_info;
    int time;
    char data[0x400];
};

static FILEBUFINFO file_buff[4];

static int file_time_count;

// from lb1 nu2api/nucore/nupad_gen.cpp
static void AquireFileBuffer(FILEINFO *info) {
    int i;
    int buf_idx;
    int time;
    FILEBUFINFO *buf;

    buf_idx = 0;
    time = file_time_count;
    for (i = 0; i < 4; i++) {
        if (file_buff[i].time < time) {
            time = file_buff[i].time;
            buf_idx = i;
        }
    }
    buf = &file_buff[buf_idx];
    if (buf->file_info != 0) {
        buf->file_info->buf = 0;
    }
    buf->file_info = info;
    buf->time = file_time_count++;
    info->buf = buf;
    if (info->buf_len != 0) {
        NuPSFileLSeek(info->handle, -info->buf_len, 1);
        NuPSFileRead(info->handle, buf->data, info->buf_len);
    }
}

void Unk_006aa0c0(void) {
}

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
    // NOLINTNEXTLINE(google-runtime-int)
    void setExternalMemoryPool(void *pool, unsigned long size);
    void SetPool(int *pool, int size);
};

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

struct NuPadUnk006b4360 {
    int a;
    int b;
};

typedef struct nustring_s {
    char *id;
    NUWCHAR *str_utf16;
} NUSTRING;

typedef struct nustringbank_s {
    NUSTRING *strings;
    int string_count;
    int max_strings;
} NUSTRINGBANK;

char *NuStrRChr(char *s, char c) {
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

char *NuStrStr(char *haystack, const char *needle) {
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
extern NuFileUnkafaff0 memfiles[20];
extern NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];

int Unklb1x006d2fe0(int file, int offset, int whence);

struct NUFILEDEVICE {
    int id;         // 0x00
    int unit_id;    // 0x04
    int f8;         // 0x08
    int fc;         // 0x0c
    char separator; // 0x10
    u8 pad11[0x14 - 0x11];
    int f14; // 0x14
    int f18; // 0x18
    int f1c; // 0x1c
    int f20; // 0x20
    u8 pad24[0x34 - 0x24];
    char name[16];      // 0x34
    int match_len;      // 0x44
    int name_len;       // 0x48
    char root[0x20];    // 0x4c
    char desc[0x40];    // 0x6c
    char app_dir[0x80]; // 0xac
    char sys_dir[0x80]; // 0x12c
    char dll_dir[0x80]; // 0x1ac
    int (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          int size);             // 0x22c
    int (*interrogate_fn)(NUFILEDEVICE *device); // 0x230
};

extern NUFILEDEVICE *g_unk00970768;
extern NUFILEDEVICE devices[];
extern int numdevices;

extern "C" int NuStrNICmp(const char *a, const char *b, int n);

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path) {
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

extern NUFILEDEVICE enum_devices[];
int enum_numdevices;
extern int nufile_lasterror;

extern "C" int NuFileGetLastError(void) {
    return nufile_lasterror;
}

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

int NuFileGetDevices(NUFILEDEVICE **result) {
    if (result != NULL) {
        *result = enum_devices;
    }
    return enum_numdevices;
}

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

void DebugHandler(void) {
    printf("Waiting for restart...\n");
}

int NuFileGetMediaMode(void) {
    return 0;
}

NUFILEDEVICE *NuFileGetCurrentDevice(void) {
    return g_unk00970768;
}

void NuFileSetCurrentDevice(NUFILEDEVICE *device) {
    g_unk00970768 = device;
}

int NuFileGetCurrentPath(char *dest) {
    return g_unk00970768->format_name_fn(g_unk00970768, dest, "", 0x7fff);
}

int NuFileGetCurrentSysPath(char *dest) {
    return g_unk00970768->format_name_fn(g_unk00970768, dest, "", 0x7fff);
}

int NuFileFormatName(char *dest, char *name, int capacity) {
    return g_unk00970768->format_name_fn(g_unk00970768, dest, name, capacity);
}

int NuMemFileOpenSize(int file) {
    file -= 0x400;
    return memfiles[file].end - memfiles[file].start;
}

int NuMcFileOpenSize(int file) {
    return 0;
}

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

extern "C" int NuFileWrite(int file, void *data, int size);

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

static FILEEXTINFO extensions[0x60];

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

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

inline __int64 NuMemFileSeek(int file, __int64 offset, int whence);

__int64 NuMemFileSeek(int file, __int64 offset, int whence) {
    if (file >= 0x800) {
        return NuDatFileSeek(file, offset, whence);
    }
    file -= 0x400;
    switch (whence) {
        default:
            memfiles[file].i8 = memfiles[file].start + (int)offset;
            break;
        case 1:
            memfiles[file].i8 = memfiles[file].i8 + (int)offset;
            break;
        case 2:
            memfiles[file].i8 = memfiles[file].end - (int)offset;
            break;
    }
    return memfiles[file].i8 - memfiles[file].start;
}

__int64 NuFileSeek(int file, __int64 offset, int whence) {
    FILEINFO *info;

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
            case 2:
                info->pos = info->file_len - offset;
                break;
            case 1:
                info->pos += offset;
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

extern int file_criticalsection;
static volatile NuFileUnkae4ed0 *unpack_file_info;
static volatile NUDATOPENFILEINFO *unpack_file_odi;
static volatile __int64 unpack_file_pos;
static int decode_buffer_left;

void NuDatFileDecodeInit(void) {
    unpack_file_info = 0;
    unpack_file_odi = 0;
    unpack_file_pos = -1;
}

static void NuDatFileDecodeNewFile(NuFileUnkae4ed0 *file, NUDATOPENFILEINFO *open_file) {
    unpack_file_info = file;
    unpack_file_odi = open_file;
    unpack_file_pos = file->i8;
    decode_buffer_left = 0;
}

extern "C" int NuMemFileOpen(void *buf, int buf_size, int mode) {
    int i;

    if (buf_size > 0 && (mode == 0 || mode == 1)) {
        for (i = 0; i < 20; i++) {
            if (!memfiles[i].i10) {
                memfiles[i].start = (int)buf;
                memfiles[i].end = (int)buf + buf_size - 1;
                memfiles[i].i8 = memfiles[i].start;
                memfiles[i].ic = mode;
                memfiles[i].i10 = 1;
                return i + 0x400;
            }
        }
    }
    return 0;
}

void *NuMemFileAddr(int file) {
    return (void *)memfiles[file - 0x400].i8;
}

int NuMemFileWrite(int file, void *data, int size) {
    file -= 0x400;
    size = memfiles[file].end - memfiles[file].i8 + 1 < size ? memfiles[file].end - memfiles[file].i8 + 1 : size;
    if (size != 0) {
        memcpy((void *)memfiles[file].i8, data, size);
        memfiles[file].i8 += size;
    }
    return size;
}

extern "C" int NuFileWrite(int file, void *data, int size) {
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileWrite(file, data, size);
    }
    file -= 1;
    return NuPSFileWrite(file, data, size);
}

extern "C" int NuFileWriteString(int file, char *str) {
    return NuFileWrite(file, str, strlen(str));
}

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

extern int MAX_FILE_ADDRESS;

struct NuFileAddress {
    void *address;
    __int64 position;
};

extern "C" NuFileAddress *addr_ref;
extern "C" void NuFree(void *ptr, const char *file, int line);
#define SOURCE_DIR "c:\\projects\\indy_branch"
extern "C" NuFileAddress *addr_pos;
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" int ref_count;
extern "C" int pos_count;

// from lb1 nu2api/nucore/nufile_gen.cpp
void NuFileInitAddress(int count) {
    if (count != MAX_FILE_ADDRESS) {
        if (addr_ref != NULL) {
            NuFree(addr_ref, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xaa7);
        }
        if (addr_pos != NULL) {
            NuFree(addr_pos, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xaa8);
        }
        MAX_FILE_ADDRESS = count;
        addr_ref = (NuFileAddress *)NuMemAllocFn(count * 16, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xaac);
        addr_pos = (NuFileAddress *)NuMemAllocFn(MAX_FILE_ADDRESS * 16, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xaad);
    }
    ref_count = 0;
    pos_count = 0;
}

// from lb1 nu2api/nucore/nufile_gen.cpp
void NuFileTidyAddress(void) {
    if (addr_ref != NULL) {
        NuFree(addr_ref, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xab7);
        addr_ref = NULL;
    }
    if (addr_pos != NULL) {
        NuFree(addr_pos, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xabc);
        addr_pos = NULL;
    }
    MAX_FILE_ADDRESS = 0;
}

__int64 NuDatFilePos(int file) {
    NuFileUnkae4ed0 *info;

    file -= 0x800;
    info = g_nuFileUnkae4ed0 + file;
    return info->i10 - info->i8;
}

void NuDatFileClose(int file) {
    NuFileUnkae4ed0 *info;

    file -= 0x800;
    info = g_nuFileUnkae4ed0 + file;
    if (info->i20 >= 0) {
        info->p0[info->i20 * 4 + 0xd] = -1;
    }
    info->i24 = 0;
}

int NuDatFileOpenSize(int file) {
    NuFileUnkae4ed0 *info;

    file -= 0x800;
    info = &g_nuFileUnkae4ed0[file];
    if (info->i28 != 0) {
        return info->i1c;
    }
    return info->i18;
}

struct nufile_info_s {
    unsigned char pad0[0x10];
    char second; // 0x10
    char minute; // 0x11
    char hour;   // 0x12
    char day;    // 0x13
    char month;  // 0x14
    char pad15;
    i16 year; // 0x16
};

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

int NuFile_SwapEndianOnWrite;

int NuFileSwapEndianOnWrite(int enabled) {
    int previous = NuFile_SwapEndianOnWrite;
    NuFile_SwapEndianOnWrite = enabled;
    return previous;
}

int NuFileGetEndianSwap(void) {
    return NuFile_SwapEndianOnWrite;
}

static void NuFileEndianSwap16(void *value) {
    unsigned char *value_ptr;
    u16 swapped;
    unsigned char *swap_ptr;

    value_ptr = (unsigned char *)value;
    swap_ptr = (unsigned char *)&swapped;
    swap_ptr[0] = value_ptr[1];
    swap_ptr[1] = value_ptr[0];
    *((u16 *)value) = swapped;
}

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

int NuFileWriteFloat(int file, float value) {
    float tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap32(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(tmp));
}

int NuFileWriteInt(int file, int value) {
    int tmp;

    tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap32(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(int));
}

unsigned int NuFileWriteUnsignedInt(int file, unsigned int value) {
    unsigned int tmp;

    tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap32(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(unsigned int));
}

int NuFileWriteShort(int file, i16 value) {
    i16 tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap16(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(tmp));
}

int NuFileWriteUnsignedShort(int file, u16 value) {
    u16 tmp = value;
    if (NuFile_SwapEndianOnWrite != 0) {
        NuFileEndianSwap16(&tmp);
    }
    return NuFileWrite(file, &tmp, sizeof(tmp));
}

int NuFileWriteChar(int file, char value) {
    return NuFileWrite(file, &value, sizeof(value));
}

int NuFileWriteUnsignedChar(int file, unsigned char value) {
    return NuFileWrite(file, &value, sizeof(value));
}

static int old_line_pos;

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)
#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)

// --- nufilepak (saga nufilepak.cpp) -----------------------------------------

typedef struct nufilepakhdr_s {
    u32 type;
    u32 item_count;
    u32 file_size;
    u32 checksum;
    u32 flags;
    u32 decrypted_checksum;
} NUFILEPAKHDR;

// from lb1 nu2api/nucore/nupad_gen.cpp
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

static void DecryptData(NUFILEPAKHDR *hdr, u32 data_len, unsigned char *key, i32 key_len) {
    unsigned char *bytes;
    i32 i;

    data_len -= sizeof(NUFILEPAKHDR);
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

void NuFParUnGetWord(NUFPAR *parser) {
    parser->line_pos = old_line_pos;
}
struct NUDATHDR;
static NUDATHDR *curr_dat;

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

extern "C" NUDATHDR *NuDatSet(NUDATHDR *header) {
    NUDATHDR *dat = curr_dat;
    curr_dat = header;
    return dat;
}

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
    i16 child_idx;   // 0x0
    i16 sibling_idx; // 0x2
    char *name;      // 0x4
};

struct NUDATHDR {
    int version;              // 0x00
    int file_count;           // 0x04
    NUDATFILEINFO *file_info; // 0x08
    int tree_node_count;      // 0x0c
    NUDFNODE *file_tree;      // 0x10
    int leaf_names_len;       // 0x14
    char *leaf_names;         // 0x18
    unsigned int *hash_idxs;  // 0x1c
    int hash_count;           // 0x20
    int hashes_len;           // 0x24
    char *hashes;             // 0x28
    u8 pad2c[0x30 - 0x2c];
    NUDATOPENFILEINFO open_files[8]; // 0x30
    i16 unknown;                     // 0xb0
    i16 mode;                        // 0xb2
    int unknown2;                    // 0xb4
    int unknown3;                    // 0xb8
    char *name;                      // 0xbc
};

extern int nufile_buffering_enabled;

static bool NuFileIsTxt(char *path) {
    if (NuStrICmp(NuStrRChr(path, '.'), ".txt") == 0) {
        return true;
    }
    return false;
}

int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);

extern "C" void Unk_006a9510(...);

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

int NuMemFileRead(int file, void *buf, int size);

// from lb1 nu2api/nucore/nucore_includes.cpp
extern "C" int NuFileRead(int file, void *buf, int size) {
    FILEINFO *info;
    int bytes_read;
    char *char_buf;
    int available;

    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileRead(file, buf, size);
    }
    file -= 1;
    info = (FILEINFO *)&file_info[file];
    if (info->use_buf) {
        if (info->buf == 0) {
            AquireFileBuffer(info);
        }
        bytes_read = 0;
        char_buf = (char *)buf;
        while (size > 0) {
            if (info->pos >= info->file_len) {
                return bytes_read;
            }
            if (info->pos < info->buf_start || info->pos >= info->buf_start + info->buf_len) {
                if (info->pos != info->file_pos) {
                    NuPSFileLSeek(info->handle, info->pos, 0);
                    info->file_pos = info->pos;
                }
                info->buf_len = NuPSFileRead(info->handle, info->buf->data, 0x400);
                info->buf_start = info->file_pos;
                info->file_pos += info->buf_len;
            }
            available =
                info->buf_len + (int)(info->buf_start - info->pos) < size ? info->buf_len + (int)(info->buf_start - info->pos) : size;

            if (available != 0) {
                memcpy(char_buf, info->buf->data + (int)(info->pos - info->buf_start), available);
            }
            char_buf += available;
            bytes_read += available;
            size -= available;
            info->pos += available;
        }
        return bytes_read;
    }
    return NuPSFileRead(file, buf, size);
}

int NuFileStatus(int file);
int NuDatFileRead(int file, void *buf, int size);

static unsigned int NameToHash(char *name) {
    unsigned int hash = 0x811c9dc5;
    while (*name != '\0') {
        hash = (*name ^ hash) * 0x199933;
        name++;
    }
    return hash;
}

static int NuStrCmpInline(const char *a, const char *b) {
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

int NuDatFileFindHash(NUDATHDR *header, char *name) {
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

int DontDoFileUpperCaseHack;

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

int NuDatFileFindTree(NUDATHDR *header, char *name) {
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

int datsys_offset;

__int64 NuDatCalcPos(NUDATHDR *header, int index) {
    __int64 pos = index;

    if (header->version <= -2) {
        pos <<= 8;
    }
    pos += datsys_offset;
    return pos;
}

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

static int OpenDatFileBase(NUDATHDR *hdr, int file_idx) {
    NUDATOPENFILEINFO *open_file;

    open_file = hdr->open_files + file_idx;
    if (open_file->dat_file == 0) {
        open_file->dat_file = NuFileOpenDF(hdr->name, hdr->mode, NULL, 0);
        open_file->pos = 0;
    }
    return open_file->dat_file;
}

int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode) {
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
                            Unk_006a9510();
                        }
                    } while (seek_pos < 0);

                    Unk_006a9510(filepath);

                    if (g_nuFileUnkae4ed0[info_idx].i28 == 2) {
                        NuDatFileDecodeNewFile(&g_nuFileUnkae4ed0[info_idx], open_info);
                    }

                    return info_idx + 0x800;
                }

                g_nuFileUnkae4ed0[info_idx].i24 = 0;
            } else {
                Unk_006a9510();
            }
        } else {
            Unk_006a9510(filepath);
        }
    }

    return 0;
}

int Unk_InlineUser_006b3aa0(NUDATHDR *header, char *name, int mode) {
    return NuDatFileOpen(header, name, mode);
}

struct NuFileUnk0ae3f80 {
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

void NuDatClose(NUDATHDR *header);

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

static NuFileReadBlock nufile_blkinfo[1024];
static int nufile_blkcnt = 1;

int NuFileGetBlkSize(void) {
    return nufile_blkinfo[nufile_blkcnt - 1].size;
}

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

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

static i32 fpk_err;

i32 NuFilePakGetLastError(void) {
    return fpk_err;
}

u32 NuFilePakGetSize(void *hdr_ptr) {
    fpk_err = 0;
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    return hdr->file_size;
}

void NuFilePakRelocate(void *hdr_ptr, void *dest) {
    fpk_err = 0;
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    PCByteCopy((unsigned char *)dest, (unsigned char *)hdr_ptr, hdr->file_size);
}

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
                    PCByteCopy(buf->u8_ptr, (unsigned char *)hdr + items[i].data_offset, items[i].size);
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

extern "C" i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr, i32 *size) {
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
                *addr = (char *)hdr_ptr + item->data_offset;
            }
            if (size != NULL) {
                *size = item->size;
            }
            return 1;
        }
    }
    return 0;
}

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

int nufile_lasterror;

struct NUPPHEADER {
    unsigned int magic;
    unsigned int unpacked_size;
    unsigned int packed_size;
};

#define NUPP_SWAP32(value) (((value) >> 24) | (((value) & 0x00ff0000) >> 8) | (((value) & 0x0000ff00) << 8) | ((value) << 24))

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

#include "lb1/nu2api/numath/nuinline_unk.h"
#include <stddef.h>

typedef void nufpcomfn(struct nufpar_s *parser);

typedef struct nufparpos_s {
    i32 line_num;  // 0x00
    i32 line_pos;  // 0x04
    i32 char_pos;  // 0x08
    i32 buf_start; // 0x0c
    i32 buf_end;   // 0x10
} NUFPARPOS;

void NuFParGetPos(NUFPAR *parser, NUFPARPOS *position) {
    position->line_num = parser->line_num;
    position->line_pos = parser->line_pos;
    position->char_pos = parser->char_pos;
    position->buf_start = parser->buf_start;
    position->buf_end = parser->buf_end;
}

void NuFParSetPos(NUFPAR *parser, NUFPARPOS *position) {
    parser->char_pos = position->char_pos;
    parser->line_pos = position->line_pos;
    if (parser->char_pos < parser->buf_start || parser->char_pos > parser->buf_end) {
        parser->buf_end = parser->char_pos - 1;
    }
}

extern "C" i32 NuFParPushCom(NUFPAR *parser, void *commands) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = NULL;
    return parser->command_pos;
}

extern "C" i32 NuFParPushComCTX(NUFPAR *parser, void *commands) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = NULL;
    return parser->command_pos;
}

extern "C" i32 NuFParPushCom2(NUFPAR *parser, void *commands, void *commands2) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = commands2;
    return parser->command_pos;
}

i32 NuFParPushComCTX2(NUFPAR *parser, void *commands, void *commands2) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = commands2;
    return parser->command_pos;
}

extern "C" void NuFParPopCom(NUFPAR *parser) {
    if (parser->command_pos >= 0) {
        parser->command_pos--;
    }
}

extern NUFPAR _fpars[4];
extern char _fparbuffers[4 * 0x1000];
extern NUFPAR *fpars;
extern char *fparbuffers;

void (*fnInterpreterError)(NUFPAR *parser) = 0;

typedef void (*NUFPCOMFN)(struct nufpar_s *parser);

extern "C" NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler);

extern "C" NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler) {
    NUFPCOMFN previous = fnInterpreterError;

    fnInterpreterError = handler;
    return previous;
}

void NuFParInit(i32 max_count, i32 buffer_size) {
    fpars = _fpars;
    memset(fpars, 0, sizeof(_fpars));
    fparbuffers = _fparbuffers;
}

// saga nu2api/nufile/nufpar.cpp with NuFParInit written in; not static here
// (NuFParCreate in the next TU calls it).
NUFPAR *NuAllocFPar() {
    NUFPAR *list = fpars;
    if (list == NULL) {
        list = _fpars;
        fpars = list;
        memset(list, 0, 4 * sizeof(NUFPAR));
        fparbuffers = _fparbuffers;
    }

    for (i32 i = 0; i < 4; i++) {
        if (list[i].file_buf == NULL) {
            list += i;
            memset(list, 0, sizeof(NUFPAR));
            list->file_buf = &fparbuffers[i * 0x1000];
            memset(list->file_buf, 0, 0x1000);
            return list;
        }
    }
    return NULL;
}

static void NuFreeFPar(NUFPAR *parser) {
    parser->file_buf = NULL;
}

// from saga nu2api/nufile/nufpar.cpp
extern "C" void NuFParClose(NUFPAR *parser) {
    NuFreeFPar(parser);
}

#include "lb1/nu2api/nucore/nulist.h"

extern "C" {
    int NuListCheck(NULISTHDR *list) {
        int count = 0;
        for (NULISTLNK *node = list->head; node != NULL; node = node->next) {
            count++;
        }
        return count;
    }

    void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node) {
        node->next = NULL;
        node->prev = list->tail;
        if (list->tail != NULL) {
            list->tail->next = node;
        }
        list->tail = node;
        if (list->head == NULL) {
            list->head = node;
        }
    }

    void NuListInsert(NULISTHDR *list, NULISTLNK *node) {
        node->next = list->head;
        node->prev = NULL;
        if (list->head != NULL) {
            list->head->prev = node;
        }
        if (list->tail == NULL) {
            list->tail = node;
        }
        list->head = node;
    }

    void NuListInsertBefore(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node) {
        if (position != NULL) {
            node->next = position;
            node->prev = position->prev;
            if (position->prev != NULL) {
                position->prev->next = node;
            } else {
                list->head = node;
            }
            position->prev = node;
        } else {
            NuListInsert(list, node);
        }
    }

    void NuListInsertAfter(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node) {
        if (position != NULL) {
            node->prev = position;
            node->next = position->next;
            if (position->next != NULL) {
                position->next->prev = node;
            } else {
                list->tail = node;
            }
            position->next = node;
        } else {
            NuLinkedListAppend(list, node);
        }
    }

    void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node) {
        if (node->next != NULL) {
            node->next->prev = node->prev;
        } else {
            list->tail = node->prev;
        }
        if (node->prev != NULL) {
            node->prev->next = node->next;
        } else {
            list->head = node->next;
        }
    }
}

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list) {
    return list->head;
}

NULISTLNK *NuListGetTail(NULISTHDR *list) {
    return list->tail;
}

NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node) {
    if (node) {
        return node->next;
    }
    return list->head;
}

extern "C" NULISTLNK *NuListGetPrev(NULISTHDR *list, NULISTLNK *node) {
    if (node) {
        return node->prev;
    }
    return list->tail;
}

#include "lb1/nu2api/nucore/common.h"

// __FILE__ in the original.
#define NUMEMBLK_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\numemblk_gen.cpp"

extern "C" void *NuAlloc(int size, const char *file, int line);

typedef struct numemblklink_s {
    struct numemblklink_s *next;
} NUMEMBLKLINK;

typedef struct numemblk_s {
    NUMEMBLKLINK *free_list; // 0x00
    u32 stride;              // 0x04
    i32 capacity;            // 0x08
    u16 flags;               // 0x0c, 1 = external storage
    i16 free_count;          // 0x0e
} NUMEMBLK;

NUMEMBLK *NuMemBlkCreate(i32 element_size, i32 count, u32 alignment_mask) {
    if (element_size < (i32)sizeof(NUMEMBLKLINK)) {
        element_size = sizeof(NUMEMBLKLINK);
    }
    u32 stride = (element_size + alignment_mask) & ~alignment_mask;
    NUMEMBLK *pool = (NUMEMBLK *)NuAlloc(((sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask) + stride * count, NUMEMBLK_FILE, 0x6c);
    NUMEMBLKLINK *link = (NUMEMBLKLINK *)(((u32)pool + sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask);
    pool->stride = stride;
    pool->free_list = link;
    pool->capacity = count;
    pool->free_count = count;
    pool->flags = 0;
    u32 stride_words = stride / sizeof(u32);
    for (i32 i = 0; i < count - 1; i++) {
        link->next = (NUMEMBLKLINK *)((u32 *)link + stride_words);
        link = link->next;
    }
    link->next = NULL;
    return pool;
}

NUMEMBLK *NuMemBlkCreateEx(i32 element_size, i32 count, u32 alignment_mask, void *storage) {
    if (element_size < (i32)sizeof(NUMEMBLKLINK)) {
        element_size = sizeof(NUMEMBLKLINK);
    }
    u32 stride = (element_size + alignment_mask) & ~alignment_mask;
    NUMEMBLK *pool = (NUMEMBLK *)storage;
    u32 data = (u32)pool;
    data += (sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask;
    pool->stride = stride;
    pool->capacity = count;
    pool->free_count = count;
    pool->flags = 1;
    if (count != 0) {
        pool->free_list = (NUMEMBLKLINK *)data;
        NUMEMBLKLINK *link = pool->free_list;
        u32 stride_words = stride / sizeof(u32);
        for (i32 i = 0; i < count - 1; i++) {
            link->next = (NUMEMBLKLINK *)((u32 *)link + stride_words);
            link = link->next;
        }
        link->next = NULL;
    } else {
        pool->free_list = NULL;
    }
    return pool;
}

i32 NuMemBlkSize(i32 element_size, i32 count, i32 alignment_mask) {
    i32 header_size = (sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask;
    i32 stride = (element_size + alignment_mask) & ~alignment_mask;
    return stride * count + header_size;
}

void NuMemBlkDestroy(NUMEMBLK *pool) {
    if (!(pool->flags & 1)) {
        NuFree(pool, NUMEMBLK_FILE, 0xda);
    }
}

void NuMemBlkCheckFreeList(NUMEMBLK *pool) {
    for (NUMEMBLKLINK *link = pool->free_list; link != NULL; link = link->next)
        ;
}

void *NuMemBlkAlloc(NUMEMBLK *pool) {
    NUMEMBLKLINK *block;
    if ((block = pool->free_list) != NULL) {
        pool->free_list = pool->free_list->next;
        pool->free_count--;
        memset(block, -1, pool->stride);
    }
    return block;
}

void NuMemBlkFree(NUMEMBLK *pool, void *block) {
    NUMEMBLKLINK *link = (NUMEMBLKLINK *)block;
    pool->free_count++;
    memset(block, -2, pool->stride);
    link->next = pool->free_list;
    pool->free_list = link;
}

struct NUMEMHIGHBLOCK {
    NUMEMHIGHBLOCK *next;
    u32 units;
    u8 reserved[8];
};

static NUMEMHIGHBLOCK *freep;

void NuAllocHighInit(u32 buffer, u32 size) {
    // The masks are the original's (it never rounded correctly).
    if (buffer & 15) {
        buffer = (buffer - 1) & 15;
        size -= 15;
    }
    if (size & 15) {
        size = (size + 1) & 15;
    }
    freep = (NUMEMHIGHBLOCK *)buffer;
    freep->next = freep;
    freep->units = size;
}

// from saga-pc nu2api/nucore_includes.c
void *NuAllocHigh(u32 size) {
    NUMEMHIGHBLOCK *block;
    NUMEMHIGHBLOCK *previous;
    u32 units;

    units = (size + sizeof(NUMEMHIGHBLOCK) - 1) / sizeof(NUMEMHIGHBLOCK) + 1;
    previous = freep;
    for (block = previous->next;; previous = block, block = block->next) {
        if (block->units >= units) {
            if (block->units == units) {
                previous->next = block->next;
            } else {
                block->units -= units;
                block += block->units;
                block->units = units;
            }
            freep = previous;
            return block + 1;
        }
        if (block == freep) {
            return 0;
        }
    }
}

void NuFreeHigh(void *ptr) {
    NUMEMHIGHBLOCK *previous;
    NUMEMHIGHBLOCK *block = (NUMEMHIGHBLOCK *)ptr - 1;

    previous = freep;
    while (!(block > previous && block < previous->next)) {
        if (previous >= previous->next && (block > previous || block < previous->next)) {
            break;
        }
        previous = previous->next;
    }
    if (block + block->units == previous->next) {
        block->units += previous->next->units;
        block->next = previous->next->next;
    } else {
        block->next = previous->next;
    }
    if (previous + previous->units == block) {
        previous->units += block->units;
        previous->next = block->next;
    } else {
        previous->next = block;
    }
    freep = previous;
}

extern char rdp_default_multichar_tokens[];

char *rdp_multichar_tokens = rdp_default_multichar_tokens;

// from lb1 nu2api/nucore/nupad_gen.cpp
static void NuQTUnfixAddress(nuqthdr_s *header) {
    unsigned int base = -(unsigned int)header;
    for (i32 index = 0; index < header->entry_count; ++index) {
        if (header->entries[index].count > 0) {
            header->entries[index].data = header->entries[index].data + base;
        }
    }
    header->entries = (nuqtentry_s *)((u8 *)header->entries + base);
    header->data = header->data + base;
}

// from lb1 nu2api/nucore/nupad_gen.cpp
static void NuQTFixAddress(nuqthdr_s *header) {
    unsigned int base = (unsigned int)header;
    header->entries = (nuqtentry_s *)((u8 *)header->entries + base);
    header->data = header->data + base;
    for (i32 index = 0; index < header->entry_count; ++index) {
        if (header->entries[index].count > 0) {
            header->entries[index].data = header->entries[index].data + base;
        }
    }
}

// from lb1 nu2api/nucore/nupad_gen.cpp
static int isnumordot(char c) {
    if ((c >= '0' && c <= '9') || c == '.') {
        return 1;
    }
    return 0;
}

void NuRDPSetMultiCharTokens(char *tokens) {
    rdp_multichar_tokens = rdp_default_multichar_tokens;
    if (tokens != NULL) {
        rdp_multichar_tokens = tokens;
    }
}

// Shift the next control bit into `bit`; the marker bit refills the buffer from
// the next input byte.
static void NuPPGetBit(REG *bits, REG *bit, REG *src) {
    bits->l <<= 1;
    bit->l = bits->l >> 8;
    bit->l &= 1;
    bits->l &= 0xff;
    if (bits->l == 0) {
        bits->l = *src->b_ptr;
        src->b_ptr++;
        bits->l <<= 1;
        bits->l += bit->l;
        bit->l = bits->l >> 8;
        bit->l &= 1;
    }
}

// RNC method 2 decoder; the header is skipped since NuPPLoadBuffer already
// knows the sizes.
extern "C" void NuPPUnpack(void *source, void *destination) {
    REG temp;
    REG bit;
    REG second;
    i32 more_bits;
    i32 long_offset;
    REG bits;
    REG length;
    REG distance;
    REG count;
    REG copy;
    REG stack_top;
    REG src;
    REG dst;
    u8 stack[132];

    src.b_ptr = (u8 *)source + 0x12;
    // The packer's saved-byte stack holds the output size and an empty byte
    // count.
    stack_top.l = (u32)&stack[128];
    *stack_top.l_ptr = src.b_ptr[-0xe] << 24 | src.b_ptr[-0xd] << 16 | src.b_ptr[-0xc] << 8 | src.b_ptr[-0xb];
    stack_top.l -= 2;
    *stack_top.h_ptr = 0;
    dst.b_ptr = (u8 *)destination;
    // Skip the lock and key flags at the head of the bit stream.
    bits.l = *src.b_ptr;
    src.b_ptr++;
    bits.l = bits.l * 2 + 1;
    bits.l <<= 1;
    for (;;) {
        // Literal bytes are the common case, so the empty-buffer test only follows
        // a set bit.
        for (;;) {
            bits.l <<= 1;
            bit.l = bits.l >> 8;
            bit.l &= 1;
            if (bit.l == 0) {
                temp.l = *src.b_ptr;
                src.b_ptr++;
                *dst.b_ptr = temp.b;
                dst.b_ptr++;
                bits.l <<= 1;
                bit.l = bits.l >> 8;
                bit.l &= 1;
            }
            if (bit.l != 0) {
                bits.l &= 0xff;
                if (bits.l != 0) {
                    break;
                }
                bits.l = *src.b_ptr;
                src.b_ptr++;
                bits.l <<= 1;
                bits.l += bit.l;
                bit.l = bits.l >> 8;
                bit.l &= 1;
                if (bit.l != 0) {
                    break;
                }
            }
            temp.l = *src.b_ptr;
            src.b_ptr++;
            *dst.b_ptr = temp.b;
            dst.b_ptr++;
        }
        length.l = 2;
        distance.l = 0;
        long_offset = 1;
        NuPPGetBit(&bits, &bit, &src);
        if (bit.l == 0) {
            NuPPGetBit(&bits, &bit, &src);
            length.l = length.l * 2 + bit.l;
            NuPPGetBit(&bits, &bit, &src);
            if (bit.l != 0) {
                length.l--;
                NuPPGetBit(&bits, &bit, &src);
                length.l = length.l * 2 + bit.l;
                temp.l = length.l - 9;
                if (temp.l == 0) {
                    // Literal run of 12..72 bytes copied in groups of four.
                    length.l = 3;
                    do {
                        NuPPGetBit(&bits, &bit, &src);
                        distance.l = distance.l * 2 + bit.l;
                        length.l--;
                    } while (length.sl >= 0);
                    distance.l += 2;
                    do {
                        temp.l = src.b_ptr[0];
                        second.l = src.b_ptr[1];
                        dst.b_ptr[0] = temp.b;
                        dst.b_ptr[1] = second.b;
                        temp.l = src.b_ptr[2];
                        second.l = src.b_ptr[3];
                        dst.b_ptr[2] = temp.b;
                        dst.b_ptr[3] = second.b;
                        src.b_ptr += 4;
                        distance.l--;
                        dst.b_ptr += 4;
                    } while (distance.sl >= 0);
                    continue;
                }
            }
        } else {
            NuPPGetBit(&bits, &bit, &src);
            if (bit.l == 0) {
                long_offset = 0;
            } else {
                length.l = 3;
                NuPPGetBit(&bits, &bit, &src);
                if (bit.l != 0) {
                    length.l = *src.b_ptr;
                    src.b_ptr++;
                    if (length.l == 0) {
                        NuPPGetBit(&bits, &bit, &src);
                        if (bit.l != 0) {
                            continue;
                        }
                        count.l = *stack_top.h_ptr;
                        stack_top.l += 2;
                        for (; count.l != 0; count.l--) {
                            temp.l = *stack_top.h_ptr;
                            stack_top.l += 2;
                            *dst.b_ptr = temp.b;
                            dst.b_ptr++;
                        }
                        return;
                    }
                    length.l += 8;
                }
            }
        }
        if (long_offset) {
            NuPPGetBit(&bits, &bit, &src);
        }
        if (long_offset && bit.l != 0) {
            NuPPGetBit(&bits, &bit, &src);
            distance.l = distance.l * 2 + bit.l;
            NuPPGetBit(&bits, &bit, &src);
            if (bit.l != 0) {
                NuPPGetBit(&bits, &bit, &src);
                distance.l = distance.l * 2 + bit.l;
                distance.l |= 4;
                NuPPGetBit(&bits, &bit, &src);
                if (bit.l != 0) {
                    more_bits = 0;
                } else {
                    more_bits = 1;
                }
            } else if (distance.l != 0) {
                more_bits = 0;
            } else {
                distance.l = 1;
                more_bits = 1;
            }
            if (more_bits) {
                NuPPGetBit(&bits, &bit, &src);
                distance.l = distance.l * 2 + bit.l;
            }
            temp.l = distance.l << 8;
            temp.l &= 0xff00;
            distance.l >>= 8;
            distance.l |= temp.l;
        }
        temp.l = distance.l & 0xff00;
        distance.l = *src.b_ptr;
        src.b_ptr++;
        distance.l |= temp.l;
        copy.l = dst.l - distance.l;
        copy.l--;
        bit.l = length.l & 1;
        length.l >>= 1;
        if (bit.l != 0) {
            temp.l = *copy.b_ptr;
            copy.b_ptr++;
            *dst.b_ptr = temp.b;
            dst.b_ptr++;
        }
        length.l--;
        if (distance.l != 0) {
            do {
                temp.l = copy.b_ptr[0];
                second.l = copy.b_ptr[1];
                dst.b_ptr[1] = second.b;
                dst.b_ptr[0] = temp.b;
                copy.b_ptr += 2;
                length.l--;
                dst.b_ptr += 2;
            } while (length.sl >= 0);
        }
        if (distance.l == 0) {
            // A zero offset repeats the previous byte.
            second.l = *copy.b_ptr;
            distance.l &= 0xff00;
            do {
                temp.l = second.l;
                temp.l |= distance.l;
                dst.b_ptr[0] = temp.b;
                length.l--;
                dst.b_ptr[1] = temp.b;
                dst.b_ptr += 2;
            } while (length.sl >= 0);
        }
    }
}

static int ElOverlaps(nuqtdim_s *a, nuqtdim_s *b) {
    if (b->x0 < a->x1 && b->x1 > a->x0 && b->y1 < a->y0 && b->y0 > a->y1) {
        return 1;
    }
    return 0;
}

static i32 InsertData(nuqthdr_s *header, i32 index, void *item) {
    u8 *destination = header->entries[index].data;
    if (destination == NULL) {
        // The original tests the remaining capacity in this direction and copies
        // through the cached null pointer, even after assigning the entry data.
        if (header->data_capacity - header->data_used <= header->element_size) {
            header->entries[index].data = header->data + header->data_used;
            memcpy(destination, item, header->element_size);
            header->data_used += header->element_size;
            ++header->entries[index].count;
            return 1;
        }
    } else {
        u8 *source = header->data + header->data_used;
        u8 *target = source + header->element_size;
        if (target <= header->data + header->data_capacity) {
            while (source != destination) {
                --target;
                --source;
                *target = *source;
            }
            memcpy(destination, item, header->element_size);
            header->data_used += header->element_size;
            ++header->entries[index].count;
            return 1;
        }
    }
    return 0;
}

static void RemoveData(nuqthdr_s *header, char *data, i32 count) {
    char *source;
    char *destination;
    i32 length = header->element_size * count;
    char *end = (char *)header->data + header->data_used;
    destination = data;
    source = destination + length;
    while (source < end) {
        *destination = *source;
        ++destination;
        ++source;
    }
}

static i32 AddNode(nuqthdr_s *header, i32 child) {
    i32 index = 0;
    if (header->entry_count < header->entry_capacity) {
        index = header->entry_count;
        memset(&header->entries[index], 0, sizeof(nuqtentry_s));
        header->entries[index].child = child;
        header->entries[index].count = -1;
        ++header->entry_count;
    }
    return index;
}

static i32 AddElementR(nuqthdr_s *header, i32 index, nuqtdim_s *bounds, nuqtdim_s *item_bounds, void *item, i32 depth) {
    i32 result = 0;
    --depth;
    nuqtdim_s q0 = {bounds->x0, (bounds->x0 + bounds->x1) / 2.0f, bounds->y0, (bounds->y0 + bounds->y1) / 2.0f};
    nuqtdim_s q1 = {(bounds->x0 + bounds->x1) / 2.0f, bounds->x1, bounds->y0, (bounds->y0 + bounds->y1) / 2.0f};
    nuqtdim_s q2 = {bounds->x0, (bounds->x0 + bounds->x1) / 2.0f, (bounds->y0 + bounds->y1) / 2.0f, bounds->y1};
    nuqtdim_s q3 = {(bounds->x0 + bounds->x1) / 2.0f, bounds->x1, (bounds->y0 + bounds->y1) / 2.0f, bounds->y1};
    if (header->entries[index].count >= 0) {
        if (header->entries[index].count < header->field_30 || depth == 0) {
            result = InsertData(header, index, item);
            return result;
        }

        u8 *old_data = header->entries[index].data;
        header->entries[index].children[0] = AddNode(header, index);
        header->entries[index].children[1] = AddNode(header, index);
        header->entries[index].children[2] = AddNode(header, index);
        header->entries[index].children[3] = AddNode(header, index);
        // The original rejects a nonzero first child, unlike the other three
        // children.
        if (header->entries[index].children[0] != 0 || header->entries[index].children[1] == 0 || header->entries[index].children[2] == 0 ||
            header->entries[index].children[3] == 0) {
            header->entries[index].data = old_data;
            result = InsertData(header, index, item);
            return result;
        }
        i32 i;
        u8 *old_item = old_data;
        for (i = 0; i < header->entries[index].count; ++i) {
            // The original tests the incoming item's bounds when redistributing
            // existing data, and uses the saved data pointer for each recursive item.
            if (ElOverlaps(&q0, item_bounds)) {
                result = AddElementR(header, header->entries[index].children[0], &q0, item_bounds, old_item, depth);
            }
            if (ElOverlaps(&q1, item_bounds)) {
                result = AddElementR(header, header->entries[index].children[1], &q1, item_bounds, old_item, depth);
            }
            if (ElOverlaps(&q2, item_bounds)) {
                result = AddElementR(header, header->entries[index].children[2], &q2, item_bounds, old_item, depth);
            }
            if (ElOverlaps(&q3, item_bounds)) {
                result = AddElementR(header, header->entries[index].children[3], &q3, item_bounds, old_item, depth);
            }
            old_item += header->element_size;
        }
        RemoveData(header, reinterpret_cast<char *>(old_data), header->entries[index].count);
        header->entries[index].count = -1;
    }
    if (header->entries[index].count < 0) {
        if (ElOverlaps(&q0, item_bounds)) {
            if (header->entries[index].children[0] != 0) {
                result = AddElementR(header, header->entries[index].children[0], &q0, item_bounds, item, depth);
            }
        }
        if (ElOverlaps(&q1, item_bounds)) {
            if (header->entries[index].children[1] != 0) {
                result = AddElementR(header, header->entries[index].children[1], &q1, item_bounds, item, depth);
            }
        }
        if (ElOverlaps(&q2, item_bounds)) {
            if (header->entries[index].children[2] != 0) {
                result = AddElementR(header, header->entries[index].children[2], &q2, item_bounds, item, depth);
            }
        }
        if (ElOverlaps(&q3, item_bounds)) {
            if (header->entries[index].children[3] != 0) {
                result = AddElementR(header, header->entries[index].children[3], &q3, item_bounds, item, depth);
            }
        }
    }
    return result;
}

extern "C" void NuQTAddElement(nuqthdr_s *header, void *item, f32 x0, f32 x1, f32 y0, f32 y1) {
    u16 root = 0;
    nuqtdim_s bounds;
    bounds.y0 = header->bounds_values[1];
    bounds.y1 = header->bounds_values[2];
    bounds.x0 = header->bounds_values[3];
    bounds.x1 = header->bounds_values[4];
    nuqtdim_s item_bounds;
    item_bounds.y0 = y0;
    item_bounds.y1 = y1;
    item_bounds.x0 = x0;
    item_bounds.x1 = x1;
    AddElementR(header, root, &bounds, &item_bounds, item, header->field_34);
}

extern "C" i32 NuQTCreate(i32 entry_capacity, i32 data_capacity, i32 element_size, i32 field_34, i32 field_30, f32 field_04, f32 field_0c,
                          f32 field_08, f32 field_10, u8 **cursor, u8 **end) {
    *cursor = reinterpret_cast<u8 *>((reinterpret_cast<unsigned int>(*cursor) + 15) & ~15u);
    i32 required_size = sizeof(nuqthdr_s) + sizeof(nuqtentry_s) * entry_capacity + 16 + data_capacity;
    if (reinterpret_cast<unsigned int>(*cursor) + required_size <= reinterpret_cast<unsigned int>(*end)) {
        nuqthdr_s *header = reinterpret_cast<nuqthdr_s *>(*cursor);
        *cursor += sizeof(nuqthdr_s);
        header->field_00[0] = 0;
        header->entry_count = 0;
        header->entry_capacity = entry_capacity;
        header->data_used = 0;
        header->data_capacity = data_capacity;
        header->bounds_values[1] = field_04;
        header->bounds_values[3] = field_0c;
        header->bounds_values[2] = field_08;
        header->bounds_values[4] = field_10;
        header->element_size = element_size;
        header->field_34 = field_34;
        header->field_30 = field_30;
        header->entries = reinterpret_cast<nuqtentry_s *>(*cursor);
        *cursor += sizeof(nuqtentry_s) * entry_capacity;
        *cursor = reinterpret_cast<u8 *>((reinterpret_cast<unsigned int>(*cursor) + 15) & ~15u);
        header->data = *cursor;
        *cursor += data_capacity;
    }
    return 0;
}

extern "C" i64 PCThreadMilliseconds(void);

u32 NuTimeStartMilliseconds = 0;

void NuTimeStartFrame(void) {
    NuTimeStartMilliseconds = PCThreadMilliseconds();
}

u32 NuTimeGetStartFrame(void) {
    return NuTimeStartMilliseconds;
}

// nu2api/nucore/nutime.cpp (saga), between the gcutscn.cpp and nupad_gen.cpp
// anchors; identified by saga's bodies (no Mac symbols).

#include "lb1/nu2api/nucore/nuapi_unk.h"
int nuapi_padrec_buffersize = 0x500000;

void NuTimeGetTicksPS(u32 *low, u32 *high);

void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high);

extern "C" u32 NuTimeGetSinceStartFrame(void) {
    return (u32)PCThreadMilliseconds() - NuTimeStartMilliseconds;
}

extern "C" f32 NuTimeGetFrameTime(void) {
    return nuapi.frametime;
}

void NuTimeForceFrameTime(f32 frame_time) {
    nuapi.forced_frame_time = frame_time;
}

void NuTimeGet(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
}

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

f32 NuTimeSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 seconds;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4294967295.0;
    ticks_per_second = low + high * 4294967295.0;

    seconds = ticks / ticks_per_second;

    return seconds;
}

f32 NuTimeMicroSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 micros;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4294967295.0;
    ticks_per_second = low + high * 4294967295.0;

    micros = ticks / ticks_per_second * 1000000.0;

    return micros;
}

f32 NuTimeMilliSeconds(NUTIME *t) {
    u32 low;
    u32 high;
    f64 ticks;
    f64 ticks_per_second;
    f64 millis;

    NuTimeGetTicksPerSecondPS(&low, &high);

    ticks = t->low + t->high * 4294967295.0;
    ticks_per_second = low + high * 4294967295.0;

    millis = ticks / ticks_per_second * 1000.0;

    return millis;
}

f32 NuTimeScanlines(NUTIME *t) {
    return NuTimeSeconds(t) * 272.0f * 60.0f;
}

extern i32 nuapi_forced_frame_time;

// from lb1 nu2api/nucore/nuapi.cpp
// The whole struct, for the memset (its fields are declared above).
void NuAPIInit(void) {
    memset(&nuapi, 0, sizeof(nuapi));
    nuapi.video_mode = 2;
    nuapi.fps = 60.0f;
    nuapi.video_swap_mode = 5;
    nuapi.unk50 = nuapi_forced_frame_time;
    nuapi.language = 2;
    nuapi.unk04 = 0;
    nuapi.video_aspect = 0;
    nuapi.disable_os_menu_freeze = 0;
    nuapi.multi_thread_render = 1;
    nuapi.unkb4 = 0;
    nuapi.pad_record.end_record_buttons = 0;
    nuapi.pad_record.end_play_buttons = 0;
    nuapi.wind = 0;
    nuapi.current_gscene = 0;
    nuapi.pad_record.buf_size = nuapi_padrec_buffersize;
    nuapi.unka8 = 4;
    nuapi.unka4 = 8;
    for (i32 i = 0; i < 4; i++) {
        nuapi.unkb8[i] = 0.0f;
    }
    memset(nuapi.unke0, 0, sizeof(nuapi.unke0));
}

void bgSuspendMain(int lines);

// Scanlines left in this frame at the current refresh (name unknown):
// returns 1 when fewer than min_lines remain, else lets the background
// thread run and returns 0.
struct nulight_s;

class NuShadowLightManagerUnk {
  public:
    u8 pad_0x0[0x1];
    void AddUnk006e1e20(void *light);
    void AddUnk006e1e20(nulight_s *light);
    void ResetUnk006e1e70();
};

extern NuShadowLightManagerUnk nuspecial_shadow_manager;

void NuOcclusionManagerBeginFrame(void);

extern "C" void NuKeyboardRead(void);

void NuMouseRead(void);

void NuTexUnk006bd6e0(void); // NuWaterReset

// --- NuFrameBegin (Mac body: NuPortalInit, NuWaterReset, NuMouseRead,
// NuKeyboardRead, NuOcclusionManagerBeginFrame, NuRndrFrameLights::Reset).
void NuPortalInit(void);

void NuFrameBegin(void) {
    nuapi.nuframe_begin_cnt++;
    NuPortalInit();
    NuTexUnk006bd6e0();
    NuMouseRead();
    NuKeyboardRead();
    NuOcclusionManagerBeginFrame();
    nuspecial_shadow_manager.ResetUnk006e1e70();
}

int NuTimeUnk006ac200(int min_lines) {
    NUTIME now;
    NUTIME diff;
    int remaining = 0;
    int lines;
    f32 x;

    NuTimeGet(&now);
    NuTimeSub(&diff, &now, &nuapi.time2);
    x = NuTimeSeconds(&diff) * 272.0f * 60.0f;
    lines = (int)x;
    if (nuapi.fps == 60.0f) {
        remaining = 0xff - lines;
    } else if (nuapi.fps == 50.0f) {
        remaining = 0x131 - lines;
    } else if (nuapi.fps == 30.0f) {
        remaining = 0x1e0 - lines;
    } else if (nuapi.fps == 25.0f) {
        remaining = 0x244 - lines;
    }
    if (remaining >= min_lines) {
        bgSuspendMain(remaining);
        return 0;
    }
    return 1;
}

int nuapi_min_delay = 20;

struct nucmdline_s {
    int argc;
    char **argv;
};

nucmdline_s nucmdline;

// __restrict: without it VC8 reloads through argv after the first store,
// unlike the original.
// from saga-pc nu2api/nucore_includes.c
void NuCommandLine(int *__restrict argc, char ***__restrict argv) {
    nucmdline.argc = *argc;
    nucmdline.argv = *argv;
}

// Mac order after NuTimeScanlines: NuLanguageGet, NuFrameBegin,
// NuFrameSetMinDelay, PrintStartupString, NuPadRecordEndFrame,
// NuRegisterEndFrameCallBackFn, NuTerminateHardware, NuCommandLine,
// NuDisableOSMenuFreeze, NuMultiThreadRender, NuAPI{Get,Set}CurrentGScene,
// NuPadUseCorrectDeadZoning.

void (*nuapi_endframe_callbackfn)(void);
char UseCorrectDeadZoning;

void NuFrameSetMinDelay(int delay) {
    nuapi_min_delay = delay;
}

// --- PrintStartupString: one line of the startup log on screen ------------
extern "C" void NuQFntPushPrintMode(u32 mode);

extern "C" void NuQFntPushCoordinateSystem(int mode);

extern "C" void NuQFntSet(void *font);

extern "C" void NuQFntSetColour(void *font, int colour);

extern "C" void NuQFntSetScale(void *font, float sx, float sy);

extern "C" void NuQFntPrintEx(void *font, int x, int y, int size, char *text);

extern "C" void NuQFntPopPrintMode(void);

extern "C" void NuQFntPopCoordinateSystem(void);
extern "C" void *system_qfont;
int g_nuStartupStringY;

void PrintStartupString(int colour, char *fmt, ...) {
    char buf[256];
    va_list args;

    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    NuQFntPushPrintMode(2);
    NuQFntPushCoordinateSystem(1);
    NuQFntSet(system_qfont);
    NuQFntSetColour(system_qfont, colour);
    NuQFntSetScale(system_qfont, 0.7f, 0.7f);
    NuQFntPrintEx(system_qfont, 0x140, g_nuStartupStringY * 8, 0x10, buf);
    NuQFntPopPrintMode();
    NuQFntPopCoordinateSystem();
    g_nuStartupStringY += 0x14;
}

char *GetPCStartupMessage(void);

// Prints a pending message on the startup screen (name unknown).
void NuUnk006ac3e0(void) {
    if (GetPCStartupMessage() != 0) {
        PrintStartupString(-1, GetPCStartupMessage());
    }
}

void NuRegisterEndFrameCallBackFn(void (*callback)(void)) {
    nuapi_endframe_callbackfn = callback;
}

void NuTerminateHardware(void) {
}

void NuDisableOSMenuFreeze(void) {
    nuapi.disable_os_menu_freeze = 1;
}

void NuMultiThreadRender(int state) {
    nuapi.multi_thread_render = state;
}

void *NuAPIGetCurrentGScene(void) {
    return nuapi.current_gscene;
}

void NuAPISetCurrentGScene(void *gsc) {
    nuapi.current_gscene = gsc;
}

void NuPadUseCorrectDeadZoning(int state) {
    UseCorrectDeadZoning = state;
}

#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/nucore/nupad.h"

#define NUPAD_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\nupad_gen.cpp"

// Outside this file; names unknown.
void NuVideoSetBrightnessPS(void);

NuPad g_nuPads[16];

NuPadUnkaedab0 g_nuPadUnkaedab0[3];

NuPadCurvePoint g_nuPadCurve[5] = {{0}, {0.5f, 0.1f}, {0.75f, 0.25f}, {0.85f, 0.5f}, {1.0f, 1.0f}};
int g_nuPadUnk9707bc = 2;
NUAPI nuapi;

extern "C" void NuPadOpenPS(NUPAD *pad);

NUPAD *NuPadOpen(int port, int slot) {
    NUPAD *pad;

    pad = (NUPAD *)NuAlloc(sizeof(NUPAD) + 0x800, NUPAD_FILE, 0xb4);

    if (pad != 0) {
        memset(pad, 0, sizeof(NUPAD));

        pad->port = port;
        pad->slot = slot;
        pad->stage = 0;

        pad->analog_right_x = pad->analog_right_y = pad->analog_left_x = pad->analog_left_y = 0x80;
    }

    NuPadOpenPS(pad);

    return pad;
}

float NuPadApplyCurve(float x) {
    if (!(x < 1.0f)) {
        x = 1.0f;
    }
    int i = 0;
    while (g_nuPadCurve[i].x < x) {
        i++;
    }
    return g_nuPadCurve[i].y;
}

void NuPadSetConnected(int pad, char connected) {
    g_nuPads[pad].connected = connected;
}

void NuPadUnk006acb80(int value) {
    g_nuPadUnk9707bc = value;
}

extern "C" int NuPadGetPort(int i) {
    if (g_nuPadUnkaedab0[i].valid) {
        return g_nuPadUnkaedab0[i].value;
    }
    return -1;
}

int NuPadGetPlayer(int pad) {
    int result = -1;
    if (g_nuPads[pad].connected) {
        result = g_nuPads[pad].i4;
    }
    return result;
}

int NuVideoGetAspect(void) {
    return nuapi.video_aspect;
}

int NuVideoGetSwapMode(void) {
    return nuapi.video_swap_mode;
}

void NuVideoRollingFrameRateReset(void) {
}

extern "C" void NuVideoSetBrightness(float value) {
    nuapi.video_brightness = value;
    NuVideoSetBrightnessPS();
}

// --- probably nupad proper ---------------------------------------------------

void Unk00519860(int);
int g_nuPadUnk9707b8 = -1;
int g_nuPadUnkb0383c;
int g_nuPadUnkb03840;

void NuPadSetStatus(int slot, int state) {
    int pad = g_nuPadUnkaedab0[slot].value;
    if (pad >= 0) {
        if (state) {
            g_nuPads[pad].i4 = slot;
        } else {
            g_nuPads[pad].i4 = -1;
        }
    }
    if (state == 1) {
        if (!g_nuPadUnkb03840) {
            g_nuPadUnk9707b8 = pad;
        }
        g_nuPadUnkb03840 = 1;
    }
    g_nuPadUnkaedab0[slot].valid = state;
}

void NuPadSetMotors(int *slot) {
    if (g_nuPadUnkb0383c) {
        int pad = *slot;
        if (g_nuPads[pad].connected) {
            Unk00519860(pad);
            return;
        }
    }
    int pad = g_nuPadUnkaedab0[*slot].value;
    if (pad != -1) {
        Unk00519860(pad);
    }
}

void NuPadResetState(int keep) {
    g_nuPadUnkb03840 = 0;
    g_nuPadUnk9707b8 = -1;
    g_nuPadUnkaedab0[0].value = -1;
    g_nuPadUnkaedab0[1].value = -1;
    if (!keep) {
        g_nuPads[0].i14 = 0;
        g_nuPads[0].i1c = 0;
        g_nuPads[0].i10 = 0;
        g_nuPads[1].i14 = 0;
        g_nuPads[1].i1c = 0;
        g_nuPads[1].i10 = 0;
        g_nuPads[2].i14 = 0;
        g_nuPads[2].i1c = 0;
        g_nuPads[2].i10 = 0;
        g_nuPads[3].i14 = 0;
        g_nuPads[3].i1c = 0;
        g_nuPads[3].i10 = 0;
    }
}

void NuPadRecordEndFrame(void) {
    if (nuapi.pad_record.is_recording) {
        nuapi.pad_record.is_recording = 0;
    }
    switch (nuapi.pad_record.mode) {
        case 1:
            *nuapi.pad_record.record.f32_ptr = nuapi.frametime;
            nuapi.pad_record.record.f32_ptr++;
            if (nuapi.pad_record.record.f32_ptr > ((f32 *)nuapi.pad_record.buf_end) - 0x610) {
                nuapi.pad_record.mode = 0;
            }
            break;
        case 2:
            if (nuapi.pad_record.record.f32_ptr == ((f32 *)nuapi.pad_record.buf_end)) {
                nuapi.pad_record.mode = 0;
            } else {
                nuapi.frametime = *nuapi.pad_record.record.f32_ptr;
                nuapi.pad_record.record.f32_ptr++;
            }
            break;
    }
}

// ids 1..0x3ff: saga's FILEINFO (file_info[id - 1])

// ids 0x400..0x7ff

// --- nupad.cpp accessors (Mac order: NuPadClose, ..., NuPadGetFirstActivePad,
// NuPadGetMaxGamePads, ..., NuPadMapPortToPS2Port, ..., NuPadPortUsedByPlayer,
// NuPadInit, NuPadSetDirectMappingState, ..., NuPadRecordStart,
// NuPadRecordSetPlayEndButtons, NuPadRecordSetRecordEndButtons) -------------

extern "C" void NuPadClosePS(NUPAD *pad);

void NuPadClose(NUPAD *pad) {
    NuPadClosePS(pad);
    NuFree(pad, NUPAD_FILE, 0xcc);
}

int NuPadGetFirstActivePad(void) {
    return g_nuPadUnk9707b8;
}

extern char UseCorrectDeadZoning;
float ramp_rate = 0.1f;

static void DeadZoneValueXYProper(int *x_value, int *y_value, int deadzone) {
    int inverse;
    int cur_value;

    inverse = ANALOG_CENTER - deadzone;

    cur_value = *x_value;
    if (cur_value >= deadzone) {
        cur_value++;
        *x_value = ((cur_value - deadzone) * 0x7f) / inverse;
    } else if (cur_value < -deadzone) {
        *x_value = ((cur_value + deadzone) * 0x7f) / inverse;
    } else {
        *x_value = 0;
    }

    cur_value = *y_value;
    if (cur_value >= deadzone) {
        cur_value++;
        *y_value = ((cur_value - deadzone) * 0x7f) / inverse;
    } else if (cur_value < -deadzone) {
        *y_value = ((cur_value + deadzone) * 0x7f) / inverse;
    } else {
        *y_value = 0;
    }
}

static void DeadZoneValueXY(int *x_value, int *y_value, int deadzone) {
    float x_normal;
    float y_normal;
    float deadzone_normal;
    float magnitude;

    if (UseCorrectDeadZoning) {
        DeadZoneValueXYProper(x_value, y_value, deadzone);
        return;
    }

    x_normal = *x_value / 127.0f;
    y_normal = *y_value / 127.0f;
    deadzone_normal = deadzone / 127.0f;

    if (x_normal > 1.0f) {
        x_normal = 1.0f;
    }
    if (x_normal < -1.0f) {
        x_normal = -1.0f;
    }
    if (y_normal > 1.0f) {
        y_normal = 1.0f;
    }
    if (y_normal < -1.0f) {
        y_normal = -1.0f;
    }

    magnitude = NuFsqrt(x_normal * x_normal + y_normal * y_normal);

    if (magnitude < deadzone_normal) {
        *x_value = 0;
        *y_value = 0;
    }
}

// from saga-pc nu2api/nucore_includes.c
void NuPadProcessReadData(NUGENERICPAD *pad) {
    float ramp_rate_normal;

    pad->digital_buttons_pressed = (pad->digital_buttons ^ pad->digital_buttons_prev) & pad->digital_buttons;
    pad->digital_buttons_released = (pad->digital_buttons ^ pad->digital_buttons_prev) & pad->digital_buttons_prev;
    pad->digital_buttons_prev = pad->digital_buttons;

    pad->digital_left_x = pad->analog_left_x - ANALOG_CENTER;
    pad->digital_left_y = ANALOG_CENTER - pad->analog_left_y;
    pad->digital_right_x = pad->analog_right_x - ANALOG_CENTER;
    pad->digital_right_y = ANALOG_CENTER - pad->analog_right_y;

    if (pad->deadzone != 0) {
        DeadZoneValueXY(&pad->digital_left_x, &pad->digital_left_y, pad->deadzone);
        DeadZoneValueXY(&pad->digital_right_x, &pad->digital_right_y, pad->deadzone);
        pad->analog_left_x = pad->digital_left_x + ANALOG_CENTER;
        pad->analog_left_y = ANALOG_CENTER - pad->digital_left_y;
        pad->analog_right_x = pad->digital_right_x + ANALOG_CENTER;
        pad->analog_right_y = ANALOG_CENTER - pad->digital_right_y;
    }

    pad->left_x_normal = (float)pad->digital_left_x;
    pad->left_y_normal = (float)pad->digital_left_y;
    pad->left_x_normal /= 128.0f;
    pad->left_y_normal /= 128.0f;

    if (pad->left_x_normal > 0.0f) {
        pad->left_x_normal = NUPAD_MAX(0.0f, pad->left_x_normal - pad->left_x_unknown2);
    }
    if (pad->left_x_normal < 0.0f) {
        pad->left_x_normal = NUPAD_MIN(0.0f, pad->left_x_normal + pad->left_x_unknown2);
    }
    if (pad->left_y_normal > 0.0f) {
        pad->left_y_normal = NUPAD_MAX(0.0f, pad->left_y_normal - pad->left_y_unknown2);
    }
    if (pad->left_y_normal < 0.0f) {
        pad->left_y_normal = NUPAD_MIN(0.0f, pad->left_y_normal + pad->left_y_unknown2);
    }

    pad->right_x_normal = (float)pad->digital_right_x;
    pad->right_y_normal = (float)pad->digital_right_y;
    pad->right_x_normal /= 128.0f;
    pad->right_y_normal /= 128.0f;

    if (pad->right_x_normal > 0.0f) {
        pad->right_x_normal = NUPAD_MAX(0.0f, pad->right_x_normal - pad->right_x_unknown2);
    }
    if (pad->right_x_normal < 0.0f) {
        pad->right_x_normal = NUPAD_MIN(0.0f, pad->right_x_normal + pad->right_x_unknown2);
    }
    if (pad->right_y_normal > 0.0f) {
        pad->right_y_normal = NUPAD_MAX(0.0f, pad->right_y_normal - pad->right_y_unknown2);
    }
    if (pad->right_y_normal < 0.0f) {
        pad->right_y_normal = NUPAD_MIN(0.0f, pad->right_y_normal + pad->right_y_unknown2);
    }

    if ((pad->analog_button_flags & 1) != 0) {
        pad->analog_left_pad_left = pad->unknown_7c;
        pad->analog_left_pad_right = pad->unknown_7d;
        pad->analog_left_pad_up = pad->unknown_7e;
        pad->analog_left_pad_down = pad->unknown_7f;
    } else {
        ramp_rate_normal = ramp_rate / 30.0f;

        if ((pad->digital_buttons & 0x1000) != 0) {
            pad->left_up_ramp = NUPAD_MIN(1.0f, pad->left_up_ramp + ramp_rate_normal);
        } else {
            pad->left_up_ramp = 0.0f;
        }
        if ((pad->digital_buttons & 0x4000) != 0) {
            pad->left_down_ramp = NUPAD_MIN(1.0f, pad->left_down_ramp + ramp_rate_normal);
        } else {
            pad->left_down_ramp = 0.0f;
        }
        if ((pad->digital_buttons & 0x8000) != 0) {
            pad->left_left_ramp = NUPAD_MIN(1.0f, pad->left_left_ramp + ramp_rate_normal);
        } else {
            pad->left_left_ramp = 0.0f;
        }
        if ((pad->digital_buttons & 0x2000) != 0) {
            pad->left_right_ramp = NUPAD_MIN(1.0f, pad->left_right_ramp + ramp_rate_normal);
        } else {
            pad->left_right_ramp = 0.0f;
        }

        pad->analog_left_pad_left = NuPadApplyCurve(pad->left_left_ramp) * 255.0f;
        pad->analog_left_pad_right = NuPadApplyCurve(pad->left_right_ramp) * 255.0f;
        pad->analog_left_pad_up = NuPadApplyCurve(pad->left_up_ramp) * 255.0f;
        pad->analog_left_pad_down = NuPadApplyCurve(pad->left_down_ramp) * 255.0f;
    }

    if ((pad->analog_button_flags & 2) != 0) {
        pad->unknown_82 = pad->unknown_80;
        pad->unknown_83 = pad->unknown_81;
    } else {
        pad->unknown_82 = 0x7f;
        pad->unknown_83 = 0x7f;
    }
}

extern "C" int NuPadRead(NUPAD *pad) {
    int port;

    if (g_nuPadUnkaedab0[pad->port].value != -1 || (g_nuPadUnkb0383c && ((NUGENERICPAD *)g_nuPads)[pad->port].is_valid)) {
        if (g_nuPadUnkb0383c != 0) {
            port = pad->port;
        } else {
            port = g_nuPadUnkaedab0[pad->port].value;
        }

        pad->analog_left_x = ((NUGENERICPAD *)g_nuPads)[port].analog_left_x;
        pad->analog_left_y = ((NUGENERICPAD *)g_nuPads)[port].analog_left_y;
        pad->analog_right_x = ((NUGENERICPAD *)g_nuPads)[port].analog_right_x;
        pad->analog_right_y = ((NUGENERICPAD *)g_nuPads)[port].analog_right_y;
        pad->analog_l1 = ((NUGENERICPAD *)g_nuPads)[port].analog_l1;
        pad->analog_l2 = ((NUGENERICPAD *)g_nuPads)[port].analog_l2;
        pad->analog_r1 = ((NUGENERICPAD *)g_nuPads)[port].analog_r1;
        pad->analog_r2 = ((NUGENERICPAD *)g_nuPads)[port].analog_r2;
        pad->digital_buttons = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons;
        pad->digital_buttons_pressed = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_pressed;
        pad->digital_buttons_released = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_released;
        pad->digital_buttons_prev = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_prev;
        pad->has_analog_buttons = ((NUGENERICPAD *)g_nuPads)[port].analog_button_flags;
        pad->deadzone = ((NUGENERICPAD *)g_nuPads)[port].deadzone;
        pad->digital_left_x = ((NUGENERICPAD *)g_nuPads)[port].digital_left_x;
        pad->digital_left_y = ((NUGENERICPAD *)g_nuPads)[port].digital_left_y;
        pad->digital_right_x = ((NUGENERICPAD *)g_nuPads)[port].digital_right_x;
        pad->digital_right_y = ((NUGENERICPAD *)g_nuPads)[port].digital_right_y;
        pad->left_x_normal = ((NUGENERICPAD *)g_nuPads)[port].left_x_normal;
        pad->left_y_normal = ((NUGENERICPAD *)g_nuPads)[port].left_y_normal;
        pad->left_x_unknown = ((NUGENERICPAD *)g_nuPads)[port].left_x_unknown;
        pad->left_y_unknown = ((NUGENERICPAD *)g_nuPads)[port].left_y_unknown;
        pad->left_x_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].left_x_unknown2;
        pad->left_y_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].left_y_unknown2;
        pad->right_x_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].right_x_unknown2;
        pad->right_y_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].right_y_unknown2;
        pad->right_x_normal = ((NUGENERICPAD *)g_nuPads)[port].right_x_normal;
        pad->right_y_normal = ((NUGENERICPAD *)g_nuPads)[port].right_y_normal;
        pad->right_x_unknown = ((NUGENERICPAD *)g_nuPads)[port].right_x_unknown;
        pad->right_y_unknown = ((NUGENERICPAD *)g_nuPads)[port].right_y_unknown;
        pad->analog_left_pad_left = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_left;
        pad->analog_left_pad_right = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_right;
        pad->analog_left_pad_up = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_up;
        pad->analog_left_pad_down = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_down;
        pad->unknown_b0 = ((NUGENERICPAD *)g_nuPads)[port].unknown_82;
        pad->unknown_b1 = ((NUGENERICPAD *)g_nuPads)[port].unknown_83;
        pad->is_valid = ((NUGENERICPAD *)g_nuPads)[port].is_valid;
        return pad->is_valid;
    }

    pad->is_valid = 0;
    pad->digital_buttons = 0;
    pad->digital_buttons_pressed = 0;
    pad->digital_buttons_released = 0;
    pad->digital_buttons_prev = 0;
    return 0;
}

int NuPadGetMaxGamePads(void) {
    return g_nuPadUnk9707bc;
}

void NuPadMapPortToPS2Port(int pad, int port) {
    if (g_nuPadUnkaedab0[pad].value >= 0) {
        g_nuPads[g_nuPadUnkaedab0[pad].value].i4 = -1;
    }
    g_nuPadUnkaedab0[pad].value = port;
    g_nuPads[port].i4 = pad;
    g_nuPads[port].i14 = 0;
}

void Unk0051a2f0(void);

void PcInput_EnableKeyboards(const i16 *data, i32 size);
i16 PlayerLastPort[8] = {-1, -1, -1, -1, -1, -1, -1, -1};

extern "C" void NuPadMapPlayerToPort(int player, int port) {
    if (port >= 0) {
        Unk0051a2f0();
        NuPadSetStatus(player, 0);
        NuPadMapPortToPS2Port(player, port);
        NuPadSetStatus(player, 1);
        PlayerLastPort[player] = port;
        PcInput_EnableKeyboards(PlayerLastPort, 8);
    } else {
        NuPadSetStatus(player, 0);
    }
}

int NuPadPortUsedByPlayer(int port) {
    int i;
    for (i = 0; i < 3; i++) {
        if (g_nuPadUnkaedab0[i].valid && g_nuPadUnkaedab0[i].value == port) {
            return 1;
        }
    }
    return 0;
}

void NuPadInitPS(NuPad *pad);

void NuPadInit(void) {
    int i;

    memset(g_nuPads, 0, sizeof(g_nuPads));
    for (i = 0; i < 16; i++) {
        g_nuPads[i].i4 = -1;
        NuPadInitPS(&g_nuPads[i]);
    }
    for (i = 0; i < 3; i++) {
        g_nuPadUnkaedab0[i].valid = 0;
        g_nuPadUnkaedab0[i].pad = -1;
        g_nuPadUnkaedab0[i].value = -1;
    }
    g_nuPadUnkb03840 = 0;
}

void NuPadSetDirectMappingState(int state) {
    g_nuPadUnkb0383c = state;
}

void NuPadRecordStart(void) {
    nuapi.pad_record.is_recording = 1;
}

void NuPadRecordPlay(NUGENERICPAD *pad) {
    VARIPTR *record_ptr;

    if (pad->is_valid && nuapi.pad_record.mode == 2 && (pad->digital_buttons & nuapi.pad_record.end_play_buttons) != 0) {
        nuapi.pad_record.mode = 0;
    }

    if (pad->is_valid && nuapi.pad_record.mode == 1 && (pad->digital_buttons & nuapi.pad_record.end_record_buttons) != 0) {
        nuapi.pad_record.should_end = 1;
    }

    record_ptr = (VARIPTR *)&nuapi.pad_record.record.f32_ptr;

    switch (nuapi.pad_record.mode) {
        case 1:
            *record_ptr->u32_ptr++ = pad->is_valid;
            if (pad->is_valid) {
                *record_ptr->u8_ptr++ = pad->analog_left_x;
                *record_ptr->u8_ptr++ = pad->analog_left_y;
                *record_ptr->u8_ptr++ = pad->analog_right_x;
                *record_ptr->u8_ptr++ = pad->analog_right_y;
                *record_ptr->u8_ptr++ = pad->analog_l1;
                *record_ptr->u8_ptr++ = pad->analog_l2;
                *record_ptr->u8_ptr++ = pad->analog_r1;
                *record_ptr->u8_ptr++ = pad->analog_r2;
                *record_ptr->u32_ptr++ = pad->digital_buttons;
            }
            break;
        case 2:
            pad->is_valid = *record_ptr->u32_ptr++;
            if (pad->is_valid) {
                pad->analog_left_x = *record_ptr->u8_ptr++;
                pad->analog_left_y = *record_ptr->u8_ptr++;
                pad->analog_right_x = *record_ptr->u8_ptr++;
                pad->analog_right_y = *record_ptr->u8_ptr++;
                pad->analog_l1 = *record_ptr->u8_ptr++;
                pad->analog_l2 = *record_ptr->u8_ptr++;
                pad->analog_r1 = *record_ptr->u8_ptr++;
                pad->analog_r2 = *record_ptr->u8_ptr++;
                pad->digital_buttons = *record_ptr->u32_ptr++;
            }
            break;
        default:
            break;
    }
}

void NuPadRecordSetPlayEndButtons(int buttons) {
    nuapi.pad_record.end_play_buttons = buttons;
}

void NuPadRecordSetRecordEndButtons(int buttons) {
    nuapi.pad_record.end_record_buttons = buttons;
}

void SavePadRecord(void) {
}

void SetPadRecPtr(void) {
}

void Unk_006ad350(void) {
}

// --- nuptrblock.cpp ---------------------------------------------------------

extern "C" void *NuPtrBlockFix(void *block) {
    unsigned int buf;
    unsigned int ptr;
    void *start;
    int count;
    int i;

    start = (char *)block + 4;
    buf = *(unsigned int *)block + (unsigned int)block;
    count = *(int *)buf;
    buf += 4;

    for (i = 0; i < count; i++) {
        ptr = *(unsigned int *)buf + buf;
        if (*(unsigned int *)ptr != 0) {
            *(unsigned int *)ptr = *(unsigned int *)ptr + ptr;
        }
        buf += 4;
    }

    return start;
}

void NuPtrBlockRelocate(void *block, unsigned int base) {
    unsigned int buf;
    unsigned int ptr;
    int count;
    int i;

    buf = *(unsigned int *)block + (unsigned int)block;
    count = *(int *)buf;
    buf += 4;

    for (i = 0; i < count; i++) {
        ptr = *(unsigned int *)buf + buf;
        if (*(unsigned int *)ptr != 0) {
            *(unsigned int *)ptr = *(unsigned int *)ptr + base;
        }
        buf += 4;
    }
}

// --- nuvideo.cpp (nuapi fields) ---------------------------------------------

float NuVideoGetRetraceRatePS(void);

void NuVideoSetSwapModePS(int mode);

int NuVideoSetSwapMode(int video_swap_mode) {
    int swap_mode = nuapi.video_swap_mode;
    nuapi.video_swap_mode = video_swap_mode;

    switch (video_swap_mode) {
        case 1:
            nuapi.fps = NuVideoGetRetraceRatePS();
            break;
        case 2:
            nuapi.fps = NuVideoGetRetraceRatePS();
            break;
        case 3:
            nuapi.fps = NuVideoGetRetraceRatePS() * 0.5f;
            break;
        case 4:
            nuapi.fps = NuVideoGetRetraceRatePS() * 0.5f;
            break;
        case 5:
            nuapi.fps = NuVideoGetRetraceRatePS();
            break;
        case 6:
            nuapi.fps = NuVideoGetRetraceRatePS() * 0.5f;
            break;
        default:
            break;
    }

    NuVideoSetSwapModePS(video_swap_mode);
    return swap_mode;
}

int NuVideoGetMode(void) {
    return nuapi.video_mode;
}

void NuVideoSetMode(int mode) {
    nuapi.video_mode = mode;
}

void NuVideoSetResolution(int width, int height) {
    nuapi.screen_width = width;
    nuapi.screen_height = height;
}

int NuVideoGetNativeFPS(void) {
    return (int)nuapi.fps;
}

// from lb1 nu2api/nucore/nuvideo.cpp
void NuVideoWaitForVSync(void) {
}

#include <stdlib.h>
#include "nu2api/nucore_pc_includes.h"

extern "C" i32 NuOnlineAchievementAchievedPS(...);
extern "C" i32 NuOnlineAchievementAchievedExPS(...);
extern "C" i32 NuOnlineHasPlayerDownloadedPS(...);
extern "C" i32 NuOnlineHasPlayerSignedInPS(...);
extern "C" i32 NuOnlineInitPS(...);

extern "C" i32 NuOnlineAchievementAchieved(i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
    return NuOnlineAchievementAchievedPS(achievement, callback);
}

extern "C" void Unk_006ad510(void) {
}

extern "C" i32 NuOnlineAchievementAchievedEx(i32 player, i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
    return NuOnlineAchievementAchievedExPS(player, achievement, callback);
}

extern "C" i32 Unk_006ad530(void) {
    return 0;
}

extern "C" i32 NuOnlineHasPlayerDownloaded(u32 argument) {
    return NuOnlineHasPlayerDownloadedPS(argument);
}

extern "C" i32 NuOnlineHasPlayerSignedIn(void) {
    return NuOnlineHasPlayerSignedInPS();
}

extern "C" void NuOnlineInit(void) {
    NuOnlineInitPS();
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetPresenceMode(int mode) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetPresenceModeEx(int player, int mode) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetDefaultPresenceMode(int mode) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetContext(int context, int value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetContextEx(int player, int context, int value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetDefaultContext(int context, int value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetProperty(int property, void *value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
extern "C" void NuOnlineSetPropertyEx(int player, int property, void *value) {
}

void NuLanguageSetPS(void);

void NuRegionSetPS(void);

int NuLanguageGet(void) {
    return nuapi.language;
}

void NuLanguageSet(int value) {
    nuapi.language = value;
    NuLanguageSetPS();
}

void NuLanguageInitPS(void);

int NuLanguageConsoleSelectable(int *available);

void NuLanguageInitFromConsole(int *available) {
    int i;

    nuapi.language = 2;
    nuapi.unk04 = 0;
    NuLanguageInitPS();
    if (nuapi.language == 2) {
        if (!available[2] && available[3]) {
            nuapi.language = 3;
            NuLanguageSetPS();
        }
    } else if (nuapi.language == 3) {
        if (!available[3] && available[2]) {
            nuapi.language = 2;
            NuLanguageSetPS();
        }
    }
    if (!available[nuapi.language]) {
        for (i = 0; i < 20; i++) {
            if (available[i]) {
                nuapi.language = i;
                NuLanguageSetPS();
                break;
            }
        }
    }
    NuLanguageConsoleSelectable(available);
}

int NuRegionGet(void) {
    return nuapi.unk04;
}

void NuRegionSet(int value) {
    nuapi.unk04 = value;
    NuRegionSetPS();
}

// --- nulanguage.cpp ---------------------------------------------------------

void NuLanguageInit(void) {
    nuapi.language = 2;
    nuapi.unk04 = 0;
    NuLanguageInitPS();
}

// nu2api/nucore/implode.cpp (saga): ImplodeError..ImplodeHufDecodeStart, Mac
// order.

// from saga nu2api/nucore/implode.cpp
void ImplodeError(char *msg, ...) {
    va_list args;
    va_start(args, msg);

    putc('\n', stderr);
    vfprintf(stderr, msg, args);
    putc('\n', stderr);

    exit(1);
}

static unsigned int getmasktbl[5] = {0, 0xff, 0xffff, 0xffffff, 0xffffffff};
unsigned char *implode_inbuffer;
unsigned char *implode_outbuffer;

// from saga nu2api/nucore/implode.cpp
int ImplodeGetI(void *buf, int size) {
    unsigned char *char_ptr;
    unsigned int buf_reversed;

    char_ptr = (unsigned char *)buf;
    buf_reversed = *char_ptr | *(char_ptr + 1) << 0x8 | *(char_ptr + 2) << 0x10 | *(char_ptr + 3) << 0x18;

    return buf_reversed & getmasktbl[size];
}

void *ImplodePutI(void *buf, unsigned int value, int size) {
    unsigned char *p = (unsigned char *)buf;
    for (; size != 0; size--) {
        *p++ = value;
        value >>= 8;
    }
    return buf;
}

unsigned char ImplodeGetByteFromMem(void) {
    return *implode_inbuffer++;
}

void ImplodePutByteToMem(unsigned char c) {
    *implode_outbuffer++ = c;
}

unsigned int implode_bitbuf;
static unsigned int subbitbuf;
static unsigned int bitcount;
unsigned int implode_compsize;

// from saga nu2api/nucore/implode.cpp
void ImplodeFillBuf(int count) {
    implode_bitbuf <<= count;

    while (count > bitcount) {
        implode_bitbuf |= subbitbuf << (count -= bitcount);

        if (implode_compsize != 0) {
            implode_compsize--;

            subbitbuf = ImplodeGetByteFromMem() & 0xff;
        } else {
            subbitbuf = 0;
        }

        bitcount = 8;
    }

    implode_bitbuf |= subbitbuf >> (bitcount -= count);
}

unsigned int ImplodeGetBits(int count) {
    unsigned int value;

    if (count == 0) {
        return 0;
    }

    value = implode_bitbuf >> (0x20u - count);

    ImplodeFillBuf(count);

    return value;
}

static int g_implodeUnk00af5100; // bytes left in implode_inbuffer
extern unsigned int implode_origsize;

// Reads up to size bytes from implode_inbuffer.
int ImplodeFReadMem(void *buf, int size) {
    int n = size;
    if (n >= g_implodeUnk00af5100) {
        n = g_implodeUnk00af5100;
    }
    memcpy(buf, implode_inbuffer, n);
    implode_inbuffer += n;
    implode_origsize += n;
    g_implodeUnk00af5100 -= n;
    return n;
}

void ImplodeInitGetBits(void) {
    implode_bitbuf = 0;
    subbitbuf = 0;
    bitcount = 0;

    ImplodeFillBuf(0x20);
}

static int gExplodeInitialised = 1;

void ExplodeExit(void) {
    if (gExplodeInitialised != 0) {
        gExplodeInitialised = 0;
    }
}

// from saga nu2api/nucore/implode.cpp
int ExplodeBufferSize(char *buf) {
    char magic[] = "LZ2K";

    for (int i = 0; i < 4; i++) {
        int does_not_match;
        if ((does_not_match = *(buf++) != magic[i])) {
            return 0;
        }
    }

    int size = ImplodeGetI(buf, sizeof(int));
    return size;
}

// from saga nu2api/nucore/implode.cpp
int ExplodeCompressedSize(char *buf) {
    char magic[] = "LZ2K";

    for (int i = 0; i < 4; i++) {
        int does_not_match;
        if ((does_not_match = *(buf++) != magic[i])) {
            return 0;
        }
    }

    buf += 4;
    int size = ImplodeGetI(buf, sizeof(int));
    if (size != 0) {
        size += 0xc;
    }

    return size;
}

static u16 offset_table[0x100];
static unsigned char offset_len[0x13];
u16 implode_left[0x3fb];
u16 implode_right[0x3fb];

// from saga nu2api/nucore/implode.cpp
unsigned int ImplodeDecodeOffset(void) {
    unsigned int offset;

    offset = offset_table[implode_bitbuf >> 0x18];
    if (offset >= 0xe) {
        unsigned int mask = 0x800000;

        do {
            if ((implode_bitbuf & mask) != 0) {
                offset = implode_right[offset];
            } else {
                offset = implode_left[offset];
            }
            mask >>= 1;
        } while (offset >= 0xe);
    }
    ImplodeFillBuf(offset_len[offset]);

    if (offset != 0) {
        offset = (1u << (offset - 1)) + ImplodeGetBits(offset - 1);
    }

    return offset;
}

static unsigned int blocksize;

void ImplodeHufDecodeStart(void) {
    ImplodeInitGetBits();

    blocksize = 0;
}

// from saga nu2api/nucore/implode.cpp
void ImplodeMakeTable(int size, unsigned char *len, int unknown, u16 *table) {
    u16 symbol_count[17];
    u16 masks[17];
    u16 offsets[18];
    unsigned int symbol;
    int shift;
    unsigned int length;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int unknown2;
    unsigned int unknown3;
    unsigned int unknown4;
    u16 *cursor;

    for (i = 1; i <= 0x10; i++) {
        symbol_count[i] = 0;
    }

    for (i = 0; i < size; i++) {
        symbol_count[len[i]]++;
    }

    offsets[1] = 0;

    for (i = 1; i <= 0x10; i++) {
        offsets[i + 1] = offsets[i] + (symbol_count[i] << (0x10 - i));
    }

    if (offsets[0x11] != 0) {
        ImplodeError("Bad table");
    }

    shift = 0x10 - unknown;

    for (i = 1; i <= unknown; i++) {
        offsets[i] >>= shift;
        masks[i] = 1 << (unknown - i);
    }

    for (; i <= 0x10; i++) {
        masks[i] = 1 << (0x10 - i);
    }

    i = offsets[unknown + 1] >> shift;
    if (i != 0) {
        for (j = 1 << unknown; i != j; i++) {
            table[i] = 0;
        }
    }

    unknown2 = size;
    unknown3 = 1 << (0xf - unknown);

    for (symbol = 0; symbol < size; symbol++) {
        if ((length = len[symbol]) == 0) {
            continue;
        }

        unknown4 = offsets[length] + masks[length];
        if (length <= unknown) {
            for (i = offsets[length]; i < unknown4; i++) {
                table[i] = symbol;
            }
        } else {
            j = offsets[length];
            cursor = table + (j >> shift);

            for (k = length - unknown; k != 0; k--) {
                if (*cursor == 0) {
                    implode_left[unknown2] = 0;
                    implode_right[unknown2] = implode_left[unknown2];
                    *cursor = unknown2;

                    unknown2++;
                }

                if ((j & unknown3) != 0) {
                    cursor = implode_right + *cursor;
                } else {
                    cursor = implode_left + *cursor;
                }

                j <<= 1;
            }

            *cursor = symbol;
        }

        offsets[length] = unknown4;
    }
}

// The encoder's Huffman tree builder: ar002's maketree.c (Okumura), with the
// make_len overflow message compiled out.

static int n;
static int heapsize;
static i16 heap[0x1fe + 1];
static u16 *freq;
static u16 *sortptr;
static u16 len_cnt[17];
static unsigned char *len;

static void count_len(int i) {
    static int depth = 0;

    if (i < n) {
        len_cnt[(depth < 16) ? depth : 16]++;
    } else {
        depth++;
        count_len(implode_left[i]);
        count_len(implode_right[i]);
        depth--;
    }
}

static void make_len(int root) {
    int i;
    int k;
    unsigned int cum;

    for (i = 0; i <= 16; i++) {
        len_cnt[i] = 0;
    }
    count_len(root);
    cum = 0;
    for (i = 16; i > 0; i--) {
        cum += len_cnt[i] << (16 - i);
    }
    while (cum != (1U << 16)) {
        len_cnt[16]--;
        for (i = 15; i > 0; i--) {
            if (len_cnt[i] != 0) {
                len_cnt[i]--;
                len_cnt[i + 1] += 2;
                break;
            }
        }
        cum--;
    }
    for (i = 16; i > 0; i--) {
        k = len_cnt[i];
        while (--k >= 0) {
            len[*sortptr++] = i;
        }
    }
}

static void downheap(int i) {
    int j;
    int k;

    k = heap[i];
    while ((j = 2 * i) <= heapsize) {
        if (j < heapsize && freq[heap[j]] > freq[heap[j + 1]]) {
            j++;
        }
        if (freq[k] <= freq[heap[j]]) {
            break;
        }
        heap[i] = heap[j];
        i = j;
    }
    heap[i] = k;
}

static void make_code(int n, unsigned char len[], u16 code[]) {
    int i;
    u16 start[18];

    start[1] = 0;
    for (i = 1; i <= 16; i++) {
        start[i + 1] = (start[i] + len_cnt[i]) << 1;
    }
    for (i = 0; i < n; i++) {
        code[i] = start[len[i]]++;
    }
}

int ImplodeMakeTree(int nparm, u16 freqparm[], unsigned char lenparm[], u16 codeparm[]) {
    int i;
    int j;
    int k;
    int avail;

    n = nparm;
    freq = freqparm;
    len = lenparm;
    avail = n;
    heapsize = 0;
    heap[1] = 0;
    for (i = 0; i < n; i++) {
        len[i] = 0;
        if (freq[i]) {
            heap[++heapsize] = i;
        }
    }
    if (heapsize < 2) {
        codeparm[heap[1]] = 0;
        return heap[1];
    }
    for (i = heapsize / 2; i >= 1; i--) {
        downheap(i);
    }
    sortptr = codeparm;
    do {
        i = heap[1];
        if (i < n) {
            *sortptr++ = i;
        }
        heap[1] = heap[heapsize--];
        downheap(1);
        j = heap[1];
        if (j < n) {
            *sortptr++ = j;
        }
        k = avail++;
        freq[k] = freq[i] + freq[j];
        heap[1] = k;
        downheap(1);
        implode_left[k] = i;
        implode_right[k] = j;
    } while (heapsize > 1);
    sortptr = codeparm;
    make_len(k);
    make_code(nparm, lenparm, codeparm);
    return k;
}

// The decoder's table readers (saga implode.cpp); they sit after the
// string/file code in the exe, inside the same nupad_gen.cpp TU span.

#define SELECT(dst, table, shift, count, initial_mask, len)                                                                                \
    {                                                                                                                                      \
        (dst) = (table)[implode_bitbuf >> shift];                                                                                          \
        if ((dst) >= (count)) {                                                                                                            \
            unsigned int mask = (initial_mask);                                                                                            \
            do {                                                                                                                           \
                if ((implode_bitbuf & mask) != 0)                                                                                          \
                    (dst) = implode_right[(dst)];                                                                                          \
                else                                                                                                                       \
                    (dst) = implode_left[(dst)];                                                                                           \
                mask >>= 1;                                                                                                                \
            } while ((dst) >= (count));                                                                                                    \
        }                                                                                                                                  \
        ImplodeFillBuf((len)[(dst)]);                                                                                                      \
    }
unsigned int implode_origsize;

u8 NuToLower(u8 c);

int g_nuPadUnk9707e8 = 1;
i16 g_nuPadUnkb0386c; // CurrentStringBank

NuPadUnk006ae2e0 *NuPadUnk006ae2e0::Clear() {
    b0 = 0;
    i4 = 0;
    i8 = 0;
    ic = 0;
    return this;
}

NuPadUnk006ae2e0::NuPadUnk006ae2e0(int size) {
    b0 = 0;
    ic = i4 = (int)new char[size];
    i8 = i4 + size;
}

// Mac VirtualStackAllocator::~VirtualStackAllocator.
NuPadUnk006ae2e0::~NuPadUnk006ae2e0() {
    if (b0 && ic) {
        delete (char *)ic;
    }
}

// NOLINTNEXTLINE(google-runtime-int)
void NuPadUnk006ae2e0::setExternalMemoryPool(void *pool, unsigned long size) {
    if (b0 && ic) {
        delete (char *)ic;
    }
    i4 = (int)pool;
    ic = (int)pool;
    b0 = 0;
    i8 = (int)pool + size;
}

// from saga-pc nu2api/nucore_includes.c
i32 NuStrCpyWC(char *dst, const char *src, const char *replacement) {
    i32 copied = 0;
    if (src == NULL) {
        *dst = '\0';
    } else {
        do {
            if (*src != '*') {
                *dst = *src;
                ++dst;
                ++copied;
            } else {
                const char *cursor = replacement;
                if (cursor != NULL) {
                    while (cursor != NULL && *cursor != '\0') {
                        *dst = *cursor;
                        ++dst;
                        ++cursor;
                        ++copied;
                    }
                }
            }
        } while (*src++ != '\0');
    }
    return copied;
}

// from saga-pc nu2api/nucore_includes.c
i32 NuStrNCpyW(NUWCHAR *dst, const NUWCHAR *src, i32 n) {
    i32 count = 0;

    if (src == NULL) {
        *dst = 0;
        return 0;
    }

    do {
        n--;
        if (n <= 0) {
            *dst = 0;
            count++;
            break;
        }

        *dst = *src;
        dst++;
        count++;
    } while (*src++ != 0);

    return count - 1;
}

NUWCHAR NuToUpperW(NUWCHAR c);

// from saga-pc nu2api/nucore_includes.c
void NuStrUprW(NUWCHAR *dst, const NUWCHAR *src) {
    while (*src != 0) {
        *dst = NuToUpperW(*src);
        ++dst;
        ++src;
    }
    *dst = *src;
}

// from saga nu2api/nucore/nustring_c.cpp
extern "C" f32 NuAToF(char *string) {
    f32 dividend = 0.0f;
    f32 divisor = 1.0f;

    char c = *string;
    string++;

    if (c == '-') {
        divisor = -1.0f;

        c = *string;
        string++;
    }

    while (c >= '0' && c <= '9') {
        dividend *= 10.0f;
        dividend += (f32)(c - 0x30);

        c = *string;
        string++;
    }

    if (c == '.') {
        c = *string;
        string++;

        while (c >= '0' && c <= '9') {
            divisor *= 10.0f;
            dividend *= 10.0f;
            dividend += (f32)(c - 0x30);

            c = *string;
            string++;
        }
    }

    return dividend / divisor;
}

extern "C" void NuStrCat(char *dst, const char *src) {
    while (*dst) {
        dst++;
    }
    if (src) {
        do {
            *dst = *src;
            dst++;
        } while (*src++);
    }
}

extern "C" int NuStrCpy(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

char *NuStrChr(char *s, char c) {
    for (; *s; s++) {
        if (*s == c) {
            return s;
        }
    }
    return 0;
}

extern "C" int NuStrLen(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

extern "C" int NuStrCmp(const char *a, const char *b) {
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

int NuStrNCmp(const char *a, const char *b, int n) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    if (n) {
        if (n == -1) {
            n = NuStrLen(a);
        } else if (n == -2) {
            n = NuStrLen(b);
        }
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
            n--;
        } while (ca && cb && n);
    }
    return 0;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrCpyW(u16 *dst, const u16 *src) {
    int count = 0;
    if (src == NULL) {
        *dst = 0;
    } else {
        do {
            *dst++ = *src;
            ++count;
        } while (*src++ != 0);
    }
    return count;
}

extern "C" int NuStrLenW(const u16 *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

extern "C" int NuAToI(const char *s) {
    int value = 0;
    int sign = 0;
    char c = *s++;
    if (c == '-') {
        c = *s;
        sign = -1;
        s++;
    }
    while (c >= '0' && c <= '9') {
        value = value * 10 + (c - '0');
        c = *s++;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

unsigned char NuToUpper(unsigned char c) {
    if ((unsigned char)(c - 'a') <= 'z' - 'a' || c >= 0xe0) {
        c -= 0x20;
    }
    return c;
}

void NuStringTableSetFormat(int value) {
    g_nuPadUnk9707e8 = value;
}

void NuStringTableSetBank(unsigned int value) {
    if (value <= 2) {
        g_nuPadUnkb0386c = (i16)value;
    }
}

extern NUSTRINGBANK StringBank[3];

int NuAsciiToUnicode(u16 *dst, const char *src);

#pragma auto_inline(off)

int NuAsciiToUnicode(u16 *dst, const char *src) {
    int n = 0;
    *dst = 0;
    if (src) {
        for (; src[n] != 0; n++) {
            dst[n] = (unsigned char)src[n];
        }
        dst[n] = 0;
    }
    return n;
}

#pragma auto_inline(on)

extern "C" unsigned char *NuUTF8CharFromUnicode(unsigned char *dst, u16 c) {
    if (c < 0x80) {
        *dst++ = (unsigned char)c;
    } else if (c < 0x800) {
        *dst++ = (unsigned char)(c >> 6) | 0xc0;
        *dst++ = (c & 0x3f) | 0x80;
    } else {
        *dst++ = (unsigned char)(c >> 12) | 0xe0;
        *dst++ = ((c >> 6) & 0x3f) | 0x80;
        *dst++ = (c & 0x3f) | 0x80;
    }
    return dst;
}

// --- more string helpers
// ------------------------------------------------------

// from saga-pc nu2api/nucore_includes.c
int NuStrNCat(char *dst, const char *src, int n) {
    int count;

    while (*dst != '\0') {
        dst++;
    }
    count = 0;

    if (src != NULL) {
        do {
            if (n == 0) {
                break;
            }
            *dst = *src;
            dst++;
            count++;
            n--;
        } while (*(src++) != '\0');
    }
    return count;
}

// from saga-pc nu2api/nucore_includes.c
extern "C" int NuStrNCpy(char *dst, const char *src, int n) {
    int count = 0;

    if (src == NULL) {
        *dst = '\0';
        return 0;
    }

    do {
        n--;
        if (n <= 0) {
            *dst = '\0';
            count++;
            break;
        }

        *dst = *src;
        dst++;
        count++;
    } while (*(src++) != '\0');

    return count - 1;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrLenU(u8 *str) {
    int offset = 0;
    int characters = 0;

    while (str[offset] != 0) {
        characters++;
        offset++;
        while (str[offset] >= 0x80 && str[offset] <= 0xbf) {
            offset++;
        }
    }
    return characters;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrFindPosU(u8 *text, int character_index) {
    int index = 0;
    int count = 0;
    if (character_index == 0) {
        return 0;
    }
    while (text[index] != 0) {
        index++;
        count++;
        while (text[index] >= 0x80 && text[index] <= 0xbf) {
            index++;
        }
        if (character_index == count) {
            break;
        }
    }
    return index;
}

void NuPadWStrCpyLower(u16 *dst, const u16 *src) {
    while (*src) {
        u16 c = *src;
        if ((u16)(c - 'A') <= 'Z' - 'A' || (u16)(c - 0xc0) <= 0x1f) {
            c += 0x20;
        }
        *dst++ = c;
        src++;
    }
    *dst = *src;
}

int NuVSPrintf(char *buf, const char *fmt, va_list args) {
    return vsprintf(buf, fmt, args);
}

extern "C" int NuSPrintf(char *buf, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    return NuStrLen(buf);
}

int NuIsAlNum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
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
            return 1;
        default:
            return 0;
    }
}

void NuUnicodeToUTF8(unsigned char *dst, const u16 *src) {
    if (!src) {
        return;
    }
    if (!dst) {
        return;
    }
    *dst = 0;
    while (*src) {
        if (*src < 0x80) {
            *dst++ = (unsigned char)*src;
        } else if (*src < 0x800) {
            *dst++ = ((*src >> 6) & 0x1f) | 0xc0;
            *dst++ = (*src & 0x3f) | 0x80;
        } else {
            *dst++ = ((*src >> 12) & 0xf) | 0xe0;
            *dst++ = ((*src >> 6) & 0x3f) | 0x80;
            *dst++ = (*src & 0x3f) | 0x80;
        }
        src++;
    }
    *dst = 0;
}

void NuUTF8ToUnicode(u16 *dst, unsigned char *src) {
    if (src == NULL) {
        return;
    }
    if (dst == NULL) {
        return;
    }
    *dst = 0;
    while (*src != 0) {
        if (*src < 0x80) {
            *dst = *src;
            ++src;
        } else if (*src < 0xe0) {
            *dst = (*src & 0x1f) << 6;
            ++src;
            *dst |= *src & 0x3f;
            ++src;
        } else if (*src < 0xf0) {
            *dst = (*src & 0x0f) << 12;
            ++src;
            *dst |= (*src & 0x3f) << 6;
            ++src;
            *dst |= *src & 0x3f;
            ++src;
        } else {
            *dst = '?';
            ++src;
        }
        ++dst;
    }
    *dst = 0;
}

unsigned char *NuUnicodeCharFromUTF8(u16 *dst, unsigned char *src) {
    u16 c[3];

    c[0] = *src++;
    if (c[0] < 0x80) {
        *dst = c[0];
    } else if ((c[0] & 0xe0) == 0xc0) {
        c[1] = *src++;
        *dst = ((c[0] & 0x1f) << 6) | (c[1] & 0x3f);
    } else if ((c[0] & 0xf0) == 0xe0) {
        c[1] = *src++;
        c[2] = *src++;
        *dst = (c[0] << 12) | ((c[1] & 0x3f) << 6) | (c[2] & 0x3f);
    }
    return src;
}

// from saga-pc nu2api/nucore_includes.c
void NuUnicodeToAscii(char *dst, const u16 *src) {
    i32 index = 0;

    if (src == NULL || dst == NULL) {
        return;
    }

    *dst = '\0';
    for (; src[index] != 0; index++) {
        if ((src[index] & 0xff00) != 0) {
            switch (src[index]) {
                case 0x2018:
                    dst[index] = (char)0x91;
                    break;
                case 0x2019:
                    dst[index] = (char)0x92;
                    break;
                case 0x2013:
                    dst[index] = (char)0x96;
                    break;
                case 0x2026:
                    dst[index] = (char)0x85;
                    break;
                case 0x2122:
                    dst[index] = (char)0x99;
                    break;
                default:
                    dst[index] = '?';
                    break;
            }
        } else {
            dst[index] = (char)src[index];
        }
    }
    dst[index] = '\0';
}

NUWCHAR NuToUpperW(NUWCHAR c) {
    if (c >= 0x61 && c <= 0x7a) {
        c -= 0x20;
    } else if (c > 0xdf && c < 0x100) {
        c -= 0x20;
    }

    return c;
}

NUWCHAR NuToLowerW(NUWCHAR c) {
    if (c >= 0x41 && c <= 0x5a) {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

void NuStrCatW(NUWCHAR *str, const NUWCHAR *ext) {
    while (*str != 0) {
        ++str;
    }
    if (ext != 0) {
        do {
            *str = *ext;
            ++str;
        } while (*ext++ != 0);
    }
}

int NuStrNCatW(NUWCHAR *str, const NUWCHAR *ext, int n) {
    while (*str != 0) {
        ++str;
    }
    int copied = 0;
    if (ext != 0) {
        do {
            if (n == 0) {
                break;
            }
            *str = *ext;
            ++str;
            ++copied;
            --n;
        } while (*ext++ != 0);
    }
    return copied;
}

NUWCHAR *NuStrChrW(NUWCHAR *str, NUWCHAR c) {
    while (*str != 0) {
        if (*str == c) {
            return str;
        }
        ++str;
    }
    return 0;
}

NUWCHAR *NuStrRChrW(NUWCHAR *str, NUWCHAR c) {
    NUWCHAR *cursor = str;
    while (*cursor != 0) {
        ++cursor;
    }
    while (cursor >= str) {
        if (*cursor == c) {
            return cursor;
        }
        --cursor;
    }
    return 0;
}

NUWCHAR *NuStrStrW(NUWCHAR *str, const NUWCHAR *sub) {
    while (*str != 0) {
        NUWCHAR *cursor = str;
        const NUWCHAR *match = sub;
        while (*match != 0) {
            if (*cursor == 0) {
                break;
            }
            if (*cursor != *match) {
                break;
            }
            ++cursor;
            ++match;
        }
        if (*match == 0) {
            return str;
        }
        ++str;
    }
    return 0;
}

int NuStrCmpW(const NUWCHAR *a, const NUWCHAR *b) {
    NUWCHAR ca;
    NUWCHAR cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        ++a;
        ++b;
    } while (ca != 0 && cb != 0);
    return 0;
}

int NuIsAl(char c) {
    switch (c) {
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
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
            return 1;
        default:
            return 0;
    }
}

extern "C" char *NuIToA(i32 value, char *buffer, i32 radix) {
    char reversed[33];
    char *digit = reversed;
    char *out = buffer;
    if (value < 0) {
        value = -value;
        *out++ = '-';
    }
    do {
        *digit++ = value % radix + '0';
        value /= radix;
    } while (value != 0);
    while (digit != reversed) {
        *out++ = *--digit;
    }
    *out++ = '\0';
    return buffer;
}

i32 NuStrToL(char *str, char **end, i32 radix) {
    i32 value = 0;
    i32 sign = 0;
    char c = *str++;
    while (c == ' ' || c == '\t') {
        c = *str++;
    }
    if (c == '-') {
        sign = -1;
        c = *str++;
    } else if (c == '+') {
        c = *str++;
    }
    if (radix == 0) {
        radix = 10;
        if (c == '0' && (*str == 'x' || *str == 'X')) {
            radix = 16;
            ++str;
            c = *str;
        }
    }
    while (1) {
        if (c >= '0' && c <= '9') {
            c -= '0';
        } else if (c >= 'A' && c <= 'Z') {
            c -= 'A' - 10;
        } else if (c >= 'a' && c <= 'z') {
            c -= 'a' - 10;
        } else {
            break;
        }
        if (c >= radix) {
            break;
        }
        value *= radix;
        value += c;
        c = *str++;
    }
    if (end != 0) {
        *end = str - 1;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

int NuIsAlW(NUWCHAR c) {
    switch (c) {
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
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
            return 1;
        default:
            return 0;
    }
}

NUWCHAR *NuIToAW(i32 value, NUWCHAR *buffer, i32 radix) {
    NUWCHAR reversed[33];
    NUWCHAR *digit = reversed;
    NUWCHAR *out = buffer;
    if (value < 0) {
        value = -value;
        *out++ = '-';
    }
    do {
        *digit++ = value % radix + '0';
        value /= radix;
    } while (value != 0);
    while (digit != reversed) {
        *out++ = *--digit;
    }
    *out++ = 0;
    return buffer;
}

f32 NuAToFW(const NUWCHAR *str) {
    f32 value = 0.0f;
    f32 divisor = 1.0f;
    NUWCHAR c = *str++;
    if (c == '-') {
        divisor = -1.0f;
        c = *str++;
    }
    while (c >= '0' && c <= '9') {
        value *= 10.0f;
        value += c - '0';
        c = *str++;
    }
    if (c == '.') {
        c = *str++;
        while (c >= '0' && c <= '9') {
            divisor *= 10.0f;
            value *= 10.0f;
            value += c - '0';
            c = *str++;
        }
    }
    return value / divisor;
}

i32 NuAToIW(const NUWCHAR *str) {
    i32 value = 0;
    i32 sign = 0;
    NUWCHAR c = *str++;
    if (c == '-') {
        sign = -1;
        c = *str++;
    }
    while (c >= '0' && c <= '9') {
        value = (value << 3) + (value << 1);
        value = value + c - '0';
        c = *str++;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

i32 NuStrToLW(NUWCHAR *str, NUWCHAR **end, i32 radix) {
    i32 value = 0;
    i32 sign = 0;
    NUWCHAR c = *str++;
    while (c == ' ' || c == '\t') {
        c = *str++;
    }
    if (c == '-') {
        sign = -1;
        c = *str++;
    } else if (c == '+') {
        c = *str++;
    }
    if (radix == 0) {
        radix = 10;
        if (c == '0' && (*str == 'x' || *str == 'X')) {
            radix = 16;
            ++str;
            c = *str;
        }
    }
    while (1) {
        if (c >= '0' && c <= '9') {
            c -= '0';
        } else if (c >= 'A' && c <= 'Z') {
            c -= 'A' - 10;
        } else if (c >= 'a' && c <= 'z') {
            c -= 'a' - 10;
        } else {
            break;
        }
        if (c >= radix) {
            break;
        }
        value *= radix;
        value += c;
        c = *str++;
    }
    if (end != 0) {
        *end = str - 1;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

i32 NuStrICmpW(NUWCHAR *a, NUWCHAR *b) {
    NUWCHAR a_cursor;
    NUWCHAR b_cursor;

    if (a == 0) {
        return -1;
    }

    if (b == 0) {
        return 1;
    }

    do {
        a_cursor = NuToUpperW(*a);
        b_cursor = NuToUpperW(*b);

        if (a_cursor > b_cursor) {
            return 1;
        }

        if (a_cursor < b_cursor) {
            return -1;
        }

        a++;
        b++;
    } while (a_cursor != '\0' && b_cursor != '\0');

    return 0;
}

i32 NuStrNCmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
    NUWCHAR ca;
    NUWCHAR cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == -1) {
        n = NuStrLenW(a);
    } else if (n == -2) {
        n = NuStrLenW(b);
    }
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        ++a;
        ++b;
        --n;
    } while (ca != 0 && cb != 0 && n != 0);
    return 0;
}

i32 NuStrNICmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
    NUWCHAR ca;
    NUWCHAR cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == -1) {
        n = NuStrLenW(a);
    } else if (n == -2) {
        n = NuStrLenW(b);
    }
    do {
        ca = NuToUpperW(*a);
        cb = NuToUpperW(*b);
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        ++a;
        ++b;
        --n;
    } while (ca != 0 && cb != 0 && n != 0);
    return 0;
}

// --- string table accessors (saga bodies; Mac order NuStringTableSetFormat,
// NuStringTableGetFormat, NuStringTableSetBank, NuStringTableUnload,
// NuStringTableGetById) -------------------------------------------------------

int NuStringTableGetFormat(void) {
    return g_nuPadUnk9707e8;
}

void NuStringTableUnload(void) {
    StringBank[g_nuPadUnkb0386c].strings = 0;
    StringBank[g_nuPadUnkb0386c].max_strings = 0;
    StringBank[g_nuPadUnkb0386c].string_count = 0;
}

NUWCHAR *NuStringTableGetById(int id) {
    unsigned int bank = 0;

    if ((unsigned int)id >= 0x1000000 && id != -1) {
        bank = (unsigned int)id >> 24;
        id &= 0xffffff;
    }
    if (bank >= 3) {
        return 0;
    }
    if (id < 0) {
        return 0;
    }
    if (id >= StringBank[bank].string_count) {
        return 0;
    }
    return StringBank[bank].strings[id].str_utf16;
}

void NuStrGetFilenameNoExt(char *dst, char *src, int size) {
    char *extension;
    char *separator;
    char *backslash;

    extension = NuStrRChr(src, '.');
    if (extension != NULL) {
        *extension = '\0';
    }
    separator = NuStrRChr(src, '/');
    backslash = NuStrRChr(src, '\\');
    if (backslash > separator) {
        separator = backslash;
    }
    if (separator != NULL) {
        separator++;
    } else {
        separator = src;
    }
    if (NuStrLen(separator) <= size) {
        NuStrCpy(dst, separator);
    }
    if (extension != NULL) {
        *extension = '.';
    }
}

void NuStrGetPath(char *dst, char *src) {
    char *separator = NuStrRChr(src, '/');
    char *backslash = NuStrRChr(src, '\\');
    if (backslash > separator) {
        separator = backslash;
    }
    if (separator == NULL) {
        *dst = 0;
    } else {
        int length = separator - src + 1;
        NuStrNCpy(dst, src, length);
    }
}

void NuStrGetExt(char *dst, char *src) {
    char *separator;
    char *extension = NuStrRChr(src, '.');
    separator = NuStrRChr(src, '/');
    char *backslash = NuStrRChr(src, '\\');
    if (backslash > separator) {
        separator = backslash;
    }
    if (extension == NULL || separator > extension) {
        *dst = 0;
    } else {
        char *end = src + NuStrLen(src);
        int length = end - extension;
        if (length == 0) {
            *dst = 0;
        } else {
            NuStrNCpy(dst, extension + 1, length);
        }
    }
}

void NuStrSubstituteString(char *dst, char *src, char *search, char *replacement) {
    int matched = 0;
    while (*src != 0) {
        while (search[matched] != 0) {
            if (NuToLower(src[matched]) != NuToLower(search[matched])) {
                matched = 0;
                break;
            }
            ++matched;
        }
        if (matched != 0) {
            src += matched;
            if (replacement != NULL) {
                matched = 0;
                while (replacement[matched] != 0) {
                    *dst = replacement[matched];
                    ++dst;
                    ++matched;
                }
            }
            matched = 0;
        } else {
            *dst = *src;
            ++dst;
            ++src;
        }
    }
    *dst = 0;
}

// --- bad word filter (saga nustring_c.cpp) ----------------------------------

static u16 bad_equiv[][2] = {{'a', '@'}, {'a', '4'}, {'e', '3'}, {'i', '1'}, {'l', '1'}, {'o', '0'}, {'t', '7'}, {0, 0}};
u16 *bad_fluff = (u16 *)L"!$%^&*()_+-={}[]@~#?<>,. ";
static NUWCHAR **BadWords;

static int NuStringCharEquiv(u16 a, u16 b) {
    int i = 0;
    if (a == b) {
        return 1;
    } else {
        while (bad_equiv[i][0] != 0) {
            if (bad_equiv[i][1] == a && bad_equiv[i][0] == b) {
                return 1;
            }
            if (bad_equiv[i][1] == b && bad_equiv[i][0] == a) {
                return 1;
            }
            i++;
        }
    }
    return 0;
}

static int NuStringIsFluff(u16 character) {
    int i = 0;
    while (bad_fluff[i] != 0) {
        if (bad_fluff[i] == character) {
            return 1;
        }
        i++;
    }
    return 0;
}

static u16 *NuStringBadSubString(const u16 *text, const u16 *word, int *length, int whole_word) {
    const u16 *cursor;
    const u16 *match;
    int boundary = 1;
    while (*text != 0) {
        cursor = text;
        match = word;
        if (boundary || !whole_word) {
            while (*match != 0) {
                if (*cursor == 0) {
                    break;
                }
                if (NuStringCharEquiv(*cursor, *match) == 0) {
                    break;
                }
                cursor++;
                while (*cursor != 0) {
                    if (!NuStringIsFluff(*cursor) && *cursor != *match) {
                        break;
                    }
                    cursor++;
                }
                match++;
            }
            if (*match == 0) {
                if (!whole_word || cursor[1] == 0 || NuStringIsFluff(cursor[1])) {
                    *length = cursor - text;
                    return (u16 *)text;
                }
            }
        }
        if (NuStringIsFluff(*text)) {
            boundary = 1;
        } else {
            boundary = 0;
        }
        text++;
    }
    return NULL;
}

int NuStringFilterBadWordsW(NUWCHAR *dest, NUWCHAR *source, NUWCHAR *replacement) {
    int i = 0;
    int changed = 0;
    int whole_word;
    NUWCHAR *word;
    NUWCHAR *match;
    int length;
    NUWCHAR lower[256];
    if (source != dest) {
        NuStrCpyW(dest, source);
    }
    NuPadWStrCpyLower(lower, dest);
    while (BadWords[i] != NULL) {
        if (BadWords[i][0] == '!') {
            word = BadWords[i] + 1;
            whole_word = 1;
        } else {
            word = BadWords[i];
            whole_word = 0;
        }
        match = NuStringBadSubString(lower, word, &length, whole_word);
        if (match != NULL) {
            NuStrCpyW(dest, replacement);
            changed = 1;
        }
        i++;
    }
    return changed;
}

int NuStringFilterBadWords(unsigned char *dest, unsigned char *source, unsigned char *replacement) {
    int changed;
    NUWCHAR text[128];
    NUWCHAR substitute[128];
    NuUTF8ToUnicode(text, source);
    NuUTF8ToUnicode(substitute, replacement);
    changed = NuStringFilterBadWordsW(text, text, substitute);
    NuUnicodeToUTF8(dest, text);
    return changed;
}

NUWCHAR *NuStrIStrW(NUWCHAR *str, const NUWCHAR *sub) {
    while (*str != 0) {
        NUWCHAR *cursor = str;
        const NUWCHAR *match = sub;
        while (*match != 0) {
            if (*cursor == 0) {
                break;
            }
            if (NuToUpperW(*cursor) != NuToUpperW(*match)) {
                break;
            }
            ++cursor;
            ++match;
        }
        if (*match == 0) {
            return str;
        }
        ++str;
    }
    return 0;
}

u8 NuToLower(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

extern "C" void *NuHeapAllocAlignedNamed(void *heap, u32 size, u32 alignment, char *name);

extern "C" void *NuHeapAlloc(void *heap, u32 size) {
    return NuHeapAllocAlignedNamed(heap, size, 4, NULL);
}

extern "C" void *NuHeapAllocNamed(void *heap, u32 size, char *name) {
    return NuHeapAllocAlignedNamed(heap, size, 4, name);
}

extern "C" void *NuAllocManagerAllocateAligned(void *heap, u32 size, u32 alignment) {
    return NuHeapAllocAlignedNamed(heap, size, alignment, NULL);
}

#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// Empty debug hook; the original's callers know it clobbers nothing, so it
// is defined (not inlined) in this TU.
static void NuFileError(...) {
}

void Unk_InlineUser_006a94f0(char *message) {
    NuFileError(message);
}

// Second empty debug hook (get_tok_rdpf's unknown-character report).
static void InitPadPlayRecord(...) {
}

typedef u16 NUWCHAR16;

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }

    if (buf[0] != '\0') {
        return NuAToF(buf);
    } else {
        return 0.0f;
    }
}

extern i32 old_line_pos;

void NuFParGetOptionalFloat(NUFPAR *parser, f32 *value) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }
    if (value != 0 && buf[0] != '\0') {
        *value = NuAToF(buf);
        if (*value == 0.0f) {
            parser->line_pos = old_line_pos;
        }
    }
}

void NuFParGetOptionalFloat2(NUFPAR *parser, f32 *value) {
    NuFParGetWord(parser);
    if (value != 0 && parser->word_buf[0] >= '0' && parser->word_buf[0] <= '9') {
        *value = NuAToF(parser->word_buf);
    } else {
        parser->line_pos = old_line_pos;
    }
}

void NuFParGetOptionalInt(NUFPAR *parser, i32 *value) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }
    if (value != 0 && buf[0] != '\0') {
        *value = NuAToI(buf);
        if (*value == 0) {
            parser->line_pos = old_line_pos;
        }
    }
}

struct numemblklink_s;

NUMEMBLK *NuMemBlkCreateEx(i32 element_size, i32 count, u32 alignment_mask, void *storage);

// from lb1 nu2api/nucore/numemblk_gen.cpp
NUMEMBLK *NuMemBlkCreateVari(i32 element_size, i32 count, u32 alignment_mask, VARIPTR *buffer) {
    NUMEMBLK *pool;

    buffer->addr = (buffer->addr + alignment_mask) & ~alignment_mask;
    pool = NuMemBlkCreateEx(element_size, count, alignment_mask, buffer->void_ptr);
    buffer->addr += NuMemBlkSize(element_size, count, alignment_mask);
    return pool;
}

extern unsigned int implode_bitbuf;

extern unsigned int subbitbuf;

extern unsigned int bitcount;

void ImplodeFillBuf(int count);

extern unsigned int blocksize;

extern int bytes_to_copy;

// from lb1 nu2api/nucore/implode_unk.cpp
static void decode_start(void) {
    ImplodeHufDecodeStart();
    bytes_to_copy = 0;
}

NuPadUnk006ae2e0::NuPadUnk006ae2e0(int start, int length) {
    i4 = start;
    ic = start;
    b0 = 0;
    i8 = start + length;
}

// pool[1] is the caller's allocation cursor (pool[0] unknown).
void NuPadUnk006ae2e0::SetPool(int *pool, int size) {
    int align = size < 0x10 ? size : 0x10;
    int start = (pool[1] + align - 1) & ~(align - 1);
    pool[1] = start + size;
    setExternalMemoryPool((void *)start, size);
}

NuPadUnk006ae2e0::NuPadUnk006ae2e0(int *pool, int size) {
    b0 = 0;
    i4 = 0;
    i8 = 0;
    ic = 0;
    SetPool(pool, size);
}

extern NUWCHAR *NuBlankString;

int NuStringTableGetIdByName(char *name) {
    int j;
    int i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < StringBank[i].string_count; j++) {
            if (StringBank[i].strings[j].id != NULL && StringBank[i].strings[j].str_utf16 != NULL) {
                if (NuStrICmp(StringBank[i].strings[j].id, name) == 0) {
                    return j + (i << 24);
                }
            }
        }
    }

    return -1;
}

NUWCHAR *NuStringTableGetByName(char *name) {
    int j;
    int i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < StringBank[i].string_count; j++) {
            if (StringBank[i].strings[j].id != 0 && StringBank[i].strings[j].str_utf16 != 0) {
                if (NuStrICmp(StringBank[i].strings[j].id, name) == 0) {
                    return StringBank[i].strings[j].str_utf16;
                }
            }
        }
    }

    return NuBlankString;
}

i32 Unk_006b3960(void) {
    return 0;
}

char *NuStrRChr(char *s, char c);

int NuSPrintfW(NUWCHAR *dest, NUWCHAR *format, ...) {
    int length = 0;
    va_list args;
    char ascii_format[256];
    char text[256];
    NuUnicodeToAscii(ascii_format, format);
    va_start(args, format);
    vsprintf(text, ascii_format, args);
    va_end(args);
    NuAsciiToUnicode(dest, text);
    return NuStrLenW(dest);
}

char *NuStrStr(char *haystack, const char *needle);

NuFileUnkafaff0 memfiles[20];
NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];

int Unklb1x006d3060(int file);

__int64 NuFileOpenSize(int id) {
    if (id >= 0x1000) {
        return 0;
    }
    if (id >= 0x800) {
        NuFileUnkae4ed0 *e = &g_nuFileUnkae4ed0[id - 0x800];
        if (e->i28) {
            return e->i1c;
        }
        return e->i18;
    }
    if (id >= 0x400) {
        return memfiles[id - 0x400].end - memfiles[id - 0x400].start;
    }
    return file_info[id - 1].file_len;
}

__int64 NuMemFilePos(int id) {
    if (id >= 0x800) {
        NuFileUnkae4ed0 *e = &g_nuFileUnkae4ed0[id - 0x800];
        return e->i10 - e->i8;
    }
    id -= 0x400;
    return memfiles[id].i8 - memfiles[id].start;
}

void NuFileUnk006b02c0(int id) {
    if (id >= 0x800) {
        NuFileUnkae4ed0 *e = &g_nuFileUnkae4ed0[id - 0x800];
        int i = e->i20;
        if (i >= 0) {
            e->p0[i * 4 + 0xd] = -1;
        }
        e->i24 = 0;
        return;
    }
    memfiles[id - 0x400].i10 = 0;
}

extern char *iop_image_name;

void NuFileSetCurrentSysDirectory(char *path) {
    char *source;
    char *dest;
    char *separator = "\\";
    if (*path != '\0') {
        NuStrCpy(g_unk00970768->sys_dir, path);
        NuStrCat(g_unk00970768->sys_dir, separator);
    } else {
        NuStrCpy(g_unk00970768->sys_dir, "sys");
        source = iop_image_name + 5;
        dest = g_unk00970768->sys_dir + strlen(g_unk00970768->sys_dir);
        while (*source != '.') {
            *dest = *source;
            ++dest;
            ++source;
        }
        *dest++ = '\\';
        *dest = '\0';
    }
    NuFileUpCase(g_unk00970768, g_unk00970768->sys_dir);
}

void NuFileGetCurrentDllPath(char *dest) {
    NuStrCpy(dest, g_unk00970768->root);
    NuStrCat(dest, g_unk00970768->dll_dir);
    NuFileUpCase(g_unk00970768, dest + NuStrLen(g_unk00970768->root));
}

void NuFileSetCurrentDllDirectory(char *path) {
    char *separator = "\\";
    if (*path != '\0') {
        NuStrCpy(g_unk00970768->dll_dir, path);
        NuStrCat(g_unk00970768->dll_dir, separator);
    } else {
        g_unk00970768->dll_dir[0] = '\0';
    }
}

int NuFileAppendPath(char *dest, char *path, char *name) {
    NuStrCpy(dest, path);
    int length = strlen(dest);
    char *end = dest + length;
    // The original reads past the terminator before writing the separator.
    if (*end++ != '\\' && *end++ != '/') {
        *end++ = '\\';
    }
    NuStrCpy(end, name);
    return NuStrLen(dest);
}

int NuFileExtractFilename(char *dest, char *path) {
    char *start = strrchr(path, '\\');
    char *slash = strrchr(path, '/');
    if (slash > start) {
        start = slash;
    }
    if (start != NULL) {
        ++start;
    } else {
        start = path;
    }
    NuStrCpy(dest, start);
    return NuStrLen(dest);
}

int NuFileExtractExt(char *dest, char *path) {
    char *start = strrchr(path, '.');
    if (start != NULL) {
        ++start;
    } else {
        start = path;
    }
    NuStrCpy(dest, start);
    return NuStrLen(dest);
}

__int64 NuFilePos(int file);

int NuFileEOF(int file) {
    __int64 position = NuFilePos(file);
    __int64 size = NuFileOpenSize(file);
    return position >= size;
}

int NuFileWrite(int file, void *data, int size);

int NuFileAlign(int file, int mask) {
    char pad = (char)0xfe;
    int count = 0;
    __int64 pos = NuFilePos(file);
    __int64 m = mask;
    while ((pos & m) != 0) {
        pos++;
        count++;
        NuFileWrite(file, &pad, 1);
    }
    return count;
}

void FixFilenamePath(char *path) {
    char *p;
    char *q;

    while (NuStrStr(path, "../") == path || NuStrStr(path, "..\\") == path) {
        path += NuStrLen("../");
    }
    for (;;) {
        p = NuStrStr(path, "../");
        if (p == NULL) {
            p = NuStrStr(path, "..\\");
            if (p == NULL) {
                return;
            }
        }
        q = p - 1;
        if (*q == '\\' || *q == '/') {
            q--;
        }
        while (*q != '\\' && *q != '/' && q > path) {
            q--;
        }
        q[1] = '\0';
        NuStrCat(path, p + 3);
    }
}

NUFILEDEVICE *AddDevice(NUFILEDEVICE *device) {
    devices[numdevices] = *device;
    NuStrCpy(devices[numdevices].app_dir, g_unk00970768->app_dir);
    NuStrCpy(devices[numdevices].sys_dir, g_unk00970768->sys_dir);
    NuStrCpy(devices[numdevices].dll_dir, g_unk00970768->dll_dir);
    ++numdevices;
    return &devices[numdevices - 1];
}

extern "C" void NuFileGetAppDirectory(char *dest) {
    NuStrCpy(dest, g_unk00970768->app_dir);
}

extern "C" void NuFileSetAppDirectory(char *path) {
    int length;
    char separator[2] = "\\";
    if (*path != '\0') {
        length = NuStrCpy(g_unk00970768->app_dir, path);
        if (length != 0 && path[length - 1] != '\\' && path[length - 1] != '/') {
            separator[0] = g_unk00970768->separator;
            NuStrCat(g_unk00970768->app_dir, separator);
        }
    } else {
        g_unk00970768->app_dir[0] = '\0';
    }
}

int NuStrICmpWC(char *pattern, char *text, char *wildcard) {
    int index;
    char a;
    char b;
    int suffix_length;
    int text_length;
    int wildcard_length;
    if (pattern == NULL) {
        return -1;
    }
    if (text == NULL) {
        return 1;
    }
    while (*pattern != '\0' && *pattern != '*') {
        a = NuToUpper((unsigned char)*pattern);
        b = NuToUpper((unsigned char)*text);
        if (a > b) {
            return 1;
        }
        if (a < b) {
            return -1;
        }
        ++pattern;
        ++text;
    }
    if (*pattern == '*') {
        ++pattern;
        suffix_length = NuStrLen(pattern);
        text_length = NuStrLen(text);
        wildcard_length = text_length - suffix_length;
        if (wildcard_length < 0) {
            return 1;
        }
        if (wildcard != NULL) {
            for (index = 0; index < wildcard_length; ++index) {
                wildcard[index] = text[index];
            }
            wildcard[index] = '\0';
        }
        text += text_length - suffix_length;
    } else if (wildcard != NULL) {
        *wildcard = '\0';
    }
    while (*pattern) {
        a = *pattern;
        if ((unsigned char)a >= 'a' && (unsigned char)a <= 'z') {
            a -= 0x20;
        } else if ((unsigned char)a >= 0xe0) {
            a -= 0x20;
        }
        b = *text;
        if ((unsigned char)b >= 'a' && (unsigned char)b <= 'z') {
            b -= 0x20;
        } else if ((unsigned char)b >= 0xe0) {
            b -= 0x20;
        }
        if (a > b) {
            return 1;
        }
        if (a < b) {
            return -1;
        }
        ++pattern;
        ++text;
    }
    return 0;
}

// from saga-pc src/nu2api/nucore_includes.c
char *NuStrIStr(char *text, char *substring) {
    char *start;
    char *candidate;
    char *pattern;
    u8 text_upper;
    u8 pattern_upper;

    while (*text != '\0') {
        start = text;
        candidate = text;
        pattern = substring;
        while (*pattern != '\0') {
            if (*candidate == '\0') {
                break;
            }
            text_upper = (u8)*candidate;
            if (text_upper >= 'a' && text_upper <= 'z') {
                text_upper -= 0x20;
            } else if (text_upper >= 0xe0) {
                text_upper -= 0x20;
            }
            pattern_upper = (u8)*pattern;
            if (pattern_upper >= 'a' && pattern_upper <= 'z') {
                pattern_upper -= 0x20;
            } else if (pattern_upper >= 0xe0) {
                pattern_upper -= 0x20;
            }
            if (text_upper != pattern_upper) {
                break;
            }
            candidate++;
            pattern++;
        }
        if (*pattern == '\0') {
            return start;
        }
        text++;
    }
    return NULL;
}

int g_nuStrUnkb03844;

// Debug counter of exact string matches (name unknown, no callers).
void NuStrUnk006b31c0(const char *a, const char *b) {
    if (NuStrCmp(a, b) == 0) {
        g_nuStrUnkb03844++;
    }
}

int NuStrICmp(const char *a, const char *b) {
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
        if (NU_IS_LOWER(ca)) {
            ca -= 0x20;
        }
        cb = *b;
        if (NU_IS_LOWER(cb)) {
            cb -= 0x20;
        }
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

extern "C" int NuStrNICmp(const char *a, const char *b, int n) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    if (n) {
        if (n == -1) {
            n = NuStrLen(a);
        } else if (n == -2) {
            n = NuStrLen(b);
        }
        do {
            ca = *a;
            if (NU_IS_LOWER(ca)) {
                ca -= 0x20;
            }
            cb = *b;
            if (NU_IS_LOWER(cb)) {
                cb -= 0x20;
            }
            if (ca > cb) {
                return 1;
            }
            if (ca < cb) {
                return -1;
            }
            a++;
            b++;
            n--;
        } while (ca && cb && n);
    }
    return 0;
}

void NuStrUpr(char *dst, const char *src) {
    char c;
    while ((c = *src) != 0) {
        if (NU_IS_LOWER(c)) {
            c -= 0x20;
        }
        src++;
        *dst++ = c;
    }
    *dst = *src;
}

int NuHexStringToI(char *string) {
    int value = 0;
    for (; *string != 0; string++) {
        value <<= 4;
        char c = *string;
        if (NU_IS_LOWER(c)) {
            c -= 0x20;
        }
        int upper = (unsigned char)c;
        if (upper <= '9' && upper >= '0') {
            value |= upper - 0x30;
        } else if (upper <= 'F' && upper >= 'A') {
            value |= upper - 0x37;
        } else {
            return 0;
        }
    }
    return value;
}

int NuStringTok(char *str, ...) {
    char *token;
    int value;
    va_list args;
    va_start(args, str);
    do {
        token = va_arg(args, char *);
        value = va_arg(args, int);
        if (token != NULL) {
            if (NuStrICmp(str, token) == 0) {
                break;
            }
        }
    } while (token != NULL);
    va_end(args);
    return value;
}

void NuStrToLower(char *str) {
    char *cursor = str;
    while (*cursor != 0) {
        *cursor = NuToLower(*cursor);
        ++cursor;
    }
}

void NuStrLwr(char *dst, const char *src) {
    char c;
    while ((c = *src) != 0) {
        if (NU_IS_UPPER(c)) {
            c += 0x20;
        }
        src++;
        *dst++ = c;
    }
    *dst = *src;
}

static int num_extensions;
extern int g_unk00970750;

int IsUnk00920825Set(void);

static int MatchExtension(char *extension, char *path_end, int path_len) {
    while (*extension != '\0') {
        --path_end;
        if (path_len == 0) {
            return 0;
        }
        char c = *path_end;
        if (NU_IS_UPPER(c)) {
            c += 0x20;
        }
        if (*extension != c) {
            return 0;
        }
        ++extension;
        --path_len;
    }
    return 1;
}

static void AddExtension(char *extension, int type, int platform) {
    FILEEXTINFO *next = &extensions[num_extensions];
    int len = NuStrLen(extension);
    next->len = len;
    char *ext = next->extension;
    while (len != 0) {
        len--;
        *ext = extension[len];
        ext++;
    }
    *ext = '\0';
    next->type = type;
    next->platform = platform;
    num_extensions++;
}

extern "C" void NuFileExtInitEx(int flags) {
    memset(extensions, 0, sizeof(extensions));
    num_extensions = 0;
    if (flags != 0) {
        flags = g_unk00970750;
    }
    AddExtension("_360.an3", 0, 6);
    AddExtension(".cbs", 1, 6);
    AddExtension("_360.ghg", 2, 6);
    AddExtension("_360.gsc", 3, 6);
    AddExtension("_360.tex", 4, 6);
    AddExtension("_360.cu2", 5, 6);
    AddExtension(".wavx", 6, 6);
    AddExtension(".wavm", 7, 6);
    AddExtension(".wmv", 8, 6);
    AddExtension("_ps3.an3", 0, 5);
    AddExtension(".cbs", 1, 5);
    AddExtension("_ps3.ghg", 2, 5);
    AddExtension("_ps3.gsc", 3, 5);
    AddExtension("_ps3.tex", 4, 5);
    AddExtension("_ps3.cu2", 5, 5);
    AddExtension(".msf", 6, 5);
    AddExtension(".mib", 7, 5);
    AddExtension(".pam", 8, 5);
    if (flags & 1) {
        AddExtension("_lr_pc.an3", 0, 4);
    } else {
        AddExtension("_pc.an3", 0, 4);
    }
    if (flags & 2) {
        AddExtension("_lr_pc.cu2", 5, 4);
    } else {
        AddExtension("_pc.cu2", 5, 4);
    }
    if (flags & 4) {
        AddExtension("_lr_pc.gsc", 3, 4);
    } else {
        AddExtension("_pc.gsc", 3, 4);
    }
    if (flags & 8) {
        AddExtension("_lr_pc.ghg", 2, 4);
    } else {
        AddExtension("_pc.ghg", 2, 4);
    }
    AddExtension(".bsa", 1, 4);
    AddExtension("_pc.dds", 4, 4);
    AddExtension(".wav", 6, 4);
    AddExtension(".mib", 7, 4);
    AddExtension(".bik", 8, 4);
    AddExtension("_ngc.an3", 0, 7);
    AddExtension(".cbs", 1, 7);
    AddExtension("_wii.ghg", 2, 7);
    AddExtension("_wii.gsc", 3, 7);
    AddExtension("_wii.tex", 4, 7);
    AddExtension("_ngc.cu2", 5, 7);
    AddExtension(".dsp", 6, 7);
    AddExtension(".gcm", 7, 7);
    AddExtension(".h4m", 8, 7);
    AddExtension("_xbx.an3", 0, 1);
    AddExtension(".bsa", 1, 1);
    AddExtension(".hx2", 2, 1);
    AddExtension(".nx2", 3, 1);
    AddExtension(".dds", 4, 1);
    AddExtension(".cu2", 5, 1);
    AddExtension(".wavx", 6, 1);
    AddExtension(".wavm", 7, 1);
    AddExtension(".wmv", 8, 1);
    AddExtension("_psp.an3", 0, 3);
    AddExtension(".bsa", 1, 3);
    AddExtension("_psp.ghg", 2, 3);
    AddExtension("_psp.gsc", 3, 3);
    AddExtension("_psp.tex", 4, 3);
    AddExtension("_psp.cu2", 5, 3);
    AddExtension(".vag", 6, 3);
    AddExtension(".at3", 7, 3);
    AddExtension(".pss", 8, 3);
    AddExtension("_ps2.an3", 0, 0);
    AddExtension(".bsa", 1, 0);
    AddExtension(".ghg", 2, 0);
    AddExtension(".gsc", 3, 0);
    AddExtension(".pnt", 4, 0);
    AddExtension("_ps2.cu2", 5, 0);
    AddExtension(".vag", 6, 0);
    AddExtension(".mib", 7, 0);
    AddExtension(".pss", 8, 0);
    AddExtension(".an3", 0, -1);
    AddExtension(".ca3", 0, -1);
    AddExtension(".cu2", 5, -1);
    AddExtension(".cc2", 5, -1);
    AddExtension(".hgo", 2, -1);
    AddExtension(".nus", 3, -1);
    AddExtension(".rcu", 5, -1);
    AddExtension(".ran", 0, -1);
}

extern "C" void NuFileExtInit(void) {
    NuFileExtInitEx(IsUnk00920825Set() == 0);
}

static FILEEXTINFO *NuFileExtGetInfo(char *path, int path_len) {
    if (path_len == 0) {
        path_len = NuStrLen(path);
    }
    char *path_end = path + path_len;
    FILEEXTINFO *info = extensions;
    while (info->extension[0] != '\0') {
        if (MatchExtension(info->extension, path_end, path_len) != 0) {
            return info;
        }
        ++info;
    }
    return 0;
}

extern "C" int NuFileExtGetType(char *path, int path_len) {
    FILEEXTINFO *info = NuFileExtGetInfo(path, path_len);
    if (info != 0) {
        return info->type;
    }
    return -1;
}

extern "C" int NuFileExtConvert(char *dest, char *path) {
    int path_len = NuStrCpy(dest, path);
    FILEEXTINFO *source = NuFileExtGetInfo(path, path_len);
    if (source != 0) {
        int source_type = source->type;
        if (source->platform == 4) {
            return 1;
        }
        FILEEXTINFO *target;
        for (target = extensions; target != 0; target++) {
            if (target->platform == 4 && target->type == source_type) {
                char *out = &dest[path_len - source->len];
                char *ext = &target->extension[target->len - 1];
                int i;
                for (i = 0; i < target->len; i++) {
                    *out++ = *ext--;
                }
                *out = '\0';
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int NuFileExtRemove(char *dest, char *path) {
    int length = NuStrCpy(dest, path);
    FILEEXTINFO *info = NuFileExtGetInfo(path, length);
    if (info != 0) {
        dest[length - info->len] = '\0';
        return info->type;
    }
    return -1;
}

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

int Unk006d2fe0(int file, int offset, int whence);

// from lb1 nu2api/nucore/nufile_gen.cpp
__int64 NuFilePos(int file) {
    __int64 pos;

    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFilePos(file);
    }
    file -= 1;
    FILEINFO *info = &file_info[file];
    if (info->use_buf != 0) {
        return info->pos;
    }
    pos = NuPSFileLSeek(file, 0, 1);
    while (pos < 0) {
        pos = NuPSFileLSeek(file, 0, 1);
    }
    return pos;
}

void NuPSFileInitDevices(int device_id, int reboot_iop, int eject);
int file_criticalsection;
static char read_buffer[0x8000];
static volatile int read_buffer_size;
static volatile int read_buffer_decoded_size;

extern "C" int NuFileRead(int file, void *buf, int size);

int ExplodeBufferSize(char *buf);

int ExplodeCompressedSize(char *buf);

void NuDatFileDecodeNext(void) {
    char char_buf[12];

    NuFileRead(unpack_file_odi->dat_file, char_buf, 0xc);
    read_buffer_decoded_size = ExplodeBufferSize(char_buf);
    read_buffer_size = ExplodeCompressedSize(char_buf) - 0xc;
    NuFileRead(unpack_file_odi->dat_file, read_buffer, read_buffer_size);
    unpack_file_info->i10 += read_buffer_size + 0xc;
    unpack_file_odi->pos = unpack_file_info->i10;
}

int NuFileInitEx(int device_id, int reboot_iop, int eject) {
    NuPSFileInitDevices(device_id, reboot_iop, eject);
    memset(memfiles, 0, 0x190);
    memset(g_nuFileUnkae4ed0, 0, 0x3c0);
    file_criticalsection = NuThreadCreateCriticalSection();
    NuFileExtInit();
    NuDatFileDecodeInit();
    return device_id;
}

void NuFileInit(int device_id) {
    NuFileInitEx(device_id, 1, 0);
}

extern int g_nuFileUnk0b038a4;

struct NuFileUnk0b00878 {
    int i0;
    int i4;
    int i8;
    int ic;
};

extern NuFileUnk0b00878 g_nuFileUnk0b00878[256];
void NuFileUnk006b02c0(int id);
void Unk006a94f0(...);

// from lb1 nu2api/nucore/nufile_gen.cpp
void NuFileClose(int file) {
    FILEINFO *info;

    if (file >= 0x1000) {
        return;
    }
    if (file >= 0x400) {
        NuFileUnk006b02c0(file);
        return;
    }
    file -= 1;
    while (NuPSFileClose(file) < 0) {
        Unk006a94f0();
    }
    info = &file_info[file];
    if (info->buf != 0) {
        info->buf->file_info = 0;
    }
    memset(info, 0, sizeof(FILEINFO));
}

static NuFileAddress *addr_ref;
static NuFileAddress *addr_pos;
static int pos_count;
static int ref_count;

void NuFileWriteAddress(int file, void *address) {
    static int pad;
    if (address != NULL) {
        addr_ref[ref_count].address = address;
        addr_ref[ref_count].position = NuFilePos(file);
        ++ref_count;
    }
    NuFileWrite(file, &pad, 4);
}

void NuFileSetAddress(int file, void *address) {
    int index;
    if (address != NULL) {
        for (index = 0; index < pos_count; ++index) {
            if (addr_pos[index].address == address) {
                break;
            }
        }
        if (index == pos_count) {
            ++pos_count;
        }
        addr_pos[index].address = address;
        addr_pos[index].position = NuFilePos(file);
    }
}

// from lb1 nu2api/nucore/nucore_includes.cpp
void NuFilePatchAddress(int file) {
    int ref;
    int pos;
    __int64 offset;
    for (ref = 0; ref < ref_count; ++ref) {
        for (pos = 0; pos < pos_count; ++pos) {
            if (addr_ref[ref].address == addr_pos[pos].address) {
                offset = addr_pos[pos].position - addr_ref[ref].position;
                NuFileSeek(file, addr_ref[ref].position, 0);
                NuFileWrite(file, &offset, 4);
            }
        }
    }
    NuFileSeek(file, 0, 2);
}

int NuFParGetWordW(NUFPAR *parser) {
    u16 *line = (u16 *)parser->line_buf;
    u16 *word = (u16 *)parser->word_buf;
    int len = 0;
    int in_quoted_text = 0;
    u16 c;

    old_line_pos = parser->line_pos;
    while (line[CLAMP_WIDE_LINE(parser->line_pos)] != 0) {
        c = line[parser->line_pos];
        if (parser->separator_tokens != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_tokens, c) != NULL) {
                if (len == 0) {
                    word[len] = c;
                    len++;
                    parser->line_pos++;
                }
                word[CLAMP_WIDE_WORD(len)] = '\0';
                return len;
            }
        }
        if (parser->separator_list != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_list, c) != NULL) {
                c = ' ';
            }
        }
        switch (c & 0xff) {
            case ' ':
            case ',':
            case '\t':
                if (!in_quoted_text) {
                    if (len != 0) {
                        word[CLAMP_WIDE_WORD(len)] = '\0';
                        return len;
                    }
                    break;
                }
            default:
                if (c == '"') {
                    if (in_quoted_text && line[parser->line_pos + 1] == '"') {
                        word[CLAMP_WIDE_WORD(len)] = c;
                        len++;
                        parser->line_pos++;
                    } else {
                        in_quoted_text = 1 - in_quoted_text;
                    }
                } else {
                    word[CLAMP_WIDE_WORD(len)] = c;
                    len++;
                }
                break;
        }
        parser->line_pos++;
    }
    word[CLAMP_WIDE_WORD(len)] = '\0';
    return len;
}

extern "C" int NuFParGetWord(NUFPAR *parser) {
    int len;
    int in_quoted_text;
    int found_quotes = 0;

    if (parser->is_utf16) {
        return NuFParGetWordW(parser);
    }
    len = 0;
    in_quoted_text = 0;
    old_line_pos = parser->line_pos;
    while (parser->line_buf[CLAMP_LINE(parser->line_pos)] != 0) {
        char c = parser->line_buf[parser->line_pos];

        if (parser->separator_tokens != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_tokens, c) != NULL) {
                if (len == 0) {
                    parser->word_buf[len] = c;
                    len++;
                    parser->line_pos++;
                }
                parser->word_buf[CLAMP_WORD(len)] = '\0';
                return len;
            }
        }
        if (parser->separator_list != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_list, c) != NULL) {
                c = ' ';
            }
        }
        switch (c) {
            case ' ':
            case ',':
            case '\t':
                if (!in_quoted_text) {
                    if (len != 0) {
                        parser->word_buf[CLAMP_WORD(len)] = '\0';
                        return len;
                    }
                    break;
                }
            default:
                if (c == '"') {
                    if (in_quoted_text && len == 0) {
                        parser->word_buf[0] = ' ';
                        len = 1;
                    }
                    in_quoted_text = 1 - in_quoted_text;
                    found_quotes = 1;
                } else {
                    parser->word_buf[CLAMP_WORD(len)] = c;
                    len++;
                }
                break;
        }
        parser->line_pos++;
        if (found_quotes && in_quoted_text == 0 && len == 0) {
            break;
        }
    }
    parser->word_buf[CLAMP_WORD(len)] = '\0';
    return len;
}

int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string) {
    char platform_ext[64];
    char *end;
    char *period;
    char *sep;
    char *win_sep;
    int len;
    int ext_len;

    if (dst == NULL || src == NULL || ext == NULL || *src == '\0' || dst_size == 0) {
        return 0;
    }
    len = NuStrLen(src);
    end = src + len;
    if (end[-1] == '\\' || end[-1] == '/') {
        return 0;
    }
    NuStrCpy(platform_ext, "PC");
    NuStrCat(platform_ext, ".");
    NuStrCat(platform_ext, ext);
    ext_len = NuStrLen(platform_ext);
    if (len > ext_len && NuStrNICmp(end - ext_len, platform_ext, ext_len) == 0) {
        NuStrCpy(dst, src);
        return 1;
    }
    NuStrCpy(dst, src);
    period = NuStrRChr(dst, '.');
    sep = NuStrRChr(dst, '/');
    win_sep = NuStrRChr(dst, '\\');
    if (win_sep > sep) {
        sep = win_sep;
    }
    if (sep >= period) {
        NuStrCat(dst, "_");
        if (platform_string != NULL) {
            NuStrCat(dst, platform_string);
        } else {
            NuStrCat(dst, "PC");
        }
        NuStrCat(dst, ".");
        NuStrCat(dst, ext);
    } else {
        *period = '\0';
        NuStrCat(period, "_");
        if (platform_string != NULL) {
            NuStrCat(period, platform_string);
        } else {
            NuStrCat(period, "PC");
        }
        NuStrCat(period, ".");
        NuStrCat(period, ext);
    }
    return 1;
}

int NuStrFixExt(char *dst, char *src, char *ext, int dst_size) {
    return NuStrFixExtPlatform(dst, src, ext, dst_size, NULL);
}

extern int datsys_offset;

__int64 NuDatCalcPos(NUDATHDR *header, int index);

int NuDatFileGetFreeHandleIX(NUDATHDR *hdr, int info_idx);

// from lb1 nu2api/nucore/nufile_gen.cpp
void NuDatClose(NUDATHDR *header) {
    for (int index = 0; index < 8; ++index) {
        if (header->open_files[index].dat_file != 0) {
            NuFileClose(header->open_files[index].dat_file);
        }
        if (header->open_files[index].info_idx >= 0) {
            ((NuFileUnk0ae3f80 *)&g_nuFileUnkae4ed0)[header->open_files[index].info_idx].i24 = 0;
        }
    }
    if (header->unknown != 0) {
        NuFree(header, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xd91);
    }
}

int NuFileWriteInt(int file, int value);

int g_unk00970750 = -1;
char *iop_image_name = "ioprp300.img";

extern struct nudev_s g_unk00970980;

NUFILEDEVICE *g_unk00970768 = (NUFILEDEVICE *)&g_unk00970980;
char *g_unk0097076c = "PC";
NUWCHAR *NuBlankString = (NUWCHAR *)" ";

// Multi-character token list (double-NUL terminated), set by
// NuRDPSetMultiCharTokens.
extern char *rdp_multichar_tokens;

static int GetMultiCharToken(char *s);

static void get_tok_rdpf(RDPFCTXT *ctx) {
    char var_name_buf[256];
    float multiplier;
    int var_name_pos;
    int len;

    while (1) {
        if (ctx->buf[ctx->pos] == '\0') {
            ctx->cur_tok = 6;
            return;
        }
        if (ctx->buf[ctx->pos] == ' ') {
            ctx->buf[ctx->pos]++;
            continue;
        }
        if (ctx->buf[ctx->pos] == '\t') {
            ctx->buf[ctx->pos]++;
            continue;
        }
        break;
    }

    switch (ctx->buf[ctx->pos]) {
        case ';':
            ctx->cur_tok = 6;
            break;
        case '+':
            ctx->cur_tok = 0;
            ctx->pos++;
            break;
        case '-':
            ctx->cur_tok = 1;
            ctx->pos++;
            break;
        case '*':
            ctx->cur_tok = 2;
            ctx->pos++;
            break;
        case '/':
            ctx->cur_tok = 3;
            ctx->pos++;
            break;
        case '(':
            ctx->cur_tok = 4;
            ctx->pos++;
            break;
        case ')':
            ctx->cur_tok = 5;
            ctx->pos++;
            break;
        case '.':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            ctx->cur_tok = 7;
            ctx->cur_val = 0.0f;
            multiplier = 0.0f;
            while (isnumordot(ctx->buf[ctx->pos])) {
                if (ctx->buf[ctx->pos] == '.') {
                    if (multiplier != 0.0f) {
                        NuFileError();
                    }
                    multiplier = 0.1f;
                } else if (multiplier != 0.0f) {
                    ctx->cur_val += (float)(ctx->buf[ctx->pos] - 0x30) * multiplier;
                    multiplier /= 10.0f;
                } else {
                    ctx->cur_val *= 10.0f;
                    ctx->cur_val += (float)(ctx->buf[ctx->pos] - 0x30);
                }
                ctx->pos++;
            }
            break;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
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
            var_name_pos = 0;
            while (1) {
                len = GetMultiCharToken(&ctx->buf[ctx->pos]);
                if (len != 0) {
                    NuStrNCpy(&var_name_buf[var_name_pos], &ctx->buf[ctx->pos], len + 1);
                    ctx->pos += len;
                    var_name_pos += len;
                } else if (NuIsAlNum(ctx->buf[ctx->pos])) {
                    var_name_buf[var_name_pos] = ctx->buf[ctx->pos];
                    ctx->pos++;
                    var_name_pos++;
                } else {
                    break;
                }
            }
            var_name_buf[var_name_pos] = '\0';
            if (ctx->get_var_fn == NULL) {
                NuFileError(var_name_buf);
            }
            ctx->cur_tok = 7;
            ctx->cur_val = 0.0f;
            ctx->get_var_fn(var_name_buf, &ctx->cur_val, NULL);
            return;
        default:
            InitPadPlayRecord(ctx->buf);
            break;
    }
}

// Length of the multi-character token that s starts with, or 0.
static int GetMultiCharToken(char *s) {
    char *tok = rdp_multichar_tokens;

    while (*tok) {
        int len = NuStrLen(tok);
        if (NuStrNCmp(tok, s, len) == 0) {
            return len;
        }
        tok += NuStrLen(tok) + 1;
    }
    return 0;
}

static float f_expr(RDPFCTXT *ctx);

static float prim_rdpf(RDPFCTXT *ctx) {
    float expr;

    switch (ctx->cur_tok) {
        case 8:
            NuFileError();
        case 7:
            get_tok_rdpf(ctx);
            return ctx->cur_val;
        case 1:
            get_tok_rdpf(ctx);
            return -prim_rdpf(ctx);
        case 4:
            get_tok_rdpf(ctx);
            expr = f_expr(ctx);
            if (ctx->cur_tok != 5) {
                NuFileError();
            }
            get_tok_rdpf(ctx);
            return expr;
        case 6:
            return 1.0f;
        default:
            NuFileError();
            return 0.0f;
    }
}

static float term_rdpf(RDPFCTXT *ctx) {
    float term = prim_rdpf(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 2:
                get_tok_rdpf(ctx);
                term *= prim_rdpf(ctx);
                break;
            case 3:
                get_tok_rdpf(ctx);
                term /= prim_rdpf(ctx);
                break;
            default:
                return term;
        }
    }
}

static float f_expr(RDPFCTXT *ctx) {
    float expr = term_rdpf(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 0:
                get_tok_rdpf(ctx);
                expr += term_rdpf(ctx);
                break;
            case 1:
                get_tok_rdpf(ctx);
                expr -= term_rdpf(ctx);
                break;
            default:
                return expr;
        }
    }
}

float NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn) {
    RDPFCTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = get_var_fn;
    get_tok_rdpf(&ctx);
    return f_expr(&ctx);
}

float NuRDPF(char *input) {
    return NuRDPFVar(input, NULL);
}

// Relocates a memory file's self-relative pointer table in place and returns
// its data (Mac name unknown).
void *NuMemFileUnk006b2110(int file) {
    char *p;
    void *data;
    int n;
    int *slot;
    int i;

    p = (char *)memfiles[file - 0x400].i8;
    data = p + 4;
    p += *(int *)p;
    n = *(int *)p;
    p += 4;
    for (i = 0; i < n; i++) {
        slot = (int *)(p + *(int *)p);
        if (*slot != 0) {
            *slot += (int)slot;
        }
        p += 4;
    }
    return data;
}

static int ishexnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return 1;
        default:
            return 0;
    }
}

static int hexcodetoint(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return c - 0x30;
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return c - 0x57;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return c - 0x37;
        default:
            return 0;
    }
}

static int isnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return 1;
        default:
            return 0;
    }
}

f32 NuTimeSeconds(NUTIME *t);
extern void NuTimeGetTicksPS(u32 *low, u32 *high);

static void NuTimeGetChecked(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
    if (t->high < 0) {
        NuFileError();
    }
}

static void NuTimeSubInl(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

extern i32 g_unk00b03880;
extern volatile i32 g_unk009d0c24;

void NuFrameLimitUnk006b2150(void) {
    i32 frames;
    NUTIME cur;
    NUTIME delta;
    f32 secs;
    f32 per;
    f32 base;

    switch (nuapi.video_swap_mode) {
        case 1:
            frames = 0;
            break;
        case 5:
            frames = 1;
            break;
        case 6:
            frames = 2;
            break;
        default:
            NuFileError();
            break;
    }
    base = 1.0f / nuapi.fps;
    per = base * frames;
    if (g_unk00b03880 == 0 || g_unk009d0c24 - nuapi.unk50 < frames) {
        if (g_unk009d0c24 - nuapi.unk50 < frames) {
            while (g_unk009d0c24 - nuapi.unk50 < frames) {
            }
        }
    } else {
        NuTimeGetChecked(&cur);
        NuTimeSubInl(&delta, &cur, &nuapi.time);
        secs = NuTimeSeconds(&delta);
        if (secs > per * (1.0 - 0.1f) && secs < per * (1.0 + 0.1f)) {
            while (NuTimeSeconds(&delta) < per * (1.0 + 0.1f)) {
                NuTimeSeconds(&delta);
                NuTimeGetChecked(&cur);
                NuTimeSubInl(&delta, &cur, &nuapi.time);
            }
        }
    }
    nuapi.unk50 = g_unk009d0c24;
}

static void get_tok_rdpi(RDPICTXT *ctx) {
    char variable[256];
    int length;
    nurdpgetvarfn *get_variable;

    for (;;) {
        if (ctx->buf[ctx->pos] == '\0') {
            ctx->cur_tok = 7;
            return;
        }
        if (ctx->buf[ctx->pos] != ' ' && ctx->buf[ctx->pos] != '\t') {
            break;
        }
        // The original increments the whitespace byte, not the position.
        ctx->buf[ctx->pos]++;
    }

    switch (ctx->buf[ctx->pos]) {
        case ';':
            ctx->cur_tok = 7;
            return;
        case '+':
            ctx->cur_tok = 0;
            ctx->pos++;
            return;
        case '-':
            ctx->cur_tok = 1;
            ctx->pos++;
            return;
        case '*':
            ctx->cur_tok = 2;
            ctx->pos++;
            return;
        case '/':
            ctx->cur_tok = 3;
            ctx->pos++;
            return;
        case '%':
            ctx->cur_tok = 4;
            ctx->pos++;
            return;
        case '(':
            ctx->cur_tok = 5;
            ctx->pos++;
            return;
        case ')':
            ctx->cur_tok = 6;
            ctx->pos++;
            return;
        case '|':
            ctx->cur_tok = 9;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '|') {
                ctx->cur_tok = 13;
                ctx->pos++;
            }
            return;
        case '&':
            ctx->cur_tok = 10;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '&') {
                ctx->cur_tok = 14;
                ctx->pos++;
            }
            return;
        case '=':
            ctx->cur_tok = 16;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
            }
            return;
        case '>':
            ctx->cur_tok = 19;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
                ctx->cur_tok = 21;
            }
            return;
        case '<':
            ctx->cur_tok = 18;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
                ctx->cur_tok = 20;
            }
            return;
        case '^':
            ctx->cur_tok = 12;
            ctx->pos++;
            return;
        case '!':
            ctx->cur_tok = 15;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->cur_tok = 17;
                ctx->pos++;
            }
            return;
        case '~':
            ctx->cur_tok = 11;
            ctx->pos++;
            return;
        case '$':
            ctx->pos++;
            ctx->cur_tok = 8;
            ctx->cur_val = 0;
            while (ishexnum(ctx->buf[ctx->pos])) {
                ctx->cur_val *= 16;
                ctx->cur_val += hexcodetoint(ctx->buf[ctx->pos]);
                ctx->pos++;
            }
            return;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            ctx->cur_tok = 8;
            ctx->cur_val = 0;
            while (isnum(ctx->buf[ctx->pos])) {
                ctx->cur_val *= 10;
                ctx->cur_val += ctx->buf[ctx->pos] - '0';
                ctx->pos++;
            }
            return;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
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
            length = 0;
            while (NuIsAlNum(ctx->buf[ctx->pos])) {
                variable[length++] = ctx->buf[ctx->pos++];
            }
            variable[length] = '\0';
            get_variable = ctx->get_var_fn;
            if (get_variable == 0) {
                NuFileError(variable);
            }
            ctx->cur_val = 0;
            ctx->cur_tok = 8;
            get_variable(variable, 0, &ctx->cur_val);
            return;
        default:
            return;
    }
}

static int i_expr(RDPICTXT *ctx);

static int prim(RDPICTXT *ctx) {
    int expr;

    switch (ctx->cur_tok) {
        case 8:
            get_tok_rdpi(ctx);
            return ctx->cur_val;
        case 1:
            get_tok_rdpi(ctx);
            return -prim(ctx);
        case 11:
            get_tok_rdpi(ctx);
            return ~prim(ctx);
        case 15:
            get_tok_rdpi(ctx);
            return !prim(ctx);
        case 5:
            get_tok_rdpi(ctx);
            expr = i_expr(ctx);
            if (ctx->cur_tok != 6) {
                NuFileError();
            }
            get_tok_rdpi(ctx);
            return expr;
        case 7:
            return 1;
        default:
            NuFileError();
            return 0;
    }
}

static int term(RDPICTXT *ctx) {
    int term = prim(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 2:
                get_tok_rdpi(ctx);
                term *= prim(ctx);
                break;
            case 3:
                get_tok_rdpi(ctx);
                term /= prim(ctx);
                break;
            case 4:
                get_tok_rdpi(ctx);
                term %= prim(ctx);
                break;
            case 16:
                get_tok_rdpi(ctx);
                term = term == prim(ctx);
                break;
            case 17:
                get_tok_rdpi(ctx);
                term = term != prim(ctx);
                break;
            case 18:
                get_tok_rdpi(ctx);
                term = term < prim(ctx);
                break;
            case 19:
                get_tok_rdpi(ctx);
                term = term > prim(ctx);
                break;
            case 20:
                get_tok_rdpi(ctx);
                term = term <= prim(ctx);
                break;
            case 21:
                get_tok_rdpi(ctx);
                term = term >= prim(ctx);
                break;
            default:
                return term;
        }
    }
}

static int i_expr(RDPICTXT *ctx) {
    int rhs;
    int expr = term(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 0:
                get_tok_rdpi(ctx);
                expr += term(ctx);
                break;
            case 1:
                get_tok_rdpi(ctx);
                expr -= term(ctx);
                break;
            case 10:
                get_tok_rdpi(ctx);
                expr &= term(ctx);
                break;
            case 9:
                get_tok_rdpi(ctx);
                expr |= term(ctx);
                break;
            case 12:
                get_tok_rdpi(ctx);
                expr ^= term(ctx);
                break;
            case 14:
                get_tok_rdpi(ctx);
                rhs = term(ctx);
                expr = expr != 0 && rhs != 0;
                break;
            case 13:
                get_tok_rdpi(ctx);
                rhs = term(ctx);
                expr = expr != 0 || rhs != 0;
                break;
            default:
                return expr;
        }
    }
}

int NuRDPIVar(char *input, nurdpgetvarfn *get_var_fn) {
    RDPICTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = get_var_fn;
    get_tok_rdpi(&ctx);
    return i_expr(&ctx);
}

int NuRDPI(char *input) {
    RDPICTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = 0;
    get_tok_rdpi(&ctx);
    return i_expr(&ctx);
}

// from lb1 nu2api/nucore/implode_unk.cpp
extern u16 offset_table[0x100];
extern unsigned char offset_len[0x13];
extern u16 implode_left[0x3fb], implode_right[0x3fb];
void ImplodeMakeTable(int size, unsigned char *lengths, int bits, u16 *table);

#define SELECT(dst, table, shift, count, initial_mask, len)                                                                                \
    {                                                                                                                                      \
        (dst) = (table)[implode_bitbuf >> shift];                                                                                          \
        if ((dst) >= (count)) {                                                                                                            \
            unsigned int mask = (initial_mask);                                                                                            \
            do {                                                                                                                           \
                if ((implode_bitbuf & mask) != 0)                                                                                          \
                    (dst) = implode_right[(dst)];                                                                                          \
                else                                                                                                                       \
                    (dst) = implode_left[(dst)];                                                                                           \
                mask >>= 1;                                                                                                                \
            } while ((dst) >= (count));                                                                                                    \
        }                                                                                                                                  \
        ImplodeFillBuf((len)[(dst)]);                                                                                                      \
    }

static u16 literal_table[0x1000];
static unsigned char literal_len[0x1fe];

void read_offset_len(int table_size, int bit_count, int zero_value) {
    int n;
    int i;
    int value;

    n = ImplodeGetBits(bit_count);
    if (n == 0) {
        value = ImplodeGetBits(bit_count);
        for (i = 0; i < table_size; i++) {
            offset_len[i] = 0;
        }
        for (i = 0; i < 0x100; i++) {
            offset_table[i] = value;
        }
        return;
    }

    i = 0;
    while (i < n) {
        value = implode_bitbuf >> 0x1d;
        if (value == 7) {
            for (unsigned int k = 0x10000000; (implode_bitbuf & k) != 0; k >>= 1, value++) {
            }
        }
        ImplodeFillBuf(value < 7 ? 3 : value - 3);
        offset_len[i] = value;
        i++;
        if (i == zero_value) {
            value = ImplodeGetBits(2);
            while (--value >= 0) {
                offset_len[i] = 0;
                i++;
            }
        }
    }
    for (; i < table_size; i++) {
        offset_len[i] = 0;
    }
    ImplodeMakeTable(table_size, offset_len, 8, offset_table);
}

void read_literal_len(void) {
    int n;
    int i;
    int value;

    n = ImplodeGetBits(9);
    if (n == 0) {
        value = ImplodeGetBits(9);
        for (i = 0; i < (int)sizeof(literal_len); i++) {
            literal_len[i] = 0;
        }
        for (i = 0; i < 0x1000; i++) {
            literal_table[i] = value;
        }
        return;
    }

    i = 0;
    while (i < n) {
        SELECT(value, offset_table, 0x18, 0x13, 0x800000, offset_len);
        if (value <= 2) {
            if (value == 0) {
                value = 1;
            } else if (value == 1) {
                value = ImplodeGetBits(4) + 0x3;
            } else {
                value = ImplodeGetBits(9) + 0x14;
            }
            while (--value >= 0) {
                literal_len[i] = 0;
                i++;
            }
        } else {
            literal_len[i] = value - 2;
            i++;
        }
    }
    for (; i < (int)sizeof(literal_len); i++) {
        literal_len[i] = 0;
    }
    ImplodeMakeTable(sizeof(literal_len), literal_len, 0xc, literal_table);
}

unsigned int ImplodeDecodeC(void) {
    unsigned int value;

    if (blocksize == 0) {
        blocksize = ImplodeGetBits(0x10);
        read_offset_len(0x13, 5, 3);
        read_literal_len();
        read_offset_len(0xe, 4, -1);
    }
    blocksize--;
    SELECT(value, literal_table, 0x14, 0x1fe, 0x80000, literal_len);
    return value;
}

#undef SELECT

extern "C" i32 NuFParGetInt(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }

    if (buf[0] != '\0') {
        if (buf[0] == '$') {
            return NuHexStringToI(buf + 1);
        } else if (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X')) {
            return NuHexStringToI(buf + 2);
        } else {
            return NuAToI(buf);
        }
    } else {
        return 0;
    }
}

int NuFParGetIntRDP(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
    } else {
        NuStrCpy(buf, parser->word_buf);
    }
    if (buf[0] != '\0') {
        return NuRDPI(buf);
    }
    return 0;
}

extern "C" float NuFParGetFloatRDP(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
    } else {
        NuStrCpy(buf, parser->word_buf);
    }
    if (buf[0] != '\0') {
        return NuRDPF(buf);
    }
    return 0.0f;
}

void NuFileEndBlkRead(int file) {
    int index = --nufile_blkcnt;
    __int64 position = NuFilePos(file);
    if (position != nufile_blkinfo[index].position + nufile_blkinfo[index].size) {
        NuFileSeek(file, nufile_blkinfo[index].position + nufile_blkinfo[index].size, 0);
    }
}

static NuFileWriteBlock nufile_wblkinfo[1024];
static int wblkcnt = 1;
static int iff_padsize = 16;

void NuFileBeginBlkWrite(int file, int tag, int negative_size) {
    int index = wblkcnt++;
    nufile_wblkinfo[index].position = NuFilePos(file);
    nufile_wblkinfo[index].tag = tag;
    nufile_wblkinfo[index].size_sign = negative_size == 1 ? -1 : 1;
    NuFileWriteInt(file, tag);
    NuFileWriteInt(file, tag);
}

void NuFileEndBlkWrite(int file) {
    __int64 position;
    int index;
    int padding;
    int size;
    int zero = 0;

    index = --wblkcnt;
    position = NuFilePos(file);
    size = position - nufile_wblkinfo[index].position;
    padding = iff_padsize - size % iff_padsize;
    if (padding != iff_padsize) {
        position += padding;
        size = size + padding;
        NuFileWrite(file, &zero, padding);
    }
    if (nufile_wblkinfo[index].size_sign < 0) {
        size = -size;
    }
    NuFileSeek(file, nufile_wblkinfo[index].position + 4, 0);
    NuFileWrite(file, &size, 4);
    NuFileSeek(file, position, 0);
}

i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf);

i32 NuFilePakCondense(void *hdr_ptr) {
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    VARIPTR buf;
    i32 size;
    i32 removed;

    if (hdr->item_count == 0) {
        return 0;
    }
    buf.addr = (u32)hdr + GetItems(hdr)->data_offset;
    NuFilePakCondenseTo(hdr, &buf);
    size = buf.addr - (u32)hdr;
    removed = hdr->file_size - size;
    hdr->file_size = size;
    return removed;
}

extern "C" i32 NuFilePakGetItem(void *hdr_ptr, char *item_name) {
    char buf[256];
    NUFILEPAKITEM *items;
    NUFILEPAKHDR *hdr;
    i32 j;
    u32 i;

    hdr = (NUFILEPAKHDR *)hdr_ptr;
    NuStrCpy(buf, item_name);
    for (j = 0; j < NuStrLen(item_name); j++) {
        if (buf[j] == '/') {
            buf[j] = '\\';
        } else if (buf[j] == '\\') {
            buf[j] = '/';
        }
    }
    fpk_err = 0;
    items = GetItems(hdr);
    for (i = 0; i < hdr->item_count; i++) {
        if (NuStrICmp((char *)hdr + items[i].name_offset, item_name) == 0) {
            if (items[i].attr.removed) {
                return 0;
            }
            return i + 1;
        }
        if (NuStrICmp((char *)hdr + items[i].name_offset, buf) == 0) {
            if (items[i].attr.removed) {
                return 0;
            }
            return i + 1;
        }
    }
    return 0;
}

typedef i32 NUFILE;

struct numemfile_s {
    char *buffer;
    char *end;
    char *ptr;
    i32 mode;
    i32 used;
};

typedef void nufpcomfn(NUFPAR *parser);

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

typedef struct nufpcomjump_s {
    char *fn_name;
    nufpcomctxfn *fn;
} NUFPCOMJUMP;

// The same table as the context-less parser reads it.
typedef struct nufpcomjmp_noctx_s {
    char *fn_name;
    nufpcomfn *fn;
} NUFPCOMJMP;

// NuStrCpy (nucore/nupad_gen.cpp), which the original inlines here.
static __forceinline i32 NuStrCpyInline(char *dst, const char *src) {
    char *dst_start = dst;

    if (src != 0) {
        while (*src != '\0') {
            *dst = *src;
            dst++;
            src++;
        }
    }

    *dst = '\0';
    return dst - dst_start;
}

extern nufpcomfn *fnInterpreterError;

extern "C" i32 NuFParInterpretWord(NUFPAR *parser) {
    char buffer[64];
    i32 index;
    NUFPCOMJMP *commands;

    if (parser->is_utf16 != 0) {
        NuUnicodeToAscii(buffer, (NUWCHAR16 *)parser->word_buf);
    } else {
        NuStrCpyInline(buffer, parser->word_buf);
    }
    if (buffer[0] == '\0') {
        return 0;
    }
    if (buffer[0] == ';') {
        return 0;
    }

    if (parser->command_pos >= 0) {
        commands = (NUFPCOMJMP *)parser->jump_ctx[parser->command_pos];
        for (index = 0; commands[index].fn_name != 0; index++) {
            if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                commands[index].fn(parser);
                return 1;
            }
        }
        if (parser->jump_ctx2[parser->command_pos] != 0) {
            commands = (NUFPCOMJMP *)parser->jump_ctx2[parser->command_pos];
            for (index = 0; commands[index].fn_name != 0; index++) {
                if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                    commands[index].fn(parser);
                    return 1;
                }
            }
        }
    }

    if (fnInterpreterError != 0) {
        fnInterpreterError(parser);
    }
    return 0;
}

extern "C" i32 NuFParInterpretWordCTX(NUFPAR *parser, void *ctx) {
    char buffer[64];
    i32 index;
    NUFPCOMJUMP *commands;

    if (parser->is_utf16 != 0) {
        NuUnicodeToAscii(buffer, (NUWCHAR16 *)parser->word_buf);
    } else {
        NuStrCpyInline(buffer, parser->word_buf);
    }
    if (buffer[0] == '\0') {
        return 0;
    }
    if (buffer[0] == ';') {
        return 0;
    }

    if (parser->command_pos >= 0) {
        commands = parser->jump_ctx[parser->command_pos];
        for (index = 0; commands[index].fn_name != 0; index++) {
            if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                commands[index].fn(parser, ctx);
                return 1;
            }
        }
        if (parser->jump_ctx2[parser->command_pos] != 0) {
            commands = parser->jump_ctx2[parser->command_pos];
            for (index = 0; commands[index].fn_name != 0; index++) {
                if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                    commands[index].fn(parser, ctx);
                    return 1;
                }
            }
        }
    }

    if (fnInterpreterError != 0) {
        fnInterpreterError(parser);
    }
    return 0;
}

void NuFileClose(int file);

// Empty in the release build; callers know it clobbers nothing.

void Unk_InlineUser_6b4320(char *p) {
    NuFileError(p);
}

// from lb1 nu2api/nucore/nupad_gen.cpp
void NuFParSuspend(NUFPAR *parser) {
    if (parser->file_handle >= 0x400 && parser->file_handle < 0x800) {
        return;
    }
    if (parser->file_name[0] == '\0' || parser->file_handle == 0) {
        NuFileError();
    }
    NuFileClose(parser->file_handle);
    parser->file_handle = 0;
}

extern "C" void NuFParDestroy(nufpar_s *p_) {
    NuPadUnk006b4360 *p = (NuPadUnk006b4360 *)p_;
    p->a = 0;
    NuFileClose(p->b);
}

#include "nu2api/nucore/fixed_width.h"

extern unsigned char *implode_inbuffer;
extern unsigned char *implode_outbuffer;

extern unsigned int implode_compsize;

extern u16 implode_left[0x3fb];
extern u16 implode_right[0x3fb];

#define SELECT(dst, table, shift, count, initial_mask, len)                                                                                \
    {                                                                                                                                      \
        (dst) = (table)[implode_bitbuf >> shift];                                                                                          \
        if ((dst) >= (count)) {                                                                                                            \
            unsigned int mask = (initial_mask);                                                                                            \
            do {                                                                                                                           \
                if ((implode_bitbuf & mask) != 0)                                                                                          \
                    (dst) = implode_right[(dst)];                                                                                          \
                else                                                                                                                       \
                    (dst) = implode_left[(dst)];                                                                                           \
                mask >>= 1;                                                                                                                \
            } while ((dst) >= (count));                                                                                                    \
        }                                                                                                                                  \
        ImplodeFillBuf((len)[(dst)]);                                                                                                      \
    }
static int bytes_to_copy;

static void decode(unsigned int size, unsigned char *buf) {
    static unsigned int i;
    unsigned int n;
    unsigned int c;

    n = 0;
    while (--bytes_to_copy >= 0) {
        buf[n] = buf[i];
        i = (i + 1) & 0x1fff;
        if (++n == size) {
            return;
        }
    }
    for (;;) {
        c = ImplodeDecodeC();
        if (c <= 0xff) {
            buf[n] = c;
            if (++n == size) {
                return;
            }
        } else {
            bytes_to_copy = c - 0xfd;
            i = (n - ImplodeDecodeOffset() - 1) & 0x1fff;
            while (--bytes_to_copy >= 0) {
                buf[n] = buf[i];
                i = (i + 1) & 0x1fff;
                if (++n == size) {
                    return;
                }
            }
        }
    }
}

struct NUDATFILEINFO;
struct NUDFNODE;

struct NUFILEDEVICE;

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);
extern "C" i32 NuPSFileOpen(char *path, i32 mode);

typedef struct fileinfo_s FILEINFO;
__int64 NuFileSeek(int file, __int64 offset, int whence);

// from lb1 nu2api/nucore/nucore_includes.cpp
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet) {
    char buf[256];
    __int64 len;
    NUFILEDEVICE *device;
    int file_index;
    int file_handle;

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
                    Unk_006a9510();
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
                    Unk_006a9510();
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

static unsigned char buffer[0x2000];

int NuMemFileWrite(int file, void *data, int size);

// Opens through the current data file system (the global swapped by
// NuWin32SetDFS).
extern "C" int NuFileOpen(char *path, int mode) {
    return NuFileOpenDF(path, mode, curr_dat, 0);
}

extern int DontDoFileUpperCaseHack;

int nufile_lsn_allowed = 1;

int NuDatGetFileInfo(NUDATHDR *header, char *name, __int64 *position, int *length) {
    if (header == NULL) {
        return -1;
    }

    const int index = NuDatFileFindTree(header, name);
    if (index >= 0) {
        const __int64 file_position = NuDatCalcPos(header, header->file_info[index].i0);
        if (nufile_lsn_allowed != 0 && header->unknown2 != 0) {
            if (position != NULL) {
                *position = header->unknown2 + (int)(file_position / 0x800);
            }
            if (length != NULL) {
                *length = header->file_info[index].i4;
            }
            return index;
        }
        if (position != NULL) {
            *position = file_position;
        }
        if (length != NULL) {
            *length = header->file_info[index].i4;
        }
        return index;
    }
    return -1;
}

int NuFileExistQuiet(char *filepath) {
    int file;
    int buffering;
    NUDATHDR *dat;

    if (filepath == 0 || *filepath == '\0') {
        return 0;
    }
    buffering = nufile_buffering_enabled;
    dat = curr_dat;
    nufile_buffering_enabled = 0;
    if (dat != 0) {
        int index = NuDatFileFindTree(dat, filepath);
        if (index >= 0) {
            nufile_buffering_enabled = buffering;
            return dat->file_info[index].len;
        }
    }
    file = NuFileOpenDF(filepath, 0, dat, 1);
    if (file != 0) {
        NuFileClose(file);
    }
    nufile_buffering_enabled = buffering;
    return file != 0;
}

// The base/index order of the file_info load comes from curr_dat being a
// file static (Mac: local bss), as in saga; an extern swaps it.
extern "C" __int64 NuFileSize(char *filepath) {
    int file;
    __int64 pos;
    int buffering;
    NUDATHDR *dat;

    buffering = nufile_buffering_enabled;
    dat = curr_dat;
    nufile_buffering_enabled = 0;
    if (dat != 0) {
        file = NuDatFileFindTree(dat, filepath);
        if (file >= 0) {
            return dat->file_info[file].len;
        }
    }
    pos = -1;
    if (filepath != 0 && *filepath != '\0') {
        file = NuFileOpenDF(filepath, 0, dat, 0);
        if (file != 0) {
            do {
                pos = NuFileSeek(file, 0, 2);
            } while (pos < 0);
            pos = NuFilePos(file);
            NuFileClose(file);
        }
    }
    nufile_buffering_enabled = buffering;
    return pos;
}

unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);

void Unk_InlineUser_6b48d0(char *p) {
    NuFileError(p);
}

// from lb1 nu2api/nucore/nupad_gen.cpp
void NuFParResume(NUFPAR *parser) {
    if (parser->file_handle >= 0x400 && parser->file_handle < 0x800) {
        return;
    }
    if (parser->file_name[0] == '\0') {
        NuFileError();
    }
    parser->file_handle = NuFileOpen(parser->file_name, 0);
    if (parser->file_handle == 0) {
        NuFileError();
    }
    NuFileSeek(parser->file_handle, parser->char_pos, 0);
    parser->buf_end = parser->char_pos - 1;
}

// Saves a finished pad recording (size, data, 0xe0f trailer) to filepath.
void NuPadRecordSave(char *filepath) {
    if (nuapi.pad_record.mode == 1 && nuapi.pad_record.record.u8_ptr != nuapi.pad_record.buf_start) {
        if (filepath != 0) {
            int file = NuFileOpen(filepath, 1);
            if (file != 0) {
                int size = nuapi.pad_record.record.u8_ptr - nuapi.pad_record.buf_start;
                unsigned char *start = nuapi.pad_record.buf_start;
                NuFileWriteInt(file, size);
                NuFileWrite(file, start, size);
                NuFileWriteUnsignedInt(file, 0xe0f);
                NuFileClose(file);
            }
        }
        nuapi.pad_record.should_end = 0;
        nuapi.pad_record.mode = 0;
    }
}

// Ends recording (saving it) or playback.
void NuPadRecordEnd(void) {
    switch (nuapi.pad_record.mode) {
        case 1:
            NuPadRecordSave(nuapi.pad_record.filepath);
            break;
        case 2:
            nuapi.pad_record.mode = 0;
            nuapi.pad_record.record.u8_ptr = nuapi.pad_record.buf_start;
            break;
    }
    nuapi.pad_record.should_end = 0;
}

extern "C" i32 NuQTWrite(char *path, nuqthdr_s *header) {
    int file = NuFileOpen(path, 1);
    if (file != 0) {
        unsigned int size = 0 - (unsigned int)header;
        size += (unsigned int)header->data;
        size += header->data_capacity;
        NuQTUnfixAddress(header);
        NuFileWrite(file, header, (i32)size);
        NuQTFixAddress(header);
        NuFileClose(file);
        return 1;
    }
    return 0;
}

#define SELECT(dst, table, shift, count, initial_mask, len)                                                                                \
    {                                                                                                                                      \
        (dst) = (table)[implode_bitbuf >> shift];                                                                                          \
        if ((dst) >= (count)) {                                                                                                            \
            unsigned int mask = (initial_mask);                                                                                            \
            do {                                                                                                                           \
                if ((implode_bitbuf & mask) != 0)                                                                                          \
                    (dst) = implode_right[(dst)];                                                                                          \
                else                                                                                                                       \
                    (dst) = implode_left[(dst)];                                                                                           \
                mask >>= 1;                                                                                                                \
            } while ((dst) >= (count));                                                                                                    \
        }                                                                                                                                  \
        ImplodeFillBuf((len)[(dst)]);                                                                                                      \
    }

int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size) {
    int total_read;
    unsigned int read_size;

    if (gExplodeInitialised == 0) {
        return 0;
    }
    implode_inbuffer = (unsigned char *)in_buf;
    implode_outbuffer = (unsigned char *)out_buf;
    implode_origsize = orig_size;
    implode_compsize = compressed_size;
    decode_start();
    total_read = 0;
    while (implode_origsize != 0) {
        read_size = implode_origsize > 0x2000 ? 0x2000 : implode_origsize;
        decode(read_size, buffer);
        memcpy(implode_outbuffer, buffer, read_size);
        implode_outbuffer += read_size;
        implode_origsize -= read_size;
        total_read += read_size;
    }
    return total_read;
}

extern NuPad g_nuPads[16];

extern NuPadUnkaedab0 g_nuPadUnkaedab0[3];

extern int g_nuPadUnk9707bc;
extern i16 g_nuPadUnkb0386c; // CurrentStringBank

// Inline twin of NuAsciiToUnicode: the original inlines the conversion in
// NuStringTableSaveCharacterList but calls it out of line elsewhere.
static int NuAsciiToUnicodeInl(u16 *dst, const char *src) {
    int n = 0;
    *dst = 0;
    if (src) {
        for (; src[n] != 0; n++) {
            dst[n] = (unsigned char)src[n];
        }
        dst[n] = 0;
    }
    return n;
}

extern int g_nuPadUnkb03840;

// Buffer sizes unknown (saga's 0x40000 would overlap neighbouring globals).
static char decode_buffer[0x8000];
static int decode_buffer_pos;

int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size);

int NuDatFileRead(int file, void *buf, int size) {
    NuFileUnkae4ed0 *info;
    NUDATOPENFILEINFO *open_file;
    int total_read;
    int bytes_read;

    file -= 0x800;
    info = &g_nuFileUnkae4ed0[file];
    open_file = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];

    if (info->i28 == 2) {
        total_read = 0;
        while (size != 0) {
            if (decode_buffer_left == 0) {
                NuDatFileDecodeNext();
                if (read_buffer_size == read_buffer_decoded_size) {
                    memcpy(decode_buffer, read_buffer, read_buffer_size);
                } else {
                    ExplodeBufferNoHeader(read_buffer, decode_buffer, read_buffer_size, read_buffer_decoded_size);
                }
                decode_buffer_pos = 0;
                decode_buffer_left = read_buffer_decoded_size;
            }
            bytes_read = size < decode_buffer_left ? size : decode_buffer_left;
            memcpy(buf, decode_buffer + decode_buffer_pos, bytes_read);
            buf = (char *)buf + bytes_read;
            decode_buffer_pos += bytes_read;
            decode_buffer_left -= bytes_read;
            size -= bytes_read;
            total_read += bytes_read;
        }
        return total_read;
    }

    if (info->i10 != open_file->pos) {
        NuFileSeek(open_file->dat_file, info->i10, 0);
        open_file->pos = info->i10;
    }
    bytes_read = size < (0 > info->i18 + info->i8 - info->i10 ? 0 : info->i18 + info->i8 - info->i10)
                     ? size
                     : (0 > info->i18 + info->i8 - info->i10 ? 0 : info->i18 + info->i8 - info->i10);
    if (bytes_read != 0) {
        total_read = NuFileRead(open_file->dat_file, buf, bytes_read);
        if (total_read >= 0) {
            info->i10 += total_read;
            open_file->pos = info->i10;
            return total_read;
        }
        return total_read;
    }
    return 0;
}

void NuPadUpdatePads(void);

void NuStringTableSaveCharacterList(char *filepath, char *scratch, int report_missing) {
    int i;
    int j;
    int count = 0;
    int overflow = 0;
    int missing_count = 0;
    char *used = NULL;
    NUWCHAR character = 0;
    int bank;
    int file;
    NUWCHAR bom;
    NUWCHAR characters[512];
    NUWCHAR missing[512];
    char message[512];

    used = scratch;
    memset(used, 0, 0x1fff);
    memset(characters, 0, 0x400);
    memset(message, 0, 0x200);
    bank = g_nuPadUnkb0386c;
    for (i = 0; i < StringBank[bank].string_count; i++) {
        if (StringBank[bank].strings[i].str_utf16 != NULL) {
            for (j = 0; StringBank[bank].strings[i].str_utf16[j] != 0; j++) {
                character = StringBank[bank].strings[i].str_utf16[j];
                used[character >> 3] |= 1 << (character & 7);
            }
        }
    }
    for (character = 0; character < 0xffff; character++) {
        if (used[character >> 3] & (1 << (character & 7))) {
            characters[count] = character;
            count++;
            if (count >= 512) {
                Unk_006a9510();
                overflow = 1;
                break;
            }
        }
    }
    file = NuFileOpen(filepath, 1);
    if (file != 0) {
        bom = 0xfeff;
        NuFileWrite(file, &bom, 2);
        NuFileWrite(file, characters, NuStrLenW(characters) * 2);
        if (overflow) {
            NuAsciiToUnicodeInl(characters, " [over 512 unique chars - too many!]");
            NuFileWrite(file, characters, count * 2);
        } else {
            sprintf(message, " [%d unique chars] ", count);
            NuAsciiToUnicodeInl(characters, message);
            NuFileWrite(file, characters, NuStrLen(message) * 2);
        }
        if (report_missing) {
            if (missing_count == 0) {
                NuStrCpy(message, " [no missing chars]");
            } else {
                NuFileWrite(file, missing, missing_count * 2);
                sprintf(message, " [%d missing chars]", missing_count);
            }
            NuAsciiToUnicodeInl(characters, message);
            NuFileWrite(file, characters, NuStrLen(message) * 2);
        }
        NuFileClose(file);
    }
}

void NuPadRecordPlay(NUGENERICPAD *pad);

extern "C" int NuPad_Interface_GetMaxDevices(void);

int GetUnk009cbcd0(void);

extern "C" unsigned char NuPadReadOutputs(int port, unsigned char *lx, unsigned char *ly, unsigned char *rx, unsigned char *ry,
                                          unsigned char *l1, unsigned char *l2, unsigned char *r1, unsigned char *r2, unsigned int *buttons,
                                          unsigned char *analog_pad, int *analog_button_flags);

int Unk00519790(int port);

void NuPadRecordSave(char *filepath);

void NuPadProcessReadData(NUGENERICPAD *pad);
int g_nuPadUnkb03888;

void NuPadUpdatePads(void) {
    int max_interface_devices;
    int max_game_pads;
    int i;
    int j;
    int has_active_pad;
    int prev;

    max_interface_devices = NuPad_Interface_GetMaxDevices();
    max_game_pads = NuPadGetMaxGamePads();

    if (GetUnk009cbcd0() == g_nuPadUnkb03888) {
        return;
    }
    g_nuPadUnkb03888 = GetUnk009cbcd0();

    for (i = 0; i < max_interface_devices; i++) {
        SCANNED[i].is_valid =
            NuPadReadOutputs(i, &SCANNED[i].analog_left_x, &SCANNED[i].analog_left_y, &SCANNED[i].analog_right_x,
                             &SCANNED[i].analog_right_y, &SCANNED[i].analog_l1, &SCANNED[i].analog_l2, &SCANNED[i].analog_r1,
                             &SCANNED[i].analog_r2, &SCANNED[i].digital_buttons, &SCANNED[i].unknown_7c, &SCANNED[i].analog_button_flags);
        NuPadRecordPlay(SCANNED + i);
        if (SCANNED[i].is_valid) {
            SCANNED[i].deadzone = Unk00519790(i);
        }
        NuPadProcessReadData(SCANNED + i);
    }

    if (nuapi.pad_record.should_end == 1) {
        switch (nuapi.pad_record.mode) {
            case 1:
                NuPadRecordSave(nuapi.pad_record.filepath);
                break;
            case 2:
                nuapi.pad_record.mode = 0;
                nuapi.pad_record.record.f32_ptr = (float *)nuapi.pad_record.buf_start;
                break;
        }
        nuapi.pad_record.should_end = 0;
    }

    for (i = 0; i < max_interface_devices; i++) {
        has_active_pad = 0;
        for (j = 0; j < max_game_pads; j++) {
            if (g_nuPadUnkaedab0[j].valid && i == g_nuPadUnkaedab0[j].value) {
                has_active_pad = 1;
            }
        }
        if (has_active_pad) {
            continue;
        }
        SCANNED[i].mapped_to_pad = -1;
    }

    if (!g_nuPadUnkb03840) {
        g_nuPadUnkaedab0[0].value = -1;
        for (j = 0; j < max_interface_devices; j++) {
            if (SCANNED[j].is_valid) {
                if (g_nuPadUnkaedab0[0].value == -1) {
                    g_nuPadUnkaedab0[0].value = j;
                    SCANNED[j].mapped_to_pad = 0;
                }
                if (SCANNED[j].digital_buttons != 0 || SCANNED[j].analog_left_x != ANALOG_CENTER ||
                    SCANNED[j].analog_left_y != ANALOG_CENTER || SCANNED[j].analog_right_x != ANALOG_CENTER ||
                    SCANNED[j].analog_right_y != ANALOG_CENTER) {
                    g_nuPadUnkaedab0[0].value = j;
                    SCANNED[j].mapped_to_pad = 0;
                    if ((SCANNED[j].digital_buttons_pressed & 0x840) != 0) {
                        return;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < max_game_pads; i++) {
            if (g_nuPadUnkaedab0[i].valid == 1 && !SCANNED[g_nuPadUnkaedab0[i].value].is_valid) {
                for (j = 0; j < max_interface_devices; j++) {
                    if (SCANNED[j].is_valid && (SCANNED[j].digital_buttons_pressed & 0x800) != 0 &&
                        (SCANNED[j].mapped_to_pad == -1 || !g_nuPadUnkaedab0[SCANNED[j].mapped_to_pad].valid)) {
                        g_nuPadUnkaedab0[i].value = j;
                        SCANNED[j].mapped_to_pad = i;
                        SCANNED[j].digital_buttons_pressed = 0;
                        goto next;
                    }
                }
            }

            if (!g_nuPadUnkaedab0[i].valid) {
                g_nuPadUnkaedab0[i].value = -1;
                if (g_nuPadUnkaedab0[0].valid + g_nuPadUnkaedab0[1].valid == 0) {
                    if (i == 0) {
                        for (j = 0; j < max_interface_devices; j++) {
                            if (SCANNED[j].mapped_to_pad != -1 && g_nuPadUnkaedab0[SCANNED[j].mapped_to_pad].valid == 1) {
                                continue;
                            }
                            SCANNED[j].mapped_to_pad = -1;
                        }
                    }
                } else {
                    for (j = 0; j < max_interface_devices; j++) {
                        if (SCANNED[j].mapped_to_pad != -1 && g_nuPadUnkaedab0[SCANNED[j].mapped_to_pad].valid == 1) {
                            continue;
                        }
                        SCANNED[j].mapped_to_pad = -1;
                    }
                }

                prev = -1;
                for (j = 0; j < max_interface_devices; j++) {
                    if (SCANNED[j].mapped_to_pad == -1 && SCANNED[j].is_valid) {
                        g_nuPadUnkaedab0[i].value = j;
                        SCANNED[j].mapped_to_pad = i;
                        if (prev >= 0) {
                            SCANNED[prev].mapped_to_pad = -1;
                        }
                        prev = j;
                        if (SCANNED[j].digital_buttons != 0 || SCANNED[j].analog_left_x != ANALOG_CENTER ||
                            SCANNED[j].analog_left_y != ANALOG_CENTER || SCANNED[j].analog_right_x != ANALOG_CENTER ||
                            (SCANNED[j].digital_buttons_pressed & 0x840) != 0) {
                            break;
                        }
                    }
                }
            }
        next:;
        }
    }
}

#define SELECT(dst, table, shift, count, initial_mask, len)                                                                                \
    {                                                                                                                                      \
        (dst) = (table)[implode_bitbuf >> shift];                                                                                          \
        if ((dst) >= (count)) {                                                                                                            \
            unsigned int mask = (initial_mask);                                                                                            \
            do {                                                                                                                           \
                if ((implode_bitbuf & mask) != 0)                                                                                          \
                    (dst) = implode_right[(dst)];                                                                                          \
                else                                                                                                                       \
                    (dst) = implode_left[(dst)];                                                                                           \
                mask >>= 1;                                                                                                                \
            } while ((dst) >= (count));                                                                                                    \
        }                                                                                                                                  \
        ImplodeFillBuf((len)[(dst)]);                                                                                                      \
    }

extern "C" int ExplodeBuffer(char *in_buf, char *out_buf) {
    if (gExplodeInitialised == 0) {
        return 0;
    }

    int orig_size = ExplodeBufferSize(in_buf);
    if (orig_size != 0) {
        int compressed_size = ImplodeGetI(in_buf + 8, sizeof(int));
        return ExplodeBufferNoHeader(in_buf + 12, out_buf, compressed_size, orig_size);
    }
    return 0;
}

int NuMemFileRead(int file, void *buf, int size) {
    if (file >= 0x800) {
        return NuDatFileRead(file, buf, size);
    }
    file -= 0x400;
    size = memfiles[file].end - memfiles[file].i8 + 1 < size ? memfiles[file].end - memfiles[file].i8 + 1 : size;
    if (size != 0) {
        memcpy(buf, (void *)memfiles[file].i8, size);
        memfiles[file].i8 = memfiles[file].i8 + size;
    }
    return size;
}

int Unk006d2f80(int file, void *buf, int size);
void AquireFileBuffer(FILEINFO *info);

extern int nufile_lsn_allowed;

// Reads size bytes at offset; returns 0 without reading for an LSN-mode file
// when both are sector (0x800) aligned.
int Unk006b5710(int file, void *buf, int size, int offset) {
    int read = 0;
    if (nufile_lsn_allowed && file_info[file - 1].unused && !(size & 0x7ff) && !(offset & 0x7ff)) {
        // sector-aligned LSN read: compiled out on PC
    } else {
        NuFileSeek(file, offset, 0);
        read = NuFileRead(file, buf, size);
    }
    return read;
}

// nu2api/nufile/nufile.cpp (saga): the typed readers over NuFileRead. PC
// order is float, int, uint, short, ushort, char, uchar, wchar; the twins
// (int/uint, short/ushort) compile identically, so which is which follows
// that grouping, not the code.

extern "C" int NuFileRead(int file, void *dst, int size);

f32 NuFileReadFloat(int file) {
    f32 value;
    NuFileRead(file, &value, sizeof(f32));
    return value;
}

i32 NuFileReadInt(int file) {
    i32 value;
    NuFileRead(file, &value, sizeof(i32));
    return value;
}

u32 NuFileReadUnsignedInt(NUFILE file) {
    u32 value;
    NuFileRead(file, &value, sizeof(u32));
    return value;
}

u16 NuFileReadUnsignedShort(NUFILE file) {
    u16 value;
    NuFileRead(file, &value, sizeof(u16));
    return value;
}

i16 NuFileReadShort(NUFILE file) {
    i16 value;
    NuFileRead(file, &value, sizeof(i16));
    return value;
}

u8 Unk_006b5810(int file) {
    u8 value = 0;
    NuFileRead(file, &value, sizeof(u8));
    return value;
}

u8 NuFileReadUnsignedChar(int file) {
    u8 value = 0;
    NuFileRead(file, &value, sizeof(u8));
    return value;
}

u16 NuFileReadWChar(int file) {
    i16 value = 0;
    NuFileRead(file, &value, sizeof(u16));
    return value;
}

static inline char NuFileReadChar(int file) {
    char value = 0;
    NuFileRead(file, &value, 1);
    return value;
}

extern i32 nufile_blkcnt;

i32 NuFileBeginBlkRead(NUFILE file, i32 expected_tag) {
    i32 index = nufile_blkcnt++;
    i64 position = NuFilePos(file);

    if (index > 1 && position >= nufile_blkinfo[index - 1].position + nufile_blkinfo[index - 1].size) {
        --nufile_blkcnt;
        return 0;
    }
    nufile_blkinfo[index].position = NuFilePos(file);
    NuFileRead(file, &nufile_blkinfo[index], 8);
    if (nufile_blkinfo[index].size < 0) {
        nufile_blkinfo[index].size = -nufile_blkinfo[index].size;
    }
    if (expected_tag != 0 && expected_tag != nufile_blkinfo[index].tag) {
        NuFileError();
    }
    return nufile_blkinfo[index].tag;
}

int NuFileAlignRead(int file, int mask) {
    int count = 0;
    __int64 position = NuFilePos(file);
    while ((position & mask) != 0) {
        ++position;
        ++count;
        NuFileReadChar(file);
    }
    return count;
}

__int64 NuPSFileLSeek(int handle, __int64 offset, int whence);

// NuFileSeek as it is inlined here: the same file holds both in the original.

// from lb1 nu2api/nucore/nucore_includes.cpp
int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size) {
    int file;
    int size;

    nufile_lasterror = 0;
    file = NuDatFileOpen(dat, name, 0);
    if (file != 0) {
        if (dat->mode == 3) {
            while (NuFileStatus(file) != 0) {
            }
        }
        if (g_nuFileUnkae4ed0[file - 0x800].i28 != 0) {
            size = g_nuFileUnkae4ed0[file - 0x800].i1c;
        } else {
            size = g_nuFileUnkae4ed0[file - 0x800].i18;
        }
        if (size <= buf_size && size != 0) {
            while (NuDatFileRead(file, dest, size) < 0) {
                Unk_006a9510();
                while (NuDatFileSeek(file, 0, 0) < 0) {
                    Unk_006a9510();
                }
            }
            if (dat->mode == 3) {
                while (NuFileStatus(file) != 0) {
                }
            }
            NuFileClose(file);
            return size;
        }
        if (size != 0) {
            nufile_lasterror = -1;
        }
        NuFileClose(file);
    }
    return 0;
}

void Unk_006d24d0(...);
struct NuFileDevice_s;
extern NuFileDevice_s *g_unk0099f288;
void Unk006d24b0(...);
void NuMemCpy(void *destination, const void *source, u32 count);

char NuFilePeekCharUnk006b5880(int file) {
    char c = 0;

    if (NuFileRead(file, &c, 1) <= 0) {
        return -1;
    }
    NuFileSeek(file, -1, 1);
    return c;
}

// from lb1 nu2api/nucore/nufile_gen.cpp
NUDATHDR *NuDatOpenEx(const char *filepath, VARIPTR *buf, i32 *size_out, i16 mode) {
    char name[256];
    i32 file;
    i32 read_buf[2];
    i64 offset;
    i32 size;
    i32 len;
    i32 i;
    NUDATHDR *hdr;
    VARIPTR p;
    i32 buffering;

    buffering = nufile_buffering_enabled;
    file = NuFileOpenDF((char *)filepath, mode, NULL, 0);
    if (file != 0) {
        if (mode == 3) {
            while (NuFileStatus(file) != 0) {
            }
        }
        if (datsys_offset != 0) {
            NuFileSeek(file, datsys_offset, 0);
        }
        while (NuFileRead(file, read_buf, 8) < 0) {
            Unk_006a9510();
            while (NuFileSeek(file, datsys_offset, 0) < 0) {
                // Filler: both branches are the same; the test puts file into ebp as in the original, whose form
                // isn't known.
                if (datsys_offset != 0) {
                    Unk_006a9510();
                } else {
                    Unk_006a9510();
                }
            }
        }
        if (mode == 3) {
            while (NuFileStatus(file) != 0) {
            }
        }
        offset = read_buf[0];
        if (offset < 0) {
            offset *= -0x100;
        }
        offset += datsys_offset;
        while (NuFileSeek(file, offset, 0) < 0) {
            Unk_006a9510();
        }
        if (mode == 3) {
            while (NuFileStatus(file) != 0) {
            }
        }
        g_unk00970768->format_name_fn(g_unk00970768, name, (char *)filepath, 0x100);
        len = (NuStrLen(name) + 0x10) & ~0xf;
        size = read_buf[1] + len + sizeof(NUDATHDR);
        if (buf != NULL) {
            hdr = (NUDATHDR *)((buf->addr + 0xf) & ~0xf);
            buf->addr += size;
            if (size_out != NULL) {
                *size_out = size;
            }
            hdr->unknown = 0;
        } else {
            hdr = NULL;
        }
        if (hdr == NULL) {
            NuFileError();
            NuFileClose(file);
        } else {
            p.addr = (u32)hdr + sizeof(NUDATHDR) + len;
            hdr->name = (char *)(hdr + 1);
            NuStrCpy(hdr->name, name);
            while (NuFileRead(file, p.void_ptr, read_buf[1]) < 0) {
                Unk_006a9510();
                while (NuFileSeek(file, offset, 0) < 0) {
                    Unk_006a9510();
                }
            }
            if (mode == 3) {
                while (NuFileStatus(file) != 0) {
                }
            }
            hdr->version = p.u32_ptr[0];
            hdr->file_count = p.u32_ptr[1];
            p.addr += 8;
            hdr->file_info = (NUDATFILEINFO *)p.void_ptr;
            p.addr += hdr->file_count * sizeof(NUDATFILEINFO);
            hdr->tree_node_count = *p.u32_ptr;
            p.addr += 4;
            hdr->file_tree = (NUDFNODE *)p.void_ptr;
            p.addr += hdr->tree_node_count * sizeof(NUDFNODE);
            hdr->leaf_names_len = *p.u32_ptr;
            p.addr += 4;
            hdr->leaf_names = p.char_ptr;
            for (i = 0; i < hdr->tree_node_count; i++) {
                hdr->file_tree[i].name += (u32)p.addr;
            }
            hdr->file_tree[0].name = NULL;
            p.addr += hdr->leaf_names_len;
            hdr->hash_idxs = NULL;
            hdr->hash_count = 0;
            hdr->hashes_len = 0;
            hdr->hashes = NULL;
            if (hdr->version <= -2) {
                hdr->hash_idxs = p.u32_ptr;
                p.addr += hdr->file_count * 4;
                hdr->hash_count = *p.u32_ptr;
                p.addr += 4;
                hdr->hashes_len = *p.u32_ptr;
                p.addr += 4;
                hdr->hashes = p.char_ptr;
                for (i = 0; i < hdr->hash_count; i++) {
                    p.addr += NuStrLen(p.char_ptr) + 1;
                    if (p.addr & 1) {
                        p.addr++;
                    }
                    p.addr += 2;
                }
                p.void_ptr = hdr->file_tree;
                NuMemCpy(p.u8_ptr, (u8 *)hdr->hash_idxs, hdr->file_count * 4);
                hdr->hash_idxs = p.u32_ptr;
                p.addr += hdr->file_count * 4;
                if (hdr->hashes_len != 0) {
                    hdr->hashes = p.char_ptr;
                    NuMemCpy(p.u8_ptr, (u8 *)hdr->hashes, hdr->hashes_len);
                    p.addr += hdr->hashes_len;
                }
                buf->addr = p.addr;
                hdr->file_tree = NULL;
                hdr->tree_node_count = 0;
                hdr->leaf_names_len = 0;
                hdr->leaf_names = NULL;
            }
            for (i = 0; i < 8; i++) {
                hdr->open_files[i].info_idx = -1;
                hdr->open_files[i].dat_file = 0;
                hdr->open_files[i].pos = 0;
            }
            hdr->open_files[0].dat_file = file;
            hdr->open_files[0].pos = 0;
            hdr->mode = mode;
            hdr->unknown2 = 0;
            nufile_buffering_enabled = buffering;
            return hdr;
        }
    } else {
        hdr = NULL;
    }
    nufile_buffering_enabled = buffering;
    return hdr;
}

NUDATHDR *NuDatOpen(const char *filepath, VARIPTR *buf, i32 *unused) {
    return NuDatOpenEx(filepath, buf, unused, 0);
}

// The body of NuStrICmp isn't visible here in the original: it reads *argv again for the second comparison.
extern "C" int NuStrCmpUnk006b31e0(const char *a, const char *b);

// Scans the command line for PADRECORD/PADPLAY <file> (name unknown).
void NuPadUnk006b4380(void) {
    int argc = nucmdline.argc;
    char **argv;

    if (argc > 0) {
        argv = nucmdline.argv;
        do {
            if (*argv == 0) {
                break;
            }
            if (NuStrCmpUnk006b31e0(*argv, "PADRECORD") == 0) {
                argv++;
                if (--argc == 0) {
                    NuFileError();
                }
                nuapi.pad_record.filepath = *argv;
                nuapi.pad_record.mode = 1;
            } else if (NuStrCmpUnk006b31e0(*argv, "PADPLAY") == 0) {
                argv++;
                if (--argc == 0) {
                    NuFileError();
                }
                nuapi.pad_record.filepath = *argv;
                nuapi.pad_record.mode = 2;
            }
            argc--;
            argv++;
        } while (argc > 0);
        nucmdline.argv = argv;
        nucmdline.argc = argc;
    }
}

extern "C" void NuFileClose(int);

char NuGetChar(NUFPAR *parser) {
    char c;
    int len;
    int read_to = parser->buf_end >= 0 ? parser->buf_end : 0;

    if (parser->char_pos > parser->buf_end) {
        if (parser->buf_end + 1 <= parser->size) {
            len = NuFileRead(parser->file_handle, parser->file_buf, parser->size - read_to <= 0x1000 ? parser->size - read_to : 0x1000);
            parser->buf_start = parser->buf_end + 1;
            parser->buf_end += len;
        } else {
            return '\0';
        }
        if (len == 0) {
            return '\0';
        }
    }
    c = parser->file_buf[parser->char_pos - parser->buf_start];
    parser->char_pos++;
    return c;
}

u16 NuGetWChar(NUFPAR *parser) {
    unsigned char lo;
    unsigned char hi;
    u16 c;

    lo = NuGetChar(parser);
    hi = NuGetChar(parser);
    c = lo + (hi << 8);
    return c;
}

int NuFParGetLineW(NUFPAR *parser) {
    u16 c;
    int len;
    u16 *line;
    int at_end_of_line;
    int is_done;
    int in_quoted_text;

    in_quoted_text = 0;
    line = (u16 *)parser->line_buf;
    len = 0;
    parser->line_pos = 0;
    parser->line_num++;
    is_done = 0;

    do {
        c = NuGetWChar(parser);
        switch (c) {
            case '\r':
                NuGetWChar(parser);
            case '\n':
                if (len == 0 || !is_done) {
                    parser->line_num++;
                    is_done = 0;
                    break;
                }
            case '\0':
                line[len] = '\0';
                return len;
            case '"':
                in_quoted_text = 1 - in_quoted_text;
                is_done = 1;
                line[len & ((parser->word_buf_size >> 1) - 1)] = c;
                len++;
                break;
            case ';':
                if (!in_quoted_text) {
                    if (len == 0 || !is_done) {
                        at_end_of_line = 0;
                        do {
                            c = NuGetWChar(parser);
                            switch (c) {
                                case '\r':
                                    NuGetWChar(parser);
                                case '\n':
                                case '\0':
                                    at_end_of_line = 1;
                                    break;
                                default:
                                    break;
                            }
                        } while (!at_end_of_line);
                        len = 0;
                        parser->line_pos = 0;
                        parser->line_num++;
                        is_done = 0;
                    } else {
                        do {
                            c = NuGetWChar(parser);
                            switch (c) {
                                case '\r':
                                    NuGetWChar(parser);
                                case '\n':
                                case '\0':
                                    line[len] = '\0';
                                    return len;
                                default:
                                    break;
                            }
                        } while (1);
                        return len;
                    }
                    break;
                }
            default:
                is_done = 1;
            case '\t':
            case ' ':
                line[len & ((parser->word_buf_size >> 1) - 1)] = c;
                len++;
                break;
        }
    } while (1);
}

extern "C" int NuFParGetLine(NUFPAR *parser) {
    char c;
    int len;
    int at_end_of_line;
    int is_done;
    int in_quoted_text;

    in_quoted_text = 0;
    if (parser->is_utf16) {
        return NuFParGetLineW(parser);
    }
    len = 0;
    parser->line_pos = 0;
    parser->line_num++;
    is_done = 0;

    do {
        c = NuGetChar(parser);
        switch (c) {
            case '\r':
                NuGetChar(parser);
            case '\n':
                if (len == 0 || !is_done) {
                    parser->line_num++;
                    is_done = 0;
                    break;
                }
            case '\0':
                parser->line_buf[len] = '\0';
                return len;
            case '"':
                in_quoted_text = 1 - in_quoted_text;
                is_done = 1;
                parser->line_buf[len & (parser->line_buf_size - 1)] = c;
                len++;
                break;
            case ';':
                if (!in_quoted_text) {
                    if (len == 0 || !is_done) {
                        at_end_of_line = 0;
                        do {
                            c = NuGetChar(parser);
                            switch (c) {
                                case '\r':
                                    NuGetChar(parser);
                                case '\n':
                                case '\0':
                                    at_end_of_line = 1;
                                    break;
                                default:
                                    break;
                            }
                        } while (!at_end_of_line);
                        len = 0;
                        parser->line_pos = 0;
                        parser->line_num++;
                        is_done = 0;
                    } else {
                        do {
                            c = NuGetChar(parser);
                            switch (c) {
                                case '\r':
                                    NuGetChar(parser);
                                case '\n':
                                case '\0':
                                    parser->line_buf[len] = '\0';
                                    return len;
                                default:
                                    break;
                            }
                        } while (1);
                        return len;
                    }
                    break;
                }
            default:
                is_done = 1;
            case '\t':
            case ' ':
                parser->line_buf[len & (parser->line_buf_size - 1)] = c;
                len++;
                break;
        }
    } while (1);
}

NUFPAR *NuAllocFPar(void);

unsigned char NuFileReadUnsignedChar(int file);

extern "C" int NuFileExists(char *name);

extern "C" NUFPAR *NuFParOpen(int file_handle) {
    NUFPAR *parser = NuAllocFPar();
    if (parser != 0) {
        parser->file_handle = file_handle;
        parser->buf_end = -1;
        parser->line_num = -1;
        parser->command_pos = -1;
        parser->separator_list = 0;
        parser->separator_tokens = 0;
        parser->line_buf = parser->line_buf_store;
        parser->word_buf = parser->word_buf_store;
        parser->line_buf_size = 0x400;
        parser->word_buf_size = 0x400;

        u16 first = 0;
        NuFileRead(file_handle, &first, 2);
        parser->is_utf16 = 0;
        parser->is_utf8 = 0;

        unsigned char next;
        if (first == 0xfffe) {
            parser->is_utf16 = 2;
        } else if (first == 0xfeff) {
            parser->is_utf16 = 1;
        } else if (first == 0xbbef) {
            next = NuFileReadUnsignedChar(file_handle);
            if (next == 0xbf) {
                parser->is_utf8 = 1;
            }
        } else if (first == 0xefbb) {
            next = NuFileReadUnsignedChar(file_handle);
            if (next == 0xbf) {
                parser->is_utf8 = 2;
            }
        }
        if (parser->is_utf16 == 0 && parser->is_utf8 == 0) {
            NuFileSeek(file_handle, 0, 0);
        }
        parser->size = (int)NuFileOpenSize(file_handle);
    }
    return parser;
}

extern "C" NUFPAR *NuFParCreate(char *filename) {
    int file_handle;

    if (NuFileExists(filename)) {
        file_handle = NuFileOpen(filename, 0);
        if (file_handle != 0) {
            NUFPAR *parser = NuFParOpen(file_handle);
            if (parser != 0) {
                NuStrCpy(parser->file_name, filename);
                return parser;
            }
            NuFileClose(file_handle);
        }
    }
    return 0;
}

NUFPAR *NuFParCreateGivenFH(char *filename, int file_handle) {
    if (file_handle != 0) {
        NUFPAR *parser = NuFParOpen(file_handle);
        if (parser != 0) {
            NuStrCpy(parser->file_name, filename);
            return parser;
        }
        NuFileClose(file_handle);
    }
    return 0;
}

extern "C" NUFPAR *NuFParOpen(NUFILE file_handle);

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize) {
    if (bufferSize != 0 && buffer != 0) {
        NUFILE file_handle = NuMemFileOpen(buffer, bufferSize, 0);
        if (file_handle != 0) {
            NUFPAR *parser = NuFParOpen(file_handle);
            if (parser != 0) {
                NuStrCpy(parser->file_name, name);
                return parser;
            }

            NuFileClose(file_handle);
        }
    }

    return 0;
}

// Empty debug hook; the original's callers know it clobbers nothing, so it
// is defined (not inlined) in this TU.

extern int g_nuPadUnk9707e8;

int NuStrLenW(const u16 *s);

extern int g_nuPadUnk9707b8;
extern int g_nuPadUnkb0383c;

FILEINFO file_info[0x21];
NuFileUnklb1x_0b0_0878 g_nuFileUnklb1x_0b0_0878[1];

int MAX_FILE_ADDRESS;

// --- NuFrameEnd (Mac order: NuRndrBeginScene, GetPCStartupMessage,
// NuMtlAnimate, NuTexAnimProcess, NuWindAnimate, NuOcclusionManagerEndFrame,
// NuDisplayList{Begin,End}CriticalSection, NuProcessSystemEvents,
// NuPCShowWinCursor, NudxInput_SetMouseExclusive, NuSoundSystem{Suspend,
// Resume}, NuIsRenderingPossible, NuTimeBarSetRender, NuRndrSwapScreenEx,
// NuTimeBarSlotSetEx, NuPostEffectTiming, NuMovieGrabFrame, NuScreenDump,
// NuRndrFrameLights::Reset).
extern "C" __declspec(dllimport) void __stdcall Sleep(ULONG ms);

extern "C" i32 NuRndrBeginScene(i32);

void PrintStartupString(int colour, char *fmt, ...);

extern "C" void NuRndrEndScene(void);

void NuMtlAnimate(f32 frame_time);

void NuTexAnimProcess(f32 frame_time);

void NuWindAnimate(void *wind, f32 frame_time);

extern "C" void NuOcclusionManagerEndFrame();

extern "C" void NuDisplayListBeginCriticalSection();

extern "C" void NuDisplayListEndCriticalSection();

int NuProcessSystemEvents(void);

void NuPCShowWinCursor(int show);

extern "C" i32 NudxInput_SetMouseExclusive(i32 value);

extern "C" void NuSound3SuspendForFocus(void);

extern "C" void NuSound3ResumeAfterFocus(void);

extern "C" void NuIsRenderingPossible();

extern "C" void NuTimeBarSetRender(int);

extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void));

void NuTimeBarSlotSetEx(int bar, int slot, int value, char *name);

f32 NuPostEffectTiming(int *grab);

void NuMovieGrabFrame(void);

extern "C" void NuScreenDump(void);
static f32 g_configMsgTime = 6.0f;
extern int g_nuStartupStringY;
extern "C" i32 SoundVoiceEnabledGate; // app active
extern i32 g_unk009cc724;
extern void (*nuapi_endframe_callbackfn)(void);
extern int nuapi_min_delay;
extern f32 elapsedShaderTimeAPI;
extern f32 nu2api_paused;

f32 NuFrameEnd(void) {
    int grab = 1;
    NUTIME now;

    if (g_configMsgTime > 0.0f) {
        g_configMsgTime -= nuapi.frametime;
        g_nuStartupStringY = 0x14;
        NuRndrBeginScene(1);
        if (GetPCStartupMessage()) {
            PrintStartupString(-1, GetPCStartupMessage());
        }
        NuRndrEndScene();
    }
    NuMtlAnimate(nuapi.frametime);
    NuTexAnimProcess(nuapi.frametime);
    NuWindAnimate(nuapi.wind, nuapi.frametime);
    NuOcclusionManagerEndFrame();
    NuDisplayListBeginCriticalSection();
    if (!SoundVoiceEnabledGate) {
        if (g_unk009cc724) {
            Sleep(1);
            NuProcessSystemEvents();
        } else {
            int exclusive;
            NuPCShowWinCursor(1);
            exclusive = NudxInput_SetMouseExclusive(0);
            NuSound3SuspendForFocus();
            while (!SoundVoiceEnabledGate) {
                Sleep(10);
                if (!NuProcessSystemEvents()) {
                    break;
                }
            }
            NuIsRenderingPossible();
            NuTimeGetChecked(&nuapi.time);
            NuSound3ResumeAfterFocus();
            NuPCShowWinCursor(0);
            NudxInput_SetMouseExclusive(exclusive);
        }
    } else {
        NuProcessSystemEvents();
        NuIsRenderingPossible();
    }
    NuPadRecordEndFrame();
    NuTimeBarSetRender(-1);
    NuRndrSwapScreenEx(1, nuapi_endframe_callbackfn);
    {
        NUTIME delta;
        NuTimeGetChecked(&now);
        NuTimeSubInl(&delta, &now, &nuapi.time);
        nuapi.frametime = NuTimeSeconds(&delta);
        nuapi.time = now;
    }
    NuTimeBarSlotSetEx(-1, 8, nuapi.unke0[2], "GEOMS");
    NuTimeBarSlotSetEx(-1, 9, nuapi.unke0[3], "VERTS");
    elapsedShaderTimeAPI += nuapi.frametime;
    NuDisplayListEndCriticalSection();
    NuTimeGetChecked(&nuapi.time2);
    bgSuspendMain(nuapi_min_delay);
    NuPadUpdatePads();
    nuapi.frame_count++;
    if (nuapi.forced_frame_time != 0.0f) {
        nuapi.frametime = nuapi.forced_frame_time;
    }
    f32 t = NuPostEffectTiming(&grab);
    if (t != 0.0f) {
        nuapi.frametime = t;
        if (grab) {
            NuMovieGrabFrame();
        }
    } else {
        NuMovieGrabFrame();
    }
    nuapi.nuframe_begin_cnt--;
    nuapi.disable_os_menu_freeze = 0;
    if (nu2api_paused == 0.0f) {
        nuapi.unk4c += nuapi.frametime;
    }
    NuScreenDump();
    nuspecial_shadow_manager.ResetUnk006e1e70();
    return nuapi.frametime;
}

void NuPadRecordLoad(char *filepath, VARIPTR *buffer, VARIPTR end) {
    nuapi.pad_record.mode = 0;
    if (filepath != 0) {
        int file = NuFileOpenDF(filepath, 0, curr_dat, 0);
        if (file != 0) {
            int size = NuFileReadInt(file);
            nuapi.pad_record.record.u8_ptr = (unsigned char *)NuAlloc(size + 4, NUPAD_FILE, 0x433);
            nuapi.pad_record.record.u8_ptr = (unsigned char *)(((unsigned int)nuapi.pad_record.record.u8_ptr + 3) & ~3);
            if (nuapi.pad_record.record.u8_ptr == 0) {
                NuFileError();
                return;
            }
            nuapi.pad_record.buf_start = nuapi.pad_record.record.u8_ptr;
            NuFileRead(file, nuapi.pad_record.record.u8_ptr, size);
            NuFileClose(file);
            nuapi.pad_record.buf_end = nuapi.pad_record.record.u8_ptr + size;
            nuapi.pad_record.mode = 2;
        }
    }
}

void NuPadRecordInit(int mode, char *filepath, VARIPTR *buffer, VARIPTR end, int size) {
    switch (mode) {
        default:
            nuapi.pad_record.mode = 0;
            break;
        case 1:
            nuapi.pad_record.mode = 1;
            nuapi.pad_record.record.u8_ptr = (unsigned char *)NuAlloc(size + 4, NUPAD_FILE, 0x462);
            nuapi.pad_record.record.u8_ptr = (unsigned char *)(((unsigned int)nuapi.pad_record.record.u8_ptr + 3) & ~3);
            nuapi.pad_record.buf_start = nuapi.pad_record.record.u8_ptr;
            nuapi.pad_record.buf_end = nuapi.pad_record.record.u8_ptr + size;
            nuapi.pad_record.filepath = filepath;
            break;
        case 2:
            NuPadRecordLoad(filepath, buffer, end);
            nuapi.pad_record.filepath = filepath;
            break;
    }
}

// from saga-pc nu2api/nucore_includes.c
int GetLineW(u16 *line, int file) {
    int length = 0;
    int end_of_line;
    int has_text = 0;
    int quoted = 0;
    u16 character;

    for (;;) {
        character = NuFileReadWChar(file);
        switch (character) {
            case '\r':
                NuFileReadWChar(file);
                /* fall through */
            case '\n':
                if (length == 0 || has_text == 0) {
                    has_text = 0;
                    break;
                }
                /* fall through */
            case '\0':
                line[length] = 0;
                return length;
            case '"':
                quoted = 1 - quoted;
                has_text = 1;
                line[length++] = character;
                break;
            case ';':
                if (quoted == 0) {
                    if (length == 0 || has_text == 0) {
                        end_of_line = 0;
                        do {
                            character = NuFileReadWChar(file);
                            switch (character) {
                                case '\r':
                                    NuFileReadWChar(file);
                                    /* fall through */
                                case '\n':
                                case '\0':
                                    end_of_line = 1;
                                    break;
                                default:
                                    break;
                            }
                        } while (end_of_line == 0);
                        length = 0;
                        has_text = 0;
                        break;
                    }

                    do {
                        character = NuFileReadWChar(file);
                        switch (character) {
                            case '\r':
                                NuFileReadWChar(file);
                                /* fall through */
                            case '\n':
                            case '\0':
                                line[length] = 0;
                                return length;
                            default:
                                break;
                        }
                    } while (1);

                    return length;
                }
                /* fall through */
            default:
                has_text = 1;
                /* fall through */
            case ' ':
            case '\t':
                if (has_text != 0) {
                    line[length++] = character;
                }
                break;
        }
    }
}

// from lb1 nu2api/nucore/nufile_gen.cpp
extern "C" void *NuFileLoad(char *filepath) {
    int buffering;
    int file;
    int size;
    void *buf;

    buffering = nufile_buffering_enabled;
    buf = NULL;
    nufile_buffering_enabled = 0;
    file = NuFileOpen(filepath, 0);
    if (file != 0) {
        size = (int)NuFileOpenSize(file);
        if (size > 0) {
            buf = NuMemAllocFn(size, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0x678);
            if (buf != NULL) {
                NuFileRead(file, buf, size);
            }
        }
        NuFileClose(file);
    }
    nufile_buffering_enabled = buffering;
    return buf;
}

extern int g_nuPadUnkb03888;

extern u16 *bad_fluff;

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len, i32 pre_pad) {
    NUFILEPAKHDR *hdr;
    i32 len;
    u32 stored_sum;

    fpk_err = 0;
    if (alignment > 0x2000) {
        Unk_006a9510();
        fpk_err = 5;
        return NULL;
    }
    alignment = alignment > 4 ? alignment : 4;
    buf->addr = (buf->addr + alignment - 1) & ~(alignment - 1);
    hdr = (NUFILEPAKHDR *)buf->void_ptr;
    len = NuFileLoadBuffer(filepath, hdr, buf_end.addr - buf->addr);
    buf->addr += len;
    if (len == 0) {
        fpk_err = 1;
        return NULL;
    }
    if (len != hdr->file_size) {
        Unk_006a9510();
        fpk_err = 5;
        return NULL;
    }

    switch (hdr->type) {
        case 0x12345678:
            break;
        case 0x12345679:
            stored_sum = hdr->checksum;
            hdr->checksum = 0;
            if (stored_sum != CalcChecksum(hdr, len)) {
                Unk_006a9510();
                fpk_err = 3;
                return NULL;
            }
            break;
        case 0x1234567a:
            stored_sum = hdr->checksum;
            hdr->checksum = 0;
            if (stored_sum != CalcChecksum(hdr, len)) {
                Unk_006a9510();
                fpk_err = 3;
                return NULL;
            }
            if ((hdr->flags & 1) != 0) {
                if (key != NULL) {
                    DecryptData(hdr, len, key, key_len);
                    stored_sum = hdr->decrypted_checksum;
                    hdr->decrypted_checksum = 0;
                    if (stored_sum == CalcChecksum(hdr, len)) {
                        break;
                    }
                }
                Unk_006a9510();
                fpk_err = 6;
                return NULL;
            }
            break;
        default:
            Unk_006a9510(hdr->type);
            fpk_err = 4;
            return NULL;
    }

    if (pre_pad != 0) {
        NUFILEPAKITEM *items = GetItems(hdr);
        u32 end;
        u32 i;

        end = (((u32)hdr + items[0].data_offset + pre_pad + items[0].alignment - 1) & ~(items[0].alignment - 1)) + items[0].size;
        for (i = 1; i < hdr->item_count; i++) {
            end = ((end + pre_pad + items[i].alignment - 1) & ~(items[i].alignment - 1)) + items[i].size;
        }
        if (end >= buf_end.addr) {
            fpk_err = 7;
            return NULL;
        }
        buf->addr = end;
        for (i = hdr->item_count; i != 0;) {
            unsigned char *src;
            unsigned char *dst;

            i--;
            src = (unsigned char *)hdr + items[i].data_offset;
            dst = (unsigned char *)((end - items[i].size) & ~(items[i].alignment - 1));
            PCByteCopy(dst, src, items[i].size);
            items[i].data_offset += dst - src;
            end = (u32)dst - pre_pad;
        }
    }
    return hdr;
}

extern int nufile_try_packed;

int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);

extern "C" int NuPPGetSize(int file) {
    int size;
    int original_position;
    NUPPHEADER header;
    original_position = (int)NuFileSeek(file, 0, 1);
    NuFileSeek(file, 0, 0);
    NuFileRead(file, &header, sizeof(header));
    if (header.magic == 0x02434e52) {
        header.unpacked_size = NUPP_SWAP32(header.unpacked_size);
        header.packed_size = NUPP_SWAP32(header.packed_size) + 6;
        size = header.unpacked_size;
    } else {
        size = (int)NuFileOpenSize(file);
    }
    NuFileSeek(file, original_position, 0);
    return size;
}

extern "C" void NuPPUnpack(void *source, void *destination);

// NuFileSeek's whence 0 path as NuPPLoadBuffer has it inlined: the mem and dat
// levels are inlined too, and the dat file's own seek stays a call.
static __int64 NuDatFileSeekLoad(int file, __int64 offset) {
    NuFileUnkae4ed0 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &g_nuFileUnkae4ed0[file];
    open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    offset_in_dat = offset + info->i8;
    __int64 (*const seek)(int, __int64, int) = NuFileSeek;
    info->i10 = seek(open_info->dat_file, offset_in_dat, 0);
    open_info->pos = info->i10;
    return info->i10;
}

static __int64 NuMemFileSeekLoad(int file, __int64 offset) {
    if (file >= 0x800) {
        return NuDatFileSeekLoad(file, offset);
    }
    file -= 0x400;
    memfiles[file].i8 = memfiles[file].start + (int)offset;
    return memfiles[file].i8 - memfiles[file].start;
}

static __int64 NuFileSeekLoad(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeekLoad(file, offset);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        info->pos = offset;
        return info->pos;
    }
    return NuPSFileLSeek(file, offset, 0);
}

int NuPPLoadBuffer(int file, void *buf, int buf_size) {
    int size;
    int loaded;
    unsigned char *source;
    NUPPHEADER header;
    do {
        while (NuFileSeekLoad(file, 0) < 0) {
            Unk_006a9510();
        }
        loaded = NuFileRead(file, &header, sizeof(header));
        if (loaded < 0) {
            Unk_006a9510();
        }
    } while (loaded < 0);
    if (header.magic == 0x02434e52) {
        header.unpacked_size = NUPP_SWAP32(header.unpacked_size);
        header.packed_size = NUPP_SWAP32(header.packed_size) + 18;
        source = (unsigned char *)buf;
        source += header.unpacked_size + 256;
        source -= header.packed_size;
        do {
            Unk_006a9510();
            while (NuFileSeekLoad(file, 4) < 0) {
                Unk_006a9510();
            }
            Unk_006a9510();
            loaded = NuFileRead(file, source, header.packed_size - 4);
            if (loaded < 0) {
                Unk_006a9510(loaded);
            }
        } while (loaded < 0);
        NuPPUnpack(source - 4, buf);
        Unk_006a9510(header.packed_size, header.unpacked_size, 0);
        size = header.unpacked_size;
    } else {
        size = (int)NuFileOpenSize(file);
        if (size > buf_size) {
            NuFileError(buf_size, size);
        }
        do {
            while (NuFileSeekLoad(file, 0) < 0) {
                Unk_006a9510();
            }
            loaded = NuFileRead(file, buf, size);
            if (loaded < 0) {
                Unk_006a9510();
            }
        } while (loaded < 0);
    }
    return size;
}

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size) {
    int file;
    int loaded;

    nufile_lasterror = 0;
    loaded = 0;
    if (curr_dat != 0) {
        loaded = NuDatFileLoadBuffer(curr_dat, filepath, buf, buf_size);
        if (nufile_lasterror == -1) {
            return 0;
        }
    }
    if (loaded == 0) {
        if (NuFileExists(filepath)) {
            file = NuFileOpen(filepath, 0);
            if (file != 0) {
                if (nufile_try_packed) {
                    loaded = NuPPLoadBuffer(file, buf, buf_size);
                } else {
                    loaded = (int)NuFileOpenSize(file);
                    if (loaded <= buf_size && loaded != 0) {
                        while (NuFileRead(file, buf, loaded) < 0) {
                            Unk_006a9510();
                            while (NuFileSeek(file, 0, 0) < 0) {
                                Unk_006a9510();
                            }
                        }
                    } else {
                        nufile_lasterror = -1;
                        loaded = 0;
                    }
                }
                NuFileClose(file);
            } else {
                nufile_lasterror = -3;
            }
        } else {
            nufile_lasterror = -2;
        }
    }
    return loaded;
}

int NuFileLoadBufferVP(char *filepath, VARIPTR *buf, VARIPTR *buf_end) {
    int len;

    len = NuFileLoadBuffer(filepath, buf->void_ptr, buf_end->addr - buf->addr);
    buf->addr += len;
    return len;
}

int NuFileCopyEx(char *dst, char *src, void *buf, int buf_size) {
    int in;
    int out;
    int size;
    int n;
    int total;

    total = 0;
    in = NuFileOpen(src, 0);
    out = NuFileOpen(dst, 1);
    if (in != 0) {
        if (out != 0) {
            size = (int)NuFileOpenSize(in);
            if (size != 0) {
                do {
                    n = NuFileRead(in, buf, size < buf_size ? size : buf_size);
                    NuFileWrite(out, buf, n);
                    total += n;
                    size -= n;
                } while (size != 0);
            }
        }
        NuFileClose(in);
    }
    if (out != 0) {
        NuFileClose(out);
    }
    return total;
}

int NuFileCopy(char *dst, char *src) {
    char buf[0x400];

    return NuFileCopyEx(dst, src, buf, 0x400);
}

void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len, i32 pre_pad);

void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, 0);
}

void *NuFilePakLoadKey(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, key, key_len, 0);
}

void *NuFilePakLoadPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, i32 pre_pad) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, pre_pad);
}

extern NuFileUnklb1x_0b0_0878 g_nuFileUnklb1x_0b0_0878[1];

void NuUnicodeToUTF8(unsigned char *dst, const u16 *src);

void NuUTF8ToUnicode(u16 *dst, unsigned char *src);

extern int NuFile_SwapEndianOnWrite;

extern "C" void Unk_006a9500(...);

// NuMemFileSeek's whence 0 path. The dat seek under it stays a call, as the
// original's recursion guard leaves it.
static __forceinline __int64 NuMemFileSeekFromDat(int file, __int64 offset) {
    if (file >= 0x800) {
        __int64 (*const seek)(int, __int64, int) = NuDatFileSeek;
        return seek(file, offset, 0);
    }
    file -= 0x400;
    memfiles[file].i8 = memfiles[file].start + (int)offset;
    return memfiles[file].i8 - memfiles[file].start;
}

static __forceinline __int64 NuFileSeekFromDat(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeekFromDat(file, (int)offset);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        info->pos = offset;
        return info->pos;
    }
    return NuPSFileLSeek(file, offset, 0);
}

// NuDatFileSeek's whence 0 path, inlined with the checked NuFileSeek.
static __forceinline __int64 NuDatFileSeekStart(int file, __int64 offset) {
    NuFileUnkae4ed0 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &g_nuFileUnkae4ed0[file];
    open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    offset_in_dat = offset + info->i8;
    info->i10 = NuFileSeekFromDat(open_info->dat_file, offset_in_dat);
    open_info->pos = info->i10;
    return info->i10;
}

i32 NuRndrBeginScene(i32);

class NuRndrFrameLightsUnk {
  public:
    void ResetUnk006e1e70();
};

extern i32 SoundVoiceEnabledGate; // app active

i32 NuStrICmpW(NUWCHAR *a, NUWCHAR *b);

extern "C" int NuFParGetLine(NUFPAR *parser);

extern "C" NUFPAR *NuFParOpen(int file_handle);

extern "C" nuqthdr_s *NuQTRead(char *path, u8 **cursor, u8 **end) {
    nuqthdr_s *header = (nuqthdr_s *)(((unsigned int)*cursor + 15) & ~15u);
    *cursor = (u8 *)header;
    i32 size = NuFileLoadBuffer(path, *cursor, *end - *cursor);
    if (size != 0) {
        *cursor += size;
        NuQTFixAddress(header);
        return header;
    }
    return NULL;
}

int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language);

int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end);

int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language) {
    int parse_buf_size;
    NUSTRINGBANK *bank;
    NUWCHAR label_utf16[0x40];
    NUWCHAR lang_utf16[0x40];
    void *mem_buf;
    int bytes_read;
    char *word_buf;
    char *line_buf;
    char *tmp_buf;
    int mem_file;
    NUFPAR *parser;
    NUSTRING *strings;
    int column;
    int label_column;
    int lang_column;
    int len;
    int i;
    int max_strings;

    label_column = -1;
    lang_column = -1;
    i = 0;
    max_strings = 0;
    word_buf = NULL;
    line_buf = NULL;
    tmp_buf = NULL;
    parse_buf_size = 0x8000;
    strings = NULL;
    bank = &StringBank[g_nuPadUnkb0386c];

    NuAsciiToUnicode(label_utf16, label);
    NuAsciiToUnicode(lang_utf16, language);

    if (bank->strings != NULL) {
        NuFileError();
    }
    bank->strings = NULL;
    bank->max_strings = 0;
    bank->string_count = 0;

    if ((buf_end.addr - buf->addr) < 0x14b000) {
        NuFileError();
    }

    mem_buf = (void *)(buf_end.addr - 0x100000);
    bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x100000);
    if (0x100000 - bytes_read < 0x18000) {
        NuFileError();
    }

    word_buf = (char *)((unsigned int)mem_buf + bytes_read);
    line_buf = word_buf + parse_buf_size;
    tmp_buf = (char *)((unsigned int)mem_buf + bytes_read + parse_buf_size + parse_buf_size);

    mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (mem_file != 0) {
        parser = NuFParOpen(mem_file);
        if (parser != NULL) {
            parser->word_buf = word_buf;
            parser->line_buf = line_buf;
            parser->line_buf_size = parse_buf_size;
            parser->word_buf_size = parse_buf_size;
            while (NuFParGetLine(parser) != 0) {
                max_strings++;
            }
            NuFParClose(parser);
        }
        NuFileClose(mem_file);
    }

    strings = (NUSTRING *)((buf->addr + 3) & ~3);
    buf->addr = (buf->addr + 3) & ~3;
    buf->addr = buf->addr + max_strings * sizeof(NUSTRING);

    mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (mem_file != 0) {
        parser = NuFParOpen(mem_file);
        if (parser != NULL) {
            parser->word_buf = word_buf;
            parser->line_buf = line_buf;
            parser->line_buf_size = parse_buf_size;
            parser->word_buf_size = parse_buf_size;

            while (NuFParGetLine(parser) != 0) {
                column = 0;
                while (NuFParGetWord(parser) != 0) {
                    char *word = parser->word_buf;
                    if (parser->is_utf16) {
                        if (NuStrICmpW((NUWCHAR *)word, label_utf16) == 0) {
                            label_column = column;
                        }
                        if (NuStrICmpW((NUWCHAR *)word, lang_utf16) == 0) {
                            lang_column = column;
                        }
                    } else {
                        if (NuStrICmp(word, label) == 0) {
                            label_column = column;
                        }
                        if (NuStrICmp(word, language) == 0) {
                            lang_column = column;
                        }
                    }
                    column++;
                }
                if (label_column >= 0 && lang_column >= 0) {
                    break;
                }
            }

            if (label_column >= 0 && lang_column >= 0) {
                while (NuFParGetLine(parser) != 0) {
                    column = 0;
                    while (NuFParGetWord(parser) != 0) {
                        if (column == label_column) {
                            if (parser->is_utf16) {
                                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                                strings[i].id = buf->char_ptr;
                                buf->addr += len * sizeof(char);
                                NuUnicodeToAscii(strings[i].id, (NUWCHAR *)parser->word_buf);
                            } else {
                                len = NuStrLen(parser->word_buf) + 1;
                                strings[i].id = buf->char_ptr;
                                buf->addr += len * sizeof(char);
                                // Exact, but this spelling is a guess: the __assume keeps `id`
                                // a variable of its own, so `label_column` stays on the stack.
                                char *id = strings[i].id;
                                __assume(id != NULL);
                                NuStrCpy(id, parser->word_buf);
                            }
                        }
                        if (column == lang_column) {
                            if (g_nuPadUnk9707e8 == 1) {
                                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                                strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                                buf->addr = (buf->addr + 1) & ~1;
                                buf->addr += len * 2;
                                NuStrCpyW(strings[i].str_utf16, (NUWCHAR *)parser->word_buf);
                            } else {
                                if (parser->is_utf16) {
                                    NuUnicodeToUTF8((unsigned char *)tmp_buf, (NUWCHAR *)parser->word_buf);
                                } else {
                                    NuStrCpy(tmp_buf, parser->word_buf);
                                }
                                len = NuStrLen(tmp_buf) + 1;
                                strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                                buf->addr = (buf->addr + 1) & ~1;
                                buf->addr += len;
                                NuStrCpy((char *)strings[i].str_utf16, tmp_buf);
                            }
                        }
                        column++;
                        if (column > label_column && column > lang_column) {
                            if (strings[i].id != NULL && strings[i].str_utf16 != NULL) {
                                i++;
                            } else {
                                strings[i].id = NULL;
                                strings[i].str_utf16 = NULL;
                            }
                            break;
                        }
                    }
                }
            }

            NuFParClose(parser);
            bank->strings = strings;
            bank->string_count = i;
            bank->max_strings = max_strings;
        }
        NuFileClose(mem_file);
    }
    return bank->string_count;
}

int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
    int i;
    int max_strings;
    NUSTRING *strings = NULL;
    NUSTRINGBANK *bank = &StringBank[g_nuPadUnkb0386c];
    char *tmp_buf = NULL;
    void *mem_buf;
    int bytes_read;
    int mem_file;
    NUFPAR *parser;
    int len;

    if (bank->strings != NULL) {
        NuFileError();
    }
    bank->strings = NULL;
    bank->max_strings = 0;
    bank->string_count = 0;
    i = max_strings = 0;
    mem_buf = (void *)(buf_end.addr - 0x100000);
    bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x100000);
    if (0x100000 - bytes_read < 0x8000) {
        NuFileError();
    }
    tmp_buf = (char *)((unsigned int)mem_buf + bytes_read);
    mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (mem_file != 0) {
        parser = NuFParOpen(mem_file);
        if (parser != NULL) {
            while (NuFParGetLine(parser) != 0) {
                max_strings++;
            }
            NuFParClose(parser);
        }
        NuFileClose(mem_file);
    }

    strings = (NUSTRING *)((buf->addr + 3) & ~3);
    buf->addr = (buf->addr + 3) & ~3;
    buf->addr += max_strings * sizeof(NUSTRING);
    mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (mem_file != 0) {
        parser = NuFParOpen(mem_file);
        if (parser != NULL) {
            while (NuFParGetLine(parser) != 0) {
                NuFParGetWord(parser);
                NuFParGetWord(parser);
                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                strings[i].id = buf->char_ptr;
                buf->addr += len;
                NuUnicodeToAscii(strings[i].id, (NUWCHAR *)parser->word_buf);
                NuFParGetWord(parser);
                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                buf->addr = (buf->addr + 1) & ~1;
                buf->addr += len * 2;
                NuStrCpyW(strings[i].str_utf16, (NUWCHAR *)parser->word_buf);

                if (g_nuPadUnk9707e8 == 1) {
                    len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                    strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                    buf->addr = (buf->addr + 1) & ~1;
                    buf->addr += len * 2;
                    // NuStrCpyW, open-coded: our cl stops inlining it here.
                    {
                        NUWCHAR *d = strings[i].str_utf16;
                        NUWCHAR *src = (NUWCHAR *)parser->word_buf;
                        if (src == NULL) {
                            *d = 0;
                        } else {
                            do {
                                *d++ = *src;
                            } while (*src++);
                        }
                    }
                } else {
                    NuUnicodeToUTF8((unsigned char *)tmp_buf, (NUWCHAR *)parser->word_buf);
                    len = NuStrLen(tmp_buf) + 1;
                    strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                    buf->addr = (buf->addr + 1) & ~1;
                    buf->addr += len;
                    NuStrCpy((char *)strings[i].str_utf16, tmp_buf);
                }
                i++;
            }
            NuFParClose(parser);
            bank->strings = strings;
            bank->string_count = i;
            bank->max_strings = max_strings;
        }
        NuFileClose(mem_file);
    }
    return bank->string_count;
}

int NuStringTableLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
    int is_csv = 0;
    char *extension;
    if ((extension = NuStrRChr(filepath, '.')) != NULL) {
        if (NuStrICmp(extension, ".csv") == 0) {
            is_csv = 1;
        }
    }
    if (is_csv) {
        return NuStringTableLoadCSV(filepath, buf, buf_end, "LABEL", "ENGLISH");
    } else {
        return NuStringTableLoadTXT(filepath, buf, buf_end);
    }
}

void NuPadWStrCpyLower(u16 *dst, const u16 *src);
static int NumBadWords;

void NuStringFilterLoad(char *path, VARIPTR *buf, VARIPTR buf_end) {
    int count;
    int i;
    int length;
    int j;
    void *mem_buf;
    int bytes_read;
    int file;
    NUFPAR *parser;
    NUWCHAR word[128];

    if ((buf_end.addr - buf->addr) < 0x100000) {
        NuFileError(path);
    }
    mem_buf = (void *)(buf_end.addr - 0x100000);
    bytes_read = NuFileLoadBuffer(path, mem_buf, 0x100000);
    count = 0;
    file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (file != 0) {
        parser = NuFParOpen(file);
        if (parser != NULL) {
            do {
                if (NuFParGetWord(parser) > 0) {
                    count++;
                }
            } while (NuFParGetLine(parser) != 0);
            NuFParClose(parser);
        }
        NuFileClose(file);
    }
    BadWords = (NUWCHAR **)((buf->addr + 3) & ~3);
    buf->addr = (buf->addr + 3) & ~3;
    buf->addr += (count + 1) * sizeof(NUWCHAR *);
    memset(BadWords, 0, (count + 1) * sizeof(NUWCHAR *));
    i = 0;
    file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (file != 0) {
        parser = NuFParOpen(file);
        if (parser != NULL) {
            do {
                if (NuFParGetWord(parser) > 0) {
                    NuUTF8ToUnicode(word, (unsigned char *)parser->word_buf);
                    length = NuStrLenW(word);
                    if (length < 4) {
                        for (j = length; j >= 0; j--) {
                            word[j + 1] = word[j];
                        }
                        word[0] = '!';
                        length++;
                    }
                    length++;
                    BadWords[i] = (NUWCHAR *)((buf->addr + 1) & ~1);
                    buf->addr = (buf->addr + 1) & ~1;
                    buf->addr += length * 2;
                    NuPadWStrCpyLower(BadWords[i], word);
                    i++;
                }
            } while (NuFParGetLine(parser) != 0 && i < count);
            NuFParClose(parser);
        }
        NuFileClose(file);
    }
    NumBadWords = i;
}
