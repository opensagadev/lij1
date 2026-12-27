// legogame/shop_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct NUANGVEC {
    i32 x;
    i32 y;
    i32 z;
};

void PlaySfx(char *name, nuvec_s *pos);

void GameCam_HitJudder(void);

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

struct ShopArg {
    char pad0[0x53b0];
    char *p;
};

struct ShopSub {
    char pad0[0x1334];
    i32 mode;
};

struct Unk004e59a0Ent {
    i16 id;
    u8 b2;
    char pad3[5];
    u32 f8;
};

// FUNCTION: LEGOINDY 0x004ebb50
void Shop_BuyCheatFx() {
    PlaySfx("Shop_BuyCheat", 0);
    GameCam_HitJudder();
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}

struct ShopSrc {
    u16 a;
    char pad2[2];
    u32 b;
    char pad8[0x1c - 8];
};

struct ShopDst {
    char pad0[0x60];
    u16 a;
    char pad62[2];
    u32 b;
    char pad68[0x74 - 0x68];
};

struct ShopObj {
    char pad0[0xc7c];
    ShopDst *dst;
};

i32 NuAtan2D(f32 dx, f32 dy);

struct nugspline_s *NuSplineFind(struct nugscn_s *scene, char *name);

struct Unklb1x_4e5_b70Spline {
    i16 count;
    char pad2[6];
    nuvec_s *pts;
};

struct Unklb1x_4e5_b70Shop {
    char pad0[0xc90];
    Unklb1x_4e5_b70Spline *top;
    Unklb1x_4e5_b70Spline *bottom;
    Unklb1x_4e5_b70Spline *codes;
    char padc9c[0xfc0 - 0xc9c];
    nuvec_s shelf_pos[6];
    nuvec_s sub_pos[7];
    char pad105c[0x13f4 - 0x105c];
    u16 angle;
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);

i32 NuAtan2D(f32 dx, f32 dy);

void *NuSplineFind(void *scene, char *name);

struct ShopCheatData {
    char pad0[4];
    i16 *text;
    u64 flags;
};

struct ShopCheat {
    ShopCheatData *data;
    u32 price;
    char pad8[7];
    i8 area;
    char *name;
    i16 *desc;
    char pad18;
    i8 brick;
    char pad1a[2];
};

struct ShopCheatSystem {
    ShopCheat *cheats;
    i32 count;
};

struct ShopListItem {
    char pad0[0x40];
    char name[0x20];
    u16 id;
    u8 type;
    u8 unlocked;
    u32 price;
    char special[0xc];
};

// from lb1 legogame/shop_unk.cpp
// FUNCTION: LEGOINDY 0x004ec060
static void FUN_004ec060(struct nugscn_s *scene, char *name, i32 count, struct nugspline_s **out, u16 *angle) {
    *out = NuSplineFind(scene, name);
    if (*out != 0) {
        if (((Unklb1x_4e5_b70Spline *)*out)->count != count) {
            *out = 0;
            return;
        }
        nuvec_s *pts = ((Unklb1x_4e5_b70Spline *)*out)->pts;
        *angle = NuAtan2D(pts[5].x - pts[0].x, pts[5].z - pts[0].z) - 0x4000;
    }
}

void Unk_InlineUser_004ec060(struct nugscn_s *scene, char *name, i32 count, struct nugspline_s **out, u16 *angle) {
    FUN_004ec060(scene, name, count, out, angle);
    FUN_004ec060(scene, name, count, out + 1, angle + 1);
}

// FUNCTION: LEGOINDY 0x004ec7f0
void FUN_004ec7f0(char *obj) {
    char *sp = obj + 0x104;
    void *spline;
    for (char c = 'a'; c <= 'z'; c++, sp += 12) {
        char name[16];
        memset(name, 0, sizeof(name));
        NuSPrintf(name, "shop_%c", c);
        if (NuSpecialFind(WORLD->scn140, (nuhspecial_s *)sp, name, 1)) {
            NuSpecialSetVisibility(sp, 0);
        }
    }
    sp = obj + 0x23c;
    for (char c = '0'; c <= '9'; c++, sp += 12) {
        char name[16];
        memset(name, 0, sizeof(name));
        NuSPrintf(name, "shop_%c", c);
        if (NuSpecialFind(WORLD->scn140, (nuhspecial_s *)sp, name, 1)) {
            NuSpecialSetVisibility(sp, 0);
        }
    }
    spline = NuSplineFind(WORLD->scn140, "codes_spline");
    *(void **)(obj + 0xfc) = spline;
    if (spline != 0) {
        if (*(i16 *)spline != 6) {
            *(void **)(obj + 0xfc) = 0;
        } else {
            f32 *pts = *(f32 **)((char *)spline + 8);
            *(i16 *)(obj + 0x2b4) = NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
        }
    }
    WORLDINFO_s *world = WORLD;
    *(void **)(obj + 0x100) = NuSplineFind(world->scn140, "codes_cam");
}

