// nu2api/nu3d/unk_0066c000.cpp: ported from lb1.
// nu2api/nu3d, file unknown: ShaderBuilderGen (RTTI vtable 0x86f83c; Mac
// ShaderBuilderGen::*).

#include "lb1/nu2api/nu2api_types.h"
#include <string.h>
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/numem.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct nushadermtldesc_s;

class PreInterpretor {
  public:
    void addSymbol(char const *name, char const *value, bool constant);
};

// Members with destructors (types unknown; dtors at 0x697e40, 0x699d00,
// 0x6d7440).
class ShaderBuilderUnk20c {
  public:
    ~ShaderBuilderUnk20c();
    u8 pad[0xca0 - 0x20c];
};

class ShaderBuilderUnkca0 {
  public:
    ~ShaderBuilderUnkca0();
    u8 pad[0x10];
};

class ShaderBuilderUnkcb0 {
  public:
    ~ShaderBuilderUnkcb0();
    u8 pad[4];
};

struct StringBuffer {
    char *data;
    i32 length;
    i32 pad[2];

    const char *c_str() const {
        return data;
    }

    i32 size() const {
        return length;
    }

    void clear() {
        length = 0;
    }
};

class ShaderBuilderGen {
  public:
    virtual ~ShaderBuilderGen();
    virtual void Vfn1();
    virtual void Vfn2();
    virtual void Vfn3();
    virtual void Vfn4();
    virtual void buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp);
    // 0x006725e0, a second buildHeader(): its own name tells the two apart.
    virtual void buildFilterHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp);

    void buildShaderCode(ShaderMtlDescFilter const *filter, StringBuffer *a, StringBuffer *b);
    void SetIncludeDirectories(char const *dirs);
    void SetSaveDirectory(char const *dir);

    char save_dir[0x100];     // 0x4
    char include_dirs[0x104]; // 0x104
    i32 f208;                 // 0x208
    ShaderBuilderUnk20c m20c; // 0x20c
    ShaderBuilderUnkca0 mca0; // 0xca0
    ShaderBuilderUnkcb0 mcb0; // 0xcb0
};

struct PC_SHADER_PARAMETER_LOCAL {
    i16 register_index;
    u16 unknown_02;
    u32 metadata;
    PC_SHADER_PARAMETER_LOCAL *next;
    void SetValuesByType(i32 first_element, i32 count, const f32 *values);
    void SetTransposedMatrixValues(i32 first_element, i32 count, const f32 *values);
    void SetValues(i32 first_element, i32 count, const f32 *values);
    void SetClassValues(i32 first_element, i32 count, const f32 *values);
    void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
    void FUN_lb1x006943b0(i32 first_element, i32 count, const f32 *values);
    void FUN_0066b9b0(i32 first_element, i32 count, const f32 *values);
};

struct ShaderParamTableView {
    char pad0[0x1c];
    PC_SHADER_PARAMETER_LOCAL params[1];
};

void PC_SHADER_PARAMETER_LOCAL::SetValuesByType(i32 first_element, i32 count, const f32 *values) {
    PC_SHADER_PARAMETER_LOCAL *p = this;
    switch ((i32)(p->metadata << 4) >> 28) {
        case 1:
            p->SetValues(first_element, count, values);
            return;
        case 2:
            p->SetClassValues(first_element, count, values);
            return;
        case 3:
            p->SetMatrixValues(first_element, count, values);
            return;
        case 4:
            return;
    }
}

// from lb1 nu2api/nu3d/unk_00694a00.cpp
void PC_SHADER_PARAMETER_LOCAL::FUN_0066b9b0(i32 first_element, i32 count, const f32 *values) {
    switch ((i32)(metadata << 4) >> 28) {
        case 1:
            SetValues(first_element, count, values);
            return;
        case 2:
            SetClassValues(first_element, count, values);
            return;
        case 3:
            SetTransposedMatrixValues(first_element, count, values);
            return;
        case 4:
            return;
    }
}

extern "C" void NudxFw_D3DBeginCriticalSection(void);

extern "C" void NudxFw_D3DEndCriticalSection(void);

struct ComLike {
    struct VT {
        void *s0;
        void *s1;
        void(__stdcall *release)(ComLike *);
    } *vt;
};

struct Obj0066bc60 {
    char pad0[0x5b0];
    ComLike *a;
    ComLike *b;
};

