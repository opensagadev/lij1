// nu2api/nuwin32/d3dApiCalls.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nuwin32/d3dApiCalls.h"
#include "nu2api/nuwin32/d3dCalls.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The D3DX matrix type with its sixteen-float constructor (only the parts used here). */
struct D3DXMATRIX { // size 0x40
    FLOAT m11;      // 0x00
    FLOAT m12;      // 0x04
    FLOAT m13;      // 0x08
    FLOAT m14;      // 0x0c
    FLOAT m21;      // 0x10
    FLOAT m22;      // 0x14
    FLOAT m23;      // 0x18
    FLOAT m24;      // 0x1c
    FLOAT m31;      // 0x20
    FLOAT m32;      // 0x24
    FLOAT m33;      // 0x28
    FLOAT m34;      // 0x2c
    FLOAT m41;      // 0x30
    FLOAT m42;      // 0x34
    FLOAT m43;      // 0x38
    FLOAT m44;      // 0x3c

    D3DXMATRIX(FLOAT f11, FLOAT f12, FLOAT f13, FLOAT f14, FLOAT f21, FLOAT f22, FLOAT f23, FLOAT f24, FLOAT f31, FLOAT f32, FLOAT f33,
               FLOAT f34, FLOAT f41, FLOAT f42, FLOAT f43, FLOAT f44) {
        m11 = f11;
        m12 = f12;
        m13 = f13;
        m14 = f14;
        m21 = f21;
        m22 = f22;
        m23 = f23;
        m24 = f24;
        m31 = f31;
        m32 = f32;
        m33 = f33;
        m34 = f34;
        m41 = f41;
        m42 = f42;
        m43 = f43;
        m44 = f44;
    }
};

// FUNCTION: LEGOINDY 0x005213a0
i32 PC_DEVICE_BACKEND::IsMultisampled() {
    return multisample_index != 0;
}

extern "C" { // GLOBAL: LEGOINDY 0x009cc454
    PC_FRAME_STATS PcFrameStats = {0};
    // GLOBAL: LEGOINDY 0x009d0ccc
    i32 PCFrameCriticalSectionIndex = 0;
    /* set by the main thread, polled by the loader thread */
}

struct Unk_005213b0_s {
    u8 unk_00[0x140];
    i32 value; // 0x140
    i32 *Get();
};

// FUNCTION: LEGOINDY 0x005213b0
i32 *Unk_005213b0_s::Get() {
    return &value;
}

struct Unk00528e60Console {
    void Initialize();
};

extern Unk00528e60Console g_nuConsole;

void FUN_006c5cb0(void);

struct Unk005213c0Obj {
    void FUN_0051c5c0(i32 a, i32 b);
};

extern Unk005213c0Obj g_unk_009cbc88;

struct Unk00528e60Core {
    void FUN_00526340();
    void FUN_005232c0();
    void FUN_00525220();
    void FUN_005261f0();
};

extern Unk00528e60Core g_d3dCoreGrab;

extern "C" i32 NuThreadCreateCriticalSection(void);

extern i32 g_unk_009d0ccc;

extern char g_unk_009207e8;

// FUNCTION: LEGOINDY 0x005213c0
void FUN_005213c0(i32 a, i32 b) {
    if (g_unk_009207e8 == 0) {
        g_unk_009d0ccc = NuThreadCreateCriticalSection();
    }
    g_d3dCoreGrab.FUN_00526340();
    g_unk_009cbc88.FUN_0051c5c0(a, b);
    FUN_006c5cb0();
    g_nuConsole.Initialize();
}

void NuRndrReleaseTextures(void);

void NuRndrReleaseVertexBuffer(void);

void Unk_006c3520(void);

// FUNCTION: LEGOINDY 0x00521400
void NuRndrShutdown_00521400(void) {
    Unk_006c3520();
    NuRndrReleaseVertexBuffer();
    NuRndrReleaseTextures();
}

void Unk_006bce60(void);

void NuTexUnk006bd8c0();

void Unk_00556d50(void);

void FUN_006c1410();

i32 ReturnZero_00408c70(void);

void FUN_006bbe20(void);

void PCFMVReleaseVideoResources();

struct Unk00521410Vt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

extern Unk00521410Vt *g_unk029f3a78;

void FUN_006c0eb0(void);

i32 FUN_00527f90();

