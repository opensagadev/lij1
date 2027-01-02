// gameapi/cutscene_unk.cpp: ported from lb1.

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
#include "nu2api/nucore/nuvuvec.h"
#include "legogame/worldmaptunables.h"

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
    NUMTX matrix;                      // 0x18
    struct cut_scene_load_s *cutscene; // 0x58
    u8 pad5c[0x88 - 0x5c];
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
        i16 id;
        u8 flags;
        u8 pad3;
        f32 frame;
        f32 x, y, z;
    } sfx[6];

    u16 far_clip;          // 0xec
    u16 map_overlay_count; // 0xee

    struct CUTSCENEMAPOVERLAY_s {
        f32 start_time;
        f32 end_time;
        i32 start_location;
        i32 end_location;
        f32 fade_time;
        f32 max_alpha;
    } *map_overlays;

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
        f32 frame;
        i32 index;
    } texture_animations[4];

    struct {
        f32 time, r, g, b;
    } fades[2];

    u8 fade_type[2];     // 0x18c
    u16 subtitle_count;  // 0x18e
    void *subtitle_data; // 0x190
    i32 music_handle;    // 0x194
    f32 stop_debris;     // 0x198
};

static CUTINFO_s *CS_CutInfo;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;

void CS_playonce(NUFPAR *parser) {
    CS_CutInfo->end_flags |= 1;
}

void CS_nextcutscene_inplayablelevel(NUFPAR *parser) {
    CS_CutInfo->end_flags |= 2;
}

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhgobj_unk.h"
#include "lb1/gameapi/anim_unk.h"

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

extern VARIPTR *CS_buffend;
extern i32 g_unk00ace940;
NUFPAR *NuFParCreate(char *filename);
void Unk_00618700(char *, char *, char *);
extern i32 CS_texanimcount;
extern i32 g_unk00ace900;
i32 NuFParPushCom(NUFPAR *parser, void *commands);

// A script keyword and the parser it runs.
typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s, NUFPCOMJMP;

extern NUFPCOMJMP CutScene_ConfigKeywords[];
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void NuMemCpy(void *destination, const void *source, u32 count);

// from lb1 gameapi/cutscene_unk.cpp
static void CutScene_Configure(CUTINFO_s *cut, char *name, VARIPTR *buf, VARIPTR *buf_end) {
    struct StateSlot {
        u32 a, b, c, d;
    } states[32];

    CS_buffend = buf_end;
    CS_CutInfo = cut;
    CS_buffptr = buf;
    for (i32 i = 0; i < 6; ++i) {
        cut->sfx[i].id = -1;
    }
    cut->frames_per_second = 30.0f;
    cut->state_entries = (CUTSCENEPLAYEROBJ_s *)states;
    cut->burnout_threshold = 1.0f;
    cut->state_count = 0;
    cut->burnout_intensity = 0.0f;
    cut->burnout_flare = 0.0f;
    cut->music_handle = -1;
    cut->linked_audio = 0;
    cut->blob_shadow_alpha = 0xff;
    cut->render_group = 2;
    cut->goto_level = -1;
    cut->blob_shadow_fadenear = 0xff;
    cut->blob_shadow_fadefar = 0xff;
    cut->reflect_range = 0xff;
    cut->door_name[0] = 0;
    cut->next_cutscene[0] = 0;
    cut->flags = 3;
    if (g_unk00ace940 != 0) {
        cut->flags = 0x8003;
    }
    cut->end_flags &= 0xfc;
    cut->near_clip = 0.0f;
    cut->far_clip = 0;
    for (i32 i = 0; i < 4; ++i) {
        cut->texture_animations[i].index = -1;
    }
    for (i32 i = 0; i < 2; ++i) {
        cut->fades[i].b = 0.0f;
        cut->fades[i].g = 0.0f;
        cut->fades[i].r = 0.0f;
        cut->fades[i].time = 0.0f;
    }
    cut->subtitle_data = NULL;
    cut->stop_debris = 0.0f;
    cut->subtitle_count = 0;
    cut->map_overlays = NULL;
    cut->map_overlay_count = 0;
    cut->unknown_4d = 0;
    NUFPAR *fp = NuFParCreate(name);
    if (fp == NULL) {
        ((void (*)(char *))Unk_00618700)(name);
        return;
    }
    CS_texanimcount = 0;
    g_unk00ace900 = 0;
    NuFParPushCom(fp, CutScene_ConfigKeywords);
    while (NuFParGetLine(fp) != 0) {
        if (NuFParGetWord(fp) != 0) {
            NuFParInterpretWord(fp);
        }
    }
    NuFParDestroy(fp);
    CUTINFO_s *current = CS_CutInfo;
    if (current->blob_shadow_fadenear > current->blob_shadow_fadefar) {
        current->blob_shadow_fadenear = current->blob_shadow_fadefar;
    }
    if (current->subtitle_data != NULL && current->subtitle_count <= 0) {
        current->subtitle_data = NULL;
    }
    if (current->state_count > 0) {
        buf->addr = (buf->addr + 3) & ~3U;
        current->state_entries = (CUTSCENEPLAYEROBJ_s *)buf->void_ptr;
        u32 bytes = current->state_count * sizeof(CUTSCENEPLAYEROBJ_s);
        NuMemCpy(current->state_entries, states, bytes);
        buf->addr += bytes;
    } else {
        current->state_entries = NULL;
    }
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
    u8 pad200[0x1114 - 0x200];
    CutPlayerPad *pad; // 0x1114
};

struct CutLevelChar {
    i16 id;
    i16 alt;
};

struct CutLevelChars {
    u8 pad0[0x9b];
    u8 count;           // 0x9b
    CutLevelChar *list; // 0x9c
};

struct CutWorld2 {
    u8 pad0[0x130];
    CutLevelChars *level_chars; // 0x130
    u8 pad134[0x531c - 0x134];
    CutCharEntry *chars; // 0x531c
    i32 char_count;      // 0x5320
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

struct CutNameEntry_unk {
    char *directory;
    const char *name;
    i16 id;
    i16 pad2;
};

extern "C" CutNameEntry_unk *CutList;
extern "C" i32 CUTCOUNT;
static CUTSYS *CutScenesLoadListed(struct nugscn_s *gscn1, struct nugscn_s *gscn2, i32 fixup_mode, VARIPTR *buf, VARIPTR *buf_end, i32 area,
                                   i32 level, WORLDINFO_s *world);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
static i32 CS_area;
extern void (*g_unk00ace93c)(char *, i32, i32);
extern "C" i32 InStory(void);
extern LEVELDATA_s *LDataList;
void *FUN_006a59e0(char *path, VARIPTR *buf, VARIPTR *buf_end, i32 zero);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra, i32 mode);
void NuGCutSceneFixUpExtra(void *asset, nugscn_s *gscene);
extern nugscn_s *area_scene;
struct instnugcutscene_s *FUN_006a5f30(void *scene, i32 a, i32 b, char *name, VARIPTR *buf, i32 c, i32 d);
extern f32 g_unk00a90c2c;

// from lb1 gameapi/cutscene_unk.cpp
CUTSYS *CutScenes_Load(char *config, struct nugscn_s *gscn1, struct nugscn_s *gscn2, i32 param1, VARIPTR *buf, VARIPTR *buf_end, i32 param2,
                       i32 param3, WORLDINFO_s *world) {
    NUFPAR *fp;
    CUTSYS *sys;
    void *initial;
    CUTINFO_s *cut;
    char name[128];
    char full_path[128];
    char config_name[128];
    CUTINFO_s *entries[32];

    if (CutList != NULL && CUTCOUNT > 0) {
        return CutScenesLoadListed(gscn1, gscn2, param1, buf, buf_end, param2, param3, world);
    }
    if (config == NULL) {
        return NULL;
    }

    fp = NuFParCreateMem("cutscenes", config, 0xffff);
    if (fp == NULL) {
        return NULL;
    }

    initial = buf->void_ptr;
    sys = (CUTSYS *)((buf->addr + 3) & ~3U);
    buf->addr = ((u32)sys + 15) & ~3U;
    sys->character_bits = buf->u32_ptr;
    CS_area = param2;
    CS_worldinfo = (CS_WORLDINFO_s *)world;
    CS_cutsys = sys;
    buf->addr = (buf->addr + ((CHARCOUNT + 31) / 32) * 4 + 3) & ~3U;

    while (NuFParGetLine(fp) != 0) {
        if (NuFParGetWord(fp) == 0 || NuStrICmp(fp->word_buf, "cutscene") != 0 || sys->count >= 32 || NuFParGetWord(fp) == 0) {
            continue;
        }

        void *mark = buf->void_ptr;
        entries[sys->count] = (CUTINFO_s *)buf->void_ptr;
        buf->addr = (buf->addr + sizeof(CUTINFO_s) + 3) & ~3U;
        cut = entries[sys->count];
        NuStrLwr(name, fp->word_buf);
        i32 dot = NuStrLen(name) - 1;
        while (dot > 0 && name[dot] != '.') {
            --dot;
        }
        if (name[dot] == '.') {
            name[dot] = '\0';
        }

        if (name[0] == 'c' && name[1] == 'u' && name[2] == 't' && name[3] == '\\') {
            NuStrCpy(name, name + 4);
        }
        NuStrCpy(config_name, name);
        if (g_unk00ace93c != NULL) {
            g_unk00ace93c(config_name, param2, param3);
        }
        NuStrCpy(full_path, "cut\\");
        NuStrCat(full_path, config_name);
        NuStrCat(full_path, ".txt");
        CutScene_Configure(cut, full_path, buf, buf_end);
        NuStrCpy(full_path, "cut\\");
        NuStrCat(full_path, name);
        NuStrCat(full_path, ".txt");

        if ((cut->flags & 0x10800) != 0 || InStory() != 0 || (LDataList[param3].flags & 0xe0) != 0) {
            buf->addr = (buf->addr + 63) & ~63U;
            NuStrCpy(full_path, "cut\\");
            NuStrCat(full_path, name);
            NuStrCat(full_path, ".cu2");
            cut->scene = FUN_006a59e0(full_path, buf, buf_end, 0);
            if (cut->scene == NULL) {
                NuStrCpy(full_path, "cut\\");
                NuStrCat(full_path, name);
                NuStrCat(full_path, ".cut");
                cut->scene = FUN_006a59e0(full_path, buf, buf_end, 0);
            }
            if (cut->scene != NULL) {
                i32 separator = NuStrLen(name) - 1;
                while (separator >= 0 && name[separator] != '\\') {
                    --separator;
                }
                if (separator < 0) {
                    NuStrCpy(cut->name, name);
                } else {
                    NuStrCpy(cut->name, name + separator + 1);
                }
                NuGCutSceneFixUp(cut->scene, gscn1, 0, param1);
                NuGCutSceneFixUpExtra(cut->scene, gscn2);
                NuGCutSceneFixUpExtra(cut->scene, area_scene);
                cut->instance = FUN_006a5f30(cut->scene, 0, 0, name, buf, 0, 0);
                if (cut->instance != NULL) {
                    cut->instance->rate = cut->frames_per_second * g_unk00a90c2c;
                    buf->addr = (buf->addr + 15) & ~15U;
                }
                sys->count++;
                continue;
            }
        }
        buf->void_ptr = mark;
    }
    NuFParDestroy(fp);
    if (sys->count > 0) {
        sys->records = (CUTINFO_s **)buf->void_ptr;
        u32 size = sys->count * sizeof(CUTINFO_s *);
        NuMemCpy(sys->records, entries, size);
        buf->addr = buf->addr + sys->count * size + 3;
        buf->addr &= ~3U;
        return sys;
    }
    buf->void_ptr = initial;
    return NULL;
}

