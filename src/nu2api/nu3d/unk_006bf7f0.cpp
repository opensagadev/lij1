// nu2api/nu3d/unk_006bf7f0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nu3d_types.h"
struct nueffecttex_s;
// GLOBAL: LEGOINDY 0x029ddcf8
extern nueffecttex_s *g_unk029ddcf8; // the back buffer's effect texture

// A render-target attachment (unknown class) embedded in the PC filters.
struct NUATTACH_s {
    void Unk006bf0f0(nueffecttex_s *tex, i32 a, i32 b); // attach
    void Unk006bf090();                                 // release
};

struct NuPostFilterGen {
    virtual ~NuPostFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuMainFilterGen : NuPostFilterGen {
    virtual void destroyResources();
};

struct NuMainFilter : NuMainFilterGen {
    virtual void destroyResources();
};

struct NuDeferredFilterGen : NuPostFilterGen {
    virtual void destroyTextureResources();
};

struct NuDeferredFilter : NuDeferredFilterGen {
    virtual void destroyTextureResources();
};

struct NuSpeedBlurFilter : NuPostFilterGen {
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();

    NUATTACH_s attachment; // 0x0c
};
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
    void Reset();
    void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
    void CopyFrom(PC_EFFECT_SURFACE *source);
    static void ReleaseResources();
    static void RestoreResources();
};

// GLOBAL: LEGOINDY 0x009cbcd0
extern CD3DCoreGrabView g_d3dCoreGrab;
struct Unklb1x_6e4_dd0Tex;

extern void PCGraphicsResizeEffectTexture(Unklb1x_6e4_dd0Tex *texture, i32 width, i32 height, i32 levels);
// GLOBAL: LEGOINDY 0x00972dac
extern u32 g_unk00972dac;
// GLOBAL: LEGOINDY 0x00972db0
extern u32 g_unk00972db0;
// GLOBAL: LEGOINDY 0x029f3ab8
extern Unklb1x_6e4_dd0Tex *g_unk029f3ab8;
// GLOBAL: LEGOINDY 0x029ddcfc
extern nueffecttex_s *g_unk029ddcfc;

// FUNCTION: LEGOINDY 0x006beec0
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
    PCGraphicsResizeEffectTexture((Unklb1x_6e4_dd0Tex *)g_unk029ddcf8, g_unk00972dac, g_unk00972db0, -1);
    PCGraphicsResizeEffectTexture((Unklb1x_6e4_dd0Tex *)g_unk029ddcfc, width, height, -1);
}

// FUNCTION: LEGOINDY 0x006befb0
void FUN_006befb0() {
    g_d3dCoreGrab.FUN_005235f0();
}

// FUNCTION: LEGOINDY 0x006befc0
void FUN_006befc0() {
    g_d3dCoreGrab.FUN_00523690();
}

// FUNCTION: LEGOINDY 0x006befd0
void FUN_006befd0(char flag) {
    g_d3dCoreGrab.FUN_005236e0(flag);
}

// FUNCTION: LEGOINDY 0x006befe0
void FUN_006befe0(char flag) {
    g_d3dCoreGrab.FUN_005237e0(flag);
}

// FUNCTION: LEGOINDY 0x006beff0
void FUN_006beff0(i32 a, f32 x, f32 y, f32 z, f32 w, i32 b) {
    g_d3dCoreGrab.FUN_00523860(a, x, y, z, w, b);
}

void Unk_006babb0(...);

// FUNCTION: LEGOINDY 0x006bf030
void Unk_006bf030(void) {
    Unk_006babb0();
}

// FUNCTION: LEGOINDY 0x006bf040
void Unk_006bf040(void) {
    Unk_006babb0();
}

struct Unk006bf050Obj {
    char pad0[0x54];
    u8 flags[1]; // 0x54
    u8 Unk_006bf050(i32 i);
};

