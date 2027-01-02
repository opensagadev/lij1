// legogame/unk_00415d00.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00908494 = 1.0f;
f32 g_unk00908498 = 0.95f;
f32 g_unk0090849c = 12.0f;
f32 g_unk009084a0 = 22.5f;
f32 g_unk009084a4 = -12.0f;
f32 g_unk009084a8 = 51.0f;
f32 g_unk009084ac = 1.0f;
f32 g_unk009084b0 = 10.0f;

struct Unk00416600Player {
    u8 pad0[0x80];
    nuvec_s pos;
};

extern "C" Unk00416600Player *player;
extern void *g_unk009084bc;
extern nuvec_s g_unk009084c0;
extern i32 g_unk009084e0;
struct nuvec_s;

#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

struct Unk_00415e10_s {
    u8 unk_00[0x4];
    f32 value; // 0x4
    f32 Get();
};

f32 Unk_00415e10_s::Get() {
    return value;
}

void ViewCamSetActive(void *cam, i32 flag) {
    if (player == 0) {
        return;
    }
    g_unk009084bc = cam;
    if (cam != 0) {
        g_unk009084e0 = flag;
        g_unk009084c0 = player->pos;
    } else {
        g_unk009084e0 = 0;
    }
}

extern "C" void *ViewCamGetMode() {
    return g_unk009084bc;
}

i32 GetUnk009084e0() {
    return g_unk009084e0;
}

extern "C" nuvec_s *ViewCamGetTgt() {
    return &g_unk009084c0;
}

void Unk004166a0(void) {
}

#include <stdlib.h>

struct Unk4166b0Player {
    char pad0[0x1fc];
    u8 f1fc;
};
struct nuvec_s;

#include "lb1/nu2api/numath/numtx_api.h"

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
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/gamelib/sock_unk.h"

struct WORLDINFO_s;
struct GAMEANIMSET_s;
extern "C" WORLDINFO_s *WORLD;
extern "C" i32 VehicleArea;

extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern "C" f32 NuVecMagVU0(nuvec_s *v);
void CentreTwoPlayerCamera(nuvec_s *out, nuvec_s *a, nuvec_s *b, i32 camera);
i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *pos, f32 *radius, f32 *a, i32 b, i32 c, i32 d);
i32 FUN_005e6620(u8 *object, nuvec_s *position);
nuvec_s *FUN_0059a740(u8 *object);
extern "C" i32 Grapple_LookAtPos(u8 *object, nuvec_s *out);
i32 FUN_005a5940(u8 *object, nuvec_s *out);

struct Detonator_415e20 { // size 0x60
    u8 pad00[0xc];
    nuvec_s position; // 0x0c
    u8 pad18[0x34 - 0x18];
    f32 timer; // 0x34
    u8 pad38[0x60 - 0x38];
};

Detonator_415e20 *FUN_005bc850(i32 *count);

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
extern CHARCONTEXTINFO *CInfo;
extern i32 HIGHGAMEOBJECT;
extern "C" Unk4166b0Player *Player[2];
extern GameObject_s *Obj;
extern "C" i32 StartupGameFlag1;
extern i32 g_unk009b5598;
extern i16 g_unk00908770;
extern i16 g_unk00908774;
extern i16 g_unk00908850;

extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

