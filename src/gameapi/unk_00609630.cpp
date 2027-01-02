// gameapi/unk_00609630.cpp: ported from lb1.
#include <new>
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
f32 ForceGlowTime = 0.1f;
f32 ForceGlowHoldDuration = 0.1f;
char *g_unk00937c80 = "GLOW_FORCE_FORCE";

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
    const char *name;
};

Unk0062c340Entry g_unk00937c84Table[34] = {{5, 0, "GLOW_FORCE_FORCEOBJECT"},
                                           {5, 0, "GLOW_FORCE_GAMEOBJECT"},
                                           {1, 0, "GLOW_FORCE_PART"},
                                           {4, 0, "GLOW_FORCE_GIZMOBLOWUP"},
                                           {2, 0, "GLOW_FORCE_GIZMOOBSTACLE"},
                                           {6, 0, "GLOW_THROW_OBJ"},
                                           {1, 1, "GLOW_THROW_BLOWUP"},
                                           {2, 1, "GLOW_THROW_PLUG"},
                                           {3, 1, "GLOW_THROW_NO_TGT"},
                                           {0, 4, "GLOW_PICKUP_BLOWUP"},
                                           {2, 2, "GLOW_PICKUP_PART"},
                                           {4, 2, "GLOW_PLUG_PLAYERITEM"},
                                           {3, 2, "GLOW_PLUG_SUPERCARRY"},
                                           {3, 2, "GLOW_WHIPPICKUP_PLAYERITEM"},
                                           {2, 10, "GLOW_WHIPPICKUP_SUPERCARRY"},
                                           {2, 2, "GLOW_WHIPPICKUP_PART"},
                                           {4, 10, "GLOW_WHIPPER"},
                                           {7, 4, "GLOW_WHIPOBJ_NEAR"},
                                           {1, 4, "GLOW_WHIPOBJ_MID"},
                                           {1, 4, "GLOW_WHIPOBJRUN_FAR"},
                                           {1, 4, "GLOW_WHIPBLOWUP_NEAR"},
                                           {2, 12, "GLOW_WHIPBLOWUP_MID"},
                                           {2, 12, "GLOW_WHIPBLOWUPRUN_FAR"},
                                           {2, 12, "GLOW_WHIP_AIRCRACK"},
                                           {0, 4, "GLOW_WHIPOBJ_SPECIAL"},
                                           {1, 4, "GLOW_BUILDIT"},
                                           {8, 4, "GLOW_LEVER"},
                                           {9, 4, "GLOW_DIG"},
                                           {10, 4, "GLOW_PUZZLE"},
                                           {11, 4, "GLOW_TECHNO"},
                                           {12, 4, "GLOW_ITEM_IN_OUT"},
                                           {0, 4, "GLOW_RAILS_BLOWUP"},
                                           {2, 1, "GLOW_TELEPORT"},
                                           {13, 4}};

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

// from lb1 gameapi/unk_0062bf50.cpp
i32 Unk_00609c40(char *obj) {
    if (*(i32 *)(obj + 0xb4c) != 0 && ((Unk_0062c5b0Entry *)g_unk00937c84Table)[*(u8 *)(obj + 0xb6a)].v[0] == 0) {
        return 1;
    }
    return 0;
}

static nuvec_s *MoveGlowPosition_00609c70(u8 *object) {
    if (((Unk00609670Obj *)object)->target != NULL) {
        switch (((Unk_0062c5b0Entry *)g_unk00937c84Table)[((Unk00609670Obj *)object)->index].v[0]) {
            case 1: {
                u8 *target = (u8 *)FUN_00609670((struct MoveObj *)object);
                if (target != NULL) {
                    return (nuvec_s *)(target + 0x80);
                }
                break;
            }
            case 2: {
                u8 *target = (u8 *)FUN_00609700((Unk00609700Obj *)object);
                if (target != NULL) {
                    return (nuvec_s *)(target + 0x58);
                }
                break;
            }
            case 3: {
                u8 *target = (u8 *)FUN_006097f0((Unk006097f0Obj *)object);
                if (target != NULL) {
                    return (nuvec_s *)(target + 0x10);
                }
                break;
            }
            case 4: {
                u8 *target = (u8 *)FUN_00609780((Unk00609780Obj *)object);
                if (target != NULL) {
                    return (nuvec_s *)(target + 0x30);
                }
                break;
            }
        }
    }
    return NULL;
}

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

