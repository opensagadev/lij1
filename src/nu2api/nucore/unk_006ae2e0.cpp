// nu2api/nucore/unk_006ae2e0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

u8 NuToLower(u8 c);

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

// GLOBAL: LEGOINDY 0x009707e8
int g_nuPadUnk9707e8 = 1;
// GLOBAL: LEGOINDY 0x00b0386c
short g_nuPadUnkb0386c; // CurrentStringBank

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

// FUNCTION: LEGOINDY 0x006ae2e0
NuPadUnk006ae2e0 *NuPadUnk006ae2e0::Clear() {
    b0 = 0;
    i4 = 0;
    i8 = 0;
    ic = 0;
    return this;
}

// FUNCTION: LEGOINDY 0x006ae2f0
NuPadUnk006ae2e0::NuPadUnk006ae2e0(int size) {
    b0 = 0;
    ic = i4 = (int)new char[size];
    i8 = i4 + size;
}

// Mac VirtualStackAllocator::~VirtualStackAllocator.
// FUNCTION: LEGOINDY 0x006ae320
NuPadUnk006ae2e0::~NuPadUnk006ae2e0() {
    if (b0 && ic) {
        delete (char *)ic;
    }
}

// FUNCTION: LEGOINDY 0x006ae340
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
// FUNCTION: LEGOINDY 0x006ae380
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

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOINDY 0x006ae810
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
// FUNCTION: LEGOINDY 0x006aebf0
void NuStrUprW(NUWCHAR *dst, const NUWCHAR *src) {
    while (*src != 0) {
        *dst = NuToUpperW(*src);
        ++dst;
        ++src;
    }
    *dst = *src;
}

