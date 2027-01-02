// legogame/unk_0051d770.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stdarg.h>
#include <stdlib.h>
#include <windows.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern const i32 g_unk00831bc0 = 1000;
extern const i32 g_unk00831bc4 = 256;
i32 g_unk009208e0[20] = {51, 50, 58, 60, 59, 0, 1, 0, 7, 9, 8, 0, 10, 11, 12, 13, 14, 0, 0, 0};
char *g_unk009209d0 = "";
char *g_unk009209d4 = "";

struct PcCfgView {
    void FUN_lb1x00524d80(void *a, bool b, u8 c);
};

struct PcCfgLoadView {
    void FUN_lb1x00524df0();
    void FUN_0051ca30();
};

extern i32 PCDeviceHardwareVertexProcessingPC;

struct Unk_lb1x00525010_s {
    u8 unk_00[0x439];
    u8 value; // 0x439
    u8 Get();
};

struct Unk_lb1x00525020_s {
    u8 unk_00[0x457];
    u8 value; // 0x457
    void Set(u8 v);
};

struct Unk_lb1x00525030_s {
    u8 unk_00[0x45a];
    u8 value; // 0x45a
    void Set(u8 v);
};

struct Unk_lb1x00525040_s {
    u8 unk_00[0x464];
    u8 value; // 0x464
    void Set(u8 v);
};

struct Unk_lb1x00525050_s {
    u8 unk_00[0x472];
    u8 value; // 0x472
    void Set(u8 v);
};

struct Unk_lb1x00525060_s {
    u8 unk_00[0x47b];
    u8 value47b; // 0x47b
    u8 value47c; // 0x47c
    void Set(u8 v);
};

struct Unk_lb1x00525080_s {
    u8 unk_00[0x47d];
    u8 value; // 0x47d
    void Set(u8 v);
};

struct Unk_lb1x00525090_s {
    u8 unk_00[0x5d4];
    i32 value; // 0x5d4
    i32 Get();
};

struct Unk_lb1x005250a0_s {
    u8 unk_00[0x5d8];
    i32 value; // 0x5d8
    i32 Get();
};

struct Unk_lb1x005250b0_s {
    u8 unk_00[0x65c];
    i32 value; // 0x65c
    i32 Get();
};

struct Unk_0051d770_s {
    u8 unk_00[0x664];
    u8 value; // 0x664
    void Set(u8 v);
};

void Unk_0051d770_s::Set(u8 v) {
    value = v;
}

struct Unk_0051d780_s {
    u8 unk_00[0x670];
    i32 value; // 0x670
    void Set(i32 v);
};

void Unk_0051d780_s::Set(i32 v) {
    value = v;
}

i32 Unk_0051d790(void) {
    return PCDeviceHardwareVertexProcessingPC;
}

i32 Unk_0051d7a0(void) {
    return 0;
}

#include "lb1/nu2api/nucore/nuapi_unk.h"

class CD3DCore {
  public:
    void PreInitialize();
};

class PC_INPUT_RUNTIME {
  public:
    void AutoConfigurePads(i32 count);
};

struct CD3DCoreGrab {
    u8 pad000[0x5d4];

    struct {
        i32 vendor_id; // 0x0
        i32 device_id; // 0x4
    } identifier;      // 0x5d4

    u8 pad5dc[0x62c - 0x5dc];
    i32 aspect_mode2; // 0x62c
    u8 pad630[0x65c - 0x630];
    i32 f65c; // 0x65c
    u8 pad660[0x664 - 0x660];
    u8 requested_windowed; // 0x664
    u8 pad665[0x670 - 0x665];
    i32 next_multisample; // 0x670
};

struct PCSettingsManager {
    u8 pad000[0x408];
    bool flag408; // 0x408
    u8 pad409[0x430 - 0x409];
    i32 widescreen; // 0x430
    u8 pad434[0x439 - 0x434];
    u8 ignore_vendor_presets; // 0x439
    u8 pad43a[0x453 - 0x43a];
    u8 bloom_enabled; // 0x453
    u8 pad454[0x456 - 0x454];
    u8 dof_enabled; // 0x456
    u8 pad457[0x460 - 0x457];
    u8 shadows_enabled; // 0x460
    u8 pad461[0x46e - 0x461];
    u8 speed_blur_enabled; // 0x46e
    u8 pad46f[0x475 - 0x46f];
    u8 use_hires;         // 0x475
    u8 use_hires_pending; // 0x476
    u8 f477;              // 0x477

