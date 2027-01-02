// legogame/unk_005f21c0.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/leveldata_unk.h"
f32 g_unk00936460 = -0.745f;
f32 g_unk00936464 = 0.5f;
f32 g_unk00936468 = 1.0f;
f32 g_unk0093646c = 1.0f;

struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;

extern "C" i32 GetMenuID();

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

extern Unk60f560Entry *g_unk00acc98c;
extern "C" i8 *GameCam;
extern "C" char **TTab;
extern u16 *g_unk00a9028c;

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

extern f32 g_unk00acc918;
extern "C" char *TITLES_LDATA;
extern "C" char *CREDITS_LDATA;
extern f32 g_unk00ac16a0;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

void FUN_005f22a0(void) {
    GetMenuID();
    if (g_unk00acc918 > 0.0f) {
        if ((*(u8 *)(((Unk5f21c0Obj *)WORLD)->f12c + 0x64) & 0xe0) == 0 && ((Unk5f21c0Obj *)WORLD)->f12c != TITLES_LDATA &&
            ((Unk5f21c0Obj *)WORLD)->f12c != CREDITS_LDATA) {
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

extern char g_unk00acc990[64];
extern "C" i32 LEVELCOUNT;
extern "C" LEVELDATA *LDataList;

// from lb1 legogame/unk_0060d0d0.cpp
i32 FUN_005f23f0(void) {
    if (g_unk00acc990[0] == '\0') {
        return -1;
    }
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (NuStrICmp(LDataList[i].name, g_unk00acc990) == 0) {
            return i;
        }
    }
    for (i32 j = 0; j < LEVELCOUNT; j++) {
        if (NuStrIStr(LDataList[j].name, g_unk00acc990) != NULL) {
            return j;
        }
    }
    return -1;
}

// from lb1 legogame/unk_0060d0d0.cpp
void Unk_005f2490(char *unused) {
}
