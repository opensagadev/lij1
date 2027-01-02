// nu2api/nucore/unk_006b5850.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "lb1/nu2api/nucore/nufile.h"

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

typedef u16 NUWCHAR;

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

__int64 NuFilePos(int file);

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

extern "C" int NuFileRead(int file, void *buf, int size);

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
    i16 year; // 0x16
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
    i16 child_idx;   // 0x0
    i16 sibling_idx; // 0x2
    char *name;      // 0x4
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
    i16 unknown;                     // 0xb0
    i16 mode;                        // 0xb2
    int unknown2;                    // 0xb4
    int unknown3;                    // 0xb8
    char *name;                      // 0xbc
};

__int64 NuFileSeek(int file, __int64 offset, int whence);

u16 NuFileReadWChar(int file) {
    i16 value = 0;
    NuFileRead(file, &value, sizeof(u16));
    return value;
}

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

typedef u16 NUWCHAR;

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

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

static inline char NuFileReadChar(int file) {
    char value = 0;
    NuFileRead(file, &value, 1);
    return value;
}

/* What a report function hands back. The shipped bodies are empty and no caller reads it, but a structure
 * result is what makes VC8 keep the calls (decomp-tools' notes). */
typedef struct nureport_s {
    i32 code;
} NUREPORT;

/* The file and parser error report: a format and up to two values, of which callers pass none, one or two. Its
 * print is compiled out of the shipped build and nothing is returned; the structure result keeps every call, and
 * callers know that it changes neither registers nor memory. */
NUREPORT NuFileError(const char *format, i32 value0, i32 value1);

typedef struct pc_nufile_readblock_s { // size 0x10
    i32 tag;                           // 0x0
    i32 size;                          // 0x4
    i64 position;                      // 0x8
} PC_NUFILE_READBLOCK;

PC_NUFILE_READBLOCK nufile_blkinfo[1024] = {0};

i32 nufile_blkcnt = 1;

typedef i32 NUFILE;

/* Release remainder of a debug print: callers pass nothing, a name or a format with values. */
NUREPORT NuFileError();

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

extern int nufile_lasterror;
extern NuFileUnkafaff0 memfiles[20];
extern NuFileUnkae4ed0 g_nuFileUnkae4ed0[20];
int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);
int NuFileStatus(int file);
int NuDatFileRead(int file, void *buf, int size);
void NuFileClose(int file);
__int64 NuPSFileLSeek(int handle, __int64 offset, int whence);
extern "C" void Unk_006a9510(...);
__int64 NuDatFileSeek(int file, __int64 offset, int whence);

inline __int64 NuMemFileSeek(int file, __int64 offset, int whence) {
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

// NuFileSeek as it is inlined here: the same file holds both in the original.
inline __int64 NuFileSeekChecked(int file, __int64 offset, int whence) {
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

inline __int64 NuDatFileSeek(int file, __int64 offset, int whence) {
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
    info->i10 = NuFileSeekChecked(open_info->dat_file, offset_in_dat, 0);
    open_info->pos = info->i10;
    return info->i10;
}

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

extern int nufile_buffering_enabled;
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);
int NuFileStatus(int file);
extern int datsys_offset;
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

NUDATHDR *NuDatOpenEx(const char *filepath, VARIPTR *arena, i32 *size_out, i16 mode);

NUDATHDR *NuDatOpen(const char *filepath, VARIPTR *buf, i32 *unused) {
    return NuDatOpenEx(filepath, buf, unused, 0);
}
