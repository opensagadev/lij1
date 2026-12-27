// nu2api/nu3d/numtl_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <string.h>

#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/nu3d/nutex.h"

extern "C" void NuMtlUpdatePS(NUMTL *mtl);

i32 FUN_0077a010(i32 a, i32 b);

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

void NuDisplayListAnimateMtls(f32 frame_time);
extern f32 FrameMaterialAnimationSpeed;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// inline: keeps VC8 from using this body's register use in NuMtlSpecialSetUV,
// whose callee is in another object in the original.
// Not paired with a LIJ1 address: the functions here need it.
__declspec(noinline) inline void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v) {
    mtl->shader.animation_offsets[layer][0] = u;
    mtl->shader.animation_offsets[layer][1] = v;
}

extern f32 FrameShaderMaterialAnimationTime;
extern i32 FrameShaderMaterialFirstCall;

struct UnkAnimMtl {
    char pad[0x1d0];
    f32 animation_offsets[4][2];
};

struct UnkAnimGScene {
    char pad[0x158];
    i32 shader_texture_animation_enabled;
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

struct Unk006c63a0Obj {
    char pad0[0x74];
    i16 s74;
    char pad76[0xb8 - 0x76];
    i32 f_b8;
    i32 Get();
};

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
static i32 g_unk_depth_mode;

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_006bc640(i32 mode) {
    g_unk_depth_mode = mode;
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

extern u32 g_unklb1x009a21c4[4];
extern u32 g_unk00b10d40[4];
extern i32 g_unklb1x029dcd9c;

struct Unklb1x006efba0Mtl {
    char pad0[0x40];
    u32 attribs;
    char pad44[0x1f0 - 0x44];
    u32 f1f0;
};

struct Unklb1x006efcf0Obj {
    u8 pad0[0x40];
    u8 f40; // 0x40
    u8 pad41[0x9c - 0x41];
    u32 f9c; // 0x9c
    u8 pada0[0x130 - 0xa0];
    f32 f130; // 0x130
    u8 pad134[0x1b4 - 0x134];
    f32 f1b4; // 0x1b4
    u8 pad1b8[0x1f4 - 0x1b8];
    i16 f1f4; // 0x1f4
    u8 pad1f6[0x26e - 0x1f6];
    u8 f26e; // 0x26e
    u8 pad26f;
    u32 f270; // 0x270
};

struct Unklb1x006efcf0Mtl {
    u8 pad[0x5ac];
    i32 b0 : 1;
    i32 b1 : 1;
    i32 b2 : 1;
    i32 b3 : 1;
    i32 b4 : 1;
    i32 b5 : 1;
};

struct Unk006effa0Dev {
    char pad0[0x40];
    u32 f40; // 0x40
    char pad44[0x270 - 0x44];
    u32 f270; // 0x270
};

// The fog part of the render state that starts at g_rndr_state_global_id.
struct RenderStateFogView {
    i32 global_id; // 0x00
    u8 pad04[0x0e - 4];
    u16 fog_id; // 0x0e
    u8 pad10[0x240 - 0x10];
    i32 fog_packet;    // 0x240
    i32 fog_enabled;   // 0x244
    f32 fog_near;      // 0x248
    f32 fog_far;       // 0x24c
    i32 fog_colour;    // 0x250
    f32 fog_density;   // 0x254
    f32 fog_value_258; // 0x258
    f32 fog_value_25c; // 0x25c
};

extern RenderStateFogView g_rndr_fog_state;

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuRndrStateSetFogEnabled(i32 enabled) {
    g_rndr_fog_state.fog_enabled = enabled;
    ++g_rndr_fog_state.global_id;
    ++g_rndr_fog_state.fog_id;
    g_rndr_fog_state.fog_packet = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, i32 colour, f32 density, f32 h, f32 i) {
    g_rndr_fog_state.fog_near = near_distance;
    g_rndr_fog_state.fog_far = far_distance;
    g_rndr_fog_state.fog_colour = colour;
    g_rndr_fog_state.fog_density = density;
    g_rndr_fog_state.fog_value_258 = h;
    g_rndr_fog_state.fog_value_25c = i;
    g_rndr_fog_state.fog_packet = 0;
    ++g_rndr_fog_state.global_id;
    ++g_rndr_fog_state.fog_id;
}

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

__declspec(noinline) NUMTL *NuMtlCreate(i32 count);

__declspec(noinline) void NuMtlUpdate(NUMTL *mtl);

typedef struct nugscn_s NUGSCN;
// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
extern u8 *g_unklb1x029dcdd8;
extern u8 *g_unklb1x029dcddc;
extern u8 *g_unklb1x029dcde0;
extern i32 g_unk00973338;
extern i32 g_unk009207e4;
struct Unk6f0520Buf;

struct Unk6f0520BufVtbl {
    void *pad0[11];
    i32(__stdcall *Lock)(Unk6f0520Buf *self, u32 offset, u32 size, void **data, u32 flags);
    i32(__stdcall *Unlock)(Unk6f0520Buf *self);
};

struct Unk6f0520Buf {
    Unk6f0520BufVtbl *vtbl;
};

struct Unk6f0520Entry {
    u8 pad0[0x2c];
    u32 flags; // 0x2c
    u8 pad30[0x44 - 0x30];
    u32 size; // 0x44
};

struct Unklb1x_6f0_520Scene {
    u8 pad0[4];
    u32 count;              // 0x04
    Unk6f0520Entry **items; // 0x08
};

struct Unklb1x_6f0_520Hdr {
    i32 width;
    u32 words[4];
    u32 size; // 0x14
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern i32 NuFileRead(i32 file, void *buf, i32 size);

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);

extern void Unk_lb1x006e40c0(void *a);

extern "C" void PCDeviceUnk005294a0(u32 a, u32 b, u32 c);

extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource);

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);

extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, struct HANDLE *shared_handle);

extern void FUN_006bd460(Unk6f0520Entry *info, void *tex, u32 size, void **out);

// Table counts and pointers of the scene being uploaded, cleared as one block.
struct SceneVideoResources {
    u16 vertex_buffer_count;
    void **vertex_buffers; // 0x04
    u16 index_buffer_count;
    void **index_buffers; // 0x0c
    u16 texture_count;
    void **textures; // 0x14
};

extern SceneVideoResources SceneVideoResourcesPC;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fd700
extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch, f32 *yaw) {
    *yaw = (f32)NuAtan2D(direction->x, direction->z);
    *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x + direction->z * direction->z));
}

// FUNCTION: LEGOINDY 0x006fd770
void FUN_006fd770(NUVEC *v, f32 a, f32 b) {
    i32 ia = (i32)a;
    f32 sA = NuSinApprox(ia);
    f32 cA = NuSinApprox(ia + 0x4000);
    i32 ib = (i32)b;
    f32 sB = NuSinApprox(ib);
    f32 cB = NuSinApprox(ib + 0x4000);
    f32 t = v->y * sA + v->z * cA;
    v->y = v->y * cA - v->z * sA;
    v->z = t * cB - v->x * sB;
    v->x = v->x * cB + t * sB;
}

// GLOBAL: LEGOINDY 0x029f23f0
extern NUVEC g_NumtlUnk_29f23f0[8];

// FUNCTION: LEGOINDY 0x006fd820
void FUN_006fd820(NUVEC *direction) {
    NUVEC angles; // x = pitch, y = yaw
    f32 length;
    i32 i;
    NuRndrAnglesBetweenPoints(direction, &angles.x, &angles.y);
    if (angles.x < 8192.0f) {
        angles.x = 8192.0f;
    }
    length = NuFsqrt(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
    direction->x = 0.0f;
    direction->y = 0.0f;
    direction->z = length;
    FUN_006fd770(direction, angles.x, angles.y);
    for (i = 0; i < 8; i++) {
        i32 angle = i * 0x10000 / 8;
        g_NumtlUnk_29f23f0[i].x = NuSinApprox(angle + 0x4000);
        g_NumtlUnk_29f23f0[i].y = -NuSinApprox(angle);
        g_NumtlUnk_29f23f0[i].z = 0.0f;
        FUN_006fd770(&g_NumtlUnk_29f23f0[i], angles.x, angles.y);
    }
}

// Shadow-volume packet queued per instance; a new sequence starts a new caster.
struct Unk29e7438Packet {
    NUMTX matrix;    // 0x00
    char *ellipses;  // 0x40
    char *cylinders; // 0x44
    void **edges;    // 0x48
    NUVEC direction; // 0x4c
    f32 pad58;
    f32 near_value;    // 0x5c
    f32 far_value;     // 0x60
    u8 ellipse_count;  // 0x64
    u8 cylinder_count; // 0x65
    u8 edge_count;     // 0x66
    u8 sequence;       // 0x67
};

// GLOBAL: LEGOINDY 0x029e7438
extern Unk29e7438Packet g_unk029e7438[];
// GLOBAL: LEGOINDY 0x029f4288
extern i32 g_unk029f4288;
// GLOBAL: LEGOINDY 0x029f2794
extern i32 g_unk029f2794;
// GLOBAL: LEGOINDY 0x029f39b0
extern NUVEC g_unk029f39b0;
struct Unk7258f0Cyl;
struct Unk7272d0Face;
struct nuvec4_s;

void FUN_006fb980(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset);

void FUN_006fcc10(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value, f32 far_value);

void FUN_006fd360(NUMTX *matrix, Unk7272d0Face *face, nuvec4_s *verts, NUVEC *light);

// FUNCTION: LEGOINDY 0x006fd910
void FUN_006fd910(i32 unused0, i32 unused1) {
    NUVEC offset;
    f32 near_value;
    f32 far_value;
    f32 distance;
    f32 low;
    f32 high;
    i32 visible = 0;
    g_unk029f2794 = 0;
    i32 sequence = -1;
    i32 mode = 1;
    for (i32 i = 0; i < g_unk029f4288; i++) {
        if (g_unk029e7438[i].sequence != sequence) {
            sequence = g_unk029e7438[i].sequence;
            low = 10000000.0f;
            high = -10000000.0f;
            near_value = g_unk029e7438[i].near_value;
            far_value = g_unk029e7438[i].far_value;
            distance = (g_unk029e7438[i].matrix.m30 - g_unk029f39b0.x) * (g_unk029e7438[i].matrix.m30 - g_unk029f39b0.x) +
                       (g_unk029e7438[i].matrix.m31 - g_unk029f39b0.y) * (g_unk029e7438[i].matrix.m31 - g_unk029f39b0.y) +
                       (g_unk029e7438[i].matrix.m32 - g_unk029f39b0.z) * (g_unk029e7438[i].matrix.m32 - g_unk029f39b0.z);
            if (distance >= far_value * far_value) {
                visible = 0;
                continue;
            }
            visible = 1;
            if (g_unk029e7438[i].direction.x >= 65536.0f) {
                offset.x = 0.0f;
                offset.y = -1.0f;
                offset.z = 0.0f;
                FUN_006fd820(&offset);
                offset.y = -4.0f;
                if (mode != 5 && g_unk029e7438[i].direction.z == 0.0f) {
                    mode = 5;
                }
                low = g_unk029e7438[i].direction.y;
                high = g_unk029e7438[i].direction.z;
            } else {
                offset.x = g_unk029e7438[i].direction.x;
                offset.y = g_unk029e7438[i].direction.y;
                offset.z = g_unk029e7438[i].direction.z;
                if (mode != 1) {
                    mode = 1;
                }
                FUN_006fd820(&offset);
                offset.x *= 4.0;
                offset.y *= 4.0;
                offset.z *= 4.0;
            }
            if (distance > near_value * near_value) {
                distance = NuFsqrt(distance);
            }
        } else if (visible == 0) {
            continue;
        }
        if (g_unk029e7438[i].cylinders != NULL) {
            for (i32 j = 0; j < g_unk029e7438[i].cylinder_count; j++) {
                FUN_006fb980((Unk7258f0Cyl *)(g_unk029e7438[i].cylinders + j * 0x40), &g_unk029e7438[i].matrix, &offset);
            }
        }
        if (g_unk029e7438[i].ellipses != NULL) {
            for (i32 j = 0; j < g_unk029e7438[i].ellipse_count; j++) {
                FUN_006fcc10((NUVEC *)(g_unk029e7438[i].ellipses + j * 0x30), &g_unk029e7438[i].matrix, &offset, low, high);
            }
        }
        if (g_unk029e7438[i].edges != NULL) {
            for (i32 j = 0; j < g_unk029e7438[i].edge_count; j++) {
                FUN_006fd360(&g_unk029e7438[i].matrix, (Unk7272d0Face *)g_unk029e7438[i].edges[0], (nuvec4_s *)g_unk029e7438[i].edges[1],
                             &offset);
            }
        }
    }
}

// The material fields set by the defaults below (saga-pc NUMTL).
struct Unk_006fdba0_Mtl {
    u8 pad0[0x40];
    u32 attribs;  // 0x40
    u32 attribs2; // 0x44
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b; // 0x54
    u8 pad60[0x70 - 0x60];
    f32 opacity; // 0x70
};

// FUNCTION: LEGOINDY 0x006fdba0
static void Nu3dIncludesMtlSetDefaults(Unk_006fdba0_Mtl *mtl) {
    mtl->diffuse_r = 1.0f;
    mtl->diffuse_g = 1.0f;
    mtl->diffuse_b = 1.0f;
    mtl->opacity = 1.0f;
    mtl->attribs = (mtl->attribs & 0xbf9e2fd0) | 0x3f962010;
    mtl->attribs2 |= 0x10;
}

// Keeps Nu3dIncludesMtlSetDefaults alive and static until its callers are in
// this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006fdba0(Unk_006fdba0_Mtl *mtls) {
    Nu3dIncludesMtlSetDefaults(mtls);
    Nu3dIncludesMtlSetDefaults(mtls + 1);
}

