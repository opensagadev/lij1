// nu2api/nu3d/unk_00705050.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/nutrig.h"
#include <xmmintrin.h>
#include "lb1/nu2api/nucore/nufile.h"
#include <stdio.h>
#include <string.h>

typedef struct nuanimcurveset_s NUANIMCURVESET;

typedef struct nuanimdatachunk_s {
    int curve_set_count;         // 0x00
    int unk04;                   // 0x04
    NUANIMCURVESET **curve_sets; // 0x08
    void *curve_data;            // 0x0c
    void *shared_data;           // 0x10
} NUANIMDATACHUNK;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

typedef struct nuanimcurve_s {
    void *unk00; // 0x00
    void *data;  // 0x04
} NUANIMCURVE;

struct nuanimcurveset_s {
    void *unk00;          // 0x00
    void *curve_flags;    // 0x04
    NUANIMCURVE **curves; // 0x08
    signed char count;    // 0x0c
    unsigned char pad0d[3];
};

typedef struct nuanimdata_s {
    unsigned int pad00[2];
    int chunk_count;                // 0x08
    NUANIMDATACHUNK **chunks;       // 0x0c
    NUANIMDATACHUNK *chunk_data[1]; // 0x10
} NUANIMDATA;

typedef struct nuanimbuff_s {
    int joint_count;  // 0x00
    short max_joints; // 0x04
    short pad06;
    void *joints;               // 0x08
    unsigned char *joint_flags; // 0x0c
} NUANIMBUFF;

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

struct AnimBuffAngles {
    i32 x;
    i32 y;
    i32 z;
};

#define LIMIT_JOINT_ANGLE(angle, maximum, minimum)                                                                                         \
    do {                                                                                                                                   \
        (angle) = (i32)((u32)(angle) & 0xffff);                                                                                            \
        if ((angle) >= 0x8000)                                                                                                             \
            (angle) -= 0x10000;                                                                                                            \
        if ((angle) > (maximum))                                                                                                           \
            (angle) = (maximum);                                                                                                           \
        else if ((angle) < (minimum))                                                                                                      \
            (angle) = (minimum);                                                                                                           \
    } while (0)

typedef void (*Unk00703010JointFn)(NUMTX *matrix, void *data, void *extra);

typedef struct ani3_animheader_s {
    unsigned int magic;         // 0x00
    unsigned short node_count;  // 0x04
    unsigned short key_count;   // 0x06
    unsigned short key_stride;  // 0x08
    unsigned short frame_count; // 0x0a
    unsigned short curve_count; // 0x0c
    unsigned short first_frame; // 0x0e
} ANI3_ANIMHEADER;

struct AnimLODTable {
    i16 count;
    i16 pad2;
    void **lods;
};

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

struct GScnEndFrameEntry {
    u16 pad0;
    u16 end_frame;
    char pad4[8];
};

struct GScnEndFrameView {
    char pad0[0x54];
    void **instance_animation_data;
    char pad58[0x1e0 - 0x58];
    GScnEndFrameEntry *end_frame_lookup;
};

struct InstAnimEndFrameView {
    char pad0[0x50];
    u32 flags;
    char pad54[8];
    u16 animation_index;
};

#define NUANIM_1648_LAST_KEY(keys) ((u16)(((keys)[2] & 0xf000) >> 8 | ((keys)[3] & 0xf000) >> 4 | (keys)[1] >> 12))

#define NUANIM_1648_VALUE(scale_min, start, end, fraction)                                                                                 \
    (((f32)((i32)(end) - (i32)(start)) * (fraction) / 4095.0 + (start)) * (scale_min)->scale + (scale_min)->minimum)

#define ANI3_NODE_SCALE_COMPENSATE                                                                                                         \
    0x10 /* the parent's scale is divided out                                                                                              \
          */

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_BIND_ROTATION 0x20 /* the rotation is applied on top of the joint's bind matrix */

#define PC_LEGACY_LIMIT_ANGLE(destination, maximum, minimum)                                                                               \
    do {                                                                                                                                   \
        (destination) = (i32)((u32)(destination) & 0xffff);                                                                                \
        if ((destination) >= 0x8000)                                                                                                       \
            (destination) -= 0x10000;                                                                                                      \
        if ((destination) > (maximum))                                                                                                     \
            (destination) = (maximum);                                                                                                     \
        else if ((destination) < (minimum))                                                                                                \
            (destination) = (minimum);                                                                                                     \
    } while (0)

#define PC_NUANG_PER_RADIAN 10430.3779296875

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    void *encoded;
} DWA_CURVE_CELL;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuMtxScaleVU0(NUMTX *, NUVEC *);

struct GlobalBufView {
    char pad0[8];
    f32 *animation_values;
};

typedef struct ani3_playheader_s { // size 0x3c
    i32 magic;                     // 0x00
    u16 node_count;                // 0x04
    u16 key_count;                 // 0x06
    u16 key_stride;                // 0x08
    u16 frame_count;               // 0x0a
    u16 curve_count;               // 0x0c
    u16 first_frame;               // 0x0e
    u8 end_frame;                  // 0x10
    u8 constant_index;             // 0x11
    u8 fixed_up;                   // 0x12
    u8 format_flags;               // 0x13
    u16 next_block;                // 0x14
    u16 declared_end_frame;        // 0x16
    u32 pad18;                     // 0x18
    f32 minimum;                   // 0x1c
    f32 scale;                     // 0x20
    ANI3_SCALEMIN *scale_min;      // 0x24
    i16 *constants;                // 0x28
    u16 *curve_types;              // 0x2c
    u8 *keys;                      // 0x30
    u8 *node_flags;                // 0x34
    void *extra_data;              // 0x38
} ANI3_PLAYHEADER;

// The fifth 12-bit sample of a type 5 key, spread over the high nibbles of
// the other three.
#define ANI3_1648_LAST_KEY(keys) ((((keys)[2] & 0xf000) >> 8) | (((keys)[3] & 0xf000) >> 4) | ((keys)[1] >> 12))
// GLOBAL: LEGOINDY 0x0093b7d0
extern struct numtx_s vumtx_identity;

extern "C" f32 NuFsqrt(f32 f);

struct Unk006e6720Special { // size 0x50
    char pad0[0x44];
    char *name;
    char pad48[0x50 - 0x48];
};

struct Unk0070ed20Display { // size 0xd0
    char pad0[0xb4];
    char *name;
    char padb8[0xd0 - 0xb8];
};

struct Unk006e6720List {
    char pad0[0x6c];
    i32 special_count;
    Unk0070ed20Display *specials;
};

struct Unk006e6720Scene {
    char pad0[0x24];
    i32 special_count;
    Unk006e6720Special *specials;
    char pad2c[0x110 - 0x2c];
    Unk006e6720List *display_list;
};

