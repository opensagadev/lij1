// nu2api/numath_includes.cpp: from saga-pc's file of that name
// (tools/mapping/port.py).
#include "nu2api/numath/numath_includes.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/legoapi_types.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/nustencilshadows_PC.h"

#include <float.h>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
// GLOBAL: LEGOINDY 0x0093b7c8
static f32 fetol = 0.01f;
// GLOBAL: LEGOINDY 0x0093b7cc
u32 NuWindQS = 0x1365;

typedef struct NuMtxIndexedView { // size 0x40
    f32 elements[4][4];           // 0x00
} NuMtxIndexedView;

// Not paired with a LIJ1 address: the functions here need it.
static f32 NumathIncludesFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// Not paired with a LIJ1 address: the functions here need it.
static f32 NumathIncludesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// GLOBAL: LEGOINDY 0x00ad58b0
static i32 curve_points;
// GLOBAL: LEGOINDY 0x00ad58b4
static NUVEC *curve;
// GLOBAL: LEGOINDY 0x00ad5870
NUMTX VisibilityZeroMatrixTemplate = {0};
static NUVEC *control;
// GLOBAL: LEGOINDY 0x00ad584c
u32 fseed = 0;
// GLOBAL: LEGOINDY 0x0093b8d0
static NURAND global_rand = {1};
// GLOBAL: LEGOINDY 0x0093b8d8
u16 ang[513] = {
    0x0000, 0x0014, 0x0029, 0x003d, 0x0051, 0x0066, 0x007a, 0x008f, 0x00a3, 0x00b7, 0x00cc, 0x00e0, 0x00f4, 0x0109, 0x011d, 0x0131, 0x0146,
    0x015a, 0x016f, 0x0183, 0x0197, 0x01ac, 0x01c0, 0x01d4, 0x01e9, 0x01fd, 0x0211, 0x0226, 0x023a, 0x024e, 0x0262, 0x0277, 0x028b, 0x029f,
    0x02b4, 0x02c8, 0x02dc, 0x02f0, 0x0305, 0x0319, 0x032d, 0x0341, 0x0356, 0x036a, 0x037e, 0x0392, 0x03a7, 0x03bb, 0x03cf, 0x03e3, 0x03f7,
    0x040c, 0x0420, 0x0434, 0x0448, 0x045c, 0x0470, 0x0484, 0x0499, 0x04ad, 0x04c1, 0x04d5, 0x04e9, 0x04fd, 0x0511, 0x0525, 0x0539, 0x054d,
    0x0561, 0x0575, 0x0589, 0x059d, 0x05b1, 0x05c5, 0x05d9, 0x05ed, 0x0601, 0x0615, 0x0629, 0x063d, 0x0651, 0x0665, 0x0678, 0x068c, 0x06a0,
    0x06b4, 0x06c8, 0x06dc, 0x06ef, 0x0703, 0x0717, 0x072b, 0x073e, 0x0752, 0x0766, 0x077a, 0x078d, 0x07a1, 0x07b5, 0x07c8, 0x07dc, 0x07ef,
    0x0803, 0x0817, 0x082a, 0x083e, 0x0851, 0x0865, 0x0878, 0x088c, 0x089f, 0x08b3, 0x08c6, 0x08da, 0x08ed, 0x0901, 0x0914, 0x0927, 0x093b,
    0x094e, 0x0961, 0x0975, 0x0988, 0x099b, 0x09ae, 0x09c2, 0x09d5, 0x09e8, 0x09fb, 0x0a0e, 0x0a22, 0x0a35, 0x0a48, 0x0a5b, 0x0a6e, 0x0a81,
    0x0a94, 0x0aa7, 0x0aba, 0x0acd, 0x0ae0, 0x0af3, 0x0b06, 0x0b19, 0x0b2c, 0x0b3f, 0x0b51, 0x0b64, 0x0b77, 0x0b8a, 0x0b9d, 0x0baf, 0x0bc2,
    0x0bd5, 0x0be7, 0x0bfa, 0x0c0d, 0x0c1f, 0x0c32, 0x0c45, 0x0c57, 0x0c6a, 0x0c7c, 0x0c8f, 0x0ca1, 0x0cb4, 0x0cc6, 0x0cd9, 0x0ceb, 0x0cfd,
    0x0d10, 0x0d22, 0x0d34, 0x0d47, 0x0d59, 0x0d6b, 0x0d7d, 0x0d90, 0x0da2, 0x0db4, 0x0dc6, 0x0dd8, 0x0dea, 0x0dfc, 0x0e0f, 0x0e21, 0x0e33,
    0x0e45, 0x0e56, 0x0e68, 0x0e7a, 0x0e8c, 0x0e9e, 0x0eb0, 0x0ec2, 0x0ed4, 0x0ee5, 0x0ef7, 0x0f09, 0x0f1b, 0x0f2c, 0x0f3e, 0x0f50, 0x0f61,
    0x0f73, 0x0f84, 0x0f96, 0x0fa7, 0x0fb9, 0x0fca, 0x0fdc, 0x0fed, 0x0fff, 0x1010, 0x1021, 0x1033, 0x1044, 0x1055, 0x1067, 0x1078, 0x1089,
    0x109a, 0x10ab, 0x10bc, 0x10ce, 0x10df, 0x10f0, 0x1101, 0x1112, 0x1123, 0x1134, 0x1145, 0x1156, 0x1166, 0x1177, 0x1188, 0x1199, 0x11aa,
    0x11bb, 0x11cb, 0x11dc, 0x11ed, 0x11fd, 0x120e, 0x121f, 0x122f, 0x1240, 0x1250, 0x1261, 0x1271, 0x1282, 0x1292, 0x12a3, 0x12b3, 0x12c3,
    0x12d4, 0x12e4, 0x12f4, 0x1305, 0x1315, 0x1325, 0x1335, 0x1345, 0x1355, 0x1366, 0x1376, 0x1386, 0x1396, 0x13a6, 0x13b6, 0x13c6, 0x13d6,
    0x13e6, 0x13f5, 0x1405, 0x1415, 0x1425, 0x1435, 0x1444, 0x1454, 0x1464, 0x1473, 0x1483, 0x1493, 0x14a2, 0x14b2, 0x14c1, 0x14d1, 0x14e0,
    0x14f0, 0x14ff, 0x150f, 0x151e, 0x152d, 0x153d, 0x154c, 0x155b, 0x156b, 0x157a, 0x1589, 0x1598, 0x15a7, 0x15b7, 0x15c6, 0x15d5, 0x15e4,
    0x15f3, 0x1602, 0x1611, 0x1620, 0x162f, 0x163e, 0x164c, 0x165b, 0x166a, 0x1679, 0x1688, 0x1696, 0x16a5, 0x16b4, 0x16c2, 0x16d1, 0x16e0,
    0x16ee, 0x16fd, 0x170b, 0x171a, 0x1728, 0x1737, 0x1745, 0x1754, 0x1762, 0x1770, 0x177f, 0x178d, 0x179b, 0x17aa, 0x17b8, 0x17c6, 0x17d4,
    0x17e2, 0x17f0, 0x17fe, 0x180d, 0x181b, 0x1829, 0x1837, 0x1845, 0x1853, 0x1860, 0x186e, 0x187c, 0x188a, 0x1898, 0x18a6, 0x18b3, 0x18c1,
    0x18cf, 0x18dd, 0x18ea, 0x18f8, 0x1906, 0x1913, 0x1921, 0x192e, 0x193c, 0x1949, 0x1957, 0x1964, 0x1972, 0x197f, 0x198c, 0x199a, 0x19a7,
    0x19b4, 0x19c2, 0x19cf, 0x19dc, 0x19e9, 0x19f6, 0x1a04, 0x1a11, 0x1a1e, 0x1a2b, 0x1a38, 0x1a45, 0x1a52, 0x1a5f, 0x1a6c, 0x1a79, 0x1a86,
    0x1a93, 0x1a9f, 0x1aac, 0x1ab9, 0x1ac6, 0x1ad3, 0x1adf, 0x1aec, 0x1af9, 0x1b05, 0x1b12, 0x1b1f, 0x1b2b, 0x1b38, 0x1b44, 0x1b51, 0x1b5d,
    0x1b6a, 0x1b76, 0x1b83, 0x1b8f, 0x1b9c, 0x1ba8, 0x1bb4, 0x1bc1, 0x1bcd, 0x1bd9, 0x1be5, 0x1bf2, 0x1bfe, 0x1c0a, 0x1c16, 0x1c22, 0x1c2e,
    0x1c3a, 0x1c46, 0x1c52, 0x1c5e, 0x1c6a, 0x1c76, 0x1c82, 0x1c8e, 0x1c9a, 0x1ca6, 0x1cb2, 0x1cbe, 0x1cc9, 0x1cd5, 0x1ce1, 0x1ced, 0x1cf8,
    0x1d04, 0x1d10, 0x1d1b, 0x1d27, 0x1d33, 0x1d3e, 0x1d4a, 0x1d55, 0x1d61, 0x1d6c, 0x1d78, 0x1d83, 0x1d8e, 0x1d9a, 0x1da5, 0x1db1, 0x1dbc,
    0x1dc7, 0x1dd3, 0x1dde, 0x1de9, 0x1df4, 0x1dff, 0x1e0b, 0x1e16, 0x1e21, 0x1e2c, 0x1e37, 0x1e42, 0x1e4d, 0x1e58, 0x1e63, 0x1e6e, 0x1e79,
    0x1e84, 0x1e8f, 0x1e9a, 0x1ea5, 0x1eb0, 0x1eba, 0x1ec5, 0x1ed0, 0x1edb, 0x1ee6, 0x1ef0, 0x1efb, 0x1f06, 0x1f10, 0x1f1b, 0x1f26, 0x1f30,
    0x1f3b, 0x1f45, 0x1f50, 0x1f5a, 0x1f65, 0x1f6f, 0x1f7a, 0x1f84, 0x1f8f, 0x1f99, 0x1fa4, 0x1fae, 0x1fb8, 0x1fc3, 0x1fcd, 0x1fd7, 0x1fe1,
    0x1fec, 0x1ff6, 0x2000};

// FUNCTION: LEGOINDY 0x0065ba60
void NuVecMtxTransform(NUVEC *out, const NUVEC *v, const NUMTX *m) {
    f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + m->m31;
    f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + m->m32;

    out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + m->m30;
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065bad0
void FUN_0065bad0(nuvec_s *out, nuvec_s *v, numtx_s *m) {
    f32 y = v->x * m->m01 + v->y * m->m11 - v->z * m->m21 + m->m31;
    f32 z = (v->z * m->m22) + (-(v->x * m->m02) - v->y * m->m12) - m->m32;
    out->x = v->x * m->m00 + v->y * m->m10 - v->z * m->m20 + m->m30;
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065bb40
f32 NuVecMtxTransformH(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 reciprocal_w = NumathIncludesFdiv(1.0f, v->x * m->m03 + v->y * m->m13 + v->z * m->m23 + m->m33);
    f32 y = (v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + m->m31) * reciprocal_w;
    f32 z = (v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + m->m32) * reciprocal_w;
    out->x = (v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + m->m30) * reciprocal_w;
    out->y = y;
    out->z = z;
    return reciprocal_w;
}

// FUNCTION: LEGOINDY 0x0065bc00
void NuVecMtxTranslate(NUVEC *out, NUVEC *v, NUMTX *m) {
    out->x = v->x + m->m30;
    out->y = v->y + m->m31;
    out->z = v->z + m->m32;
}

// FUNCTION: LEGOINDY 0x0065bc30
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21;
    f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22;

    out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20;
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065bca0
void NuVecMtxRotateValX(NUVEC *out, f32 value, NUMTX *matrix) {
    out->x = matrix->m00 * value;
    out->y = matrix->m01 * value;
    out->z = matrix->m02 * value;
}

// FUNCTION: LEGOINDY 0x0065bcd0
void NuVecMtxRotateValY(NUVEC *out, f32 value, NUMTX *matrix) {
    out->x = matrix->m10 * value;
    out->y = matrix->m11 * value;
    out->z = matrix->m12 * value;
}

// FUNCTION: LEGOINDY 0x0065bd00
void NuVecMtxRotateValZ(NUVEC *out, f32 value, NUMTX *matrix) {
    out->x = matrix->m20 * value;
    out->y = matrix->m21 * value;
    out->z = matrix->m22 * value;
}

// FUNCTION: LEGOINDY 0x0065bd30
void NuVecMtxRotateH(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 reciprocal_w = 1.0f / (v->x * m->m03 + v->y * m->m13 + v->z * m->m23);
    f32 y = (v->x * m->m01 + v->y * m->m11 + v->z * m->m21) * reciprocal_w;
    f32 z = (v->x * m->m02 + v->y * m->m12 + v->z * m->m22) * reciprocal_w;
    out->x = (v->x * m->m00 + v->y * m->m10 + v->z * m->m20) * reciprocal_w;
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065bdc0
void NuVecMtxScale(NUVEC *out, NUVEC *v, NUMTX *m) {
    out->x = v->x * m->m00;
    out->y = v->y * m->m11;
    out->z = v->z * m->m22;
}

// FUNCTION: LEGOINDY 0x0065bdf0
void NuVecInvMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 x = v->x - m->m30;
    f32 y = v->y - m->m31;
    f32 z = v->z - m->m32;

    out->x = x * m->m00 + y * m->m01 + z * m->m02;
    out->y = x * m->m10 + y * m->m11 + z * m->m12;
    out->z = x * m->m20 + y * m->m21 + z * m->m22;
}

// FUNCTION: LEGOINDY 0x0065be70
void NuVecInvMtxTranslate(NUVEC *out, NUVEC *v, NUMTX *matrix) {
    out->x = v->x - matrix->m30;
    out->y = v->y - matrix->m31;
    out->z = v->z - matrix->m32;
}

// FUNCTION: LEGOINDY 0x0065bea0
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
    f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;

    out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065bf10
void NuVecInvMtxRotateValX(NUVEC *out, f32 unused, NUMTX *matrix) {
    out->x = out->x * matrix->m00;
    out->y = out->x * matrix->m10;
    out->z = out->x * matrix->m20;
}

// FUNCTION: LEGOINDY 0x0065bf40
void NuVecInvMtxRotateValY(NUVEC *out, f32 unused, NUMTX *matrix) {
    out->x = out->y * matrix->m01;
    out->y = out->y * matrix->m11;
    out->z = out->y * matrix->m21;
}

// FUNCTION: LEGOINDY 0x0065bf70
void NuVecInvMtxRotateValZ(NUVEC *out, f32 unused, NUMTX *matrix) {
    out->x = out->z * matrix->m02;
    out->y = out->z * matrix->m12;
    out->z = out->z * matrix->m22;
}

// FUNCTION: LEGOINDY 0x0065bfa0
void NuVecInvMtxScale(NUVEC *out, NUVEC *v, NUMTX *matrix) {
    out->x = v->x / matrix->m00;
    out->y = v->y / matrix->m11;
    out->z = v->z / matrix->m22;
}

static f32 NuSinApprox(i32 angle) {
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

// FUNCTION: LEGOINDY 0x0065bfd0
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a) {
    f32 c = NuSinApprox(a + 0x4000);
    nuvec_s *src = v0;
    f32 s = NuSinApprox(a);
    f32 y = src->y;
    v->x = src->x;
    v->y = y * c - src->z * s;
    v->z = y * s + src->z * c;
}

// FUNCTION: LEGOINDY 0x0065c040
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a) {
    f32 c = NuSinApprox(a + 0x4000);
    f32 s = NuSinApprox(a);
    f32 x = v0->x;
    v->x = x * c + v0->z * s;
    v->y = v0->y;
    v->z = v0->z * c - x * s;
}

// FUNCTION: LEGOINDY 0x0065c0b0
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 angle) {
    f32 c = NuSinApprox(angle + 0x4000);
    NUVEC *src = v;
    f32 s = NuSinApprox(angle);
    f32 x = src->x;
    out->x = x * c - src->y * s;
    out->y = x * s + src->y * c;
    out->z = src->z;
}

// FUNCTION: LEGOINDY 0x0065c120
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle) {
    out[0] = NuSinApprox(angle) * scale;
    out[1] = 0.0f;
    out[2] = NuSinApprox(angle + 0x4000) * scale;
}

// FUNCTION: LEGOINDY 0x0065c160
void FUN_0065c160(f32 *out, f32 scale, i32 angle) {
    out[0] = NuSinApprox(angle + 0x4000) * scale;
    out[1] = 0.0f;
    out[2] = NuSinApprox(angle) * -scale;
}

// FUNCTION: LEGOINDY 0x0065c1a0
void NuVecNeg(NUVEC *out, NUVEC *vector) {
    out->x = -vector->x;
    out->y = -vector->y;
    out->z = -vector->z;
}

// FUNCTION: LEGOINDY 0x0065c1c0
void NuVecAdd(NUVEC *out, const NUVEC *left, const NUVEC *right) {
    out->x = left->x + right->x;
    out->y = left->y + right->y;
    out->z = left->z + right->z;
}

// FUNCTION: LEGOINDY 0x0065c1f0
void NuVecSub(NUVEC *out, NUVEC *left, NUVEC *right) {
    out->x = left->x - right->x;
    out->y = left->y - right->y;
    out->z = left->z - right->z;
}

// FUNCTION: LEGOINDY 0x0065c220
void NuVecScale(NUVEC *out, NUVEC *vector, f32 scale) {
    out->x = vector->x * scale;
    out->y = vector->y * scale;
    out->z = vector->z * scale;
}

// FUNCTION: LEGOINDY 0x0065c250
void NuVecAddScale(NUVEC *out, NUVEC *left, NUVEC *right, f32 scale) {
    out->x = left->x + right->x * scale;
    out->y = left->y + right->y * scale;
    out->z = left->z + right->z * scale;
}

// FUNCTION: LEGOINDY 0x0065c290
void NuVecScaleAccum(NUVEC *out, NUVEC *vector, f32 scale) {
    out->x += vector->x * scale;
    out->y += vector->y * scale;
    out->z += vector->z * scale;
}

// FUNCTION: LEGOINDY 0x0065c2c0
void NuVecInvScale(NUVEC *out, NUVEC *vector, f32 scale) {
    f32 inverse_scale;

    if (scale == 0.0f) {
        inverse_scale = 0.0f;
    } else {
        inverse_scale = 1.0f / scale;
    }

    out->x = vector->x * inverse_scale;
    out->y = vector->y * inverse_scale;
    out->z = vector->z * inverse_scale;
}

