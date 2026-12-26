// legoapi/levels.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/props/doors/door.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "legogame/startup.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "nu2api/nucore/nucore_includes.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef void (*LEVELSETDEFAULTS)(LEVELDATA *level);

extern "C" {
    // FUNCTION: LEGOINDY 0x005f0570
    void LC_BL_fix_strobing_anims(NUFPAR *parser) {
        levelconfig_ldata->flags |= LEVEL_FIX_STROBING_ANIMS;
    }

    // FUNCTION: LEGOINDY 0x005f05c0
    void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer, NUFPCOMJMP *keywords) {
        NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);

        if (parser == NULL) {
            return;
        }

        levelconfig_ldata = level;
        NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
        while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) != 0) {
                NuFParInterpretWord(parser);
            }
        }
        NuFParDestroy(parser);
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005f1280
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

    // GLOBAL: LEGOINDY 0x00acc8b0
    LEVELDATA *levelconfig_ldata = 0;
    // GLOBAL: LEGOINDY 0x00acc954
    LEVELSPLINE *LevSplList = 0;
    // GLOBAL: LEGOINDY 0x00acc958
    i32 LEVELSPLINECOUNT = 0;
    // GLOBAL: LEGOINDY 0x00acc95c
    LEVEL_OBJECT_CONFIG *ObjTabList = 0;
    // GLOBAL: LEGOINDY 0x00acc960
    i32 LEVELOBJECTCOUNT = 0;
    // GLOBAL: LEGOINDY 0x00acc964
    static i32 LEVELOBJECTMAX = 0;
    // GLOBAL: LEGOINDY 0x00acc96c
    static char *ExtraLevelObject_NameTable = 0;
    // GLOBAL: LEGOINDY 0x00acc970
    static i32 ExtraLevelObject_NameTableSize = 0;
    // GLOBAL: LEGOINDY 0x009361c8
    i32 levspl_i_start = -1;
    // GLOBAL: LEGOINDY 0x009361cc
    i32 levspl_i_startcam = -1;
    // GLOBAL: LEGOINDY 0x009361d8
    i32 LEVOBJREF_FIRSTOBJ = -1;
    // GLOBAL: LEGOINDY 0x009361dc
    i32 LEVOBJREF_LASTOBJ = -1;
    // GLOBAL: LEGOINDY 0x009361e0
    i32 LEVOBJREF_FIRSTREFOBJ = -1;
    // GLOBAL: LEGOINDY 0x00936268
    NUFPCOMJMP LevelConfig_BeforeLoad_GenericKeywords[5] = {
        {const_cast<char *>("mipmapmode"), LC_BL_mipmapmode},
        {const_cast<char *>("fix_strobing_anims"), LC_BL_fix_strobing_anims},
        {const_cast<char *>("max_ter_groups"), LC_BL_max_ter_groups},
        {const_cast<char *>("max_ter_platforms"), LC_BL_max_ter_platforms},
        {NULL, NULL},
    };
    // GLOBAL: LEGOINDY 0x00acc968
    i32 EXTRALEVELOBJECTCOUNT = 0;
    // GLOBAL: LEGOINDY 0x00acc974
    static i32 ExtraLevelObject_NameTableIndex = 0;

    // FUNCTION: LEGOINDY 0x005f1600
    i32 LevelObject_AddExtra(char *name, i32 kind) {
        i32 length;
        char *destination;
        if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX) {
            return 0;
        }
        if (ExtraLevelObject_NameTable == NULL) {
            return 0;
        }
        length = NuStrLen(name);
        if (length + ExtraLevelObject_NameTableIndex + 1 >= ExtraLevelObject_NameTableSize) {
            return 0;
        }
        ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
        destination = ExtraLevelObject_NameTable + ExtraLevelObject_NameTableIndex;
        ObjTabList[LEVELOBJECTCOUNT].name = destination;
        ++LEVELOBJECTCOUNT;
        ++EXTRALEVELOBJECTCOUNT;
        NuStrCpy(destination, name);
        ExtraLevelObject_NameTableIndex += length + 1;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x005f18f0
    i32 LevelObject_FindIndexFromName(char *name) {
        i32 i;
        if (ObjTabList == NULL) {
            return -1;
        }
        for (i = 0; i < LEVELOBJECTCOUNT; ++i) {
            if (NuStrICmp(ObjTabList[i].name, name) == 0) {
                return i;
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x005f1a10
    char *LevelObject_FindNameFromIndex(i32 index) {
        char *name = "";
        if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
            return name;
        }
        name = ObjTabList[index].name;
        return name;
    }

    // FUNCTION: LEGOINDY 0x005f1a40
    i32 LevelObject_GetReflection(i32 index) {
        if (index != -1 && index >= LEVOBJREF_FIRSTOBJ && index <= LEVOBJREF_LASTOBJ) {
            return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
        }
        return index;
    }

    // FUNCTION: LEGOINDY 0x005f1a70
    i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
        i32 end;
        i32 i;
        if (ObjTabList == NULL) {
            return -1;
        }
        if (LEVOBJREF_FIRSTOBJ == -1) {
            return -1;
        }
        end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
        for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
            if (NuStrICmp(ObjTabList[i].name, name) == 0) {
                return i;
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x005f1ad0
    void Level_LoadConfigFile(WORLDINFO *world) {
        char name[128];
        i32 bytes_read;

        ConfigBuffer.bytes[0] = '\0';
        NuSPrintf(name, "%s.txt", world->config_file);
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3U;
        bytes_read = NuFileLoadBuffer(name, world->giz_buffer.void_ptr, 0x10000);
        world->config_count = bytes_read;
        if (bytes_read > 0) {
            world->giz_buffer.char_ptr[bytes_read] = '\0';
            bytes_read = Text_StripComments(world->giz_buffer.char_ptr, ConfigBuffer.bytes, 1);
            world->config_count = bytes_read;
        }
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005f1e30
    void LevelStreaming_DoorOverride(WORLDINFO *world, LEVELDATA *level, f32 radius, f32 *distance) {
        NUVEC position;
        if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
            DOOR_s *door = (DOOR_s *)Door_FindByIndex(world, -1, level->index, &position);
            if (door != NULL) {
                f32 distance_squared = NuVecDistSqr(&position, &door->pos, NULL);
                if (distance_squared < radius * radius) {
                    other_level_override = level->index;
                    if (distance != NULL) {
                        *distance = NuFsqrt(distance_squared);
                    }
                }
            }
        }
    }
}