#define NUSPECIAL_LEGACY_OF(handle) ((NUSPECIAL_LEGACY *)(handle)->special)

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuspecial_legacy_s { // size 0x4c
    NUMTX matrix;                   // 0x00
    struct nuinstance_s *instance;  // 0x40
    char *name;                     // 0x44
    u32 flags;                      // 0x48
} NUSPECIAL_LEGACY;

struct SpecialEndInstance {
    char pad0[0x48];
    void *animation;
};

struct SpecialEndLegacy {
    char pad0[0x40];
    SpecialEndInstance *instance;
};

struct SpecialEndDisplay {
    char pad0[0xc4];
    void *instance_animation;
};

struct SpecialEndView {
    GScnEndFrameView *scene;
    SpecialEndLegacy *special;
    SpecialEndDisplay *display_special;
};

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

typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

void Unk_006d46c0(void);

struct Unk0072d640Anim {
    char pad0[0x34];
    unsigned char *node_flags;
};

struct Unk00703650Vals {
    f32 translation[3];
    f32 rot[3];
    NUVEC scale;
};

struct Unk0072d640Ang {
    i32 x, y, z;
};

// Local view of the material at its used offsets.
struct Mtl6fdbf0 {
    u16 in_use : 1;
    u16 unk_bit1 : 1;
    u16 flag_04 : 1;
    u16 unk_bit3 : 1;
    u16 sort_layer : 8;
    u16 unk_bits12 : 4;
    char pad0[0x30 - 2];
    Mtl6fdbf0 *next;
    char pad1[0x3c - 0x34];
    void *display_list;

    union {
        u32 word;

        struct {
            u32 alpha_mode : 4;
        } attribs;
    };

    u32 word2;
    char pad2[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    char pad3[0x70 - 0x60];
    f32 opacity;
    i16 texture_id;
    char pad4[0x1f0 - 0x76];
    u32 flags1f0_lo : 18;
    u32 is_2d : 1;
    u32 flags1f0_hi : 13;
    char pad5[0x2c0 - 0x1f4];
    u16 version;
    u16 pad6;
};

extern "C" void NuMtlUpdatePS(Mtl6fdbf0 *material);

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuMtlUpdate(Mtl6fdbf0 *material) {
    NuMtlUpdatePS(material);
    ++material->version;
}

struct Unk0072d730Clip {
    i32 material_count;
    i32 *material_ids;
};

struct Unk0072d730Display {
    char pad0[0xb0];
    Unk0072d730Clip *clip_objects;
};

struct Unk00703740List {
    char pad0[0x50];
    Mtl6fdbf0 **display_materials;
};

struct Unk00703740Scene {
    char pad0[0x110];
    Unk00703740List *display_list;
};

struct Unk00703740Handle {
    Unk00703740Scene *scene;
    void *special;
    Unk0072d730Display *display_special;
};

struct SetMtxM {
    f32 m[16];
};

struct SetMtxList {
    char p[0x76];
    u8 vis;
};

struct SetMtxScene {
    char p[0x110];
    SetMtxList *display_list;
};

struct SetMtxLegacy {
    char p[0x40];
    SetMtxM *matrix;
};

struct SetMtxDisplay {
    char p[0x40];
    SetMtxM draw_matrix;
    char p2[0xb8 - 0x80];
    u32 flags;
};

struct SetMtxSpecial {
    SetMtxScene *scene;
    SetMtxLegacy *special;
    SetMtxDisplay *display_special;
};

struct SetPosInstance {
    char pad0[0x30];
    f32 x, y, z;
};

struct SetPosLegacy {
    char pad0[0x40];
    SetPosInstance *instance;
};

struct SetPosDisplay {
    char pad0[0x70];
    f32 x, y, z;
    char pad1[0xb8 - 0x7c];
    u32 flags;
};

struct SetPosList {
    char pad0[0x76];
    u8 vis;
};

struct SetPosScene {
    char pad0[0x110];
    SetPosList *display_list;
};

struct SetPosSpecial {
    SetPosScene *scene;
    SetPosLegacy *special;
    SetPosDisplay *display_special;
};
struct vufnt_s;

typedef struct vufnt_s VUFNT;

struct QFntGlyphView {
    u32 a;
    u32 b;
    f32 width;
};

struct QFntView {
    u8 pad0[0x10];
    i32 count;
    f32 height;
    u8 pad18[0x2c - 0x18];
    f32 *scale_x;
    f32 *scale_y;
    QFntGlyphView *glyphs;
    void *unicode_map;
};

struct QFntDestroyView {
    char pad0[6];
    u8 flags;
    char pad1[0x39];
    char *material;
};

struct QFntLoadResult {
    char pad0[0x24];
    f32 scale;
};

extern Mtl6fdbf0 *g_unk029ef2e8;
extern i32 g_unk029f2320;
extern i32 g_unk029f424c;
extern i32 g_unk029f4104;
extern Mtl6fdbf0 **g_unk029f4108;
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

extern "C" void NuMtlUpdatePS(Mtl6fdbf0 *material);

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) Mtl6fdbf0 *FUN_006fdbf0(i32 is_3d, i32 count, u32 plane) {
    Mtl6fdbf0 *m = NULL;
    Mtl6fdbf0 *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = (u8 *)g_unk029ef2e8;
            for (i = 0; i < g_unk029f2320; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = (u8 *)g_unk029ef2e8 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                NuErrorUnk006d46c0();
            }
            m = (Mtl6fdbf0 *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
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
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            m->is_2d = is_3d == 0;
            *(Mtl6fdbf0 **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS((NUMTL_PS *)m, is_3d);
    return m;
}

struct QDesc {
    u32 flags;
    i32 diffuse_map_ids[1];
    char pad2[0x14 - 8];
    u32 diffuse_colours[1];
    char pad3[0x24 - 0x18];
    f32 default_scale;
    char pad4[0x13c - 0x28];
    u32 vertex_format;
    char pad5[0x1b8 - 0x140];
    u32 layer_flags;
    char pad6[0x208 - 0x1bc];
};

struct NUQFNT_RENDER_DATA {
    u32 colour;
    char pad0[0x50 - 4];
    f32 x_scale;
    f32 y_scale;
};

struct QFntW {
    char pad0[0x2c];
    f32 *x_scale;
    f32 *y_scale;
    char pad1[0x3c - 0x34];
    void *hdr;
    Mtl6fdbf0 *material;
    u32 *color_abgr;
    NUQFNT_RENDER_DATA *platform_data;
};

struct QBuffer {
    u32 addr;
};

void NuVpGetPosition2(f32 *x, f32 *y);
// GLOBAL: LEGOINDY 0x029f27b8
extern u32 g_unk029f27b8;
// GLOBAL: LEGOINDY 0x029f27bc
extern i32 g_unk029f27bc;
// GLOBAL: LEGOINDY 0x029f27c0
extern f32 g_unk029f27c0;
// GLOBAL: LEGOINDY 0x029f27c4
extern f32 g_unk029f27c4;
// GLOBAL: LEGOINDY 0x029f27c8
extern f32 g_unk029f27c8;
// GLOBAL: LEGOINDY 0x029f27cc
extern f32 g_unk029f27cc;
// GLOBAL: LEGOINDY 0x029f27d0
extern f32 g_unk029f27d0;
// GLOBAL: LEGOINDY 0x029e4bc8
extern i32 g_unk029e4bc8;
// GLOBAL: LEGOINDY 0x029e4bcc
extern i32 g_unk029e4bcc;
// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 g_unk029f3bd0;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd4;
// GLOBAL: LEGOINDY 0x00973304
extern i32 g_unk00973304;
// GLOBAL: LEGOINDY 0x00973308
extern i32 g_unk00973308;

struct QfMtl {
    char pad0[0x40];
    u32 word;
    u32 word2;
    char pad1[0x74 - 0x48];
    i16 texture_id;
    i16 sort_priority;
    char pad2[0x2c0 - 0x78];
    u16 count;
    char pad3[2];
};

struct QfGlyph {
    f32 u0, v0, u1, v1;
    u32 unk;
};

struct QfLegacy {
    char pad0[0xc];
    i16 height;
    char pad1[6];
    i16 baseline;
    i16 ic_gap;
    QfMtl *material;
    i32 glyph_count;
    u8 character_map[256];
    QfGlyph glyphs[256];
};

struct QfRender {
    u32 colour;
    f32 x, y, z;
    char pad[0x40];
    f32 x_scale, y_scale;
};

struct QfDim {
    i32 width;
    i32 height;
};

struct QfVucharidx {
    u16 unicode;
    u16 index;
};

struct QfVufntChar {
    f32 x, y, width;
};

struct QfVufnt {
    u8 unknown_0000[6];
    u16 flags;
    i32 size;
    i32 glyph_count;
    i32 unicode_count;
    f32 height;
    f32 baseline;
    f32 space_width;
    i32 mode;
    f32 ic_gap;
    void *legacy_font;
    f32 *x_scale;
    f32 *y_scale;
    QfVufntChar *glyphs;
    QfVucharidx *unicode_map;
    void *hdr;
    QfMtl *material;
    u32 *color_abgr;
    QfRender *platform_data;
};

namespace {}

#define QFNT_VERTEX(colour, X, Y, Z, U, V)                                                                                                 \
    do {                                                                                                                                   \
        NuPrim2DAddCLR(colour);                                                                                                            \
        NuPrim2DAddUVInline(U, V);                                                                                                         \
        NuPrim2DAddXYZInline(X, Y, Z);                                                                                                     \
    } while (0)

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintCharW)
// The font behind the opaque VUFNT. A cast to a QfVufnt local would add a
// symbol and change the order of the float operands.
struct vufnt_s : QfVufnt {};

// FUNCTION: LEGOINDY 0x00705050
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha) {
    g_unk029f27c0 = alpha;
    g_unk029f27b8 |= clear_flags;
    g_unk029f27bc = background_colour;
    NuVpGetPosition2(&g_unk029f27c4, &g_unk029f27c8);
    g_unk029f27cc = (f32)(g_unk029e4bc8 * 0.0625 / ((f64)g_unk029f3bd0 / g_unk00973304));
    g_unk029f27d0 = (f32)(g_unk029e4bcc * 0.0625 / ((f64)g_unk029f3bd4 / g_unk00973308));
}

