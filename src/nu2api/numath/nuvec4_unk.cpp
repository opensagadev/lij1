// nu2api/numath/nuvec4_unk.cpp: ported from lb1.

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/numath/numath.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

typedef struct nuplane_s NUPLANE;

extern "C" inline void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m) {
    f32 y = in->x * m->m01 + in->y * m->m11 + in->z * m->m21 + in->w * m->m31;
    f32 z = in->x * m->m02 + in->y * m->m12 + in->z * m->m22 + in->w * m->m32;
    f32 w = in->x * m->m03 + in->y * m->m13 + in->z * m->m23 + in->w * m->m33;
    out->x = in->x * m->m00 + in->y * m->m10 + in->z * m->m20 + in->w * m->m30;
    out->y = y;
    out->z = z;
    out->w = w;
}

#include <stdarg.h>

#include <stdlib.h>

// TCS layout, from saga-pc nu2api/numath/nuquat.h

#include <math.h>
#include <string.h>

static __forceinline f32 FsqrtInl(f32 f) {
    f32 r = (f32)sqrt((double)f);
    return r;
}

static __forceinline f32 VecMagSqrInl(NUVEC *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __forceinline f32 VecMagInl(NUVEC *v) {
    f32 m = FsqrtInl(VecMagSqrInl(v));
    return m;
}

// from saga-pc nushadermanager_gen.cpp: ref_count at 0x4 (ShaderManager.h
// NuShaderObject)
struct Unk0066a610Shader {
    i32 marker;
    i32 ref_count;
};

void FUN_00669ec0(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 y = m->m01 * v->x + m->m11 * v->y + m->m21 * v->z + m->m31;
    f32 z = m->m02 * v->x + m->m12 * v->y + m->m22 * v->z + m->m32;
    out->x = m->m10 * v->y + v->x * m->m00 + m->m20 * v->z + m->m30;
    out->y = y;
    out->z = z;
}

NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    return (NUMTX *)D3DXMatrixMultiply((D3DXMATRIX *)dst, (const D3DXMATRIX *)a, (const D3DXMATRIX *)b);
}

void FUN_00669f50(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
    NuVec4MtxTransformVU0(out, in, m);
}

// Nothing in the exe calls this one; its callers build the filter in place.
struct Unk692960Filter : ShaderMtlDescFilter {
    Unk692960Filter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b);
};

Unk692960Filter::Unk692960Filter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b) : ShaderMtlDescFilter(desc, mtl, a, b) {
}

static __declspec(noinline) void Unk_00669f90(i32 *p) {
    *p = 0;
}

// Keeps Unk_00669f90 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00669f90(i32 *p) {
    Unk_00669f90(p);
}

static __declspec(noinline) i32 Unk_00669fa0(i32 *a, i32 *b) {
    return *a == *b;
}

// Keeps Unk_00669fa0 alive and static: it has no direct caller in the exe.
i32 Unk_InlineUser_00669fa0(i32 *a, i32 *b) {
    return Unk_00669fa0(a, b);
}

void FUN_0066b270(u32 *key, ShaderMtlDescFilter *filter, i32 c);

class ShaderObjectKey {
  public:
    u32 key; // 0x0

    ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag);
    bool operator==(const ShaderObjectKey &other) const;
};

ShaderObjectKey::ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag) {
    key = 0;
    FUN_0066b270(&key, filter, flag != 0);
}

bool ShaderObjectKey::operator==(const ShaderObjectKey &other) const {
    return key == other.key;
}

struct VirtualStackAllocator {
    i32 base;    // 0x0
    i32 current; // 0x4
    i32 end;     // 0x8
    i32 start;   // 0xc

    i32 GetUsed2() const;
    i32 Alloc(i32 size, i32 align);
};

i32 VirtualStackAllocator::Alloc(i32 size, i32 align) {
    if (align <= 0) {
        align = size;
        if (size >= 0x10) {
            align = 0x10;
        }
    }
    i32 result = (current + align - 1) & ~(align - 1);
    current = result + size;
    return result;
}

