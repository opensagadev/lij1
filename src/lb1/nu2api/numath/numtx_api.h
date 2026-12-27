#pragma once
// The numtx functions; see nuvec_api.h.

#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nuvec_api.h"

extern "C" void NuVecInvMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuMtxGetPerspectiveD3D(numtx_s *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar);
extern "C" void NuMtxMulArrayVU0(numtx_s *out, numtx_s *left, numtx_s *right, i32 count);
extern "C" void NuMtxMulVU0(numtx_s *result, numtx_s *left, numtx_s *right);
extern "C" f32 NuVecMtxTransformH(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuVecInvMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuMtxSetIdentity(numtx_s *m);
extern "C" void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
extern "C" void NuMtxSetScale(numtx_s *m, nuvec_s *s);
extern "C" void NuMtxSetRotationX(numtx_s *m, i32 a);
extern "C" void NuMtxSetRotationY(numtx_s *m, i32 a);
extern "C" void NuMtxSetRotationZ(numtx_s *m, i32 a);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
extern "C" void NuMtxScale(numtx_s *m, nuvec_s *s);
extern "C" void NuMtxScaleU(numtx_s *m, f32 s);
void NuMtxPreScaleU(numtx_s *m, f32 s);
extern "C" nuvec_s NuMtxGetScale(numtx_s *m);
extern "C" void NuMtxPreScale(numtx_s *m, nuvec_s *s);
extern "C" void NuMtxRotateX(numtx_s *m, i32 a);
extern "C" void NuMtxPreRotateX(numtx_s *m, i32 a);
extern "C" void NuMtxRotateY(numtx_s *m, i32 a);
extern "C" void NuMtxPreRotateY(numtx_s *m, i32 a);
extern "C" void NuMtxRotateZ(numtx_s *m, i32 a);
extern "C" void NuMtxPreRotateZ(numtx_s *m, i32 a);
extern "C" void NuMtxTranspose(numtx_s *m, numtx_s *m0);
extern "C" void NuMtxInv(numtx_s *m, numtx_s *m0);
extern "C" void NuMtxInvR(numtx_s *m, numtx_s *m0);
extern "C" void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
extern "C" void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuMtxInvRSS(numtx_s *inverse, numtx_s *matrix);
extern "C" void NuMtxInvH(numtx_s *mi, const numtx_s *m0);
extern "C" void NuMtxLookAtZ(numtx_s *m, nuvec_s *pnt);
extern "C" void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern "C" void NuMtxAlignY(numtx_s *m, nuvec_s *v);
extern "C" void NuMtxAlignZ(numtx_s *m, nuvec_s *v);
extern "C" void NuMtxLookAtD3D(numtx_s *mtx, nuvec_s *eye, nuvec_s *center, nuvec_s *up);
extern "C" void NuMtxSetOrthoBlend(numtx_s *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);
extern "C" void NuMtxGetFrustumD3D(numtx_s *matrix, f32 *left, f32 *right, f32 *bottom, f32 *top, f32 *z_near_out, f32 *z_far_out);
extern "C" void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
