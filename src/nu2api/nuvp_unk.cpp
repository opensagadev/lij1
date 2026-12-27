// nu2api/nuvp_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>

typedef struct PC_SPECIAL_PROJECTION_ADJUST { // size 0x10
    f32 x_scale;                              // 0x0
    f32 y_scale;                              // 0x4
    f32 x_offset;                             // 0x8
    f32 y_offset;                             // 0xc
} PC_SPECIAL_PROJECTION_ADJUST;

typedef struct render_post_viewport_prefix_s {      // size 0x40
    f32 source_x;                                   // 0x00
    f32 source_y;                                   // 0x04
    f32 source_right;                               // 0x08
    f32 source_bottom;                              // 0x0c
    f32 dest_x;                                     // 0x10
    f32 dest_y;                                     // 0x14
    f32 dest_right;                                 // 0x18
    f32 dest_bottom;                                // 0x1c
    f32 width_scale;                                // 0x20
    f32 height_scale;                               // 0x24
    f32 x_offset;                                   // 0x28
    f32 y_offset;                                   // 0x2c
    PC_SPECIAL_PROJECTION_ADJUST projection_adjust; // 0x30
} RENDER_POST_VIEWPORT_PREFIX;

// GLOBAL: LEGOINDY 0x029df504
extern i32 vport_inval;
// GLOBAL: LEGOINDY 0x0093b104
extern i32 PS2_VCNTR_Y;
// GLOBAL: LEGOINDY 0x00973308
extern i32 PS2_VREZ_H;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 PS2_REZ_H;
// GLOBAL: LEGOINDY 0x0093b100
extern i32 PS2_VCNTR_X;
// GLOBAL: LEGOINDY 0x00973304
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 PS2_REZ_W;
// GLOBAL: LEGOINDY 0x029e4bc0
extern NUVPCURRENT vpCurrent;
// GLOBAL: LEGOINDY 0x00972eb0
extern RENDER_POST_VIEWPORT_PREFIX RenderPostViewportPrefix;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f1bd0
void NuVpSetPosition2(f32 x, f32 y) {
    x += RenderPostViewportPrefix.x_offset;
    y += RenderPostViewportPrefix.y_offset;
    vpCurrent.x = (i32)((PS2_REZ_W * x / PS2_VREZ_W + ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1))) * 16.0f);
    vpCurrent.y = (i32)((PS2_REZ_H * y / PS2_VREZ_H + ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1))) * 16.0f);
    vport_inval = 1;
}

