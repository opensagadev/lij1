// nu2api/numaths.c: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/numath/nufloat.h"
#include "nu2api/nuwin32/d3dCalls.h"
#include <xmmintrin.h>
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: LEGOINDY 0x00669330
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
    while (count-- != 0) {
        D3DXMatrixMultiply(((D3DXMATRIX *)(out)), ((D3DXMATRIX *)(left)), ((D3DXMATRIX *)(right)));
        ++out;
        ++left;
        ++right;
    }
}

// FUNCTION: LEGOINDY 0x00669370
void NuMtxMulRVU0(NUMTX *result, NUMTX *left, NUMTX *right) {
    NuMtxMulR(result, left, right);
}

// FUNCTION: LEGOINDY 0x00669380
void NuVec4ScaleXYZVU0(NUVEC4 *out, NUVEC4 *input, f32 scale) {
    NuVec4Scale(out, input, scale);
}

// FUNCTION: LEGOINDY 0x006693a0
void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale) {
    NuMtxPreScale(matrix, scale);
}

// FUNCTION: LEGOINDY 0x006693b0
void NuVec4MtxTransformVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *m) {
    f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + v->w * m->m31;
    f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + v->w * m->m32;
    f32 w = v->x * m->m03 + v->y * m->m13 + v->z * m->m23 + v->w * m->m33;
    out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + v->w * m->m30;
    out->y = y;
    out->z = z;
    out->w = w;
}

// FUNCTION: LEGOINDY 0x00669460
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix) {
    f32 y = matrix->m01 * input->x + matrix->m11 * input->y + matrix->m21 * input->z;
    f32 z = matrix->m02 * input->x + matrix->m12 * input->y + matrix->m22 * input->z;
    out->x = matrix->m10 * input->y + input->x * matrix->m00 + matrix->m20 * input->z;
    out->y = y;
    out->z = z;
    out->w = input->w;
}

// FUNCTION: LEGOINDY 0x006694d0
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right) {
    D3DXMatrixMultiply((D3DXMATRIX *)result, (D3DXMATRIX *)left, (D3DXMATRIX *)right);
}

// FUNCTION: LEGOINDY 0x006694f0
void NuMtxMulnVU0(NUMTX *out, NUMTX *left, ...) {
    va_list args;
    NUMTX **right;
    va_start(args, left);
    right = va_arg(args, NUMTX **);
    NuMtxMul(out, left, *right);
    va_end(args);
}

// FUNCTION: LEGOINDY 0x00669510
void NuVec4MtxTransformVU0x2(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
    i32 i;
    for (i = 0; i < 2; ++i) {
        f32 y = ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
        f32 z = (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
        f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) + in->w * m->m33;
        f32 x = ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
        out->x = x;
        out->y = y;
        out->z = z;
        out->w = w;
        ++out;
        ++in;
    }
}

// FUNCTION: LEGOINDY 0x006695e0
void NuVec4MtxTransformVU0x3(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
    i32 i;
    for (i = 0; i < 3; ++i) {
        f32 y = ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
        f32 z = (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
        f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) + in->w * m->m33;
        f32 x = ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
        out->x = x;
        out->y = y;
        out->z = z;
        out->w = w;
        ++out;
        ++in;
    }
}

// FUNCTION: LEGOINDY 0x006696b0
void NuVec4MtxTransformVU0x4(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
    i32 i;
    for (i = 0; i < 4; ++i) {
        f32 y = ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
        f32 z = (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
        f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) + in->w * m->m33;
        f32 x = ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
        out->x = x;
        out->y = y;
        out->z = z;
        out->w = w;
        ++out;
        ++in;
    }
}

// FUNCTION: LEGOINDY 0x00669780
void NuMtxPreScaleUVU0(NUMTX *matrix, f32 scale) {
    matrix->m00 *= scale;
    matrix->m01 *= scale;
    matrix->m02 *= scale;
    matrix->m10 *= scale;
    matrix->m11 *= scale;
    matrix->m12 *= scale;
    matrix->m20 *= scale;
    matrix->m21 *= scale;
    matrix->m22 *= scale;
}

static f32 NuSinApprox_6697e0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 NuSinApprox_6697e0(i32 angle);

