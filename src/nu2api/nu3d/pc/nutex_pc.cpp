// nu2api/nu3d/pc/nutex_pc.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nustub.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/numath/nuvec4_state.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <d3d9.h>
#include <stdio.h>
#include <string.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp"

// FUNCTION: LEGOINDY 0x006bad90
static void NuMtxCopyInline(f32 *dst, f32 *src);

// FUNCTION: LEGOINDY 0x006bac00
static f32 NuSinApprox(i32 angle);

extern "C" void NudxFw_D3DBeginCriticalSection();

extern "C" void NudxFw_D3DEndCriticalSection();

extern "C" void d3dxCreateTextureFromFileInMemory(int a, int b, IDirect3DTexture9 **out);

extern "C" void D3DUnk00529580(IDirect3DTexture9 **tex);

extern "C" void D3DUnk005291c0(D3DVIEWPORT9 *vp);

extern "C" void D3DUnk00529110(void *p);

extern "C" void D3DUnk00528ca0(void *p);

extern "C" void NuUnk00673f30(float f);

struct NuTex {
    int width;
    int height;
    unsigned char pad[0x74 - 8];
    int unk74;
    int unk78;
    IDirect3DTexture9 *d3dtex;
};

// GLOBAL: LEGOINDY 0x029ddcb0
int g_nutex_029ddcb0;
// GLOBAL: LEGOINDY 0x029ddcb8
int g_nutex_029ddcb8;
// GLOBAL: LEGOINDY 0x029ddcc4
IUnknown *g_nutex_029ddcc4;
// GLOBAL: LEGOINDY 0x029ddcc8
void *g_nutex_029ddcc8;
// GLOBAL: LEGOINDY 0x029ddccc
void *g_nutex_029ddccc;
// GLOBAL: LEGOINDY 0x00b0b9d4
D3DVIEWPORT9 g_nutex_viewport;

// NuPostFilterGen's inline members (saga NuPostFilterGen.h), emitted in this
// TU in class order.
struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(int width, int height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    int program;  // 0x08
};

#include "lb1/nu2api/numath/numtx_api.h"

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bae00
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
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bae00(NUMTX *out, NUMTX *matrix) {
    PCSpecialTransposeMatrix(out, matrix);
}

// GLOBAL: LEGOINDY 0x009cc418
extern i32 g_unk009cc418;

// FUNCTION: LEGOINDY 0x006bae90
static void FUN_006bae90(NUVEC *out, const NUVEC *in, const NUMTX *matrix) {
    f32 x = in->x * matrix->m00 + in->y * matrix->m10 + in->z * matrix->m20;
    f32 y = in->x * matrix->m01 + in->y * matrix->m11 + in->z * matrix->m21;
    f32 z = in->x * matrix->m02 + in->y * matrix->m12 + in->z * matrix->m22;
    out->z = z;
    out->x = x;
    out->y = y;
}

// Keeps FUN_006bae90 alive and static until its callers are in this file.
// Not paired with a LIJ1 address: the functions here need it.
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
// FUNCTION: LEGOINDY 0x006baef0
PC_GEOMETRY_BASIS_VECTOR::PC_GEOMETRY_BASIS_VECTOR(const NUVEC4_6baef0 &vector) {
    fun_005f74c0(*this, vector.x, vector.y, vector.z, vector.w);
}

// FUNCTION: LEGOINDY 0x006baf30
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

extern struct Unk029dde20 **g_unk029dde20;

struct PrimVertex_6bafb0 {
    u8 pad00[0x10];
    f32 u; // 0x10
    f32 v; // 0x14
};

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bafb0
void NuPrimSetVertexUV(f32 u, f32 v) {
    PrimVertex_6bafb0 *vertex = *(PrimVertex_6bafb0 **)g_unk029dde20;
    vertex->u = u;
    vertex->v = v;
}

// FUNCTION: LEGOINDY 0x006baff0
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

// FUNCTION: LEGOINDY 0x006bb000
i32 PC_DEVICE_BACKEND::GetMultisampleQuality() {
    return multisample_quality[multisample_index];
}

struct Unk_006bb010_s {
    u8 unk_00[0x6ec];
    i32 value[1]; // 0x6ec
    i32 Get(u16 index);
};

// FUNCTION: LEGOINDY 0x006bb010
i32 Unk_006bb010_s::Get(u16 index) {
    return value[index];
}

struct Unk_006bb020_s {
    u8 unk_00[0x728];
    i32 value; // 0x728
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006bb020
i32 Unk_006bb020_s::Get() {
    return value;
}

struct Unk_006bb030_s {
    u8 unk_00[0x4c];
    u32 flags; // 0x4c
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006bb030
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

// FUNCTION: LEGOINDY 0x006bb050
i32 Unk_006bb050_s::Get() {
    return value;
}

struct Unk_006bb060_s {
    u8 unk_00[0x748];
    i32 value; // 0x748
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006bb060
i32 Unk_006bb060_s::Get() {
    return value;
}

struct Unk_006bb070_s {
    u8 unk_00[0x74c];
    i32 value; // 0x74c
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006bb070
i32 Unk_006bb070_s::Get() {
    return value;
}

struct Unk_006bb080_s {
    u8 unk_00[0x750];
    u8 value; // 0x750
    u8 Get();
};

// FUNCTION: LEGOINDY 0x006bb080
u8 Unk_006bb080_s::Get() {
    return value;
}

struct Unk_006bb090_s {
    u8 unk_00[0x751];
    u8 value; // 0x751
    u8 Get();
};

// FUNCTION: LEGOINDY 0x006bb090
u8 Unk_006bb090_s::Get() {
    return value;
}

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl);

// FUNCTION: LEGOINDY 0x006bb0a0
void PC_DEVICE_BACKEND::Unk_006bb0a0() {
    PCDeviceSetVertexDeclaration(decl);
}

struct Unk_006bb0b0_s {
    char *name;
    i32 value;
};

// GLOBAL: LEGOINDY 0x012449d0
extern char g_unk012449d0[];

// FUNCTION: LEGOINDY 0x006bb0b0
static __declspec(noinline) void FUN_006bb0b0(Unk_006bb0b0_s *tuple) {
    tuple->value = 0;
    tuple->name = g_unk012449d0;
}

// Keeps FUN_006bb0b0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bb0b0(Unk_006bb0b0_s *tuple) {
    FUN_006bb0b0(tuple);
}

struct Unk_006bb0c0_s {
    i32 a;
    i32 b;
};

// FUNCTION: LEGOINDY 0x006bb0c0
static __declspec(noinline) i32 Unk_006bb0c0(Unk_006bb0c0_s *lhs, Unk_006bb0c0_s *rhs) {
    if (lhs->a == rhs->a && lhs->b == rhs->b) {
        return 1;
    }
    return 0;
}

// Keeps Unk_006bb0c0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_006bb0c0(Unk_006bb0c0_s *lhs, Unk_006bb0c0_s *rhs) {
    return Unk_006bb0c0(lhs, rhs);
}

// FUNCTION: LEGOINDY 0x006bb0e0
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

// FUNCTION: LEGOINDY 0x006bb120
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

// FUNCTION: LEGOINDY 0x006bb160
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

// FUNCTION: LEGOINDY 0x006bb1e0
static __declspec(noinline) i32 Unk_006bb1e0(i32 format) {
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
            return 0;
    }
}

