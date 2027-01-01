// legogame/text_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include <stdio.h>
#include <string.h>
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/legogame/windowoptions_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/nu2api/nu3d/nucamera.h"
extern "C" char **TTab;

extern "C" char *TextButtonString(i32 button, char *a, char *b);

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

extern variptr_u permbuffer_base;
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern i32 g_unk0093547c;
extern variptr_u superbuffer_end;
extern VARIPTR g_unk00a9589c;
void InitGameBeforeConfig(void);
extern "C" void NuFileSetAppDirectory(char *path);
extern char g_unk009be490[260];
void Unk_006f11e0(void);
extern i32 g_unk00a97b88[2];
extern "C" void InitPadDescriptors(const u16 *first, const u16 *second, const u16 *third, const u16 *fourth, const i8 *order);
extern "C" i32 NuInitHardware(VARIPTR *buffer, VARIPTR *end, ...);
extern i32 g_unk009be59c;
extern char *g_unk0093555c[7];
extern i32 g_unk0093546c;
extern i32 g_unk009be5a0;
extern "C" char __ImageBase;
extern i32 g_unk00a96070;
extern i32 g_unk009be594;
extern i32 g_unk00a28b4c;
extern i32 g_unk009be48c;
int NuRegionGet(void);

// View of the PC_WINDOW_OPTIONS fields InitOnce reads.
struct Unk408900Settings {
    u8 pad0[0x430];
    i32 widescreen; // 0x430
    u8 pad434[0x440 - 0x434];
    i32 sfxvolume;     // 0x440
    i32 music_volume;  // 0x444
    i32 master_volume; // 0x448
    u8 music_enabled;  // 0x44c

    i32 GetSfxVolume() {
        return sfxvolume;
    }

    i32 GetMusicVolume() {
        return music_volume;
    }

    i32 GetMasterVolume() {
        return master_volume;
    }
};

extern "C" PC_WINDOW_OPTIONS PcWindowOptions;
extern CD3DCoreGrab g_d3dCoreGrab;

struct OPTIONSSAVE_s {
    union {
        i32 field_0;

        struct {
            u8 pad0_3[0x3];
            u8 sfx_volume;
        };
    };

    u8 music_volume;
    u8 master_volume;
    u8 music_enabled;
    u8 pad7[0xb - 0x7];
    u8 widescreen;
    u8 brightness;
    u8 padd[0xf - 0xd];
};

struct Unk408900Game {
    u8 pad0[4];
    OPTIONSSAVE_s options_save; // 0x04
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
void NuTimeBarInit(void);
extern nucamera_s *pNuCam;
struct nucamera_s *NuCameraCreate(void);
void InitPanel(i32 widescreen);
extern i32 g_unk00a95fe8;
i32 NuTimeBarCreateSet(i32 *colours);
extern i32 g_unk00a95fb4;
extern i32 g_unk00a95fb8;
extern i32 g_unk00a95fbc;
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product, const char *icon, const char *title, i32 flags);
extern variptr_u permbuffer_end;
extern char g_unk009cabdc[];
extern char *g_unk00940ef4;
extern char g_unk00940ef8[12];

extern "C" i32 Text_ExpandButtonString(char *input, char *output) {
    if (NuStrICmp(input, "[TAG]") == 0 || NuStrICmp(input, "[TRIANGLE]") == 0 || NuStrICmp(input, "[T]") == 0) {
        NuStrCpy(output, TextButtonString(0xc, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[ACTION]") == 0 || NuStrICmp(input, "[SQUARE]") == 0 || NuStrICmp(input, "[S]") == 0) {
        NuStrCpy(output, TextButtonString(0xf, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[SPECIAL]") == 0 || NuStrICmp(input, "[CIRCLE]") == 0 || NuStrICmp(input, "[O]") == 0) {
        NuStrCpy(output, TextButtonString(0xd, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[JUMP]") == 0 || NuStrICmp(input, "[CROSS]") == 0 || NuStrICmp(input, "[X]") == 0) {
        NuStrCpy(output, TextButtonString(0xe, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[TOGGLELEFT]") == 0) {
        NuStrCpy(output, TextButtonString(0x10, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[TOGGLERIGHT]") == 0) {
        NuStrCpy(output, TextButtonString(0x12, TTab[0x330], TTab[0x331]));
        return 1;
    }
    return 0;
}

void TextNoOp(void) {
}

extern "C" i32 GAMEPAD_JUMP;
extern "C" i32 GAMEPAD_ACTION;
extern "C" i32 GAMEPAD_SPECIAL;
extern "C" i32 GAMEPAD_TAG;
extern i32 g_unk00933178;
extern i32 g_unk0093317c;

void FUN_00408ba0(void) {
    GAMEPAD_JUMP = 0x40;
    GAMEPAD_ACTION = 0x80;
    GAMEPAD_SPECIAL = 0x20;
    GAMEPAD_TAG = 0x10;
    GAMEPAD_SKIP = 0x840;
    g_unk0093317c = 0x120;
    g_unk00933178 = 0x20;
    if (Text_Language != 0) {
        g_unk00933178 = 0x40;
    }
}

// from lb1 legogame/text_unk.cpp
void Unk_00408c10(void) {
}

// from lb1 legogame/pc/d3dCore.cpp
void FUN_00408c20(...) {
}
