// nu2api/nu3d/unk_0066d7f0.cpp: ported from lb1.
// nu2api/nu3d/unk_lb1x00696180.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"

#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc nu2api/nu3d/nushaderobject.h
struct PC_SHADER_PARAMETER_LOCAL { // size 0xc
    i16 register_index;            // 0x0
    u16 unknown_02;                // 0x2

    union { // size 0x4
        u32 metadata;

        struct {               // size 0x4
            u8 register_count; // 0x4
            u8 array_count;    // 0x5
            u8 semantic;       // 0x6
            u8 type_stage;     // 0x7
        };
    }; // 0x4

    PC_SHADER_PARAMETER_LOCAL *next; // 0x8
#ifdef __cplusplus
    void SetScalarValues(i32 first_element, i32 count, const f32 *values);
    void SetVectorValues(i32 first_element, i32 count, const f32 *values);
    void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
    void SetTransposedMatrixValues(i32 first_element, i32 count, const f32 *values);
    void SetScalar(f32 value);
    void SetVector(const f32 *values);
    void SetVectorElement(i32 index, const f32 *values);
    void SetFloat2(const f32 *values);
    void SetFloat3(const f32 *values);
    void SetValues(i32 first_element, i32 count, const f32 *values);
    void SetValuesByType(i32 first_element, i32 count, const f32 *values);
    i32 GetRegisterIndex();
    PC_SHADER_PARAMETER_LOCAL *GetNext();
    void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
    PC_SHADER_PARAMETER_LOCAL *fun_lb1x007421b0();
    void SetMatrixValue(i32 first_element, const f32 *values);
    void SetElementValues(i32 index, const f32 *values);
    i32 IsBound();
    void SetClassValues(i32 first_element, i32 count, const f32 *values);
    void SetFirstMatrix(const f32 *values);
#endif
};

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetScalar(f32 value) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, &value, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, &value, 1);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetVector(const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
    }
}

// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetVectorElement(i32 index, const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index + index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + index, values, 1);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetFirstMatrix(const f32 *values) {
    SetMatrixValues(0, 1, values);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValue(i32 first_element, const f32 *values) {
    SetMatrixValues(first_element, 1, values);
}

class NuShaderObject { // size 0x4d8
  public:
    i32 marker;                                   // 0x000
    i32 ref_count;                                // 0x004
    u32 key;                                      // 0x008
    u32 base_state;                               // 0x00c
    PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x010
    i32 version;                                  // 0x014
    u32 compiled_state;                           // 0x018
    PC_SHADER_PARAMETER_LOCAL parameters[100];    // 0x01c
    struct PC_TEXTURE_RESOURCE *vertex_shader;    // 0x4cc
    struct PC_TEXTURE_RESOURCE *pixel_shader;     // 0x4d0
    u32 stage_flags;                              // 0x4d4
};

void NuShaderObjectBaseUnInit(NuShaderObject *);

void NuShaderObjectBaseDestroy(NuShaderObject *);

// from saga-pc nu2api/nushaderobject.cpp
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

extern i32 g_unk00ae063c;

extern i32 g_unk00ae0640;

extern i32 g_unk009cbd4c;

// from lb1 nu2api/nu3d/unk_0066d7f0.cpp
static void SetSamplerAnisotropy(i32 index, i32 **textures, i16 *stage, f32 bias) {
    i32 *tex = textures[index];
    i32 value;
    i32 level;
    if (tex) {
        value = *tex;
    } else {
        value = g_unk00ae0640;
    }
    if (!(bias < 0.0f) && !((f32)value > 1.0f)) {
        level = g_unk00ae0640;
    } else {
        level = g_unk00ae063c;
    }
    if (level < 1) {
        level = 1;
    } else if (level > g_unk009cbd4c) {
        level = g_unk009cbd4c;
    }
    PCDeviceSetSamplerState(*stage, 10, level);
}

void Unk_InlineUser_0066d8f0(i32 index, i32 **textures, i16 *stage, f32 bias) {
    SetSamplerAnisotropy(index, textures, stage, bias);
}

