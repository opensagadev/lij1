// legoapi/levels_005f11f0.cpp: ported from saga-pc.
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

void LC_AL_cam_look_rot_mul(struct nufpar_s *);
void LC_AL_cam_look_rot_mul_x(struct nufpar_s *);
void LC_AL_cam_look_rot_mul_y(struct nufpar_s *);

extern "C" {
    NUFPCOMJMP LevelConfig_AfterLoad_GenericKeywords[53] = {{"backr", LC_AL_backr},
                                                            {"backg", LC_AL_backg},
                                                            {"backb", LC_AL_backb},
                                                            {"backr_top", LC_AL_backr_top},
                                                            {"backg_top", LC_AL_backg_top},
                                                            {"backb_top", LC_AL_backb_top},
                                                            {"backr_bottom", LC_AL_backr_bottom},
                                                            {"backg_bottom", LC_AL_backg_bottom},
                                                            {"backb_bottom", LC_AL_backb_bottom},
                                                            {"farclip_hack", LC_AL_farclip_hack},
                                                            {"farclip", LC_AL_farclip},
                                                            {"nearclip", LC_AL_nearclip},
                                                            {"farclip_pc", LC_AL_farclip},
                                                            {"nearclip_pc", LC_AL_nearclip},
                                                            {"hover_height", LC_AL_hover_height},
                                                            {"blobshadow_alpha", LC_AL_blobshadow_alpha},
                                                            {"blobshadow_fadenear", LC_AL_blobshadow_fadenear},
                                                            {"blobshadow_fadefar", LC_AL_blobshadow_fadefar},
                                                            {"reflect_range", LC_AL_reflect_range},
                                                            {"reflect_y", LC_AL_reflect_y},
                                                            {"metal", LC_AL_metal},
                                                            {"in_space", LC_AL_in_space},
                                                            {"override_nopickupgravity", LC_AL_override_nopickupgravity},
                                                            {"hidden_icons", LC_AL_hidden_icons},
                                                            {"pickups_to_panel", LC_AL_pickups_to_panel},
                                                            {"forget_takeovers", LC_AL_forget_takeovers},
                                                            {"narrow_socks", LC_AL_narrow_socks},
                                                            {"camera_rain", LC_AL_camera_rain},
                                                            {"terrain_rain", LC_AL_terrain_rain},
                                                            {"double_score", LC_AL_double_score},
                                                            {"flat_terrain", LC_AL_flat_terrain},
                                                            {"cam_tilt", LC_AL_cam_tilt},
                                                            {"raycaststep", LC_AL_raycaststep},
                                                            {"plat_scan_dist", LC_AL_plat_scan_dist},
                                                            {"waterripple_startcol_r", LC_AL_waterripple_startcol_r},
                                                            {"waterripple_startcol_g", LC_AL_waterripple_startcol_g},
                                                            {"waterripple_startcol_b", LC_AL_waterripple_startcol_b},
                                                            {"waterripple_startcol_a", LC_AL_waterripple_startcol_a},
                                                            {"waterripple_endcol_r", LC_AL_waterripple_endcol_r},
                                                            {"waterripple_endcol_g", LC_AL_waterripple_endcol_g},
                                                            {"waterripple_endcol_b", LC_AL_waterripple_endcol_b},
                                                            {"waterripple_endcol_a", LC_AL_waterripple_endcol_a},
                                                            {"waterripple_life", LC_AL_waterripple_life},
                                                            {"cam_pullback_dist", LC_AL_cam_pullback_dist},
                                                            {"cam_lateral_dist", LC_AL_cam_lateral_dist},
                                                            {"cam_look_rot_mul", LC_AL_cam_look_rot_mul},
                                                            {"cam_look_rot_mul_x", LC_AL_cam_look_rot_mul_x},
                                                            {"cam_look_rot_mul_y", LC_AL_cam_look_rot_mul_y},
                                                            {"campos_seek", LC_AL_campos_seek},
                                                            {"camang_seek", LC_AL_camang_seek},
                                                            {"shadowtype", LC_AL_shadowtype},
                                                            {"music", LC_AL_music},
                                                            {"music_other", LC_AL_music_other}};
}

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
