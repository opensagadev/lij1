// legogame/unk_004b5c40.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/legogame/game_types.h"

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

// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 menu_flash;

// The original passes the colours as bytes (no zero extension).
typedef void (*Unk004b21f0TextFn)(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 menu_flash;

struct OPTIONSSAVE_s {
    i32 field_0;
    u8 sfx_volume;    // 0x4
    u8 music_volume;  // 0x5
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    i32 field_8;
    i32 field_c;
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
    char pad0[0x78];
    i16 name; // 0x78
    char pad7a[0xbc - 0x7a];
};

// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 menu_flash;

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

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center);
// GLOBAL: LEGOINDY 0x009c596c
extern i16 g_unk009c596c;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOINDY 0x004b5c40
void MenuDrawBonusComplete(MENU *menu) {
    i32 red;
    i32 green;
    if (MenuStopDraw != 0) {
        return;
    }
    red = 255;
    green = 191;
    if (menu_flash != 0) {
        red = 191;
        green = 143;
    }
    SmartText(TTab[g_unk009c596c], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0, 1.7f, 1);
}

struct Unk009cac90Area {
    char pad0[0x60];
    i16 level; // 0x60
    char pad62[0x84 - 0x62];
    u8 index; // 0x84
};