struct D3dxUnknown {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
};

struct D3dxBuffer : public D3dxUnknown {
    virtual void *__stdcall GetBufferPointer();
};

struct ID3DXConstantTable : public D3dxUnknown {};
struct NUSHADEROBJECT;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

struct PCShaderObjectView {
    char pad0[0x5b0];
    IDirect3DVertexShader9 *vertex_shader; // 0x5b0
    IDirect3DPixelShader9 *pixel_shader;   // 0x5b4
};

extern "C" __declspec(dllimport) void __stdcall Sleep(ULONG ms);

extern "C" void PCDeviceCreateVertexShader(const u32 *function, IDirect3DVertexShader9 **shader);

extern "C" void PCDeviceCreatePixelShader(const u32 *function, IDirect3DPixelShader9 **shader);

void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index, const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length, i32 version);

void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader, ID3DXConstantTable *vertex_constants, ID3DXConstantTable *pixel_constants);

int bgProcIsBgThread(void);

u8 PcGetFlag009d0cd0(void);

void PCShaderObjectInitHLSLPc(NUSHADEROBJECT *shader, const u32 *key, i32 index, const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length, i32 version) {
    NuShaderObjectInit(shader, key, index, vertex_source, vertex_length, pixel_source, pixel_length, version);
    D3dxBuffer *vertex_code = NULL;
    D3dxBuffer *pixel_code = NULL;
    D3dxBuffer *errors = NULL;
    ID3DXConstantTable *vertex_constants = NULL;
    ID3DXConstantTable *pixel_constants = NULL;
    const char *vertex_profile;
    const char *pixel_profile;
    u32 flags;
    switch (version) {
        case 1:
            vertex_profile = "vs_1_1";
            pixel_profile = "ps_1_1";
            break;
        case 2:
            vertex_profile = "vs_2_0";
            pixel_profile = "ps_2_0";
            break;
        case 3:
            vertex_profile = "vs_2_a";
            pixel_profile = "ps_2_a";
            break;
        default:
            vertex_profile = "vs_3_0";
            pixel_profile = "ps_3_0";
            break;
    }
    flags = 0x200;
    if (version < 2) {
        flags = 0x10200;
    }
    if (D3DXCompileShader(vertex_source, vertex_length, NULL, NULL, "vertexProgram", vertex_profile, flags, (ID3DXBuffer **)&vertex_code,
                          (ID3DXBuffer **)&errors, &vertex_constants) != 0) {
        if (vertex_code != NULL) {
            vertex_code->Release();
            vertex_code = NULL;
        }
        if (errors != NULL) {
            errors->Release();
            errors = NULL;
        }
        if (vertex_constants != NULL) {
            vertex_constants->Release();
        }
        return;
    }
    if (pixel_source != NULL) {
        if (D3DXCompileShader(pixel_source, pixel_length, NULL, NULL, "fragmentProgram", pixel_profile, flags, (ID3DXBuffer **)&pixel_code,
                              (ID3DXBuffer **)&errors, &pixel_constants) != 0) {
            errors->GetBufferPointer();
            if (vertex_code != NULL) {
                vertex_code->Release();
                vertex_code = NULL;
            }
            if (pixel_code != NULL) {
                pixel_code->Release();
                pixel_code = NULL;
            }
            if (errors != NULL) {
                errors->Release();
                errors = NULL;
            }
            if (pixel_constants != NULL) {
                pixel_constants->Release();
            }
            return;
        }
    }
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreateVertexShader((const u32 *)vertex_code->GetBufferPointer(), &((PCShaderObjectView *)shader)->vertex_shader);
    NudxFw_D3DEndCriticalSection();
    if (pixel_source != NULL) {
        if (bgProcIsBgThread() && PcGetFlag009d0cd0()) {
            Sleep(10);
        }
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreatePixelShader((const u32 *)pixel_code->GetBufferPointer(), &((PCShaderObjectView *)shader)->pixel_shader);
        NudxFw_D3DEndCriticalSection();
    }
    PCShaderProbeHLSLConstants(shader, vertex_constants, pixel_constants);
    if (vertex_code != NULL) {
        vertex_code->Release();
        vertex_code = NULL;
    }
    if (pixel_code != NULL) {
        pixel_code->Release();
        pixel_code = NULL;
    }
    if (errors != NULL) {
        errors->Release();
        errors = NULL;
    }
    if (vertex_constants != NULL) {
        vertex_constants->Release();
        vertex_constants = NULL;
    }
    if (pixel_constants != NULL) {
        pixel_constants->Release();
        pixel_constants = NULL;
    }
}

