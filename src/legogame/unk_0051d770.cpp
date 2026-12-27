// legogame/unk_0051d770.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stdarg.h>
#include <stdlib.h>
#include <windows.h>

struct PcCfgView {
    void FUN_lb1x00524d80(void *a, bool b, u8 c);
};

struct PcCfgLoadView {
    void FUN_lb1x00524df0();
    void FUN_0051ca30();
};

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

struct Unk_lb1x00525010_s {
    u8 unk_00[0x439];
    u8 value; // 0x439
    u8 Get();
};

struct Unk_lb1x00525020_s {
    u8 unk_00[0x457];
    u8 value; // 0x457
    void Set(u8 v);
};

struct Unk_lb1x00525030_s {
    u8 unk_00[0x45a];
    u8 value; // 0x45a
    void Set(u8 v);
};

struct Unk_lb1x00525040_s {
    u8 unk_00[0x464];
    u8 value; // 0x464
    void Set(u8 v);
};

struct Unk_lb1x00525050_s {
    u8 unk_00[0x472];
    u8 value; // 0x472
    void Set(u8 v);
};

struct Unk_lb1x00525060_s {
    u8 unk_00[0x47b];
    u8 value47b; // 0x47b
    u8 value47c; // 0x47c
    void Set(u8 v);
};

struct Unk_lb1x00525080_s {
    u8 unk_00[0x47d];
    u8 value; // 0x47d
    void Set(u8 v);
};

struct Unk_lb1x00525090_s {
    u8 unk_00[0x5d4];
    i32 value; // 0x5d4
    i32 Get();
};

struct Unk_lb1x005250a0_s {
    u8 unk_00[0x5d8];
    i32 value; // 0x5d8
    i32 Get();
};

struct Unk_lb1x005250b0_s {
    u8 unk_00[0x65c];
    i32 value; // 0x65c
    i32 Get();
};

struct Unk_0051d770_s {
    u8 unk_00[0x664];
    u8 value; // 0x664
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0051d770
void Unk_0051d770_s::Set(u8 v) {
    value = v;
}

struct Unk_0051d780_s {
    u8 unk_00[0x670];
    i32 value; // 0x670
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x0051d780
void Unk_0051d780_s::Set(i32 v) {
    value = v;
}

// FUNCTION: LEGOINDY 0x0051d790
i32 Unk_0051d790(void) {
    return g_unk009cc4c4;
}

// FUNCTION: LEGOINDY 0x0051d7a0
i32 Unk_0051d7a0(void) {
    return 0;
}

// GLOBAL: LEGOINDY 0x009cbc98
extern u8 g_unk009cbc98[];

// FUNCTION: LEGOINDY 0x0051e490
extern "C" i32 NuKeyboardDevicePresent(i32 index) {
    return g_unk009cbc98[index];
}
