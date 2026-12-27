// nu2api/numath/nuvec_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include <math.h>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numath_types.h"
#include "lb1/nu2api/numath/nuplane.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOINDY 0x0065b570
f32 FUN_0065b570(f32 a, f32 b, f32 c) {
    if (a > 0.0f) {
        a = b;
    } else {
        a = c;
    }
    return a;
}

// FUNCTION: LEGOINDY 0x0065b5a0
static f32 NuFdiv(f32 a, f32 b);

static f32 NuFabs(f32 f);

// FUNCTION: LEGOINDY 0x0065b5e0
static f32 NuFsign(f32 f);

// FUNCTION: LEGOINDY 0x0065b610
static i16 NuASin(f32 sin);

// FUNCTION: LEGOINDY 0x0065b810
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOINDY 0x0065b750
u16 FUN_0065b750(f32 sin) {
    return (u16)(0x4000 - NuASin(sin));
}

// FUNCTION: LEGOINDY 0x0065b820
f32 FUN_0065b820(f32 x) {
    f32 s = x + 1.5707963705062866;
    x = NuFabs(s);
    f32 u = x - 3.1415927410125732;
    if (u > 0.0f) {
        x = 6.2831854820251465 - x;
    }
    f32 na = -x;
    if (na > 0.0f) {
        x = na;
    }
    f32 y = x - 1.5707963705062866;
    f64 y2 = y * y;
    f64 y3 = y * y2;
    f64 y5 = y3 * y2;
    f64 y7 = y5 * y2;
    f64 term3 = y3 * -0.16666656732559204;
    f64 term5 = y5 * 0.008333025500178337;
    f64 term7 = -0.00019807413627859205 * y7;
    f64 term9 = y7 * y2 * 2.601886990305502e-6;
    return y + term3 + term5 + term7 + term9;
}

// FUNCTION: LEGOINDY 0x0065b8f0
f32 FUN_0065b8f0(f32 x) {
    f32 s = (f32)(x + (f64)1.5707964f);
    return FUN_0065b820(s);
}

// FUNCTION: LEGOINDY 0x0065b910
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Not paired with a LIJ1 address: the functions here need it.
static f32 NumathIncludesFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}
// GLOBAL: LEGOINDY 0x0093b7d0
extern struct numtx_s vumtx_identity;

struct NuVec4Sse {
    __m128 v;
};

// FUNCTION: LEGOINDY 0x0065b930
static void NuVec4SseCopy(NuVec4Sse *out, NuVec4Sse *src) {
    out->v = src->v;
}

// Keeps NuVec4SseCopy alive until its callers are in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_0065b930(NuVec4Sse *out, NuVec4Sse *src) {
    NuVec4SseCopy(out, src);
}

// FUNCTION: LEGOINDY 0x0065b940
static void NuVec4SseNegate(NuVec4Sse *out, NuVec4Sse *src) {
    out->v = _mm_sub_ps(_mm_setzero_ps(), src->v);
}

// FUNCTION: LEGOINDY 0x0065b960
static f32 NuVec4SseDot(NuVec4Sse *o, NuVec4Sse *self) {
    __m128 m = _mm_mul_ps(o->v, self->v);
    __m128 s = _mm_add_ps(_mm_shuffle_ps(m, m, 0x4e), m);
    s = _mm_add_ss(_mm_shuffle_ps(s, s, 0xb1), s);
    return s.m128_f32[0];
}

// FUNCTION: LEGOINDY 0x0065b9a0
static NUQUAT Unk_0065b9a0(const __m128 *left, const __m128 *right, f32 left_scale, f32 right_scale) {
    __declspec(align(16)) NUQUAT result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_mul_ps(_mm_load1_ps(&left_scale), *left), _mm_mul_ps(_mm_load1_ps(&right_scale), *right)));
    return result;
}

// FUNCTION: LEGOINDY 0x0065b9e0
static NuVec4Sse NuVec4SseLerp(const __m128 *left, const __m128 *right, f32 factor) {
    NuVec4Sse result;
    result.v = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(*right, *left), _mm_set1_ps(factor)), *left);
    return result;
}

// Keeps NuVec4SseLerp alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_0065b9e0(NuVec4Sse *out, const __m128 *a, const __m128 *b, f32 t) {
    *out = NuVec4SseLerp(a, b, t);
}

// FUNCTION: LEGOINDY 0x0065ba10
static void NuVec4SseNormalise(NuVec4Sse *out, NuVec4Sse *src) {
    __m128 a = src->v;
    __m128 sq = _mm_mul_ps(a, a);
    __m128 s = _mm_add_ps(sq, _mm_shuffle_ps(sq, sq, 0x4e));
    s = _mm_add_ps(s, _mm_shuffle_ps(s, s, 0xb1));
    __m128 r = _mm_div_ss(*(__m128 *)&vumtx_identity, _mm_sqrt_ss(s));
    out->v = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), a);
}

// from saga-pc nu2api/numath_includes.cpp
// Not paired with a LIJ1 address: the functions here need it.
void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right) {
    f32 y;
    f32 z;

    y = (left->z * right->x) - (left->x * right->z);
    z = left->x * right->y - left->y * right->x;
    out->x = left->y * right->z - left->z * right->y;
    out->y = y;
    out->z = z;
}

