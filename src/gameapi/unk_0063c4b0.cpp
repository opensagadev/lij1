// gameapi/unk_0063c4b0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/numtx_api.h"

struct Unk663db0Entry {
    void *key;
    char pad[0x34];
};

// GLOBAL: LEGOINDY 0x00ad2da8
extern Unk663db0Entry lbl_00ad2da8[4];

#include <string.h>

// FUNCTION: LEGOINDY 0x0063c4b0
void FUN_0063c4b0(void) {
    memset(lbl_00ad2da8, 0, 0xe0);
}
struct nuhspecial_s;

i32 ActionFromName(const char *name);

int NuStrCmp(const char *a, const char *b);

char *NuSpecialGetName(nuhspecial_s *sp);

int NuSpecialExistsFn(nuhspecial_s *sp);
// GLOBAL: LEGOINDY 0x0081e3b1
extern const char g_str0081e3b1[];

struct Unk663930Elem {
    char pad0[4];
    char special[0x1c]; // 0x04
    u16 flags;          // 0x20
    char pad22[6];
};

struct Unk63c4d0Scene {
    char pad0[8];
    u8 count; // 0x08
    char pad9[0x24 - 9];
    Unk663930Elem *elems; // 0x24
};

struct Unk63c4d0Ref {
    char pad0[0x34];
    Unk63c4d0Scene *scene;
};

struct Unk63c4d0Vec {
    u32 x, y, z;
};

struct Unk663930Entry {
    Unk63c4d0Ref *key;   // 0x00
    Unk63c4d0Ref *other; // 0x04
    char pad8[8];
    f32 rangeSqr;     // 0x10
    void *special;    // 0x14
    i32 action0;      // 0x18
    i32 action1;      // 0x1c
    i32 action2;      // 0x20
    u8 b24;           // 0x24
    u8 b25;           // 0x25
    u16 w26;          // 0x26
    u8 b28;           // 0x28
    char pad29[3];    //
    Unk63c4d0Vec off; // 0x2c
};

// FUNCTION: LEGOINDY 0x0063c4d0
void Unk_0063c4d0(Unk63c4d0Ref *key, Unk63c4d0Ref *other, const char *name, const char *a0, const char *a1, const char *a2,
                  Unk63c4d0Vec *off, u16 w, f32 range, u8 b) {
#define T ((Unk663930Entry *)lbl_00ad2da8)
    for (i32 i = 0; i < 4; i++) {
        if (T[i].key == 0) {
            T[i].key = key;
            if (other != 0) {
                T[i].other = other;
                for (i32 j = 0; j < T[i].other->scene->count; j++) {
                    T[i].other->scene->elems[j].flags |= 8;
                }
            }
            T[i].b24 = 1;
            T[i].b25 = 0;
            T[i].b28 = b;
            T[i].action0 = ActionFromName(a0);
            T[i].action1 = ActionFromName(a1);
            T[i].action2 = ActionFromName(a2);
            T[i].w26 = w;
            T[i].off = *off;
            T[i].rangeSqr = range * range;
            Unk63c4d0Scene *scene = T[i].key->scene;
            if (NuStrCmp(name, g_str0081e3b1) != 0) {
                for (i32 j = 0; j < scene->count; j++) {
                    if (NuSpecialExistsFn((nuhspecial_s *)scene->elems[j].special) &&
                        NuStrCmp(NuSpecialGetName((nuhspecial_s *)scene->elems[j].special), name) == 0) {
                        T[i].special = scene->elems[j].special;
                        break;
                    }
                }
            }
            if (T[i].special == 0) {
                T[i].special = scene->elems[0].special;
            }
            return;
        }
    }
#undef T
}

struct Unklb1x_663_ad0Obj {
    char pad0[0x5c];
    nuvec_s pos;
    char pad68[0xa8 - 0x68];
    f32 fa8;
    char padac[0x17c - 0xac];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x1dc - 0x18c];
    f32 f1dc;
    char pad1e0[0x259 - 0x1e0];
    u8 b259;
    char pad25a[0x1524 - 0x25a];
    f32 f1524;
};

struct Unklb1x_663_d70Obj {
    char pad0[0x9db];
    u8 b9db;
};

struct Unk663d70Entry {
    void *key; // 0x00
    char pad4[4];
    Unklb1x_663_d70Obj *owner; // 0x08
    f32 fc;                    // 0x0c
    char pad10[0x24 - 0x10];
    u8 b24; // 0x24
    char pad25[0x38 - 0x25];
};

// FUNCTION: LEGOINDY 0x0063c950
Unk663db0Entry *FUN_0063c950(void *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_00ad2da8[i].key == key) {
                return &lbl_00ad2da8[i];
            }
        }
    }
    return 0;
}

struct Unk663df0Entry {
    char pad0[8];
    void *key;
    char pad[0x2c];
};
struct GameObject_s;

// FUNCTION: LEGOINDY 0x0063c990
Unk663db0Entry *RideObject_FindByObj(GameObject_s *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (((Unk663df0Entry *)lbl_00ad2da8)[i].key == key) {
                return &lbl_00ad2da8[i];
            }
        }
    }
    return 0;
}

struct Unk63c9d0Id {
    short pad0;
    unsigned short val;
};

struct Unk63c9d0Node {
    Unk63c9d0Node *next;
    char pad4[0x20];
    Unk63c9d0Id *id;
};

struct Unk63c9d0Mid {
    char pad0[0x24];
    Unk63c9d0Node *list;
};

struct Unk63c9d0Ref {
    char pad0[0x34];
    Unk63c9d0Mid *mid;
};

