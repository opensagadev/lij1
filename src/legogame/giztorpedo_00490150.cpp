// legogame/giztorpedo_00490150.cpp: ported from saga-pc (tools/mapping/port.py).
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/level.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Back to visible and active. */
static void GizTorpReset(TORPEDO_MACHINE *torp) {
    torp->flags |= 3;
}

void GizTorps_Reset(void *world_ptr, void *data, void *progress) {
    WORLDINFO *w = (WORLDINFO *)world_ptr;
    TORPEDO_MACHINE_SYS *s;
    i32 i;
    if (w == NULL || w->torpedo_machine_sys == NULL) {
        return;
    }
    s = w->torpedo_machine_sys;
    if (s->machines == NULL) {
        return;
    }
    for (i = 0; i < s->count; ++i) {
        GizTorpReset(&s->machines[i]);
    }
}

void *GizTorpMachine_FindNearest(WORLDINFO *world, NUVEC *position, f32 *distance_squared) {
    TORPEDO_MACHINE *nearest = NULL;
    f32 nearest_distance = 1000000000.0f;
    i32 index;
    if (world == NULL || world->torpedo_machine_sys == NULL) {
        return NULL;
    }
    for (index = 0; index < world->torpedo_machine_sys->count; ++index) {
        TORPEDO_MACHINE *machine = &world->torpedo_machine_sys->machines[index];
        f32 distance;
        if (!machine->active || !machine->visible) {
            continue;
        }
        distance = NuVecDistSqr(position, &machine->position, NULL);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest = machine;
        }
    }
    if (distance_squared != NULL) {
        *distance_squared = nearest_distance;
    }
    return nearest;
}

void GizTorp_Update(void *world_ptr, void *unused, f32 elapsed) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    TORPEDO_MACHINE_SYS *system = world->torpedo_machine_sys;
    i32 index;
    if (system == NULL) {
        return;
    }
    for (index = 0; index < system->count; ++index) {
        TORPEDO_MACHINE *machine = &system->machines[index];
        if (machine->activation_time < 0.5f) {
            f32 time = machine->activation_time + FRAMETIME;
            machine->activation_time = time;
            if (time > 0.5f) {
                machine->activation_time = 0.5f;
            }
        }
    }
}

void GizTorp_AddGizmos(GIZMOSYS *giz, i32 type, void *world_ptr, void *data) {
    WORLDINFO *w = (WORLDINFO *)world_ptr;
    TORPEDO_MACHINE_SYS *s;
    i32 i;
    if (w == NULL || w->torpedo_machine_sys == NULL) {
        return;
    }
    s = w->torpedo_machine_sys;
    for (i = 0; i < s->count; ++i) {
        if (NuStrLen(s->machines[i].name) != 0) {
            AddGizmo(giz, type, NULL, &w->torpedo_machine_sys->machines[i]);
        }
        s = w->torpedo_machine_sys;
    }
}
