// gameapi/cutscene_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>

typedef struct nufpar_s NUFPAR;

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

struct CUTSCENEPLAYEROBJ_s {
    nuhspecial_s special; // 0x00
    u8 flags;             // 0x0c: 1 show, 2 hide, 4 anim end
    u8 padd[3];
};

struct instnugcutscene_s {
    u8 pad0[0x18];
    NUMTX matrix; // 0x18
    u8 pad58[0x88 - 0x58];
    u32 flags88; // 0x88: 2 playing, 8 loop
    u8 pad8c[0x90 - 0x8c];
    f32 current_frame; // 0x90
    u8 pad94[0x98 - 0x94];
    f32 rate; // 0x98
};

struct CUTINFO_s {
    void *scene;                        // 0x00
    struct instnugcutscene_s *instance; // 0x04
    char name[0x40];                    // 0x08
    CUTSCENEPLAYEROBJ_s *state_entries; // 0x48
    u8 state_count;                     // 0x4c
    u8 unknown_4d;
    u8 pad4e;
    u8 end_flags;          // 0x4f
    u32 flags;             // 0x50
    f32 instance_frame;    // 0x54: the instance's frame at the last update
    f32 previous_frame;    // 0x58
    f32 current_frame;     // 0x5c
    f32 frames_per_second; // 0x60
    f32 burnout_threshold; // 0x64
    f32 burnout_intensity; // 0x68
    f32 burnout_flare;     // 0x6c
    f32 near_clip;         // 0x70

    struct {
        i16 id;   // 0x00
        u8 flags; // 0x02
        u8 pad3;
        f32 frame;   // 0x04
        f32 x, y, z; // 0x08
    } sfx[6];        // 0x74

    u16 far_clip;          // 0xec
    u16 map_overlay_count; // 0xee

    struct CUTSCENEMAPOVERLAY_s {
        f32 start_time;     // 0x00
        f32 end_time;       // 0x04
        i32 start_location; // 0x08
        i32 end_location;   // 0x0c
        f32 fade_time;      // 0x10
        f32 max_alpha;      // 0x14
    } *map_overlays;        // 0xf0

    i16 goto_level;           // 0xf4
    i16 skip_level;           // 0xf6
    i16 suit_character;       // 0xf8
    u8 linked_audio;          // 0xfa
    u8 blob_shadow_alpha;     // 0xfb
    u8 blob_shadow_fadenear;  // 0xfc
    u8 blob_shadow_fadefar;   // 0xfd
    u8 reflect_range;         // 0xfe
    i8 render_group;          // 0xff
    char door_name[0x10];     // 0x100
    char next_cutscene[0x40]; // 0x110

    struct CUTINFO_texanim_s {
        f32 frame;           // 0x00
        i32 index;           // 0x04
    } texture_animations[4]; // 0x150

    struct {
        f32 time, r, g, b;
    } fades[2]; // 0x170

    u8 fade_type[2];     // 0x190
    u16 subtitle_count;  // 0x192
    void *subtitle_data; // 0x194
    i32 music_handle;    // 0x198
    f32 stop_debris;     // 0x19c
    f32 unknown_1a0;     // 0x1a0, cleared on start, read by CS_fade_factor
    f32 fade_up_time;    // 0x1a4
    f32 fade_down_time;  // 0x1a8
};

static CUTINFO_s *CS_CutInfo;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern void *g_unk00ace880;

void CS_playonce(NUFPAR *parser) {
    CS_CutInfo->end_flags |= 1;
}

void CS_nextcutscene_inplayablelevel(NUFPAR *parser) {
    CS_CutInfo->end_flags |= 2;
}

#include "lb1/legogame/leveldata_unk.h"

struct CS_WORLDINFO_s {
    u8 pad0[0x140];
    struct nugscn_s *current_gscn; // 0x140
};

static CS_WORLDINFO_s *CS_worldinfo;

extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);
extern VARIPTR *CS_buffptr;

