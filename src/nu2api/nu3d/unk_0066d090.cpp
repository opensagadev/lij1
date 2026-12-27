// nu2api/nu3d/unk_0066d090.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <stddef.h>

// TCS layout, from saga-pc gamelib/util/CRC16.h
class CRC16 {
  public:
    CRC16();
    static u32 hash(const unsigned char *, i32);
    static u32 hashInverse(const unsigned char *, i32);
};

// GLOBAL: LEGOINDY 0x00ad5910
extern u32 CRC16TablePC[256];

class ShaderBuilderGen {
  public:
    virtual ~ShaderBuilderGen();
    ShaderBuilderGen *ScalarDelete(u32 flags);
};

class Unklb1x_695_a70Gen {
  public:
    ~Unklb1x_695_a70Gen();
    Unklb1x_695_a70Gen *ScalarDelete(u32 flags);
};
struct Obj0066bc60;

void FUN_0066bc60(Obj0066bc60 *o) throw();

// The vector iterators construct and destroy these with 0x694b70/0x694b80.
struct NuShaderObject {
    i32 state;
    i32 refs;
    u32 key;
    char pad[0x5a4];
    NuShaderObject();
    ~NuShaderObject();

    void AddRef() {
        refs++;
    }

    void ShaderUnInit() {
        FUN_0066bc60((Obj0066bc60 *)this);
    }

    i32 GetMarker();
    u32 *GetKeyAddress();
};

// from saga-pc nu3d/nushaderobject_access.h, ShaderObjectKey.h
// Not paired with a LIJ1 address: the functions here need it.
static i32 NuShaderObjectBaseGetMarker(const NuShaderObject *shader) {
    return shader->state;
}

// Not paired with a LIJ1 address: the functions here need it.
static u32 *NuShaderObjectBaseGetKeyAddress(NuShaderObject *shader) {
    return &shader->key;
}

// Not paired with a LIJ1 address: the functions here need it.
static i32 PCShaderObjectGetMarkerHLSLPc(const NuShaderObject *shader) {
    return NuShaderObjectBaseGetMarker(shader);
}

// Not paired with a LIJ1 address: the functions here need it.
static u32 *PCShaderObjectGetKeyAddressHLSLPc(NuShaderObject *shader) {
    return NuShaderObjectBaseGetKeyAddress(shader);
}

// Not paired with a LIJ1 address: the functions here need it.
static i32 NuShaderObjectGetMarker(const NuShaderObject *shader) {
    return PCShaderObjectGetMarkerHLSLPc(shader);
}

// Not paired with a LIJ1 address: the functions here need it.
static u32 *NuShaderObjectGetKeyAddress(NuShaderObject *shader) {
    return PCShaderObjectGetKeyAddressHLSLPc(shader);
}

// Not paired with a LIJ1 address: the functions here need it.
inline i32 NuShaderObject::GetMarker() {
    return NuShaderObjectGetMarker(this);
}

// Not paired with a LIJ1 address: the functions here need it.
inline u32 *NuShaderObject::GetKeyAddress() {
    return NuShaderObjectGetKeyAddress(this);
}
struct Unk671b40VSA;

class Unk671b40Obj {
  public:
    Unk671b40Obj(Unk671b40VSA &a, int lang);
    virtual ~Unk671b40Obj();
};

struct UnkNameList {
    char pad0[0xa34];
    void FUN_0066f440(const char *name, i32 value);
};

// Not paired with a LIJ1 address: the functions here need it.
inline void *operator new(size_t size, VirtualStackAllocator &a, i32 = 0) throw() {
    return a.Alloc(size);
}

void operator delete(void *, VirtualStackAllocator &, i32);

class HLSLShaderBuilder : public Unk671b40Obj {
  public:
    HLSLShaderBuilder(VirtualStackAllocator &a) : Unk671b40Obj((Unk671b40VSA &)a, 0) {
    }

    virtual void SetIncludeDirectories(const char *dirs);
    virtual void SetSaveDirectory(const char *dir);
    virtual void SetProfile(i32 profile, i32 major, i32 minor);
    virtual void SetForceMode(i32 force);

    char pad04[0x20c - 4];
    UnkNameList dictionary;
    char padc40[0xc70 - 0x20c - 0xa34];
    i32 profile;
    char padc74[0xcc0 - 0xc74];
};