i32 Unk_InlineUser_00415ce0(i32 a, i32 b) {
    return NuAngSubInline(a, b);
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

// Where the camera looks for one player: between the player and whatever they use.
static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_00415dc0(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/unk_00416600.cpp, with LIJ1's offsets and states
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
        nuvec_s d1;
        nuvec_s d2;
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
                if (Grapple_LookAtPos(obj, &look) != 0) {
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

extern "C" Unk4166b0Player *Player[2];

extern i32 LookAtBoth;

extern i32 g_unk00995600;

// from lb1 legogame/unk_00416600.cpp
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

extern i32 g_unk00ab0938;

struct Unk4199a0Def {
    u8 pad0[4];
    u8 flags4; // 0x04
};

struct Unk4199a0Ent {
    u8 pad0[8];
    u8 count; // 0x08
    u8 pad9[0x24 - 9];
    u8 *items; // 0x24, stride 0x28, handle at +4
};

struct Unk4199a0Link {
    u8 pad0[0x34];
    Unk4199a0Ent *ent; // 0x34
    u8 pad38[0xac - 0x38];
    i16 plat; // 0xac
};

struct Unk4199a0Surf {
    u8 pad0[0x14];
    u8 flags14; // 0x14
};

struct Unk4199a0Flags {
    u32 low : 21;
    u32 grounded : 1;
    u32 settled : 1;
};

struct Unk4199a0Obj {
    u8 gap0[0x54 - 0x0];
    Unk4199a0Def *def;
    u8 gap58[0x5c - 0x58];
    f32 x, y, z;
    u8 gap68[0xa8 - 0x68];
    f32 fa8;
    u8 padac[0x1dc - 0xac];
    f32 f1dc;
    f32 f1e0;
    u8 gap1e4[0x1fc - 0x1e4];
    u8 f1fc;
    u8 gap1fd[0x257 - 0x1fd];
    u8 f257;
    u8 gap258[0x9a8 - 0x258];
    Unk4199a0Link *link;
    u8 pad9ac[0x9c5 - 0x9ac];
    u8 f9c5;
    u8 pad9c6[0x112c - 0x9c6];
    Unk4199a0Surf *surf;
    u8 pad1130[0x1140 - 0x1130];
    i32 f1140;
    u8 pad1144[0x11a0 - 0x1144];
    f32 f11a0;
    u8 pad11a4[0x11c8 - 0x11a4];
    f32 f11c8;
    u8 pad11cc[0x128c - 0x11cc];
    u8 f128c;
    u8 pad128d[0x1364 - 0x128d];
    f32 f1364;
    f32 f1368;
    u8 pad136c[0x1374 - 0x136c];
    Unk4199a0Flags fl;
    u8 pad1378[0x1488 - 0x1378];
    f32 f1488;
};

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
i32 GetMenuID();
extern i32 (*g_unk00ab3998)(void *obj);

struct Unk4198e0Vec {
    f32 x, y, z;
};

extern "C" i32 NewRayCastScaleYMask(Unk4198e0Vec *, Unk4198e0Vec *, f32, f32, i32, u32);
extern "C" i32 TerrainPlatId(void);
extern "C" i32 FindPlatInst(i32 instance);
i32 NuSpecialGetInstanceix(struct nuhspecial_s *handle);
struct Unk608fc0Obj;
struct Unk609660Obj *FUN_00608fc0(WORLDINFO_s *world, Unk608fc0Obj *object, f32 range);

struct Unk4199a0Piece {
    u8 pad0[0x34];
    i32 plat; // 0x34
};

i32 Obj_CheckSurfaceHeight(struct Obj005f8fb0 *obj);

struct Unk4199a0Level {
    u8 pad0[0x64];
    u32 flags64; // 0x64
};

struct Unk4199a0World {
    u8 pad0[0x12c];
    Unk4199a0Level *level; // 0x12c
};

extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct GAMECAMERA_s {
    union {
        SOCKPOSITION sock_position;

        struct {
            u8 pad0_24[0x24];
            NUVEC desired_position_24;
        };
    };

    NUMTX mtx;
    NUMTX target_mtx;
    NUMTX render_mtx;

    union {
        struct {
            NUVEC shaken_right;
            NUVEC shaken_up;
        };

        struct {
            u8 padf8_100[0x8];
            NUVEC shaken_up_100;
        };
    };

    NUVEC dir;
    NUVEC position;
    NUVEC target;
    NUVEC blend_start_position;
    NUVEC desired_position;
    NUVEC blend_end_position;
    NUVEC blend_destination_position;
    NUVEC blend_start_target;
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;
    NUVEC blend_destination_target;
    NUVEC shake_offset;
    NUVEC shake_direction;
    NUVEC shake_target;
    i32 seek_override;
    f32 blend_time;
    f32 blend_duration;
    f32 blend_curve;
    f32 judder_time;
    f32 judder_duration;
    f32 shake_amplitude;
    f32 shake_intensity;
    f32 shake_decay;
    f32 shake_freq;
    f32 position_seek;
    f32 angle_seek;
    f32 pullback_target;
    f32 pullback;
    f32 lateral_target;
    f32 lateral;
    i32 pitch;

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll;
    u16 blend_start_pitch_204;
    u8 pad206[0x214 - 0x206];
    f32 adjusted_pitch_offset_214;
    f32 adjusted_yaw_offset_218;
    u16 blend_start_pitch;
    u16 desired_pitch;
    u16 blend_start_yaw;
    u16 desired_yaw;
    u16 blend_start_roll;
    u16 desired_roll;
    u8 judder_reverse;
    u8 judder_axis;
    u8 reset_blend;
    u8 blend_mode;
    i8 mode;
    i8 previous_mode;
    i8 previous_camera_mode;
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];
    f32 look_pitch_target;
    f32 look_yaw_target;
    f32 look_pitch;
    f32 look_yaw;
    f32 adjusted_pitch_offset;
    f32 adjusted_yaw_offset;
} GAMECAMERA;

// from lb1 legogame/unk_00418d80.cpp
void FUN_00416770(void) {
    if (VehicleArea != 0) {
        return;
    }
    for (i32 i = 0; i < 2; i++) {
        Unk4199a0Obj *p = (Unk4199a0Obj *)Player[i];
        if (p == 0 || (p->f1fc & 0x80) == 0) {
            continue;
        }
        if (FadeSys.fade != 0.0f || p->f257 != 0 || p->f9c5 == 0x2b || p->f11c8 > 0.0f || GetMenuID() != -1 || p->f9c5 == 0xf ||
            p->f1140 != 0 || (p->f128c & 0x10) == 0 || ((p->def->flags4 & 0x40) != 0 && p->f11a0 > 0.0f)) {
            p->fl.grounded = 0;
            p->fl.settled = 0;
            p->f1364 = 0.0f;
            p->f1368 = 0.0f;
        } else {
            i32 prev = p->fl.grounded;
            if (g_unk00ab3998 != 0 && g_unk00ab3998(p) != 0) {
                p->fl.grounded = 0;
            } else if ((GameTimer.update_count & 1) == i) {
                Unk4198e0Vec a;
                Unk4198e0Vec e;
                Unk4198e0Vec c;
                a.x = a.y = 0.0f;
                a.z = qrand() * (f64)(1.0f / 65535.0f) * p->f1dc;
                NuVecRotateX((nuvec_s *)&a, (nuvec_s *)&a, (i32)(qrand() * (f64)(1.0f / 65535.0f) * -16384.0));
                a.y = p->f1e0 / p->f1dc * a.y;
                NuVecRotateY((nuvec_s *)&a, (nuvec_s *)&a, qrand());
                a.x = p->x + a.x;
                a.y = p->f1488 * p->fa8 + p->y + p->f1e0 + a.y;
                a.z = p->z + a.z;
                NuVecSub((nuvec_s *)&c, (nuvec_s *)&a, (nuvec_s *)&GameCam->position);
                NuVecSub((nuvec_s *)&e, (nuvec_s *)&GameCam->position, (nuvec_s *)&a);
                p->fl.grounded = 0;
                i32 plat = -1;
                if (p->f9c5 == 0x59 || p->f9c5 == 0x28 || p->f9c5 == 0x27) {
                    if (NewRayCastScaleYMask(&a, &e, 0.0f, 1.0f, 0, 0)) {
                        plat = TerrainPlatId();
                        if (p->f9c5 == 0x59) {
                            Unk4199a0Link *l = p->link;
                            if (l != 0 && l->ent != 0) {
                                for (i32 k = 0; k < l->ent->count; k++) {
                                    if (plat ==
                                        FindPlatInst(NuSpecialGetInstanceix((struct nuhspecial_s *)(l->ent->items + k * 0x28 + 4)))) {
                                        p->fl.grounded = 0;
                                        break;
                                    }
                                }
                            }
                        } else if (p->f9c5 == 0x28) {
                            if (p->link != 0 && plat == p->link->plat) {
                                p->fl.grounded = 0;
                            } else {
                                plat = -1;
                            }
                        } else if (p->f9c5 == 0x27) {
                            Unk4199a0Link *o = (Unk4199a0Link *)FUN_00608fc0((WORLDINFO_s *)WORLD, (Unk608fc0Obj *)p, 2.0f);
                            if (o != 0 && plat == ((Unk4199a0Piece *)o)->plat) {
                                p->fl.grounded = 0;
                            } else {
                                plat = -1;
                            }
                        }
                    }
                }
                if (plat == -1) {
                    p->fl.grounded = NewRayCastScaleYMask((Unk4198e0Vec *)&GameCam->position, &c, 0.0f, 1.0f, 0, 0);
                }
            }
            if ((i32)p->fl.grounded == prev) {
                if (p->f1364 < 0.3f) {
                    p->f1364 += FRAMETIME;
                    if (p->f1364 >= 0.3f) {
                        p->f1364 = 0.3f;
                        p->fl.settled = p->fl.grounded;
                    }
                }
            } else {
                p->f1364 = 0.0f;
            }
        }
        p->f1368 = SeekLinearF(p->f1368, p->fl.settled ? 1.0f : 0.0f, (f32)(FRAMETIME * 3.0));
    }
}

// from lb1 batman/unk_00418d80.cpp
static void Unk_0041cfe0(void) {
}

extern f32 g_unk0097834c;

struct LEVELDATA_s {
    char dir[0x40];  // 0x00
    char name[0x20]; // 0x40
    i16 name_id;     // 0x60
    i16 index;       // 0x62
    u32 flags;       // 0x64

    union {
        void (*fns[10])(void); // 0x68; per-level callbacks set by Levels_FixUp

        struct {
            u8 pad68[0x84 - 0x68];
            void (*draw_panel)(struct WORLDINFO_s *); // 0x84
        };
    }; // 0x68

    f32 farclip_hack;          // 0x90
    f32 nearclip;              // 0x94
    i16 farclip;               // 0x98
    u8 backr_top;              // 0x9a
    u8 backr_bottom;           // 0x9b
    u8 backg_top;              // 0x9c
    u8 backg_bottom;           // 0x9d
    u8 backb_top;              // 0x9e
    u8 backb_bottom;           // 0x9f
    i16 sfx_ambient;           // 0xa0
    u16 max_ter_platforms;     // 0xa2
    u16 max_ter_groups;        // 0xa4
    i16 music_other_index;     // 0xa6
    u8 mipmapmode;             // 0xa8
    u8 blobshadow_alpha;       // 0xa9
    i8 episode_index;          // 0xaa
    i8 area_index;             // 0xab
    f32 cam_tilt;              // 0xac
    f32 hover_height;          // 0xb0
    u8 waterripple_startcol_r; // 0xb4
    u8 waterripple_startcol_g; // 0xb5
    u8 waterripple_startcol_b; // 0xb6
    u8 waterripple_startcol_a; // 0xb7
    u8 waterripple_endcol_r;   // 0xb8
    u8 waterripple_endcol_g;   // 0xb9
    u8 waterripple_endcol_b;   // 0xba
    u8 waterripple_endcol_a;   // 0xbb
    f32 waterripple_life;      // 0xbc
    f32 cam_pullback_dist;     // 0xc0
    f32 cam_lateral_dist;      // 0xc4
    f32 cam_look_rot_mul_x;    // 0xc8
    f32 cam_look_rot_mul_y;    // 0xcc
    f32 reflect_y;             // 0xd0
    i32 shadowtype;            // 0xd4
    i8 area_level_index;       // 0xd8
    u8 blob_shadow_fade_near;  // 0xd9
    u8 blob_shadow_fade_far;   // 0xda
    u8 campos_seek;            // 0xdb
    u8 camang_seek;            // 0xdc
    u8 reflect_range;          // 0xdd
    u8 raycaststep;            // 0xde
    u8 plat_scan_dist;         // 0xdf
    u8 pade0[0x110 - 0xe0];
    f32 conveyor_x_speed;            // 0x110
    f32 conveyor_z_speed;            // 0x114
    f32 char_clip_dist;              // 0x118
    i16 max_gameantinodes;           // 0x11c
    u16 max_gizmoblowups;            // 0x11e
    u16 max_gizmoblowuptypes;        // 0x120
    i16 max_pickups;                 // 0x122
    i16 max_obstacle_objects;        // 0x124
    i16 max_buildit_objects;         // 0x126
    i16 max_force_objects;           // 0x128
    i16 max_bombgen_objects;         // 0x12a
    u8 max_tightropes;               // 0x12c
    u8 max_timers;                   // 0x12d
    u8 max_signals;                  // 0x12e
    u8 max_levers;                   // 0x12f
    u8 max_technos;                  // 0x130
    u8 max_zipups;                   // 0x131
    u8 max_grapples;                 // 0x132
    u8 max_obstacles;                // 0x133
    u8 max_buildits;                 // 0x134
    u8 max_shards;                   // 0x135
    u8 max_spinners;                 // 0x136
    u8 max_minicuts;                 // 0x137
    u8 max_minicutParts;             // 0x138
    u8 max_gizspecials;              // 0x139
    u8 max_attractos;                // 0x13a
    u8 max_climb_objects;            // 0x13b
    u8 max_ledges;                   // 0x13c
    u8 max_securitydoors;            // 0x13d
    u8 max_tubes;                    // 0x13e
    u8 max_gizpanels;                // 0x13f
    u8 max_force;                    // 0x140
    u8 max_pushblocks;               // 0x141
    u8 max_pushblock_endpos;         // 0x142
    u8 max_doors;                    // 0x143
    u8 max_teleports;                // 0x144
    u8 max_gizrandoms;               // 0x145
    u8 max_torpmachines;             // 0x146
    u8 max_spinneranim_objs;         // 0x147
    u8 max_turrets;                  // 0x148
    u8 max_bombgens;                 // 0x149
    u8 max_plugs;                    // 0x14a
    u8 max_railcreatures;            // 0x14b
    i16 max_flock_creatures;         // 0x14c
    u8 max_flocks;                   // 0x14e
    u8 max_flock_antinodes;          // 0x14f
    i16 max_dynamic_flock_creatures; // 0x150
    u8 max_dynamic_flocks;           // 0x152
    u8 max_dynamic_flock_antinodes;  // 0x153
    u8 max_whippers;                 // 0x154
    u8 maxdig_objects;               // 0x155
    u8 maxdig;                       // 0x156
    u8 max_puzzles;                  // 0x157
    f32 wind_speed;                  // 0x158
    f32 wind_size;                   // 0x15c
    i32 music_tracks[3][2];          // 0x160
    f32 slide_speed;                 // 0x178
    f32 lateral_slide_speed;         // 0x17c
};
struct AREADATA_s;
struct LEVELPROGRESS_s;
struct GAMEANIMSYS_s;
struct HUBMINIKITPIECE_s;

struct MINIKIT {
    nugscn_s *gscn;            // 0x00
    HUBMINIKITPIECE_s *pieces; // 0x04
    u8 piece_count;            // 0x08
    i8 field_0x9;              // 0x09
    i16 id;                    // 0x0a
    nuhspecial_s shadow;       // 0x0c
};
struct CHARSCENE_s;
struct SOCKSYS_s;
struct APIOBJECTSYS_s;
struct cutsys_s;
struct RTL_SET;
struct LEVEL_OBJECT_RUNTIME_s;
struct nugspline_s;
struct LEVELSPLINES_s;
struct GIZMOSYS_s;
struct GIZFLOW;
struct CHARPLATFORMSYS_s;
struct HubMiniKit;
struct AISYS_s;
struct ai_control_system_s;
struct AITRIGGERSETSYS_s;
struct climb_system_s;
struct TELEPORT_s;
struct ZIPUP_s;
struct TUBE_s;
struct DOOR_s;
struct GIZOBSTACLESYS_s;
struct GIZBUILDITSYS_s;
struct GIZFORCESYS_s;
struct GIZDIGSYS_s;
struct EQUIVALENTOBJECTGROUP_s;
struct GIZTURRETSYS_s;
struct PUSHBLOCK_s;
struct SpecialSfxEntry;
struct SpecialSfxEvent;
struct SPINNER_s;
struct GRABBERSYS_s;
struct RIPPLEEFFECT_s;
struct sGizFlockSys;
struct EDSPLINE_s;

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 padf;          // 0x0f
};
struct FADER_s;
struct PORTALDOOR_s;
struct level_sfx_pulse_prefix_s;
struct MiniKitSys;
struct TIGHTROPE_s;
struct SIGNAL_s;
struct LEVER_s;
struct GIZPANELSYS_s;
struct TECHNO_s;
struct GRAPPLE_s;
struct SHARD_s;
struct WHIPPER_s;
struct ATTRACTO_s;
struct LEDGE_s;
struct SECURITYDOORSYS_s;
struct Unk_WorldInfo5220;
struct GIZMOBLOWUPTYPE_s;
struct GIZMOBLOWUP_s;
struct MINICUT_s;
struct MINICUTPART_s;
struct GIZTIMER_s;
struct GIZTORPMACHINESYS_s;
struct GIZRANDOMSYS_s;
struct GIZSPECIALSYS_s;
struct GAMEANTINODESYS_s;
struct EDGIZSHADOW_s;
struct GIZBOMBGENSYS_s;
struct RAILSYS_s;
struct Unk636f10Aux;
struct Reslb1x00611170;
struct TRAFFICANIMSYS_s;
struct BDSYS_s;
struct PLUGSYS_s;
struct PUZZLESYS_s;
struct CutsceneEntry_s;
struct Unk5f3600Set;
struct SHOP_s;
struct LightningManager;
struct GAMESAVE_s;

struct WORLDINFO_s {
    char dir[0x80];         // 0x00
    char config_file[0x80]; // 0x80
    u8 pad100[0x104 - 0x100];
    variptr_u buffer_start; // 0x104
    variptr_u buffer_ptr;   // 0x108
    variptr_u buffer_end;   // 0x10c
    i32 config_count;       // 0x110
    i32 f114;               // 0x114
    i32 loaded;             // 0x118

    union {
        u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
        i32 reset_flags_all;
    }; // 0x120

    i32 level_idx;                          // 0x120
    i32 area_index;                         // 0x124
    i32 episode_index;                      // 0x128
    struct LEVELDATA_s *current_level;      // 0x130
    struct AREADATA_s *area;                // 0x134
    struct LEVELPROGRESS_s *level_progress; // 0x138
    struct APIDEBRISSYS_s *debris_sys;      // 0x13c
    void *part_debris_sys;                  // 0x140
    nugscn_s *current_gscn;                 // 0x144
    nugscn_s *scn148;                       // 0x148
    nugscn_s *scn14c;                       // 0x14c
    nuvec_s level_min;                      // 0x150
    nuvec_s level_max;                      // 0x15c
    u8 scene_progress[0x2800];              // 0x168
    void *terrain;                          // 0x2968
    struct GAMEANIMSYS_s *game_anim_sys;    // 0x296c
    u32 terrain_buffer_used;                // 0x2970
    u32 u2974;                              // 0x2974
    i32 i2978;                              // 0x2978
    void *icons_scene;                      // 0x297c
    MINIKIT minikit;                        // 0x2980
    struct CHARSCENE_s *character_scenes;   // 0x2998
    struct MINIKIT **minikits;              // 0x299c
    struct SOCKSYS_s *sock_sys;             // 0x29a0
    struct APIOBJECTSYS_s *api_object_sys;  // 0x29a4
    u8 room_visibility_flag;                // 0x29a8
    u8 rooms_visible[0x100];                // 0x29a9
    u8 *rooms_visible_ptr;                  // 0x2aa9
    i32 page_pp;                            // 0x2aad
    i32 page_part;                          // 0x2ab1
    i32 page_anim;                          // 0x2ab5
    i32 page_grass;                         // 0x2ab9
    void *burnset;                          // 0x2abd
    struct cutsys_s *cutscene_sys;          // 0x2ac1
    struct RTL_SET *rtl_set;                // 0x2ac5
    i32 rtl_direction_id;                   // 0x2ac9
    nuvec_s *rtl_direction;                 // 0x2acd
    LEVEL_OBJECT_RUNTIME_s *lev_objs;       // 0x2ad1

    union {                                  // 0x2b08
        struct nugspline_s **camera_splines; // LEVELSPLINECOUNT
        struct LEVELSPLINES_s *level_splines;
    }; // 0x2ad5

    GIZMOSYS_s *gizmo_sys;    // 0x2ad9
    struct GIZFLOW *giz_flow; // 0x2add
    u8 pad2ae1[0x2aec - 0x2ae1];
    u16 sfx_bits[100]; // 0x2aec
    u8 pad2bb4[0x2bb8 - 0x2bb4];
    struct CHARPLATFORMSYS_s *char_platform_sys;         // 0x2bb8
    struct HubMiniKit *hub_minikits;                     // 0x2bbc
    i32 i2bc0;                                           // 0x2bc0
    AISYS_s *aisys;                                      // 0x2bc4
    i32 processor_count;                                 // 0x2bc8
    u8 processors[0x4780 - 0x2c00];                      // 0x2bcc
    struct ai_control_system_s *ai_path_cnx_control_sys; // 0x474c
    void *ai_path_cnx_helper_sys;                        // 0x4750
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys;        // 0x4754
    struct climb_system_s *climb_sys;                    // 0x4758
    struct TELEPORT_s *teleports;                        // 0x475c
    i32 teleport_count;                                  // 0x4760
    struct ZIPUP_s *zipups;                              // 0x4764
    i32 zipup_count;                                     // 0x4768
    struct TUBE_s *tubes;                                // 0x476c
    i32 tube_count;                                      // 0x4770
    struct DOOR_s *doors;                                // 0x4774
    i32 door_count;                                      // 0x4778
    struct DOOR_s *start_door;                           // 0x477c
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;           // 0x4780
    struct GIZBUILDITSYS_s *giz_buildit_sys;             // 0x4784
    struct GIZFORCESYS_s *giz_force_sys;                 // 0x4788
    struct GIZDIGSYS_s *giz_dig_sys;                     // 0x478c
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups;   // 0x4790
    i32 equivalent_group_count;                          // 0x4794
    struct GIZTURRETSYS_s *giz_turret_sys;               // 0x4798
    struct PUSHBLOCK_s *pushblocks;                      // 0x479c
    i32 pushblock_count;                                 // 0x47a0
    nuvec_s *pushblock_positions;                        // 0x47a4
    i32 pushblock_position_count;                        // 0x47a8
    i32 special_sfx_count;                               // 0x47ac
    struct SpecialSfxEntry *special_sfx;                 // 0x47b0
    i32 special_sfx_event_count;                         // 0x47b4
    struct SpecialSfxEvent *special_sfx_events;          // 0x47b8
    u8 pad47bc[0x47c0 - 0x47bc];
    struct SPINNER_s *spinners;       // 0x47c0
    i32 spinner_count;                // 0x47c4
    void *spinner_pool;               // 0x47c8
    struct GRABBERSYS_s *grabber_sys; // 0x47cc
    u8 pad47d0[0x47d4 - 0x47d0];
    struct RIPPLEEFFECT_s *ripple_effects; // 0x47d4
    i32 ripple_effect_count;               // 0x47d8

    union { // 0x4810
        i32 ripple_effect_indices[2];

        struct {
            i32 water_ripple_effect;
            i32 sabre_ripple_effect;
        };
    }; // 0x47dc
    struct sGizFlockSys *gizflock_sys; // 0x47e4
    struct EDSPLINE_s *splines;        // 0x47e8
    i32 spline_count;                  // 0x47ec
    LEVELSFXENTRY_s level_sfx[64];     // 0x47f0
    i32 level_sfx_count;               // 0x4bf0
    u8 pad4bf4[0x5138 - 0x4bf4];
    struct FADER_s *faders; // 0x5138
    i32 fader_count;        // 0x513c
    u8 pad5140[0x514c - 0x5140];
    struct PORTALDOOR_s *portal_doors;           // 0x514c
    i32 portal_door_count;                       // 0x5150
    struct level_sfx_pulse_prefix_s *pulses_sys; // 0x5154
    struct MiniKitSys *minikit_piece_sys;        // 0x5158
    struct TIGHTROPE_s *tightropes;              // 0x515c
    i32 tightrope_count;                         // 0x5160
    struct SIGNAL_s *signals;                    // 0x5164
    i32 signal_count;                            // 0x5168
    struct LEVER_s *levers;                      // 0x516c
    i32 lever_count;                             // 0x5170
    struct GIZPANELSYS_s *gizpanel_sys;          // 0x5174
    u8 pad5178[0x517c - 0x5178];
    struct TECHNO_s *technos;                     // 0x517c
    i32 techno_count;                             // 0x5180
    struct GRAPPLE_s *grapples;                   // 0x5184
    i32 grapple_count;                            // 0x5188
    struct SHARD_s *shards;                       // 0x518c
    i32 shard_count;                              // 0x5190
    struct WHIPPER_s *whippers;                   // 0x5194
    i32 whipper_count;                            // 0x5198
    struct ATTRACTO_s *attractos;                 // 0x519c
    i32 attracto_count;                           // 0x51a0
    struct LEDGE_s *ledges;                       // 0x51a4
    i32 ledge_count;                              // 0x51a8
    struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x51ac
    Unk_WorldInfo5220 *p51b0;                     // 0x51b0
    i32 gizmo_blowup_type_count;                  // 0x51b4
    i32 gizmo_blowup_count;                       // 0x51b8
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x51bc
    GIZMOBLOWUP_s *gizmo_blowups;                 // 0x51c0
    i32 blowup_targets;                           // 0x51c4
    struct GIZMOBLOWUP_s **blowup_target_list;    // 0x51c8
    u8 pad51cc[0x51e0 - 0x51cc];
    struct numtx_s *gizmo_blowup_mtx_buffer;           // 0x51e0
    struct GIZMOBLOWUPTYPE_s *predefined_blowup_types; // 0x51e4
    i32 gizmo_blowup_extra_types;                      // 0x51e8
    f32 f51ec;                                         // 0x51ec
    struct MINICUT_s *minicuts;                        // 0x51f0
    struct MINICUTPART_s *minicut_parts;               // 0x51f4
    i32 minicut_count;                                 // 0x51f8
    struct GIZTIMER_s *giz_timers;                     // 0x51fc
    i32 giz_timer_count;                               // 0x5200
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys;  // 0x5204
    struct GIZRANDOMSYS_s *giz_randoms;                // 0x5208
    struct GIZSPECIALSYS_s *giz_special_sys;           // 0x520c
    struct GAMEANTINODESYS_s *game_antinode_sys;       // 0x5210
    struct EDGIZSHADOW_s *shadow_editor;               // 0x5214
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;           // 0x5218
    struct RAILSYS_s *rail_sys;                        // 0x521c
    struct Unk636f10Aux *bug_pit_sys;                  // 0x5220
    struct Reslb1x00611170 *customiser_resources[11];  // 0x5224
    u8 pad5250[0x5274 - 0x5250];
    nugscn_s *customiser_scene;               // 0x5274
    struct TRAFFICANIMSYS_s *trafficanim_sys; // 0x5278
    struct BDSYS_s *bd_sys;                   // 0x527c
    struct PLUGSYS_s *plug_sys;               // 0x5280
    struct PUZZLESYS_s *puzzle_sys;           // 0x5284
    i32 belt_active;                          // 0x5288
    u32 ripple_mtls;                          // 0x528c
    u8 pad5290[0x5304 - 0x5290];
    nuvec_s light_ambient;                       // 0x5304
    f32 light_scale;                             // 0x5310
    struct TERRSURFACE_s *surface_types;         // 0x5314
    struct TERRSURFACE_s *layer_types;           // 0x5318
    struct CutsceneEntry_s *cutscene_characters; // 0x531c
    i32 cutscene_character_count;                // 0x5320
    struct Unk5f3600Set *f5324;                  // 0x5324
    struct vufnt_s *font;                        // 0x5328
    struct SHOP_s *shop;                         // 0x532c
    struct LightningManager *lightning;          // 0x5330
    i32 fogless_special_count;                   // 0x5334
    nuhspecial_s *fogless_specials;              // 0x5338
    nuhspecial_s *u533c;                         // 0x533c
    struct GAMESAVE_s *saved_game;               // 0x5340
};

extern i32 MiniCutCam;
extern "C" f32 MainRenderTime;

struct Unk41a080Camera {
    numtx_s mtx; // 0x00
    f32 fov;     // 0x40
};
struct nucamera_s;
extern "C" nucamera_s *pNuCam;
void NuCameraSet(i32 a);
void GameCam_ResetLookRot(GAMECAMERA_s *cam);
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern "C" u8 CutSceneCameraCTRL;
extern i32 CUTCAMONLY;
extern numtx_s g_unk00ad83e0;
extern u8 g_unk00ad84a4;
extern f32 g_unk00ad84ac;
extern "C" f32 NuCameraFocalLenToFOV(f32 focal_length);

struct OPTIONSSAVE_s {
    u8 pad0[0x3 - 0x0];
    u8 sfx_volume;         // 0x03
    u8 music_volume;       // 0x04
    u8 master_volume;      // 0x05
    u8 music_enabled;      // 0x06
    u8 field_7[0xb - 0x7]; // 0x07
    u8 widescreen;         // 0x0b
    u8 brightness;         // 0x0c
};

struct SC_LEVELSAVE {
    char minikit_names[10][8]; // 0x00
    u8 minikit_count;          // 0x50
    u8 pad51[0x54 - 0x51];
};

struct EPISODESAVE_s {
    f32 superstory_time_limit;   // 0x00
    i32 superstory_score_target; // 0x04

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u8 superstory_complete; // 0x8
            u8 reserved_0x9[3];     // 0x9
        };
    }; // 0x08
};

