// legogame/pcbatman.cpp: ported from saga-pc.
#include <new>

#include "lb1/gameapi/sfx_unk.h"
#include "lb1/legogame/game_types.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern const i32 g_unk0081e1b8 = 32;
extern const i32 g_unk0081e1bc = 139;
extern const i32 g_unk0081e1c0 = 4;
extern const i32 g_unk0081e1c4 = 6;
extern const i32 g_unk0081e1c8 = 20;
extern const i32 g_unk0081e1cc = 32;
char *g_unk00905464 = "Lego Starwars";
char g_unk00905468[] = "d";
i32 g_unk0090546c = 1;
i32 g_unk00905470 = 0x140000;
char *g_unk00905474 = "stuff\\pc_bits.gsc";
i32 g_unk00905478 = 1;
i32 CHARACTERBUFFERSIZE = 0x2800000;
char *g_unk0090555c[5] = {"GAME.DAT", "RAIDERS.DAT", "TEMPLE.DAT", "CRUSADE.DAT"};

extern "C" {
    i32 SUPERBUFFERSIZE = 0x09600000;
    VARIPTR original_permbuffer_base = {0};
}

struct PC_WINDOW_OPTIONS {          // size 0x480
    i32 file_version;               // 0x000
    char file_name[1024];           // 0x004
    u8 unknown_404[4];              // 0x404
    u8 unknown_408;                 // 0x408
    u8 unknown_409[3];              // 0x409
    i32 device_width;               // 0x40c
    i32 device_height;              // 0x410
    i32 client_width;               // 0x414
    i32 client_height;              // 0x418
    i32 window_x;                   // 0x41c
    i32 window_y;                   // 0x420
    i32 refresh_rate;               // 0x424
    u8 verticalsync;                // 0x428
    u8 unknown_429[3];              // 0x429
    i32 multisample;                // 0x42c
    i32 aspect_mode;                // 0x430
    i32 texturequality;             // 0x434
    u8 forcemultithreadedd3d;       // 0x438
    u8 ignorevendorpresets;         // 0x439
    u8 unknown_43a[2];              // 0x43a
    i32 sfxvolume;                  // 0x43c
    i32 musicvolume;                // 0x440
    i32 mastervolume;               // 0x444
    u8 musicenabled;                // 0x448
    u8 unknown_449[3];              // 0x449
    i32 mousesensitivity;           // 0x44c
    u8 inverty;                     // 0x450
    u8 vibration;                   // 0x451
    u8 unknown_452;                 // 0x452
    u8 bloomenabled;                // 0x453
    u8 unknown_454[2];              // 0x454
    u8 dofenabled;                  // 0x456
    u8 unknown_457;                 // 0x457
    i32 shadowmethod;               // 0x458
    i32 desiredshadowmethod;        // 0x45c
    u8 shadowsenabled;              // 0x460
    u8 unknown_461[3];              // 0x461
    i32 dynamiclightquality;        // 0x464
    i32 desireddynamiclightquality; // 0x468
    u8 unknown_46c[2];              // 0x46c
    u8 speedblurenabled;            // 0x46e
    u8 unknown_46f;                 // 0x46f
    u8 processcolourenabled;        // 0x470
    u8 unknown_471;                 // 0x471
    u8 edgeaaenabled;               // 0x472
    u8 unknown_473;                 // 0x473
    u8 allowvendorextensions;       // 0x474
    u8 usehires;                    // 0x475
    u8 usehirespending;             // 0x476
    u8 unknown_477[5];              // 0x477
    i32 forceshadermodel;           // 0x47c

    i32 GetSfxVolume();

    i32 GetMusicVolume();

    i32 GetMasterVolume();

    i32 GetAspectMode();

    u8 IsMusicEnabled();
};

i32 PC_WINDOW_OPTIONS::GetAspectMode() {
    return aspect_mode;
}

i32 PC_WINDOW_OPTIONS::GetSfxVolume() {
    return sfxvolume;
}

i32 PC_WINDOW_OPTIONS::GetMusicVolume() {
    return musicvolume;
}

i32 PC_WINDOW_OPTIONS::GetMasterVolume() {
    return mastervolume;
}