// from lb1 gameapi/unk_0062bf20.cpp
i32 FUN_00609e80(Unk00609670Obj *o) {
    if (o->target != 0) {
        switch (((Unk_0062c5b0Entry *)g_unk00937c84Table)[o->index].v[0]) {
            case 1:
                if (FUN_00609670((struct MoveObj *)o)) {
                    return 1;
                }
                break;
            case 2:
                if (FUN_00609700((Unk00609700Obj *)o)) {
                    return 1;
                }
                break;
            case 3:
                if (FUN_006097f0((Unk006097f0Obj *)o)) {
                    return 1;
                }
                break;
            case 4:
                if (FUN_00609780((Unk00609780Obj *)o)) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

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

struct Unk62c8b0Obj {
    u8 pad0[0x1fc - 0x0];
    u8 f1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 f24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 f257; // 0x257
    u8 pad258[0xb4c - 0x258];
    i32 fb64; // 0xb4c
    i32 fb68; // 0xb50
    f32 fb6c; // 0xb54
    f32 fb70; // 0xb58
    f32 fb74; // 0xb5c
    u8 padb60[0xb64 - 0xb60];
    f32 fb7c; // 0xb64
    u8 padb68[0xb6a - 0xb68];
    u8 fb82; // 0xb6a
    u8 fb83; // 0xb6b
};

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

struct Unklb1x0062c310Entry {
    i32 a;      // 0x00
    i32 b;      // 0x04
    char *name; // 0x08
};

extern i32 MiniCutCam;

struct GAMEMESSAGE_s {
    char *text;                                       // 0x00
    char text_buffer[0x78];                           // 0x04
    nuvec_s position_a;                               // 0x7c
    nuvec_s target_position;                          // 0x88
    nuvec_s position;                                 // 0x94
    nuvec_s start_position;                           // 0xa0
    f32 scale_initial;                                // 0xac
    f32 target_scale;                                 // 0xb0
    f32 scale_start;                                  // 0xb4
    f32 scale_current;                                // 0xb8
    f32 elapsed;                                      // 0xbc
    f32 duration;                                     // 0xc0
    f32 c4;                                           // 0xc4
    f32 c8;                                           // 0xc8
    f32 scale_multiplier;                             // 0xcc
    f32 delay;                                        // 0xd0
    f32 clamp;                                        // 0xd4
    u32 flags;                                        // 0xd8
    u32 score;                                        // 0xdc
    u16 rotation_x;                                   // 0xe0
    u16 rotation_y;                                   // 0xe2
    u16 rotation_z;                                   // 0xe4
    u16 icon;                                         // 0xe6
    nuhspecial_s special;                             // 0xe8
    u8 red;                                           // 0xf4
    u8 green;                                         // 0xf5
    u8 blue;                                          // 0xf6
    u8 alpha;                                         // 0xf7
    u8 start_alpha;                                   // 0xf8
    u8 pad_f9;                                        // 0xf9
    u16 rotation_speed;                               // 0xfa
    u8 active;                                        // 0xfc
    u8 has_start;                                     // 0xfd
    u8 expired;                                       // 0xfe
    u8 behind_camera;                                 // 0xff
    u8 alignment;                                     // 0x100
    i8 player_index;                                  // 0x101
    i8 type;                                          // 0x102
    u8 temporary;                                     // 0x103
    void (*delay_fn)(GAMEMESSAGE_s *);                // 0x104
    void (*tick_fn)(GAMEMESSAGE_s *);                 // 0x108
    void (*update_fn)(GAMEMESSAGE_s *);               // 0x10c
    void (*draw_fn)(GAMEMESSAGE_s *, nuvec_s *, f32); // 0x110
    void (*end_fn)(GAMEMESSAGE_s *);                  // 0x114
};

void *AddGameMessage(char *text, nuvec_s *position, f32 scale, nuvec_s *target_position, f32 target_scale, u8 red, u8 green, u8 blue,
                     u32 flags, f32 duration);
void FUN_005d6670(struct GAMEMESSAGE_s *message, nuvec_s *position, f32 scale);

struct Unk62c8b0Rgb {
    u8 r; // 0x00
    u8 g; // 0x01
    u8 b; // 0x02
};

extern Unk62c8b0Rgb g_unk00933dd0[2];
extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a90270;
extern char *txt_UNKNOWN;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *msg);

// from lb1 gameapi/unk_0062bf20.cpp
void FUN_00609f50(GameObject_s *arg) {
    Unk62c8b0Obj *o = (Unk62c8b0Obj *)arg;
    f32 t;
    i32 cur;
    nuvec_s *pos;
    if (o->f257 != 0 || FadeSys.fade != 0.0f) {
        o->fb6c = 0.0f;
        o->fb70 = 0.0f;
        o->fb64 = 0;
        o->fb7c = 0.0f;
        o->fb68 = 0;
        o->fb74 = 0.2f;
        return;
    }
    if (o->fb74 > 0.0f) {
        o->fb74 = o->fb74 - FRAMETIME;
        return;
    }
    if (o->fb64 != 0 && (((struct Unklb1x0062c310Entry *)g_unk00937c84Table)[o->fb82].b & 4)) {
        o->fb6c = 0.0f;
    }
    if (o->fb6c == 0.0f) {
        o->fb64 = o->fb68;
        o->fb82 = o->fb83;
    }
    cur = o->fb64;
    if (cur != 0 && cur == o->fb68) {
        t = ForceGlowTime;
    } else if (o->fb6c == ForceGlowTime && o->fb7c > 0.0f) {
        o->fb7c = o->fb7c - FRAMETIME;
        t = ForceGlowTime;
    } else {
        t = 0.0f;
    }
    if (o->fb6c == o->fb70) {
        o->fb70 = t;
    } else {
        f32 prev = o->fb6c;
        if (o->fb70 < o->fb6c) {
            t = o->fb6c - FRAMETIME * 0.5;
            o->fb6c = t;
            if (t < 0.0f) {
                o->fb6c = 0.0f;
            }
        } else {
            o->fb6c += FRAMETIME;
            if (o->fb70 < o->fb6c) {
                o->fb6c = o->fb70;
            }
        }
        if (o->fb6c == ForceGlowTime && prev != ForceGlowTime) {
            o->fb7c = ForceGlowHoldDuration;
        }
    }
    if (o->fb6c > 0.0f && cur == 0) {
        Unk00609630_Init((struct Unk00609630 *)&arg->glow_position.x);
    }
    if (!(o->f1fc & 0x80)) {
        return;
    }
    if (o->fb6c > 0.0f && o->fb64 != 0 && MiniCutCam == 0 && (((struct Unklb1x0062c310Entry *)g_unk00937c84Table)[o->fb82].b & 0x3) &&
        (pos = MoveGlowPosition_00609c70((u8 *)arg)) != 0) {
        i32 f = ((struct Unklb1x0062c310Entry *)g_unk00937c84Table)[o->fb82].b;
        if (f & 1) {
            GAMEMESSAGE_s *m = (struct GAMEMESSAGE_s *)AddGameMessage("X", pos, 2.0f, 0, 0.0f, 0xff, 0xff, 0xff, 0x10c7, 0.0f);
            if (m != 0) {
                m->draw_fn = FUN_005d6670;
                if (o->f24c == 0 || o->f24c == 1) {
                    m->red = g_unk00933dd0[o->f24c].r;
                    m->green = g_unk00933dd0[o->f24c].g;
                    m->blue = g_unk00933dd0[o->f24c].b;
                }
                m->alpha =
                    (u8)((f32)(u8)(NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 48.0 + 80.0) *
                         (o->fb6c / ForceGlowTime));
            }
        } else if (f & 2) {
            if (o->f1fc & 0x80) {
                if (o->f24c == 0 || o->f24c == 1) {
                    ADDGAMEMSG msg = AddGameMsg_Default;
                    msg.text = g_unk00a90270 ? g_unk00a90270 : txt_UNKNOWN;
                    msg.position = pos;
                    msg.scale = 2.5f;
                    msg.flags = 0x87;
                    msg.b4f = 4;
                    if (((char **)Player)[0] != 0 && (((char **)Player)[0][0x1fc] & 0x80) && ((char **)Player)[1] != 0 &&
                        (((char **)Player)[1][0x1fc] & 0x80)) {
                        msg.b4f = (o->f24c ? 2 : 8) | 4;
                    }
                    msg.red = g_unk00933dd0[o->f24c].r;
                    msg.green = g_unk00933dd0[o->f24c].g;
                    msg.blue = g_unk00933dd0[o->f24c].b;
                    msg.alpha =
                        (u8)((f32)(u8)(NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 48.0 +
                                       80.0) *
                             (o->fb6c / ForceGlowTime));
                    AddGameMsg(&msg);
                }
            }
        }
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
extern FadeSystem FadeSys;
extern f32 FRAMETIME;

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
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    u8 pad19e[0x21c - 0x19e];
    i8 boost_locator; // 0x21c

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x21d

    u8 wheel_pivot;    // 0x21e
    u8 pad21f;         // 0x21f
    u8 phobias;        // 0x220
    u8 chatter_delay;  // 0x221
    i8 security_guard; // 0x222
    u8 layer_count;    // 0x223
};

extern CHARCONTEXTINFO_s *CInfo;
struct NUHGOBJ_EVAL;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
i32 EShadowInfo(void);
extern "C" f32 EShadY;
extern TERRSURFACE_s g_unk009359b8[17];
extern "C" nuvec_s ShadNorm;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

extern "C" u16 temp_xrot;
extern "C" u16 temp_zrot;

// from lb1 gameapi/unk_0062cfe0.cpp
void FUN_0060a530(void) {
    GameObject_s *object = Obj;
    nuvec_s position;
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++, object++) {
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 || object->b257 != 0 ||
            (((CHARACTERDATA *)object->p54)->model_flags & 0x10000) != 0 || object->b15c1 == 0 ||
            ((CHARACTERDATA *)object->p54)->game_character->shadow_locators == 0 || object->b254 == 0 ||
            (CInfo[object->b9db].flags & 0x20000) != 0 || object->shadow_opacity <= 0.0f) {
            continue;
        }
        object->shadow_joint_mask = ((CHARACTERDATA *)object->p54)->game_character->shadow_locators;
        if (((CHARACTERDATA *)object->p54)->game_character->blobshadow_size < 99.0f) {
            object->shadow_radius = ((CHARACTERDATA *)object->p54)->game_character->blobshadow_size;
        } else {
            object->shadow_radius = ((CHARACTERDATA *)object->p54)->collision_radius;
        }
        CHARACTER_SHADOW_PACKET *packet = &(*(CHARACTER_SHADOW_PACKET *)&object->shadows);
        i32 count = 0;
        for (i32 locator = 0; locator < 20; locator++) {
            if (count >= 5) {
                break;
            }
            if ((object->shadow_joint_mask & (1 << locator)) == 0 || ((CHARACTERMODEL_s *)object->p50)->points_of_interest[locator] == 0) {
                continue;
            }
            CHARACTER_SHADOW_RESET_SLOT *slot = &(*(CHARACTER_SHADOW_PACKET *)&object->shadows).shadows[count];
            nuvec_s *locator_position = (nuvec_s *)&(*(numtx_s(*)[20]) & object->locator_mtx)[locator].m30;
            slot->position.x = locator_position->x;
            slot->position.z = locator_position->z;
            if ((object->flags1fc & 0x10) != 0) {
                slot->position.y = object->f21c;
                slot->x_rotation = 0;
                slot->z_rotation = 0;
                slot->opacity = 1.0f;
            } else {
                position = *locator_position;
                f32 height = GameShadow(object, &position, 5.0f, -1);
                slot->position.y = height;
                if (height != 2000000.0) {
                    i32 layer = EShadowInfo();
                    f32 extended_height = EShadY;
                    if (extended_height != 2000000.0 && (u32)layer <= 16 && (g_unk009359b8[layer].flags_14 & 1) != 0) {
                        if (height < extended_height || locator_position->y + (f64)0.075f < height) {
                            slot->position.y = 2000000.0f;
                            height = 2000000.0f;
                        }
                    }
                    if (height != 2000000.0) {
                        slot->opacity = ShadNorm.y;
                        FindAnglesZX(&ShadNorm, NULL, NULL);
                        slot->x_rotation = temp_zrot;
                        slot->z_rotation = temp_xrot;
                    }
                }
            }
            count++;
        }
        for (; count < 5; count++) {
            packet->shadows[count].position.y = 2000000.0f;
        }
    }
}

extern i32 g_unk00937ec4;

extern i32 g_shadowMethod;
struct Unk42e480;
f32 FUN_00429da0(Unk42e480 *o);
extern i32 g_unk00933c68;
extern i32 g_unk00934b74;
extern "C" i32 LEGOACT_FALL;
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);