void NuShaderObjectDestroy(NuShaderObject *shader) {
    NuShaderObjectBaseUnInit(shader);
    NuShaderObjectBaseDestroy(shader);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetElementValues(i32 index, const f32 *values) {
    switch ((i32)(metadata << 4) >> 28) {
        case 1:
            SetValuesByType(index, 1, values);
            break;
        case 2:
            SetVectorElement(index, values);
            break;
        case 3:
            SetMatrixValues(index, 1, values);
            break;
        case 4:
            return;
    }
}

extern "C" void ShaderLexicalClassesInit(void);

struct ShaderLexicalClassesHolder {
    ShaderLexicalClassesHolder();
};

void PC_SHADER_PARAMETER_LOCAL::SetFloat2(const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetFloat3(const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
    }
}

// Shader part of the material, only the fields the constants come from (names
// after saga-pc's NUSHADERMTLDESC; parameter_* carry the offset).
struct Unk006964a0Desc {
    u32 flags;             // 0x0
    i32 tex[4];            // 0x4
    u32 layer_colours[4];  // 0x14
    f32 layer_alphas[4];   // 0x24
    i32 lightmap_tids[2];  // 0x34
    f32 texture_lerp;      // 0x3c
    u32 reflection_colour; // 0x40
    u8 pad44[3];
    u8 flip_sign;           // 0x47
    i32 specular_map_tid;   // 0x48
    i32 normal_map_tid;     // 0x4c
    i32 envmap_cubic_tid;   // 0x50
    i32 shine_map_tid;      // 0x54
    i32 vtf_height_map_tid; // 0x58
    i32 vtf_normal_map_tid; // 0x5c
    f32 parameter_060;      // 0x60
    f32 parameter_064;      // 0x64
    u32 diffuse_colour;     // 0x68
    u32 specular_colour;    // 0x6c
    u32 tint_colour;        // 0x70
    u32 shadow_colour;      // 0x74
    f32 parameter_078;      // 0x78
    f32 parameter_07c;      // 0x7c
    f32 parameter_080;      // 0x80
    f32 parameter_084;      // 0x84
    f32 shininess;          // 0x88
    f32 parameter_08c;      // 0x8c
    f32 parameter_090;      // 0x90
    f32 parameter_094;      // 0x94
    f32 parameter_098;      // 0x98
    f32 parameter_09c;      // 0x9c
    f32 parameter_0a0;      // 0xa0
    f32 parameter_0a4;      // 0xa4
    u8 pada8[0xb0 - 0xa8];
    i32 *anisotropy[10];  // 0xb0
    f32 texture_bias[10]; // 0xd8
    f32 parameter_100;    // 0x100
    f32 parameter_104;    // 0x104
    f32 parameter_108;    // 0x108
    u8 pad10c[0x11c - 0x10c];
    f32 animation_offsets[4][2]; // 0x11c
    u8 pad13c[0x194 - 0x13c];
    f32 parameter_194;      // 0x194
    i32 clamp_map_tid;      // 0x198
    u32 palette_colours[4]; // 0x19c
    f32 parameter_1ac;      // 0x1ac
    f32 parameter_1b0;      // 0x1b0
    u8 pad1b4[4];
    u32 layer_flags; // 0x1b8
    u8 pad1bc[4];
    f32 parameter_1c0;       // 0x1c0
    f32 parameter_1c4;       // 0x1c4
    f32 parameter_1c8;       // 0x1c8
    f32 parameter_1cc;       // 0x1cc
    f32 parameter_1d0;       // 0x1d0
    f32 parameter_1d4;       // 0x1d4
    f32 rotation[3];         // 0x1d8
    i32 extra_texture;       // 0x1e4
    i32 environment_texture; // 0x1e8
    f32 parameter_1ec;       // 0x1ec
    f32 parameter_1f0;       // 0x1f0
    f32 parameter_1f4;       // 0x1f4
    f32 parameter_1f8;       // 0x1f8
    f32 parameter_1fc;       // 0x1fc
    f32 parameter_200;       // 0x200
};

struct Unklb1x006f6410Obj {
    u8 pad0[0x40];
    u32 attribs; // 0x40
    u8 pad44[0x60 - 0x44];
    f32 transform_scale; // 0x60
    f32 effect_scale;    // 0x64
    f32 effect_factor;   // 0x68
    u8 pad6c[0x74 - 0x6c];
    i16 tex74; // 0x74
    u8 pad76[0xb4 - 0x76];
    Unk006964a0Desc shader; // 0xb4
};

struct ShaderUniformRecord {
    const char *vertex_name;   // 0x00
    const char *fragment_name; // 0x04
    u32 pad08[2];
    u32 stage_mask;     // 0x10
    i32 register_index; // 0x14
    i32 binding_scope;  // 0x18
    f32 values[16];     // 0x1c
};

ShaderUniformRecord ShaderUniformRecords[119] = {{"ambientColor", "ambientColor", {1, 1}, 7, -1},
                                                 {"vs_sceneAmbientColor", "sceneAmbientColor", {1, 1}, 3, 28, 2},
                                                 {"incandescentGlow", "incandescentGlow", {1, 1}, 7, -1},
                                                 {"vs_lightColor0", "lightColor0", {1, 1}, 3, 29, 2},
                                                 {"vs_lightColor1", "lightColor1", {1, 1}, 3, 30, 2},
                                                 {"vs_lightColor2", "lightColor2", {1, 1}, 3, 31, 2},
                                                 {"vs_lightPosition0", "lightPosition0", {1, 1}, 3, 32, 2},
                                                 {"vs_lightPosition1", "lightPosition1", {1, 1}, 3, 33, 2},
                                                 {"vs_lightPosition2", "lightPosition2", {1, 1}, 3, 34, 2},
                                                 {"bitangentFlip", NULL, {1, 1}, 1, -1},
                                                 {NULL, "surface_params", {1, 1}, 6, -1},
                                                 {NULL, "surface_params2", {1, 1}, 6, -1},
                                                 {NULL, "specular_params", {1, 1}, 2, -1},
                                                 {NULL, "envmap_params", {1, 1}, 6, -1},
                                                 {"vtf_kHeight", NULL, {1, 1}, 5, -1},
                                                 {NULL, "vtf_kNormal", {1, 1}, 6, -1},
                                                 {NULL, "gooch_params", {1, 1}, 2, -1},
                                                 {"world", NULL, {4, 4}, 1, 16},
                                                 {"vs_view", NULL, {4, 4}, 1, 12, 1},
                                                 {"viewProj", NULL, {4, 4}, 1, 0, 2},
                                                 {"worldViewProj", NULL, {4, 4}, 1, 20},
                                                 {"worldView", NULL, {4, 4}, 1, 24},
                                                 {"motion", NULL, {4, 4}, 1, 41},
                                                 {"waterTable", NULL, {32, 1}, 1, -1},
                                                 {"skinMatrix", NULL, {32, 4}, 1, -1},
                                                 {"blendShapesCount", NULL, {1, 1}, 1, 55},
                                                 {"blendShapes", NULL, {16, 1}, 1, -1},
                                                 {"blendShapes[0]", NULL, {1, 1}, 1, 56},
                                                 {"blendShapes[1]", NULL, {1, 1}, 1, 57},
                                                 {"blendShapes[2]", NULL, {1, 1}, 1, 58},
                                                 {"blendShapes[3]", NULL, {1, 1}, 1, 69},
                                                 {"blendShapes[4]", NULL, {1, 1}, 1, 60},
                                                 {"blendShapes[5]", NULL, {1, 1}, 1, 61},
                                                 {"blendShapes[6]", NULL, {1, 1}, 1, 62},
                                                 {"blendShapes[7]", NULL, {1, 1}, 1, 63},
                                                 {NULL, "fs_lightParams", {6, 1}, 2, 29, 1},
                                                 {NULL, "layer0_sampler", {0}, 2, -1},
                                                 {NULL, "layer1_sampler", {0}, 2, -1},
                                                 {NULL, "layer2_sampler", {0}, 2, -1},
                                                 {NULL, "layer3_sampler", {0}, 2, -1},
                                                 {NULL, "specular_sampler", {0}, 2, -1},
                                                 {NULL, "specular2_sampler", {0}, 2, -1},
                                                 {NULL, "surface_sampler", {0}, 2, -1},
                                                 {NULL, "surface2_sampler", {0}, 2, -1},
                                                 {NULL, "detailSurface_sampler", {0}, 2, -1},
                                                 {"vertexFetch_sampler", NULL, {0}, 1, -1},
                                                 {NULL, "envmap_samplerCube", {0}, 2, -1},
                                                 {NULL, "envmap_samplerSphere", {0}, 2, -1},
                                                 {NULL, "ps2_shinemap_sampler", {0}, 2, -1},
                                                 {NULL, "vtfNormal_sampler", {0}, 2, -1},
                                                 {NULL, "fragmentUniforms_sampler", {0}, 2, -1},
                                                 {"layer0_diffuse", "layer0_diffuse", {1, 1}, 6, -1},
                                                 {NULL, "layer1_diffuse", {1, 1}, 6, -1},
                                                 {NULL, "layer2_diffuse", {1, 1}, 6, -1},
                                                 {NULL, "layer3_diffuse", {1, 1}, 6, -1},
                                                 {"layer_kOpacities", "layer_kOpacities", {1, 1}, 6, -1},
                                                 {"kTint", NULL, {1, 1}, 1, 40, 2},
                                                 {NULL, "specular_specular", {1, 1}, 6, -1},
                                                 {NULL, "specular2_specular", {1, 1}, 6, -1},
                                                 {NULL, "refraction_color", {1, 1}, 6, -1},
                                                 {NULL, "refraction_kIndex", {1, 1}, 6, -1},
                                                 {NULL, "backBuffer_sampler", {0}, 2, -1},
                                                 {"vs_screenSize", "fs_screenSize", {1, 1}, 3, 45, 1},
                                                 {NULL, "time", {1, 1}, 2, 46, 1},
                                                 {"uvOffset0", NULL, {1, 1}, 1, -1},
                                                 {"uvOffset1", NULL, {1, 1}, 1, -1},
                                                 {"uvOffset2", NULL, {1, 1}, 1, -1},
                                                 {"uvOffset3", NULL, {1, 1}, 1, -1},
                                                 {NULL, "fog_color", {1, 1}, 2, 47, 1},
                                                 {"fog_params", NULL, {1, 1}, 1, 48, 1},
                                                 {"vs_projection_params", "fs_projection_params", {1, 1}, 3, 49, 1},
                                                 {"vs_frustum_params", "fs_frustum_params", {1, 1}, 3, 50, 1},
                                                 {NULL, "lego_params", {1, 1}, 2, -1},
                                                 {"ps2ShineMtx", NULL, {4, 4}, 1, 35, 1},
                                                 {"vs_lightingAdjust", "fs_lightingAdjust", {1, 1}, 3, 64, 2},
                                                 {NULL, "averageLightColor", {1, 1}, 2, 0, 2},
                                                 {NULL, "averageLightDir", {1, 1}, 2, 1, 2},
                                                 {"lightRotationMtx", NULL, {4, 4}, 1, 67, 1},
                                                 {"offsetTable", NULL, {8, 1}, 1, 71},
                                                 {"vertexGroupStates", NULL, {32, 1}, 1, 79},
                                                 {"fxAttributes", NULL, {1, 1}, 1, -1},
                                                 {"dappleLimit", NULL, {1, 1}, 1, -1},
                                                 {NULL, "diffenvmap_samplerCube", {0}, 2, -1},
                                                 {NULL, "carpaint_params", {1, 1}, 2, -1},
                                                 {NULL, "carpaint_tints", {4, 1}, 2, -1},
                                                 {"worldParams", NULL, {12, 4}, 1, 16},
                                                 {"wind_sampler", NULL, {0}, 1, -1},
                                                 {"wind_params", NULL, {1, 1}, 1, -1},
                                                 {"worldViewInverseTranspose", NULL, {4, 4}, 1, 24, 1},
                                                 {"vs_viewInverseTranspose", NULL, {4, 4}, 1, 12, 1},
                                                 {"worldCamPos", NULL, {1, 1}, 1, 39},
                                                 {NULL, "diffenv_params", {1, 1}, 2, -1},
                                                 {NULL, "fractal_params", {1, 1}, 2, -1},
                                                 {NULL, "perm_sampler", {0}, 2, -1},
                                                 {NULL, "permgrad_sampler", {0}, 2, -1},
                                                 {NULL, "specularDirection", {1, 1}, 2, 51, 2},
                                                 {"lightmapOffset", NULL, {1, 1}, 1, 52, 2},
                                                 {NULL, "texAnimMap_sampler", {0}, 2, -1},
                                                 {NULL, "texAnimCurves_sampler", {0}, 2, -1},
                                                 {"shadowCastingObject", NULL, {1, 1}, 1, 111},
                                                 {NULL, "dynamicPointLight_Color", {4, 1}, 2, 65},
                                                 {NULL, "dynamicPointLight_Position", {4, 1}, 2, 69},
                                                 {NULL, "dynamicPointLightData", {9, 1}, 2, 65},
                                                 {NULL, "spotLightColor", {1, 1}, 2, 74},
                                                 {NULL, "spotLightPosRadius", {1, 1}, 2, 75},
                                                 {NULL, "spotLightFactors", {1, 1}, 2, 76},
                                                 {NULL, "spotLightData", {7, 1}, 2, 74},
                                                 {NULL, "envRotation", {4, 4}, 2, -1},
                                                 {"vs_fastBlendWeights", NULL, {1, 1}, 1, 4, 2},
                                                 {"vtf_kOffset", NULL, {1, 1}, 5, -1},
                                                 {NULL, "dynamicPointLight_Ambient", {1, 1}, 2, 73},
                                                 {NULL, "spotLightViewProj", {4, 4}, 2, 77},
                                                 {NULL, "specLightColor0", {1, 1}, 2, 81, 2},
                                                 {NULL, "specLightColor1", {1, 1}, 2, 82, 2},
                                                 {NULL, "specLightColor2", {1, 1}, 2, 83, 2},
                                                 {NULL, "specLightPosition0", {1, 1}, 2, 84, 2},
                                                 {NULL, "specLightPosition1", {1, 1}, 2, 85, 2},
                                                 {NULL, "specLightPosition2", {1, 1}, 2, 86, 2},
                                                 {NULL, "specLightData", {6, 1}, 2, 81, 2}};

struct NUNATIVETEX {
    u8 pad0[0x7c];
    void *resource; // 0x7c
};

struct NuAngVecUnk {
    i32 x, y, z;
};

struct NUWIND {
    u8 pad0[0x4c - 0x0];
    f32 f4c; // 0x4c
    u8 pad50[0x54 - 0x50];
    f32 f54; // 0x54
    u8 pad58[0x5c - 0x58];
    f32 f5c; // 0x5c
    f32 f60; // 0x60
    u8 pad64[0x68 - 0x64];
    f32 f68; // 0x68
    u8 pad6c[0x6d - 0x6c];
};

struct PCShaderColour : NUVEC4 {
    PCShaderColour() {
    }
};

// Bump allocator with the cursor at 0x4.
struct Unk00697a90Buffer {
    i32 f0;
    u32 cursor;
};

ShaderLexicalClassesHolder::ShaderLexicalClassesHolder() {
    ShaderLexicalClassesInit();
}

struct CharClassBits {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
};

extern "C" CharClassBits ShaderLexicalClasses[];

static inline bool IsDigitChar(char c) {
    return (((char *)ShaderLexicalClasses)[(u8)c] & 2) != 0;
}

bool __stdcall Unk_IsClassDigit(char c) {
    return IsDigitChar(c);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" i32 fun_lb1x00746520(u32 flags) {
    return (flags >> 5) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" bool fun_lb1x00746530(u32 flags) {
    return (flags & 0x4020) == 0x4020;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" i32 fun_lb1x00746550(u32 flags) {
    return (flags >> 13) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" i32 fun_lb1x00746560(u32 flags) {
    return (flags >> 12) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena) {
    i32 length = (i32)strlen(source);
    char *result = reinterpret_cast<char *>(arena->cursor);
    arena->cursor += length + 1;
    memcpy(result, source, length + 1);
    return result;
}

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderSourceNode {        // size 0x24
    u32 flags;                   // 0x00
    i32 type;                    // 0x04
    i32 array_count;             // 0x08
    const char *name;            // 0x0c
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 expansion_state;         // 0x20
    ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32);
    const char *SemanticName();
    i32 GetComponentCount();
    const char *GetTypeName();
};