struct Objlb1x00694630;

struct Objlb1x00694630 {
    u8 pad0[0x5b0 - 0x0];
    IDirect3DVertexShader9 *a; // 0x5b0
    IDirect3DPixelShader9 *b;  // 0x5b4
};

struct IDirect3DVertexShader9 : public D3dxUnknown {};

// from lb1 nu2api/nu3d/unk_006949d0.cpp
static void ReleaseCom(IDirect3DVertexShader9 **p) {
    if (*p) {
        (*p)->Release();
        *p = 0;
    }
}

struct IDirect3DPixelShader9 : public D3dxUnknown {};

void FUN_0066d6e0(void *p);

// from lb1 nu2api/nu3d/unk_006949d0.cpp
void FUN_0066bc60(Objlb1x00694630 *o) {
    NudxFw_D3DBeginCriticalSection();
    ReleaseCom(&o->a);
    ReleaseCom((IDirect3DVertexShader9 **)&o->b);
    NudxFw_D3DEndCriticalSection();
    FUN_0066d6e0(o);
}

struct Obj0066bc60_66bc60 {
    u8 gap0[0x5b0 - 0x0];
    IDirect3DVertexShader9 *a;
    IDirect3DPixelShader9 *b;
};

void ReleaseCom(D3dxBuffer **p);
void FUN_00696130(void *p);

struct Unk_lb1x006947c0_s {
    u8 unk_00[0x15];
    u8 value; // 0x15
    i32 Get();
};

struct Unk_0066bdd0Info {
    u8 unk_00[0x1ba];
    u8 flags; // 0x1ba
};

struct Unk_0066bdd0_s {
    Unk_0066bdd0Info *info; // 0x0
    u8 unk_04[0xc];
    u8 disabled; // 0x10
    i32 Get();
};

// from lb1 nu2api/nu3d/unk_0066c000.cpp
void ShaderParamSetValuesByIndex(ShaderParamTableView *t, i32 index, i32 first_element, i32 count, const f32 *values) {
    PC_SHADER_PARAMETER_LOCAL *p = &t->params[index];
    if (p->register_index >= 0) {
        switch ((i32)(p->metadata << 4) >> 28) {
            case 1:
                p->SetValues(first_element, count, values);
                break;
            case 2:
                p->SetClassValues(first_element, count, values);
                break;
            case 3:
                p->SetMatrixValues(first_element, count, values);
                break;
            case 4:
                return;
            default:
                break;
        }
    }
}

i32 Unk_0066bdd0_s::Get() {
    if (disabled != 0) {
        return 0;
    }
    return info->flags & 1;
}

static __declspec(noinline) void Unk_0066bdf0(i32 *p) {
    p[0] = 0;
}

static __declspec(noinline) i32 Unk_0066be00(i32 *a, i32 *b) {
    return *a == *b;
}

// Keeps the two functions above alive and static until their callers are
// matched.
i32 Unk_InlineUser_0066bdf0(i32 *a, i32 *b) {
    Unk_0066bdf0(a);
    return Unk_0066be00(a, b);
}

void FUN_0066b110(u32 *out, u32 a, u32 b);

struct ShaderObjectKey {
    u32 value; // 0x0
    ShaderObjectKey(u32 a, u32 b);
};

ShaderObjectKey::ShaderObjectKey(u32 a, u32 b) {
    value = 0;
    FUN_0066b110(&value, a, b);
}

struct Unk_0066be40_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_0066be40_s::Get() {
    return value;
}

struct Unk_0066be50_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0066be50_s::Get() {
    return value;
}

struct Unk_0066be60_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    void Set();
};

void Unk_0066be60_s::Set() {
    value = 0;
}

struct Unk_0066be70_s {
    u8 unk_00[0xa60];
    u8 value; // 0xa60
    u8 Get();
};

u8 Unk_0066be70_s::Get() {
    return value;
}

struct Unk_0066be80_s {
    u8 unk_00[0xa64];
    i32 value; // 0xa64
    i32 Get();
};

i32 Unk_0066be80_s::Get() {
    return value;
}

