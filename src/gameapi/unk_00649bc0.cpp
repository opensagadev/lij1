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

i32 GizTimer_GetMaxGizmos(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    if (world == NULL || world->current_level == NULL) {
        return 0;
    }
    return world->current_level->max_timers;
}
