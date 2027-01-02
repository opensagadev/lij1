// nu2api/nu3d/numainfilter_gen_unk.cpp: ported from lb1.
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

#include <math.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

D3DVERTEXELEMENT9 g_unk00973278[4] = {{0, 0, 2}, {0, 12, 4, 0, 10}, {0, 16, 1, 0, 5}, {255, 0, 17}};
D3DVERTEXELEMENT9 g_unk00973298[4] = {{0, 0, 2}, {0, 12, 4, 0, 10}, {0, 16, 1, 0, 5}, {255, 0, 17}};
D3DVERTEXELEMENT9 g_unk009732b8[5] = {{0, 0, 2}, {0, 12, 4, 0, 10}, {0, 16, 1, 0, 5}, {0, 24, 1, 0, 5, 1}, {255, 0, 17}};
f32 g_unk009a7620[4] = {1.0f, 1.0f};
f32 g_unk00978ab0 = 1.5f;
f32 g_unk009a7650 = 1.0f;
f32 g_unk009a7654 = -0.5f;

extern "C" void *NuAlloc(int size, const char *file, int line);

extern "C" void PCDeviceCreateVertexDeclaration(const void *elements, void **out);
struct nunativetex_s;

i32 NuTexCreateNative(nunativetex_s *tex);

i32 Unk006d3c00(i32 count, ...);

struct Nu360DistortTex {
    char pad0[0x74];
    const void *image;
    i32 size;
    char pad1[0x80 - 0x7c];
};

extern i32 PCDeviceHardwareVertexProcessingPC;
extern u8 g_unk00972f40[];
extern u32 g_unk00867678[];
extern u32 g_unk008677a8[];
extern u32 g_unk00867858[];
extern u32 g_unk008679c0[];
extern u32 g_unk00867bb0[];
extern u32 g_unk00867d10[];
extern u32 g_unk00867de8[];
extern u32 g_unk00868210[];
extern u32 g_unk00868340[];
extern u32 g_unk008684b0[];
extern u32 g_unk00868560[];
extern u32 g_unk00868610[];
extern u32 g_unk008686a0[];
extern u32 g_unk00868750[];
extern u32 g_unk008688c0[];
extern u32 g_unk00868ae0[];
extern u32 g_unk00868b98[];
extern u32 g_unk00868cc0[];
extern u32 g_unk00868db8[];
extern u32 g_unk00868ff8[];
extern u32 g_unk00869098[];
extern u32 g_unk0083d700[];
extern u32 g_unk0083d8f8[];
extern u32 g_unk0083d9a0[];
extern i32 g_unk029dde44, g_unk029dde48, g_unk029dde4c, g_unk029dde50;
extern i32 g_unk029dde54, g_unk029dde58, g_unk029dde5c, g_unk029dde60;
extern i32 g_unk029dde64, g_unk029dde68, g_unk029dde6c, g_unk029dde70;
extern void *g_unk029dde74, *g_unk029dde78, *g_unk029dde7c;
extern i32 g_unk029dde80;

extern "C" void Nu360MtlInit(void) {
    g_unk029dde44 = Unk006d3c00(2, g_unk00867678, g_unk008677a8);
    if (PCDeviceHardwareVertexProcessingPC > 1) {
        g_unk029dde48 = Unk006d3c00(2, g_unk00867858, g_unk008679c0);
    } else {
        g_unk029dde48 = Unk006d3c00(2, g_unk00867bb0, g_unk00867d10);
    }
    if (PCDeviceHardwareVertexProcessingPC > 1) {
        g_unk029dde4c = Unk006d3c00(2, g_unk00867de8, g_unk00868340);
    }
    g_unk029dde50 = Unk006d3c00(2, g_unk00867de8, g_unk00868210);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        g_unk029dde58 = Unk006d3c00(2, g_unk008686a0, g_unk008688c0);
        g_unk029dde54 = Unk006d3c00(2, g_unk00868750, g_unk008688c0);
    } else {
        g_unk029dde58 = Unk006d3c00(2, g_unk008686a0, g_unk00868ae0);
        g_unk029dde54 = Unk006d3c00(2, g_unk00868750, g_unk00868ae0);
    }
    g_unk029dde5c = Unk006d3c00(2, g_unk008684b0, g_unk00868560);
    g_unk029dde60 = Unk006d3c00(2, g_unk0083d9a0, g_unk00868610);
    g_unk029dde64 = Unk006d3c00(2, g_unk00868b98, g_unk00868cc0);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        g_unk029dde68 = Unk006d3c00(2, g_unk0083d700, g_unk00868db8);
        g_unk029dde6c = Unk006d3c00(2, g_unk0083d700, g_unk0083d8f8);
    }
    g_unk029dde70 = Unk006d3c00(2, g_unk00868ff8, g_unk00869098);
    PCDeviceCreateVertexDeclaration(g_unk009732b8, &g_unk029dde78);
    PCDeviceCreateVertexDeclaration(g_unk00973298, &g_unk029dde74);
    PCDeviceCreateVertexDeclaration(g_unk00973278, &g_unk029dde7c);
    Nu360DistortTex *tex = (Nu360DistortTex *)NuAlloc(0x80, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\numtl_dlist.cpp", 0x14d);
    memset(tex, 0, 0x80);
    tex->image = g_unk00972f40;
    tex->size = 0x338;
    g_unk029dde80 = NuTexCreateNative((nunativetex_s *)tex);
}

void FUN_006d4670(u32 *) {
    Nu360MtlInit();
}

static i32 Unk_006d4680(const u8 *a, const u8 *b) {
    for (i32 i = 0; i < 16; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

// Keeps Unk_006d4680 alive until its real caller is matched.
i32 Unk_InlineUser_006d4680(const u8 *a, const u8 *b) {
    return Unk_006d4680(a, b) + Unk_006d4680(b + 16, a + 16);
}

void FUN_006d46b0(char *unused) {
}

void AnimationDiagnosticNoOp(void) {
}

void FUN_006d46d0(void) {
}

void FUN_006d46e0(void) {
}

static __declspec(noinline) void Unk_006d46f0(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
    NuMtxLookAtD3D(mtx, eye, center, up);
}

// Keeps Unk_006d46f0 alive and static until its caller is in this file.
void Unk_InlineUser_006d46f0(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
    Unk_006d46f0(mtx, eye, center, up);
}

static __declspec(noinline) void Nu3dIncludesMtxGetPerspective(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar) {
    NuMtxGetPerspectiveD3D(mtx, fovy, aspect, zNear, zFar);
}

// Keeps Nu3dIncludesMtxGetPerspective alive until its real caller is matched.
void Unk_InlineUser_006d4710(NUMTX *mtx) {
    f32 fovy;
    f32 aspect;
    f32 zNear;
    f32 zFar;
    Nu3dIncludesMtxGetPerspective(mtx, &fovy, &aspect, &zNear, &zFar);
}

extern i32 NuRndrDoingScreenGrab;

i32 Unk_006d4730(void) {
    return NuRndrDoingScreenGrab;
}

// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

// Keeps Nu3dIncludesMtxFlipZ alive until its real caller is matched.
void Unk_InlineUser_006d49f0(NUMTX *matrix) {
    Nu3dIncludesMtxFlipZ(matrix);
}

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);
extern nuvec_s g_unk029f25cc[6];

static void SetGlobalsAndCall(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
    g_unk029f25cc[0] = *a0;
    g_unk029f25cc[1] = *a2;
    g_unk029f25cc[2] = *a4;
    g_unk029f25cc[3] = *a1;
    g_unk029f25cc[4] = *a3;
    g_unk029f25cc[5] = *a5;
    NuRndrSetDirectionalLightsPS(a0, a1, a2, a3, a4, a5);
}

#include "lb1/nu2api/numath/nuvec4.h"

struct PcGlobalLightingState {
    NUVEC ambient;
    NUVEC direction[3];
    NUVEC intensity[3];
};

extern "C" PcGlobalLightingState PCGlobalLightingState;

i32 NuRndrSetAmbientLightPS(const NUVEC *colour);

static i32 Unk_006d4af0(NUVEC *colour) {
    PCGlobalLightingState.ambient = *colour;
    return NuRndrSetAmbientLightPS(colour);
}

// Keeps Unk_006d4af0 alive until its real caller is matched.
void Unk_InlineUser_006d4af0(NUVEC *a, NUVEC *b) {
    Unk_006d4af0(a);
    Unk_006d4af0(b);
}

extern NUVEC g_unk029f265c;
extern i32 g_unk029f2668;
extern NUVEC4 g_unk029f266c;
extern i32 g_unk029f267c;

extern "C" i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// from saga-pc nu2api/nu3d_includes.cpp
static void Unk_006d4b20(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != 0) {
        g_unk029f265c = *direction;
        g_unk029f2668 = 0;
    } else {
        g_unk029f2668 = 1;
    }
    if (intensity != 0) {
        g_unk029f266c = *intensity;
        g_unk029f267c = 1;
    } else {
        g_unk029f267c = 0;
    }
    NuRndrSetSpecularLightPS(direction, intensity);
}

// Keeps Unk_006d4b20 alive until its real caller is matched.
void Unk_InlineUser_006d4b20(NUVEC *direction, NUVEC4 *intensity) {
    Unk_006d4b20(direction, intensity);
}

void Unk_InlineUser_006d4a30(nuvec_s *a, nuvec_s *b, nuvec_s *c, nuvec_s *d, nuvec_s *e, nuvec_s *f) {
    SetGlobalsAndCall(a, b, c, d, e, f);
}

typedef struct NUVEC4_6d4bb0 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_6d4bb0;

#define NU_FABS_STORE(destination, source)                                                                                                 \
    do {                                                                                                                                   \
        union {                                                                                                                            \
            f32 value;                                                                                                                     \
            u32 bits;                                                                                                                      \
        } storage;                                                                                                                         \
        u32 bits;                                                                                                                          \
        storage.value = (source);                                                                                                          \
        bits = storage.bits;                                                                                                               \
        bits &= 0x7fffffff;                                                                                                                \
        storage.bits = bits;                                                                                                               \
        (destination) = storage.value;                                                                                                     \
    } while (0)

// from saga-pc nu2api/nu3d_includes.cpp
static void VisibilityAbsoluteFour(NUVEC4_6d4bb0 *destination, NUVEC4_6d4bb0 *source) {
    NU_FABS_STORE(destination->x, source->x);
    NU_FABS_STORE(destination->y, source->y);
    NU_FABS_STORE(destination->z, source->z);
    NU_FABS_STORE(destination->w, source->w);
}

void Unk_InlineUser_006d4bb0(NUVEC4_6d4bb0 *destination, NUVEC4_6d4bb0 *source) {
    VisibilityAbsoluteFour(destination, source);
}

static void AnimQuatNegate(f32 *q) {
    _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

static f32 Vec4Dot(const f32 *a, const f32 *o) {
    __m128 b = _mm_mul_ps(_mm_load_ps(o), _mm_load_ps(a));
    __m128 t = _mm_add_ps(_mm_shuffle_ps(b, b, 0x4e), b);
    t = _mm_add_ss(_mm_shuffle_ps(t, t, 0xb1), t);
    return t.m128_f32[0];
}

// from saga-pc nu2api/nu3d_includes.cpp
static void AnimQuatAlign(f32 *quat, const f32 *reference) {
    if (Vec4Dot(reference, quat) < 0.0f) {
        AnimQuatNegate(quat);
    }
}

// Keeps AnimQuatAlign (and Vec4Dot) alive, emitted out-of-line with the
// original's convention, until its real caller is matched.
void Unk_InlineUser_006d4d70(f32 *quat, const f32 *reference) {
    AnimQuatAlign(quat, reference);
}

// from saga-pc nu2api/nu3d_includes.cpp (AnimQuatLerp)
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction) {
    _mm_store_ps(out, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(b), _mm_load_ps(a)), _mm_set1_ps(fraction)), _mm_load_ps(a)));
}

// Keeps AnimQuatLerp alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006d4dc0(f32 *out, const f32 *a, const f32 *b, f32 fraction) {
    AnimQuatLerp(out, a, b, fraction);
}

static void VuVecNormaliseSse(f32 *out, f32 *src_) {
    __m128 v = _mm_load_ps(src_);
    __m128 sq = _mm_mul_ps(v, v);
    __m128 t = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x4e), sq);
    t = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
    __m128 inv = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(t));
    _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(inv, inv, 0), v));
}