struct CUSTOMISERSLOT_s {
    u8 pad0[0x14 - 0x0];
    char name[0x20]; // 0x14
    u8 pad34[0x38 - 0x34];
    u8 use_saved_name; // 0x38
    u8 b39;            // 0x39
    u8 b3a;            // 0x3a
    u8 b3b;            // 0x3b
};

struct MISSIONSAVE_s {
    f32 best_times[20]; // 0x00
    u8 completed[20];   // 0x50
};

struct GAMESAVE_s {
    u8 pad0[0x4];
    OPTIONSSAVE_s options; // 0x04
};

extern GAMESAVE_s *Game_;
extern numtx_s CutCamMtx;
extern i32 g_unk00ace8c8;
extern LEVELDATA_s *NewLData;

struct Unk41a080ViewCam {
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

i32 Unk_00494c70(void);

struct LEVELSPLINES_s {
    struct nugspline_s *start;           // 0x00
    struct nugspline_s *start_cam;       // 0x04
    struct nugspline_s *point_cam;       // 0x08
    struct nugspline_s *finish_line;     // 0x0c
    struct nugspline_s *cam_start;       // 0x10
    struct nugspline_s *split;           // 0x14
    struct nugspline_s *map_cam;         // 0x18
    struct nugspline_s *map_look;        // 0x1c
    struct nugspline_s *e_entrances[6];  // 0x20
    struct nugspline_s *jabba_entrance1; // 0x38
    struct nugspline_s *custom_cam;      // 0x3c
    struct nugspline_s *turn_around_1;   // 0x40
    struct nugspline_s *turn_around_2;   // 0x44
    struct nugspline_s *custard;         // 0x48
    struct nugspline_s *bonus_zones[5];  // 0x4c
    struct nugspline_s *mission_cam;     // 0x60
};

extern "C" nugspline_s *ObstacleCamSpl;
extern "C" f32 ObstacleCamTime;
extern "C" f32 ObstacleCamEnd;
extern "C" i32 ObstacleCamHoldUntilPlayersMove;
extern i32 g_unk00ace83c;
extern "C" f32 ObstacleCamStart;
extern "C" f32 ObstacleCamBlendInTime;
extern "C" f32 CutBorderScale;
extern "C" u32 GAMEPAD_START;
extern "C" u32 GAMEPAD_JUMP;
extern "C" u32 GAMEPAD_ACTION;
extern "C" u32 GAMEPAD_SPECIAL;
extern "C" u32 GAMEPAD_TAG;
extern u32 GAMEPAD_TOGGLELEFT;
extern u32 g_unk0093313c;
extern "C" f32 ObstacleCamBlendOutTime;
void GameCam_Reset(GAMECAMERA_s *cam);
extern "C" i32 Door_UseCutCam;
extern "C" i32 Door_CutLookAtPlayers;
extern "C" f32 Door_CutCamWait;
extern "C" LEVELDATA_s *TITLES_LDATA;
extern "C" f32 Door_CutCamBlendTime;
extern i32 GAMEDEMO;
extern PLAYERSTARTENTRY_s PlayerStart[8];
extern i32 g_unk00acd540;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

typedef struct TECHNOTYPE {
    char *name; // 0x00
    i32 i04;
    i32 i08;
    i32 i0c;
    i16 animation;    // 0x10
    u16 flags;        // 0x12
    u8 b14;           // 0x14
    char b15;         // 0x15, pickup platform type, -1 for none
    i16 pulse_object; // 0x16, level object drawn over slot 3, -1 for none
    i16 s18;
    i16 rest_angle; // 0x1a

    struct {
        i16 id;        // 0x00, level object, -1 for none
        i8 turn_axis;  // 0x02, 1-3 = x, y, z, 0 = does not turn
        u8 turn_scale; // 0x03
        u16 angle;     // 0x04
        u16 pad6;
        nuvec_s offset; // 0x08
    } slots[6];         // 0x1c

    i32 i94;
    i32 i98;
    i16 s9c;
    i16 sfx; // 0x9e
} TECHNOTYPE;
struct GIZMO_s;

struct TECHNO_s {
    u8 pad0[0x40 - 0x0];
    char name[0x10];           // 0x40
    nuvec_s position;          // 0x50
    nuvec_s ground_position;   // 0x5c
    f32 f68;                   // 0x68
    f32 f6c;                   // 0x6c
    struct GameObject_s *user; // 0x70
    f32 f74;                   // 0x74
    TECHNOTYPE *type;          // 0x78
    i16 s7c;                   // 0x7c
    u16 s7e;                   // 0x7e
    u16 s80;                   // 0x80
    u8 b82;                    // 0x82
    u8 target_mode;            // 0x83