// from saga nu2api/nucore/nustring_c.cpp
// FUNCTION: LEGOINDY 0x006aee40
f32 NuAToF(char *string) {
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

// FUNCTION: LEGOINDY 0x006ae3e0
void NuStrCat(char *dst, const char *src) {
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

// FUNCTION: LEGOINDY 0x006ae470
int NuStrCpy(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

// FUNCTION: LEGOINDY 0x006ae4f0
char *NuStrChr(char *s, char c) {
    for (; *s; s++) {
        if (*s == c) {
            return s;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006ae550
int NuStrLen(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// FUNCTION: LEGOINDY 0x006ae650
int NuStrCmp(const char *a, const char *b) {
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

// FUNCTION: LEGOINDY 0x006ae690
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
// FUNCTION: LEGOINDY 0x006ae7e0
int NuStrCpyW(unsigned short *dst, const unsigned short *src) {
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

// FUNCTION: LEGOINDY 0x006ae8d0
int NuStrLenW(const unsigned short *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// FUNCTION: LEGOINDY 0x006aef00
int NuAToI(const char *s) {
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

// FUNCTION: LEGOINDY 0x006af2e0
unsigned char NuToUpper(unsigned char c) {
    if ((unsigned char)(c - 'a') <= 'z' - 'a' || c >= 0xe0) {
        c -= 0x20;
    }
    return c;
}

// FUNCTION: LEGOINDY 0x006af630
void NuStringTableSetFormat(int value) {
    g_nuPadUnk9707e8 = value;
}

// FUNCTION: LEGOINDY 0x006af650
void NuStringTableSetBank(unsigned int value) {
    if (value <= 2) {
        g_nuPadUnkb0386c = (short)value;
    }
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

// FUNCTION: LEGOINDY 0x006ae520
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

int NuAsciiToUnicode(unsigned short *dst, const char *src);

int NuStrLenW(const unsigned short *s);

#pragma auto_inline(off)

// FUNCTION: LEGOINDY 0x006af440
int NuAsciiToUnicode(unsigned short *dst, const char *src) {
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

// FUNCTION: LEGOINDY 0x006ae600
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

// FUNCTION: LEGOINDY 0x006af5d0
unsigned char *NuUTF8CharFromUnicode(unsigned char *dst, unsigned short c) {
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

// --- more string helpers
// ------------------------------------------------------

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOINDY 0x006ae420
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
// FUNCTION: LEGOINDY 0x006ae4a0
int NuStrNCpy(char *dst, const char *src, int n) {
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
// FUNCTION: LEGOINDY 0x006ae570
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
// FUNCTION: LEGOINDY 0x006ae5b0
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

// FUNCTION: LEGOINDY 0x006aec40
void NuPadWStrCpyLower(unsigned short *dst, const unsigned short *src) {
    while (*src) {
        unsigned short c = *src;
        if ((unsigned short)(c - 'A') <= 'Z' - 'A' || (unsigned short)(c - 0xc0) <= 0x1f) {
            c += 0x20;
        }
        *dst++ = c;
        src++;
    }
    *dst = *src;
}

// FUNCTION: LEGOINDY 0x006aec90
int NuVSPrintf(char *buf, const char *fmt, va_list args) {
    return vsprintf(buf, fmt, args);
}

// FUNCTION: LEGOINDY 0x006aeca0
extern "C" int NuSPrintf(char *buf, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    return NuStrLen(buf);
}

// FUNCTION: LEGOINDY 0x006aecd0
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

// FUNCTION: LEGOINDY 0x006af3c0
void NuUnicodeToUTF8(unsigned char *dst, const unsigned short *src) {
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

// FUNCTION: LEGOINDY 0x006af480
void NuUTF8ToUnicode(unsigned short *dst, unsigned char *src) {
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

// FUNCTION: LEGOINDY 0x006af530
unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src) {
    unsigned short c[3];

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
// FUNCTION: LEGOINDY 0x006af320
void NuUnicodeToAscii(char *dst, const unsigned short *src) {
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

struct NUDATOPENFILEINFO {
    int dat_file; // 0x0
    int info_idx; // 0x4
    __int64 pos;  // 0x8
};

struct NuFileAddress {
    void *address;
    __int64 position;
};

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

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)
#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)
struct NUDATHDR;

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

// FUNCTION: LEGOINDY 0x006ae700
NUWCHAR NuToUpperW(NUWCHAR c) {
    if (c >= 0x61 && c <= 0x7a) {
        c -= 0x20;
    } else if (c > 0xdf && c < 0x100) {
        c -= 0x20;
    }

    return c;
}

// FUNCTION: LEGOINDY 0x006ae720
NUWCHAR NuToLowerW(NUWCHAR c) {
    if (c >= 0x41 && c <= 0x5a) {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

// FUNCTION: LEGOINDY 0x006ae740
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

// FUNCTION: LEGOINDY 0x006ae780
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

// FUNCTION: LEGOINDY 0x006ae860
NUWCHAR *NuStrChrW(NUWCHAR *str, NUWCHAR c) {
    while (*str != 0) {
        if (*str == c) {
            return str;
        }
        ++str;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006ae890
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

// FUNCTION: LEGOINDY 0x006ae8f0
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

// FUNCTION: LEGOINDY 0x006ae9f0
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

// FUNCTION: LEGOINDY 0x006aed50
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

// FUNCTION: LEGOINDY 0x006aedc0
char *NuIToA(i32 value, char *buffer, i32 radix) {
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

// FUNCTION: LEGOINDY 0x006aef50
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

// FUNCTION: LEGOINDY 0x006af010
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

// FUNCTION: LEGOINDY 0x006af080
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

// FUNCTION: LEGOINDY 0x006af100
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

// FUNCTION: LEGOINDY 0x006af1d0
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

// FUNCTION: LEGOINDY 0x006af220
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

// FUNCTION: LEGOINDY 0x006aea40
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

// FUNCTION: LEGOINDY 0x006aead0
i32 NuStrNCmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
    NUWCHAR ca, cb;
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

// FUNCTION: LEGOINDY 0x006aeb40
i32 NuStrNICmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
    NUWCHAR ca, cb;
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

// FUNCTION: LEGOINDY 0x006af640
int NuStringTableGetFormat(void) {
    return g_nuPadUnk9707e8;
}

// FUNCTION: LEGOINDY 0x006af660
void NuStringTableUnload(void) {
    StringBank[g_nuPadUnkb0386c].strings = 0;
    StringBank[g_nuPadUnkb0386c].max_strings = 0;
    StringBank[g_nuPadUnkb0386c].string_count = 0;
}

// FUNCTION: LEGOINDY 0x006af690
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

// FUNCTION: LEGOINDY 0x006af6e0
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

// FUNCTION: LEGOINDY 0x006af7c0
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

// FUNCTION: LEGOINDY 0x006af840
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

// FUNCTION: LEGOINDY 0x006af910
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

// GLOBAL: LEGOINDY 0x009707f0
static unsigned short bad_equiv[][2] = {{'a', '@'}, {'a', '4'}, {'e', '3'}, {'i', '1'}, {'l', '1'}, {'o', '0'}, {'t', '7'}, {0, 0}};
// GLOBAL: LEGOINDY 0x00970810
unsigned short *bad_fluff = (unsigned short *)L"!$%^&*()_+-={}[]@~#?<>,. ";
// GLOBAL: LEGOINDY 0x00b03870
static NUWCHAR **BadWords;

// FUNCTION: LEGOINDY 0x006af9f0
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

// FUNCTION: LEGOINDY 0x006afa50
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

// FUNCTION: LEGOINDY 0x006afa80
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

// FUNCTION: LEGOINDY 0x006afbe0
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

// FUNCTION: LEGOINDY 0x006afcc0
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

// FUNCTION: LEGOINDY 0x006ae950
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

// FUNCTION: LEGOINDY 0x006af300
u8 NuToLower(u8 c) {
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

int NuIsAlNum(char c);

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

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

void NuPadWStrCpyLower(unsigned short *dst, const unsigned short *src);
