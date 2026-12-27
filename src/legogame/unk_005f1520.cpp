// legogame/unk_005f1520.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct Unklb1x00503f10View {
    char pad0[0x28];
    f32 value;
};
struct GameObject_s;

struct Unk004fdce0Bolt {
    u8 pad0[0x100];
    i16 platform; // 0x100
};
struct nuvec_s;
struct PlayerView_lb1x0060cfb0;

#define FACT_ACT(o) ((o) && ((o)->flags & 1) && ((o)->flags & 2))

struct Unklb1x_504_850Msg {
    char pad0[0x28];
    f32 value;
};
struct Unklb1x00503f10View;
#define UNKlb1x_504_850_SHOW(G)                                                                                                            \
    if (((Unklb1x_504_850Msg *)g_unklb1x009ca268)->value < 2.0f) {                                                                         \
        i32 i;                                                                                                                             \
        for (i = 0; i < (G)->spec->count; i++) {                                                                                           \
            NuSpecialSetVisibility((G)->spec->items + i * 0x28 + 4, 1);                                                                    \
        }                                                                                                                                  \
    } else {                                                                                                                               \
        GizBuildit_SetVisibility((GIZBUILDIT *)(G), 1);                                                                                    \
    }
struct Unklb1x_510_3a0Obj;

struct __declspec(align(16)) V4_lb1x_509_410 {
    f32 x, y, z, w;

    V4_lb1x_509_410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {
    }
};
struct AILOCATORSET_s;
struct GameObject_s;
struct GameObject_s;
struct AIAREA_s;

struct Unk00509fe0AiSys {
    u8 pad0[0x244];
    struct AIAREA_s *areas; // 0x244
};

struct AIAREA_s {
    u8 pad0[0x38];
    Unk00509fe0AiSys *sys; // 0x38
    u8 pad3c[0x40 - 0x3c];
};
struct GameObject_s;

struct AILOCATORSET_s {
    char name[0x10];
    i8 locator_count;
    u8 pad11[3];
    u8 *locator_entries;
};
struct GAMEANIMSET_s;

typedef struct GAMEANIMSET_s GAMEANIMSET;

struct Unklb1x_510_3a0Obj {
    i32 i0;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[9];
    f32 v10[4];
    char pad20[0x10];
    f32 f30;
    f32 f34;
    f32 f38;
    char pad3c[4];
    f32 f40;
    char pad44[4];
    i32 v48[3];
};

struct __declspec(align(16)) Viewlb1x_50b_7f0Vec {
    f32 x, y, z, w;
};
struct AILOCATORSET_s;

// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(struct AISYS *, nuvec_s *, void *, nuvec_s *, struct AIPATH *, i32);

// A macro: the original reads the locator global again for every access.
#define UNK_lb1x00502810_LANE(special, locator)                                                                                            \
    if (NuSpecialExistsFn(&special)) {                                                                                                     \
        locator->pos = *NuSpecialGetDrawPos(&special);                                                                                     \
        locator->pos.z -= 1.0;                                                                                                             \
        locator->pos.y = GameShadow(NULL, &locator->pos, 0.2f, -1);                                                                        \
        ((Unk00449a10Fn)AISysGetPathPos2)((struct AISYS *)world->aiSys2bf8, &locator->pos, &locator->path, &locator->pos, NULL, 0xff);     \
    }
struct Unk004fdce0Bolt;
struct CABLE_s;

struct CABLE_s {
    GameObject_s *source; // 0x00
    GameObject_s *target; // 0x04
    u8 pad8[0x14 - 0x8];
    nuvec_s points[2]; // 0x14
    u8 pad2c[0x1f7 - 0x2c];
    u8 point_count; // 0x1f7
};

struct Unk505b70Entry {
    GameObject_s *obj;
    u8 flag;
    char pad5[3];
};

#define HELI_LIST ((Unk505b70Entry *)g_unklb1x009ce870)

#define UNK_PADCHECK(obj, msg, id)                                                                                                         \
    if (obj != NULL && msg != NULL && ((Unklb1x_504_850Msg *)msg)->value != 0.0f) {                                                        \
        if (((Unklb1x_504_850Msg *)msg)->value == 1.0f && (u16)player->type15b0 == id)                                                     \
            obj->flags &= 0xffffbfff;                                                                                                      \
        if (((Unklb1x_504_850Msg *)msg)->value == 2.0f && (u16)player2->type15b0 == id)                                                    \
            obj->flags &= 0xffffbfff;                                                                                                      \
    }

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/legogame/leveldata_unk.h"