ShaderBuilderGen::~ShaderBuilderGen() {
    f208 = 0;
}

struct Unk_0066bf10_s : ShaderMtlDescFilter {
    Unk_0066bf10_s(nushadermtldesc_s const *desc, i32 a, i32 b);
};

Unk_0066bf10_s::Unk_0066bf10_s(nushadermtldesc_s const *desc, i32 a, i32 b) : ShaderMtlDescFilter(desc, 0, a, b) {
}

struct Unk_0066bf40_s {
    u8 unk_00[0xa60];
    u8 value; // 0xa60
    void Set(u8 v);
};

void Unk_0066bf40_s::Set(u8 v) {
    value = v;
}

void ShaderBuilderGen::SetIncludeDirectories(char const *dirs) {
    strcpy(include_dirs, dirs);
}

void ShaderBuilderGen::SetSaveDirectory(char const *dir) {
    strcpy(save_dir, dir);
}

struct ShaderBuilderFlagView {
    char pad0[0xc6c];
    char flag;
    void SetFlag(char v);
};

struct ShaderBuilderSub {
    void FUN_0066f3f0();
};

struct ShaderBuilderFwdView {
    char pad0[0x20c];
    ShaderBuilderSub sub;
    void FUN_0066bfb0();
};

void ShaderBuilderFwdView::FUN_0066bfb0() {
    sub.FUN_0066f3f0();
}

struct UnkNameList {
    void FUN_0066f440(const char *name, i32 value);
};

struct ShaderBuilderNameView {
    char pad0[0x20c];
    UnkNameList names;
    void FUN_0066bfc0(const char *name, i32 value);
};

void ShaderBuilderNameView::FUN_0066bfc0(const char *name, i32 value) {
    names.FUN_0066f440(name, value);
}

void ShaderBuilderFlagView::SetFlag(char v) {
    flag = v;
}

struct Unk_0066bfe0_s {
    u8 unk_00[0xc6c];
    u8 value; // 0xc6c
    u8 Get();
};

u8 Unk_0066bfe0_s::Get() {
    return value;
}

struct Unk_0066bff0_s {
    u8 unk_00[0xc70];
    i32 value; // 0xc70
    i32 Get();
};

i32 Unk_0066bff0_s::Get() {
    return value;
}

void ShaderBuilderGen::buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp) {
    ShaderMtlDescFilter filter(desc, 0, 0, 0);
    buildFilterHeader(&filter, interp);
}

void FUN_0066b860(char *shader);

struct NuShaderObject {
    i32 unk_00;
    i32 refs; // 0x04
    u32 key;
    u8 padc[0x5b8 - 0xc];
    u32 flags;
    NuShaderObject();
    ~NuShaderObject();
    void InitHLSL(const u32 *key, i32 index, const char *vertex_source, i32 vertex_length, const char *pixel_source, i32 pixel_length,
                  i32 version);

    void AddRef() {
        refs++;
    }
};

class Unklb1x00695120Table {
  public:
    Unklb1x00695120Table();
    virtual ~Unklb1x00695120Table();
    Unklb1x00695120Table *Destroy(u32 flags);
    NuShaderObject elems[1000];
    i32 unk_163784;
    i32 unk_163788;
};

struct Unk_0066c070_s {
    i32 value; // 0x0
    i32 Get();
};
struct Unk671b40VSA;
struct VirtualStackAllocator;

class Unk671b40Obj {
  public:
    Unk671b40Obj(Unk671b40VSA &a, int lang);
    virtual ~Unk671b40Obj();
};

class HLSLShaderBuilder : public Unk671b40Obj {
  public:
    HLSLShaderBuilder(VirtualStackAllocator &a);
    virtual void SetIncludeDirectories(const char *dirs);
    virtual void SetSaveDirectory(const char *dir);
    virtual void SetProfile(i32 profile, i32 major, i32 minor);
    virtual void SetForceMode(i32 force);
};

HLSLShaderBuilder::HLSLShaderBuilder(VirtualStackAllocator &a) : Unk671b40Obj((Unk671b40VSA &)a, 0) {
}

i32 Unk_0066c070_s::Get() {
    return value >= 0;
}

static __declspec(noinline) void Unk_0066c080(i32 *p) {
    p[1]++;
}

static __declspec(noinline) i32 Unk_0066c090(i32 *p) {
    return p[1];
}

