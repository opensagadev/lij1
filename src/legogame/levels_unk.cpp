// legogame/levels_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct TRENCHRUN_s {
    GameObject_s *objects[3];
    NUVEC position;
    u8 reserved_0x18[8];
};

struct GIZAIMESSAGE_s {
    u8 pad0[0x28];
    f32 value;
};

struct Unklb1x00503f10View {
    char pad0[0x28];
    f32 value;
};

struct Unk503870Entry {
    u8 flag;
    u8 pad[7];
};
struct GameObject_s;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unk004fdce0Bolt {
    u8 pad0[0x100];
    i16 platform; // 0x100
};

struct Unklb1x_502_e80Slot {
    nuvec_s pos;
    u8 pad[0x40 - 12];
};

struct Unk502e80Data {
    u8 pad0[0x1f0];
    i8 slot; // 0x1f0
};

struct Unklb1x_502_e80Mid {
    u8 pad0[0x24];
    Unk502e80Data *data;
};

struct FactoryObsInfo {
    char pad0[0xa];
    u8 flag;
};

struct FactoryObs {
    char pad0[0x34];
    FactoryObsInfo *info;
    char pad38[0xc8 - 0x38];
    u32 flags;
};
struct nuvec_s;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unklb1x_503_ad0Mtx {
    f32 m[12];
    nuvec_s t;
    f32 w;
};

struct Unklb1x_503_ad0Obj {
    char pad0[0xb98];
    Unklb1x_503_ad0Mtx mtx[1];
};
struct PlayerView_lb1x0060cfb0;

struct Unklb1x_504_740V3 {
    f32 x, y, z;
};

struct Unklb1x_504_740Obj {
    char pad0[0x3c8];
    u8 idx;
};

struct Unklb1x_504_740Part {
    char pad0[0x30];
    Unklb1x_504_740V3 pos;
    char pad3c[0xd4 - 0x3c];
    Unklb1x_504_740Obj *obj;
};

struct Unklb1x_504_740Loc {
    char pad0[0x10];
    Unklb1x_504_740V3 pos;
};

#define FACT_ACT(o) ((o) && ((o)->flags & 1) && ((o)->flags & 2))

struct Unklb1x_504_850Spec {
    char pad0[8];
    u8 count;
    char pad9[0x24 - 9];
    char *items;
};

struct Unklb1x_504_850Giz {
    char pad0[0x10];
    Unklb1x_504_850Spec *spec;
};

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

struct Unklb1x_509_160State {
    nuvec_s pos; // 0x00
    char pad0c[0x44 - 0xc];
    nuvec_s target; // 0x44
    f32 f50;
    char pad54[8];
    u16 h60; // 0x5c
    u16 h62; // 0x5e
    char pad60[0x10];
};

struct Unklb1x_509_160Light {
    i32 mode;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[0x29];
    f32 f30;
    f32 f34;
    char pad38[0x10];
    NUVEC pos;
};
struct Unklb1x_510_3a0Obj;

struct Funlb1x_509_410Part {
    char pad0[0x30];
    f32 x, y, z;
    char pad1[0x44];
    f32 f80, f84, f88;
    char pad2[0x74];
    f32 f100, f104;
    char pad3[0x40];
    u32 flags148;
    char pad4[0xca];
    u8 b216;
};

struct __declspec(align(16)) V4_lb1x_509_410 {
    f32 x, y, z, w;

    V4_lb1x_509_410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {
    }
};

struct Fun509410Entry {
    char pad0[0x44];
    u8 flags;
    char pad1[0xb];
};

struct Funlb1x_509_410World {
    char pad0[0x47a0];
    Fun509410Entry *entries;
    u32 count;
};
struct AILOCATORSET_s;
struct GameObject_s;
struct GameObject_s;
struct AIAREA_s;

struct Unklb1x00509fe0PathInfo {
    i32 d[7];
};

struct AILOCATOR_s {
    char name[0x10];              // 0x00
    nuvec_s pos;                  // 0x10
    u16 angle;                    // 0x1c
    u8 pad1e[2];                  // 0x1e
    Unklb1x00509fe0PathInfo path; // 0x20
    u8 pad3c[0x44 - 0x3c];
};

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
struct GIZMOBLOWUP_s;