// Keeps VuVecNormaliseSse alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006d4df0(f32 *out, f32 *src_) {
    VuVecNormaliseSse(out, src_);
}

// from saga-pc nu2api/nu3d_includes.cpp (NuQuatMulAligned)
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
    __m128 p = _mm_load_ps(parent);
    __m128 q = _mm_load_ps(rotation);
    __m128 a = _mm_mul_ps(q, p);
    q = _mm_shuffle_ps(q, q, 0x1b);
    __m128 b = _mm_mul_ps(q, p);
    q = _mm_shuffle_ps(q, q, 0xb1);
    __m128 c = _mm_mul_ps(q, p);
    a = _mm_sub_ps(_mm_setzero_ps(), a);
    q = _mm_shuffle_ps(q, q, 0x1b);
    __m128 d = _mm_mul_ps(q, p);
    c = _mm_shuffle_ps(c, c, 0x36);
    d = _mm_shuffle_ps(d, d, 0x6c);
    b = _mm_shuffle_ps(b, b, 0xb4);
    __m128 t0 = _mm_unpacklo_ps(b, c);
    __m128 t1 = _mm_unpacklo_ps(d, a);
    b = _mm_unpackhi_ps(b, c);
    d = _mm_unpackhi_ps(d, a);
    c = _mm_movelh_ps(b, d);
    a = _mm_movelh_ps(t0, t1);
    a = _mm_add_ps(a, _mm_movehl_ps(t1, t0));
    a = _mm_add_ps(a, c);
    d = _mm_movehl_ps(d, b);
    _mm_store_ps(out, _mm_sub_ps(a, d));
}

void Unk_InlineUser_006d4e40(f32 *out, const f32 *parent, const f32 *rotation) {
    NuQuatMulAligned(out, parent, rotation);
}

static __forceinline void NuVec4FabsStore(f32 &destination, f32 source) {
    union {
        f32 value;
        u32 bits;
    } storage;

    u32 bits;
    storage.value = source;
    bits = storage.bits;
    bits &= 0x7fffffff;
    storage.bits = bits;
    destination = storage.value;
}

static void NuVec4AbsPrivate(f32 *out, const f32 *in) {
    NuVec4FabsStore(out[0], in[0]);
    NuVec4FabsStore(out[1], in[1]);
    NuVec4FabsStore(out[2], in[2]);
    NuVec4FabsStore(out[3], in[3]);
}

void Unk_InlineUser_006d4f40(f32 *out, const f32 *in) {
    NuVec4AbsPrivate(out, in);
}

static void NuMtxCopyRaw(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

struct __declspec(align(16)) ScaleVec {
    f32 x, y, z, w;

    __forceinline ScaleVec(f32 s) : w(s) {
    }
};

struct Vec3Scale {
    f32 x, y, z;
    void scale(f32 *out, int n);
};

static f32 Nu3dIncludesVuVecDot(const VuVec &a, const VuVec &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// from lb1 nu2api/nuportal_unk.cpp

// from lb1 nu2api/nuportal_unk.cpp
static void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix) {
    out->x = matrix->m10 * point->y + point->x * matrix->m00 + matrix->m20 * point->z + matrix->m30;
    out->y = matrix->m01 * point->x + matrix->m11 * point->y + matrix->m21 * point->z + matrix->m31;
    out->z = matrix->m02 * point->x + matrix->m12 * point->y + matrix->m22 * point->z + matrix->m32;
    out->w = matrix->m03 * point->x + matrix->m13 * point->y + matrix->m23 * point->z + matrix->m33;
}

void Unk_InlineUser_006d5090(NUVEC4 *out, NUVEC *point, NUMTX *matrix) {
    VisibilityTransformFour(out, point, matrix);
}

static void Unk_006d5100(NUVEC *output, const NUVEC *input, const NUMTX *matrix) {
    f32 x = input->x * matrix->m00 + input->y * matrix->m10 + input->z * matrix->m20;
    f32 y = input->x * matrix->m01 + input->y * matrix->m11 + input->z * matrix->m21;
    f32 z = input->x * matrix->m02 + input->y * matrix->m12 + input->z * matrix->m22;
    output->z = z;
    output->x = x;
    output->y = y;
}

void Unk_InlineUser_006d5100(NUVEC *output, const NUVEC *input, const NUMTX *matrix) {
    Unk_006d5100(output, input, matrix);
    Unk_006d5100(output + 1, input + 1, matrix + 1);
}

// from lb1 nu2api/nuportal_unk.cpp
static void Unk_006d5160(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
    NuMtxMulArrayVU0(out, left, right, count);
}

void Unk_InlineUser_006d5160(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
    Unk_006d5160(out, left, right, count);
    Unk_006d5160(out + 1, left + 1, right + 1, count);
}

f32 VuVec::Dot(const VuVec &other) const {
    return Nu3dIncludesVuVecDot(*this, other);
}

struct __declspec(align(16)) Unk006d5210Vec4 {
    f32 x, y, z, w;
    Unk006d5210Vec4 operator-() const;
};

Unk006d5210Vec4 Unk006d5210Vec4::operator-() const {
    Unk006d5210Vec4 result;
    result.x = -x;
    result.y = -y;
    result.z = -z;
    result.w = 1.0f;
    return result;
}

void Vec3Scale::scale(f32 *out, int n) {
    ScaleVec s((f32)n);
    out[0] = x * s.w;
    out[1] = y * s.w;
    out[2] = z * s.w;
}

struct Vec4Copy {
    f32 v[4];
    Vec4Copy *assign(const Vec4Copy *o);
};

Vec4Copy *Vec4Copy::assign(const Vec4Copy *o) {
    f32 y = o->v[1];
    f32 z = o->v[2];
    f32 w = o->v[3];
    v[0] = o->v[0];
    v[1] = y;
    v[2] = z;
    v[3] = w;
    return this;
}

struct Unk_006d51c0_s {
    void Cross(nuvec_s *left, nuvec_s *right);
};

void Unk_006d51c0_s::Cross(nuvec_s *left, nuvec_s *right) {
    NuVecCross((nuvec_s *)this, left, right);
}

struct Unk006d5280Mtx {
    f32 m[16];
    Unk006d5280Mtx *Unk_006d5280(f32 *src);
};

Unk006d5280Mtx *Unk006d5280Mtx::Unk_006d5280(f32 *src) {
    NuMtxCopyRaw(m, src);
    return this;
}

struct Unk006d5290Mtx {
    f32 m[12];
    NUVEC4 GetColumn(i32 column) const;
};

NUVEC4 Unk006d5290Mtx::GetColumn(i32 column) const {
    NUVEC4 result;
    result.x = m[column];
    result.y = m[column + 4];
    result.z = m[column + 8];
    result.w = 0.0f;
    return result;
}

void Unk_006d52c0(void) {
}

i16 Unk_006d4910(f32 value) {
    return 0x4000 - NuASin(value);
}

static __declspec(noinline) void Nu3dIncludesVecNeg(NUVEC *destination, const NUVEC *source) {
    destination->x = -source->x;
    destination->y = -source->y;
    destination->z = -source->z;
}

// Keeps Nu3dIncludesVecNeg alive and static until its caller is in this file.
void Unk_InlineUser_006d4cc0(NUVEC *destination, const NUVEC *source) {
    Nu3dIncludesVecNeg(destination, source);
}

struct nueffecttex_s;

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels, i32 format, i32 usage);

i32 NuEffectTexGetLevels(nueffecttex_s *tex); // NuEffectTexGetLevels

void PCGraphicsDestroyRenderTexture(nueffecttex_s *tex); // releases the effect texture

struct NuPostFilterGen {
    NuPostFilterGen();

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
    void releaseAllResources();

    bool enabled; // 0x04
    i32 program;  // 0x08
};
struct nushaderprogram_s;
struct UnkRenderTexFilter;
struct UnkGraphicsRenderTexture;
struct Unk006d5db0Shaders;

struct Unk006fe5bloom { // bloom parameters, only the fields used here
    u32 pad0[7];
    f32 iterations; // 0x1c
    f32 blend;      // 0x20
    f32 threshold;  // 0x24
};

struct NU_POST_DOF_PARAMETERS {
    u32 unk0;
    f32 strength;      // 0x04
    f32 near_distance; // 0x08
    f32 far_distance;  // 0x0c
    i32 mode;          // 0x10
    i32 bias;          // 0x14
};

struct NuMainFilterGen : NuPostFilterGen {
    void SetFilterEnabled(i32 filter, bool enable);
    void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
    void SetBloomParameters(Unk006fe5bloom *parameters);
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
    void Unk_006d55f0(i32 a, f32 b, f32 c, i32 d);
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
    void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

    // +8 (program) .. +0x18: the dof / motion blur shader variants
    Unk006d5db0Shaders *program0c;
    Unk006d5db0Shaders *program10;
    Unk006d5db0Shaders *program14;
    Unk006d5db0Shaders *program18;
    u8 pad1c[0x44 - 0x1c];
    nushaderprogram_s *program44; // 0x44
    nushaderprogram_s *program48; // 0x48
    u8 pad4c[4];
    Unk006d5db0Shaders *program50;     // 0x50
    u16 u54;                           // 0x54, saga's dof_enabled/bloom_enabled (one word store here)
    bool motion_blur_enabled;          // 0x56
    u8 u57;                            // 0x57
    i32 active_filter_count;           // 0x58
    nueffecttex_s *blur_texture;       // 0x5c
    nueffecttex_s *downsample_texture; // 0x60
    nueffecttex_s *texture64;          // 0x64
    i32 texture64_size;                // 0x68
    u32 texture64_levels;              // 0x6c
    f32 blur_gain;                     // 0x70
    u32 downsample_lod;                // 0x74
    f32 blur_radius;                   // 0x78
    Unk006fe5bloom *bloom;             // 0x7c
    f32 dof_strength;                  // 0x80
    f32 dof_near;                      // 0x84
    f32 dof_far;                       // 0x88
    f32 dof_blur;                      // 0x8c
    i32 dof_mode;                      // 0x90
    i32 dof_bias;                      // 0x94
    NUMTX motion_previous;             // 0x98
    NUMTX motion_current;              // 0xd8
    f32 motion_scale;                  // 0x118
    f32 motion_maximum;                // 0x11c
    f32 motion_falloff;                // 0x120
    i32 unk124;                        // 0x124
    f32 unk128;                        // 0x128
    f32 unk12c;                        // 0x12c
    i32 unk130;                        // 0x130
};

struct NuPostFilter : NuPostFilterGen {
    NuPostFilter();
    static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, nushaderprogram_s *program,
                     nueffecttex_s *extra);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
};

struct Unk_006d53e0_s {
    i32 key;    // 0x0
    i32 unk_04; // 0x4
    i32 count;  // 0x8
    Unk_006d53e0_s();
    ~Unk_006d53e0_s();
    i32 IsKey(i32 v);
    void Push(i32 v, i32 k);
};

Unk_006d53e0_s::Unk_006d53e0_s() {
    count = 0;
}

Unk_006d53e0_s::~Unk_006d53e0_s() {
}

i32 Unk_006d53e0_s::IsKey(i32 v) {
    return unk_04 == v;
}

void Unk_006d53e0_s::Push(i32 v, i32 k) {
    ++count;
    unk_04 = v;
    key = k;
}

Unk_006d53e0_s g_unk029f7f40[0x100]; // the ports of the data port manager

struct Unk_006d5420_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    void Dec();
};

void Unk_006d5420_s::Dec() {
    --value;
}

struct Unk_006d5430_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

i32 Unk_006d5430_s::Get() {
    return value;
}

struct Unk_006d5440_s {
    i32 value; // 0x0
    void Set(i32 v);
};

void Unk_006d5440_s::Set(i32 v) {
    value = v;
}

struct Unk_006d5450_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_006d5450_s::Get() {
    return value;
}

struct Unk_006d54a0_s {
    struct Entry {
        i32 value;
        i32 unk_04[2];
    };

    i32 Unk_006d54a0(i32 i);
    Entry *Unk_006d5460(i32 i);
    void Unk_006d5480(i32 i, i32 v);
};

Unk_006d54a0_s::Entry *Unk_006d54a0_s::Unk_006d5460(i32 i) {
    Entry *e = &((Entry *)this)[i];
    --e->unk_04[1];
    return e;
}

