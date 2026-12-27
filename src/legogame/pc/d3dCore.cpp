// legogame/pc/d3dCore.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/numem.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/windowoptions_unk.h"
#include <d3d9.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
// GLOBAL: LEGOINDY 0x009cbcd0
extern CD3DCoreGrabView g_d3dCoreGrab;
// GLOBAL: LEGOINDY 0x009207e0
extern i32 g_unk009207e0;

// FUNCTION: LEGOINDY 0x005222a0
void NudxFw_GrabThumbnailScreenshotAsBMP(int width, int height) {
    if (g_unk009d0cd4 != 0) {
        NuMemFreeFn(g_unk009d0cd4, ".\\d3dApiCalls.cpp", 0x339);
    }
    g_unk009d0cd4 = 0;
    g_unk009d0cd8 = 0;
    g_unk009d0cd8 = g_d3dCoreGrab.SaveBackBufferAsBMPInMemory(width, height, &g_unk009d0cd4);
}

// FUNCTION: LEGOINDY 0x00522300
f32 FUN_00522300(f32 x) {
    return cosf(x);
}

// FUNCTION: LEGOINDY 0x00522320
f32 FUN_00522320(f32 x) {
    return sinf(x);
}

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_lb1x00529de0(...) {
}

// FUNCTION: LEGOINDY 0x00522470
static void NuMtxCopyInline(f32 *dst, f32 *src);

// FUNCTION: LEGOINDY 0x005224d0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// FUNCTION: LEGOINDY 0x00522360
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOINDY 0x00522400
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOINDY 0x00522410
static void NuVec4Copy(f32 *dst, f32 *src);

// FUNCTION: LEGOINDY 0x00522430
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOINDY 0x00522450
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

class CD3DCore {
  public:
    i32 FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const;
    void SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth);
    i32 DetermineNominalAspectRatio(unsigned int width, unsigned int height) const;
    void PreInitialize();
    void FUN_00524360();
    void FUN_00524420();
    void FUN_00523120();
    void FUN_005232c0();
    void FUN_00526530();
    i32 FUN_00523480();
    void SetDepthSurfaceFrom(struct D3DSurfaceHolder *holder);
    i32 FUN_005234f0();
    i32 FUN_00523520();
    void FUN_lb1x0052b070(char flag);
    void FUN_lb1x0052b0e0(char flag);
    void FUN_005235b0();
    void FUN_005235f0();
    void DrawGrid();
    void FUN_005236e0(char flag);
    void FUN_00523760(char flag);
    void FUN_005237e0(char flag);
    void FUN_00523860(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
    void FUN_00523ee0(char a, char b, i32 mode);
    void SetViewport(const D3DVIEWPORT9 *vp);
    void ApplyAspectMode(i32 mode);
    void CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter);
    i32 FUN_00523ea0();
    void FUN_00523540(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_005230b0();
    void FUN_00522d90(i32 mode);
    void FUN_00522db0();
    void FUN_00522ec0();
    void FUN_00522fd0();
    void FUN_00523040();
    i32 FUN_00523ec0();
    void FUN_00525210();
    void FUN_005255b0();
    void FUN_00525220();
    void FUN_00523ba0();
    void FUN_lb1x0052b8b0();
    void FUN_lb1x0052d130(struct RtView *rt, i32 index);
    void FUN_00523f70(i32 index, IDirect3DSurface9 *surface);
    i32 HaveVideoChangesPending();
    u32 FUN_lb1x0052bec0();
    bool FUN_lb1x0052d3f0();
    void FUN_00525ed0(char skip);
    void FUN_lb1x0052df40(u32 color);
    void FUN_00526340();
    void FUN_005261f0();
    void BuildDeviceFromResolution(i32 reposition);

    i32 f0;                   // 0x000
    IDirect3D9 *d3d;          // 0x004
    IDirect3DDevice9 *device; // 0x008
    u8 padc[0x10 - 0xc];
    u8 caps[0x130]; // 0x010, D3DCAPS9
    u32 back_width; // 0x140
    u8 pad144[0x178 - 0x144];
    D3DVIEWPORT9 viewport; // 0x178
    u8 pad190[0x1ac - 0x190];
    u8 identifier[0x450]; // 0x1ac, D3DADAPTER_IDENTIFIER9
    u8 pad5fc[0x608 - 0x5fc];
    D3DDISPLAYMODE desktop_mode; // 0x608
    i32 mode_count;              // 0x618
    D3DDISPLAYMODE *modes;       // 0x61c
    i32 current_mode;            // 0x620
    i32 nominal_aspect;          // 0x624
    f32 aspect;                  // 0x628
    i32 nominal_aspect2;         // 0x62c
    f32 aspect2;                 // 0x630
    u8 pad634[0x65c - 0x634];
    u8 flags65c; // 0x65c
    u8 pad65d[0x664 - 0x65d];
    u8 requested_windowed; // 0x664
    u8 pad665[3];
    i32 next_mode; // 0x668
    u8 next_vsync; // 0x66c
    u8 pad66d[3];
    i32 next_multisample; // 0x670
    u8 pad674[0x68c - 0x674];
    IDirect3DVertexDeclaration9 *position_uv_declaration; // 0x68c
    void *vb690;
    void *vb694;
    void *grid_vertex_buffer; // 0x698
    void *grid_index_buffer;  // 0x69c
    void *vb6a0;
    void *ib6a4;
    void *vb6a8;
    void *ib6ac;
    void *vb6b0;
    void *ib6b4;
    u8 pad6b8[0x6c4 - 0x6b8];
    u32 grid_vertex_count;   // 0x6c4
    u32 grid_triangle_count; // 0x6c8
    u32 f6cc;
    u32 f6d0;
    u32 f6d4;
    u32 f6d8;
    u32 f6dc;
    u32 f6e0;
    IDirect3DVertexDeclaration9 *screen_uv_declaration; // 0x6e4
    IDirect3DSurface9 *back_buffer;                     // 0x6e8
    u32 f6ec;
    u8 pad6f0[4];
    u32 f6f4;
    u8 pad6f8[4];
    u32 f6fc;
    u8 pad700[4];
    u32 f704;
    u8 pad708[0x720 - 0x708];
    IDirect3DSurface9 *current_surface;   // 0x720
    IDirect3DSurface9 *depth_surface_724; // 0x724
    u8 pad728[4];
    IDirect3DSurface9 *depth_surface_72c; // 0x72c
    u8 pad730[0x10];
    IDirect3DSurface9 *depth_surface_740; // 0x740
};

// GLOBAL: LEGOINDY 0x009cb780
extern CNuConsole g_nuConsole;

struct NUVEC4 {
    f32 x, y, z, w;
    void SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw);

    void Set(const NUVEC4 &v) {
        NuVec4Copy(&x, (f32 *)&v.x);
    }
};

// Leaves w unwritten, and Set copies that word too.
// Not paired with a LIJ1 address: the functions here need it.
static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    NuVecScaleInline(&result.x, (f32 *)&v.x, scale);
    return result;
}

// FUNCTION: LEGOINDY 0x005224e0
void NUVEC4::SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw) {
    x = nx;
    y = ny;
    z = nz;
    w = nw;
}

struct Unk_00522550_s {
    Unk_00522550_s *Get();
};

struct Vec4Copy_522500 {
    float x, y, z, w;
    Vec4Copy_522500 *Assign(const Vec4Copy_522500 *o);
};

// FUNCTION: LEGOINDY 0x00522500
Vec4Copy_522500 *Vec4Copy_522500::Assign(const Vec4Copy_522500 *o) {
    x = o->x;
    y = o->y;
    z = o->z;
    w = o->w;
    return this;
}

