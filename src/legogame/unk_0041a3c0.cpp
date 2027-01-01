// legogame/unk_0041a3c0.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct nuvec_s;

#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

#include <stdlib.h>

struct Unk4166b0Player {
    char pad0[0x1fc];
    u8 f1fc;
};
struct nuvec_s;

#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuvec.h"

struct Unklb1x_41a_080Spline {
    u8 pad0[8];
    NUVEC *pts; // 0x08
};

struct Unklb1x_41a_080Socket { // size 0x184
    u8 pad0[0x14];
    struct nugspline_s *spline; // 0x14
    u8 pad18[0x68 - 0x18];
    u16 flags; // 0x68
    u8 pad6a[0x184 - 0x6a];
};

struct Unklb1x_41a_080SockSys {
    Unklb1x_41a_080Socket *sockets; // 0x00
};

struct Unklb1x_41a_080Splines {
    u8 pad0[8];
    Unklb1x_41a_080Spline *spline8; // 0x08
    u8 padc[0x3c - 0xc];
    Unklb1x_41a_080Spline *spline3c; // 0x3c
    u8 pad40[0x60 - 0x40];
    Unklb1x_41a_080Spline *spline60; // 0x60
};

struct Unklb1x_41a_080Level {
    u8 pad0[0x90];
    f32 f90; // 0x90
    u8 pad94[0xac - 0x94];
    f32 roll_scale; // 0xac
    u8 padb0[0xc0 - 0xb0];
    f32 pullback_scale; // 0xc0
    f32 lateral_scale;  // 0xc4
    u8 padc8[0xdb - 0xc8];
    u8 position_seek; // 0xdb
    u8 angle_seek;    // 0xdc
};

struct Unklb1x_41a_080World {
    u8 pad0[0x12c];
    Unklb1x_41a_080Level *level; // 0x12c
    u8 pad130[0x29cc - 0x130];
    Unklb1x_41a_080SockSys *sock_sys; // 0x29cc
    u8 pad29d0[0x2b08 - 0x29d0];
    Unklb1x_41a_080Splines *splines; // 0x2b08
};

#include "lb1/gameapi/gamepads_unk.h"

struct Unk41a080Def {
    u8 pad0[4];
    u32 flags4; // 0x04
};

struct Unklb1x_41a_080Techno {
    u8 pad0[0x6c];
    f32 f6c; // 0x6c
};

struct Unklb1x_41a_080Obj {
    u8 pad0[0x54];
    Unk41a080Def *def; // 0x54
    u8 pad58[4];
    NUVEC position; // 0x5c
    u8 pad68[0x80 - 0x68];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x1c0 - 0x8c];
    NUVEC previous_position; // 0x1c0
    u8 pad1cc[0x1f8 - 0x1cc];
    u32 f1f8; // 0x1f8
    u32 f1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 f246; // 0x246
    u8 pad248[0x254 - 0x248];
    u8 b254; // 0x254
    u8 pad255[2];
    u8 b257; // 0x257
    u8 pad258[0x9bc - 0x258];
    Unklb1x_41a_080Techno *p9bc; // 0x9bc
    u8 pad9c0[0x9d9 - 0x9c0];
    u8 b9d9; // 0x9d9
    u8 pad9da;
    u8 b9db; // 0x9db
    u8 pad9dc[0x9ef - 0x9dc];
    i8 b9ef; // 0x9ef
    u8 pad9f0[0x1098 - 0x9f0];
    f32 f1098[3][4]; // 0x1098, camera axes
    u8 pad1ca8[0x112c - 0x10c8];
    GAMEPAD_s *pad; // 0x112c
    u8 pad1130[0x1304 - 0x1130];
    u16 f1304; // 0x1304
    u8 pad1306[2];
    u16 f1308; // 0x1308
    u8 pad130a[0x132e - 0x130a];
    u16 f132e; // 0x132e
    u8 pad1330[0x1464 - 0x1330];
    NUVEC f1464; // 0x1464
    u8 pad1470[0x15c2 - 0x1470];
    u8 b15c2; // 0x15c2
};

#define WORLD41A080 ((Unklb1x_41a_080World *)WORLD)
#define PLAYER41A080(i) ((Unklb1x_41a_080Obj *)Player[i])

#include <string.h>

#include "lb1/nu2api/numath/nuinline_unk.h"

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

extern Unk4166b0Player *Player[2];

f32 Unk_InlineUser_0041a240(f32 f) {
    return NuFabs(f);
}

static f32 NuSinApprox(i32 angle) {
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

f32 Unk_InlineUser_0041a260(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0041a320(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_0041a370(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

// from lb1 legogame/unk_00421f90.cpp
static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

void Unk_InlineUser_0041a3c0(f32 *dst, f32 *src) {
    NuMtxCopyInline(dst, src);
}
