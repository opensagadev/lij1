// nu2api/nu3d/unk_00704440.cpp: ported from lb1 (tools/mapping/port.py).
#include <xmmintrin.h>

#include "lb1/nu2api/nu2api_types.h"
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

typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);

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

u16 UnicodeToIndexFast(vucharidx_s *map, i32 count, u16 unicode);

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

// GLOBAL: LEGOINDY 0x029f2308
extern QfDim **g_unk029f2308;

#include "lb1/nu2api/numath/nuinline_unk.h"

// The original calls this header static at every site in this TU.
static __declspec(noinline) void NuPrim2DAddCLR(u32 c);
struct PrimMtl;
// GLOBAL: LEGOINDY 0x029f3b88
extern f32 g_unk029f3b88;

void FUN_006c5bf0(i32 mode);

void FUN_006cc6a0(u32 primitive_type, u32 vertex_format, PrimMtl *material, NUMTX *matrix);

void FUN_006cc500(u32 primitive_type, u32 vertex_format, PrimMtl *material);

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) u16 UnicodeToIndexFast(QfVucharidx *map, i32 count, u16 unicode) {
    i32 middle = count / 2;
    i32 low;
    i32 high;
    if (unicode > map[count - 1].unicode) {
        return 0xffff;
    }
    low = 0;
    high = count - 1;
    while (map[middle].unicode != unicode) {
        if (high == low + 1) {
            if (map[high].unicode == unicode) {
                return map[high].index;
            }
            if (map[low].unicode == unicode) {
                return map[low].index;
            }
            return 0xffff;
        }
        if (map[middle].unicode > unicode) {
            high = middle;
            middle = (low + high) >> 1;
        } else if (map[middle].unicode < unicode) {
            low = middle;
            middle = (low + high) >> 1;
        } else if (high == low) {
            return 0xffff;
        }
    }
    return map[middle].index;
}

namespace {
    // Not paired with a LIJ1 address: the functions here need it.
    __declspec(noinline) u16 NuQFntEncodeUnicodeChar(VUFNT *fontp, u16 character) {
        QfVufnt *font = (QfVufnt *)fontp;
        if (font == NULL) {
            font = (QfVufnt *)system_qfont;
        }
        if (font == NULL) {
            return 0xffff;
        }
        return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
    }
} // namespace
  // namespace

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

void NuPrimFlushCount2(void);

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

// FUNCTION: LEGOINDY 0x00704440
void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags) {
    QfRender *render_data = font->platform_data;
    f32 x = render_data->x;
    f32 y = render_data->y;
    f32 z = render_data->z;
    f32 inverse_texture_width;
    f32 inverse_texture_height;
    f32 height;
    f32 space_width;
    u32 colour;
    u32 is_3d;
    u16 character;

    if (text != NULL) {
        if (font->material->texture_id > 0) {
            inverse_texture_width = 1.0f / g_unk029f2308[font->material->texture_id - 1]->width;
            inverse_texture_height = 1.0f / g_unk029f2308[font->material->texture_id - 1]->height;
        } else {
            inverse_texture_width = 1.0f;
            inverse_texture_height = 1.0f;
        }

        height = font->height * *font->y_scale;
        if (g_unk029f3b88 != 0.0f) {
            space_width = g_unk029f3b88 * *font->x_scale;
        } else {
            space_width = font->space_width * *font->x_scale;
        }

        g_unk029dde2c++;
        FUN_006c5bf0(0);
        is_3d = flags & 4;
        if (is_3d) {
            FUN_006cc6a0(12, 7, (PrimMtl *)font->material, (NUMTX *)font->platform_data->pad);
        } else {
            FUN_006cc500(16, 7, (PrimMtl *)font->material);
        }

        colour = render_data->colour;
        while ((character = *text) != 0) {
            ++text;
            QfVufntChar *glyph = &font->glyphs[character];
            f32 glyph_width;
            if (character == 0x20) {
                glyph_width = space_width;
            } else {
                glyph_width = glyph->width * *font->x_scale;
            }
            f32 left;
            f32 top;
            f32 bottom;
            f32 right;

            if (is_3d) {
                top = y - height;
                bottom = y;
            } else {
                top = y;
                bottom = y + height;
            }
            if ((flags & 1) != 0 && (u16)(character - 0x30) <= 9) {
                i16 zero_index = (i16)NuQFntEncodeUnicodeChar(font, 0x30);
                QfVufntChar *zero = &font->glyphs[zero_index];
                f32 digit_width = zero->width * *font->x_scale;
                f32 offset = digit_width - glyph_width;
                left = offset + x;
                right = offset + x + glyph_width;
                glyph_width = digit_width;
            } else {
                left = x;
                right = left + glyph_width;
            }
            if (character != 0x20) {
                if (is_3d) {
                    f32 u0 = inverse_texture_width * glyph->x;
                    f32 v0 = inverse_texture_height * glyph->y;
                    f32 u1 = (glyph->width + glyph->x) * inverse_texture_width;
                    f32 v1 = (glyph->y + font->height) * inverse_texture_height;
                    QFNT_VERTEX(colour, left, top, z, u0, v1);
                    QFNT_VERTEX(colour, right, top, z, u1, v1);
                    QFNT_VERTEX(colour, right, bottom, z, u1, v0);
                    QFNT_VERTEX(colour, right, bottom, z, u1, v0);
                    QFNT_VERTEX(colour, left, bottom, z, u0, v0);
                    QFNT_VERTEX(colour, left, top, z, u0, v1);
                } else {
                    struct Unk029dde20 *vertex;
                    f32 u0;
                    f32 v0;
                    f32 u1;
                    f32 v1;
                    NuPrim2DAddCLR(colour);
                    v0 = inverse_texture_height * glyph->y;
                    u0 = inverse_texture_width * glyph->x;
                    vertex = *g_unk029dde20;
                    vertex->u = u0;
                    vertex->v = v0;
                    NuPrim2DAddXYZ(left, top, 0.0f);
                    NuPrim2DAddCLR(colour);
                    v1 = (glyph->y + font->height) * inverse_texture_height;
                    u1 = (glyph->x + glyph->width) * inverse_texture_width;
                    vertex = *g_unk029dde20;
                    vertex->u = u1;
                    vertex->v = v1;
                    NuPrim2DAddXYZ(right, bottom, 0.0f);
                }
            }
            x += font->ic_gap * *font->x_scale + glyph_width;
        }

        if (is_3d) {
            NuPrimFlushCount2();
        } else {
            NuPrimFlushCount();
        }
        g_unk029dde2c--;
        FUN_006c5bf0(g_unk00b0b9f8[g_unk029dde2c]);
    }
}

struct Unk029f2cbcBlur {
    i32 enabled;
    NUMTX previous;
    NUMTX current;
    f32 frame_time;
    f32 scale;
};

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

struct Unk00705fd0Occlusion {
    u8 initialized;
    u8 enabled;
    char pad2[0x152];

    struct Set {
        char pad0[0x14];
        u8 queries_prepared;
    } *current_set;
};

struct TbView {
    i32 uses_buffer;
    i32 slot_count;
    i32 *a[8];
    i32 visible;
};

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutimebar_gen.cpp"
