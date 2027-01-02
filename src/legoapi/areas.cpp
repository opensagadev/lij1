// legoapi/areas.cpp: ported from saga-pc.
#include <new>
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/area_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00935f14 = -1;
i16 g_unk00935f18 = 300;
i16 g_unk00935f1c = 600;

LEVELDATA *Area_FindStatusLevel(AREA_DATA *area, i32 *index_out) {
    i32 index;

    if (index_out != NULL) {
        *index_out = -1;
    }
    if (area != NULL) {
        for (index = 0; index < area->level_count; ++index) {
            if ((LDataList[area->levels[index]].flags & LEVEL_STATUS) != 0) {
                if (index_out != NULL) {
                    *index_out = area->levels[index];
                }
                return &LDataList[area->levels[index]];
            }
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_005fa140.cpp
void Areas_FixUp(AREAFIXUP *fixup) {
    if (fixup != 0) {
        char *name = fixup->name;
        while (name != 0) {
            if (fixup->area != 0) {
                *fixup->area = Area_FindByName(name, 0);
            }
            fixup++;
            name = fixup->name;
        }
    }
    for (i32 i = 0; i < AREACOUNT; i++) {
        if (ADataList[i].flags & 0x40) {
            for (i32 j = 0; j < ADataList[i].level_count; j++) {
                LDataList[ADataList[i].levels[j]].flags |= 0x1000000;
            }
        }
    }
}

extern i32 g_unk00acc7b0;
extern i32 g_unk00acc7b4;

i32 FUN_005e83a0(i32 area) {
    if (g_unk00acc7b0 != 0 && FreePlay != 0) {
        return 0;
    }
    if (g_unk00acc7b4 != 0 && area > -1 && (ADataList[area].flags & 0x40) != 0) {
        return 0;
    }
    return 1;
}

void Unk_005e8370(char *path);
i32 CharIDFromName(char *name);
i32 Cheat_FindByName(char *name);
void Cheat_SetArea(i32 cheat, i32 area_id);

// from lb1 gameapi/unk_005fa110.cpp
extern "C" struct area_data_s *Areas_ConfigureList(char *path, variptr_u *buffer, variptr_u *buffer_end, i32 max_count, i32 *count_out) {
    NUFPAR *parser;
    i32 index;
    i32 area_count;
    i32 in_area;
    AREADATA_s *area_base;
    AREADATA_s *area;

    parser = NuFParCreate(path);
    if (parser == 0) {
        Unk_005e8370(path);
        if (count_out != 0) {
            *count_out = 0;
        }
        return 0;
    }

    area_base = (AREADATA_s *)((buffer->addr + 3) & ~3u);
    buffer->void_ptr = (void *)area_base;
    area = area_base;
    area_count = 0;
    in_area = 0;

    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (parser->word_buffer_ptr[0] == '\0') {
            continue;
        }

        if (in_area != 0) {
            if (NuStrICmp(parser->word_buffer_ptr, "area_end") == 0) {
                in_area = 0;
                if (area->dir[0] != '\0' && area->file[0] != '\0' && area->level_count > 0 && (area->flags & 0x20) == 0) {
                    ++area_count;
                    ++area;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "dir") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 0x40) {
                    NuStrCpy(area->dir, parser->word_buffer_ptr);
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "file") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 0x20) {
                    NuStrCpy(area->file, parser->word_buffer_ptr);
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "level") == 0) {
                if (area->level_count >= 12 || NuFParGetWord(parser) == 0) {
                    continue;
                }
                Level_FindByName(parser->word_buffer_ptr, &index);
                if (index != -1) {
                    i32 slot;

                    for (slot = 0; slot < area->level_count; ++slot) {
                        if (area->levels_60[slot] == index) {
                            break;
                        }
                    }
                    if (slot == area->level_count) {
                        area->levels_60[area->level_count] = (i16)index;
                        ++area->level_count;
                    }
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "single_buffer") == 0) {
                area->flags |= 8;
            } else if (NuStrICmp(parser->word_buffer_ptr, "minikit") == 0) {
                area->flags |= 0x10;
                if (NuFParGetWord(parser) != 0) {
                    area->minikit_id = (i16)CharIDFromName(parser->word_buffer_ptr);
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "test_area") == 0) {
                area->flags |= 0x20;
            } else if (NuStrICmp(parser->word_buffer_ptr, "hub_area") == 0) {
                area->flags |= 0x40;
            } else if (NuStrICmp(parser->word_buffer_ptr, "override_things_scene") == 0) {
                area->flags |= 0x400;
            } else if (NuStrICmp(parser->word_buffer_ptr, "vehicle_area") == 0) {
                area->flags |= 0x1;
            } else if (NuStrICmp(parser->word_buffer_ptr, "ending_area") == 0) {
                area->flags |= 2;
            } else if (NuStrICmp(parser->word_buffer_ptr, "bonus_area") == 0) {
                area->flags |= 4;
            } else if (NuStrICmp(parser->word_buffer_ptr, "super_bonus_area") == 0) {
                area->flags |= 0x104;
            } else if (NuStrICmp(parser->word_buffer_ptr, "nocharactercollision") == 0 ||
                       NuStrICmp(parser->word_buffer_ptr, "nocharactercollisions") == 0 ||
                       NuStrICmp(parser->word_buffer_ptr, "no_character_collision") == 0 ||
                       NuStrICmp(parser->word_buffer_ptr, "no_character_collisions") == 0) {
                area->flags |= 0x80;
            } else if (NuStrICmp(parser->word_buffer_ptr, "nopickupgravity") == 0 ||
                       NuStrICmp(parser->word_buffer_ptr, "no_pickup_gravity") == 0) {
                area->flags |= 0x200;
            } else if (NuStrICmp(parser->word_buffer_ptr, "no_gold_brick") == 0) {
                area->flags |= 0x800;
            } else if (NuStrICmp(parser->word_buffer_ptr, "no_completion_points") == 0) {
                area->flags |= 0x2000;
            } else if (NuStrICmp(parser->word_buffer_ptr, "no_freeplay") == 0) {
                area->flags |= 0x1000;
            } else if (NuStrICmp(parser->word_buffer_ptr, "hero_area") == 0 || NuStrICmp(parser->word_buffer_ptr, "hero") == 0) {
                area->flags |= 0x4000;
            } else if (NuStrICmp(parser->word_buffer_ptr, "villain_area") == 0 || NuStrICmp(parser->word_buffer_ptr, "villain") == 0) {
                area->flags |= 0x8000;
            } else if (NuStrICmp(parser->word_buffer_ptr, "enable_characterbuffergrow") == 0) {
                area->flags |= 0x10000;
            } else if (NuStrICmp(parser->word_buffer_ptr, "disable_characterbuffershrink") == 0) {
                area->flags &= 0xfffdffff;
            } else if (NuStrICmp(parser->word_buffer_ptr, "name_id") == 0 || NuStrICmp(parser->word_buffer_ptr, "name") == 0) {
                area->name_id = (i16)NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buffer_ptr, "text_id") == 0 || NuStrICmp(parser->word_buffer_ptr, "text") == 0) {
                area->text_id = (i16)NuFParGetInt(parser);
                if (NuFParGetWord(parser) != 0) {
                    area->text_line_count = (u8)abs(NuAToI(parser->word_buffer_ptr));
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "timetrial_time") == 0) {
                area->challenge_trial_time = (u16)NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buffer_ptr, "redbrick_cheat") == 0 ||
                       NuStrICmp(parser->word_buffer_ptr, "redbrick_extra") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    area->cheat = (i8)Cheat_FindByName(parser->word_buffer_ptr);
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "minikits_required") == 0) {
                (*(u8 *)&area->hub_model_list) = (u8)abs(NuFParGetInt(parser));
            }
            continue;
        }

        if (NuStrICmp(parser->word_buffer_ptr, "area_start") == 0 && area_count < max_count) {
            in_area = 1;
            area->dir[0] = '\0';
            area->file[0] = '\0';
            area->levels_60[0] = -1;
            area->name_id = -1;
            area->flags = 0x20000;
            area->index = (u8)area_count;
            area->level_count = 0;
            area->cheat = -1;
            area->super_counter_count = 0;
            area->super_counters = 0;
            area->cutscene_character_count = 0;
            area->cutscene_characters = 0;
            area->challenge_trial_time = 0;
            area->episode_index = 0xff;
            area->area_index = 0xff;
            area->s8c = -1;
            area->minikit_id = -1;
            area->true_hero_targets[0] = 0;
            area->true_hero_targets[1] = 0;
            area->text_id = -1;
            area->text_line_count = 1;
            area->player_model_list = 0;
        }
    }

    NuFParDestroy(parser);
    if (area_count > 0) {
        buffer->void_ptr = (void *)area;
        if (count_out != 0) {
            *count_out = area_count;
        }
        for (index = 0; index < area_count; ++index) {
            if (area_base[index].challenge_trial_time == 0) {
                if ((area_base[index].flags & 0x104) == 4) {
                    area_base[index].challenge_trial_time = g_unk00935f18;
                } else if ((area_base[index].flags & 0x10) != 0) {
                    area_base[index].challenge_trial_time = g_unk00935f1c;
                }
            }
            if (area_base[index].cheat != -1) {
                Cheat_SetArea(area_base[index].cheat, index);
            }
        }
        return (area_data_s *)area_base;
    }
    Unk_005e8370(path);
    return 0;
}