    void FUN_0051d420(const char *registry_key, bool windowed);
    void FUN_0051d490();
    void FUN_0051ca30();
};

extern CD3DCoreGrab g_d3dCoreGrab;
extern PCSettingsManager g_PCSettings;
extern char *g_unk00921b04;
extern "C" u32 g_unk009cc75c;
extern u32 g_unk00972f3c;
extern i32 g_unk00970750;
extern i32 g_unk00ae0668;
extern i32 g_ncmdshow_00ad4ea8;
extern void *g_hinst_00ad4ea0;
i32 g_unk009cc424[10];
i32 g_unk009cc44c;

struct nupad_s;
void NuAPIInit(void);
void NuFileInitEarly(void);
void Unk_006c7cc0(f32 a, f32 b, i32 c);
extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d);
i32 NuPCDetermineLanguage(i32 configuration_name);
extern "C" i32 FUN_0051e550(void);
void PcRegisterSaveMetadata(void *src);
void TextInputSelectKeyNames(void);
void SetSaveFolderParam(i32 v);
void SetUnk009cc754(i32 v);
i32 NuFileInitEx(i32 device_id, i32 reboot_iop, i32 eject);
i32 NuPCCreateWindow(HINSTANCE__ *instance, i32 show, i32 icon_resource);
i32 NuPCCreateWindowFromHWnd(HWND hwnd, i32 show);
void FUN_006f22c0(u32 *p, i32 b);
void PCGraphicsInitRenderTexturePool(VARIPTR *buffer, VARIPTR end);
void Unk_00666a90(void);
i32 NuKeyboardPlatformStartup(void);
extern "C" void NuVideoSetBrightness(f32 value);
i32 FUN_00527f90(void);
extern "C" i32 PCDeviceShowCursor(i32 show);
void NuRndrDwaInit(void);
void NuLgtInitializeState(void);
void NuDebrisViewportInit_006cbf20(void);
void FUN_006c7f20(i32 a, i32 b);
void FUN_0066a270(char **mem, char *end);
extern "C" void *NuMemAllocFn(i32 size, const char *file, i32 line);
void NuMemCpy(void *dst, const void *src, u32 size);
void NuWin32InitDATFiles(const char **names, i32 count, void *arena);
void NuTexInitEx(VARIPTR *buffer, i32 count);
void FUN_0070a810(u32 *buffer, i32 material_count);
void FUN_006c3a90(i32 a, i32 b);
void NuRndrInitStartupMaterials(void);
void Unk_006e89f0(void);
void NuInitDebrisRenderer(u32 *buffer, u32 buffer_end);
void Unk_006c0d00(void);
void FUN_0070e510(u32 flags, u32 *time, i32 arg2);
void FUN_006cb6d0(i32 a, i32 b);
void NuTexResetState(void);
void FUN_00703c90(i32 a, i32 b);
void NuTimeBarInit(void);
void NuTimeInitPS(void);
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end);
extern "C" i32 NuSound3InitV(i32 a, i32 b, i32 c, i32 key, ...);
extern "C" void NuSound3SetRequestTable(i32 value, i32 count);
extern "C" void NuSound3Update(void);
void NuPrimSetCoordinateSystem(i32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuPadInit(void);
nupad_s *NuPadOpen(i32 port, i32 slot);
void NuMtlInitOverride(i32 count, VARIPTR *buffer, VARIPTR *end);
extern "C" PC_INPUT_RUNTIME *PcInputGetRuntime(void);
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end);
void FUN_005893e0(void);
void PCCreateMouseCursorMaterial(void);
i32 NuRndrBeginScene(i32 a);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrEndScene(void);
i32 NuRndrSwapScreen(i32 mode);
void StreamProcessInit(u32 count);
void bgProcInit(void);
void NuPadUnk006acb80(i32 value);

