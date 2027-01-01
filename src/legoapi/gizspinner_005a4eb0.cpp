// legoapi/gizspinner_005a4eb0.cpp: ported from saga-pc.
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

typedef struct SPINNERARM_s {
    numtx_s mtx;     // 0x00
    i16 platform_id; // 0x40
    u8 pad42[2];
} SPINNERARM;

struct SpinnerAntiNode {
    u8 pad0[0x37];
    u8 flags37; // 0x37
};

typedef struct SPINNER_s {
    numtx_s mtx;
    char name[0x10];
    nuhspecial_s special;
    nuvec_s position;
    void *parts;
    GAMEANIMOBJ *anim_obj;
    f32 f70;
    u8 gap74[0x78 - 0x74];
    f32 f78;
    u16 s7c;
    u16 s7e;
    u16 s80;
    u16 s82;
    u32 flags84;
    u8 gap88[0x89 - 0x88];
    u8 b89;
    u8 b8a;
    u8 type;
    u16 s8c;
    u8 gap8e[0x90 - 0x8e];
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9c;
    f32 fa0;
    u8 gapa4[0xa8 - 0xa4];
    u8 num_outputs;
    u8 gapa9[0xaa - 0xa9];

    union {
        struct {
            u16 add_gizmo : 1;
            u16 paused : 1;
            u16 baa_2 : 1;
            u16 baa_3 : 2;
            u16 baa_5 : 1;
            u16 baa_6 : 1;
            u16 baa_7 : 1;
            u16 baa_8 : 1;
            u16 baa_9 : 1;
        };

        i16 flagsaa;
        u16 uflagsaa;
    };

    i16 platform_id;
    u8 gapae[0xb0 - 0xae];
    SPINNERARM arms[8];
    f32 f2d0;
    f32 f2d4;
    f32 f2d8;
    f32 output_frames[8];
    struct SpinnerAntiNode *antinode;
    nuhspecial_s special308;
} SPINNER;

extern i32 editor_active;
extern nuhspecial_s g_unk00aaafd8;

// from lb1 gameapi/unk_005b2ce0.cpp
void GizSpinner_Draw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    numtx_s reflection;
    if (world->spinners == NULL) {
        return;
    }
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        EnableShadowMapRendering(0);
        SPINNER *spinner = (SPINNER *)&world->spinners[i];
        if (!spinner->add_gizmo || (spinner->baa_2 && editor_active == 0)) {
            continue;
        }
        numtx_s *mtx;
        if (NuSpecialExistsFn(&spinner->special308)) {
            mtx = NuSpecialGetDrawMtx(&spinner->special308);
        } else {
            mtx = &spinner->mtx;
        }
        if (NuSpecialExistsFn(&spinner->special)) {
            NuSpecialDrawAt(&spinner->special, mtx);
            if (spinner->type > 0 && NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0 && NuSpecialExistsFn(&g_unk00aaafd8)) {
                for (i32 arm = 0; arm < spinner->type; arm++) {
                    NuSpecialDrawAt(&g_unk00aaafd8, &spinner->arms[arm].mtx);
                }
            }
        }
        ResetShadowMapRendering();
        if (!(spinner->flags84 & 0x800) || !NuSpecialExistsFn(&spinner->special) || !NuSpecialGetVisibilityFn(&spinner->special)) {
            continue;
        }
        f32 ground_height = spinner->fa0;
        if (!MatrixReflectionVU0_AXISY(mtx, ground_height, WORLD->current_level->reflection_y, &reflection)) {
            continue;
        }
        NuRndrStartReflectionRender(0);
        NuSpecialDrawAt(&spinner->special, &reflection);
        if (spinner->type > 0 && NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0 && NuSpecialExistsFn(&g_unk00aaafd8)) {
            for (i32 arm = 0; arm < spinner->type; arm++) {
                NuSpecialDrawAt(&g_unk00aaafd8, &spinner->arms[arm].mtx);
            }
        }
        NuRndrEndReflectionRender();
    }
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
