// gameapi/unk_00649bc0.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x0066fe30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's GizTimer file (saga
// legoapi/gizmos/trigger/giztimers.cpp, GizTimer_GetMaxGizmos ..
// GizTimer_RegisterGizmo 0x670150).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>

typedef struct GIZTIMER_s {
    f32 time_remaining; // 0x00
    f32 start_time;     // 0x04
    u8 pad8[2];
    u8 active : 1;      // 0x0a
    u8 random_time : 1; // 0x0a bit 1
    u8 padb;
    char name[0x10]; // 0x0c
} GIZTIMER;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" i32 EdFileReadInt(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" u16 EdFileReadUnsignedShort(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);
// GLOBAL: LEGOINDY 0x0093a878
i32 giztimer_gizmotype_id = -1;

// FUNCTION: LEGOINDY 0x00649bc0
i32 GizTimer_GetMaxGizmos(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world == NULL || world->current_level == NULL) {
        return 0;
    }
    return world->current_level->max_timers;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizTimer_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    for (i32 i = 0; i < world->giz_timer_count; i++) {
        if (NuStrLen(world->giz_timers[i].name) == 0) {
            continue;
        }
        AddGizmo(gizmo_sys, type_id, NULL, &world->giz_timers[i]);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizTimer_Update(void *world_info, void *unused, f32 delta_time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    for (i32 i = 0; i < world->giz_timer_count; i++) {
        GIZTIMER *timer = &world->giz_timers[i];
        if (timer->time_remaining >= 0.0f) {
            timer->time_remaining -= delta_time;
        }
    }
}

// FUNCTION: LEGOINDY 0x00649ca0
char *GizTimer_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZTIMER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x00649cc0
i32 GizTimer_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    GIZTIMER *timer = (GIZTIMER *)gizmo->object;
    if (timer->active) {
        return timer->time_remaining <= 0.0f;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00649ce0
char *GizTimer_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return "Ping";
}

// FUNCTION: LEGOINDY 0x00649cf0
i32 GizTimer_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00649d00
void GizTimer_Activate(GIZMO *gizmo, i32 active) {
    GIZTIMER *timer = (GIZTIMER *)gizmo->object;
    if (timer->random_time) {
        timer->time_remaining = qrand() * (1.0f / 65535.0f) * timer->start_time;
    } else {
        timer->time_remaining = timer->start_time;
    }
    if (active) {
        timer->active = 1;
    } else {
        timer->active = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void *GizTimer_ReserveBufferSpace(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    world->giz_timers = NULL;
    world->giz_timer_count = 0;
    if (world->current_level->max_timers > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->giz_timers = (GIZTIMER *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_timers * sizeof(GIZTIMER);
    }
    return world->giz_timers;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 GizTimer_Load(void *world_info, void *unused) {
    nuvec_s vec;
    char buffer[16];
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world->giz_timer_count == 0) {
        EdFileReadInt();
        i32 count = EdFileReadInt();
        for (i32 i = 0; i < count; i++) {
            i32 length = EdFileReadInt();
            EdFileRead(buffer, length);
            EdFileReadFloat();
            EdFileReadUnsignedShort();
            EdFileReadNuVec(&vec);
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00649ec0
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "GizTimer";
    addtype.prefix = "";
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = GizTimer_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizTimer_AddGizmos;
    addtype.fns.early_update_fn = GizTimer_Update;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizTimer_GetGizmoName;
    addtype.fns.get_output_fn = GizTimer_GetOutput;
    addtype.fns.get_output_name_fn = GizTimer_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizTimer_GetNumOutputs;
    addtype.fns.activate_fn = GizTimer_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = NULL;
    addtype.fns.reserve_buffer_space_fn = GizTimer_ReserveBufferSpace;
    addtype.fns.load_fn = GizTimer_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    giztimer_gizmotype_id = type_id;
    return &addtype;
}
