// legoapi/levels.cpp: ported from saga-pc.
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

void Unk_005efcc0(i32 size);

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
    i32 LEVOBJREF_LASTREFOBJ = -1;
    i32 EXTRALEVELOBJECTCOUNT = 0;
    static i32 ExtraLevelObject_NameTableIndex = 0;

    // from saga legoapi/world/levelobjects.cpp
    void LevelObjects_InitForGame(LEVEL_OBJECT_CONFIG *tab, VARIPTR *buf, VARIPTR *buf_end, i32 max, i32 name_table_size) {
        LEVOBJREF_FIRSTOBJ = -1;
        LEVOBJREF_LASTOBJ = -1;
        LEVOBJREF_FIRSTREFOBJ = -1;
        LEVOBJREF_LASTREFOBJ = -1;
        LEVELOBJECTMAX = max;
        ObjTabList = tab;
        LEVELOBJECTCOUNT = 0;

        for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
            if (tab->reflection == 1) {
                LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
                if (LEVOBJREF_FIRSTOBJ == -1) {
                    LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
                }
            }
            if (tab->reflection == 2) {
                LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
                if (LEVOBJREF_FIRSTREFOBJ == -1) {
                    LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
                }
            }
        }

        const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
        const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
        if (reflection_range < object_range) {
            LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
        } else if (reflection_range > object_range) {
            LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
        }

        if (name_table_size > 0) {
            u8 *table = buf->u8_ptr;
            ExtraLevelObject_NameTable = (char *)table;
            table += name_table_size;
            buf->u8_ptr = table;
            if (table < buf_end->u8_ptr) {
                ExtraLevelObject_NameTableSize = name_table_size;
                return;
            }
            ExtraLevelObject_NameTableSize = name_table_size;
            Unk_005efcc0(name_table_size);
        }
    }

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

    extern i32 g_unk00936458;
    extern NUGSCN *area_scene;
    extern NUGSCN *big_icon_scene;
    extern NUGSCN *vehicle_scene;
    extern NUGSCN *things_scene;
    NUGSCN *IconScene_FindById(i32 id);

    void FUN_005f16a0(WORLDINFO *world) {
        i32 i;
        i32 size;
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
        world->level_objects = (LEVEL_OBJECT_RUNTIME *)world->giz_buffer.void_ptr;
        size = LEVELOBJECTCOUNT * sizeof(LEVEL_OBJECT_RUNTIME);
        world->giz_buffer.addr += size;
        memset(world->level_objects, 0, size);
        if (ObjTabList == NULL) {
            return;
        }
        for (i = 0; i < LEVELOBJECTCOUNT; i++) {
            NUGSCN *scene;
            i32 found;
            i32 area_override;
            i32 id;
            if (NuStrICmp(ObjTabList[i].name, "power_up") == 0) {
                g_unk00936458 = i;
            }
            found = 0;
            area_override = 0;
            switch ((i8)ObjTabList[i].kind) {
                case 1:
                    scene = world->current_gscn;
                    break;
                case 2:
                    scene = area_scene != NULL ? area_scene : world->current_gscn;
                    break;
                case 3:
                    for (id = 0; !found && id < CHARCOUNT; id++) {
                        scene = IconScene_FindById(id);
                        if (scene != NULL && NuSpecialFind(scene, &world->level_objects[i].special, ObjTabList[i].name, 1) != 0) {
                            found = 1;
                        }
                    }
                    if (!found) {
                        scene = big_icon_scene;
                        if (scene == NULL) {
                            scene = world->icons_scene;
                        }
                    }
                    break;
                case 4:
                    scene = save_icon_scene;
                    break;
                case 5:
                    scene = vehicle_scene;
                    break;
                default:
                    scene = area_scene;
                    if (scene != NULL && world->area != NULL && (world->area->flags & 0x400) != 0) {
                        area_override = 1;
                    } else {
                        scene = things_scene;
                    }
                    break;
            }
            if (!found) {
                if (scene == NULL) {
                    continue;
                }
                if (NuSpecialFind(scene, &world->level_objects[i].special, ObjTabList[i].name, 1) == 0 && area_override != 0) {
                    NuSpecialFind(things_scene, &world->level_objects[i].special, ObjTabList[i].name, 1);
                }
            }
            world->level_objects[i].active = NuSpecialExistsFn(&world->level_objects[i].special);
            if (world->level_objects[i].active != 0) {
                NuSpecialSetVisibility(&world->level_objects[i].special, 0);
            }
        }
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

    struct Unk005f1b80Vt {
        char pad0[0x78];
        void (*callback)(void *);
    };

    struct Unk005f1b80Obj {
        char pad0[0x12c];
        Unk005f1b80Vt *vt;
    };

    extern i32 AreaGlobals;
    i32 Cheats_CheckFlags(u32 flags);

    // from lb1 legogame/unk_0060d0d0.cpp
    void FUN_005f1b80(Unk005f1b80Obj *obj) {
        void (*cb)(void *) = obj->vt->callback;
        if (cb != NULL) {
            cb(obj);
        }
        if (DoubleScoreTime > 0.0f) {
            i32 a = (i32)(GameTimer.time_elapsed * 2.0);
            i32 b = (i32)(GameTimer.last_time_elapsed * 2.0);
            if (a != b) {
                GameAudio_PlaySfxAndSetVolume(0x3e, 0, DoubleScoreTime);
            }
        }
        if (AreaGlobals == 0 && Cheats_CheckFlags(0x2000) != 0) {
            AreaGlobals = 1;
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

    extern void (*g_unk00acceb4)(void);
    extern i32 g_unk00aae264;
    void Unk_00719d90Set(i32 v);

    struct StreamState00ab39d0 {
        i32 abort;   // 0x0
        f32 timer;   // 0x4
        i32 target;  // 0x8
        i32 current; // 0xc, waiting_for_level
    };

    extern StreamState00ab39d0 g_unk00aae250;
    void Door_Reset();
    extern "C++" i32 g_unk009c43a0;
    extern i32 g_unk0093645c;
    extern i32 g_unk00acc980;
    extern LEVELDATA *PrevLevelData;
    extern i32 SuperStory;

    struct Unk60f100Mission {
        char pad0[0x12];
        i8 v;
    };

    extern i32 g_unk00936ca0;

    // from lb1 legogame/unk_0060d0d0.cpp
    void FUN_005f1d80(LEVELDATA *cur, i32 b, i32 c, i32 d) {
        if (g_unk00acceb4 != NULL) {
            g_unk00acceb4();
        }
        if (g_unk00aae264 == 0) {
            g_unk00aae250.abort = 1;
            g_unk00aae264 = 1;
        }
        Door_Reset();
        NewLData = cur;
        g_unk009c43a0 = 1;
        g_unk0093645c = b;
        g_unk00acc980 = c;
        if (WORLD->area == NULL || !(WORLD->area->flags & 0x40)) {
            if (SuperStory != 0) {
                hub_from_superstory = SuperStoryEpisode;
            } else {
                Unk60f100Mission *m = (Unk60f100Mission *)Mission_Active(NULL);
                if (m != NULL && NewLData != NULL && (*(u32 *)((u8 *)NewLData + 0x64) & 0x1000000)) {
                    g_unk00936ca0 = m->v;
                }
            }
        }
    }
}