// The rooftop level's copter and the safe it lifts.
struct RoofBottomsB {
    GameObject_s *copter;
    GIZMOBLOWUP_s *safe;
};

struct Unklb1x_50b_530Part {
    numtx_s *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc[2];
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    u32 pad20;
    nuhspecial_s *special;
    u32 pad28;
    u32 flags;
    u32 pad30[3];
    void (*impact_fn)(PART_s *);
    void (*collide)(PART_s *);
    void (*kill_fn)(PART_s *);
    u32 pad48[2];
    u32 pad50;
    u32 pad54;
    u32 f58;
    u32 f5c;
    u32 pad60[(0x9c - 0x60) / 4];
    f32 time_step;
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fade_time;
    u32 padb8;
    u32 fbc;
    u32 padc0[2];
    u32 fc8;
    u32 padcc[(0xd4 - 0xcc) / 4];
    u8 flicker;
    u8 padd5;
    u16 padd6;
};

struct Unklb1x_50a_3e0Part {
    u8 pad0[0x148];
    u32 flags148;
    u8 pad14c[0x210 - 0x14c];
    i32 f210;
    u8 pad214[2];
    u8 b216;
    u8 pad217[0x228 - 0x217];
    i32 f228;
    f32 f22c;
};

struct Unk50a3e0Dims {
    u8 pad0[0x219];
    i8 locator;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
struct PART_s;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unklb1x00492cb0 {
    void SetPos(const f32 *v);
};

struct AILOCATORSET_s {
    char name[0x10];
    i8 locator_count;
    u8 pad11[3];
    u8 *locator_entries;
};

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct GAMEANIMSET_s;

typedef struct GAMEANIMSET_s GAMEANIMSET;

struct Unklb1x0050a8c0Obj {
    u8 pad00[0x68];
    GAMEANIMSET *anim; // 0x68
    u8 pad6c[4];
    f32 ratio; // 0x70
    u8 pad74[8];
    u16 i7c; // 0x7c
};

struct Unk0050a950Char {
    u8 pad00[0x24c];
    i8 c24c; // 0x24c
};

struct Unklb1x0050a950Obj {
    u8 pad00[0x24];
    Unk0050a950Char *p24; // 0x24
};

struct View_lb1x00510220 {
    char pad0[0x28];
    f32 f28;
};

struct Unklb1x0050b6a0V3 {
    f32 x, y, z;
};

struct Unklb1x0050b6a0Obj {
    i32 mode;
    u8 f4;
    u8 b5;
    u8 b6;
    char pad7[9];
    f32 v10[4];
    f32 v[4];
    f32 f30;
    f32 f34;
    f32 f38;
    char pad3c[4];
    f32 f40;
    char pad44[4];
    Unklb1x0050b6a0V3 c48;
};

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

struct Unklb1x_510_930Obj {
    char pad0[0xa0];
    u32 flags : 1;
};

struct __declspec(align(16)) Viewlb1x_50b_7f0Vec {
    f32 x, y, z, w;
};

struct Unklb1x_510_a90W7 {
    u32 w[7];
};

struct Unklb1x_510_a90State {
    u8 pad0[0x28];
    f32 f28;
};

struct Unk510a90Cam {
    u8 pad0[0x10];
    nuvec_s v10;
    u32 pad1c;
    Unklb1x_510_a90W7 w20;
};

struct Unk510a90Blow {
    u8 pad0[0x30];
    nuvec_s v30;
    u8 pad3c[0xa0 - 0x3c];
    u32 flags;
    u8 pada4[0xf6 - 0xa4];
    u16 angle;
};

struct Unklb1x_510_a90Src {
    u8 pad0[0x246];
    u16 angle;
    u8 pad248[0x257 - 0x248];
    u8 b257;
    u8 pad258[0x3e8 - 0x258];
    Unklb1x_510_a90W7 w3e8;
    u8 pad404[0xbc8 - 0x404];
    nuvec_s vbc8;
    u8 padbd4[0xc08 - 0xbd4];
    nuvec_s vc08;
};

struct Unklb1x_510_a90S {
    Unk510a90Cam *p0;
    u32 pad4;
    Unk510a90Blow *p8;
    Unk510a90Blow *pc;
    Unklb1x_510_a90State *p10;
    Unklb1x_510_a90State *p14;
    Unklb1x_510_a90State *p18;
    Unklb1x_510_a90Src *p1c;
    void *p20;
    GIZMO_s *p24;
};

struct Unklb1x00510a30Obj {
    i32 i00, i04, i08, i0c, i10, i14, i18, i1c, i20, i24;
};

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unklb1x_508_b40Part {
    u8 pad0[0x148];
    u32 flags148;
    u8 pad14c[0x210 - 0x14c];
    i32 f210;
    u8 pad214[2];
    u8 b216;
    u8 pad217[0x228 - 0x217];
    f32 f228;
    f32 f22c;
    f32 f230;
};
struct AILOCATORSET_s;

struct Unklb1x00508a10Part {
    u8 pad0[0x228];
    f32 f228;
    f32 f22c;
    f32 f230;
};

struct Unk00508a10Blowup {
    u8 pad0[0x54];
    nuvec_s pos; // 0x54
};

// The Zoo level's state block, zeroed by Zoo_D_Init (g_unklb1x009cea80).
struct Unklb1x00508e60State {
    u8 pad00[0x3e];
    u8 candidates[10]; // 0x3e
    u8 used[4];        // 0x48
};

struct Unklb1x00508e60Locator {
    u8 pad00[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x44 - 0x1c];
};

struct Unklb1x00508e60Sys {
    u8 pad00[0x234];
    Unklb1x00508e60Locator *locators; // 0x234
};

struct Unklb1x00508e60Set {
    u8 pad00[0x10];
    i8 count; // 0x10
    u8 pad11[0x14 - 0x11];
    u8 *indices; // 0x14
};

struct Unklb1x00508e60Msg {
    u8 pad00[0x28];
    f32 value; // 0x28
};

struct Unk00508e60Blowup {
    u8 pad00[0x58];
    nuvec_s pos; // 0x58
};

struct Viewlb1x_50b_7f0Obj {
    char pad0[0x80];
    nuvec_s v80;
    char pad8c[0xac - 0x8c];
    f32 fac;
    char pad_b0[0x1fc - 0xb0];
    u32 f1fc;
    char pad200[0x257 - 0x200];
    u8 b257;
};

struct View50b7f0Cam {
    char pad0[0x28];
    f32 f28;
};

struct Unklb1x_50a_f50Vec3 {
    f32 x, y, z;
};

struct Unklb1x0050bc50Obj {
    u8 pad00[0x24];
    GameObject_s *obj; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 f30; // 0x30
};

// GLOBAL: LEGOINDY 0x00933ea0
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

struct Unklb1x00504390Info {
    u8 pad00[0x18];
    i32 i18; // 0x18
};

struct Unklb1x00504390Obj {
    u8 pad00[0x50];
    Unklb1x00504390Info *info; // 0x50
    u8 pad54[0x9db - 0x54];
    i8 state; // 0x9db
    u8 pad9dc[0xc08 - 0x9dc];
    nuvec_s pos; // 0xc08
    u8 padc14[0x1418 - 0xc14];
    u32 flags; // 0x1418
};

struct Unklb1x00504390Out {
    u8 pad00[0x10];
    nuvec_s pos; // 0x10
};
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

struct Unk00506c50Anim {
    u8 pad0[0x4c];
    f32 f4c;
};

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/legogame/leveldata_unk.h"

typedef struct MENU_s {
    u32 pad0[0x94 / 4];
    f32 draw_x; // 0x94
} MENU;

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

struct Unklb1x00512e70 {
    char pad0[0x27c];
    char name[1];
    void SetName(const char *s);
};

struct Unklb1x00512cf0Mtl {
    char pad0[0x54];
    f32 r;
    f32 g;
    f32 b;
};
struct SCMTL_s;

struct Unk_lb1x00512e20_s {
    u8 unk_00[0x90];
    i32 value; // 0x90
    i32 *Get();
};

struct Unklb1x00512e30 {
    char pad0[0x50];
    char name[1];
    void SetNameOnce(const char *s);
};

struct Unklb1x00512e50 {
    char pad0[0x23c];
    char name[1];
    void SetName(const char *s);
};

struct Unk00513130Chars {
    char pad0[0x18];
    char *items;
    i16 *map;
};

struct Unklb1x00513130 {
    char pad0[0x340];
    char arr340[2][0x48];
    i32 *ids;
    char *a[2];
    char *b[2];
    void Update(f32 x);
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unk_lb1x00512e90_s {
    u8 unk_00[0x22c];
    f32 value; // 0x22c
    f32 Get();
};

struct Unk_lb1x00512ea0_s {
    u8 unk_00[0x120];
    i32 value; // 0x120
    i32 *Get();
};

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

struct Unk_lb1x00512f10_s {
    u8 unk_00[0x334];
    f32 value; // 0x334
    void Set(f32 v);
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

struct Unk_lb1x00512f30_s {
    u8 unk_00[0x3d4];
    i32 i3d4;
    i32 i3d8;
    i32 i3dc;
    i32 i3e0;
    i32 AllSet();
};

struct SHOPMENU_s {
    void Unklb1x00511aa0(WORLDINFO_s *world, i32 a2, i32 a3);

