// legoapi/gizbuildit_00610a00.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/startup_dats.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuquat.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    void GizBuildIts_Draw(WORLDINFO *world_pointer, void *system_pointer, f32 unused) {
        WORLDINFO *world = world_pointer;
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        GIZBUILDIT *buildit;
        GAMEANIMOBJ *object;
        GIZBUILDITANIMDATA_s *data;
        NUMTX matrix;
        f32 reflection_height;
        i32 index;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (index = 0; index < system->count; ++index, ++buildit) {
            if (!(buildit->availability_flags & 2) || (buildit->room_index >= 0 && world->rooms_visible_ptr[buildit->room_index] == 0)) {
                continue;
            }
            if (!(buildit->state_flags & 0x400)) {
                ResetShadowMapRendering();
            } else {
                EnableShadowMapRendering(0);
            }
            if (buildit->linked_buildit != NULL) {
                GAMEANIMSET *set = buildit->anim_set;
                if (set == NULL) {
                    continue;
                }
                reflection_height = 0.0f;
                if ((buildit->state_flags & 0x100) && set->objects != NULL && set->objects->object_data != NULL) {
                    data = set->objects->buildit_data;
                    reflection_height = buildit->reflection_height + data->start_mtx.m31;
                }
                for (object = set->objects; object != NULL; object = object->next) {
                    data = object->buildit_data;
                    matrix = data->draw_mtx;
                    data->was_drawn = (u8)NuSpecialDrawAt(&object->special, &matrix);
                    if ((buildit->state_flags & 0x100) && !(object->flags & 2) &&
                        MatrixReflection(&data->draw_mtx, 2, reflection_height, WORLD->current_level->reflection_y, &matrix)) {
                        NuSpecialDrawAt(&object->special, &matrix);
                    }
                }
            } else {
                ResetShadowMapRendering();
                if (buildit->state_flags & 0x100) {
                    GameAnimSet_DrawReflection(buildit->anim_set, 2, buildit->reflection_height, NULL);
                }
            }
        }
        ResetShadowMapRendering();
    }
}