i32 VirtualStackAllocator::GetUsed2() const {
    return current - start;
}

void *operator new(size_t size, VirtualStackAllocator &allocator, i32 align = 0) throw();

extern "C" void PCDeviceSetVertexShader(void *shader);

extern "C" void PCDeviceSetPixelShader(void *shader);

struct Unklb1x00692c00Obj {
    void Unklb1x00692c00();
    char pad[0x5a4];
    void *vertex_shader;
    void *pixel_shader;
};

struct Unk_0066a0a0_s {
    i32 value; // 0x0
    i32 Get();
};

void *operator new(size_t size, VirtualStackAllocator &allocator, i32 align) throw() {
    if (align <= 0) {
        align = (i32)size < 0x10 ? (i32)size : 0x10;
    }
    allocator.current = (allocator.current + align - 1) & ~(align - 1);
    i32 result = allocator.current;
    allocator.current += (i32)size;
    return (void *)result;
}

void Unk_0066a090(void) {
}

i32 Unk_0066a0a0_s::Get() {
    return value >= 0;
}

// Handle accessors (the value and the payload after the header). Static and
// noinline: the original takes the pointer in eax.
struct Unk_0066a0d0_s {
    i32 marker;    // 0x0
    i32 ref_count; // 0x4
    u8 data[4];    // 0x8
};

static __declspec(noinline) void Unk_0066a0b0(Unk_0066a0d0_s *p) {
    p->ref_count++;
}

static __declspec(noinline) void Unk_0066a0c0(Unk_0066a0d0_s *p) {
    p->ref_count--;
}

static __declspec(noinline) i32 Unk_0066a0d0(Unk_0066a0d0_s *p) {
    return p->ref_count;
}

static __declspec(noinline) u8 *Unk_0066a0e0(Unk_0066a0d0_s *p) {
    return p->data;
}

struct Unk_0066a0f0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0066a0f0_s::Get() {
    return value >= 0;
}

void Unk_0066a100(void) {
}

void Unk_0066a110(void) {
}

static __declspec(noinline) void Unk_0066a120(Unk_0066a0d0_s *p) {
    p->ref_count++;
}

static __declspec(noinline) void Unk_0066a130(Unk_0066a0d0_s *p) {
    p->ref_count--;
}

static __declspec(noinline) i32 Unk_0066a140(Unk_0066a0d0_s *p) {
    return p->ref_count;
}

static __declspec(noinline) u8 *Unk_0066a150(Unk_0066a0d0_s *p) {
    return p->data;
}

struct Unk_0066a160_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0066a160_s::Get() {
    return value >= 0;
}

static __declspec(noinline) void Unk_lb1x00692b70(Unklb1x00692c00Obj *s) {
    PCDeviceSetVertexShader(s->vertex_shader);
    PCDeviceSetPixelShader(s->pixel_shader);
}

void Unk_0066a190(void) {
}

static __declspec(noinline) void Unk_0066a1a0(Unk_0066a0d0_s *p) {
    p->ref_count++;
}

static __declspec(noinline) void Unk_0066a1b0(Unk_0066a0d0_s *p) {
    p->ref_count--;
}

static __declspec(noinline) u8 *Unk_0066a1c0(Unk_0066a0d0_s *p) {
    return p->data;
}

static __declspec(noinline) i32 Unk_0066a1d0(Unk_0066a0d0_s *p) {
    return p->ref_count;
}

struct Unk_0066a1f0_s {
    i32 value; // 0x0
    i32 Get();
};
struct Obj0066bc60;

void FUN_0066bc60(Obj0066bc60 *o);

void __fastcall Unk_0066a1e0(Obj0066bc60 *o) {
    FUN_0066bc60(o);
}

i32 Unk_0066a1f0_s::Get() {
    return value >= 0;
}

