// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: ported from lb1.
// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: leaked __FILE__ at 0x701e80.
// NuProcessColourFilterGen (RTTI vtable 0x897cfc; saga
// nupostfilter_generic.cpp).

#include <math.h>
#include "lb1/nu2api/numath/nuvec.h"
struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct PCEffectTexView;

struct Unk006d5db0Shaders {
    void *vertex;
    void *pixel;
};

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetVertexShader(void *shader);

extern "C" void PCDeviceSetPixelShader(void *shader);

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);

void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third);

void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high);

void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first, i32 second);

void FUN_006cb410(i32 mode);

void FUN_006befb0();
extern void *g_nutex_029ddcc8;
extern void *g_nutex_029ddccc;
extern UnkGraphicsRenderTexture *g_unk009cc3bc;
extern i32 g_unk029ddd10;
extern "C" i32 PCDeviceSamplerInvalidation[][2];

static void Nu3dSetShaders(Unk006d5db0Shaders *shaders) {
    if (shaders != 0) {
        if (g_nutex_029ddcc8 != shaders->vertex) {
            PCDeviceSetVertexShader(shaders->vertex);
            g_nutex_029ddcc8 = shaders->vertex;
        }
        if (g_nutex_029ddccc != shaders->pixel) {
            PCDeviceSetPixelShader(shaders->pixel);
            g_nutex_029ddccc = shaders->pixel;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
    }
}

static __forceinline void BindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage) {
    if (texture != 0) {
        u32 *s = PCGraphicsEffectTextureSampler(texture);
        if (PCDeviceSamplerInvalidation[stage][0] != (i32)s[0] || PCDeviceSamplerInvalidation[stage][1] != (i32)s[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture((PCEffectTexView *)texture, stage);
}

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuProcessColourFilterGen : NuPostFilterGen {
    NuProcessColourFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    const f32 *constants;              // 0x0c, two float4
    UnkGraphicsRenderTexture *texture; // 0x10
    bool b14;                          // 0x14
};

NuProcessColourFilterGen::NuProcessColourFilterGen() {
    b14 = false;
    texture = 0;
}

extern "C" void *NuAlloc(int size, const char *file, int line);

extern "C" f32 NuFloor(f32 f);

u8 *__stdcall NuProcessColourBuildGradient(i32 width, i32 height) {
    u8 *buf = (u8 *)NuAlloc(width * height * 4, "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuprocesscolourfilter_gen.cpp", 0x23);
    u8 *p = buf;
    for (i32 j = 0; j < height; j++) {
        f32 v = (f32)j / (f32)(height - 1);
        v = (v - 0.5) / 0.3606737554073334;
        v = (f32)exp((f64)v);
        f32 g = 1.0f / v;
        for (i32 i = 0; i < width; i++) {
            f32 u = (f32)i / (f32)(width - 1);
            u = pow(u, g);
            u8 c = (u8)(i32)NuFloor(u * (f64)255.99f);
            *p++ = c;
            *p++ = c;
            *p++ = c;
            *p++ = 0xff;
        }
    }
    return buf;
}

void NuProcessColourFilterGen::initResources() {
}

void NuProcessColourFilterGen::destroyResources() {
}

void NuProcessColourFilterGen::initTextureResources(i32 width, i32 height) {
}

void NuProcessColourFilterGen::destroyTextureResources() {
}

void NuProcessColourFilterGen::render() {
    UnkGraphicsRenderTexture *scene = g_unk009cc3bc;
    i32 mode = g_unk029ddd10;
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    Nu3dSetShaders((Unk006d5db0Shaders *)program);
    PCDeviceSetPixelShaderConstantsF(0xa0, constants, 1);
    PCDeviceSetPixelShaderConstantsF(0xa1, constants + 4, 1);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)scene, 2, 2, 1);
    PCGraphicsEffectTextureSetLowNibbles(scene, 0, 2);
    PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)scene, 2, 2);
    BindEffectTexture(scene, 0);
    if (texture != 0) {
        PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, 2, 2, 1);
        PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)texture, 2, 2);
        BindEffectTexture(texture, 1);
    }
    FUN_006cb410(mode);
    FUN_006befb0();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
}

struct NuEdgeAAFilterGen : NuPostFilterGen {
    NuEdgeAAFilterGen();

    virtual ~NuEdgeAAFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program; // 0x08
};

// from lb1 nu2api/nu3d/unk_006d9990.cpp
NuEdgeAAFilterGen::NuEdgeAAFilterGen() {
}

// from lb1 nu2api/nu3d/unk_00702160.cpp
void NuEdgeAAFilterGen::initResources() {
}

// from lb1 nu2api/nu3d/unk_00702160.cpp
void NuEdgeAAFilterGen::destroyResources() {
}
