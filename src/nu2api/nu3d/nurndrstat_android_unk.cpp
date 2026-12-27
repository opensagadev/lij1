// nu2api/nu3d/nurndrstat_android_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuvec4_state.h"
#include <stddef.h>
#include <string.h>
// GLOBAL: LEGOINDY 0x00b1065c
extern i32 g_rndr_state_global_id;
// GLOBAL: LEGOINDY 0x00b1066e
extern u16 g_rndr_state_reflection_id;
// GLOBAL: LEGOINDY 0x00b108c8
extern i32 g_rndr_state_reflection;
// GLOBAL: LEGOINDY 0x00b108cc
extern void *g_rndr_state_reflection_state;

// FUNCTION: LEGOINDY 0x006c2380
void RndrStateSetReflection(i32 reflection) {
    g_rndr_state_reflection = reflection;
    g_rndr_state_global_id++;
    g_rndr_state_reflection_id++;
    g_rndr_state_reflection_state = NULL;
}

void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);
// GLOBAL: LEGOINDY 0x00b108d0
extern f32 g_rndr_fog_far_b108d0;
// GLOBAL: LEGOINDY 0x00b108d4
extern f32 g_rndr_fog_b108d4;
// GLOBAL: LEGOINDY 0x00b108d8
extern f32 g_rndr_fog_b108d8;

// FUNCTION: LEGOINDY 0x006c23b0
void Unk_006c23b0(f32 a, f32 b, f32 c) {
    g_rndr_fog_far_b108d0 = a;
    g_rndr_fog_b108d4 = b;
    g_rndr_state_global_id++;
    g_rndr_state_reflection_id++;
    g_rndr_state_reflection_state = NULL;
    g_rndr_fog_b108d8 = c;
}

struct PC_DL_FACEON_DRAW_PACKET {
    int pad0;
    u32 primitive_count;
    void *vertex_buffer;
    u32 first_vertex;
};

extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);

extern "C" void PCDeviceDrawPrimitive(u32 type, u32 start, u32 count);
// GLOBAL: LEGOINDY 0x00b108d0
extern f32 g_rndr_fog_far_b108d0;
// GLOBAL: LEGOINDY 0x00b108d4
extern f32 g_rndr_fog_b108d4;
// GLOBAL: LEGOINDY 0x00b108d8
extern f32 g_rndr_fog_b108d8;

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 FogFarOr(f32 zero, f32 v) {
    return v <= zero ? 30000.0f : v;
}

// FUNCTION: LEGOINDY 0x006c23f0
void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c) {
    f32 v = FogFarOr(0.0f, g_rndr_fog_far_b108d0);
    *a = v;
    *b = g_rndr_fog_b108d4;
    *c = g_rndr_fog_b108d8;
}

struct RndrMatView {
    char pad0[0x26c];
    u32 flags_26c;
    u32 flags_270;
};

extern RndrMatView *g_rndr_mat_lb1x_b1b_a7c;
extern f32 g_rndr_f_29de330;
extern i32 g_rndr_972e24;
struct RndrSizePacket;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

void NuRndrResetStreamBuffer(void);
// GLOBAL: LEGOINDY 0x00b1bd0c
extern VARIPTR g_stream_b1bd0c;
// GLOBAL: LEGOINDY 0x029d214c
static VARIPTR g_stream_29d214c = {0};
// GLOBAL: LEGOINDY 0x029ddd40
extern i32 g_stream_29ddd40;
// GLOBAL: LEGOINDY 0x029ddd44
extern i32 g_stream_29ddd44;
// GLOBAL: LEGOINDY 0x00b05f3c
extern char g_unk00b05f3c[];
// GLOBAL: LEGOINDY 0x0299424c
extern u32 g_stream_used_lb1x_299_3f78;
// GLOBAL: LEGOINDY 0x029d2138
extern u32 g_stream_max_used_29d2138;

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_006babb0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006babb0_rndr(void *p) {
    Unk_006babb0(p);
}

extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);
// GLOBAL: LEGOINDY 0x029ddbe0
extern int g_unk029ddbe0;