struct Unk663e30Ent {
    Unk63c9d0Ref *ref;
    char pad4[4];
    int f8;
    char padc[0x18];
    char f24;
    char f25;
    char pad26[0x12];
};

struct Unk63c9d0Obj {
    char pad0[0x24a];
    unsigned short id;
};

// FUNCTION: LEGOINDY 0x0063c9d0
Unk663db0Entry *RideObject_FindAvailable(Unk63c9d0Obj *obj, int flag) {
    int i;
    for (i = 0; i < 4; i++) {
#define E ((Unk663e30Ent *)lbl_00ad2da8)[i]
        if (E.ref && E.f24 == 1 && E.f8 == 0) {
            Unk63c9d0Node *n = E.ref->mid->list;
            if (n) {
                unsigned short id = obj->id;
                do {
                    if ((short)id != -1 && id == n->id->val) {
                        if (flag == 0 || E.f25 != 0) {
                            return &lbl_00ad2da8[i];
                        }
                    }
                    n = n->next;
                } while (n);
            }
        }
    }
    return 0;
}

struct Unk63d4c0Mtx {
    char pad0[0x30];
    f32 x, y, z;
};

struct Unk664920Ent {
    char pad0[0x10];
    f32 radius;
    void *special;
    char pad18[0x2c - 0x18];
    nuvec_s off;
};

struct Unk63d4c0Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x1fc - 0x8c];
    unsigned int flags;
};

// GLOBAL: LEGOINDY 0x009955f8
extern int MiniCutCam;

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct Entlb1x00663ec0 {
    void *key;
    char pad4[4];
    void *owner;
    char pad0c[0x14 - 0xc];
    void *special;
    char pad18[0x2c - 0x18];
    nuvec_s off;
};

struct Objlb1x00663ec0 {
    char pad0[0x5c];
    nuvec_s p5c;
    char pad68[0x80 - 0x68];
    nuvec_s p80;
    char pad8c[0x98c - 0x8c];
    f32 f98c;
    char pad990[0x9bc - 0x990];
    void *f9bc;
    char pad9c0[0x9d9 - 0x9c0];
    u8 b9d9;
    char pad9da;
    char b9db;
    char pad9dc[0x1608 - 0x9dc];
    nuvec_s p1608;
};
struct GIZMOSYS_s;
struct AISYS_s;
struct numtx_s;
struct nuhspecial_s;

struct Unk663fb0Anim {
    char pad0[0x4c];
    f32 f4c;
};

struct Unklb1x_663_fb0Obst {
    char pad0[0x34];

    struct {
        char pad0[0x18];
        i32 f18;
    } *p34;
};

struct Unklb1x_663_fb0Pad {
    char pad0[4];
    u32 f4;
    u32 f8;
};

struct Unklb1x_663_fb0Plr {
    char pad0[0x24a];
    u16 id;
    char pad24c[0x278 - 0x24c];
    i64 mask;
};

struct Unk663fb0Ent {
    Unk63c9d0Ref *ref;
    Unklb1x_663_fb0Obst *obst;
    struct Unklb1x_663_fb0Obj *owner;
    char pad0c[4];
    f32 radius;
    void *special;
    i32 anim18;
    i32 anim1c;
    i32 anim20;
    u8 b24;
    u8 b25;
    i16 rot26;
    u8 b28;
    char pad29[3];
    nuvec_s off;
    char pad38[0x38 - 0x38];
};

struct Unklb1x_663_fb0Obj {
    char pad0[0x5c];
    nuvec_s p5c;
    char pad68[0x80 - 0x68];
    nuvec_s pos;
    char pad8c[0xa8 - 0x8c];
    f32 fa8;
    char padac[0x1fc - 0xac];
    u32 flags1fc;
    char pad200[0x24c - 0x200];
    i8 b24c;
    char pad24d[0x98c - 0x24d];
    f32 f98c;
    char pad990[0x9bc - 0x990];
    void *f9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x1098 - 0x9dc];
    char mtx1098[0x30];
    nuvec_s p10c8;
    char pad10d4[0x112c - 0x10d4];
    Unklb1x_663_fb0Pad *pad;
    char pad1130[0x1418 - 0x1130];
    u32 flags1418;
    char pad141c[0x1524 - 0x141c];
    f32 f1524;
    f32 f1528;
    char pad152c[0x15b0 - 0x152c];
    i16 s15b0;
    char pad15b2[0x15c2 - 0x15b2];
    u8 b15c2;
};

struct Unklb1x_663_fb0World {
    char pad0[0x2b0c];
    GIZMOSYS_s *gizmoSys2b0c;
    char pad2b10[0x2bf8 - 0x2b10];
    AISYS_s *aiSys2bf8;
};
struct GameObject_s;

// FUNCTION: LEGOINDY 0x0063d4c0
int FUN_0063d4c0(void *unused, Unk63c9d0Obj *o) {
    Unk63d4c0Obj *obj = (Unk63d4c0Obj *)o;
    f32 d;
    Unk664920Ent *e = (Unk664920Ent *)RideObject_FindAvailable(o, 1);
    if ((obj->flags & 0x80) && e && MiniCutCam == 0) {
        Unk63d4c0Mtx *m = (Unk63d4c0Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        nuvec_s v;
        nuvec_s dd;
        v.x = m->x + e->off.x;
        v.y = m->y + e->off.y;
        v.z = m->z + e->off.z;
        d = NuVecDistSqr(&v, &obj->pos, &dd);
        if (d < e->radius) {
            return 1;
        }
    }
    return 0;
}