struct ShaderBuildView {
    bool compileInto(void *a, void *b);
};

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

class Unklb1x00695120Table {
  public:
    NuShaderObject slots[1000];
    i32 current;
    i32 f163788;

    Unklb1x00695120Table() {
        f163788 = 0;
        current = -1;
        slots[0].AddRef();
    }

    virtual ~Unklb1x00695120Table() {
    }
};

// from saga-pc nu3d/ShaderObjectKey.h: two words of the shader material
// description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
    u32 flags;
    u32 selectors;
};

struct ShaderManagerHLSL : Unklb1x00695120Table {
    HLSLShaderBuilder *compiler;
    ShaderCompilerBufferAllocator a;
    ShaderCompilerBufferAllocator b;
    ShaderManagerHLSL(VirtualStackAllocator &allocator);
    ~ShaderManagerHLSL();
    void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length, const char *pixel_text,
                                i32 pixel_length);
};

struct Unk66ca30Mgr {
    char pad0[4];
    NuShaderObject slots[1000];
    char pad1[0x16378c - 4 - 1000 * 0x5b0];
    char *dev;
    void FUN_0066cae0(u32 idx, f32 *data);
    void FUN_0066cc10(u32 idx, u32 off, f32 *data);
    void FUN_0066cd60(u32 idx, u32 first, i32 count, f32 *data);
    void FUN_0066cf20(u32 idx, u32 first, i32 count, f32 *data);
};

struct Unklb1x00692f20Mgr {
    char pad0[4];
    NuShaderObject slots[1000];
    int cur; // 0x163784
    Obj0066bc60 *Alloc(int *out_index);
};

// Not paired with a LIJ1 address: the functions here need it.
inline Obj0066bc60 *Unklb1x00692f20Mgr::Alloc(int *out_index) {
    i32 i;
    for (i = cur + 1; i < 1000; ++i) {
        if (slots[i].refs <= 0) {
            cur = i;
            slots[i].ShaderUnInit();
            *out_index = i;
            return (Obj0066bc60 *)&slots[i];
        }
    }
    for (i = 0; i < cur; ++i) {
        if (slots[i].refs <= 0) {
            cur = i;
            slots[i].ShaderUnInit();
            *out_index = i;
            return (Obj0066bc60 *)&slots[i];
        }
    }
    return 0;
}

struct Unk6954e0Ent {
    char pad0[8];
    i32 count;
    i32 kind;
    u32 flags;
    u32 reg;
    i32 mode;
    char data[0x40];
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderManagerHLSL.cpp
// FUNCTION: LEGOINDY 0x0066d090
CRC16::CRC16() {
    for (i32 i = 0; i < 256; ++i) {
        i32 value = 0;
        u32 input = i << 8;
        for (i32 bit = 0; bit < 8; ++bit) {
            if ((value ^ input) & 0x8000) {
                value = (value << 1) ^ 0x1021;
            } else {
                value <<= 1;
            }
            input <<= 1;
            value &= 0xffff;
        }
        CRC16TablePC[i] = value;
    }
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOINDY 0x0066d190
u32 CRC16::hash(const unsigned char *data, i32 length) {
    i32 crc = 0xffff;
    for (i32 i = 0; i < length; ++i) {
        crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *data++) & 0xff]) & 0xffff;
    }
    return crc;
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOINDY 0x0066d1d0
u32 CRC16::hashInverse(const unsigned char *data, i32 length) {
    data += length;
    i32 crc = 0xffff;
    for (i32 i = 0; i < length; ++i) {
        crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *--data) & 0xff]) & 0xffff;
    }
    return crc;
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

