// nu2api/nu3d/nurndrstat_android_unk.cpp: ported from lb1.
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuvec4_state.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/nu3d/nutex.h"
#include "lb1/legogame/windowoptions_unk.h"
f32 g_unk00972e20 = -1.0f;
i32 g_unk00972e24 = 1;
i32 DwaWeightCapacity = 16384;
i32 DwaPointerCapacity = 16384;
i32 DwaBlockCapacity = 8192;
i32 rndr_blend_shape_deformer_wt_cnt = 61184;
i32 g_dwa_count = 2048;
i32 DwaEnabled = 1;
i32 g_unk00972e40[2] = {0};
f32 g_unk00972e48[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk00972e58[3] = {0.0f, 1.0f, 1.0f};
i32 g_unk00972e64[3] = {1, 640, 480};
extern i32 DwaBlockCount;
i32 DwaStreamCapacity = 8192;
i32 g_unk00972e74[9] = {8, 3, 0x42800000, 0x42000000, 512, 512, 444, 0x43000000, 0x42000000};
i32 g_unk00972ea0 = 1;
i32 g_unk00972ea4 = 128;
f32 g_unk00972ea8 = 1.0f;
f32 g_unk009737c4 = 1.0f;
extern i32 PCRndrGlobalId;
extern u16 g_rndr_state_reflection_id;
extern i32 g_rndr_state_reflection;
extern void *g_rndr_state_reflection_state;

void RndrStateSetReflection(i32 reflection) {
    g_rndr_state_reflection = reflection;
    PCRndrGlobalId++;
    g_rndr_state_reflection_id++;
    g_rndr_state_reflection_state = NULL;
}

extern "C" void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);
extern f32 g_rndr_fog_far_b108d0;
extern f32 g_rndr_fog_b108d4;
extern f32 g_rndr_fog_b108d8;

void Unk_006c23b0(f32 a, f32 b, f32 c) {
    g_rndr_fog_far_b108d0 = a;
    g_rndr_fog_b108d4 = b;
    PCRndrGlobalId++;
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

static inline f32 FogFarOr(f32 zero, f32 v) {
    return v <= zero ? 30000.0f : v;
}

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

struct RndrSizePacket;

extern "C" void *NuAlloc(int size, const char *file, int line);

void NuRndrResetStreamBuffer(void);
extern VARIPTR g_stream_b1bd0c;
static VARIPTR g_stream_29d214c = {0};
extern i32 g_stream_29ddd40;
extern i32 g_stream_29ddd44;
extern char g_unk00b05f3c[];
extern u32 g_stream_used_lb1x_299_3f78;
extern u32 g_stream_max_used_29d2138;

static void PCGraphicsError(...) {
}

void Unk_HookUser_006babb0_rndr(void *p) {
    PCGraphicsError(p);
}

extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);
extern int g_unk029ddbe0;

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
        PCGraphicsError();
        DebugBreak();
    }
    g_stream_29ddd44 = (g_stream_29ddd44 + 1) % 2;
    NuRndrResetStreamBuffer();
}

