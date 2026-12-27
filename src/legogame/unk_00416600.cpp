// legogame/unk_00416600.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/numath/nuvec.h"

struct Unk00416600Player {
    u8 pad0[0x80];
    nuvec_s pos;
};

// GLOBAL: LEGOINDY 0x00aae210
extern Unk00416600Player *g_unk00aae210;
// GLOBAL: LEGOINDY 0x009084bc
extern void *g_unk009084bc;
// GLOBAL: LEGOINDY 0x009084c0
extern nuvec_s g_unk009084c0;
// GLOBAL: LEGOINDY 0x009084e0
extern i32 g_unk009084e0;
struct nuvec_s;

struct Unk418efVec {
    f32 x, y, z;
};

#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

struct Unk_lb1x00418ed0_s {
    u8 unk_00[0x4];
    f32 value; // 0x4
    f32 Get();
};

// FUNCTION: LEGOINDY 0x00416600
void ViewCamSetActive(void *cam, i32 flag) {
    if (g_unk00aae210 == 0) {
        return;
    }
    g_unk009084bc = cam;
    if (cam != 0) {
        g_unk009084e0 = flag;
        g_unk009084c0 = g_unk00aae210->pos;
    } else {
        g_unk009084e0 = 0;
    }
}

// FUNCTION: LEGOINDY 0x00416670
void *GetUnk009084bc() {
    return g_unk009084bc;
}

// FUNCTION: LEGOINDY 0x00416680
i32 GetUnk009084e0() {
    return g_unk009084e0;
}

// FUNCTION: LEGOINDY 0x00416690
nuvec_s *GetUnk009084c0Ptr() {
    return &g_unk009084c0;
}

// FUNCTION: LEGOINDY 0x004166a0
void Unk004166a0(void) {
}

#include <stdlib.h>

struct Unklb1x00419f90Obj {
    char pad0[0x246];
    u16 f246;
    char pad248[0x896 - 0x248];
    u16 f896;
    char pad898[0x988 - 0x898];
    f32 f988;
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9d9 - 0x99c];
    u8 f9d9;
    char pad9da[0x9db - 0x9da];
    signed char f9db;
    char pad9dc[0x1325 - 0x9dc];
    u8 f1325;
};

struct Unk4166b0Vec {
    f32 x, y, z;
};

struct Unk4166b0Player {
    char pad0[0x1fc];
    u8 f1fc;
};

struct Unk4199a0Def {
    u8 pad0[4];
    u8 flags4; // 0x04
};

struct Unklb1x_419_9a0Surf {
    u8 pad0[0x14];
    u8 flags14; // 0x14
};

struct Unklb1x_419_9a0Piece {
    u8 pad0[0x34];
    i32 plat; // 0x34
};

struct Unk4199a0Ent {
    u8 pad0[8];
    u8 count; // 0x08
    u8 pad9[0x24 - 9];
    u8 *items; // 0x24, stride 0x28, handle at +4
};

struct Unklb1x_419_9a0Link {
    u8 pad0[0x34];
    Unk4199a0Ent *ent; // 0x34
    u8 pad38[0xac - 0x38];
    i16 plat; // 0xac
};

struct Unk4199a0Flags {
    u32 low : 23;
    u32 grounded : 1;
    u32 settled : 1;
};

struct Unklb1x_419_9a0Obj {
    u8 pad0[0x54];
    Unk4199a0Def *def; // 0x54
    u8 pad58[4];
    f32 x, y, z; // 0x5c
    u8 pad68[0xa8 - 0x68];
    f32 fa8; // 0xa8
    u8 pada8[0x1dc - 0xac];
    f32 f1dc; // 0x1dc
    f32 f1e0; // 0x1e0
    u8 pad1e4[0x1fc - 0x1e4];
    u8 f1fc; // 0x1fc
    u8 pad1fd[0x257 - 0x1fd];
    u8 f257;
    u8 pad258[0x9bc - 0x258];
    Unklb1x_419_9a0Link *link; // 0x9bc
    u8 pad9c0[0x9db - 0x9c0];
    u8 f9db;
    u8 pad9dc[0x1144 - 0x9dc];
    Unklb1x_419_9a0Surf *surf; // 0x1144
    u8 pad1148[0x1158 - 0x1148];
    i32 f1158;
    u8 plb1x_ad1_15c[0x11d4 - 0x115c];
    f32 f11d4;
    u8 plb1x_ad1_1d8[0x120c - 0x11d8];
    f32 f120c;
    u8 pad1210[0x1310 - 0x1210];
    u8 f1310;
    u8 pad1311[0x13fc - 0x1311];
    f32 f13fc;
    f32 f1400;
    u8 pad1404[0x1410 - 0x1404];
    Unk4199a0Flags fl; // 0x1410
    u8 pad1414[0x1524 - 0x1414];
    f32 f1524;
};