// FUNCTION: LEGOINDY 0x006c2440
void NuRndrResetStreamBuffer(void) {
    switch (g_stream_29ddd44) {
        case 0:
            *(u32 *)g_unk00b05f3c = g_stream_b1bd0c.addr;
            g_unk029ddbe0 = g_stream_b1bd0c.addr + g_stream_29ddd40;
            break;
        case 1:
            *(u32 *)g_unk00b05f3c = g_stream_29d214c.addr;
            g_unk029ddbe0 = g_stream_29d214c.addr + g_stream_29ddd40;
            break;
    }
    if (*(u32 *)g_unk00b05f3c & 15) {
        *(u32 *)g_unk00b05f3c = (*(u32 *)g_unk00b05f3c + 15) & ~15u;
    }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c24a0
void NuRndrSwapStreamBuffers(void) {
    switch (g_stream_29ddd44) {
        case 0:
            g_stream_used_lb1x_299_3f78 = *(u32 *)g_unk00b05f3c - g_stream_b1bd0c.addr;
            break;
        case 1:
            g_stream_used_lb1x_299_3f78 = *(u32 *)g_unk00b05f3c - g_stream_29d214c.addr;
            break;
    }
    if (g_stream_used_lb1x_299_3f78 > g_stream_max_used_29d2138) {
        g_stream_max_used_29d2138 = g_stream_used_lb1x_299_3f78;
    }
    if (g_stream_used_lb1x_299_3f78 > (u32)g_stream_29ddd40) {
        Unk_006babb0();
        DebugBreak();
    }
    g_stream_29ddd44 = (g_stream_29ddd44 + 1) % 2;
    NuRndrResetStreamBuffer();
}

// FUNCTION: LEGOINDY 0x006c2520
void NuRndrStreamInit(i32 size, VARIPTR *buffer) {
    if (buffer == NULL) {
        g_stream_b1bd0c.void_ptr = NuMemAllocFn(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nustream.cpp", 0x78);
        g_stream_29d214c.void_ptr = NuMemAllocFn(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nustream.cpp", 0x79);
    } else {
        g_stream_b1bd0c.addr = (buffer->addr + 31) & ~31u;
        buffer->addr = (g_stream_b1bd0c.addr + size + 31) & ~31u;
        g_stream_29d214c.addr = buffer->addr;
        buffer->addr += size;
    }
    g_stream_29ddd40 = size;
    g_stream_29ddd44 = 0;
    memset(g_stream_b1bd0c.void_ptr, 0, size);
    memset(g_stream_29d214c.void_ptr, 0, size);
    NuRndrResetStreamBuffer();
}

struct RndrQ4 {
    u32 a, b, c, d;
};

extern u32 g_rndr_b10d40, g_rndr_b109c4, g_rndr_b109c8, g_rndr_b109cc;
extern i32 g_rndr_29ddcd0;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_rndr_29dcc5c;
extern i32 g_rndr_973300;

// Not paired with a LIJ1 address: the functions here need it.
static void SetDepthMode(i32 mode) {
    g_rndr_973300 = mode;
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

extern u8 g_unk00922a14;
extern f32 g_unklb1x009a195c;
extern i32 g_unk009d1f3c;

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_006bc6d0(i32 mode, u32 arg) {
    if (g_unk00922a14 != 0 && g_unk009d1f3c == mode && mode != 10) {
        return;
    }
    PCDeviceSetRenderState(0xce, 0);
    switch (mode) {
        case 0:
        case 15:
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
        case 10:
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(0xf, 1);
            PCDeviceSetRenderState(0x18, arg);
            PCDeviceSetRenderState(0x19, 7);
            break;
    }
    g_unk009d1f3c = mode;
}

struct Unklb1x_6eb_e80Mat {
    char pad0[0x40];
    u32 attribs;
};

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
// GLOBAL: LEGOINDY 0x029d2144
extern void *g_unk029d2144;
// GLOBAL: LEGOINDY 0x029ddcd0
extern u8 *g_unk029ddcd0;

struct Unk006c25b0Prim {
    i32 type;
    char pad4[0x14 - 4];
    u32 start;
    u32 count;
};

// FUNCTION: LEGOINDY 0x006c25b0
void Unk_006c25b0(Unk006c25b0Prim *p) {
    if (p != NULL && g_unk029ddcd0 != NULL && (FUN_0066a6a0() != 0 || g_unk029ddcd0[0x99] == 0xa8 || g_unk029ddcd0[0x99] == 0xab) &&
        p->count != 0) {
        PCDeviceSetStreamSource(0, g_unk029d2144, 0, 0x18);
        switch (p->type) {
            case 16:
                if (p->count > 2) {
                    PCDeviceDrawPrimitive(4, p->start, p->count / 3);
                }
                break;
            case 15:
                if (p->count > 1) {
                    PCDeviceDrawPrimitive(3, p->start, p->count - 1);
                }
                break;
            case 13:
                if (p->count > 2) {
                    PCDeviceDrawPrimitive(5, p->start, p->count - 2);
                }
                break;
            case 14:
                if (p->count > 1) {
                    PCDeviceDrawPrimitive(2, p->start, p->count >> 1);
                }
                break;
            case 12:
                if (p->count > 2) {
                    PCDeviceDrawPrimitive(4, p->start, p->count / 3);
                }
                break;
            case 18: {
                f32 size = 32.0f;
                PCDeviceSetRenderState(0x9a, *(u32 *)&size);
                PCDeviceDrawPrimitive(1, p->start, p->count);
                size = 1.0f;
                PCDeviceSetRenderState(0x9a, *(u32 *)&size);
                break;
            }
        }
    }
}

void FUN_lb1x00714f20(i32 a, f32 *v);

void FUN_0066a370(i32 a, i32 b, i32 c, i32 d);
extern i32 g_unk009cc4c4;

// FUNCTION: LEGOINDY 0x006c2bb0
void NuDisplayListShadowTransform(void *data) {
    f32 *m = (f32 *)data;
    f32 saved33 = m[15];
    f32 saved23 = m[11];
    m[15] = 1.0f;
    m[11] = 0.0f;
    FUN_0066a310(0x11, m);
    m[15] = saved33;
    m[11] = saved23;
}

// FUNCTION: LEGOINDY 0x006c2bf0
void NuDisplayListShadowTransformTranspose(void *data) {
    f32 *m = (f32 *)data;
    f32 saved33 = m[15];
    f32 saved32 = m[14];
    m[15] = 1.0f;
    m[14] = 0.0f;
    FUN_0066a370(0x11, 0, 1, (i32)m);
    m[15] = saved33;
    m[14] = saved32;
}
struct ShaderParamTableView;

void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index, i32 first_element, i32 count, const f32 *values);

// Not paired with a LIJ1 address: the functions here need it.
static void NuPtlDmaSlotsExhausted006e40e0(...) {
    i32 length;
    i32 *out = &length;
    *out = 0;
}

// FUNCTION: LEGOINDY 0x006c2c30
void NuDisplayListSkinPalette(void *arg) {
    i32 count = *(i32 *)arg;
    f32 *elements = (f32 *)((char *)arg + 4);
    ShaderParamTableView *shader = (ShaderParamTableView *)FUN_0066a6a0();
    if (shader != NULL) {
        if (count > 8) {
            NuPtlDmaSlotsExhausted006e40e0();
        }
        ShaderParamSetValuesByIndex(shader, 0x18, 0, count, elements);
    }
}

// FUNCTION: LEGOINDY 0x006c2c60
void NuDisplayListDrawFaceOn(void *arg) {
    PC_DL_FACEON_DRAW_PACKET *packet = (PC_DL_FACEON_DRAW_PACKET *)arg;
    if (packet == NULL) {
        return;
    }
    PCDeviceSetStreamSource(0, packet->vertex_buffer, 0, 32);
    PCDeviceDrawPrimitive(4, packet->first_vertex, packet->primitive_count * 2u);
}

struct RndrVec5View {
    i32 w0;
    f32 w4;
    f32 w8;
    f32 wc;
    f32 w10;
};

extern i32 g_rndr_29dcc5c;
extern u32 g_rndr_b10d40, g_rndr_b109c4, g_rndr_b109c8, g_rndr_b109cc;

struct RndrFaceMtx {
    f32 m[16];
};

struct RndrFaceVec4 {
    f32 x, y, z, w;
};

struct RndrFaceMat {
    char pad0[0x40];
    u32 attribs;
};

extern i32 g_rndr_973300;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
struct nuvec_s;
struct nuvec4_s;

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

struct Unklb1x_6ec_540Lights {
    f32 v[7][4];
};

struct Unklb1x_6ec_540Mat {
    char pad0[0x26c];
    u32 flags;
};

#define RNDR_MAX(a, b) ((a) > (b) ? (a) : (b))

struct RndrTexView {
    char pad0[0x7c];
    void *resource;
};

struct RndrTexState006ec890 {
    i32 mode;
    i32 tex;
    i32 tex_ids[3];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
};

extern i32 g_unk009cc4c4;
// GLOBAL: LEGOINDY 0x029963e4
extern i32 g_unk029963e4;

struct Unk6bc810 {
    i32 enabled;
    i32 color;
    f32 f8, fc, f10, f14;
};

struct Unklb1x006ec850State {
    Unk6bc810 tex;
    i32 f18;
};

struct numtx_s;

struct FaceOnPacket_6c2c90 {
    f32 world[16];
    f32 magnitude; // 0x40
    f32 face_on[16];
};

struct FaceOnVec_6c2c90 {
    f32 x, y, z, w;
};

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern "C" void NuMtxTranspose(numtx_s *m, numtx_s *source);
extern i32 g_rndr_973300;
// GLOBAL: LEGOINDY 0x00b10d40
extern FaceOnVec_6c2c90 g_unk00b10d40; // the tint

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c2c90
extern "C" void NuDisplayListFaceOnTransform(void *arg) {
    f32 *packet;
    FaceOnVec_6c2c90 values;
    FaceOnVec_6c2c90 tint;
    f32 opacity;
    f32 *matrix = (f32 *)arg;
    packet = matrix;
    values.x = matrix[12];
    values.y = matrix[13];
    values.z = matrix[14];
    values.w = 1.0f;
    matrix[12] = 0.0f;
    matrix[13] = 0.0f;
    matrix[14] = 0.0f;
    opacity = matrix[15];
    matrix[15] = 1.0f;
    NuMtxTranspose((numtx_s *)matrix, (numtx_s *)matrix);
    PCDeviceSetVertexShaderConstantsF(0x50, matrix, 4);
    packet += 16;
    PCDeviceSetVertexShaderConstantsF(0x59, &values.x, 1);
    values.x = *packet;
    packet++;
    values.y = 1.0f;
    values.z = values.w = 0.0f;
    PCDeviceSetVertexShaderConstantsF(0x54, &values.x, 1);
    NuMtxTranspose((numtx_s *)packet, (numtx_s *)packet);
    PCDeviceSetVertexShaderConstantsF(0x55, packet, 4);
    tint = g_unk00b10d40;
    if (opacity < 1.0f) {
        tint.w *= opacity;
        g_rndr_973300 = 1;
        PCDeviceSetRenderState(7, 1);
        PCDeviceSetRenderState(0xe, 0);
        PCDeviceSetRenderState(0x17, 4);
        // The count is 4 registers for one tint.
        PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
    } else {
        SetDepthMode((*(u32 *)((u8 *)g_unk029ddcd0 + 0x40) >> 14) & 3);
        PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
    }
}

// FUNCTION: LEGOINDY 0x006c3130
void Unk_006c3130(i32 value) {
    g_unk029963e4 = value;
}

struct RndrTexParamslb1x006eca90 {
    i32 tex_ids[3];
    f32 a;
    f32 b;
};

// FUNCTION: LEGOINDY 0x006c33c0
void Unk_006c33c0(void) {
}

// FUNCTION: LEGOINDY 0x006c33d0
int Unk_ReturnOne_006c33d0(void) {
    return 1;
}

struct RndrSizePacket {
    char pad0[8];
    i32 b8;
    i32 bc;
};

// FUNCTION: LEGOINDY 0x006c33e0
void Unk_006c33e0(void) {
}

// GLOBAL: LEGOINDY 0x00972e34
extern i32 g_dwa_limit;
// GLOBAL: LEGOINDY 0x00972e38
extern i32 g_dwa_count;
// GLOBAL: LEGOINDY 0x00972e70
extern i32 DwaWeightCapacity, DwaPointerCapacity, DwaBlockCapacity, DwaEnabled, DwaBlockCount, DwaStreamCapacity;
// GLOBAL: LEGOINDY 0x029739f0
extern char DwaBlockTable[0x400];

// FUNCTION: LEGOINDY 0x006c3420
void NuRndrDwaInit(void) {
    DwaWeightCapacity = 0x4000;
    DwaPointerCapacity = 0x4000;
    DwaBlockCapacity = 0x2000;
    DwaEnabled = 1;
    DwaBlockCount = 0;
    g_dwa_limit = 0xef00;
    g_dwa_count = 0x800;
    memset(DwaBlockTable, 0, sizeof(DwaBlockTable));
    DwaStreamCapacity = 0x2000;
}
struct numtx_s;

void NuMtxSetIdentity(numtx_s *m);

void NuRndrInitGeneric(void);

struct RndrEntry28 {
    u16 v;
    char pad[0x26];
};

// GLOBAL: LEGOINDY 0x029ddba0
extern numtx_s g_rndr_mtx_29ddba0;
// GLOBAL: LEGOINDY 0x029ddd60
extern i32 g_rndr_29ddd5c, g_rndr_29ddd60;

struct RndrV3 {
    f32 x, y, z;
};

// GLOBAL: LEGOINDY 0x029ddd20
extern RndrV3 g_rndr_29ddd20;
// GLOBAL: LEGOINDY 0x029f4284
extern f32 g_rndr_29f4280, g_rndr_29f4284;
// GLOBAL: LEGOINDY 0x02996860
extern u32 g_rndr_2996860;
// GLOBAL: LEGOINDY 0x00b0ba68
extern RndrEntry28 g_rndr_entries_b0ba68[32];

// FUNCTION: LEGOINDY 0x006c3480
void NuRndrStateInit006c3480(void) {
    g_rndr_29ddd5c = 1;
    g_rndr_29ddd60 = 1;
    NuMtxSetIdentity(&g_rndr_mtx_29ddba0);
    RndrV3 v;
    v.x = 0.0f;
    v.y = -0.75f;
    v.z = -0.75f;
    g_rndr_29ddd20 = v;
    g_rndr_29f4280 = 4.0f;
    g_rndr_29f4284 = 6.0f;
    g_rndr_2996860 = 0x101010;
    for (i32 i = 0; i < 32; i++) {
        g_rndr_entries_b0ba68[i].v = 0;
    }
    NuRndrInitGeneric();
}

// FUNCTION: LEGOINDY 0x006c3520
void Unk_006c3520(void) {
}

// GLOBAL: LEGOINDY 0x00972e34
extern i32 g_dwa_limit;
// GLOBAL: LEGOINDY 0x00972e38
extern i32 g_dwa_count;
// GLOBAL: LEGOINDY 0x00b05fc0
extern void *g_dwa_pool[];
// GLOBAL: LEGOINDY 0x029f3bcc
extern i32 g_unk029f3bcc;

// FUNCTION: LEGOINDY 0x006c3530
i32 Unk_006c3530(void) {
    return g_unk029f3bcc;
}

// GLOBAL: LEGOINDY 0x02996880
extern u32 g_unk02996880;
// GLOBAL: LEGOINDY 0x029ddda4
extern i32 g_unk029ddda4;

// FUNCTION: LEGOINDY 0x006c3540
void PCFogSetColour(u32 colour) {
    g_unk02996880 = colour & 0xffffff;
    PCDeviceSetRenderState(0x22, colour);
    g_unk029ddda4 = 0;
}

// FUNCTION: LEGOINDY 0x006c3570
void Unk_006c3570(u32 value) {
    PCDeviceSetRenderState(0x26, value);
}

// FUNCTION: LEGOINDY 0x006c3580
void PCFogSuppressColour(void) {
    if (g_unk029ddda4 == 0) {
        PCDeviceSetRenderState(0x22, 0);
    }
    g_unk029ddda4 = 1;
}

// FUNCTION: LEGOINDY 0x006c35a0
void PCFogRestoreColour(void) {
    if (g_unk029ddda4 != 0) {
        PCDeviceSetRenderState(0x22, g_unk02996880);
        g_unk029ddda4 = 0;
    }
}

// FUNCTION: LEGOINDY 0x006c35d0
void PCFogSetRange(u32 start, u32 end) {
    PCDeviceSetRenderState(0x24, start);
    PCDeviceSetRenderState(0x25, end);
}

// FUNCTION: LEGOINDY 0x006c35f0
void Unk_006c35f0(u32 value) {
    PCDeviceSetRenderState(0x26, value);
}

// GLOBAL: LEGOINDY 0x029ddda0
extern i32 PCFogEnabled;

// FUNCTION: LEGOINDY 0x006c3600
i32 PCFogSetEnabled(i32 enable) {
    i32 previous = PCFogEnabled;
    PCFogEnabled = enable != 0;
    PCDeviceSetRenderState(0x1c, PCFogEnabled);
    return previous;
}

// FUNCTION: LEGOINDY 0x006c3630
i32 Unk_006c3630(void) {
    Unk_006babb0();
    return 0;
}

// FUNCTION: LEGOINDY 0x006c3640
void Unk_006c3640(void) {
}

// FUNCTION: LEGOINDY 0x006c3650
void Unk_006c3650(void) {
}

// FUNCTION: LEGOINDY 0x006c3660
void Unk_006c3660(void) {
}

typedef struct DWA_WEIGHT_BLOCK { // size 0x208
    u32 unknown_00[2];            // 0x000
    f32 values[128];              // 0x008
} DWA_WEIGHT_BLOCK;

extern DWA_WEIGHT_BLOCK DwaWeightPool[0xef00];

extern i32 rndr_blend_shape_deformer_wt_cnt;

void PCGraphicsError(...);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c3670
DWA_WEIGHT_BLOCK *NuRndrCreateBlendShapeDeformerWeightsArray(i32 count) {
    i32 clear_bytes = count * 4 + 0x204;
    DWA_WEIGHT_BLOCK *result;
    rndr_blend_shape_deformer_wt_cnt -= clear_bytes;
    if (rndr_blend_shape_deformer_wt_cnt < 0) {
        PCGraphicsError();
        return NULL;
    }
    result = &DwaWeightPool[rndr_blend_shape_deformer_wt_cnt];
    memset(result, 0, clear_bytes);
    return result;
}

// FUNCTION: LEGOINDY 0x006c36b0
void **NuRndrCreateBlendShapeDWAPointers(i32 count) {
    g_dwa_count -= count;
    if (g_dwa_limit < 0) {
        Unk_006babb0();
        return NULL;
    }
    return &g_dwa_pool[g_dwa_count];
}

// FUNCTION: LEGOINDY 0x006c36e0
void Unk_006c36e0(void) {
}

// FUNCTION: LEGOINDY 0x006c36f0
void Unk_006c36f0(void) {
}

// FUNCTION: LEGOINDY 0x006c3700
void Unk_006c3700(void) {
}

struct RndrClearVec {
    f32 x, y, z;
};

struct RENDERER_CLEAR_RECORD {
    RndrClearVec position;
    f32 start_radius;
    f32 end_radius;
    f32 radius;
    u32 colour;
    u32 current_colour;
    i16 active;
    i16 duration;
    i16 extra_bytes;
};

// GLOBAL: LEGOINDY 0x00b0ba48
extern RENDERER_CLEAR_RECORD RendererClearRecords[32];

// FUNCTION: LEGOINDY 0x006c3710
void RendererClearAdd(RndrClearVec *position, f32 start_radius, f32 end_radius, i32 duration, u32 colour, i32 extra) {
    for (i32 i = 0; i < 32; i++) {
        if (RendererClearRecords[i].active == 0) {
            position->y += 0.01f;
            RendererClearRecords[i].position = *position;
            RendererClearRecords[i].start_radius = start_radius;
            RendererClearRecords[i].radius = start_radius;
            RendererClearRecords[i].end_radius = end_radius;
            RendererClearRecords[i].active = duration;
            RendererClearRecords[i].duration = duration;
            RendererClearRecords[i].colour = colour;
            RendererClearRecords[i].current_colour = 0;
            RendererClearRecords[i].extra_bytes = extra * 4;
            return;
        }
    }
}

// FUNCTION: LEGOINDY 0x006c37c0
void Unk_006c37c0(void) {
}

// FUNCTION: LEGOINDY 0x006c37d0
void RendererClearUpdate(i32 frames) {
    for (i32 i = 0; i < 32; i++) {
        RENDERER_CLEAR_RECORD *record = &RendererClearRecords[i];
        if (record->active != 0) {
            record->active -= frames;
            if (record->active <= 0) {
                record->active = 0;
            } else {
                f32 t = (f32)record->active / record->duration;
                f32 fade;
                record->radius = (record->start_radius - record->end_radius) * t + record->end_radius;
                if (t > 0.75f) {
                    fade = (1.0f - t) * 4.0f;
                } else {
                    fade = t * 1.3333334f;
                }
                record->current_colour = ((u32)((record->colour >> 24) * fade) << 24) + (record->colour & 0xffffff);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006c38d0
void Unk_006c38d0(void) {
}

// GLOBAL: LEGOINDY 0x00972e98
extern f32 g_unk00972e98;
// GLOBAL: LEGOINDY 0x02996864
extern u32 g_unk02996864;

// FUNCTION: LEGOINDY 0x006c38e0
void NuRndrFxSet(f32 height, u32 colour) {
    u32 swapped = colour >> 24;
    g_unk00972e98 = height;
    swapped = (swapped << 8) + (colour & 0xff);
    u32 green = (colour >> 8) & 0xff;
    swapped = (swapped << 8) + green;
    i32 packed = (swapped << 8) + ((colour >> 16) & 0xff);
    g_unk02996864 = packed;
}

// GLOBAL: LEGOINDY 0x00972ea0
extern i32 g_unk00972ea0;

// FUNCTION: LEGOINDY 0x006c3920
void Unk_006c3920(i32 value) {
    g_unk00972ea0 = value;
}

// GLOBAL: LEGOINDY 0x00972e9c
extern f32 g_unk00972e9c;
// GLOBAL: LEGOINDY 0x029ddddc
extern f32 g_unk029ddddc;

// FUNCTION: LEGOINDY 0x006c3930
void NuRndrFxApplyHeight(i32 restore) {
    if (g_unk029ddddc != 0.0f) {
        g_unk00972e98 = g_unk029ddddc;
        g_unk02996864 = 0xc04080c0;
    }
    if (restore) {
        g_unk00972e98 = g_unk00972e9c;
    } else {
        g_unk00972e9c = g_unk00972e98;
    }
}

// GLOBAL: LEGOINDY 0x029ddde0
extern void *g_unk029ddde0;
// GLOBAL: LEGOINDY 0x029ddde4
extern i32 g_unk029ddde4;
// GLOBAL: LEGOINDY 0x0299686c
extern void *g_unk0299686c;
// GLOBAL: LEGOINDY 0x00b097cc
extern void *g_unk00b097cc;
// GLOBAL: LEGOINDY 0x00b097d0
extern u8 g_unk00b097d0[];
// GLOBAL: LEGOINDY 0x00b099d0
extern u8 g_unk00b099d0[];
// GLOBAL: LEGOINDY 0x029d2150
extern u8 g_unk029d2150[];
// GLOBAL: LEGOINDY 0x00b05f30
extern void *g_unk00b05f30;
// GLOBAL: LEGOINDY 0x00b05f38
extern void *g_unk00b05f38;
// GLOBAL: LEGOINDY 0x00b05ec8
extern i32 g_unk00b05ec8;
// GLOBAL: LEGOINDY 0x029ddc04
extern void *g_unklb1x029dcba8;
// GLOBAL: LEGOINDY 0x029d213c
extern void *g_unk029d213c;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c3980
i32 fun_lb1x005fe8b0(void *owner, i32 value) {
    if (g_unk029ddde0 != NULL) {
        Unk_006babb0();
    }
    g_unk029ddde0 = owner;
    g_unk0299686c = g_unk00b099d0;
    g_unk00b097cc = g_unk00b099d0;
    g_unk00b05f30 = g_unk029d2150;
    g_unk00b05f38 = g_unk029d2150;
    g_unk029ddde4 = value;
    g_unk00b05ec8 = 0;
    g_unklb1x029dcba8 = g_unk00b097d0;
    return 1;
}

// FUNCTION: LEGOINDY 0x006c39e0
i32 fun_lb1x005fe910(void *owner, i32 value, void *items, void *packets) {
    if (g_unk029ddde0 != NULL) {
        Unk_006babb0();
    }
    g_unk029ddde0 = owner;
    g_unk029ddde4 = value;
    g_unk00b05ec8 = 0;
    g_unk0299686c = items;
    g_unk00b097cc = items;
    g_unk00b05f30 = NULL;
    g_unk00b05f38 = NULL;
    Unk_006babb0();
    g_unklb1x029dcba8 = packets;
    g_unk029d213c = packets;
    return 1;
}

// FUNCTION: LEGOINDY 0x006c3a40
void *NuRndrGobj(void) {
    Unk_006babb0();
    return NULL;
}

void NuRndrStreamInit(i32 a, variptr_u *b);

void NuRndrStateInit006c3480(void);

// FUNCTION: LEGOINDY 0x006c3a50
void Unk_006c3a50(void) {
}

// FUNCTION: LEGOINDY 0x006c3a60
void Unk_006c3a60(void) {
}

void Unk_006babc0(void);

// FUNCTION: LEGOINDY 0x006c3a70
void Unk_006c3a70(void) {
    Unk_006babc0();
}

// FUNCTION: LEGOINDY 0x006c3a80
i32 Unk_006c3a80(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006c3a90
void FUN_006c3a90(i32 a, i32 b) {
    NuRndrStreamInit(a, (VARIPTR *)b);
    NuRndrStateInit006c3480();
}

// FUNCTION: LEGOINDY 0x006c3ab0
i32 Unk_006c3ab0(void) {
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c3ac0
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 alpha) {
    NuRndrClear(clear_flags, bottom_colour, alpha);
}

struct RndrVtx2d {
    f32 x, y, z, rhw; // 0x00
    u32 colour;       // 0x10
    f32 uv[2];        // 0x14
};

// GLOBAL: LEGOINDY 0x009cc3b4
extern void *g_unk009cc3b4;

extern "C" void PCDeviceSetVertexDeclaration(void *decl);

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride);
// GLOBAL: LEGOINDY 0x029ddd8c
extern i32 g_unk029ddd8c;

// FUNCTION: LEGOINDY 0x006c3ae0
void Unk_006c3ae0(i32 value) {
    g_unk029ddd8c = value;
}

// GLOBAL: LEGOINDY 0x029ddd88
extern i32 g_unk029ddd88;

// FUNCTION: LEGOINDY 0x006c3af0
void Unk_006c3af0(i32 value) {
    g_unk029ddd88 = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c3b00
void NuRndrRect2dUV(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour) {
    RndrVtx2d vertices[6];
    f32 right;
    f32 bottom;
    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[0].rhw = 1.0f;
    vertices[0].colour = colour;
    vertices[0].uv[0] = u0;
    vertices[0].uv[1] = v0;
    right = x + width;
    vertices[1].x = right;
    vertices[1].y = y;
    vertices[1].z = z;
    vertices[1].rhw = 1.0f;
    vertices[1].colour = colour;
    vertices[1].uv[0] = u1;
    vertices[1].uv[1] = v0;
    vertices[2].x = x;
    bottom = y + height;
    vertices[2].y = bottom;
    vertices[2].z = z;
    vertices[2].rhw = 1.0f;
    vertices[2].colour = colour;
    vertices[2].uv[0] = u0;
    vertices[2].uv[1] = v1;
    vertices[3].x = right;
    vertices[3].y = y;
    vertices[3].z = z;
    vertices[3].rhw = 1.0f;
    vertices[3].colour = colour;
    vertices[3].uv[0] = u1;
    vertices[3].uv[1] = v0;
    vertices[4].x = right;
    vertices[4].y = bottom;
    vertices[4].z = z;
    vertices[4].rhw = 1.0f;
    vertices[4].colour = colour;
    vertices[4].uv[0] = u1;
    vertices[4].uv[1] = v1;
    vertices[5].x = x;
    vertices[5].y = bottom;
    vertices[5].z = z;
    vertices[5].rhw = 1.0f;
    vertices[5].colour = colour;
    vertices[5].uv[0] = u0;
    vertices[5].uv[1] = v1;
    PCDeviceSetVertexDeclaration(g_unk009cc3b4);
    PCDeviceDrawPrimitiveUPPc(4, 2, vertices, sizeof(RndrVtx2d));
}

// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 PS2_REZ_W;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 PS2_REZ_H;
// GLOBAL: LEGOINDY 0x029e4bd0
extern f32 g_vpCurrentMinZ;

struct VPST_MAT {
    f32 m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
};

// GLOBAL: LEGOINDY 0x029f2468
extern VPST_MAT NuCameraScalingTemplate;

// FUNCTION: LEGOINDY 0x006c3c90
i32 Unk_006c3c90(void) {
    Unk_006babb0();
    return 0;
}

// FUNCTION: LEGOINDY 0x006c3ca0
void Unk_006c3ca0(void) {
    Unk_006babb0();
}

// FUNCTION: LEGOINDY 0x006c3cb0
void Unk_006c3cb0(void) {
}

// FUNCTION: LEGOINDY 0x006c3cc0
void Unk_006c3cc0(void) {
    Unk_006babb0();
}

// FUNCTION: LEGOINDY 0x006c3cd0
void Unk_006c3cd0(void) {
    Unk_006babb0();
}
struct Unk7108d0Hier;
struct numtx_s;

typedef numtx_s NUMTX;

i32 NuHGobjRndrMtxDwa(Unk7108d0Hier *hier, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints, void **weights, i32 flags);

// FUNCTION: LEGOINDY 0x006c3ce0
i32 Unk_006c3ce0(Unk7108d0Hier *hier, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints) {
    return NuHGobjRndrMtxDwa(hier, world, render_count, render_indices, joints, 0, 0);
}

// FUNCTION: LEGOINDY 0x006c3d10
void FUN_006c3d10(void) {
    Unk_006babc0();
}

// FUNCTION: LEGOINDY 0x006c3d20
void Unk_006c3d20(void) {
    Unk_006babb0();
}

// FUNCTION: LEGOINDY 0x006c3d30
void Unk_006c3d30(void) {
}

// FUNCTION: LEGOINDY 0x006c3d40
void Unk_006c3d40(void) {
}

// FUNCTION: LEGOINDY 0x006c3d50
void Unk_006c3d50(void) {
}

// FUNCTION: LEGOINDY 0x006c3d60
void Unk_006c3d60(void) {
}

// FUNCTION: LEGOINDY 0x006c3d70
void Unk_006c3d70(void) {
}

// FUNCTION: LEGOINDY 0x006c3d80
void Unk_006c3d80(void) {
}

// FUNCTION: LEGOINDY 0x006c3d90
void Unk_006c3d90(void) {
}

// FUNCTION: LEGOINDY 0x006c3da0
void NuLightSpotFadeSet(void) {
}

// FUNCTION: LEGOINDY 0x006c3db0
void Unk_006c3db0(void) {
}

// FUNCTION: LEGOINDY 0x006c3dc0
void Unk_006c3dc0(void) {
}

// FUNCTION: LEGOINDY 0x006c3dd0
void Unk_006c3dd0(void) {
}

// FUNCTION: LEGOINDY 0x006c3de0
i32 Unk_006c3de0(void) {
    return 1;
}

void FUN_006f3060(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material, i32 z);
// GLOBAL: LEGOINDY 0x029dddf0
extern void *g_unk029dddf0;

// FUNCTION: LEGOINDY 0x006c3df0
void NuRndrRectHook(i32, i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 colour, i32 z) {
    FUN_006f3060(x, y, width, height, u0, v0, u1, v1, colour, g_unk029dddf0, z);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x006c3e40
i32 NuRndrRectSetMaterial(void *stream, void *material) {
    g_unk029dddf0 = material;
    return 0;
}

// FUNCTION: LEGOINDY 0x006c3e50
void Unk_006c3e50(void) {
}

// FUNCTION: LEGOINDY 0x006c3e60
void Unk_006c3e60(void) {
}

// FUNCTION: LEGOINDY 0x006c3e70
i32 Unk_006c3e70(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006c3e80
void Unk_006c3e80(void) {
}

// FUNCTION: LEGOINDY 0x006c3e90
void Unk_006c3e90(void) {
}

// FUNCTION: LEGOINDY 0x006c3ea0
void Unk_ClearOut_006c3ea0(i32 *out) {
    *out = 0;
}

// FUNCTION: LEGOINDY 0x006c3eb0
void Unk_006c3eb0(i32 *unused) {
}

struct VpDevView {
    i32 x, y, width, height, min_z, max_z;
    f32 unk18, unk1c;
    f32 clip_min_x, clip_min_y, clip_max_x, clip_max_y;
    f32 projection_scale_x, projection_scale_y;
    f32 scissor_scale_x, scissor_scale_y;
};

struct VpRestoreViewport {
    i32 x, y;
    u32 width, height;
    i32 min_z, max_z;
};

// GLOBAL: LEGOINDY 0x029e4bc0
extern VpDevView vpCurrent_29e4bc0;
// GLOBAL: LEGOINDY 0x029ee680
extern VpDevView vpDevice_29ee680;
// GLOBAL: LEGOINDY 0x029df504
extern i32 vport_inval_29df504;

extern "C" void NuVpSubmit(const void *viewport);

// FUNCTION: LEGOINDY 0x006c3ec0
void NuVpRestore(void) {
    VpRestoreViewport viewport;
    vpCurrent_29e4bc0 = vpDevice_29ee680;
    viewport.x = vpDevice_29ee680.x;
    viewport.y = vpDevice_29ee680.y;
    viewport.width = vpDevice_29ee680.width;
    viewport.height = vpDevice_29ee680.height;
    viewport.min_z = vpDevice_29ee680.min_z;
    viewport.max_z = vpDevice_29ee680.max_z;
    viewport.width >>= 4;
    viewport.height >>= 4;
    NuVpSubmit(&viewport);
    vport_inval_29df504 = 1;
}

#define VP_MIN(a, b) ((a) < (b) ? (a) : (b))
#define VP_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOINDY 0x006c3f40
void NuVpSetClipRect(f32 min_x, f32 min_y, f32 max_x, f32 max_y) {
    f32 left = (f32)vpCurrent_29e4bc0.x;
    f32 top;
    vpCurrent_29e4bc0.clip_min_x = VP_MIN(VP_MAX(min_x, left), left + vpCurrent_29e4bc0.width * 0.0625);
    top = (f32)vpCurrent_29e4bc0.y;
    vpCurrent_29e4bc0.clip_min_y = VP_MIN(VP_MAX(min_y, top), top + vpCurrent_29e4bc0.height * 0.0625);
    vpCurrent_29e4bc0.clip_max_x = VP_MIN(VP_MAX(max_x, left), left + vpCurrent_29e4bc0.width * 0.0625);
    vpCurrent_29e4bc0.clip_max_y = VP_MIN(VP_MAX(max_y, top), top + vpCurrent_29e4bc0.height * 0.0625);
    vport_inval_29df504 = 1;
}

// GLOBAL: LEGOINDY 0x009786a0
extern numtx_s g_unk009786a0;

// FUNCTION: LEGOINDY 0x006c4100
void Unk_006c4100(void) {
    NuMtxSetIdentity(&g_unk009786a0);
}

// FUNCTION: LEGOINDY 0x006c4110
void NuVpBuildScalingTemplate(void) {
    f32 width = (f32)PS2_REZ_W;
    f32 height = (f32)PS2_REZ_H;
    f32 min_z = g_vpCurrentMinZ;
    NuCameraScalingTemplate.m00 = width * 0.5;
    NuCameraScalingTemplate.m01 = 0.0f;
    NuCameraScalingTemplate.m02 = 0.0f;
    NuCameraScalingTemplate.m03 = 0.0f;
    NuCameraScalingTemplate.m10 = 0.0f;
    NuCameraScalingTemplate.m11 = (f32)(-height * 0.5);
    NuCameraScalingTemplate.m12 = 0.0f;
    NuCameraScalingTemplate.m13 = 0.0f;
    NuCameraScalingTemplate.m20 = 0.0f;
    NuCameraScalingTemplate.m21 = 0.0f;
    NuCameraScalingTemplate.m22 = (f32)(16777215.0 - (f64)min_z);
    NuCameraScalingTemplate.m23 = 0.0f;
    NuCameraScalingTemplate.m30 = width * 0.5 + 0.0;
    NuCameraScalingTemplate.m31 = (f32)(0.0 + (f64)height * 0.5);
    NuCameraScalingTemplate.m32 = min_z;
    NuCameraScalingTemplate.m33 = 1.0f;
}

// GLOBAL: LEGOINDY 0x029d2350
extern f32 g_unk029d2350;
// GLOBAL: LEGOINDY 0x00b0b9f4
extern f32 g_unklb1x00b0bab0;
// GLOBAL: LEGOINDY 0x00b0ba40
extern f32 g_unk00b0ba40;
// GLOBAL: LEGOINDY 0x029941f0
extern f32 g_unk029941f0;
// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 g_unk029f3bd0;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd4;

void NudxFw_D3DBeginCriticalSection(void);

void NudxFw_D3DEndCriticalSection(void);

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuVpUpdate)
// FUNCTION: LEGOINDY 0x006c41d0
void NuVpUpdate(void) {
    VpRestoreViewport viewport;
    i32 x;
    i32 y;
    i32 width;
    i32 height;
    i32 right;
    i32 bottom;
    i32 limit_x;
    i32 limit_y;
    i32 clipped_left;
    i32 clipped_top;
    f32 rounded_width;
    f32 rounded_height;
    f32 reciprocal;
    switch (vport_inval_29df504) {
        case 0: {
            return;
        }
    }

    viewport = *(VpRestoreViewport *)&vpCurrent_29e4bc0;
    clipped_left = 0;
    clipped_top = 0;
    g_unk029d2350 = 1.0f;
    g_unk029941f0 = 0.0f;
    g_unk00b0ba40 = 0.0f;
    g_unklb1x00b0bab0 = 1.0f;
    height = vpCurrent_29e4bc0.height;
    width = vpCurrent_29e4bc0.width;

    x = vpCurrent_29e4bc0.x;
    y = vpCurrent_29e4bc0.y;
    limit_x = (i32)((u32)g_unk029f3bd0 << 4);
    limit_y = (i32)((u32)g_unk029f3bd4 << 4);
    right = (i32)((u32)x + (u32)width);
    bottom = (i32)((u32)y + (u32)height);
    if (right < 0 || x >= limit_x || bottom < 0 || y >= limit_y) {
        x = y = width = height = 0;
    } else {
        if (x < 0) {
            width = right;
            x = 0;
            clipped_left = 1;
        }
        if (right > limit_x) {
            width = (i32)((u32)width + (u32)limit_x - (u32)right);
        }
        if (y < 0) {
            height = bottom;
            y = 0;
            clipped_top = 1;
        }
        if (bottom > limit_y) {
            height = (i32)((u32)height + (u32)limit_y - (u32)bottom);
        }
        if (width <= 0 || height <= 0) {
            x = y = width = height = 0;
        } else {
            rounded_width = (f32)width;
            g_unk029d2350 = (f64)vpCurrent_29e4bc0.width / rounded_width;
            rounded_height = (f32)height;
            g_unklb1x00b0bab0 = (f64)vpCurrent_29e4bc0.height / rounded_height;
            g_unk029941f0 = (f64)(i32)((u32)vpCurrent_29e4bc0.width - (u32)width) / rounded_width;
            g_unk00b0ba40 = -(f32)(i32)((u32)vpCurrent_29e4bc0.height - (u32)height) / rounded_height;
            if (clipped_left != 0) {
                g_unk029941f0 = -g_unk029941f0;
            }
            if (clipped_top != 0) {
                g_unk00b0ba40 = -g_unk00b0ba40;
            }
        }
    }
    viewport.x = (u32)(x >> 4);
    viewport.y = (u32)(y >> 4);
    viewport.width = (u32)(width >> 4);
    viewport.height = (u32)(height >> 4);
    vport_inval_29df504 = 0;
    NudxFw_D3DBeginCriticalSection();
    NuVpSubmit(&viewport);
    NudxFw_D3DEndCriticalSection();
    NuMtxSetIdentity(&g_unk009786a0);
    NuVpBuildScalingTemplate();
    if (vpCurrent_29e4bc0.clip_min_x == 0.0f && vpCurrent_29e4bc0.clip_max_x == 1.0f) {
        vpCurrent_29e4bc0.projection_scale_x = 1.0f;
        vpCurrent_29e4bc0.scissor_scale_x = (f64)vpCurrent_29e4bc0.width * (1.0 / 65536.0);
    } else {
        reciprocal = (f32)(1.0 / ((f64)vpCurrent_29e4bc0.clip_max_x - (f64)vpCurrent_29e4bc0.clip_min_x));
        vpCurrent_29e4bc0.scissor_scale_x = reciprocal;
        vpCurrent_29e4bc0.projection_scale_x = vpCurrent_29e4bc0.scissor_scale_x;
    }
    if (vpCurrent_29e4bc0.clip_min_y == 0.0f && vpCurrent_29e4bc0.clip_max_y == 1.0f) {
        vpCurrent_29e4bc0.projection_scale_y = 1.0f;
        vpCurrent_29e4bc0.scissor_scale_y = (f64)vpCurrent_29e4bc0.height * (1.0 / 65536.0);
    } else {
        reciprocal = (f32)(1.0 / ((f64)vpCurrent_29e4bc0.clip_max_y - (f64)vpCurrent_29e4bc0.clip_min_y));
        vpCurrent_29e4bc0.scissor_scale_y = reciprocal;
        vpCurrent_29e4bc0.projection_scale_y = vpCurrent_29e4bc0.scissor_scale_y;
    }
}

struct RPV_PREFIX {
    f32 source_x, source_y, source_right, source_bottom;
    f32 dest_x, dest_y, dest_right, dest_bottom;
    f32 width_scale, height_scale, x_offset, y_offset;

    struct {
        f32 x_scale, y_scale, x_offset, y_offset;
    } projection_adjust;
};

// GLOBAL: LEGOINDY 0x00972eb0
extern RPV_PREFIX RenderPostViewportPrefix;
// GLOBAL: LEGOINDY 0x00973304
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOINDY 0x00973308
extern i32 PS2_VREZ_H;

// FUNCTION: LEGOINDY 0x006c44b0
void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right, f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom) {
    RenderPostViewportPrefix.source_x = source_x;
    RenderPostViewportPrefix.source_y = source_y;
    RenderPostViewportPrefix.source_right = source_right;
    RenderPostViewportPrefix.source_bottom = source_bottom;
    RenderPostViewportPrefix.dest_x = dest_x;
    RenderPostViewportPrefix.dest_y = dest_y;
    RenderPostViewportPrefix.dest_right = dest_right;
    RenderPostViewportPrefix.dest_bottom = dest_bottom;
    RenderPostViewportPrefix.x_offset = dest_x;
    RenderPostViewportPrefix.y_offset = dest_y;
    f32 width = (f32)PS2_VREZ_W;
    RenderPostViewportPrefix.width_scale = (dest_right - dest_x) / width;
    f32 height = (f32)PS2_VREZ_H;
    RenderPostViewportPrefix.height_scale = (dest_bottom - dest_y) / height;
    RenderPostViewportPrefix.projection_adjust.x_scale = width / (source_right - source_x);
    RenderPostViewportPrefix.projection_adjust.y_scale = height / (source_bottom - source_y);
    RenderPostViewportPrefix.projection_adjust.x_offset = ((width - source_right) - source_x) * 2.0f / width;
    RenderPostViewportPrefix.projection_adjust.y_offset = ((height - source_bottom) - source_y) * -2.0f / height;
}

struct DEBRIS_PARTICLE_CHUNK {
    u8 command;
    u8 pad[3];
    DEBRIS_PARTICLE_CHUNK *next;
};

struct DEBRISPARTICLE {
    struct {
        f32 x, y, z;
    } position;

    f32 start_time;

    struct {
        f32 x, y, z;
    } momentum;

    f32 inverse_lifetime;
};

struct DEBRIS_PARTICLE_FRAME { // 0x28

    struct {
        f32 x, y, z;
    } position; // 0x00

    struct {
        f32 x, y, z;
    } texture_offset; // 0x0c

    struct {
        f32 x, y, z;
    } extent; // 0x18

    u32 colour; // 0x24
};

struct debris_part_header_s {         // 0xa4c
    u8 fields_000[16];                // 0x000
    f32 gravity;                      // 0x010
    f32 last_render_time;             // 0x014
    u8 fields_018[16];                // 0x018
    f32 texture_u0;                   // 0x028
    f32 texture_v0;                   // 0x02c
    f32 texture_u1;                   // 0x030
    f32 texture_v1;                   // 0x034
    u8 fields_038[20];                // 0x038
    DEBRIS_PARTICLE_FRAME frames[64]; // 0x04c
};

#include "lb1/nu2api/nu3d/nuhspecial.h"
struct numtx_s;

void NuSpecialConstAlpha(int enabled, f32 alpha);

i32 NuDisplayListRndrSpecial(nuhspecial_s *handle, numtx_s *matrix, i32 a, i32 b, i32 c);

// FUNCTION: LEGOINDY 0x006c45a0
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha) {
    i32 result;
    if (handle->scene == NULL) {
        return 0;
    }
    if (alpha <= 0.0f) {
        return 0;
    }
    if (alpha < 1.0f) {
        NuSpecialConstAlpha(1, alpha);
        result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
        NuSpecialConstAlpha(0, 0.0f);
    } else {
        result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
    }
    return result;
}

struct Unk006c4620 {
    i32 field00;
    u8 pad04[0x80];
    i32 field84;
};

// FUNCTION: LEGOINDY 0x006c4620
i32 __fastcall Unk_006c4620(Unk006c4620 *object) {
    return object->field00 == 0 && object->field84 == 0;
}

struct Unklb1x_6ed_e20Slot {
    i32 active;
    u32 pad04;
    u32 pad08;
    u32 pad0c;
    i32 flag10;
    void *items;
    i32 count;
    u32 rest[144];
};

// GLOBAL: LEGOINDY 0x009737c4
extern f32 g_unk009737c4;

// FUNCTION: LEGOINDY 0x006c4640
f32 Unk_006c4640(void) {
    return g_unk009737c4;
}

// FUNCTION: LEGOINDY 0x006c47f0
int Unk_ReturnZero_006c47f0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006c4800
void Unk_006c4800(void) {
}

// GLOBAL: LEGOINDY 0x029dddf8
extern i32 g_unk_029dddf8;

#include "lb1/nu2api/numath/nuvec.h"

struct nuvec4_s {
    f32 x, y, z, w;
};

struct numtx_s {
    f32 m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
};

typedef nuvec4_s NUVEC4;

typedef numtx_s NUMTX;
// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUMTX CameraMtx;
// GLOBAL: LEGOINDY 0x0093b890
extern NUMTX numtx_identity;

void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);

void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);

f32 NuVecNorm(NUVEC *out, NUVEC *v);

f32 NuVecDot(NUVEC *a, NUVEC *b);
#include "lb1/nu2api/numath/nuvec_api.h"

void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const NUMTX *m, const NUVEC *intensity);

// FUNCTION: LEGOINDY 0x006c4810
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity) {
    static NUVEC rndrstream_specular_dir = {0.0f, 0.0f, 1.0f};
    static NUVEC4 rndrstream_specular_intensity = {1.0f, 1.0f, 1.0f, 1.0f};
    static NUVEC camvec = {0.0f, 0.0f, -1.0f};
    NUVEC view_direction;
    NUVEC half_direction;
    NUVEC light_direction;
    NUVEC eye_direction;
    NUVEC axis;
    NUMTX matrix;
    f32 horizontal;
    f32 facing;
    f32 weight;
    f32 remainder;
    if (direction != NULL) {
        rndrstream_specular_dir = *direction;
    }
    if (intensity != NULL) {
        rndrstream_specular_intensity = *intensity;
    }
    NuVecInvMtxRotate(&view_direction, &rndrstream_specular_dir, &CameraMtx);
    NuVecLerp(&half_direction, &view_direction, &camvec, 0.5f);
    NuVecMtxRotate(&half_direction, &half_direction, &CameraMtx);
    NuVecNorm(&half_direction, &half_direction);
    NuVecNorm(&light_direction, &rndrstream_specular_dir);
    eye_direction.x = -CameraMtx.m20;
    eye_direction.y = -CameraMtx.m21;
    eye_direction.z = -CameraMtx.m22;
    facing = NuVecDot(&eye_direction, &light_direction);
    axis = half_direction;
    matrix = numtx_identity;
    horizontal = NuFsqrt(axis.x * axis.x + axis.z * axis.z);
    if (horizontal > 1.1754943508222875e-38f) {
        matrix.m00 = axis.z / horizontal;
        matrix.m10 = (axis.x * axis.y) / horizontal;
        matrix.m20 = -axis.x;
        matrix.m01 = 0.0f;
        matrix.m11 = horizontal;
        matrix.m21 = axis.y;
        matrix.m02 = axis.x / horizontal;
        matrix.m12 = (axis.z * -axis.y) / horizontal;
        matrix.m22 = axis.z;
    } else {
        matrix.m11 = matrix.m22 = 0.0f;
        matrix.m21 = axis.y;
        matrix.m12 = -axis.y;
    }
    matrix.m31 = matrix.m30 = 0.5f;
    if (facing < 0.0f) {
        weight = facing * facing;
        weight *= weight;
        weight *= weight;
        weight *= weight;
        weight *= weight;
        remainder = 1.0f - weight;
        if (matrix.m00 * light_direction.x + matrix.m10 * light_direction.y + matrix.m20 * light_direction.z >= 0.0f) {
            matrix.m00 = matrix.m00 * remainder + light_direction.x * weight;
            matrix.m10 = matrix.m10 * remainder + light_direction.y * weight;
            matrix.m20 = matrix.m20 * remainder + light_direction.z * weight;
        } else {
            matrix.m00 = matrix.m00 * remainder - light_direction.x * weight;
            matrix.m10 = matrix.m10 * remainder - light_direction.y * weight;
            matrix.m20 = matrix.m20 * remainder - light_direction.z * weight;
        }
        if (matrix.m01 * light_direction.x + matrix.m11 * light_direction.y + matrix.m21 * light_direction.z >= 0.0f) {
            matrix.m01 = matrix.m01 * remainder + light_direction.x * weight;
            matrix.m11 = matrix.m11 * remainder + light_direction.y * weight;
            matrix.m21 = matrix.m21 * remainder + light_direction.z * weight;
        } else {
            matrix.m01 = matrix.m01 * remainder - light_direction.x * weight;
            matrix.m11 = matrix.m11 * remainder - light_direction.y * weight;
            matrix.m21 = matrix.m21 * remainder - light_direction.z * weight;
        }
    }
    NuVecNeg(&view_direction, &view_direction);
    NuRndrStateSetSpecularLightEx(&view_direction, &matrix, (NUVEC *)&rndrstream_specular_intensity);
    return 1;
}

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);

extern "C" void PCDeviceReleaseTexture(void **texture);
// GLOBAL: LEGOINDY 0x0299642c
extern void *g_unk0299642c[4];

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);

extern void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, void *o);
// GLOBAL: LEGOINDY 0x029dddfc
extern i32 g_unk029dddfc;
// GLOBAL: LEGOINDY 0x029dde00
extern i32 g_unk029dde00;
// GLOBAL: LEGOINDY 0x029dde04
extern i32 g_unk029dde04;
// GLOBAL: LEGOINDY 0x029dde08
extern i32 g_unk029dde08;
// GLOBAL: LEGOINDY 0x029dde10
extern i32 g_unk029dde10;
// GLOBAL: LEGOINDY 0x029dde18
extern i32 g_unk029dde18;