void CS_map_overlay(NUFPAR *fp) {
    if (CS_CutInfo->map_overlays == 0) {
        CS_CutInfo->map_overlays = (CUTINFO_s::CUTSCENEMAPOVERLAY_s *)CS_buffptr->addr;
    }
    CUTINFO_s::CUTSCENEMAPOVERLAY_s *overlay = &CS_CutInfo->map_overlays[CS_CutInfo->map_overlay_count];
    overlay->start_time = 0.0f;
    overlay->end_time = 0.0f;
    overlay->start_location = -1;
    overlay->end_location = -1;
    overlay->fade_time = 0.0f;
    overlay->max_alpha = 0.0f;
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "start_location") == 0) {
            overlay->start_location = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "end_location") == 0) {
            overlay->end_location = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "start_time") == 0) {
            overlay->start_time = NuFabs(NuFParGetFloat(fp));
        } else if (NuStrICmp(fp->word_buf, "end_time") == 0) {
            overlay->end_time = NuFabs(NuFParGetFloat(fp));
        } else if (NuStrICmp(fp->word_buf, "fade_time") == 0) {
            overlay->fade_time = NuFabs(NuFParGetFloat(fp));
        } else if (NuStrICmp(fp->word_buf, "max_alpha") == 0) {
            overlay->max_alpha = NuFabs(NuFParGetFloat(fp));
        }
    }
    if (overlay->end_time > overlay->start_time && overlay->fade_time >= 0.0f && overlay->max_alpha > 0.0f &&
        overlay->start_location >= 0 && overlay->end_location >= 0) {
        if (overlay->fade_time * 2.0f > overlay->end_time - overlay->start_time) {
            overlay->fade_time = 0.0f;
        }
        CS_buffptr->addr += sizeof(CUTINFO_s::CUTSCENEMAPOVERLAY_s);
        CS_CutInfo->map_overlay_count++;
    }
}

void CS_cutsceneplayerobj(NUFPAR *fp) {
    if (CS_CutInfo->state_count >= 0x20 || NuFParGetWord(fp) == 0) {
        return;
    }
    if (NuSpecialFind(CS_worldinfo->current_gscn, &CS_CutInfo->state_entries[CS_CutInfo->state_count].special, fp->word_buf, 1) == 0) {
        return;
    }
    CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
    CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "on") == 0) {
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 1;
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
        } else if (NuStrICmp(fp->word_buf, "off") == 0) {
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 2;
        } else if (NuStrICmp(fp->word_buf, "end_anim") == 0 || NuStrICmp(fp->word_buf, "endanim") == 0 ||
                   NuStrICmp(fp->word_buf, "anim_end") == 0 || NuStrICmp(fp->word_buf, "animend") == 0) {
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
            CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 4;
        }
    }
    CS_CutInfo->state_count++;
}