extern i32 CUTCOUNT;

extern CutNameEntry_unk *CutList;
i32 InStory(void);
extern LEVELDATA_s *LDataList;
void *FUN_006a59e0(char *path, VARIPTR *buf, VARIPTR *buf_end, i32 zero);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra, i32 mode);
void NuGCutSceneFixUpExtra(void *asset, nugscn_s *gscene);
extern nugscn_s *area_scene;
struct instnugcutscene_s *FUN_006a5f30(void *scene, i32 a, i32 b, char *name, VARIPTR *buf, i32 c, i32 d);
extern f32 g_unk00a90c2c;

// from lb1 gameapi/cutscene_unk.cpp
static CUTSYS *CutScenesLoadListed(struct nugscn_s *gscn1, struct nugscn_s *gscn2, i32 fixup_mode, VARIPTR *buf, VARIPTR *buf_end, i32 area,
                                   i32 level, WORLDINFO_s *world) {
    CUTSYS *sys;
    void *initial;
    CUTINFO_s *cut;
    CUTINFO_s *entries[32];
    char path[128];
    char config_path[128];
    initial = buf->void_ptr;
    sys = (CUTSYS *)((buf->addr + 3) & ~3U);
    CS_area = area;
    buf->addr = ((u32)sys + 15) & ~3U;
    CS_worldinfo = (CS_WORLDINFO_s *)world;
    sys->count = 0;
    sys->character_bits = buf->u32_ptr;
    buf->addr = (buf->addr + ((CHARCOUNT + 31) / 32) * 4 + 3) & ~3U;
    CS_cutsys = sys;
    for (i32 i = 0; i < CUTCOUNT; ++i) {
        if (CutList[i].id != level) {
            continue;
        }
        void *mark = buf->void_ptr;
        entries[sys->count] = (CUTINFO_s *)buf->void_ptr;
        buf->addr = (buf->addr + sizeof(CUTINFO_s) + 3) & ~3U;
        cut = entries[sys->count];
        NuStrCpy(path, "cut\\");
        NuStrCat(path, CutList[i].directory);
        NuStrCat(path, "\\");
        NuStrCat(path, (char *)CutList[i].name);
        NuStrCpy(config_path, path);
        NuStrCat(config_path, ".txt");
        CutScene_Configure(cut, config_path, buf, buf_end);
        if ((cut->flags & 0x10800) != 0 || InStory() != 0 || (LDataList[level].flags & 0xe0) != 0) {
            NuStrCpy(config_path, path);
            NuStrCat(config_path, ".cu2");
            cut->scene = FUN_006a59e0(config_path, buf, buf_end, 0);
            if (cut->scene != NULL) {
                NuStrCpy(cut->name, (char *)CutList[i].name);
                NuGCutSceneFixUp(cut->scene, gscn1, 0, fixup_mode);
                NuGCutSceneFixUpExtra(cut->scene, gscn2);
                NuGCutSceneFixUpExtra(cut->scene, area_scene);
                cut->instance = FUN_006a5f30(cut->scene, 0, 0, (char *)CutList[i].name, buf, 0, 0);
                if (cut->instance != NULL) {
                    cut->instance->rate = cut->frames_per_second * g_unk00a90c2c;
                    buf->addr = (buf->addr + 15) & ~15U;
                }
                ++sys->count;
                continue;
            }
        }
        buf->void_ptr = mark;
    }
    if (sys->count > 0) {
        sys->records = (CUTINFO_s **)buf->void_ptr;
        i32 size = sys->count * sizeof(CUTINFO_s *);
        NuMemCpy(sys->records, entries, size);
        buf->addr = buf->addr + sys->count * size + 3;
        buf->addr &= ~3U;
        return sys;
    }
    buf->void_ptr = initial;
    return NULL;
}

extern i32 CUTCOUNT;

extern CutNameEntry_unk *CutList;
static void CutScene_Configure(CUTINFO_s *cut, char *name, VARIPTR *buf, VARIPTR *buf_end);
i32 InStory(void);
extern LEVELDATA_s *LDataList;
void *FUN_006a59e0(char *path, VARIPTR *buf, VARIPTR *buf_end, i32 zero);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra, i32 mode);
void NuGCutSceneFixUpExtra(void *asset, nugscn_s *gscene);
extern nugscn_s *area_scene;
struct instnugcutscene_s *FUN_006a5f30(void *scene, i32 a, i32 b, char *name, VARIPTR *buf, i32 c, i32 d);
extern f32 g_unk00a90c2c;
void NuMemCpy(void *destination, const void *source, u32 count);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParGetLine(NUFPAR *parser);
extern void (*g_unk00ace93c)(char *, i32, i32);
void NuFParDestroy(NUFPAR *parser);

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

extern i32 texanimbits;

// from lb1 gameapi/cutscene_unk.cpp
static void CutSceneResetTextureAnimationsPrivate(CUTINFO *cut) {
    for (i32 i = 0; i < 4; ++i) {
        i32 index = cut->texture_animations[i].index;
        if (index != -1) {
            texanimbits &= ~(1U << index);
        }
    }
}

void Unk_InlineUser_005fd1c0(CUTINFO *cut) {
    CutSceneResetTextureAnimationsPrivate(cut);
}

// from lb1 gameapi/cutscene_unk.cpp
static void CutSceneUpdateTextureAnimationsPrivate(CUTINFO *cut) {
    for (i32 i = 0; i < 4; ++i) {
        i32 index = cut->texture_animations[i].index;
        if (index != -1) {
            if ((texanimbits & (1U << index)) == 0 && cut->instance->current_frame >= cut->texture_animations[i].frame) {
                texanimbits |= (1U << index);
            }
        }
    }
}

void Unk_InlineUser_005fd230(CUTINFO *cut) {
    CutSceneUpdateTextureAnimationsPrivate(cut);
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

struct CutLevelProgress {
    u8 pad0[0x2800];
    u8 flags; // 0x2800
    u8 pad2801[0x2824 - 0x2801];
    u32 progress_state; // 0x2824
};

struct CutWorld {
    u8 gap0[0x120 - 0x0];
    i32 level_index;
    i32 area_index;
    u8 gap128[0x12c - 0x128];
    struct LEVELDATA_s *current_level;
    AREADATA *area;
    CutLevelProgress *level_progress;
    u8 gap138[0x2ac0 - 0x138];
    CUTSYS *cutscene_sys;
};

// from lb1 gameapi/cutscene_unk.cpp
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

struct Unk005fd4f0List {
    i32 *items;
    i32 count;
};

struct Unk005fd4f0Inner {
    char pad0[0x2824];
    u32 mask;
};

struct Unk005fd4f0World {
    u8 pad0[0x134 - 0x0];
    Unk005fd4f0Inner *inner;
    u8 pad138[0x2ac0 - 0x138];
    Unk005fd4f0List *list;
};

// from lb1 gameapi/cutscene_unk.cpp
i32 FUN_005fd4f0(i32 *key) {
    Unk005fd4f0List *list = ((Unk005fd4f0World * (*)()) WorldInfo_CurrentlyActive)()->list;
    if (list && key) {
        i32 found = -1;
        i32 count = list->count;
        i32 i = 0;
        i32 *p;
        if (count > 0) {
            p = list->items;
            for (; i < count; i++, p++) {
                if (*p == (i32)key) {
                    found = i;
                }
            }
        }
        if (found != -1) {
            return (((Unk005fd4f0World * (*)()) WorldInfo_CurrentlyActive)()->inner->mask & (1 << found)) != 0;
        }
    }
    return 0;
}

extern CutStopInfo_unk *g_unk00ace880;
extern i32 g_unk00ace8fc;
extern i32 g_unk00ace88c;
void SetUnk00a28cd0(i32 v);
extern f32 g_unk00aca83c;
extern f32 g_unk00aca890;
void PcSetFlag009d58f8(u8 v);

// from lb1 gameapi/cutscene_unk.cpp
static void SetStopCutFlags(CUTINFO *cut) {
    CUTSTOPGAME = 1;
    (*(void **)&g_unk00ace880) = cut;
    g_unk00ace8fc = cut->flags & 2;
    g_unk00ace88c = cut->flags & 4;
    SetUnk00a28cd0(cut->render_group);
    g_unk00aca83c = 0.0f;
    g_unk00aca890 = 0.0f;
    PcSetFlag009d58f8(1);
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

struct CUT_LOCATOR_FUNCTION_ENTRY {
    char *name;
    void *unk4;
    void *reset;
    void *unkc;
    void (*update)(void *owner, void *system, void *instance, CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32 unused);
};

void LocatorFunction_Blaster(void *, void *, void *, struct cut_load_locator_s *, f32, struct numtx_s *, i32);

CUT_LOCATOR_FUNCTION_ENTRY g_unk00936f18[2] = {{"blaster", NULL, NULL, NULL, LocatorFunction_Blaster}, {0}};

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
    i16 unk_08;           // 0x8
};

DcoCutScene g_unk00936d68 = {{0}, -1, -1, -1};
DcoCutScene *CutSceneSys = &g_unk00936d68;

extern "C" void CS_fpsec(nufpar_s *);
void CS_no_fog(struct nufpar_s *);
void CS_draw_world(struct nufpar_s *);
void CS_in_game(struct nufpar_s *);
void CS_blobshadow_alpha(struct nufpar_s *);
void CS_blobshadow_fadenear(struct nufpar_s *);
void CS_blobshadow_fadefar(struct nufpar_s *);
void CS_reflect_range(struct nufpar_s *);
void CS_render_group(struct nufpar_s *);
void CS_deb_page(struct nufpar_s *);
void CS_stop_debris(struct nufpar_s *);
void CS_snap_out(struct nufpar_s *);
void CS_wipe_out(struct nufpar_s *);
void CS_new_mode(struct nufpar_s *);
void CS_cam_only(struct nufpar_s *);
void CS_replace_players(struct nufpar_s *);
void CS_burnout_threshold(struct nufpar_s *);
void CS_burnout_intensity(struct nufpar_s *);
void CS_burnout_flare(struct nufpar_s *);
void CS_looping(struct nufpar_s *);
void CS_start_cam(struct nufpar_s *);
void CS_super_widescreen(struct nufpar_s *);
void CS_go_through_door(struct nufpar_s *);
void CS_sfx(struct nufpar_s *);
void CS_play_sfx(struct nufpar_s *);
void CS_goto_level(struct nufpar_s *);
void CS_next_cut_scene(struct nufpar_s *);
void CS_hold_audio(struct nufpar_s *);
void CS_level_intro(struct nufpar_s *);
void CS_tex_anim(struct nufpar_s *);
void CS_fadescreen(struct nufpar_s *);
void CS_fadefog(struct nufpar_s *);
extern "C" void CS_subtitle(nufpar_s *);
void CS_nearclip(struct nufpar_s *);
void CS_farclip(struct nufpar_s *);
void CS_draw_gizmo_sys(struct nufpar_s *);
void CS_always_load(struct nufpar_s *);

NUFPCOMJMP CutScene_ConfigKeywords[49] = {{"fpsec", CS_fpsec},
                                          {"no_fog", CS_no_fog},
                                          {"draw_world", CS_draw_world},
                                          {"in_game", CS_in_game},
                                          {"blobshadow_alpha", CS_blobshadow_alpha},
                                          {"blobshadow_fadenear", CS_blobshadow_fadenear},
                                          {"blobshadow_fadefar", CS_blobshadow_fadefar},
                                          {"reflect_range", CS_reflect_range},
                                          {"render_group", CS_render_group},
                                          {"deb_page", CS_deb_page},
                                          {"stop_debris", CS_stop_debris},
                                          {"snap_out", CS_snap_out},
                                          {"wipe_out", CS_wipe_out},
                                          {"new_mode", CS_new_mode},
                                          {"cam_only", CS_cam_only},
                                          {"replace_players", CS_replace_players},
                                          {"burnout_threshold", CS_burnout_threshold},
                                          {"burnout_intensity", CS_burnout_intensity},
                                          {"burnout_flare", CS_burnout_flare},
                                          {"looping", CS_looping},
                                          {"start_cam", CS_start_cam},
                                          {"super_widescreen", CS_super_widescreen},
                                          {"go_through_door", CS_go_through_door},
                                          {"sfx", CS_sfx},
                                          {"play_sfx", CS_play_sfx},
                                          {"goto_level", CS_goto_level},
                                          {"next_cut_scene", CS_next_cut_scene},
                                          {"holdaudio", CS_hold_audio},
                                          {"hold_audio", CS_hold_audio},
                                          {"level_intro", CS_level_intro},
                                          {"tex_anim", CS_tex_anim},
                                          {"fadescreen", CS_fadescreen},
                                          {"fade_screen", CS_fadescreen},
                                          {"fadefog", CS_fadefog},
                                          {"fade_fog", CS_fadefog},
                                          {"subtitle", CS_subtitle},
                                          {"map_overlay", CS_map_overlay},
                                          {"play_once", CS_playonce},
                                          {"nextcutscene_inplayablelevel", CS_nextcutscene_inplayablelevel},
                                          {"cutsceneplayerobj", CS_cutsceneplayerobj},
                                          {"cutsceneplayer_obj", CS_cutsceneplayerobj},
                                          {"nearclip_pc", CS_nearclip},
                                          {"farclip_pc", CS_farclip},
                                          {"nearclip", CS_nearclip},
                                          {"farclip", CS_farclip},
                                          {"drawgizmosys", CS_draw_gizmo_sys},
                                          {"draw_gizmo_sys", CS_draw_gizmo_sys},
                                          {"always_load", CS_always_load},
                                          {0}};

void NuAnimData2CalcTime(AnimHdrView *animation, f32 frame, NUANIM_TIME2 *time);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate);

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);

