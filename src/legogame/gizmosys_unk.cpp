#include <new>

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00910c2c = 5.0f;

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include <string.h>
#include "lb1/gameapi/timer_unk.h"
struct nuvec_s;

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

struct GizForceBoltSys {
    u8 pad0[0x8 - 0x0];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points, i32 a);
};

extern GizForceBoltSys *BoltSys;

struct bolt_s;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);
ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizDig_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Whippers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizRandom_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Teleport_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Puzzle_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id);
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end, REGISTERGIZMOTYPEFN *functions, i32 count);

// from lb1 batman/unk_0048a7c0.cpp
void FUN_004887e0(variptr_u *buffer, variptr_u *buffer_end) {
    REGISTERGIZMOTYPEFN functions[30];
    functions[0] = GizObstacles_RegisterGizmo;
    functions[1] = GizBuildIts_RegisterGizmo;
    functions[2] = NewBlowup_RegisterGizmo;
    functions[3] = GizDig_RegisterGizmo;
    functions[4] = GizmoPickups_RegisterGizmo;
    functions[5] = Grapples_RegisterGizmo;
    functions[6] = Ledges_RegisterGizmo;
    functions[7] = Levers_RegisterGizmo;
    functions[8] = Spinner_RegisterGizmo;
    functions[9] = Technos_RegisterGizmo;
    functions[10] = SecurityDoors_RegisterGizmo;
    functions[11] = GizMiniCut_RegisterGizmo;
    functions[12] = Tubes_RegisterGizmo;
    functions[13] = ZipUps_RegisterGizmo;
    functions[14] = Whippers_RegisterGizmo;
    functions[15] = GizTurrets_RegisterGizmo;
    functions[16] = AIProcessor_RegisterGizmo;
    functions[17] = GizTimer_RegisterGizmo;
    functions[18] = GizRandom_RegisterGizmo;
    functions[19] = GizSpecial_RegisterGizmo;
    functions[20] = Door_RegisterGizmo;
    functions[21] = Plugs_RegisterGizmo;
    functions[22] = GizAIMessage_RegisterGizmo;
    functions[23] = PushBlocks_RegisterGizmo;
    functions[24] = EdGizShadowMachine_RegisterGizmo;
    functions[25] = Portal_RegisterGizmo;
    functions[26] = Teleport_RegisterGizmo;
    functions[27] = Puzzle_RegisterGizmo;
    functions[28] = GizFlock_RegisterGizmo;
    functions[29] = NULL;
    RegisterGizmoTypes(buffer, buffer_end, functions, 12);
}

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);
ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Shards_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizRandom_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id);
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end, REGISTERGIZMOTYPEFN *register_gizmo_type_fns, i32 unknown);

// from lb1 legogame/unk_0048a7c0.cpp
void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end) {
    REGISTERGIZMOTYPEFN functions[31];
    functions[0] = GizObstacles_RegisterGizmo;
    functions[1] = GizBuildIts_RegisterGizmo;
    functions[2] = NewBlowup_RegisterGizmo;
    functions[3] = GizmoPickups_RegisterGizmo;
    functions[4] = Shards_RegisterGizmo;
    functions[5] = Signals_RegisterGizmo;
    functions[6] = Grapples_RegisterGizmo;
    functions[7] = TightRopes_RegisterGizmo;
    functions[8] = Ledges_RegisterGizmo;
    functions[9] = Levers_RegisterGizmo;
    functions[10] = Spinner_RegisterGizmo;
    functions[11] = Technos_RegisterGizmo;
    functions[12] = SecurityDoors_RegisterGizmo;
    functions[13] = Attractos_RegisterGizmo;
    functions[14] = GizMiniCut_RegisterGizmo;
    functions[15] = Tubes_RegisterGizmo;
    functions[16] = ZipUps_RegisterGizmo;
    functions[17] = GizTurrets_RegisterGizmo;
    functions[18] = AIProcessor_RegisterGizmo;
    functions[19] = GizTimer_RegisterGizmo;
    functions[20] = GizRandom_RegisterGizmo;
    functions[21] = GizSpecial_RegisterGizmo;
    functions[22] = Door_RegisterGizmo;
    functions[23] = GizAIMessage_RegisterGizmo;
    functions[24] = PushBlocks_RegisterGizmo;
    functions[25] = EdGizShadowMachine_RegisterGizmo;
    functions[26] = Portal_RegisterGizmo;
    functions[27] = GizFlock_RegisterGizmo;
    functions[28] = Plugs_RegisterGizmo;
    functions[29] = GizPanel_RegisterGizmo;
    functions[30] = NULL;
    RegisterGizmoTypes(buffer, buffer_end, functions, 12);
}

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);
ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizForce_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizRandom_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Teleport_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *FUN_004906d0(i32 type_id);
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id);
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end, REGISTERGIZMOTYPEFN *functions, i32 count);