struct Unk029f2cbcBlur {
    i32 enabled;
    NUMTX previous;
    NUMTX current;
    f32 frame_time;
    f32 scale;
};

// GLOBAL: LEGOINDY 0x029f293c
extern Unk029f2cbcBlur g_unk029f293c;
// GLOBAL: LEGOINDY 0x00978328
extern i32 g_unk00978328;
// GLOBAL: LEGOINDY 0x02a114b0
extern NUMTX g_unk02a114b0;
// GLOBAL: LEGOINDY 0x02a114f0
extern NUMTX g_unk02a114f0;
// GLOBAL: LEGOINDY 0x00978350
extern NUMTX vmtx;
// GLOBAL: LEGOINDY 0x00978390
extern NUMTX g_unk00978390;
// GLOBAL: LEGOINDY 0x00ae05d8
extern f32 g_unk00ae05d8;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007050c0
void NuLightSpeedBlur(i32 reuse_camera, f32 scale) {
    Unk029f2cbcBlur *parameters = &g_unk029f293c;
    f32 frame_time;
    if (g_unk00978328 == 0) {
        return;
    }
    parameters->enabled = 1;
    if (reuse_camera == 0) {
        NuMtxMulH(&g_unk02a114f0, &parameters->current, &g_unk00978390);
        NuMtxMulH(&g_unk02a114b0, &vmtx, &g_unk00978390);
    }
    frame_time = g_unk00ae05d8;
    parameters->previous = g_unk02a114b0;
    parameters->current = g_unk02a114f0;
    parameters->frame_time = frame_time;
    parameters->scale = scale;
}

f32 NuVecNorm(NUVEC *out, NUVEC *input);

void NuMtxGetTranslation(NUMTX *matrix, NUVEC *translation);

void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);
// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUMTX CameraMtx;
// GLOBAL: LEGOINDY 0x029f3bf0
static Mtl6fdbf0 *g_unk029f3bf0 = 0;
// GLOBAL: LEGOINDY 0x029f3bf4
static Mtl6fdbf0 *g_unk029f3bf4 = 0;

void RenderPostViewportReset(void);

// FUNCTION: LEGOINDY 0x00705150
void NuRndrInitGeneric(void) {
    i32 saved_plane = (i32)numtl_renderplane;
    numtl_renderplane = 22;
    if (g_unk029f3bf0 == NULL) {
        Mtl6fdbf0 *material;
        g_unk029f3bf0 = FUN_006fdbf0(0, 1, numtl_renderplane);
        material = g_unk029f3bf0;
        material->word = (material->word & 0xff9fbff2u) | 0x00108002;
        NuMtlUpdate(g_unk029f3bf0);
    }
    if (g_unk029f3bf4 == NULL) {
        Mtl6fdbf0 *material;
        g_unk029f3bf4 = FUN_006fdbf0(0, 1, numtl_renderplane);
        material = g_unk029f3bf4;
        material->word2 &= ~3u;
        material->word = (material->word & 0x806fbff2u) | 0x00608002;
    }
    if (saved_plane >= 24 || saved_plane < 0) {
        Unk_006d46c0();
    }
    numtl_renderplane = saved_plane;
    RenderPostViewportReset();
}