struct Unk_0066d230_s {
    u8 unk_00[0x14];
    i32 value; // 0x14
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066d210
static void NuVec4Set66d210(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

// Keeps NuVec4Set66d210 alive and static until its caller is matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_0066d210(f32 *v, f32 a) {
    NuVec4Set66d210(v, a, a, a, a);
}

// FUNCTION: LEGOINDY 0x0066d230
i32 Unk_0066d230_s::Get() {
    return value >= 0;
}

struct NUNATIVETEX {
    u8 pad0[0x7c];
    i32 value; // 0x7c
};
struct nunativetex_s;

nunativetex_s *NuTextureGetDimensions(i32 tex_id);

struct Unk0066d240Obj {
    u8 pad0[0x74];
    i16 tex74; // 0x74
    u8 pad76[0xb8 - 0x76];
    i32 tex[1]; // 0xb8
};

// FUNCTION: LEGOINDY 0x0066d240
i32 __fastcall FUN_0066d240(Unk0066d240Obj *obj, u8 layer) {
    NUNATIVETEX *tex;
    if (layer == 0 && obj->tex74 != 0) {
        tex = (NUNATIVETEX *)NuTextureGetDimensions(obj->tex74);
    } else {
        if (obj->tex[layer] == 0) {
            return 0;
        }
        tex = (NUNATIVETEX *)NuTextureGetDimensions(obj->tex[layer]);
    }
    return tex->value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOINDY 0x0066d270
i32 PC_SHADER_PARAMETER_LOCAL::GetRegisterIndex() {
    return register_index;
}

// TCS layout, from saga-pc nu2api/nu3d/ShaderManager.h (only the fields up
// to 0x18, which is what's written here; full size 0x4d8)
struct nushaderobject_s {
    i32 field0;                                   // 0x00
    i32 field1;                                   // 0x04
    u32 key;                                      // 0x08
    i32 field3;                                   // 0x0c
    PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x10
    i32 version;                                  // 0x14
    u32 compiled_state;                           // 0x18
};

typedef nushaderobject_s NUSHADEROBJECT;
struct nushaderobjectbase_s; // defined in unk_lb1x0069c950.cpp

typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader);

void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key, i32 index);

struct ShaderUniformRecord {
    const char *vertex_name;   // 0x00
    const char *fragment_name; // 0x04
    u32 pad08[2];
    u32 stage_mask;     // 0x10
    i32 register_index; // 0x14
    i32 binding_scope;  // 0x18
    u8 pad1c[0x5c - 0x1c];
};

extern ShaderUniformRecord ShaderUniformRecords[119];

extern "C" PC_SHADER_PARAMETER_LOCAL *PCShaderAllocateParameter(PC_SHADER_PARAMETER_LOCAL *base, i32 index);

struct D3DX_CONSTANT_DESCRIPTION {
    const char *name;
    i32 register_set;
    u32 register_index;
    u32 register_count;
    i32 class_kind;
    i32 type_kind;
    u32 rows;
    u32 columns;
    u32 elements;
    u32 struct_members;
    u32 bytes;
    const void *default_value;
};

struct ID3DXConstantTable {
    virtual long __stdcall v0();
    virtual long __stdcall v1();
    virtual long __stdcall v2();
    virtual long __stdcall v3();
    virtual long __stdcall v4();
    virtual long __stdcall v5();
    virtual long __stdcall GetConstantDesc(const char *handle, D3DX_CONSTANT_DESCRIPTION *desc, u32 *count);
    virtual long __stdcall v7();
    virtual long __stdcall v8();
    virtual const char *__stdcall GetConstantByName(const char *parent, const char *name);
};

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

struct Unk_0066d280_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066d280
i32 Unk_0066d280_s::Get() {
    return value;
}

struct Unk_0066d290_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x0066d290
void Unk_0066d290_s::Set(i32 v) {
    value = v;
}

struct Unk_0066d2a0_s {
    Unk_0066d2a0_s *Get();
};

// FUNCTION: LEGOINDY 0x0066d2a0
Unk_0066d2a0_s *Unk_0066d2a0_s::Get() {
    return this;
}

// FUNCTION: LEGOINDY 0x0066d2b0
i32 Unk_0066d2b0(void) {
    return g_unk009cc4c4;
}

// GLOBAL: LEGOINDY 0x00b10d50
extern u8 g_unk00b10d50[];

// FUNCTION: LEGOINDY 0x0066d2c0
u8 *Unk_0066d2c0(void) {
    return g_unk00b10d50;
}

// GLOBAL: LEGOINDY 0x029ddcf8
extern i32 g_unk029ddcf8;

// FUNCTION: LEGOINDY 0x0066d2d0
i32 Unk_0066d2d0(void) {
    return g_unk029ddcf8;
}

