// nu2api/nu3d/numotionaccumfilter_gen_unk.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d: NuMotionAccumFilterGen (RTTI vtable 0x897cac; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "lb1/nu2api/nucore/common.h"
#include <string.h>
struct nueffecttex_s;

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels, i32 format, i32 usage);

void NuEffectTexDestroy(nueffecttex_s *tex); // releases the effect texture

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

struct NuMotionAccumFilterGen : NuPostFilterGen {
    NuMotionAccumFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    nueffecttex_s *accumulation_texture; // 0x0c
    i32 f10;                             // 0x10
    f32 blend;                           // 0x14
    f32 f18;                             // 0x18
    i32 frames;                          // 0x1c
    i32 mode;                            // 0x20
    i32 current_frame;                   // 0x24
    bool b28;                            // 0x28
    bool b29;                            // 0x29
    f32 FUN_006d8fd0(i32 *out);
    f32 *FUN_006d9040();
};

// FUNCTION: LEGOINDY 0x006d8b30
NuMotionAccumFilterGen::NuMotionAccumFilterGen() {
    f10 = 0;
    blend = 1.0f;
    f18 = 0.0f;
    frames = 1;
    mode = 0;
    current_frame = 0;
    b28 = false;
    b29 = false;
}

// SYNTHETIC: LEGOINDY 0x006d8b60 NuMotionAccumFilterGen::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x006d8b80
void NuMotionAccumFilterGen::initResources() {
}

// FUNCTION: LEGOINDY 0x006d8b90
void NuMotionAccumFilterGen::destroyResources() {
}

// FUNCTION: LEGOINDY 0x006d8ba0
void NuMotionAccumFilterGen::initTextureResources(i32 width, i32 height) {
    accumulation_texture = NuEffectTexCreate2D(width, height, 1, 0x21, 2);
}

// FUNCTION: LEGOINDY 0x006d8bd0
void NuMotionAccumFilterGen::destroyTextureResources() {
    NuEffectTexDestroy(accumulation_texture);
}

f32 NuPowCached(f32 x, f32 y);
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);

extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct UnkGraphicsRenderTexture;
struct PCEffectTexView;
struct Unk006cb4b0Tex;

void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third);

void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first, i32 second);

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);

void FUN_006cb410(i32 mode);

void FUN_006cb4b0(Unk006cb4b0Tex *color, Unk006cb4b0Tex *depth, u32 level);

void FUN_006befb0();
// GLOBAL: LEGOINDY 0x009cc3bc
extern PCEffectTexView *g_unk009cc3bc;
// GLOBAL: LEGOINDY 0x029ddd10
extern i32 g_unk029ddd10;
extern u32 g_unk00b09748[][2];
// GLOBAL: LEGOINDY 0x029ddcc8
extern void *g_nutex_029ddcc8;
// GLOBAL: LEGOINDY 0x029ddccc
extern void *g_nutex_029ddccc;

struct MotionAccumShaders {
    IDirect3DVertexShader9 *vertex;
    IDirect3DPixelShader9 *pixel;
};

// Not paired with a LIJ1 address: the functions here need it.
static inline void MotionAccumSetShaders(MotionAccumShaders *shaders) {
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

// Not paired with a LIJ1 address: the functions here need it.
static inline void MotionAccumBindTexture(PCEffectTexView *texture, u32 stage) {
    if (texture != 0) {
        u32 *t = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)texture);
        if (g_unk00b09748[stage][0] != t[0] || g_unk00b09748[stage][1] != t[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)texture));
        }
    }
    PCGraphicsBindEffectTexture(texture, stage);
}

// By reference: the member is re-read for each call.
// Not paired with a LIJ1 address: the functions here need it.
template <class T> static inline void MotionAccumSetSampling(T *const &texture) {
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, 1, 1, 0);
    PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)texture, 2, 2);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x006d8be0
