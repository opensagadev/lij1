// nu2api/nu3d_includes.cpp: ported from saga-pc (tools/mapping/port.py).
#include "nu2api/nucore/NuDynamicLight.h"

#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {}

/* The engine's C++ vector and matrix wrappers (the editor registers its types as "NuVec" and
 * "NuMtx"); this unit keeps the out-of-line copies of their members. */
struct NuMtx : NUMTX {
    NuMtx();
    NuMtx Inverse();
    NuMtx Multiply(NuMtx &other);
};

struct NuVec : NUVEC {
    NuVec();
    NuVec(f32 value);
    NuVec(f32 x, f32 y, f32 z);
    NuVec(const NuVec &other);
    NuVec(const NUVEC &other);
    NuVec &operator=(const NuVec &other);
    NuVec TransformH(NuMtx &matrix);
    NuVec operator/(const NuVec &other) const;
    NuVec operator-() const;
    f32 LengthSquared() const;
};

extern "C" {
    typedef struct NuAnimDataPrefixView { // size 0x18

        union { // size 0x4
            i32 magic;
            f32 legacy_end_frame;
        } first_word; // 0x00

        u8 unknown_04[6];       // 0x04
        u16 first_frame;        // 0x0a
        u16 unknown_0c;         // 0x0c
        u16 frame_count;        // 0x0e
        u8 unknown_10[6];       // 0x10
        u16 declared_end_frame; // 0x16
    } NuAnimDataPrefixView;

    typedef struct NuAnimReadSharedCurve { // size 0x10
        u32 unknown_00;                    // 0x0
        void *key_data;                    // 0x4
        i32 key_count;                     // 0x8
        u32 unknown_0c;                    // 0xc
    } NuAnimReadSharedCurve;

    typedef struct NuAnimReadCurveSet { // size 0x10
        i32 constant_count;             // 0x0
        f32 *constants;                 // 0x4
        void **curves;                  // 0x8
        i8 curve_count;                 // 0xc
        u8 unknown_0d[3];               // 0xd
    } NuAnimReadCurveSet;

    typedef struct NuAnimReadChunk {          // size 0x14
        i32 curve_set_count;                  // 0x00
        i32 shared_curve_count;               // 0x04
        NuAnimReadCurveSet **curve_sets;      // 0x08
        void *curve_data;                     // 0x0c
        NuAnimReadSharedCurve *shared_curves; // 0x10
    } NuAnimReadChunk;

    typedef struct NuAnimReadData {        // size 0x14
        f32 duration;                      // 0x00
        char *name;                        // 0x04
        i32 chunk_count;                   // 0x08
        NuAnimReadChunk **chunks;          // 0x0c
        NuAnimReadChunk *chunk_storage[1]; // 0x10
    } NuAnimReadData;

    typedef struct NuAnimData2CurveDataPrefix { // size 0xc
        u32 *key_mask;                          // 0x0
        u16 *key_offsets;                       // 0x4
        void *key_data;                         // 0x8
    } NuAnimData2CurveDataPrefix;

    typedef struct NuAnimData2Curve {
        NuAnimData2CurveDataPrefix *curve_data;
    } NuAnimData2Curve;

    typedef struct NuAnimData2Prefix { // size 0x18

        union { // size 0x4
            f32 duration;
            u32 magic;
        } first_word; // 0x00

        i16 node_count;           // 0x04
        i16 curve_count;          // 0x06
        i16 chunk_count;          // 0x08
        u16 unknown_0a;           // 0x0a
        NuAnimData2Curve *curves; // 0x0c
        u8 *curve_types;          // 0x10
        u8 *node_flags;           // 0x14
    } NuAnimData2Prefix;

    /* The relocation buffer holds 32-bit address/offset words before fixup. */
    typedef struct NuAnimData2RelocCurve { // size 0x4
        u32 curve_data;                    // 0x0
    } NuAnimData2RelocCurve;

    typedef struct NuAnimData2RelocKeys { // size 0xc
        u32 key_mask;                     // 0x0
        u32 key_offsets;                  // 0x4
        u32 key_data;                     // 0x8
    } NuAnimData2RelocKeys;

    typedef struct NuAnimData2RelocHeader { // size 0x18
        u32 magic;                          // 0x00
        i16 node_count;                     // 0x04
        i16 curve_count;                    // 0x06
        i16 chunk_count;                    // 0x08
        u16 unknown_0a;                     // 0x0a
        u32 curves;                         // 0x0c
        u32 curve_types;                    // 0x10
        u32 node_flags;                     // 0x14
    } NuAnimData2RelocHeader;

    typedef struct NuAnimData2FileHeader { // size 0xc
        u32 size;                          // 0x0
        u32 relocation_base;               // 0x4
        void *animation;                   // 0x8
    } NuAnimData2FileHeader;

    typedef struct ANIMATION_PACK_HEADER { // size 0x8
        u32 first_word;                    // 0x0
        i32 format_tag;                    // 0x4
    } ANIMATION_PACK_HEADER;

    typedef struct PCCurveFullKey { // size 0x10
        f32 frame;                  // 0x0
        f32 inverse_duration;       // 0x4
        f32 value;                  // 0x8
        f32 tangent;                // 0xc
    } PCCurveFullKey;

    typedef struct PCCurvePacked6Key { // size 0x6
        i16 value;                     // 0x0
        i8 tangent;                    // 0x2
        u8 unused;                     // 0x3
        u16 frame;                     // 0x4
    } PCCurvePacked6Key;

    typedef struct PCCurvePacked4Key { // size 0x4
        i16 value;                     // 0x0
        i8 tangent;                    // 0x2
        u8 frame;                      // 0x3
    } PCCurvePacked4Key;

    typedef struct PCCurvePacked6 { // size 0x14
        f32 tangent_scale;          // 0x00
        f32 value_scale;            // 0x04
        f32 value_offset;           // 0x08
        PCCurvePacked6Key keys[1];  // 0x0c
    } PCCurvePacked6;

    typedef struct PCCurvePacked4 { // size 0xc
        f32 tangent_scale;          // 0x0
        f32 value_scale;            // 0x4
        PCCurvePacked4Key keys[1];  // 0x8
    } PCCurvePacked4;

    typedef struct PCCurveScaled4 { // size 0x14
        f32 tangent_scale;          // 0x00
        f32 value_scale;            // 0x04
        f32 value_offset;           // 0x08
        f32 time_scale;             // 0x0c
        PCCurvePacked4Key keys[1];  // 0x10
    } PCCurveScaled4;

    typedef struct PCCurveStepKey { // size 0x8
        f32 value;                  // 0x0
        u32 unused;                 // 0x4
    } PCCurveStepKey;

    typedef union PCCurveValues {
        PCCurveFullKey *full;
        PCCurvePacked6 *packed6;
        PCCurvePacked4 *packed4;
        PCCurveScaled4 *scaled4;
        PCCurveStepKey *step;
    } PCCurveValues;

    typedef struct PCCurveBlock { // size 0xc
        u32 *chunk_bits;          // 0x0
        u16 *chunk_starts;        // 0x4
        PCCurveValues values;     // 0x8
    } PCCurveBlock;

    typedef struct font_stream_anchor_s { // size 0x5
        u8 prefix[4];                     // 0x0
        u8 stream_anchor;                 // 0x4
    } FONT_STREAM_ANCHOR;

    typedef struct FONT_PTR_BLOCK { // size 0x8
        VUFNT *font;                // 0x0
        void *texture;              // 0x4
    } FONT_PTR_BLOCK;

    typedef struct SCENE_ANIMATION_LOOKUP_ALLOCATION { // size 0x10
        i32 references;                                // 0x0
        NUGSCN_ANIM_LOOKUP first;                      // 0x4
    } SCENE_ANIMATION_LOOKUP_ALLOCATION;

    typedef struct SCENE_SPECIAL_TRANSFORM { // size 0xd0
        u8 unknown_00[0x40];                 // 0x00
        NUMTX draw_matrix;                   // 0x40
        u8 unknown_80[0x38];                 // 0x80
        u32 flags;                           // 0xb8
        u8 unknown_bc[0x14];                 // 0xbc
    } SCENE_SPECIAL_TRANSFORM;

    typedef NURND_VERTEX2D PORTAL_LINE_VERTEX;

    typedef struct PC_MATERIAL_VARIANT_RECORD PC_MATERIAL_VARIANT_RECORD;

    struct PC_MATERIAL_VARIANT_RECORD {       // size 0xc
        NUMTL *material;                      // 0x0
        NUMTL *original;                      // 0x4
        NUVERTEXDESCRIPTOR vertex_descriptor; // 0x8
    };

    typedef struct nuvisioctreenode_s {         // size 0x5c
        NUVEC minimum;                          // 0x00
        f32 minimum_w;                          // 0x0c
        NUVEC maximum;                          // 0x10
        f32 maximum_w;                          // 0x1c
        struct nuvisioctreenode_s *children[8]; // 0x20
        i32 child_count;                        // 0x40
        i32 inside_count;                       // 0x44
        i32 *inside_instances;                  // 0x48
        i32 partial_count;                      // 0x4c
        i32 *partial_instances;                 // 0x50
        u32 unknown_54;                         // 0x54
        f32 far_clip;                           // 0x58
    } NUVISIOCTREENODE;

    typedef struct nuvisioctree_s {
        NUVISIOCTREENODE *root;
    } NUVISIOCTREE;

    typedef struct octree_stack_entry_s {
        NUVISIOCTREENODE *node;
        i32 next_child;
    } OCTREE_STACK_ENTRY;
}