    void SetIcon(i32 index, void *icon) {
        icons[index] = icon;
    }

    void ResetScroll() {
        f1c = 1.0f;
        f8 = 0.0f;
    }

    void **icons; // 0x00
    i32 count;    // 0x04
    f32 f8;       // 0x08
    u32 padc;
    f32 *sizes; // 0x10, per icon
    u32 pad14;
    f32 f18;      // 0x18
    f32 f1c;      // 0x1c
    i32 selected; // 0x20
    u32 pad24;
};

struct InteractiveDisplayStatics {
    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
};

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

struct Unk00515dd0Col {
    u32 r, g, b;
};

struct Unklb1x00515dd0Mtl {
    char pad0[0x54];
    Unk00515dd0Col col;
    char pad60[0x70 - 0x60];
    f32 f70;
    i16 s74;
};

struct Unklb1x00515dd0Icon {
    char pad0[0x70];
    f32 f70;
    i16 s74;
    char pad76[0xb8 - 0x76];
    i32 fb8;
};

struct Unklb1x_516_830Menu {
    void *icons;
    i32 count; // 0x04
    f32 f8;    // 0x08
    u8 padc[0x20 - 0xc];
    i32 i20;  // 0x20
    i32 mode; // 0x24
};

struct Unklb1x00511b40 {
    void Update(f32 dt);
};

struct FloatAt8 {
    void SetIndex(i32 idx, i32 update_ratio);
};

struct SeekSixAtlb1x_514_880 {
    void Update(f32 dt);
};

struct Unklb1x_517_cd0Menu {
    char pad0[8];
    f32 f8;
};

struct Unklb1x_517_cd0 {
    char pad0[0x4a4];
    Unklb1x_517_cd0Menu *menu;
    void FUN_lb1x00517cd0(void *arg);
};

struct __declspec(align(16)) Unklb1x_517_d90Vec {
    f32 x, y, z, w;
};

struct Unklb1x_517_d90 {
    char pad0[0x22c];
    f32 f22c;
    char pad230[0x4a4 - 0x230];
    Unklb1x_517_cd0Menu *menu;
    i32 RenderText(char *text, Unklb1x_517_d90Vec *v, f32 s, i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g);
    i32 FUN_lb1x00401bdb(i32 a, i32 b, i32 c);
    void FUN_004012df(i32 a);
    void FUN_lb1x00517d90();
    void FUN_lb1x00517d40();
};

struct Unk00ad793c {
    i16 menu;
    u16 pad2;
    u32 pad4[(0xe0 - 4) / 4];
};

struct Unk0096f9c0 {
    i32 id;
    u32 pad4[(0x1c - 4) / 4];
};

struct PlayerView_lb1x0060cfb0 {
    char pad0[0x1fc];
    u32 flags;
    char pad1[0x15b0 - 0x200];
    u16 w;
};

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);

i32 NuFParPushCom2(nufpar_s *parser, void *a, void *b);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);
// GLOBAL: LEGOINDY 0x00acc8b0
extern LEVELDATA *levelconfig_ldata;
// GLOBAL: LEGOINDY 0x00936268
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

typedef void (*LEVELFIXUPFN)(void);

typedef struct LEVELFIXUP {
    char *name;
    LEVELDATA **level;
    LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

// FUNCTION: LEGOINDY 0x005f05c0
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords) {
    NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
    if (parser == 0) {
        return;
    }

    levelconfig_ldata = level;
    NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
    }
    NuFParDestroy(parser);
}

