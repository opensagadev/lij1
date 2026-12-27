// nu2api/nu3d/unk_00701050.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <string.h>
#include "lb1/nu2api/nu3d/nutex.h"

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

typedef struct nugscn_s NUGSCN;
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

// Table counts and pointers of the scene being uploaded, cleared as one block.
struct SceneVideoResources {
    u16 vertex_buffer_count;
    void **vertex_buffers; // 0x04
    u16 index_buffer_count;
    void **index_buffers; // 0x0c
    u16 texture_count;
    void **textures; // 0x14
};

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

// GLOBAL: LEGOINDY 0x029f8b40
extern NuDynamicLight g_dynamicLights[20];
// GLOBAL: LEGOINDY 0x029e0a50
extern unsigned char g_dynamicLightUsed[20];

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

// from saga nu2api/nu3d/nu3d_includes.cpp
typedef struct nugscn_s NUGSCN;

#include <stddef.h>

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

#include <string.h>

struct Unk00707770Scene {
    i32 *table;
    i32 count;
    NUNATIVETEX **texs;
};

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

struct Unk_006fe600_s {
    i32 index;                // 0x0
    Unk_006fe5a0_Item *items; // 0x4
    Unk_006fe600_s();
    void Set(i32 value);
    i32 Get();
    Unk_006fe5a0_Item *Release();
};

// An object released through slot 4, then freed through slot 2.
struct Unk_lb1x007285a0_Obj {
    virtual void Unk00();
    virtual void Unk04();
    virtual void Destroy();
    virtual void Unk0c();
    virtual void Shutdown();
};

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

struct Unk_006fe900_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_006fe910_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00701050
void NuDynamicLight::destroy(NuDynamicLight *light) {
    for (int i = 0; i < 20; i++) {
        if (&g_dynamicLights[i] == light) {
            g_dynamicLightUsed[i] = 0;
        }
    }
}

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;
struct Unk6c17e0;

void FUN_006c17e0(Unk6c17e0 *o);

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

// FUNCTION: LEGOINDY 0x00701080
void Unk_00701080(void) {
}

// FUNCTION: LEGOINDY 0x00701090
void Unk701090::Init(u32 *mem, u32 end) {
    f2cc = 0;
    u8 *hdr = (u8 *)((*mem + 0xf) & 0xfffffff0);
    *mem = ((*mem + 0xf) & 0xfffffff0) + 0x20;
    u8 *base = (u8 *)((*mem + 0xf) & 0xfffffff0);
    *mem = ((*mem + 0xf) & 0xfffffff0) + 0x88;
    for (i32 i = 0; i < 2; i++, hdr += 0x10, base += 0x44) {
        bufs[i] = (Unk72b080Buf *)base;
        hdr[0] = 0x8d;
        *(u32 *)(hdr + 4) = 0;
        hdr[1] = 1;
        memset(bufs[i], 0, 0x44);
        bufs[i]->f10 = hdr;
        bufs[i]->f14 = hdr;
        bufs[i]->f8 = srcs[i];
        Unk72b080Buf *bf = bufs[i];
        FUN_006c17e0(bf->f8);
        bf->f14 = bf->f10;
    }
    minv[0] = 3.402823466e+38f;
    minv[1] = 3.402823466e+38f;
    minv[2] = 3.402823466e+38f;
    minv[3] = 3.402823466e+38f;
    maxv[0] = -3.402823466e+38f;
    maxv[1] = -3.402823466e+38f;
    maxv[2] = -3.402823466e+38f;
    maxv[3] = -3.402823466e+38f;
}

struct Unk00586900Obj {
    void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

struct Unk005868d0Obj {
    void Fn();
};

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

#include <stddef.h>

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