typedef struct display_scene_name_s { // size 0x4
    const char *name;                 // 0x0
} DISPLAY_SCENE_NAME;

extern "C" {}
extern "C" {
    typedef struct NUVIEWPORT2 { // size 0x40
        f32 x;                   // 0x00
        f32 y;                   // 0x04
        f32 width;               // 0x08
        f32 height;              // 0x0c
        f32 min_z;               // 0x10
        f32 max_z;               // 0x14
        f32 center_x;            // 0x18
        f32 center_y;            // 0x1c
        f32 clip_min_x;          // 0x20
        f32 clip_min_y;          // 0x24
        f32 clip_max_x;          // 0x28
        f32 clip_max_y;          // 0x2c
        f32 projection_scale_x;  // 0x30
        f32 projection_scale_y;  // 0x34
        f32 scissor_scale_x;     // 0x38
        f32 scissor_scale_y;     // 0x3c
    } NUVIEWPORT2;
}
extern "C" {
    /* A record that names a texture file 16 bytes in; only the name is read. */
    struct NUTEXNAMERECORD { // size 0x30
        u8 unknown_00[0x10]; // 0x00
        char name[0x20];     // 0x10 a file name; its full length is not known
    };

    typedef struct SCENE_INGEST_PTR_BLOCK { // size 0x8
        u32 table_relative_offset;          // 0x0
        NUGSCN *scene;                      // 0x4
    } SCENE_INGEST_PTR_BLOCK;

    typedef struct SCENE_INGEST_FILE_HEADER { // size 0x8
        u8 unknown_00[8];                     // 0x0
    } SCENE_INGEST_FILE_HEADER;

    typedef struct SCENE_INGEST_SCENE_HEADER { // size 0x10
        i32 version;                           // 0x0
        u8 unknown_04[0xc];                    // 0x4
    } SCENE_INGEST_SCENE_HEADER;

    typedef struct SCENE_INGEST_FILE {        // size 0x20
        SCENE_INGEST_FILE_HEADER file;        // 0x00
        SCENE_INGEST_SCENE_HEADER header;     // 0x08
        SCENE_INGEST_PTR_BLOCK pointer_block; // 0x18
    } SCENE_INGEST_FILE;

    typedef struct SCENE_INGEST_TEXTURE_ANIMATION {      // size 0x20
        struct SCENE_INGEST_TEXTURE_ANIMATION *next;     // 0x00
        struct SCENE_INGEST_TEXTURE_ANIMATION *previous; // 0x04
        u16 *texture_ids;                                // 0x08
        i16 texture_count;                               // 0x0c
        u8 flags;                                        // 0x0e
        u8 reserved_0f;                                  // 0x0f
        NUMTL *material;                                 // 0x10
        PC_TEXTURE_ANIM_ENV *environment;                // 0x14
        char *name;                                      // 0x18
        char *program_name;                              // 0x1c
    } SCENE_INGEST_TEXTURE_ANIMATION;

    typedef struct SCENE_INGEST_TEXTURE_PROGRAM {      // size 0x28
        struct SCENE_INGEST_TEXTURE_PROGRAM *next;     // 0x00
        struct SCENE_INGEST_TEXTURE_PROGRAM *previous; // 0x04
        char name[32];                                 // 0x08
    } SCENE_INGEST_TEXTURE_PROGRAM;

    typedef struct visibility_occlusion_grid_s { // size 0x30
        u32 unknown_00;                          // 0x00
        i32 width;                               // 0x04
        f32 min_x;                               // 0x08
        f32 max_x;                               // 0x0c
        f32 min_z;                               // 0x10
        f32 max_z;                               // 0x14
        f32 scale_x;                             // 0x18
        f32 scale_z;                             // 0x1c
        i32 mode;                                // 0x20
        u32 output_size;                         // 0x24
        u32 unknown_28;                          // 0x28
        u8 **cells;                              // 0x2c
    } VISIBILITY_OCCLUSION_GRID;

    typedef union visibility_tree_flag_word_u { // size 0x4
        u32 word;

        struct {                   // size 0x4
            u32 : 4;               // 0x0:0
            u32 instance_tree : 1; // 0x0:4
            u32 : 27;              // 0x0:5
        } bits;
    } VISIBILITY_TREE_FLAG_WORD;

    typedef struct nuvisiboxtreenode_s { // size 0x20
        NUVEC minimum;                   // 0x00
        NUVEC maximum;                   // 0x0c
        u16 children[2];                 // 0x18
        u16 instance_count;              // 0x1c
        u16 first_instance;              // 0x1e
    } NUVISIBOXTREENODE;

    typedef struct nuvisiboxtree_s { // size 0x1c
        u32 unknown_00;              // 0x00
        u32 root_count;              // 0x04
        u32 *roots;                  // 0x08
        f32 *far_clip;               // 0x0c
        u16 *instances;              // 0x10
        u32 unknown_14;              // 0x14
        NUVISIBOXTREENODE *nodes;    // 0x18
    } NUVISIBOXTREE;

    typedef struct nuboxtreevisibility_s { // size 0x2c
        i32 instance_count;                // 0x00
        u32 unknown_04;                    // 0x04
        NUVISIBOXTREE *tree;               // 0x08
        u32 unknown_0c[5];                 // 0x0c
        u8 *clip_results;                  // 0x20
        u32 unknown_24;                    // 0x24
        u32 state;                         // 0x28
    } NUBOXTREEVISIBILITY;

    typedef struct visibility_tree_node_s { // size 0xc
        u16 bounds_index;                   // 0x0
        u16 subtree_instance_count;         // 0x2
        u16 child_count;                    // 0x4
        u16 child_first;                    // 0x6
        u16 instance_count;                 // 0x8
        u16 instance_first;                 // 0xa
    } VISIBILITY_TREE_NODE;

    typedef struct visibility_tree_bounds_s { // size 0x20
        NUVEC center;                         // 0x00
        u8 unknown_0c[4];                     // 0x0c
        NUVEC extent;                         // 0x10
        u8 unknown_1c[4];                     // 0x1c
    } VISIBILITY_TREE_BOUNDS;

    typedef struct visibility_instance_tree_s {  // size 0x28
        u8 unknown_00[8];                        // 0x00
        u16 *instance_ids;                       // 0x08
        VISIBILITY_TREE_BOUNDS *instance_bounds; // 0x0c
        u8 unknown_10[4];                        // 0x10
        VISIBILITY_TREE_NODE *nodes;             // 0x14
        VISIBILITY_TREE_BOUNDS *node_bounds;     // 0x18
        u16 root_count;                          // 0x1c
        u8 unknown_1e[2];                        // 0x1e
        u16 *root_indices;                       // 0x20
        f32 *root_far_distance;                  // 0x24
    } VISIBILITY_INSTANCE_TREE;

    typedef struct visibility_extent_scratch_s { // size 0x10
        NUVEC xyz;                               // 0x0
        f32 w;                                   // 0xc
    } VISIBILITY_EXTENT_SCRATCH;
}