struct SCREENGRAB_TILE_PARAMS {
    i8 channels[4];
    u16 width; // 0x4
};

// The BMP headers, as in wingdi.h.
#pragma pack(push, 2)

struct ScreenGrabBmpFileHeader {
    u16 bfType;
    u32 bfSize;
    u16 bfReserved1;
    u16 bfReserved2;
    u32 bfOffBits;
};

#pragma pack(pop)

struct ScreenGrabBmpInfoHeader {
    u32 biSize;
    i32 biWidth;
    i32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    i32 biXPelsPerMeter;
    i32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

// GLOBAL: LEGOINDY 0x00978330
static i32 dump_state = -1;
// GLOBAL: LEGOINDY 0x029f3bf8
extern i32 NuRndrDoingScreenGrab;
// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 PS2_REZ_W;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 PS2_REZ_H;
// GLOBAL: LEGOINDY 0x00973304
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOINDY 0x00973308
extern i32 PS2_VREZ_H;

float NuFmod(float a, float b);

__int64 NuFileSize(char *filepath);

int NuFileWrite(int file, void *data, int size);

__int64 NuFileSeek(int file, __int64 offset, int whence);

void Unk_006c3e80(SCREENGRAB_TILE_PARAMS *params, i32 tiles, f32 b, f32 a, f32 c);

void Unk_006c3e90(SCREENGRAB_TILE_PARAMS *params);

void Unk_ClearOut_006c3ea0(i32 *out);

void Unk_006c3eb0(i32 *out);

void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right, f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom);

// FUNCTION: LEGOINDY 0x00705200
i32 NuRndrHighResScreenGrab(char *prefix, f32 scale, f32 a, f32 b, f32 c, i32 number) {
    static f32 yTiles;
    static f32 xTiles;
    static SCREENGRAB_TILE_PARAMS params;
    static i32 fh;
    static f32 yPos;
    static f32 xPos;
    static i32 header_size;
    static i32 delay;
    static i32 xOffsetHack;
    char path[256];
    ScreenGrabBmpFileHeader file_header;
    ScreenGrabBmpInfoHeader info_header;
    u8 *tile = NULL;
    f32 remainder;
    f32 w;
    f32 h;
    u8 *data;
    i32 bytes;
    i32 width;
    i32 height;
    i32 y;
    i32 row;
    __int64 offset;

    remainder = NuFmod(scale, 0.5f);
    scale -= remainder;
    if (remainder > 0.25f) {
        scale += 0.5;
    }
    if (scale < 0.5f) {
        scale = 0.5f;
    } else if (scale > 4.0f) {
        scale = 4.0f;
    }
    {
        f32 n = scale / 0.75;
        f32 whole = (f32)(i32)n;
        xTiles = yTiles = n > whole ? whole + 1.0 : whole;
    }
    if (dump_state == -1) {
        NuRndrDoingScreenGrab = 1;
        Unk_006c3e80(&params, (i32)(xTiles * xTiles), b, a, c);
        if (number >= 0) {
            sprintf(path, "%s%d.bmp", prefix, number);
        } else {
            i32 index;
            sprintf(path, "%s.bmp", prefix);
            index = 0;
            while (NuFileSize(path) > 0) {
                sprintf(path, "%s%03d.bmp", prefix, index++);
            }
        }
        width = (u32)(PS2_REZ_W * scale);
        height = (u32)(scale * PS2_REZ_H);
        file_header.bfType = 0x4d42;
        file_header.bfSize = PS2_REZ_W * PS2_REZ_H * 12 + 0x36;
        file_header.bfReserved1 = 0;
        file_header.bfReserved2 = 0;
        file_header.bfOffBits = 0x36;
        info_header.biSize = 0x28;
        info_header.biWidth = width;
        info_header.biHeight = height;
        info_header.biPlanes = 1;
        info_header.biBitCount = 0x18;
        info_header.biCompression = 0;
        info_header.biSizeImage = info_header.biWidth * info_header.biHeight * 3;
        info_header.biXPelsPerMeter = 1;
        info_header.biYPelsPerMeter = 1;
        info_header.biClrUsed = 0;
        info_header.biClrImportant = 0;
        fh = NuFileOpen(path, 1);
        if (fh == 0) {
            Unk_006c3e90(&params);
            dump_state = -1;
            xTiles = yTiles = xPos = yPos = 0.0f;
            RenderPostViewportReset();
            return 0;
        }
        NuFileWrite(fh, &file_header, sizeof(file_header));
        NuFileWrite(fh, &info_header, sizeof(info_header));
        NuFileSeek(fh, info_header.biSizeImage - 1, 1);
        // Only extends the file to its full size: the byte itself is never set.
        NuFileWrite(fh, &row, 1);
        yPos = xPos = 0.0f;
        header_size = file_header.bfOffBits;
        dump_state = 0;
        delay = 3;
        xOffsetHack = 0;
        h = (f32)PS2_VREZ_H;
        w = (f32)PS2_VREZ_W;
        {
            f64 sy = h * yPos * 0.75;
            f64 border_y = -0.125 * h;
            f64 sx = w * xPos * 0.75;
            f64 border_x = -0.125 * w;
            NuVpSetRegions((sx + border_x) / scale, (sy + border_y) / scale, (w + sx + border_x) / scale, (h + sy + border_y) / scale, 0.0f,
                           0.0f, w, h);
        }
        return 1;
    }
    if (delay != 0) {
        --delay;
        return 1;
    }
    Unk_ClearOut_006c3ea0((i32 *)&tile);
    if (tile == NULL) {
        Unk_006c3e90(&params);
        dump_state = -1;
        NuFileClose(fh);
        xTiles = yTiles = xPos = yPos = 0.0f;
        RenderPostViewportReset();
        return 0;
    }
    if (params.channels[3] != -1 || params.channels[0] != 0 || params.channels[1] != 1 || params.channels[2] != 2) {
        u8 *out;
        i32 x;
        bytes = params.channels[3] != -1 ? 4 : 3;
        out = tile;
        for (row = 0; row < PS2_REZ_H; ++row) {
            for (x = 0; x < bytes * PS2_REZ_W; x += bytes) {
                u8 rgba[4];
                rgba[0] = tile[params.width * bytes * row + x];
                rgba[1] = tile[params.width * bytes * row + x + 1];
                rgba[2] = tile[params.width * bytes * row + x + 2];
                rgba[3] = tile[params.width * bytes * row + x + 3];
                *out++ = rgba[params.channels[0]];
                *out++ = rgba[params.channels[1]];
                *out++ = rgba[params.channels[2]];
            }
        }
    }
    f32 rez_w = (f32)PS2_REZ_W;
    width = (i32)(rez_w * 0.75);
    f32 rez_h = (f32)PS2_REZ_H;
    height = (i32)(rez_h * 0.75);
    if (xPos == xTiles - 1.0f) {
        width = (i32)(scale * rez_w - (xTiles - 1.0f) * 0.75 * rez_w);
    }
    if (yPos == yTiles - 1.0f) {
        height = (i32)(scale * rez_h - (yTiles - 1.0f) * 0.75 * rez_h);
    }
    data = tile + (u32)(xOffsetHack * 3 * rez_w / PS2_VREZ_W * scale) - (u32)(params.width * -3.0 * 0.125 * rez_h) -
           (u32)(rez_w * -0.125 * 3.0);
    if (yPos == yTiles - 1.0f) {
        data += (u32)((rez_h * 0.75 - height) * rez_w * 3.0);
    }
    offset = (__int64)(i32)((scale * rez_h - yPos * 0.75 * rez_h) * rez_w * scale * 3.0) - (i32)(height * PS2_REZ_W * scale * 3.0) +
             (i32)(xPos * 0.75 * rez_w * 3.0) + header_size;
    for (y = 0; y < height; ++y) {
        NuFileSeek(fh, offset, 0);
        offset += (i32)(PS2_REZ_W * scale * 3.0);
        NuFileWrite(fh, data, width * 3);
        data += params.width * 3;
    }
    Unk_006c3eb0((i32 *)&tile);
    ++dump_state;
    if ((f32)dump_state < yTiles * xTiles) {
        f32 left;
        f32 right;
        f64 x0;
        f64 border_x;
        f64 y0;
        f64 border_y;
        xPos += 1.0f;
        if (xPos >= xTiles) {
            xPos = 0.0f;
            yPos += 1.0f;
        }
        w = (f32)PS2_VREZ_W;
        x0 = w * xPos * 0.75;
        border_x = -0.125 * w;
        left = (f32)((x0 + border_x) / scale);
        right = (f32)((w + x0 + border_x) / scale);
        if (right > w) {
            xOffsetHack = (i32)(right - w);
            right = w;
            left -= xOffsetHack;
        } else {
            xOffsetHack = 0;
        }
        h = (f32)PS2_VREZ_H;
        y0 = h * yPos * 0.75;
        border_y = -0.125 * h;
        NuVpSetRegions(left, (f32)((y0 + border_y) / scale), right, (f32)((h + y0 + border_y) / scale), 0.0f, 0.0f, w, h);
        delay = 3;
        return 1;
    }
    Unk_006c3e90(&params);
    dump_state = -1;
    NuFileClose(fh);
    xTiles = yTiles = xPos = yPos = 0.0f;
    h = (f32)PS2_VREZ_H;
    w = (f32)PS2_VREZ_W;
    NuVpSetRegions(0.0f, 0.0f, w, h, 0.0f, 0.0f, w, h);
    NuRndrDoingScreenGrab = 0;
    return 0;
}

