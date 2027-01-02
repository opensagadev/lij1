// gameapi/unk_0060ce20.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern i32 g_unk00ad0eb0;

struct Unk636f40V3 {
    u32 x, y, z;
};

struct Unk006370f0Ent {
    u32 x, y, z;
    f32 r, r2;
};

extern Unk006370f0Ent g_unk00ad0a70[16];
struct AIVec;

class bugThing {
  public:
    void BugPitAddLight(AIVec &at, f32 radius, f32 light);
};

struct Unk636f40Aux {
    char pad0[0x30];
    bugThing bugs;
};

struct Unk636f40World {
    u8 gap0[0x5220 - 0x0];
    Unk636f40Aux *aux;
};

struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct Entry006663a0 *GizFlock_AddDynamicAntinodeSphere(struct Owner006663a0 *o, struct Entry006663a0 *src, f32 val);

struct __declspec(align(16)) Unk636f40V4 {
    f32 x, y, z, w;
};

struct TIMER_s {
    union {
        struct {
            f32 time_elapsed;
            f32 last_time_elapsed;
            f32 time_elapsed_mod_seconds;
        };

        nuvec_s elapsed_components;
    };

    i32 update_count;
};
extern struct TIMER_s g_unk00a90ca8;

// from lb1 gameapi/unk_00636e70.cpp
void FUN_0060cd40(f32 *pos, f32 r) {
    if (pos != 0) {
        if (g_unk00ad0eb0 < 16) {
            i32 i = g_unk00ad0eb0;
            Unk636f40V3 *temp2 = (Unk636f40V3 *)&g_unk00ad0a70[i];

            *temp2 = *(Unk636f40V3 *)pos;
            g_unk00ad0a70[i].r = r;
            f32 r2 = r * r;
            g_unk00ad0eb0 = i + 1;
            g_unk00ad0a70[i].r2 = r2;
        }
        Unk636f40World *w = (Unk636f40World *)WorldInfo_CurrentlyActive();
        if (w != 0) {
            GizFlock_AddDynamicAntinodeSphere((struct Owner006663a0 *)w, (struct Entry006663a0 *)pos, r);
        }
        Unk636f40Aux *a = w->aux;
        if (a != 0) {
            Unk636f40V3 t = *(Unk636f40V3 *)pos;
            nuvec_s f;
            f.x = *(f32 *)&t.x;
            f.y = *(f32 *)&t.y;
            Unk636f40V4 v;
            v.x = f.x;
            f.z = *(f32 *)&t.z;
            v.y = f.y;
            v.z = f.z;
            v.w = 1.0f;
            a->bugs.BugPitAddLight(*(AIVec *)&v, r, g_unk00a90ca8.time_elapsed);
        }
    }
}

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

extern Unk00637020Entry g_unk00ad0bb0[32];
extern i32 g_unk00ad0eb4;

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
    char pad0[0x1c6];
    u8 b1c6;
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
    char pad250[0x137c - 0x250];
    u32 flags137c;
};

extern u32 g_unk009359cc[][7];

