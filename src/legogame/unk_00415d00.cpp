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

struct CABLE_s {
    GameObject_s *source;
    GameObject_s *target;
    nuvec_s points[1];
    u8 pad14[0xcc - 0x14];
    nuvec_s velocities[1];
    u8 padd8[0x1c4 - 0xd8];
    f32 max_length;
    u8 pad1c8[0x1eb - 0x1c8];
    u8 point_count;
    u8 pad1ec[0x1ed - 0x1ec];
    u8 flags1f9;
    u8 flags1fa;
    u8 pad1ef[0x1f0 - 0x1ef];
};

extern GameObject_s *player2;
struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *cam, f32 time, f32 delay, i32 flags);
extern GAMECAMERA_s *GameCam;

// from lb1 legogame/cable_unk.cpp
static void ReleaseCable(CABLE_s *cable, int snap) {
    i32 i;
    if (cable->flags1f9 & 4) {
        cable->flags1fa |= 8;
    } else {
        cable->flags1fa |= 4;
    }
    if (cable->target) {
        cable->target->flags1414 &= ~0x40;
        cable->target->flags1414 &= ~0x400;
    }
    if (snap) {
        GameAudio_PlaySfxById(GetSfxId("TowCable_Snap"), &cable->points[0], 1, 0);
    } else {
        GameAudio_PlaySfxById(GetSfxId("TowCable_Detach"), &cable->points[0], 1, 0);
    }
    if (cable->source && (cable->source == (GameObject_s *)player || cable->source == player2)) {
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
    if ((cable->flags1fa & 4) && cable->source && cable->source->cable157c == cable) {
        cable->source->cable157c = 0;
        cable->source = 0;
    }
    cable->target = 0;
    for (i = 0; i < cable->point_count; i++) {
        cable->velocities[i].x = 0.0f;
    }
}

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

static void FUN_00413a70(GameObject_s *obj) {
    i32 i;
    GameObject_s *other;
    obj->b9db = 0x3d;
    obj->s9d0 = 0x85;
    obj->f998 = AnimDuration(obj->type15b0, 0x85, 0.0f, 0.0f, 1);
    obj->flags1414 |= 0x800000;
    obj->f98c = 0.0f;
    other = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, other++) {
        if ((other->flags1fc & 0x1000) && other->b257 == 0 && other->cable157c != NULL && other->cable157c->target == obj) {
            ReleaseCable(other->cable157c, 1);
        }
    }
}

void Unk_InlineUser_00413a70(GameObject_s *obj) {
    FUN_00413a70(obj);
}

// from lb1 batman/cable_unk.cpp
GameObject_s *FUN_004159f0(GameObject_s *source, nuvec_s *position, f32 radius) {
    f32 radius_squared = radius * radius;
    GameObject_s *nearest = 0;
    GameObject_s *candidate = Obj;
    f32 nearest_distance = 100000000.0f;
    nuvec_s minimum;
    nuvec_s maximum;
    i32 i;
    minimum.x = position->x - radius;
    minimum.z = position->z - radius;
    maximum.x = position->x + radius;
    maximum.z = position->z + radius;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        if (candidate == source || !(candidate->flags1fc & 0x1000) || candidate->b257 || candidate == ((GameObject_s **)Player)[0] ||
            candidate == ((GameObject_s **)Player)[1]) {
            continue;
        }
        i8 context = candidate->b9db;
        if (CInfo[context].flags & 0x8000) {
            continue;
        }
        if (StartupGameFlag1 != 0) {
            if (context == 0x3b || context == 0x17 || context == 0x41 || context == 0x3d) {
                continue;
            }
        } else if (g_unk009b5598 != 0) {
            i32 special = 0;
            if (source->type15b0 != g_unk00908770 && source->type15b0 == g_unk00908774) {
                special = 1;
            }
            if (context == 0x41 || context == 0x3d || (special && context != 0x17)) {
                continue;
            }
        } else {
            if (context == 0x41 || context == 0x3d) {
                continue;
            }
        }
        if (candidate->type15b0 != g_unk00908850 && !candidate->can_be_targetted_by_cable) {
            continue;
        }
        if (candidate->v80.x < minimum.x || candidate->v80.x > maximum.x || candidate->v80.z < minimum.z || candidate->v80.z > maximum.z) {
            continue;
        }
        nuvec_s delta;
        f32 distance = NuVecDistSqr(&candidate->v80, position, &delta);
        if (candidate->type15b0 == g_unk00908850) {
            distance *= 0.8f;
        }
        if (distance < radius_squared && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = candidate;
        }
    }
    return nearest;
}

void Unk_InlineUser_00413940(CABLE_s *cable, int snap) {
    ReleaseCable(cable, snap);
}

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