// FUNCTION: LEGOINDY 0x006c4b70
void FUN_006c4b70(void) {
    g_unk029dde00 = 0;
    g_unk029dddfc = 0;
    g_unk029dde04 = 0;
    g_unk029dde18 = 0;
    NudxFw_D3DBeginCriticalSection();
    for (void **p = g_unk0299642c; p != g_unk0299642c + 4; p++) {
        PCDeviceCreateVertexBuffer(g_unk029dde08, 0x208, 0, 0, p);
    }
    FUN_005295a0(0, g_unk029dde08, (i32)&g_unk029dde10, 0x2000, g_unk0299642c[g_unk029dde00]);
    NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOINDY 0x006c4bf0
void NuRndrReleaseTextures(void) {
    for (void **p = g_unk0299642c; p != g_unk0299642c + 4; p++) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceReleaseTexture(p);
        NudxFw_D3DEndCriticalSection();
    }
}
struct Unk_VtObj;

i32 FUN_005295d0(Unk_VtObj *o);
// GLOBAL: LEGOINDY 0x029dddfc
extern i32 g_unk029dddfc;
// GLOBAL: LEGOINDY 0x029dde00
extern i32 g_unk029dde00;
// GLOBAL: LEGOINDY 0x029dde04
extern i32 g_unk029dde04;
// GLOBAL: LEGOINDY 0x029dde10
extern i32 g_unk029dde10;
// GLOBAL: LEGOINDY 0x029dde18
extern i32 g_unk029dde18;
// GLOBAL: LEGOINDY 0x029dde1c
extern i32 g_unk029dde1c;