// from lb1 batman/unk_0048a7c0.cpp
void FUN_00488ab0(variptr_u *buffer, variptr_u *buffer_end) {
    REGISTERGIZMOTYPEFN functions[28];
    functions[0] = GizObstacles_RegisterGizmo;
    functions[1] = GizBuildIts_RegisterGizmo;
    functions[2] = GizForce_RegisterGizmo;
    functions[3] = NewBlowup_RegisterGizmo;
    functions[4] = GizmoPickups_RegisterGizmo;
    functions[5] = Levers_RegisterGizmo;
    functions[6] = Spinner_RegisterGizmo;
    functions[7] = GizMiniCut_RegisterGizmo;
    functions[8] = Tubes_RegisterGizmo;
    functions[9] = ZipUps_RegisterGizmo;
    functions[10] = GizTurrets_RegisterGizmo;
    functions[11] = GizBombGen_RegisterGizmo;
    functions[12] = AIProcessor_RegisterGizmo;
    functions[13] = GizSpecial_RegisterGizmo;
    functions[14] = GizAIMessage_RegisterGizmo;
    functions[15] = GizTimer_RegisterGizmo;
    functions[16] = GizRandom_RegisterGizmo;
    functions[17] = GizPanel_RegisterGizmo;
    functions[18] = PushBlocks_RegisterGizmo;
    functions[19] = Door_RegisterGizmo;
    functions[20] = Teleport_RegisterGizmo;
    functions[21] = FUN_004906d0;
    functions[22] = EdGizShadowMachine_RegisterGizmo;
    functions[23] = Portal_RegisterGizmo;
    functions[24] = Grapples_RegisterGizmo;
    functions[25] = Plugs_RegisterGizmo;
    functions[26] = Technos_RegisterGizmo;
    functions[27] = NULL;
    RegisterGizmoTypes(buffer, buffer_end, functions, 12);
}

extern GIZMOTYPES *gizmotypes;
i32 ObjHitObj_Flags(GameObject_s *object);
typedef void *(*UnkGizmoBestBoltTargetFn)(GIZMOSET *set, f32 *distance, nuvec_s *target_position, nuvec_s *target_velocity, char *object,
                                          nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                                          i32 bolt_id);
extern "C" i32 VehicleArea;