// Not paired with a LIJ1 address: the functions here need it.
float NuVecDot(nuvec_s *a, nuvec_s *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

// Not paired with a LIJ1 address: the functions here need it.
float NuVecMagSqr(nuvec_s *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

extern numtx_s numtx_zero;

#include "lb1/nu2api/numath/nuvec4.h"

struct NuAngVecUnk {
    i32 x, y, z;
};

void NuMtxAlignX(numtx_s *m, nuvec_s *v);

void NuMtxAlignY(numtx_s *m, nuvec_s *v);

void NuMtxAlignZ(numtx_s *m, nuvec_s *v);

// Not paired with a LIJ1 address: the functions here need it.
static f32 NumathIncludesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

#include <string.h>
static f32 fetol = 0.01f;
extern f32 g_unk0093b7c8;
unsigned int fseed;

typedef struct NuMtxIndexedView { // size 0x40
    f32 elements[4][4];           // 0x00
} NuMtxIndexedView;

// from saga-pc nu2api/numath_includes.cpp
// Not paired with a LIJ1 address: the functions here need it.
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
    NUQUAT to_prime;
    f32 scale;
    f32 omega;
    f32 sin_omega;
    f32 from_factor;
    f32 to_factor;

    scale = from->x * to->x + from->y * to->y + from->z * to->z + from->w * to->w;

    if (scale < 0.0f) {
        scale = -scale;
        to_prime.x = -to->x;
        to_prime.y = -to->y;
        to_prime.z = -to->z;
        to_prime.w = -to->w;
    } else {
        to_prime.x = to->x;
        to_prime.y = to->y;
        to_prime.z = to->z;
        to_prime.w = to->w;
    }

    if (1.0f - scale > (f64)1e-05f) {
        omega = (f32)(i16)(0x4000 - NuASin(scale));
        sin_omega = NuSinApprox((i32)omega);
        from_factor = NuFdiv(NuSinApprox((i32)((1.0f - t) * omega)), sin_omega);
        to_factor = NuFdiv(NuSinApprox((i32)(t * omega)), sin_omega);
    } else {
        from_factor = 1.0f - t;
        to_factor = t;
    }

    out->x = from->x * from_factor + to_prime.x * to_factor;
    out->y = from->y * from_factor + to_prime.y * to_factor;
    out->z = from->z * from_factor + to_prime.z * to_factor;
    out->w = from->w * from_factor + to_prime.w * to_factor;
}

// from saga-pc nu2api/numath_includes.cpp
// The lerp that writes through its result pointer (NuVec4SseLerp returns it).
// Not paired with a LIJ1 address: the functions here need it.
static inline void NuVec4SseLerpTo(NuVec4Sse *out, const __m128 *left, const __m128 *right, f32 factor) {
    out->v = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(*right, *left), _mm_set1_ps(factor)), *left);
}

// Not paired with a LIJ1 address: the functions here need it.
void VuQuatSlerpFast(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
    __m128 source = _mm_load_ps(&from->x);
    __m128 target = _mm_load_ps(&to->x);
    __m128 end;
    f32 dot = NuVec4SseDot((NuVec4Sse *)&target, (NuVec4Sse *)&source);

    if (dot < 0.0f) {
        dot = -dot;
        NuVec4SseNegate((NuVec4Sse *)&end, (NuVec4Sse *)&target);
    } else {
        end = target;
    }

    if (dot > 0.85f) {
        NuVec4SseLerpTo((NuVec4Sse *)out, &source, &end, t);
        NuVec4SseNormalise((NuVec4Sse *)out, (NuVec4Sse *)out);
    } else {
        f32 a;
        f32 b;
        f32 angle;
        f32 inverse_sine;
        f32 u;
        f32 v;
        f32 sin_u;
        f32 sin_v;
        f32 from_factor;
        f32 to_factor;

        dot = dot < 0.995f ? dot : 0.995f;
        a = 2.2184808254241943 + (dot * 0.223403662443161) * dot;
        b = dot * 2.4418842792510986;
        angle = 1.5707963705062866 + (NuFsqrt(a - b) - NuFsqrt(a + b)) + dot * 0.6391287446022034;
        inverse_sine = 1.0f / NuFsqrt(1.0f - dot * dot);
        u = (1.0f - t) * angle - 1.5707963705062866;
        u = u * u;
        v = t * angle - 1.5707963705062866;
        v = v * v;
        sin_u = 0.9999999403953552 +
                (((u * 2.3154014343163e-05 - 0.0013853708514943719) * u + 0.04166358336806297) * u - 0.4999990463256836) * u;
        sin_v = 0.9999999403953552 +
                (((v * 2.3154014343163e-05 - 0.0013853708514943719) * v + 0.04166358336806297) * v - 0.4999990463256836) * v;
        from_factor = sin_u * inverse_sine;
        to_factor = sin_v * inverse_sine;
        __declspec(align(16)) NUQUAT result = Unk_0065b9a0((const __m128 *)from, &end, from_factor, to_factor);
        _mm_store_ps(&out->x, _mm_load_ps(&result.x));
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline f32 PlnSign(f32 f) {
    return (*(u32 *)&f & 0x80000000) ? -1.0f : 1.0f;
}

typedef struct NURAND {
    int value;
} NURAND;

// FUNCTION: LEGOINDY 0x0065b770
static f32 NuSinApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_nuvec_unk(f32 *v, f32 a, i32 i) {
    v[2] = NuFabs(a);
    v[5] = NuFsign(a);
    v[1] = NuCosApprox(i);
    NuVec4Set(v, a, a, a, a);
}

void NuVec4MtxTransformH(NUVEC4 *, const NUVEC4 *, const struct numtx_s *);
