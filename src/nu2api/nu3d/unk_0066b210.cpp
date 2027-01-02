// nu2api/nu3d/unk_0066b210.cpp: ported from lb1.

#include "lb1/nu2api/nucore/numem.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
u32 g_unk0093c150[4] = {0xf453a813, 0x97e22ad2, 0x81f64b85, 0x0963ae07};

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h: the parts the key
// reads.
class PC_SHADER_MATERIAL_FILTER {
  public:
    struct Desc {
        u8 pad0[0x34];
        i32 lightmap_tid0; // 0x034
        i32 lightmap_tid1; // 0x038
        u8 pad3c[8];
        u8 blend_ops[3]; // 0x044
        u8 pad47;
        i32 specular_tid; // 0x048
        u8 pad4c[0xa9 - 0x4c];
        u8 samplers[6]; // 0x0a9
        u8 padaf[0x13c - 0xaf];
        u32 flags13c; // 0x13c
        u8 pad140[0x74];
        u8 flags1b4; // 0x1b4
        u8 pad1b5[3];
        u32 flags1b8; // 0x1b8
        u32 flags1bc; // 0x1bc
        u8 pad1c0[0x1e4 - 0x1c0];
        i32 extra_texture;       // 0x1e4
        i32 environment_texture; // 0x1e8
    };

    Desc *desc; // 0x00
    u32 pad4;
    i32 count; // 0x08
    u32 padc;
    u8 filtered; // 0x10
    u8 pad11;
    u8 first_path;    // 0x12
    u8 deferred_path; // 0x13
    u8 second_path;   // 0x14
    u8 pad15;
    u8 flag16; // 0x16
    u8 flag17; // 0x17
    u8 pad18[4];
    i32 parameter; // 0x1c

    __forceinline u8 LayerBit(i32 bit) const {
        return (u8)(filtered == 0 ? (desc->flags1b8 >> bit) & 1 : 0);
    }

    __forceinline u64 LayerFlags() const {
        u64 flags;
        if (filtered) {
            memset(&flags, 0, sizeof(flags));
            ((u32 *)&flags)[0] |= 0x1000;
        } else {
            memcpy(&flags, &desc->flags1b8, sizeof(flags));
            ((u32 *)&flags)[0] &= 0xfffffe3f;
        }
        return flags;
    }

    __forceinline u8 Flag14() const {
        return (u8)(!filtered && !flag16 ? (desc->flags1b8 >> 14) & 1 : 0);
    }

    __forceinline bool NormalLayer1() const {
        return LayerBit(1) && desc->lightmap_tid1 > parameter;
    }

    __forceinline bool LightLayer() const {
        return LayerBit(20) && desc->lightmap_tid0 <= parameter;
    }

    u32 GetVertexFlags();
    bool HasLayer(i32 layer);
};

struct Unk0066b210View : PC_SHADER_MATERIAL_FILTER {
    i32 FUN_0066b210();
    i32 FUN_0066b240();
};

i32 Unk0066b210View::FUN_0066b210() {
    return LayerBit(20) && desc->lightmap_tid0 > parameter;
}

i32 Unk0066b210View::FUN_0066b240() {
    return LayerBit(20) && desc->lightmap_tid0 <= parameter;
}

struct LayerCheck {
    bool Check(i32 idx);
};

class CRC16 {
  public:
    static u32 hash(const unsigned char *, i32);
    static u32 hashInverse(const unsigned char *, i32);
};

extern u32 ShaderProgramHashPC[4];

union Unk66b270Key { // size 0x68
    u8 b[0x68];

    struct {
        u8 pad0[0xc];
        u32 program_hash[2]; // 0x0c
    } words;