struct __declspec(align(16)) VuVec_522520 {
    f32 x, y, z, w;
    VuVec_522520 operator*(f32 s) const;
};

// FUNCTION: LEGOINDY 0x00522520
VuVec_522520 VuVec_522520::operator*(f32 s) const {
    VuVec_522520 r;
    r.x = x * s;
    r.y = y * s;
    r.z = z * s;
    return r;
}

// FUNCTION: LEGOINDY 0x00522550
Unk_00522550_s *Unk_00522550_s::Get() {
    return this;
}

struct Unk_00522560_s {
    f32 m[16];
    Unk_00522560_s *Set(f32 *src);
};

// FUNCTION: LEGOINDY 0x00522560
Unk_00522560_s *Unk_00522560_s::Set(f32 *src) {
    NuMtxCopyInline(m, src);
    return this;
}

struct Unk_00522570_s {
    void Transform(nuvec_s *out, numtx_s *m);
};

// FUNCTION: LEGOINDY 0x00522570
void Unk_00522570_s::Transform(nuvec_s *out, numtx_s *m) {
    NuVecMtxTransform(out, (nuvec_s *)this, m);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOINDY 0x00522590
i32 PC_WINDOW_OPTIONS::GetDeviceWidth() {
    return device_width;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOINDY 0x005225a0
i32 PC_WINDOW_OPTIONS::GetDeviceHeight() {
    return device_height;
}

struct Unk_005225b0_s {
    u8 unk_00[0x424];
    i32 value; // 0x424
    i32 Get();
};

// FUNCTION: LEGOINDY 0x005225b0
i32 Unk_005225b0_s::Get() {
    return value;
}

struct Unk_005225c0_s {
    u8 unk_00[0x428];
    u8 value; // 0x428
    u8 Get();
};

// FUNCTION: LEGOINDY 0x005225c0
u8 Unk_005225c0_s::Get() {
    return value;
}

struct Unk_005225d0_s {
    u8 unk_00[0x42c];
    i32 value; // 0x42c
    i32 Get();
};

// FUNCTION: LEGOINDY 0x005225d0
i32 Unk_005225d0_s::Get() {
    return value;
}

struct Unk_lb1x0052a020_s {
    u8 unk_00[0x43c];
    i32 value; // 0x43c
    i32 Get();
};

struct Unk_00522630_s {
    u8 unk_00[0x45c];
    i32 value; // 0x45c
    i32 Get();
};

// FUNCTION: LEGOINDY 0x005225f0
u8 PC_WINDOW_OPTIONS::GetUnknown455() {
    return unknown_455;
}

// FUNCTION: LEGOINDY 0x00522630
i32 Unk_00522630_s::Get() {
    return value;
}

struct Unk_lb1x0052a080_s {
    u8 unk_00[0x460];
    i32 value; // 0x460
    i32 Get();
};

struct Unk_00522650_s {
    u8 unk_00[0x468];
    i32 value; // 0x468
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00522650
i32 Unk_00522650_s::Get() {
    return value;
}

struct Unk_lb1x0052a0a0_s {
    u8 unk_00[0x46c];
    i32 value; // 0x46c
    i32 Get();
};

struct Unk_00522680_s {
    u8 unk_00[0x471];
    u8 value; // 0x471
    u8 Get();
};

// FUNCTION: LEGOINDY 0x00522680
u8 Unk_00522680_s::Get() {
    return value;
}

struct Unk_00522690_s {
    u8 unk_00[0x473];
    u8 value; // 0x473
    u8 Get();
};

// FUNCTION: LEGOINDY 0x00522690
u8 Unk_00522690_s::Get() {
    return value;
}

struct Unk_lb1x0052a0d0_s {
    u8 unk_00[0x475];
    u8 value; // 0x475
    u8 Get();
};

struct Unk_lb1x0052a0e0_s {
    u8 unk_00[0x477];
    u8 value; // 0x477
    u8 Get();
};

struct Unk_lb1x0052a0f0_s {
    u8 unk_00[0x479];
    u8 value; // 0x479
    u8 Get();
};

struct Unk_lb1x0052a100_s {
    u8 unk_00[0x47a];
    u8 value; // 0x47a
    u8 Get();
};

struct Unk_lb1x0052a110_s {
    u8 unk_00[0x488];
    u8 value; // 0x488
    u8 Get();
};

struct Unk_lb1x0052a120_s {
    u8 unk_00[0x48c];
    i32 value; // 0x48c
    i32 Get();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOINDY 0x005226b0
void PC_WINDOW_OPTIONS::SetDeviceWidth(i32 value) {
    device_width = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOINDY 0x005226c0
void PC_WINDOW_OPTIONS::SetDeviceHeight(i32 value) {
    device_height = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOINDY 0x005226d0
void PC_WINDOW_OPTIONS::SetRefresh(i32 value) {
    refresh_rate = value;
}

struct Unk_005226e0_s {
    u8 unk_00[0x428];
    u8 value; // 0x428
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x005226e0
void Unk_005226e0_s::Set(u8 v) {
    value = v;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOINDY 0x005226f0
void PC_WINDOW_OPTIONS::SetMultisample(i32 value) {
    multisample = value;
}

struct Unk_lb1x0052a180_s {
    u8 unk_00[0x43c];
    i32 value; // 0x43c
    void Set(i32 v);
};

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h
struct PC_EFFECT_SURFACE {                                                                             // size 0x1c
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
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
    void Attach(struct GRAPHICS_RENDER_TEXTURE *, i32, bool);
    static void ReleaseResources();
    static void RestoreResources();
    struct GRAPHICS_RENDER_TEXTURE *GetTexture();
    u16 GetLevel();
    u32 GetFace();
    u16 GetWidth();
    u16 GetHeight();
    void CopyFrom(PC_EFFECT_SURFACE *source);
#endif
};

struct Unk_lb1x0052a1c0_s {
    u8 unk_00[0x468];
    i32 value; // 0x468
    void Set(i32 v);
};

struct Unk_lb1x0052a1d0_s {
    u8 unk_00[0x470];
    u8 value; // 0x470
    void Set(u8 v);
};

struct Unk_00522770_s {
    u8 unk_00[0x471];
    u8 value; // 0x471
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x00522770
void Unk_00522770_s::Set(u8 v) {
    value = v;
}

struct Unk_00522780_s {
    u8 unk_00[0x473];
    u8 value; // 0x473
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x00522780
void Unk_00522780_s::Set(u8 v) {
    value = v;
}

struct Unk_lb1x0052a200_s {
    u8 unk_00[0x475];
    u8 value; // 0x475
    void Set(u8 v);
};

struct Unk_lb1x0052a210_s {
    u8 unk_00[0x477];
    u8 value; // 0x477
    void Set(u8 v);
};

struct Unk_lb1x0052a220_s {
    u8 unk_00[0x479];
    u8 value; // 0x479
    void Set(u8 v);
};

struct Unk_00522790_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00522790
i32 Unk_00522790_s::Get() {
    return value == 0;
}

struct Unk_005227d0_s {
    u8 unk_00[0x66c];
    u8 value; // 0x66c
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x005227d0
void Unk_005227d0_s::Set(u8 v) {
    value = v;
}

struct PCSettingsView3 {
    void SetV(i32 v);
    void FUN_0051ca30();
};

// GLOBAL: LEGOINDY 0x009203b0
extern PCSettingsView3 g_PCSettings;
// GLOBAL: LEGOINDY 0x009207e0
extern i32 g_unk009207e0;
// GLOBAL: LEGOINDY 0x00ae05a8
extern i32 g_unkae05a8;

// FUNCTION: LEGOINDY 0x005227e0
void CD3DCore::ApplyAspectMode(i32 mode) {
    g_PCSettings.SetV(mode);
    g_PCSettings.FUN_0051ca30();
    i32 v = g_unk009207e0;
    if (v == 3) {
        v = nominal_aspect2;
    }
    g_unkae05a8 = v;
}

struct Unk_00522820_s {
    u8 unk_00[0x674];
    u16 value; // 0x674
    void Set(u16 v);
};

// FUNCTION: LEGOINDY 0x00522820
void Unk_00522820_s::Set(u16 v) {
    value = v;
}

struct Unk_00522830_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00522830
i32 Unk_00522830_s::Get() {
    return value;
}

struct Unk_lb1x0052a2e0_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_00522840_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00522840
i32 Unk_00522840_s::Get() {
    return value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x00522850
u16 PC_EFFECT_SURFACE::GetWidth() {
    return width;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x00522860
u16 PC_EFFECT_SURFACE::GetHeight() {
    return height;
}

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

// FUNCTION: LEGOINDY 0x00522870
i32 FUN_00522870() {
    return g_unk009cc4c4;
}

// FUNCTION: LEGOINDY 0x00522880
void FUN_00522880() {
}

// The whole CD3DCore layout as its constructor writes it.
struct CD3DCoreInit {
    u32 f0;
    u32 d3d;               // 0x004
    u32 device;            // 0x008
    i32 adapter;           // 0x00c
    u8 caps[0x130];        // 0x010
    u8 parameters[0x38];   // 0x140
    D3DVIEWPORT9 viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;
    u8 identifier[0x44c]; // 0x1ac
    u32 device_type;      // 0x5f8
    u32 creation_flags;   // 0x5fc
    u8 f600;
    u32 present_result;          // 0x604
    D3DDISPLAYMODE desktop_mode; // 0x608
    u32 mode_count;              // 0x618
    void *modes;                 // 0x61c
    u32 current_mode;            // 0x620
    u32 aspect_mode;             // 0x624
    f32 aspect;                  // 0x628
    u32 aspect_mode2;            // 0x62c
    f32 aspect2;                 // 0x630
    u8 f634;
    u32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    u32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    u32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    u32 f744;
    u32 f748;
    u32 f74c;
    u8 f750;
    u8 f751;

    CD3DCoreInit();
};

// FUNCTION: LEGOINDY 0x00522890
CD3DCoreInit::CD3DCoreInit() {
    aspect = 1.3333334f;
    aspect2 = 1.3333334f;
    d3d = 0;
    device = 0;
    adapter = -1;
    f1a8 = 0;
    device_type = 1;
    creation_flags = 0;
    f600 = 0;
    present_result = 0;
    mode_count = 0;
    modes = 0;
    current_mode = 0;
    aspect_mode = 0;
    aspect_mode2 = 0;
    f634 = 0;
    multisample_index = 0;
    multisample_tested = 0;
    f65c = 0;
    f660 = 0;
    requested_windowed = 1;
    next_mode = 0;
    next_vsync = 0;
    next_multisample = 0;
    requested_target_count = 1;
    buffers[0] = 0;
    buffers[1] = 0;
    buffers[2] = 0;
    buffers[3] = 0;
    buffers[4] = 0;
    buffers[5] = 0;
    buffers[6] = 0;
    buffers[7] = 0;
    buffers[8] = 0;
    buffers[9] = 0;
    buffers[10] = 0;
    buffers[11] = 0;
    grid_rows = 1;
    grid_columns = 1;
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    counts[4] = 0;
    counts[5] = 0;
    counts[6] = 0;
    counts[7] = 0;
    counts[8] = 0;
    counts[9] = 0;
    target_count = 1;
    surfaces[0] = 0;
    surfaces[1] = 0;
    surfaces[2] = 0;
    surfaces[3] = 0;
    f744 = 0;
    f748 = 0;
    f74c = 0;
    f750 = 1;
    f751 = 0;
    memset(identifier, 0, sizeof(identifier));
    memset(caps, 0, sizeof(caps));
    memset(parameters, 0, sizeof(parameters));
    memset(&viewport, 0, sizeof(viewport));
    memset(&desktop_mode, 0, sizeof(desktop_mode));
    *(i32 *)(parameters + 0x20) = requested_windowed;
    for (i32 i = 1; i != 5; ++i) {
        quality[i] = -1;
    }
    quality[0] = 0;
    f658 = 0;
    for (i32 j = 0; j != 4; ++j) {
        textures[j] = 0;
        target_surfaces[j] = 0;
        target_kinds[j] = -1;
        target_cache[j] = 0;
    }
    f740 = -1;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the field the
// getter below reads is kept (full struct starts the CD3DCore globals).
typedef struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x638];               // 0x000
    i32 multisample_index;         // 0x638
    u8 multisample_enabled;        // 0x63c
    u8 pad3d[3];
    i32 multisample_quality[5]; // 0x640

    u32 GetMultisampleType();
    bool SupportsMultisample(i32 type);
} PC_DEVICE_BACKEND;

// GLOBAL: LEGOINDY 0x00922730
extern u32 PCGraphicsMultisampleTypes[5];

typedef struct GRAPHICS_DISPLAY_MODE { // size 0x10
    u32 width;                         // 0x0
    u32 height;                        // 0x4
    u32 refresh_rate;                  // 0x8
    i32 format;                        // 0xc
} GRAPHICS_DISPLAY_MODE;

// FUNCTION: LEGOINDY 0x00522ad0
i32 PCGraphicsModeCompare(const void *left_ptr, const void *right_ptr) {
    const GRAPHICS_DISPLAY_MODE *left = static_cast<const GRAPHICS_DISPLAY_MODE *>(left_ptr);
    const GRAPHICS_DISPLAY_MODE *right = static_cast<const GRAPHICS_DISPLAY_MODE *>(right_ptr);
    if (left->width == 0 && left->height == 0 && left->refresh_rate == 0) {
        return 1;
    }
    if (right->width == 0 && right->height == 0 && right->refresh_rate == 0) {
        return -1;
    }
    if (left->width < right->width) {
        return -1;
    }
    if (left->width > right->width) {
        return 1;
    }
    if (left->height < right->height) {
        return -1;
    }
    if (left->height > right->height) {
        return 1;
    }
    if (left->refresh_rate < right->refresh_rate) {
        return -1;
    }
    return left->refresh_rate > right->refresh_rate;
}

// FUNCTION: LEGOINDY 0x00522b30
i32 CD3DCore::FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const {
    u32 closest_width = 10000;
    u32 closest_height = 10000;
    u32 closest_refresh = 10000;
    u32 selected = 0;
    for (u32 i = 0; i != mode_count; ++i) {
        if (abs((i32)(modes[i].Width - width)) <= abs((i32)(closest_width - width))) {
            selected = i;
            closest_width = modes[i].Width;
        }
    }
    for (u32 i = 0; i != mode_count; ++i) {
        if (modes[i].Width == closest_width && abs((i32)(modes[i].Height - height)) <= abs((i32)(closest_height - height))) {
            selected = i;
            closest_height = modes[i].Height;
        }
    }
    if (depth != 0) {
        for (u32 i = 0; i != mode_count; ++i) {
            if (modes[i].Width == closest_width && modes[i].Height == closest_height &&
                abs((i32)(modes[i].RefreshRate - depth)) <= abs((i32)(closest_refresh - depth))) {
                selected = i;
                closest_refresh = modes[i].RefreshRate;
            }
        }
    }
    if (requested_windowed != 0) {
        if (modes[selected].Width != width) {
            modes[selected].Width = width;
        }
        if (modes[selected].Height != height) {
            modes[selected].Height = height;
        }
    }
    return selected;
}

// FUNCTION: LEGOINDY 0x00522d90
void CD3DCore::FUN_00522d90(i32 mode) {
    if (mode >= mode_count) {
        mode = current_mode;
    }
    next_mode = mode;
}

// FUNCTION: LEGOINDY 0x00522db0
void CD3DCore::FUN_00522db0() {
    u32 original = next_mode;
    i32 index = (i32)original;
    i32 visited = 0;
    while (visited != mode_count && modes[index].Width == modes[original].Width && modes[index].Height == modes[original].Height) {
        ++index;
        if (index == mode_count) {
            index = 0;
        }
        ++visited;
    }
    i32 first = index;
    i32 selected = index;
    i32 reference = index;
    i32 closest = 1000;
    while (index < mode_count && modes[index].Width == modes[first].Width && modes[index].Height == modes[first].Height) {
        if (modes[index].RefreshRate == modes[original].RefreshRate) {
            next_mode = index;
            return;
        }
        i32 difference = abs((i32)(modes[index].RefreshRate - modes[reference].RefreshRate));
        if (difference < closest) {
            closest = difference;
            selected = index;
            reference = index;
        }
        ++index;
    }
    next_mode = selected;
}

// FUNCTION: LEGOINDY 0x00522ec0
void CD3DCore::FUN_00522ec0() {
    u32 original = next_mode;
    i32 index = (i32)original;
    i32 visited = 0;
    while (visited < mode_count && modes[index].Width == modes[original].Width && modes[index].Height == modes[original].Height) {
        --index;
        if (index < 0) {
            index = (i32)mode_count - 1;
        }
        ++visited;
    }
    i32 first = index;
    i32 selected = index;
    i32 reference = index;
    i32 closest = 1000;
    while (index >= 0 && modes[index].Width == modes[first].Width && modes[index].Height == modes[first].Height) {
        if (modes[index].RefreshRate == modes[original].RefreshRate) {
            next_mode = (u32)index;
            return;
        }
        i32 difference = abs((i32)(modes[index].RefreshRate - modes[reference].RefreshRate));
        if (difference < closest) {
            closest = difference;
            selected = index;
            reference = index;
        }
        --index;
    }
    next_mode = (u32)selected;
}

// FUNCTION: LEGOINDY 0x00522fd0
void CD3DCore::FUN_00522fd0() {
    u32 original = next_mode;
    i32 index = (i32)original;
    for (i32 visited = 0; visited < mode_count; ++visited) {
        if (modes[index].Width == modes[original].Width && modes[index].Height == modes[original].Height &&
            modes[index].RefreshRate != modes[original].RefreshRate) {
            next_mode = index;
            return;
        }
        ++index;
        if (index >= mode_count) {
            index = 0;
        }
    }
}

// FUNCTION: LEGOINDY 0x00523040
void CD3DCore::FUN_00523040() {
    u32 original = next_mode;
    i32 index = (i32)original;
    for (i32 visited = 0; visited < mode_count; ++visited) {
        if (modes[index].Width == modes[original].Width && modes[index].Height == modes[original].Height &&
            modes[index].RefreshRate != modes[original].RefreshRate) {
            next_mode = index;
            return;
        }
        --index;
        if (index < 0) {
            index = mode_count - 1;
        }
    }
}

// FUNCTION: LEGOINDY 0x005230b0
void CD3DCore::FUN_005230b0() {
    char *p = (char *)this;
    *(u8 *)(p + 0x664) = *(i32 *)(p + 0x160) == 1;
    *(i32 *)(p + 0x668) = *(i32 *)(p + 0x620);
    *(u8 *)(p + 0x66c) = *(u8 *)(p + 0x634);
    *(i32 *)(p + 0x670) = *(i32 *)(p + 0x638);
}

// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOINDY 0x005230f0
u32 PC_DEVICE_BACKEND::GetMultisampleType() {
    return PCGraphicsMultisampleTypes[multisample_index];
}

struct Unk_00523100_s {
    u8 pad000[0x100];
    u16 f100; // 0x100
    u8 pad102[0x638 - 0x102];
    i32 f638; // 0x638
    u16 Unk_00523100();
};

// FUNCTION: LEGOINDY 0x00523100
u16 Unk_00523100_s::Unk_00523100() {
    if (f638 == 0 && g_unk009cc4c4 >= 2) {
        return f100;
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x005227a0
bool PC_DEVICE_BACKEND::SupportsMultisample(i32 type) {
    return multisample_enabled && multisample_quality[type] != -1;
}

// GLOBAL: LEGOINDY 0x00920824
extern u8 g_unk00920824;
// GLOBAL: LEGOINDY 0x00920825
extern u8 g_unk00920825;

// FUNCTION: LEGOINDY 0x00523120
void CD3DCore::FUN_00523120() {
    struct V {
        u8 p0[4];
        IDirect3D9 *d3d;
        u8 p8[0x1a8 - 8];
        u32 adapter;
        u8 p1ac[0x5d4 - 0x1ac];
        u32 vendor;
        u8 p5d8[0x5f8 - 0x5d8];
        u32 devtype;
        u8 p5fc[0x638 - 0x5fc];
        i32 f638;
        u8 p63c[0x744 - 0x63c];
        u32 f744;
        u32 f748;
        u32 f74c;
        u8 f750;
        u8 f751;
    };

    V *v = (V *)this;
    v->f744 = 0;
    v->f748 = 0x15;
    v->f74c = 0x4b;
    v->f750 = 1;
    v->f751 = 0;
    if (v->f638 == 0 && g_unk00920824 && g_unk00920825) {
        if (v->vendor == 0x10de) {
            u32 fmts[2] = {0x5a544e49, 0x5a574152};
            for (u32 i = 0; i < 2; i++) {
                if (v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype, (D3DFORMAT)0x16, 2, (D3DRESOURCETYPE)3,
                                              (D3DFORMAT)fmts[i]) >= 0) {
                    v->f744 = fmts[i];
                    v->f74c = fmts[i];
                    v->f750 = 0;
                    v->f751 = (i == 0);
                    break;
                }
            }
            if (v->f750 == 0) {
                if (v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype, (D3DFORMAT)0x16, 1, (D3DRESOURCETYPE)3,
                                              (D3DFORMAT)0x4c4c554e) >= 0) {
                    v->f748 = 0x4c4c554e;
                    return;
                }
            } else {
                return;
            }
        } else if (v->vendor == 0x1002) {
            IDirect3D9 *d = v->d3d;
            u32 dt = v->devtype;
            v->f744 = 0;
            if (d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)dt, (D3DFORMAT)0x16, 2, (D3DRESOURCETYPE)3, (D3DFORMAT)0x34324644) < 0) {
                return;
            }
            v->f74c = 0x34324644;
            v->f750 = 0;
        } else {
            return;
        }
        i32 ok =
            v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype, (D3DFORMAT)0x16, 1, (D3DRESOURCETYPE)3, (D3DFORMAT)0x17) >= 0;
        v->f748 = ok ? 0x17 : 0x15;
    }
}

extern void NuEffectTexDestroy(void *p);

#define D3DC_REL(o)                                                                                                                        \
    if (*(IUnknown **)((char *)this + o) != 0) {                                                                                           \
        (*(IUnknown **)((char *)this + o))->Release();                                                                                     \
        *(IUnknown **)((char *)this + o) = 0;                                                                                              \
    }

// FUNCTION: LEGOINDY 0x005232c0
void CD3DCore::FUN_005232c0() {
    D3DC_REL(0x6e8);
    D3DC_REL(0x724);
    D3DC_REL(0x690);
    D3DC_REL(0x694);
    D3DC_REL(0x698);
    D3DC_REL(0x69c);
    D3DC_REL(0x6a0);
    D3DC_REL(0x6a4);
    D3DC_REL(0x6b0);
    D3DC_REL(0x6b4);
    D3DC_REL(0x6a8);
    D3DC_REL(0x6ac);
    D3DC_REL(0x6b8);
    for (int i = 0; i < 4; i++) {
        D3DC_REL(0x6fc + i * 4);
        NuEffectTexDestroy(*(void **)((char *)this + 0x6ec + i * 4));
        *(void **)((char *)this + 0x6ec + i * 4) = 0;
        *(int *)((char *)this + 0x730 + i * 4) = 0;
    }
    *(int *)((char *)this + 0x740) = -1;
    D3DC_REL(0x72c);
    NuEffectTexDestroy(*(void **)((char *)this + 0x728));
    *(void **)((char *)this + 0x728) = 0;
}

// FUNCTION: LEGOINDY 0x00523480
i32 CD3DCore::FUN_00523480() {
    return device->EndScene();
}

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl);

extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);

extern "C" void PCDeviceSetIndices(void *indices);

extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count);

struct D3DSurfaceHolder {
    u8 pad0[8];
    IDirect3DSurface9 *surface;
};

// FUNCTION: LEGOINDY 0x00523490
void CD3DCore::SetDepthSurfaceFrom(D3DSurfaceHolder *holder) {
    if (holder != 0 && holder->surface != 0) {
        if (depth_surface_740 != holder->surface) {
            device->SetDepthStencilSurface(holder->surface);
            depth_surface_740 = holder->surface;
        }
    } else if (depth_surface_740 != 0) {
        device->SetDepthStencilSurface(0);
        depth_surface_740 = 0;
    }
}

// FUNCTION: LEGOINDY 0x005234f0
i32 CD3DCore::FUN_005234f0() {
    if (depth_surface_72c != 0) {
        return device->SetDepthStencilSurface(depth_surface_72c);
    }
    return device->SetDepthStencilSurface(depth_surface_724);
}

// FUNCTION: LEGOINDY 0x00523520
i32 CD3DCore::FUN_00523520() {
    return device->SetDepthStencilSurface(depth_surface_724);
}
struct Unklb1x_6e5_270View;

// FUNCTION: LEGOINDY 0x00523540
void CD3DCore::FUN_00523540(char *target, D3DTEXTUREFILTERTYPE filter) {
    char *p = (char *)this;
    IDirect3DSurface9 *src = *(IDirect3DSurface9 **)(p + 0x6fc);
    if (*(i32 *)(p + 0x638) != 0 || src == 0) {
        src = *(IDirect3DSurface9 **)(p + 0x6e8);
    }
    device->StretchRect(src, 0, *(IDirect3DSurface9 **)(target + 8), 0, filter);
}

// FUNCTION: LEGOINDY 0x00523580
void CD3DCore::CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter) {
    device->StretchRect(*(IDirect3DSurface9 **)((char *)this + 0x6e8), 0, *(IDirect3DSurface9 **)(target + 8), 0, filter);
}

// FUNCTION: LEGOINDY 0x005235b0
void CD3DCore::FUN_005235b0() {
    u32 t = f6ec;
    f6ec = f6f4;
    f6f4 = t;
    t = f6fc;
    f6fc = f704;
    f704 = t;
}

extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start, u32 count);

void Unk_006c0e40(i32 *width, i32 *height);

// FUNCTION: LEGOINDY 0x005235f0
void CD3DCore::FUN_005235f0() {
    i32 width;
    i32 height;
    PCDeviceSetVertexDeclaration(position_uv_declaration);
    Unk_006c0e40(&width, &height);
    if (width == height) {
        u32 size = 0x800;
        i32 level = 0;
        do {
            if (size <= (u32)width) {
                break;
            }
            level++;
            size >>= 1;
        } while (level != 12);
        PCDeviceSetStreamSource(0, vb694, 0, 0x18);
        PCDeviceDrawPrimitive((D3DPRIMITIVETYPE)4, level * 3, 1);
    } else {
        PCDeviceSetStreamSource(0, vb690, 0, 0x18);
        PCDeviceDrawPrimitive((D3DPRIMITIVETYPE)4, 0, 1);
    }
}

// FUNCTION: LEGOINDY 0x00523690
void CD3DCore::DrawGrid() {
    PCDeviceSetVertexDeclaration(position_uv_declaration);
    PCDeviceSetStreamSource(0, grid_vertex_buffer, 0, 0x18);
    PCDeviceSetIndices(grid_index_buffer);
    PCDeviceDrawIndexedPrimitive(4, 0, 0, grid_vertex_count, 0, grid_triangle_count);
}

extern "C" void PCDeviceSetFVFPc(DWORD fvf);

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// FUNCTION: LEGOINDY 0x005236e0
void CD3DCore::FUN_005236e0(char flag) {
    PCDeviceSetFVFPc(2);
    if (flag) {
        PCDeviceSetRenderState(8, 2);
    }
    PCDeviceSetStreamSource(0, vb6a8, 0, 0xc);
    PCDeviceSetIndices(ib6ac);
    PCDeviceDrawIndexedPrimitive(4, 0, 0, f6d4, 0, f6d8);
    if (flag) {
        PCDeviceSetRenderState(8, 3);
    }
}

// FUNCTION: LEGOINDY 0x00523760
void CD3DCore::FUN_00523760(char flag) {
    PCDeviceSetFVFPc(2);
    if (flag) {
        PCDeviceSetRenderState(8, 2);
    }
    PCDeviceSetStreamSource(0, vb6b0, 0, 0xc);
    PCDeviceSetIndices(ib6b4);
    PCDeviceDrawIndexedPrimitive(4, 0, 0, f6dc, 0, f6e0);
    if (flag) {
        PCDeviceSetRenderState(8, 3);
    }
}

// FUNCTION: LEGOINDY 0x005237e0
void CD3DCore::FUN_005237e0(char flag) {
    PCDeviceSetFVFPc(2);
    if (flag) {
        PCDeviceSetRenderState(8, 2);
    }
    PCDeviceSetStreamSource(0, vb6a0, 0, 0xc);
    PCDeviceSetIndices(ib6a4);
    PCDeviceDrawIndexedPrimitive(4, 0, 0, f6cc, 0, f6d0);
    if (flag) {
        PCDeviceSetRenderState(8, 3);
    }
}
struct Unk_VtObj2;

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
struct Unk_VtObj;

i32 FUN_005295d0(Unk_VtObj *o);

// FUNCTION: LEGOINDY 0x00523860
void CD3DCore::FUN_00523860(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag) {
    f32 *lock;
    f32 *v;
    f32 half;
    f32 w;
    f32 r;
    __declspec(align(16)) f32 m[16];
    f64 t;
    f32 *p;
    i32 n;
    i32 ang;
    if (flag == 0) {
        half = (f32)(fov * 0.5);
        ang = (i32)(half * (f64)182.04445f);
        t = NuSinApprox(ang) * depth;
        half = (f32)(t / NuSinApprox(ang + 0x4000));
        w = half * width;
        r = farDepth / depth;
        lock = 0;
        FUN_005295a0(0, 0, (i32)&lock, 0x2000, *(Unk_VtObj2 **)((u8 *)this + 0x6b8));
        v = lock;
        ((NUVEC4 *)v)[0].SetXYZW(-w, -half, depth, 1.0f);
        ((NUVEC4 *)v)[1].SetXYZW(-w, half, depth, 1.0f);
        ((NUVEC4 *)v)[2].SetXYZW(w, half, depth, 1.0f);
        ((NUVEC4 *)v)[3].SetXYZW(w, -half, depth, 1.0f);
        NUVEC4 far_0 = r * ((NUVEC4 *)v)[0];
        ((NUVEC4 *)v)[4].Set(far_0);
        NUVEC4 far_1 = r * ((NUVEC4 *)v)[1];
        ((NUVEC4 *)v)[5].Set(far_1);
        NUVEC4 far_2 = r * ((NUVEC4 *)v)[2];
        ((NUVEC4 *)v)[6].Set(far_2);
        NUVEC4 far_3 = r * ((NUVEC4 *)v)[3];
        ((NUVEC4 *)v)[7].Set(far_3);
        p = v;
        n = 8;
        do {
            p[3] = 1.0f;
            m[0] = mtx[0];
            m[1] = mtx[1];
            m[2] = mtx[2];
            m[3] = mtx[3];
            m[4] = mtx[4];
            m[5] = mtx[5];
            m[6] = mtx[6];
            m[7] = mtx[7];
            m[8] = mtx[8];
            m[9] = mtx[9];
            m[10] = mtx[10];
            m[11] = mtx[11];
            m[12] = mtx[12];
            m[13] = mtx[13];
            m[14] = mtx[14];
            m[15] = mtx[15];
            NuVecMtxTransformInline(p, p, m);
            p += 4;
            n--;
        } while (n != 0);
        FUN_005295d0(*(Unk_VtObj **)((u8 *)this + 0x6b8));
    }
    PCDeviceSetFVFPc(0x4002);
    PCDeviceSetStreamSource(0, *(void **)((u8 *)this + 0x6b8), 0, 0x10);
    PCDeviceSetIndices(ib6ac);
    PCDeviceDrawIndexedPrimitive(4, 0, 0, 8, 0, 0xc);
}

// FUNCTION: LEGOINDY 0x00523b40
void CD3DCore::SetViewport(const D3DVIEWPORT9 *vp) {
    device->SetViewport(vp);
    viewport = *vp;
}

// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd0, g_unk029f3bd4;

void Unk_006f1b50(f32 a, f32 b);

void NuVpSetPosition(f32 x, f32 y);

void NuVpSetSize2(f32 width, f32 height);

void NuVpUpdate(void);

extern "C" void NuVpSubmit(const void *viewport);

// FUNCTION: LEGOINDY 0x00523ba0
void CD3DCore::FUN_00523ba0() {
    viewport.X = 0;
    viewport.Y = 0;
    viewport.Width = g_unk029f3bd0;
    viewport.Height = g_unk029f3bd4;
    viewport.MinZ = 0.0f;
    viewport.MaxZ = 1.0f;
    Unk_006f1b50(0.0f, 1.0f);
    f32 y = (f32)viewport.Y * 16.0;
    NuVpSetPosition((f32)viewport.X * 16.0, y);
    NuVpSetSize2(640.0f, 224.0f);
    NuVpUpdate();
    viewport.X = 0;
    viewport.Y = 0;
    viewport.Width = g_unk029f3bd0;
    viewport.Height = g_unk029f3bd4;
    viewport.MinZ = 0.0f;
    viewport.MaxZ = 1.0f;
    NuVpSubmit(&viewport);
}

struct Unklb1x_52b_8b0Settings {
    void SetFlag(bool v);
};

struct Unklb1x_52b_8b0View {
    u8 p0[0x638];
    i32 f638;
    u8 p63c[0x65c - 0x63c];
    u32 f65c;
    u32 f660;
    u8 p664[0x674 - 0x664];
    u16 f674;
    u8 p676[0x70c - 0x676];
    u32 list[14];
    u32 f744;
};

// GLOBAL: LEGOINDY 0x00920808
extern i32 g_shadowMethod;
// GLOBAL: LEGOINDY 0x00920814
extern i32 g_unk00920814;
// GLOBAL: LEGOINDY 0x00920825
extern u8 g_unk00920825;

// FUNCTION: LEGOINDY 0x00523ea0
i32 CD3DCore::FUN_00523ea0() {
    i32 r = 0;
    if (flags65c & 0x20) {
        r = 0x10;
    }
    return r;
}

// FUNCTION: LEGOINDY 0x00523ec0
i32 CD3DCore::FUN_00523ec0() {
    i32 r = 0;
    if (flags65c & 0x20) {
        r = 1;
    }
    return r;
}

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

// FUNCTION: LEGOINDY 0x00523ee0
void CD3DCore::FUN_00523ee0(char a, char b, i32 mode) {
    if (mode == 0 || *(u16 *)((u8 *)this + 0x71c) != 1) {
        u32 v = 0;
        if (a == 0) {
            v = 7;
        }
        if (b == 0) {
            v |= 8;
        }
        switch (mode) {
            case 0:
                PCDeviceSetRenderState(0xa8, v);
                break;
            case 1:
                PCDeviceSetRenderState(0xbe, v);
                break;
            case 3:
                PCDeviceSetRenderState(0xbf, v);
                break;
            case 4:
                PCDeviceSetRenderState(0xc0, v);
                break;
        }
    }
}

// FUNCTION: LEGOINDY 0x00523f70
void CD3DCore::FUN_00523f70(i32 index, IDirect3DSurface9 *surface) {
    u16 count;
    if (*(i32 *)((u8 *)this + 0x638) == 0 && g_unk009cc4c4 >= 2) {
        count = *(u16 *)((u8 *)this + 0x100);
    } else {
        count = 1;
    }
    if (index <= (i32)count - 1) {
        IDirect3DSurface9 **slots = (IDirect3DSurface9 **)((u8 *)this + 0x730);
        if (slots[index] != surface) {
            slots[index] = surface;
            device->SetRenderTarget(index, surface);
        }
    }
}

struct ID3DXBuffer : public IUnknown {
    virtual void *STDMETHODCALLTYPE GetBufferPointer() = 0;
    virtual DWORD STDMETHODCALLTYPE GetBufferSize() = 0;
};

struct CD3DCoreRes {
    char pad0[0x160];
    i32 f160;
    char pad9[0x618 - 0x164];
    i32 f618;
    char pad1[4];
    i32 f620;
    char pad2[0x62c - 0x624];
    i32 f62c;
    char pad3[0x634 - 0x630];
    u8 f634;
    char pad10[3];
    i32 f638;
    char pad11[0x664 - 0x63c];
    u8 f664;
    char pad4[3];
    i32 f668;
    u8 f66c;
    char pad5[3];
    i32 f670;
    u16 f674;
    u8 f676;
    char pad6;
    i32 f678;
    u8 f67c;
    char pad7[3];
    i32 f680;
    u16 f684;
    char pad8[2];
    i32 f688;
    char pad12[0x71c - 0x68c];
    u16 f71c;
    void BuildDeviceFromResolution(int);
    void FUN_005262a0();
    void SaveSettings();
};

// FUNCTION: LEGOINDY 0x005241e0
void CD3DCoreRes::SaveSettings() {
    f676 = f160 == 1;
    f678 = f620;
    f67c = f634;
    f680 = f638;
    f684 = f71c;
    f688 = g_unk009207e0;
}

// FUNCTION: LEGOINDY 0x00524230
i32 CD3DCore::HaveVideoChangesPending() {
    u8 *p = (u8 *)this;
    if (p[0x664] == (*(i32 *)(p + 0x160) == 1) && *(i32 *)(p + 0x668) == *(i32 *)(p + 0x620) && p[0x66c] == p[0x634] &&
        *(i32 *)(p + 0x670) == *(i32 *)(p + 0x638) && *(u16 *)(p + 0x674) == *(u16 *)(p + 0x71c)) {
        return 0;
    }
    return 1;
}

struct Unklb1x_52b_ec0Info {
    u32 ver;
    u32 drvVersion;
    u32 bldChangeListNum;
    char szBuildBranchString[64];
    char szAdapterString[64];
};

// FUNCTION: LEGOINDY 0x00524290
u8 Unk_00524290(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005242a0
void CD3DCore::PreInitialize() {
    d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (d3d == NULL) {
        g_nuConsole.ExitNow("Failed to initialize DirectX");
    }
    d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, (D3DCAPS9 *)caps);
    d3d->GetAdapterIdentifier(0, 0, (D3DADAPTER_IDENTIFIER9 *)identifier);
    d3d->GetAdapterDisplayMode(0, &desktop_mode);
    u32 width = desktop_mode.Width;
    u32 height = desktop_mode.Height;
    nominal_aspect = DetermineNominalAspectRatio(width, height);
    f32 ratio = (f32)width / (f32)height;
    nominal_aspect2 = nominal_aspect;
    aspect = ratio;
    aspect2 = ratio;
}

// FUNCTION: LEGOINDY 0x005243e0
void CD3DCore::SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth) {
    i32 mode = FindNearestMode(width, height, depth);
    if (mode >= mode_count) {
        mode = current_mode;
    }
    next_mode = mode;
}

// 0: 4:3, 1: 16:9, 2: 16:10, whichever the desktop is closest to.
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOINDY 0x00522cc0
i32 CD3DCore::DetermineNominalAspectRatio(unsigned int width, unsigned int height) const {
    i32 result = 0;
    f32 ratio = (f32)width / (f32)height;
    f32 best = 1000.0f;
    f32 diff;
    diff = ratio - 1.3333334f;
    diff = (f32)fabs((f64)diff);
    if (diff < best) {
        best = diff;
        result = 0;
    }
    diff = ratio - 1.7777778f;
    diff = (f32)fabs((f64)diff);
    if (diff < best) {
        best = diff;
        result = 1;
    }
    diff = ratio - 1.6f;
    diff = (f32)fabs((f64)diff);
    if (diff < best) {
        best = diff;
        result = 2;
    }
    return result;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_d3dCore(f32 *v, f32 a, i32 i) {
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Copy(v + 4, v);
    NuVec4Set(v, a, a, a, a);
    NuVecScaleInline(v + 8, v, a);
}

struct CD3DCoreStretch2 {
    char pad0[8];
    IDirect3DDevice9 *dev;
    char pad1[0x638 - 0xc];
    i32 f638;
    char pad2[0x6e8 - 0x63c];
    IDirect3DSurface9 *src;
    char pad3[0x6fc - 0x6ec];
    IDirect3DSurface9 *src2;
    void FUN_00525400(struct GRAPHICS_RENDER_TEXTURE *texture);
};

i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture);

i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture);
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd0, g_unk029f3bd4;
// GLOBAL: LEGOINDY 0x0093b104
extern i32 g_unk93b100, g_unk93b104;
struct Unk_VtObj;
struct Unk_VtObj2;

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

i32 FUN_005295d0(Unk_VtObj *o);

struct Unk524420Vec3 {
    f32 x, y, z;
};

struct Unk524420Vec4 {
    Unk524420Vec3 v;
    f32 w;
};

#define D3DC_RELP(r)                                                                                                                       \
    if (*(r) != 0) {                                                                                                                       \
        (*(r))->Release();                                                                                                                 \
        *(r) = 0;                                                                                                                          \
    }

// FUNCTION: LEGOINDY 0x00525210
void CD3DCore::FUN_00525210() {
    FUN_00524420();
}

// FUNCTION: LEGOINDY 0x00525220
void CD3DCore::FUN_00525220() {
    u8 *p = (u8 *)this;
    FUN_00523f70(0, *(IDirect3DSurface9 **)(p + 0x6e8));
    *(IDirect3DSurface9 **)(p + 0x720) = *(IDirect3DSurface9 **)(p + 0x6e8);
    for (i32 i = 1; i != 4; i++) {
        u16 count;
        if (*(i32 *)(p + 0x638) == 0 && g_unk009cc4c4 >= 2) {
            count = *(u16 *)(p + 0x100);
        } else {
            count = 1;
        }
        IDirect3DSurface9 **slot = (IDirect3DSurface9 **)(p + 0x730) + i;
        if (i <= (i32)count - 1 && *slot) {
            *slot = 0;
            device->SetRenderTarget(i, 0);
        }
    }
    if (depth_surface_72c && *(i32 *)(p + 0x638) == 0) {
        device->SetDepthStencilSurface(depth_surface_72c);
    } else {
        device->SetDepthStencilSurface(depth_surface_724);
    }
    i32 w = *(i32 *)(p + 0x140);
    g_unk029f3bd0 = w;
    i32 h = *(i32 *)(p + 0x144);
    g_unk93b100 = w / 2;
    g_unk029f3bd4 = h;
    g_unk93b104 = h / 2;
    FUN_00523ba0();
}

struct RtView {
    Unklb1x_6e5_270View *p0;
    u8 pad4[4];
    IDirect3DSurface9 *surface;
    u8 padc[8];
    u16 w;
    u16 h;
};

// FUNCTION: LEGOINDY 0x00525400
void CD3DCoreStretch2::FUN_00525400(struct GRAPHICS_RENDER_TEXTURE *texture) {
    PC_EFFECT_SURFACE surf;
    surf.Attach(texture, 0, 0);
    bool diff;
    if (PCGraphicsEffectTextureWidth(texture) == g_unk029f3bd0 && PCGraphicsEffectTextureHeight(texture) == g_unk029f3bd4) {
        diff = false;
    } else {
        diff = true;
    }
    IDirect3DSurface9 *s = src2;
    if (f638 != 0 || s == 0) {
        s = src;
    }
    dev->StretchRect(s, NULL, (IDirect3DSurface9 *)surf.surface, NULL, (D3DTEXTUREFILTERTYPE)((diff != 0) + 1));
}

struct CD3DCorePresent {
    i32 f0;
    char pad4[4];
    IDirect3DDevice9 *dev;
    char pad1[0x604 - 0xc];
    i32 f604;
    char pad2[0x730 - 0x608];
    i32 f730, f734, f738, f73c, f740;
    void BuildDeviceFromResolution(int);
    void FUN_00526200(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

// GLOBAL: LEGOINDY 0x00920808
extern i32 g_shadowMethod;
// GLOBAL: LEGOINDY 0x00920814
extern i32 g_unk00920814;
// GLOBAL: LEGOINDY 0x009207bc
extern i32 g_unk009207bc;
// GLOBAL: LEGOINDY 0x009207c0
extern i32 g_unk009207c0;
// GLOBAL: LEGOINDY 0x009207d4
extern u32 g_unk009207d4;
// GLOBAL: LEGOINDY 0x009207d8
extern u8 g_unk009207d8;
// GLOBAL: LEGOINDY 0x009207dc
extern i32 g_unk009207dc;

// CD3DCore as BuildDeviceFromResolution uses it.
struct CD3DCoreBuildView {
    i32 f0;
    IDirect3D9 *d3d;            // 0x004
    IDirect3DDevice9 *device;   // 0x008
    u32 thread_id;              // 0x00c
    D3DCAPS9 caps;              // 0x010
    D3DPRESENT_PARAMETERS pp;   // 0x140
    D3DVIEWPORT9 viewport;      // 0x178
    D3DVIEWPORT9 full_viewport; // 0x190
    u32 adapter;                // 0x1a8
    u8 identifier[0x428];       // 0x1ac
    u32 vendor_id;              // 0x5d4
    u32 device_id;              // 0x5d8
    u8 pad5dc[0x5f8 - 0x5dc];
    D3DDEVTYPE device_type; // 0x5f8
    u32 creation_flags;     // 0x5fc
    u8 force_software;      // 0x600
    u8 pad601[3];
    HRESULT present_result;      // 0x604
    D3DDISPLAYMODE desktop_mode; // 0x608
    u32 mode_count;              // 0x618
    D3DDISPLAYMODE *modes;       // 0x61c
    i32 current_mode;            // 0x620
    i32 nominal_aspect;          // 0x624
    f32 aspect;                  // 0x628
    i32 nominal_aspect2;         // 0x62c
    f32 aspect2;                 // 0x630
    u8 vsync;                    // 0x634
    u8 pad635[3];
    i32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    u8 pad63d[3];
    i32 quality[5]; // 0x640
    u8 pad654[4];
    i32 render_target_flags; // 0x658
    u8 pad65c[0x664 - 0x65c];
    u8 requested_windowed; // 0x664
    u8 pad665[3];
    i32 next_mode; // 0x668
    u8 next_vsync; // 0x66c
    u8 pad66d[3];
    i32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 saved_windowed;          // 0x676
    u8 pad677;
    i32 saved_mode;         // 0x678
    u8 saved_vsync;         // 0x67c
    u8 pad67d[3];           //
    i32 saved_multisample;  // 0x680
    u16 saved_target_count; // 0x684
    u8 pad686[2];
    i32 saved_aspect; // 0x688
    u8 pad68c[0x71c - 0x68c];
    u16 target_count; // 0x71c
    u8 pad71e[0x730 - 0x71e];
    u32 target_cache[4]; // 0x730
    i32 f740;            // 0x740
    i32 f744;            // 0x744
};

// FUNCTION: LEGOINDY 0x005255b0
void CD3DCore::FUN_005255b0() {
    FUN_00524360();
}

// FUNCTION: LEGOINDY 0x005261f0
void CD3DCore::FUN_005261f0() {
    FUN_00525ed0(1);
}

// FUNCTION: LEGOINDY 0x005262a0
void CD3DCoreRes::FUN_005262a0() {
    f664 = f676;
    if (f678 < f618) {
        f668 = f678;
    } else {
        f668 = f620;
    }
    f66c = f67c;
    f670 = f680;
    f674 = f684;
    g_PCSettings.SetV(f688);
    g_PCSettings.FUN_0051ca30();
    i32 v = g_unk009207e0;
    if (v == 3) {
        v = f62c;
    }
    g_unkae05a8 = v;
    BuildDeviceFromResolution(1);
}

extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl);
// GLOBAL: LEGOINDY 0x009226e0
extern D3DVERTEXELEMENT9 g_unk009226e0[];
// GLOBAL: LEGOINDY 0x00922710
extern D3DVERTEXELEMENT9 g_unk00922710[];

// FUNCTION: LEGOINDY 0x00526340
void CD3DCore::FUN_00526340() {
    u32 total = d3d->GetAdapterModeCount(0, D3DFMT_X8R8G8B8);
    D3DDISPLAYMODE *all_modes = new D3DDISPLAYMODE[total];
    f0 = 0;
    u32 minimum_width = 640;
    u32 minimum_height = 480;
    if (g_shadowMethod == 2 || g_unk00920814 == 2) {
        minimum_width = 800;
        minimum_height = 600;
    }

    mode_count = 0;
    for (u32 i = 0; i != total; ++i) {
        d3d->EnumAdapterModes(0, D3DFMT_X8R8G8B8, i, &all_modes[i]);
        if (all_modes[i].Width >= minimum_width && all_modes[i].Height >= minimum_height && all_modes[i].RefreshRate >= 60 &&
            all_modes[i].RefreshRate <= 120) {
            if (all_modes[i].Width >= 1600 && all_modes[i].RefreshRate > 85) {
                memset(&all_modes[i], 0, sizeof(D3DDISPLAYMODE));
            } else {
                ++mode_count;
            }
        } else {
            memset(&all_modes[i], 0, sizeof(D3DDISPLAYMODE));
        }
    }

    qsort(all_modes, total, sizeof(D3DDISPLAYMODE), PCGraphicsModeCompare);
    modes = new D3DDISPLAYMODE[mode_count];
    NuMemCpy(modes, all_modes, mode_count * sizeof(D3DDISPLAYMODE));
    delete all_modes;
    if (g_unk00920825 != 0 && g_unk009207dc != 6) {
        g_unk009207dc = 0;
    }
    i32 selected = FindNearestMode(g_unk009207bc, g_unk009207c0, g_unk009207d4);
    if (selected < mode_count) {
        next_mode = selected;
    } else {
        next_mode = current_mode;
    }
    next_vsync = g_unk009207d8;
    next_multisample = g_unk009207dc;
    BuildDeviceFromResolution(1);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_LIGHTING, 0);
    PCDeviceCreateVertexDeclaration(g_unk009226e0, &position_uv_declaration);
    PCDeviceCreateVertexDeclaration(g_unk00922710, &screen_uv_declaration);
}

i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture);

i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture);
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd0, g_unk029f3bd4;

