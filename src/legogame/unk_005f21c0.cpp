// legogame/unk_005f21c0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"

static f32 NuSinApprox(i32 angle);
struct WORLDINFO_s;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

i32 GetMenuID();

struct Unk60f560Entry {
    i32 *key;
    u32 mask;
    u16 idx;
};

struct Unk5f21c0Obj {
    char pad0[0x12c];
    char *f12c;
    char *f130;
};

// GLOBAL: LEGOINDY 0x00acc98c
extern Unk60f560Entry *g_unk00acc98c;
// GLOBAL: LEGOINDY 0x00933024
extern i8 *GameCam;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x00a9028c
extern u16 *g_unk00a9028c;

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline char *Unk60f560Find(Unk5f21c0Obj *obj) {
    Unk60f560Entry *e = g_unk00acc98c;
    if (e) {
        if (GameCam[1] >= 0 && GameCam[1] < 32) {
            u32 bit = 1 << GameCam[1];
            for (; e->key; e++) {
                if (*(i32 *)&obj->f12c == *e->key && (e->mask & bit) && (i16)e->idx != -1 && (!g_unk00a9028c || e->idx != *g_unk00a9028c) &&
                    TTab[(i16)e->idx] != 0) {
                    return TTab[(i16)e->idx];
                }
            }
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005f21c0
char *FUN_005f21c0(Unk5f21c0Obj *obj) {
    char *r = Unk60f560Find(obj);
    if (r) {
        return r;
    }
    char *o = obj->f12c;
    u16 i = *(u16 *)(o + 0x60);
    if (i == 0xffff || (g_unk00a9028c && i == *g_unk00a9028c) || TTab[(i16)i] == 0) {
        if (obj->f130) {
            u16 j = *(u16 *)(obj->f130 + 0x78);
            if (j != 0xffff && (!g_unk00a9028c || j != *g_unk00a9028c) && TTab[(i16)j] != 0) {
                return TTab[(i16)j];
            }
        }
        return o + 0x40;
    }
    return TTab[(i16)i];
}

// GLOBAL: LEGOINDY 0x00acc918
extern f32 g_unk00acc918;
// GLOBAL: LEGOINDY 0x00acc92c
extern char *g_unk00acc92c;
// GLOBAL: LEGOINDY 0x00acc940
extern char *g_unk00acc940;
// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;
// GLOBAL: LEGOINDY 0x00936460
extern f32 g_unk00936460;
// GLOBAL: LEGOINDY 0x00936464
extern f32 g_unk00936464;
// GLOBAL: LEGOINDY 0x00936468
extern f32 g_unk00936468;
// GLOBAL: LEGOINDY 0x0093646c
extern f32 g_unk0093646c;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

// FUNCTION: LEGOINDY 0x005f22a0
void FUN_005f22a0(void) {
    GetMenuID();
    if (g_unk00acc918 > 0.0f) {
        if ((*(u8 *)(((Unk5f21c0Obj *)WORLD)->f12c + 0x64) & 0xe0) == 0 && ((Unk5f21c0Obj *)WORLD)->f12c != g_unk00acc92c &&
            ((Unk5f21c0Obj *)WORLD)->f12c != g_unk00acc940) {
            char *text = FUN_005f21c0((Unk5f21c0Obj *)WORLD);
            if (text != 0) {
                f32 s = NuSinApprox((i32)(g_unk00acc918 * 16384.0));
                if (g_unk00ac16a0 > 0.0f) {
                    s = (f32)((1.0 - (g_unk00ac16a0 - 0.0)) * s);
                }
                u8 alpha = (u8)(s * 64.0);
                SmartTextEx(text, 0.0f, g_unk00936460, 1.0f, g_unk00936464 * g_unk00936468, g_unk00936464, g_unk00936464, 0, 0xff, 0xff,
                            0xff, g_unk0093646c, 1, 0, 0, alpha);
            }
        }
    }
}