void NuMotionAccumFilterGen::render() {
    i32 saved = g_unk029ddd10;
    PCEffectTexView *color = g_unk009cc3bc;
    f32 weights[256];
    f32 sum = 0.0f;
    i32 i;
    for (i = 0; i < f10; i++) {
        f32 position = (f32)(i + 1) / f10;
        weights[i] = NuPowCached(position, f18);
        sum += weights[i];
    }
    for (i = 0; i < f10; i++) {
        weights[i] *= 1.0f / sum;
    }
    sum = 0.0f;
    for (i = 0; i < f10; i++) {
        sum += weights[i];
        weights[i] /= sum;
    }
    i32 divisor = frames;
    if (divisor > 1) {
        for (i = 0; i < f10; i++) {
            weights[i] /= divisor;
        }
    }
    if (++current_frame == mode) {
        current_frame = 0;
    }
    MotionAccumSetShaders((MotionAccumShaders *)program);
    f32 params[4];
    params[1] = 0.0f;
    params[2] = 0.0f;
    params[3] = 0.0f;
    params[0] = weights[current_frame / frames];
    PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
    MotionAccumSetSampling(color);
    MotionAccumBindTexture(color, 0);
    MotionAccumSetSampling(accumulation_texture);
    MotionAccumBindTexture((PCEffectTexView *)accumulation_texture, 1);
    FUN_006cb4b0((Unk006cb4b0Tex *)accumulation_texture, 0, 0);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006befb0();
    MotionAccumSetShaders((MotionAccumShaders *)program);
    PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
    MotionAccumSetSampling(color);
    MotionAccumBindTexture((PCEffectTexView *)accumulation_texture, 0);
    MotionAccumSetSampling(accumulation_texture);
    MotionAccumBindTexture((PCEffectTexView *)accumulation_texture, 1);
    FUN_006cb410(saved);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006befb0();
}

// GLOBAL: LEGOINDY 0x00ae05e0
extern f32 g_unk00ae05e0;

// FUNCTION: LEGOINDY 0x006d8fd0
f32 NuMotionAccumFilterGen::FUN_006d8fd0(i32 *out) {
    i32 n = f10;
    if (n == 0 || g_unk00ae05e0 == 0.0f) {
        *out = 1;
        return 0.0f;
    }
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    if (blend < 0.0f) {
        blend = 0.0f;
    }
    f32 r = g_unk00ae05e0 / n;
    *out = current_frame == 0;
    return r;
}

void Unk_006c0e40(i32 *width, i32 *height);
// GLOBAL: LEGOINDY 0x00978b00
static f32 g_unk00978b00 = 0.5f;
// GLOBAL: LEGOINDY 0x02a10630
extern f32 g_unk02a10630[16];