// Keeps Unk_006bb1e0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_006bb1e0(i32 format) {
    return Unk_006bb1e0(format);
}

// FUNCTION: LEGOINDY 0x006bb220
static u32 PCGraphicsUsageToD3d(i32 format, i32 usage) {
    u32 d3d_usage = 0;
    if (usage == 1) {
        d3d_usage = format == 4 || format == 5 || format == 6 || format == 7 || format == 13 || format == 15 ? 2 : 1;
    }
    return d3d_usage;
}

// FUNCTION: LEGOINDY 0x006bb260
NuPostFilterGen::~NuPostFilterGen() {
}

// FUNCTION: LEGOINDY 0x006bb270
void NuPostFilterGen::initTextureResources(int width, int height) {
}

// FUNCTION: LEGOINDY 0x006bb280
void NuPostFilterGen::destroyTextureResources() {
}

// FUNCTION: LEGOINDY 0x006bb290
void NuPostFilterGen::render() {
}

// SYNTHETIC: LEGOINDY 0x006bb2a0 NuPostFilterGen::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x006bb2c0
void NuPostFilterGen::reset() {
    enabled = false;
}

// FUNCTION: LEGOINDY 0x006bb2d0
void NuPostFilterGen::resetAll() {
}

// FUNCTION: LEGOINDY 0x006bb2e0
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

// GLOBAL: LEGOINDY 0x029ddd10
extern i32 g_unk029ddd10;

// FUNCTION: LEGOINDY 0x006bb2f0
i32 Unk_006bb2f0(void) {
    return g_unk029ddd10;
}

// GLOBAL: LEGOINDY 0x009cc3bc
extern i32 g_unk009cc3bc;

// FUNCTION: LEGOINDY 0x006bb300
i32 Unk_006bb300(void) {
    return g_unk009cc3bc;
}

// GLOBAL: LEGOINDY 0x009cc3c0
extern i32 g_unk009cc3c0;

// FUNCTION: LEGOINDY 0x006bb310
i32 Unk_006bb310(void) {
    return g_unk009cc3c0;
}

// GLOBAL: LEGOINDY 0x009cc3c4
extern i32 g_unk009cc3c4;

// FUNCTION: LEGOINDY 0x006bb320
i32 Unk_006bb320(void) {
    return g_unk009cc3c4;
}
struct UnkRenderTexFilter;
struct Unk6ca7b0Tex;
// GLOBAL: LEGOINDY 0x009cc3c8
extern UnkRenderTexFilter *g_unk009cc3c8;
// GLOBAL: LEGOINDY 0x009cc3f8
extern Unk6ca7b0Tex *g_unk009cc3f8;

// FUNCTION: LEGOINDY 0x006bb330
void *Unk_006bb330(void) {
    if (g_unk009cc3f8) {
        return g_unk009cc3f8;
    }
    return g_unk009cc3c8;
}

// FUNCTION: LEGOINDY 0x006bb340
void Unk_006bb340(i32 unused0, i32 unused1) {
}

// FUNCTION: LEGOINDY 0x006bb350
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

extern Unk6bb3a0Tex g_unklb1x00b10ad8_v[32];
// GLOBAL: LEGOINDY 0x029ddc94
extern i32 g_unk029ddc94;

// FUNCTION: LEGOINDY 0x006bb360
i32 Unk_006bb360(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bb370
i32 Unk_006bb370(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bb380
i32 Unk_006bb380(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bb390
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

// FUNCTION: LEGOINDY 0x006bb3a0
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

// FUNCTION: LEGOINDY 0x006bb4a0
i32 PCGraphicsEffectTextureWidth(GRAPHICS_RENDER_TEXTURE *texture_) {
    UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
    return texture->width;
}

// FUNCTION: LEGOINDY 0x006bb4b0
i32 PCGraphicsEffectTextureHeight(GRAPHICS_RENDER_TEXTURE *texture_) {
    UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
    return texture->height;
}

// FUNCTION: LEGOINDY 0x006bb4f0
i32 NuEffectTexGetLevels(nueffecttex_s *texture_) {
    UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
    return texture->mip_count;
}

typedef struct Unk_006bb500_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
} Unk_006bb500_t;

// FUNCTION: LEGOINDY 0x006bb500
i32 Unk_006bb500(Unk_006bb500_t *p) {
    return p->value;
}

typedef struct Unk_006bb510_s {
    u8 unk_00[0x14];
    i32 value; // 0x14
} Unk_006bb510_t;

// FUNCTION: LEGOINDY 0x006bb510
i32 Unk_006bb510(Unk_006bb510_t *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x006bb520
void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high) {
    texture->flags = (texture->flags & 0xffffff00) | ((high & 0xf) << 4) | (low & 0xf);
}

// from saga-pc nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bb550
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

// FUNCTION: LEGOINDY 0x006bb560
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

// FUNCTION: LEGOINDY 0x006bb690
void PCGraphicsTextureSetAddressU(UnkRenderTexWrap *texture, i32 mode) {
    texture->address_u = PCGraphicsAddressMode(mode);
}

// FUNCTION: LEGOINDY 0x006bb730
void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first, i32 second) {
    texture->address_u = PCGraphicsAddressMode(first);
    texture->address_v = PCGraphicsAddressMode(second);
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

// GLOBAL: LEGOINDY 0x012449d0
extern char g_unk012449d0[];
// GLOBAL: LEGOINDY 0x029ddc94
extern i32 g_unk029ddc94;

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

extern Unk6e4eb0Backend g_d3dCoreGrab;

extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format, i32 multisample, u32 quality, BOOL discard, void **surface,
                                           HANDLE *shared_handle);

extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage, i32 format, i32 pool, void **texture);

// Not paired with a LIJ1 address: the functions here need it.
static inline void SamplerReset_lb1x006e5060(void **tuple) {
    *(i32 *)(tuple + 1) = 0;
    *tuple = g_unk012449d0;
}

// A sampler tuple is a render texture's flags word and the extra word after it.
static void PCGraphicsSamplerTupleReset(u32 *tuple) {
    tuple[1] = 0;
    tuple[0] = (u32)g_unk012449d0;
}

// FUNCTION: LEGOINDY 0x006bb970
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

// FUNCTION: LEGOINDY 0x006bba40
void Unk_006bba40(void) {
}

