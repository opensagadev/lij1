// legoapi/cutscenes_005febe0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "batman.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanimdata.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/d3dApiCalls.h"
#include "nu2api/nuwin32/d3dCore.h"
#include "nu2api/nuwin32/pcapi.h"
#include <stdio.h>
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    CUTINFO *CutStopInfo = 0;
}
extern "C" {
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32);
}
extern "C" {
    extern CUT_DRAW_SETTINGS CutSceneDrawSettings;
    extern CUT_DRAW_SETTINGS *CutSceneSys;
}

extern "C" {
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32) {
        NUANIM_TIME2 time;
        NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
        if (NuGCutLocatorIsVisble(locator, frame, &time, NULL, NULL) == 0) {
            return;
        }
        NUMTX matrix;
        NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
        if ((locator->flags & 4) != 0) {
            NuMtxPreTranslate(&matrix, &locator->pivot);
        }
        if (parent != NULL) {
            NuMtxMul(&matrix, &matrix, parent);
        }
        Draw3DObjectMtx(NULL, CutSceneSys->blaster_object_0, &matrix);
        Draw3DObjectMtx(NULL, CutSceneSys->blaster_object_1, &matrix);
    }
}
extern volatile int g_streamCutIssued_ace958;

void bgAckStreamCutScene_005fd950(void *);

void bgAckStreamCutScene_005fd950(void *param);

extern "C" void CutScene_DrawSubtitles(void) {
    if (CutStopInfo == NULL) {
        return;
    }
    CUT_LOAD_SUBTITLE *subtitle = CutStopInfo->subtitle_data;
    if (subtitle == NULL) {
        return;
    }
    for (i32 i = 0; i < CutStopInfo->subtitle_count; ++i, ++subtitle) {
        if (CutStopInfo->current_frame >= subtitle->start_frame && CutStopInfo->current_frame <= subtitle->end_frame) {
            f32 alpha = 1.0f;
            if (subtitle->fade_time > 0.0f) {
                f32 fade = subtitle->start_frame + subtitle->fade_time;
                if (CutStopInfo->current_frame < fade) {
                    alpha = (CutStopInfo->current_frame - subtitle->start_frame) / (fade - subtitle->start_frame);
                } else {
                    fade = subtitle->end_frame - subtitle->fade_time;
                    if (CutStopInfo->current_frame > fade) {
                        alpha = 1.0f - (CutStopInfo->current_frame - fade) / (subtitle->end_frame - fade);
                    }
                }
            }
            SmartTextEx(TTab[subtitle->text_id], subtitle->x, subtitle->y, 1.0f, subtitle->x_scale, subtitle->y_scale, 1.0f,
                        subtitle->alignment, subtitle->red, subtitle->green, subtitle->blue, subtitle->max_width, 1, NULL, 0,
                        (i32)((f32)subtitle->alpha * alpha));
        }
    }
}

extern "C" {

    /* NuFabs: the SDK macro copies the value with the sign bit cleared into the destination. */
}
