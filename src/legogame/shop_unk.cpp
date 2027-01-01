// legogame/shop_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

#include "lb1/legogame/shop_unk.h"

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

// The save's record of what has been bought
struct ShopSaveArea { // size 0x10
    u8 pad0[7];
    u8 flags7;
    u8 pad8[8];
};

struct ShopSave {
    u8 pad0[0x782c];
    ShopSaveArea areas[76]; // 0x782c
    u8 pad7cec[0x7cf4 - 0x7cec];
    u32 shop_hints[3];       // 0x7cf4
    u32 shop_characters[4];  // 0x7d00
    u32 shop_cheats[2];      // 0x7d10
    u32 shop_gold_bricks[1]; // 0x7d18
    u32 shop_suits[2];       // 0x7d1c
    u8 pad7d24[0x7d38 - 0x7d24];
    u32 coins; // 0x7d38
    u8 pad7d3c[0x7d4c - 0x7d3c];
    f32 play_time; // 0x7d4c, in seconds
    u8 pad7d50[0x7f80 - 0x7d50];
};

struct ShopHint {
    i16 id;
    u8 flags; // 2: seen
    u8 pad3;
    u32 price;
};

typedef int (*Unk4ecaa0Fn)(int);
struct HINT;
HINT *Hint_FindHint(i32 id);
extern i16 g_unk0091a494[24];
extern i32 g_unk0091a4e4;
static f32 g_unk0091a4e8 = 0.35f;
extern i32 g_unk009c4968;
extern i32 g_unk009c4970;
extern i32 g_unk00aab2d0;
extern "C" i32 HubCompletionPoints;
extern i32 g_unk00aab29c;
struct COLLECTID;
COLLECTID *CollectIDUnlocked(i32 id);
static void (*ShopDrawPanelFn)(void) = 0;
i32 SHOPACTIVE = 0;
extern char **TTab;
extern f32 g_unk0091a544;
extern f32 g_unk0091a548;
extern i32 g_unk00aab2dc;
extern i32 g_unk00ace83c;
extern f32 g_unk009c48e8;
extern f32 g_unk009c48ec;
extern f32 g_unk009c4930;
extern i32 g_unk009c4938;
static i32 g_unk009c48e0 = 0;
static i32 g_unk009c4910 = 0;
static i32 g_unk009c4914 = 0;
static i32 g_unk009c4918 = 0;
extern void (*g_unk009c4920[3])();
static i32 g_unk009c492c = 0;
static i32 g_unk009c4934 = 0;
static i32 g_unk009c493c = 0;
static Unk4ecaa0Fn g_unk009c4940 = 0;
static i32 g_unk009c4954 = 0;
static i32 g_unk009c4958 = 0;
static i32 g_unk009c495c[3] = {0}, g_unk009c4944[3] = {0};
static i32 g_unk009c496c = 0;
extern Unk4ecaa0Fn g_unk009c4978[3];
static i32 g_unk009c4988 = 0;
static i32 g_unk009c4994 = 0;
static i32 g_unk009c4998 = 0;
static i32 g_unk009c49ec = 0;
static f32 g_unk009c49f0 = 0.0f;
static i32 g_unk009c49f4 = 0, g_unk009c49f8 = 0;
i32 CheatUnlocked(i32 cheat);
void UnlockCheat(i32 cheat);
void AddToCompletionPoints(u32 points);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void Hint_CancelCurrent(void);
extern "C" f32 FRAMETIME;
extern u8 MissionPacket[];
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
extern u32 g_unk00933178;
extern u32 g_unk0093317c;

void FUN_004eba60(i16 *list) {
    g_unk009c4968 = 0;
    for (; *list != -1 && g_unk009c4968 < 24; list++) {
        ShopHint *hint = (ShopHint *)Hint_FindHint(*list);
        if (hint != 0) {
            g_unk0091a494[g_unk009c4968++] = hint->id;
            if (hint->price > 0) {
                HubCompletionPoints += g_unk00aab2d0;
                g_unk00aab29c += g_unk00aab2d0;
            }
        }
    }
}

static i32 FUN_004ebb00(i32 id) {
    return CollectIDUnlocked(id) != 0;
}

i32 FUN_004ebb20(ShopArg *world) {
    SHOP_s *s = (SHOP_s *)world->p;
    if (s == 0) {
        return 0;
    }
    if (s->mode == 3) {
        return 0;
    }
    return s->mode != 5;
}

void Shop_BuyCheatFx() {
    PlaySfx("Shop_BuyCheat", 0);
    GameCam_HitJudder();
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}

struct ShopStickEdges {
    u8 pressed[4]; // left, right, up, down
    u8 held[4];
    u8 menu_a;
    u8 menu_b;
};

struct GAMEPAD_s {       // size 0x60
    void *bound_pad;     // 0x00
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
    u32 left_held;       // 0x0c
    u32 left_pressed;    // 0x10
    u8 pad14[0x60 - 0x14];
};

extern GAMEPAD_s GamePad[];
extern f32 g_unk009c4990;
extern ShopStickEdges g_unk009c49b0;

static void ShopStickEdges_Get(ShopStickEdges *out) {
    memset(out, 0, sizeof(*out));
    for (i32 i = 0; i < 2; i++) {
        if (MissionPacket[i] == 0) {
            continue;
        }
        if (g_unk00933178 & GamePad[i].buttons_pressed) {
            out->menu_a = 1;
            return;
        }
        if (g_unk0093317c & GamePad[i].buttons_pressed) {
            out->menu_b = 1;
            return;
        }
        u32 held = GamePad[i].left_held;
        held |= GamePad[i].buttons_held;
        u32 pressed = GamePad[i].buttons_pressed;
        pressed |= GamePad[i].left_pressed;
        if (GAMEPAD_DLEFT & held) {
            out->held[0] = 1;
        }
        if (GAMEPAD_DRIGHT & held) {
            out->held[1] = 1;
        }
        if (out->held[0] && out->held[1]) {
            out->held[0] = out->held[1] = 0;
        }
        if (GAMEPAD_DUP & held) {
            out->held[2] = 1;
        }
        if (GAMEPAD_DDOWN & held) {
            out->held[3] = 1;
        }
        if (out->held[2] && out->held[3]) {
            out->held[2] = out->held[3] = 0;
        }
        if (GAMEPAD_DLEFT & pressed) {
            out->pressed[0] = 1;
        }
        if (GAMEPAD_DRIGHT & pressed) {
            out->pressed[1] = 1;
        }
        if (out->pressed[0] && out->pressed[1]) {
            out->pressed[0] = out->pressed[1] = 0;
        }
        if (GAMEPAD_DUP & pressed) {
            out->pressed[2] = 1;
        }
        if (GAMEPAD_DDOWN & pressed) {
            out->pressed[3] = 1;
        }
        if (out->pressed[2] && out->pressed[3]) {
            out->pressed[2] = out->pressed[3] = 0;
        }
    }
    if (g_unk009c4990 != 0.0f) {
        if (memcmp(out, &g_unk009c49b0, sizeof(*out)) == 0) {
            g_unk009c4990 = 0.0f;
        } else {
            memset(out, 0, sizeof(*out));
        }
    }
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
    char pad8[4];
    char code[0x10]; // 0xc
};

struct UnkCollection4f7920 {
    ShopSrc *list;
    u16 columns, count;
    u8 pad08[0x18 - 8];
};

extern UnkCollection4f7920 g_unk0099569c;

extern "C" i32 NuAtan2D(f32 dx, f32 dy);

extern "C" struct nugspline_s *NuSplineFind(struct nugscn_s *scene, char *name);

struct nugspline_s {
    i16 length;
    i16 pad2;
    i32 pad4;
    nuvec_s *pts; // 0x8
};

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
    u32 flags;
};

struct ShopCheat {
    ShopCheatData *data;
    u32 price;
    char code[7];
    i8 area;
    char *name;
    i8 b14;
    i8 number; // 0x15, of the red brick that unlocks it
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

extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

static void FUN_004ebdd0(char *spline_name) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return;
    }
    s->shelf_top = NuSplineFind(WORLD->scn140, spline_name);
    s->shelf_bottom = NuSplineFind(WORLD->scn140, spline_name);
    s->shelf_codes = NuSplineFind(WORLD->scn140, spline_name);
    if (s->shelf_top == 0 || s->shelf_bottom == 0 || s->shelf_codes == 0) {
        return;
    }
    i32 n1 = s->shelf_top->length;
    i32 n2 = s->shelf_bottom->length;
    i32 i;
    nuvec_s first;
    nuvec_s last;
    nuvec_s d;
    memset(s->sub_pos, 0, sizeof(s->sub_pos));
    memset(s->shelf_pos, 0, sizeof(s->shelf_pos));
    for (i = 0; i < n1; i++) {
        s->shelf_pos[i] = s->shelf_top->pts[i];
    }
    for (i = 0; i < n2; i++) {
        s->sub_pos[i] = s->shelf_bottom->pts[i];
    }
    first = *s->shelf_top->pts;
    last = s->shelf_top->pts[n1];
    NuVecSub(&d, &last, &first);
    s->shelf_angle = (u16)NuAtan2D(d.x, d.z);
}

static void FUN_004ebfe0(SHOP_s *o) {
    i32 i = 0;
    for (; i < g_unk0099569c.count; i++) {
        ShopSrc *s = g_unk0099569c.list;
        u32 b = s[i].b;
        u16 a = s[i].a;
        o->characters[i].item_id = a;
        o->characters[i].price = b;
    }
}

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

extern "C" i32 qrand(void);

static void FUN_004ec0e0(SHOP_s *s) {
    char name[32];
    i32 i;
    s->cheat_count = 0;
    for (i = 0; i < ((ShopCheatSystem *)CheatSystem)->count; i++) {
        if ((((ShopCheatSystem *)CheatSystem)->cheats[i].data->flags & 0x3000000) == 0) {
            NuStrCpy(s->cheats[s->cheat_count].special_name, ((ShopCheatSystem *)CheatSystem)->cheats[i].name);
            NuSpecialFind(WORLD->scn140, &s->cheats[s->cheat_count].special, s->cheats[s->cheat_count].special_name, 1);
            s->cheats[s->cheat_count].item_id = (u16)i;
            s->cheats[s->cheat_count].type = 2;
            s->cheats[s->cheat_count].unlocked = 0;
            if (((u64)1 << (s->cheat_count % 32)) & ((ShopSave *)&Game)->shop_cheats[s->cheat_count / 32]) {
                s->cheats[s->cheat_count].unlocked = 1;
                UnlockCheat(i);
            }
            s->cheats[s->cheat_count].price = ((ShopCheatSystem *)CheatSystem)->cheats[i].price;
            s->cheat_angles[s->cheat_count] = (u16)(10922.0 + qrand() * (f64)(1.0f / 65535.0f) * 10922.0);
            s->cheat_count = s->cheat_count + 1;
        }
    }
    for (i = 0; i < s->cheat_count; i++) {
        NuStrCpy(name, s->cheats[i].special_name);
        NuStrCat(name, "b");
        NuSpecialFind(WORLD->scn140, &s->cheat_blanks[i], name, 1);
    }
    {
        nugscn_s *scene = WORLD->scn140;
        nugspline_s *spl = NuSplineFind(scene, "extras_spline");
        s->cheats_spline = spl;
        if (spl != 0) {
            if (spl->length != 7) {
                s->cheats_spline = 0;
            } else {
                f32 *pts = (f32 *)spl->pts;
                s->cheats_angle = NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
            }
        }
    }
    s->cheats_cam = NuSplineFind(WORLD->scn140, "extras_cam");
    s->cheats_points = NuSplineFind(WORLD->scn140, "extras");
    NuSpecialFind(WORLD->scn140, &s->cheats_blank, "extras_blank", 1);
}

