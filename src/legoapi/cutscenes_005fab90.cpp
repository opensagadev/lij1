// legoapi/cutscenes_005fab90.cpp: ported from saga-pc (tools/mapping/port.py).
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
    CUT_LOAD_LIST_ENTRY *CutList = 0;
    i32 CUTCOUNT = 0;
}
extern "C" {
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32);
}
extern "C" {
    void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end) {
        CUT_LOAD_LIST_ENTRY entries[1000];
        char file[128];
        char path[128];
        NUFPAR *fp;
        char *cursor;
        u32 size;
        i32 duplicate;
        i32 level;
        i32 i;
        i32 done;
        CutList = NULL;
        CUTCOUNT = 0;
        fp = NuFParCreate(filename);
        if (fp == NULL) {
            return;
        }
        buffer->addr = (buffer->addr + 3) & ~3U;
        cursor = buffer->char_ptr;
        while (CUTCOUNT < 1000 && NuFParGetLine(fp) != 0) {
            if (NuFParGetWord(fp) == 0 || NuStrICmp(fp->word_buffer_ptr, "cutscene_start") != 0) {
                continue;
            }
            path[0] = '\0';
            file[0] = '\0';
            entries[CUTCOUNT].level = -1;
            done = 0;
            while (done == 0 && NuFParGetLine(fp) != 0 && NuFParGetWord(fp) != 0) {
                if (NuStrICmp(fp->word_buffer_ptr, "cutscene_end") == 0) {
                    done = 1;
                    if (path[0] == '\0' || file[0] == '\0' || entries[CUTCOUNT].level == -1) {
                        continue;
                    }
                    duplicate = 0;
                    i = 0;
                    while (i < CUTCOUNT && duplicate == 0) {
                        if (NuStrICmp(path, entries[i].directory) == 0 && NuStrICmp(file, entries[i].name) == 0 &&
                            entries[CUTCOUNT].level == entries[i].level) {
                            duplicate = 1;
                        } else {
                            ++i;
                        }
                    }
                    if (duplicate != 0) {
                        reinterpret_cast<void (*)(char *, char *, char *)>(CutSceneConfigMissing)(path, file,
                                                                                                  LDataList[entries[CUTCOUNT].level].name);
                    } else {
                        entries[CUTCOUNT].directory = cursor;
                        NuStrCpy(cursor, path);
                        cursor += NuStrLen(path);
                        *cursor++ = '\0';
                        entries[CUTCOUNT].name = cursor;
                        NuStrCpy(cursor, file);
                        cursor += NuStrLen(file);
                        *cursor++ = '\0';
                        ++CUTCOUNT;
                    }
                } else if (NuStrICmp(fp->word_buffer_ptr, "dir") == 0 || NuStrICmp(fp->word_buffer_ptr, "path") == 0) {
                    if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buffer_ptr) < 0x80) {
                        NuStrCpy(path, fp->word_buffer_ptr);
                    }
                } else if (NuStrICmp(fp->word_buffer_ptr, "file") == 0 || NuStrICmp(fp->word_buffer_ptr, "filename") == 0) {
                    if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buffer_ptr) < 0x40) {
                        NuStrCpy(file, fp->word_buffer_ptr);
                    }
                } else if (NuStrICmp(fp->word_buffer_ptr, "level") == 0 || NuStrICmp(fp->word_buffer_ptr, "in_level") == 0) {
                    if (NuFParGetWord(fp) != 0) {
                        Level_FindByName(fp->word_buffer_ptr, &level);
                        entries[CUTCOUNT].level = (i16)level;
                    }
                }
            }
        }
        NuFParDestroy(fp);
        if (CUTCOUNT > 0) {
            buffer->addr = ((u32)cursor + 3) & ~3U;
            CutList = static_cast<CUT_LOAD_LIST_ENTRY *>(buffer->void_ptr);
            size = CUTCOUNT * sizeof(CUT_LOAD_LIST_ENTRY);
            PCByteCopy(CutList, entries, size);
            buffer->addr += size;
        }
    }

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

extern "C" {

    /* NuFabs: the SDK macro copies the value with the sign bit cleared into the destination. */
}
