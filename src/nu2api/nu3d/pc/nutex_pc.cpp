// nu2api/nu3d/pc/nutex_pc.cpp: ported from lb1.

#include <d3d9.h>

#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nustub.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/numath/nuvec4_state.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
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

extern "C" void PCDeviceReleaseTexture(IDirect3DTexture9 **tex);

extern "C" void NuVpSubmit(D3DVIEWPORT9 *vp);

extern "C" void PCDeviceSetVertexShader(void *p);

extern "C" void PCDeviceSetPixelShader(void *p);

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

// NuPostFilterGen's inline members (saga NuPostFilterGen.h), emitted in this
// TU in class order.
class NuPostFilterGen {
  public:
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
#include "lb1/nu2api/numath/nuinline_unk.h"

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

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl);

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

NuPostFilterGen::~NuPostFilterGen() {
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

struct NuTexUnk006bd3c0Tex;
NuTexUnk006bd3c0Tex *NuTextureGetDimensions(i32 tex_id);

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

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);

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

// does not compile yet: C2084: function 'i32 NuQFntFindGlyphStart8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body

// does not compile yet: C2084: function 'i32 NuQFntFindGlyphEnd8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body

// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found

// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found

extern i32 NuQFntScanY;
extern i32 NuQFntScanX;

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

// saga-pc nu3d_pc_includes.cpp: the print is compiled out; the store through
// a pointer to its own local emits nothing but keeps the call, and lets the
// compiler see the callee clobbers no registers.
static void PCGraphicsError(...) {
    i32 length;
    i32 *out = &length;
    *out = 0;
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

// The fields of NUMTL the font material set-up writes.
#include "lb1/nu2api/nu3d/numtl.h"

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

struct RndrQ4 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

void FUN_006c2720(f32 alpha, RndrQ4 tint);
void FUN_006ec8b0(i32 mtl, f32 *centre);
extern i32 g_unk00972e24;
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

#define RNDR_MAX(a, b) ((a) > (b) ? (a) : (b))

struct NuRndrMtlLightFlags {
    u8 pad0[0x26c];
    u32 flags; // 0x26c
};

i32 NuTexAnm_GetUnk00978324(void);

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

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006c30e0(const Unklb1x006e5de0State *src) {
    FUN_006bc900(src);
}

struct Unk006c63a0Obj {
    i32 Get();
};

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
extern i32 g_unk00972e24;
struct nueffecttex_s;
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
extern i32 g_unk009cc3c0;
extern NUVEC4 g_unk009732e0;
char *Unk_0066a6b0(i32 index);
void NuShaderManagerBindShader(ShaderPair *shader);
void FUN_006c0da0(Unk006c0df0Obj *tex);
void FUN_006c63c0(Unklb1x006efb70Mtl *mtl);
struct Unk6c6510Obj;
void FUN_006c6510(Unk6c6510Obj *mtl);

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

struct PcEffectTextureInfo {
    u8 pad00[4];
    u16 width;  // 0x4
    u16 height; // 0x6
};

extern "C" void PCGraphicsEffectTextureDimensions(PcEffectTextureInfo *info, u16 shift, i32 *width, i32 *height) {
    *width = (info->width >> shift) & ~1;
    *height = (info->height >> shift) & ~1;
}