static i32 Unk_0060ce80(Unk0060ce80Obj *o) {
    if (!(o->flags137c & 0x40)) {
        u8 b = o->mid54->info24->b1c6;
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

extern u32 ClimbTypes[][7];
extern i32 g_unk009369d4;

extern "C" void Hint_SetComplete(i32 id);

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
                        (ClimbTypes[*(i8 *)((char *)o + 0x251)][0] & 0x80000)) {
                        Hint_SetComplete(g_unk009369d4);
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

struct Unk0060cfb0 {
    u8 gap0[0x24d - 0x0];
    u8 flag;
    u8 gap24e[0x9ba - 0x24e];
    i16 result;
    u8 pad9bc[0x1114 - 0x9bc];
    Unk006371b0Aux *aux;
    void Update();
};

extern i16 g_unk00934b54;
extern i16 g_unk00934b50;
extern "C" i16 LEGOACT_FALL;

// from lb1 gameapi/unk_00636e70.cpp
void Unk0060cfb0::Update() {
    if (flag) {
        if (aux->value > 0.0f) {
            result = g_unk00934b54;
        } else {
            result = g_unk00934b50;
        }
    } else {
        result = LEGOACT_FALL;
    }
}

struct Unk637200Info {
    u8 pad0[0x166 - 0x0];
    i16 sfx; // 0x166
    u8 pad168[0x1c6 - 0x168];
    u8 mask; // 0x1c6
    u8 pad1c7[0x1c8 - 0x1c7];
};

struct Unk637200Mid {
    char pad0[0x24];
    Unk637200Info *info; // 0x24
};

struct Unk637200Obj {
    u8 pad0[0x54 - 0x0];
    Unk637200Mid *mid;
    u8 pad58[0x80 - 0x58];
    f32 x80;
    f32 y84;
    f32 z88;
    u8 pad8c[0x194 - 0x8c];
    f32 f194;
    u8 pad198[0x9c5 - 0x198];
    signed char slot;
};

extern i32 g_unk00933cd0;

struct Unk00637080Info {
    u8 gap0[0x1c6 - 0x0];
    u8 b1c6;
};

struct Unk00637080Mid {
    char pad0[0x24];
    Unk00637080Info *info24;
};

struct Unk00637080Obj {
    u8 gap0[0x54 - 0x0];
    Unk00637080Mid *mid54;
    u8 gap58[0x24f - 0x58];
    i8 b24f;
    u8 gap250[0x137c - 0x250];
    u32 flags1418;
};

extern i32 g_unk00ad0eb4;
extern Unk00637020Entry g_unk00ad0bb0[32];
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

struct Unk006371b0 {
    u8 gap0[0x24d - 0x0];
    u8 flag;
    u8 gap24e[0x9ba - 0x24e];
    i16 result;
    u8 pad9bc[0x1114 - 0x9bc];
    Unk006371b0Aux *aux;
    void Update();
};

struct Unk637200CInfo {
    u32 pad0[2];
    u64 flags; // 0x08
};

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00933c08;
extern i32 g_unk00933cc0;
extern i32 g_unk00933c20;
extern i32 g_unk00933cec;
void Player_ClearContext(struct GameObject_s *obj, i32 mode);
void PlaySfxById(i32 sfx_id, nuvec_s *position);

// from lb1 gameapi/unk_00636e70.cpp
void FUN_0060d000(Unk637200Obj *o) {
    i32 nearby;
    i32 id = g_unk00933cd0;
    if (id == -1) {
        return;
    }
    nearby = Unk_0060ce80((Unk0060ce80Obj *)o);
    if (nearby == 0) {
        i32 n = g_unk00ad0eb4;
        i32 i;
        Unk00637020Entry *e = g_unk00ad0bb0;
        for (i = 0; i < n; i++, e++) {
            if ((e->extra & o->mid->info->mask) != 0) {
                f32 dx = o->x80 - *(f32 *)&e->x;
                f32 dz = o->z88 - *(f32 *)&e->z;
                f32 d = dx * dx + dz * dz;
                if (d < e->r2 && *(f32 *)&e->y - o->f194 < (f64)0.1f) {
                    nearby = 1;
                    break;
                }
            }
        }
    }
    i32 slot = o->slot;
    if (slot == id) {
        if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x80) {
            Unk_005d8120((u8 *)o, 0x80, 0, 0, 1);
            // Written in both arms: c2 counts both stores before merging them.
            o->slot = -1;
        } else if (nearby != 0 && Unk_0060cef0((f32 *)((u8 *)o + 0x5c), (Unk0060ce80Obj *)o) == 0) {
            ((Unk006371b0 *)o)->Update();
            return;
        } else {
            o->slot = -1;
        }
        return;
    }
    if ((((Unk637200CInfo *)CInfo)[slot].flags & 0x8000) == 0 && (g_unk00933c08 == -1 || slot != g_unk00933c08) &&
        (g_unk00933cc0 == -1 || slot != g_unk00933cc0) && (g_unk00933c20 == -1 || slot != g_unk00933c20) &&
        (g_unk00933cec == -1 || slot != g_unk00933cec) && nearby != 0) {
        if ((PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x80) != 0) {
            Unk_005d8120((u8 *)o, 0x80, 0, 0, 1);
            return;
        }
        if (Unk_0060cef0((f32 *)((u8 *)o + 0x5c), (Unk0060ce80Obj *)o) == 0) {
            Player_ClearContext((struct GameObject_s *)o, 0);
            o->slot = (u8)g_unk00933cd0;
            ((Unk006371b0 *)o)->Update();
            i16 sfx = o->mid->info->sfx;
            if (sfx != -1) {
                PlaySfxById(sfx, (nuvec_s *)&o->x80);
            }
        }
    }
}

struct Unk0060d230Model {
    char pad0[0xc];
    i32 *tab;
};

struct Unk0060d230Inner {
    u8 pad0[0x54 - 0x0];
    f32 f54;
};

struct Unk0060d230Mid {
    char pad0[0x24];
    Unk0060d230Inner *in24;
};

struct Unk0060d230Obj {
    u8 pad0[0x50 - 0x0];
    Unk0060d230Model *model;
    Unk0060d230Mid *mid;
    u8 pad58[0x5a - 0x58];
    u16 angle;
    u8 pad5c[0x9ba - 0x5c];
    u16 anim;
    u8 pad9bc[0x13a4 - 0x9bc];
    f32 f13a4;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 f13ac;
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern i16 g_unk00934b54;

// from lb1 gameapi/unk_00636e70.cpp
i32 FUN_0060d230(Unk0060d230Obj *o) {
    f32 speed;
    u16 a = o->anim;
    if ((i16)a != -1 && o->model->tab[(i16)o->anim] != 0) {
        Unk0060d230Model *m = o->model;
        speed = AnimSpeedZ((CHARACTERMODEL_s *)m, (i16)o->anim);
    } else if (o->anim == (u16)g_unk00934b54) {
        speed = o->mid->in24->f54;
    } else {
        speed = 0.0f;
    }
    o->f13a4 = NuSinApprox(o->angle) * speed;
    o->f13ac = NuCosApprox(o->angle) * speed;
    return 0;
}

extern i32 g_unk00933cd0;
extern "C" GameObject_s *player;

extern "C" GameObject_s *player2;

// from lb1 gameapi/unk_00636e70.cpp
i32 FUN_0060d2b0(void) {
    i32 id = g_unk00933cd0;
    if (id != -1) {
        if (player != 0 && ((Unk637200Obj *)player)->slot == id) {
            return 1;
        }
        if (player2 != 0 && ((Unk637200Obj *)player2)->slot == id) {
            return 1;
        }
    }
    return 0;
}

struct Unk0060d2f0Obj {
    u8 pad0[0x5c - 0x0];
    f32 pos[1];
    u8 pad60[0x19c - 0x60];
    f32 pos2[1];
    u8 pad1a0[0x1fc - 0x1a0];
    u32 flags;
    u8 pad200[0x150c - 0x200];
    i16 slot;
    u8 pad150e[0x15b0 - 0x150e];
};

extern i32 g_unk00ad0eb0;
extern i32 g_unk00ad0eb4;
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
void FUN_0060cd40(f32 *pos, f32 r);
void FUN_0060ce20(f32 *pos, f32 r, i32 extra);

// from lb1 gameapi/unk_00636e70.cpp
void FUN_0060d2f0(i32 a, i32 b) {
    Unk0060d2f0Obj *o = (Unk0060d2f0Obj *)Obj;
    i32 i = 0;
    g_unk00ad0eb0 = 0;
    g_unk00ad0eb4 = 0;
    for (; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->flags & 1) && (o->flags & 0x1000)) {
            if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x80) {
                FUN_0060cd40(o->pos, 1.0f);
            }
            if (o->slot == a) {
                FUN_0060ce20(o->pos2, 0.75f, 1);
            } else if (o->slot == b) {
                FUN_0060ce20(o->pos2, 0.75f, 2);
            }
        }
    }
}

struct Unklb1x_637_200Info {
    char pad0[0x1b8];
    i16 sfx; // 0x1b8
    char pad1ba[0x1c6 - 0x1ba];
    u8 mask; // 0x1c6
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