static __declspec(noinline) i32 Unk_0066c0a0(i32 *p) {
    return p[0];
}

static __declspec(noinline) char *Unk_0066c0b0(char *p) {
    return p + 8;
}

// Keeps the four accessors above alive and static until their callers are
// matched.
i32 Unk_InlineUser_0066c090(i32 *p) {
    Unk_0066c080(p);
    return Unk_0066c090(p) + Unk_0066c0a0(p) + *Unk_0066c0b0((char *)p);
}

struct Unk_0066c0c0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0066c0c0_s::Get() {
    return value >= 0;
}

static __declspec(noinline) i32 Unk_0066c0d0(i32 *p) {
    return p[0];
}

static __declspec(noinline) void Unk_0066c0e0(i32 *p) {
    p[1]++;
}

static __declspec(noinline) i32 Unk_0066c0f0(i32 *p) {
    return p[1];
}

static __declspec(noinline) char *Unk_0066c100(char *p) {
    return p + 8;
}

// Keeps the four accessors above alive and static until their callers are
// matched.
i32 Unk_InlineUser_0066c0d0(i32 *p) {
    Unk_0066c0e0(p);
    return Unk_0066c0d0(p) + Unk_0066c0f0(p) + *Unk_0066c100((char *)p);
}

struct Unk_0066c110_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0066c110_s::Get() {
    return value >= 0;
}

static __declspec(noinline) i32 Unk_0066c120(i32 *p) {
    return p[0];
}

static __declspec(noinline) void Unk_0066c130(i32 *p) {
    p[1]++;
}

static __declspec(noinline) char *Unk_0066c140(char *p) {
    return p + 8;
}

static __declspec(noinline) i32 Unk_0066c150(i32 *p) {
    return p[1];
}

// Keeps the four accessors above alive and static until their callers are
// matched.
i32 Unk_InlineUser_0066c120(i32 *p) {
    Unk_0066c130(p);
    return Unk_0066c120(p) + Unk_0066c150(p) + *Unk_0066c140((char *)p);
}

struct Unk_00694b60Elem { // size 0xc
    i16 value;
    u8 unk_02[0xa];
};

struct Unk_0066c160_s {
    u8 unk_00[0x1c];
    Unk_00694b60Elem elems[1]; // 0x1c
};

static __declspec(noinline) i32 Unk_0066c160(Unk_0066c160_s *p, i32 index) {
    return p->elems[index].value >= 0;
}

// Keeps Unk_0066c160 alive and static until its caller is in this file.
i32 Unk_InlineUser_0066c160(Unk_0066c160_s *p, i32 index) {
    return Unk_0066c160(p, index) + Unk_0066c160(p, index + 1);
}

// Incremental-link thunk to NuShaderObjectDestroy.
void FUN_0066b890(void *shader);

NuShaderObject::NuShaderObject() {
    FUN_0066b860((char *)this);
}

NuShaderObject::~NuShaderObject() {
    FUN_0066b890(this);
}

void NuShaderObject::InitHLSL(const u32 *key, i32 index, const char *vertex_source, i32 vertex_length, const char *pixel_source,
                              i32 pixel_length, i32 version) {
    PCShaderObjectInitHLSLPc((NUSHADEROBJECT *)this, key, index, vertex_source, vertex_length, pixel_source, pixel_length, version);
}

struct Unklb1x_694_f70Slot {
    char pad0[0x5ac];
    u32 flags;
};

struct Unklb1x_694_f70Mgr {
    char pad0[0x16378c];
    ShaderBuilderGen *gen;
    StringBuffer b0;
    StringBuffer b1;
    bool Build(ShaderMtlDescFilter *filter, bool c, Unklb1x_694_f70Slot *slot, u32 key);
    void AdaptDescriptor(struct AdaptDesc *desc, struct AdaptMaterial *material);
};

struct AdaptDesc {
    u32 flags; // 0x00
    char pad4[0x38 - 4];
    i32 lightmap_tid1; // 0x38
    char pad3c[0x88 - 0x3c];
    f32 shininess; // 0x88
    char pad8c[0x13c - 0x8c];
    u32 vertex_format; // 0x13c
    char pad140[0x1b4 - 0x140];
    u8 bits1b4_low : 4; // 0x1b4
    u8 count1b4 : 3;
    u8 bit1b4 : 1;
    char pad1b5[3];
    u32 layer_flags;  // 0x1b8
    u32 layer_flags2; // 0x1bc
};

