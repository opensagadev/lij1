// nu2api/nu3d/unk_006ca660.cpp: ported from lb1.
#include "lb1/nu2api/numath/nufloat.h"
#include <math.h>
#include <stdio.h>
#include <xmemory>
i32 g_unk00972da8 = 1;
u32 g_unk00972dac = 512;
u32 g_unk00972db0 = 512;

// 56-byte effect texture; layout unknown here.
struct nueffecttex_s {
    u8 pad[0x30];
};

static void PCGraphicsError(...) {
}

void PCGraphicsInitRenderTexture(nueffecttex_s *tex, i32 width, i32 height, i32 levels, i32 format, i32 a,
                                 i32 usage); // initialises the texture
extern u8 PCGraphicsRenderTextureActive[32]; // effect texture pool: used flags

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

#include "lb1/nu2api/nu3d/nugscn_unk.h"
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

typedef struct numtluvanim_s { // size 0x14
    u8 u_mode;
    u8 v_mode;
    u8 pad2[2];
    f32 u_amplitude;
    f32 v_amplitude;
    f32 u_frequency;
    f32 v_frequency;
} NUMTLUVANIM;

typedef struct numtlshader_s { // size 0x140, at material 0xb4
    i32 flags;                 // 0x00
    u32 tids[3];               // 0x04
    u8 pad10[0x14 - 0x10];
    u32 diffuse_colours[1]; // 0x14
    u8 pad18[0xa8 - 0x18];
    u8 texture_unit_count; // 0xa8
    u8 pada9[0x10c - 0xa9];
    i32 animation_ids[4];        // 0x10c
    f32 animation_offsets[4][2]; // 0x11c
    u32 vertex_format;           // 0x13c
} NUMTLSHADER;

// Bit names from saga-pc nu2api/nu3d/numtl.h.
typedef struct numtlattrib_s {
    union {
        struct {
            u32 alpha_mode : 4; // bit 0
            u32 filter_mode : 2;
            u32 mip_mode : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2; // bit 14
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 13;
        };

        u32 word;
    };

    u32 word2;
} NUMTLATTRIB;

typedef struct numtl_s { // size 0x2c4

    union {
        u16 flags;

        struct {
            i16 in_use : 1;
            i16 flag_02 : 1;
            i16 flag_04 : 1;
            i16 flag_08 : 1;
            i16 sort_layer : 8; // major display sort key
        };
    }; // 0x000

    u8 pad2[0x3c - 2];
    struct nudisplaylist_s *display_list; // 0x3c
    NUMTLATTRIB attribs;                  // 0x40
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r; // 0x54
    f32 diffuse_g; // 0x58
    f32 diffuse_b; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 opacity;       // 0x70
    i16 tex_id;        // 0x74
    i16 sort_priority; // 0x76
    u8 pad78[0x7b - 0x78];
    u8 disable_u; // 0x7b
    u8 disable_v; // 0x7c
    u8 pad7d[0x99 - 0x7d];
    u8 unk99; // 0x99
    u8 pad9a[0xb4 - 0x9a];
    NUMTLSHADER shader; // 0xb4
    u8 pad1f4[0x1f8 - 0x1f4];
    NUMTLUVANIM uv_animations[4]; // 0x1f8
    u8 pad248[0x2c0 - 0x248];
    u16 version; // 0x2c0, bumped by NuMtlUpdate
    u16 pad2c2;
} NUMTL;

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

struct Unklb1x006efb70Mtl;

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

extern i32 g_unk00973300;
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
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

extern u8 PCDeviceStateCacheEnabled;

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

extern i32 g_unk029dde88;
extern __declspec(align(16)) nuvec4_s NuDisplayHandlerTint;
void NuShaderManagerSetfv(i32 a, void *b);

// from lb1 nu2api/nu3d/pc/nutex_pc.cpp
static void PcDisplaySetTint(const NUVEC4 *tint) {
    *(NUVEC4 *)((u8 *)&NuDisplayHandlerTint) = *tint;
    NuShaderManagerSetfv(0x38, (NUVEC4 *)tint);
}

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
    PcDisplaySetTint((NUVEC4 *)g_unk00973684);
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

extern u8 g_unk00920825;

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

extern Unklb1x006efb70Mtl *g_unk029ddcd0;
extern nuvec4_s g_unk009732e0;
extern nuvec4_s g_unk009732f0;