// Keeps the accessors above alive and static until their callers are in this
// file.
void Unk_InlineUser_0066a0d0(Unk_0066a0d0_s **p, i32 *v, u8 **d) {
    v[0] = Unk_0066a0d0(p[0]);
    d[0] = Unk_0066a0e0(p[1]);
    v[1] = Unk_0066a140(p[2]);
    d[1] = Unk_0066a150(p[3]);
    d[2] = Unk_0066a1c0(p[4]);
    v[2] = Unk_0066a1d0(p[5]);
    Unk_0066a0b0(p[6]);
    Unk_0066a0c0(p[7]);
    Unk_0066a120(p[8]);
    Unk_0066a130(p[9]);
    Unk_0066a1a0(p[10]);
    Unk_0066a1b0(p[11]);
}
struct Obj0066bc60;

struct Unklb1x00692f20Slot {
    int marker; // 0x0, < 0 = unused
    int count;  // 0x4
    u32 key;    // 0x8
    char padc[0x5a4 - 0xc];
    void *vertex_shader; // 0x5a4
    void *pixel_shader;  // 0x5a8
    int pad5ac;
};

struct Unklb1x00692f20Mgr {
    char pad0[4];
    Unklb1x00692f20Slot slots[1000];
    int cur;                    // 0x163784
    Unklb1x00692f20Slot *bound; // 0x163788
    Obj0066bc60 *Alloc(int *out_index);
    void DestroyShaders();
    void BindShader(Unklb1x00692f20Slot *slot);
    Unklb1x00692f20Slot *FindShader(const u32 *key);
    void DestroyShader(u32 index);
    Unklb1x00692f20Slot *GetShader(u32 index);
};

struct NuPadUnk006ae2e0 {
    int pad0;
    char *cur;
    int pad1;
    char *start;

    NuPadUnk006ae2e0() {
        Unk006ae2e0();
    }

    void Unk006ae2e0() throw();
    ~NuPadUnk006ae2e0() throw();
    // NOLINTNEXTLINE(google-runtime-int)
    void setExternalMemoryPool(void *pool, unsigned long size) throw();
};

// from saga-pc nu3d/ShaderObjectKey.h: two words of the shader material
// description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
    u32 flags;
    u32 selectors;
};

struct ShaderManagerHLSL {
    ShaderManagerHLSL(NuPadUnk006ae2e0 &a) throw();
    void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length, const char *pixel_text,
                                i32 pixel_length);
    u8 data[0x166690];
};

extern ShaderManagerHLSL *g_unk00ad58fc_sm;

inline void *operator new(size_t size, NuPadUnk006ae2e0 &memory) throw() {
    memory.cur = (char *)((u32)(memory.cur + 0xf) & 0xfffffff0);
    char *block = memory.cur;
    memory.cur += size;
    return block;
}

void Unk_0066a220(void) {
}

struct Unk_0066a250_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

struct NuShaderObject {
    i32 marker;    // 0x0
    i32 ref_count; // 0x4
    u32 key;
    u8 padc[0x5b0 - 0xc];
    void *vertex_shader;
    void *pixel_shader;
    u8 pad5b8[0x5bc - 0x5b8];
    void Bind();
    void IncRefCount();
    void DecRefCount();
};

static void NuShaderObjectBind(NuShaderObject *shader) {
    PCDeviceSetVertexShader(shader->vertex_shader);
    PCDeviceSetPixelShader(shader->pixel_shader);
}

void NuShaderObject::Bind() {
    NuShaderObjectBind(this);
}

void NuShaderObject::IncRefCount() {
    ref_count++;
}

void NuShaderObject::DecRefCount() {
    ref_count--;
}

i32 Unk_0066a250_s::Get() {
    return value;
}

struct Unk_0066a260_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 *Get();
};

i32 *Unk_0066a260_s::Get() {
    return &value;
}

struct PcShaderSlotsView;
extern PcShaderSlotsView *PCShaderSlots;

