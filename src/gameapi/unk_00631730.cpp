// gameapi/unk_00631730.cpp: ported from lb1.
#include "lb1/nu2api/nu3d/nuspecial.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nucore/nupad.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/timer_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00939a04 = 0.7f;
f32 g_unk00939a08 = 2.0f;
f32 g_unk00939a0c = 0.625f;
f32 g_unk00939a10 = 0.2f;

i32 FUN_00631d40(char *);

i32 (*g_unk00939a14)(void *) = (i32(*)(void *))FUN_00631d40;

i32 Unk00631f40(char *, f32 *);

i32 (*g_unk00939a18)(char *obj, nuvec_s *v) = (i32(*)(char *, nuvec_s *))Unk00631f40;

// Keeps that copy alive until a real caller keeps the call.
struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
};

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowWorld_s {
    u8 pad0[0x12c - 0x0];
    ShadowLevel_s *current_level; // 0x12c
    ShadowArea_s *area;           // 0x130
    u8 pad134[0x5214 - 0x134];
    ShadowEditor_s *shadow_editor; // 0x5214
};

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk612c60Obj *)PCShadowCurrentLight)

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

extern "C" f32 FRAMETIME;

// Keeps Unk_00618d50 alive and static until its caller is in this file.
// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
    u32 pad0[0x58 / 4];
    nuvec_s pos; // 0x58
    u32 pad64[(0xa0 - 0x64) / 4];
    u32 flags; // 0xa0
    u32 pada4[(0x10c - 0xa4) / 4];
    u16 pad10c;
    i16 platform; // 0x10e
    u32 pad110[(0x120 - 0x110) / 4];
    u16 pad120;
    u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

struct Unk6425e0Cam {
    char pad0[0x110];
    f32 f110, f114, f118;
    u32 v[3];
};

struct Unk6318a0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk6318a0Obj {
    char pad0[0x12c];

    struct {
        char pad0[0x64];
        u32 flags;
    } *p12c;

    char pad1[8];
    Unk6318a0P138 *p138;
};

extern "C" Unk6425e0Cam *GameCam;

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos, i32 count, f32 time, i32 a, i32 b, i32 c);

void FUN_006318a0(Unk6318a0Obj *o, i32 i) {
    if (o->p12c->flags & 0x4000) {
        f32 t[3];
        ((u32 *)t)[0] = GameCam->v[0];
        ((u32 *)t)[1] = GameCam->v[1];
        ((u32 *)t)[2] = GameCam->v[2];
        t[0] = GameCam->f110 * 2.0 + t[0];
        t[1] = GameCam->f114 * 2.0 + t[1];
        t[2] = GameCam->f118 * 2.0 + t[2];
        AddVariableShotDebrisEffectTimed1(o->p138->effects[i * 5], t, 0x3c, FRAMETIME, 0, 0, 0);
    }
}

// from lb1 gameapi/unk_0065c4a0.cpp
i32 Unk_00631a40(char *obj) {
    char *p = *(char **)(obj + 0x112c);
    if (p != 0 && (*(u8 *)(p + 0xc) & 0x10) != 0) {
        return 1;
    }
    char *a = *(char **)(*(char **)(obj + 0x54) + 0x24);
    return (*(u32 *)(a + 0xfc) >> 22) & 1;
}

// from lb1 gameapi/unk_0065c4a0.cpp
f32 Unk_00631a70(struct JObj *object) {
    char *obj = (char *)object;
    char *a = *(char **)(obj + 0x54);
    if ((*(u32 *)(a + 4) & 0x2000) == 0 && (*(u32 *)(*(char **)(a + 0x24) + 0xfc) & 0x100000) == 0) {
        return g_unk00939a0c;
    }
    return g_unk00939a10;
}

struct Objlb1x0065c5b0 {
    u8 pad0[0x60];
    f32 f60;
    u8 pad64[0xa8 - 0x64];
    f32 fa8;
    u8 padac[0x220 - 0xac];
    f32 f220;
    u8 pad224[0x1488 - 0x224];
    f32 f1524;
    f32 f1528;
    i32 Check();
};