void FUN_006c67c0(i32 *reversed) {
    g_unk029dde88 = *reversed;
    if (g_unk029ddcd0 != NULL) {
        switch ((g_unk029ddcd0->attribs >> 12) & 3) {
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

struct numtl_s;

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

typedef struct nuglobalrndrstate_s {
    u32 unknown_0000[2]; // 0x00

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

    u16 texture_slots;               // 0x1c
    i16 konst_id;                    // 0x1e
    i32 global_id;                   // 0x20
    i16 lights_id;                   // 0x24
    i16 lights_type;                 // 0x26
    i16 lights_specular_id;          // 0x28
    i16 lights_fx_id;                // 0x2a
    i16 camera_id;                   // 0x2c
    i16 fog_id;                      // 0x2e
    i16 vertex_groups_id;            // 0x30
    i16 reflection_id;               // 0x32
    void *light_packet_cache;        // 0x34
    NUVEC_6c6a20 ambient_intensity;  // 0x38
    NUVEC_6c6a20 light_direction[3]; // 0x44
    NUVEC_6c6a20 light_intensity[3]; // 0x68
    f32 global_specular;             // 0x8c
    NUMTX_6c6a20 specular_mtx;       // 0x90
    NUVEC_6c6a20 specular_colour;    // 0xd0
    NUVEC_6c6a20 specular_direction; // 0xdc
    void *lights_state_diffuse;      // 0xe8
    void *lights_state_specular;     // 0xec
    void *lights_state_fx;           // 0xf0
    i32 const_alpha_enabled;         // 0xf4
    f32 const_alpha;                 // 0xf8
    NUMTL *const_alpha_material;     // 0xfc
    i32 state_0100;                  // 0x100
    NUVEC_6c6a20 const_tint;         // 0x104
    void *camera_packet_cache;       // 0x110
    NUMTX_6c6a20 camera_matrix;      // 0x114
    f32 projection_0154;             // 0x154
    f32 projection_0158;             // 0x158
    f32 projection_m22;              // 0x15c
    f32 projection_0160;             // 0x160
    f32 projection_0164;             // 0x164
    u8 pad168[0x1f0 - 0x168];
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
                    f32 viewport_x;
                };

                f32 viewport[4];
            };
        };

        f32 viewport_268[4];
    }; // 0x27c

    f32 viewport_y;                // 0x280
    f32 viewport_width;            // 0x284
    f32 viewport_height;           // 0x288
    u32 reflection_state;          // 0x28c
    void *reflection_packet_cache; // 0x290
} NUGLOBALRNDRSTATE;

extern NUGLOBALRNDRSTATE render_state;

static void NuRndrStateSetFogEnabled(u32 enabled) {
    render_state.fog_state_word = enabled;
    ++render_state.global_id;
    ++render_state.fog_id;
    render_state.fog_packet_cache = NULL;
}

static void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour, f32 density) {
    render_state.fog_value_0170 = near_distance;
    render_state.fog_value_0174 = far_distance;
    render_state.fog_pointer_0178 = colour;
    render_state.fog_density = density;
    render_state.fog_packet_cache = NULL;
    ++render_state.global_id;
    ++render_state.fog_id;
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
extern "C" void NuMtlUpdate(NUMTL *mtl);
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

void Unk_006c6fe0(void) {
}

void Unk_006c6ff0(void) {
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

extern "C" void NudxFw_D3DBeginCriticalSection(void);

extern "C" void NudxFw_D3DEndCriticalSection(void);

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);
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

extern "C" void PCDeviceReleaseTexture(void *texture);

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

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct DWA_WEIGHT_BLOCK { // size 0x208
    u32 unknown_00[2];            // 0x000
    f32 values[128];              // 0x008
} DWA_WEIGHT_BLOCK;

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *, struct numtx_s *, i32, i16 *, struct numtx_s *, DWA_WEIGHT_BLOCK **, i32);

void NuHGobjEval(NUHGOBJ_EVAL *, i32, void *, numtx_s *);

#include <string.h>
#include "lb1/nu2api/nu2api_types.h"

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
extern int g_unk029ddbe0;
extern unsigned int g_unk029f40e8;
extern int g_unk029f40f0;
struct Unk006f16d0Cursor;
extern Unk006f16d0Cursor *NuDisplayListStreamCursor;
extern int g_unk029f2300;
extern int g_unk029f424c;
extern char g_unk00b05f3c[];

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
    NuDisplayListStreamCursor = (Unk006f16d0Cursor *)g_unk00b05f3c;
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
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 0xf) & ~0xfU);
    cursor = NuDisplayListStreamCursor;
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
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 15) & ~15);
    Unk006f16d0Cursor *c = NuDisplayListStreamCursor;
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

DLMtx *NuCameraGetViewportMtx(void);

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
struct Unk_VtObj2;

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
struct Unk_VtObj;

extern "C" i32 PCDeviceUnlockVertexBuffer(Unk_VtObj *o);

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

extern "C" void NuVpSubmit(const void *viewport);

struct Unk6cb410Vp {
    u32 X;
    u32 Y;
    u32 Width;
    u32 Height;
    f32 MinZ;
    f32 MaxZ;
};

extern Unk6cb410Vp g_nutex_viewport;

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
extern NUMTX vpc_vport_mtx;
extern NUMTX g_unk009a6fd0;
extern NUMTX vpc_sci_mtx;

#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/legogame/windowoptions_unk.h"
extern "C" NUCAMERA global_camera;

struct Unk6c8960Vp {
    char pad[0x80];
};

extern Unk6c8960Vp g_unk009783d0;
extern NUMTX vpc_sci_mtx;
extern NUMTX vpc_vport_mtx;

void FUN_006f2060(Unk6c8960Vp *out);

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

void FUN_00705fd0(Unk6f1ed0Cam *a, i32 b);

extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);
extern NUMTX g_unk00978390;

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
extern i16 g_unk00b10668;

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

extern f32 g_unk029d2350;
extern f32 g_unklb1x00b0bab0;
extern f32 g_unk00b0ba40;
extern f32 g_unk029941f0;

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
struct Unklb1x_6e4_dd0Tex;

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