struct AdaptMaterial {
    char pad0[0x40];
    u32 attribs; // 0x40
};

struct Unk_lb1x00694bc0_s {
    i32 value; // 0x0
    i32 Get();
};

struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
class NuShaderObject_66c1c0;

struct PC_SHADER_PARAMETER_LOCAL_66c1c0 { // size 0xc
    i16 register_index;                   // 0x0
    u16 unknown_02;                       // 0x2

    union { // size 0x4
        u32 metadata;

        struct {               // size 0x4
            u8 register_count; // 0x4
            u8 array_count;    // 0x5
            u8 semantic;       // 0x6
            u8 type_stage;     // 0x7
        };
    }; // 0x4

    PC_SHADER_PARAMETER_LOCAL_66c1c0 *next; // 0x8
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
    PC_SHADER_PARAMETER_LOCAL_66c1c0 *GetNext();
    void SetNext(PC_SHADER_PARAMETER_LOCAL_66c1c0 *parameter);
    void SetMatrixValue(i32 first_element, const f32 *values);
    void SetElementValues(i32 index, const f32 *values);
    i32 IsBound();
    void SetClassValues(i32 first_element, i32 count, const f32 *values);
#endif
};

extern "C" void PCShaderObjectCreateHLSLPc(NuShaderObject_66c1c0 *);

extern "C" void PCShaderObjectDestroyHLSLPc(NuShaderObject_66c1c0 *);

class NuShaderObject_66c1c0 { // size 0x4d8
  public:
    NuShaderObject_66c1c0() {
        PCShaderObjectCreateHLSLPc(this);
    }

    ~NuShaderObject_66c1c0() {
        PCShaderObjectDestroyHLSLPc(this);
    }

    i32 marker;                                          // 0x000
    i32 ref_count;                                       // 0x004
    u32 key;                                             // 0x008
    u32 base_state;                                      // 0x00c
    PC_SHADER_PARAMETER_LOCAL_66c1c0 *active_parameters; // 0x010
    i32 version;                                         // 0x014
    u32 compiled_state;                                  // 0x018
    PC_SHADER_PARAMETER_LOCAL_66c1c0 parameters[100];    // 0x01c
    struct IDirect3DVertexShader9 *vertex_shader;        // 0x4cc
    struct IDirect3DPixelShader9 *pixel_shader;          // 0x4d0
    u32 stage_flags;                                     // 0x4d4

    void ShaderUnInit();
    bool HasMarker() const;
    void BindShaders();
    void IncRefCount();
    void DecRefCount();
    i32 GetRefCount() const;
    u32 *GetKeyAddress();
    void InitHLSL(const u32 *key, i32 index, const char *vertex_source, i32 vertex_length, const char *pixel_source, i32 pixel_length,
                  i32 version);
    i32 GetMarker();
};

static i32 NuShaderObjectBaseGetMarker(const NuShaderObject_66c1c0 *shader) {
    return shader->marker;
}

static i32 PCShaderObjectGetMarkerHLSLPc(const NuShaderObject_66c1c0 *shader) {
    return NuShaderObjectBaseGetMarker(shader);
}

static i32 NuShaderObjectGetMarker(const NuShaderObject_66c1c0 *shader) {
    return PCShaderObjectGetMarkerHLSLPc(shader);
}

// from saga-pc nu2api/ShaderManagerHLSL.cpp
i32 NuShaderObject_66c1c0::GetMarker() {
    return NuShaderObjectGetMarker(this);
}

extern i32 PCDeviceHardwareVertexProcessingPC;

// from lb1 nu2api/nu3d/unk_006951b0.cpp
i32 Unk_0066c1d0(void) {
    return PCDeviceHardwareVertexProcessingPC;
}

void NuShaderObjectIncRef(NuShaderObject *shader);

// The slots of the shader manager; the derived class compiles into them.
template <class T> class ShaderManagerTemplate {
  public:
    T slots[1000];
    i32 current;
    i32 f163788;

    ShaderManagerTemplate() {
        f163788 = 0;
        current = -1;
        NuShaderObjectIncRef(&slots[0]);
    }

    virtual ~ShaderManagerTemplate() {
    }

    virtual bool CreateShader(ShaderMtlDescFilter *filter, bool c, T *slot, u32 key) {
        return false;
    }

    virtual void AdaptDescriptor(nushadermtldesc_s *shader_desc, numtl_s *mtl) {
    }
};