// from lb1 nu2api/nu3d/unk_00692f70.cpp
void FUN_0066a270(char **mem, char *end) {
    NuPadUnk006ae2e0 memory;
    memory.setExternalMemoryPool(*mem, end - *mem);
    ShaderManagerHLSL *manager = new (memory) ShaderManagerHLSL(memory);
    *mem += memory.cur - memory.start;
    PCShaderSlots = (PcShaderSlotsView *)manager;
}

// name is a pairing hint (saga-pc-guess): verify
extern "C" void NuShaderManagerBuildPrecompiledShader(PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length,
                                                      const char *pixel_text, i32 pixel_length) {
    g_unk00ad58fc_sm->BuildPrecompiledShader(layers, vertex_text, vertex_length, pixel_text, pixel_length);
}

extern char g_unk0093bf00[];

void Unk_0066a3a0(const char *src) {
    strcpy(g_unk0093bf00, src);
}

void __stdcall Unk_0066a3c0(i32 a, i32 b, i32 c) {
}

void __stdcall ReleaseShader(Unk0066a610Shader *shader) {
    --shader->ref_count;
}

struct Obj00694660;

struct Unk00692f20Mgr {
    char pad0[4];
    NuShaderObject slots[1000];
    int cur;               // 0x163784
    NuShaderObject *bound; // 0x163788
    Obj00694660 *Alloc(int *out_index);
    void DestroyShaders();
    void BindShader(NuShaderObject *slot);
    NuShaderObject *FindShader(const u32 *key);
    void DestroyShader(u32 index);
    NuShaderObject *GetShader(u32 index);
};

void Unk00692f20Mgr::BindShader(NuShaderObject *slot) {
    if (bound == slot) {
        return;
    }
    bound = slot;
    if (slot != 0) {
        slot->Bind();
    }
}

void FUN_0066bc60(Obj00694660 *o);

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void Unk00692f20Mgr::DestroyShaders() {
    NuShaderObject *slot = slots;
    for (i32 i = 0; i < 1000; ++i, ++slot) {
        if (slot->marker >= 0) {
            FUN_0066bc60((Obj00694660 *)slot);
        }
    }
}

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void Unk00692f20Mgr::DestroyShader(u32 index) {
    if (index <= 999) {
        NuShaderObject *slot = &slots[index];
        if (slot->marker >= 0) {
            FUN_0066bc60((Obj00694660 *)slot);
        }
    }
}

struct Unk_lb1x00692e40_s {
    u8 unk_00[0x163788];
    i32 value; // 0x163788
    void Set(i32 v);
};

struct Unk_lb1x00692e50_s {
    u8 unk_00[0x163788];
    i32 value; // 0x163788
    i32 Get();
};

extern f32 g_unk0093c0a0;

struct Unk_0066a440_s {
    u8 unk_00[0x166668];
    i32 value; // 0x166668
    void Set(i32 v);
};

void Unk_0066a440_s::Set(i32 v) {
    value = v;
}

struct Unk_0066a450_s {
    u8 unk_00[0x166668];
    i32 value; // 0x166668
    i32 Get();
};

i32 Unk_0066a450_s::Get() {
    return value;
}

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
NuShaderObject *Unk00692f20Mgr::GetShader(u32 index) {
    if (index <= 1000) {
        return &slots[index];
    }
    return 0;
}

void Unk_0066a4c0(f32 value) {
    g_unk0093c0a0 = value;
}

f32 Unk_0066a4d0(void) {
    return g_unk0093c0a0;
}

struct Objlb1x00694630;

struct Unklb1x00692ef0Mgr {
    char pad0[4];

    union {
        NuShaderObject slots[1000];
        NuShaderObject slots_4[1000];
    };

    int cur;               // 0x163784
    NuShaderObject *bound; // 0x163788
    Objlb1x00694630 *Alloc(int *out_index);
    void DestroyShaders();
    void BindShader(NuShaderObject *slot);
    NuShaderObject *FindShader(const u32 *key);
    void DestroyShader(u32 index);
    NuShaderObject *GetShader(u32 index);
};

