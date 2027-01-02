// legogame/unk_005eb9f0.cpp: ported from lb1.

#include <new>
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include <stdlib.h>

// The rest of this TU is the Mac's PushBlocks file (.. PushBlocks
// RegisterGizmo 0x60c5d0); callbacks named by their RegisterGizmo slot.

#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char PushBlock_OutputNameBuf[24] = "Any Complete";

struct PUSHBOUNDS {
    nuvec_s min;
    nuvec_s max;
};

typedef struct PUSHBLOCK_s {
    f32 ground_offset;  // 0x00
    f32 ground_height;  // 0x04
    f32 snap_timer;     // 0x08
    f32 settled_height; // 0x0c
    i8 terrain_info[4]; // 0x10

    union {
        i8 bytes[4];
        u32 word;
    } extra_terrain_info;

    u32 previous_extra_terrain_info;               // 0x18
    struct PUSHBLOCK_s *supporting_block;          // 0x1c
    struct PUSHBLOCK_s *previous_supporting_block; // 0x20
    nuhspecial_s special;                          // 0x24
    void *pushing_object;                          // 0x30
    i32 platform_id;                               // 0x34
    u8 pad38[0x40 - 0x38];
    f32 f40;                 // 0x40
    char name[0x10];         // 0x44
    nuvec_s *snap_positions; // 0x54
    nuvec_s *position;       // 0x58
    nuhspecial_s parts[1];   // 0x5c, num_parts of them
    u8 pad68[0x74 - 0x68];
    nuvec_s origins[2];      // 0x74
    nuvec_s snap_origins[2]; // 0x8c, where the parts were when a snap began
    nuvec_s velocity;        // 0xa4
    nuvec_s target_velocity; // 0xb0
    nuvec_s snap_origin;     // 0xbc
    PUSHBOUNDS bounds;       // 0xc8
    f32 fe0;                 // 0xe0

    union {
        u32 flags;

        struct {
            u32 b0 : 1;
            u32 b1 : 1;
            u32 b2 : 1;
            u32 b3 : 1;
            u32 b4 : 1;
            u32 b5 : 1;
            u32 b6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;
            u32 b10 : 1;
            u32 b11 : 1;
            u32 anim_count : 3;
            u32 snap_index : 3;
            u32 visible : 1;
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
            u32 b23 : 1;
            u32 active : 1;
            u32 b25 : 1;
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        };
    };

    u32 c0 : 1;
    u32 c1 : 1;
    u32 c2 : 1;
    u32 c3 : 1;
    u8 complete;    // 0xec, bit n = target n reached
    u8 num_parts;   // 0xed
    u8 num_outputs; // 0xee
    u8 padef[0xf0 - 0xef];
} PUSHBLOCK;

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

struct PushBlockDirView {
    char pad0[0xa4];
    nuvec_s dir;
    char padb0[0xe4 - 0xb0];
    u32 flags;
};

