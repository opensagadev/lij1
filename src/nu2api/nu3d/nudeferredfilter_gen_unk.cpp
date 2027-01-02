// nu2api/nu3d/nudeferredfilter_gen_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nuapi_unk.h"
struct nueffecttex_s;

void PCGraphicsDestroyRenderTexture(nueffecttex_s *tex); // releases the effect texture
struct nushaderprogram_s;

extern "C" void PCDeviceSetRenderState(i32 state, i32 value); // render state

struct NuPostFilter {
    static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, nushaderprogram_s *program,
                     nueffecttex_s *extra);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
};

extern nushaderprogram_s *g_unk029f3a88; // copy program
extern nushaderprogram_s *g_unk029f3aa4; // blur program

struct NuPostFilterGen {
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

struct Unk006d5db0Shaders {
    void *vertex;
    void *pixel;
};

struct DeferredLightlb1x_708_2f0 {
    i32 type; // 0x00
    char pad04;
    bool b05; // 0x05
    char pad06[0x44 - 6];
    f32 f44, f48, f4c, f50;
    char pad54[0x58 - 0x54];
    f32 f58[16]; // 0x58
    u8 b98;      // 0x98
    char pad99[0x124 - 0x99];
    i32 shadow_count;                   // 0x124
    struct ShadowSet0070d240 **shadows; // 0x128
};

struct NuDeferredFilterGen : NuPostFilterGen {
    NuDeferredFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void resetAll();
    virtual bool isEnabled();
    virtual void template_blurLuminanceMap(); // 9
    void FUN_006dfad0(struct DeferredLightlb1x_708_2f0 *light, bool first, nueffecttex_s *normal, nueffecttex_s *depth);
    void FUN_0070f560(struct DeferredLightlb1x_708_2f0 *light);
    bool FUN_007106c0(nueffecttex_s *normal, nueffecttex_s *depth);
    void FUN_006e0270(nueffecttex_s *colour, nueffecttex_s *normal, nueffecttex_s *depth);

    nueffecttex_s *tex0c; // 0x0c

    union {
        struct {
            nueffecttex_s *i10; // 0x10
            nueffecttex_s *i14;
        };
        struct nueffecttex_s *tex10[2];
    }; // 0x14

    nueffecttex_s *tex18;    // 0x18
    u8 b1c;                  // 0x1c
    nueffecttex_s *tex20[2]; // 0x20
    nueffecttex_s *tex28[2]; // 0x28

    i32 i30; // 0x30

    union { // floats, zeroed as ints in resetAll

        struct {
            f32 f34; // 0x34
            f32 f38; // 0x38
            f32 f3c; // 0x3c
        };

        i32 i34[3];
    };

    DeferredLightlb1x_708_2f0 *light;   // 0x40
    DeferredLightlb1x_708_2f0 **lights; // 0x44
    i32 light_count;                    // 0x48
};

void NuDeferredFilterGen::initResources() {
    resetAll();
}

void NuDeferredFilterGen::destroyResources() {
}

void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, i32 low, i32 high);
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first, i32 second);
void PCGraphicsEffectTextureSetSamplerExtra(nueffecttex_s *tex, i32 value);
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first, i32 second, i32 third);
extern nueffecttex_s *g_unk029ddcf8;
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels, i32 format, i32 usage);
struct GRAPHICS_RENDER_TEXTURE;
i32 PCGraphicsEffectTextureHeight(GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureWidth(GRAPHICS_RENDER_TEXTURE *texture);
i32 NuEffectTexGetLevels(nueffecttex_s *tex);

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void NuDeferredFilterGen::initTextureResources(i32 width, i32 height) {
    for (i32 i = 0; i < 2; i++) {
        PCGraphicsEffectTextureSetLowNibbles(tex20[i], 0, 1);
        PCGraphicsEffectTextureSetWrapFields(tex20[i], 3, 3);
        PCGraphicsEffectTextureSetSamplerExtra(tex20[i], -1);
        PCGraphicsEffectTextureSetFilterFields(tex20[i], 1, 1, 0);
    }
    i32 half = width / 2;
    i32 same = half == width;
    if (!(b1c = same)) {
        tex0c = g_unk029ddcf8;
    } else {
        tex0c = NuEffectTexCreate2D(half, height, 1, 0x21, 2);
    }
    if (nuapi.unkcc != 0) {
        nueffecttex_s *tex = tex0c;
        i32 h = PCGraphicsEffectTextureHeight((GRAPHICS_RENDER_TEXTURE *)tex);
        tex = tex0c;
        i32 w = PCGraphicsEffectTextureWidth((GRAPHICS_RENDER_TEXTURE *)tex);
        i10 = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
    } else {
        i10 = 0;
    }
    i14 = tex0c;
    if (!b1c) {
        tex18 = g_unk029ddcf8;
    } else {
        tex18 = NuEffectTexCreate2D(0x200, 0x200, 4, 0x21, 2);
    }
    program = NuEffectTexGetLevels(tex18) > 4 ? 4 : NuEffectTexGetLevels(tex18);
    if (program == 0) {
        program = 4;
    }
}

void NuDeferredFilterGen::destroyTextureResources() {
    for (i32 i = 0; i < 2; i++) {
        if (tex28[i] != 0) {
            PCGraphicsDestroyRenderTexture(tex28[i]);
            tex28[i] = 0;
        }
        if (tex20[i] != 0) {
            PCGraphicsDestroyRenderTexture(tex20[i]);
            tex20[i] = 0;
        }
    }
    i14 = 0;
    i10 = 0;
}

// from lb1 nu2api/nu3d/nudeferredfilter_gen_unk.cpp
void NuDeferredFilterGen::resetAll() {
    i30 = 0;
    i34[0] = 0;
    i34[1] = 0;
    i34[2] = 0;
    light = 0;
    lights = 0;
    light_count = 0;
}

struct UnkGraphicsRenderTexture;
struct PCEffectTexView;
struct Unklb1x006f4a50Tex;
struct numtx_s;

void FUN_006cb4b0(Unklb1x006f4a50Tex *color, Unklb1x006f4a50Tex *depth, u32 level);
void FUN_006c0d10(u32 flags, u32 colour, f32 depth);
void FUN_006c0e20(char flag);
void FUN_006befb0();
void FUN_006beff0(i32 a, f32 x, f32 y, f32 z, f32 w, bool b);
void FUN_0066a370(i32 a, i32 b, i32 c, i32 d);
void FUN_006de460(char *p, Unk006d5db0Shaders *shaders);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);

