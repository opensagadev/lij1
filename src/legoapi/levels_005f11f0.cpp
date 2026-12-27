// legoapi/levels_005f11f0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/render/core/screen.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/numusic/sfx.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef void (*LEVELSETDEFAULTS)(LEVELDATA *level);

void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords) {
    NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
    if (parser == 0) {
        return;
    }

    levelconfig_ldata = level;
    NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
    }
    NuFParDestroy(parser);

    if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
        level->blob_shadow_fade_near = level->blob_shadow_fade_far;
    }
    level->flags |= 1;
}

extern "C" {
    void LevelSplines_InitForGame(LEVELSPLINE *table) {
        LEVELSPLINE *record;

        LevSplList = table;
        LEVELSPLINECOUNT = 0;
        if (table == NULL || table[0].name == NULL) {
            return;
        }
        for (record = &table[0]; record->name != NULL; record++) {
            if (levspl_i_start == -1 && NuStrICmp(record->name, "start") == 0) {
                levspl_i_start = LEVELSPLINECOUNT;
            } else if (levspl_i_startcam == -1 && NuStrICmp(record->name, "start_cam") == 0) {
                levspl_i_startcam = LEVELSPLINECOUNT;
            }
            LEVELSPLINECOUNT++;
        }
    }

    void LevelSplines_InitForLevel(WORLDINFO *world) {
        char name[64];
        i32 i;
        u32 size;
        world->giz_buffer.addr = (world->giz_buffer.addr + 3u) & ~3u;
        world->camera_splines = (NUGSPLINE **)world->giz_buffer.void_ptr;
        size = LEVELSPLINECOUNT * sizeof(*world->camera_splines);
        world->giz_buffer.addr += size;
        memset(world->camera_splines, 0, size);
        if (LevSplList == NULL) {
            return;
        }
        for (i = 0; i < LEVELSPLINECOUNT; ++i) {
            NUGSCN *scene;
            NUGSPLINE *spline;
            if ((LevSplList[i].area != -1 && world->area_index != LevSplList[i].area) ||
                (LevSplList[i].level != -1 && world->level_idx != LevSplList[i].level)) {
                continue;
            }
            scene = *(LevSplList[i].scene != NULL ? LevSplList[i].scene : &world->current_gscn);
            if (scene != NULL) {
                world->camera_splines[i] = NuSplineFind(scene, (char *)LevSplList[i].name);
                if (world->camera_splines[i] != NULL) {
                    if (LevSplList[i].min_points > 0 && world->camera_splines[i]->length < LevSplList[i].min_points) {
                        world->camera_splines[i] = NULL;
                    } else if (LevSplList[i].max_points > 0 && LevSplList[i].max_points >= LevSplList[i].min_points &&
                               world->camera_splines[i]->length > LevSplList[i].max_points) {
                        world->camera_splines[i] = NULL;
                    }
                }
            }
            if (levspl_i_start != -1) {
                name[0] = '\0';
                if (Mission_Active(NULL) != NULL) {
                    NuStrCpy(name, "bounty_start");
                } else if (world->area_index != -1 && (ADataList[world->area_index].flags & AREAFLAG_HUB_AREA) &&
                           RenderHubFromCutscenePlayer != 0) {
                    NuStrCpy(name, "shop_start");
                }
                if (name[0] != '\0') {
                    spline = NuSplineFind(scene, name);
                    if (spline != NULL && spline->length >= 2) {
                        world->camera_splines[levspl_i_start] = spline;
                        if (levspl_i_startcam != -1) {
                            world->camera_splines[levspl_i_startcam] = NULL;
                        }
                    }
                }
            }
        }
    }

    LEVELDATA *levelconfig_ldata = 0;
    LEVELSPLINE *LevSplList = 0;
    i32 LEVELSPLINECOUNT = 0;
    i32 levspl_i_start = -1;
    i32 levspl_i_startcam = -1;
}
