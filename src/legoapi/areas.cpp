// legoapi/areas.cpp: ported from saga-pc.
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

struct AreaExtraModel {
    i16 *model_list; // 0x0
    i32 type;        // 0x4
    i16 *extra_id;   // 0x8
};

struct APICHARACTERMODELLIST_s {
    i16 model_id; // 0x0
    u8 load;      // 0x2
    u8 pad3;
};

extern APICHARACTERMODELLIST_s Area_StoryModelList[49];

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
    u16 challenge_trial_time;
    u8 pad8a[0x8c - 0x8a];
    i16 area_music;
    u8 pad8e[0x90 - 0x8e];
    i32 freeplay_coins_90;
    i32 story_coins;

    union {
        struct {
            u8 pad98[0x9b - 0x98];
            u8 alternative_count;
        };

        i32 freeplay_coins;
    };

    void *alternatives;
    u8 pada0[0xa8 - 0xa0];
    f32 icon_scale;
};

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

struct AreaAlternative {
    i16 character;
    i16 alternative;
};

void AddToModelList(APICHARACTERMODELLIST_s *list, i32 *count, i32 max, i32 id, i32 type, AreaExtraModel *extra, u8 flag);
extern i32 g_unk00acb7e4;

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

typedef struct AreaModelEntry {
    i16 id;
    u8 flag;
    u8 attr;
} AreaModelEntry;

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
}
extern "C" {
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