i32 Draw3DObjectMtx(struct WORLDINFO_s *world, i32 object_index, numtx_s *mtx);

extern f32 g_unk00ac16a0;
extern "C" CUTINFO *CutStopInfo;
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

struct CutDrawWorld {
    u8 gap0[0x12c - 0x0];
    LEVELDATA *current_level;
    u8 gap130[0x140 - 0x130];
    void *current_gscn;
    u8 gap144[0x2ac0 - 0x144];
    void *cutscene_sys;
    void *rtl_set;
};

extern i32 g_unk00ace910;
void SetLevelLights(void *set, f32 scale);
struct CutStopInfo_unk;
static u8 g_unk00ace888;
static f32 g_unk00ace8e4;
static f32 g_unk00ace904;
extern f32 g_unk00ace898;
extern f32 g_unk00ace894;
void NuGCutSceneSysRender(i32 paused);
extern i32 g_unk00ace8fc;
void FUN_006c6fd0(nugscn_s *scene);

void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
extern "C" f32 FRAMETIME;

// from lb1 gameapi/cutscene_unk.cpp
void FUN_005fd7e0(WORLDINFO_s *w) {
    WORLDINFO_s *world = w;
    if (world->cutscene_sys == NULL || g_unk00ace910 <= 0) {
        return;
    }
    SetLevelLights(world->rtl_set, 1.0f);
    CUTINFO_s *cut = (CUTINFO_s *)(*(void **)&g_unk00ace880);
    if (cut != NULL) {
        const i32 fade_near = cut->blob_shadow_fadenear;
        const u8 alpha = cut->blob_shadow_alpha;
        const i32 reflection = cut->reflect_range;
        g_unk00ace888 = alpha;
        const i32 fade_far = cut->blob_shadow_fadefar;
        g_unk00ace8e4 = static_cast<f32>(fade_near);
        g_unk00ace904 = static_cast<f32>(fade_far);
        g_unk00ace898 = static_cast<f32>(reflection);
    } else {
        LEVELDATA *level = world->current_level;
        const i32 fade_near = level->blob_shadow_fade_near;
        const u8 alpha = level->blobshadow_alpha;
        const i32 reflection = level->reflect_range;
        g_unk00ace888 = alpha;
        const i32 fade_far = level->blob_shadow_fade_far;
        g_unk00ace8e4 = static_cast<f32>(fade_near);
        g_unk00ace904 = static_cast<f32>(fade_far);
        g_unk00ace898 = static_cast<f32>(reflection);
    }
    g_unk00ace894 = g_unk00ace898 * g_unk00ace898;
    NuGCutSceneSysRender(Paused);
    if (g_unk00ace8fc != 0 && world->scn140 != NULL) {
        SetLevelLights(world->rtl_set, 1.0f);
        FUN_006c6fd0(world->scn140);
    }
}

// from lb1 gameapi/cutscene_unk.cpp
void CutScene_DrawGizmos(char *world) {
    GIZMOSYS_s *gizmo_sys;
    if (world != NULL && (gizmo_sys = *(GIZMOSYS_s **)(world + 0x2ad8)) != NULL && (*(void **)&g_unk00ace880) != NULL &&
        (*(u32 *)((char *)(*(void **)&g_unk00ace880) + 0x50) & 0x8000)) {
        GizmoSysDraw(gizmo_sys, world, FRAMETIME);
    }
}
struct GCutscene;

typedef void (*GCutsceneCallback)(void *);

typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);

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

struct CutDrawCharacter {
    u8 pad0[0x48 - 0x0];
    void *face_animation;
    void *extra_animation;
    u8 pad50[0x5c - 0x50];
    u8 flags;
    u8 animation_index;
    u8 locator_count;
    u8 pad5f;
    u8 locator_index; // 0x60
    u8 pad61[0x64 - 0x61];
};

struct CutDrawLocator { // size 0x64
    u8 pad0[0x5a];
    u8 joint_index; // 0x5a
    u8 pad5b[0x64 - 0x5b];
};

struct CutDrawLocatorSys {
    CutDrawLocator *locators;
};

struct CutDrawScene {
    u8 pad0[0x18];
    CutDrawCharacter **characters;     // 0x18
    CutDrawLocatorSys *locator_system; // 0x1c
    u8 pad20[0x41 - 0x20];
    u8 unknown_41; // 0x41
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

struct CutDrawLocatorInst { // size 0x08
    u32 pad[2];
};

struct CutDrawLocatorInstSys {
    CutDrawLocatorInst *locators;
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

struct CutDrawHier {
    u8 pad0[0x168];
    i32 layer_count; // 0x168
    u8 pad16c[0x1a0 - 0x16c];
    u8 suppress_shadow_points; // 0x1a0
};

struct CutDrawAnimConfig {
    u32 pad0;
    u8 flags; // 0x04: 2 cycle
};

struct CutDrawModel {
    i16 model_id; // 0x00
    u8 pad2[2];
    CutDrawHier *hierarchy;                // 0x04
    CutDrawAnimConfig **animation_configs; // 0x08
    void **model_data_b;                   // 0x0c
    void **model_data_c;                   // 0x10
    void *points_of_interest[20];          // 0x14
    u8 pad64[0x6c - 0x64];
};

struct CutDrawSuit {
    u8 pad0[0x14 - 0x0];
    u32 flags;
    u32 pad18;
    i32 layer_mask;
    u8 pad20[0x8000 - 0x20];
};

struct CutDrawObject {
    u8 gap0[0x50 - 0x0];
    CutDrawModel *character_model;
    u8 gap54[0x5c - 0x54];
    NUVEC position;
    u8 gap68[0xb8 - 0x68];
    NUMTX transform;
    u8 gapf8[0x112c - 0xf8];
    CutDrawSuit *suit;
    u8 pad1130[0x150c - 0x1130];
    i16 character_id;
    u8 pad150e[0x1510 - 0x150e];
};

extern i32 (*g_unk00acb7d8)(CUTINFO_s *cut, CutDrawCharacter *character);

struct CutDrawGameData {
    i32 (*make_layer_list)(CutDrawModel *model, i16 *indices, u32 layer_mask);
    u8 gap4[0xc8 - 0x4];
    f32 shadow_radius;
    u8 padcc[0xf0 - 0xcc];
    u32 flags_13c;
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144;
    u8 padfc[0x104 - 0xfc];
    i32 layer_mask_special; // 0x104
    i32 layer_mask;         // 0x108
    u8 pad10c[0x124 - 0x10c];
    u32 shadow_locators;
    u8 pad128[0x17e - 0x128];
    u8 blob_shadow_alpha;
    u8 pad17f[0x196 - 0x17f];
    i8 head_locator;
    u8 pad197[0x198 - 0x197];
    i8 thingy_locator;
    u8 pad199[0x1c2 - 0x199];
};

struct CutDrawCharData { // size 0x48
    u32 pad0;
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    CutDrawGameData *game_character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
    u8 pad34[0x3c - 0x34];
    f32 model_scale; // 0x3c
    u8 flags;        // 0x40
    u8 pad41[0x48 - 0x41];
};

struct CutDrawCharSys {
    u8 pad0[0x18];
    CutDrawModel *models;       // 0x18
    i16 *playermodelids;        // 0x1c
    CutDrawCharData *char_data; // 0x20
};

struct CutDrawSystem {
    void *cheat; // 0x00
    u32 pad4;
    i16 object_id;    // 0x08
    u8 normal_layers; // 0x0a
};

extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
extern i32 g_unk00966470;

struct CutDrawItem { // size 0x50
    u8 pad0[0x1a];
    i16 model_id; // 0x1a
    u8 pad1c[0x50 - 0x1c];
};

struct CutDrawItemList {
    CutDrawItem *items;
};
struct SuitRouteList;
extern SuitRouteList *g_itemTable;
i32 FUN_005e7ab0(i32 key);
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h, i32 i);
void NuHGobjEvalAnim2(struct NUHGOBJ_EVAL *object, struct ANI3_HEADER *animation, f32 time, i32 override_count,
                      NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices);
void NuHGobjEval(NUHGOBJ_EVAL *hierarchy, i32 override_count, void *overrides, numtx_s *matrices);
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, struct DwaAnim *animation_a, f32 frame_a, struct DwaAnim *animation_b, f32 frame_b,
                            f32 blend);