// from saga-pc nu3d/ShaderObjectKey.h: two words of the shader material
// description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
    u32 flags;
    u32 selectors;
};

struct ShaderManagerHLSL : ShaderManagerTemplate<NuShaderObject> {
    HLSLShaderBuilder *compiler;
    ShaderCompilerBufferAllocator a;
    ShaderCompilerBufferAllocator b;
    ShaderManagerHLSL(VirtualStackAllocator &allocator);
    ~ShaderManagerHLSL();
    bool CreateShader(ShaderMtlDescFilter *filter, bool c, NuShaderObject *slot, u32 key);
    void AdaptDescriptor(nushadermtldesc_s *shader_desc, numtl_s *mtl);
    void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length, const char *pixel_text,
                                i32 pixel_length);
    void FUN_006954e0(u32 idx, f32 *data);
    void FUN_00695610(u32 idx, u32 off, f32 *data);
    void FUN_00695760(u32 idx, u32 first, i32 count, f32 *data);
    void FUN_00695920(u32 idx, u32 first, i32 count, f32 *data);
    void FUN_0066cae0(u32 idx, f32 *data);
    void FUN_0066cc10(u32 idx, u32 off, f32 *data);
    void FUN_0066cd60(u32 idx, u32 first, i32 count, f32 *data);
    void FUN_0066cf20(u32 idx, u32 first, i32 count, f32 *data);
};

// from lb1 nu2api/nu3d/unk_006951b0.cpp
// after saga-pc nu2api/ShaderObjectKey_pc.cpp
void ShaderManagerHLSL::AdaptDescriptor(nushadermtldesc_s *shader_desc, numtl_s *mtl) {
    AdaptDesc *desc = (AdaptDesc *)shader_desc;
    AdaptMaterial *material = (AdaptMaterial *)mtl;
    if ((desc->vertex_format & 0x4000000) != 0) {
        desc->layer_flags |= 0x80000000;
        desc->flags |= 0x200000;
    }
    desc->flags &= 0xffbfffff;
    desc->layer_flags &= 0xfffdffff;
    switch (*(i32 *)((char *)compiler + 0xc70)) {
        case 3:
            desc->flags &= 0xff77dffb;
            desc->layer_flags &= 0xe7fadffb;
            break;
        case 2:
            desc->flags &= 0xff7efffb;
            desc->layer_flags &= 0xbffbfffb;
            if ((desc->flags & 0x20) != 0) {
                desc->flags &= ~8;
                desc->layer_flags &= ~8;
            }
            if ((desc->flags & 0x20) != 0) {
                desc->flags &= 0xfffdffff;
                desc->layer_flags &= 0xffff7fff;
            }
            if ((desc->flags & 0x20) != 0) {
                desc->flags &= ~3;
                desc->layer_flags &= ~3;
            }
            if ((desc->flags & 0x20000) != 0 || (desc->layer_flags & 0x8000) != 0) {
                desc->flags &= ~8;
                desc->layer_flags &= ~8;
            }
            if ((desc->flags & 3) != 0) {
                desc->flags &= 0xbfffffef;
                desc->layer_flags &= 0xfdffffef;
            }
            if ((desc->flags & 2) != 0) {
                desc->flags = (desc->flags & ~2) | 1;
                desc->layer_flags = (desc->layer_flags & ~2) | 1;
            }
            if ((desc->flags & 0x60) == 0x60) {
                desc->flags &= ~1;
                desc->layer_flags &= ~1;
            }
            if ((desc->flags & 0x80) != 0) {
                desc->flags &= ~1;
                desc->layer_flags &= ~1;
            }
            if ((desc->flags & 0x25) == 0x25) {
                desc->flags &= ~1;
                desc->layer_flags &= ~1;
            }
            if ((desc->flags & 1) != 0 && desc->lightmap_tid1 != 0) {
                desc->flags &= ~1;
                desc->layer_flags &= ~1;
            }
            desc->flags &= 0xffff9bff;
            desc->layer_flags &= 0xffff9bff;
            if ((desc->layer_flags & 8) != 0 && (desc->layer_flags & 0x80000) != 0) {
                desc->layer_flags &= ~3;
            }
            desc->flags &= 0xfdffffef;
            desc->layer_flags &= 0xffefffef;
            if ((desc->flags & 0x49) == 0x49) {
                desc->flags &= ~1;
                desc->layer_flags &= ~1;
            }
            if ((desc->flags & 0x100) != 0 && (desc->flags & 8) != 0) {
                desc->flags &= ~8;
                desc->layer_flags &= ~8;
            }
            if ((desc->flags & 0x80201000) == 0x80201000) {
                desc->flags &= ~9;
                desc->layer_flags &= ~9;
            }
            desc->flags &= 0xfff7ffff;
            desc->layer_flags &= 0xe7feffff;
            desc->layer_flags2 &= 0xffffffe7;
            if ((desc->layer_flags2 & 0x1000) != 0) {
                desc->layer_flags &= ~0x20;
            }
            if (desc->count1b4 > 0 || (desc->bit1b4 > 0) > 0) {
                desc->flags &= ~8;
                desc->layer_flags &= ~8;
            }
            break;
        case 1: {
            bool layer = (desc->layer_flags & 0x400) != 0;
            if ((desc->layer_flags & 0x20000200) == 0) {
                desc->flags &= ~0x400;
                desc->layer_flags &= ~0x400;
            }
            if (layer && (desc->layer_flags & 0x400) == 0 && (material->attribs & 0x700000) != 0x100000) {
                material->attribs &= 0x807fffff;
            }
            if ((desc->flags & 0x4000) != 0) {
                desc->shininess = (f32)(desc->shininess * (f64)0.4f);
            }
            desc->layer_flags &= 0xffff9ffc;
            desc->flags &= 0xffff9ffc;
            if ((desc->flags & 0x10000) == 0) {
                if ((desc->flags & 0x20) != 0) {
                    desc->flags &= ~8;
                    desc->layer_flags &= ~8;
                }
            } else {
                desc->flags &= ~0x20;
                desc->layer_flags &= ~0x20;
            }
            if ((desc->flags & 3) != 0) {
                desc->flags &= ~8;
                desc->layer_flags &= ~8;
            }
            desc->flags &= 0xf916fffb;
            desc->layer_flags &= 0x27c8fffb;
            if ((desc->layer_flags & 0x4000000) != 0) {
                desc->flags &= ~0x28;
                desc->layer_flags &= ~0x28;
            }
            break;
        }
    }
    if (*((char *)compiler + 0xc6c) != 0) {
        desc->flags &= 0xfffffbd7;
        desc->layer_flags &= 0xfffffbd7;
    }
}