extern i32 PCRndrGlobalId;
extern u16 PCRndrAmbientId;
extern i32 PCRndrAmbientFlag;
extern f32 PCRndrAmbientR;
extern f32 PCRndrAmbientG;
extern f32 PCRndrAmbientB;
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

i32 NuPrimCSPos = 0;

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

void NuPrimPopCoordinateSystem2(void) {
    NuPrimSetCoordinateSystem(NuPrimCoordSystemStack[--NuPrimCSPos]);
}

i32 Unk006ca1f0::Get4() const {
    return m4;
}

i32 Unk006ca1f0::Get6() const {
    return m6;
}
struct UnkRenderTexFilter;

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

extern nueffecttex_s *g_unk029ddcf8; // the back buffer's effect texture
extern u8 g_unk00920825;

// A render-target attachment (unknown class) embedded in the PC filters.
struct PC_EFFECT_SURFACE {
    i32 f0;
    u8 f4;
    char pad5[3];
    i32 f8;
    i16 fc;
    char pad0e[2];
    i32 f10;
    i16 f14;
    i16 f16;
    i16 registry_index;
    char pad1a[6];
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
    void Attach(struct GRAPHICS_RENDER_TEXTURE *texture, i32 level, bool flag);
};

PC_EFFECT_SURFACE g_unk_029deeb8;
PC_EFFECT_SURFACE g_unk_029dee7c;

struct NUATTACH_s : PC_EFFECT_SURFACE {
    void Unk006bf0f0(nueffecttex_s *tex, i32 a, i32 b); // attach
    void Unk006bf090();                                 // release
};

#include "nupostfilter_gen_unk.h"

class NuMainFilterGen : public NuPostFilter {
  public:
    NuMainFilterGen();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    virtual bool isEnabled();