extern CutStopInfo_unk *g_unk00ace880;
extern i32 g_unk00acb788;
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, struct DwaAnim *animation, f32 frame);
void StoreLocatorCoordinates(CutDrawModel *model, NUMTX *world, NUMTX *joints, NUVEC *positions, NUMTX *matrices);
void EnableShadowMapRendering(i32 enable);
i32 Cheats_CheckFlags(u32 flags);
void SetZeroLights(void);
void FUN_0063e330(void *position, f32 scale, void *set, void *buf);
extern i32 (*g_unk00acb7ec)(CutDrawWorld *world, CUTINFO_s *cut, i32 character_id);
void FUN_0059b860(struct CutDrawHier *hierarchy_, int world, int render_count, i16 *indices, int joints, int weights, int render_flags);
void SetUnk029f400c(u8 a, u8 b);
i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags);
void CharScene_Draw(struct CSWORLD_s *world, i32 id, struct numtx_s *mtx, struct numtx_s *reflection_mtx);
void ResetShadowMapRendering(void);

struct PCSettingsManager {
    i32 file_version;
    char path[0x400];
    const char *p404;
    u8 f408;
    u8 gap409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 gap429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 gap43a[0x43c - 0x43a];
    i32 f43c;
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 gap44d[0x450 - 0x44d];
    bool invert_y;
    bool vibration;
    bool f452;
    bool bloom_enabled;
    bool f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457[0x458 - 0x457];
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    u8 f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool ssaoenabled;
    u8 f475;
    bool allow_vendor_extensions;
    u8 f477;
    u8 f478;
    PCSettingsManager();
    void FUN_00524140();
    void FUN_00524330();
    void SetV(i32 v);
    void SetFlag(bool v);
    void Validate();
    void FUN_00524d80(const char *a, bool b, u8 c);
    void FUN_00524df0();
    static void xReadFileVersion(nufpar_s *parser);
    static void xReadScreenWidth(nufpar_s *parser);
    static void xReadScreenHeight(nufpar_s *parser);
    static void xReadWindowWidth(nufpar_s *parser);
    static void xReadWindowHeight(nufpar_s *parser);
    static void xReadWindowLeft(nufpar_s *parser);
    static void xReadWindowTop(nufpar_s *parser);
    static void xReadScreenRefreshRate(nufpar_s *parser);
    static void xReadVerticalSync(nufpar_s *parser);
    static void xReadFSAA(nufpar_s *parser);
    static void xReadWidescreen(nufpar_s *parser);
    static void xReadTextureQuality(nufpar_s *parser);
    static void xReadForceMultithreadedD3D(nufpar_s *parser);
    static void xReadIgnoreVendorPresets(nufpar_s *parser);
    static void xReadSFXVolume(nufpar_s *parser);
    static void xReadMusicVolume(nufpar_s *parser);
    static void xReadMasterVolume(nufpar_s *parser);
    static void xReadMusicEnabled(nufpar_s *parser);
    static void xReadMouseSensitivity(nufpar_s *parser);
    static void xReadInvertY(nufpar_s *parser);
    static void xReadVibration(nufpar_s *parser);
    static void xReadBloomEnabled(nufpar_s *parser);
    static void xReadDofEnabled(nufpar_s *parser);
    static void xReadDesiredShadowMethod(nufpar_s *parser);
    static void xReadShadowsEnabled(nufpar_s *parser);
    static void xReadDesiredDynamicLightQuality(nufpar_s *parser);
    static void xReadSpeedBlurEnabled(nufpar_s *parser);
    static void xReadProcessColourEnabled(nufpar_s *parser);
    static void xReadEdgeAAEnabled(nufpar_s *parser);
    static void xReadSSAOEnabled(nufpar_s *parser);
    static void xReadAllowVendorExtensions(nufpar_s *parser);
    static void xReadUseHires(nufpar_s *parser);
    static void xReadUseHiresPending(nufpar_s *parser);
    static void xReadForceShaderModel(nufpar_s *parser);
};

extern PCSettingsManager g_PCSettings;
f32 BlobShadowFade(NUVEC *position, f32 fade_start, f32 fade_end, f32 alpha);
extern f32 g_unk0081dfe4;
extern "C" NUVEC ShadNorm;
void FindAnglesZX(NUVEC *normal, u16 *x_rotation, u16 *z_rotation);
void FUN_006f5710(nuvec_s *p_, f32 r, i32 a, u16 b, u16 c, u16 d);
extern "C" i32 NewShadowOnPlatform(void);
extern TERRSURFACE_s SurfaceTypes[32];
f32 FindReflectionNoPlatforms(NUVEC *position);
i32 MatrixReflection(NUMTX *matrix, i32 axis, f32 plane, f32 override_plane, NUMTX *out);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i32 dco_id;
extern void *dco_gcdata;
struct DcoModel;
extern DcoModel *dco_cmodel;
extern i32 dco_reflectaxis;
extern f32 dco_reflectcoord;
void DrawObjectOnCharacter(struct WORLDINFO_s *world, struct GameObject_s *gobj, i32 object_id, struct nuhspecial_s *special, i32 locator,
                           i32 second_locator, struct numtx_s *joints, i32 reflect, u32 layers, struct numtx_s *rotation,
                           struct nuvec_s *translation, f32 alpha, f32 scale, i32 extra, struct numtx_s *out);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
i32 NuHGobjRndr(NUHGOBJ_EVAL *hierarchy, numtx_s *matrix, i32 count, i16 *layers);
void FUN_006d0ba0(instnugcutscene_s *, CutDrawLocatorSys *, CutDrawLocatorInst *, CutDrawLocator *, f32, numtx_s *, i32);

struct CutLevelObject {
    nuhspecial_s special;
    u32 pad;
};

struct CutReflectWorld {
    u8 pad0[0x2ad0 - 0x0];
    CutLevelObject *level_objects;
};

struct Unk0061b460Inner {
    char pad0[0x2824];
    u32 mask;
};

struct Unk0061b460List {
    i32 *items;
    i32 count;
};

struct Unk0061b460World {
    u8 pad0[0x134 - 0x0];
    Unk0061b460Inner *inner;
    u8 pad138[0x2ac0 - 0x138];
    Unk0061b460List *list;
};

extern i32 (*g_unk00ace95c)();
extern "C" GAMECAMERA_s *GameCam;
extern f32 g_unk00ace894;
extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 mask);
extern f32 g_unklb1x009ca98c;
extern "C" i32 ShadowInfo(void);
extern TERRSURFACE_s TerSurface[32];
extern "C" i32 LevelObject_FindIndexFromName_RefOnly(char *name);
extern "C" char *NuSpecialGetName(nuhspecial_s *sp);
extern "C" i32 LevelObject_GetReflection(i32 index);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" void NuRndrEndReflectionRender(void);

// from lb1 gameapi/cutscene_unk.cpp
void CutScene_Cb_005fd9c0(void *rigid, nuhspecial_s *instance, NUMTX *matrix) {
    CutReflectWorld *world = (CutReflectWorld *)((Unk0061b460World * (*)()) WorldInfo_CurrentlyActive)();
    if (g_unk00ace95c == 0 || g_unk00ace95c() == 0) {
        return;
    }
    NUVEC *position = (NUVEC *)&matrix->m30;
    if (!(NuVecDistSqr(position, (nuvec_s *)((char *)GameCam + 0xe8), 0) < g_unk00ace894)) {
        return;
    }
    f32 ground = GameShadow(0, position, g_unklb1x009ca98c, -1);
    if ((f64)ground == 2000000.0) {
        return;
    }
    i32 surface = ShadowInfo();
    if (static_cast<u32>(surface) > 0x20 || (TerSurface[surface].flags & 2) == 0) {
        return;
    }
    NUMTX reflection = *matrix;
    reflection.m01 = -reflection.m01;
    reflection.m11 = -reflection.m11;
    reflection.m21 = -reflection.m21;
    reflection.m31 = ground - (reflection.m31 - ground);
    nuhspecial_s *special = NULL;
    i32 index = LevelObject_FindIndexFromName_RefOnly(NuSpecialGetName(instance));
    if (index != -1) {
        index = LevelObject_GetReflection(index);
        if (index != -1) {
            special = &world->level_objects[index].special;
        }
    }
    if (special == NULL) {
        special = instance;
    }
    NuRndrStartReflectionRender(0);
    NuSpecialDrawAt(special, &reflection);
    NuRndrEndReflectionRender();
}

extern i32 (*g_unk00ace938)(CUTINFO_s *cut, CutDrawCharacter *character);
extern i32 (*g_unk00ace94c)(WORLDINFO_s *world, CUTINFO_s *cut, i32 character_id);
extern i32 g_unk00ace8ec;
extern i32 g_shadowMethod;
void FUN_0070db90(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h, i32 i);
void FUN_006132f0(void *position, f32 scale, void *set, void *buf);
void APITransparentCharDraw(char *hierarchy, int world, int render_count, i16 *indices, int joints, int weights, int render_flags);
void SetUnk029f3c64(u8 a, u8 b);
void FUN_006a7be0(instnugcutscene_s *instance, struct cut_load_locator_system_s *system,
                  struct cut_load_locator_instance_s *locator_instance, struct cut_load_locator_s *locator, f32 frame, numtx_s *parent,
                  i32 paused);

