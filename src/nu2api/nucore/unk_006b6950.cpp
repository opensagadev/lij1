// nu2api/nucore/unk_006b6950.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nufile/nupsfile.h"
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/nu2api/nucore/nustring.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\nupad_gen.cpp"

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

extern int g_nuPadUnk9707bc;
extern int g_nuPadUnk9707e8;
// GLOBAL: LEGOINDY 0x00ae0598
extern NUAPI nuapi;
extern short g_nuPadUnkb0386c; // CurrentStringBank

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

void NuPadOpenPS(NUPAD *pad);

void NuLanguageInitPS(void);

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

extern NUSTRINGBANK StringBank[3];
extern NUWCHAR *NuBlankString;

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

// Not paired with a LIJ1 address: the functions here need it.
static void NuPadRecordEndFrame(void) {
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

FILEINFO file_info[0x21];
extern NuFileUnkafaff0 g_nuFileUnkafaff0[20];
extern NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];
NuFileUnklb1x_0b0_0878 g_nuFileUnklb1x_0b0_0878[1];
int g_nuFileUnklb1x_0b0_38a4;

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

extern NUFILEDEVICE *g_unk00970768;
extern NUFILEDEVICE devices[];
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

extern NUFILEDEVICE enum_devices[];
// GLOBAL: LEGOINDY 0x00b037ec
extern int nufile_lasterror;

__int64 NuFilePos(int file);

static int NuFileWrite(int file, void *data, int size);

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
extern int g_unk00970750;

