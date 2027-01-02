// legogame/giztorpedo.cpp: ported from saga-pc.
#include <new>

#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/level.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00911224 = 36.0f;
f32 g_unk00911228 = 1.0f;
i32 g_unk0091122c = -1;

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

f32 Unk_InlineUser_0048fe10(i32 angle) {
    return NuSinApprox(angle);
}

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

void EnableShadowMapRendering(i32 enable);
extern i32 editor_active;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern i32 Draw3DObject(WORLDINFO_s *world, i32 idx, nuvec_s *pos, u16 a, u16 b, u16 c, f32 x, f32 y, f32 z, i32 d);
void ResetShadowMapRendering();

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

// from lb1 legogame/unk_004916c0.cpp
i32 GizTorp_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_torpmachines : 0;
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

// from lb1 legogame/unk_004916c0.cpp
char *GizTorp_GetGizmoName(GIZMO *gizmo) {
    GIZTORPMACHINE_s *machine;
    if (gizmo != NULL && (machine = (GIZTORPMACHINE_s *)gizmo->object) != NULL) {
        return machine->name;
    }
    return NULL;
}

// from lb1 legogame/unk_004916c0.cpp
i32 GizTorp_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    return 0;
}

// from lb1 legogame/unk_004916c0.cpp
char *GizTorp_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return output_index == 0 ? (char *)"Ready" : NULL;
}

// from lb1 legogame/unk_004916c0.cpp
i32 GizTorp_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

extern f32 g_unk00a90c70;

f32 NuFmod(f32 value, f32 divisor);

// The torpedo machines: the body, its lit top and the glow of a fresh torpedo.
void FUN_00490300(void *world_ptr, void *unused, f32 elapsed) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    numtx_s mtx;
    if (world != NULL) {
        TORPEDO_MACHINE_SYS *system = world->torpedo_machine_sys;
        if (system != NULL && system->count != 0 && world->level_objects[348].active && world->level_objects[349].active) {
            EnableShadowMapRendering(0);
            for (i32 i = 0; i < system->count; ++i) {
                TORPEDO_MACHINE *machine = &((TORPEDO_MACHINE *)system->machines)[i];
                if (machine->visible || editor_active) {
                    NuMtxSetRotationY(&mtx, machine->y_rotation);
                    NuMtxTranslate(&mtx, &machine->position);
                    NuMtxPreScaleU(&mtx, system->scale);
                    if (!machine->alternate && world->level_objects[348].active) {
                        NuSpecialDrawAt(&world->level_objects[348].special, &mtx);
                    } else if (machine->alternate == 1 && world->level_objects[349].active) {
                        NuSpecialDrawAt(&world->level_objects[349].special, &mtx);
                    }
                    if (machine->active && machine->activation_time > 0.0f) {
                        f32 ratio = machine->activation_time * 2.0f;
                        if (ratio >= 0.3f) {
                            f32 scale = NuSinApprox((i32)((ratio - 0.3f) / 0.7f * 16384.0f)) * (WORLD->torpedo_machine_sys->scale * 4.0f);
                            scale *= NuSinApprox((i32)(NuFmod(g_unk00a90c70, 0.2f) / 0.2f * 65536.0f)) * 0.1f + 1.0f;
                            Draw3DObject(world, 0xa3, &machine->position, 0, 0, 0, scale, scale, scale, 2);
                            Draw3DObject(world, 0xa5, &machine->position, 0, 0, 0, scale, scale, scale, 2);
                        }
                    }
                }
            }
            ResetShadowMapRendering();
        }
    }
}

ADDGIZMOTYPE *GizTorpMachine_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "Torp Machine";
    addtype.prefix = "";
    addtype.fns.options = 0;
    addtype.fns.get_max_gizmos_fn = GizTorp_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizTorp_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizTorp_Update;
    addtype.fns.draw_fn = FUN_00490300;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizTorp_GetGizmoName;
    addtype.fns.get_output_fn = GizTorp_GetOutput;
    addtype.fns.get_output_name_fn = GizTorp_GetOutputName;
    addtype.fns.get_num_outputs_fn = (i32(*)(GIZMO *))GizTorp_GetNumOutputs;
    addtype.fns.activate_fn = (void(__cdecl *)(gizmo_s *, i32))GizTorp_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = (void(__cdecl *)(gizmo_s *, i32))GizTorp_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = GizTorps_Reset;
    addtype.fns.reserve_buffer_space_fn = GizTorps_ReserveBufferSpace;
    addtype.fns.load_fn = GizTorp_Load;
    giztorpmachine_gizmotype_id = type_id;
    return &addtype;
}