struct AreaResident005e8c90 {
    i16 character_id; // 0x00
    u8 b2;            // 0x02
    u8 flags;         // 0x03
};

extern "C" i32 AREACOUNT;
i32 CharIDFromName(char *name);

void FUN_005e8c90(variptr_u *buffer) {
    char path[0x100];
    i32 i;
    AREADATA_s *area;
    if (ADataList == NULL) {
        return;
    }
    buffer->addr = (buffer->addr + 3) & ~3u;
    area = (AREADATA_s *)ADataList;
    for (i = 0; i < AREACOUNT; i++, area++) {
        area->player_model_list = NULL;
        if (area->flags & 2) {
            continue;
        }
        NuStrCpy(path, "levels\\");
        NuStrCat(path, area->dir);
        NuStrCat(path, "\\");
        NuStrCat(path, area->file);
        NuStrCat(path, ".txt");
        NUFPAR *parser = NuFParCreate(path);
        if (parser == NULL) {
            continue;
        }
        i32 count = 0;
        while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buffer_ptr, "character") == 0 && NuFParGetWord(parser) != 0) {
                i32 id = CharIDFromName(parser->word_buffer_ptr);
                if (id != -1 && NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buffer_ptr, "resident") == 0) {
                    if (area->player_model_list == NULL) {
                        area->player_model_list = (struct APICHARACTERMODELLIST_s *)buffer->void_ptr;
                    }
                    ((AreaResident005e8c90 *)area->player_model_list)[count].character_id = id;
                    ((AreaResident005e8c90 *)area->player_model_list)[count].b2 = 1;
                    ((AreaResident005e8c90 *)area->player_model_list)[count].flags = 0;
                    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buffer_ptr, "expendable") == 0) {
                        ((AreaResident005e8c90 *)area->player_model_list)[count].flags |= 1;
                    }
                    count++;
                }
            }
        }
        NuFParDestroy(parser);
        if (count > 0) {
            ((AreaResident005e8c90 *)area->player_model_list)[count].character_id = -1;
            buffer->void_ptr = &((AreaResident005e8c90 *)area->player_model_list)[count + 1];
        }
    }
    buffer->addr = (buffer->addr + 3) & ~3u;
}

// from lb1 gameapi/unk_005fa140.cpp
struct area_data_s *Area_FindByName(char *name, i32 *indexDest) {
    if (name != 0) {
        for (i32 i = 0; i < AREACOUNT; i++) {
            if (NuStrICmp(ADataList[i].file, name) == 0) {
                if (indexDest != 0) {
                    *indexDest = i;
                }
                return &ADataList[i];
            }
        }
    }

    if (indexDest != 0) {
        *indexDest = -1;
    }

    return 0;
}

LEVELDATA *Area_FindNextPlayLevel(i32 level_index) {
    i32 area_index;
    i32 area_level_index;

    area_index = LDataList[level_index].area_index;
    area_level_index = LDataList[level_index].area_level_index;
    if (area_index != -1) {
        const i32 last = ADataList[area_index].level_count - 1;

        for (; area_level_index < last; ++area_level_index) {
            const i32 next = ADataList[area_index].levels[area_level_index];

            if ((LDataList[next].flags & (LEVEL_INTRO | LEVEL_MIDTRO | LEVEL_OUTRO)) == 0) {
                return &LDataList[next];
            }
        }
    }
    return &LDataList[level_index];
}

typedef struct SUPERCOUNTER_PICKUP {
    u8 pad0[0x14];
    char name[8];   // 0x14
    char gizmo[16]; // 0x1c
    i16 level;      // 0x2c
    i16 character;  // 0x2e
    u8 at_object;   // 0x30
    i8 area;        // 0x31
    u8 pad32[2];
} SUPERCOUNTER_PICKUP;

typedef struct SUPERCOUNTER {
    SUPERCOUNTER_PICKUP pickups[10];
    u16 count;     // 0x208
    u16 collected; // 0x20a
    u8 field_20c;  // 0x20c
    u8 field_20d;  // 0x20d
    u8 field_20e;  // 0x20e
    u8 processed_flags;
} SUPERCOUNTER;

// from lb1 gameapi/supercounter_unk.cpp
void SuperCounterConfig_Reset(SUPERCOUNTER *counter) {
    memset(counter, 0, sizeof(SUPERCOUNTER));
    counter->field_20c = 0xff;
    counter->field_20d = 0xff;
    counter->field_20e = 0xff;
}

i32 CharIDFromName(char *name);

// from lb1 gameapi/supercounter_unk.cpp
i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser) {
    i32 index;
    if (NuStrICmp(parser->word_buffer_ptr, "supercounter_end") == 0) {
        return (counter->count > 0) + 1;
    }
    if (NuStrICmp(parser->word_buffer_ptr, "pickup") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 8) {
            NuStrCpy((*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].name, parser->word_buffer_ptr);
            (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].level = -1;
            (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].character = -1;
            (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].gizmo[0] = 0;
            (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].at_object = 1;
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buffer_ptr, "in_level") == 0) {
                    if (NuFParGetWord(parser) != 0 && (struct LEVELDATA_s *)Level_FindByName(parser->word_buffer_ptr, &index) != 0) {
                        (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].level = index;
                    }
                } else if (NuStrICmp(parser->word_buffer_ptr, "draw_at_gizmo") == 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 16) {
                        NuStrCpy((*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].gizmo, parser->word_buffer_ptr);
                        (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].at_object = 0;
                    }
                } else if (NuStrICmp(parser->word_buffer_ptr, "draw_at_obj") == 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 16) {
                        NuStrCpy((*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].gizmo, parser->word_buffer_ptr);
                        (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].at_object = 1;
                    }
                } else if (NuStrICmp(parser->word_buffer_ptr, "character") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        (*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].character =
                            CharIDFromName(parser->word_buffer_ptr);
                    }
                }
            }
            if ((*(SUPERCOUNTER_PICKUP(*)[25]) & counter->pickups)[counter->count].level == -1) {
                return 0;
            }
            counter->count++;
        }
    } else if (NuStrICmp(parser->word_buffer_ptr, "colour") == 0) {
        counter->field_20c = NuFParGetInt(parser);
        counter->field_20d = NuFParGetInt(parser);
        counter->field_20e = NuFParGetInt(parser);
    } else if (NuStrICmp(parser->word_buffer_ptr, "all_together") == 0) {
        counter->processed_flags |= 1;
    }
    return 0;
}