    i32 program; // 0x08
    u8 pad0c[0x58 - 0xc];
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

struct StageTexView {
    void *resource;
    char pad[0x1c];
    u32 flags;
};

extern "C" i32 PCDeviceSamplerInvalidation[16][2];

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

struct Unk006ca390Tex {
    char pad0[0x80];
    void *f80;
    char pad84[0x90 - 0x84];
};

extern Unk006ca390Tex g_Unk029de068[16];

Unk006ca390Tex *NuTextureGetDimensions(i32 tex_id);

static inline i32 Contains006ca390(Unk006ca390Tex *record) {
    i32 index = record - g_Unk029de068;
    return index >= 0 && index < 16;
}
struct Unklb1x_6e5_060Out;

typedef struct GRAPHICS_RENDER_TEXTURE GRAPHICS_RENDER_TEXTURE;

void PCGraphicsResetRenderTexture(GRAPHICS_RENDER_TEXTURE *texture);

extern u8 PCGraphicsRenderTextureActive[32];

typedef struct PC_TEXTURE_RESOURCE PC_TEXTURE_RESOURCE;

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
/* Claims a free render-texture slot; inlined into each creator. */
static GRAPHICS_RENDER_TEXTURE *PCGraphicsAllocRenderTexture(void) {
    for (i32 i = 0; i != 32; ++i) {
        if (PCGraphicsRenderTextureActive[i] == 0) {
            PCGraphicsRenderTextureActive[i] = 1;
            return &PCGraphicsRenderTextures[i];
        }
    }
    PCGraphicsError();
    return NULL;
}

GRAPHICS_RENDER_TEXTURE *PCGraphicsRenderTextureFromId(i32 texture_id) {
    GRAPHICS_RENDER_TEXTURE *texture = PCGraphicsAllocRenderTexture();
    PCGraphicsRenderTextureFromTexture(texture, texture_id);
    return texture;
}

void *FUN_006ca390(i32 tex_id) {
    Unk006ca390Tex *texture = NuTextureGetDimensions(tex_id);
    if (!Contains006ca390(texture)) {
        return NULL;
    }
    return texture->f80;
}

extern i32 g_unk009cbe18;
extern i32 g_unk009cc414;
extern i32 g_unk009cc41c;
extern u32 g_unk009cbe10;
extern u32 g_unk009cbe14;

struct Unk6ca490Tex;

// The texture format of the back buffer.
static i32 Unk_006bb1e0(i32 format) {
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

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
ColourTarget_6ca490 *Unk006ca3d0(u32 div, i32 levels) {
    i32 usage = Unk_006bb1e0(g_unk009cbe18);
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

extern u32 g_unk009cbe10;
extern u32 g_unk009cbe14;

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
    i32 usage = Unk_006bb1e0(g_unk009cbe18);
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

extern u8 g_pc_surface_registry_init;

PC_EFFECT_SURFACE::PC_EFFECT_SURFACE() {
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fc = 0;
    f10 = 0;
    f14 = 0;
    f16 = 0;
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

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 PCFogEnabled;
extern f32 g_rndr_global_specular;
extern "C" NUVEC PCGlobalLightingState;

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
f32 g_unk00972dec[3] = {0.1f, 1.35f, 20.0f};
i32 g_unk00972df8[3] = {-1, -1, 50};
f32 g_unk00972e04[3] = {0.1f, 1.35f, 20.0f};
i32 g_unk00972e10[3] = {-1, -1, 50};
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
i32 FrameShaderMaterialFirstCall = 1;
f32 g_unk00973684[4] = {1.0f, 1.0f, 1.0f, 1.0f};
i32 g_unk00973694 = -1;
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
extern void *g_unk029ddd2c;

void MovieGrab_CreateQuadVB(void);

void FUN_006cb5c0(void);

void FUN_006fb910(int, int);

class CD3DCore {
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

extern "C" CD3DCore PCDeviceBackend;
extern i32 g_unk029ddd10;

void Unk_006c0e40(i32 *width, i32 *height);

extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);

extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);
extern u32 g_unk00864eb8[];
extern u32 g_unk00866570[];
extern u32 g_unk008656e8[];
extern u32 g_unk00867528[];
extern u32 g_unk00867338[];
extern void *g_unk029f2584;
extern void *g_unk029f2588;
extern void *g_unk029f258c;
extern void *g_unk029f2594;
extern void *g_unk029f2598;
extern void *g_unk029f259c;
extern void *g_unk029f25a0;
extern void *g_unk029f25a4;
extern void *g_unk029f25a8;
extern void *g_unk029f25ac;
extern void *g_unk029f25b0;
extern void *g_unk029f25b4;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f25b8;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f25bc;

struct Unk6ca7b0Tex {
    void *tex;
    char pad4[0x1c];
    u32 sampler[2];
};

struct Unk6f3d80Fx {
    char pad0[0x20];
    u32 flags;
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

    PC_EFFECT_SURFACE attachment; // 0x0c
};

class CD3DCoreB {
  public:
    void FUN_00523ee0(char a, char b, i32 mode);
    void FUN_00523540(char *target, int filter);
    void FUN_005235f0();
};

extern Unk6ca7b0Tex *g_unk009cc3bc;
extern f32 g_unk0097370c, g_unk00973708, g_unk00973704, g_unk00973700;
extern char g_unk029df4b0;

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

extern "C" void PCDeviceSetVertexShader(void *shader);

extern "C" void PCDeviceSetPixelShader(void *shader);
extern void *g_nutex_029ddcc8;
extern void *g_nutex_029ddccc;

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
    Unk6ca7b0Tex *tex = g_unk009cc3bc;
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

extern Unk006caa10Out *g_unk029f3b28;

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
            g_unk029f3b28[i].rows[0] = input->rows[0];
            g_unk029f3b28[i].rows[1] = input->rows[1];
            g_unk029f3b28[i].rows[2] = input->rows[2];
            g_unk029f3b28[i].rows[3].xyz.x = input->u;
            g_unk029f3b28[i].rows[3].xyz.y = input->v;
            g_unk029f3b28[i].rows[3].xyz.z = 0.0f;
            g_unk029f3b28[i].rows[3].w = 0.0f;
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
            g_unk029f3b28[i].rows[0] = t0 * weights.x + t1 * weights.y + t2 * weights.z;
            g_unk029f3b28[i].rows[3].xyz.x = input->u;
            g_unk029f3b28[i].rows[3].xyz.y = input->v;
            g_unk029f3b28[i].rows[3].xyz.z = 0.0f;
            g_unk029f3b28[i].rows[3].w = 0.0f;
            if (g_unk029f2590) {
                g_unk029f3b28[i].rows[1].xyz.x = 0.0f;
                g_unk029f3b28[i].rows[1].xyz.y = 0.0f;
                g_unk029f3b28[i].rows[1].xyz.z = 0.0f;
                g_unk029f3b28[i].rows[1].w = 0.0f;
                g_unk029f3b28[i].rows[2].xyz.x = 0.0f;
                g_unk029f3b28[i].rows[2].xyz.y = 0.0f;
                g_unk029f3b28[i].rows[2].xyz.z = 0.0f;
                g_unk029f3b28[i].rows[2].w = 0.0f;
            } else {
                Unk006caa10Rotate(t0, input->rows[1], *matrices[0]);
                Unk006caa10Rotate(t1, input->rows[1], *matrices[1]);
                Unk006caa10Rotate(t2, input->rows[1], *matrices[2]);
                g_unk029f3b28[i].rows[1] = t0 * weights.x + t1 * weights.y + t2 * weights.z;
                Unk006caa10Rotate(t0, input->rows[2], *matrices[0]);
                Unk006caa10Rotate(t1, input->rows[2], *matrices[1]);
                Unk006caa10Rotate(t2, input->rows[2], *matrices[2]);
                g_unk029f3b28[i].rows[2] = t0 * weights.x + t1 * weights.y + t2 * weights.z;
            }
        }
    }
    job->done = 1;
    return 1;
}

void NuMovieGrabRunThreads(i32 a, i32 b, i32 c, i32(__stdcall *fn)(void *));

void __stdcall FUN_006bfc10(Unk006cb350Job *j);

i32 __stdcall FUN_006bfde0(Unk006cb350Job *j);