// Not paired with a LIJ1 address: the functions here need it.
void FUN_006bba50(Unklb1x_6e4_dd0Tex *t, i32 w, i32 h, i32 levels, i32 usage, i32 pool, i32 format) {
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
    t->f30 = 0;
    t->f34 = 0;
    SamplerReset_lb1x006e5060(&t->f20);
    if (PCGraphicsFormatToD3d(format) == D3DFMT_D24S8) {
        t->f1c = 0;
        t->fmt = 1;
        PCDeviceCreateDepthSurface(t->w, t->h, PCGraphicsFormatToD3d(format), g_d3dCoreGrab.GetMultisampleType(),
                                   g_d3dCoreGrab.GetMultisampleQuality(), TRUE, (void **)&t->b, NULL);
        g_unk029ddc94 += (i32)((u32)t->w * t->h * 4u);
        return;
    }
    d3d_usage = PCGraphicsUsageToD3d(format, t->f18);
    PCDeviceCreateTexture(t->w, t->h, t->fmt, d3d_usage, PCGraphicsFormatToD3d(format), t->f1c, (void **)&t->a);
    t->fmt = (u16)((IDirect3DTexture9 *)t->a)->GetLevelCount();
    multiplier = t->fmt != 1 ? 1.5f : 1.0f;
    memory_delta = (i32)((u32)t->w * t->h * 4u);
    g_unk029ddc94 += (u32)(memory_delta * multiplier);
}

// FUNCTION: LEGOINDY 0x006bbbd0
void Unk_006bbbd0(void) {
}

// FUNCTION: LEGOINDY 0x006bbbe0
void Unk_006bbbe0(void) {
}

typedef struct Unk_006bbcd0_s {
    u8 unk_00[0x2c];
    i32 value; // 0x2c
} Unk_006bbcd0_t;

// FUNCTION: LEGOINDY 0x006bbcd0
i32 Unk_006bbcd0(Unk_006bbcd0_t *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x006bbce0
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

extern void FUN_006bba50(Unklb1x_6e4_dd0Tex *t, i32 w, i32 h, i32 levels, i32 a, i32 b, i32 c);

typedef struct Unk_lb1x006e5170_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
} Unk_lb1x006e5170_t;

typedef struct Unk_lb1x006e5180_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
} Unk_lb1x006e5180_t;

// FUNCTION: LEGOINDY 0x006bbcf0
void PCGraphicsResizeEffectTexture(Unklb1x_6e4_dd0Tex *texture, i32 width, i32 height, i32 levels) {
    if (texture == NULL) {
        return;
    }
    f32 m = texture->fmt != 1 ? 1.5f : 1.0f;
    i32 sz = (i32)((0u - (u32)texture->w * texture->h) * 4u);
    g_unk029ddc94 += (u32)(sz * m);
    if (texture->f2c == -1 && texture->a != NULL) {
        texture->a->Release();
        texture->a = NULL;
    }
    if (texture->b != NULL) {
        texture->b->Release();
        texture->b = NULL;
    }
    FUN_006bba50(texture, width > 0 ? width : texture->w, height > 0 ? height : texture->h, levels > 0 ? levels : texture->fc, texture->f18,
                 texture->f1c, texture->f14);
}

// FUNCTION: LEGOINDY 0x006bbdd0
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

// FUNCTION: LEGOINDY 0x006bbe00
void PCGraphicsEffectSetTexture(PCEffectTexView *texture, PCTexEffect *effect, const char *parameter) {
    effect->vt->SetTexture(effect, parameter, texture->resource);
}

// GLOBAL: LEGOINDY 0x00b10dc8
extern i32 dat_00b10dc8;
// GLOBAL: LEGOINDY 0x00b10dcc
extern i32 dat_00b10dcc;
// GLOBAL: LEGOINDY 0x00b10dd0
extern i32 dat_00b10dd0;
// GLOBAL: LEGOINDY 0x00b10dd4
extern i32 dat_00b10dd4;
// GLOBAL: LEGOINDY 0x00b10dd8
extern i32 dat_00b10dd8;
// GLOBAL: LEGOINDY 0x00b10ddc
extern i32 dat_00b10ddc;
// GLOBAL: LEGOINDY 0x00b10de0
extern i32 dat_00b10de0;
// GLOBAL: LEGOINDY 0x00b10de4
extern i32 dat_00b10de4;
// GLOBAL: LEGOINDY 0x00b10de8
extern i32 dat_00b10de8;
// GLOBAL: LEGOINDY 0x00b10dec
extern i32 dat_00b10dec;
// GLOBAL: LEGOINDY 0x00b10df0
extern i32 dat_00b10df0;
// GLOBAL: LEGOINDY 0x00b10df4
extern i32 dat_00b10df4;

struct Unk6e5300Entry {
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

// GLOBAL: LEGOINDY 0x029ddc94
extern i32 g_unk029ddc94;

// FUNCTION: LEGOINDY 0x006bbe20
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

// FUNCTION: LEGOINDY 0x006bbef0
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

// FUNCTION: LEGOINDY 0x006bbf60
static __declspec(noinline) void FUN_006bbf60(i32 *value) {
    value[1]--;
}

// Keeps FUN_006bbf60 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bbf60(i32 *value) {
    FUN_006bbf60(value);
}

// FUNCTION: LEGOINDY 0x006bbf70
static __declspec(noinline) i32 FUN_006bbf70(i32 *value) {
    return *value;
}

// Keeps FUN_006bbf70 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_006bbf70(i32 *value) {
    return FUN_006bbf70(value);
}

// FUNCTION: LEGOINDY 0x006bbf80
static __declspec(noinline) i32 FUN_006bbf80(i32 *value) {
    return *value;
}

// Keeps FUN_006bbf80 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_006bbf80(i32 *value) {
    return FUN_006bbf80(value);
}

// FUNCTION: LEGOINDY 0x006bbf90
static __declspec(noinline) void FUN_006bbf90(i32 *value) {
    value[1]--;
}

// Keeps FUN_006bbf90 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bbf90(i32 *value) {
    FUN_006bbf90(value);
}
struct Unklb1x006f6410Obj;

void FUN_0066da50(char *, Unklb1x006f6410Obj *);

// FUNCTION: LEGOINDY 0x006bbfa0
static __declspec(noinline) void FUN_006bbfa0(char *p, Unklb1x006f6410Obj *o) {
    FUN_0066da50(p, o);
}

// Keeps FUN_006bbfa0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bbfa0(char *p, Unklb1x006f6410Obj *o) {
    FUN_006bbfa0(p, o);
}

// FUNCTION: LEGOINDY 0x006bbfb0
static __declspec(noinline) i32 FUN_006bbfb0(i32 *value) {
    return *value;
}

// Keeps FUN_006bbfb0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_006bbfb0(i32 *value) {
    return FUN_006bbfb0(value);
}

// FUNCTION: LEGOINDY 0x006bbfc0
static __declspec(noinline) void FUN_006bbfc0(i32 *value) {
    value[1]--;
}

// Keeps FUN_006bbfc0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bbfc0(i32 *value) {
    FUN_006bbfc0(value);
}

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

// FUNCTION: LEGOINDY 0x006bbfd0
i32 Unk_006bbfd0(void) {
    return g_unk009cc4c4;
}

// FUNCTION: LEGOINDY 0x006bbfe0
static __declspec(noinline) void FUN_006bbfe0(i32 value) {
    FUN_0066a310(0x11, (void *)value);
}

// Keeps FUN_006bbfe0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bbfe0(i32 value) {
    FUN_006bbfe0(value);
}

void FUN_0066a370(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOINDY 0x006bbff0
static __declspec(noinline) void FUN_006bbff0(i32 value) {
    FUN_0066a370(0x11, 0, 1, value);
}

// Keeps FUN_006bbff0 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bbff0(i32 value) {
    FUN_006bbff0(value);
}

