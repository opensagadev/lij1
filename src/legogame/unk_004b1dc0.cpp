// legogame/unk_004b1dc0.cpp: ported from lb1.
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/windowoptions_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Unk_004b1eb0_s {
    u8 unk_00[0x43c];
    i32 value; // 0x43c
    void Set(i32 v);
};

void Unk_004b1eb0_s::Set(i32 v) {
    value = v;
}

// from saga-pc nu2api/pc_options.cpp
void PC_WINDOW_OPTIONS::SetMusicVolume(i32 value) {
    musicvolume = value;
}

// from saga-pc nu2api/pc_options.cpp
void PC_WINDOW_OPTIONS::SetMasterVolume(i32 value) {
    mastervolume = value;
}

#include "lb1/nu2api/numath/nufloat.h"
extern f32 g_unk00a90c40;
extern u8 g_unk0091600a;
extern u8 g_unk0091600b;
extern u8 g_unk0091600c;
extern u8 g_unk0091600d;
extern u8 g_unk0091600e;
extern u8 g_unk0091600f;
extern u8 g_unk009c43ad;
extern u8 g_unk009c43ae;
extern "C" i32 MenuA;
extern u32 PauseMenus_Align;
extern "C" f32 PauseMenus_X;
extern "C" f32 MenuTextScale;
extern "C" f32 MENUDY;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

struct Unk004b1f10Obj {
    char pad0[0x98];
    f32 y; // 0x98
};

struct Unk_lb1x004b19e0_s {
    u8 unk_00[0x448];
    i32 value; // 0x448
    void Set(i32 v);
};

struct Unk_lb1x004b19f0_s {
    u8 unk_00[0x44c];
    u8 value; // 0x44c
    void Set(u8 v);
};

// Draws pulsing menu text (colour and alpha lerp between two palettes).
void PC_WINDOW_OPTIONS::SetMusicEnabled(u8 value) {
    musicenabled = value;
}

extern i32 g_pcStringsInit;

void PCInitStrings(void);

extern const char *g_pcStringTable[40];

// from lb1 legogame/unk_004b1dc0.cpp
static __declspec(noinline) const char *Unk_004b1ef0(i32 index) {
    if (g_pcStringsInit == 0) {
        PCInitStrings();
    }
    return g_pcStringTable[index];
}

const char *Unk_InlineUser_004b1ef0(i32 *indices) {
    const char *s = 0;
    for (i32 i = 0; i < 4; i++) {
        s = Unk_004b1ef0(indices[i]);
    }
    return s;
}

void FUN_004b1f10(char *text, Unk004b1f10Obj *obj, f32 y_offset, i32 big) {
    f32 t;
    i32 red;
    i32 green;
    i32 blue;
    i32 base;
    i32 alpha;
    f32 k;
    if (text != 0) {
        t = NuSinApprox((u16)(NuFmod(g_unk00a90c40, 0.5f) * 2.0 * 65536.0)) * 0.5 + 0.5;
        red = (i32)(t * (g_unk0091600d - g_unk0091600a) + g_unk0091600a);
        green = (i32)(t * (g_unk0091600e - g_unk0091600b) + g_unk0091600b);
        blue = (i32)(t * (g_unk009c43ae - g_unk009c43ad) + g_unk009c43ad);
        base = (i32)(t * (g_unk0091600f - g_unk0091600c) + g_unk0091600c);
        alpha = (i32)(base * (MenuA * 0.0078125));
        k = (big != 0) ? 2.0f : 1.0f;
        SmartTextEx(text, PauseMenus_X, MENUDY * (big != 0 ? 2.0f : 1.0f) + obj->y + MENUDY * y_offset, 1.0f, MenuTextScale, MenuTextScale,
                    MenuTextScale, PauseMenus_Align, red, green, blue, 1.7f, 1, 0, 0, alpha);
    }
}

// The original passes the colours as bytes (no zero extension).
typedef void (*Unk004b21f0TextFn)(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

struct OPTIONSSAVE_s {
    i32 field_0;
    u8 music_volume;  // 0x04
    u8 master_volume; // 0x05
    u8 music_enabled; // 0x06
};

struct PcCfgLoadView {
    char pad000[0x440];
    i32 sfx_volume;    // 0x440
    i32 music_volume;  // 0x444
    i32 master_volume; // 0x448
    u8 music_enabled;  // 0x44c

    void SetSfxVolume(i32 value) {
        sfx_volume = value;
    }

    void SetMusicVolume(i32 value) {
        music_volume = value;
    }

    void SetMasterVolume(i32 value) {
        master_volume = value;
    }

    void SetMusicEnabled(bool value) {
        music_enabled = value;
    }

    void FUN_0051ca30();
};

struct Unk004b2a10CutObj {
    char pad0[0x88];
    u8 flags; // 0x88
    char pad89[0x90 - 0x89];
    f32 speed; // 0x90
    char pad94[4];
    f32 rate; // 0x98
};

struct CUTINFO_s {
    char pad0[4];
    Unk004b2a10CutObj *object; // 0x4
    char pad8[0x54 - 8];
    f32 speed; // 0x54
    f32 time;  // 0x58
    char pad5c[4];
    f32 frames; // 0x60
};
struct OPTIONSSAVE_s;

struct Unklb1x004b2a10Trailer {
    char *name;
    i32 unk4;
};

struct Unklb1x004b2d90Opts {
    char pad0[0xc];
    u8 flag; // 0xc
};

struct Unklb1x004b3560Progress {
    u8 active;
    u8 pad01[0x14 - 0x1];
};

struct Unklb1x00ad11c0 {
    i32 unk00;
    i16 area; // 0x4
    char pad06[0x24 - 6];
    i16 area_24; // 0x24
    char pad26[0x66 - 0x26];
    i16 area_66; // 0x66
    char pad68[0xa4 - 0x68];
    i16 area_a4; // 0xa4
};

struct Unk00aca554Area {
    u8 pad0[0x78 - 0x0];
    i16 name; // 0x78
    u8 pad7a[0xac - 0x7a];
};

struct Unklb1x004b3560Player {
    char pad0[0x1f8];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    char pad200[0x112c - 0x200];
    GAMEPAD_s *pad; // 0x112c
};

typedef struct LANGUAGEDATA_s {
    i32 language;
    char *name;
} LANGUAGEDATA;

struct WorldView {
    char pad0[0x12c];
    char *p12c;
    char *p130;
};

#define WORLD_V ((WorldView *)WORLD)

struct Unklb1x004b3e80Player {
    char pad0[0x112c];
    GAMEPAD_s *pad; // 0x112c
    char pad1130[0x1410 - 0x1130];
    u32 flags_1410; // 0x1410
};
struct LEVELDATA_s;
struct LEVELDATA_s;

struct FadeSystem {
    i32 SetFade(FADETYPE const &type, u32 frames);
};

typedef void (*LoadLevelFnlb1x004b4480)(LEVELDATA_s *, i32, i32, i32);

struct Unk009cac90Area {
    char pad0[0x60];
    i16 level; // 0x60
    char pad62[0x84 - 0x62];
    u8 index; // 0x84
};