typedef CUTINFO_s CUTINFO;

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct cutsys_s {        // size 0xc
    CUTINFO **records;   // 0x0
    i32 count;           // 0x4
    u32 *character_bits; // 0x8
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct cutsys_s CUTSYS;

struct CutLoadEnt {
    char pad0[0x40];
    i32 f40;
    char pad44[0xc];
    i32 f50;
    i32 f54;
    u8 f58pad[4];
    u8 flags5c;
    u8 pad5d;
    u8 f5e;
    u8 pad5f;
    u8 f60;
};

struct CutLoadChars {
    CutLoadEnt *characters;
    u16 count;
};

struct CutLoadSys {
    char pad0[0x18];
    CutLoadChars *chars; // 0x18
    i32 **f1c;           // 0x1c
};

i32 CutSceneConfigMissing(char *name);

void *CutSceneFindModel(char *name, i32 flag, i32 *out);

struct CutCharEntry {
    i16 id; // 0x00
    u8 pad2[0x6c - 2];
};

struct CutCharList {
    u8 pad0[0x10];
    i32 count; // 0x10
    u32 pad14;
    CutCharEntry *chars; // 0x18
    i16 *map;            // 0x1c
};

struct CutCharData {
    u8 pad0[0x8];
    char *dir;  // 0x08
    char *name; // 0x0c
    u32 pad10[14];
};

struct CutPlayerName {
    u8 pad0[0xc];
    char *name; // 0x0c
};

struct CutPlayerPad {
    u8 pad0[8];
    i32 pressed; // 0x08
};

struct CutPlayerObj {
    u8 pad0[0x54];
    CutPlayerName *info; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags; // 0x1fc
    u8 pad200[0x112c - 0x200];
    CutPlayerPad *pad; // 0x112c
};

struct CutLevelChar {
    i16 id;
    i16 alt;
};

struct CutLevelChars {
    u8 pad0[0xa3];
    u8 count;           // 0xa3
    CutLevelChar *list; // 0xa4
};

struct CutWorld2 {
    u8 pad0[0x130];
    CutLevelChars *level_chars; // 0x130
    u8 pad134[0x5398 - 0x134];
    CutCharEntry *chars; // 0x5398
    i32 char_count;      // 0x539c
};

extern "C" CutCharList *apicharsys;
extern "C" CutCharData *CDataList;
extern "C" CutPlayerObj *Player[8];

static void *CutSceneFindModel(char *name, i32 flag, i32 *out) {
    CutWorld2 *world = (CutWorld2 *)CS_worldinfo;
    i32 i;
    if (out != NULL) {
        *out = -1;
    }
    if (flag != 0) {
        for (i = 0; i < apicharsys->count; i++) {
            if (NuStrICmp(name, CDataList[apicharsys->chars[i].id].name) == 0) {
                if (out != NULL) {
                    *out = apicharsys->chars[i].id;
                }
                return &apicharsys->chars[i];
            }
        }
        if (world != NULL) {
            for (i = 0; i < world->char_count; i++) {
                if (NuStrICmp(name, CDataList[world->chars[i].id].name) == 0) {
                    if (out != NULL) {
                        *out = world->chars[i].id;
                    }
                    return &world->chars[i];
                }
            }
            if (world->level_chars != NULL && world->level_chars->list != NULL) {
                for (i = 0; i < world->level_chars->count; i++) {
                    if (NuStrICmp(name, CDataList[world->level_chars->list[i].id].name) == 0) {
                        i32 idx = apicharsys->map[world->level_chars->list[i].alt];
                        if (idx != -1) {
                            if (out != NULL) {
                                *out = apicharsys->chars[idx].id;
                            }
                            return &apicharsys->chars[idx];
                        }
                    }
                }
            }
        }
    } else {
        i32 p = (i32)Player;
        do {
            CutPlayerObj *pl = *(CutPlayerObj **)p;
            if (pl != NULL && (pl->flags & 1) && NuStrICmp(pl->info->name, name) == 0) {
                return pl;
            }
            p += 4;
        } while (p < (i32)&Player[8]);
    }
    return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
static void CutSceneFindCharacterPrivate(CutLoadSys *ls, CUTSYS *sys, CutLoadEnt *e) {
    i32 idx;
    i32 **pp = ls->f1c;
    e->flags5c |= 2;
    e->f50 = (i32)CutSceneFindModel((char *)e->f40, e->flags5c & 2, &idx);
    if (e->f50 == 0) {
        CutSceneConfigMissing((char *)e->f40);
    } else if (idx != -1) {
        sys->character_bits[idx / 32] |= 1 << (idx & 31);
    }
    if (e->f5e != 0 && e->f54 < 0xff) {
        e->f60 = (u8)e->f54;
        e->f54 = e->f54 * 100 + (i32)*pp;
    } else {
        e->f60 = 0xff;
    }
}

static CUTSYS *CS_cutsys;

static void CutScene_FindCharacters(CutLoadSys *scene) {
    CutLoadChars *system = scene->chars;
    for (i32 i = 0; i < system->count; ++i) {
        CutSceneFindCharacterPrivate(scene, CS_cutsys, &system->characters[i]);
    }
}

// from saga-pc legoapi/cutscenes.cpp
void *CutScene_FindInst(CUTSYS *system, char *name) {
    if (system == NULL) {
        return NULL;
    }
    for (i32 index = 0; index < system->count; ++index) {
        if (NuStrICmp(system->records[index]->name, name) == 0) {
            return system->records[index]->instance;
        }
    }
    return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
CUTINFO *CutScene_Find(CUTSYS *system, char *name) {
    i32 index;

    if (system != NULL && name != NULL) {
        for (index = 0; index < system->count; ++index) {
            if (NuStrICmp(system->records[index]->name, name) == 0) {
                return system->records[index];
            }
        }
    }
    return NULL;
}

void NuGCutSceneDestroy(void *);

void instNuGCutSceneDestroy(struct instnugcutscene_s *);
extern void *g_unk00ace8a0[];
extern i32 g_unk00ace914;

struct CutRbDef {
    char pad0[0x40];
    char *name;
    char pad1[0xc];
    void *model;
    char pad2[0x10];
};

struct CutRbDefSys {
    CutRbDef *characters;
    u16 count;
};

struct CutRbState {
    void *model;
    char pad0[0x10];
    u8 flags;
    char pad1[0x0];
};

struct CutRbStateSys {
    CutRbState *characters;
};

struct CutRbScene {
    char pad0[0x18];
    CutRbDefSys *character_system;
};

struct CutRbInst {
    char pad0[0xa4];
    CutRbStateSys *character_instance;
};

struct CutRbInfo {
    CutRbScene *scene;
    CutRbInst *instance;
};

struct CutRbSys {
    CutRbInfo **records;
    i32 count;
};

void CutSceneRebindPlayerCharactersPrivate(CutRbSys *system) {
    if (system == 0) {
        return;
    }
    for (i32 i = 0; i < system->count; ++i) {
        CutRbInfo *cut = system->records[i];
        if (cut->instance != 0) {
            CutRbDefSys *definitions = cut->scene->character_system;
            CutRbStateSys *states = cut->instance->character_instance;
            if (definitions != 0 && states != 0) {
                for (i32 j = 0; j < definitions->count; ++j) {
                    CutRbDef *definition = &definitions->characters[j];
                    CutRbState *state = &states->characters[j];
                    if (state->model == (void *)1) {
                        if ((state->flags & 2) != 0) {
                            state->model = 0;
                        } else {
                            state->model = CutSceneFindModel(definition->name, state->flags & 2, 0);
                        }
                        definition->model = state->model;
                    }
                }
            }
        }
    }
}

typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

struct cut_load_character_s {
    u8 pad0[0x50];
    struct CutEvalObject *model; // 0x50
    u8 pad54[0x5c - 0x54];
    u8 flags; // 0x5c: 2 model only
};

struct CutEvalCharacterInstance {
    struct CutEvalObject *model;
};

struct CutEvalObject {
    u8 pad0[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0xb8 - 0x68];
    NUMTX transform; // 0xb8
};

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask);

void CutScene_EvalCharacter(instnugcutscene_s *owner, void *load, CutEvalCharacterInstance *instance, CUT_LOAD_CHARACTER *character,
                            f32 frame) {
    CutEvalObject *object = 0;
    NUMTX matrix;
    i32 visible;
    if ((character->flags & 2) == 0) {
        object = instance->model;
    }
    NuGCutCharAnimProcess(character, frame, &matrix, &visible, 0, 0, 0, 0, 0);
    instnugcutscene_s *state = owner;
    if ((state->flags88 & 0x80) != 0) {
        NuMtxMul(&matrix, &matrix, &state->matrix);
    }
    if (object != 0) {
        object->transform = matrix;
        object->position = *(NUVEC *)&matrix.m30;
    }
}

static void CutScene_CreateCharacterInstance(CUT_LOAD_CHARACTER *character, CutEvalCharacterInstance *instance) {
    if ((character->flags & 2) != 0) {
        instance->model = character->model;
    }
}

extern "C" void *NewCutScene(void *info, CUTSYS *system, char *name) {
    if (info == NULL) {
        if (system == NULL || name == NULL) {
            return NULL;
        }
        info = CutScene_Find(system, name);
        if (info == NULL) {
            return NULL;
        }
    }
    if (g_unk00ace914 < 8 && !(*(u8 *)(*(i32 *)((char *)info + 4) + 0x88) & 2)) {
        g_unk00ace8a0[g_unk00ace914] = info;
        g_unk00ace914++;
        return info;
    }
    return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
i32 CutScene_PlayingOrRequested(void *cutscene) {
    i32 i;
    if (cutscene != NULL) {
        if (cutscene == g_unk00ace880) {
            return 1;
        }
        for (i = 0; i < g_unk00ace914; i++) {
            if (cutscene == g_unk00ace8a0[i]) {
                return 1;
            }
        }
    } else if (g_unk00ace880 != NULL || g_unk00ace914 != 0) {
        return 1;
    }
    return 0;
}

void instNuGCutSceneStop(struct instnugcutscene_s *);

struct CutsceneHolder_unk {
    int pad0;
    struct instnugcutscene_s *inst;
};

void FUN_006a8240(void *p);

void FUN_005fd5b0(CutsceneHolder_unk *h) {
    if (h != NULL) {
        FUN_006a8240(h->inst);
    }
}

void FUN_005fd5d0(CutsceneHolder_unk *h) {
    if (h != NULL) {
        instNuGCutSceneStop(h->inst);
    }
}

void CutScene_StartAudio(void) {
}

// from saga-pc legoapi/cutscenes.cpp
void CutScenes_Stop(CUTSYS *system) {
    if (system == NULL) {
        return;
    }
    for (i32 i = 0; i < system->count; ++i) {
        struct instnugcutscene_s *instance = system->records[i]->instance;
        if (instance != NULL) {
            instNuGCutSceneStop(instance);
        }
    }
}

// from saga-pc legoapi/cutscenes.cpp
void CutScenes_Destroy(CUTSYS *system) {
    i32 i;
    if (system == NULL) {
        return;
    }
    for (i = 0; i < system->count; ++i) {
        if (system->records[i]->instance != NULL) {
            instNuGCutSceneDestroy(system->records[i]->instance);
            system->records[i]->instance = NULL;
        }
    }
    for (i = 0; i < system->count; ++i) {
        if (system->records[i]->scene != NULL) {
            NuGCutSceneDestroy(system->records[i]->scene);
            system->records[i]->scene = NULL;
        }
    }
}
struct AnimHdrView;

typedef struct cut_load_locator_s CUT_LOAD_LOCATOR;

struct cut_load_locator_s {
    u8 pad0[0x40];
    NUVEC pivot; // 0x40
    u8 pad4c[0x50 - 0x4c];
    AnimHdrView *animation; // 0x50
    u8 pad54[0x58 - 0x54];
    u8 flags; // 0x58
};

struct DcoCutScene {
    u8 pad0[4];
    i16 blaster_object_0; // 0x4
    i16 blaster_object_1; // 0x6
};

extern DcoCutScene *CutSceneSys;

void NuAnimData2CalcTime(AnimHdrView *animation, f32 frame, NUANIM_TIME2 *time);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate);

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);

i32 Draw3DObjectMtx(struct WORLDINFO_s *world, i32 object_index, numtx_s *mtx);

extern f32 g_unk00ac16a0;
extern CUTINFO *CutStopInfo;
extern i32 CutSceneWaiting, cutaudiopaused, GAMEDEMO;

// from saga-pc legoapi/cutscenes.cpp
i32 CutScene_IsSkippable(CUTINFO *cut) {
    if (g_unk00ac16a0 == 0.0f && cut != NULL && (cut != CutStopInfo || CutSceneWaiting == 0 || cutaudiopaused == 0)) {
        if (GAMEDEMO != 0) {
            return 0;
        }
        return 0;
    }
    return 0;
}

void LocatorFunction_Blaster(void *owner, void *system, void *instance, CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32 unused) {
    NUANIM_TIME2 time;
    NuAnimData2CalcTime(locator->animation, frame, &time);
    if (NuGCutLocatorIsVisble(locator, frame, &time, 0, 0) == 0) {
        return;
    }
    NUMTX matrix;
    NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
    if ((locator->flags & 4) != 0) {
        NuMtxPreTranslate(&matrix, &locator->pivot);
    }
    if (parent != 0) {
        NuMtxMul(&matrix, &matrix, parent);
    }
    Draw3DObjectMtx(0, CutSceneSys->blaster_object_0, &matrix);
    Draw3DObjectMtx(0, CutSceneSys->blaster_object_1, &matrix);
}

struct CutResetState {
    i32 pad0;
    f32 blend_progress; // 0x4
    u8 pad8[0x14 - 0x8];
    u8 flags;             // 0x14
    u8 current_animation; // 0x15
    u8 pad16[2];
};

struct CutResetStates {
    CutResetState *characters;
};

struct CutResetSystem {
    i32 pad0;
    u16 count; // 0x4
};

struct CutResetScene {
    u8 pad0[0x18];
    CutResetSystem *character_system; // 0x18
};

struct CutResetInstance {
    u8 pad0[0x58];
    CutResetScene *scene; // 0x58
    u8 pad5c[0xa4 - 0x5c];
    CutResetStates *character_instance; // 0xa4
};

void CutScene_ResetCharacters(CutResetInstance *instance) {
    CutResetSystem *system = instance->scene->character_system;
    CutResetStates *states = instance->character_instance;
    for (i32 i = 0; i < system->count; ++i) {
        CutResetState *state = &states->characters[i];
        state->blend_progress = 0;
        state->flags = 0;
        state->current_animation = 0xff;
    }
}
struct GCutscene;

typedef void (*GCutsceneCallback)(void *);

typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);
extern DcoCutScene *CutSceneSys;
extern i32 g_unk00936f18;