    union {
        i32 i84; // 0x84
        u8 b84;
    }; // 0x84

    u16 s88;  // 0x88
    u8 pad8a; // 0x8a

    union {
        u8 flags8b; // 0x8b

        struct {
            u8 active : 1;   // bit 0
            u8 visible : 1;  // bit 1
            u8 b2 : 1;       // bit 2
            u8 complete : 1; // bit 3
            u8 done : 1;     // bit 4
            u8 b5 : 1;       // bit 5
        };
    }; // 0x8b

    char name8c[0x10]; // 0x8c
    char name9c[0x1c]; // 0x9c

    union {
        struct GameObject_s *pb8;     // 0xb8, target_mode 1
        struct nuhspecial_s *special; // 0xb8, target_mode 2
        struct GIZMO_s *gizmo;        // 0xb8, target_mode 3
        void *target;
    }; // 0xb8

    f32 fbc;  // 0xbc
    f32 fc0;  // 0xc0
    f32 fc4;  // 0xc4
    i16 inst; // 0xc8
};

i32 RotDiff(u16 current, u16 target);
extern i32 complexsockposition_forcesock;
extern i32 movegamecamera_forcesock;

struct SOCKSEGMENT_s {
    NUVEC min;               // 0x00
    NUVEC max;               // 0x0c
    NUVEC planes[6];         // 0x18
    NUVEC midpoint;          // 0x60
    NUVEC next_midpoint;     // 0x6c
    f32 length;              // 0x78
    f32 distance_from_start; // 0x7c
};
typedef struct SOCKSEGMENT_s SOCKSEGMENT;
struct SockObject;

struct SOCK_s {
    struct nugspline_s *cam;     // 0x00
    struct nugspline_s *a;       // 0x04
    struct nugspline_s *b;       // 0x08
    struct nugspline_s *c;       // 0x0c
    struct nugspline_s *d;       // 0x10
    struct nugspline_s *mid;     // 0x14
    struct nugspline_s *left;    // 0x18
    struct nugspline_s *right;   // 0x1c
    struct nugspline_s *look;    // 0x20
    struct nugspline_s *lateral; // 0x24
    struct nugspline_s *trackin; // 0x28
    struct nugspline_s *limit;   // 0x2c
    u16 length;                  // 0x30
    u8 valid;                    // 0x32

    union {
        u8 looped;
        u8 looping; // 0x33
    }; // 0x33

    SOCKSEGMENT *segments;  // 0x34
    SOCKROT *cam_rotations; // 0x38
    SOCKROT *mid_rotations; // 0x3c
    NUVEC min;              // 0x40
    NUVEC max;              // 0x4c
    NUVEC center;           // 0x58
    f32 extent;             // 0x64
    u16 flags;              // 0x68
    u16 player_flags;       // 0x6a
    u8 pad6c;               // 0x6c
    u8 look_ahead_segments; // 0x6d
    u16 input_yaw;          // 0x6e
    u8 pad70[0x74 - 0x70];
    f32 mid_force_inner_radius;    // 0x74
    f32 mid_force_outer_radius;    // 0x78
    f32 look_scale;                // 0x7c
    f32 look_width;                // 0x80
    f32 look_height;               // 0x84
    f32 look_ratio_xz;             // 0x88
    f32 look_ratio_y;              // 0x8c
    f32 camera_position_seek;      // 0x90
    f32 camera_angle_seek;         // 0x94
    f32 loop_length;               // 0x98
    f32 camera_local_x_ratio;      // 0x9c
    f32 camera_vertical_ratio;     // 0xa0
    f32 camera_lateral_ratio;      // 0xa4
    NUVEC camera_arena_offset;     // 0xa8
    f32 camera_rail_offset;        // 0xb4
    NUVEC camera_arena_blend;      // 0xb8
    f32 camera_distance_to_target; // 0xc4
    f32 camera_pullback_ratio;     // 0xc8
    f32 single_player_pullback;    // 0xcc
    u8 padd0[0xd8 - 0xd0];
    f32 two_player_pullback;        // 0xd8
    f32 camera_height_above_ground; // 0xdc
    f32 camera_shake;               // 0xe0
    u32 overlap_exclusion_mask[1];  // 0xe4
    u8 pade8[0x110 - 0xe8];
    char name[0x10];            // 0x110
    f32 overlap_blend_ratio;    // 0x120
    struct SockObject *objects; // 0x124
    u16 object_count;           // 0x128