void NuRndrStreamInit(i32 size, VARIPTR *buffer) {
    if (buffer == NULL) {
        g_stream_b1bd0c.void_ptr = NuAlloc(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nustream.cpp", 0x78);
        g_stream_29d214c.void_ptr = NuAlloc(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nustream.cpp", 0x79);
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

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_unk00973300;

static void PCDisplayHandlerSetZMode(i32 mode) {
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

extern u8 PCDeviceStateCacheEnabled;
extern i32 g_unk009d1f3c;

static void FUN_006bc6d0(i32 mode, u32 arg) {
    if (PCDeviceStateCacheEnabled != 0 && g_unk009d1f3c == mode && mode != 10) {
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

extern void *g_unk029d2144;
extern u8 *g_unk029ddcd0;

struct Unk006c25b0Prim {
    i32 type;
    char pad4[0x14 - 4];
    u32 start;
    u32 count;
};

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

struct Unk6ebe50Mat;

struct Unk6ebe50Mat {
    u8 pad0[0x40 - 0x0];
    u32 attribs; // 0x40
};
struct Unklb1x006eff70Dev;
static f32 NuFabs(f32 f);

struct PC_DEVICE_STATE_CACHE {
    void *vertex_declaration;
    void *index_buffer;
    void *vertex_buffer;
    u32 stream_stride;
    u32 stream_number;
    u32 stream_offset;
    void *textures[5];
    i32 sampler_states[8][14];
    i32 state_key;
    i32 render_states[12];
    PC_DEVICE_STATE_CACHE();
    void Invalidate();
};

extern PC_DEVICE_STATE_CACHE g_unk009d1d50;

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
static void FUN_006e5b80(i32 mode, u32 arg) {
    if (PCDeviceStateCacheEnabled != 0 && g_unk009d1d50.state_key == mode && mode != 10) {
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
    g_unk009d1d50.state_key = mode;
}

void SetDepthMode(i32 mode);
extern i32 g_rndr_29dcc5c;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c2720(f32 a, RndrQ4 q) {
    Unk6ebe50Mat *m = (Unk6ebe50Mat *)(i32)(struct Unklb1x006eff70Dev *)g_unk029ddcd0;
    f32 *alpha = (f32 *)&q.d;
    if ((m->attribs & 0xf) == 0xf) {
        *alpha = (f32)(0.5 + a * 0.5);
        if (NuFabs(g_unk00972e20 - *alpha) > 0.001f) {
            NuShaderManagerSetfv(0x38, &q);
            g_unk00972e20 = *alpha;
        }
        FUN_006e5b80(0, 0);
        PCDeviceSetRenderState(0xf, 1);
        PCDeviceSetRenderState(0x18, 0x80);
        PCDeviceSetRenderState(0x19, 5);
        return;
    }
    if (a < 1.0f) {
        *alpha = a * *alpha;
        PCDisplayHandlerSetZMode(1);
        u32 attribs = m->attribs;
        u32 mode = attribs & 0xf;
        if (mode == 0 || mode == 10) {
            FUN_006e5b80(1, 0);
        }
        PCDeviceSetRenderState(0xf, 1);
        PCDeviceSetRenderState(0x18, 0);
        PCDeviceSetRenderState(0x19, 5);
    } else {
        if (!(*alpha < 1.0f) || g_rndr_29dcc5c != 1) {
            PCDisplayHandlerSetZMode((m->attribs >> 14) & 3);
            FUN_006e5b80(m->attribs & 0xf, (m->attribs >> 23) & 0xff);
        } else {
            PCDisplayHandlerSetZMode(1);
            u32 mode = m->attribs & 0xf;
            if (mode == 0 || mode == 10) {
                FUN_006e5b80(1, 0);
            }
        }
    }
    if (NuFabs(g_unk00972e20 - *alpha) > 0.001f) {
        g_unk00972e20 = *alpha;
        NuShaderManagerSetfv(0x38, &q);
    }
}

void FUN_006ec8b0(i32 mtl, f32 *centre);
void FUN_0066a370(i32 a, i32 b, i32 c, void *d);
struct FaceOnVec_6c2c90;
extern FaceOnVec_6c2c90 NuDisplayHandlerTint; // the tint
extern f32 g_unk029df418;

// Tells the shaders whether the lighting is switched off.
static void SetUnlit(i32 unlit) {
    if (unlit != g_unk00972e24) {
        g_unk029df418 = unlit == 1 ? 1.0f : 0.0f;
        NuShaderManagerSetfv(0x63, &g_unk029df418);
        g_unk00972e24 = unlit;
    }
}

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void NuRndrSetFaceOnState(f32 *p) {
    RndrQ4 tint = *(RndrQ4 *)&NuDisplayHandlerTint;
    f32 a = p[15];
    f32 b = p[14];
    f32 centre[3];
    FUN_006c2720(a, tint);
    SetUnlit((i32)b != 1);
    centre[0] = p[3];
    centre[1] = p[7];
    centre[2] = p[11];
    FUN_006ec8b0((i32)g_unk029ddcd0, centre);
    p[15] = 1.0f;
    p[14] = 0.0f;
    FUN_0066a370(0x11, 0, 1, p);
    p[15] = a;
    p[14] = b;
}

struct Unk6ebe80Mat {
    char pad0[0x40];
    u32 attribs;
};
struct Unk006effa0Dev;
extern Unk006effa0Dev *g_rndr_29dcbf4;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern f32 g_unk009a195c;
void FUN_00692d10(i32 id, void *data);
void FUN_006e5bb0(i32 mode, u32 arg);
void SetDepthMode(i32 mode);
extern i32 g_rndr_29dcc5c;

void FUN_006c2720(f32 a, RndrQ4 q);

void FUN_0066a370(i32 a, i32 b, i32 c, i32 d);

void NuDisplayListShadowTransform(void *data) {
    f32 *m = (f32 *)data;
    f32 saved33 = m[15];
    f32 saved23 = m[11];
    m[15] = 1.0f;
    m[11] = 0.0f;
    NuShaderManagerSetfv(0x11, m);
    m[15] = saved33;
    m[11] = saved23;
}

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

static void NuPtlDmaSlotsExhausted006e40e0(...) {
    i32 length;
    i32 *out = &length;
    *out = 0;
}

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

struct nuvec_s;
struct nuvec4_s;

extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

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
extern FaceOnVec_6c2c90 NuDisplayHandlerTint; // the tint

// from saga-pc nu2api/nu3d_pc_includes.cpp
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
    tint = NuDisplayHandlerTint;
    if (opacity < 1.0f) {
        tint.w *= opacity;
        g_unk00973300 = 1;
        PCDeviceSetRenderState(7, 1);
        PCDeviceSetRenderState(0xe, 0);
        PCDeviceSetRenderState(0x17, 4);
        // The count is 4 registers for one tint.
        PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
    } else {
        PCDisplayHandlerSetZMode((*(u32 *)(g_unk029ddcd0 + 0x40) >> 14) & 3);
        PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
    }
}

struct nuvec4_s;
typedef nuvec4_s NUVEC4;

struct nuvec4_s {
    f32 x, y, z, w;
};

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
static void PcDisplaySetTint(const NUVEC4 *tint) {
    *(NUVEC4 *)((u8 *)&(*(struct nuvec4_s *)&NuDisplayHandlerTint)) = *tint;
    NuShaderManagerSetfv(0x38, (NUVEC4 *)tint);
}

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void NuRndrSetVec006ec7f0(RndrVec5View *p) {
    f32 v[4];
    v[0] = p->w8;
    v[1] = p->wc;
    g_rndr_29dcc5c = p->w0;
    v[2] = p->w10;
    v[3] = p->w4;
    PcDisplaySetTint((NUVEC4 *)v);
}

typedef nuvec4_s NUVEC4;
void PcDisplaySetTint(const NUVEC4 *tint);

void FUN_006e5520(i32 *s);
void FUN_006e5590(i32 *s);
void FUN_006e5600(i32 *s);
void FUN_006e5670(i32 *s);

struct Unk6ec540Mat {
    char pad0[0x26c];
    u32 flags;
};
struct Unk006effa0Dev;
extern Unk006effa0Dev *g_rndr_29dcbf4;
extern i32 PCDeviceHardwareVertexProcessingPC;
void FUN_00692d10(i32 id, void *data);

struct Unk6ec540Lights {
    f32 v[7][4];
};

extern i32 dat_00b10a18[4][12];
i32 NuTexAnm_GetUnk009a6ea4(void);
void NuVec4Add(nuvec4_s *out, nuvec4_s *a, nuvec4_s *b);

void Unk_006c3130(i32 value) {
    g_unk029963e4 = value;
}

extern i32 g_unk029963e4;
extern RndrTexState006ec890 *g_rndr_tex_state_last;
extern "C" PC_WINDOW_OPTIONS PcWindowOptions;
struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp
void FUN_006c3140(void) {
    RndrTexState006ec890 *s = (*(RndrTexState006ec890 **)&g_unk029963e4);
    f32 v[4];
    if (s == 0 || s == g_rndr_tex_state_last) {
        return;
    }
    g_rndr_tex_state_last = s;
    if ((s->mode == 2 || s->mode == 4) && PcWindowOptions.usehires == 0) {
        s->mode = 3;
    }
    if (s->mode == 1 || s->mode == 3) {
        i32 stage = 0;
        if (PCDeviceHardwareVertexProcessingPC == 1) {
            stage = 1;
        }
        RndrTexView *t;
        if (s->tex > 0) {
            t = (RndrTexView *)NuTextureGetDimensions(s->tex);
        } else {
            t = (RndrTexView *)NuTextureGetDimensions(1);
        }
        PCDeviceSetTexture(stage, t->resource);
        PCDeviceSetSamplerState(stage, 1, 1);
        PCDeviceSetSamplerState(stage, 2, 1);
        v[0] = s->a;
        v[1] = s->b;
        if (s->mode == 3) {
            v[2] = s->c;
            v[3] = s->d;
        } else {
            v[2] = 1.0f;
            v[3] = 1.0f;
        }
        NuShaderManagerSetfv(0x60, v);
    } else if (s->mode == 2 || s->mode == 4) {
        for (i32 i = 0; i < 3; i++) {
            RndrTexView *t;
            if (s->tex_ids[i] > 0) {
                t = (RndrTexView *)NuTextureGetDimensions(s->tex_ids[i]);
            } else {
                t = (RndrTexView *)NuTextureGetDimensions(1);
            }
            PCDeviceSetTexture(i, t->resource);
            PCDeviceSetSamplerState(i, 1, 1);
            PCDeviceSetSamplerState(i, 2, 1);
        }
        v[0] = s->a;
        v[1] = s->b;
        if (s->mode == 4) {
            v[2] = s->c;
            v[3] = s->d;
        } else {
            v[2] = 1.0f;
            v[3] = 1.0f;
        }
        NuShaderManagerSetfv(0x60, v);
    }
}

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
void NuShaderManagerSetfv(i32 id, void *data);

// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp
void RndrSetTextures006c32c0(i32 *tex_ids) {
    f32 v[3];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    for (i32 i = 0; i < 3; i++) {
        RndrTexView *t;
        if (tex_ids[i] != -1) {
            t = (RndrTexView *)NuTextureGetDimensions(tex_ids[i]);
        } else {
            t = (RndrTexView *)NuTextureGetDimensions(1);
        }
        PCDeviceSetTexture(i, t->resource);
        PCDeviceSetSamplerState(i, 1, 1);
        PCDeviceSetSamplerState(i, 2, 1);
    }
    NuShaderManagerSetfv(0x60, v);
}

struct RndrTexParams006c3340_6c3340 {
    i32 tex_ids[3];
    f32 a;
    f32 b;
};

// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp
void RndrSetTextures006c3340(RndrTexParams006c3340_6c3340 *p) {
    f32 v[3];
    i32 i;
    for (i = 0; i < 3; i++) {
        RndrTexView *t;
        if (p->tex_ids[i] != -1) {
            t = (RndrTexView *)NuTextureGetDimensions(p->tex_ids[i]);
        } else {
            t = (RndrTexView *)NuTextureGetDimensions(1);
        }
        PCDeviceSetTexture(i, t->resource);
        PCDeviceSetSamplerState(i, 1, 1);
        PCDeviceSetSamplerState(i, 2, 1);
    }
    v[0] = p->a;
    v[1] = -p->b;
    v[2] = 0.0f;
    NuShaderManagerSetfv(0x60, v);
}

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
void NuShaderManagerSetfv(i32 id, void *data);

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
void NuShaderManagerSetfv(i32 id, void *data);

struct RndrTexParams006c3340 {
    i32 tex_ids[3];
    f32 a;
    f32 b;
};

void NuShaderManagerSetfv(i32 id, void *data);

struct RndrTexParamslb1x006eca90 {
    i32 tex_ids[3];
    f32 a;
    f32 b;
};

void Unk_006c33c0(void) {
}

extern "C" int NuRndrSetFxMtx(void) {
    return 1;
}

struct RndrSizePacket {
    char pad0[8];
    i32 b8;
    i32 bc;
};

void Unk_006c33e0(void) {
}

void NuShaderManagerSetfv(i32 id, void *data);
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;

// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp
void NuRndrSetSize(RndrSizePacket *p) {
    NuShaderManagerSetfv(0x6c, p);
    g_rndr_size_c = p->bc;
    g_rndr_size_8 = p->b8;
}

void NuShaderManagerSetfv(i32 id, void *data);
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;

void NuShaderManagerSetfv(i32 id, void *data);
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;

extern char DwaBlockTable[0x400];

void NuRndrDwaInit(void) {
    DwaWeightCapacity = 0x4000;
    DwaPointerCapacity = 0x4000;
    DwaBlockCapacity = 0x2000;
    DwaEnabled = 1;
    DwaBlockCount = 0;
    rndr_blend_shape_deformer_wt_cnt = 0xef00;
    g_dwa_count = 0x800;
    memset(DwaBlockTable, 0, sizeof(DwaBlockTable));
    DwaStreamCapacity = 0x2000;
}
struct numtx_s;

extern "C" void NuMtxSetIdentity(numtx_s *m);

void NuRndrInitGeneric(void);

struct RndrEntry28 {
    u16 v;
    char pad[0x26];
};

extern numtx_s g_rndr_mtx_29ddba0;
extern i32 g_rndr_29ddd5c, g_rndr_29ddd60;

struct RndrV3 {
    f32 x, y, z;
};

extern RndrV3 PCShadowState;
extern f32 PCShadowNearValue, PCShadowFarValue;
extern u32 g_rndr_2996860;
extern RndrEntry28 g_rndr_entries_b0ba68[32];

void NuRndrStateInit006c3480(void) {
    g_rndr_29ddd5c = 1;
    g_rndr_29ddd60 = 1;
    NuMtxSetIdentity(&g_rndr_mtx_29ddba0);
    RndrV3 v;
    v.x = 0.0f;
    v.y = -0.75f;
    v.z = -0.75f;
    PCShadowState = v;
    PCShadowNearValue = 4.0f;
    PCShadowFarValue = 6.0f;
    g_rndr_2996860 = 0x101010;
    for (i32 i = 0; i < 32; i++) {
        g_rndr_entries_b0ba68[i].v = 0;
    }
    NuRndrInitGeneric();
}

void Unk_006c3520(void) {
}

extern void *g_dwa_pool[];
extern i32 g_unk029f3bcc;

i32 Unk_006c3530(void) {
    return g_unk029f3bcc;
}

extern u32 g_unk02996880;
extern i32 g_unk029ddda4;

void PCFogSetColour(u32 colour) {
    g_unk02996880 = colour & 0xffffff;
    PCDeviceSetRenderState(0x22, colour);
    g_unk029ddda4 = 0;
}

void Unk_006c3570(u32 value) {
    PCDeviceSetRenderState(0x26, value);
}

void PCFogSuppressColour(void) {
    if (g_unk029ddda4 == 0) {
        PCDeviceSetRenderState(0x22, 0);
    }
    g_unk029ddda4 = 1;
}

void PCFogRestoreColour(void) {
    if (g_unk029ddda4 != 0) {
        PCDeviceSetRenderState(0x22, g_unk02996880);
        g_unk029ddda4 = 0;
    }
}

void PCFogSetRange(u32 start, u32 end) {
    PCDeviceSetRenderState(0x24, start);
    PCDeviceSetRenderState(0x25, end);
}

void Unk_006c35f0(u32 value) {
    PCDeviceSetRenderState(0x26, value);
}

extern i32 PCFogEnabled;

i32 PCFogSetEnabled(i32 enable) {
    i32 previous = PCFogEnabled;
    PCFogEnabled = enable != 0;
    PCDeviceSetRenderState(0x1c, PCFogEnabled);
    return previous;
}

i32 Unk_006c3630(void) {
    PCGraphicsError();
    return 0;
}

void Unk_006c3640(void) {
}

void Unk_006c3650(void) {
}

void Unk_006c3660(void) {
}

typedef struct DWA_WEIGHT_BLOCK { // size 0x208
    u32 unknown_00[2];            // 0x000
    f32 values[128];              // 0x008
} DWA_WEIGHT_BLOCK;

extern DWA_WEIGHT_BLOCK DwaWeightPool[0xef00];

void PCGraphicsError(...);

// from saga-pc nu2api/nu3d_pc_includes.cpp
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

void **NuRndrCreateBlendShapeDWAPointers(i32 count) {
    g_dwa_count -= count;
    if (rndr_blend_shape_deformer_wt_cnt < 0) {
        PCGraphicsError();
        return NULL;
    }
    return &g_dwa_pool[g_dwa_count];
}

void Unk_006c36e0(void) {
}

void Unk_006c36f0(void) {
}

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

extern RENDERER_CLEAR_RECORD RendererClearRecords[32];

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

void Unk_006c37c0(void) {
}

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

void Unk_006c38d0(void) {
}

extern f32 NuRndrFxHeight;
extern u32 NuRndrFxColour;

void NuRndrFxSet(f32 height, u32 colour) {
    u32 swapped = colour >> 24;
    NuRndrFxHeight = height;
    swapped = (swapped << 8) + (colour & 0xff);
    u32 green = (colour >> 8) & 0xff;
    swapped = (swapped << 8) + green;
    i32 packed = (swapped << 8) + ((colour >> 16) & 0xff);
    NuRndrFxColour = packed;
}

void Unk_006c3920(i32 value) {
    g_unk00972ea0 = value;
}

extern f32 NuRndrFxPreviousHeight;
extern f32 NuRndrFxHeightOverride;

void NuRndrFxApplyHeight(i32 restore) {
    if (NuRndrFxHeightOverride != 0.0f) {
        NuRndrFxHeight = NuRndrFxHeightOverride;
        NuRndrFxColour = 0xc04080c0;
    }
    if (restore) {
        NuRndrFxHeight = NuRndrFxPreviousHeight;
    } else {
        NuRndrFxPreviousHeight = NuRndrFxHeight;
    }
}

extern void *g_unk029ddde0;
extern i32 g_unk029ddde4;
extern void *g_unk0299686c;
extern void *g_unk00b097cc;
extern u8 g_unk00b097d0[];
extern u8 g_unk00b099d0[];
extern u8 g_unk029d2150[];
extern void *g_unk00b05f30;
extern void *g_unk00b05f38;
extern i32 g_unk00b05ec8;
extern void *g_unklb1x029dcba8;
extern void *g_unk029d213c;

// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 fun_lb1x005fe8b0(void *owner, i32 value) {
    if (g_unk029ddde0 != NULL) {
        PCGraphicsError();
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

i32 fun_lb1x005fe910(void *owner, i32 value, void *items, void *packets) {
    if (g_unk029ddde0 != NULL) {
        PCGraphicsError();
    }
    g_unk029ddde0 = owner;
    g_unk029ddde4 = value;
    g_unk00b05ec8 = 0;
    g_unk0299686c = items;
    g_unk00b097cc = items;
    g_unk00b05f30 = NULL;
    g_unk00b05f38 = NULL;
    PCGraphicsError();
    g_unklb1x029dcba8 = packets;
    g_unk029d213c = packets;
    return 1;
}

void *NuRndrGobj(void) {
    PCGraphicsError();
    return NULL;
}

void Unk_006c3a50(void) {
}

void Unk_006c3a60(void) {
}

void Unk_006babc0(void);

void Unk_006c3a70(void) {
    Unk_006babc0();
}

i32 Unk_006c3a80(void) {
    return 1;
}

void FUN_006c3a90(i32 a, i32 b) {
    NuRndrStreamInit(a, (VARIPTR *)b);
    NuRndrStateInit006c3480();
}

i32 Unk_006c3ab0(void) {
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 alpha) {
    NuRndrClear(clear_flags, bottom_colour, alpha);
}

struct RndrVtx2d {
    f32 x, y, z, rhw; // 0x00
    u32 colour;       // 0x10
    f32 uv[2];        // 0x14
};

extern void *g_unk009cc3b4;

extern "C" void PCDeviceSetVertexDeclaration(void *decl);

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride);
extern i32 g_unk029ddd8c;

void Unk_006c3ae0(i32 value) {
    g_unk029ddd8c = value;
}

extern i32 g_unk029ddd88;

void Unk_006c3af0(i32 value) {
    g_unk029ddd88 = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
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

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern f32 g_vpCurrentMinZ;

struct VPST_MAT {
    f32 m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
};

extern VPST_MAT NuCameraScalingTemplate;

i32 Unk_006c3c90(void) {
    PCGraphicsError();
    return 0;
}

void Unk_006c3ca0(void) {
    PCGraphicsError();
}

void Unk_006c3cb0(void) {
}

void Unk_006c3cc0(void) {
    PCGraphicsError();
}

void Unk_006c3cd0(void) {
    PCGraphicsError();
}
struct Unk7108d0Hier;
struct numtx_s;

typedef numtx_s NUMTX;
extern NUMTX g_unk009786a0;
i32 g_unk009786e0 = 2;

i32 NuHGobjRndrMtxDwa(Unk7108d0Hier *hier, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints, void **weights, i32 flags);

i32 Unk_006c3ce0(Unk7108d0Hier *hier, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints) {
    return NuHGobjRndrMtxDwa(hier, world, render_count, render_indices, joints, 0, 0);
}

void FUN_006c3d10(void) {
    Unk_006babc0();
}

void Unk_006c3d20(void) {
    PCGraphicsError();
}

void Unk_006c3d30(void) {
}

void Unk_006c3d40(void) {
}

void Unk_006c3d50(void) {
}

void Unk_006c3d60(void) {
}

void Unk_006c3d70(void) {
}

void Unk_006c3d80(void) {
}

void Unk_006c3d90(void) {
}

void NuLightSpotFadeSet(void) {
}

void Unk_006c3db0(void) {
}

void Unk_006c3dc0(void) {
}

void Unk_006c3dd0(void) {
}

i32 Unk_006c3de0(void) {
    return 1;
}

void FUN_006f3060(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material, i32 z);
extern void *g_unk029dddf0;

void NuRndrRectHook(i32, i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 colour, i32 z) {
    FUN_006f3060(x, y, width, height, u0, v0, u1, v1, colour, g_unk029dddf0, z);
}

// name is a pairing hint (saga-pc-guess): verify
i32 NuRndrRectSetMaterial(void *stream, void *material) {
    g_unk029dddf0 = material;
    return 0;
}

void Unk_006c3e50(void) {
}

void Unk_006c3e60(void) {
}

i32 Unk_006c3e70(void) {
    return 1;
}

void Unk_006c3e80(void) {
}

void Unk_006c3e90(void) {
}

void Unk_ClearOut_006c3ea0(i32 *out) {
    *out = 0;
}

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

extern VpDevView vpCurrent;
extern VpDevView vpDevice_29ee680;
extern i32 vport_inval;

extern "C" void NuVpSubmit(const void *viewport);

void NuVpRestore(void) {
    VpRestoreViewport viewport;
    vpCurrent = vpDevice_29ee680;
    viewport.x = vpDevice_29ee680.x;
    viewport.y = vpDevice_29ee680.y;
    viewport.width = vpDevice_29ee680.width;
    viewport.height = vpDevice_29ee680.height;
    viewport.min_z = vpDevice_29ee680.min_z;
    viewport.max_z = vpDevice_29ee680.max_z;
    viewport.width >>= 4;
    viewport.height >>= 4;
    NuVpSubmit(&viewport);
    vport_inval = 1;
}

#define VP_MIN(a, b) ((a) < (b) ? (a) : (b))
#define VP_MAX(a, b) ((a) > (b) ? (a) : (b))

void NuVpSetClipRect(f32 min_x, f32 min_y, f32 max_x, f32 max_y) {
    f32 left = (f32)vpCurrent.x;
    f32 top;
    vpCurrent.clip_min_x = VP_MIN(VP_MAX(min_x, left), left + vpCurrent.width * 0.0625);
    top = (f32)vpCurrent.y;
    vpCurrent.clip_min_y = VP_MIN(VP_MAX(min_y, top), top + vpCurrent.height * 0.0625);
    vpCurrent.clip_max_x = VP_MIN(VP_MAX(max_x, left), left + vpCurrent.width * 0.0625);
    vpCurrent.clip_max_y = VP_MIN(VP_MAX(max_y, top), top + vpCurrent.height * 0.0625);
    vport_inval = 1;
}

void Unk_006c4100(void) {
    NuMtxSetIdentity(&g_unk009786a0);
}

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

extern f32 g_unk029d2350;
extern f32 g_unklb1x00b0bab0;
extern f32 g_unk00b0ba40;
extern f32 g_unk029941f0;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;

extern "C" void NudxFw_D3DBeginCriticalSection(void);

extern "C" void NudxFw_D3DEndCriticalSection(void);

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuVpUpdate)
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
    switch (vport_inval) {
        case 0: {
            return;
        }
    }

    viewport = *(VpRestoreViewport *)&vpCurrent;
    clipped_left = 0;
    clipped_top = 0;
    g_unk029d2350 = 1.0f;
    g_unk029941f0 = 0.0f;
    g_unk00b0ba40 = 0.0f;
    g_unklb1x00b0bab0 = 1.0f;
    height = vpCurrent.height;
    width = vpCurrent.width;

    x = vpCurrent.x;
    y = vpCurrent.y;
    limit_x = (i32)((u32)PS2_REZ_W << 4);
    limit_y = (i32)((u32)PS2_REZ_H << 4);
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
            g_unk029d2350 = (f64)vpCurrent.width / rounded_width;
            rounded_height = (f32)height;
            g_unklb1x00b0bab0 = (f64)vpCurrent.height / rounded_height;
            g_unk029941f0 = (f64)(i32)((u32)vpCurrent.width - (u32)width) / rounded_width;
            g_unk00b0ba40 = -(f32)(i32)((u32)vpCurrent.height - (u32)height) / rounded_height;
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
    vport_inval = 0;
    NudxFw_D3DBeginCriticalSection();
    NuVpSubmit(&viewport);
    NudxFw_D3DEndCriticalSection();
    NuMtxSetIdentity(&g_unk009786a0);
    NuVpBuildScalingTemplate();
    if (vpCurrent.clip_min_x == 0.0f && vpCurrent.clip_max_x == 1.0f) {
        vpCurrent.projection_scale_x = 1.0f;
        vpCurrent.scissor_scale_x = (f64)vpCurrent.width * (1.0 / 65536.0);
    } else {
        reciprocal = (f32)(1.0 / ((f64)vpCurrent.clip_max_x - (f64)vpCurrent.clip_min_x));
        vpCurrent.scissor_scale_x = reciprocal;
        vpCurrent.projection_scale_x = vpCurrent.scissor_scale_x;
    }
    if (vpCurrent.clip_min_y == 0.0f && vpCurrent.clip_max_y == 1.0f) {
        vpCurrent.projection_scale_y = 1.0f;
        vpCurrent.scissor_scale_y = (f64)vpCurrent.height * (1.0 / 65536.0);
    } else {
        reciprocal = (f32)(1.0 / ((f64)vpCurrent.clip_max_y - (f64)vpCurrent.clip_min_y));
        vpCurrent.scissor_scale_y = reciprocal;
        vpCurrent.projection_scale_y = vpCurrent.scissor_scale_y;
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

extern RPV_PREFIX RenderPostViewportPrefix;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;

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

extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha) {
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

f32 Unk_006c4640(void) {
    return g_unk009737c4;
}

struct ShadowSceneSlot { // size 0x240
    u8 pad0[0x3c];
    i32 has_shadow_lights; // 0x3c
    u8 pad40[0x4c - 0x40];
    void *first_light;   // 0x4c
    u32 *dynamic_lights; // 0x50
    i32 dynamic_count;   // 0x54
    u8 pad58[0x240 - 0x58];
};

struct Unk710380Light;

class NuShadowLightManagerUnk {
  public:
    Unk710380Light *first;
    Unk710380Light *items[32];
    i32 count;
};

extern u32 *NuDisplayListStreamCursor;
extern i32 g_unk029f2300;
extern i32 g_unk029e0a68;
extern ShadowSceneSlot g_unk029e4e98[];
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
extern i32 g_unk00920814;
extern u8 g_shadowsEnabled;
extern i32 g_shadowMethod;
extern u32 g_unk029ddc08[32];
extern u8 g_unk029ddd02;
void FUN_00710380(Unk710380Light *light, char **cursor, i32 arg, void **arr, i32 *out);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void Unk_006c4650(void) {
    i32 idx;
    i32 i;
    i32 n;
    u32 *mem;
    u32 extra;

    *NuDisplayListStreamCursor = (*NuDisplayListStreamCursor + 0xf) & 0xfffffff0;
    mem = NuDisplayListStreamCursor;
    extra = g_unk029f2300;
    idx = -1;
    for (i = 0; i != g_unk029e0a68; i++) {
        if (g_unk029e4e98[i].has_shadow_lights) {
            idx = i;
            break;
        }
    }
    if (idx == -1 && g_unk00920814 < 2) {
        idx = 0;
    }
    if (idx != -1) {
        i32 any = nuspecial_shadow_manager.first != 0 || nuspecial_shadow_manager.count != 0;
        if (any) {
            n = 0;
            for (i = 0; i != nuspecial_shadow_manager.count; i++) {
                i32 count = 0;
                FUN_00710380(nuspecial_shadow_manager.items[i], (char **)mem, extra, (void **)&g_unk029ddc08[n], &count);
                n += count;
            }
            if (nuspecial_shadow_manager.first && g_shadowsEnabled && g_shadowMethod == 2) {
                i32 count = 0;
                FUN_00710380(nuspecial_shadow_manager.first, (char **)mem, extra, &g_unk029e4e98[idx].first_light, &count);
                if (count == 0) {
                    g_unk029e4e98[idx].first_light = 0;
                }
            } else {
                g_unk029e4e98[idx].first_light = 0;
            }
            g_unk029e4e98[idx].dynamic_lights = g_unk029ddc08;
            g_unk029e4e98[idx].dynamic_count = n;
            g_unk029e4e98[idx].has_shadow_lights = (n > 0 || g_unk029e4e98[idx].first_light != 0) ? 1 : 0;
        } else {
            g_unk029e4e98[idx].has_shadow_lights = 0;
        }
    }
    if (g_unk00920814 == 1 && idx != -1) {
        g_unk029ddd02 = 1;
        if (g_unk029e4e98[idx].dynamic_count > 0) {
            return;
        }
    }
    g_unk029ddd02 = 0;
}

int Unk_ReturnZero_006c47f0(void) {
    return 0;
}

void Unk_006c4800(void) {
}

extern i32 g_unk_029dddf8;

#include "lb1/nu2api/numath/nuvec.h"

struct numtx_s {
    f32 m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
};

typedef numtx_s NUMTX;

numtx_s g_unk009786a0 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
extern "C" NUMTX CameraMtx;
extern NUMTX numtx_identity;

extern "C" void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);

extern "C" void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);

extern "C" void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);

extern "C" f32 NuVecDot(NUVEC *a, NUVEC *b);
#include "lb1/nu2api/numath/nuvec_api.h"

void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const NUMTX *m, const NUVEC *intensity);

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
    if (horizontal > 1.1754944e-38f) {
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

extern "C" void PCDeviceReleaseTexture(void **texture);
extern void *NuDebrisVertexBuffers[4];

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);

extern void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, void *o);
extern i32 NuDebrisCurrentBufferIndex;
extern i32 NuDebrisUseSystemMemory;
extern i32 NuDebrisCurrentVertexCount;
extern i32 NuDebrisVertexBufferSize;
extern i32 NuDebrisVertexData;
extern i32 NuDebrisLastHeader;

void FUN_006c4b70(void) {
    NuDebrisUseSystemMemory = 0;
    NuDebrisCurrentBufferIndex = 0;
    NuDebrisCurrentVertexCount = 0;
    NuDebrisLastHeader = 0;
    NudxFw_D3DBeginCriticalSection();
    for (void **p = NuDebrisVertexBuffers; p != NuDebrisVertexBuffers + 4; p++) {
        PCDeviceCreateVertexBuffer(NuDebrisVertexBufferSize, 0x208, 0, 0, p);
    }
    FUN_005295a0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData, 0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
    NudxFw_D3DEndCriticalSection();
}

void NuRndrReleaseTextures(void) {
    for (void **p = NuDebrisVertexBuffers; p != NuDebrisVertexBuffers + 4; p++) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceReleaseTexture(p);
        NudxFw_D3DEndCriticalSection();
    }
}
struct Unk_VtObj;

extern "C" i32 PCDeviceUnlockVertexBuffer(Unk_VtObj *o);
extern i32 NuDebrisFrameVertexCount;

void Unk_ResetRndrState(void) {
    if (NuDebrisCurrentBufferIndex == 0 && NuDebrisVertexData != 0) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnlockVertexBuffer((Unk_VtObj *)NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
        NudxFw_D3DEndCriticalSection();
    }
    NuDebrisVertexData = 0;
    NuDebrisUseSystemMemory = 0;
    NuDebrisCurrentBufferIndex = 0;
    NuDebrisCurrentVertexCount = 0;
    NuDebrisLastHeader = 0;
    NuDebrisFrameVertexCount = 0;
}

extern u32 NuDebrisSystemBuffers[];

i32 FUN_006c4c80(void) {
    i32 flag = NuDebrisCurrentBufferIndex;
    u32 idx;
    if (flag == 0 && NuDebrisVertexData != 0) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnlockVertexBuffer((Unk_VtObj *)NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
        NudxFw_D3DEndCriticalSection();
        flag = NuDebrisCurrentBufferIndex;
    }
    if (flag != 0) {
        idx = NuDebrisUseSystemMemory + 1;
        if (idx >= 8) {
            PCGraphicsError();
            return 0;
        }
        idx &= 7;
    } else {
        idx = NuDebrisUseSystemMemory + 1;
        if (idx >= 4) {
            flag = 1;
            idx = 0;
            NuDebrisCurrentBufferIndex = flag;
        } else {
            idx &= 3;
        }
    }
    NuDebrisUseSystemMemory = idx;
    NuDebrisCurrentVertexCount = 0;
    if (flag != 0) {
        NuDebrisVertexData = NuDebrisSystemBuffers[idx];
        return 1;
    }
    NudxFw_D3DBeginCriticalSection();
    FUN_005295a0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData, 0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
    NudxFw_D3DEndCriticalSection();
    return 1;
}

void Unk_SetGlobal_006c4d60(i32 value) {
    g_unk_029dddf8 = value;
}

struct PC_DL_DEBRIS_DRAW_PACKET {
    u8 buffer_index;
    i32 use_system_buffer;
    u32 first_vertex;
    u32 vertex_count;
};

void NuDisplayListDrawDebris(void *arg) {
    PC_DL_DEBRIS_DRAW_PACKET *packet = (PC_DL_DEBRIS_DRAW_PACKET *)arg;
    if (packet->vertex_count == 0) {
        return;
    }
    if (packet->use_system_buffer != 0) {
        const void *vertices = (u8 *)NuDebrisSystemBuffers[packet->buffer_index] + packet->first_vertex * 24;
        PCDeviceDrawPrimitiveUPPc(4, packet->vertex_count / 3u, vertices, 24);
    } else {
        PCDeviceSetStreamSource(0, NuDebrisVertexBuffers[packet->buffer_index], 0, 24);
        PCDeviceDrawPrimitive(4, packet->first_vertex, packet->vertex_count / 3u);
    }
}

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

DEBRIS_PARTICLE_CHUNK *CreateDmaParticleSetGlass(void *memory, i32 *size) {
    return CreateDmaParticleSet(memory, size);
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size) {
    u8 *cursor = (u8 *)(((u32)memory + 0xf) & ~0xf);
    u8 *start = cursor;
    debris_part_header_s *header = (debris_part_header_s *)cursor;
    cursor = (u8 *)&header->frames[64];
    *size = cursor - start;
    return (debris_part_header_s *)start;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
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

extern i32 g_unk029dde40;
extern NUVEC NuRndrDebBase;
extern NUVEC NuRndrDebRange;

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

extern NUMTX NuRndr_DebrisMtx;
extern DebrisPlane NuRndr_DebrisPlane;

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleDraw)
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

extern debris_part_header_s **DmaDebTypes;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 freeDmaDebType;

// from saga-pc nu2api/nu3d_pc_includes.cpp (GenericDebinfoDmaTypeUpdate)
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

extern i32 g_unk029d2118;
extern i32 *NuPrimStreamBufferPointer;

void Unk_006c59b0(void) {
    if (g_unk029d2118 == 0) {
        g_unk029dde40 = 0;
        NudxFw_D3DBeginCriticalSection();
        FUN_005295a0(0, 0, (i32)&g_unk029d2118, 0x2000, g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        NuPrimStreamBufferPointer = &g_unk029d2118;
    }
}

void Unk_006c5a00(void) {
    if (g_unk029d2118 != 0) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnlockVertexBuffer((Unk_VtObj *)g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029d2118 = 0;
    }
}