// FUNCTION: LEGOINDY 0x006c4c20
void Unk_ResetRndrState(void) {
    if (g_unk029dddfc == 0 && g_unk029dde10 != 0) {
        NudxFw_D3DBeginCriticalSection();
        FUN_005295d0((Unk_VtObj *)g_unk0299642c[g_unk029dde00]);
        NudxFw_D3DEndCriticalSection();
    }
    g_unk029dde10 = 0;
    g_unk029dde00 = 0;
    g_unk029dddfc = 0;
    g_unk029dde04 = 0;
    g_unk029dde18 = 0;
    g_unk029dde1c = 0;
}

// GLOBAL: LEGOINDY 0x029ddbe4
extern u32 g_unk029ddbe4[];
// GLOBAL: LEGOINDY 0x029dde08
extern i32 g_unk029dde08;

// FUNCTION: LEGOINDY 0x006c4c80
i32 FUN_006c4c80(void) {
    i32 flag = g_unk029dddfc;
    u32 idx;
    if (flag == 0 && g_unk029dde10 != 0) {
        NudxFw_D3DBeginCriticalSection();
        FUN_005295d0((Unk_VtObj *)g_unk0299642c[g_unk029dde00]);
        NudxFw_D3DEndCriticalSection();
        flag = g_unk029dddfc;
    }
    if (flag != 0) {
        idx = g_unk029dde00 + 1;
        if (idx >= 8) {
            Unk_006babb0();
            return 0;
        }
        idx &= 7;
    } else {
        idx = g_unk029dde00 + 1;
        if (idx >= 4) {
            flag = 1;
            idx = 0;
            g_unk029dddfc = flag;
        } else {
            idx &= 3;
        }
    }
    g_unk029dde00 = idx;
    g_unk029dde04 = 0;
    if (flag != 0) {
        g_unk029dde10 = g_unk029ddbe4[idx];
        return 1;
    }
    NudxFw_D3DBeginCriticalSection();
    FUN_005295a0(0, g_unk029dde08, (i32)&g_unk029dde10, 0x2000, g_unk0299642c[g_unk029dde00]);
    NudxFw_D3DEndCriticalSection();
    return 1;
}