i32 CharIDFromName(char *name);

typedef struct SUPERCOUNTER_5e91a0 {
    SUPERCOUNTER_PICKUP pickups[25];
    u16 count;
    u16 collected;
    u8 field_518;
    u8 field_519;
    u8 field_51a;
    u8 pad51b;
} SUPERCOUNTER_5e91a0;

void SuperCounters_Reset(i32 area_index) {
    if (area_index != -1) {
        i32 index;

        if (ADataList[area_index].super_counters != NULL) {
            for (index = 0; index < ADataList[area_index].super_counter_count; ++index) {
                ADataList[area_index].super_counters[index].collected_count = 0;
            }
        }
    }
}

AREA_SUPERCOUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO *world, AREA_SUPERCOUNTER_PICKUP **pickup_out) {
    if (world->area != NULL && world->area->super_counters != NULL) {
        AREA_SUPERCOUNTER *counter = world->area->super_counters;
        for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index, ++counter) {
            AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
            for (i32 pickup_index = 0; pickup_index < counter->pickup_count; ++pickup_index, ++pickup) {
                if (pickup->level_index == world->level_idx && NuStrICmp(pickup->name, name) == 0) {
                    if (pickup_out != NULL) {
                        *pickup_out = pickup;
                    }
                    return counter;
                }
            }
        }
    }

    if (pickup_out != NULL) {
        *pickup_out = NULL;
    }
    return NULL;
}

void SuperCounters_ResetProcessed(WORLDINFO *world) {
    i32 index;

    if (world->area != NULL && world->area->super_counters != NULL) {
        for (index = 0; index < world->area->super_counter_count; ++index) {
            world->area->super_counters[index].processed_flags &= (u8)~2;
        }
    }
}

struct Area005e9a90 { // size 0x210
    u8 pad0[0x208];
    u16 max;   // 0x208
    u16 count; // 0x20a
    u8 pad20c[0x210 - 0x20c];
};

struct AreaSave005e9a90 {
    u16 found; // 0x00
    u8 complete : 1;
    u8 pad3;
};

void FUN_005e9a90(Area005e9a90 *area, AreaSave005e9a90 *save, i32 count) {
    if (area == NULL || save == NULL || count < 1) {
        return;
    }
    for (i32 i = 0; i < count; i++, area++, save++) {
        if (save->complete) {
            area->count = area->max;
        } else {
            area->count = 0;
            if (save->found & 1) {
                area->count = 1;
            }
            if (save->found & 2) {
                area->count++;
            }
            if (save->found & 4) {
                area->count++;
            }
            if (save->found & 8) {
                area->count++;
            }
            if (save->found & 0x10) {
                area->count++;
            }
            if (save->found & 0x20) {
                area->count++;
            }
            if (save->found & 0x40) {
                area->count++;
            }
            if (save->found & 0x80) {
                area->count++;
            }
            if (save->found & 0x100) {
                area->count++;
            }
            if (save->found & 0x200) {
                area->count++;
            }
            if (area->count > area->max) {
                area->count = area->max;
            }
        }
    }
}

// from lb1 gameapi/supercounter_unk.cpp
void SuperCounters_TurnOffChars(char *base, u16 *mask, i32 count) {
    if (base == NULL || mask == NULL || count < 1) {
        return;
    }
    SUPERCOUNTER *counter = (SUPERCOUNTER *)base;
    for (i32 k = 0; k < count; k++, counter++, mask += 2) {
        for (i32 i = 0; i < counter->count; i++) {
            if (mask[i / 16] & (1 << (i % 16))) {
                i32 v = counter->pickups[i].character;
                if (v != -1) {
                    for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
                        if ((((GameObject_s *)Obj)[j].flags1fc & 1) && ((GameObject_s *)Obj)[j].type15b0 == v) {
                            ((GameObject_s *)Obj)[j].flags1fc &= ~1u;
                            ((GameObject_s *)Obj)[j].flags1fc &= ~0x1000u;
                        }
                    }
                }
            }
        }
    }
}

extern "C" void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, u8 red, u8 green, u8 blue, f32 scale);