struct Unk4199a0Cam {
    u8 pad0[0x11c];
    Unk4166b0Vec pos;
};

struct Unklb1x_419_9a0Level {
    u8 pad0[0x64];
    u32 flags64; // 0x64
};

struct Unklb1x_419_9a0World {
    u8 pad0[0x12c];
    Unklb1x_419_9a0Level *level; // 0x12c
};
struct nuvec_s;

#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuvec.h"

struct Unklb1x_41a_080Sock { // SOCKPOSITION, size 0x38
    u8 b0;
    i8 sock_index;      // 0x01
    i16 segment;        // 0x02
    f32 ratio;          // 0x04
    f32 f8[8];          // 0x08
    i16 next_segment;   // 0x28
    i8 candidate_count; // 0x2a
    u8 flags;           // 0x2b
    i32 i2c[3];         // 0x2c
};

struct GAMECAMERA_s {
    Unklb1x_41a_080Sock sock_position; // 0x000
    numtx_s mtx;                       // 0x038
    numtx_s target_mtx;                // 0x078
    numtx_s render_mtx;                // 0x0b8
    NUVEC shaken_right;                // 0x0f8
    NUVEC shaken_up;                   // 0x104
    NUVEC dir;                         // 0x110
    NUVEC position;                    // 0x11c
    NUVEC target;                      // 0x128
    NUVEC blend_start_position;        // 0x134
    NUVEC desired_position;            // 0x140
    NUVEC blend_end_position;          // 0x14c
    NUVEC blend_destination_pos;       // 0x158
    NUVEC blend_start_target;          // 0x164
    u8 pad170[0x17c - 0x170];          // 0x170
    NUVEC blend_end_target;            // 0x17c
    NUVEC blend_destination_target;    // 0x188
    u8 pad194[0x1bc - 0x194];          // 0x194
    f32 blend_time;                    // 0x1bc
    f32 blend_duration;                // 0x1c0
    f32 blend_curve;                   // 0x1c4
    f32 judder_time;                   // 0x1c8
    f32 judder_duration;               // 0x1cc
    u8 pad1d0[0x1e0 - 0x1d0];          // 0x1d0
    f32 position_seek;                 // 0x1e0
    f32 angle_seek;                    // 0x1e4
    f32 pullback_target;               // 0x1e8
    f32 pullback;                      // 0x1ec
    f32 lateral_target;                // 0x1f0
    f32 lateral;                       // 0x1f4
    i32 pitch;                         // 0x1f8
    i32 yaw;                           // 0x1fc
    i32 roll;                          // 0x200
    u16 blend_start_pitch;             // 0x204
    u16 desired_pitch;                 // 0x206
    u16 blend_start_yaw;               // 0x208
    u16 desired_yaw;                   // 0x20a
    u16 blend_start_roll;              // 0x20c
    u16 desired_roll;                  // 0x20e
    u8 judder_reverse;                 // 0x210
    u8 judder_axis;                    // 0x211
    u8 reset_blend;                    // 0x212
    u8 blend_mode;                     // 0x213
    i8 mode;                           // 0x214
    i8 previous_mode;                  // 0x215
    i8 previous_camera_mode;           // 0x216
    u8 pad217[0x238 - 0x217];          // 0x217
    f32 adjusted_pitch_offset;         // 0x238
    f32 adjusted_yaw_offset;           // 0x23c
};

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

struct Unk41a080Camera {
    numtx_s mtx; // 0x00
    f32 fov;     // 0x40
};

struct Unklb1x_41a_080Save {
    u8 pad0[0x10];
    u8 b10; // 0x10
};

// Saga's VIEWCAM without its first word.
struct Unklb1x_41a_080ViewCam {
    void *mode;     // 0x00
    NUVEC target;   // 0x04
    i16 pitch;      // 0x10
    i16 yaw;        // 0x12
    f32 distance;   // 0x14
    f32 height;     // 0x18
    f32 f1c;        // 0x1c
    f32 f20;        // 0x20
    GAMEPAD_s *pad; // 0x24
};

#define WORLD41A080 ((Unklb1x_41a_080World *)WORLD)
#define PLAYER41A080(i) ((Unklb1x_41a_080Obj *)Player[i])

#include <string.h>

#include "lb1/nu2api/numath/nuinline_unk.h"

