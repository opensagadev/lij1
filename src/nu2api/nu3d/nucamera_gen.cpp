// nu2api/nu3d/nucamera_gen.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"

#include "lb1/nu2api/nu3d/nucamera.h"

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nucamera_gen.cpp"

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// FUNCTION: LEGOINDY 0x006ecb10
NUCAMERA *NuCameraCreate() {
    NUCAMERA *cam = (NUCAMERA *)NuMemAllocFn(sizeof(NUCAMERA), ORIGINAL_FILE, 0x12a);

    NuMtxSetIdentity(&cam->mtx);

    cam->fov = 0.75f;
    cam->unknown_44 = 0.0f;
    cam->near_clip = 0.15f;
    cam->portal_nearclip = 0.0f;
    cam->far_clip = 10000.0f;
    cam->aspect = 0.75f;
    cam->scale.z = 1.0f;
    cam->scale.y = 1.0f;
    cam->scale.x = 1.0f;
    cam->far_clip_override = 0.0f;
    cam->near_clip_override = 0.0f;

    return cam;
}

// FUNCTION: LEGOINDY 0x006ecb70
void NuCameraDestroy(NUCAMERA *camera) {
    if (camera != 0) {
        NuMemFreeFn(camera, ORIGINAL_FILE, 0x147);
    }
}

#include "lb1/nu2api/nu3d/nugscn_unk.h"

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtreenode_s { // size 0x20
    NUVEC minimum;                   // 0x00
    NUVEC maximum;                   // 0x0c
    u16 children[2];                 // 0x18
    u16 instance_count;              // 0x1c
    u16 first_instance;              // 0x1e
} NUVISIBOXTREENODE;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtree_s { // size 0x1c
    u32 unknown_00;              // 0x00
    u32 root_count;              // 0x04
    u32 *roots;                  // 0x08
    f32 *far_clip;               // 0x0c
    u16 *instances;              // 0x10
    u32 unknown_14;              // 0x14
    NUVISIBOXTREENODE *nodes;    // 0x18
} NUVISIBOXTREE;

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

f32 NuAtan2DAF(f32 dx, f32 dy);

#include <float.h>
#include <stddef.h>
#include <string.h>
// GLOBAL: LEGOINDY 0x00978490
extern NUMTX vpc_sci_mtx;
// GLOBAL: LEGOINDY 0x009784d0
extern NUMTX vpc_vport_mtx;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nucamerareflect_s { // size 0x84
    u32 unknown_00;                // 0x00
    NUMTX mtx;                     // 0x04
    u32 unknown_44[16];            // 0x44
} NUCAMERAREFLECT;

void NuCameraSet(NUCAMERA *camera);
// GLOBAL: LEGOINDY 0x029f2ff0
extern NUCAMERAREFLECT global_reflect;

struct Unk7162f0Block {
    u32 d[27];
};

// GLOBAL: LEGOINDY 0x029f3980
extern Unk7162f0Block g_unk029f3980;

struct CamProjView {
    char pad0[0x40];
    f32 m[16];
    u32 flags;
    f32 near_z;
    f32 far_z;
    f32 f8c;
    f32 f90;
};

struct CamSrcView {
    char pad0[0x40];
    f32 fov;
    f32 pad44;
    f32 aspect;
};

extern "C" void *FUN_00712940(void *p, int v, u32 n);
#include "lb1/nu2api/numath/nutrig_unk.h"
// GLOBAL: LEGOINDY 0x02a107b0
extern NUMTX g_unk02a107b0;

void NuMtxInvVU0(NUMTX *m, NUMTX *m0);

// FUNCTION: LEGOINDY 0x006ecb90
void FUN_006ecb90(CamProjView *c, CamSrcView *src, int skip) {
    if (!skip || !(c->flags & 1)) {
        f32 a = c->near_z;
        c->flags |= 1;
        f32 b = c->far_z;
        f32 h = src->fov * 0.5;
        i32 ang = (i32)(h * (f64)10430.378f);
        f32 cs = NuSinApprox(ang + 0x4000);
        f32 s = cs / NuSinApprox(ang);
        f32 x = c->f8c * src->aspect * s;
        f32 y = s * c->f90;
        FUN_00712940(&c->m[0], 0, 0x40);
        c->m[0] = x;
        c->m[5] = y;
        c->m[10] = 2.0 / (a - b);
        c->m[11] = 1.0f;
        c->m[14] = (b * -2.0) / (a - b);
    }
    NuMtxInvVU0(&g_unk02a107b0, (NUMTX *)src);
    NuMtxMulVU0((NUMTX *)c, &g_unk02a107b0, (NUMTX *)&c->m[0]);
}

