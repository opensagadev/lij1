// gameapi/unk_00649820.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's GizRandom file (saga
// legoapi/gizmos/trigger/gizrandom.cpp, GizRandom_GetMaxGizmos ..
// GizRandom_RegisterGizmo 0x66fd30).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 GizRandom_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->current_level == NULL) {
        return 0;
    }
    return world->current_level->max_gizrandoms;
}