// from lb1 gameapi/cutscene_unk.cpp
void CutScene_Cb_005fdb00(int index, GCutscene *cs, float frame, i32 paused) {
    f32 animation_start_frame = 1.0f;
    f32 reflection_height = 2000000.0f;
    i32 visible;
    i32 layer_mask = -1;
    CutDrawObject *scene_object = NULL;
    CutDrawWorld *world = ((CutDrawWorld * (*)()) WorldInfo_CurrentlyActive)();
    CutDrawCharInst *instance = &(*cs->character_instance)[index];
    if (instance->model == NULL) {
        return;
    }
    CutDrawScene *cutscene = cs->cutscene;
    CutDrawCharacter *character = &(*cutscene->characters)[index];
    CUTSYS *cutscene_system = (CUTSYS *)world->cutscene_sys;
    if (cutscene_system == NULL) {
        return;
    }

    CUTINFO_s *cut = NULL;
    for (i32 i = 0; i < cutscene_system->count && cut == NULL; ++i) {
        CUTINFO_s *candidate = cutscene_system->records[i];
        if (candidate->instance == (instnugcutscene_s *)cs) {
            cut = candidate;
        }
    }

    CutDrawModel *model;
    i32 replacement_id;
    if (cut != NULL && g_unk00ace938 != NULL && (replacement_id = g_unk00ace938(cut, character)) != -1 &&
        ((CutDrawCharSys *)apicharsys)->playermodelids[replacement_id] != -1) {
        model = &((CutDrawCharSys *)apicharsys)->models[((CutDrawCharSys *)apicharsys)->playermodelids[replacement_id]];
    } else if ((character->flags & 2) != 0) {
        model = (CutDrawModel *)instance->model;
    } else {
        scene_object = (CutDrawObject *)instance->model;
        model = scene_object->character_model;
    }
    CutDrawHier *hierarchy = model->hierarchy;
    if (hierarchy == NULL) {
        return;
    }

    const i32 character_id = model->model_id;
    CutDrawCharData *character_data = &((CutDrawCharSys *)apicharsys)->char_data[character_id];
    CutDrawGameData *game_data = character_data->game_character;
    NUMTX world_matrix;
    u32 animation_index;
    f32 animation_rate;
    f32 blend_time;
    NuGCutCharAnimProcess((CUT_LOAD_CHARACTER *)character, frame, &world_matrix, &visible, &animation_index, &animation_rate, &blend_time,
                          &animation_start_frame, &layer_mask);
    if (paused != 0) {
        animation_rate = 0.0f;
    }
    if (layer_mask == -1) {
        if (((CutDrawSystem *)CutSceneSys)->normal_layers != 0) {
            layer_mask = game_data->layer_mask;
        } else {
            layer_mask = game_data->layer_mask_special;
        }
    }
    if ((cs->flags_88 & 0x80) != 0) {
        NuMtxMul(&world_matrix, &world_matrix, &cs->matrix);
    }
    if (scene_object != NULL) {
        scene_object->transform = world_matrix;
        scene_object->position = *(NUVEC *)&world_matrix.m30;
    }
    if (visible == 0) {
        return;
    }

    i16 render_indices[32];
    const i32 render_count = game_data->make_layer_list(model, render_indices, layer_mask);
    if (render_count < 1) {
        return;
    }

    if (animation_index != instance->current_animation) {
        if (!(blend_time > 0.0f) || instance->current_animation == 0xff) {
            instance->animation_a = static_cast<u8>(animation_index);
            if (animation_start_frame > 1.0f) {
                instance->frame_a = animation_start_frame;
            } else {
                instance->frame_a = 1.0f;
            }
        } else {
            if ((instance->flags & 1) != 0) {
                instance->animation_a = instance->animation_b;
                instance->frame_a = instance->frame_b;
            } else if (instance->current_animation > 0) {
                instance->animation_a = instance->current_animation;
            } else {
                instance->animation_a = static_cast<u8>(animation_index);
                instance->frame_a = frame;
            }
            instance->animation_b = static_cast<u8>(animation_index);
            if (animation_start_frame > 1.0f) {
                instance->frame_b = animation_start_frame;
            } else {
                instance->frame_b = 1.0f;
            }
            if (instance->animation_b != instance->animation_a) {
                instance->blend_progress = 0.0f;
                instance->flags |= 1;
            }
        }
        instance->current_animation = static_cast<u8>(animation_index);
    }

    if ((instance->flags & 1) != 0) {
        if (blend_time <= 0.0f) {
            instance->blend_progress = 1.0f;
        } else {
            instance->blend_progress += (1.0f / blend_time) * (FRAMETIME * 60.0f);
        }
        if (instance->blend_progress >= 1.0f) {
            instance->blend_progress = 0.0f;
            instance->frame_a = instance->frame_b;
            instance->animation_a = instance->animation_b;
            instance->flags ^= 1;
        }
    }

    void *animation_a;
    void *dwa_animation_a;
    if (instance->animation_a == 0) {
        instance->frame_a = frame;
        animation_a = character->face_animation;
        dwa_animation_a = character->extra_animation;
    } else {
        animation_a = model->model_data_b[instance->animation_a - 1];
        dwa_animation_a = model->model_data_c[instance->animation_a - 1];
    }

    NUMTX joint_matrices[256];
    void **dwa;
    f32 end_frame;
    if ((instance->flags & 1) != 0) {
        void *animation_b;
        void *dwa_animation_b;
        if (instance->animation_b == 0) {
            instance->frame_b = frame;
            animation_b = character->face_animation;
            dwa_animation_b = character->extra_animation;
        } else {
            animation_b = model->model_data_b[instance->animation_b - 1];
            dwa_animation_b = model->model_data_c[instance->animation_b - 1];
        }
        if (animation_a != NULL) {
            if (animation_b != NULL) {
                FUN_0070db90((i32)hierarchy, (u32 *)animation_a, instance->frame_a, (i32)animation_b, instance->frame_b,
                             instance->blend_progress, 0, (i32)NULL, (i32)joint_matrices);
            } else {
                NuHGobjEvalAnim2((NUHGOBJ_EVAL *)hierarchy, (ANI3_HEADER *)animation_a, instance->frame_a, 0, NULL, joint_matrices);
            }
        } else if (animation_b != NULL) {
            NuHGobjEvalAnim2((NUHGOBJ_EVAL *)hierarchy, (ANI3_HEADER *)animation_b, instance->frame_b, 0, NULL, joint_matrices);
        } else {
            NuHGobjEval((NUHGOBJ_EVAL *)hierarchy, 0, NULL, joint_matrices);
        }

        if (dwa_animation_a != NULL && dwa_animation_b != NULL) {
            dwa = NuHGobjEvalDwaBlend2(render_count, render_indices, (DwaAnim *)dwa_animation_a, instance->frame_a,
                                       (DwaAnim *)dwa_animation_b, instance->frame_b, instance->blend_progress);
        } else {
            dwa = NULL;
        }

        if (animation_b != NULL && instance->animation_b != 0xff && instance->animation_b > 0 &&
            (cut == NULL || cut != (CUTINFO_s *)g_unk00ace880 || g_unk00ace8ec == 0)) {
            i32 current_animation = instance->animation_b - 1;
            end_frame = AnimEndFrame((CHARACTERMODEL_s *)model, current_animation);
            instance->frame_b += FRAMETIME * 60.0f * animation_rate;
            if (instance->frame_b > end_frame) {
                CutDrawAnimConfig *animation_info = model->animation_configs[current_animation];
                if ((animation_info->flags & 2) != 0) {
                    instance->frame_b = instance->frame_b - end_frame + 1.0f;
                } else {
                    instance->frame_b = end_frame;
                }
            }
        }
    } else {
        if (animation_a != NULL) {
            NuHGobjEvalAnim2((NUHGOBJ_EVAL *)hierarchy, (ANI3_HEADER *)animation_a, instance->frame_a, 0, NULL, joint_matrices);
        } else {
            NuHGobjEval((NUHGOBJ_EVAL *)hierarchy, 0, NULL, joint_matrices);
        }
        if (dwa_animation_a != NULL) {
            dwa = NuHGobjEvalDwaBlend(render_count, render_indices, (DwaAnim *)dwa_animation_a, instance->frame_a);
        } else {
            dwa = NULL;
        }
    }

    NUVEC locator_positions[20];
    NUMTX locator_matrices[20];
    NUMTX locator_parent;
    StoreLocatorCoordinates(model, &world_matrix, joint_matrices, locator_positions, locator_matrices);

    if (animation_a != NULL && instance->animation_a != 0xff && instance->animation_a > 0 &&
        (cut == NULL || cut != (CUTINFO_s *)g_unk00ace880 || g_unk00ace8ec == 0)) {
        i32 current_animation = instance->animation_a - 1;
        end_frame = AnimEndFrame((CHARACTERMODEL_s *)model, current_animation);
        instance->frame_a += FRAMETIME * 60.0f * animation_rate;
        if (instance->frame_a > end_frame) {
            CutDrawAnimConfig *animation_info = model->animation_configs[current_animation];
            if ((animation_info->flags & 2) != 0) {
                instance->frame_a = instance->frame_a - end_frame + 1.0f;
            } else {
                instance->frame_a = end_frame;
            }
        }
    }

    EnableShadowMapRendering(0);
    if (Cheats_CheckFlags(1) != 0) {
        SetZeroLights();
    } else {
        FUN_006132f0(&world_matrix.m30, 1.0f, world->rtl_set, NULL);
    }

    if (g_unk00ace94c != NULL && g_unk00ace94c((WORLDINFO_s *)world, cut, character_id) != 0) {
        hierarchy->suppress_shadow_points = 1;
    } else if ((character->flags & 0x20) == 0 && (character_data->model_flags & 0x10000) != 0 && (character->flags & 0x10) != 0) {
        hierarchy->suppress_shadow_points = 0;
    } else {
        hierarchy->suppress_shadow_points = 1;
    }

    if ((game_data->flags_13c & 0x8000) != 0) {
        APITransparentCharDraw((char *)hierarchy, (i32)&world_matrix, render_count, render_indices, (i32)joint_matrices, (i32)dwa,
                               character->flags & 8);
    }
    if (hierarchy->layer_count > 1) {
        SetUnk029f3c64(cutscene->unknown_41, 1);
    }
    NuHGobjRndrMtxDwa((NUHGOBJ_EVAL *)hierarchy, &world_matrix, render_count, render_indices, joint_matrices,
                      (struct DWA_WEIGHT_BLOCK **)dwa, character->flags & 8);

    NUMTX *attachment_matrix = NULL;
    if ((game_data->flags_144 & 0x1) != 0) {
        i32 locator = game_data->thingy_locator;
        if (locator != -1 && model->points_of_interest[locator] != NULL) {
            attachment_matrix = &locator_matrices[locator];
        } else {
            attachment_matrix = &world_matrix;
        }
        CharScene_Draw((CSWORLD_s *)world, character_id, attachment_matrix, NULL);
    }
    ResetShadowMapRendering();

    f32 ground_height = 2000000.0f;
    i32 surface = -1;
    i32 platform = -1;
    i32 shadow_sampled = 0;
    NUMTX shadow_matrix;
    if (g_shadowMethod != 2 && (character->flags & 0x10) != 0 && g_unk00ace888 > 0 && (character_data->model_flags & 0x10000) == 0) {
        i32 shadow_alpha;
        if (game_data->blob_shadow_alpha < 0xff) {
            shadow_alpha = game_data->blob_shadow_alpha;
        } else {
            shadow_alpha = g_unk00ace888;
        }
        if (shadow_alpha > 0) {
            f32 shadow_radius;
            f32 alpha;
            u16 x_rotation;
            u16 z_rotation;
            if (game_data->shadow_locators != 0) {
                if (game_data->shadow_radius < 99.0f) {
                    shadow_radius = game_data->shadow_radius;
                } else {
                    shadow_radius = character_data->model_scale * character_data->collision_radius;
                }
                if (shadow_radius > 0.0f) {
                    alpha = BlobShadowFade((NUVEC *)&world_matrix.m30, g_unk00ace8e4, g_unk00ace904, 1.0f);
                    if (alpha > 0.0f) {
                        const f32 scaled_alpha = alpha * shadow_alpha;
                        for (i32 i = 0; i < 20; ++i) {
                            if ((game_data->shadow_locators & (1 << i)) != 0 && model->points_of_interest[i] != NULL) {
                                NUVEC shadow_position;
                                shadow_position.x = locator_positions[i].x;
                                shadow_position.y = GameShadow(NULL, &locator_positions[i], 5.0f, -1);
                                shadow_position.z = locator_positions[i].z;
                                if (shadow_position.y != 2000000.0f && ShadNorm.y > 0.0f) {
                                    shadow_position.y += 0.005f;
                                    FindAnglesZX(&ShadNorm, &x_rotation, &z_rotation);
                                    ((void (*)(NUVEC *, f32, i32, i32, i32, i32))FUN_006f5710)(&shadow_position, shadow_radius,
                                                                                               static_cast<i32>(scaled_alpha * ShadNorm.y),
                                                                                               x_rotation, 0, z_rotation);
                                }
                            }
                        }
                    }
                }
            } else {
                if (game_data->shadow_radius < 99.0f) {
                    shadow_radius = game_data->shadow_radius;
                } else {
                    shadow_radius = character_data->model_scale * character_data->collision_radius * 2.0f;
                }
                if (shadow_radius > 0.0f) {
                    ground_height = GameShadow(NULL, (nuvec_s *)&world_matrix.m30, 5.0f, -1);
                    shadow_sampled = 1;
                    if (ground_height != 2000000.0f) {
                        platform = NewShadowOnPlatform();
                        surface = ShadowInfo();
                        if (ShadNorm.y > 0.0f) {
                            shadow_matrix.m30 = world_matrix.m30;
                            shadow_matrix.m31 = ground_height + 0.005f;
                            shadow_matrix.m32 = world_matrix.m32;
                            alpha = BlobShadowFade((NUVEC *)&shadow_matrix.m30, g_unk00ace8e4, g_unk00ace904, ShadNorm.y);
                            if (alpha > 0.0f) {
                                FindAnglesZX(&ShadNorm, &x_rotation, &z_rotation);
                                ((void (*)(NUVEC *, f32, i32, i32, i32, i32))FUN_006f5710)(
                                    (NUVEC *)&shadow_matrix.m30, shadow_radius, static_cast<i32>(shadow_alpha * alpha * ShadNorm.y),
                                    x_rotation, 0, z_rotation);
                            }
                        }
                    }
                }
            }
        }
    }

    if ((character->flags & 0x20) != 0 && (game_data->flags_13c & 0x8000) == 0 &&
        NuVecDistSqr((nuvec_s *)&world_matrix.m30, (nuvec_s *)((char *)GameCam + 0xe8), NULL) < g_unk00ace894) {
        if (shadow_sampled == 0) {
            ground_height = GameShadow(NULL, (nuvec_s *)&world_matrix.m30, 5.0f, -1);
            if (ground_height != 2000000.0f) {
                platform = NewShadowOnPlatform();
                surface = ShadowInfo();
            }
        }
        if (surface < 0 || surface > 31 || (TerSurface[surface].flags & 2) == 0) {
            ground_height = 2000000.0f;
        }
        if (ground_height == 2000000.0f && platform != -1) {
            ground_height = FindReflectionNoPlatforms((NUVEC *)&world_matrix.m30);
        }
        if (ground_height != 2000000.0f) {
            NUMTX reflection_matrix;
            reflection_height = ground_height;
            if (MatrixReflection(&world_matrix, 2, ground_height, WORLD->current_level->reflect_y, &reflection_matrix) != 0) {
                NuRndrStartReflectionRender(0);
                NuHGobjRndrMtxDwa((NUHGOBJ_EVAL *)hierarchy, &reflection_matrix, render_count, render_indices, joint_matrices,
                                  (struct DWA_WEIGHT_BLOCK **)dwa, character->flags & 8);
                if (attachment_matrix != NULL) {
                    NUMTX attachment_reflection;
                    if (MatrixReflection(attachment_matrix, 2, ground_height, WORLD->current_level->reflect_y, &attachment_reflection) !=
                        0) {
                        CharScene_Draw((CSWORLD_s *)world, character_id, NULL, &attachment_reflection);
                    }
                }
                NuRndrEndReflectionRender();
            }
        }
    }

    if (((CutDrawSystem *)CutSceneSys)->object_id != -1 && ((CutDrawSystem *)CutSceneSys)->cheat != NULL &&
        Cheat_IsOn(*(CHEAT_s **)CutSceneSys) != 0) {
        dco_id = character_id;
        dco_gcdata = game_data;
        dco_cmodel = (DcoModel *)model;
        dco_reflectaxis = reflection_height != 2000000.0f ? 2 : 0;
        dco_reflectcoord = reflection_height;
        DrawObjectOnCharacter(NULL, NULL, ((CutDrawSystem *)CutSceneSys)->object_id, NULL, game_data->head_locator, -1, locator_matrices,
                              reflection_height != 2000000.0f, layer_mask, NULL, NULL, 1.0f, 1.0f, 0, NULL);
    }

    if (character->locator_index != 0xff) {
        CutDrawLocatorSys *locator_system = cutscene->locator_system;
        CutDrawLocatorInstSys *locator_instance = cs->locator_instance;
        for (i32 i = 0; i < character->locator_count; ++i) {
            i32 locator_index = character->locator_index + i;
            if (locator_system->locators[locator_index].joint_index == 0xff) {
                FUN_006a7be0((instnugcutscene_s *)cs, (cut_load_locator_system_s *)locator_system,
                             (cut_load_locator_instance_s *)&locator_instance->locators[locator_index],
                             (cut_load_locator_s *)&locator_system->locators[locator_index], frame, &world_matrix, paused);
            } else {
                NuMtxMulVU0(&locator_parent, &joint_matrices[locator_system->locators[locator_index].joint_index], &world_matrix);
                FUN_006a7be0((instnugcutscene_s *)cs, (cut_load_locator_system_s *)locator_system,
                             (cut_load_locator_instance_s *)&locator_instance->locators[locator_index],
                             (cut_load_locator_s *)&locator_system->locators[locator_index], frame, &locator_parent, paused);
            }
        }
    }
}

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