// FUNCTION: LEGOINDY 0x006fdbd0
void NuMtlUpdate(NUMTL *mtl) {
    NuMtlUpdatePS(mtl);
    mtl->version++;
}

extern NuDynamicLight g_dynamicLights[20];
extern unsigned char g_dynamicLightUsed[20];
// GLOBAL: LEGOINDY 0x029f4298
i32 numtl_renderplane;

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

// Keeps the calls to the empty hook alive.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006d46c0_numtl(void *p) {
    NuErrorUnk006d46c0(p);
}
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
// GLOBAL: LEGOINDY 0x029f424c
extern i32 g_unk029f424c;
// GLOBAL: LEGOINDY 0x029f4104
extern i32 g_unk029f4104;
// GLOBAL: LEGOINDY 0x029f4108
extern NUMTL_PS **g_unk029f4108;
// GLOBAL: LEGOINDY 0x029ef2e8
static u8 *g_unk029ef2e8;
// GLOBAL: LEGOINDY 0x029f2320
static i32 g_unk029f2320;

// The word at NUMTL_PS +0x1f0.
struct MtlPSFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};

struct MtlPoolEntry {
    i16 in_use : 1;
    i16 flag_02 : 1;
    i16 flag_04 : 1;
    i16 flag_08 : 1;
    i16 sort_layer : 8; // the render plane
    i16 rest : 4;
    u8 pad2[0x30 - 2];
    MtlPoolEntry *next; // 0x30
    u8 pad34[0x3c - 0x34];
    void *display_list; // 0x3c
    u32 attribs;        // 0x40
    u32 attribs2;       // 0x44
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b; // 0x54
    u8 pad60[0x70 - 0x60];
    f32 opacity; // 0x70
    u8 pad74[0x1f0 - 0x74];
    MtlPSFlags1f0 flags1f0; // 0x1f0
    u8 pad1f4[0x2c4 - 0x1f4];
};