void Unk_006a0090(i32 v);

void GCutsceneSetCallback_ad84e0(GCutsceneItemCallback fn);

void GCutsceneSetCallback_ad84e8(GCutsceneCallback fn);

void GCutsceneSetCallback_ad84ec(GCutsceneCallback fn);

void GCutsceneSetCallback_ad84f4(GCutsceneCallback fn);

void GCutsceneSetCallback_ad84f8(GCutsceneCallback fn);

void GCutsceneSetCallback_ad8504(GCutsceneCallback fn);

void CutScene_Cb_005fdb00(int index, GCutscene *cs, float t, i32 paused);

void CutScene_ResetCharacters(void *p);

void CutScene_EvalCharacter(void *p);

void CutScene_Cb_005fd9c0(void *rigid, nuhspecial_s *instance, NUMTX *matrix);
extern int g_cutSceneLoadingInstance_ad84c8;
extern volatile int g_streamCutIssued_ace958;

void bgLoadStreamCutScene_005fd960(void *);

void bgAckStreamCutScene_005fd950(void *);

struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);

void ListMoveAllToFront();

void bgAckStreamCutScene_005fd950(void *param) {
    g_streamCutIssued_ace958 = 0;
}

extern volatile i32 g_unk009d0c24;

void instNuGCutSceneServiceLoad(void);