// FUNCTION: LEGOINDY 0x006c4d60
void Unk_SetGlobal_006c4d60(i32 value) {
    g_unk_029dddf8 = value;
}

struct PC_DL_DEBRIS_DRAW_PACKET {
    u8 buffer_index;
    i32 use_system_buffer;
    u32 first_vertex;
    u32 vertex_count;
};

// FUNCTION: LEGOINDY 0x006c4d70
void NuDisplayListDrawDebris(void *arg) {
    PC_DL_DEBRIS_DRAW_PACKET *packet = (PC_DL_DEBRIS_DRAW_PACKET *)arg;
    if (packet->vertex_count == 0) {
        return;
    }
    if (packet->use_system_buffer != 0) {
        const void *vertices = (u8 *)g_unk029ddbe4[packet->buffer_index] + packet->first_vertex * 24;
        PCDeviceDrawPrimitiveUPPc(4, packet->vertex_count / 3u, vertices, 24);
    } else {
        PCDeviceSetStreamSource(0, (void *)g_unk0299642c[packet->buffer_index], 0, 24);
        PCDeviceDrawPrimitive(4, packet->first_vertex, packet->vertex_count / 3u);
    }
}

// FUNCTION: LEGOINDY 0x006c4de0
DEBRIS_PARTICLE_CHUNK *CreateDmaParticleSet(void *memory, i32 *size) {
    u8 *cursor = (u8 *)memory;
    u8 *start = cursor;
    DEBRIS_PARTICLE_CHUNK *chunk = (DEBRIS_PARTICLE_CHUNK *)cursor;
    DEBRISPARTICLE *particle;
    i32 i;
    chunk->command = 0x52;
    chunk->next = NULL;
    cursor += 0x10;
    ((u32 *)cursor)[1] = 0;
    ((u32 *)cursor)[2] = 0;
    ((u32 *)cursor)[3] = 0;
    ((u32 *)cursor)[4] = 0;
    cursor += 0x10;
    for (i = 0; i < 32; ++i) {
        particle = (DEBRISPARTICLE *)cursor;
        particle->position.x = 1.0f;
        particle->position.y = 2.0f;
        particle->position.z = 3.0f;
        particle->momentum.x = 4.0f;
        particle->momentum.y = 5.0f;
        particle->momentum.z = 6.0f;
        particle->start_time = -1.0f;
        particle->inverse_lifetime = 128.0f;
        cursor += sizeof(DEBRISPARTICLE);
    }
    *(u32 *)cursor = 0;
    cursor += sizeof(u32);
    *size = cursor - start;
    return (DEBRIS_PARTICLE_CHUNK *)start;
}