void Unk_006d54a0_s::Unk_006d5480(i32 i, i32 v) {
    ((Entry *)this)[i].value = v;
}

i32 Unk_006d54a0_s::Unk_006d54a0(i32 i) {
    return ((Entry *)this)[i].value;
}

u8 Unk_006d54b0(void) {
    return 0;
}

NuPostFilterGen::NuPostFilterGen() : enabled(false) {
}

void NuPostFilterGen::releaseAllResources() {
    destroyTextureResources();
    destroyResources();
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::SetFilterEnabled(i32 filter, bool enable) {
    bool &flag = ((bool *)&u54)[filter];
    if (enable) {
        if (!flag) {
            ++active_filter_count;
            flag = true;
        }
    } else if (flag) {
        --active_filter_count;
        flag = false;
    }
}

void NuMainFilterGen::SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters) {
    dof_strength = parameters->strength;
    dof_near = parameters->near_distance;
    dof_far = parameters->far_distance;
    dof_bias = parameters->bias;
    dof_mode = parameters->mode;
}

void NuMainFilterGen::SetBloomParameters(Unk006fe5bloom *parameters) {
    bloom = parameters;
    bloom->blend /= 10.0;
    if (bloom->iterations <= 1.0f) {
        bloom->iterations = 1.0f;
    }
}

void NuMainFilterGen::SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    motion_previous = *previous;
    motion_current = *current;
    motion_scale = scale;
    motion_maximum = maximum;
    motion_falloff = falloff;
}

void NuMainFilterGen::Unk_006d55f0(i32 a, f32 b, f32 c, i32 d) {
    unk124 = a;
    unk128 = b;
    unk12c = c;
    unk130 = d;
}

struct Unk_006d5620_s {
    i32 a; // 0x0
    i32 b; // 0x4
};

static __declspec(noinline) i32 Unk_006d5620(const Unk_006d5620_s *left, const Unk_006d5620_s *right) {
    return left->a == right->a && left->b == right->b;
}

// Keeps Unk_006d5620 alive and static until its caller is in this file.
i32 Unk_InlineUser_006d5620(const Unk_006d5620_s *left, const Unk_006d5620_s *right) {
    return Unk_006d5620(left, right);
}

void __fastcall Unk_006d5640(nueffecttex_s *tex) {
    PCGraphicsDestroyRenderTexture(tex);
}

u32 __fastcall Unk_006d5650(nueffecttex_s *tex) {
    return NuEffectTexGetLevels(tex);
}

struct Unk_lb1x006fdde0_s {
    void SetLowNibbles(u32 low, u32 high);
};

void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high);

struct nueffecttex_s {
    u8 pad[0x30];
    i32 GetWidth() const;
    i32 GetHeight() const;
    void SetFilter(i32 first, i32 second, i32 third);
    void SetWrap(i32 first, i32 second);
};

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void Unk_lb1x006fdde0_s::SetLowNibbles(u32 low, u32 high) {
    PCGraphicsEffectTextureSetLowNibbles((struct UnkGraphicsRenderTexture *)(nueffecttex_s *)this, low, high);
}

// 56-byte effect texture; layout unknown here.

void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first, i32 second);

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
void nueffecttex_s::SetWrap(i32 first, i32 second) {
    PCGraphicsEffectTextureSetWrapFields(this, first, second);
}

struct Unk_006d5660_s {
    void SetLowNibbles(u32 low, u32 high);
};

void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high);

void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first, i32 second);

struct UnkGraphicsRenderTexture;

void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high);

struct Unk_lb1x006fde10_s {
    void SetLowNibbles(u32 low, u32 high);
};

void PCGraphicsEffectTextureSetSamplerExtra(UnkGraphicsRenderTexture *texture, i32 value);

struct Unk_006d56a0_s {
    void SetSamplerExtra(i32 value);
};

void Unk_006d56a0_s::SetSamplerExtra(i32 value) {
    PCGraphicsEffectTextureSetSamplerExtra((UnkGraphicsRenderTexture *)this, value);
}

i32 Unk_006d56c0(void) {
    return PCDeviceHardwareVertexProcessingPC;
}
struct UnkGraphicsRenderTexture;

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

void PCGraphicsBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage);
extern "C" u32 PCDeviceSamplerInvalidation[][2];

// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage) {
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if (PCDeviceSamplerInvalidation[stage][0] != sampler_tuple[0] || PCDeviceSamplerInvalidation[stage][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture(texture, stage);
}

void Unk_006d5710(void) {
    for (i32 i = 0; i != 16; i++) {
        PCDeviceSamplerInvalidation[i][0] = 0xffffffff;
        PCDeviceSamplerInvalidation[i][1] = 0xffffffff;
    }
}

void FUN_0066a370(i32 a, i32 b, i32 c, i32 d);

static __declspec(noinline) void FUN_006d5730(i32 p) {
    FUN_0066a370(0x11, 0, 1, p);
}

// Keeps FUN_006d5730 alive and static until its caller is in this file.
void Unk_InlineUser_006d5730(i32 p) {
    FUN_006d5730(p);
}

struct Unk006d5db0Shaders {
    void *vertex;
    void *pixel;
};

extern "C" void PCDeviceSetPixelShader(void *shader);

extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *g_nutex_029ddcc8;
extern void *g_nutex_029ddccc;
extern u8 PcGeometryViewMatrix[];

u8 *Unk_006d5740(void) {
    return PcGeometryViewMatrix;
}

extern NUMTX PcGeometryProjectionMatrix;

NUMTX *Unk_006d5750(void) {
    return &PcGeometryProjectionMatrix;
}

extern char PcGeometryViewProjectionMatrix[];

char *Unk_006d5760(void) {
    return PcGeometryViewProjectionMatrix;
}

extern NUVEC4 g_unk00b10d40;

void NuShaderManagerSetfv(i32 a, i32 b);

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void Unk_lb1x006fdf00(const NUVEC4 *tint) {
    g_unk00b10d40 = *tint;
    NuShaderManagerSetfv(0x37, (i32)&tint->x);
}

extern i32 g_unk00973300;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct NUVEC4_6d5770 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_6d5770;

#define SHADER_UNIFORM_K_TINT 56

void NuShaderManagerSetfv(i32 semantic, const f32 *values);

extern NUVEC4_6d5770 NuDisplayHandlerTint;

// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesSetTint(const NUVEC4_6d5770 *tint) {
    NuDisplayHandlerTint = *tint;
    NuShaderManagerSetfv(SHADER_UNIFORM_K_TINT, &tint->x);
}

void Unk_InlineUser_006d5770(const NUVEC4_6d5770 *tint) {
    Nu3dIncludesSetTint(tint);
}

static void Unk_006d57a0(i32 mode) {
    switch (mode) {
        case 0:
            PCDeviceSetRenderState(0x16, 1);
            PCDeviceSetRenderState(0xf, 0);
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(7, 0);
            PCDeviceSetRenderState(0x34, 0);
            break;
        case 2:
            PCDeviceSetRenderState(0x16, 1);
            PCDeviceSetRenderState(0xf, 0);
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 0);
            PCDeviceSetRenderState(0x17, 4);
            break;
        case 1:
            PCDeviceSetRenderState(0x16, 1);
            PCDeviceSetRenderState(0xf, 0);
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 1);
            PCDeviceSetRenderState(0x17, 8);
            break;
        case 4:
            PCDeviceSetRenderState(0x16, 1);
            PCDeviceSetRenderState(0xf, 1);
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0x17, 4);
            break;
    }
}

// Keeps Unk_006d57a0 alive and static until its real caller is matched.
void Unk_InlineUser_006d57a0(i32 mode) {
    Unk_006d57a0(mode);
}

static void Unk_006d58a0(i32 mode) {
    switch (mode) {
        case 0:
            PCDeviceSetRenderState(0x34, 0);
            break;
        case 1:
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
            break;
        case 2:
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
            break;
        case 3:
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 1);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0xbd, 6);
            PCDeviceSetRenderState(0x36, 6);
            PCDeviceSetRenderState(0xbb, 6);
            PCDeviceSetRenderState(0x37, 1);
            PCDeviceSetRenderState(0xbc, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0xba, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            break;
        case 4:
            PCDeviceSetRenderState(0x16, 2);
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0x36, 6);
            PCDeviceSetRenderState(0x37, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            break;
        case 5:
            PCDeviceSetRenderState(0x16, 3);
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0x36, 6);
            PCDeviceSetRenderState(0x37, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            break;
        case 6:
            PCDeviceSetRenderState(0x16, 2);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(7, 0);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0x36, 1);
            PCDeviceSetRenderState(0x37, 3);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            break;
        case 7:
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(7, 0);
            PCDeviceSetRenderState(0x38, 3);
            PCDeviceSetRenderState(0x36, 1);
            PCDeviceSetRenderState(0x37, 2);
            PCDeviceSetRenderState(0x35, 2);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0xff);
            PCDeviceSetRenderState(0x3b, 0xff);
            break;
    }
}

// Keeps Unk_006d58a0 alive and static until its real caller is matched.
void Unk_InlineUser_006d58a0(i32 mode) {
    Unk_006d58a0(mode);
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void Unk_006d5b40(i32 mode) {
    g_unk00973300 = mode;
    switch (mode) {
        case 0:
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 1);
            PCDeviceSetRenderState(0x17, 4);
            break;
        case 1:
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 0);
            PCDeviceSetRenderState(0x17, 4);
            break;
        case 2:
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 1);
            PCDeviceSetRenderState(0x17, 8);
            break;
        case 3:
            PCDeviceSetRenderState(7, 0);
            break;
    }
}

// Keeps Unk_006d5b40 alive until its real caller is matched.
void Unk_InlineUser_006d5b40(i32 mode) {
    Unk_006d5b40(mode);
}

extern "C" u8 PCDeviceStateCacheEnabled;
extern "C" i32 g_unk009d1f3c;

static void Unk_006d5bd0(i32 mode, u32 value) {
    if (PCDeviceStateCacheEnabled && g_unk009d1f3c == mode && mode != 0xa) {
        return;
    }
    PCDeviceSetRenderState(0xce, 0);
    switch (mode) {
        case 0:
        case 0xf:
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
        case 0xa:
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(0xf, 1);
            PCDeviceSetRenderState(0x18, value);
            PCDeviceSetRenderState(0x19, 7);
            break;
    }
    g_unk009d1f3c = mode;
}

// Keeps Unk_006d5bd0 alive and static until its real caller is matched.
void Unk_InlineUser_006d5bd0(i32 mode, u32 value) {
    Unk_006d5bd0(mode, value);
}

void Unk_006d5cf0(void) {
}

void Unk_006d5d00(void) {
}

static __declspec(noinline) void Unk_006d5d10(i32 mode) {
    switch (mode) {
        case 2:
            PCDeviceSetRenderState(0x16, 1);
            break;
        case 1:
            PCDeviceSetRenderState(0x16, 2);
            break;
        case 0:
            PCDeviceSetRenderState(0x16, 3);
            break;
    }
}

// Keeps Unk_006d5d10 alive until its real caller is matched.
void Unk_InlineUser_006d5d10(i32 mode) {
    Unk_006d5d10(mode);
}

i32 Unk_006bc9f0(void);

struct Unk_006d5d50_s {
    i32 Call(i32 a, i32 b, i32 c);
};

