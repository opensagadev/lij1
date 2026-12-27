// legoapi/levels.cpp: ported from saga-pc (tools/mapping/port.py).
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
#include "nu2api/nucore/nucore_includes.h"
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

extern "C" {
    LEVELDATA *LDataList = 0;
    LEVELDATA *NewLData = 0;
    LEVELDATA *HUB_LDATA = 0;
    LEVEL_OBJECT_CONFIG *ObjTabList = 0;
    i32 LEVELOBJECTCOUNT = 0;
    static i32 LEVELOBJECTMAX = 0;
    static char *ExtraLevelObject_NameTable = 0;
    static i32 ExtraLevelObject_NameTableSize = 0;
    i32 LEVOBJREF_FIRSTOBJ = -1;
    i32 LEVOBJREF_LASTOBJ = -1;
    i32 LEVOBJREF_FIRSTREFOBJ = -1;
    i32 EXTRALEVELOBJECTCOUNT = 0;
    static i32 ExtraLevelObject_NameTableIndex = 0;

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

    void LevObj_FixUpPlatIDs(WORLDINFO *world) {
        i32 index;
        if (ObjTabList == NULL) {
            return;
        }
        for (index = 0; index < LEVELOBJECTCOUNT; ++index) {
            world->level_objects[index].platform_id = -1;
            if (world->terrain != NULL && NuSpecialExistsFn(&world->level_objects[index].special) && ObjTabList[index].kind == 1) {
                world->level_objects[index].platform_id = (i16)FindPlatInst(NuSpecialGetInstanceix(&world->level_objects[index].special));
            }
        }
    }

    void *LevObj_FindByPlatID(WORLDINFO *world, i32 platform_id) {
        LEVEL_OBJECT_RUNTIME *object = world->level_objects;
        i32 i;
        for (i = 0; i < LEVELOBJECTCOUNT; ++i, ++object) {
            if (object->platform_id == platform_id) {
                return object;
            }
        }
        return NULL;
    }

    char *LevelObject_FindNameFromIndex(i32 index) {
        char *name = "";
        if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
            return name;
        }
        name = ObjTabList[index].name;
        return name;
    }

    i32 LevelObject_GetReflection(i32 index) {
        if (index != -1 && index >= LEVOBJREF_FIRSTOBJ && index <= LEVOBJREF_LASTOBJ) {
            return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
        }
        return index;
    }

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

struct Unk005f1c10Vt {
    char pad0[0x80];
    void (*callback)(void *);
};

struct Unk005f1c10Obj {
    char pad0[0x12c];
    Unk005f1c10Vt *vt;
};

void FUN_005f1c10(Unk005f1c10Obj *obj) {
    void (*cb)(void *) = obj->vt->callback;
    if (cb != NULL) {
        cb(obj);
    }
}

void GoToNewLevel(i32 level_index) {
    NewLData = &LDataList[level_index];
    if (waiting_for_level != -1) {
        waiting_for_new_level = 1;
    }
}

void CompleteLevel(WORLDINFO *world) {
    LEVELDATA *level;

    level = NewLData;
    LevelCompletionFallbackFlagPC = 1u;
    if (level == NULL || ((level->flags & (LEVEL_INTRO | LEVEL_MIDTRO | LEVEL_OUTRO)) != 0 && FreePlay != 0)) {
        level = Area_FindStatusLevel(world->area, NULL);
        NewLData = level;
    }
    if (level == NULL) {
        NewLData = HUB_LDATA;
    }
    if (waiting_for_level != -1) {
        waiting_for_new_level = 1;
    }
}

extern "C" {
    void ResetLevel(WORLDINFO *world, char *cutscene, i32 unused) {
        CutDeadVehiclePlayer = NULL;
        if (world != NULL && NewCutScene(NULL, world->cutscene_sys, cutscene, 0) != NULL) {
            ResetBits |= 7;
            if (player != NULL && player->dead != 0) {
                CutDeadVehiclePlayer = player;
            } else if (player2 != NULL && player2->dead != 0) {
                CutDeadVehiclePlayer = player2;
            }
            reset_reimport = 1;
        } else {
            NewGameMode();
            ResetBits |= 0x17;
            reset_restart = 1;
            LevelCompletionFallbackFlagPC = 1;
            GizmoTypeStoreProgress(WORLD->gizmo_sys, WORLD, WORLD->current_level->area_level_index, gizmopickup_typeid, NULL);
        }
    }
}