// FUNCTION: LEGOINDY 0x00521410
void FUN_00521410(void) {
    if (!FUN_00527f90()) {
        PCDeviceSetTexture(0, 0);
        PCDeviceSetTexture(1, 0);
        PCDeviceSetTexture(2, 0);
        PCDeviceSetTexture(3, 0);
        PCDeviceSetStreamSource(0, 0, 0, 0);
        PCDeviceSetStreamSource(1, 0, 0, 0);
        PCDeviceSetStreamSource(2, 0, 0, 0);
        PCDeviceSetStreamSource(3, 0, 0, 0);
    }
    FUN_006c0eb0();
    if (g_unk029f3a78) {
        g_unk029f3a78->v4();
    }
    g_d3dCoreGrab.FUN_005232c0();
    PCFMVReleaseVideoResources();
    PC_EFFECT_SURFACE::ReleaseResources();
    FUN_006bbe20();
    ReturnZero_00408c70();
    NuRndrReleaseVertexBuffer();
    FUN_006c1410();
    Unk_00556d50();
    NuRndrReleaseTextures();
    NuTexUnk006bd8c0();
    NuGScnReleaseDynamicBuffers();
    Unk_006bce60();
}

// FUNCTION: LEGOINDY 0x005214d0
extern "C" void PCDeviceSetMode(u32 width, u32 height, u32 refresh, i32 windowed, i32 reposition_window) {
    PCDeviceBackend.RequestDisplayMode(width, height, refresh);
    PCDeviceBackend.requested_windowed = windowed == 1;
    PCDeviceBackend.CreateOrResetDevice(reposition_window);
}

// FUNCTION: LEGOINDY 0x00521510
extern "C" void PcRequestDisplayMode(u32 width, u32 height, u32 refresh) {
    PCDeviceBackend.RequestDisplayMode(width, height, refresh);
}

// FUNCTION: LEGOINDY 0x00521530
extern "C" void PCDeviceRequestWindowed(i32 windowed) {
    PCDeviceBackend.requested_windowed = windowed == 1;
}

// FUNCTION: LEGOINDY 0x00521540
extern "C" i32 PCDeviceIsMultisampled(void) {
    return PCDeviceBackend.multisample_index != 0;
}