struct NUVISIOCTREENODE {
    NUVEC minimum;
    u32 pad0c;
    NUVEC maximum;
    u32 pad1c;
    NUVISIOCTREENODE *children[8];
    i32 child_count;
    i32 inside_count;       // 0x44
    i32 *inside_instances;  // 0x48
    i32 partial_count;      // 0x4c
    i32 *partial_instances; // 0x50
    i32 pad54;
    f32 far_clip;
};

struct OCTREE_STACK_ENTRY {
    NUVISIOCTREENODE *node;
    i32 next_child;
};

// GLOBAL: LEGOINDY 0x00978334
extern i32 OctreeDrawBounds;

i32 FUN_006ed570(NUVEC *, NUVEC *, NUMTX *, f32, i32, f32 *);

// Not paired with a LIJ1 address: the functions here need it.
static void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        i32 instance = instances[i];
        results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
    }
}

void NuRndrBoundingBox(NUVEC *, NUVEC *, NUMTX *, u32);

// FUNCTION: LEGOINDY 0x00705c50
void OctreeRndr(u8 *results, NUVISIOCTREENODE *root, i32 instance_count) {
    OCTREE_STACK_ENTRY stack[128];
    i32 depth;
    if (root == NULL || instance_count == 0) {
        return;
    }
    depth = 0;
    stack[0].node = root;
    stack[0].next_child = 0;
    do {
        NUVISIOCTREENODE *node = stack[depth].node;
        f32 distance;
        i32 clip = FUN_006ed570(&node->minimum, &node->maximum, &numtx_identity, node->far_clip, 1, &distance);
        if (clip != 0) {
            if (clip == 1) {
                if (OctreeDrawBounds != 0) {
                    NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity, 0xff0000ff);
                }
                OctreeSetClipResults(results, node->inside_instances, 1, node->inside_count);
            } else {
                i32 child;
                OctreeSetClipResults(results, node->partial_instances, 2, node->partial_count);
                if (node->child_count == 0 && OctreeDrawBounds != 0) {
                    NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity, 0xff00ff00);
                }
                child = stack[depth].next_child++;
                if (child != node->child_count) {
                    ++depth;
                    stack[depth].next_child = 0;
                    stack[depth].node = node->children[child];
                    continue;
                }
            }
        }
        --depth;
    } while (depth >= 0);
}

#include "lb1/nu2api/numath/nutrig_unk.h"

struct Unk00705d60Octree {
    NUVISIOCTREENODE *root;
};

struct Unk00705d60Result {
    i32 instance_count;        // 0x00
    Unk00705d60Octree *octree; // 0x04
    char pad8[0x20 - 8];
    u8 *clip_results; // 0x20
    u32 pad24;
    u32 flags; // 0x28
};

// GLOBAL: LEGOINDY 0x029f3c04
extern i32 do_octree;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00705d60
void NuVisiOctree(Unk00705d60Result *result) {
    if (result->octree != NULL && do_octree != 0) {
        OctreeRndr(result->clip_results, result->octree->root, result->instance_count);
        result->flags |= 4;
    } else {
        result->flags &= ~4u;
    }
}

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
// GLOBAL: LEGOINDY 0x0097834c
extern f32 g_unk0097834c;
// GLOBAL: LEGOINDY 0x029e4bf0
extern f32 g_unk029e4bf0;
// GLOBAL: LEGOINDY 0x029e4bf4
extern f32 g_unk029e4bf4;
// GLOBAL: LEGOINDY 0x00978510
static NUMTX g_unk00978510 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};

