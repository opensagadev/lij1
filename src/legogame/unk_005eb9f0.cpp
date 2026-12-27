// legogame/unk_005eb9f0.cpp: ported from lb1 (tools/mapping/port.py).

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
    } extra_terrain_info; // 0x14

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
        u32 flags; // 0xe4

        struct {
            u32 b0 : 1; // 0xe4 bit 0, pushed this frame
            u32 b1 : 1; // pushed last frame
            u32 b2 : 1;
            u32 b3 : 1; // falling
            u32 b4 : 1;
            u32 b5 : 1;
            u32 b6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;         // snapping
            u32 b10 : 1;        // back to snap_origin
            u32 b11 : 1;        // landed
            u32 anim_count : 3; // 0xe4 bits 12-14
            u32 snap_index : 3; // 0xe4 bits 15-17
            u32 visible : 1;    // 0xe4 bit 18
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
            u32 b23 : 1;
            u32 active : 1; // 0xe4 bit 24
            u32 b25 : 1;
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        };
    };

    u32 c0 : 1; // 0xe8
    u32 c1 : 1;
    u32 c2 : 1;
    u32 c3 : 1;
    u8 complete;    // 0xec, bit n = target n reached
    u8 num_parts;   // 0xed
    u8 num_outputs; // 0xee
    u8 padef[0xf4 - 0xef];
} PUSHBLOCK;

typedef struct PUSHBLOCKPROGRESS_s {
    u8 a0[0x10];        // 0x00, complete per block
    u32 f10[1];         // 0x10, visible bits
    u32 f14[1];         // 0x14, b25 bits
    u32 f18[1];         // 0x18, stored bits
    nuvec_s pos[3][16]; // 0x1c, block then its parts
} PUSHBLOCKPROGRESS;

// GLOBAL: LEGOINDY 0x00935fd8
extern char PushBlock_OutputNameBuf[];

char *NuIToA(i32 value, char *buffer, i32 radix);

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void PushBlocks_ResetUnk005ebb30(void *world, void *progress);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

void PushBlocks_Update(void *world, void *unused, f32 dt);

struct PushBlockDirView {
    char pad0[0xa4];
    nuvec_s dir;
    char padb0[0xe4 - 0xb0];
    u32 flags;
};

// FUNCTION: LEGOINDY 0x005eb9f0
void PushBlock_SetDirection(PushBlockDirView *block, nuvec_s *v) {
    if (block != NULL) {
        block->dir.x = -v->x;
        block->dir.y = -v->y;
        block->dir.z = -v->z;
        NuVecScale(&block->dir, &block->dir, 0.005f);
        block->flags |= 0x80;
    }
}

struct Unk60a2f0Ent {
    char pad0[0x58];
    f32 *pos;
    char pad5c[0xe4 - 0x5c];
    u32 flags;
    char padE8[0xf4 - 0xe8];
};

struct Unk60a2f0Ctx {
    char pad0[0x47d0];
    Unk60a2f0Ent *ents;
    i32 count;
};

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

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

void SetAnimFrame(nuhspecial_s *sp, f32 f);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

int NuSpecialExistsFn(nuhspecial_s *sp);

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
// GLOBAL: LEGOINDY 0x00acc800
extern Unk5eba40Vec g_unk00acc800;
// GLOBAL: LEGOINDY 0x00acc80c
extern i32 g_unk00acc80c;

// FUNCTION: LEGOINDY 0x005eba40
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

struct Unklb1x_609_660Obj {
    char pad0[0x30];
    void *p30;
    char pad1[0xe4 - 0x34];
    u32 flags;
};

struct Unklb1x_609_660Src {
    char pad0[0x9db];
    char b9db;
};

struct Unklb1x_608_fc0Obj {
    char pad0[0x5a];
    u16 facing; // 0x5a
    char pad5c[0x80 - 0x5c];
    nuvec_s collision; // 0x80
    char pad8c[0x194 - 0x8c];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1dc - 0x1a4];
    f32 radius; // 0x1dc
    char pad1e0[0x9db - 0x1e0];
    char context; // 0x9db
};

// GLOBAL: LEGOINDY 0x00935fc4
static f32 g_unk00935fc4 = 0.01f;

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// Not paired with a LIJ1 address: the functions here need it.
static __inline f32 PushblocksFabs(f32 value) {
    f32 result;
    *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
    return result;
}