struct Obj00694660;
void FUN_0066bc60(Obj00694660 *o) throw();

// from lb1 nu2api/nu3d/unk_006951b0.cpp
ShaderManagerHLSL::~ShaderManagerHLSL() {
    for (i32 i = 0; i < 1000; i++) {
        if (slots[i].unk_00 >= 0) {
            FUN_0066bc60((Obj00694660 *)&slots[i]);
        }
    }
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
struct ShaderUniformRecord;
extern ShaderUniformRecord ShaderUniformRecords[118];
char *FUN_006930a0(void);

template <class T> void Unk_006951a0(T *shader) {
}

struct Unk_00694b60_s {
    u8 unk_00[0x1c];
    Unk_00694b60Elem elems[1]; // 0x1c
};

i32 Unk_00694b60(Unk_00694b60_s *p, i32 index);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

void FUN_00694740(struct ShaderParamTableView *t, i32 index, i32 first_element, i32 count, const f32 *values);

template <class T> struct ShaderManagerTemplate_66c740 {
    virtual bool CreateShader(const struct PC_SHADER_MATERIAL_FILTER *filter, bool a, T *shader, i32 b);
    virtual void AdaptDescriptor(const nushadermtldesc_s *desc, const struct numtl_s *mtl);
};

template <>
bool ShaderManagerTemplate_66c740<NuShaderObject>::CreateShader(const struct PC_SHADER_MATERIAL_FILTER *filter, bool a,
                                                                NuShaderObject *shader, i32 b) {
    return false;
}

template <> void ShaderManagerTemplate_66c740<NuShaderObject>::AdaptDescriptor(const nushadermtldesc_s *desc, const struct numtl_s *mtl) {
}