// FUNCTION: LEGOINDY 0x004ec9e0
void FUN_004ec9e0(char *obj) {
    char *sp = obj + 0x84;
    for (char c = '0'; c <= '9'; c++, sp += 0xc) {
        char name[16];
        memset(name, 0, sizeof(name));
        NuSPrintf(name, "cutscene_%c", c);
        if (NuSpecialFind(WORLD->scn140, (nuhspecial_s *)sp, name, 1)) {
            NuSpecialSetVisibility(sp, 0);
        }
    }
}

struct Unklb1x004e68c0Shop {
    char pad0[0x1320];
    char *cheat_name;
    f32 cheat_timer;
};

struct Unklb1x_4e7_0a0V3 {
    u32 x, y, z;
};

extern "C" void *__cdecl memset(void *p, int c, size_t n);

struct ShopRecord {
    char name[0x40];
    char special_name[0x20];
    u16 id;
    u8 type;
    u8 unlocked;
    i32 price;
    Unklb1x_4e7_0a0V3 special;
};

struct ShopData {
    char pad0[0x104];
    Unklb1x_4e7_0a0V3 letters[(0x628 - 0x104) / 0xc]; // 0x104
    char pad620[0x628 - 0x620];
    i32 cheat_count;                   // 0x628
    Unklb1x_4e5_b70Spline *characters; // 0x62c
    void *character_cam;               // 0x630
    void *character_spline;            // 0x634
    u16 character_angle;               // 0x638
    char pad63a[2];
    i32 character_count;   // 0x63c
    void *cutscene_spline; // 0x640
    void *cutscene_cam;    // 0x644
    char pad648[0x9ac - 0x648];
    i32 suit_count;              // 0x9ac
    Unklb1x_4e5_b70Spline *cam;  // 0x9b0
    nuvec_s *cam_from;           // 0x9b4
    nuvec_s *cam_to;             // 0x9b8
    ShopRecord categories[6];    // 0x9bc
    ShopRecord *cheats;          // 0xc74
    u16 *cheat_angles;           // 0xc78
    ShopRecord *character_items; // 0xc7c
    ShopRecord *hints;           // 0xc80
    void *pc84;                  // 0xc84
    ShopRecord *cutscenes;       // 0xc88
    ShopRecord *suits;           // 0xc8c
    char padc90[0xca0 - 0xc90];
    u32 codes[199]; // 0xca0
    char padfbc[0x1008 - 0xfbc];
    Unklb1x_4e7_0a0V3 sub_pos[7]; // 0x1008
    f32 f105c, f1060, f1064, f1068, f106c, f1070, f1074, f1078;
    f32 f107c, f1080, f1084, f1088, f108c, f1090;
    f32 f1094[6];                       // 0x1094
    f32 f10ac[6];                       // 0x10ac
    f32 f10c4[6];                       // 0x10c4
    f32 f10dc[6];                       // 0x10dc
    f32 f10f4[6];                       // 0x10f4
    f32 f110c[6];                       // 0x110c
    Unklb1x_4e7_0a0V3 hint_pos[7];      // 0x1124
    Unklb1x_4e7_0a0V3 character_pos[7]; // 0x1178
    Unklb1x_4e7_0a0V3 cheat_pos[7];     // 0x11cc
    Unklb1x_4e7_0a0V3 letter_pos[7];    // 0x1220
    Unklb1x_4e7_0a0V3 cutscene_pos[7];  // 0x1274
    Unklb1x_4e7_0a0V3 suit_pos[7];      // 0x12c8
    void *cutscene_player;              // 0x131c
    char pad1320[0x1338 - 0x1320];
    i32 hint_ring[7];      // 0x1338
    i32 character_ring[7]; // 0x1354
    i32 cheat_ring[7];     // 0x1370
    i32 letter_ring[7];    // 0x138c
    i32 cutscene_ring[7];  // 0x13a8
    i32 suit_ring[7];      // 0x13c4
    char pad13e0[0x13f8 - 0x13e0];
    i32 character_codes; // 0x13f8
    i32 cheat_codes;     // 0x13fc
    i32 suit_codes;      // 0x1400
};

struct Unklb1x_4e8_3f0Obj {
    char pad0[0x60];
    u16 f60;
};

typedef int (*Unk4ecaa0Fn)(int);
// GLOBAL: LEGOINDY 0x0091a584
extern i32 g_unk0091a584;
// GLOBAL: LEGOINDY 0x009c49a0
static i32 g_unk009c49a0 = 0;

struct Unklb1x004e8b70Item {
    char pad0[0x60];
    u16 id;
    char pad62[6];
    char name[0xc];
};

struct Unklb1x004e8b70Shop {
    char pad0[0xc74];
    Unklb1x004e8b70Item *items2;
    char padc78[4];
    Unklb1x004e8b70Item *items1;
    Unklb1x004e8b70Item *items0;
    char padc84[4];
    Unklb1x004e8b70Item *items4;
    Unklb1x004e8b70Item *items5;
};

typedef int (*Unk4ecaa0Fn)(int);
// GLOBAL: LEGOINDY 0x009c49a4
static i32 g_unk009c49a4 = 0, g_unk009c49a8 = 0, g_unk009c49ac = 0;