// GLOBAL: LEGOINDY 0x00b10dc8
extern u8 g_unk00b10dc8[];

// FUNCTION: LEGOINDY 0x006bc000
u8 *Unk_006bc000(void) {
    return g_unk00b10dc8;
}

// GLOBAL: LEGOINDY 0x00b10d98
extern char g_unk00b10d98[];

// FUNCTION: LEGOINDY 0x006bc010
char *Unk_006bc010(void) {
    return g_unk00b10d98;
}

// GLOBAL: LEGOINDY 0x00b10e28
extern u8 g_unk00b10e28[];

// FUNCTION: LEGOINDY 0x006bc020
u8 *Unk_006bc020(void) {
    return g_unk00b10e28;
}

// GLOBAL: LEGOINDY 0x00b10df8
extern u8 g_unk00b10df8[];

// FUNCTION: LEGOINDY 0x006bc030
u8 *Unk_006bc030(void) {
    return g_unk00b10df8;
}

// FUNCTION: LEGOINDY 0x006bc040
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

// GLOBAL: LEGOINDY 0x00b10d98
extern i32 dat_00b10d98;
// GLOBAL: LEGOINDY 0x00b10d9c
extern i32 dat_00b10d9c;
// GLOBAL: LEGOINDY 0x00b10da0
extern i32 dat_00b10da0;
// GLOBAL: LEGOINDY 0x00b10da4
extern i32 dat_00b10da4;
// GLOBAL: LEGOINDY 0x00b10da8
extern i32 dat_00b10da8;
// GLOBAL: LEGOINDY 0x00b10dac
extern i32 dat_00b10dac;
// GLOBAL: LEGOINDY 0x00b10db0
extern i32 dat_00b10db0;
// GLOBAL: LEGOINDY 0x00b10db4
extern i32 dat_00b10db4;
// GLOBAL: LEGOINDY 0x00b10db8
extern i32 dat_00b10db8;
// GLOBAL: LEGOINDY 0x00b10dbc
extern i32 dat_00b10dbc;
// GLOBAL: LEGOINDY 0x00b10dc0
extern i32 dat_00b10dc0;
// GLOBAL: LEGOINDY 0x00b10dc4
extern i32 dat_00b10dc4;

// FUNCTION: LEGOINDY 0x006bc0b0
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

// GLOBAL: LEGOINDY 0x00b10e28
extern i32 dat_00b10e28;
// GLOBAL: LEGOINDY 0x00b10e2c
extern i32 dat_00b10e2c;
// GLOBAL: LEGOINDY 0x00b10e30
extern i32 dat_00b10e30;
// GLOBAL: LEGOINDY 0x00b10e34
extern i32 dat_00b10e34;
// GLOBAL: LEGOINDY 0x00b10e38
extern i32 dat_00b10e38;
// GLOBAL: LEGOINDY 0x00b10e3c
extern i32 dat_00b10e3c;
// GLOBAL: LEGOINDY 0x00b10e40
extern i32 dat_00b10e40;
// GLOBAL: LEGOINDY 0x00b10e44
extern i32 dat_00b10e44;
// GLOBAL: LEGOINDY 0x00b10e48
extern i32 dat_00b10e48;
// GLOBAL: LEGOINDY 0x00b10e4c
extern i32 dat_00b10e4c;
// GLOBAL: LEGOINDY 0x00b10e50
extern i32 dat_00b10e50;
// GLOBAL: LEGOINDY 0x00b10e54
extern i32 dat_00b10e54;

// FUNCTION: LEGOINDY 0x006bc120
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

// GLOBAL: LEGOINDY 0x00b10df8
extern i32 dat_00b10df8;
// GLOBAL: LEGOINDY 0x00b10dfc
extern i32 dat_00b10dfc;
// GLOBAL: LEGOINDY 0x00b10e00
extern i32 dat_00b10e00;
// GLOBAL: LEGOINDY 0x00b10e04
extern i32 dat_00b10e04;
// GLOBAL: LEGOINDY 0x00b10e08
extern i32 dat_00b10e08;
// GLOBAL: LEGOINDY 0x00b10e0c
extern i32 dat_00b10e0c;
// GLOBAL: LEGOINDY 0x00b10e10
extern i32 dat_00b10e10;
// GLOBAL: LEGOINDY 0x00b10e14
extern i32 dat_00b10e14;
// GLOBAL: LEGOINDY 0x00b10e18
extern i32 dat_00b10e18;
// GLOBAL: LEGOINDY 0x00b10e1c
extern i32 dat_00b10e1c;
// GLOBAL: LEGOINDY 0x00b10e20
extern i32 dat_00b10e20;
// GLOBAL: LEGOINDY 0x00b10e24
extern i32 dat_00b10e24;

// FUNCTION: LEGOINDY 0x006bc190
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

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bc040(f32 *p) {
    FUN_006bc040((i32 *)(p + 0x10));
    FUN_006bc0b0((i32 *)(p + 4));
    FUN_006bc120((i32 *)(p + 0x28));
    FUN_006bc190((i32 *)(p + 0x1c));
}

struct NuTexMat16 {
    u32 d[16];
};

// GLOBAL: LEGOINDY 0x00b10d50
extern NuTexMat16 g_unk00b10d50;
// GLOBAL: LEGOINDY 0x02996888
extern NuTexMat16 g_unklb1x029965b0;
// GLOBAL: LEGOINDY 0x00b07fc0
extern NuTexMat16 g_unk00b07fc0;
// GLOBAL: LEGOINDY 0x02996870
extern u32 g_unk02996870;

// FUNCTION: LEGOINDY 0x006bc200
NuTexMat16 *Unk_006bc200(void) {
    return &g_unk00b10d50;
}

// FUNCTION: LEGOINDY 0x006bc210
NuTexMat16 *Unk_006bc210(void) {
    return &g_unklb1x029965b0;
}

// FUNCTION: LEGOINDY 0x006bc220
NuTexMat16 *Unk_006bc220(void) {
    return &g_unk00b07fc0;
}