    struct {
        u8 pad0[0x2d];
        u8 has_vertex_colour : 1; // 0x2d
        u8 flag28 : 1;
    } bits;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey_pc.cpp
void FUN_0066b270(u32 *out, PC_SHADER_MATERIAL_FILTER *filter, i32 pixel_stage) {
    const PC_SHADER_MATERIAL_FILTER::Desc *desc = filter->desc;
    Unk66b270Key key;
    u64 layers;
    i32 vertex_flags;
    memset(&key, 0, sizeof(key));
    key.b[0x14] = 1;
    if (pixel_stage) {
        memset(key.words.program_hash, 0, sizeof(key.words.program_hash));
    } else {
        key.words.program_hash[0] = ShaderProgramHashPC[0];
        key.words.program_hash[1] = ShaderProgramHashPC[1];
    }
    layers = filter->LayerFlags();
    PCByteCopy(&key.b[4], &layers, 8);
    vertex_flags = filter->GetVertexFlags();
    key.b[0] = vertex_flags;
    key.b[1] = vertex_flags >> 8;
    key.b[2] = vertex_flags >> 16;
    key.b[3] = vertex_flags >> 24;
    key.b[0x21] = filter->first_path != 0;
    key.b[0x23] = filter->second_path != 0;
    key.b[0x22] = filter->deferred_path != 0;
    key.b[0x15] = filter->LayerBit(0) || filter->LayerBit(1) ? desc->samplers[0] : 0;
    key.b[0x16] = (u8)(filter->filtered == 0 ? filter->desc->specular_tid > filter->parameter : 0) ? desc->samplers[1] : 0;
    key.b[0x17] = ((LayerCheck *)filter)->Check(0) != 0;
    key.b[0x18] = ((LayerCheck *)filter)->Check(1) ? desc->samplers[2] : 0;
    key.b[0x19] = ((LayerCheck *)filter)->Check(2) ? desc->samplers[3] : 0;
    key.b[0x1a] = ((LayerCheck *)filter)->Check(3) ? desc->samplers[4] : 0;
    key.b[0x1b] = filter->LayerBit(13) || filter->Flag14() ? desc->samplers[5] : 0;
    key.b[0x1c] = filter->HasLayer(1) ? desc->blend_ops[0] : 0;
    key.b[0x1d] = filter->HasLayer(2) ? desc->blend_ops[1] : 0;
    key.b[0x1e] = filter->HasLayer(3) ? desc->blend_ops[2] : 0;
    key.b[0x20] = 1;
    key.b[0x1f] = 1;
    if (filter->LayerBit(0) && filter->desc->lightmap_tid1 > filter->parameter) {
        key.b[0x24] = 2;
    } else {
        key.b[0x24] = filter->NormalLayer1() != 0;
    }
    if (filter->LayerBit(20) && filter->desc->lightmap_tid0 > filter->parameter) {
        key.b[0x25] = 2;
    } else {
        key.b[0x25] = filter->LightLayer() != 0;
    }
    key.b[0x26] = filter->desc->extra_texture > 0;
    key.b[0x27] = filter->desc->environment_texture > 0;
    *(i8 *)&key.b[0x28] = (filter->filtered ? 0 : filter->desc->flags1b4 >> 7) ? -128 : 0;
    key.b[0x28] |= (filter->filtered ? 0 : (filter->desc->flags1b4 >> 4) & 7) << 4;
    if (filter->filtered) {
        key.b[0x29] = 0;
    } else {
        key.b[0x29] = (filter->desc->flags1b8 >> 21) & 1;
    }
    key.b[0x2a] = filter->filtered != 0;
    key.b[0x2b] = (filter->desc->flags1bc >> 11) & 1;
    key.b[0x2c] = filter->flag17 != 0;
    key.bits.has_vertex_colour = (desc->flags13c & 4) || (desc->flags13c & 8) ? 1 : 0;
    key.b[0x2d] = ((desc->flags13c >> 28) & 1) << 1 | key.bits.has_vertex_colour;
    *out = (i16)CRC16::hashInverse((const unsigned char *)&key, 0x68) << 16;
    *out |= (u16)CRC16::hash((const unsigned char *)&key, 0x68);
}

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
    i32 GetRegisterIndex();
    PC_SHADER_PARAMETER_LOCAL *GetNext();
    void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
    PC_SHADER_PARAMETER_LOCAL *fun_lb1x007421b0();
    void SetMatrixValue(i32 first_element, const f32 *values);
    void SetElementValues(i32 index, const f32 *values);
    i32 IsBound();
    void SetClassValues(i32 first_element, i32 count, const f32 *values);
#endif
};
struct nushadermtldesc_s;
struct numtl_s;