// FUNCTION: LEGOINDY 0x006c4e90
DEBRIS_PARTICLE_CHUNK *CreateDmaParticleSetGlass(void *memory, i32 *size) {
    return CreateDmaParticleSet(memory, size);
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c4ea0
debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size) {
    u8 *cursor = (u8 *)(((u32)memory + 0xf) & ~0xf);
    u8 *start = cursor;
    debris_part_header_s *header = (debris_part_header_s *)cursor;
    cursor = (u8 *)&header->frames[64];
    *size = cursor - start;
    return (debris_part_header_s *)start;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c4ec0
void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count) {
    DEBRIS_PARTICLE_CHUNK *chunk = chunks[count - 1];
    i32 i;
    chunk->command = 0x52;
    chunk->next = NULL;
    for (i = count - 2; i >= 0; --i) {
        chunk = chunks[i];
        chunk->command = 0x4e;
        chunk->next = chunks[i + 1];
    }
}

// GLOBAL: LEGOINDY 0x029dde40
extern i32 g_unk029dde40;
// GLOBAL: LEGOINDY 0x029ee750
extern NUVEC NuRndrDebBase;
// GLOBAL: LEGOINDY 0x029f245c
extern NUVEC NuRndrDebRange;

// FUNCTION: LEGOINDY 0x006c4f00
void NuRndrParticleSetRepeat(NUVEC *position) {
    NUVEC repeat;
    repeat.x = (position->x - NuRndrDebBase.x) / NuRndrDebRange.x;
    repeat.y = (position->y - NuRndrDebBase.y) / NuRndrDebRange.y;
    repeat.z = (position->z - NuRndrDebBase.z) / NuRndrDebRange.z;
    repeat.x -= (f32)((i32)(repeat.x + 65536.0) - 65536);
    repeat.y -= (f32)((i32)(repeat.y + 65536.0) - 65536);
    repeat.z -= (f32)((i32)(repeat.z + 65536.0) - 65536);
    position->x = NuRndrDebBase.x + repeat.x * NuRndrDebRange.x;
    position->y = NuRndrDebBase.y + repeat.y * NuRndrDebRange.y;
    position->z = NuRndrDebBase.z + repeat.z * NuRndrDebRange.z;
}