struct ShaderMacroDefinition { // size 0xc
    const char *name;          // 0x0
    const char *value;         // 0x4
    u8 emit;                   // 0x8
    ShaderMacroDefinition(const char *, const char *, u8);
};

ShaderMacroDefinition::ShaderMacroDefinition(const char *input_name, const char *input_value, u8 input_emit) {
    name = input_name;
    value = input_value;
    emit = input_emit;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type, i32 input_array_count, const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic, i32 input_vertex_register, i32 input_pixel_register) {
    flags = input_flags;
    type = input_type;
    array_count = input_array_count;
    name = input_name;
    semantic = input_semantic;
    custom_semantic = input_custom_semantic;
    vertex_register = input_vertex_register;
    pixel_register = input_pixel_register;
    expansion_state = 0;
}

struct ShaderConditionNode {
    ShaderConditionNode *first; // 0x00
    ShaderConditionNode *next;  // 0x04
    const char *text;           // 0x08
};

struct ShaderCompilerState {
    char pad0[0xa64];
    i32 type;
    i32 value_a68;
    i32 pada6c;
    i32 arg_a70;
    i32 arg_a74;
    const char *suffix;
    void SetTypeArgs(i32 new_type, i32 a, i32 b);
};

void ShaderCompilerBufferAllocator::AppendChar(char value) {
    if (length + 1 > capacity) {
        Resize((3 * (length + 1)) / 2);
    }
    data[length] = value;
    ++length;
}

