// nu2api/nu3d/unk_00673d10.cpp: ported from lb1.
// nu2api/nu3d, file unknown: HLSLShaderBuilder (RTTI vtable 0x86f85c; Mac
// HLSLShaderBuilder::*), buildHeader overloads.

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nucore/numem.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct ShaderMtlVertexBits {
    u32 unk0 : 8;
    u32 has_diffuse : 1;
    u32 unk9 : 7;
    u32 skin_a : 1;
    u32 skin_b : 1;
    u32 raw : 1;
    u32 group : 1;
    u32 unk20 : 2;
    u32 skin_alt : 1;
    u32 unk23 : 1;
    u32 water : 1;
    u32 plant : 1;
    u32 unk26 : 2;
    u32 fast_blend : 1;
    u32 unk29 : 3;
};

struct ShaderMtlLayerBits {
    u32 normal_map : 1;
    u32 parallax_map : 1;
    u32 fresnel : 1;
    u32 phong : 1;
    u32 aniso : 1;
    u32 envmap_cube : 1;
    u32 unk6 : 3;
    u32 water : 1;
    u32 refraction : 1;
    u32 unk11 : 2;
    u32 vertex_fetch : 1;
    u32 vtf_normal : 1;
    u32 shinemap : 1;
    u32 unk16 : 1;
    u32 gooch : 1;
    u32 car_paint : 1;
    u32 diffuse_env : 1;
    u32 reflectivity2 : 1;
    u32 dapple : 1;
    u32 wind : 1;
    u32 unk23 : 2;
    u32 aniso_flip : 1;
    u32 lightmapped : 1;
    u32 unk27 : 1;
    u32 fractal : 1;
    u32 refracted_glass : 1;
    u32 lego : 1;
    u32 prelight_fx : 1;
};

struct ShaderMtlSelectorBits {
    u32 plant_wind : 1;
    u32 wind_only : 1;
    u32 lightmap_smooth : 1;
    u32 diffuse_env_specular : 1;
    u32 diffuse_env_fresnel : 1;
    u32 smooth_specular : 1;
    u32 modulate_ambient : 1;
    u32 fractal_bump : 1;
    u32 dont_receive_shadow : 1;
    u32 fresnel_edge_alpha : 1;
    u32 fresnel_centre_alpha : 1;
    u32 swizzle_normal_maps : 1;
    u32 fresnel_fin_alpha : 1;
    u32 unk13 : 4;
    u32 flip_parallax : 1;
    u32 lightmap_uv_set : 2;
    u32 unk20 : 12;
};

struct ShaderMtlFilterDesc {
    u8 pad0[0x4];
    i32 diffuse_tids[4]; // 0x4
    u8 pad14[0x34 - 0x14];
    i32 lightmap_tids[2]; // 0x34
    u8 pad3c[0x44 - 0x3c];
    u8 blend_ops[3]; // 0x44
    u8 pad47;
    i32 specular_tid; // 0x48
    u8 pad4c[0x90 - 0x4c];
    f32 fresnel; // 0x90
    u8 pad94[0xa8 - 0x94];
    u8 lightmap_uv;        // 0xa8, one-based
    u8 sampler_indices[6]; // 0xa9, one-based
    u8 padaf[0x13c - 0xaf];

    union { // 0x13c
        u32 vertex_flags;
        ShaderMtlVertexBits vertex;
    };

    u8 pad140[0x1b4 - 0x140];
    u8 shadow_layers : 4; // 0x1b4
    u8 point_lights : 3;
    u8 spot_lights : 1;
    u8 pad1b5[0x1b8 - 0x1b5];

    union { // 0x1b8
        u32 layer_flags;
        ShaderMtlLayerBits layer;
    };

    ShaderMtlSelectorBits selector; // 0x1bc
    u8 pad1c0[0x1e4 - 0x1c0];
    i32 extra_texture;       // 0x1e4
    i32 environment_texture; // 0x1e8
};

struct ShaderMtlFilterMtl {
    u8 pad0[0x40];
    u32 attributes; // 0x40
};

struct ShaderMtlFilterView {
    ShaderMtlFilterDesc *descriptor; // 0x0
    ShaderMtlFilterMtl *material;    // 0x4
    i32 profile;                     // 0x8
    u8 flags;                        // 0xc
    u8 padd[0x10 - 0xd];
    u8 variant10;     // 0x10
    u8 unk11;         // 0x11
    u8 normal_path;   // 0x12
    u8 motion_path;   // 0x13
    u8 depth_path;    // 0x14
    u8 deferred_path; // 0x15
    u8 variant16;     // 0x16
    u8 blended_path;  // 0x17
    i8 target_count;  // 0x18
    u8 pad19[3];
    i32 parameter; // 0x1c
    bool LacksVariantAndLayerFlag12() const;

