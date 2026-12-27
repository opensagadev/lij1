// legoapi/cutscenes.cpp: ported from saga-pc (tools/mapping/port.py).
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
static VARIPTR *CS_buffptr = 0;
static CUTINFO *CS_CutInfo = 0;
extern "C" {
    u8 CUTSUBTITLEDEFAULT_ALIGN = 0;
    f32 CUTSUBTITLEDEFAULT_X = 0;
}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 CutscenesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" {
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32);
}
extern "C" {
    void CS_subtitle(NUFPAR *fp) {
        if (CS_CutInfo->subtitle_data == NULL) {
            CS_CutInfo->subtitle_data = reinterpret_cast<CUT_LOAD_SUBTITLE *>(CS_buffptr->addr);
        }

        CUT_LOAD_SUBTITLE *subtitle = &CS_CutInfo->subtitle_data[CS_CutInfo->subtitle_count];
        subtitle->text_id = -1;
        subtitle->red = CUTSUBTITLEDEFAULT_R;
        subtitle->green = CUTSUBTITLEDEFAULT_G;
        subtitle->blue = CUTSUBTITLEDEFAULT_B;
        subtitle->alpha = CUTSUBTITLEDEFAULT_A;
        subtitle->alignment = CUTSUBTITLEDEFAULT_ALIGN;
        subtitle->start_frame = 0.0f;
        subtitle->end_frame = 0.0f;
        subtitle->x = CUTSUBTITLEDEFAULT_X;
        subtitle->y = CUTSUBTITLEDEFAULT_Y;
        subtitle->x_scale = CUTSUBTITLEDEFAULT_SCALEX;
        subtitle->y_scale = CUTSUBTITLEDEFAULT_SCALEY;
        subtitle->max_width = CUTSUBTITLEDEFAULT_FITWIDTH;
        subtitle->fade_time = 0.0f;

        while (NuFParGetWord(fp) != 0) {
            if (NuStrICmp(fp->word_buffer_ptr, "text_id") == 0) {
                subtitle->text_id = static_cast<i16>(NuFParGetInt(fp));
            } else if (NuStrICmp(fp->word_buffer_ptr, "colour") == 0) {
                subtitle->red = static_cast<u8>(NuFParGetFloat(fp) * 255.0f);
                subtitle->green = static_cast<u8>(NuFParGetFloat(fp) * 255.0f);
                subtitle->blue = static_cast<u8>(NuFParGetFloat(fp) * 255.0f);
                subtitle->alpha = static_cast<u8>(NuFParGetFloat(fp) * 128.0f);
            } else if (NuStrICmp(fp->word_buffer_ptr, "r") == 0) {
                subtitle->red = static_cast<u8>(NuFParGetFloat(fp) * 255.0f);
            } else if (NuStrICmp(fp->word_buffer_ptr, "g") == 0) {
                subtitle->green = static_cast<u8>(NuFParGetFloat(fp) * 255.0f);
            } else if (NuStrICmp(fp->word_buffer_ptr, "b") == 0) {
                subtitle->blue = static_cast<u8>(NuFParGetFloat(fp) * 255.0f);
            } else if (NuStrICmp(fp->word_buffer_ptr, "a") == 0) {
                subtitle->alpha = static_cast<u8>(NuFParGetFloat(fp) * 128.0f);
            } else if (NuStrICmp(fp->word_buffer_ptr, "align") == 0) {
                if (NuStrICmp(fp->word_buffer_ptr, "centre") == 0) {
                    subtitle->alignment = 0;
                } else if (NuStrICmp(fp->word_buffer_ptr, "top") == 0) {
                    subtitle->alignment = TEXT_ALIGN_TOP;
                } else if (NuStrICmp(fp->word_buffer_ptr, "top_right") == 0) {
                    subtitle->alignment = TEXT_ALIGN_TOP | TEXT_ALIGN_RIGHT;
                } else if (NuStrICmp(fp->word_buffer_ptr, "right") == 0) {
                    subtitle->alignment = TEXT_ALIGN_RIGHT;
                } else if (NuStrICmp(fp->word_buffer_ptr, "bottom_right") == 0) {
                    subtitle->alignment = TEXT_ALIGN_BOTTOM | TEXT_ALIGN_RIGHT;
                } else if (NuStrICmp(fp->word_buffer_ptr, "bottom") == 0) {
                    subtitle->alignment = TEXT_ALIGN_BOTTOM;
                } else if (NuStrICmp(fp->word_buffer_ptr, "bottom_left") == 0) {
                    subtitle->alignment = TEXT_ALIGN_BOTTOM | TEXT_ALIGN_LEFT;
                } else if (NuStrICmp(fp->word_buffer_ptr, "left") == 0) {
                    subtitle->alignment = TEXT_ALIGN_LEFT;
                } else if (NuStrICmp(fp->word_buffer_ptr, "top_left") == 0) {
                    subtitle->alignment = TEXT_ALIGN_TOP | TEXT_ALIGN_LEFT;
                }
            } else if (NuStrICmp(fp->word_buffer_ptr, "start_time") == 0) {
                subtitle->start_frame = CutscenesFabs(NuFParGetFloat(fp));
            } else if (NuStrICmp(fp->word_buffer_ptr, "end_time") == 0) {
                {
                    f32 fabs_value = NuFParGetFloat(fp);
                    *(i32 *)&subtitle->end_frame = *(i32 *)&fabs_value & 0x7fffffff;
                }
            } else if (NuStrICmp(fp->word_buffer_ptr, "pos") == 0) {
                subtitle->x = NuFParGetFloat(fp);
                subtitle->y = NuFParGetFloat(fp);
            } else if (NuStrICmp(fp->word_buffer_ptr, "x") == 0) {
                subtitle->x = NuFParGetFloat(fp);
            } else if (NuStrICmp(fp->word_buffer_ptr, "y") == 0) {
                subtitle->y = NuFParGetFloat(fp);
            }

            if (NuStrICmp(fp->word_buffer_ptr, "scale") == 0) {
                subtitle->x_scale = NuFParGetFloat(fp);
                subtitle->y_scale = subtitle->x_scale;
            } else if (NuStrICmp(fp->word_buffer_ptr, "x_scale") == 0) {
                subtitle->x_scale = NuFParGetFloat(fp);
            } else if (NuStrICmp(fp->word_buffer_ptr, "y_scale") == 0) {
                subtitle->y_scale = NuFParGetFloat(fp);
            } else if (NuStrICmp(fp->word_buffer_ptr, "fit_width") == 0) {
                {
                    f32 fabs_value = NuFParGetFloat(fp);
                    *(i32 *)&subtitle->max_width = *(i32 *)&fabs_value & 0x7fffffff;
                }
            } else if (NuStrICmp(fp->word_buffer_ptr, "fade_time") == 0) {
                {
                    f32 fabs_value = NuFParGetFloat(fp);
                    *(i32 *)&subtitle->fade_time = *(i32 *)&fabs_value & 0x7fffffff;
                }
            }
        }

        if (subtitle->text_id >= 0 && subtitle->text_id < Text_GetMaxOverallStrings() && TTab[subtitle->text_id] != NULL &&
            subtitle->end_frame > subtitle->start_frame) {
            if (subtitle->fade_time > 0.0f && subtitle->fade_time * 2.0f > subtitle->end_frame - subtitle->start_frame) {
                subtitle->fade_time = 0.0f;
            }
            CS_buffptr->addr += sizeof(CUT_LOAD_SUBTITLE);
            ++CS_CutInfo->subtitle_count;
        }
    }

    extern CUT_DRAW_SETTINGS CutSceneDrawSettings;
    CUT_DRAW_SETTINGS *CutSceneSys = &CutSceneDrawSettings;
    u8 CUTSUBTITLEDEFAULT_R = 255;
    u8 CUTSUBTITLEDEFAULT_G = 255;
    u8 CUTSUBTITLEDEFAULT_B = 255;
    u8 CUTSUBTITLEDEFAULT_A = 128;
    f32 CUTSUBTITLEDEFAULT_Y = -0.5f;
    f32 CUTSUBTITLEDEFAULT_SCALEX = 1.0f;
    f32 CUTSUBTITLEDEFAULT_SCALEY = 1.0f;
    f32 CUTSUBTITLEDEFAULT_FITWIDTH = 1.7f;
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

extern "C" {

    /* NuFabs: the SDK macro copies the value with the sign bit cleared into the destination. */
}