i32 Unk_006d5d50_s::Call(i32 a, i32 b, i32 c) {
    return ((i32(*)(Unk_006d5d50_s *, i32, i32, i32))Unk_006bc9f0)(this, a, b, c);
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

static void Unk_006d5d70(u32 reg, const f32 *data, i32 floats) {
    PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

static void Unk_006d5d90(u32 reg, const f32 *data, i32 floats) {
    PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006d5d70 and Unk_006d5d90 alive until their real callers are
// matched.
void Unk_InlineUser_006d5d70(u32 reg, const f32 *data, i32 floats) {
    Unk_006d5d70(reg, data, floats);
    Unk_006d5d70(reg + 1, data + 4, floats + 1);
    Unk_006d5d90(reg, data, floats);
    Unk_006d5d90(reg + 1, data + 4, floats + 1);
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

void Unk_006d5e20(void) {
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
}

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
void __stdcall Unk_006d5e30(u32 reg, const f32 *data, i32 floats) {
    PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

extern nueffecttex_s *g_unk029ddcfc;

nueffecttex_s *Unk_006d5e60(void) {
    return g_unk029ddcfc;
}

NuPostFilter::NuPostFilter() {
}

void NuMainFilterGen::initTextureResources(i32 width, i32 height) {
    texture64_size = 0x200;
    texture64_levels = 4;
    blur_texture = NuEffectTexCreate2D(0x200, 0x200, 2, 0x21, 2);
    downsample_lod = 0;
    i32 w = width;
    i32 h = height;
    for (i32 i = 0; i < 3; ++i) {
        if (w < 128 || h < 128) {
            break;
        }
        ++downsample_lod;
        w /= 2;
        h /= 2;
    }
    downsample_texture = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
    texture64 = NuEffectTexCreate2D(texture64_size, texture64_size, texture64_levels, 0x21, 2);
    texture64_levels = NuEffectTexGetLevels(texture64);
    if (downsample_lod >= texture64_levels) {
        downsample_lod = texture64_levels - 1;
    }
    if (height < 704) {
        dof_blur -= 1.0f;
        blur_radius -= 0.85f;
        blur_gain -= 0.5f;
    }
}

void NuMainFilterGen::destroyTextureResources() {
    PCGraphicsDestroyRenderTexture(blur_texture);
    PCGraphicsDestroyRenderTexture(downsample_texture);
    PCGraphicsDestroyRenderTexture(texture64);
}

void NuMainFilterGen::reset() {
    enabled = false;
    u54 = 0;
    motion_blur_enabled = false;
    active_filter_count = 0;
}

struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

struct Unk006fe540Shaders {
    IDirect3DVertexShader9 *vertex;
    IDirect3DPixelShader9 *pixel;
};

extern nushaderprogram_s *g_unk029f3e2c;
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third);
struct PCEffectTexView;
extern PCEffectTexView *g_unk029dcc0c;
extern nushaderprogram_s *g_unk029f3e48;

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void NuMainFilterGen::preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal) {
    if (*(u8 *)&u54 != 0 || *((u8 *)&u54 + 1) != 0) {
        if (normal != 0) {
            PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)normal, 2, 2, 0);
            PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
            NuPostFilter::copy(texture64, 0, color, 0, program48, (nueffecttex_s *)g_unk029dcc0c);
        } else {
            NuPostFilter::copy(texture64, 0, color, 0, (nushaderprogram_s *)(Unk006fe540Shaders *)g_unk029f3e2c, 0);
        }
        i32 levels;
        if (*(u8 *)&u54 != 0) {
            levels = texture64_levels - 1;
        } else {
            levels = downsample_lod;
        }
        NuPostFilter::blur7x7(texture64, 0, texture64, 1, 1, levels, true, 1.0f, g_unk029f3e48);
        if (*(1 + (u8 *)&u54) != 0) {
            f32 threshold[4];
            threshold[0] = bloom->threshold < 0.0f ? 0.0f : (bloom->threshold > 1.0f ? 1.0f : bloom->threshold);
            threshold[1] = 0.0f;
            threshold[2] = 0.0f;
            threshold[3] = 0.0f;
            Nu3dSetShaders(program50);
            PCDeviceSetVertexShaderConstantsF(0xae, threshold, 1);
            PCDeviceSetVertexShaderConstantsF(0xaf, g_unk009a7620, 1);
            NuPostFilter::copy(downsample_texture, 0, texture64, downsample_lod, (nushaderprogram_s *)program50, 0);
            if (bloom->iterations >= 1.0f) {
                NuPostFilter::blur7x7(downsample_texture, 0, downsample_texture, 0, (i32)bloom->iterations, 1, false, 1.0f, g_unk029f3e48);
            }
        }
    }
}

struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

extern nushaderprogram_s *g_unk029f3e2c;
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third);
struct PCEffectTexView;
extern PCEffectTexView *g_unk029dcc0c;
extern nushaderprogram_s *g_unk029f3e48;

void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third);
extern Unk006d5db0Shaders *g_unk029f3a88;

void FUN_006cb4b0(void *info, i32 zero, void *tex);

void FUN_006befb0();

// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth) {
    Unk006d5db0Shaders *shaders;
    if (*(u8 *)&u54 != 0) {
        if (dof_bias == 1) {
            shaders = motion_blur_enabled ? program18 : program14;
        } else {
            shaders = motion_blur_enabled ? program10 : (Unk006d5db0Shaders *)program;
        }
    } else {
        shaders = program0c;
    }
    Nu3dSetShaders(shaders);
    if (*(u8 *)&u54 != 0) {
        f32 fov;
        f32 aspect;
        f32 near_z;
        f32 far_z;
        NuMtxGetPerspectiveD3D(&PcGeometryProjectionMatrix, &fov, &aspect, &near_z, &far_z);
        f32 projection_scale = far_z / (far_z - near_z);
        f32 product = dof_strength * dof_near * dof_far;
        f32 denominator = near_z * projection_scale * (dof_far - dof_near);
        f32 values[4];
        values[0] = product / denominator;
        values[1] = dof_strength * dof_near / (dof_far - dof_near) - projection_scale * product / denominator;
        values[2] = dof_blur;
        values[3] = 0.0f;
        PCDeviceSetVertexShaderConstantsF(0x83, values, 1);
    }
    if (motion_blur_enabled) {
        NUMTX bias = {0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.5f, 0.0f, 1.0f};
        NUMTX inverse_bias;
        NUMTX inverse_previous;
        NUMTX transform;
        NuMtxInvH(&inverse_bias, &bias);
        NuMtxInvH(&inverse_previous, &motion_previous);
        NuMtxMulH(&transform, &inverse_bias, &inverse_previous);
        NuMtxMulH(&transform, &transform, &motion_current);
        NuMtxMulH(&transform, &transform, &bias);
        NuMtxTranspose(&transform, &transform);
        PCDeviceSetPixelShaderConstantsF(0x84, (f32 *)&transform, 4);
    }
    if (*(u8 *)&u54 != 0 || motion_blur_enabled) {
        PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)depth, 1, 1, 0);
        Nu3dIncludesBindEffectTexture(depth, 2);
        FUN_006cb4b0(blur_texture, 0, 0);
        FUN_006befb0();
        PCGraphicsBindEffectTexture(0, 2);
        if (dof_mode > 0) {
            NuPostFilter::blur7x7(blur_texture, 0, blur_texture, 1, dof_mode, 1, true, g_unk00978ab0, program44);
        }
    }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
    v[2] = NuFabs(a);
    v[3] = NuFdiv(a, v[4]);
    v[5] = NuFsign(a);
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Copy(v + 4, v);
    NuVec4Set(v, a, a, a, a);
    NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
    NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
    v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
    NuVecZeroInline(v + 80);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006d4c60(f32 *v) {
    NuVecAddInline(v, v + 4, v + 8);
    NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006d4ec0(f32 *v) {
    v[12] = NuVecDotInline(v, v + 4);
    v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006d4ce0(f32 *v) {
    NuVec4NormInline(v, v + 4);
    NuVecCrossInline(v, v + 4, v + 8);
    NuVecMinInline(v, v + 4, v + 8);
    NuVecMaxInline(v, v + 4, v + 8);
    NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006d4c50(f32 *v, i32 i) {
    NuVec4ZeroW1Inline(v + 12);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006d52d0(f32 *v, i32 i) {
    NuPrim2DAddCLR((u32)i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006d5340(f32 *v, i32 i) {
    NuPrim2DAddUVInline(v[0], v[1]);
    NuPrim2DAddXYZInline(v[0], v[1], v[2]);
    NuPrimPushCoordSystemInline(i);
    NuPrimPopCoordSystemInline();
}

extern u8 NuPostLastFrameEffect;
extern i32 NuPostEffectsRan;

struct PC_POST_BUFFER_PROXY {
    i32 unk00;
    i32 kind;
    u8 enabled;
    u8 resolved;
    void Resolve();
    void SetProxy(i32 a, i32 b, u8 c, u8 d);
};

void Unk_006bcaa0(i32, u8);

struct Unk_006d6420_s {
    u8 unk_00[0x9];
    u8 value; // 0x9
    u8 Get();
};

void PC_POST_BUFFER_PROXY::SetProxy(i32 a, i32 b, u8 c, u8 d) {
    unk00 = a;
    kind = b;
    enabled = c;
    resolved = d;
}

u8 Unk_006d6420_s::Get() {
    return value;
}

void PC_POST_BUFFER_PROXY::Resolve() {
    Unk_006bcaa0(kind, enabled);
    resolved = 1;
}

struct Unk_006d6450_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_006d6450_s::Get() {
    return value;
}

struct Unk_006d6460_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_006d6460_s::Set(u8 v) {
    value = v;
}

struct NuMotionFilterGen_febd0 {
    u8 unk_00[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuMotionFilterGen_febd0::SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    this->previous = *previous;
    this->current = *current;
    this->scale = scale;
    this->maximum = maximum;
    this->falloff = falloff;
}

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;

static __declspec(noinline) void Unk_006d64c0(i32 *width, i32 *height) {
    *width = PS2_REZ_W;
    *height = PS2_REZ_H;
}

// Keeps Unk_006d64c0 alive and static until its caller is in this file.
void Unk_InlineUser_006d64c0(i32 *width, i32 *height) {
    Unk_006d64c0(width, height);
}

void Unk_006d64e0(void) {
}

void Unk_006d64f0(void) {
}

extern char NuPostFilterGen_vtable[];

struct NuPostFilterParams_fee10 {
    char pad0[0x160];
    f32 f160, f164, f168, f16c, f170, f174;
    char pad178[0x240 - 0x178];
    f32 f240;
    char pad244[0x250 - 0x244];
    f32 f250;
    char pad254[0x514 - 0x254];
    f32 f514;
    char pad518[0x520 - 0x518];
    f32 f520;
    f32 Get(i32 which);
};

struct Unk_006d6500_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_006d6500_s::Get() {
    return value;
}

struct Unk_006d6510_s {
    u8 unk_00[0x5];
    u8 value; // 0x5
    u8 Get();
};

u8 Unk_006d6510_s::Get() {
    return value;
}

struct Unk_006d6520_s {
    u8 unk_00[0x6];
    u8 value; // 0x6
    u8 Get();
};

u8 Unk_006d6520_s::Get() {
    return value;
}

struct Unk_006d6530_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    i32 *Get();
};

i32 *Unk_006d6530_s::Get() {
    return &value;
}

struct Unk_006d6540_s {
    u8 unk_00[0x20];
    i32 value; // 0x20
    i32 *Get();
};

i32 *Unk_006d6540_s::Get() {
    return &value;
}

struct Unk_006d6550_s {
    u8 unk_00[0x30];
    f32 value; // 0x30
    f32 Get();
};

f32 Unk_006d6550_s::Get() {
    return value;
}

struct Unk_006d6560_s {
    u8 unk_00[0x34];
    f32 value; // 0x34
    f32 Get();
};

f32 Unk_006d6560_s::Get() {
    return value;
}

struct Unk_006d6570_s {
    u8 unk_00[0x38];
    f32 value; // 0x38
    f32 Get();
};

f32 Unk_006d6570_s::Get() {
    return value;
}

struct Unk_006d6580_s {
    u8 unk_00[0x3c];
    f32 value; // 0x3c
    f32 Get();
};

f32 Unk_006d6580_s::Get() {
    return value;
}

struct Unk_006d6590_s {
    u8 unk_00[0x40];
    f32 value; // 0x40
    f32 Get();
};

f32 Unk_006d6590_s::Get() {
    return value;
}

struct Unk_006d65a0_s {
    u8 unk_00[0x44];
    i32 value; // 0x44
    i32 Get();
};

i32 Unk_006d65a0_s::Get() {
    return value;
}

struct Unk_006d65b0_s {
    u8 unk_00[0x48];
    nuvec_s value; // 0x48
    nuvec_s Get();
};

nuvec_s Unk_006d65b0_s::Get() {
    return value;
}

struct Unk_006d65d0_s {
    u8 unk_00[0x54];
    f32 value; // 0x54
    f32 Get();
};

f32 Unk_006d65d0_s::Get() {
    return value;
}

struct Unk_006d65e0_s {
    u8 unk_00[0x58];
    f32 value; // 0x58
    f32 Get();
};

f32 Unk_006d65e0_s::Get() {
    return value;
}

struct Unk_006d65f0_s {
    u8 unk_00[0x5c];
    f32 value; // 0x5c
    f32 Get();
};

f32 Unk_006d65f0_s::Get() {
    return value;
}

struct Unk_006d6600_elem {
    u8 unk_00[0x2d0];
};

struct Unk_006d6600_s {
    u8 unk_00[0x180];
    Unk_006d6600_elem elems[1]; // 0x180
    Unk_006d6600_elem *Get(i32 index);
};

Unk_006d6600_elem *Unk_006d6600_s::Get(i32 index) {
    return &elems[index];
}

struct Unk_006d6620_elem {
    u8 unk_00[0x284];
    i32 normal; // 0x284
    i32 marked; // 0x288
    u8 unk_28c[0x2d0 - 0x28c];
};

struct Unk_006d6620_obj {
    u8 unk_00[0x268];
    u8 count : 4; // 0x268
};

struct Unk_006d6620_s {
    u8 unk_00[0x180];
    Unk_006d6620_elem elems[1]; // 0x180
    i32 Get(i32 index, Unk_006d6620_obj *obj);
};

i32 Unk_006d6620_s::Get(i32 index, Unk_006d6620_obj *obj) {
    if (obj->count > 0) {
        return elems[index].marked;
    }
    return elems[index].normal;
}

struct Unk_006d6660_s {
    u8 unk_00[0x1260];
    i32 value; // 0x1260
    i32 Get();
};

i32 Unk_006d6660_s::Get() {
    return value;
}

struct Unk_006d6670_s {
    Unk_006d6670_s *Get();
};

Unk_006d6670_s *Unk_006d6670_s::Get() {
    return this;
}

struct Unk_006d6680_s {
    u8 unk_00[0x1264];
    i32 value; // 0x1264
    i32 *Get();
};

i32 *Unk_006d6680_s::Get() {
    return &value;
}

struct Unk_006d6690_s {
    u8 unk_00[0xe0];
    i32 value; // 0xe0
    i32 *Get();
};

i32 *Unk_006d6690_s::Get() {
    return &value;
}

struct Unk_006d66a0_s {
    u8 unk_00[0x120];
    i32 value; // 0x120
    i32 *Get();
};

i32 *Unk_006d66a0_s::Get() {
    return &value;
}

f32 NuPostFilterParams_fee10::Get(i32 which) {
    switch (which) {
        case 0:
            return f160;
        case 1:
            return f164;
        case 2:
            return f168;
        case 3:
            return f16c;
        case 6:
        case 7:
            return f250;
        case 8:
            return f520;
        case 9:
        case 10:
        case 11:
        case 15:
        case 16:
            return f514;
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
            return f240;
        case 19:
            return f170;
        case 20:
            return f174;
    }
    return 0.0f;
}

struct Unk_006d6770_s {
    i32 value; // 0x0
    void Set(i32 which, i32 v);

    // Parameter 5 has a setter with nothing to do on PC.
    void SetUnused(i32 v) {
    }

    i32 Get(i32 which);

    i32 GetUnused() {
        return 0;
    }
};

void Unk_006d6770_s::Set(i32 which, i32 v) {
    switch (which) {
        case 4:
            value = v;
            break;
        case 5:
            SetUnused(v);
            break;
    }
}

i32 Unk_006d6770_s::Get(i32 which) {
    switch (which) {
        case 4:
            return value;
        case 5:
            return GetUnused();
    }
    return 0;
}

struct Unk_006d67b0_elem {
    u8 unk_00[0x2ac];
    i32 items[8]; // 0x2ac
    i32 count;    // 0x2cc
};

struct Unk_006d67b0_s {
    u8 unk_00[0x180];
    Unk_006d67b0_elem elems[1]; // 0x180
    void Add(i32 index, i32 item);
};

void Unk_006d67b0_s::Add(i32 index, i32 item) {
    Unk_006d67b0_elem *elem = &elems[index];
    elem->items[elem->count] = item;
    elem->count++;
}

struct Unk_006d67e0_s {
    u8 unk_00[0x12e0];
    i32 value; // 0x12e0
    i32 Get();
};

i32 Unk_006d67e0_s::Get() {
    return value;
}

struct Unk_006d67f0_s {
    u8 unk_00[0x12e0];
    i32 value; // 0x12e0
    void Set(i32 v);
};

void Unk_006d67f0_s::Set(i32 v) {
    value = v;
}

struct Unk_006d6800_s {
    u8 unk_00[0x12e4];
    i32 value; // 0x12e4
    void Set(i32 v);
};

void Unk_006d6800_s::Set(i32 v) {
    value = v;
}

struct Unk_006d6810_s {
    u8 unk_00[0x12e4];
    i32 value; // 0x12e4
    i32 Get();
};

i32 Unk_006d6810_s::Get() {
    return value;
}

struct Unk_006d6820_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_006d6820_s::Set(u8 v) {
    value = v;
}

struct Unk_lb1x006fef70_s {
    u8 unk_00[0x50];
    i32 value; // 0x50
    i32 Get();
};

struct Unk_lb1x006fef80_s {
    u8 unk_00[0x4c];
    i32 value; // 0x4c
    i32 Get();
};

struct Unk_lb1x006fef90_params {
    i32 v[7];
};

struct Unk_lb1x006fef90_s {
    u8 unk_00[0x38];
    Unk_lb1x006fef90_params params; // 0x38
    void Set(const Unk_lb1x006fef90_params *p);
};

extern i32 g_unk029f3aec;

struct Unk_006d6830_s {
    u8 unk_00[0x48];
    i32 value; // 0x48
    i32 Get();
};

i32 Unk_006d6830_s::Get() {
    return value;
}

struct Unk_006d6840_s {
    u8 unk_00[0x44];
    i32 value; // 0x44
    i32 Get();
};

i32 Unk_006d6840_s::Get() {
    return value;
}

struct Unk_006d6850_params {
    i32 v[7];
};

struct Unk_006d6850_s {
    u8 unk_00[0x30];
    Unk_006d6850_params params; // 0x30
    void Set(const Unk_006d6850_params *p);
};

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void Unk_006d6850_s::Set(const Unk_006d6850_params *p) {
    params = *p;
}

i32 Unk_006d6870(void) {
    return g_unk029f3aec;
}

extern i32 g_unk029f3af0;

i32 Unk_006d6880(void) {
    return g_unk029f3af0;
}

struct Unk_006d6890_s {
    u8 unk_00[0x24];
    i32 value; // 0x24
    void Set();
};

void Unk_006d6890_s::Set() {
    value = 0;
}

struct Unk_006d68a0_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_006d68a0_s::Set(u8 v) {
    value = v;
}

struct Unk_006d68b0_s {
    u8 unk_00[0x10];
    i32 current;  // 0x10
    f32 minimum;  // 0x14
    f32 maximum;  // 0x18
    i32 step;     // 0x1c
    i32 original; // 0x20
    void Init(i32 value, f32 low, f32 high, i32 count);
};

void Unk_006d68b0_s::Init(i32 value, f32 low, f32 high, i32 count) {
    maximum = high;
    minimum = low;
    current = value;
    step = count < 1 ? 1 : count;
    original = value;
}

struct Unk_006d68e0_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_006d68e0_s::Set(u8 v) {
    value = v;
}

struct Unk_006d68f0_s {
    u8 unk_00[0x18];
    i32 value; // 0x18
    void Set(i32 v);
};

void Unk_006d68f0_s::Set(i32 v) {
    value = v;
}

struct Unk_006d6900_s {
    u8 unk_00[0x14];
    u8 value; // 0x14
    void Set(u8 v);
};

void Unk_006d6900_s::Set(u8 v) {
    value = v;
}

struct Unk_006d6910_s {
    u8 unk_00[0x14];
    u8 value; // 0x14
    u8 Get();
};

u8 Unk_006d6910_s::Get() {
    return value;
}

struct Unk_006d6920_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_006d6920_s::Set(u8 v) {
    value = v;
}

struct Unk_006d6930_s {
    u8 unk_00[0xc];
    i32 value; // 0xc
    void Set(i32 v);
};

void Unk_006d6930_s::Set(i32 v) {
    value = v;
}

struct Unk_lb1x006ff080_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

struct Unk_lb1x006ff090_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

struct Unk_lb1x006ff0a0_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    void Set(i32 v);
};

struct Unk897c70Filter : NuPostFilterGen {
    Unk897c70Filter();
    virtual void initResources();
    virtual void destroyResources();
    virtual void reset();
};

struct Unk_006d6940_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_006d6940_s::Set(u8 v) {
    value = v;
}

Unk897c70Filter::Unk897c70Filter() {
}

void __fastcall Unk_006d6960(void **self) {
    *self = NuPostFilterGen_vtable;
}

void __fastcall Unk_006d6970(void **self) {
    *self = NuPostFilterGen_vtable;
}

void __fastcall Unk_006d6980(void **self) {
    *self = NuPostFilterGen_vtable;
}

void __fastcall Unk_006d6990(void **self) {
    *self = NuPostFilterGen_vtable;
}

void __fastcall Unk_006d69a0(void **self) {
    *self = NuPostFilterGen_vtable;
}

extern NuPostFilterGen *g_unk029f3a70;

void FUN_006d69b0(void) {
    if (g_unk029f3a70) {
        *(i32 *)((u8 *)g_unk029f3a70 + 0x24) = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuPostEffectReset(void) {
    NuPostEffectsRan = 0;
    NuPostLastFrameEffect = 0;
}

extern u32 NuPostEffectInitialisedFlags;
extern NuPostFilterGen *g_unk029f3a64;
extern NuPostFilterGen *g_unk029f3a68;
extern NuPostFilterGen *g_unk029f3a6c;

void NuPostFiltersResetAll(void) {
    if (g_unk029f3a68) {
        g_unk029f3a68->resetAll();
    }
    if (g_unk029f3a64) {
        g_unk029f3a64->resetAll();
    }
    if (g_unk029f3a6c) {
        g_unk029f3a6c->resetAll();
    }
    if (g_unk029f3a70) {
        g_unk029f3a70->resetAll();
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
i32 NuPostEffectIsInitialised(u32 mask) {
    return (NuPostEffectInitialisedFlags & mask) != 0;
}

extern NuPostFilterGen *g_filterParams;
struct Unk006ff7c0Filter18;
extern NuPostFilterGen *g_unk029f3a74;
extern Unk006ff7c0Filter18 *g_unk029f3a78;
extern NuPostFilterGen *g_unk029f3a7c;

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
i32 FUN_006d6bf0(i32 effect) {
    if ((NuPostEffectInitialisedFlags & effect) == 0) {
        return 0;
    }
    switch (effect) {
        case 4:
            return ((bool *)&((NuMainFilterGen *)g_filterParams)->u54)[1] != false;
        case 8:
            return ((bool *)&((NuMainFilterGen *)g_filterParams)->u54)[0] != false;
        case 0x10:
            return g_unk029f3a6c->isEnabled() ? 1 : 0;
        case 1:
        case 2:
            return 1;
        case 0x20:
            return g_unk029f3a68->isEnabled() ? 1 : 0;
        case 0x40:
            return g_unk029f3a70->isEnabled() ? 1 : 0;
        case 0x80:
            return g_unk029f3a74->isEnabled() ? 1 : 0;
        case 0x100:
            return g_unk029f3a7c->isEnabled() ? 1 : 0;
        case 0x200:
            return ((NuPostFilterGen *)g_unk029f3a78)->isEnabled() ? 1 : 0;
    }
    return 0;
}

extern NuPostFilterGen *g_filterParams;
struct Unk006ff7c0Filter18;
extern NuPostFilterGen *g_unk029f3a74;
extern Unk006ff7c0Filter18 *g_unk029f3a78;
extern NuPostFilterGen *g_unk029f3a7c;

void FUN_006d6b20(i32 effect) {
    switch (effect) {
        case 4:
            ((NuMainFilterGen *)g_filterParams)->SetFilterEnabled(1, false);
            break;
        case 8:
            ((NuMainFilterGen *)g_filterParams)->SetFilterEnabled(0, false);
            break;
        case 0x20:
            g_unk029f3a68->enabled = false;
            break;
        case 0x10:
            g_unk029f3a6c->enabled = false;
            break;
        case 0x40:
            g_unk029f3a6c->enabled = false; // the 0x10 filter again
            break;
        case 0x80:
            g_unk029f3a74->enabled = false;
            break;
        case 0x100:
            g_unk029f3a7c->enabled = false;
            break;
        case 0x200:
            ((NuPostFilterGen *)g_unk029f3a78)->enabled = false;
            break;
    }
}

extern NuPostFilterGen *g_filterParams;
struct Unk006ff7c0Filter18;
extern NuPostFilterGen *g_unk029f3a74;
extern Unk006ff7c0Filter18 *g_unk029f3a78;
extern NuPostFilterGen *g_unk029f3a7c;

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void FUN_006d6a40(i32 effect) {
    if ((NuPostEffectInitialisedFlags & effect) == 0) {
        return;
    }
    switch (effect) {
        case 4:
            ((NuMainFilterGen *)g_filterParams)->SetFilterEnabled(1, true);
            break;
        case 8:
            ((NuMainFilterGen *)g_filterParams)->SetFilterEnabled(0, true);
            break;
        case 0x20:
            g_unk029f3a68->enabled = true;
            break;
        case 0x10:
            g_unk029f3a6c->enabled = true;
            break;
        case 0x40:
            g_unk029f3a70->enabled = true;
            break;
        case 0x80:
            g_unk029f3a74->enabled = true;
            break;
        case 0x100:
            g_unk029f3a7c->enabled = true;
            break;
        case 0x200:
            ((NuPostFilterGen *)g_unk029f3a78)->enabled = true;
            break;
    }
}

static __inline void Unmark6ff290(char *base, char *b) {
    if (*b != 0) {
        *(i32 *)(base + 0x58) -= 1;
        *b = 0;
    }
}

extern NuPostFilterGen *g_filterParams;
extern NuPostFilterGen *g_unk029f3e08;
extern NuPostFilterGen *g_unk029f3e0c;
extern NuPostFilterGen *g_unk029f3e14;
extern NuPostFilterGen *g_unk029f3e20;

struct Unk006ff7c0Filter18 : NuPostFilterGen {
    u8 pad0c[0x14 - 0xc];
    u8 f14; // 0x14
};

extern NuPostFilterGen *g_unk029f3e18;
extern NuPostFilterGen *g_unk029f3e1c;

static __inline void Mark6ff1a0(char *base, char *b) {
    if (*b == 0) {
        *(i32 *)(base + 0x58) += 4;
        *b = 4;
    }
}

extern NuPostFilterGen *g_filterParams;
extern NuPostFilterGen *g_unk029f3e08;
extern NuPostFilterGen *g_unk029f3e0c;
extern NuPostFilterGen *g_v6ff600B;
extern NuPostFilterGen *g_unk029f3e14;
extern NuPostFilterGen *g_unk029f3e20;

extern NuPostFilterGen *g_unk029f3e18;
extern NuPostFilterGen *g_unk029f3e1c;

struct Blk28 {
    i32 d[7];
};

struct FilterParamsSrc {
    char pad0[4];
    f32 a, b, c;
    u32 d, e;
};

struct FilterParamsDst {
    char pad0[0x80];
    f32 a, b, c;
    f32 pad1;
    u32 d, e;
};

extern FilterParamsDst *g_filterParams_29f3a64;

extern NuPostFilterGen *g_unk029f3a74;
extern Unk006ff7c0Filter18 *g_unk029f3a78;

void FilterParamsSet(FilterParamsSrc *s) {
    FilterParamsDst *p = g_filterParams_29f3a64;
    if (p != 0) {
        p->a = s->a;
        p->b = s->b;
        p->c = s->c;
        p->e = s->e;
        p->d = s->d;
    }
}

extern NuPostFilterGen *g_unk029f3a68;

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void Unk_006d6d40(Blk28 *src) {
    if (g_unk029f3a68 != 0) {
        *(Blk28 *)((char *)g_unk029f3a68 + 0x30) = *src;
    }
}

extern NuPostFilterGen *g_unk029f3a68;

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
i32 Unk_006d6d60(void) {
    if (g_unk029f3a68 != 0) {
        return *(i32 *)((char *)g_unk029f3a68 + 0x48);
    }
    return 0;
}

extern NuPostFilterGen *g_unk029f3a68;

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
i32 Unk_006d6d70(void) {
    if (g_unk029f3a68 != 0) {
        return *(i32 *)((char *)g_unk029f3a68 + 0x44);
    }
    return 0;
}

void FUN_006d6d80(Unk006fe5bloom *parameters) {
    if (g_filterParams != 0) {
        ((NuMainFilterGen *)g_filterParams)->SetBloomParameters(parameters);
    }
}

struct Unk_006ff540Arg {
    char pad0[0x1c];
    f32 v;
    f32 v20;
};

struct Unk_006d6dc0Main {
    char pad0[0x98];
    NUMTX previous; // 0x98
    NUMTX current;  // 0xd8
    f32 scale;      // 0x118
    f32 maximum;    // 0x11c
    f32 falloff;    // 0x120
};

struct Unk_006d6dc0Motion {
    char pad0[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
};

// from saga-pc nu2api/nu3d_includes.cpp
void Unk_006d6dc0(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    Unk_006d6dc0Main *main = (Unk_006d6dc0Main *)g_unk029f3a64;
    if (main == 0) {
        return;
    }
    main->previous = *previous;
    main->current = *current;
    main->scale = scale;
    main->maximum = maximum;
    main->falloff = falloff;
    Unk_006d6dc0Motion *motion = (Unk_006d6dc0Motion *)g_unk029f3a6c;
    motion->previous = *previous;
    motion->current = *current;
    motion->scale = scale;
    motion->maximum = maximum;
    motion->falloff = falloff;
}

struct View6ff600A {
    char pad0[0x124];
    i32 f124;
    f32 f128;
    f32 f12c;
    i32 f130;
};

struct View6ff600B {
    char pad0[0x10];
    i32 f10;
    f32 f14;
    f32 f18;
    i32 f1c;
    i32 f20;
};

extern View6ff600A *g_v6ff600A;
extern View6ff600B *motionAccumFilter;

void FUN_006d6e50(i32 a, f32 b, f32 c, i32 d) {
    View6ff600A *p = g_v6ff600A;
    if (p != 0) {
        p->f124 = a;
        p->f128 = b;
        p->f12c = c;
        p->f130 = d;
        if (motionAccumFilter != 0) {
            View6ff600B *q = motionAccumFilter;
            i32 *r = (i32 *)motionAccumFilter + 0x10 / 4;
            q->f18 = c;
            q->f14 = b;
            q->f10 = a;
            if (d < 1) {
                d = 1;
            }
            q->f1c = d;
            q->f20 = *r;
        }
    }
}

void Unk_006d6eb0(i32 v) {
    if (g_unk029f3a74 != 0) {
        *(i32 *)((char *)g_unk029f3a74 + 0x18) = v;
    }
}
struct nueffecttex_s;

extern i32 g_unk00972db0;
extern i32 g_unk00972dac;
extern nueffecttex_s *g_unk029f3ab8;

extern "C" void PCDisplayHandlerSetZModeHook(i32 mode);

extern Unk006d5db0Shaders *g_unk029f3a94;

struct Unk6d71f0Obj {
    void m8570(i32 a, i32 b);
    void m8ca0(i32 a, i32 b);
    void m8ce0(i32 a, i32 b);
    void m8810(i32 a, i32 b);
};

void FUN_006beec0(u32 width, u32 height);

struct Unk6d6ed0Params {
    f32 f0, f4, f8, fc, f10, f14, f18, f1c;
    i32 f20;
};

struct Unk6d6ed0Obj {
    char pad0[0xc];
    void *ptr;
    char pad1[0x14 - 0x10];
    u8 flag;
};

struct Unk6ff680Dst {
    f32 f0, f4, f8, fc, f10, f14, f18, f1c;
    i32 f20;
};

extern Unk6ff680Dst g_unk02a10600;

void FUN_006d6ed0(Unk6d6ed0Params *p) {
    u8 ok = 0;
    if (p->f20 != 0) {
        if (p->f0 == 1.0f && p->f4 == 1.0f && p->f8 == 1.0f && p->fc == 1.0f && p->f10 == 0.5f && p->f14 == 0.5f && p->f18 == 0.5f) {
            ok = 1;
        }
    }
    Unk6d6ed0Obj *o = (Unk6d6ed0Obj *)g_unk029f3a78;
    if (o != 0) {
        o->flag = ok;
        if (!ok) {
            g_unk02a10600.f0 = p->f0 - 1.0;
            g_unk02a10600.f4 = p->f4;
            g_unk02a10600.f8 = p->f8;
            f32 v = 0.25f > p->fc ? 0.25f : p->fc;
            v = (f32)log((f64)v);
            g_unk02a10600.fc = v * 0.3606737554073334 + 0.50390625;
            g_unk02a10600.f10 = p->f10;
            g_unk02a10600.f14 = p->f14;
            g_unk02a10600.f18 = p->f18;
            g_unk02a10600.f1c = p->f1c;
            g_unk02a10600.f20 = p->f20;
            ((Unk6d6ed0Obj *)g_unk029f3a78)->ptr = &g_unk02a10600;
        }
    }
}

i32 Unk_006d6ff0(void) {
    return 0;
}

i32 Unk_006d7000(void) {
    return 0;
}

extern NuPostFilterGen *g_unk029f3a74;
extern NuPostFilterGen *g_unk029f3e1c;
extern NuPostFilterGen *g_unk029f3a68;
extern NuPostFilterGen *g_filterParams;
extern NuPostFilterGen *g_unk029f3a6c;
extern NuPostFilterGen *g_v029f3a70B;
extern NuPostFilterGen *g_unk029f3a7c;
extern void *g_nutex_029ddcc8;
extern void *g_nutex_029ddccc;
void FUN_006cb410(i32 mode);

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void FUN_006d7010(i32 final_pass) {
    NuPostFilterGen *active[10];
    i32 n = 0;
    i32 i;
    active[0] = 0;
    if (g_unk029f3a74 && g_unk029f3a74->isEnabled()) {
        active[0] = g_unk029f3a74;
        n = 1;
    }
    if (g_unk029f3a68 && g_unk029f3a68->isEnabled()) {
        active[n] = g_unk029f3a68;
        n++;
    }
    if ((Unk006ff7c0Filter18 *)g_unk029f3a78 && ((Unk006ff7c0Filter18 *)g_unk029f3a78)->isEnabled() &&
        ((Unk006ff7c0Filter18 *)g_unk029f3a78)->f14 == 0) {
        active[n] = (NuPostFilterGen *)(Unk006ff7c0Filter18 *)g_unk029f3a78;
        n++;
    }
    if ((NuPostFilterGen *)g_filterParams && ((NuPostFilterGen *)g_filterParams)->isEnabled()) {
        active[n] = (NuPostFilterGen *)g_filterParams;
        n++;
    }
    if (g_unk029f3a6c && g_unk029f3a6c->isEnabled()) {
        active[n] = g_unk029f3a6c;
        n++;
    }
    if ((NuPostFilterGen *)g_v029f3a70B && ((NuPostFilterGen *)g_v029f3a70B)->isEnabled()) {
        active[n] = (NuPostFilterGen *)g_v029f3a70B;
        n++;
    }
    if (g_unk029f3a7c && g_unk029f3a7c->isEnabled()) {
        active[n] = g_unk029f3a7c;
        n++;
    }
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    for (i = 0; i != 8; i++) {
        PCGraphicsBindEffectTexture(0, i);
    }
    for (i = 0; i < n; i++) {
        if (final_pass == 0 || i != n - 1) {
            FUN_006cb410(2);
        } else {
            FUN_006cb410(3);
        }
        active[i]->render();
        active[i]->reset();
    }
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    NuPostEffectsRan++;
}

void FUN_006d71f0() {
    i32 a = PS2_REZ_W;
    i32 b = PS2_REZ_H;
    if (g_unk029f3a64) {
        ((Unk6d71f0Obj *)g_unk029f3a64)->m8570(a, b);
    }
    if (g_unk029f3a74) {
        ((Unk6d71f0Obj *)g_unk029f3a74)->m8ca0(a, b);
    }
    if (g_unk029f3a78) {
        ((Unk6d71f0Obj *)g_unk029f3a78)->m8ce0(a, b);
    }
    if (g_unk029f3a68) {
        ((Unk6d71f0Obj *)g_unk029f3a68)->m8810(a, b);
    }
    FUN_006beec0(a, b);
}

struct Unk_006d7270_s {
    Unk_006d53e0_s entries[256];
    Unk_006d7270_s();
    ~Unk_006d7270_s();
};

Unk_006d7270_s::Unk_006d7270_s() {
}

Unk_006d7270_s::~Unk_006d7270_s() {
}

void FUN_006d7290(UnkGraphicsRenderTexture *texture, f32 x, f32 y) {
    f32 v[4];
    PCDeviceSetRenderState(0xa8, 0);
    Nu3dSetShaders(g_unk029f3a94);
    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    v[3] = 0.0f;
    PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if (PCDeviceSamplerInvalidation[5][0] != sampler_tuple[0] || PCDeviceSamplerInvalidation[5][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture(texture, 5);
    PCDisplayHandlerSetZModeHook(2);
    FUN_006befb0();
    PCDeviceSetRenderState(0xa8, -1);
}

void Unk_006d7340(u32 unused0, u32 unused1) {
    i32 w = g_unk00972dac;
    i32 h = g_unk00972db0;
    g_unk029f3ab8 = NuEffectTexCreate2D(w, h, 1, 0x11, 2);
}

void Unk_006d7370(void) {
}
struct UnkRenderTexFilter;

i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture);

i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture);

void Unk_006bcb00(void *p);

i32 Unk_006bca00(void *p);

i32 Unk_006bca10(void *p);

void FUN_006d7380() {
    if (g_unk029f3ab8 != 0) {
        PCGraphicsDestroyRenderTexture(g_unk029f3ab8);
        g_unk029f3ab8 = 0;
    }
}

void Unk_006d73a0(void) {
}

void FUN_006d73b0(UnkGraphicsRenderTexture *texture, void *src) {
    Unk_006bcb00(src);
    i32 w = Unk_006bca00(src);
    i32 h = Unk_006bca10(src);
    i32 tw = PCGraphicsEffectTextureWidth(texture);
    i32 th = PCGraphicsEffectTextureHeight(texture);
    i32 filter;
    if (tw == w && th == h) {
        filter = 1;
    } else {
        filter = 2;
    }
    Nu3dSetShaders(g_unk029f3a88);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, filter, filter, 0);
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if (PCDeviceSamplerInvalidation[0][0] != sampler_tuple[0] || PCDeviceSamplerInvalidation[0][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture(texture, 0);
    FUN_006befb0();
    PCGraphicsBindEffectTexture(0, 0);
}

void Unk_006bca30(void *p, i32 a, i32 *b);

void FUN_006d7470(UnkGraphicsRenderTexture *texture, void *src) {
    i32 d[2];
    f32 v[4];
    d[0] = 4;
    Unk_006bca30(src, 1, d);
    Unk_006bcb00(src);
    i32 w = Unk_006bca00(src);
    d[1] = Unk_006bca10(src);
    i32 tw = PCGraphicsEffectTextureWidth(texture);
    i32 th = PCGraphicsEffectTextureHeight(texture);
    i32 filter;
    if (tw == w && th == d[1]) {
        filter = 1;
    } else {
        filter = 2;
    }
    Nu3dSetShaders(g_unk029f3a94);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, filter, filter, 0);
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if (PCDeviceSamplerInvalidation[5][0] != sampler_tuple[0] || PCDeviceSamplerInvalidation[5][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture(texture, 5);
    v[0] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
    FUN_006befb0();
    Unk_006bca30(src, 0, 0);
    PCGraphicsBindEffectTexture(0, 5);
}

extern "C" void PCGraphicsEffectTextureDimensions(void *info, void *tex, i32 *a, i32 *b);

extern u32 g_unk00b09748[2];
extern u32 g_unk00b09750[2];

void Unk_006bcaa0(void);
extern Unk006d5db0Shaders *g_unk029f3a8c;
extern Unk006d5db0Shaders *g_unk029f3a90;
extern u32 g_unk00b09770[2];

void FUN_006d7570(UnkGraphicsRenderTexture *tex0, UnkGraphicsRenderTexture *tex1, void *src) {
    f32 v[4];
    Unk_006bcb00(src);
    Nu3dSetShaders(g_unk029f3a8c);
    i32 tw = PCGraphicsEffectTextureWidth(tex0);
    i32 th = PCGraphicsEffectTextureHeight(tex0);
    i32 filter;
    if (Unk_006bca00(src) == tw && Unk_006bca10(src) == th) {
        filter = 1;
    } else {
        filter = 2;
    }
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, filter, filter, 0);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex1, filter, filter, 0);
    if (tex0 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex0);
        if (g_unk00b09748[0] != t[0] || g_unk00b09748[1] != t[1]) {
            PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
        }
    }
    PCGraphicsBindEffectTexture(tex0, 0);
    if (tex1 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex1);
        if (g_unk00b09770[0] != t[0] || g_unk00b09770[1] != t[1]) {
            PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex1));
        }
    }
    PCGraphicsBindEffectTexture(tex1, 5);
    v[0] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    FUN_006befb0();
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 5);
}

extern u32 g_unk00b09758[2];

void FUN_006d7710(UnkGraphicsRenderTexture *tex0, UnkGraphicsRenderTexture *tex1, UnkGraphicsRenderTexture *tex2, void *src) {
    f32 v[4];
    Unk_006bcb00(src);
    Nu3dSetShaders(g_unk029f3a90);
    i32 tw = PCGraphicsEffectTextureWidth(tex0);
    i32 th = PCGraphicsEffectTextureHeight(tex0);
    i32 filter;
    if (Unk_006bca00(src) == tw && Unk_006bca10(src) == th) {
        filter = 1;
    } else {
        filter = 2;
    }
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, filter, filter, 0);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex1, filter, filter, 0);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex2, filter, filter, 0);
    if (tex0 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex0);
        if (g_unk00b09748[0] != t[0] || g_unk00b09748[1] != t[1]) {
            PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
        }
    }
    PCGraphicsBindEffectTexture(tex0, 0);
    if (tex1 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex1);
        if (g_unk00b09758[0] != t[0] || g_unk00b09758[1] != t[1]) {
            PCGraphicsSetSamplerTuple(2, PCGraphicsEffectTextureSampler(tex1));
        }
    }
    PCGraphicsBindEffectTexture(tex1, 2);
    if (tex2 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex2);
        if (g_unk00b09770[0] != t[0] || g_unk00b09770[1] != t[1]) {
            PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex2));
        }
    }
    PCGraphicsBindEffectTexture(tex2, 5);
    v[0] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    FUN_006befb0();
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 2);
    PCGraphicsBindEffectTexture(0, 5);
}

