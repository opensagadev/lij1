// nu2api/nucore/unk_006ac490.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/nucore/nupad.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\nupad_gen.cpp"

// Outside this file; names unknown.
void NuVideoSetBrightnessPS(void);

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
NuPad g_nuPads[16];

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnkaedab0 {
    int pad;
    int value; // port
    int valid; // is_active
};

// GLOBAL: LEGOINDY 0x00aedaac
NuPadUnkaedab0 g_nuPadUnkaedab0[3];

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

// GLOBAL: LEGOINDY 0x00970790
NuPadCurvePoint g_nuPadCurve[1];
// GLOBAL: LEGOINDY 0x009707bc
int g_nuPadUnk9707bc = 2;
// GLOBAL: LEGOINDY 0x00ae0598
NUAPI nuapi;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

void NuPadOpenPS(NUPAD *pad);

// FUNCTION: LEGOINDY 0x006ac5e0
NUPAD *NuPadOpen(int port, int slot) {
    NUPAD *pad;

    pad = (NUPAD *)NuMemAllocFn(sizeof(NUPAD) + 0x800, ORIGINAL_FILE, 0xb4);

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

// FUNCTION: LEGOINDY 0x006ac670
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

// FUNCTION: LEGOINDY 0x006ac730
void NuPadSetConnected(int pad, char connected) {
    g_nuPads[pad].connected = connected;
}

// FUNCTION: LEGOINDY 0x006acb80
void NuPadUnk006acb80(int value) {
    g_nuPadUnk9707bc = value;
}

// FUNCTION: LEGOINDY 0x006accd0
int NuPadGetPort(int i) {
    if (g_nuPadUnkaedab0[i].valid) {
        return g_nuPadUnkaedab0[i].value;
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006accf0
int NuPadGetPlayer(int pad) {
    int result = -1;
    if (g_nuPads[pad].connected) {
        result = g_nuPads[pad].i4;
    }
    return result;
}

// FUNCTION: LEGOINDY 0x006ad3e0
int NuVideoGetAspect(void) {
    return nuapi.video_aspect;
}

// FUNCTION: LEGOINDY 0x006ad4b0
int NuVideoGetSwapMode(void) {
    return nuapi.video_swap_mode;
}

// FUNCTION: LEGOINDY 0x006ad4c0
void NuVideoRollingFrameRateReset(void) {
}

// FUNCTION: LEGOINDY 0x006ad4d0
void NuVideoSetBrightness(float value) {
    nuapi.video_brightness = value;
    NuVideoSetBrightnessPS();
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

#pragma auto_inline(off)
#pragma auto_inline(on)

// --- probably nupad proper ---------------------------------------------------

void Unk00519860(int);
// GLOBAL: LEGOINDY 0x009707b8
int g_nuPadUnk9707b8 = -1;
// GLOBAL: LEGOINDY 0x00b0383c
int g_nuPadUnkb0383c;
// GLOBAL: LEGOINDY 0x00b03840
int g_nuPadUnkb03840;

// FUNCTION: LEGOINDY 0x006ac6c0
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

// FUNCTION: LEGOINDY 0x006acfe0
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

// FUNCTION: LEGOINDY 0x006ad030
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

// FUNCTION: LEGOINDY 0x006ad0a0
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

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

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

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// --- nupad.cpp accessors (Mac order: NuPadClose, ..., NuPadGetFirstActivePad,
// NuPadGetMaxGamePads, ..., NuPadMapPortToPS2Port, ..., NuPadPortUsedByPlayer,
// NuPadInit, NuPadSetDirectMappingState, ..., NuPadRecordStart,
// NuPadRecordSetPlayEndButtons, NuPadRecordSetRecordEndButtons) -------------

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

void NuPadClosePS(NUPAD *pad);

// FUNCTION: LEGOINDY 0x006ac650
void NuPadClose(NUPAD *pad) {
    NuPadClosePS(pad);
    NuMemFreeFn(pad, ORIGINAL_FILE, 0xcc);
}

// FUNCTION: LEGOINDY 0x006ac750
int NuPadGetFirstActivePad(void) {
    return g_nuPadUnk9707b8;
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
// GLOBAL: LEGOINDY 0x00b03811
extern char UseCorrectDeadZoning;
// GLOBAL: LEGOINDY 0x0097078c
float ramp_rate = 0.1f;

// FUNCTION: LEGOINDY 0x006ac490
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

// FUNCTION: LEGOINDY 0x006ac500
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
// FUNCTION: LEGOINDY 0x006ac760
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

// FUNCTION: LEGOINDY 0x006acdd0
int NuPadRead(NUPAD *pad) {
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

// FUNCTION: LEGOINDY 0x006acb70
int NuPadGetMaxGamePads(void) {
    return g_nuPadUnk9707bc;
}

// FUNCTION: LEGOINDY 0x006acb90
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
// GLOBAL: LEGOINDY 0x009707c0
short PlayerLastPort[4] = {-1, -1, -1, -1};

// FUNCTION: LEGOINDY 0x006acbe0
void NuPadMapPlayerToPort(int player, int port) {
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

// FUNCTION: LEGOINDY 0x006acd10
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
// GLOBAL: LEGOINDY 0x00b03840
extern int g_nuPadUnkb03840;

// FUNCTION: LEGOINDY 0x006acd40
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

// FUNCTION: LEGOINDY 0x006acdc0
void NuPadSetDirectMappingState(int state) {
    g_nuPadUnkb0383c = state;
}

// FUNCTION: LEGOINDY 0x006ad090
void NuPadRecordStart(void) {
    nuapi.pad_record.is_recording = 1;
}

// FUNCTION: LEGOINDY 0x006ad110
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

void NuPadProcessReadData(NUGENERICPAD *pad);

#define SCANNED ((NUGENERICPAD *)g_nuPads)

// FUNCTION: LEGOINDY 0x006ad310
void NuPadRecordSetPlayEndButtons(int buttons) {
    nuapi.pad_record.end_play_buttons = buttons;
}

// FUNCTION: LEGOINDY 0x006ad320
void NuPadRecordSetRecordEndButtons(int buttons) {
    nuapi.pad_record.end_record_buttons = buttons;
}

// FUNCTION: LEGOINDY 0x006ad330
void SavePadRecord(void) {
}

// FUNCTION: LEGOINDY 0x006ad340
void SetPadRecPtr(void) {
}

// FUNCTION: LEGOINDY 0x006ad350
void Unk_006ad350(void) {
}

// --- nuptrblock.cpp ---------------------------------------------------------

// FUNCTION: LEGOINDY 0x006ad360
void *NuPtrBlockFix(void *block) {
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

// FUNCTION: LEGOINDY 0x006ad3a0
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

// FUNCTION: LEGOINDY 0x006ad430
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

// FUNCTION: LEGOINDY 0x006ad3f0
int NuVideoGetMode(void) {
    return nuapi.video_mode;
}

// FUNCTION: LEGOINDY 0x006ad400
void NuVideoSetMode(int mode) {
    nuapi.video_mode = mode;
}

// FUNCTION: LEGOINDY 0x006ad410
void NuVideoSetResolution(int width, int height) {
    nuapi.screen_width = width;
    nuapi.screen_height = height;
}

// FUNCTION: LEGOINDY 0x006ad4e0
int NuVideoGetNativeFPS(void) {
    return (int)nuapi.fps;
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