struct WORLDINFO_s;
struct GAMEANIMSET_s;
extern WORLDINFO_s *WORLD;
extern i32 VehicleArea;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
f32 NuVecMagVU0(nuvec_s *v);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 scale);
void CentreTwoPlayerCamera(nuvec_s *out, nuvec_s *a, nuvec_s *b, i32 camera);
i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *pos, f32 *radius, f32 *a, i32 b, i32 c, i32 d);
i32 FUN_005e6620(u8 *object, nuvec_s *position);
nuvec_s *FUN_0059a740(u8 *object);
i32 FUN_0059fd80(u8 *object, nuvec_s *out);
i32 FUN_005a5940(u8 *object, nuvec_s *out);

struct Detonator_415e20 { // size 0x60
    u8 pad00[0xc];
    nuvec_s position; // 0x0c
    u8 pad18[0x34 - 0x18];
    f32 timer; // 0x34
    u8 pad38[0x60 - 0x38];
};

Detonator_415e20 *FUN_005bc850(i32 *count);

// FUNCTION: LEGOINDY 0x00415d00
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

// Where the camera looks for one player: between the player and whatever they use.
// from lb1 legogame/unk_00416600.cpp, with LIJ1's offsets and states
// FUNCTION: LEGOINDY 0x00415e20
static void Unk415e20(u8 *obj, nuvec_s *out, i32 arg) {
    nuvec_s mid;
    nuvec_s look;
    nuvec_s *target;
    f32 height;
    u8 *world;
    i32 count;
    height = ((U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x38) + U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x34)) *
              U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x3c) * 0.5);
    world = (u8 *)WorldInfo_CurrentlyActive();
    if ((U418_RAW(u8, obj, 0x257) != 0 || U418_RAW(i8, obj, 0x9c5) == 0x2b) &&
        !(U418_RAW(u32, U418_RAW(u8 *, ((u8 *)WORLD), 0x12c), 0x64) & 0x40000)) {
        if (U418_RAW(u8, obj, 0x257) != 0) {
            *out = U418_RAW(nuvec_s, obj, 0x5c);
        } else if ((U418_RAW(u32, U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x54), 0x24), 0xfc) & 0x200000) && U418_RAW(f32, obj, 0x980) < 0.5f) {
            *out = U418_RAW(nuvec_s, obj, 0x5c);
        } else {
            *out = U418_RAW(nuvec_s, obj, 0x1c0);
        }
        out->y += height;
        if (VehicleArea != 0 && (U418_RAW(u8, obj, 0x1fc) & 0x80) && U418_RAW(f32, obj, 0x14a8) > 0.0f) {
            f32 k = 1.0 - U418_RAW(f32, obj, 0x14a8) * 0.5;
            if (k < 0.5f) {
                k = NuSinApprox((i32)(k * 2.0 * 16384.0));
            } else {
                k = 1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(((k - 0.5) + (k - 0.5)) * -32768.0)) + 1.0) * 0.5);
            }
            out->x += k * U418_RAW(f32, obj, 0x68);
            out->z += k * U418_RAW(f32, obj, 0x70);
        }
        return;
    }
    target = 0;
    if (U418_RAW(u8, obj, 0x9c5) == 0xf && U418_RAW(u8 *, obj, 0x9a8) != 0 && (U418_RAW(u8, U418_RAW(u8 *, obj, 0x9a8), 0xae) & 0x10)) {
        u8 *p = U418_RAW(u8 *, obj, 0x9a8);
        nuvec_s *a = (nuvec_s *)(p + 0x64);
        nuvec_s *b = (nuvec_s *)(p + 0x40);
        nuvec_s d1, d2;
        f32 inv;
        NuVecSub(&d1, b, a);
        NuVecSub(&d2, b, (nuvec_s *)(obj + 0x5c));
        inv = 1.0f / NuVecMagVU0(&d1);
        d1.x = NuFabs(a->x - b->x) * inv;
        d1.y = NuFabs(a->y - b->y) * inv;
        d1.z = NuFabs(a->z - b->z) * inv;
        out->x = b->x - d2.x * d1.x;
        out->y = b->y - d2.y * d1.y;
        out->z = b->z - d2.z * d1.z;
        return;
    }
    out->x = U418_RAW(f32, obj, 0x5c);
    out->y = U418_RAW(f32, obj, 0x60) + height;
    out->z = U418_RAW(f32, obj, 0x64);
    u8 *hook = U418_RAW(u8 *, obj, 0x14e0);
    if (hook != 0 && (hook = U418_RAW(u8 *, hook, 4)) != 0) {
        target = (nuvec_s *)(hook + 0x80);
    } else if (FUN_005e6620(obj, out) != 0) {
        target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x10);
    } else if (U418_RAW(u32, obj, 0x137c) & 0x200) {
        if (U418_RAW(u8 *, obj, 0x1140) != 0) {
            mid.x = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1140), 0x80) + U418_RAW(f32, obj, 0x80)) * 0.5;
            mid.y = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1140), 0x84) + U418_RAW(f32, obj, 0x84)) * 0.5;
            mid.z = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1140), 0x88) + U418_RAW(f32, obj, 0x88)) * 0.5;
            target = &mid;
        }
    } else {
        switch (U418_RAW(i8, obj, 0x9c5)) {
            case 8:
                if (U418_RAW(u8 *, obj, 0x1570) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x1570) + 0x1c);
                }
                break;
            case 27:
                if (U418_RAW(u8 *, obj, 0x994) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x994) + 0x80);
                }
                break;
            case 29: {
                u8 *q = U418_RAW(u8 *, obj, 0x1128);
                if (q != 0 && (U418_RAW(u8, q, 0x148) & 1)) {
                    target = (nuvec_s *)(q + 0x30);
                }
                break;
            }
            case 45:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x34);
                }
                break;
            case 81:
                if (U418_RAW(f32, U418_RAW(u8 *, obj, 0x9a8), 0x6c) > 0.0f) {
                    target = FUN_0059a740(U418_RAW(u8 *, obj, 0x9a8));
                    if (target != 0) {
                        nuvec_s delta;
                        NuVecSub(&delta, target, out);
                        NuVecScale(&delta, &delta, U418_RAW(f32, U418_RAW(u8 *, obj, 0x9a8), 0x6c));
                        NuVecAdd(&delta, &delta, out);
                        *out = delta;
                        target = 0;
                    }
                }
                break;
            case 89:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x28);
                }
                break;
            case 70:
            case 107:
            case 108:
                if (FUN_0059fd80(obj, &look) != 0) {
                    target = &look;
                }
                break;
            case 40:
                if (FUN_005a5940(obj, &look) != 0) {
                    target = &look;
                }
                break;
            case 105:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x10);
                }
                break;
            case 100:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    void *anim = U418_RAW(void *, U418_RAW(u8 *, obj, 0x9a8), 0x34);
                    if (anim != 0) {
                        GameAnimSet_GetCentreAndRadius((GAMEANIMSET_s *)anim, &look, 0, 0, 2, 1, 0);
                        target = &look;
                    }
                }
                break;
            default: {
                Detonator_415e20 *detonator = FUN_005bc850(&count);
                if (detonator != 0) {
                    for (i32 left = count; left != 0; left--, detonator++) {
                        if (detonator->timer > 0.0f) {
                            if (NuVecDist(&detonator->position, out, 0) < 5.0f) {
                                target = &detonator->position;
                            }
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
    if ((U418_RAW(u32, U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x54), 0x24), 0xfc) & 0x80000) && U418_RAW(u8 *, world, 0x47cc) != 0) {
        mid.x = (U418_RAW(f32, U418_RAW(u8 *, world, 0x47cc), 0x58c) + out->x) * 0.5;
        mid.y = out->y;
        mid.z = (U418_RAW(f32, U418_RAW(u8 *, world, 0x47cc), 0x594) + out->z) * 0.5;
        target = &mid;
    }
    if (target != 0) {
        CentreTwoPlayerCamera(out, out, target, arg);
    }
}

extern Unk4166b0Player *Player[2];

extern i32 LookAtBoth;

// GLOBAL: LEGOINDY 0x00995600
extern i32 g_unk00995600;

// from lb1 legogame/unk_00416600.cpp
// FUNCTION: LEGOINDY 0x004166b0
static void FUN_004166b0(i32 arg, nuvec_s *out) {
    nuvec_s tmp;
    i32 count;
    out->z = 0.0f;
    out->y = 0.0f;
    out->x = 0.0f;
    count = 0;
    for (Unk4166b0Player **pp = Player; (i32)pp < (i32)Player + 8; pp++) {
        Unk4166b0Player *p = *pp;
        if (p != 0 && ((p->f1fc & 0x80) != 0 || LookAtBoth != 0 || g_unk00995600 != 0)) {
            Unk415e20((u8 *)p, &tmp, arg);
            ((void (*)(void *, void *, void *))NuVecAdd)(out, out, &tmp);
            count++;
        }
    }
    if (count > 0) {
        ((void (*)(void *, void *, f32 s))NuVecScale)(out, out, 1.0f / (f32)count);
    }
}

void Unk_InlineUser_004166b0(i32 a, nuvec_s *out) {
    FUN_004166b0(a, out);
    FUN_004166b0(a + 1, out + 1);
}

// from lb1 legogame/unk_00421f90.cpp
// FUNCTION: LEGOINDY 0x0041a3c0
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