struct Unk0072fd90Cam {
    NUMTX mtx;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
    f32 f50;
    f32 f54;
    f32 f58;
    char pad5c[4];
    NUVEC scale;
};

// FUNCTION: LEGOINDY 0x00705da0
void FUN_00705da0(NUMTX *out, NUMTX *in, Unk0072fd90Cam *cam, i32 flag) {
    if (flag == 0) {
        f32 far_clip;
        f32 near_clip;
        f32 half_fov;
        f32 cotangent;
        f32 horizontal;
        i32 angle;
        if (cam->f58 == 0.0f) {
            far_clip = cam->f50 - g_unk0097834c;
        } else {
            far_clip = cam->f58 - g_unk0097834c;
        }
        if (cam->f54 == 0.0f) {
            near_clip = cam->f4c;
        } else {
            near_clip = cam->f54;
        }
        half_fov = cam->f40 * 0.5;
        angle = (i32)((f64)half_fov * 10430.3779296875);
        cotangent = NuSinApprox(angle + 0x4000) / NuSinApprox(angle);
        horizontal = (cam->f48 * cotangent) * g_unk029e4bf0;
        memset(&g_unk00978510, 0, sizeof(g_unk00978510));
        g_unk00978510.m00 = horizontal;
        g_unk00978510.m11 = g_unk029e4bf4 * cotangent;
        g_unk00978510.m22 = (far_clip + near_clip) / (far_clip - near_clip);
        g_unk00978510.m23 = 1.0f;
        g_unk00978510.m32 = ((-2.0f * far_clip) * near_clip) / (far_clip - near_clip);
        g_unk00978510.m33 = 0.0f;
    }
    NuMtxMulVU0(out, in, &g_unk00978510);
}

// GLOBAL: LEGOINDY 0x029e4bf8
extern f32 g_unk029e4bf8;
// GLOBAL: LEGOINDY 0x029e4bfc
extern f32 g_unk029e4bfc;
// GLOBAL: LEGOINDY 0x02a11558
extern f32 g_unk02a11558[16];

// Scissor clip matrix: rebuilds the cached projection unless `fast` is set.
// FUNCTION: LEGOINDY 0x00705ec0
void FUN_00705ec0(NUMTX *out, NUMTX *view, Unk0072fd90Cam *cam, i32 fast) {
    if (fast == 0) {
        f32 far_clip;
        f32 near_clip;
        if (cam->f58 == 0.0f) {
            far_clip = cam->f50 - g_unk0097834c;
        } else {
            far_clip = cam->f58 - g_unk0097834c;
        }
        if (cam->f54 == 0.0f) {
            near_clip = cam->f4c;
        } else {
            near_clip = cam->f54;
        }
        f32 half_fov = cam->f40 * 0.5;
        i32 angle = (i32)(half_fov * 10430.3779296875);
        f32 cotangent = NuSinApprox(angle + 0x4000) / NuSinApprox(angle);
        f32 horizontal = cam->f48 * g_unk029e4bf8 * cotangent;
        memset(g_unk02a11558, 0, sizeof(g_unk02a11558));
        g_unk02a11558[0] = horizontal;
        g_unk02a11558[5] = g_unk029e4bfc * cotangent;
        g_unk02a11558[10] = (far_clip + near_clip) / (far_clip - near_clip);
        g_unk02a11558[11] = 1.0f;
        g_unk02a11558[14] = far_clip * -2.0 * near_clip / (far_clip - near_clip);
    }
    NuMtxMulVU0(out, view, (NUMTX *)g_unk02a11558);
}

struct Unk00705fd0Occlusion {
    u8 initialized;
    u8 enabled;
    char pad2[0x152];

    struct Set {
        char pad0[0x14];
        u8 queries_prepared;
    } *current_set;
};

void Unk_006c4800(void);

void NuVpUpdate(void);

void NuMtxInvVU0(NUMTX *m, NUMTX *m0);

void NuMtxInv(NUMTX *m, NUMTX *m0);

void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);

void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f);

void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f);

NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b);

void FUN_006ecca0();

int Unk_ReturnZero_006c47f0(void);

i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

