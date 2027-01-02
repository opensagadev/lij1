// legogame/unk_005ef2e0.cpp: ported from lb1.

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
f32 g_unk009360b8 = -0.001f;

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
    u8 padef[0xf0 - 0xef];
} PUSHBLOCK;

typedef struct PUSHBLOCKPROGRESS_s {
    u8 a0[0x10];        // 0x00, complete per block
    u32 f10[1];         // 0x10, visible bits
    u32 f14[1];         // 0x14, b25 bits
    u32 f18[1];         // 0x18, stored bits
    nuvec_s pos[3][16]; // 0x1c, block then its parts
} PUSHBLOCKPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

void PushBlocks_Update(void *world, void *unused, f32 dt);

struct PushBlockDirView {
    char pad0[0xa4];
    nuvec_s dir;
    char padb0[0xe4 - 0xb0];
    u32 flags;
};

void KnockPushBlock(PushBlockDirView *block, nuvec_s *v);

extern "C" i32 FindPlatInst(i32 instance);

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);

void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);

static f32 PushBlockGapEpsilon = 0.01f;

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

static __inline f32 PushblocksFabs(f32 value) {
    f32 result;
    *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
    return result;
}

extern f32 g_unklb1x00aca790;

extern "C" PUSHBLOCK *BlockInBlock(void *world_ptr, void *block_ptr, i32 excluded, PUSHBLOCK **support);

void *PushBlocks_ReserveBufferSpace(void *world_ptr);

void PushBlocks_Reset(void *world, void *unused, void *progress);

void PushBlock_Activate(GIZMO *gizmo, i32 active);

void PushBlock_SetVisibility(GIZMO *gizmo, i32 visible);

i32 PushBlocks_GetMaxGizmos(void *world_ptr);

void PushBlocks_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused);

char *GizPush_GetGizmoName(GIZMO *gizmo);

i32 PushBlock_GetOutput(GIZMO *gizmo, i32 output, i32 b);

char *PushBlock_GetOutputName(GIZMO *gizmo, i32 output);

i32 PushBlock_GetNumOutputs(GIZMO *gizmo);

void *PushBlocks_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);

void Push_ClearProgress(void *world, void *progress_ptr);

extern "C" nuvec_s v000;

void Push_StoreProgress(void *world_ptr, void *unused, void *progress_ptr);

static i32 g_pushblock_version = -1;

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" char *NuSpecialGetName(nuhspecial_s *sp);

i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name, i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix, char *suffix);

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

struct PushBlockHatSlot {
    u8 pad0[0x8];
    nuhspecial_s special; // 0x08
    u8 pad14[0x16 - 0x14];
    u16 flags; // 0x16
};

struct PushBlockHatView {
    u8 gap0[0x479c - 0x0];
    PUSHBLOCK *pushblocks;
    i32 pushblock_count;
    u8 pad47a4[0x47e8 - 0x47a4];
    PushBlockHatSlot *slots;
    i32 slot_count;
};

// from lb1 legogame/unk_00608b00.cpp
void PushBlocks_PostLoad(void *world_ptr, void *) {
    PushBlockHatView *world = (PushBlockHatView *)world_ptr;
    if (world->pushblocks != 0 && world->slots != 0) {
        PUSHBLOCK *block = world->pushblocks;
        for (i32 i = 0; i < world->pushblock_count; i++, block++) {
            PushBlockHatSlot *slot = world->slots;
            for (i32 j = 0; j < world->slot_count; j++, slot++) {
                if (NuSpecialExistsFn(&slot->special) &&
                    NuStrICmp(NuSpecialGetName(&block->special), NuSpecialGetName(&slot->special)) == 0) {
                    slot->flags |= 1;
                }
            }
        }
    }
}

struct bolt_s {
    u8 pad0[0x4];
    GameObject_s *owner; // 0x04
    u8 pad8[0x100 - 0x8];
    i16 platinst; // 0x100
};