struct Unklb1x004e8d90Item {
    char pad0[0x60];
    u16 id;
    u8 type;
    u8 unlocked;
    i32 price;
    char pad68[0xc];
};

struct Unklb1x004e8d90Shop {
    char pad0[0xc74];
    Unklb1x004e8d90Item *i74;
    i32 pad78;
    Unklb1x004e8d90Item *i7c;
    Unklb1x004e8d90Item *i80;
    i32 pad84;
    Unklb1x004e8d90Item *i88;
    Unklb1x004e8d90Item *i8c;
    char pad90[0x131c - 0xc90];
    i32 f131c;
    char pad1320[0x1344 - 0x1320];
    i32 f1344;
    char pad1348[0x13d0 - 0x1348];
    i32 f13d0;
};

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct Unklb1x004ec710Spline {
    i32 pad0[2];
    nuvec_s *pts;
};

struct Unklb1x004ec710Shop {
    char pad0[0x62c];
    Unklb1x004ec710Spline *spline;
    char pad630[0x638 - 0x630];
    u16 yrot;
    u16 pad63a;
    i32 num;
    char pad640[0xc7c - 0x640];
    Unklb1x004e8d90Item *items;
    char padc80[0x1328 - 0xc80];
    f32 time;
    f32 dur;
    i32 mode;
};

void (*ShopDrawPanelFn)(void) = 0;

i32 SHOPACTIVE = 0;

void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);

void NuMtxScaleVU0(numtx_s *matrix, nuvec_s *scale);

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);

// from lb1 legogame/shop_unk.cpp

// from lb1 legogame/shop_unk.cpp
// FUNCTION: LEGOINDY 0x004ecf20
static void FUN_004ecf20(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot, f32 extra) {
    f32 s[3];
    i32 r[3];
    f32 m[16];
    if (pos != 0 && NuSpecialExistsFn((nuhspecial_s *)sp) != 0) {
        r[0] = xrot;
        r[1] = yrot;
        r[2] = zrot;
        NuMtxSetRotateXYZVU0((numtx_s *)m, (NUANGVEC *)r);
        s[0] = s[1] = s[2] = scale;
        if (extra != 0.0f) {
            s[0] = extra + scale;
        }
        NuMtxScaleVU0((numtx_s *)m, (nuvec_s *)s);
        *(nuvec_s *)(m + 12) = *(nuvec_s *)pos;
        m[13] = m[13] + ypush;
        NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)m);
    }
}

void Unk_InlineUser_004ecf20(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot, f32 extra) {
    FUN_004ecf20(sp, pos, scale, ypush, xrot, yrot, zrot, extra);
}

// FUNCTION: LEGOINDY 0x004ed010
static void Shop_DrawItem(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    f32 s[3];
    i32 r[3];
    f32 m[16];
    if (item != 0 && pos != 0 && NuSpecialExistsFn((nuhspecial_s *)(item + 0x68)) != 0) {
        r[0] = xrot;
        r[1] = yrot;
        r[2] = zrot;
        NuMtxSetRotateXYZVU0((numtx_s *)m, (NUANGVEC *)r);
        s[0] = s[1] = s[2] = scale;
        NuMtxScaleVU0((numtx_s *)m, (nuvec_s *)s);
        *(nuvec_s *)(m + 12) = *(nuvec_s *)pos;
        m[13] = m[13] + ypush;
        if (opaque != 0) {
            NuSpecialDrawAt((nuhspecial_s *)(item + 0x68), (numtx_s *)m);
        } else {
            NuSpecialDrawAtAlpha(item + 0x68, m, alpha);
        }
    }
}

void Unk_InlineUser_004ed010(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    Shop_DrawItem(item, pos, scale, alpha, opaque, ypush, xrot, yrot, zrot);
}

// FUNCTION: LEGOINDY 0x004f5a90
void DrawShopPanel(void) {
    if (SHOPACTIVE != 0 && ShopDrawPanelFn != NULL) {
        ShopDrawPanelFn();
    }
}

// FUNCTION: LEGOINDY 0x004f61a0
void Unk004f61a0() {
    g_unk009c49a0 = 0;
    g_unk009c49a4 = 0;
    g_unk009c49a8 = 0;
    g_unk009c49ac = 0;
    memset(&g_unk0091a584, 'A', 6);
}

struct ShopStickEdges {
    u8 pressed[4];
    u8 held[4];
    u8 menu_a;
    u8 menu_b;
};

// The auto-repeat delay; its constructor gives the guarded static init.
struct ShopRepeatDelay {
    f32 time;

    ShopRepeatDelay() : time(0.0f) {
    }
};

struct Unklb1x_4e9_4e0Row {
    u32 w[21];
};

struct ShopStickIn {
    u8 p0, p1, p2, p3, h0, h1, h2, h3, a, b;
};
struct nuvec_s;

void Shop_BuyCheatFx();

struct InteractiveDisplayManager {
    static void *IsDisplayOfClassRegistered(char const *name);
};

struct Unklb1x004efda0Obj {
    char pad0[8];
    nuvec_s *pos;
};

struct Unklb1x004efda0List {
    i16 count;
    char pad2[6];
    nuvec_s *points;
};
