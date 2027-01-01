// gameapi/unk_005ff1c0.cpp: ported from lb1.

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
    u8 linked_audio;          // 0xf6
    u8 blob_shadow_alpha;     // 0xf7
    u8 blob_shadow_fadenear;  // 0xf8
    u8 blob_shadow_fadefar;   // 0xf9
    u8 reflect_range;         // 0xfa
    i8 render_group;          // 0xfb
    char door_name[0x10];     // 0xfc
    char next_cutscene[0x40]; // 0x10c

    struct CUTINFO_texanim_s {
        f32 frame;           // 0x00
        i32 index;           // 0x04
    } texture_animations[4]; // 0x14c

    struct {
        f32 time, r, g, b;
    } fades[2]; // 0x16c

    u8 fade_type[2];     // 0x18c
    u16 subtitle_count;  // 0x18e
    void *subtitle_data; // 0x190
    i32 music_handle;    // 0x194
    f32 fade_up_time;    // 0x198
    f32 fade_down_time;  // 0x19c
};

static i32 g_unklb1x00acb75c;
extern "C" void *CutStopInfo;
struct LEVELDATA_s;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhgobj_unk.h"
#include "lb1/gameapi/fade_unk.h"

struct CS_WORLDINFO_s {
    u8 pad0[0x140];
    struct nugscn_s *current_gscn; // 0x140
};

static CS_WORLDINFO_s *CS_worldinfo;

typedef CUTINFO_s CUTINFO;

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct cutsys_s {        // size 0xc
    CUTINFO **records;   // 0x0
    i32 count;           // 0x4
    u32 *character_bits; // 0x8
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct cutsys_s CUTSYS;

struct CutLevelProgress {
    u8 pad0[0x2800];
    u8 flags; // 0x2800
    u8 pad2801[0x2824 - 0x2801];
    u32 progress_state; // 0x2824
};

struct CutWorld {
    u8 pad0[0x120];
    i32 level_index; // 0x120
    i32 area_index;  // 0x124
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    AREADATA *area;                    // 0x130
    CutLevelProgress *level_progress;  // 0x134
    u8 pad138[0x2ac0 - 0x138];
    CUTSYS *cutscene_sys; // 0x2ac0
};

extern "C" i32 PcIsWindowsVistaOrLater(void);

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
    u8 pad0[0x9b - 0x0];
    u8 count;           // 0x9b
    CutLevelChar *list; // 0x9c
};

struct CutWorld2 {
    u8 pad0[0x130 - 0x0];
    CutLevelChars *level_chars; // 0x130
    u8 pad134[0x531c - 0x134];
    CutCharEntry *chars; // 0x531c
    i32 char_count;      // 0x5320
};

extern CutCharList *apicharsys;
extern CutCharData *CDataList;
extern CutPlayerObj *Player[8];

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

extern void *g_unk00ace8a0[];
extern i32 g_unk00ace914;
extern "C" u32 texanimbits;