    u8 HasAniso() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.aniso;
    }

    u8 HasEnvmapCube() const {
        return variant10 != 0 ? 0 : descriptor->layer.envmap_cube;
    }

    u8 HasShinemap() const {
        return variant10 != 0 ? 0 : descriptor->layer.shinemap;
    }

    u8 HasWater() const {
        return variant10 != 0 ? 0 : descriptor->layer.water;
    }

    u8 HasVertexFetch() const {
        return variant10 != 0 ? 0 : descriptor->layer.vertex_fetch;
    }

    u8 HasVtfNormal() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.vtf_normal;
    }

    u8 HasGooch() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.gooch;
    }

    u8 HasCarPaint() const {
        return variant10 != 0 ? 0 : descriptor->layer.car_paint;
    }

    u8 HasDiffuseEnv() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.diffuse_env;
    }

    // Always false on PC (0x69a1f0, 0x69a2c0).
    bool HasNoExtraLayer() const {
        return false;
    }

    bool HasNoExtraLighting() const {
        return false;
    }

    u8 HasDapple() const {
        return variant10 != 0 ? 0 : descriptor->layer.dapple;
    }

    u8 HasFractal() const {
        return variant10 != 0 ? 0 : descriptor->layer.fractal;
    }

    u8 HasLego() const {
        return variant10 != 0 ? 0 : descriptor->layer.lego;
    }

    u8 HasPrelightFx() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.prelight_fx;
    }

    u8 HasDiffuseEnvFresnel() const {
        return variant10 != 0 ? 0 : descriptor->selector.diffuse_env_fresnel;
    }

    u8 HasSmoothSpecular() const {
        return variant10 != 0 ? 0 : descriptor->selector.smooth_specular;
    }

    u8 ModulatesAmbient() const {
        return variant10 != 0 ? 0 : descriptor->selector.modulate_ambient;
    }

    u8 HasFractalBump() const {
        return variant10 != 0 ? 0 : descriptor->selector.fractal_bump;
    }

    u8 HasFresnelEdgeAlpha() const {
        return variant10 != 0 ? 0 : descriptor->selector.fresnel_edge_alpha;
    }

    u8 HasFresnelCentreAlpha() const {
        return variant10 != 0 ? 0 : descriptor->selector.fresnel_centre_alpha;
    }

    u8 HasFresnelFinAlpha() const {
        return variant10 != 0 ? 0 : descriptor->selector.fresnel_fin_alpha;
    }

    u8 FlipsParallax() const {
        return variant10 != 0 ? 0 : descriptor->selector.flip_parallax;
    }

    u32 GetPointLightCount() const {
        return variant10 != 0 ? 0 : descriptor->point_lights;
    }

    u32 GetSpotLightCount() const {
        return variant10 != 0 ? 0 : descriptor->spot_lights;
    }

    u8 HasFresnel() const {
        if (variant10 == 0 && descriptor->layer.fresnel) {
            return descriptor->fresnel < 1.0f;
        }
        return 0;
    }

    u8 HasRefractedGlass() const {
        if (variant10 == 0 && descriptor->layer.refracted_glass && profile > 1) {
            return 1;
        }
        return 0;
    }

    u8 HasRefractedGlassSm11() const {
        if (variant10 == 0 && descriptor->layer.refracted_glass && profile == 1) {
            return 1;
        }
        return 0;
    }

    u8 HasSmoothLightmap() const {
        if (variant10 == 0 && descriptor->layer.lightmapped && (descriptor->selector.lightmap_smooth || (flags & 0x40)) &&
            descriptor->lightmap_uv > 0) {
            return 1;
        }
        return 0;
    }

    u8 IsVariantOrLayerFlag12() const {
        if (variant10 == 0 && variant16 == 0 && !(descriptor->layer_flags & 0x1000)) {
            return 0;
        }
        return 1;
    }

    bool HasLayerVertexFlag8() const {
        if (variant10 != 0 && descriptor->shadow_layers == 0) {
            return false;
        }
        return descriptor->vertex.has_diffuse;
    }

    bool HasSpecular() const {
        return variant10 == 0 ? descriptor->specular_tid > parameter : false;
    }

    u8 IsAlphaBlended() const {
        return (material->attributes & 0xf) != 0;
    }

    u8 HasWind() const {
        return descriptor->layer.wind;
    }

    u8 HasPlantWind() const {
        return descriptor->selector.plant_wind;
    }

    u8 HasWindOnly() const {
        return descriptor->selector.wind_only;
    }

    u8 ReceivesShadow() const {
        return !descriptor->selector.dont_receive_shadow;
    }

    u8 SwizzlesNormalMaps() const {
        return descriptor->selector.swizzle_normal_maps;
    }

    bool HasVertexRaw() const {
        return descriptor->vertex.raw;
    }

    bool HasVertexGroup() const {
        return descriptor->vertex.group;
    }

    bool HasWaterCoefAmplitude() const {
        return descriptor->vertex.water;
    }

    bool HasVertexPlant() const {
        return descriptor->vertex.plant;
    }

    u8 HasVertexFastBlend() const {
        return descriptor->vertex.fast_blend;
    }
};