// from lb1 gameapi/supercounter_unk.cpp
i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base, char *mask, i32 count) {
    if (pos == NULL || id1 == -1 || id3 == -1 || base == NULL || mask == NULL || count < 1) {
        return 0;
    }
    for (i32 k = 0; k < count; k++, base += 0x210, mask += 4) {
        if (*(u16 *)(base + 0x20a) < *(u16 *)(base + 0x208)) {
            for (i32 i = 0; i < *(u16 *)(base + 0x208); i++) {
                if (*(i16 *)(base + 0x2e + i * 0x34) == id1 && *(i16 *)(base + 0x2c + i * 0x34) == id3) {
                    u16 *m = (u16 *)mask;
                    if (m == NULL || !(m[i / 16] & (1 << (i % 16)))) {
                        *(u16 *)(base + 0x20a) = *(u16 *)(base + 0x20a) + 1;
                        m[i / 16] |= (u16)(1 << (i % 16));
                        if (*(u16 *)(base + 0x20a) >= *(u16 *)(base + 0x208)) {
                            *(u16 *)(base + 0x20a) = *(u16 *)(base + 0x208);
                            mask[2] |= 1;
                        }
                        AddGameMsgCount(pos, *(u16 *)(base + 0x20a), *(u16 *)(base + 0x208), *(u8 *)(base + 0x20c), *(u8 *)(base + 0x20d),
                                        *(u8 *)(base + 0x20e), 0.75f);
                        GameAudio_PlaySfx(0x64, NULL, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

struct SUPERCOUNTERSAVE {
    u16 data[2];
};

// from lb1 gameapi/supercounter_unk.cpp
void SuperCounters_CompleteAll(SUPERCOUNTER *counters, SUPERCOUNTERSAVE *save, i32 count) {
    if (counters == NULL || save == NULL || count < 1) {
        return;
    }
    for (i32 i = 0; i < count; i++, counters++, save++) {
        counters->collected = counters->count;
        *(u8 *)&save->data[1] |= 1;
        save->data[0] = 0xffff;
    }
}

struct SCElem51c {
    u8 gap0[0x20a - 0x0];
    u16 f20a;
    u8 pad20c[0x210 - 0x20c];
};

struct SCArea {
    u8 gap0[0x83 - 0x0];
    u8 count;
    SCElem51c *elems;
    u8 pad88[0xac - 0x88];
};

extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

struct SCMsg {
    u8 pad0[0x28];
    f32 f28;
    u8 b2c;
    u8 b2d;
    u8 pad2e[6];
    u8 b34;
    u8 pad35;
    u16 f36;
};
struct GIZAIMESSAGESYS_s;
extern "C" struct GIZAIMESSAGE_s *CheckGizAIMessage(struct GIZAIMESSAGESYS_s *sys, char const *name, struct GIZAIMESSAGE_s *message);

// from lb1 gameapi/supercounter_unk.cpp
void SuperCounter_CreateAIMessages(i32 area, i32 level, u8 *counter, u16 *save, i32 n) {
    char buf[0x40];
    if (level != -1 && counter != 0 && save != 0 && n >= 1) {
        for (i32 k = 0; k < n; k++) {
            u8 *c = counter + k * 0x210;
            i32 found = 0;
            i32 i = 0;
            if (*(u16 *)(c + 0x208) > 0) {
                u8 *p = c + 0x2e;
                do {
                    if (area != -1) {
                        for (i32 j = 0; j < *((u8 *)((SCArea *)ADataList) + area * 0xac + 0x81) && found == 0; j++) {
                            if (((i16 *)((u8 *)((SCArea *)ADataList) + 0x60))[area * 0x56 + j] == *(i16 *)(p - 2)) {
                                found = 1;
                            }
                        }
                    }
                    i16 id = *(i16 *)p;
                    if (id != -1 && (found != 0 || *(i16 *)(p - 2) == level)) {
                        f32 f = 0.0f;
                        if (save != 0) {
                            if ((1 << (i % 16)) & save[i / 16]) {
                                f = 1.0f;
                            }
                        }
                        NuSPrintf(buf, "supercount_%s", *(char **)((char *)CDataList + (i16)id * 0x48 + 0xc));
                        if (NuStrLen(buf) + 5 >= 0x20) {
                            buf[26] = 0;
                        }
                        SCMsg *m = (SCMsg *)CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, buf, 0);
                        if (m != 0) {
                            m->f36 |= 1;
                            m->f28 = f;
                            m->b2c = 0;
                            m->b2d = 1;
                            m->b34 = 2;
                        }
                    }
                    i++;
                    p += 0x34;
                } while (i < *(u16 *)(c + 0x208));
            }
            save += 2;
        }
    }
}

struct APICHARACTERMODELLIST_s {
    i16 model_id; // 0x0
    u8 load;      // 0x2
    u8 pad3;
};

struct EXTRAMODEL_s;

struct EXTRAMODEL_s {
    i16 *required; // 0x00
    i32 type;      // 0x04
    i16 *list;     // 0x08
};
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GameCharData005ea090 { // size 0x1cc
    u8 pad0[0x1a0];
    i8 movement_type; // 0x1a0
    u8 pad1a1[0x1cc - 0x1a1];
};

// from lb1 gameapi/unk_005fa110.cpp
extern void *GCDataList;

static void AddToModelList(APICHARACTERMODELLIST_s *list, i32 *count, i32 max, i32 id, i32 type, EXTRAMODEL_s *extra, u8 flag) {
    i32 index;
    i32 sel;
    i16 *m;
    i16 *e;
    i16 v;

    if (InModelList((struct apicharactermodellist_s *)list, id, &index) != 0) {
        if (type == 2) {
            list[index].load = (u8)type;
        }
    } else if (*count < max) {
        list[*count].model_id = (i16)id;
        list[*count].load = (u8)type;
        (*(u8 *)((u8 *)&list[*count] + 0x3)) = flag;
        *count = *count + 1;
        list[*count].model_id = -1;
    }
    if (extra != 0 && list != ((struct APICHARACTERMODELLIST_s *)Area_PlayerModelList) && type != 0) {
        sel = -1;
        for (; (m = extra->required) != 0 || extra->type != -1; extra++) {
            if ((e = extra->list) != 0 && (v = *e) != -1) {
                if (m != 0) {
                    if (*m != -1 && id == *m) {
                        sel = v;
                    }
                } else if (((GameCharData005ea090 *)GCDataList)[id].movement_type == extra->type) {
                    sel = v;
                }
                if (sel != -1 && *count < max) {
                    if (InModelList((struct apicharactermodellist_s *)list, sel, 0) == 0) {
                        list[*count].model_id = (i16)sel;
                        list[*count].load = (u8)type;
                        (*(u8 *)((u8 *)&list[*count] + 0x3)) = 2;
                        *count = *count + 1;
                        list[*count].model_id = -1;
                    }
                }
            }
        }
    }
}

struct AreaConfigView {
    char dir[0x40];
    char file[0x20];
    i16 levels[0xe];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x83 - 0x82];
    u8 super_counter_count;
    void *super_counters;
    u16 timetrial_time; // 0x88
    u8 pad8a[0x8c - 0x8a];
    i16 area_music;
    u8 pad8e[0x90 - 0x8e];
    i32 story_coins;    // 0x90
    i32 freeplay_coins; // 0x94
    u8 pad98[0x9b - 0x98];
    u8 alternative_count;
    void *alternatives;
    u8 pada0[0xac - 0xa0];
};

struct AreaAlternative {
    i16 character;
    i16 alternative;
};

struct NuMusic {
    struct Track {
        char *filenames[2];
        char *ident;
        i32 file_indexes[2];
        u32 clazz;
        f32 *entry_times;
        i32 entry_count;
        i32 entry_index;
        f32 start_offset;
        i32 pitch;
        f32 duck_volume;
        f32 duck_fade;
        f32 attenuation;
        u32 flags;

        void ManageEntryTime();
        void SetEntryTime(f32 time);
    };

    struct Voice {
        i32 stream_index;
        Track *tracks[2];
        i32 track_sub[2];
        i32 track_index;
        i32 status;
        f32 gain;
        u8 pad20[4];
        f32 last_volume;
        f32 fade_rate;
        f32 play_time;
        u32 flags_word;

        void SetStatusFn(i32 new_status, i32 tag);
        i32 Load(Track *track, i32 subtrack);
        i32 Cue();
        i32 Play();
        i32 Unload();
    };

    struct Album {
        char *name;
        struct Track *tracks_source;
        i32 tracks_count;
        Track *tracks[6];

        Track *GetTrack(u32 class_mask);
        i32 GetTracks(u32 class_mask, Track **out_tracks);
        void Initialise();
    };

    struct Album *albums;
    i32 album_count;
    struct Track *tracks;
    i32 track_count;
    f32 *indexes;
    i32 index_count;
    i32 pitch_default;
    struct Album *current_album;
    struct Track *current_track;
    char current_path[0x100];
    u8 strict;
    u8 pad125[3];
    char *string_pool_start;
    char *string_pool_end;
    Voice voices[2];
    f32 master_volume;
    f32 fader_current;
    f32 fader_target;
    f32 fader_rate;
    f32 duck_gain;
    f32 duck_current;
    f32 duck_rate;
    f32 class_volumes[6];
    f32 global_attenuation;
    i32 track_index;
    char *language;
    struct Album *album;
    struct nusound_filename_info_s *fileinfo;
    i32 file_count;

    NuMusic();
    ~NuMusic();

    void InitVoiceManager();
    char *RemovePath(char *path);
    char *FindString(const char *str);
    char *AllocString(const char *str);
    void SubstituteString(char *dst, char *src, char *find, char *subst);
    i32 FindOrCreateSoundFile(struct nusound_filename_info_s *files, i32 *count, const char *name, i32 streaming, i32 pitch);
    void BuildSoundTable(VARIPTR *cursor, VARIPTR end);
    void InitData(const char *file, VARIPTR *cursor, VARIPTR end);
    i32 Initialise(const char *file, char *language, VARIPTR *cursor, VARIPTR end);

    static void GlobalParseErrorFn(struct nufpar_s *parser);
    static void TrackParseErrorFn(struct nufpar_s *parser);
    void ParseTrack(i32 track_class, struct nufpar_s *parser);

    void xIndex(struct nufpar_s *parser);
    void xNoDuck(struct nufpar_s *parser);
    void xLooping(struct nufpar_s *parser);
    void xNonLooping(struct nufpar_s *parser);
    void xPath(struct nufpar_s *parser);
    void xStrict(struct nufpar_s *parser);
    void xIdent(struct nufpar_s *parser);
    void xNoMusic(struct nufpar_s *parser);
    void xDuck(struct nufpar_s *parser);
    void xAttenuation(struct nufpar_s *parser);
    void xAlbum(struct nufpar_s *parser);
    void xAction(struct nufpar_s *parser);
    void xQuiet(struct nufpar_s *parser);
    void xOverlay(struct nufpar_s *parser);
    void xSignature(struct nufpar_s *parser);
    void xCutscene(struct nufpar_s *parser);
    void xNoMusicC(struct nufpar_s *parser);
    void xGlobalAttenuation(struct nufpar_s *parser);

    static void xsIndex(struct nufpar_s *parser, void *thisptr);
    static void xsNoDuck(struct nufpar_s *parser, void *thisptr);
    static void xsLooping(struct nufpar_s *parser, void *thisptr);
    static void xsNonLooping(struct nufpar_s *parser, void *thisptr);
    static void xsPath(struct nufpar_s *parser, void *thisptr);
    static void xsStrict(struct nufpar_s *parser, void *thisptr);
    static void xsIdent(struct nufpar_s *parser, void *thisptr);
    static void xsNoMusic(struct nufpar_s *parser, void *thisptr);
    static void xsDuck(struct nufpar_s *parser, void *thisptr);
    static void xsAttenuation(struct nufpar_s *parser, void *thisptr);
    static void xsAlbum(struct nufpar_s *parser, void *thisptr);
    static void xsAction(struct nufpar_s *parser, void *thisptr);
    static void xsQuiet(struct nufpar_s *parser, void *thisptr);
    static void xsOverlay(struct nufpar_s *parser, void *thisptr);
    static void xsSignature(struct nufpar_s *parser, void *thisptr);
    static void xsCutscene(struct nufpar_s *parser, void *thisptr);
    static void xsNoMusicC(struct nufpar_s *parser, void *thisptr);
    static void xsGlobalAttenuation(struct nufpar_s *parser, void *thisptr);

    void SetFader(f32 target, f32 fade_seconds);
    void SetMasterVolume(f32 volume);
    i32 GetAlbumHandle(const char *name);
    i32 SetAlbum(i32 handle);
    i32 SetAlbum(const char *name);
    static i32 ClassToIX(u32 class_mask);
    const char *ClassToName(u32 class_mask);
    void SetClassVolume(u32 class_mask, f32 volume);
    void Debug(i32 unused, i32 y);
    void GetSoundFiles(struct nusound_filename_info_s **files, i32 *count);
    i32 PauseTrack(u32 class_mask);
    i32 ResumeTrack(u32 class_mask);
    i32 SelectTrackByHandle(u32 class_mask, i32 handle);
    i32 GetTrackHandle(u32 class_mask, const char *name);
    i32 GetStatus(u32 class_mask, i32 *per_class_status);
    i32 SelectTrack(u32 class_mask, const char *name);
    Voice *FindVoiceByTrack(Track *track);
    Voice *FindVoiceByClass(u32 class_mask);
    Voice *FindVoiceByClassAndStatus(u32 class_mask, u32 status);
    Voice *FindIdleVoice();
    i32 StopAll(i32 mode);
    i32 StopTrack(u32 class_mask, i32 fade);
    i32 SetTrackEntryTimeByClass(u32 class_mask, f32 time);
    i32 PlayTrack(u32 class_mask);
    i32 PlayTrack(u32 class_mask, u32 prepare_only);
    i32 PlayTrackI(u32 class_mask, u32 prepare_only);
    i32 CueTrack(u32 class_mask);
    void Process(f32 delta);
    f32 GetDuck();
    static NuMusic *GetPlayer();
    void NoMusic(i32 no_music);
};

typedef struct AreaModelEntry {
    i16 id;
    u8 flag;
    u8 attr;
} AreaModelEntry;

struct EXTRAMODEL_s;
extern APICHARACTERMODELLIST_s Area_StoryModelList[49];

struct AreaLevelLoad {
    i16 level;  // 0x00
    i16 first;  // 0x02
    i16 second; // 0x04
    u8 story : 1;
    u8 freeplay : 1;
};
struct MISSIONDATA_s;
struct MISSIONDATA_s *Mission_Active(MISSIONSYS *ms);
extern MISSIONSYS *MissionSys;
void NuMemCpy(void *destination, const void *source, u32 count);
int qrand(void);

struct MISSIONDATA_s {
    i16 find_character;   // 0x00
    i16 level;            // 0x02
    i16 name_id;          // 0x04
    i16 text_id;          // 0x06
    i32 bounty;           // 0x08
    i32 alternate_bounty; // 0x0c
    u16 time;             // 0x10
    i8 index;             // 0x12
    u8 unknown_13[5];     // 0x13
};
typedef struct MISSIONDATA_s MISSIONDATA;
extern i16 Area_PlayerIDList[10];
i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser);
extern i32 g_unk00ace944;
extern NuMusic music_man;

struct GIZAIMESSAGE_s {
    NULISTLNK links;     // 0x00
    char name[0x20];     // 0x08
    f32 value;           // 0x28
    i8 output_values[8]; // 0x2c
    i8 output_count;     // 0x34
    u8 field_0x35;       // 0x35
    u16 flags;           // 0x36
};

// from lb1 gameapi/unk_005fa110.cpp

extern variptr_u characterbuffer_ptr;

// from lb1 gameapi/unk_005fa110.cpp
extern "C" void Area_Configure(i32 area, i32 param, struct AREA_EXTRA_MODEL *extra_models, i16 *s) {
    struct EXTRAMODEL_s *models = (struct EXTRAMODEL_s *)extra_models;
    i32 index;
    i32 level_index;
    Area_PlayerModelCount = 0;
    ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->model_id = -1;
    Area_StoryModelCount = 0;
    Area_StoryModelList->model_id = -1;
    Area_FreePlayModelCount = 0;
    ((APICHARACTERMODELLIST_s *)Area_FreePlayModelList)->model_id = -1;
    Area_MissionModelCount = 0;
    ((APICHARACTERMODELLIST_s *)Area_MissionModelList)->model_id = -1;
    ((AreaLevelLoad *)LevelLoad)->level = -1;
    LevelLoadCount = 0;

    if (area != -1) {
        AreaMusic = ((AreaConfigView *)ADataList)[area].area_music;
        ((AreaConfigView *)ADataList)[area].super_counters = 0;
        ((AreaConfigView *)ADataList)[area].super_counter_count = 0;
        ((AreaConfigView *)ADataList)[area].alternatives = 0;
        ((AreaConfigView *)ADataList)[area].alternative_count = 0;
    } else {
        AreaMusic = -1;
    }

    if (Mission_Active(MissionSys) != 0 && ((struct mission_sys_s *)MissionSys)->character_count > 0) {
        i16 mission_characters[48];
        NuMemCpy(mission_characters, ((struct mission_sys_s *)MissionSys)->character_ids,
                 ((struct mission_sys_s *)MissionSys)->character_count * sizeof(i16));
        const u8 shuffle_count = ((struct mission_sys_s *)MissionSys)->character_count;
        if (shuffle_count > 2) {
            for (index = 0; index < shuffle_count * 3; ++index) {
                const i32 first = qrand() / (0xffff / ((struct mission_sys_s *)MissionSys)->character_count + 1);
                const i32 second = (qrand() / (0xffff / (((struct mission_sys_s *)MissionSys)->character_count - 1) + 1) + first) %
                                   ((struct mission_sys_s *)MissionSys)->character_count;
                const i16 held = mission_characters[first];
                mission_characters[first] = mission_characters[second];
                mission_characters[second] = held;
            }
        }
        for (index = 0; index < ((struct mission_sys_s *)MissionSys)->character_count; ++index) {
            if (Area_MissionModelCount < 0x30) {
                ((APICHARACTERMODELLIST_s *)Area_MissionModelList)[Area_MissionModelCount].model_id = mission_characters[index];
                ((APICHARACTERMODELLIST_s *)Area_MissionModelList)[Area_MissionModelCount].load = 1;
                ++Area_MissionModelCount;
            }
            if (Area_PlayerModelCount < 8) {
                ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[Area_PlayerModelCount].model_id = mission_characters[index];
                ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[Area_PlayerModelCount].load = 1;
                ++Area_PlayerModelCount;
            }
        }
        if (Area_MissionModelCount < 0x30) {
            ((APICHARACTERMODELLIST_s *)Area_MissionModelList)[Area_MissionModelCount].model_id =
                ((struct MISSIONDATA_s *)((struct mission_sys_s *)MissionSys)->active_mission)->find_character;
            ((APICHARACTERMODELLIST_s *)Area_MissionModelList)[Area_MissionModelCount].load = 1;
            ++Area_MissionModelCount;
        }
        ((APICHARACTERMODELLIST_s *)Area_MissionModelList)[Area_MissionModelCount].model_id = -1;
    }

    char path[128];
    if (area != -1) {
        NuStrCpy(path, "levels\\");
        NuStrCat(path, ((AreaConfigView *)ADataList)[area].dir);
        NuStrCat(path, "\\");
        NuStrCat(path, ((AreaConfigView *)ADataList)[area].file);
        NuStrCat(path, ".txt");
    } else {
        NuStrCpy(path, "levels\\");
        NuStrCat(path, ((struct level_data_s *)LDataList)[param].dir);
        NuStrCat(path, "\\");
        NuStrCat(path, ((struct level_data_s *)LDataList)[param].name);
        NuStrCat(path, ".txt");
    }

    NUFPAR *fp = NuFParCreate(path);
    if (fp == 0) {
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->model_id = s[0];
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->load = 1;
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].model_id = s[1];
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].load = 1;
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[2].model_id = -1;
        Area_PlayerModelCount = 2;
        Area_StoryModelList->model_id = ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->model_id;
        Area_StoryModelList->load = 1;
        Area_StoryModelList[1].model_id = ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].model_id;
        Area_StoryModelList[1].load = 1;
        Area_StoryModelList[2].model_id = -1;
        Area_StoryModelCount = 2;
        Area_PlayerIDList[0] = ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->model_id;
        Area_PlayerIDList[1] = ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].model_id;
        Area_PlayerIDList[2] = -1;
        return;
    }

    SUPERCOUNTER counters[10];
    AreaAlternative alternatives[16];
    i32 in_counter = 0;
    i32 counter_count = 0;
    i32 alternative_count = 0;
    while (NuFParGetLine(fp) != 0) {
        if (NuFParGetWord(fp) == 0) {
            continue;
        }
        if (in_counter != 0) {
            i32 result = SuperCounterConfig_ParseLine(&counters[counter_count], fp);
            if (result != 0) {
                if (result == 2) {
                    ++counter_count;
                }
                in_counter = 0;
            }
        } else if (NuStrICmp(fp->word_buffer_ptr, "supercounter_start") == 0) {
            if (counter_count < 10) {
                SuperCounterConfig_Reset(&counters[counter_count]);
                in_counter = 1;
            }
        } else if (NuStrICmp(fp->word_buffer_ptr, "character") == 0) {
            if (NuFParGetWord(fp) == 0) {
                continue;
            }
            const i32 character_id = CharIDFromName(fp->word_buffer_ptr);
            if (character_id == -1 || NuFParGetWord(fp) == 0) {
                continue;
            }
            if (NuStrICmp(fp->word_buffer_ptr, "player") == 0) {
                if (Area_MissionModelCount == 0) {
                    AddToModelList(((APICHARACTERMODELLIST_s *)Area_PlayerModelList), &Area_PlayerModelCount, 8, character_id, 1, models,
                                   0);
                }
                AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30, character_id, 1, models, 0);
            } else if (NuStrICmp(fp->word_buffer_ptr, "resident") == 0) {
                u8 flags = 0;
                if (NuFParGetWord(fp) != 0 && NuStrICmp(fp->word_buffer_ptr, "expendable") == 0) {
                    flags = 1;
                }
                AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30, character_id, 1, models, 0);
                AddToModelList(((APICHARACTERMODELLIST_s *)Area_FreePlayModelList), &Area_FreePlayModelCount, 0x30, character_id, 1, models,
                               flags);
                AddToModelList(((APICHARACTERMODELLIST_s *)Area_MissionModelList), &Area_MissionModelCount, 0x30, character_id, 1, models,
                               0);
            } else if (NuStrICmp(fp->word_buffer_ptr, "cutscene") == 0) {
                i32 add = 1;
                i32 load_type = 0;
                while (NuFParGetWord(fp) != 0) {
                    if (NuStrICmp(fp->word_buffer_ptr, "load_anims_anyway") == 0) {
                        load_type = 2;
                    } else if (g_unk00ace944 != 0 && NuStrICmp(fp->word_buffer_ptr, "alternative") == 0) {
                        if (NuFParGetWord(fp) != 0) {
                            const i32 other = CharIDFromName(fp->word_buffer_ptr);
                            if (other != -1 && InModelList((struct apicharactermodellist_s *)Area_StoryModelList, other, 0) != 0 &&
                                alternative_count < 16) {
                                alternatives[alternative_count].character = (i16)character_id;
                                alternatives[alternative_count].alternative = (i16)other;
                                ++alternative_count;
                                add = 0;
                            }
                        }
                    }
                }
                if (add != 0) {
                    AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30, character_id, load_type, models, 0);
                }
            }
        } else if (NuStrICmp(fp->word_buffer_ptr, "streaming") == 0) {
            if (LevelLoadCount >= 12 || NuFParGetWord(fp) == 0) {
                continue;
            }
            i32 have_level = 0;
            if (NuStrICmp(fp->word_buffer_ptr, "story_only") == 0) {
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].story = 1;
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].freeplay = 0;
                if (NuFParGetWord(fp) != 0) {
                    have_level = 1;
                }
            }
            if (NuStrICmp(fp->word_buffer_ptr, "freeplay_only") == 0) {
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].story = 0;
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].freeplay = 1;
                if (NuFParGetWord(fp) != 0) {
                    have_level = 1;
                }
            } else {
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].story = 1;
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].freeplay = 1;
                have_level = 1;
            }
            if (have_level == 0) {
                continue;
            }
            Level_FindByName(fp->word_buffer_ptr, &level_index);
            if (level_index == -1 || ((struct level_data_s *)LDataList)[level_index].area_index != area) {
                continue;
            }
            for (index = 0; index < LevelLoadCount; ++index) {
                if (((AreaLevelLoad *)LevelLoad)[index].level == level_index) {
                    break;
                }
            }
            if (index != LevelLoadCount) {
                continue;
            }
            ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].level = (i16)level_index;
            if (NuFParGetWord(fp) == 0) {
                continue;
            }
            Level_FindByName(fp->word_buffer_ptr, &level_index);
            if (level_index == -1 || ((struct level_data_s *)LDataList)[level_index].area_index != area) {
                continue;
            }
            ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].first = (i16)level_index;
            ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].second = -1;
            if (NuFParGetWord(fp) != 0) {
                Level_FindByName(fp->word_buffer_ptr, &level_index);
                if (level_index != -1 && ((struct level_data_s *)LDataList)[level_index].area_index == area) {
                    ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].second = (i16)level_index;
                }
            }
            if (((AreaLevelLoad *)LevelLoad)[LevelLoadCount].second == -1) {
                ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].second = ((AreaLevelLoad *)LevelLoad)[LevelLoadCount].first;
            }
            ++LevelLoadCount;
        } else if (area != -1 && NuStrICmp(fp->word_buffer_ptr, "music") == 0) {
            if (NuFParGetWord(fp) != 0) {
                AreaConfigView *area_data = &((AreaConfigView *)ADataList)[area];
                const i32 quiet = music_man.GetTrackHandle(1, fp->word_buffer_ptr);
                const i32 action = music_man.GetTrackHandle(2, fp->word_buffer_ptr);
                const i32 silence = music_man.GetTrackHandle(32, fp->word_buffer_ptr);
                for (index = 0; index < area_data->level_count; ++index) {
                    if ((((struct level_data_s *)LDataList)[area_data->levels[index]].flags & 0xe2) == 2) {
                        ((struct level_data_s *)LDataList)[area_data->levels[index]].music_tracks[0][0] = quiet;
                        ((struct level_data_s *)LDataList)[area_data->levels[index]].music_tracks[1][0] = action;
                        ((struct level_data_s *)LDataList)[area_data->levels[index]].music_tracks[2][0] = silence;
                        ((struct level_data_s *)LDataList)[area_data->levels[index]].music_tracks[0][1] = quiet;
                        ((struct level_data_s *)LDataList)[area_data->levels[index]].music_tracks[1][1] = action;
                        ((struct level_data_s *)LDataList)[area_data->levels[index]].music_tracks[2][1] = silence;
                    }
                }
            }
        } else if (NuStrICmp(fp->word_buffer_ptr, "AIMessage") == 0) {
            if (NuFParGetWord(fp) != 0) {
                GIZAIMESSAGE_s *message = CheckGizAIMessage(((struct GIZAIMESSAGESYS_s *)gizaimessagesys), fp->word_buffer_ptr, 0);
                if (message != 0) {
                    message->flags |= 1;
                    while (NuFParGetWord(fp) != 0) {
                        WORLDINFO_s *output = (WORLDINFO_s *)NuStrIStr(fp->word_buffer_ptr, "output");
                        if (output != 0) {
                            i32 slot = NuAToI((char *)output + 6);
                            if (NuFParGetWord(fp) != 0 && (u32)slot <= 7) {
                                message->output_values[slot] = (i8)NuAToI(fp->word_buffer_ptr);
                                if (slot + 1 > message->output_count) {
                                    message->output_count = (i8)(slot + 1);
                                }
                            }
                        }
                    }
                }
            }
        } else if (area != -1 && NuStrICmp(fp->word_buffer_ptr, "story_coins") == 0) {
            ((AreaConfigView *)ADataList)[area].story_coins = NuFParGetInt(fp);
        } else if (area != -1 && NuStrICmp(fp->word_buffer_ptr, "freeplay_coins") == 0) {
            ((AreaConfigView *)ADataList)[area].freeplay_coins = NuFParGetInt(fp);
        } else if (area != -1 && NuStrICmp(fp->word_buffer_ptr, "timetrial_time") == 0) {
            ((AreaConfigView *)ADataList)[area].timetrial_time = (u16)NuFParGetInt(fp);
        }
    }
    NuFParDestroy(fp);

    if (Area_PlayerModelCount == 0) {
        i32 player_id;
        if (Area_StoryModelList->model_id != -1) {
            player_id = Area_StoryModelList->model_id;
        } else if (((APICHARACTERMODELLIST_s *)Area_FreePlayModelList)->model_id != -1) {
            player_id = ((APICHARACTERMODELLIST_s *)Area_FreePlayModelList)->model_id;
        } else {
            player_id = s[0];
        }
        if (player_id != -1) {
            ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->model_id = (i16)player_id;
            ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->load = 0;
            ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].model_id = (i16)player_id;
            ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].load = 0;
            ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[2].model_id = -1;
            Area_PlayerModelCount = 2;
        }
    } else if (Area_PlayerModelCount == 1) {
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].model_id = ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)->model_id;
        ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[1].load = 1;
        Area_PlayerModelCount = 2;
    }

    ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[Area_PlayerModelCount].model_id = -1;
    Area_StoryModelList[Area_StoryModelCount].model_id = -1;
    ((APICHARACTERMODELLIST_s *)Area_FreePlayModelList)[Area_FreePlayModelCount].model_id = -1;
    ((APICHARACTERMODELLIST_s *)Area_MissionModelList)[Area_MissionModelCount].model_id = -1;
    for (index = 0; index < Area_PlayerModelCount; ++index) {
        Area_PlayerIDList[index] = ((APICHARACTERMODELLIST_s *)Area_PlayerModelList)[index].model_id;
    }
    Area_PlayerIDList[index] = -1;

    if (area != -1) {
        if (counter_count > 0) {
            characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 3) & ~3u;
            ((AreaConfigView *)ADataList)[area].super_counters = (void *)characterbuffer_ptr.addr;
            NuMemCpy(((AreaConfigView *)ADataList)[area].super_counters, counters, counter_count * sizeof(SUPERCOUNTER));
            ((AreaConfigView *)ADataList)[area].super_counter_count = (u8)counter_count;
            characterbuffer_ptr.addr += counter_count * sizeof(SUPERCOUNTER);
        }
        if (alternative_count > 0) {
            characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 3) & ~3u;
            ((AreaConfigView *)ADataList)[area].alternatives = (void *)characterbuffer_ptr.addr;
            NuMemCpy(((AreaConfigView *)ADataList)[area].alternatives, alternatives, alternative_count * sizeof(AreaAlternative));
            ((AreaConfigView *)ADataList)[area].alternative_count = (u8)alternative_count;
            characterbuffer_ptr.addr += alternative_count * sizeof(AreaAlternative);
        }
    }
}

