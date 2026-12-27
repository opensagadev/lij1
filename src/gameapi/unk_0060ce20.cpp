// gameapi/unk_0060ce20.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"

struct Unk006371b0Aux {
    char pad0[0x28];
    f32 value;
};

struct Unklb1x006371b0 {
    char pad0[0x24d];
    u8 flag;
    char pad24e[0x9d0 - 0x24e];
    i16 result;
    char pad9d2[0x112c - 0x9d2];
    Unk006371b0Aux *aux;
    void Update();
};

struct Unk00637020Entry {
    u32 x, y, z;
    f32 r, r2;
    i32 extra;
};

// GLOBAL: LEGOINDY 0x00ad0bb0
extern Unk00637020Entry g_unk00ad0bb0[32];
// GLOBAL: LEGOINDY 0x00ad0eb4
extern i32 g_unk00ad0eb4;

struct Unk006370f0Ent {
    u32 x, y, z;
    f32 r, r2;
};

struct Unklb1x_636_f40V3 {
    u32 x, y, z;
};

__declspec(align(16)) struct Unklb1x_636_f40V4 {
    f32 x, y, z, w;
};

struct Unklb1x_636_f40Inner {
    void FUN_00695470(Unklb1x_636_f40V4 *p, f32 b, f32 c);
};

struct Unk636f40Aux {
    char pad0[0x30];
    Unklb1x_636_f40Inner inner;
};

struct Unklb1x_636_f40World {
    char pad0[0x5290];
    Unk636f40Aux *aux;
};

// GLOBAL: LEGOINDY 0x00ad0eb0
extern i32 g_unk00ad0eb0;
// GLOBAL: LEGOINDY 0x00ad0a70
extern Unk006370f0Ent g_unk00ad0a70[];

// FUNCTION: LEGOINDY 0x0060ce20
void FUN_0060ce20(f32 *pos, f32 r, i32 extra) {
    if (pos != 0 && g_unk00ad0eb4 < 32) {
        *(NUVEC *)&g_unk00ad0bb0[g_unk00ad0eb4].x = *(NUVEC *)pos;
        g_unk00ad0bb0[g_unk00ad0eb4].r = r;
        g_unk00ad0bb0[g_unk00ad0eb4].r2 = r * r;
        g_unk00ad0bb0[g_unk00ad0eb4].extra = extra;
        g_unk00ad0eb4++;
    }
}

struct Unk0060ce80Info {
    char pad0[0x232];
    u8 b232;
};

struct Unk0060ce80Mid {
    char pad0[0x24];
    Unk0060ce80Info *info24;
};

struct Unk0060ce80Obj {
    char pad0[0x54];
    Unk0060ce80Mid *mid54;
    char pad58[0x24f - 0x58];
    i8 b24f;
    char pad250[0x1418 - 0x250];
    u32 flags1418;
};

extern u32 g_unk009359cc[][7];

// Not paired with a LIJ1 address: the functions here need it.
static i32 Unk_0060ce80(Unk0060ce80Obj *o) {
    if (!(o->flags1418 & 0x100)) {
        u8 b = o->mid54->info24->b232;
        if (b) {
            u32 m = g_unk009359cc[o->b24f][0];
            if (m & 0x700000) {
                if ((m & 0x100000) && (b & 1)) {
                    return 1;
                }
                if ((m & 0x200000) && (b & 2)) {
                    return 1;
                }
                if ((m & 0x400000) && (b & 4)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern u32 g_unk0093564c[][7];
// GLOBAL: LEGOINDY 0x009369d4
extern i32 g_unk009369d4;

void Hint_SetComplete(i32 id);

// FUNCTION: LEGOINDY 0x0060cef0
i32 Unk_0060cef0(f32 *pos, Unk0060ce80Obj *o) {
    i32 n = g_unk00ad0eb0;
    if (n != 0) {
        i32 i;
        Unk006370f0Ent *e = g_unk00ad0a70;
        for (i = 0; i < n; i++, e++) {
            f32 dx = pos[0] - *(f32 *)&e->x;
            f32 dz = pos[2] - *(f32 *)&e->z;
            f32 d = dx * dx + dz * dz;
            if (d < e->r2) {
                if (o != 0 && Unk_0060ce80(o)) {
                    if (*(i8 *)((char *)o + 0x251) >= 0 && *(i8 *)((char *)o + 0x251) < 0x20 &&
                        (g_unk0093564c[*(i8 *)((char *)o + 0x251)][0] & 0x80000)) {
                        Hint_SetComplete(g_unk009369d4);
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

struct Unklb1x_637_200Info {
    char pad0[0x1b8];
    i16 sfx; // 0x1b8
    char pad1ba[0x232 - 0x1ba];
    u8 mask; // 0x232
};

struct Unklb1x_637_200Mid {
    char pad0[0x24];
    Unklb1x_637_200Info *info; // 0x24
};

struct Unklb1x_637_200Obj {
    char pad0[0x54];
    Unklb1x_637_200Mid *mid; // 0x54
    char pad58[0x80 - 0x58];
    f32 x80;
    f32 y84;
    f32 z88;
    char pad8c[0x194 - 0x8c];
    f32 f194;
    char pad198[0x9db - 0x198];
    signed char slot; // 0x9db
};

struct Unk637200CInfo {
    u32 pad0[2];
    u64 flags; // 0x08
};

struct Unklb1x00637430Inner {
    char pad0[0xac];
    f32 fac;
};

struct Unklb1x00637430Mid {
    char pad0[0x24];
    Unklb1x00637430Inner *in24;
};

struct Unklb1x00637430Model {
    char pad0[0xc];
    i32 *tab;
};

struct Unklb1x00637430Obj {
    char pad0[0x50];
    Unklb1x00637430Model *model;
    Unklb1x00637430Mid *mid;
    char pad58[2];
    u16 angle;
    char pad5c[0x9d0 - 0x5c];
    u16 anim;
    char pad9d2[0x1440 - 0x9d2];
    f32 f1440;
    char pad1444[4];
    f32 f1448;
};

struct Unklb1x006374f0Obj {
    char pad0[0x5c];
    f32 pos[1];
    char pad60[0x19c - 0x60];
    f32 pos2[1];
    char pad1a0[0x1fc - 0x1a0];
    u32 flags;
    char pad200[0x15b0 - 0x200];
    i16 slot;
    char pad15b2[0x1648 - 0x15b2];
};

// GLOBAL: LEGOINDY 0x00ad0eb0
extern i32 g_unk00ad0eb0;
// GLOBAL: LEGOINDY 0x00ad0eb4
extern i32 g_unk00ad0eb4;