bool FUN_006cb350(Unk006f4920Arg *arg, void *b, void *c, bool d) {
    if (arg->count > g_unk029f3b24 || g_unk029f3b28 == 0) {
        PCGraphicsError();
        return false;
    }
    g_unk029f2584 = arg;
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
            PCDeviceBackend.FUN_00525ed0(0);
            break;
        case 2:
            PCDeviceBackend.FUN_00525ed0(1);
            break;
        case 3:
            PCDeviceBackend.FUN_00525220();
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
        g_nutex_viewport.MinZ = 0.0f;
        g_nutex_viewport.MaxZ = 1.0f;
        g_nutex_viewport.X = 0;
        g_nutex_viewport.Y = 0;
        g_nutex_viewport.Width = width;
        g_nutex_viewport.Height = height;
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

extern Unk6cb4b0Tex *g_unk_029ddd14;
extern Unk6cb4b0Tex *g_unk029ddd18;

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void FUN_006cb4b0(Unk6cb4b0Tex *color, Unk6cb4b0Tex *depth, u32 level) {
    if (color) {
        g_unk_029deeb8.Attach((GRAPHICS_RENDER_TEXTURE *)color, level, 0);
        PCDeviceBackend.FUN_00525310((RtView *)&g_unk_029deeb8, 0);
    } else {
        PCDeviceBackend.FUN_00525310(0, 0);
    }
    if (depth) {
        if (depth->kind == 2) {
            PCDeviceBackend.FUN_005234f0();
        } else {
            g_unk_029dee7c.Attach((GRAPHICS_RENDER_TEXTURE *)depth, level, 0);
            PCDeviceBackend.SetDepthSurfaceFrom((D3DSurfaceHolder *)&g_unk_029dee7c);
        }
    } else {
        PCDeviceBackend.SetDepthSurfaceFrom(0);
    }
    if (g_unk029ddd10 != 4) {
        PCDeviceBackend.FUN_00525310(0, 1);
        PCDeviceBackend.FUN_00525310(0, 2);
        PCDeviceBackend.FUN_00525310(0, 3);
    }
    g_unk_029ddd14 = color;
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

extern UnkIBuf *g_unk029ddd30;
extern UnkIBuf *g_unk029ddd34;
void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, void *shared_handle);

// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
void FUN_006cb5c0(void) {
    u16 *indices;
    i32 i;
    u32 base;

    if (g_unk029ddd30 != 0) {
        g_unk029ddd30->vtbl->Release(g_unk029ddd30);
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
struct UnkIBuf;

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

struct DLVertexGroupCursor {
    union {
        u32 addr;
        u32 *u32_ptr;
        f32 *f32_ptr;
        void *void_ptr;
    }; // 0x00
};

struct nutime_s {
    u32 low;  // 0x00
    i32 high; // 0x04
};
typedef struct nutime_s NUTIME;

struct nupadrec_s {
    i32 mode;               // 0x00
    u8 *buf_start;          // 0x04
    u8 *buf_end;            // 0x08
    VARIPTR record;         // 0x0c
    i32 buf_size;           // 0x10
    char *filepath;         // 0x14
    i32 should_end;         // 0x18
    i32 end_record_buttons; // 0x1c
    i32 end_play_buttons;   // 0x20
    i32 is_recording;       // 0x24
};
typedef struct nupadrec_s NUPADREC;

struct nuapi_s {
    i32 language;          // 0x00
    i32 unk4;              // 0x04
    i32 video_mode;        // 0x08
    i32 video_swap_mode;   // 0x0c
    i32 video_aspect;      // 0x10
    i32 screen_width;      // 0x14
    i32 screen_height;     // 0x18
    f32 fps;               // 0x1c
    i32 nuframe_begin_cnt; // 0x20
    u32 pad24;             // 0x24
    NUTIME time;           // 0x28
    u8 pad30[0x38 - 0x30];
    NUTIME time2;          // 0x38
    f32 frametime;         // 0x40
    i32 frame_count;       // 0x44
    f32 forced_frame_time; // 0x48
    f32 unk4c;             // 0x4c
    volatile i32 unk50;    // 0x50
    NUPADREC pad_record;   // 0x54
    u8 pad7c[0x84 - 0x7c];
    void *wind;                      // 0x84
    i32 reversible_characters;       // 0x88
    i32 loading_hgobj;               // 0x8c
    i32 force_shadows_on_characters; // 0x90
    i32 disable_os_menu_freeze;      // 0x94
    f32 video_brightness;            // 0x98
    u8 pad9c[0xa4 - 0x9c];
    i32 unka4;               // 0xa4
    i32 unka8;               // 0xa8
    i32 multi_thread_render; // 0xac
    u32 padb0;               // 0xb0
    volatile i32 unkb4;      // 0xb4
    f32 unkb8[4];            // 0xb8
    void *current_gscene;    // 0xc8
    i32 unkcc;               // 0xcc
    i32 unkd0;               // 0xd0
    i32 unkd4;               // 0xd4
    u8 padd8[0xe0 - 0xd8];
    i32 unke0[4]; // 0xe0
    f32 unkf0;    // 0xf0
};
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
            (*(Unklb1x006f16a0Cursor **)&NuDisplayListStreamCursor)->p =
                (u8 *)(((u32)(*(Unklb1x006f16a0Cursor **)&NuDisplayListStreamCursor)->p + 15) & ~15u);
            cursor = (*(Unklb1x006f16a0Cursor **)&NuDisplayListStreamCursor);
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
            (*(Unklb1x006f16a0Cursor **)&NuDisplayListStreamCursor)->p =
                (u8 *)(((u32)(*(Unklb1x006f16a0Cursor **)&NuDisplayListStreamCursor)->p + 15) & ~15u);
            Unklb1x006f16a0Cursor *cursor = (*(Unklb1x006f16a0Cursor **)&NuDisplayListStreamCursor);
            global->reflection_packet_cache = (void *)(((u32)cursor->p + 3) & ~3u);
            cursor->p = (u8 *)((((u32)cursor->p + 3) & ~3u) + 0x20);
            *(Unklb1x006f4d30Blk *)global->reflection_packet_cache = (*(Unklb1x006f4d30Blk *)&g_unk029f23a8);
        }
        (struct Unklb1x006f16a0Cursor *)NuDisplayListLinkItem((struct Unk006c8130List *)list, 0xb1, global->reflection_packet_cache);
        (*(i16 *)&list->state->id20) = (*(i16 *)&global->global_id);
    }
    list->state->global_id = (*(i32 *)&global->unknown_000c);
}
struct PartList_s;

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