u8 PC_WINDOW_OPTIONS::IsMusicEnabled() {
    return musicenabled;
}

struct PC_DEVICE_BACKEND {
    u8 unk_00[0x62c];
    u32 aspect_mode; // 0x62c
    u32 GetAspectMode();
};

extern "C" PC_WINDOW_OPTIONS PcWindowOptions;

u32 PC_DEVICE_BACKEND::GetAspectMode() {
    u32 mode = PcWindowOptions.aspect_mode;
    if (mode == 3) {
        mode = aspect_mode;
    }
    return mode;
}

struct Unk004082d0 {
    Unk004082d0();
    i32 value;
};

Unk004082d0 *Unk_VectorUser_004082d0(i32 count) {
    return new Unk004082d0[count];
}

extern variptr_u permbuffer_base;
extern variptr_u permbuffer_end;
extern variptr_u superbuffer_end;
extern "C" void *NuAlloc(u32 size, const char *file, i32 line);

/* Allocates the permanent arena (InitOnce does the same inline). */
extern "C" void fun_004010c0(void) {
    permbuffer_base.void_ptr = NuAlloc(SUPERBUFFERSIZE, ".\\pcbatman.cpp", 0x6d);
    superbuffer_end.addr = permbuffer_base.addr + (u32)SUPERBUFFERSIZE;
    original_permbuffer_base = permbuffer_base;
}

void Unk_00408350(void) {
}

// from lb1 legogame/text_unk.cpp
void FUN_00408360(i32 sound) {
    switch (sound) {
        case 6:
            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
            break;
        case 0:
            GameAudio_PlaySfx(0x3a, NULL, 0, 0);
            break;
        case 1:
        case 2:
            GameAudio_PlaySfx(0x39, NULL, 0, 0);
            break;
        case 3:
        case 4:
        case 5:
            GameAudio_PlaySfx(0x38, NULL, 0, 0);
            break;
    }
}

struct OPTIONSSAVE_s {
    u8 pad0[0x3];
    u8 sfx_volume;    // 0x03
    u8 music_volume;  // 0x04
    u8 master_volume; // 0x05
    u8 music_enabled; // 0x06
    u8 pad7[0xb - 0x7];
    u8 widescreen; // 0x0b
    u8 brightness; // 0x0c
    u8 padd[0xf - 0xd];
};

struct GAMESAVE_s {
    u8 pad0[4];
    OPTIONSSAVE_s options; // 0x04
};

struct nucamera_s;
struct FRAME_PAD;
extern "C" GAMESAVE_s Game;
extern "C" PC_DEVICE_BACKEND PCDeviceBackend;
extern "C" nucamera_s *pNuCam;
extern "C" i32 NOSOUND;
extern "C" char __ImageBase;
extern FRAME_PAD *g_unk00a927b8[2];
extern char g_unk0098e738[260];
extern i32 g_unk0098e734;
extern i32 g_unk0098e83c;
extern i32 g_unk0098e844;
extern i32 g_unk0098e848;
extern i32 g_unk00a90cb8;
extern i32 g_unk00a90bfc;
extern i32 g_unk00a90c00;
extern i32 g_unk00a90c04;
extern i32 g_unk00a90c30;
extern char g_unk009c4158[];
extern char *g_unk00915e64;
extern char g_unk00915e68[];
void FUN_0042c960(void);
void Unk_006c7cc0(f32 x, f32 y, i32 unk);
void NuTimeBarInit(void);
i32 NuTimeBarCreateSet(i32 *colours);
i32 NuRegionGet(void);
nucamera_s *NuCameraCreate(void);
void InitPanel(i32 widescreen);
void saveloadInit(variptr_u *buffer, variptr_u end, i32 size, const char *product, const char *icon, const char *title, i32 flags);
extern "C" void NuFileSetAppDirectory(char *path);
extern "C" void SetPadDescriptor(i32 type, i16 *keys);
extern "C" void PcInputSetActionOrder(i8 *order);
extern "C" i32 NuInitHardware(variptr_u *buffer, variptr_u *end, ...);
extern "C" f32 GameSetSoundVolume(OPTIONSSAVE_s *options);
extern "C" f32 GameSetMusicVolume(OPTIONSSAVE_s *options);