static void FUN_004ec4b0(SHOP_s *s) {
    char name[32];
    i32 i;
    s->suit_count = 0;
    for (i = 0; i < ((ShopCheatSystem *)CheatSystem)->count; i++) {
        if ((((ShopCheatSystem *)CheatSystem)->cheats[i].data->flags & 0x2000000) != 0) {
            NuStrCpy(s->suits[s->suit_count].special_name, ((ShopCheatSystem *)CheatSystem)->cheats[i].name);
            NuSpecialFind(WORLD->scn140, &s->suits[s->suit_count].special, s->suits[s->suit_count].special_name, 1);
            s->suits[s->suit_count].item_id = (u16)i;
            s->suits[s->suit_count].type = 6;
            s->suits[s->suit_count].unlocked = 0;
            if (((u64)1 << (s->suit_count % 32)) & ((ShopSave *)&Game)->shop_suits[s->suit_count / 32]) {
                s->suits[s->suit_count].unlocked = 1;
                UnlockCheat(s->suit_count);
                if ((((ShopCheatSystem *)CheatSystem)->cheats[i].data->flags & 0x4000000) != 0) {
                    Cheat_SetOn((CHEAT_s *)((ShopCheatSystem *)CheatSystem)->cheats[i].data, 1, 1);
                }
            }
            s->suits[s->suit_count].price = ((ShopCheatSystem *)CheatSystem)->cheats[i].price;
            s->suit_count = s->suit_count + 1;
        }
    }
    for (i = 0; i < s->suit_count; i++) {
        NuStrCpy(name, s->suits[i].special_name);
        NuStrCat(name, "b");
        NuSpecialFind(WORLD->scn140, &s->suit_blanks[i], name, 1);
    }
    {
        nugscn_s *scene = WORLD->scn140;
        nugspline_s *spl = NuSplineFind(scene, "extras_spline");
        s->suits_spline = spl;
        if (spl != 0) {
            if (spl->length != 7) {
                s->suits_spline = 0;
            } else {
                f32 *pts = (f32 *)spl->pts;
                s->suits_angle = NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
            }
        }
    }
    s->suits_cam = NuSplineFind(WORLD->scn140, "extras_cam");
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
    u8 pad2[0xc - 0x2];
    char cheat_code[16];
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

extern "C" void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);

extern "C" void NuMtxScaleVU0(numtx_s *matrix, nuvec_s *scale);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);

static void FUN_004ece70(shopitem_s *item, nuvec_s *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    if (NuSpecialExistsFn(&item->special) != 0) {
        nuvec_s s;
        f32 m[16];
        s.x = s.y = s.z = scale;
        NuMtxSetScale((numtx_s *)m, &s);
        NuMtxRotateXInline(m, xrot);
        NuMtxRotateYInline(m, yrot);
        NuMtxRotateZInline(m, zrot);
        NuMtxTranslate((numtx_s *)m, pos);
        m[13] = m[13] + ypush;
        NuSpecialDrawAt(&item->special, (numtx_s *)m);
    }
}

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

extern f32 g_unk0091a688;
extern f32 g_unk0091a68c;
extern f32 g_unk0091a690;
extern f32 g_unk0091a694;
extern f32 g_unk009c49e8;

void FUN_004ed110(SHOP_s *s, i32 shelf) {
    Shop_DrawItem((char *)&s->categories[0], (f32 *)&s->shelf_pos[0], s->category_scale[0], 1.0f, 1, s->category_push[0] + g_unk0091a694, 0,
                  s->shelf_angle, 0);
    FUN_004ecbe0((char *)&s->categories[1], (f32 *)&s->shelf_pos[1], s->category_scale[1], s->category_push[1] + g_unk009c49e8, 0,
                 s->shelf_angle, 0);
    Shop_DrawItem((char *)&s->categories[2], (f32 *)&s->shelf_pos[2], s->category_scale[2], 1.0f, 1, s->category_push[2] + g_unk0091a690, 0,
                  s->shelf_angle, 0);
    FUN_004ecf20(&s->code_blank, (f32 *)&s->shelf_pos[3], s->category_scale[3], s->category_push[3] + g_unk0091a68c, 0, s->shelf_angle, 0,
                 0.0f);
    Shop_DrawItem((char *)&s->categories[3], (f32 *)&s->shelf_pos[3], s->category_scale[3], 1.0f, 0, s->category_push[3] + g_unk0091a68c, 0,
                  s->shelf_angle, 0);
    FUN_004ece70(&s->categories[4], &s->shelf_pos[4], s->category_scale[4], s->category_push[4] + g_unk0091a688, 0, s->shelf_angle + 0x2000,
                 0);
    Shop_DrawItem((char *)&s->categories[5], (f32 *)&s->shelf_pos[5], s->category_scale[5], 1.0f, 1, s->category_push[5], 0, s->shelf_angle,
                  0);
}

struct ShopCharacterData { // size 0x48
    i32 name_id;
    u8 pad4[8];
    char *file; // 0xc
    u8 pad10[0x48 - 0x10];
};

extern i16 g_unk0091a494[24];

extern i32 g_unk0091a4e4;
// The scales of the shelves, then how much larger the selected one is, then how far it comes forward
static f32 g_unk0091a4f0 = 0.9f;
static f32 g_unk0091a4f4 = 0.9f;
static f32 g_unk0091a4f8 = 0.28f;
static f32 g_unk0091a4fc = 0.8f;
static f32 g_unk0091a500 = 0.9f;
static f32 g_unk0091a504 = 0.9f;
static f32 g_unk0091a508 = 1.6f;
static f32 g_unk0091a50c = 1.6f;
static f32 g_unk0091a510 = 1.6f;
static f32 g_unk0091a514 = 1.6875f;
static f32 g_unk0091a518 = 1.6f;
static f32 g_unk0091a51c = 1.6f;
static f32 g_unk0091a520 = 0.045f;
static f32 g_unk0091a524 = 0.045f;
static f32 g_unk0091a528 = 0.045f;
static f32 g_unk0091a52c = 0.05f;
static f32 g_unk0091a530 = 0.015f;
static f32 g_unk0091a534 = 0.045f;
static f32 g_unk0091a538 = 0.045f;
static f32 g_unk0091a53c = 0.045f;
static f32 g_unk0091a540 = 0.075f;

extern i32 g_unk009c4968;
extern i32 g_unk00aab2dc;
extern i32 g_unk00ace83c;
extern i32 g_unk009c48dc;
extern f32 g_unk009c48e4;
extern i32 g_unk009c4938;
extern i32 g_unk009c4970;
extern f32 g_unk009c4974;
extern f32 g_unk009c4984;
extern f32 g_unk009c48d8;
extern f32 g_unk009c490c;
static f32 g_unk009c491c = 0.0f;
extern char **TTab;
extern "C" nugscn_s *things_scene;
extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
i32 CutScenePlayer_GetId_005ff1f0(void);
void *CutScenePlayer_Active_005ff1e0(void);
struct HINT;
HINT *Hint_FindHint(i32 id);