void bgLoadStreamCutScene_005fd960(void *param) {
    if (g_cutSceneLoadingInstance_ad84c8) {
        CutSceneConfigMissing((char *)g_unk009d0c24);
        instNuGCutSceneServiceLoad();
    }
}

void CutScenes_BGLoadManager() {
    if (g_cutSceneLoadingInstance_ad84c8 != 0 && g_streamCutIssued_ace958 == 0) {
        g_streamCutIssued_ace958 = 1;
        bgPostRequest((void *)bgLoadStreamCutScene_005fd960, (void *)bgAckStreamCutScene_005fd950, 0, 0);
    }
    ListMoveAllToFront();
}

struct CutDrawCharacter { // size 0x64
    u8 pad0[0x48];
    void *face_animation;  // 0x48
    void *extra_animation; // 0x4c
    u8 pad50[0x5c - 0x50];
    u8 flags; // 0x5c: 2 model only, 0x10 shadow, 0x20 reflection
    u8 animation_index;
    u8 locator_count; // 0x5e
    u8 pad5f;
    u8 locator_index; // 0x60
    u8 pad61[3];
};

struct CutDrawCharInst { // size 0x18
    void *model;         // 0x00
    f32 blend_progress;  // 0x04
    u8 pad8[4];
    f32 frame_a;          // 0x0c
    f32 frame_b;          // 0x10
    u8 flags;             // 0x14
    u8 current_animation; // 0x15
    u8 animation_a;       // 0x16
    u8 animation_b;       // 0x17
};