    struct {
        u8 value;
        i8 edge;
    }; // 0x12a

    struct {
        u8 value;
        i8 edge;
    } blend_entries[4]; // 0x12c

    i32 blend_count;              // 0x134
    f32 f138;                     // 0x138
    f32 f13c;                     // 0x13c
    f32 f140;                     // 0x140
    f32 f144;                     // 0x144
    f32 f148;                     // 0x148
    f32 f14c;                     // 0x14c
    f32 camera_tilt_angle_change; // 0x150
    f32 camera_tilt_angle_rate;   // 0x154
    f32 f158;                     // 0x158
    i32 f15c;                     // 0x15c
    f32 f160;                     // 0x160
    i32 f164;                     // 0x164
    i32 f168;                     // 0x168
    u8 pad16c[0x184 - 0x16c];
};
typedef struct SOCK_s SOCK;

struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
};
typedef struct SOCKSYS_s SOCKSYS;
i32 SockSysCamera(SOCKSYS *sock_sys, NUVEC *fallback_camera_position, i32 socket_changed, NUVEC *player_camera_positions,
                  NUVEC *player_positions, i32 player_count, SOCKPOSITION *camera_socket_position, NUVEC *camera_position,
                  NUVEC *camera_target, f32 *overlap_blend, f32 *position_seek, f32 *angle_seek, f32 *camera_shake, f32 *separation_scale);
i32 NuAtan2D(f32 dx, f32 dy);
f32 SeekValF(f32 current, f32 target, f32 rate);
extern "C" void Minicam_Update(void);
extern "C" NUVEC *ObstacleCamCutCamPtr;
extern NUVEC g_unk00acd2e4[2];
extern "C" NUVEC *ObstacleCamCutTgtPtr;

struct nugspline_s {
    i16 length;          // 0x00
    i16 pt_size;         // 0x02
    char *name;          // 0x04
    struct nuvec_s *pts; // 0x08
};

extern "C" u8 ObstacleCamAlwaysSnapAngles;
extern "C" u16 ObstacleCamRotZ;
void Hint_CancelCurrent(void);
extern "C" NUVEC Door_CutCamPos0;
extern "C" NUVEC Door_CutCamPos1;
void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);
extern i32 StartupGameFlag0;
extern f32 g_unk009084b8;
extern u32 g_unklb1x0095e754;
void FUN_005f2b70(NUVEC *position, NUVEC *target);
extern f32 *g_unk009c2718;
extern i32 g_unk00acc908[4];
extern "C" TIMER GamePlayTimer;
extern "C" void PointAlongSpline(struct nugspline_s *spline, f32 along, NUVEC *position, u16 *angle, u16 *pitch, i32 looping);
void FUN_lb1x0041a060(nuvec_s *pos, nuvec_s *target);
u16 SeekRot(u16 current, u16 target, f32 rate);
void CamPadSway_00596f10(GAMECAMERA_s *cam);
i32 Cheat_PowerUpActive(i32 index);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unklb1x00935f10[71];

enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

extern GameObject_s *player2;
void GameCam_UpdateShake(GAMECAMERA_s *camera, f32 ambient_amount);
void MakePlayPlanes(GAMECAMERA_s *camera);

#define PLAYERS ((GameObject_s **)Player)
extern "C" GAMESAVE_s Game;
extern GAMEPAD_s GamePad[];
extern "C" i32 newgamecam;
extern f32 g_unk009c43c8;
extern i32 SHOPACTIVE;
i32 FUN_004f5e10(nuvec_s *position, nuvec_s *target);
i32 Hub_GetSelectAreaCamPos(nuvec_s *position, nuvec_s *target);
extern LEVELDATA_s *g_unk009c38e4;
extern LEVELDATA_s *g_unk009c38e8;
extern LEVELDATA_s *g_unk009c3b74;
extern LEVELDATA_s *g_unk009c3b7c;
extern LEVELDATA_s *g_unk009c3878;
extern LEVELDATA_s *g_unk009c3adc;
struct CHEAT_s;
extern CHEAT_s g_unk00909c1c;
i32 FUN_0050b380(WORLDINFO_s *world);
i32 FUN_00597ba0(GameObject_s *object, SOCKSYS_s *system, i32 level_index);
struct List006326a0;
void FUN_004bbf50(List006326a0 *list, nuvec_s *target, nuvec_s *pos, GameObject_s **objects, i32 count);

