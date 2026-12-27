// nu2api/numath/unk_00669220.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/numath.h"
#include "lb1/nu2api/numath/nuvec4.h"

// FUNCTION: LEGOINDY 0x00669220
static f32 NuSinApprox(i32 angle);

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

typedef struct nuplane_s NUPLANE;
struct NUANGVEC;
struct NuAngVecUnk;

// FUNCTION: LEGOINDY 0x00669300
i32 Unk_00669300(void) {
    return 0;
}

void NuMtxSetRotateXYZUnk(NUMTX *m, NuAngVecUnk *a);

void NuMtxScale(NUMTX *m, NUVEC *s);

// FUNCTION: LEGOINDY 0x00669310
void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *a) {
    NuMtxSetRotateXYZUnk(m, (NuAngVecUnk *)a);
}

// FUNCTION: LEGOINDY 0x00669320
void NuMtxScaleVU0(NUMTX *m, NUVEC *s) {
    NuMtxScale(m, s);
}

void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);

void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale);

void NuMtxPreScale(NUMTX *m, NUVEC *s);

#include <stdarg.h>

#include <stdlib.h>

// Not paired with a LIJ1 address: the functions here need it.
void FUN_006697e0(NUMTX *m, i32 *a) {
    f32 cosx = NuSinApprox(a[0] + 0x4000);
    f32 sinx = NuSinApprox(a[0]);
    f32 cosy = NuSinApprox(a[1] + 0x4000);
    f32 siny = NuSinApprox(a[1]);
    f32 cosz = NuSinApprox(0x4000);
    f32 sinz = NuSinApprox(0);

    m->m00 = cosy * cosz;
    m->m01 = cosy * sinz;
    m->m02 = -siny;
    m->m03 = 0.0f;
    m->m10 = sinx * siny * cosz - cosx * sinz;
    m->m11 = sinx * siny * sinz + cosx * cosz;
    m->m12 = sinx * cosy;
    m->m13 = 0.0f;
    m->m20 = cosx * siny * cosz + sinx * sinz;
    m->m21 = cosx * siny * sinz - sinx * cosz;
    m->m22 = cosx * cosy;
    m->m23 = 0.0f;
    m->m30 = 0.0f;
    m->m31 = 0.0f;
    m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// TCS layout, from saga-pc nu2api/numath/nuquat.h

void NuMtxInv(numtx_s *m, numtx_s *m0);

#include <math.h>
#include <string.h>

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline f32 FsqrtInl(f32 f) {
    f32 r = (f32)sqrt((double)f);
    return r;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline f32 VecMagSqrInl(NUVEC *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

// Not paired with a LIJ1 address: the functions here need it.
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

extern "C" NUMTX *__stdcall Unk_0073fa9c(NUMTX *, const NUMTX *, const NUMTX *);

// Nothing in the exe calls this one; its callers build the filter in place.
struct Unk692960Filter : ShaderMtlDescFilter {
    Unk692960Filter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b);
};

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void Unk_00669f90(i32 *p) {
    *p = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) i32 Unk_00669fa0(i32 *a, i32 *b) {
    return *a == *b;
}

class ShaderObjectKey {
  public:
    u32 key; // 0x0

    ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag);
    bool operator==(const ShaderObjectKey &other) const;
};

inline bool ShaderObjectKey::operator==(const ShaderObjectKey &other) const {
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

void *operator new(size_t size, VirtualStackAllocator &allocator, i32 align = 0) throw();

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

// Handle accessors (the value and the payload after the header). Static and
// noinline: the original takes the pointer in eax.
struct Unk_0066a0d0_s {
    i32 marker;    // 0x0
    i32 ref_count; // 0x4
    u8 data[4];    // 0x8
};

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void Unk_0066a0b0(Unk_0066a0d0_s *p) {
    p->ref_count++;
}

struct Unk_0066a0f0_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_0066a160_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_0066a1f0_s {
    i32 value; // 0x0
    i32 Get();
};
struct Obj0066bc60;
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
    u8 data[0x1637b0];
};

struct Unk_0066a250_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

struct NuShaderObject {
    i32 marker;    // 0x0
    i32 ref_count; // 0x4
    void IncRefCount();
    void DecRefCount();
};

struct Unk_0066a260_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 *Get();
};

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

struct Unk0066cae0Obj {
    void FUN_0066cae0(i32 a, i32 b);
};

struct Unk0066cc10Obj {
    void FUN_0066cc10(i32 a, i32 b, i32 c);
};

struct Unk0066cd60Obj {
    void FUN_0066cd60(i32 a, i32 b, i32 c, i32 d);
};

struct Unk0066cf20Obj {
    void FUN_0066cf20(i32 a, i32 b, i32 c, i32 d);
};

struct ShaderPair {
    char pad0[0x5a4];
    void *vs;
    void *ps;
};

struct RenderState {
    char pad0[0x163788];
    ShaderPair *cur;
};

struct PcShaderSlotsView {
    void *Retrieve(const void *desc, const void *mtl, i32 a, i32 b, bool c);
};
struct nushadermtldesc_s;
struct numtl_s;

struct ShaderSlotEntry {
    i32 unk0;
    i32 refcount;
    u32 key;
    char pad[0x5b0 - 12];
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
