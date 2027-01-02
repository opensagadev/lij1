// legoapi/episodes.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/world/levels/episode.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/numem.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}

extern "C" {
    EPISODEDATA *EDataList = 0;
    i32 EPISODECOUNT = 0;
}

struct EpisodeRec {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
};

struct EpNufpar {
    char pad0[0x910];
    char *word;
};

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);

struct EpArea {
    char pad0[0x7c];
    u32 flags;
};

typedef struct AREADATA_s {
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
    u8 index;  // 0x80
    u8 pad81[0xb8 - 0x81];
} AREADATA;

AREADATA *Area_FindByName(char *name, i32 *indexDest);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/unk_00648950.cpp
// The empty report function: variadic, and its callers keep ecx across it.
void Unk_0061f8e0(...) {
}

// from lb1 gameapi/unk_00648920.cpp
EPISODEDATA *Episodes_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out) {
    nufpar_s *parser = NuFParCreate(path);
    EPISODEDATA *episode_base;
    EPISODEDATA *episode;
    i32 episode_count;
    i32 in_episode;

    if (parser == 0) {
        Unk_0061f8e0(path);
        if (count_out != 0) {
            *count_out = 0;
        }
        return 0;
    }

    buffer->addr = (buffer->addr + 3) & ~3u;
    episode_base = (EPISODEDATA *)buffer->void_ptr;
    episode = episode_base;
    episode_count = 0;
    in_episode = 0;

    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (parser->word_buf[0] == '\0') {
            continue;
        }

        if (in_episode) {
            if (NuStrICmp(parser->word_buf, "episode_end") == 0) {
                in_episode = 0;
                if (episode->area_count > 0) {
                    episode_count++;
                    episode++;
                }
            } else if (NuStrICmp(parser->word_buf, "area") == 0) {
                if (episode->area_count < 10 && NuFParGetWord(parser) != 0) {
                    AREADATA_s *area;
                    i32 area_index;
                    i32 i;
                    i32 j;
                    i32 found;

                    area = Area_FindByName(parser->word_buf, &area_index);
                    if (area_index != -1) {
                        for (i = 0; i < episode->area_count; i++) {
                            if (episode->area_ids[i] == area_index) {
                                break;
                            }
                        }

                        if (i == episode->area_count) {
                            found = 0;
                            for (i = 0; found == 0 && i < episode_count; i++) {
                                for (j = 0; found == 0 && j < episode_base[i].area_count; j++) {
                                    if (episode_base[i].area_ids[j] == area_index) {
                                        found = 1;
                                        break;
                                    }
                                }
                            }

                            if (found == 0) {
                                episode->area_ids[episode->area_count] = (i16)area_index;
                                episode->area_count++;
                                if ((area->flags & 6) == 0) {
                                    episode->regular_areas++;
                                }
                            }
                        }
                    }
                }
            } else if (NuStrICmp(parser->word_buf, "name_id") == 0) {
                episode->name_id = (i16)NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buf, "text_id") == 0) {
                episode->text_id = (i16)NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buf, "hero_episode") == 0 || NuStrICmp(parser->word_buf, "hero") == 0) {
                episode->unknown_001b |= 1;
            } else if (NuStrICmp(parser->word_buf, "villain_episode") == 0 || NuStrICmp(parser->word_buf, "villain") == 0) {
                episode->unknown_001b |= 2;
            }
        } else if (NuStrICmp(parser->word_buf, "episode_start") == 0 && episode_count < max_count) {
            in_episode = 1;
            episode->name_id = -1;
            episode->text_id = -1;
            episode->area_count = 0;
            episode->index = (u8)episode_count;
            episode->unknown_001b = 0;
        }
    }

    NuFParDestroy(parser);
    if (episode_count > 0) {
        buffer->void_ptr = episode;
        if (count_out != 0) {
            *count_out = episode_count;
        }
        return episode_base;
    }
    Unk_0061f8e0(path);
    return 0;
}

i32 Episode_ContainsArea(i32 area_id, i32 *area_index) {
    i32 i;
    i32 j;
    for (i = 0; i < EPISODECOUNT; ++i) {
        EPISODEDATA *episode = &EDataList[i];
        for (j = 0; j < episode->area_count; ++j) {
            if (episode->area_ids[j] == area_id) {
                if (area_index != NULL) {
                    *area_index = j;
                }
                return i;
            }
        }
    }
    if (area_index != NULL) {
        *area_index = -1;
    }
    return -1;
}