extern "C" u32 PCDeviceSamplerInvalidation[][2];
extern numtx_s g_unk0093b890; // identity
extern void *g_nutex_029ddcc8;
extern void *g_nutex_029ddccc;
extern u8 g_unk009cc420;
extern UnkGraphicsRenderTexture *g_unk029dcc0c;
extern Unk006d5db0Shaders *g_unk029f3aac;
extern Unk006d5db0Shaders *g_unk029f3acc;
extern Unk006d5db0Shaders *g_unk029f3ad0;
extern Unk006d5db0Shaders *g_unk029f3ad4;
extern Unk006d5db0Shaders *g_unk029f3ad8;
extern Unk006d5db0Shaders *g_unk029f3adc;
extern Unk006d5db0Shaders *g_unk029f3ae0;

static inline void DeferredResetShaderCache() {
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
}

static inline void DeferredSetOpaqueState() {
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
}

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

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage) {
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if (PCDeviceSamplerInvalidation[stage][0] != sampler_tuple[0] || PCDeviceSamplerInvalidation[stage][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture((PCEffectTexView *)texture, stage);
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void NuDeferredFilterGen::FUN_006dfad0(DeferredLightlb1x_708_2f0 *light, bool first, nueffecttex_s *normal, nueffecttex_s *depth) {
    if (!first) {
        if (i14 == tex0c) {
            i14 = i10;
        } else {
            i14 = tex0c;
        }
    }
    bool use_stencil = b1c && light->type != 0;
    nueffecttex_s *previous = first ? 0 : (i14 == tex0c ? i10 : tex0c);
    FUN_006cb4b0((Unklb1x006f4a50Tex *)i14, (Unklb1x006f4a50Tex *)(use_stencil ? depth : 0), 0);
    if (first) {
        FUN_006c0d10(0x100, 0xff0000, 1.0f);
    } else if (light->type != 0) {
        DeferredSetOpaqueState();
        DeferredResetShaderCache();
        Nu3dSetShaders((Unk006d5db0Shaders *)g_unk029f3a88);
        PCGraphicsEffectTextureSetFilterFields(previous, 1, 1, 0);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)previous, 0);
        FUN_006befb0();
    }
    if (use_stencil) {
        FUN_006c0e20(1);
        PCDeviceSetRenderState(0x16, 1);
        PCDeviceSetRenderState(0xf, 0);
        PCDeviceSetRenderState(0x1b, 0);
        PCDeviceSetRenderState(7, 1);
        PCDeviceSetRenderState(0xe, 0);
        PCDeviceSetRenderState(0x17, 4);
        PCDeviceSetRenderState(0x34, 1);
        PCDeviceSetRenderState(0xb9, 1);
        PCDeviceSetRenderState(0x38, 8);
        PCDeviceSetRenderState(0xbd, 8);
        PCDeviceSetRenderState(0x36, 8);
        PCDeviceSetRenderState(0xbb, 7);
        PCDeviceSetRenderState(0x37, 1);
        PCDeviceSetRenderState(0xbc, 1);
        PCDeviceSetRenderState(0x39, 0xff);
        PCDeviceSetRenderState(0x3a, 0xff);
        PCDeviceSetRenderState(0x3b, 0xff);
        Nu3dSetShaders(g_unk029f3aac);
        FUN_0066a370(0x11, 0, 1, (i32)&g_unk0093b890);
        FUN_006beff0((i32)light->f58, light->f48, light->f50, light->f4c, light->f44, false);
        FUN_006c0e20(0);
    }
    DeferredResetShaderCache();
    Unk006d5db0Shaders *shaders;
    if (light->type == 0) {
        if (first) {
            shaders = g_unk029f3acc;
        } else {
            shaders = g_unk029f3ad8;
        }
    } else if (light->b98) {
        if (first) {
            shaders = g_unk029f3ad4;
        } else {
            shaders = g_unk029f3ae0;
        }
    } else {
        if (first) {
            shaders = g_unk029f3ad0;
        } else {
            shaders = g_unk029f3adc;
        }
    }
    Nu3dSetShaders(shaders);
    PCGraphicsEffectTextureSetFilterFields(depth, 1, 1, 0);
    PCGraphicsEffectTextureSetFilterFields(normal, 1, 1, 0);
    for (i32 i = 0; i < 2; i++) {
        if (tex28[i] != 0) {
            PCGraphicsEffectTextureSetWrapFields(tex28[i], 3, 3);
            PCGraphicsEffectTextureSetSamplerExtra(tex28[i], -1);
        }
        if (tex20[i] != 0) {
            PCGraphicsEffectTextureSetWrapFields(tex20[i], 3, 3);
            PCGraphicsEffectTextureSetSamplerExtra(tex20[i], -1);
        }
    }
    if (previous != 0) {
        PCGraphicsEffectTextureSetWrapFields(previous, 3, 3);
        PCGraphicsEffectTextureSetSamplerExtra(previous, 0);
        PCGraphicsEffectTextureSetFilterFields(previous, 1, 1, 0);
    }
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)depth, 0);
    Nu3dIncludesBindEffectTexture(g_unk029dcc0c, 1);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)normal, 2);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)previous, 3);
    if (g_unk009cc420 != 0) {
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)tex28[0], 4);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)tex28[1], 5);
    } else {
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)tex20[0], 4);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)tex20[1], 5);
    }
    PCGraphicsBindEffectTexture(0, 6);
    PCGraphicsBindEffectTexture(0, 7);
    PCGraphicsBindEffectTexture(0, 8);
    if (light->type == 0) {
        DeferredSetOpaqueState();
        FUN_006de460((char *)light, shaders);
        FUN_006befb0();
    } else {
        if (use_stencil) {
            PCDeviceSetRenderState(0x16, 2);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(7, 0);
            PCDeviceSetRenderState(0x38, 3);
            PCDeviceSetRenderState(0x39, 1);
            PCDeviceSetRenderState(0x37, 2);
            PCDeviceSetRenderState(0x36, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0x3a, 0xff);
            PCDeviceSetRenderState(0x3b, 0xff);
        } else {
            DeferredSetOpaqueState();
        }
        PCDeviceSetRenderState(0x16, 2);
        FUN_006de460((char *)light, shaders);
        FUN_0066a370(0x11, 0, 1, (i32)&g_unk0093b890);
        FUN_006beff0((i32)light->f58, light->f48, light->f50, light->f4c, light->f44, use_stencil);
        PCDeviceSetRenderState(0x16, 1);
        DeferredSetOpaqueState();
        if (use_stencil) {
            PCDeviceSetRenderState(0x34, 0);
            FUN_006cb4b0((Unklb1x006f4a50Tex *)i14, 0, 0);
        }
    }
    for (i32 i = 0; i != 8; i++) {
        PCGraphicsBindEffectTexture(0, i);
    }
}
struct UnkRenderTexFilter;