// FUNCTION: LEGOINDY 0x00521550
extern "C" i32 fun_006df220(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521560
extern "C" i32 fun_006df230(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521570
extern "C" i32 fun_006df240(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521580
extern "C" i32 PCDeviceIsFullscreen(void) {
    return PCDeviceBackend.parameters.windowed == 0;
}

extern i32 g_unk009cbe10;

// from lb1 nu2api/nu3d/unk_005213a0.cpp
// FUNCTION: LEGOINDY 0x00521590
i32 Unk_00521590(void) {
    return g_unk009cbe10;
}

// FUNCTION: LEGOINDY 0x005215a0
extern "C" u32 PCDeviceGetAspectMode(void) {
    u32 mode = PcWindowOptions.aspect_mode;
    if (mode == PC_ASPECT_AUTO) {
        mode = PCDeviceBackend.active_aspect_mode;
    }
    return mode;
}

// FUNCTION: LEGOINDY 0x005215b0
extern "C" f32 PcInputAspectRatio(void) {
    f32 value;
    switch (PcWindowOptions.aspect_mode) {
        case PC_ASPECT_4_3:
            value = 1.3333334f;
            break;
        case PC_ASPECT_16_9:
            value = 1.7777778f;
            break;
        case PC_ASPECT_16_10:
            value = 1.6f;
            break;
        case PC_ASPECT_AUTO:
            value = PCDeviceBackend.active_aspect;
            break;
        default:
            value = 1.3333334f;
            break;
    }
    return value;
}

// FUNCTION: LEGOINDY 0x00521610
extern "C" u32 PCDeviceGetBackBufferHeight(void) {
    return PCDeviceBackend.parameters.height;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00521620
    void NudxFw_D3DBeginCriticalSection(void) {
        NuThreadCriticalSectionBegin(PCFrameCriticalSectionIndex);
    }

    // FUNCTION: LEGOINDY 0x00521630
    void NudxFw_D3DEndCriticalSection(void) {
        NuThreadCriticalSectionEnd(PCFrameCriticalSectionIndex);
    }

    // FUNCTION: LEGOINDY 0x00521670
    void PcDrawDebugTextf(u32 colour, f32 x, f32 y, i32 align, const char *format, ...) {
        va_list args;
        f32 width;
        va_start(args, format);
        width = NuQFntPrintLenV(system_qfont, format, args);
        x += NuQFntGetLengthScale();
        y = y - NuQFntGetHeightScale() * 0.5;
        switch (align) {
            case 0x10:
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x20:
                x -= width;
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x40:
                x -= width * 0.5;
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
        }
        NuQFntSetColour(system_qfont, colour);
        NuQFntPrintV(system_qfont, format, args);
    }

    // FUNCTION: LEGOINDY 0x005217a0
    void PCDebugPrintAligned(u32 colour, f32 x, f32 y, i32 align, const char *format, ...) {
        va_list args;
        f32 width;
        va_start(args, format);
        width = NuQFntPrintLenV(system_qfont, format, args);
        switch (align) {
            case 0x10:
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x20:
                NuQFntMove(system_qfont, x - width, y, 0.0f);
                break;
            case 0x40:
                NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
                break;
        }
        NuQFntSetColour(system_qfont, 0x80000000);
        NuQFntPrintV(system_qfont, format, args);
        x += NuQFntGetLengthScale();
        y = y - NuQFntGetHeightScale() * 0.5;
        switch (align) {
            case 0x10:
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x20:
                NuQFntMove(system_qfont, x - width, y, 0.0f);
                break;
            case 0x40:
                NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
                break;
        }
        NuQFntSetColour(system_qfont, colour);
        NuQFntPrintV(system_qfont, format, args);
    }

    // FUNCTION: LEGOINDY 0x005219a0
    void PCDebugDrawFrameStats(f32 x, f32 y) {
        f32 line_height;
        f32 fps;
        NuQFntPushPrintMode(NUQFNT_MODE_2D);
        NuQFntPushCoordinateSystem(NUQFNT_CS_SIXTEENTHS);
        NuQFntSet(system_qfont);
        NuQFntSetPointSize(system_qfont, 1.0f, 1.0f);
        line_height = NuQFntHeight(system_qfont) * 0.800000011920929;
        if (nuapi.frame_time > 0.0f) {
            fps = 1.0f / nuapi.frame_time;
        } else {
            fps = 0.0f;
        }
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "FPS %3.1f", fps);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Scene Gobj drawn %d of %d", PcFrameStats.scene_gobjs_drawn, PcFrameStats.scene_gobjs);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Opaque Geoms drawn %d", PcFrameStats.opaque_geoms_drawn);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Trans Geoms drawn %d", PcFrameStats.trans_geoms_drawn);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total 3d geoms drawn %d", PcFrameStats.geoms_drawn);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DIP calls %d", PcFrameStats.indexed_primitive_calls);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DP calls %d", PcFrameStats.primitive_calls);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Blank 3d Gobjs drawn %d", PcFrameStats.blank_gobjs_drawn);
        NuQFntPopPrintMode();
        NuQFntPopCoordinateSystem();
        PcFrameStatsReset();
    }
}

bool NuIsCriticalSectionLocked(i32 cs);

extern i32 g_unk009d0ccc;

// FUNCTION: LEGOINDY 0x00521640
u8 NudxFw_IsD3DCriticalSectionLocked(void) {
    return NuIsCriticalSectionLocked(g_unk009d0ccc);
}

extern u8 pc_flag_009d0cd0;

// FUNCTION: LEGOINDY 0x00521650
void PcSetFlag009d0cd0(u8 v) {
    pc_flag_009d0cd0 = v;
}

// FUNCTION: LEGOINDY 0x00521660
u8 PcGetFlag009d0cd0(void) {
    return pc_flag_009d0cd0;
}

// FUNCTION: LEGOINDY 0x00521be0
extern "C" void PCDeviceSetWorldIdentity(void) {
    static D3DXMATRIX identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    PCDeviceSetTransform(D3DTS_WORLD, (const NUMTX *)&identity);
}

extern "C" {}

// FUNCTION: LEGOINDY 0x00521c70
void PCDeviceSetDefaultRenderStates(void) {
    PCDeviceSetRenderState(0x89, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x13, 2);
    PCDeviceSetRenderState(0x14, 1);
    PCDeviceSetRenderState(0x18, 0);
    PCDeviceSetRenderState(0x19, 8);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0x34, 0);
    for (i32 stage = 0; stage < 8; stage++) {
        PCDeviceSetSamplerState(stage, 5, 2);
        PCDeviceSetSamplerState(stage, 6, 2);
        PCDeviceSetSamplerState(stage, 7, 2);
    }
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(1, 0);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetTextureStageState(1, 1, 1);
    PCDeviceSetTextureStageState(1, 4, 1);
}