void FUN_004ed390(WORLDINFO_s *world) {
    SHOP_s *s = (SHOP_s *)world->shop;
    i32 code_count;
    i32 i;
    ShopSrc *e;
    if (s == 0) {
        s = (SHOP_s *)(world->shop = GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(SHOP_s)));
        memset(s, 0, sizeof(SHOP_s));
        s->hints = (shopitem_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x1d00);
        s->characters = (shopitem_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x3a00);
        s->cheats = (shopitem_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x1804);
        s->cheat_angles = (u16 *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x6a);
        s->gold_bricks = (shopitem_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x658);
        s->cutscenes = (shopitem_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x3a00);
        s->suits = (shopitem_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x1d00);
    }
    s->categories[0].type = 0;
    NuStrCpy(s->categories[0].name, "Hint");
    NuStrCpy(s->categories[0].special_name, "info");
    NuSpecialFind(things_scene, &s->categories[0].special, "info", 1);
    s->categories[1].type = 1;
    s->categories[1].name[0] = 0;
    s->categories[1].special_name[0] = 0;
    memset(&s->categories[1].special, 0, sizeof(s->categories[1].special));
    s->categories[2].type = 2;
    NuStrCpy(s->categories[2].name, "Extra");
    NuStrCpy(s->categories[2].special_name, "tool_box");
    NuSpecialFind(world->scn140, &s->categories[2].special, "tool_box", 1);
    s->categories[3].type = 3;
    NuStrCpy(s->categories[3].name, "Code");
    NuStrCpy(s->categories[3].special_name, "shop_question");
    NuSpecialFind(world->scn140, &s->categories[3].special, "shop_question", 1);
    s->categories[4].type = 4;
    NuStrCpy(s->categories[4].name, "Gold Bricks");
    NuStrCpy(s->categories[4].special_name, "gold_brick");
    NuSpecialFind(things_scene, &s->categories[4].special, "gold_brick", 1);
    s->categories[5].type = 5;
    NuStrCpy(s->categories[5].name, "Cut Scenes");
    NuStrCpy(s->categories[5].special_name, "FMV");
    NuSpecialFind(world->scn140, &s->categories[5].special, "fmv", 1);
    s->categories[6].type = 6;
    NuStrCpy(s->categories[6].name, "Suit Upgrades");
    NuStrCpy(s->categories[6].special_name, "tool_box");
    NuSpecialFind(world->scn140, &s->categories[6].special, "tool_box", 1);
    s->characters_end = 0;
    s->cheats_end = 0;
    memset(s->codes, 0, sizeof(s->codes));
    code_count = 0;
    s->character_count = 0;
    for (i = 0; i < g_unk0099569c.count; i++) {
        if (i >= 128) {
            break;
        }
        e = &g_unk0099569c.list[i];
        if (e != 0) {
            i32 id = (i16)e->a;
            s->characters[s->character_count].type = 1;
            s->characters[s->character_count].unlocked = 0;
            if (((u64)1 << (s->character_count % 32)) & ((ShopSave *)&Game)->shop_characters[s->character_count / 32]) {
                s->characters[s->character_count].unlocked = 1;
            }
            ShopCharacterData *ent = &((ShopCharacterData *)CDataList)[id];
            if (ent->name_id != -1) {
                NuStrCpy(s->characters[s->character_count].name, TTab[ent->name_id]);
            } else {
                NuStrCpy(s->characters[s->character_count].name, ent->file);
            }
            memset(&s->characters[s->character_count].special, 0, sizeof(s->characters[s->character_count].special));
            if (code_count < 181) {
                s->codes[code_count] = CRC_ProcessStringIgnoreCase(e->code);
                code_count++;
            }
            s->character_count++;
        }
    }
    FUN_004ebfe0(s);
    FUN_004ec060(world->scn140, "characters", 7, &s->characters_spline, &s->characters_angle);
    s->characters_cam = NuSplineFind(world->scn140, "char_cam");
    s->characters_points = NuSplineFind(world->scn140, "characters");
    FUN_004ec0e0((SHOP_s *)world->shop);
    s->characters_end = code_count;
    for (i = 0; i < s->cheat_count; i++) {
        if (code_count < 181) {
            s->codes[code_count] = CRC_ProcessStringIgnoreCase(((ShopCheatSystem *)CheatSystem)->cheats[s->cheats[i].item_id].code);
            code_count++;
        }
    }
    s->cheats_end = code_count;
    NuSpecialFind(world->scn140, &s->library_icon, "library_icon", 1);
    NuSpecialFind(world->scn140, &s->info_blank, "info_blank", 1);
    NuSpecialFind(world->scn140, &s->fmv_blank, "fmv_blank", 1);
    NuSpecialFind(world->scn140, &s->film, "shop_film1", 1);
    NuSpecialFind(world->scn140, &s->film_locked, "shop_film1b", 1);
    NuSpecialFind(world->scn140, &s->tool_blank, "tool_blank", 1);
    NuSpecialFind(world->scn140, &s->code_blank, "code_blank", 1);
    NuSpecialFind(things_scene, &s->question_icon, "question_icon", 1);
    NuSpecialFind(world->scn140, &s->up_arrow, "shop_upArrow", 1);
    NuSpecialFind(world->scn140, &s->cutscene_base, "cutscene_base", 1);
    FUN_004ec9e0((char *)world->shop);
    FUN_004ec4b0((SHOP_s *)world->shop);
    FUN_004ec7f0((char *)world->shop);
    for (i = 0; i < g_unk009c4968; i++) {
        ShopHint *hint = (ShopHint *)Hint_FindHint(g_unk0091a494[i]);
        s->hints[i].type = 0;
        s->hints[i].item_id = i;
        s->hints[i].price = hint != 0 ? hint->price : 0;
        s->hints[i].unlocked = 0;
        if (((u64)1 << (i % 32)) & ((ShopSave *)&Game)->shop_hints[i / 32]) {
            s->hints[i].unlocked = 1;
        }
        if (s->hints[i].price == 0) {
            s->hints[i].unlocked = 1;
        }
        s->hints[i].special = s->code_symbols[i];
    }
    s->cam = NuSplineFind(world->scn140, "shop_cam");
    if (s->cam != 0) {
        s->cam_from = &s->cam->pts[0];
        s->cam_to = &s->cam->pts[1];
    } else {
        s->cam_from = 0;
        s->cam_to = 0;
    }
    FUN_004ebdd0("shop_cam1");
    if (s->character_count > 0) {
        for (i = 0; i < 7; i++) {
            s->character_ring[i] = (i + s->character_count - 3) % s->character_count;
            if (s->characters_spline != 0) {
                s->character_pos[i] = s->characters_spline->pts[i];
            } else {
                s->character_pos[i] = s->sub_pos[i];
            }
        }
    }
    if (g_unk009c4968 > 0) {
        for (i = 0; i < 7; i++) {
            s->hint_ring[i] = (i + g_unk009c4968 - 3) % g_unk009c4968;
            s->hint_pos[i] = s->sub_pos[i];
        }
    }
    if (s->cheat_count > 0) {
        for (i = 0; i < 7; i++) {
            s->cheat_ring[i] = (i + s->cheat_count - 3) % s->cheat_count;
            s->cheat_pos[i] = s->sub_pos[i];
        }
    }
    i32 price = 10000;
    for (i = 0; i < g_unk00aab2dc; i++) {
        s->gold_bricks[i].type = 4;
        s->gold_bricks[i].item_id = i;
        s->gold_bricks[i].price = price;
        s->gold_bricks[i].special = s->categories[4].special;
        s->gold_bricks[i].unlocked = 0;
        if (((u64)1 << (i % 32)) & ((ShopSave *)&Game)->shop_gold_bricks[i / 32]) {
            s->gold_bricks[i].unlocked = 1;
        }
        price += 5000;
    }
    for (i = 0; i < 7; i++) {
        s->gold_brick_ring[i] = (i + 11) % 14;
        s->gold_brick_pos[i] = s->sub_pos[i];
    }
    g_unk0091a4e4 = CutScenePlayer_GetId_005ff1f0();
    for (i = 0; i < g_unk0091a4e4; i++) {
        if (i >= 128) {
            break;
        }
        s->cutscenes[i].type = 5;
        s->cutscenes[i].item_id = i;
        s->cutscenes[i].price = 0;
        s->cutscenes[i].special = s->categories[5].special;
        s->cutscenes[i].unlocked = 0;
    }
    s->cutscenes_cam = NuSplineFind(world->scn140, "cut_cam");
    s->cutscenes_spline = NuSplineFind(world->scn140, "cut_cam");
    if (g_unk00ace83c == 0 && g_unk0091a4e4 > 0) {
        for (i = 0; i < 7; i++) {
            s->cutscene_ring[i] = (i + g_unk0091a4e4 - 3) % g_unk0091a4e4;
            s->cutscene_pos[i] = s->sub_pos[i];
        }
    }
    if (s->suit_count > 0) {
        for (i = 0; i < 7; i++) {
            s->suit_ring[i] = (i + s->suit_count - 3) % s->suit_count;
            s->suit_pos[i] = s->sub_pos[i];
        }
    }
    g_unk009c48dc = 0;
    g_unk009c48e4 = 0.4f;
    g_unk009c491c = 1.0f;
    g_unk009c4974 = 1.4f;
    g_unk009c4970 = g_unk00ace83c != 0 ? g_unk009c4938 : 0;
    g_unk009c4984 = 1.4f;
    g_unk009c490c = 1.0f;
    g_unk009c48d8 = 1.0f;
    s->category_normal_scale[0] = g_unk0091a4f0;
    s->category_normal_scale[1] = g_unk0091a4f8;
    s->category_normal_scale[2] = g_unk0091a4f4;
    s->category_normal_scale[3] = 1.0f;
    s->category_normal_scale[4] = g_unk0091a4fc;
    s->category_normal_scale[5] = g_unk0091a500;
    s->category_normal_scale[6] = g_unk0091a504;
    s->category_selected_scale[0] = s->category_normal_scale[0] * g_unk0091a508;
    s->category_selected_scale[1] = s->category_normal_scale[1] * g_unk0091a50c;
    s->category_selected_scale[2] = s->category_normal_scale[2] * g_unk0091a510;
    s->category_selected_scale[3] = s->category_normal_scale[3];
    s->category_selected_scale[4] = s->category_normal_scale[4] * g_unk0091a514;
    s->category_selected_scale[5] = s->category_normal_scale[5] * g_unk0091a518;
    s->category_selected_scale[6] = s->category_normal_scale[6] * g_unk0091a51c;
    s->category_selected_push[0] = g_unk0091a520;
    s->category_selected_push[1] = g_unk0091a524;
    s->category_selected_push[2] = g_unk0091a528;
    s->category_selected_push[3] = g_unk0091a52c;
    s->category_selected_push[4] = g_unk0091a530;
    s->category_selected_push[5] = g_unk0091a534;
    s->category_selected_push[6] = g_unk0091a538;
    s->category_normal_push[0] = 0.0f;
    s->category_normal_push[1] = 0.0f;
    s->category_normal_push[2] = -0.005f;
    s->category_normal_push[3] = 0.0f;
    s->category_normal_push[4] = -0.01f;
    s->category_normal_push[5] = 0.0f;
    s->category_normal_push[6] = -0.005f;
    for (i = 0; i < 7; i++) {
        s->category_scale[i] = s->category_normal_scale[i];
        s->category_push[i] = s->category_normal_push[i];
    }
    s->fee4 = g_unk0091a53c;
    s->fee8 = g_unk0091a540;
    s->selected_push = 0.05f;
    s->normal_push = 0.02f;
    s->left_push = 0.02f;
    s->right_push = 0.02f;
    s->middle_push = 0.05f;
    memset(s->letter_lift, 0, sizeof(s->letter_lift));
    s->cutscene_player = (CUT_PLAYER_ACTIVE *)CutScenePlayer_Active_005ff1e0();
}

extern f32 g_unk00943e84;
void FUN_004e6a00(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot);
extern f32 g_unk009ccd98;
extern f32 g_unk00943e80;
void FUN_004e6c90(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot, f32 extra);
extern f32 g_unk00943e7c;

extern f32 g_unk009c490c;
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

i32 AddToCollection(i32 id);
i32 AddToGoldBricks(void);
i32 FUN_005ff220(i32 index);
i32 FUN_005ff2e0(i32 index);
extern "C" i32 CHARCOUNT;
extern f32 CoinTotalScale;
extern i32 g_unk00aab2a4;
extern i32 g_unk00aab2c4;
extern i32 g_unk00aab2cc;
extern i32 g_unk00aab2d4;
extern i32 g_unk009c26e4;
extern ShopSave g_unk00995770;

static i32 FUN_004ee4e0(shopitem_s *items, i32 index) {
    return ((ShopSave *)&Game)->coins >= items[index].price;
}

// Marks an item as bought and, when charge is set, takes the coins.
static i32 FUN_004ee500(SHOP_s *shop, shopitem_s *items, i32 index, i32 charge) {
    u32 *bits = 0;
    if (items[index].type == 0) {
        bits = ((ShopSave *)&Game)->shop_hints;
    } else if (items[index].type == 1) {
        bits = ((ShopSave *)&Game)->shop_characters;
    } else if (items[index].type == 2) {
        ShopCheatData *cheat = ((ShopCheatSystem *)CheatSystem)->cheats[shop->cheats[index].item_id].data;
        bits = ((ShopSave *)&Game)->shop_cheats;
        if (cheat->flags & 0x4000000) {
            Cheat_SetOn((CHEAT_s *)cheat, 1, 1);
        }
    } else if (items[index].type == 4) {
        bits = ((ShopSave *)&Game)->shop_gold_bricks;
    } else if (items[index].type == 5) {
        PlaySfx("MenuSelect", 0);
        return 1;
    } else if (items[index].type == 6) {
        bits = ((ShopSave *)&Game)->shop_suits;
        Cheat_SetOn((CHEAT_s *)((ShopCheatSystem *)CheatSystem)->cheats[shop->suits[index].item_id].data, 1, 1);
    }
    if (bits != 0) {
        bits[index / 32] |= (u32)((u64)1 << (index % 32));
    }
    if (charge != 0) {
        ((ShopSave *)&Game)->coins -= items[index].price;
    }
    items[index].unlocked = 1;
    shop->bought_timer = g_unk0091a4e8;
    if (charge != 0) {
        Shop_BuyCheatFx();
    }
    return 1;
}

static i32 FUN_004ee6a0(SHOP_s *shop, shopitem_s *items, i32 index) {
    i32 bought = 0;
    shopitem_s *item = &items[index];
    i32 id;
    switch (item->type) {
        case 1:
            if (item->unlocked == 1) {
                return 0;
            }
            id = item->item_id;
            if (id < 0 || id >= CHARCOUNT) {
                return 0;
            }
            if (!FUN_004ebb00(id)) {
                GameAudio_PlaySfx(0x3b, 0, 0, 0);
                g_unk009c4930 = 1.5f;
                return 0;
            }
            if (!FUN_004ee4e0(items, index)) {
                CoinTotalScale = 1.5f;
                return -1;
            }
            bought = AddToCollection(id);
            if (bought != 0) {
                AddToCompletionPoints(g_unk00aab2a4);
            }
            break;
        case 0: {
            id = item->item_id;
            if (item->unlocked == 1 || item->price == 0) {
                break;
            }
            if (((ShopSave *)&Game)->coins < item->price) {
                CoinTotalScale = 1.5f;
                return -1;
            }
            AddToCompletionPoints(g_unk00aab2d0);
            ShopHint *hint = (ShopHint *)Hint_FindHint(g_unk0091a494[id]);
            if (hint != 0) {
                hint->flags |= 2;
            }
            bought = 1;
            break;
        }
        case 2: {
            id = item->item_id;
            if (item->unlocked == 1 || CheatUnlocked(id) != 0) {
                return 0;
            }
            char area = ((ShopCheatSystem *)CheatSystem)->cheats[id].area;
            if (area != -1 && (((ShopSave *)&Game)->areas[area].flags7 & 1) == 0) {
                GameAudio_PlaySfx(0x3b, 0, 0, 0);
                g_unk009c4930 = 1.5f;
                return 0;
            }
            if (!FUN_004ee4e0(items, index)) {
                CoinTotalScale = 1.5f;
                return -1;
            }
            UnlockCheat(id);
            AddToCompletionPoints(g_unk00aab2cc);
            bought = 1;
            break;
        }
        case 4:
            if (item->unlocked == 1 || item->price == 0) {
                return 0;
            }
            if (((ShopSave *)&Game)->play_time < (f32)(index * 3600)) {
                GameAudio_PlaySfx(0x3b, 0, 0, 0);
                g_unk009c4930 = 1.5f;
                return 0;
            }
            if (((ShopSave *)&Game)->coins < item->price) {
                CoinTotalScale = 1.5f;
                return -1;
            }
            AddToCompletionPoints(g_unk00aab2d4);
            AddToGoldBricks();
            bought = 1;
            break;
        case 5:
            if (FUN_005ff220(index) == 0) {
                PlaySfx("MenuNoEntry", 0);
                g_unk009c4930 = 1.5f;
                return 0;
            }
            id = index;
            g_unk00ace83c = 1;
            g_unk009c493c = (i32)g_unk009c4940;
            for (i32 i = 0; i < 3; i++) {
                g_unk009c4944[i] = (i32)g_unk009c4978[i];
                g_unk009c495c[i] = (i32)g_unk009c4920[i];
            }
            g_unk009c4988 = (i32)ShopDrawPanelFn;
            g_unk009c4914 = g_unk009c4918;
            g_unk009c492c = g_unk009c4958;
            g_unk009c4954 = g_unk009c496c;
            g_unk009c4938 = g_unk009c4970;
            shop->f1280 = shop->category_scale[5];
            shop->f1284 = shop->category_push[5];
            g_unk009c4940 = 0;
            g_unk009c4920[0] = 0;
            g_unk009c4978[0] = 0;
            g_unk009c4920[1] = 0;
            g_unk009c4978[1] = 0;
            g_unk009c4920[2] = 0;
            g_unk009c4978[2] = 0;
            g_unk009c4958 = 0;
            g_unk009c496c = 0;
            SHOPACTIVE = 0;
            FUN_004ee500(shop, items, id, 0);
            shop->bought_timer = 0.0f;
            g_unk00995770.play_time = ((ShopSave *)&Game)->play_time;
            if (memcmp(&g_unk00995770, &Game, sizeof(ShopSave)) != 0) {
                g_unk009c26e4 = 1;
            }
            FUN_005ff2e0(id);
            return 1;
        case 6: {
            id = item->item_id;
            if (item->unlocked == 1 || CheatUnlocked(id) != 0) {
                return 0;
            }
            char area = ((ShopCheatSystem *)CheatSystem)->cheats[id].area;
            if (area != -1 && (((ShopSave *)&Game)->areas[area].flags7 & 1) == 0) {
                GameAudio_PlaySfx(0x3b, 0, 0, 0);
                g_unk009c4930 = 1.5f;
                return 0;
            }
            if (!FUN_004ee4e0(items, index)) {
                CoinTotalScale = 1.5f;
                return -1;
            }
            UnlockCheat(id);
            AddToCompletionPoints(g_unk00aab2cc);
            bought = 1;
            break;
        }
        default:
            return -1;
    }
    if (bought != 0) {
        FUN_004ee500(shop, items, index, 1);
    }
    return 1;
}