// FUNCTION: LEGOINDY 0x0065c310
void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right) {
    f32 y;
    f32 z;

    y = (left->z * right->x) - (left->x * right->z);
    z = (left->x * right->y) - (left->y * right->x);
    out->x = (left->y * right->z) - (left->z * right->y);
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065c360
void NuVecCrossRel(NUVEC *out, NUVEC *base, NUVEC *p0, NUVEC *p1) {
    f32 x;
    f32 y;
    f32 z;
    y = (p0->z - base->z) * (p1->x - base->x) - (p1->z - base->z) * (p0->x - base->x);
    z = (p0->x - base->x) * (p1->y - base->y) - (p1->x - base->x) * (p0->y - base->y);
    x = (p0->y - base->y) * (p1->z - base->z) - (p1->y - base->y) * (p0->z - base->z);
    out->x = x;
    out->y = y;
    out->z = z;
}

// FUNCTION: LEGOINDY 0x0065c3d0
f32 NuVecDot(NUVEC *left, NUVEC *right) {
    return left->x * right->x + left->y * right->y + left->z * right->z;
}

/* Smallest power of two that is at least value (1 for value <= 1). */
// FUNCTION: LEGOINDY 0x0065c430
void NuVecMax(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
    v->x = (v0->x > v1->x) ? v0->x : v1->x;
    v->y = (v0->y > v1->y) ? v0->y : v1->y;
    v->z = (v0->z > v1->z) ? v0->z : v1->z;
}

// FUNCTION: LEGOINDY 0x0065c4b0
void NuVecMin(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
    v->x = (v0->x < v1->x) ? v0->x : v1->x;
    v->y = (v0->y < v1->y) ? v0->y : v1->y;
    v->z = (v0->z < v1->z) ? v0->z : v1->z;
}

// FUNCTION: LEGOINDY 0x0065c8c0
void NuVec4ScaleAdd(NUVEC4 *out, NUVEC4 *a, NUVEC4 *v, f32 scale) {
    out->x = v->x * scale + a->x;
    out->y = v->y * scale + a->y;
    out->z = v->z * scale + a->z;
    out->w = v->w * scale + a->w;
}

// FUNCTION: LEGOINDY 0x0065cd60
void NuMtxSetRotationX(numtx_s *m, i32 a) {
    m->m11 = m->m22 = NuSinApprox(a + 0x4000);
    m->m12 = NuSinApprox(a);
    m->m21 = -m->m12;
    m->m00 = 1.0f;
    m->m01 = m->m02 = m->m03 = m->m23 = m->m10 = m->m20 = m->m13 = m->m30 = m->m31 = m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065cdd0
void NuMtxSetRotationY(numtx_s *m, i32 a) {
    m->m00 = m->m22 = NuSinApprox(a + 0x4000);
    m->m20 = NuSinApprox(a);
    m->m02 = -m->m20;
    m->m11 = 1.0f;
    m->m01 = m->m10 = m->m03 = m->m23 = m->m12 = m->m21 = m->m13 = m->m30 = m->m31 = m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065ce40
void NuMtxSetRotationZ(numtx_s *m, i32 a) {
    m->m00 = m->m11 = NuSinApprox(a + 0x4000);
    m->m01 = NuSinApprox(a);
    m->m10 = -m->m01;
    m->m22 = 1.0;
    m->m02 = m->m12 = m->m03 = m->m23 = m->m20 = m->m21 = m->m13 = m->m30 = m->m31 = m->m32 = 0.0f;
    m->m33 = 1.0;
}

// FUNCTION: LEGOINDY 0x0065ceb0
void FUN_0065ceb0(numtx_s *m, i32 angle, nuvec_s *axis) {
    i32 half = angle >> 1;
    f32 s = NuSinApprox(half);
    f32 w = NuSinApprox(half + 0x4000);
    f32 x = axis->x * s;
    f32 x2 = x + x;
    f32 y = axis->y * s;
    f32 y2 = y + y;
    f32 z = axis->z * s;
    f32 z2 = z + z;
    f32 wx = x2 * w;
    f32 xx = x2 * x;
    f32 wy = y2 * w;
    f32 xy = y2 * x;
    f32 yy = y2 * y;
    f32 wz = z2 * w;
    f32 xz = z2 * x;
    f32 yz = z2 * y;
    f32 zz = z2 * z;
    m->m00 = 1.0f - (yy + zz);
    m->m11 = 1.0f - (xx + zz);
    m->m22 = 1.0f - (xx + yy);
    m->m33 = 1.0f;
    m->m01 = xy + wz;
    m->m02 = xz - wy;
    m->m03 = 0.0f;
    m->m10 = xy - wz;
    m->m12 = yz + wx;
    m->m13 = 0.0f;
    m->m20 = xz + wy;
    m->m21 = yz - wx;
    m->m30 = m->m31 = m->m32 = m->m23 = 0.0f;
}

// FUNCTION: LEGOINDY 0x0065d420
// saga body; the first row written as -(m02 * sin) + m01 * cos (x87 order).
void NuMtxRotateX(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m->m01;
    f32 m11 = m->m11;
    f32 m21 = m->m21;
    f32 m31 = m->m31;

    m->m01 = -(m->m02 * sinx) + m01 * cosx;
    m->m02 = m01 * sinx + m->m02 * cosx;
    m->m11 = m11 * cosx - m->m12 * sinx;
    m->m12 = m11 * sinx + m->m12 * cosx;
    m->m21 = m21 * cosx - m->m22 * sinx;
    m->m22 = m21 * sinx + m->m22 * cosx;
    m->m31 = m31 * cosx - m->m32 * sinx;
    m->m32 = m31 * sinx + m->m32 * cosx;
}

// FUNCTION: LEGOINDY 0x0065d500
void NuMtxPreRotateX(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m10 = m->m10;
    f32 m11 = m->m11;
    f32 m12 = m->m12;

    m->m10 = cosx * m10 + m->m20 * sinx;
    m->m11 = cosx * m11 + m->m21 * sinx;
    m->m12 = cosx * m12 + m->m22 * sinx;
    m->m20 = m->m20 * cosx - sinx * m10;
    m->m21 = m->m21 * cosx - sinx * m11;
    m->m22 = m->m22 * cosx - sinx * m12;
}

// FUNCTION: LEGOINDY 0x0065d5b0
// saga body; the m10 row written as -(m20 * sin) + cos * m10 (x87 order).
void NuMtxPreRotateY180X(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m10 = m->m10;
    f32 m11 = m->m11;
    f32 m12 = m->m12;

    m->m00 = -m->m00;
    m->m01 = -m->m01;
    m->m02 = -m->m02;
    m->m10 = -(m->m20 * sinx) + cosx * m10;
    m->m11 = cosx * m11 - m->m21 * sinx;
    m->m12 = cosx * m12 - m->m22 * sinx;
    m->m20 = -(m->m20 * cosx) - sinx * m10;
    m->m21 = -(m->m21 * cosx) - sinx * m11;
    m->m22 = -(m->m22 * cosx) - sinx * m12;
}

// FUNCTION: LEGOINDY 0x0065d680
void NuMtxRotateY(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m->m00;
    f32 m10 = m->m10;
    f32 m20 = m->m20;
    f32 m30 = m->m30;

    m->m00 = m00 * cosx + m->m02 * sinx;
    m->m02 = m->m02 * cosx - m00 * sinx;
    m->m10 = m10 * cosx + m->m12 * sinx;
    m->m12 = m->m12 * cosx - m10 * sinx;
    m->m20 = m20 * cosx + m->m22 * sinx;
    m->m22 = m->m22 * cosx - m20 * sinx;
    m->m30 = m30 * cosx + m->m32 * sinx;
    m->m32 = m->m32 * cosx - m30 * sinx;
}

// FUNCTION: LEGOINDY 0x0065d760
// saga body; the m00 row written as -(m20 * sin) + cos * m00 (x87 order).
void NuMtxPreRotateY(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m->m00;
    f32 m01 = m->m01;
    f32 m02 = m->m02;

    m->m00 = -(m->m20 * sinx) + cosx * m00;
    m->m01 = cosx * m01 - m->m21 * sinx;
    m->m02 = cosx * m02 - m->m22 * sinx;
    m->m20 = sinx * m00 + m->m20 * cosx;
    m->m21 = sinx * m01 + m->m21 * cosx;
    m->m22 = sinx * m02 + m->m22 * cosx;
}

// FUNCTION: LEGOINDY 0x0065d850
// saga body; the first row written as -(m01 * sin) + m00 * cos (x87 order).
void NuMtxRotateZ(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m->m00;
    f32 m10 = m->m10;
    f32 m20 = m->m20;
    f32 m30 = m->m30;

    m->m00 = -(m->m01 * sinx) + m00 * cosx;
    m->m01 = m00 * sinx + m->m01 * cosx;
    m->m10 = m10 * cosx - m->m11 * sinx;
    m->m11 = m10 * sinx + m->m11 * cosx;
    m->m20 = m20 * cosx - m->m21 * sinx;
    m->m21 = m20 * sinx + m->m21 * cosx;
    m->m30 = m30 * cosx - m->m31 * sinx;
    m->m31 = m30 * sinx + m->m31 * cosx;
}

// FUNCTION: LEGOINDY 0x0065d920
// saga body.
void NuMtxPreRotateZ(numtx_s *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m->m00;
    f32 m01 = m->m01;
    f32 m02 = m->m02;

    m->m00 = (m->m10 * sinx) + (cosx * m00);
    m->m01 = cosx * m01 + m->m11 * sinx;
    m->m02 = cosx * m02 + m->m12 * sinx;
    m->m10 = m->m10 * cosx - sinx * m00;
    m->m11 = m->m11 * cosx - sinx * m01;
    m->m12 = m->m12 * cosx - sinx * m02;
}

struct NuAngVecUnk {
    i32 x, y, z;
};

// FUNCTION: LEGOINDY 0x0065d9d0
void NuMtxSetRotateXYZUnk(numtx_s *m, NuAngVecUnk *a) {
    f32 cosx = NuSinApprox(a->x + 0x4000);
    f32 sinx = NuSinApprox(a->x);
    f32 cosy = NuSinApprox(a->y + 0x4000);
    f32 siny = NuSinApprox(a->y);
    f32 cosz = NuSinApprox(a->z + 0x4000);
    f32 sinz = NuSinApprox(a->z);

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

// FUNCTION: LEGOINDY 0x0065dae0
void NuMtxSetRotateXYZUnk2(numtx_s *m, NuAngVecUnk *a) {
    f32 cosx = NuSinApprox(a->x + 0x4000);
    f32 sinx = NuSinApprox(a->x);
    f32 cosy = NuSinApprox(a->y + 0x4000);
    f32 siny = NuSinApprox(a->y);
    f32 cosz = NuSinApprox(a->z + 0x4000);
    f32 sinz = NuSinApprox(a->z);

    m->m00 = cosy * cosz - sinx * siny * sinz;
    m->m01 = cosy * sinz + sinx * siny * cosz;
    m->m02 = -cosx * siny;
    m->m03 = 0.0f;
    m->m10 = -cosx * sinz;
    m->m11 = cosz * cosx;
    m->m12 = sinx;
    m->m13 = 0.0f;
    m->m20 = cosz * siny + sinx * cosy * sinz;
    m->m21 = siny * sinz - sinx * cosy * cosz;
    m->m22 = cosy * cosx;
    m->m23 = 0.0f;
    m->m30 = 0.0f;
    m->m31 = 0.0f;
    m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065e4c0
void FUN_0065e4c0(numtx_s *inverse, numtx_s *matrix) {
    numtx_s result;
    f32 determinant;
    f32 inverse_determinant;

    determinant = (matrix->m00 * (matrix->m11 * matrix->m22 - matrix->m12 * matrix->m21)) -
                  (matrix->m01 * (matrix->m10 * matrix->m22 - matrix->m12 * matrix->m20)) +
                  (matrix->m02 * (matrix->m10 * matrix->m21 - matrix->m11 * matrix->m20));
    inverse_determinant = determinant != 0.0f ? 1.0f / determinant : 0.0f;

    result.m00 = (matrix->m11 * matrix->m22 - matrix->m12 * matrix->m21) * inverse_determinant;
    result.m01 = (matrix->m10 * matrix->m22 - matrix->m12 * matrix->m20) * -inverse_determinant;
    result.m02 = (matrix->m10 * matrix->m21 - matrix->m11 * matrix->m20) * inverse_determinant;
    result.m10 = (matrix->m01 * matrix->m22 - matrix->m02 * matrix->m21) * -inverse_determinant;
    result.m11 = (matrix->m00 * matrix->m22 - matrix->m02 * matrix->m20) * inverse_determinant;
    result.m12 = (matrix->m00 * matrix->m21 - matrix->m01 * matrix->m20) * -inverse_determinant;
    result.m20 = (matrix->m01 * matrix->m12 - matrix->m02 * matrix->m11) * inverse_determinant;
    result.m21 = (matrix->m00 * matrix->m12 - matrix->m02 * matrix->m10) * -inverse_determinant;
    result.m22 = (matrix->m00 * matrix->m11 - matrix->m01 * matrix->m10) * inverse_determinant;
    result.m03 = 0.0f;
    result.m13 = 0.0f;
    result.m23 = 0.0f;
    result.m33 = 1.0f;
    result.m30 = 0.0f;
    result.m31 = 0.0f;
    result.m32 = 0.0f;
    *inverse = result;
}

// FUNCTION: LEGOINDY 0x0065f810
void FUN_0065f810(i32 angle, f32 x, f32 z, f32 *rx, f32 *rz) {
    f32 sine = NuSinApprox(angle);
    f32 cosine = NuSinApprox(angle + 0x4000);
    *rx = x * cosine - z * sine;
    *rz = x * sine + z * cosine;
}

// FUNCTION: LEGOINDY 0x0065ff90
void FUN_0065ff90(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar) {
    fovy = fovy * 0.5;
    f32 s = NuSinApprox((i32)(fovy * (f64)182.04445f));
    f32 t = s / NuSinApprox(0x4000 - (i32)(fovy * (f64)-182.04445f));
    mtx->m00 = 1.0f / (t * aspect);
    mtx->m01 = 0.0f;
    mtx->m02 = 0.0f;
    mtx->m03 = 0.0f;
    mtx->m10 = 0.0f;
    mtx->m11 = 1.0f / t;
    mtx->m12 = 0.0f;
    mtx->m13 = 0.0f;
    mtx->m20 = 0.0f;
    mtx->m21 = 0.0f;
    mtx->m22 = zFar / (zFar - zNear);
    mtx->m23 = 1.0f;
    mtx->m30 = 0.0f;
    mtx->m31 = 0.0f;
    mtx->m32 = -zFar * zNear / (zFar - zNear);
    mtx->m33 = 0.0f;
}

// FUNCTION: LEGOINDY 0x00660050
void FUN_00660050(NUMTX *mtx, f32 w, f32 h, f32 n, f32 f) {
    mtx->m00 = n * 2.0f / w;
    mtx->m01 = 0.0f;
    mtx->m02 = 0.0f;
    mtx->m03 = 0.0f;
    mtx->m10 = 0.0f;
    mtx->m11 = n * 2.0f / h;
    mtx->m12 = 0.0f;
    mtx->m13 = 0.0f;
    mtx->m20 = 0.0f;
    mtx->m21 = 0.0f;
    mtx->m22 = f / (f - n);
    mtx->m23 = 1.0f;
    mtx->m30 = 0.0f;
    mtx->m31 = 0.0f;
    mtx->m32 = -f * n / (f - n);
    mtx->m33 = 0.0f;
}

// FUNCTION: LEGOINDY 0x006600c0
void FUN_006600c0(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar) {
    fovy = fovy * 0.5;
    f32 s = NuSinApprox((i32)(fovy * (f64)182.04445f));
    f32 t = s / NuSinApprox(0x4000 - (i32)(fovy * (f64)-182.04445f));
    mtx->m00 = 1.0f / (t * aspect);
    mtx->m01 = 0.0f;
    mtx->m02 = 0.0f;
    mtx->m03 = 0.0f;
    mtx->m10 = 0.0f;
    mtx->m11 = 1.0f / t;
    mtx->m12 = 0.0f;
    mtx->m13 = 0.0f;
    mtx->m20 = 0.0f;
    mtx->m21 = 0.0f;
    mtx->m22 = (zFar + zNear) / (zFar - zNear);
    mtx->m23 = 1.0f;
    mtx->m30 = 0.0f;
    mtx->m31 = 0.0f;
    mtx->m32 = zFar * -2.0 * zNear / (zFar - zNear);
    mtx->m33 = 0.0f;
}

// FUNCTION: LEGOINDY 0x006602d0
extern "C" void NuMtxSetOrthoD3D(NUMTX *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f) {
    mtx->m00 = 2.0f / (r - l);
    mtx->m01 = 0.0f;
    mtx->m02 = 0.0f;
    mtx->m03 = 0.0f;
    mtx->m10 = 0.0f;
    mtx->m11 = 2.0f / (t - b);
    mtx->m12 = 0.0f;
    mtx->m13 = 0.0f;
    mtx->m20 = 0.0f;
    mtx->m21 = 0.0f;
    mtx->m22 = 1.0f / (f - n);
    mtx->m23 = 0.0f;
    mtx->m30 = (r + l) / (l - r);
    mtx->m31 = (t + b) / (b - t);
    mtx->m32 = -n / (f - n);
    mtx->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x00660640
f32 NuFloorF(f32 x) {
    f32 t = (f32)(int)x;
    return (f32)(t > x ? t - 1.0 : t);
}

// FUNCTION: LEGOINDY 0x00660680
f32 FUN_00660680(f32 value) {
    f32 lower = NuFloorF(value);
    return lower == value ? lower : lower + 1.0f;
}

// FUNCTION: LEGOINDY 0x00660710
i32 FUN_00660710(f32 f) {
    union {
        f32 v;
        i32 i;
    } u;

    u.v = f;
    i32 bits = u.i;
    i32 sign = (u32)bits >> 31;
    i32 mant = bits & 0x7fffff;
    i32 exp = (i32)(((u32)bits >> 23) & 0xff) - 0x70;
    if (exp < 0) {
        exp = 0;
    } else if (exp > 0x1f) {
        exp = 0x1f;
    }
    return ((((sign << 5) | (exp & 0x1f)) << 10) | (mant >> 13));
}

// FUNCTION: LEGOINDY 0x00660770
// name is a pairing hint (saga-pc-guess): verify
f32 NuHalfToFloat(i16 value) {
    u16 bits = (u16)value;

    union {
        u32 bits;
        f32 value;
    } packed;

    if (bits == 0) {
        return 0.0f;
    }
    packed.bits = ((u32)(bits >> 15) << 31) | ((u32)(((bits >> 10) & 31) + 112) << 23) | ((u32)(bits & 0x3ff) << 13);
    return packed.value;
}

f32 FUN_0065b820(f32 x);

// FUNCTION: LEGOINDY 0x006607c0
void NuEulerToQuatUnk(NUQUAT *q, i32 ax, i32 ay, i32 az) {
    i32 hx = ax / 2;
    i32 hy = ay / 2;
    i32 hz = az / 2;
    f32 cx, sx, sy, cy, cz, sz;
    cx = NuSinApprox(hx + 0x4000);
    sx = NuSinApprox(hx);
    sy = NuSinApprox(hy);
    cy = NuSinApprox(hy + 0x4000);
    cz = NuSinApprox(hz + 0x4000);
    sz = NuSinApprox(hz);
    f32 a = cy * cz;
    f32 b = sy * sz;
    q->w = cx * a + sx * b;
    q->x = sx * a - cx * b;
    f32 c = sy * cz;
    f32 d = sz * cy;
    q->y = cx * c + sx * d;
    q->z = cx * d - sx * c;
}

// FUNCTION: LEGOINDY 0x006608d0
void FUN_006608d0(NUQUAT *q, f32 ax, f32 ay, f32 az) {
    ax *= 0.5;
    ay *= 0.5;
    az *= 0.5;
    f32 cx = FUN_0065b820((f32)(ax + 1.5707963705062866));
    f32 sx = FUN_0065b820(ax);
    f32 sy = FUN_0065b820(ay);
    f32 cy = FUN_0065b820((f32)(ay + 1.5707963705062866));
    f32 cz = FUN_0065b820((f32)(az + 1.5707963705062866));
    f32 sz = FUN_0065b820(az);
    f32 a = cy * cz;
    f32 b = sy * sz;
    q->w = cx * a + sx * b;
    q->x = sx * a - cx * b;
    f32 c = sy * cz;
    f32 d = sz * cy;
    q->y = cx * c + sx * d;
    q->z = cx * d - sx * c;
}

// FUNCTION: LEGOINDY 0x00660bc0
void NuMtxToQuatRaw(f32 *m, f32 *q) {
    i32 nxt[3] = {1, 2, 0};
    i32 i, j, k;
    f32 qa[4];
    f32 s;
    f32 trace = m[0] + m[5] + m[10];
    if (trace > 0.0f) {
        s = NuFsqrt(trace + 1.0);
        q[3] = s * 0.5;
        s = 0.5 / s;
        q[0] = (m[9] - m[6]) * s;
        q[1] = (m[2] - m[8]) * s;
        q[2] = (m[1] - m[4]) * s;
    } else {
        i = 0;
        if (m[5] > m[0]) {
            i = 1;
        }
        if (m[10] > m[i * 5]) {
            i = 2;
        }
        j = nxt[i];
        k = nxt[j];
        s = NuFsqrt((m[i * 5] - (m[j * 5] + m[k * 5])) + 1.0);
        qa[i] = s * 0.5;
        if (s != 0.0f) {
            s = 0.5 / s;
        }
        if (i == 2) {
            qa[3] = (m[k + j * 4] - m[j + k * 4]) * s;
        } else {
            qa[3] = (m[j + k * 4] - m[k + j * 4]) * s;
        }
        qa[j] = (m[i + j * 4] + m[j + i * 4]) * s;
        qa[k] = (m[i + k * 4] + m[k + i * 4]) * s;
        q[0] = qa[0];
        q[1] = qa[1];
        q[2] = qa[2];
        q[3] = qa[3];
    }
}

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// FUNCTION: LEGOINDY 0x006614d0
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

// FUNCTION: LEGOINDY 0x00665c40
// from saga legoapi/render/core/nugraph.cpp
extern "C" void nugraphFreeTempCurveData(void) {
    if (curve != NULL) {
        NuMemFreeFn(curve, "c:\\projects\\indy_branch\\nu2api\\numath\\nugraph_gen.cpp", 0x1f7);
    }
    curve = NULL;
    if (control != NULL) {
        NuMemFreeFn(control, "c:\\projects\\indy_branch\\nu2api\\numath\\nugraph_gen.cpp", 0x1f9);
    }
    control = NULL;
}

extern "C" void nugraph_bspline(i32 segment_count, i32 degree, NUVEC *control_points, NUVEC *output, i32 output_count);

extern "C" void nugraph_catmullrom(i32 segment_count, NUVEC *control_points, NUVEC *output, i32 output_count);

extern "C" void nugraph_linear(i32 segment_count, NUVEC *control_points, NUVEC *output, i32 output_count);

void *NuAlloc(i32 size, const char *file, i32 line);

// FUNCTION: LEGOINDY 0x00665c90
i32 nugraphCalcCurve(nugraph_s *graph, i32 point_count) {
    i32 i;
    if (graph == NULL) {
        return 0;
    }
    nugraphFreeTempCurveData();
    if (curve == NULL) {
        curve = static_cast<NUVEC *>(NuAlloc(100 * sizeof(NUVEC), "c:\\projects\\indy_branch\\nu2api\\numath\\nugraph_gen.cpp", 518));
    }
    if (control == NULL) {
        control = static_cast<NUVEC *>(NuAlloc(8 * sizeof(NUVEC), "c:\\projects\\indy_branch\\nu2api\\numath\\nugraph_gen.cpp", 523));
    }
    if (curve == NULL || control == NULL) {
        return 0;
    }
    if (point_count > 100) {
        point_count = 100;
    }
    curve_points = point_count;
    for (i = 0; i < graph->point_count; ++i) {
        control[i].x = graph->x[i];
        control[i].y = graph->y[i];
        control[i].z = 0.0f;
    }
    switch (graph->interpolation) {
        case 0:
            nugraph_linear(graph->point_count - 1, control, curve, curve_points);
            break;
        case 1:
            nugraph_catmullrom(graph->point_count - 1, control, curve, curve_points);
            break;
        case 2:
            nugraph_bspline(graph->point_count - 1, 3, control, curve, curve_points);
            break;
    }
    return 1;
}

extern int NuPowHead;

extern f32 NuPowVal[];

extern f32 NuPowKeyY[];

extern f32 NuPowKeyX[];

// FUNCTION: LEGOINDY 0x00667340
f32 NuPowCached(f32 base, f32 exponent) {
    i32 i;
    f32 result;
    if (base == 0.0f) {
        return 0.0f;
    }
    if (NuPowFirstTime != 0) {
        NuPowFirstTime = 0;
        for (i = 0; i < 32; ++i) {
            NuPowKeyX[i] = FLT_MAX;
        }
    }
    for (i = 0; i < 32; ++i) {
        if (NuPowKeyX[i] == base && NuPowKeyY[i] == exponent) {
            return NuPowVal[i];
        }
    }
    result = expf(exponent * logf(base));
    NuPowKeyX[NuPowHead] = base;
    NuPowKeyY[NuPowHead] = exponent;
    NuPowVal[NuPowHead] = result;
    NuPowHead = (NuPowHead + 1) & 31;
    return result;
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// GLOBAL: LEGOINDY 0x00ad58c0
static f32 *NuLog10Table;

// GLOBAL: LEGOINDY 0x0093bd84
static int NuLog10FirstTime = 1;

// FUNCTION: LEGOINDY 0x006674b0
f32 NuLog10(f32 value) {
    f32 exponent;
    f32 counter;
    f32 position;
    f32 fraction;
    i32 index;
    if (NuLog10FirstTime) {
        NuLog10Table = static_cast<f32 *>(NuMemAllocFn(36000, "c:\\projects\\indy_branch\\nu2api\\numath\\nutrig_gen.cpp", 810));
        if (NuLog10Table == 0) {
            return 0.0f;
        }
        for (counter = 1000.0f; counter <= 9999.0f; counter += 1.0f) {
            f32 arg = (f32)(counter / 1000.0);
            NuLog10Table[(i32)counter - 1000] = (f32)log10((double)arg);
        }
        NuLog10FirstTime = 0;
    }
    if (value <= 0.0f) {
        return FLT_MAX;
    }
    exponent = 3.0f;
    if (value >= 10000.0f) {
        while (value > 10000.0f) {
            value *= 0.1f;
            exponent += 1.0f;
        }
    } else if (value < 1000.0f) {
        while (value < 1000.0f) {
            value *= 10.0f;
            exponent -= 1.0f;
        }
    }
    position = value - 1000.0f;
    index = (i32)position;
    fraction = position - index;
    if (index < 8999) {
        return NuLog10Table[index + 1] * fraction + NuLog10Table[index] * (1.0f - fraction) + exponent;
    }
    return NuLog10Table[index] + exponent;
}

// GLOBAL: LEGOINDY 0x00ad58c4
static f32 *NuExp10Table;

// GLOBAL: LEGOINDY 0x0093bd88
static int NuExp10FirstTime = 1;

// FUNCTION: LEGOINDY 0x006676a0
f32 NuExp10(f32 value) {
    f32 result;
    f32 counter;
    f32 position;
    f32 fraction;
    i32 exponent;
    i32 index;
    if (NuExp10FirstTime) {
        NuExp10Table = static_cast<f32 *>(NuMemAllocFn(40000, "c:\\projects\\indy_branch\\nu2api\\numath\\nutrig_gen.cpp", 871));
        if (NuExp10Table == 0) {
            return 0.0f;
        }
        for (counter = 0.0f; counter <= 9999.0f; counter += 1.0f) {
            f32 arg = (f32)(counter / 10000.0);
            NuExp10Table[(i32)counter] = (f32)pow(10.0, (double)arg);
        }
        NuExp10FirstTime = 0;
    }
    if (value == FLT_MAX) {
        return FLT_MAX;
    }
    exponent = (i32)value;
    value -= exponent;
    if (value < 0.0f) {
        --exponent;
        value += 1.0f;
    }
    position = (f32)(value * 10000.0);
    index = (i32)position;
    fraction = position - index;
    if (index < 9999) {
        result = NuExp10Table[index + 1] * fraction + NuExp10Table[index] * (1.0f - fraction);
    } else {
        result = NuExp10Table[index];
    }
    if (exponent > 0) {
        while (exponent > 0) {
            result *= 10.0f;
            --exponent;
        }
    } else if (exponent < 0) {
        while (exponent < 0) {
            result *= 0.1f;
            ++exponent;
        }
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00667930
i32 NuMiscNextPow2(i32 value) {
    i32 shift;
    for (shift = 0; (1 << shift) < value; shift++) {
    }
    return 1 << shift;
}

// FUNCTION: LEGOINDY 0x00667960
extern "C" i32 NuMiscPow2Exp(i32 value) {
    i32 shift = 0;
    while (value > 1) {
        value >>= 1;
        ++shift;
    }
    return shift;
}

// FUNCTION: LEGOINDY 0x00667980
extern "C" i32 NuMiscNextPow2Exp(i32 value) {
    i32 shift = 0;
    while ((1 << shift) < value) {
        ++shift;
    }
    return shift;
}

// FUNCTION: LEGOINDY 0x006679b0
f32 NuVecMag(NUVEC *v0) {
    return NuFsqrt(NuVecMagSqr(v0));
}

// FUNCTION: LEGOINDY 0x0065c400
f32 NuVecMagXZ(NUVEC *vector) {
    return NuFsqrt(vector->x * vector->x + vector->z * vector->z);
}

// FUNCTION: LEGOINDY 0x0065c530
f32 NuVecMagSqr(NUVEC *vector) {
    return vector->x * vector->x + vector->y * vector->y + vector->z * vector->z;
}

// FUNCTION: LEGOINDY 0x0065c560
f32 NuVecNorm(NUVEC *out, NUVEC *vector) {
    f32 length = NuFsqrt(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    f32 inverse_length;

    if (length > 0.0f) {
        inverse_length = 1.0f / length;
    } else {
        inverse_length = 0.0f;
    }

    out->x = vector->x * inverse_length;
    out->y = vector->y * inverse_length;
    out->z = vector->z * inverse_length;
    return length;
}

// FUNCTION: LEGOINDY 0x0065c5e0
void NuVecSurfaceNormal(NUVEC *out, NUVEC *p0, NUVEC *p1, NUVEC *p2) {
    NUVEC edge0;
    NUVEC edge1;

    edge0.x = p0->x - p1->x;
    edge0.y = p0->y - p1->y;
    edge0.z = p0->z - p1->z;
    edge1.x = p0->x - p2->x;
    edge1.y = p0->y - p2->y;
    edge1.z = p0->z - p2->z;

    NuVecCross(out, &edge1, &edge0);
    NuVecNorm(out, out);
}

// FUNCTION: LEGOINDY 0x006679f0
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d) {
    NUVEC dist;

    if (d != NULL) {
        NuVecSub(d, v0, v1);
        return NuVecMag(d);
    } else {
        NuVecSub(&dist, v0, v1);
        return NuVecMag(&dist);
    }
}

// FUNCTION: LEGOINDY 0x0065c680
f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *d) {
    NUVEC dist;

    if (d != NULL) {
        NuVecSub(d, v0, v1);
        return NuVecMagSqr(d);
    } else {
        NuVecSub(&dist, v0, v1);
        return NuVecMagSqr(&dist);
    }
}

// FUNCTION: LEGOINDY 0x00667ab0
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d) {
    NUVEC dist;

    if (d != NULL) {
        d->x = v0->x - v1->x;
        d->y = 0.0f;
        d->z = v0->z - v1->z;
        return NuVecMag(d);
    } else {
        dist.x = v0->x - v1->x;
        dist.y = 0.0f;
        dist.z = v0->z - v1->z;
        return NuVecMag(&dist);
    }
}

// FUNCTION: LEGOINDY 0x0065c720
f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *d) {
    NUVEC dist;

    if (d != NULL) {
        d->x = v0->x - v1->x;
        d->y = 0.0f;
        d->z = v0->z - v1->z;
        return NuVecMagSqr(d);
    } else {
        dist.x = v0->x - v1->x;
        dist.y = 0.0f;
        dist.z = v0->z - v1->z;
        return NuVecMagSqr(&dist);
    }
}

// FUNCTION: LEGOINDY 0x0065c7b0
void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t) {
    out->x = ((left->x - right->x) * t) + right->x;
    out->y = ((left->y - right->y) * t) + right->y;
    out->z = ((left->z - right->z) * t) + right->z;
}

// FUNCTION: LEGOINDY 0x00667b50
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s, f32 *t) {
    NUVEC cross;
    f32 len;
    f32 inv_len;
    NUMTX m;

    NuVecCross(&cross, v0, v1);
    len = NuVecMag(&cross);

    if (len == 0.0f) {
        inv_len = 0.0f;
    } else {
        inv_len = 1.0f / len;
    }

    inv_len *= inv_len;

    m.m00 = pnt1->x - pnt0->x;
    m.m01 = pnt1->y - pnt0->y;
    m.m02 = pnt1->z - pnt0->z;

    m.m10 = v1->x;
    m.m11 = v1->y;
    m.m12 = v1->z;

    m.m20 = cross.x;
    m.m21 = cross.y;
    m.m22 = cross.z;

    *s = NuMtxDet3(&m) * inv_len;

    m.m10 = v0->x;
    m.m11 = v0->y;
    m.m12 = v0->z;

    *t = NuMtxDet3(&m) * inv_len;

    if (inv_len != 0.0f) {
        return 1;
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00667d20
i32 BoundingBoxToLine(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix, NUVEC *start, NUVEC *end, f32 expansion, NUVEC *intersection) {
    NUVEC a;
    NUVEC b;
    NUVEC direction;
    NUVEC hit;
    NUVEC lo;
    NUVEC hi;
    i32 ca;
    i32 cb;
    lo.x = minimum->x - expansion;
    lo.y = minimum->y - expansion;
    lo.z = minimum->z - expansion;
    hi.x = maximum->x + expansion;
    hi.y = maximum->y + expansion;
    hi.z = maximum->z + expansion;
    NuVecInvMtxTransform(&a, start, matrix);
    ca = NuPointRelToBoundingBox(&a, &hi, &lo);
    if (!ca && !intersection) {
        return 1;
    }
    NuVecInvMtxTransform(&b, end, matrix);
    cb = NuPointRelToBoundingBox(&b, &hi, &lo);
    if (!cb && !intersection) {
        return 1;
    }
    if (!ca && !cb) {
        if (intersection) {
            intersection->z = intersection->y = intersection->x = 0.0f;
        }
        return 1;
    }
    if (ca & cb) {
        return 0;
    }
    NuVecSub(&direction, &b, &a);
    NuVecNorm(&direction, &direction);
    if (ca & 1) {
        NuClipXPlane(&hit, &a, &direction, &hi.x);
        if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    } else if (ca & 8) {
        NuClipXPlane(&hit, &a, &direction, &lo.x);
        if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    }
    if (ca & 2) {
        NuClipYPlane(&hit, &a, &direction, &hi.y);
        if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    } else if (ca & 16) {
        NuClipYPlane(&hit, &a, &direction, &lo.y);
        if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    }
    if (ca & 4) {
        NuClipZPlane(&hit, &a, &direction, &hi.z);
        if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    } else if (ca & 32) {
        NuClipZPlane(&hit, &a, &direction, &lo.z);
        if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006681a0
extern "C" i32 NuVecCompareTolerance(NUVEC *a, NUVEC *b, f32 tolerance) {
    NUVEC diff;
    NuVecSub(&diff, a, b);
    if (NuVecMag(&diff) > tolerance) {
        return 0;
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x0065c7f0
void NuVec4Add(NUVEC4 *out, NUVEC4 *left, NUVEC4 *right) {
    out->w = left->w + right->w;
    out->x = left->x + right->x;
    out->y = left->y + right->y;
    out->z = left->z + right->z;
}

// FUNCTION: LEGOINDY 0x0065c820
f32 NuVec4Dot(NUVEC4 *v0, NUVEC4 *v1) {
    return v0->w * v1->w + v0->x * v1->x + v0->y * v1->y + v0->z * v1->z;
}

// FUNCTION: LEGOINDY 0x0065c850
void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale) {
    out->x = input->x * scale;
    out->y = input->y * scale;
    out->z = input->z * scale;
    out->w = input->w * scale;
}

// FUNCTION: LEGOINDY 0x0065c880
void NuVec4ScaleAccum(NUVEC4 *out, NUVEC4 *v, f32 scale) {
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
    out->w += v->w * scale;
}

// FUNCTION: LEGOINDY 0x0065c900
void NuVec4Sub(NUVEC4 *out, NUVEC4 *a, NUVEC4 *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}

// FUNCTION: LEGOINDY 0x0065c930
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m) {
    f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + m->m31;
    f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + m->m32;
    f32 w = v->x * m->m03 + v->y * m->m13 + v->z * m->m23 + m->m33;
    out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + m->m30;
    out->y = y;
    out->z = z;
    out->w = w;
}

// FUNCTION: LEGOINDY 0x0065c9c0
void NuVec4MtxTransformH(NUVEC4 *out, const NUVEC4 *input, const NUMTX *matrix) {
    f32 y = input->x * matrix->m01 + input->y * matrix->m11 + input->z * matrix->m21 + input->w * matrix->m31;
    f32 z = input->x * matrix->m02 + input->y * matrix->m12 + input->z * matrix->m22 + input->w * matrix->m32;
    f32 w = input->x * matrix->m03 + input->y * matrix->m13 + input->z * matrix->m23 + input->w * matrix->m33;
    out->x = input->x * matrix->m00 + input->y * matrix->m10 + input->z * matrix->m20 + input->w * matrix->m30;
    out->y = y;
    out->z = z;
    out->w = w;
}

// FUNCTION: LEGOINDY 0x0065ca70
void NuVec4Max(NUVEC4 *out, NUVEC4 *a, NUVEC4 *b) {
    if (a->x > b->x) {
        out->x = a->x;
    } else {
        out->x = b->x;
    }
    if (a->y > b->y) {
        out->y = a->y;
    } else {
        out->y = b->y;
    }
    if (a->z > b->z) {
        out->z = a->z;
    } else {
        out->z = b->z;
    }
    if (a->w > b->w) {
        out->w = a->w;
    } else {
        out->w = b->w;
    }
}

// FUNCTION: LEGOINDY 0x0065caf0
void NuVec4Min(NUVEC4 *out, NUVEC4 *a, NUVEC4 *b) {
    if (a->x < b->x) {
        out->x = a->x;
    } else {
        out->x = b->x;
    }
    if (a->y < b->y) {
        out->y = a->y;
    } else {
        out->y = b->y;
    }
    if (a->z < b->z) {
        out->z = a->z;
    } else {
        out->z = b->z;
    }
    if (a->w < b->w) {
        out->w = a->w;
    } else {
        out->w = b->w;
    }
}

// FUNCTION: LEGOINDY 0x0065cb70
f32 NuVec4Mag(NUVEC4 *v) {
    return NuFsqrt(v->w * v->w + v->x * v->x + v->y * v->y + v->z * v->z);
}

// FUNCTION: LEGOINDY 0x0065cbb0
f32 NuVec4MagSqr(NUVEC4 *v) {
    return v->w * v->w + v->x * v->x + v->y * v->y + v->z * v->z;
}

// FUNCTION: LEGOINDY 0x0065cbe0
void NuVec4Lerp(NUVEC4 *out, NUVEC4 *a, NUVEC4 *b, f32 t) {
    out->x = b->x + (a->x - b->x) * t;
    out->y = b->y + (a->y - b->y) * t;
    out->z = b->z + (a->z - b->z) * t;
    out->w = b->w + (a->w - b->w) * t;
}

// FUNCTION: LEGOINDY 0x0065cc30
void VisibilityZeroMatrix(NUMTX *matrix) {
    *matrix = VisibilityZeroMatrixTemplate;
}

// FUNCTION: LEGOINDY 0x0065cc50
void NuMtxSetIdentity(NUMTX *matrix) {
    *matrix = NuMtxSetIdentityTemplate;
}

// FUNCTION: LEGOINDY 0x0065cc70
void NuMtxSetTranslation(NUMTX *m, NUVEC *t) {
    m->m30 = t->x;
    m->m31 = t->y;
    m->m32 = t->z;
    m->m01 = m->m02 = m->m03 = m->m10 = m->m12 = m->m13 = m->m20 = m->m21 = m->m23 = 0.0f;
    m->m00 = m->m11 = m->m22 = m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065ccc0
void NuMtxSetTranslationNeg(NUMTX *m, NUVEC *t) {
    m->m30 = -t->x;
    m->m31 = -t->y;
    m->m32 = -t->z;
    m->m01 = m->m02 = m->m03 = m->m10 = m->m12 = m->m13 = m->m20 = m->m21 = m->m23 = 0.0f;
    m->m00 = m->m11 = m->m22 = m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065cd10
void NuMtxSetScale(NUMTX *m, NUVEC *s) {
    m->m00 = s->x;
    m->m11 = s->y;
    m->m22 = s->z;
    m->m01 = m->m02 = m->m03 = m->m10 = m->m12 = m->m13 = m->m20 = m->m21 = m->m23 = m->m30 = m->m31 = m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065d030
void NuMtxTranslate(NUMTX *m, NUVEC *t) {
    m->m30 += t->x;
    m->m31 += t->y;
    m->m32 += t->z;
}

// FUNCTION: LEGOINDY 0x0065d060
void NuMtxTranslateNeg(NUMTX *m, NUVEC *t) {
    m->m30 -= t->x;
    m->m31 -= t->y;
    m->m32 -= t->z;
}

// FUNCTION: LEGOINDY 0x0065d090
void NuMtxPreTranslate(NUMTX *m, NUVEC *t) {
    m->m30 += t->x * m->m00 + t->y * m->m10 + t->z * m->m20;
    m->m31 += t->x * m->m01 + t->y * m->m11 + t->z * m->m21;
    m->m32 += t->x * m->m02 + t->y * m->m12 + t->z * m->m22;
}

// FUNCTION: LEGOINDY 0x0065d0f0
void NuMtxPreTranslateX(NUMTX *m, f32 tx) {
    m->m30 = m->m30 + m->m00 * tx;
    m->m31 = m->m31 + m->m01 * tx;
    m->m32 = m->m32 + m->m02 * tx;
}

// FUNCTION: LEGOINDY 0x0065d120
void NuMtxPreTranslateNeg(NUMTX *m, NUVEC *t) {
    m->m30 -= t->x * m->m00 + t->y * m->m10 + t->z * m->m20;
    m->m31 -= t->x * m->m01 + t->y * m->m11 + t->z * m->m21;
    m->m32 -= t->x * m->m02 + t->y * m->m12 + t->z * m->m22;
}

// FUNCTION: LEGOINDY 0x0065d180
void NuMtxScale(NUMTX *m, NUVEC *s) {
    m->m00 *= s->x;
    m->m01 *= s->y;
    m->m02 *= s->z;
    m->m10 *= s->x;
    m->m11 *= s->y;
    m->m12 *= s->z;
    m->m20 *= s->x;
    m->m21 *= s->y;
    m->m22 *= s->z;
    m->m30 *= s->x;
    m->m31 *= s->y;
    m->m32 *= s->z;
}

// FUNCTION: LEGOINDY 0x0065d1f0
void NuMtxScaleU(NUMTX *m, f32 s) {
    m->m00 *= s;
    m->m01 *= s;
    m->m02 *= s;
    m->m10 *= s;
    m->m11 *= s;
    m->m12 *= s;
    m->m20 *= s;
    m->m21 *= s;
    m->m22 *= s;
    m->m30 *= s;
    m->m31 *= s;
    m->m32 *= s;
}

// FUNCTION: LEGOINDY 0x0065d260
void NuMtxPreScaleU(NUMTX *m, f32 s) {
    m->m00 *= s;
    m->m01 *= s;
    m->m02 *= s;
    m->m10 *= s;
    m->m11 *= s;
    m->m12 *= s;
    m->m20 *= s;
    m->m21 *= s;
    m->m22 *= s;
}

// FUNCTION: LEGOINDY 0x0065d2c0
NUVEC NuMtxGetScale(NUMTX *matrix) {
    NUVEC scale;
    scale.x = NuFsqrt(matrix->m00 * matrix->m00 + matrix->m01 * matrix->m01 + matrix->m02 * matrix->m02);
    scale.y = NuFsqrt(matrix->m10 * matrix->m10 + matrix->m11 * matrix->m11 + matrix->m12 * matrix->m12);
    scale.z = NuFsqrt(matrix->m20 * matrix->m20 + matrix->m21 * matrix->m21 + matrix->m22 * matrix->m22);
    return scale;
}

// FUNCTION: LEGOINDY 0x0065d360
void NuMtxPreScale(NUMTX *m, NUVEC *s) {
    m->m00 *= s->x;
    m->m01 *= s->x;
    m->m02 *= s->x;
    m->m10 *= s->y;
    m->m11 *= s->y;
    m->m12 *= s->y;
    m->m20 *= s->z;
    m->m21 *= s->z;
    m->m22 *= s->z;
}

// FUNCTION: LEGOINDY 0x0065d3c0
void NuMtxPreScaleX(NUMTX *m, f32 scale_x) {
    m->m00 *= scale_x;
    m->m01 *= scale_x;
    m->m02 *= scale_x;
}

// FUNCTION: LEGOINDY 0x0065d3f0
void NuMtxPreSkewYX(NUMTX *Mtx, f32 SkewVal) {
    Mtx->m00 = Mtx->m00 + Mtx->m10 * SkewVal;
    Mtx->m01 = Mtx->m01 + Mtx->m11 * SkewVal;
    Mtx->m02 = Mtx->m02 + Mtx->m12 * SkewVal;
}

// FUNCTION: LEGOINDY 0x0065d810
void NuMtxPreRotateY180(NUMTX *m) {
    m->m00 = -m->m00;
    m->m01 = -m->m01;
    m->m02 = -m->m02;
    m->m20 = -m->m20;
    m->m21 = -m->m21;
    m->m22 = -m->m22;
}

// FUNCTION: LEGOINDY 0x0065dc00
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1) {
    NUMTX gm;

    if ((m == m0) || (m == m1)) {
        gm.m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
        gm.m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
        gm.m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
        gm.m03 = 0.0f;
        gm.m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
        gm.m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
        gm.m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
        gm.m13 = 0.0f;
        gm.m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
        gm.m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
        gm.m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
        gm.m23 = 0.0f;
        gm.m30 = (m0->m30 * m1->m00) + (m0->m31 * m1->m10) + (m0->m32 * m1->m20) + m1->m30;
        gm.m31 = (m0->m30 * m1->m01) + (m0->m31 * m1->m11) + (m0->m32 * m1->m21) + m1->m31;
        gm.m32 = (m0->m30 * m1->m02) + (m0->m31 * m1->m12) + (m0->m32 * m1->m22) + m1->m32;
        gm.m33 = 1.0f;
        *m = gm;
    } else {
        m->m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
        m->m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
        m->m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
        m->m03 = 0.0f;
        m->m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
        m->m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
        m->m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
        m->m13 = 0.0f;
        m->m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
        m->m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
        m->m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
        m->m23 = 0.0f;
        m->m30 = (m0->m30 * m1->m00) + (m0->m31 * m1->m10) + (m0->m32 * m1->m20) + m1->m30;
        m->m31 = (m0->m30 * m1->m01) + (m0->m31 * m1->m11) + (m0->m32 * m1->m21) + m1->m31;
        m->m32 = (m0->m30 * m1->m02) + (m0->m31 * m1->m12) + (m0->m32 * m1->m22) + m1->m32;
        m->m33 = 1.0f;
    }
}

// FUNCTION: LEGOINDY 0x0065ded0
void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1) {
    NUMTX gm;

    if ((m == m0) || (m == m1)) {
        gm.m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
        gm.m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
        gm.m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
        gm.m03 = 0.0;
        gm.m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
        gm.m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
        gm.m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
        gm.m13 = 0.0;
        gm.m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
        gm.m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
        gm.m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
        gm.m23 = 0.0;
        gm.m30 = gm.m31 = gm.m32 = 0.0f;
        gm.m33 = 1.0;
        *m = gm;
    } else {
        m->m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
        m->m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
        m->m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
        m->m03 = 0.0;
        m->m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
        m->m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
        m->m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
        m->m13 = 0.0;
        m->m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
        m->m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
        m->m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
        m->m23 = 0.0;
        m->m30 = m->m31 = m->m32 = 0.0f;
        m->m33 = 1.0;
    }
}

// FUNCTION: LEGOINDY 0x0065e100
void NuMtxTransposeR(NUMTX *m, NUMTX *source) {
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
    m->m30 = source->m30;
    m->m31 = source->m31;
    m->m32 = source->m32;
    m->m33 = source->m33;
}

// FUNCTION: LEGOINDY 0x0065e170
void NuMtxTranspose(NUMTX *m, NUMTX *source) {
    f32 t;

    t = source->m01;
    m->m01 = source->m10;
    m->m10 = t;
    t = source->m02;
    m->m02 = source->m20;
    m->m20 = t;
    t = source->m03;
    m->m03 = source->m30;
    m->m30 = t;
    t = source->m12;
    m->m12 = source->m21;
    m->m21 = t;
    t = source->m13;
    m->m13 = source->m31;
    m->m31 = t;
    t = source->m23;
    m->m23 = source->m32;
    m->m32 = t;
    m->m00 = source->m00;
    m->m11 = source->m11;
    m->m22 = source->m22;
    m->m33 = source->m33;
}

// FUNCTION: LEGOINDY 0x0065e210
void NuMtxInv(NUMTX *m, NUMTX *source) {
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

// FUNCTION: LEGOINDY 0x0065e2f0
void NuMtxInvR(NUMTX *m, NUMTX *source) {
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
    m->m23 = 0.0f;
    m->m13 = m->m23;
    m->m03 = m->m13;
    m->m32 = 0.0f;
    m->m31 = m->m32;
    m->m30 = m->m31;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065e360
void NuMtxInvRSS(NUMTX *inverse, NUMTX *matrix) {
    NUMTX result;
    f32 determinant;
    f32 inverse_determinant;

    determinant = (matrix->m00 * (matrix->m11 * matrix->m22 - matrix->m12 * matrix->m21)) -
                  (matrix->m01 * (matrix->m10 * matrix->m22 - matrix->m12 * matrix->m20)) +
                  (matrix->m02 * (matrix->m10 * matrix->m21 - matrix->m11 * matrix->m20));
    inverse_determinant = determinant != 0.0f ? 1.0f / determinant : 0.0f;

    result.m00 = (matrix->m11 * matrix->m22 - matrix->m12 * matrix->m21) * inverse_determinant;
    result.m10 = (matrix->m10 * matrix->m22 - matrix->m12 * matrix->m20) * -inverse_determinant;
    result.m20 = (matrix->m10 * matrix->m21 - matrix->m11 * matrix->m20) * inverse_determinant;
    result.m01 = (matrix->m01 * matrix->m22 - matrix->m02 * matrix->m21) * -inverse_determinant;
    result.m11 = (matrix->m00 * matrix->m22 - matrix->m02 * matrix->m20) * inverse_determinant;
    result.m21 = (matrix->m00 * matrix->m21 - matrix->m01 * matrix->m20) * -inverse_determinant;
    result.m02 = (matrix->m01 * matrix->m12 - matrix->m02 * matrix->m11) * inverse_determinant;
    result.m12 = (matrix->m00 * matrix->m12 - matrix->m02 * matrix->m10) * -inverse_determinant;
    result.m22 = (matrix->m00 * matrix->m11 - matrix->m01 * matrix->m10) * inverse_determinant;
    result.m03 = 0.0f;
    result.m13 = 0.0f;
    result.m23 = 0.0f;
    result.m33 = 1.0f;
    result.m30 = 0.0f;
    result.m31 = 0.0f;
    result.m32 = 0.0f;
    *inverse = result;
}

// FUNCTION: LEGOINDY 0x0065e620
void NuMtxInvRSSH(NUMTX *inv, NUMTX *T) {
    NUMTX gm;

    f32 tx = -T->m30;
    f32 ty = -T->m31;
    f32 tz = -T->m32;
    f32 det = (T->m00 * (T->m11 * T->m22 - T->m12 * T->m21)) - (T->m01 * (T->m22 * T->m10 - T->m12 * T->m20)) +
              (T->m02 * (T->m10 * T->m21 - T->m11 * T->m20));
    f32 invdet = 1.0f / det;

    gm.m00 = (T->m11 * T->m22 - T->m12 * T->m21) * invdet;
    gm.m10 = (T->m22 * T->m10 - T->m12 * T->m20) * -invdet;
    gm.m20 = (T->m10 * T->m21 - T->m11 * T->m20) * invdet;
    gm.m01 = (T->m22 * T->m01 - T->m21 * T->m02) * -invdet;
    gm.m11 = (T->m00 * T->m22 - T->m20 * T->m02) * invdet;
    gm.m21 = (T->m00 * T->m21 - T->m01 * T->m20) * -invdet;
    gm.m02 = (T->m01 * T->m12 - T->m11 * T->m02) * invdet;
    gm.m12 = (T->m00 * T->m12 - T->m10 * T->m02) * -invdet;
    gm.m22 = (T->m00 * T->m11 - T->m01 * T->m10) * invdet;
    gm.m30 = gm.m00 * tx + gm.m10 * ty + gm.m20 * tz;
    gm.m31 = gm.m01 * tx + gm.m11 * ty + gm.m21 * tz;
    gm.m32 = gm.m02 * tx + gm.m12 * ty + gm.m22 * tz;
    gm.m03 = 0.0f;
    gm.m13 = 0.0f;
    gm.m23 = 0.0f;
    gm.m33 = 1.0f;
    *inv = gm;
}

// FUNCTION: LEGOINDY 0x0065e7c0
void NuMtxInvH(NUMTX *mi, const NUMTX *m0) {
    i32 p[4];
    i32 j;
    i32 k;
    i32 i;
    f32 a[4][4];
    i32 n;
    f32 local_1c;
    f32 localm20;
    f32 localm28;
    f32 localm30;

    n = 4;

    a[0][0] = m0->m00;
    a[0][1] = m0->m01;
    a[0][2] = m0->m02;
    a[0][3] = m0->m03;
    a[1][0] = m0->m10;
    a[1][1] = m0->m11;
    a[1][2] = m0->m12;
    a[1][3] = m0->m13;
    a[2][0] = m0->m20;
    a[2][1] = m0->m21;
    a[2][2] = m0->m22;
    a[2][3] = m0->m23;
    a[3][0] = m0->m30;
    a[3][1] = m0->m31;
    a[3][2] = m0->m32;
    a[3][3] = m0->m33;

    for (i = 0; i < n; i++) {
        localm20 = 0.0f;
        p[i] = 0;

        for (j = i; j < n; j++) {
            local_1c = 0.0f;

            for (k = i; k < n; k++) {
                local_1c += NumathIncludesFabs(a[j][k]);
            }

            localm28 = NumathIncludesFdiv(NumathIncludesFabs(a[j][i]), local_1c);

            if (localm20 < localm28) {
                localm20 = localm28;
                p[i] = j;
            }
        }

        if (localm20 == 0.0f) {
            return;
        }

        if (p[i] != i) {
            for (k = 0; k < n; k++) {
                f32 f;

                f = a[i][k];
                a[i][k] = a[p[i]][k];
                a[p[i]][k] = f;
            }
        }

        localm30 = a[i][i];

        for (k = 0; k < n; k++) {
            if (k != i) {
                a[i][k] = -a[i][k] / localm30;
                for (j = 0; j < n; j++) {
                    if (j != i) {
                        a[j][k] += a[j][i] * a[i][k];
                    }
                }
            }
        }

        for (j = 0; j < n; j++) {
            a[j][i] = a[j][i] / localm30;
        }

        a[i][i] = 1.0f / localm30;
    }

    for (i = n - 1; i >= 0; i--) {
        if (p[i] != i) {
            for (j = 0; j < n; j++) {
                f32 f;

                f = a[j][i];
                a[j][i] = a[j][p[i]];
                a[j][p[i]] = f;
            }
        }
    }

    mi->m00 = a[0][0];
    mi->m01 = a[0][1];
    mi->m02 = a[0][2];
    mi->m03 = a[0][3];
    mi->m10 = a[1][0];
    mi->m11 = a[1][1];
    mi->m12 = a[1][2];
    mi->m13 = a[1][3];
    mi->m20 = a[2][0];
    mi->m21 = a[2][1];
    mi->m22 = a[2][2];
    mi->m23 = a[2][3];
    mi->m30 = a[3][0];
    mi->m31 = a[3][1];
    mi->m32 = a[3][2];
    mi->m33 = a[3][3];
}

// FUNCTION: LEGOINDY 0x0065ecb0
void NuMtxAlignX(NUMTX *m, NUVEC *v) {
    f32 s;
    m->m00 = v->x;
    m->m01 = v->y;
    m->m02 = v->z;
    m->m20 = (m->m01 * m->m12) - (m->m02 * m->m11);
    m->m21 = (m->m02 * m->m10) - (m->m00 * m->m12);
    m->m22 = (m->m00 * m->m11) - (m->m01 * m->m10);

    s = NuFsqrt(m->m20 * m->m20 + m->m21 * m->m21 + m->m22 * m->m22);
    s = NumathIncludesFdiv(1.0f, s);

    m->m20 = m->m20 * s;
    m->m21 = m->m21 * s;
    m->m22 = m->m22 * s;
    m->m10 = m->m21 * m->m02 - m->m22 * m->m01;
    m->m11 = m->m22 * m->m00 - m->m20 * m->m02;
    m->m12 = m->m20 * m->m01 - m->m21 * m->m00;
}

// FUNCTION: LEGOINDY 0x0065edc0
void NuMtxAlignY(NUMTX *m, NUVEC *v) {
    f32 s;
    m->m10 = v->x;
    m->m11 = v->y;
    m->m12 = v->z;
    m->m00 = (m->m11 * m->m22) - (m->m12 * m->m21);
    m->m01 = (m->m12 * m->m20) - (m->m10 * m->m22);
    m->m02 = (m->m10 * m->m21) - (m->m11 * m->m20);

    s = NuFsqrt(m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02);
    s = NumathIncludesFdiv(1.0f, s);

    m->m00 = m->m00 * s;
    m->m01 = m->m01 * s;
    m->m02 = m->m02 * s;
    m->m20 = (m->m01 * m->m12) - (m->m02 * m->m11);
    m->m21 = (m->m02 * m->m10) - (m->m00 * m->m12);
    m->m22 = (m->m00 * m->m11) - (m->m01 * m->m10);
}

// FUNCTION: LEGOINDY 0x0065eed0
void NuMtxAlignZ(NUMTX *m, NUVEC *v) {
    f32 xLenSq = (m->m00 * m->m00) + (m->m01 * m->m01) + (m->m02 * m->m02);
    f32 yLenSq = m->m10 * m->m10 + m->m11 * m->m11 + m->m12 * m->m12;
    f32 zLenSq = (m->m20 * m->m20) + (m->m21 * m->m21) + (m->m22 * m->m22);

    f32 len = NuFsqrt(NumathIncludesFdiv(zLenSq, v->x * v->x + v->y * v->y + v->z * v->z));
    m->m20 = v->x * len;
    m->m21 = v->y * len;
    m->m22 = v->z * len;

    if (NumathIncludesFabs(NuVecDot(NUMTX_GET_ROW_VEC(m, 1), NUMTX_GET_ROW_VEC(m, 2))) > 0.86602540378f /* cos(30 deg) */) {
        NuVecCross(NUMTX_GET_ROW_VEC(m, 1), NUMTX_GET_ROW_VEC(m, 2), NUMTX_GET_ROW_VEC(m, 0));
        len = NuFsqrt(NumathIncludesFdiv(yLenSq, m->m10 * m->m10 + m->m11 * m->m11 + m->m12 * m->m12));
        m->m10 = m->m10 * len;
        m->m11 = m->m11 * len;
        m->m12 = m->m12 * len;
        NuVecCross(NUMTX_GET_ROW_VEC(m, 0), NUMTX_GET_ROW_VEC(m, 1), NUMTX_GET_ROW_VEC(m, 2));
        len = NuFsqrt(NumathIncludesFdiv(xLenSq, m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02));
        m->m00 = m->m00 * len;
        m->m01 = m->m01 * len;
        m->m02 = m->m02 * len;
    } else {
        NuVecCross(NUMTX_GET_ROW_VEC(m, 0), NUMTX_GET_ROW_VEC(m, 1), NUMTX_GET_ROW_VEC(m, 2));
        len = NuFsqrt(NumathIncludesFdiv(xLenSq, m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02));
        m->m00 = m->m00 * len;
        m->m01 = m->m01 * len;
        m->m02 = m->m02 * len;
        NuVecCross(NUMTX_GET_ROW_VEC(m, 1), NUMTX_GET_ROW_VEC(m, 2), NUMTX_GET_ROW_VEC(m, 0));
        len = NuFsqrt(NumathIncludesFdiv(yLenSq, m->m10 * m->m10 + m->m11 * m->m11 + m->m12 * m->m12));
        m->m10 = m->m10 * len;
        m->m11 = m->m11 * len;
        m->m12 = m->m12 * len;
    }
}

// FUNCTION: LEGOINDY 0x0065f310
void NuMtxLookAtX(NUMTX *m, NUVEC *pnt) {
    NUVEC v;

    v.x = pnt->x - m->m30;
    v.y = pnt->y - m->m31;
    v.z = pnt->z - m->m32;

    NuVecNorm(&v, &v);
    NuMtxAlignX(m, &v);
}

// FUNCTION: LEGOINDY 0x0065f360
void NuMtxLookAtY(NUMTX *m, NUVEC *point) {
    NUVEC v;
    v.x = point->x - m->m30;
    v.y = point->y - m->m31;
    v.z = point->z - m->m32;
    NuVecNorm(&v, &v);
    NuMtxAlignY(m, &v);
}

// FUNCTION: LEGOINDY 0x0065f3b0
void NuMtxLookAtZ(NUMTX *m, NUVEC *point) {
    NUVEC v;
    v.x = point->x - m->m30;
    v.y = point->y - m->m31;
    v.z = point->z - m->m32;
    NuVecNorm(&v, &v);
    NuMtxAlignZ(m, &v);
}

// FUNCTION: LEGOINDY 0x0065f400
void NuMtxInvLookAtX(NUMTX *m, NUVEC *pnt) {
    NUVEC v;

    v.x = m->m30 - pnt->x;
    v.y = m->m31 - pnt->y;
    v.z = m->m32 - pnt->z;

    NuVecNorm(&v, &v);
    NuMtxAlignX(m, &v);
}

// FUNCTION: LEGOINDY 0x0065f450
void NuMtxInvLookAtY(NUMTX *m, NUVEC *pnt) {
    NUVEC v;

    v.x = m->m30 - pnt->x;
    v.y = m->m31 - pnt->y;
    v.z = m->m32 - pnt->z;

    NuVecNorm(&v, &v);
    NuMtxAlignY(m, &v);
}

// FUNCTION: LEGOINDY 0x0065f4a0
void NuMtxInvLookAtZ(NUMTX *m, NUVEC *pnt) {
    NUVEC v;

    v.x = m->m30 - pnt->x;
    v.y = m->m31 - pnt->y;
    v.z = m->m32 - pnt->z;

    NuVecNorm(&v, &v);
    NuMtxAlignZ(m, &v);
}

// FUNCTION: LEGOINDY 0x0065f4f0
void NuMtxAddR(NUMTX *m, NUMTX *m0, NUMTX *m1) {
    m->m00 = m0->m00 + m1->m00;
    m->m01 = m0->m01 + m1->m01;
    m->m02 = m0->m02 + m1->m02;
    m->m03 = 0.0f;
    m->m10 = m0->m10 + m1->m10;
    m->m11 = m0->m11 + m1->m11;
    m->m12 = m0->m12 + m1->m12;
    m->m13 = 0.0f;
    m->m20 = m0->m20 + m1->m20;
    m->m21 = m0->m21 + m1->m21;
    m->m22 = m0->m22 + m1->m22;
    m->m23 = 0.0f;
    m->m30 = 0.0f;
    m->m31 = 0.0f;
    m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065f570
void NuMtxSubR(NUMTX *m, NUMTX *m0, NUMTX *m1) {
    m->m00 = m0->m00 - m1->m00;
    m->m01 = m0->m01 - m1->m01;
    m->m02 = m0->m02 - m1->m02;
    m->m03 = 0.0f;
    m->m10 = m0->m10 - m1->m10;
    m->m11 = m0->m11 - m1->m11;
    m->m12 = m0->m12 - m1->m12;
    m->m13 = 0.0f;
    m->m20 = m0->m20 - m1->m20;
    m->m21 = m0->m21 - m1->m21;
    m->m22 = m0->m22 - m1->m22;
    m->m23 = 0.0f;
    m->m30 = 0.0f;
    m->m31 = 0.0f;
    m->m32 = 0.0f;
    m->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065f5f0
void NuMtxSkewSymmetric(NUMTX *m, NUVEC *v) {
    m->m00 = 0.0;
    m->m01 = -v->z;
    m->m02 = v->y;
    m->m03 = 0.0;
    m->m10 = v->z;
    m->m11 = 0.0;
    m->m12 = -v->x;
    m->m13 = 0.0;
    m->m20 = -v->y;
    m->m21 = v->x;
    m->m22 = 0.0;
    m->m23 = 0.0;
    m->m30 = 0.0;
    m->m31 = 0.0;
    m->m32 = 0.0;
    m->m33 = 1.0;
}

// FUNCTION: LEGOINDY 0x0065f650
void NuMtxOrth(NUMTX *m) {
    f32 magnitude;

    magnitude = 1.0f / NuFsqrt(m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02);
    m->m00 = m->m00 * magnitude;
    m->m01 = m->m01 * magnitude;
    m->m02 = m->m02 * magnitude;

    magnitude = 1.0f / NuFsqrt(m->m10 * m->m10 + m->m11 * m->m11 + m->m12 * m->m12);
    m->m10 = m->m10 * magnitude;
    m->m11 = m->m11 * magnitude;
    m->m12 = m->m12 * magnitude;

    m->m20 = (m->m01 * m->m12) - (m->m02 * m->m11);
    m->m21 = (m->m02 * m->m10) - (m->m00 * m->m12);
    m->m22 = (m->m00 * m->m11) - (m->m01 * m->m10);
    m->m10 = m->m21 * m->m02 - m->m22 * m->m01;
    m->m11 = m->m22 * m->m00 - m->m20 * m->m02;
    m->m12 = m->m20 * m->m01 - m->m21 * m->m00;
}

// FUNCTION: LEGOINDY 0x0065f790
void NuMtxGetXAxis(NUMTX *m, NUVEC *x) {
    x->x = m->m00;
    x->y = m->m01;
    x->z = m->m02;
}

// FUNCTION: LEGOINDY 0x0065f7b0
void NuMtxGetYAxis(NUMTX *m, NUVEC *y) {
    y->x = m->m10;
    y->y = m->m11;
    y->z = m->m12;
}

// FUNCTION: LEGOINDY 0x0065f7d0
void NuMtxGetZAxis(NUMTX *m, NUVEC *z) {
    z->x = m->m20;
    z->y = m->m21;
    z->z = m->m22;
}

// FUNCTION: LEGOINDY 0x0065f7f0
void NuMtxGetTranslation(NUMTX *m, NUVEC *translation) {
    translation->x = m->m30;
    translation->y = m->m31;
    translation->z = m->m32;
}

// FUNCTION: LEGOINDY 0x00668220
void NuVec4ToNuHalfVec4(NUVEC4 *v, NUHALFVEC4 *out) {
    out->x = FUN_00660710(v->x);
    out->y = FUN_00660710(v->y);
    out->z = FUN_00660710(v->z);
    out->w = FUN_00660710(v->w);
}

// FUNCTION: LEGOINDY 0x00668270
void NuHalfVec4ToNuVec4(NUHALFVEC4 *v, NUVEC4 *out) {
    out->x = NuHalfToFloat(v->x);
    out->y = NuHalfToFloat(v->y);
    out->z = NuHalfToFloat(v->z);
    out->w = NuHalfToFloat(v->w);
}

i32 NuAtan2D(f32 dx, f32 dy);

f32 NuSinApprox(i32 angle);

static __inline void NuMtxRotateAng_6683a0(NUANG angle, f32 x, f32 z, f32 *rx, f32 *rz) {
    f32 sine = NuSinApprox(angle);
    f32 cosine = NuSinApprox(angle + 0x4000);
    *rx = x * cosine - z * sine;
    *rz = x * sine + z * cosine;
}

// from lb1 nu2api/numath/numaths_unk.cpp
// FUNCTION: LEGOINDY 0x006683a0
void NuMtxVecToEulerXYZ(NUVEC *XVec, NUVEC *ZVec, NUANG *x, NUANG *y, NUANG *z) {
    NUVEC XVec2;
    NUVEC ZVec2;
    *z = NuAtan2D(XVec->y, XVec->x);
    NuMtxRotateAng_6683a0(-*z, XVec->x, XVec->y, &XVec2.x, &XVec2.y);
    XVec2.z = XVec->z;
    NuMtxRotateAng_6683a0(-*z, ZVec->x, ZVec->y, &ZVec2.x, &ZVec2.y);
    ZVec2.z = ZVec->z;
    *y = -NuAtan2D(XVec2.z, XVec2.x);
    NuMtxRotateAng_6683a0(*y, ZVec2.x, ZVec2.z, &ZVec2.x, &ZVec2.z);
    *x = -NuAtan2D(ZVec2.y, ZVec2.z);
}

// FUNCTION: LEGOINDY 0x006684c0
void NuMtxGetEulerXYZ(NUMTX *matrix, NUANG *x, NUANG *y, NUANG *z) {
    NUVEC x_vector;
    NUVEC z_vector;
    x_vector.x = matrix->m00;
    x_vector.y = matrix->m01;
    x_vector.z = matrix->m02;
    z_vector.x = matrix->m20;
    z_vector.y = matrix->m21;
    z_vector.z = matrix->m22;
    NuMtxVecToEulerXYZ(&x_vector, &z_vector, x, y, z);
}

// FUNCTION: LEGOINDY 0x0065f870
f32 NuMtxDet3(NUMTX *m) {
    return m->m00 * (m->m11 * m->m22 - m->m12 * m->m21) - m->m01 * (m->m10 * m->m22 - m->m12 * m->m20) +
           m->m02 * (m->m10 * m->m21 - m->m11 * m->m20);
}

// FUNCTION: LEGOINDY 0x0065f8c0
i32 NuMtxCompare(NUMTX *a, NUMTX *b) {
    i32 i;
    f32 *aa = &a->m00;
    f32 *bb = &b->m00;

    for (i = 0; i < 16; i++) {
        if (*aa < *bb) {
            return -1;
        }
        if (*aa > *bb) {
            return 1;
        }
        aa += 1;
        bb += 1;
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x0065f910
f32 NuMtxSSE(NUMTX *a, NUMTX *b) {
    f32 sse;

    sse = (a->m00 - b->m00) * (a->m00 - b->m00);
    sse += (a->m01 - b->m01) * (a->m01 - b->m01);
    sse += (a->m02 - b->m02) * (a->m02 - b->m02);
    sse += (a->m03 - b->m03) * (a->m03 - b->m03);
    sse += (a->m10 - b->m10) * (a->m10 - b->m10);
    sse += (a->m11 - b->m11) * (a->m11 - b->m11);
    sse += (a->m12 - b->m12) * (a->m12 - b->m12);
    sse += (a->m13 - b->m13) * (a->m13 - b->m13);
    sse += (a->m20 - b->m20) * (a->m20 - b->m20);
    sse += (a->m21 - b->m21) * (a->m21 - b->m21);
    sse += (a->m22 - b->m22) * (a->m22 - b->m22);
    sse += (a->m23 - b->m23) * (a->m23 - b->m23);
    sse += (a->m30 - b->m30) * (a->m30 - b->m30);
    sse += (a->m31 - b->m31) * (a->m31 - b->m31);
    sse += (a->m32 - b->m32) * (a->m32 - b->m32);
    sse += (a->m33 - b->m33) * (a->m33 - b->m33);

    return sse;
}

// FUNCTION: LEGOINDY 0x0065faa0
void NuMtxTruncate24Bit(NUMTX *out, NUMTX *input) {
    union {
        f32 value;
        u32 bits;
    } packed;

    memcpy(&packed.bits, &input->m00, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m00, &packed.bits, sizeof(out->m00));
    memcpy(&packed.bits, &input->m01, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m01, &packed.bits, sizeof(out->m01));
    memcpy(&packed.bits, &input->m02, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m02, &packed.bits, sizeof(out->m02));
    memcpy(&packed.bits, &input->m03, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m03, &packed.bits, sizeof(out->m03));
    memcpy(&packed.bits, &input->m10, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m10, &packed.bits, sizeof(out->m10));
    memcpy(&packed.bits, &input->m11, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m11, &packed.bits, sizeof(out->m11));
    memcpy(&packed.bits, &input->m12, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m12, &packed.bits, sizeof(out->m12));
    memcpy(&packed.bits, &input->m13, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m13, &packed.bits, sizeof(out->m13));
    memcpy(&packed.bits, &input->m20, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m20, &packed.bits, sizeof(out->m20));
    memcpy(&packed.bits, &input->m21, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m21, &packed.bits, sizeof(out->m21));
    memcpy(&packed.bits, &input->m22, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m22, &packed.bits, sizeof(out->m22));
    memcpy(&packed.bits, &input->m23, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m23, &packed.bits, sizeof(out->m23));
    memcpy(&packed.bits, &input->m30, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m30, &packed.bits, sizeof(out->m30));
    memcpy(&packed.bits, &input->m31, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m31, &packed.bits, sizeof(out->m31));
    memcpy(&packed.bits, &input->m32, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m32, &packed.bits, sizeof(out->m32));
    memcpy(&packed.bits, &input->m33, sizeof(packed.bits));
    packed.bits &= 0xffffff00u;
    memcpy(&out->m33, &packed.bits, sizeof(out->m33));
}

// FUNCTION: LEGOINDY 0x0065fb70
void NuMtx24BitCorrection(NUMTX *correction, NUMTX *matrix) {
    f32 best_error = 3.402823466e38f;
    i32 element;
    i32 pass;
    f32 step = 1.0f;
    NUMTX truncated;
    NUMTX product;
    NuMtxTruncate24Bit(&truncated, matrix);
    *correction = NuMtxSetIdentityTemplate;
    for (pass = 0; pass < 100; ++pass) {
        for (element = 0; element < 16; ++element) {
            f32 previous;
            f32 error;
            f32 *value;
            if (element % 4 == 3) {
                continue;
            }
            value = &correction->m00 + element;
            previous = *value;
            *value += step;
            ((u8 *)value)[0] = 0;
            NuMtxMulH(&product, correction, &truncated);
            error = NuMtxSSE(&product, matrix);
            if (error >= best_error) {
                *value = previous;
            } else {
                best_error = error;
            }
            previous = *value;
            *value -= step;
            ((u8 *)value)[0] = 0;
            NuMtxMulH(&product, correction, &truncated);
            error = NuMtxSSE(&product, matrix);
            if (error >= best_error) {
                *value = previous;
            } else {
                best_error = error;
            }
        }
        step *= 0.9f;
    }
}

// FUNCTION: LEGOINDY 0x0065fcb0
void NuMtxLookAtD3D(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
    NUVEC ax;
    NUVEC ay;
    NUVEC az;

    NuVecSub(&az, center, eye);
    NuVecNorm(&az, &az);
    NuVecCross(&ax, up, &az);
    NuVecNorm(&ax, &ax);
    NuVecCross(&ay, &az, &ax);
    NuVecNorm(&ay, &ay);

    mtx->m00 = ax.x;
    mtx->m01 = ay.x;
    mtx->m02 = az.x;
    mtx->m03 = 0.0f;
    mtx->m10 = ax.y;
    mtx->m11 = ay.y;
    mtx->m12 = az.y;
    mtx->m13 = 0.0f;
    mtx->m20 = ax.z;
    mtx->m21 = ay.z;
    mtx->m22 = az.z;
    mtx->m23 = 0.0f;
    mtx->m30 = (-eye->x * ax.x - eye->y * ax.y) - eye->z * ax.z;
    mtx->m31 = (-eye->x * ay.x - eye->y * ay.y) - eye->z * ay.z;
    mtx->m32 = (-eye->x * az.x - eye->y * az.y) - eye->z * az.z;
    mtx->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x0065fe40
void NuMtxLookAtInverseD3D(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
    NUVEC ax;
    NUVEC ay;
    NUVEC az;

    NuVecSub(&az, center, eye);
    NuVecNorm(&az, &az);
    NuVecCross(&ax, up, &az);
    NuVecNorm(&ax, &ax);
    NuVecCross(&ay, &az, &ax);
    NuVecNorm(&ay, &ay);

    mtx->m00 = ax.x;
    mtx->m01 = ax.y;
    mtx->m02 = ax.z;
    mtx->m03 = 0.0f;
    mtx->m10 = ay.x;
    mtx->m11 = ay.y;
    mtx->m12 = ay.z;
    mtx->m13 = 0.0f;
    mtx->m20 = az.x;
    mtx->m21 = az.y;
    mtx->m22 = az.z;
    mtx->m23 = 0.0f;
    mtx->m30 = eye->x;
    mtx->m31 = eye->y;
    mtx->m32 = eye->z;
    mtx->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x00660190
void NuMtxSetFrustumD3D(NUMTX *matrix, f32 left, f32 right, f32 bottom, f32 top, f32 z_near, f32 z_far) {
    matrix->m00 = 2.0f * z_near / (right - left);
    matrix->m01 = 0.0f;
    matrix->m02 = 0.0f;
    matrix->m03 = 0.0f;
    matrix->m10 = 0.0f;
    matrix->m11 = 2.0f * z_near / (top - bottom);
    matrix->m12 = 0.0f;
    matrix->m13 = 0.0f;
    matrix->m20 = (right + left) / (left - right);
    matrix->m21 = (top + bottom) / (bottom - top);
    matrix->m22 = z_far / (z_far - z_near);
    matrix->m23 = 1.0f;
    matrix->m30 = 0.0f;
    matrix->m31 = 0.0f;
    matrix->m32 = (-z_far * z_near) / (z_far - z_near);
    matrix->m33 = 0.0f;
}

// FUNCTION: LEGOINDY 0x00660230
void NuMtxSetFrustumBlend(NUMTX *matrix, f32 left, f32 right, f32 bottom, f32 top, f32 z_near, f32 z_far) {
    matrix->m00 = 2.0f * z_near / (right - left);
    matrix->m01 = 0.0f;
    matrix->m02 = 0.0f;
    matrix->m03 = 0.0f;
    matrix->m10 = 0.0f;
    matrix->m11 = 2.0f * z_near / (top - bottom);
    matrix->m12 = 0.0f;
    matrix->m13 = 0.0f;
    matrix->m20 = (right + left) / (left - right);
    matrix->m21 = (top + bottom) / (bottom - top);
    matrix->m22 = (z_far + z_near) / (z_far - z_near);
    matrix->m23 = 1.0f;
    matrix->m30 = 0.0f;
    matrix->m31 = 0.0f;
    matrix->m32 = (z_far * -2.0f * z_near) / (z_far - z_near);
    matrix->m33 = 0.0f;
}

// FUNCTION: LEGOINDY 0x00660370
void NuMtxSetOrthoBlend(NUMTX *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f) {
    mtx->m00 = 2.0f / (r - l);
    mtx->m01 = 0.0f;
    mtx->m02 = 0.0f;
    mtx->m03 = 0.0f;
    mtx->m10 = 0.0f;
    mtx->m11 = 2.0f / (t - b);
    mtx->m12 = 0.0f;
    mtx->m13 = 0.0f;
    mtx->m20 = 0.0f;
    mtx->m21 = 0.0f;
    mtx->m22 = 2.0f / (f - n);
    mtx->m23 = 0.0f;
    mtx->m30 = (r + l) / (l - r);
    mtx->m31 = (t + b) / (b - t);
    mtx->m32 = (f + n) / (n - f);
    mtx->m33 = 1.0f;
}

// FUNCTION: LEGOINDY 0x00660410
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom, f32 *top, f32 *z_near_out, f32 *z_far_out) {
    f32 q = matrix->m22;
    f32 z_near = -matrix->m32 / q;

    if (z_far_out != NULL) {
        *z_far_out = (q * z_near) / (q - 1.0f);
    }
    if (left != NULL) {
        *left = ((-1.0f - matrix->m20) * z_near) / matrix->m00;
    }
    if (right != NULL) {
        *right = ((1.0f - matrix->m20) * z_near) / matrix->m00;
    }
    if (bottom != NULL) {
        *bottom = ((-1.0f - matrix->m21) * z_near) / matrix->m11;
    }
    if (top != NULL) {
        *top = ((1.0f - matrix->m21) * z_near) / matrix->m11;
    }
    if (z_near_out != NULL) {
        *z_near_out = z_near;
    }
}

// FUNCTION: LEGOINDY 0x006604c0
void NuMtxGetFrustumBlend(NUMTX *mtx, f32 *l, f32 *r, f32 *b, f32 *t, f32 *n, f32 *f) {
    f32 Q = (mtx->m22 + 1.0f) * 0.5f;
    f32 zNear = -(mtx->m32 * 0.5f) / Q;

    if (f != NULL) {
        *f = (Q * zNear) / (Q - 1.0f);
    }
    if (l != NULL) {
        *l = ((-1.0f - mtx->m20) * zNear) / mtx->m00;
    }
    if (r != NULL) {
        *r = ((1.0f - mtx->m20) * zNear) / mtx->m00;
    }
    if (b != NULL) {
        *b = ((-1.0f - mtx->m21) * zNear) / mtx->m11;
    }
    if (t != NULL) {
        *t = ((1.0f - mtx->m21) * zNear) / mtx->m11;
    }
    if (n != NULL) {
        *n = zNear;
    }
}

// FUNCTION: LEGOINDY 0x00660580
extern "C" f32 NuFnabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f | 0x80000000;
    return rv;
}

// FUNCTION: LEGOINDY 0x006605a0
extern "C" f32 NuFneg(f32 v) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&v ^ 0x80000000;
    return rv;
}

// FUNCTION: LEGOINDY 0x006605c0
f32 NuFsign(f32 value) {
    if (*(u32 *)&value & 0x80000000) {
        value = -1.0f;
    } else {
        value = 1.0f;
    }
    return value;
}

// FUNCTION: LEGOINDY 0x006605f0
extern "C" i32 NuEquiv(f32 a, f32 b) {
    return NumathIncludesFabs(a - b) < fetol;
}

// FUNCTION: LEGOINDY 0x00660630
extern "C" void NuEquivTollerance(f32 tolerance) {
    fetol = tolerance;
}

// FUNCTION: LEGOINDY 0x006606e0
f32 NuFmod(f32 a, f32 b) {
    return a - (i32)(a / b) * b;
}

// FUNCTION: LEGOINDY 0x00668520
extern "C" void NuEulerXYZFromQuat(NUANG *x, NUANG *y, NUANG *z, NUQUAT *input) {
    NUQUAT q = *input;
    f32 sin_y = -2.0f * (q.x * q.z - q.w * q.y);
    if (sin_y < -1.0f) {
        sin_y = -1.0f;
    }
    if (sin_y > 1.0f) {
        sin_y = 1.0f;
    }

    *y = NuASin(sin_y);
    *x = NuAtan2D(2.0f * (q.y * q.z + q.w * q.x), q.w * q.w - q.x * q.x - q.y * q.y + q.z * q.z);
    *z = NuAtan2D(2.0f * (q.x * q.y + q.w * q.z), q.w * q.w + q.x * q.x - q.y * q.y - q.z * q.z);
}

// FUNCTION: LEGOINDY 0x00660a20
void NuMtxToQuat(NUMTX *m, NUQUAT *out) {
    NuMtxIndexedView *indexed = (NuMtxIndexedView *)m;
    i32 next[3];
    f32 q[4];
    f32 s;
    f32 trace;
    i32 i;
    i32 j;
    i32 k;

    next[0] = 1;
    next[1] = 2;
    next[2] = 0;
    trace = m->m00 + m->m11 + m->m22;

    if (trace > 0.0f) {
        s = NuFsqrt(trace + 1.0f);
        out->w = s * 0.5f;
        s = 0.5f / s;
        out->x = (m->m12 - m->m21) * s;
        out->y = (m->m20 - m->m02) * s;
        out->z = (m->m01 - m->m10) * s;
    } else {
        i = 0;
        if (m->m11 > m->m00) {
            i = 1;
        }
        if (m->m22 > indexed->elements[i][i]) {
            i = 2;
        }
        j = next[i];
        k = next[j];
        s = NuFsqrt((indexed->elements[i][i] - (indexed->elements[j][j] + indexed->elements[k][k])) + 1.0f);
        q[i] = s * 0.5f;
        if (s != 0.0f) {
            s = 0.5f / s;
        }
        q[3] = (indexed->elements[j][k] - indexed->elements[k][j]) * s;
        q[j] = (indexed->elements[i][j] + indexed->elements[j][i]) * s;
        q[k] = (indexed->elements[i][k] + indexed->elements[k][i]) * s;
        out->x = q[0];
        out->y = q[1];
        out->z = q[2];
        out->w = q[3];
    }
}

// FUNCTION: LEGOINDY 0x00660d70
void NuQuatToMtx(NUQUAT *quat, NUMTX *out) {
    f32 w_sq;
    f32 x_sq;
    f32 y_sq;
    f32 z_sq;
    f32 xy_times_2;
    f32 xz_times_2;
    f32 xw_times_2;
    f32 yz_times_2;
    f32 yw_times_2;
    f32 zw_times_2;

    w_sq = quat->w * quat->w;
    x_sq = quat->x * quat->x;
    y_sq = quat->y * quat->y;
    z_sq = quat->z * quat->z;

    xy_times_2 = (quat->x * quat->y) * 2.0;
    xz_times_2 = (quat->x * quat->z) * 2.0;
    xw_times_2 = (quat->x * quat->w) * 2.0;
    yz_times_2 = (quat->y * quat->z) * 2.0;
    yw_times_2 = (quat->y * quat->w) * 2.0;
    zw_times_2 = (quat->z * quat->w) * 2.0;

    out->m00 = w_sq + x_sq - y_sq - z_sq;
    out->m10 = xy_times_2 - zw_times_2;
    out->m20 = xz_times_2 + yw_times_2;
    out->m30 = 0.0f;

    out->m01 = xy_times_2 + zw_times_2;
    out->m11 = w_sq - x_sq + y_sq - z_sq;
    out->m21 = yz_times_2 - xw_times_2;
    out->m31 = 0.0f;

    out->m02 = xz_times_2 - yw_times_2;
    out->m12 = yz_times_2 + xw_times_2;
    out->m22 = w_sq - x_sq - y_sq + z_sq;
    out->m32 = 0.0f;

    out->m03 = 0.0f;
    out->m13 = 0.0f;
    out->m23 = 0.0f;
    out->m33 = 1.0;
}

// FUNCTION: LEGOINDY 0x00660e90
extern "C" void NuQuatAdd(NUQUAT *out, NUQUAT *q0, NUQUAT *q1) {
    out->w = q0->w + q1->w;
    out->x = q0->x + q1->x;
    out->y = q0->y + q1->y;
    out->z = q0->z + q1->z;
}

// FUNCTION: LEGOINDY 0x00660ec0
extern "C" void NuQuatSub(NUQUAT *out, NUQUAT *q0, NUQUAT *q1) {
    out->w = q0->w - q1->w;
    out->x = q0->x - q1->x;
    out->y = q0->y - q1->y;
    out->z = q0->z - q1->z;
}

// FUNCTION: LEGOINDY 0x00660ef0
void NuQuatMul(NUQUAT *out, NUQUAT *q0, NUQUAT *q1) {
    NUQUAT result;
    result.w = (q1->w * q0->w) - (q1->x * q0->x) - (q1->y * q0->y) - (q1->z * q0->z);
    result.x = q1->w * q0->x + q1->x * q0->w + q1->y * q0->z - q1->z * q0->y;
    result.y = q1->w * q0->y + q1->y * q0->w + q1->z * q0->x - q1->x * q0->z;
    out->z = q1->w * q0->z + q1->z * q0->w + q1->x * q0->y - q1->y * q0->x;
    out->x = result.x;
    out->y = result.y;
    out->w = result.w;
}

// FUNCTION: LEGOINDY 0x00660fa0
extern "C" void NuQuatInv(NUQUAT *out, NUQUAT *quat) {
    f32 recip_sq;

    recip_sq = 1.0f / (quat->w * quat->w + quat->x * quat->x + quat->y * quat->y + quat->z * quat->z);

    out->w = quat->w * recip_sq;
    out->x = -quat->x * recip_sq;
    out->y = -quat->y * recip_sq;
    out->z = -quat->z * recip_sq;
}

// FUNCTION: LEGOINDY 0x00661000
void NuQuatNormalise(NUQUAT *out, NUQUAT *q) {
    f32 magnitude_squared = q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z;
    if (magnitude_squared > 0.0f) {
        f32 inverse_magnitude = NumathIncludesFdiv(1.0, NuFsqrt(magnitude_squared));
        out->w = q->w * inverse_magnitude;
        out->x = q->x * inverse_magnitude;
        out->y = q->y * inverse_magnitude;
        out->z = q->z * inverse_magnitude;
    } else {
        *out = *q;
    }
}

// FUNCTION: LEGOINDY 0x006610b0
extern "C" f32 NuQuatMagnitude(NUQUAT *q) {
    return q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z;
}

// FUNCTION: LEGOINDY 0x006610e0
void NuQuatHarmonize(NUQUAT *a, NUQUAT *b) {
    f32 dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;

    if (dot < 0.0f) {
        b->x = -b->x;
        b->y = -b->y;
        b->z = -b->z;
        b->w = -b->w;
    }
}

// FUNCTION: LEGOINDY 0x00661140
void NuQuatLerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
    out->x = (to->x - from->x) * t + from->x;
    out->y = (to->y - from->y) * t + from->y;
    out->z = (to->z - from->z) * t + from->z;
    out->w = (to->w - from->w) * t + from->w;
}

// FUNCTION: LEGOINDY 0x00661190
f32 NuCubicInterpolation(f32 m, f32 y0, f32 y1, f32 y2, f32 t) {
    f32 a;
    f32 b;
    f32 c;
    f32 t2;
    f32 t3;

    a = (-m / 6.0) + (y0 / 2.0) + (-y1 / 2.0) + (y2 / 6.0);
    b = (m / 2.0) + (-y0) + (y1 / 2.0);
    c = (-m / 3.0) + (-y0 / 2.0) + y1 + (-y2 / 6.0);
    t2 = t * t;
    t3 = t2 * t;
    return a * t3 + b * t2 + c * t + y0;
}

// FUNCTION: LEGOINDY 0x00661250
void NuQuatCubicInt(NUQUAT *out, NUQUAT *m, NUQUAT *a, NUQUAT *b, NUQUAT *c, f32 t) {
    NuQuatHarmonize(m, a);
    NuQuatHarmonize(a, b);
    NuQuatHarmonize(b, c);

    out->x = NuCubicInterpolation(m->x, a->x, b->x, c->x, t);
    out->y = NuCubicInterpolation(m->y, a->y, b->y, c->y, t);
    out->z = NuCubicInterpolation(m->z, a->z, b->z, c->z, t);
    out->w = NuCubicInterpolation(m->w, a->w, b->w, c->w, t);
}

// FUNCTION: LEGOINDY 0x00661330
f32 NuHermiteInterpolation(f32 m, f32 y0, f32 y1, f32 y2, f32 t) {
    f32 m0;
    f32 m1;
    f32 t_sq;
    f32 t_cb;
    f32 h0;
    f32 h1;
    f32 h2;
    f32 h3;

    m0 = (y1 - m) / 2.0;
    m1 = (y2 - y0) / 2.0;

    t_sq = t * t;
    t_cb = t * t_sq;

    h0 = 2.0 * t_cb - 3.0 * t_sq + 1.0;
    h1 = t_cb - 2.0 * t_sq + t;
    h2 = (t_cb * -2.0) + (t_sq * 3.0);
    h3 = t_cb - t_sq;

    return h0 * y0 + h1 * m0 + h2 * y1 + h3 * m1;
}

// FUNCTION: LEGOINDY 0x006613f0
void NuQuatHermiteInt(NUQUAT *out, NUQUAT *m, NUQUAT *q0, NUQUAT *q1, NUQUAT *q2, f32 t) {
    NuQuatHarmonize(m, q0);
    NuQuatHarmonize(q0, q1);
    NuQuatHarmonize(q1, q2);

    out->x = NuHermiteInterpolation(m->x, q0->x, q1->x, q2->x, t);
    out->y = NuHermiteInterpolation(m->y, q0->y, q1->y, q2->y, t);
    out->z = NuHermiteInterpolation(m->z, q0->z, q1->z, q2->z, t);
    out->w = NuHermiteInterpolation(m->w, q0->w, q1->w, q2->w, t);
}

// FUNCTION: LEGOINDY 0x006616b0
extern "C" void NuQuatBlend(NUQUAT *out, NUQUAT *q0, NUQUAT *q1, f32 blendA, f32 blendB) {
    out->x = q0->x * blendA + q1->x * blendB;
    out->y = q0->y * blendA + q1->y * blendB;
    out->z = q0->z * blendA + q1->z * blendB;
    out->w = q0->w * blendA + q1->w * blendB;
}

// FUNCTION: LEGOINDY 0x00661710
void NuQuatSlerpFast(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
    f32 dot = from->x * to->x + from->y * to->y + from->z * to->z + from->w * to->w;
    NUQUAT negative;
    NUQUAT *target;
    if (dot < 0.0f) {
        dot = -dot;
        target = &negative;
        target->x = -to->x;
        target->y = -to->y;
        target->z = -to->z;
        target->w = -to->w;
    } else {
        target = to;
    }
    if (dot > 0.8500000238418579) {
        f32 inverse_t = 1.0f - t;
        out->x = from->x * inverse_t + target->x * t;
        out->y = from->y * inverse_t + target->y * t;
        out->z = from->z * inverse_t + target->z * t;
        out->w = from->w * inverse_t + target->w * t;
        NuQuatNormalise(out, out);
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
        dot = dot < 0.9950000047683716 ? dot : 0.995f;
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
        out->x = from->x * from_factor + target->x * to_factor;
        out->y = from->y * from_factor + target->y * to_factor;
        out->z = from->z * from_factor + target->z * to_factor;
        out->w = from->w * from_factor + target->w * to_factor;
    }
}

// FUNCTION: LEGOINDY 0x006619b0
extern "C" f32 NuQuatDot(NUQUAT *q0, NUQUAT *q1) {
    return q0->x * q1->x + q0->y * q1->y + q0->z * q1->z + q0->w * q1->w;
}

// FUNCTION: LEGOINDY 0x006619e0
extern "C" void NuQuatNeg2(NUQUAT *out, NUQUAT *in) {
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
    out->w = -in->w;
}

extern "C" {}

// from lb1 nu2api/numath/nuvec_unk.cpp
extern NUMTX vumtx_identity;

struct NuVec4Sse {
    __m128 v;
};

static void NuVec4SseNegate(NuVec4Sse *out, NuVec4Sse *src) {
    out->v = _mm_sub_ps(_mm_setzero_ps(), src->v);
}

static f32 NuVec4SseDot(NuVec4Sse *o, NuVec4Sse *self) {
    __m128 m = _mm_mul_ps(o->v, self->v);
    __m128 s = _mm_add_ps(_mm_shuffle_ps(m, m, 0x4e), m);
    s = _mm_add_ss(_mm_shuffle_ps(s, s, 0xb1), s);
    return s.m128_f32[0];
}

static NUQUAT Unk_0065b9a0(const __m128 *left, const __m128 *right, f32 left_scale, f32 right_scale) {
    __declspec(align(16)) NUQUAT result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_mul_ps(_mm_load1_ps(&left_scale), *left), _mm_mul_ps(_mm_load1_ps(&right_scale), *right)));
    return result;
}

static void NuVec4SseNormalise(NuVec4Sse *out, NuVec4Sse *src) {
    __m128 a = src->v;
    __m128 sq = _mm_mul_ps(a, a);
    __m128 s = _mm_add_ps(sq, _mm_shuffle_ps(sq, sq, 0x4e));
    s = _mm_add_ps(s, _mm_shuffle_ps(s, s, 0xb1));
    __m128 r = _mm_div_ss(*(__m128 *)&vumtx_identity, _mm_sqrt_ss(s));
    out->v = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), a);
}

static inline void NuVec4SseLerpTo(NuVec4Sse *out, const __m128 *left, const __m128 *right, f32 factor) {
    out->v = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(*right, *left), _mm_set1_ps(factor)), *left);
}

// FUNCTION: LEGOINDY 0x00661a10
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

// FUNCTION: LEGOINDY 0x00661c80
void NuPlnEqn(NUPLANE *out, NUVEC *pnt0, NUVEC *pnt1, NUVEC *pnt2) {
    NUVEC *pln;
    NUVEC v1_minus_0;
    NUVEC v2_minus_0;
    NUVEC normal;

    pln = &out->normal;

    v1_minus_0.x = pnt1->x - pnt0->x;
    v1_minus_0.y = pnt1->y - pnt0->y;
    v1_minus_0.z = pnt1->z - pnt0->z;
    v2_minus_0.x = pnt2->x - pnt0->x;
    v2_minus_0.y = pnt2->y - pnt0->y;
    v2_minus_0.z = pnt2->z - pnt0->z;

    normal.x = v1_minus_0.y * v2_minus_0.z - v1_minus_0.z * v2_minus_0.y;
    normal.y = v1_minus_0.z * v2_minus_0.x - v1_minus_0.x * v2_minus_0.z;
    normal.z = v1_minus_0.x * v2_minus_0.y - v1_minus_0.y * v2_minus_0.x;

    NuVecNorm(pln, &normal);

    out->d = -(out->a * pnt0->x + out->b * pnt0->y + out->c * pnt0->z);
}

// FUNCTION: LEGOINDY 0x00661d50
extern "C" void NuPlnEqnPn(NUPLANE *out, NUVEC *point, NUVEC *normal) {
    out->a = normal->x;
    out->b = normal->y;
    out->c = normal->z;
    out->d = -(out->a * point->x + out->b * point->y + out->c * point->z);
}

// FUNCTION: LEGOINDY 0x00661d90
extern "C" f32 NuPlnDist(NUPLANE *plane, NUVEC *point) {
    f32 distance = NuVecDot(point, &plane->normal) + plane->d;
    return distance;
}

// FUNCTION: LEGOINDY 0x00661dc0
f32 NuPlnDist2(NUPLANE *plane, NUVEC *a, NUVEC *b) {
    f32 da = NuVecDot(a, &plane->normal) + plane->d;
    f32 db = NuVecDot(b, &plane->normal) + plane->d;
    if (da < 0.0f && db < 0.0f) {
        return da > db ? da : db;
    }
    if (da > 0.0f && db > 0.0f) {
        return da < db ? da : db;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00661e90
i32 NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out) {
    f32 dot_sp;
    f32 dot_ep;
    NUVEC dir;
    f32 inv_magnitude;
    i32 is_acute;

    dot_sp = NuVecDot(s, (NUVEC *)plane) + plane->d;
    dot_ep = NuVecDot(e, (NUVEC *)plane) + plane->d;

    if (NuFsign(dot_sp) != NuFsign(dot_ep)) {
        NuVecSub(&dir, e, s);

        inv_magnitude = -dot_sp / (dot_ep - dot_sp);
        NuVecScale(out, &dir, inv_magnitude);

        NuVecAdd(out, out, s);

        return 1;
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00661fd0
f32 NuPlnLine3(NUPLANE *plane, NUVEC *pnt, NUVEC *v, NUVEC *out) {
    NUVEC *pln;
    f32 dist;
    f32 dot;

    NuVecNorm(v, v);

    pln = &plane->normal;
    dot = v->x * pln->x + v->y * pln->y + v->z * pln->z;

    dist =
        ((plane->a * -plane->d - pnt->x) * pln->x + (plane->b * -plane->d - pnt->y) * pln->y + (plane->c * -plane->d - pnt->z) * pln->z) /
        dot;

    out->x = pnt->x + v->x * dist;
    out->y = pnt->y + v->y * dist;
    out->z = pnt->z + v->z * dist;

    return dist;
}

// FUNCTION: LEGOINDY 0x00668650
i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane) {
    union {
        f32 value;
        u32 bits;
    } magnitude;

    f32 abs_a;
    f32 abs_b;
    f32 abs_c;
    magnitude.value = plane->a;
    magnitude.bits &= 0x7fffffff;
    abs_a = magnitude.value;
    magnitude.value = plane->b;
    magnitude.bits &= 0x7fffffff;
    abs_b = magnitude.value;
    magnitude.value = plane->c;
    magnitude.bits &= 0x7fffffff;
    abs_c = magnitude.value;
    if (abs_a > abs_b) {
        if (abs_a > abs_c) {
            if (plane->a <= 0.0f) {
                return NuPtInPolyYZ(pnt, t0, t1, t2);
            }
            return NuPtInPolyZY(pnt, t0, t1, t2);
        }
        if (plane->c <= 0.0f) {
            return NuPtInPolyXY(pnt, t0, t1, t2);
        }
        return NuPtInPolyYX(pnt, t0, t1, t2);
    }
    if (abs_b > abs_c) {
        if (plane->b <= 0.0f) {
            return NuPtInPolyZX(pnt, t0, t1, t2);
        }
        return NuPtInPolyXZ(pnt, t0, t1, t2);
    }
    if (plane->c <= 0.0f) {
        return NuPtInPolyXY(pnt, t0, t1, t2);
    }
    return NuPtInPolyYX(pnt, t0, t1, t2);
}

// FUNCTION: LEGOINDY 0x00662070
i32 NuPtInPolyXY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
    if ((t1->x - t0->x) * (pnt->y - t1->y) - (pnt->x - t1->x) * (t1->y - t0->y) <= 0.0f &&
        (t2->x - t1->x) * (pnt->y - t2->y) - (pnt->x - t2->x) * (t2->y - t1->y) <= 0.0f &&
        (t0->x - t2->x) * (pnt->y - t0->y) - (pnt->x - t0->x) * (t0->y - t2->y) <= 0.0f) {
        if ((t0->x != t1->x || t0->y != t1->y) && (t0->x != t2->x || t0->y != t2->y) && (t1->x != t2->x || t1->y != t2->y)) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00662160
i32 NuPtInPolyYX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
    if ((t1->y - t0->y) * (pnt->x - t1->x) - ((pnt->y - t1->y) * (t1->x - t0->x)) <= 0.0f &&
        (t2->y - t1->y) * (pnt->x - t2->x) - (pnt->y - t2->y) * (t2->x - t1->x) <= 0.0f &&
        (t0->y - t2->y) * (pnt->x - t0->x) - (pnt->y - t0->y) * (t0->x - t2->x) <= 0.0f) {
        if ((t0->y != t1->y || t0->x != t1->x) && (t0->y != t2->y || t0->x != t2->x) && (t1->y != t2->y || t1->x != t2->x)) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00662250
i32 NuPtInPolyXZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
    if ((t1->x - t0->x) * (pnt->z - t1->z) - (pnt->x - t1->x) * (t1->z - t0->z) <= 0.0f &&
        (t2->x - t1->x) * (pnt->z - t2->z) - (pnt->x - t2->x) * (t2->z - t1->z) <= 0.0f &&
        (t0->x - t2->x) * (pnt->z - t0->z) - (pnt->x - t0->x) * (t0->z - t2->z) <= 0.0f) {
        if ((t0->x != t1->x || t0->z != t1->z) && (t0->x != t2->x || t0->z != t2->z) && (t1->x != t2->x || t1->z != t2->z)) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00662340
i32 NuPtInPolyZX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
    if ((t1->z - t0->z) * (pnt->x - t1->x) - ((pnt->z - t1->z) * (t1->x - t0->x)) <= 0.0f &&
        (t2->z - t1->z) * (pnt->x - t2->x) - (pnt->z - t2->z) * (t2->x - t1->x) <= 0.0f &&
        (t0->z - t2->z) * (pnt->x - t0->x) - (pnt->z - t0->z) * (t0->x - t2->x) <= 0.0f) {
        if ((t0->z != t1->z || t0->x != t1->x) && (t0->z != t2->z || t0->x != t2->x) && (t1->z != t2->z || t1->x != t2->x)) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00662430
i32 NuPtInPolyYZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
    if ((t1->y - t0->y) * (pnt->z - t1->z) - (pnt->y - t1->y) * (t1->z - t0->z) <= 0.0f &&
        (t2->y - t1->y) * (pnt->z - t2->z) - (pnt->y - t2->y) * (t2->z - t1->z) <= 0.0f &&
        (t0->y - t2->y) * (pnt->z - t0->z) - (pnt->y - t0->y) * (t0->z - t2->z) <= 0.0f) {
        if ((t0->y != t1->y || t0->z != t1->z) && (t0->y != t2->y || t0->z != t2->z) && (t1->y != t2->y || t1->z != t2->z)) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00662530
i32 NuPtInPolyZY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
    if ((t1->z - t0->z) * (pnt->y - t1->y) - ((pnt->z - t1->z) * (t1->y - t0->y)) <= 0.0f &&
        (t2->z - t1->z) * (pnt->y - t2->y) - (pnt->z - t2->z) * (t2->y - t1->y) <= 0.0f &&
        (t0->z - t2->z) * (pnt->y - t0->y) - (pnt->z - t0->z) * (t0->y - t2->y) <= 0.0f) {
        if ((t0->z != t1->z || t0->y != t1->y) && (t0->z != t2->z || t0->y != t2->y) && (t1->z != t2->z || t1->y != t2->y)) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: LEGOINDY 0x00662630
i32 NuPlnPlnIntersect(NUPLANE *first, NUPLANE *second, NUVEC *point, NUVEC *direction) {
    f32 cross_y = (first->c * second->a) - (first->a * second->c);
    f32 cross_z = first->a * second->b - first->b * second->a;
    NUVEC normal;
    normal.x = (first->b * second->c) - first->c * second->b;
    normal.y = cross_y;
    normal.z = cross_z;
    NuVecNorm(&normal, &normal);
    *direction = normal;
    normal.x = NumathIncludesFabs(normal.x);
    normal.y = NumathIncludesFabs(normal.y);
    normal.z = NumathIncludesFabs(normal.z);
    if (normal.z >= normal.x && normal.z >= normal.y) {
        if (NumathIncludesFabs(second->a) < 0.0001f) {
            point->y = (first->d * second->a / first->a - second->d) / (-second->a * first->b / first->a + second->b);
            point->x = (-first->d - first->b * point->y) / first->a;
            point->z = 0.0f;
        } else {
            point->y = (second->d * first->a / second->a - first->d) / (-first->a * second->b / second->a + first->b);
            point->x = (-second->d - second->b * point->y) / second->a;
            point->z = 0.0f;
        }
    } else if (normal.y >= normal.x && normal.y >= normal.z) {
        if (NumathIncludesFabs(second->a) < 0.0001f) {
            point->z = (first->d * second->a / first->a - second->d) / (-second->a * first->c / first->a + second->c);
            point->x = (-first->d - first->c * point->z) / first->a;
            point->y = 0.0f;
        } else {
            point->z = (second->d * first->a / second->a - first->d) / (-first->a * second->c / second->a + first->c);
            point->x = (-second->d - second->c * point->z) / second->a;
            point->y = 0.0f;
        }
    } else {
        if (NumathIncludesFabs(second->b) < 0.0001f) {
            point->z = (first->d * second->b / first->b - second->d) / (-second->b * first->c / first->b + second->c);
            point->y = (-first->d - first->c * point->z) / first->b;
            point->x = 0.0f;
        } else {
            point->z = (second->d * first->b / second->b - first->d) / (-first->b * second->c / second->b + first->c);
            point->y = (-second->d - second->c * point->z) / second->b;
            point->x = 0.0f;
        }
    }
    // The original evaluates this residual but returns zero on both paths.
    if (first->a * point->x + first->b * point->y + first->c * point->z + first->d > 0.0001f) {
        return 0;
    }
    return 0;
}

static inline void NuVecAddInline(NUVEC *out, NUVEC *a, NUVEC *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline f32 NuVecDotInline(NUVEC *a, NUVEC *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 NuFdivInline(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static inline void NuVecScaleInline(NUVEC *out, NUVEC *v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

// FUNCTION: LEGOINDY 0x006687f0
f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point, NUVEC *closest) {
    NUVEC s_to_e;
    f32 len;
    NUVEC pnt_to_s;
    f32 dot;
    f32 dist;

    NuVecSub(&s_to_e, end, start);
    len = NuVecMag(&s_to_e);

    NuVecScaleInline(&s_to_e, &s_to_e, NuFdivInline(1.0f, len));

    NuVecSub(&pnt_to_s, point, start);
    dot = NuVecDotInline(&s_to_e, &pnt_to_s);

    if (dot <= 0.0f) {
        s_to_e = *start;
    } else if (dot >= len) {
        s_to_e = *end;
    } else {
        NuVecScaleInline(&s_to_e, &s_to_e, dot);
        NuVecAddInline(&s_to_e, &s_to_e, start);
    }

    dist = NuVecDistSqr(&s_to_e, point, &pnt_to_s);

    if (closest != NULL) {
        *closest = s_to_e;
    }

    return dist;
}

// FUNCTION: LEGOINDY 0x006689b0
extern "C" f32 NuLineToPointDistSqr(NUVEC *start, NUVEC *end, NUVEC *point) {
    return NuLineToPointDistSqrEx(start, end, point, NULL);
}

// FUNCTION: LEGOINDY 0x006689d0
f32 NuInfiniteLineToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point, NUVEC *closest) {
    f32 length;
    f32 projection;
    f32 distance;
    NUVEC direction;
    NUVEC relative;
    NUVEC projected;
    NUVEC delta;
    NuVecSub(&direction, end, start);
    length = NuVecMag(&direction);
    NuVecScale(&direction, &direction, 1.0f / length);
    NuVecSub(&relative, point, start);
    projection = NuVecDot(&direction, &relative);
    NuVecScale(&projected, &direction, projection);
    NuVecAdd(&projected, &projected, start);
    distance = NuVecDistSqr(&projected, point, &delta);
    if (closest != NULL) {
        *closest = projected;
    }
    return distance;
}

// FUNCTION: LEGOINDY 0x00668b20
f32 NuInfiniteLineToPointDistSqr(NUVEC *start, NUVEC *end, NUVEC *point) {
    return NuInfiniteLineToPointDistSqrEx(start, end, point, NULL);
}

// FUNCTION: LEGOINDY 0x00668b40
extern "C" f32 NuLineToLineDist(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
    f32 distance;
    NUVEC offset;
    NUVEC first;
    NUVEC second;
    NUVEC between;
    NUVEC normal;
    NuVecSub(&offset, c, a);
    NuVecSub(&first, b, a);
    NuVecSub(&second, d, c);
    NuVecSub(&between, b, c);
    NuVecCross(&normal, &first, &second);
    distance = NuVecDot(&offset, &normal);
    distance /= NuVecMag(&normal);
    return distance;
}

// FUNCTION: LEGOINDY 0x00662930
i32 NuPointRelToBoundingBox(NUVEC *point, NUVEC *maximum, NUVEC *minimum) {
    i32 result = 0;
    if (point->x >= maximum->x) {
        result |= 1;
    } else if (point->x <= minimum->x) {
        result |= 8;
    }
    if (point->y >= maximum->y) {
        result |= 2;
    } else if (point->y <= minimum->y) {
        result |= 16;
    }
    if (point->z >= maximum->z) {
        result |= 4;
    } else if (point->z <= minimum->z) {
        result |= 32;
    }
    return result;
}

// FUNCTION: LEGOINDY 0x006629c0
void NuClipXPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane) {
    f32 delta;
    if (plane != NULL) {
        out->x = *plane;
    } else {
        out->x = 0.0f;
    }
    delta = out->x - point->x;
    out->y = point->y + (direction->y * delta) / direction->x;
    out->z = point->z + (direction->z * delta) / direction->x;
}

// FUNCTION: LEGOINDY 0x00662a10
void NuClipYPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane) {
    f32 delta;
    if (plane != NULL) {
        out->y = *plane;
    } else {
        out->y = 0.0f;
    }
    delta = out->y - point->y;
    out->x = point->x + (direction->x * delta) / direction->y;
    out->z = point->z + (direction->z * delta) / direction->y;
}

// FUNCTION: LEGOINDY 0x00662a60
void NuClipZPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane) {
    f32 delta;
    if (plane != NULL) {
        out->z = *plane;
    } else {
        out->z = 0.0f;
    }
    delta = out->z - point->z;
    out->x = point->x + (direction->x * delta) / direction->z;
    out->y = point->y + (direction->y * delta) / direction->z;
}

// FUNCTION: LEGOINDY 0x00662ab0
void NuRandSeed(u32 seed) {
    fseed = seed;
}

// FUNCTION: LEGOINDY 0x00662ac0
u32 NuRandGetSeed(void) {
    return fseed;
}

// FUNCTION: LEGOINDY 0x00662ad0
f32 NuRandFloatSeeded(u32 *seed) {
    union {
        u32 int_val;
        f32 float_val;
    } value;

    *seed = *seed * 0x019660d + 0x3c6ef35f;
    value.int_val = *seed & 0x07fffff | 0x3f800000;

    return value.float_val - 1.0f;
}

// FUNCTION: LEGOINDY 0x00662b10
f32 NuRandFloat(void) {
    return NuRandFloatSeeded(&fseed);
}

// FUNCTION: LEGOINDY 0x00662b50
u32 NuRandIntSeeded(u32 *seed) {
    *seed = *seed * 0x019660d + 0x3c6ef35f;

    return *seed;
}

// FUNCTION: LEGOINDY 0x00662b70
u32 NuRandInt(void) {
    return NuRandIntSeeded(&fseed);
}

// FUNCTION: LEGOINDY 0x00662b90
i32 NuWindRand(void) {
    NuWindQS = (NuWindQS * 0x24cd + 1) & 0xffff;
    return NuWindQS;
}

// FUNCTION: LEGOINDY 0x00662bb0
void NuRandSetSeed(NURAND *rand, i32 seed) {
    if (rand == NULL) {
        rand = &global_rand;
    }

    rand->value = seed;
}

// FUNCTION: LEGOINDY 0x00662bd0
i32 NuRand(NURAND *rand) {
    i32 value;

    if (rand != NULL) {
        if (rand->value == 0) {
            rand->value = 1;
        }
    } else {
        rand = &global_rand;
    }

    rand->value ^= 0x075bd924;

    value = rand->value / 0x1f31d;
    rand->value = (rand->value + value * -0x1f31d) * 0x41a7 + value * -0xb14;

    if (rand->value < 0) {
        rand->value += 0x7fffffff;
    }

    rand->value ^= 0x075bd924;

    return rand->value;
}

// FUNCTION: LEGOINDY 0x00662c30
f32 NuFloatRand(NURAND *rand) {
    return NuRand(rand) / 2.1474836e+09f;
}

// FUNCTION: LEGOINDY 0x00662c60
extern "C" void NuCubicToBez3(f32 *cubic, f32 *bezier) {
    bezier[0] = cubic[3];
    bezier[1] = cubic[2] / 3.0f;
    bezier[2] = (cubic[1] + 2.0f * cubic[2]) / 3.0f;
    // The original writes offset 0x10, leaving element 3 untouched.
    bezier[4] = cubic[0] + cubic[1] + cubic[2] - cubic[3];
}

// FUNCTION: LEGOINDY 0x00662ca0
extern "C" void NuBez3ToCubic(f32 *bezier, f32 *cubic) {
    cubic[0] = bezier[0] + 3.0f * bezier[1] - 3.0f * bezier[2] + bezier[3];
    cubic[1] = 3.0f * bezier[2] - 6.0f * bezier[1];
    // These repeated writes to element 0 are present in the original.
    cubic[0] = 3.0f * bezier[1];
    cubic[0] = bezier[0];
}

// FUNCTION: LEGOINDY 0x00662cf0
extern "C" void NuBez3Subdiv(f32 *control, f32 t, f32 *left, f32 *right) {
    f32 remaining = 1.0f - t;
    f32 middle;
    left[0] = control[0];
    left[1] = control[0] * remaining + control[1] * t;
    middle = control[1] * remaining + control[2] * t;
    left[2] = left[1] * remaining + middle * t;
    right[3] = control[3];
    right[2] = control[2] * remaining + control[3] * t;
    right[1] = middle * remaining + right[2] * t;
    left[3] = right[0] = left[2] * remaining + right[1] * t;
}

// FUNCTION: LEGOINDY 0x00662da0
extern "C" NUVEC NuBezierCubicPatchEvaluate(NUVEC *control, f32 u, f32 v) {
    u32 i;
    u32 j;
    f32 remaining_u = 1.0f - u;
    f32 remaining_v = 1.0f - v;
    f32 weights_u[4];
    f32 weights_v[4];
    NUVEC result;
    weights_u[0] = remaining_u * remaining_u * remaining_u;
    weights_u[1] = 3.0f * remaining_u * remaining_u * u;
    weights_u[2] = 3.0f * remaining_u * u * u;
    weights_u[3] = u * u * u;
    weights_v[0] = remaining_v * remaining_v * remaining_v;
    weights_v[1] = 3.0f * remaining_v * remaining_v * v;
    weights_v[2] = 3.0f * remaining_v * v * v;
    weights_v[3] = v * v * v;
    result.x = 0.0f;
    result.y = 0.0f;
    result.z = 0.0f;
    for (i = 0; i < sizeof(weights_u) / sizeof(weights_u[0]); ++i) {
        for (j = 0; j < sizeof(weights_v) / sizeof(weights_v[0]); ++j) {
            NuVecScaleAccum(&result, control + i + j * 4, weights_u[i] * weights_v[j]);
        }
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00662f30
extern "C" NUVEC NuBezierCubicPatchEvaluatePartials(NUVEC *control, f32 u, f32 v, i32 order_u, i32 order_v) {
    u32 i;
    u32 j;
    f32 remaining_u = 1.0f - u;
    f32 remaining_v = 1.0f - v;
    f32 weights_u[4];
    f32 weights_v[4];
    NUVEC result;
    switch (order_u) {
        case 0:
            weights_u[0] = remaining_u * remaining_u * remaining_u;
            weights_u[1] = 3.0f * remaining_u * remaining_u * u;
            weights_u[2] = 3.0f * remaining_u * u * u;
            weights_u[3] = u * u * u;
            break;
        case 1:
            weights_u[0] = -3.0f * remaining_u * remaining_u;
            weights_u[1] = 9.0f * u * u - 9.0f;
            weights_u[2] = 6.0f * u - 9.0f * u * u;
            weights_u[3] = 3.0f * u * u;
            break;
        case 2:
            weights_u[0] = 6.0f - 6.0f * u;
            weights_u[1] = 18.0f * u - 12.0f;
            weights_u[2] = 6.0f - 18.0f * u;
            weights_u[3] = 6.0f * u;
            break;
        case 3:
            weights_u[0] = -6.0f;
            weights_u[1] = 18.0f;
            weights_u[2] = -18.0f;
            weights_u[3] = 6.0f;
            break;
    }
    switch (order_v) {
        case 0:
            weights_v[0] = remaining_v * remaining_v * remaining_v;
            weights_v[1] = 3.0f * remaining_v * remaining_v * v;
            weights_v[2] = 3.0f * remaining_v * v * v;
            weights_v[3] = v * v * v;
            break;
        case 1:
            weights_v[0] = -3.0f * remaining_v * remaining_v;
            weights_v[1] = 9.0f * v * v - 9.0f;
            weights_v[2] = 6.0f * v - 9.0f * v * v;
            weights_v[3] = 3.0f * v * v;
            break;
        case 2:
            weights_v[0] = 6.0f - 6.0f * v;
            weights_v[1] = 18.0f * v - 12.0f;
            weights_v[2] = 6.0f - 18.0f * v;
            weights_v[3] = 6.0f * v;
            break;
        case 3:
            weights_v[0] = -6.0f;
            weights_v[1] = 18.0f;
            weights_v[2] = -18.0f;
            weights_v[3] = 6.0f;
            break;
    }
    result.x = 0.0f;
    result.y = 0.0f;
    result.z = 0.0f;
    for (i = 0; i < sizeof(weights_u) / sizeof(weights_u[0]); ++i) {
        for (j = 0; j < sizeof(weights_v) / sizeof(weights_v[0]); ++j) {
            NuVecScaleAccum(&result, control + i + j * 4, weights_u[i] * weights_v[j]);
        }
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00663260
extern "C" void NuBezierCubicPatchPartialsU(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -3.0f);
    NuVecScaleAccum(out0, &control[1], 3.0f);
    NuVecScale(out1, &control[12], -3.0f);
    NuVecScaleAccum(out1, &control[13], 3.0f);
    NuVecScale(out2, &control[2], -3.0f);
    NuVecScaleAccum(out2, &control[3], 3.0f);
    NuVecScale(out3, &control[14], -3.0f);
    NuVecScaleAccum(out3, &control[15], 3.0f);
}

// FUNCTION: LEGOINDY 0x00663390
extern "C" void NuBezierCubicPatchPartialsV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -3.0f);
    NuVecScaleAccum(out0, &control[4], 3.0f);
    NuVecScale(out1, &control[8], -3.0f);
    NuVecScaleAccum(out1, &control[12], 3.0f);
    NuVecScale(out2, &control[3], -3.0f);
    NuVecScaleAccum(out2, &control[7], 3.0f);
    NuVecScale(out3, &control[11], -3.0f);
    NuVecScaleAccum(out3, &control[15], 3.0f);
}

// FUNCTION: LEGOINDY 0x006634b0
extern "C" void NuBezierCubicPatchPartialsUUVV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], 36.0f);
    NuVecScaleAccum(out0, &control[1], -72.0f);
    NuVecScaleAccum(out0, &control[2], 36.0f);
    NuVecScaleAccum(out0, &control[4], -72.0f);
    NuVecScaleAccum(out0, &control[5], 144.0f);
    NuVecScaleAccum(out0, &control[6], -72.0f);
    NuVecScaleAccum(out0, &control[8], 36.0f);
    NuVecScaleAccum(out0, &control[9], -72.0f);
    NuVecScaleAccum(out0, &control[10], 36.0f);
    NuVecScale(out1, &control[4], 36.0f);
    NuVecScaleAccum(out1, &control[5], -72.0f);
    NuVecScaleAccum(out1, &control[6], 36.0f);
    NuVecScaleAccum(out1, &control[8], -72.0f);
    NuVecScaleAccum(out1, &control[9], 144.0f);
    NuVecScaleAccum(out1, &control[10], -72.0f);
    NuVecScaleAccum(out1, &control[12], 36.0f);
    NuVecScaleAccum(out1, &control[13], -72.0f);
    NuVecScaleAccum(out1, &control[14], 36.0f);
    NuVecScale(out2, &control[1], 36.0f);
    NuVecScaleAccum(out2, &control[2], -72.0f);
    NuVecScaleAccum(out2, &control[3], 36.0f);
    NuVecScaleAccum(out2, &control[5], -72.0f);
    NuVecScaleAccum(out2, &control[6], 144.0f);
    NuVecScaleAccum(out2, &control[7], -72.0f);
    NuVecScaleAccum(out2, &control[9], 36.0f);
    NuVecScaleAccum(out2, &control[10], -72.0f);
    NuVecScaleAccum(out2, &control[11], 36.0f);
    NuVecScale(out3, &control[5], 36.0f);
    NuVecScaleAccum(out3, &control[6], -72.0f);
    NuVecScaleAccum(out3, &control[7], 36.0f);
    NuVecScaleAccum(out3, &control[9], -72.0f);
    NuVecScaleAccum(out3, &control[10], 144.0f);
    NuVecScaleAccum(out3, &control[11], -72.0f);
    NuVecScaleAccum(out3, &control[13], 36.0f);
    NuVecScaleAccum(out3, &control[14], -72.0f);
    NuVecScaleAccum(out3, &control[15], 36.0f);
}

// FUNCTION: LEGOINDY 0x006639d0
extern "C" void NuBezierCubicPatchPartialsUUV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -18.0f);
    NuVecScaleAccum(out0, &control[1], 36.0f);
    NuVecScaleAccum(out0, &control[2], -18.0f);
    NuVecScaleAccum(out0, &control[4], 18.0f);
    NuVecScaleAccum(out0, &control[5], -36.0f);
    NuVecScaleAccum(out0, &control[6], 18.0f);
    NuVecScale(out1, &control[8], -18.0f);
    NuVecScaleAccum(out1, &control[9], 36.0f);
    NuVecScaleAccum(out1, &control[10], -18.0f);
    NuVecScaleAccum(out1, &control[12], 18.0f);
    NuVecScaleAccum(out1, &control[13], -36.0f);
    NuVecScaleAccum(out1, &control[14], 18.0f);
    NuVecScale(out2, &control[1], -18.0f);
    NuVecScaleAccum(out2, &control[2], 36.0f);
    NuVecScaleAccum(out2, &control[3], -18.0f);
    NuVecScaleAccum(out2, &control[5], 18.0f);
    NuVecScaleAccum(out2, &control[6], -36.0f);
    NuVecScaleAccum(out2, &control[7], 18.0f);
    NuVecScale(out3, &control[9], -18.0f);
    NuVecScaleAccum(out3, &control[10], 36.0f);
    NuVecScaleAccum(out3, &control[11], -18.0f);
    NuVecScaleAccum(out3, &control[13], 18.0f);
    NuVecScaleAccum(out3, &control[14], -36.0f);
    NuVecScaleAccum(out3, &control[15], 18.0f);
}

// FUNCTION: LEGOINDY 0x00663d40
extern "C" void NuBezierCubicPatchPartialsUVV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -18.0f);
    NuVecScaleAccum(out0, &control[1], 18.0f);
    NuVecScaleAccum(out0, &control[4], 36.0f);
    NuVecScaleAccum(out0, &control[5], -36.0f);
    NuVecScaleAccum(out0, &control[8], -18.0f);
    NuVecScaleAccum(out0, &control[9], 18.0f);
    NuVecScale(out1, &control[4], -18.0f);
    NuVecScaleAccum(out1, &control[5], 18.0f);
    NuVecScaleAccum(out1, &control[8], 36.0f);
    NuVecScaleAccum(out1, &control[9], -36.0f);
    NuVecScaleAccum(out1, &control[12], -18.0f);
    NuVecScaleAccum(out1, &control[13], 18.0f);
    NuVecScale(out2, &control[2], -18.0f);
    NuVecScaleAccum(out2, &control[3], 18.0f);
    NuVecScaleAccum(out2, &control[6], 36.0f);
    NuVecScaleAccum(out2, &control[7], -36.0f);
    NuVecScaleAccum(out2, &control[10], -18.0f);
    NuVecScaleAccum(out2, &control[11], 18.0f);
    NuVecScale(out3, &control[6], -18.0f);
    NuVecScaleAccum(out3, &control[7], 18.0f);
    NuVecScaleAccum(out3, &control[10], 36.0f);
    NuVecScaleAccum(out3, &control[11], -36.0f);
    NuVecScaleAccum(out3, &control[14], -18.0f);
    NuVecScaleAccum(out3, &control[15], 18.0f);
}

// FUNCTION: LEGOINDY 0x006640b0
extern "C" void NuBezierCubicPatchPartialsUUVVV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -36.0f);
    NuVecScaleAccum(out0, &control[1], 72.0f);
    NuVecScaleAccum(out0, &control[2], -36.0f);
    NuVecScaleAccum(out0, &control[4], 108.0f);
    NuVecScaleAccum(out0, &control[5], -216.0f);
    NuVecScaleAccum(out0, &control[6], 108.0f);
    NuVecScaleAccum(out0, &control[8], -108.0f);
    NuVecScaleAccum(out0, &control[9], 216.0f);
    NuVecScaleAccum(out0, &control[10], -108.0f);
    NuVecScaleAccum(out0, &control[12], 36.0f);
    NuVecScaleAccum(out0, &control[13], -72.0f);
    NuVecScaleAccum(out0, &control[14], 36.0f);
    *out1 = *out0;
    NuVecScale(out3, &control[1], -36.0f);
    NuVecScaleAccum(out3, &control[2], 72.0f);
    NuVecScaleAccum(out3, &control[3], -36.0f);
    NuVecScaleAccum(out3, &control[5], 108.0f);
    NuVecScaleAccum(out3, &control[6], -216.0f);
    NuVecScaleAccum(out3, &control[7], 108.0f);
    NuVecScaleAccum(out3, &control[9], -108.0f);
    NuVecScaleAccum(out3, &control[10], 216.0f);
    NuVecScaleAccum(out3, &control[11], -108.0f);
    NuVecScaleAccum(out3, &control[13], 36.0f);
    NuVecScaleAccum(out3, &control[14], -72.0f);
    NuVecScaleAccum(out3, &control[15], 36.0f);
    *out2 = *out3;
}

// FUNCTION: LEGOINDY 0x00664470
extern "C" void NuBezierCubicPatchPartialsVV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], 6.0f);
    NuVecScaleAccum(out0, &control[4], -12.0f);
    NuVecScaleAccum(out0, &control[8], 6.0f);
    NuVecScale(out1, &control[4], 6.0f);
    NuVecScaleAccum(out1, &control[8], -12.0f);
    NuVecScaleAccum(out1, &control[12], 6.0f);
    NuVecScale(out2, &control[3], 6.0f);
    NuVecScaleAccum(out2, &control[7], -12.0f);
    NuVecScaleAccum(out2, &control[11], 6.0f);
    NuVecScale(out3, &control[7], 6.0f);
    NuVecScaleAccum(out3, &control[11], -12.0f);
    NuVecScaleAccum(out3, &control[15], 6.0f);
}

// FUNCTION: LEGOINDY 0x00664620
extern "C" void NuBezierCubicPatchPartialsVVV(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -6.0f);
    NuVecScaleAccum(out0, &control[4], 18.0f);
    NuVecScaleAccum(out0, &control[8], -18.0f);
    NuVecScaleAccum(out0, &control[12], 6.0f);
    *out1 = *out0;
    NuVecScale(out3, &control[3], -6.0f);
    NuVecScaleAccum(out3, &control[7], 18.0f);
    NuVecScaleAccum(out3, &control[11], -18.0f);
    NuVecScaleAccum(out3, &control[15], 6.0f);
    *out2 = *out3;
}

// FUNCTION: LEGOINDY 0x00664780
extern "C" void NuBezierCubicPatchPartialsUU(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], 6.0f);
    NuVecScaleAccum(out0, &control[1], -12.0f);
    NuVecScaleAccum(out0, &control[2], 6.0f);
    NuVecScale(out1, &control[12], 6.0f);
    NuVecScaleAccum(out1, &control[13], -12.0f);
    NuVecScaleAccum(out1, &control[14], 6.0f);
    NuVecScale(out2, &control[1], 6.0f);
    NuVecScaleAccum(out2, &control[2], -12.0f);
    NuVecScaleAccum(out2, &control[3], 6.0f);
    NuVecScale(out3, &control[13], 6.0f);
    NuVecScaleAccum(out3, &control[14], -12.0f);
    NuVecScaleAccum(out3, &control[15], 6.0f);
}

