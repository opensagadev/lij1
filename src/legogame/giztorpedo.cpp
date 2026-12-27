// legogame/giztorpedo.cpp: ported from saga-pc (tools/mapping/port.py).
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/level.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 GizTorp_Load(void *world_pointer, void *unused) {
    WORLDINFO *world = (WORLDINFO *)world_pointer;
    TORPEDO_MACHINE_SYS *system;
    i32 version;
    i32 index;
    i32 length;
    if (world != NULL) {
        system = world->torpedo_machine_sys;
        if (system != NULL && system->count == 0) {
            version = EdFileReadInt();
            system->count = EdFileReadInt();
            if (version >= 3) {
                system->scale = EdFileReadFloat();
            } else {
                system->scale = 1.0f;
            }
            for (index = 0; index < system->count; ++index) {
                length = EdFileReadInt();
                EdFileRead(system->machines[index].name, length);
                EdFileReadNuVec(&system->machines[index].position);
                system->machines[index].y_rotation = EdFileReadShort();
                if (version >= 2) {
                    system->machines[index].alternate = EdFileReadUnsignedChar() != 0;
                } else {
                    system->machines[index].alternate = 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

/* MATCH-EXCEPTION: the original re-reads world->torpedo_machine_sys at each use; the casts stand in for its
 * GIZTORPMACHINESYS_s type (the header has the narrower TORPEDO_MACHINE_SYS view). */
void *GizTorps_ReserveBufferSpace(void *pointer) {
    WORLDINFO *world = (WORLDINFO *)pointer;
    world->torpedo_machine_sys = NULL;
    if (world->current_level->max_torpmachines > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
        world->torpedo_machine_sys = (TORPEDO_MACHINE_SYS *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += sizeof(GIZTORPMACHINESYS_s);
        memset(world->torpedo_machine_sys, 0, sizeof(GIZTORPMACHINESYS_s));
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
        ((GIZTORPMACHINESYS_s *)world->torpedo_machine_sys)->machines = (GIZTORPMACHINE_s *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += world->current_level->max_torpmachines * sizeof(GIZTORPMACHINE_s);
        memset(((GIZTORPMACHINESYS_s *)world->torpedo_machine_sys)->machines, 0,
               world->current_level->max_torpmachines * sizeof(GIZTORPMACHINE_s));
        world->torpedo_machine_sys->scale = 1.0f;
    }
    return world->torpedo_machine_sys;
}

void GizTorp_SetVisibility(void *input, i32 visible) {
    GIZMO *gizmo = (GIZMO *)input;
    TORPEDO_MACHINE *machine;
    if (gizmo != NULL) {
        machine = (TORPEDO_MACHINE *)gizmo->object;
        machine->visible = visible != 0;
    }
}

void GizTorp_Activate(void *input, i32 active) {
    GIZMO *gizmo = (GIZMO *)input;
    TORPEDO_MACHINE *machine;
    if (gizmo != NULL) {
        machine = (TORPEDO_MACHINE *)gizmo->object;
        machine->active = active != 0;
    }
}