extern f32 g_unklb1x00aca790;

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// Not paired with a LIJ1 address: the functions here need it.
PUSHBLOCK *FUN_005ec4c0(void *world_ptr, void *block_ptr, i32 excluded, PUSHBLOCK **support) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
    nuvec_s *position = block->position;
    i32 i;
    if (support != NULL) {
        *support = NULL;
    }
    for (i = 0; i < world->pushblock_count; ++i) {
        PUSHBLOCK *other;
        i32 overlap_x;
        i32 overlap_y;
        i32 overlap_z;
        if (i == excluded) {
            continue;
        }
        other = &world->pushblocks[i];
        if ((other->flags & 0x2000000u) != 0) {
            continue;
        }
        if (NuSpecialGetVisibilityFn(&other->special) == 0) {
            continue;
        }
        nuvec_s *other_position = other->position;
        nuvec_s offset = *position;
        offset.x -= other_position->x;
        offset.y -= other_position->y;
        offset.z -= other_position->z;
        nuvec_s minimum = other->bounds.min;
        nuvec_s maximum = other->bounds.max;
        minimum.x -= block->bounds.max.x;
        minimum.y -= block->bounds.max.y;
        minimum.z -= block->bounds.max.z;
        maximum.x -= block->bounds.min.x;
        maximum.y -= block->bounds.min.y;
        maximum.z -= block->bounds.min.z;
        if (g_unklb1x00aca790 > 0.0f) {
            minimum.x += g_unklb1x00aca790;
            minimum.y += g_unklb1x00aca790;
            minimum.z += g_unklb1x00aca790;
            maximum.x -= g_unklb1x00aca790;
            maximum.y -= g_unklb1x00aca790;
            maximum.z -= g_unklb1x00aca790;
        }
        overlap_x = offset.x > minimum.x + g_unk00935fc4 && offset.x < maximum.x - g_unk00935fc4;
        overlap_y = offset.y > minimum.y && offset.y < maximum.y;
        overlap_z = offset.z > minimum.z + g_unk00935fc4 && offset.z < maximum.z - g_unk00935fc4;
        if (support != NULL && overlap_x && overlap_z) {
            f32 gap = offset.y - maximum.y;
            if (gap > 0.0f) {
                if (*support != NULL) {
                    PUSHBLOCK *previous = *support;
                    f32 previous_gap;
                    offset = *position;
                    offset.y -= previous->position->y;
                    maximum = previous->bounds.max;
                    maximum.y -= block->bounds.min.y;
                    if (g_unklb1x00aca790 > 0.0f) {
                        maximum.y -= g_unklb1x00aca790;
                    }
                    previous_gap = offset.y - maximum.y;
                    if (previous_gap > gap) {
                        other->supporting_block = previous;
                        *support = other;
                    }
                } else {
                    *support = other;
                }
            }
        }
        if (overlap_x && overlap_y && overlap_z) {
            return other;
        }
    }
    return NULL;
}

// The other block's box as this function keeps it on its frame: max first.
struct PUSHBOUNDSREV {
    nuvec_s max;
    nuvec_s min;
};

struct Unklb1x_609_cc0Pad {
    void *pad0;
};

struct Unklb1x_609_cc0Pl {
    char pad0[0x112c];
    Unklb1x_609_cc0Pad *p112c;
};

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

struct Unklb1x_60a_3a0Pad {
    void *pad0;
};

struct Unklb1x_60a_3a0Pl {
    char pad0[0x112c];
    Unklb1x_60a_3a0Pad *p112c;
};

struct Unklb1x_60a_3a0 {
    char pad0[0x30];
    Unklb1x_60a_3a0Pl *player;
    char pad1[0xe4 - 0x34];
    u32 flags;
    char pad2[4];
    u8 bits;
};

// The object that pushes, past what GameObject_s names.
struct PushBlockPusher {
    u8 pad0[0x1440];
    nuvec_s target_velocity; // 0x1440
};

// The playback fields of nuinstanim_s.
struct PushBlockAnim {
    u8 pad0[0x40];
    f32 tfactor; // 0x40
    u8 pad44[0x4c - 0x44];
    f32 ltime;         // 0x4c
    u32 flags;         // 0x50, 1 playing
    f32 saved_tfactor; // 0x54
};

extern "C" {}