f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 legogame/levels_unk.cpp
// FUNCTION: LEGOINDY 0x005f0980
static void LC_AL_SetFlags(NUFPAR *parser, u32 flag) {
    levelconfig_ldata->flags |= flag;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~flag;
    }
}

void Unk_InlineUser_005f0980(NUFPAR *parser, u32 a, u32 b) {
    LC_AL_SetFlags(parser, a);
    LC_AL_SetFlags(parser, b);
}

// FUNCTION: LEGOINDY 0x005f1150
void LC_AL_conveyor(NUFPAR *fp) {
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
            levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
        } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
            levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
        }
    }
}

// GLOBAL: LEGOINDY 0x00936290
extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[];

// FUNCTION: LEGOINDY 0x005f11f0
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords) {
    NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
    if (parser == 0) {
        return;
    }

    levelconfig_ldata = level;
    NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
    }
    NuFParDestroy(parser);

    if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
        level->blob_shadow_fade_near = level->blob_shadow_fade_far;
    }
    level->flags |= 1;
}

typedef struct LEVELOBJECT {
    u8 kind;
    u8 pad_01;
    u16 reflection;
    char *name;
} LEVELOBJECT;

// GLOBAL: LEGOINDY 0x00acc960
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOINDY 0x00acc964
static i32 LEVELOBJECTMAX;
// GLOBAL: LEGOINDY 0x00acc96c
extern char *ExtraLevelObject_NameTable;
// GLOBAL: LEGOINDY 0x00acc974
extern i32 ExtraLevelObject_NameTableIndex;
// GLOBAL: LEGOINDY 0x00acc970
extern i32 ExtraLevelObject_NameTableSize;
// GLOBAL: LEGOINDY 0x00acc95c
extern LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOINDY 0x00acc968
extern i32 EXTRALEVELOBJECTCOUNT;