// FUNCTION: LEGOINDY 0x00521d40
extern "C" void PCDeviceResetSamplerDefaults(void) {
    u32 stage = 0;
    if (PCDeviceBackend.caps.sampler_count == 0) {
        return;
    }
    do {
        PCDeviceSetSamplerState(stage, D3DSAMP_MAGFILTER, 2);
        PCDeviceSetSamplerState(stage, D3DSAMP_MINFILTER, 2);
        PCDeviceSetSamplerState(stage, D3DSAMP_MIPFILTER, 2);
        PCDeviceSetSamplerState(stage, D3DSAMP_MAXMIPLEVEL, 0);
        ++stage;
    } while (stage != PCDeviceBackend.caps.sampler_count);
}

// FUNCTION: LEGOINDY 0x00521d90
extern "C" void PcSetGammaPower(f32 gamma) {
    u16 ramp[3][256];
    i32 i;
    for (i = 0; i != 256; ++i) {
        f32 level = i / 255.0;
        i32 value = NuPow(level, gamma) * 65535.0;
        if (value >= 0xffff) {
            value = 0xffff;
        }
        value = value <= 0 ? 0 : value;
        ramp[0][i] = value;
        ramp[1][i] = value;
        ramp[2][i] = value;
    }
    PCDeviceSetGammaRamp(ramp);
}

// FUNCTION: LEGOINDY 0x00521e50
extern "C" void PcSetGammaContrast(f32 gamma) {
    u16 ramp[3][256];
    i32 i;
    for (i = 0; i != 256; ++i) {
        f32 level = i / 255.0;
        i32 value;
        level = (level - 0.5) * gamma + 0.5;
        value = level * 65535.0;
        if (value >= 0xffff) {
            value = 0xffff;
        }
        value = value <= 0 ? 0 : value;
        ramp[0][i] = value;
        ramp[1][i] = value;
        ramp[2][i] = value;
    }
    PCDeviceSetGammaRamp(ramp);
}

struct GammaRampView {
    unsigned short red[256];
    unsigned short green[256];
    unsigned short blue[256];
};

// FUNCTION: LEGOINDY 0x00521f10
void SetGamma_00521f10(f32 gamma) {
    GammaRampView ramp;
    for (i32 i = 0; i != 256; i++) {
        f32 x = (f32)i / 255.0;
        f32 x2 = x * x;
        f32 y = x2 + (x - x2) * gamma;
        i32 v = (i32)(y * 65535.0);
        if (v >= 0xffff) {
            v = 0xffff;
        }
        v &= (v <= 0) - 1;
        ramp.blue[i] = ramp.green[i] = ramp.red[i] = (unsigned short)v;
    }
    NuThreadCriticalSectionBegin(g_unk009d0ccc);
    PCDeviceSetGammaRamp(&ramp);
    NuThreadCriticalSectionEnd(g_unk009d0ccc);
}

// FUNCTION: LEGOINDY 0x00521ff0
extern "C" void PCTextureLock(PC_TEXTURE_RESOURCE *texture, u32 level, const void *rect, u32 flags, PC_LOCKED_RECT *locked) {
    if (texture != NULL) {
        texture->LockRect(level, locked, rect, flags);
    }
}

// FUNCTION: LEGOINDY 0x00522020
extern "C" void PCTextureUnlock(PC_TEXTURE_RESOURCE *texture, u32 level) {
    if (texture != NULL) {
        texture->UnlockRect(level);
    }
}

// FUNCTION: LEGOINDY 0x00522040
extern "C" void PCTextureGetSurface(PC_TEXTURE_RESOURCE *texture, u32 level, PC_TEXTURE_RESOURCE **surface) {
    if (texture != NULL) {
        texture->GetSurfaceLevel(level, surface);
    }
}

// FUNCTION: LEGOINDY 0x00522060
extern "C" u32 PCTextureGetLevelCount(PC_TEXTURE_RESOURCE *texture) {
    return texture->GetLevelCount();
}

// FUNCTION: LEGOINDY 0x00522070
extern "C" void PCTextureCreate(i32 format, u32 width, u32 height, u32 levels, i32 render_target, PC_TEXTURE_RESOURCE **texture) {
    if (render_target == 0) {
        PCDeviceCreateTexture(width, height, levels, 0, format, 1, texture);
    } else {
        PCDeviceCreateTexture(width, height, 1, 1, format, 0, texture);
    }
}

// FUNCTION: LEGOINDY 0x005220c0
extern "C" PC_TEXTURE_LEVEL_DESC *PCTextureGetLevelDesc(PC_TEXTURE_RESOURCE *texture, u32 level) {
    static PC_TEXTURE_LEVEL_DESC description;
    if (texture != NULL) {
        return FAILED(texture->GetLevelDesc(level, &description)) ? NULL : &description;
    }
    return NULL;
}