f32 Unk_InlineUser_005eb900(f32 f) {
    return NuFabs(f);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_005eb920(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_005eb9c0(i32 angle) {
    return NuCosApprox(angle);
}

extern "C" void KnockPushBlock(PushBlockDirView *block, nuvec_s *v) {
    if (block != NULL) {
        block->dir.x = -v->x;
        block->dir.y = -v->y;
        block->dir.z = -v->z;
        NuVecScale(&block->dir, &block->dir, 0.005f);
        block->flags |= 0x80;
    }
}

struct Unk5eba40Vec {
    u32 x, y, z;
};

struct Unk5eba40View {
    char pad0[0x24];
    nuhspecial_s special;
    i32 i30;
    i32 i34;
    char pad38[0x54 - 0x38];
    f32 *p54;
    f32 *p58;
    char pad5c[0xc8 - 0x5c];
    Unk5eba40Vec min;
    Unk5eba40Vec max;
    char pade0[4];
    u32 flags;
    char pade8[4];
    u8 complete;
};

extern "C" i32 FindPlatInst(i32 instance);

extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

void SetAnimFrame(nuhspecial_s *sp, f32 f);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
extern Unk5eba40Vec g_unk00acc800;
extern i32 g_unk00acc80c;

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index) {
    Unk5eba40View *b = (Unk5eba40View *)block;
    b->i34 = FindPlatInst(NuSpecialGetInstanceix(&b->special));
    SetAnimFrame(&b->special, 1.0f);
    b->flags &= 0xfdfc70f2;
    b->i30 = 0;
    b->complete = 0;
    if (NuSpecialExistsFn(&b->special)) {
        NuSpecialGetBounds(&b->special, (nuvec_s *)&b->min, (nuvec_s *)&b->max);
        Unk5eba40Vec *m = (Unk5eba40Vec *)((f32 *)NuSpecialGetInstanceMtx(&b->special) + 12);
        b->p58 = (f32 *)m;
        if ((b->flags & 0x7000) > 0 && g_unk00acc80c == 0) {
            *m = *(Unk5eba40Vec *)b->p54;
        }
    } else {
        b->min = g_unk00acc800;
        b->max = g_unk00acc800;
        b->p58 = (f32 *)&g_unk00acc800;
    }
}

typedef struct PUSHBLOCKPROGRESS_s {
    u8 a0[0x10];        // 0x00, complete per block
    u32 f10[1];         // 0x10, visible bits
    u32 f14[1];         // 0x14, b25 bits
    u32 f18[1];         // 0x18, stored bits
    nuvec_s pos[3][16]; // 0x1c, block then its parts
} PUSHBLOCKPROGRESS;

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
struct nuinstanim_s *NuSpecialGetInstAnim(struct nuhspecial_s *sp);
extern "C" void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);
extern "C" void NuSpecialUpdate(nuhspecial_s *special);

// from lb1 legogame/unk_00608b00.cpp
void PushBlocks_ResetUnk005ebb30(void *world_ptr, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    PUSHBLOCK *block = world->pushblocks;
    if (block == NULL) {
        return;
    }
    PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
    for (i32 index = 0; index < world->pushblock_count; ++index, ++block) {
        if (progress != NULL && index < 16) {
            const i32 word = index / 32;
            const u32 bit = 1u << (index & 31);
            block->b25 = (progress->f14[word] & bit) != 0;
            block->visible = (progress->f10[word] & bit) != 0;
            if (block->visible == 0) {
                NuSpecialSetVisibility(&block->special, 0);
                block->visible = 0;
                for (i32 part = 0; part < block->num_parts; ++part) {
                    NuSpecialSetVisibility(&block->parts[part], 0);
                }
            }
            if ((progress->f18[word] & bit) != 0) {
                void *animation = NuSpecialGetInstAnim(&block->special);
                if (block->visible == 0 && animation != NULL) {
                    NUMTX evaluated;
                    NUMTX *matrix = NuSpecialGetInstanceMtx(&block->special);
                    EvalAnim(&block->special, 1.0f, &evaluated, 0);
                    *(nuvec_s *)&matrix->m30 = *(nuvec_s *)&evaluated.m30;
                    NuSpecialUpdate(&block->special);
                    for (i32 part = 0; part < block->num_parts; ++part) {
                        nuhspecial_s *special = &block->parts[part];
                        if (special != NULL) {
                            matrix = NuSpecialGetInstanceMtx(special);
                            EvalAnim(special, 1.0f, &evaluated, 0);
                            *(nuvec_s *)&matrix->m30 = *(nuvec_s *)&evaluated.m30;
                            NuSpecialUpdate(special);
                        }
                    }
                } else {
                    NUMTX *matrix = NuSpecialGetInstanceMtx(&block->special);
                    *(nuvec_s *)&matrix->m30 = progress->pos[0][index];
                    NuSpecialUpdate(&block->special);
                    for (i32 part = 0; part < block->num_parts; ++part) {
                        nuhspecial_s *special = &block->parts[part];
                        if (special != NULL) {
                            matrix = NuSpecialGetInstanceMtx(special);
                            *(nuvec_s *)&matrix->m30 = progress->pos[part + 1][index];
                            NuSpecialUpdate(special);
                        }
                    }
                }
            }
            block->complete = progress->a0[index];
        }
    }
}