// from lb1 legogame/unk_0048a7c0.cpp
i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *system, WORLDINFO_s *world, char *object, nuvec_s *position, nuvec_s *direction, f32 radius,
                               f32 range_squared, i32 directional, i32 planar, i32 bolt_id) {
    GIZMOTYPE *type;
    GIZMOSET *set;
    void *best = NULL;
    void *previous = NULL;
    void *target;
    f32 best_distance = 1e9f;
    f32 distance;
    nuvec_s best_position;
    nuvec_s best_velocity;
    nuvec_s previous_position;
    nuvec_s previous_velocity;
    nuvec_s target_position;
    nuvec_s target_velocity;
    i32 i;
    if (gizmotypes != NULL && system != NULL && object != NULL && (ObjHitObj_Flags((GameObject_s *)object) & 0x800) != 0) {
        type = gizmotypes->types;
        set = system->sets;
        for (i = 0; i < gizmotypes->count; ++i, ++type, ++set) {
            if (type->fns.get_best_bolt_target_fn == NULL) {
                continue;
            }
            target = ((UnkGizmoBestBoltTargetFn)type->fns.get_best_bolt_target_fn)(set, &distance, &target_position, &target_velocity,
                                                                                   object, position, direction, radius, range_squared,
                                                                                   directional, planar, bolt_id);
            if (target == NULL) {
                continue;
            }
            if (target == *(void **)(object + 0x1138)) {
                previous = target;
                previous_position = target_position;
                previous_velocity = target_velocity;
            } else if (distance < best_distance) {
                best = target;
                best_position = target_position;
                best_velocity = target_velocity;
                best_distance = distance;
            }
        }
        if (best != NULL) {
            *(nuvec_s *)(object + 0x10f0) = best_position;
            *(nuvec_s *)(object + 0x10fc) = best_velocity;
            *(u32 *)(object + 0x1288) |= 0x800;
            *(void **)(object + 0x1138) = VehicleArea != 0 ? NULL : best;
            return 1;
        }
        if (previous != NULL) {
            *(nuvec_s *)(object + 0x10f0) = previous_position;
            *(nuvec_s *)(object + 0x10fc) = previous_velocity;
            *(u32 *)(object + 0x1288) |= 0x800;
            *(void **)(object + 0x1138) = VehicleArea != 0 ? NULL : previous;
            return 1;
        }
    }
    return 0;
}

// The fields of a bolt that the gizmo hit test reads.
struct Unk0048acaBolt {
    u8 pad000[4];
    char *owner; // 0x04
    u8 pad008[0xf0 - 8];
    u64 flags;     // 0xf0
    u32 hit_flags; // 0xf8
};

typedef i32 (*UnkGizmoBoltHitFn)(void *world, void *data, void *owner, nuvec_s *points, i32 mode, f32 radius, nuvec_s *minimum,
                                 nuvec_s *maximum, Unk0048acaBolt *bolt, i32 a, u8 *hit_flags);

struct Unk0048acaBoltSys {
    u8 pad0[0xc - 0x0];
    void (*debris)(Unk0048acaBolt *bolt, nuvec_s *points, i32 a, void *b, i32 c);
};

extern "C" void Bolt_End(bolt_s *bolt, i32 run_callback);
void Bolt_PlayHitSfx(bolt_s *bolt);

// from lb1 legogame/unk_0048a7c0.cpp
i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, Unk0048acaBolt *bolt, nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum, f32 radius,
                     u8 *hit_flags) {
    nuvec_s *hit_points;
    i32 mode;
    i32 i;
    GIZMOTYPE *type;
    GIZMOSET *set;
    if (bolt->flags & 0x200) {
        hit_points = points + 1;
        mode = 1;
    } else {
        hit_points = points;
        mode = 3;
    }
    if (gizmotypes != NULL && system != NULL && (bolt->hit_flags & 0x800) != 0) {
        type = gizmotypes->types;
        set = system->sets;
        for (i = 0; i < gizmotypes->count; ++i, ++set, ++type) {
            if (type->fns.bolt_hit_fn != NULL &&
                ((UnkGizmoBoltHitFn)type->fns.bolt_hit_fn)(world, set->data, bolt->owner, hit_points, mode, radius, minimum, maximum, bolt,
                                                           1, hit_flags) != 0) {
                ((Unk0048acaBoltSys *)BoltSys)->debris(bolt, points, -1, NULL, 0);
                if (bolt->owner != NULL) {
                    NewRumble(**(nupad_s ***)(bolt->owner + 0x1114), 0.6f, 0);
                }
                Bolt_End((bolt_s *)bolt, 1);
                Bolt_PlayHitSfx((bolt_s *)bolt);
                return 1;
            }
        }
    }
    return 0;
}