struct NearBoxEnt {
    char pad0[0x58];
    f32 *p58;
    char pad5c[0x88];
    u32 flagse4;
    char pade8[0xc];
};

struct NearBoxWorld {
    char pad0[0x47d0];
    NearBoxEnt *ents;
    i32 count;
};

// Not paired with a LIJ1 address: the functions here need it.
NearBoxEnt *FUN_005ee5a0(NearBoxWorld *world, nuvec_s *position, f32 range) {
    if (world == NULL || position == NULL) {
        return NULL;
    }
    nuvec_s maximum;
    nuvec_s minimum;
    minimum.x = position->x - range;
    minimum.y = position->y - range;
    minimum.z = position->z - range;
    maximum.x = position->x + range;
    maximum.y = position->y + range;
    maximum.z = position->z + range;
    NearBoxEnt *nearest = NULL;
    f32 nearest_distance = 1e9f;
    NearBoxEnt *block = world->ents;
    for (i32 index = 0; index < world->count; ++index, ++block) {
        if ((block->flagse4 & 0x40000) == 0 || (block->flagse4 & 0x1000000) == 0 || (block->flagse4 & 0x100) != 0) {
            continue;
        }
        nuvec_s *candidate = (nuvec_s *)block->p58;
        if (candidate->x < minimum.x || candidate->x > maximum.x || candidate->z < minimum.z || candidate->z > maximum.z ||
            candidate->y < minimum.y || candidate->y > maximum.y) {
            continue;
        }
        f32 distance = NuVecDistSqr(position, candidate, NULL);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest = block;
        }
    }
    return nearest;
}

// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00934a20
extern i16 g_unk00934a20;
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

