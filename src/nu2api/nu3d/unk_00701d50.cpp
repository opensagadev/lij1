// nu2api/nu3d/unk_00701d50.cpp: ported from lb1 (tools/mapping/port.py).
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

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern i32 NuFileRead(i32 file, void *buf, i32 size);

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

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// GLOBAL: LEGOINDY 0x029f3b54
extern ANI3_BUFFER *globalbuffer;
// GLOBAL: LEGOINDY 0x029f3b44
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
// GLOBAL: LEGOINDY 0x029f3af4
extern i32 g_unk029f3af4;
// GLOBAL: LEGOINDY 0x029f51d4
extern i32 g_unk029f51d4;
// GLOBAL: LEGOINDY 0x029f7f00
extern f32 g_unk029f7f00[16];
// GLOBAL: LEGOINDY 0x00869690
extern i32 g_unk00869690;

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

// FUNCTION: LEGOINDY 0x00701d50
void FUN_00701d50(Unk00701d50Obj *obj) {
    __declspec(align(16)) f32 m[16];
    i32 n;
    i32 sz;
    Unk00586900Obj *o;

    if (g_unk029f3af4 != 0) {
        g_unk029f7f00[0] = 5.0f;
        g_unk029f7f00[1] = 5.0f;
        g_unk029f7f00[2] = -10.0f;
        g_unk029f7f00[3] = 1.0f;
        g_unk029f7f00[4] = -5.0f;
        g_unk029f7f00[6] = -5.0f;
        g_unk029f7f00[8] = -5.0f;
        g_unk029f7f00[9] = -5.0f;
        g_unk029f7f00[10] = -5.0f;
        g_unk029f7f00[13] = -5.0f;
        g_unk029f7f00[5] = 5.0f;
        g_unk029f7f00[12] = 5.0f;
        g_unk029f7f00[7] = 1.0f;
        g_unk029f7f00[11] = 1.0f;
        g_unk029f7f00[15] = 1.0f;
        g_unk029f7f00[14] = -10.0f;
        n = (obj->count + 7) / 8;
        sz = (((obj->count + 7) / 8) * 2 + 0xf) & ~0xf;
        {
            f32 *s = (f32 *)&g_unk00978450;
            m[0] = s[0];
            m[1] = s[1];
            m[2] = s[2];
            m[3] = s[3];
            m[4] = s[4];
            m[5] = s[5];
            m[6] = s[6];
            m[7] = s[7];
            m[8] = s[8];
            m[9] = s[9];
            m[10] = s[10];
            m[11] = s[11];
            m[12] = s[12];
            m[13] = s[13];
            m[14] = s[14];
            m[15] = s[15];
        }
        o = Unk_00586890(g_unk029f51d4);
        o->Add((i32)obj->buf30[(obj->flags74 >> 15) & 1], sz, 0, &obj->f3c, 4, 1, 1);
        o->Add((i32)((Unk00701d50Src *)obj->p78)->f12c, n, 0, &obj->count, 4, 1, 0);
        o->Add((i32)obj->f44, obj->f3c << 5, 0x100, &m, 0x40, 1, 0);
        o->Add((i32)g_unk029f7f00, 0x40, 0, &g_unk00869690, 4, 1, 0);
        ((Unk005868d0Obj *)o)->Fn();
    }
}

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

void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values, i32 node, char *curve_mask);
// GLOBAL: LEGOINDY 0x009738f8
extern i32 g_unk009738f8;
// GLOBAL: LEGOINDY 0x00ae05dc
extern u32 g_unk00ae05dc;
struct IsgKey;

i32 NuInstSurfGeom_Add(IsgKey *format);

i32 Unk_006e1aa0(void *key);

i32 FUN_006e1c20(IsgKey *format, void *palette, void *morph);

InstSurfEntry44 *FUN_006e1de0(void *key);

// FUNCTION: LEGOINDY 0x00701f40
i32 Unk_00701f40(IsgKey *format) {
    return NuInstSurfGeom_Add(format);
}

