// nu2api/nucore/unk_006b4b70.cpp: ported from lb1 (tools/mapping/port.py).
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

// GLOBAL: LEGOINDY 0x00af97b8
extern NuPad g_nuPads[16];

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnkaedab0 {
    int pad;
    int value; // port
    int valid; // is_active
};

// GLOBAL: LEGOINDY 0x00aedaac
extern NuPadUnkaedab0 g_nuPadUnkaedab0[3];

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

// GLOBAL: LEGOINDY 0x009707bc
extern int g_nuPadUnk9707bc;
// GLOBAL: LEGOINDY 0x00ae0598
extern NUAPI nuapi;
// GLOBAL: LEGOINDY 0x00b0386c
extern short g_nuPadUnkb0386c; // CurrentStringBank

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

// GLOBAL: LEGOINDY 0x00b03840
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

static int NuFileWrite(int file, void *data, int size);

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

static volatile NuFileUnkae4ed0 *unpack_file_info;
static volatile NUDATOPENFILEINFO *unpack_file_odi;
// GLOBAL: LEGOINDY 0x00aee0d0
static int decode_buffer_left;
// Buffer sizes unknown (saga's 0x40000 would overlap neighbouring globals).
// GLOBAL: LEGOINDY 0x00ae54a0
static char decode_buffer[0x10000];
// GLOBAL: LEGOINDY 0x00ae5298
static int decode_buffer_pos;
// GLOBAL: LEGOINDY 0x00ad8598
static char read_buffer[0xc000];
// GLOBAL: LEGOINDY 0x00af9ff8
static volatile int read_buffer_size;
// GLOBAL: LEGOINDY 0x00b01798
static volatile int read_buffer_decoded_size;

int NuFileRead(int file, void *buf, int size);

int ExplodeBufferSize(char *buf);

int ExplodeCompressedSize(char *buf);

int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size);

// Not paired with a LIJ1 address: the functions here need it.
static void NuDatFileDecodeNext(void) {
    char char_buf[12];

    NuFileRead(unpack_file_odi->dat_file, char_buf, 0xc);
    read_buffer_decoded_size = ExplodeBufferSize(char_buf);
    read_buffer_size = ExplodeCompressedSize(char_buf) - 0xc;
    NuFileRead(unpack_file_odi->dat_file, read_buffer, read_buffer_size);
    unpack_file_info->i10 += read_buffer_size + 0xc;
    unpack_file_odi->pos = unpack_file_info->i10;
}

// FUNCTION: LEGOINDY 0x006b4fb0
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
            buf = (void *)((char *)buf + bytes_read);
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

// Not paired with a LIJ1 address: the functions here need it.
static int NuMemFileWrite(int file, void *data, int size) {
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

int NuDatFileRead(int file, void *buf, int size);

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

void Unk006a9510(...);

__int64 NuFileSeek(int file, __int64 offset, int whence);

void NuPadUpdatePads(void);

int NuFileWrite(int file, void *data, int size);

int NuFileWrite(int file, void *data, int size);

// FUNCTION: LEGOINDY 0x006b4b70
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
                Unk006a9510();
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

// GLOBAL: LEGOINDY 0x00b03840
extern int g_nuPadUnkb03840;

// Not paired with a LIJ1 address: the functions here need it.
inline void NuPadRecordPlay(NUGENERICPAD *pad) {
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
// GLOBAL: LEGOINDY 0x00b03888
int g_nuPadUnkb03888;

#define SCANNED ((NUGENERICPAD *)g_nuPads)

// FUNCTION: LEGOINDY 0x006b5180
void NuPadUpdatePads(void) {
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