#define SHADER_FILTER_LAYER_BIT(filter, bit) ((filter)->variant10 == 0 ? ((filter)->descriptor->layer_flags >> (bit)) & 1 : 0)

// The tests below keep the names they have where their own copies are matched
// (unk_0066a840.cpp, unk_lb1x006935c0.cpp, unk_lb1x00699f00.cpp).
class PC_SHADER_MATERIAL_FILTER {
  public:
    ShaderMtlFilterDesc *desc;

    bool HasVertexSkin() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && !desc->vertex.skin_alt;
    }

    bool HasVertexSkinAlt() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && desc->vertex.skin_alt;
    }

    bool HasLayer(i32 layer);
    i32 HasEnoughLayers(i32 layer);
};

struct LayerCheck {
    bool Check(i32 idx);
};

struct Unk_00671590 : ShaderMtlFilterView {
    u8 FUN_00671590() {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.aniso_flip;
    }
};

struct Unk_006716b0 : ShaderMtlFilterView {
    u8 FUN_006716b0() {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.refraction;
    }
};

struct Unk_006716e0 : ShaderMtlFilterView {
    u8 FUN_006716e0() {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.phong;
    }
};

struct Unk_00671770 : ShaderMtlFilterView {
    u8 FUN_00671770() {
        return variant10 != 0 ? 0 : descriptor->selector.diffuse_env_specular;
    }
};

struct Unk_00671660 : ShaderMtlFilterView {
    u8 FUN_00671660() {
        if (variant10 == 0) {
            u32 v = descriptor->layer_flags;
            if ((v & 0x20) && (v & 0x8000)) {
                return 1;
            }
        }
        return 0;
    }
};

struct Unk_00671840 : ShaderMtlFilterView {
    u8 FUN_00671840() {
        if (variant10 == 0 && descriptor->layer.lightmapped && !descriptor->selector.lightmap_smooth && !(flags & 0x40) &&
            descriptor->lightmap_uv > 0) {
            return 1;
        }
        return 0;
    }
};

bool ShaderMtlFilterView::LacksVariantAndLayerFlag12() const {
    i32 flagged = variant10 != 0 || variant16 != 0 || (descriptor->layer_flags & 0x1000) != 0;
    return (u8)flagged == 0;
}
struct nushadermtldesc_s;

class PreInterpretor {
  public:
    void addSymbol(char const *name, char const *value, bool constant);

    u8 pad0[0xa64];
    i32 profile; // 0xa64, shader model: 1 = 1.1, 2 = 2.0, 3 = 2.x, 4 = 3.0
};
struct ShaderParserNode;
struct VirtualStackAllocator;

class ShaderCompilerBufferAllocator {
  public:
    void Resize(i32 size);

    char *GetData() {
        return buffer;
    }

    void Clear() {
        length = 0;
    }

    void SetLength(i32 new_length) {
        if (capacity < new_length) {
            Resize(new_length);
        }
        length = new_length;
    }

    char *buffer; // 0x0
    i32 length;   // 0x4
    i32 capacity; // 0x8
};

class ShaderCompilerParser { // size 0x45c
  public:
    ShaderCompilerParser();
    ~ShaderCompilerParser();
    void SetIncludeDirectories(const char *src);
    ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset, u8 emit, VirtualStackAllocator *memory);

    u8 data[0x45c];
};

extern "C" struct NUDATHDR *NuDatGet(void);

extern "C" void *NuDatSet(void *header);

extern "C" int NuFileOpen(char *path, int mode);

extern "C" __int64 NuFileOpenSize(int id);

extern "C" int NuFileRead(int file, void *buf, int size);

extern "C" void NuFileClose(int file);

bool ShaderNextDirectory(const char *list, i32 *position, char *entry);

static void Unk_00671e80(...) {
}

class ShaderBuilderGen {
  public:
    u8 pad4[0x100];
    char include_directories[0x100]; // 0x104
    u8 pad204[4];
    ShaderParserNode *parsed_source; // 0x208
    u8 pad20c[0xca0 - 0x20c];
    ShaderCompilerBufferAllocator source_buffer; // 0xca0
    u8 padcac[0xcb0 - 0xcac];
    u8 parser_memory[4]; // 0xcb0

    bool LoadFile(const char *name);

    ShaderParserNode *ParseFile(const char *filename, ShaderCompilerBufferAllocator *input, i32 offset, VirtualStackAllocator *memory);
    virtual void Vfn0();
    virtual void Vfn1();
    virtual void Vfn2();
    virtual void Vfn3();
    virtual void Vfn4();
    // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
    virtual void buildHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp);
    virtual void buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp);
};