void FUN_006c1c10(void);
// GLOBAL: LEGOINDY 0x00978350
extern NUMTX vmtx;
// GLOBAL: LEGOINDY 0x00978390
extern NUMTX g_unk00978390;
// GLOBAL: LEGOINDY 0x00978410
extern NUMTX g_unk00978410;
// GLOBAL: LEGOINDY 0x00978450
extern NUMTX g_unk00978450;
// GLOBAL: LEGOINDY 0x00978490
extern NUMTX g_unk00978490;
// GLOBAL: LEGOINDY 0x009784d0
extern NUMTX g_unk009784d0;
// GLOBAL: LEGOINDY 0x00978550
extern NUMTX g_unk00978550;
// GLOBAL: LEGOINDY 0x00978590
extern NUMTX g_unk00978590;
// GLOBAL: LEGOINDY 0x009785d0
extern NUMTX g_unk009785d0;
// GLOBAL: LEGOINDY 0x029f2468
extern NUMTX g_unk029f2468;
// GLOBAL: LEGOINDY 0x029f2ff4
extern NUMTX g_unk029f2ff4;
// GLOBAL: LEGOINDY 0x029f3c0c
extern i32 g_unk029f3c0c;
// GLOBAL: LEGOINDY 0x029f3c18
extern i32 g_unk029f3c18;
// GLOBAL: LEGOINDY 0x029f3c1c
extern i32 g_unk029f3c1c;
// GLOBAL: LEGOINDY 0x029f3074
extern f32 zy;
// GLOBAL: LEGOINDY 0x029e729c
extern f32 zx;
// GLOBAL: LEGOINDY 0x029e7298
extern f32 g_unk029e7298;
// GLOBAL: LEGOINDY 0x029ef270
extern f32 g_unk029ef270;
// GLOBAL: LEGOINDY 0x0097330c
extern i32 g_unk0097330c;
// GLOBAL: LEGOINDY 0x00973310
extern i32 g_unk00973310;
// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 g_unk029f3bd0;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd4;
// GLOBAL: LEGOINDY 0x029f2668
extern i32 g_unk029f2668;
// GLOBAL: LEGOINDY 0x029f267c
extern i32 g_unk029f267c;
// GLOBAL: LEGOINDY 0x009787b0
extern Unk00705fd0Occlusion g_unk009787b0;

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraSetEx)
// FUNCTION: LEGOINDY 0x00705fd0
void FUN_00705fd0(Unk0072fd90Cam *camera, i32 fast) {
    Unk0072fd90Cam *global_camera = (Unk0072fd90Cam *)&CameraMtx;
    *global_camera = *camera;
    ((void (*)(i32))Unk_006c4800)(NuAtan2D(-global_camera->mtx.m20, -global_camera->mtx.m22));
    if (fast == 0) {
        NuVpUpdate();
    }
    if (g_unk029f3c0c == 0) {
        NuMtxInvVU0(&vmtx, &global_camera->mtx);
        NuMtxScaleVU0(&vmtx, &global_camera->scale);
    } else {
        NUMTX mirror;
        NUMTX camera_inverse;
        NUMTX reflection_inverse;
        NuMtxCopyRaw((f32 *)&mirror, (f32 *)&vumtx_identity);
        mirror.m11 = -1.0f;
        NuMtxInv(&camera_inverse, &global_camera->mtx);
        NuMtxInv(&reflection_inverse, &g_unk029f2ff4);
        vmtx = reflection_inverse;
        if (g_unk029f3c0c == 1) {
            NuMtxMul(&vmtx, &vmtx, &mirror);
        }
        NuMtxMul(&vmtx, &vmtx, &g_unk029f2ff4);
        NuMtxMul(&vmtx, &vmtx, &camera_inverse);
    }
    if (fast == 0) {
        if (global_camera->f44 == 0.0f) {
            NuMtxSetPerspectiveUnk((f32 *)&g_unk00978390, global_camera->f40, global_camera->f48, global_camera->f4c, global_camera->f50);
        } else {
            NuMtxSetOrthoUnk((f32 *)&g_unk00978390, global_camera->f44, global_camera->f48, global_camera->f4c, global_camera->f50);
        }
    }
    FUN_00705da0(&g_unk009784d0, &vmtx, global_camera, fast);
    if (g_unk029f3c18 != g_unk029f3c1c) {
        fast = 0;
        g_unk029f3c1c = g_unk029f3c18;
    }
    if (g_unk029f3c18 != 0) {
        FUN_00705da0(&g_unk00978490, &vmtx, global_camera, fast);
    } else {
        FUN_00705ec0(&g_unk00978490, &vmtx, global_camera, fast);
    }
    g_unk00978410 = g_unk029f2468;
    NuMtxMulH(&g_unk00978450, &vmtx, &g_unk00978390);
    NuMtxMulH(&g_unk00978550, &g_unk00978450, &g_unk00978410);
    NuMtxMulH(&g_unk00978590, &g_unk00978390, &g_unk00978410);
    if (fast == 0) {
        f32 half_fov = (f32)((f64)global_camera->f40 * 0.5);
        i32 angle = (i32)((f64)half_fov * 10430.3779296875);
        f32 side;
        f32 squared;
        f32 reciprocal;
        zy = NuSinApprox(angle) / NuSinApprox(angle + 0x4000);
        zx = zy / global_camera->f48;
        g_unk029e7298 = g_unk0097330c * zx / g_unk029f3bd0;
        g_unk029ef270 = zy * g_unk00973310 / g_unk029f3bd4;
        g_unk009785d0.m02 = 0.0f;
        g_unk009785d0.m12 = NuSinApprox(angle + 0x4000);
        g_unk009785d0.m22 = NuSinApprox(angle);
        g_unk009785d0.m32 = 0.0f;
        g_unk009785d0.m03 = 0.0f;
        g_unk009785d0.m13 = -g_unk009785d0.m12;
        g_unk009785d0.m23 = g_unk009785d0.m22;
        g_unk009785d0.m33 = 0.0f;
        side = (g_unk009785d0.m22 / g_unk009785d0.m12) / camera->f48;
        squared = side * side + 1.0;
        reciprocal = 1.0f / NuFsqrt(squared);
        g_unk009785d0.m00 = -reciprocal;
        g_unk009785d0.m10 = 0.0f;
        g_unk009785d0.m20 = reciprocal * side;
        g_unk009785d0.m30 = 0.0f;
        g_unk009785d0.m11 = 0.0f;
        g_unk009785d0.m01 = reciprocal;
        g_unk009785d0.m21 = g_unk009785d0.m20;
        g_unk009785d0.m31 = 0.0f;
        FUN_006ecca0();
    }
    ((int (*)(NUMTX *, NUMTX *, NUMTX *))Unk_ReturnZero_006c47f0)(&g_unk00978550, &g_unk009784d0, &g_unk00978490);
    g_unk029f2668 = 1;
    g_unk029f267c = 0;
    NuRndrSetSpecularLightPS(NULL, NULL);
    FUN_006c1c10();
    if (g_unk009787b0.initialized != 0 && g_unk009787b0.enabled != 0) {
        g_unk009787b0.current_set->queries_prepared = 0;
    }
}

// FUNCTION: LEGOINDY 0x007063d0
void NuMtxCalcFaceY(NUMTX *m, NUVEC *v) {
    NUVEC world_up = {0.0f, 1.0f, 0.0f};
    NUVEC right;
    NUVEC up;
    NUVEC forward;
    NUVEC camera_position;

    NuMtxGetTranslation(&CameraMtx, &camera_position);
    NuVecSub(&forward, &camera_position, v);
    NuVecCross(&right, &world_up, &forward);
    NuVecNorm(&right, &right);
    NuVecCross(&up, &world_up, &right);
    NuVecNorm(&up, &up);

    m->m00 = right.x;
    m->m10 = world_up.x;
    m->m20 = up.x;
    m->m01 = right.y;
    m->m11 = world_up.y;
    m->m21 = up.y;
    m->m02 = right.z;
    m->m12 = world_up.z;
    m->m22 = up.z;
    m->m23 = 0.0f;
    m->m13 = 0.0f;
    m->m03 = 0.0f;
    m->m33 = 1.0f;
    m->m30 = v->x;
    m->m31 = v->y;
    m->m32 = v->z;
}