struct LEVELSPLINE {
    struct nugscn_s **scene;
    const char *name;
    u16 min_points;
    u16 max_points;
    i16 level;
    i16 area;
};

// GLOBAL: LEGOINDY 0x00acc954
extern LEVELSPLINE *LevSplList;
// GLOBAL: LEGOINDY 0x00acc958
extern i32 LEVELSPLINECOUNT;
// GLOBAL: LEGOINDY 0x009361c8
extern i32 levspl_i_start;
// GLOBAL: LEGOINDY 0x009361cc
extern i32 levspl_i_startcam;

// FUNCTION: LEGOINDY 0x005f1280
void LevelSplines_InitForGame(LEVELSPLINE *splines) {
    LevSplList = splines;
    LEVELSPLINECOUNT = 0;

    if (splines == 0) {
        return;
    }

    for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
        if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
            levspl_i_start = LEVELSPLINECOUNT;
        } else if (levspl_i_startcam == -1 && NuStrICmp(spline->name, "start_cam") == 0) {
            levspl_i_startcam = LEVELSPLINECOUNT;
        }
        ++LEVELSPLINECOUNT;
    }
}
struct Unklb1x_60f_100Mission;
// GLOBAL: LEGOINDY 0x009361d8
extern i32 LEVOBJREF_FIRSTOBJ;
// GLOBAL: LEGOINDY 0x009361dc
extern i32 LEVOBJREF_LASTOBJ;
// GLOBAL: LEGOINDY 0x009361e0
extern i32 LEVOBJREF_FIRSTREFOBJ;
// GLOBAL: LEGOINDY 0x009361e4
extern i32 LEVOBJREF_LASTREFOBJ;

void Unk_005efcc0(i32 size);

// from saga legoapi/world/levelobjects.cpp
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
// FUNCTION: LEGOINDY 0x005f1520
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