struct Unk0061fcd0Obj {
    char pad0[4];
    i16 ids[10];
    u8 count;
};

struct Unk00648d80Area {
    u8 gap0[0x40 - 0x0];
    char name[0x20];
    i16 levels[14];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x88 - 0x82];
    u16 time_trial_time;
    u8 pad8a[0xac - 0x8a];
};

extern "C" AREADATA_s *ADataList;

struct AreaSaveEntry00648de0 {
    u8 story_complete;
    u8 freeplay_complete;
    u8 complete;
    char done;
    u8 pad4[0x5 - 0x4];
    u8 minikit_count;
    u8 minikit_complete;
    u8 red_brick_complete : 1;
    u8 challenge_complete : 1;
    u8 pad8[0xc - 0x8];
    f32 time_trial_time; // 0xc
};

// from lb1 gameapi/unk_00648950.cpp
i32 FUN_0061fcd0(Unk0061fcd0Obj *o, u32 mask, u32 value) {
    i32 i;
    for (i = 0; i < o->count; i++) {
        Unk00648d80Area *a = &((Unk00648d80Area *)ADataList)[o->ids[i]];
        if ((a->flags & mask) == value) {
            return a->index;
        }
    }
    return -1;
}

extern struct AREASAVE_s *Game_AreaSave;

// from lb1 gameapi/unk_00648920.cpp
extern "C" i32 Episode_IsComplete(EPISODEDATA *episode, i32 *count_out) {
    i32 count = 0;
    if (episode != NULL && Game_AreaSave != NULL) {
        for (i32 i = 0; i < episode->regular_areas; i++) {
            if (((AreaSaveEntry00648de0 *)Game_AreaSave)[episode->area_ids[i]].done != 0) {
                count++;
            }
        }
        if (count_out != NULL) {
            *count_out = count;
        }
        if (count != episode->regular_areas) {
            return 0;
        }
        return 1;
    }
    return 0;
}

i32 Episodes_CountComplete(void) {
    i32 count = 0;
    for (i32 i = 0; i < EPISODECOUNT; ++i) {
        if (Episode_IsComplete(&EDataList[i], NULL) != 0) {
            ++count;
        }
    }
    return count;
}

extern "C" {}

extern "C" i32 Episode_FindByArea(i32 area) {
    for (i32 episode = 0; episode < EPISODECOUNT; ++episode) {
        for (i32 i = 0; i < EDataList[episode].area_count; ++i) {
            if (EDataList[episode].area_ids[i] == area) {
                return episode;
            }
        }
    }
    return -1;
}

typedef struct AREASAVE_s {
    u8 done[2]; // 0x0
    u8 pad2[0x6 - 0x2];
    u8 minikit_complete; // 0x6
    u8 pad7[0x10 - 0x7];
} AREASAVE_s;

extern AREASAVE_s *Game_AreaSave;
extern i32 EpCompleteCount;
extern i32 EpCompleteTotal;
extern i32 EpMiniKitCount;
extern i32 EpMiniKitTotal;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
extern i32 EpBuildUpCount;
extern i32 EpBuildUpTotal;
extern i32 EpStoryBuildUpCount;
extern i32 EpStoryBuildUpTotal;
extern i32 EpFreePlayBuildUpCount;
extern i32 EpFreePlayBuildUpTotal;
extern i32 EpRedBrickCount;
extern i32 EpRedBrickTotal;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 EpisodeGoldBrickForSuperStory;

struct EpSaveEntry0061fe70 {
    u8 pad0[0x8 - 0x0];
    u8 superstory_complete;
    u8 pad9[0xc - 0x9];
};
extern struct EPISODESAVE_s *EpisodeSave;

struct EpLevelEntry {
    i16 name_id;
    i16 text_id;
    i16 levels[10];
    u8 level_count;
    u8 gap19[0x1b - 0x19];
    u8 flags;
};

extern i32 EpisodeGoldBrickForSuperBonus;
extern i32 g_unk00aab2fc;
extern i32 g_unk00aab2e4;
extern i32 g_unk00aab2e8;
extern i32 g_unk00aab2e0;
extern i32 g_unk00aab2ec;
extern i32 g_unk00aab2f8;