char *ShaderCompilerBufferAllocator::TerminatedText() {
    if (length > 0 && data[length - 1] != 0) {
        AppendChar(0);
    }
    return data;
}

ShaderCompilerBufferAllocator &ShaderCompilerBufferAllocator::AppendStr(const char *str) {
    Append(str);
    return *this;
}

struct Unk_00671490 {
    void FUN_00671490(i32 v);
    Unk_00671490 &FUN_0066f0f0(i32 v);
};

Unk_00671490 &Unk_00671490::FUN_0066f0f0(i32 v) {
    FUN_00671490(v);
    return *this;
}

class PreInterpretor {
  public:
    struct Variable {
        i32 type;
        char pad4[8];
        const char *name;
        i32 semantic;                // 0x10
        const char *custom_semantic; // 0x14
        const char *getSemanticString() const;
    };

    char pad0[0xa7c];
    ShaderCompilerBufferAllocator a7c;
    const char *getDefineMarker(const Variable &v);
};

// Component count per type: the vectors and matrices of float, then the same of the next base type.
extern const i32 g_unk00839f90[22] = {
    -1, 1, 1, 2, 3, 4, 9, 16, 1, 1, 2, 3, 4, 9, 16, 1, 1, -1, -1, -1, -1, -1,
};
extern const char *g_unk0096c0b0[]; // name per type