struct CutDrawLocator { // size 0x64
    u8 pad0[0x5a];
    u8 joint_index; // 0x5a
    u8 pad5b[0x64 - 0x5b];
};

struct CutDrawLocatorSys {
    CutDrawLocator *locators;
};

struct CutDrawLocatorInst { // size 0x08
    u32 pad[2];
};

struct CutDrawLocatorInstSys {
    CutDrawLocatorInst *locators;
};

struct CutDrawScene {
    u8 pad0[0x18];
    CutDrawCharacter **characters;     // 0x18
    CutDrawLocatorSys *locator_system; // 0x1c
    u8 pad20[0x41 - 0x20];
    u8 unknown_41; // 0x41
};

struct GCutscene {
    u8 pad0[0x18];
    NUMTX matrix;           // 0x18
    CutDrawScene *cutscene; // 0x58
    u8 pad5c[0x88 - 0x5c];
    u8 flags_88; // 0x88
    u8 pad89[0xa4 - 0x89];
    CutDrawCharInst **character_instance;    // 0xa4
    CutDrawLocatorInstSys *locator_instance; // 0xa8
};

struct numtx_s;

void CutScenes_InitSystem(i32 system) {
    CutSceneSys = (DcoCutScene *)system;
    Unk_006a0090((i32)&g_unk00936f18);
    GCutsceneSetCallback_ad84e0((GCutsceneItemCallback)CutScene_Cb_005fdb00);
    GCutsceneSetCallback_ad84ec((GCutsceneCallback)CutScene_FindCharacters);
    GCutsceneSetCallback_ad84f8((GCutsceneCallback)CutScene_CreateCharacterInstance);
    GCutsceneSetCallback_ad84f4(CutScene_ResetCharacters);
    GCutsceneSetCallback_ad84e8(CutScene_EvalCharacter);
    GCutsceneSetCallback_ad8504((GCutsceneCallback)CutScene_Cb_005fd9c0);
}

void CutSceneConfigMissing(void);
struct WORLDINFO_s;
