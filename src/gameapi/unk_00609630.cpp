// gameapi/unk_00609630.cpp: ported from lb1.
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/legogame/worldinfo_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Unklb1x0062bf50 {
    unsigned char pad[0xb68];
    int field_b68;
};

struct Unk00609630 {
    char pad0[0xc];
    i32 c;
    i32 d;
    f32 f14;
    f32 f18;
    f32 f1c;
    char pad20[4];
    f32 f24;
};

f32 Unk_InlineUser_00609570(i32 angle) {
    return NuSinApprox(angle);
}

void Unk00609630_Init(Unk00609630 *p) {
    p->f14 = 0.0f;
    p->f18 = 0.0f;
    p->c = 0;
    p->f24 = 0.0f;
    p->d = 0;
    p->f1c = 0.2f;
}

struct Unk00609660 {
    u8 pad0[0xb50 - 0x0];
    int field_b68;
};

// from lb1 gameapi/unk_00609660.cpp
bool IsUnk0062bf50Clear(Unk00609660 *p, i32 item) {
    return p->field_b68 == 0;
}

struct Unk00609670Target {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x257 - 0x200];
    u8 b257;
    u8 pad258[0x14a8 - 0x258];
    f32 f14a8;
};

struct Unk00609670Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609670Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

struct Unk_0062c5b0Entry {
    i32 v[3];
};

struct Unk0062c340Entry {
    i32 a;
    i32 b;
    i32 c;
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
struct MoveGlowTarget *FUN_00609670(struct MoveObj *object) {
    Unk00609670Obj *o = (Unk00609670Obj *)object;
    Unk00609670Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 1) {
        if ((t->flags & 1) && (t->flags & 0x1000) && t->b257 == 0 && !(t->f14a8 > 0.0f)) {
            return (struct MoveGlowTarget *)t;
        }
        o->fb6c = 0.0f;
        o->target = 0;
        o->fb70 = 0.0f;
        o->fb68 = 0;
        o->fb7c = 0.0f;
        o->fb74 = 0.2f;
    }
    return 0;
}

struct Unk00609700Target {
    char pad0[0xa0];
    u32 flags;
};