void FUN_006d7900(void *info, void *src, UnkGraphicsRenderTexture *tex0, i32 nib, nushaderprogram_s *shaders_,
                  UnkGraphicsRenderTexture *tex1) {
    Unk006d5db0Shaders *shaders = (Unk006d5db0Shaders *)shaders_;
    i32 w;
    i32 h;
    PCGraphicsEffectTextureDimensions(info, src, &w, &h);
    FUN_006cb4b0(info, 0, src);
    Nu3dSetShaders(shaders);
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, 2, 2, 1);
    PCGraphicsEffectTextureSetLowNibbles(tex0, nib, nib);
    if (tex0 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex0);
        if (g_unk00b09748[0] != t[0] || g_unk00b09748[1] != t[1]) {
            PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
        }
    }
    PCGraphicsBindEffectTexture(tex0, 0);
    if (tex1 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex1);
        if (g_unk00b09750[0] != t[0] || g_unk00b09750[1] != t[1]) {
            PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
        }
        PCGraphicsBindEffectTexture(tex1, 1);
    }
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006befb0();
    Unk_006bcaa0(0, 1);
    PCGraphicsBindEffectTexture(0, 0);
    if (tex1 != 0) {
        PCGraphicsBindEffectTexture(0, 1);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
struct UnkPostBlurTex { // the effect texture array element
    u8 pad[0x30];
};

struct UnkPostBlurVec4 {
    f32 x, y, z, w;
};

extern Unk006d5db0Shaders *g_unk029f3a9c; // saga: PostCombineProgram

// from saga-pc nu2api/nu3d_includes.cpp (PostFilterCombineTextures)
void FUN_006d7a30(UnkGraphicsRenderTexture *tex0, UnkGraphicsRenderTexture *tex1, void *framebuffer) {
    Unk_006bcb00(framebuffer);
    Nu3dSetShaders(g_unk029f3a9c);
    if (tex0 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex0);
        if (g_unk00b09748[0] != t[0] || g_unk00b09748[1] != t[1]) {
            PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
        }
    }
    PCGraphicsBindEffectTexture(tex0, 0);
    if (tex1 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex1);
        if (g_unk00b09750[0] != t[0] || g_unk00b09750[1] != t[1]) {
            PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
        }
    }
    PCGraphicsBindEffectTexture(tex1, 1);
    FUN_006befb0();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
}

