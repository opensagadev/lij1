// gameapi/ripples_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nuvec.h"
#include <stddef.h>

struct RIPPLEEFFECT_s {
    u8 start_color[4];       // 0x00
    u8 end_color[4];         // 0x04
    f32 lifetime;            // 0x08
    f32 initial_size;        // 0x0c
    f32 end_size;            // 0x10
    char texture_name[0x10]; // 0x14
    void *material;          // 0x24
};

i32 NuFParGetWord(NUFPAR *parser);
// GLOBAL: LEGOINDY 0x00ad27c0
extern RIPPLEEFFECT_s *RE_rippleeffect;

i32 NuFParGetInt(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x0062b900
void RE_texture_name(NUFPAR *parser) {
    if (NuFParGetWord(parser) && NuStrLen(parser->word_buf) < 16) {
        NuStrCpy(RE_rippleeffect->texture_name, parser->word_buf);
    }
}

// FUNCTION: LEGOINDY 0x0062b950
void RE_start_colour(NUFPAR *parser) {
    RE_rippleeffect->start_color[0] = NuFParGetInt(parser);
    RE_rippleeffect->start_color[1] = NuFParGetInt(parser);
    RE_rippleeffect->start_color[2] = NuFParGetInt(parser);
    RE_rippleeffect->start_color[3] = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x0062b9a0
void RE_end_colour(NUFPAR *parser) {
    RE_rippleeffect->end_color[0] = NuFParGetInt(parser);
    RE_rippleeffect->end_color[1] = NuFParGetInt(parser);
    RE_rippleeffect->end_color[2] = NuFParGetInt(parser);
    RE_rippleeffect->end_color[3] = NuFParGetInt(parser);
}

struct RIPPLE_NODE {
    u8 pad0[0x30];
    f32 m30, m31, m32; // 0x30
    u8 pad3c[4];
    f32 vx, vy, vz; // 0x40
    u8 pad4c[4];
    f32 initial_size; // 0x50
    f32 size;         // 0x54
    f32 growth;       // 0x58
    u8 start_rgba[4]; // 0x5c
    u8 rgba[4];       // 0x60
    u8 end_rgba[4];   // 0x64
    f32 age;          // 0x68
    f32 lifetime;     // 0x6c
    f32 delay;        // 0x70
    u16 flags;        // 0x74
    u8 pad76[2];
    RIPPLE_NODE *next;     // 0x78
    RIPPLE_NODE *previous; // 0x7c
};

struct RIPPLE_SET {
    u16 capacity;           // 0x00
    u16 active_count;       // 0x02
    RIPPLE_NODE *nodes;     // 0x04
    RIPPLE_NODE *free_head; // 0x08
    RIPPLE_NODE *newest;    // 0x0c
    RIPPLE_NODE *oldest;    // 0x10
};

struct RippleResetView {
    u16 count;
    u16 pad2;
    RIPPLE_NODE *nodes;
    RIPPLE_NODE *head;
    u32 f0c;
    u32 f10;
};

#pragma inline_depth(0)
#pragma inline_depth()

struct RippleMtlEntry {
    char pad0[0x24];
    char *mtl;
};

struct RippleMtlOwner {
    char pad0[0x4808];
    RippleMtlEntry *entries;
    int count;
};

struct NURND_VERTEX3D {
    NUVEC position;
    NUVEC normal;
    u32 colour;
    f32 u, v;
};

f32 NuFParGetFloat(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x0062b9f0
void RE_life(NUFPAR *parser) {
    RE_rippleeffect->lifetime = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0062ba10
void RE_start_radius(NUFPAR *parser) {
    RE_rippleeffect->initial_size = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0062ba30
void RE_end_radius(NUFPAR *parser) {
    RE_rippleeffect->end_size = NuFParGetFloat(parser);
}

#define LM_OF(w) (*(LightningManager **)((u8 *)(w) + 0x53b4))

struct LightningMtlView {
    char pad0[0x3dc];
    void *mtl_a;
    void *mtl_b;
    void DestroyMtls();
};