// from lb1 nu2api/nu3d/unk_00692f70.cpp
static i32 Unk_00692970(i32 *a, i32 *b) {
    return *a == *b;
}

// from lb1 nu2api/nu3d/unk_00692f70.cpp
NuShaderObject *Unklb1x00692ef0Mgr::FindShader(const u32 *key) {
    for (i32 i = 0; i < 1000; ++i) {
        if (Unk_00692970((i32 *)key, (i32 *)&slots[i].key)) {
            return &slots[i];
        }
    }
    return 0;
}

// from lb1 nu2api/nu3d/unk_00692f70.cpp
Objlb1x00694630 *Unklb1x00692ef0Mgr::Alloc(int *out_index) {
    i32 i;
    for (i = cur + 1; i < 1000; ++i) {
        if ((*(NuShaderObject(*)[1000]) & slots)[i].ref_count <= 0) {
            cur = i;
            FUN_0066bc60((struct Obj0066bc60 *)&(*(NuShaderObject(*)[1000]) & slots)[i]);
            *out_index = i;
            return (Objlb1x00694630 *)&(*(NuShaderObject(*)[1000]) & slots)[i];
        }
    }
    for (i = 0; i < cur; ++i) {
        if ((*(NuShaderObject(*)[1000]) & slots)[i].ref_count <= 0) {
            cur = i;
            FUN_0066bc60((struct Obj0066bc60 *)&(*(NuShaderObject(*)[1000]) & slots)[i]);
            *out_index = i;
            return (Objlb1x00694630 *)&(*(NuShaderObject(*)[1000]) & slots)[i];
        }
    }
    return 0;
}

static __declspec(noinline) void Unk_0066a5a0(NUVEC4 *out, f32 x, f32 y, f32 z, f32 w) {
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

struct PcShaderSlotsView {
    void *Retrieve(const void *desc, const void *mtl, i32 a, i32 b, bool c);
};

extern PcShaderSlotsView *PCShaderSlots;

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void FUN_0066a5c0(void) {
    ((Unk00692f20Mgr *)(ShaderManagerHLSL *)PCShaderSlots)->DestroyShaders();
    PCShaderSlots = 0;
}

// Keeps Unk_0066a5a0 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_0066a5a0(NUVEC4 *out, f32 *v) {
    Unk_0066a5a0(out, v[0], v[1], v[2], v[3]);
    Unk_0066a5a0(out + 1, v[4], v[5], v[6], v[7]);
}

void Unk_0066a600(void) {
}

void NuShaderManagerReleaseShader(Unk0066a610Shader *shader) {
    --shader->ref_count;
}

extern PcShaderSlotsView *PCShaderSlots;

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void FUN_0066a620(void) {
    ((Unk00692f20Mgr *)(ShaderManagerHLSL *)PCShaderSlots)->DestroyShaders();
}

extern PcShaderSlotsView *PCShaderSlots;
struct Obj00694660;
void FUN_0066bc60(Obj00694660 *o);

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void FUN_0066a650(u32 index) {
    if (index <= 999) {
        i32 *slot = (i32 *)((char *)PCShaderSlots + index * 0x5bc + 4);
        if (*slot >= 0) {
            FUN_0066bc60((Obj00694660 *)slot);
        }
    }
}

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void FUN_0066a680(i32 value) {
    *(i32 *)((char *)(ShaderManagerHLSL *)PCShaderSlots + 0x166668) = value;
}

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
char *FUN_0066a6a0(void) {
    return *(char **)((char *)PCShaderSlots + 0x166668);
}

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
char *Unk_0066a6b0(u32 index) {
    if (index <= 1000) {
        return (char *)PCShaderSlots + index * 0x5bc + 4;
    }
    return 0;
}

struct ShaderPair {
    u8 pad0[0x5b0 - 0x0];
    void *vs;
    void *ps;
};

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
void NuShaderManagerBindShader(ShaderPair *s) {
    Unk00692f20Mgr *r = (Unk00692f20Mgr *)PCShaderSlots;
    if ((ShaderPair *)r->bound != s) {
        r->bound = (NuShaderObject *)s;
        if (s) {
            PCDeviceSetVertexShader(s->vs);
            PCDeviceSetPixelShader(s->ps);
        }
    }
}

