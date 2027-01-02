// nu2api/nu3d/unk_00673dd0.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"

#include <string.h>

#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc nu2api/nu3d/nushader.h
struct ShaderUniformRecord {   // size 0x5c
    const char *vertex_name;   // 0x00
    const char *fragment_name; // 0x04
    i32 value_count;           // 0x08
    i32 register_count;        // 0x0c
    i32 stage_mask;            // 0x10
    i32 register_index;        // 0x14
    i32 binding_scope;         // 0x18
    f32 values[16];            // 0x1c
#ifdef __cplusplus
    bool HasRegister() const {
        return register_index >= 0;
    }
#endif
};

ShaderUniformRecord ShaderUniformRecords[119] = {{"ambientColor", "ambientColor", 1, 1, 7, -1},
                                                 {"vs_sceneAmbientColor", "sceneAmbientColor", 1, 1, 3, 28, 2},
                                                 {"incandescentGlow", "incandescentGlow", 1, 1, 7, -1},
                                                 {"vs_lightColor0", "lightColor0", 1, 1, 3, 29, 2},
                                                 {"vs_lightColor1", "lightColor1", 1, 1, 3, 30, 2},
                                                 {"vs_lightColor2", "lightColor2", 1, 1, 3, 31, 2},
                                                 {"vs_lightPosition0", "lightPosition0", 1, 1, 3, 32, 2},
                                                 {"vs_lightPosition1", "lightPosition1", 1, 1, 3, 33, 2},
                                                 {"vs_lightPosition2", "lightPosition2", 1, 1, 3, 34, 2},
                                                 {"bitangentFlip", NULL, 1, 1, 1, -1},
                                                 {NULL, "surface_params", 1, 1, 6, -1},
                                                 {NULL, "surface_params2", 1, 1, 6, -1},
                                                 {NULL, "specular_params", 1, 1, 2, -1},
                                                 {NULL, "envmap_params", 1, 1, 6, -1},
                                                 {"vtf_kHeight", NULL, 1, 1, 5, -1},
                                                 {NULL, "vtf_kNormal", 1, 1, 6, -1},
                                                 {NULL, "gooch_params", 1, 1, 2, -1},
                                                 {"world", NULL, 4, 4, 1, 16},
                                                 {"vs_view", NULL, 4, 4, 1, 12, 1},
                                                 {"viewProj", NULL, 4, 4, 1, 0, 2},
                                                 {"worldViewProj", NULL, 4, 4, 1, 20},
                                                 {"worldView", NULL, 4, 4, 1, 24},
                                                 {"motion", NULL, 4, 4, 1, 41},
                                                 {"waterTable", NULL, 32, 1, 1, -1},
                                                 {"skinMatrix", NULL, 32, 4, 1, -1},
                                                 {"blendShapesCount", NULL, 1, 1, 1, 55},
                                                 {"blendShapes", NULL, 16, 1, 1, -1},
                                                 {"blendShapes[0]", NULL, 1, 1, 1, 56},
                                                 {"blendShapes[1]", NULL, 1, 1, 1, 57},
                                                 {"blendShapes[2]", NULL, 1, 1, 1, 58},
                                                 {"blendShapes[3]", NULL, 1, 1, 1, 69},
                                                 {"blendShapes[4]", NULL, 1, 1, 1, 60},
                                                 {"blendShapes[5]", NULL, 1, 1, 1, 61},
                                                 {"blendShapes[6]", NULL, 1, 1, 1, 62},
                                                 {"blendShapes[7]", NULL, 1, 1, 1, 63},
                                                 {NULL, "fs_lightParams", 6, 1, 2, 29, 1},
                                                 {NULL, "layer0_sampler", 0, 0, 2, -1},
                                                 {NULL, "layer1_sampler", 0, 0, 2, -1},
                                                 {NULL, "layer2_sampler", 0, 0, 2, -1},
                                                 {NULL, "layer3_sampler", 0, 0, 2, -1},
                                                 {NULL, "specular_sampler", 0, 0, 2, -1},
                                                 {NULL, "specular2_sampler", 0, 0, 2, -1},
                                                 {NULL, "surface_sampler", 0, 0, 2, -1},
                                                 {NULL, "surface2_sampler", 0, 0, 2, -1},
                                                 {NULL, "detailSurface_sampler", 0, 0, 2, -1},
                                                 {"vertexFetch_sampler", NULL, 0, 0, 1, -1},
                                                 {NULL, "envmap_samplerCube", 0, 0, 2, -1},
                                                 {NULL, "envmap_samplerSphere", 0, 0, 2, -1},
                                                 {NULL, "ps2_shinemap_sampler", 0, 0, 2, -1},
                                                 {NULL, "vtfNormal_sampler", 0, 0, 2, -1},
                                                 {NULL, "fragmentUniforms_sampler", 0, 0, 2, -1},
                                                 {"layer0_diffuse", "layer0_diffuse", 1, 1, 6, -1},
                                                 {NULL, "layer1_diffuse", 1, 1, 6, -1},
                                                 {NULL, "layer2_diffuse", 1, 1, 6, -1},
                                                 {NULL, "layer3_diffuse", 1, 1, 6, -1},
                                                 {"layer_kOpacities", "layer_kOpacities", 1, 1, 6, -1},
                                                 {"kTint", NULL, 1, 1, 1, 40, 2},
                                                 {NULL, "specular_specular", 1, 1, 6, -1},
                                                 {NULL, "specular2_specular", 1, 1, 6, -1},
                                                 {NULL, "refraction_color", 1, 1, 6, -1},
                                                 {NULL, "refraction_kIndex", 1, 1, 6, -1},
                                                 {NULL, "backBuffer_sampler", 0, 0, 2, -1},
                                                 {"vs_screenSize", "fs_screenSize", 1, 1, 3, 45, 1},
                                                 {NULL, "time", 1, 1, 2, 46, 1},
                                                 {"uvOffset0", NULL, 1, 1, 1, -1},
                                                 {"uvOffset1", NULL, 1, 1, 1, -1},
                                                 {"uvOffset2", NULL, 1, 1, 1, -1},
                                                 {"uvOffset3", NULL, 1, 1, 1, -1},
                                                 {NULL, "fog_color", 1, 1, 2, 47, 1},
                                                 {"fog_params", NULL, 1, 1, 1, 48, 1},
                                                 {"vs_projection_params", "fs_projection_params", 1, 1, 3, 49, 1},
                                                 {"vs_frustum_params", "fs_frustum_params", 1, 1, 3, 50, 1},
                                                 {NULL, "lego_params", 1, 1, 2, -1},
                                                 {"ps2ShineMtx", NULL, 4, 4, 1, 35, 1},
                                                 {"vs_lightingAdjust", "fs_lightingAdjust", 1, 1, 3, 64, 2},
                                                 {NULL, "averageLightColor", 1, 1, 2, 0, 2},
                                                 {NULL, "averageLightDir", 1, 1, 2, 1, 2},
                                                 {"lightRotationMtx", NULL, 4, 4, 1, 67, 1},
                                                 {"offsetTable", NULL, 8, 1, 1, 71},
                                                 {"vertexGroupStates", NULL, 32, 1, 1, 79},
                                                 {"fxAttributes", NULL, 1, 1, 1, -1},
                                                 {"dappleLimit", NULL, 1, 1, 1, -1},
                                                 {NULL, "diffenvmap_samplerCube", 0, 0, 2, -1},
                                                 {NULL, "carpaint_params", 1, 1, 2, -1},
                                                 {NULL, "carpaint_tints", 4, 1, 2, -1},
                                                 {"worldParams", NULL, 12, 4, 1, 16},
                                                 {"wind_sampler", NULL, 0, 0, 1, -1},
                                                 {"wind_params", NULL, 1, 1, 1, -1},
                                                 {"worldViewInverseTranspose", NULL, 4, 4, 1, 24, 1},
                                                 {"vs_viewInverseTranspose", NULL, 4, 4, 1, 12, 1},
                                                 {"worldCamPos", NULL, 1, 1, 1, 39},
                                                 {NULL, "diffenv_params", 1, 1, 2, -1},
                                                 {NULL, "fractal_params", 1, 1, 2, -1},
                                                 {NULL, "perm_sampler", 0, 0, 2, -1},
                                                 {NULL, "permgrad_sampler", 0, 0, 2, -1},
                                                 {NULL, "specularDirection", 1, 1, 2, 51, 2},
                                                 {"lightmapOffset", NULL, 1, 1, 1, 52, 2},
                                                 {NULL, "texAnimMap_sampler", 0, 0, 2, -1},
                                                 {NULL, "texAnimCurves_sampler", 0, 0, 2, -1},
                                                 {"shadowCastingObject", NULL, 1, 1, 1, 111},
                                                 {NULL, "dynamicPointLight_Color", 4, 1, 2, 65},
                                                 {NULL, "dynamicPointLight_Position", 4, 1, 2, 69},
                                                 {NULL, "dynamicPointLightData", 9, 1, 2, 65},
                                                 {NULL, "spotLightColor", 1, 1, 2, 74},
                                                 {NULL, "spotLightPosRadius", 1, 1, 2, 75},
                                                 {NULL, "spotLightFactors", 1, 1, 2, 76},
                                                 {NULL, "spotLightData", 7, 1, 2, 74},
                                                 {NULL, "envRotation", 4, 4, 2, -1},
                                                 {"vs_fastBlendWeights", NULL, 1, 1, 1, 4, 2},
                                                 {"vtf_kOffset", NULL, 1, 1, 5, -1},
                                                 {NULL, "dynamicPointLight_Ambient", 1, 1, 2, 73},
                                                 {NULL, "spotLightViewProj", 4, 4, 2, 77},
                                                 {NULL, "specLightColor0", 1, 1, 2, 81, 2},
                                                 {NULL, "specLightColor1", 1, 1, 2, 82, 2},
                                                 {NULL, "specLightColor2", 1, 1, 2, 83, 2},
                                                 {NULL, "specLightPosition0", 1, 1, 2, 84, 2},
                                                 {NULL, "specLightPosition1", 1, 1, 2, 85, 2},
                                                 {NULL, "specLightPosition2", 1, 1, 2, 86, 2},
                                                 {NULL, "specLightData", 6, 1, 2, 81, 2}};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shaderSemantics.cpp
ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
    i32 i;
    for (i = 0; i < 119; ++i) {
        if ((ShaderUniformRecords[i].fragment_name != NULL && strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
            (ShaderUniformRecords[i].vertex_name != NULL && strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
            return &ShaderUniformRecords[i];
        }
    }
    return NULL;
}

static void VuVecSet_00673e70(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00673e70(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00673e70(v, x, y, z, w);
}

// from lb1 nu2api/nu3d/unk_0069c950.cpp
static void Unk_00673e90(i32 *p) {
    *p = 0;
}

void Unk_InlineUser_00673e90(i32 *p) {
    Unk_00673e90(p);
}

// from lb1 nu2api/nu3d/unk_0069c950.cpp
void Unk_00673ea0(void) {
}

struct Unk0069c990Entry {
    i16 index;
    u8 pad2[12 - 2];
};

struct Unk00673eb0Table {
    u8 pad0[0x1c];
    Unk0069c990Entry entries[1];
};

// from lb1 nu2api/nu3d/unk_0069c950.cpp
static i32 Unk_00673eb0(Unk00673eb0Table *table, i32 i) {
    return table->entries[i].index >= 0;
}

i32 Unk_InlineUser_00673eb0(Unk00673eb0Table *table, i32 i) {
    return Unk_00673eb0(table, i);
}