f32 NuVecDot(NUVEC *a, NUVEC *b);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007064c0
void NuMtxCalcFaceOn(NUMTX *m, NUVEC *v) {
    NUVEC world_up = {0.0f, 1.0f, 0.0f};
    NUVEC right;
    NUVEC up;
    NUVEC forward;
    NUVEC camera_position;
    f32 projection;

    NuMtxGetTranslation(&CameraMtx, &camera_position);
    NuVecSub(&forward, &camera_position, v);
    NuVecNorm(&forward, &forward);

    projection = NuVecDot(&world_up, &forward);
    up.x = world_up.x - forward.x * projection;
    up.y = world_up.y - forward.y * projection;
    up.z = world_up.z - forward.z * projection;
    NuVecNorm(&up, &up);
    NuVecCross(&right, &up, &forward);

    m->m00 = right.x;
    m->m10 = up.x;
    m->m20 = forward.x;
    m->m01 = right.y;
    m->m11 = up.y;
    m->m21 = forward.y;
    m->m02 = right.z;
    m->m12 = up.z;
    m->m22 = forward.z;
    m->m23 = 0.0f;
    m->m13 = 0.0f;
    m->m03 = 0.0f;
    m->m33 = 1.0f;
    m->m30 = v->x;
    m->m31 = v->y;
    m->m32 = v->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007065e0
void NuMtxCalcCheapFaceOn(NUMTX *m, NUVEC *position) {
    NUMTX *view = &vmtx;

    m->m00 = -view->m00;
    m->m10 = view->m01;
    m->m20 = -view->m02;
    m->m01 = -view->m10;
    m->m11 = view->m11;
    m->m21 = -view->m12;
    m->m02 = -view->m20;
    m->m12 = view->m21;
    m->m22 = -view->m22;
    m->m03 = m->m13 = m->m23 = 0.0f;
    m->m33 = 1.0f;
    m->m30 = position->x;
    m->m31 = position->y;
    m->m32 = position->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00706670
extern "C" void NuMtxCalcCheapFaceY(NUMTX *m, NUVEC *position) {
    NUMTX *view = &g_unk00978350;
    NUVEC right;
    NUVEC forward;

    right.x = -view->m00;
    right.y = 0.0f;
    right.z = -view->m20;
    NuVecNorm(&right, &right);
    m->m00 = right.x;
    m->m01 = right.y;
    m->m02 = right.z;
    m->m10 = 0.0f;
    m->m11 = 1.0f;
    m->m12 = 0.0f;
    forward.x = -view->m02;
    forward.y = 0.0f;
    forward.z = -view->m22;
    NuVecNorm(&forward, &forward);
    m->m20 = forward.x;
    m->m21 = forward.y;
    m->m22 = forward.z;
    m->m23 = 0.0f;
    m->m13 = 0.0f;
    m->m03 = 0.0f;
    m->m33 = 1.0f;
    m->m30 = position->x;
    m->m31 = position->y;
    m->m32 = position->z;
}

void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
// GLOBAL: LEGOINDY 0x029f39a0
extern NUVEC g_unk029f39a0;

// FUNCTION: LEGOINDY 0x00706740
void FUN_00706740(f32 *m, NUVEC *dir) {
    NUVEC *row0 = (NUVEC *)m;
    NUVEC *row1 = (NUVEC *)(m + 4);
    NuVecCross(row0, dir, &g_unk029f39a0);
    NuVecNorm(row0, row0);
    *row1 = *dir;
    NuVecCross((NUVEC *)(m + 8), row0, row1);
    m[11] = 0.0f;
    m[7] = 0.0f;
    m[3] = 0.0f;
    m[14] = 0.0f;
    m[13] = 0.0f;
    m[12] = 0.0f;
    m[15] = 1.0f;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007067a0
void NuMtxCalcDebrisFaceOn(NUMTX *m) {
    NUMTX *view = &g_unk00978350;

    m->m00 = -view->m00;
    m->m10 = view->m01;
    m->m20 = -view->m02;
    m->m01 = -view->m10;
    m->m11 = view->m11;
    m->m21 = -view->m12;
    m->m02 = -view->m20;
    m->m12 = view->m21;
    m->m22 = -view->m22;
    m->m03 = m->m13 = m->m23 = 0.0f;
    m->m33 = 1.0f;
}

// GLOBAL: LEGOINDY 0x029f24f0
extern char g_unk029f24f0[0x40];
// GLOBAL: LEGOINDY 0x029f3c28
extern i32 g_nuTimeBarEnabled;
// GLOBAL: LEGOINDY 0x029f3c38
static Mtl6fdbf0 *g_unk029f3c38 = 0;

struct TbView {
    i32 uses_buffer;
    i32 slot_count;
    i32 *a[8];
    i32 visible;
};

extern TbView *g_timeBarTable[16];
extern i32 g_timeBarEngineColours[];
extern i32 g_timeBarDefaultColours[];

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutimebar_gen.cpp"

// Not paired with a LIJ1 address: the functions here need it.
static i32 CreateTimeBar(VARIPTR *buffer, VARIPTR unused, i32 *colours, i32 slot_count) {
    TbView *timebar;
    i32 set;
    i32 i;

    if (buffer != NULL) {
        timebar = (TbView *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + 0x2c;
        memset(timebar, 0, 0x2c);
        timebar->a[0] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[1] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[2] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 8;
        timebar->a[3] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[4] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[5] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[6] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[7] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->uses_buffer = 1;
    } else {
        timebar = (TbView *)NuMemAllocFn(0x2c, TB_FILE, 0xf0);
        memset(timebar, 0, 0x2c);
        timebar->a[0] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf3);
        timebar->a[1] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf4);
        timebar->a[2] = (i32 *)NuMemAllocFn(slot_count * 8, TB_FILE, 0xf5);
        timebar->a[3] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf6);
        timebar->a[4] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf7);
        timebar->a[5] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf8);
        timebar->a[6] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf9);
        timebar->a[7] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xfa);
        timebar->uses_buffer = 0;
    }
    memset(timebar->a[0], 0, slot_count * 4);
    memset(timebar->a[1], 0, slot_count * 4);
    memset(timebar->a[2], 0, slot_count * 4);
    memset(timebar->a[3], 0, slot_count * 4);
    memset(timebar->a[4], 0, slot_count * 4);
    memset(timebar->a[5], 0, slot_count * 4);
    memset(timebar->a[6], 0, slot_count * 4);
    memset(timebar->a[7], 0, slot_count * 4);
    for (i = 0; i < 16; i++) {
        if (g_timeBarTable[i] == NULL) {
            g_timeBarTable[i] = timebar;
            set = i - 1;
            goto found;
        }
    }
    Unk_006d46c0();
    set = 0;
found:
    if (colours != NULL) {
        memcpy(timebar->a[5], colours, slot_count * 4);
    } else if (set == -1) {
        memcpy(timebar->a[5], g_timeBarEngineColours, slot_count * 4);
    } else {
        memcpy(timebar->a[5], g_timeBarDefaultColours, slot_count * 4);
    }
    timebar->slot_count = slot_count;
    timebar->visible = set > 0;
    return set;
}

// FUNCTION: LEGOINDY 0x00706820
void NuTimeBarInitEx(i32 a, i32 b) {
    memset(g_unk029f24f0, 0, 0x40);
    CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 10);
    CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 0x10);
    g_unk029f3c38 = FUN_006fdbf0(0, 1, numtl_renderplane);
    g_unk029f3c38->word = (g_unk029f3c38->word & 0xfffffff2u) | 2;
    NuMtlUpdate(g_unk029f3c38);
    g_nuTimeBarEnabled = 1;
}
