// legogame/gizbombgen.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmos/traps/gizbombgen.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

static void BombGeneratorSetVisibility(GIZBOMBGEN_s *generator, i32 visible) {
    if (generator != NULL) {
        GameAnimSet_SetVisibility(generator->anim_set, visible);
        generator->visible = visible != 0;
    }
}

extern "C" void GizmoBombGen_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        BombGeneratorSetVisibility((GIZBOMBGEN_s *)gizmo->object, visible);
    }
}