struct KbOwnerView {
    i32 SetMouseCooperative(i32 value);
    void FUN_00518e20();
};

extern KbOwnerView g_unk009cbc88;

// FUNCTION: LEGOINDY 0x005220f0
void FUN_005220f0(void) {
    g_unk009cbc88.FUN_00518e20();
}

// FUNCTION: LEGOINDY 0x00522100
extern "C" void fun_006dfd20(void) {
}

// FUNCTION: LEGOINDY 0x00522110
extern "C" i32 PCFrameBeginScene(i32 begin) {
    PCDeviceBeginScene();
    return 0;
}

extern "C" { // GLOBAL: LEGOINDY 0x009d0cd8
    i32 PcApiCallBufferCount = 0;
}

// FUNCTION: LEGOINDY 0x00522120
extern "C" i32 NudxInput_SetMouseExclusive(i32 value) {
    return g_unk009cbc88.SetMouseCooperative(value);
}

void NudxInput_Clearflags(void);

struct CD3DCorePresent {
    void FUN_00526200(const struct tagRECT *a, const struct tagRECT *b, struct HWND__ *c, const struct _RGNDATA *d);
};

// FUNCTION: LEGOINDY 0x00522130
i32 Unk_00522130(void) {
    ((CD3DCorePresent *)&g_d3dCoreGrab)->FUN_00526200(0, 0, 0, 0);
    NudxInput_Clearflags();
    return 0;
}

// FUNCTION: LEGOINDY 0x00522170
extern "C" i32 PcApiGetCallBufferCount(void) {
    return PcApiCallBufferCount;
}

extern "C" { // GLOBAL: LEGOINDY 0x009d0cd4
    void *PcApiCallBuffer = NULL;
}

// FUNCTION: LEGOINDY 0x00522180
extern "C" void *PcApiGetCallBuffer(void) {
    return PcApiCallBuffer;
}

extern int g_unk009d0cd8;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern void *g_unk009d0cd4;

// FUNCTION: LEGOINDY 0x00522190
void NudxFw_ReleaseThumbnailScreenshotData() {
    if (g_unk009d0cd4 != 0) {
        NuMemFreeFn(g_unk009d0cd4, ".\\d3dApiCalls.cpp", 0x339);
    }
    g_unk009d0cd4 = 0;
    g_unk009d0cd8 = 0;
}

// FUNCTION: LEGOINDY 0x005221c0
extern "C" void PcDestroyPlatform(void) {
    PCNativeWarningDebugState.Shutdown();
    nu_keyboard_owner.Shutdown();
    PcRendererShutdown(0);
    PCDeviceBackend.Shutdown();
}

class CD3DCore {
  public:
    void FUN_00524360();
    void FUN_00525210();
};

struct Unk5221f0Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void m3(int a, int b);
};

struct PC_EFFECT_SURFACE_5221f0 {
    static void RestoreResources();
};

extern int g_unk029f3bd0;

extern int g_unk029f3bd4;

void FUN_006d71f0();

void FUN_006bbef0(int a);

void Unk_006c0ed0(void);

void PCFMVRestoreVideoResources();

void MovieReleaseTextureAndFinish();

void FUN_006c4b70(void);

void Unk_00556d60(void);

i32 ReturnZero_00408c60(void);

void NuTexUnk006bce70();

void FUN_006ceba0();

// from lb1 legogame/unk_00522190.cpp
// FUNCTION: LEGOINDY 0x005221f0
void FUN_005221f0(int mode) {
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_00525210();
    if (mode != 0) {
        FUN_006d71f0();
    }
    FUN_006bbef0(mode == 1);
    PC_EFFECT_SURFACE_5221f0::RestoreResources();
    Unk_006c0ed0();
    if ((*(Unk5221f0Obj **)&g_unk029f3a78)) {
        (*(Unk5221f0Obj **)&g_unk029f3a78)->m3(g_unk029f3bd0, g_unk029f3bd4);
    }
    PCFMVRestoreVideoResources();
    FUN_006c5cb0();
    MovieReleaseTextureAndFinish();
    FUN_006c4b70();
    Unk_00556d60();
    ReturnZero_00408c60();
    NuTexUnk006bce70();
    NuGScnRestoreDynamicBuffers();
    PCDeviceSetDefaultRenderStates();
    FUN_006ceba0();
}

// FUNCTION: LEGOINDY 0x00522280
extern "C" void PCDebugDrawFrameStatsDefault(void) {
    PCDebugDrawFrameStats(0.0f, 160.0f);
}