// GLOBAL: LEGOINDY 0x0097330c
extern i32 g_unk0097330c;
// GLOBAL: LEGOINDY 0x00973310
extern i32 g_unk00973310;
// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 g_unk029f3bd0;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd4;
// GLOBAL: LEGOINDY 0x00978390
extern NUMTX g_unk00978390;
// GLOBAL: LEGOINDY 0x029e4d40
extern f32 g_unk029e4d40[16];
// GLOBAL: LEGOINDY 0x029e4d80
extern f32 g_unk029e4d80[16];
// GLOBAL: LEGOINDY 0x029e4dc0
extern f32 g_unk029e4dc0[16];
// GLOBAL: LEGOINDY 0x029e4e10
extern f32 g_unk029e4e10[16];
// GLOBAL: LEGOINDY 0x029e4e50
extern f32 g_unk029e4e50[16];
// GLOBAL: LEGOINDY 0x029f39cc
extern f32 g_unk029f39cc;
// GLOBAL: LEGOINDY 0x029f39d0
extern f32 g_unk029f39d0;

#include "lb1/nu2api/numath/nuinline_unk.h"

// Gribb/Hartmann extraction of the four side planes (right, left, top,
// bottom) from a clip matrix, four floats per plane, one column at a time.
// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void ExtractSidePlanes(NUVEC4 *planes, const NUMTX *m) {
    planes[0].x = m->m03 - m->m00;
    planes[0].y = m->m13 - m->m10;
    planes[0].z = m->m23 - m->m20;
    planes[0].w = m->m33 - m->m30;
    planes[1].x = m->m03 + m->m00;
    planes[1].y = m->m13 + m->m10;
    planes[1].z = m->m23 + m->m20;
    planes[1].w = m->m33 + m->m30;
    planes[2].x = m->m03 - m->m01;
    planes[2].y = m->m13 - m->m11;
    planes[2].z = m->m23 - m->m21;
    planes[2].w = m->m33 - m->m31;
    planes[3].x = m->m03 + m->m01;
    planes[3].y = m->m13 + m->m11;
    planes[3].z = m->m23 + m->m21;
    planes[3].w = m->m33 + m->m31;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void NormalizePlane(NUVEC4 *p) {
    f32 len = NuFsqrt(p->x * p->x + p->y * p->y + p->z * p->z);
    if (len > 0.0f) {
        len = 1.0f / len;
        p->x = p->x * len;
        p->y = p->y * len;
        p->z = p->z * len;
        p->w = p->w * len;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void TransposePlanes(f32 *out, const NUVEC4 *planes) {
    out[0] = planes[0].x;
    out[4] = planes[0].y;
    out[8] = planes[0].z;
    out[12] = planes[0].w;
    out[1] = planes[1].x;
    out[5] = planes[1].y;
    out[9] = planes[1].z;
    out[13] = planes[1].w;
    out[2] = planes[2].x;
    out[6] = planes[2].y;
    out[10] = planes[2].z;
    out[14] = planes[2].w;
    out[3] = planes[3].x;
    out[7] = planes[3].y;
    out[11] = planes[3].z;
    out[15] = planes[3].w;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void AbsTable(f32 *ab, const f32 *p) {
    ab[0] = NuFabs(p[0]);
    ab[1] = NuFabs(p[1]);
    ab[2] = NuFabs(p[2]);
    ab[3] = NuFabs(p[3]);
    ab[4] = NuFabs(p[4]);
    ab[5] = NuFabs(p[5]);
    ab[6] = NuFabs(p[6]);
    ab[7] = NuFabs(p[7]);
    ab[8] = NuFabs(p[8]);
    ab[9] = NuFabs(p[9]);
    ab[10] = NuFabs(p[10]);
    ab[11] = NuFabs(p[11]);
    ab[12] = 0.0f;
    ab[13] = 0.0f;
    ab[14] = 0.0f;
    ab[15] = 0.0f;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void BuildNearFarPlanes(f32 *out, const NUMTX *m, f32 near_clip, f32 far_clip) {
    out[0] = -m->m20;
    out[4] = -m->m21;
    out[8] = -m->m22;
    f32 dot = m->m20 * m->m30 + m->m21 * m->m31 + m->m22 * m->m32;
    out[12] = far_clip + dot;
    out[1] = m->m20;
    out[5] = m->m21;
    out[9] = m->m22;
    out[13] = -dot - near_clip;
}

// FUNCTION: LEGOINDY 0x006ecca0
void FUN_006ecca0() {
    NUVEC4 pa[4];
    NUVEC4 pb[4];
    __declspec(align(16)) NUMTX m;
    __declspec(align(16)) NUMTX r;

    ExtractSidePlanes(pa, &g_unk00978450);

    f32 sx = 1.0f / ((f32)g_unk0097330c / g_unk029f3bd0);
    f32 sy = 1.0f / ((f32)g_unk00973310 / g_unk029f3bd4);

    m = g_unk00978390;
    m.m00 *= sx;
    m.m10 *= sx;
    m.m20 *= sx;
    m.m30 *= sx;
    m.m01 *= sy;
    m.m11 *= sy;
    m.m21 *= sy;
    m.m21 *= sy; // the game scales m21 twice and leaves m31
    NuMtxMulH(&r, &g_unk00978350, &m);
    ExtractSidePlanes(pb, &r);

    for (i32 i = 0; i < 4; i++) {
        NormalizePlane(&pa[i]);
        NormalizePlane(&pb[i]);
    }

    TransposePlanes(g_unk029e4d40, pa);
    AbsTable(g_unk029e4d40 + 52, g_unk029e4d40);

    NUCAMERA *camera = (NUCAMERA *)&g_unk029f3980;
    BuildNearFarPlanes(g_unk029e4d40 + 32, &camera->mtx, g_unk029f39cc, g_unk029f39d0);
    g_unk029e4d40[34] = NuFabs(g_unk029e4d40[32]);
    g_unk029e4d40[38] = NuFabs(g_unk029e4d40[36]);
    g_unk029e4d40[42] = NuFabs(g_unk029e4d40[40]);
    g_unk029e4d40[46] = NuFabs(g_unk029e4d40[44]);
    g_unk029e4d40[35] = NuFabs(g_unk029e4d40[33]);
    g_unk029e4d40[39] = NuFabs(g_unk029e4d40[37]);
    g_unk029e4d40[43] = NuFabs(g_unk029e4d40[41]);
    g_unk029e4d40[47] = NuFabs(g_unk029e4d40[45]);

    TransposePlanes(g_unk029e4d40 + 16, pb);
    AbsTable(g_unk029e4d40 + 68, g_unk029e4d40 + 16);
}

// GLOBAL: LEGOINDY 0x029e729c
extern f32 zx;
// GLOBAL: LEGOINDY 0x029f3074
extern f32 zy;
// GLOBAL: LEGOINDY 0x029e7298
extern f32 g_unk029e7298;
// GLOBAL: LEGOINDY 0x029ef270
extern f32 g_unk029ef270;

#define NUCAMERA_CLIP_CODE_EX(code, v, near_enabled, far_clip, horizontal, vertical)                                                       \
    {                                                                                                                                      \
        if ((v).z < g_unk029f39cc && (near_enabled))                                                                                       \
            (code) |= 0x20;                                                                                                                \
        if ((v).z > (far_clip))                                                                                                            \
            (code) |= 0x10;                                                                                                                \
        if ((v).x < -(v).z * (horizontal))                                                                                                 \
            (code) |= 1;                                                                                                                   \
        if ((v).x > (v).z * (horizontal))                                                                                                  \
            (code) |= 2;                                                                                                                   \
        if ((v).y < -(v).z * (vertical))                                                                                                   \
            (code) |= 8;                                                                                                                   \
        if ((v).y > (v).z * (vertical))                                                                                                    \
            (code) |= 4;                                                                                                                   \
    }

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraClipTestExtentsGeneric)
// FUNCTION: LEGOINDY 0x006ed570
i32 FUN_006ed570(NUVEC *min, NUVEC *max, NUMTX *world_mtx, f32 far_clip, i32 flags, f32 *min_depth) {
    NUMTX transform;
    NUVEC corners[8];
    NUVEC view[8];
    char results[8];
    i32 i;
    if (far_clip == 0.0f) {
        far_clip = g_unk029f39d0;
    }
    if (world_mtx == NULL || world_mtx == &numtx_identity) {
        transform = vmtx;
    } else {
        NuMtxMul(&transform, world_mtx, &vmtx);
    }
    corners[0].x = min->x;
    corners[0].y = min->y;
    corners[0].z = min->z;
    corners[1].x = max->x;
    corners[1].y = max->y;
    corners[1].z = max->z;
    corners[2].x = min->x;
    corners[2].y = min->y;
    corners[2].z = max->z;
    corners[3].x = max->x;
    corners[3].y = max->y;
    corners[3].z = min->z;
    corners[4].x = min->x;
    corners[4].y = max->y;
    corners[4].z = min->z;
    corners[5].x = min->x;
    corners[5].y = max->y;
    corners[5].z = max->z;
    corners[6].x = max->x;
    corners[6].y = min->y;
    corners[6].z = min->z;
    corners[7].x = max->x;
    corners[7].y = min->y;
    corners[7].z = max->z;
    NuVecMtxTransform(&view[0], &corners[0], &transform);
    NuVecMtxTransform(&view[1], &corners[1], &transform);
    NuVecMtxTransform(&view[2], &corners[2], &transform);
    NuVecMtxTransform(&view[3], &corners[3], &transform);
    NuVecMtxTransform(&view[4], &corners[4], &transform);
    NuVecMtxTransform(&view[5], &corners[5], &transform);
    NuVecMtxTransform(&view[6], &corners[6], &transform);
    NuVecMtxTransform(&view[7], &corners[7], &transform);
    *min_depth = FLT_MAX;
    ((i32 *)results)[0] = 0;
    ((i32 *)results)[1] = 0;
    for (i = 0; i < 8; ++i) {
        if (view[i].z < *min_depth) {
            *min_depth = view[i].z;
        }
        NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip, zx, zy);
    }
    if ((results[0] & results[1] & results[2] & results[3] & results[4] & results[5] & results[6] & results[7]) != 0) {
        return 0;
    }
    if ((results[0] | results[1] | results[2] | results[3] | results[4] | results[5] | results[6] | results[7]) == 0) {
        return 1;
    }
    if ((flags & 1) != 0) {
        return 2;
    }
    ((i32 *)results)[0] = 0;
    ((i32 *)results)[1] = 0;
    for (i = 0; i < 8; i += 4) {
        NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip, g_unk029e7298, g_unk029ef270);
        NUCAMERA_CLIP_CODE_EX(results[i + 1], view[i + 1], (flags & 2) == 0, far_clip, g_unk029e7298, g_unk029ef270);
        NUCAMERA_CLIP_CODE_EX(results[i + 2], view[i + 2], (flags & 2) == 0, far_clip, g_unk029e7298, g_unk029ef270);
        NUCAMERA_CLIP_CODE_EX(results[i + 3], view[i + 3], (flags & 2) == 0, far_clip, g_unk029e7298, g_unk029ef270);
    }
    if ((results[0] & results[1] & results[2] & results[3] & results[4] & results[5] & results[6] & results[7]) != 0 ||
        (results[0] | results[1] | results[2] | results[3] | results[4] | results[5] | results[6] | results[7]) == 0) {
        return 1;
    }
    return 2;
}

// GLOBAL: LEGOINDY 0x029f3c20
extern i32 g_unk029f3c20;

// FUNCTION: LEGOINDY 0x006edc70
void Unk_006edc70(i32 value) {
    g_unk029f3c20 = value;
}

// FUNCTION: LEGOINDY 0x006edc80
void GetUnk6edc80(Unk7162f0Block *out) {
    *out = g_unk029f3980;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006edca0
extern "C" void NuCameraSetReflect(NUCAMERA *camera, NUCAMERAREFLECT *reflect) {
    global_reflect = *reflect;
    NuCameraSet(camera);
    *reflect = global_reflect;
}

// GLOBAL: LEGOINDY 0x00978340
extern NUVEC cam_axes;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006edce0
void NuCameraSetAxes(NUVEC *axes) {
    cam_axes = *axes;
}

// FUNCTION: LEGOINDY 0x006edd00
void Unk_006edd00(NUVEC *out) {
    *out = cam_axes;
}

// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUCAMERA CameraMtx;

// The names of the next four are guesses that don't fit; going by the mac
// names and what each returns, they are NuCameraGetCam, NuCameraGetMtx,
// NuCameraGetViewMtx and NuCameraGetProjectionMtx.
// FUNCTION: LEGOINDY 0x006edd20
NUCAMERA *NuCameraGetAxes(void) {
    return &CameraMtx;
}

// FUNCTION: LEGOINDY 0x006edd30
NUMTX *NuCameraGetAxes2(void) {
    return &CameraMtx.mtx;
}

// FUNCTION: LEGOINDY 0x006edd40
NUMTX *NuCameraGetViewportMtx(void) {
    return &vmtx;
}

// FUNCTION: LEGOINDY 0x006edd50
NUMTX *NuCameraGetScissorMtx(void) {
    return &g_unk00978390;
}

// GLOBAL: LEGOINDY 0x009783d0
extern u8 g_unk009783d0[];

// FUNCTION: LEGOINDY 0x006edd60
u8 *NuCameraGetClippingMtx(void) {
    return g_unk009783d0;
}

// GLOBAL: LEGOINDY 0x00978410
extern u8 g_unk00978410[];

// FUNCTION: LEGOINDY 0x006edd70
u8 *Unk_006edd70(void) {
    return g_unk00978410;
}

// GLOBAL: LEGOINDY 0x00978550
extern u8 g_unk00978550[];

// FUNCTION: LEGOINDY 0x006edd80
u8 *Unk_006edd80(void) {
    return g_unk00978550;
}

// GLOBAL: LEGOINDY 0x009784d0
extern u8 g_unk009784d0[];

// FUNCTION: LEGOINDY 0x006edd90
u8 *Unk_006edd90(void) {
    return g_unk009784d0;
}

// FUNCTION: LEGOINDY 0x006edda0
NUMTX *Unk_006edda0(void) {
    return &g_unk00978450;
}

// GLOBAL: LEGOINDY 0x00978510
extern u8 g_unk00978510[];

// FUNCTION: LEGOINDY 0x006eddb0
u8 *Unk_006eddb0(void) {
    return g_unk00978510;
}

// GLOBAL: LEGOINDY 0x009785d0
extern NUMTX g_unk009785d0;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eddc0
void NuCameraGetClipMtx(NUMTX *viewport, NUMTX *scissor) {
    if (viewport != NULL) {
        *viewport = vpc_vport_mtx;
    }
    if (scissor != NULL) {
        *scissor = vpc_sci_mtx;
    }
}

// FUNCTION: LEGOINDY 0x006eddf0
NUMTX *Unk_006eddf0(void) {
    return &g_unk009785d0;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ede00
extern "C" void NuCameraRayCast(NUVEC *point, f32 x, f32 y) {
    point->x = x * zx;
    point->y = y * zy;
    point->z = 1.0f;
    NuVecMtxRotate(point, point, &CameraMtx.mtx);
}

// GLOBAL: LEGOINDY 0x029f3c10
extern i32 g_unk029f3c10;

// FUNCTION: LEGOINDY 0x006ede40
void Unk_006ede40(void) {
    g_unk029f3c10 = 0;
}

// The six clip-plane tables from 0x29e3c70, saved as one block
struct CameraClipPlanesBlock {
    f32 m[0x54];
};

// TCS layout, from saga-pc CAMERA_SAVED_STATE
struct CameraSavedState { // size 0x410
    NUCAMERA camera;
    NUMTX view;
    NUMTX projection;
    NUMTX screen;
    NUMTX view_projection;
    NUMTX view_projection_scissor;
    NUMTX view_projection_viewport;
    NUMTX viewport;
    NUMTX view_projection_screen;
    NUMTX projection_screen;
    i32 effects;
    f32 zx;
    f32 zy;
    f32 zxs;
    f32 zys;
    CameraClipPlanesBlock planes;
};

// GLOBAL: LEGOINDY 0x029e0a70
extern CameraSavedState CameraSavedStates[];
// GLOBAL: LEGOINDY 0x00978490
extern NUMTX g_unk00978490;
// GLOBAL: LEGOINDY 0x00978590
extern NUMTX g_unk00978590;
// GLOBAL: LEGOINDY 0x029f3c0c
extern i32 g_unk029f3c0c;

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraSaveState)
// FUNCTION: LEGOINDY 0x006ede50
i32 FUN_006ede50(void) {
    i32 index = -1;
    if (g_unk029f3c10 < 16) {
        CameraSavedState *state;
        index = g_unk029f3c10++;
        state = &CameraSavedStates[index];
        state->zx = zx;
        state->camera = CameraMtx;
        state->zy = zy;
        state->zxs = g_unk029e7298;
        state->zys = g_unk029ef270;
        state->view = g_unk00978350;
        state->projection = g_unk00978390;
        state->screen = *(NUMTX *)g_unk00978410;
        state->view_projection = g_unk00978450;
        state->view_projection_scissor = g_unk00978490;
        state->view_projection_viewport = *(NUMTX *)g_unk009784d0;
        state->viewport = *(NUMTX *)g_unk00978510;
        state->view_projection_screen = *(NUMTX *)g_unk00978550;
        state->projection_screen = g_unk00978590;
        state->effects = g_unk029f3c0c;
        state->planes = *(CameraClipPlanesBlock *)g_unk029e4d40;
    }
    return index + 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006edf80
void NuCameraTransformView(NUVEC *view, NUVEC *world, i32 count, NUMTX *matrix) {
    NUMTX transform;
    NUVEC *end = world + count;
    if (matrix != NULL) {
        NuMtxMul(&transform, matrix, &vmtx);
    } else {
        transform = vmtx;
    }
    while (world < end) {
        NuVecMtxTransform(view++, world++, &transform);
    }
}

// GLOBAL: LEGOINDY 0x029f39b0
extern nuvec_s g_unk029f39b0;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006edff0
void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
    NUMTX transform;
    NUVEC *end = world + count;
    if (matrix != NULL) {
        NuMtxMulH(&transform, matrix, &vpc_vport_mtx);
        while (world < end) {
            NuVecMtxTransformH(screen++, world++, &transform);
        }
    } else {
        while (world < end) {
            NuVecMtxTransformH(screen++, world++, &vpc_vport_mtx);
        }
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee080
void FUN_006ee080(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
    NUMTX transform;
    NUVEC *end = world + count;
    if (matrix != NULL) {
        NuMtxMulH(&transform, matrix, &g_unk00978490);
    } else {
        transform = g_unk00978490;
    }
    while (world < end) {
        NuVecMtxTransformH(screen++, world++, &transform);
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee100
void FUN_006ee100(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
    NUMTX transform;
    NUVEC *end = world + count;
    if (matrix != NULL) {
        NuMtxMulH(&transform, matrix, (NUMTX *)g_unk00978550);
    } else {
        transform = *(NUMTX *)g_unk00978550;
    }
    while (world < end) {
        NuVecMtxTransformH(screen++, world++, &transform);
    }
}

void FUN_00669f50(NUVEC4 *out, NUVEC4 *in, NUMTX *m);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee180
extern "C" void NuCameraTransformScreenVU0(NUVEC4 *screen, NUVEC4 *world, i32 count, NUMTX *matrix) {
    NUMTX transform;
    NUVEC4 *end = world + count;
    if (matrix != NULL) {
        NuMtxMulVU0(&transform, matrix, (NUMTX *)g_unk00978550);
    } else {
        transform = *(NUMTX *)g_unk00978550;
    }
    while (world < end) {
        FUN_00669f50(screen++, world++, &transform);
    }
}

// GLOBAL: LEGOINDY 0x029f39d0
extern f32 g_unk029f39d0;
// GLOBAL: LEGOINDY 0x009785d0
extern NUMTX g_unk009785d0;

void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);

// FUNCTION: LEGOINDY 0x006ee1f0
i32 NuCameraClipTestSphere(NUVEC *v, f32 r, NUMTX *m) {
    NUVEC a;
    NUVEC4 b;
    NuVecMtxTransform(&a, v, m);
    NuVecMtxTransform(&a, &a, &vmtx);
    if (!(0.0f > (a.z - g_unk029f39cc) + r) && !(0.0f > (g_unk029f39d0 - a.z) + r)) {
        NuVec4MtxTransform(&b, &a, &g_unk009785d0);
        r = -r;
        if (!(b.x < r) && !(b.y < r) && !(b.z < r) && !(b.w < r)) {
            return 0;
        }
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x029f39cc
extern f32 DAT_029f39cc;
// GLOBAL: LEGOINDY 0x029f39d0
extern f32 DAT_029f39d0;
// GLOBAL: LEGOINDY 0x029e729c
extern f32 DAT_029e729c;
// GLOBAL: LEGOINDY 0x029f3074
extern f32 DAT_029f3074;

i32 Unk_00669300(void);

// FUNCTION: LEGOINDY 0x006ee2c0
int FUN_006ee2c0(NUVEC *pts, int count, NUMTX *m) {
    NUMTX mtx;
    int common;
    int i;
    if (m != 0) {
        NuMtxMulH(&mtx, m, &vmtx);
    } else {
        mtx = vmtx;
    }
    common = -1;
    for (i = 0; i < count; ++i) {
        NUVEC t;
        int flags;
        NuVecMtxTransform(&t, &pts[i], &mtx);
        flags = 0;
        if (t.z < DAT_029f39cc) {
            flags |= 0x20;
        }
        if (t.z > DAT_029f39d0) {
            flags |= 0x10;
        }
        if (t.x < -t.z * DAT_029e729c) {
            flags |= 1;
        }
        if (t.x > t.z * DAT_029e729c) {
            flags |= 2;
        }
        if (t.y < -t.z * DAT_029f3074) {
            flags |= 8;
        }
        if (t.y > t.z * DAT_029f3074) {
            flags |= 4;
        }
        common &= flags;
    }
    return common;
}

// FUNCTION: LEGOINDY 0x006ee3d0
i32 Unk_006ee3d0(const void *a) {
    return ((i32 (*)(const void *, const void *))Unk_00669300)(a, g_unk009784d0) == 0;
}

// FUNCTION: LEGOINDY 0x006ee3f0
i32 Unk_006ee3f0(const void *a) {
    return ((i32 (*)(const void *, const void *))Unk_00669300)(a, &g_unk00978490) == 0;
}

// FUNCTION: LEGOINDY 0x006ee410
f32 DistSqrToUnk6ee410(nuvec_s *a) {
    return NuVecDistSqr(a, &g_unk029f39b0, 0);
}

// FUNCTION: LEGOINDY 0x006ee430
f32 DistToUnk6ee430(nuvec_s *a) {
    return NuVecDist(a, &g_unk029f39b0, 0);
}

// FUNCTION: LEGOINDY 0x006ee450
void GetUnk6ee450(nuvec_s *out) {
    *out = g_unk029f39b0;
}

// FUNCTION: LEGOINDY 0x006ee470
void GetUnk6ee470(nuvec_s *out) {
    *out = g_unk029f39b0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee490
extern "C" void NuCameraGetClippingRatios(f32 *horizontal, f32 *vertical) {
    *horizontal = zx;
    *vertical = zy;
}

struct Cam6ee4b0 {
    int d[27];
};

// GLOBAL: LEGOINDY 0x029f2a40
extern Cam6ee4b0 g_cam29f2a40;
// GLOBAL: LEGOINDY 0x029f39f0
extern Cam6ee4b0 g_cam29f39f0;
// GLOBAL: LEGOINDY 0x029f3c14
extern Cam6ee4b0 *g_cam29f3c14;

void NuCameraSet(i32 a);

// FUNCTION: LEGOINDY 0x006ee4b0
void SetCameraUnk6ee4b0(Cam6ee4b0 *cam) {
    if (cam != g_cam29f3c14 && g_cam29f3c14 == 0) {
        g_cam29f2a40 = *(Cam6ee4b0 *)&CameraMtx;
    }
    if (cam != 0) {
        g_cam29f39f0 = *(Cam6ee4b0 *)&CameraMtx;
        NuCameraSet((i32)&g_cam29f2a40);
    }
    g_cam29f3c14 = cam;
}

// FUNCTION: LEGOINDY 0x006ee510
void Unk_006ee510(void) {
    if ((i32)g_cam29f3c14 == 1) {
        NuCameraSet((i32)&g_cam29f39f0);
    }
}

// FUNCTION: LEGOINDY 0x006ee530
void Unk_006ee530(void) {
    if ((i32)g_cam29f3c14 == 1) {
        NuCameraSet((i32)&g_cam29f2a40);
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee550
i32 NuCameraClipTestExtentsAxisAligned(nuvec_s *center, nuvec_s *extent, f32 far_clip) {
    struct __declspec(align(16)) BoundProjection {
        nuvec_s sides;
        f32 fourth;
        f32 far_plane;
        f32 near_plane;
    } distance;
    struct BoundProjection radius;

    f32 saved_far = g_unk029e4dc0[12];
    if (far_clip != 0.0f) {
        g_unk029e4dc0[12] -= g_unk029f39d0;
        g_unk029e4dc0[12] += far_clip;
    }
    NuVecMtxTransform(&distance.sides, center, (numtx_s *)g_unk029e4d40);
    distance.fourth = (center->x * g_unk029e4d40[3]) + (center->y * g_unk029e4d40[7]) + (center->z * g_unk029e4d40[11]) + g_unk029e4d40[15];
    distance.far_plane =
        (center->x * g_unk029e4dc0[0]) + (center->y * g_unk029e4dc0[4]) + (center->z * g_unk029e4dc0[8]) + g_unk029e4dc0[12];
    distance.near_plane =
        (center->x * g_unk029e4dc0[1]) + (center->y * g_unk029e4dc0[5]) + (center->z * g_unk029e4dc0[9]) + g_unk029e4dc0[13];
    NuVecMtxTransform(&radius.sides, extent, (numtx_s *)g_unk029e4e10);
    radius.fourth = (extent->x * g_unk029e4e10[3]) + (extent->y * g_unk029e4e10[7]) + (extent->z * g_unk029e4e10[11]);
    radius.far_plane = (extent->x * g_unk029e4dc0[2]) + (extent->y * g_unk029e4dc0[6]) + (extent->z * g_unk029e4dc0[10]);
    radius.near_plane = (extent->x * g_unk029e4dc0[3]) + (extent->y * g_unk029e4dc0[7]) + (extent->z * g_unk029e4dc0[11]);
    g_unk029e4dc0[12] = saved_far;

    if (distance.sides.x < -radius.sides.x || distance.sides.y < -radius.sides.y || distance.sides.z < -radius.sides.z ||
        distance.fourth < -radius.fourth || distance.far_plane < -radius.far_plane || distance.near_plane < -radius.near_plane) {
        return 0;
    }
    if (distance.sides.x < radius.sides.x || distance.sides.y < radius.sides.y || distance.sides.z < radius.sides.z ||
        distance.fourth < radius.fourth) {
        NuVecMtxTransform(&distance.sides, center, (numtx_s *)g_unk029e4d80);
        distance.fourth = center->x * g_unk029e4d80[3] + center->y * g_unk029e4d80[7] + center->z * g_unk029e4d80[11] + g_unk029e4d80[15];
        NuVecMtxTransform(&radius.sides, extent, (numtx_s *)g_unk029e4e50);
        radius.fourth = extent->x * g_unk029e4e50[3] + extent->y * g_unk029e4e50[7] + extent->z * g_unk029e4e50[11] + g_unk029e4e50[15];
        if (distance.sides.x < radius.sides.x || distance.sides.y < radius.sides.y || distance.sides.z < radius.sides.z ||
            distance.fourth < radius.fourth) {
            return 2;
        }
    }
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee870
f32 NuCameraFocalLenToFOV(f32 focal_length) {
    // 17.5 here; TCS (saga-pc) has 18.0
    f32 ratio = (f32)(17.5 / focal_length);
    f32 result = (f32)(NuAtan2DAF(ratio, 1.0f) * 9.58738019107841e-5 * 2.0);
    return result;
}

// FUNCTION: LEGOINDY 0x006ee8b0
f32 NuCameraFOVToFocalLen(f32 fov) {
    fov = (f32)(fov * 0.5);
    f32 s = NuSinApprox((i32)(fov * 10430.3779296875));
    return (f32)(17.5 / (s / NuSinApprox(0x4000 - (i32)(fov * -10430.3779296875))));
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee910
extern "C" f32 NuCameraCalcAperture(f32 focal_length, f32 root_fstop) {
    f32 aperture;

    root_fstop = root_fstop * root_fstop;
    if (focal_length == 0.0f || root_fstop == 0.0f) {
        aperture = 0.0f;
    } else {
        aperture = focal_length / root_fstop;
    }
    return aperture;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ee960
extern "C" f32 NuCameraCalcRootFStop(f32 focal_length, f32 aperture) {
    f32 ratio;

    if (focal_length == 0.0f || aperture == 0.0f) {
        ratio = 0.0f;
    } else {
        ratio = focal_length / aperture;
    }
    return NuFsqrt(ratio);
}

struct __declspec(align(16)) VuVec {
    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }

    VuVec &operator=(const VuVec &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    VuVec operator+(const VuVec &v) const {
        return VuVec(x + v.x, y + v.y, z + v.z);
    }

    VuVec operator*(f32 s) const {
        return VuVec(x * s, y * s, z * s);
    }

    f32 x, y, z, w;
};

// FUNCTION: LEGOINDY 0x006ee9c0
void FUN_006ee9c0(f32 x, f32 y, NUVEC *out_near, NUVEC *out_far, NUCAMERA *cam) {
    NUVEC a, b;
    if (cam == 0) {
        cam = (NUCAMERA *)&g_unk029f3980;
    }
    f32 half = cam->fov * 0.5;
    i32 ang = (i32)(half * 10430.3779296875);
    f32 s = NuSinApprox(ang);
    f32 t = s / NuSinApprox(ang + 0x4000);
    f32 vx = (x * 2.0 - 1.0) * t / cam->aspect;
    f32 vy = (1.0 - y * 2.0) * t;
    a.x = vx * cam->near_clip;
    a.y = vy * cam->near_clip;
    a.z = cam->near_clip;
    b.x = vx * cam->far_clip;
    b.y = vy * cam->far_clip;
    b.z = cam->far_clip;
    if (cam->unknown_44 > 0.0f) {
        VuVec c, d;
        c.x = cam->unknown_44 * (x - 0.5);
        c.y = -((y - 0.5) * cam->unknown_44 * cam->aspect);
        c.z = cam->near_clip;
        a = *(NUVEC *)&c;
        d = VuVec(0.0f, 0.0f, 1.0f) * cam->far_clip;
        d = d + c;
        b = *(NUVEC *)&d;
    }
    NuVecMtxTransform(out_near, &a, (NUMTX *)cam);
    NuVecMtxTransform(out_far, &b, (NUMTX *)cam);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eeb90
void BoxTreeRndrRec(NUVISIBOXTREE *tree, u8 *results, NUVISIBOXTREENODE *node, i32 instance_count, f32 far_clip, NUGSCN *scene) {
    if (node->children[0] == 0xffff) {
        i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum, &NuMtxSetIdentityTemplate, far_clip, 0);
        u32 instance = tree->instances[node->first_instance];
        results[instance >> 2] |= clip << ((instance & 3) * 2);
    } else {
        i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum, &NuMtxSetIdentityTemplate, far_clip, 1);
        if (clip == 0) {
            return;
        }
        if (clip == 1) {
            for (i32 i = 0; i < node->instance_count; ++i) {
                u32 instance = tree->instances[node->first_instance + i];
                results[instance >> 2] |= 1 << ((instance & 3) * 2);
            }
        } else {
            BoxTreeRndrRec(tree, results, &tree->nodes[node->children[0]], instance_count, far_clip, scene);
            BoxTreeRndrRec(tree, results, &tree->nodes[node->children[1]], instance_count, far_clip, scene);
        }
    }
}

// GLOBAL: LEGOINDY 0x029f3c24
extern i32 g_unk029f3c24;

struct NuBoxTreeVisibility {
    i32 instance_count;  // 0x00
    u32 unknown_04;      // 0x04
    NUVISIBOXTREE *tree; // 0x08
    u32 unknown_0c[5];   // 0x0c
    u8 *clip_results;    // 0x20
    u32 unknown_24;      // 0x24
    u32 state;           // 0x28
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eec90
void NuVisiBoxTree(NuBoxTreeVisibility *visibility, NUGSCN *scene) {
    if (visibility->tree != NULL && g_unk029f3c24 != 0) {
        for (u32 i = 0; i < visibility->tree->root_count; ++i) {
            NUVISIBOXTREE *tree = visibility->tree;
            BoxTreeRndrRec(tree, visibility->clip_results, &tree->nodes[tree->roots[i]], visibility->instance_count, tree->far_clip[i],
                           scene);
        }
        visibility->state |= 8;
    } else {
        visibility->state &= ~8;
    }
}

// GLOBAL: LEGOINDY 0x029f24f0
extern void *g_timeBarTable[16];

void Unk_006d46c0(void);

// FUNCTION: LEGOINDY 0x006eed00
i32 TimeBarAddSet(void *timebar) {
    for (i32 i = 0; i < 16; ++i) {
        if (g_timeBarTable[i] == NULL) {
            g_timeBarTable[i] = timebar;
            return i - 1;
        }
    }
    Unk_006d46c0();
    return 0;
}

// g_timeBarTable[0] is the slot TimeBarAddSet reports as -1.
// FUNCTION: LEGOINDY 0x006eed30
static __declspec(noinline) void TimeBarRemoveSet(i32 set) {
    g_timeBarTable[set + 1] = NULL;
}

// Keeps TimeBarRemoveSet alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006eed30(i32 set) {
    TimeBarRemoveSet(set);
}
struct NuTime_s;

typedef struct TimeBarSet {  // size 0x2c
    i32 uses_buffer;         // 0x00
    i32 slot_count;          // 0x04
    i32 *accumulators[2];    // 0x08
    NuTime_s *start_times;   // 0x10
    u32 *peak_times;         // 0x14
    u32 *frame_peak_times;   // 0x18
    i32 *colours;            // 0x1c
    i32 *toggle_flags;       // 0x20
    const char **slot_names; // 0x24
    i32 visible;             // 0x28
} TimeBarSet;

extern TimeBarSet *NuTimeBar_SetList[16];

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eed40
static TimeBarSet *TimeBarGetSet(i32 set) {
    return NuTimeBar_SetList[set + 1];
}

TimeBarSet *Unk_InlineUser_006eed40(i32 set) {
    return TimeBarGetSet(set);
}