extern i16 g_unk009c50e4;
extern i16 g_unk009c5160;
extern i16 g_unk009c51e8;
extern i16 g_unk009c52e8;
extern i16 g_unk009c52ec;
extern i16 g_unk009c52f0;
extern i16 g_unk009c52f4;

static void FUN_004eeb90(void) {
    if (g_unk009c48ec > 0.0f) {
        i32 text;
        if (g_unk009c4970 == 0) {
            text = g_unk009c52e8;
        } else if (g_unk009c4970 == 1) {
            text = g_unk009c50e4;
        } else if (g_unk009c4970 == 2) {
            text = g_unk009c52f0;
        } else if (g_unk009c4970 == 4) {
            text = g_unk009c5160;
        } else if (g_unk009c4970 == 5) {
            text = g_unk009c51e8;
        } else if (g_unk009c4970 == 6) {
            text = g_unk009c52f4;
        } else {
            text = g_unk009c52ec;
        }
        SmartTextEx(TTab[text], 0.0f, (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f, 0.8f, 0.8f, 0.8f, 0, 255, 255, 255, 1.7f,
                    1, 0, 0, (i32)(g_unk009c48ec * 128.0));
    }
}

extern i16 g_unk009c50e0;
extern i16 g_unk009c5130;
extern i16 g_unk009c515c;
extern i16 tUNKNOWN;
extern "C" i32 NuSPrintf(char *buffer, const char *format, ...);
void FUN_005ff380(i32 index, char *title, char *subtitle, i32 available);
extern "C" void CoinTotal_Draw(u32 coins, f32 y, f32 scale, i32 x, f32 alpha, u8 red, u8 green, u8 blue);

// The name of the chosen item, and its price or why it cannot be bought yet
static void DrawSubItemMenu2D(void) {
    char title[128];
    char subtitle[128];
    f32 y;
    f32 scale;
    i32 buyable = 0;
    i32 show_name = 0;
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return;
    }
    shopitem_s *item = 0;
    char *name = 0;
    if (g_unk009c4970 == 1) {
        item = &s->characters[g_unk009c49a8];
        name = item->name;
        if (item->unlocked == 1) {
            show_name = 1;
            buyable = 0;
        } else if (FUN_004ebb00(item->item_id)) {
            show_name = 1;
            buyable = 1;
        } else {
            scale = g_unk009c4930 * 0.7f;
            y = (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5);
            SmartTextEx(TTab[g_unk009c50e0], 0.0f, y, 1.0f, scale, scale, scale, 0, 255, 0, 0, 1.7f, 1, 0, 0, (i32)(g_unk009c48ec * 128.0));
        }
    } else if (g_unk009c4970 == 0) {
        item = &s->hints[s->hint_ring[3]];
        name = item->name;
        show_name = 0;
        if (item->unlocked == 1) {
            buyable = 0;
        } else {
            buyable = item->price > 0;
        }
    } else if (g_unk009c4970 == 2) {
        item = &s->cheats[g_unk009c49a4];
        i32 id = item->item_id;
        NuStrCpy(subtitle,
                 TTab[((ShopCheatSystem *)CheatSystem)->cheats[id].data->text ? *((ShopCheatSystem *)CheatSystem)->cheats[id].data->text
                                                                              : tUNKNOWN]);
        name = subtitle;
        if (item->unlocked == 1) {
            show_name = 1;
            buyable = 0;
        } else {
            i8 area = ((ShopCheatSystem *)CheatSystem)->cheats[id].area;
            if (area != -1 && !(((ShopSave *)&Game)->areas[area].flags7 & 1)) {
                NuSPrintf(title, "%s %i", TTab[g_unk009c5130], ((ShopCheatSystem *)CheatSystem)->cheats[id].number + 1);
                scale = g_unk009c4930 * 0.6f;
                SmartTextEx(title, 0.0f, HubEpisodeTitleY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 255, 255, 1.7f, 1, 0, 0,
                            (i32)(g_unk009c48ec * 128.0));
                SmartTextEx(TTab[g_unk009c50e0], 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0, 255, 0, 0, 1.7f, 1, 0, 0,
                            (i32)(g_unk009c48ec * 128.0));
                show_name = 0;
                buyable = 0;
            } else {
                show_name = 1;
                buyable = 1;
            }
        }
    } else if (g_unk009c4970 == 4) {
        item = &s->gold_bricks[s->gold_brick_ring[3]];
        i32 id = item->item_id;
        NuSPrintf(title, "%s %i", TTab[g_unk009c515c], id + 1);
        name = title;
        if (item->unlocked == 1) {
            show_name = 1;
            buyable = 0;
        } else if (((ShopSave *)&Game)->play_time < (f32)(id * 3600)) {
            SmartTextEx(title, 0.0f, HubEpisodeTitleY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 255, 255, 1.7f, 1, 0, 0,
                        (i32)(g_unk009c48ec * 128.0));
            scale = g_unk009c4930 * 0.6f;
            SmartTextEx(TTab[g_unk009c50e0], 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0, 255, 0, 0, 1.7f, 1, 0, 0,
                        (i32)(g_unk009c48ec * 128.0));
            show_name = 0;
            buyable = 0;
        } else {
            show_name = 1;
            buyable = 1;
        }
    } else if (g_unk009c4970 == 5) {
        i32 id = g_unk009c49ac;
        i32 available = FUN_005ff220(id);
        FUN_005ff380(id, title, subtitle, available);
        SmartTextEx(title, 0.0f, HubEpisodeTitleY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 255, 255, 1.7f, 1, 0, 0, (i32)(g_unk009c48ec * 128.0));
        if (available && s->cutscene_player != 0) {
            SmartTextEx(subtitle, 0.0f, HubEpisodeSubtitleY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0, 1.7f, 1, 0, 0,
                        (i32)(g_unk009c48ec * 128.0));
        } else {
            scale = g_unk009c4930 * 0.6f;
            SmartTextEx(TTab[g_unk009c50e0], 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0, 255, 0, 0, 1.7f, 1, 0, 0,
                        (i32)(g_unk009c48ec * 128.0));
        }
        show_name = 0;
        buyable = 0;
    } else if (g_unk009c4970 == 6) {
        item = &s->suits[s->suit_ring[3]];
        i32 id = item->item_id;
        NuStrCpy(subtitle,
                 TTab[((ShopCheatSystem *)CheatSystem)->cheats[id].data->text ? *((ShopCheatSystem *)CheatSystem)->cheats[id].data->text
                                                                              : tUNKNOWN]);
        name = subtitle;
        if (item->unlocked == 1) {
            show_name = 1;
            buyable = 0;
        } else {
            i8 area = ((ShopCheatSystem *)CheatSystem)->cheats[id].area;
            if (area != -1 && !(((ShopSave *)&Game)->areas[area].flags7 & 1)) {
                NuSPrintf(title, "%s %i", TTab[g_unk009c5130], ((ShopCheatSystem *)CheatSystem)->cheats[id].number + 1);
                scale = g_unk009c4930 * 0.6f;
                SmartTextEx(title, 0.0f, HubEpisodeTitleY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 255, 255, 1.7f, 1, 0, 0,
                            (i32)(g_unk009c48ec * 128.0));
                SmartTextEx(TTab[g_unk009c50e0], 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0, 255, 0, 0, 1.7f, 1, 0, 0,
                            (i32)(g_unk009c48ec * 128.0));
                show_name = 0;
                buyable = 0;
            } else {
                show_name = 1;
                buyable = 1;
            }
        }
    }
    if (g_unk009c48ec > 0.0f) {
        if (show_name) {
            if (buyable) {
                y = HubEpisodeTitleY;
                scale = 0.6f;
            } else {
                y = (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5);
                scale = 0.8f;
            }
            SmartTextEx(name, 0.0f, y, 1.0f, scale, scale, scale, 0, 255, 255, 255, 1.7f, 1, 0, 0, (i32)(g_unk009c48ec * 128.0));
        }
        if (buyable && item) {
            CoinTotal_Draw(item->price, HubEpisodeSubtitleY, 1.2f, 0, g_unk009c48ec, 255, 191, 0);
        }
    }
}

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

// from lb1 legogame/shop_unk.cpp
void FUN_004f1a50(SHOP_s *s) {
    shopitem_s *items;
    i32 index;
    switch (g_unk009c4970) {
        case 1:
            items = s->characters;
            index = g_unk009c49a8;
            break;
        case 2:
            items = s->cheats;
            index = g_unk009c49a4;
            break;
        case 5:
            items = s->cutscenes;
            index = g_unk009c49ac;
            break;
        case 0:
            items = s->hints;
            index = s->hint_ring[3];
            break;
        case 4:
            items = s->gold_bricks;
            index = s->gold_brick_ring[3];
            break;
        case 6:
            items = s->suits;
            index = s->suit_ring[3];
            break;
        default:
            return;
    }
    if (items == 0 || index == -1) {
        return;
    }
    i32 result = FUN_004ee6a0(s, items, index);
    if (result == -1) {
        PlaySfx("Shop_NotEnufMuny", 0);
        return;
    }
    if (result == 1) {
        g_unk009c48ec = 0.0f;
    }
}

struct ShopStickIn {
    u8 p0, p1, p2, p3, h0, h1, h2, h3, a, b;
};

struct APIDEBRISSYS_s;
void GameCam_Blend(struct GAMECAMERA_s *cam, f32 duration, f32 curve, i32 mode);
extern struct GAMECAMERA_s *GameCam;
void Hint_ResetHint(i32 id, i32 x);
extern "C" void Hint_SetHintFromId(i32 id, i32 x, i32 y);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern i32 g_unk009383b8;
extern i16 g_unk009383bc[];