// names from saga-pc legoapi/cutscenes/cutscenes.h
typedef struct cut_player_clip_config_s { // size 0x44
    i16 level_id;                         // 0x00
    u8 type;                              // 0x02
    i8 guest_episode;                     // 0x03
    char name[64];                        // 0x04
} CUT_PLAYER_CLIP_CONFIG;

typedef struct CUT_PLAYER_ACTIVE {  // size 0x20
    CUT_PLAYER_CLIP_CONFIG *clips;  // 0x00
    CUT_PLAYER_CLIP_CONFIG *active; // 0x04
    u16 clip_count;                 // 0x08
    u8 b0a;                         // 0x0a
    u8 pad0b;
    i16 *clip_text;   // 0x0c
    i16 *intro_text;  // 0x10
    i16 *midtro_text; // 0x14
    i16 *outro_text;  // 0x18
    i16 *ending_text; // 0x1c
} CUT_PLAYER_ACTIVE;
extern struct CUT_PLAYER_ACTIVE *CutScenePlayer;

struct WorldMap005fead0 {
    void SetMap(i32 map);
    i32 GetLocationId(i32 id) const;
    void FUN_00647ee0(f32 duration, f32 alpha, f32 fade, i32 flag);
    u8 pad0[0x670];
    i32 start_location; // 0x670
    i32 end_location;   // 0x674
};

extern WorldMap005fead0 g_unk00ad33c0;
extern i32 g_unk0099561c;
extern i32 g_unk00915eb0;
extern WORLDINFO_s *WORLD;
extern "C" {
    CUTINFO *CutStopInfo = 0;
}

void FUN_005fead0(void) {
    if (CutStopInfo != NULL && g_unk0099561c == 0 && g_unk00915eb0 != 0) {
        CUTINFO_s::CUTSCENEMAPOVERLAY_s *overlay = CutStopInfo->map_overlays;
        if (overlay != NULL) {
            for (i32 i = 0; i < CutStopInfo->map_overlay_count; i++, overlay++) {
                if (CutStopInfo->current_frame >= overlay->start_time && CutStopInfo->current_frame - FRAMETIME < overlay->start_time) {
                    i32 start;
                    i32 end;
                    g_unk00ad33c0.SetMap(*(i32 *)WORLD->pad128);
                    start = overlay->start_location;
                    end = overlay->end_location;
                    g_unk00ad33c0.start_location = g_unk00ad33c0.GetLocationId(start);
                    g_unk00ad33c0.end_location = g_unk00ad33c0.GetLocationId(end);
                    g_unk00ad33c0.FUN_00647ee0(overlay->end_time - overlay->start_time, overlay->max_alpha, WorldMapZoomTime, 1);
                }
            }
        }
    }
}

struct CUT_LOAD_SUBTITLE { // size 0x28
    i16 text_id;           // 0x00
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 alignment; // 0x06
    u8 pad07;
    f32 start_frame; // 0x08
    f32 end_frame;
    f32 x;
    f32 y;
    f32 x_scale;
    f32 y_scale;
    f32 max_width;
    f32 fade_time; // 0x24
};

extern char **TTab;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 style, void *info, i32 a, i32 alpha);

extern "C" void CutScene_DrawSubtitles(void) {
    if (CutStopInfo == NULL) {
        return;
    }
    CUT_LOAD_SUBTITLE *subtitle = (CUT_LOAD_SUBTITLE *)CutStopInfo->subtitle_data;
    if (subtitle == NULL) {
        return;
    }
    for (i32 i = 0; i < CutStopInfo->subtitle_count; ++i, ++subtitle) {
        if (CutStopInfo->current_frame >= subtitle->start_frame && CutStopInfo->current_frame <= subtitle->end_frame) {
            f32 alpha = 1.0f;
            if (subtitle->fade_time > 0.0f) {
                f32 fade = subtitle->start_frame + subtitle->fade_time;
                if (CutStopInfo->current_frame < fade) {
                    alpha = (CutStopInfo->current_frame - subtitle->start_frame) / (fade - subtitle->start_frame);
                } else {
                    fade = subtitle->end_frame - subtitle->fade_time;
                    if (CutStopInfo->current_frame > fade) {
                        alpha = 1.0f - (CutStopInfo->current_frame - fade) / (subtitle->end_frame - fade);
                    }
                }
            }
            SmartTextEx(TTab[subtitle->text_id], subtitle->x, subtitle->y, 1.0f, subtitle->x_scale, subtitle->y_scale, 1.0f,
                        subtitle->alignment, subtitle->red, subtitle->green, subtitle->blue, subtitle->max_width, 1, NULL, 0,
                        (i32)((f32)subtitle->alpha * alpha));
        }
    }
}

struct numtl_s;
extern "C" numtl_s *ScreenFadeMtl;
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

// from lb1 gameapi/cutscene_unk.cpp
void FUN_005fed50(CUTINFO_s *c) {
    f32 value;

    struct {
        f32 time, r, g, b;
    } f;

    if (ScreenFadeMtl == NULL) {
        return;
    }
    for (i32 i = 0; i < 2; i++) {
        if (c->fade_type[i] == 0) {
            if ((f.time = c->fades[i].time) >= 1.0f && (f.r = c->fades[i].r) >= 1.0f && (f.g = c->fades[i].g) >= 1.0f &&
                (f.b = c->fades[i].b) >= 1.0f && f.r >= f.time && f.r <= f.g && f.b >= f.g) {
                value = c->instance_frame;
                if (value >= f.time && value <= f.b) {
                    if (f.time < f.r && value < f.r) {
                        value = (value - f.time) / (f.r - f.time);
                        if (value == 0.0f) {
                            return;
                        }
                    } else if (f.r < f.g && value < f.g) {
                        value = 1.0f;
                    } else if (f.b > f.g && f.b > value) {
                        value = 1.0f - (value - f.g) / (f.b - f.g);
                        if (value == 0.0f) {
                            return;
                        }
                    } else {
                        return;
                    }
                    NuRndrRect2di(0, 0, 0x2800, 0xe00, (u32)(value * 128.0) << 24, ScreenFadeMtl);
                    return;
                }
            }
        }
    }
}

extern "C" LEVELDATA_s *Level_FindByName(char *name, i32 *index);
extern i32 (*g_unk00ace964)(CUT_PLAYER_CLIP_CONFIG *clip);