// FUNCTION: LEGOINDY 0x006bf050
u8 Unk006bf050Obj::Unk_006bf050(i32 i) {
    return flags[i];
}

// GLOBAL: LEGOINDY 0x00869174
extern char NuPostFilterGen_vtable[];

// FUNCTION: LEGOINDY 0x006bf060
void __fastcall Unk_006bf060(void **self) {
    *self = NuPostFilterGen_vtable;
}

// FUNCTION: LEGOINDY 0x006bf070
void NuMainFilter::destroyResources() {
    NuMainFilterGen::destroyResources();
}

// FUNCTION: LEGOINDY 0x006bf080
void __stdcall Unk_006bf080(int a, int b) {
}

extern void NuEffectTexDestroy(PC_EFFECT_TEXTURE *tex);

extern void FUN_006d7380();
// GLOBAL: LEGOINDY 0x029ddcfc
extern nueffecttex_s *g_unk029ddcfc;

// FUNCTION: LEGOINDY 0x006bef90
void FUN_006bef90() {
    FUN_006d7380();
    NuEffectTexDestroy((PC_EFFECT_TEXTURE *)g_unk029ddcf8);
    NuEffectTexDestroy((PC_EFFECT_TEXTURE *)g_unk029ddcfc);
}

// FUNCTION: LEGOINDY 0x006bf090
void PC_EFFECT_SURFACE::Reset() {
    if (texture != 0 && texture->surface != 0) {
        surface = 0;
    }
    if (surface != 0) {
        surface->methods->release(surface);
        surface = 0;
    }
    if (texture != 0 && owns_texture) {
        NuEffectTexDestroy(texture);
    }
    texture = 0;
    owns_texture = 0;
    level = 0;
    face = 0;
    height = width = 0;
}

extern "C" void PCDeviceStretchRect(PC_SURFACE_OBJ *src, const void *src_rect, PC_SURFACE_OBJ *dst, const void *dst_rect, i32 filter);

struct PC_LOCKED_RECT;
struct PC_D3D9_DEVICE;
struct GRAPHICS_RENDER_TEXTURE;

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
    virtual i32 __stdcall QueryInterface(const void *, void **) = 0;                // 0x00
    virtual u32 __stdcall AddRef() = 0;                                             // 0x04
    virtual u32 __stdcall Release() = 0;                                            // 0x08
    virtual i32 __stdcall GetDevice(struct PC_D3D9_DEVICE **) = 0;                  // 0x0c
    virtual i32 __stdcall SetPrivateData(const void *, const void *, u32, u32) = 0; // 0x10
    virtual i32 __stdcall GetPrivateData(const void *, void *, u32 *) = 0;          // 0x14
    virtual i32 __stdcall FreePrivateData(const void *) = 0;                        // 0x18
    virtual u32 __stdcall SetPriority(u32) = 0;                                     // 0x1c
    virtual u32 __stdcall GetPriority() = 0;                                        // 0x20
    virtual void __stdcall PreLoad() = 0;                                           // 0x24
    virtual i32 __stdcall GetType() = 0;                                            // 0x28
    virtual u32 __stdcall SetLOD(u32) = 0;                                          // 0x2c
    virtual u32 __stdcall GetLOD() = 0;                                             // 0x30
    virtual u32 __stdcall GetLevelCount() = 0;                                      // 0x34
    virtual i32 __stdcall SetAutoGenFilterType(i32) = 0;                            // 0x38
    virtual i32 __stdcall GetAutoGenFilterType() = 0;                               // 0x3c
    virtual void __stdcall GenerateMipSubLevels() = 0;                              // 0x40
    virtual i32 __stdcall GetLevelDesc(u32, PC_TEXTURE_LEVEL_DESC *) = 0;           // 0x44
    virtual i32 __stdcall GetSurfaceLevel(u32, PC_TEXTURE_RESOURCE **) = 0;         // 0x48
    virtual i32 __stdcall LockRect(u32, PC_LOCKED_RECT *, const void *, u32) = 0;   // 0x4c
    virtual i32 __stdcall UnlockRect(u32) = 0;                                      // 0x50
};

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

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bf0f0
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