#define DEBRIS_ID g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)]

static i32 FUN_004f1b60(i32 x) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    shopitem_s *items;
    i32 *grid;
    nuvec_s *pos;
    i32 *cnt;
    f32 factor;
    f32 scale = 0.0f;
    i32 moved = 0;
    i32 left = 0;
    i32 right = 0;
    i32 up = 0;
    i32 down = 0;
    i32 confirm = 0;
    i32 cancel = 0;
    ShopStickIn in;
    nuvec_s v;
    if (s == 0) {
        return 1;
    }
    ShopStickEdges_Get((ShopStickEdges *)&in);
    if (s->hint_delay > 0.0f) {
        s->hint_delay = s->hint_delay - FRAMETIME;
        g_unk009c48ec = 0.0f;
    }
    if (s->leaving != 0) {
        g_unk009c48ec = 0.0f;
    }
    if (g_unk009c4970 == 0) {
        grid = s->hint_ring;
        items = s->hints;
        pos = &s->hint_pos[0];
        cnt = &g_unk009c4968;
        if (s->hint_delay <= 0.0f && (items[grid[3]].unlocked == 1 || items[grid[3]].price == 0)) {
            Hint_ResetHint(g_unk0091a494[items[grid[3]].item_id], 0);
            Hint_SetHintFromId(g_unk0091a494[items[grid[3]].item_id], 1, 0);
        } else {
            Hint_CancelCurrent();
        }
        scale = s->normal_push;
    } else if (g_unk009c4970 == 1) {
        grid = s->character_ring;
        pos = &s->character_pos[0];
        items = s->characters;
        cnt = &s->character_count;
        scale = s->normal_push;
    } else if (g_unk009c4970 == 2) {
        grid = s->cheat_ring;
        pos = &s->cheat_pos[0];
        items = s->cheats;
        cnt = &s->cheat_count;
        scale = s->normal_push;
    } else if (g_unk009c4970 == 4) {
        grid = s->gold_brick_ring;
        pos = &s->gold_brick_pos[0];
        items = s->gold_bricks;
        cnt = &g_unk00aab2dc;
        scale = s->normal_push;
    } else if (g_unk009c4970 == 5) {
        grid = s->cutscene_ring;
        pos = &s->cutscene_pos[0];
        items = s->cutscenes;
        cnt = &g_unk0091a4e4;
        scale = s->normal_push;
    } else if (g_unk009c4970 == 6) {
        grid = s->suit_ring;
        pos = &s->suit_pos[0];
        items = s->suits;
        cnt = &s->suit_count;
        scale = s->normal_push;
    } else {
        grid = 0;
        items = 0;
        pos = 0;
        cnt = 0;
    }
    if (s->move_time >= 0.0f) {
        s->move_time -= FRAMETIME;
        if (s->move_time < 0.0f) {
            g_unk009c48ec = 0.0f;
        }
    }
    if (s->fade_direction != 0) {
        factor = 1.0f - s->move_time / s->move_duration;
        factor = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) + 1.0f) * 0.5f;
        if (s->fade_direction == 1) {
            factor = MAX(0.0f, MIN(factor, 1.0f));
            g_unk009c48e8 = 0.0f + factor;
        } else if (s->fade_direction == -1) {
            factor = MAX(0.0f, MIN(factor, 1.0f));
            g_unk009c48e8 = (f32)(1.0f + (factor * -1.0));
        }
    }
    if (g_unk009c48e0 != 0) {
        if (g_unk009c48e0 == 1) {
            moved = FUN_004effb0((char *)s, (char *)pos, (char *)grid, *cnt);
            if (s->move_time == 0.0f) {
                GameAudio_PlaySfx(0x38, 0, 0, 0);
                if (moved != 0 && items != 0 && items[grid[3]].type == 0 && items[grid[3]].unlocked == 1) {
                    FUN_004f1a50(s);
                }
                if (g_unk009c4970 == 2) {
                    g_unk009c49a4--;
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                } else if (g_unk009c4970 == 1) {
                    g_unk009c49a8--;
                    if (g_unk009c49a8 < 0) {
                        g_unk009c49a8 = s->character_count - 1;
                    }
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                }
            }
        } else if (g_unk009c48e0 == 2) {
            moved = FUN_004ef720((char *)s, (char *)pos, (char *)grid, *cnt);
            if (s->move_time == 0.0f) {
                GameAudio_PlaySfx(0x38, 0, 0, 0);
                if (moved != 0 && items != 0 && items[grid[3]].type == 0 && items[grid[3]].unlocked == 1) {
                    FUN_004f1a50(s);
                }
                if (g_unk009c4970 == 2) {
                    g_unk009c49a4++;
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                } else if (g_unk009c4970 == 1) {
                    if (++g_unk009c49a8 >= s->character_count) {
                        g_unk009c49a8 = 0;
                    }
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                }
            }
        } else if (g_unk009c48e0 == 4) {
            if (g_unk009c4970 == 2) {
                moved = FUN_004f0840((char *)s, (char *)pos, (char *)grid, *cnt);
            } else if (g_unk009c4970 == 5) {
                moved = FUN_004effb0((char *)s, (char *)pos, (char *)grid, *cnt);
            }
            if (s->move_time == 0.0f) {
                GameAudio_PlaySfx(0x38, 0, 0, 0);
                if (moved != 0 && items != 0 && items[grid[3]].type == 0 && items[grid[3]].unlocked == 1) {
                    FUN_004f1a50(s);
                }
                if (g_unk009c4970 == 2) {
                    g_unk009c49a4 += 6;
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                } else if (g_unk009c4970 == 5) {
                    g_unk009c49ac--;
                    if (g_unk009c49ac < 0) {
                        g_unk009c49ac = g_unk0091a4e4 - 1;
                    }
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                }
            }
        } else if (g_unk009c48e0 == 3) {
            if (g_unk009c4970 == 2) {
                moved = FUN_004f1150((char *)s, (char *)pos, (char *)grid);
            } else if (g_unk009c4970 == 5) {
                moved = FUN_004ef720((char *)s, (char *)pos, (char *)grid, *cnt);
            }
            if (s->move_time == 0.0f) {
                GameAudio_PlaySfx(0x38, 0, 0, 0);
                if (moved != 0 && items != 0 && items[grid[3]].type == 0 && items[grid[3]].unlocked == 1) {
                    FUN_004f1a50(s);
                }
                if (g_unk009c4970 == 2) {
                    g_unk009c49a4 -= 6;
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                } else if (g_unk009c4970 == 5) {
                    if (++g_unk009c49ac >= g_unk0091a4e4) {
                        g_unk009c49ac = 0;
                    }
                    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
                }
            }
        }
    }
    if (s->move_time < 0.0f) {
        s->fade_direction = 0;
        if (in.h0) {
            if (g_unk009c4970 == 2) {
                // the grid is six items wide
                switch (g_unk009c49a4) {
                    case 0:
                    case 6:
                    case 12:
                    case 18:
                        left = 0;
                        break;
                    default:
                        left = 1;
                        break;
                }
            } else if (g_unk009c4970 != 5) {
                left = 1;
            }
        } else if (in.h1) {
            if (g_unk009c4970 == 2) {
                switch (g_unk009c49a4) {
                    case 5:
                    case 11:
                    case 17:
                    case 23:
                        right = 0;
                        break;
                    default:
                        right = 1;
                        break;
                }
            } else if (g_unk009c4970 != 5) {
                right = 1;
            }
        } else if (in.h3) {
            if ((g_unk009c4970 == 2 && g_unk009c49a4 + 6 < s->cheat_count) || g_unk009c4970 == 5) {
                down = 1;
            }
        } else if (in.h2) {
            if ((g_unk009c4970 == 2 && g_unk009c49a4 - 6 >= 0) || g_unk009c4970 == 5) {
                up = 1;
            }
        } else if (in.a) {
            confirm = 1;
        } else if (in.b) {
            cancel = 1;
        }
    }
    if (s->leaving == 0) {
        if (left) {
            g_unk009c48f0 = 0.0f;
            g_unk009c4908 = 1.0f;
            g_unk009c48f4 = 0.4f;
            g_unk009c48f8 = 0.8f;
            g_unk009c4900 = 0.8f;
            g_unk009c4904 = 0.4f;
            v = s->sub_pos[0];
            v.y += scale;
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, DEBRIS_ID, &v);
            v = s->sub_pos[6];
            v.y += scale;
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, DEBRIS_ID, &v);
            g_unk009c48e0 = 1;
            s->move_time = s->move_duration = 0.125f;
            s->move_direction = 2;
            s->hint_delay = 0.2f;
        } else if (right) {
            g_unk009c48f0 = 1.0f;
            g_unk009c4908 = 0.0f;
            g_unk009c48f4 = 0.4f;
            g_unk009c48f8 = 0.8f;
            g_unk009c4900 = 0.8f;
            g_unk009c4904 = 0.4f;
            v = s->sub_pos[6];
            v.y += scale;
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, DEBRIS_ID, &v);
            v = s->sub_pos[0];
            v.y += scale;
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, DEBRIS_ID, &v);
            g_unk009c48e0 = 2;
            s->move_duration = 0.125f;
            s->move_direction = 1;
            s->move_time = 0.125f;
            s->hint_delay = 0.2f;
        } else if (down) {
            g_unk009c48e0 = 4;
            s->move_direction = 0;
            s->move_duration = 0.125f;
            s->move_time = 0.125f;
            s->hint_delay = 0.2f;
        } else if (up) {
            g_unk009c48e0 = 3;
            s->move_direction = 0;
            s->move_duration = 0.125f;
            s->move_time = 0.125f;
            s->hint_delay = 0.2f;
        }
        if (cancel) {
            s->move_duration = 0.125f;
            s->move_time = 0.125f;
            s->fade_direction = -1;
            s->move_direction = 0;
            s->leaving = 1;
            GameAudio_PlaySfx(0x3a, 0, 0, 0);
        }
        if (confirm) {
            FUN_004f1a50(s);
        }
    }
    if (s->leaving != 0 && s->move_time < 0.0f) {
        s->move_duration = 0.125f;
        s->move_time = 0.125f;
        s->leaving = 0;
        s->fade_direction = -1;
        s->move_direction = 0;
        g_unk009c4994 = -1;
        GameCam_Blend(GameCam, 0.6f, 0.0f, 1);
        g_unk009c48ec = 0.0f;
        return 1;
    }
    return 2;
}

struct ShopClip { // size 0x44
    i16 level_id;
    u8 pad2[0x44 - 2];
};

struct CUT_PLAYER_ACTIVE {
    ShopClip *clips;
};

struct ShopArea {
    u8 pad0[0x80];
    u8 b80;
};

extern "C" LEVELDATA_s *LDataList;
extern ShopArea *g_unk009c3cd8;
extern ShopArea *g_unk009c3ce0;
extern i32 g_unk0091a698;
static f32 g_unk0091a4ec = 0.5f;