i32 Pushblocks_BoltHitPlat(void *world_ptr, void *blocks_ptr, bolt_s *bolt, u8 *) {
    WORLDINFO_s *world = static_cast<WORLDINFO_s *>(world_ptr);
    PUSHBLOCK *block = static_cast<PUSHBLOCK *>(blocks_ptr);
    if (block != NULL) {
        for (i32 index = 0; index < world->pushblock_count; ++index, ++block) {
            if (!block->visible || !block->active || block->b25) {
                continue;
            }
            i32 platform = FindPlatInst(NuSpecialGetInstanceix(&block->special));
            if (platform == -1 || platform != bolt->platinst) {
                continue;
            }
            if (bolt->owner != NULL) {
                nuvec_s direction;
                NuVecSub(&direction, &bolt->owner->v80, block->position);
                if (direction.x == direction.z) {
                    if (direction.x < 0.0f) {
                        direction.x = -(static_cast<f64>(qrand()) * 0.000015259021893143654);
                        direction.z = -(static_cast<f64>(qrand()) * 0.000015259021893143654);
                    } else {
                        direction.x = static_cast<f64>(qrand()) * 0.000015259021893143654;
                        direction.z = static_cast<f64>(qrand()) * 0.000015259021893143654;
                    }
                }
                if (PushblocksFabs(direction.x) > PushblocksFabs(direction.z)) {
                    direction.z = 0.0f;
                } else {
                    direction.x = 0.0f;
                }
                NuVecNorm(&direction, &direction);
                KnockPushBlock((PushBlockDirView *)block, &direction);
            }
            return 1;
        }
    }
    return 0;
}

i32 pushblock_gizmotype_id;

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
    addtype.fns.get_gizmo_name_fn = GizPush_GetGizmoName;
    addtype.fns.get_output_fn = PushBlock_GetOutput;
    addtype.fns.get_output_name_fn = PushBlock_GetOutputName;
    addtype.fns.get_num_outputs_fn = PushBlock_GetNumOutputs;
    addtype.fns.activate_fn = PushBlock_Activate;
    addtype.fns.set_visibility_fn = PushBlock_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)Pushblocks_BoltHitPlat;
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

