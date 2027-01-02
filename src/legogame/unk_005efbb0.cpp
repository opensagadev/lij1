// legogame/unk_005efbb0.cpp: ported from lb1.
#include <new>
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00936094 = 0.1f;
f32 g_unk00936098 = 0.25f;
i32 g_unk009360c4 = -1;
extern "C" {
    i32 LEGOMENU_NEWGAME = -1;
}
i32 g_unk009360cc = -1;
i32 g_unk009360d0 = -1;
i32 g_unk009360d8 = -1;
i32 g_unk009360dc = -1;
i32 g_unk009360e0 = -1;
i32 g_unk009360e4 = -1;
i32 g_unk009360e8 = -1;
i32 g_unk009360ec = -1;
i32 g_unk009630b0 = -1;
i32 g_unk009360f4 = -1;
i32 g_unk009360f8 = -1;
i32 g_unk009360fc = -1;
i32 g_unk00936100 = -1;
i32 g_unk00936104 = -1;
i32 g_unk00936108 = -1;
i32 g_unk0093610c = -1;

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
struct PART_s;

struct Unklb1x00492cb0 {
    void SetPos(const f32 *v);
};

struct AILOCATORSET_s {
    char name[0x10];
    i8 locator_count;
    u8 pad11[3];
    u8 *locator_entries;
};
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

struct Unk00506c50Anim {
    u8 pad0[0x4c];
    f32 f4c;
};

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/leveldata_unk.h"

typedef struct MENU_s {
    u32 pad0[0x94 / 4];
    f32 draw_x; // 0x94
} MENU;

extern "C" i32 Paused;
extern i32 PauseMenus_Align;
extern "C" f32 PauseMenus_X;
extern "C" i32 dme_align;
extern "C" u8 MenuA;

void DrawMenuEntryEx(MENU *menu, char *text, i32 alpha);

struct VuVector {
    f32 x, y, z, w;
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

__declspec(noinline) void GameDrawMenuEntry(MENU_s *menu, char *text) {
    if (Paused != 0) {
        dme_align = PauseMenus_Align;
        menu->draw_x = PauseMenus_X;
    }
    DrawMenuEntryEx(menu, text, MenuA);
}

struct Unk00ad793c {
    i16 menu;
    u16 pad2;
    u32 pad4[(0xe0 - 4) / 4];
};

struct Unk0096f9c0 {
    i32 id;
    u32 pad4[(0x1c - 4) / 4];
};

extern i32 GameMenuLevel;
extern Unk00ad793c g_unk00ad793c[];
extern Unk0096f9c0 MenuInfo[];

extern "C" i32 GetMenuID() {
    i16 menu = g_unk00ad793c[GameMenuLevel].menu;
    if (menu == -1) {
        return -1;
    }
    return MenuInfo[menu].id;
}

extern "C" i32 GetParentMenuID() {
    i32 i = GameMenuLevel;
    if (i <= 1) {
        return -1;
    }
    i--;
    i16 menu = g_unk00ad793c[i].menu;
    if (menu == -1) {
        return -1;
    }
    return MenuInfo[g_unk00ad793c[i].menu].id;
}

struct PlayerView_005efc60 {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x150c - 0x200];
    u16 w;
    u8 pad150e[0x1510 - 0x150e];
};

extern "C" GameObject_s *Player[8];
extern i16 HubFreePlayModel[2];
extern u8 HubMissionActive0[];

// from lb1 legogame/unk_0060ce80.cpp
void MakeMenuPacket() {
    i32 i = 0;
    do {
        PlayerView_005efc60 *p = (PlayerView_005efc60 *)Player[i];
        if (p != NULL) {
            HubFreePlayModel[i] = p->w;
            HubMissionActive0[i] = (p->flags >> 7) & 1;
        } else {
            HubFreePlayModel[i] = 0xffff;
            HubMissionActive0[i] = 0;
        }
        HubMissionActive0[i + 2] = 0;
        i++;
    } while (i < 2);
}

struct PlayerView_lb1x0060cfb0 {
    char pad0[0x1fc];
    u32 flags;
    char pad1[0x15b0 - 0x200];
    u16 w;
};

void Unk_005efcc0(void) {
}

void Unk_005efcd0(void) {
}

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

typedef void (*LEVELFIXUPFN)(void);

typedef struct LEVELFIXUP {
    char *name;
    LEVELDATA **level;
    LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

typedef struct LEVELOBJECT {
    u8 kind;
    u8 pad_01;
    u16 reflection;
    char *name;
} LEVELOBJECT;

struct LEVELSPLINE {
    struct nugscn_s **scene;
    const char *name;
    u16 min_points;
    u16 max_points;
    i16 level;
    i16 area;
};
struct Unklb1x_60f_100Mission;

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

struct Unklb1x_60f_100Mission {
    char pad0[0x12];
    i8 v;
};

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

struct Unk_lb1x00509130 {
    char pad[0x6c];
    int field_6c;
    Unk_lb1x00509130 *Clear6c(void);
};