// FUNCTION: LEGOINDY 0x005f1600
i32 LevelObject_AddExtra(char *name, i32 kind) {
    if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX) {
        return 0;
    }
    if (ExtraLevelObject_NameTable == 0) {
        return 0;
    }
    i32 nameLen = NuStrLen(name);
    i32 index = ExtraLevelObject_NameTableIndex;
    if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize) {
        return 0;
    }
    ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
    char *nameDest = ExtraLevelObject_NameTable + index;
    ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
    LEVELOBJECTCOUNT++;
    EXTRALEVELOBJECTCOUNT++;
    NuStrCpy(nameDest, name);
    ExtraLevelObject_NameTableIndex += nameLen + 1;
    return 1;
}

// FUNCTION: LEGOINDY 0x005f18f0
i32 LevelObject_FindIndexFromName(char *name) {
    if (ObjTabList == 0) {
        return -1;
    }
    for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
        if (NuStrICmp(ObjTabList[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// GLOBAL: LEGOINDY 0x00a9af98
extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

i32 Text_StripComments(char *in, char *out, i32 flag);

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOINDY 0x005f1a10
char *LevelObject_FindNameFromIndex(i32 index) {
    char *name = "";
    if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
        return name;
    }
    name = ObjTabList[index].name;
    return name;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOINDY 0x005f1a40
i32 LevelObject_GetReflection(i32 index) {
    if (index != -1 && index >= LEVOBJREF_FIRSTOBJ && index <= LEVOBJREF_LASTOBJ) {
        return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
    }
    return index;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOINDY 0x005f1a70
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
    i32 end;
    i32 i;
    if (ObjTabList == NULL) {
        return -1;
    }
    if (LEVOBJREF_FIRSTOBJ == -1) {
        return -1;
    }
    end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
    for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
        if (NuStrICmp(ObjTabList[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005f1ad0
void Level_LoadConfigFile(WORLDINFO_s *world) {
    char name[128];

    ConfigBuffer[0] = '\0';
    NuSPrintf(name, "%s.txt", world->config_file);

    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    i32 bytesRead = NuFileLoadBuffer(name, world->buf104.void_ptr, 0x10000);
    world->config_count = bytesRead;
    if (bytesRead > 0) {
        ((char *)world->buf104.void_ptr)[bytesRead] = '\0';
        bytesRead = Text_StripComments((char *)world->buf104.void_ptr, ConfigBuffer, 1);
        world->config_count = bytesRead;
    }
}

i32 NuFParGetInt(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x005f0550
void LC_BL_mipmapmode(NUFPAR *parser) {
    levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0580
void LC_BL_max_ter_groups(NUFPAR *parser) {
    levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f05a0
void LC_BL_max_ter_platforms(NUFPAR *parser) {
    levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f06d0
void LC_AL_backr_top(NUFPAR *parser) {
    levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f06f0
void LC_AL_backg_top(NUFPAR *parser) {
    levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0710
void LC_AL_backb_top(NUFPAR *parser) {
    levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0730
void LC_AL_backr_bottom(NUFPAR *parser) {
    levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0750
void LC_AL_backg_bottom(NUFPAR *parser) {
    levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0770
void LC_AL_backb_bottom(NUFPAR *parser) {
    levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f08c0
void LC_AL_hover_height(NUFPAR *parser) {
    levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f08e0
void LC_AL_blobshadow_alpha(NUFPAR *parser) {
    levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0900
void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
    levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0920
void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
    levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0940
void LC_AL_reflect_range(NUFPAR *parser) {
    levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0960
void LC_AL_reflect_y(NUFPAR *parser) {
    levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f0d30
void LC_AL_cam_tilt(NUFPAR *parser) {
    levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f0d50
void LC_AL_raycaststep(NUFPAR *parser) {
    levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0d70
void LC_AL_plat_scan_dist(NUFPAR *parser) {
    levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0d90
void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0db0
void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0dd0
void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0df0
void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0e10
void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0e30
void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0e50
void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0e70
void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0e90
void LC_AL_waterripple_life(NUFPAR *parser) {
    levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f0f80
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
    levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f0fa0
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
    levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f0fc0
void LC_AL_campos_seek(NUFPAR *parser) {
    levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f0fe0
void LC_AL_camang_seek(NUFPAR *parser) {
    levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f1000
void LC_AL_shadowtype(NUFPAR *parser) {
    levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005f11d0
void LC_AL_char_clip_dist(NUFPAR *parser) {
    levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005f0640
void LC_AL_backr(NUFPAR *parser) {
    levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

// FUNCTION: LEGOINDY 0x005f0670
void LC_AL_backg(NUFPAR *parser) {
    levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

// FUNCTION: LEGOINDY 0x005f06a0
void LC_AL_backb(NUFPAR *parser) {
    levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

// FUNCTION: LEGOINDY 0x005f0570
void LC_BL_fix_strobing_anims(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x100;
}

// FUNCTION: LEGOINDY 0x005f09c0
void LC_AL_metal(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x1000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x1000;
    }
}

// FUNCTION: LEGOINDY 0x005f0a10
void LC_AL_in_space(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x40000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x40000;
    }
}

// FUNCTION: LEGOINDY 0x005f0a60
void LC_AL_override_nopickupgravity(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x400000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x400000;
    }
}

// FUNCTION: LEGOINDY 0x005f0b10
void LC_AL_pickups_to_panel(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x80000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x80000;
    }
}

// FUNCTION: LEGOINDY 0x005f0b60
void LC_AL_forget_takeovers(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x100000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x100000;
    }
}

// FUNCTION: LEGOINDY 0x005f0bb0
void LC_AL_narrow_socks(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x200000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x200000;
    }
}

// FUNCTION: LEGOINDY 0x005f0c00
void LC_AL_camera_rain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x4000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x4000;
    }
}

// FUNCTION: LEGOINDY 0x005f0c50
void LC_AL_terrain_rain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x8000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x8000;
    }
}

// FUNCTION: LEGOINDY 0x005f0ca0
void LC_AL_double_score(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x800;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x800;
    }
}

// FUNCTION: LEGOINDY 0x005f0cf0
void LC_AL_flat_terrain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x10;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x10;
    }
}

i32 GetSfxId(char *name);

// FUNCTION: LEGOINDY 0x005f0790
void LC_AL_farclip_hack(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.1f) {
        v = 0.1f;
    } else if (v > 50.0f) {
        v = 50.0f;
    }
    levelconfig_ldata->farclip_hack = v;
}

// FUNCTION: LEGOINDY 0x005f0810
void LC_AL_farclip(NUFPAR *parser) {
    i32 v = NuFParGetInt(parser);
    if (v < 10) {
        v = 10;
    } else if (v > 20000) {
        v = 20000;
    }
    levelconfig_ldata->farclip = v;
}

// FUNCTION: LEGOINDY 0x005f0850
void LC_AL_nearclip(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.001f) {
        v = 0.001f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    levelconfig_ldata->nearclip = v;
}

// FUNCTION: LEGOINDY 0x005f0ab0
void LC_AL_hidden_icons(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            levelconfig_ldata->flags &= ~0x800000;
            return;
        }
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            levelconfig_ldata->flags |= 0x800000;
        }
    }
}

// FUNCTION: LEGOINDY 0x005f0eb0
void LC_AL_cam_pullback_dist(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.0f) {
        v = 0.0f;
    }
    levelconfig_ldata->cam_pullback_dist = v;
}

// FUNCTION: LEGOINDY 0x005f0f00
void LC_AL_cam_lateral_dist(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.0f) {
        v = 0.0f;
    }
    levelconfig_ldata->cam_lateral_dist = v;
}

// FUNCTION: LEGOINDY 0x005f0f50
void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    levelconfig_ldata->cam_look_rot_mul_y = v;
    levelconfig_ldata->cam_look_rot_mul_x = v;
}

// FUNCTION: LEGOINDY 0x005f1020
void LC_AL_music(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->music_tracks[0][0] = music_man.GetTrackHandle(1, parser->word_buf);
        levelconfig_ldata->music_tracks[1][0] = music_man.GetTrackHandle(2, parser->word_buf);
        levelconfig_ldata->music_tracks[2][0] = music_man.GetTrackHandle(0x20, parser->word_buf);
    }
}

// FUNCTION: LEGOINDY 0x005f10a0
void LC_AL_music_other(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->music_tracks[0][1] = music_man.GetTrackHandle(1, parser->word_buf);
        levelconfig_ldata->music_tracks[1][1] = music_man.GetTrackHandle(2, parser->word_buf);
        levelconfig_ldata->music_tracks[2][1] = music_man.GetTrackHandle(0x20, parser->word_buf);
    }
}

// FUNCTION: LEGOINDY 0x005f1120
void LC_AL_sfx_ambient(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->sfx_ambient = GetSfxId(parser->word_buf);
    }
}

struct Unk005f1c10Vt {
    char pad0[0x80];
    void (*callback)(void *);
};

struct Unk005f1c10Obj {
    char pad0[0x12c];
    Unk005f1c10Vt *vt;
};

struct Unklb1x0060ef10Vt {
    char pad0[0x78];
    void (*callback)(void *);
};

struct Unklb1x0060ef10Obj {
    char pad0[0x12c];
    Unklb1x0060ef10Vt *vt;
};

// FUNCTION: LEGOINDY 0x005f1c10
void FUN_005f1c10(Unk005f1c10Obj *obj) {
    void (*cb)(void *) = obj->vt->callback;
    if (cb != NULL) {
        cb(obj);
    }
}

// waiting_for_level; volatile in the next game's source.
extern volatile i32 g_unklb1x00ab39dc;
extern i32 g_unklb1x00ab39e0;
extern LEVELDATA *g_unk00acc924;
extern i32 g_unklb1x00a97d5c;
extern i32 FreePlay;

LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// Not paired with a LIJ1 address: the functions here need it.
void CompleteLevel(WORLDINFO_s *world) {
    LEVELDATA *level;

    level = g_unk00acc924;
    g_unklb1x00a97d5c = 1;
    if (level == NULL || ((level->flags & 0xe0) != 0 && FreePlay != 0)) {
        level = Area_FindStatusLevel(world->area, NULL);
        g_unk00acc924 = level;
    }
    if (g_unklb1x00ab39dc != -1) {
        g_unklb1x00ab39e0 = 1;
    }
}

// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
struct Unk5dd1d0;

Unk5dd1d0 *FUN_005dd1d0(i32 id);
// GLOBAL: LEGOINDY 0x00acc908
extern u8 g_unk00acc908[];
// GLOBAL: LEGOINDY 0x00acc8c8
extern f32 g_unk_00acc8c8;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unklb1x_60f_100Mission {
    char pad0[0x12];
    i8 v;
};

// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern u8 *FindDoorEntry_005f6fd0(WORLDINFO_s *world, i32 a, i32 b, nuvec_s *pos);
// GLOBAL: LEGOINDY 0x00933ea0
extern i32 g_unk00933ea0;

// FUNCTION: LEGOINDY 0x005f1e30
void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level, f32 radius, f32 *distance) {
    nuvec_s position;
    if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
        u8 *door = (u8 *)FindDoorEntry_005f6fd0(world, -1, *(i16 *)((u8 *)level + 0x62), &position);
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

struct Unklb1x0060f2c0Menu {
    u8 pad00[0x34];
    i32 index; // 0x34
    u8 pad38[0x64 - 0x38];
    i32 i64; // 0x64
    i32 i68; // 0x68
};

typedef void (*LoadLevelFnlb1x0060f2c0)(LEVELDATA *, i32, i32, i32);

struct Unklb1x0060f330Menu {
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

// FUNCTION: LEGOINDY 0x005f2080
static i32 FUN_005f2080(i32 id, f32 t, i32 idx) {
    switch (g_unk00acc908[idx]) {
        case 1: {
            f32 ft = FRAMETIME;
            g_unk_00acc8c8 = g_unk_00acc8c8 + ft;
            if (g_unk_00acc8c8 >= t) {
                goto done;
            }
            return 0;
        }
        case 0:
            if (FUN_005dd1d0(id) != 0) {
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

// FUNCTION: LEGOINDY 0x005f20f0
void FUN_005f20f0(i32 id, i32 idx, f32 t) {
    if (FUN_005f2080(id, t, idx)) {
        CompleteLevel(WORLD);
    }
}

struct Unk_lb1x00509130 {
    char pad[0x6c];
    int field_6c;
    Unk_lb1x00509130 *Clear6c(void);
};