struct PC_PARTICLE_SHAPE_KEY {
    NUVEC position;
    NUVEC texture_offset;
    NUVEC extent;
    u32 unk24;
};

struct PC_PARTICLE_SHAPE {
    char unk00[0x10];
    f32 gravity;
    char unk14[0x38];
    PC_PARTICLE_SHAPE_KEY keys[64];
};

struct PC_PARTICLE_LAUNCH {
    NUVEC position;
    f32 start_time;
    NUVEC velocity;
    f32 key_rate;
};

struct DebrisPlane {
    f32 x, y, z, w;
};

// GLOBAL: LEGOINDY 0x00b09708
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOINDY 0x00b11458
extern DebrisPlane NuRndr_DebrisPlane;

void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleDraw)
// FUNCTION: LEGOINDY 0x006c4ff0
void NuRndrParticleDraw(i32 unused0, PC_PARTICLE_SHAPE *shape, PC_PARTICLE_LAUNCH *launches, f32 time, NUMTX *matrix, i32 unused1,
                        f32 plane_limit, i32 type) {
    PC_PARTICLE_LAUNCH *launch = &launches[1];
    PC_PARTICLE_SHAPE_KEY *frames = shape->keys;
    i32 count = 32;
    for (i32 i = 0; i != count; i++, ++launch) {
        f32 age = time - launch->start_time;
        u32 key = (u32)(age * launch->key_rate);
        if (key < 0x3f) {
            f32 blend = age * launch->key_rate - key;
            PC_PARTICLE_SHAPE_KEY *first = &frames[key];
            NUVEC position;
            NUVEC rotated;
            position.x = launch->velocity.x * age + launch->position.x;
            position.y = launch->velocity.y * age + launch->position.y + shape->gravity * age * age * 0.945f;
            position.z = launch->velocity.z * age + launch->position.z;
            rotated.x = matrix->m00 * position.x + matrix->m10 * position.y + matrix->m20 * position.z;
            rotated.y = matrix->m01 * position.x + matrix->m11 * position.y + matrix->m21 * position.z;
            rotated.z = matrix->m02 * position.x + matrix->m12 * position.y + matrix->m22 * position.z;
            NuRndr_DebrisMtx.m30 = matrix->m30 + rotated.x;
            NuRndr_DebrisMtx.m31 = matrix->m31 + rotated.y;
            NuRndr_DebrisMtx.m32 = matrix->m32 + rotated.z;
            if (type == 6 || type == 7) {
                NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
            }
            f32 distance = NuRndr_DebrisPlane.y * NuRndr_DebrisMtx.m31 + NuRndr_DebrisPlane.x * NuRndr_DebrisMtx.m30 +
                           NuRndr_DebrisPlane.z * NuRndr_DebrisMtx.m32 + NuRndr_DebrisPlane.w;
            if (distance < plane_limit) {
                continue;
            }
            NUVEC offset;
            NUVEC extent;
            NUVEC texture_offset;
            offset.x = first[1].position.x * blend + first->position.x * (1.0f - blend);
            offset.y = first[1].position.y * blend + first->position.y * (1.0f - blend);
            offset.z = first[1].position.z * blend + first->position.z * (1.0f - blend);
            extent.x = first[1].extent.x * blend + first->extent.x * (1.0f - blend);
            extent.y = first[1].extent.y * blend + first->extent.y * (1.0f - blend);
            extent.z = first[1].extent.z * blend + first->extent.z * (1.0f - blend);
            texture_offset.x = first[1].texture_offset.x * blend + first->texture_offset.x * (1.0f - blend);
            texture_offset.y = first[1].texture_offset.y * blend + first->texture_offset.y * (1.0f - blend);
            texture_offset.z = first[1].texture_offset.z * blend + first->texture_offset.z * (1.0f - blend);
            NuVecMtxTransform(&offset, &offset, &NuRndr_DebrisMtx);
            NuVecMtxTransform(&extent, &extent, &NuRndr_DebrisMtx);
            NuVecMtxTransform(&texture_offset, &texture_offset, &NuRndr_DebrisMtx);
        }
    }
}