void *DisplayListBuildVertexGroupPacket(void *unused);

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
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);
extern void *g_unk029d2144;
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;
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
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
void Unk_006cbb10(Unklb1x006f50a0Item *item) {
    Unklb1x006efb70Mtl *mtl = g_unk029ddcd0;
    if (item == 0 || mtl == 0) {
        return;
    }
    if (!FUN_0066a6a0() && g_unk029ddcd0->f99 != 0xa8 && g_unk029ddcd0->f99 != 0xab && !(g_unk029ddcd0->f270 & 0x2000)) {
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
struct Unklb1x006f6410Obj;

extern void *g_unk029d2144;

extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);

extern "C" void PCDeviceSetIndices(void *indices);

extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);

extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count);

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
extern unsigned int NuDebrisVertexBufferSize;
extern unsigned int NuDebrisSystemBuffers[8];

void FUN_006c4b70(void);

struct VpDevViewF {
    i32 x, y, width, height;
    f32 f[12];
};

extern VpDevViewF vpCurrent;
extern VpDevViewF vpDevice_29ee680;
extern i32 vport_inval;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;

void NuVpUpdate(void);

void NuDebrisViewportInit_006cbf20(void) {
    i32 h = PS2_REZ_H;
    i32 w = PS2_REZ_W;
    vpDevice_29ee680.f[0] = 0.0f;
    vpDevice_29ee680.f[1] = 1.0f;
    vpDevice_29ee680.f[2] = 0.5f;
    vpDevice_29ee680.f[3] = 0.5f;
    vpDevice_29ee680.height = h << 4;
    vpDevice_29ee680.width = w << 4;
    vpDevice_29ee680.f[4] = 0.0f;
    vpDevice_29ee680.f[5] = 0.0f;
    vpDevice_29ee680.x = 0;
    vpDevice_29ee680.f[6] = 1.0f;
    vpDevice_29ee680.y = 0;
    vpDevice_29ee680.f[7] = 1.0f;
    vpCurrent = vpDevice_29ee680;
    vport_inval = 1;
    NuVpUpdate();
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
extern Unk006cb4b0Tex *g_unk029ddcfc;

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

extern u8 g_unk00b10650[];

void FUN_006cb7a0(PartList_s *list, void *state);

void AddParticleGroupToDisplayList(PartPacket_s *group) {
    PartList_s *list = group->material->display_list;
    Unk006f16d0Cursor *buffer;
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1][list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
    FUN_006cb7a0(list, g_unk00b10650);
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 15) & ~15);
    buffer = NuDisplayListStreamCursor;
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
struct Unk_VtObj2;

extern void *g_unk029d2118;
extern u32 g_unk029dde40;
extern void **g_unk029dde20;
extern PrimMtl *g_unk029ee63c;
extern PrimMtl *g_unk029df500;
extern u8 g_unk029ddd03;
extern PartList_s g_unk029f4128;
extern u16 DAT_00b1065a;
extern f32 DAT_00b1082c;
extern u8 DAT_00b10829;
extern u8 DAT_00b1082a;
extern void *DAT_00b108b4;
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