// FUNCTION: LEGOINDY 0x00701f50
i32 Unk_00701f50(void *key) {
    return Unk_006e1aa0(key);
}

// FUNCTION: LEGOINDY 0x00701f60
i32 Unk_00701f60(IsgKey *format, void *palette, void *morph) {
    return FUN_006e1c20(format, palette, morph);
}

// FUNCTION: LEGOINDY 0x00701f70
InstSurfEntry44 *Unk_00701f70(void *key) {
    return FUN_006e1de0(key);
}

// from saga-pc nu2api/nu3d_includes.cpp (NuInstSurfGeom::EvalAnim)
// FUNCTION: LEGOINDY 0x00701f80
i32 FUN_00701f80(void *format, ANI3_PLAYHEADER *animation, f32 frame) {
    if (format == NULL) {
        return 0;
    }
    i32 matrix_count = 1;
    if (animation != NULL) {
        matrix_count = animation->node_count + 1;
    }
    InstSurfEntry44 *geometry = FUN_006e1be0(format);
    if (geometry == NULL) {
        return 0;
    }
    if (matrix_count > geometry->matrix_count) {
        if (geometry->matrices != NULL) {
            NuMemFreeFn(geometry->matrices, "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x159);
        }
        geometry->matrix_count = matrix_count;
        geometry->matrices = (NUMTX *)NuMemAllocFn(matrix_count * 3 * sizeof(NUMTX),
                                                   "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x15c);
        if (geometry->matrices == NULL) {
            geometry->matrix_count = 0;
            return 0;
        }
    }
    NuMtxSetIdentity(&geometry->matrices[0]);
    NuMtxSetIdentity(&geometry->matrices[1]);
    NuMtxSetIdentity(&geometry->matrices[2]);
    if (g_unk009738f8 != 0 && geometry->frame_stamp < (i32)g_unk00ae05dc && animation != NULL) {
        for (i32 node = 0; node < animation->node_count; ++node) {
            f32 curves[9];
            ANI_Ani3ExtractAllNodeCurves(animation, frame, curves, node, NULL);
            for (i32 axis = 0; axis < 3; ++axis) {
                NUVEC basis[3];
                basis[2].x = curves[axis * 3];
                basis[2].y = curves[axis * 3 + 1];
                basis[2].z = curves[axis * 3 + 2];
                basis[0].x = 1.0f;
                basis[0].y = basis[0].z = 0.0f;
                NuVecNorm(&basis[2], &basis[2]);
                NuVecCross(&basis[1], &basis[2], &basis[0]);
                NuVecNorm(&basis[1], &basis[1]);
                NuVecCross(&basis[0], &basis[1], &basis[2]);
                NuMtxSetIdentity(&geometry->matrices[(node + 1) * 3 + axis]);
                geometry->matrices[(node + 1) * 3 + axis].m00 = basis[0].x;
                geometry->matrices[(node + 1) * 3 + axis].m01 = basis[0].y;
                geometry->matrices[(node + 1) * 3 + axis].m02 = basis[0].z;
                geometry->matrices[(node + 1) * 3 + axis].m10 = basis[1].x;
                geometry->matrices[(node + 1) * 3 + axis].m11 = basis[1].y;
                geometry->matrices[(node + 1) * 3 + axis].m12 = basis[1].z;
                geometry->matrices[(node + 1) * 3 + axis].m20 = basis[2].x;
                geometry->matrices[(node + 1) * 3 + axis].m21 = basis[2].y;
                geometry->matrices[(node + 1) * 3 + axis].m22 = basis[2].z;
            }
        }
    }
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007021d0
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
    ANI3_BUFFER *header;
    buildBitCountTable();
    MaxAnimJoints = max_joints;

    header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
    buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
    header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
    buffer->addr = ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
    header->joint_flags = buffer->u8_ptr;
    buffer->addr += (u32)max_joints;
    header->max_joints = (i16)max_joints;
    header->joint_count = 0;
    globalbuffer = header;
}

#include <stddef.h>
// GLOBAL: LEGOINDY 0x029f3b3c
extern i32 g_unk029f3b3c;

void FUN_006e3140(void *a, u32 base, u32 extra);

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

// Not paired with a LIJ1 address: the functions here need it.
static inline void AnimFixReloc0072c390(u32 &value, u32 delta) {
    value = value != 0 ? value + delta : 0;
}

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

// FUNCTION: LEGOINDY 0x00702230
Fix0072c220A *FUN_00702230(Fix0072c220A *a, u32 base) {
    if (g_unk029f3b3c == 0) {
        buildBitCountTable();
    }
    if (a != NULL) {
        a = (Fix0072c220A *)((u32)a + base);
    } else {
        a = 0;
    }
    a->w4 = a->w4 ? a->w4 + base : 0;
    a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
    if (a->tab != NULL) {
        for (i32 i = 0; i < a->cnt; i++) {
            u32 *t = &a->tab[i];
            *t = a->tab[i] ? *t + base : 0;
            if (a->tab[i] != 0) {
                Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
                b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
                if (b->arr != NULL) {
                    for (i32 j = 0; j < b->cnt; j++) {
                        u32 *u = &b->arr[j];
                        *u = b->arr[j] ? *u + base : 0;
                        if (b->arr[j] != 0) {
                            Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
                            c->w4 = c->w4 ? c->w4 + base : 0;
                            c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
                            if (c->w8 != NULL) {
                                for (i32 k = 0; k < c->c; k++) {
                                    u32 *v = &c->w8[k];
                                    *v = c->w8[k] ? *v + base : 0;
                                    if (c->w8[k] != 0) {
                                        u32 *d = (u32 *)c->w8[k];
                                        d[1] = d[1] ? d[1] + base : 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return a;
}

// FUNCTION: LEGOINDY 0x007023a0
AnimFixHdr007023a0 *FUN_007023a0(AnimFixHdr007023a0 *data, u32 delta, i32 external_delta, u32 flags) {
    AnimFixHdr007023a0 *anim;
    AnimFixKeys007023a0 **slot;
    i32 curve_count;
    i32 curve_index;

    if (g_unk029f3b3c == 0) {
        buildBitCountTable();
    }
    data = data != NULL ? (AnimFixHdr007023a0 *)((u32)data + delta) : NULL;
    anim = data;
    if (anim != NULL) {
        if ((anim->magic & 0xffffff00) == 0x414e4900) {
            if (external_delta != 0) {
                FUN_006e3140(anim, delta, flags);
            } else {
                FUN_006e3140(anim, (u32)anim, flags);
            }
            return anim;
        }
        anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
        anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
        anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
        curve_count = anim->node_count * anim->curve_count;
        for (curve_index = 0; curve_index < curve_count; ++curve_index) {
            if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
                slot = &((AnimFixKeys007023a0 **)anim->curves)[curve_index];
                AnimFixReloc0072c390(*(u32 *)slot, delta);
                AnimFixKeys007023a0 *keys = *slot;
                keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
                keys = *slot;
                keys->key_offsets = keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
                keys = *slot;
                keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
            }
        }
    }
    return anim;
}

#include <float.h>

i32 NuFileReadInt(int file);

f32 NuFileReadFloat(int file);

u8 NuFileReadUnsignedChar(int file);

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

NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count);

#define NUANIM_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuanim_gen.cpp"

// Not paired with a LIJ1 address: the functions here need it.
static inline AnimChunk007024b0 *AnimChunkCreate0072c4a0(int curve_set_count) {
    AnimChunk007024b0 *chunk = (AnimChunk007024b0 *)NuMemAllocFn(sizeof(AnimChunk007024b0), NUANIM_FILE, 0x51d);
    memset(chunk, 0, sizeof(AnimChunk007024b0));
    chunk->curve_set_count = curve_set_count;
    chunk->curve_sets = (AnimCurveSet007024b0 **)NuMemAllocFn(curve_set_count * sizeof(void *), NUANIM_FILE, 0x521);
    memset(chunk->curve_sets, 0, curve_set_count * sizeof(void *));
    return chunk;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline AnimData0072c4a0 *AnimDataCreate0072c4a0(int chunk_count) {
    unsigned int size = chunk_count * sizeof(void *) + 0x10;
    AnimData0072c4a0 *animation = (AnimData0072c4a0 *)NuMemAllocFn(size, NUANIM_FILE, 0x530);
    memset(animation, 0, size);
    animation->chunks = animation->chunk_data;
    animation->chunk_count = chunk_count;
    return animation;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007024b0
void *_NuAnimDataRead(int file) {
    char *name;
    i32 name_size;
    f32 duration;
    AnimData0072c4a0 *animation;
    i32 chunk_index;

    if (g_unk029f3b3c == 0) {
        buildBitCountTable();
    }

    name_size = NuFileReadInt(file);
    if (name_size != 0) {
        name = (char *)NuMemAllocFn(name_size, NUANIM_FILE, 0x4b4);
        NuFileRead(file, name, name_size);
    } else {
        name = NULL;
    }

    duration = NuFileReadFloat(file);
    animation = AnimDataCreate0072c4a0(NuFileReadInt(file));
    animation->duration = duration;
    animation->name = name;

    for (chunk_index = 0; chunk_index < animation->chunk_count; ++chunk_index) {
        i32 curve_set_count = NuFileReadInt(file);
        AnimChunk007024b0 *chunk;
        i32 count;
        i32 set_index;
        AnimSharedCurve0072c4a0 *shared_cursor;
        u8 *curve_data_cursor;

        animation->chunks[chunk_index] = AnimChunkCreate0072c4a0(curve_set_count);
        chunk = animation->chunks[chunk_index];
        chunk->curve_set_count = curve_set_count;

        count = NuFileReadInt(file);
        if (count != 0) {
            chunk->curve_data = NuMemAllocFn(count * 0x10, NUANIM_FILE, 0x4ce);
            NuFileRead(file, chunk->curve_data, count * 0x10);
        } else {
            chunk->curve_data = NULL;
        }
        curve_data_cursor = (u8 *)chunk->curve_data;

        count = NuFileReadInt(file);
        if (count != 0) {
            chunk->shared_data = (AnimSharedCurve0072c4a0 *)NuMemAllocFn(count * 0x10, NUANIM_FILE, 0x4db);
            NuFileRead(file, chunk->shared_data, count * 0x10);
        } else {
            chunk->shared_data = NULL;
        }

        for (set_index = 0; set_index < curve_set_count; ++set_index) {
            i32 curve_count = (signed char)NuFileReadUnsignedChar(file);
            if (curve_count != 0) {
                i32 curve_index;
                chunk->curve_sets[set_index] = (AnimCurveSet007024b0 *)NuAnimCurveSetCreate(curve_count);
                chunk->curve_sets[set_index]->constant_count = NuFileReadInt(file);
                for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count; ++curve_index) {
                    chunk->curve_sets[set_index]->constants[curve_index] = NuFileReadFloat(file);
                }
            }
        }

        shared_cursor = chunk->shared_data;
        for (set_index = 0; set_index < chunk->curve_set_count; ++set_index) {
            i32 curve_index;
            if (chunk->curve_sets[set_index] == NULL) {
                continue;
            }
            for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count; ++curve_index) {
                AnimCurveSet007024b0 *curve_set = chunk->curve_sets[set_index];
                if (curve_set->constants[curve_index] == (f64)FLT_MAX) {
                    AnimSharedCurve0072c4a0 *shared_curve = shared_cursor;
                    curve_set->curves[curve_index] = shared_curve;
                    ++chunk->shared_curve_count;
                    shared_curve->key_data = curve_data_cursor;
                    curve_data_cursor += (u32)shared_curve->key_count << 4;
                    ++shared_cursor;
                }
            }
        }
    }
    return animation;
}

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
