// nu2api/nu3d/unk_0066c000.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d, file unknown: ShaderBuilderGen (RTTI vtable 0x86f83c; Mac
// ShaderBuilderGen::*).

#include "lb1/nu2api/nu2api_types.h"
#include <string.h>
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
};

struct ShaderParamTableView {
    char pad0[0x1c];
    PC_SHADER_PARAMETER_LOCAL params[1];
};

// FUNCTION: LEGOINDY 0x0066b970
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

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);

struct ComLike {
    struct VT {
        void *s0;
        void *s1;
        void(__stdcall *release)(ComLike *);
    } *vt;
};

struct Obj0066bc60 {
    char pad0[0x5a4];
    ComLike *a;
    ComLike *b;
};

struct D3dxUnknown {
    virtual long __stdcall QueryInterface(const void *iid, void **object);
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
    char pad0[0x5a4];
    IDirect3DVertexShader9 *vertex_shader; // 0x5a4
    IDirect3DPixelShader9 *pixel_shader;   // 0x5a8
};

extern "C" long __stdcall D3DXCompileShader(const char *source, u32 length, const void *defines, void *include, const char *function_name,
                                            const char *profile, u32 flags, D3dxBuffer **shader, D3dxBuffer **errors,
                                            ID3DXConstantTable **constants);

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void PCDeviceCreateVertexShader(const unsigned long *function, IDirect3DVertexShader9 **shader);

extern "C" void PCDeviceCreatePixelShader(const unsigned long *function, IDirect3DPixelShader9 **shader);

void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index, const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length, i32 version);

void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader, ID3DXConstantTable *vertex_constants, ID3DXConstantTable *pixel_constants);

int bgProcIsBgThread(void);

u8 PcGetFlag009d0cd0(void);