// from lb1 gameapi/cutscene_unk.cpp
void CutScenePlayer_Configure(char *file, VARIPTR *buffer, VARIPTR *end, i16 *a4, i16 *a5, i16 *a6, i16 *a7, i16 *a8) {
    NUFPAR *fp;
    CUT_PLAYER_ACTIVE player;
    CUT_PLAYER_CLIP_CONFIG *clip;
    i32 level;

    fp = NuFParCreate(file);
    if (fp == NULL) {
        CutSceneConfigMissing(file);
        return;
    }
    buffer->addr = (buffer->addr + 3) & ~3U;
    player.clips = (CUT_PLAYER_CLIP_CONFIG *)buffer->void_ptr;
    player.active = NULL;
    player.clip_count = 0;
    player.clip_text = a4;
    player.intro_text = a5;
    player.midtro_text = a6;
    player.outro_text = a7;
    player.ending_text = a8;
    while (NuFParGetLine(fp) != 0) {
        if (!NuFParGetWord(fp) || NuStrICmp(fp->word_buf, "clip") != 0) {
            continue;
        }
        clip = &player.clips[player.clip_count];
        clip->level_id = -1;
        clip->type = 0;
        clip->name[0] = 0;
        while (NuFParGetWord(fp) != 0) {
            if (NuStrICmp(fp->word_buf, "in_level") == 0) {
                if (NuFParGetWord(fp)) {
                    if (Level_FindByName(fp->word_buf, &level) != NULL) {
                        clip->level_id = (i16)level;
                    } else {
                        CutSceneConfigMissing(fp->word_buf);
                    }
                }
            } else if (NuStrICmp(fp->word_buf, "name") == 0) {
                if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 64) {
                    NuStrCpy(clip->name, fp->word_buf);
                }
            } else if (NuStrICmp(fp->word_buf, "intro") == 0) {
                clip->type = 0;
            } else if (NuStrICmp(fp->word_buf, "midtro") == 0) {
                clip->type = 1;
            } else if (NuStrICmp(fp->word_buf, "outro") == 0) {
                clip->type = 2;
            } else if (NuStrICmp(fp->word_buf, "ending") == 0) {
                clip->type = 3;
            }
        }
        if (clip->level_id != -1 && (g_unk00ace964 == NULL || g_unk00ace964(clip) != 0)) {
            ++player.clip_count;
        }
    }
    NuFParDestroy(fp);
    if (player.clip_count > 0) {
        buffer->void_ptr = player.clips + player.clip_count;
        NuMemCpy(buffer->void_ptr, &player, sizeof(player));
        CutScenePlayer = (CUT_PLAYER_ACTIVE *)buffer->void_ptr;
        buffer->void_ptr = CutScenePlayer + 1;
    } else {
        CutSceneConfigMissing(file);
    }
}

void CutSceneConfigMissing(void);
struct WORLDINFO_s;

static i32 g_unk00ace8c0;
struct LEVELDATA_s;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhgobj_unk.h"
#include "lb1/gameapi/fade_unk.h"

extern "C" i32 PcIsWindowsVistaOrLater(void);

extern CutCharList *apicharsys;
extern CutCharData *CDataList;
extern CutPlayerObj *Player[8];

void CutScene_EvalCharacter(instnugcutscene_s *owner, void *load, CutEvalCharacterInstance *instance, CUT_LOAD_CHARACTER *character,
                            f32 frame);

extern i32 g_unklb1x00acb798;
extern i32 g_unklb1x00acb728;
extern f32 g_unklb1x00aca83c;
extern f32 g_unk00acc918;

extern "C" void DebrisSetRenderGroup(i32 v);

void PcSetFlag009d0cd0(u8 v);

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

void CutScene_ResetCharacters(CutResetInstance *instance);

void bgAckStreamCutScene_005fd950(void *param);

void bgLoadStreamCutScene_005fd960(void *param);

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

struct EDATA_s {
    i16 name_id; // 0x00
    i16 text_id; // 0x02
    u8 pad4[0x1c - 0x04];
};

extern "C" AREADATA_s *ADataList;
extern "C" EDATA_s *EDataList;
extern "C" AREASAVE_s *Game_AreaSave;
extern "C" i32 Episode_IsComplete(EDATA_s *episode, i32 *count);

// from lb1 gameapi/cutscene_unk.cpp
i32 FUN_005ff220(i32 index) {
    if (CutScenePlayer != NULL && index >= 0 && index < CutScenePlayer->clip_count) {
        i32 area = LDataList[CutScenePlayer->clips[index].level_id].area_index;
        if (area != -1) {
            if (ADataList[area].flags & 2) {
                i32 episode = (i8)ADataList[area].episode_index;
                if (episode != -1 && Episode_IsComplete(&EDataList[episode], NULL) != 0) {
                    return 2;
                }
            } else if (Game_AreaSave != NULL && Game_AreaSave[area].area_complete != 0) {
                return 1;
            }
        }
    }
    return 0;
}

void FUN_005f1d80(LEVELDATA_s *level, i32 b, i32 c, i32 d);
extern "C" i32 NextArea_FreePlay;
extern "C" i32 FreePlay;

// from lb1 gameapi/cutscene_unk.cpp
i32 FUN_005ff2e0(i32 index) {
    if (CutScenePlayer != NULL && index >= 0 && index < CutScenePlayer->clip_count) {
        FADETYPE type;
        FUN_005f1d80(&LDataList[CutScenePlayer->clips[index].level_id], -1, -1, 1);
        CUT_PLAYER_ACTIVE *player = CutScenePlayer;
        player->active = &player->clips[index];
        player->b0a = 1;
        type.type = 6;
        FadeSys.SetFade(type, 2);
        NextArea_FreePlay = 0;
        FreePlay = 0;
        return 1;
    }
    return 0;
}

#include <stdio.h>
extern i16 *g_unk00a9028c;

// from lb1 gameapi/cutscene_unk.cpp
void CutScenePlayer_GetText(i32 id, char *title, char *subtitle, i32 mode) {
    if (CutScenePlayer == NULL) {
        if (title != NULL) {
            NuStrCpy(title, "?");
        }
        if (subtitle != NULL) {
            NuStrCpy(subtitle, "?");
        }
        return;
    }
    if (title != NULL) {
        i16 *text = CutScenePlayer->clip_text;
        if (text != NULL) {
            sprintf(title, TTab[*text], id + 1);
        } else {
            sprintf(title, "Clip %i", id + 1);
        }
        if (mode != 0) {
            switch (CutScenePlayer->clips[id].type) {
                case 0:
                    if (CutScenePlayer->intro_text != NULL) {
                        NuStrCat(title, " - ");
                        NuStrCat(title, TTab[*CutScenePlayer->intro_text]);
                    }
                    break;
                case 1:
                    if (CutScenePlayer->midtro_text != NULL) {
                        NuStrCat(title, " - ");
                        NuStrCat(title, TTab[*CutScenePlayer->midtro_text]);
                    }
                    break;
                case 2:
                    if (CutScenePlayer->outro_text != NULL) {
                        NuStrCat(title, " - ");
                        NuStrCat(title, TTab[*CutScenePlayer->outro_text]);
                    }
                    break;
                case 3:
                    if (CutScenePlayer->ending_text != NULL) {
                        NuStrCat(title, " - ");
                        NuStrCat(title, TTab[*CutScenePlayer->ending_text]);
                    }
                    break;
            }
        }
    }
    if (subtitle != NULL) {
        LEVELDATA *level = &LDataList[CutScenePlayer->clips[id].level_id];
        i32 area = LDataList[CutScenePlayer->clips[id].level_id].area_index;
        if (area != -1) {
            if (ADataList[area].flags & 2) {
                i32 episode = level->dfs_mode;
                if (episode != -1) {
                    i32 text = EDataList[episode].text_id;
                    if (text != 0 && (g_unk00a9028c == NULL || text != *g_unk00a9028c) && TTab[text] != NULL) {
                        NuStrCpy(subtitle, TTab[text]);
                        return;
                    }
                }
            } else {
                i32 text = ADataList[area].name_id;
                if (text != -1 && (g_unk00a9028c == NULL || text != *g_unk00a9028c) && TTab[text] != NULL) {
                    NuStrCpy(subtitle, TTab[text]);
                    return;
                }
            }
        }
        NuStrCpy(subtitle, level->name);
    }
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

extern "C" i32 CharIDFromName(char *name);
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end);
NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index);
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

struct CutNuApi {
    char pad0[0x44];
    i32 frame_count; // 0x44
};