struct CD3DCoreView {
    void FUN_00523ee0(char a, char b, i32 mode);
};

void NuDeferredFilterGen::template_blurLuminanceMap() {
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    NuPostFilter::copy(tex18, 0, i14, 0, g_unk029f3a88, 0);
    NuPostFilter::blur7x7(tex18, 0, tex18, 1, 2, program - 1, true, 1.0f, g_unk029f3aa4);
}

extern u8 PCDeviceStateCacheEnabled;
extern i32 g_unk009d1f3c;
extern Unk006d5db0Shaders *g_unk029f3ae4;
struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
static void FUN_006e5b80(i32 mode, u32 arg) {
    if (PCDeviceStateCacheEnabled != 0 && g_unk009d1f3c == mode && mode != 10) {
        return;
    }
    PCDeviceSetRenderState(0xce, 0);
    switch (mode) {
        case 0:
        case 15:
            PCDeviceSetRenderState(0x1b, 0);
            break;
        case 1:
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xab, 1);
            PCDeviceSetRenderState(0x13, 5);
            PCDeviceSetRenderState(0x14, 6);
            break;
        case 2:
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xab, 1);
            PCDeviceSetRenderState(0x13, 5);
            PCDeviceSetRenderState(0x14, 2);
            break;
        case 3:
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xab, 3);
            PCDeviceSetRenderState(0x13, 5);
            PCDeviceSetRenderState(0x14, 2);
            break;
        case 10:
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(0xf, 1);
            PCDeviceSetRenderState(0x18, arg);
            PCDeviceSetRenderState(0x19, 7);
            break;
    }
    g_unk009d1f3c = mode;
}

// from lb1 nu2api/nu3d/nudeferredfilter_gen_unk.cpp
void NuDeferredFilterGen::FUN_006e0270(nueffecttex_s *colour, nueffecttex_s *normal, nueffecttex_s *depth) {
    f32 level;
    f32 constants[4];
    nueffecttex_s *texture;

    DeferredSetOpaqueState();
    FUN_006e5b80(1, 0);
    level = 0.0f;
    if (f34 > 0.0f) {
        level = (f32)(program - 1.0);
    }
    Nu3dSetShaders(g_unk029f3ae4);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)depth, 0);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)normal, 2);
    Nu3dIncludesBindEffectTexture(g_unk029dcc0c, 6);
    constants[0] = (f32)(f34 * 0.5);
    constants[1] = level;
    constants[2] = f38;
    constants[3] = f3c;
    PCDeviceSetPixelShaderConstantsF(0xa0, constants, 1);
    if (f34 > 0.0f) {
        PCGraphicsEffectTextureSetFilterFields(tex18, 2, 2, 2);
        i32 lod = (i32)level + 1;
        PCGraphicsEffectTextureSetLowNibbles(tex18, 0, lod);
        texture = tex18;
    } else {
        i32 filter = b1c ? 1 : 2;
        PCGraphicsEffectTextureSetFilterFields(i14, filter, filter, 0);
        texture = i14;
    }
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)texture, 5);
    ((CD3DCoreView *)&g_d3dCoreGrab)->FUN_00523ee0(0, 1, 0);
    FUN_006befb0();
    ((CD3DCoreView *)&g_d3dCoreGrab)->FUN_00523ee0(0, 0, 0);
    PCGraphicsBindEffectTexture(0, 5);
}

struct PCEffectTexView;
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);

struct DeferredItem {
    i32 pad0;
    bool enabled;
};

struct DeferredItemList {
    u8 pad0[0x44 - 0x0];
    struct DeferredItem **items_44;
    i32 count_48;
    DeferredItem **items;
    i32 count;
    void FUN_006e04f0(i32 a, i32 b, i32 c);
    void FUN_lb1x00708c80(i32 a, i32 b, i32 c);
    void FUN_lb1x00708a40(i32 a, i32 b, i32 c);
};