class HLSLShaderBuilder : public ShaderBuilderGen {
  public:
    void FUN_006725e0(ShaderMtlDescFilter const *filter, PreInterpretor &interp); // ShaderBuilderGen::buildHeader, not written yet
    // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
    virtual void buildHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp);
    virtual void buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp);
};

class ShaderBuildView {
  public:
    void *compile(void *a, void *b, void *c, i32 flags, void *d);
    char pad0[0x208];
    void *result;
    char pad20c[0xca0 - 0x20c];
    char buf_ca0[0x10];
    char buf_cb0[4];
    bool compileInto(void *a, void *b);
};

bool ShaderBuildView::compileInto(void *a, void *b) {
    result = compile(a, b, buf_ca0, 0xf000, buf_cb0);
    return result != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
ShaderParserNode *ShaderBuilderGen::ParseFile(const char *filename, ShaderCompilerBufferAllocator *input, i32 offset,
                                              VirtualStackAllocator *memory) {
    char directory[0x100];
    char path[0x100];
    i32 position = 0;
    int file = 0;
    void *dat = NuDatGet();
    i32 size;
    NuDatSet(0);
    do {
        if (!ShaderNextDirectory(include_directories, &position, directory)) {
            break;
        }
        sprintf(path, "%s\\%s", directory, filename);
        file = NuFileOpen(path, 0);
    } while (file == 0);
    NuDatSet(dat);
    if (file == 0) {
        Unk_00671e80(path, include_directories);
    }
    size = (i32)NuFileOpenSize(file);
    if (size <= 0) {
        Unk_00671e80();
        return 0;
    }
    input->Clear();
    input->SetLength(offset + size);
    NuFileRead(file, input->GetData() + offset, size);
    NuFileClose(file);
    memset(input->GetData(), ' ', offset);
    for (i32 i = 0; i < offset; i += 100) {
        input->GetData()[i] = '\n';
    }
    ShaderCompilerParser parser;
    parser.SetIncludeDirectories(directory);
    return parser.Parse(input, offset, 1, memory);
}

// from lb1 nu2api/nu3d/unk_0069c7f0.cpp
bool ShaderBuilderGen::LoadFile(const char *name) {
    parsed_source = ParseFile(name, &source_buffer, 0xf000, (VirtualStackAllocator *)&parser_memory);
    return parsed_source != NULL;
}
struct ShaderBlob;

struct ShaderBlobVtbl {
    void *pad[2];
    void(__stdcall *Release)(ShaderBlob *self);
    void *(__stdcall *GetData)(ShaderBlob *self);
    i32(__stdcall *GetSize)(ShaderBlob *self);
};

struct ShaderBlob {
    ShaderBlobVtbl *vtbl;
};
struct ShaderCompiler;

struct ShaderCompilerVtbl {
    void *pad[2];
    void(__stdcall *Release)(ShaderCompiler *self);
    void *pad2[56];
    void(__stdcall *Run)(ShaderCompiler *self, i32 a, ShaderBlob **out, i32 b);
};

struct ShaderCompiler {
    ShaderCompilerVtbl *vtbl;
};

i32 __stdcall ShaderCreateBlob(i32 size, ShaderBlob **out);

i32 __stdcall ShaderAssemble(const char *src, i32 len, i32 a, i32 b, i32 c, ShaderCompiler **out, i32 d);

i32 __stdcall ShaderBlob_Compile(const char *src, i32 len, void *dest, i32 unused) {
    ShaderBlob *blob;
    ShaderCompiler *compiler;
    ShaderCreateBlob(0x80, &blob);
    ShaderAssemble(src, len, 0, 0, 0, &compiler, 0);
    compiler->vtbl->Run(compiler, 0, &blob, 0);
    i32 size = blob->vtbl->GetSize(blob);
    PCByteCopy(dest, blob->vtbl->GetData(blob), size);
    blob->vtbl->Release(blob);
    if (compiler) {
        compiler->vtbl->Release(compiler);
    }
    return size;
}

// from lb1 nu2api/nu3d/unk_00673d10.cpp
void HLSLShaderBuilder::buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp) {
    ShaderMtlDescFilter filter(desc, 0, 0, 0);
    buildHeader(&filter, interp);
}

void HLSLShaderBuilder::buildHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp) {
    FUN_006725e0(filter, interp);
    interp.addSymbol("BUILD_VERTEX_SHADER", 0, false);
    interp.addSymbol("BUILD_PIXEL_SHADER", 0, false);
    interp.addSymbol("HLSL_LANGUAGE", 0, false);
    interp.addSymbol("COLOR_FACTOR", "2.0", true);
}