static void FUN_004f2a90(void) {
    f32 bing = 0.0f;
    f32 bing_scale;
    f32 item_scale = 0.0f;
    f32 normal_push = 0.0f;
    f32 scale;
    f32 ypush;
    shopitem_s *items = 0;
    i32 *ids = 0;
    nuvec_s *positions = 0;
    u16 rotation = 0;
    i32 slot;
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return;
    }
    if (s->bought_timer > 0.0f) {
        bing = s->bought_timer / g_unk0091a4e8;
        s->bought_timer = s->bought_timer - FRAMETIME;
    } else {
        s->bought_timer = 0.0f;
    }
    bing_scale = (f32)(1.0 - ((f64)NuSinApprox(0x4000 - (i32)((f64)s->bought_timer * -32768.0)) + 1.0) * 0.5);
    switch (g_unk009c4970) {
        case 0:
            items = s->hints;
            item_scale = g_unk0091a4f0;
            ids = s->hint_ring;
            positions = &s->hint_pos[0];
            normal_push = s->normal_push;
            break;
        case 4:
            items = s->gold_bricks;
            item_scale = g_unk0091a4fc;
            ids = s->gold_brick_ring;
            positions = &s->gold_brick_pos[0];
            normal_push = s->normal_push;
            break;
        case 5:
            items = s->cutscenes;
            item_scale = g_unk0091a500;
            ids = s->cutscene_ring;
            positions = &s->cutscene_pos[0];
            normal_push = s->normal_push;
            break;
        case 6:
            items = s->suits;
            item_scale = g_unk0091a504;
            ids = s->suit_ring;
            positions = &s->suit_pos[0];
            normal_push = s->normal_push;
            break;
    }
    for (slot = 0; slot < 7; slot++) {
        shopitem_s *item;
        if ((g_unk009c48e0 == 1 && slot == 6) || (g_unk009c48e0 == 2 && slot == 0)) {
            continue;
        }
        rotation = 0;
        if (slot == 0) {
            scale = g_unk009c48e8 * item_scale * g_unk009c48f0;
            ypush = normal_push * g_unk009c48f0;
        } else if (slot == 6) {
            scale = g_unk009c48e8 * item_scale * g_unk009c4908;
            ypush = normal_push * g_unk009c4908;
        } else if (g_unk009c48e0 == 1 && slot == 5) {
            scale = g_unk009c48e8 * item_scale * g_unk009c4908;
            ypush = normal_push * g_unk009c4908;
        } else if (g_unk009c48e0 == 2 && slot == 1) {
            scale = g_unk009c48e8 * item_scale * g_unk009c48f0;
            ypush = normal_push * g_unk009c48f0;
        } else if (slot == 2) {
            scale = g_unk009c490c * item_scale * g_unk009c48e8;
            ypush = s->left_push;
        } else if (slot == 3) {
            if (s->bought_timer >= 0.0f) {
                rotation = (u16)(i32)((f64)(-bing) * 65536.0);
            }
            scale = g_unk009c4984 * item_scale * g_unk009c48e8 + g_unk0091a4ec * bing_scale;
            ypush = s->middle_push;
        } else if (slot == 4) {
            scale = g_unk009c48d8 * item_scale * g_unk009c48e8;
            ypush = s->right_push;
        } else {
            scale = g_unk009c48e8 * item_scale;
            ypush = normal_push;
        }
        item = &items[ids[slot]];
        switch (g_unk009c4970) {
            case 0:
                if (item->unlocked == 1) {
                    if (s->bought_timer > 0.0f) {
                        if (slot == 3) {
                            rotation += (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                        } else {
                            rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                        }
                    } else {
                        rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                    }
                }
                if (item->unlocked != 1) {
                    rotation = 0;
                }
                rotation += s->shelf_angle;
                if (items[ids[slot]].unlocked == 1) {
                    FUN_004ecf20((void *)&s->categories[0].special, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                } else {
                    FUN_004ecf20((void *)&s->info_blank, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                    FUN_004ecf20((void *)&s->categories[3].special, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                }
                break;
            case 4:
                if (item->unlocked == 1) {
                    if (s->bought_timer > 0.0f) {
                        if (slot == 3) {
                            rotation += (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                        } else {
                            rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                        }
                    } else {
                        rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                    }
                    rotation += (u16)(items[ids[slot]].item_id * 0x1249) + (g_unk0091a698 << 16) / 360;
                }
                if (item->unlocked != 1) {
                    rotation = 0;
                }
                FUN_004ece70(&items[ids[slot]], &positions[slot], scale, ypush, 0, rotation + s->shelf_angle, 0);
                break;
            case 5: {
                i32 id = item->item_id;
                nuhspecial_s *blank;
                nuhspecial_s *film;
                if (s->cutscene_player != 0 && FUN_005ff220(id) != 0) {
                    i32 level = s->cutscene_player->clips[id].level_id;
                    i32 area = LDataList[level].area_index;
                    i32 episode = LDataList[level].dfs_mode;
                    if (episode != -1) {
                        if (episode & 1) {
                            blank = &s->code_blank;
                        } else {
                            blank = &s->tool_blank;
                        }
                    } else if (area != -1 && g_unk009c3ce0 != 0 && area == g_unk009c3ce0->b80) {
                        blank = &s->code_blank;
                    } else if (area != -1 && g_unk009c3cd8 != 0 && area == g_unk009c3cd8->b80) {
                        blank = &s->tool_blank;
                    } else {
                        blank = &s->tool_blank;
                    }
                    film = &s->film;
                    rotation = (u16)(id * 0x1555 - (u16)(i32)((f64)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25f) * -65536.0));
                } else {
                    blank = &s->fmv_blank;
                    film = &s->film_locked;
                }
                if (item->unlocked != 1) {
                    rotation = 0;
                }
                rotation += s->shelf_angle;
                FUN_004ecf20(blank, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                FUN_004ecf20(film, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                break;
            }
            case 6:
                if (items[ids[slot]].unlocked == 1) {
                    if (s->bought_timer > 0.0f) {
                        if (slot == 3) {
                            rotation += (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                        } else {
                            rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                        }
                    } else {
                        rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
                    }
                    if (item->unlocked != 1) {
                        rotation = 0;
                    }
                    rotation += s->shelf_angle;
                    FUN_004ecf20((void *)&s->tool_blank, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                    Shop_DrawItem((char *)&items[ids[slot]], (f32 *)&positions[slot], scale, 1.0f, 1, ypush, 0, rotation, 0);
                } else {
                    if (item->unlocked != 1) {
                        rotation = 0;
                    }
                    rotation += s->shelf_angle;
                    FUN_004ecf20((void *)&s->tool_blank, (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                    i32 id = items[ids[slot]].item_id;
                    i8 area;
                    i32 owned;
                    owned = CheatUnlocked(id) != 0 || (area = ((ShopCheatSystem *)CheatSystem)->cheats[id].area) == -1 ||
                            (((ShopSave *)&Game)->areas[area].flags7 & 1) != 0;
                    if (owned) {
                        Shop_DrawItem((char *)&items[ids[slot]], (f32 *)&positions[slot], scale, 1.0f, 1, ypush, 0, rotation, 0);
                    } else if (NuSpecialExistsFn(&s->cheat_blanks[ids[slot]]) != 0) {
                        FUN_004ecf20((void *)&s->cheat_blanks[ids[slot]], (f32 *)&positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
                    }
                }
                break;
        }
    }
}

static void FUN_004f3820(void) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s != 0 && s->cutscenes_spline != 0) {
        nuvec_s pos = *s->cutscenes_spline->pts;
        i32 n = g_unk009c49ac;
        pos.z = (f32)(pos.z - (f64)4.4838f);
        pos.y = (f32)(pos.y - (f64)0.1f);
        n++;
        FUN_004ecf20(&s->cutscene_base, (f32 *)&pos, 1.375f, 0.0f, 0, 0x8000, 0, 0.201f);
        if (n < 10) {
            if (n == 1) {
                pos.x = (f32)(pos.x + (f64)0.04f);
                FUN_004ecf20(&s->cutscene_digits[n], (f32 *)&pos, 1.375f, 0.0f, 0, 0x8000, 0, 0.0f);
            } else {
                FUN_004ecf20(&s->cutscene_digits[n], (f32 *)&pos, 1.375f, 0.0f, 0, 0x8000, 0, 0.0f);
            }
        } else {
            pos.x = (f32)(pos.x - (f64)0.23f);
            FUN_004ecf20(&s->cutscene_digits[n % 10], (f32 *)&pos, 1.375f, 0.0f, 0, 0x8000, 0, 0.0f);
            pos.x = (f32)(pos.x + (f64)0.5f);
            FUN_004ecf20(&s->cutscene_digits[n / 10], (f32 *)&pos, 1.375f, 0.0f, 0, 0x8000, 0, 0.0f);
        }
    }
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

extern i32 SHOPACTIVE;

// from lb1 legogame/shop_unk.cpp
static void FUN_004f3c10(void) {
    SHOP_s *p = (SHOP_s *)WORLD->shop;
    if (p != 0 && p->characters_spline != 0) {
        i32 cur = (p->character_count + g_unk009c49a8 - 3) % p->character_count;
        for (i32 i = 0; i < 7; i++, cur = (cur + 1) % p->character_count) {
            nuvec_s *c = &p->characters_spline->pts[i];
            nuvec_s pos = *c;
            i32 mode;
            if (SHOPACTIVE != 0 && p->move_time > 0.0f && ((mode = p->move_direction) == 1 || mode == 2)) {
                i32 t = (i32)(p->move_time / p->move_duration * -32768.0);
                f32 k = (f32)(1.0 - (1.0 - ((f64)NuSinApprox(0x4000 - t) + 1.0) * 0.5));
                if (mode == 1) {
                    if (i == 0) {
                        continue;
                    }
                    nuvec_s *o = &p->characters_spline->pts[i - 1];
                    pos.x = (p->characters_spline->pts[i - 1].x - c->x) * k + c->x;
                    pos.y = (o->y - c->y) * k + c->y;
                    pos.z = (o->z - c->z) * k + c->z;
                } else {
                    if (i == 6) {
                        continue;
                    }
                    nuvec_s *o = &p->characters_spline->pts[i + 1];
                    pos.x = (p->characters_spline->pts[i + 1].x - c->x) * k + c->x;
                    pos.y = (o->y - c->y) * k + c->y;
                    pos.z = (o->z - c->z) * k + c->z;
                }
            } else if (i == 0 || i == 6) {
                continue;
            }
            FUN_004ecbe0((char *)&p->characters[cur], (f32 *)&pos, 0.4f, 0.0f, 0, p->characters_angle, 0);
        }
    }
}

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

extern i32 g_unk0091a584;
extern f32 g_unk0091a574;
extern f32 g_unk0091a578;
extern f32 g_unk0091a580;
extern Unk4ecaa0Fn g_unk009c4940;
extern "C" i32 menu_flash;
extern f32 g_unk0091a57c;

static char g_unk0091a54c[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
static f32 g_unk0091a69c = 0.125f;
extern u8 *Game_CharacterSave;

static i32 FUN_004f3fa0(i32 x) {
    ShopStickIn in;
    char code[7];
    i32 i;
    i32 down = 0;
    i32 up = 0;
    i32 right = 0;
    i32 left = 0;
    i32 confirm = 0;
    i32 cancel = 0;
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return 1;
    }
    ShopStickEdges_Get((ShopStickEdges *)&in);
    if (s->move_time >= 0.0f) {
        s->move_time -= FRAMETIME;
    }
    if (s->bought_timer > 0.0f) {
        s->bought_timer -= FRAMETIME;
    }
    if (g_unk009c49f0 >= 0.0f) {
        g_unk009c49f0 -= FRAMETIME;
    }
    g_unk009c49ec = 0;
    i32 ease = s->fade_direction;
    if (ease != 0) {
        f32 factor = 1.0f - s->move_time / s->move_duration;
        factor = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) + 1.0f) * 0.5f;
        if (ease == 1) {
            factor = MAX(0.0f, MIN(factor, 1.0f));
            g_unk009c48e8 = 0.0f + factor;
        } else if (ease == -1) {
            factor = MAX(0.0f, MIN(factor, 1.0f));
            g_unk009c48e8 = (f32)(1.0f + (factor * -1.0));
        }
    }
    if (s->move_time <= 0.0f) {
        g_unk009c4998 = 0;
        s->fade_direction = 0;
        if (in.h0) {
            left = 1;
        } else if (in.h1) {
            right = 1;
        } else if (in.h3) {
            if (g_unk009c49f0 <= 0.0f || in.p3) {
                down = 1;
            }
        } else if (in.h2) {
            if (g_unk009c49f0 <= 0.0f || in.p2) {
                up = 1;
            }
        }
        if (in.a) {
            confirm = 1;
        } else if (in.b) {
            cancel = 1;
        }
        if (down) {
            g_unk009c4910--;
            g_unk009c49f0 = g_unk0091a69c;
            if (g_unk009c4910 < 0) {
                g_unk009c4910 = 35;
            }
            g_unk009c4998 = 0;
            ((char *)&g_unk0091a584)[g_unk009c49a0] = g_unk0091a54c[g_unk009c4910];
            GameAudio_PlaySfx(0x38, 0, 0, 0);
        } else if (up) {
            g_unk009c4910++;
            g_unk009c49f0 = g_unk0091a69c;
            if (g_unk009c4910 >= 36) {
                g_unk009c4910 = 0;
            }
            g_unk009c4998 = 0;
            ((char *)&g_unk0091a584)[g_unk009c49a0] = g_unk0091a54c[g_unk009c4910];
            GameAudio_PlaySfx(0x38, 0, 0, 0);
        } else if (left) {
            g_unk009c4994 = g_unk009c49a0;
            g_unk009c49a0--;
            if (g_unk009c49a0 < 0) {
                g_unk009c49a0 = 0;
            }
            char c = ((char *)&g_unk0091a584)[g_unk009c49a0];
            g_unk009c4998 = 0;
            if (c == 0) {
                g_unk009c4910 = 0;
            } else {
                for (i = 0; i < 36; i++) {
                    if (c == g_unk0091a54c[i]) {
                        g_unk009c4910 = i;
                        break;
                    }
                }
            }
            if (g_unk009c4994 != g_unk009c49a0) {
                s->move_direction = 1;
                s->move_duration = 0.125f;
                s->move_time = 0.125f;
                GameAudio_PlaySfx(0x38, 0, 0, 0);
            }
        } else if (right) {
            g_unk009c4994 = g_unk009c49a0;
            g_unk009c49a0++;
            if (g_unk009c49a0 >= 6) {
                g_unk009c49a0 = 5;
            }
            char c = ((char *)&g_unk0091a584)[g_unk009c49a0];
            g_unk009c4998 = 0;
            if (c == 0) {
                g_unk009c4910 = 0;
            } else {
                for (i = 0; i < 36; i++) {
                    if (c == g_unk0091a54c[i]) {
                        g_unk009c4910 = i;
                        break;
                    }
                }
            }
            if (g_unk009c4994 != g_unk009c49a0) {
                s->move_direction = 2;
                s->move_duration = 0.125f;
                s->move_time = 0.125f;
                GameAudio_PlaySfx(0x38, 0, 0, 0);
            }
        }
        if (cancel) {
            s->move_duration = 0.125f;
            s->move_time = 0.125f;
            g_unk009c4998 = 0;
            g_unk009c4910 = 0;
            s->fade_direction = -1;
            s->move_direction = 0;
            s->leaving = 1;
            GameAudio_PlaySfx(0x3a, 0, 0, 0);
        } else if (confirm) {
            u32 crc;
            i32 accepted;
            ((char *)&g_unk0091a584)[g_unk009c49a0] = g_unk0091a54c[g_unk009c4910];
            memcpy(code, &g_unk0091a584, 6);
            code[6] = 0;
            crc = CRC_ProcessStringIgnoreCase(code);
            for (i = 0; i < 181; i++) {
                if (s->codes[i] && crc == s->codes[i]) {
                    g_unk009c4998 = 1;
                    break;
                }
            }
            if (i >= 181) {
                PlaySfx("Shop_NotEnufMuny", 0);
                s->unlocked_name = 0;
                accepted = 0;
            } else {
                if (i < s->characters_end) {
                    if (Game_CharacterSave != 0 && (Game_CharacterSave[s->characters[i].item_id] & 2) == 0) {
                        Game_CharacterSave[s->characters[i].item_id] |= 2;
                        AddToCompletionPoints(g_unk00aab2a4);
                        PlaySfx("Shop_BuyCheat", 0);
                        GameCam_HitJudder();
                        NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
                    } else {
                        PlaySfx("Shop_NotEnufMuny", 0);
                    }
                    i32 id = s->characters[i].item_id;
                    s->unlocked_name = TTab[((ShopCharacterData *)CDataList)[id].name_id];
                } else if (i < s->cheats_end) {
                    i32 id = s->cheats[i - s->characters_end].item_id;
                    if (CheatUnlocked(id) == 0) {
                        UnlockCheat(id);
                        s->cheats[i - s->characters_end].unlocked = 1;
                        AddToCompletionPoints(g_unk00aab2cc);
                        if (((ShopCheatSystem *)CheatSystem)->cheats[id].area != -1 &&
                            (((ShopSave *)&Game)->areas[((ShopCheatSystem *)CheatSystem)->cheats[id].area].flags7 & 1) == 0) {
                            ((ShopSave *)&Game)->areas[((ShopCheatSystem *)CheatSystem)->cheats[id].area].flags7 |= 1;
                            AddToCompletionPoints(g_unk00aab2c4);
                        }
                        ((ShopSave *)&Game)->shop_cheats[(i - s->characters_end) / 32] |= (u32)((u64)1 << ((i - s->characters_end) % 32));
                        PlaySfx("Shop_BuyCheat", 0);
                        GameCam_HitJudder();
                        NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
                    } else {
                        PlaySfx("Shop_NotEnufMuny", 0);
                    }
                    i16 *text = ((ShopCheatSystem *)CheatSystem)->cheats[id].data->text;
                    if (text) {
                        s->unlocked_name = TTab[*text];
                    } else {
                        s->unlocked_name = TTab[tUNKNOWN];
                    }
                }
                accepted = 1;
            }
            if (accepted) {
                s->bought_timer = g_unk0091a4e8;
                s->unlocked_timer = 3.1499999f;
            }
        }
    }
    if (s->leaving != 0 && s->move_time < 0.0f) {
        s->move_duration = 0.125f;
        s->move_time = 0.125f;
        s->leaving = 0;
        s->fade_direction = -1;
        s->move_direction = 0;
        g_unk009c48ec = 0.0f;
        g_unk009c4994 = -1;
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        return 1;
    }
    return 2;
}

// from lb1 legogame/shop_unk.cpp
static void FUN_004f4960(void) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s != 0 && s->codes_spline != 0) {
        i32 i;
        i32 idx[6];
        for (i = 0; i < 6; i++) {
            f32 f;
            nuvec_s pos;
            if (((char *)&g_unk0091a584)[i] <= 'Z' && ((char *)&g_unk0091a584)[i] >= 'A') {
                idx[i] = ((char *)&g_unk0091a584)[i] - 'A';
            } else if (((char *)&g_unk0091a584)[i] <= '9' && ((char *)&g_unk0091a584)[i] >= '0') {
                idx[i] = ((char *)&g_unk0091a584)[i] - 0x16;
            } else {
                idx[i] = 0;
            }
            f = g_unk0091a574 + s->letter_lift[i] * (g_unk0091a578 - g_unk0091a574);
            pos = s->codes_spline->pts[i];
            f32 p = s->letter_lift[i];
            pos.y = p * g_unk0091a580 + pos.y;
            FUN_004ecf20(&s->code_blank, (f32 *)&pos, f, 0.0f, 0, s->codes_angle, 0, 0.0f);
            FUN_004ecf20(&s->code_symbols[idx[i]], (f32 *)&pos, f, 0.0f, 0, s->codes_angle, 0, 0.0f);
            if (SHOPACTIVE != 0 && i == g_unk009c49a0 && g_unk009c4940 == (Unk4ecaa0Fn)FUN_004f3fa0 && s->leaving == 0) {
                nuvec_s pos2 = pos;
                f32 t = s->move_duration == 0.0f ? 1.0f : 1.0f - s->move_time / s->move_duration;
                t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
                if (t > 0.0f) {
                    pos.y = (f32)(pos.y + (f64)0.1f + (menu_flash != 0 ? 0.005f : 0.0f));
                    FUN_004ecf20(&s->up_arrow, (f32 *)&pos, g_unk0091a57c, 0.0f, 0, s->codes_angle, 0, 0.0f);
                    pos.y = (f32)(pos2.y - (f64)0.12f - (menu_flash != 0 ? 0.005f : 0.0f));
                    FUN_004ecf20(&s->up_arrow, (f32 *)&pos, g_unk0091a57c, 0.0f, 0, (u16)(s->codes_angle + 0x8000), 0x8000, 0.0f);
                }
            }
        }
    }
}

static i32 FUN_004f4cd0(i32 x) {
    i32 entry = g_unk009c4970;
    i32 picked = g_unk009c4970;
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    i32 selection = -1;
    i32 cancel = 0;
    if (s == 0) {
        return 0;
    }
    ShopStickIn in;
    ShopStickEdges_Get((ShopStickEdges *)&in);
    if (s->move_time >= 0.0f) {
        s->move_time -= FRAMETIME;
        g_unk009c48ec = 0.0f;
    }
    if (s->leaving != 0) {
        g_unk009c48ec = 0.0f;
    }
    g_unk009c49f8 = 0;
    Hint_CancelCurrent();
    s->hint_delay = 0.2f;
    if (s->move_time < 0.0f) {
        if (in.p0 && g_unk009c4970 > 0) {
            picked = g_unk009c4970 - 1;
        } else if (in.p1 && g_unk009c4970 < 6) {
            picked = g_unk009c4970 + 1;
        } else if (in.a) {
            selection = g_unk009c4970;
        } else if (in.b) {
            cancel = 1;
        }
    }
    if (picked != entry) {
        g_unk009c49f4 = 0;
        g_unk009c4994 = g_unk009c4970;
        g_unk009c4970 = picked;
        if (picked < 0) {
            g_unk009c4970 = 0;
        } else if (picked > 6) {
            g_unk009c4970 = 6;
        }
        s->move_duration = 0.125f;
        s->move_time = 0.125f;
        s->move_direction = 0;
        GameAudio_PlaySfx(0x38, 0, 0, 0);
        g_unk009c48ec = 0.0f;
        GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
    }
    if (selection != -1) {
        if (selection != g_unk009c4970) {
            g_unk009c4970 = selection;
            GameAudio_PlaySfx(0x38, 0, 0, 0);
            g_unk009c48ec = 0.0f;
        }
        s->move_duration = 0.125f;
        s->move_time = 0.125f;
        s->move_direction = 0;
        g_unk009c4994 = g_unk009c4970;
        g_unk009c4970 = -1;
        g_unk009c49f4 = 1;
        GameAudio_PlaySfx(0x39, 0, 0, 0);
        GameCam_Blend(GameCam, 0.6f, 0.0f, 1);
        g_unk009c48ec = 0.0f;
    }
    if (cancel != 0) {
        s->move_duration = 0.125f;
        s->leaving = 1;
        s->move_time = 0.125f;
        s->move_direction = 0;
        g_unk009c4994 = g_unk009c4970;
        g_unk009c4970 = -1;
        GameAudio_PlaySfx(0x3a, 0, 0, 0);
    }
    if (s->move_time >= 0.0f) {
        i32 last = g_unk009c4994;
        if ((last != g_unk009c4970 || g_unk009c4934 != 0) && g_unk009c49f4 == 0) {
            f32 forward = s->move_time / s->move_duration;
            f32 t = 1.0f - forward;
            f32 factor = 1.0f - (NuSinApprox(0x4000 - (i32)(t * -32768.0)) + 1.0f) * 0.5;
            forward = 1.0f - (NuSinApprox(0x4000 - (i32)(forward * -32768.0)) + 1.0f) * 0.5;
            if (last != -1 && last <= 7) {
                factor = MAX(0.0f, MIN(factor, 1.0f));
                s->category_scale[last] =
                    (s->category_normal_scale[last] - s->category_selected_scale[last]) * factor + s->category_selected_scale[last];
                forward = MAX(0.0f, MIN(forward, 1.0f));
                s->category_push[last] =
                    (s->category_selected_push[last] - s->category_normal_push[last]) * forward + s->category_normal_push[last];
            }
            if (g_unk009c4970 != -1 && last != -1) {
                factor = MAX(0.0f, MIN(factor, 1.0f));
                s->category_scale[g_unk009c4970] =
                    (s->category_selected_scale[g_unk009c4970] - s->category_normal_scale[g_unk009c4970]) * factor +
                    s->category_normal_scale[g_unk009c4970];
                forward = MAX(0.0f, MIN(forward, 1.0f));
                s->category_push[g_unk009c4970] =
                    (s->category_normal_push[g_unk009c4970] - s->category_selected_push[g_unk009c4970]) * forward +
                    s->category_selected_push[g_unk009c4970];
            }
        }
    } else {
        g_unk009c4934 = 0;
    }
    if (g_unk009c49f4 != 0 && s->move_time <= 0.0f) {
        g_unk009c48e8 = 0.0f;
        g_unk009c4970 = g_unk009c4994;
        g_unk009c49f4 = 0;
        if (s->categories[g_unk009c4970].type == 3) {
            g_unk009c4978[++g_unk009c4958] = g_unk009c4940;
            s->move_duration = 0.125f;
            s->move_time = 0.125f;
            s->fade_direction = 1;
            s->move_direction = 0;
            s->unlocked_name = 0;
            g_unk009c4994 = -1;
            g_unk009c4940 = FUN_004f3fa0;
            g_unk009c4920[++g_unk009c496c] = ShopDrawPanelFn;
            ShopDrawPanelFn = Unk004ecaa0;
            g_unk009c4918 = (i32)FUN_004f4960;
        } else {
            s->move_duration = 0.125f;
            s->fade_direction = 1;
            s->move_time = 0.125f;
            s->move_direction = 0;
            g_unk009c4978[++g_unk009c4958] = g_unk009c4940;
            g_unk009c4940 = FUN_004f1b60;
            g_unk009c4920[++g_unk009c496c] = ShopDrawPanelFn;
            ShopDrawPanelFn = DrawSubItemMenu2D;
            g_unk009c4918 = (i32)FUN_004f3e90;
        }
    }
    if (s->leaving != 0 && s->move_time < 0.0f) {
        g_unk009c4940 = 0;
        return 0;
    }
    return 2;
}

i32 FUN_004f5500(i32 a) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return 0;
    }
    s->mode = a;
    if (a == -1) {
        return 0;
    }
    g_unk009c4970 = a;
    g_unk009c4994 = a;
    g_unk009c4990 = 0.25f;
    g_unk009c48e8 = 0.0f;
    s->move_time = 0.0f;
    s->fade_direction = 0;
    g_unk009c4978[++g_unk009c4958] = 0;
    g_unk009c4920[++g_unk009c496c] = 0;
    g_unk009c48e0 = 0;
    if (s->categories[g_unk009c4970].type == 3) {
        if (s->codes_spline == 0) {
            return 0;
        }
        s->unlocked_name = 0;
        g_unk009c4994 = -1;
        g_unk009c4940 = FUN_004f3fa0;
        g_unk009c4918 = (i32)FUN_004f4960;
        ShopDrawPanelFn = Unk004ecaa0;
        return 1;
    }
    g_unk009c4940 = FUN_004f1b60;
    g_unk009c4918 = (i32)FUN_004f3e90;
    ShopDrawPanelFn = DrawSubItemMenu2D;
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
                ShopDrawPanelFn = g_unk009c4920[g_unk009c496c];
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

i32 FUN_004f56f0(i32 x) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return 1;
    }
    FUN_004ebfe0(s);
    g_unk009c48f0 = 0.0f;
    g_unk009c48f4 = 0.4f;
    g_unk009c48f8 = 0.8f;
    g_unk009c4900 = 0.8f;
    g_unk009c4904 = 0.4f;
    g_unk009c4908 = 0.0f;
    if (g_unk009c48ec < 1.0f) {
        g_unk009c48ec += FRAMETIME * 2.0f;
        if (g_unk009c48ec > 1.0f) {
            g_unk009c48ec = 1.0f;
        }
    }
    g_unk009c4930 = SeekLinearF(g_unk009c4930, 1.0f, (f32)(FRAMETIME * 3.0));
    s->normal_push = g_unk0091a544;
    s->selected_push = g_unk0091a548;
    if (g_unk009c4940 == 0) {
        if (g_unk00ace83c != 0) {
            g_unk00ace83c = 0;
            g_unk009c4940 = (Unk4ecaa0Fn)g_unk009c493c;
            for (i32 i = 0; i < 3; i++) {
                g_unk009c4920[i] = (void (*)())g_unk009c495c[i];
                g_unk009c4978[i] = (Unk4ecaa0Fn)g_unk009c4944[i];
            }
            ShopDrawPanelFn = (void (*)())g_unk009c4988;
            g_unk009c4918 = g_unk009c4914;
            g_unk009c4958 = g_unk009c492c;
            g_unk009c496c = g_unk009c4954;
            g_unk009c4970 = g_unk009c4938;
            s->category_scale[5] = s->f1280;
            s->category_push[5] = s->f1284;
        } else {
            s->move_duration = 0.125f;
            s->leaving = 0;
            s->move_time = 0.125f;
            s->move_direction = 0;
            g_unk009c4940 = FUN_004f4cd0;
            g_unk009c4934 = 1;
            g_unk009c4970 = 0;
            g_unk009c4994 = 0;
            ShopDrawPanelFn = FUN_004eeb90;
            g_unk009c4958 = 0;
            g_unk009c496c = 0;
            g_unk009c4978[0] = 0;
            g_unk009c4920[0] = 0;
        }
    }
    return FUN_004f5640(x, (char *)s) != 0;
}

struct InteractiveDisplayManager {
    static void *IsDisplayOfClassRegistered(char const *name);
};

extern i32 SHOPACTIVE;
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
        FUN_004ed110((SHOP_s *)p, g_unk009c4970);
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

// Whether the chosen item can be bought
static i32 FUN_004f5ab0(SHOP_s *s) {
    shopitem_s *item;
    u32 id;
    i32 index;
    switch (g_unk009c4970) {
        case 1:
            index = s->character_ring[3];
            item = &s->characters[index];
            if (FUN_004ee4e0(s->characters, index) && FUN_004ebb00(item->item_id) && item->unlocked != 1) {
                return 1;
            }
            break;
        case 0:
            index = s->hint_ring[3];
            item = &s->hints[index];
            if (FUN_004ee4e0(s->hints, index) && item->unlocked != 1) {
                return 1;
            }
            break;
        case 2:
            index = s->cheat_ring[3];
            item = &s->cheats[index];
            if (FUN_004ee4e0(s->cheats, index)) {
                char area = ((ShopCheatSystem *)CheatSystem)->cheats[item->item_id].area;
                if (area == -1 || (((ShopSave *)&Game)->areas[area].flags7 & 1)) {
                    if (CheatUnlocked(item->item_id) || item->unlocked == 1) {
                        return 0;
                    }
                    return 1;
                }
            }
            break;
        case 4:
            index = s->gold_brick_ring[3];
            if (FUN_004ee4e0(s->gold_bricks, index) && !(((ShopSave *)&Game)->play_time < (f32)(index * 3600))) {
                return 1;
            }
            break;
        case 5:
            index = s->cutscene_ring[3];
            if (FUN_005ff220(index)) {
                return 1;
            }
            break;
        case 6:
            index = s->suit_ring[3];
            item = &s->suits[index];
            if (FUN_004ee4e0(s->suits, index)) {
                char area = ((ShopCheatSystem *)CheatSystem)->cheats[item->item_id].area;
                if (area == -1 || (((ShopSave *)&Game)->areas[area].flags7 & 1)) {
                    if (CheatUnlocked(item->item_id) || item->unlocked == 1) {
                        return 0;
                    }
                    return 1;
                }
            }
            break;
    }
    return 0;
}

extern "C" i16 g_unk009c5228;
extern i16 g_unk009c526c;
extern i16 g_unk009c52a4;
extern i16 g_unk009c52a8;
extern i16 tBACK;
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0, i32 back0, i32 alternate0, i32 selecting0, i32 active1,
                           i32 select1, f32 alpha1, i32 other1, i32 back1, i32 alternate1, i32 selecting1);
extern i16 g_unk009c58ac;

void FUN_004f5d10(void) {
    i32 select = -1;
    i32 back = -1;
    f32 alpha = 1.0f;
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return;
    }
    if (g_unk009c4940 == FUN_004f4cd0) {
        back = g_unk009c5228;
        select = g_unk009c526c;
    } else if (g_unk009c4940 == FUN_004f1b60) {
        if (g_unk009c4970 == 5) {
            select = g_unk009c52a4;
        } else {
            select = g_unk009c52a8;
        }
        if (!FUN_004f5ab0(s)) {
            alpha = 0.25f;
        }
        back = tBACK;
    } else if (g_unk009c4940 == FUN_004f3fa0) {
        back = tBACK;
        select = g_unk009c526c;
    }
    if (select != -1 || back != -1) {
        DrawPlayerIconPrompts(MissionPacket[0], select, alpha, -1, back, -1, g_unk009c58ac, MissionPacket[1], select, alpha, -1, back, -1,
                              g_unk009c58ac);
    }
}

