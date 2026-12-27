// nu2api/nucore/unk_006b79b0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nufile/nupsfile.h"
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/nu2api/nucore/nustring.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

u8 NuToLower(u8 c);

// Empty debug hook; the original's callers know it clobbers nothing, so it
// is defined (not inlined) in this TU.
// Not paired with a LIJ1 address: the functions here need it.
static void Unk006a94f0(...) {
}

// Second empty debug hook (get_tok_rdpf's unknown-character report).
// Not paired with a LIJ1 address: the functions here need it.
static void Unk006a9500(...) {
}

// Outside this file; names unknown.
void NuVideoSetBrightnessPS(void);

void NuLanguageSetPS(void);

void NuRegionSetPS(void);

void NuFileClose(int);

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

extern NuPad g_nuPads[16];

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnkaedab0 {
    int pad;
    int value; // port
    int valid; // is_active
};

extern NuPadUnkaedab0 g_nuPadUnkaedab0[3];

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

extern NuPadCurvePoint g_nuPadCurve[1];
extern int g_nuPadUnk9707bc;
// GLOBAL: LEGOINDY 0x009707e8
extern int g_nuPadUnk9707e8;
// GLOBAL: LEGOINDY 0x00b0386c
extern short g_nuPadUnkb0386c; // CurrentStringBank

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

void NuPadOpenPS(NUPAD *pad);

