// legogame/unk_0051e520.cpp: ported from lb1.
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "nu2api/nuwin32/pcapi.h"
#include <shellapi.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 SoundVoiceEnabledGate = 1;
}

extern "C" void *NuDatSet(void *value);
extern i32 StartupDatCount;
extern void *g_nuWin32Unk009cc49c[];

struct Unk_lb1x00525e50_s {
    u8 unk_00[0x480];
    i32 value; // 0x480
    i32 Get();
};

struct Unk_lb1x00525e60_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    i32 *Get();
};

struct Unk_lb1x00525e70_s {
    u8 unk_00[0x1ac];
    i32 value; // 0x1ac
    i32 *Get();
};

struct Unk_0051e520_s {
    u8 unk_00[0x600];
    u8 value; // 0x600
    void Set(u8 v);
};

void Unk_0051e520_s::Set(u8 v) {
    value = v;
}

extern "C" char PcFrameStats[0x48];

extern "C" void PcFrameStatsReset(void) {
    memset(&PcFrameStats, 0, sizeof(PcFrameStats));
}

extern i32 NuLanguageGet(void);

// The fields of the D3D device object (class in pc/d3dCore.cpp) read here.
struct Unk525eb0Device {
    u8 pad0[0xd4];
    u32 vertex_shader_version; // caps.VertexShaderVersion
    u8 padd8[0xdc - 0xd8];
    u32 pixel_shader_version; // caps.PixelShaderVersion
    u8 pade0[0x5d4 - 0xe0];
    u32 vendor_id;
    u32 device_id;
    u8 pad5dc[0x600 - 0x5dc];
    u8 force_software;

    u32 GetVendorId() {
        return vendor_id;
    }

    i32 GetDeviceId() {
        return device_id;
    }

    void SetForceSoftware(u8 value) {
        force_software = value;
    }
};

extern "C" Unk525eb0Device PCDeviceBackend;
extern u8 g_unk009cc4d0;
extern i32 PCDeviceHardwareVertexProcessingPC;
extern u8 g_unk009cc4c8;
// PcWindowOptions.forceshadermodel (the struct is declared further down).
extern i32 g_unk0092082c;

class CNuConsole {
  public:
    void ExitNow(char *fmt, ...);
};

extern "C" CNuConsole PCNativeWarningDebugState;

// from saga-pc nu2api/input_runtime.cpp (PcConfigureInputGraphicsCaps)
extern "C" i32 FUN_0051e550(void) {
    if (g_unk009cc4d0) {
        return 1;
    }
    u32 vertex = PCDeviceBackend.vertex_shader_version;
    u32 pixel = PCDeviceBackend.pixel_shader_version;
    g_unk009cc4d0 = 1;
    if (vertex >= 0xfffe0101 && pixel >= 0xffff0101) {
        PCDeviceHardwareVertexProcessingPC = 1;
    }
    if (vertex >= 0xfffe0200 && pixel >= 0xffff0200) {
        PCDeviceHardwareVertexProcessingPC = 2;
    }
    if (vertex > 0xfffe0200 && pixel > 0xffff0200) {
        PCDeviceHardwareVertexProcessingPC = 3;
    }
    if (vertex >= 0xfffe0300 && pixel >= 0xffff0300) {
        PCDeviceHardwareVertexProcessingPC = 4;
    }
    if (!PCDeviceHardwareVertexProcessingPC) {
        if (pixel >= 0xffff0100) {
            PCDeviceBackend.SetForceSoftware(1);
            PCDeviceHardwareVertexProcessingPC = 1;
        } else if (PCDeviceBackend.GetVendorId() == 0x8086) {
            PCDeviceBackend.SetForceSoftware(1);
            PCDeviceHardwareVertexProcessingPC = 1;
            if (PCDeviceBackend.GetDeviceId() == 0x2572 || PCDeviceBackend.GetDeviceId() == 0x3582 ||
                PCDeviceBackend.GetDeviceId() == 0x2562 || PCDeviceBackend.GetDeviceId() == 0x3577) {
                g_unk009cc4c8 = 1;
            }
        }
    }
    if (PCDeviceBackend.GetVendorId() == 0x10de) {
        switch (PCDeviceBackend.GetDeviceId()) {
            case 0x311:
            case 0x312:
            case 0x314:
            case 0x321:
            case 0x322:
            case 0x323:
            case 0x326:
            case 0x341:
            case 0x342:
            case 0x343:
            case 0x344:
                if (PCDeviceHardwareVertexProcessingPC > 1) {
                    PCDeviceHardwareVertexProcessingPC = 1;
                }
                break;
        }
    } else if (PCDeviceBackend.GetVendorId() == 0x8086) {
        switch (PCDeviceBackend.GetDeviceId()) {
            case 0x2582:
            case 0x2772:
            case 0x29b2:
                PCDeviceHardwareVertexProcessingPC = 1;
                break;
        }
    }
    switch (g_unk0092082c) {
        case 1:
            PCDeviceHardwareVertexProcessingPC = 1;
            break;
        case 2:
            PCDeviceHardwareVertexProcessingPC = 2;
            break;
        case 3:
            PCDeviceHardwareVertexProcessingPC = 4;
            break;
    }
    if (!PCDeviceHardwareVertexProcessingPC) {
        switch (NuLanguageGet()) {
            case 5: // French
                PCNativeWarningDebugState.ExitNow("Impossible de lancer ce jeu sur votre ordinateur.\nUne carte "
                                                  "graphique compatible avec Pixel Shaders v.1.1 est n\351cessaire."
                                                  "\nLe jeu va maintenant \352tre ferm\351.");
                break;
            case 4: // German
                PCNativeWarningDebugState.ExitNow("Das Spiel kann auf diesem System leider nicht ausgef\374hrt "
                                                  "werden.\nDu brauchst eine Pixel Shader v1.1-kompatible "
                                                  "Grafikkarte.\nDas Spiel wird nun beendet.");
                break;
            case 7: // Italian
                PCNativeWarningDebugState.ExitNow("Purtroppo, il tuo sistema non \350 in grado di eseguire il gioco."
                                                  "\n\310 necessaria una scheda video che supporti Pixel Shaders "
                                                  "v1.1.\nIl gioco verr\340 chiuso.");
                break;
            case 6: // Spanish
                PCNativeWarningDebugState.ExitNow("Lo sentimos, pero tu ordenador no puede ejecutar este juego.\nSe "
                                                  "necesita una tarjeta gr\341fica compatible con Pixel Shaders v1.1."
                                                  "\nEl juego finalizar\341 ahora.");
                break;
            case 10: // Danish
                PCNativeWarningDebugState.ExitNow("Beklager, men din maskine kan ikke k\370re dette spil.\nDen skal "
                                                  "have et grafikkort der underst\370tter Pixel Shaders v1.1."
                                                  "\nSpillet vil nu blive lukket.");
                break;
            case 8: // Dutch
                PCNativeWarningDebugState.ExitNow("Helaas is je pc niet geschikt voor dit spel.\nJe hebt een "
                                                  "grafische kaart met Pixel Shaders v1.1-ondersteuning nodig.\nHet "
                                                  "spel wordt nu afgesloten.");
                break;
            default:
                PCNativeWarningDebugState.ExitNow("Sorry, but your machine is unable to run this game.\nIt requires "
                                                  "a graphics card which supports Pixel Shaders v1.1.\nThe game will "
                                                  "now exit!\n");
                break;
        }
    }
    return 1;
}