// FUNCTION: LEGOINDY 0x00664940
extern "C" void NuBezierCubicPatchPartialsUUU(NUVEC *control, NUVEC *out0, NUVEC *out1, NUVEC *out2, NUVEC *out3) {
    NuVecScale(out0, &control[0], -6.0f);
    NuVecScaleAccum(out0, &control[1], 18.0f);
    NuVecScaleAccum(out0, &control[2], -18.0f);
    NuVecScaleAccum(out0, &control[3], 6.0f);
    *out2 = *out0;
    NuVecScale(out3, &control[12], -6.0f);
    NuVecScaleAccum(out3, &control[13], 18.0f);
    NuVecScaleAccum(out3, &control[14], -18.0f);
    NuVecScaleAccum(out3, &control[15], 6.0f);
    *out1 = *out3;
}

// FUNCTION: LEGOINDY 0x00664ab0
extern "C" NUVEC NuBezierQuadraticTriangleEvaluateBarycentric(NUVEC *control, f32 u, f32 v, f32 w) {
    NUVEC result;
    NuVecScale(&result, &control[0], u * u);
    NuVecScaleAccum(&result, &control[1], 2.0f * u * v);
    NuVecScaleAccum(&result, &control[2], 2.0f * u * w);
    NuVecScaleAccum(&result, &control[3], v * v);
    NuVecScaleAccum(&result, &control[4], 2.0f * v * w);
    NuVecScaleAccum(&result, &control[5], w * w);
    return result;
}

