// nu2api/nucore/unk_006b46b0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nufile/nupsfile.h"
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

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

// GLOBAL: LEGOINDY 0x00ae0598
extern NUAPI nuapi;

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
static int NuStrLen(const char *s) {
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
extern NuFileUnkafaff0 g_nuFileUnkafaff0[20];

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

static void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

__int64 NuFilePos(int file);

int NuFileWrite(int file, void *data, int size);

// Same range tests as NuToUpper above (ASCII plus the Latin-1 letters).
#define NU_IS_LOWER(c) ((unsigned char)((c) - 'a') <= 'z' - 'a' || (unsigned char)(c) >= 0xe0)
#define NU_IS_UPPER(c) ((unsigned char)((c) - 'A') <= 'Z' - 'A' || (unsigned char)((c) + 0x40) <= 0x1f)

// Not paired with a LIJ1 address: the functions here need it.
static int NuStrICmp(const char *a, const char *b) {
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

// File extension table (saga nu2api/nufile/nufile.cpp, PC order).
typedef struct fileextinfo_s {
    char extension[13];
    char type;
    char platform;
    char len;
} FILEEXTINFO;

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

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
inline int NuFileWrite(int file, void *data, int size) {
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

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)
#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)
struct NUDATHDR;
// GLOBAL: LEGOINDY 0x00b037d0
static NUDATHDR *curr_dat;

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

// Opens through the current data file system (the global swapped by
// NuWin32SetDFS).
// FUNCTION: LEGOINDY 0x006b46b0
int NuFileOpen(char *path, int mode) {
    return NuFileOpenDF(path, mode, curr_dat, 0);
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

// GLOBAL: LEGOINDY 0x00b037d8
extern int nufile_buffering_enabled;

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

extern int DontDoFileUpperCaseHack;

// Not paired with a LIJ1 address: the functions here need it.
static void NuFileUpCase(NUFILEDEVICE *device, char *filepath) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline int NuDatFileFindTree(NUDATHDR *header, char *name) {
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
extern int datsys_offset;

// Not paired with a LIJ1 address: the functions here need it.
static __int64 NuDatCalcPos(NUDATHDR *header, int index) {
    __int64 pos = index;

    if (header->version <= -2) {
        pos <<= 8;
    }
    pos += datsys_offset;
    return pos;
}

// GLOBAL: LEGOINDY 0x00970764
int nufile_lsn_allowed = 1;

// FUNCTION: LEGOINDY 0x006b4800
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

__int64 NuFileSeek(int file, __int64 offset, int whence);

// FUNCTION: LEGOINDY 0x006b46d0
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
// FUNCTION: LEGOINDY 0x006b4750
__int64 NuFileSize(char *filepath) {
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

int NuFileWriteInt(int file, int value);

int NuFileWrite(int file, void *data, int size);

unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);

struct FILEBUFINFO;
struct NUDATFILEINFO;
struct NUDFNODE;

typedef struct nufpar_s {
    char *file_buf;             // 0x00
    int file_handle;            // 0x04
    char file_name[0x100];      // 0x08
    char line_buf_store[0x402]; // 0x108
    char word_buf_store[0x402]; // 0x50a
    char *line_buf;             // 0x90c
    char *word_buf;             // 0x910
    int line_buf_size;          // 0x914
    int word_buf_size;          // 0x918
    int line_num;               // 0x91c
    int line_pos;               // 0x920
    int char_pos;               // 0x924
    int buf_start;              // 0x928
    int buf_end;                // 0x92c

    union {
        void *jump[8];
        struct nufpcomjump_s *jump_ctx[8];
    }; // 0x930

    union {
        void *jump2[8];
        struct nufpcomjump_s *jump_ctx2[8];
    }; // 0x950

    int command_pos; // 0x970
    int size;        // 0x974
    char is_utf16;   // 0x978
    char is_utf8;    // 0x979
    char pad97a[2];
    void *separator_list;   // 0x97c
    void *separator_tokens; // 0x980
} NUFPAR;

// Empty in the release build; callers know it clobbers nothing.
static void NuFileError_6b48d0(...) {
}

void Unk_InlineUser_6b48d0(char *p) {
    NuFileError_6b48d0(p);
}

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006b48d0
void NuFParResume(NUFPAR *parser) {
    if (parser->file_handle >= 0x400 && parser->file_handle < 0x800) {
        return;
    }
    if (parser->file_name[0] == '\0') {
        NuFileError_6b48d0();
    }
    parser->file_handle = NuFileOpen(parser->file_name, 0);
    if (parser->file_handle == 0) {
        NuFileError_6b48d0();
    }
    NuFileSeek(parser->file_handle, parser->char_pos, 0);
    parser->buf_end = parser->char_pos - 1;
}

// Saves a finished pad recording (size, data, 0xe0f trailer) to filepath.
// FUNCTION: LEGOINDY 0x006b49e0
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
// FUNCTION: LEGOINDY 0x006b4a70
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

void NuPadRecordSave(char *filepath);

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

__int64 NuFilePos(int file);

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

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x006b4940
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