extern "C" void FUN_005213c0(void *a, void *b);

extern "C" i32 PCDeviceShowCursor(i32 show);

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern void *g_hinst_00ad4ea0;
extern "C" void *PCInputInstance;

i32 NuKeyboardPlatformStartup(void) {
    FUN_0051e550();
    FUN_005213c0(PCInputInstance, g_hinst_00ad4ea0);
    SetCursor(NULL);
    PCDeviceShowCursor(0);
    PCDeviceSetRenderState(0x16, 1);
    return 1;
}

extern "C" void NuIsRenderingPossible() {
}

extern void *NuDatOpen(const char *filepath, void *buf, i32 *unused);

extern "C" void NuSound3SetDat(int value);

void NuWin32InitDATFiles(const char **names, i32 count, void *arena) {
    i32 index;

    StartupDatCount = count;
    if (names != NULL && count > 0) {
        for (index = 0; index < StartupDatCount; index++) {
            g_nuWin32Unk009cc49c[index] = NuDatOpen(names[index], arena, NULL);
        }
        NuDatSet(g_nuWin32Unk009cc49c[0]);
        NuSound3SetDat((int)g_nuWin32Unk009cc49c[0]);
    }
}

extern "C" void NuWin32SetDFS(i32 index) {
    if (StartupDatCount > 0 && g_nuWin32Unk009cc49c[0] != NULL) {
        NuDatSet(g_nuWin32Unk009cc49c[index]);
    }
}

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef struct nudathdr_s NUDATHDR;
extern NUDATHDR *StartupDatList[7];
extern i32 StartupDatCount;
extern "C" PC_WINDOW_OPTIONS PcWindowOptions;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/startup_dats.c
void StartupDats_SelectFirst(void) {
    if (PcWindowOptions.usehires != 0 && StartupDatCount > 0 && StartupDatList[0] != NULL) {
        NuDatSet(StartupDatList[0]);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/startup_dats.c
void StartupDats_SelectSecond(void) {
    if (PcWindowOptions.usehires != 0 && StartupDatCount > 0 && StartupDatList[0] != NULL) {
        NuDatSet(StartupDatList[1]);
    }
}

extern i32 NuPrimCSPos;
void NuPrimSetCoordinateSystem(i32 cs);
extern i32 NuPrimCoordSystemStack[];

// from lb1 batman/pc/windows.cpp
static void NuPrimPushCoordSystemInline(i32 cs) {
    NuPrimCSPos++;
    NuPrimSetCoordinateSystem(cs);
}

void Unk_InlineUser_0051e970(i32 cs) {
    NuPrimPushCoordSystemInline(cs);
}

// from lb1 batman/pc/windows.cpp
void NuPrimPopCoordSystemInline(void) {
    NuPrimCSPos--;
    NuPrimSetCoordinateSystem(NuPrimCoordSystemStack[NuPrimCSPos]);
}

struct Unk_0051e9a0_s {
    u8 unk_00[0x414];
    i32 value; // 0x414
    i32 Get();
};

i32 Unk_0051e9a0_s::Get() {
    return value;
}

struct Unk_0051e9b0_s {
    u8 unk_00[0x418];
    i32 value; // 0x418
    i32 Get();
};

i32 Unk_0051e9b0_s::Get() {
    return value;
}

i32 PC_WINDOW_OPTIONS::GetWindowX() {
    return window_x;
}

i32 PC_WINDOW_OPTIONS::GetWindowY() {
    return window_y;
}
