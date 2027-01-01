// legoapi/charpivot.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/characters/core/character.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static CHARPIVOT *CharPivot = 0;

void CharPivot_Init(CHARPIVOT *table) {
    CharPivot = table;
    if (table != NULL) {
        for (; table->name != NULL; ++table) {
            table->character_id = (i16)CharIDFromName(table->name);
        }
    }
}

struct Unk6757a0Ctx {
    u8 gap0[0x50 - 0x0];
    f32 f50;
    u8 pad54[0x58 - 0x54];
    f32 f58;
    u8 pad5c[0xf0 - 0x5c];
    u32 flags;
    u8 padf4[0x1a8 - 0xf4];
    signed char loc0;
    signed char loc1;
    u8 pad1aa[0x1c4 - 0x1aa];
    u8 state;
    u8 pad1c5[0x1c8 - 0x1c5];
};

struct Unk6757a0Data {
    char pad0[0x24];
    Unk6757a0Ctx *ctx;
};

void Unk631040(struct Unk631040Obj *obj, f32 *m, nuvec_s *out);
extern "C" f32 NuFsqrt(f32 f);
void Unk_006756d0(char *obj, NUVEC *in, NUVEC *out);

struct ANIMPACKET_s {
    u8 pad0[0x30 - 0x0];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 pad31[0x48 - 0x31];
};

i32 RotDiff(u16 current, u16 target);
extern f32 FRAMETIME;

struct Unk675ab0B {
    char pad0[0x24];
    char *p24;
};

struct Unk675ab0Obj {
    char pad0[0x50];
    int *p50;
    Unk675ab0B *p54;
};

// from lb1 gameapi/unk_006754a0.cpp
int FUN_00633aa0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals, int count) {
    int n = 0;
    int j = 0;
    int off = 0x38;
    do {
        if (n >= count) {
            break;
        }
        char *d = obj->p54->p24;
        int idx = d[j + 0x30];
        if (idx == -1) {
            break;
        }
        if (obj->p50[idx + 5] != 0) {
            out[n] = (char *)obj + idx * 64 + 0xbb0;
            if (flags) {
                flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
            }
            if (vals) {
                vals[n] = *(f32 *)(obj->p54->p24 + off);
            }
            n++;
        }
        j++;
        off += 4;
    } while (off < 0x48);
    return n;
}

#define NUSINAPPROX_LINKAGE static

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_00633f60(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}