extern char *g_unk00ad58fc;
extern f32 g_unk0093c0a0;

struct Unk0066cae0Obj {
    void FUN_0066cae0(i32 a, i32 b);
};

void NuShaderManagerSetfv(i32 id, void *data) {
    ((Unk0066cae0Obj *)g_unk00ad58fc)->FUN_0066cae0(id, (i32)data);
}

struct Unk0066cc10Obj {
    void FUN_0066cc10(i32 a, i32 b, i32 c);
};

void NuShaderManagerSetElementfv(i32 a, i32 b, i32 c) {
    ((Unk0066cc10Obj *)g_unk00ad58fc)->FUN_0066cc10(a, b, c);
}

struct Unk0066cd60Obj {
    void FUN_0066cd60(i32 a, i32 b, i32 c, i32 d);
};

void FUN_0066a350(i32 a, i32 b, i32 c, i32 d) {
    ((Unk0066cd60Obj *)g_unk00ad58fc)->FUN_0066cd60(a, b, c, d);
}

struct Unk0066cf20Obj {
    void FUN_0066cf20(i32 a, i32 b, i32 c, i32 d);
};

void FUN_0066a370(i32 a, i32 b, i32 c, i32 d) {
    ((Unk0066cf20Obj *)g_unk00ad58fc)->FUN_0066cf20(a, b, c, d);
}

char *FUN_0066a390(void) {
    return g_unk00ad58fc;
}

struct RenderState {
    char pad0[0x163788];
    ShaderPair *cur;
};

void Unk_0066a710(f32 value) {
    g_unk0093c0a0 = value;
}

f32 NuVec4Unk0093c0a0(void) {
    return g_unk0093c0a0;
}

struct ShaderSlotEntry {
    i32 unk0;
    i32 refcount;
    u32 key;
    u8 padc[0x5bc - 0xc];
};

class ShaderSlotsRetr {
  public:
    virtual void v0();
    virtual bool v1(ShaderMtlDescFilter *filter, char c, ShaderSlotEntry *slot, u32 key);
    virtual void v2(nushadermtldesc_s const *desc, numtl_s const *mtl);
    ShaderSlotEntry entries[1000];
    ShaderSlotEntry *FUN_lb1x00692f20(u32 *out);
    ShaderSlotEntry *Retrieve(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b, char c);
};

void FUN_0066b270(u32 *out, class ShaderMtlDescFilter *filter_, i32 pixel_stage);

// from lb1 nu2api/nu3d/unk_00692fa0.cpp
ShaderSlotEntry *ShaderSlotsRetr::Retrieve(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b, char c) {
    ShaderSlotsRetr *self = this;
    self->v2(desc, mtl);
    ShaderMtlDescFilter filter(desc, mtl, a, b);
    u32 key = 0;
    u32 out;
    ShaderSlotEntry *slot;
    i32 i;
    FUN_0066b270(&key, &filter, c != 0);
    for (i = 0; i < 1000; i++) {
        if (key == self->entries[i].key) {
            slot = &self->entries[i];
            if (slot) {
                slot->refcount++;
                return slot;
            }
            break;
        }
    }
    slot = (ShaderSlotEntry *)((Unk00692f20Mgr *)self)->Alloc((int *)&out);
    if (self->v1(&filter, c, slot, out)) {
        slot->refcount++;
        return slot;
    }
    return 0;
}

extern PcShaderSlotsView *PCShaderSlots;
struct nushadermtldesc_s;
struct numtl_s;

extern "C" void *NuShaderManagerRetrieveShader(const void *desc, const void *material) {
    return PCShaderSlots->Retrieve(desc, material, 0, 0, false);
}

extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc, const void *material, i32 variant) {
    return PCShaderSlots->Retrieve(desc, material, variant, 0, false);
}