extern "C" CutNuApi nuapi;
extern "C" f32 CutBorderScale;
extern i32 g_unk00936d8c;
extern i32 g_unk00ace8ec;
static i32 g_unk00ace8e8;
extern i32 g_unk00ace908;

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
            g_unk00936d8c = nuapi.frame_count;
        }
        if (status != 1) {
            CutSceneConfigMissing((char *)status);
        }
        cut->instance->rate = 0.0f;
        if ((cut->flags & 1) != 0 && status == 1) {
            g_unk00ace8ec = 1;
            PauseGameAudio(0);
            g_unk00ace8c0 = 1;
        } else {
            g_unk00ace8c0 = 0;
        }
    } else {
        PauseGameAudio(0);
        SetLinkedCutSceneMusic(cut->instance, cut->linked_audio != 0 ? 13 : 11);
        rate = cut->frames_per_second * FRAMETIME;
        cut->instance->rate = rate;
        if ((cut->flags & 1) == 0) {
            return 1;
        }
        g_unk00ace8ec = 0;
        g_unk00ace8c0 = 0;
    }
    if ((cut->flags & 1) == 0) {
        return 1;
    }
    Panel_Clear();
    i32 i;
    for (g_unk00ace8e8 = i = 0; i < world->cutscene_sys->count; ++i) {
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
    g_unk00ace910 = 1;
    g_unk00ace908 = 0;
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

struct LEVELPROGRESS_s {
    u8 pad0[0x2800];
    u8 flags; // 0x2800
};

extern "C" i32 reset_restart;
extern CUTINFO *(*g_unk00ace934)(WORLDINFO_s *world);

// from lb1 gameapi/cutscene_unk.cpp
void CutScenes_Reset(WORLDINFO_s *world) {
    CutSceneRebindPlayerCharactersPrivate((CutRbSys *)world->cutscene_sys);
    CutBorderScale = 0.0f;
    CutStopInfo = NULL;
    g_unk00ace8ec = 0;
    g_unk00ace8c0 = 0;
    if (world->cutscene_sys != NULL && reset_restart != 0 &&
        ((world->current_level->flags & 0xe0) != 0 || world->level_progress == NULL || (world->level_progress->flags & 2) == 0)) {
        CUTINFO *cut = NULL;
        if (CutScenePlayer != NULL) {
            CUT_PLAYER_CLIP_CONFIG *clip = CutScenePlayer->active;
            if (clip != NULL && ((CUTSYS *)world->cutscene_sys)->count > 0) {
                if (clip->name[0] != 0) {
                    cut = CutScene_Find((CUTSYS *)world->cutscene_sys, clip->name);
                }
                if (cut == NULL) {
                    cut = ((CUTSYS *)world->cutscene_sys)->records[0];
                }
            }
        }
        if (cut == NULL && g_unk00ace934 != NULL) {
            cut = g_unk00ace934(world);
        }
        if (cut == NULL) {
            for (i32 i = 0; cut == NULL && i < ((CUTSYS *)world->cutscene_sys)->count;) {
                if ((((CUTSYS *)world->cutscene_sys)->records[i]->flags & 0x1000) != 0) {
                    cut = ((CUTSYS *)world->cutscene_sys)->records[i];
                } else {
                    i++;
                }
            }
        }
        if (cut != NULL && CutScene_Start((CutWorld *)world, cut) != 0) {
            CutBorderScale = 1.0f;
        }
    }
    g_unk00ace914 = 0;
    g_unk00ace908 = 0;
}

struct Unk61d8d0Table {
    char *entries;
    char *cur;
    u16 count;
    u8 padA;
};

extern i32 CutInstEndCount;
void FUN_006a8240(struct CutEndInst_s *inst);
extern f32 g_unk00ad3758;
extern i32 g_unk00ad33f0;
extern void *g_unk00ace8d0[4];
extern i32 g_unk00ace890;
void GameCam_Reset(GAMECAMERA_s *cam);
extern GAMECAMERA_s *GameCam;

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

struct DOOR_s;
extern i32 CUTCAMONLY;
extern i32 g_unk00ace8c8;
extern i32 g_unk00ace8f0;
extern i32 g_unk00ace948;
extern i32 g_unk00936d64;
extern "C" i32 NOSOUND;
extern "C" i32 NOMUSIC;
extern "C" i32 SuperStory;
extern "C" volatile i32 waiting_for_level;
extern "C" i32 RenderHubFromCutscenePlayer;
extern "C" LEVELDATA_s *STATUS_LDATA;
extern "C" LEVELDATA_s *HUB_LDATA;
extern "C" LEVELDATA_s *CREDITS_LDATA;
extern i32 (*g_unk0091a970)(void);
extern void (*g_unk00ace928)(CUTINFO *cut);
extern void (*g_unk00ace92c)(void);
extern void (*g_unk00ace930)(CUTINFO *cut);
i32 instNuGCutSceneIsFinished(void *instance);
void FUN_006a8e80(i32 a, i32 b, f32 f);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
extern "C" void DebFreeAllChunksInstantly(void);
void NeedScreenGrab(i32 needed);
extern "C" void PauseGameCut(void);
extern "C" void NuSound3Update(void);
extern "C" DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
void FUN_005f7430(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

static inline i32 instNuGCutSceneIsPlaying(struct instnugcutscene_s *cutscene) {
    return (cutscene->flags88 & 2) != 0;
}

// from lb1 gameapi/cutscene_unk.cpp
void CutScenes_Update(WORLDINFO_s *world, i32 paused) {
    i32 active[32];
    i32 i;
    i32 stop;

    if (CutScenePlayer != NULL && CutScenePlayer->active != NULL && CutStopInfo != NULL) {
        CutScenePlayer_SetObjects(CutStopInfo);
    }
    g_unk00ace8d0[0] = NULL;
    CutInstEndCount = 0;
    g_unk00ace890 = -1;
    CUTSTOPGAME = 0;
    CUTCAMONLY = 0;
    CutStopInfo = NULL;
    g_unk00ace8fc = 0;
    g_unk00ace8c8 = 0;
    g_unk00ace88c = 0;
    g_unk00ace8f0 = 0;
    PcSetFlag009d0cd0(0);
    if (world->cutscene_sys == NULL) {
        return;
    }
    for (stop = 0; stop < ((CUTSYS *)world->cutscene_sys)->count; stop++) {
        CUTINFO *cut = ((CUTSYS *)world->cutscene_sys)->records[stop];
        if (cut->instance != NULL && (cut->instance->flags88 & 2) != 0) {
            if ((cut->flags & 1) != 0) {
                SetStopCutFlags(cut);
                g_unk00ace8e8++;
                goto found;
            }
            if ((cut->flags & 0x20) != 0) {
                CUTCAMONLY = 1;
            }
        }
    }
    stop = -1;
    DebrisSetRenderGroup(1);
found:
    g_unk00ace910 = 0;
    for (i = 0; i < ((CUTSYS *)world->cutscene_sys)->count; i++) {
        CUTINFO *cut = ((CUTSYS *)world->cutscene_sys)->records[i];
        if (cut->instance != NULL) {
            if (instNuGCutSceneIsPlaying(cut->instance)) {
                active[i] = 1;
                cut->instance_frame = cut->instance->current_frame;
                cut->previous_frame += FRAMETIME;
                if (g_unk00ace8c0 != 0 && cut->previous_frame >= 23.0f) {
                    g_unk00ace8c0 = 0;
                }
                if (stop != -1 && i != stop) {
                    cut->instance->rate = 0.0f;
                    instNuGCutScenePause(cut->instance, 1);
                } else {
                    if (NOSOUND == 0 && NOMUSIC == 0 && i == stop && cut->music_handle != -1 && cut->instance->rate == 0.0f &&
                        g_unk00ace8c0 != 0 && music_man.GetStatus(16, NULL) != 4) {
                        cut->instance->rate = 0.0f;
                        g_unk00ace8ec = 1;
                    } else if (g_unk00936d8c != -1 && nuapi.frame_count < g_unk00936d8c + 5) {
                        cut->instance->rate = 0.0f;
                        g_unk00ace8ec = 1;
                    } else {
                        if (g_unk00936d8c != -1) {
                            g_unk00936d8c = -1;
                            music_man.ResumeTrack(16);
                        }
                        f32 rate = cut->frames_per_second * FRAMETIME;
                        cut->instance->rate = rate;
                        if (i == stop && g_unk00ace8ec != 0) {
                            g_unk00ace8ec = 0;
                            g_unk00ace8c0 = 0;
                        }
                        cut->current_frame += FRAMETIME;
                    }
                    instNuGCutScenePause(cut->instance, 0);
                    if (g_unk00ace928 != NULL) {
                        g_unk00ace928(cut);
                    }
                    CutSceneUpdateTextureAnimationsPrivate(cut);
                }
                g_unk00ace910++;
            } else {
                active[i] = 0;
            }
        }
    }
    FUN_006a8e80(paused, 0, 1.0f);
    if (g_unk00ace92c != NULL) {
        g_unk00ace92c();
    }
    if (paused == 0) {
        for (i = 0; i < ((CUTSYS *)world->cutscene_sys)->count; i++) {
            CUTINFO *cut = ((CUTSYS *)world->cutscene_sys)->records[i];
            if (cut->instance != NULL) {
                if (active[i] != 0 && cut->instance->rate > 0.0f) {
                    for (i32 j = 0; j < 6; j++) {
                        if (cut->sfx[j].id != -1 && cut->instance_frame < cut->sfx[j].frame &&
                            cut->instance->current_frame >= cut->sfx[j].frame) {
                            PlaySfxById(cut->sfx[j].id, (cut->sfx[j].flags & 1) != 0 ? (nuvec_s *)&cut->sfx[j].x : NULL);
                        }
                    }
                    if ((cut->end_flags & 4) == 0 && cut->instance_frame < cut->stop_debris &&
                        cut->instance->current_frame >= cut->stop_debris) {
                        DebFreeAllChunksInstantly();
                        cut->end_flags |= 4;
                    }
                }
                if ((stop == -1 || i != stop) && active[i] != 0 && instNuGCutSceneIsFinished(cut->instance) != 0) {
                    if (g_unk00ace930 != NULL) {
                        g_unk00ace930(cut);
                    }
                    if (CutInstEndCount < 4) {
                        struct instnugcutscene_s *instance = cut->instance;
                        g_unk00ace8d0[CutInstEndCount] = instance;
                        instance->flags88 |= 2;
                        CutInstEndCount++;
                    }
                }
            }
        }
    }
    if (stop == -1) {
        return;
    }
    CUTINFO *cut = ((CUTSYS *)world->cutscene_sys)->records[stop];
    // Filler: the skip test of the console versions. CutScene_IsSkippable always returns 0 here, so all of it goes away, but
    // the area it loads takes a turn in the register order. The original conditions aren't known.
    i32 skip;
    if (world->area == NULL) {
        skip = 1;
    } else if ((world->area->flags & 2) != 0) {
        skip = 1;
    } else {
        skip = 0;
    }
    if (CutScene_IsSkippable(cut) != 0) {
        if (skip != 0) {
            instNuGCutScenePause(cut->instance, 1);
        }
    }
    GameFog_Reset();
    if (instNuGCutSceneIsFinished(cut->instance) == 0) {
        return;
    }
    if (NewLData == NULL || WORLD->current_level == NewLData || (NewLData->flags & 0x1000000) == 0) {
        FADETYPE type;
        type.type = g_unk0091a970();
        FadeSys.SetFade(type, 0);
    }
    if (g_unk00ace930 != NULL) {
        g_unk00ace930(cut);
    }
    CutSceneResetTextureAnimationsPrivate(cut);
    i32 goto_level = cut->goto_level;
    if (goto_level != -1) {
        NewLData = &LDataList[goto_level];
        if ((NewLData->flags & 0x1000000) != 0) {
            if (CutScenePlayer != NULL && CutScenePlayer->active != NULL) {
                FUN_005f1d80(HUB_LDATA, -1, -1, 1);
                RenderHubFromCutscenePlayer = 1;
            } else if (WORLD->area != NULL && (WORLD->area->flags & 2) != 0) {
                if (SuperStory != 0) {
                    NewLData = STATUS_LDATA;
                } else {
                    NewLData = CREDITS_LDATA;
                }
            }
        } else if (CutScenePlayer != NULL && CutScenePlayer->active != NULL && (NewLData->flags & 0xe0) == 0 && (cut->end_flags & 2) == 0) {
            FUN_005f1d80(HUB_LDATA, -1, -1, 1);
            RenderHubFromCutscenePlayer = 1;
        }
        if (waiting_for_level != -1) {
            g_unk00ace908 = 1;
            PauseGameCut();
            music_man.PauseTrack(16);
            NuSound3Update();
            g_unk00936d64 = 1;
        }
    } else {
        void *next = NewCutScene(NULL, (CUTSYS *)world->cutscene_sys, cut->next_cutscene);
        if (CutScenePlayer != NULL && CutScenePlayer->active != NULL && next == NULL) {
            FUN_005f1d80(HUB_LDATA, -1, -1, 1);
            RenderHubFromCutscenePlayer = 1;
        } else if ((cut->flags & 0x400) != 0) {
            NewMode = 1;
        } else if (cut->door_name[0] != 0) {
            DOOR_s *door = Door_FindByName(world, cut->door_name);
            if (door != NULL) {
                FUN_005f7430(world, door, NULL, 1);
            }
        } else if ((cut->flags & 0x100) != 0) {
            FADETYPE type = {g_unk0091a970()};
            FadeSys.SetFade(type, 0);
            NeedScreenGrab(1);
            FadeSys.SetStage(1);
            GameAudio_PlaySfx(0x36, NULL, 0, 0);
            g_unk00ace948 = 1;
        }
    }
    g_unk00ace88c = 0;
    if (CutInstEndCount < 4) {
        struct instnugcutscene_s *instance = cut->instance;
        g_unk00ace8d0[CutInstEndCount] = instance;
        instance->flags88 |= 2;
        g_unk00ace890 = CutInstEndCount;
        CutInstEndCount++;
    }
}