void FUN_005ef400(void *a, Unk5ef400Obj *o, void *c) {
    BlockInBlock(a, (PUSHBLOCK *)o, (i32)c, (PUSHBLOCK **)&o->p1c);
    f64 k = PushBlockGapEpsilon;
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

struct Unk60c770Level {
    char pad0[0x112];
    u8 max_endpos; // 0x112
};

struct Unk60c770World {
    u8 gap0[0x104 - 0x0];
    variptr_u buffer;
    u8 gap108[0x12c - 0x108];
    Unk60c770Level *level;
    u8 gap130[0x479c - 0x130];
    PUSHBLOCK *blocks;
    i32 block_count;
    nuvec_s *positions;
    i32 position_count;
};

extern i32 g_unk00acc80c;
extern i32 g_unk00acc810;
void PushBlocks_ResetUnk005ebb30(void *world, void *progress);

struct Unk60c770Anim {
    char pad0[0x50];
    u32 flags; // 0x50
    char pad54[0x5c - 0x54];
    u16 animation_index; // 0x5c
};
struct nuinstanim_s *NuSpecialGetInstAnim(struct nuhspecial_s *sp);
extern "C" float NuAnimEndFrameOld(void *animation_data);

struct Unk60c770Scene {
    char pad0[0x54];
    void **animations; // 0x54
};

struct Unk60c770Special {
    Unk60c770Scene *scene;
};

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void PushBlock_ActivateUnk005eba40(WORLDINFO_s *world, PUSHBLOCK *block, i32 index);
static f32 g_unk009360bc = -0.006f;
void PlatOnOff(i32 index, i32 enabled);
void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
i32 ShadowInfo(void);
i32 EShadowInfo(void);
extern f32 g_unk0081dfe4;

// from lb1 legogame/unk_00608b00.cpp
void FUN_005ef480(Unk60c770World *opaque, void *progress) {
    Unk60c770World *world = opaque;
    NUMTX evaluated;
    nuvec_s centre;
    nuvec_s corners[4];
    world->position_count = 0;
    g_unk00acc80c = 0;
    g_unk00acc810 = 0;
    variptr_u *buffer = &world->buffer;
    world->positions = (nuvec_s *)buffer->void_ptr;
    world->buffer.addr = (buffer->addr + world->level->max_endpos * sizeof(nuvec_s) + 3) & ~3u;
    PUSHBLOCK *block = world->blocks;
    PushBlocks_ResetUnk005ebb30(opaque, progress);
    i32 part;
    for (i32 index = 0; index < world->block_count; ++block, ++index) {
        block->anim_count = 0;
        Unk60c770Anim *animation = (Unk60c770Anim *)NuSpecialGetInstAnim(&block->special);
        if (animation != NULL) {
            i32 end_frame = (i32)NuAnimEndFrameOld(((Unk60c770Special *)&block->special)->scene->animations[animation->animation_index]);
            block->anim_count = end_frame;
            block->num_outputs = static_cast<u8>(block->anim_count);
            i32 required = world->position_count + block->anim_count;
            if (required > world->level->max_endpos) {
                if (g_unk00acc80c != 0) {
                    g_unk00acc810 += block->anim_count;
                } else {
                    g_unk00acc80c = 1;
                    g_unk00acc810 += required - world->level->max_endpos;
                }
            }
            if (block->anim_count > 0 && g_unk00acc80c == 0) {
                block->snap_positions = &world->positions[world->position_count];
                f32 frame = 1.0f;
                for (part = 0; part < (i32)block->anim_count; ++part, frame += 1.0) {
                    EvalAnim(&block->special, frame, &evaluated, 0);
                    block->snap_positions[part] = *(nuvec_s *)&evaluated.m30;
                    evaluated = *NuSpecialGetMtx(&block->special);
                    block->snap_positions[part].x += evaluated.m30;
                    block->snap_positions[part].y += evaluated.m31;
                    block->snap_positions[part].z += evaluated.m32;
                    ++world->position_count;
                }
            }
        }
        PushBlock_ActivateUnk005eba40((WORLDINFO_s *)opaque, block, index);
    }
    block = world->blocks;
    for (i32 index = 0; index < world->block_count; ++index, ++block) {
        for (part = 0; part < (i32)block->num_parts; ++part) {
            nuhspecial_s *special = &block->parts[part];
            Unk60c770Anim *inst = (Unk60c770Anim *)NuSpecialGetInstAnim(special);
            nuvec_s *translation = (nuvec_s *)&NuSpecialGetInstanceMtx(special)->m30;
            block->origins[part].x = translation->x - block->position->x;
            block->origins[part].y = translation->y - block->position->y;
            block->origins[part].z = translation->z - block->position->z;
            if (block->c1 == 0 && inst != NULL) {
                inst->flags |= 8;
            }
        }
        centre = *block->position;
        block->velocity = v000;
        block->target_velocity = v000;
        block->snap_origin = centre;
        f32 left = PushblocksFabs(block->bounds.min.x) + g_unk009360bc;
        f32 right = PushblocksFabs(block->bounds.max.x) + g_unk009360bc;
        f32 back = PushblocksFabs(block->bounds.min.z) + g_unk009360bc;
        f32 front = PushblocksFabs(block->bounds.max.z) + g_unk009360bc;
        corners[1] = corners[2] = corners[3] = corners[0] = centre;
        corners[0].y = (corners[0].y - PushblocksFabs(block->bounds.min.y)) - g_unk009360b8;
        corners[1].y = corners[2].y = corners[3].y = corners[0].y;
        for (i32 corner = 0; corner < 4; ++corner) {
            corners[corner].y += 0.025f;
        }
        corners[0].x -= left;
        corners[0].z -= back;
        corners[1].x += right;
        corners[1].z -= back;
        corners[2].x += right;
        corners[2].z += front;
        corners[3].x -= left;
        corners[3].z += front;
        PlatOnOff(block->platform_id, 0);
        NewTerrPlatformsOff();
        f32 height0 = GameShadow(NULL, &corners[0], 0.1f, -1);
        block->terrain_info[0] = (i8)ShadowInfo();
        block->extra_terrain_info.bytes[0] = (i8)EShadowInfo();
        NewTerrPlatformsOff();
        f32 height1 = GameShadow(NULL, &corners[1], 0.1f, -1);
        block->terrain_info[1] = (i8)ShadowInfo();
        block->extra_terrain_info.bytes[1] = (i8)EShadowInfo();
        NewTerrPlatformsOff();
        f32 height2 = GameShadow(NULL, &corners[2], 0.1f, -1);
        block->terrain_info[2] = (i8)ShadowInfo();
        block->extra_terrain_info.bytes[2] = (i8)EShadowInfo();
        NewTerrPlatformsOff();
        f32 height3 = GameShadow(NULL, &corners[3], 0.1f, -1);
        block->terrain_info[3] = (i8)ShadowInfo();
        block->extra_terrain_info.bytes[3] = (i8)EShadowInfo();
        PlatOnOff(block->platform_id, 1);
        if (height0 == height1 && height1 == height2 && height2 == height3) {
            NewTerrPlatformsOff();
            centre.y = GameShadow(NULL, &centre, g_unk0081dfe4, -1);
            if (centre.y == 2000000.0) {
                centre.y = 0.0f;
            }
            block->ground_height = centre.y;
        } else {
            block->ground_height = (height0 + height1 + height2 + height3) * 0.25;
        }
        block->previous_extra_terrain_info = block->extra_terrain_info.word;
    }
    for (i32 index = 0; index < world->block_count; ++index) {
        FUN_005ef400(opaque, (Unk5ef400Obj *)&world->blocks[index], (void *)index);
    }
}