void FUN_006de510(DeferredItem *light, PCEffectTexView *tex6, PCEffectTexView *tex2, PCEffectTexView *tex0);

void DeferredItemList::FUN_006e04f0(i32 a, i32 b, i32 c) {
    i32 i;
    for (i = 0; i != 8; i++) {
        PCGraphicsBindEffectTexture(NULL, i);
    }
    for (i = 0; i != count_48; i++) {
        if (items_44[i]->enabled) {
            FUN_006de510(items_44[i], (PCEffectTexView *)a, (PCEffectTexView *)b, (PCEffectTexView *)c);
        }
    }
}

extern "C" i32 NuFileWrite(i32 file, void *data, i32 size);

i32 NuFileWriteInt(i32 file, i32 value);

__int64 NuFilePos(i32 file);
extern i32 g_unk029e7430;
extern i32 g_unk029f2328[];

struct DeferredFilterView {
    u8 pad0[0x8 - 0x0];
    i32 program; // 0x08
    u8 padc[0x14 - 0xc];
    UnkRenderTexFilter *filter14; // 0x14
    u8 pad18[0x1c - 0x18];
    char b1c; // 0x1c
    u8 pad1d[0x34 - 0x1d];
    f32 f34; // 0x34
    f32 f38; // 0x38
    f32 f3c; // 0x3c
};

static __declspec(noinline) u32 Unk_006e0550(u32 value, u32 align) {
    return (value + align - 1) & ~(align - 1);
}

// Keeps Unk_006e0550 alive and static: its callers are not known.
u32 Unk_InlineUser_006e0550(u32 value, u32 align) {
    return Unk_006e0550(value, align);
}

void Unk_00585b90(i32 id);
extern i32 g_unk029f51d4;

void FUN_006e0560(void) {
    Unk_00585b90(g_unk029f51d4);
}

static i32 NuFileWriteBlockHeader(i32 file, void *data, void *data2) {
    NuFileWrite(file, data, 4);
    g_unk029f2328[g_unk029e7430] = NuFilePos(file);
    g_unk029e7430++;
    NuFileWriteInt(file, 0);
    if (data2 != 0) {
        NuFileWrite(file, data2, 4);
    }
    return g_unk029e7430 - 1;
}

u32 NuFileWriteUnsignedInt(i32 file, u32 value);

static i32 FUN_006e05c0(i32 file, const char *tag, u32 size, u32 *extra) {
    char buf[12];
    *(u32 *)buf = *(const u32 *)tag;
    *(u32 *)(buf + 4) = size;
    if (extra) {
        *(u32 *)(buf + 8) = *extra;
    }
    NuFileWrite(file, buf, 4);
    NuFileWriteUnsignedInt(file, *(u32 *)(buf + 4));
    if (extra) {
        NuFileWrite(file, buf + 8, 4);
    }
    return g_unk029e7430;
}

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

static void NuFileEndBlock(i32 file) {
    g_unk029e7430--;
    i32 start = g_unk029f2328[g_unk029e7430];
    i32 end = NuFilePos(file);
    NuFileSeek(file, start, 0);
    NuFileWriteInt(file, end - start - 4);
    NuFileSeek(file, end, 0);
}

i32 NuFileWriteUnsignedShort(i32 file, u16 value);

struct Unk708e10Data {
    u32 a, b, c;
    u16 d, e;
    u32 f, g, h, i, j, k;
};

static void Unk_WriteHeader(i32 file, Unk708e10Data *s) {
    NuFileWriteUnsignedInt(file, s->a);
    NuFileWriteUnsignedInt(file, s->b);
    NuFileWriteUnsignedInt(file, s->c);
    NuFileWriteUnsignedShort(file, s->d);
    NuFileWriteUnsignedShort(file, s->e);
    NuFileWriteUnsignedInt(file, s->f);
    NuFileWriteUnsignedInt(file, s->g);
    NuFileWriteUnsignedInt(file, s->h);
    NuFileWriteUnsignedInt(file, s->i);
    NuFileWriteUnsignedInt(file, s->j);
    NuFileWriteUnsignedInt(file, s->k);
}

static void FUN_006e0700(i32 file, u32 *values) {
    NuFileWriteInt(file, values[0]);
    NuFileWriteInt(file, values[1]);
    NuFileWriteInt(file, values[2]);
    NuFileWriteInt(file, values[3]);
}

static void FUN_006e0730(i32 file, u32 *header) {
    NuFileWriteInt(file, header[0]);
    NuFileWriteInt(file, header[1]);
    NuFileWriteInt(file, header[2]);
    NuFileWriteInt(file, header[3]);
    NuFileWriteInt(file, header[4]);
    NuFileWriteInt(file, header[5]);
    NuFileWriteInt(file, header[6]);
    NuFileWriteInt(file, header[7]);
    NuFileWriteInt(file, header[8]);
    NuFileWriteInt(file, header[9]);
    NuFileWriteInt(file, header[10]);
    NuFileWriteInt(file, header[11]);
    NuFileWriteInt(file, header[12]);
    NuFileWriteInt(file, header[13]);
}

i32 NuFileWriteShort(i32 file, i16 value);

struct Unk708f60Data {
    i32 i[12];
    u16 left, top, right, bottom;
};

static void Unk_WriteBody(i32 file, Unk708f60Data *d) {
    NuFileWriteInt(file, d->i[0]);
    NuFileWriteInt(file, d->i[1]);
    NuFileWriteInt(file, d->i[2]);
    NuFileWriteInt(file, d->i[3]);
    NuFileWriteInt(file, d->i[4]);
    NuFileWriteInt(file, d->i[5]);
    NuFileWriteInt(file, d->i[6]);
    NuFileWriteInt(file, d->i[7]);
    NuFileWriteInt(file, d->i[8]);
    NuFileWriteInt(file, d->i[9]);
    NuFileWriteInt(file, d->i[10]);
    NuFileWriteInt(file, d->i[11]);
    NuFileWriteShort(file, d->left);
    NuFileWriteShort(file, d->top);
    NuFileWriteShort(file, d->right);
    NuFileWriteShort(file, d->bottom);
}