static void CutSceneResetTextureAnimationsPrivate(CUTINFO *cut) {
    for (i32 i = 0; i < 4; ++i) {
        i32 index = cut->texture_animations[i].index;
        if (index != -1) {
            texanimbits &= ~(1U << index);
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

void CutScene_EvalCharacter(instnugcutscene_s *owner, void *load, CutEvalCharacterInstance *instance, CUT_LOAD_CHARACTER *character,
                            f32 frame);

static i32 CutScenePlayOncePrivate(CutWorld *world, CUTINFO *cut) {
    CUTSYS *system = world->cutscene_sys;
    i16 index = -1;
    if (system != NULL) {
        for (i32 i = 0; i < system->count; ++i) {
            if (system->records[i] == cut) {
                index = i;
            }
        }
        if (world->level_progress != NULL) {
            u32 bit = 1 << index;
            if (index != -1 && (cut->end_flags & 1) != 0 && (world->level_progress->progress_state & bit) != 0) {
                return 1;
            }
            world->level_progress->progress_state |= bit;
        }
    }
    return 0;
}

void instNuGCutSceneStop(struct instnugcutscene_s *);

extern i32 g_unklb1x00acb798;
extern i32 g_unklb1x00acb728;
extern f32 g_unklb1x00aca83c;
extern f32 g_unk00acc918;

extern "C" void DebrisSetRenderGroup(i32 v);

void PcSetFlag009d0cd0(u8 v);

static void SetStopCutFlags(CUTINFO *cut) {
    CUTSTOPGAME = 1;
    CutStopInfo = cut;
    g_unklb1x00acb798 = cut->flags & 2;
    g_unklb1x00acb728 = cut->flags & 4;
    DebrisSetRenderGroup(cut->render_group);
    g_unklb1x00aca83c = 0.0f;
    g_unk00acc918 = 0.0f;
    PcSetFlag009d0cd0(1);
}

// names from saga-pc legoapi/cutscenes/cutscenes.h
typedef struct cut_player_clip_config_s { // size 0x48
    i16 level_id;                         // 0x00
    u8 type;                              // 0x02
    i8 guest_episode;                     // 0x03
    char name[64];                        // 0x04
    i16 text_id;                          // 0x44
    i8 movie;                             // 0x46
    i8 b47;                               // 0x47
} CUT_PLAYER_CLIP_CONFIG;

typedef struct CUT_PLAYER_ACTIVE {  // size 0x28
    CUT_PLAYER_CLIP_CONFIG *clips;  // 0x00
    CUT_PLAYER_CLIP_CONFIG *active; // 0x04
    u16 clip_count;                 // 0x08
    i16 return_door;                // 0x0a
    i16 *clip_text;                 // 0x0c
    i16 *intro_text;                // 0x10
    i16 *midtro_text;               // 0x14
    i16 *outro_text;                // 0x18
    i16 *ending_text;               // 0x1c
    i16 *text20;                    // 0x20
    i16 *text24;                    // 0x24
} CUT_PLAYER_ACTIVE;
extern struct CUT_PLAYER_ACTIVE *CutScenePlayer;
extern "C" f32 FRAMETIME;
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

void CutScene_ResetCharacters(CutResetInstance *instance);

extern i32 g_unklb1x00acb7ac;
struct GCutscene;

typedef void (*GCutsceneCallback)(void *);

typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);

void CutScene_ResetCharacters(void *p);

void CutScene_EvalCharacter(void *p);

void bgLoadStreamCutScene_005fd960(void *);

void bgAckStreamCutScene_005fd950(void *);

void bgAckStreamCutScene_005fd950(void *param);

void bgLoadStreamCutScene_005fd960(void *param);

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

void CutSceneConfigMissing(void);
extern void *g_CutsceneValue_00ace960;

// from saga-pc legoapi/cutscenes.cpp
void CutScenePlayer_Reset(void) {
    if (CutScenePlayer != NULL) {
        CutScenePlayer->active = NULL;
    }
}

void *CutScenePlayer_Active_005ff1e0(void) {
    return g_CutsceneValue_00ace960;
}

i32 CutScenePlayer_GetId_005ff1f0(void) {
    char *p = (char *)g_CutsceneValue_00ace960;
    if (p) {
        return *(u16 *)(p + 8);
    }
    return 0;
}

// from saga-pc legoapi/cutscenes.cpp
void *CutScenePlayer_Active(void) {
    return CutScenePlayer != NULL ? CutScenePlayer->active : NULL;
}

// TCS layout, from saga-pc legoapi/text_tables.h
typedef struct CUT_PLAYER_INST_ANIM {
    u8 unknown_00[0x4c];
    f32 time;
    u32 flags;
} CUT_PLAYER_INST_ANIM;

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

extern "C" f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// from saga-pc legoapi/cutscenes.cpp
void CutScenePlayer_SetObjects(CUTINFO *owner) {
    // MATCH-EXCEPTION: owner->state_entries at each use; a local copy lets VC8
    // pack the end frame into the dead parameter slot.
    i32 i;
    if (CutScenePlayer == NULL || CutScenePlayer->active == NULL) {
        return;
    }
    if (owner->state_entries == NULL) {
        return;
    }
    for (i = 0; i < owner->state_count; ++i) {
        u8 flags = owner->state_entries[i].flags;
        if ((flags & 1) != 0) {
            NuSpecialSetVisibility(&owner->state_entries[i].special, 1);
        } else if ((flags & 2) != 0) {
            NuSpecialSetVisibility(&owner->state_entries[i].special, 0);
        } else if ((flags & 4) != 0) {
            f32 time = NuSpecialGetAnimEndFrame(&owner->state_entries[i].special);
            CUT_PLAYER_INST_ANIM *animation = (CUT_PLAYER_INST_ANIM *)NuSpecialGetInstAnim(&owner->state_entries[i].special);
            if (animation != NULL) {
                animation->flags |= 1;
                animation->time = time;
            }
        }
    }
}

struct CutLCWorld {
    u8 gap0[0x104 - 0x0];
    u32 buffptr;
    void *buffend;
    u8 gap10c[0x531c - 0x10c];
    void *entries;
    i32 entry_count;
};

struct CutLCListEntry {
    i16 id;
    i16 pad;
};

struct CutLCEntry { // size 0x6c
    i16 id;         // 0x00
    u8 flags;       // 0x02
    u8 pad3;
    void *obj; // 0x04
    u32 z8, zc, z10;
    void *poi[20]; // 0x14
    u32 size;      // 0x64
    u32 z68;
};

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern "C" i32 CharIDFromName(char *name);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
extern "C" i32 InStory(void);
NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end);
NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index);
extern "C" void NuFParDestroy(NUFPAR *parser);
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 gameapi/cutscene_unk.cpp
void CutScenes_LoadLevelCharacters(WORLDINFO_s *w, char *buffer, i32 *abort) {
    CutLCWorld *world = (CutLCWorld *)w;
    CutLCListEntry list[17];
    CutLCEntry entries[16];
    char path[0x80];
    i32 id = 0;
    NUFPAR *fp;
    i32 count;
    CutLCEntry *entry;
    world->entries = NULL;
    world->entry_count = 0;
    fp = NuFParCreateMem("cutscenechars", buffer, 0xffff);
    if (fp == NULL) {
        return;
    }
    count = 0;
    list[0].id = -1;
    entry = entries;
    while (NuFParGetLine(fp) != 0) {
        if (abort != NULL && *abort != 0) {
            break;
        }
        if (NuFParGetWord(fp) != 0 && NuStrICmp(fp->word_buf, "cutscene_character") == 0 && NuFParGetWord(fp) != 0) {
            id = CharIDFromName(fp->word_buf);
            if (id != -1 && APICharacterLoaded(id) == 0 && InModelList((APICHARACTERMODELLIST_s *)list, id, NULL) == 0 &&
                (InStory() != 0 || (NuFParGetWord(fp) != 0 && NuStrICmp(fp->word_buf, "always_load") == 0))) {
                u32 start;
                NuStrCpy(path, "chars\\");
                NuStrCat(path, ((CutCharData *)CDataList)[id].dir);
                NuStrCat(path, "\\");
                NuStrCat(path, ((CutCharData *)CDataList)[id].name);
                NuStrCat(path, ".ghg");
                start = world->buffptr;
                world->buffptr = (start + 3) & ~3U;
                entry->obj = ((void *(*)(char *, u32 *, void *))NuGHGRead)(path, &world->buffptr, world->buffend);
                if (entry->obj != NULL) {
                    entry->flags &= 0xfe;
                    entry->id = (i16)id;
                    entry->z8 = 0;
                    entry->zc = 0;
                    entry->z10 = 0;
                    entry->size = world->buffptr - start;
                    entry->z68 = 0;
                    for (i32 i = 0; i < 20; i++) {
                        entry->poi[i] = NuHGobjGetPOI((NUHGOBJ_EVAL *)entry->obj, (u8)i);
                    }
                    list[count].id = (i16)id;
                    count++;
                    entry++;
                    list[count].id = -1;
                }
            }
        }
    }
    NuFParDestroy(fp);
    world->buffptr = (world->buffptr + 3) & ~3U;
    world->entries = (void *)world->buffptr;
    if ((world->entry_count = count) > 0) {
        u32 size = count * sizeof(CutLCEntry);
        PCByteCopy(world->entries, entries, size);
        world->buffptr += size;
    }
}