extern NUPRIM_SBP *NuPrimStreamBufferPointer;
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
    NuPrimStreamBufferPointer->vertex_ptr->x = NuPrimXScale * x + NuPrimXBias;
    NuPrimStreamBufferPointer->vertex_ptr->y = NuPrimYScale * y + NuPrimYBias;
    NuPrimStreamBufferPointer->vertex_ptr->z = z;
    NuPrimStreamBufferPointer->addr += sizeof(NULGTVERTEX);
    g_unk029dde24++;

    if (g_unk00972ef0 == 0x10 && (g_unk029dde24 & 1) == 0) {
        /* Expand the two sprite corners just written into two triangles. */
        NULGTVERTEX *next = NuPrimStreamBufferPointer->vertex_ptr;
        NuPrimStreamBufferPointer->void_ptr = next + 4;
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
struct Unk_VtObj;

extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];
extern f32 NuPrimXScale, NuPrimYScale, NuPrimXBias, NuPrimYBias;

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
        g_unk029dde20 = &g_unk029d2118;
    }
    if (material == 0) {
        material = g_unk029ee63c;
    }
    if (material->texture_id != 0 || material->kind == 0xa8) {
        g_unk029ddd03 = 1;
    } else {
        g_unk029ddd03 = 0;
    }
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 15) & ~15);
    list = material->display_list;
    primitive_buffer = NuDisplayListStreamCursor;
    if (list != 0) {
        list->scene->render_flags |= 2;
        list->scene->material_used[(list->scene->render_flags >> 15) & 1][list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
    } else {
        list = &g_unk029f4128;
        FUN_006f7890((DLCtx6f7890 *)list, (DLMtl6f7890 *)material);
    }
    PCRndrGlobalId++;
    DAT_00b1065a++;
    DAT_00b1082c = 0.0f;
    DAT_00b10829 = 0;
    DAT_00b1082a = 0;
    DAT_00b108b4 = 0;
    FUN_006cb7a0(list, g_unk00b10650);
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 15) & ~15);
    cursor = NuDisplayListStreamCursor;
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
        g_unk029dde20 = &g_unk029d2118;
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
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 15) & ~15);
    cursor = NuDisplayListStreamCursor;
    list->mtl_last->next = cursor->p;
    list->items = cursor->p;
    cursor->p += 0x20;
    cursor->p[0] = 0x8d;
    cursor->p[1] = 1;
    *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
    list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
    cursor->p += 0x10;
    NuDisplayListStreamCursor->p = (u8 *)(((u32)NuDisplayListStreamCursor->p + 15) & ~15);
    primitive_buffer = NuDisplayListStreamCursor;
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

extern Unklb1x006efb70Mtl *g_unk029ddcd0;
void FUN_0066da50(char *shader, Unk6ccde0Mtl *mtl);
void NuShaderManagerBindShader(char *shader);

extern "C" void PCDeviceSetVertexDeclaration(i32);

void FUN_006ccde0(Unk6ccde0Mtl *mtl) {
    char *shader = Unk_0066a6b0(mtl->shader_id);
    if (shader != NULL) {
        g_unk029ddcd0 = (Unklb1x006efb70Mtl *)mtl;
        if ((mtl->f1f0 & 0x300000) == 0 && mtl->display_list != NULL) {
            FUN_0066da50(shader, mtl);
            NuShaderManagerBindShader(shader);
            PCDeviceSetVertexDeclaration(mtl->vertex_declaration);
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

extern "C" void PCDeviceSetVertexDeclaration(i32);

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

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern i32 PCDeviceHardwareVertexProcessingPC;

void NuShaderManagerSetfv(i32 a, void *b);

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
extern u32 g_unk02996880;
extern u32 g_unk029ddda4;

static inline void PCFogSetColour(u32 colour) {
    g_unk02996880 = colour & 0xffffff;
    PCDeviceSetRenderState(0x22, colour);
    g_unk029ddda4 = 0;
}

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
#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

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
void PCDeviceClear(u32 count, const void *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil);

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
    Unk006ca390Tex *texture = NuTextureGetDimensions(texture_id);
    if (texture != NULL) {
        NuTexDestroyId(texture_id);
        i32 index = texture - g_Unk029de068;
        g_unk029de968.occupied[index >> 3] &= ~(1 << (index & 7));
        g_unk029de968.cursor = index;
    }
}

extern u32 g_unk009cbd1c; // the device's texture caps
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

typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;
struct RtView;
struct D3DSurfaceHolder;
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
extern CD3DCoreGrab g_d3dCoreGrab;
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

struct nushaderprogram_s;

struct Unk6ceda0Lod {
    u32 min_lod : 4;
    u32 max_lod : 4;
};

extern nueffecttex_s *g_unk029f3ab8; // the work texture
extern void *g_unk029ddcec;
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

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
            PCDeviceBackend.FUN_005235f0();
            FUN_006bdb60((void **)g_unk029ddcec);
            PCGraphicsBindStageTexture(0, in);
            if (output_height < work_height) {
                f32 edge[4] = {1.0f, 0.0f, 0.0f, 1.0f};
                PCDeviceSetVertexShaderConstantsF(0, edge, 1);
                SetVp6c87d0(0, output_height, output_width, guard);
                PCDeviceBackend.FUN_005235f0();
            }
            if (output_width < work_width) {
                f32 edge[4] = {0.0f, 1.0f, 1.0f, 0.0f};
                SetVp6c87d0(output_width, 0, guard, output_height);
                PCDeviceSetVertexShaderConstantsF(0, edge, 1);
                PCDeviceBackend.FUN_005235f0();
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
            PCDeviceBackend.FUN_005235f0();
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

struct EffectTexFlagsView {
    u32 pad[8];
    i32 flags; // 0x20
};

class NuDeferredFilterGen : public NuPostFilter {
  public:
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);

    i32 program; // 0x08
    u8 pad0c[0x20 - 0xc];
    nueffecttex_s *tex20[2];      // 0x20
    EffectTexFlagsView *tex28[2]; // 0x28
};

class NuDeferredFilter : public NuDeferredFilterGen {
  public:
    virtual void initTextureResources(i32 width, i32 height);
};

extern i32 g_shadowMethod;
extern u8 g_unk009cc420;
extern const i32 g_unk00869678; // the shadow textures' width
extern const i32 g_unk0086967c; // and height
extern const i32 g_unk00869688; // how many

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

struct GRAPHICS_RENDER_TEXTURE;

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
extern i32 g_menuMultisampleMode;
f32 NuPowCached(f32 base, f32 exponent);
void PCDeviceClear(u32 count, const void *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil);

// from lb1 nu2api/nu3d/unk_006e8e90.cpp
void NuMotionAccumFilter::render() {
    Unk6cff80Filter *self = (Unk6cff80Filter *)this;
    f32 w[256];
    i32 mode = g_unk029ddd10;
    Unk6ca7b0Tex *src = g_unk009cc3bc;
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
    PCDeviceBackend.FUN_005235f0();
    FUN_006bdb60((void **)g_unk029f3a88);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 0);
    PCGraphicsBindStageTexture(0, (StageTexView *)self->cur);
    FUN_006cb410(mode);
    PCDeviceBackend.FUN_005235f0();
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
    Unk6ca7b0Tex *src = g_unk009cc3bc;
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
    PCDeviceBackend.DrawGrid();
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(3, 0);
    ((CD3DCoreB *)&PCDeviceBackend)->FUN_00523ee0(0, 0, 0);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        PcUpdateGeometryCameraOrigin(&PcGeometryViewMatrix, &PcGeometryProjectionMatrix);
    }
}