// from lb1 gameapi/unk_0065c470.cpp
i32 Objlb1x0065c5b0::Check() {
    f32 x = f1524 * fa8 + f60;
    f32 y = f1528 * fa8 + f60;
    f32 d = f220 - x;
    if (d > 0.0f) {
        f32 s = Unk_00631a70((struct JObj *)this);
        y = (y - x) * s;
        y = y + (f64)0.0125f;
        return y < d;
    }
    return 0;
}

// from lb1 gameapi/unk_0065c4a0.cpp
static f32 Unk_00631b60(char *obj) {
    f32 s;
    f32 t;
    char *a = *(char **)(obj + 0x54);
    if ((*(u32 *)(a + 4) & 0x2000) == 0 && (*(u32 *)(*(char **)(a + 0x24) + 0xfc) & 0x100000) == 0) {
        s = g_unk00939a0c;
    } else {
        s = g_unk00939a10;
    }
    t = *(f32 *)(obj + 0x220) - (*(f32 *)(obj + 0x188) - *(f32 *)(obj + 0x17c)) * s;
    t = t - (*(f32 *)(obj + 0x21c) + (f64)0.05f);
    if (t > 1.0f) {
        t = 1.0f;
    }
    return t;
}

f32 Unk_InlineUser_00631b60(char *obj) {
    return Unk_00631b60(obj);
}

struct Obj65c720Tab {
    char pad0[0xc];
    i32 *tbl;
};

struct Obj65c720Aux {
    char pad0[0x28];
    f32 f28;
};

struct Obj65c720 {
    u8 pad0[0x8 - 0x0];
    char pkt[0x48];
    Obj65c720Tab *p50;
    u8 pad54[0x964 - 0x54];
    f32 f964;
    u8 pad968[0x988 - 0x968];
    f32 f988;
    u8 pad98c[0x9ba - 0x98c];
    i16 f9ba;
    u8 pad9bc[0x1114 - 0x9bc];
    Obj65c720Aux *p1114;
};

extern i16 g_unk00934b8c;
extern i16 g_anim00934b84;
extern i16 g_unk00934b80;
extern i16 (*g_unk00ad29b0)(void *);
extern "C" i16 LEGOACT_FALL;
extern "C" i16 LEGOACT_IDLE;

// from lb1 gameapi/unk_0065c4a0.cpp
void FUN_00631be0(Obj65c720 *p) {
    if (p->f964 > 0.0f) {
        p->f988 = 0.0f;
        if (g_unk00934b8c != -1 && p->p50->tbl[g_unk00934b8c] != 0) {
            p->f9ba = g_unk00934b8c;
        } else if (g_anim00934b84 != -1 && p->p50->tbl[g_anim00934b84] != 0) {
            p->f9ba = g_anim00934b84;
        } else {
            p->f9ba = g_unk00934b80;
        }
    } else {
        if (p->f988 > 0.0f) {
            if (AnimPlaying((ANIMPACKET_s *)p->pkt, p->f9ba, 0, 0)) {
                p->f988 = p->f988 - FRAMETIME;
            }
        } else {
            if (p->p1114->f28 > 0.0f && g_anim00934b84 != -1 && p->p50->tbl[g_anim00934b84] != 0) {
                p->f9ba = g_anim00934b84;
                p->f988 = 0.3f;
            } else {
                p->f9ba = g_unk00934b80;
                p->f988 = 0.2f;
            }
        }
        if (p->p50->tbl[p->f9ba] == 0) {
            if (g_unk00ad29b0) {
                p->f9ba = g_unk00ad29b0(p);
            }
            if ((u16)p->f9ba == 0xffff || p->p50->tbl[p->f9ba] == 0) {
                p->f9ba = LEGOACT_FALL;
                if (p->f9ba == -1 || p->p50->tbl[p->f9ba] == 0) {
                    p->f9ba = LEGOACT_IDLE;
                }
            }
        }
    }
}