struct DEBRIS_KEY {
    f32 time;
    f32 value;
};

struct DEBRIS_COLOUR_KEY {
    f32 time;
    u8 red, green, blue, pad;
};

struct DEBRIS_INFO {
    u8 fields_000[0xa0];
    f32 gravity;                       // 0x0a0
    u8 fields_0a4[0xb0 - 0xa4];        // 0x0a4
    f32 jib_x_frequency;               // 0x0b0
    f32 jib_x_amplitude;               // 0x0b4
    f32 jib_y_frequency;               // 0x0b8
    f32 jib_y_amplitude;               // 0x0bc
    DEBRIS_COLOUR_KEY colour_keys[8];  // 0x0c0
    DEBRIS_KEY alpha_keys[8];          // 0x100
    u8 fields_140[0x150 - 0x140];      // 0x140
    DEBRIS_KEY height_keys[8];         // 0x150
    DEBRIS_KEY width_keys[8];          // 0x190
    u8 fields_1d0[0x1d8 - 0x1d0];      // 0x1d0
    DEBRIS_KEY rotation_keys[8];       // 0x1d8
    u8 fields_218[0x298 - 0x218];      // 0x218
    f32 texture_u0;                    // 0x298
    f32 texture_v0;                    // 0x29c
    f32 texture_u1;                    // 0x2a0
    f32 texture_v1;                    // 0x2a4
    debris_part_header_s *native_data; // 0x2a8
};

// GLOBAL: LEGOINDY 0x00a2371c
extern debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOINDY 0x00931ff8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOINDY 0x009e597c
extern i32 freeDmaDebType;

void Unk_006babc0(void);

// from saga-pc nu2api/nu3d_pc_includes.cpp (GenericDebinfoDmaTypeUpdate)
// FUNCTION: LEGOINDY 0x006c5280
void FUN_006c5280(DEBRIS_INFO *effect) {
    if (effect->native_data == NULL) {
        if (freeDmaDebType >= EDPP_MAX_DMADEBTYPES) {
            Unk_006babc0();
            return;
        }
        effect->native_data = DmaDebTypes[freeDmaDebType++];
    }

    debris_part_header_s *header = effect->native_data;
    header->gravity = effect->gravity;
    header->texture_u0 = (f32)((u32)effect->texture_u0 & 0x1ff) * (f64)(1.0f / 255.0f);
    header->texture_v0 = (f32)((u32)effect->texture_v0 & 0x1ff) * (f64)(1.0f / 255.0f);
    header->texture_u1 = (f32)((u32)effect->texture_u1 & 0x1ff) * (f64)(1.0f / 255.0f);
    header->texture_v1 = (f32)((u32)effect->texture_v1 & 0x1ff) * (f64)(1.0f / 255.0f);

    f32 width;
    f32 height;
    f32 rotation;
    f32 alpha;
    f32 red;
    f32 green;
    f32 blue;
    f32 time;
    f32 duration;
    f32 elapsed;
    f32 wave_x;
    f32 wave_y;
    f32 position_x;
    f32 position_y;
    f32 texture_x;
    f32 texture_y;
    f32 edge_x;
    f32 edge_y;
    i32 i;
    for (i32 frame_index = 0; frame_index < 64; ++frame_index) {
        rotation = height = width = 0.0f;
        red = green = blue = alpha = 0.0f;
        time = (f32)frame_index / 64.0f;
        for (i = 0; i < 7; ++i) {
            if (effect->height_keys[i].time <= time && time <= effect->height_keys[i + 1].time) {
                duration = effect->height_keys[i + 1].time - effect->height_keys[i].time;
                elapsed = time - effect->height_keys[i].time;
                if (elapsed == 0.0f) {
                    height = effect->height_keys[i].value;
                } else {
                    height = effect->height_keys[i].value +
                             (effect->height_keys[i + 1].value - effect->height_keys[i].value) * (elapsed / duration);
                }
                break;
            }
        }
        for (i = 0; i < 7; ++i) {
            if (effect->width_keys[i].time <= time && time <= effect->width_keys[i + 1].time) {
                duration = effect->width_keys[i + 1].time - effect->width_keys[i].time;
                elapsed = time - effect->width_keys[i].time;
                if (elapsed == 0.0f) {
                    width = effect->width_keys[i].value;
                } else {
                    width = effect->width_keys[i].value +
                            (effect->width_keys[i + 1].value - effect->width_keys[i].value) * (elapsed / duration);
                }
                break;
            }
        }
        for (i = 0; i < 7; ++i) {
            if (effect->rotation_keys[i].time <= time && time <= effect->rotation_keys[i + 1].time) {
                duration = effect->rotation_keys[i + 1].time - effect->rotation_keys[i].time;
                elapsed = time - effect->rotation_keys[i].time;
                if (elapsed == 0.0f) {
                    rotation = effect->rotation_keys[i].value;
                } else {
                    rotation = effect->rotation_keys[i].value +
                               (effect->rotation_keys[i + 1].value - effect->rotation_keys[i].value) * (elapsed / duration);
                }
                break;
            }
        }
        wave_x = NuSinApprox((i32)(effect->jib_x_frequency * time * 65536.0)) * effect->jib_x_amplitude;
        wave_y = NuSinApprox((i32)(effect->jib_y_frequency * time * 65536.0)) * effect->jib_y_amplitude;
        DEBRIS_PARTICLE_FRAME *frame = &effect->native_data->frames[frame_index];
        rotation -= 16384.0;
        f32 cosine = NuSinApprox((i32)rotation + 0x4000);
        f64 width_cosine = (width * 0.25) * cosine;
        f32 sine = NuSinApprox((i32)rotation);
        position_x = wave_x - ((height * 0.25) * sine + width_cosine);
        position_y = (width * 0.25) * sine - (height * 0.25) * cosine + wave_y;
        texture_x = width_cosine - (height * 0.25) * sine + wave_x;
        texture_y = wave_y - ((width * 0.25) * sine + (height * 0.25) * cosine);
        edge_x = (height * 0.5) * sine;
        edge_y = (height * 0.5) * cosine;
        frame->position.x = texture_x * (1.0 / 2048.0);
        frame->position.y = texture_y * (1.0 / 2048.0);
        frame->position.z = 0.0f;
        frame->texture_offset.x = position_x * (1.0 / 2048.0);
        frame->texture_offset.y = position_y * (1.0 / 2048.0);
        frame->texture_offset.z = 0.0f;
        frame->extent.x = (position_x + edge_x) * (1.0 / 2048.0);
        frame->extent.y = (position_y + edge_y) * (1.0 / 2048.0);
        frame->extent.z = 0.0f;
        for (i = 0; i < 7; ++i) {
            if (effect->colour_keys[i].time <= time && time <= effect->colour_keys[i + 1].time) {
                duration = effect->colour_keys[i + 1].time - effect->colour_keys[i].time;
                elapsed = time - effect->colour_keys[i].time;
                if (elapsed == 0.0f) {
                    red = effect->colour_keys[i].red;
                    green = effect->colour_keys[i].green;
                    blue = effect->colour_keys[i].blue;
                } else {
                    red = effect->colour_keys[i].red + (effect->colour_keys[i + 1].red - effect->colour_keys[i].red) * (elapsed / duration);
                    green = effect->colour_keys[i].green +
                            (effect->colour_keys[i + 1].green - effect->colour_keys[i].green) * (elapsed / duration);
                    blue = effect->colour_keys[i].blue +
                           (effect->colour_keys[i + 1].blue - effect->colour_keys[i].blue) * (elapsed / duration);
                }
                break;
            }
        }
        for (i = 0; i < 7; ++i) {
            if (effect->alpha_keys[i].time <= time && time <= effect->alpha_keys[i + 1].time) {
                duration = effect->alpha_keys[i + 1].time - effect->alpha_keys[i].time;
                elapsed = time - effect->alpha_keys[i].time;
                alpha = elapsed == 0.0f ? effect->alpha_keys[i].value
                                        : effect->alpha_keys[i].value +
                                              (effect->alpha_keys[i + 1].value - effect->alpha_keys[i].value) * (elapsed / duration);
                break;
            }
        }
        alpha += alpha;
        alpha = alpha < 255.0 ? alpha : 255.0f;
        frame->colour = ((((u32)alpha << 8 | (u32)red) << 8 | (u32)green) << 8) | (u32)blue;
    }
}

// GLOBAL: LEGOINDY 0x029d2118
extern i32 g_unk029d2118;
// GLOBAL: LEGOINDY 0x029d2144
extern void *g_unk029d2144;
// GLOBAL: LEGOINDY 0x029dde20
extern i32 *g_unk029dde20;

// FUNCTION: LEGOINDY 0x006c59b0
void Unk_006c59b0(void) {
    if (g_unk029d2118 == 0) {
        g_unk029dde40 = 0;
        NudxFw_D3DBeginCriticalSection();
        FUN_005295a0(0, 0, (i32)&g_unk029d2118, 0x2000, g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029dde20 = &g_unk029d2118;
    }
}

// FUNCTION: LEGOINDY 0x006c5a00
void Unk_006c5a00(void) {
    if (g_unk029d2118 != 0) {
        NudxFw_D3DBeginCriticalSection();
        FUN_005295d0((Unk_VtObj *)g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029d2118 = 0;
    }
}