struct GRAPHICS_RENDER_TEXTURE;
extern nueffecttex_s *g_unk029f3e5c;
struct Unk006f4a80Tex;
void FUN_006f4a80(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level);
void NuTexSetViewport(int x, int y, int w, int h);
void FUN_006e84a0();
extern Unk006fe540Shaders *g_unk029f3e4c;
void Unk_006e5f60(i32, u8);

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void Unk006d7af0(nueffecttex_s *source, i32 source_lod, nueffecttex_s *textures, i32 first_lod, i32 iterations, i32 levels, bool mip_chain,
                 f32 radius, nushaderprogram_s *program) {
    f32 offset = 0.0f;
    f32 rounded_radius = (f32)ceil((f64)radius);
    i32 guard = (i32)rounded_radius * 3;
    i32 work_width = PCGraphicsEffectTextureWidth((UnkGraphicsRenderTexture *)g_unk029f3e5c);
    i32 work_height = PCGraphicsEffectTextureHeight((UnkGraphicsRenderTexture *)g_unk029f3e5c);
    for (i32 stage = 0; stage != 8; ++stage) {
        PCGraphicsBindEffectTexture(0, stage);
    }
    Nu3dSetShaders((Unk006d5db0Shaders *)program);
    for (i32 lod = 0; lod < levels; ++lod) {
        UnkPostBlurTex *input = lod == 0    ? (UnkPostBlurTex *)source
                                : mip_chain ? (UnkPostBlurTex *)textures
                                            : (UnkPostBlurTex *)textures + first_lod + lod - 1;
        i32 input_lod = lod == 0 ? source_lod : mip_chain ? first_lod + lod - 1 : 0;
        UnkPostBlurTex *output = mip_chain ? (UnkPostBlurTex *)textures : (UnkPostBlurTex *)textures + first_lod + lod;
        i32 output_lod = mip_chain ? first_lod + lod : 0;
        for (i32 pass = 0; pass < iterations; ++pass) {
            i32 width;
            i32 height;
            i32 output_width;
            i32 output_height;
            PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width, &height);
            PCGraphicsEffectTextureDimensions(output, (void *)output_lod, &output_width, &output_height);
            f32 dx = radius / (f32)width;
            f32 dy = radius / (f32)height;
            __declspec(align(16)) UnkPostBlurVec4 horizontal[7];
            UnkPostBlurVec4 vertical[7];
            NuVec4Set((f32 *)&horizontal[0], dx * offset, 0, .34f, 0);
            NuVec4Set((f32 *)&vertical[0], 0, dy * offset, .34f, 0);
            NuVec4Set((f32 *)&horizontal[1], dx, 0, .18f, 0);
            NuVec4Set((f32 *)&vertical[1], 0, dy, .18f, 0);
            NuVec4Set((f32 *)&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
            NuVec4Set((f32 *)&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
            NuVec4Set((f32 *)&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
            NuVec4Set((f32 *)&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
            NuVec4Set((f32 *)&horizontal[4], (f32) - (dx * (offset + 1.0)), 0, .18f, 0);
            NuVec4Set((f32 *)&vertical[4], 0, (f32) - (dy * (offset + 1.0)), .18f, 0);
            NuVec4Set((f32 *)&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
            NuVec4Set((f32 *)&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
            NuVec4Set((f32 *)&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
            NuVec4Set((f32 *)&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
            f32 bias[4] = {1, 1, g_unk009a7654 / (f32)width, g_unk009a7654 / (f32)height};
            f32 output_bias[4] = {(f32)output_width / (f32)work_width, (f32)output_height / (f32)work_height,
                                  g_unk009a7650 / (f32)work_width, g_unk009a7650 / (f32)work_height};
            FUN_006f4a80((struct Unk006f4a80Tex *)g_unk029f3e5c, 0, (u32)0);
            NuTexSetViewport(0, 0, output_width, output_height);
            PCDeviceSetVertexShaderConstantsF(0xa0, &horizontal[0].x, 7);
            PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
            PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)input, 2, 2);
            if (width <= output_width && height <= output_height) {
                PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 1, 1, 1);
            } else {
                PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 2, 2, 1);
            }
            PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)input, input_lod, input_lod);
            Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
            FUN_006e84a0();
            Nu3dSetShaders((Unk006d5db0Shaders *)g_unk029f3e4c);
            Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
            if (output_height < work_height) {
                f32 edge[4] = {1, 0, 0, 1};
                PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
                NuTexSetViewport(0, output_height, output_width, guard);
                FUN_006e84a0();
            }
            if (output_width < work_width) {
                f32 edge[4] = {0, 1, 1, 0};
                NuTexSetViewport(output_width, 0, guard, output_height);
                PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
                FUN_006e84a0();
            }
            Unk_006e5f60(0, 1);
            FUN_006f4a80((struct Unk006f4a80Tex *)output, 0, (u32)output_lod);
            NuTexSetViewport(0, 0, output_width, output_height);
            Nu3dSetShaders((Unk006d5db0Shaders *)program);
            PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
            PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
            PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)output, 2, 2);
            PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)output, 1, 1, 1);
            PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)output, output_lod, output_lod);
            PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)g_unk029f3e5c, 2, 2);
            PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)g_unk029f3e5c, 1, 1, 0);
            Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029f3e5c, 0);
            FUN_006e84a0();
            Unk_006e5f60(0, 1);
            input = output;
            input_lod = output_lod;
        }
    }
    PCGraphicsBindEffectTexture(0, 0);
}