void Unk_InlineUser_005ea090(APICHARACTERMODELLIST_s *list, i32 *count, i32 max, i32 id, i32 type, EXTRAMODEL_s *extra, u8 flag) {
    AddToModelList(list, count, max, id, type, extra, flag);
    AddToModelList(list, count, max, id + 1, type + 1, extra, flag + 1);
}

struct AreaExtraModel {
    i16 *model_list; // 0x0
    i32 type;        // 0x4
    i16 *extra_id;   // 0x8
};

extern APICHARACTERMODELLIST_s Area_StoryModelList[49];

#define AreaList ((AreaConfigView *)ADataList)
struct MISSIONDATA_s *Mission_Active(MISSIONSYS *ms);
extern MISSIONSYS *MissionSys;

struct AreaMissionData {
    i16 find_character;
};

struct AreaMissionSys {
    u32 pad0;
    struct AreaMissionData *mission; // 0x4
    u8 pad8[0x1f - 8];
    u8 party_count; // 0x1f
    i16 party[1];   // 0x20
};

void NuMemCpy(void *destination, const void *source, u32 count);
int qrand(void);
extern i16 Area_PlayerIDList[10];

extern i32 g_unk00acb7e4;

extern NuMusic music_man;

struct gizaimessage_s {
    NULISTLNK links;     // 0x00
    char name[0x20];     // 0x08
    f32 value;           // 0x28
    i8 output_values[8]; // 0x2c
    i8 output_count;     // 0x34
    u8 field_0x35;
    u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};