extern i32 g_unk029f3b04;
extern i32 g_unk029f3b08;

static __declspec(noinline) void Unk_006e0880(i32 file, i32 *value) {
    NuFileWriteInt(file, *value);
}

// Keeps Unk_006e0880 alive and static: its callers are not known.
void Unk_InlineUser_006e0880(i32 file, i32 *value) {
    Unk_006e0880(file, value);
}

extern "C" int NuStrCpy(char *dst, const char *src);
extern i32 g_unk009737d8;
extern char g_unk009737e0[];
extern i32 g_unk029f3afc;
extern i32 g_unk029f3b00;
extern i32 g_unk029f3b0c;

void Unk_006e0890(const char *name, i32 a, i32 unused1, i32 unused2, i32 b, i32 c, i32 d) {
    NuStrCpy(g_unk009737e0, name);
    g_unk009737d8 = a;
    g_unk029f3b0c = b;
    g_unk029f3afc = c;
    g_unk029f3b00 = d;
}

void Unk_006e08d0(i32 width, i32 height) {
    g_unk029f3b04 = width;
    g_unk029f3b08 = height;
}

#include <stdio.h>

extern "C" void *NuAlloc(i32 size, const char *file, i32 line);

extern "C" void NuFree(void *ptr, const char *file, i32 line);

extern "C" i32 NuFileOpen(char *path, i32 mode);

extern "C" void NuFileClose(i32 file);

extern "C" void NuFileGetAppDirectory(char *dest);

struct numoviegrabinfo_s {
    i32 width;    // 0x00
    i32 height;   // 0x04
    i32 bpp;      // 0x08
    void *buffer; // 0x0c
    i32 pad10;    // 0x10
    i32 pad14;    // 0x14
    i32 flags;    // 0x18: 0x5a when compressing
    i32 size;     // 0x1c: compressed size of the last frame
};

void FUN_006d08f0(struct Unk6d08f0Obj *obj);

i32 NuMovieGrabAttachFrameBuffer(numoviegrabinfo_s *info);

void NuMovieGrabDetachFrameBuffer(numoviegrabinfo_s *info);

i32 NuMovieGrabGetFrame(numoviegrabinfo_s *info);
extern numoviegrabinfo_s g_unk029f23c8;
static i32 g_unk029f231c = 0;
extern i32 g_unk029f3b10;
extern i32 g_unk029f3b14;
static i32 g_unk029f3af8;
extern i32 g_unk009737d0;
extern i32 g_unk009737d4;
extern i32 g_unk009737dc;
extern u32 g_unk009737cc;
static i32 g_unk029e4bb0;
static i32 g_unk029e0a08;
static i32 g_unk029e0a0c;
static i32 g_unk029ef2f0;
static i32 g_unk029f24a8;
static u32 *g_unk029ef278;
static u32 *g_unk029ee76c;

extern "C" i32 NuMovieGrabBegin(void) {
    char path[0x100];
    char app_dir[0x100];
    char message[0x400];
    Unk708e10Data hdr;
    u32 avih[14];
    u32 strh[14];
    u32 dmlh;
    i32 file;

    if (g_unk029f231c != 0) {
        return 0;
    }
    g_unk029f23c8.bpp = (g_unk029f3afc != 0) + 3;
    g_unk029f23c8.width = g_unk029f3b04;
    g_unk029f23c8.height = g_unk029f3b08;
    g_unk029f23c8.flags = g_unk029f3b14 != 0 ? 0x5a : 0;
    if (NuMovieGrabAttachFrameBuffer(&g_unk029f23c8) == 0) {
        return 0;
    }
    g_unk009737d0 = g_unk029f23c8.width;
    g_unk009737d4 = g_unk029f23c8.height;
    g_unk009737cc = 0x7ffff800u / (u32)(g_unk029f23c8.height * g_unk029f23c8.width * 3);
    g_unk029e7430 = 0;
    g_unk029e4bb0 = 0;
    g_unk029e0a08 = 0;
    NuFileGetAppDirectory(app_dir);
    if (g_unk029f3afc != 0) {
        i32 frame = g_unk029e4bb0 + g_unk029f3b00;
        sprintf(path, "%s_%05d.tga", g_unk009737e0, frame);
    } else {
        sprintf(path, "%s_%03d.avi", g_unk009737e0, g_unk029f3af8);
        if (g_unk029f3b0c == 0) {
            do {
                i32 existing = NuFileOpen(path, 0);
                if (existing == 0) {
                    goto opened;
                }
                NuFileClose(existing);
                g_unk029f3af8++;
                sprintf(path, "%s_%03d.avi", g_unk009737e0, g_unk029f3af8);
            } while (g_unk029f3b0c == 0);
        }
        g_unk029f3b0c = 0;
    }
opened:
    file = NuFileOpen(path, 1);
    g_unk029f231c = file;
    if (file != 0) {
        if (g_unk029f3afc != 0) {
            NuFileClose(file);
            g_unk029f231c = 0;
            return 1;
        }
        g_unk029ef278 = (u32 *)NuAlloc(0x46500, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x193);
        g_unk029ee76c = (u32 *)NuAlloc(0x46500, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x194);
        NuFileWriteBlockHeader(file, (void *)"RIFF", (void *)"AVI ");
        NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"hdrl");
        NuFileWriteBlockHeader(file, (void *)"avih", 0);
        g_unk029ef2f0 = NuFilePos(file);
        NuFileWrite(file, avih, 0x38);
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"strl");
        NuFileWriteBlockHeader(file, (void *)"strh", 0);
        g_unk029f24a8 = NuFilePos(file);
        NuFileWrite(file, strh, 0x38);
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"strf", 0);
        hdr.a = 0x28;
        hdr.b = g_unk009737d0;
        hdr.c = g_unk009737d4;
        hdr.d = 1;
        hdr.e = 0x18;
        hdr.f = g_unk029f3b14 != 0 ? 0x47504a4d : 0;
        hdr.g = g_unk009737d4 * g_unk009737d0 * 3;
        hdr.h = g_unk029f3b14 == 0;
        hdr.i = hdr.h;
        hdr.j = 0;
        hdr.k = 0;
        Unk_WriteHeader(file, &hdr);
        NuFileEndBlock(file);
        NuFileEndBlock(file);
        if (g_unk029f3b14 != 0) {
            NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"odml");
            NuFileWriteBlockHeader(file, (void *)"dmlh", 0);
            g_unk029e0a0c = NuFilePos(file);
            NuFileWrite(file, &dmlh, 4);
            NuFileEndBlock(file);
            NuFileEndBlock(file);
        }
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"JUNK", 0);
        i32 pos = NuFilePos(file);
        if (pos < 0x7f4) {
            NuFileWrite(file, g_unk029ef278, 0x7f4 - pos);
        }
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"movi");
        return 1;
    }
    sprintf_s(message, 0x400, "Failed to write TGA to path %s!", path);
    NuMovieGrabDetachFrameBuffer(&g_unk029f23c8);
    return 0;
}