// Not paired with a LIJ1 address: the functions here need it.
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
    if (D3DXCompileShader(vertex_source, vertex_length, NULL, NULL, "vertexProgram", vertex_profile, flags, &vertex_code, &errors,
                          &vertex_constants) != 0) {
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
        if (D3DXCompileShader(pixel_source, pixel_length, NULL, NULL, "fragmentProgram", pixel_profile, flags, &pixel_code, &errors,
                              &pixel_constants) != 0) {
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
    PCDeviceCreateVertexShader((const unsigned long *)vertex_code->GetBufferPointer(), &((PCShaderObjectView *)shader)->vertex_shader);
    NudxFw_D3DEndCriticalSection();
    if (pixel_source != NULL) {
        if (bgProcIsBgThread() && PcGetFlag009d0cd0()) {
            Sleep(10);
        }
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreatePixelShader((const unsigned long *)pixel_code->GetBufferPointer(), &((PCShaderObjectView *)shader)->pixel_shader);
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
// FUNCTION: LEGOINDY 0x0066bcc0
void FUN_0066bcc0(ShaderParamTableView *t, i32 index, i32 first_element, i32 count, const f32 *values) {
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

// FUNCTION: LEGOINDY 0x0066bdd0
i32 Unk_0066bdd0_s::Get() {
    if (disabled != 0) {
        return 0;
    }
    return info->flags & 1;
}

// FUNCTION: LEGOINDY 0x0066bdf0
static __declspec(noinline) void Unk_0066bdf0(i32 *p) {
    p[0] = 0;
}

// FUNCTION: LEGOINDY 0x0066be00
static __declspec(noinline) i32 Unk_0066be00(i32 *a, i32 *b) {
    return *a == *b;
}

// Keeps the two functions above alive and static until their callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_0066bdf0(i32 *a, i32 *b) {
    Unk_0066bdf0(a);
    return Unk_0066be00(a, b);
}

void FUN_0066b110(u32 *out, u32 a, u32 b);

struct ShaderObjectKey {
    u32 value; // 0x0
    ShaderObjectKey(u32 a, u32 b);
};

// FUNCTION: LEGOINDY 0x0066be10
ShaderObjectKey::ShaderObjectKey(u32 a, u32 b) {
    value = 0;
    FUN_0066b110(&value, a, b);
}

struct Unk_0066be40_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066be40
i32 Unk_0066be40_s::Get() {
    return value;
}

struct Unk_0066be50_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066be50
i32 Unk_0066be50_s::Get() {
    return value;
}

struct Unk_0066be60_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    void Set();
};

// FUNCTION: LEGOINDY 0x0066be60
void Unk_0066be60_s::Set() {
    value = 0;
}

struct Unk_0066be70_s {
    u8 unk_00[0xa60];
    u8 value; // 0xa60
    u8 Get();
};

// FUNCTION: LEGOINDY 0x0066be70
u8 Unk_0066be70_s::Get() {
    return value;
}

struct Unk_0066be80_s {
    u8 unk_00[0xa64];
    i32 value; // 0xa64
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066be80
i32 Unk_0066be80_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x0066be90
ShaderBuilderGen::~ShaderBuilderGen() {
    f208 = 0;
}

struct Unk_0066bf10_s : ShaderMtlDescFilter {
    Unk_0066bf10_s(nushadermtldesc_s const *desc, i32 a, i32 b);
};

// FUNCTION: LEGOINDY 0x0066bf10
Unk_0066bf10_s::Unk_0066bf10_s(nushadermtldesc_s const *desc, i32 a, i32 b) : ShaderMtlDescFilter(desc, 0, a, b) {
}

struct Unk_0066bf40_s {
    u8 unk_00[0xa60];
    u8 value; // 0xa60
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0066bf40
void Unk_0066bf40_s::Set(u8 v) {
    value = v;
}

// SYNTHETIC: LEGOINDY 0x0066bf50 ShaderBuilderGen::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x0066bf70
void ShaderBuilderGen::SetIncludeDirectories(char const *dirs) {
    strcpy(include_dirs, dirs);
}

// FUNCTION: LEGOINDY 0x0066bf90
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

// FUNCTION: LEGOINDY 0x0066bfb0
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

// FUNCTION: LEGOINDY 0x0066bfc0
void ShaderBuilderNameView::FUN_0066bfc0(const char *name, i32 value) {
    names.FUN_0066f440(name, value);
}

// FUNCTION: LEGOINDY 0x0066bfd0
void ShaderBuilderFlagView::SetFlag(char v) {
    flag = v;
}

struct Unk_0066bfe0_s {
    u8 unk_00[0xc6c];
    u8 value; // 0xc6c
    u8 Get();
};

// FUNCTION: LEGOINDY 0x0066bfe0
u8 Unk_0066bfe0_s::Get() {
    return value;
}

struct Unk_0066bff0_s {
    u8 unk_00[0xc70];
    i32 value; // 0xc70
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066bff0
i32 Unk_0066bff0_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x0066c000
void ShaderBuilderGen::buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp) {
    ShaderMtlDescFilter filter(desc, 0, 0, 0);
    buildFilterHeader(&filter, interp);
}

void FUN_0066b860(char *shader);

struct NuShaderObject { // size 0x5b0
    NuShaderObject();
    ~NuShaderObject();
    void InitHLSL(const u32 *key, i32 index, const char *vertex_source, i32 vertex_length, const char *pixel_source, i32 pixel_length,
                  i32 version);
    i32 unk_00;
    i32 refs; // 0x4
    char pad[0x5b0 - 8];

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

// FUNCTION: LEGOINDY 0x0066c040
HLSLShaderBuilder::HLSLShaderBuilder(VirtualStackAllocator &a) : Unk671b40Obj((Unk671b40VSA &)a, 0) {
}

// SYNTHETIC: LEGOINDY 0x0066c060 HLSLShaderBuilder::~HLSLShaderBuilder

// FUNCTION: LEGOINDY 0x0066c070
i32 Unk_0066c070_s::Get() {
    return value >= 0;
}

// FUNCTION: LEGOINDY 0x0066c080
static __declspec(noinline) void Unk_0066c080(i32 *p) {
    p[1]++;
}

// FUNCTION: LEGOINDY 0x0066c090
static __declspec(noinline) i32 Unk_0066c090(i32 *p) {
    return p[1];
}

// FUNCTION: LEGOINDY 0x0066c0a0
static __declspec(noinline) i32 Unk_0066c0a0(i32 *p) {
    return p[0];
}

// FUNCTION: LEGOINDY 0x0066c0b0
static __declspec(noinline) char *Unk_0066c0b0(char *p) {
    return p + 8;
}

// Keeps the four accessors above alive and static until their callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_0066c090(i32 *p) {
    Unk_0066c080(p);
    return Unk_0066c090(p) + Unk_0066c0a0(p) + *Unk_0066c0b0((char *)p);
}

struct Unk_0066c0c0_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066c0c0
i32 Unk_0066c0c0_s::Get() {
    return value >= 0;
}

// FUNCTION: LEGOINDY 0x0066c0d0
static __declspec(noinline) i32 Unk_0066c0d0(i32 *p) {
    return p[0];
}

// FUNCTION: LEGOINDY 0x0066c0e0
static __declspec(noinline) void Unk_0066c0e0(i32 *p) {
    p[1]++;
}

// FUNCTION: LEGOINDY 0x0066c0f0
static __declspec(noinline) i32 Unk_0066c0f0(i32 *p) {
    return p[1];
}

// FUNCTION: LEGOINDY 0x0066c100
static __declspec(noinline) char *Unk_0066c100(char *p) {
    return p + 8;
}

// Keeps the four accessors above alive and static until their callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_0066c0d0(i32 *p) {
    Unk_0066c0e0(p);
    return Unk_0066c0d0(p) + Unk_0066c0f0(p) + *Unk_0066c100((char *)p);
}

struct Unk_0066c110_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066c110
i32 Unk_0066c110_s::Get() {
    return value >= 0;
}

// FUNCTION: LEGOINDY 0x0066c120
static __declspec(noinline) i32 Unk_0066c120(i32 *p) {
    return p[0];
}

// FUNCTION: LEGOINDY 0x0066c130
static __declspec(noinline) void Unk_0066c130(i32 *p) {
    p[1]++;
}

// FUNCTION: LEGOINDY 0x0066c140
static __declspec(noinline) char *Unk_0066c140(char *p) {
    return p + 8;
}

// FUNCTION: LEGOINDY 0x0066c150
static __declspec(noinline) i32 Unk_0066c150(i32 *p) {
    return p[1];
}

// Keeps the four accessors above alive and static until their callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x0066c160
static __declspec(noinline) i32 Unk_0066c160(Unk_0066c160_s *p, i32 index) {
    return p->elems[index].value >= 0;
}

// Keeps Unk_0066c160 alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_0066c160(Unk_0066c160_s *p, i32 index) {
    return Unk_0066c160(p, index) + Unk_0066c160(p, index + 1);
}

// Incremental-link thunk to NuShaderObjectDestroy.
void FUN_0066b890(void *shader);

// FUNCTION: LEGOINDY 0x0066c170
NuShaderObject::NuShaderObject() {
    FUN_0066b860((char *)this);
}

// FUNCTION: LEGOINDY 0x0066c180
NuShaderObject::~NuShaderObject() {
    FUN_0066b890(this);
}

// FUNCTION: LEGOINDY 0x0066c190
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

extern i32 g_unk009cc4c4;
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
// FUNCTION: LEGOINDY 0x0066c1c0
i32 NuShaderObject_66c1c0::GetMarker() {
    return NuShaderObjectGetMarker(this);
}

template <class T> struct ShaderManagerTemplate_66c740 {
    virtual bool CreateShader(const struct PC_SHADER_MATERIAL_FILTER *filter, bool a, T *shader, i32 b);
    virtual void AdaptDescriptor(const nushadermtldesc_s *desc, const struct numtl_s *mtl);
};

// FUNCTION: LEGOINDY 0x0066c740
template <>
bool ShaderManagerTemplate_66c740<NuShaderObject>::CreateShader(const struct PC_SHADER_MATERIAL_FILTER *filter, bool a,
                                                                NuShaderObject *shader, i32 b) {
    return false;
}

// FUNCTION: LEGOINDY 0x0066c750
template <> void ShaderManagerTemplate_66c740<NuShaderObject>::AdaptDescriptor(const nushadermtldesc_s *desc, const struct numtl_s *mtl) {
}