// from lb1 gameapi/unk_0065c4a0.cpp
i32 FUN_00631d40(char *obj) {
    if ((*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) == 0 && *(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x9c5) == 0xff &&
        (*(u8 *)(obj + 0x253) != 0 || (*(u8 *)(obj + 0x24f) == 4 && *(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220)))) {
        if (*(f32 *)(obj + 0x220) - (*(f32 *)(obj + 0x1488) * *(f32 *)(obj + 0xa8) + *(f32 *)(obj + 0x60)) > *(f32 *)(obj + 0x1e0) * 0.5) {
            return 1;
        }
    }
    return 0;
}

struct Stats00631dc0 {
    u8 pad0[0x58 - 0x0];
    f32 f58;
};

struct Info00631dc0 {
    char pad0[0x24];
    Stats00631dc0 *p24;
};

struct Pad0065c900 {
    int x;
};

struct Obj00631dc0 {
    u8 pad0[0x54 - 0x0];
    Info00631dc0 *p54;
    u8 pad58[0x6c - 0x58];
    f32 f6c;
    u8 pad70[0x1fc - 0x70];
    u32 flags;
    u8 pad200[0x1114 - 0x200];
    Pad0065c900 **pads;
};

extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 b);
extern "C" void NewBuzzFrames(nupad_s *pad, i32 frames, i32 b);

// from lb1 gameapi/unk_0065c4a0.cpp
void FUN_00631dc0(Obj00631dc0 *o) {
    if (o != 0 && (o->flags & 0x80) != 0) {
        f32 v = (f32)(NuFabs(o->f6c) / o->p54->p24->f58 * 0.15f + 0.25);
        if (v > 1.0f) {
            v = 1.0f;
        }
        NewRumble((nupad_s *)(*o->pads), v, 0);
        NewBuzzFrames((nupad_s *)(*o->pads), 1, 0);
    }
}

struct Obj00631e50 {
    u8 pad0[0x8 - 0x0];
    char packet[0x50 - 8];
    CHARACTERMODEL_s *model;
    u8 pad54[0x9ba - 0x54];
    i16 anim;
    u8 pad9bc[0x9be - 0x9bc];
};

extern i16 g_unk00934bb0;

struct Model00631e50 {
    char pad0[0xc];
    void **anims; // 0x0c
};