void FUN_006e0dc0(void) {
    u32 avih[14];
    Unk708f60Data strh;
    i32 file;
    i32 i;
    u32 entry[4];

    if (g_unk029f231c == 0) {
        return;
    }
    NuMovieGrabDetachFrameBuffer(&g_unk029f23c8);
    NuFileEndBlock(g_unk029f231c);
    file = g_unk029f231c;
    if (g_unk029f3b14 != 0) {
        NuFileWriteBlockHeader(file, (void *)"idx1", 0);
        for (i = 0; i < g_unk029e4bb0; i++) {
            entry[0] = 0x62643030;
            entry[1] = 0x10;
            entry[2] = g_unk029ef278[i];
            entry[3] = g_unk029ee76c[i];
            FUN_006e0700(g_unk029f231c, entry);
        }
        NuFileEndBlock(g_unk029f231c);
    } else {
        entry[0] = 0x62643030;
        entry[1] = 0x10;
        entry[3] = g_unk009737d0 * g_unk009737d4 * 3;
        NuFileWriteBlockHeader(file, (void *)"idx1", 0);
        for (i = 0; i < g_unk029e4bb0; i++) {
            entry[2] = g_unk029ef278[i];
            FUN_006e0700(g_unk029f231c, entry);
        }
        NuFileEndBlock(g_unk029f231c);
    }
    NuFileEndBlock(g_unk029f231c);
    NuFileSeek(g_unk029f231c, g_unk029ef2f0, 0);
    avih[0] = g_unk009737dc * 1000000 / g_unk009737d8;
    avih[1] = g_unk009737d8 * g_unk009737d4 * g_unk009737d0 * 3 / g_unk009737dc;
    avih[2] = 0;
    avih[3] = g_unk029f3b14 != 0 ? 0x1f : 0x810;
    avih[4] = g_unk029e4bb0;
    avih[5] = 0;
    avih[6] = 1;
    avih[7] = g_unk029f3b14 != 0 ? 0 : g_unk009737d4 * g_unk009737d0 * 4;
    avih[8] = g_unk009737d0;
    avih[9] = g_unk009737d4;
    avih[10] = 0;
    avih[11] = 0;
    avih[12] = 0;
    avih[13] = 0;
    FUN_006e0730(g_unk029f231c, avih);
    NuFileSeek(g_unk029f231c, g_unk029f24a8, 0);
    strh.i[0] = 0x73646976;
    strh.i[1] = g_unk029f3b14 != 0 ? 0x67706a6d : 0x20424944;
    strh.i[2] = 0;
    strh.i[3] = 0;
    strh.i[4] = 0;
    strh.i[5] = g_unk009737dc;
    strh.i[6] = g_unk009737d8;
    strh.i[7] = 0;
    strh.i[8] = g_unk029e4bb0;
    strh.i[9] = g_unk009737d4 * g_unk009737d0 * 4;
    strh.i[10] = 1;
    strh.i[11] = 0;
    strh.left = 0;
    strh.top = 0;
    strh.right = g_unk009737d0;
    strh.bottom = g_unk009737d4;
    Unk_WriteBody(g_unk029f231c, &strh);
    if (g_unk029f3b14 != 0) {
        NuFileSeek(g_unk029f231c, g_unk029e0a0c, 0);
        NuFileWriteInt(g_unk029f231c, g_unk029e4bb0);
    }
    NuFree(g_unk029ef278, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x23f);
    NuFree(g_unk029ee76c, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x240);
    NuFileClose(g_unk029f231c);
    g_unk029f231c = 0;
    g_unk029f3b14 = 0;
}