extern nushaderprogram_s *g_unk029f3a88;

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

struct DebrisPlane {
    f32 x, y, z, w;
};

void NuRndrParticleSetRepeat(NUVEC *position);

i32 FUN_006c4c80(void);
extern NUMTX NuRndr_DebrisMtx;
extern DebrisPlane NuRndr_DebrisPlane;
static u32 NuDebrisCurrentBufferIndex;
static i32 NuDebrisUseSystemMemory = 0;
static u32 NuDebrisCurrentVertexCount = 0;
extern DebrisVertex *NuDebrisVertexData;
static DebrisPacket *NuDebrisCurrentPacket = 0;
extern u32 NuDebrisFrameVertexCount;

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
struct nunativetex_s;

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

extern "C" void PCDeviceStretchRect(void *src, const void *src_rect, void *dst, const void *dst_rect, i32 filter);

void FUN_006d7900(void *info, void *src, void *tex0, i32 nib, nushaderprogram_s *shaders, void *tex1);

// A helper of its own: in copy() the statics' atexit thunks would carry the
// name "NuPostFilter::copy(" and the match tool could not tell them apart.
static __forceinline void Unk6d2020Stretch(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3) {
    static PC_EFFECT_SURFACE s_src;
    static PC_EFFECT_SURFACE s_dst;
    ((NUATTACH_s *)&s_src)->Unk006bf0f0(a2, a3, 0);
    ((NUATTACH_s *)&s_dst)->Unk006bf0f0(a0, a1, 0);
    bool differs = s_dst.f14 != s_src.f14 || s_dst.f16 != s_src.f16;
    PCDeviceStretchRect((void *)s_src.f8, 0, (void *)s_dst.f8, 0, differs ? 2 : 0);
}

void NuPostFilter::copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3, nushaderprogram_s *a4, nueffecttex_s *a5) {
    if (a4 == g_unk029f3a88) {
        Unk6d2020Stretch(a0, a1, a2, a3);
    } else {
        FUN_006d7900(a0, (void *)a1, a2, a3, a4, a5);
    }
}

void Unk006d7af0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path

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

struct CD3DCoreStretch2 {
    void FUN_00525400(struct GRAPHICS_RENDER_TEXTURE *texture);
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
    virtual void render();
    char pad0c[0x18 - 0xc];
    Unk6f87d0Cam *cam; // 0x18
    u32 reg;           // 0x1c
};

void NuSpeedBlurFilter::render() {
    __declspec(align(16)) NUVEC4 scale;
    scale.x = 0.0f;
    scale.y = cam->scale * g_unk00973754;
    i32 mode = g_unk029ddd10;
    Unk6ca7b0Tex *src = g_unk009cc3bc;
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
        PCDeviceBackend.FUN_005235f0();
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
    PCDeviceBackend.DrawGrid();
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
    ((CD3DCoreStretch2B *)&PCDeviceBackend)->FUN_00525400(g_unk029ddcfc);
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

struct Unk6f9060Entry { // size 0x78
    char pad00[0x14];
    u8 translucent; // 0x14
    char pad15[3];
    i32 segments; // 0x18
    f32 f1c, f20, f24, f28, f2c, f30, f34, f38;
    NUVEC v3c, v48, v54, v60, v6c;
};

struct Unk6d08f0List {
    i32 pad0;
    i32 count; // 0x04
    i32 pad8;
    Unk6f9060Entry *entries; // 0x0c
};

struct Unk6d08f0Obj {
    Unk6d08f0List *list; // 0x00
    i32 instance_count;  // 0x04
    char pad08[0x10];
    void *instance_buffer; // 0x18
    void *vertex_buffer;   // 0x1c
    void *index_buffer;    // 0x20
};

struct Unk6d08f0Peel { // size 0x18
    f32 step;          // 0x00
    f32 ratio;         // 0x04
    f32 end;           // 0x08
    i32 pad0c;
    i32 only_layer; // 0x10
    i32 max_layers; // 0x14
};
