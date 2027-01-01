// legogame/unk_005f1e30.cpp: ported from lb1.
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
extern "C" f32 FRAMETIME;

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

extern "C" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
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

extern i32 g_unk00933ea0;
extern i32 FreePlay;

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
    nuvec_s points[2];    // 0x08
    u8 pad20[0x1eb - 0x20];
    u8 point_count; // 0x1eb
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
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/menu_unk.h"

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
struct Unklb1x_60f_100Mission;

// waiting_for_level; volatile in the next game's source.
extern volatile i32 g_unklb1x00ab39dc;
extern i32 g_unklb1x00ab39e0;
extern LEVELDATA *NewLData;
extern i32 g_unklb1x00a97d5c;

LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

extern "C" void CompleteLevel(WORLDINFO_s *world);

struct Unk5dd1d0;

Unk5dd1d0 *BossKilled(i32 id);
extern u8 g_unk00acc908[];
extern f32 LevTime;

struct Unklb1x_60f_100Mission {
    char pad0[0x12];
    i8 v;
};

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

extern "C" u8 *Door_FindByIndex(WORLDINFO_s *world, i32 a, i32 b, nuvec_s *pos);

void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level, f32 radius, f32 *distance) {
    nuvec_s position;
    if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
        u8 *door = Door_FindByIndex(world, -1, *(i16 *)((u8 *)level + 0x62), &position);
        if (door != NULL) {
            f32 distance_squared = NuVecDistSqr(&position, (nuvec_s *)(door + 0xd4), NULL);
            if (distance_squared < radius * radius) {
                g_unk00933ea0 = *(i16 *)((u8 *)level + 0x62);
                if (distance != NULL) {
                    *distance = NuFsqrt(distance_squared);
                }
            }
        }
    }
}

extern "C" i32 LEVELCOUNT;
extern "C" LEVELDATA *LDataList;

// from lb1 legogame/unk_0060d0d0.cpp
i32 FUN_005f1ed0(void) {
    i32 n = 0;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
            if (*(LEVELDATA **)((u8 *)WORLD + 0x12c) == &LDataList[i]) {
                return n;
            }
            n++;
        }
    }
    return -1;
}

struct Unk005f1f20Menu {
    u8 pad00[0x34];
    i32 index; // 0x34
    u8 pad38[0x64 - 0x38];
    i32 i64; // 0x64
    i32 i68; // 0x68
};

typedef void (*LoadLevelFn005f1f20)(LEVELDATA *, i32, i32, i32);
void FUN_005f1d80(LEVELDATA *cur, i32 b, i32 c, i32 d);
extern "C" void BackupMenu(void);

// from lb1 legogame/unk_0060d0d0.cpp
void FUN_005f1f20(Unk005f1f20Menu *menu) {
    if (menu->i64 != 0) {
        i32 n = 0;
        for (i32 i = 0; i < LEVELCOUNT; i++) {
            if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
                if (n == menu->index) {
                    ((LoadLevelFn005f1f20)FUN_005f1d80)(&LDataList[i], -1, -1, 1);
                    return;
                }
                n++;
            }
        }
    } else if (menu->i68 != 0) {
        BackupMenu();
    }
}

struct Unk005f1f90Menu {
    u8 pad0[0xa];
    i16 s0a; // 0x0a
    u8 padc[2];
    i16 s0e; // 0x0e
    u8 pad10[2];
    i16 s12; // 0x12
    u8 pad14[0x90 - 0x14];
    f32 f90; // 0x90
    f32 draw_x;
    f32 f98; // 0x98
    u8 pad9c[0xa4 - 0x9c];
    f32 fa4; // 0xa4
};

extern f32 g_unk00936110;
extern "C" f32 MENUDY;
extern "C" f32 dme_sy;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

// from lb1 legogame/unk_0060d0d0.cpp
void FUN_005f1f90(Unk005f1f90Menu *menu) {
    char buf[0x100];
    menu->f90 = g_unk00936110;
    menu->fa4 = (f32)(menu->s12 - menu->s0e) * MENUDY * menu->f90 * 0.5;
    menu->f98 = (f32)(-menu->s0a) * MENUDY * menu->f90;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
            dme_sy = menu->f90;
            NuStrCpy(buf, LDataList[i].name);
            GameDrawMenuEntry((struct menu_s *)menu, buf);
        }
    }
}

typedef void (*LoadLevelFnlb1x0060f2c0)(LEVELDATA *, i32, i32, i32);

static i32 FUN_005f2080(i32 id, f32 t, i32 idx) {
    switch (g_unk00acc908[idx]) {
        case 1: {
            f32 ft = FRAMETIME;
            LevTime = LevTime + ft;
            if (LevTime >= t) {
                goto done;
            }
            return 0;
        }
        case 0:
            if (BossKilled(id) != 0) {
                if (t <= 0.0f) {
                done:
                    g_unk00acc908[idx] = 2;
                    return 1;
                }
                g_unk00acc908[idx] = 1;
            }
            break;
    }
    return 0;
}

void FUN_005f20f0(i32 id, i32 idx, f32 t) {
    if (FUN_005f2080(id, t, idx)) {
        CompleteLevel(WORLD);
    }
}

i32 FUN_0060f420(i32 id, f32 t, i32 idx);

struct StreamState00ab39d0 {
    i32 abort;            // 0x0
    f32 timer;            // 0x4
    i32 target;           // 0x8
    volatile i32 current; // 0xc, waiting_for_level
};

extern StreamState00ab39d0 g_unk00aae250;
extern i32 g_unk00aae260;

// from lb1 legogame/unk_0060d0d0.cpp
void FUN_005f2120(i32 id, i32 idx, f32 t, i32 level) {
    if (FUN_005f2080(id, t, idx)) {
        NewLData = &LDataList[level];
        if (g_unk00aae250.current != -1) {
            g_unk00aae260 = 1;
        }
    }
}

void *NewCutScene(void *info, struct cutsys_s *system, char *name);

// from lb1 legogame/unk_0060d0d0.cpp
i32 FUN_005f2170(i32 id, i32 idx, f32 t, char *name) {
    if (FUN_005f2080(id, t, idx)) {
        ((void *(*)(void *, void *, char *, i32))NewCutScene)(NULL, WORLD->cutscene_sys, name, 1);
        return 1;
    }
    return 0;
}
