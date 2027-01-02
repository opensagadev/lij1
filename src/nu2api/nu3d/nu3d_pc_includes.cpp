// nu2api/nu3d/nu3d_pc_includes.cpp: the PC renderer files that the game compiles as one.

#include <new>
#include <d3d9.h>

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmemory>

#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nustub.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/numath/nuvec4_state.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "nu2api/nucore/nuvuvec.h"
#include "nupostfilter_gen_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nu3d/nutex.h"
#include "lb1/legogame/windowoptions_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nuvec.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/nu3d/nugscn_unk.h"
#include "lb1/nu2api/nu3d/nuhgobj_unk.h"
#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nu3d/nucamera.h"

static void PCGraphicsError(...) {
}

SAGA_DEFINE_VUVEC_CONSTANTS()
extern const i32 g_unk0083d654 = 144;
extern const i32 g_unk0083d658 = 16;
extern const i32 g_unk0083d65c = 16;
extern const i32 g_unk0083d660 = 64;
extern const i32 g_unk0083d664 = 0;
extern u8 g_nutex_unresolved_bits[];

i32 g_unk00972d90 = 1065353216;
i32 g_unk00972d94 = 1065353216;
i32 g_unk00972d98 = 1065353216;

f32 g_unk00972d9c = 0.26666668f;
f32 g_unk00972da0 = 0.7f;

int g_nutex_unresolved_tid = -1;

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp"

extern "C" void NudxFw_D3DBeginCriticalSection();
extern "C" void NudxFw_D3DEndCriticalSection();
extern "C" void d3dxCreateTextureFromFileInMemory(int a, int b, IDirect3DTexture9 **out);
extern "C" void PCDeviceReleaseTexture(void *texture);
extern "C" void NuVpSubmit(const void *viewport);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void NuShaderObjectBaseSetWaterSpeed(float f);

struct NuTex {
    int width;
    int height;
    unsigned char pad[0x74 - 8];
    int unk74;
    int unk78;
    IDirect3DTexture9 *d3dtex;
};

int g_nutex_029ddcb0;
int g_nutex_029ddcb8;

IUnknown *g_nutex_029ddcc4;

void *g_nutex_029ddcc8;
void *g_nutex_029ddccc;

D3DVIEWPORT9 g_nutex_viewport;

// name is a pairing hint (saga-pc-guess): verify
f32 Unk_InlineUser_006babe0(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_006baca0(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_006bacd0(f32 *out, f32 *a, f32 *b) {
    NuVecAddInline(out, a, b);
}

void Unk_InlineUser_006bacf0(f32 *out, f32 *a, f32 *b) {
    NuVecSubInline(out, a, b);
}

void Unk_InlineUser_006bad10(f32 *dst, f32 *src, f32 s) {
    NuVecScaleInline(dst, src, s);
}

void Unk_InlineUser_006bad30(f32 *out, f32 *v) {
    NuVec4NormInline(out, v);
}

void Unk_InlineUser_006bad50(f32 *out, f32 *a, f32 *b) {
    NuVecCrossInline(out, a, b);
}

f32 Unk_InlineUser_006bad60(f32 *v) {
    return NuVecMagSqrInline(v);
}

void Unk_InlineUser_006badf0(f32 *out, f32 *v, f32 *m) {
    NuVecMtxTransformInline(out, v, m);
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void PCSpecialTransposeMatrix(NUMTX *out, NUMTX *matrix) {
    f32 saved;
    out->m00 = matrix->m00;
    saved = matrix->m01;
    out->m01 = matrix->m10;
    out->m10 = saved;
    saved = matrix->m02;
    out->m02 = matrix->m20;
    out->m20 = saved;
    saved = matrix->m03;
    out->m03 = matrix->m30;
    out->m30 = saved;
    out->m11 = matrix->m11;
    saved = matrix->m12;
    out->m12 = matrix->m21;
    out->m21 = saved;
    saved = matrix->m13;
    out->m13 = matrix->m31;
    out->m31 = saved;
    out->m22 = matrix->m22;
    saved = matrix->m23;
    out->m23 = matrix->m32;
    out->m32 = saved;
    out->m33 = matrix->m33;
}

// Keeps PCSpecialTransposeMatrix alive, emitted out-of-line with the original's
// convention (out->ecx, matrix->eax). Its real caller (0x6f1720) is matched in
// unk_006ca660.cpp against a second static copy; this stand-in goes when the
// two files become the one translation unit they were.
void Unk_InlineUser_006bae00(NUMTX *out, NUMTX *matrix) {
    PCSpecialTransposeMatrix(out, matrix);
}

extern i32 g_unk009cc418;

static void FUN_006bae90(NUVEC *out, const NUVEC *in, const NUMTX *matrix) {
    f32 x = in->x * matrix->m00 + in->y * matrix->m10 + in->z * matrix->m20;
    f32 y = in->x * matrix->m01 + in->y * matrix->m11 + in->z * matrix->m21;
    f32 z = in->x * matrix->m02 + in->y * matrix->m12 + in->z * matrix->m22;
    out->z = z;
    out->x = x;
    out->y = y;
}

// Keeps FUN_006bae90 alive and static until its callers are in this file.
void Unk_InlineUser_006bae90(NUVEC *a, NUVEC *b, NUMTX *m) {
    FUN_006bae90(a, b, m);
    FUN_006bae90(b, a, m + 1);
}

struct Unk_006baf30_s {
    Unk_006baf30_s *Get();
};

typedef struct NUVEC4_6baef0 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_6baef0;

typedef struct __declspec(align(16)) PC_GEOMETRY_BASIS_VECTOR { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc

    PC_GEOMETRY_BASIS_VECTOR() {
    }

    PC_GEOMETRY_BASIS_VECTOR(const NUVEC4_6baef0 &vector);
} PC_GEOMETRY_BASIS_VECTOR;

static void fun_005f74c0(PC_GEOMETRY_BASIS_VECTOR &output, f32 x, f32 y, f32 z, f32 w) {
    output.x = x;
    output.y = y;
    output.z = z;
    output.w = w;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
PC_GEOMETRY_BASIS_VECTOR::PC_GEOMETRY_BASIS_VECTOR(const NUVEC4_6baef0 &vector) {
    fun_005f74c0(*this, vector.x, vector.y, vector.z, vector.w);
}

Unk_006baf30_s *Unk_006baf30_s::Get() {
    return this;
}

struct Unk_lb1x006e4420_s {
    u8 unk_00[0x473];
    u8 unk_473;
    u8 unk_474;
    i32 Get();
};

struct Unk_006baff0_s {
    u8 unk_00[0x620];
    i32 value; // 0x620
    i32 Get();
};

extern struct Unk029dde20 **NuPrimStreamBufferPointer;

struct PrimVertex_6bafb0 {
    u8 pad00[0x10];
    f32 u; // 0x10
    f32 v; // 0x14
};

void Unk_InlineUser_006baf40(u32 c) {
    NuPrim2DAddCLR(c);
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuPrimSetVertexUV(f32 u, f32 v) {
    PrimVertex_6bafb0 *vertex = *(PrimVertex_6bafb0 **)NuPrimStreamBufferPointer;
    vertex->u = u;
    vertex->v = v;
}

struct MenuFlagsView2 {
    char pad0[0x46f];
    char a;
    char b;
    int Check();
};

// from lb1 gameapi/menu_unk.cpp
int MenuFlagsView2::Check() {
    return b && a;
}

i32 Unk_006baff0_s::Get() {
    return value;
}

struct PC_DEVICE_BACKEND { // size 0x700
    u8 unk_00[0x638];
    i32 multisample_index; // 0x638
    u8 unk_63c[4];
    i32 multisample_quality[5]; // 0x640
    u8 unk_654[0x90];
    IDirect3DVertexDeclaration9 *decl; // 0x6e4

    i32 GetMultisampleQuality();
    void Unk_006bb0a0();
};

i32 PC_DEVICE_BACKEND::GetMultisampleQuality() {
    return multisample_quality[multisample_index];
}

struct Unk_006bb010_s {
    u8 unk_00[0x6ec];
    i32 value[1]; // 0x6ec
    i32 Get(u16 index);
};

i32 Unk_006bb010_s::Get(u16 index) {
    return value[index];
}

struct Unk_006bb020_s {
    u8 unk_00[0x728];
    i32 value; // 0x728
    i32 Get();
};

i32 Unk_006bb020_s::Get() {
    return value;
}

struct Unk_006bb030_s {
    u8 unk_00[0x4c];
    u32 flags; // 0x4c
    i32 Get();
};

i32 Unk_006bb030_s::Get() {
    if ((flags & 2) || (flags & 0x100)) {
        return 0;
    }
    return 1;
}

struct Unk_006bb050_s {
    u8 unk_00[0x744];
    i32 value; // 0x744
    i32 Get();
};

i32 Unk_006bb050_s::Get() {
    return value;
}

struct Unk_006bb060_s {
    u8 unk_00[0x748];
    i32 value; // 0x748
    i32 Get();
};

i32 Unk_006bb060_s::Get() {
    return value;
}

struct Unk_006bb070_s {
    u8 unk_00[0x74c];
    i32 value; // 0x74c
    i32 Get();
};

i32 Unk_006bb070_s::Get() {
    return value;
}

struct Unk_006bb080_s {
    u8 unk_00[0x750];
    u8 value; // 0x750
    u8 Get();
};

u8 Unk_006bb080_s::Get() {
    return value;
}

struct Unk_006bb090_s {
    u8 unk_00[0x751];
    u8 value; // 0x751
    u8 Get();
};

u8 Unk_006bb090_s::Get() {
    return value;
}

extern "C" void PCDeviceSetVertexDeclaration(void *decl);

void PC_DEVICE_BACKEND::Unk_006bb0a0() {
    PCDeviceSetVertexDeclaration(decl);
}

struct Unk_006bb0b0_s {
    char *name;
    i32 value;
};

extern char g_unk012449d0[];

static __declspec(noinline) void FUN_006bb0b0(Unk_006bb0b0_s *tuple) {
    tuple->value = 0;
    tuple->name = g_unk012449d0;
}

// Keeps FUN_006bb0b0 alive and static: its callers are not known.
void Unk_InlineUser_006bb0b0(Unk_006bb0b0_s *tuple) {
    FUN_006bb0b0(tuple);
}

struct Unk_006bb0c0_s {
    i32 a;
    i32 b;
};

static __declspec(noinline) i32 Unk_006bb0c0(Unk_006bb0c0_s *lhs, Unk_006bb0c0_s *rhs) {
    if (lhs->a == rhs->a && lhs->b == rhs->b) {
        return 1;
    }
    return 0;
}

// Keeps Unk_006bb0c0 alive and static: its callers are not known.
i32 Unk_InlineUser_006bb0c0(Unk_006bb0c0_s *lhs, Unk_006bb0c0_s *rhs) {
    return Unk_006bb0c0(lhs, rhs);
}

static i32 PCGraphicsFilterMode(i32 mode) {
    switch (mode) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
            return -1;
    }
}

static i32 PCGraphicsAddressMode(i32 mode) {
    switch (mode) {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 3;
        case 3:
            return 4;
        default:
            return -1;
    }
}

static i32 PCGraphicsFormatToD3d(i32 format) {
    switch (format) {
        case 2:
            return 21;
        case 1:
            return 22;
        case 4:
            return 75;
        case 10:
            return 114;
        case 13:
            return g_unk009cc414;
        case 14:
            return g_unk009cc418;
        case 15:
            return g_unk009cc41c;
        default:
            return -1;
    }
}

static i32 PCGraphicsFormatFromD3d(i32 format) {
    if (format == g_unk009cc414) {
        return 13;
    }
    if (format == g_unk009cc41c) {
        return 15;
    }
    switch (format) {
        case 0x15:
        case 0x16:
            return 2;
        case 0x4b:
            return 4;
        default:
            PCGraphicsError();
            return 0;
    }
}

static __declspec(noinline) i32 Unk_006bb1e0(i32 format) {
    return PCGraphicsFormatFromD3d(format);
}

// Keeps Unk_006bb1e0 alive and static: its callers are not known.
i32 Unk_InlineUser_006bb1e0(i32 format) {
    return Unk_006bb1e0(format);
}

static u32 PCGraphicsUsageToD3d(i32 format, i32 usage) {
    u32 d3d_usage = 0;
    if (usage == 1) {
        d3d_usage = format == 4 || format == 5 || format == 6 || format == 7 || format == 13 || format == 15 ? 2 : 1;
    }
    return d3d_usage;
}

void NuPostFilterGen::initTextureResources(int width, int height) {
}

void NuPostFilterGen::destroyTextureResources() {
}

void NuPostFilterGen::render() {
}

void NuPostFilterGen::reset() {
    enabled = false;
}

void NuPostFilterGen::resetAll() {
}

bool NuPostFilterGen::isEnabled() {
    return enabled;
}

// Minimal GRAPHICS_RENDER_TEXTURE view (saga-pc nu3d_includes.h): u16
// width/height/mip_count near the top, flags union at 0x20 (verified by match).
struct UnkGraphicsRenderTexture {
    void *resource;    // 0x00
    u16 width;         // 0x04
    u16 height;        // 0x06
    u16 depth;         // 0x08
    u16 mip_count;     // 0x0a
    u8 pad0c[0x14];    // 0x0c
    u32 flags;         // 0x20
    u32 sampler_extra; // 0x24
};

extern i32 g_unk029ddd10;

i32 Unk_006bb2f0(void) {
    return g_unk029ddd10;
}

extern i32 g_unk009cc3bc;

i32 Unk_006bb300(void) {
    return g_unk009cc3bc;
}

extern i32 g_unk009cc3c0;

i32 Unk_006bb310(void) {
    return g_unk009cc3c0;
}

extern i32 g_unk009cc3c4;

i32 Unk_006bb320(void) {
    return g_unk009cc3c4;
}

struct UnkRenderTexFilter;
struct Unk6ca7b0Tex;
extern UnkRenderTexFilter *g_unk009cc3c8;
extern Unk6ca7b0Tex *g_unk009cc3f8;

void *Unk_006bb330(void) {
    if (g_unk009cc3f8) {
        return g_unk009cc3f8;
    }
    return g_unk009cc3c8;
}

void Unk_006bb340(i32 unused0, i32 unused1) {
}

i32 Unk_006bb350(void) {
    return 0;
}

struct Unk6bb3a0Tex {
    IUnknown *a;
    u16 w;
    u16 h;
    u16 pad8;
    u16 fmt;
    char padc[0x28 - 0xc];
    IUnknown *b;
    i32 f2c;
    char pad30[0x38 - 0x30];
};

extern i32 PCGraphicsRenderTextureBytes;

i32 Unk_006bb360(void) {
    return 0;
}

i32 Unk_006bb370(void) {
    return 0;
}

i32 Unk_006bb380(void) {
    return 0;
}

i32 Unk_006bb390(void) {
    return 0;
}

struct nueffecttex_s;

// from saga-pc nu3d_pc_includes.cpp
struct GRAPHICS_RENDER_TEXTURE;

extern u8 PCGraphicsRenderTextureActive[32];

i32 PCGraphicsRenderTextureBytes = 0;

typedef struct PC_LOCKED_RECT { // size 0x8
    i32 pitch;                  // 0x0
    void *bits;                 // 0x4
} PC_LOCKED_RECT;

typedef struct PC_TEXTURE_LEVEL_DESC { // size 0x20
    u32 format;                        // 0x00
    u32 type;                          // 0x04
    u32 usage;                         // 0x08
    u32 pool;                          // 0x0c
    u32 unknown_10[2];                 // 0x10
    u32 width;                         // 0x18
    u32 height;                        // 0x1c
} PC_TEXTURE_LEVEL_DESC;

// IDirect3DTexture9 as d3d9.h declares it for C++, methods in table order.
struct PC_TEXTURE_RESOURCE {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                 // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetDevice(struct PC_D3D9_DEVICE **) = 0;                  // 0x0c
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(const GUID *, const void *, u32, u32) = 0; // 0x10
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(const GUID *, void *, u32 *) = 0;          // 0x14
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(const GUID *) = 0;                        // 0x18
    virtual u32 STDMETHODCALLTYPE SetPriority(u32) = 0;                                         // 0x1c
    virtual u32 STDMETHODCALLTYPE GetPriority() = 0;                                            // 0x20
    virtual void STDMETHODCALLTYPE PreLoad() = 0;                                               // 0x24
    virtual i32 STDMETHODCALLTYPE GetType() = 0;                                                // 0x28
    virtual u32 STDMETHODCALLTYPE SetLOD(u32) = 0;                                              // 0x2c
    virtual u32 STDMETHODCALLTYPE GetLOD() = 0;                                                 // 0x30
    virtual u32 STDMETHODCALLTYPE GetLevelCount() = 0;                                          // 0x34
    virtual HRESULT STDMETHODCALLTYPE SetAutoGenFilterType(i32) = 0;                            // 0x38
    virtual i32 STDMETHODCALLTYPE GetAutoGenFilterType() = 0;                                   // 0x3c
    virtual void STDMETHODCALLTYPE GenerateMipSubLevels() = 0;                                  // 0x40
    virtual HRESULT STDMETHODCALLTYPE GetLevelDesc(u32, PC_TEXTURE_LEVEL_DESC *) = 0;           // 0x44
    virtual HRESULT STDMETHODCALLTYPE GetSurfaceLevel(u32, PC_TEXTURE_RESOURCE **) = 0;         // 0x48
    virtual HRESULT STDMETHODCALLTYPE LockRect(u32, PC_LOCKED_RECT *, const void *, u32) = 0;   // 0x4c
    virtual HRESULT STDMETHODCALLTYPE UnlockRect(u32) = 0;                                      // 0x50
};

struct GRAPHICS_RENDER_TEXTURE {   // size 0x30
    PC_TEXTURE_RESOURCE *resource; // 0x00
    u16 width;                     // 0x04
    u16 height;                    // 0x06
    u16 depth;                     // 0x08
    u16 mip_count;                 // 0x0a

    union { // size 0x1c
        u8 unknown_0c[0x1c];

        struct {                    // size 0x1c
            u16 original_mip_count; // 0x0c
            u16 reserved_0e;        // 0x0e
            u32 texture_type;       // 0x10
            i32 format;             // 0x14
            i32 usage;              // 0x18
            i32 pool;               // 0x1c

            union { // size 0x4
                u32 flags;

                struct {                        // size 0x4
                    u32 sampler_unknown_0 : 8;  // 0x20:0
                    u32 address_u : 3;          // 0x20:8
                    u32 address_v : 3;          // 0x20:11
                    u32 address_w : 3;          // 0x20:14
                    u32 min_filter : 3;         // 0x20:17
                    u32 mag_filter : 3;         // 0x20:20
                    u32 mip_filter : 3;         // 0x20:23
                    u32 sampler_unknown_26 : 6; // 0x20:26
                };
            }; // 0x20

            // Second word of the sampler tuple.
            u32 sampler_extra; // 0x24
        };
    }; // 0x0c

    PC_TEXTURE_RESOURCE *surface; // 0x28
    i32 external_id;              // 0x2c
};

extern GRAPHICS_RENDER_TEXTURE PCGraphicsRenderTextures[32];

void PCGraphicsDestroyRenderTexture(GRAPHICS_RENDER_TEXTURE *texture) {
    i32 i;
    i32 memory_delta;
    f32 multiplier;
    if (texture == NULL) {
        return;
    }
    for (i = 0; i != 32; ++i) {
        if (&PCGraphicsRenderTextures[i] == texture) {
            if (texture->external_id == -1) {
                if (PCGraphicsRenderTextures[i].resource != NULL) {
                    PCGraphicsRenderTextures[i].resource->Release();
                    PCGraphicsRenderTextures[i].resource = NULL;
                }
                if (PCGraphicsRenderTextures[i].surface != NULL) {
                    PCGraphicsRenderTextures[i].surface->Release();
                    PCGraphicsRenderTextures[i].surface = NULL;
                }
            }
            multiplier = texture->mip_count != 1 ? 1.5f : 1.0f;
            memory_delta = (i32)((0u - (u32)texture->width * (u32)texture->height) * 4u);
            PCGraphicsRenderTextureBytes += (u32)(memory_delta * multiplier);
            memset(&PCGraphicsRenderTextures[i], 0, sizeof(GRAPHICS_RENDER_TEXTURE));
            PCGraphicsRenderTextureActive[i] = 0;
            return;
        }
    }
}

i32 PCGraphicsEffectTextureWidth(GRAPHICS_RENDER_TEXTURE *texture_) {
    UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
    return texture->width;
}

i32 PCGraphicsEffectTextureHeight(GRAPHICS_RENDER_TEXTURE *texture_) {
    UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
    return texture->height;
}

i32 NuEffectTexGetLevels(nueffecttex_s *texture_) {
    UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
    return texture->mip_count;
}

typedef struct Unk_006bb500_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
} Unk_006bb500_t;

i32 Unk_006bb500(Unk_006bb500_t *p) {
    return p->value;
}

typedef struct Unk_006bb510_s {
    u8 unk_00[0x14];
    i32 value; // 0x14
} Unk_006bb510_t;

i32 Unk_006bb510(Unk_006bb510_t *p) {
    return p->value;
}

void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high) {
    texture->flags = (texture->flags & 0xffffff00) | ((high & 0xf) << 4) | (low & 0xf);
}

// from saga-pc nu3d_pc_includes.cpp
void PCGraphicsEffectTextureSetSamplerExtra(UnkGraphicsRenderTexture *texture, i32 value) {
    texture->sampler_extra = (u32)value;
}

struct UnkRenderTexFilter {
    u8 pad00[0x20];
    u32 low : 17;
    u32 min_filter : 3;
    u32 mag_filter : 3;
    u32 mip_filter : 3;
};

void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third) {
    texture->min_filter = PCGraphicsFilterMode(first);
    texture->mag_filter = PCGraphicsFilterMode(second);
    texture->mip_filter = PCGraphicsFilterMode(third);
}

struct UnkRenderTexWrap {
    u8 pad00[0x20];
    u32 low : 8;
    u32 address_u : 3;
    u32 address_v : 3;
    u32 address_w : 3;
};

void PCGraphicsTextureSetAddressU(UnkRenderTexWrap *texture, i32 mode) {
    texture->address_u = PCGraphicsAddressMode(mode);
}

void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first, i32 second) {
    texture->address_u = PCGraphicsAddressMode(first);
    texture->address_v = PCGraphicsAddressMode(second);
}

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
void PCGraphicsTextureSetAddressModes(UnkRenderTexWrap *texture, i32 u, i32 v, i32 w) {
    texture->address_u = PCGraphicsAddressMode(u);
    texture->address_v = PCGraphicsAddressMode(v);
    texture->address_w = PCGraphicsAddressMode(w);
}

struct Unklb1x_6e4_dd0Tex {
    IUnknown *a;
    u16 w;
    u16 h;
    u16 f8;
    u16 fmt;
    u16 fc;
    char pade[0x10 - 0xe];
    i32 f10;
    i32 f14;
    i32 f18;
    i32 f1c;
    void *f20;
    i32 f24;
    IUnknown *b;
    i32 f2c;
    i32 f30;
    i32 f34;
};

struct Unklb1x_6e5_060Out {
    IDirect3DTexture9 *tex;
    u16 w;
    u16 h;
    u16 f8;
    u16 fa;
    u16 fc;
    char pade[0x10 - 0xe];
    i32 f10;
    i32 f14;
    i32 f18;
    i32 f1c;
    void *f20;
    i32 f24;
    char pad28[4];
    i32 f2c;
    i32 f30;
    i32 f34;
};

struct Unklb1x_6e5_060Src {
    char pad0[0x7c];
    IDirect3DTexture9 *d3dtex;
};

struct NuTexUnk006bd3c0Tex;

NuTexUnk006bd3c0Tex *NuTextureGetDimensions(i32 tex_id);
extern i32 g_menuMultisampleMode;
extern i32 g_menuMultisampleLevels[5];

struct Unk6e4eb0Backend {
    u32 GetMultisampleType();

    u32 GetMultisampleQuality() {
        return g_menuMultisampleLevels[g_menuMultisampleMode];
    }
};

extern "C" Unk6e4eb0Backend PCDeviceBackend;

extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format, i32 multisample, u32 quality, BOOL discard, void **surface,
                                           HANDLE *shared_handle);

extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage, i32 format, i32 pool, void **texture);

static inline void SamplerReset_lb1x006e5060(void **tuple) {
    *(i32 *)(tuple + 1) = 0;
    *tuple = g_unk012449d0;
}

// A sampler tuple is a render texture's flags word and the extra word after it.
static void PCGraphicsSamplerTupleReset(u32 *tuple) {
    tuple[1] = 0;
    tuple[0] = (u32)g_unk012449d0;
}

/* Claims a free render-texture slot; inlined into its caller. */
GRAPHICS_RENDER_TEXTURE *PCGraphicsAllocRenderTexture(void) {
    for (i32 i = 0; i != 32; ++i) {
        if (PCGraphicsRenderTextureActive[i] == 0) {
            PCGraphicsRenderTextureActive[i] = 1;
            return &PCGraphicsRenderTextures[i];
        }
    }
    PCGraphicsError();
    return NULL;
}

void PCGraphicsResetRenderTexture(GRAPHICS_RENDER_TEXTURE *texture) {
    i32 memory_delta;
    f32 multiplier;
    multiplier = texture->mip_count != 1 ? 1.5f : 1.0f;
    memory_delta = (i32)((0u - (u32)texture->width * (u32)texture->height) * 4u);
    PCGraphicsRenderTextureBytes += (u32)(memory_delta * multiplier);
    if (texture->external_id == -1 && texture->resource != NULL) {
        texture->resource->Release();
        texture->resource = NULL;
    }
    texture->width = 0;
    texture->height = 0;
    texture->depth = 0;
    texture->mip_count = 0;
    texture->original_mip_count = 0;
    texture->texture_type = 1;
    texture->format = 0;
    texture->usage = 0;
    texture->pool = 0;
    texture->resource = NULL;
    texture->external_id = -1;
    PCGraphicsSamplerTupleReset(&texture->flags);
    if (texture->surface != NULL) {
        texture->surface->Release();
        texture->surface = NULL;
    }
}

void Unk_006bba40(void) {
}

void PCGraphicsInitRenderTexture(Unklb1x_6e4_dd0Tex *t, i32 w, i32 h, i32 levels, i32 usage, i32 pool, i32 format) {
    u32 d3d_usage;
    i32 memory_delta;
    f32 multiplier;
    t->w = (u16)w;
    t->h = (u16)h;
    t->fmt = (u16)levels;
    t->fc = (u16)levels;
    t->f8 = 0;
    t->f10 = 1;
    t->f14 = format;
    t->f18 = usage;
    t->f1c = pool;
    t->f2c = -1;
    t->b = NULL;
    SamplerReset_lb1x006e5060(&t->f20);
    if (PCGraphicsFormatToD3d(format) == D3DFMT_D24S8) {
        t->f1c = 0;
        t->fmt = 1;
        PCDeviceCreateDepthSurface(t->w, t->h, PCGraphicsFormatToD3d(format), PCDeviceBackend.GetMultisampleType(),
                                   PCDeviceBackend.GetMultisampleQuality(), TRUE, (void **)&t->b, NULL);
        PCGraphicsRenderTextureBytes += (i32)((u32)t->w * t->h * 4u);
        return;
    }
    d3d_usage = PCGraphicsUsageToD3d(format, t->f18);
    PCDeviceCreateTexture(t->w, t->h, t->fmt, d3d_usage, PCGraphicsFormatToD3d(format), t->f1c, (void **)&t->a);
    t->fmt = (u16)((IDirect3DTexture9 *)t->a)->GetLevelCount();
    multiplier = t->fmt != 1 ? 1.5f : 1.0f;
    memory_delta = (i32)((u32)t->w * t->h * 4u);
    PCGraphicsRenderTextureBytes += (u32)(memory_delta * multiplier);
}

void Unk_006bbbd0(void) {
}

void Unk_006bbbe0(void) {
}

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
void PCGraphicsRenderTextureFromTexture(GRAPHICS_RENDER_TEXTURE *texture, i32 texture_id) {
    PC_TEXTURE_LEVEL_DESC desc;
    texture->resource = (PC_TEXTURE_RESOURCE *)((Unklb1x_6e5_060Src *)NuTextureGetDimensions(texture_id))->d3dtex;
    if (texture->resource == NULL) {
        memset(texture, 0, sizeof(*texture));
        return;
    }
    texture->resource->GetLevelDesc(0, &desc);
    texture->width = desc.width;
    texture->height = desc.height;
    texture->depth = 0;
    texture->mip_count = texture->resource->GetLevelCount();
    texture->original_mip_count = texture->mip_count;
    texture->texture_type = 1;
    texture->format = PCGraphicsFormatFromD3d(desc.format);
    texture->usage = desc.usage & 1;
    texture->pool = desc.pool;
    texture->external_id = texture_id;
    PCGraphicsSamplerTupleReset(&texture->flags);
}

struct Unk6e5060Out {
    IDirect3DTexture9 *tex;
    u16 w;
    u16 h;
    u16 f8;
    u16 fa;
    u16 fc;
    char pade[0x10 - 0xe];
    i32 f10;
    i32 f14;
    i32 f18;
    i32 f1c;
    void *f20;
    i32 f24;
    char pad28[4];
    i32 f2c;
    i32 f30;
    i32 f34;
};

struct Unk6e5060Src {
    char pad0[0x7c];
    IDirect3DTexture9 *d3dtex;
};

struct NuTexUnk006e6880Tex {
    char pad0[0x7c];
    IDirect3DTexture9 *d3dtex;
};

i32 Unk_006e4630(i32 format);

struct Unk_006e4500_s {
    char *name;
    i32 value;
};

void FUN_006e4500(Unk_006e4500_s *tuple);

typedef struct Unk_006bbcd0_s {
    u8 unk_00[0x2c];
    i32 value; // 0x2c
} Unk_006bbcd0_t;

i32 Unk_006bbcd0(Unk_006bbcd0_t *p) {
    return p->value;
}

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture) {
    return &texture->flags;
}

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

struct PCEffectTexView {
    void *resource;
};

struct Unklb1x_6e5_270View {
    char pad0[0x30];
    i32 value;
};

typedef struct Unk_lb1x006e5170_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
} Unk_lb1x006e5170_t;

typedef struct Unk_lb1x006e5180_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
} Unk_lb1x006e5180_t;

void PCGraphicsResizeEffectTexture(Unklb1x_6e4_dd0Tex *texture, i32 width, i32 height, i32 levels) {
    if (texture == NULL) {
        return;
    }
    f32 m = texture->fmt != 1 ? 1.5f : 1.0f;
    i32 sz = (i32)((0u - (u32)texture->w * texture->h) * 4u);
    PCGraphicsRenderTextureBytes += (u32)(sz * m);
    if (texture->f2c == -1 && texture->a != NULL) {
        texture->a->Release();
        texture->a = NULL;
    }
    if (texture->b != NULL) {
        texture->b->Release();
        texture->b = NULL;
    }
    PCGraphicsInitRenderTexture(texture, width > 0 ? width : texture->w, height > 0 ? height : texture->h,
                                levels > 0 ? levels : texture->fc, texture->f18, texture->f1c, texture->f14);
}

void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage) {
    if (texture != NULL) {
        PCDeviceSetTexture(stage, texture->resource);
    } else {
        PCDeviceSetTexture(stage, NULL);
    }
}

// ID3DXEffect, down to the one method used here.
struct PCTexEffect;

struct PCTexEffectVt {
    u8 pad00[0xd0];
    i32(__stdcall *SetTexture)(PCTexEffect *, const char *, void *);
};

struct PCTexEffect {
    PCTexEffectVt *vt;
};

void PCGraphicsEffectSetTexture(PCEffectTexView *texture, PCTexEffect *effect, const char *parameter) {
    effect->vt->SetTexture(effect, parameter, texture->resource);
}

extern i32 dat_00b10dc8;
extern i32 dat_00b10dcc;
extern i32 dat_00b10dd0;
extern i32 dat_00b10dd4;
extern i32 dat_00b10dd8;
extern i32 dat_00b10ddc;
extern i32 dat_00b10de0;
extern i32 dat_00b10de4;
extern i32 dat_00b10de8;
extern i32 dat_00b10dec;
extern i32 dat_00b10df0;
extern i32 dat_00b10df4;

struct Unk6e5300Entry {
    IUnknown *a;
    u16 w;
    u16 h;
    u16 pad8;
    u16 fmt;
    u8 padc[0x28 - 0xc];
    IUnknown *b;
    i32 f2c;
};

void PCGraphicsReleaseEffectTextures(void) {
    for (i32 index = 0; index != 32; ++index) {
        if (PCGraphicsRenderTextureActive[index] && PCGraphicsRenderTextures[index].external_id == -1) {
            if (PCGraphicsRenderTextures[index].resource != NULL) {
                PCGraphicsRenderTextures[index].resource->Release();
                PCGraphicsRenderTextures[index].resource = NULL;
            }
            if (PCGraphicsRenderTextures[index].surface != NULL) {
                PCGraphicsRenderTextures[index].surface->Release();
                PCGraphicsRenderTextures[index].surface = NULL;
            }
            f32 multiplier = PCGraphicsRenderTextures[index].mip_count != 1 ? 1.5f : 1.0f;
            i32 memory_delta = (i32)((0u - (u32)PCGraphicsRenderTextures[index].width * PCGraphicsRenderTextures[index].height) * 4u);
            PCGraphicsRenderTextureBytes += (u32)(memory_delta * multiplier);
        }
    }
}

void PCGraphicsInitRenderTexture(GRAPHICS_RENDER_TEXTURE *texture, i32 width, i32 height, i32 levels, i32 usage, i32 pool, i32 format);

void PCGraphicsRestoreEffectTextures(i32 unused) {
    for (i32 index = 0; index != 32; ++index) {
        GRAPHICS_RENDER_TEXTURE *texture = &PCGraphicsRenderTextures[index];
        if (PCGraphicsRenderTextureActive[index]) {
            switch (texture->texture_type) {
                case 1:
                    if (texture->external_id == -1 && texture->resource == NULL && texture->surface == NULL) {
                        PCGraphicsInitRenderTexture(texture, texture->width, texture->height, texture->mip_count, texture->usage,
                                                    texture->pool, texture->format);
                    }
                    break;
            }
        }
    }
}

static __declspec(noinline) void FUN_006bbf60(i32 *value) {
    value[1]--;
}

// Keeps FUN_006bbf60 alive and static: its callers are not known.
void Unk_InlineUser_006bbf60(i32 *value) {
    FUN_006bbf60(value);
}

static __declspec(noinline) i32 FUN_006bbf70(i32 *value) {
    return *value;
}

// Keeps FUN_006bbf70 alive and static: its callers are not known.
i32 Unk_InlineUser_006bbf70(i32 *value) {
    return FUN_006bbf70(value);
}

static __declspec(noinline) i32 FUN_006bbf80(i32 *value) {
    return *value;
}

// Keeps FUN_006bbf80 alive and static: its callers are not known.
i32 Unk_InlineUser_006bbf80(i32 *value) {
    return FUN_006bbf80(value);
}

static __declspec(noinline) void FUN_006bbf90(i32 *value) {
    value[1]--;
}

// Keeps FUN_006bbf90 alive and static: its callers are not known.
void Unk_InlineUser_006bbf90(i32 *value) {
    FUN_006bbf90(value);
}

struct Unklb1x006f6410Obj;

void FUN_0066da50(char *, Unklb1x006f6410Obj *);

static void FUN_006bbfa0(char *p, Unklb1x006f6410Obj *o) {
    FUN_0066da50(p, o);
}

static __declspec(noinline) i32 FUN_006bbfb0(i32 *value) {
    return *value;
}

// Keeps FUN_006bbfb0 alive and static: its callers are not known.
i32 Unk_InlineUser_006bbfb0(i32 *value) {
    return FUN_006bbfb0(value);
}

static __declspec(noinline) void FUN_006bbfc0(i32 *value) {
    value[1]--;
}

// Keeps FUN_006bbfc0 alive and static: its callers are not known.
void Unk_InlineUser_006bbfc0(i32 *value) {
    FUN_006bbfc0(value);
}

extern i32 PCDeviceHardwareVertexProcessingPC;

i32 Unk_006bbfd0(void) {
    return PCDeviceHardwareVertexProcessingPC;
}

static void FUN_006bbfe0(i32 value) {
    NuShaderManagerSetfv(0x11, (void *)value);
}

// Keeps FUN_006bbfe0 alive and static: its callers are not known.
void Unk_InlineUser_006bbfe0(i32 value) {
    FUN_006bbfe0(value);
}

void FUN_0066a370(i32 a, i32 b, i32 c, i32 d);

static __declspec(noinline) void FUN_006bbff0(i32 value) {
    FUN_0066a370(0x11, 0, 1, value);
}

// Keeps FUN_006bbff0 alive and static: its callers are not known.
void Unk_InlineUser_006bbff0(i32 value) {
    FUN_006bbff0(value);
}

extern u8 g_unk00b10dc8[];

u8 *Unk_006bc000(void) {
    return g_unk00b10dc8;
}

extern char g_unk00b10d98[];

char *Unk_006bc010(void) {
    return g_unk00b10d98;
}

extern u8 g_unk00b10e28[];

u8 *Unk_006bc020(void) {
    return g_unk00b10e28;
}

extern u8 g_unk00b10df8[];

u8 *Unk_006bc030(void) {
    return g_unk00b10df8;
}

static void FUN_006bc040(i32 *s) {
    dat_00b10dc8 = s[0];
    dat_00b10dcc = s[1];
    dat_00b10dd0 = s[2];
    dat_00b10dd4 = s[3];
    dat_00b10dd8 = s[4];
    dat_00b10ddc = s[5];
    dat_00b10de0 = s[6];
    dat_00b10de4 = s[7];
    dat_00b10de8 = s[8];
    dat_00b10dec = s[9];
    dat_00b10df0 = s[10];
    dat_00b10df4 = s[11];
}

extern i32 dat_00b10d98;
extern i32 dat_00b10d9c;
extern i32 dat_00b10da0;
extern i32 dat_00b10da4;
extern i32 dat_00b10da8;
extern i32 dat_00b10dac;
extern i32 dat_00b10db0;
extern i32 dat_00b10db4;
extern i32 dat_00b10db8;
extern i32 dat_00b10dbc;
extern i32 dat_00b10dc0;
extern i32 dat_00b10dc4;

static void FUN_006bc0b0(i32 *s) {
    dat_00b10d98 = s[0];
    dat_00b10d9c = s[1];
    dat_00b10da0 = s[2];
    dat_00b10da4 = s[3];
    dat_00b10da8 = s[4];
    dat_00b10dac = s[5];
    dat_00b10db0 = s[6];
    dat_00b10db4 = s[7];
    dat_00b10db8 = s[8];
    dat_00b10dbc = s[9];
    dat_00b10dc0 = s[10];
    dat_00b10dc4 = s[11];
}

extern i32 dat_00b10e28;
extern i32 dat_00b10e2c;
extern i32 dat_00b10e30;
extern i32 dat_00b10e34;
extern i32 dat_00b10e38;
extern i32 dat_00b10e3c;
extern i32 dat_00b10e40;
extern i32 dat_00b10e44;
extern i32 dat_00b10e48;
extern i32 dat_00b10e4c;
extern i32 dat_00b10e50;
extern i32 dat_00b10e54;

static void FUN_006bc120(i32 *s) {
    dat_00b10e28 = s[0];
    dat_00b10e2c = s[1];
    dat_00b10e30 = s[2];
    dat_00b10e34 = s[3];
    dat_00b10e38 = s[4];
    dat_00b10e3c = s[5];
    dat_00b10e40 = s[6];
    dat_00b10e44 = s[7];
    dat_00b10e48 = s[8];
    dat_00b10e4c = s[9];
    dat_00b10e50 = s[10];
    dat_00b10e54 = s[11];
}

extern i32 dat_00b10df8;
extern i32 dat_00b10dfc;
extern i32 dat_00b10e00;
extern i32 dat_00b10e04;
extern i32 dat_00b10e08;
extern i32 dat_00b10e0c;
extern i32 dat_00b10e10;
extern i32 dat_00b10e14;
extern i32 dat_00b10e18;
extern i32 dat_00b10e1c;
extern i32 dat_00b10e20;
extern i32 dat_00b10e24;

static void FUN_006bc190(i32 *s) {
    dat_00b10df8 = s[0];
    dat_00b10dfc = s[1];
    dat_00b10e00 = s[2];
    dat_00b10e04 = s[3];
    dat_00b10e08 = s[4];
    dat_00b10e0c = s[5];
    dat_00b10e10 = s[6];
    dat_00b10e14 = s[7];
    dat_00b10e18 = s[8];
    dat_00b10e1c = s[9];
    dat_00b10e20 = s[10];
    dat_00b10e24 = s[11];
}

struct NuTexMat16 {
    u32 d[16];
};

extern NuTexMat16 g_unk00b10d50;
extern NuTexMat16 g_unklb1x029965b0;
extern NuTexMat16 g_unk00b07fc0;
extern u32 g_unk02996870;

NuTexMat16 *Unk_006bc200(void) {
    return &g_unk00b10d50;
}

NuTexMat16 *Unk_006bc210(void) {
    return &g_unklb1x029965b0;
}

NuTexMat16 *Unk_006bc220(void) {
    return &g_unk00b07fc0;
}

u32 *Unk_006bc230(void) {
    return &g_unk02996870;
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_unk00973300;
extern u8 g_unk00b10d40[];

static void PcDisplaySetTint(const NUVEC4 *tint) {
    *(NUVEC4 *)g_unk00b10d40 = *tint;
    NuShaderManagerSetfv(0x37, (NUVEC4 *)tint);
}

typedef struct NUVEC4_6bc240 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_6bc240;

#define SHADER_UNIFORM_K_TINT 56

void NuShaderManagerSetfv(i32 semantic, const f32 *values);
extern NUVEC4_6bc240 NuDisplayHandlerTint;

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void PcDisplaySetTint(const NUVEC4_6bc240 *tint) {
    NuDisplayHandlerTint = *tint;
    NuShaderManagerSetfv(SHADER_UNIFORM_K_TINT, &tint->x);
}

void Unk_InlineUser_006bc240(const NUVEC4_6bc240 *tint) {
    PcDisplaySetTint(tint);
}

u8 *Unk_006bc270(void) {
    return g_unk00b10d40;
}

extern i32 g_unk029ddcd0;

static void FUN_006bc280(i32 mode) {
    switch (mode) {
        case 0:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
            PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 0);
            break;
        case 2:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
            PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
            break;
        case 1:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
            PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZFUNC, 8);
            break;
        case 4:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
            PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
            break;
    }
}

// Keeps FUN_006bc280 alive and static: its callers are not known.
void Unk_InlineUser_006bc280(i32 mode) {
    FUN_006bc280(mode);
    FUN_006bc280(mode + 1);
}

static void FUN_006bc380(u32 mode) {
    switch (mode) {
        case 0:
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 0);
            break;
        case 1:
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 1);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 8);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILFUNC, 8);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 8);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILZFAIL, 7);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILPASS, 1);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 0xff);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
            break;
        case 2:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 3);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 1);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 2);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
            break;
        case 3:
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 1);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILFUNC, 6);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILZFAIL, 6);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILPASS, 1);
            PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
            PCDeviceSetRenderState(D3DRS_CCW_STENCILFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
            break;
        case 4:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
            PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
            break;
        case 5:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 3);
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
            PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
            break;
        case 6:
            PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 3);
            PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
            break;
        case 7:
            PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
            PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
            PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
            PCDeviceSetRenderState(D3DRS_STENCILFUNC, 3);
            PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
            PCDeviceSetRenderState(D3DRS_STENCILPASS, 2);
            PCDeviceSetRenderState(D3DRS_STENCILFAIL, 2);
            PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
            PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
            PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
            break;
    }
}

// Keeps FUN_006bc380 alive and static: its callers are not known.
void Unk_InlineUser_006bc380(u32 mode) {
    FUN_006bc380(mode);
    FUN_006bc380(mode + 1);
}

static void PcDisplaySetHandlerMaterial(i32 material) {
    g_unk029ddcd0 = material;
}

i32 Unk_006bc630(void) {
    return g_unk029ddcd0;
}

static void SetDepthMode(i32 mode) {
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

void Unk_InlineUser_006bc640(u32 attribs) {
    SetDepthMode((attribs >> 14) & 3);
}

extern "C" u8 PCDeviceStateCacheEnabled;
extern "C" i32 g_unk009d1f3c;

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

struct Unk6bc810 {
    i32 enabled;
    i32 color;
    f32 f8;
    f32 fc;
    f32 f10;
};

void Unk_006bc7f0(void) {
}

void Unk_006bc800(void) {
}

static void FUN_006bc810(Unk6bc810 *t, i32 zero) {
    if (t->enabled != 0) {
        i32 packed = t->color;
        NUVEC4 colour;
        NUVEC4 params;
        colour.x = (f32)((f32)(packed & 255) / 255.0);
        colour.y = (f32)((f32)((packed >> 8) & 255) / 255.0);
        colour.z = (f32)((f32)((packed >> 16) & 255) / 255.0);
        colour.w = (f32)((f32)((packed >> 24) & 255) / 255.0);
        params.x = t->f8;
        params.y = t->fc;
        params.z = t->fc - t->f8;
        params.w = t->f10;
        NUVEC4 black = {0.0f, 0.0f, 0.0f, 1.0f};
        NuShaderManagerSetfv(0x44, (zero != 0 ? &black.x : &colour.x));
        NuShaderManagerSetfv(0x45, &params.x);
    } else {
        NUVEC4 params = {0.0f, 0.0f, 0.0f, 0.0f};
        NuShaderManagerSetfv(0x45, &params.x);
    }
}

struct Unklb1x006e5de0State {
    Unk6bc810 tex;
};

extern i32 g_unk00972da8;
extern Unklb1x006e5de0State g_unk029ddcd4;

static void FUN_006bc900(const Unklb1x006e5de0State *src) {
    g_unk029ddcd4 = *src;
    if (g_unk00972da8 == 0) {
        FUN_006bc810(&g_unk029ddcd4.tex, 0);
    }
}

static void Unk_006bc950(i32 value) {
    if (g_unk00972da8 != value) {
        g_unk00972da8 = value;
        FUN_006bc810(&g_unk029ddcd4.tex, value);
    }
}

void Unk_006bc970(void) {
}

void Unk_006bc980(void) {
}

i32 Unk_006bc990(void) {
    return 0;
}

void Unk_006bc9a0(void) {
}

i32 Unk_006bc9b0(void) {
    return 0;
}

i32 Unk_006bc9c0(void) {
    return 0;
}

i32 Unk_006bc9d0(void) {
    return 0;
}

i32 Unk_006bc9e0(void) {
    return 0;
}

i32 Unk_006bc9f0(void) {
    return 0;
}

i32 Unk_006bca00(void *unused) {
    return 0;
}

i32 Unk_006bca10(void *unused) {
    return 0;
}

i32 Unk_006bca20(void) {
    return 0;
}

void Unk_006bca30(void *unused0, i32 unused1, i32 *unused2) {
}

void Unk_006bca40(void) {
}

void Unk_006bca50(void) {
}

void Unk_006bca60(void) {
}

void Unk_006bca70(void) {
}

void Unk_006bca80(void) {
}

void Unk_006bca90(void) {
}

void Unk_006bcaa0(void) {
}

void Unk_006bcab0(void) {
}

void Unk_006bcac0(void) {
}

i32 Unk_006bcad0(void) {
    return 1;
}

void Unk_006bcae0(void) {
}

void Unk_006bcaf0(void) {
}

void Unk_006bcb00(void) {
}

extern "C" void *NuAlloc(int size, const char *file, int line);
extern "C" void NuFree(void *ptr, const char *file, int line);
extern "C" i64 NuFileOpenSize(i32 id);
extern "C" i32 NuFileRead(i32 file, void *buf, i32 size);

void Unk_006babc0(void);

struct nunativetex_s;

i32 NuTexCreateNative(nunativetex_s *tex);

struct Unk6bcba0Tex {
    u8 pad0[0x74];
    void *data;
    int size;
    u8 pad7c[4];
};

void Unk_006bcb10(void) {
}

void Unk_006bcb20(void) {
}

struct Unk_006bcb30_Target {
    u8 unk_00[0x1c];
};

struct Unk_006bcb30_Frame {
    Unk_006bcb30_Target targets[5];
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
Unk_006bcb30_Target *PCGraphicsFramebufferTarget(Unk_006bcb30_Frame *frame, i32 index) {
    return &frame->targets[index];
}

void Unk_006bcb50(void) {
}

void Unk_006bcb60(void) {
}

void Unk_006bcb70(void) {
}

void Unk_006bcb80(void) {
}

void Unk_006bcb90(void) {
}

extern "C" int NuTexRead(char *path, Unk6bcba0Tex **cursor) {
    char buf[0x400];
    if (*path == 0) {
        return 0;
    }
    if (NuStrFixExt(buf, path, "dds", 0x400) == 0) {
        Unk_006babc0();
        return 0;
    }
    int file = NuFileOpen(buf, 0);
    if (file == 0) {
        return 0;
    }
    int size = (int)NuFileOpenSize(file);
    void *data = NuAlloc(size, ORIGINAL_FILE, 0x45);
    NuFileRead(file, data, size);
    NuFileClose(file);
    Unk6bcba0Tex *tex = *cursor;
    *cursor = tex + 1;
    memset(tex, 0, 0x80);
    tex->data = data;
    tex->size = size;
    int id = NuTexCreateNative((nunativetex_s *)tex);
    NuFree(data, ORIGINAL_FILE, 0x5c);
    return id;
}

void NuTexCreatePS(NuTex *tex) {
    D3DSURFACE_DESC desc;
    if (tex && tex->unk74 && tex->unk78) {
        NudxFw_D3DBeginCriticalSection();
        d3dxCreateTextureFromFileInMemory(tex->unk74, tex->unk78, &tex->d3dtex);
        tex->d3dtex->GetLevelDesc(0, &desc);
        NudxFw_D3DEndCriticalSection();
        tex->width = desc.Width;
        tex->height = desc.Height;
    }
}

void Unk_006bcd10(void) {
}

void NuTexDestroyPS(NuTex *tex) {
    if (tex && tex->unk74 && tex->unk78) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceReleaseTexture(&tex->d3dtex);
        NudxFw_D3DEndCriticalSection();
    }
}

i32 Unk_006bcd50(void) {
    return 0;
}

int NuTexUnk006bcd60(i32 unused0, i32 unused1) {
    return 0;
}

int NuTexUnk006bcd70(i32 unused) {
    return -1;
}

void NuTexUnk006bcd80(i32 unused) {
}

extern "C" void PCDeviceLoadFileUnk(const char *path, IDirect3DBaseTexture9 **out);
extern "C" void PCDeviceLoadFileLockedUnk(const char *path, IDirect3DTexture9 **out);
extern IDirect3DBaseTexture9 *g_LegoEnvTexture;
extern IDirect3DBaseTexture9 *g_PhongEnvTexture;
extern IDirect3DTexture9 *g_permTexture2d;
extern IDirect3DTexture9 *g_permGradTexture;

void Unk_006bcd90(void) {
}

void _NuTexSetTextureWithStagePS(NuTex *tex, u32 stage) {
    PCDeviceSetTexture(stage, tex->d3dtex);
}

i32 Unk_006bcdc0(void) {
    return 0;
}

extern "C" void NuTexInitExPS() {
    PCDeviceLoadFileUnk("pc\\stuff\\LegoCubeMap.dds", &g_LegoEnvTexture);
    PCDeviceLoadFileUnk("pc\\stuff\\PhongMap.dds", &g_PhongEnvTexture);
    PCDeviceLoadFileLockedUnk("c:\\cutviewer\\permTexture2d.dds", &g_permTexture2d);
    if (g_permTexture2d == 0) {
        PCDeviceLoadFileLockedUnk("c:\\_PC GSCs\\permTexture2d.dds", &g_permTexture2d);
    }
    PCDeviceLoadFileLockedUnk("c:\\cutviewer\\permGradTexture.dds", &g_permGradTexture);
    if (g_permGradTexture == 0) {
        PCDeviceLoadFileLockedUnk("c:\\_PC GSCs\\permGradTexture.dds", &g_permGradTexture);
    }
}

void NuTexUnk006bce50(void *unused0, void *unused1, f32 unused2, f32 unused3, f32 unused4, f32 unused5, f32 unused6) {
}

void Unk_006bce60(void) {
}

void NuTexUnk006bce70() {
}

int NuTexCreateNative(NuTex *tex);

int NuTexGetUnresolvedTextureTIDPS() {
    if (g_nutex_unresolved_tid == -1) {
        NuTex *tex = (NuTex *)NuAlloc(0x80, ORIGINAL_FILE, 0x107);
        memset(tex, 0, 0x80);
        tex->unk74 = (int)g_nutex_unresolved_bits;
        tex->unk78 = 0x2080;
        g_nutex_unresolved_tid = NuTexCreateNative(tex);
    }
    return g_nutex_unresolved_tid;
}

// Bits per pixel by texture format; case bodies are in source order, the
// jump table is by case value.
int NuTexPixelBits(int format) {
    switch (format) {
        case 0:
        case 1:
            return 16;
        case 2:
            return 24;
        case 3:
            return 32;
        case 5:
        case 20:
            return 8;
        case 4:
            return 4;
        default:
            return 0;
    }
}

i32 NuTexPixelBits(i32 type);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuTexImageSize(i32 type, i32 width, i32 height) {
    return NuTexPixelBits(type) * width * height / 8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuTexImageSizeMips(i32 type, i32 width, i32 height, i32 mips) {
    i32 bits = NuTexPixelBits(type);
    i32 size = (bits * width * height) >> 3;
    i32 level;

    for (level = 0; level < mips;) {
        level++;
        size += ((width >> level) * (height >> level) * bits) >> 3;
    }
    return size;
}

__int64 NuFilePos(int file);
__int64 NuFileSeek(int file, __int64 offset, int whence);

struct NuTexBmpColour {
    u8 blue, green, red, reserved;
};

struct NuTexBmpFileHeader { // 2 + the 14 file bytes
    u16 pad;
    u16 type;
    u32 size;
    u16 reserved1;
    u16 reserved2;
    u32 data_offset;
};

struct NuTexBmpInfoHeader { // 40
    u32 size;
    i32 width;
    i32 height;
    u16 planes;
    u16 bit_count;
    u32 compression;
    u32 image_size;
    i32 x_pels;
    i32 y_pels;
    u32 colours_used;
    u32 colours_important;
};

struct NuTexBmp { // 0x24
    i32 type;
    i32 width;
    i32 height;
    i32 mips;
    u8 *data;    // 0x10
    u8 *palette; // 0x14
    i32 unk18[3];
};

extern char g_unk029deed8[];
extern NuTexBmpColour g_unk029def58[256];

i32 _NuTexReadBitmapMM2(char *path, i32 mips, NuTexBmp *bitmap) {
    i32 file;
    NuTexBmpFileHeader file_header;
    NuTexBmpInfoHeader info_header;
    i32 palette_size;
    i32 width;
    i32 height;
    i32 levels;
    i32 row_size;
    i32 size;
    u8 *row;
    u8 *top;
    u8 *bottom;
    NuTexBmpColour swapped;
    u8 blue;
    i32 i;

    file = NuFileOpen(path, 0);
    if (file != 0) {
        if (bitmap != NULL) {
            memset(bitmap, 0, sizeof(*bitmap));
            NuFilePos(file);
            NuFileRead(file, &file_header.type, 14);
            NuFileRead(file, &info_header, sizeof(info_header));
            switch (info_header.bit_count) {
                case 32:
                    bitmap->type = 3;
                    palette_size = 0;
                    break;
                case 24:
                    bitmap->type = 2;
                    palette_size = 0;
                    break;
                case 4:
                    bitmap->type = 4;
                    palette_size = 0x40;
                    NuFileRead(file, g_unk029def58, 0x40);
                    for (i = 0; i < 0x10; i++) {
                        swapped = g_unk029def58[i];
                        blue = swapped.blue;
                        swapped.blue = swapped.red;
                        swapped.red = blue;
                        g_unk029def58[i] = swapped;
                    }
                    break;
                case 8:
                    bitmap->type = 5;
                    palette_size = 0x400;
                    NuFileRead(file, g_unk029def58, 0x400);
                    for (i = 0; i < 0x100; i++) {
                        swapped = g_unk029def58[i];
                        blue = swapped.blue;
                        swapped.blue = swapped.red;
                        swapped.red = blue;
                        g_unk029def58[i] = swapped;
                    }
                    break;
                default:
                    PCGraphicsError(info_header.bit_count, path);
                    break;
            }
            bitmap->width = info_header.width;
            bitmap->height = info_header.height;
            bitmap->mips = mips;
            row_size = (NuTexPixelBits(bitmap->type) * info_header.width + 7) / 8;
            width = info_header.width;
            height = info_header.height;
            levels = mips + 1;
            size = 0;
            do {
                i32 level_size = NuTexPixelBits(bitmap->type) * height * width / 8;
                width >>= 1;
                height >>= 1;
                levels--;
                size += level_size;
            } while (levels != 0);
            bitmap->data = (u8 *)NuAlloc(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1c3);
            if (palette_size != 0) {
                bitmap->palette = (u8 *)NuAlloc(palette_size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1c6);
            } else {
                bitmap->palette = NULL;
            }
            _flushall();
            NuFileSeek(file, file_header.data_offset, 0);
            NuFileRead(file, bitmap->data, NuTexPixelBits(bitmap->type) * bitmap->height * bitmap->width / 8);
            row = (u8 *)NuAlloc(row_size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1ce);
            top = bitmap->data;
            bottom = top + NuTexPixelBits(bitmap->type) * bitmap->height * bitmap->width / 8 - row_size;
            while (bottom > top) {
                memcpy(row, top, row_size);
                memcpy(top, bottom, row_size);
                memcpy(bottom, row, row_size);
                top += row_size;
                bottom -= row_size;
            }
            NuFree(row, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1dd);
            if (palette_size != 0) {
                memcpy(bitmap->palette, g_unk029def58, palette_size);
            }
        }
        NuFileClose(file);
        return 1;
    }
    sprintf(g_unk029deed8, "Cannot open file: %s", path);
    return 0;
}

NuTexBmp *FUN_006bd370(char *path) {
    NuTexBmp *bitmap = (NuTexBmp *)NuAlloc(sizeof(NuTexBmp), "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x20f);
    if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
        NuFree(bitmap, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x213);
        return NULL;
    }
    return bitmap;
}

struct NuTexUnk006bd3c0Tex {
    char pad0[0x7c];
    IDirect3DTexture9 *d3dtex;
};

static inline void *Alloc(u32 *p, i32 size) {
    void *r = (void *)((*p + 0x7f) & ~0x7f);
    *p = ((*p + 0x7f) & ~0x7f) + size;
    return r;
}

u32 NuTexUnk006bd3c0(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h, i32 mode) {
    u32 ret = 0;
    IDirect3DTexture9 *tex = NuTextureGetDimensions(tex_id)->d3dtex;
    D3DLOCKED_RECT lr;
    tex->LockRect(0, &lr, 0, 0x10);
    switch (mode) {
        case 0: {
            void *dst = Alloc(offset, w * h * 4);
            memcpy(dst, lr.pBits, w * h * 4);
            ret = (u32)dst;
            break;
        }
        case 1: {
            void *dst = Alloc(offset, w * h * 16);
            memcpy(dst, lr.pBits, w * h * 16);
            ret = (u32)dst;
            break;
        }
    }
    tex->UnlockRect(0);
    return ret;
}

struct Unk6bd460Info {
    i32 w; // 0x00
    i32 h; // 0x04
    char pad8[0x38 - 8];
    i32 fmt; // 0x38
};

struct Unk6bd460Tex {
    char pad0[0xc];
    u32 w; // 0x0c
    u32 h; // 0x10
    char pad14[0x1c - 0x14];
    u32 mips; // 0x1c
    char pad20[0x80 - 0x20];
    char data[1]; // 0x80
};

u8 PcGetFlag009d0cd0(void);

int bgProcIsBgThread(void);
extern i32 g_unk009207e4;

extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource);

void FUN_006bd460(Unk6bd460Info *info, Unk6bd460Tex *tex, u32 size, IDirect3DTexture9 **out) {
    *out = 0;
    i32 format = 0;
    u32 skip = 0;
    i32 type = info->fmt;
    if ((type == 1 || type == 2 || type == 6) && info->w > 16 && info->h > 16) {
        if (g_unk009207e4 == 0) {
            skip = 1;
        }
        const char *data = tex->data;
        u32 levels = tex->mips < 1 ? 1 : tex->mips;
        switch (type) {
            case 1:
            case 2:
                format = 0x31545844;
                break;
            case 6:
                format = 0x35545844;
                break;
            default:
                PCGraphicsError();
                break;
        }
        if (skip >= levels) {
            skip = 0;
        }
        NudxFw_D3DBeginCriticalSection();
        u32 w = tex->w >> skip < 1 ? 1 : tex->w >> skip;
        u32 h = tex->h >> skip < 1 ? 1 : tex->h >> skip;
        PCDeviceCreateTexture(h, w, levels - skip, 0, format, 1, (void **)out);
        NudxFw_D3DEndCriticalSection();
        if (bgProcIsBgThread() != 0 && PcGetFlag009d0cd0() != 0) {
            Sleep(10);
        }
        const char *src = data;
        u32 hh = tex->h;
        u32 ww = tex->w;
        for (u32 i = 0; i != levels; i++) {
            u32 bh = hh >> 2 < 1 ? 1 : hh >> 2;
            u32 bw = ww >> 2 < 1 ? 1 : ww >> 2;
            u32 row = bh * (format == 0x31545844 ? 8 : 16);
            if (i < skip) {
                src += row * bw;
            } else {
                D3DLOCKED_RECT lr;
                NudxFw_D3DBeginCriticalSection();
                HRESULT hr = (*out)->LockRect(i - skip, &lr, 0, 0);
                NudxFw_D3DEndCriticalSection();
                if (hr >= 0) {
                    char *dst = (char *)lr.pBits;
                    for (u32 n = 0; n != bw; n++) {
                        memcpy(dst, src, row);
                        src += row;
                        dst += lr.Pitch;
                    }
                    NudxFw_D3DBeginCriticalSection();
                    (*out)->UnlockRect(i - skip);
                    NudxFw_D3DEndCriticalSection();
                }
            }
            hh = hh >> 1 >= 1 ? hh >> 1 : 1;
            ww = ww >> 1 >= 1 ? ww >> 1 : 1;
        }
    } else {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateTextureFromMemoryEx(tex, size, -3, -3, -1, 0, 0, 1, -1, -1, 0, 0, 0, (void **)out);
        NudxFw_D3DEndCriticalSection();
    }
}

extern i32 g_unk029ddcb4;

void Unk_006bd6d0(void) {
    g_unk029ddcb4 = 0;
    g_nutex_029ddcb8 = 0;
}

void NuTexUnk006bd6e0() {
    g_nutex_029ddcb0 = 1;
    g_nutex_029ddcb8 = 0;
}

extern "C" float NuRandFloatSeeded(unsigned int *seed);

// The fields of NUMTL the water table update reads.
struct WaterMaterial {
    u8 pad00[0x60];
    f32 transform_scale; // 0x60
    u8 pad64[0x6c - 0x64];
    f32 amplitude; // 0x6c
};

extern WaterMaterial *g_nutex_029ddcbc;
extern i32 g_nutex_029ddcc0;
extern i32 g_unk00ad4e98;
extern NUVEC4 g_unk029be910[32];
extern "C" NUMTX CameraMtx;

void FUN_006bd700(f32 time, i32 unused, WaterMaterial *material) {
    NUMTX matrix;
    NUVEC scale;
    u32 seed;
    f32 radius;
    i32 i;
    scale.x = 0.5f;
    scale.y = 0.5f;
    scale.z = 0.5f;
    if (g_nutex_029ddcbc == NULL) {
        g_nutex_029ddcbc = material;
    }
    if (g_nutex_029ddcc0 != g_unk00ad4e98) {
        g_unk00972da0 += material->transform_scale * g_unk00972d9c;
    }
    if (g_nutex_029ddcbc == material && g_nutex_029ddcc0 == g_unk00ad4e98) {
        return;
    }
    g_nutex_029ddcc0 = g_unk00ad4e98;
    g_nutex_029ddcbc = material;
    NuMtxInvR(&matrix, &CameraMtx);
    NuMtxScale(&matrix, &scale);
    matrix.m03 = matrix.m13 = matrix.m23 = 0.0f;
    seed = 0x11;
    radius = material->amplitude * time;
    NuRandFloatSeeded(&seed);
    for (i = 0; i < 32; ++i) {
        NUVEC point;
        NUVEC transformed;
        f64 speed = (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.8f) * g_unk00972da0;
        point.x = NuRandFloatSeeded(&seed) * (f64)6.283f + speed;
        point.x = NuSinApprox((i32)(point.x * (f64)10430.378f)) * radius;
        point.y = 0.0f;
        speed = (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.7f) * g_unk00972da0;
        point.z = NuRandFloatSeeded(&seed) * (f64)6.283f + speed;
        point.z = NuSinApprox((i32)(point.z * (f64)10430.378f)) * radius;
        NuVecMtxTransformH(&transformed, &point, &matrix);
        g_unk029be910[i].x = transformed.x;
        g_unk029be910[i].y = transformed.y;
        g_unk029be910[i].z = 1.0f;
        g_unk029be910[i].w = point.x;
    }
}

void NuTexUnk006bd8c0() {
    if (g_nutex_029ddcc4) {
        g_nutex_029ddcc4->Release();
        g_nutex_029ddcc4 = 0;
    }
}

// ID3DXEffect, down to the one method used here.
struct WaterEffect;

struct WaterEffectVt {
    u8 pad00[0x90];
    i32(__stdcall *SetVectorArray)(WaterEffect *, const char *, const void *, u32);
};

struct WaterEffect {
    WaterEffectVt *vt;
};

struct WaterSurface {
    u8 pad00[0x3c];
    i32 first_vertex; // 0x3c
};

struct WaterGeom {
    u8 pad00[0x10];
    i32 vertex_count; // 0x10
    u8 pad14[0x2c - 0x14];
    WaterSurface *surface; // 0x2c
    u8 pad30[0x48 - 0x30];
    void *vertex_buffer; // 0x48
    u8 pad4c[0x6c - 0x4c];
    i32 stream_format; // 0x6c
};

struct WaterVertex { // 0x24
    NUVEC position;
    u8 pad0c[0x24 - 0xc];
};

struct Unk_VtObj2;
struct Unk_VtObj;

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
extern "C" i32 PCDeviceUnlockVertexBuffer(Unk_VtObj *o);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void *resource);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);

void _NuWaterPrepareVertexData(i32 unused, WaterGeom *geom, WaterEffect *effect) {
    u32 seed;
    WaterVertex *vertices;
    f32 *indices;
    f32 *index;
    WaterVertex *vertex;
    i32 i;
    effect->vt->SetVectorArray(effect, "mtxWaterTable", g_unk029be910, 32);
    if (g_nutex_029ddcc4 == NULL) {
        PCDeviceCreateVertexBuffer(0x17700, 0x208, 0, 0, (void **)&g_nutex_029ddcc4);
    }
    NudxFw_D3DBeginCriticalSection();
    FUN_005295a0(geom->surface->first_vertex * 0x24, geom->vertex_count * 0x24, (i32)&vertices, 0, (Unk_VtObj2 *)geom->vertex_buffer);
    FUN_005295a0(0, 0, (i32)&indices, 0x2000, (Unk_VtObj2 *)g_nutex_029ddcc4);
    index = indices;
    vertex = vertices;
    for (i = 0; i < geom->vertex_count; ++i) {
        f32 x = vertex[i].position.x;
        f32 z = vertex[i].position.z;
        u32 cell_x = (u32)x;
        u32 cell_z = (u32)z;

        seed = (((cell_z << 2) ^ cell_x) << 3) ^ (cell_z * cell_x);
        index[i] = (f32)(((i32)(NuRandFloatSeeded(&seed) * 1.5 + z) + (i32)(NuRandFloatSeeded(&seed) * 1.5 + x)) & 0x1f);
    }
    PCDeviceUnlockVertexBuffer((Unk_VtObj *)geom->vertex_buffer);
    PCDeviceUnlockVertexBuffer((Unk_VtObj *)g_nutex_029ddcc4);
    if (geom->stream_format == 0x400 || geom->stream_format == 0x480) {
        PCDeviceSetStreamSource(2, g_nutex_029ddcc4, 0, 4);
    } else {
        PCDeviceSetStreamSource(1, g_nutex_029ddcc4, 0, 4);
    }
    NudxFw_D3DEndCriticalSection();
}

void Unk_006bdad0(void) {
    Unk_006babc0();
}

void NuTexUnk006bdae0(float f) {
    NuShaderObjectBaseSetWaterSpeed(f);
}

void Unk_006bdaf0(void) {
}

void FUN_006bdb00(void) {
    Unk_006babc0();
}

void Unk_006bdb10(void) {
    Unk_006babc0();
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

static __declspec(noinline) void Unk_006bdb20(u32 reg, i32 floats, const f32 *data) {
    PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006bdb20 alive and static until its caller is in this file.
void Unk_InlineUser_006bdb20(u32 reg, i32 floats, const f32 *data) {
    Unk_006bdb20(reg, floats, data);
}

static __declspec(noinline) void Unk_006bdb40(u32 reg, i32 floats, const f32 *data) {
    PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006bdb40 alive and static until its caller is in this file.
void Unk_InlineUser_006bdb40(u32 reg, i32 floats, const f32 *data) {
    Unk_006bdb40(reg, floats, data);
}

static void FUN_006bdb60(void **pair) {
    if (pair) {
        if (g_nutex_029ddcc8 != pair[0]) {
            PCDeviceSetVertexShader(pair[0]);
            g_nutex_029ddcc8 = pair[0];
        }
        if (g_nutex_029ddccc != pair[1]) {
            PCDeviceSetPixelShader(pair[1]);
            g_nutex_029ddccc = pair[1];
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
    }
}

extern NuTexMat16 g_unk029968c8;
extern NuTexMat16 g_unk029963e8;
extern u32 g_unk00ad5860;
extern u32 g_unk00ad5864;
extern u32 g_unk00ad5868;
extern u32 g_unk00ad586c;
extern u32 g_unk02996874;
extern u32 g_unk02996878;
extern u32 g_unk0299687c;

struct Unk00b09748 {
    void *p;
    i32 v;
};

extern Unk00b09748 g_unk00b09748[16];
extern u8 g_unk02994248;

void Unk_006bdbd0(void) {
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
}

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
void __stdcall Unk_006bdbe0(u32 reg, const f32 *data, i32 floats) {
    PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

void Unk_006bdc10(void **pair) {
    FUN_006bdb60(pair);
}

void Unk_006bdc20(void) {
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
}

void NuTexResetState(void) {
    g_unk00b10d50 = *(NuTexMat16 *)&numtx_identity;
    g_unklb1x029965b0 = *(NuTexMat16 *)&numtx_identity;
    g_unk00b07fc0 = *(NuTexMat16 *)&numtx_identity;
    g_unk029968c8 = *(NuTexMat16 *)&numtx_identity;
    g_unk029963e8 = *(NuTexMat16 *)&numtx_identity;
    g_unk02996870 = g_unk00ad5860;
    g_unk02996874 = g_unk00ad5864;
    g_unk02996878 = g_unk00ad5868;
    g_unk0299687c = g_unk00ad586c;
    for (i32 i = 0; i != 16; i++) {
        g_unk00b09748[i].v = 0;
        g_unk00b09748[i].p = g_unk012449d0;
    }
    memset(g_unk00b09748, 0xff, 0x80);
    memset(g_unk00b10d98, 0, 0xc0);
    g_unk02994248 = 0;
}

void NuTexSetViewport(int x, int y, int w, int h) {
    g_nutex_viewport.X = x;
    g_nutex_viewport.Y = y;
    g_nutex_viewport.Width = w;
    g_nutex_viewport.Height = h;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    NuVpSubmit(&g_nutex_viewport);
}

void FUN_006bdd60(i32 *x, i32 *y, i32 *width, i32 *height) {
    *x = g_nutex_viewport.X;
    *y = g_nutex_viewport.Y;
    *width = g_nutex_viewport.Width;
    *height = g_nutex_viewport.Height;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_nutex_pc(f32 *v, f32 a, i32 i) {
    NuMtxCopyInline(v + 32, v + 16);
}

extern "C" i32 PCDeviceSamplerInvalidation[16][2];
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

#define SHADER_UNIFORM_FRUSTUM_PARAMS 71

#define SHADER_UNIFORM_PROJECTION_PARAMS 70

#define SHADER_UNIFORM_WORLD_CAM_POS 90

#define SHADER_UNIFORM_VIEW_PROJ 19

#define SHADER_UNIFORM_VIEW_MATRIX 18

NUMTX PcGeometryInverseViewProjectionMatrix = {0};

__declspec(align(16)) NUMTX PcGeometryViewProjectionMatrix = {0};
extern "C" NUVEC4 PcGeometryDistanceOrigin;

NUMTX PcGeometryProjectionMatrix = {0};
NUMTX PcGeometryViewMatrix = {0};
NUMTX PcGeometryAdjustedProjectionMatrix = {0};
NUMTX PcGeometryTranslationMatrix = {0};
NUMTX PcGeometryScaleMatrix = {0};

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

RENDER_POST_VIEWPORT_PREFIX RenderPostViewportPrefix = {
    0.0f, 0.0f, 640.0f, 224.0f, 0.0f, 0.0f, 640.0f, 224.0f, 1.0f, 1.0f, 0.0f, 0.0f, {1.0f, 1.0f, 0.0f, 0.0f}};

void PcUpdateGeometryCameraOrigin(NUMTX *view, NUMTX *projection) {
    NUVEC scale;
    NUVEC translation;
    scale.z = 1.0f;
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = 0.0f;
    scale.x = RenderPostViewportPrefix.projection_adjust.x_scale;
    scale.y = RenderPostViewportPrefix.projection_adjust.y_scale;
    NuMtxSetScale(&PcGeometryScaleMatrix, &scale);
    translation.x = RenderPostViewportPrefix.projection_adjust.x_offset;
    translation.y = RenderPostViewportPrefix.projection_adjust.y_offset;
    NuMtxSetTranslation(&PcGeometryTranslationMatrix, &translation);
    NuMtxMulH(&PcGeometryAdjustedProjectionMatrix, projection, &PcGeometryScaleMatrix);
    NuMtxMulH(&PcGeometryAdjustedProjectionMatrix, &PcGeometryAdjustedProjectionMatrix, &PcGeometryTranslationMatrix);
    PcGeometryViewMatrix = *view;
    PcGeometryProjectionMatrix = PcGeometryAdjustedProjectionMatrix;
    NUMTX view_inverse;
    NuMtxInvH(&view_inverse, &PcGeometryViewMatrix);
    PcGeometryDistanceOrigin.x = view_inverse.m30 / view_inverse.m33;
    PcGeometryDistanceOrigin.y = view_inverse.m31 / view_inverse.m33;
    PcGeometryDistanceOrigin.z = view_inverse.m32 / view_inverse.m33;
    PcGeometryDistanceOrigin.w = 1.0f;
    NuMtxMulH(&PcGeometryViewProjectionMatrix, &PcGeometryViewMatrix, &PcGeometryProjectionMatrix);
    NuMtxInvH(&PcGeometryInverseViewProjectionMatrix, &PcGeometryViewProjectionMatrix);
    NuShaderManagerSetfv(SHADER_UNIFORM_VIEW_MATRIX, &PcGeometryViewMatrix.m00);
    NuShaderManagerSetfv(SHADER_UNIFORM_VIEW_PROJ, &PcGeometryViewProjectionMatrix.m00);
    NuShaderManagerSetfv(SHADER_UNIFORM_WORLD_CAM_POS, &PcGeometryDistanceOrigin.x);
    f32 fovy;
    f32 aspect;
    f32 z_near;
    f32 z_far;
    NuMtxGetPerspectiveD3D(&PcGeometryProjectionMatrix, &fovy, &aspect, &z_near, &z_far);
    NUVEC4 depth = {z_near, z_far, z_far - z_near, 1.0f / PcGeometryProjectionMatrix.m22};
    NuShaderManagerSetfv(SHADER_UNIFORM_PROJECTION_PARAMS, &depth.x);
    NUVEC4 frustum;
    NuMtxGetFrustumD3D(&PcGeometryProjectionMatrix, &frustum.x, &frustum.y, &frustum.z, &frustum.w, &z_near, &z_far);
    frustum.y -= frustum.x;
    frustum.w -= frustum.z;
    NuShaderManagerSetfv(SHADER_UNIFORM_FRUSTUM_PARAMS, &frustum.x);
}

i32 Unk_006bdf90(i32 a) {
    return a;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple) {
    union {
        f32 value;
        u32 bits;
    } bias;

    PCDeviceSetSamplerState(stage, D3DSAMP_MAXMIPLEVEL, tuple[0] & 15);
    if ((((tuple[0] >> 4) ^ tuple[0]) & 15) == 0) {
        bias.value = -10.0f;
        PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
    } else {
        bias.value = 0.0f;
        PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
    }
    PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSU, (tuple[0] >> 8) & 7);
    PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSV, (tuple[0] >> 11) & 7);
    PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSW, (tuple[0] >> 14) & 7);
    PCDeviceSetSamplerState(stage, D3DSAMP_MAGFILTER, (tuple[0] >> 17) & 7);
    PCDeviceSetSamplerState(stage, D3DSAMP_MINFILTER, (tuple[0] >> 20) & 7);
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPFILTER, (tuple[0] >> 23) & 7);
    PCDeviceSetSamplerState(stage, D3DSAMP_BORDERCOLOR, tuple[1]);
    PCDeviceSamplerInvalidation[stage][0] = tuple[0];
    PCDeviceSamplerInvalidation[stage][1] = tuple[1];
}

#define NUMTL_ZMODE_OFF 3 /* no z buffer */

#define NUMTL_ZMODE_ALWAYS 2 /* z write without a z test */

#define NUMTL_ZMODE_READ_ONLY 1 /* z test, no z write */

#define NUMTL_ZMODE_NORMAL 0 /* z test (less or equal) and z write */

extern i32 NuDisplayHandlerZMode;

static void PCDisplayHandlerSetZMode(i32 mode) {
    NuDisplayHandlerZMode = mode;
    switch (mode) {
        case NUMTL_ZMODE_NORMAL:
            PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
            break;
        case NUMTL_ZMODE_READ_ONLY:
            PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 0);
            PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
            break;
        case NUMTL_ZMODE_ALWAYS:
            PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
            PCDeviceSetRenderState(D3DRS_ZFUNC, 8);
            break;
        case NUMTL_ZMODE_OFF:
            PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
            break;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode) {
    PCDisplayHandlerSetZMode(mode);
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct nutexbmp_s { // size 0x24
    i32 type;               // 0x00
    i32 width;              // 0x04
    i32 height;             // 0x08
    i32 mips;               // 0x0c
    u8 *data;               // 0x10
    u8 *palette;            // 0x14
    u32 unknown_18[3];      // 0x18
} NUTEXBMP;

extern i32 NuQFntScanY;
extern i32 NuQFntScanX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                                // size 0x4c
    u8 unknown_0000[6];                         // 0x00
    u16 flags;                                  // 0x06
    i32 size;                                   // 0x08
    i32 glyph_count;                            // 0x0c
    i32 unicode_count;                          // 0x10
    f32 height;                                 // 0x14
    f32 baseline;                               // 0x18
    f32 space_width;                            // 0x1c
    i32 mode;                                   // 0x20
    f32 ic_gap;                                 // 0x24
    void *legacy_font;                          // 0x28
    f32 *x_scale;                               // 0x2c
    f32 *y_scale;                               // 0x30
    VUFNTCHAR *glyphs;                          // 0x34
    VUCHARIDX *unicode_map;                     // 0x38
    void *hdr;                                  // 0x3c
    struct numtl_s *material;                   // 0x40
    u32 *color_abgr;                            // 0x44
    struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void Unk_006be090(i32 mode, u32 arg) {
    FUN_006bc6d0(mode, arg);
}

void Unk_006be0b0(void) {
    PCGraphicsError();
}

u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuQFntAsciiToQCode(VUFNT *font, u16 *encoded, const char *text) {
    while (*text != '\0') {
        *encoded = UnicodeToIndexFast(font->unicode_map, font->unicode_count, (u16)(i16)*text);
        text++;
        encoded++;
    }
    *encoded = 0;
}

static i32 NuQFntColumnDiffers8(NUTEXBMP *bitmap, i32 x, i32 y, i32 count, i32 value) {
    i32 width = bitmap->width;
    u8 *texel = bitmap->data + width * y + x;
    i32 i;

    for (i = 0; i < count; i++) {
        if (*texel != value) {
            return 1;
        }
        texel += width;
    }
    return 0;
}

static i32 NuQFntColumnOpaque32(NUTEXBMP *bitmap, i32 x, i32 y, i32 count) {
    i32 width = bitmap->width;
    u8 *alpha = bitmap->data + (width * y + x) * 4 + 3;
    i32 i;

    for (i = 0; i < count && y + i < bitmap->height; i++) {
        if (*alpha != 0) {
            return 1;
        }
        alpha += width * 4;
    }
    return 0;
}

static i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
    while (1) {
        if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

static i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
    while (1) {
        if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

void Unk_006be390(void) {
    NuQFntScanY = 0;
    NuQFntScanX = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntNextGlyph8(NUTEXBMP *bitmap, i32 count, i32 value, f32 *x, f32 *y, f32 *width) {
    i32 exhausted = 0;
    i32 start;

    if (!NuQFntFindGlyphStart8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
        exhausted = 1;
        NuQFntScanX = 0;
        NuQFntScanY = 0;
    }
    *x = (f32)NuQFntScanX;
    *y = (f32)NuQFntScanY;
    start = NuQFntScanX;
    if (!NuQFntFindGlyphEnd8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
        exhausted = 1;
        NuQFntScanX = bitmap->width;
        NuQFntScanY = bitmap->height;
    }
    *width = (f32)(NuQFntScanX - start);
    return exhausted;
}

static i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
    while (1) {
        if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

static i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
    while (1) {
        if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntNextGlyph32(NUTEXBMP *bitmap, i32 count, f32 *x, f32 *y, f32 *width) {
    i32 exhausted = 0;
    i32 start;

    if (!NuQFntFindGlyphStart32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
        exhausted = 1;
        NuQFntScanY = 0;
        NuQFntScanX = 0;
    }
    *x = (f32)NuQFntScanX;
    *y = (f32)NuQFntScanY;
    start = NuQFntScanX;
    if (!NuQFntFindGlyphEnd32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
        exhausted = 1;
        NuQFntScanX = bitmap->width;
        NuQFntScanY = bitmap->height;
    }
    *width = (f32)(NuQFntScanX - start);
    return exhausted;
}

// The copies of NuQFntMapLookup inlined into NuQFntCreateBitmap. Calling it
// from the lookup itself widens the u16 returns, so the body is repeated.
static __forceinline u16 NuQFntMapFind(VUCHARIDX *map, i32 count, u16 unicode) {
    for (u16 i = 0; i < count; i++) {
        if (map[i].unicode == unicode) {
            return map[i].index;
        }
    }
    return 0xffff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
static __declspec(noinline) u16 NuQFntMapLookup(VUCHARIDX *map, i32 count, u16 unicode) {
    for (u16 i = 0; i < count; i++) {
        if (map[i].unicode == unicode) {
            return map[i].index;
        }
    }
    return 0xffff;
}

// Keeps NuQFntMapLookup alive and static until its caller is in this file.
u16 Unk_InlineUser_006be510(VUCHARIDX *map, i32 count, u16 unicode) {
    return NuQFntMapLookup(map, count, unicode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
static i32 NuQFntMapAdd(VUCHARIDX *map, i32 slot, u16 unicode, u16 index) {
    if (slot > 808 || slot < 0) {
        PCGraphicsError();
    }
    map[slot].unicode = unicode;
    map[slot].index = index;
    return slot + 1;
}

struct nuqfnt_render_data_s { // size 0x58
    u32 colour;               // 0x00
    u8 pad04[0x50 - 4];
    f32 x_scale; // 0x50
    f32 y_scale; // 0x54
};

struct numtl_s *NuMtlCreateEx(i32 count, u32 plane);
extern "C" void NuMtlUpdate(struct numtl_s *mtl);

i32 NuTexGetWidth(i32 tex_id);
i32 NuTexGetHeight(i32 tex_id);

// from saga-pc nu2api/nu3d_pc_includes.cpp
static i32 NuQFntAtlasReadPS(VUFNT *font, i32 texture_id, i32 flags, i32 plane, VARIPTR *buffer, VARIPTR end) {
    struct nuqfnt_render_data_s *platform;
    struct numtl_s *material;

    NuTexGetWidth(texture_id);
    NuTexGetHeight(texture_id);
    buffer->addr = (buffer->addr + 15) & ~15U;
    font->platform_data = (struct nuqfnt_render_data_s *)buffer->void_ptr;
    buffer->addr += sizeof(struct nuqfnt_render_data_s);
    platform = font->platform_data;
    font->x_scale = &platform->x_scale;
    font->y_scale = &platform->y_scale;
    font->color_abgr = &platform->colour;
    font->material = NuMtlCreateEx(1, plane);
    if (font->material != NULL) {
        font->material->diffuse_r = 1.0f;
        font->material->diffuse_g = 1.0f;
        font->material->diffuse_b = 1.0f;
        font->material->attribs.word = (font->material->attribs.word & ~0x1000U) | 0x2000U;
        font->material->attribs.word |= 0xc000U;
        font->material->opacity = 1.0f;
        font->material->attribs.word = (font->material->attribs.word & ~14U) | 1U;
        font->material->attribs.word |= 0x40000U;
        font->material->tex_id = (i16)texture_id;
        material = font->material;
        if (flags & 8) {
            material->attribs.word2 &= ~4U;
        } else {
            material->attribs.word2 |= 4U;
        }
        font->material->attribs.word = (font->material->attribs.word & ~0x10000U) | 0x20000U;
        if (flags & 2) {
            font->material->attribs.word &= ~15U;
        } else {
            font->material->attribs.word = (font->material->attribs.word & ~14U) | 1U;
        }
        if (flags & 0x40) {
            font->material->attribs.word &= ~0xc000U;
        } else if (flags & 0x20) {
            font->material->attribs.word = (font->material->attribs.word & ~0x8000U) | 0x4000U;
        } else {
            font->material->attribs.word |= 0xc000U;
        }
        if (flags & 4) {
            font->material->attribs.word = (font->material->attribs.word & ~0x20U) | 0x10U;
        } else if (flags & 0x10) {
            font->material->attribs.word = (font->material->attribs.word & ~0x10U) | 0x20U;
        } else {
            font->material->attribs.word &= ~0x30U;
        }
        NuMtlUpdate(font->material);
        return 1;
    }
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
int NuQFntMapCompare(const void *a, const void *b) {
    u16 left = ((const VUCHARIDX *)a)->unicode;
    u16 right = ((const VUCHARIDX *)b)->unicode;

    if (left < right) {
        return -1;
    }
    return left != right;
}

extern "C" int NuStrLenW(const u16 *s);

unsigned char NuToUpper(unsigned char c);

static inline NuTexBmp *NuTexCreateBmp(char *path) {
    NuTexBmp *bitmap = (NuTexBmp *)NuAlloc(sizeof(NuTexBmp), ORIGINAL_FILE, 0x20f);
    if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
        NuFree(bitmap, ORIGINAL_FILE, 0x213);
        return NULL;
    }
    return bitmap;
}

static inline void NuQFntScanReset(void) {
    NuQFntScanY = 0;
    NuQFntScanX = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
VUFNT *NuQFntCreateBitmap(char *path, i32 cell_height, i32 baseline, i32 key_colour, u16 *text, i32 flags, i32 plane, VARIPTR *buffer,
                          VARIPTR end) {
    f32 width;
    f32 y;
    f32 x;
    i32 max_count;
    i32 count;
    NUTEXBMP *bitmap;
    VUCHARIDX map[808];
    VUFNTCHAR glyphs[750];
    NuTex *texture;
    VUFNT *font;
    i32 index;
    i32 next;
    i32 c;
    i32 size;
    u16 glyph;
    i32 texture_id;
    u16 *str;

    font = NULL;
    NuStrLenW(text);
    memset(glyphs, 0, sizeof(glyphs));
    memset(map, 0xff, sizeof(map));
    bitmap = (NUTEXBMP *)NuTexCreateBmp(path);
    if (bitmap != NULL) {
        if (bitmap->type != 5) {
            if (bitmap->type != 3) {
                PCGraphicsError();
            }
        } else {
            for (c = 0; c < 256; c++) {
                if (c == key_colour) {
                    bitmap->palette[c * 4 + 3] = 0;
                } else {
                    ((u32 *)bitmap->palette)[c] |= 0x7f000000;
                }
            }
        }

        index = 1;
        NuQFntScanReset();
        max_count = 0;
        for (str = text; *str != 0; str++) {
            // Skip the slots that characters with their own fixed slot occupy.
            if (index == ' ') {
                index = '!';
            }
            if (index == '!') {
                index = '"';
            }
            if (index == '%') {
                index = '&';
            }
            if (index == '?') {
                index = '@';
            }
            if (index == '.') {
                index = '/';
            }
            if (index == ',') {
                index = '-';
            }
            if (index == '0') {
                index = ':';
            }
            if (index == 'A') {
                index = '[';
            }
            if (index == 'a') {
                index = '{';
            }
            if (index == '[') {
                index = '\\';
            }
            if (index == ']') {
                index = '^';
            }
            if (*str == ' ') {
                continue;
            }
            if ((*str >= 'a' && *str <= 'z') || (*str >= 'A' && *str <= 'Z') || (*str >= '0' && *str <= '9') || *str == '!' ||
                *str == '?' || *str == '.' || *str == ',' || *str == '%' || *str == '[' || *str == ']') {
                if (bitmap->type == 5) {
                    NuQFntNextGlyph8(bitmap, cell_height, key_colour, &x, &y, &width);
                } else {
                    NuQFntNextGlyph32(bitmap, cell_height, &x, &y, &width);
                }
                glyphs[*str].x = x;
                glyphs[*str].y = y;
                glyphs[*str].width = width;
                next = NuQFntMapAdd(map, *str, *str, *str);
                if (max_count <= next) {
                    max_count = next;
                }
            } else {
                if (bitmap->type == 5) {
                    NuQFntNextGlyph8(bitmap, cell_height, key_colour, &x, &y, &width);
                } else {
                    NuQFntNextGlyph32(bitmap, cell_height, &x, &y, &width);
                }
                glyphs[index].x = x;
                glyphs[index].y = y;
                glyphs[index].width = width;
                index = NuQFntMapAdd(map, index, *str, (u16)index);
                next = index + 1;
                if (max_count <= next) {
                    max_count = next;
                }
            }
        }

        glyphs[' '].x = 0.0f;
        glyphs[' '].y = 0.0f;
        glyphs[' '].width = (f32)(cell_height >> 2);
        count = max_count;
        map[' '].unicode = ' ';
        map[' '].index = ' ';

        // Lower case letters without a cell borrow the upper case glyph.
        for (c = 'a'; c <= 'z'; c++) {
            if (map[c].unicode == 0xffff) {
                glyph = NuQFntMapFind(map, count, NuToUpper((u8)c));
                if (glyph != 0xffff) {
                    NuQFntMapAdd(map, c, (u16)c, glyph);
                    if (max_count <= c) {
                        max_count = c;
                    }
                }
            }
        }
        // Accented lower case letters fall back to their upper case forms.
        for (c = 0xe0; c <= 0xff; c++) {
            if (NuQFntMapFind(map, index, (u16)c) == 0xffff) {
                glyph = NuQFntMapFind(map, count, NuToUpper((u8)c));
                if (glyph != 0xffff) {
                    index = NuQFntMapAdd(map, index, (u16)c, glyph);
                }
            }
        }
        // Curly quotes reuse the apostrophe.
        if (NuQFntMapFind(map, index, 0x91) == 0xffff) {
            glyph = NuQFntMapFind(map, count, '\'');
            if (glyph != 0xffff) {
                index = NuQFntMapAdd(map, index, 0x91, glyph);
            }
        }
        if (NuQFntMapFind(map, index, 0x92) == 0xffff) {
            glyph = NuQFntMapFind(map, count, '\'');
            if (glyph != 0xffff) {
                index = NuQFntMapAdd(map, index, 0x92, glyph);
            }
        }
        if (index <= 'z') {
            index = '{';
        }
        qsort(map, index, sizeof(VUCHARIDX), NuQFntMapCompare);

        texture = (NuTex *)buffer->void_ptr;
        buffer->addr += 0x80;
        memset(texture, 0, 0x80);
        texture->width = bitmap->width;
        texture->height = bitmap->height;
        PCDeviceCreateTexture(bitmap->width, bitmap->height, bitmap->mips, 0, 0x15, 1, (void **)&texture->d3dtex);
        texture_id = NuTexCreateNative((nunativetex_s *)texture);
        if (texture_id == 0) {
            PCGraphicsError();
        }
        {
            D3DLOCKED_RECT locked;
            IDirect3DTexture9 *resource = NuTextureGetDimensions(texture_id)->d3dtex;
            if (resource->LockRect(0, &locked, NULL, 0) >= 0) {
                u8 *source = bitmap->data;
                i32 row_size = bitmap->width * 4;
                u8 *destination = (u8 *)locked.pBits;
                for (i32 row = 0; row < bitmap->height; row++) {
                    memcpy(destination, source, row_size);
                    destination += locked.Pitch;
                    source += row_size;
                }
                resource = NuTextureGetDimensions(texture_id)->d3dtex;
                resource->UnlockRect(0);
            }
        }
        NuFree(bitmap->data, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nuqfnt_PC.cpp", 0x264);
        NuFree(bitmap, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nuqfnt_PC.cpp", 0x265);
        NuTexGetWidth(texture_id);
        NuTexGetHeight(texture_id);

        font = (VUFNT *)((buffer->addr + 15) & ~15U);
        buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(VUFNT);
        memset(font, 0, sizeof(VUFNT));
        font->glyph_count = count;
        font->height = (f32)cell_height;
        font->unicode_count = index;
        font->legacy_font = NULL;
        font->baseline = (f32)baseline;
        font->ic_gap = 0.0f;
        font->space_width = glyphs[' '].width;

        buffer->addr = (buffer->addr + 15) & ~15U;
        font->glyphs = (VUFNTCHAR *)buffer->void_ptr;
        buffer->addr += font->glyph_count * sizeof(VUFNTCHAR);
        memcpy(font->glyphs, glyphs, font->glyph_count * sizeof(VUFNTCHAR));
        for (size = font->glyph_count * sizeof(VUFNTCHAR); size & 15; size += 4) {
            *(u32 *)buffer->void_ptr = 0;
            buffer->addr += 4;
        }

        buffer->addr = (buffer->addr + 15) & ~15U;
        font->unicode_map = (VUCHARIDX *)buffer->void_ptr;
        buffer->addr += font->unicode_count * sizeof(VUCHARIDX);
        memcpy(font->unicode_map, map, font->unicode_count * sizeof(VUCHARIDX));
        buffer->addr = (buffer->addr + 15) & ~15U;
        font->size = buffer->addr - (u32)font;
        NuQFntAtlasReadPS(font, texture_id, flags, plane, buffer, end);
    }
    return font;
}

void FUN_006ec8b0(i32 mtl, f32 *centre);
extern i32 g_unk00972e24;
extern f32 g_unk029df418;

#define RNDR_MAX(a, b) ((a) > (b) ? (a) : (b))

i32 NuTexAnm_GetUnk00978324(void);

struct ShaderUniformRecord {
    const char *vertex_name;   // 0x00
    const char *fragment_name; // 0x04
    u32 pad08[2];
    u32 stage_mask;     // 0x10
    i32 register_index; // 0x14
    i32 binding_scope;  // 0x18
    f32 values[16];     // 0x1c
};

struct RndrTexState006ec890;
struct ShaderPair;
struct Unk006c0df0Obj;
struct Unklb1x006efb70Mtl;
extern ShaderUniformRecord ShaderUniformRecords[119];
extern RndrTexState006ec890 *g_rndr_tex_state_last;
extern void *g_unk00b1bd00;
extern i32 g_unk029dde44;
extern i32 g_unk029dde48;
extern i32 g_unk029dde4c;
extern i32 g_unk029dde50;
extern i32 g_unk029dde54;
extern i32 g_unk029dde58;
extern i32 g_unk029dde60;
extern i32 g_unk029dde64;
extern void *g_unk029dde74;
extern void *g_unk029dde78;
extern void *g_unk029dde7c;
extern i32 g_unk029dde80;
extern i32 g_unk029dde88;
extern nueffecttex_s *g_unk029ddcf8;
extern u8 g_unk00920825;
extern NUVEC4 g_unk009732e0;

char *Unk_0066a6b0(i32 index);

void NuShaderManagerBindShader(ShaderPair *shader);
void FUN_006c0da0(Unk006c0df0Obj *tex);
void FUN_006c63c0(Unklb1x006efb70Mtl *mtl);

struct Unk6c6510Obj;

void FUN_006c6510(Unk6c6510Obj *mtl);

struct PcEffectTextureInfo {
    u8 pad00[4];
    u16 width;  // 0x4
    u16 height; // 0x6
};

extern "C" void PCGraphicsEffectTextureDimensions(PcEffectTextureInfo *info, u16 shift, i32 *width, i32 *height) {
    *width = (info->width >> shift) & ~1;
    *height = (info->height >> shift) & ~1;
}

struct PC_SURFACE_OBJ;

struct PC_TEXLEVEL_DESC {
    u32 d0, d1, d2, d3, d4, d5;
    u32 width;
    u32 height;
};

struct PC_RESOURCE_OBJ;

struct PC_RESOURCE_VTBL {
    u8 pad0[0x44];
    i32(__stdcall *get_level_desc)(PC_RESOURCE_OBJ *self, u32 level, PC_TEXLEVEL_DESC *desc);
    i32(__stdcall *get_surface_level)(PC_RESOURCE_OBJ *self, u32 level, PC_SURFACE_OBJ **out);
};

struct PC_RESOURCE_OBJ {
    PC_RESOURCE_VTBL *methods;
};

struct PC_SURFACE_VTBL {
    void *query;
    void *addref;
    void(__stdcall *release)(void *self);
};

struct PC_SURFACE_OBJ {
    PC_SURFACE_VTBL *methods;
};

struct PC_EFFECT_TEXTURE {
    PC_RESOURCE_OBJ *resource;
    u16 width;
    u16 height;
    char pad[0x20];
    PC_SURFACE_OBJ *surface;
    char pad2c[4];
    i32 stamp;
};

struct PC_EFFECT_SURFACE {
    PC_EFFECT_TEXTURE *texture;
    u8 owns_texture;
    u8 pad5[3];
    PC_SURFACE_OBJ *surface;
    u16 level;
    u8 padE[2];
    i32 face;
    u16 width;
    u16 height;
    i16 registry_index;
    u8 pad1a[6];
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
    void Attach(struct GRAPHICS_RENDER_TEXTURE *texture, i32 level, bool flag);
    void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
    void CopyFrom(PC_EFFECT_SURFACE *source);
    static void ReleaseResources();
    static void RestoreResources();
};

struct NUATTACH_s : PC_EFFECT_SURFACE {
    void Unk006bf0f0(nueffecttex_s *tex, i32 a, i32 b); // attach
    void Unk006bf090();                                 // release
};

class NuMainFilterGen : public NuPostFilter {
  public:
    NuMainFilterGen();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual bool isEnabled();

    i32 program; // 0x08
    u8 pad0c[0x55 - 0xc];
    bool bloom_enabled; // 0x55
    u8 pad56[2];
    i32 active_filter_count; // 0x58
    u8 pad5c[0x70 - 0x5c];
    f32 program_scale; // 0x70
    u8 pad74[0x134 - 0x74];
};

class NuMainFilter : public NuMainFilterGen {
  public:
    NuMainFilter();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    void RenderBloom(); // the shader model 1 render path

    NUATTACH_s attachment; // 0x134
};

class NuProcessColourFilterGen : public NuPostFilter {
  public:
    NuProcessColourFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program; // 0x08
};

class NuProcessColourFilter : public NuProcessColourFilterGen {
  public:
    NuProcessColourFilter();
    virtual void initResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    f32 *data; // 0x0c
    u8 pad10[8];
    u32 reg; // 0x18
};

class NuEdgeAAFilterGen : public NuPostFilter {
  public:
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program; // 0x08
};

class NuEdgeAAFilter : public NuEdgeAAFilterGen {
  public:
    virtual void initResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    NUATTACH_s attachment; // 0x0c
};

struct EffectTexFlagsView {
    u32 pad[8];
    i32 flags; // 0x20
};

class NuDeferredFilterGen : public NuPostFilter {
  public:
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();

    i32 program; // 0x08
    u8 pad0c[0x14 - 0xc];
    nueffecttex_s *tex14; // 0x14
    nueffecttex_s *tex18; // 0x18
    u8 pad1c[4];
    nueffecttex_s *tex20[2];      // 0x20
    EffectTexFlagsView *tex28[2]; // 0x28
};

class NuDeferredFilter : public NuDeferredFilterGen {
  public:
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void template_blurLuminanceMap();
};

class NuSpeedBlurFilterGen : public NuPostFilter {
  public:
    NUVEC4 computeBlurVec();

    i32 program; // 0x08
};

struct Unk6f87d0Cam {
    char pad0[0x88];
    f32 scale; // 0x88
};

class NuSpeedBlurFilter : public NuSpeedBlurFilterGen {
  public:
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    char pad0c[0x18 - 0xc];
    Unk6f87d0Cam *cam; // 0x18
    u32 reg;           // 0x1c
};

struct Unklb1x_6e4_dd0TexView;
extern void PCGraphicsResizeEffectTexture(Unklb1x_6e4_dd0TexView *texture, i32 width, i32 height, i32 levels);
extern u32 g_unk00972dac;
extern u32 g_unk00972db0;
extern Unklb1x_6e4_dd0TexView *g_unk029f3ab8;
extern nueffecttex_s *g_unk029ddcfc;

void FUN_006beec0(u32 width, u32 height) {
    u32 w = width < 0x200 ? width : 0x200;
    g_unk00972dac = w;
    u32 h = height < 0x200 ? height : 0x200;
    g_unk00972db0 = h;
    if (g_unk009cbd1c & 2 || g_unk009cbd1c & 0x100) {
        w = 1;
        h = w;
        while (w <= (width < 0x200 ? width : 0x200)) {
            w += w;
        }
        w >>= 1;
        g_unk00972dac = w;
        while (h <= (height < 0x200 ? height : 0x200)) {
            h += h;
        }
        h >>= 1;
        g_unk00972db0 = h;
    }
    PCGraphicsResizeEffectTexture(g_unk029f3ab8, w, h, -1);
    PCGraphicsResizeEffectTexture((Unklb1x_6e4_dd0TexView *)g_unk029ddcf8, g_unk00972dac, g_unk00972db0, -1);
    PCGraphicsResizeEffectTexture((Unklb1x_6e4_dd0TexView *)g_unk029ddcfc, width, height, -1);
}

void FUN_006befb0() {
    ((CD3DCoreGrabView *)&PCDeviceBackend)->FUN_005235f0();
}

void FUN_006befc0() {
    ((CD3DCoreGrabView *)&PCDeviceBackend)->FUN_00523690();
}

void FUN_006befd0(char flag) {
    ((CD3DCoreGrabView *)&PCDeviceBackend)->FUN_005236e0(flag);
}

void FUN_006befe0(char flag) {
    ((CD3DCoreGrabView *)&PCDeviceBackend)->FUN_005237e0(flag);
}

void FUN_006beff0(i32 a, f32 x, f32 y, f32 z, f32 w, i32 b) {
    ((CD3DCoreGrabView *)&PCDeviceBackend)->FUN_00523860(a, x, y, z, w, b);
}

void PCGraphicsError(...);

void Unk_006bf030(void) {
    PCGraphicsError();
}

void Unk_006bf040(void) {
    PCGraphicsError();
}

struct Unk006bf050Obj {
    char pad0[0x54];
    u8 flags[1]; // 0x54
    u8 Unk_006bf050(i32 i);
};

u8 Unk006bf050Obj::Unk_006bf050(i32 i) {
    return flags[i];
}

extern char NuPostFilterGen_vtable[];

void __fastcall Unk_006bf060(void **self) {
    *self = NuPostFilterGen_vtable;
}

void NuMainFilter::destroyResources() {
    NuMainFilterGen::destroyResources();
}

void __stdcall Unk_006bf080(int a, int b) {
}

extern void PCGraphicsDestroyRenderTexture(PC_EFFECT_TEXTURE *tex);
extern void FUN_006d7380();

void FUN_006bef90() {
    FUN_006d7380();
    PCGraphicsDestroyRenderTexture((PC_EFFECT_TEXTURE *)g_unk029ddcf8);
    PCGraphicsDestroyRenderTexture((PC_EFFECT_TEXTURE *)g_unk029ddcfc);
}

void PC_EFFECT_SURFACE::Reset() {
    if (texture != 0 && texture->surface != 0) {
        surface = 0;
    }
    if (surface != 0) {
        surface->methods->release(surface);
        surface = 0;
    }
    if (texture != 0 && owns_texture) {
        PCGraphicsDestroyRenderTexture(texture);
    }
    texture = 0;
    owns_texture = 0;
    level = 0;
    face = 0;
    height = width = 0;
}

extern "C" void PCDeviceStretchRect(PC_SURFACE_OBJ *src, const void *src_rect, PC_SURFACE_OBJ *dst, const void *dst_rect, i32 filter);

struct PC_D3D9_DEVICE;

struct PC_EFFECT_SURFACE_6bf0f0 {                                                                      // size 0x1c
    struct GRAPHICS_RENDER_TEXTURE *texture;                                                           // 0x00
    u8 owns_texture; /* 0x05..0x07 alignment padding; no char arrays, so locals carry no /GS cookie */ // 0x04
    struct PC_TEXTURE_RESOURCE *surface;                                                               // 0x08
    u16 level;                                                                                         // 0x0c
    u16 unknown_0e;                                                                                    // 0x0e
    u32 face;                                                                                          // 0x10
    u16 width;                                                                                         // 0x14
    u16 height;                                                                                        // 0x16
    i16 registry_index; /* 0x1a..0x1b alignment padding */                                             // 0x18
#ifdef __cplusplus
    PC_EFFECT_SURFACE_6bf0f0();
    ~PC_EFFECT_SURFACE_6bf0f0();
    void Reset();
    void Attach(struct GRAPHICS_RENDER_TEXTURE *, i32, bool);
    static void ReleaseResources();
    static void RestoreResources();
    struct GRAPHICS_RENDER_TEXTURE *GetTexture();
    u16 GetLevel();
    u32 GetFace();
    u16 GetWidth();
    u16 GetHeight();
    void CopyFrom(PC_EFFECT_SURFACE_6bf0f0 *source);
#endif
};

// from saga-pc nu2api/nu3d_pc_includes.cpp
void PC_EFFECT_SURFACE_6bf0f0::Attach(GRAPHICS_RENDER_TEXTURE *new_texture, i32 new_level, bool own) {
    if (texture == new_texture && level == new_level) {
        return;
    }
    Reset();
    texture = new_texture;
    owns_texture = own;
    surface = 0;
    level = (u16)new_level;
    face = 0;
    height = width = 0;
    if (new_texture == 0) {
        return;
    }
    if (new_texture->surface != 0) {
        surface = new_texture->surface;
        width = new_texture->width;
        height = new_texture->height;
    } else {
        PC_TEXTURE_LEVEL_DESC description;
        new_texture->resource->GetSurfaceLevel(level, &surface);
        texture->resource->GetLevelDesc(level, &description);
        width = (u16)description.width;
        height = (u16)description.height;
    }
}

void PC_EFFECT_SURFACE::CopyFrom(PC_EFFECT_SURFACE *source) {
    bool resize = width != source->width || height != source->height;
    PCDeviceStretchRect(source->surface, 0, surface, 0, resize ? 2 : 0);
}

void PC_EFFECT_SURFACE::ReleaseResources() {
    for (u32 index = 0; index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]); ++index) {
        PC_EFFECT_SURFACE *item = PcSurfaceRegistry[index];
        if (item != 0 && item->surface != 0) {
            if (item->texture->surface == 0) {
                item->surface->methods->release(item->surface);
            }
            PcSurfaceRegistry[index]->surface = 0;
        }
    }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void PC_EFFECT_SURFACE::RestoreResources() {
    for (u32 index = 0; index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]); ++index) {
        if (PcSurfaceRegistry[index] != 0) {
            if (PcSurfaceRegistry[index]->texture != 0) {
                if (PcSurfaceRegistry[index]->texture->surface != 0) {
                    PcSurfaceRegistry[index]->surface = PcSurfaceRegistry[index]->texture->surface;
                    PcSurfaceRegistry[index]->width = PcSurfaceRegistry[index]->texture->width;
                    PcSurfaceRegistry[index]->height = PcSurfaceRegistry[index]->texture->height;
                } else {
                    PC_TEXLEVEL_DESC description;
                    PcSurfaceRegistry[index]->texture->resource->methods->get_surface_level(
                        PcSurfaceRegistry[index]->texture->resource, PcSurfaceRegistry[index]->level, &PcSurfaceRegistry[index]->surface);
                    PcSurfaceRegistry[index]->texture->resource->methods->get_level_desc(PcSurfaceRegistry[index]->texture->resource,
                                                                                         PcSurfaceRegistry[index]->level, &description);
                    PcSurfaceRegistry[index]->width = (u16)description.width;
                    PcSurfaceRegistry[index]->height = (u16)description.height;
                }
            } else {
                PcSurfaceRegistry[index]->surface = 0;
            }
        }
    }
}

extern i32 g_unk029ddd04;
extern i32 g_unk029ddd08;
extern i32 g_unk029f3ae4;

void Unk_006bf2e0(bool flag) {
    if (flag) {
        g_unk029f3ae4 = g_unk029ddd08;
    } else {
        g_unk029f3ae4 = g_unk029ddd04;
    }
}

void NuDeferredFilter::destroyTextureResources() {
    NuDeferredFilterGen::destroyTextureResources();
}

struct Unklb1x_6e4_dd0TexView {
    PC_SURFACE_OBJ *a;
    u16 w;
    u16 h;
    u16 f8;
    u16 fmt;
    u16 fc;
    char pade[0x10 - 0xe];
    i32 f10;
    i32 f14;
    i32 f18;
    i32 f1c;
    void *f20;
    i32 f24;
    PC_SURFACE_OBJ *b;
    i32 f2c;
    i32 f30;
    i32 f34;
};

void PCGraphicsInitRenderTexture(Unklb1x_6e4_dd0TexView *t, i32 w, i32 h, i32 levels, i32 a, i32 b, i32 format);
extern u8 g_unk009cc420;
extern const i32 g_unk00869688;
extern const f32 g_unk0081e134;

static __forceinline void Unk6bf310ReleaseTex(Unklb1x_6e4_dd0TexView *t) {
    f32 m = t->fmt != 1 ? g_unk0081e134 : 1.0f;
    i32 sz = -(t->w * t->h) * 4;
    PCGraphicsRenderTextureBytes += (u32)(sz * m);
    if (t->f2c == -1 && t->a != 0) {
        t->a->methods->release(t->a);
        t->a = 0;
    }
    if (t->b != 0) {
        t->b->methods->release(t->b);
        t->b = 0;
    }
    PCGraphicsInitRenderTexture(t, t->w, t->h, t->fc, t->f18, t->f1c, t->f14);
}

struct Unk6bf310Obj {
    char pad0[0xc];
    Unklb1x_6e4_dd0TexView *t0c;
    Unklb1x_6e4_dd0TexView *t10;
    char pad14[0xc];
    Unklb1x_6e4_dd0TexView *slot[8];
    void FUN_006bf310(i32, i32);
};

void Unk6bf310Obj::FUN_006bf310(i32, i32) {
    i32 i;
    if (g_unk009cc420 != 0) {
        for (i = 0; i < g_unk00869688; i++) {
            if (slot[2 + i] != 0) {
                Unk6bf310ReleaseTex(slot[2 + i]);
            }
        }
        if (slot[0] != 0) {
            Unk6bf310ReleaseTex(slot[0]);
        }
    } else {
        for (i = 0; i < g_unk00869688; i++) {
            if (slot[i] != 0) {
                Unk6bf310ReleaseTex(slot[i]);
            }
        }
        if (slot[2] != 0) {
            Unk6bf310ReleaseTex(slot[2]);
        }
    }
    if (t0c != 0 && (void *)t0c != (void *)g_unk029ddcf8) {
        Unk6bf310ReleaseTex(t0c);
    }
    if (t10 != 0 && (void *)t10 != (void *)g_unk029ddcf8) {
        Unk6bf310ReleaseTex(t10);
    }
}

void NuSpeedBlurFilter::initTextureResources(i32 width, i32 height) {
}

void NuSpeedBlurFilter::destroyTextureResources() {
}

void __stdcall Unk_006bf7a0(int, int) {
}

void NuProcessColourFilter::initTextureResources(i32 width, i32 height) {
}

void NuProcessColourFilter::destroyTextureResources() {
}

void __stdcall Unk_006bf7e0(int, int) {
}

#pragma pack(push, 1)

struct Unklb1x006e8d00Tga {
    u8 id_length;     // 0x0
    u8 colormap_type; // 0x1
    u8 image_type;    // 0x2: 2 = uncompressed true colour
    u16 cmap_first;   // 0x3
    u16 cmap_length;  // 0x5
    u8 cmap_bits;     // 0x7
    u16 x_origin;     // 0x8
    u16 y_origin;     // 0xa
    u16 width;        // 0xc
    u16 height;       // 0xe
    u8 bits;          // 0x10
    u8 descriptor;    // 0x11
    u8 pixels[0x4000];
};

#pragma pack(pop)

// A 64x64 BGRA image of random unit vectors (x, y in b, g, noise in r).
struct Unklb1x006e8d00Obj {
    char pad0[0x14];
    i32 divisor; // 0x14
    void Unklb1x006e8d00(i32 a, i32 b);
};

void NuEdgeAAFilter::initTextureResources(i32 width, i32 height) {
    NuEdgeAAFilterGen::initTextureResources(width, height);
    attachment.Unk006bf0f0(g_unk029ddcf8, 0, 0);
}

void NuEdgeAAFilter::destroyTextureResources() {
    NuEdgeAAFilterGen::destroyTextureResources();
    attachment.Unk006bf090();
}

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void __stdcall Unk_006bf840(i32 a, i32 b) {
}

i32 g_unk_00973654 = -1;
i32 g_unk009786f8 = 1;

// __FILE__ in the original.
#undef ORIGINAL_FILE
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp"

typedef struct numoviegrabinfo_s {
    i32 width;    // 0x00
    i32 height;   // 0x04
    i32 bpp;      // 0x08
    void *buffer; // 0x0c
} NUMOVIEGRABINFO;

typedef struct nudisplaymode_s {
    i32 width;
    i32 height;
    i32 f8;
    i32 fc;
} NUDISPLAYMODE;

extern NUDISPLAYMODE *g_unk009cc2ec;

// display mode table
extern i32 g_unk009cc2f0;

// current display mode index

void PCGraphicsDestroyRenderTexture(void *shader);

extern void *g_nuInstSurfGeomUnk029f25b8;
extern void *g_nuInstSurfGeomUnk029f25bc;

i32 NuInstSurfGeom::DestroyPS() {
    PCGraphicsDestroyRenderTexture(g_nuInstSurfGeomUnk029f25b8);
    PCGraphicsDestroyRenderTexture(g_nuInstSurfGeomUnk029f25bc);
    return 1;
}

extern char g_nuScreenDumpPending;
extern char *g_nuScreenDumpName;
extern i32 g_nuScreenDumpIndex;
extern i32 g_nuScreenDumpUnk029d2128;
extern i32 g_nuScreenDumpUnk029d212c;

void NudxFw_GrabThumbnailScreenshotAsBMP(i32 a, i32 b);
extern "C" i32 PcApiGetCallBufferCount();
extern "C" i32 PcApiGetCallBuffer();
extern "C" void NuFileWrite(i32 file, i32 a, i32 b);

void NudxFw_ReleaseThumbnailScreenshotData();

struct MovieGrabChunk {
    i32 f0;
    i32 f4;
    i32 f8;
    i32 fc;
};

// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
    i32 count;
    i32 handles[4];
    MovieGrabChunk chunks[4];
};

extern MovieGrabThreads g_movieGrabThreads;
extern i32(__stdcall *g_unk02a17924)(i32, i32, void *, void *, i32, i32);

i32 FUN_006bf870(i32 n, i32 *handles);
extern "C" __declspec(dllimport) ULONG __stdcall WaitForMultipleObjectsEx(ULONG, void *const *, int, ULONG, int);

// Waits for the worker threads and closes their handles; 0 on failure.
i32 FUN_006bf870(i32 n, i32 *handles) {
    if (n > 1) {
        if (WaitForMultipleObjectsEx(n, (void *const *)handles, 1, 0xffffffff, 1)) {
            PCGraphicsError();
            return 0;
        }
        for (i32 i = 0; i < n; i++) {
            i32 code;
            if (GetExitCodeThread((void *)handles[i], (ULONG *)&code) == 0x103 || !CloseHandle((void *)handles[i])) {
                PCGraphicsError();
                return 0;
            }
        }
    }
    return 1;
}

i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *fn)(void *)) {
    i32 n = g_movieGrabThreads.count;
    i32 chunk = (end - start) / n;
    if (chunk < minsz) {
        chunk = minsz;
    }
    if (chunk > end - start) {
        chunk = end - start;
    }
    i32 count = 0;
    i32 pos = 0;
    for (i32 i = 0; i < g_movieGrabThreads.count; i++) {
        g_movieGrabThreads.chunks[i].fc = -1;
        g_movieGrabThreads.chunks[i].f4 = pos;
        pos = pos += chunk;

        if (pos > end) {
            g_movieGrabThreads.chunks[i].f0 = -1;
            g_movieGrabThreads.chunks[i].f4 = 0;
            g_movieGrabThreads.chunks[i].f8 = 0;
            break;
        }
        g_movieGrabThreads.chunks[i].f0 = i;
        g_movieGrabThreads.chunks[i].f8 = pos;
        count++;
    }
    g_movieGrabThreads.chunks[count - 1].f8 = end;
    for (i32 i = 1; i < count; i++) {
        g_movieGrabThreads.handles[i] = g_unk02a17924(0, 0, (void *)fn, &g_movieGrabThreads.chunks[i], 0, 0);
    }
    fn(&g_movieGrabThreads.chunks[0]);
    return FUN_006bf870(count - 1, &g_movieGrabThreads.handles[1]) != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 PcGeometryBackendAvailable(void) {
    return PCDeviceHardwareVertexProcessingPC >= 4;
}

struct MovieVtx {
    f32 x, y, z, rhw;
    u32 color;
    f32 u, v;
};

struct MovieVB;

struct MovieVBVtbl {
    void *pad0[2];
    u32(__stdcall *Release)(MovieVB *);
    void *pad1[8];
    i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
    i32(__stdcall *Unlock)(MovieVB *);
};

struct MovieVB {
    MovieVBVtbl *vtbl;
};

extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, HANDLE *shared_handle);

struct GeomStripEntry { // size 0x78
    u8 pad0[0x18];
    i32 segments; // 0x18
    u8 pad1c[0x78 - 0x1c];
};

struct GeomStripDesc {
    i32 f0;
    i32 count; // 0x04
    i32 f8;
    GeomStripEntry *entries; // 0x0c
};

struct GeomStrip {
    GeomStripDesc *desc; // 0x00
    u8 pad4[0x18 - 4];
    void *instances; // 0x18
    void *vertices;  // 0x1c
    void *indices;   // 0x20
};

struct GeomStripVtx { // size 0x10
    f32 u, v;
    f32 pad8[2];
};

// Creates the instance, strip vertex and strip index buffers.
i32 FUN_006bf9e0(GeomStrip *g, i32 count) {
    g->instances = 0;
    PCDeviceCreateVertexBuffer(count * 0x50, 0x208, 0, 0, &g->instances);
    i32 segments = g->desc ? g->desc->entries[g->desc->count - 1].segments : 5;
    i32 nverts = segments * 2 + 2;
    PCDeviceCreateVertexBuffer(nverts * 0x10, 0, 0, 0, &g->vertices);
    GeomStripVtx *verts = 0;
    FUN_005295a0(0, 0, (i32)&verts, 0, (Unk_VtObj2 *)g->vertices);
    for (i32 i = 0; i < nverts; i++) {
        verts[i].u = (f32)(i - 1) / (f32)(nverts - 3);
        if (verts[i].u < 0.0f) {
            verts[i].u = 0.0f;
        }
        if (verts[i].u > 1.0f) {
            verts[i].u = 1.0f;
        }
        verts[i].v = (i & 1) == 0 ? 0.5f : -0.5f;
    }
    PCDeviceUnlockVertexBuffer((Unk_VtObj *)g->vertices);
    PCDeviceCreateIndexBuffer(nverts * 2, 0, 0x65, 0, &g->indices, 0);
    u16 *idx;
    MovieVB *ib = (MovieVB *)g->indices;
    ib->vtbl->Lock(ib, 0, 0, (void **)&idx, 0);
    for (i32 j = 0; j < nverts; j++) {
        idx[j] = (u16)j;
    }
    ((MovieVB *)g->indices)->vtbl->Unlock((MovieVB *)g->indices);
    return 1;
}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct PC_GEOMETRY_VECTOR { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) PC_GEOMETRY_VECTOR PC_GEOMETRY_ALIGNED_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
    NUVEC position;                 // 0x0
    f32 w;                          // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
    u32 output_index;          // 0x0
    f32 distance_squared;      // 0x4
    u32 unknown_08;            // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
    PC_GEOMETRY_CORNER corners[4];  // 0x00
    NUVEC basis_axis;               // 0x40
    f32 distance_squared;           // 0x4c
} PC_GEOMETRY_OUTPUT;

static f32 Nu3dPcIncludesVuVecLengthSq(const PC_GEOMETRY_VECTOR &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static void FUN_0064f5c0(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

i32 FUN_006bfb80(char *p, i32 arg) {
    FUN_005295a0(0, 0, arg, 0x2000, *(Unk_VtObj2 **)(p + 0x18));
    return 1;
}

i32 FUN_006bfbb0(char *p) {
    PCDeviceUnlockVertexBuffer(*(Unk_VtObj **)(p + 0x18));
    return 1;
}

struct RelObj {
    virtual void __stdcall v0();
    virtual void __stdcall v1();
    virtual void __stdcall Release();
};

struct RelHolder {
    char pad0[0x18];
    RelObj *a;
    RelObj *b;
    RelObj *c;
};

i32 FUN_006bfbd0(RelHolder *h) {
    if (h->c) {
        h->c->Release();
    }
    if (h->b) {
        h->b->Release();
    }
    if (h->a) {
        h->a->Release();
    }
    return 1;
}

struct Unk006e94b0Arg {
    char pad0[4];
    u32 start;
    u32 end;
    u32 done;
};

extern char *g_unk029f3b28;

struct Unk006bfc10Geom {
    char pad0[0x10];
    u32 *tris;
};

extern Unk006bfc10Geom *g_unk029f2584;

// Accumulates per-vertex normal and tangent over a range of triangles
// (vertices are 0x40 bytes: normal at +0x10, tangent at +0x20, v at +0x34).
i32 __stdcall FUN_006bfc10(Unk006e94b0Arg *a) {
    f32 e1[3];
    f32 e2[3];
    f32 n1[3];
    f32 n2[3];
    f32 c[3];
    f32 t[3];
    for (u32 i = a->start; i < a->end; i++) {
        struct Tri {
            u32 a, b, c;
        };

        Tri tri = ((Tri *)g_unk029f2584->tris)[i];
        char *v0 = g_unk029f3b28 + tri.a * 0x40;
        char *v1 = g_unk029f3b28 + tri.b * 0x40;
        char *v2 = g_unk029f3b28 + tri.c * 0x40;
        NuVecSub((nuvec_s *)e1, (nuvec_s *)v1, (nuvec_s *)v0);
        f32 dv1 = *(f32 *)(v1 + 0x34) - *(f32 *)(v0 + 0x34);
        NuVecSub((nuvec_s *)e2, (nuvec_s *)v2, (nuvec_s *)v1);
        f32 dv2 = *(f32 *)(v2 + 0x34) - *(f32 *)(v1 + 0x34);
        NuVecNorm((nuvec_s *)n1, (nuvec_s *)e1);
        NuVecNorm((nuvec_s *)n2, (nuvec_s *)e2);
        NuVecCross((nuvec_s *)c, (nuvec_s *)n2, (nuvec_s *)n1);
        NuVecNorm((nuvec_s *)c, (nuvec_s *)c);
        t[0] = e1[0] * dv2 - e2[0] * dv1;
        t[1] = e1[1] * dv2 - e2[1] * dv1;
        t[2] = e1[2] * dv2 - e2[2] * dv1;
        NuVecNorm((nuvec_s *)t, (nuvec_s *)t);
        NuVecAdd((nuvec_s *)(v0 + 0x10), (nuvec_s *)(v0 + 0x10), (nuvec_s *)c);
        NuVecAdd((nuvec_s *)(v1 + 0x10), (nuvec_s *)(v1 + 0x10), (nuvec_s *)c);
        NuVecAdd((nuvec_s *)(v2 + 0x10), (nuvec_s *)(v2 + 0x10), (nuvec_s *)c);
        NuVecAdd((nuvec_s *)(v0 + 0x20), (nuvec_s *)(v0 + 0x20), (nuvec_s *)t);
        NuVecAdd((nuvec_s *)(v1 + 0x20), (nuvec_s *)(v1 + 0x20), (nuvec_s *)t);
        NuVecAdd((nuvec_s *)(v2 + 0x20), (nuvec_s *)(v2 + 0x20), (nuvec_s *)t);
    }
    a->done = 1;
    return 1;
}

i32 __stdcall FUN_006bfde0(Unk006e94b0Arg *a) {
    f32 t1[3];
    for (u32 i = a->start; i < a->end; i++) {
        char *p = g_unk029f3b28 + i * 0x40;
        NuVecNorm((nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x10));
        NuVecNorm((nuvec_s *)(p + 0x20), (nuvec_s *)(p + 0x20));
        NuVecCross((nuvec_s *)t1, (nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x20));
        NuVecCross((nuvec_s *)(p + 0x20), (nuvec_s *)t1, (nuvec_s *)(p + 0x10));
    }
    a->done = 1;
    return 1;
}

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {         // size 0x70
    PC_GEOMETRY_CORNER corners[4]; // 0x00
    NUVEC basis_weights;           // 0x40
    u32 pad4c;
    f32 output_w[4];     // 0x50
    i32 skin_indices[3]; // 0x60
    u8 skin_weights[4];  // 0x6c
};

struct PC_GEOMETRY_GROUP { // size 0xc
    u32 element_count;     // 0x0
    u32 first_element;     // 0x4
    u32 transform_index;   // 0x8
};

struct PC_DYNAMIC_GEOMETRY {
    u32 pad0[2];
    u32 matrix_count; // 0x08
    u32 padc[2];
    NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
    char pad0[8];
    i32 f8;
    PC_GEOMETRY_INPUT *elements; // 0x0c
    PC_GEOMETRY_GROUP *groups;   // 0x10
};

struct Unk006c05c0Item {
    i32 v;
    i32 pad[3];
};

extern PC_DYNAMIC_GEOMETRY *g_unk029f2594;
extern Unk006e9c90Arg *g_unk029f2598;
extern i32 g_unk029f259c;
extern Unk006c05c0Item g_unk029f2550[];
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3b34;

void NuMovieGrabRunThreads(i32 a, i32 b, i32 c, i32(__stdcall *fn)(void *));

static void FUN_0064f5a0(NUVEC &result, const NUVEC &a, const NUVEC &b) {
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
}

static void PcVecScale(NUVEC &result, const NUVEC &v, f64 scale) {
    f32 s = (f32)scale;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
}

// Thread job: places the surface quads of groups start..end on their triangle
// (weighted sum of its three vertex matrices), skinning the corners first.
i32 __stdcall FUN_006bfe80(void *arg) {
    Unk006e94b0Arg *a = (Unk006e94b0Arg *)arg;
    u32 done = 0;
    for (u32 i = a->start; i < a->end; ++i) {
        PC_GEOMETRY_GROUP *group = &g_unk029f2598->groups[i];
        NUMTX *matrices = (NUMTX *)g_unk029f3b28;
        u32 *tri = &g_unk029f2584->tris[group->transform_index * 3];
        NUMTX *m[3] = {&matrices[tri[0]], &matrices[tri[1]], &matrices[tri[2]]};
        for (u32 element = 0; element < group->element_count; ++element) {
            PC_GEOMETRY_INPUT *input = &g_unk029f2598->elements[group->first_element + element];
            PC_GEOMETRY_OUTPUT *output = &g_nuInstSurfGeomUnk029f3b34[g_unk029f259c + group->first_element + element];
            PC_GEOMETRY_ALIGNED_VECTOR p00;
            PC_GEOMETRY_ALIGNED_VECTOR p01;
            PC_GEOMETRY_ALIGNED_VECTOR p02;
            PC_GEOMETRY_ALIGNED_VECTOR partial0;
            PC_GEOMETRY_ALIGNED_VECTOR row0;
            f32 weight_y = input->basis_weights.y;
            // Exact, but this spelling is a guess: both stores are overwritten before
            // they are read and leave no code. They give p00.y a lower symbol number
            // than p01.y and shift the later ones, which orders the operands below.
            p00.y = 0.0f;
            partial0 = p00;
            PcVecScale(p02.xyz, *(NUVEC *)&m[2]->m00, input->basis_weights.z);
            PcVecScale(p01.xyz, *(NUVEC *)&m[1]->m00, weight_y);
            PcVecScale(p00.xyz, *(NUVEC *)&m[0]->m00, input->basis_weights.x);
            FUN_0064f5a0(partial0.xyz, p00.xyz, p01.xyz);
            FUN_0064f5a0(row0.xyz, partial0.xyz, p02.xyz);
            PC_GEOMETRY_ALIGNED_VECTOR p10;
            PC_GEOMETRY_ALIGNED_VECTOR p11;
            PC_GEOMETRY_ALIGNED_VECTOR p12;
            PC_GEOMETRY_ALIGNED_VECTOR partial1;
            PC_GEOMETRY_ALIGNED_VECTOR row1;
            PcVecScale(p12.xyz, *(NUVEC *)&m[2]->m10, input->basis_weights.z);
            PcVecScale(p11.xyz, *(NUVEC *)&m[1]->m10, input->basis_weights.y);
            PcVecScale(p10.xyz, *(NUVEC *)&m[0]->m10, input->basis_weights.x);
            FUN_0064f5a0(partial1.xyz, p10.xyz, p11.xyz);
            FUN_0064f5a0(row1.xyz, partial1.xyz, p12.xyz);
            PC_GEOMETRY_ALIGNED_VECTOR p20;
            PC_GEOMETRY_ALIGNED_VECTOR p21;
            PC_GEOMETRY_ALIGNED_VECTOR p22;
            PC_GEOMETRY_ALIGNED_VECTOR partial2;
            PC_GEOMETRY_ALIGNED_VECTOR row2;
            PcVecScale(p22.xyz, *(NUVEC *)&m[2]->m20, input->basis_weights.z);
            f32 weight = input->basis_weights.y;
            p21.x = m[1]->m20 * weight;
            p21.y = m[1]->m21 * weight;
            p21.z = m[1]->m22 * weight;
            PcVecScale(p20.xyz, *(NUVEC *)&m[0]->m20, input->basis_weights.x);
            FUN_0064f5a0(partial2.xyz, p20.xyz, p21.xyz);
            FUN_0064f5a0(row2.xyz, partial2.xyz, p22.xyz);
            row2.x = -row2.x;
            row2.y = -row2.y;
            row2.z = -row2.z;
            PC_GEOMETRY_ALIGNED_VECTOR cross;
            NuVecCross(&cross.xyz, &row1.xyz, &row2.xyz);
            PC_GEOMETRY_CORNER *corners = output->corners;
            if (input->skin_indices[0] >= 0 && g_unk029f2594->matrix_count > 1) {
                corners[0] = input->corners[0];
                for (i32 corner = 1; corner < 4; ++corner) {
                    NUVEC delta;
                    NuVecSub(&delta, &input->corners[corner].position, &input->corners[corner - 1].position);
                    corners[corner] = corners[corner - 1];
                    for (i32 j = 0; j < 3; ++j) {
                        i32 index = input->skin_indices[j];
                        if (index >= 0 && index < (i32)g_unk029f2594->matrix_count) {
                            NUVEC transformed;
                            f32 weight = (f64)input->skin_weights[j] * (1.0f / 255.0f);
                            NuVecMtxTransform(&transformed, &delta, &g_unk029f2594->matrices[index * 3 + corner - 1]);
                            NuVecScale(&transformed, &transformed, weight);
                            NuVecAdd(&corners[corner].position, &corners[corner].position, &transformed);
                        }
                    }
                }
            } else {
                for (i32 corner = 0; corner < 4; ++corner) {
                    corners[corner] = input->corners[corner];
                }
            }
            NUMTX matrix;
            matrix.m00 = row2.x;
            matrix.m01 = row2.y;
            matrix.m02 = row2.z;
            matrix.m03 = 0;
            matrix.m10 = cross.x;
            matrix.m11 = cross.y;
            matrix.m12 = cross.z;
            matrix.m13 = 0;
            matrix.m20 = row1.x;
            matrix.m21 = row1.y;
            matrix.m22 = row1.z;
            matrix.m23 = 0;
            matrix.m30 = row0.x;
            matrix.m31 = row0.y;
            matrix.m32 = row0.z;
            matrix.m33 = 1;
            for (i32 corner = 0; corner < 4; ++corner) {
                NuVecMtxTransform(&corners[corner].position, &corners[corner].position, &matrix);
            }
            output->basis_axis.x = row1.x;
            output->basis_axis.y = row1.y;
            output->basis_axis.z = row1.z;
            output->distance_squared = 0;
            for (i32 corner = 0; corner < 4; ++corner) {
                corners[corner].w = input->output_w[corner];
            }
            ++done;
        }
    }
    a->done = done;
    return 1;
}

u8 FUN_006c05c0(i32 a, Unk006e9c90Arg *b, i32 *c) {
    g_unk029f2594 = (PC_DYNAMIC_GEOMETRY *)a;
    g_unk029f2598 = b;
    g_unk029f259c = *c;
    NuMovieGrabRunThreads(0, b->f8, 0x64, FUN_006bfe80);
    for (i32 i = 0; i < g_unk029f2530; i++) {
        if (g_unk029f2550[i].v > 0) {
            *c += g_unk029f2550[i].v;
        }
    }
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output, PC_GEOMETRY_SORT_ITEM *items, i32 count) {
    PC_GEOMETRY_ALIGNED_VECTOR origin;
    origin.x = PcGeometryDistanceOrigin.x;
    origin.y = PcGeometryDistanceOrigin.y;
    origin.z = PcGeometryDistanceOrigin.z;
    for (i32 i = 0; i < count; ++i) {
        PC_GEOMETRY_ALIGNED_VECTOR delta;
        NUVEC *position = &output[i].corners[2].position;
        NUVEC difference;
        FUN_0064f5c0(difference, origin.xyz, *position);
        delta.xyz = difference;
        output[i].distance_squared = Nu3dPcIncludesVuVecLengthSq(delta);
    }
    for (i32 i = 0; i < count; ++i) {
        items[i].distance_squared = output[items[i].output_index].distance_squared;
    }
    return 1;
}

struct MovieGrabSrc {
    char pad0[0xc];
    i32 *indices;
};

struct MovieSortElem {
    int a;
    float key;
    int c;
};

int MovieQuickSort(MovieSortElem *items, int output, int left, int right) {
    MovieSortElem pivot;
    MovieSortElem swap;
    int first = left;
    int last = right;
    int middle = first + (last - first) / 2;
    swap = items[left];
    items[left] = items[middle];
    items[middle] = swap;
    pivot = items[left];
    while (left < right) {
        while (items[right].key < pivot.key && left < right) {
            right--;
        }
        if (left != right) {
            swap = items[left];
            items[left] = items[right];
            items[right] = swap;
            left++;
        }
        while (items[left].key > pivot.key && left < right) {
            left++;
        }
        if (left != right) {
            swap = items[right];
            items[right] = items[left];
            items[left] = swap;
            right--;
        }
        items[left] = pivot;
    }
    middle = left;
    left = first;
    right = last;
    if (left < middle) {
        MovieQuickSort(items, output, left, middle - 1);
    }
    if (right > middle) {
        MovieQuickSort(items, output, middle + 1, right);
    }
    return 1;
}

i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        dest[i] = g_nuInstSurfGeomUnk029f3b34[src->indices[i * 3]];
    }
    return 1;
}

void NuScreenDumpRequest_006c0aa0(char *name, i32 index, i32 a, i32 b) {
    g_nuScreenDumpName = name;
    g_nuScreenDumpPending = 1;
    g_nuScreenDumpIndex = index;
    g_nuScreenDumpUnk029d2128 = a;
    g_nuScreenDumpUnk029d212c = b;
}

extern "C" void NuScreenDump(void) {
    char name[0x100];
    if (g_nuScreenDumpPending) {
        sprintf(name, "%s_%d.bmp", g_nuScreenDumpName, g_nuScreenDumpIndex);
        NudxFw_GrabThumbnailScreenshotAsBMP(g_nuScreenDumpUnk029d2128, g_nuScreenDumpUnk029d212c);
        i32 file = NuFileOpen(name, 1);
        if (file != NULL) {
            NuFileWrite(file, PcApiGetCallBuffer(), PcApiGetCallBufferCount());
            NuFileClose(file);
        }
        NudxFw_ReleaseThumbnailScreenshotData();
        g_nuScreenDumpPending = 0;
    }
}

i32 NuMovieGrabAttachFrameBuffer(NUMOVIEGRABINFO *info) {
    NUDISPLAYMODE mode = g_unk009cc2ec[g_unk009cc2f0];
    info->width = mode.width;
    info->height = mode.height;
    info->buffer = NuAlloc(info->bpp * mode.height * mode.width + 0x3c, ORIGINAL_FILE, 0x2e);
    return info->buffer != 0;
}

void NuMovieGrabDetachFrameBuffer(NUMOVIEGRABINFO *info) {
    if (info->buffer != 0) {
        NuFree(info->buffer, ORIGINAL_FILE, 0x3f);
        info->buffer = 0;
    }
}

// Grabs the back buffer as a .bmp image and copies its pixels out.
i32 NuMovieGrabGetFrame(NUMOVIEGRABINFO *info) {
    if (info->buffer == 0) {
        return 0;
    }
    i32 width = info->width;
    i32 height = info->height;
    u8 *bitmap = 0;
    i32 size = ((CD3DCoreGrab *)&PCDeviceBackend)->SaveBackBufferAsBMPInMemory(width, height, &bitmap);
    if (size == *(i32 *)(bitmap + 2)) {
        u8 *pixels = bitmap + 0x36;
        if (info->bpp == 4) {
            memcpy(info->buffer, pixels, width * height * 4);
        } else if (info->bpp == 3) {
            for (i32 y = 0; y < info->height; y++) {
                for (i32 x = 0; x < info->width; x++) {
                    ((u8 *)info->buffer)[(info->width * y + x) * 3] = pixels[(info->width * y + x) * 4];
                    ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] = pixels[(info->width * y + x) * 4 + 1];
                    ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] = pixels[(info->width * y + x) * 4 + 2];
                }
            }
        }
        NuFree(bitmap, ORIGINAL_FILE, 0x87);
        return 1;
    }
    NuFree(bitmap, ORIGINAL_FILE, 0x8c);
    return 0;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
// (there the colour follows in the same struct; here it is its own variable)
union PC_HG_SHADOW_STATE { // size 0xc

    struct {        // size 0xc
        i32 state0; // 0x0
        i32 state1; // 0x4
        i32 state2; // 0x8
    };

    NUVEC direction;
};

extern f32 PCShadowFarValue;
extern f32 PCShadowNearValue;
extern union PC_HG_SHADOW_STATE PCShadowState;
extern u32 g_rndr_2996860;

void Unk_006c0d00(void) {
}

void PCDeviceClear(u32 count, const void *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil);

struct Unk006c0e40Surface;
extern Unk006c0e40Surface *g_unk_029ddd14;
extern void *g_unk029ddd18;

// Clears the current render target, with the NuRndrClear flags and an ABGR colour.
void FUN_006c0d10(u32 flags, u32 colour, f32 depth) {
    u32 targets = 0;
    if (g_unk029ddd10 != 4 || g_unk_029ddd14 != NULL) {
        if (flags & 0x100) {
            targets = 1;
        }
    }
    if (g_unk029ddd10 != 4 || g_unk029ddd18 != NULL) {
        if (flags & 0x200) {
            targets |= 6;
        }
        if (flags & 0x800) {
            targets |= 4;
        }
    }
    if (flags != 0) {
        PCDeviceClear(0, NULL, targets, ((colour >> 16) & 0xff) + ((colour & 0xff) << 16) + (colour & 0xff000000) + (colour & 0xff00),
                      depth, 0);
    }
}

extern i32 g_unk029dcc24;

struct Unk006ea580Surface {
    char pad0[4];
    u16 width;
    u16 height;
};

struct GRAPHICS_RENDER_TEXTURE_grab {
    u8 pad0[0x30];
    u32 f30;
    u32 f34;
};

extern GRAPHICS_RENDER_TEXTURE_grab *g_unk029dcc28;
extern i32 g_unk029dcc2c;

struct Unk006c0d10Surface {
    char pad0[0x34];
    i32 f34;
};

typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;

struct RtView;
struct D3DSurfaceHolder;

// The methods of g_d3dCoreGrab's class; the data layout is CD3DCoreGrab.
class CD3DCore {
  public:
    void FUN_0052b0e0(char flag);
    void FUN_0052b1c0();
    i32 FUN_0052bac0();
    i32 FUN_0052bae0();
    void FUN_0052bb00(char a, char b, i32 mode);
    void FUN_0052b200();
    void FUN_0052d040();
    void FUN_0052df40(u32 color);
    void FUN_0052ddc0(char flag);
    void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_0052d130(RtView *rt, i32 index);
    void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
    i32 FUN_0052b020();
    void DrawGrid();
    void FUN_0052b2f0(char flag);
    void FUN_0052b3f0(char flag);
    void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
    void FUN_00526010(u32 colour);
};

extern CD3DCoreGrab g_d3dCoreGrab;

struct Unk006c0df0Obj {
    char pad0[0x30];
    i32 f30;
};

void FUN_006c0da0(Unk006c0df0Obj *obj);

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void FUN_006c0df0(i32 v) {
    if (g_unk_00973654 == v) {
        if (v != -1) {
            return;
        }
    } else if (v != -1) {
        g_unk_00973654 = v;
    }
    FUN_006c0da0((Unk006c0df0Obj *)g_unk029ddcf8);
}

struct Unk006c0e40Surface {
    char pad0[4];
    u16 width;
    u16 height;
};

extern i32 g_unk_009cbe10;
extern i32 g_unk_009cbe14;

struct Unklb1x006ea3e0Surface {
    char pad0[0x34];
    i32 f34;
};

struct Unklb1x006ea520Obj {
    char pad0[0x30];
    i32 f30;
};

struct Unklb1x006ea4b0Grab {
    void FUN_00525400(Unklb1x006ea520Obj *obj);
    void FUN_005254e0(Unklb1x006ea520Obj *obj);
};

// Resolves the current render target into the texture.
void FUN_006c0da0(Unk006c0df0Obj *obj) {
    switch (g_unk029ddd10) {
        case 1:
        case 2:
            ((Unklb1x006ea4b0Grab *)&g_d3dCoreGrab)->FUN_00525400((Unklb1x006ea520Obj *)obj);
            break;
        case 3:
            ((Unklb1x006ea4b0Grab *)&g_d3dCoreGrab)->FUN_005254e0((Unklb1x006ea520Obj *)obj);
            break;
        case 4:
            PCGraphicsError();
            break;
        default:
            PCGraphicsError();
            break;
    }
}

void FUN_006c0e20(char flag) {
    ((CD3DCoreGrab *)&PCDeviceBackend)->FUN_00523ee0(flag, flag, 0);
}

void Unk_006c0e40(i32 *width, i32 *height) {
    if (g_unk029ddd10 > 0) {
        if (g_unk029ddd10 > 3) {
            if (g_unk029ddd10 == 4) {
                *width = g_unk_029ddd14->width;
                *height = g_unk_029ddd14->height;
                return;
            }
        } else {
            *width = g_unk_009cbe10;
            *height = g_unk_009cbe14;
            return;
        }
    }
    PCGraphicsError();
    *height = 0;
    *width = 0;
}

struct PcEffSurfReset {
    void Reset();
};

extern PC_EFFECT_SURFACE g_unk_029deeb8;
extern PC_EFFECT_SURFACE g_unk_029dee7c;

void FUN_006c0eb0(void) {
    g_unk_029deeb8.Reset();
    g_unk_029dee7c.Reset();
}

void Unk_006c0ed0(void) {
}

void FUN_006c0ee0(void) {
    ((CD3DCoreGrab *)&PCDeviceBackend)->FUN_005235b0();
}

void Unk_006c0ef0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance, f32 far_distance) {
    PCShadowState.direction = *direction;
    PCShadowNearValue = near_distance;
    PCShadowFarValue = far_distance;
    g_rndr_2996860 = ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
    NUMTX matrix;            // 0x00
    void *ellipse;           // 0x40
    void *cylinder;          // 0x44
    void *third_shape;       // 0x48
    i32 state0;              // 0x4c
    i32 state1;              // 0x50
    i32 state2;              // 0x54
    i32 state_byte;          // 0x58
    f32 near_value;          // 0x5c
    f32 far_value;           // 0x60
    u8 ellipse_count;        // 0x64
    u8 cylinder_count;       // 0x65
    u8 third_count;          // 0x66
    u8 sequence;             // 0x67
};

extern i32 PCShadowPacketSequence;
extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];
extern i32 PCShadowPacketCount;
extern i32 g_unk029ddd3c;
extern void *g_unk029ddd30;
extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *data, u32 stride);
extern i32 g_unk029f428c;
extern char *g_unk029f4290;
extern u32 g_unk029f4294;
extern u32 *g_unk029e4d34;
extern i32 *g_unk029ef2f4;
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
extern void *g_unk009cc3b4;
extern void *g_unk029ddd1c;
extern MovieVB *g_unk029ddd1c_vb;
extern u32 g_unk009cbe10;
extern u32 g_unk009cbe14;

void MovieGrab_CreateQuadVB() {
    MovieVtx *v;
    if (g_unk029ddd1c_vb) {
        g_unk029ddd1c_vb->vtbl->Release(g_unk029ddd1c_vb);
        g_unk029ddd1c_vb = 0;
    }
    PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, &g_unk029ddd1c_vb);
    if (g_unk029ddd1c_vb->vtbl->Lock(g_unk029ddd1c_vb, 0, 0, (void **)&v, 0) >= 0) {
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].z = 0.5f;
        v[0].rhw = 1.0f;
        v[0].color = 0x80000000;
        v[1].x = (f32)g_unk009cbe10;
        v[1].y = 0.0f;
        v[1].z = 0.5f;
        v[1].rhw = 1.0f;
        v[1].color = 0x80000000;
        v[2].x = (f32)g_unk009cbe10;
        v[2].y = (f32)g_unk009cbe14;
        v[2].z = 0.5f;
        v[2].rhw = 1.0f;
        v[2].color = 0x80000000;
        v[3].x = 0.0f;
        v[3].y = (f32)g_unk009cbe14;
        v[3].z = 0.5f;
        v[3].rhw = 1.0f;
        v[3].color = 0x80000000;
        g_unk029ddd1c_vb->vtbl->Unlock(g_unk029ddd1c_vb);
    }
}

void MovieGrab_SetupQuadState() {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x89, 0);
    PCDeviceSetRenderState(0x1d, 0);
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTextureStageState(0, 1, 2);
    PCDeviceSetTextureStageState(0, 2, 0);
    PCDeviceSetTextureStageState(0, 4, 2);
    PCDeviceSetTextureStageState(0, 5, 0);
    PCDeviceSetTextureStageState(1, 1, 1);
    PCDeviceSetTextureStageState(1, 4, 1);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x37, 2);
    PCDeviceSetRenderState(0x35, 2);
    PCDeviceSetRenderState(0x36, 2);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 8);
    PCDeviceSetRenderState(0x14, 7);
    PCDeviceSetVertexDeclaration(g_unk009cc3b4);
    PCDeviceSetStreamSource(0, g_unk029ddd1c, 0, 0x1c);
    PCDeviceDrawPrimitive(6, 0, 2);
}

void FUN_006c11f0() {
    PCDeviceDrawPrimitiveUPPc(4, g_unk029f428c / 3, g_unk029f4290, 0xc);
    for (u32 i = 0; i < g_unk029f4294; i++) {
        PCDeviceDrawPrimitiveUPPc(6, g_unk029ef2f4[i] - 2, g_unk029f4290 + g_unk029e4d34[i] * 12, 0x48);
    }
}

extern i32 g_shadowMethod;
extern "C" void PCDeviceSetWorldIdentity(void);
extern u8 g_shadowsEnabled;
extern void *g_unk029ddd2c;

void FUN_006fd910(i32 a, i32 b);

void FUN_006c1270() {
    if (!g_shadowsEnabled || g_shadowMethod != 1 || !PCShadowPacketCount) {
        PCShadowPacketCount = 0;
        g_unk029f428c = 0;
        g_unk029f4294 = 0;
        return;
    }
    FUN_006fd910(0x80, 0);
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    PCDeviceSetTexture(0, 0);
    PCDeviceSetWorldIdentity();
    PCDeviceSetVertexDeclaration(g_unk029ddd2c);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0x13, 1);
    PCDeviceSetRenderState(0x14, 2);
    ((CD3DCoreGrab *)&PCDeviceBackend)->FUN_00523ee0(1, 1, 0);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, 0xff);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0x36, 4);
    FUN_006c11f0();
    PCDeviceSetRenderState(0x16, 3);
    PCDeviceSetRenderState(0x36, 5);
    FUN_006c11f0();
    PCDeviceSetRenderState(0x1b, 0);
    ((CD3DCoreGrab *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
    MovieGrab_SetupQuadState();
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x34, 0);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0x16, 3);
    g_unk029f4294 = 0;
    g_unk029f428c = 0;
    PCShadowPacketCount = 0;
}

void FUN_006c1410() {
    PCDeviceReleaseTexture(&g_unk029ddd30);
}

void FUN_006c1420(void) {
    PCDeviceReleaseTexture(&g_unk029ddd30);
    PCDeviceCreateVertexBuffer(0x30000, 0x208, 0, 0, &g_unk029ddd30);
    MovieGrab_CreateQuadVB();
}

void FUN_006c1450(i32 v) {
    g_unk029ddd3c = v;
}

void Unk_006c1460(void) {
    PCGraphicsError();
}

void Unk_006c1470(void) {
    PCGraphicsError();
}

void Unk_006c1480(void) {
    PCGraphicsError();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCEnqueueHierarchyShadowGroup(NUMTX *matrix, void *ellipse, i32 ellipse_count, void *cylinder, i32 cylinder_count, void *third,
                                   i32 third_count) {
    if (PCShadowPacketCount >= 280) {
        return;
    }
    PCShadowPackets[PCShadowPacketCount].near_value = PCShadowNearValue;
    PCShadowPackets[PCShadowPacketCount].far_value = PCShadowFarValue;
    PCShadowPackets[PCShadowPacketCount].state0 = PCShadowState.state0;
    PCShadowPackets[PCShadowPacketCount].state1 = PCShadowState.state1;
    PCShadowPackets[PCShadowPacketCount].state2 = PCShadowState.state2;
    PCShadowPackets[PCShadowPacketCount].state_byte = ((i8 *)&g_rndr_2996860)[3];
    PCShadowPackets[PCShadowPacketCount].matrix = *matrix;
    PCShadowPackets[PCShadowPacketCount].ellipse = ellipse;
    PCShadowPackets[PCShadowPacketCount].ellipse_count = (u8)ellipse_count;
    PCShadowPackets[PCShadowPacketCount].cylinder = cylinder;
    PCShadowPackets[PCShadowPacketCount].cylinder_count = (u8)cylinder_count;
    PCShadowPackets[PCShadowPacketCount].third_shape = third;
    PCShadowPackets[PCShadowPacketCount].third_count = (u8)third_count;
    PCShadowPackets[PCShadowPacketCount].sequence = (u8)PCShadowPacketSequence;
    ++PCShadowPacketCount;
    ++PCShadowPacketSequence;
}

extern i32 PCRndrGlobalId;
extern u16 PCRndrAmbientId;
extern i32 PCRndrAmbientFlag;
extern f32 PCRndrAmbientR;
extern f32 PCRndrAmbientG;
extern f32 PCRndrAmbientB;

struct Unk6c17e0 {
    i32 f0;
    i32 f4;
    char pad8[2];
    i16 fa;
    i32 fc;
    i16 f10;
    char pad12[6];
    i16 f18;
    i16 f1a;
    char pad1c[4];
    i16 f20;
};

struct Unk6c1560Group {
    void *ellipse;
    void *cylinder;
    void *third;
    u8 ellipse_count;
    u8 cylinder_count;
    u8 third_count;
    u8 joint;
};

struct Unk6c1560Obj {
    char pad0[0x19c];
    Unk6c1560Group *groups;
    u8 disabled;
};

void FUN_006c1560(Unk6c1560Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 1) {
        Unk6c1560Group *g = obj->groups;
        if (g != NULL && obj->disabled == 0 && g->joint != 0xff) {
            do {
                if (PCShadowPacketCount < 0x118 && g_unk009786f8 != 0) {
                    NUMTX tmp;
                    if (remap != NULL) {
                        NuMtxMulVU0(&tmp, &base[remap[g->joint]], parent);
                    } else {
                        NuMtxMulVU0(&tmp, &base[g->joint], parent);
                    }
                    PCEnqueueHierarchyShadowGroup(&tmp, g->ellipse, g->ellipse_count, g->cylinder, g->cylinder_count, g->third,
                                                  g->third_count);
                    g_unk029f27b4 = 1;
                }
                g++;
            } while (g->joint != 0xff);
        }
    }
}

extern u8 g_unk029f4128[];

u8 *Unk_006c1650(void) {
    return g_unk029f4128;
}

extern i32 g_unk029f2300;
extern i32 g_unk029ddbe0;
extern u32 **g_unk029f3978;
extern char g_unk00b05f3c[];

void Unk_006c1660(void) {
    g_unk029f3978 = (u32 **)g_unk00b05f3c;
    g_unk029f2300 = g_unk029ddbe0;
}

u32 **Unk_006c1680(void) {
    *g_unk029f3978 = (u32 *)(((u32)*g_unk029f3978 + 15) & ~15);
    return g_unk029f3978;
}

i32 Unk_006c16a0(void) {
    return g_unk029f2300;
}

void NuDisplayListCheckStreamOverflow(void) {
    if ((u32)*g_unk029f3978 > (u32)g_unk029f2300) {
        Unk_006babc0();
    }
}

struct Unk006c16d0Obj {
    i32 f0;
    i32 f4;
};

static __declspec(noinline) void Unk_006c16d0(Unk006c16d0Obj *o, i32 v) {
    o->f4 = v;
}

// Keeps Unk_006c16d0 alive and static; the exe has no reference to it.
void Unk_InlineUser_006c16d0(Unk006c16d0Obj *o, i32 v) {
    Unk_006c16d0(o, v);
}

struct Unk006c16e0Obj {
    u8 f0;
    u8 f1;
};

static __declspec(noinline) void Unk_006c16e0(Unk006c16e0Obj *o) {
    o->f1 = 3;
}

// Keeps Unk_006c16e0 alive and static; the exe has no reference to it.
void Unk_InlineUser_006c16e0(Unk006c16e0Obj *o) {
    Unk_006c16e0(o);
}

static __declspec(noinline) void Unk_006c16f0(Unk006c16e0Obj *o) {
    o->f1 = 0;
}

// Keeps Unk_006c16f0 alive and static; the exe has no reference to it.
void Unk_InlineUser_006c16f0(Unk006c16e0Obj *o) {
    Unk_006c16f0(o);
}

static __declspec(noinline) void Unk_006c1700(Unk006c16e0Obj *o) {
    o->f1 = 1;
}

// Keeps Unk_006c1700 alive and static; the exe has no reference to it.
void Unk_InlineUser_006c1700(Unk006c16e0Obj *o) {
    Unk_006c1700(o);
}

static __declspec(noinline) void Unk_006c1710(Unk006c16e0Obj *o) {
    o->f1 = 4;
}

// Keeps Unk_006c1710 alive and static; the exe has no reference to it.
void Unk_InlineUser_006c1710(Unk006c16e0Obj *o) {
    Unk_006c1710(o);
}

struct PcDlItem { // size 0x10
    u8 type;      // 0x0
    u8 id;        // 0x1
    u8 pad2[2];
    void *next; // 0x4
    u32 data[2];
};

static __forceinline void PcItemSetOpCases(PcDlItem *item, u8 op) {
    switch (op) {
        case 3:
            item->id = 3;
            break;
        case 0:
            item->id = 0;
            break;
        case 1:
            item->id = 1;
            break;
        case 4:
            item->id = 4;
            break;
    }
}

static __declspec(noinline) void PcItemSetOp(PcDlItem *item, u8 op) {
    PcItemSetOpCases(item, op);
}

// Keeps PcItemSetOp alive and static; the exe has no reference to it.
void Unk_InlineUser_006c1720(PcDlItem *item, u8 *op) {
    PcItemSetOp(item, op[0]);
    PcItemSetOp(item + 1, op[1]);
}

static __declspec(noinline) void PcItemInit(PcDlItem *item, u8 type, u8 op, void *next) {
    item->type = type;
    item->next = next;
    PcItemSetOpCases(item, op);
}

struct PcDlStream {
    u8 pad0[0x24];
    PcDlItem *cursor; // 0x24
};

static __declspec(noinline) PcDlItem *PcStreamAdd(PcDlStream *s, u8 type, void *next) {
    s->cursor->type = type;
    s->cursor->id = 3;
    s->cursor->next = next;
    s->cursor++;
    return s->cursor - 1;
}

// Keeps PcStreamAdd alive and static; the exe has no reference to it.
void Unk_InlineUser_006c1760(PcDlStream *s, u8 *type, void **next) {
    PcStreamAdd(s, type[0], next[0]);
    PcStreamAdd(s + 1, type[1], next[1]);
}

// Keeps PcItemInit alive and static; the exe has no reference to it.
void Unk_InlineUser_006c1790(PcDlItem *item, u8 *op, void **next) {
    PcItemInit(item, op[0], op[1], next[0]);
    PcItemInit(item + 1, op[2], op[3], next[1]);
}

void NuDisplayListResetStateCache(Unk6c17e0 *o) {
    o->f0 = 0;
    o->f4 = -1;
    o->fc = -1;
    o->f10 = -1;
    o->f18 = -1;
    o->f1a = -1;
    o->fa = -1;
    o->f20 = -1;
}

// write it here

void Unk_006c1810(void) {
}

void NuRndrSetAmbientLightPS(NUVEC *colour) {
    PCRndrAmbientR = colour->x;
    PCRndrAmbientG = colour->y;
    PCRndrAmbientB = colour->z;
    PCRndrGlobalId++;
    PCRndrAmbientId++;
    PCRndrAmbientFlag = 0;
}

struct SpecState {
    numtx_s mtx;
    NUVEC colour;
    NUVEC direction;
};

extern SpecState PCRndrSpecular;

struct numtx_s;

numtx_s *NuCameraGetViewportMtx(void);
extern nuvec_s g_unkb10684, g_unkb10690, g_unkb1069c, g_unkb106a8, g_unkb106b4, g_unkb106c0;

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
    void *vp = NuCameraGetViewportMtx();
    g_unkb106a8 = *a1;
    g_unkb106b4 = *a3;
    g_unkb106c0 = *a5;
    NuVecMtxRotate(&g_unkb10684, a0, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb10690, a2, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb1069c, a4, (numtx_s *)vp);
    NuVecNorm(&g_unkb10684, &g_unkb10684);
    NuVecNorm(&g_unkb10690, &g_unkb10690);
    NuVecNorm(&g_unkb1069c, &g_unkb1069c);
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

extern nuvec_s g_unkb106cc, g_unkb106d8, g_unkb106e4, g_unkb106f0, g_unkb106fc, g_unkb10708;

void FUN_006c1950(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
    void *vp = NuCameraGetViewportMtx();
    g_unkb106f0 = *a1;
    g_unkb106fc = *a3;
    g_unkb10708 = *a5;
    NuVecMtxRotate(&g_unkb106cc, a0, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb106d8, a2, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb106e4, a4, (numtx_s *)vp);
    NuVecNorm(&g_unkb106cc, &g_unkb106cc);
    NuVecNorm(&g_unkb106d8, &g_unkb106d8);
    NuVecNorm(&g_unkb106e4, &g_unkb106e4);
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

struct Unk_b10714 {
    nuvec_s pos;
    f32 invw;
};

extern Unk_b10714 g_unkb10714[5];
extern nuvec_s g_unkb10764[5];
extern u8 g_unkb10828;

i32 FUN_006c1a40(nuvec4_s *position, nuvec_s *colour, u32 count) {
    numtx_s *vp = NuCameraGetViewportMtx();
    g_unkb10828 = (u8)count;
    PCByteCopy(g_unkb10764, colour, count * sizeof(nuvec_s));
    for (u32 i = 0; i != count; i++) {
        NuVecMtxTransform(&g_unkb10714[i].pos, (nuvec_s *)&position[i], vp);
        g_unkb10714[i].invw = 1.0f / position[i].w;
    }
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
    return 1;
}

extern nuvec_s g_unkb107a0;
extern nuvec_s g_unkb107ac;
extern f32 g_unkb107b8;
extern nuvec_s g_unkb107bc;
extern f32 g_unkb107c8;

void FUN_006c1ad0(nuvec4_s *position, nuvec4_s *direction, nuvec_s *colour) {
    numtx_s *vp = NuCameraGetViewportMtx();
    g_unkb107a0 = *colour;
    NuVecMtxTransform(&g_unkb107ac, (nuvec_s *)position, vp);
    NuVecMtxRotate(&g_unkb107bc, (nuvec_s *)direction, vp);
    g_unkb107b8 = 1.0f / position->w;
    g_unkb107c8 = direction->w;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

i32 NuRndrStateSetSpecularLight(const numtx_s *matrix, const NUVEC *colour) {
    PCRndrSpecular.mtx = *matrix;
    PCRndrSpecular.colour = *colour;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
    return 1;
}

void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const numtx_s *matrix, const NUVEC *colour) {
    PCRndrSpecular.mtx = *matrix;
    PCRndrSpecular.colour = *colour;
    PCRndrSpecular.direction = *direction;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

struct DLVertexGroupCursor {
    union {
        u32 addr;
        u32 *u32_ptr;
        f32 *f32_ptr;
        void *void_ptr;
    };
};

struct DLVertexGroupSource {
    u8 count;
    u8 pad1;
    u8 flags;
    u8 pad3;
    i8 *values;
};

extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern void *nuspecial_vertex_states;
extern numtx_s g_unkb10844;
extern i32 g_unkb10840;
extern f32 g_unkb10884, g_unkb10888, g_unkb1088c, g_unkb10890, g_unkb10894, g_unkb10898;
extern f32 g_unkb108b8, g_unkb108bc, g_unkb108c0, g_unkb108c4;
extern i16 g_unk00b10668;
extern i32 PS2_REZ_W, PS2_REZ_H;

numtx_s *NuCameraGetScissorMtx(void);

void NuVpGetPosition2(f32 *x, f32 *y);
void NuVpGetSize2(f32 *width, f32 *height);

void FUN_006c1c10(void) {
    f32 *scissor = (f32 *)NuCameraGetScissorMtx();
    g_unkb10844 = *NuCameraGetViewportMtx();
    g_unkb10884 = scissor[0];
    g_unkb10888 = scissor[5];
    g_unkb1088c = scissor[10];
    g_unkb10890 = scissor[11];
    g_unkb10894 = scissor[14];
    g_unkb10898 = scissor[15];
    NuVpGetPosition2(&g_unkb108b8, &g_unkb108bc);
    NuVpGetSize2(&g_unkb108c0, &g_unkb108c4);
    {
        f64 sx = (f64)PS2_REZ_W / 640.0;
        PCRndrGlobalId += 1;
        g_unk00b10668 += 1;
        g_unkb10840 = 0;
        g_unkb108b8 *= sx;
        g_unkb108c0 *= sx;
    }
    {
        f64 sy = (f64)PS2_REZ_H / 224.0;
        g_unkb108bc *= sy;
        g_unkb108c4 *= sy;
    }
}

extern i32 g_unk00b108a0;
extern i32 g_unk00b1089c;
extern u16 g_unk00b1066a;

void FUN_006c1cf0(i32 value) {
    g_unk00b108a0 = value;
    PCRndrGlobalId += 1;
    g_unk00b1066a += 1;
    g_unk00b1089c = 0;
}

struct Unk6c1d80Out {
    PC_GEOMETRY_VECTOR pos;
    PC_GEOMETRY_VECTOR a[3];
    PC_GEOMETRY_VECTOR b[3];
    PC_GEOMETRY_VECTOR c[3];
    PC_GEOMETRY_VECTOR d[3];
    numtx_s mtx;
    NUVEC t;
};

struct Unk6c1d80Src {
    u8 pad0[0x28];
    NUVEC pos;  // 0x28
    NUVEC b[3]; // 0x34
    NUVEC a[3]; // 0x58
    NUVEC d[3]; // 0x7c
    NUVEC c[3]; // 0xa0
    u8 pad_c4[0x180 - 0xc4];
    numtx_s mtx; // 0x180
    NUVEC t;     // 0x1c0
};

struct RndrGlobal;

i32 Unk_006c1d20(void) {
    return g_unk00b108a0;
}

struct numtl_s;

typedef struct nuglobalrndrstate_s {
    union {
        u32 unknown_0000[2];

        struct {
            u8 pad0_4[0x4];
            i32 unknown_004;
        };
    }; // 0x00

    union {
        i32 mtl;

        struct {
            u8 pad8_a[0x2];
            i16 konst_id_a;
        };
    }; // 0x08

    union {
        u32 unknown_000c[2];

        struct {
            u8 padc_10[0x4];
            i16 lights_id_10;
        };
    }; // 0x0c

    i32 tex_id; // 0x14

    union {
        i32 global_state_ptr;

        struct {
            u8 pad18_1a[0x2];
            i16 fog_id_1a;
        };
    }; // 0x18

    u16 texture_slots;             // 0x1c
    i16 konst_id;                  // 0x1e
    i32 global_id;                 // 0x20
    i16 lights_id;                 // 0x24
    i16 lights_type;               // 0x26
    i16 lights_specular_id;        // 0x28
    i16 lights_fx_id;              // 0x2a
    i16 camera_id;                 // 0x2c
    i16 fog_id;                    // 0x2e
    i16 vertex_groups_id;          // 0x30
    i16 reflection_id;             // 0x32
    void *light_packet_cache;      // 0x34
    NUVEC ambient_intensity;       // 0x38
    NUVEC light_direction[3];      // 0x44
    NUVEC light_intensity[3];      // 0x68
    f32 global_specular;           // 0x8c
    NUMTX specular_mtx;            // 0x90
    NUVEC specular_colour;         // 0xd0
    NUVEC specular_direction;      // 0xdc
    void *lights_state_diffuse;    // 0xe8
    void *lights_state_specular;   // 0xec
    void *lights_state_fx;         // 0xf0
    i32 const_alpha_enabled;       // 0xf4
    f32 const_alpha;               // 0xf8
    numtl_s *const_alpha_material; // 0xfc
    i32 state_0100;                // 0x100
    NUVEC const_tint;              // 0x104
    void *camera_packet_cache;     // 0x110
    NUMTX camera_matrix;           // 0x114
    f32 projection_0154;           // 0x154
    f32 projection_0158;           // 0x158
    f32 projection_m22;            // 0x15c
    f32 projection_0160;           // 0x160
    f32 projection_0164;           // 0x164
    u8 pad168[0x1d9 - 0x168];
    u8 const_alpha_enabled_1d9;
    u8 const_tint_enabled;
    u8 pad1db[0x1f0 - 0x1db];
    void *camera_packet_cache_1f0;
    f32 camera_matrix_1f4[16];
    f32 projection_m00;
    f32 projection_m11;
    f32 projection_m22_23c;
    f32 projection_m23;
    f32 projection_m32;
    f32 projection_m33;
    void *fog_packet_cache_24c;
    u8 pad250[0x260 - 0x250];
    void *fog_packet_cache; // 0x260
    u32 fog_state_word;     // 0x264

    union {
        struct {
            f32 fog_value_0170; // 0x268
            f32 fog_value_0174; // 0x26c

            union {
                struct {
                    u32 fog_pointer_0178;     // 0x270
                    f32 fog_density;          // 0x274
                    void *konst_packet_cache; // 0x278
                    f32 viewport_x;           // 0x27c
                };

                f32 viewport[4];
            };
        };

        f32 viewport_268[4];
    }; // 0x268

    f32 viewport_y;                // 0x280
    f32 viewport_width;            // 0x284
    f32 viewport_height;           // 0x288
    u32 reflection_state;          // 0x28c
    void *reflection_packet_cache; // 0x290
} NUGLOBALRNDRSTATE;

extern NUGLOBALRNDRSTATE render_state;

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour, f32 density) {
    render_state.fog_value_0170 = near_distance;
    render_state.fog_value_0174 = far_distance;
    render_state.fog_pointer_0178 = colour;
    render_state.fog_density = density;
    render_state.fog_packet_cache = NULL;
    ++render_state.global_id;
    ++render_state.fog_id;
}

void *FUN_006c1d80(RndrGlobal *g) {
    Unk6c1d80Src *o = (Unk6c1d80Src *)g;
    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
    Unk6c1d80Out *out = (Unk6c1d80Out *)cursor->void_ptr;
    cursor->addr += sizeof(Unk6c1d80Out);
    out->pos.x = o->pos.x;
    out->pos.y = o->pos.y;
    out->pos.z = o->pos.z;
    out->pos.w = 1.0f;
    i32 i;
    for (i = 0; i != 3; i++) {
        out->a[i].x = o->a[i].x;
        out->a[i].y = o->a[i].y;
        out->a[i].z = o->a[i].z;
        out->a[i].w = 1.0f;
        out->b[i].xyz = o->b[i];
        out->b[i].w = 1.0f;
    }
    for (i = 0; i != 3; i++) {
        out->c[i].x = o->c[i].x;
        out->c[i].y = o->c[i].y;
        out->c[i].z = o->c[i].z;
        out->c[i].w = 1.0f;
        out->d[i].xyz = o->d[i];
        out->d[i].w = 1.0f;
    }
    out->mtx = o->mtx;
    out->t = o->t;
    return out;
}

void *FUN_006c1e80(RndrGlobal *o_) {
    char *o = (char *)o_;
    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
    void *packet = cursor->void_ptr;
    *cursor->u32_ptr = *(u8 *)(o + 0x1d9);
    cursor->addr += sizeof(u32);
    f32 *&p = cursor->f32_ptr;
    f32 **c = &p;
    if (*(u8 *)(o + 0x1d9) != 0) {
        *(*c)++ = *(f32 *)(o + 0x1dc);
    } else {
        *(*c)++ = 1.0f;
    }
    if (*(u8 *)(o + 0x1da) != 0) {
        *(*c)++ = *(f32 *)(o + 0x1e4);
        *(*c)++ = *(f32 *)(o + 0x1e8);
        *(*c)++ = *(f32 *)(o + 0x1ec);
    } else {
        *(*c)++ = 1.0f;
        *(*c)++ = 1.0f;
        *(*c)++ = 1.0f;
    }
    return packet;
}

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void *FUN_006c1f10(NUGLOBALRNDRSTATE *o_) {
    char *o = (char *)o_;
    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
    void *packet = cursor->void_ptr;
    *cursor->u32_ptr = *(u32 *)(o + 0x278);
    cursor->addr += sizeof(u32);
    return packet;
}

// The render state every display list is brought up to date with: the ids say
// what changed, the caches hold the packet already built for it. Names from
// saga-pc nu2api/nu3d/nurndrstat.h; Batman has more lights.
struct RNDRSTATELIGHT_s {
    nuvec_s pos;
    f32 invw;
};

typedef struct nuglobalrndrstate_s_6c1f40 {
    i32 unknown_000;
    i32 unknown_004;
    i16 unknown_008;
    i16 konst_id;
    i32 global_id;
    i16 lights_id;
    i16 unknown_012[3];
    i16 camera_id;
    i16 fog_id;
    i16 vertex_groups_id;
    i16 reflection_id;
    i16 unknown_020;
    void *light_packet_cache;
    nuvec_s ambient_intensity;
    nuvec_s light_direction[3];
    nuvec_s light_intensity[3];
    nuvec_s light_direction2[3];
    nuvec_s light_intensity2[3];
    RNDRSTATELIGHT_s lights[5];
    nuvec_s light_colours[5];
    nuvec_s unknown_150;
    nuvec_s unknown_15c;
    f32 unknown_168;
    nuvec_s unknown_16c;
    f32 unknown_178;
    f32 global_specular;
    numtx_s specular_mtx;
    nuvec_s specular_colour;
    nuvec_s specular_direction;
    u8 unknown_1d8;
    u8 const_alpha_enabled;
    u8 const_tint_enabled;
    f32 const_alpha;
    i32 unknown_1e0;
    nuvec_s const_tint;
    void *camera_packet_cache;
    numtx_s camera_matrix;
    f32 projection_m00;
    f32 projection_m11;
    f32 projection_m22;
    f32 projection_m23;
    f32 projection_m32;
    f32 projection_m33;
    void *fog_packet_cache;
    u32 fog_state_word;
    f32 fog_values[2];
    u32 fog_colour;
    f32 unknown_260[3];
    void *konst_packet_cache;
    f32 viewport[4];
    i32 reflection_state;
    void *reflection_packet_cache;
    f32 fog_far;
    f32 unknown_28c;
    f32 unknown_290;
    i32 unknown_294;
    void *unknown_298;
} nuglobalrndrstate_s_6c1f40;

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void *FUN_006c1f40(nuglobalrndrstate_s_6c1f40 *o) {
    nuglobalrndrstate_s_6c1f40 *state = (nuglobalrndrstate_s_6c1f40 *)o;
    DLVertexGroupCursor *cursor;
    void *packet;
    f32 *field;
    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    cursor = NuDisplayListStreamCursor;
    packet = cursor->void_ptr;
    *cursor->u32_ptr = state->fog_state_word;
    cursor->addr += sizeof(u32);
    if (state->fog_state_word != 0) {
        *cursor->u32_ptr = state->fog_colour;
        cursor->addr += sizeof(u32);
        field = cursor->f32_ptr;
        *field = state->fog_values[0];
        cursor->void_ptr = field + 1;
        field = cursor->f32_ptr;
        *field = state->fog_values[1];
        cursor->void_ptr = field + 1;
        field = cursor->f32_ptr;
        *field = state->unknown_260[0];
        cursor->void_ptr = field + 1;
    }
    return packet;
}

void *DisplayListBuildVertexGroupPacket(void *unused) {
    DLVertexGroupCursor *cursor;
    u32 *packet;
    f32 *output;
    i8 *values;
    i32 i;

    if (((DLVertexGroupSource *)nuspecial_vertex_states) != 0) {
        NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
        cursor = NuDisplayListStreamCursor;
        packet = cursor->u32_ptr;
        *packet = ((DLVertexGroupSource *)nuspecial_vertex_states)->count;
        cursor->addr += sizeof(u32);
        *cursor->u32_ptr = ((DLVertexGroupSource *)nuspecial_vertex_states)->flags;
        cursor->addr += sizeof(u32);
        output = cursor->f32_ptr;
        cursor->addr += ((((DLVertexGroupSource *)nuspecial_vertex_states)->count + 3) / 4) * 0x10;
        values = ((DLVertexGroupSource *)nuspecial_vertex_states)->values;
        for (i = 0; i < ((DLVertexGroupSource *)nuspecial_vertex_states)->count; ++i) {
            *output++ = (f32)*values++;
        }
        return packet;
    }
    return 0;
}

struct MovieInitBlock {
    u8 pad000[0x24];
    void *light_packet_cache; // 0x24
    u8 pad028[0x1f0 - 0x28];
    void *camera_packet_cache; // 0x1f0
    f32 camera_matrix_1f4[16];
    f32 projection_m00;
    f32 projection_m11;
    f32 projection_m22_23c;
    f32 projection_m23;
    f32 projection_m32;
    f32 projection_m33;
    void *fog_packet_cache; // 0x24c
    u8 pad250[0x264 - 0x250];
    void *konst_packet_cache; // 0x264
    u8 pad268[0x294 - 0x268];
};

extern MovieInitBlock DAT_00b10650;
extern i32 nuspecial_vertex_noffsets;
extern u32 nuspecial_vertex_offsets;

u32 *NuDisplayListWriteVertexOffsets(void) {
    DLVertexGroupCursor *cursor;
    u32 *packet;

    if (nuspecial_vertex_noffsets > 0) {
        NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 15) & ~15;
        cursor = NuDisplayListStreamCursor;
        packet = cursor->u32_ptr;
        *packet = nuspecial_vertex_noffsets;
        cursor->addr += 4;
        PCByteCopy(cursor->u32_ptr, (void *)nuspecial_vertex_offsets, nuspecial_vertex_noffsets * 16);
        cursor->addr += nuspecial_vertex_noffsets * 16;
        return packet;
    }
    return 0;
}

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void FUN_006c20b0(MovieInitBlock *p) {
    *p = DAT_00b10650;
    p->fog_packet_cache = 0;
    p->camera_packet_cache = 0;
    p->light_packet_cache = 0;
    p->konst_packet_cache = 0;
}

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c20e0(char *p) {
    NUGLOBALRNDRSTATE *state = (NUGLOBALRNDRSTATE *)p;
    state->const_alpha_enabled_1d9 = 0;
    state->const_tint_enabled = 0;
    state->fog_packet_cache_24c = NULL;
    (*(void **)&state->lights_id) = NULL;
    state->camera_packet_cache_1f0 = NULL;
    (*(void **)&state->fog_state_word) = NULL;
    (*(void **)&state->viewport_x) = NULL;

    (*(i32 *)&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).unknown_0000) = 0;
    (*(struct nuglobalrndrstate_s *)&DAT_00b10650).unknown_004 = -1;
    (*(i32 *)&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).unknown_000c) = -1;
    memset(&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).lights_id_10, 0xff,
           sizeof((*(struct nuglobalrndrstate_s *)&DAT_00b10650).lights_id_10));
    memset(&(*(i16 *)&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).global_state_ptr), 0xff,
           sizeof((*(i16 *)&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).global_state_ptr)));
    memset(&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).fog_id_1a, 0xff,
           sizeof((*(struct nuglobalrndrstate_s *)&DAT_00b10650).fog_id_1a));
    memset(&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).konst_id_a, 0xff,
           sizeof((*(struct nuglobalrndrstate_s *)&DAT_00b10650).konst_id_a));
    memset(&(*(i16 *)&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).global_id), 0xff,
           sizeof((*(i16 *)&(*(struct nuglobalrndrstate_s *)&DAT_00b10650).global_id)));
}

extern u8 DAT_00b10829;
extern u8 DAT_00b1082a;
extern f32 DAT_00b1082c;
extern f32 DAT_00b10834;
extern f32 DAT_00b10838;
extern f32 DAT_00b1083c;
extern u16 DAT_00b1065a;
extern i32 DAT_00b108b4;

void FUN_006c20e0(char *p);

void FUN_006c2140(void) {
    FUN_006c20e0((char *)&DAT_00b10650);
}

extern NUMTX RndrStateTransform;
extern NUMTX RndrStateScaledTransform;
extern f32 RndrStateTransformScale;
extern u8 g_unk00b10650[];

u8 *Unk_006c2150(void) {
    return g_unk00b10650;
}

void FUN_006c1c10(void);

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void FUN_006c2160(void) {
    memset(&DAT_00b10650, 0, sizeof(DAT_00b10650));
    NuMtxSetIdentity(&RndrStateTransform);
    NuMtxSetIdentity(&RndrStateScaledTransform);
    RndrStateTransformScale = 1.0f;
    PCRndrGlobalId += 1;
    g_unk00b1066a += 1;
    g_unk00b108a0 = 0;
    g_unk00b1089c = 0;
    FUN_006c1c10();
}

void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_) {
    f32 *v = (f32 *)v_;
    DAT_00b1082c = c;
    DAT_00b10829 = a;
    DAT_00b1082a = b;
    if (v) {
        DAT_00b10834 = v[0];
        DAT_00b10838 = v[1];
        DAT_00b1083c = v[2];
    }
    i32 one = 1;
    PCRndrGlobalId += one;
    DAT_00b1065a += one;
    DAT_00b108b4 = 0;
}

struct NuRndrStateMtl {
    u8 pad0[0x30];
    NuRndrStateMtl *next; // 0x30
    u8 pad34[0x60 - 0x34];
    f32 transform_scale; // 0x60
    u8 pad64[0x99 - 0x64];
    u8 material_kind; // 0x99
};

void NuRndrStateGetTransform(NUMTX *output, const NuRndrStateMtl *material) {
    const NuRndrStateMtl *selected = material;
    f32 scale;
    NUVEC scaling;

    if (selected->next != 0) {
        selected = selected->next;
    }
    if (selected->material_kind != 0x81 && selected->material_kind != 0x85) {
        *output = RndrStateTransform;
        return;
    }
    scale = selected->transform_scale != 0.0f ? selected->transform_scale : 1.0f;
    if (scale != RndrStateTransformScale) {
        RndrStateTransformScale = scale;
        RndrStateScaledTransform = RndrStateTransform;
        if (scale != 1.0f) {
            scaling.z = scale;
            scaling.y = scale;
            scaling.x = scale;
            NuMtxPreScale(&RndrStateScaledTransform, &scaling);
        }
    }
    *output = RndrStateScaledTransform;
}

void NuRndrStateSetTransform(const NUMTX *matrix) {
    f32 temporary;

    RndrStateTransformScale = 1.0f;
    RndrStateTransform = *matrix;
    temporary = RndrStateTransform.m01;
    RndrStateTransform.m01 = RndrStateTransform.m10;
    RndrStateTransform.m10 = temporary;
    temporary = RndrStateTransform.m02;
    RndrStateTransform.m02 = RndrStateTransform.m20;
    RndrStateTransform.m20 = temporary;
    temporary = RndrStateTransform.m21;
    RndrStateTransform.m21 = RndrStateTransform.m12;
    RndrStateTransform.m12 = temporary;
    RndrStateScaledTransform = RndrStateTransform;
}

f32 g_unk00972e20 = -1.0f;

i32 g_unk00972e24 = 1;
i32 DwaWeightCapacity = 16384;
i32 DwaPointerCapacity = 16384;
i32 DwaBlockCapacity = 8192;
i32 rndr_blend_shape_deformer_wt_cnt = 61184;
i32 g_dwa_count = 2048;
i32 DwaEnabled = 1;

f32 g_unk00972e40[6] = {0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk00972e58[3] = {0.0f, 1.0f, 1.0f};

i32 g_unk00972e64[3] = {1, 640, 480};
extern i32 DwaBlockCount;

i32 DwaStreamCapacity = 8192;
i32 g_unk00972e74[9] = {8, 3, 0x42800000, 0x42000000, 512, 512, 444, 0x43000000, 0x42000000};
i32 g_unk00972ea0 = 1;
i32 g_unk00972ea4 = 128;

f32 g_unk00972ea8 = 1.0f;
f32 g_unk009737c4 = 1.0f;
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

void NuRndrResetStreamBuffer(void);
extern VARIPTR g_stream_b1bd0c;

static VARIPTR g_stream_29d214c = {0};
extern i32 g_stream_29ddd40;
extern i32 g_stream_29ddd44;
extern u32 g_stream_used_lb1x_299_3f78;
extern u32 g_stream_max_used_29d2138;

void Unk_HookUser_006babb0_rndr(void *p) {
    PCGraphicsError(p);
}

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

extern u8 PCDeviceStateCacheEnabled;
extern i32 g_unk009d1f3c;

struct Unklb1x_6eb_e80Mat {
    char pad0[0x40];
    u32 attribs;
};

extern void *g_unk029d2144;

struct Unk006c25b0Prim {
    i32 type;
    char pad4[0x14 - 4];
    u32 start;
    u32 count;
};

void Unk_006c25b0(Unk006c25b0Prim *p) {
    if (p != NULL && g_unk029ddcd0 != 0 &&
        (FUN_0066a6a0() != 0 || ((u8 *)g_unk029ddcd0)[0x99] == 0xa8 || ((u8 *)g_unk029ddcd0)[0x99] == 0xab) && p->count != 0) {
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
        FUN_006bc6d0(0, 0);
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
            FUN_006bc6d0(1, 0);
        }
        PCDeviceSetRenderState(0xf, 1);
        PCDeviceSetRenderState(0x18, 0);
        PCDeviceSetRenderState(0x19, 5);
    } else {
        if (!(*alpha < 1.0f) || g_rndr_29dcc5c != 1) {
            PCDisplayHandlerSetZMode((m->attribs >> 14) & 3);
            FUN_006bc6d0(m->attribs & 0xf, (m->attribs >> 23) & 0xff);
        } else {
            PCDisplayHandlerSetZMode(1);
            u32 mode = m->attribs & 0xf;
            if (mode == 0 || mode == 10) {
                FUN_006bc6d0(1, 0);
            }
        }
    }
    if (NuFabs(g_unk00972e20 - *alpha) > 0.001f) {
        g_unk00972e20 = *alpha;
        NuShaderManagerSetfv(0x38, &q);
    }
}

void FUN_0066a370(i32 a, i32 b, i32 c, void *d);

struct FaceOnVec_6c2c90;

// Tells the shaders whether the lighting is switched off.
static void SetUnlit(i32 unlit) {
    if (unlit != g_unk00972e24) {
        g_unk029df418 = unlit == 1 ? 1.0f : 0.0f;
        NuShaderManagerSetfv(0x63, &g_unk029df418);
        g_unk00972e24 = unlit;
    }
}

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c29f0(void *data) {
    f32 *p = (f32 *)data;
    RndrQ4 tint = *(RndrQ4 *)&NuDisplayHandlerTint;
    f32 a = p[15];
    f32 b = p[11];
    FUN_006c2720(a, tint);
    SetUnlit((i32)b != 1);
    FUN_006ec8b0(g_unk029ddcd0, &p[12]);
    p[15] = 1.0f;
    p[11] = 0.0f;
    // Filler, as in lb1: a branch with two equal arms
    // keeps this call's argument pops apart, then folds away.
    if (g_unk00972e24 != 0) {
        FUN_006bbfe0((i32)p);
    } else {
        FUN_006bbfe0((i32)p);
    }
    p[15] = a;
    p[11] = b;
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
extern f32 g_unk009a195c;

void FUN_00692d10(i32 id, void *data);
void FUN_006e5bb0(i32 mode, u32 arg);
void FUN_006c2720(f32 a, RndrQ4 q);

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

struct Unklb1x006ec850Tex {
    i32 enabled;
    i32 color;
    f32 f8, fc, f10, f14;
};

struct Unklb1x006ec850State {
    Unklb1x006ec850Tex tex;
    i32 f18;
};

struct FaceOnPacket_6c2c90 {
    f32 world[16];
    f32 magnitude; // 0x40
    f32 face_on[16];
};

struct FaceOnVec_6c2c90 {
    f32 x, y, z, w;
};

extern "C" void NuMtxTranspose(numtx_s *m, numtx_s *source);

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
    tint = *(FaceOnVec_6c2c90 *)&NuDisplayHandlerTint;
    if (opacity < 1.0f) {
        tint.w *= opacity;
        g_unk00973300 = 1;
        PCDeviceSetRenderState(7, 1);
        PCDeviceSetRenderState(0xe, 0);
        PCDeviceSetRenderState(0x17, 4);
        // The count is 4 registers for one tint.
        PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
    } else {
        PCDisplayHandlerSetZMode((*(u32 *)((u8 *)g_unk029ddcd0 + 0x40) >> 14) & 3);
        PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
    }
}

struct NuRndrMtlLightFlags {
    u8 pad0[0x26c];
    u32 flags; // 0x26c
};

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c2dd0(f32 *p) {
    f32 col[4];
    f32 vec[4];
    f32 *light = 0;
    f32(*lights)[4] = (f32(*)[4])g_unk00b10d98;
    FUN_006bc040((i32 *)(p + 0x10));
    FUN_006bc0b0((i32 *)(p + 4));
    FUN_006bc120((i32 *)(p + 0x28));
    FUN_006bc190((i32 *)(p + 0x1c));
    if ((((NuRndrMtlLightFlags *)g_unk029ddcd0)->flags & 0x1000) > 0) {
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            NuShaderManagerSetfv(0x76, lights[6]);
        }
    } else {
        light = lights[3];
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            NuShaderManagerSetfv(0x23, lights[0]);
        } else {
            NuShaderManagerSetfv(3, lights[0]);
            NuShaderManagerSetfv(4, lights[1]);
            NuShaderManagerSetfv(5, lights[2]);
            NuShaderManagerSetfv(6, lights[3]);
            NuShaderManagerSetfv(7, lights[4]);
            NuShaderManagerSetfv(8, lights[5]);
        }
        f32 *extra = NuTexAnm_GetUnk00978324() != 0 ? lights[6] : lights[0];
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            NuShaderManagerSetfv(0x76, extra);
        }
    }
    if (light != 0) {
        col[0] = RNDR_MAX(lights[0][0], RNDR_MAX(lights[1][0], lights[2][0]));
        col[1] = RNDR_MAX(lights[0][1], RNDR_MAX(lights[1][1], lights[2][1]));
        col[2] = RNDR_MAX(lights[0][2], RNDR_MAX(lights[1][2], lights[2][2]));
        col[3] = 1.0f;
    } else {
        col[0] = col[1] = col[2] = col[3] = 1.0f;
    }
    p[3] = (f32)(col[0] * (f64)0.3f + col[1] * (f64)0.59f + col[2] * (f64)0.11f);
    NuShaderManagerSetfv(1, p);
    NuShaderManagerSetfv(0x49, p + 0x34);
    if (PCDeviceHardwareVertexProcessingPC != 4 && light != 0) {
        NuVec4Add((NUVEC4 *)vec, (NUVEC4 *)light, (NUVEC4 *)(light + 4));
        NuVec4Add((NUVEC4 *)vec, (NUVEC4 *)vec, (NUVEC4 *)(light + 8));
        NuVecNorm((NUVEC *)vec, (NUVEC *)vec);
        NuShaderManagerSetfv(0x4c, vec);
        NuShaderManagerSetfv(0x4b, col);
    }
}

typedef nuvec4_s NUVEC4;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void NuRndrSetVec006ec7f0(RndrVec5View *p) {
    f32 v[4];
    v[0] = p->w8;
    v[1] = p->wc;
    g_rndr_29dcc5c = p->w0;
    v[2] = p->w10;
    v[3] = p->w4;
    PcDisplaySetTint((NUVEC4_6bc240 *)v);
}

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c30e0(const Unklb1x006e5de0State *src) {
    FUN_006bc900(src);
}

void PcDisplaySetTint(const NUVEC4 *tint);
void FUN_006e5520(i32 *s);
void FUN_006e5590(i32 *s);
void FUN_006e5600(i32 *s);
void FUN_006e5670(i32 *s);

struct Unk6ec540Mat {
    char pad0[0x26c];
    u32 flags;
};

struct Unk6ec540Lights {
    f32 v[7][4];
};

extern i32 dat_00b10a18[4][12];

i32 NuTexAnm_GetUnk009a6ea4(void);

void NuVec4Add(nuvec4_s *out, nuvec4_s *a, nuvec4_s *b);

void Unk_006c3130(i32 value) {
    g_unk029963e4 = value;
}

extern "C" PC_WINDOW_OPTIONS PcWindowOptions;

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

struct RndrTexParams006c3340 {
    i32 tex_ids[3];
    f32 a;
    f32 b;
};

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

extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;

// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp
void NuRndrSetSize(RndrSizePacket *p) {
    NuShaderManagerSetfv(0x6c, p);
    g_rndr_size_c = p->bc;
    g_rndr_size_8 = p->b8;
}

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

extern f32 PCShadowNearValue, PCShadowFarValue;
extern RndrEntry28 g_rndr_entries_b0ba68[32];

void NuRndrStateInit006c3480(void) {
    g_rndr_29ddd5c = 1;
    g_rndr_29ddd60 = 1;
    NuMtxSetIdentity(&g_rndr_mtx_29ddba0);
    RndrV3 v;
    v.x = 0.0f;
    v.y = -0.75f;
    v.z = -0.75f;
    *(RndrV3 *)&PCShadowState = v;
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
extern i32 g_unk029e0a68;
extern ShadowSceneSlot g_unk029e4e98[];
extern class NuShadowLightManagerUnk nuspecial_shadow_manager;
extern i32 g_unk00920814;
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

    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & 0xfffffff0;
    mem = &NuDisplayListStreamCursor->addr;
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

numtx_s g_unk009786a0 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
extern NUMTX numtx_identity;
extern "C" void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
extern "C" void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);
extern "C" void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
extern "C" f32 NuVecDot(NUVEC *a, NUVEC *b);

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

extern void *NuDebrisVertexBuffers[4];
extern void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, void *o);

static u32 NuDebrisCurrentBufferIndex;
extern i32 NuDebrisUseSystemMemory;

static u32 NuDebrisCurrentVertexCount = 0;
extern i32 NuDebrisVertexBufferSize;

struct DebrisVertex;
extern DebrisVertex *NuDebrisVertexData;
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

extern u32 NuDebrisFrameVertexCount;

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
        NuDebrisVertexData = (DebrisVertex *)NuDebrisSystemBuffers[idx];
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

extern u32 g_unk029dde40;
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

void Unk_006c59b0(void) {
    if (g_unk029d2118 == 0) {
        g_unk029dde40 = 0;
        NudxFw_D3DBeginCriticalSection();
        FUN_005295a0(0, 0, (i32)&g_unk029d2118, 0x2000, g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        NuPrimStreamBufferPointer = (Unk029dde20 **)&g_unk029d2118;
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

i32 g_unk00972da8 = 1;

u32 g_unk00972dac = 512;
u32 g_unk00972db0 = 512;

// 56-byte effect texture; layout unknown here.
struct nueffecttex_s {
    u8 pad[0x30];
};

void PCGraphicsInitRenderTexture(nueffecttex_s *tex, i32 width, i32 height, i32 levels, i32 format, i32 a, i32 usage);

// effect texture pool: used flags

struct ColourTarget_6ca490 { // size 0x30
    u8 pad00[0x20];
    u32 flags; // 0x20
    u8 pad24[0xc];
};

extern "C" {
    extern ColourTarget_6ca490 g_unk00b10e58[0x20]; // effect texture pool
}

static inline nueffecttex_s *NuEffectTexAlloc() {
    for (i32 i = 0; i != 32; i++) {
        if (!PCGraphicsRenderTextureActive[i]) {
            PCGraphicsRenderTextureActive[i] = 1;
            return (nueffecttex_s *)&g_unk00b10e58[i];
        }
    }
    PCGraphicsError();
    return 0;
}

extern struct NUGSCN_s *PCRegisteredNativeScenes[100];

struct Unk006c7690Item {
    char pad0[0x74];
    i32 f74;
    i32 f78;
    i32 f7c;
};

struct Unk006c7690Obj {
    char pad0[4];
    u32 count;
    Unk006c7690Item **items;
};

extern i32 *g_unk_00b10d3c;

struct nudisplaylist_s;
struct Unk0066a610Shader;

void NuShaderManagerReleaseShader(Unk0066a610Shader *shader);

char *Unk_0066a6b0(u32 index);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc, const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc, const void *material, i32 variant);

i32 FUN_0077a010(i32 a, i32 b);

class CD3DCore_6c6130 {
  public:
    i32 FUN_00523ea0();
    i32 FUN_00523ec0();
    void FUN_00523ee0(char a, char b, i32 mode);
};

extern CD3DCore_6c6130 g_d3dCoreGrab_6c6130;

struct MtlShaderFlags1f0 {
    u32 lo : 11;
    u32 tex_units : 3;
    u32 mid : 4;
    u32 is_2d : 1;
    u32 hi : 13;
};

// The fields of the material that NuMtlUpdatePS reads.
struct MtlUpdateView {
    char pad00[0x3c];
    i32 f3c;
    u32 flags40;
    u32 flags44;
    char pad48[0x74 - 0x48];
    i16 tex_id;
    char pad76[0x15c - 0x76];
    u8 b15c;
    char pad15d[0x1f0 - 0x15d];
    MtlShaderFlags1f0 flags1f0;
    i16 shader_id;
    i16 shader_variant_id;
    char pad1f8[0x270 - 0x1f8];
    u32 flags270;
    char pad274[0x2bc - 0x274];
    i32 f2bc;
};

// from lb1 nu2api/nu3d/numtl_unk.cpp
extern "C" void NuMtlUpdatePS(NUMTL *material) {
    MtlUpdateView *mtl = (MtlUpdateView *)material;
    if (mtl->tex_id > 0) {
        if (mtl->b15c <= 0) {
            mtl->b15c = 1;
        }
        if (mtl->flags1f0.tex_units <= 0) {
            mtl->flags1f0.tex_units = 1;
        }
    }
    if ((mtl->flags44 & 0x800000) && mtl->f3c == 0) {
        mtl->flags1f0.is_2d = 1;
    }
    if (mtl->shader_id > 0) {
        NuShaderManagerReleaseShader((Unk0066a610Shader *)Unk_0066a6b0(mtl->shader_id));
    }
    if (mtl->shader_variant_id > 0) {
        NuShaderManagerReleaseShader((Unk0066a610Shader *)Unk_0066a6b0(mtl->shader_variant_id));
    }
    if (mtl->flags270 & 0x2000) {
        mtl->flags40 &= 0xffff3fff;
    }
    if ((mtl->flags44 & 0x800000) && mtl->f3c == 0) {
        mtl->shader_id = *(i16 *)NuShaderManagerRetrieveShader((char *)mtl + 0xb4, mtl);
    } else {
        i16 *a = (i16 *)NuShaderManagerRetrieveShaderVariant((char *)mtl + 0xb4, mtl, g_d3dCoreGrab_6c6130.FUN_00523ea0());
        i16 *b = (i16 *)NuShaderManagerRetrieveShaderVariant((char *)mtl + 0xb4, mtl, g_d3dCoreGrab_6c6130.FUN_00523ec0());
        mtl->shader_id = *a;
        mtl->shader_variant_id = *b;
    }
    mtl->f2bc = FUN_0077a010(*(i32 *)&mtl->flags1f0, 0);
}

// inline: keeps VC8 from using this body's register use in NuMtlSpecialSetUV,
// whose callee is in another object in the original.
__declspec(noinline) void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v) {
    mtl->shader.animation_offsets[layer][0] = u;
    mtl->shader.animation_offsets[layer][1] = v;
}

struct MtlShaderDescBlob {
    u32 flags;
    i32 diffuse_map_ids[4];
    u32 diffuse_colours[4];
    f32 default_scale;
    u8 pad28[0x13c - 0x28];
    u32 vertex_format;
    u8 pad140[0x1b8 - 0x140];
    u32 layer_flags;
    u8 pad1bc[0x208 - 0x1bc];
};

struct MtlColourView {
    char pad0[0x54];
    f32 r, g, b;
    char pad60[0xb4 - 0x60];
    MtlShaderDescBlob desc;
};

void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src) {
    mtl->desc = *src;
    f64 k = 255.0;
    f64 r = mtl->desc.diffuse_colours[0] & 0xff;
    f64 g = (mtl->desc.diffuse_colours[0] >> 8) & 0xff;
    f64 b = (mtl->desc.diffuse_colours[0] >> 16) & 0xff;
    mtl->r = (f32)(r / k);
    mtl->g = (f32)(g / k);
    mtl->b = (f32)(b / k);
}

struct UnkAnimGScene {
    char pad[0x158];
    i32 shader_texture_animation_enabled;
};

struct UnkAnimMtl {
    char pad[0x1d0];
    f32 animation_offsets[4][2];
};

struct UnkAnimDisplay {
    char pad[0x4c];
    i32 material_count;
    UnkAnimMtl **display_materials;
    char pad2[0x24];
    UnkAnimGScene *gscene;
};

struct UnkAnimSceneList {
    i32 count;
    UnkAnimDisplay *scenes[1];
};

extern UnkAnimSceneList PCDisplaySceneList;
extern i32 FrameShaderMaterialFirstCall;
extern f32 FrameShaderMaterialAnimationTime;

void NuMtlAnimateShaderMtlTextures(f32 frame_time) {
    i32 i;
    FrameShaderMaterialAnimationTime += frame_time;
    if (FrameShaderMaterialFirstCall != 0) {
        for (i = 0; i < PCDisplaySceneList.count; ++i) {
            UnkAnimDisplay *scene = PCDisplaySceneList.scenes[i];
            if (scene->gscene->shader_texture_animation_enabled != 0) {
                i32 j;
                for (j = 0; j < scene->material_count; ++j) {
                    UnkAnimMtl *material = scene->display_materials[j];
                    i32 layer;
                    for (layer = 0; layer < 4; ++layer) {
                        material->animation_offsets[layer][0] = 0.0f;
                        material->animation_offsets[layer][1] = 0.0f;
                    }
                }
            }
        }
        FrameShaderMaterialFirstCall = 0;
    }
}

void NuDisplayListAnimateMtls(f32 frame_time);
extern f32 FrameMaterialAnimationSpeed;

void NuMtlAnimate(f32 frame_time) {
    NuDisplayListAnimateMtls(frame_time * FrameMaterialAnimationSpeed);
    NuMtlAnimateShaderMtlTextures(frame_time);
}

struct Unk006c63a0Obj {
    char pad0[0x74];
    i16 s74;
    char pad76[0xb8 - 0x76];
    i32 f_b8;
    i32 Get();
};

i32 Unk006c63a0Obj::Get() {
    if (s74 != 0) {
        return s74;
    }
    return f_b8;
}

struct Unklb1x006efb70Mtl {
    u8 pad0[0x40 - 0x0];
    u32 attribs; // 0x40
    u32 f44;     // 0x44
    u8 pad48[0x99 - 0x48];
    u8 f99; // 0x99
    u8 pad9a[0x1f0 - 0x9a];
    u32 f1f0; // 0x1f0
    u8 pad1f4[0x26c - 0x1f4];
    u32 f26c; // 0x26c
    u32 f270; // 0x270
};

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

void NuShaderManagerSetfv(i32 a, void *b);
extern f32 g_unk00973684[4];
extern f32 g_unk00972e20;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c63c0(Unklb1x006efb70Mtl *m) {
    SetDepthMode((m->attribs >> 14) & 3);
    if (m->f1f0 & 0x100000) {
        PCDeviceSetRenderState(0xf, 1);
        PCDeviceSetRenderState(0x18, 2);
        PCDeviceSetRenderState(0x19, 5);
    } else {
        switch ((m->attribs >> 20) & 7) {
            case 5: {
                PCDeviceSetRenderState(0xf, 1);
                u32 a = ((m->attribs >> 23) & 0xff) * 2;
                if (a >= 0xff) {
                    a = 0xff;
                }
                PCDeviceSetRenderState(0x18, a);
                PCDeviceSetRenderState(0x19, 7);
                break;
            }
            case 0:
            case 1:
                PCDeviceSetRenderState(0xf, 0);
                break;
            default:
                PCDeviceSetRenderState(0xf, 1);
                PCDeviceSetRenderState(0x18, 0);
                PCDeviceSetRenderState(0x19, 5);
                break;
        }
    }
    u32 flags = m->attribs;
    FUN_006e5b80(flags & 0xf, (flags >> 23) & 0xff);
    switch ((m->attribs >> 12) & 3) {
        case 2:
            PCDeviceSetRenderState(0x16, 1);
            break;
        case 1:
            if (g_unk029dde88 != 0) {
                PCDeviceSetRenderState(0x16, 3);
            } else {
                PCDeviceSetRenderState(0x16, 2);
            }
            break;
        case 0:
            if (g_unk029dde88 != 0) {
                PCDeviceSetRenderState(0x16, 2);
            } else {
                PCDeviceSetRenderState(0x16, 3);
            }
            break;
    }
    PcDisplaySetTint((NUVEC4_6bc240 *)g_unk00973684);
    g_unk00972e20 = -1.0f;
}

// The shader, only the fields used here.
struct Unk6c6510Mtl {
    char pad0[0x5b8];
    i32 b0 : 1; // 0x5b8
    i32 b1 : 1;
    i32 b2 : 1;
    i32 b3 : 1;
    i32 b4 : 1;
    i32 b5 : 1;
};

struct Unk6c6510Obj {
    char pad0[0x40];
    u32 f40; // 0x40
    char pad44[0x9c - 0x44];
    u32 f9c; // 0x9c
    char pada0[0x130 - 0xa0];
    f32 f130; // 0x130
    char pad134[0x1b4 - 0x134];
    f32 f1b4; // 0x1b4
    char pad1b8[0x1f4 - 0x1b8];
    i16 f1f4; // 0x1f4
    char pad1f6[0x26c - 0x1f6];

    union {
        u32 f26c; // 0x26c

        struct {
            u8 b26c[2];
            u8 f26e; // 0x26e
        };
    };

    u32 f270; // 0x270
};

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c6510(Unk6c6510Obj *obj) {
    Unk6c6510Mtl *mtl = (Unk6c6510Mtl *)Unk_0066a6b0(obj->f1f4);
    char a = (obj->f9c & 0xffffff) != 0;

    if ((obj->f270 & 0x2000) != 0) {
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 1, 0);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 1, 1);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 1, 3);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 1, 4);
    } else if ((obj->f40 & 0xf) == 0) {
        g_d3dCoreGrab_6c6130.FUN_00523ee0(a, 0, 0);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(!mtl->b1, 0, 1);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(!mtl->b3, !mtl->b3, 3);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(mtl->b5 != 0, mtl->b5 != 0, 4);
    } else if ((obj->f26e & 1) != 0) {
        g_d3dCoreGrab_6c6130.FUN_00523ee0(a, 1, 0);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 0, 1);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 1, 3);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(1, 1, 4);
    } else {
        g_d3dCoreGrab_6c6130.FUN_00523ee0(a, 1, 0);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(!mtl->b1, 0, 1);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(!mtl->b3, 1, 3);
        g_d3dCoreGrab_6c6130.FUN_00523ee0(mtl->b5 != 0, 1, 4);
    }
    if (g_unk00920825 != 0) {
        u32 f = obj->f270;
        if ((f & 0x100000) != 0) {
            PCDeviceSetRenderState(0x34, 0);
            return;
        }
        i32 v = (i32)(obj->f130 / 100.0 * 15.0 + 0.5);
        u32 ref = 0;
        if (v > 0xf) {
            v = 0xf;
        }
        ref |= v;
        if (obj->f1b4 > 0.0f) {
            if (obj->f1b4 > 0.6666667f) {
                ref |= 0x30;
            } else if (obj->f1b4 > 1.0f / 3.0f) {
                ref |= 0x20;
            } else {
                ref |= 0x10;
            }
        }
        if ((obj->f26c & 0x84001000) != 0 || (f & 0x10000) != 0 || (f & 4) != 0) {
            ref |= 0x40;
        }
        if ((f & 0x100) != 0) {
            ref |= 0x80;
        }
        PCDeviceSetRenderState(0x34, 1);
        PCDeviceSetRenderState(0xb9, 0);
        PCDeviceSetRenderState(0x38, 8);
        PCDeviceSetRenderState(0x37, 3);
        PCDeviceSetRenderState(0x35, 1);
        PCDeviceSetRenderState(0x36, 1);
        PCDeviceSetRenderState(0x39, ref);
        PCDeviceSetRenderState(0x3a, -1);
        PCDeviceSetRenderState(0x3b, -1);
    } else {
        PCDeviceSetRenderState(0x34, 0);
        if ((obj->f270 & 0x100) != 0) {
            g_d3dCoreGrab_6c6130.FUN_00523ee0(0, 0, 0);
        } else {
            g_d3dCoreGrab_6c6130.FUN_00523ee0(0, 1, 0);
        }
    }
}

extern nuvec4_s g_unk009732e0;
extern nuvec4_s g_unk009732f0;

void FUN_006c67c0(i32 *reversed) {
    g_unk029dde88 = *reversed;
    if (g_unk029ddcd0 != 0) {
        switch ((((Unklb1x006efb70Mtl *)g_unk029ddcd0)->attribs >> 12) & 3) {
            case 1:
                if (g_unk029dde88 != 0) {
                    PCDeviceSetRenderState(0x16, 3);
                } else {
                    PCDeviceSetRenderState(0x16, 2);
                }
                break;
            case 0:
                if (g_unk029dde88 != 0) {
                    PCDeviceSetRenderState(0x16, 2);
                } else {
                    PCDeviceSetRenderState(0x16, 3);
                }
                break;
        }
        NuShaderManagerSetfv(0x4a, g_unk029dde88 == 1 ? &g_unk009732f0 : &g_unk009732e0);
    }
}

struct PS {
    u32 d[9];
};

struct MtlView {
    union {
        u16 flags;

        struct {
            i16 in_use : 1;
            i16 flag_02 : 1;
            i16 flag_04 : 1;
            i16 flag_08 : 1;
            i16 sort_layer : 8;
        };
    };

    u16 unknown_002;
    PS print_stream;
    u32 r28, r2c;
    MtlView *next;
    u32 r34, r38;
    void *display_list;
    char pad[0x2c4 - 0x40];
};

void fun_lb1x00601630(MtlView *material, MtlView *source) {
    u16 in_use = material->in_use;
    u16 flag_02 = material->flag_02;
    u16 flag_04 = material->flag_04;
    u16 flag_08 = material->flag_08;
    u16 sort_layer = material->sort_layer;
    u16 unknown_002 = material->unknown_002;
    PS print_stream = material->print_stream;
    u32 r28 = material->r28;
    u32 r2c = material->r2c;
    MtlView *next = material->next;
    u32 r34 = material->r34;
    u32 r38 = material->r38;
    void *display_list = material->display_list;
    *material = *source;
    material->in_use = in_use;
    material->flag_02 = flag_02;
    material->flag_04 = flag_04;
    material->flag_08 = flag_08;
    material->sort_layer = sort_layer;
    material->unknown_002 = unknown_002;
    material->print_stream = print_stream;
    material->r28 = r28;
    material->r2c = r2c;
    material->next = next;
    material->r34 = r34;
    material->r38 = r38;
    material->display_list = display_list;
}

void Unk_006c6970(void) {
}

i32 NuLgtSeed = 12345;

void Unk_006c6980(void) {
}

void Unk_006c6990(void) {
}

void Unk_006c69a0(void) {
}

void Unk_006c69b0(void) {
}

void Unk_006c69c0(void) {
}

void Unk_006c69d0(void) {
}

void Unk_006c69e0(void) {
}

void Unk_006c69f0(void) {
}

i32 NuLgtRand(void) {
    NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff;
    return NuLgtSeed;
}

extern f32 g_unk029963e0;
extern f32 g_unk00b09700;

typedef struct nuvec_s_6c6a20 { // size 0xc
    f32 x;                      // 0x0
    f32 y;                      // 0x4
    f32 z;                      // 0x8
} NUVEC_6c6a20;

typedef struct NUVEC4_6c6a20 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC_6c6a20 xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_6c6a20;

typedef struct numtx_s_6c6a20 { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC_6c6a20 translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4_6c6a20 rows[4];
    }; // 0x00
} NUMTX_6c6a20;

static void NuRndrStateSetFogEnabled(u32 enabled) {
    render_state.fog_state_word = enabled;
    ++render_state.global_id;
    ++render_state.fog_id;
    render_state.fog_packet_cache = NULL;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuLightFogX(f32 near_distance, f32 far_distance, u32 colour, f32, f32, i32, f32 density) {
    NuRndrStateSetFogEnabled(1);
    NuRndrStateSetFogState(near_distance, far_distance, colour, density);
}

void Unk_006c6a90(void) {
}

typedef struct nuvec_s_6c6aa0 { // size 0xc
    f32 x;                      // 0x0
    f32 y;                      // 0x4
    f32 z;                      // 0x8
} NUVEC_6c6aa0;

typedef struct nulgtlaser_s { // size 0x38
    NUVEC_6c6aa0 start;       // 0x00
    NUVEC_6c6aa0 end;         // 0x0c
    f32 width;                // 0x18
    f32 segment_length;       // 0x1c
    f32 width_wobble;         // 0x20
    f32 end_width_ratio;      // 0x24
    f32 length;               // 0x28
    u8 type;                  // 0x2c
    u8 arc;                   // 0x2d
    u8 padding[2];            // 0x2e
    i32 colour;               // 0x30
    i32 seed;                 // 0x34
} NULGTLASER;

extern i32 NuLgtLaserCnt;
extern NULGTLASER NuLgtLaserData[64];
extern i32 NuLgtArcLaserCnt;
extern i32 NuLgtArcLaserFrame;

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble, NUVEC_6c6aa0 *start, NUVEC_6c6aa0 *delta, u32 colour,
                           f32 end_width, f32 length) {
    i32 i;
    if (NuLgtLaserCnt >= 64) {
        return;
    }

    NuLgtLaserData[NuLgtLaserCnt].arc = 0;
    NuLgtLaserData[NuLgtLaserCnt].type = (u8)type;
    NuLgtLaserData[NuLgtLaserCnt].width = width;
    NuLgtLaserData[NuLgtLaserCnt].width_wobble = width_wobble;
    NuLgtLaserData[NuLgtLaserCnt].segment_length = segment_length;
    NuLgtLaserData[NuLgtLaserCnt].end_width_ratio = end_width / width;
    NuLgtLaserData[NuLgtLaserCnt].length = length;
    NuLgtLaserData[NuLgtLaserCnt].start = *start;
    NuLgtLaserData[NuLgtLaserCnt].end.x = delta->x + start->x;
    NuLgtLaserData[NuLgtLaserCnt].end.y = delta->y + start->y;
    NuLgtLaserData[NuLgtLaserCnt].end.z = delta->z + start->z;
    NuLgtLaserData[NuLgtLaserCnt].colour = colour;

    if ((NuLgtArcLaserFrame & 1) == 0 || NuLgtLaserData[NuLgtArcLaserCnt].seed == 0) {
        NuLgtLaserData[NuLgtLaserCnt].seed = NU_LGT_RAND();
    }
    for (i = 0; i < 6; ++i) {
        NU_LGT_RAND();
    }
    ++NuLgtLaserCnt;
}

void Unk_006c6bc0(void) {
}

void Unk_006c6bd0(void) {
}

void Unk_006c6be0(f32 a, f32 b) {
    g_unk00b09700 = a;
    g_unk029963e0 = b;
}

extern i32 NuLgtStateEnabled;
extern i32 g_unk029ddea8;

void Unk_006c6c00(void) {
    g_unk029ddea8 = 0;
    NuLgtStateEnabled = 0;
}

typedef struct nulgtarcmaterial_s { // size 0x14
    NUMTL *material;                // 0x00
    f32 u0;                         // 0x04
    f32 v0;                         // 0x08
    f32 u1;                         // 0x0c
    f32 v1;                         // 0x10
} NULGTARCMATERIAL;

NULGTARCMATERIAL NuLgtArcMtl[4] = {0};

struct StartupMtl {
    char pad0[0x40];
    u32 word;
    u32 word2;
    char pad48[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    char pad60[0x70 - 0x60];
    f32 opacity;
    u16 tex_id;
    u16 sort_priority;
};

extern "C" NUMTL *NuMtlCreate(i32 count);
extern StartupMtl *PCStartupMaterial1;
extern StartupMtl *PCStartupMaterial2;

// from lb1 nu2api/nu3d/numtl_unk.cpp
void NuRndrInitStartupMaterials(void) {
    PCStartupMaterial1 = (StartupMtl *)NuMtlCreate(1);
    PCStartupMaterial1->diffuse_b = PCStartupMaterial1->diffuse_g = PCStartupMaterial1->diffuse_r = 1.0f;
    PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x1000u) | 0x2000u;
    PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x8000u) | 0x4000u;
    PCStartupMaterial1->opacity = 0.999f;
    PCStartupMaterial1->word = (PCStartupMaterial1->word & 0xfffffff1u) | 1u;
    PCStartupMaterial1->word2 = (PCStartupMaterial1->word2 & ~2u) | 1u;
    PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x200u) | 0x100u;
    PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x800u) | 0x400u;
    PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x10000u) | 0x20000u;
    PCStartupMaterial1->tex_id = 0;
    PCStartupMaterial1->sort_priority = 0x100;
    NuMtlUpdate((NUMTL *)PCStartupMaterial1);

    PCStartupMaterial2 = (StartupMtl *)NuMtlCreate(1);
    PCStartupMaterial2->diffuse_b = PCStartupMaterial2->diffuse_g = PCStartupMaterial2->diffuse_r = 1.0f;
    PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x1000u) | 0x2000u;
    PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x8000u) | 0x4000u;
    PCStartupMaterial2->opacity = 0.999f;
    PCStartupMaterial2->word = (PCStartupMaterial2->word & 0xfffffff2u) | 2u;
    PCStartupMaterial2->word2 = (PCStartupMaterial2->word2 & ~2u) | 1u;
    PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x200u) | 0x100u;
    PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x800u) | 0x400u;
    PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x10000u) | 0x20000u;
    PCStartupMaterial2->tex_id = 0;
    PCStartupMaterial2->sort_priority = 0x100;
    NuMtlUpdate((NUMTL *)PCStartupMaterial2);
}

void NuLgtSetArcMatEx(i32 type, NUMTL *material, f32 u0, f32 v0, f32 u1, f32 v1) {
    if (type >= 4) {
        return;
    }
    NuLgtArcMtl[type].material = material;
    NuLgtArcMtl[type].u0 = u0;
    NuLgtArcMtl[type].v0 = v0;
    NuLgtArcMtl[type].u1 = u1;
    NuLgtArcMtl[type].v1 = v1;
}

extern "C" i32 Unk_006c6fc0(void) {
    return 0;
}

struct NUGSCN_s;
struct nugscn_s;
void NuGScnRndr(NUGSCN_s *scene);

void FUN_006c6fd0(nugscn_s *scene) {
    NuGScnRndr((NUGSCN_s *)scene);
}

void Unk_006c6fe0(void) {
}

void Unk_006c6ff0(void) {
}

struct PCGraphicsBufferList {
    u16 count;
    void **items;
};

struct PCGraphicsData {
    PCGraphicsBufferList vertex_buffers;
    PCGraphicsBufferList index_buffers;
    PCGraphicsBufferList textures;
};

struct PCSceneTexture {
    char pad0[0x2c];
    u32 flags; // 0x2c
    char pad30[0x44 - 0x30];
    u32 size; // 0x44
};

struct PCSceneTextures {
    char pad0[4];
    u32 count;                // 0x04
    PCSceneTexture **entries; // 0x08
};

struct PCTextureHeader {
    i32 width;
    i32 pad4[4];
    u32 size; // 0x14
};

extern "C" void PCDeviceUnk005294a0(u32 data, u32 size, void **resource);
extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource);
void FUN_006bd460(PCSceneTexture *info, void *tex, u32 size, void **out);
extern i32 g_unk009207e4;
extern i32 g_unk00973338;
extern "C" void NudxFw_D3DBeginCriticalSection(void);
extern "C" void NudxFw_D3DEndCriticalSection(void);
extern PCGraphicsData g_pcSceneBuffers;
extern u32 *g_unk029ddec4;
extern u32 *g_unk029ddec8;
extern u32 *g_unk029ddecc;

void Unk_006baba0(char *path);

// Uploads the textures and the vertex and index buffers of a scene file. Each part has a scope of its
// own: their locals share one stack slot.
i32 FUN_006c7000(u32 *buf, u32 end, i32 file, char *path, void *scene) {
    i32 total = 0;
    i32 end_bytes;
    i32 bytes;
    if (g_unk029ddec4 == 0) {
        g_unk029ddec4 = (u32 *)NuAlloc(g_unk00973338, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nugscn_dlist.cpp", 0x49);
        g_unk029ddecc = (u32 *)((u32)g_unk029ddec4 + g_unk00973338);
    }
    g_unk029ddec8 = g_unk029ddec4;
    memset(&g_pcSceneBuffers, 0, sizeof(g_pcSceneBuffers));
    bytes = NuFileRead(file, &total, 4);
    if (scene != NULL) {
        PCSceneTextures *list = (PCSceneTextures *)scene;
        g_pcSceneBuffers.textures.count = list->count;
        g_pcSceneBuffers.textures.items = (void **)g_unk029ddec8;
        g_unk029ddec8 += list->count;
        memset(g_pcSceneBuffers.textures.items, 0, list->count * 4);
        for (u32 i = 0; i != list->count; i++) {
            PCSceneTexture *texture = list->entries[i];
            u32 data = (u32)g_unk029ddec8;
            g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 + texture->size);
            bytes += NuFileRead(file, (void *)data, texture->size);
            if (texture->flags & 8) {
                g_pcSceneBuffers.textures.items[i] = NULL;
                NudxFw_D3DBeginCriticalSection();
                PCDeviceUnk005294a0(data, texture->size, &g_pcSceneBuffers.textures.items[i]);
                NudxFw_D3DEndCriticalSection();
                i += 5;
            } else {
                g_pcSceneBuffers.textures.items[i] = NULL;
                FUN_006bd460(texture, (void *)data, texture->size, &g_pcSceneBuffers.textures.items[i]);
            }
            g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 - texture->size);
        }
    } else {
        bytes += NuFileRead(file, &g_pcSceneBuffers.textures.count, 2);
        g_pcSceneBuffers.textures.items = (void **)g_unk029ddec8;
        g_unk029ddec8 += g_pcSceneBuffers.textures.count;
        if (g_unk029ddec8 >= g_unk029ddecc) {
            Unk_006baba0(path);
            goto error;
        }
        memset(g_pcSceneBuffers.textures.items, 0, g_pcSceneBuffers.textures.count * 4);
        for (u32 i = 0; i != g_pcSceneBuffers.textures.count; i++) {
            PCTextureHeader header;
            bytes += NuFileRead(file, &header, sizeof(header));
            if (header.size == 0) {
                g_pcSceneBuffers.textures.items[i] = NULL;
                if (header.width < 0) {
                    g_pcSceneBuffers.textures.items[i + 1] = NULL;
                    g_pcSceneBuffers.textures.items[i + 2] = NULL;
                    g_pcSceneBuffers.textures.items[i + 3] = NULL;
                    g_pcSceneBuffers.textures.items[i + 4] = NULL;
                    g_pcSceneBuffers.textures.items[i + 5] = NULL;
                    i += 5;
                }
            } else if (header.width == 0) {
                NuPtlDmaSlotsExhausted006e40e0();
                g_pcSceneBuffers.textures.items[i] = NULL;
            } else {
                u32 data = (u32)g_unk029ddec8;
                g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 + header.size);
                if (g_unk029ddec8 >= g_unk029ddecc) {
                    Unk_006baba0(path);
                    goto error;
                }
                bytes += NuFileRead(file, (void *)data, header.size);
                if (header.width < 0) {
                    header.width = -header.width;
                    NudxFw_D3DBeginCriticalSection();
                    PCDeviceUnk005294a0(data, header.size, &g_pcSceneBuffers.textures.items[i]);
                    NudxFw_D3DEndCriticalSection();
                    g_pcSceneBuffers.textures.items[i + 1] = NULL;
                    g_pcSceneBuffers.textures.items[i + 2] = NULL;
                    g_pcSceneBuffers.textures.items[i + 3] = NULL;
                    g_pcSceneBuffers.textures.items[i + 4] = NULL;
                    g_pcSceneBuffers.textures.items[i + 5] = NULL;
                    i += 5;
                } else {
                    u32 skip = 0;
                    if (g_unk009207e4 == 0) {
                        skip = 1;
                    }
                    g_pcSceneBuffers.textures.items[i] = NULL;
                    NudxFw_D3DBeginCriticalSection();
                    PCDeviceCreateTextureFromMemoryEx((void *)data, header.size, -3, -3, -1, 0, 0, 1, -1, (skip & 0x1f) << 26 | 5, 0, 0, 0,
                                                      &g_pcSceneBuffers.textures.items[i]);
                    NudxFw_D3DEndCriticalSection();
                    if (g_pcSceneBuffers.textures.items[i] == NULL) {
                        Unk_006baba0(path);
                        goto error;
                    }
                }
                g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 - header.size);
            }
        }
    }
    {
        void *locked = NULL;
        bytes += NuFileRead(file, &g_pcSceneBuffers.vertex_buffers.count, 2);
        g_pcSceneBuffers.vertex_buffers.items = (void **)g_unk029ddec8;
        g_unk029ddec8 += g_pcSceneBuffers.vertex_buffers.count;
        if (g_unk029ddec8 >= g_unk029ddecc) {
            Unk_006baba0(path);
            goto error;
        }
        for (u32 i = 0; i != g_pcSceneBuffers.vertex_buffers.count; i++) {
            u32 size = 0;
            bytes += NuFileRead(file, &size, 4);
            if (size == 0) {
                NuPtlDmaSlotsExhausted006e40e0();
                g_pcSceneBuffers.vertex_buffers.items[i] = NULL;
            } else {
                u32 data = (u32)g_unk029ddec8;
                g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 + size);
                if (g_unk029ddec8 >= g_unk029ddecc) {
                    Unk_006baba0(path);
                    goto error;
                }
                bytes += NuFileRead(file, (void *)data, size);
                NudxFw_D3DBeginCriticalSection();
                PCDeviceCreateVertexBuffer(size, 0, 0, 1, &g_pcSceneBuffers.vertex_buffers.items[i]);
                ((IDirect3DVertexBuffer9 *)g_pcSceneBuffers.vertex_buffers.items[i])->Lock(0, 0, &locked, 0);
                memcpy(locked, (void *)data, size);
                ((IDirect3DVertexBuffer9 *)g_pcSceneBuffers.vertex_buffers.items[i])->Unlock();
                NudxFw_D3DEndCriticalSection();
                g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 - size);
            }
        }
    }
    {
        void *locked = NULL;
        bytes += NuFileRead(file, &g_pcSceneBuffers.index_buffers.count, 2);
        g_pcSceneBuffers.index_buffers.items = (void **)g_unk029ddec8;
        g_unk029ddec8 += g_pcSceneBuffers.index_buffers.count;
        if (g_unk029ddec8 >= g_unk029ddecc) {
            Unk_006baba0(path);
            goto error;
        }
        for (u32 i = 0; i != g_pcSceneBuffers.index_buffers.count; i++) {
            u32 size = 0;
            bytes += NuFileRead(file, &size, 4);
            if (size == 0) {
                NuPtlDmaSlotsExhausted006e40e0();
                g_pcSceneBuffers.index_buffers.items[i] = NULL;
            } else {
                u32 data = (u32)g_unk029ddec8;
                g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 + size);
                if (g_unk029ddec8 >= g_unk029ddecc) {
                    Unk_006baba0(path);
                    goto error;
                }
                bytes += NuFileRead(file, (void *)data, size);
                NudxFw_D3DBeginCriticalSection();
                PCDeviceCreateIndexBuffer(size, 0, 0x65, 1, &g_pcSceneBuffers.index_buffers.items[i], 0);
                ((IDirect3DIndexBuffer9 *)g_pcSceneBuffers.index_buffers.items[i])->Lock(0, 0, &locked, 0);
                memcpy(locked, (void *)data, size);
                ((IDirect3DIndexBuffer9 *)g_pcSceneBuffers.index_buffers.items[i])->Unlock();
                NudxFw_D3DEndCriticalSection();
                g_unk029ddec8 = (u32 *)((u32)g_unk029ddec8 - size);
            }
        }
    }
    end_bytes = total + 4;
    if (bytes < end_bytes) {
        for (i32 i = 0; i != end_bytes - bytes; i++) {
            char pad;
            NuFileRead(file, &pad, 1);
        }
    }
    return end_bytes;
error:
    return -1;
}

i32 NuInitItemLinks(Unk006c7690Obj *obj, u32 *unused0, u32 unused1, char *unused2) {
    u32 i;
    for (i = 0; i != obj->count; ++i) {
        obj->items[i]->f7c = g_unk_00b10d3c[i];
        obj->items[i]->f74 = 0;
        obj->items[i]->f78 = 0;
    }
    return 1;
}

struct Unk006c77b0Item {
    u8 type;
    void *next;
    char pad8[8];
};

struct Unk006c77b0PacketB0 {
    i32 kind;
    i32 texture_id;
    i32 extra_texture_ids[3];
};

struct Unk006c77b0PacketAE {
    i32 texture_ids[3];
};

struct Unk006f0cd0Arr {
    i32 pad0;
    i32 count;
    Unk006c77b0Item *items;
};

struct Unk006c77b0Obj {
    char pad0[0x110];
    Unk006f0cd0Arr *arr;
};

i32 FUN_00707960(void *a, i32 b);
i32 FUN_00707770(void *a, i32 b);

void FUN_006c76e0(Unk006c77b0Obj *scene) {
    i32 i;
    i32 j;
    if (scene->arr == 0) {
        return;
    }
    for (i = 0; i < scene->arr->count; ++i) {
        if (scene->arr->items[i].type == 0xb0) {
            Unk006c77b0PacketB0 *packet = (Unk006c77b0PacketB0 *)scene->arr->items[i].next;
            if (packet->kind == 2 || packet->kind == 4) {
                for (j = 0; j < 3; ++j) {
                    packet->extra_texture_ids[j] = FUN_00707770(scene, packet->extra_texture_ids[j]);
                }
            }
            packet->texture_id = FUN_00707770(scene, packet->texture_id);
        } else if (scene->arr->items[i].type == 0xae || scene->arr->items[i].type == 0xaf) {
            Unk006c77b0PacketAE *packet = (Unk006c77b0PacketAE *)scene->arr->items[i].next;
            if (packet != 0) {
                for (j = 0; j < 3; ++j) {
                    packet->texture_ids[j] = FUN_00707770(scene, packet->texture_ids[j]);
                }
            }
        }
    }
}

void Unk_006c77b0(Unk006c77b0Obj *scene) {
    i32 i;
    i32 j;
    if (scene->arr == 0) {
        return;
    }
    for (i = 0; i < scene->arr->count; ++i) {
        if (scene->arr->items[i].type == 0xb0) {
            Unk006c77b0PacketB0 *packet = (Unk006c77b0PacketB0 *)scene->arr->items[i].next;
            if (packet->kind == 2 || packet->kind == 4) {
                for (j = 0; j < 3; ++j) {
                    packet->extra_texture_ids[j] = FUN_00707960(scene, packet->extra_texture_ids[j]);
                }
            }
            packet->texture_id = FUN_00707960(scene, packet->texture_id);
        } else if (scene->arr->items[i].type == 0xae || scene->arr->items[i].type == 0xaf) {
            Unk006c77b0PacketAE *packet = (Unk006c77b0PacketAE *)scene->arr->items[i].next;
            if (packet != 0) {
                for (j = 0; j < 3; ++j) {
                    packet->texture_ids[j] = FUN_00707960(scene, packet->texture_ids[j]);
                }
            }
        }
    }
}

struct Unk006c7880Geom {
    char pad0[8];
    u16 vertex_count;
    char pad1[0x0e];
    u32 vertex_stride;
    u32 padg1c;
    void **index_buffer;
    void **vertex_buffer;
    u32 vertex_format;
    u32 *remap;
    void *dynamic_buffer;
};

struct Unk006c7880Stream {
    char pad0[8];
    void *vertex_buffer;
};

struct Unk006c7880Native {
    u16 vertex_buffer_count;
    char pad2[2];
    void **vertex_buffers;
    u16 index_buffer_count;
    char pad6[2];
    void **index_buffers;
    Unk006c7880Geom **geometries;
    u32 geometry_count;
    Unk006c7880Stream **streams;
    u32 stream_count;
};

struct Unk006c7880Scene {
    char pad0[0xc];
    void **materials;
    i32 material_count;
    char pad10[0x58];
    i32 max_portals;
    char pad70[0x160];
    Unk006c7880Native *native;
};

extern u16 g_unkb10d28;
extern void **g_unkb10d2c;
extern u16 g_unkb10d30;
extern void **g_unkb10d34;

struct Unk6f0f50Arg;
extern Unk6f0f50Arg *g_unk029dded0[100];

void NuPortalMaxDepth(NUGSCN_s *scene, i32 depth);

void FUN_006c7880(Unk006c7880Scene *scene) {
    Unk006c7880Native *native = scene->native;
    u8 dynamic = 0;
    for (u32 i = 0; i != native->geometry_count; ++i) {
        Unk006c7880Geom *geometry = native->geometries[i];
        geometry->index_buffer = (void **)g_unkb10d34[(u32)geometry->index_buffer];
        geometry->vertex_buffer = (void **)g_unkb10d2c[(u32)geometry->vertex_buffer];
        if (geometry->vertex_format != 0 && (geometry->vertex_format & 0xf000) != 0) {
            for (u32 k = 0; k != (geometry->vertex_format & 0xfff); ++k) {
                u32 *slot = &geometry->remap[k];
                if (*slot != 0xffffffff) {
                    *slot = (u32)g_unkb10d2c[*slot];
                } else {
                    *slot = 0;
                }
            }
        } else if (geometry->vertex_format != 0) {
            dynamic = 1;
            NudxFw_D3DBeginCriticalSection();
            PCDeviceCreateVertexBuffer(geometry->vertex_stride * geometry->vertex_count, 0x208, 0, 0, &geometry->dynamic_buffer);
            NudxFw_D3DEndCriticalSection();
        }
    }
    if (dynamic != 0) {
        i32 r = 0;
        do {
            if (g_unk029dded0[r] == 0) {
                g_unk029dded0[r] = (Unk6f0f50Arg *)scene;
                break;
            }
            ++r;
        } while (r != 100);
    }
    for (u32 i = 0; i != (native->stream_count & ~0x80u); ++i) {
        Unk006c7880Stream *stream = native->streams[i];
        stream->vertex_buffer = g_unkb10d2c[(u32)stream->vertex_buffer];
    }
    native->vertex_buffer_count = g_unkb10d28;
    native->index_buffer_count = g_unkb10d30;
    memcpy(native->vertex_buffers, g_unkb10d2c, g_unkb10d28 * 4);
    memcpy(native->index_buffers, g_unkb10d34, g_unkb10d30 * 4);
    for (i32 m = 0; m < scene->material_count; ++m) {
        NuMtlUpdate((numtl_s *)scene->materials[m]);
    }
    NuPortalMaxDepth((NUGSCN_s *)scene, scene->max_portals);
}

struct Unk6c7a30Sub {
    u16 count0;
    u8 pad2[2];
    void **tex0;
    u16 count1;
    u8 pad6[2];
    void **tex1;
    struct Unk6c7a30Item **items;
    u32 item_count;
};

struct Unk6f0f50Cnt {
    i32 a;
    i32 b;
};

struct Unk6c7a30Item {
    u8 pad0[0x28];
    u32 flags;
    u8 pad2c[4];

    struct Unk6f0f50Com {
        struct Vt {
            void *p0, *p1;
            u32(__stdcall *Release)(Unk6f0f50Com *);
        } *vtbl;
    } *com;
};

struct Unk6f0f50Arg {
    u8 pad0[4];
    i32 count;
    u8 **textures;
    u8 **p0c;
    i32 count10;
    u8 pad14[0x1d0 - 0x14];
    Unk6c7a30Sub *sub;
};

void FUN_006c7a30(Unk6f0f50Arg *arg) {
    Unk6c7a30Sub *sub = arg->sub;
    u32 i;
    for (i = 0; i != sub->count0; i++) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceReleaseTexture(&sub->tex0[i]);
        NudxFw_D3DEndCriticalSection();
    }
    for (i = 0; i != sub->count1; i++) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceReleaseTexture(&sub->tex1[i]);
        NudxFw_D3DEndCriticalSection();
    }
    for (i = 0; i != (u32)arg->count; i++) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceReleaseTexture((void **)(arg->textures[i] + 0x7c));
        NudxFw_D3DEndCriticalSection();
    }
    u32 j;
    bool any = false;
    for (j = 0; j != sub->item_count; j++) {
        Unk6c7a30Item *it = sub->items[j];
        if (it->flags != 0 && (it->flags & 0xf000) == 0) {
            any = true;
            NudxFw_D3DBeginCriticalSection();
            it->com->vtbl->Release(it->com);
            NudxFw_D3DEndCriticalSection();
        }
    }
    if (any) {
        for (i32 k = 0; k != 100; k++) {
            if (g_unk029dded0[k] == arg) {
                g_unk029dded0[k] = 0;
                break;
            }
        }
    }
    char *base = (char *)*arg->p0c;
    for (i32 n = 0; n < arg->count10; n++) {
        u16 *q = (u16 *)(base + 0x1f4 + n * 0x2c4);
        for (i32 m = 2; m != 0; m--) {
            u16 v = *q;
            if ((i16)v > 0) {
                Unk6f0f50Cnt *c = (Unk6f0f50Cnt *)Unk_0066a6b0((i16)v);
                c->b--;
            }
            q++;
        }
    }
}

void Unk_006c7b90(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCRebaseNativeScene(NUGSCN *scene, u32 delta) {
    VARIPTR old_scene;
    i32 i;
    old_scene.void_ptr = scene;
    old_scene.addr -= delta;
    for (i = 0; i != 100; ++i) {
        if (PCRegisteredNativeScenes[i] == old_scene.void_ptr) {
            PCRegisteredNativeScenes[i] = scene;
            return;
        }
    }
}

extern "C" f32 NuPowFast(f32, f32);
extern "C" void PCDeviceSetGammaRamp(const void *ramp);

struct Unk006c7bd0Vtbl;

struct Unk006f10f0Buf {
    Unk006c7bd0Vtbl *vt;
};

struct Unk006c7bd0Vtbl {
    void *s0;
    void *s1;
    void(__stdcall *release)(Unk006f10f0Buf *);
};

struct Unk006c7bd0Geom {
    char pad0[8];
    u16 vertex_count;
    char pad1[0x0e];
    u32 vertex_stride;
    char pad2[0x0c];
    u32 vertex_format;
    char pad3[4];
    Unk006f10f0Buf *buf;
};

struct Unk006c7bd0Native {
    char pad0[0x10];
    Unk006c7bd0Geom **geometries;
    u32 geometry_count;
};

struct Unk006c7bd0Scene {
    char pad0[0x1d0];
    Unk006c7bd0Native *native_scene;
};

extern "C" void NuGScnReleaseDynamicBuffers(void) {
    i32 i;
    u32 j;
    for (i = 0; i != 100; ++i) {
        Unk006c7bd0Scene *scene = (Unk006c7bd0Scene *)PCRegisteredNativeScenes[i];
        if (scene != 0) {
            Unk006c7bd0Native *native = scene->native_scene;
            for (j = 0; j != native->geometry_count; ++j) {
                Unk006c7bd0Geom *geometry = native->geometries[j];
                if (geometry->vertex_format != 0 && (geometry->vertex_format & 0xf000) == 0) {
                    NudxFw_D3DBeginCriticalSection();
                    geometry->buf->vt->release(geometry->buf);
                    NudxFw_D3DEndCriticalSection();
                }
            }
        }
    }
}

extern "C" void NuGScnRestoreDynamicBuffers(void) {
    i32 i;
    u32 j;
    for (i = 0; i != 100; ++i) {
        Unk006c7bd0Scene *scene = (Unk006c7bd0Scene *)PCRegisteredNativeScenes[i];
        if (scene != 0) {
            Unk006c7bd0Native *native = scene->native_scene;
            for (j = 0; j != native->geometry_count; ++j) {
                Unk006c7bd0Geom *geometry = native->geometries[j];
                if (geometry->vertex_format != 0 && (geometry->vertex_format & 0xf000) == 0) {
                    NudxFw_D3DBeginCriticalSection();
                    PCDeviceCreateVertexBuffer(geometry->vertex_stride * geometry->vertex_count, 0x208, 0, 0, (void **)&geometry->buf);
                    NudxFw_D3DEndCriticalSection();
                }
            }
        }
    }
}

void Unk_006c7cc0(void) {
}

void Unk_006c7cd0(void) {
}

void Unk_006c7ce0(void) {
}

void Unk_006c7cf0(void) {
}

void Unk_006c7d00(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCSetGammaRamp(f32 gamma) {
    u16 ramp[3][256];
    for (i32 i = 0; i < 256; ++i) {
        i32 value = i * gamma * 255.0;
        i32 entry = 0;
        if (value > 0x7fff) {
            value -= 0x7fff;
            entry = 1;
            if (value > 0x7fff) {
                value = 0x7fff;
            }
        }
        entry = entry * -0x8000 | value;
        ramp[0][i] = entry;
        ramp[1][i] = entry;
        ramp[2][i] = entry;
    }
    PCDeviceSetGammaRamp(ramp);
}

void Unk_006c7dc0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCApplyGammaTable(u8 *colour, const u8 *table, i32 offset) {
    i32 r;
    i32 g;
    i32 b;
    if (colour[0] == 0 && colour[1] == 0 && colour[2] == 0) {
        b = g = r = table[0];
    } else {
        r = table[colour[0]] + offset;
        g = table[colour[1]] + offset;
        b = table[colour[2]] + offset;
    }
    if (r > 255) {
        r = 255;
    }
    if (g > 255) {
        g = 255;
    }
    if (b > 255) {
        b = 255;
    }
    if (r < 0) {
        r = 0;
    }
    if (g < 0) {
        g = 0;
    }
    if (b < 0) {
        b = 0;
    }
    colour[0] = r;
    colour[1] = g;
    colour[2] = b;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCBuildGammaTable(f32 exponent, f32 scale, u8 *table) {
    f32 factor = scale * 255.0f / NuPowFast(255.0f, exponent);
    for (i32 i = 0; i < 256; i++) {
        f32 value = NuPowFast(i, exponent) * factor;
        if (value > 255.0f) {
            value = 255.0f;
        }
        table[i] = value;
    }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *, struct numtx_s *, i32, i16 *, struct numtx_s *, DWA_WEIGHT_BLOCK **, i32);

void NuHGobjEval(NUHGOBJ_EVAL *, i32, void *, numtx_s *);

// TCS layout, from saga-pc externals.h
typedef struct D3DXVECTOR3 D3DXVECTOR3;

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

extern "C" void NuMtxInv(numtx_s *m, numtx_s *m0);

D3DXMATRIX *__stdcall D3DXMatrixLookAtLH(D3DXMATRIX *, const D3DXVECTOR3 *, const D3DXVECTOR3 *, const D3DXVECTOR3 *);

void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
extern "C" void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern void (**CurrentItemTable)(void *);

void NuDisplayListExecute(void *item, void (**handlers)(void *));
void FUN_006c2160(void);
void FUN_00708870(int a, int b);
void FUN_00709d80(void);
void FUN_006f9020(void);
extern "C" i32 NuThreadCreateCriticalSection(void);
extern int g_unk029f3c70;
extern int g_unk029f4118;
extern int g_unk029f4184;
extern int g_unk029f4250;
extern void *g_unk029f4138;
extern char g_unk029f416c[];
extern unsigned int g_unk029f40e8;
extern int g_unk029f40f0;

struct Unk006f16d0Cursor;
extern int g_unk029f2300;
extern int g_unk029f424c;

void FUN_006c7f20(int a, int b) {
    FUN_006c2160();
    g_unk029f3c70 = 0;
    g_unk029f4118 = 0;
    g_unk029f4184 = 0;
    g_unk029f4250 = 0;
    g_unk029f4138 = g_unk029f416c;
    FUN_00708870(a, b);
    g_unk029f40e8 |= 0x10;
    g_unk029f40f0 = 0;
    NuDisplayListStreamCursor = (DLVertexGroupCursor *)g_unk00b05f3c;
    g_unk029f2300 = g_unk029ddbe0;
    FUN_00709d80();
    FUN_006f9020();
    g_unk029f424c = NuThreadCreateCriticalSection();
}

void NuDisplayListDrawItems(void *items) {
    NuDisplayListExecute(items, CurrentItemTable);
}

struct Unk006c7fc0SortPri {
    u32 f0;
    void *items;
    char pad8[0x1c];
};

struct Unk006c7fc0List {
    char pad0[0x60];
    i32 sort_count;
    Unk006c7fc0SortPri *sort_pris;
};

void NuDisplayListDrawSortPris(Unk006c7fc0List *display) {
    for (i32 i = 0; i < display->sort_count; ++i) {
        NuDisplayListExecute(display->sort_pris[i].items, CurrentItemTable);
    }
}

struct Unk006f1520Data {
    i32 type;
    i32 lightmap;
    i32 id0;
    i32 id1;
    i32 id2;
    f32 uv[4];
};

struct Unk006f1520Cmd {
    u8 op;
    char pad1[3];
    Unk006f1520Data *data;
};

i32 _DisplayListDebugPS(Unk006f1520Cmd *cmd, char *out) {
    if (cmd->op == 0xb0) {
        Unk006f1520Data *data = cmd->data;
        if (data->type == 1 || data->type == 3) {
            sprintf(out, "LIGHTMAP (%d - %.2f %.2f %.2f %.2f) ", data->lightmap, data->uv[0], data->uv[1], data->uv[2], data->uv[3]);
        } else if (data->type == 2 || data->type == 4) {
            sprintf(out, "LIGHTMAP (%d %d %d - %.2f %.2f %.2f %.2f) ", data->id0, data->id1, data->id2, data->uv[0], data->uv[1],
                    data->uv[2], data->uv[3]);
            return 0;
        } else {
            sprintf(out, "LIGHTMAP (unknown ) ");
            return 0;
        }
    }
    return 0;
}

extern "C" void NuDisplayListAddCmd87(void *state) {
    u8 *ptr = (u8 *)state;
    ptr[0] = 0x87;
    *(u32 *)(ptr + 4) = 0;
    ptr[1] = 0;
}

extern "C" void NuDisplayListAddCmd87b(void *state) {
    u8 *ptr = (u8 *)state;
    ptr[0] = 0x87;
    *(u32 *)(ptr + 4) = 0;
    ptr[1] = 0;
}

extern "C" void NuDisplayListAddMaterialState(void *state, u32 value) {
    u8 *ptr = (u8 *)state;
    ptr[0] = 0x80;
    *(u32 *)(ptr + 4) = value;
    ptr[1] = 3;
}

struct NuDisplaySceneEntry {
    u8 cmd;
    u8 pad[15];
};

struct NuDisplayScene {
    u32 pad0;
    i32 count;                // 0x04
    NuDisplaySceneEntry *ent; // 0x08
};

struct Unk006f16d0Cmd {
    u8 pad0[4];
    u8 *next; // 0x04
};

struct Unk006c81b0Item {
    u8 pad0[0x14];
    Unk006f16d0Cmd *first; // 0x14
    u8 *tail_next;         // 0x18
    u8 pad1[0x24 - 0x1c];
    u8 *start; // 0x24
};

struct Unk006f16d0Cursor {
    u8 *p;
};

struct Unk006c8130List {
    u8 pad0[0x14];
    Unk006f16d0Cmd *mtl_last; // 0x14
    u8 *dynamic_geometry;     // 0x18
};

extern "C" void NuDisplayListAddCmd87c(void *state) {
    u8 *ptr = (u8 *)state;
    ptr[0] = 0x87;
    *(u32 *)(ptr + 4) = 0;
    ptr[1] = 0;
}

extern "C" void NuDisplayListAddCmd87d(void *state) {
    u8 *ptr = (u8 *)state;
    ptr[0] = 0x87;
    *(u32 *)(ptr + 4) = 0;
    ptr[1] = 0;
}

void Unk_006c8120(void) {
}

Unk006f16d0Cursor *NuDisplayListLinkItem(Unk006c8130List *list, u8 type, void *target) {
    Unk006f16d0Cursor *cursor;
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 0xf) & ~0xfU);
    cursor = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    list->mtl_last->next = cursor->p;
    cursor->p[0] = type;
    cursor->p[1] = 3;
    if (target != 0) {
        *(void **)(cursor->p + 4) = target;
    } else {
        *(u8 **)(cursor->p + 4) = cursor->p + 0x20;
    }
    cursor->p[0x10] = 0x8d;
    cursor->p[0x11] = 1;
    *(u8 **)(cursor->p + 0x14) = list->dynamic_geometry + 0x10;
    list->mtl_last = (Unk006f16d0Cmd *)(cursor->p + 0x10);
    cursor->p += 0x20;
    return target != 0 ? 0 : cursor;
}

void NuDisplayListLinkItems(Unk006c81b0Item *item, i32 count) {
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15);
    Unk006f16d0Cursor *c = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    item->first->next = c->p;
    item->start = c->p;
    c->p += count << 4;
    c->p[0] = 0x8d;
    c->p[1] = 1;
    *(u8 **)(c->p + 4) = item->tail_next + 0x10;
    item->first = (Unk006f16d0Cmd *)c->p;
    c->p += 0x10;
}

struct DLMtx {
    f32 m[16];
};

struct DLVec {
    f32 x, y, z;
};

struct DLVari {
    DLMtx *p;
};

NUMTX *NuCameraGetScissorMtx(void);
extern "C" void NuMtxSetScale(numtx_s *m, nuvec_s *s);

void NuMtxSetTranslation(DLMtx *m, DLVec *v);

// The original's 0x6e4320 (annotated in pc/nutex_pc.cpp, where its address
// lies): a static of the TU this caller came from, so it takes its arguments
// in ecx/eax. A second copy here gives the call below that convention.
static void PCSpecialTransposeMatrix(DLMtx *out, DLMtx *matrix) {
    f32 saved;
    out->m[0] = matrix->m[0];
    saved = matrix->m[1];
    out->m[1] = matrix->m[4];
    out->m[4] = saved;
    saved = matrix->m[2];
    out->m[2] = matrix->m[8];
    out->m[8] = saved;
    saved = matrix->m[3];
    out->m[3] = matrix->m[12];
    out->m[12] = saved;
    out->m[5] = matrix->m[5];
    saved = matrix->m[6];
    out->m[6] = matrix->m[9];
    out->m[9] = saved;
    saved = matrix->m[7];
    out->m[7] = matrix->m[13];
    out->m[13] = saved;
    out->m[10] = matrix->m[10];
    saved = matrix->m[11];
    out->m[11] = matrix->m[14];
    out->m[14] = saved;
    out->m[15] = matrix->m[15];
}

extern f32 g_unk00972ee0, g_unk00972ee4, g_unk00972ee8, g_unk00972eec;
extern DLMtx g_unk029df430, g_unk029df470;

void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix, void *material, void *geometry, void *existing) {
    DLVec translation;
    DLVec scale;
    DLMtx *result;
    NuCameraGetScissorMtx();
    NuCameraGetViewportMtx();
    scale.z = 1.0f;
    translation.z = translation.y = translation.x = 0.0f;
    scale.x = g_unk00972ee0;
    scale.y = g_unk00972ee4;
    NuMtxSetScale((numtx_s *)&g_unk029df470, (nuvec_s *)&scale);
    translation.x = g_unk00972ee8;
    translation.y = g_unk00972eec;
    NuMtxSetTranslation(&g_unk029df430, &translation);
    buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
    result = buffer->p;
    PCSpecialTransposeMatrix(result, matrix);
    buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
    return result;
}

union SkinCursor {
    u32 addr;
    i32 *i32_ptr;
    NUMTX *mtx_ptr;
};

struct SkinGeometry { // 0x38
    u8 pad0[8];
    u16 vertex_stride;            // 0x08
    u8 joint_indices[0x14 - 0xa]; // 0x0a
    u32 base_vertex;              // 0x14
    u32 vertex_count;             // 0x18
    u8 pad1c[0x24 - 0x1c];
    void *vertex_buffer;  // 0x24
    u32 morph_count;      // 0x28
    NUVEC **morph_deltas; // 0x2c
    u8 pad30[4];
    u8 *dynamic_vertices; // 0x34
};

struct SkinWeights {
    u8 pad0[8];
    f32 weights[1]; // 0x08
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

void *FUN_006c83a0(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights, SkinGeometry *geometry_in, void **render_geometry, void *unused) {
    i32 *matrix_count;
    u32 vertex;
    u32 morph;
    u8 *destination;
    SkinGeometry *geometry = geometry_in;
    void *locked;
    SkinGeometry *copy;
    i32 i;
    if (weights != 0 && geometry->morph_count != 0) {
        *render_geometry = (void *)((buffer->addr + 31) & ~31u);
        buffer->addr = ((buffer->addr + 31) & ~31u) + sizeof(*copy);
        copy = (SkinGeometry *)*render_geometry;
        *copy = *geometry;
        locked = 0;
        NudxFw_D3DBeginCriticalSection();
        FUN_005295a0(geometry->base_vertex * geometry->vertex_stride, geometry->vertex_count * geometry->vertex_stride, (i32)&locked, 0x10,
                     (Unk_VtObj2 *)geometry->vertex_buffer);
        NudxFw_D3DEndCriticalSection();
        copy->dynamic_vertices = (u8 *)((buffer->addr + 31) & ~31u);
        buffer->addr = (buffer->addr + 31) & ~31u;
        buffer->addr += geometry->vertex_stride * geometry->vertex_count;
        destination = copy->dynamic_vertices;
        PCByteCopy(destination, locked, geometry->vertex_stride * geometry->vertex_count);
        for (vertex = 0; vertex != geometry->vertex_count; ++vertex) {
            for (morph = 0; morph != geometry->morph_count; ++morph) {
                f32 weight = weights->weights[morph];
                if (geometry->morph_deltas[morph] != 0 && weight != 0.0f) {
                    ((NUVEC *)destination)->x += geometry->morph_deltas[morph][vertex].x * weight;
                    ((NUVEC *)destination)->y += geometry->morph_deltas[morph][vertex].y * weight;
                    ((NUVEC *)destination)->z += geometry->morph_deltas[morph][vertex].z * weight;
                }
            }
            locked = (u8 *)locked + geometry->vertex_stride;
            destination += geometry->vertex_stride;
        }
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnlockVertexBuffer((Unk_VtObj *)geometry->vertex_buffer);
        NudxFw_D3DEndCriticalSection();
    } else {
        geometry->dynamic_vertices = 0;
        *render_geometry = geometry;
    }
    matrix_count = buffer->i32_ptr;
    buffer->addr += sizeof(*matrix_count);
    *matrix_count = 0;
    for (i = 0; geometry->joint_indices[i] != 255 && i < 8; ++i) {
        *buffer->mtx_ptr = skin[geometry->joint_indices[i]];
        buffer->addr += sizeof(NUMTX);
        ++*matrix_count;
    }
    return matrix_count;
}

void FUN_00706740(f32 *m, DLVec *dir);

DLMtx *FUN_006c8290(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag) {
    DLVec dir;
    DLMtx *result;
    f64 sum;
    buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
    result = buffer->p;
    *result = *matrix;
    sum = NuVecMagSqr((NUVEC *)((DLVec *)((u8 *)buffer->p + 0x10)));
    sum = NuVecMagSqr((NUVEC *)((DLVec *)buffer->p)) + sum;
    sum = NuVecMagSqr((NUVEC *)((DLVec *)((u8 *)buffer->p + 0x20))) + sum;
    f32 radius = NuFsqrt((f32)(sum * 0.3333333432674408));
    buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
    *(f32 *)buffer->p = radius;
    buffer->p = (DLMtx *)((u8 *)buffer->p + 4);
    if (*flag == 0) {
        dir.x = dir.y = dir.z = 0.0f;
        NuMtxTranspose((NUMTX *)buffer->p, (NUMTX *)(NuCameraGetViewportMtx()));
        ((f32 *)buffer->p)[3] = ((f32 *)buffer->p)[7] = ((f32 *)buffer->p)[0xb] = 0.0f;
        buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
        return result;
    }
    DLMtx *next = buffer->p;
    dir.x = ((f32 *)matrix)[4];
    dir.y = ((f32 *)matrix)[5];
    dir.z = ((f32 *)matrix)[6];
    buffer->p = (DLMtx *)((u8 *)next + 0x40);
    FUN_00706740((f32 *)next, &dir);
    return result;
}

i32 Unk_006c8390(i32 a, i32 b) {
    return b;
}

i32 Unk_006c85a0(void) {
    return 0;
}

i32 Unk_006c85b0(void) {
    return 0;
}

void Unk_006c85c0(void) {
}

void Unk_006c85d0(void) {
}

void Unk_006c85e0(void *unused) {
}

i32 Unk_006c85f0(i32 a, i32 b) {
    return b;
}

void NuDisplaySceneAddPS(NuDisplayScene *scene) {
    for (i32 i = 0; i < scene->count; i++) {
        NuDisplaySceneEntry *e = &scene->ent[i];
        if (e->cmd == 0x82) {
            e->cmd = 0x82;
        }
    }
}

struct Unk006c8760Inner {
    char pad0[0x3c];
    f32 value;
};

struct Unk006c8760Obj {
    char pad0[4];
    Unk006c8760Inner *inner;
};

void Unk_006c8630(void *unused) {
}

extern void (*PCDisplayItemHandlerPrefix[])(void *);
extern void (*PCDisplayShadowItemHandlers[])(void *);

struct Unk006c8650Obj {
    char pad0[0x7c];
    u32 **p7c;
};

i32 Unk_006c8640(void) {
    return 1;
}

i32 Unk006c8650(Unk006c8650Obj *a, Unk006c8650Obj *b, u32 *cursor, u32 limit) {
    if (a->p7c) {
        b->p7c = (u32 **)((*cursor + 3) & ~3);
    }
    u32 end = ((*cursor + 3) & ~3) + 4;
    *cursor = end;
    if (end > limit) {
        return 0;
    }
    if (b->p7c) {
        *b->p7c = *a->p7c;
    }
    return 1;
}

struct Unklb1x006f1c10Packet {
    i32 count;
    NUVEC4 values[1];
};

struct Unk6f8890Special;

void FUN_006c86a0(Unk6f8890Special *special, NUMTX *m) {
    PCGraphicsError(special, m);
}

struct Unklb1x006f1bd0Packet {
    i32 count;
    i32 pad4;
    NUVEC4 values[1];
};

void NuShaderManagerSetElementfv(i32 semantic, i32 element, const f32 *values);

#define SHADER_UNIFORM_VERTEX_GROUP_STATES 79

typedef struct PC_DL_VERTEX_GROUPS_PACKET { // size 0x18
    i32 count;                              // 0x00
    u32 flags;                              // 0x04
    NUVEC4 values[1];                       // 0x08
} PC_DL_VERTEX_GROUPS_PACKET;

void NuDisplayListVertexGroups(void *arg) {
    PC_DL_VERTEX_GROUPS_PACKET *packet = (PC_DL_VERTEX_GROUPS_PACKET *)arg;
    NUVEC4 *values = packet->values;
    i32 groups = (i32)((u32)packet->count + 3u) / 4;
    i32 i;
    for (i = 0; i < groups && i < 32; ++i, ++values) {
        NuShaderManagerSetElementfv(SHADER_UNIFORM_VERTEX_GROUP_STATES, i, &values->x);
    }
}

#define SHADER_UNIFORM_OFFSET_TABLE 78

typedef struct PC_DL_VERTEX_OFFSETS_PACKET { // size 0x14
    i32 count;                               // 0x00
    NUVEC4 values[1];                        // 0x04
} PC_DL_VERTEX_OFFSETS_PACKET;

void NuDisplayListVertexOffsets(void *arg) {
    PC_DL_VERTEX_OFFSETS_PACKET *packet = (PC_DL_VERTEX_OFFSETS_PACKET *)arg;
    i32 count = packet->count;
    i32 i;
    NUVEC4 *values = packet->values;
    for (i = 0; i < count && i < 8; ++i, ++values) {
        NuShaderManagerSetElementfv(SHADER_UNIFORM_OFFSET_TABLE, i, &values->x);
    }
}

void PostShadowSelectHandlers(i32 mode) {
    switch (mode) {
        case 0:
            CurrentItemTable = PCDisplayItemHandlerPrefix;
            break;
        case 1:
            CurrentItemTable = PCDisplayShadowItemHandlers;
            break;
        default:
            PCGraphicsError();
            break;
    }
}

static inline f32 Unk006f1c80Clamp(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

void NuSetInnerClamped(Unk006c8760Obj *obj, i32, f32 v) {
    Unk006c8760Inner *in = obj->inner;
    if (in != 0) {
        in->value = Unk006f1c80Clamp(v, 0.0f, 1.0f);
    }
}

struct Unk006c87b0Inner {
    char pad[0x38];
    f32 f38;
};

struct Unk006c87b0Obj {
    i32 f0;
    Unk006c87b0Inner *inner;
};

void Unk_006c87b0(Unk006c87b0Obj *obj, i32 b, i32 c) {
    Unk006c87b0Inner *p = obj->inner;
    if (p != 0) {
        p->f38 = (f32)(c + 1);
    }
}

struct Unk006c87d0Obj {
    i32 id;
    NUMTX view;
    NUMTX projection;
    f32 viewport[4];
};

extern i32 g_unk00973694;

i32 NuMotionAccum_Process();

void PcUpdateGeometryCameraOrigin(void *a, void *b);

struct Unk6cb410Vp {
    u32 X;
    u32 Y;
    u32 Width;
    u32 Height;
    f32 MinZ;
    f32 MaxZ;
};

static __inline void SetVp6c87d0(i32 x, i32 y, i32 w, i32 h) {
    g_nutex_viewport.X = x;
    g_nutex_viewport.Y = y;
    g_nutex_viewport.Width = w;
    g_nutex_viewport.Height = h;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    NuVpSubmit(&g_nutex_viewport);
}

void Unk_006c87d0(Unk006c87d0Obj *obj) {
    if (obj->id == g_unk00973694) {
        return;
    }
    NUMTX *view = &obj->view;
    NUMTX *projection = view + 1;
    g_unk00973694 = obj->id;
    NUMTX *jitter = (NUMTX *)NuMotionAccum_Process();
    if (jitter != 0) {
        NUMTX jittered;
        NuMtxMulH(&jittered, projection, jitter);
        PcUpdateGeometryCameraOrigin(view, &jittered);
    } else {
        PcUpdateGeometryCameraOrigin(view, projection);
    }
    f32 *viewport = (f32 *)(projection + 1);
    SetVp6c87d0((i32)viewport[0], (i32)viewport[1], (i32)viewport[2], (i32)viewport[3]);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" void NuCameraLookAt(NUMTX *camera, NUVEC *target) {
    NUVEC up = {0.0f, 1.0f, 0.0f};
    if (camera != NULL) {
        NUVEC position;
        NUMTX positioned;
        NUVEC at;
        NUVEC eye;
        NUMTX view;
        NUMTX result;

        NuMtxGetTranslation(camera, &position);
        NuMtxSetTranslation(&positioned, &position);
        at.x = target->x;
        at.y = target->y;
        at.z = target->z;
        eye.x = position.x;
        eye.y = position.y;
        eye.z = position.z;
        D3DXMatrixLookAtLH((D3DXMATRIX *)&view, (D3DXVECTOR3 *)&eye, (D3DXVECTOR3 *)&at, (D3DXVECTOR3 *)&up);
        memcpy(&result, &view, sizeof(result));
        NuMtxInv(&result, &result);
        *camera = result;
    }
}

struct Unk6c8960Vp;
struct Unk6f1ed0Cam;
extern Unk6c8960Vp g_unk009783d0;
extern NUMTX vpc_sci_mtx;
extern NUMTX vpc_vport_mtx;
extern NUMTX g_unk00978390;

void FUN_006f2060(Unk6c8960Vp *out);
extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);

void FUN_00705fd0(Unk6f1ed0Cam *a, i32 b);

void FUN_006c8960(Unk6f1ed0Cam *cam) {
    FUN_00705fd0(cam, 0);
    FUN_006f2060(&g_unk009783d0);
    NuMtxMulH(&vpc_vport_mtx, &g_unk00978450, (NUMTX *)&g_unk009783d0);
    vpc_sci_mtx = vpc_vport_mtx;
    NudxFw_D3DBeginCriticalSection();
    PCDeviceSetTransform(2, &vmtx);
    PCDeviceSetTransform(3, &g_unk00978390);
    NudxFw_D3DEndCriticalSection();
}

void FUN_0072ffc0(struct Unk0072fd90Cam *camera, i32 fast);

struct Unk6f1e80Vp {
    f32 m[16];
};

void FUN_0071a710(struct nuvpcurrent_s *out);
extern Unk6f1e80Vp g_unk009a6f50;
extern NUMTX g_unk009a6fd0;
extern "C" NUCAMERA global_camera;

struct Unk6c8960Vp {
    char pad[0x80];
};

struct Unk6f1ed0Cam {
    NUMTX mtx;
    f32 f40;
    f32 pad44;
    f32 f48;
    f32 f4c;
    f32 f50;
    f32 pad54[2];
    f32 f5c;
    f32 pad60[3];
};

void FUN_006c89d0(NUMTX *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
    Unk6f1ed0Cam cam;
    cam.mtx = *m;
    cam.f40 = a;
    cam.f48 = b;
    cam.f4c = c;
    cam.f50 = d;
    cam.f5c = e;
    FUN_00705fd0(&cam, 0);
    FUN_006f2060(&g_unk009783d0);
    NuMtxMulH(&vpc_vport_mtx, &g_unk00978450, (NUMTX *)&g_unk009783d0);
    vpc_sci_mtx = vpc_vport_mtx;
    PCDeviceSetTransform(2, &vmtx);
    PCDeviceSetTransform(3, &g_unk00978390);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuCameraGetGlobalParameters(NUMTX *mtx, f32 *fov, f32 *aspect, f32 *near_clip, f32 *far_clip, f32 *portal_nearclip) {
    *mtx = global_camera.mtx;
    *fov = global_camera.fov;
    *aspect = global_camera.aspect;
    *near_clip = global_camera.near_clip;
    *far_clip = global_camera.far_clip;
    *portal_nearclip = global_camera.portal_nearclip;
}

struct Unk006f1ff0Entry {
    NUCAMERA camera;
    i32 camera_id;
};

extern Unk006f1ff0Entry *g_unk009734d8;
extern Unk006f1ff0Entry g_unk029944d8[64];

void FUN_006c8ae0(void) {
    g_unk009734d8 = g_unk029944d8;
}

void FUN_006c8af0(void) {
    if (g_unk009734d8 != g_unk029944d8 + 64) {
        g_unk009734d8->camera = global_camera;
        g_unk009734d8->camera_id = g_unk00b10668;
        g_unk009734d8++;
    } else {
        PCGraphicsError();
    }
}

void FUN_006c8b30(void) {
    if (g_unk009734d8 != g_unk029944d8) {
        g_unk009734d8--;
        if (g_unk009734d8->camera_id != g_unk00b10668) {
            FUN_00705fd0((Unk6f1ed0Cam *)&g_unk009734d8->camera, 0);
            g_unk00b10668 = g_unk009734d8->camera_id;
        }
    } else {
        PCGraphicsError();
    }
}

extern NUMTX vmtx;

NUMTX *FUN_006c8b80(NUMTX *m) {
    *m = vmtx;
    return m;
}

NUMTX *FUN_006c8ba0(NUMTX *m) {
    *m = g_unk00978390;
    return m;
}

NUMTX *NuCameraGetClippingMtx(void);

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);
extern "C" void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
extern "C" NUMTX NuMtxSetIdentityTemplate;

struct NUVEC4BLOCK {
    f32 x[4];
    f32 y[4];
    f32 z[4];
};

extern i32 PCClipExtentsEnabled;
extern i32 PCClipUseSSE;
extern f32 ClipFarLimits[4];
extern NUMTX clip_test_mtx;
extern NUVEC4BLOCK ClipCornerBlocks[2];
extern NUVEC4BLOCK ClipTransformedBlocks[2];
extern u32 clip_outcode_workspace_prefix[8];

void NuVecMtxTransformBlock(NUVEC *out, NUVEC *vectors, NUMTX *matrix, i32 count) {
    i32 index;

    for (index = 0; index < count; ++index) {
        out->x = (vectors->x * matrix->m00) + (vectors->y * matrix->m10) + (vectors->z * matrix->m20) + matrix->m30;
        out->y = (vectors->x * matrix->m01) + (vectors->y * matrix->m11) + (vectors->z * matrix->m21) + matrix->m31;
        out->z = (vectors->x * matrix->m02) + (vectors->y * matrix->m12) + (vectors->z * matrix->m22) + matrix->m32;
        out++;
        vectors++;
    }
}

extern u32 ClipOutcodeMask32[4];
extern u32 ClipOutcodeMask16[4];
extern u32 ClipOutcodeMask1[4];
extern u32 ClipOutcodeMask2[4];
extern u32 ClipOutcodeMask8[4];
extern u32 ClipOutcodeMask4[4];
extern f32 ClipOutcodeMinusOne[4];

void PCVecMtxTransformClipBlocks(NUVEC4BLOCK *destination, NUVEC4BLOCK *source, NUMTX *matrix, i32 count, u32 *outcodes) {
    count = (count + 3) >> 2;
    if (count <= 0) {
        return;
    }
    __asm {
    push esi
    push edi
    push ebx
    push ecx
    push edx
    mov edi, destination
    mov esi, source
    mov ebx, outcodes
    mov ecx, matrix
    mov edx, count
    movaps xmm4, [ecx]
    movaps xmm5, [ecx + 0x10]
    movaps xmm6, [ecx + 0x20]
    movaps xmm7, [ecx + 0x30]
  next_block:
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0x0
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0x0
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0x0
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0x55
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0x55
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0x55
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0x55
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0xaa
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0xaa
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0xaa
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0xaa
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm3, xmm0
    movss xmm1, global_camera.near_clip
    shufps xmm1, xmm1, 0x0
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask32
    movaps xmm2, xmm0
    movaps xmm0, xmm3
    cmpnleps xmm0, ClipFarLimits
    andps xmm0, ClipOutcodeMask16
    orps xmm2, xmm0
    movss xmm1, zx
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm3
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x30]
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask1
    orps xmm2, xmm0
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x30]
    cmpnleps xmm0, xmm1
    andps xmm0, ClipOutcodeMask2
    orps xmm2, xmm0
    movss xmm1, zy
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm3
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x20]
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask8
    orps xmm2, xmm0
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x20]
    cmpnleps xmm0, xmm1
    andps xmm0, ClipOutcodeMask4
    orps xmm2, xmm0
    movaps [ebx], xmm2
    add ebx, 0x10
    add esi, 0x30
    dec edx
    jne next_block
    pop edx
    pop ecx
    pop ebx
    pop edi
    pop esi
    }
}

void PCVecMtxTransformClipBlocks(NUVEC4BLOCK *destination, NUVEC4BLOCK *source, NUMTX *matrix, i32 count, u32 *outcodes);

#define CLIP_CODE(code, v, far_clip)                                                                                                       \
    {                                                                                                                                      \
        if ((v).z < global_camera.near_clip)                                                                                               \
            (code) |= 0x20;                                                                                                                \
        if ((v).z > (far_clip))                                                                                                            \
            (code) |= 0x10;                                                                                                                \
        if ((v).x < -(v).z * zx)                                                                                                           \
            (code) |= 1;                                                                                                                   \
        if ((v).x > (v).z * zx)                                                                                                            \
            (code) |= 2;                                                                                                                   \
        if ((v).y < -(v).z * zy)                                                                                                           \
            (code) |= 8;                                                                                                                   \
        if ((v).y > (v).z * zy)                                                                                                            \
            (code) |= 4;                                                                                                                   \
    }

i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip, i32 clip_screen) {
    NUVEC corners[8];
    NUVEC transformed[8];
    u8 codes[8];
    i32 i;

    if (PCClipExtentsEnabled == 0) {
        return 1;
    }
    if (clip_screen != 0) {
        PCGraphicsError();
        for (;;) {
        }
    }
    if (far_clip == 0.0f) {
        far_clip = global_camera.far_clip_override != 0.0f ? global_camera.far_clip_override : global_camera.far_clip;
    }
    if (world == 0 || world == &NuMtxSetIdentityTemplate) {
        clip_test_mtx = vmtx;
    } else {
        NuMtxMul(&clip_test_mtx, world, &vmtx);
    }

    ClipFarLimits[3] = far_clip;
    ClipFarLimits[2] = far_clip;
    ClipFarLimits[1] = far_clip;
    ClipFarLimits[0] = far_clip;
    if (PCClipUseSSE == 0) {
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
        NuVecMtxTransformBlock(transformed, corners, &clip_test_mtx, 8);
        memset(codes, 0, sizeof(codes));
        for (i = 0; i < 8; i++) {
            CLIP_CODE(codes[i], transformed[i], far_clip);
        }
        if ((codes[0] & codes[1] & codes[2] & codes[3] & codes[4] & codes[5] & codes[6] & codes[7]) != 0) {
            return 0;
        }
        return (codes[0] | codes[1] | codes[2] | codes[3] | codes[4] | codes[5] | codes[6] | codes[7]) != 0 ? 2 : 1;
    } else {
        u32 *outcode = clip_outcode_workspace_prefix;
        ClipCornerBlocks[0].x[0] = min->x;
        ClipCornerBlocks[0].y[0] = min->y;
        ClipCornerBlocks[0].z[0] = min->z;
        ClipCornerBlocks[0].x[1] = max->x;
        ClipCornerBlocks[0].y[1] = max->y;
        ClipCornerBlocks[0].z[1] = max->z;
        ClipCornerBlocks[0].x[2] = min->x;
        ClipCornerBlocks[0].y[2] = min->y;
        ClipCornerBlocks[0].z[2] = max->z;
        ClipCornerBlocks[0].x[3] = max->x;
        ClipCornerBlocks[0].y[3] = max->y;
        ClipCornerBlocks[0].z[3] = min->z;
        ClipCornerBlocks[1].x[0] = min->x;
        ClipCornerBlocks[1].y[0] = max->y;
        ClipCornerBlocks[1].z[0] = min->z;
        ClipCornerBlocks[1].x[1] = min->x;
        ClipCornerBlocks[1].y[1] = max->y;
        ClipCornerBlocks[1].z[1] = max->z;
        ClipCornerBlocks[1].x[2] = max->x;
        ClipCornerBlocks[1].y[2] = min->y;
        ClipCornerBlocks[1].z[2] = min->z;
        ClipCornerBlocks[1].x[3] = max->x;
        ClipCornerBlocks[1].y[3] = min->y;
        ClipCornerBlocks[1].z[3] = max->z;
        PCVecMtxTransformClipBlocks(ClipTransformedBlocks, ClipCornerBlocks, &clip_test_mtx, 8, outcode);
        if ((clip_outcode_workspace_prefix[0] & clip_outcode_workspace_prefix[1] & clip_outcode_workspace_prefix[2] &
             clip_outcode_workspace_prefix[3] & clip_outcode_workspace_prefix[4] & clip_outcode_workspace_prefix[5] &
             clip_outcode_workspace_prefix[6] & clip_outcode_workspace_prefix[7]) != 0) {
            return 0;
        }
        return (clip_outcode_workspace_prefix[0] | clip_outcode_workspace_prefix[1] | clip_outcode_workspace_prefix[2] |
                clip_outcode_workspace_prefix[3] | clip_outcode_workspace_prefix[4] | clip_outcode_workspace_prefix[5] |
                clip_outcode_workspace_prefix[6] | clip_outcode_workspace_prefix[7]) != 0
                   ? 2
                   : 1;
    }
}

void Unk_006c95e0(i32 value) {
    PCClipExtentsEnabled = value;
}

struct Unk006f2af0CameraState {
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
    char pad2c0[0x150];
};

extern Unk006f2af0CameraState CameraSavedStates[];
extern i32 g_unk029f3c10;
extern i32 g_unk029f3c0c;
extern f32 g_unk029e7298;
extern f32 g_unk029ef270;
extern u8 g_unk00978410[];
extern NUMTX g_unk00978510;
extern NUMTX g_unk00978550;
extern NUMTX g_unk00978590;
extern "C" i32 NuAtan2D(f32 dx, f32 dy);

void FUN_006c95f0(i32 handle) {
    i32 index = handle - 1;
    if (index < g_unk029f3c10) {
        Unk006f2af0CameraState *state = &CameraSavedStates[index];
        global_camera = state->camera;
        vmtx = state->view;
        g_unk00978390 = state->projection;
        *(NUMTX *)g_unk00978410 = state->screen;
        g_unk00978450 = state->view_projection;
        vpc_sci_mtx = state->view_projection_scissor;
        vpc_vport_mtx = state->view_projection_viewport;
        g_unk00978510 = state->viewport;
        g_unk00978550 = state->view_projection_screen;
        g_unk00978590 = state->projection_screen;
        g_unk029f3c0c = state->effects;
        zx = state->zx;
        zy = state->zy;
        g_unk029e7298 = state->zxs;
        g_unk029ef270 = state->zys;
        NuAtan2D(-global_camera.mtx.m20, -global_camera.mtx.m22);
    }
}

u8 *Unk_006c9720(void) {
    return g_unk00978410;
}

void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f) {
    fov = (f32)((f64)fov * 0.5);
    i32 angle = (i32)((f64)fov * 10430.3779296875);
    fov = NuSinApprox(angle + 0x4000);
    fov = fov / NuSinApprox(angle);
    f = f / (f - n);
    f32 cot = fov;
    f32 q = f;
    memset(m, 0, 0x40);
    m[0] = cot * aspect;
    m[5] = cot;
    m[10] = q;
    m[11] = 1.0f;
    m[14] = -q * n;
    f32 *g = (f32 *)&g_unk00978390;
    g[0] *= g_unk029d2350;
    g[5] *= g_unklb1x00b0bab0;
    g[8] = g_unk029941f0;
    g[9] = g_unk00b0ba40;
}

void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f) {
    f32 r = 1.0f / (f - n);
    f32 q = n;
    n = r;
    m[0] = (f32)(2.0 / a);
    m[4] = 0.0f;
    m[8] = 0.0f;
    m[12] = 0.0f;
    m[1] = 0.0f;
    f = a * b;
    m[5] = 2.0f / f;
    m[9] = 0.0f;
    m[13] = 0.0f;
    m[2] = 0.0f;
    m[6] = 0.0f;
    m[10] = n;
    m[14] = -q * r;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuCameraClipTestExtentsDefault(NUVEC *min, NUVEC *max) {
    return NuCameraClipTestExtents(min, max, NuCameraGetClippingMtx(), 0.0f, 0);
}

NUHGOBJ_EVAL *NuGHGRead(char *, VARIPTR *, VARIPTR);

struct Unk006c98b0Obj {
    char pad[0x1f4];
    i32 f1f4;
    i32 pad1f8;
    i32 f1fc;
};

i32 Unk_006c98b0(Unk006c98b0Obj *obj) {
    if (obj->f1f4 >= 4) {
        return obj->f1fc != 0;
    }
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
NUHGOBJ_EVAL *fun_005e43c0(VARIPTR *buffer, char *name) {
    VARIPTR end;
    end.addr = 0xffffffff;
    return NuGHGRead(name, buffer, end);
}

#define NUHGOBJ_POI_NO_JOINT 0xff

extern "C" void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuHGobjPOILocalMtxFromIX(NUHGOBJ_EVAL *object, u8 index, NUMTX *joints, NUMTX *result) {
    NUHGOBJ_POI *poi = &object->points[index];
    if (poi->joint_index == NUHGOBJ_POI_NO_JOINT) {
        *result = poi->matrix;
    } else {
        NuMtxMulVU0(result, &poi->matrix, &joints[poi->joint_index]);
    }
}

void Unk_006c9940(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuHGobjRndr(NUHGOBJ_EVAL *object, NUMTX *matrix, i32 count, i16 *layers) {
    __declspec(align(16)) NUMTX matrices[256];
    NuHGobjEval(object, 0, NULL, matrices);
    return NuHGobjRndrMtxDwa(object, matrix, count, layers, matrices, NULL, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index) {
    if (index < object->point_index_count) {
        index = object->point_index_map[index];
        if (index != 0xff) {
            return &object->points[index];
        }
    }
    return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 fun_lb1x00604c90(void) {
    return 16;
}

struct Unk006f2ef0Elem {
    char pad0[0x90];
};

struct Unk006c99f0 {
    Unk006f2ef0Elem *At(i32 index);
};

Unk006f2ef0Elem *Unk006c99f0::At(i32 index) {
    return (Unk006f2ef0Elem *)this + index;
}

struct Unk006c9a00 {
    u32 f0;
    u32 f4;
    Unk006c9a00(u32 a, u32 b);
    bool SameF4(const Unk006c9a00 &other) const;
};

Unk006c9a00::Unk006c9a00(u32 a, u32 b) {
    f0 = b;
    f4 = a;
}

bool Unk006c9a00::SameF4(const Unk006c9a00 &other) const {
    return f4 == other.f4;
}

struct Unk006c9a40 {
    u32 f0;
    u32 f4;
    Unk006c9a40(const Unk006c9a40 &other);
};

Unk006c9a40::Unk006c9a40(const Unk006c9a40 &other) {
    f0 = other.f0;
    f4 = other.f4;
}

struct Unk006c9a60 {
    u32 f0;
    u32 f4;
    Unk006c9a60(u32 a, u32 b);
    bool SameF4(const Unk006c9a60 &other) const;
};

Unk006c9a60::Unk006c9a60(u32 a, u32 b) {
    f0 = b;
    f4 = a;
}

bool Unk006c9a60::SameF4(const Unk006c9a60 &other) const {
    return f4 == other.f4;
}

struct Unk006c9aa0 {
    u32 f0;
    u32 f4;
    Unk006c9aa0(const Unk006c9aa0 &other);
};

Unk006c9aa0::Unk006c9aa0(const Unk006c9aa0 &other) {
    f0 = other.f0;
    f4 = other.f4;
}

struct Unk006f2fc0Elem {
    u32 f0;
    u32 f4;
};

struct Unk006c9ac0Vec {
    u32 pad0;
    Unk006f2fc0Elem *first;
    Unk006f2fc0Elem *last;
    Unk006f2fc0Elem *end;
    i32 Capacity() const;
    i32 Size() const;
};

i32 Unk006c9ac0Vec::Capacity() const {
    if (first == 0) {
        return 0;
    }
    return end - first;
}

i32 Unk006c9ac0Vec::Size() const {
    if (first == 0) {
        return 0;
    }
    return last - first;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct Unk006f3160Cont {
    u32 pad0;
    u32 pad4;
    u32 end;
};

struct Unk006c9c60Iter {
    Unk006f3160Cont *cont;
    u32 ptr;
    Unk006c9c60Iter *Next();
    Unk006c9c60Iter *Next2();
    Unk006c9c60Iter *Next3();
};

struct Unk006c9b60Iter {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    void **Deref();
};

struct Unk_006c9b00_s {
    Unk_006c9b00_s *Get();
};

Unk_006c9b00_s *Unk_006c9b00_s::Get() {
    return this;
}

struct Unk006c9b10Vec {
    u32 pad0;
    Unk006f2fc0Elem *first;
    Unk006f2fc0Elem *last;
    Unk006f2fc0Elem *end;
    i32 Capacity() const;
    i32 Size() const;
};

i32 Unk006c9b10Vec::Capacity() const {
    if (first == 0) {
        return 0;
    }
    return end - first;
}

i32 Unk006c9b10Vec::Size() const {
    if (first == 0) {
        return 0;
    }
    return last - first;
}

struct Unk_006c9b50_s {
    Unk_006c9b50_s *Get();
};

Unk_006c9b50_s *Unk_006c9b50_s::Get() {
    return this;
}

void **Unk006c9b60Iter::Deref() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    return ptr;
}

struct Unk006c9bc0Iter {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    void **Deref();
};

struct Unk006c9b90Iter {
    void *container;
    void **ptr;
    bool Equal(const Unk006c9b90Iter &other) const;
};

bool Unk006c9b90Iter::Equal(const Unk006c9b90Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr == other.ptr;
}

void **Unk006c9bc0Iter::Deref() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    return ptr;
}

struct Unk006c9bf0Iter {
    void *container;
    void **ptr;
    bool Equal(const Unk006c9bf0Iter &other) const;
};

bool Unk006c9bf0Iter::Equal(const Unk006c9bf0Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr == other.ptr;
}

struct Unk006c9c20 {
    Unk006c9c20(i32 a);
};

Unk006c9c20::Unk006c9c20(i32 a) {
}

struct Unk006c9c30 {
    void Free(void *p, u32 n);
};

void Unk006c9c30::Free(void *p, u32 n) {
    ::operator delete(p);
}

struct Unk006c9c40 {
    Unk006c9c40(i32 a);
};

Unk006c9c40::Unk006c9c40(i32 a) {
}

struct Unk006c9c50 {
    void Free(void *p, u32 n);
};

void Unk006c9c50::Free(void *p, u32 n) {
    ::operator delete(p);
}

Unk006c9c60Iter *Unk006c9c60Iter::Next() {
    if (cont == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < cont->end)) {
        _invalid_parameter_noinfo();
    }
    ptr += 8;
    return this;
}

Unk006c9c60Iter *Unk006c9c60Iter::Next2() {
    if (cont == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < cont->end)) {
        _invalid_parameter_noinfo();
    }
    ptr += 8;
    return this;
}

struct Elem8A {
    u32 a;
    u32 b;
};

struct Unk006c9d00Iter {
    void *container;
    Elem8A *ptr;
    i32 Diff(const Unk006c9d00Iter &other) const;
};

struct Unk006c9cc0 {
    i32 m0;
    Unk006c9cc0();
};

Unk006c9cc0::Unk006c9cc0() : m0(0) {
}

struct Unk006c9cd0 {
    i32 m0;
    Unk006c9cd0();
};

Unk006c9cd0::Unk006c9cd0() : m0(0) {
}

i32 Unk_006c9ce0(void) {
    return 0x1fffffff;
}

i32 Unk_006c9cf0(void) {
    return 0x1fffffff;
}

i32 Unk006c9d00Iter::Diff(const Unk006c9d00Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr - other.ptr;
}

struct Elem8B {
    u32 a;
    u32 b;
};

struct Unk006c9d30Iter {
    void *container;
    Elem8B *ptr;
    i32 Diff(const Unk006c9d30Iter &other) const;
};

i32 Unk006c9d30Iter::Diff(const Unk006c9d30Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr - other.ptr;
}

struct PairIterAdd {
    struct Elem8 {
        u32 a, b;
    };

    struct View {
        char pad0[4];
        Elem8 *begin;
        Elem8 *end;
    } *container;

    Elem8 *ptr;
    PairIterAdd &Add(i32 n);
};

PairIterAdd &PairIterAdd::Add(i32 n) {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    Elem8 *p = ptr + n;
    if (p > container->end || p < container->begin) {
        _invalid_parameter_noinfo();
    }
    ptr += n;
    return *this;
}

struct PairIterAdd2 {
    struct Elem8 {
        u32 a, b;
    };

    struct View {
        char pad0[4];
        Elem8 *begin;
        Elem8 *end;
    } *container;

    Elem8 *ptr;
    PairIterAdd2 &Add(i32 n);
};

PairIterAdd2 &PairIterAdd2::Add(i32 n) {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    Elem8 *p = ptr + n;
    if (p > container->end || p < container->begin) {
        _invalid_parameter_noinfo();
    }
    ptr += n;
    return *this;
}

struct Unk006c9de0 {
    char pad0[0x900];
    u16 f900;
    u16 pad902;
    u32 f904;
    Unk006c9de0();
};

Unk006c9de0::Unk006c9de0() {
    f900 = 0;
    f904 = 0;
}

struct Unk006c9e00Item {
    char pad[0x90];
};

struct Unk006c9e00Pool {
    Unk006c9e00Item items[16];
    i32 Contains(Unk006c9e00Item *item);
};

i32 Unk006c9e00Pool::Contains(Unk006c9e00Item *item) {
    return (u32)(item - items) > 15 ? 0 : 1;
}

struct POST_SHADER_PROGRAM {
    char pad[16];
};

struct POST_SHADER_PROGRAM_POOL {
    POST_SHADER_PROGRAM programs[64];
    u8 occupied[8];
    i32 cursor;
    POST_SHADER_PROGRAM *Allocate(void);
    POST_SHADER_PROGRAM_POOL *ResetPrograms();
    i32 IsProgramOccupied(i32 index);
    void SetProgramOccupied(i32 index, bool set);
};

// from saga-pc nu2api/nu3d_pc_includes.cpp
POST_SHADER_PROGRAM_POOL *POST_SHADER_PROGRAM_POOL::ResetPrograms() {
    memset(occupied, 0, sizeof(occupied));
    cursor = 0;
    return this;
}

struct POST_VERTEX_SHADER_CACHE_ENTRY {
    u32 f0;
    u32 f4;
};

struct Unk006f33b0Entry {
    u32 f0;
    u32 f4;
};

struct Unk006c9f10Pool {
    char programs[0x900];
    u8 occupied[8];
    void SetProgramOccupied(i32 index, bool set);
};

void Unk006c9f10Pool::SetProgramOccupied(i32 index, bool set) {
    i32 bit = index & 7;

    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

// Empty tag types (as the STL's iterator categories), returned uninitialised.
struct Unk006f3440Cat {};

Unk006f3440Cat Unk_006c9f40(void) {
    Unk006f3440Cat cat;
    return cat;
}

Unk006f3440Cat Unk_006c9f50(void) {
    Unk006f3440Cat cat;
    return cat;
}

void Unk_006c9f60(POST_VERTEX_SHADER_CACHE_ENTRY *first, POST_VERTEX_SHADER_CACHE_ENTRY *last,
                  const POST_VERTEX_SHADER_CACHE_ENTRY *value) {
    for (; first != last; ++first) {
        *first = *value;
    }
}

i32 Unk_006c9f90(i32 a) {
    return a;
}

Unk006f3440Cat Unk_006c9fa0(void) {
    Unk006f3440Cat cat;
    return cat;
}

void Unk_006c9fb0(Unk006f33b0Entry *first, Unk006f33b0Entry *last, const Unk006f33b0Entry *value) {
    for (; first != last; ++first) {
        *first = *value;
    }
}

i32 Unk_006c9fe0(i32 a) {
    return a;
}

Unk006f3440Cat Unk_006c9ff0(void) {
    Unk006f3440Cat cat;
    return cat;
}

struct Unk006ca000Pool {
    char programs[0x900];
    i8 occupied[8];
    i32 IsProgramOccupied(i32 index);
};

i32 Unk006ca000Pool::IsProgramOccupied(i32 index) {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

i32 POST_SHADER_PROGRAM_POOL::IsProgramOccupied(i32 index) {
    return ((i8)occupied[index >> 3] >> (index & 7)) & 1;
}

void POST_SHADER_PROGRAM_POOL::SetProgramOccupied(i32 index, bool set) {
    i32 bit = index & 7;

    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

typedef struct Unk_006ca070_s {
    i32 value; // 0x0
} Unk_006ca070_t;

i32 Unk_006ca070(Unk_006ca070_t *p) {
    return p->value;
}

typedef struct Unk_006ca080_s {
    i32 value; // 0x0
} Unk_006ca080_t;

i32 Unk_006ca080(Unk_006ca080_t *p) {
    return p->value;
}

struct Unk006ca090Pair {
    u32 a;
    u32 b;
};

template void std::_Construct<Unk006ca090Pair, Unk006ca090Pair>(Unk006ca090Pair *, const Unk006ca090Pair &);

void Unk_006ca0b0(void) {
}

struct Unk006ca0c0Pair {
    u32 a;
    u32 b;
};

template void std::_Construct<Unk006ca0c0Pair, Unk006ca0c0Pair>(Unk006ca0c0Pair *, const Unk006ca0c0Pair &);

void Unk_006ca0e0(void) {
}

struct Unk006ca0f0Pair {
    u32 a;
    u32 b;
};

struct Unk006ca120Pair {
    u32 a;
    u32 b;
};

extern "C" NUVEC PCGlobalLightingState;

static inline void SetAmbientIntensity_006ca150(const NUVEC *colour) {
    PCRndrAmbientR = colour->x;
    PCRndrAmbientG = colour->y;
    PCRndrAmbientB = colour->z;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

template Unk006ca0f0Pair *std::_Copy_backward_opt<Unk006ca0f0Pair *, Unk006ca0f0Pair *, std::forward_iterator_tag>(
    Unk006ca0f0Pair *, Unk006ca0f0Pair *, Unk006ca0f0Pair *, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);

template Unk006ca120Pair *std::_Copy_backward_opt<Unk006ca120Pair *, Unk006ca120Pair *, std::forward_iterator_tag>(
    Unk006ca120Pair *, Unk006ca120Pair *, Unk006ca120Pair *, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);

static void PcSetAmbientLight(const NUVEC *colour) {
    PCGlobalLightingState = *colour;
    SetAmbientIntensity_006ca150(colour);
}

struct Unk006ca1b0 {
    f32 m[16];
    void Reset();
};

extern "C" f32 g_unk0093b7d0[16];

void Unk006ca1b0::Reset() {
    NuMtxCopyInline(m, g_unk0093b7d0);
}

// Keeps PcSetAmbientLight alive and static until its caller is in this file.
void Unk_InlineUser_006ca150(const NUVEC *colour) {
    PcSetAmbientLight(colour);
}

struct Unk006ca1f0 {
    char pad0[4];
    u16 m4;
    u16 m6;
    i32 Get4() const;
    i32 Get6() const;
};

void NuPrimSetCoordinateSystem(i32 scale_mode);

i32 NuPrimCoordSystemStack[2] = {0};

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void NuPrimPushCoordinateSystem2(i32 system) {
    extern i32 NuPrimCSPos;
    ++NuPrimCSPos;
    NuPrimSetCoordinateSystem(system);
}

void Unk_InlineUser_006ca1c0(i32 system) {
    NuPrimPushCoordinateSystem2(system);
}

i32 NuPrimCSPos = 0;

void NuPrimPopCoordinateSystem2(void) {
    NuPrimSetCoordinateSystem(NuPrimCoordSystemStack[--NuPrimCSPos]);
}

i32 Unk006ca1f0::Get4() const {
    return m4;
}

i32 Unk006ca1f0::Get6() const {
    return m6;
}

void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture, i32 first, i32 second, i32 third);

struct Unk006ca210 {
    void SetFilter(i32 first, i32 second, i32 third);
};

void Unk006ca210::SetFilter(i32 first, i32 second, i32 third) {
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)this, first, second, third);
}

struct Unklb1x006f3700 {
    void SetWrap(i32 first, i32 second);
};

extern void PCGraphicsDestroyRenderTexture(void *tex);

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels, i32 format, i32 usage) {
    nueffecttex_s *tex = NuEffectTexAlloc();
    format &= ~0x30;
    switch (format) {
        case 0:
            break;
        case 1:
            break;
        default:
            PCGraphicsError();
            return 0;
    }
    PCGraphicsInitRenderTexture(tex, width, height, levels, format, 0, usage);
    return tex;
}

PC_EFFECT_SURFACE g_unk_029deeb8;
PC_EFFECT_SURFACE g_unk_029dee7c;

struct StageTexView {
    void *resource;
    char pad[0x1c];
    u32 flags;
};

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

struct Unk006ca390Tex {
    char pad0[0x80];
    void *f80;
    char pad84[0x90 - 0x84];
};

extern Unk006ca390Tex g_Unk029de068[16];

static inline i32 Contains006ca390(Unk006ca390Tex *record) {
    i32 index = record - g_Unk029de068;
    return index >= 0 && index < 16;
}

typedef struct GRAPHICS_RENDER_TEXTURE GRAPHICS_RENDER_TEXTURE;

void PCGraphicsResetRenderTexture(GRAPHICS_RENDER_TEXTURE *texture);

typedef struct PC_TEXTURE_RESOURCE PC_TEXTURE_RESOURCE;

void PCGraphicsInitRenderTexturePool(VARIPTR *buffer, VARIPTR end) {
    i32 index;
    memset(PCGraphicsRenderTextures, 0, sizeof(PCGraphicsRenderTextures));
    for (index = 0; index != 32; ++index) {
        PCGraphicsRenderTextureActive[index] = 0;
        PCGraphicsResetRenderTexture(&PCGraphicsRenderTextures[index]);
    }
}

void PCGraphicsDestroyRenderTexture(GRAPHICS_RENDER_TEXTURE *texture);

void PCGraphicsDestroyAllRenderTextures(void) {
    i32 i;
    for (i = 0; i != 32; ++i) {
        PCGraphicsRenderTextureActive[i] = 0;
        PCGraphicsDestroyRenderTexture(&PCGraphicsRenderTextures[i]);
    }
}

void PCGraphicsRenderTextureFromTexture(GRAPHICS_RENDER_TEXTURE *texture, i32 id);

// @@PREAMBLE
/* The unit's two error reports. Their prints are compiled out of the shipped build; what is left stores through
 * a pointer to its own local, which emits nothing but keeps every call. */
void PCGraphicsError(...);

/* Nonzero when any texel of the 32-bit column at (x, y) has a nonzero alpha. */
// forceinline: the original inlines this into NuQFntColumnOpaque32, which VC8's own heuristics do not.
GRAPHICS_RENDER_TEXTURE *PCGraphicsRenderTextureFromId(i32 texture_id) {
    GRAPHICS_RENDER_TEXTURE *texture = PCGraphicsAllocRenderTexture();
    PCGraphicsRenderTextureFromTexture(texture, texture_id);
    return texture;
}

void *FUN_006ca390(i32 tex_id) {
    Unk006ca390Tex *texture = (Unk006ca390Tex *)NuTextureGetDimensions(tex_id);
    if (!Contains006ca390(texture)) {
        return NULL;
    }
    return texture->f80;
}

extern i32 g_unk009cbe18;
extern i32 g_unk009cc414;
extern i32 g_unk009cc41c;

struct Unk6ca490Tex;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
ColourTarget_6ca490 *Unk006ca3d0(u32 div, i32 levels) {
    i32 usage = PCGraphicsFormatFromD3d(g_unk009cbe18);
    u32 h = g_unk009cbe14 / div;
    u32 w = g_unk009cbe10 / div;
    nueffecttex_s *tex = NuEffectTexAlloc();
    PCGraphicsInitRenderTexture(tex, w, h, levels, 1, 0, usage);
    ColourTarget_6ca490 *target = (ColourTarget_6ca490 *)tex;
    target->flags = (target->flags & 0xffffdbff) | 0x1b00;
    return target;
}

struct Unk6ca490Tex {
    char pad0[0x20];
    u32 flags;
};

nueffecttex_s *Unk006ca490(u32 div, i32 levels, i32 usage) {
    u32 h = g_unk009cbe14 / div;
    u32 w = g_unk009cbe10 / div;
    nueffecttex_s *tex = NuEffectTexAlloc();
    PCGraphicsInitRenderTexture(tex, w, h, levels, 1, 0, usage);
    Unk6ca490Tex *t = (Unk6ca490Tex *)tex;
    t->flags = (t->flags & 0xffffdbff) | 0x1b00;
    return tex;
}

extern void PCGraphicsResizeEffectTexture(Unklb1x_6e4_dd0Tex *texture, i32 width, i32 height, i32 levels);

void PCGraphicsInitRenderTexture(ColourTarget_6ca490 *target, u32 width, u32 height, i32 format, i32 a, i32 b, i32 c);

static ColourTarget_6ca490 *AllocColourTarget_6ca490() {
    for (i32 i = 0; i != 0x20; i++) {
        if (!PCGraphicsRenderTextureActive[i]) {
            PCGraphicsRenderTextureActive[i] = 1;
            return &g_unk00b10e58[i];
        }
    }
    PCGraphicsError();
    return NULL;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
ColourTarget_6ca490 *PCGraphicsCreateColourTargetFormat(u32 divisor, i32 format, i32 samples) {
    u32 height = g_unk009cbe14 / divisor;
    u32 width = g_unk009cbe10 / divisor;
    ColourTarget_6ca490 *target = AllocColourTarget_6ca490();
    PCGraphicsInitRenderTexture(target, width, height, format, 1, 0, samples);
    target->flags = (target->flags & ~0x2400) | 0x1b00;
    return target;
}

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
ColourTarget_6ca490 *Unk006ca510(i32 w, i32 h, i32 levels) {
    i32 usage = PCGraphicsFormatFromD3d(g_unk009cbe18);
    nueffecttex_s *tex = NuEffectTexAlloc();
    PCGraphicsInitRenderTexture(tex, w, h, levels, 1, 0, usage);
    ColourTarget_6ca490 *target = (ColourTarget_6ca490 *)tex;
    target->flags = (target->flags & 0xffffdbff) | 0x1b00;
    return target;
}

void PCGraphicsResizeEffectTextureToScreen(Unklb1x_6e4_dd0Tex *texture, u32 divisor, i32 levels) {
    PCGraphicsResizeEffectTexture(texture, g_unk009cbe10 / divisor, g_unk009cbe14 / divisor, levels);
}

void Unk_006ca5f0(Unklb1x_6e4_dd0Tex *texture, i32 width, i32 height, i32 levels) {
    PCGraphicsResizeEffectTexture(texture, width, height, levels);
}

static void PCGraphicsBindStageTexture(u32 stage, StageTexView *texture) {
    if (texture != 0) {
        const u32 *tuple = &texture->flags;
        if ((u32)PCDeviceSamplerInvalidation[stage][0] != tuple[0] || (u32)PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
            PCGraphicsSetSamplerTuple(stage, tuple);
        }
        PCDeviceSetTexture(stage, texture->resource);
    } else {
        PCDeviceSetTexture(stage, 0);
    }
}

void NuMainFilter::initTextureResources(i32 width, i32 height) {
    if (g_unk00920825) {
        NuMainFilterGen::initTextureResources(width, height);
    }
    attachment.Unk006bf0f0(g_unk029ddcf8, 0, 0);
}

void NuMainFilter::destroyTextureResources() {
    if (g_unk00920825) {
        NuMainFilterGen::destroyTextureResources();
    }
    attachment.Unk006bf090();
}

class NuMotionAccumFilterGen : public NuPostFilter {
  public:
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();

    i32 program;                         // 0x08
    nueffecttex_s *accumulation_texture; // 0x0c
};

class NuMotionAccumFilter : public NuMotionAccumFilterGen {
  public:
    virtual void initTextureResources(i32 width, i32 height);
    virtual void render();

    u8 pad10[0xac - 0x10];
    nueffecttex_s *texture; // 0xac
};

extern u8 g_pc_surface_registry_init;

PC_EFFECT_SURFACE::PC_EFFECT_SURFACE() {
    texture = 0;
    owns_texture = 0;
    surface = 0;
    level = 0;
    face = 0;
    width = 0;
    height = 0;
    registry_index = -1;
    Reset();
    if (g_pc_surface_registry_init == 0) {
        memset(PcSurfaceRegistry, 0, sizeof(PcSurfaceRegistry));
        g_pc_surface_registry_init = 1;
    }
    for (i32 i = 0; i != 256; i++) {
        if (PcSurfaceRegistry[i] == NULL) {
            PcSurfaceRegistry[i] = this;
            registry_index = (i16)i;
            return;
        }
    }
}

PC_EFFECT_SURFACE::~PC_EFFECT_SURFACE() {
    Reset();
    PcSurfaceRegistry[registry_index] = NULL;
}

NuProcessColourFilter::NuProcessColourFilter() {
}

class NuSSAOFilterGen : public NuPostFilter {
  public:
    NuSSAOFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program; // 0x08
};

class NuSSAOFilter : public NuSSAOFilterGen {
  public:
    NuSSAOFilter();
    ~NuSSAOFilter();
    virtual void initResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    u8 pad0c[0x14 - 0xc];
    i32 sample_count; // 0x14

    struct {
        f32 x, y, z, w;
    } samples[8]; // 0x18
};

#define D3DRS_FOGTABLEMODE 35

#define D3DRS_FOGENABLE 28

extern f32 g_rndr_global_specular;

struct VtxElem {
    u16 stream;
    u16 offset;
    unsigned char type;
    unsigned char method;
    unsigned char usage;
    unsigned char usage_index;
};

VtxElem g_unk00972db4[7] = {{0, 0, 3},           {1, 0, 3, 0, 0, 1},  {1, 16, 3, 0, 0, 2}, {1, 32, 3, 0, 0, 3},
                            {1, 48, 3, 0, 0, 4}, {1, 64, 3, 0, 0, 5}, {255, 0, 17}};

struct Unk6f9030Peel {
    f32 step;       // 0x00
    f32 ratio;      // 0x04
    f32 end;        // 0x08
    i32 unk0c;      // 0x0c
    i32 only_layer; // 0x10
    i32 max_layers; // 0x14
};

Unk6f9030Peel g_unk00972dec = {0.1f, 1.35f, 20.0f, -1, -1, 50};
Unk6f9030Peel g_unk00972e04 = {0.1f, 1.35f, 20.0f, -1, -1, 50};

f32 RndrStateTransformScale = 1.0f;

u32 NuDebrisIdealDynamicVBSize = 0x40000;

f32 NuPrimXScale = 1.0f;

DLMtx g_unk00972ef8 = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};

f32 NuPrimYScale = 1.0f;

u32 g_unk00972f3c = 0x80000;

nuvec4_s g_unk009732e0 = {{{1.0f, 1.0f, 1.0f}}, 1.0f};
nuvec4_s g_unk009732f0 = {{{1.0f, -1.0f, 1.0f}}, 1.0f};

i32 g_unk00973300 = -1;
i32 PS2_VREZ_W = 640;
i32 PS2_VREZ_H = 224;
i32 g_unk0097330c = 4096;
i32 g_unk00973310 = 4096;

f32 g_unk00973314 = 0.015f;

u32 g_unk00973318 = 0x80808080;
u32 g_unk0097331c = 0x80808080;

i32 g_unk0097332c = 1103101952;
i32 g_unk00973330 = 1103101952;
i32 g_unk00973338 = 0x2800000;

void (**CurrentItemTable)(void *) = PCDisplayItemHandlerPrefix;
void FUN_006cc840(struct RndrMaterial6cc840 *);
void Unk_006cbb10(struct Unklb1x006f50a0Item *);
void FUN_006c29f0(void *);
void NuRndrSetFaceOnState(f32 *);
void NuDisplayListDrawFaceOn(void *);
extern "C" void NuDisplayListFaceOnTransform(void *);

void Unk_006c25b0(struct Unk006c25b0Prim *);
void FUN_006c2dd0(f32 *);
void NuDisplayListSkinPalette(void *);
void NuRndrSetVec006ec7f0(struct RndrVec5View *);
void FUN_006c30e0(const struct Unklb1x006e5de0State *);
void NuDisplayListDrawDebris(void *);
void Unk_006c33c0(void);
void RndrSetTextures006c32c0(i32 *);
void RndrSetTextures006c3340(struct RndrTexParams006c3340_6c3340 *);
void Unk_006c3130(i32);
void NuRndrSetSize(struct RndrSizePacket *);

void (*PCDisplayItemHandlerPrefix[50])(void *) = {(void (*)(void *))FUN_006cc840,
                                                  NULL,
                                                  (void (*)(void *))Unk_006cbb10,
                                                  FUN_006c29f0,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  (void (*)(void *))Unk_006cbb10,
                                                  (void (*)(void *))NuRndrSetFaceOnState,
                                                  NULL,
                                                  NULL,
                                                  NuDisplayListDrawFaceOn,
                                                  NuDisplayListFaceOnTransform,
                                                  NULL,
                                                  NULL,
                                                  (void (*)(void *))Unk_006c25b0,
                                                  (void (*)(void *))FUN_006c2dd0,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  (void (*)(void *))Unk_006cbb10,
                                                  NuDisplayListSkinPalette,
                                                  (void (*)(void *))Unk_006c87d0,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  (void (*)(void *))NuRndrSetVec006ec7f0,
                                                  (void (*)(void *))FUN_006c30e0,
                                                  NuDisplayListDrawDebris,
                                                  NULL,
                                                  NuDisplayListVertexGroups,
                                                  NuDisplayListVertexOffsets,
                                                  (void (*)(void *))FUN_006c67c0,
                                                  NULL,
                                                  (void (*)(void *))Unk_006c33c0,
                                                  (void (*)(void *))RndrSetTextures006c32c0,
                                                  (void (*)(void *))RndrSetTextures006c3340,
                                                  (void (*)(void *))Unk_006c3130,
                                                  (void (*)(void *))NuRndrSetSize};

void FUN_006ccde0(struct Unk6ccde0Mtl *);
void NuDisplayListShadowTransform(void *);
void NuDisplayListShadowTransformTranspose(void *);

void (*PCDisplayShadowItemHandlers[50])(void *) = {(void (*)(void *))FUN_006ccde0,
                                                   NULL,
                                                   (void (*)(void *))Unk_006cbb10,
                                                   NuDisplayListShadowTransform,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   (void (*)(void *))Unk_006cbb10,
                                                   NuDisplayListShadowTransformTranspose,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   (void (*)(void *))Unk_006cbb10,
                                                   NuDisplayListSkinPalette,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NuDisplayListVertexGroups,
                                                   NuDisplayListVertexOffsets,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   (void (*)(void *))NuRndrSetSize};

i32 PCClipExtentsEnabled = 1;

f32 g_unk009734d4 = 0.1f;

Unk006f1ff0Entry *g_unk009734d8 = g_unk029944d8;

u32 ClipOutcodeMask32[4] = {32, 32, 32, 32};
u32 ClipOutcodeMask16[4] = {16, 16, 16, 16};
u32 ClipOutcodeMask1[4] = {1, 1, 1, 1};
u32 ClipOutcodeMask2[4] = {2, 2, 2, 2};
u32 ClipOutcodeMask8[4] = {8, 8, 8, 8};
u32 ClipOutcodeMask4[4] = {4, 4, 4, 4};

f32 ClipOutcodeMinusOne[4] = {-1.0f, -1.0f, -1.0f, -1.0f};
f32 g_unk00973550[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 ClipFarLimits[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk00973570[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk00973580[4] = {1.0f, 1.0f, 1.0f, 1.0f};

i32 FrameShaderMaterialFirstCall = 1;

f32 g_unk00973684[4] = {1.0f, 1.0f, 1.0f, 1.0f};

i32 g_unk00973694 = -1;

f32 g_unk00973700 = 1.0f;
f32 g_unk00973704 = 0.99f;
f32 g_unk00973708 = 12.0f;
f32 g_unk0097370c = 0.5f;
f32 g_unk00973710 = 1.0f;
f32 g_unk00973714 = -1.0f;
f32 g_unk00973754 = 4e+04f;

i32 g_unk00973758 = 1;
i32 g_unk0097375c = 0;

f32 FrameMaterialAnimationSpeed = 1.0f;
extern "C" void PCDeviceCreateVertexDeclaration(const VtxElem *elements, void **decl);

void MovieGrab_CreateQuadVB(void);
void FUN_006cb5c0(void);
void FUN_006fb910(int, int);

class CD3DCoreFilter {
  public:
    void FUN_lb1x0052b0e0(char flag);
    void FUN_00525220();
    void FUN_00525ed0(char flag);
    void FUN_005235f0();
    i32 FUN_005234f0();
    void FUN_00525310(struct RtView *target, i32 index);
    void SetDepthSurfaceFrom(struct D3DSurfaceHolder *holder);
    void DrawGrid();
};

void Unk_006c0e40(i32 *width, i32 *height);
extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);
extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);
extern u32 g_unk00864eb8[];
extern u32 g_unk00866570[];
extern u32 g_unk008656e8[];
extern u32 g_unk00867528[];
extern u32 g_unk00867338[];
extern void *g_unk029f2588;
extern void *g_unk029f258c;
extern void *g_unk029f25a0;
extern void *g_unk029f25a4;
extern void *g_unk029f25a8;
extern void *g_unk029f25ac;
extern void *g_unk029f25b0;
extern void *g_unk029f25b4;

struct Unk6ca7b0Tex {
    void *tex;
    char pad4[0x1c];
    u32 sampler[2];
};

struct Unk6f3d80Fx {
    char pad0[0x20];
    u32 flags;
};

class CD3DCoreB {
  public:
    void FUN_00523ee0(char a, char b, i32 mode);
    void FUN_00523540(char *target, int filter);
    void FUN_005235f0();
};

extern f32 g_unk0097370c, g_unk00973708, g_unk00973704;
extern char g_unk029df4b0;
extern void *g_nutex_029ddcc8;
extern void *g_nutex_029ddccc;

struct Unk6d04c0Sampler {
    u32 low : 8;
    u32 address_u : 3; // 8
    u32 pad11 : 6;
    u32 min_filter : 3; // 17
};

// saga's GRAPHICS_SAMPLER_FILTER_PAIR: mag and mip stored as one field
struct Unk6f87d0FilterPair {
    u32 : 20;
    u32 mag_mip_filter : 6; // 20
};

static __forceinline void SetStageFilter6d04c0(StageTexView *texture, u32 min, u32 mag) {
    ((Unk6d04c0Sampler *)&texture->flags)->min_filter = min;
    ((Unk6f87d0FilterPair *)&texture->flags)->mag_mip_filter = mag;
}

struct Unk6f87d0AddressV {
    u32 : 11;
    u32 address_v : 3; // 11
};

static __forceinline void SetStageAddress6d04c0(StageTexView *texture, u32 u, u32 v) {
    ((Unk6d04c0Sampler *)&texture->flags)->address_u = u;
    ((Unk6f87d0AddressV *)&texture->flags)->address_v = v;
}

static __forceinline void BindStage6f7080(u32 stage, StageTexView *texture) {
    const u32 *tuple = &texture->flags;
    if ((u32)PCDeviceSamplerInvalidation[stage][0] != tuple[0] || (u32)PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
        PCGraphicsSetSamplerTuple(stage, tuple);
    }
    PCDeviceSetTexture(stage, texture->resource);
}

static __forceinline void BindStageChecked6f7080(u32 stage, StageTexView *texture) {
    if (texture != 0) {
        BindStage6f7080(stage, texture);
    } else {
        PCDeviceSetTexture(stage, 0);
    }
}

void NuEdgeAAFilter::render() {
    Unk6ca7b0Tex *tex = (Unk6ca7b0Tex *)g_unk009cc3bc;
    f32 c[8];
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523540((char *)&attachment, 2);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006bdb60((void **)program);
    {
        i32 w = 0;
        i32 h = 0;
        Unk_006c0e40(&w, &h);
        c[0] = g_unk0097370c / (f32)(u32)w;
        c[1] = g_unk0097370c / (f32)(u32)h;
    }
    c[2] = g_unk00973708;
    c[3] = (f32)(g_unk029df4b0 == 0);
    c[4] = g_unk00973704;
    c[5] = g_unk00973700;
    c[6] = 0.0f;
    c[7] = 0.0f;
    PCDeviceSetPixelShaderConstantsF(0, c, 2);
    SetStageFilter6d04c0((StageTexView *)g_unk029ddcf8, 2, 2);
    BindStageChecked6f7080(0, (StageTexView *)tex);
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_005235f0();
    PCDeviceSetTexture(0, 0);
}

i32 FUN_006ca930(void) {
    g_unk029f2530 = 1;
    g_unk029f2584 = 0;
    g_unk029f2588 = 0;
    g_unk029f258c = 0;
    g_unk029f2594 = 0;
    g_unk029f2598 = 0;
    g_unk029f259c = 0;
    g_unk029f25a0 = 0;
    g_unk029f25a8 = 0;
    g_unk029f25a4 = 0;
    g_unk029f25ac = 0;
    g_unk029f25b0 = 0;
    g_unk029f25b4 = 0;
    g_nuInstSurfGeomUnk029f25b8 = 0;
    g_nuInstSurfGeomUnk029f25bc = 0;
    g_nuInstSurfGeomUnk029f25b8 = Unk006ca490(1, 1, 10);
    g_nuInstSurfGeomUnk029f25bc = Unk006ca490(1, 1, 4);
    PCDeviceCreateVertexShader(g_unk00864eb8, &g_unk029f25a0);
    PCDeviceCreatePixelShader(g_unk00866570, &g_unk029f25a4);
    PCDeviceCreatePixelShader(g_unk008656e8, &g_unk029f25a8);
    PCDeviceCreatePixelShader(g_unk00867528, &g_unk029f25ac);
    PCDeviceCreatePixelShader(g_unk00867338, &g_unk029f25b0);
    PCDeviceCreateVertexDeclaration(g_unk00972db4, &g_unk029f25b4);
    return 1;
}

struct Unk006cb350Job {
    i32 a;
    i32 b;
    u32 c;
    i32 d;
};

struct Unk006f4920Arg {
    char pad0[4];
    i32 count;
    u32 count2;
};

extern i32 g_unk029f2590;
extern i32 g_unk029f3b24;

static inline void Unk006caa10Scale(NUVEC &o, const NUVEC &a, f32 scale) {
    o.x = a.x * scale;
    o.y = a.y * scale;
    o.z = a.z * scale;
}

static inline void Unk006f3fe0Add(NUVEC &o, const NUVEC &a, const NUVEC &b) {
    o.x = a.x + b.x;
    o.y = a.y + b.y;
    o.z = a.z + b.z;
}

struct Unk006caa10Vec {
    NUVEC xyz;
    f32 w;
};

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.
struct __declspec(align(16)) Unk006caa10VecA : Unk006caa10Vec {
    Unk006caa10VecA() {
    }

    Unk006caa10VecA operator+(const Unk006caa10VecA &other) const {
        Unk006caa10VecA sum;
        Unk006f3fe0Add(sum.xyz, xyz, other.xyz);
        return sum;
    }

    Unk006caa10VecA operator*(f32 scale) const {
        Unk006caa10VecA product;
        Unk006caa10Scale(product.xyz, xyz, scale);
        return product;
    }
};

struct Unk006caa10Record {
    Unk006caa10Vec rows[3];
    f32 u, v;
    NUVEC weights;
    u8 bones[3];
    u8 unknown_47;
};

struct Unk006caa10Morph {
    u32 count;
    u32 unknown_04;
    Unk006caa10Vec *vectors;
};

struct Unk006caa10Source {
    char pad0[0xc];
    u32 morph_sets;
    char pad10[4];
    Unk006caa10Record *records;
    Unk006caa10Morph *morphs;
};

struct Unk006caa10Out {
    Unk006caa10Vec rows[4];
};

struct Unk006caa10Job {
    i32 unknown_00;
    u32 begin;
    u32 end;
    i32 done;
};

extern "C" void NuVecScale(NUVEC *out, NUVEC *v, f32 s);

static inline NUMTX *Unk006f3fe0Bone(NUMTX *palette, NUMTX *identity, u8 bone) {
    return bone < 0xff ? &palette[bone] : identity;
}

static inline void Unk006caa10Rotate(Unk006caa10VecA &o, const Unk006caa10Vec &v, const NUMTX &m) {
    f32 x = (v.xyz.x * m.m00) + (v.xyz.y * m.m10) + (v.xyz.z * m.m20);
    f32 y = (v.xyz.x * m.m01) + (v.xyz.y * m.m11) + (v.xyz.z * m.m21);
    o.xyz.z = (v.xyz.x * m.m02) + (v.xyz.y * m.m12) + (v.xyz.z * m.m22);
    o.xyz.x = x;
    o.xyz.y = y;
}

i32 __stdcall FUN_006caa10(void *a) {
    Unk006caa10Job *job = (Unk006caa10Job *)a;
    __declspec(align(16)) NUMTX identity;
    i32 morph_count;

    NuMtxCopyInline((f32 *)&identity, g_unk0093b7d0);
    morph_count = 0;
    if (g_unk029f258c != 0 && ((Unk006caa10Source *)g_unk029f2584)->morph_sets > 0) {
        morph_count = ((Unk006caa10Source *)g_unk029f2584)->morphs->count;
    }
    for (u32 i = job->begin; i < job->end; ++i) {
        Unk006caa10Record *input = &((Unk006caa10Source *)g_unk029f2584)->records[i];
        if (morph_count == 0 && input->bones[0] == 0xff && input->bones[1] == 0xff && input->bones[2] == 0xff) {
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[0] = input->rows[0];
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[1] = input->rows[1];
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[2] = input->rows[2];
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].xyz.x = input->u;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].xyz.y = input->v;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].xyz.z = 0.0f;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].w = 0.0f;
        } else {
            Unk006caa10Vec point = input->rows[0];
            for (i32 j = 0; j < morph_count; ++j) {
                NUVEC delta;
                Unk006caa10Morph *morph = ((Unk006caa10Source *)g_unk029f2584)->morphs;
                Unk006caa10Vec *target = morph->vectors;
                f32 weight = (*(f32 **)g_unk029f258c)[j + 2];
                NuVecScale(&delta, &target[i * morph_count + j].xyz, weight);
                NuVecAdd(&point.xyz, &point.xyz, &delta);
            }
            NUMTX *palette = (NUMTX *)g_unk029f2588;
            NUMTX *matrices[3];
            matrices[0] = Unk006f3fe0Bone(palette, &identity, input->bones[0]);
            matrices[1] = Unk006f3fe0Bone(palette, &identity, input->bones[1]);
            matrices[2] = Unk006f3fe0Bone(palette, &identity, input->bones[2]);
            NUVEC *position = &point.xyz;
            const NUVEC &weights = input->weights;
            Unk006caa10VecA t0;
            Unk006caa10VecA t1;
            Unk006caa10VecA t2;
            NuVecMtxTransform(&t0.xyz, position, matrices[0]);
            NuVecMtxTransform(&t1.xyz, position, matrices[1]);
            NuVecMtxTransform(&t2.xyz, position, matrices[2]);
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[0] = t0 * weights.x + t1 * weights.y + t2 * weights.z;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].xyz.x = input->u;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].xyz.y = input->v;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].xyz.z = 0.0f;
            ((Unk006caa10Out *)g_unk029f3b28)[i].rows[3].w = 0.0f;
            if (g_unk029f2590) {
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[1].xyz.x = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[1].xyz.y = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[1].xyz.z = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[1].w = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[2].xyz.x = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[2].xyz.y = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[2].xyz.z = 0.0f;
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[2].w = 0.0f;
            } else {
                Unk006caa10Rotate(t0, input->rows[1], *matrices[0]);
                Unk006caa10Rotate(t1, input->rows[1], *matrices[1]);
                Unk006caa10Rotate(t2, input->rows[1], *matrices[2]);
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[1] = t0 * weights.x + t1 * weights.y + t2 * weights.z;
                Unk006caa10Rotate(t0, input->rows[2], *matrices[0]);
                Unk006caa10Rotate(t1, input->rows[2], *matrices[1]);
                Unk006caa10Rotate(t2, input->rows[2], *matrices[2]);
                ((Unk006caa10Out *)g_unk029f3b28)[i].rows[2] = t0 * weights.x + t1 * weights.y + t2 * weights.z;
            }
        }
    }
    job->done = 1;
    return 1;
}

void __stdcall FUN_006bfc10(Unk006cb350Job *j);

i32 __stdcall FUN_006bfde0(Unk006cb350Job *j);

bool FUN_006cb350(Unk006f4920Arg *arg, void *b, void *c, bool d) {
    if (arg->count > g_unk029f3b24 || g_unk029f3b28 == 0) {
        PCGraphicsError();
        return false;
    }
    g_unk029f2584 = (Unk006bfc10Geom *)arg;
    g_unk029f2588 = b;
    g_unk029f258c = c;
    g_unk029f2590 = d;
    NuMovieGrabRunThreads(0, arg->count, 200, FUN_006caa10);
    if (d) {
        Unk006cb350Job j;
        j.a = 0;
        j.b = 0;
        j.c = arg->count2;
        j.d = -1;
        FUN_006bfc10(&j);
        j.a = 0;
        j.b = 0;
        j.c = arg->count;
        j.d = -1;
        FUN_006bfde0(&j);
    }
    return true;
}

void FUN_006cb410(i32 mode) {
    switch (mode) {
        case 1:
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525ed0(0);
            break;
        case 2:
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525ed0(1);
            break;
        case 3:
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525220();
            break;
        default:
            PCGraphicsError();
            break;
    }
    g_unk029ddd10 = mode;
    {
        i32 width = 0;
        i32 height = 0;
        Unk_006c0e40(&width, &height);
        g_nutex_viewport.X = 0;
        g_nutex_viewport.Y = 0;
        g_nutex_viewport.Width = width;
        g_nutex_viewport.Height = height;
        g_nutex_viewport.MinZ = 0.0f;
        g_nutex_viewport.MaxZ = 1.0f;
    }
    NuVpSubmit(&g_nutex_viewport);
}

// The render texture, only the fields used here.
struct Unk6cb4b0Tex {
    char pad0[4];
    u16 width;  // 0x04
    u16 height; // 0x06
    char pad8[0x14 - 0x8];
    i32 kind; // 0x14
};

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006cb4b0(Unk6cb4b0Tex *color, Unk6cb4b0Tex *depth, u32 level) {
    if (color) {
        g_unk_029deeb8.Attach((GRAPHICS_RENDER_TEXTURE *)color, level, 0);
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525310((RtView *)&g_unk_029deeb8, 0);
    } else {
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525310(0, 0);
    }
    if (depth) {
        if (depth->kind == 2) {
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005234f0();
        } else {
            g_unk_029dee7c.Attach((GRAPHICS_RENDER_TEXTURE *)depth, level, 0);
            ((CD3DCoreFilter *)&PCDeviceBackend)->SetDepthSurfaceFrom((D3DSurfaceHolder *)&g_unk_029dee7c);
        }
    } else {
        ((CD3DCoreFilter *)&PCDeviceBackend)->SetDepthSurfaceFrom(0);
    }
    if (g_unk029ddd10 != 4) {
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525310(0, 1);
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525310(0, 2);
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_00525310(0, 3);
    }
    g_unk_029ddd14 = (Unk006c0e40Surface *)color;
    g_unk029ddd18 = depth;
    if (color) {
        SetVp6c87d0(0, 0, color->width, color->height);
    } else if (depth) {
        SetVp6c87d0(0, 0, depth->width, depth->height);
    }
    g_unk029ddd10 = 4;
}

struct UnkIBuf;

struct UnkIBufVtbl {
    void *pad0[2];
    u32(__stdcall *Release)(UnkIBuf *self);
    void *pad3[8];
    i32(__stdcall *Lock)(UnkIBuf *self, u32 offset, u32 size, void **data, u32 flags);
    i32(__stdcall *Unlock)(UnkIBuf *self);
};

struct UnkIBuf {
    UnkIBufVtbl *vtbl;
};

extern UnkIBuf *g_unk029ddd34;

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void FUN_006cb5c0(void) {
    u16 *indices;
    i32 i;
    u32 base;

    if (g_unk029ddd30 != 0) {
        ((UnkIBuf *)g_unk029ddd30)->vtbl->Release((UnkIBuf *)g_unk029ddd30);
        g_unk029ddd30 = 0;
    }
    if (g_unk029ddd34 != 0) {
        g_unk029ddd34->vtbl->Release(g_unk029ddd34);
        g_unk029ddd34 = 0;
    }
    PCDeviceReleaseTexture(&g_unk029ddd30);
    PCDeviceCreateVertexBuffer(0x30000, 0x208, 0, 0, (void **)&g_unk029ddd30);
    MovieGrab_CreateQuadVB();
    PCDeviceCreateIndexBuffer(0xc000, 0, 0x65, 1, (void **)&g_unk029ddd34, 0);
    if (g_unk029ddd34->vtbl->Lock(g_unk029ddd34, 0, 0, (void **)&indices, 0) < 0) {
        return;
    }
    base = 0;
    for (i = 0; i < 0x1000; ++i) {
        *indices++ = (u16)base;
        *indices++ = (u16)(base + 1);
        *indices++ = (u16)(base + 2);
        *indices++ = (u16)base;
        *indices++ = (u16)(base + 2);
        *indices++ = (u16)(base + 3);
        base += 4;
    }
    g_unk029ddd34->vtbl->Unlock(g_unk029ddd34);
}

struct Unk006f4a80Core {
    void FUN_lb1x0052d130(void *rt, i32 index);
    void SetDepthSurfaceFrom(void *holder);
    i32 FUN_005234f0();
};

struct Unk006cb4b0Surf {
    void Set(void *tex, u32 lvl, char owns);
};

struct Unk006cb4b0Vp {
    i32 x, y, w, h;
    f32 minz, maxz;
};

struct Unk006cb4b0Tex {
    char pad0[4];
    u16 width;
    u16 height;
    char pad8[0xc];
    i32 kind;
    char pad1c[0x18];
    i32 f30;
};

void FUN_006cb6d0(int a, int b) {
    VtxElem elems[2] = {{0, 0, 2, 0, 0, 0}, {0xff, 0, 0x11, 0, 0, 0}};
    PCDeviceCreateVertexDeclaration(elems, &g_unk029ddd2c);
    MovieGrab_CreateQuadVB();
    FUN_006cb5c0();
    FUN_006fb910(a, b);
}

i32 NuRndrSetAmbientLightSpecular(const NUVEC4 *colour) {
    g_rndr_global_specular = colour->w;
    PCGlobalLightingState = *(const NUVEC *)colour;
    PCRndrAmbientR = colour->x;
    PCRndrAmbientG = colour->y;
    PCRndrAmbientB = colour->z;
    PCRndrGlobalId += 1;
    PCRndrAmbientId += 1;
    PCRndrAmbientFlag = 0;
    return 0;
}

struct PartScene_s;

struct PartList_s {
    PartScene_s *scene;
    i32 material_id;
    u8 pad0[0x14 - 8];
    Unk006f16d0Cmd *mtl_last;
    u8 *dynamic_geometry;
    u8 pad1[0x24 - 0x1c];
    u8 *items;
};

struct RndrListState;

struct RndrList {
    u8 pad0[8];
    RndrListState *state; // 0x08
};

struct RndrListState {
    u8 pad0[0xa];
    u16 id0a;
    i32 global_id; // 0x0c
    u16 id10;
    u8 pad12[6];
    u16 id18;
    u16 id1a;
    u16 id1c;
    u16 id1e;
    u16 id20;
};

void *FUN_006c1d80(NUGLOBALRNDRSTATE *g);

struct Unklb1x006f1620List;
struct Unklb1x006f16a0Cmd;

struct Unklb1x006f1620List {
    u8 pad0[0x14 - 0x0];
    Unklb1x006f16a0Cmd *mtl_last; // 0x14
    u8 *dynamic_geometry;         // 0x18
};

struct Unklb1x006f16a0Cursor;

struct Unklb1x006f16a0Cursor {
    u8 *p; // 0x00
};

typedef struct nutime_s NUTIME;
typedef struct nupadrec_s NUPADREC;
typedef struct nuapi_s NUAPI;
extern "C" NUAPI nuapi;

void *FUN_006c1f40(NUGLOBALRNDRSTATE *o);
void *FUN_006c1e80(NUGLOBALRNDRSTATE *o_);
void *FUN_006c1f10(NUGLOBALRNDRSTATE *o_);
void *DisplayListBuildVertexGroupPacket(void *unused);

struct Unklb1x006f4d30Blk {
    u32 w[8]; // 0x00
};

struct Blk8;
extern Blk8 g_unk029f23a8;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006cb7a0(PartList_s *list_in, void *global_in) {
    RndrList *list = (RndrList *)list_in;
    NUGLOBALRNDRSTATE *global = (NUGLOBALRNDRSTATE *)global_in;
    if (global == 0) {
        return;
    }
    if (list->state->global_id == (*(i32 *)&global->unknown_000c)) {
        return;
    }
    if ((*(i16 *)&list->state->id10) != global->lights_id_10) {
        if ((*(void **)&global->lights_id) == 0) {
            (*(void **)&global->lights_id) = FUN_006c1d80(global);
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0x94, (*(void **)&global->lights_id));
        (*(i16 *)&list->state->id10) = global->lights_id_10;
    }
    if ((*(i16 *)&list->state->id18) != (*(i16 *)&global->global_state_ptr)) {
        if (global->camera_packet_cache_1f0 == 0) {
            DLMtx projection;
            Unklb1x006f16a0Cursor *cursor;
            f32 *viewport;
            memset(&projection.m[1], 0, sizeof(projection) - sizeof(f32));
            projection.m[0] = global->projection_m00;
            projection.m[5] = global->projection_m11;
            projection.m[10] = global->projection_m22_23c;
            projection.m[11] = global->projection_m23;
            projection.m[14] = global->projection_m32;
            projection.m[15] = global->projection_m33;
            ((Unklb1x006f16a0Cursor *)NuDisplayListStreamCursor)->p =
                (u8 *)(((u32)((Unklb1x006f16a0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15u);
            cursor = ((Unklb1x006f16a0Cursor *)NuDisplayListStreamCursor);
            global->camera_packet_cache_1f0 = cursor->p;
            *(i32 *)cursor->p = ((i16)(*(i16 *)&global->global_state_ptr) + 5) * ((*(i32 *)&global->unknown_000c) + 13) + nuapi.frame_count;
            cursor->p += 4;
            *(DLMtx *)cursor->p = *(DLMtx *)&(*(struct numtx_s *)&global->camera_matrix_1f4);
            cursor->p += 0x40;
            *(DLMtx *)cursor->p = projection;
            cursor->p += 0x40;
            viewport = (f32 *)cursor->p;
            *viewport++ = global->viewport_268[0];
            cursor->p = (u8 *)viewport;
            *viewport++ = global->viewport_268[1];
            cursor->p = (u8 *)viewport;
            *viewport++ = global->viewport_268[2];
            cursor->p = (u8 *)viewport;
            *viewport++ = global->viewport_268[3];
            cursor->p = (u8 *)viewport;
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0x9a, global->camera_packet_cache_1f0);
        (*(i16 *)&list->state->id18) = (*(i16 *)&global->global_state_ptr);
    }
    if ((*(i16 *)&list->state->id1a) != global->fog_id_1a) {
        if (global->fog_packet_cache_24c == 0) {
            global->fog_packet_cache_24c = FUN_006c1f40(global);
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0xa6, global->fog_packet_cache_24c);
        (*(i16 *)&list->state->id1a) = global->fog_id_1a;
    }
    if ((*(i16 *)&list->state->id0a) != global->konst_id_a) {
        if (((void *)global->fog_state_word) == 0) {
            (*(void **)&global->fog_state_word) = FUN_006c1e80(global);
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0xa5, ((void *)global->fog_state_word));
        (*(i16 *)&list->state->id0a) = global->konst_id_a;
    }
    if ((*(i16 *)&list->state->id1e) != global->konst_id) {
        if ((*(void **)&global->viewport_x) == 0) {
            (*(void **)&global->viewport_x) = FUN_006c1f10(global);
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0xab, (*(void **)&global->viewport_x));
        (*(i16 *)&list->state->id1e) = global->konst_id;
    }
    if ((*(i16 *)&list->state->id1c) != (*(i16 *)&global->texture_slots)) {
        void *packet = DisplayListBuildVertexGroupPacket(global);
        if (packet != 0) {
            (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0xa9, packet);
        }
        (*(i16 *)&list->state->id1c) = (*(i16 *)&global->texture_slots);
    }
    if ((*(i16 *)&list->state->id20) != (*(i16 *)&global->global_id)) {
        if (global->reflection_packet_cache == 0) {
            ((Unklb1x006f16a0Cursor *)NuDisplayListStreamCursor)->p =
                (u8 *)(((u32)((Unklb1x006f16a0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15u);
            Unklb1x006f16a0Cursor *cursor = ((Unklb1x006f16a0Cursor *)NuDisplayListStreamCursor);
            global->reflection_packet_cache = (void *)(((u32)cursor->p + 3) & ~3u);
            cursor->p = (u8 *)((((u32)cursor->p + 3) & ~3u) + 0x20);
            *(Unklb1x006f4d30Blk *)global->reflection_packet_cache = (*(Unklb1x006f4d30Blk *)&g_unk029f23a8);
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0xb1, global->reflection_packet_cache);
        (*(i16 *)&list->state->id20) = (*(i16 *)&global->global_id);
    }
    list->state->global_id = (*(i32 *)&global->unknown_000c);
}

struct RndrGlobal {
    u8 pad0[0xa];
    u16 id0a;
    i32 global_id; // 0x0c
    u16 id10;
    u8 pad12[6];
    u16 id18;
    u16 id1a;
    u16 id1c;
    u16 id1e;
    u16 id20;
    u8 pad22[2];
    void *cache24;
    u8 pad28[0x1f0 - 0x28];
    void *cache1f0;
    DLMtx camera_matrix; // 0x1f4
    f32 proj_m00;        // 0x234
    f32 proj_m11;
    f32 proj_m22;
    f32 proj_m23;
    f32 proj_m32;
    f32 proj_m33;
    void *cache24c;
    u8 pad250[0x26c - 0x250];
    void *cache26c;
    f32 viewport[4]; // 0x270
    u8 pad280[4];
    void *cache284;
    u8 pad288[0x298 - 0x288];
    void *cache298;
};

struct Unk006f4d60Blk {
    u32 w[8];
};

struct Unk006cbab0State {
    u8 pad0[0xc];
    i32 f0c;
    u8 pad10[0xc];
    i16 f1c;
};

struct Unk006cbab0List {
    u8 pad0[8];
    Unk006cbab0State *state;
};

void Unk_006cbab0(Unk006cbab0List *list, Unk006cbab0State *src) {
    if (src == 0) {
        return;
    }
    if (list->state->f0c != src->f0c) {
        if (list->state->f1c != src->f1c) {
            void *packet = DisplayListBuildVertexGroupPacket(src);
            if (packet != 0) {
                NuDisplayListLinkItem((Unk006c8130List *)list, 0xa9, packet);
            }
            list->state->f1c = src->f1c;
        }
        list->state->f0c = src->f0c;
    }
}

struct Unklb1x006f50a0Item;

struct Unklb1x006f50a0Item {
    i32 type;            // 0x00
    i32 primitive_count; // 0x04
    u16 stride;          // 0x08
    u8 pada[0x14 - 0xa];
    i32 first;                 // 0x14
    u32 count;                 // 0x18
    u32 start_index;           // 0x1c
    void *indices;             // 0x20
    void *vertices;            // 0x24
    u32 flags;                 // 0x28
    void **morph;              // 0x2c
    struct Unk_VtObj *dynamic; // 0x30
    void *source;              // 0x34
};

char *FUN_0066a6a0(void);

void FUN_006c3140(void);
extern "C" void PCDeviceSetIndices(void *indices);

struct PCSettingsManager {
    i32 file_version;
    char path[0x400];
    const char *p404;
    u8 f408;
    u8 gap409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 gap429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 gap43a[0x43c - 0x43a];
    i32 f43c;
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 gap44d[0x450 - 0x44d];
    bool invert_y;
    bool vibration;
    bool f452;
    bool bloom_enabled;
    bool f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457[0x458 - 0x457];
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    u8 f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool allow_vendor_extensions;
    u8 use_hires;
    u8 use_hires_pending;
    u8 f477;
    u8 f478;
};

extern PCSettingsManager g_PCSettings;

extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void Unk_006cbb10(Unklb1x006f50a0Item *item) {
    Unklb1x006efb70Mtl *mtl = (Unklb1x006efb70Mtl *)g_unk029ddcd0;
    if (item == 0 || mtl == 0) {
        return;
    }
    if (!FUN_0066a6a0() && ((Unklb1x006efb70Mtl *)g_unk029ddcd0)->f99 != 0xa8 && ((Unklb1x006efb70Mtl *)g_unk029ddcd0)->f99 != 0xab &&
        !(((Unklb1x006efb70Mtl *)g_unk029ddcd0)->f270 & 0x2000)) {
        return;
    }
    if (item->count == 0) {
        return;
    }
    i32 primitives = item->primitive_count;
    if ((mtl->f26c & 0x4000000) || (mtl->f270 & 0x10000) || (mtl->f270 & 4)) {
        FUN_006c3140();
    }
    if (item->type != 6) {
        PCDeviceSetStreamSource(0, g_unk029d2144, 0, 0x18);
    }
    switch (item->type) {
        case 6: {
            u32 flags = item->flags;
            i32 base = item->first;
            if (flags & 0xf000) {
                PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
                PCDeviceSetStreamSource(1, item->morph[g_rndr_size_c], 0, 0xc);
                PCDeviceSetStreamSource(2, item->morph[g_rndr_size_8], 0, 0xc);
                PCDeviceSetIndices(item->indices);
            } else if (flags != 0 && item->source != 0) {
                void *data;
                FUN_005295a0(0, 0, (i32)&data, 0x2000, (Unk_VtObj2 *)item->dynamic);
                PCByteCopy(data, item->source, item->stride * item->count);
                PCDeviceUnlockVertexBuffer(item->dynamic);
                PCDeviceSetStreamSource(0, item->dynamic, 0, item->stride);
                PCDeviceSetIndices(item->indices);
                base = 0;
            } else {
                PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
                PCDeviceSetIndices(item->indices);
            }
            if (!g_PCSettings.use_hires && ((mtl->f44 & 3) == 1 || (mtl->f44 & 3) == 3) &&
                (((mtl->attribs >> 14) & 3) == 0 || ((mtl->attribs >> 14) & 3) == 1) && (mtl->attribs & 0x700000) != 0x100000) {
                PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index, primitives);
                g_unk00973300 = 1;
                PCDeviceSetRenderState(7, 1);
                PCDeviceSetRenderState(0xe, 0);
                PCDeviceSetRenderState(0x17, 4);
                switch ((mtl->attribs >> 20) & 7) {
                    case 0:
                    case 1:
                    case 2:
                        PCDeviceSetRenderState(0x19, 7);
                        break;
                    case 3:
                        PCDeviceSetRenderState(0x19, 5);
                        break;
                    case 4:
                        PCDeviceSetRenderState(0x19, 6);
                        break;
                    case 5:
                        PCDeviceSetRenderState(0x19, 2);
                        break;
                    case 6:
                        PCDeviceSetRenderState(0x19, 4);
                        break;
                    case 7:
                        PCDeviceSetRenderState(0x19, 3);
                        break;
                }
                PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index, primitives);
                FUN_006c63c0(mtl);
            } else {
                PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index, primitives);
            }
            break;
        }
        case 12:
            PCDeviceDrawPrimitive(4, item->first, item->count / 3);
            break;
        case 13:
            if (item->count >= 3) {
                PCDeviceDrawPrimitive(5, item->first, item->count - 2);
            }
            break;
        case 14:
            PCDeviceDrawPrimitive(2, item->first, item->count >> 1);
            break;
        case 15:
            PCDeviceDrawPrimitive(3, item->first, item->count - 1);
            break;
        case 17:
            if (item->count >= 3) {
                PCDeviceDrawPrimitive(6, item->first, item->count - 2);
            }
            break;
        case 18: {
            f32 point_size = 32.0f;
            PCDeviceSetRenderState(0x9a, *(u32 *)&point_size);
            PCDeviceDrawPrimitive(1, item->first, item->count);
            point_size = 1.0f;
            PCDeviceSetRenderState(0x9a, *(u32 *)&point_size);
            break;
        }
    }
}

struct Unklb1x006f50d0Item {
    i32 type;
    i32 primitive_count;
    u16 stride;
    char pad0a[0x14 - 0xa];
    i32 first;
    u32 count;
    u32 start_index;
    void *indices;
    void *vertices;
    u32 flags;
    void **morph;
    struct Unk_VtObj *dynamic;
    void *source;
};

struct Unklb1x006f50d0Mtl {
    char pad0[0x40];
    u32 attribs;
    u32 f44;
    char pad48[0x99 - 0x48];
    u8 f99;
    char pad9a[0x26c - 0x9a];
    u32 f26c;
    u32 f270;
};

static __inline u32 FtoDWlb1x_6f5_0d0(f32 f) {
    return *(u32 *)&f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCFogSetMode(i32 enable, i32 mode) {
    PCFogEnabled = enable != 0;
    PCDeviceSetRenderState(D3DRS_FOGENABLE, PCFogEnabled);
    if (enable) {
        if (mode == 1) {
            PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 1);
        } else {
            PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 3);
        }
    } else {
        PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 0);
    }
}

struct Unk006ce5b0Iter {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    void **Deref();
};

extern unsigned int NuDebrisMaxVertexCount;
extern unsigned int NuDebrisSystemBuffers[8];

void FUN_006c4b70(void);

struct VpDevViewF {
    i32 x, y, width, height;
    f32 f[12];
};

void NuVpUpdate(void);

void NuDebrisViewportInit_006cbf20(void) {
    i32 h = PS2_REZ_H;
    i32 w = PS2_REZ_W;
    ((VpDevViewF *)&vpDevice_29ee680)->f[0] = 0.0f;
    ((VpDevViewF *)&vpDevice_29ee680)->f[1] = 1.0f;
    ((VpDevViewF *)&vpDevice_29ee680)->f[2] = 0.5f;
    ((VpDevViewF *)&vpDevice_29ee680)->f[3] = 0.5f;
    vpDevice_29ee680.height = h << 4;
    vpDevice_29ee680.width = w << 4;
    ((VpDevViewF *)&vpDevice_29ee680)->f[4] = 0.0f;
    ((VpDevViewF *)&vpDevice_29ee680)->f[5] = 0.0f;
    vpDevice_29ee680.x = 0;
    ((VpDevViewF *)&vpDevice_29ee680)->f[6] = 1.0f;
    vpDevice_29ee680.y = 0;
    ((VpDevViewF *)&vpDevice_29ee680)->f[7] = 1.0f;
    vpCurrent = vpDevice_29ee680;
    vport_inval = 1;
    NuVpUpdate();
}

extern u8 g_unk009cc421;
extern void *g_unk029ddcc8; // the address of g_nutex_029ddcc8
extern i32 g_unk029dde68;
extern i32 g_unk029dde6c;
void FUN_006cb410(i32 mode);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006cbfb0(void) {
    f32 white[4];
    i32 i;
    for (i = 0; i != 8; i++) {
        PCDeviceSetTexture(i, 0);
    }
    i32 mode = g_unk029ddd10;
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(7, 0);
    Unk006cb4b0Tex *tex = (Unk006cb4b0Tex *)g_unk009cc3f8;
    if (tex && g_unk009cc421 == 0) {
        FUN_006cb4b0((Unk6cb4b0Tex *)g_unk029ddcfc, 0, 0);
        PCDeviceSetRenderState(0x34, 0);
        PCDeviceSetRenderState(0x34, 1);
        PCDeviceSetRenderState(0x38, 8);
        PCDeviceSetRenderState(0x37, 3);
        PCDeviceSetRenderState(0x39, 0);
        ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
        FUN_006bdb60((void **)g_unk029dde68);
        PCGraphicsBindStageTexture(0, (StageTexView *)g_unk009cc3f8);
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
        PCDeviceSetRenderState(0x34, 0);
    } else {
        if (!tex) {
            tex = (Unk006cb4b0Tex *)g_unk009cc3c8;
        }
        FUN_006cb4b0((Unk6cb4b0Tex *)g_unk029ddcfc, (Unk6cb4b0Tex *)tex, 0);
        u32 flags = 0;
        if (g_unk029ddd10 != 4 || g_unk_029ddd14 != 0) {
            flags = 1;
        }
        PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
        PCDeviceSetRenderState(0x34, 1);
        PCDeviceSetRenderState(0x38, 6);
        PCDeviceSetRenderState(0x37, 1);
        PCDeviceSetRenderState(0x39, 0);
        // Exact, but this spelling is a guess, as in lb1: the bind below reads the
        // variable back right after this store, as if it were another one. With one
        // name the compiler uses the 0 instead.
        g_unk029ddcc8 = 0;
        g_nutex_029ddccc = 0;
        FUN_006bdb60((void **)g_unk029dde6c);
        white[0] = 1.0f;
        white[1] = 1.0f;
        white[2] = 1.0f;
        white[3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, white, 1);
        if (g_PCSettings.shadows_enabled) {
            PCDeviceSetRenderState(0xa8, 1);
            PCDeviceSetRenderState(0x3a, 0x80);
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            if (g_PCSettings.shadows_enabled) {
                PCDeviceSetRenderState(0xa8, 2);
                PCDeviceSetRenderState(0x3a, 0x40);
                ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            }
        }
        if (g_PCSettings.bloom_enabled && g_PCSettings.f452) {
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0x13, 2);
            PCDeviceSetRenderState(0x14, 2);
            PCDeviceSetRenderState(0xab, 1);
            PCDeviceSetRenderState(0xa8, 4);
            {
                f32 c[4];
                c[0] = 1.0f;
                c[1] = 1.0f;
                c[2] = 0.6666667f;
                c[3] = 1.0f;
                PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
            }
            PCDeviceSetRenderState(0x3a, 0x20);
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            {
                f32 c[4];
                c[0] = 1.0f;
                c[1] = 1.0f;
                c[2] = 0.33333334f;
                c[3] = 1.0f;
                PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
            }
            PCDeviceSetRenderState(0x3a, 0x10);
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            PCDeviceSetRenderState(0x1b, 0);
        }
        if (g_PCSettings.f464 == 2) {
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xce, 1);
            PCDeviceSetRenderState(0xcf, 2);
            PCDeviceSetRenderState(0xd0, 2);
            PCDeviceSetRenderState(0xd1, 1);
            PCDeviceSetRenderState(0xa8, 8);
            for (i = 0; i != 4; i++) {
                f32 c[4];
                c[0] = 1.0f;
                c[1] = 1.0f;
                c[2] = 1.0f;
                c[3] = (f32)(1 << i) / 15.0;
                PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
                PCDeviceSetRenderState(0x3a, 1 << i);
                ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            }
            PCDeviceSetRenderState(0x1b, 0);
        }
        PCDeviceSetRenderState(0x3a, -1);
        PCDeviceSetRenderState(0x34, 0);
        ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
    }
    FUN_006cb410(mode);
}

struct Unklb1x_6f5_590Shaders {
    void *vs;
    void *ps;
};

struct Unklb1x_6f5_590Tex {
    void *tex;
    char pad4[0x1c];
    u32 sampler[2];
};

// The same variable under a second name, see FUN_lb1x006f5590.
extern void *g_unk029ddcc8;

void NuInitDebrisRenderer(unsigned int *buffer, unsigned int buffer_end) {
    unsigned int size;
    unsigned int *p;
    NuDebrisMaxVertexCount = NuDebrisIdealDynamicVBSize / 24u;
    size = NuDebrisMaxVertexCount * 24u;
    NuDebrisVertexBufferSize = size;
    p = NuDebrisSystemBuffers;
    do {
        *p = *buffer;
        *buffer += size;
        p++;
    } while (p != NuDebrisSystemBuffers + 8);
    FUN_006c4b70();
}

struct PartScene_s {
    u8 pad0[0x58];
    u8 *material_used[2];
    u8 pad1[0x74 - 0x60];
    u32 render_flags;
};

struct PartPacket_s {
    u8 pad0[0x10];

    struct {
        u8 pad[0x3c];
        PartList_s *display_list;
    } *material;
};

void FUN_006cb7a0(PartList_s *list, void *state);

void AddParticleGroupToDisplayList(PartPacket_s *group) {
    PartList_s *list = group->material->display_list;
    Unk006f16d0Cursor *buffer;
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1][list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
    FUN_006cb7a0(list, g_unk00b10650);
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15);
    buffer = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    list->mtl_last->next = buffer->p;
    list->items = buffer->p;
    buffer->p += 0x10;
    buffer->p[0] = 0x8d;
    buffer->p[1] = 1;
    *(u8 **)(buffer->p + 4) = list->dynamic_geometry + 0x10;
    list->mtl_last = (Unk006f16d0Cmd *)buffer->p;
    buffer->p += 0x10;
    list->items[0] = 0xa7;
    list->items[1] = 3;
    *(void **)(list->items + 4) = group;
    list->items += 0x10;
}

struct DLCtx6f7890;
struct DLMtl6f7890;

void FUN_006f7890(DLCtx6f7890 *ctx, DLMtl6f7890 *mtl);

struct PrimMtl {
    u8 pad0[0x3c];
    PartList_s *display_list; // 0x3c
    u8 pad40[0x74 - 0x40];
    u16 texture_id; // 0x74
    u8 pad76[0x99 - 0x76];
    u8 kind; // 0x99
};

struct PrimPacket { // 0x38
    u32 primitive_type;
    u8 pad4[0x14 - 4];
    u32 buffer_offset; // 0x14
    i32 vertex_count;  // 0x18
    u8 pad1c[0x24 - 0x1c];
    void *vertex_buffer; // 0x24
    u8 pad28[0x38 - 0x28];
};

extern PrimMtl *g_unk029ee63c;
extern PrimMtl *g_unk029df500;
extern u8 g_unk029ddd03;
extern i32 g_unk029dde24;

static i32 *g_unk029dde28 = 0;
static u32 g_unk00972ef0 = 10000;

struct NULGTVERTEX {
    f32 x, y, z;
    u32 colour;
    f32 u, v;
};

union NUPRIM_SBP {
    NULGTVERTEX *vertex_ptr;
    u32 addr;
    void *void_ptr;
};

extern f32 NuPrimXScale, NuPrimYScale, NuPrimXBias, NuPrimYBias;

void NuPrimFlushCount(void) {
    *g_unk029dde28 = g_unk029dde24;
    g_unk029dde40 += g_unk029dde24;
    g_unk029dde24 = 0;
}

void NuPrim3DEnd(void) {
    *g_unk029dde28 = g_unk029dde24;
    g_unk029dde40 += g_unk029dde24;
    g_unk029dde24 = 0;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z) {
    ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->vertex_ptr->x = NuPrimXScale * x + NuPrimXBias;
    ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->vertex_ptr->y = NuPrimYScale * y + NuPrimYBias;
    ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->vertex_ptr->z = z;
    ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->addr += sizeof(NULGTVERTEX);
    g_unk029dde24++;

    if (g_unk00972ef0 == 0x10 && (g_unk029dde24 & 1) == 0) {
        /* Expand the two sprite corners just written into two triangles. */
        NULGTVERTEX *next = ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->vertex_ptr;
        ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->void_ptr = next + 4;
        g_unk029dde24 += 4;
        next[0] = next[-1];
        next[1] = next[-1];
        next[2].x = next[-2].x;
        next[2].y = next[-1].y;
        next[2].z = next[-1].z;
        next[2].colour = next[-1].colour;
        next[2].u = next[-2].u;
        next[2].v = next[-1].v;
        next[-1].x = next[0].x;
        next[-1].y = next[-2].y;
        next[-1].z = next[-2].z;
        next[-1].colour = next[-2].colour;
        next[-1].u = next[0].u;
        next[-1].v = next[-2].v;
        next[3] = next[-2];
    }
}

extern u32 g_unk029dde38;
extern u32 g_unk029dde3c;

void NuRndrRoundDownTo24(void) {
    u32 q = g_unk00972f3c / 24;
    g_unk029dde3c = q;
    g_unk029dde38 = q * 24;
}

extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];

void NuPrimSetCoordinateSystem(i32 mode) {
    NuPrimCoordSystemStack[NuPrimCSPos] = mode;
    switch (mode) {
        case 0:
            NuPrimXScale = 0.003125f;
            NuPrimYScale = -0.008928572f;
            NuPrimXBias = -1.0f;
            NuPrimYBias = 1.0f;
            break;
        case 1:
            NuPrimYScale = NuPrimXScale = 1.0f;
            NuPrimYBias = NuPrimXBias = 0.0f;
            break;
        case 2:
            NuPrimXScale = 2.0f;
            NuPrimYScale = -2.0f;
            NuPrimXBias = -1.0f;
            NuPrimYBias = 1.0f;
            break;
    }
}

void NuRndrReleaseVertexBuffer(void) {
    if (g_unk029d2118 != 0) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnlockVertexBuffer((Unk_VtObj *)g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029d2118 = 0;
    }
    PCDeviceReleaseTexture(&g_unk029d2144);
}

void FUN_006c5cb0(void) {
    PCDeviceCreateVertexBuffer(g_unk029dde38, 0x208, 0, 0, &g_unk029d2144);
}

extern u8 NuPortalVisibilityBits[];

extern "C" void Initialise_PS(void *state) {
    *(u8 **)((u8 *)state + 0x13c) = NuPortalVisibilityBits;
}

struct PFR_ROOM {
    i16 *indices;
    char pad4[8];
    i16 count;
};

struct PFR_INST {
    char pad0[0x44];
    u32 flags;
    char pad48[8];
};

struct PFR_SCN {
    char pad0[0x20];
    PFR_INST *instances;
    char pad24[0xec];
    void *display_list;
};

void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene) {
    i32 i;
    if (scene->display_list != NULL) {
        for (i = 0; i < room->count; ++i) {
            i32 index = room->indices[i];
            NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
        }
    } else {
        for (i = 0; i < room->count; ++i) {
            scene->instances[room->indices[i]].flags |= 4;
        }
    }
}

struct SAIV_SCN {
    char pad0[0x1c];
    i32 num_instances;
    PFR_INST *instances;
    char pad24[0xec];
    void *display_list;
};

void SetAllInstancesVisible(SAIV_SCN *scene) {
    i32 i;
    if (scene->display_list != NULL) {
        memset(NuPortalVisibilityBits, 255, 0x271);
    } else {
        for (i = 0; i < scene->num_instances; ++i) {
            scene->instances[i].flags |= 4;
        }
    }
}

void SetAllInstancesHidden(SAIV_SCN *scene) {
    i32 i;
    if (scene->display_list != NULL) {
        memset(NuPortalVisibilityBits, 0, 0x271);
    } else {
        for (i = 0; i < scene->num_instances; ++i) {
            scene->instances[i].flags &= ~4U;
        }
    }
}

struct NUMTL_PS {
    char pad0[0x54];
    f32 diffuse_r, diffuse_g, diffuse_b;
    char pad60[0x74 - 0x60];
    i16 texture_id;
    char pad76[0xb4 - 0x76];
    char shader[4];
    i32 diffuse_map_id0;
    char padbc[0xc8 - 0xbc];
    u32 diffuse_colour0;
    char padcc[0x15c - 0xcc];
    u8 texture_unit_count;
    char pad15d[0x1f0 - 0x15d];
    u32 vertex_format;
};

void NuShaderMtlDescInit(char *shader);

struct NUPLANE;

struct NUPORTALSPHERE {
    char pad0[0x10];
};

typedef struct NUGSCNROOM_s { // size 0x18
    i16 *instance_indices;    // 0x00
    NUPLANE *planes;          // 0x04
    i16 *portal_indices;      // 0x08
    i16 instance_count;       // 0x0c
} NUGSCNROOM;

typedef struct NUPORTAL_FRUSTUM {
    f32 transposed_planes[32]; // 0x00
    NUPLANE *planes;           // 0x80
    char pad84[0x9c - 0x84];
    i16 plane_count; // 0x9c
} NUPORTAL_FRUSTUM;

struct PortalBox {
    f32 center[4];
    f32 extent[4];
};

struct PortalDisplayList {
    char pad0[0x48];
    u8 *visibility_flags; // 0x48
    char pad4c[0x74 - 0x4c];
    u32 render_flags; // 0x74
    char pad78[0x88 - 0x78];
    u8 *portal_visibility_overrides; // 0x88
};

struct PortalScene {
    char pad0[0xf8];
    NUPORTALSPHERE *portal_spheres; // 0xf8
    PortalBox *portal_boxes;        // 0xfc
    char pad100[0x110 - 0x100];
    PortalDisplayList *display_list; // 0x110
};

struct Unk6f0510Obj;

i32 FUN_006f0510(f32 *center, f32 *extent, Unk6f0510Obj *frustum);
i32 clipTestSphere(NUPORTALSPHERE *sphere, NUPORTAL_FRUSTUM *frustum);
i32 clipTestBox(NUVEC *minimum, NUVEC *maximum, NUPLANE *planes, i32 plane_count);

// from saga-pc nu2api/nu3d_pc_includes.cpp
void FUN_006c5e00(PortalScene *scene, NUGSCNROOM *room, NUPORTAL_FRUSTUM *frustum) {
    PortalDisplayList *display = scene->display_list;
    i16 i;
    if (display != NULL && (display->render_flags & 0x4000) != 0) {
        for (i = 0; i < room->instance_count; ++i) {
            u32 index = (u32)(i32)room->instance_indices[i];
            if (((NuPortalVisibilityBits[index >> 3] >> (index & 7)) & 1) == 0) {
                if (((scene->display_list->portal_visibility_overrides[index >> 3] >> (index & 7)) & 1) != 0) {
                    NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
                } else if ((scene->display_list->visibility_flags[index] & 1) != 0) {
                    if ((scene->display_list->visibility_flags[index] & 8) != 0) {
                        NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
                    } else if (FUN_006f0510(scene->portal_boxes[index].center, scene->portal_boxes[index].extent,
                                            (Unk6f0510Obj *)frustum) != 0) {
                        NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
                    }
                }
            }
        }
    } else {
        for (i = 0; i < room->instance_count; ++i) {
            u32 index = (u32)(i32)room->instance_indices[i];
            u32 byte_index = index >> 3;
            u32 bit = index & 7;
            u8 bits = NuPortalVisibilityBits[byte_index];
            if (((bits >> bit) & 1) != 0) {
                continue;
            }
            display = scene->display_list;
            if (((display->portal_visibility_overrides[byte_index] >> bit) & 1) != 0) {
                NuPortalVisibilityBits[byte_index] = bits | (u8)(1 << bit);
                continue;
            }
            if ((display->visibility_flags[index] & 8) != 0) {
                NuPortalVisibilityBits[byte_index] = bits | (u8)(1 << bit);
                continue;
            }
            switch (clipTestSphere(&scene->portal_spheres[index], frustum)) {
                case 1:
                    NuPortalVisibilityBits[byte_index] |= (u8)(1 << bit);
                    break;
                case 2:
                    if (clipTestBox((NUVEC *)scene->portal_boxes[index].center, (NUVEC *)scene->portal_boxes[index].extent, frustum->planes,
                                    frustum->plane_count) != 0) {
                        NuPortalVisibilityBits[byte_index] |= (u8)(1 << bit);
                    }
                    break;
            }
        }
    }
}

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d) {
    NuShaderMtlDescInit(mtl->shader);
    if (mtl->texture_id > 0) {
        mtl->diffuse_map_id0 = mtl->texture_id;
        if (mtl->texture_unit_count <= 0) {
            mtl->texture_unit_count = 1;
        }
        if ((mtl->vertex_format & 0x3800) <= 0) {
            mtl->vertex_format = (mtl->vertex_format & 0xffffcfff) | 0x800;
        }
    } else {
        u32 colour = static_cast<u8>(mtl->diffuse_b * 255.0) | 0xffffff00;
        colour = (colour << 8) | static_cast<u8>(mtl->diffuse_g * 255.0);
        colour = (colour << 8) | static_cast<u8>(mtl->diffuse_r * 255.0);
        mtl->diffuse_colour0 = colour;
    }
    if (is_3d == 0) {
        mtl->vertex_format |= 0x40000;
    }
}

void FUN_006cc500(u32 primitive_type, u32 vertex_format, PrimMtl *material) {
    PartList_s *list;
    Unk006f16d0Cursor *primitive_buffer;
    Unk006f16d0Cursor *cursor;
    PrimPacket *packet;
    if (g_unk029d2118 == 0) {
        g_unk029dde40 = 0;
        NudxFw_D3DBeginCriticalSection();
        FUN_005295a0(0, 0, (i32)&g_unk029d2118, 0x2000, (Unk_VtObj2 *)g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029dde20 = (Unk029dde20 **)&g_unk029d2118;
    }
    if (material == 0) {
        material = g_unk029ee63c;
    }
    if (material->texture_id != 0 || material->kind == 0xa8) {
        g_unk029ddd03 = 1;
    } else {
        g_unk029ddd03 = 0;
    }
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15);
    list = material->display_list;
    primitive_buffer = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    if (list != 0) {
        list->scene->render_flags |= 2;
        list->scene->material_used[(list->scene->render_flags >> 15) & 1][list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
    } else {
        list = (PartList_s *)g_unk029f4128;
        FUN_006f7890((DLCtx6f7890 *)list, (DLMtl6f7890 *)material);
    }
    PCRndrGlobalId++;
    DAT_00b1065a++;
    DAT_00b1082c = 0.0f;
    DAT_00b10829 = 0;
    DAT_00b1082a = 0;
    DAT_00b108b4 = 0;
    FUN_006cb7a0(list, g_unk00b10650);
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15);
    cursor = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    list->mtl_last->next = cursor->p;
    list->items = cursor->p;
    cursor->p += 0x10;
    cursor->p[0] = 0x8d;
    cursor->p[1] = 1;
    *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
    list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
    cursor->p += 0x10;
    packet = (PrimPacket *)primitive_buffer->p;
    primitive_buffer->p = (u8 *)(packet + 1);
    packet->primitive_type = primitive_type;
    g_unk029dde28 = &packet->vertex_count;
    g_unk029dde24 = 0;
    g_unk00972ef0 = primitive_type;
    packet->vertex_buffer = g_unk029d2144;
    packet->buffer_offset = g_unk029dde40;
    list->items[0] = 0x93;
    list->items[1] = 3;
    *(void **)(list->items + 4) = packet;
    list->items += 0x10;
}

void FUN_006cc6a0(u32 primitive_type, u32 vertex_format, PrimMtl *material, DLMtx *world_matrix) {
    PartList_s *list;
    Unk006f16d0Cursor *primitive_buffer;
    Unk006f16d0Cursor *cursor;
    void *transform;
    PrimPacket *packet;
    if (g_unk029d2118 == 0) {
        g_unk029dde40 = 0;
        NudxFw_D3DBeginCriticalSection();
        FUN_005295a0(0, 0, (i32)&g_unk029d2118, 0x2000, (Unk_VtObj2 *)g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029dde20 = (Unk029dde20 **)&g_unk029d2118;
    }
    if (material == 0) {
        material = g_unk029df500;
    }
    if (material->texture_id != 0 || material->kind == 0xa8) {
        g_unk029ddd03 = 1;
    } else {
        g_unk029ddd03 = 0;
    }
    list = material->display_list;
    if (list != 0) {
        list->scene->render_flags |= 2;
        list->scene->material_used[(list->scene->render_flags >> 15) & 1][list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
    } else {
        PCGraphicsError();
        list = g_unk029df500->display_list;
    }
    FUN_006cb7a0(list, g_unk00b10650);
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15);
    cursor = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    list->mtl_last->next = cursor->p;
    list->items = cursor->p;
    cursor->p += 0x20;
    cursor->p[0] = 0x8d;
    cursor->p[1] = 1;
    *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
    list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
    cursor->p += 0x10;
    ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p = (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) & ~15);
    primitive_buffer = (Unk006f16d0Cursor *)NuDisplayListStreamCursor;
    if (world_matrix == 0) {
        world_matrix = &g_unk00972ef8;
    }
    transform = DisplayListCreateGeomTransformPS((DLVari *)primitive_buffer, world_matrix, 0, 0, 0);
    packet = (PrimPacket *)primitive_buffer->p;
    primitive_buffer->p = (u8 *)(packet + 1);
    packet->primitive_type = primitive_type;
    g_unk029dde28 = &packet->vertex_count;
    packet->vertex_buffer = g_unk029d2144;
    packet->buffer_offset = g_unk029dde40;
    list->items[0] = 0x8c;
    list->items[1] = 3;
    *(void **)(list->items + 4) = transform;
    list->items += 0x10;
    list->items[0] = 0x82;
    list->items[1] = 3;
    *(void **)(list->items + 4) = packet;
    list->items += 0x10;
}

struct RndrMaterial6cc840 {
    u8 pad0[0x3c];
    i32 f3c; // 0x3c
    u32 f40; // 0x40
    u8 pad44[0x74 - 0x44];
    i16 f74; // 0x74
    u8 pad76[0x80 - 0x76];
    f32 f80; // 0x80
    f32 f84; // 0x84
    f32 f88; // 0x88
    f32 f8c; // 0x8c
    u8 pad90[0x99 - 0x90];
    u8 f99; // 0x99
    u8 pad9a[0xb8 - 0x9a];
    i32 fb8; // 0xb8
    i32 fbc; // 0xbc
    i32 fc0; // 0xc0
    u8 padc4[0xe8 - 0xc4];
    i32 fe8; // 0xe8
    u8 padec[0x1f0 - 0xec];
    u32 f1f0; // 0x1f0
    i16 f1f4; // 0x1f4
    u8 pad1f6[0x268 - 0x1f6];
    u32 f268; // 0x268
    u32 f26c; // 0x26c
    u32 f270; // 0x270
    u8 pad274[0x2bc - 0x274];
    IDirect3DVertexDeclaration9 *f2bc; // 0x2bc
};

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006cc840(RndrMaterial6cc840 *o) {
    f32(*lights)[4] = (f32(*)[4])g_unk00b10d98;
    char *p = Unk_0066a6b0(o->f1f4);
    g_unk00b1bd00 = o;
    PcDisplaySetHandlerMaterial((i32)o);
    g_rndr_tex_state_last = (RndrTexState006ec890 *)-1;
    g_unk00972e24 = -1;
    bool generic = false;
    if (o->f1f0 & 0x100000) {
        NuShaderManagerBindShader(0);
        PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)g_unk029dde74);
        void **sh = (void **)g_unk029dde48;
        if (o->f99 != 0x97) {
            sh = (void **)g_unk029dde44;
        }
        FUN_006bdb60(sh);
        if (g_unk00920825 == 0 || PCDeviceHardwareVertexProcessingPC != 4) {
            NUMTX transposed;
            NuMtxTranspose(&transposed, &PcGeometryViewProjectionMatrix);
            PCDeviceSetVertexShaderConstantsF(0, &transposed.m00, 4);
            NuMtxTranspose(&transposed, &PcGeometryViewMatrix);
            PCDeviceSetVertexShaderConstantsF(0xc, &transposed.m00, 4);
            PCDeviceSetVertexShaderConstantsF(0x30, ShaderUniformRecords[69].values, 1);
        }
        PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[68].values, 1);
        if (o->f99 == 0x97) {
            FUN_006c0da0((Unk006c0df0Obj *)g_unk029ddcf8);
            if (g_unk029ddcf8) {
                PCDeviceSetTexture(0, *(void **)g_unk029ddcf8);
            } else {
                PCDeviceSetTexture(0, 0);
            }
            PCDeviceSetSamplerState(0, 1, 3);
            PCDeviceSetSamplerState(0, 2, 3);
            PCDeviceSetSamplerState(0, 7, 0);
            PCDeviceSetTexture(1, NuTextureGetDimensions(g_unk029dde80)->d3dtex);
        } else {
            i32 id = o->f74 ? (i32)o->f74 : o->fb8;
            if (id) {
                PCDeviceSetTexture(0, NuTextureGetDimensions(o->f74 ? (i32)o->f74 : o->fb8)->d3dtex);
            }
        }
    } else if (o->f1f0 & 0x200000) {
        FUN_006bbfa0(p, (Unklb1x006f6410Obj *)o);
        NuShaderManagerBindShader(0);
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
        PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)g_unk029dde78);
        void **sh = g_unk009cc3c0 && (o->f268 & 0xf) ? (void **)g_unk029dde4c : (void **)g_unk029dde50;
        FUN_006bdb60(sh);
        if (PCDeviceHardwareVertexProcessingPC != 4) {
            NUMTX transposed;
            NuMtxTranspose(&transposed, &PcGeometryViewProjectionMatrix);
            PCDeviceSetVertexShaderConstantsF(0, &transposed.m00, 4);
            NuMtxTranspose(&transposed, &PcGeometryViewMatrix);
            PCDeviceSetVertexShaderConstantsF(0xc, &transposed.m00, 4);
            PCDeviceSetVertexShaderConstantsF(0x30, ShaderUniformRecords[69].values, 1);
        }
        PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[68].values, 1);
        i32 id = o->f74 ? (i32)o->f74 : o->fb8;
        if (id) {
            PCDeviceSetTexture(0, NuTextureGetDimensions(o->f74 ? (i32)o->f74 : o->fb8)->d3dtex);
        }
    } else if (o->f270 & 0x2000) {
        PCDeviceSetVertexDeclaration(o->f2bc);
        if (PCDeviceHardwareVertexProcessingPC != 4) {
            PcUpdateGeometryCameraOrigin(&PcGeometryViewMatrix, &PcGeometryProjectionMatrix);
            PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values, 4);
        }
        NuShaderManagerBindShader(0);
        FUN_006bdb60((void **)g_unk029dde60);
    } else if (o->f99 == 0xab) {
        NuShaderManagerBindShader(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
        FUN_006bdb60((void **)g_unk029dde64);
        PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)g_unk029dde7c);
        f32 c[4];
        c[0] = o->f80;
        c[1] = o->f84;
        c[2] = o->f88;
        c[3] = o->f8c;
        PCDeviceSetVertexShaderConstantsF(0x5f, c, 1);
        i32 id = o->f74 ? (i32)o->f74 : o->fb8;
        if (id) {
            PCDeviceSetTexture(0, NuTextureGetDimensions(((Unk006c63a0Obj *)o)->Get())->d3dtex);
        }
        if (NuTextureGetDimensions(o->fe8)) {
            PCDeviceSetTexture(1, NuTextureGetDimensions(o->fe8)->d3dtex);
        }
    } else if (o->f3c != 0) {
        PCDeviceSetVertexDeclaration(o->f2bc);
        if (o->f99 == 0xa8) {
            NuShaderManagerBindShader(0);
            FUN_006bdb60((void **)g_unk029dde54);
            if (PCDeviceHardwareVertexProcessingPC != 4) {
                PcUpdateGeometryCameraOrigin(&PcGeometryViewMatrix, &PcGeometryProjectionMatrix);
                PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values, 4);
            }
        } else {
            generic = true;
        }
    } else {
        PCDeviceSetVertexDeclaration(o->f2bc);
        if (o->f99 == 0xa8) {
            NuShaderManagerBindShader(0);
            FUN_006bdb60((void **)g_unk029dde58);
        } else {
            generic = true;
        }
    }
    if (generic) {
        NuShaderManagerBindShader((ShaderPair *)p);
        FUN_006bbfa0(p, (Unklb1x006f6410Obj *)o);
    }
    if (o->f99 == 0xa8) {
        PCDeviceSetTexture(0, NuTextureGetDimensions(o->fb8)->d3dtex);
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            PCDeviceSetTexture(1, NuTextureGetDimensions(o->fbc)->d3dtex);
            PCDeviceSetTexture(2, NuTextureGetDimensions(o->fc0)->d3dtex);
        }
    }
    if ((o->f26c & 0x1000) > 0u) {
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            NuShaderManagerSetfv(0x76, lights[6]);
        }
    } else {
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            NuShaderManagerSetfv(0x23, lights[0]);
        } else {
            NuShaderManagerSetfv(3, lights[0]);
            NuShaderManagerSetfv(4, lights[1]);
            NuShaderManagerSetfv(5, lights[2]);
            NuShaderManagerSetfv(6, lights[3]);
            NuShaderManagerSetfv(7, lights[4]);
            NuShaderManagerSetfv(8, lights[5]);
        }
        f32 *extra = NuTexAnm_GetUnk00978324() != 0 ? lights[6] : lights[0];
        if (PCDeviceHardwareVertexProcessingPC >= 4) {
            NuShaderManagerSetfv(0x76, extra);
        }
    }
    g_unk029dde88 = 0;
    NuShaderManagerSetfv(0x4a, &g_unk009732e0.x);
    Unk_006bc950((o->f40 & 0xf) == 2);
    FUN_006c63c0((Unklb1x006efb70Mtl *)o);
    FUN_006c6510((Unk6c6510Obj *)o);
}

// The material fields read here.
struct Unk6ccde0Mtl {
    char pad0[0x3c];
    void *display_list; // 0x3c
    u32 attribs;        // 0x40
    char pad44[0x1f0 - 0x44];
    u32 f1f0; // 0x1f0
    i16 f1f4;
    i16 shader_id; // 0x1f6
    char pad1f8[0x2bc - 0x1f8];
    i32 vertex_declaration; // 0x2bc
};

void FUN_0066da50(char *shader, Unk6ccde0Mtl *mtl);
void NuShaderManagerBindShader(char *shader);

void FUN_006ccde0(Unk6ccde0Mtl *mtl) {
    char *shader = Unk_0066a6b0(mtl->shader_id);
    if (shader != NULL) {
        g_unk029ddcd0 = (i32)mtl;
        if ((mtl->f1f0 & 0x300000) == 0 && mtl->display_list != NULL) {
            FUN_0066da50(shader, mtl);
            NuShaderManagerBindShader(shader);
            PCDeviceSetVertexDeclaration((void *)mtl->vertex_declaration);
        }
        if ((mtl->attribs & 0xc000) == 0x4000) {
            mtl->attribs = (mtl->attribs & ~0xc000) | 0x4000;
        }
        FUN_006c63c0((Unklb1x006efb70Mtl *)mtl);
        FUN_006e5b80(0, 0);
        PCDeviceSetRenderState(0x16, 2);
    }
}

struct Unk006f6660Entry {
    char pad0[0x94];
    i32 a;
    i32 b;
};

struct Unklb1x006f6410Obj {
    char pad0[0x3c];
    i32 f3c;
    u32 f40;
    char pad44[0x1f0 - 0x44];
    u32 f1f0;
    i16 f1f4;
    i16 f1f6;
    char pad1f8[0x270 - 0x1f8];
    u32 f270;
    char pad274[0x2bc - 0x274];
    i32 f2bc;
};

struct Unklb1x_6f5_e60Obj {
    char pad0[0x3c];
    i32 f3c;
    u32 f40;
    char pad44[0x74 - 0x44];
    i16 f74;
    char pad76[0x80 - 0x76];
    f32 f80;
    f32 f84;
    f32 f88;
    f32 f8c;
    char pad90[0x99 - 0x90];
    u8 f99;
    char pad9a[0xb8 - 0x9a];
    i32 fb8;
    i32 fbc;
    i32 fc0;
    char padc4[0xe8 - 0xc4];
    i32 fe8;
    char padec[0x1f0 - 0xec];
    u32 f1f0;
    i16 f1f4;
    char pad1f6[0x268 - 0x1f6];
    u32 f268;
    u32 f26c;
    u32 f270;
    char pad274[0x2bc - 0x274];
    i32 f2bc;
    i32 Get();
};

struct Unklb1x_6f5_e60Tex {
    char pad0[0x7c];
    void *resource;
};

#define Unklb1x_6f5_e60Res(id) (((Unklb1x_6f5_e60Tex *)NuTextureGetDimensions(id))->resource)

i32 NuTexAnm_GetUnk00978324();

struct Unk6f5e60Cache {
    i32 enabled;
    i32 color;
    f32 f8, fc, f10, f14;
};

static void FUN_006bc810(Unk6f5e60Cache *t, i32 zero) {
    f32 m[12];
    if (t->enabled != 0) {
        i32 c = t->color;
        m[4] = (c & 0xff) / 255.0;
        m[5] = ((c >> 8) & 0xff) / 255.0;
        m[6] = ((c >> 16) & 0xff) / 255.0;
        m[7] = ((c >> 24) & 0xff) / 255.0;
        m[8] = t->f8;
        m[9] = t->fc;
        m[10] = t->f14;
        m[11] = t->f10;
        m[0] = 0.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[3] = 1.0f;
        NuShaderManagerSetfv(0x43, zero != 0 ? &m[0] : &m[4]);
        NuShaderManagerSetfv(0x44, &m[8]);
    } else {
        m[8] = 0.0f;
        m[9] = 0.0f;
        m[10] = 0.0f;
        m[11] = 0.0f;
        NuShaderManagerSetfv(0x44, &m[8]);
    }
}

extern f32 g_unk029dde90;
extern f32 g_unk029dde94;
extern u32 g_unk029dde98;
extern u32 g_unk029dde9c;
extern u32 g_unk029ddec0;

static inline void PCFogSetRange(f32 start, f32 end) {
    PCDeviceSetRenderState(0x24, *(u32 *)&start);
    PCDeviceSetRenderState(0x25, *(u32 *)&end);
}

static inline void PCFogSetDensity(f32 density) {
    PCDeviceSetRenderState(0x26, *(u32 *)&density);
}

void NuRndrSetFog(f32 near_distance, f32 far_distance, u32 colour, u32 alpha, i32 mode) {
    g_unk029dde90 = near_distance;
    g_unk029dde94 = far_distance;
    g_unk029dde9c = alpha << 24;
    g_unk029ddec0 = (mode >> 24) & 0xff;
    g_unk029dde98 = ((colour >> 16) & 0xff) + ((colour & 0xff) << 16) + (colour & 0xff000000) + (colour & 0xff00);
    if (near_distance != far_distance && colour >> 24 > 2) {
        PCFogSetMode(1, 1);
        PCFogSetColour(g_unk029dde98);
        PCFogSetRange(g_unk029dde90, g_unk029dde94);
        PCFogSetDensity(g_unk00973314);
    } else {
        PCFogSetMode(0, 0);
    }
}

extern i32 NuLgtLaserOldCnt;
void NuCameraGetClipMtx(NUMTX *out, NUMTX *world);
extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);

static i32 ColR(i32 colour) {
    return colour & 0xff;
}

static i32 ColG(i32 colour) {
    return (colour >> 8) & 0xff;
}

static i32 ColB(i32 colour) {
    return (colour >> 16) & 0xff;
}

static i32 ColA(i32 colour) {
    return (colour >> 24) & 0xff;
}

// from lsw2 nu2api/nu3d/pc/nulight.c
void NuLgtLaserDraw(i32 paused) {
    i32 i;
    i32 k;
    f32 tex_v[4];
    f32 tex_u[4];
    u32 saved_seed;
    NUVEC4 *vertices;
    f32 aspect;
    i32 red;
    i32 green;
    i32 blue;
    i32 alpha;
    i32 blues[2];
    i32 greens[2];
    i32 reds[2];
    i32 alphas[2];
    NUVEC offset;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 remaining;
    f32 length;
    f32 width_scale;
    f32 fraction;
    f64 next_fraction;
    f64 wobble_limit;
    NUVEC perpendicular;
    f32 wobble_x;
    f32 wobble_y;
    NUMTX clip;
    if (paused) {
        NuLgtLaserCnt = NuLgtLaserOldCnt;
    }
    if (NuLgtArcMtl[0].material == NULL || NuLgtLaserCnt == 0) {
        NuLgtLaserOldCnt = 0;
        return;
    }

    tex_v[0] = NuLgtArcMtl[0].v0;
    tex_v[1] = NuLgtArcMtl[0].v0;
    tex_v[2] = NuLgtArcMtl[0].v1;
    tex_v[3] = NuLgtArcMtl[0].v1;
    saved_seed = NuLgtSeed;
    vertices = (NUVEC4 *)NuScratchAlloc32(0x80);
    NuCameraGetClipMtx(&clip, NULL);
    aspect = (f32)PS2_REZ_W / PS2_REZ_H;

    for (i = 0; i < NuLgtLaserCnt; ++i) {
        vertices[4].x = NuLgtLaserData[i].start.x;
        vertices[4].y = NuLgtLaserData[i].start.y;
        vertices[4].z = NuLgtLaserData[i].start.z;
        vertices[4].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &clip);
        vertices[5].x = NuLgtLaserData[i].end.x;
        vertices[5].y = NuLgtLaserData[i].end.y;
        vertices[5].z = NuLgtLaserData[i].end.z;
        vertices[5].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &clip);
        if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
            continue;
        }

        if (vertices[4].w < 0.5f) {
            if (NuLgtLaserData[i].arc == 0) {
                red = ColR(NuLgtLaserData[i].colour);
                green = ColG(NuLgtLaserData[i].colour);
                blue = ColB(NuLgtLaserData[i].colour);
                alpha = ColA(NuLgtLaserData[i].colour);
            } else {
                red = (i32)((i32)(NuLgtLaserData[i].colour & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
                green = (i32)((((i32)NuLgtLaserData[i].colour >> 8) & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
                blue = (i32)((((i32)NuLgtLaserData[i].colour >> 16) & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
                alpha = (i32)((((i32)NuLgtLaserData[i].colour >> 24) & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
            }
            vertices[6].x =
                (NuLgtLaserData[i].start.x - NuLgtLaserData[i].end.x) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                NuLgtLaserData[i].end.x;
            vertices[6].y =
                (NuLgtLaserData[i].start.y - NuLgtLaserData[i].end.y) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                NuLgtLaserData[i].end.y;
            vertices[6].z =
                (NuLgtLaserData[i].start.z - NuLgtLaserData[i].end.z) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                NuLgtLaserData[i].end.z;
        } else {
            red = ColR(NuLgtLaserData[i].colour);
            green = ColG(NuLgtLaserData[i].colour);
            blue = ColB(NuLgtLaserData[i].colour);
            alpha = ColA(NuLgtLaserData[i].colour);
            vertices[6].x = NuLgtLaserData[i].start.x;
            vertices[6].y = NuLgtLaserData[i].start.y;
            vertices[6].z = NuLgtLaserData[i].start.z;
        }
        vertices[6].w = 1.0f;

        remaining = ((vertices[6].x - NuLgtLaserData[i].end.x) * (vertices[6].x - NuLgtLaserData[i].end.x) +
                     (vertices[6].y - NuLgtLaserData[i].end.y) * (vertices[6].y - NuLgtLaserData[i].end.y) +
                     (vertices[6].z - NuLgtLaserData[i].end.z) * (vertices[6].z - NuLgtLaserData[i].end.z));
        remaining = NuFsqrt(remaining);
        if (vertices[5].w < 0.5f) {
            vertices[7].x =
                (NuLgtLaserData[i].end.x - NuLgtLaserData[i].start.x) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                NuLgtLaserData[i].start.x;
            vertices[7].y =
                (NuLgtLaserData[i].end.y - NuLgtLaserData[i].start.y) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                NuLgtLaserData[i].start.y;
            vertices[7].z =
                (NuLgtLaserData[i].end.z - NuLgtLaserData[i].start.z) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                NuLgtLaserData[i].start.z;
        } else {
            vertices[7].x = NuLgtLaserData[i].end.x;
            vertices[7].y = NuLgtLaserData[i].end.y;
            vertices[7].z = NuLgtLaserData[i].end.z;
        }
        vertices[7].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &clip);
        width_scale = 1.0f / vertices[4].w;
        NuVec4ScaleXYZVU0(&vertices[4], &vertices[4], width_scale);
        NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &clip);
        NuVec4ScaleXYZVU0(&vertices[5], &vertices[5], 1.0f / vertices[5].w);
        if (vertices[4].x < -1.0f && vertices[5].x < -1.0f) {
            continue;
        }
        if (vertices[4].x > 1.0f && vertices[5].x > 1.0f) {
            continue;
        }
        if (vertices[4].y < -1.0f && vertices[5].y < -1.0f) {
            continue;
        }
        if (vertices[4].y > 1.0f && vertices[5].y > 1.0f) {
            continue;
        }

        perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
        perpendicular.y = vertices[4].x - vertices[5].x;
        perpendicular.z = 0.0f;
        NuVecNorm(&perpendicular, &perpendicular);
        perpendicular.x = NuLgtLaserData[i].width * aspect * perpendicular.x;
        perpendicular.y = NuLgtLaserData[i].width * perpendicular.y;
        dx = vertices[7].x - vertices[6].x;
        vertices[7].x = dx;
        dy = vertices[7].y - vertices[6].y;
        vertices[7].y = dy;
        dz = vertices[7].z - vertices[6].z;
        vertices[7].z = dz;
        vertices[7].w -= vertices[6].w;
        length = dx * dx + dy * dy + dz * dz;
        length = NuFsqrt(length);
        if (!(length > 0.0f)) {
            continue;
        }

        length = NuLgtLaserData[i].segment_length / length;
        NuLgtSeed = NuLgtLaserData[i].seed;
        if (length > 1.0f) {
            length = 1.0f;
        }

        tex_u[0] = tex_u[2] = NuLgtArcMtl[0].u0;
        tex_u[1] = tex_u[3] = NuLgtArcMtl[0].u1;
        vertices[4].x = vertices[6].x;
        vertices[4].y = vertices[6].y;
        vertices[4].z = vertices[6].z;
        vertices[4].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &clip);
        width_scale = 1.0f / vertices[4].w;
        NuVec4ScaleXYZVU0(&vertices[4], &vertices[4], width_scale);
        if (remaining < NuLgtLaserData[i].length) {
            if (remaining < 0.0f) {
                width_scale *= NuLgtLaserData[i].end_width_ratio;
            } else {
                width_scale += (NuLgtLaserData[i].end_width_ratio * width_scale - width_scale) * (NuLgtLaserData[i].length - remaining) /
                               NuLgtLaserData[i].length;
            }
        }
        offset.x = width_scale * perpendicular.x;
        offset.y = width_scale * perpendicular.y;
        reds[0] = reds[1] = red;
        greens[0] = greens[1] = green;
        blues[0] = blues[1] = blue;
        alphas[0] = alphas[1] = alpha;
        vertices[1].x = vertices[4].x - offset.x;
        vertices[1].y = vertices[4].y - offset.y;
        vertices[3].x = vertices[4].x + offset.x;
        vertices[3].y = vertices[4].y + offset.y;
        vertices[1].z = vertices[4].z;
        vertices[3].z = vertices[4].z;
        remaining -= NuLgtLaserData[i].segment_length;

        fraction = 0.0f;
        wobble_limit = 1.0 - 1.5 * length;
        while (fraction < 1.0f) {
            next_fraction = fraction + length;
            if (next_fraction >= 1.0f) {
                if (NuLgtLaserData[i].arc) {
                    alphas[1] = 0;
                }
                vertices[5].x = vertices[7].x + vertices[6].x;
                vertices[5].y = vertices[6].y;
                vertices[5].y += vertices[7].y;
                vertices[5].z = vertices[7].z + vertices[6].z;
                tex_u[0] = tex_u[2] = NuLgtArcMtl[0].u1 + (1.0f - fraction) * (NuLgtArcMtl[0].u0 - NuLgtArcMtl[0].u1) / length;
            } else {
                if (NuLgtLaserData[i].arc) {
                    alphas[1] = (i32)((1.0f - fraction - length) * alpha);
                }
                vertices[5].x = vertices[7].x * next_fraction + vertices[6].x;
                vertices[5].y = vertices[7].y * next_fraction + vertices[6].y;
                vertices[5].z = vertices[7].z * next_fraction + vertices[6].z;
            }
            vertices[5].w = 1.0f;
            NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &clip);
            width_scale = 1.0f / vertices[5].w;
            NuVec4ScaleXYZVU0(&vertices[5], &vertices[5], width_scale);
            if (remaining < NuLgtLaserData[i].length) {
                if (remaining < 0.0f) {
                    width_scale *= NuLgtLaserData[i].end_width_ratio;
                } else {
                    width_scale += (width_scale * NuLgtLaserData[i].end_width_ratio - width_scale) *
                                   (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
                }
            }

            if (fraction < wobble_limit && NuLgtLaserData[i].seed != 0) {
                wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
                wobble_x = wobble_y * perpendicular.x * NuLgtLaserData[i].width_wobble * width_scale;
                wobble_y = wobble_y * perpendicular.y * NuLgtLaserData[i].width_wobble * width_scale;
            } else {
                wobble_x = 0.0f;
                wobble_y = 0.0f;
            }
            offset.x = width_scale * perpendicular.x;
            offset.y = width_scale * perpendicular.y;
            vertices[0].x = vertices[5].x - offset.x + wobble_x;
            vertices[0].y = vertices[5].y - offset.y + wobble_y;
            vertices[2].x = vertices[5].x + offset.x + wobble_x;
            vertices[2].y = vertices[5].y + offset.y + wobble_y;
            vertices[0].z = vertices[5].z;
            vertices[2].z = vertices[5].z;
            NuPrimPushCoordinateSystem2(1);
            FUN_006cc500(13, 7, (PrimMtl *)NuLgtArcMtl[0].material);
            for (k = 0; k < 4; ++k) {
                NuPrim2DAddCLR((alphas[1 - (k & 1)] << 24) | ((blues[1 - (k & 1)] & 0xff) << 16) | ((greens[1 - (k & 1)] & 0xff) << 8) |
                               (reds[1 - (k & 1)] & 0xff));
                NULGTVERTEX *vertex = ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->vertex_ptr;
                vertex->u = tex_u[k];
                vertex->v = tex_v[k];
                NuPrim2DAddXYZ(vertices[k].x, vertices[k].y * -1.0, vertices[k].z);
            }
            NuPrimFlushCount();
            NuPrimPopCoordinateSystem2();
            vertices[1].x = vertices[0].x;
            vertices[1].y = vertices[0].y;
            vertices[1].z = vertices[0].z;
            vertices[3].x = vertices[2].x;
            vertices[3].y = vertices[2].y;
            vertices[3].z = vertices[2].z;
            alphas[0] = alphas[1];
            fraction = (f32)next_fraction;
            remaining -= NuLgtLaserData[i].segment_length;
        }
    }
    NuLgtSeed = saved_seed;
    NuLgtLaserOldCnt = NuLgtLaserCnt;
    NuLgtLaserCnt = 0;
    NuScratchRelease();
}

extern i32 g_unk029e6408;

struct Unk006ccfd0Slot {
    i32 material;
    f32 u0, v0, u1, v1;
};

extern Unk006ccfd0Slot g_arr029ee7f0[4];

struct Unk00723da0Entry {
    NUVEC a;
    NUVEC b;
    NUVEC c;
    f32 f4, f5, f6, f7;
    u8 t;
    char pad35[3];
    u32 color;
    u32 k9;
    i32 rnd;
};

extern Unk00723da0Entry g_unk029e6520[16];

void *NuScratchAlloc128(i32 size);

#define e_m (&g_unk029e6520[j])

extern NUMTX g_unk009a70d0;

void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale);
extern i32 g_unk029dcd40;

void FUN_006ef3d0(i32 cs);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, struct PrimMtl *material);
extern u8 g_unk029dcc13;

// 105 bytes, colour in eax: store an ABGR colour into the current 2D prim
// vertex (*g_unk029dcd34)->colour, as ARGB when g_unk029dcc13 is set, else
// with each channel halved (0x80 = full). Mac: local `_NuPrim2DAddCLR` in 9
// TUs, same body; 9 copies here too.
struct Unk029dcd34 {
    f32 x, y, z; // 0x00
    u32 colour;  // 0x0c
    f32 u, v;    // 0x4
};

extern struct Unk029dcd34 **g_unk029dcd34;

static __inline void NuPrim2DAddCLRInline(u32 c) {
    if (g_unk029dcc13) {
        (*g_unk029dcd34)->colour = ((c >> 4) & 0xff) + ((c & 0xff) << 4) + (c & 0xff000000) + (c & 0xff00);
    } else {
        (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) + ((c >> 17) & 0x7f) + (c & 0xff000000);
    }
}

extern i32 g_unk00b0bab8[];
extern "C" void NuScratchRelease(void);

i32 NuLgtStateEnabled = 0;
i32 NuLgtStateFreeHead = -1;
i32 NuLgtArcLaserOldCnt = 0;
i32 NuLgtArcLaserCnt = 0;
i32 NuLgtStateActiveCount = -1;

typedef struct PC_LIGHT_STATE_SLOT { // size 0x9c
    u8 unknown_00[0x94];             // 0x00
    i32 next;                        // 0x94
    i32 previous;                    // 0x98
} PC_LIGHT_STATE_SLOT;

PC_LIGHT_STATE_SLOT NuLgtStateSlots[8] = {0};

i32 NuLgtStateCapacity = 8;
i32 g_unk029ddea8 = 0;

void NuLgtInitializeState(void) {
    i32 i;
    g_unk029ddea8 = 0;
    NuLgtStateCapacity = 8;
    memset(NuLgtStateSlots, 0, sizeof(NuLgtStateSlots));
    for (i = 0; i < 8; ++i) {
        NuLgtStateSlots[i].previous = i - 1;
        NuLgtStateSlots[i].next = i + 1;
    }
    NuLgtStateSlots[7].next = -1;
    NuLgtStateActiveCount = 0;
    NuLgtArcLaserCnt = 0;
    NuLgtArcLaserOldCnt = 0;
    NuLgtStateFreeHead = -1;
    NuLgtStateEnabled = 1;
}

void NuLgtSetArcMat(NUMTL *material, f32 u0, f32 v0, f32 u1, f32 v1) {
    NuLgtArcMtl[0].material = material;
    NuLgtArcMtl[0].u0 = u0;
    NuLgtArcMtl[0].v0 = v0;
    NuLgtArcMtl[0].u1 = u1;
    NuLgtArcMtl[0].v1 = v1;
}

typedef struct nulgtarclaser_s { // size 0x44
    NUVEC start;                 // 0x00
    NUVEC end;                   // 0x0c
    NUVEC bend;                  // 0x18
    f32 width;                   // 0x24
    f32 segment_length;          // 0x28
    f32 wobble;                  // 0x2c
    f32 bend_amount;             // 0x30
    u8 type;                     // 0x34
    u8 padding[3];               // 0x35
    i32 colour;                  // 0x38
    i32 flags;                   // 0x3c
    i32 seed;                    // 0x40
} NULGTARCLASER;

NULGTARCLASER NuLgtArcLaserData[16] = {0};

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuLgtArcLaserEx(i32 type, NUVEC *start, NUVEC *end, NUVEC *bend, f32 width, f32 segment_length, f32 wobble, f32 bend_amount,
                     i32 colour, i32 flags) {
    i32 i;
    u32 red;
    u32 green;
    u32 blue;
    u32 alpha;
    u32 channel;
    u8 *bytes = (u8 *)&colour;

    channel = ((u32)colour >> 24) * 2;
    if (channel > 255) {
        channel = 255;
    }
    alpha = channel << 24;
    blue = bytes[2] * 2;
    if (blue > 255) {
        blue = 255;
    }
    green = ((u32)colour & 0xff00) * 2;
    if (green > 0xff00) {
        green = 0xff00;
    }
    red = (colour & 0xff) * 2;
    if (red > 255) {
        red = 255;
    }

    if (NuLgtArcLaserCnt >= 16) {
        return;
    }

    NuLgtArcLaserData[NuLgtArcLaserCnt].type = (u8)type;
    NuLgtArcLaserData[NuLgtArcLaserCnt].start = *start;
    NuLgtArcLaserData[NuLgtArcLaserCnt].end = *end;
    NuLgtArcLaserData[NuLgtArcLaserCnt].bend = *bend;
    NuLgtArcLaserData[NuLgtArcLaserCnt].width = width;
    NuLgtArcLaserData[NuLgtArcLaserCnt].segment_length = segment_length;
    NuLgtArcLaserData[NuLgtArcLaserCnt].wobble = wobble;
    NuLgtArcLaserData[NuLgtArcLaserCnt].bend_amount = bend_amount;
    NuLgtArcLaserData[NuLgtArcLaserCnt].colour = (red << 16) | green | blue | alpha;
    NuLgtArcLaserData[NuLgtArcLaserCnt].flags = flags;
    if ((NuLgtArcLaserFrame & 1) == 0 || NuLgtArcLaserData[NuLgtArcLaserCnt].seed == 0) {
        NuLgtArcLaserData[NuLgtArcLaserCnt].seed = NU_LGT_RAND();
    }
    for (i = 0; i < 6; ++i) {
        NU_LGT_RAND();
    }
    ++NuLgtArcLaserCnt;
}

#undef NU_LGT_RAND

void NuLgtArcLaser(i32 type, NUVEC *start, NUVEC *end, NUVEC *bend, f32 width, f32 segment_length, f32 wobble, f32 bend_amount,
                   i32 colour) {
    NuLgtArcLaserEx(type, start, end, bend, width, segment_length, wobble, bend_amount, colour, 0);
}

extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);
u8 *Unk_006edd80(void);
i32 FUN_006eb450(i32 a, i32 b, i32 c);
void FUN_0070dc40(i32 a);

void NuLgtArcLaserDraw(i32 paused) {
    i32 i;
    f32 tex_v[4];
    f32 tex_u[4];
    NUVEC4 *vertices;
    NUMTX *clip;
    NUVEC offset;
    NUVEC perpendicular;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 length;
    f32 bend;
    f32 width_scale;
    f32 fraction;
    f64 next_fraction;
    f64 wobble_limit;
    f32 wobble_x;
    f32 wobble_y;
    f32 arc;
    NULGTVERTEX *vertex;
    NUVEC4 *bow;

    tex_v[0] = NuLgtArcMtl[0].v0;
    tex_v[1] = NuLgtArcMtl[0].v0;
    tex_v[2] = NuLgtArcMtl[0].v1;
    tex_v[3] = NuLgtArcMtl[0].v1;
    if (paused) {
        NuLgtArcLaserCnt = NuLgtArcLaserOldCnt;
    }
    if (NuLgtArcMtl[0].material == NULL || NuLgtArcLaserCnt == 0) {
        NuLgtArcLaserOldCnt = 0;
        return;
    }

    vertices = (NUVEC4 *)NuScratchAlloc32(0xc0);
    bow = &vertices[10];
    clip = (NUMTX *)Unk_006edd80();
    if (FUN_006eb450(1, 2, 0)) {
        NuPrimPushCoordinateSystem2(0);
        FUN_006cc500(12, 5, (PrimMtl *)NuLgtArcMtl[0].material);
        for (i = 0; i < NuLgtArcLaserCnt; ++i) {
            vertices[4].x = NuLgtArcLaserData[i].start.x;
            vertices[4].y = NuLgtArcLaserData[i].start.y;
            vertices[4].z = NuLgtArcLaserData[i].start.z;
            vertices[4].w = 1.0f;
            NuVec4MtxTransformVU0(&vertices[4], &vertices[4], clip);
            vertices[5].x = NuLgtArcLaserData[i].end.x;
            vertices[5].y = NuLgtArcLaserData[i].end.y;
            vertices[5].z = NuLgtArcLaserData[i].end.z;
            vertices[5].w = 1.0f;
            NuVec4MtxTransformVU0(&vertices[5], &vertices[5], clip);
            if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
                continue;
            }

            if (vertices[4].w < 0.5f) {
                vertices[6].x =
                    (NuLgtArcLaserData[i].start.x - NuLgtArcLaserData[i].end.x) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                    NuLgtArcLaserData[i].end.x;
                vertices[6].y =
                    (NuLgtArcLaserData[i].start.y - NuLgtArcLaserData[i].end.y) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                    NuLgtArcLaserData[i].end.y;
                vertices[6].z =
                    (NuLgtArcLaserData[i].start.z - NuLgtArcLaserData[i].end.z) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                    NuLgtArcLaserData[i].end.z;
            } else {
                vertices[6].x = NuLgtArcLaserData[i].start.x;
                vertices[6].y = NuLgtArcLaserData[i].start.y;
                vertices[6].z = NuLgtArcLaserData[i].start.z;
            }
            vertices[6].w = 1.0f;
            if (vertices[5].w < 0.5f) {
                vertices[7].x =
                    (NuLgtArcLaserData[i].end.x - NuLgtArcLaserData[i].start.x) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                    NuLgtArcLaserData[i].start.x;
                vertices[7].y =
                    (NuLgtArcLaserData[i].end.y - NuLgtArcLaserData[i].start.y) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                    NuLgtArcLaserData[i].start.y;
                vertices[7].z =
                    (NuLgtArcLaserData[i].end.z - NuLgtArcLaserData[i].start.z) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                    NuLgtArcLaserData[i].start.z;
            } else {
                vertices[7].x = NuLgtArcLaserData[i].end.x;
                vertices[7].y = NuLgtArcLaserData[i].end.y;
                vertices[7].z = NuLgtArcLaserData[i].end.z;
            }
            vertices[7].w = 1.0f;
            NuVec4MtxTransformVU0(&vertices[4], &vertices[6], clip);
            NuVec4ScaleXYZVU0(&vertices[4], &vertices[4], 1.0f / vertices[4].w);
            NuVec4MtxTransformVU0(&vertices[5], &vertices[7], clip);
            NuVec4ScaleXYZVU0(&vertices[5], &vertices[5], 1.0f / vertices[5].w);

            perpendicular.x = (vertices[5].y - vertices[4].y) * (PS2_REZ_W / 240.0);
            perpendicular.y = vertices[4].x - vertices[5].x;
            perpendicular.z = 0.0f;
            NuVecNorm(&perpendicular, &perpendicular);
            perpendicular.x = PS2_REZ_W * 150.0 / 240.0 * NuLgtArcLaserData[i].width * perpendicular.x;
            perpendicular.y = 150.0 * NuLgtArcLaserData[i].width * perpendicular.y;
            dx = vertices[7].x - vertices[6].x;
            vertices[7].x = dx;
            dy = vertices[7].y - vertices[6].y;
            vertices[7].y = dy;
            dz = vertices[7].z - vertices[6].z;
            vertices[7].z = dz;
            vertices[7].w -= vertices[6].w;
            length = dx * dx + dy * dy + dz * dz;
            length = NuFsqrt(length);
            if (!(length > 0.0f)) {
                continue;
            }

            bow->x = NuLgtArcLaserData[i].bend.x;
            bow->y = NuLgtArcLaserData[i].bend.y;
            bow->z = NuLgtArcLaserData[i].bend.z;
            bend = bow->x * bow->x + bow->y * bow->y + bow->z * bow->z;
            if (bend > 0.0f) {
                bend = NuLgtArcLaserData[i].bend_amount / NuFsqrt(bend);
            }
            vertices[10].x *= bend;
            vertices[10].y *= bend;
            vertices[10].z *= bend;
            NuLgtSeed = NuLgtArcLaserData[i].seed;
            length = NuLgtArcLaserData[i].segment_length / length;
            if (length > 1.0f) {
                length = 1.0f;
            }

            tex_u[2] = NuLgtArcMtl[0].u0;
            tex_u[3] = NuLgtArcMtl[0].u1;
            vertices[4].x = vertices[6].x;
            vertices[4].y = vertices[6].y;
            vertices[4].z = vertices[6].z;
            vertices[4].w = 1.0f;
            NuVec4MtxTransformVU0(&vertices[4], &vertices[4], clip);
            NuVec4ScaleXYZVU0(&vertices[4], &vertices[4], 1.0f / vertices[4].w);
            vertices[1].x = vertices[4].x;
            vertices[1].y = vertices[4].y;
            vertices[1].z = vertices[4].z;
            vertices[3].x = vertices[4].x;
            vertices[3].y = vertices[4].y;
            vertices[3].z = vertices[4].z;

            fraction = 0.0f;
            wobble_limit = 1.0 - 1.5 * length;
            while (fraction < 1.0f) {
                next_fraction = fraction + length;
                if (next_fraction >= 1.0f) {
                    vertices[5].x = vertices[6].x + vertices[7].x;
                    vertices[5].y = vertices[7].y + vertices[6].y;
                    vertices[5].z = vertices[6].z + vertices[7].z;
                    tex_u[2] = NuLgtArcMtl[0].u1 + (1.0f - fraction) * (NuLgtArcMtl[0].u0 - NuLgtArcMtl[0].u1) / length;
                } else {
                    arc = NuSinApprox((i32)(next_fraction * 32768.0));
                    vertices[5].x = vertices[7].x * next_fraction + vertices[6].x + arc * bow->x;
                    vertices[5].y = vertices[7].y * next_fraction + vertices[6].y + arc * bow->y;
                    vertices[5].z = vertices[7].z * next_fraction + vertices[6].z + arc * bow->z;
                }
                vertices[5].w = 1.0f;
                NuVec4MtxTransformVU0(&vertices[5], &vertices[5], clip);
                width_scale = 1.0f / vertices[5].w;
                NuVec4ScaleXYZVU0(&vertices[5], &vertices[5], width_scale);

                if (fraction < wobble_limit && NuLgtSeed != 0) {
                    NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff;
                    wobble_y = (f32)((NuLgtSeed & 0xff) - 128);
                    wobble_x = wobble_y * perpendicular.x * NuLgtArcLaserData[i].wobble * width_scale;
                    wobble_y = wobble_y * perpendicular.y * NuLgtArcLaserData[i].wobble * width_scale;
                } else {
                    wobble_x = 0.0f;
                    wobble_y = 0.0f;
                }
                offset.x = width_scale * perpendicular.x;
                offset.y = width_scale * perpendicular.y;
                vertices[0].x = vertices[5].x - offset.x + wobble_x;
                vertices[0].y = vertices[5].y - offset.y + wobble_y;
                vertices[0].z = vertices[5].z;
                vertices[2].x = vertices[5].x + offset.x + wobble_x;
                vertices[2].y = vertices[5].y + offset.y + wobble_y;
                vertices[2].z = vertices[5].z;
                if (!(vertices[0].x < -50.0 && vertices[1].x < 50.0) && !(vertices[0].x > 700.0f && vertices[1].x > 700.0f) &&
                    !(vertices[0].y < -50.0 && vertices[1].y < -50.0) && !(vertices[0].y > 530.0f && vertices[1].y > 530.0f)) {
#define ARC_VERTEX(k)                                                                                                                      \
    NuPrim2DAddCLR(NuLgtArcLaserData[i].colour);                                                                                           \
    vertex = ((NUPRIM_SBP *)NuPrimStreamBufferPointer)->vertex_ptr;                                                                        \
    vertex->u = tex_u[2 + (k & 1)];                                                                                                        \
    vertex->v = tex_v[k];                                                                                                                  \
    NuPrim2DAddXYZ(vertices[k].x, vertices[k].y, vertices[k].z)
                    ARC_VERTEX(0);
                    ARC_VERTEX(1);
                    ARC_VERTEX(2);
                    ARC_VERTEX(1);
                    ARC_VERTEX(3);
                    ARC_VERTEX(2);
#undef ARC_VERTEX
                }
                vertices[1].x = vertices[0].x;
                vertices[1].y = vertices[0].y;
                vertices[1].z = vertices[0].z;
                vertices[3].x = vertices[2].x;
                vertices[3].y = vertices[2].y;
                vertices[3].z = vertices[2].z;
                fraction = (f32)next_fraction;
            }
        }
        NuPrim3DEnd();
        NuPrimPopCoordinateSystem2();
        FUN_0070dc40(0);
        NuLgtArcLaserOldCnt = NuLgtArcLaserCnt;
        NuLgtArcLaserCnt = 0;
        if (!paused) {
            ++NuLgtArcLaserFrame;
        }
    }
    NuScratchRelease();
}

void **Unk006ce5b0Iter::Deref() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    return ptr;
}

struct Unk006ce610Iter {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    void **Deref();
};

struct Unk006ce5e0Iter {
    void *container;
    void **ptr;
    bool NotEqual(const Unk006ce5e0Iter &other) const;
};

bool Unk006ce5e0Iter::NotEqual(const Unk006ce5e0Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr != other.ptr;
}

void **Unk006ce610Iter::Deref() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    return ptr;
}

struct Unk006ce640Iter {
    void *container;
    void **ptr;
    bool NotEqual(const Unk006ce640Iter &other) const;
};

bool Unk006ce640Iter::NotEqual(const Unk006ce640Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr != other.ptr;
}

struct Unk006ce670 {
    Unk006ce670(i32 a);
};

Unk006ce670::Unk006ce670(i32 a) {
}

struct Unk006ce680 {
    Unk006ce680(i32 a);
};

Unk006ce680::Unk006ce680(i32 a) {
}

Unk006c9c60Iter *Unk006c9c60Iter::Next3() {
    if (cont == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < cont->end)) {
        _invalid_parameter_noinfo();
    }
    ptr += 8;
    return this;
}

struct Unk006ce6c0Iter {
    struct View {
        char pad0[8];
        char *end;
    } *container;

    char *ptr;
    Unk006ce6c0Iter &Next8();
};

Unk006ce6c0Iter &Unk006ce6c0Iter::Next8() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ptr += 8;
    return *this;
}

struct Elem8C {
    u32 a;
    u32 b;
};

struct Unk006ce750Iter {
    void *container;
    Elem8C *ptr;
    i32 Diff(const Unk006ce750Iter &other) const;
};

i32 Unk_006ce6f0(void) {
    return 0x1fffffff;
}

struct Unk006f6880Alloc {
    POST_VERTEX_SHADER_CACHE_ENTRY *Allocate(u32 count);
};

POST_VERTEX_SHADER_CACHE_ENTRY *Unk006f6880Alloc::Allocate(u32 count) {
    return std::_Allocate(count, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
}

i32 Unk_006ce720(void) {
    return 0x1fffffff;
}

struct Unk006f68b0Alloc {
    Unk006f33b0Entry *Allocate(u32 count);
};

Unk006f33b0Entry *Unk006f68b0Alloc::Allocate(u32 count) {
    return std::_Allocate(count, (Unk006f33b0Entry *)0);
}

i32 Unk006ce750Iter::Diff(const Unk006ce750Iter &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr - other.ptr;
}

struct Unk006f69b0Cont {
    int f0;
    char *lo;
    char *hi;
};

struct Unk006ce780Iter {
    Unk006f69b0Cont *cont;
    char *ptr;
    Unk006ce780Iter(char *p, Unk006f69b0Cont *c);
};

Unk006ce780Iter::Unk006ce780Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
    if (c == 0 || c->lo > p || p > c->hi) {
        _invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
}

struct Unk006ce7c0Iter {
    void *cont;
    char *ptr;
    int Diff(const Unk006ce7c0Iter &o);
};

int Unk006ce7c0Iter::Diff(const Unk006ce7c0Iter &o) {
    if (cont == 0 || cont != o.cont) {
        _invalid_parameter_noinfo();
    }
    return (ptr - o.ptr) >> 3;
}

struct Unk006ce7f0Iter {
    Unk006f69b0Cont *cont;
    char *ptr;
    Unk006ce7f0Iter(char *p, Unk006f69b0Cont *c);
};

Unk006ce7f0Iter::Unk006ce7f0Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
    if (c == 0 || c->lo > p || p > c->hi) {
        _invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
}

struct Unk006ce830Iter {
    Unk006f69b0Cont *cont;
    char *ptr;
    Unk006ce830Iter &Add(int n);
};

Unk006ce830Iter &Unk006ce830Iter::Add(int n) {
    if (cont == 0) {
        _invalid_parameter_noinfo();
    }
    char *p = ptr + n * 8;
    if (p > cont->hi || p < cont->lo) {
        _invalid_parameter_noinfo();
    }
    ptr += n * 8;
    return *this;
}

struct Unk006ce870Iter {
    Unk006f69b0Cont *cont;
    char *ptr;
    Unk006ce870Iter &Add(int n);
};

Unk006ce870Iter &Unk006ce870Iter::Add(int n) {
    if (cont == 0) {
        _invalid_parameter_noinfo();
    }
    char *p = ptr + n * 8;
    if (p > cont->hi || p < cont->lo) {
        _invalid_parameter_noinfo();
    }
    ptr += n * 8;
    return *this;
}

struct Unk006ce8b0Item {
    char pad[0x90];
};

struct Unk006ce8b0Pool {
    Unk006ce8b0Item items[16];
    u8 occupied[4];
    int cursor;
    void Free(Unk006ce8b0Item *p);
    Unk006ce8b0Item *Alloc();
};

void Unk006ce8b0Pool::Free(Unk006ce8b0Item *p) {
    int index = p - items;
    occupied[index >> 3] &= ~(u8)(1 << (index & 7));
    cursor = index;
}

Unk006ce8b0Item *Unk006ce8b0Pool::Alloc() {
    int i;
    int start = cursor;
    for (i = cursor; i < 16; ++i) {
        if (!(((signed char)occupied[i >> 3] >> (i & 7)) & 1)) {
            goto found;
        }
    }
    for (i = 0; i < start; ++i) {
        if (!(((signed char)occupied[i >> 3] >> (i & 7)) & 1)) {
            goto found;
        }
    }
    return 0;
found:
    occupied[i >> 3] |= (u8)(1 << (i & 7));
    cursor = (i + 1) % 16;
    return &items[i];
}

POST_SHADER_PROGRAM *POST_SHADER_PROGRAM_POOL::Allocate(void) {
    i32 index = cursor;
    for (; index < 64; ++index) {
        if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
            goto found;
        }
    }
    for (index = 0; index < cursor; ++index) {
        if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
            goto found;
        }
    }
    return NULL;
found:
    occupied[index >> 3] |= (u8)(1 << (index & 7));
    cursor = (index + 1) % 64;
    return &programs[index];
}

typedef struct Unk_006cea30_s {
    i32 value; // 0x0
} Unk_006cea30_t;

i32 Unk_006cea30(Unk_006cea30_t *p) {
    return p->value;
}

typedef struct Unk_006cea40_s {
    i32 value; // 0x0
} Unk_006cea40_t;

i32 Unk_006cea40(Unk_006cea40_t *p) {
    return p->value;
}

struct Unk_006cea50_Pair {
    u32 a; // 0x0
    u32 b; // 0x4
};

void __stdcall Unk_006cea50(Unk_006cea50_Pair *dst, const Unk_006cea50_Pair &src) {
    if (dst != NULL) {
        *dst = src;
    }
}

void __stdcall Unk_006cea70(i32 a) {
}

struct Unk_006cea80_Pair {
    u32 a; // 0x0
    u32 b; // 0x4
};

void __stdcall Unk_006cea80(Unk_006cea80_Pair *dst, const Unk_006cea80_Pair &src) {
    if (dst != NULL) {
        *dst = src;
    }
}

void __stdcall Unk_006ceaa0(i32 a) {
}

struct Unk006ceab0Pair {
    u32 a;
    u32 b;
};

struct Unk006ceaf0Pair {
    u32 a;
    u32 b;
};

template Unk006ceab0Pair *stdext::_Unchecked_move_backward<Unk006ceab0Pair *, Unk006ceab0Pair *>(Unk006ceab0Pair *, Unk006ceab0Pair *,
                                                                                                 Unk006ceab0Pair *);

template Unk006ceaf0Pair *stdext::_Unchecked_move_backward<Unk006ceaf0Pair *, Unk006ceaf0Pair *>(Unk006ceaf0Pair *, Unk006ceaf0Pair *,
                                                                                                 Unk006ceaf0Pair *);

u32 *CopyPairs(u32 *first, u32 *last, u32 *dest) {
    for (; first != last; first += 2, dest += 2) {
        if (dest) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
    }
    return dest;
}

u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest) {
    for (; first != last; first += 2, dest += 2) {
        if (dest) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
    }
    return dest;
}

nueffecttex_s *Unk_006ceb90(i32 width, i32 height, i32 levels, i32 format, i32 usage) {
    return NuEffectTexCreate2D(width, height, levels, format, usage);
}

// The stencil shadow maps' slots, only the fields used here.
struct Unk6ceba0Slot {
    void *surface;               // 0x00
    struct Unk6cb4b0Tex *source; // 0x04
    i32 id;                      // 0x08
    char pad0c[0x90 - 0xc];
};

extern Unk6ceba0Slot g_unk029de0e4[16];

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006ceba0(void) {
    for (i32 i = 0; i < 16; ++i) {
        Unk6ceba0Slot *slot = &g_unk029de0e4[i];
        if (slot->id != 0 && slot->source != 0) {
            slot->surface = *(void **)slot->source;
            FUN_006cb4b0(slot->source, 0, 0);
            u32 flags = 0;
            if (g_unk029ddd10 != 4 || g_unk_029ddd14 != 0) {
                flags = 1;
            }
            PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
        }
    }
}

struct Unk6f6d20Ent {
    u32 first;
    u32 *p;
    i32 q;
    char pad[0x90 - 12];
};

void NuTexDestroyId(i32 texture_id);

// The pool's bookkeeping, right after its 16 records.
struct Unk006cec10Pool {
    u8 occupied[4];
    i32 cursor;
};

extern Unk006cec10Pool g_unk029de968;

void FUN_006cec10(void *, i32 texture_id) {
    Unk006ca390Tex *texture = (Unk006ca390Tex *)NuTextureGetDimensions(texture_id);
    if (texture != NULL) {
        NuTexDestroyId(texture_id);
        i32 index = texture - g_Unk029de068;
        g_unk029de968.occupied[index >> 3] &= ~(1 << (index & 7));
        g_unk029de968.cursor = index;
    }
}

extern u32 g_unk009cbd1c;

// the device's texture caps
void Unk_006d7340(i32 width, i32 height);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006cec70(u32 a, u32 b) {
    g_unk00972dac = a;
    if (a >= 0x200) {
        g_unk00972dac = 0x200;
    }
    g_unk00972db0 = b;
    if (b >= 0x200) {
        g_unk00972db0 = 0x200;
    }
    if ((g_unk009cbd1c & 2) || (g_unk009cbd1c & 0x100)) {
        u32 p = 1;
        u32 q = 1;
        for (;;) {
            u32 m = a < 0x200 ? a : 0x200;
            if (p > m) {
                break;
            }
            p += p;
        }
        g_unk00972dac = p >> 1;
        for (;;) {
            u32 m = b < 0x200 ? b : 0x200;
            if (q > m) {
                break;
            }
            q += q;
        }
        g_unk00972db0 = q >> 1;
    }
    Unk_006d7340(a, b);
    nueffecttex_s *tex = NuEffectTexAlloc();
    PCGraphicsInitRenderTexture(tex, g_unk00972dac, g_unk00972db0, 0, 1, 0, 2);
    g_unk029ddcf8 = tex;
    tex = NuEffectTexAlloc();
    PCGraphicsInitRenderTexture(tex, a, b, 1, 1, 0, 2);
    *(nueffecttex_s **)&g_unk029ddcfc = tex;
}

struct nushaderprogram_s;

struct Unk006f4a80Tex {
    char pad0[4];
    u16 width;
    u16 height;
    char pad8[0xc];
    i32 kind;
    char pad1c[0x18];
    i32 f30;
};

extern nueffecttex_s *g_unk029f3e5c;

void FUN_006e7020(void **pair);
extern f32 g_unk009a2294;
extern f32 g_unk009a2290;

void FUN_006f4a80(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level);

struct Unk6f87d0Sampler {
    u32 low : 8;
    u32 address_u : 3; // 8
    u32 pad11 : 6;
    u32 min_filter : 3; // 17
};

static void SetStageAddress(StageTexView *texture, u32 u, u32 v) {
    ((Unk6f87d0Sampler *)&texture->flags)->address_u = u;
    ((Unk6f87d0AddressV *)&texture->flags)->address_v = v;
}

static void SetStageFilter(StageTexView *texture, u32 min, u32 mag) {
    ((Unk6f87d0Sampler *)&texture->flags)->min_filter = min;
    ((Unk6f87d0FilterPair *)&texture->flags)->mag_mip_filter = mag;
}

struct Unk6f7080Lod {
    u32 min_lod : 4;
    u32 max_lod : 4;
};

#define SET_STAGE_LOD(texture_, lo_, hi_)                                                                                                  \
    do {                                                                                                                                   \
        ((Unk6f7080Lod *)&(texture_)->flags)->min_lod = (lo_);                                                                             \
        ((Unk6f7080Lod *)&(texture_)->flags)->max_lod = (hi_);                                                                             \
    } while (0)

extern i32 g_unk029dcbfc;

void NuTexSetViewport(int x, int y, int w, int h);

class CD3DCore_6ceda0 {
  public:
    void FUN_0052b0e0(char flag);
    void FUN_0052b1c0();
    i32 FUN_0052bac0();
    i32 FUN_0052bae0();
    void FUN_0052bb00(char a, char b, i32 mode);
    void FUN_0052b200();
    void FUN_0052d040();
    void FUN_0052df40(u32 color);
    void FUN_0052ddc0(char flag);
    void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_0052d130(RtView *rt, i32 index);
    void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
    i32 FUN_0052b020();
    void DrawGrid();
    void FUN_0052b2f0(char flag);
    void FUN_0052b3f0(char flag);
    void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
};

struct Unklb1x_6f6_e20Tex {
    i32 f0;
    char pad4[6];
    u16 levels;
    char pad0c[0x1c];
    i32 f28;
    char pad2c[4];
    i32 f30;
    i32 f34;
};

struct Unk6f6e20Com {
    struct V {
        void *p0, *p1;
        void(__stdcall *Release)(Unk6f6e20Com *);
    } *vtbl;
};

// PC_EFFECT_SURFACE's layout without its destructor: a local of it gets no EH
// frame, and the destructor is Release() below.
struct Unklb1x_6f6_e20Surf {
    Unklb1x_6f6_e20Tex *texture;
    u8 owns_texture;
    Unk6f6e20Com *surface;
    i32 padc, pad10, pad14;
    i16 registry_index;

    __forceinline void Release() {
        if (texture && texture->f28) {
            surface = 0;
        }
        if (surface) {
            surface->vtbl->Release(surface);
            surface = 0;
        }
        if (texture && owns_texture) {
            PCGraphicsDestroyRenderTexture(texture);
        }
        PcSurfaceRegistry[registry_index] = 0;
    }
};

struct Unklb1x_6f6_f50Tex {
    char pad[0x38];
};

struct Unk6ceda0Lod {
    u32 min_lod : 4;
    u32 max_lod : 4;
};

extern void *g_unk029ddcec;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void NuPostFilter::blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                           nushaderprogram_s *program) {
    f32 weights[4] = {0.25f, 0.25f, 0.25f, 0.25f};
    f32 offset = 1.0f;
    f32 radius = (f32)ceil((f64)scale);
    i32 guard = (i32)radius * 3;
    i32 work_width = ((Unk6cb4b0Tex *)g_unk029f3ab8)->width;
    i32 work_height = ((Unk6cb4b0Tex *)g_unk029f3ab8)->height;
    FUN_006bdb60((void **)program);
    for (i32 lod = 0; lod < b; ++lod) {
        nueffecttex_s *input;
        i32 input_lod;
        if (lod == 0) {
            input = src;
            input_lod = src_level;
        } else {
            input = c ? dst : dst + dst_level + lod - 1;
            input_lod = c ? dst_level + lod - 1 : 0;
        }
        nueffecttex_s *output = c ? dst : dst + dst_level + lod;
        i32 output_lod = c ? dst_level + lod : 0;
        for (i32 pass = 0; pass < a; ++pass) {
            i32 width = ((u32)((Unk6cb4b0Tex *)input)->width >> (u16)input_lod) & ~1;
            i32 height = ((u32)((Unk6cb4b0Tex *)input)->height >> (u16)input_lod) & ~1;
            i32 output_width = ((u32)((Unk6cb4b0Tex *)output)->width >> (u16)output_lod) & ~1;
            i32 output_height = ((u32)((Unk6cb4b0Tex *)output)->height >> (u16)output_lod) & ~1;
            f32 dx = scale / (f32)width;
            f32 dy = scale / (f32)height;
            __declspec(align(16)) NUVEC4 horizontal[4];
            __declspec(align(16)) NUVEC4 vertical[4];
            horizontal[0].z = 0.0f;
            horizontal[0].w = 0.0f;
            horizontal[1].z = 0.0f;
            horizontal[1].w = 0.0f;
            horizontal[2].z = 0.0f;
            horizontal[2].w = 0.0f;
            horizontal[3].z = 0.0f;
            horizontal[3].w = 0.0f;
            vertical[0].z = 0.0f;
            vertical[0].w = 0.0f;
            vertical[1].z = 0.0f;
            vertical[1].w = 0.0f;
            vertical[2].z = 0.0f;
            vertical[2].w = 0.0f;
            vertical[3].z = 0.0f;
            vertical[3].w = 0.0f;
            horizontal[0].x = dx * -0.5;
            horizontal[0].y = dy * offset;
            vertical[0].x = dx * 0.5;
            vertical[0].y = dy * offset;
            horizontal[1].x = dx * offset;
            horizontal[1].y = dy * 0.5;
            vertical[1].x = dx * offset;
            vertical[1].y = dy * -0.5;
            horizontal[2].x = dx * 0.5;
            horizontal[2].y = dy * -offset;
            vertical[2].x = dx * -0.5;
            vertical[2].y = dy * -offset;
            horizontal[3].x = dx * -offset;
            horizontal[3].y = dy * 0.5;
            vertical[3].x = dx * -offset;
            vertical[3].y = dy * -0.5;
            f32 bias[4] = {1.0f, 1.0f, g_unk00973714 / (f32)width, g_unk00973714 / (f32)height};
            f32 output_bias[4] = {(f32)output_width / (f32)work_width, (f32)output_height / (f32)work_height,
                                  g_unk00973710 / (f32)work_width, g_unk00973710 / (f32)work_height};
            FUN_006cb4b0((Unk6cb4b0Tex *)g_unk029f3ab8, 0, 0);
            PCDeviceSetVertexShaderConstantsF(0, &horizontal[0].x, 4);
            PCDeviceSetVertexShaderConstantsF(4, bias, 1);
            PCDeviceSetPixelShaderConstantsF(0, weights, 1);
            StageTexView *in = (StageTexView *)input;
            SetStageAddress(in, 3, 3);
            SetStageFilter(in, 2, 10);
            SET_STAGE_LOD(in, input_lod, input_lod);
            PCGraphicsBindStageTexture(0, in);
            PCGraphicsBindStageTexture(1, in);
            PCGraphicsBindStageTexture(2, in);
            PCGraphicsBindStageTexture(3, in);
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            FUN_006bdb60((void **)g_unk029ddcec);
            PCGraphicsBindStageTexture(0, in);
            if (output_height < work_height) {
                f32 edge[4] = {1.0f, 0.0f, 0.0f, 1.0f};
                PCDeviceSetVertexShaderConstantsF(0, edge, 1);
                SetVp6c87d0(0, output_height, output_width, guard);
                ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            }
            if (output_width < work_width) {
                f32 edge[4] = {0.0f, 1.0f, 1.0f, 0.0f};
                SetVp6c87d0(output_width, 0, guard, output_height);
                PCDeviceSetVertexShaderConstantsF(0, edge, 1);
                ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            }
            FUN_006cb4b0((Unk6cb4b0Tex *)output, 0, output_lod);
            FUN_006bdb60((void **)program);
            PCDeviceSetVertexShaderConstantsF(0, &vertical[0].x, 4);
            PCDeviceSetVertexShaderConstantsF(4, output_bias, 1);
            PCDeviceSetPixelShaderConstantsF(0, weights, 1);
            StageTexView *out = (StageTexView *)output;
            SetStageAddress(out, 3, 3);
            SetStageFilter(out, 2, 10);
            SET_STAGE_LOD(out, output_lod, output_lod);
            SetStageAddress((StageTexView *)g_unk029f3ab8, 3, 3);
            SetStageFilter((StageTexView *)g_unk029f3ab8, 2, 2);
            PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029f3ab8);
            PCGraphicsBindStageTexture(1, (StageTexView *)g_unk029f3ab8);
            PCGraphicsBindStageTexture(2, (StageTexView *)g_unk029f3ab8);
            PCGraphicsBindStageTexture(3, (StageTexView *)g_unk029f3ab8);
            ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
            input = output;
            input_lod = output_lod;
        }
    }
}

NuMainFilter::NuMainFilter() {
    if (!g_unk00920825) {
        program_scale = 0.25f;
    }
}

bool NuMainFilterGen::isEnabled() {
    return active_filter_count != 0;
}

extern const i32 g_unk00869678;

// the shadow textures' width
extern const i32 g_unk0086967c;

// how many

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void NuDeferredFilter::initTextureResources(i32 width, i32 height) {
    if (g_shadowMethod != 2) {
        return;
    }
    if (g_unk009cc420) {
        for (i32 i = 0; i < g_unk00869688; i++) {
            nueffecttex_s *tex = NuEffectTexAlloc();
            PCGraphicsInitRenderTexture(tex, g_unk00869678, g_unk0086967c, 1, 1, 0, 0xe);
            tex28[i] = (EffectTexFlagsView *)tex;
            tex28[i]->flags = (tex28[i]->flags & 0xfc13ffff) | 0x120000;
        }
        for (i32 i = 0; i < g_unk00869688; i++) {
            if (i == 0) {
                nueffecttex_s *tex = NuEffectTexAlloc();
                PCGraphicsInitRenderTexture(tex, g_unk00869678, g_unk0086967c, 1, 1, 0, 0xf);
                tex20[0] = tex;
            } else {
                tex20[i] = tex20[0];
            }
        }
    } else {
        for (i32 i = 0; i < g_unk00869688; i++) {
            nueffecttex_s *tex = NuEffectTexAlloc();
            PCGraphicsInitRenderTexture(tex, g_unk00869678, g_unk0086967c, 1, 1, 0, 0xf);
            tex20[i] = tex;
        }
        for (i32 i = 0; i < g_unk00869688; i++) {
            if (i == 0) {
                nueffecttex_s *tex = NuEffectTexAlloc();
                PCGraphicsInitRenderTexture(tex, g_unk00869678, g_unk0086967c, 1, 1, 0, 0xe);
                tex28[0] = (EffectTexFlagsView *)tex;
            } else {
                tex28[i] = tex28[0];
            }
        }
    }
    NuDeferredFilterGen::initTextureResources(width, height);
}

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void NuMotionAccumFilter::initTextureResources(i32 width, i32 height) {
    NuMotionAccumFilterGen::initTextureResources(width, height);
    nueffecttex_s *tex = NuEffectTexAlloc();
    PCGraphicsInitRenderTexture(tex, width, height, 1, 1, 0, 2);
    texture = tex;
}

struct CD3DCoreStretch2 {
    void FUN_00525400(struct GRAPHICS_RENDER_TEXTURE *texture);
};

class CD3DCoreStretch {
  public:
    void FUN_005254e0(GRAPHICS_RENDER_TEXTURE *texture);
};

// NuMotionAccumFilter, the fields render uses.
struct Unk6cff80Filter {
    char pad0[8];
    void **shaders;     // 0x08
    nueffecttex_s *cur; // 0x0c
    i32 count;          // 0x10
    char pad14[4];
    f32 exponent; // 0x18
    i32 divisor;  // 0x1c
    i32 limit;    // 0x20
    i32 index;    // 0x24
    char pad28[0xac - 0x28];
    nueffecttex_s *accum; // 0xac
};

extern nushaderprogram_s *g_unk029f3a88;

f32 NuPowCached(f32 base, f32 exponent);

// from lb1 nu2api/nu3d/unk_006e8e90.cpp
void NuMotionAccumFilter::render() {
    Unk6cff80Filter *self = (Unk6cff80Filter *)this;
    f32 w[256];
    i32 mode = g_unk029ddd10;
    Unk6ca7b0Tex *src = (Unk6ca7b0Tex *)g_unk009cc3bc;
    if (g_menuMultisampleMode != 0) {
        ((CD3DCoreStretch *)&PCDeviceBackend)->FUN_005254e0((GRAPHICS_RENDER_TEXTURE *)src);
    }
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    f32 sum = 0.0f;
    SetStageFilter((StageTexView *)src, 1, 1);
    SetStageAddress((StageTexView *)src, 3, 3);
    SetStageFilter((StageTexView *)self->cur, 1, 1);
    SetStageAddress((StageTexView *)self->cur, 3, 3);
    for (i32 i = 0; i < self->count; i++) {
        f32 x = (f32)(i + 1) / self->count;
        f32 v = NuPowCached(x, self->exponent);
        w[i] = v;
        sum += v;
    }
    for (i32 i = 0; i < self->count; i++) {
        w[i] = w[i] * (1.0f / sum);
    }
    sum = 0.0f;
    for (i32 i = 0; i < self->count; i++) {
        sum += w[i];
        w[i] = w[i] / sum;
    }
    if (self->divisor > 1 && self->limit > self->count) {
        for (i32 i = 0; i < self->count; i++) {
            w[i] = w[i] / (f32)self->divisor;
        }
    }
    if (self->index == 0 && self->divisor > 1) {
        FUN_006cb4b0((Unk6cb4b0Tex *)self->accum, 0, 0);
        PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
    }
    FUN_006bdb60((void **)self->shaders);
    i32 idx = self->index;
    if (self->limit > self->count) {
        idx = idx / self->divisor;
    }
    f32 c[4];
    c[0] = w[idx];
    c[1] = 0.0f;
    c[2] = 0.0f;
    c[3] = 0.0f;
    PCDeviceSetPixelShaderConstantsF(0x8a, c, 1);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 0);
    PCGraphicsBindStageTexture(0, (StageTexView *)src);
    PCGraphicsBindStageTexture(1, (StageTexView *)self->accum);
    FUN_006cb4b0((Unk6cb4b0Tex *)self->cur, 0, 0);
    ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
    FUN_006bdb60((void **)g_unk029f3a88);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 0);
    PCGraphicsBindStageTexture(0, (StageTexView *)self->cur);
    FUN_006cb410(mode);
    ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
    nueffecttex_s *t = self->accum;
    self->accum = self->cur;
    self->cur = t;
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(1, 0);
    self->index++;
    if (self->index == self->limit) {
        self->index = 0;
    }
}

struct Unk6d04c0Sampler3 {
    u32 low : 17;
    u32 min_filter : 3; // 17
    u32 mag_filter : 3; // 20
    u32 mip_filter : 3; // 23
};

struct Unk6cf840Params {
    char pad0[4];
    f32 near_angle; // 0x04
    f32 near_scale; // 0x08
    f32 far_angle;  // 0x0c
    f32 far_scale;  // 0x10
    f32 intensity;  // 0x14
    char pad18[8];
    f32 blend; // 0x20
    char pad24[4];
    i32 directional;          // 0x28
    NUVEC direction;          // 0x2c
    f32 direction_near_angle; // 0x38
    f32 direction_far_scale;  // 0x3c
    f32 direction_far_angle;  // 0x40
    f32 direction_near_scale; // 0x44
    f32 direction_bias;       // 0x48
};

struct __declspec(align(16)) Unk6cf840Vec {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w; // 0x0c

    Unk6cf840Vec() {
    }
};

struct Unk6cf840View {
    char pad0[0x20];
    void **directional_plain; // 0x20
    char pad24[4];
    void **directional_program; // 0x28
    char pad2c[0x70 - 0x2c];
    f32 program_scale; // 0x70
    char pad74[0x7c - 0x74];
    Unk6cf840Params *bloom; // 0x7c
    char pad80[0x150 - 0x80];
    void **plain;    // 0x150
    void **program;  // 0x154
    u32 uniforms[4]; // 0x158
};

extern nushaderprogram_s *g_unk029ddce8;
extern NUMTX PcGeometryViewMatrix;
extern NUMTX PcGeometryProjectionMatrix;

void NuMtxInvH(NUMTX *out, NUMTX *in);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void NuMainFilter::RenderBloom() {
    Unk6cf840View *self = (Unk6cf840View *)this;
    i32 mode = g_unk029ddd10;
    Unk6ca7b0Tex *src = (Unk6ca7b0Tex *)g_unk009cc3bc;
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523540((char *)&attachment, 2);
    NuPostFilter::blurSM1(g_unk029ddcf8, 0, g_unk029ddcf8, 0, 2, 1, false, 1.0f, g_unk029ddce8);
    FUN_006cb410(mode);
    void **program;
    if (self->bloom->directional) {
        program = mode == 3 && src ? self->directional_program : self->program;
    } else {
        program = mode == 3 && src ? self->directional_plain : self->plain;
    }
    FUN_006bdb60(program);
    if (PCDeviceHardwareVertexProcessingPC < 4) {
        NUMTX view_inverse;
        NuMtxInvH(&view_inverse, &PcGeometryViewMatrix);
        PCDeviceSetVertexShaderConstantsF(12, (f32 *)&view_inverse, 4);
        f32 fovy;
        f32 aspect;
        f32 z_near;
        f32 z_far;
        NuMtxGetPerspectiveD3D(&PcGeometryProjectionMatrix, &fovy, &aspect, &z_near, &z_far);
        __declspec(align(16)) NUVEC4 depth = {z_near, z_far, z_far - z_near, 1.0f / ((f32 *)&PcGeometryProjectionMatrix)[10]};
        PCDeviceSetVertexShaderConstantsF(49, &depth.x, 1);
        __declspec(align(16)) NUVEC4 frustum;
        NuMtxGetFrustumD3D(&PcGeometryProjectionMatrix, &frustum.x, &frustum.y, &frustum.z, &frustum.w, &z_near, &z_far);
        frustum.y = frustum.y - frustum.x;
        frustum.w = frustum.w - frustum.z;
        PCDeviceSetVertexShaderConstantsF(50, &frustum.x, 1);
    }
    f32 blend = self->bloom->blend;
    f32 intensity = self->bloom->intensity * self->program_scale;
    __declspec(align(16)) NUVEC4 primary = {intensity, blend, 0.0f, 0.0f};
    PCDeviceSetVertexShaderConstantsF(self->uniforms[0], &primary.x, 1);
    f32 scale_range = (self->bloom->far_scale - self->bloom->near_scale) * self->bloom->intensity;
    f32 near_angle = self->bloom->near_angle / 180.0;
    f32 angle_range = 180.0 / (self->bloom->far_angle - self->bloom->near_angle);
    __declspec(align(16)) NUVEC4 threshold = {(self->bloom->near_scale * self->bloom->intensity), scale_range, near_angle, angle_range};
    PCDeviceSetVertexShaderConstantsF(self->uniforms[1], &threshold.x, 1);
    if (self->bloom->directional) {
        f32 directional_range = (self->bloom->direction_far_scale - self->bloom->direction_near_scale) * self->bloom->intensity;
        f32 direction_angle = self->bloom->direction_near_angle * 3.1415927410125732 / 180.0;
        f32 direction_angle_range = 180.0 / ((self->bloom->direction_far_angle - self->bloom->direction_near_angle) * 3.1415927410125732);
        __declspec(align(16)) NUVEC4 directional = {(self->bloom->direction_near_scale * self->bloom->intensity), directional_range,
                                                    direction_angle, direction_angle_range};
        PCDeviceSetVertexShaderConstantsF(self->uniforms[2], &directional.x, 1);
        const NUVEC *source = &self->bloom->direction;
        f32 direction_y = source->y;
        f32 direction_z = source->z;
        __declspec(align(16)) NUVEC4 direction = {source->x, direction_y, direction_z, 1.0f};
        NuVecNorm((NUVEC *)&direction, (NUVEC *)&direction);
        direction.w = 1.0f;
        direction.w = self->bloom->direction_bias;
        PCDeviceSetVertexShaderConstantsF(self->uniforms[3], &direction.x, 1);
    }
    if (mode == 3 && src) {
        Unk6d04c0Sampler3 *sampler = (Unk6d04c0Sampler3 *)&((StageTexView *)src)->flags;
        sampler->min_filter = 2;
        sampler->mag_filter = 2;
        sampler->mip_filter = 0;
        PCGraphicsBindStageTexture(0, (StageTexView *)src);
    }
    SetStageFilter6d04c0((StageTexView *)g_unk029ddcf8, 2, 2);
    SetStageAddress6d04c0((StageTexView *)g_unk029ddcf8, 3, 3);
    PCGraphicsBindStageTexture(3, (StageTexView *)g_unk029ddcf8);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    if (mode == 3 && src) {
        PCDeviceSetRenderState(0x1b, 0);
        PCDeviceSetRenderState(0xf, 0);
    } else {
        PCDeviceSetRenderState(0x1b, 1);
        PCDeviceSetRenderState(0x13, 2);
        PCDeviceSetRenderState(0x14, 2);
        PCDeviceSetRenderState(0xab, 1);
        PCDeviceSetRenderState(0xf, 0);
        ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 1, 0);
    }
    ((CD3DCoreFilter *)&PCDeviceBackend)->DrawGrid();
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(3, 0);
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        PcUpdateGeometryCameraOrigin(&PcGeometryViewMatrix, &PcGeometryProjectionMatrix);
    }
}

struct Unklb1x_6f8_c00Params {
    f32 f00, f04, f08, f0c, f10, f14;
};

struct Unklb1x_6f8_c00Obj {
    void FUN_lb1x006f8c00();
    char pad0[8];
    void **pair; // 0x08
    char pad0c[4];
    Unklb1x_6f8_c00Params *params; // 0x10
    i32 count;                     // 0x14
    f32 data[1];                   // 0x18
};

struct Unklb1x_6f8_c00Size {
    u32 width;
    u32 height;
};

struct Unklb1x_6f8_280Obj {
    void FUN_lb1x006f8280();
    char pad0[8];
    Unklb1x_6f5_590Shaders *shaders; // 0x08
    Unklb1x_6f5_590Tex *cur;         // 0x0c
    i32 count;                       // 0x10
    char pad14[4];
    f32 exponent; // 0x18
    i32 divisor;  // 0x1c
    i32 limit;    // 0x20
    i32 index;    // 0x24
    char pad28[0xac - 0x28];
    Unklb1x_6f5_590Tex *accum; // 0xac
};

struct CD3DCoreStretchB {
    void FUN_005254e0(void *texture);
};

struct Pair8 {
    u32 a;
    u32 b;
};

struct PairIterPostInc {
    struct View {
        char pad0[8];
        Pair8 *end;
    } *container;

    Pair8 *ptr;
    PairIterPostInc PostInc(int);
};

struct DebrisFrame { // 0x28
    NUVEC position;  // 0x00
    NUVEC corner2;   // 0x0c
    NUVEC corner1;   // 0x18
    u32 colour;      // 0x24
};

struct DebrisPartHeader {
    u8 pad0[0x10];
    f32 gravity; // 0x10
    u8 pad14[0x28 - 0x14];
    f32 u0; // 0x28
    f32 v0; // 0x2c
    f32 u1; // 0x30
    f32 v1; // 0x34
    u8 pad38[0x4c - 0x38];
    DebrisFrame frames[1]; // 0x4c
};

struct DebrisParticle {   // 0x20
    NUVEC position;       // 0x00
    f32 start_time;       // 0x0c
    NUVEC momentum;       // 0x10
    f32 inverse_lifetime; // 0x1c
};

struct DebrisChunk {
    u8 pad0[0x20];
    DebrisParticle particles[32];
};

struct DebrisMaterial {
    u8 pad0[0x99];
    u8 kind;
};

struct DebrisVertex { // 0x18
    NUVEC position;
    u32 colour;
    f32 u;
    f32 v;
};

struct DebrisPacket { // 0x14
    u8 use_system_memory;
    u8 pad1[3];
    u32 buffer_index;
    i32 first_vertex;
    i32 vertex_count;
    void *material;
};

void NuRndrParticleSetRepeat(NUVEC *position);

i32 FUN_006c4c80(void);

static i32 NuDebrisUseSystemMemory = 0;
static DebrisPacket *NuDebrisCurrentPacket = 0;

typedef struct NU_POST_SPEED_PARAMETERS { // size 0x8c
    i32 enabled;                          // 0x00
    NUMTX previous;                       // 0x04
    NUMTX current;                        // 0x44
    f32 frame_time;                       // 0x84
    f32 scale;                            // 0x88
} NU_POST_SPEED_PARAMETERS;

typedef struct NU_POST_DOF_PARAMETERS { // size 0x18
    i32 enabled;                        // 0x00
    f32 strength;                       // 0x04
    f32 near_distance;                  // 0x08
    f32 far_distance;                   // 0x0c
    i32 mode;                           // 0x10
    i32 bias;                           // 0x14
} NU_POST_DOF_PARAMETERS;

typedef struct nurndrlibscene_s { // size 0x218
    i32 scene_id;                 // 0x000
    u32 clear_flags;              // 0x004
    u32 clear_flags_08;           // 0x008
    i32 bg_colour;                // 0x00c
    f32 clear_alpha;              // 0x010
    f32 viewport_x;               // 0x014
    f32 viewport_y;               // 0x018
    f32 calc_1c;                  // 0x01c
    f32 calc_20;                  // 0x020
    u32 render_frame_flags;       // 0x024
    u32 burnout_enabled;          // 0x028
    u8 burnout_intensity;         // 0x02c
    f32 burnout_flare;            // 0x030
    f32 burnout_threshold;        // 0x034
    i32 dyn_light_count;          // 0x038
    void *dyn_light_ptr;          // 0x03c
    i32 light_render_set;         // 0x040
    u8 opaque_44_48[0x4];         // 0x044
    u32 deferred_shading_enabled; // 0x048

    union { // size 0xc

        struct {                  // size 0xc
            f32 clear_alpha_4c;   // 0x04c
            u8 opaque_50_58[0x8]; // 0x050
        };

        f32 shadow_coefficients[3];
    }; // 0x04c

    union { // size 0x54

        struct {                   // size 0x54
            u32 bloom_enabled;     // 0x058
            u8 opaque_5c_ac[0x50]; // 0x05c
        };

        BURN_PARAMETERS burnout_parameters;
    }; // 0x058

    NU_POST_DOF_PARAMETERS dof;          // 0x0ac
    u32 texture_blend_enabled;           // 0x0c4
    i32 texture_blend_arg0;              // 0x0c8
    i32 texture_blend_arg1;              // 0x0cc
    NUVEC4 texture_blend_parameters;     // 0x0d0
    u32 motion_params_set;               // 0x0e0
    u32 motion_effect_set;               // 0x0e4
    NUMTX motion_previous;               // 0x0e8
    NUMTX motion_current;                // 0x128
    f32 motion_scale;                    // 0x168
    f32 motion_maximum;                  // 0x16c
    f32 motion_falloff;                  // 0x170
    u32 accumulation_params_set;         // 0x174
    u32 accumulation_effect_set;         // 0x178
    i32 accumulation_frames;             // 0x17c
    f32 accumulation_mode;               // 0x180
    f32 accumulation_blend;              // 0x184
    NU_POST_SPEED_PARAMETERS speed_blur; // 0x188
    i32 backbuffer_copy_texture;         // 0x214
} NURNDRLIBSCENE;

extern NURNDRLIBSCENE currentScene;

f32 NuRndrFxPreviousHeight = -10000.0f;

u32 NuRndrFxColour = 0;

f32 NuRndrFxHeight = -10000.0f;
f32 NuRndrFxHeightOverride = 0;

void NuLgtArcLaserDraw(i32 paused);
void NuLgtLaserDraw(i32 paused);

void NuRndrFx(i32 paused, void *context) {
    NuLgtLaserDraw(paused);
    NuLgtArcLaserDraw(paused);
    if (NuRndrFxHeightOverride != 0.0f) {
        NuRndrFxHeight = NuRndrFxHeightOverride;
        NuRndrFxColour = 0xc04080c0;
    }
    if (paused != 0) {
        NuRndrFxHeight = NuRndrFxPreviousHeight;
    } else {
        NuRndrFxPreviousHeight = NuRndrFxHeight;
    }
    currentScene.clear_flags = 1;
}

void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk, DebrisMaterial *material, f32 time, NUMTX *matrix, i32 particle_type,
                      f32 unused_a, f32 unused_b, f32 unused_c, f32 near_clip) {
    u32 emitted = 0;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    i32 i;
    if (material->kind == 0x97) {
        u0 = 0.0f;
        u1 = 1.0f;
        v1 = 1.0f;
        v0 = 0.0f;
    } else {
        u0 = header->u0;
        u1 = header->u1;
        v0 = header->v0;
        v1 = header->v1;
    }
    for (i = 0; i != 32; ++i) {
        DebrisParticle *particle = &chunk->particles[i];
        f32 age = time - particle->start_time;
        u32 frame_index = (u32)(age * particle->inverse_lifetime);
        if (frame_index < 63) {
            f32 fraction = age * particle->inverse_lifetime - (f32)frame_index;
            f32 distance;
            DebrisFrame *first = &header->frames[frame_index];
            NUVEC position;
            NUVEC rotated;
            NUVEC corners[4];
            NUVEC *corner;
            i32 count;
            u32 colour;
            u32 index;
            DebrisVertex *vertex;
            position.x = particle->position.x + particle->momentum.x * age;
            position.y = (f32)(particle->position.y + particle->momentum.y * age + header->gravity * age * age * (f64)0.945f);
            position.z = particle->position.z + particle->momentum.z * age;
            rotated.x = position.x * matrix->m00 + position.y * matrix->m10 + position.z * matrix->m20;
            rotated.y = position.x * matrix->m01 + position.y * matrix->m11 + position.z * matrix->m21;
            rotated.z = position.x * matrix->m02 + position.y * matrix->m12 + position.z * matrix->m22;
            NuRndr_DebrisMtx.m30 = rotated.x + matrix->m30;
            NuRndr_DebrisMtx.m31 = rotated.y + matrix->m31;
            NuRndr_DebrisMtx.m32 = rotated.z + matrix->m32;
            if (particle_type == 6 || particle_type == 7) {
                NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
            }
            distance = NuRndr_DebrisPlane.y * NuRndr_DebrisMtx.m31 + NuRndr_DebrisPlane.x * NuRndr_DebrisMtx.m30 +
                       NuRndr_DebrisPlane.z * NuRndr_DebrisMtx.m32 + NuRndr_DebrisPlane.w;
            if (distance < near_clip) {
                continue;
            }
            if (NuDebrisCurrentVertexCount + emitted + 6 > NuDebrisMaxVertexCount) {
                VARIPTR *buffer;
                DebrisPacket *packet;
                NuDebrisCurrentPacket->vertex_count += (i32)emitted;
                NuDebrisFrameVertexCount += emitted;
                emitted = 0;
                if (FUN_006c4c80() == 0) {
                    return;
                }
                ((VARIPTR *)NuDisplayListStreamCursor)->addr = (((VARIPTR *)NuDisplayListStreamCursor)->addr + 15) & ~15;
                buffer = (VARIPTR *)NuDisplayListStreamCursor;
                packet = (DebrisPacket *)buffer->void_ptr;
                packet->material = NuDebrisCurrentPacket->material;
                packet->use_system_memory = (u8)NuDebrisUseSystemMemory;
                packet->buffer_index = NuDebrisCurrentBufferIndex;
                packet->first_vertex = (i32)NuDebrisCurrentVertexCount;
                packet->vertex_count = 0;
                buffer->addr += sizeof(*packet);
                NuDebrisCurrentPacket = packet;
                AddParticleGroupToDisplayList((PartPacket_s *)packet);
            }
            corners[0].x = first[1].position.x * fraction + first->position.x * (1.0f - fraction);
            corners[0].y = first[1].position.y * fraction + first->position.y * (1.0f - fraction);
            corners[0].z = first[1].position.z * fraction + first->position.z * (1.0f - fraction);
            corners[1].x = first[1].corner1.x * fraction + first->corner1.x * (1.0f - fraction);
            corners[1].y = first[1].corner1.y * fraction + first->corner1.y * (1.0f - fraction);
            corners[1].z = first[1].corner1.z * fraction + first->corner1.z * (1.0f - fraction);
            corners[2].x = first[1].corner2.x * fraction + first->corner2.x * (1.0f - fraction);
            corners[2].y = first[1].corner2.y * fraction + first->corner2.y * (1.0f - fraction);
            corners[2].z = first[1].corner2.z * fraction + first->corner2.z * (1.0f - fraction);
            corners[3].x = (corners[1].x - corners[2].x) + corners[0].x;
            corners[3].y = (corners[1].y - corners[2].y) + corners[0].y;
            corners[3].z = (corners[1].z - corners[2].z) + corners[0].z;
            corner = corners;
            for (count = 4; count != 0; --count) {
                NuVecMtxTransform(corner, corner, &NuRndr_DebrisMtx);
                ++corner;
            }
            colour = first->colour;
            index = NuDebrisCurrentVertexCount + emitted;
            NuDebrisVertexData[index].position = corners[0];
            NuDebrisVertexData[index].colour = colour;
            vertex = &NuDebrisVertexData[index];
            vertex->u = u0;
            vertex->v = v1;
            NuDebrisVertexData[index + 1].position = corners[2];
            NuDebrisVertexData[index + 1].colour = colour;
            vertex = &NuDebrisVertexData[index];
            vertex[1].u = u1;
            vertex[1].v = v1;
            NuDebrisVertexData[index + 2].position = corners[1];
            NuDebrisVertexData[index + 2].colour = colour;
            vertex = &NuDebrisVertexData[index];
            vertex[2].u = u1;
            vertex[2].v = v0;
            NuDebrisVertexData[index + 3].position = corners[0];
            NuDebrisVertexData[index + 3].colour = colour;
            vertex = &NuDebrisVertexData[index];
            vertex[3].u = u0;
            vertex[3].v = v1;
            NuDebrisVertexData[index + 4].position = corners[1];
            NuDebrisVertexData[index + 4].colour = colour;
            vertex = &NuDebrisVertexData[index];
            vertex[4].u = u1;
            vertex[4].v = v0;
            NuDebrisVertexData[index + 5].position = corners[3];
            NuDebrisVertexData[index + 5].colour = colour;
            vertex = &NuDebrisVertexData[index];
            vertex[5].u = u0;
            vertex[5].v = v0;
            emitted += 6;
        }
    }
    NuDebrisCurrentPacket->vertex_count += (i32)emitted;
    NuDebrisCurrentVertexCount += emitted;
    NuDebrisFrameVertexCount += emitted;
}

PairIterPostInc PairIterPostInc::PostInc(int) {
    PairIterPostInc tmp = *this;
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ++ptr;
    return tmp;
}

struct PairIterPostInc2 {
    struct View {
        char pad0[8];
        Pair8 *end;
    } *container;

    Pair8 *ptr;
    PairIterPostInc2 PostInc(int);
};

PairIterPostInc2 PairIterPostInc2::PostInc(int) {
    PairIterPostInc2 tmp = *this;
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ++ptr;
    return tmp;
}

struct Unk006d1ca0Iter {
    Unk006f69b0Cont *cont;
    char *ptr;
    Unk006d1ca0Iter(char *p, Unk006f69b0Cont *c);
};

Unk006d1ca0Iter::Unk006d1ca0Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
    if (c == 0 || c->lo > p || p > c->hi) {
        _invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
}

struct Unk006d1ce0Iter {
    Unk006f69b0Cont *cont;
    char *ptr;
    Unk006d1ce0Iter(char *p, Unk006f69b0Cont *c);
};

Unk006d1ce0Iter::Unk006d1ce0Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
    if (c == 0 || c->lo > p || p > c->hi) {
        _invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
}

struct Unk006d1d20Iter {
    Unk006f69b0Cont *cont;
    char *ptr;

    Unk006d1d20Iter &operator+=(int n) {
        if (cont == 0) {
            _invalid_parameter_noinfo();
        }
        char *p = ptr + n * 8;
        if (p > cont->hi || p < cont->lo) {
            _invalid_parameter_noinfo();
        }
        ptr += n * 8;
        return *this;
    }

    Unk006d1d20Iter operator+(int n) const;
};

struct Unk006d1d60Iter {
    Unk006f69b0Cont *cont;
    char *ptr;

    Unk006d1d60Iter &operator+=(int n) {
        if (cont == 0) {
            _invalid_parameter_noinfo();
        }
        char *p = ptr + n * 8;
        if (p > cont->hi || p < cont->lo) {
            _invalid_parameter_noinfo();
        }
        ptr += n * 8;
        return *this;
    }

    Unk006d1d60Iter operator+(int n) const;
};

Unk006d1d20Iter Unk006d1d20Iter::operator+(int n) const {
    Unk006d1d20Iter tmp = *this;
    return tmp += n;
}

Unk006d1d60Iter Unk006d1d60Iter::operator+(int n) const {
    Unk006d1d60Iter tmp = *this;
    return tmp += n;
}

Unk006ce8b0Item *FUN_006d1da0(i32 a, Unk006ce8b0Pool *pool) {
    return pool->Alloc();
}

POST_SHADER_PROGRAM *FUN_006d1db0(i32 a, POST_SHADER_PROGRAM_POOL *pool) {
    return pool->Allocate();
}

void FUN_006d1dc0(Pair8 *first, Pair8 *last, const Pair8 *value) {
    while (first != last) {
        *first = *value;
        ++first;
    }
}

struct Pair8B {
    u32 a;
    u32 b;
};

void FUN_006d1df0(Pair8B *first, Pair8B *last, const Pair8B *value) {
    while (first != last) {
        *first = *value;
        ++first;
    }
}

void FillPairs(u32 *dest, u32 count, u32 *src) {
    for (; count > 0; --count, dest += 2) {
        if (dest) {
            dest[0] = src[0];
            dest[1] = src[1];
        }
    }
}

void FillPairs2(u32 *dest, u32 count, u32 *src) {
    for (; count > 0; --count, dest += 2) {
        if (dest) {
            dest[0] = src[0];
            dest[1] = src[1];
        }
    }
}

i32 NuTexRegisterDimensions(nunativetex_s *tex);

struct Unk006d1f80Item {
    i32 f0;
    i32 f4;
    u32 f8[4];
    i32 f18;
    char pad1c[0x74 - 0x1c];
    i32 f74;
    i32 f78;
    i32 f7c;
    i32 f80;
    i32 f84;
    char pad88[0x90 - 0x88];
};

struct Unk006d1f80Src {
    i32 f0;
    u16 f4;
    u16 f6;
};

void Unk_006d1e80(void) {
}

struct Unk006d1e90Pair {
    u32 a;
    u32 b;
};

template Unk006d1e90Pair *stdext::_Unchecked_move_backward<Unk006d1e90Pair *, Unk006d1e90Pair *>(Unk006d1e90Pair *, Unk006d1e90Pair *,
                                                                                                 Unk006d1e90Pair *);

void Unk_006d1ed0(void) {
}

struct Unk006d1ee0Pair {
    u32 a;
    u32 b;
};

// The 6-argument view of CopyPairs/CopyPairs2 (defined above with the three
// they read), as the STL's _Uninit_move passes them.
struct Unk006d1f20Tag {
    char c;
};

// The empty iterator-category tag of the STL's _Ptr_cat: passed uninitialised.
struct Unk006fa5d0Cat {};

static inline Unk006fa5d0Cat Unk006d1f20PtrCat(u32 *const &) {
    Unk006fa5d0Cat cat;
    return cat;
}

u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *al, Unk006fa5d0Cat cat, Unk006d1f20Tag t);
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *al, Unk006fa5d0Cat cat, Unk006d1f20Tag t);

static inline u32 *Unk006d1f20UninitMove(u32 *first, u32 *last, u32 *dest, void *al, Unk006fa5d0Cat cat) {
    Unk006d1f20Tag t;
    t.c = 0;
    return CopyPairs(first, last, dest, al, cat, t);
}

template Unk006d1ee0Pair *stdext::_Unchecked_move_backward<Unk006d1ee0Pair *, Unk006d1ee0Pair *>(Unk006d1ee0Pair *, Unk006d1ee0Pair *,
                                                                                                 Unk006d1ee0Pair *);

u32 *FUN_006d1f20(u32 *first, u32 *last, u32 *dest, void *al) {
    return Unk006d1f20UninitMove(first, last, dest, al, Unk006d1f20PtrCat(last));
}

static inline u32 *Unk006d1f50UninitMove(u32 *first, u32 *last, u32 *dest, void *al, Unk006fa5d0Cat cat) {
    Unk006d1f20Tag t;
    t.c = 0;
    return CopyPairs2(first, last, dest, al, cat, t);
}

u32 *FUN_006d1f50(u32 *first, u32 *last, u32 *dest, void *al) {
    return Unk006d1f50UninitMove(first, last, dest, al, Unk006d1f20PtrCat(last));
}

i32 FUN_006d1f80(Unk006d1f80Src *src) {
    Unk006ce8b0Pool *pool = (Unk006ce8b0Pool *)g_Unk029de068;
    Unk006d1f80Item *item = (Unk006d1f80Item *)pool->Alloc();
    item->f80 = (i32)src;
    item->f84 = NuTexRegisterDimensions((nunativetex_s *)item);
    if (item->f84 == 0) {
        pool->Free((Unk006ce8b0Item *)item);
        return 0;
    }
    item->f0 = src->f4;
    item->f4 = src->f6;
    item->f18 = 1;
    memset(item->f8, 0, sizeof(item->f8));
    item->f74 = 0;
    item->f78 = 0;
    item->f7c = src->f0;
    return item->f84;
}

void FUN_006d7900(void *info, void *src, void *tex0, i32 nib, nushaderprogram_s *shaders, void *tex1);

// A helper of its own: in copy() the statics' atexit thunks would carry the
// name "NuPostFilter::copy(" and the match tool could not tell them apart.
static __forceinline void Unk6d2020Stretch(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3) {
    static PC_EFFECT_SURFACE s_src;
    static PC_EFFECT_SURFACE s_dst;
    ((NUATTACH_s *)&s_src)->Unk006bf0f0(a2, a3, 0);
    ((NUATTACH_s *)&s_dst)->Unk006bf0f0(a0, a1, 0);
    bool differs = s_dst.width != s_src.width || s_dst.height != s_src.height;
    PCDeviceStretchRect(s_src.surface, 0, s_dst.surface, 0, differs ? 2 : 0);
}

void NuPostFilter::copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3, nushaderprogram_s *a4, nueffecttex_s *a5) {
    if (a4 == g_unk029f3a88) {
        Unk6d2020Stretch(a0, a1, a2, a3);
    } else {
        FUN_006d7900(a0, (void *)a1, a2, a3, a4, a5);
    }
}

void Unk006d7af0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program);

// shader model 2 path

void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                           nushaderprogram_s *program) {
    if (PCDeviceHardwareVertexProcessingPC >= 2) {
        Unk006d7af0(src, src_level, dst, dst_level, a, b, c, scale, program);
    } else {
        blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
    }
}

struct Unklb1x_6f9_820Obj {
    char pad0[0x50];
    void **items; // 0x50
    i32 count;    // 0x54
};

void NuSpeedBlurFilter::render() {
    __declspec(align(16)) NUVEC4 scale;
    scale.x = 0.0f;
    scale.y = cam->scale * g_unk00973754;
    i32 mode = g_unk029ddd10;
    Unk6ca7b0Tex *src = (Unk6ca7b0Tex *)g_unk009cc3bc;
    __declspec(align(16)) NUVEC4 blur = computeBlurVec();
    ((CD3DCoreStretch2 *)&PCDeviceBackend)->FUN_00525400((GRAPHICS_RENDER_TEXTURE *)g_unk029ddcf8);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    if (mode == 3 && src) {
        FUN_006bdb60((void **)g_unk029f3a88);
        PCGraphicsBindStageTexture(0, (StageTexView *)src);
        ((CD3DCoreFilter *)&PCDeviceBackend)->FUN_005235f0();
    }
    FUN_006bdb60((void **)program);
    PCDeviceSetVertexShaderConstantsF(reg, &scale.x, 2);
    SetStageFilter6d04c0((StageTexView *)g_unk029ddcf8, 2, 2);
    SetStageAddress6d04c0((StageTexView *)g_unk029ddcf8, 3, 3);
    PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029ddcf8);
    if (PCDeviceHardwareVertexProcessingPC <= 1) {
        PCGraphicsBindStageTexture(1, (StageTexView *)g_unk029ddcf8);
        PCGraphicsBindStageTexture(2, (StageTexView *)g_unk029ddcf8);
        PCGraphicsBindStageTexture(3, (StageTexView *)g_unk029ddcf8);
    }
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    PCDeviceSetRenderState(0xab, 1);
    FUN_006cb410(mode);
    ((CD3DCoreFilter *)&PCDeviceBackend)->DrawGrid();
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
}

struct CD3DCoreStretch2B {
    void FUN_00525400(void *texture);
    void FUN_00525220();
};

void NuProcessColourFilter::render() {
    i32 mode = g_unk029ddd10;
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006bdb60((void **)program);
    PCDeviceSetPixelShaderConstantsF(reg, data, 1);
    PCDeviceSetPixelShaderConstantsF(reg + 1, data + 4, 1);
    ((CD3DCoreStretch2B *)&PCDeviceBackend)->FUN_00525400((Unk006cb4b0Tex *)g_unk029ddcfc);
    SetStageFilter6d04c0((StageTexView *)g_unk029ddcfc, 1, 1);
    SetStageAddress6d04c0((StageTexView *)g_unk029ddcfc, 3, 3);
    PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029ddcfc);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x13, 2);
    PCDeviceSetRenderState(0x14, 1);
    PCDeviceSetRenderState(0xab, 1);
    FUN_006cb410(mode);
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_005235f0();
    PCDeviceSetTexture(0, 0);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
}

struct Unk6f9030List;

struct Unk6f9030Obj {
    Unk6f9030List *list; // 0x00
    i32 instance_count;  // 0x04
    u8 pad8[0x18 - 0x8];
    void *instance_buffer; // 0x18
    void *vertex_buffer;   // 0x1c
    void *index_buffer;    // 0x20
};

struct Unk6f9030Entry {
    u8 pad0[0x14 - 0x0];
    u8 translucent; // 0x14
    u8 pad15[0x18 - 0x15];
    i32 segments; // 0x18
    f32 f1c;      // 0x1c
    f32 f20;      // 0x20
    f32 f24;      // 0x24
    f32 f28;      // 0x28
    f32 f2c;      // 0x2c
    f32 f30;      // 0x30
    f32 f34;      // 0x34
    f32 f38;      // 0x38
    NUVEC v3c;    // 0x3c
    NUVEC v48;    // 0x48
    NUVEC v54;    // 0x54
    NUVEC v60;    // 0x60
    NUVEC v6c;    // 0x6c
};

struct Unk6f9030List {
    i32 pad0;                // 0x00
    i32 count;               // 0x04
    i32 pad8;                // 0x08
    Unk6f9030Entry *entries; // 0x0c
};

i32 NuInstSurfGeom_GetUnk009a2464(void);
extern f32 g_unk029ddca8;
extern f32 g_unk029ddcac;
void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c);
extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting);
struct Unklb1x006f4a50Tex;

struct Unklb1x006f4a50Tex {
    u8 pad0[0x4 - 0x0];
    u16 width;  // 0x04
    u16 height; // 0x06
    u8 pad8[0x14 - 0x8];
    i32 kind; // 0x14
    u8 pad18[0x30 - 0x18];
    i32 f30; // 0x30
};

void NuMovieGrabClear(u32 flags, u32 color, f32 z);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006d08f0(Unk6f9030Obj *obj) {
    i32 instances = obj->instance_count;
    i32 layer = 0;
    i32 max_layers = 50;
    if (obj->vertex_buffer == 0 || obj->instance_buffer == 0 || obj->list == 0) {
        return;
    }
    Unk6f9030Entry *e = &obj->list->entries[obj->list->count - 1];
    Unk6f9030Peel *peel;
    if (e->translucent > 0) {
        peel = &g_unk00972e04;
    } else {
        peel = &g_unk00972dec;
    }
    // As in lb1: the zeros are dead, but naming the colours and the step this early
    // decides the order in which the peel loop reloads its floats.
    NUVEC v0 = {0.0f, 0.0f, 0.0f};
    NUVEC v1 = {0.0f, 0.0f, 0.0f};
    NUVEC v2 = {0.0f, 0.0f, 0.0f};
    NUVEC v3 = {0.0f, 0.0f, 0.0f};
    NUVEC v4 = {0.0f, 0.0f, 0.0f};
    f32 ratio;
    f32 end;
    f32 depth;
    f32 step = 0.0f;
    bool layered;
    if (!NuInstSurfGeom_GetUnk009a2464()) {
        layered = false;
        ratio = 10.0f;
        end = 100.0f;
        depth = 0.0f;
        step = 100.0f;
    } else {
        ratio = peel->ratio;
        max_layers = peel->max_layers;
        layered = true;
        end = peel->end;
        depth = 0.0f;
        step = peel->step;
    }
    i32 segments = e->segments;
    bool translucent = e->translucent > 0;
    f32 c[4];
    c[0] = (f32)segments;
    c[1] = translucent ? 1.0f : 0.0f;
    c[2] = e->f20;
    c[3] = e->f24;
    PCDeviceSetVertexShaderConstantsF(0xc8, c, 1);
    c[0] = e->f28;
    c[1] = 0.0f;
    c[2] = 0.0f;
    c[3] = 0.0f;
    PCDeviceSetVertexShaderConstantsF(0xc9, c, 1);
    v0 = e->v3c;
    v1 = e->v48;
    v2 = e->v54;
    v3 = e->v60;
    v4 = e->v6c;
    c[0] = v0.x;
    c[1] = v0.y;
    c[2] = v0.z;
    c[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0xca, c, 1);
    c[0] = v1.x;
    c[1] = v1.y;
    c[2] = v1.z;
    c[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0xcb, c, 1);
    c[0] = v2.x;
    c[1] = v2.y;
    c[2] = v2.z;
    c[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0xcc, c, 1);
    c[0] = v3.x;
    c[1] = v3.y;
    c[2] = v3.z;
    c[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0xcd, c, 1);
    c[0] = v4.x;
    c[1] = v4.y;
    c[2] = v4.z;
    c[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0xce, c, 1);
    c[0] = e->f1c;
    if (translucent) {
        c[1] = 100000.0f;
        c[2] = 0.0f;
        c[3] = 0.0f;
    } else {
        c[1] = e->f2c;
        c[2] = e->f30;
        c[3] = e->f34;
    }
    PCDeviceSetPixelShaderConstantsF(0xd3, c, 1);
    c[0] = e->f38;
    c[1] = g_unk029ddca8;
    c[2] = g_unk029ddcac;
    c[3] = *(f32 *)&g_unk00972d98;
    PCDeviceSetPixelShaderConstantsF(0xd4, c, 1);
    c[0] = translucent ? 1.0f : 0.0f;
    c[1] = c[2] = c[3] = 0.0f;
    PCDeviceSetVertexShaderConstantsF(0xdb, c, 1);
    c[0] = -10000.0f;
    c[1] = 10000.0f;
    c[2] = 1000000.0f;
    c[3] = 1000000.0f;
    PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
    NUMTX m;
    NuMtxTranspose((numtx_s *)&m, (numtx_s *)&PcGeometryViewMatrix);
    PCDeviceSetPixelShaderConstantsF(0xd6, (f32 *)&m, 4);
    NuRndrGetFogParams(&c[0], &c[1], &c[2]);
    PCDeviceSetPixelShaderConstantsF(0xda, c, 1);
    PCDeviceSetStreamSource(0, obj->vertex_buffer, 0, 0x10);
    PCDeviceSetStreamSourceFreq(0, instances | 0x40000000);
    PCDeviceSetStreamSource(1, obj->instance_buffer, 0, 0x50);
    PCDeviceSetStreamSourceFreq(1, 0x80000001);
    PCDeviceSetIndices(obj->index_buffer);
    i32 vertices = segments * 2 + 2;
    i32 primitives = vertices - 2;
    if (layered) {
        if (translucent) {
            PCDeviceSetPixelShader(g_unk029f25b0);
        } else {
            PCDeviceSetPixelShader(g_unk029f25ac);
        }
        i32 mode = g_unk029ddd10;
        FUN_006cb4b0((Unk6cb4b0Tex *)g_nuInstSurfGeomUnk029f25b8, (Unk6cb4b0Tex *)g_nuInstSurfGeomUnk029f25bc, 0);
        u32 flags = 0;
        if (g_unk029ddd10 != 4 || g_unk_029ddd14 != 0) {
            flags = 1;
        }
        if (g_unk029ddd10 != 4 || g_unk029ddd18 != 0) {
            flags |= 6;
        }
        PCDeviceClear(0, 0, flags, 0, 1.0f, 0);
        SetDepthMode(0);
        PCDeviceSetRenderState(0x1b, 0);
        PCDeviceSetRenderState(0xce, 0);
        PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
        PCDeviceSetRenderState(0x1b, 1);
        PCDeviceSetRenderState(0xab, 1);
        PCDeviceSetRenderState(0x13, 5);
        PCDeviceSetRenderState(0x14, 6);
        PCDeviceSetRenderState(0xce, 1);
        PCDeviceSetRenderState(0xd1, 1);
        PCDeviceSetRenderState(0xcf, 2);
        PCDeviceSetRenderState(0xd0, 6);
        FUN_006cb410(mode);
        PCGraphicsBindStageTexture(5, (StageTexView *)g_nuInstSurfGeomUnk029f25b8);
        if (translucent) {
            PCDeviceSetPixelShader(g_unk029f25a8);
        } else {
            PCDeviceSetPixelShader(g_unk029f25a4);
        }
        SetDepthMode(1);
        while (depth < end && layer < max_layers) {
            layer++;
            depth += step;
            step *= ratio;
        }
        while (layer > 0) {
            step /= ratio;
            layer--;
            depth -= step;
            if (peel->only_layer < 0 || peel->only_layer == layer) {
                f32 inner = step / ratio;
                c[0] = depth - inner;
                c[1] = depth + step;
                c[2] = 1.0f / (inner * 0.5);
                c[3] = 1.0f / (step * 0.5);
                if (layer == 0 && translucent) {
                    c[0] = -1.0f;
                    c[1] = 0.01f;
                    c[2] = 1000000.0f;
                    c[3] = 1000000.0f;
                }
                PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
                PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
            }
        }
    } else {
        if (translucent) {
            PCDeviceSetPixelShader(g_unk029f25a8);
        } else {
            PCDeviceSetPixelShader(g_unk029f25a4);
        }
        c[0] = -10000000.0f;
        c[1] = 10000000.0f;
        c[2] = 1000000.0f;
        c[3] = 1000000.0f;
        PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
        PCGraphicsBindStageTexture(5, (StageTexView *)g_nuInstSurfGeomUnk029f25b8);
        if (translucent) {
            SetDepthMode(1);
        } else {
            SetDepthMode(0);
        }
        PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
    }
    PCDeviceSetStreamSource(0, 0, 0, 0);
    PCDeviceSetStreamSourceFreq(0, 1);
    PCDeviceSetStreamSourceFreq(1, 1);
}

void NuMainFilter::render() {
    if (g_unk00920825) {
        NuMainFilterGen::render();
    } else if (bloom_enabled) {
        RenderBloom();
    }
}

extern nushaderprogram_s *g_unk029f3aa4; // blur program

void NuDeferredFilter::template_blurLuminanceMap() {
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    NuPostFilter::blur7x7(tex14, 0, tex18, 0, 1, program, true, 1.0f, g_unk029f3aa4);
}

struct Unk7150Ctl;
void FUN_006de920(Unk7150Ctl *ctl, i32 level);

// One queued screen of the frame.
struct Unk737d70Scene { // size 0x240
    i32 bucket;         // 0x00
    i32 clear_depth;    // 0x04
    u32 clear_flags;    // 0x08
    u8 colour[4];       // 0x0c
    f32 depth;          // 0x10
    char pad14[0x3c - 0x14];
    i32 filter3c[5];                    // 0x3c
    Unk7150Ctl **items;                 // 0x50
    i32 count;                          // 0x54
    i32 filter58[(0xac - 0x58) / 4];    // 0x58
    i32 filterac[(0x178 - 0xac) / 4];   // 0xac
    i32 filter178;                      // 0x178
    i32 filter17c;                      // 0x17c
    f32 filter180;                      // 0x180
    f32 filter184;                      // 0x184
    i32 filter188;                      // 0x188
    i32 filter18c[(0x218 - 0x18c) / 4]; // 0x18c
    i32 filter218[8];                   // 0x218
    i32 filter238;                      // 0x238
    i32 texture;                        // 0x23c
};

extern i32 g_unk009207dc;
extern i32 g_unk029dde70;
extern i32 g_unk029f3ab0;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
static void FUN_006d1160(Unk737d70Scene *obj, char skip_post) {
    f32 v = g_unk009737c4;
    i32 mode = g_unk00920814;
    if (mode == 2) {
        return;
    }
    if (obj->count == 0) {
        if (NuFabs(v - 1.0) < 0.001f) {
            return;
        }
    }
    if (mode == 1 && obj->count > 0) {
        if (g_unk009207dc) {
            ((CD3DCoreStretch2 *)&PCDeviceBackend)->FUN_00525400((GRAPHICS_RENDER_TEXTURE *)g_unk029ddcfc);
        }
        FUN_006cb410(3);
        u32 b = (u32)(v * 255.0 * 0.5);
        u32 color = (((b | 0xffffff00) << 8 | (b & 0xff)) << 8) | (b & 0xff);
        FUN_006c0d10(0x900, color, 0.0f);
    } else {
        FUN_006c0d10(0x800, 0, 0.0f);
    }
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 1, 0);
    for (i32 i = 0; i < obj->count; i++) {
        FUN_006de920(obj->items[i], i);
    }
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
    if (g_unk00920814 == 1 && obj->count > 0) {
        FUN_006bc280(0);
        FUN_006bc380(0);
        ((CD3DCoreStretch *)&PCDeviceBackend)->FUN_005254e0((GRAPHICS_RENDER_TEXTURE *)g_unk029ddcf8);
        if (*(char *)&g_unk00973758) {
            NuPostFilter::blurSM1(g_unk029ddcf8, 0, g_unk029ddcf8, 0, 5, 1, false, 1.0f, NuPostFilter::blurSM1Program);
        }
        FUN_006bc280(0);
        FUN_006bc380(0);
        if (!skip_post && !g_unk009207dc) {
            FUN_006cb410(1);
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0x13, 9);
            PCDeviceSetRenderState(0x14, 3);
            PCDeviceSetRenderState(0xab, 1);
            FUN_006bdb60((void **)g_unk029f3a88);
            PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029ddcf8);
            ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 1, 0);
            ((CD3DCoreB *)&PCDeviceBackend)->FUN_005235f0();
        } else {
            FUN_006cb410(3);
            PCDeviceSetRenderState(0x1b, 0);
            FUN_006bdb60((void **)g_unk029dde70);
            if (g_unk009207dc) {
                PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029ddcfc);
            } else {
                PCGraphicsBindStageTexture(0, (StageTexView *)g_unk009cc3bc);
            }
            PCGraphicsBindStageTexture(1, (StageTexView *)g_unk029ddcf8);
            ((CD3DCoreB *)&PCDeviceBackend)->FUN_005235f0();
        }
    } else {
        if (NuFabs(v - 1.0) >= 0.001f) {
            FUN_006bc280(0);
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(0x7, 0);
            PCDeviceSetRenderState(0x38, 3);
            PCDeviceSetRenderState(0x36, 1);
            PCDeviceSetRenderState(0x37, 2);
            PCDeviceSetRenderState(0x35, 2);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0xff);
            PCDeviceSetRenderState(0x3b, 0xff);
            PCDeviceSetRenderState(0x16, 1);
            PCDeviceSetRenderState(0xce, 0);
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0x13, 9);
            PCDeviceSetRenderState(0x14, 3);
            PCDeviceSetRenderState(0xab, 1);
            f32 half = v * 0.5;
            f32 c[4];
            c[0] = half;
            c[1] = half;
            c[2] = half;
            c[3] = 1.0f;
            FUN_006bdb60((void **)g_unk029f3ab0);
            PCDeviceSetPixelShaderConstantsF(0, c, 1);
            ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 1, 0);
            ((CD3DCoreB *)&PCDeviceBackend)->FUN_005235f0();
        }
    }
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        PcUpdateGeometryCameraOrigin(&PcGeometryViewMatrix, &PcGeometryProjectionMatrix);
    }
}

struct Blk28;
struct FilterParamsSrc;
struct Unk006fe5bloom;
struct Unk6d6ed0Params;
struct tagRECT;
struct HWND__;
struct _RGNDATA;

struct CD3DCorePresent {
    void FUN_00526200(const tagRECT *a, const tagRECT *b, HWND__ *window, const _RGNDATA *region);
};

i32 NuPostEffectIsInitialised(u32 mask);
void NuPostEffectReset(void);
void NuPostFiltersResetAll(void);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 name);
void NuTimeBarSlotReset(i32 bar, i32 slot);
void Unk_006f8100(void);
void Unk_006f8110(void);
extern "C" void PCDeviceResetSamplerDefaults(void);
extern "C" void PCDeviceBeginScene(void);
void FUN_006d6a40(i32 mask);
void Unk_006d6d40(Blk28 *src);
void FilterParamsSet(FilterParamsSrc *src);
void FUN_006d6d80(Unk006fe5bloom *src);
void FUN_006d6e50(i32 a, f32 b, f32 c, i32 d);
void Unk_006d6eb0(i32 src);
void FUN_006d6ed0(Unk6d6ed0Params *src);
void FUN_006d7010(i32 last);
void FUN_0066a350(i32 reg, i32 first, i32 count, i32 values);
void DrawBucketFlush_00708f20(i32 bucket, u8 pass);
bool IsUnk6f80e0Positive(i32 bucket);
void FUN_00528400(void);
void Unk_00518fe0(void);

extern f32 g_unk00ae05d8;
extern f32 g_unk029df4f0[4];
extern void (*g_unk029dddf4)(void);
extern i32 g_unk029f3be0;
extern i32 g_unk029f3bdc;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
i32 NuRndrSwapScreen(i32 mode) {
    i32 first = -1;
    i32 last = -1;
    i32 last3c = -1;
    bool capture = NuPostEffectIsInitialised(0x100) && g_PCSettings.edge_aaenabled && g_PCSettings.f471;
    f32 time = g_unk00ae05d8;
    g_unk029df4f0[0] += time;
    rndr_blend_shape_deformer_wt_cnt = 0xef00;
    g_dwa_count = 0x800;
    Unk_006c4650();
    FUN_00709d80();
    NuRndrSwapStreamBuffers();
    NuTimeBarSlotEnd(-1, 0);
    Unk_006f8100();
    NuTimeBarSlotBegin(-1, 4, (i32) "CPU_QUEUE_DRAW");
    NuPostEffectReset();

    i32 i;
    for (i = 0; i < g_unk029e0a68; i++) {
        Unk737d70Scene *s = (Unk737d70Scene *)g_unk029e4e98 + i;
        if (!(NuPostEffectIsInitialised(4) && g_PCSettings.bloom_enabled && g_PCSettings.f452)) {
            s->filter58[0] = 0;
        }
        if (!(NuPostEffectIsInitialised(8) && g_PCSettings.dof_enabled && g_PCSettings.f455)) {
            s->filterac[0] = 0;
        }
        if (!(NuPostEffectIsInitialised(0x20) && (g_PCSettings.shadows_enabled || g_PCSettings.desired_dynamic_light_quality == 2))) {
            s->filter3c[0] = 0;
        }
        if (!(NuPostEffectIsInitialised(0x80) && g_PCSettings.speed_blur_enabled && g_PCSettings.f46d)) {
            s->filter18c[0] = 0;
        }
        if (!(NuPostEffectIsInitialised(0x200) && g_PCSettings.process_colour_enabled && g_PCSettings.f46f)) {
            s->filter238 = 0;
        }
        if (!(NuPostEffectIsInitialised(0x40) && g_PCSettings.f473)) {
            s->filter178 = 0;
        }
        if (s->filter58[0] || s->filterac[0] || s->filter3c[0] || s->filter18c[0] || s->filter238 || s->filter178) {
            if (first == -1) {
                first = i;
            }
            last = i;
        }
        if (s->filter3c[0]) {
            last3c = i;
        }
    }
    if ((capture || g_unk029ddd02) && last == -1) {
        last = 0;
    }

    NudxFw_D3DBeginCriticalSection();
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(1, 0);
    PCDeviceSetTexture(2, 0);
    PCDeviceSetTexture(3, 0);
    PCDeviceSetStreamSource(0, 0, 0, 0);
    PCDeviceSetStreamSource(1, 0, 0, 0);
    PCDeviceSetStreamSource(2, 0, 0, 0);
    PCDeviceSetStreamSource(3, 0, 0, 0);
    NuShaderManagerBindShader((ShaderPair *)NULL);
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
    Unk_ResetRndrState();
    if (g_unk029d2118) {
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnlockVertexBuffer((Unk_VtObj *)g_unk029d2144);
        NudxFw_D3DEndCriticalSection();
        g_unk029d2118 = 0;
    }
    i32 n = nuspecial_vertex_noffsets;
    if (n > 0) {
        if (n >= 8) {
            n = 8;
        }
        FUN_0066a350(0x4e, 0, n, nuspecial_vertex_offsets);
    }
    NuShaderManagerSetfv(0x3f, g_unk029df4f0);
    PCDeviceResetSamplerDefaults();
    PCDeviceBeginScene();

    for (i = 0; i < g_unk029e0a68; i++) {
        Unk737d70Scene *s = (Unk737d70Scene *)g_unk029e4e98 + i;
        i32 done = 0;
        if (s->filter3c[0]) {
            FUN_006d6a40(0x20);
            Unk_006d6d40((Blk28 *)s->filter3c);
            s->filter3c[0] = 0;
            done = 1;
        }
        if (s->filterac[0]) {
            FUN_006d6a40(8);
            FilterParamsSet((FilterParamsSrc *)s->filterac);
            s->filterac[0] = 0;
            done = 1;
        }
        if (s->filter58[0]) {
            FUN_006d6a40(4);
            FUN_006d6d80((Unk006fe5bloom *)s->filter58);
            s->filter58[0] = 0;
            done = 1;
        }
        if (s->filter178) {
            FUN_006d6a40(0x40);
            FUN_006d6e50(s->filter17c, s->filter184, s->filter180, s->filter188);
            done = 1;
        }
        if (s->filter18c[0]) {
            FUN_006d6a40(0x80);
            Unk_006d6eb0((i32)s->filter18c);
            done = 1;
        }
        if (s->filter238) {
            FUN_006d6a40(0x200);
            FUN_006d6ed0((Unk6d6ed0Params *)s->filter218);
            done = 1;
        }
        if (capture && i == last) {
            FUN_006d6a40(0x100);
            done = 1;
        }
        if (last != -1 && i == 0) {
            FUN_006cb410(1);
        } else if (last != -1 && i <= last) {
            FUN_006cb410(2);
        } else {
            FUN_006cb410(3);
        }

        i32 height;
        i32 width;
        Unk_006c0e40(&width, &height);
        f32 v[4];
        f32 w = (f32)(u32)width;
        v[0] = w;
        f32 h = (f32)(u32)height;
        v[1] = h;
        v[2] = 1.0f / w;
        v[3] = 1.0f / h;
        NuShaderManagerSetfv(0x3e, v);

        u32 clear = s->clear_flags;
        if (clear) {
            u32 flags = 0;
            if (clear & 0x100) {
                flags = 1;
            }
            if (clear & 0x200) {
                flags |= 6;
            }
            if (g_unk029ddd10 == 1) {
                u32 colour = (((((s->colour[3] << 8) + s->colour[0]) << 8) + s->colour[1]) << 8) + s->colour[2];
                if (!g_PCSettings.use_hires) {
                    colour = (colour & 0xffffff) | 0x7f000000;
                }
                ((CD3DCore *)&PCDeviceBackend)->FUN_00526010(colour);
            } else {
                PCDeviceClear(0, 0, flags, (((((s->colour[3] << 8) + s->colour[0]) << 8) + s->colour[1]) << 8) + s->colour[2], s->depth,
                              0x60);
            }
        }
        if (s->bucket != -1) {
            DrawBucketFlush_00708f20(s->bucket, 0);
            if (g_unk029ddd10 == 1 && g_PCSettings.use_hires && (last3c != -1 || (g_PCSettings.bloom_enabled && g_PCSettings.f452))) {
                FUN_006cbfb0();
            }
        }
        if (g_PCSettings.f464 < 2 && i == 0) {
            FUN_006d1160(s, last == 0 && done == 0);
        }
        if (s->clear_depth) {
            FUN_006c0d10(0x800, 0, 0.0f);
            FUN_006c1270();
            s->clear_depth = 0;
        }
        if (done) {
            NuShaderManagerBindShader((ShaderPair *)NULL);
            FUN_006d7010(i == last);
            NuShaderManagerBindShader((ShaderPair *)NULL);
            PCDeviceResetSamplerDefaults();
        }
        if (s->bucket != -1 && IsUnk6f80e0Positive(s->bucket)) {
            DrawBucketFlush_00708f20(s->bucket, 1);
        }
        if (s->texture) {
            void *target = FUN_006ca390(s->texture);
            if (target) {
                FUN_006c0da0((Unk006c0df0Obj *)target);
            }
        }
    }
    g_unk029e0a68 = 0;
    NuPostFiltersResetAll();

    if (g_unk029dddf4) {
        g_unk029dddf4();
    }
    FUN_00528400();
    ((CD3DCorePresent *)&PCDeviceBackend)->FUN_00526200(0, 0, 0, 0);
    NudxFw_D3DEndCriticalSection();
    Unk_00518fe0();
    NuTimeBarSlotEnd(-1, 4);
    Unk_006f8110();
    FUN_006f9020();
    NuDisplayListStreamCursor = (DLVertexGroupCursor *)g_unk00b05f3c;
    g_unk029f2300 = g_unk029ddbe0;
    if (!g_unk029f3be0) {
        g_unk029f3bdc++;
    }
    NuTimeBarSlotReset(-1, 0);
    NuTimeBarSlotBegin(-1, 0, (i32) "CPU");
    return 1;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
    if (callback != NULL) {
        callback();
    }
    return NuRndrSwapScreen(mode);
}