struct VuVector {
    f32 x, y, z, w;
};

struct __declspec(align(16)) VuMtx {
    f32 m[12];
    f32 t[4]; // 0x30

    void SetTranslation(const VuVector &v);
    void FUN_lb1x00512c00(const VuVector &v);
    VuMtx FUN_lb1x00512c90(const VuMtx &b) const;
    void FUN_lb1x00512c30(i32 *rot);
    VuMtx &FUN_lb1x00512c50(const VuMtx &b);
    VuMtx &FUN_lb1x00512c70(const VuMtx &b);
    void FUN_lb1x005133e0();
    void FUN_lb1x00516690();
};
struct SCMTL_s;

struct __declspec(align(16)) ShopTextVec {
    f32 x, y, z, w;

    ShopTextVec() {
    }

    ShopTextVec(f32 a, f32 b, f32 c, f32 d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct SCMTL_s {
    u8 pad0[0x40];
    u32 flags; // 0x40
    u8 pad44[0x54 - 0x44];

    struct {
        f32 x, y, z;
    } v54; // 0x54

    u8 pad60[0x70 - 0x60];
    f32 f70; // 0x70
    u16 tid; // 0x74
    u8 pad76[0xb8 - 0x76];
    u16 tid_b8; // 0xb8
};

struct __declspec(align(16)) Unklb1x_517_d90Vec {
    f32 x, y, z, w;
};

struct PlayerView_lb1x0060cfb0 {
    char pad0[0x1fc];
    u32 flags;
    char pad1[0x15b0 - 0x200];
    u16 w;
};

typedef void (*LEVELFIXUPFN)(void);

typedef struct LEVELOBJECT {
    u8 kind;
    u8 pad_01;
    u16 reflection;
    char *name;
} LEVELOBJECT;

extern "C" i32 LEVELOBJECTCOUNT;
static i32 LEVELOBJECTMAX;
extern char *ExtraLevelObject_NameTable;
extern i32 ExtraLevelObject_NameTableSize;
extern "C" LEVELOBJECT *ObjTabList;
struct Unklb1x_60f_100Mission;
extern "C" i32 LEVOBJREF_FIRSTOBJ;
extern "C" i32 LEVOBJREF_LASTOBJ;
extern "C" i32 LEVOBJREF_FIRSTREFOBJ;
extern i32 LEVOBJREF_LASTREFOBJ;

void Unk_005efcc0(i32 size);

// from saga legoapi/world/levelobjects.cpp
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end, i32 max, i32 name_table_size) {
    LEVOBJREF_FIRSTOBJ = -1;
    LEVOBJREF_LASTOBJ = -1;
    LEVOBJREF_FIRSTREFOBJ = -1;
    LEVOBJREF_LASTREFOBJ = -1;
    LEVELOBJECTMAX = max;
    ObjTabList = tab;
    LEVELOBJECTCOUNT = 0;

    for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
        if (tab->reflection == 1) {
            LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
            if (LEVOBJREF_FIRSTOBJ == -1) {
                LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
            }
        }
        if (tab->reflection == 2) {
            LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
            if (LEVOBJREF_FIRSTREFOBJ == -1) {
                LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
            }
        }
    }

    const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
    const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
    if (reflection_range < object_range) {
        LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
    } else if (reflection_range > object_range) {
        LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
    }

    if (name_table_size > 0) {
        u8 *table = buf->u8_ptr;
        ExtraLevelObject_NameTable = (char *)table;
        table += name_table_size;
        buf->u8_ptr = table;
        if (table < buf_end->u8_ptr) {
            ExtraLevelObject_NameTableSize = name_table_size;
            return;
        }
        ExtraLevelObject_NameTableSize = name_table_size;
        Unk_005efcc0(name_table_size);
    }
}

struct Unklb1x_60f_100Mission {
    char pad0[0x12];
    i8 v;
};

typedef void (*LoadLevelFnlb1x0060f2c0)(LEVELDATA *, i32, i32, i32);