#define PCDISABLEHIRES0051d7b0()                                                                                                           \
    {                                                                                                                                      \
        g_PCSettings.use_hires = 0;                                                                                                        \
        g_PCSettings.use_hires_pending = 0;                                                                                                \
        g_PCSettings.f477 = 0;                                                                                                             \
        g_PCSettings.FUN_0051ca30();                                                                                                       \
    }

// from lb1 batman/unk_00524fd0.cpp
extern "C" i32 NuInitHardware(VARIPTR *buffer, VARIPTR *end, ...) {
    i32 flags = 0;
    i32 animation_count = 160;
    const char **dat_names = NULL;
    i32 dat_count = 0;
    i32 hostfs = 0;
    i32 reboot = 1;
    i32 stream_size = 0x200000;
    i32 sound_a = 0;
    i32 sound_b = 0;
    i32 sound_c = 0;
    i32 sound_d = 0;
    i32 sound_enabled = 0;
    i32 reverb_a = 0;
    i32 reverb_b = 0;
    nupad_s **pad0 = NULL;
    nupad_s **pad1 = NULL;
    nupad_s **pad2 = NULL;
    nupad_s **pad3 = NULL;
    i32 texture_count = 0x800;
    i32 eject = 0;
    i32 video_height = 0xe0;
    i32 stream_types[8];
    i32 *stream_pointers[8];
    i32 stream_count = 0;
    i32 material_count = 0x400;
    i32 stream_channels = 3;
    i32 title = (i32)g_unk00921b04;
    const char *registry_key = "TTalesKey";
    i32 save_title = 0;
    i32 publisher = 0;
    i32 game_title = 0;
    void *metadata = NULL;
    i32 parameter33 = 1;
    i32 parameter34 = 0;
    i32 show = 1;
    HWND window = NULL;
    i32 occlusion_capacity = 0;
    i32 windowed = 0;
    i32 icon = 0;
    bool flag = false;
    i32 selector;
    i32 i;
    va_list args;

    NuAPIInit();
    for (i = 0; i < 10; i++) {
        g_unk009cc424[i] = 1;
    }
    NuFileInitEarly();
    Unk_006c7cc0(1.0f, 0.5f, 0);

    va_start(args, end);
    do {
        selector = va_arg(args, i32);
        switch (selector) {
            case 0:
                continue;
            case 0x46:
                animation_count = va_arg(args, i32);
                break;
            case 0x6:
                reboot = va_arg(args, i32);
                break;
            case 0x7:
                eject = va_arg(args, i32);
                break;
            case 0x4:
                hostfs = va_arg(args, i32);
                break;
            case 0x5:
                va_arg(args, i32);
                break;
            case 0x15:
                va_arg(args, i32);
                break;
            case 0x1b:
                va_arg(args, i32);
                break;
            case 0x1f:
                va_arg(args, i32);
                break;
            case 0x20:
                va_arg(args, i32);
                break;
            case 0x22:
                va_arg(args, i32);
                break;
            case 0x26:
                va_arg(args, i32);
                break;
            case 0x27:
                va_arg(args, i32);
                break;
            case 0x28:
                va_arg(args, i32);
                break;
            case 0x29:
                va_arg(args, i32);
                break;
            case 0x2a:
                va_arg(args, i32);
                break;
            case 0x38:
                va_arg(args, i32);
                break;
            case 0x3c:
                va_arg(args, i32);
                break;
            case 0x47:
                va_arg(args, i32);
                break;
            case 0x53:
                va_arg(args, i32);
                break;
            case 0x16:
                g_unk009209d4 = va_arg(args, char *);
                break;
            case 0x17:
                g_unk009209d0 = va_arg(args, char *);
                break;
            case 0x18:
                dat_names = va_arg(args, const char **);
                dat_count = va_arg(args, i32);
                break;
            case 0x19:
                g_unk009cc44c = va_arg(args, i32);
                break;
            case 0x8:
                stream_size = va_arg(args, i32);
                break;
            case 0x9:
                va_arg(args, i32);
                va_arg(args, i32);
                break;
            case 0x14:
                va_arg(args, i32);
                va_arg(args, i32);
                break;
            case 0x1e:
                va_arg(args, i32);
                va_arg(args, i32);
                break;
            case 0x36:
                va_arg(args, i32);
                va_arg(args, i32);
                break;
            case 0xa:
                sound_enabled = 1;
                sound_a = va_arg(args, i32);
                sound_b = va_arg(args, i32);
                sound_c = va_arg(args, i32);
                sound_d = va_arg(args, i32);
                break;
            case 0x1c:
                sound_enabled = 0;
                va_arg(args, i32);
                va_arg(args, i32);
                va_arg(args, i32);
                va_arg(args, i32);
                break;
            case 0x23:
                stream_types[stream_count] = va_arg(args, i32);
                stream_pointers[stream_count] = va_arg(args, i32 *);
                stream_count++;
                break;
            case 0x24:
                stream_channels = va_arg(args, i32);
                break;
            case 0xb:
                reverb_a = va_arg(args, i32);
                reverb_b = va_arg(args, i32);
                break;
            case 0xe:
                pad0 = va_arg(args, nupad_s **);
                break;
            case 0xf:
                pad1 = va_arg(args, nupad_s **);
                break;
            case 0x10:
                pad2 = va_arg(args, nupad_s **);
                break;
            case 0x11:
                pad3 = va_arg(args, nupad_s **);
                break;
            case 0x12: {
                i32 mode = va_arg(args, i32);
                if (video_height == 0xe0) {
                    switch (mode) {
                        case 2:
                        case 8:
                            video_height = 0x100;
                            break;
                    }
                }
                break;
            }
            case 0x21:
                va_arg(args, i32);
                video_height = va_arg(args, i32);
                break;
            case 0x13:
                va_arg(args, i32);
                va_arg(args, i32);
                va_arg(args, i32);
                break;
            case 0x1a:
                texture_count = va_arg(args, i32);
                break;
            case 0x25:
                material_count = va_arg(args, i32);
                break;
            case 0x2e:
                title = va_arg(args, i32);
                break;
            case 0x2f:
                registry_key = va_arg(args, const char *);
                break;
            case 0x2d:
                save_title = va_arg(args, i32);
                break;
            case 0x30:
                publisher = va_arg(args, i32);
                break;
            case 0x31:
                game_title = va_arg(args, i32);
                break;
            case 0x32:
                metadata = va_arg(args, void *);
                break;
            case 0x33:
                parameter33 = va_arg(args, i32);
                break;
            case 0x34:
                parameter34 = va_arg(args, i32);
                break;
            case 0x35:
                show = va_arg(args, i32);
                break;
            case 0x37: {
                i32 index = va_arg(args, i32);
                if (index < 10) {
                    g_unk009cc424[index] = 0;
                }
                break;
            }
            case 0x3d:
                window = va_arg(args, HWND);
                break;
            case 0x39:
            case 0x3a:
            case 0x3b:
                va_arg(args, i32);
                break;
            case 0x48:
                flags |= va_arg(args, i32) ? 4 : 0;
                break;
            case 0x49:
                flags |= va_arg(args, i32) ? 8 : 0;
                break;
            case 0x4a:
                flags |= va_arg(args, i32) ? 0x10 : 0;
                break;
            case 0x4b:
                flags |= va_arg(args, i32) ? 0x20 : 0;
                break;
            case 0x4c:
                flags |= va_arg(args, i32) ? 0x40 : 0;
                break;
            case 0x4d:
                flags |= va_arg(args, i32) ? 0x80 : 0;
                break;
            case 0x4e:
                flags |= va_arg(args, i32) ? 0x200 : 0;
                break;
            case 0x4f:
                nuapi.unkcc = va_arg(args, i32) != 0;
                break;
            case 0x50:
                g_unk00ae0668 = va_arg(args, i32) != 0;
                break;
            case 0x58:
                NuPadUnk006acb80(va_arg(args, i32));
                break;
            case 0x51:
                occlusion_capacity = va_arg(args, i32);
                break;
            case 0x54:
                g_unk009cc75c = va_arg(args, u32);
                break;
            case 0x57:
                g_unk00972f3c = va_arg(args, u32);
                break;
            case 0x59:
                windowed = va_arg(args, i32);
                break;
            case 0x5a:
                g_unk00970750 = va_arg(args, i32);
                break;
            case 0x5b:
                icon = va_arg(args, i32);
                break;
            case 0x5c:
                flag = va_arg(args, i32) == 1;
                break;
        }
    } while (selector != 0);

    if (publisher != 0 && game_title != 0) {
        PcRegisterSaveFolder(publisher, game_title, title, parameter33);
    }
    ((CD3DCore *)&g_d3dCoreGrab)->PreInitialize();
    g_PCSettings.FUN_0051d420(registry_key, windowed == 1);
    g_PCSettings.flag408 = flag;
    g_PCSettings.FUN_0051d490();
    if (flags == 0) {
        g_PCSettings.shadows_enabled = 0;
        g_PCSettings.bloom_enabled = 0;
        g_PCSettings.dof_enabled = 0;
        g_PCSettings.speed_blur_enabled = 0;
    }
    NuPCDetermineLanguage((i32)registry_key);
    FUN_0051e550();
    if (metadata != NULL) {
        PcRegisterSaveMetadata(metadata);
    }
    TextInputSelectKeyNames();
    if (save_title != 0) {
        SetSaveFolderParam(save_title);
    }
    if (parameter34 != 0) {
        SetUnk009cc754(parameter34);
    }
    g_d3dCoreGrab.requested_windowed = show == 1;
    if (PCDeviceHardwareVertexProcessingPC < 4) {
        PCDISABLEHIRES0051d7b0();
    }
    if (g_PCSettings.ignore_vendor_presets == 0) {
        if (g_d3dCoreGrab.identifier.vendor_id == 0x10de) {
            switch (g_d3dCoreGrab.identifier.device_id) {
                case 0xf3:
                case 0x14f:
                case 0x161:
                case 0x162:
                case 0x163:
                case 0x1df:
                case 0x221:
                case 0x7e1:
                    PCDISABLEHIRES0051d7b0();
                    break;
            }
        } else if (g_d3dCoreGrab.identifier.vendor_id == 0x1002) {
            switch (g_d3dCoreGrab.identifier.device_id) {
                case 0x7142:
                case 0x7146:
                case 0x714d:
                case 0x714e:
                case 0x715e:
                case 0x7162:
                case 0x7166:
                case 0x716d:
                case 0x716e:
                case 0x717e:
                case 0x7180:
                case 0x7183:
                case 0x7187:
                case 0x718f:
                case 0x71a0:
                case 0x71a3:
                case 0x71a7:
                case 0x71af:
                case 0x71c3:
                case 0x71e3:
                    PCDISABLEHIRES0051d7b0();
                    break;
            }
        }
    }
    if (g_PCSettings.use_hires != 0) {
        g_d3dCoreGrab.next_multisample = 0;
    }
    NuFileInitEx(hostfs, reboot, eject);
    if (window == NULL) {
        if (show == 0) {
            g_ncmdshow_00ad4ea8 = 0;
        }
        if (!NuPCCreateWindow((HINSTANCE)g_hinst_00ad4ea0, g_ncmdshow_00ad4ea8, icon)) {
            exit(1);
        }
    } else {
        if (!NuPCCreateWindowFromHWnd(window, g_ncmdshow_00ad4ea8)) {
            exit(1);
        }
    }
    FUN_006f22c0((u32 *)buffer, end->addr);
    PCGraphicsInitRenderTexturePool(buffer, *end);
    Unk_00666a90();
    NuKeyboardPlatformStartup();
    u32 mode = g_PCSettings.widescreen;
    if (mode == 3) {
        mode = g_d3dCoreGrab.aspect_mode2;
    }
    nuapi.video_aspect = mode;
    NuVideoSetBrightness(1.0f);
    SetCursor(NULL);
    if (!FUN_00527f90()) {
        PCDeviceShowCursor(0);
    }
    NuRndrDwaInit();
    NuLgtInitializeState();
    NuDebrisViewportInit_006cbf20();
    FUN_006c7f20((int)buffer, end->addr);
    FUN_0066a270((char **)buffer, end->char_ptr);

    if ((g_unk009209d4 != NULL && *g_unk009209d4 != 0) || (g_unk009209d0 != NULL && *g_unk009209d0 != 0)) {
        if (g_unk009209d4 != NULL && *g_unk009209d4 != 0) {
            dat_count++;
        }
        if (g_unk009209d0 != NULL && *g_unk009209d0 != 0) {
            dat_count++;
        }
        dat_names = (const char **)NuMemAllocFn(dat_count * 4, ".\\pcapi.cpp", 0x33e);
        if (g_unk009209d4 != NULL && *g_unk009209d4 != 0) {
            NuMemCpy(dat_names, &g_unk009209d4, 4);
        }
        if (g_unk009209d0 != NULL && *g_unk009209d0 != 0) {
            NuMemCpy(dat_names + 1, &g_unk009209d0, 4);
        }
    }

    NuWin32InitDATFiles(dat_names, dat_count, buffer);
    NuTexInitEx(buffer, texture_count);
    FUN_0070a810((u32 *)buffer, material_count);
    ((void (*)(i32, VARIPTR *, u32))FUN_006c3a90)(stream_size, buffer, end->addr);
    NuRndrInitStartupMaterials();
    ((void (*)(VARIPTR *, u32))Unk_006e89f0)(buffer, end->addr);
    NuInitDebrisRenderer((unsigned int *)buffer, end->addr);
    Unk_006c0d00();
    FUN_0070e510(g_d3dCoreGrab.f65c, (u32 *)buffer, end->addr);
    FUN_006cb6d0((int)buffer, end->addr);
    NuTexResetState();
    FUN_00703c90((i32)buffer, end->addr);
    NuTimeBarInit();
    NuTimeInitPS();
    NuTimeBarInit();
    NuAnimInit(animation_count, buffer, *end);
    if (sound_enabled != 0) {
        NuSound3InitV((int)buffer, end->addr, stream_channels, 1, sound_a, 2, sound_b, 3, reverb_a, 4, reverb_b, 0);
    }
    if (sound_a != 0 && sound_c != 0 && sound_d != 0) {
        NuSound3SetRequestTable(sound_c, sound_d);
    }
    NuSound3Update();
    NuPrimSetCoordinateSystem(0);
    NuQFntSetCoordinateSystem(1);
    NuPadInit();
    if (pad0 != NULL) {
        *pad0 = NuPadOpen(0, 0);
    }
    if (pad1 != NULL) {
        *pad1 = NuPadOpen(1, 0);
    }
    if (pad2 != NULL) {
        *pad2 = NuPadOpen(2, 0);
    }
    if (pad3 != NULL) {
        *pad3 = NuPadOpen(3, 0);
    }
    NuMtlInitOverride(0x200, buffer, end);
    PC_INPUT_RUNTIME *input = PcInputGetRuntime();
    input->AutoConfigurePads(1);
    NuOcclusionManagerInit(occlusion_capacity, buffer, *end);
    ((void (*)(VARIPTR *, u32))FUN_005893e0)(buffer, end->addr);
    PCCreateMouseCursorMaterial();
    NuRndrBeginScene(1);
    NuRndrClear(0xb00, 0, 1.0f);
    NuRndrEndScene();
    NuRndrSwapScreen(0);
    StreamProcessInit(3);
    bgProcInit();
    return 1;
}

extern u8 g_unk009cbc98[];

extern "C" i32 NuKeyboardDevicePresent(i32 index) {
    return g_unk009cbc98[index];
}

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051e4a0(void) {
}

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051e4b0(void) {
}

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051e4c0(void) {
}

struct Unk_0051e4f0_s {
    u8 unk_00[0x47c];
    i32 value; // 0x47c
    i32 Get();
};

i32 Unk_0051e4f0_s::Get() {
    return value;
}

struct Unk_0051e500_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    i32 *Get();
};

// from lb1 legogame/nuwin32_unk.cpp
i32 *Unk_0051e500_s::Get() {
    return &value;
}

struct Unk_0051e510_s {
    u8 unk_00[0x1ac];
    i32 value; // 0x1ac
    i32 *Get();
};

// from lb1 legogame/nuwin32_unk.cpp
i32 *Unk_0051e510_s::Get() {
    return &value;
}