struct CutsceneEntry_s {
    i16 id; // 0x0
    i16 pad2;
    void *ptr;
    char pad8[0x64];
};

struct CutsceneOwner_s {
    u8 pad0[0x531c - 0x0];
    CutsceneEntry_s *entries;
    i32 count;
};

void NuHGobjDestroy(void *p);

// from lb1 gameapi/cutscene_unk.cpp
void FUN_005ff8f0(CutsceneOwner_s *o) {
    for (i32 i = 0; i < o->count; i++) {
        NuHGobjDestroy(o->entries[i].ptr);
    }
}

extern void (*g_unklb1x00acb7c4)(CUTINFO *);
extern "C" f32 CutBorderScale;
extern i32 g_unk00936d8c;
extern i32 g_unk00ae05dc;
static i32 g_unklb1x00acb784;
extern i32 g_unklb1x00acb7a4;

void Panel_Clear(void);

void PauseGameAudio(i32 ignored);

void SetLinkedCutSceneMusic(void *context, i32 state);

extern "C" void GameFog_Reset(void);

void Unk_006a6100(struct instnugcutscene_s *p);

void instNuGCutSceneStart(struct instnugcutscene_s *instance);

void instNuGCutScenePause(struct instnugcutscene_s *cutscene, i32 paused);