struct NuPadUnk006dd5b0;

void Area_ShuffleModelList(AreaModelEntry *list, i32 count);
extern variptr_u characterbuffer_ptr;

extern NUGSCN *big_icon_scene;
extern NUGSCN *area_scene;
extern NUGSCN *vehicle_scene;
i32 Customiser_GetUnk005f2aa0(void);
void CustomiserFlushMaterials(void);
void FUN_005f60b0(struct CustOwner00612c20 *owner);
void IconScenes_Dump(void);
void CharScenes_AreaDump(void);
void Particles_DumpAreaPage(void);

// from lb1 gameapi/unk_005fa140.cpp
void DumpAreaData(i32 mode, i32) {
    if (big_icon_scene != 0) {
        NuGScnRemove(big_icon_scene);
    }
    big_icon_scene = 0;
    if (area_scene != 0) {
        NuGScnRemove(area_scene);
    }
    area_scene = 0;
    if (vehicle_scene != 0) {
        NuGScnRemove(vehicle_scene);
    }
    vehicle_scene = 0;
    if (Customiser_GetUnk005f2aa0() == 1) {
        CustomiserFlushMaterials();
    } else if (Customiser_GetUnk005f2aa0() == 2) {
        FUN_005f60b0(0);
    }
    IconScenes_Dump();
    CharScenes_AreaDump();
    APIDumpCharacterModels(mode);
    Particles_DumpAreaPage();
}

