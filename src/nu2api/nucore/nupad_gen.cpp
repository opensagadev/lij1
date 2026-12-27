// nu2api/nucore/nupad_gen.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nufile/nupsfile.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static u8 NuToLower(u8 c);

// Empty debug hook; the original's callers know it clobbers nothing, so it
// is defined (not inlined) in this TU.
// Not paired with a LIJ1 address: the functions here need it.
static void Unk006a94f0(...) {
}

void Unk_InlineUser_006a94f0(char *message) {
    Unk006a94f0(message);
}

// Second empty debug hook (get_tok_rdpf's unknown-character report).
// Not paired with a LIJ1 address: the functions here need it.
static void Unk006a9500(...) {
}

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

// Not paired with a LIJ1 address: the functions here need it.
inline void NuPadUnk006ae2e0::setExternalMemoryPool(void *pool, unsigned long size) {
    if (b0 && ic) {
        delete (char *)ic;
    }
    i4 = (int)pool;
    ic = (int)pool;
    b0 = 0;
    i8 = (int)pool + size;
}

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

typedef u16 NUWCHAR16;

i32 NuFParGetWord(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x006b1880
f32 NuFParGetFloat(NUFPAR *parser) {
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

// GLOBAL: LEGOINDY 0x00ae5290
// Annotated (static) in nucore/nupad_gen.cpp, the real TU of this file.
extern i32 old_line_pos;

// FUNCTION: LEGOINDY 0x006b1920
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

// FUNCTION: LEGOINDY 0x006b19e0
void NuFParGetOptionalFloat2(NUFPAR *parser, f32 *value) {
    NuFParGetWord(parser);
    if (value != 0 && parser->word_buf[0] >= '0' && parser->word_buf[0] <= '9') {
        *value = NuAToF(parser->word_buf);
    } else {
        parser->line_pos = old_line_pos;
    }
}

// FUNCTION: LEGOINDY 0x006b1a30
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

typedef struct numemblk_s {
    numemblklink_s *free_list; // 0x00
    u32 stride;                // 0x04
    i32 capacity;              // 0x08
    u16 flags;                 // 0x0c, 1 = external storage
    i16 free_count;            // 0x0e
} NUMEMBLK;

NUMEMBLK *NuMemBlkCreateEx(i32 element_size, i32 count, u32 alignment_mask, void *storage);

static i32 NuMemBlkSize(i32 element_size, i32 count, i32 alignment_mask) {
    i32 header_size = (sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask;
    i32 stride = (element_size + alignment_mask) & ~alignment_mask;
    return stride * count + header_size;
}

// from lb1 nu2api/nucore/numemblk_gen.cpp
// FUNCTION: LEGOINDY 0x006b1ae0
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

static void ImplodeInitGetBits(void) {
    implode_bitbuf = 0;
    subbitbuf = 0;
    bitcount = 0;

    ImplodeFillBuf(0x20);
}

extern unsigned int blocksize;

static void ImplodeHufDecodeStart(void) {
    ImplodeInitGetBits();

    blocksize = 0;
}

extern int bytes_to_copy;

// from lb1 nu2api/nucore/implode_unk.cpp
// FUNCTION: LEGOINDY 0x006b2be0
static void decode_start(void) {
    ImplodeHufDecodeStart();
    bytes_to_copy = 0;
}

void Unk_InlineUser_006b2be0(void) {
    decode_start();
}

// FUNCTION: LEGOINDY 0x006b2fc0
NuPadUnk006ae2e0::NuPadUnk006ae2e0(int start, int length) {
    i4 = start;
    ic = start;
    b0 = 0;
    i8 = start + length;
}

// pool[1] is the caller's allocation cursor (pool[0] unknown).
// FUNCTION: LEGOINDY 0x006b2f60
void NuPadUnk006ae2e0::SetPool(int *pool, int size) {
    int align = size < 0x10 ? size : 0x10;
    int start = (pool[1] + align - 1) & ~(align - 1);
    pool[1] = start + size;
    setExternalMemoryPool((void *)start, size);
}

// FUNCTION: LEGOINDY 0x006b2fe0
NuPadUnk006ae2e0::NuPadUnk006ae2e0(int *pool, int size) {
    b0 = 0;
    i4 = 0;
    i8 = 0;
    ic = 0;
    SetPool(pool, size);
}

// Not paired with a LIJ1 address: the functions here need it.
inline void NuStrCat(char *dst, const char *src) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline int NuStrCpy(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

// Not paired with a LIJ1 address: the functions here need it.
static char *NuStrChr(char *s, char c) {
    for (; *s; s++) {
        if (*s == c) {
            return s;
        }
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
int NuStrLen_nupad(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// Not paired with a LIJ1 address: the functions here need it.
inline int NuStrNCmp(const char *a, const char *b, int n) {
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
            n = NuStrLen_nupad(a);
        } else if (n == -2) {
            n = NuStrLen_nupad(b);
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuStrLenW(const unsigned short *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// Not paired with a LIJ1 address: the functions here need it.
static unsigned char NuToUpper(unsigned char c) {
    if ((unsigned char)(c - 'a') <= 'z' - 'a' || c >= 0xe0) {
        c -= 0x20;
    }
    return c;
}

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

// GLOBAL: LEGOINDY 0x00b03848
extern NUSTRINGBANK StringBank[3];
// GLOBAL: LEGOINDY 0x009707ec
extern NUWCHAR *NuBlankString;

// FUNCTION: LEGOINDY 0x006b34f0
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

// FUNCTION: LEGOINDY 0x006b3560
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

// FUNCTION: LEGOINDY 0x006b3960
i32 Unk_006b3960(void) {
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
inline char *NuStrRChr(char *s, char c) {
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

int NuAsciiToUnicode(unsigned short *dst, const char *src);

int NuStrLenW(const unsigned short *s);

// FUNCTION: LEGOINDY 0x006b33e0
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

#pragma auto_inline(off)
#pragma auto_inline(on)

// Not paired with a LIJ1 address: the functions here need it.
inline char *NuStrStr(char *haystack, const char *needle) {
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
    FILEINFO *file_info;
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
NuFileUnkafaff0 g_nuFileUnkafaff0[20];
// GLOBAL: LEGOINDY 0x00ae4ed0
NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];

int Unklb1x006d3060(int file);

int Unklb1x006d2fe0(int file, int offset, int whence);

// Not paired with a LIJ1 address: the functions here need it.
inline __int64 NuFileOpenSize(int id) {
    if (id >= 0x2000) {
        return Unklb1x006d3060(id);
    }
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
        return g_nuFileUnkafaff0[id - 0x400].end - g_nuFileUnkafaff0[id - 0x400].start;
    }
    return file_info[id - 1].file_len;
}

// FUNCTION: LEGOINDY 0x006b0310
__int64 NuMemFilePos(int id) {
    if (id >= 0x800) {
        NuFileUnkae4ed0 *e = &g_nuFileUnkae4ed0[id - 0x800];
        return e->i10 - e->i8;
    }
    id -= 0x400;
    return g_nuFileUnkafaff0[id].i8 - g_nuFileUnkafaff0[id].start;
}

// FUNCTION: LEGOINDY 0x006b02c0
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
    g_nuFileUnkafaff0[id - 0x400].i10 = 0;
}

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

// FUNCTION: LEGOINDY 0x006b37d0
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

// GLOBAL: LEGOINDY 0x00970760
extern char *iop_image_name;

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

// FUNCTION: LEGOINDY 0x006b00b0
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

// FUNCTION: LEGOINDY 0x006b0170
void NuFileGetCurrentDllPath(char *dest) {
    NuStrCpy(dest, g_unk00970768->root);
    NuStrCat(dest, g_unk00970768->dll_dir);
    NuFileUpCase(g_unk00970768, dest + NuStrLen_nupad(g_unk00970768->root));
}

// FUNCTION: LEGOINDY 0x006b0200
void NuFileSetCurrentDllDirectory(char *path) {
    char *separator = "\\";
    if (*path != '\0') {
        NuStrCpy(g_unk00970768->dll_dir, path);
        NuStrCat(g_unk00970768->dll_dir, separator);
    } else {
        g_unk00970768->dll_dir[0] = '\0';
    }
}

// FUNCTION: LEGOINDY 0x006b0760
int NuFileAppendPath(char *dest, char *path, char *name) {
    NuStrCpy(dest, path);
    int length = strlen(dest);
    char *end = dest + length;
    // The original reads past the terminator before writing the separator.
    if (*end++ != '\\' && *end++ != '/') {
        *end++ = '\\';
    }
    NuStrCpy(end, name);
    return NuStrLen_nupad(dest);
}

// FUNCTION: LEGOINDY 0x006b0800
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
    return NuStrLen_nupad(dest);
}

// FUNCTION: LEGOINDY 0x006b0870
int NuFileExtractExt(char *dest, char *path) {
    char *start = strrchr(path, '.');
    if (start != NULL) {
        ++start;
    } else {
        start = path;
    }
    NuStrCpy(dest, start);
    return NuStrLen_nupad(dest);
}

__int64 NuFilePos(int file);

// FUNCTION: LEGOINDY 0x006b0480
int NuFileEOF(int file) {
    __int64 position = NuFilePos(file);
    __int64 size = NuFileOpenSize(file);
    return position >= size;
}

static int NuFileWrite(int file, void *data, int size);

// FUNCTION: LEGOINDY 0x006b0c60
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

// FUNCTION: LEGOINDY 0x006afe70
void FixFilenamePath(char *path) {
    char *p;
    char *q;

    while (NuStrStr(path, "../") == path || NuStrStr(path, "..\\") == path) {
        path += NuStrLen_nupad("../");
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

// FUNCTION: LEGOINDY 0x006aff40
NUFILEDEVICE *AddDevice(NUFILEDEVICE *device) {
    devices[numdevices] = *device;
    NuStrCpy(devices[numdevices].app_dir, g_unk00970768->app_dir);
    NuStrCpy(devices[numdevices].sys_dir, g_unk00970768->sys_dir);
    NuStrCpy(devices[numdevices].dll_dir, g_unk00970768->dll_dir);
    ++numdevices;
    return &devices[numdevices - 1];
}

// FUNCTION: LEGOINDY 0x006b0010
extern "C" void NuFileGetAppDirectory(char *dest) {
    NuStrCpy(dest, g_unk00970768->app_dir);
}

// FUNCTION: LEGOINDY 0x006b0040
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

// from saga-pc nu2api/nucore_includes.c
// Not paired with a LIJ1 address: the functions here need it.
inline int NuStrNCpy(char *dst, const char *src, int n) {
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

// Not paired with a LIJ1 address: the functions here need it.
int NuIsAlNum_nupad(char c) {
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

// Same range tests as NuToUpper above (ASCII plus the Latin-1 letters).
#define NU_IS_LOWER(c) ((unsigned char)((c) - 'a') <= 'z' - 'a' || (unsigned char)(c) >= 0xe0)
#define NU_IS_UPPER(c) ((unsigned char)((c) - 'A') <= 'Z' - 'A' || (unsigned char)((c) + 0x40) <= 0x1f)

// FUNCTION: LEGOINDY 0x006b3010
int NuStrICmpWC(char *pattern, char *text, char *wildcard) {
    int index;
    char a, b;
    int suffix_length, text_length, wildcard_length;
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
        suffix_length = NuStrLen_nupad(pattern);
        text_length = NuStrLen_nupad(text);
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
// FUNCTION: LEGOINDY 0x006b3140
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

// GLOBAL: LEGOINDY 0x00b03844
int g_nuStrUnkb03844;

// Debug counter of exact string matches (name unknown, no callers).
// FUNCTION: LEGOINDY 0x006b31c0
void NuStrUnk006b31c0(const char *a, const char *b) {
    if (NuStrCmp(a, b) == 0) {
        g_nuStrUnkb03844++;
    }
}

// FUNCTION: LEGOINDY 0x006b31e0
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

// FUNCTION: LEGOINDY 0x006b3250
int NuStrNICmp(const char *a, const char *b, int n) {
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
            n = NuStrLen_nupad(a);
        } else if (n == -2) {
            n = NuStrLen_nupad(b);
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

// FUNCTION: LEGOINDY 0x006b32f0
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

// FUNCTION: LEGOINDY 0x006b3380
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

// FUNCTION: LEGOINDY 0x006b3470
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

// FUNCTION: LEGOINDY 0x006b34b0
void NuStrToLower(char *str) {
    char *cursor = str;
    while (*cursor != 0) {
        *cursor = NuToLower(*cursor);
        ++cursor;
    }
}

// FUNCTION: LEGOINDY 0x006b3330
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

// File extension table (saga nu2api/nufile/nufile.cpp, PC order).
typedef struct fileextinfo_s {
    char extension[13];
    char type;
    char platform;
    char len;
} FILEEXTINFO;

// GLOBAL: LEGOINDY 0x00aedad0
static FILEEXTINFO extensions[0x60];
// GLOBAL: LEGOINDY 0x00ad8580
static int num_extensions;
// GLOBAL: LEGOINDY 0x00970750
extern int g_unk00970750;

int IsUnk00920825Set(void);

// FUNCTION: LEGOINDY 0x006b0e20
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

// FUNCTION: LEGOINDY 0x006b0e80
static void AddExtension(char *extension, int type, int platform) {
    FILEEXTINFO *next = &extensions[num_extensions];
    int len = NuStrLen_nupad(extension);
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

// FUNCTION: LEGOINDY 0x006b0ed0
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

// FUNCTION: LEGOINDY 0x006b1340
extern "C" void NuFileExtInit(void) {
    NuFileExtInitEx(IsUnk00920825Set() == 0);
}

// FUNCTION: LEGOINDY 0x006b1360
static FILEEXTINFO *NuFileExtGetInfo(char *path, int path_len) {
    if (path_len == 0) {
        path_len = NuStrLen_nupad(path);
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

// FUNCTION: LEGOINDY 0x006b13c0
extern "C" int NuFileExtGetType(char *path, int path_len) {
    FILEEXTINFO *info = NuFileExtGetInfo(path, path_len);
    if (info != 0) {
        return info->type;
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006b13e0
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

// FUNCTION: LEGOINDY 0x006b1490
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

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

// FUNCTION: LEGOINDY 0x006b0360
__int64 NuMemFileSeek(int file, __int64 offset, int whence) {
    if (file >= 0x800) {
        return NuDatFileSeek(file, offset, whence);
    }
    file -= 0x400;
    switch (whence) {
        default:
            g_nuFileUnkafaff0[file].i8 = g_nuFileUnkafaff0[file].start + (int)offset;
            break;
        case 1:
            g_nuFileUnkafaff0[file].i8 = g_nuFileUnkafaff0[file].i8 + (int)offset;
            break;
        case 2:
            g_nuFileUnkafaff0[file].i8 = g_nuFileUnkafaff0[file].end - (int)offset;
            break;
    }
    return g_nuFileUnkafaff0[file].i8 - g_nuFileUnkafaff0[file].start;
}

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

void NuPSFileInitDevices(int device_id, int reboot_iop, int eject);
// GLOBAL: LEGOINDY 0x00ad8590
int file_criticalsection;
// GLOBAL: LEGOINDY 0x00b017a0
static volatile NuFileUnkae4ed0 *unpack_file_info;
// GLOBAL: LEGOINDY 0x00afb180
static volatile NUDATOPENFILEINFO *unpack_file_odi;
// GLOBAL: LEGOINDY 0x00ad8588
static volatile __int64 unpack_file_pos;
// GLOBAL: LEGOINDY 0x00aee0d0
static int decode_buffer_left;
// GLOBAL: LEGOINDY 0x00ad8598
static char read_buffer[0xc000];
// GLOBAL: LEGOINDY 0x00af9ff8
static volatile int read_buffer_size;
// GLOBAL: LEGOINDY 0x00b01798
static volatile int read_buffer_decoded_size;

// Not paired with a LIJ1 address: the functions here need it.
static void NuDatFileDecodeInit(void) {
    unpack_file_info = 0;
    unpack_file_odi = 0;
    unpack_file_pos = -1;
}

// Not paired with a LIJ1 address: the functions here need it.
static void NuDatFileDecodeNewFile(NuFileUnkae4ed0 *file, NUDATOPENFILEINFO *open_file) {
    unpack_file_info = file;
    unpack_file_odi = open_file;
    unpack_file_pos = file->i8;
    decode_buffer_left = 0;
}

int NuFileRead(int file, void *buf, int size);

int ExplodeBufferSize(char *buf);

int ExplodeCompressedSize(char *buf);

// FUNCTION: LEGOINDY 0x006afdb0
void NuDatFileDecodeNext(void) {
    char char_buf[12];

    NuFileRead(unpack_file_odi->dat_file, char_buf, 0xc);
    read_buffer_decoded_size = ExplodeBufferSize(char_buf);
    read_buffer_size = ExplodeCompressedSize(char_buf) - 0xc;
    NuFileRead(unpack_file_odi->dat_file, read_buffer, read_buffer_size);
    unpack_file_info->i10 += read_buffer_size + 0xc;
    unpack_file_odi->pos = unpack_file_info->i10;
}

// FUNCTION: LEGOINDY 0x006b3850
int NuFileInitEx(int device_id, int reboot_iop, int eject) {
    NuPSFileInitDevices(device_id, reboot_iop, eject);
    memset(g_nuFileUnkafaff0, 0, 0x190);
    memset(g_nuFileUnkae4ed0, 0, 0x3c0);
    file_criticalsection = NuThreadCreateCriticalSection();
    NuFileExtInit();
    NuDatFileDecodeInit();
    return device_id;
}

// FUNCTION: LEGOINDY 0x006b38d0
void NuFileInit(int device_id) {
    NuFileInitEx(device_id, 1, 0);
}

// Not paired with a LIJ1 address: the functions here need it.
inline int NuMemFileWrite(int file, void *data, int size) {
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuFileWrite(int file, void *data, int size) {
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileWrite(file, data, size);
    }
    file -= 1;
    return NuPSFileWrite(file, data, size);
}

struct NuFileAddress {
    void *address;
    __int64 position;
};

// GLOBAL: LEGOINDY 0x00b037f4
static NuFileAddress *addr_ref;
// GLOBAL: LEGOINDY 0x00b037f8
static NuFileAddress *addr_pos;
// GLOBAL: LEGOINDY 0x00b017a8
static int pos_count;
// GLOBAL: LEGOINDY 0x00b017c4
static int ref_count;

__int64 NuFilePos(int file);

int NuFileWrite(int file, void *data, int size);

// FUNCTION: LEGOINDY 0x006b08d0
void NuFileWriteAddress(int file, void *address) {
    static int pad;
    if (address != NULL) {
        addr_ref[ref_count].address = address;
        addr_ref[ref_count].position = NuFilePos(file);
        ++ref_count;
    }
    NuFileWrite(file, &pad, 4);
}

// FUNCTION: LEGOINDY 0x006b0950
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

// GLOBAL: LEGOINDY 0x00ae5290
static int old_line_pos;

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

// FUNCTION: LEGOINDY 0x006b1550
int NuFParGetWordW(NUFPAR *parser) {
    unsigned short *line = (unsigned short *)parser->line_buf;
    unsigned short *word = (unsigned short *)parser->word_buf;
    int len = 0;
    int in_quoted_text = 0;
    unsigned short c;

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

#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)
#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)

// FUNCTION: LEGOINDY 0x006b1710
int NuFParGetWord(NUFPAR *parser) {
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
struct NUDATHDR;

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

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

// FUNCTION: LEGOINDY 0x006b35e0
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
    len = NuStrLen_nupad(src);
    end = src + len;
    if (end[-1] == '\\' || end[-1] == '/') {
        return 0;
    }
    NuStrCpy(platform_ext, "PC");
    NuStrCat(platform_ext, ".");
    NuStrCat(platform_ext, ext);
    ext_len = NuStrLen_nupad(platform_ext);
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

// FUNCTION: LEGOINDY 0x006b37b0
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size) {
    return NuStrFixExtPlatform(dst, src, ext, dst_size, NULL);
}

int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);

void Unk006a9510(...);

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x006b0d40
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
                ptr.addr += NuStrLen_nupad(ptr.char_ptr) + 1;
                if ((ptr.addr & 1) != 0) {
                    ptr.addr++;
                }
                return *ptr.i16_ptr;
            }
            ptr.addr += NuStrLen_nupad(ptr.char_ptr) + 3;
            if ((ptr.addr & 1) != 0) {
                ptr.addr++;
            }
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006b3970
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

extern int datsys_offset;

// Not paired with a LIJ1 address: the functions here need it.
inline __int64 NuDatCalcPos(NUDATHDR *header, int index) {
    __int64 pos = index;

    if (header->version <= -2) {
        pos <<= 8;
    }
    pos += datsys_offset;
    return pos;
}

// Not paired with a LIJ1 address: the functions here need it.
static int NuDatFileGetFreeInfo(void) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline int NuDatFileGetFreeHandleIX(NUDATHDR *hdr, int info_idx) {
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

// Not paired with a LIJ1 address: the functions here need it.
static int OpenDatFileBase(NUDATHDR *hdr, int file_idx) {
    NUDATOPENFILEINFO *open_file;

    open_file = hdr->open_files + file_idx;
    if (open_file->dat_file == 0) {
        open_file->dat_file = NuFileOpenDF(hdr->name, hdr->mode, NULL, 0);
        open_file->pos = 0;
    }
    return open_file->dat_file;
}

// FUNCTION: LEGOINDY 0x006b3aa0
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

// Not paired with a LIJ1 address: the functions here need it.
static u8 NuToLower(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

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

// Multi-character token list (double-NUL terminated), set by
// NuRDPSetMultiCharTokens.
// GLOBAL: LEGOINDY 0x00970770
extern char *rdp_multichar_tokens;

static int GetMultiCharToken(char *s);

// Not paired with a LIJ1 address: the functions here need it.
static int isnumordot(char c) {
    if ((c >= '0' && c <= '9') || c == '.') {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006b1ba0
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
                        Unk006a94f0();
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
                } else if (NuIsAlNum_nupad(ctx->buf[ctx->pos])) {
                    var_name_buf[var_name_pos] = ctx->buf[ctx->pos];
                    ctx->pos++;
                    var_name_pos++;
                } else {
                    break;
                }
            }
            var_name_buf[var_name_pos] = '\0';
            if (ctx->get_var_fn == NULL) {
                Unk006a94f0(var_name_buf);
            }
            ctx->cur_tok = 7;
            ctx->cur_val = 0.0f;
            ctx->get_var_fn(var_name_buf, &ctx->cur_val, NULL);
            return;
        default:
            Unk006a9500(ctx->buf);
            break;
    }
}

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

// Length of the multi-character token that s starts with, or 0.
// FUNCTION: LEGOINDY 0x006b1b30
static int GetMultiCharToken(char *s) {
    char *tok = rdp_multichar_tokens;

    while (*tok) {
        int len = NuStrLen_nupad(tok);
        if (NuStrNCmp(tok, s, len) == 0) {
            return len;
        }
        tok += NuStrLen_nupad(tok) + 1;
    }
    return 0;
}

static float f_expr(RDPFCTXT *ctx);

// FUNCTION: LEGOINDY 0x006b1f60
static float prim_rdpf(RDPFCTXT *ctx) {
    float expr;

    switch (ctx->cur_tok) {
        case 8:
            Unk006a94f0();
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
                Unk006a94f0();
            }
            get_tok_rdpf(ctx);
            return expr;
        case 6:
            return 1.0f;
        default:
            Unk006a94f0();
            return 0.0f;
    }
}

// FUNCTION: LEGOINDY 0x006b2000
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

// FUNCTION: LEGOINDY 0x006b2050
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

// FUNCTION: LEGOINDY 0x006b20b0
float NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn) {
    RDPFCTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = get_var_fn;
    get_tok_rdpf(&ctx);
    return f_expr(&ctx);
}

// FUNCTION: LEGOINDY 0x006b20e0
float NuRDPF(char *input) {
    return NuRDPFVar(input, NULL);
}

// Relocates a memory file's self-relative pointer table in place and returns
// its data (Mac name unknown).
// FUNCTION: LEGOINDY 0x006b2110
void *NuMemFileUnk006b2110(int file) {
    char *p;
    void *data;
    int n;
    int *slot;
    int i;

    p = (char *)g_nuFileUnkafaff0[file - 0x400].i8;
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

typedef struct rdpictxt_s {
    int cur_tok;
    int cur_val;
    char *buf;
    int pos;
    nurdpgetvarfn *get_var_fn;
} RDPICTXT;

int NuIsAlNum_nupad(char c);

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

#include "lb1/nu2api/nucore/nuapi_unk.h"
extern NUAPI nuapi;
f32 NuTimeSeconds(NUTIME *t);
extern void NuTimeGetTicksPS(u32 *low, u32 *high);

static inline void NuTimeGetChecked(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
    if (t->high < 0) {
        Unk006a94f0();
    }
}

static inline void NuTimeSubInl(NUTIME *t, NUTIME *a, NUTIME *b) {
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

// FUNCTION: LEGOINDY 0x006b2150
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
            Unk006a94f0();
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

// FUNCTION: LEGOINDY 0x006b2350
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
            while (NuIsAlNum_nupad(ctx->buf[ctx->pos])) {
                variable[length++] = ctx->buf[ctx->pos++];
            }
            variable[length] = '\0';
            get_variable = ctx->get_var_fn;
            if (get_variable == 0) {
                Unk006a94f0(variable);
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

// FUNCTION: LEGOINDY 0x006b2850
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
                Unk006a94f0();
            }
            get_tok_rdpi(ctx);
            return expr;
        case 7:
            return 1;
        default:
            Unk006a94f0();
            return 0;
    }
}

// FUNCTION: LEGOINDY 0x006b2920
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

// FUNCTION: LEGOINDY 0x006b2a80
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

// FUNCTION: LEGOINDY 0x006b2b70
int NuRDPIVar(char *input, nurdpgetvarfn *get_var_fn) {
    RDPICTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = get_var_fn;
    get_tok_rdpi(&ctx);
    return i_expr(&ctx);
}

// FUNCTION: LEGOINDY 0x006b2bb0
int NuRDPI(char *input) {
    RDPICTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = 0;
    get_tok_rdpi(&ctx);
    return i_expr(&ctx);
}

// from lb1 nu2api/nucore/implode_unk.cpp
extern unsigned int implode_bitbuf;
extern unsigned int blocksize;
extern unsigned short offset_table[0x100];
extern unsigned char offset_len[0x13];
extern unsigned short implode_left[0x3fb], implode_right[0x3fb];
void ImplodeFillBuf(int count);
void ImplodeMakeTable(int size, unsigned char *lengths, int bits, unsigned short *table);

static inline unsigned int ImplodeGetBits(int count) {
    unsigned int value;

    if (count == 0) {
        return 0;
    }

    value = implode_bitbuf >> (0x20u - count);

    ImplodeFillBuf(count);

    return value;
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

static unsigned short literal_table[0x1000];
static unsigned char literal_len[0x1fe];

// FUNCTION: LEGOINDY 0x006b2c10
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

// FUNCTION: LEGOINDY 0x006b2d50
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

// FUNCTION: LEGOINDY 0x006b2ec0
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

// FUNCTION: LEGOINDY 0x006b3e10
i32 NuFParGetInt(NUFPAR *parser) {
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

// FUNCTION: LEGOINDY 0x006b3f00
int NuFParGetIntRDP(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (unsigned short *)parser->word_buf);
    } else {
        NuStrCpy(buf, parser->word_buf);
    }
    if (buf[0] != '\0') {
        return NuRDPI(buf);
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006b3fc0
float NuFParGetFloatRDP(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (unsigned short *)parser->word_buf);
    } else {
        NuStrCpy(buf, parser->word_buf);
    }
    if (buf[0] != '\0') {
        return NuRDPF(buf);
    }
    return 0.0f;
}

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

// GLOBAL: LEGOINDY 0x00aee0d8
static NuFileReadBlock nufile_blkinfo[1024];
// GLOBAL: LEGOINDY 0x00970754
static int blkcnt = 1;

__int64 NuFilePos(int file);

// FUNCTION: LEGOINDY 0x006b0580
void NuFileEndBlkRead(int file) {
    int index = --blkcnt;
    __int64 position = NuFilePos(file);
    if (position != nufile_blkinfo[index].position + nufile_blkinfo[index].size) {
        NuFileSeek(file, nufile_blkinfo[index].position + nufile_blkinfo[index].size, 0);
    }
}

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

// GLOBAL: LEGOINDY 0x00afd798
static NuFileWriteBlock nufile_wblkinfo[1024];
// GLOBAL: LEGOINDY 0x00970758
static int wblkcnt = 1;
// GLOBAL: LEGOINDY 0x0097075c
static int iff_padsize = 16;

// FUNCTION: LEGOINDY 0x006b05e0
void NuFileBeginBlkWrite(int file, int tag, int negative_size) {
    int index = wblkcnt++;
    nufile_wblkinfo[index].position = NuFilePos(file);
    nufile_wblkinfo[index].tag = tag;
    nufile_wblkinfo[index].size_sign = negative_size == 1 ? -1 : 1;
    NuFileWriteInt(file, tag);
    NuFileWriteInt(file, tag);
}

// FUNCTION: LEGOINDY 0x006b0640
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
inline i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf) {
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

// FUNCTION: LEGOINDY 0x006b14f0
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

// FUNCTION: LEGOINDY 0x006b3cc0
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name) {
    char buf[256];
    NUFILEPAKITEM *items;
    NUFILEPAKHDR *hdr;
    i32 j;
    u32 i;

    hdr = (NUFILEPAKHDR *)hdr_ptr;
    NuStrCpy(buf, item_name);
    for (j = 0; j < NuStrLen_nupad(item_name); j++) {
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