// from lb1 batman/pcbatman.cpp
extern "C" void InitOnce(i32 argc, char **argv) {
    permbuffer_base.void_ptr = NuAlloc(SUPERBUFFERSIZE, ".\\pcbatman.cpp", 0x6d);
    superbuffer_end.addr = permbuffer_base.addr + (u32)SUPERBUFFERSIZE;
    original_permbuffer_base = permbuffer_base;
    FUN_0042c960();
    NuFileSetAppDirectory(g_unk0098e738);
    NuFileSetAppDirectory(g_unk0098e738);
    Unk_006c7cc0(1.0f, 0.5f, 0);
    Game_NuPad = g_unk00a927b8;
    i16 first[] = {0x1e, 0x20, 0x11, 0x1f, -1, -1, -1,   -1, -1, -1, 0x1d, 0x39, 0x25,
                   0x24, 0x16, 0x23, -1,   -1, -1, 0x1c, -1, -1, -1, -1,   -1};
    i16 third[] = {0xcb, 0xcd, 0xc8, 0xd0, -1, -1, -1,   -1, -1, -1, 0x9d, 0x52, 0x51,
                   0x50, 0x4c, 0x4f, -1,   -1, -1, 0x9c, -1, -1, -1, -1,   -1};
    i8 order[] = {0, 1, 2, 3, 12, 13, 14, 15, 16, 18, 23, 4, 5, 6, 7, 8, 10, 11, 9, -1};
    SetPadDescriptor(3, first);
    SetPadDescriptor(4, third);
    PcInputSetActionOrder(order);

    NuInitHardware(&permbuffer_base, &superbuffer_end, 4, g_unk0098e844, 0x18, g_unk0090555c, 4, 6, g_unk0090546c, 7, g_unk0098e848, 0x19,
                   "game.dat", 8, &__ImageBase, 0x12, g_unk00a90cb8 ? 8 : 0, 0x21, 0x200, g_unk00a90cb8 ? 0x100 : 0xe0, 0x1a, 0x602, 0x15,
                   1, 5, &g_unk0098e83c, NOSOUND ? 0x1c : 0xa, 0, 0x640, 0, 0, 0xb, 5, 0x1fff, 0xe, Game_NuPad, 0xf, Game_NuPad + 1, 0x2e,
                   "LEGO\xae Indiana Jones\x99", 0x2d, "LEGO\xae Indiana Jones\x99", 0x2f, "LucasArts\\IndianaJones_TOA", 0x30, "LucasArts",
                   0x31, "LEGOIndianaJones", 0x35, g_unk0098e734, 0x33, 0, 0x48, 1, 0x49, 1, 0x4b, 1, 0x4d, 1, 0x5a, 8, 0x54, 1, 0x5b, 0x65,
                   0);

    if (NuRegionGet() != 2) {
        g_unk00a90cb8 = 1;
    }
    Game.options.widescreen = PCDeviceBackend.GetAspectMode() != 0;
    NuTimeBarInit();
    pNuCam = NuCameraCreate();
    InitPanel(Game.options.widescreen);
    g_unk00a90c30 = NuTimeBarCreateSet(NULL);
    g_unk00a90bfc = NuTimeBarCreateSet(NULL);
    g_unk00a90c00 = NuTimeBarCreateSet(NULL);
    g_unk00a90c04 = NuTimeBarCreateSet(NULL);
    Game.options.sfx_volume = (u8)PcWindowOptions.GetSfxVolume();
    Game.options.music_volume = (u8)PcWindowOptions.GetMusicVolume();
    Game.options.master_volume = (u8)PcWindowOptions.GetMasterVolume();
    Game.options.music_enabled = PcWindowOptions.IsMusicEnabled() != 0;
    GameSetSoundVolume(&Game.options);
    GameSetMusicVolume(&Game.options);
    saveloadInit(&permbuffer_base, permbuffer_end, 0x7f80, g_unk009c4158, g_unk00915e64, g_unk00915e68, 4);
}