extern "C" i32 NuMovieGrabFrame(void) {
    char path[0x100];
    char app_dir[0x100];
    i32 zero; // every zero TGA header field is written from here
    u8 image_type;
    u8 bits_per_pixel;
    i32 alpha_image_type;
    i32 file;
    i32 count;
    i32 i;

    if (g_unk029f3afc != 0) {
        if (g_unk029f3b10 != 0) {
            if (g_unk029f3afc == 1) {
                if (NuMovieGrabBegin() == 0) {
                    g_unk029f3b10 = 0;
                    return 0;
                }
                g_unk029f3afc = 2;
            }
            NuMovieGrabGetFrame(&g_unk029f23c8);
            NuFileGetAppDirectory(app_dir);
            sprintf(path, "%s_%05d.tga", g_unk009737e0, g_unk029e4bb0 + g_unk029f3b00);
            file = NuFileOpen(path, 1);
            if (file == 0) {
                return 0;
            }
            zero = 0;
            image_type = 2;
            bits_per_pixel = 0x20;
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &image_type, 1);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &g_unk009737d0, 2);
            NuFileWrite(file, &g_unk009737d4, 2);
            NuFileWrite(file, &bits_per_pixel, 1);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, g_unk029f23c8.buffer, g_unk029f23c8.bpp * g_unk009737d4 * g_unk009737d0);
            NuFileClose(file);
            sprintf(path, "%s_alpha_%05d.tga", g_unk009737e0, g_unk029e4bb0 + g_unk029f3b00);
            file = NuFileOpen(path, 1);
            if (file == 0) {
                return 0;
            }
            zero = 0;
            alpha_image_type = 2;
            bits_per_pixel = 0x20;
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &alpha_image_type, 1);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &g_unk009737d0, 2);
            NuFileWrite(file, &g_unk009737d4, 2);
            NuFileWrite(file, &bits_per_pixel, 1);
            NuFileWrite(file, &zero, 1);
            count = g_unk009737d4 * g_unk009737d0;
            if (g_unk029f23c8.bpp == 4) {
                for (i = 0; i < count; i++) {
                    ((u8 *)g_unk029f23c8.buffer)[g_unk029f23c8.bpp * i] = ((u8 *)g_unk029f23c8.buffer)[g_unk029f23c8.bpp * i + 3];
                    ((u8 *)g_unk029f23c8.buffer)[g_unk029f23c8.bpp * i + 1] = ((u8 *)g_unk029f23c8.buffer)[g_unk029f23c8.bpp * i + 3];
                    ((u8 *)g_unk029f23c8.buffer)[g_unk029f23c8.bpp * i + 2] = ((u8 *)g_unk029f23c8.buffer)[g_unk029f23c8.bpp * i + 3];
                }
            }
            NuFileWrite(file, g_unk029f23c8.buffer, g_unk029f23c8.bpp * g_unk009737d4 * g_unk009737d0);
            NuFileClose(file);
            g_unk029e4bb0++;
        } else if (g_unk029f3afc == 2) {
            g_unk029f3afc = 1;
        }
        return 1;
    }
    if (g_unk029f231c == 0 && g_unk029f3b10 != 0) {
        NuMovieGrabBegin();
    }
    if (g_unk029f231c != 0) {
        if (g_unk029f3b10 == 0) {
            FUN_006e0dc0();
            return 0;
        }
        if ((u32)g_unk029e4bb0 >= g_unk009737cc) {
            FUN_006e0dc0();
            NuMovieGrabBegin();
        }
        if (g_unk029f3b14 != 0) {
            NuMovieGrabGetFrame(&g_unk029f23c8);
            if (g_unk029f23c8.size % 2 != 0) {
                g_unk029f23c8.size++;
            }
            g_unk029ef278[g_unk029e4bb0] = NuFilePos(g_unk029f231c) - g_unk029f2328[g_unk029e7430 - 1] - 4;
            g_unk029ee76c[g_unk029e4bb0] = g_unk029f23c8.size;
            FUN_006e05c0(g_unk029f231c, "00dc", g_unk029f23c8.size, 0);
            NuFileWrite(g_unk029f231c, (char *)g_unk029f23c8.buffer + g_unk029f23c8.width * g_unk029f23c8.height * 3, g_unk029f23c8.size);
            g_unk029e4bb0++;
            return 1;
        }
        g_unk029ef278[g_unk029e4bb0] = NuFilePos(g_unk029f231c) - g_unk029f2328[g_unk029e7430 - 1] - 4;
        NuMovieGrabGetFrame(&g_unk029f23c8);
        u32 size = g_unk009737d4 * g_unk009737d0 * 3;
        FUN_006e05c0(g_unk029f231c, "00db", size, 0);
        NuFileWrite(g_unk029f231c, g_unk029f23c8.buffer, g_unk009737d4 * g_unk009737d0 * 3);
        g_unk029e4bb0++;
        return 1;
    }
    if (g_unk029f3b10 != 0) {
        NuMovieGrabBegin();
    }
    return 0;
}

void Unk_006e1730(i32 value) {
    g_unk029f3b10 = value;
}

void Unk_006e1740(i32 value) {
    g_unk029f3b10 = value;
    if (value != 0) {
        g_unk029f3b14 = 1;
    }
}

void Unk_006e1760(Unk6d08f0Obj *obj) {
    FUN_006d08f0(obj);
}

extern i32 g_unk009738ec;
extern i32 g_unk009738f0;
extern i32 g_unk009738f4;
extern i32 g_unk009738f8;
extern i32 g_unk009738e0;

void Unk_006e1770(i32 value) {
    g_unk009738e0 = value;
    g_unk009738ec = 1;
    g_unk009738f0 = 1;
    g_unk009738f8 = g_unk009738f4 = value != 0;
}

extern i32 g_nuInstSurfGeomUnk009738e4;

// from lb1 nu2api/nu3d/nudeferredfilter_gen_unk.cpp
void Unk_006e17a0(i32 value) {
    g_nuInstSurfGeomUnk009738e4 = value;
}

extern i32 g_unk009738e0;

// from lb1 nu2api/nu3d/nudeferredfilter_gen_unk.cpp
i32 Unk_006e17b0(void) {
    return g_unk009738e0;
}

extern i32 g_nuInstSurfGeomUnk009738e4;

// from lb1 nu2api/nu3d/nuinstsurfgeom_gen.cpp
i32 NuInstSurfGeom_GetUnk009a2464(void) {
    return g_nuInstSurfGeomUnk009738e4;
}