// FUNCTION: LEGOINDY 0x006bc230
u32 *Unk_006bc230(void) {
    return &g_unk02996870;
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
// GLOBAL: LEGOINDY 0x00973300
extern i32 g_rndr_973300;
// GLOBAL: LEGOINDY 0x00b10d40
extern u8 g_unk00b10d40[];

// Not paired with a LIJ1 address: the functions here need it.
static void PcDisplaySetTint(const NUVEC4 *tint) {
    *(NUVEC4 *)g_unk00b10d40 = *tint;
    FUN_0066a310(0x37, (NUVEC4 *)tint);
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
// FUNCTION: LEGOINDY 0x006bc240
static void PcDisplaySetTint(const NUVEC4_6bc240 *tint) {
    NuDisplayHandlerTint = *tint;
    NuShaderManagerSetfv(SHADER_UNIFORM_K_TINT, &tint->x);
}

void Unk_InlineUser_006bc240(const NUVEC4_6bc240 *tint) {
    PcDisplaySetTint(tint);
}

// FUNCTION: LEGOINDY 0x006bc270
u8 *Unk_006bc270(void) {
    return g_unk00b10d40;
}

// GLOBAL: LEGOINDY 0x029ddcd0
extern i32 g_unk029ddcd0;

// FUNCTION: LEGOINDY 0x006bc280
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
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bc280(i32 mode) {
    FUN_006bc280(mode);
    FUN_006bc280(mode + 1);
}

// FUNCTION: LEGOINDY 0x006bc380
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
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bc380(u32 mode) {
    FUN_006bc380(mode);
    FUN_006bc380(mode + 1);
}

// FUNCTION: LEGOINDY 0x006bc620
static __declspec(noinline) void PcDisplaySetHandlerMaterial(i32 material) {
    g_unk029ddcd0 = material;
}

// Keeps PcDisplaySetHandlerMaterial alive and static: its callers are not
// known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bc620(i32 material) {
    PcDisplaySetHandlerMaterial(material);
}

// FUNCTION: LEGOINDY 0x006bc630
i32 Unk_006bc630(void) {
    return g_unk029ddcd0;
}

// FUNCTION: LEGOINDY 0x006bc640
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

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bc640(u32 attribs) {
    SetDepthMode((attribs >> 14) & 3);
}

// GLOBAL: LEGOINDY 0x00922a14
extern u8 g_unk00922a14;
// GLOBAL: LEGOINDY 0x009d1f3c
extern i32 g_unk009d1f3c;

// FUNCTION: LEGOINDY 0x006bc6d0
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

struct Unk6bc810 {
    i32 enabled;
    i32 color;
    f32 f8, fc, f10, f14;
};

// FUNCTION: LEGOINDY 0x006bc7f0
void Unk_006bc7f0(void) {
}

// FUNCTION: LEGOINDY 0x006bc800
void Unk_006bc800(void) {
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_006bc810(Unk6bc810 *t, i32 zero) {
    if (t->enabled != 0) {
        i32 packed = (i32)t->color;
        NUVEC4 colour;
        NUVEC4 params;
        colour.x = (f32)((f32)(packed & 255) / 255.0);
        colour.y = (f32)((f32)((packed >> 8) & 255) / 255.0);
        colour.z = (f32)((f32)((packed >> 16) & 255) / 255.0);
        colour.w = (f32)((f32)((packed >> 24) & 255) / 255.0);
        params.x = t->f8;
        params.y = t->fc;
        params.z = t->f14;
        params.w = t->f10;
        NUVEC4 black = {0.0f, 0.0f, 0.0f, 1.0f};
        FUN_0066a310(0x43, (zero != 0 ? &black.x : &colour.x));
        FUN_0066a310(0x44, &params.x);
    } else {
        NUVEC4 params = {0.0f, 0.0f, 0.0f, 0.0f};
        FUN_0066a310(0x44, &params.x);
    }
}

struct Unklb1x006e5de0State {
    Unk6bc810 tex;
    i32 f18;
};

// GLOBAL: LEGOINDY 0x00972da8
extern i32 g_unk00972da8;
// GLOBAL: LEGOINDY 0x029ddcd4
extern Unklb1x006e5de0State g_unk029ddcd4;

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void Unk_lb1x006e5de0(const Unklb1x006e5de0State *src) {
    g_unk029ddcd4 = *src;
    if (g_unk00972da8 == 0) {
        FUN_006bc810(&g_unk029ddcd4.tex, 0);
    }
}

// FUNCTION: LEGOINDY 0x006bc950
static __declspec(noinline) void Unk_006bc950(i32 value) {
    if (g_unk00972da8 != value) {
        g_unk00972da8 = value;
        FUN_006bc810(&g_unk029ddcd4.tex, value);
    }
}

// Keeps Unk_006bc950 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bc950(i32 value) {
    Unk_006bc950(value);
}

// FUNCTION: LEGOINDY 0x006bc970
void Unk_006bc970(void) {
}

// FUNCTION: LEGOINDY 0x006bc980
void Unk_006bc980(void) {
}

// FUNCTION: LEGOINDY 0x006bc990
i32 Unk_006bc990(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bc9a0
void Unk_006bc9a0(void) {
}

// FUNCTION: LEGOINDY 0x006bc9b0
i32 Unk_006bc9b0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bc9c0
i32 Unk_006bc9c0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bc9d0
i32 Unk_006bc9d0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bc9e0
i32 Unk_006bc9e0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bc9f0
i32 Unk_006bc9f0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bca00
i32 Unk_006bca00(void *unused) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bca10
i32 Unk_006bca10(void *unused) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bca20
i32 Unk_006bca20(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bca30
void Unk_006bca30(void *unused0, i32 unused1, i32 *unused2) {
}

// FUNCTION: LEGOINDY 0x006bca40
void Unk_006bca40(void) {
}

// FUNCTION: LEGOINDY 0x006bca50
void Unk_006bca50(void) {
}

// FUNCTION: LEGOINDY 0x006bca60
void Unk_006bca60(void) {
}

// FUNCTION: LEGOINDY 0x006bca70
void Unk_006bca70(void) {
}

// FUNCTION: LEGOINDY 0x006bca80
void Unk_006bca80(void) {
}

// FUNCTION: LEGOINDY 0x006bca90
void Unk_006bca90(void) {
}

// FUNCTION: LEGOINDY 0x006bcaa0
void Unk_006bcaa0(void) {
}

// FUNCTION: LEGOINDY 0x006bcab0
void Unk_006bcab0(void) {
}

// FUNCTION: LEGOINDY 0x006bcac0
void Unk_006bcac0(void) {
}

// FUNCTION: LEGOINDY 0x006bcad0
i32 Unk_006bcad0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006bcae0
void Unk_006bcae0(void) {
}

// FUNCTION: LEGOINDY 0x006bcaf0
void Unk_006bcaf0(void) {
}

// FUNCTION: LEGOINDY 0x006bcb00
void Unk_006bcb00(void) {
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern i64 NuFileOpenSize(i32 id);

extern i32 NuFileRead(i32 file, void *buf, i32 size);

void Unk_006babc0(void);
struct nunativetex_s;

i32 NuTexCreateNative(nunativetex_s *tex);

struct Unk6bcba0Tex {
    u8 pad0[0x74];
    void *data;
    int size;
    u8 pad7c[4];
};

// FUNCTION: LEGOINDY 0x006bcb10
void Unk_006bcb10(void) {
}

// FUNCTION: LEGOINDY 0x006bcb20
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
// FUNCTION: LEGOINDY 0x006bcb30
Unk_006bcb30_Target *PCGraphicsFramebufferTarget(Unk_006bcb30_Frame *frame, i32 index) {
    return &frame->targets[index];
}

// FUNCTION: LEGOINDY 0x006bcb50
void Unk_006bcb50(void) {
}

// FUNCTION: LEGOINDY 0x006bcb60
void Unk_006bcb60(void) {
}

// FUNCTION: LEGOINDY 0x006bcb70
void Unk_006bcb70(void) {
}

// FUNCTION: LEGOINDY 0x006bcb80
void Unk_006bcb80(void) {
}

// FUNCTION: LEGOINDY 0x006bcb90
void Unk_006bcb90(void) {
}

// FUNCTION: LEGOINDY 0x006bcba0
int NuTexRead(char *path, Unk6bcba0Tex **cursor) {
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
    void *data = NuMemAllocFn(size, ORIGINAL_FILE, 0x45);
    NuFileRead(file, data, size);
    NuFileClose(file);
    Unk6bcba0Tex *tex = *cursor;
    *cursor = tex + 1;
    memset(tex, 0, 0x80);
    tex->data = data;
    tex->size = size;
    int id = NuTexCreateNative((nunativetex_s *)tex);
    NuMemFreeFn(data, ORIGINAL_FILE, 0x5c);
    return id;
}

// FUNCTION: LEGOINDY 0x006bccb0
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

// FUNCTION: LEGOINDY 0x006bcd10
void Unk_006bcd10(void) {
}

// FUNCTION: LEGOINDY 0x006bcd20
void NuTexDestroyPS(NuTex *tex) {
    if (tex && tex->unk74 && tex->unk78) {
        NudxFw_D3DBeginCriticalSection();
        D3DUnk00529580(&tex->d3dtex);
        NudxFw_D3DEndCriticalSection();
    }
}

// FUNCTION: LEGOINDY 0x006bcd50
i32 Unk_006bcd50(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bcd60
int NuTexUnk006bcd60(i32 unused0, i32 unused1) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bcd70
int NuTexUnk006bcd70(i32 unused) {
    return -1;
}

// FUNCTION: LEGOINDY 0x006bcd80
void NuTexUnk006bcd80(i32 unused) {
}

extern "C" void D3DUnk005294c0(const char *path, IDirect3DBaseTexture9 **out);

extern "C" void D3DUnk005292e0(const char *path, IDirect3DTexture9 **out);
// GLOBAL: LEGOINDY 0x029ddc98
extern IDirect3DBaseTexture9 *g_LegoEnvTexture;
// GLOBAL: LEGOINDY 0x029ddc9c
extern IDirect3DBaseTexture9 *g_PhongEnvTexture;
// GLOBAL: LEGOINDY 0x00b0b9d0
extern IDirect3DTexture9 *g_permTexture2d;
// GLOBAL: LEGOINDY 0x0299643c
extern IDirect3DTexture9 *g_permGradTexture;

// FUNCTION: LEGOINDY 0x006bcd90
void Unk_006bcd90(void) {
}

// FUNCTION: LEGOINDY 0x006bcda0
void _NuTexSetTextureWithStagePS(NuTex *tex, u32 stage) {
    PCDeviceSetTexture(stage, tex->d3dtex);
}

// FUNCTION: LEGOINDY 0x006bcdc0
i32 Unk_006bcdc0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006bcdd0
void NuTexInitExPS() {
    D3DUnk005294c0("pc\\stuff\\LegoCubeMap.dds", &g_LegoEnvTexture);
    D3DUnk005294c0("pc\\stuff\\PhongMap.dds", &g_PhongEnvTexture);
    D3DUnk005292e0("c:\\cutviewer\\permTexture2d.dds", &g_permTexture2d);
    if (g_permTexture2d == 0) {
        D3DUnk005292e0("c:\\_PC GSCs\\permTexture2d.dds", &g_permTexture2d);
    }
    D3DUnk005292e0("c:\\cutviewer\\permGradTexture.dds", &g_permGradTexture);
    if (g_permGradTexture == 0) {
        D3DUnk005292e0("c:\\_PC GSCs\\permGradTexture.dds", &g_permGradTexture);
    }
}

// FUNCTION: LEGOINDY 0x006bce50
void NuTexUnk006bce50(void *unused0, void *unused1, f32 unused2, f32 unused3, f32 unused4, f32 unused5, f32 unused6) {
}

// FUNCTION: LEGOINDY 0x006bce60
void Unk_006bce60(void) {
}

// FUNCTION: LEGOINDY 0x006bce70
void NuTexUnk006bce70() {
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

int NuTexCreate(NuTex *tex);
// GLOBAL: LEGOINDY 0x00973650
extern int g_nutex_unresolved_tid; // initialised to -1
// GLOBAL: LEGOINDY 0x00970d10
extern unsigned char g_nutex_unresolved_bits[];

// FUNCTION: LEGOINDY 0x006bce80
int NuTexGetUnresolvedTextureTIDPS() {
    if (g_nutex_unresolved_tid == -1) {
        NuTex *tex = (NuTex *)NuMemAllocFn(0x80, ORIGINAL_FILE, 0x107);
        memset(tex, 0, 0x80);
        tex->unk74 = (int)g_nutex_unresolved_bits;
        tex->unk78 = 0x2080;
        g_nutex_unresolved_tid = NuTexCreate(tex);
    }
    return g_nutex_unresolved_tid;
}

// Bits per pixel by texture format; case bodies are in source order, the
// jump table is by case value.
// FUNCTION: LEGOINDY 0x006bced0
int NuTexFormatBpp(int format) {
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
// FUNCTION: LEGOINDY 0x006bcf40
i32 NuTexImageSize(i32 type, i32 width, i32 height) {
    return NuTexPixelBits(type) * width * height / 8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bcf70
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

static void PCGraphicsError(...);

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

// GLOBAL: LEGOINDY 0x029deed8
extern char g_unk029deed8[];
// GLOBAL: LEGOINDY 0x029def58
extern NuTexBmpColour g_unk029def58[256];

// FUNCTION: LEGOINDY 0x006bcfd0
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
            row_size = (NuTexFormatBpp(bitmap->type) * info_header.width + 7) / 8;
            width = info_header.width;
            height = info_header.height;
            levels = mips + 1;
            size = 0;
            do {
                i32 level_size = NuTexFormatBpp(bitmap->type) * height * width / 8;
                width >>= 1;
                height >>= 1;
                levels--;
                size += level_size;
            } while (levels != 0);
            bitmap->data = (u8 *)NuMemAllocFn(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1c3);
            if (palette_size != 0) {
                bitmap->palette = (u8 *)NuMemAllocFn(palette_size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1c6);
            } else {
                bitmap->palette = NULL;
            }
            _flushall();
            NuFileSeek(file, file_header.data_offset, 0);
            NuFileRead(file, bitmap->data, NuTexFormatBpp(bitmap->type) * bitmap->height * bitmap->width / 8);
            row = (u8 *)NuMemAllocFn(row_size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1ce);
            top = bitmap->data;
            bottom = top + NuTexFormatBpp(bitmap->type) * bitmap->height * bitmap->width / 8 - row_size;
            while (bottom > top) {
                memcpy(row, top, row_size);
                memcpy(top, bottom, row_size);
                memcpy(bottom, row, row_size);
                top += row_size;
                bottom -= row_size;
            }
            NuMemFreeFn(row, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1dd);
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

// FUNCTION: LEGOINDY 0x006bd370
NuTexBmp *FUN_006bd370(char *path) {
    NuTexBmp *bitmap = (NuTexBmp *)NuMemAllocFn(sizeof(NuTexBmp), "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x20f);
    if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
        NuMemFreeFn(bitmap, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x213);
        return NULL;
    }
    return bitmap;
}

struct NuTexUnk006bd3c0Tex {
    char pad0[0x7c];
    IDirect3DTexture9 *d3dtex;
};

NuTexUnk006bd3c0Tex *NuTextureGetDimensions(i32 tex_id);

// Not paired with a LIJ1 address: the functions here need it.
static inline void *Alloc(u32 *p, i32 size) {
    void *r = (void *)((*p + 0x7f) & ~0x7f);
    *p = ((*p + 0x7f) & ~0x7f) + size;
    return r;
}

// FUNCTION: LEGOINDY 0x006bd3c0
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

void NudxFw_D3DBeginCriticalSection(void);

void NudxFw_D3DEndCriticalSection(void);

u8 PcGetFlag009d0cd0(void);

int bgProcIsBgThread(void);
// GLOBAL: LEGOINDY 0x009207e4
extern i32 g_unk009207e4;

extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource);

// FUNCTION: LEGOINDY 0x006bd460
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
                Unk_006babb0();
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

// GLOBAL: LEGOINDY 0x029ddcb4
extern i32 g_unk029ddcb4;

// FUNCTION: LEGOINDY 0x006bd6d0
void Unk_006bd6d0(void) {
    g_unk029ddcb4 = 0;
    g_nutex_029ddcb8 = 0;
}

// FUNCTION: LEGOINDY 0x006bd6e0
void NuTexUnk006bd6e0() {
    g_nutex_029ddcb0 = 1;
    g_nutex_029ddcb8 = 0;
}

float NuRandFloatSeeded(unsigned int *seed);

// The fields of NUMTL the water table update reads.
struct WaterMaterial {
    u8 pad00[0x60];
    f32 transform_scale; // 0x60
    u8 pad64[0x6c - 0x64];
    f32 amplitude; // 0x6c
};

// GLOBAL: LEGOINDY 0x029ddcbc
extern WaterMaterial *g_nutex_029ddcbc;
// GLOBAL: LEGOINDY 0x029ddcc0
extern i32 g_nutex_029ddcc0;
// GLOBAL: LEGOINDY 0x00ad4e98
extern i32 g_unk00ad4e98;
// GLOBAL: LEGOINDY 0x00972d9c
extern f32 g_unk00972d9c;
// GLOBAL: LEGOINDY 0x00972da0
extern f32 g_unk00972da0;
// GLOBAL: LEGOINDY 0x029be910
extern NUVEC4 g_unk029be910[32];
// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUMTX CameraMtx;

// FUNCTION: LEGOINDY 0x006bd700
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

// FUNCTION: LEGOINDY 0x006bd8c0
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

i32 FUN_005295d0(Unk_VtObj *o);

void NudxFw_D3DBeginCriticalSection(void);

void NudxFw_D3DEndCriticalSection(void);

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);

extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);

// FUNCTION: LEGOINDY 0x006bd8e0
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
    FUN_005295d0((Unk_VtObj *)geom->vertex_buffer);
    FUN_005295d0((Unk_VtObj *)g_nutex_029ddcc4);
    if (geom->stream_format == 0x400 || geom->stream_format == 0x480) {
        PCDeviceSetStreamSource(2, g_nutex_029ddcc4, 0, 4);
    } else {
        PCDeviceSetStreamSource(1, g_nutex_029ddcc4, 0, 4);
    }
    NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOINDY 0x006bdad0
void Unk_006bdad0(void) {
    Unk_006babc0();
}

// FUNCTION: LEGOINDY 0x006bdae0
void NuTexUnk006bdae0(float f) {
    NuUnk00673f30(f);
}

// FUNCTION: LEGOINDY 0x006bdaf0
void Unk_006bdaf0(void) {
}

// FUNCTION: LEGOINDY 0x006bdb00
void FUN_006bdb00(void) {
    Unk_006babc0();
}

// FUNCTION: LEGOINDY 0x006bdb10
void Unk_006bdb10(void) {
    Unk_006babc0();
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

// FUNCTION: LEGOINDY 0x006bdb20
static __declspec(noinline) void Unk_006bdb20(u32 reg, i32 floats, const f32 *data) {
    PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006bdb20 alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bdb20(u32 reg, i32 floats, const f32 *data) {
    Unk_006bdb20(reg, floats, data);
}

// FUNCTION: LEGOINDY 0x006bdb40
static __declspec(noinline) void Unk_006bdb40(u32 reg, i32 floats, const f32 *data) {
    PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006bdb40 alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006bdb40(u32 reg, i32 floats, const f32 *data) {
    Unk_006bdb40(reg, floats, data);
}

// FUNCTION: LEGOINDY 0x006bdb60
static void FUN_006bdb60(void **pair) {
    if (pair) {
        if (g_nutex_029ddcc8 != pair[0]) {
            D3DUnk00529110(pair[0]);
            g_nutex_029ddcc8 = pair[0];
        }
        if (g_nutex_029ddccc != pair[1]) {
            D3DUnk00528ca0(pair[1]);
            g_nutex_029ddccc = pair[1];
        }
    } else {
        D3DUnk00529110(0);
        D3DUnk00528ca0(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
    }
}

// GLOBAL: LEGOINDY 0x029968c8
extern NuTexMat16 g_unk029968c8;
// GLOBAL: LEGOINDY 0x029963e8
extern NuTexMat16 g_unk029963e8;
// GLOBAL: LEGOINDY 0x00ad5860
extern u32 g_unk00ad5860;
// GLOBAL: LEGOINDY 0x00ad5864
extern u32 g_unk00ad5864;
// GLOBAL: LEGOINDY 0x00ad5868
extern u32 g_unk00ad5868;
// GLOBAL: LEGOINDY 0x00ad586c
extern u32 g_unk00ad586c;
// GLOBAL: LEGOINDY 0x02996870
extern u32 g_unk02996870;
// GLOBAL: LEGOINDY 0x02996874
extern u32 g_unk02996874;
// GLOBAL: LEGOINDY 0x02996878
extern u32 g_unk02996878;
// GLOBAL: LEGOINDY 0x0299687c
extern u32 g_unk0299687c;

extern struct {
    void *p;
    i32 v;
} g_unk00b09748[16];

// GLOBAL: LEGOINDY 0x00b10d98
extern char g_unk00b10d98[];
// GLOBAL: LEGOINDY 0x02994248
extern u8 g_unk02994248;
// GLOBAL: LEGOINDY 0x012449d0
extern char g_unk012449d0[];

// FUNCTION: LEGOINDY 0x006bdbd0
void Unk_006bdbd0(void) {
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
}

// FUNCTION: LEGOINDY 0x006bdc10
void Unk_006bdc10(void **pair) {
    FUN_006bdb60(pair);
}

// FUNCTION: LEGOINDY 0x006bdc20
void Unk_006bdc20(void) {
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
}

// FUNCTION: LEGOINDY 0x006bdc30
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

// FUNCTION: LEGOINDY 0x006bdd10
void NuTexSetViewport(int x, int y, int w, int h) {
    g_nutex_viewport.X = x;
    g_nutex_viewport.Y = y;
    g_nutex_viewport.Width = w;
    g_nutex_viewport.Height = h;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    D3DUnk005291c0(&g_nutex_viewport);
}

// FUNCTION: LEGOINDY 0x006bdd60
void FUN_006bdd60(i32 *x, i32 *y, i32 *width, i32 *height) {
    *x = g_nutex_viewport.X;
    *y = g_nutex_viewport.Y;
    *width = g_nutex_viewport.Width;
    *height = g_nutex_viewport.Height;
}

extern f32 g_unklb1x009a18e4;
extern f32 g_unk00972ee0;
extern f32 g_unk00972ee4;
extern f32 g_unk00972ee8;
extern f32 g_unk00972eec;
extern NUMTX g_unk029df358;
extern NUMTX g_unklb1x029de2b0;
extern NUMTX g_unk029df3d8;

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_2_nutex_pc(f32 *v, f32 a, i32 i) {
    NuMtxCopyInline(v + 32, v + 16);
}

extern i32 PCDeviceSamplerInvalidation[16][2];

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

#define SHADER_UNIFORM_FRUSTUM_PARAMS 71

#define SHADER_UNIFORM_PROJECTION_PARAMS 70

#define SHADER_UNIFORM_WORLD_CAM_POS 90

#define SHADER_UNIFORM_VIEW_PROJ 19

void NuShaderManagerSetfv(i32 semantic, const f32 *values);

#define SHADER_UNIFORM_VIEW_MATRIX 18

NUMTX PcGeometryInverseViewProjectionMatrix = {0};

__declspec(align(16)) NUMTX PcGeometryViewProjectionMatrix = {0};

// GLOBAL: LEGOINDY 0x02996870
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

// FUNCTION: LEGOINDY 0x006bdd90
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

// FUNCTION: LEGOINDY 0x006bdf90
i32 Unk_006bdf90(i32 a) {
    return a;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bdfa0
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

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 NuDisplayHandlerZMode;

// Not paired with a LIJ1 address: the functions here need it.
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
// FUNCTION: LEGOINDY 0x006be080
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

// GLOBAL: LEGOINDY 0x00b1bcfc
extern i32 NuQFntScanY;
// GLOBAL: LEGOINDY 0x029d2148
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

// FUNCTION: LEGOINDY 0x006be090
void Unk_006be090(i32 mode, u32 arg) {
    FUN_006bc6d0(mode, arg);
}

// FUNCTION: LEGOINDY 0x006be0b0
void Unk_006be0b0(void) {
    Unk_006babb0();
}

u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006be0c0
void NuQFntAsciiToQCode(VUFNT *font, u16 *encoded, const char *text) {
    while (*text != '\0') {
        *encoded = UnicodeToIndexFast(font->unicode_map, font->unicode_count, (u16)(i16)*text);
        text++;
        encoded++;
    }
    *encoded = 0;
}

// FUNCTION: LEGOINDY 0x006be110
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

// FUNCTION: LEGOINDY 0x006be150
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

// FUNCTION: LEGOINDY 0x006be210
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

// FUNCTION: LEGOINDY 0x006be1a0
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

// does not compile yet: C2084: function 'i32 NuQFntFindGlyphStart8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body

// does not compile yet: C2084: function 'i32 NuQFntFindGlyphEnd8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body

// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found

// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found

// GLOBAL: LEGOINDY 0x00b1bcfc
extern i32 g_unk00b1bcfc;
// GLOBAL: LEGOINDY 0x029d2148
extern i32 g_unk029d2148;

// FUNCTION: LEGOINDY 0x006be390
void Unk_006be390(void) {
    g_unk00b1bcfc = 0;
    g_unk029d2148 = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006be3a0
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

// FUNCTION: LEGOINDY 0x006be300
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

// FUNCTION: LEGOINDY 0x006be280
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
// FUNCTION: LEGOINDY 0x006be460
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

// saga-pc nu3d_pc_includes.cpp: the print is compiled out; the store through
// a pointer to its own local emits nothing but keeps the call, and lets the
// compiler see the callee clobbers no registers.
// Not paired with a LIJ1 address: the functions here need it.
static void PCGraphicsError(...) {
    i32 length;
    i32 *out = &length;
    *out = 0;
}

// The copies of NuQFntMapLookup inlined into NuQFntCreateBitmap. Calling it
// from the lookup itself widens the u16 returns, so the body is repeated.
// Not paired with a LIJ1 address: the functions here need it.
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
// FUNCTION: LEGOINDY 0x006be510
static __declspec(noinline) u16 NuQFntMapLookup(VUCHARIDX *map, i32 count, u16 unicode) {
    for (u16 i = 0; i < count; i++) {
        if (map[i].unicode == unicode) {
            return map[i].index;
        }
    }
    return 0xffff;
}

// Keeps NuQFntMapLookup alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
u16 Unk_InlineUser_006be510(VUCHARIDX *map, i32 count, u16 unicode) {
    return NuQFntMapLookup(map, count, unicode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006be540
static i32 NuQFntMapAdd(VUCHARIDX *map, i32 slot, u16 unicode, u16 index) {
    if (slot > 808 || slot < 0) {
        PCGraphicsError();
    }
    map[slot].unicode = unicode;
    map[slot].index = index;
    return slot + 1;
}

// The fields of NUMTL the font material set-up writes.
#include "lb1/nu2api/nu3d/numtl.h"

struct nuqfnt_render_data_s { // size 0x58
    u32 colour;               // 0x00
    u8 pad04[0x50 - 4];
    f32 x_scale; // 0x50
    f32 y_scale; // 0x54
};

struct numtl_s *NuMtlCreateEx(i32 count, u32 plane);

void NuMtlUpdate(struct numtl_s *mtl);

i32 NuTexGetWidth(i32 tex_id);

i32 NuTexGetHeight(i32 tex_id);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006be570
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
// FUNCTION: LEGOINDY 0x006be6d0
int NuQFntMapCompare(const void *a, const void *b) {
    u16 left = ((const VUCHARIDX *)a)->unicode;
    u16 right = ((const VUCHARIDX *)b)->unicode;

    if (left < right) {
        return -1;
    }
    return left != right;
}

int NuStrLenW(const unsigned short *s);

unsigned char NuToUpper(unsigned char c);

// Not paired with a LIJ1 address: the functions here need it.
static inline NuTexBmp *NuTexCreateBmp(char *path) {
    NuTexBmp *bitmap = (NuTexBmp *)NuMemAllocFn(sizeof(NuTexBmp), ORIGINAL_FILE, 0x20f);
    if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
        NuMemFreeFn(bitmap, ORIGINAL_FILE, 0x213);
        return NULL;
    }
    return bitmap;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuQFntScanReset(void) {
    NuQFntScanY = 0;
    NuQFntScanX = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006be700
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
        NuMemFreeFn(bitmap->data, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nuqfnt_PC.cpp", 0x264);
        NuMemFreeFn(bitmap, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nuqfnt_PC.cpp", 0x265);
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

struct PcEffectTextureInfo {
    u8 pad00[4];
    u16 width;  // 0x4
    u16 height; // 0x6
};

// FUNCTION: LEGOINDY 0x006bb4c0
extern "C" void PCGraphicsEffectTextureDimensions(PcEffectTextureInfo *info, u16 shift, i32 *width, i32 *height) {
    *width = (info->width >> shift) & ~1;
    *height = (info->height >> shift) & ~1;
}