/* ECX=input, stack=output; EAX returns output. */
struct PC_POST_SHADOW_VECTOR : NUVEC {
    f32 VectorLength() const;
    NUVEC *Normalize(NUVEC *out) const;
};

extern "C" {}

/* Stencil shadow-volume arena vertex: D3DDECLTYPE_FLOAT3 position and D3DCOLOR. */
typedef struct RENDERER_ARENA_VERTEX { // size 0x10
    NUVEC position;                    // 0x0
    u32 colour;                        // 0xc
} RENDERER_ARENA_VERTEX;

/* Shadow outline records: a direction or point with a count (or a -1 marker in the arena) in the fourth word. */
typedef union pc_shadow_edge_u { // size 0x10

    struct {       // size 0x10
        NUVEC v;   // 0x0
        i32 count; // 0xc
    };

    NUVEC4 vector;
} PC_SHADOW_EDGE;

/* Shadow cylinder records: a centre, the axis and two side vectors in object space. Bit 0 of the first word selects a
 * rounded (capsule) outline instead of a box. */
typedef struct PC_SHADOW_CYLINDER { // size 0x40

    union { // size 0xc
        NUVEC centre;
        u32 flags;
    }; // 0x00

    NUVEC axis;        // 0x0c
    NUVEC side;        // 0x18
    f32 unknown_24;    // 0x24
    NUVEC up;          // 0x28
    f32 unknown_34[3]; // 0x34
} PC_SHADOW_CYLINDER;