i32 AreaFromMiniKitID(i32 id) {
    i32 index;
    for (index = 0; index < AREACOUNT; ++index) {
        if (ADataList[index].minikit_id == id) {
            return index;
        }
    }
    return -1;
}

struct AreaBuildUpSave {
    u8 true_hero_complete[2];
    u8 pad2[0x10 - 0x2];
};

// from lb1 gameapi/unk_005fa140.cpp
void Areas_CompleteAllBuildUps(AreaBuildUpSave *save) {
    if (save == NULL) {
        return;
    }
    for (i32 i = 0; i < AREACOUNT; ++i) {
        save[i].true_hero_complete[0] = 1;
        save[i].true_hero_complete[1] = 1;
    }
}

extern "C" {
    NEW_MINI_PIECE NewMiniPiece[10] = {0};
    AREA_GLOBALS AreaGlobals = {0};
    AREA_DATA *ADataList = 0;
    i32 AREACOUNT = 0;
}

extern "C" struct LEVELSAVE_s *Game_LevelSave;

extern "C" i32 SuperCounter_AnyCollected(AREA_SUPERCOUNTER *counter, WORLDINFO *world) {
    AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
    i32 index;
    i32 saved;
    LEVELSAVE_s *save;
    for (index = 0; index < counter->pickup_count; ++index, ++pickup) {
        if (world->area_index != -1) {
            for (saved = 0; saved < AreaGlobals.new_minikit_count; ++saved) {
                if (NewMiniPiece[saved].level == pickup->level_index && NuStrICmp(NewMiniPiece[saved].name, pickup->name) == 0) {
                    return 1;
                }
            }
        }
        if (Game_LevelSave != NULL) {
            save = &Game_LevelSave[pickup->level_index];
            for (saved = 0; saved < save->minikit_count; ++saved) {
                if (NuStrICmp(save->minikit_names[saved], pickup->name) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Append to areas.cpp; native573780316 +5738c0295. */

extern "C" AREA_SUPERCOUNTER *SuperCounters_FindPickup(WORLDINFO *world, void *gizmo, NUVEC *position, void *output_pointer) {
    AREA_SUPERCOUNTER_PICKUP **output = (AREA_SUPERCOUNTER_PICKUP **)output_pointer;
    if (world->area != NULL && world->area->super_counters != NULL) {
        AREA_SUPERCOUNTER *counter = world->area->super_counters;
        f32 closest = 1000000000.0f;
        AREA_SUPERCOUNTER *found_counter = NULL;
        AREA_SUPERCOUNTER_PICKUP *found_pickup = NULL;
        for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index, ++counter) {
            AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
            for (i32 index = 0; index < counter->pickup_count; ++index, ++pickup) {
                if (pickup->level_index == world->level_idx && pickup->gizmo == gizmo) {
                    if (pickup->position_gizmo == NULL) {
                        if (output != NULL) {
                            *output = pickup;
                        }
                        return counter;
                    }
                    NUVEC *draw_position = GizmoGetPos(world->gizmo_sys, pickup->position_gizmo);
                    if (draw_position != NULL) {
                        f32 distance = NuVecDistSqr(position, draw_position, NULL);
                        if (distance < closest) {
                            closest = distance;
                            found_counter = counter;
                            found_pickup = pickup;
                        }
                    }
                }
            }
        }
        if (output != NULL) {
            *output = found_pickup;
        }
        return found_counter;
    }
    if (output != NULL) {
        *output = NULL;
    }
    return NULL;
}

struct SCGizmoPickup {
    u8 pad0[0x8 - 0x0];
    nuvec_s position;
    u8 pad14[0x17 - 0x14];
    u8 flags;
    u8 pad18[0x1b - 0x18];
};

i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION *socket_position);

struct SCPickupView {
    u8 pad0[4];
    void *position_gizmo;
    u8 position_special[1];
};

struct SCCounterView {
    u8 gap0[0x208 - 0x0];
    u16 pickup_count;
    u16 collected_count;
    u8 red, green, blue;
    u8 pad20f[0x210 - 0x20f];
};

struct SCWorldView {
    u8 gap0[0x2ad8 - 0x0];
    void *gizmo_sys;
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, u8 red, u8 green, u8 blue, f32 scale);

// from lb1 gameapi/supercounter_unk.cpp
void SuperCounter_ActivateGizmoPickup(void *gizmo, SCGizmoPickup *gizmo_pickup) {
    nuvec_s position;
    if (Players_AveragePos(&position, NULL) == 0) {
        position = GameCam->position;
    }
    SCPickupView *pickup;
    SCCounterView *counter = (SCCounterView *)SuperCounters_FindPickup(WORLD, gizmo, &position, (u8 **)&pickup);
    if (counter != NULL) {
        gizmo_pickup->flags &= ~6;
        if (counter->collected_count < counter->pickup_count) {
            ++counter->collected_count;
            if (counter->collected_count == counter->pickup_count) {
                gizmo_pickup->flags |= 6;
            }
            nuvec_s *message_position;
            void *special;
            if (pickup->position_gizmo != NULL) {
                message_position = (nuvec_s *)GizmoGetPos((GIZMOSYS *)((SCWorldView *)WORLD)->gizmo_sys, (GIZMO *)pickup->position_gizmo);
            } else if (special = &pickup->position_special, NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
                message_position = NuSpecialGetDrawPos((nuhspecial_s *)special);
            } else {
                message_position = &gizmo_pickup->position;
            }
            AddGameMsgCount(message_position, counter->collected_count, counter->pickup_count, counter->red, counter->green, counter->blue,
                            0.75f);
            GameAudio_PlaySfx(0x64, NULL, 0, 0);
        }
    }
}

extern "C" void SuperCounters_FixUpGizmos(WORLDINFO *world) {
    if (world->area == NULL || world->area->super_counters == NULL) {
        return;
    }
    for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index) {
        AREA_SUPERCOUNTER_PICKUP *pickup = world->area->super_counters[counter_index].pickups;
        for (i32 index = 0; index < world->area->super_counters[counter_index].pickup_count; ++index, ++pickup) {
            pickup->gizmo = GizmoFindByName(world->gizmo_sys, -1, pickup->name);
            pickup->position_gizmo = NULL;
            memset(&pickup->position_special, 0, sizeof(pickup->position_special));
            if (pickup->position_name[0] != '\0') {
                if (pickup->use_special == 0) {
                    pickup->position_gizmo = GizmoFindByName(world->gizmo_sys, -1, pickup->position_name);
                } else {
                    NuSpecialFind(world->current_gscn, &pickup->position_special, pickup->position_name, 1);
                }
            }
        }
    }
}