// FUNCTION: LEGOINDY 0x006fdbf0
static __declspec(noinline) NUMTL_PS *FUN_006fdbf0(i32 is_3d, i32 count, u32 plane) {
    MtlPoolEntry *next = NULL;
    MtlPoolEntry *mtl = NULL;
    i32 i;
    for (i = 0; i < count; ++i) {
        i32 j;
        mtl = NULL;
        for (j = 0; j < g_unk029f2320; ++j) {
            if ((((MtlPoolEntry *)g_unk029ef2e8)[j].in_use) == 0 && ((MtlPoolEntry *)g_unk029ef2e8)[j].display_list == NULL) {
                mtl = &((MtlPoolEntry *)g_unk029ef2e8)[j];
                break;
            }
        }
        if (mtl == NULL) {
            NuErrorUnk006d46c0();
        }
        memset(mtl, 0, sizeof(*mtl));
        mtl->diffuse_r = 1.0f;
        mtl->diffuse_g = 1.0f;
        mtl->diffuse_b = 1.0f;
        mtl->opacity = 1.0f;
        mtl->attribs = (mtl->attribs & 0xbf9e2fd0) | 0x3f962010;
        mtl->attribs2 |= 0x10;
        mtl->sort_layer = plane;
        mtl->in_use = 1;
        mtl->flag_04 = 1;
        if (is_3d != 0) {
            NuThreadCriticalSectionBegin(g_unk029f424c);
            if (g_unk029f4104 == 0x80) {
                NuErrorUnk006d46c0();
            } else {
                g_unk029f4108[g_unk029f4104++] = (NUMTL_PS *)mtl;
                NuThreadCriticalSectionEnd(g_unk029f424c);
            }
        } else {
            mtl->attribs2 |= 0x800000;
        }
        mtl->flags1f0.is_2d = is_3d == 0;
        mtl->next = next;
        next = mtl;
    }
    NuMtlCreatePS((NUMTL_PS *)mtl, is_3d);
    return (NUMTL_PS *)mtl;
}