i32 ShaderSourceNode::GetComponentCount() {
    return g_unk00839f90[type];
}

const char *ShaderSourceNode::GetTypeName() {
    return g_unk0096c0b0[type];
}

const char *PreInterpretor::Variable::getSemanticString() const {
    switch (semantic) {
        case 0:
            return custom_semantic;
        case 1:
            return "DEFAULT";
        case 2:
            return "POSITION";
        case 3:
            return "POSITION1";
        case 4:
            return "VPOS";
        case 5:
            return "NORMAL";
        case 6:
            return "TANGENT";
        case 7:
            return "BINORMAL";
        case 8:
            return "TANGENT1";
        case 9:
            return "COLORX";
        case 10:
            return "COLOR0";
        case 11:
            return "COLOR1";
        case 12:
            return "FOG";
        case 13:
            return "TEXCOORDX";
        case 14:
            return "TEXCOORD0";
        case 15:
            return "TEXCOORD1";
        case 16:
            return "TEXCOORD2";
        case 17:
            return "TEXCOORD3";
        case 20:
            return "TEXCOORD6";
        case 21:
            return "TEXCOORD7";
        case 22:
            return "BLENDINDICES0";
        case 23:
            return "BLENDWEIGHT0";
        case 24:
            return "INDEX";
        default:
            return "INVALID";
    }
}

