// legoapi/gizspinner_005a4eb0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    static nuhspecial_s thingsSceneBase = {0};
}
extern "C" {
    i32 LEGOTHINGSSCENE_TER_SPINBASE = -1;
    i32 LEGOTHINGSSCENE_TER_SPINARM = -1;
}

extern "C" void GizSpinners_InitTerrain(WORLDINFO *world) {
    i32 index;
    i32 use_default_terrain = 0;
    if (world->spinners == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if ((world->spinners[index].flags & GIZSPINNER_FLAG_VALID) != 0) {
            NUMTX matrix;
            i32 instance = NuSpecialGetInstanceix(&world->spinners[index].special);
            FindPlatInst(instance);
            NuMtxSetIdentity(&matrix);
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, world->spinners[index].rotation);
            NuMtxTranslate(&matrix, &world->spinners[index].position);
            world->spinners[index].matrix = matrix;

            if (NuSpecialCompare(&world->spinners[index].special, &thingsSceneBase) != 0) {
                use_default_terrain = 1;
            }
            if (use_default_terrain != 0) {
                i32 arm;
                if (LEGOTHINGSSCENE_TER_SPINBASE != -1) {
                    world->spinners[index].platform_id = NewPlatPickupInst(&world->spinners[index].matrix, LEGOTHINGSSCENE_TER_SPINBASE);
                } else {
                    world->spinners[index].platform_id = -1;
                }
                for (arm = 0; arm < world->spinners[index].type; ++arm) {
                    if (LEGOTHINGSSCENE_TER_SPINARM != -1) {
                        world->spinners[index].arms[arm].platform_id =
                            NewPlatPickupInst(&world->spinners[index].arms[arm].matrix, LEGOTHINGSSCENE_TER_SPINARM);
                    } else {
                        world->spinners[index].arms[arm].platform_id = -1;
                    }
                    PlatInstRotate(world->spinners[index].arms[arm].platform_id, 1);
                }
            } else {
                i32 arm;
                world->spinners[index].platform_id = (i16)(NewPlatInst(&world->spinners[index].matrix, instance));
                for (arm = 0; arm < world->spinners[index].type; ++arm) {
                    world->spinners[index].arms[arm].platform_id = -1;
                }
            }
        }
    }
}

extern "C" GIZSPINNER_s *GizSpinner_FindBySpecialName(WORLDINFO *world_ptr, char *name) {
    WORLDINFO *world = world_ptr;
    if (world == NULL || name == NULL) {
        return NULL;
    }
    for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
        GIZSPINNER_s *spinner = &world->spinners[index];
        if (spinner != NULL && (spinner->flags & GIZSPINNER_FLAG_VALID) != 0 && NuStrCmp(NuSpecialGetName(&spinner->special), name) == 0) {
            return spinner;
        }
    }
    return NULL;
}

void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {
}

i32 GizSpinner_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_spinners;
}

extern "C" void GizSpinner_AddGizmos(GIZMOSYS *giz, i32 type, WORLDINFO *world_ptr, void *data) {
    WORLDINFO *w = world_ptr;
    i32 i;
    if (w->spinners == NULL) {
        return;
    }
    for (i = 0; i < w->current_level->max_spinners; ++i) {
        if ((w->spinners[i].flags & GIZSPINNER_FLAG_VALID) && NuStrLen(w->spinners[i].name) != 0) {
            AddGizmo(giz, type, NULL, &w->spinners[i]);
        }
    }
}