// FUNCTION: LEGOINDY 0x006fdd50
static NUMTL_PS *FUN_006fdd50(VARIPTR *buffer, VARIPTR buffer_end, i32 is_3d) {
    NUMTL_PS *m = (NUMTL_PS *)((buffer->addr + 0xf) & ~0xf);
    buffer->addr = ((buffer->addr + 0xf) & ~0xf) + 0x2c4;
    memset(m, 0, 0x2c4);
    u8 *b = (u8 *)m;
    *(f32 *)(b + 0x54) = 1.0f;
    *(f32 *)(b + 0x58) = 1.0f;
    *(f32 *)(b + 0x5c) = 1.0f;
    *(f32 *)(b + 0x70) = 1.0f;
    *(u32 *)(b + 0x40) = (*(u32 *)(b + 0x40) & 0xbf9e2fd0) | 0x3f962010;
    *(u32 *)(b + 0x44) |= 0x10;
    *(i16 *)b &= ~4;
    if (is_3d != 0) {
        NuThreadCriticalSectionBegin(g_unk029f424c);
        if (g_unk029f4104 == 0x80) {
            NuErrorUnk006d46c0();
        } else {
            g_unk029f4108[g_unk029f4104] = m;
            g_unk029f4104++;
            NuThreadCriticalSectionEnd(g_unk029f424c);
        }
    } else {
        *(u32 *)(b + 0x44) |= 0x800000;
    }
    ((MtlPSFlags1f0 *)(b + 0x1f0))->is_2d = is_3d == 0;
    NuMtlCreatePS(m, is_3d);
    return m;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fde20
NUMTL *NuMtlCreate(i32 count) {
    return (NUMTL *)FUN_006fdbf0(0, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fde40
NUMTL *NuMtlCreateEx(i32 count, u32 plane) {
    return (NUMTL *)FUN_006fdbf0(0, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fde60
NUMTL *NuMtlCreate3D(i32 count) {
    return (NUMTL *)FUN_006fdbf0(1, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fde80
NUMTL *NuMtlCreateEx3D(i32 count, u32 plane) {
    return (NUMTL *)FUN_006fdbf0(1, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fdea0
NUMTL_PS *NuMtlCreateBuff(i32 count, VARIPTR *buffer, VARIPTR buffer_end) {
    return FUN_006fdd50(buffer, buffer_end, 0);
}

// FUNCTION: LEGOINDY 0x006fdf10
NUMTL_PS *NuMtlCreateBuff3D(i32 count, VARIPTR *buffer, VARIPTR buffer_end) {
    return FUN_006fdd50(buffer, buffer_end, 1);
}

// GLOBAL: LEGOINDY 0x00978700
extern f32 g_unk_00978700;

// FUNCTION: LEGOINDY 0x006fdf30
void SetUnk00978700(f32 v) {
    g_unk_00978700 = v;
}

// The parts of a special that NuMtlSpecialSetUV walks.
struct MtlChain006fdf40 {
    u8 pad0[0x30];
    MtlChain006fdf40 *next; // 0x30
};

struct DisplayList006fdf40 {
    u8 pad0[0x50];
    MtlChain006fdf40 **materials; // 0x50
};

struct Scene00727eb0 {
    u8 pad0[0x110];
    DisplayList006fdf40 *display_list; // 0x110
};

struct ClipObject006fdf40 {
    i32 material_count;
    i32 *material_ids;
};

struct DisplaySpecial006fdf40 {
    u8 pad0[0xb0];
    ClipObject006fdf40 *clip_objects; // 0xb0
};

struct HSpecial006fdf40 {
    Scene00727eb0 *scene;
    void *special;
    DisplaySpecial006fdf40 *display_special;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fdf40
i32 NuMtlSpecialSetUV(HSpecial006fdf40 *special, f32 u, f32 v) {
    if (special->scene != NULL) {
        DisplayList006fdf40 *scene = special->scene->display_list;
        ClipObject006fdf40 *object = special->display_special->clip_objects;
        for (i32 i = 0; i < object->material_count; ++i) {
            MtlChain006fdf40 *material = scene->materials[object->material_ids[i]];
            if (material == NULL) {
                break;
            }
            do {
                NuMtlSetUVOffsetPS((NUMTL *)material, 0, u, v);
                material = material->next;
            } while (material != NULL);
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006fdfb0
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane) {
    if (render_plane >= 0x18 || render_plane < 0) {
        NuErrorUnk006d46c0();
    }
    i32 previous_render_plane = numtl_renderplane;
    numtl_renderplane = render_plane;
    return previous_render_plane;
}

// from saga nu2api/nu3d/nu3d_includes.cpp
typedef struct nugscn_s NUGSCN;
// GLOBAL: LEGOINDY 0x029f2308
static NUNATIVETEX **g_unk029f2308 = 0;
// GLOBAL: LEGOINDY 0x009786fc
extern int g_unk_009786fc;

// FUNCTION: LEGOINDY 0x006fdfd0
void SetUnk009786fc(int v) {
    g_unk_009786fc = v;
}

#include <stddef.h>
// GLOBAL: LEGOINDY 0x029ef2fc
extern i32 g_unk029ef2fc;
// GLOBAL: LEGOINDY 0x029f24ac
static i32 *g_unk029f24ac = 0;
// GLOBAL: LEGOINDY 0x029e7428
extern i32 g_unk029e7428;

void NuTexCreatePS(NUNATIVETEX *tex);
struct nulst_s;
struct nulstnode_s;

nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);

void NuLstFree(nulstnode_s *node);
struct Unk6f77e0Obj;

void NuDisplayListDestroyMtl(Unk6f77e0Obj *obj);
// GLOBAL: LEGOINDY 0x029f429c
extern struct nulst_s *g_unk029f429c;

struct MtlFlags {
    short in_use : 1;
};

struct MtlVarRec {
    MtlFlags *material;
    void *original;
};

struct Unk6fe0e0Obj {
    char pad[0x1f0];
    int key;
};

struct Unk6fe0e0Node {
    Unk6fe0e0Obj *obj;
    void *tag;
};

void FUN_006fe010(Unk6fe0e0Obj *a, void *b);

nulstnode_s *NuLstAlloc(nulst_s *list);

struct Unk6fe010Mtl {
    char pad0[0x28];
    i32 f28;
    i32 f2c;
    char pad1[0x1f0 - 0x30];
    i32 key;
    i16 s1f4;
    i16 s1f6;
    char pad2[0x2bc - 0x1f8];
    i32 f2bc;
    i16 s2c0;
};

struct Unk6fe010Node {
    Unk6fe010Mtl *mtl;
    Unk6fe010Mtl *src;
    i32 key;
};

i32 FUN_0077a010(i32 a, i32 b);

// FUNCTION: LEGOINDY 0x006fe010
static void FUN_006fe010(Unk6fe0e0Obj *a, void *b) {
    Unk6fe010Mtl *src = (Unk6fe010Mtl *)b;
    Unk6fe010Node *node = (Unk6fe010Node *)NuLstAlloc(g_unk029f429c);
    Unk6fe010Mtl *m = (Unk6fe010Mtl *)FUN_006fdbf0(1, 1, numtl_renderplane);
    node->mtl = m;
    node->src = src;
    node->key = ((Unk6fe010Mtl *)a)->key;
    i32 t2c = node->mtl->f2c;
    i32 t28 = node->mtl->f28;
    *node->mtl = *src;
    if (src->key != ((Unk6fe010Mtl *)a)->key) {
        node->mtl->s1f4 = 0;
        node->mtl->s1f6 = 0;
        node->mtl->key = ((Unk6fe010Mtl *)a)->key;
    }
    node->mtl->f2c = t2c;
    node->mtl->f28 = t28;
    *(u16 *)node->mtl |= 1;
    node->mtl->f2bc = FUN_0077a010(node->mtl->key, 0);
    Unk6fe010Mtl *u = node->mtl;
    NuMtlUpdatePS((NUMTL *)u);
    u->s2c0 += 1;
}

// FUNCTION: LEGOINDY 0x006fe0e0
Unk6fe0e0Obj *FUN_006fe0e0(Unk6fe0e0Obj *a, void *b) {
    for (;;) {
        Unk6fe0e0Node *n = (Unk6fe0e0Node *)NuLstGetNext(g_unk029f429c, 0);
        while (n != 0) {
            if (n->tag == b && n->obj->key == a->key) {
                return n->obj;
            }
            n = (Unk6fe0e0Node *)NuLstGetNext(g_unk029f429c, (nulstnode_s *)n);
        }
        FUN_006fe010(a, b);
    }
}

// FUNCTION: LEGOINDY 0x006fe140
void NuMtlDestroy(MtlFlags *material) {
    material->in_use = 0;
    NuDisplayListDestroyMtl((Unk6f77e0Obj *)material);
    MtlVarRec *entry = (MtlVarRec *)NuLstGetNext(g_unk029f429c, 0);
    while (entry != 0) {
        MtlVarRec *next = (MtlVarRec *)NuLstGetNext(g_unk029f429c, (nulstnode_s *)entry);
        if (entry->original == material) {
            entry->material->in_use = 0;
            NuDisplayListDestroyMtl((Unk6f77e0Obj *)entry->material);
            NuLstFree((nulstnode_s *)entry);
        }
        entry = next;
    }
}

#include <string.h>

extern "C" void NuTexInitExPS(VARIPTR *buffer);

// FUNCTION: LEGOINDY 0x006fe1a0
void NuShaderMtlDescInit(char *m) {
    if (m == 0) {
        return;
    }
    memset(m, 0, 0x208);
    *(u32 *)(m + 0x1b8) |= 0x1000;
    *(f32 *)(m + 0x24) = 1.0f;
    *(u32 *)m = 0x1000;
    *(i32 *)(m + 0x14) = -1;
    *(u32 *)(m + 0x13c) |= 0x101;
    *(i32 *)(m + 0x10c) = -1;
    *(i32 *)(m + 0x110) = -1;
    *(i32 *)(m + 0x114) = -1;
    *(i32 *)(m + 0x118) = -1;
}

// FUNCTION: LEGOINDY 0x006fe200
void NuTexInitEx(VARIPTR *buffer, i32 count) {
    NUNATIVETEX **list;
    i32 *order;
    u32 a;
    g_unk029ef2fc = count;
    a = buffer->addr + 3;
    list = (NUNATIVETEX **)(a & ~3u);
    g_unk029f2308 = list;
    buffer->addr = (a & ~3u) + count * sizeof(*list);
    memset(list, 0, count * sizeof(*list));
    a = buffer->addr + 3;
    order = (i32 *)(a & ~3u);
    g_unk029f24ac = order;
    buffer->addr = (a & ~3u) + count * sizeof(*order);
    memset(order, 0, count * sizeof(*order));
    g_unk029e7428 = 0;
    NuTexInitExPS(buffer);
}

// Empty in the retail build (lives in pc/nutex_pc.cpp).
void NuTexUnk006bce50(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e);

// FUNCTION: LEGOINDY 0x006fe270
void FUN_006fe270(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e) {
    NuTexUnk006bce50(out, arg, a, b, c, d, e);
}

// FUNCTION: LEGOINDY 0x006fe2b0
i32 NuTexCreateNative(NUNATIVETEX *tex) {
    if (tex == NULL) {
        return 0;
    }
    for (i32 i = 0; i < g_unk029ef2fc; i++) {
        if (g_unk029f2308[i] == NULL) {
            i32 *ids = g_unk029f24ac;
            g_unk029f2308[i] = tex;
            i32 n = g_unk029e7428;
            ids[i] = n;
            g_unk029e7428 = n + 1;
            NuTexCreatePS(tex);
            return i + 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006fe310
i32 NuTexGetWidth(i32 tex_id) {
    NUNATIVETEX *tex = g_unk029f2308[tex_id - 1];
    return tex->width;
}

// FUNCTION: LEGOINDY 0x006fe330
i32 NuTexGetHeight(i32 tex_id) {
    NUNATIVETEX *tex = g_unk029f2308[tex_id - 1];
    return tex->height;
}

// FUNCTION: LEGOINDY 0x006fe350
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
    if (tex_id <= 0) {
        return 0;
    }
    return g_unk029f2308[tex_id - 1];
}

// FUNCTION: LEGOINDY 0x006fe370
void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
    if (tex_id <= 0) {
        return;
    }
    NUNATIVETEX *tex = g_unk029f2308[tex_id - 1];
    if (tex != 0) {
        tex->ref_count++;
    }
}

// FUNCTION: LEGOINDY 0x006fe390
void NuTexRemoveReference(i32 tex_id) {
    NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
    if (tex != 0) {
        --tex->ref_count;
    }
}

struct Unk00707770Scene {
    i32 *table;
    i32 count;
    NUNATIVETEX **texs;
};

// FUNCTION: LEGOINDY 0x006fe3b0
i32 NuTexGetRefCount(i32 tex_id) {
    NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
    if (tex != 0) {
        return tex->ref_count;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006fe3d0
int FUN_006fe3d0(Unk00707770Scene *scene, int id) {
    i32 index;
    i32 byte;
    i32 same;
    i32 tid = id;
    id = 0;
    u32 latest = 0;
    i32 slot = tid & 0x3fff;
    if ((tid & 0x4000) == 0) {
        return scene->table[tid];
    }
    for (index = 0; index != g_unk029ef2fc; ++index) {
        NUNATIVETEX *texture = g_unk029f2308[index];
        if (texture == NULL || texture->ref_count < 0) {
            continue;
        }
        same = 1;
        for (byte = 0; byte < 16; ++byte) {
            if (texture->checksum[byte] != scene->texs[slot]->checksum[byte]) {
                same = 0;
                break;
            }
        }
        if (same && (u32)g_unk029f24ac[index] > latest) {
            id = index + 1;
            latest = g_unk029f24ac[index];
        }
    }
    if (id != 0) {
        NuTexAddReference(id, 0);
        scene->table[slot] = id;
    }
    return id;
}

void NuTexDestroyPS(NUNATIVETEX *tex);

// FUNCTION: LEGOINDY 0x006fe4f0
void NuTexDestroy(i32 tex_id) {
    i32 index = tex_id - 1;
    if (NuTexGetRefCount(tex_id) <= 0) {
        NuTexDestroyPS(g_unk029f2308[index]);
        g_unk029f2308[index] = 0;
    } else {
        NUNATIVETEX *texture = g_unk029f2308[index];
        if (texture != 0) {
            --texture->ref_count;
        }
    }
}
struct nueffecttex_s;
// GLOBAL: LEGOINDY 0x009cbe10
extern i32 g_unk009cbe10;
// GLOBAL: LEGOINDY 0x009cbe14
extern i32 g_unk009cbe14;

extern void Unk_006bb340(i32 a, i32 b);

extern i32 Unk_006bb350(void);

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels, i32 format, i32 usage);

extern i32 FUN_006d1f80(nueffecttex_s *src);

// FUNCTION: LEGOINDY 0x006fe540
void FUN_006fe540(i32 a, i32 b) {
    Unk_006bb340(a, b);
    i32 w = g_unk009cbe10;
    i32 h = g_unk009cbe14;
    NudxFw_D3DBeginCriticalSection();
    nueffecttex_s *tex = NuEffectTexCreate2D(w, h, 1, 1, 1);
    NudxFw_D3DEndCriticalSection();
    Unk_006bb350();
    FUN_006d1f80(tex);
}

struct Unk_006fe5a0_Item {
    i32 value; // 0x0
    i32 f4;    // 0x4
    i32 refs;  // 0x8
};

struct Unk_006fe5a0_s {
    i32 index;                // 0x0
    Unk_006fe5a0_Item *items; // 0x4
    Unk_006fe5a0_s();
    i32 Get();
    Unk_006fe5a0_Item *Release();
};

// FUNCTION: LEGOINDY 0x006fe590
Unk_006fe5a0_s::Unk_006fe5a0_s() {
    index = -1;
    items = 0;
}

// FUNCTION: LEGOINDY 0x006fe5a0
i32 Unk_006fe5a0_s::Get() {
    return items[index].value;
}

// FUNCTION: LEGOINDY 0x006fe5b0
Unk_006fe5a0_Item *Unk_006fe5a0_s::Release() {
    i32 i = index;
    Unk_006fe5a0_Item *p = items;
    p[i].refs--;
    return &p[i];
}

struct Unk_006fe600_s {
    i32 index;                // 0x0
    Unk_006fe5a0_Item *items; // 0x4
    Unk_006fe600_s();
    void Set(i32 value);
    i32 Get();
    Unk_006fe5a0_Item *Release();
};

// FUNCTION: LEGOINDY 0x006fe5d0
Unk_006fe600_s::Unk_006fe600_s() {
    index = -1;
    items = 0;
}

// FUNCTION: LEGOINDY 0x006fe5e0
void Unk_006fe600_s::Set(i32 value) {
    items[index].value = value;
}

// FUNCTION: LEGOINDY 0x006fe600
i32 Unk_006fe600_s::Get() {
    return items[index].value;
}

// FUNCTION: LEGOINDY 0x006fe610
Unk_006fe5a0_Item *Unk_006fe600_s::Release() {
    i32 i = index;
    Unk_006fe5a0_Item *p = items;
    p[i].refs--;
    return &p[i];
}

// An object released through slot 4, then freed through slot 2.
struct Unk_lb1x007285a0_Obj {
    virtual void Unk00();
    virtual void Unk04();
    virtual void Destroy();
    virtual void Unk0c();
    virtual void Shutdown();
};

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x007285a0(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x007285d0(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x00728600(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x00728630(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x00728660(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x00728690(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x007286c0(Unk_lb1x007285a0_Obj **obj) {
    Unk_lb1x007285a0_Obj *p = *obj;
    if (p != 0) {
        p->Shutdown();
        p->Destroy();
        *obj = 0;
    }
}

// Shader program pools: 240 entries of 0x30 or 0x10 bytes, then one occupied
// bit per entry.
struct Unk_006fe7b0_s {
    u8 entries[240][0x30]; // 0x0
    u8 occupied[240 / 8];  // 0x2d00
    i32 f2d20;             // 0x2d20
    Unk_006fe7b0_s();
    i32 IsOccupied(i32 index);
    void SetOccupied(i32 index, bool set);
};

struct Unk_006fe7f0_s {
    u8 entries[240][0x10]; // 0x0
    u8 occupied[240 / 8];  // 0xf00
    i32 ff20;              // 0xf20
    Unk_006fe7f0_s();
};

// FUNCTION: LEGOINDY 0x006fe7b0
Unk_006fe7b0_s::Unk_006fe7b0_s() {
    memset(occupied, 0, sizeof(occupied));
    f2d20 = 0;
}

// FUNCTION: LEGOINDY 0x006fe7f0
Unk_006fe7f0_s::Unk_006fe7f0_s() {
    memset(occupied, 0, sizeof(occupied));
    ff20 = 0;
}

// Copied float by float (fld/fstp), not as dwords.
struct Vec4Copy006fe830 {
    f32 x, y, z, w;

    Vec4Copy006fe830 &operator=(const Vec4Copy006fe830 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

// FUNCTION: LEGOINDY 0x006fe830
void FUN_006fe830(Vec4Copy006fe830 *dst, Vec4Copy006fe830 *src, i32 n) {
    Vec4Copy006fe830 *end = src + n;
    while (src < end) {
        *dst++ = *src++;
    }
}

struct Unk_006fe900_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006fe900
i32 Unk_006fe900_s::Get() {
    return value >= 0;
}

struct Unk_006fe910_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006fe910
i32 Unk_006fe910_s::Get() {
    return value >= 0;
}

// FUNCTION: LEGOINDY 0x006fe920
i32 Unk_006fe7b0_s::IsOccupied(i32 index) {
    return ((i8)occupied[index >> 3] >> (index & 7)) & 1;
}

// from saga-pc nu3d_pc_includes.cpp POST_SHADER_PROGRAM_POOL
// FUNCTION: LEGOINDY 0x006fe940
void Unk_006fe7b0_s::SetOccupied(i32 index, bool set) {
    i32 bit = index & 7;
    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

// GLOBAL: LEGOINDY 0x0093b7d0
extern f32 g_unk0093b7d0[16];

// FUNCTION: LEGOINDY 0x006fe970
void __fastcall FUN_006fe970(f32 *dst) {
    NuMtxCopyRaw(dst, g_unk0093b7d0);
}

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern ANI3_BUFFER *globalbuffer;
extern i32 MaxAnimJoints;

void buildBitCountTable(void);
struct Unk6c17e0;

struct Unk72b080Buf {
    char pad0[8];
    Unk6c17e0 *f8;
    char padc[4];
    u8 *f10;
    u8 *f14;
    char pad18[0x44 - 0x18];
};

struct Unk701090 {
    char pad0[0x160];
    f32 minv[4];
    f32 maxv[4];
    char pad180[0x284 - 0x180];
    Unk72b080Buf *bufs[2];
    Unk6c17e0 *srcs[2];
    char pad294[0x2cc - 0x294];
    i32 f2cc;
    void Init(u32 *mem, u32 end);
};

struct Unk00586900Obj {
    void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

struct Unk005868d0Obj {
    void Fn();
};

Unk00586900Obj *Unk_00586890(i32 key);

struct Unk00701d50Obj {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[0x30 - 0x14];
    void *buf30[2]; // 0x30
    i32 f38;
    i32 f3c; // 0x3c
    u8 pad40[4];
    void *f44; // 0x44
    u8 pad48[0x74 - 0x48];
    u32 flags74;                // 0x74
    struct Unk00701d50Src *p78; // 0x78
};

struct Unk00701d50Src {
    u8 pad0[0x12c];
    void *f12c;
};

typedef struct ani3_playheader_s {
    i32 magic;
    i16 node_count; // 0x04
} ANI3_PLAYHEADER;

// The InstSurfEntry44 table entry (nuinstsurfgeom_gen.cpp).
struct InstSurfEntry44 {
    void *key;
    u32 pad4;
    i32 matrix_count; // 0x08
    u32 padc[2];
    NUMTX *matrices; // 0x14
    u32 pad18[3];
    i32 frame_stamp; // 0x24
    u32 pad28;
};

InstSurfEntry44 *FUN_006e1be0(void *key);

extern "C" void NuMemFreeFn(void *addr, const char *file, int line);

void NuMtxSetIdentity(numtx_s *m);

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

#include <stddef.h>
// GLOBAL: LEGOINDY 0x029ef2fc
extern i32 g_unk029ef2fc;

// FUNCTION: LEGOINDY 0x006fe4c0
i32 NuTexRegisterDimensions(NUNATIVETEX *tex) {
    for (i32 i = 0; i < g_unk029ef2fc; i++) {
        if (g_unk029f2308[i] == NULL) {
            g_unk029f2308[i] = tex;
            return i + 1;
        }
    }
    return 0;
}
// GLOBAL: LEGOINDY 0x029f429c
extern struct nulst_s *g_unk029f429c;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer, VARIPTR end, int alignment);

// FUNCTION: LEGOINDY 0x006fdfe0
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
    g_unk029f429c = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}

struct AnimFixHdr007023a0 {
    u32 magic;
    i16 curve_count;
    i16 node_count;
    char pad8[4];
    u32 curves;      // 0x0c
    u32 curve_types; // 0x10
    u32 node_flags;  // 0x14
};

struct AnimFixKeys007023a0 {
    u32 key_mask;
    u32 key_offsets;
    u32 key_data;
};

struct Fix0072c220C {
    int w0;
    u32 w4;
    u32 *w8;
    char c;
};

struct Fix0072c220B {
    int cnt;
    char pad4[4];
    u32 *arr;
};

struct Fix0072c220A {
    char pad0[4];
    u32 w4;
    i32 cnt;
    u32 *tab;
};

#include <float.h>

struct AnimSharedCurve0072c4a0 {
    u32 pad0;
    u8 *key_data;  // 0x04
    i32 key_count; // 0x08
    u32 padc;
};

struct AnimCurveSet007024b0 {
    i32 constant_count; // 0x00
    f32 *constants;     // 0x04
    void **curves;      // 0x08
    signed char count;  // 0x0c
};

struct AnimChunk007024b0 {
    i32 curve_set_count;                  // 0x00
    i32 shared_curve_count;               // 0x04
    AnimCurveSet007024b0 **curve_sets;    // 0x08
    void *curve_data;                     // 0x0c
    AnimSharedCurve0072c4a0 *shared_data; // 0x10
};

struct AnimData0072c4a0 {
    f32 duration;               // 0x00
    char *name;                 // 0x04
    i32 chunk_count;            // 0x08
    AnimChunk007024b0 **chunks; // 0x0c
    AnimChunk007024b0 *chunk_data[1];
};

typedef struct nuanimcurveset_s NUANIMCURVESET;

#define NUANIM_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuanim_gen.cpp"

struct Unk00708420Sub {
    char pad0[0x110];
    i32 f110;
};

struct Unk00708420Obj {
    i32 *ids;
    i32 count;
    NUNATIVETEX **tex;
    char pad0c[0x40 - 0xc];
    Unk00708420Sub **p40;
    char pad44[0x64 - 0x44];
    i32 key;
    char pad68[0x110 - 0x68];
    i32 f110;
};

struct InitMtl {
    u32 pad0[0x40 / 4];
    u32 f0 : 4;
    u32 f4 : 8;
    u32 f12 : 2;
    u32 f14 : 2;
    u32 f16 : 16;
    u8 pad44[0x2c0 - 0x44];
    u16 version;
};