struct CD3DCoreStretch {
    char pad0[8];
    IDirect3DDevice9 *dev;
    char pad1[0x6e8 - 0xc];
    IDirect3DSurface9 *src;
    void FUN_005254e0(struct GRAPHICS_RENDER_TEXTURE *texture);
};

// FUNCTION: LEGOINDY 0x005254e0
void CD3DCoreStretch::FUN_005254e0(struct GRAPHICS_RENDER_TEXTURE *texture) {
    PC_EFFECT_SURFACE surf;
    surf.Attach(texture, 0, 0);
    bool diff;
    if (PCGraphicsEffectTextureWidth(texture) == g_unk029f3bd0 && PCGraphicsEffectTextureHeight(texture) == g_unk029f3bd4) {
        diff = false;
    } else {
        diff = true;
    }
    dev->StretchRect(src, NULL, (IDirect3DSurface9 *)surf.surface, NULL, (D3DTEXTUREFILTERTYPE)((diff != 0) + 1));
}

struct Unk_lb1x0052e4c0_s {
    Unk_lb1x0052e4c0_s *Get();
};

struct Unk_lb1x0052e4d0_s {
    f32 x, y, z, w;
    Unk_lb1x0052e4d0_s(f32 x_, f32 y_, f32 z_, f32 w_);
};

// FUNCTION: LEGOINDY 0x005265b0
void Unk_005265b0(char *unused) {
}

void NuFileClose(int file);

// FUNCTION: LEGOINDY 0x005265f0
void CNuConsole::CloseOutputUnk005265f0() {
    if (active) {
        active = 0;
        if (output_enabled) {
            NuFileClose((int)output);
        }
    }
}