// FUNCTION: LEGOINDY 0x0066d2e0
static f32 *NuColourUnpackToFloats4(u32 colour, f32 *out) {
    out[0] = (f32)(colour & 0xff) / 255.0;
    out[1] = (f32)((colour >> 8) & 0xff) / 255.0;
    out[2] = (f32)((colour >> 16) & 0xff) / 255.0;
    out[3] = (f32)(colour >> 24) / 255.0;
    return out;
}

// Keeps NuColourUnpackToFloats4 alive and static until its caller is in this
// file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_0066d2e0(u32 *c, f32 *o) {
    NuColourUnpackToFloats4(c[0], o);
    NuColourUnpackToFloats4(c[1], o + 4);
    NuColourUnpackToFloats4(c[2], o + 8);
}

// Not paired with a LIJ1 address: the functions here need it.
static f32 *NuColourUnpackToFloats(u32 colour, f32 *out, f32 alpha) {
    out[0] = (f32)(colour & 0xff) / 255.0;
    out[1] = (f32)((colour >> 8) & 0xff) / 255.0;
    out[2] = (f32)((colour >> 16) & 0xff) / 255.0;
    out[3] = alpha;
    return out;
}

// Keeps NuColourUnpackToFloats alive and static until its caller (0x6964a0) is
// in this file.
struct Unklb1x00695d50Src {
    char pad[0xc8];
    u32 c[4];
    f32 a[4];
};

// GLOBAL: LEGOINDY 0x00839ec4
extern f32 g_clampMax_839ec4;
// GLOBAL: LEGOINDY 0x00839ec8
extern f64 g_clampLimit_839ec8;

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 ClampF32(f32 x) {
    return x < 0.0f ? 0.0f : (x > g_clampLimit_839ec8 ? g_clampMax_839ec4 : x);
}

// FUNCTION: LEGOINDY 0x0066d340
i32 Unk_0066d340(i32 a) {
    return a;
}