// Not paired with a LIJ1 address: the functions here need it.
static float NuPadApplyCurve(float x) {
    if (!(x < 1.0f)) {
        x = 1.0f;
    }
    int i = 0;
    while (g_nuPadCurve[i].x < x) {
        i++;
    }
    return g_nuPadCurve[i].y;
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

NUWCHAR NuToUpperW(NUWCHAR c);

// Not paired with a LIJ1 address: the functions here need it.
static int NuStrCpy(char *dst, const char *src) {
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
int NuStrLen_6b79b0(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// Not paired with a LIJ1 address: the functions here need it.
static int NuStrNCmp(const char *a, const char *b, int n) {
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
            n = NuStrLen_6b79b0(a);
        } else if (n == -2) {
            n = NuStrLen_6b79b0(b);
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
// Not paired with a LIJ1 address: the functions here need it.
static int NuStrCpyW(unsigned short *dst, const unsigned short *src) {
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuStrLenW(const unsigned short *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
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

int NuAsciiToUnicode(unsigned short *dst, const char *src);

int NuStrLenW(const unsigned short *s);

#pragma auto_inline(off)
#pragma auto_inline(on)

// Inline twin of NuAsciiToUnicode: the original inlines the conversion in
// NuStringTableSaveCharacterList but calls it out of line elsewhere.
// Not paired with a LIJ1 address: the functions here need it.
static __forceinline int NuAsciiToUnicodeInl(unsigned short *dst, const char *src) {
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

// --- probably nupad proper ---------------------------------------------------

void Unk00519860(int);
extern int g_nuPadUnk9707b8;
extern int g_nuPadUnkb0383c;
extern int g_nuPadUnkb03840;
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
extern NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];
extern NuFileUnklb1x_0b0_0878 g_nuFileUnklb1x_0b0_0878[1];
extern int g_nuFileUnklb1x_0b0_38a4;

int Unklb1x006d3060(int file);

int Unklb1x006d2fe0(int file, int offset, int whence);

// Not paired with a LIJ1 address: the functions here need it.
static __int64 NuFileOpenSize(int id) {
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

// Not paired with a LIJ1 address: the functions here need it.
static __int64 NuMemFilePos(int id) {
    if (id >= 0x800) {
        NuFileUnkae4ed0 *e = &g_nuFileUnkae4ed0[id - 0x800];
        return e->i10 - e->i8;
    }
    id -= 0x400;
    return g_nuFileUnkafaff0[id].i8 - g_nuFileUnkafaff0[id].start;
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

extern NUFILEDEVICE enum_devices[];
extern int nufile_lasterror;

__int64 NuFilePos(int file);

int NuFileWrite(int file, void *data, int size);

// Not paired with a LIJ1 address: the functions here need it.
static int NuIsAlNum(char c) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline void NuUnicodeToUTF8(unsigned char *dst, const unsigned short *src) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline void NuUTF8ToUnicode(unsigned short *dst, unsigned char *src) {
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
static int num_extensions;

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

// Not paired with a LIJ1 address: the functions here need it.
static __int64 NuFileSeek(int file, __int64 offset, int whence) {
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

int NuFileRead(int file, void *buf, int size);

// Not paired with a LIJ1 address: the functions here need it.
static int NuMemFileOpen(void *buf, int buf_size, int mode) {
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

static int MAX_FILE_ADDRESS;

struct NuFileAddress {
    void *address;
    __int64 position;
};

static NuFileAddress *addr_ref;
static NuFileAddress *addr_pos;
static int pos_count;
static int ref_count;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

__int64 NuFilePos(int file);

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

extern int NuFile_SwapEndianOnWrite;

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

int NuDatFileRead(int file, void *buf, int size);

// Not paired with a LIJ1 address: the functions here need it.
static void NuFreeFPar(NUFPAR *parser) {
    parser->file_buf = NULL;
}

// from saga nu2api/nufile/nufpar.cpp
// Not paired with a LIJ1 address: the functions here need it.
static void NuFParClose(NUFPAR *parser) {
    NuFreeFPar(parser);
}

static int old_line_pos;

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

// Not paired with a LIJ1 address: the functions here need it.
static int NuFParGetWordW(NUFPAR *parser) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline int NuFParGetWord(NUFPAR *parser) {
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
static NUDATHDR *curr_dat;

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

int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);

void Unk006a9510(...);
extern int nufile_lsn_allowed;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

__int64 NuFileSeek(int file, __int64 offset, int whence);

int NuFileReadUnk006b55a0(int file, void *dst, int size);

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// Not paired with a LIJ1 address: the functions here need it.
static inline int NuFileReadInt(int file) {
    int v;
    NuFileReadUnk006b55a0(file, &v, 4);
    return v;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline int NuFileSmallSeekStart(int file, int offset) {
    if (g_nuFileUnklb1x_0b0_38a4 == 0) {
        return 0;
    }
    if (offset > g_nuFileUnklb1x_0b0_0878[file - 0x2000].ic + 1) {
        Unk006a94f0();
    }
    g_nuFileUnklb1x_0b0_0878[file - 0x2000].i4 = offset;
    return offset;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline __int64 NuFileSeekStart(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return NuFileSmallSeekStart(file, (int)offset);
    }
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeek(file, (int)offset, 0);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        info->pos = offset;
        return info->pos;
    }
    return NuPSFileLSeek(file, offset, 0);
}

// NuMemFileSeek's whence 0 path. The dat seek under it stays a call, as the
// original's recursion guard leaves it.
// Not paired with a LIJ1 address: the functions here need it.
static __forceinline __int64 NuMemFileSeekFromDat(int file, __int64 offset) {
    if (file >= 0x800) {
        __int64 (*const seek)(int, __int64, int) = NuDatFileSeek;
        return seek(file, offset, 0);
    }
    file -= 0x400;
    g_nuFileUnkafaff0[file].i8 = g_nuFileUnkafaff0[file].start + (int)offset;
    return g_nuFileUnkafaff0[file].i8 - g_nuFileUnkafaff0[file].start;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline __int64 NuFileSeekFromDat(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return NuFileSmallSeekStart(file, (int)offset);
    }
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
// Not paired with a LIJ1 address: the functions here need it.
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

int g_nuDatUnkb037e4;

// --- NuFrameEnd (Mac order: NuRndrBeginScene, GetPCStartupMessage,
// NuMtlAnimate, NuTexAnimProcess, NuWindAnimate, NuOcclusionManagerEndFrame,
// NuDisplayList{Begin,End}CriticalSection, NuProcessSystemEvents,
// NuPCShowWinCursor, NudxInput_SetMouseExclusive, NuSoundSystem{Suspend,
// Resume}, NuIsRenderingPossible, NuTimeBarSetRender, NuRndrSwapScreenEx,
// NuTimeBarSlotSetEx, NuPostEffectTiming, NuMovieGrabFrame, NuScreenDump,
// NuRndrFrameLights::Reset).
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

i32 NuRndrBeginScene(i32);

char *GetPCStartupMessage(void);

void PrintStartupString(int colour, char *fmt, ...);

void NuRndrEndScene(void);

void NuMtlAnimate(f32 frame_time);

void NuTexAnimProcess(f32 frame_time);

void NuWindAnimate(void *wind, f32 frame_time);

extern "C" void NuOcclusionManagerEndFrame();

extern "C" void NuDisplayListBeginCriticalSection();

extern "C" void NuDisplayListEndCriticalSection();

int NuProcessSystemEvents(void);

void NuPCShowWinCursor(int show);

extern "C" i32 NudxInput_SetMouseExclusive(i32 value);

void NuSoundSystemSuspend(void);

void NuSoundSystemResume(void);

extern "C" void NuIsRenderingPossible();

void NuTimeBarSetRender(int);

extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void));

f32 NuTimeSeconds(NUTIME *t);

void NuTimeBarSlotSetEx(int bar, int slot, int value, char *name);

void bgSuspendMain(int lines);

void NuPadUpdatePads(void);

f32 NuPostEffectTiming(int *grab);

void NuMovieGrabFrame(void);

extern "C" void NuScreenDump(void);

class NuRndrFrameLightsUnk {
  public:
    void ResetUnk006e1e70();
};

extern NuRndrFrameLightsUnk nuspecial_shadow_manager;
static f32 g_configMsgTime = 6.0f;
extern int g_nuStartupStringY;
extern i32 g_unk00921b00; // app active
extern i32 g_unk009cc724;
extern void (*nuapi_endframe_callbackfn)(void);
extern int nuapi_min_delay;
extern f32 elapsedShaderTimeAPI;
extern f32 g_unk029f3b40;

extern void NuTimeGetTicksPS(u32 *low, u32 *high);

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuTimeGetChecked(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
    if (t->high < 0) {
        Unk006a94f0();
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuTimeSubInl(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

int NuFileWriteInt(int file, int value);

int NuFileWrite(int file, void *data, int size);

int NuFileWrite(int file, void *data, int size);

// --- nupad.cpp accessors (Mac order: NuPadClose, ..., NuPadGetFirstActivePad,
// NuPadGetMaxGamePads, ..., NuPadMapPortToPS2Port, ..., NuPadPortUsedByPlayer,
// NuPadInit, NuPadSetDirectMappingState, ..., NuPadRecordStart,
// NuPadRecordSetPlayEndButtons, NuPadRecordSetRecordEndButtons) -------------

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

void NuPadClosePS(NUPAD *pad);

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
extern int g_nuPadUnkb03840;

#define SCANNED ((NUGENERICPAD *)g_nuPads)

// --- nustring_c.cpp wide helpers (saga bodies; Mac order NuToUpperW,
// NuToLowerW, NuStrCatW, NuStrNCatW, NuStrCpyW, NuStrNCpyW, NuStrChrW,
// NuStrRChrW, NuStrLenW, NuStrStrW, NuStrCmpW) -------------------------------

typedef unsigned short NUWCHAR;

// Not paired with a LIJ1 address: the functions here need it.
inline i32 NuStrICmpW(NUWCHAR *a, NUWCHAR *b) {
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

// --- bad word filter (saga nustring_c.cpp) ----------------------------------

static unsigned short bad_equiv[][2] = {{'a', '@'}, {'a', '4'}, {'e', '3'}, {'i', '1'}, {'l', '1'}, {'o', '0'}, {'t', '7'}, {0, 0}};
extern unsigned short *bad_fluff;
// GLOBAL: LEGOINDY 0x00b03870
static NUWCHAR **BadWords;

// Not paired with a LIJ1 address: the functions here need it.
static int NuStringCharEquiv(unsigned short a, unsigned short b) {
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuStringIsFluff(unsigned short character) {
    int i = 0;
    while (bad_fluff[i] != 0) {
        if (bad_fluff[i] == character) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
static unsigned short *NuStringBadSubString(const unsigned short *text, const unsigned short *word, int *length, int whole_word) {
    const unsigned short *cursor;
    const unsigned short *match;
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
                    return (unsigned short *)text;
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
extern char *rdp_multichar_tokens;

static int GetMultiCharToken(char *s);

// Not paired with a LIJ1 address: the functions here need it.
static int isnumordot(char c) {
    if ((c >= '0' && c <= '9') || c == '.') {
        return 1;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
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

extern char rdp_default_multichar_tokens[];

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
// Not paired with a LIJ1 address: the functions here need it.
static int GetMultiCharToken(char *s) {
    char *tok = rdp_multichar_tokens;

    while (*tok) {
        int len = NuStrLen_6b79b0(tok);
        if (NuStrNCmp(tok, s, len) == 0) {
            return len;
        }
        tok += NuStrLen_6b79b0(tok) + 1;
    }
    return 0;
}

static float f_expr(RDPFCTXT *ctx);

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
float NuRDPFVar_6b79b0(char *input, nurdpgetvarfn *get_var_fn) {
    RDPFCTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = get_var_fn;
    get_tok_rdpf(&ctx);
    return f_expr(&ctx);
}

extern i32 g_unk00b03880;
extern volatile i32 g_unk009d0c24;

typedef struct rdpictxt_s {
    int cur_tok;
    int cur_val;
    char *buf;
    int pos;
    nurdpgetvarfn *get_var_fn;
} RDPICTXT;

int NuIsAlNum(char c);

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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

__int64 NuFilePos(int file);

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

// Not paired with a LIJ1 address: the functions here need it.
static char NuGetChar(NUFPAR *parser) {
    char c;
    int len;
    int read_to = parser->buf_end >= 0 ? parser->buf_end : 0;

    if (parser->char_pos > parser->buf_end) {
        if (parser->buf_end < parser->size) {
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

// Not paired with a LIJ1 address: the functions here need it.
static unsigned short NuGetWChar(NUFPAR *parser) {
    unsigned char lo;
    unsigned char hi;
    unsigned short c;

    lo = NuGetChar(parser);
    hi = NuGetChar(parser);
    c = lo + (hi << 8);
    return c;
}

// Not paired with a LIJ1 address: the functions here need it.
static int NuFParGetLineW(NUFPAR *parser) {
    unsigned short c;
    int len;
    unsigned short *line;
    int at_end_of_line;
    int is_done;
    int in_quoted_text;

    in_quoted_text = 0;
    line = (unsigned short *)parser->line_buf;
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

// Not paired with a LIJ1 address: the functions here need it.
inline int NuFParGetLine(NUFPAR *parser) {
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

int NuFileExists(char *name);

// Not paired with a LIJ1 address: the functions here need it.
inline NUFPAR *NuFParOpen(int file_handle) {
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

        unsigned short first = 0;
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

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
extern int nufile_lasterror;
extern int nufile_try_packed;

int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);

struct NUPPHEADER {
    unsigned int magic;
    unsigned int unpacked_size;
    unsigned int packed_size;
};

#define NUPP_SWAP32(value) (((value) >> 24) | (((value) & 0x00ff0000) >> 8) | (((value) & 0x0000ff00) << 8) | ((value) << 24))

extern "C" void NuPPUnpack(void *source, void *destination);

// NuFileSeek's whence 0 path as NuPPLoadBuffer has it inlined: the mem and dat
// levels are inlined too, and the dat file's own seek stays a call.
// Not paired with a LIJ1 address: the functions here need it.
static __forceinline __int64 NuDatFileSeekLoad(int file, __int64 offset) {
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

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline __int64 NuMemFileSeekLoad(int file, __int64 offset) {
    if (file >= 0x800) {
        return NuDatFileSeekLoad(file, offset);
    }
    file -= 0x400;
    g_nuFileUnkafaff0[file].i8 = g_nuFileUnkafaff0[file].start + (int)offset;
    return g_nuFileUnkafaff0[file].i8 - g_nuFileUnkafaff0[file].start;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline __int64 NuFileSeekLoad(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return NuFileSmallSeekStart(file, (int)offset);
    }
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuPPLoadBuffer(int file, void *buf, int buf_size) {
    int size;
    int loaded;
    unsigned char *source;
    NUPPHEADER header;
    do {
        while (NuFileSeekLoad(file, 0) < 0) {
            Unk006a9510();
        }
        loaded = NuFileRead(file, &header, sizeof(header));
        if (loaded < 0) {
            Unk006a9510();
        }
    } while (loaded < 0);
    if (header.magic == 0x02434e52) {
        header.unpacked_size = NUPP_SWAP32(header.unpacked_size);
        header.packed_size = NUPP_SWAP32(header.packed_size) + 18;
        source = (unsigned char *)buf;
        source += header.unpacked_size + 256;
        source -= header.packed_size;
        do {
            Unk006a9510();
            while (NuFileSeekLoad(file, 4) < 0) {
                Unk006a9510();
            }
            Unk006a9510();
            loaded = NuFileRead(file, source, header.packed_size - 4);
            if (loaded < 0) {
                Unk006a9510(loaded);
            }
        } while (loaded < 0);
        NuPPUnpack(source - 4, buf);
        Unk006a9510(header.packed_size, header.unpacked_size, 0);
        size = header.unpacked_size;
    } else {
        size = (int)NuFileOpenSize(file);
        if (size > buf_size) {
            Unk006a94f0(buf_size, size);
        }
        do {
            while (NuFileSeekLoad(file, 0) < 0) {
                Unk006a9510();
            }
            loaded = NuFileRead(file, buf, size);
            if (loaded < 0) {
                Unk006a9510();
            }
        } while (loaded < 0);
    }
    return size;
}

// Not paired with a LIJ1 address: the functions here need it.
extern "C" inline int NuFileLoadBuffer(char *filepath, void *buf, int buf_size) {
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
                            Unk006a9510();
                            while (NuFileSeek(file, 0, 0) < 0) {
                                Unk006a9510();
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

int NuFileStatus(int file);

// Not paired with a LIJ1 address: the functions here need it.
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
                Unk006a9510();
                while (NuDatFileSeekStart(file, 0) < 0) {
                    Unk006a9510();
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

// Not paired with a LIJ1 address: the functions here need it.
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

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// FUNCTION: LEGOINDY 0x006b79b0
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

// FUNCTION: LEGOINDY 0x006b7a20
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
        Unk006a94f0();
    }
    bank->strings = NULL;
    bank->max_strings = 0;
    bank->string_count = 0;

    if ((unsigned int)(buf_end.addr - buf->addr) < 0x14b000) {
        Unk006a94f0();
    }

    mem_buf = (void *)(buf_end.addr - 0x100000);
    bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x100000);
    if (0x100000 - bytes_read < 0x18000) {
        Unk006a94f0();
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
                                len = NuStrLen_6b79b0(parser->word_buf) + 1;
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
                                len = NuStrLen_6b79b0(tmp_buf) + 1;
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

// FUNCTION: LEGOINDY 0x006b8020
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
        Unk006a94f0();
    }
    bank->strings = NULL;
    bank->max_strings = 0;
    bank->string_count = 0;
    i = max_strings = 0;
    mem_buf = (void *)(buf_end.addr - 0x100000);
    bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x100000);
    if (0x100000 - bytes_read < 0x8000) {
        Unk006a94f0();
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
                    len = NuStrLen_6b79b0(tmp_buf) + 1;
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

// FUNCTION: LEGOINDY 0x006b83b0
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

void NuPadWStrCpyLower(unsigned short *dst, const unsigned short *src);
// GLOBAL: LEGOINDY 0x00b03874
static int NumBadWords;

// FUNCTION: LEGOINDY 0x006b8430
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

    if ((unsigned int)(buf_end.addr - buf->addr) < 0x100000) {
        Unk006a94f0(path);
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