struct NuPadUnk006ae2e0 {
    char pad[0x10];
    ~NuPadUnk006ae2e0();
};

struct ShaderCompilerOwner_97e40 {
    char pad0[0xa34];
    NuPadUnk006ae2e0 a34;
    NuPadUnk006ae2e0 a44;
    char pada54[0xa7c - 0xa54];
    ShaderCompilerBufferAllocator a7c;
    ~ShaderCompilerOwner_97e40();
};

struct ShaderRegisterBlock {
    char name[0x10];    // 0x00
    i32 register_count; // 0x10
    ShaderRegisterBlock();
    void SetRegisterBlock(const char *block_name, i32 count);
};

ShaderRegisterBlock::ShaderRegisterBlock() {
    name[0] = 0;
    register_count = 0;
}

void ShaderRegisterBlock::SetRegisterBlock(const char *block_name, i32 count) {
    PCByteCopy(name, block_name, NuStrLen(block_name) + 1);
    register_count = count;
}

ShaderCompilerOwner_97e40::~ShaderCompilerOwner_97e40() {
}

void ShaderCompilerState::SetTypeArgs(i32 new_type, i32 a, i32 b) {
    type = new_type;
    arg_a70 = a;
    arg_a74 = b;
    if (value_a68 == 0) {
        if (new_type == 2 || new_type == 3 || new_type == 4) {
            suffix = "_centroid";
        } else {
            suffix = "";
        }
    }
}

