// legogame/shop_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"

struct NUANGVEC {
    i32 x;
    i32 y;
    i32 z;
};

extern "C" void PlaySfx(char *name, nuvec_s *pos);

extern "C" void GameCam_HitJudder(void);

extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

struct ShopArg {
    u8 pad0[0x532c - 0x0];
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

void Shop_BuyCheatFx() {
    PlaySfx("Shop_BuyCheat", 0);
    GameCam_HitJudder();
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}

struct ShopDst {
    char pad0[0x60];
    u16 a;
    char pad62[2];
    u32 b;
    char pad68[0x74 - 0x68];
};

struct ShopObj {
    u8 pad0[0xb40 - 0x0];
    ShopDst *dst;
};

struct ShopSrc {
    u16 a;
    char pad2[2];
    u32 b;
    char pad8[0x1c - 8];
};

struct UnkCollection4f7920 {
    ShopSrc *list;
    u16 columns, count;
    u8 pad08[0x18 - 8];
};

extern UnkCollection4f7920 g_unk009c58ec;

extern "C" i32 NuAtan2D(f32 dx, f32 dy);

extern "C" struct nugspline_s *NuSplineFind(struct nugscn_s *scene, char *name);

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

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);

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

struct CHEATSYSTEM_s;
extern CHEATSYSTEM_s *CheatSystem;
extern GAMESAVE_s *Game_;
void UnlockCheat(i32 cheat);

typedef struct CHEAT_s {
    char *name; // 0x0
    u8 pad4[0x8 - 0x4];
    u64 flags; // 0x8
} CHEAT_s;

i32 Cheat_SetOn(struct CHEAT_s *cheat, i32 on, i32 unused);

void Unk_InlineUser_004ec060(struct nugscn_s *scene, char *name, i32 count, struct nugspline_s **out, u16 *angle) {
    FUN_004ec060(scene, name, count, out, angle);
    FUN_004ec060(scene, name, count, out + 1, angle + 1);
}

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

struct Unk004ecaa0Shop {
    u8 pad0[0x11c0 - 0x0];
    char *cheat_name;
    f32 cheat_timer;
};

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeSubtitleY;
extern "C" f32 FRAMETIME;

// from lb1 legogame/shop_unk.cpp
void Unk004ecaa0() {
    Unk004ecaa0Shop *s = (Unk004ecaa0Shop *)WORLD->shop;
    if (s != 0 && s->cheat_timer > 0.0f) {
        if (s->cheat_name != 0 && s->cheat_timer < 3.1499998569488525 && NuFmod(s->cheat_timer, 0.35f) < 0.175f) {
            SmartTextEx(s->cheat_name, 0.0f, (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f, 0.8f, 0.8f, 0.8f, 0, 0, 255, 0,
                        1.7f, 1, 0, 0, 128);
        }
        s->cheat_timer -= FRAMETIME;
    }
}

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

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

extern TIMER_s GameTimer;

struct COLLECTID {
    i16 id; // 0x0
    u8 pad2[0x1c - 0x2];
};

COLLECTID *CollectIDUnlocked(i32 id);

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

void NuMtxSetScale(NUMTX *m, NUVEC *s);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

static void NuMtxRotateXInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

static void NuMtxRotateZInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

// from lb1 legogame/shop_unk.cpp
static void FUN_004ecbe0(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    char *s = (char *)WORLD->shop;
    if (s != 0) {
        pos[2] = (f32)(pos[2] + (f64)0.4f);
        if (*(i32 *)(s + 0x564) > 0) {
            if (NuSpecialExistsFn((nuhspecial_s *)(s + 0xc)) != 0) {
                i32 id;
                i32 unavail;
                f32 alpha;
                f32 sc[3];
                f32 m[16];
                i32 icon;
                if (item == s + 0x880) {
                    item = *(char **)(s + 0xb40) -
                           (i32)(NuFmod(GameTimer.time_elapsed, (f32)(*(i32 *)(s + 0x564) * (f64)0.2f)) / (f64)-0.2f) * 0x74;
                }
                id = *(u16 *)(item + 0x60);
                unavail = 1;
                if (CollectIDUnlocked(id) != 0 && item[0x63] == 1) {
                    unavail = 0;
                }
                alpha = CollectIDUnlocked(id) != 0 ? 1.0f : 0.5f;
                sc[0] = sc[1] = sc[2] = (f32)(scale * 3.0);
                NuMtxSetScale((numtx_s *)m, (nuvec_s *)sc);
                pos[0] = (f32)(pos[0] - (f64)0.02f);
                pos[2] = (f32)(pos[2] - (f64)0.4f);
                NuMtxTranslate((numtx_s *)m, (nuvec_s *)pos);
                m[13] = m[13] + ypush;
                NuSpecialDrawAtAlpha((nuhspecial_s *)(s + 0xc), (numtx_s *)m, 1.0f);
                sc[0] = sc[1] = sc[2] = scale;
                NuMtxSetScale((numtx_s *)m, (nuvec_s *)sc);
                NuMtxRotateXInline(m, xrot);
                NuMtxRotateYInline(m, yrot);
                NuMtxRotateZInline(m, zrot);
                pos[0] = (f32)(pos[0] + (f64)0.02f);
                NuMtxTranslate((numtx_s *)m, (nuvec_s *)pos);
                m[13] = m[13] + ypush;
                icon = *(i16 *)((char *)CDataList + id * 0x48 + 0x16);
                if (icon != -1) {
                    if (unavail != 0) {
                        icon = icon + 1;
                    }
                    if (((char *)(WORLD)->lev_objs)[icon * 16 + 0xe]) {
                        NuSpecialDrawAtAlpha((nuhspecial_s *)((char *)(WORLD)->lev_objs + icon * 16), (numtx_s *)m, alpha);
                    }
                }
            }
        }
    }
}

void Unk_InlineUser_004ecbe0(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    FUN_004ecbe0(item, pos, scale, ypush, xrot, yrot, zrot);
}

struct Unklb1x004e68c0Shop {
    char pad0[0x1320];
    char *cheat_name;
    f32 cheat_timer;
};

struct Unklb1x_4e7_0a0V3 {
    u32 x, y, z;
};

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
    u8 pad0[0x2c - 0x0];
    Unklb1x_4e7_0a0V3 letters[(0x628 - 0x104) / 0xc];
    u8 pad548[0x550 - 0x548];
    i32 cheat_count;                   // 0x550
    Unklb1x_4e5_b70Spline *characters; // 0x554
    void *character_cam;               // 0x558
    void *character_spline;            // 0x55c
    u16 character_angle;               // 0x560
    u8 pad562[0x564 - 0x562];
    i32 character_count;   // 0x564
    void *cutscene_spline; // 0x568
    void *cutscene_cam;    // 0x56c
    u8 pad570[0x7fc - 0x570];
    i32 suit_count;             // 0x7fc
    Unklb1x_4e5_b70Spline *cam; // 0x800
    nuvec_s *cam_from;          // 0x804
    nuvec_s *cam_to;            // 0x808
    ShopRecord categories[6];   // 0x80c
    u8 padac4[0xb38 - 0xac4];
    ShopRecord *cheats;          // 0xb38
    u16 *cheat_angles;           // 0xb3c
    ShopRecord *character_items; // 0xb40
    ShopRecord *hints;           // 0xb44
    void *pc84;                  // 0xb48
    ShopRecord *cutscenes;       // 0xb4c
    ShopRecord *suits;           // 0xb50
    u8 padb54[0xb64 - 0xb54];
    u32 codes[199]; // 0xb64
    u8 pade80[0xe90 - 0xe80];
    Unklb1x_4e7_0a0V3 sub_pos[7]; // 0xe90
    f32 f0ee4, f0ee8, f0eec, f0ef0, f0ef4, f0ef8, f0efc, f0f00;
    f32 f0f04, f0f08, f0f0c, f0f10, f0f14, f0f18;
    u8 padf1c[0xf20 - 0xf1c];
    f32 f0f20[6]; // 0xf20
    f32 f0f38[6]; // 0xf38
    u8 padf50[0xf58 - 0xf50];
    f32 f0f58[6]; // 0xf58
    f32 f0f70[6]; // 0xf70
    u8 padf88[0xf90 - 0xf88];
    f32 f0f90[6]; // 0xf90
    u8 padfa8[0xfac - 0xfa8];
    f32 f0fac[6];                       // 0xfac
    Unklb1x_4e7_0a0V3 hint_pos[7];      // 0xfc4
    Unklb1x_4e7_0a0V3 character_pos[7]; // 0x1018
    Unklb1x_4e7_0a0V3 cheat_pos[7];     // 0x106c
    Unklb1x_4e7_0a0V3 letter_pos[7];    // 0x10c0
    Unklb1x_4e7_0a0V3 cutscene_pos[7];  // 0x1114
    Unklb1x_4e7_0a0V3 suit_pos[7];      // 0x1168
    void *cutscene_player;              // 0x11bc
    u8 pad11c0[0x11d8 - 0x11c0];
    i32 hint_ring[7];      // 0x11d8
    i32 character_ring[7]; // 0x11f4
    i32 cheat_ring[7];     // 0x1210
    i32 letter_ring[7];    // 0x122c
    i32 cutscene_ring[7];  // 0x1248
    i32 suit_ring[7];      // 0x1264
    u8 pad1280[0x1298 - 0x1280];
    i32 character_codes; // 0x1298
    i32 cheat_codes;     // 0x129c
};