// FUNCTION: LEGOINDY 0x006d9040
f32 *NuMotionAccumFilterGen::FUN_006d9040() {
    if (frames <= 1) {
        return 0;
    }
    f32 t;
    f32 dx = 0.0f;
    f32 dy = 0.0f;
    i32 idx = current_frame % frames;
    i32 n = frames;
    if (n == 1) {
    } else if (frames == 2) {
        switch (current_frame % (frames * 2)) {
            case 0:
                dx = -g_unk00978b00;
                dy = g_unk00978b00;
                break;
            case 1:
                dx = g_unk00978b00;
                dy = -g_unk00978b00;
                break;
            case 2:
                t = -g_unk00978b00;
                dx = t;
                dy = t;
                break;
            case 3: {
                f32 v = g_unk00978b00;
                dx = v;
                dy = v;
            } break;
        }
    } else if (frames == 3) {
        switch (current_frame % (frames * 2)) {
            case 0:
                t = -g_unk00978b00;
                dx = t;
                dy = t;
                break;
            case 1:
                dx = g_unk00978b00;
                dy = -g_unk00978b00;
                break;
            case 2:
                dx = 0.0f;
                dy = g_unk00978b00;
                break;
            case 3:
                dx = -g_unk00978b00;
                dy = g_unk00978b00;
                break;
            case 4: {
                f32 v = g_unk00978b00;
                dx = v;
                dy = v;
            } break;
            case 5:
                dx = 0.0f;
                dy = -g_unk00978b00;
                break;
        }
    } else if (frames == 4) {
        switch (idx) {
            case 0:
                dx = -g_unk00978b00;
                dy = g_unk00978b00;
                break;
            case 1: {
                f32 v = g_unk00978b00;
                dx = v;
                dy = v;
            } break;
            case 2:
                t = -g_unk00978b00;
                dx = t;
                dy = t;
                break;
            case 3:
                dx = g_unk00978b00;
                dy = -g_unk00978b00;
                break;
        }
    } else if (frames == 8) {
        switch (idx) {
            case 0:
                dx = -g_unk00978b00;
                dy = g_unk00978b00;
                break;
            case 1: {
                f32 v = g_unk00978b00;
                dx = v;
                dy = v;
            } break;
            case 2:
                t = -g_unk00978b00;
                dx = t;
                dy = t;
                break;
            case 3:
                dx = g_unk00978b00;
                dy = -g_unk00978b00;
                break;
            case 4:
                dx = g_unk00978b00 * -2.0;
                dy = 0.0f;
                break;
            case 5:
                dx = 0.0f;
                dy = g_unk00978b00 + g_unk00978b00;
                break;
            case 6:
                dx = g_unk00978b00 + g_unk00978b00;
                dy = 0.0f;
                break;
            case 7:
                dx = 0.0f;
                dy = g_unk00978b00 * -2.0;
                break;
        }
    } else if (frames == 16) {
        switch (idx) {
            case 0:
                dx = -g_unk00978b00;
                dy = 0.0f;
                break;
            case 1:
                dx = -g_unk00978b00;
                dy = g_unk00978b00;
                break;
            case 2:
                dx = 0.0f;
                dy = g_unk00978b00;
                break;
            case 3: {
                f32 v = g_unk00978b00;
                dx = v;
                dy = v;
            } break;
            case 4:
                dx = g_unk00978b00;
                dy = 0.0f;
                break;
            case 5:
                dx = g_unk00978b00;
                dy = -g_unk00978b00;
                break;
            case 6:
                dx = 0.0f;
                dy = -g_unk00978b00;
                break;
            case 7:
                t = -g_unk00978b00;
                dx = t;
                dy = t;
                break;
            case 8:
                dx = g_unk00978b00 * -2.0;
                dy = 0.0f;
                break;
            case 9:
                dx = g_unk00978b00 * -2.0;
                dy = g_unk00978b00 + g_unk00978b00;
                break;
            case 10:
                dx = 0.0f;
                dy = g_unk00978b00 + g_unk00978b00;
                break;
            case 11: {
                f32 v = g_unk00978b00 + g_unk00978b00;
                dx = v;
                dy = v;
            } break;
            case 12:
                dx = g_unk00978b00 + g_unk00978b00;
                dy = 0.0f;
                break;
            case 13:
                t = g_unk00978b00;
                dx = g_unk00978b00 + t;
                dy = g_unk00978b00 * -2.0;
                break;
            case 14:
                dx = 0.0f;
                dy = g_unk00978b00 * -2.0;
                break;
            case 15: {
                f32 v = g_unk00978b00 * -2.0;
                dx = v;
                dy = v;
            } break;
        }
    }
    u32 w = 0;
    u32 h = 0;
    Unk_006c0e40((i32 *)&w, (i32 *)&h);
    memset(g_unk02a10630, 0, 0x40);
    g_unk02a10630[0] = 1.0f;
    g_unk02a10630[5] = 1.0f;
    g_unk02a10630[10] = 1.0f;
    g_unk02a10630[15] = 1.0f;
    g_unk02a10630[12] = dx / w;
    g_unk02a10630[13] = dy / h;
    return g_unk02a10630;
}