// from lb1 nu2api/numath/nuvec4_unk.cpp
// FUNCTION: LEGOINDY 0x006697e0
void FUN_006697e0(NUMTX *m, i32 *a) {
    f32 cosx = NuSinApprox_6697e0(a[0] + 0x4000);
    f32 sinx = NuSinApprox_6697e0(a[0]);
    f32 cosy = NuSinApprox_6697e0(a[1] + 0x4000);
    f32 siny = NuSinApprox_6697e0(a[1]);
    f32 cosz = NuSinApprox_6697e0(0x4000);
    f32 sinz = NuSinApprox_6697e0(0);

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

// FUNCTION: LEGOINDY 0x006698f0
void NuMtxInvVU0(NUMTX *m, NUMTX *source) {
    f32 tx = -source->m30;
    f32 ty = -source->m31;
    f32 tz = -source->m32;
    f32 t;

    t = source->m01;
    m->m01 = source->m10;
    m->m10 = t;
    t = source->m02;
    m->m02 = source->m20;
    m->m20 = t;
    t = source->m12;
    m->m12 = source->m21;
    m->m21 = t;
    m->m00 = source->m00;
    m->m11 = source->m11;
    m->m22 = source->m22;
    m->m30 = m->m00 * tx + m->m10 * ty + m->m20 * tz;
    m->m31 = m->m01 * tx + m->m11 * ty + m->m21 * tz;
    m->m32 = m->m02 * tx + m->m12 * ty + m->m22 * tz;
    m->m23 = 0.0f;
    m->m13 = m->m23;
    m->m03 = m->m13;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x006699d0
f32 randyfloat(void) {
    return rand() / 32767.0;
}

// FUNCTION: LEGOINDY 0x006699f0
i32 fun_005c0a40(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00669a00
void NuVecInvMtxTransformVU0(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 x = v->x - m->m30;
    f32 y = v->y - m->m31;
    f32 z = v->z - m->m32;
    out->x = m->m00 * x + m->m01 * y + m->m02 * z;
    out->y = m->m10 * x + m->m11 * y + m->m12 * z;
    out->z = m->m20 * x + m->m21 * y + m->m22 * z;
}

// GLOBAL: LEGOINDY 0x00ad58e0
static NUVEC tempvec = {0};

// FUNCTION: LEGOINDY 0x00669a80
NUVEC *makenuvec(f32 x, f32 y, f32 z) {
    tempvec.x = x;
    tempvec.y = y;
    tempvec.z = z;
    return &tempvec;
}

// GLOBAL: LEGOINDY 0x00ad58ec
static NUVEC4 tempvec4 = {0};

// FUNCTION: LEGOINDY 0x00669ab0
NUVEC4 *makenuvec4(f32 x, f32 y, f32 z, f32 w) {
    tempvec4.x = x;
    tempvec4.y = y;
    tempvec4.z = z;
    tempvec4.w = w;
    return &tempvec4;
}

// FUNCTION: LEGOINDY 0x00669ae0
u32 NuVecToRGBA(NUVEC *v, f32 alpha) {
    u32 red = (v->x + 1.0f) * 127.5f;
    u32 green = (v->y + 1.0f) * 127.5f;
    u32 blue = (v->z + 1.0f) * 127.5f;
    u32 opacity = alpha * 255.0f;
    return (opacity << 24) + (red << 16) + (green << 8) + blue;
}

static f32 NuFsqrt_669bb0(f32 x) {
    return sqrtf(x);
}

// from lb1 nu2api/numath/nuvec4_unk.cpp
// FUNCTION: LEGOINDY 0x00669bb0
f32 NuVecNormVU0(NUVEC *out, NUVEC *v) {
    f32 magnitude = NuFsqrt_669bb0(v->x * v->x + v->y * v->y + v->z * v->z);
    NUVEC normalized;
    if (magnitude != 0.0f) {
        normalized.x = v->x / magnitude;
        normalized.y = v->y / magnitude;
        normalized.z = v->z / magnitude;
    } else {
        normalized.x = 0.0f;
        normalized.y = 0.0f;
        normalized.z = 0.0f;
    }
    out->x = normalized.x;
    out->y = normalized.y;
    out->z = normalized.z;
    return magnitude;
}

// FUNCTION: LEGOINDY 0x00669c50
void NuVec4MtxInvTransformVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *matrix) {
    NUMTX inverse;
    NuMtxInv(&inverse, matrix);
    NuVec4MtxTransformVU0(out, v, &inverse);
}

// FUNCTION: LEGOINDY 0x00669c80
void NuVec4MtxInvRotVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *m) {
    f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
    f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;
    f32 w = v->x * m->m30 + v->y * m->m31 + v->z * m->m32;
    out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
    out->y = y;
    out->z = z;
    out->w = w;
}

// FUNCTION: LEGOINDY 0x00669d10
f32 NuVecDiffVU0(NUVEC *a, NUVEC *b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    f32 squared = x * x + y * y + z * z;
    return NuFsqrt(squared);
}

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

// from lb1 nu2api/numath/nuvec4_unk.cpp
// FUNCTION: LEGOINDY 0x00669d70
f32 NuVecMagVU0(NUVEC *v) {
    return VecMagInl(v);
}

// FUNCTION: LEGOINDY 0x00669db0
f32 NuVecDiffSqrVU0(NUVEC *a, NUVEC *b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    f32 squared = x * x + y * y + z * z;
    return squared;
}

// FUNCTION: LEGOINDY 0x00669e00
void NuQuatLerp2(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
    f32 dot = to->x * from->x + to->y * from->y + to->z * from->z + to->w * from->w;
    if (dot < 0.0f) {
        out->x = (to->x + from->x) * t - from->x;
        out->y = (to->y + from->y) * t - from->y;
        out->z = (to->z + from->z) * t - from->z;
        out->w = (to->w + from->w) * t - from->w;
    } else {
        out->x = (to->x - from->x) * t + from->x;
        out->y = (to->y - from->y) * t + from->y;
        out->z = (to->z - from->z) * t + from->z;
        out->w = (to->w - from->w) * t + from->w;
    }
}
