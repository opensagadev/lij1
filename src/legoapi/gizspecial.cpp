// legoapi/gizspecial.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/world/world.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/legoapi_types.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct gizspecial_progress_s { // size 0x40
    u32 active[8];                     // 0x00
    u32 reversed[8];                   // 0x20
} GIZSPECIAL_PROGRESS;

i32 GizSpecial_UsingSpecial(GIZMO **results, void *world_ptr, i32 capacity, const char *name) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    i32 index;
    i32 count = 0;
    GIZSPECIAL_s *special;
    if (world == NULL || world->giz_special_sys->specials == NULL) {
        return 0;
    }
    for (index = 0; index < world->giz_special_sys->count; ++index) {
        if (world->giz_special_sys->specials[index].anim_set != NULL) {
            special = &world->giz_special_sys->specials[index];
            if (NuStrICmp(name, special->name) == 0) {
                results[count++] = GizmoFindByName(world->gizmo_sys, -1, special->name);
                if (count == capacity) {
                    return -1;
                }
            }
        }
    }
    return count;
}

typedef struct GIZSPECIALPROGRESS_s {
    u32 active[8];   // 0x00
    u32 reversed[8]; // 0x20
} GIZSPECIALPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *GizSpecial_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZSPECIALPROGRESS));
}

void GizSpecial_ClearProgress(void *world_ptr, void *progress_ptr) {
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->reversed, 0, sizeof(progress->reversed));
}

void GizSpecial_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    GIZSPECIAL_s *special;
    i32 index;
    i32 word;
    u32 bit;
    if (progress == NULL) {
        return;
    }
    GizSpecial_ClearProgress(world_ptr, progress_ptr);
    if (world == NULL || world->giz_special_sys == NULL || world->giz_special_sys->count == 0) {
        return;
    }
    special = world->giz_special_sys->specials;
    for (index = 0; index < world->giz_special_sys->count; ++index, ++special) {
        word = index / 32;
        bit = 1u << (index & 31);
        if (!special->is_active) {
            progress->active[word] &= ~bit;
        }
        if (special->is_reversed) {
            progress->reversed[word] |= bit;
        }
    }
}

void *GameBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// from lb1 gameapi/unk_00662a10.cpp
void *GizSpecial_ReserveBuffer(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (((u8 *)world->current_level)[0x109] != 0) {
        VARIPTR *buf = &world->giz_buffer;
        VARIPTR *buf_end = &world->buffer_end;
        GIZSPECIALSYS *sys = (GIZSPECIALSYS *)GameBufferAlloc(buf, buf_end, 0xc);
        world->giz_special_sys = sys;
        sys->unknown_08 = (u32)GameAnimSet_CreateObjectPool(buf, buf_end, 0, ((u8 *)world->current_level)[0x109]);
        sys->specials = (GIZSPECIAL_s *)GameBufferAlloc(buf, buf_end, ((u8 *)world->current_level)[0x109] * sizeof(GIZSPECIAL_s));
        for (i32 i = 0; i < ((u8 *)world->current_level)[0x109]; i++) {
            sys->specials[i].anim_set = GameAnimSet_Create(buf, buf_end, (GAMEANIMOBJPOOL *)sys->unknown_08, world->game_anim_sys);
        }
        buf->addr = (buf->addr + 3) & ~3;
    }
    return world->giz_special_sys;
}

extern "C" char gizSpec_prefix[];
i32 GizSpecial_GetMaxGizmos(void *special);
typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
void GizSpecial_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused);
char *GizSpecial_GetGizmoName(GIZMO *gizmo);
i32 GizSpecial_GetOutput(GIZMO *gizmo, i32 output, i32 query);
char *GizSpecial_GetOutputName(GIZMO *gizmo, i32 output_index);
i32 GizSpecial_GetNumOutputs(GIZMO *gizmo);
void GizSpecial_Activate(GIZMO *gizmo, i32 active);
i32 GizSpecial_ActivateRev(GIZMO *gizmo, i32 reversed, i32 test_only);
void GizSpecial_SetVisibility(GIZMO *gizmo, i32 visibility);
nuvec_s *GizSpecial_GetPos(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
void GizSpecial_Reset(void *world_ptr, void *data, void *progress_ptr);
void *GizSpecial_ReserveBuffer(void *world_ptr);

// from lb1 gameapi/unk_00662a10.cpp
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "NuSpecial";
    addtype.prefix = gizSpec_prefix;
    addtype.fns.options = 0;
    addtype.fns.get_max_gizmos_fn = GizSpecial_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizSpecial_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizSpecial_GetGizmoName;
    addtype.fns.get_output_fn = GizSpecial_GetOutput;
    addtype.fns.get_output_name_fn = GizSpecial_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizSpecial_GetNumOutputs;
    addtype.fns.activate_fn = GizSpecial_Activate;
    addtype.fns.activate_rev_fn = GizSpecial_ActivateRev;
    addtype.fns.set_visibility_fn = GizSpecial_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizSpecial_GetPos;
    addtype.fns.using_special_fn = (GIZMOUSINGSPECIALFN)GizSpecial_UsingSpecial;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = GizSpecial_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizSpecial_ClearProgress;
    addtype.fns.store_progress_fn = GizSpecial_StoreProgress;
    addtype.fns.reset_fn = GizSpecial_Reset;
    addtype.fns.reserve_buffer_space_fn = GizSpecial_ReserveBuffer;
    addtype.fns.load_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    gizspecial_gizmotype_id = type_id;
    return &addtype;
}

#define NUSINAPPROX_LINKAGE static

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_0063c3e0(i32 angle) {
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

void GizSpecial_Reset(void *world_ptr, void *data, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    GIZSPECIAL_s *special;
    i32 index;
    i32 word;
    u32 bit;
    if (world == NULL || world->giz_special_sys == NULL || world->giz_special_sys->count == 0) {
        return;
    }
    special = world->giz_special_sys->specials;
    for (index = 0; index < world->giz_special_sys->count; ++index, ++special) {
        special->is_reversed = 0;
        special->is_active = 1;
        if (progress != NULL && index < 256) {
            word = index / 32;
            bit = 1u << (index & 31);
            special->is_active = (progress->active[word] & bit) != 0;
            special->is_reversed = (progress->reversed[word] & bit) != 0;
        }
    }
}