extern f32 g_unk02a10628;
extern f32 g_unk02a10624;
struct Unk006f4a80Tex;
void FUN_006cb4b0(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level);
void NuTexSetViewport(int x, int y, int w, int h);
void FUN_006befb0();
void Unk_006bcaa0(i32, u8);

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
extern "C" void PostBlur7x7Direct(UnkPostBlurTex *source, i32 source_lod, UnkPostBlurTex *textures, i32 first_lod, i32 iterations,
                                  i32 levels, bool mip_chain, f32 radius, Unk006fe540Shaders *program) {
    f32 offset = 0.0f;
    f64 step = 1.0;
    Nu3dSetShaders((Unk006d5db0Shaders *)program);
    for (i32 lod = 0; lod < levels; ++lod) {
        UnkPostBlurTex *input;
        i32 input_lod;
        if (lod == 0) {
            input = source;
            input_lod = source_lod;
        } else {
            input = mip_chain ? textures : textures + first_lod + lod - 1;
            input_lod = mip_chain ? first_lod + lod - 1 : 0;
        }
        UnkPostBlurTex *output = mip_chain ? textures : textures + first_lod + lod;
        i32 output_lod = mip_chain ? first_lod + lod : 0;
        for (i32 pass = 0; pass < iterations; ++pass) {
            i32 width;
            i32 height;
            i32 output_width;
            i32 output_height;
            PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width, &height);
            PCGraphicsEffectTextureDimensions(output, (void *)output_lod, &output_width, &output_height);
            f32 dx = radius / (f32)width;
            f32 dy = radius / (f32)height;
            __declspec(align(16)) UnkPostBlurVec4 horizontal[7];
            UnkPostBlurVec4 vertical[7];
            NuVec4Set((f32 *)&horizontal[0], dx * offset, 0, .34f, 0);
            NuVec4Set((f32 *)&vertical[0], 0, dy * offset, .34f, 0);
            NuVec4Set((f32 *)&horizontal[1], (f32)(dx * step), 0, .18f, 0);
            NuVec4Set((f32 *)&vertical[1], 0, dy, .18f, 0);
            NuVec4Set((f32 *)&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
            NuVec4Set((f32 *)&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
            NuVec4Set((f32 *)&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
            NuVec4Set((f32 *)&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
            NuVec4Set((f32 *)&horizontal[4], (f32) - (dx * (offset + step)), 0, .18f, 0);
            NuVec4Set((f32 *)&vertical[4], 0, (f32) - (dy * (offset + step)), .18f, 0);
            NuVec4Set((f32 *)&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
            NuVec4Set((f32 *)&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
            NuVec4Set((f32 *)&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
            NuVec4Set((f32 *)&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
            f32 bias[4] = {1, 1, g_unk02a10628 / (f32)width, g_unk02a10628 / (f32)height};
            f32 output_bias[4] = {1, 1, g_unk02a10624 / output_width, g_unk02a10624 / output_height};
            FUN_006cb4b0((struct Unk006f4a80Tex *)output, 0, (u32)output_lod);
            NuTexSetViewport(0, 0, output_width, output_height);
            PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)input, 2, 2);
            if (width <= output_width && height <= output_height) {
                PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 1, 1, 1);
            } else {
                PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 2, 2, 1);
            }
            PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)input, input_lod, input_lod);
            Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
            PCDeviceSetVertexShaderConstantsF(0xa0, &horizontal[0].x, 7);
            PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
            FUN_006befb0();
            Unk_006bcaa0(0, 1);
            FUN_006cb4b0((struct Unk006f4a80Tex *)output, 0, (u32)output_lod);
            NuTexSetViewport(0, 0, output_width, output_height);
            PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)output, 2, 2);
            PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)output, 1, 1, 1);
            PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)output, output_lod, output_lod);
            Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)output, 0);
            PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
            PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
            FUN_006befb0();
            Unk_006bcaa0(0, 1);
            input = output;
            input_lod = output_lod;
        }
    }
    PCGraphicsBindEffectTexture(0, 0);
}

extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
    f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
    f32 numerator = (f32)exp((f64)exponent);
    f32 variance = 6.2831855f * sigma * sigma;
    f32 denominator = (f32)sqrt((f64)variance);
    return numerator / denominator;
}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 Nu3dIncludesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// from saga-pc nu2api/nu3d_includes.cpp (PostGaussianKernel)
// The 13 diamond taps (|x| + |y| <= 2) of a unit-sigma Gaussian, z weights
// normalised to scale.
extern "C" void PostGaussianKernel(i32 width, i32 height, NUVEC4 *taps, f32 scale) {
    f32 texel_width = 1.0f / (f32)width;
    f32 texel_height = 1.0f / (f32)height;
    f32 total = 0.0f;
    i32 count = 0;
    i32 i;
    i32 j;
    __declspec(align(16)) NUVEC4 white = {1.0f, 1.0f, 1.0f, 1.0f};

    for (i = -2; i <= 2; i++) {
        for (j = -2; j <= 2; j++) {
            if (Nu3dIncludesFabs((f32)i) + Nu3dIncludesFabs((f32)j) > 2.0) {
                continue;
            }
            taps[count].x = (f32)i * texel_width;
            taps[count].y = (f32)j * texel_height;
            taps[count].z = white.x * PostGaussianWeight((f32)i, (f32)j, 1.0f);
            taps[count].w = 0.0f;
            total += taps[count].z;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        f32 normalised = taps[i].z / total;
        taps[i].z = normalised * scale;
    }
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void Unk_006d8aa0(void) {
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void Unk_006d8ab0(void) {
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void Unk_006d8ac0(void) {
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void NuPostFilterGen::initResources() {
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void NuPostFilterGen::destroyResources() {
}

// Vtable 0x897c70, bodies in numainfilter_gen_unk.cpp.
struct NuCopyFilter : NuPostFilterGen {
    virtual void initResources();
    virtual void destroyResources();
    virtual void reset();
    virtual void Unk24(i32 a);

    i32 program; // 0x08
};

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void NuCopyFilter::initResources() {
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void NuCopyFilter::destroyResources() {
}

// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp
void NuCopyFilter::reset() {
}

struct Unk714ef0Cam;

struct Unk714ef0Cam {
    u8 pad0[0x40 - 0x0];
    u32 flags; // 0x40
    u8 pad44[0x268 - 0x44];
    u8 lightBits; // 0x268
};

extern i32 g_unk029ddd10;
i32 Unk_006d6d60(void);
struct Unk714ef0Light;

struct Unk714ef0Col {
    u32 r; // 0x00
    u32 g; // 0x04
    u32 b; // 0x08
    f32 a; // 0x0c
};

struct Unk714ef0Light {
    i32 type;  // 0x00
    u8 active; // 0x04
    u8 pad5[0x20 - 0x5];
    Unk714ef0Col col; // 0x20
    u8 pad30[0x40 - 0x30];
    f32 nearDist; // 0x40
    f32 farDist;  // 0x44
    u8 pad48[0x9c - 0x48];
    f32 pos[3]; // 0x9c
    f32 spot;   // 0xa8
    u8 padac[0xe4 - 0xac];
    numtx_s mtx; // 0xe4
};

i32 Unk_006d6d70(void);

struct Unk714ef0Vec {
    f32 x; // 0x00
    f32 y; // 0x04
    f32 z; // 0x08
    f32 w; // 0x0c
};

struct Unk714ef0Spot {
    Unk714ef0Vec pos; // 0x00
    Unk714ef0Col col; // 0x10
    f32 extra[4];     // 0x20
    numtx_s mtx;      // 0x30
};

struct Unk714ef0Buf {
    Unk714ef0Vec pointPos[4]; // 0x00
    Unk714ef0Col pointCol[4]; // 0x40
    f32 pointExtra[4];        // 0x80
    Unk714ef0Spot spot;       // 0x90
};

extern Unk714ef0Buf g_unk02a106b0;
void NuShaderManagerSetfv(i32 id, void *data);

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
void FUN_006ec8b0(i32 a, f32 *v) {
    Unk714ef0Cam *cam = (Unk714ef0Cam *)a;
    if (cam != NULL && g_unk029ddd10 == 1 && (cam->flags & 0xf) != 0) {
        u32 mode = (cam->flags >> 14) & 3;
        if (mode != 0 && mode != 2) {
            i32 count = Unk_006d6d60();
            Unk714ef0Light **lights = (Unk714ef0Light **)Unk_006d6d70();
            i32 i;
            i32 nPoint = 0;
            i32 nSpot = 0;
            i32 maxPoint = (cam->lightBits >> 4) & 7;
            u8 spotBit = cam->lightBits & 0x80;
            i32 maxSpot = 0 < spotBit;
            memset(&g_unk02a106b0, 0, sizeof(g_unk02a106b0));
            for (i = 0; i != count; i++) {
                Unk714ef0Light *l = lights[i];
                if (l != 0 && l->active != 0) {
                    if (l->type == 1) {
                        if (nPoint < maxPoint) {
                            g_unk02a106b0.pointPos[nPoint].x = l->pos[0];
                            g_unk02a106b0.pointPos[nPoint].y = l->pos[1];
                            g_unk02a106b0.pointPos[nPoint].z = l->pos[2];
                            g_unk02a106b0.pointPos[nPoint].w = l->nearDist;
                            g_unk02a106b0.pointCol[nPoint] = l->col;
                            g_unk02a106b0.pointCol[nPoint].a = 1.0f / (l->farDist - l->nearDist);
                            g_unk02a106b0.pointExtra[nPoint] = l->spot;
                            nPoint++;
                        }
                    } else if (l->type == 2 && nSpot < maxSpot) {
                        g_unk02a106b0.spot.pos.x = l->pos[0];
                        g_unk02a106b0.spot.pos.y = l->pos[1];
                        g_unk02a106b0.spot.pos.z = l->pos[2];
                        g_unk02a106b0.spot.pos.w = l->nearDist;
                        g_unk02a106b0.spot.col = l->col;
                        g_unk02a106b0.spot.col.a = 1.0f / (l->farDist - l->nearDist);
                        g_unk02a106b0.spot.extra[0] = l->spot;
                        g_unk02a106b0.spot.mtx = l->mtx;
                        nSpot++;
                    }
                }
            }
            if (nPoint != 0) {
                NuShaderManagerSetfv(0x66, &g_unk02a106b0);
            }
            if (nSpot != 0) {
                NuShaderManagerSetfv(0x6a, &g_unk02a106b0.spot);
            }
        }
    }
}
