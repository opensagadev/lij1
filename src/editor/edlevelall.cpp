// Vector helpers from saga-pc editor/edlevelall.cpp.
#include "nu2api/nucore/nuvuvectype.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0093a400 = 1.0f;
f32 g_unk0093a404 = 0.05f;
f32 g_unk0093a408 = 1.0f;
f32 g_unk0093a40c = 0.5f;
f32 g_unk0093a410 = 10.0f;
f32 g_unk0093a414 = 0.6f;
f32 g_unk0093a418 = 0.2f;
f32 g_unk0093a41c = 0.5f;
f32 g_unk0093a420 = 0.2f;
f32 g_unk0093a424 = 1.0f;

static __declspec(noinline) void VuVecSetOrigin(VuVec &v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
}

void Unk_InlineUser_006450f0(VuVec &v) {
    VuVecSetOrigin(v);
}

static __declspec(noinline) void VuVecAdd(VuVec &sum, const VuVec &a, const VuVec &b) {
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
}

void Unk_InlineUser_00645100(VuVec &sum, const VuVec &a, const VuVec &b) {
    VuVecAdd(sum, a, b);
}

static __declspec(noinline) void VuVecSub(VuVec &difference, const VuVec &a, const VuVec &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

void Unk_InlineUser_00645120(VuVec &difference, const VuVec &a, const VuVec &b) {
    VuVecSub(difference, a, b);
}

static __declspec(noinline) void VuVecScale(VuVec &product, const VuVec &a, f32 scale) {
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
}

void Unk_InlineUser_00645140(VuVec &product, const VuVec &a, f32 scale) {
    VuVecScale(product, a, scale);
}

static __declspec(noinline) void VuVecNormalise(VuVec &destination, VuVec &source) {
    NuVecNorm(&destination.xyz, &source.xyz);
    destination.w = 1.0f;
}

void Unk_InlineUser_00645160(VuVec &destination, VuVec &source) {
    VuVecNormalise(destination, source);
}

static inline f32 VuVecDot(const VuVec &a, const VuVec &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __declspec(noinline) f32 VuVecLengthSq(const VuVec &v) {
    return VuVecDot(v, v);
}

f32 Unk_InlineUser_00645180(const VuVec &v) {
    return VuVecLengthSq(v);
}

static __declspec(noinline) f32 VuVecLength(const VuVec &v) {
    f32 length_squared = VuVecDot(v, v);
    return NuFsqrt(length_squared);
}

f32 Unk_InlineUser_006451b0(const VuVec &v) {
    return VuVecLength(v);
}

static __declspec(noinline) void FUN_006451e0(VuVec &result, const VuVec &a, const VuVec &b) {
    NuVecMin(&result.xyz, &a.xyz, &b.xyz);
}

void Unk_InlineUser_006451e0(VuVec &result, const VuVec &a, const VuVec &b) {
    FUN_006451e0(result, a, b);
}

static __declspec(noinline) void FUN_006451f0(const VuVec &a, const VuVec &b, VuVec &result) {
    NuVecMax(&result.xyz, &a.xyz, &b.xyz);
}

void Unk_InlineUser_006451f0(const VuVec &a, const VuVec &b, VuVec &result) {
    FUN_006451f0(a, b, result);
}
