// legogame/attracto.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/traps/attracto.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x0040a5f0
extern "C" void Attracto_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
        attracto->active = active != 0;
    }
}
struct PART;
struct DETONATOR_s;
struct SUIT_INITIALIZER_RECORD;
struct SIGNAL_s;
struct AIPATHCNX;
struct AIAREA;
struct AIPATHNODE;
struct AIPATH;
struct AILOCATORSET;
struct AIGROUP;
struct player_coin_packet_s;
struct player_force_los_slot_s;
struct AITRIGGERSET_s;
struct gameanimobj_s;
struct gizobstacle_s;
struct gizforce_s;
struct CABLE_s;
struct GIZSPINNER_s;
struct player_batarang_slot_s;
struct GAMEPAD;
struct characterdata_s;
struct GIZMOBLOWUP;
struct nugspline_s;
extern struct GIZBUILDIT;

f32 GameShadow(GAMEOBJECT *object, NUVEC *position, f32 probe, i32 mask);

void FindAnglesZX(NUVEC *, u16 *, u16 *);

void NewTerrPlatformsOff(void);

extern NUVEC ShadNorm;

// from saga-pc legogame/attracto.cpp
// FUNCTION: LEGOINDY 0x0040a740
static void AttractoInitRecord(ATTRACTO *attracto) {
    f32 height;
    attracto->active_position.y = 0.0f;
    attracto->active_position.x = 0.0f;
    attracto->active_position.z = 0.5f;
    NuVecRotateY(&attracto->active_position, &attracto->active_position, attracto->angle);
    NuVecAdd(&attracto->active_position, &attracto->active_position, &attracto->position);
    NewTerrPlatformsOff();
    height = GameShadow(NULL, &attracto->active_position, 5.0f, -1);
    attracto->active_position.y = height;
    if (height != 2000000.0f) {
        attracto->active_position.y = (f64)height + (f64)0.005f;
        FindAnglesZX(&ShadNorm, &attracto->ground_angle_z, &attracto->ground_angle_x);
    }
    attracto->active = 1;
    attracto->visible = 1;
    attracto->filled = 0;
    attracto->drawn = 0;
    NuMtxSetRotationY(&attracto->transform, attracto->angle);
    NuMtxTranslate(&attracto->transform, &attracto->position);
}

void Unk_InlineUser_0040a740(ATTRACTO *attracto) {
    AttractoInitRecord(attracto);
}