struct Unk00609700Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609700Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609700Target *FUN_00609700(Unk00609700Obj *o) {
    Unk00609700Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 2) {
        u32 f = t->flags;
        if ((f & 1) != 0 || (f & 0x4000) == 0 || (f & 0x800000) == 0 || (f & 0x20000000) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk00609780Target {
    char pad0[0x148];
    u32 flags;
};

struct Unk00609780Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609780Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609780Target *FUN_00609780(Unk00609780Obj *o) {
    Unk00609780Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 4) {
        u32 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk006097f0Target {
    char pad0[0x26];
    u8 flags;
    char pad27[5];
    u16 f2c;
};

struct Unk006097f0Obj {
    u8 pad0[0xb4c - 0x0];
    Unk006097f0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
Unk006097f0Target *FUN_006097f0(Unk006097f0Obj *o) {
    Unk006097f0Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 3) {
        u8 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0 || t->f2c != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk00609860Target {
    char pad0[0x6f];
    u8 flags;
};

struct Unk00609860Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609860Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609860Target *FUN_00609860(Unk00609860Obj *o) {
    Unk00609860Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 7) {
        u8 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0 || (f & 0xc) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk006098d0Target {
    u8 pad0[0x6d - 0x0];
    u8 f6d;
    u8 pad6e[0x7a - 0x6e];
    u16 flags;
};

struct Unk006098d0Obj {
    u8 pad0[0xb4c - 0x0];
    Unk006098d0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];
extern "C" i32 LEGOCONTEXT_BUILDIT;
extern "C" i32 PLAYERCOUNT;

struct Unk006098d0Player {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x257 - 0x200];
    u8 b257;
    u8 pad258[0x9a8 - 0x258];
    Unk006098d0Target *p9a8;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 b9c5;
    u8 pad9c6[0x14a8 - 0x9c6];
    f32 f14a8;
};

extern "C" GameObject_s *Player[8];

// from lb1 gameapi/unk_0062bf50.cpp
struct GIZBUILDIT_s *FUN_006098d0(Unk006098d0Obj *o) {
    if (o->target && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 8) {
        Unk006098d0Target *r = o->target;
        if ((r->flags & 1) && (r->flags & 2) && r->f6d == 0) {
            i32 b = LEGOCONTEXT_BUILDIT;
            if (b != -1) {
                i32 n = PLAYERCOUNT;
                for (i32 i = 0; i < n; i++) {
                    Unk006098d0Player *p = (Unk006098d0Player *)Player[i];
                    if (p != 0 && (p->flags & 1) && (p->flags & 0x1000) && p->b257 == 0 && !(p->f14a8 > 0.0f) && p->b9c5 == b &&
                        p->p9a8 == r) {
                        r = 0;
                        break;
                    }
                }
            }
            return (struct GIZBUILDIT_s *)r;
        }
        o->target = 0;
        o->fb6c = 0.0f;
        o->fb68 = 0;
        o->fb70 = 0.0f;
        o->fb7c = 0.0f;
        o->fb74 = 0.2f;
    }
    return 0;
}

struct Unk006099d0Target {
    char pad0[0x78];
    f32 f78;
    char pad7c[0x18];
    u16 flags;
};

struct Unk006099d0 {
    u8 pad0[0xb4c - 0x0];
    Unk006099d0Target *target;
    i32 f68;
    f32 f6c;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7c;
    u8 padb68[0xb6a - 0xb68];
    u8 idx;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
struct LEVER_s *Unk006099d0_Func(Unk006099d0 *p) {
    Unk006099d0Target *t = p->target;
    f32 zero = 0.0f;
    if (t != 0 && g_unk00937c84Table[p->idx].a == 9) {
        u16 fl = t->flags;
        if ((fl & 0x80) && (fl & 0x10) != 0 && (fl & 3) == 0 && t->f78 == zero) {
            return (struct LEVER_s *)t;
        }
        p->f6c = zero;
        p->target = 0;
        p->f70 = zero;
        p->f68 = 0;
        p->f7c = zero;
        p->f74 = 0.2f;
    }
    return 0;
}

struct Unk00609a50Target_609a50 {
    char pad0[0x3c];
    i32 f3c;
    i32 f40;
    char pad44[0x2c];
    u16 f70;
    char pad72[0x2a];
    u32 flags;
};

struct Unk00609a50Obj_609a50 {
    u8 gap0[0xb4c - 0x0];
    Unk00609a50Target_609a50 *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    f32 fb78;
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];
i32 GizDig_ObjAnimComplete(struct DigUserView_s *obj);

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609a50Target_609a50 *FUN_00609a50(Unk00609a50Obj_609a50 *o) {
    Unk00609a50Target_609a50 *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 0xa) {
        u32 f = t->flags;
        if ((f & 1) && (f & 2) && t->f70 == 0 && t->f3c == 0 && t->f40 == 0 && GizDig_ObjAnimComplete((struct DigUserView_s *)t) == 0) {
            return t;
        }
        o->target = 0;
        o->fb6c = 0.0f;
        o->fb68 = 0;
        o->fb70 = 0.0f;
        o->fb7c = 0.0f;
        o->fb74 = 0.2f;
    }
    return 0;
}

struct Unk00609a50Target {
    char pad0[0x3c];
    i32 f3c;
    i32 f40;
    char pad44[0x2c];
    u16 f70;
    char pad72[0x2a];
    u32 flags;
};

struct Unk00609a50Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609a50Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    f32 fb78;
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];
i32 GizDig_ObjAnimComplete(struct DigUserView_s *obj);

struct Unk00609ae0Target {
    char pad0[0x54];
    u16 flags;
};

struct Unk00609ae0Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609ae0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609ae0Target *FUN_00609ae0(Unk00609ae0Obj *o) {
    Unk00609ae0Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 0xb) {
        u16 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0 || (f & 4) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk00609b50Target {
    u8 pad0[0x87 - 0x0];
    u8 flags;
};

struct Unk00609b50Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609b50Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];
i32 Unk5a7b30(struct Unk5a7b30Obj *obj);

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609b50Target *FUN_00609b50(Unk00609b50Obj *o) {
    Unk00609b50Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 0xc) {
        u8 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0 || Unk5a7b30((struct Unk5a7b30Obj *)t) == 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk00609bd0Target {
    char pad0[0xb0];
    u8 flags;
};

struct Unk00609bd0Obj {
    u8 pad0[0xb4c - 0x0];
    Unk00609bd0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 index;
    u8 padb6b[0xb6c - 0xb6b];
};

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
Unk00609bd0Target *FUN_00609bd0(Unk00609bd0Obj *o) {
    Unk00609bd0Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0] == 0xd) {
        u8 f = t->flags;
        if ((f & 2) == 0 || (f & 4) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

extern Unk0062c340Entry g_unk00937c84Table[39];

// from lb1 gameapi/unk_0062bf50.cpp
i32 Unk_00609c40(char *obj) {
    if (*(i32 *)(obj + 0xb4c) != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[*(u8 *)(obj + 0xb6a)].v[0] == 0) {
        return 1;
    }
    return 0;
}

extern Unk0062c340Entry g_unk00937c84Table[39];
struct PLAYERITEMTYPE_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);
extern "C" i32 TerrainPlatId(void);

// from lb1 gameapi/unk_0062bf50.cpp
static int FUN_00609d00(int target, int idx, char *obj) {
    f32 scale = 1.0f;
    i32 plat = -1;
    char *t = (char *)target;
    nuvec_s *p = 0;
    switch (((Unk_0062c5b0Entry *)g_unk00937c84Table)[idx].v[0]) {
        case 1:
            if (t == 0) {
                return 1;
            }
            p = (nuvec_s *)(t + 0x80);
            break;
        case 2:
            if (t == 0) {
                return 1;
            }
            if (*(u8 *)(t + 0x120) & 1) {
                return 1;
            }
            plat = *(i16 *)(t + 0x10e);
            p = (nuvec_s *)(t + 0x58);
            {
                char *item = *(char **)(t + 0xb0);
                if (item != 0) {
                    u8 ix = *(u8 *)(item + 0x106);
                    if (ix != 0xff) {
                        char *type = (char *)PlayerItemType_FindFromIx((i8)ix);
                        if (type != 0 && (*(u64 *)(type + 0x30) & 0x80)) {
                            scale = 0.8f;
                        }
                    }
                }
            }
            break;
        case 3:
            if (t == 0) {
                return 1;
            }
            p = (nuvec_s *)(t + 0x10);
            break;
        case 4:
            if (t == 0) {
                return 1;
            }
            p = (nuvec_s *)(t + 0x30);
            break;
        default:
            return 1;
    }
    if (p == 0) {
        return 1;
    }
    nuvec_s a;
    nuvec_s d;
    a.x = *(f32 *)(obj + 0x80);
    a.y = (*(f32 *)(obj + 0x194) + *(f32 *)(obj + 0x84)) * 0.5;
    a.z = *(f32 *)(obj + 0x88);
    NuVecSub(&d, p, &a);
    if (scale < 1.0f) {
        NuVecScale(&d, &d, scale);
    }
    if (NewRayCastScaleYMask(&a, &d, 0.0f, 1.0f, 0, 0x1f) == 0) {
        return 1;
    }
    if (plat == -1 || TerrainPlatId() != plat) {
        return 0;
    }
    return 1;
}

int Unk_InlineUser_00609d00(int target, int idx, char *obj) {
    return FUN_00609d00(target, idx, obj);
}

int FUN_0062c690(int target, int idx, char *obj);

// from lb1 gameapi/unk_0062bf50.cpp
void FUN_00609ef0(char *obj, int a, int b) {
    if (a != 0 && *(int *)(obj + 0xb50) == 0) {
        if ((((Unk_0062c5b0Entry *)g_unk00937c84Table)[b].v[1] & 8) && *(unsigned char *)(obj + 0x24c) != 0xff) {
            if (FUN_00609d00(a, b, obj) == 0) {
                return;
            }
        }
        *(int *)(obj + 0xb50) = a;
        *(char *)(obj + 0xb6b) = (char)b;
    }
}

struct Unk62c8e0Obj {
    u8 gap0[0x1fc - 0x0];
    u8 f1fc;
    u8 gap1fd[0x24c - 0x1fd];
    i8 f24c;
    u8 gap24d[0x257 - 0x24d];
    u8 f257;
    u8 gap258[0xb4c - 0x258];
    i32 fb64;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c;
    u8 padb68[0xb6a - 0xb68];
    u8 fb82;
    u8 fb83;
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
extern f32 FRAMETIME;
extern f32 ForceGlowTime;
extern f32 ForceGlowHoldDuration;

struct Unk0062bf20 {
    char pad0[0xc];
    i32 c;
    i32 d;
    f32 f14;
    f32 f18;
    f32 f1c;
    char pad20[4];
    f32 f24;
};

void Unk00609630_Init(Unk0062bf20 *p);
extern i32 MiniCutCam;
char *FUN_0062c5e0(char *obj);

struct Unk62c8e0Msg {
    char pad0[0xf4];
    u8 fF4;
    u8 fF5;
    u8 fF6;
    u8 fF7;
    char padf8[0x100 - 0xf8];
    u8 f100;
    char pad101[0x110 - 0x101];
    void (*fn110)(void *);
};

void *AddGameMessage(char *text, nuvec_s *position, f32 scale, nuvec_s *target_position, f32 target_scale, u8 red, u8 green, u8 blue,
                     u32 flags, f32 duration);
void FUN_005f25e0(struct Unk005f25e0Msg *message, nuvec_s *position, f32 scale);

struct Unk62c8e0Rgb {
    u8 r;
    u8 g;
    u8 b;
};

extern Unk62c8e0Rgb g_unk00960694[2];
extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a95800;
extern char *txt_UNKNOWN;
struct GAMEMESSAGE_s;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *msg);

struct Unk62c8e0Cam {
    char pad0[0xb8];
    f32 fb8;
};

struct Unk62c8e0World {
    char pad0[0x130];
    Unk62c8e0Cam *cam;
};

extern f32 AreaPickupScale;
extern f32 g_unk00960c94;
void FUN_005d4220(struct FancyView_005d4480 *v, nuvec_s *pos, f32 scale);

void FUN_00609f50(char *arg);

typedef struct MISSIONDATA_s MISSIONDATA;

typedef struct MISSIONSYS_s {
    int unk0;                      // 0x00
    MISSIONDATA *mission;          // 0x04
    unsigned char timer[0x1d - 8]; // 0x08 TIMER_s
    unsigned char active;          // 0x1d
    unsigned char flags;           // 0x1e (bit 0 = pickups, saga-pc missions.h)
    unsigned char party_count;     // 0x1f
    i16 party[1];                  // 0x20 characters required
} MISSIONSYS;

struct SHADOWMTL_s {
    u8 pad0[0x40];
    u32 filter_mode : 4; // 0x40
    u32 alpha_mode : 2;
    u32 attrib6 : 2;
    u32 attrib8 : 2;
    u32 attrib10 : 2;
    u32 attrib12 : 2;
    u32 z_mode : 2;
    u32 attrib16 : 2;
    u32 attrib18 : 1;
    u32 attrib19 : 1;
    u32 attrib20 : 3;
    u32 attrib23 : 9;
    u8 pad44[0x54 - 0x44];
    f32 f54; // 0x54
    f32 f58; // 0x58
    f32 f5c; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 f70; // 0x70
    u16 tid; // 0x74
    u16 w76; // 0x76
    u8 pad78[0x270 - 0x78];
    u32 flags270; // 0x270
};

struct Unklb1x0062c0f0Target {
    char pad0[0x148];
    u32 flags;
};

struct Unklb1x0062c0f0Obj {
    char pad0[0xb64];
    Unklb1x0062c0f0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c070Inner {
    char pad0[0x18];
    i32 v18;
};

struct Unklb1x0062c070Target {
    char pad0[0x34];
    Unklb1x0062c070Inner *inner;
    char pad38[0xc8 - 0x38];
    u32 flags;
};

struct Unklb1x0062c070Obj {
    char pad0[0xb64];
    Unklb1x0062c070Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062bff0Target {
    char pad0[0xa0];
    u32 flags;
};

struct Unklb1x0062bff0Obj {
    char pad0[0xb64];
    Unklb1x0062bff0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062bf60Target {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x1544 - 0x258];
    f32 f1544;
};

struct Unklb1x0062bf60Obj {
    char pad0[0xb64];
    Unklb1x0062bf60Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c540Target {
    char pad0[0xb0];
    u8 flags;
};

struct Unklb1x0062c540Obj {
    char pad0[0xb64];
    Unklb1x0062c540Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c1d0Target {
    char pad0[0x6f];
    u8 flags;
};

struct Unklb1x0062c1d0Obj {
    char pad0[0xb64];
    Unklb1x0062c1d0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c450Target {
    char pad0[0x54];
    u16 flags;
};

struct Unklb1x0062c450Obj {
    char pad0[0xb64];
    Unklb1x0062c450Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c340Target {
    char pad0[0x78];
    f32 f78;
    char pad7c[0x18];
    u16 flags;
};

struct Unklb1x0062c340 {
    char pad0[0xb64];
    Unklb1x0062c340Target *target;
    i32 f68;
    f32 f6c;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7c;
    char pad80[2];
    u8 idx;
};

struct Unklb1x0062c240Target {
    char pad0[0x71];
    u8 f71;
    char pad72[0xc];
    u16 flags;
};

struct Unklb1x0062c240Obj {
    char pad0[0xb64];
    Unklb1x0062c240Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c240Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x57];
    u8 b257;
    char pad258[0x764];
    Unklb1x0062c240Target *p9bc;
    char pad9c0[0x1b];
    i8 b9db;
    char pad9dc[0xb68];
    f32 f1544;
};

struct Unklb1x0062c3c0Target {
    char pad0[0x3c];
    i32 f3c;
    i32 f40;
    char pad44[0x2c];
    u16 f70;
    char pad72[0x2a];
    u32 flags;
};

struct Unklb1x0062c3c0Obj {
    char pad0[0xb64];
    Unklb1x0062c3c0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    f32 fb78;
    f32 fb7c;
    char pad80[2];
    u8 index;
};

struct Unklb1x0062c160Target {
    char pad0[0x26];
    u8 flags;
    char pad27[5];
    u16 f2c;
};

struct Unklb1x0062c160Obj {
    char pad0[0xb64];
    Unklb1x0062c160Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c4c0Target {
    char pad0[0x8b];
    u8 flags;
};

struct Unklb1x0062c4c0Obj {
    char pad0[0xb64];
    Unklb1x0062c4c0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x_62c_8e0Obj {
    char pad0[0x1fc];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    i8 f24c;
    char pad24d[0x257 - 0x24d];
    u8 f257;
    char pad258[0xb64 - 0x258];
    i32 fb64;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 fb82;
    u8 fb83;
};

struct Unklb1x_62c_8e0Msg {
    char pad0[0xf4];
    u8 fF4;
    u8 fF5;
    u8 fF6;
    u8 fF7;
    char padf8[0x100 - 0xf8];
    u8 f100;
    char pad101[0x110 - 0x101];
    void (*fn110)(void *);
};

struct Unklb1x_62c_8e0World {
    char pad0[0x130];
    Unk62c8e0Cam *cam;
};

struct Unklb1x_62c_8e0Rgb {
    u8 r;
    u8 g;
    u8 b;
};

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVEC position;                          // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

// from saga-pc legoapi/charshadows.cpp

// from lb1 gameapi/unk_00609630.cpp
static __declspec(noinline) void Unk_0060a4f0(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_0060a4f0(f32 *v, f32 a) {
    Unk_0060a4f0(v, a, a, a, a);
}

void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet) {
    packet->shadows[0].position.y = 2000000.0f;
    packet->shadows[1].position.y = 2000000.0f;
    packet->shadows[2].position.y = 2000000.0f;
    packet->shadows[3].position.y = 2000000.0f;
    packet->shadows[4].position.y = 2000000.0f;
}

struct Unk0062d160Data {
    u8 pad0[0xc8 - 0x0];
    f32 shadow_radius; // 0xc8
    u8 padcc[0xe4 - 0xcc];
    u32 flags; // 0xe4
    u8 pade8[0x124 - 0xe8];
    i32 shadow_locators; // 0x124
    u8 pad128[0x18a - 0x128];
    u8 blob_shadow_alpha; // 0x18a
    u8 pad18b[0x18c - 0x18b];
};

struct Unk0062d160Char {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    Unk0062d160Data *game_character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
};

struct Unklb1x0062d160Model {
    u8 pad0[0x14];
    void *points_of_interest[20]; // 0x14
};

struct Unklb1x0062d160Matrix {
    u8 pad0[0x30];
    nuvec_s translation; // 0x30
    u8 pad3c[4];
};

// view of GameObject_s (0x1648 bytes)
struct Unklb1x0062d160Obj {
    u8 pad0[0x50];
    Unklb1x0062d160Model *character_model; // 0x50
    Unk0062d160Char *character_data;       // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s position; // 0x80
    u8 pad8c[0xa8 - 0x8c];
    f32 origin_scale; // 0xa8
    u8 padac[0x1e0 - 0xac];
    f32 height; // 0x1e0
    u8 pad1e4[0x1fc - 0x1e4];
    u32 flags; // 0x1fc
    u8 pad200[0x21c - 0x200];
    f32 floor_height; // 0x21c
    u8 pad220[0x254 - 0x220];
    u8 use_model_origin; // 0x254
    u8 pad255[2];
    u8 dead; // 0x257
    u8 pad258[0x8c8 - 0x258];
    CHARACTER_SHADOW_PACKET shadows; // 0x8c8
    u8 pad92c[0x9db - 0x92c];
    i8 context; // 0x9db
    u8 pad9dc[0xb98 - 0x9dc];
    Unklb1x0062d160Matrix locator_matrices[20]; // 0xb98
    u8 pad1098[0x130c - 0x1098];
    u8 flags_130c; // 0x130c
    u8 pad130d[0x1410 - 0x130d];
    u32 flags_1410; // 0x1410
    u8 pad1414[0x1450 - 0x1414];
    f32 floor_shadow_opacity; // 0x1450
    u8 pad1454[0x1554 - 0x1454];
    f32 shadow_opacity; // 0x1554
    f32 shadow_radius;  // 0x1558
    u8 pad155c[0x1594 - 0x155c];
    i32 shadow_joint_mask; // 0x1594
    u8 pad1598[0x15a2 - 0x1598];
    u16 floor_x_rotation; // 0x15a2
    u16 floor_z_rotation; // 0x15a4
    u8 pad15a6[0x15c1 - 0x15a6];
    u8 model_draw_result; // 0x15c1
    u8 pad15c2[0x1648 - 0x15c2];
};

void Unk_0060aab0(char *unused) {
}

struct MISSIONDATA_s { // saga-pc legoapi/world/mission.h
    i16 find_character;
};

struct UnkMissionEntry {
    char pad[0x10];
    u16 time;
    char pad2[6];
};

struct UnkMissionSysView {
    UnkMissionEntry *missions;
    char pad[0x18];
    u8 count;
};

struct UnkMissionSave {
    f32 best_times[20];
    u8 completed[1];
};
