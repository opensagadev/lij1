// legoapi/giztimers.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/trigger/giztimer.h"
#include "legoapi/world/world.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nustring.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void GizTimer_Update(void *world_info, void *unused, f32 delta_time) {
    WORLDINFO *world = (WORLDINFO *)world_info;
    i32 i;
    for (i = 0; i < world->giz_timers_count; ++i) {
        GIZTIMER *timer = &world->giz_timers[i];
        if (timer->time_remaining >= 0.0f) {
            timer->time_remaining -= delta_time;
        }
    }
}

i32 NuStrLen(const char *str);

// from lb1 gameapi/unk_0066fe30.cpp
void GizTimer_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world_info, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    for (i32 i = 0; i < world->giz_timers_count; i++) {
        if (NuStrLen(world->giz_timers[i].name) == 0) {
            continue;
        }
        AddGizmo(gizmo_sys, type_id, NULL, &world->giz_timers[i]);
    }
}

char *GizTimer_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? gizmo->timer->name : NULL;
}

i32 GizTimer_GetOutput(GIZMO *gizmo, i32 unused1, i32 unused2) {
    GIZTIMER *timer = (GIZTIMER *)gizmo->object;
    if (timer->flags & 1) {
        return timer->time_remaining <= 0.0f;
    }
    return 0;
}

char *GizTimer_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return "Ping";
}

i32 GizTimer_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void GizTimer_Activate(GIZMO *gizmo, i32 active) {
    GIZTIMER *timer = (GIZTIMER *)gizmo->object;
    if (timer->flags & 2) {
        timer->time_remaining = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)timer->start_time);
    } else {
        timer->time_remaining = timer->start_time;
    }
    if (active != 0) {
        timer->flags |= 1;
    } else {
        timer->flags &= (u8)~1;
    }
}

// from lb1 gameapi/unk_0066fe30.cpp
void *GizTimer_ReserveBufferSpace(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    world->giz_timers = NULL;
    world->giz_timers_count = 0;
    if (((u8 *)world->current_level)[0xfd] > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
        world->giz_timers = (GIZTIMER *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += ((u8 *)world->current_level)[0xfd] * sizeof(GIZTIMER);
    }
    return world->giz_timers;
}

// from lb1 gameapi/unk_0066fe30.cpp
struct GizTimerFlagBits {
    u8 active : 1;      // 0x0:0
    u8 random_time : 1; // 0x0:1
};

GIZMO *createGizTimer(void *unused, f32 time, i32 random_time, char *name) {
    WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
    if (world == NULL || world->giz_timers == NULL || world->giz_timers_count == ((u8 *)world->current_level)[0xfd]) {
        return NULL;
    }
    GIZTIMER *timer = &world->giz_timers[world->giz_timers_count];
    timer->start_time = time;
    ((GizTimerFlagBits *)&timer->flags)->random_time = random_time;
    NuStrNCpy(timer->name, name, sizeof(timer->name));
    world->giz_timers_count++;
    return AddGizmo(world->gizmo_sys, giztimer_gizmotype_id, NULL, timer);
}

i32 GizTimer_Load(void *world_info, void *unused1) {
    NUVEC vec;
    char buffer[16];

    WORLDINFO *world = (WORLDINFO *)world_info;
    if (world->giz_timers_count == 0) {
        i32 count;
        i32 i;
        EdFileReadInt();
        count = EdFileReadInt();

        for (i = 0; i < count; i++) {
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