// from lb1 gameapi/unk_0062cfe0.cpp
void FUN_0060a820(void) {
    if (g_unk00937ec4 == 0 || g_shadowMethod == 2) {
        return;
    }
    GameObject_s *object = Obj;
    nuvec_s position;
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++, object++) {
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 || object->b257 != 0) {
            continue;
        }
        if ((*(u8 *)&object->flags130c & 0x20) != 0 && (CInfo[object->b9db].flags & 0x40000) == 0) {
            continue;
        }
        if ((((struct CHARACTERDATA *)object->p54)->model_flags & 0x10000) != 0 || !(object->shadow_opacity > 0.0f) || object->b254 == 0 ||
            object->shadow_joint_mask == 0 || (object->flags1410 & 0x10000000) != 0 || (CInfo[object->b9db].flags & 0x20000) != 0) {
            continue;
        }
        i32 level_alpha;
        if ((*(u8 *)((u8 *)((struct CHARACTERDATA *)object->p54)->game_character + 0x17e)) < 255) {
            level_alpha = (*(u8 *)((u8 *)((struct CHARACTERDATA *)object->p54)->game_character + 0x17e));
        } else {
            level_alpha = *(u8 *)(*(char **)((char *)WORLD + 0x12c) + 0xa9);
        }
        if (level_alpha <= 0) {
            continue;
        }
        f32 radius = object->shadow_radius;
        if (!(radius > 0.0f)) {
            continue;
        }
        f32 alpha = (f32)level_alpha;
        alpha *= object->shadow_opacity;
        radius *= object->scale;
        radius *= FUN_00429da0((Unk42e480 *)object);
        CHARACTER_SHADOW_RESET_SLOT *slot = &(*(struct CHARACTER_SHADOW_PACKET *)&object->shadows).shadows[0];
        i32 count = 0;
        for (i32 locator = 0; locator < 20; locator++) {
            if (count >= 5) {
                break;
            }
            if ((object->shadow_joint_mask & (1 << locator)) == 0 ||
                ((struct CHARACTERMODEL_s *)object->p50)->points_of_interest[locator] == 0) {
                continue;
            }
            if (slot->position.y != 2000000.0 && slot->opacity > 0.0f) {
                if (slot->position.y <= (*(numtx_s(*)[20]) & object->locator_mtx)[locator].m31 + (f64)0.025f) {
                    position.x = slot->position.x;
                    position.y = slot->position.y + 0.005f;
                    position.z = slot->position.z;
                    FUN_006f5710(&position, radius, (i32)(slot->opacity * alpha), slot->x_rotation, 0, slot->z_rotation);
                }
            }
            count++;
            slot++;
        }
    }
}