struct Unk693340Filter {
    u32 unk_00[8];
    void Init(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 flags, i32 variant);
};

void FUN_0066b670(u32 *key, nushadermtldesc_s const *desc, numtl_s const *material, i32 flags, i32 variant, i32 pixel_stage) {
    Unk693340Filter filter;
    filter.Init(desc, material, flags, variant);
    FUN_0066b270(key, (PC_SHADER_MATERIAL_FILTER *)&filter, pixel_stage);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobjectbase.cpp
i32 PC_SHADER_PARAMETER_LOCAL::IsBound() {
    return register_index >= 0;
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

void PC_SHADER_PARAMETER_LOCAL::SetValues(i32 first_element, i32 count, const f32 *values) {
    if ((metadata & 0xf0000000u) == 0x10000000u) {
        PCDeviceSetVertexShaderConstantsF(register_index + first_element, values, count);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + first_element, values, count);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetClassValues(i32 first_element, i32 count, const f32 *values) {
    if ((metadata & 0xf0000000u) == 0x10000000u) {
        PCDeviceSetVertexShaderConstantsF(register_index + first_element, values, count);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + first_element, values, count);
    }
}

#include "lb1/nu2api/numath/numtx_api.h"

void PC_SHADER_PARAMETER_LOCAL::SetMatrixValues(i32 first_element, i32 count, const f32 *values) {
    numtx_s transposed[32];
    for (i32 i = 0; i < count; i++) {
        NuMtxTranspose(&transposed[i], (numtx_s *)values + i);
    }
    i32 vector_count = count * 4 < (i8)register_count - first_element * 4 ? count * 4 : (i8)register_count - first_element * 4;
    if ((metadata & 0xf0000000u) == 0x10000000u) {
        PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4, &transposed[0].m00, vector_count);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4, &transposed[0].m00, vector_count);
    }
}

// from saga-pc nu2api/nushaderobjectbase.cpp
void PC_SHADER_PARAMETER_LOCAL::SetTransposedMatrixValues(i32 first_element, i32 count, const f32 *values) {
    i32 vector_count = (i8)register_count - first_element * 4;
    if (count * 4 < vector_count) {
        vector_count = count * 4;
    }
    if ((metadata & 0xf0000000u) == 0x10000000u) {
        PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4, values, vector_count);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4, values, vector_count);
    }
}

typedef struct nushaderobject_s NUSHADEROBJECT;
void NuShaderObjectCreate(NUSHADEROBJECT *shader);

// from lb1 nu2api/nu3d/unk_00693bf0.cpp
void FUN_0066b860(char *shader) {
    NuShaderObjectCreate((NUSHADEROBJECT *)shader);
    *(int *)(shader + 0x5b0) = 0;
    *(int *)(shader + 0x5b4) = 0;
    for (int i = 0; i < 0x77; i++) {
        *(char *)(shader + 0x22 + i * 0xc) = (char)i;
    }
}
class NuShaderObject;

void NuShaderObjectDestroy(NuShaderObject *shader);

void FUN_0066b890(void *shader) {
    NuShaderObjectDestroy((NuShaderObject *)shader);
}

extern "C" PC_SHADER_PARAMETER_LOCAL *PCShaderAllocateParameter(PC_SHADER_PARAMETER_LOCAL *base, i32 index) {
    return (PC_SHADER_PARAMETER_LOCAL *)((u8 *)base + index * 0xc + 0x1c);
}

i32 Unk_0066b8b0(void) {
    return 0;
}

struct D3dxUnknown {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
};

struct D3dxBuffer : public D3dxUnknown {
    virtual void *__stdcall GetBufferPointer();
};

// from lb1 nu2api/nu3d/unk_00694a00.cpp
static void ReleaseCom(D3dxBuffer **p) {
    if (*p) {
        (*p)->Release();
        *p = 0;
    }
}

void Unk_InlineUser_0066b8c0(D3dxBuffer **p) {
    ReleaseCom(p);
}

// from lb1 nu2api/nu3d/unk_00694a00.cpp
void Unk_0066b940(void) {
}

// A COM object, as far as these four release it.
struct Unk_lb1x006942c0_Com {
    virtual i32 __stdcall QueryInterface(const void *iid, void **out);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
};