static i32 CutScene_Start(CutWorld *world, CUTINFO *cut) {
    if (cut == NULL || cut->instance == NULL || CutScenePlayOncePrivate(world, cut) != 0) {
        return 0;
    }
    Unk_006a6100(cut->instance);
    if (g_unklb1x00acb7c4 != NULL) {
        g_unklb1x00acb7c4(cut);
    }
    if (CutScenePlayer != NULL && CutScenePlayer->active != NULL) {
        CutScenePlayer_SetObjects(cut);
    }
    f32 rate = cut->frames_per_second * FRAMETIME;
    cut->instance->rate = rate;
    instNuGCutSceneStart(cut->instance);
    if ((cut->flags & 0x200) != 0) {
        cut->instance->flags88 |= 8;
    } else {
        cut->instance->flags88 &= ~8;
    }
    cut->end_flags &= ~4;
    cut->previous_frame = 0.0f;
    cut->current_frame = 0.0f;
    if (cut->music_handle != -1) {
        if (!music_man.SelectTrackByHandle(16, cut->music_handle)) {
            CutSceneConfigMissing((char *)cut->music_handle);
        }
        i32 status = music_man.PlayTrack(16, 0);
        if (!PcIsWindowsVistaOrLater()) {
            music_man.PauseTrack(16);
        }
        g_unk00936d8c = g_unk00ae05dc;
        if (status != 1) {
            CutSceneConfigMissing((char *)status);
        }
        cut->instance->rate = 0.0f;
        if ((cut->flags & 1) != 0 && status == 1) {
            g_unklb1x00acb788 = 1;
            PauseGameAudio(0);
            g_unklb1x00acb75c = 1;
        } else {
            g_unklb1x00acb75c = 0;
        }
    } else {
        PauseGameAudio(0);
        SetLinkedCutSceneMusic(cut->instance, cut->linked_audio != 0 ? 13 : 11);
        rate = cut->frames_per_second * FRAMETIME;
        cut->instance->rate = rate;
        if ((cut->flags & 1) == 0) {
            return 1;
        }
        g_unklb1x00acb788 = 0;
        g_unklb1x00acb75c = 0;
    }
    if ((cut->flags & 1) == 0) {
        return 1;
    }
    Panel_Clear();
    i32 i;
    for (g_unklb1x00acb784 = i = 0; i < world->cutscene_sys->count; ++i) {
        if ((world->cutscene_sys->records[i]->instance->flags88 & 2) != 0) {
            if (world->cutscene_sys->records[i] != cut && world->cutscene_sys->records[i]->instance != NULL &&
                (world->cutscene_sys->records[i]->flags & 1) != 0) {
                world->cutscene_sys->records[i]->instance->rate = 0.0f;
                instNuGCutSceneStop(world->cutscene_sys->records[i]->instance);
            } else {
                world->cutscene_sys->records[i]->instance->rate = 0.0f;
                instNuGCutScenePause(world->cutscene_sys->records[i]->instance, 1);
            }
        }
    }
    SetStopCutFlags(cut);
    CutBorderScale = 1.0f;
    g_unklb1x00acb7ac = 1;
    g_unklb1x00acb7a4 = 0;
    GameFog_Reset();
    CutSceneResetTextureAnimationsPrivate(cut);
    return 1;
}

void CutScenes_Start(CutWorld *world) {
    for (i32 i = 0; i < g_unk00ace914; ++i) {
        CutScene_Start(world, (CUTINFO *)g_unk00ace8a0[i]);
    }
    g_unk00ace914 = 0;
}

struct Unk61d8d0Table {
    char *entries;
    char *cur;
    u16 count;
    u8 padA;
};

extern LEVELDATA *NewLData;

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
extern i32 CutInstEndCount;
void FUN_006a8240(struct CutEndInst_s *inst);
extern f32 g_unk00ad3758;
extern i32 g_unk00ad33f0;
extern void *g_unk00ace8d0[4];
extern i32 g_unk00ace890;
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;
void GameCam_Reset(GAMECAMERA_s *cam);
extern GAMECAMERA_s *GameCam;
void PcSetFlag009d58f8(u8 v);

// from lb1 gameapi/cutscene_unk.cpp
void FUN_005ffd50() {
    if ((*(Unk61d8d0Table **)&CutScenePlayer) != NULL && (*(Unk61d8d0Table **)&CutScenePlayer)->cur != NULL && NewLData != 0 &&
        (NewLData->flags & 0x1000000)) {
        FADETYPE type;
        g_unk00ad3758 = 0.0f;
        g_unk00ad33f0 = 0;
        type.type = 6;
        FadeSys.SetFade(type, 2);
        FadeSys.i34 = 1;
        return;
    }
    if (CutInstEndCount > 0) {
        for (i32 i = 0; i < CutInstEndCount; i++) {
            FUN_006a8240((struct CutEndInst_s *)g_unk00ace8d0[i]);
            if (i == g_unk00ace890) {
                CUTSTOPGAME = 0;
                (*(void **)&g_unk00ace880) = NULL;
                GameCam_Reset(GameCam);
                PcSetFlag009d0cd0(0);
            }
        }
    }
}