struct Unklb1x_4e8_3f0Obj {
    char pad0[0x60];
    u16 f60;
};

typedef int (*Unk4ecaa0Fn)(int);
extern i32 g_unk0091a584;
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

extern "C" void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);

extern "C" void NuMtxScaleVU0(numtx_s *matrix, nuvec_s *scale);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);

// from lb1 legogame/shop_unk.cpp

// from lb1 legogame/shop_unk.cpp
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

extern f32 g_unk00943e84;
void FUN_004e6a00(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot);
extern f32 g_unk009ccd98;
extern f32 g_unk00943e80;
void FUN_004e6c90(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot, f32 extra);
extern f32 g_unk00943e7c;

extern f32 g_unk009c490c;
extern f32 g_unk009c491c;
extern i32 g_unk009c48e0;
extern f32 g_unk009c4984;
extern f32 g_unk009c4974;
extern f32 g_unk009c48d8;
extern f32 g_unk009c48f0;
extern f32 g_unk009c48f4;
extern f32 g_unk009c48f8;
extern f32 g_unk009c4900;
extern f32 g_unk009c4904;
extern f32 g_unk009c4908;

// from lb1 legogame/shop_unk.cpp
// Shifts the sub-shelf one item right and slides the items across
// (MoveSubItemsRight in saga).
static i32 FUN_004ef720(char *shop, char *pos, char *grid, i32 count) {
    i32 *ids = (i32 *)grid;
    nuvec_s *positions = (nuvec_s *)pos;
    f32 t;
    f32 phase;
    f32 reverse_phase;
    if (*(f32 *)(shop + 0x11c8) <= 0.0f) {
        for (i32 i = 0; i < 6; ++i) {
            ids[i] = ids[i + 1];
        }
        ++ids[6];
        if (ids[6] >= count) {
            ids[6] = 0;
        }
        positions[0] = ((nuvec_s *)(shop + 0xe90))[0];
        positions[1] = ((nuvec_s *)(shop + 0xe90))[1];
        positions[2] = ((nuvec_s *)(shop + 0xe90))[2];
        positions[3] = ((nuvec_s *)(shop + 0xe90))[3];
        positions[4] = ((nuvec_s *)(shop + 0xe90))[4];
        positions[5] = ((nuvec_s *)(shop + 0xe90))[5];
        positions[6] = ((nuvec_s *)(shop + 0xe90))[6];
        *(f32 *)(shop + 0x11c8) = 0.0f;
        g_unk009c490c = g_unk009c491c;
        g_unk009c48e0 = 0;
        g_unk009c4984 = g_unk009c4974;
        g_unk009c48d8 = g_unk009c491c;
        *(f32 *)(shop + 0xef8) = *(f32 *)(shop + 0xef4);
        *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0);
        *(f32 *)(shop + 0xf00) = *(f32 *)(shop + 0xef4);
        g_unk009c48f0 = 0.0f;
        g_unk009c48f4 = 0.4f;
        g_unk009c48f8 = 0.8f;
        g_unk009c4900 = 0.8f;
        g_unk009c4904 = 0.4f;
        g_unk009c4908 = 0.0f;
        return 1;
    }
    t = 1.0f - *(f32 *)(shop + 0x11c8) / *(f32 *)(shop + 0x11cc);
    phase = t;
    reverse_phase = 1.0f - t;
    t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
    nuvec_s *shelf = (nuvec_s *)(shop + 0xe90);
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[1].x = shelf[1].x + (shelf[0].x - shelf[1].x) * t;
    positions[1].y = shelf[1].y + (shelf[0].y - shelf[1].y) * t;
    positions[1].z = shelf[1].z + (shelf[0].z - shelf[1].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[2].x = shelf[2].x + (shelf[1].x - shelf[2].x) * t;
    positions[2].y = shelf[2].y + (shelf[1].y - shelf[2].y) * t;
    positions[2].z = shelf[2].z + (shelf[1].z - shelf[2].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[3].x = shelf[3].x + (shelf[2].x - shelf[3].x) * t;
    positions[3].y = shelf[3].y + (shelf[2].y - shelf[3].y) * t;
    positions[3].z = shelf[3].z + (shelf[2].z - shelf[3].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[4].x = shelf[4].x + (shelf[3].x - shelf[4].x) * t;
    positions[4].y = shelf[4].y + (shelf[3].y - shelf[4].y) * t;
    positions[4].z = shelf[4].z + (shelf[3].z - shelf[4].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[5].x = shelf[5].x + (shelf[4].x - shelf[5].x) * t;
    positions[5].y = shelf[5].y + (shelf[4].y - shelf[5].y) * t;
    positions[5].z = shelf[5].z + (shelf[4].z - shelf[5].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[6].x = shelf[6].x + (shelf[5].x - shelf[6].x) * t;
    positions[6].y = shelf[6].y + (shelf[5].y - shelf[6].y) * t;
    positions[6].z = shelf[6].z + (shelf[5].z - shelf[6].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c4984 = g_unk009c4974 + (g_unk009c491c - g_unk009c4974) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c48d8 = g_unk009c491c + (g_unk009c4974 - g_unk009c491c) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0) + (*(f32 *)(shop + 0xef4) - *(f32 *)(shop + 0xef0)) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xf00) = *(f32 *)(shop + 0xef4) + (*(f32 *)(shop + 0xef0) - *(f32 *)(shop + 0xef4)) * t;
    g_unk009c48f0 = reverse_phase;
    g_unk009c4908 = phase;
    return 0;
}

i32 Unk_InlineUser_004ef720(char *shop, char *pos, char *grid, i32 count) {
    return FUN_004ef720(shop, pos, grid, count);
}

// from lb1 legogame/shop_unk.cpp
// Shifts the sub-shelf one item left and slides the items across
// (MoveSubItemsLeft in saga).
static i32 FUN_004effb0(char *shop, char *pos, char *grid, i32 count) {
    i32 *ids = (i32 *)grid;
    nuvec_s *positions = (nuvec_s *)pos;
    f32 t;
    f32 phase;
    f32 reverse_phase;
    if (*(f32 *)(shop + 0x11c8) <= 0.0f) {
        for (i32 i = 6; i > 0; --i) {
            ids[i] = ids[i - 1];
        }
        --ids[0];
        if (ids[0] < 0) {
            ids[0] = count - 1;
        }
        positions[0] = ((nuvec_s *)(shop + 0xe90))[0];
        positions[1] = ((nuvec_s *)(shop + 0xe90))[1];
        positions[2] = ((nuvec_s *)(shop + 0xe90))[2];
        positions[3] = ((nuvec_s *)(shop + 0xe90))[3];
        positions[4] = ((nuvec_s *)(shop + 0xe90))[4];
        positions[5] = ((nuvec_s *)(shop + 0xe90))[5];
        positions[6] = ((nuvec_s *)(shop + 0xe90))[6];
        *(f32 *)(shop + 0x11c8) = 0.0f;
        g_unk009c490c = g_unk009c491c;
        g_unk009c48e0 = 0;
        g_unk009c4984 = g_unk009c4974;
        g_unk009c48d8 = g_unk009c491c;
        *(f32 *)(shop + 0xef8) = *(f32 *)(shop + 0xef4);
        *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0);
        *(f32 *)(shop + 0xf00) = *(f32 *)(shop + 0xef4);
        g_unk009c48f0 = 0.0f;
        g_unk009c48f4 = 0.4f;
        g_unk009c48f8 = 0.8f;
        g_unk009c4900 = 0.8f;
        g_unk009c4904 = 0.4f;
        g_unk009c4908 = 0.0f;
        return 1;
    }
    t = 1.0f - *(f32 *)(shop + 0x11c8) / *(f32 *)(shop + 0x11cc);
    phase = t;
    reverse_phase = 1.0f - t;
    t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
    nuvec_s *shelf = (nuvec_s *)(shop + 0xe90);
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[5].x = shelf[5].x + (shelf[6].x - shelf[5].x) * t;
    positions[5].y = shelf[5].y + (shelf[6].y - shelf[5].y) * t;
    positions[5].z = shelf[5].z + (shelf[6].z - shelf[5].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[4].x = shelf[4].x + (shelf[5].x - shelf[4].x) * t;
    positions[4].y = shelf[4].y + (shelf[5].y - shelf[4].y) * t;
    positions[4].z = shelf[4].z + (shelf[5].z - shelf[4].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[3].x = shelf[3].x + (shelf[4].x - shelf[3].x) * t;
    positions[3].y = shelf[3].y + (shelf[4].y - shelf[3].y) * t;
    positions[3].z = shelf[3].z + (shelf[4].z - shelf[3].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[2].x = shelf[2].x + (shelf[3].x - shelf[2].x) * t;
    positions[2].y = shelf[2].y + (shelf[3].y - shelf[2].y) * t;
    positions[2].z = shelf[2].z + (shelf[3].z - shelf[2].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[1].x = shelf[1].x + (shelf[2].x - shelf[1].x) * t;
    positions[1].y = shelf[1].y + (shelf[2].y - shelf[1].y) * t;
    positions[1].z = shelf[1].z + (shelf[2].z - shelf[1].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[0].x = shelf[0].x + (shelf[1].x - shelf[0].x) * t;
    positions[0].y = shelf[0].y + (shelf[1].y - shelf[0].y) * t;
    positions[0].z = shelf[0].z + (shelf[1].z - shelf[0].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c490c = g_unk009c491c + (g_unk009c4974 - g_unk009c491c) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c4984 = g_unk009c4974 + (g_unk009c491c - g_unk009c4974) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xef8) = *(f32 *)(shop + 0xef4) + (*(f32 *)(shop + 0xef0) - *(f32 *)(shop + 0xef4)) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0) + (*(f32 *)(shop + 0xef4) - *(f32 *)(shop + 0xef0)) * t;
    g_unk009c48f0 = phase;
    g_unk009c4908 = reverse_phase;
    return 0;
}

i32 Unk_InlineUser_004effb0(char *shop, char *pos, char *grid, i32 count) {
    return FUN_004effb0(shop, pos, grid, count);
}

// from lb1 legogame/shop_unk.cpp
// Shifts the grid down one row and slides the items across.
static i32 FUN_004f0840(char *shop, char *pos, char *grid, i32 count) {
    i32 *ids = (i32 *)grid;
    nuvec_s *positions = (nuvec_s *)pos;
    f32 t;
    f32 reverse_phase;
    f32 phase;
    if (*(f32 *)(shop + 0x11c8) <= 0.0f) {
        for (i32 i = 0; i < 6; ++i) {
            ids[i] = ids[i + 1] + 5;
            if (ids[i] >= count) {
                ids[i] = ids[i - 1] - 5;
            }
        }
        if (ids[0] != ids[3] - 3) {
            ids[0] = ids[3] - 3;
        }
        if (ids[6] != ids[3] + 3) {
            ids[6] = ids[3] + 3;
        }
        positions[0] = ((nuvec_s *)(shop + 0xe90))[0];
        positions[1] = ((nuvec_s *)(shop + 0xe90))[1];
        positions[2] = ((nuvec_s *)(shop + 0xe90))[2];
        positions[3] = ((nuvec_s *)(shop + 0xe90))[3];
        positions[4] = ((nuvec_s *)(shop + 0xe90))[4];
        positions[5] = ((nuvec_s *)(shop + 0xe90))[5];
        positions[6] = ((nuvec_s *)(shop + 0xe90))[6];
        *(f32 *)(shop + 0x11c8) = 0.0f;
        g_unk009c490c = g_unk009c491c;
        g_unk009c48e0 = 0;
        g_unk009c4984 = g_unk009c4974;
        g_unk009c48d8 = g_unk009c491c;
        *(f32 *)(shop + 0xef8) = *(f32 *)(shop + 0xef4);
        *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0);
        *(f32 *)(shop + 0xf00) = *(f32 *)(shop + 0xef4);
        g_unk009c48f0 = 0.0f;
        g_unk009c48f4 = 0.4f;
        g_unk009c48f8 = 0.8f;
        g_unk009c4900 = 0.8f;
        g_unk009c4904 = 0.4f;
        g_unk009c4908 = 0.0f;
        return 1;
    }
    t = 1.0f - *(f32 *)(shop + 0x11c8) / *(f32 *)(shop + 0x11cc);
    phase = t;
    reverse_phase = 1.0f - t;
    t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
    nuvec_s *shelf = (nuvec_s *)(shop + 0xe90);
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[1].x = shelf[1].x + (shelf[0].x - shelf[1].x) * t;
    positions[1].y = shelf[1].y + (shelf[0].y - shelf[1].y) * t;
    positions[1].z = shelf[1].z + (shelf[0].z - shelf[1].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[2].x = shelf[2].x + (shelf[1].x - shelf[2].x) * t;
    positions[2].y = shelf[2].y + (shelf[1].y - shelf[2].y) * t;
    positions[2].z = shelf[2].z + (shelf[1].z - shelf[2].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[3].x = shelf[3].x + (shelf[2].x - shelf[3].x) * t;
    positions[3].y = shelf[3].y + (shelf[2].y - shelf[3].y) * t;
    positions[3].z = shelf[3].z + (shelf[2].z - shelf[3].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[4].x = shelf[4].x + (shelf[3].x - shelf[4].x) * t;
    positions[4].y = shelf[4].y + (shelf[3].y - shelf[4].y) * t;
    positions[4].z = shelf[4].z + (shelf[3].z - shelf[4].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[5].x = shelf[5].x + (shelf[4].x - shelf[5].x) * t;
    positions[5].y = shelf[5].y + (shelf[4].y - shelf[5].y) * t;
    positions[5].z = shelf[5].z + (shelf[4].z - shelf[5].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[6].x = shelf[6].x + (shelf[5].x - shelf[6].x) * t;
    positions[6].y = shelf[6].y + (shelf[5].y - shelf[6].y) * t;
    positions[6].z = shelf[6].z + (shelf[5].z - shelf[6].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c4984 = g_unk009c4974 + (g_unk009c491c - g_unk009c4974) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c48d8 = g_unk009c491c + (g_unk009c4974 - g_unk009c491c) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0) + (*(f32 *)(shop + 0xef4) - *(f32 *)(shop + 0xef0)) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xf00) = *(f32 *)(shop + 0xef4) + (*(f32 *)(shop + 0xef0) - *(f32 *)(shop + 0xef4)) * t;
    g_unk009c48f0 = reverse_phase;
    g_unk009c4908 = phase;
    return 0;
}

i32 Unk_InlineUser_004f0840(char *shop, char *pos, char *grid, i32 count) {
    return FUN_004f0840(shop, pos, grid, count);
}

// from lb1 legogame/shop_unk.cpp
// Shifts the grid up one row and slides the items across.
static i32 FUN_004f1150(char *shop, char *pos, char *grid) {
    i32 *ids = (i32 *)grid;
    nuvec_s *positions = (nuvec_s *)pos;
    f32 t;
    f32 phase;
    f32 reverse_phase;
    if (*(f32 *)(shop + 0x11c8) <= 0.0f) {
        for (i32 i = 6; i > 0; --i) {
            ids[i] = ids[i - 1] - 5;
            if (ids[i] < 0) {
                ids[i] = ids[i + 1] + 5;
            }
        }
        if (ids[0] != ids[3] - 3) {
            ids[0] = ids[3] - 3;
        }
        if (ids[6] != ids[3] + 3) {
            ids[6] = ids[3] + 3;
        }
        positions[0] = ((nuvec_s *)(shop + 0xe90))[0];
        positions[1] = ((nuvec_s *)(shop + 0xe90))[1];
        positions[2] = ((nuvec_s *)(shop + 0xe90))[2];
        positions[3] = ((nuvec_s *)(shop + 0xe90))[3];
        positions[4] = ((nuvec_s *)(shop + 0xe90))[4];
        positions[5] = ((nuvec_s *)(shop + 0xe90))[5];
        positions[6] = ((nuvec_s *)(shop + 0xe90))[6];
        *(f32 *)(shop + 0x11c8) = 0.0f;
        g_unk009c490c = g_unk009c491c;
        g_unk009c48e0 = 0;
        g_unk009c4984 = g_unk009c4974;
        g_unk009c48d8 = g_unk009c491c;
        *(f32 *)(shop + 0xef8) = *(f32 *)(shop + 0xef4);
        *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0);
        *(f32 *)(shop + 0xf00) = *(f32 *)(shop + 0xef4);
        g_unk009c48f0 = 0.0f;
        g_unk009c48f4 = 0.4f;
        g_unk009c48f8 = 0.8f;
        g_unk009c4900 = 0.8f;
        g_unk009c4904 = 0.4f;
        g_unk009c4908 = 0.0f;
        return 1;
    }
    t = 1.0f - *(f32 *)(shop + 0x11c8) / *(f32 *)(shop + 0x11cc);
    phase = t;
    reverse_phase = 1.0f - t;
    t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
    nuvec_s *shelf = (nuvec_s *)(shop + 0xe90);
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[5].x = shelf[5].x + (shelf[6].x - shelf[5].x) * t;
    positions[5].y = shelf[5].y + (shelf[6].y - shelf[5].y) * t;
    positions[5].z = shelf[5].z + (shelf[6].z - shelf[5].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[4].x = shelf[4].x + (shelf[5].x - shelf[4].x) * t;
    positions[4].y = shelf[4].y + (shelf[5].y - shelf[4].y) * t;
    positions[4].z = shelf[4].z + (shelf[5].z - shelf[4].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[3].x = shelf[3].x + (shelf[4].x - shelf[3].x) * t;
    positions[3].y = shelf[3].y + (shelf[4].y - shelf[3].y) * t;
    positions[3].z = shelf[3].z + (shelf[4].z - shelf[3].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[2].x = shelf[2].x + (shelf[3].x - shelf[2].x) * t;
    positions[2].y = shelf[2].y + (shelf[3].y - shelf[2].y) * t;
    positions[2].z = shelf[2].z + (shelf[3].z - shelf[2].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[1].x = shelf[1].x + (shelf[2].x - shelf[1].x) * t;
    positions[1].y = shelf[1].y + (shelf[2].y - shelf[1].y) * t;
    positions[1].z = shelf[1].z + (shelf[2].z - shelf[1].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    positions[0].x = shelf[0].x + (shelf[1].x - shelf[0].x) * t;
    positions[0].y = shelf[0].y + (shelf[1].y - shelf[0].y) * t;
    positions[0].z = shelf[0].z + (shelf[1].z - shelf[0].z) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c490c = g_unk009c491c + (g_unk009c4974 - g_unk009c491c) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    g_unk009c4984 = g_unk009c4974 + (g_unk009c491c - g_unk009c4974) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xef8) = *(f32 *)(shop + 0xef4) + (*(f32 *)(shop + 0xef0) - *(f32 *)(shop + 0xef4)) * t;
    t = MAX(0.0f, MIN(t, 1.0f));
    *(f32 *)(shop + 0xefc) = *(f32 *)(shop + 0xef0) + (*(f32 *)(shop + 0xef4) - *(f32 *)(shop + 0xef0)) * t;
    g_unk009c48f0 = phase;
    g_unk009c4908 = reverse_phase;
    return 0;
}

extern i32 g_unk009ccd38;

extern i32 g_unk009ccce8;
extern i32 g_unk009ccd34;
extern i32 g_unk009ccd30;
extern i32 g_unk009ccd38;
i32 SelectSubItem(char *shop, ShopListItem *items, i32 idx);
extern f32 g_unk009ccbe4;

i32 Unk_InlineUser_004f1150(char *shop, char *pos, char *grid) {
    return FUN_004f1150(shop, pos, grid);
}

struct Unk004e8d90Item {
    char pad0[0x60];
    u16 id;
    u8 type;
    u8 unlocked;
    i32 price;
    char pad68[0xc];
};

struct Unk004e8d90Shop {
    u8 gap0[0xb38 - 0x0];
    Unk004e8d90Item *i74;
    i32 pad78;
    Unk004e8d90Item *i7c;
    Unk004e8d90Item *i80;
    i32 pad84;
    Unk004e8d90Item *i88;
    Unk004e8d90Item *i8c;
    u8 padb54[0x1298 - 0xb54];
    i32 f1298;
    u8 pad129c[0x12c0 - 0x129c];
    i32 f12c0;
    u8 pad12c4[0x134c - 0x12c4];
    i32 f134c;
};

i32 CheatUnlocked(i32 cheat);
struct CHEATSYSTEM_s;
extern CHEATSYSTEM_s *CheatSystem;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
void NuMtxSetRotationY(NUMTX *m, i32 a);

// from lb1 legogame/shop_unk.cpp
void FUN_004f39e0(void) {
    char *w = (char *)WorldInfo_CurrentlyActive();
    char *p = (char *)WORLD->shop;
    if (p != 0 && *(i16 **)(p + 0x53c) != 0) {
        i32 n = **(i16 **)(p + 0x53c);
        i32 ang;
        i32 k;
        if (n > *(i32 *)(p + 0x550)) {
            n = *(i32 *)(p + 0x550);
        }
        ang = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
        for (k = 0; k < n; k++, ang += 0xaaa) {
            Unk004e8d90Item *e = &((Unk004e8d90Shop *)p)->i74[k];
            void *sp[2];

            struct M {
                f32 a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, q;
            } mtx;

            u32 id = e->id;
            u16 a;
            sp[0] = 0;
            sp[1] = 0;
            if (e->unlocked == 1) {
                sp[0] = e->pad68;
                sp[1] = p + 0x540;
                a = (u16)ang;
            } else {
                if (!CheatUnlocked(id)) {
                    char c = *(char *)(*(char **)(ShopCheatSystem *)CheatSystem + id * 24 + 0xf);
                    if (c != -1 && !(*(u8 *)((char *)&Game + c * 16 + 0x7833) & 1)) {
                        continue;
                    }
                }
                sp[0] = &((WORLDINFO_s *)w)->lev_objs[0xff].special;
                a = (*(u16 **)(p + 0xb3c))[k];
            }
            NuMtxSetRotationY((numtx_s *)&mtx, a);
            NuMtxTranslate((numtx_s *)&mtx, &(*(nuvec_s **)(*(char **)(p + 0x53c) + 8))[k]);
            for (i32 j = 0; j < 2; j++) {
                if (sp[j] != 0 && NuSpecialExistsFn((nuhspecial_s *)sp[j]) != 0) {
                    NuSpecialDrawAt((nuhspecial_s *)sp[j], (numtx_s *)&mtx);
                }
            }
        }
    }
}

void FUN_004f2a90(void);
void FUN_004f3820(void);
void FUN_004f39e0(void);
void FUN_004f3c10(void);
extern i32 g_unk009c4970;

// from lb1 legogame/shop_unk.cpp
void FUN_004f3e90(void) {
    if (WORLD->shop != 0) {
        switch (g_unk009c4970) {
            default:
                FUN_004f2a90();
                break;
            case 5:
                FUN_004f3820();
                break;
            case 2:
                FUN_004f39e0();
                break;
            case 1:
                FUN_004f3c10();
                break;
        }
    }
}

struct Unk004f3c10Spline {
    i32 pad0[2];
    nuvec_s *pts;
};

struct Unk004f3c10Shop {
    u8 gap0[0x554 - 0x0];
    Unk004f3c10Spline *spline;
    u8 pad558[0x560 - 0x558];
    u16 yrot;
    u16 pad63a;
    i32 num;
    u8 pad568[0xb40 - 0x568];
    Unk004e8d90Item *items;
    u8 padb44[0x11c8 - 0xb44];
    f32 time;
    f32 dur;
    i32 mode;
};

extern i32 g_unk009ccd14;

extern i32 SHOPACTIVE;
extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

// from lb1 legogame/shop_unk.cpp
void FUN_004f3ee0(ShopArg *a) {
    char *p = a->p;
    if (p) {
        f32 *f;
        i32 i;
        for (i = 0, f = (f32 *)(p + 0xfac); i < 6; i++, f++) {
            f32 t = (SHOPACTIVE && i == g_unk009c49a0) ? 1.0f : 0.0f;
            f32 s = (*f < t) ? 10.0f : 5.0f;
            s = FRAMETIME * s;
            *f = SeekLinearF(*f, t, s);
        }
    }
}

struct ShopStickIn {
    u8 p0, p1, p2, p3, h0, h1, h2, h3, a, b;
};

struct ShopStickEdges {
    u8 pressed[4];
    u8 held[4];
    u8 menu_a;
    u8 menu_b;
};

void ShopStickEdges_Get(ShopStickEdges *out);
extern f32 g_unk009ccdac;
extern i32 g_unk009ccda8;
extern f32 g_unk009ccbe0;
extern i32 g_unk009ccd24;
extern i32 g_unk009ccc08;
extern f32 g_unk00943e88;
extern char g_unk00943d74[8];
extern i32 g_unk009ccd2c;
extern char g_unk00943d3c[37];
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern i32 g_unk009ccd20;
extern const f32 wait;
extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
extern u8 *Game_CharacterSave;
i32 AddToCollection(i32 id);
void AddToCompletionPoints(u32 points);
extern i32 g_unk00ab08d0;
extern char **TTab;
extern i32 g_unk00ab08f8;
extern i32 g_unk00ab08f0;
extern i16 tUNKNOWN;
extern f32 g_unk00943cd8;
extern f32 g_unk009ccbe4;
void GameCam_Blend(GAMECAMERA_s *cam, f32 duration, f32 curve, i32 mode);
extern GAMECAMERA_s *GameCam;

extern f32 g_unk00943d64;
extern f32 g_unk00943d68;
extern f32 g_unk00943d70;
extern i32 g_unk009ccd14;
extern Unk4ecaa0Fn g_unk009ccc38;
i32 FUN_004ee0a0(void);
extern i32 menu_flash;
extern f32 g_unk00943d6c;

extern i32 g_unk009ccdb4;
void Hint_CancelCurrent(void);
extern i32 g_unk009ccdb0;
extern i32 g_unk009ccc2c;
extern Unk4ecaa0Fn g_unk009ccd00[3];
extern int g_unk009ccc90;
extern void (*g_unk009ccc18[3])();
extern int g_unk009ccca4;
extern void (*g_unk009ccc88)();
extern i32 g_unk009ccc10;
void FUN_004eebe0(void);
i32 FUN_004ed2d0(void);
void DrawSubItemMenu2D(void);
void FUN_004ec990(void);

extern i32 g_unk009c4970;
extern i32 g_unk009ccd20;
extern f32 g_unk009ccd1c;
extern f32 g_unk009ccbe0;
extern int g_unk009c4958;
extern Unk4ecaa0Fn g_unk009c4978[3];
extern int g_unk009c496c;
extern void (*g_unk009c4920[3])();
extern Unk4ecaa0Fn g_unk009c4940;
i32 FUN_004ee0a0(void);
extern i32 g_unk009c4918;
void FUN_004f4960(void);
extern void (*g_unk009c4950)();
i32 FUN_004ed2d0(void);
void FUN_004ec990(void);
void DrawSubItemMenu2D(void);

// from lb1 legogame/shop_unk.cpp
i32 FUN_004f5500(i32 a) {
    char *p = (char *)WORLD->shop;
    if (p == 0) {
        return 0;
    }
    *(i32 *)(p + 0x11d4) = a;
    if (a == -1) {
        return 0;
    }
    g_unk009c4970 = a;
    g_unk009ccd20 = a;
    g_unk009ccd1c = 0.25f;
    g_unk009ccbe0 = 0.0f;
    i32 i = g_unk009c4958 + 1;
    *(f32 *)(p + 0x11c8) = 0.0f;
    *(i32 *)(p + 0x1288) = 0;
    g_unk009c4978[i] = 0;
    g_unk009c4958 = i;
    i = g_unk009c496c + 1;
    g_unk009c4920[i] = 0;
    g_unk009c496c = i;
    g_unk009c48e0 = 0;
    if (*(u8 *)(p + g_unk009c4970 * 0x74 + 0x86e) == 3) {
        if (*(i32 *)(p + 0xfc) == 0) {
            return 0;
        }
        *(i32 *)(p + 0x11c0) = 0;
        g_unk009ccd20 = -1;
        g_unk009c4940 = (Unk4ecaa0Fn)FUN_004ee0a0;
        g_unk009c4918 = (i32)FUN_004f4960;
        g_unk009c4950 = Unk004ecaa0;
        return 1;
    }
    g_unk009c4940 = (Unk4ecaa0Fn)FUN_004ed2d0;
    g_unk009c4918 = (i32)FUN_004ec990;
    g_unk009c4950 = DrawSubItemMenu2D;
    return 1;
}

// from lb1 legogame/shop_unk.cpp
static int FUN_004f5640(int x, char *p) {
    i32 result;
    if (g_unk009c4940 != 0) {
        result = g_unk009c4940(x);
        switch (result) {
            case 0:
                return 1;
            case 1:
                if (*(int *)(p + 0x11d4) != -1) {
                    return 1;
                }
                g_unk009c4940 = g_unk009c4978[g_unk009c4958];
                g_unk009c4978[g_unk009c4958] = 0;
                --g_unk009c4958;
                if (g_unk009c4958 < 0) {
                    g_unk009c4958 = 0;
                }
                g_unk009c4950 = g_unk009c4920[g_unk009c496c];
                g_unk009c4920[g_unk009c496c] = 0;
                g_unk009c4918 = 0;
                --g_unk009c496c;
                if (g_unk009c496c < 0) {
                    g_unk009c496c = 0;
                }
                break;
        }
    }
    return 0;
}

int Unk_InlineUser_004f5640(int x, char *p) {
    return FUN_004f5640(x, p);
}

struct InteractiveDisplayManager {
    static void *IsDisplayOfClassRegistered(char const *name);
};

extern i32 SHOPACTIVE;
void FUN_004ed110(char *p, i32 a);
extern i32 g_unk0091a48c;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct GAMECAMERA_s {
    SOCKPOSITION sock_position;
    NUMTX mtx;
    NUMTX target_mtx;
    NUMTX render_mtx;
    NUVEC shaken_right;
    NUVEC shaken_up;
    NUVEC dir;
    NUVEC position;
    NUVEC target;
    NUVEC blend_start_position;
    NUVEC desired_position;
    NUVEC blend_end_position;
    NUVEC blend_destination_position;
    NUVEC blend_start_target;
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;
    NUVEC blend_destination_target;
    NUVEC shake_offset;
    NUVEC shake_direction;
    NUVEC shake_target;
    i32 seek_override;
    f32 blend_time;
    f32 blend_duration;
    f32 blend_curve;
    f32 judder_time;
    f32 judder_duration;
    f32 shake_amplitude;
    f32 shake_intensity;
    f32 shake_decay;
    f32 shake_freq;
    f32 position_seek;
    f32 angle_seek;
    f32 pullback_target;
    f32 pullback;
    f32 lateral_target;
    f32 lateral;
    i32 pitch;

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll;
    u8 pad204[0x21c - 0x204];
    u16 blend_start_pitch;
    u16 desired_pitch;
    u16 blend_start_yaw;
    u16 desired_yaw;
    u16 blend_start_roll;
    u16 desired_roll;
    u8 judder_reverse;
    u8 judder_axis;
    u8 reset_blend;
    u8 blend_mode;
    i8 mode;
    i8 previous_mode;
    i8 previous_camera_mode;
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];
    f32 look_pitch_target;
    f32 look_yaw_target;
    f32 look_pitch;
    f32 look_yaw;
    f32 adjusted_pitch_offset;
    f32 adjusted_yaw_offset;
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
extern i32 g_unk0091a490;
void FUN_004f39e0(void);
extern i32 g_unk0091a484;
void FUN_004f3c10(void);
extern i32 g_unk0091a488;
void FUN_004f3820(void);
void SetLevelLights(void *set, f32 scale);

// from lb1 legogame/shop_unk.cpp
void FUN_004f59a0(char *w) {
    char *p = *(char **)(w + 0x532c);
    if (p == 0) {
        return;
    }
    if (SHOPACTIVE != 0) {
        if (g_unk009c4918 != 0) {
            ((void (*)())g_unk009c4918)();
        }
        FUN_004ed110(p, g_unk009c4970);
    } else if (g_unk0091a48c != -1 && GameCam->sock_position.sock_index == g_unk0091a48c) {
        FUN_004f4960();
    } else if (g_unk0091a490 != -1 && GameCam->sock_position.sock_index == g_unk0091a490) {
        FUN_004f39e0();
    } else if (g_unk0091a484 != -1 && GameCam->sock_position.sock_index == g_unk0091a484) {
        FUN_004f3c10();
    } else if (g_unk0091a488 != -1 && GameCam->sock_position.sock_index == g_unk0091a488) {
        FUN_004f3820();
    }
    SetLevelLights(*(void **)(w + 0x2ac4), 1.0f);
}

void Unk_InlineUser_004ed010(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    Shop_DrawItem(item, pos, scale, alpha, opaque, ypush, xrot, yrot, zrot);
}

void DrawShopPanel(void) {
    if (SHOPACTIVE != 0 && ShopDrawPanelFn != NULL) {
        ShopDrawPanelFn();
    }
}

i32 FUN_004eef50(i32 x);
extern "C" i16 g_unk009c5228;
extern i16 g_unk009c526c;
extern i16 g_unk009cd8f4;
extern i16 g_unk009c52a8;
i32 __fastcall FUN_004ecb80(char *s);
extern i16 tBACK;
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0, i32 back0, i32 alternate0, i32 selecting0, i32 active1,
                           i32 select1, f32 alpha1, i32 other1, i32 back1, i32 alternate1, i32 selecting1);
extern u8 MissionPacket[];
extern i16 g_unk009c58ac;

void Unk004f61a0() {
    g_unk009c49a0 = 0;
    g_unk009c49a4 = 0;
    g_unk009c49a8 = 0;
    g_unk009c49ac = 0;
    // NOLINTNEXTLINE(clang-diagnostic-fortify-source)
    memset(&g_unk0091a584, 'A', 6);
}

extern UnkCollection4f7920 g_unk0099569c;

// from lb1 legogame/shop_unk.cpp
void Unk004f61d0(i32 mode, char *world) {
    char *p = world != 0 ? *(char **)(world + 0x532c) : 0;
    if (mode != 0) {
        return;
    }
    for (i32 i = 0; i < g_unk0099569c.count && i < 128; i++) {
        if (p != 0) {
            (*(ShopListItem **)(p + 0xb40))[i].unlocked = 1;
        }
        ((u32 *)((char *)&Game + 0x7d00))[i / 32] |= (u32)((u64)1 << (i % 32));
    }
}

// from lb1 legogame/shop_unk.cpp
void Unk004f6280(i32 index) {
    char *p = (char *)WORLD->shop;
    if (p != 0) {
        *(u8 *)(*(char **)(p + 0xb38) + index * 0x74 + 0x63) = 1;
    }
}

// from lb1 legogame/shop_unk.cpp
void Unk004f62b0(i32 index) {
    char *p = (char *)WORLD->shop;
    if (p != 0) {
        *(u8 *)(*(char **)(p + 0xb50) + index * 0x74 + 0x63) = 1;
    }
}

// from lb1 legogame/shop_unk.cpp
void FUN_004f62e0(i32 i) {
    char *p = (char *)WORLD->shop;
    if (p != 0) {
        (*(ShopListItem **)(p + 0xb44))[i].unlocked = 1;
    }
}

// from lb1 legogame/shop_unk.cpp
void Unk_004f63d0(void) {
}

extern "C" i32 EdFileReadInt(void);

typedef struct SIGNAL_s {
    u8 pad0[0x30 - 0x0];
    nuvec_s v30;
    u32 pad3c;
    char name[0x10];
    nuvec_s position;
    u32 special5c[3];
    i16 s68;
    u16 ang6a;
    u16 ang6c;
    u16 s6e, s70, s72;
    char b74;
    char b75;
    u8 pad76[0x77 - 0x76];
    u8 visible : 1;
    u8 active : 1;
    u8 b77_2 : 1;
    u8 has_platform : 1;
    u8 cnt : 2;
    u8 b77_6 : 1;
    f32 f78, f7c;
    nuvec_s v80;
    char *item8c;
    nuvec_s v90;
    nuvec_s v9c;
    i16 platform_id;
    u16 saa;
    u16 sac;
    i16 sae;
    struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4];
} SIGNAL;

extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);

struct PickupHolder_s {
    u8 gap0[0x5164 - 0x0];
    char *items;
    i32 count;
};

extern "C" i16 NewPlatPickupInst(void *object, i32 type);

// from lb1 legogame/unk_004efef0.cpp
void Signals_InitTerrain(PickupHolder_s *w) {
    i32 i;
    for (i = 0; i < w->count; i++) {
        *(i16 *)(w->items + i * 0x3d0 + 0xa8) = NewPlatPickupInst(w->items + i * 0x3d0 + 0x10, 2);
    }
}

// from lb1 legogame/unk_004efef0.cpp
void *Signals_ReserveBufferSpace(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    world->signals = NULL;
    world->signal_count = 0;
    if (world->current_level->max_signals > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->signals = (SIGNAL *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_signals * sizeof(SIGNAL);
    }
    return world->signals;
}

// The auto-repeat delay; its constructor gives the guarded static init.
struct ShopRepeatDelay {
    f32 time;

    ShopRepeatDelay() : time(0.0f) {
    }
};

struct Unklb1x_4e9_4e0Row {
    u32 w[21];
};

struct nuvec_s;

struct Unklb1x004efda0Obj {
    char pad0[8];
    nuvec_s *pos;
};

struct Unklb1x004efda0List {
    i16 count;
    char pad2[6];
    nuvec_s *points;
};