extern i32 g_nuInstSurfGeomUnk029f3b18;
i32 FUN_006ca930(void);

// from lb1 nu2api/nu3d/nuinstsurfgeom_gen.cpp
void Unk_006e17d0(void) {
    g_nuInstSurfGeomUnk029f3b18 = FUN_006ca930();
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
bool NuDeferredFilterGen::FUN_007106c0(nueffecttex_s *normal, nueffecttex_s *depth) {
    i32 i;
    i32 total;
    i32 drawn;
    for (i = 0; i != 16; i++) {
        PCDeviceSamplerInvalidation[i][0] = 0xffffffff;
        PCDeviceSamplerInvalidation[i][1] = 0xffffffff;
    }
    total = 0;
    if (light != 0) {
        total = 1;
    }
    for (i = 0; i != light_count; i++) {
        if (lights[i]->b05) {
            total++;
        }
    }
    i14 = total % 2 ? tex0c : i10;
    drawn = 0;
    if (light != 0) {
        FUN_0070f560(light);
        FUN_006dfad0(light, true, normal, depth);
        drawn = 1;
    }
    for (i = 0; i != light_count; i++) {
        if (lights[i]->b05) {
            FUN_0070f560(lights[i]);
            FUN_006dfad0(lights[i], drawn == 0, normal, depth);
            drawn++;
        }
    }
    if (drawn != 0 && f34 > 0.0f) {
        template_blurLuminanceMap();
    }
    return drawn > 0;
}

void FUN_006cb410(i32 mode);
void Unk_006c0e40(i32 *width, i32 *height);
extern i32 g_unk029ddd10;
extern nueffecttex_s *g_unk009cc3bc;
extern nueffecttex_s *g_unk009cc3c0;
extern nueffecttex_s *g_unk009cc3c4;
extern nueffecttex_s *g_unk009cc3c8;
extern nueffecttex_s *g_unk009cc3f8;

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void NuDeferredFilterGen::render() {
    nueffecttex_s *scene = g_unk009cc3bc;
    i32 mode = g_unk029ddd10;
    nueffecttex_s *colour = g_unk009cc3c4;
    nueffecttex_s *normal = g_unk009cc3c0;
    nueffecttex_s *depth = g_unk009cc3f8 != 0 ? g_unk009cc3f8 : g_unk009cc3c8;
    i32 width;
    i32 height;
    i32 filter;

    FUN_006c0d10(0x800, 0, 1.0f);
    bool lit = FUN_007106c0(normal, depth);
    FUN_006cb410(mode);
    if (mode == 3) {
        Nu3dSetShaders((Unk006d5db0Shaders *)g_unk029f3a88);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)scene, 0);
        FUN_006befb0();
    }
    width = 0;
    height = 0;
    Unk_006c0e40(&width, &height);
    i32 colour_width = PCGraphicsEffectTextureWidth((GRAPHICS_RENDER_TEXTURE *)colour);
    if (colour_width == width && PCGraphicsEffectTextureHeight((GRAPHICS_RENDER_TEXTURE *)colour) == height) {
        filter = 1;
    } else {
        filter = 2;
    }
    PCGraphicsEffectTextureSetFilterFields(normal, 1, 1, 0);
    PCGraphicsEffectTextureSetFilterFields(colour, filter, filter, 0);
    PCGraphicsEffectTextureSetFilterFields(depth, 1, 1, 0);
    ((DeferredItemList *)this)->FUN_006e04f0((i32)colour, (i32)normal, (i32)depth);
    if (lit) {
        FUN_006e0270(colour, normal, depth);
    }
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 2);
    PCGraphicsBindEffectTexture(0, 6);
    DeferredSetOpaqueState();
}

#include "lb1/nu2api/numath/numtx.h"

extern NUMTX PcGeometryViewMatrix;
extern NUMTX PcGeometryProjectionMatrix;
struct ShaderPair;
struct ShadowSet0070d240;
void NuShaderManagerBindShader(ShaderPair *shader);
void PcUpdateGeometryCameraOrigin(numtx_s *view, numtx_s *projection);
void FUN_0070d240(ShadowSet0070d240 *set);

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void NuDeferredFilterGen::FUN_0070f560(DeferredLightlb1x_708_2f0 *light) {
    NUMTX view = PcGeometryViewMatrix;
    NUMTX projection = PcGeometryProjectionMatrix;
    DeferredResetShaderCache();
    NuShaderManagerBindShader(0);
    for (i32 i = 0; i < light->shadow_count; i++) {
        FUN_006cb4b0((Unklb1x006f4a50Tex *)tex28[i], (Unklb1x006f4a50Tex *)tex20[i], 0);
        FUN_006c0d10(0x300, 0xffffffff, 1.0f);
        PCDeviceSetRenderState(0x16, 1);
        PCDeviceSetRenderState(0xf, 1);
        PCDeviceSetRenderState(0x1b, 1);
        PCDeviceSetRenderState(7, 1);
        PCDeviceSetRenderState(0x17, 4);
        FUN_0070d240(light->shadows[i]);
    }
    PcUpdateGeometryCameraOrigin(&view, &projection);
}

u32 g_unk009737cc = 1200;
i32 g_unk009737d0 = 720;
i32 g_unk009737d4 = 480;
i32 g_unk009737d8 = 30;
i32 g_unk009737dc = 1;
char g_unk009737e0[256] = "moviegrab";
i32 g_unk009738e0 = 1;
i32 g_nuInstSurfGeomUnk009738e4 = 1;
i32 g_unk009738e8 = 1;
i32 g_unk009738ec = 1;
i32 g_unk009738f0 = 1;
i32 g_unk009738f4 = 1;
i32 g_unk009738f8 = 1;