// FUNCTION: LEGOINDY 0x00664c60
extern "C" NUVEC NuBezierQuadraticTriangleEvaluateParametric(NUVEC *control, f32 u, f32 v) {
    f32 w = 1.0f - u - v;
    NUVEC result;
    NuVecScale(&result, &control[0], v * v);
    NuVecScaleAccum(&result, &control[1], 2.0f * v * w);
    NuVecScaleAccum(&result, &control[2], 2.0f * u * v);
    NuVecScaleAccum(&result, &control[3], w * w);
    NuVecScaleAccum(&result, &control[4], 2.0f * w * u);
    NuVecScaleAccum(&result, &control[5], u * u);
    return result;
}

// FUNCTION: LEGOINDY 0x00664e40
extern "C" NUVEC NuBezierQuadraticTrianglePartialsUU(NUVEC *control) {
    NUVEC result;
    NuVecScale(&result, &control[3], 2.0f);
    NuVecScaleAccum(&result, &control[4], -4.0f);
    NuVecScaleAccum(&result, &control[5], 2.0f);
    return result;
}

// FUNCTION: LEGOINDY 0x00664ed0
extern "C" NUVEC NuBezierQuadraticTrianglePartialsVV(NUVEC *control) {
    NUVEC result;
    NuVecScale(&result, &control[0], 2.0f);
    NuVecScaleAccum(&result, &control[1], -4.0f);
    NuVecScaleAccum(&result, &control[3], 2.0f);
    return result;
}

