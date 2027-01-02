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
    f32 fade_down_time;  // 0x198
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
    cut->fade_down_time = 0.0f;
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
i32 CutScenePlayOncePrivate(CutWorld *world, CUTINFO *cut) {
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
void SetStopCutFlags(CUTINFO *cut) {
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
};

DcoCutScene g_unk00936d68 = {{0}, -1, -1};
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
extern f32 FRAMETIME;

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

struct CutDrawCharacter {
    u8 pad0[0x48 - 0x0];
    void *face_animation;
    void *extra_animation;
    u8 pad50[0x5c - 0x50];
    u8 flags;
    u8 animation_index;
    u8 locator_count;
    u8 pad5f[0x64 - 0x5f];
    u8 locator_index;
    u8 pad65[0x68 - 0x65];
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
    u8 padfc[0x108 - 0xfc];
    i32 layer_mask_special;
    i32 layer_mask;
    u8 pad110[0x124 - 0x110];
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
u64 Cheats_CheckFlags(u64 flags);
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