int IsUnk00920825Set(void);

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
static void NuFileExtInitEx(int flags) {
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

// Not paired with a LIJ1 address: the functions here need it.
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

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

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

static int MAX_FILE_ADDRESS;

struct NuFileAddress {
    void *address;
    __int64 position;
};

static NuFileAddress *addr_ref;
static NuFileAddress *addr_pos;
static int pos_count;
static int ref_count;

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

// Not paired with a LIJ1 address: the functions here need it.
static void NuFreeFPar(NUFPAR *parser) {
    parser->file_buf = NULL;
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
struct NUDATHDR;
// GLOBAL: LEGOINDY 0x00b037d0
static NUDATHDR *curr_dat;

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

// Opens through the current data file system (the global swapped by
// NuWin32SetDFS).
// Not paired with a LIJ1 address: the functions here need it.
static int NuFileOpen(char *path, int mode) {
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

extern int nufile_buffering_enabled;

// Not paired with a LIJ1 address: the functions here need it.
static bool NuFileIsTxt(char *path) {
    if (NuStrICmp(NuStrRChr(path, '.'), ".txt") == 0) {
        return true;
    }
    return false;
}

int NuFileSmallFileOpen(char *path);

int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);

void Unk006a9510(...);

// Not paired with a LIJ1 address: the functions here need it.
static int NuFileStatus(int file) {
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
inline int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet) {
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

extern int nufile_lsn_allowed;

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

static void NuPadUpdatePads(void);

f32 NuPostEffectTiming(int *grab);

void NuMovieGrabFrame(void);

extern "C" void NuScreenDump(void);

class NuRndrFrameLightsUnk {
  public:
    void ResetUnk006e1e70();
};

// GLOBAL: LEGOINDY 0x029e72a0
extern NuRndrFrameLightsUnk nuspecial_shadow_manager;
// GLOBAL: LEGOINDY 0x00970788
static f32 g_configMsgTime = 6.0f;
// GLOBAL: LEGOINDY 0x00afb184
extern int g_nuStartupStringY;
// GLOBAL: LEGOINDY 0x00921b00
extern i32 g_unk00921b00; // app active
// GLOBAL: LEGOINDY 0x009cc724
extern i32 g_unk009cc724;
extern void (*nuapi_endframe_callbackfn)(void);
// GLOBAL: LEGOINDY 0x00970778
extern int nuapi_min_delay;
// GLOBAL: LEGOINDY 0x00af744c
extern f32 elapsedShaderTimeAPI;
// GLOBAL: LEGOINDY 0x029f3b40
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

// FUNCTION: LEGOINDY 0x006b6dd0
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
    if (!g_unk00921b00) {
        if (g_unk009cc724) {
            Sleep(1);
            NuProcessSystemEvents();
        } else {
            int exclusive;
            NuPCShowWinCursor(1);
            exclusive = NudxInput_SetMouseExclusive(0);
            NuSoundSystemSuspend();
            while (!g_unk00921b00) {
                Sleep(10);
                if (!NuProcessSystemEvents()) {
                    break;
                }
            }
            NuIsRenderingPossible();
            NuTimeGetChecked(&nuapi.time);
            NuSoundSystemResume();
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
    if (g_unk029f3b40 == 0.0f) {
        nuapi.unk4c += nuapi.frametime;
    }
    NuScreenDump();
    nuspecial_shadow_manager.ResetUnk006e1e70();
    return nuapi.frametime;
}

// FUNCTION: LEGOINDY 0x006b70c0
void NuPadRecordLoad(char *filepath, VARIPTR *buffer, VARIPTR end) {
    nuapi.pad_record.mode = 0;
    if (filepath != 0) {
        int file = NuFileOpenDF(filepath, 0, curr_dat, 0);
        if (file != 0) {
            int size = NuFileReadInt(file);
            nuapi.pad_record.record.u8_ptr = (unsigned char *)NuMemAllocFn(size + 4, ORIGINAL_FILE, 0x433);
            nuapi.pad_record.record.u8_ptr = (unsigned char *)(((unsigned int)nuapi.pad_record.record.u8_ptr + 3) & ~3);
            if (nuapi.pad_record.record.u8_ptr == 0) {
                Unk006a94f0();
                return;
            }
            nuapi.pad_record.buf_start = nuapi.pad_record.record.u8_ptr;
            NuFileReadUnk006b55a0(file, nuapi.pad_record.record.u8_ptr, size);
            NuFileClose(file);
            nuapi.pad_record.buf_end = nuapi.pad_record.record.u8_ptr + size;
            nuapi.pad_record.mode = 2;
        }
    }
}

// FUNCTION: LEGOINDY 0x006b7160
void NuPadRecordInit(int mode, char *filepath, VARIPTR *buffer, VARIPTR end, int size) {
    switch (mode) {
        default:
            nuapi.pad_record.mode = 0;
            break;
        case 1:
            nuapi.pad_record.mode = 1;
            nuapi.pad_record.record.u8_ptr = (unsigned char *)NuMemAllocFn(size + 4, ORIGINAL_FILE, 0x462);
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

// Not paired with a LIJ1 address: the functions here need it.
inline u16 NuFileReadWChar(int file) {
    i16 value = 0;
    NuFileRead(file, &value, sizeof(u16));
    return value;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOINDY 0x006b71e0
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuPadGetMaxGamePads(void) {
    return g_nuPadUnk9707bc;
}

extern int g_nuPadUnkb03840;

// Not paired with a LIJ1 address: the functions here need it.
static void NuPadRecordPlay(NUGENERICPAD *pad) {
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

int Unk00519750(void);

int GetUnk009cbcd0(void);

unsigned char Unk0051c790(int port, unsigned char *lx, unsigned char *ly, unsigned char *rx, unsigned char *ry, unsigned char *l1,
                          unsigned char *l2, unsigned char *r1, unsigned char *r2, unsigned int *buttons, unsigned char *analog_pad,
                          int *analog_button_flags);

int Unk00519790(int port);

void NuPadRecordSave(char *filepath);

void NuPadProcessReadData(NUGENERICPAD *pad);
extern int g_nuPadUnkb03888;

#define SCANNED ((NUGENERICPAD *)g_nuPads)

// Not paired with a LIJ1 address: the functions here need it.
static void NuPadUpdatePads(void) {
    int max_interface_devices;
    int max_game_pads;
    int i;
    int j;
    int has_active_pad;
    int prev;

    max_interface_devices = Unk00519750();
    max_game_pads = NuPadGetMaxGamePads();

    if (GetUnk009cbcd0() == g_nuPadUnkb03888) {
        return;
    }
    g_nuPadUnkb03888 = GetUnk009cbcd0();

    for (i = 0; i < max_interface_devices; i++) {
        SCANNED[i].is_valid =
            Unk0051c790(i, &SCANNED[i].analog_left_x, &SCANNED[i].analog_left_y, &SCANNED[i].analog_right_x, &SCANNED[i].analog_right_y,
                        &SCANNED[i].analog_l1, &SCANNED[i].analog_l2, &SCANNED[i].analog_r1, &SCANNED[i].analog_r2,
                        &SCANNED[i].digital_buttons, &SCANNED[i].unknown_7c, &SCANNED[i].analog_button_flags);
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

// --- nulanguage.cpp ---------------------------------------------------------

void NuLanguageInitPS(void);

// --- nustring_c.cpp wide helpers (saga bodies; Mac order NuToUpperW,
// NuToLowerW, NuStrCatW, NuStrNCatW, NuStrCpyW, NuStrNCpyW, NuStrChrW,
// NuStrRChrW, NuStrLenW, NuStrStrW, NuStrCmpW) -------------------------------

typedef unsigned short NUWCHAR;
// --- bad word filter (saga nustring_c.cpp) ----------------------------------

static unsigned short bad_equiv[][2] = {{'a', '@'}, {'a', '4'}, {'e', '3'}, {'i', '1'}, {'l', '1'}, {'o', '0'}, {'t', '7'}, {0, 0}};
extern unsigned short *bad_fluff;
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
        int len = NuStrLen(tok);
        if (NuStrNCmp(tok, s, len) == 0) {
            return len;
        }
        tok += NuStrLen(tok) + 1;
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
static float NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn) {
    RDPFCTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = get_var_fn;
    get_tok_rdpf(&ctx);
    return f_expr(&ctx);
}

extern i32 g_unk00b03880;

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

// Not paired with a LIJ1 address: the functions here need it.
int NuRDPI_6b6950(char *input) {
    RDPICTXT ctx;

    ctx.buf = input;
    ctx.pos = 0;
    ctx.get_var_fn = 0;
    get_tok_rdpi(&ctx);
    return i_expr(&ctx);
}

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

static NuFileReadBlock nufile_blkinfo[1024];
static int blkcnt = 1;

__int64 NuFilePos(int file);

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

static NuFileWriteBlock nufile_wblkinfo[1024];

int NuFileExists(char *name);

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

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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
static i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr, i32 *size) {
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

// FUNCTION: LEGOINDY 0x006b76f0
void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len, i32 pre_pad) {
    NUFILEPAKHDR *hdr;
    i32 len;
    u32 stored_sum;

    fpk_err = 0;
    if (alignment > 0x2000) {
        Unk006a9510();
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
        Unk006a9510();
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
                Unk006a9510();
                fpk_err = 3;
                return NULL;
            }
            break;
        case 0x1234567a:
            stored_sum = hdr->checksum;
            hdr->checksum = 0;
            if (stored_sum != CalcChecksum(hdr, len)) {
                Unk006a9510();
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
                Unk006a9510();
                fpk_err = 6;
                return NULL;
            }
            break;
        default:
            Unk006a9510(hdr->type);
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
            NuMemCpy(dst, src, items[i].size);
            items[i].data_offset += dst - src;
            end = (u32)dst - pre_pad;
        }
    }
    return hdr;
}

// Not paired with a LIJ1 address: the functions here need it.
static i32 NuFilePakGetItem(void *hdr_ptr, char *item_name) {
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

// Opens a file held in the small-file pak (g_nuFileUnklb1x_0b0_38a4) as id 0x2000.
// Not paired with a LIJ1 address: the functions here need it.
int NuFileSmallFileOpen(char *path) {
    int item;

    if (g_nuFileUnklb1x_0b0_38a4 != 0) {
        item = NuFilePakGetItem((void *)g_nuFileUnklb1x_0b0_38a4, path);
        if (item != 0) {
            while (g_nuFileUnklb1x_0b0_0878[0].i0 != -1) {
            }
            g_nuFileUnklb1x_0b0_0878[0].i0 = item;
            g_nuFileUnklb1x_0b0_0878[0].i4 = 0;
            NuFilePakGetItemInfo((void *)g_nuFileUnklb1x_0b0_38a4, item, (void **)&g_nuFileUnklb1x_0b0_0878[0].i8,
                                 &g_nuFileUnklb1x_0b0_0878[0].ic);
            return 0x2000;
        }
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00b037ec
int nufile_lasterror;
// GLOBAL: LEGOINDY 0x00b037dc
extern int nufile_try_packed;

int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);

struct NUPPHEADER {
    unsigned int magic;
    unsigned int unpacked_size;
    unsigned int packed_size;
};

#define NUPP_SWAP32(value) (((value) >> 24) | (((value) & 0x00ff0000) >> 8) | (((value) & 0x0000ff00) << 8) | ((value) << 24))

// FUNCTION: LEGOINDY 0x006b6950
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
inline int NuPPLoadBuffer(int file, void *buf, int buf_size) {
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

// FUNCTION: LEGOINDY 0x006b7440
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

// FUNCTION: LEGOINDY 0x006b75a0
int NuFileLoadBufferVP(char *filepath, VARIPTR *buf, VARIPTR *buf_end) {
    int len;

    len = NuFileLoadBuffer(filepath, buf->void_ptr, buf_end->addr - buf->addr);
    buf->addr += len;
    return len;
}

// FUNCTION: LEGOINDY 0x006b75d0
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

// FUNCTION: LEGOINDY 0x006b76a0
int NuFileCopy(char *dst, char *src) {
    char buf[0x400];

    return NuFileCopyEx(dst, src, buf, 0x400);
}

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

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