// from lb1 batman/unk_00418d80.cpp
void MoveGameCamera(GAMECAMERA_s *cam) {
    NUVEC pos;
    NUVEC target;
    NUVEC v50;
    NUVEC v8c;
    NUVEC look;
    NUVEC d;
    NUVEC move;
    NUVEC along;
    NUVEC camera_positions[2];
    NUVEC player_positions[2];
    GameObject_s *objs[2];
    i32 lean[2];
    i32 tilt[2];
    i32 flagged[2];
    u16 heading[2];
    f32 separation;
    numtx_s sum;
    SOCKPOSITION old_sock;
    i32 i;
    i32 n;
    i32 old_mode;
    i32 pitch;
    i32 yaw;
    i32 roll;
    i32 angle;
    i32 has_roll;
    i32 alt_roll;
    f32 roll_seek;
    f32 used_roll_seek;
    f32 tmp;
    f32 blend;
    f32 shake;
    f32 position_seek;
    f32 angle_seek;
    f32 ry;
    f32 rx;
    f32 ly;
    f32 lx;
    f32 ratio;
    f32 eased;
    f32 dx;
    f32 dy;
    f32 dz;

    used_roll_seek = 0.0f;
    roll_seek = 0.0f;
    blend = 0.5f;
    shake = 0.0f;
    g_unk0097834c = WORLD->current_level->farclip_hack;
    MiniCutCam = 0;
    i32 menu = GetMenuID();
    if (MainRenderTime < 1.0f) {
        cam->render_mtx = numtx_identity;
        cam->mtx = cam->render_mtx;
        ((Unk41a080Camera *)pNuCam)->mtx = cam->render_mtx;
        NuCameraSet((i32)((Unk41a080Camera *)pNuCam));
        GameCam_ResetLookRot(cam);
        return;
    }
    if (g_unk00995600 > 0) {
        if (g_unk00995600 == 1) {
            GameCam_Blend(0, 0.7f, 0.0f, 1);
        }
        g_unk00995600--;
    }
    if (CutSceneCameraCTRL != 0 && (CUTSTOPGAME != 0 || CUTCAMONLY != 0)) {
        cam->render_mtx = g_unk00ad83e0;
        cam->mtx = cam->render_mtx;
        g_unk00ad84a4 = 0;
        ((Unk41a080Camera *)pNuCam)->mtx = cam->render_mtx;
        if (g_unk00ad84ac > 0.0f) {
            ((Unk41a080Camera *)pNuCam)->fov = NuCameraFocalLenToFOV(g_unk00ad84ac);
            if (Game.options.widescreen != 0) {
                ((Unk41a080Camera *)pNuCam)->fov = ((Unk41a080Camera *)pNuCam)->fov * 0.75f;
            }
        }
        NuCameraSet((i32)((Unk41a080Camera *)pNuCam));
        CutCamMtx = cam->render_mtx;
        g_unk00ace8c8 = 1;
        return;
    }
    if (CUTSTOPGAME == 0 && NewMode == 0 && NewLData == 0) {
        old_mode = cam->mode;
        cam->previous_mode = cam->mode;
        old_sock = cam->sock_position;
        cam->mode = -1;
        if (((Unk41a080ViewCam *)&g_unk009084bc)->pad != 0) {
            cam->mode = 5;
        }
        if (newgamecam != 0) {
            g_unk009c43c8 += FRAMETIME;
            if (g_unk009c43c8 >= g_unk009084b0 || WORLD->level_splines->map_cam == 0 || WORLD->level_splines->map_look == 0) {
                newgamecam = 0;
            }
        }
        if ((menu == 0xe || menu == 0xf) && Unk_00494c70() != 0) {
            cam->mode = 10;
        } else if (menu == 8 && WORLD->level_splines->mission_cam != 0) {
            cam->mode = 6;
        } else if (SHOPACTIVE != 0 && FUN_004f5e10(0, 0) != 0) {
            cam->mode = 8;
        } else if (menu == 0x10 && Hub_GetSelectAreaCamPos(0, 0) != 0) {
            cam->mode = 9;
        } else if (menu == 0xc && WORLD->level_splines->custom_cam != 0) {
            cam->mode = 7;
        } else if (ObstacleCamSpl != 0 && (ObstacleCamTime <= ObstacleCamEnd || ObstacleCamHoldUntilPlayersMove != 0)) {
            f32 old_time = ObstacleCamTime;
            if (ObstacleCamTime < ObstacleCamEnd && g_unk00ace83c == 0) {
                ObstacleCamTime += FRAMETIME;
            }
            if (!(ObstacleCamTime >= ObstacleCamEnd) && g_unk00ace83c == 0) {
                if (ObstacleCamStart <= ObstacleCamTime && ObstacleCamTime < ObstacleCamEnd) {
                    cam->mode = 2;
                    if (ObstacleCamStart > 0.0f && old_time < ObstacleCamStart && ObstacleCamBlendInTime <= 0.0f) {
                        cam->blend_duration = 0.0f;
                        cam->previous_mode = -1;
                        cam->blend_time = 0.0f;
                        CutBorderScale = 1.0f;
                    }
                }
            } else {
                ObstacleCamTime = ObstacleCamEnd;
                if (ObstacleCamHoldUntilPlayersMove != 0) {
                    cam->mode = 2;
                    for (i = 0; ObstacleCamHoldUntilPlayersMove != 0 && i < 2; i++) {
                        GameObject_s *p = PLAYERS[i];
                        if (p != 0 && (p->flags1fc & 0x80) != 0) {
                            if (p->b254 == 0 || ((struct GAMEPAD_s *)p->p112c)->input_magnitude > 0.0f ||
                                (((struct GAMEPAD_s *)p->p112c)->buttons_held &
                                 (GAMEPAD_START | GAMEPAD_JUMP | GAMEPAD_ACTION | GAMEPAD_SPECIAL | GAMEPAD_TAG | GAMEPAD_TOGGLELEFT |
                                  g_unk0093313c)) != 0) {
                                ObstacleCamHoldUntilPlayersMove = 0;
                            }
                        }
                    }
                } else {
                    ObstacleCamSpl = 0;
                    if (ObstacleCamBlendOutTime <= 0.0f) {
                        GameCam_Reset(cam);
                        old_mode = cam->mode;
                        cam->previous_mode = cam->mode;
                        old_sock = cam->sock_position;
                        CutBorderScale = 0.0f;
                    } else {
                        blend = ObstacleCamBlendOutTime;
                    }
                }
            }
        } else if (Door_UseCutCam != 0 && Door_CutLookAtPlayers != 0 && Door_CutCamWait > 0.0f) {
            Door_CutCamWait -= FRAMETIME;
            cam->mode = 4;
        }
        if (cam->mode == -1) {
            cam->mode = 0;
            if (Door_UseCutCam != 0 && (*(u32 *)&GameTimer.update_count) == 0) {
                cam->mode = 4;
            } else if (WORLD->current_level == TITLES_LDATA && WORLD->level_splines->point_cam != 0) {
                cam->mode = 3;
            } else if (g_unk00aae218 > 0 && WORLD->sock_sys != 0) {
                cam->mode = 1;
            }
        }
        if (cam->mode != old_mode) {
            if (old_mode == 4) {
                f32 curve = Door_CutLookAtPlayers != 0 ? 0.0f : Door_CutCamWait;
                GameCam_Blend(cam, Door_CutCamBlendTime, curve, 1);
                Door_UseCutCam = 0;
            } else if (old_mode != -1) {
                if (cam->mode == 2) {
                    tmp = ObstacleCamBlendInTime;
                } else if (cam->mode == 10 || old_mode == 10 || cam->mode == 6 || old_mode == 6) {
                    tmp = 1.5f;
                } else if (cam->mode == 8 || old_mode == 8) {
                    tmp = g_unk009084ac;
                } else if (cam->mode == 9 || old_mode == 9) {
                    tmp = 1.0f;
                } else if (cam->mode == 7 || old_mode == 7) {
                    tmp = GAMEDEMO != 0 ? 3.0f : 1.5f;
                } else {
                    tmp = blend;
                }
                if (cam->previous_mode != -1 && tmp != 0.0f) {
                    if (g_unk00ace83c == 0) {
                        GameCam_Blend(cam, tmp, 0.0f, 1);
                    } else {
                        GameCam_Reset(cam);
                        g_unk00ace83c = 0;
                    }
                }
            }
        }
        // Filler: a one-pass loop shifts the compiler's numbering as the original
        // has it. What stood here in the original is not known.
        for (i32 j = 0; j < 1; j++) {
            if (cam->mode == 2 || cam->mode == 4) {
                if (cam->blend_time < cam->blend_duration) {
                    MiniCutCam = 1;
                } else {
                    MiniCutCam = ObstacleCamHoldUntilPlayersMove != 0 ? 3 : 2;
                }
            } else if (cam->blend_time < cam->blend_duration && (cam->previous_camera_mode == 2 || cam->previous_camera_mode == 4)) {
                MiniCutCam = 4;
            }
        }
        pos = *PlayerStart->pos;
        position_seek = WORLD->current_level->campos_seek;
        angle_seek = WORLD->current_level->camang_seek;
        yaw = -1;
        pitch = -1;
        roll = 0;
        blend = 0.5f;
        has_roll = 0;
        alt_roll = 0;
        target = v000;
        GAMEPAD_s *pad = cam->mode == 5 ? ((Unk41a080ViewCam *)&g_unk009084bc)->pad : GamePad;
        ry = pad->bound_pad->analog_left_y - 127.5f;
        if (NuFabs(ry) < 34.0f) {
            ry = 0.0f;
        }
        ry /= 127.5f;
        rx = pad->bound_pad->analog_left_x - 127.5f;
        if (NuFabs(rx) < 34.0f) {
            rx = 0.0f;
        }
        rx /= 127.5f;
        ly = pad->bound_pad->analog_right_y - 127.5f;
        if (NuFabs(ly) < 34.0f) {
            ly = 0.0f;
        }
        ly /= 127.5f;
        lx = pad->bound_pad->analog_right_x - 127.5f;
        if (NuFabs(lx) < 34.0f) {
            lx = 0.0f;
        }
        lx /= 127.5f;
        switch (cam->mode) {
            case 1: {
                look = v000;
                n = 0;
                i32 count = 0;
                for (i = 0; i < 8 && n < 2; i++) {
                    GameObject_s *obj = PLAYERS[i];
                    if (obj == 0) {
                        continue;
                    }
                    if ((obj->flags1fc & 0x80) != 0 || LookAtBoth != 0 ||
                        (g_unk00995600 != 0 && PLAYERS[0] != 0 && (i8)PLAYERS[0]->b9d7 == i)) {
                        NUVEC *src;
                        if (g_unk00acd540 != 0 && (obj->flags1f8 & 0x40000) != 0) {
                            continue;
                        }
                        if (BonusWinner != -1 && i != BonusWinner) {
                            continue;
                        }
                        if ((*(u32 *)&GameTimer.update_count) != 0 && (obj->flags1fc & 0x1000) == 0) {
                            continue;
                        }
                        flagged[i] = ((struct CHARACTERDATA *)obj->p54)->model_flags & 0x2000;
                        if (flagged[i] != 0) {
                            count++;
                        }
                        Unk415e20((u8 *)obj, (nuvec_s *)&camera_positions[n], (i32)&cam->position);
                        if ((u8)obj->b9db == 0x2b && (u8)obj->b257 == 0) {
                            src = &obj->v1c0;
                        } else {
                            NUVEC *t;
                            if ((u8)obj->b9db == 0x51 && obj->techno != 0 && obj->techno->f6c > 0.0f &&
                                (t = (NUVEC *)FUN_0059a740((u8 *)obj->techno)) != 0) {
                                NuVecSub(&d, t, &obj->position);
                                NuVecScale(&d, &d, obj->techno->f6c);
                                NuVecAdd(&d, &d, &obj->position);
                                look = d;
                                src = &look;
                            } else {
                                src = &obj->position;
                            }
                        }
                        player_positions[n] = *src;
                        if ((((struct CHARACTERDATA *)obj->p54)->model_flags & 0x2000) != 0) {
                            lean[n] = RotDiff(0, obj->movement_lean_angle);
                            tilt[n] = RotDiff(0, obj->tertiary_lean_angle);
                        } else {
                            tilt[n] = lean[n] = 0;
                        }
                        heading[n] = obj->u246;
                        objs[n] = obj;
                        n++;
                    }
                }
                if (n > 0) {
                    complexsockposition_forcesock = movegamecamera_forcesock;
                    i32 diff =
                        SockSysCamera(WORLD->sock_sys, &cam->position, cam->mode != cam->previous_mode, camera_positions, player_positions,
                                      n, &cam->sock_position, &pos, &target, &blend, &position_seek, &angle_seek, &shake, &separation);
                    blend *= 1.5f;
                    if (WORLD->current_level->cam_pullback_dist > 0.0f || WORLD->current_level->cam_lateral_dist != 0.0f) {
                        f32 push;

                        u16 direction = NuAtan2D(target.x - pos.x, target.z - pos.z);
                        NuVecSub(&look, &pos, &target);
                        look.y = 0.0f;
                        NuVecNorm(&look, &look);
                        if (count <= 0) {
                            push = 0.0f;
                        } else {
                            if (n == 2) {
                                if (flagged[0] != 0) {
                                    if (flagged[1] != 0) {
                                        u16 mid = heading[0] + RotDiff(heading[0], heading[1]) / 2;
                                        angle = mid;
                                    } else {
                                        angle = heading[0];
                                    }
                                } else {
                                    angle = heading[1];
                                }
                            } else {
                                if (flagged[0] != 0) {
                                    angle = heading[0];
                                } else {
                                    angle = heading[1];
                                }
                            }
                            diff = RotDiff(direction, angle);
                            push = 0.0f;
                            if (cam->sock_position.sock_index == -1 ||
                                (WORLD->sock_sys->socks[cam->sock_position.sock_index].flags & 0x1000) == 0) {
                                if (abs(diff) > 0x4000) {
                                    push = (abs(diff) - 0x4000) * (1.0f / 16384.0f);
                                }
                            }
                        }
                        cam->pullback_target = SeekLinearF(cam->pullback_target, push, FRAMETIME);
                        cam->pullback = SeekValF(cam->pullback, cam->pullback_target, 3.0f);
                        NuVecScale(&v50, &look, cam->pullback * WORLD->current_level->cam_pullback_dist);
                        NuVecAdd(&pos, &pos, &v50);
                        NuVecAdd(&target, &target, &v50);
                        tmp = 0.0f;
                        if (count > 0 && (cam->sock_position.sock_index == -1 ||
                                          (WORLD->sock_sys->socks[cam->sock_position.sock_index].flags & 0x1000) == 0)) {
                            tmp = 1.0f - abs(0x4000 - abs(diff)) * (1.0f / 16384.0f);
                            if (diff < 0) {
                                tmp = -tmp;
                            }
                        }
                        cam->lateral_target = SeekLinearF(cam->lateral_target, tmp, FRAMETIME);
                        cam->lateral = SeekValF(cam->lateral, cam->lateral_target, 3.0f);
                        NuVecRotateY(&v50, &look, 0x4000);
                        NuVecScale(&v50, &v50, WORLD->current_level->cam_lateral_dist * 0.5f * cam->lateral);
                        NuVecSub(&pos, &pos, &v50);
                        NuVecSub(&target, &target, &v50);
                    }
                    if (WORLD->current_level == g_unk009c38e4 || WORLD->current_level == g_unk009c38e8) {
                        ((void (*)(List006326a0 *, nuvec_s *, nuvec_s *, GameObject_s **, i32, f32 *, f32 *))FUN_004bbf50)(
                            (List006326a0 *)WORLD->rail_sys, &target, &pos, objs, n, &position_seek, &angle_seek);
                    }
                    if (WORLD->current_level->cam_tilt != 0.0f && cam->mode == cam->previous_mode) {
                        i32 total = 0;
                        NuVecRotateY(&v8c, &v001, cam->yaw);
                        for (i = 0; i < n; i++) {
                            i32 r = -RotDiff(0, lean[i]);
                            if (objs[i] != 0) {
                                total += (i32)((objs[i]->facing_direction.x * v8c.x + objs[i]->facing_direction.z * v8c.z) * r);
                            }
                        }
                        tmp = WORLD->current_level->cam_tilt;
                        if (n > 1) {
                            tmp *= 1.0f / (f32)n;
                        }
                        alt_roll = (u16)((f32)total * tmp);
                        roll = -1;
                        has_roll = 1;
                        roll_seek = 1.0f;
                    }
                    if (BonusWinner != -1) {
                        f32 distance = NuVecDist(&pos, &target, &v50);
                        NuVecNorm(&v50, &v50);
                        NuVecScale(&v50, &v50, distance * 0.666f);
                        NuVecAdd(&pos, &target, &v50);
                    }
                }
                movegamecamera_forcesock = -1;
                break;
            }
            case 2:
                Minicam_Update();
                if (ObstacleCamCutCamPtr != 0) {
                    g_unk00acd2e4[0] = *ObstacleCamCutCamPtr;
                }
                if (ObstacleCamCutTgtPtr != 0) {
                    g_unk00acd2e4[1] = *ObstacleCamCutTgtPtr;
                }
                pos = ObstacleCamSpl->pts[0];
                target = ObstacleCamSpl->pts[1];
                if (ObstacleCamAlwaysSnapAngles != 0) {
                    angle_seek = position_seek = 10.0f;
                }
                if (ObstacleCamRotZ != 0) {
                    roll = ObstacleCamRotZ;
                }
                Hint_CancelCurrent();
                break;
            case 4:
                pos = Door_CutCamPos0;
                target = Door_CutCamPos1;
                if (Door_CutLookAtPlayers != 0) {
                    FUN_004166b0((i32)&pos, (nuvec_s *)&target);
                }
                ComplexSockPosition(WORLD->sock_sys, &pos, -1, -1, &cam->sock_position);
                break;
            case 3:
                pos = WORLD->level_splines->point_cam->pts[0];
                target = WORLD->level_splines->point_cam->pts[1];
                if (StartupGameFlag0 != 0) {
                    yaw = 0;
                }
                break;
            case 5: {
                f32 step = NuFabs(((Unk41a080ViewCam *)&g_unk009084bc)->distance) * g_unk009084b8 * FRAMETIME;
                if (((Unk41a080ViewCam *)&g_unk009084bc)->pad != 0) {
                    move.x = rx * 127.5f * step;
                    move.y = ((Unk41a080ViewCam *)&g_unk009084bc)->pad->bound_pad->analog_l1 * step;
                    move.y -= ((Unk41a080ViewCam *)&g_unk009084bc)->pad->bound_pad->analog_l2 * step;
                    move.z = -ry * 127.5f * step;
                    NuVecRotateY(&move, &move, cam->yaw);
                    NuVecAdd(&((Unk41a080ViewCam *)&g_unk009084bc)->target, &((Unk41a080ViewCam *)&g_unk009084bc)->target, &move);
                    ((Unk41a080ViewCam *)&g_unk009084bc)->pitch += (i32)(ly * 16384.0f * FRAMETIME);
                    if (((Unk41a080ViewCam *)&g_unk009084bc)->pitch > 0x4000) {
                        ((Unk41a080ViewCam *)&g_unk009084bc)->pitch = 0x4000;
                    } else if (((Unk41a080ViewCam *)&g_unk009084bc)->pitch < -0x4000) {
                        ((Unk41a080ViewCam *)&g_unk009084bc)->pitch = -0x4000;
                    }
                    ((Unk41a080ViewCam *)&g_unk009084bc)->yaw += (i32)(lx * -16384.0f * FRAMETIME);
                    if ((((Unk41a080ViewCam *)&g_unk009084bc)->pad->bound_pad->digital_buttons & g_unklb1x0095e754) == 0) {
                        ((Unk41a080ViewCam *)&g_unk009084bc)->distance -= ((Unk41a080ViewCam *)&g_unk009084bc)->pad->bound_pad->analog_r1 *
                                                                          (0.1f / ((Unk41a080ViewCam *)&g_unk009084bc)->f1c);
                        ((Unk41a080ViewCam *)&g_unk009084bc)->distance += ((Unk41a080ViewCam *)&g_unk009084bc)->pad->bound_pad->analog_r2 *
                                                                          (0.1f / ((Unk41a080ViewCam *)&g_unk009084bc)->f1c);
                        if (((Unk41a080ViewCam *)&g_unk009084bc)->distance < 0.1f) {
                            ((Unk41a080ViewCam *)&g_unk009084bc)->distance = 0.1f;
                        }
                    }
                }
                Unk41a080ViewCam *view = (Unk41a080ViewCam *)&g_unk009084bc;
                pos = view->target;
                target = view->target;
                target.y += view->height;
                NuVecRotateX(&v8c, &v001, view->pitch);
                NuVecRotateY(&v8c, &v8c, ((Unk41a080ViewCam *)&g_unk009084bc)->yaw);
                pos.x += ((Unk41a080ViewCam *)&g_unk009084bc)->distance * v8c.x;
                pos.y += ((Unk41a080ViewCam *)&g_unk009084bc)->distance * v8c.y;
                pos.z += ((Unk41a080ViewCam *)&g_unk009084bc)->distance * v8c.z;
                break;
            }
            case 7:
                FUN_005f2b70(&pos, &target);
                break;
            case 8:
                FUN_004f5e10(&pos, &target);
                break;
            case 9:
                Hub_GetSelectAreaCamPos(&pos, &target);
                break;
            case 10: {
                nugspline_s *spline = (nugspline_s *)Unk_00494c70();
                pos = spline->pts[0];
                target = spline->pts[1];
                if (g_unk009c2718 != 0) {
                    target.y = *g_unk009c2718;
                }
                angle_seek = position_seek = 10.0f;
                break;
            }
            case 6:
                pos = WORLD->level_splines->mission_cam->pts[0];
                target = WORLD->level_splines->mission_cam->pts[1];
                pos.x += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 9.321f) / 9.321f * 65536.0f)) * 0.05f;
                pos.y += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 5.792f) / 5.792f * 65536.0f)) * 0.025f;
                pos.z += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 7.183f) / 7.183f * 65536.0f)) * 0.025f;
                break;
            case 12: {
                tmp = ((u8 *)g_unk00acc908)[0] == 2 ? g_unk009084a8 : 6.0f;
                tmp = (GamePlayTimer.time_elapsed + tmp) / 100.0f;
                f32 t2 = tmp;
                if (g_unk00908498 < tmp) {
                    ((u8 *)g_unk00acc908)[1] = 1;
                    tmp = g_unk00908498;
                }
                PointAlongSpline(WORLD->sock_sys->socks->mid, tmp, &target, (u16 *)&angle, 0, 0);
                if (t2 > 1.0f) {
                    t2 = 1.0f;
                }
                PointAlongSpline(WORLD->sock_sys->socks->mid, t2, &along, 0, 0, 0);
                NuVecRotateY(&v8c, &v001, (u16)angle);
                NuVecRotateY(&v8c, &v8c, 0x4000);
                v50.x = v50.z = 0.0f;
                n = 0;
                for (i = 0; i < 2; i++) {
                    if (PLAYERS[i] != 0) {
                        d.x = PLAYERS[i]->v80.x - target.x;
                        d.z = PLAYERS[i]->v80.z - target.z;
                        NUVEC dotB = v8c;
                        NUVEC dotA = d;
                        f32 dot = dotA.x * dotB.x + dotA.z * dotB.z;
                        v50.x += dot * v8c.x;
                        v50.z += dot * v8c.z;
                        n++;
                    }
                }
                if (n == 2) {
                    v50.x *= 0.5f;
                    v50.z *= 0.5f;
                }
                NuVecAdd(&pos, &target, &(*(struct nuvec_s *)&g_unk0090849c));
                pos.x += v50.x;
                pos.z += v50.z;
                target.x = along.x + v50.x;
                target.z = along.z + v50.z;
                NuVecSub(&v50, &target, &pos);
                f32 magSqr;
                {
                    NUVEC v = v50;
                    magSqr = v.x * v.x + v.z * v.z;
                }
                pitch = -NuAtan2D(v50.y, NuFsqrt(magSqr));
                yaw = NuAtan2D(v50.x, v50.z);
                position_seek = 8.0f;
                break;
            }
        }
        if (WORLD->current_level == g_unk009c3b74 || WORLD->current_level == g_unk009c3b7c) {
            pos.x += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 9.321f) / 9.321f * 65536.0f)) * 0.1f;
            pos.y += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 5.792f) / 5.792f * 65536.0f)) * 0.05f;
            pos.z += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 7.183f) / 7.183f * 65536.0f)) * 0.05f;
        }
        if (cam->mode == old_mode) {
            if (old_sock.sock_index != -1 && cam->sock_position.sock_index != -1 &&
                (cam->sock_position.candidate_count != old_sock.candidate_count || cam->sock_position.sock_index != old_sock.sock_index)) {
                GameCam_Blend(cam, blend, 0.0f, 1);
            } else if (cam->sock_position.sock_index != old_sock.sock_index) {
                GameCam_Blend(cam, 1.0f, 0.0f, 1);
            }
        }
        // Filler: a second one-pass loop, for the same reason.
        for (i32 j = 0; j < 1; j++) {
            if (cam->reset_blend != 0) {
                cam->reset_blend = 0;
                cam->blend_destination_position = pos;
                cam->blend_destination_target = target;
            }
            if (cam->blend_time < cam->blend_duration) {
                if (cam->blend_curve > 0.0f) {
                    cam->blend_curve -= FRAMETIME;
                } else {
                    cam->blend_time += FRAMETIME;
                    if (cam->blend_duration < cam->blend_time) {
                        cam->blend_time = cam->blend_duration;
                    }
                }
            }
            if (cam->blend_time < cam->blend_duration) {
                ratio = cam->blend_time / cam->blend_duration;
                eased = ratio;
                eased += ratio;
                if (eased > 1.0f) {
                    eased = 1.0f;
                }
            } else {
                ratio = eased = 0.0f;
            }
        }
        if (cam->blend_time < cam->blend_duration) {
            cam->blend_start_position.x =
                (cam->blend_destination_position.x - cam->blend_end_position.x) * ratio + cam->blend_end_position.x;
            cam->blend_start_position.y =
                (cam->blend_destination_position.y - cam->blend_end_position.y) * ratio + cam->blend_end_position.y;
            cam->blend_start_position.z =
                (cam->blend_destination_position.z - cam->blend_end_position.z) * ratio + cam->blend_end_position.z;
            cam->blend_start_target.x = (cam->blend_destination_target.x - cam->blend_end_target.x) * ratio + cam->blend_end_target.x;
            cam->blend_start_target.y = (cam->blend_destination_target.y - cam->blend_end_target.y) * ratio + cam->blend_end_target.y;
            cam->blend_start_target.z = (cam->blend_destination_target.z - cam->blend_end_target.z) * ratio + cam->blend_end_target.z;
        }
        cam->position_seek = position_seek;
        cam->angle_seek = angle_seek;
        if (cam->mode != old_mode && cam->blend_time >= cam->blend_duration) {
            cam->position = pos;
            cam->position_seek = position_seek;
            cam->angle_seek = angle_seek;
        } else {
            if (cam->blend_time < cam->blend_duration) {
                pos.x = (pos.x - cam->blend_start_position.x) * ratio + cam->blend_start_position.x;
                pos.y = (pos.y - cam->blend_start_position.y) * ratio + cam->blend_start_position.y;
                pos.z = (pos.z - cam->blend_start_position.z) * ratio + cam->blend_start_position.z;
            }
            tmp = position_seek * FRAMETIME;
            if (tmp > 1.0f) {
                tmp = 1.0f;
            }
            tmp = g_unk00908494 * tmp;
            cam->position.x = (pos.x - cam->position.x) * tmp + cam->position.x;
            cam->position.y = (pos.y - cam->position.y) * tmp + cam->position.y;
            cam->position.z = (pos.z - cam->position.z) * tmp + cam->position.z;
        }
        cam->desired_position = pos;
        cam->target = target;
        dx = cam->target.x - cam->position.x;
        dy = cam->target.y - cam->position.y;
        dz = cam->target.z - cam->position.z;
        i32 want_pitch;
        if (pitch == -1) {
            want_pitch = -NuAtan2D(dy, NuFsqrt(dx * dx + dz * dz)) & 0xffff;
        } else {
            want_pitch = pitch;
        }
        if (cam->blend_time < cam->blend_duration && cam->blend_mode == 2) {
            want_pitch = (i32)(RotDiff(cam->blend_start_pitch, want_pitch) * eased) + cam->blend_start_pitch;
        }
        cam->desired_pitch = want_pitch;
        i32 want_yaw = yaw;
        if (want_yaw == -1) {
            want_yaw = NuAtan2D(dx, dz);
        }
        if (cam->blend_time < cam->blend_duration && cam->blend_mode == 2) {
            want_yaw = (i32)(RotDiff(cam->blend_start_yaw, want_yaw) * eased) + cam->blend_start_yaw;
        }
        cam->desired_yaw = want_yaw;
        i32 want_roll;
        if (roll == -1) {
            want_roll = has_roll != 0 ? (u16)alt_roll : 0;
        } else {
            want_roll = roll;
        }
        if (cam->blend_time < cam->blend_duration && cam->blend_mode == 2) {
            want_roll = (i32)(RotDiff(cam->blend_start_roll, want_roll) * eased) + cam->blend_start_roll;
        }
        cam->desired_roll = want_roll;
        if (cam->mode != old_mode && cam->blend_time >= cam->blend_duration) {
            cam->pitch = want_pitch;
            cam->yaw = want_yaw;
            cam->roll = want_roll;
        } else {
            if (pitch != -1) {
                cam->pitch = pitch;
            } else {
                if (NuAngSubInline(cam->pitch, want_pitch) < 0) {
                    g_unk00908494 += FRAMETIME;
                    if (g_unk00908494 > 1.0f) {
                        g_unk00908494 = 1.0f;
                    }
                }
                cam->pitch = SeekRot(cam->pitch, want_pitch, NuFsqrt(g_unk00908494) * cam->angle_seek);
            }
            if (yaw != -1) {
                cam->yaw = yaw;
            } else {
                cam->yaw = SeekRot(cam->yaw, want_yaw, cam->angle_seek * g_unk00908494);
            }
            if (roll != -1) {
                cam->roll = roll;
            } else {
                used_roll_seek = roll_seek > 0.0f ? roll_seek : cam->angle_seek;
                cam->roll = SeekRot(cam->roll, want_roll, g_unk00908494 * used_roll_seek);
            }
        }
        i32 rot_x = cam->pitch;
        i32 rot_y = cam->yaw;
        i32 rot_z = cam->roll;
        g_unk00908494 += FRAMETIME * 0.1f;
        if (g_unk00908494 > 1.0f) {
            g_unk00908494 = 1.0f;
        }
        CamPadSway_00596f10(cam);
        i32 matrices = 0;
        memset(&sum, 0, sizeof(sum));
        for (i = 0; i < 2; i++) {
            if (PLAYERS[i] != 0 && (PLAYERS[i]->flags1fc & 0x80) != 0 && PLAYERS[i]->b15c2 == 4) {
                NuVecAdd((nuvec_s *)&sum, (nuvec_s *)&sum, (nuvec_s *)&(*(struct numtx_s *)((u8 *)PLAYERS[i] + 0x1080)).m00);
                NuVecAdd((nuvec_s *)&sum.m10, (nuvec_s *)&sum.m10, (nuvec_s *)&(*(struct numtx_s *)((u8 *)PLAYERS[i] + 0x1080)).m10);
                NuVecAdd((nuvec_s *)&sum.m20, (nuvec_s *)&sum.m20, (nuvec_s *)&(*(struct numtx_s *)((u8 *)PLAYERS[i] + 0x1080)).m20);
                matrices++;
            }
        }
        if (matrices > 0) {
            NuMtxSetIdentity(&cam->mtx);
            if (matrices > 1) {
                tmp = 1.0f / (f32)matrices;
                NuVecScale((nuvec_s *)&sum, (nuvec_s *)&sum, tmp);
                NuVecScale((nuvec_s *)&sum.m10, (nuvec_s *)&sum.m10, tmp);
                NuVecScale((nuvec_s *)&sum.m20, (nuvec_s *)&sum.m20, tmp);
                NuVecNorm((NUVEC *)&sum, (NUVEC *)&sum);
                NuVecNorm((NUVEC *)&sum.m10, (NUVEC *)&sum.m10);
                NuVecNorm((NUVEC *)&sum.m20, (NUVEC *)&sum.m20);
            }
            *(NUVEC *)&cam->mtx.m00 = *(NUVEC *)&sum.m00;
            *(NUVEC *)&cam->mtx.m10 = *(NUVEC *)&sum.m10;
            *(NUVEC *)&cam->mtx.m20 = *(NUVEC *)&sum.m20;
            NuMtxTranslate(&cam->mtx, &cam->position);
            cam->render_mtx = cam->mtx;
            NuMtxPreRotateZ(&cam->render_mtx, rot_z);
            NuVecNorm((NUVEC *)&cam->render_mtx.m00, (NUVEC *)&cam->render_mtx.m00);
            NuVecNorm((NUVEC *)&cam->render_mtx.m10, (NUVEC *)&cam->render_mtx.m10);
            NuVecNorm((NUVEC *)&cam->render_mtx.m20, (NUVEC *)&cam->render_mtx.m20);
            cam->target_mtx = cam->render_mtx;
        } else {
            NuMtxSetRotationZ(&cam->mtx, rot_z);
            NuMtxRotateX(&cam->mtx, (u16)cam->adjusted_pitch_offset_214 + rot_x);
            NuMtxRotateY(&cam->mtx, (u16)cam->adjusted_yaw_offset_218 + rot_y);
            NuMtxTranslate(&cam->mtx, &cam->position);
            cam->render_mtx = cam->mtx;
            NuMtxSetRotationZ(&cam->target_mtx, rot_z);
            NuMtxRotateX(&cam->target_mtx, rot_x);
            NuMtxRotateY(&cam->target_mtx, rot_y);
            NuMtxTranslate(&cam->target_mtx, &cam->position);
        }
        if (cam->judder_time > 0.0f) {
            cam->judder_time -= FRAMETIME;
            if (cam->judder_time > 0.0f) {
                i32 full = ((1 - (i32)(cam->judder_duration / -0.333f)) * 360 << 16) / 360;
                f32 wave = NuSinApprox((i32)((cam->judder_duration - cam->judder_time) / cam->judder_duration * full));
                f32 amount = cam->judder_duration * 546.0f;
                amount = wave * amount;
                tmp = cam->judder_time / cam->judder_duration * amount;
                if (cam->judder_reverse != 0) {
                    tmp = -tmp;
                }
                if (cam->judder_axis == 0) {
                    NuMtxPreRotateX(&cam->render_mtx, (u16)tmp);
                } else if (cam->judder_axis == 1) {
                    NuMtxPreRotateY(&cam->render_mtx, (u16)tmp);
                } else {
                    NuMtxPreRotateZ(&cam->render_mtx, (u16)tmp);
                }
            }
        }
        if (Cheat_PowerUpActive(-1) != 0) {
            shake = 0.5f;
        } else if (Cheat_IsOn(&g_unk00909c1c) != 0 &&
                   ((player != 0 && ((GameObject_s *)player)->b9db == 0x54) || (player2 != 0 && player2->b9db == 0x54))) {
            shake = 0.5f;
        } else if (FUN_0050b380(WORLD) != 0 && WORLD->current_level != g_unk009c3878 && (WORLD->current_level->flags & 0x4e0) == 0) {
            shake = 0.6f;
        } else {
            for (i = 0; i < 2; i++) {
                if (PLAYERS[i] != 0 && (PLAYERS[i]->flags1fc & 0x80) != 0 && WORLD->current_level == g_unk009c3adc &&
                    FUN_00597ba0(PLAYERS[i], WORLD->sock_sys, WORLD->level_idx) != 0) {
                    shake = 0.6f;
                    break;
                }
            }
        }
        GameCam_UpdateShake(cam, shake);
        cam->shaken_right = *(NUVEC *)&cam->render_mtx.m00;
        cam->shaken_up = *(NUVEC *)&cam->render_mtx.m10;
        cam->dir = *(NUVEC *)&cam->render_mtx.m20;
        ((Unk41a080Camera *)pNuCam)->mtx = cam->render_mtx;
        NuCameraSet((i32)((Unk41a080Camera *)pNuCam));
        MakePlayPlanes(cam);
        FUN_00416770();
    } else {
        GameCam_ResetLookRot(cam);
    }
}

// from lb1 legogame/unk_00418d80.cpp
void Unk_00419fa0(void) {
}

// from lb1 legogame/unk_00418d80.cpp
void Unk_00419fb0(void) {
}

// from lb1 legogame/unk_00418d80.cpp
void Unk_00419fc0(void) {
}

void Unk_InlineUser_004166b0(i32 a, nuvec_s *out) {
    FUN_004166b0(a, out);
    FUN_004166b0(a + 1, out + 1);
}