/* Third hierarchy shadow shape: an outline of edge groups and their points. */
typedef struct PC_SHADOW_EDGE_SET {
    PC_SHADOW_EDGE *groups;
    PC_SHADOW_EDGE *points;
} PC_SHADOW_EDGE_SET;

typedef struct NULINEVERTEX2D { // size 0x1c
    f32 x;                      // 0x00
    f32 y;                      // 0x04
    f32 unused[2];              // 0x08
    i32 colour;                 // 0x10
    f32 u;                      // 0x14
    f32 v;                      // 0x18
} NULINEVERTEX2D;

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesVuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesVecAdd(NUVEC &sum, const NUVEC &a, const NUVEC &b) {
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesVecScale(NUVEC &product, const NUVEC &v, f32 scale) {
    product.x = v.x * scale;
    product.y = v.y * scale;
    product.z = v.z * scale;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesVecNeg(NUVEC *destination, const NUVEC *source) {
    destination->x = -source->x;
    destination->y = -source->y;
    destination->z = -source->z;
}

inline VuVec &VuVec::operator=(const VuVec &other) {
    Nu3dIncludesVuVecCopy(*this, other);
    return *this;
}

extern "C" {}
extern "C" {}
extern "C" {
    // noinline: the original calls NuAnimMtxCopyPrivate out of line from NuAnimBuffEvaluate_3; VC8 would inline it
    // there.
    // Not paired with a LIJ1 address: the functions here need it.
    static __declspec(noinline) void NuAnimMtxCopyPrivate(NUMTX *destination, const NUMTX *source) {
        destination->m00 = source->m00;
        destination->m01 = source->m01;
        destination->m02 = source->m02;
        destination->m03 = source->m03;
        destination->m10 = source->m10;
        destination->m11 = source->m11;
        destination->m12 = source->m12;
        destination->m13 = source->m13;
        destination->m20 = source->m20;
        destination->m21 = source->m21;
        destination->m22 = source->m22;
        destination->m23 = source->m23;
        destination->m30 = source->m30;
        destination->m31 = source->m31;
        destination->m32 = source->m32;
        destination->m33 = source->m33;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec::VuVec(const VuVec *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec::VuVec(const NUVEC4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuMtx &VuMtx::operator=(const NUMTX &other) {
    NuAnimMtxCopyPrivate(&matrix, &other);
    return *this;
}

extern "C" {}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec VuVec::operator*(f32 scale) const {
    VuVec product;
    Nu3dIncludesVecScale(product.xyz, xyz, scale);
    return product;
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec VuVec::operator*(i32 scale) const {
    VuVec product;
    Nu3dIncludesVecScale(product.xyz, xyz, scale);
    return product;
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec VuVec::operator+(const VuVec &other) const {
    VuVec sum;
    Nu3dIncludesVecAdd(sum.xyz, xyz, other.xyz);
    return sum;
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec VuVec::operator-(const VuVec &other) const {
    VuVec difference;
    Nu3dIncludesVecSub(difference.xyz, xyz, other.xyz);
    return difference;
}

inline VuVec &VuVec::operator+=(const VuVec &other) {
    Nu3dIncludesVecAdd(xyz, xyz, other.xyz);
    return *this;
}

inline VuVec &VuVec::operator*=(f32 scale) {
    Nu3dIncludesVecScale(xyz, xyz, scale);
    return *this;
}

inline VuVec &VuVec::operator/=(f32 scale) {
    return *this *= 1.0f / scale;
}

inline VuVec &VuVec::operator-=(const VuVec &other) {
    Nu3dIncludesVecSub(xyz, xyz, other.xyz);
    return *this;
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec VuVec::operator-() const {
    VuVec result;
    Nu3dIncludesVecNeg(&result.xyz, &xyz);
    result.w = 1.0f;
    return result;
}

// Not paired with a LIJ1 address: the functions here need it.
inline VuVec operator*(f32 scale, const VuVec &v) {
    VuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

extern "C" {}
extern "C" {}
extern "C" {}
/* Bound by the post filters only; private to this unit, so the program is passed in ESI. */
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

NuVec &NuVec::operator=(const NuVec &other) {
    NUVEC::operator=(other);
    return *this;
}

extern "C" {}
extern "C" {}

nurndrlightrecord_s &nurndrlightrecord_s::operator=(const nurndrlightrecord_s &other) {
    i32 i;
    view = other.view;
    projection = other.projection;
    shadow_matrix = other.shadow_matrix;
    texture_matrix = other.texture_matrix;
    parameter_100 = other.parameter_100;
    parameter_104 = other.parameter_104;
    parameter_108 = other.parameter_108;
    parameter_10c = other.parameter_10c;
    parameter_110 = other.parameter_110;
    for (i = 0; i < 8; ++i) {
        corners[i].x = other.corners[i].x;
        corners[i].y = other.corners[i].y;
        corners[i].z = other.corners[i].z;
        corners[i].w = other.corners[i].w;
    }
    for (i = 0; i < 12; ++i) {
        const NUVEC4 *source = &other.planes[i];
        NUVEC4 *target = &planes[i];
        target->x = source->x;
        target->y = source->y;
        target->z = source->z;
        target->w = source->w;
    }
    shadow_plane_count = other.shadow_plane_count;
    far_plane.x = other.far_plane.x;
    far_plane.y = other.far_plane.y;
    far_plane.z = other.far_plane.z;
    far_plane.w = other.far_plane.w;
    endpoint0.x = other.endpoint0.x;
    endpoint0.y = other.endpoint0.y;
    endpoint0.z = other.endpoint0.z;
    endpoint0.w = other.endpoint0.w;
    endpoint1.x = other.endpoint1.x;
    endpoint1.y = other.endpoint1.y;
    endpoint1.z = other.endpoint1.z;
    endpoint1.w = other.endpoint1.w;
    shadow_radius = other.shadow_radius;
    shadow_lists[0] = other.shadow_lists[0];
    shadow_lists[1] = other.shadow_lists[1];
    render_states[0] = other.render_states[0];
    render_states[1] = other.render_states[1];
    list_items[0] = other.list_items[0];
    list_items[1] = other.list_items[1];
    for (i = 0; i < 6; ++i) {
        producer_items[i] = other.producer_items[i];
    }
    for (i = 0; i < 8; ++i) {
        pending[i] = other.pending[i];
    }
    count = other.count;
    return *this;
}

extern "C" {}
extern "C" {
    i32 size;
}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

/* The outcodes of the eight corners of a box, cleared as two words. */
union CLIP_OUTCODES {
    u8 codes[8];
    u32 words[2];
};

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

PC_SPECIAL_SHADOW_LIGHT &PC_SPECIAL_SHADOW_LIGHT::operator=(const PC_SPECIAL_SHADOW_LIGHT &other) {
    for (i32 i = 0; i < 2; ++i) {
        render_sets[i] = other.render_sets[i];
    }
    split_distances[0] = other.split_distances[0];
    split_distances[1] = other.split_distances[1];
    split_distances[2] = other.split_distances[2];
    render_set_count = other.render_set_count;
    active_render_set_count = other.active_render_set_count;
    split_planes[0].x = other.split_planes[0].x;
    split_planes[0].y = other.split_planes[0].y;
    split_planes[0].z = other.split_planes[0].z;
    split_planes[0].w = other.split_planes[0].w;
    split_planes[1].x = other.split_planes[1].x;
    split_planes[1].y = other.split_planes[1].y;
    split_planes[1].z = other.split_planes[1].z;
    split_planes[1].w = other.split_planes[1].w;
    eye_position.x = other.eye_position.x;
    eye_position.y = other.eye_position.y;
    eye_position.z = other.eye_position.z;
    eye_position.w = other.eye_position.w;
    camera_forward.x = other.camera_forward.x;
    camera_forward.y = other.camera_forward.y;
    camera_forward.z = other.camera_forward.z;
    camera_forward.w = other.camera_forward.w;
    light_position.x = other.light_position.x;
    light_position.y = other.light_position.y;
    light_position.z = other.light_position.z;
    light_position.w = other.light_position.w;
    light_direction4.x = other.light_direction4.x;
    light_direction4.y = other.light_direction4.y;
    light_direction4.z = other.light_direction4.z;
    light_direction4.w = other.light_direction4.w;
    view = other.view;
    projection = other.projection;
    parameter_4 = other.parameter_4;
    parameter_5 = other.parameter_5;
    enabled = other.enabled;
    parameter_0 = other.parameter_0;
    parameter_1 = other.parameter_1;
    parameter_2 = other.parameter_2;
    parameter_3 = other.parameter_3;
    parameter_19 = other.parameter_19;
    parameter_20 = other.parameter_20;
    used_on_specials = other.used_on_specials;
    return *this;
}

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x00711960
extern "C" void PCSpecialShadowLightRenderScene(PC_SPECIAL_SHADOW_LIGHT *light, NUGSCN *scene) {
    light->RenderSceneShadow(scene);
}

extern "C" {
    /* Retains original scratch slot255. This path requires the additional
     * initialized physical backing in the handoff. */
    // Member-wise matrix copy, expanded in place (the original copies the identity matrix float by float).
}
/* nudynamiclight */

/* nuspline */
// extern "C"

/* nutex */
// extern "C"

/* nuocclusion */
// extern "C"

/* nughg */
// extern "C"

/* nuqfnt_print */
// extern "C"

/* nuvisibility */
extern "C" {

    /* Unsized reference only: no inferred allocation or emitted backing. */
}