// FUNCTION: LEGOINDY 0x0066d350
i32 ClampPositiveF32(f32 x) {
    f32 r = ClampF32(x);
    return *(i32 *)&r;
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOINDY 0x0066d390
static void PCShaderSamplerWrap(i32 u_mode, u32 stage, i32 v_mode) {
    switch (u_mode) {
        case 1:
            PCDeviceSetSamplerState(stage, 1, 3);
            break;
        case 2:
            PCDeviceSetSamplerState(stage, 1, 2);
            break;
        case 3:
            PCDeviceSetSamplerState(stage, 1, 4);
            break;
        default:
            PCDeviceSetSamplerState(stage, 1, 1);
            break;
    }
    switch (v_mode) {
        case 1:
            PCDeviceSetSamplerState(stage, 2, 3);
            break;
        case 2:
            PCDeviceSetSamplerState(stage, 2, 2);
            break;
        case 3:
            PCDeviceSetSamplerState(stage, 2, 4);
            break;
        default:
            PCDeviceSetSamplerState(stage, 2, 1);
            break;
    }
}

// Keeps PCShaderSamplerWrap alive, emitted out-of-line with the original's
// convention, until its real caller (0x6964a0) is matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_0066d390(i32 u_mode, u32 stage, i32 v_mode) {
    PCShaderSamplerWrap(u_mode, stage, v_mode);
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOINDY 0x0066d410
static const char *PCShaderFindConstant(ShaderUniformRecord *uniform, ID3DXConstantTable *table, const char *name, i32 stage) {
    const char *handle;
    if (name != NULL && table != NULL) {
        handle = table->GetConstantByName(NULL, name);
    } else {
        handle = NULL;
    }
    if (handle != NULL && uniform->register_index >= 0) {
        uniform->stage_mask |= stage;
    }
    return handle;
}

// FUNCTION: LEGOINDY 0x0066d440
extern "C" void NushaderobjectNuError(void) {
}

// FUNCTION: LEGOINDY 0x0066d450
void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader, ID3DXConstantTable *vertex_constants, ID3DXConstantTable *pixel_constants) {
    i32 i;
    shader->active_parameters = NULL;
    for (i = 0; i < 119; ++i) {
        ShaderUniformRecord *uniform = &ShaderUniformRecords[i];
        ID3DXConstantTable *table = vertex_constants;
        const char *handle;
        i32 stage = 1;
        PC_SHADER_PARAMETER_LOCAL *parameter;
        D3DX_CONSTANT_DESCRIPTION description;
        u32 description_count;
        handle = PCShaderFindConstant(uniform, table, uniform->vertex_name, stage);
        if (handle == NULL) {
            table = pixel_constants;
            stage = 2;
            handle = PCShaderFindConstant(uniform, table, uniform->fragment_name, stage);
        }
        if (handle == NULL) {
            continue;
        }
        if (g_unk009cc4c4 == 4 && uniform->register_index >= 0) {
            continue;
        }
        parameter = PCShaderAllocateParameter((PC_SHADER_PARAMETER_LOCAL *)shader, i);
        parameter->metadata = (parameter->metadata & 0x0fffffff) | ((u32)stage << 28);
        description_count = 1;
        table->GetConstantDesc(handle, &description, &description_count);
        if (description.type_kind == 3) {
            if (description.class_kind == 0) {
                parameter->metadata = (parameter->metadata & 0xf1ffffff) | 0x01000000;
            } else if (description.class_kind == 1) {
                parameter->metadata = (parameter->metadata & 0xf2ffffff) | 0x02000000;
            } else if (description.class_kind == 3 || description.class_kind == 2) {
                parameter->metadata = (parameter->metadata & 0xf3ffffff) | 0x03000000;
            }
        } else if (description.type_kind == 10 || description.type_kind == 11 || description.type_kind == 12 ||
                   description.type_kind == 13 || description.type_kind == 14) {
            parameter->metadata = (parameter->metadata & 0xf4ffffff) | 0x04000000;
        }
        parameter->register_index = (i16)description.register_index;
        parameter->register_count = (u8)description.register_count;
        parameter->array_count = (u8)description.elements;
        if ((uniform->stage_mask & 1) != 0 && (description.type_kind == 10 || description.type_kind == 11 || description.type_kind == 12 ||
                                               description.type_kind == 13 || description.type_kind == 14)) {
            parameter->register_index = (i16)(description.register_index + 0x101);
        }
        if ((g_unk009cc4c4 != 4 && uniform->binding_scope != 0) || uniform->register_index < 0) {
            PC_SHADER_PARAMETER_LOCAL *previous = shader->active_parameters;
            if (previous != NULL && parameter->register_index > previous->register_index) {
                while (previous->next != NULL && previous->next->register_index <= parameter->register_index) {
                    previous = previous->next;
                }
                parameter->next = previous->next;
                previous->next = parameter;
            } else {
                parameter->next = previous;
                shader->active_parameters = parameter;
            }
        }
    }
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOINDY 0x0066d690
void NuShaderObjectCreate(NUSHADEROBJECT *shader) {
    NuShaderObjectBaseCreate((NUSHADEROBJECTBASE *)shader);
    shader->active_parameters = 0;
    shader->compiled_state = 0;
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOINDY 0x0066d6b0
void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index, const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length, i32 version) {
    NuShaderObjectBaseInit((NUSHADEROBJECTBASE *)shader, key, index);
    shader->version = version;
}
struct ShaderObjView00673f10;

void NuShaderObjectBaseReset(ShaderObjView00673f10 *shader);

// FUNCTION: LEGOINDY 0x0066d6e0
void FUN_0066d6e0(void *shader) {
    NuShaderObjectBaseReset((ShaderObjView00673f10 *)shader);
}

// GLOBAL: LEGOINDY 0x009cbd20
extern u32 g_unk009cbd20;

// FUNCTION: LEGOINDY 0x0066d6f0
u32 Unk_0066d6f0(void) {
    return (g_unk009cbd20 & 0x400) != 0 ? 3 : 2;
}

// FUNCTION: LEGOINDY 0x0066d710
u32 Unk_0066d710(void) {
    return (g_unk009cbd20 & 0x4000000) != 0 ? 3 : 2;
}

// from lb1 nu2api/nu3d/unk_0066d7f0.cpp
// FUNCTION: LEGOINDY 0x0066d7f0
static i32 Unk_0066d7f0(i32 value, i32 lo, i32 hi) {
    return value < lo ? lo : value > hi ? hi : value;
}

void Unk_InlineUser_0066d7f0(i32 *v, i32 lo, i32 hi) {
    v[0] = Unk_0066d7f0(v[0], lo, hi);
    v[1] = Unk_0066d7f0(v[1], lo, hi);
    v[2] = Unk_0066d7f0(v[2], lo, hi);
}