// Not paired with a LIJ1 address: the functions here need it.
static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f1c70
void NuVpGetPosition2(f32 *x, f32 *y) {
    *x = NuFdiv((f32)vpCurrent.x * 0.0625f - ((f32)PS2_VCNTR_X - (f32)(PS2_REZ_W >> 1)), NuFdiv((f32)PS2_REZ_W, (f32)PS2_VREZ_W));
    *y = NuFdiv((f32)vpCurrent.y * 0.0625f - ((f32)PS2_VCNTR_Y - (f32)(PS2_REZ_H >> 1)), NuFdiv((f32)PS2_REZ_H, (f32)PS2_VREZ_H));
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f1de0
void NuVpSetSize2(f32 width, f32 height) {
    width *= RenderPostViewportPrefix.width_scale;
    height *= RenderPostViewportPrefix.height_scale;
    vpCurrent.width = (i32)((f64)PS2_REZ_W * width / PS2_VREZ_W * 16.0);
    vpCurrent.height = (i32)((f64)PS2_REZ_H * height / PS2_VREZ_H * 16.0);
    vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f1e50
void NuVpGetSize2(f32 *width, f32 *height) {
    *width = (f32)((vpCurrent.width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W));
    *height = (f32)((vpCurrent.height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H));
}

void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right, f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom);

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct NUVIEWPORT2 { // size 0x40
    f32 x;                   // 0x00
    f32 y;                   // 0x04
    f32 width;               // 0x08
    f32 height;              // 0x0c
    f32 min_z;               // 0x10
    f32 max_z;               // 0x14
    f32 center_x;            // 0x18
    f32 center_y;            // 0x1c
    f32 clip_min_x;          // 0x20
    f32 clip_min_y;          // 0x24
    f32 clip_max_x;          // 0x28
    f32 clip_max_y;          // 0x2c
    f32 projection_scale_x;  // 0x30
    f32 projection_scale_y;  // 0x34
    f32 scissor_scale_x;     // 0x38
    f32 scissor_scale_y;     // 0x3c
} NUVIEWPORT2;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f1e90
void NuVpSetCurrent2(NUVIEWPORT2 *viewport) {
    NuVpSetPosition2(viewport->x, viewport->y);
    NuVpSetSize2(viewport->width, viewport->height);
    vpCurrent.center_x = viewport->center_x;
    vpCurrent.center_y = viewport->center_y;
    vpCurrent.clip_min_x = viewport->clip_min_x;
    vpCurrent.clip_min_y = viewport->clip_min_y;
    vpCurrent.clip_max_x = viewport->clip_max_x;
    vpCurrent.clip_max_y = viewport->clip_max_y;
    vpCurrent.projection_scale_x = viewport->projection_scale_x;
    vpCurrent.projection_scale_y = viewport->projection_scale_y;
    vpCurrent.scissor_scale_x = viewport->scissor_scale_x;
    vpCurrent.scissor_scale_y = viewport->scissor_scale_y;
    vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f1f30
void NuVpGetCurrent2(NUVIEWPORT2 *viewport) {
    NuVpGetPosition2(&viewport->x, &viewport->y);
    NuVpGetSize2(&viewport->width, &viewport->height);
    viewport->center_x = vpCurrent.center_x;
    viewport->center_y = vpCurrent.center_y;
    viewport->clip_min_x = vpCurrent.clip_min_x;
    viewport->clip_min_y = vpCurrent.clip_min_y;
    viewport->clip_max_x = vpCurrent.clip_max_x;
    viewport->clip_max_y = vpCurrent.clip_max_y;
    viewport->projection_scale_x = vpCurrent.projection_scale_x;
    viewport->projection_scale_y = vpCurrent.projection_scale_y;
    viewport->scissor_scale_x = vpCurrent.scissor_scale_x;
    viewport->scissor_scale_y = vpCurrent.scissor_scale_y;
}

void NuVpUpdate(void);

struct VpUnk029e4bc0 {
    i32 x, y, width, height;
};

// GLOBAL: LEGOINDY 0x029e4bc0
extern VpUnk029e4bc0 vpCurrent_29e4bc0;

// FUNCTION: LEGOINDY 0x006f1fe0
f32 FUN_006f1fe0(f32 x) {
    x = x / vpCurrent_29e4bc0.width;
    return x;
}

// FUNCTION: LEGOINDY 0x006f2000
f32 FUN_006f2000(f32 y) {
    y = y / vpCurrent_29e4bc0.height;
    return y;
}

// FUNCTION: LEGOINDY 0x006f2020
f32 FUN_006f2020(f32 x) {
    x = vpCurrent_29e4bc0.width * x + vpCurrent_29e4bc0.x;
    return x;
}

// FUNCTION: LEGOINDY 0x006f2040
f32 FUN_006f2040(f32 y) {
    y = vpCurrent_29e4bc0.height * y + vpCurrent_29e4bc0.y;
    return y;
}

// GLOBAL: LEGOINDY 0x009786a0
extern NUVPCURRENT g_unk009786a0;

// FUNCTION: LEGOINDY 0x006f2060
void FUN_006f2060(NUVPCURRENT *out) {
    if (out) {
        *out = g_unk009786a0;
    }
}

// GLOBAL: LEGOINDY 0x029f2468
extern NUMTX g_unk029f2468;

// FUNCTION: LEGOINDY 0x006f2080
void FUN_006f2080(NUMTX *out) {
    if (out) {
        *out = g_unk029f2468;
    }
}

// FUNCTION: LEGOINDY 0x006f20a0
char *NuVpGetCurrentViewport(void) {
    return (char *)&vpCurrent_29e4bc0;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f20b0
void NuViewPortSet(f32 left, f32 top, f32 right, f32 bottom) {
    static NUVIEWPORT2 vp = {
        0.0f, 0.0f, 640.0f, 224.0f, 8388607.0f, 0.0f, 0.5f, 0.5f, 0.01f, 0.01f, 0.99f, 0.99f, 0.0f, 0.0f, 0.0f, 0.0f,
    };
    vp.x = left;
    vp.y = top;
    vp.width = right - left;
    vp.height = bottom - top;
    NuVpSetCurrent2(&vp);
    NuVpUpdate();
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f20f0
void NuVpSetSourceRect(f32 left, f32 top, f32 right, f32 bottom) {
    f32 source_width = right - left;
    f32 source_height = bottom - top;
    f32 width = (f32)PS2_VREZ_W;
    f32 scaled_width = width / source_width * width;
    f32 height = (f32)PS2_VREZ_H;
    f32 scaled_height = height / source_height * height;
    f32 position_y = -top * (scaled_height / source_height) * 0.5;
    f32 position_x = -left * (scaled_width / source_width) * 0.5;
    NuVpSetPosition2(position_x, position_y);
    NuVpSetSize2(scaled_width, scaled_height);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f21b0
void NuVpSetDestRect(f32 left, f32 top, f32 right, f32 bottom) {
    NuVpSetPosition2(left, top);
    NuVpSetSize2(right - left, bottom - top);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f2200
void NuVpGetRegions(f32 *source_x, f32 *source_y, f32 *source_right, f32 *source_bottom, f32 *dest_x, f32 *dest_y, f32 *dest_right,
                    f32 *dest_bottom) {
    *source_x = RenderPostViewportPrefix.source_x;
    *source_y = RenderPostViewportPrefix.source_y;
    *source_right = RenderPostViewportPrefix.source_right;
    *source_bottom = RenderPostViewportPrefix.source_bottom;
    *dest_x = RenderPostViewportPrefix.dest_x;
    *dest_y = RenderPostViewportPrefix.dest_y;
    *dest_right = RenderPostViewportPrefix.dest_right;
    *dest_bottom = RenderPostViewportPrefix.dest_bottom;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f2270
void RenderPostViewportReset(void) {
    f32 height = (f32)PS2_VREZ_H;
    f32 width = (f32)PS2_VREZ_W;
    NuVpSetRegions(0.0f, 0.0f, width, height, 0.0f, 0.0f, width, height);
}

// GLOBAL: LEGOINDY 0x029dde2c
extern i32 g_unk029dde2c;
// GLOBAL: LEGOINDY 0x029f23ec
extern i32 g_unk029f23ec;
// GLOBAL: LEGOINDY 0x029f2304
extern u32 g_unk029f2304;

void NuRndrRoundDownTo24(u32 *a, i32 b);

void FUN_006c5bf0(i32 mode);

// FUNCTION: LEGOINDY 0x006f22c0
void FUN_006f22c0(u32 *p, i32 b) {
    NuRndrRoundDownTo24(p, b);
    g_unk029dde2c++;
    FUN_006c5bf0(0);
    g_unk029f23ec = 0;
    g_unk029f2304 = (*p + 15) & ~15;
    *p = ((*p + 15) & ~15) + 0xc00;
}
struct RndrStripVtx_s;

i32 FUN_006f4ff0(RndrStripVtx_s *, void *, void *, i32);

struct PrimVtx_s {
    f32 x, y, z, c, u, v;
};

struct PrimStream_s {
    union {
        PrimVtx_s *vertex_ptr;
        u32 addr;
    };
};

// GLOBAL: LEGOINDY 0x029dde20
extern PrimStream_s *g_unk029dde20;
// GLOBAL: LEGOINDY 0x029dde24
extern i32 g_unk029dde24;

void FUN_006cc6a0(i32 a, i32 b, void *c, void *d);
// GLOBAL: LEGOINDY 0x029ddd03
extern u8 g_unk029ddd03;

// Not paired with a LIJ1 address: the functions here need it.
__declspec(noinline) static void FUN_006d52d0(u32 c) {
    if (g_unk029ddd03) {
        *(u32 *)&g_unk029dde20->vertex_ptr->c = ((c >> 16) & 0xff) + ((c & 0xff) << 16) + (c & 0xff000000) + (c & 0xff00);
    } else {
        *(u32 *)&g_unk029dde20->vertex_ptr->c = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) + ((c >> 17) & 0x7f) + (c & 0xff000000);
    }
}

void NuPrimFlushCount2(void);

#define OCC_POS(p)                                                                                                                         \
    {                                                                                                                                      \
        f32 py = (p)->y;                                                                                                                   \
        f32 pz = (p)->z;                                                                                                                   \
        g_unk029dde20->vertex_ptr->x = (p)->x;                                                                                             \
        g_unk029dde20->vertex_ptr->y = py;                                                                                                 \
        g_unk029dde20->vertex_ptr->z = pz;                                                                                                 \
        g_unk029dde20->vertex_ptr++;                                                                                                       \
        g_unk029dde24++;                                                                                                                   \
    }

// FUNCTION: LEGOINDY 0x006f2310
void OccluderDrawTriangle(NUVEC *a, NUVEC *b, NUVEC *c, i32 colour) {
    i32 packed = colour;
    FUN_006cc6a0(12, 5, 0, 0);
    FUN_006d52d0(packed);
    OCC_POS(a);
    FUN_006d52d0(packed);
    OCC_POS(b);
    FUN_006d52d0(packed);
    OCC_POS(c);
    NuPrimFlushCount2();
}

// FUNCTION: LEGOINDY 0x006f2410
void OccluderDrawTriangleOutline(f32 *a, f32 *b, f32 *c, i32 colour) {
    i32 packed = colour;
    FUN_006cc6a0(15, 5, 0, 0);
    FUN_006d52d0(packed);
    OCC_POS((PrimVtx_s *)a);
    FUN_006d52d0(packed);
    OCC_POS((PrimVtx_s *)b);
    FUN_006d52d0(packed);
    OCC_POS((PrimVtx_s *)c);
    FUN_006d52d0(packed);
    OCC_POS((PrimVtx_s *)a);
    NuPrimFlushCount2();
}

// FUNCTION: LEGOINDY 0x006f2560
void FUN_006f2560(NUVEC *points, u32 count, i32 colour, i32 closed) {
    i32 packed = colour;
    FUN_006cc6a0(15, 5, 0, 0);
    for (u32 i = 0; i < count; i++) {
        FUN_006d52d0(packed);
        OCC_POS(&points[i]);
    }
    if (closed) {
        FUN_006d52d0(packed);
        OCC_POS(&points[0]);
    }
    NuPrimFlushCount2();
}

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

struct RndrLineVtx2d_s {
    f32 x, y;
    char pad0[8];
    u32 colour;
    f32 u, v;
};

// FUNCTION: LEGOINDY 0x006f2630
void FUN_006f2630(i32 x0, i32 y0, i32 x1, i32 y1, u32 colour, void *material) {
    u32 packed = colour;
    PrimVtx_s *o;
    FUN_006cc500(14, 7, material);
    FUN_006d52d0(packed);
    o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ((f32)(x0 * 0.0625), (f32)(y0 * 0.0625), 0.0f);
    FUN_006d52d0(packed);
    o = g_unk029dde20->vertex_ptr;
    o->u = 1.0f;
    o->v = 1.0f;
    NuPrim2DAddXYZ((f32)(x1 * 0.0625), (f32)(y1 * 0.0625), 0.0f);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f2780
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material) {
    FUN_006cc500(16, 7, material);
    PrimVtx_s *o = g_unk029dde20->vertex_ptr;
    o->u = u0;
    o->v = v0;
    FUN_006d52d0(colour);
    NuPrim2DAddXYZ(x, y, z);
    o = g_unk029dde20->vertex_ptr;
    o->u = u1;
    o->v = v1;
    FUN_006d52d0(colour);
    y += height;
    x += width;
    NuPrim2DAddXYZ(x, y, z);
    NuPrimFlushCount();
}

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

// FUNCTION: LEGOINDY 0x006f2830
extern "C" void NuRndrRect2d(f32 x, f32 y, f32 z, f32 width, f32 height, u32 colour, void *material) {
    PrimVtx_s *o;
    FUN_006cc500(16, 7, material);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(x, y, z);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 1.0f;
    o->v = 1.0f;
    NuPrim2DAddXYZ(x + width, y + height, z);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f28d0
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material) {
    f32 fx = (f32)(x * 0.0625);
    f32 fy = (f32)(y * 0.0625);
    FUN_006cc500(16, 7, material);
    FUN_006d52d0(colour);
    PrimVtx_s *o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 1.0f;
    o->v = 1.0f;
    fy = (f32)(h * 0.0625) + fy;
    fx = (f32)(w * 0.0625) + fx;
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f29a0
void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material) {
    FUN_006cc500(16, 7, material);
    PrimVtx_s *o = g_unk029dde20->vertex_ptr;
    o->u = u0;
    o->v = v0;
    FUN_006d52d0(colour);
    NuPrim2DAddXYZ(x, y, 0.0f);
    o = g_unk029dde20->vertex_ptr;
    o->u = u1;
    o->v = v1;
    FUN_006d52d0(colour);
    y += height;
    x += width;
    NuPrim2DAddXYZ(x, y, 0.0f);
    NuPrimFlushCount();
}

struct RndrVtx3d_s {
    f32 x, y, z;
    char pad0[0xc];
    u32 colour;
    f32 u, v;
};

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

// FUNCTION: LEGOINDY 0x006f2a50
void NuRndrRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material) {
    f32 fx = (f32)(x * 0.0625);
    f32 fy = (f32)(y * 0.0625);
    FUN_006cc500(16, 7, material);
    PrimVtx_s *o = g_unk029dde20->vertex_ptr;
    o->u = u0;
    o->v = v0;
    FUN_006d52d0(colour);
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    o = g_unk029dde20->vertex_ptr;
    o->u = u1;
    o->v = v1;
    FUN_006d52d0(colour);
    fy = (f32)(h * 0.0625) + fy;
    fx = (f32)(w * 0.0625) + fx;
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f2b30
i32 FUN_006f2b30(f32 *p, void *material, i32 count) {
    FUN_006cc500(14, 7, material);
    for (i32 i = 0; i < count; i++) {
        FUN_006d52d0(0xffffffff);
        PrimVtx_s *o = g_unk029dde20->vertex_ptr;
        o->u = 0.0f;
        o->v = 0.0f;
        NuPrim2DAddXYZ(p[0] * 0.0625, p[1] * 0.0625, 0.0f);
        p += 7;
    }
    NuPrimFlushCount();
    return 1;
}

// FUNCTION: LEGOINDY 0x006f2bc0
void FUN_006f2bc0(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material) {
    f64 k = 0.0625;
    f32 fx = (f32)(x * k);
    f32 fy = (f32)(y * k);
    f32 fw = (f32)(w * k);
    f32 fh = (f32)(h * k);
    PrimVtx_s *o;
    FUN_006cc500(15, 7, material);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 1.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(fx + fw, fy, 0.0f);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 1.0f;
    o->v = 1.0f;
    NuPrim2DAddXYZ(fx + fw, fy + fh, 0.0f);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 1.0f;
    NuPrim2DAddXYZ(fx, fy + fh, 0.0f);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f2d20
void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *material) {
    f32 sx = (f32)((f64)x * 0.0625);
    f32 sy = (f64)y * 0.0625;
    f32 sw = (f64)w * 0.0625;
    f32 sh = (f64)h * 0.0625;
    PrimVtx_s *vertex;
    FUN_006cc500(13, 7, material);
    FUN_006d52d0(colours[0]);
    vertex = g_unk029dde20->vertex_ptr;
    vertex->u = 0.0f;
    vertex->v = 0.0f;
    NuPrim2DAddXYZ(sx, sy, 0.0f);
    FUN_006d52d0(colours[1]);
    vertex = g_unk029dde20->vertex_ptr;
    vertex->u = 1.0f;
    vertex->v = 0.0f;
    NuPrim2DAddXYZ(sx + sw, sy, 0.0f);
    FUN_006d52d0(colours[2]);
    vertex = g_unk029dde20->vertex_ptr;
    vertex->u = 0.0f;
    vertex->v = 1.0f;
    NuPrim2DAddXYZ(sx, sy + sh, 0.0f);
    FUN_006d52d0(colours[3]);
    vertex = g_unk029dde20->vertex_ptr;
    vertex->u = 1.0f;
    vertex->v = 1.0f;
    NuPrim2DAddXYZ(sx + sw, sy + sh, 0.0f);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f2e50
i32 NuRndrLine3d(RndrVtx3d_s *vertices, void *material, void *matrix) {
    FUN_006cc6a0(14, 7, material, matrix);
    FUN_006d52d0(vertices[0].colour);
    {
        f32 u = vertices[0].u;
        f32 v = vertices[0].v;
        PrimVtx_s *output = g_unk029dde20->vertex_ptr;
        output->u = u;
        output->v = v;
        f32 x = vertices[0].x;
        f32 y = vertices[0].y;
        f32 z = vertices[0].z;
        g_unk029dde20->vertex_ptr->x = x;
        g_unk029dde20->vertex_ptr->y = y;
        g_unk029dde20->vertex_ptr->z = z;
        g_unk029dde20->vertex_ptr++;
        ++g_unk029dde24;
    }
    FUN_006d52d0(vertices[1].colour);
    {
        f32 u = vertices[1].u;
        f32 v = vertices[1].v;
        PrimVtx_s *output = g_unk029dde20->vertex_ptr;
        output->u = u;
        output->v = v;
        f32 x = vertices[1].x;
        f32 y = vertices[1].y;
        f32 z = vertices[1].z;
        g_unk029dde20->vertex_ptr->x = x;
        g_unk029dde20->vertex_ptr->y = y;
        g_unk029dde20->vertex_ptr->z = z;
        g_unk029dde20->vertex_ptr++;
        ++g_unk029dde24;
    }
    NuPrimFlushCount2();
    return 1;
}

#define GRID_VTX(vx, vy, vz)                                                                                                               \
    {                                                                                                                                      \
        g_unk029dde20->vertex_ptr->x = (vx);                                                                                               \
        g_unk029dde20->vertex_ptr->y = (vy);                                                                                               \
        g_unk029dde20->vertex_ptr->z = (vz);                                                                                               \
        g_unk029dde20->vertex_ptr++;                                                                                                       \
        g_unk029dde24++;                                                                                                                   \
    }

// FUNCTION: LEGOINDY 0x006f2f30
void FUN_006f2f30(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, u32 colour) {
    FUN_006cc6a0(14, 5, NULL, &numtx_identity.m00);
    FUN_006d52d0(colour);
    PrimVtx_s *o = g_unk029dde20->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    GRID_VTX(x0, y0, z0);
    FUN_006d52d0(colour);
    o = g_unk029dde20->vertex_ptr;
    o->u = 1.0f;
    o->v = 1.0f;
    GRID_VTX(x1, y1, z1);
    NuPrimFlushCount2();
}

// FUNCTION: LEGOINDY 0x006f2fd0
void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, i32 colour) {
    FUN_006cc6a0(14, 5, NULL, &numtx_identity.m00);
    FUN_006d52d0(colour);
    g_unk029dde20->vertex_ptr->x = x0;
    g_unk029dde20->vertex_ptr->y = y0;
    g_unk029dde20->vertex_ptr->z = z0;
    *(u32 *)g_unk029dde20 += 0x18;
    ++g_unk029dde24;
    FUN_006d52d0(colour);
    g_unk029dde20->vertex_ptr->x = x1;
    g_unk029dde20->vertex_ptr->y = y1;
    g_unk029dde20->vertex_ptr->z = z1;
    *(u32 *)g_unk029dde20 += 0x18;
    ++g_unk029dde24;
    NuPrimFlushCount2();
}

// FUNCTION: LEGOINDY 0x006f3060
void FUN_006f3060(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material, i32 z) {
    f32 fx = (f32)(x * 0.0625);
    f32 fy = (f32)(y * 0.0625);
    f32 fz = (f32)(z * 5.960465188081798e-08);
    FUN_006cc500(16, 7, material);
    PrimVtx_s *o = g_unk029dde20->vertex_ptr;
    o->u = u0;
    o->v = v0;
    FUN_006d52d0(colour);
    NuPrim2DAddXYZ(fx, fy, fz);
    o = g_unk029dde20->vertex_ptr;
    o->u = u1;
    o->v = v1;
    FUN_006d52d0(colour);
    fy = (f32)(h * 0.0625) + fy;
    fx = (f32)(w * 0.0625) + fx;
    NuPrim2DAddXYZ(fx, fy, fz);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f3150
void FUN_006f3150(i32 *pos, f32 *uv, i32 count, u32 colour, void *material) {
    i32 i;
    i32 component;
    FUN_006cc500(14, 7, material);
    for (i = 0, component = 0; i < count; ++i, component += 2) {
        FUN_006d52d0(colour);
        if (uv != NULL) {
            f32 v = uv[component + 1];
            PrimVtx_s *vertex = g_unk029dde20->vertex_ptr;
            vertex->u = uv[component];
            vertex->v = v;
        }
        NuPrim2DAddXYZ((f64)pos[component] * 0.0625, (f64)pos[component + 1] * 0.0625, 0.0f);
    }
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f3210
void FUN_006f3210(i32 *pos, f32 *uv, i32 count, u32 colour, void *material) {
    i32 i;
    i32 component;
    FUN_006cc500(13, 7, material);
    for (i = 0, component = 0; i < count; ++i, component += 2) {
        FUN_006d52d0(colour);
        if (uv != NULL) {
            f32 v = uv[component + 1];
            PrimVtx_s *vertex = g_unk029dde20->vertex_ptr;
            vertex->u = uv[component];
            vertex->v = v;
        }
        NuPrim2DAddXYZ((f64)pos[component] * 0.0625, (f64)pos[component + 1] * 0.0625, 0.0f);
    }
    NuPrimFlushCount();
}

void Unk_006d46c0(void);

// FUNCTION: LEGOINDY 0x006f32d0
void Unk_006f32d0(void) {
    Unk_006d46c0();
}

// FUNCTION: LEGOINDY 0x006f32e0
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 *colours, numtl_s *material) {
    f64 k = 0.0625;
    f32 fx = (f32)(x * k);
    f32 fy = (f32)(y * k);
    f32 fw = (f32)(w * k);
    f32 fh = (f32)(h * k);
    PrimVtx_s *o;
    FUN_006cc500(13, 7, material);
    FUN_006d52d0(colours[0]);
    o = g_unk029dde20->vertex_ptr;
    o->u = u0;
    o->v = v0;
    NuPrim2DAddXYZ(fx, fy, 0.0f);
    FUN_006d52d0(colours[1]);
    o = g_unk029dde20->vertex_ptr;
    o->u = u1;
    o->v = v0;
    NuPrim2DAddXYZ(fx + fw, fy, 0.0f);
    FUN_006d52d0(colours[2]);
    o = g_unk029dde20->vertex_ptr;
    o->u = u0;
    o->v = v1;
    NuPrim2DAddXYZ(fx, fy + fh, 0.0f);
    FUN_006d52d0(colours[3]);
    o = g_unk029dde20->vertex_ptr;
    o->u = u1;
    o->v = v1;
    NuPrim2DAddXYZ(fx + fw, fy + fh, 0.0f);
    NuPrimFlushCount();
}

#define SET_COLOUR_INLINE(col)                                                                                                             \
    if (g_unk029ddd03) {                                                                                                                   \
        *(u32 *)&g_unk029dde20->vertex_ptr->c = (((col) & 0xff) << 16) + ((col) & 0xff000000) + (((col) >> 16) & 0xff) + ((col) & 0xff00); \
    } else {                                                                                                                               \
        *(u32 *)&g_unk029dde20->vertex_ptr->c =                                                                                            \
            (((col) & 0xfe) << 15) + ((col) & 0xff000000) + (((col) >> 1) & 0x7f00) + (((col) >> 17) & 0x7f);                              \
    }

// FUNCTION: LEGOINDY 0x006f3430
void FUN_006f3430(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *material, i32 z) {
    f64 k = 0.0625;
    f32 fx = (f32)(x * k);
    f32 fy = (f32)(y * k);
    f32 fw = (f32)(w * k);
    f32 fh = (f32)(h * k);
    f32 fz = (f32)(z * (f64)(1.0f / 16777215.0f));
    FUN_006cc500(13, 7, material);
    FUN_006d52d0(colours[0]);
    NuPrim2DAddXYZ(fx, fy, fz);
    FUN_006d52d0(colours[1]);
    NuPrim2DAddXYZ(fx + fw, fy, fz);
    FUN_006d52d0(colours[2]);
    NuPrim2DAddXYZ(fx, fy + fh, fz);
    FUN_006d52d0(colours[3]);
    NuPrim2DAddXYZ(fx + fw, fy + fh, fz);
    NuPrimFlushCount();
}

// FUNCTION: LEGOINDY 0x006f3540
void NuRndrSphereMtx(void *matrix, u32 colour, i32 segments, void *material) {
    f32 step = (f32)(65536.0 / segments);
    f32 theta = 0.0f;
    i32 ring;
    i32 i;
    f32 angle;
    f32 radius;
    FUN_006cc6a0(15, 5, material, matrix);
    for (ring = 0; ring < segments / 2; ++ring) {
        i32 t = (i32)theta;
        f32 sin_theta = NuSinApprox(t);
        f32 cos_theta = NuCosApprox(t);
        angle = 0.0f;
        for (i = 0; i <= segments; ++i) {
            i32 a = (i32)angle;
            radius = NuSinApprox(a);
            SET_COLOUR_INLINE(colour)
            g_unk029dde20->vertex_ptr->x = radius * sin_theta;
            g_unk029dde20->vertex_ptr->y = NuCosApprox(a);
            g_unk029dde20->vertex_ptr->z = radius * cos_theta;
            g_unk029dde20->vertex_ptr++;
            g_unk029dde24++;
            angle += step;
        }
        theta += step;
    }
    NuPrimFlushCount2();
    theta = step;
    for (ring = 1; ring < segments / 2; ++ring) {
        i32 t = (i32)theta;
        radius = NuSinApprox(t);
        f32 y = NuCosApprox(t);
        angle = 0.0f;
        FUN_006cc6a0(15, 5, material, matrix);
        for (i = 0; i <= segments; ++i) {
            i32 a;
            SET_COLOUR_INLINE(colour)
            a = (i32)angle;
            g_unk029dde20->vertex_ptr->x = NuSinApprox(a) * radius;
            g_unk029dde20->vertex_ptr->y = y;
            g_unk029dde20->vertex_ptr->z = NuCosApprox(a) * radius;
            g_unk029dde20->vertex_ptr++;
            g_unk029dde24++;
            angle += step;
        }
        NuPrimFlushCount2();
        theta += step;
    }
}

#define BOX_VTX(px, py_, pz_)                                                                                                              \
    FUN_006d52d0(packed);                                                                                                                  \
    {                                                                                                                                      \
        f32 py = (py_);                                                                                                                    \
        f32 pz = (pz_);                                                                                                                    \
        g_unk029dde20->vertex_ptr->x = (px);                                                                                               \
        g_unk029dde20->vertex_ptr->y = py;                                                                                                 \
        g_unk029dde20->vertex_ptr->z = pz;                                                                                                 \
        g_unk029dde20->vertex_ptr++;                                                                                                       \
        g_unk029dde24++;                                                                                                                   \
    }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f3840
void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix, u32 colour) {
    u32 packed = colour;
    FUN_006cc6a0(15, 5, 0, matrix);
    BOX_VTX(minimum->x, minimum->y, minimum->z)
    BOX_VTX(minimum->x, maximum->y, minimum->z)
    BOX_VTX(maximum->x, maximum->y, minimum->z)
    BOX_VTX(maximum->x, minimum->y, minimum->z)
    BOX_VTX(minimum->x, minimum->y, minimum->z)
    BOX_VTX(minimum->x, minimum->y, maximum->z)
    BOX_VTX(minimum->x, maximum->y, maximum->z)
    BOX_VTX(maximum->x, maximum->y, maximum->z)
    BOX_VTX(maximum->x, minimum->y, maximum->z)
    BOX_VTX(minimum->x, minimum->y, maximum->z)
    NuPrimFlushCount2();
    FUN_006cc6a0(14, 5, 0, matrix);
    BOX_VTX(minimum->x, maximum->y, minimum->z)
    BOX_VTX(minimum->x, maximum->y, maximum->z)
    BOX_VTX(maximum->x, maximum->y, minimum->z)
    BOX_VTX(maximum->x, maximum->y, maximum->z)
    BOX_VTX(maximum->x, minimum->y, minimum->z)
    BOX_VTX(maximum->x, minimum->y, maximum->z)
    NuPrimFlushCount2();
}

struct __declspec(align(16)) BoxCorner {
    f32 x, y, z, w;
};

// GLOBAL: LEGOINDY 0x008695a0
extern u16 g_unk008695a0[36];
// GLOBAL: LEGOINDY 0x008695e8
extern u16 cubeEdgeIndices[24];
// GLOBAL: LEGOINDY 0x029e4d38
extern void *g_unk029e4d38;

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

// FUNCTION: LEGOINDY 0x006f3cd0
void FUN_006f3cd0(NUVEC *min, NUVEC *max, numtx_s *matrix, u32 colour) {
    BoxCorner corners[8];
    numtx_s copy;
    i32 i;
    corners[0].x = min->x;
    corners[0].y = min->y;
    corners[0].z = min->z;
    corners[0].w = 1.0f;
    corners[1].x = min->x;
    corners[1].y = max->y;
    corners[1].z = min->z;
    corners[1].w = 1.0f;
    corners[2].x = max->x;
    corners[2].y = max->y;
    corners[2].z = min->z;
    corners[2].w = 1.0f;
    corners[3].x = max->x;
    corners[3].y = min->y;
    corners[3].z = min->z;
    corners[3].w = 1.0f;
    corners[4].x = min->x;
    corners[4].y = min->y;
    corners[4].z = max->z;
    corners[4].w = 1.0f;
    corners[5].x = min->x;
    corners[5].y = max->y;
    corners[5].z = max->z;
    corners[5].w = 1.0f;
    corners[6].x = max->x;
    corners[6].y = max->y;
    corners[6].z = max->z;
    corners[6].w = 1.0f;
    corners[7].x = max->x;
    corners[7].y = min->y;
    corners[7].z = max->z;
    corners[7].w = 1.0f;
    for (i = 0; i < 8; ++i) {
        corners[i].w = 1.0f;
        copy.m00 = matrix->m00;
        copy.m01 = matrix->m01;
        copy.m02 = matrix->m02;
        copy.m03 = matrix->m03;
        copy.m10 = matrix->m10;
        copy.m11 = matrix->m11;
        copy.m12 = matrix->m12;
        copy.m13 = matrix->m13;
        copy.m20 = matrix->m20;
        copy.m21 = matrix->m21;
        copy.m22 = matrix->m22;
        copy.m23 = matrix->m23;
        copy.m30 = matrix->m30;
        copy.m31 = matrix->m31;
        copy.m32 = matrix->m32;
        copy.m33 = matrix->m33;
        NuVecMtxTransform((nuvec_s *)&corners[i], (nuvec_s *)&corners[i], &copy);
    }
    FUN_006cc6a0(12, 5, g_unk029e4d38, 0);
    u32 alpha = colour & 0xff000000;
    i32 off = 0;
    do {
        u16 idx = *(u16 *)((u8 *)g_unk008695a0 + off);
        if (g_unk029ddd03) {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = ((colour & 0xff) << 16) + alpha + ((colour >> 16) & 0xff) + (colour & 0xff00);
        } else {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = ((colour & 0xfe) << 15) + alpha + ((colour >> 1) & 0x7f00) + ((colour >> 17) & 0x7f);
        }
        OCC_POS(&corners[(i16)idx]);
        off += 2;
    } while (off != 0x48);
    NuPrimFlushCount2();
    FUN_006cc6a0(14, 5, g_unk029e4d38, 0);
    off = 0;
    do {
        u16 idx = *(u16 *)((u8 *)cubeEdgeIndices + off);
        if (g_unk029ddd03) {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = 0xffffffff;
        } else {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = 0xff7f7f7f;
        }
        OCC_POS(&corners[(i16)idx]);
        off += 2;
    } while (off != 0x30);
    NuPrimFlushCount2();
}

// GLOBAL: LEGOINDY 0x00869c58
extern u16 g_unk00869c58[36];
// GLOBAL: LEGOINDY 0x00869c28
extern u16 g_unk00869c28[24];

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void ScaleCornerTo(BoxCorner *out, const BoxCorner *v, f32 s) {
    BoxCorner t;
    t.x = v->x * s;
    t.y = v->y * s;
    t.z = v->z * s;
    out->x = t.x;
    out->y = t.y;
    out->z = t.z;
    out->w = t.w;
}

// FUNCTION: LEGOINDY 0x006f4010
void FUN_006f4010(numtx_s *matrix, f32 fov, f32 aspect, f32 near_dist, f32 far_dist, u32 colour) {
    BoxCorner corners[8];
    numtx_s copy;
    i32 i;
    i32 off;
    f32 half = fov * 0.5;
    i32 angle = (i32)(half * 182.04444885253906);
    f32 y = NuSinApprox(angle) * near_dist / NuCosApprox(angle);
    f32 x = y * aspect;
    f32 scale = far_dist / near_dist;
    corners[0].x = -x;
    corners[0].y = -y;
    corners[0].z = near_dist;
    corners[0].w = 1.0f;
    corners[1].x = -x;
    corners[1].y = y;
    corners[1].z = near_dist;
    corners[1].w = 1.0f;
    corners[2].x = x;
    corners[2].y = y;
    corners[2].z = near_dist;
    corners[2].w = 1.0f;
    corners[3].x = x;
    corners[3].y = -y;
    corners[3].z = near_dist;
    corners[3].w = 1.0f;
    ScaleCornerTo(&corners[4], &corners[0], scale);
    ScaleCornerTo(&corners[5], &corners[1], scale);
    ScaleCornerTo(&corners[6], &corners[2], scale);
    ScaleCornerTo(&corners[7], &corners[3], scale);
    for (i = 0; i < 8; ++i) {
        corners[i].w = 1.0f;
        copy.m00 = matrix->m00;
        copy.m01 = matrix->m01;
        copy.m02 = matrix->m02;
        copy.m03 = matrix->m03;
        copy.m10 = matrix->m10;
        copy.m11 = matrix->m11;
        copy.m12 = matrix->m12;
        copy.m13 = matrix->m13;
        copy.m20 = matrix->m20;
        copy.m21 = matrix->m21;
        copy.m22 = matrix->m22;
        copy.m23 = matrix->m23;
        copy.m30 = matrix->m30;
        copy.m31 = matrix->m31;
        copy.m32 = matrix->m32;
        copy.m33 = matrix->m33;
        NuVecMtxTransform((nuvec_s *)&corners[i], (nuvec_s *)&corners[i], &copy);
    }
    FUN_006cc6a0(12, 5, g_unk029e4d38, 0);
    u32 alpha = colour & 0xff000000;
    off = 0;
    do {
        u16 idx = *(u16 *)((u8 *)g_unk00869c58 + off);
        if (g_unk029ddd03) {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = ((colour & 0xff) << 16) + alpha + ((colour >> 16) & 0xff) + (colour & 0xff00);
        } else {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = ((colour & 0xfe) << 15) + alpha + ((colour >> 1) & 0x7f00) + ((colour >> 17) & 0x7f);
        }
        OCC_POS(&corners[(i16)idx]);
        off += 2;
    } while (off != 0x48);
    NuPrimFlushCount2();
    FUN_006cc6a0(14, 5, g_unk029e4d38, 0);
    off = 0;
    do {
        u16 idx = *(u16 *)((u8 *)g_unk00869c28 + off);
        if (g_unk029ddd03) {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = 0xffffffff;
        } else {
            *(u32 *)&g_unk029dde20->vertex_ptr->c = 0xff7f7f7f;
        }
        OCC_POS(&corners[(i16)idx]);
        off += 2;
    } while (off != 0x30);
    NuPrimFlushCount2();
}

#define AXP(X, Y, Z)                                                                                                                       \
    {                                                                                                                                      \
        g_unk029dde20->vertex_ptr->x = (X);                                                                                                \
        g_unk029dde20->vertex_ptr->y = (Y);                                                                                                \
        g_unk029dde20->vertex_ptr->z = (Z);                                                                                                \
        *(u32 *)g_unk029dde20 += 0x18;                                                                                                     \
        ++g_unk029dde24;                                                                                                                   \
    }

// FUNCTION: LEGOINDY 0x006f4460
void NuRndrAxisBright(void *matrix, f32 length, i32 brightness) {
    f32 base = length * 0.8f;
    f32 width = length * 0.1f;
    i32 red = (i32)(0xff000000u | (brightness & 0xff));
    i32 green = (i32)(0xff000000u | ((brightness & 0xff) << 8));
    i32 blue = (i32)(0xff000000u | ((brightness & 0xff) << 16));
    FUN_006cc6a0(14, 5, NULL, matrix);
    FUN_006d52d0(red);
    AXP(0, 0, 0)
    FUN_006d52d0(red);
    AXP(length, 0, 0)
    FUN_006d52d0(green);
    AXP(0, 0, 0)
    FUN_006d52d0(green);
    AXP(0, length, 0)
    FUN_006d52d0(blue);
    AXP(0, 0, 0)
    FUN_006d52d0(blue);
    AXP(0, 0, length)
    NuPrimFlushCount2();
    FUN_006cc6a0(15, 5, NULL, matrix);
    FUN_006d52d0(red);
    AXP(base, -width, 0)
    FUN_006d52d0(red);
    AXP(length, 0, 0)
    FUN_006d52d0(red);
    AXP(base, width, 0)
    NuPrimFlushCount2();
    FUN_006cc6a0(15, 5, NULL, matrix);
    FUN_006d52d0(green);
    AXP(0, base, width)
    FUN_006d52d0(green);
    AXP(0, length, 0)
    FUN_006d52d0(green);
    AXP(0, base, -width)
    NuPrimFlushCount2();
    FUN_006cc6a0(15, 5, NULL, matrix);
    FUN_006d52d0(blue);
    AXP(0, width, base)
    FUN_006d52d0(blue);
    AXP(0, 0, length)
    FUN_006d52d0(blue);
    AXP(0, -width, base)
    NuPrimFlushCount2();
}

// FUNCTION: LEGOINDY 0x006f47f0
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material) {
    f32 base = length * 0.8f;
    f32 width = length * 0.1f;
    FUN_006cc6a0(14, 5, material, matrix);
    FUN_006d52d0(0xff0000ff);
    AXP(0, 0, 0)
    FUN_006d52d0(0xff0000ff);
    AXP(length, 0, 0)
    FUN_006d52d0(0xff00ff00);
    AXP(0, 0, 0)
    FUN_006d52d0(0xff00ff00);
    AXP(0, length, 0)
    FUN_006d52d0(0xffff0000);
    AXP(0, 0, 0)
    FUN_006d52d0(0xffff0000);
    AXP(0, 0, length)
    NuPrimFlushCount2();
    FUN_006cc6a0(15, 5, material, matrix);
    FUN_006d52d0(0xff0000ff);
    AXP(base, -width, 0)
    FUN_006d52d0(0xff0000ff);
    AXP(length, 0, 0)
    FUN_006d52d0(0xff0000ff);
    AXP(base, width, 0)
    NuPrimFlushCount2();
    FUN_006cc6a0(15, 5, material, matrix);
    FUN_006d52d0(0xff00ff00);
    AXP(0, base, width)
    FUN_006d52d0(0xff00ff00);
    AXP(0, length, 0)
    FUN_006d52d0(0xff00ff00);
    AXP(0, base, -width)
    NuPrimFlushCount2();
    FUN_006cc6a0(15, 5, material, matrix);
    FUN_006d52d0(0xffff0000);
    AXP(0, width, base)
    FUN_006d52d0(0xffff0000);
    AXP(0, 0, length)
    FUN_006d52d0(0xffff0000);
    AXP(0, -width, base)
    NuPrimFlushCount2();
}

// FUNCTION: LEGOINDY 0x006f4b80
extern "C" void NuRndrGrid(NUVEC *centre, NUVEC *size, i32 columns, i32 rows) {
    numtx_s matrix = numtx_identity;
    f32 dx;
    f32 dz;
    f32 pos;
    i32 i;
    matrix.m30 = centre->x;
    matrix.m31 = 0.0f;
    matrix.m32 = centre->z;
    matrix.m00 = (f32)(size->x * 0.5);
    matrix.m11 = 1.0f;
    matrix.m22 = (f32)(size->z * 0.5);
    dx = (f32)(2.0 / columns);
    dz = (f32)(2.0 / rows);
    FUN_006cc6a0(14, 5, NULL, &matrix);
    pos = -1.0f;
    for (i = 0; i <= columns; ++i) {
        FUN_006d52d0(0xff00ff00);
        GRID_VTX(pos, 0.0f, -1.0f);
        FUN_006d52d0(0xff00ff00);
        GRID_VTX(pos, 0.0f, 1.0f);
        pos += dx;
    }
    pos = -1.0f;
    for (i = 0; i <= rows; ++i) {
        SET_COLOUR_INLINE(0xff00ff00);
        GRID_VTX(-1.0f, 0.0f, pos);
        SET_COLOUR_INLINE(0xff00ff00);
        GRID_VTX(1.0f, 0.0f, pos);
        pos += dz;
    }
    NuPrimFlushCount2();
}

struct RndrStripVtx_s {
    NUVEC position;
    NUVEC normal;
    u32 colour;
    f32 u, v;
};

// FUNCTION: LEGOINDY 0x006f4ff0
i32 FUN_006f4ff0(RndrStripVtx_s *vertices, void *material, void *matrix, i32 count) {
    i32 i;
    if (count == 0) {
        return 1;
    }
    FUN_006cc6a0(13, 7, material, matrix);
    for (i = 0; i < count; ++i) {
        PrimVtx_s *output;
        f32 u;
        f32 v;
        f32 x;
        f32 y;
        f32 z;
        FUN_006d52d0(vertices[i].colour);
        u = vertices[i].u;
        v = vertices[i].v;
        output = g_unk029dde20->vertex_ptr;
        output->u = u;
        output->v = v;
        x = vertices[i].position.x;
        y = vertices[i].position.y;
        z = vertices[i].position.z;
        g_unk029dde20->vertex_ptr->x = x;
        g_unk029dde20->vertex_ptr->y = y;
        g_unk029dde20->vertex_ptr->z = z;
        g_unk029dde20->addr += sizeof(PrimVtx_s);
        ++g_unk029dde24;
    }
    NuPrimFlushCount2();
    return 1;
}

// FUNCTION: LEGOINDY 0x006f5090
i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix, void *material) {
    return FUN_006f4ff0((RndrStripVtx_s *)vertices, material, matrix, count);
}

// FUNCTION: LEGOINDY 0x006f50b0
extern "C" i32 NuRndrTri3dClip(RndrVtx3d_s *vertices, i32 count, void *matrix, void *material) {
    i32 i;
    if (count == 0) {
        return 1;
    }
    FUN_006cc6a0(12, 7, material, matrix);
    for (i = 0; i < count; ++i) {
        PrimVtx_s *o;
        f32 u;
        f32 v;
        f32 x;
        f32 y;
        f32 z;
        FUN_006d52d0(vertices[i].colour);
        u = vertices[i].u;
        v = vertices[i].v;
        o = g_unk029dde20->vertex_ptr;
        o->u = u;
        o->v = v;
        x = vertices[i].x;
        y = vertices[i].y;
        z = vertices[i].z;
        g_unk029dde20->vertex_ptr->x = x;
        g_unk029dde20->vertex_ptr->y = y;
        g_unk029dde20->vertex_ptr->z = z;
        g_unk029dde20->addr += sizeof(PrimVtx_s);
        ++g_unk029dde24;
    }
    NuPrimFlushCount2();
    return 1;
}

extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOINDY 0x006f5150
void NuRndrSphere(NUVEC *centre, f32 radius, i32 colour, f32 vertical_scale) {
    f64 radius_squared = radius * radius;
    i32 band;
    i32 angle;
    for (band = 0; band < 8; ++band) {
        f32 lower_radius;
        f32 upper_radius;
        f32 lower_y;
        f32 upper_y;
        if (band < 4) {
            lower_radius = NuSinApprox(band * 4096) * radius;
        } else {
            lower_radius = NuSinApprox((8 - band) * 4096) * radius;
        }
        if (band < 3) {
            upper_radius = NuSinApprox((band + 1) * 4096) * radius;
        } else {
            upper_radius = NuSinApprox((7 - band) * 4096) * radius;
        }
        lower_y = NuFsqrt((f32)(radius_squared - lower_radius * lower_radius)) * vertical_scale;
        upper_y = NuFsqrt((f32)(radius_squared - upper_radius * upper_radius)) * vertical_scale;
        if (band > 4) {
            lower_y = -lower_y;
        }
        if (band > 3) {
            upper_y = -upper_y;
        }
        lower_y += centre->y;
        upper_y += centre->y;
        for (angle = 0; angle < 65536; angle += 2048) {
            NuRndrLine3dDbg(centre->x + lower_radius * NuCosApprox(angle), lower_y, centre->z + lower_radius * NuSinApprox(angle),
                            centre->x + upper_radius * NuCosApprox(angle), upper_y, centre->z + upper_radius * NuSinApprox(angle), colour);
            NuRndrLine3dDbg(centre->x + lower_radius * NuCosApprox(angle), lower_y, centre->z + lower_radius * NuSinApprox(angle),
                            centre->x + lower_radius * NuCosApprox(angle + 2048), lower_y,
                            centre->z + lower_radius * NuSinApprox(angle + 2048), colour);
        }
    }
}

// FUNCTION: LEGOINDY 0x006f53c0
void NuRndrSphereEx(NUVEC *centre, f32 radius, i32 colour, f32 vertical_scale, i32 angle_step) {
    f64 radius_squared = radius * radius;
    i32 band;
    i32 angle;
    for (band = 0; band < 8; ++band) {
        f32 lower_radius;
        f32 upper_radius;
        f32 lower_y;
        f32 upper_y;
        if (band < 4) {
            lower_radius = NuSinApprox(band * 4096) * radius;
        } else {
            lower_radius = NuSinApprox((8 - band) * 4096) * radius;
        }
        if (band < 3) {
            upper_radius = NuSinApprox((band + 1) * 4096) * radius;
        } else {
            upper_radius = NuSinApprox((7 - band) * 4096) * radius;
        }
        lower_y = NuFsqrt((f32)(radius_squared - lower_radius * lower_radius)) * vertical_scale;
        upper_y = NuFsqrt((f32)(radius_squared - upper_radius * upper_radius)) * vertical_scale;
        if (band > 4) {
            lower_y = -lower_y;
        }
        if (band > 3) {
            upper_y = -upper_y;
        }
        lower_y += centre->y;
        upper_y += centre->y;
        for (angle = 0; angle < 65536; angle += angle_step) {
            NuRndrLine3dDbg(centre->x + lower_radius * NuCosApprox(angle), lower_y, centre->z + lower_radius * NuSinApprox(angle),
                            centre->x + upper_radius * NuCosApprox(angle), upper_y, centre->z + upper_radius * NuSinApprox(angle), colour);
            NuRndrLine3dDbg(centre->x + lower_radius * NuCosApprox(angle), lower_y, centre->z + lower_radius * NuSinApprox(angle),
                            centre->x + lower_radius * NuCosApprox(angle + angle_step), lower_y,
                            centre->z + lower_radius * NuSinApprox(angle + angle_step), colour);
        }
    }
}

// Same layout as RndrVtx3d_s, without its char array (which would add a
// security cookie).
struct Unk6f5630Vtx {
    f32 x, y, z;
    u32 pad0[3];
    u32 colour;
    f32 u, v;
};

// FUNCTION: LEGOINDY 0x006f5630
void FUN_006f5630(f32 x, f32 y, f32 z, f32 size) {
    Unk6f5630Vtx line[2];
    line[0].colour = 0xffffffff;
    line[1].colour = 0xffffffff;
    line[0].x = x - size;
    line[0].y = y;
    line[0].z = z;
    line[1].x = x + size;
    line[1].y = y;
    line[1].z = z;
    NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
    line[0].x = x;
    line[0].y = y - size;
    line[0].z = z;
    line[1].x = x;
    line[1].y = y + size;
    line[1].z = z;
    NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
    line[0].x = x;
    line[0].y = y;
    line[0].z = z - size;
    line[1].x = x;
    line[1].y = y;
    line[1].z = z + size;
    NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
}

#define MARKER_UV(pu, pv)                                                                                                                  \
    {                                                                                                                                      \
        PrimVtx_s *o = g_unk029dde20->vertex_ptr;                                                                                          \
        o->u = (pu);                                                                                                                       \
        o->v = (pv);                                                                                                                       \
    }

#define MARKER_VTX(corner)                                                                                                                 \
    {                                                                                                                                      \
        f32 px = e->x + (corner)[0];                                                                                                       \
        f32 py = e->y + (corner)[1];                                                                                                       \
        f32 pz = e->z + (corner)[2];                                                                                                       \
        g_unk029dde20->vertex_ptr->x = px;                                                                                                 \
        g_unk029dde20->vertex_ptr->y = py;                                                                                                 \
        g_unk029dde20->vertex_ptr->z = pz;                                                                                                 \
        g_unk029dde20->vertex_ptr++;                                                                                                       \
        g_unk029dde24++;                                                                                                                   \
    }

// Draws each queued marker (see FUN_lb1x0071ddc0) as a rotated flat square, then
// empties the queue.
// FUNCTION: LEGOINDY 0x006f57e0
void FUN_006f57e0(i32 material) {
    struct M {
        f32 x, y, z, r;
        i16 a;
        u16 b;
        i16 c;
        u16 d;
    };

    for (i32 i = 0; i < g_unk029f23ec; i++) {
        M *e = &((M *)g_unk029f2304)[i];
        f32 s = e->r;
        i32 alpha = e->a;
        f32 n = -s;
        f32 v[12];
        f32 m[16];
        v[0] = n;
        v[1] = 0.0f;
        v[2] = n;
        v[6] = s;
        v[7] = 0.0f;
        v[8] = n;
        v[3] = s;
        v[4] = 0.0f;
        v[5] = s;
        v[9] = n;
        v[10] = 0.0f;
        v[11] = s;
        NuMtxSetRotationY((numtx_s *)m, e->c);
        if (((M *)g_unk029f2304)[i].d != 0) {
            NuMtxRotateZ((numtx_s *)m, (i16)((M *)g_unk029f2304)[i].d);
        }
        if (((M *)g_unk029f2304)[i].b != 0) {
            NuMtxRotateX((numtx_s *)m, (i16)((M *)g_unk029f2304)[i].b);
        }
        NuVecMtxRotate((nuvec_s *)&v[0], (nuvec_s *)&v[0], (numtx_s *)m);
        NuVecMtxRotate((nuvec_s *)&v[6], (nuvec_s *)&v[6], (numtx_s *)m);
        NuVecMtxRotate((nuvec_s *)&v[3], (nuvec_s *)&v[3], (numtx_s *)m);
        NuVecMtxRotate((nuvec_s *)&v[9], (nuvec_s *)&v[9], (numtx_s *)m);
        FUN_006cc6a0(12, 7, (void *)material, 0);
        u32 colour = alpha << 24;
        FUN_006d52d0(colour);
        MARKER_UV(0.0f, 0.0f);
        MARKER_VTX(&v[0]);
        FUN_006d52d0(colour);
        MARKER_UV(1.0f, 0.0f);
        MARKER_VTX(&v[6]);
        FUN_006d52d0(colour);
        MARKER_UV(1.0f, 1.0f);
        MARKER_VTX(&v[3]);
        FUN_006d52d0(colour);
        MARKER_UV(0.0f, 0.0f);
        MARKER_VTX(&v[0]);
        FUN_006d52d0(colour);
        MARKER_UV(1.0f, 1.0f);
        MARKER_VTX(&v[3]);
        FUN_006d52d0(colour);
        MARKER_UV(0.0f, 1.0f);
        MARKER_VTX(&v[9]);
        NuPrimFlushCount2();
    }
    g_unk029f23ec = 0;
}
struct NuAngVecUnk;

void NuMtxSetRotateXYZUnk(numtx_s *m, NuAngVecUnk *a);

// FUNCTION: LEGOINDY 0x006f5b60
extern "C" void NuRndrSphereTRS(nuvec_s *translation, NuAngVecUnk *rotation, nuvec_s *scale, u32 colour, i32 segments, void *material) {
    numtx_s matrix;
    if (rotation != NULL) {
        NuMtxSetRotateXYZUnk(&matrix, rotation);
    } else {
        matrix = numtx_identity;
    }
    if (translation != NULL) {
        NuMtxTranslate(&matrix, translation);
    }
    if (scale != NULL) {
        NuMtxPreScale(&matrix, scale);
    }
    NuRndrSphereMtx(&matrix, colour, segments, material);
}

// FUNCTION: LEGOINDY 0x006f5be0
extern "C" void NuRndrAxisArrows(nuvec_s *position, void *unused, f32 length, void *material) {
    numtx_s matrix;
    NuMtxSetIdentity(&matrix);
    NuMtxTranslate(&matrix, position);
    NuRndrAxisArrowsMtx(&matrix, length, material);
}

struct __declspec(align(16)) CurveV4 {
    f32 x, y, z, w;
};

// The end of the last ribbon segment: its two corners (w of the first is the
// texture v) and the distance along the curve.
// GLOBAL: LEGOINDY 0x02a10870
static CurveV4 g_unk02a10870;
// GLOBAL: LEGOINDY 0x02a10880
static CurveV4 g_unk02a10880;
// GLOBAL: LEGOINDY 0x02a10890
static f32 g_unk02a10890;

extern i32 NuVideoGetAspect(void);

#define CURVE_VTX(px, py, pz, pu, pv)                                                                                                      \
    {                                                                                                                                      \
        FUN_006d52d0(colour);                                                                                                              \
        f32 v_ = (pv);                                                                                                                     \
        PrimVtx_s *o = g_unk029dde20->vertex_ptr;                                                                                          \
        o->u = (pu);                                                                                                                       \
        o->v = v_;                                                                                                                         \
        NuPrim2DAddXYZ(px, py, pz);                                                                                                        \
    }

// FUNCTION: LEGOINDY 0x006f5c20
static u8 _AddCurvePoint(CurveV4 *a, u8 draw, CurveV4 *c, f32 w, f32 *acc, f32 h, i32 flag, f32 s, u32 colour, f32 v0, f32 v1,
                         CurveV4 **out) {
    f32 aspect;
    switch (NuVideoGetAspect()) {
        case 1:
            aspect = 1.7777778f;
            break;
        case 2:
            aspect = 1.6f;
            break;
        default:
            aspect = 1.3333334f;
            break;
    }
    CurveV4 p = *a;
    CurveV4 q = *c;
    q.z = p.z;
    f32 step = s * (1.0f / h);
    if (a->z <= 0.0f || c->z <= 0.0f) {
        *acc += step;
        return 0;
    }
    if (s <= 0.0f) {
        *acc += step;
        return 0;
    }
    CurveV4 d;
    d.x = q.x - p.x;
    d.y = q.y - p.y;
    d.z = q.z - p.z;
    if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
        *acc += step;
        return 0;
    }
    NuVecNorm((nuvec_s *)&d, (nuvec_s *)&d);
    CurveV4 side;
    side.x = -d.y;
    side.y = d.x * aspect;
    side.z = 0.0f;
    NuVecNorm((nuvec_s *)&side, (nuvec_s *)&side);
    side.w = 1.0f;
    CurveV4 ra, rc;
    ra.x = NuFdiv(w, a->w);
    ra.y = ra.x;
    rc.x = NuFdiv(w, c->w);
    rc.y = rc.x;
    if (flag) {
        a = c;
        ra = rc;
        *acc += step;
    }
    p.x = a->x + ra.x * side.x;
    p.y = a->y + ra.y * side.y;
    p.z = a->z;
    q.x = a->x - ra.x * side.x;
    q.y = a->y - ra.y * side.y;
    q.z = a->z;
    if (*out) {
        (*out)->x = a->x;
        (*out)->y = a->y;
        (*out)->z = a->x + ra.x * side.x * 5.0;
        (*out)->w = a->y + ra.y * side.y * 5.0;
        (*out)++;
    }
    if (draw) {
        f32 start = v0 - g_unk02a10890;
        f32 t = (v1 - start) / g_unk02a10890;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            return 0;
        }
        p.x = (p.x - g_unk02a10880.x) * t + g_unk02a10880.x;
        p.y = (p.y - g_unk02a10880.y) * t + g_unk02a10880.y;
        p.z = (p.z - g_unk02a10880.z) * t + g_unk02a10880.z;
        q.x = (q.x - g_unk02a10870.x) * t + g_unk02a10870.x;
        q.y = (q.y - g_unk02a10870.y) * t + g_unk02a10870.y;
        q.z = (q.z - g_unk02a10870.z) * t + g_unk02a10870.z;
        *acc = (*acc - g_unk02a10870.w) * t + g_unk02a10870.w;
        CURVE_VTX(g_unk02a10880.x, g_unk02a10880.y, g_unk02a10880.z, 0.0f, g_unk02a10870.w);
        CURVE_VTX(p.x, p.y, p.z, 0.0f, *acc);
        CURVE_VTX(g_unk02a10870.x, g_unk02a10870.y, g_unk02a10870.z, 1.0f, g_unk02a10870.w);
        CURVE_VTX(g_unk02a10870.x, g_unk02a10870.y, g_unk02a10870.z, 1.0f, g_unk02a10870.w);
        CURVE_VTX(p.x, p.y, p.z, 0.0f, *acc);
        CURVE_VTX(q.x, q.y, q.z, 1.0f, *acc);
    }
    g_unk02a10880 = p;
    g_unk02a10870 = q;
    g_unk02a10870.w = *acc;
    g_unk02a10890 = s;
    *acc += step;
    if (*acc > 4.0f && !flag) {
        *acc -= 4.0;
        g_unk02a10870.w -= 4.0;
    }
    return 1;
}

extern "C" void NuVec4MtxTransformVU0(CurveV4 *out, CurveV4 *in, void *m);
// GLOBAL: LEGOINDY 0x009784d0
extern u8 g_unk009784d0[64];
// GLOBAL: LEGOINDY 0x00973304
extern i32 g_unk00973304;
// GLOBAL: LEGOINDY 0x00b0b9f8
extern i32 g_unk00b0b9f8[];

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

// Not paired with a LIJ1 address: the functions here need it.
static f32 NuFabs(f32 f) {
    f32 r;
    *(u32 *)&r = *(u32 *)&f & 0x7fffffff;
    return r;
}

// Not paired with a LIJ1 address: the functions here need it.
static void NuVecSubInline(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

// Not paired with a LIJ1 address: the functions here need it.
static f32 NuVecMagInline(f32 *v) {
    return NuFsqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

// Draws a ribbon along the points: a quadratic curve from the middle of one
// segment to the middle of the next, with the point between them as control.
// FUNCTION: LEGOINDY 0x006f61e0
extern "C" void NuRndrCurve(CurveV4 *pts, i32 count, i32 sub, f32 width, f32 h, void *material, u32 colour, f32 maxd) {
    if (maxd <= 0.0f) {
        maxd = 1000000.0f;
    }
    g_unk029dde2c++;
    FUN_006c5bf0(1);
    width = width / (f32)(g_unk00973304 >> 1);
    CurveV4 *out = 0;
    FUN_006cc500(12, 7, material);

    CurveV4 pos, spos, mid, smid, diff;
    f32 len;
    pos.x = pts[0].x;
    pos.y = pts[0].y;
    pos.z = pts[0].z;
    pos.w = 1.0f;
    NuVec4MtxTransformVU0(&spos, &pos, g_unk009784d0);
    len = NuFdiv(1.0f, NuFabs(spos.w));
    NuVecScale((nuvec_s *)&spos, (nuvec_s *)&spos, len);
    mid.x = (pts[1].x - pts[0].x) * 0.5 + pts[0].x;
    mid.y = (pts[1].y - pts[0].y) * 0.5 + pts[0].y;
    mid.z = (pts[1].z - pts[0].z) * 0.5 + pts[0].z;
    mid.w = 1.0f;
    NuVec4MtxTransformVU0(&smid, &mid, g_unk009784d0);
    len = NuFdiv(1.0f, NuFabs(smid.w));
    NuVecScale((nuvec_s *)&smid, (nuvec_s *)&smid, len);
    NuVecSubInline(&diff.x, &pos.x, &mid.x);
    len = NuVecMagInline(&diff.x);
    f32 acc = 0.0f;
    u8 draw = _AddCurvePoint(&spos, 0, &smid, width, &acc, h, 0, len, colour, 0.0f, maxd, &out);
    f32 dist = len + 0.0;
    i32 cnt = draw ? 6 : 0;
    f32 n = (f32)sub;
    f32 step = 1.0f / n;
    for (i32 i = 1; i < count - 1; i++) {
        CurveV4 ctl, sctl, next, snext, prev, cur;
        ctl.x = pts[i].x;
        ctl.y = pts[i].y;
        ctl.z = pts[i].z;
        ctl.w = 1.0f;
        NuVec4MtxTransformVU0(&sctl, &ctl, g_unk009784d0);
        len = NuFdiv(1.0f, NuFabs(sctl.w));
        NuVecScale((nuvec_s *)&sctl, (nuvec_s *)&sctl, len);
        next.x = (pts[i + 1].x - pts[i].x) * 0.5 + pts[i].x;
        next.y = (pts[i + 1].y - pts[i].y) * 0.5 + pts[i].y;
        next.z = (pts[i + 1].z - pts[i].z) * 0.5 + pts[i].z;
        next.w = 1.0f;
        NuVec4MtxTransformVU0(&snext, &next, g_unk009784d0);
        len = NuFdiv(1.0f, NuFabs(snext.w));
        NuVecScale((nuvec_s *)&snext, (nuvec_s *)&snext, len);
        NuVecSubInline(&diff.x, &mid.x, &next.x);
        len = NuVecMagInline(&diff.x) / n;
        prev = smid;
        f32 t = 1.0f - step;
        for (i32 j = 0; j < sub; j++) {
            f32 u = 1.0f - t;
            f32 tt = t * t;
            f32 uu = u * u;
            f64 tu = 2.0f * t * u;
            cur.x = smid.x * tt + sctl.x * tu + snext.x * uu;
            cur.y = smid.y * tt + sctl.y * tu + snext.y * uu;
            cur.z = smid.z * tt + sctl.z * tu + snext.z * uu;
            cur.w = smid.w * tt + sctl.w * tu + snext.w * uu;
            draw = _AddCurvePoint(&prev, draw, &cur, width, &acc, h, 0, len, colour, dist, maxd, &out);
            cnt += draw ? 6 : 0;
            dist += len;
            t -= step;
            prev = cur;
        }
        mid = next;
        smid = snext;
    }
    pos.x = pts[count - 1].x;
    pos.y = pts[count - 1].y;
    pos.z = pts[count - 1].z;
    pos.w = 1.0f;
    NuVec4MtxTransformVU0(&spos, &pos, g_unk009784d0);
    len = NuFdiv(1.0f, NuFabs(spos.w));
    NuVecScale((nuvec_s *)&spos, (nuvec_s *)&spos, len);
    NuVecSubInline(&diff.x, &mid.x, &pos.x);
    len = NuVecMagInline(&diff.x);
    draw = _AddCurvePoint(&smid, draw, &spos, width, &acc, h, 1, len, colour, dist, maxd, &out);
    cnt += draw ? 6 : 0;
    if (cnt == 0) {
        for (i32 i = 0; i < 3; i++) {
            if (g_unk029ddd03) {
                *(u32 *)&g_unk029dde20->vertex_ptr->c = 0;
            } else {
                *(u32 *)&g_unk029dde20->vertex_ptr->c = 0;
            }
            PrimVtx_s *o = g_unk029dde20->vertex_ptr;
            o->u = 0.0f;
            o->v = 0.0f;
            NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
        }
    }
    NuPrimFlushCount();
    g_unk029dde2c--;
    FUN_006c5bf0(g_unk00b0b9f8[g_unk029dde2c]);
}

struct NUWIND {
    i32 texture_ids[8];  // 0x00
    i32 texture_ids2[8]; // 0x20
    u8 unk40[0x48 - 0x40];
    i32 current; // 0x48
    f32 unk4c;   // 0x4c
    f32 unk50;   // 0x50
    u8 unk54[0x58 - 0x54];
    f32 unk58; // 0x58
    u8 unk5c[0x64 - 0x5c];
    f32 unk64; // 0x64
    f32 unk68; // 0x68
    f32 unk6c; // 0x6c
    f32 unk70; // 0x70
    f32 unk74; // 0x74
};

// GLOBAL: LEGOINDY 0x00ae061c
extern NUWIND *g_unk00ae061c;

struct Unk6f6a30 {
    i32 a[8];
    i32 b[8];
    i32 f40;
    i32 f44;
    i32 f48;
    f32 f4c;
    f32 f50;
    f32 f54, f58, f5c, f60;
    f32 f64;
    f32 f68;
    f32 f6c;
    f32 f70;
    f32 f74;
};

// FUNCTION: LEGOINDY 0x006f6a30
void FUN_006f6a30(Unk6f6a30 *p) {
    if (p) {
        for (i32 i = 0; i < 8; i++) {
            p->a[i] = -1;
            p->b[i] = -1;
        }
        p->f4c = 1.0f;
        p->f40 = 0;
        p->f50 = 10.0f;
        p->f44 = 0;
        p->f48 = -1;
        p->f54 = 0.0f;
        p->f58 = 0.0f;
        p->f5c = 0.0f;
        p->f60 = 0.0f;
        p->f64 = 7.5f;
        p->f68 = 5.0f;
        p->f6c = 0.5f;
        p->f70 = 0.2f;
        p->f74 = 0.5f;
    }
}

// FUNCTION: LEGOINDY 0x006f6ac0
extern "C" void NuWindSetCurrent(NUWIND *wind, u32 index) {
    if (wind == NULL || index >= 8) {
        g_unk00ae061c = NULL;
    } else if (wind->texture_ids[index] >= 0) {
        wind->current = index;
        g_unk00ae061c = wind;
    }
}

// FUNCTION: LEGOINDY 0x006f6af0
void FUN_006f6af0(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 1.0f) {
            wind->unk4c = value;
        } else {
            wind->unk4c = 1.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6b20
void FUN_006f6b20(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 0.0f) {
            wind->unk50 = value;
        } else {
            wind->unk50 = 0.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6b50
void FUN_006f6b50(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 0.0f) {
            wind->unk58 = value;
        } else {
            wind->unk58 = 0.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6b80
void FUN_006f6b80(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 0.0f) {
            wind->unk64 = value;
        } else {
            wind->unk64 = 0.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6bb0
void FUN_006f6bb0(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 1.0f) {
            wind->unk68 = value;
        } else {
            wind->unk68 = 1.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6be0
void FUN_006f6be0(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 0.0f && value < 1.0f) {
            wind->unk6c = value;
        } else {
            wind->unk6c = 1.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6c10
void FUN_006f6c10(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 0.0f && value < 1.0f) {
            wind->unk70 = value;
        } else {
            wind->unk70 = 1.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6c40
void FUN_006f6c40(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 0.0f && value < 1.0f) {
            wind->unk74 = value;
        } else {
            wind->unk74 = 1.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x006f6c70
i32 FUN_006f6c70(NUWIND *wind) {
    if (wind != NULL && wind->current >= 0) {
        return wind->texture_ids[wind->current];
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006f6c90
i32 FUN_006f6c90(NUWIND *wind) {
    if (wind != NULL && wind->current >= 0) {
        return wind->texture_ids2[wind->current];
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006f6cb0
f32 FUN_006f6cb0(NUWIND *wind) {
    if (wind == NULL) {
        return 0.0f;
    }
    return wind->unk50;
}