// FUNCTION: LEGOINDY 0x00664f60
extern "C" NUVEC NuBezierQuadraticTrianglePartialsUeV(NUVEC *control) {
    NUVEC result;
    NuVecScale(&result, &control[0], 2.0f);
    NuVecScaleAccum(&result, &control[2], -4.0f);
    NuVecScaleAccum(&result, &control[5], 2.0f);
    return result;
}

// FUNCTION: LEGOINDY 0x00664ff0
extern "C" f32 NuBez3EvaluateX(NUVEC4 *control, f32 t) {
    NUVEC4 powers;
    NUVEC4 coefficients;
    NUMTX basis = {-1.0f, 3.0f, -3.0f, 1.0f, 3.0f, -6.0f, 3.0f, 0.0f, -3.0f, 3.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
    powers.x = t * t * t;
    powers.y = t * t;
    powers.z = t;
    powers.w = 1.0f;
    NuVec4MtxTransformH(&coefficients, control, &basis);
    return coefficients.x * powers.x + coefficients.w * powers.w + coefficients.y * powers.y + coefficients.z * powers.z;
}

// FUNCTION: LEGOINDY 0x006650b0
void nugraphInit(nugraph_s *graph) {
    graph->interpolation = 1;
    graph->point_count = 2;
    graph->x[0] = 0.0f;
    graph->y[0] = 0.0f;
    graph->x[1] = 1.0f;
    graph->y[1] = 1.0f;
    graph->x_scale = 1.0f;
    graph->y_scale = 1.0f;
    graph->x_extent = 10.0f;
    graph->y_extent = 10.0f;
}

// FUNCTION: LEGOINDY 0x006650e0
i32 nugraphAddPoint(nugraph_s *graph, f32 x, f32 y) {
    i32 index;
    i32 insert_index = 0;
    if (graph == NULL) {
        return 0;
    }
    if (graph->point_count >= 8) {
        return 0;
    }
    if (graph->point_count < 2) {
        return 0;
    }
    for (index = 0; index < graph->point_count; ++index) {
        if (x == graph->x[index]) {
            return 0;
        }
        if (graph->x[index] > x) {
            insert_index = index;
            break;
        }
    }
    for (index = graph->point_count; index >= insert_index; --index) {
        graph->x[index] = graph->x[index - 1];
        graph->y[index] = graph->y[index - 1];
    }
    ++graph->point_count;
    graph->x[insert_index] = x;
    graph->y[insert_index] = y;
    return 1;
}

// FUNCTION: LEGOINDY 0x006651e0
i32 nugraphDeletePoint(nugraph_s *graph, i32 index) {
    i32 i;
    if (graph == NULL) {
        return 0;
    }
    if (index >= graph->point_count - 1) {
        return 0;
    }
    if (index <= 0) {
        return 0;
    }
    --graph->point_count;
    for (i = index; i < graph->point_count; ++i) {
        graph->x[i] = graph->x[i + 1];
        graph->y[i] = graph->y[i + 1];
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00665240
extern "C" f32 nugraphGetXatIndex(nugraph_s *graph, i32 index) {
    if (graph == NULL) {
        return 0.0f;
    }
    if (index >= 0 && index < graph->point_count) {
        return graph->x[index];
    }
    if (index == -1) {
        return graph->x[0] + (graph->x[0] - graph->x[1]);
    }
    if (index == graph->point_count) {
        return graph->x[graph->point_count] + (graph->x[graph->point_count] - graph->x[graph->point_count - 1]);
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x006652a0
extern "C" f32 nugraphGetYatIndex(nugraph_s *graph, i32 index) {
    if (graph == NULL) {
        return 0.0f;
    }
    if (index >= 0 && index < graph->point_count) {
        return graph->y[index];
    }
    if (index == -1) {
        return graph->y[0] + (graph->y[0] - graph->y[1]);
    }
    if (index == graph->point_count) {
        return graph->y[graph->point_count] + (graph->y[graph->point_count] - graph->y[graph->point_count - 1]);
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00665300
extern "C" f32 nugraph_blend(i32 interval, i32 degree, i32 *knots, f32 parameter) {
    f32 result;
    if (degree == 1) {
        if ((f32)knots[interval] <= parameter && parameter < (f32)knots[interval + 1]) {
            result = 1.0f;
        } else {
            result = 0.0f;
        }
    } else {
        if (knots[interval + degree - 1] == knots[interval] && knots[interval + degree] == knots[interval + 1]) {
            result = 0.0f;
        } else if (knots[interval + degree - 1] == knots[interval]) {
            result = ((f32)knots[interval + degree] - parameter) / (f32)(knots[interval + degree] - knots[interval + 1]) *
                     nugraph_blend(interval + 1, degree - 1, knots, parameter);
        } else if (knots[interval + degree] == knots[interval + 1]) {
            result = (parameter - (f32)knots[interval]) / (f32)(knots[interval + degree - 1] - knots[interval]) *
                     nugraph_blend(interval, degree - 1, knots, parameter);
        } else {
            result = (parameter - (f32)knots[interval]) / (f32)(knots[interval + degree - 1] - knots[interval]) *
                         nugraph_blend(interval, degree - 1, knots, parameter) +
                     ((f32)knots[interval + degree] - parameter) / (f32)(knots[interval + degree] - knots[interval + 1]) *
                         nugraph_blend(interval + 1, degree - 1, knots, parameter);
        }
    }
    return result;
}

// FUNCTION: LEGOINDY 0x006654a0
extern "C" void nugraph_compute_point(i32 *knots, i32 segment_count, i32 degree, f32 parameter, NUVEC *control_points, NUVEC *point) {
    i32 i;
    f32 weight;
    point->x = 0.0f;
    point->y = 0.0f;
    point->z = 0.0f;
    for (i = 0; i <= segment_count; ++i) {
        weight = nugraph_blend(i, degree, knots, parameter);
        point->x += control_points[i].x * weight;
        point->y += control_points[i].y * weight;
    }
}

// FUNCTION: LEGOINDY 0x00665510
extern "C" void nugraph_compute_catmull_point(i32 segment_count, f32 parameter, NUVEC *control_points, NUVEC *point) {
    NUVEC first;
    NUVEC last;
    i32 segment;
    NUVEC *p0;
    NUVEC *p3;
    f32 start;
    f32 fraction;
    NUVEC *p1;
    NUVEC *p2;
    if (segment_count < 1) {
        return;
    }
    first.x = control_points[0].x + (control_points[0].x - control_points[1].x) * 0.1f;
    first.y = control_points[0].y + (control_points[0].y - control_points[1].y) * 0.1f;
    last.x = control_points[segment_count].x + (control_points[segment_count].x - control_points[segment_count - 1].x) * 0.1f;
    last.y = control_points[segment_count].y + (control_points[segment_count].y - control_points[segment_count - 1].y) * 0.1f;
    for (segment = 1; segment <= segment_count; ++segment) {
        if ((f32)segment / (f32)segment_count > parameter) {
            break;
        }
    }
    start = (f32)(segment - 1) / (f32)segment_count;
    fraction = parameter - start;
    fraction *= (f32)segment_count;
    if (segment == 1) {
        p0 = &first;
    } else {
        p0 = &control_points[segment - 2];
    }
    p1 = &control_points[segment - 1];
    p2 = &control_points[segment];
    if (segment >= segment_count) {
        p3 = &last;
    } else {
        p3 = &control_points[segment + 1];
    }
    point->x =
        0.5f * (2.0f * p1->x + (p2->x - p0->x) * fraction + (2.0f * p0->x - 5.0f * p1->x + 4.0f * p2->x - p3->x) * (fraction * fraction) +
                (3.0f * p1->x - p0->x - 3.0f * p2->x + p3->x) * (fraction * fraction * fraction));
    point->y =
        0.5f * (2.0f * p1->y + (p2->y - p0->y) * fraction + (2.0f * p0->y - 5.0f * p1->y + 4.0f * p2->y - p3->y) * (fraction * fraction) +
                (3.0f * p1->y - p0->y - 3.0f * p2->y + p3->y) * (fraction * fraction * fraction));
    point->z = 0.0f;
}

// FUNCTION: LEGOINDY 0x006657f0
extern "C" void nugraph_compute_linear_point(i32 segment_count, f32 parameter, NUVEC *control_points, NUVEC *point) {
    i32 segment;
    f32 start;
    f32 fraction;
    for (segment = 1; segment <= segment_count; ++segment) {
        if ((f32)segment / (f32)segment_count > parameter) {
            break;
        }
    }
    start = (f32)(segment - 1) / (f32)segment_count;
    fraction = parameter - start;
    fraction *= (f32)segment_count;
    point->x = control_points[segment - 1].x + (control_points[segment].x - control_points[segment - 1].x) * fraction;
    point->y = control_points[segment - 1].y + (control_points[segment].y - control_points[segment - 1].y) * fraction;
    point->z = 0.0f;
}

// FUNCTION: LEGOINDY 0x006659c0
extern "C" void nugraph_compute_intervals(i32 *knots, i32 segment_count, i32 degree) {
    i32 i;
    for (i = 0; i <= segment_count + degree; ++i) {
        if (i < degree) {
            knots[i] = 0;
        } else if (degree <= i && i <= segment_count) {
            knots[i] = i - degree + 1;
        } else if (i > segment_count) {
            knots[i] = segment_count - degree + 2;
        }
    }
}

// FUNCTION: LEGOINDY 0x00665a10
extern "C" void nugraph_bspline(i32 segment_count, i32 degree, NUVEC *control_points, NUVEC *output, i32 output_count) {
    i32 knots[18];
    f32 increment;
    f32 parameter;
    i32 i;
    NUVEC point;
    nugraph_compute_intervals(knots, segment_count, degree);
    increment = (f32)(segment_count - degree + 2) / (f32)(output_count - 1);
    parameter = 0.0f;
    for (i = 0; i < output_count - 1; ++i) {
        nugraph_compute_point(knots, segment_count, degree, parameter, control_points, &point);
        output[i].x = point.x;
        output[i].y = point.y;
        output[i].z = point.z;
        parameter += increment;
    }
    output[output_count - 1].x = control_points[segment_count].x;
    output[output_count - 1].y = control_points[segment_count].y;
    output[output_count - 1].z = control_points[segment_count].z;
}

// FUNCTION: LEGOINDY 0x00665ae0
extern "C" void nugraph_catmullrom(i32 segment_count, NUVEC *control_points, NUVEC *output, i32 output_count) {
    f32 increment = 1.0f / (f32)(output_count - 1);
    f32 parameter = 0.0f;
    i32 i;
    NUVEC point;
    for (i = 0; i < output_count - 1; ++i) {
        nugraph_compute_catmull_point(segment_count, parameter, control_points, &point);
        output[i].x = point.x;
        output[i].y = point.y;
        output[i].z = point.z;
        parameter += increment;
    }
    output[output_count - 1].x = control_points[segment_count].x;
    output[output_count - 1].y = control_points[segment_count].y;
    output[output_count - 1].z = control_points[segment_count].z;
}

// FUNCTION: LEGOINDY 0x00665b90
extern "C" void nugraph_linear(i32 segment_count, NUVEC *control_points, NUVEC *output, i32 output_count) {
    f32 increment = 1.0f / (f32)(output_count - 1);
    f32 parameter = 0.0f;
    i32 i;
    NUVEC point;
    for (i = 0; i < output_count - 1; ++i) {
        nugraph_compute_linear_point(segment_count, parameter, control_points, &point);
        output[i].x = point.x;
        output[i].y = point.y;
        output[i].z = point.z;
        parameter += increment;
    }
    output[output_count - 1].x = control_points[segment_count].x;
    output[output_count - 1].y = control_points[segment_count].y;
    output[output_count - 1].z = control_points[segment_count].z;
}

// FUNCTION: LEGOINDY 0x00665dc0
extern "C" f32 nugraphGetXatT(nugraph_s *graph, f32 t) {
    i32 index;
    t *= (f32)curve_points;
    // MATCH-EXCEPTION: The native index conversion adds 0.5 then truncates,
    // including for negative positions.
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): retain the native index
    // conversion.
    index = (i32)(t + 0.5f);
    if (index >= curve_points) {
        index = curve_points - 1;
    }
    if (curve == NULL) {
        return 0.0f;
    }
    return curve[index].x;
}

// FUNCTION: LEGOINDY 0x00665e00
extern "C" f32 nugraphGetYatT(nugraph_s *graph, f32 t) {
    i32 index;
    t *= (f32)curve_points;
    // MATCH-EXCEPTION: The native index conversion adds 0.5 then truncates,
    // including for negative positions.
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): retain the native index
    // conversion.
    index = (i32)(t + 0.5f);
    if (index >= curve_points) {
        index = curve_points - 1;
    }
    if (curve == NULL) {
        return 0.0f;
    }
    return curve[index].y;
}

// FUNCTION: LEGOINDY 0x00665e40
f32 nugraphGetYatX(nugraph_s *graph, f32 x, i32 iterations) {
    f32 current_x = 0.0f;
    f32 upper_parameter = 1.0f;
    f32 lower_parameter = 0.0f;
    f32 lower_x = 0.0f;
    f32 upper_x = 1.0f;
    f32 bound_y;
    f32 current_y;
    f32 parameter = 0.0f;
    f32 parameter_squared = 0.0f;
    f32 step = 0.5f;
    i32 last_index = graph->point_count - 1;
    i32 segment;
    i32 i;
    NUVEC p0;
    NUVEC p1;
    NUVEC p2;
    NUVEC p3;
    x = x / (graph->x_extent * graph->x_scale);
    x -= graph->x_offset;
    if (x > 1.0f) {
        x = 1.0f;
    }
    if (x < 0.0f) {
        x = 0.0f;
    }
    if (iterations <= 0) {
        iterations = 3;
    }
    for (segment = 1; segment < graph->point_count; ++segment) {
        if (x <= graph->x[segment]) {
            switch (graph->interpolation) {
                case 0:
                    p1.x = graph->x[segment - 1];
                    p1.y = graph->y[segment - 1];
                    p2.x = graph->x[segment];
                    p2.y = graph->y[segment];
                    current_x = (x - p1.x) / (p2.x - p1.x);
                    current_y = p1.y + (p2.y - p1.y) * current_x;
                    return current_y;
                case 1:
                    if (segment >= 2) {
                        p0.x = graph->x[segment - 2];
                        p0.y = graph->y[segment - 2];
                    } else {
                        p0.x = graph->x[0] + (graph->x[0] - graph->x[1]) * (f64)0.1f;
                        p0.y = graph->y[0] + (graph->y[0] - graph->y[1]) * (f64)0.1f;
                    }
                    p1.x = graph->x[segment - 1];
                    p1.y = graph->y[segment - 1];
                    p2.x = graph->x[segment];
                    p2.y = graph->y[segment];
                    if (segment <= graph->point_count - 2) {
                        p3.x = graph->x[segment + 1];
                        p3.y = graph->y[segment + 1];
                    } else {
                        p3.x = graph->x[last_index] + (graph->x[last_index] - graph->x[last_index - 1]) * (f64)0.1f;
                        p3.y = graph->y[last_index] + (graph->y[last_index] - graph->y[last_index - 1]) * (f64)0.1f;
                    }
                    lower_x = p1.x;
                    upper_x = p2.x;
                    current_x = p1.x;
                    for (i = 0; i < iterations; ++i) {
                        if (current_x < x) {
                            lower_parameter = parameter;
                            lower_x = current_x;
                            parameter += step;
                        } else {
                            upper_parameter = parameter;
                            upper_x = current_x;
                            parameter -= step;
                        }
                        step *= 0.5f;
                        parameter_squared = parameter * parameter;
                        current_x = 0.5 * (2.0 * p1.x + (p2.x - p0.x) * parameter +
                                           (2.0 * p0.x - 5.0 * p1.x + 4.0 * p2.x - p3.x) * parameter_squared +
                                           (3.0 * p1.x - p0.x - 3.0 * p2.x + p3.x) * (parameter * parameter_squared));
                    }
                    current_y =
                        0.5 * (2.0 * p1.y + (p2.y - p0.y) * parameter + (2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) * parameter_squared +
                               (3.0 * p1.y - p0.y - 3.0 * p2.y + p3.y) * (parameter * parameter_squared));
                    if (current_x < x) {
                        bound_y = 0.5 * (2.0 * p1.y + (p2.y - p0.y) * upper_parameter +
                                         (2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) * (upper_parameter * upper_parameter) +
                                         (3.0 * p1.y - p0.y - 3.0 * p2.y + p3.y) * (upper_parameter * upper_parameter * upper_parameter));
                        return current_y + (bound_y - current_y) * (x - current_x) / (upper_x - current_x);
                    } else {
                        bound_y = 0.5 * (2.0 * p1.y + (p2.y - p0.y) * lower_parameter +
                                         (2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) * (lower_parameter * lower_parameter) +
                                         (3.0 * p1.y - p0.y - 3.0 * p2.y + p3.y) * (lower_parameter * lower_parameter * lower_parameter));
                        return current_y + (bound_y - current_y) * (x - current_x) / (lower_x - current_x);
                    }
                case 2:
                    return 0.0f;
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x006664b0
extern "C" f32 nugraphGetYatXScaled(nugraph_s *graph, f32 x, i32 iterations) {
    return graph->y_extent * graph->y_scale * nugraphGetYatX(graph, x, iterations);
}

// FUNCTION: LEGOINDY 0x006664e0
extern "C" i32 nugraphGenerateLookupTable(nugraph_s *graph, f32 *table, i32 table_count) {
    i32 i;
    f32 x;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 fraction;
    f32 parameter = 0.0f;
    f32 table_step = 1.0f / (f32)(table_count - 1);

    nugraphCalcCurve(graph, 100);
    for (i = 0; i < table_count; ++i) {
        x = (f32)i * table_step;
        x0 = nugraphGetXatT(graph, parameter);
        x1 = nugraphGetXatT(graph, parameter + 1.0f / 99.0f);
        while (x >= x1) {
            parameter += 1.0f / 99.0f;
            x0 = x1;
            x1 = nugraphGetXatT(graph, parameter + 1.0f / 99.0f);
        }
        if (x0 == x1) {
            fraction = 0.0f;
        } else {
            fraction = (x - x0) / (x1 - x0);
        }
        y0 = nugraphGetYatT(graph, parameter);
        y1 = nugraphGetYatT(graph, parameter + 1.0f / 99.0f);
        table[i] = y0 + (y1 - y0) * fraction;
        if (table[i] > 1.0f) {
            table[i] = 1.0f;
        }
        table[i] = graph->y_extent * table[i];
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00666760
extern "C" i32 nugraphFileSave(nugraph_s *graph, char *filename) {
    i32 version = 1;
    f32 table[100];
    NUFILE file;

    nugraphGenerateLookupTable(graph, table, 100);
    file = NuFileOpen(filename, 1);
    if (file != 0) {
        NuFileWrite(file, &version, sizeof(version));
        NuFileWrite(file, graph, sizeof(*graph));
        NuFileWrite(file, table, sizeof(table));
        NuFileClose(file);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006667f0
extern "C" i32 nugraphFileSaveGraphOnlyToFile(nugraph_s *graph, NUFILE file) {
    i32 version = 2;
    if (file != 0) {
        NuFileWrite(file, &version, sizeof(version));
        NuFileWrite(file, graph, sizeof(*graph));
        return 1;
    }
    return 0;
}

/* Graphs saved before version 2 held 32 points. */
struct legacy_nugraph_s { // size 0x154
    u8 pad_00[0x38];      // 0x000
    i8 interpolation;     // 0x038
    i8 point_count;       // 0x039
    u8 pad_3a[2];         // 0x03a
    f32 x[32];            // 0x03c
    f32 y[32];            // 0x0bc
    f32 x_scale;          // 0x13c
    f32 y_scale;          // 0x140
    f32 x_extent;         // 0x144
    f32 y_extent;         // 0x148
    f32 x_offset;         // 0x14c
    f32 y_offset;         // 0x150
};

// FUNCTION: LEGOINDY 0x00666830
extern "C" i32 nugraphFileLoadGraphOnlyToFile(nugraph_s *graph, NUFILE file) {
    i32 version = 0;
    i32 i;
    struct legacy_nugraph_s legacy;

    if (file != 0) {
        NuFileRead(file, &version, sizeof(version));
        if (version < 2) {
            NuFileRead(file, &legacy, sizeof(legacy));
            graph->x_extent = legacy.x_extent;
            graph->y_extent = legacy.y_extent;
            graph->x_offset = legacy.x_offset;
            graph->y_offset = legacy.y_offset;
            graph->x_scale = legacy.x_scale;
            graph->y_scale = legacy.y_scale;
            graph->interpolation = legacy.interpolation;
            graph->point_count = legacy.point_count;
            for (i = 0; i < 8; ++i) {
                graph->x[i] = legacy.x[i];
                graph->y[i] = legacy.y[i];
            }
        } else {
            NuFileRead(file, graph, sizeof(*graph));
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006669c0
extern "C" i32 nugraphFileLoadGraph(char *filename, VARIPTR *buffer, VARIPTR *buffer_end) {
    i32 version = 0;
    VARIPTR start = *buffer;

    if (NuFileLoadBuffer(filename, start.void_ptr, buffer_end->addr - start.addr) != 0) {
        PCByteCopy(&version, buffer->void_ptr, sizeof(version));
        buffer->addr += sizeof(version);
        PCByteCopy(start.void_ptr, buffer->void_ptr, sizeof(nugraph_s));
        buffer->addr += sizeof(nugraph_s) - sizeof(version);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00666a20
extern "C" i32 nugraphFileLoadTable(char *filename, VARIPTR *buffer, VARIPTR *buffer_end) {
    i32 version = 0;
    VARIPTR start = *buffer;

    if (NuFileLoadBuffer(filename, start.void_ptr, buffer_end->addr - start.addr) != 0) {
        PCByteCopy(&version, buffer->void_ptr, sizeof(version));
        buffer->addr += sizeof(version) + sizeof(nugraph_s);
        PCByteCopy(start.void_ptr, buffer->void_ptr, 100 * sizeof(f32));
        buffer->addr = start.addr + 100 * sizeof(f32);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00668c60
extern "C" i32 nugraphFileSaveGraphOnly(nugraph_s *graph, char *filename) {
    i32 result = 0;
    NUFILE file = NuFileOpen(filename, 1);
    if (file != 0) {
        result = nugraphFileSaveGraphOnlyToFile(graph, file);
        NuFileClose(file);
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00668cb0
extern "C" i32 nugraphFileLoadGraphOnly(nugraph_s *graph, char *filename) {
    i32 result = 0;
    NUFILE file = NuFileOpen(filename, 0);
    if (file != 0) {
        result = nugraphFileLoadGraphOnlyToFile(graph, file);
        NuFileClose(file);
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00666aa0
static f32 NuSinApprox3(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 term3;
    f64 term5;
    f64 term7;
    f64 term9;
    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = angle * 9.58738019107841e-05;
    x -= 1.5707963705062866;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    term3 = x3 * -0.16666656732559204;
    term5 = x5 * 0.008333025500178337;
    term7 = -0.00019807413627859205 * x7;
    term9 = x7 * x2 * 2.601886990305502e-6;
    return x + term3 + term5 + term7 + term9;
}

// FUNCTION: LEGOINDY 0x00666b40
extern "C" f32 NuSinApprox2(i32 angle) {
    return NuSinApprox3(angle);
}

// FUNCTION: LEGOINDY 0x00666b50
extern "C" f32 NuCosApprox2(i32 angle) {
    return NuSinApprox3(angle + 0x4000);
}

// FUNCTION: LEGOINDY 0x00666b70
static u16 NuAngAtanQuadrantI(u32 dx, u32 dy) {
    if (dx > dy) {
        return 0x4000 - ang[(dy << 9) / dx];
    }
    return ang[(dx << 9) / dy];
}

// FUNCTION: LEGOINDY 0x00666ba0
i32 NuAtani(i32 dx, i32 dy) {
    if (dx == 0) {
        return dy < 0 ? 0x8000 : 0;
    }
    if (dy == 0) {
        return dx < 0 ? 0xc000 : 0x4000;
    }
    if (dx < 0) {
        if (dy < 0) {
            return NuAngAtanQuadrantI(0U - (u32)dx, 0U - (u32)dy) + 0x8000;
        }
        return -NuAngAtanQuadrantI(0U - (u32)dx, (u32)dy);
    }
    if (dy < 0) {
        return 0x8000 - NuAngAtanQuadrantI((u32)dx, 0U - (u32)dy);
    }
    return NuAngAtanQuadrantI((u32)dx, (u32)dy);
}

// FUNCTION: LEGOINDY 0x00666c30
static f32 NuAngAtanQuadrantRadI(u32 dx, u32 dy) {
    if (dx > dy) {
        return (f32)((0x4000 - ang[(dy << 9) / dx]) * PCAtan2RadianScale);
    }
    return (f32)((u32)ang[(dx << 9) / dy] * PCAtan2RadianScale);
}

// FUNCTION: LEGOINDY 0x00666c90
f32 NuAtanf(i32 dx, i32 dy) {
    if (dx == 0) {
        return dy < 0 ? 3.1415927f : 0.0f;
    }
    if (dy == 0) {
        return dx < 0 ? 4.712389f : 1.5707964f;
    }
    if (dx < 0) {
        if (dy < 0) {
            return (f32)(NuAngAtanQuadrantRadI(0U - (u32)dx, 0U - (u32)dy) + 3.1415927410125732);
        }
        return -NuAngAtanQuadrantRadI(0U - (u32)dx, (u32)dy);
    }
    if (dy < 0) {
        return (f32)(3.1415927410125732 - NuAngAtanQuadrantRadI((u32)dx, 0U - (u32)dy));
    }
    return NuAngAtanQuadrantRadI((u32)dx, (u32)dy);
}

// FUNCTION: LEGOINDY 0x00668cf0
f32 NuAtan2(f32 x, f32 y) {
    return (f32)(NuAtan2D(x, y) * PCAtan2RadianScale);
}

// FUNCTION: LEGOINDY 0x00666d40
static u16 NuAngAtanQuadrant(f32 dx, f32 dy) {
    i32 index;
    if (dx > dy) {
        index = (i32)((dy * 512.0) / dx);
        return 0x4000 - ang[index];
    }
    index = (i32)((dx * 512.0) / dy);
    return ang[index];
}

// FUNCTION: LEGOINDY 0x00666d90
static u16 NuAngAtanQuadrantInterp(f32 dx, f32 dy) {
    f32 fraction;
    i32 index;
    f32 result;

    if (dx > dy) {
        fraction = dy * 512.0f / dx;
        index = (i32)fraction;
        fraction -= index;
        result = (0x4000 - ang[index]) * (1.0f - fraction);
        result += (0x4000 - ang[index + 1]) * fraction;
        return (u16)result;
    }
    if (dx == dy) {
        return ang[512];
    }
    fraction = dx * 512.0f / dy;
    index = (i32)fraction;
    fraction -= index;
    result = ang[index] * (1.0f - fraction);
    result += ang[index + 1] * fraction;
    return (u16)result;
}

// FUNCTION: LEGOINDY 0x00666ed0
static f32 NuAngAtanQuadrantInterpF(f32 dx, f32 dy) {
    f32 fraction;
    i32 index;
    f32 result;

    if (dx > dy) {
        fraction = dy * 512.0f / dx;
        index = (i32)fraction;
        fraction -= index;
        result = (0x4000 - ang[index]) * (1.0f - fraction);
        result += (0x4000 - ang[index + 1]) * fraction;
        return result;
    }
    if (dx == dy) {
        return (f32)ang[512];
    }
    fraction = dx * 512.0f / dy;
    index = (i32)fraction;
    fraction -= index;
    result = ang[index] * (1.0f - fraction);
    result += ang[index + 1] * fraction;
    return result;
}

// FUNCTION: LEGOINDY 0x00666fe0
NUANG NuAtan2D(f32 dx, f32 dy) {
    if (dx == 0.0f) {
        return dy < 0.0f ? 0x8000 : 0;
    }
    if (dy == 0.0f) {
        return dx < 0.0f ? 0xc000 : 0x4000;
    }
    if (dx < 0.0f) {
        if (dy < 0.0f) {
            return NuAngAtanQuadrant(-dx, -dy) + 0x8000;
        }
        return -NuAngAtanQuadrant(-dx, dy);
    }
    if (dy < 0.0f) {
        return 0x8000 - NuAngAtanQuadrant(dx, -dy);
    }
    return NuAngAtanQuadrant(dx, dy);
}

// FUNCTION: LEGOINDY 0x006670c0
NUANG NuAtan2DA(f32 dx, f32 dy) {
    if (dx == 0.0f) {
        return dy < 0.0f ? 0x8000 : 0;
    }
    if (dy == 0.0f) {
        return dx < 0.0f ? 0xc000 : 0x4000;
    }
    if (dx < 0.0f) {
        if (dy < 0.0f) {
            return NuAngAtanQuadrantInterp(-dx, -dy) + 0x8000;
        }
        return -NuAngAtanQuadrantInterp(-dx, dy);
    }
    if (dy < 0.0f) {
        return 0x8000 - NuAngAtanQuadrantInterp(dx, -dy);
    }
    return NuAngAtanQuadrantInterp(dx, dy);
}

// FUNCTION: LEGOINDY 0x006671a0
f32 NuAtan2DAF(f32 dx, f32 dy) {
    if (dx == 0.0f) {
        return dy < 0.0f ? 32768.0f : 0.0f;
    }
    if (dy == 0.0f) {
        return dx < 0.0f ? -16384.0f : 16384.0f;
    }
    if (dx < 0.0f) {
        if (dy < 0.0f) {
            return NuAngAtanQuadrantInterpF(-dx, -dy) - 32768.0f;
        }
        return -NuAngAtanQuadrantInterpF(-dx, dy);
    }
    if (dy < 0.0f) {
        return 32768.0f - NuAngAtanQuadrantInterpF(dx, -dy);
    }
    return NuAngAtanQuadrantInterpF(dx, dy);
}

// FUNCTION: LEGOINDY 0x006672a0
NUANG NuAngAdd(NUANG a, NUANG b) {
    NUANG sum = (a + b) & 0xffff;
    // VC8 uses cmp 0x8000; jl for this normalization.
    if (sum >= 0x8000) {
        sum -= 0x10000;
    }
    return sum;
}

// FUNCTION: LEGOINDY 0x006672c0
NUANG NuAngSub(NUANG a, NUANG b) {
    NUANG difference = (a - b) & 0xffff;
    if (difference >= 0x8000) {
        difference -= 0x10000;
    }
    return difference;
}

// FUNCTION: LEGOINDY 0x006672e0
i32 NuPower2(i32 value) {
    i32 power;

    if (value >= 128) {
        power = 128;
    } else {
        power = 1;
    }
    while (power < value) {
        power += power;
    }
    return power;
}

// FUNCTION: LEGOINDY 0x00667310
void NuAng2AltSol(NUANG *out_x, NUANG *out_y, NUANG *out_z, NUANG x, NUANG y, NUANG z) {
    *out_x = x + 0x8000;
    *out_y = -0x8000 - y;
    *out_z = z + 0x8000;
}

// FUNCTION: LEGOINDY 0x00668d30
f32 NuPowFast(f32 base, f32 exponent) {
    f32 result;
    if (base == 0.0) {
        return 0.0;
    }
    result = NuExp10(RenderPostLog(base) * exponent);
    return result;
}

// FUNCTION: LEGOINDY 0x00668d70
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar) {
    f32 Q = mtx->m22;
    *zNear = -mtx->m32 / Q;
    *zFar = (*zNear * Q) / (Q - 1.0f);
    *aspect = mtx->m11 / mtx->m00;
    *fovy = NuAtan2(1.0f / mtx->m11, 1.0f) * 360.0f / (f32)3.141592653589793;
}

// FUNCTION: LEGOINDY 0x00668e00
extern "C" void NuMtxGetPerspectivePS3(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar) {
    f32 Q = mtx->m22;
    f32 B = mtx->m32;

    *zNear = -B / (Q + 1.0f);
    *zFar = (*zNear * B) / (*zNear * 2.0f + B);
    *aspect = mtx->m11 / mtx->m00;
    *fovy = NuAtan2(1.0f / mtx->m11, 1.0f) * 360.0f / (f32)3.141592653589793;
}

// FUNCTION: LEGOINDY 0x00668ea0
extern "C" void NuMtxGetPerspectiveOGL(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar) {
    f32 depth = mtx->m22;
    *zNear = 2.0f * depth / mtx->m32 - 1.0f;
    *zFar = (*zNear * depth) / (depth - 1.0f);
    *aspect = mtx->m11 / mtx->m00;
    *fovy = NuAtan2(1.0f / mtx->m11, 1.0f) * 360.0f / (f32)3.141592653589793;
}

// FUNCTION: LEGOINDY 0x00668f30
extern "C" void NuMtxGetPerspectiveBlend(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar) {
    f32 Q = (mtx->m22 + 1.0f) * 0.5f;
    *zNear = -(mtx->m32 * 0.5f) / Q;
    *zFar = (*zNear * Q) / (Q - 1.0f);
    *aspect = mtx->m11 / mtx->m00;
    *fovy = NuAtan2(1.0f / mtx->m11, 1.0f) * 360.0f / (f32)3.141592653589793;
}

// FUNCTION: LEGOINDY 0x00668fd0
extern "C" i32 NuPlnLine2(NUPLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *start, NUVEC *end, NUVEC *out, f32 *distance,
                          f32 *fraction) {
    if (NuPlnLine(plane, start, end, out)) {
        if (NuPtInPoly(out, a, b, c, plane)) {
            if (distance != NULL || fraction != NULL) {
                f32 hit_distance;
                f32 line_length;
                NUVEC delta;
                NUVEC line;
                NuVecSub(&delta, out, start);
                hit_distance = NuVecMag(&delta);
                if (distance != NULL) {
                    *distance = hit_distance;
                }
                if (fraction != NULL) {
                    NuVecSub(&line, end, start);
                    line_length = NuVecMag(&line);
                    *fraction = hit_distance / line_length;
                }
            }
            return 1;
        }
    }
    return 0;
}