// from lb1 gameapi/unk_0065c4a0.cpp
i32 Unk_00631e50(Obj00631e50 *o) {
    if (g_unk00934bb0 != -1 && ((Model00631e50 *)o->model)->anims[g_unk00934bb0] != 0) {
        f32 *time = AnimPlaying((ANIMPACKET_s *)o->packet, g_unk00934bb0, 1, 1);
        if (time != 0) {
            f32 start = AnimListFrame(o->model, o->anim, 0);
            f32 end = AnimListFrame(o->model, o->anim, 1);
            if (!(start >= 1.0f && end >= 1.0f && start < end)) {
                return 1;
            }
            if (*time >= start && *time <= end) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

// from lb1 gameapi/unk_0065c4a0.cpp
i32 Unk00631f40(char *obj, f32 *out) {
    f32 z;
    out[0] = *(f32 *)(obj + 0x13bc);
    z = *(f32 *)(obj + 0x13c4);
    out[2] = z;
    if (out[0] == 0.0f && z == 0.0f) {
        return 0;
    }
    return 1;
}

extern i32 g_unk00933cec;
extern TERRSURFACE_s LayerTypes[17];

// from lb1 gameapi/unk_0065c4a0.cpp
i32 FUN_00631f90(struct JObj *object) {
    char *obj = (char *)object;
    nuvec_s v;
    if ((*(u8 *)(obj + 0x1fc) & 0x80) != 0 && g_unk00933cec != -1 && *(signed char *)(obj + 0x9c5) == g_unk00933cec) {
        {
            if (*(signed char *)(obj + 0x24f) == 1) {
                v = v000;
                if (g_unk00939a18 != 0 && g_unk00939a18(obj, &v) != 0) {
                    u16 a = (u16)NuAtan2D(v.x, v.z);
                    f32 d = NuFsqrt(v.x * v.x + v.z * v.z);
                    *(f32 *)(obj + 0x13a4) += NuSinApprox(a) * d * *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x58);
                    *(f32 *)(obj + 0x13ac) += NuCosApprox(a) * d * *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x58);
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct AnimInfo006320b0 {
    u8 pad0[0x58 - 0x0];
    f32 speed;
};

struct AnimSet006320b0 {
    char pad0[0x24];
    AnimInfo006320b0 *info;
};

struct Obj006320b0 {
    char pad0[0x50];
    void *model;
    AnimSet006320b0 *anims;
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern i16 g_anim00934b84;

// from lb1 gameapi/unk_0065c4a0.cpp
f32 Obj_GetAnimSpeed(Obj006320b0 *obj) {
    f32 speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->model, g_anim00934b84);
    if (!(speed <= 0.0f)) {
        return speed;
    }
    return (f32)(obj->anims->info->speed * 0.6666666865348816);
}

extern i32 g_unk00ad1db4;
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z);
#define O65_DEBRIS(type)                                                                                                                   \
    AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138), type, *(f32 *)(o + 0x80), *(f32 *)(o + 0x220), *(f32 *)(o + 0x88))
extern i32 g_unk009665f0;
extern i32 g_unk009665f8;
void FUN_0065c900(GameObject_s *o);
extern u32 g_unk00933128;
void FUN_005cf760(char *obj, i32 type, i32 sfx);
extern f32 g_unk00ad1dbc;
void FUN_00439bf0(struct SplashObjView *obj, nuvec_s *pos, i32 flag);
extern i32 (*g_unk00ad1dc0)(char *obj);

struct Obj0065c5e0 {
    u8 gap0[0x60 - 0x0];
    f32 f60;
    u8 gap64[0xa8 - 0x64];
    f32 fa8;
    u8 gapac[0x220 - 0xac];
    f32 f220;
    u8 gap224[0x1488 - 0x224];
    f32 f1488;
    f32 f148c;
    i32 Check();
};

struct Obj0065c570 {
    u8 gap0[0x97c - 0x0];
    f32 f97c;
    u8 pad980[0x9c3 - 0x980];
    char b9c3;
    u8 pad9c4[0x9c6 - 0x9c4];
    void Tick();
};

nuvec_s *FUN_0063a750(struct Unk63a750Obj *attacker, struct Unk63a750Obj *target, f32 unused, f32 gap);
extern u32 g_unk0093312c;
extern i16 g_unk00961a9c;

struct Opp00632100 {
    u32 a, b, c, d;
};

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 angle, i32 a, i32 b, CONTEXTOPPONENT_s *out, u32 flags);
f32 Unk_0065c6a0(char *obj);
extern u32 g_unk00933130;
extern i32 g_unk00ad1db8;
void FUN_0065c720(Obj65c720 *p);
extern i32 g_unk00933c08;
extern i32 g_unk00933c1c;
extern i32 g_unk0096048c;
extern i32 g_unk00933c20;
extern i32 g_unk00960494;
extern i32 g_unk009604c4;
extern i32 g_unk00960578;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void Player_ClearContext(GameObject_s *object, i32 mode);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
void FUN_004c5b50(GameObject_s *obj_, i32 arg);
extern i32 g_unk00aca588;
extern i32 g_unk009665f4;

// from lb1 gameapi/unk_0065c4a0.cpp
// Per w climb/ledge-grab update for a character (the ledge-hang state is
// context g_unk00933cec).

// from lb1 gameapi/unk_0066e490.cpp
void Unk_00632a80(void) {
}

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))