// FUNCTION: LEGOINDY 0x005ee700
i32 FUN_005ee700(void) {
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    if (g_unk00934a20 == -1) {
        return 0;
    }
    for (i32 index = 0; index < 8; ++index) {
        if (Player[index] != NULL && (Player[index]->b1fc & 0x80) && ((void **)Player[index]->p50->p0c)[g_unk00934a20] != NULL &&
            FUN_005ee5a0((NearBoxWorld *)WORLD, &Player[index]->v80, 2.0f) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void *PushBlocks_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->pushblocks = NULL;
    world->pushblock_count = 0;
    if (world->current_level->max_pushblocks > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->pushblocks = (PUSHBLOCK *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_pushblocks * sizeof(PUSHBLOCK);
    }
    return world->pushblocks;
}

// FUNCTION: LEGOINDY 0x005ee7e0
void PushBlocks_Reset(void *world, void *unused, void *progress) {
    PushBlocks_ResetUnk005ebb30(world, progress);
}

// Not paired with a LIJ1 address: the functions here need it.
void PushBlock_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    block->active = active != 0;
    if (active) {
        WORLDINFO_s *world = WORLD;
        i32 i;
        for (i = 0; i < world->pushblock_count; i++) {
            if (block == &world->pushblocks[i]) {
                break;
            }
        }
        if (i < world->pushblock_count) {
            PushBlock_ActivateUnk005eba40(world, block, i);
        }
        block->visible = 1;
    }
}

// FUNCTION: LEGOINDY 0x005ee880
void PushBlock_SetVisibility(GIZMO *gizmo, i32 visible) {
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    block->visible = visible != 0;
    NuSpecialSetVisibility(&block->special, visible);
    for (i32 i = 0; i < block->num_parts; i++) {
        NuSpecialSetVisibility(&block->parts[i], block->visible);
    }
}

// FUNCTION: LEGOINDY 0x005ee8f0
i32 PushBlocks_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_pushblocks;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void PushBlocks_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->pushblock_count; i++) {
        if (NuStrLen(world->pushblocks[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->pushblocks[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x005ee980
char *PushBlock_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((PUSHBLOCK *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x005ee9a0
i32 PushBlock_IsCompleteUnk005ee9a0(PUSHBLOCK *block, i32 target) {
    if (block != NULL) {
        if (target == 0) {
            if (block->complete != 0) {
                return 1;
            }
            return 0;
        }
        if (block->complete & (1 << target)) {
            return 1;
        }
        return 0;
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005ee9e0
i32 PushBlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    if (block != NULL) {
        if (PushBlock_IsCompleteUnk005ee9a0(block, output) > 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005eea20
char *PushBlock_GetOutputName(GIZMO *gizmo, i32 output) {
    if (output < 0 || output > ((PUSHBLOCK *)gizmo->object)->num_outputs) {
        return NULL;
    }
    if (output == 0) {
        return "Any Complete";
    }
    NuIToA(output, PushBlock_OutputNameBuf, 10);
    NuStrCat(PushBlock_OutputNameBuf, " Complete");
    return PushBlock_OutputNameBuf;
}

// FUNCTION: LEGOINDY 0x005eea70
i32 PushBlock_GetNumOutputs(GIZMO *gizmo) {
    return ((PUSHBLOCK *)gizmo->object)->num_outputs;
}

// FUNCTION: LEGOINDY 0x005eea80
void *PushBlocks_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(PUSHBLOCKPROGRESS));
}

// FUNCTION: LEGOINDY 0x005eeaa0
void Push_ClearProgress(void *world, void *progress_ptr) {
    PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->f14, 0, sizeof(progress->f14));
        memset(progress->f10, -1, sizeof(progress->f10));
        memset(progress->f18, 0, sizeof(progress->f18));
        memset(progress->pos[0], 0, 0);
        memset(progress->a0, 0, sizeof(progress->a0));
        memset(progress->pos[1], 0, sizeof(progress->pos[1]) * 2);
    }
}

extern nuvec_s v000;

int NuSpecialExistsFn(nuhspecial_s *sp);

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);

// Not paired with a LIJ1 address: the functions here need it.
void Push_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
    PUSHBLOCK *pb;
    i32 i;
    i32 j;
    Push_ClearProgress(world, progress);
    if (progress == NULL || world == NULL) {
        return;
    }
    pb = world->pushblocks;
    if (pb == NULL) {
        return;
    }
    for (i = 0; i < world->pushblock_count; i++, pb++) {
        if (i >= 16) {
            break;
        }
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        if (!pb->visible) {
            progress->f10[word] &= ~bit;
        }
        if (pb->b25) {
            progress->f14[word] |= bit;
        }
        if (NuSpecialExistsFn(&pb->special)) {
            progress->pos[0][i] = *(nuvec_s *)&NuSpecialGetInstanceMtx(&pb->special)->m30;
        } else {
            progress->pos[0][i] = v000;
        }
        for (j = 0; j < pb->num_parts; j++) {
            nuhspecial_s *sp = &pb->parts[j];
            if (sp != NULL) {
                if (NuSpecialExistsFn(sp)) {
                    progress->pos[j + 1][i] = *(nuvec_s *)&NuSpecialGetInstanceMtx(sp)->m30;
                } else {
                    progress->pos[j + 1][i] = v000;
                }
            }
        }
        progress->a0[i] = pb->complete;
        progress->f18[word] |= bit;
    }
}

static i32 g_pushblock_version = -1;

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

char *NuSpecialGetName(nuhspecial_s *sp);

i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name, i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix, char *suffix);

// Not paired with a LIJ1 address: the functions here need it.
static i32 PushBlocks_Load(void *world_ptr, void *) {
    WORLDINFO_s *world = static_cast<WORLDINFO_s *>(world_ptr);
    if (world->pushblock_count == 0) {
        g_pushblock_version = EdFileReadInt();
        world->pushblock_count = EdFileReadInt();
        i32 file_index = 0;
        i32 valid_count = 0;
        char special_name[256];
        i32 length;
        for (; file_index < world->pushblock_count; ++file_index) {
            PUSHBLOCK *block = &world->pushblocks[valid_count];
            i32 missing = 0;
            memset(special_name, 0, sizeof(special_name));
            length = EdFileReadChar();
            EdFileRead(special_name, length);
            if (Gizmo_FindNuSpecial(world->scn140, &block->special, special_name, 1, world->gizmoSys2b0c, const_cast<char *>("PushBlock"),
                                    block->name) == 0) {
                missing = 1;
            } else {
                NuStrCpy(block->name, NuSpecialGetName(&block->special));
            }
            if (g_pushblock_version >= 8) {
                memset(special_name, 0, sizeof(special_name));
                length = EdFileReadChar();
                EdFileRead(special_name, length);
                NuStrCpy(block->name, special_name);
            }
            block->f40 = EdFileReadFloat();
            block->flags &= ~0x04000000u;
            if (EdFileReadChar() != 0) {
                block->flags |= 0x04000000u;
            }
            block->flags &= ~0x08000000u;
            if (EdFileReadChar() != 0) {
                block->flags |= 0x08000000u;
            }
            block->flags &= ~0x00100000u;
            if (EdFileReadChar() != 0) {
                block->flags |= 0x00100000u;
            }
            block->flags &= ~0x00200000u;
            if (EdFileReadChar() != 0) {
                block->flags |= 0x00200000u;
            }
            if (g_pushblock_version >= 4) {
                block->flags &= ~0x20000000u;
                if (EdFileReadChar() != 0) {
                    block->flags |= 0x20000000u;
                }
                block->flags &= ~0x40000000u;
                if (EdFileReadChar() != 0) {
                    block->flags |= 0x40000000u;
                }
            }
            if (g_pushblock_version >= 5) {
                block->flags &= ~0x00400000u;
                if (EdFileReadChar() != 0) {
                    block->flags |= 0x00400000u;
                }
                block->flags &= ~0x00800000u;
                if (EdFileReadChar() != 0) {
                    block->flags |= 0x00800000u;
                }
            }
            block->num_parts = 0;
            if (g_pushblock_version >= 3) {
                const u8 count = static_cast<u8>(EdFileReadChar());
                block->num_parts = count;
                for (i32 index = 0; index < count; ++index) {
                    memset(special_name, 0, sizeof(special_name));
                    length = EdFileReadChar();
                    EdFileRead(special_name, length);
                    special_name[16] = '\0';
                    if (Gizmo_FindNuSpecial(world->scn140, &block->parts[index], special_name, 1, world->gizmoSys2b0c,
                                            const_cast<char *>("PushBlockLinkObject"), block->name) == 0) {
                        --block->num_parts;
                    }
                }
            }
            block->flags &= ~0x80000000u;
            if (g_pushblock_version >= 6) {
                if (EdFileReadChar() != 0) {
                    block->flags |= 0x80000000u;
                }
                block->fe0 = EdFileReadFloat();
            } else {
                block->fe0 = 1.0f;
            }
            if (g_pushblock_version >= 7) {
                block->c0 = 0;
                if (EdFileReadChar() != 0) {
                    block->c0 = 1;
                }
                block->c1 = 0;
                if (EdFileReadChar() != 0) {
                    block->c1 = 1;
                }
                block->c2 = 0;
                if (EdFileReadChar() != 0) {
                    block->c2 = 1;
                }
                block->c3 = 0;
                if (EdFileReadChar() != 0) {
                    block->c3 = 1;
                }
            } else {
                block->c0 = 0;
                block->c1 = 0;
                block->c2 = 0;
                block->c3 = 1;
            }
            if (missing == 0) {
                block->flags |= 0x01000000u;
                ++valid_count;
            }
        }
        world->pushblock_count = valid_count;
        return 1;
    }
    return 0;
}

void PushBlocks_PostLoad(void *world, void *unused);

struct PushBlockHatSlot {
    u8 pad0[0x8];
    nuhspecial_s special; // 0x08
    u8 pad14[0x16 - 0x14];
    u16 flags; // 0x16
};

struct PushBlockHatView {
    u8 pad0[0x47d0];
    PUSHBLOCK *pushblocks; // 0x47d0
    i32 pushblock_count;   // 0x47d4
    u8 pad47d8[0x481c - 0x47d8];
    PushBlockHatSlot *slots; // 0x481c
    i32 slot_count;          // 0x4820
};

// GLOBAL: LEGOINDY 0x00acc7e4
i32 pushblock_gizmotype_id;

struct PushBlockPickView {
    char pad0[0x4];
    char *p4;
    char pad8[0x100 - 8];
    i16 platinst;
};

// Not paired with a LIJ1 address: the functions here need it.
i32 PushBlock_BoltHitPlat(void *world_ptr, void *blocks_ptr, PushBlockPickView *ctx) {
    char *world = (char *)world_ptr;
    char *blk = (char *)blocks_ptr;
    if (blk != NULL) {
        for (i32 i = 0; i < *(i32 *)(world + 0x47d4); i++, blk += 0xf4) {
            u32 fl = *(u32 *)(blk + 0xe4);
            if ((fl & 0x40000) && (fl & 0x1000000) && !(fl & 0x2000000)) {
                i32 pi = FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)(blk + 0x24)));
                if (pi != -1 && pi == ctx->platinst) {
                    if (ctx->p4 != NULL) {
                        nuvec_s v;
                        NuVecSub(&v, (nuvec_s *)(ctx->p4 + 0x80), *(nuvec_s **)(blk + 0x58));
                        if (v.x == v.z) {
                            if (v.x < 0.0f) {
                                v.x = -(qrand() * (f64)1.52590219e-05f);
                                v.z = -(qrand() * (f64)1.52590219e-05f);
                            } else {
                                v.x = qrand() * (f64)1.52590219e-05f;
                                v.z = qrand() * (f64)1.52590219e-05f;
                            }
                        }
                        if (PushblocksFabs(v.x) > PushblocksFabs(v.z)) {
                            v.z = 0.0f;
                        } else {
                            v.x = 0.0f;
                        }
                        NuVecNorm(&v, &v);
                        PushBlock_SetDirection((PushBlockDirView *)blk, &v);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005ef2e0
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id) {
    static char *name = "PushBlocks";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(PUSHBLOCKPROGRESS);
    addtype.fns.get_max_gizmos_fn = PushBlocks_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = PushBlocks_AddGizmos;
    addtype.fns.early_update_fn = PushBlocks_Update;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = PushBlock_GetGizmoName;
    addtype.fns.get_output_fn = PushBlock_GetOutput;
    addtype.fns.get_output_name_fn = PushBlock_GetOutputName;
    addtype.fns.get_num_outputs_fn = PushBlock_GetNumOutputs;
    addtype.fns.activate_fn = PushBlock_Activate;
    addtype.fns.set_visibility_fn = PushBlock_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)PushBlock_BoltHitPlat;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = PushBlocks_AllocateProgressData;
    addtype.fns.clear_progress_fn = Push_ClearProgress;
    addtype.fns.store_progress_fn = Push_StoreProgress;
    addtype.fns.reset_fn = PushBlocks_Reset;
    addtype.fns.reserve_buffer_space_fn = PushBlocks_ReserveBufferSpace;
    addtype.fns.load_fn = PushBlocks_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = PushBlocks_PostLoad;
    addtype.fns.add_level_sfx_fn = NULL;
    pushblock_gizmotype_id = type_id;
    return &addtype;
}

struct Unk5ef400Pos {
    char pad0[4];
    f32 f4;
};

struct Unk5ef400Obj {
    f32 f0;
    f32 f4;
    char pad8[0x1c - 8];
    Unk5ef400Obj *p1c;
    char pad20[0x58 - 0x20];
    Unk5ef400Pos *p58;
    char pad5c[0xcc - 0x5c];
    f32 fcc;
    char padd0[0xd8 - 0xd0];
    f32 fd8;
};

// FUNCTION: LEGOINDY 0x005ef400
void FUN_005ef400(void *a, Unk5ef400Obj *o, void *c) {
    FUN_005ec4c0(a, (PUSHBLOCK *)o, (i32)c, (PUSHBLOCK **)&o->p1c);
    f64 k = g_unk00935fc4;
    if (o->p1c != 0) {
        o->f4 = o->p1c->p58->f4 + o->p1c->fd8 + k;
    }
    f32 t = o->fcc + o->p58->f4;
    t = t - o->f4;
    o->f0 = t;
    if (t > k + 0.0) {
        o->p58->f4 = o->p58->f4 - t;
        o->f0 = 0.0f;
    }
}

struct Unklb1x_60c_770Scene {
    char pad0[0x54];
    void **animations; // 0x54
};

struct Unklb1x_60c_770Special {
    Unklb1x_60c_770Scene *scene;
};

struct Unk60c770Anim {
    char pad0[0x50];
    u32 flags; // 0x50
    char pad54[0x5c - 0x54];
    u16 animation_index; // 0x5c
};

struct Unklb1x_60c_770Level {
    char pad0[0x112];
    u8 max_endpos; // 0x112
};

struct Unklb1x_60c_770World {
    char pad0[0x104];
    variptr_u buffer; // 0x104
    char pad108[0x12c - 0x108];
    Unklb1x_60c_770Level *level; // 0x12c
    char pad130[0x47d0 - 0x130];
    PUSHBLOCK *blocks;  // 0x47d0
    i32 block_count;    // 0x47d4
    nuvec_s *positions; // 0x47d8
    i32 position_count; // 0x47dc
};

// GLOBAL: LEGOINDY 0x00acc80c
extern i32 g_unk00acc80c;