// The camera of the shop and what it looks at
i32 FUN_004f5e10(nuvec_s *pos, nuvec_s *target) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s == 0) {
        return 0;
    }
    i32 mode = s->mode;
    if (mode != -1) {
        nugspline_s *cam = 0;
        if (mode == 1) {
            cam = s->characters_cam;
        } else if (mode == 5) {
            cam = s->cutscenes_cam;
        } else if (mode == 2) {
            cam = s->cheats_cam;
            nugspline_s *points = s->cheats_points;
            if (points != 0 && g_unk009c49a4 < points->length) {
                if (target != 0) {
                    *target = points->pts[g_unk009c49a4];
                }
                if (pos != 0) {
                    *pos = *cam->pts;
                }
                return 1;
            }
        } else if (mode == 3) {
            cam = s->codes_cam;
        }
        if (cam == 0) {
            return 0;
        }
        if (pos != 0) {
            *pos = cam->pts[0];
        }
        if (target != 0) {
            *target = cam->pts[1];
        }
        return 1;
    }
    if (s->cam_from != 0 && s->cam_to != 0) {
        if (pos != 0) {
            *pos = *s->cam_from;
            pos->x += NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 9.321f) / 9.321f * 65536.0)) * 0.1f;
            pos->y += NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 5.792f) / 5.792f * 65536.0)) * 0.05f;
            pos->z += NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 7.183f) / 7.183f * 65536.0)) * 0.05f;
        }
        if (target != 0) {
            if (g_unk009c4940 == FUN_004f4cd0 && s->shelf_top != 0 && g_unk009c4970 != -1) {
                *target = s->shelf_top->pts[g_unk009c4970];
            } else {
                *target = *s->cam_to;
            }
        }
        return 1;
    }
    return 0;
}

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

void FUN_004f6310(void) {
    for (i32 i = 0; i < g_unk009c4968; i++) {
        ShopHint *hint = (ShopHint *)Hint_FindHint(g_unk0091a494[i]);
        if (hint != 0 && hint->price > 0) {
            hint->flags |= 2;
        }
        SHOP_s *s = (SHOP_s *)WORLD->shop;
        if (s != 0) {
            s->hints[i].unlocked = 1;
        }
    }
    ((ShopSave *)&Game)->shop_hints[0] = -1;
    ((ShopSave *)&Game)->shop_hints[1] = -1;
    ((ShopSave *)&Game)->shop_hints[2] = -1;
}

void FUN_004f63a0(i32 i) {
    SHOP_s *s = (SHOP_s *)WORLD->shop;
    if (s != 0) {
        s->gold_bricks[i].unlocked = 1;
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

    union {
        struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4];
        struct GIZMOBLOWUP_s *blowups_b0[4];
    };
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