// FUNCTION: LEGOINDY 0x006bf1a0
void PC_EFFECT_SURFACE::CopyFrom(PC_EFFECT_SURFACE *source) {
    bool resize = width != source->width || height != source->height;
    PCDeviceStretchRect(source->surface, 0, surface, 0, resize ? 2 : 0);
}

// FUNCTION: LEGOINDY 0x006bf1e0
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
// FUNCTION: LEGOINDY 0x006bf220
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

// GLOBAL: LEGOINDY 0x029ddd04
extern i32 g_unk029ddd04;
// GLOBAL: LEGOINDY 0x029ddd08
extern i32 g_unk029ddd08;
// GLOBAL: LEGOINDY 0x029f3ae4
extern i32 g_unk029f3ae4;

// FUNCTION: LEGOINDY 0x006bf2e0
void Unk_006bf2e0(bool flag) {
    if (flag) {
        g_unk029f3ae4 = g_unk029ddd08;
    } else {
        g_unk029f3ae4 = g_unk029ddd04;
    }
}

// FUNCTION: LEGOINDY 0x006bf300
void NuDeferredFilter::destroyTextureResources() {
    NuDeferredFilterGen::destroyTextureResources();
}

struct Unklb1x_6e4_dd0Tex {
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

void FUN_006bba50(Unklb1x_6e4_dd0Tex *t, i32 w, i32 h, i32 levels, i32 a, i32 b, i32 format);
// GLOBAL: LEGOINDY 0x009cc420
extern u8 g_unk009cc420;
// GLOBAL: LEGOINDY 0x00869688
extern i32 g_unk00869688;
// GLOBAL: LEGOINDY 0x029ddc94
extern i32 g_unk029ddc94;
// GLOBAL: LEGOINDY 0x0081e134
extern const f32 g_unk0081e134;

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void Unk6bf310ReleaseTex(Unklb1x_6e4_dd0Tex *t) {
    f32 m = t->fmt != 1 ? g_unk0081e134 : 1.0f;
    i32 sz = -(t->w * t->h) * 4;
    g_unk029ddc94 += (u32)(sz * m);
    if (t->f2c == -1 && t->a != 0) {
        t->a->methods->release(t->a);
        t->a = 0;
    }
    if (t->b != 0) {
        t->b->methods->release(t->b);
        t->b = 0;
    }
    FUN_006bba50(t, t->w, t->h, t->fc, t->f18, t->f1c, t->f14);
}

struct Unk6bf310Obj {
    char pad0[0xc];
    Unklb1x_6e4_dd0Tex *t0c;
    Unklb1x_6e4_dd0Tex *t10;
    char pad14[0xc];
    Unklb1x_6e4_dd0Tex *slot[8];
    void FUN_006bf310(i32, i32);
};

// FUNCTION: LEGOINDY 0x006bf310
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

// FUNCTION: LEGOINDY 0x006bf7a0
void __stdcall Unk_006bf7a0(int, int) {
}

// FUNCTION: LEGOINDY 0x006bf7e0
void __stdcall Unk_006bf7e0(int, int) {
}

#include <math.h>
#include <stdlib.h>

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

// FUNCTION: LEGOINDY 0x006bf7f0
void NuEdgeAAFilter::initTextureResources(i32 width, i32 height) {
    NuEdgeAAFilterGen::initTextureResources(width, height);
    attachment.Unk006bf0f0(g_unk029ddcf8, 0, 0);
}

// FUNCTION: LEGOINDY 0x006bf820
void NuEdgeAAFilter::destroyTextureResources() {
    NuEdgeAAFilterGen::destroyTextureResources();
    attachment.Unk006bf090();
}