struct UnkNameList {
    char pad0[0x990];
    char entries[0xa30 - 0x990];
    i32 count;
    void FUN_0066f440(const char *name, i32 value);
    i32 FUN_0066f480(const char *name);
};

void UnkNameList::FUN_0066f440(const char *name, i32 value) {
    char *e = entries + count * 20;
    count++;
    PCByteCopy(e, name, NuStrLen(name) + 1);
    *(i32 *)(e + 0x10) = value;
}

i32 UnkNameList::FUN_0066f480(const char *name) {
    char *e = entries;
    char *end = entries + count * 20;
    for (; e < end; e += 20) {
        if (strcmp(name, e) == 0) {
            return *(i32 *)(e + 0x10);
        }
    }
    return 0;
}

struct Unk00697fb0Entry {
    const char *name;
    const char *value;
    char enabled;
};

struct Unk0066f4f0List {
    Unk00697fb0Entry *items[0x15e];
    i32 count;
    void FUN_0066f4f0(Unk_00671460 *out);
};

void Unk0066f4f0List::FUN_0066f4f0(Unk_00671460 *out) {
    Unk00697fb0Entry **cursor = items;
    Unk00697fb0Entry **end = items + count;
    for (; cursor != end; ++cursor) {
        Unk00697fb0Entry *definition = *cursor;
        if (definition->enabled != 0) {
            const char *value = definition->value != NULL ? definition->value : "";
            out->FUN_00671460("#define ");
            out->FUN_00671460(definition->name);
            out->FUN_00671460(" ");
            out->FUN_00671460(value);
            out->FUN_00671460("\r\n");
        }
    }
}