// from lb1 gameapi/unk_00648950.cpp
i32 Episode_CountOpenAreas(i32 episode_index, i32 area_index) {
    AreaSaveEntry00648de0 *saves = (AreaSaveEntry00648de0 *)Game_AreaSave;
    i32 open = 0;
    EpCompleteCount = EpCompleteTotal = 0;
    EpMiniKitCount = EpMiniKitTotal = 0;
    EpCharKitCount = EpCharKitTotal = 0;
    EpBuildUpCount = EpBuildUpTotal = 0;
    EpStoryBuildUpCount = EpStoryBuildUpTotal = 0;
    EpFreePlayBuildUpCount = EpFreePlayBuildUpTotal = 0;
    EpRedBrickCount = EpRedBrickTotal = 0;
    EpGoldBrickCount = EpGoldBrickTotal = 0;
    if (episode_index < 0 || episode_index >= EPISODECOUNT) {
        return 0;
    }
    if (EpisodeGoldBrickForSuperStory != 0) {
        EpGoldBrickTotal = 1;
        if ((EpSaveEntry0061fe70 *)EpisodeSave != 0 && ((EpSaveEntry0061fe70 *)EpisodeSave)[episode_index].superstory_complete != 0) {
            EpGoldBrickCount = 1;
        }
    }
    for (i32 i = 0; i < ((EpLevelEntry *)EDataList)[episode_index].level_count; ++i) {
        i32 id = ((EpLevelEntry *)EDataList)[episode_index].levels[i];
        if (area_index != -1 && id != area_index) {
            continue;
        }
        if ((((Unk00648d80Area *)ADataList)[id].flags & 0x62) != 0) {
            continue;
        }
        if ((((Unk00648d80Area *)ADataList)[id].flags & 0x100) != 0) {
            if (EpisodeGoldBrickForSuperBonus != 0) {
                ++EpGoldBrickTotal;
                if (saves[i].done != 0) {
                    ++EpGoldBrickCount;
                }
            }
            continue;
        }
        if ((((Unk00648d80Area *)ADataList)[id].flags & 4) != 0) {
            if (g_unk00aab2fc != 0) {
                ++EpGoldBrickTotal;
                if (saves[id].time_trial_time < (f32)((Unk00648d80Area *)ADataList)[id].time_trial_time) {
                    ++EpGoldBrickCount;
                }
            }
            continue;
        }
        AreaSaveEntry00648de0 *save = &saves[id];
        ++EpCompleteTotal;
        EpMiniKitTotal += 10;
        if (save->complete != 0) {
            ++open;
        }
        if (g_unk00aab2e4 != 0) {
            ++EpGoldBrickTotal;
        }
        if (save->done != 0) {
            ++EpCompleteCount;
            if (g_unk00aab2e4 != 0) {
                ++EpGoldBrickCount;
            }
        }
        if ((((Unk00648d80Area *)ADataList)[id].flags & 0x10) == 0) {
            continue;
        }
        if (g_unk00aab2e8 != 0) {
            ++EpGoldBrickTotal;
            if (save->minikit_complete != 0) {
                ++EpGoldBrickCount;
            }
        }
        EpMiniKitCount += save->minikit_count;
        if (g_unk00aab2e0 != 0) {
            EpBuildUpTotal += 2;
            if (g_unk00aab2ec != 0) {
                EpGoldBrickTotal += 2;
            }
            if (save->story_complete != 0) {
                ++EpBuildUpCount;
                ++EpStoryBuildUpCount;
                if (g_unk00aab2ec != 0) {
                    ++EpGoldBrickCount;
                }
            }
            if (save->freeplay_complete != 0) {
                ++EpStoryBuildUpCount;
                ++EpBuildUpCount;
                if (g_unk00aab2ec != 0) {
                    ++EpGoldBrickCount;
                }
            }
        } else {
            ++EpBuildUpTotal;
            if (g_unk00aab2ec != 0) {
                ++EpGoldBrickTotal;
            }
            if (save->story_complete != 0 || save->freeplay_complete != 0) {
                ++EpBuildUpCount;
                if (g_unk00aab2ec != 0) {
                    ++EpGoldBrickCount;
                }
            }
        }
        ++EpRedBrickTotal;
        if (save->red_brick_complete) {
            ++EpRedBrickCount;
        }
        ++EpCharKitTotal;
        if (g_unk00aab2f8 != 0) {
            ++EpGoldBrickTotal;
        }
        if (save->challenge_complete) {
            ++EpCharKitCount;
            if (g_unk00aab2f8 != 0) {
                ++EpGoldBrickCount;
            }
        }
    }
    return open;
}

extern "C" {}
