// nu2api/nucore/unk_006ab3f0.cpp: ported from lb1 (tools/mapping/port.py).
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
// GLOBAL: LEGOINDY 0x00b03810
extern char rdp_default_multichar_tokens[];

struct nuqtentry_s_6aba50 {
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

struct nuqthdr_s_6aba50 {
    union {
        u32 field_00[5];
        f32 bounds_values[5];
    };

    nuqtentry_s_6aba50 *entries;
    i32 entry_count;
    i32 entry_capacity;
    u8 *data;
    i32 data_used;
    i32 data_capacity;
    i32 element_size;
    i32 field_30;
    i32 field_34;
};

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006aba50
static void NuQTUnfixAddress(nuqthdr_s_6aba50 *header) {
    unsigned int base = -(unsigned int)header;
    for (i32 index = 0; index < header->entry_count; ++index) {
        if (header->entries[index].count > 0) {
            header->entries[index].data = header->entries[index].data + base;
        }
    }
    header->entries = (nuqtentry_s_6aba50 *)((u8 *)header->entries + base);
    header->data = header->data + base;
}

void Unk_InlineUser_006aba50(nuqthdr_s_6aba50 *header) {
    NuQTUnfixAddress(header);
}

struct nuqtentry_s_6aba90 {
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

struct nuqthdr_s_6aba90 {
    union {
        u32 field_00[5];
        f32 bounds_values[5];
    };

    nuqtentry_s_6aba90 *entries;
    i32 entry_count;
    i32 entry_capacity;
    u8 *data;
    i32 data_used;
    i32 data_capacity;
    i32 element_size;
    i32 field_30;
    i32 field_34;
};

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006aba90
static void NuQTFixAddress(nuqthdr_s_6aba90 *header) {
    unsigned int base = (unsigned int)header;
    header->entries = (nuqtentry_s_6aba90 *)((u8 *)header->entries + base);
    header->data = header->data + base;
    for (i32 index = 0; index < header->entry_count; ++index) {
        if (header->entries[index].count > 0) {
            header->entries[index].data = header->entries[index].data + base;
        }
    }
}

void Unk_InlineUser_006aba90(nuqthdr_s_6aba90 *header) {
    NuQTFixAddress(header);
}

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006abac0
static int isnumordot(char c) {
    if ((c >= '0' && c <= '9') || c == '.') {
        return 1;
    }
    return 0;
}

int Unk_InlineUser_006abac0(char c) {
    return isnumordot(c);
}

// FUNCTION: LEGOINDY 0x006abae0
void NuRDPSetMultiCharTokens(char *tokens) {
    rdp_multichar_tokens = rdp_default_multichar_tokens;
    if (tokens != NULL) {
        rdp_multichar_tokens = tokens;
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

// Shift the next control bit into `bit`; the marker bit refills the buffer from
// the next input byte.
// Not paired with a LIJ1 address: the functions here need it.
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
// FUNCTION: LEGOINDY 0x006abb00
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

extern "C" void NuPPUnpack(void *source, void *destination);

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

// FUNCTION: LEGOINDY 0x006ab3f0
static int ElOverlaps(nuqtdim_s *a, nuqtdim_s *b) {
    if (b->x0 < a->x1 && b->x1 > a->x0 && b->y1 < a->y0 && b->y0 > a->y1) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006ab440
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

// FUNCTION: LEGOINDY 0x006ab500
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

// FUNCTION: LEGOINDY 0x006ab530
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

// FUNCTION: LEGOINDY 0x006ab580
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

// FUNCTION: LEGOINDY 0x006ab950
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

// FUNCTION: LEGOINDY 0x006ab9c0
extern "C" i32 NuQTCreate(i32 entry_capacity, i32 data_capacity, i32 element_size, i32 field_34, i32 field_30, f32 field_04, f32 field_0c,
                          f32 field_08, f32 field_10, u8 **cursor, u8 **end) {
    *cursor = reinterpret_cast<u8 *>((reinterpret_cast<unsigned int>(*cursor) + 15) & ~unsigned int(15));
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
        *cursor = reinterpret_cast<u8 *>((reinterpret_cast<unsigned int>(*cursor) + 15) & ~unsigned int(15));
        header->data = *cursor;
        *cursor += data_capacity;
    }
    return 0;
}

i64 PCThreadMilliseconds(void);

u32 NuTimeStartMilliseconds = 0;

// FUNCTION: LEGOINDY 0x006abec0
void NuTimeStartFrame(void) {
    NuTimeStartMilliseconds = PCThreadMilliseconds();
}

// FUNCTION: LEGOINDY 0x006abed0
u32 NuTimeGetStartFrame(void) {
    return NuTimeStartMilliseconds;
}