// from saga-pc nu2api/shader_dictionary.cpp
void ShaderCompilerDictionary::AppendConditionText(ShaderConditionNode *node, char *buffer) {
    while (true) {
        if (node->first != NULL) {
            AppendConditionText(node->first, buffer);
        }
        strcat(buffer, node->text);
        if (node->next == NULL) {
            break;
        }
        node = node->next;
    }
}

bool __stdcall Unk_IsAllClassChars(const char *text) {
    if (!IsDigitChar(*text)) {
        return false;
    }
    while (*++text != 0) {
        if (!IsDigitChar(*text)) {
            return false;
        }
    }
    return true;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
const char *ShaderRegisterComponents(i32 first, i32 count) {
    switch (first) {
        case 0:
            if (count == 1) {
                return ".x";
            }
            if (count == 2) {
                return ".xy";
            }
            if (count == 3) {
                return ".xyz";
            }
            if (count == 4) {
                return ".xyzw";
            }
            return "????";
        case 1:
            if (count == 1) {
                return ".y";
            }
            if (count == 2) {
                return ".yz";
            }
            if (count == 3) {
                return ".yzw";
            }
            return "????";
        case 2:
            if (count == 1) {
                return ".z";
            }
            if (count == 2) {
                return ".zw";
            }
            return "????";
        case 3:
            if (count == 1) {
                return ".w";
            }
            return "????";
        default:
            return "??????";
    }
}

struct Named698350 {
    char *name;
};

struct Table698350 {
    Named698350 *items[0x15e];
    i32 count;
    Named698350 *Find(const char *name);
    void Remove(const char *name);
};

const char *PreInterpretor::getDefineMarker(const Variable &v) {
    a7c.length = 0;
    switch (v.type) {
        case 0x1004:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_");
            a7c.AppendStr(v.name);
            break;
        case 0x2002:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
        case 0x2010:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_attribute_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
        case 0x3008:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
        case 0x1020:
        case 0x2020:
        case 0x3020:
        case 0x5020:
        case 0x6020:
        case 0x7020:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_uniform_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
    }
    return a7c.TerminatedText();
}

void Table698350::Remove(const char *name) {
    i32 i;
    for (i = 0; i < count; ++i) {
        if (strcmp(items[i]->name, name) == 0) {
            break;
        }
    }
    if (i < count - 1) {
        items[i] = items[count - 1];
    }
    count--;
}

Named698350 *Table698350::Find(const char *name) {
    for (i32 i = 0; i < count; i++) {
        if (strcmp(items[i]->name, name) == 0) {
            return items[i];
        }
    }
    return 0;
}

struct Unk00698450Entry {
    i32 key;
    char pad4[8];
    const char *name;
};

struct Unk0066f990Table {
    char pad0[0x57c];
    Unk00698450Entry *entries[0x104];
    i32 count;
    Unk00698450Entry *Find(const char *name, i32 key);
    Unk00698450Entry *FindFlagged(const char *name);
    void InsertSorted(Unk00698450Entry *entry);
};

struct Unk006983c0Entry {
    char pad0[4];
    i32 key;
};

void Unk0066f990Table::InsertSorted(Unk00698450Entry *entry) {
    i32 i;
    i32 j;
    for (i = 0; i < count; i++) {
        if (g_unk00839f90[((Unk006983c0Entry *)entries[i])->key] < g_unk00839f90[((Unk006983c0Entry *)entry)->key]) {
            for (j = count; j > i; j--) {
                entries[j] = entries[j - 1];
            }
            entries[i] = entry;
            count++;
            return;
        }
    }
    entries[count] = entry;
    count++;
}

Unk00698450Entry *Unk0066f990Table::Find(const char *name, i32 key) {
    for (i32 i = 0; i < count; i++) {
        Unk00698450Entry *e = entries[i];
        if (e->key == key && strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}

Unk00698450Entry *Unk0066f990Table::FindFlagged(const char *name) {
    for (i32 i = 0; i < count; i++) {
        Unk00698450Entry *e = entries[i];
        if ((e->key & 0x4020) == 0x4020 && strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}
