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

static f32 NuFabs(f32 f);

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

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

// GLOBAL: LEGOINDY 0x00ace8e0
static CUTINFO_s *CS_CutInfo;

i32 NuFParGetWord(NUFPAR *parser);

f32 NuAToF(char *string);
static i32 g_unklb1x00acb75c;
// GLOBAL: LEGOINDY 0x00ace880
extern void *g_unk00ace880;

struct Unk_lb1x00618750_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    void Set(i32 v);
};

struct CutNameEntry_unk {
    char *directory;
    const char *name;
    i16 id;
    i16 pad2;
};
struct LEVELDATA_s;

void Unk_005faae0(char *, char *, char *);

// FUNCTION: LEGOINDY 0x005fb0d0
void CS_in_game(NUFPAR *parser) {
    CS_CutInfo->flags = (CS_CutInfo->flags & ~3) | 0x800;
}

// FUNCTION: LEGOINDY 0x005fb1b0
void CS_deb_page(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "level") == 0) {
            CS_CutInfo->flags |= 8;
        } else {
            CS_CutInfo->flags &= ~8;
        }
    }
}

// FUNCTION: LEGOINDY 0x005fb290
void CS_burnout_threshold(NUFPAR *parser) {
    CS_CutInfo->burnout_threshold = NuFParGetFloat(parser);
    CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOINDY 0x005fb2b0
void CS_burnout_intensity(NUFPAR *parser) {
    CS_CutInfo->burnout_intensity = NuFParGetFloat(parser);
    CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOINDY 0x005fb2d0
void CS_burnout_flare(NUFPAR *parser) {
    CS_CutInfo->burnout_flare = NuFParGetFloat(parser);
    CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOINDY 0x005fb000
void CS_draw_world(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            CS_CutInfo->flags |= 2;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
            CS_CutInfo->flags &= ~2;
        }
    }
}

// FUNCTION: LEGOINDY 0x005fb060
void CS_draw_gizmo_sys(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            CS_CutInfo->flags |= 0x8000;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
            CS_CutInfo->flags &= ~0x8000;
        }
    }
}

// FUNCTION: LEGOINDY 0x005fb0c0
void CS_always_load(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x10000;
}

// FUNCTION: LEGOINDY 0x005fb210
void CS_snap_out(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x10;
}

// FUNCTION: LEGOINDY 0x005fb220
void CS_cam_only(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x20;
}

// FUNCTION: LEGOINDY 0x005fb230
void CS_wipe_out(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x100;
}

// FUNCTION: LEGOINDY 0x005fb240
void CS_new_mode(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x400;
}

// FUNCTION: LEGOINDY 0x005fb250
void CS_replace_players(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x40;
}

// FUNCTION: LEGOINDY 0x005fb260
void CS_looping(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x200;
}

// FUNCTION: LEGOINDY 0x005fb270
void CS_start_cam(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x2000;
}

// FUNCTION: LEGOINDY 0x005fb280
void CS_super_widescreen(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x4000;
}

// FUNCTION: LEGOINDY 0x005fb380
void CS_play_sfx(NUFPAR *fp) {
    if (NuFParGetWord(fp) == 0) {
        return;
    }
    i32 sfx_id = GetSfxId(fp->word_buf);
    if (sfx_id == -1) {
        return;
    }
    i32 slot;
    for (slot = 0; slot < 6 && CS_CutInfo->sfx[slot].id != -1; ++slot) {
    }
    if (slot >= 6) {
        return;
    }
    CS_CutInfo->sfx[slot].id = sfx_id;
    CS_CutInfo->sfx[slot].flags &= ~1;
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "frame") == 0) {
            CS_CutInfo->sfx[slot].frame = NuFParGetFloat(fp);
            if (CS_CutInfo->sfx[slot].frame < 1.0f) {
                CS_CutInfo->sfx[slot].frame = 1.0f;
            }
        } else if (NuStrICmp(fp->word_buf, "pos") == 0) {
            if (NuFParGetFloat(fp) == 0.0f) {
                continue;
            }
            CS_CutInfo->sfx[slot].x = NuAToF(fp->word_buf);
            if (NuFParGetFloat(fp) == 0.0f) {
                continue;
            }
            CS_CutInfo->sfx[slot].y = NuAToF(fp->word_buf);
            if (NuFParGetFloat(fp) == 0.0f) {
                continue;
            }
            CS_CutInfo->sfx[slot].z = NuAToF(fp->word_buf);
            CS_CutInfo->sfx[slot].flags |= 1;
        }
    }
}

// FUNCTION: LEGOINDY 0x005fb650
void CS_level_intro(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x1000;
}

// FUNCTION: LEGOINDY 0x005fb660
void CS_nearclip(NUFPAR *parser) {
    CS_CutInfo->near_clip = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x005fb680
void CS_farclip(NUFPAR *parser) {
    CS_CutInfo->far_clip = (u16)NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x005fc0f0
void CS_playonce(NUFPAR *parser) {
    CS_CutInfo->end_flags |= 1;
}

// FUNCTION: LEGOINDY 0x005fc100
void CS_nextcutscene_inplayablelevel(NUFPAR *parser) {
    CS_CutInfo->end_flags |= 2;
}

#include "lb1/legogame/leveldata_unk.h"
static i32 g_unklb1x00acb79c;

// Not paired with a LIJ1 address: the functions here need it.
static void CS_fade(NUFPAR *parser, i32 type) {
    f32 f;
    if (g_unklb1x00acb79c < 2) {
        f = NuFParGetFloat(parser);
        CS_CutInfo->fades[g_unklb1x00acb79c].time = f;
        if (f >= 0.0f) {
            f = NuFParGetFloat(parser);
            CS_CutInfo->fades[g_unklb1x00acb79c].r = f;
            if (f >= 0.0f) {
                f = NuFParGetFloat(parser);
                CS_CutInfo->fades[g_unklb1x00acb79c].g = f;
                if (f >= 0.0f) {
                    f = NuFParGetFloat(parser);
                    CS_CutInfo->fades[g_unklb1x00acb79c].b = f;
                    if (f >= 0.0f) {
                        CS_CutInfo->fade_type[g_unklb1x00acb79c] = type;
                        g_unklb1x00acb79c++;
                    }
                }
            }
        }
    }
}

struct CS_WORLDINFO_s {
    u8 pad0[0x140];
    struct nugscn_s *current_gscn; // 0x140
};

// GLOBAL: LEGOINDY 0x00ace8f4
static CS_WORLDINFO_s *CS_worldinfo;

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);
// GLOBAL: LEGOINDY 0x00ace8cc
extern VARIPTR *CS_buffptr;

// FUNCTION: LEGOINDY 0x005fbef0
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

// FUNCTION: LEGOINDY 0x005fc110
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

// FUNCTION: LEGOINDY 0x005fb810
void CS_fadescreen(NUFPAR *parser) {
    CS_fade(parser, 0);
}

// FUNCTION: LEGOINDY 0x005fb830
void CS_fadefog(NUFPAR *parser) {
    CS_fade(parser, 1);
}

struct CUT_LOAD_SUBTITLE {
    i16 text_id;     // 0x00
    u8 red;          // 0x02
    u8 green;        // 0x03
    u8 blue;         // 0x04
    u8 alpha;        // 0x05
    u8 alignment;    // 0x06: 1 top, 2 left, 4 bottom, 8 right
    u8 pad7;         // 0x07
    f32 start_frame; // 0x08
    f32 end_frame;   // 0x0c
    f32 x;           // 0x10
    f32 y;           // 0x14
    f32 x_scale;     // 0x18
    f32 y_scale;     // 0x1c
    f32 max_width;   // 0x20
    f32 fade_time;   // 0x24
};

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
    u8 pad138[0x2af0 - 0x138];
    CUTSYS *cutscene_sys; // 0x2af0
};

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

i32 Unk_005faae0(char *name);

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

extern CutCharList *apicharsys;
extern CutCharData *CDataList;
extern CutPlayerObj *Player[8];

// Not paired with a LIJ1 address: the functions here need it.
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
// FUNCTION: LEGOINDY 0x005fc730
static void CutSceneFindCharacterPrivate(CutLoadSys *ls, CUTSYS *sys, CutLoadEnt *e) {
    i32 idx;
    i32 **pp = ls->f1c;
    e->flags5c |= 2;
    e->f50 = (i32)CutSceneFindModel((char *)e->f40, e->flags5c & 2, &idx);
    if (e->f50 == 0) {
        Unk_005faae0((char *)e->f40);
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

// FUNCTION: LEGOINDY 0x005fc7c0
static void CutScene_FindCharacters(CutLoadSys *scene) {
    CutLoadChars *system = scene->chars;
    for (i32 i = 0; i < system->count; ++i) {
        CutSceneFindCharacterPrivate(scene, CS_cutsys, &system->characters[i]);
    }
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOINDY 0x005fd040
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
// FUNCTION: LEGOINDY 0x005fd090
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
// GLOBAL: LEGOINDY 0x00ace880
extern void *g_unk00ace880;
// GLOBAL: LEGOINDY 0x00ace8a0
extern void *g_unk00ace8a0[];
// GLOBAL: LEGOINDY 0x00ace914
extern i32 g_unk00ace914;
extern u32 texanimbits;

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

void *CutSceneFindModel(char *name, u32 flags, void *unused);

// FUNCTION: LEGOINDY 0x005fd0e0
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

// Not paired with a LIJ1 address: the functions here need it.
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

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask);

void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);

// FUNCTION: LEGOINDY 0x005fd320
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

// FUNCTION: LEGOINDY 0x005fd3b0
static void CutScene_CreateCharacterInstance(CUT_LOAD_CHARACTER *character, CutEvalCharacterInstance *instance) {
    if ((character->flags & 2) != 0) {
        instance->model = character->model;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x005fd440
void *NewCutScene(void *info, CUTSYS *system, char *name) {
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
// FUNCTION: LEGOINDY 0x005fd4a0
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

extern i32 g_unklb1x00acb798;
extern i32 g_unklb1x00acb728;
extern f32 g_unklb1x00aca83c;
extern f32 g_unk00acc918;

void SetUnk00a23740(i32 v);

void PcSetFlag009d0cd0(u8 v);

struct Unk005fd4f0List {
    i32 *items;
    i32 count;
};

struct Unk005fd4f0Inner {
    char pad0[0x2824];
    u32 mask;
};

struct Unk005fd4f0World {
    char pad0[0x134];
    Unk005fd4f0Inner *inner;
    char pad138[0x2af0 - 0x138];
    Unk005fd4f0List *list;
};

// Not paired with a LIJ1 address: the functions here need it.
static void SetStopCutFlags(CUTINFO *cut) {
    CUTSTOPGAME = 1;
    g_unk00ace880 = cut;
    g_unklb1x00acb798 = cut->flags & 2;
    g_unklb1x00acb728 = cut->flags & 4;
    SetUnk00a23740(cut->render_group);
    g_unklb1x00aca83c = 0.0f;
    g_unk00acc918 = 0.0f;
    PcSetFlag009d0cd0(1);
}

void FUN_006a8240(void *p);

// FUNCTION: LEGOINDY 0x005fd5b0
void FUN_005fd5b0(CutsceneHolder_unk *h) {
    if (h != NULL) {
        FUN_006a8240(h->inst);
    }
}

// FUNCTION: LEGOINDY 0x005fd5d0
void FUN_005fd5d0(CutsceneHolder_unk *h) {
    if (h != NULL) {
        instNuGCutSceneStop(h->inst);
    }
}

// FUNCTION: LEGOINDY 0x005fd5f0
void CutScene_StartAudio(void) {
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOINDY 0x005fd600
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
// FUNCTION: LEGOINDY 0x005fd640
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
// GLOBAL: LEGOINDY 0x00ace960
extern struct CUT_PLAYER_ACTIVE *CutScenePlayer;
extern f32 FRAMETIME;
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

// GLOBAL: LEGOINDY 0x00936d74
extern DcoCutScene *CutSceneSys;

void NuAnimDataCalcTimeV2(AnimHdrView *animation, f32 frame, NUANIM_TIME2 *time);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate);

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);

i32 Draw3DObjectMtx(struct WORLDINFO_s *world, i32 object_index, numtx_s *mtx);

extern f32 g_unk00ac16a0;
extern CUTINFO *CutStopInfo;
extern i32 CutSceneWaiting, cutaudiopaused, GAMEDEMO;

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOINDY 0x005fd6b0
i32 CutScene_IsSkippable(CUTINFO *cut) {
    if (g_unk00ac16a0 == 0.0f && cut != NULL && (cut != CutStopInfo || CutSceneWaiting == 0 || cutaudiopaused == 0)) {
        if (GAMEDEMO != 0) {
            return 0;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005fd6d0
void LocatorFunction_Blaster(void *owner, void *system, void *instance, CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32 unused) {
    NUANIM_TIME2 time;
    NuAnimDataCalcTimeV2(locator->animation, frame, &time);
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

// FUNCTION: LEGOINDY 0x005fd790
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

extern i32 g_unklb1x00acb7ac;

struct CutDrawWorld {
    u8 pad0[0x12c];
    LEVELDATA *current_level; // 0x12c
    u8 pad130[0x140 - 0x130];
    void *current_gscn; // 0x140
    u8 pad144[0x2af0 - 0x144];
    void *cutscene_sys; // 0x2af0
    void *rtl_set;      // 0x2af4
};
struct GCutscene;

typedef void (*GCutsceneCallback)(void *);

typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);
// GLOBAL: LEGOINDY 0x00936d74
extern i32 g_unk00936d74;
// GLOBAL: LEGOINDY 0x00936f18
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
// GLOBAL: LEGOINDY 0x00ad84c8
extern int g_cutSceneLoadingInstance_ad84c8;
// GLOBAL: LEGOINDY 0x00ace958
extern volatile int g_streamCutIssued_ace958;

void bgLoadStreamCutScene_005fd960(void *);

void bgAckStreamCutScene_005fd950(void *);

struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);

void ListMoveAllToFront();

// FUNCTION: LEGOINDY 0x005fd950
void bgAckStreamCutScene_005fd950(void *param) {
    g_streamCutIssued_ace958 = 0;
}

// GLOBAL: LEGOINDY 0x009d0c24
extern volatile i32 g_unk009d0c24;

void instNuGCutSceneServiceLoad(void);

// FUNCTION: LEGOINDY 0x005fd960
void bgLoadStreamCutScene_005fd960(void *param) {
    if (g_cutSceneLoadingInstance_ad84c8) {
        Unk_005faae0((char *)g_unk009d0c24);
        instNuGCutSceneServiceLoad();
    }
}

// FUNCTION: LEGOINDY 0x005fd980
void CutScenes_BGLoadManager() {
    if (g_cutSceneLoadingInstance_ad84c8 != 0 && g_streamCutIssued_ace958 == 0) {
        g_streamCutIssued_ace958 = 1;
        bgPostRequest((void *)bgLoadStreamCutScene_005fd960, (void *)bgAckStreamCutScene_005fd950, 0, 0);
    }
    ListMoveAllToFront();
}

struct Unk005fd9c0Surf {
    u32 pad0;
    u32 flags;
    u32 pad8[5];
};

struct CutLevelObject {
    nuhspecial_s special;
    u32 pad;
};

struct CutReflectWorld {
    u8 pad0[0x2b04];
    CutLevelObject *level_objects; // 0x2b04
};

struct CutDrawAnimConfig {
    u32 pad0;
    u8 flags; // 0x04: 2 cycle
};

struct CutDrawHier {
    u8 pad0[0x168];
    i32 layer_count; // 0x168
    u8 pad16c[0x1a0 - 0x16c];
    u8 suppress_shadow_points; // 0x1a0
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

struct CutDrawGameData { // size 0x240
    i32 (*make_layer_list)(CutDrawModel *model, i16 *indices, u32 layer_mask);
    u8 pad4[0x120 - 4];
    f32 shadow_radius; // 0x120
    u8 pad124[0x13c - 0x124];
    u32 flags_13c; // 0x13c
    u8 pad140[0x144 - 0x140];
    u32 flags_144; // 0x144
    u8 pad148[0x154 - 0x148];
    i32 layer_mask_special; // 0x154
    i32 layer_mask;         // 0x158
    u8 pad15c[0x174 - 0x15c];
    u32 shadow_locators; // 0x174
    u8 pad178[0x1da - 0x178];
    u8 blob_shadow_alpha; // 0x1da
    u8 pad1db[0x214 - 0x1db];
    i8 head_locator; // 0x214
    u8 pad215;
    i8 thingy_locator; // 0x216
    u8 pad217[0x240 - 0x217];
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

struct CutDrawSuit {
    u8 pad0[0x14];
    u32 flags; // 0x14
    u32 pad18;
    i32 layer_mask; // 0x1c
};

struct CutDrawObject {
    u8 pad0[0x50];
    CutDrawModel *character_model; // 0x50
    u8 pad54[0x5c - 0x54];
    NUVEC position; // 0x5c
    u8 pad68[0xb8 - 0x68];
    NUMTX transform; // 0xb8
    u8 padf8[0x1144 - 0xf8];
    CutDrawSuit *suit; // 0x1144
    u8 pad1148[0x15b0 - 0x1148];
    i16 character_id; // 0x15b0
};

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

struct CutDrawSystem {
    void *cheat; // 0x00
    u32 pad4;
    i16 object_id;    // 0x08
    u8 normal_layers; // 0x0a
};

struct CutDrawItem { // size 0x50
    u8 pad0[0x1a];
    i16 model_id; // 0x1a
    u8 pad1c[0x50 - 0x1c];
};

struct CutDrawItemList {
    CutDrawItem *items;
};

void NuGCutCharAnimProcess(CutDrawCharacter *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask);
struct numtx_s;

// FUNCTION: LEGOINDY 0x005fea70
void CutScenes_InitSystem(i32 system) {
    g_unk00936d74 = system;
    Unk_006a0090((i32)&g_unk00936f18);
    GCutsceneSetCallback_ad84e0((GCutsceneItemCallback)CutScene_Cb_005fdb00);
    GCutsceneSetCallback_ad84ec((GCutsceneCallback)CutScene_FindCharacters);
    GCutsceneSetCallback_ad84f8((GCutsceneCallback)CutScene_CreateCharacterInstance);
    GCutsceneSetCallback_ad84f4(CutScene_ResetCharacters);
    GCutsceneSetCallback_ad84e8(CutScene_EvalCharacter);
    GCutsceneSetCallback_ad8504((GCutsceneCallback)CutScene_Cb_005fd9c0);
}

struct CSSubEntry {
    i16 text;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 align;
    u8 pad7;
    f32 start;
    f32 end;
    f32 x;
    f32 y;
    f32 xs;
    f32 ys;
    f32 max_width;
    f32 fade;
};

struct CutFadeScene {
    u8 pad0[8];
    f32 end;
};

struct CutFadeInst {
    u8 pad0[0x90];
    f32 frame;
};

struct CutFadeCut {
    CutFadeScene *scene;
    CutFadeInst *inst;
    u8 pad8[0x58];
    f32 fps;
    u8 pad64[0x10c];
    f32 fades[2][4];
    u8 types[2];
    u8 pad192[0x12];
    f32 up;
    f32 down;
};

struct CfgClip_unk {
    i16 level_id;
    u8 type;
    u8 flag3;
    char name[64];
    i16 text_id;
    i8 b46;
    i8 b47;
};

struct CfgPlayer_unk {
    CfgClip_unk *clips;
    void *active;
    u16 clip_count;
    i16 *texts[7];
};

void Unk_005faae0(void);
// GLOBAL: LEGOINDY 0x00ace960
extern void *g_CutsceneValue_00ace960;

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOINDY 0x005ff1c0
void CutScenePlayer_Reset(void) {
    if (CutScenePlayer != NULL) {
        CutScenePlayer->active = NULL;
    }
}

// GLOBAL: LEGOINDY 0x00ace960
extern void *g_CutsceneValue_00ace960;

// FUNCTION: LEGOINDY 0x005ff1e0
void *CutScenePlayer_Active_005ff1e0(void) {
    return g_CutsceneValue_00ace960;
}

// FUNCTION: LEGOINDY 0x005ff1f0
i32 CutScenePlayer_GetId_005ff1f0(void) {
    char *p = (char *)g_CutsceneValue_00ace960;
    if (p) {
        return *(u16 *)(p + 8);
    }
    return 0;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOINDY 0x005ff210
void *CutScenePlayer_Active(void) {
    return CutScenePlayer != NULL ? CutScenePlayer->active : NULL;
}

// TCS layout, from saga-pc legoapi/text_tables.h
typedef struct CUT_PLAYER_INST_ANIM {
    u8 unknown_00[0x4c];
    f32 time;
    u32 flags;
} CUT_PLAYER_INST_ANIM;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct FadeSystem {
    void SetStage(char stage);
    i32 SetFade(FADETYPE const &type, u32 frames);
};

struct Unk61d8d0Ent {
    i16 area;
    char pad02[0x44];
    i8 b46;
    char b47;
};

struct Unklb1x_61d_8d0Table {
    char *entries;
    char *cur;
    u16 count;
    u8 padA;
};

struct Unk61d770Area {
    char pad0[0x7c];
    u8 f7c;
    char pad7d[0x8e - 0x7d];
    i8 f8e;
    char pad8f[0xbc - 0x8f];
};

struct Unklb1x_61d_770Save {
    char pad0[3];
    u8 b3;
    char pad4[8];
};

struct CutEpisodeData_unk { // size 0x20
    i16 name_id;            // 0x00
    i16 text_id;            // 0x02
    u8 pad4[0x1c];
};

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOINDY 0x005ff590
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
struct WORLDINFO_s;

struct CutLCWorld {
    u8 pad0[0x104];
    u32 buffptr;   // 0x104
    void *buffend; // 0x108
    u8 pad10c[0x5398 - 0x10c];
    void *entries;   // 0x5398
    i32 entry_count; // 0x539c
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

struct CutLCListEntry {
    i16 id;
    i16 pad;
};

struct CutsceneEntry_s {
    i16 id; // 0x0
    i16 pad2;
    void *ptr;
    char pad8[0x64];
};

struct CutsceneOwner_s {
    char pad0[0x5398];
    CutsceneEntry_s *entries;
    i32 count;
};

extern void (*g_unklb1x00acb7c4)(CUTINFO *);
extern i32 g_unklb1x0096399c;
extern i32 g_unk00ae05dc;
static i32 g_unklb1x00acb784;
extern i32 g_unklb1x00acb7a4;

void Panel_Clear(void);

void PauseGameAudio(i32 ignored);

void SetLinkedCutSceneMusic(void *context, i32 state);

void GameFog_Reset(void);

void Unk_006a6100(struct instnugcutscene_s *p);

void instNuGCutSceneStart(struct instnugcutscene_s *instance);

void instNuGCutScenePause(struct instnugcutscene_s *cutscene, i32 paused);

// Not paired with a LIJ1 address: the functions here need it.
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
    cut->unknown_1a0 = 0.0f;
    if (cut->music_handle != -1) {
        if (!music_man.SelectTrackByHandle(16, cut->music_handle)) {
            Unk_005faae0((char *)cut->music_handle);
        }
        i32 status = music_man.PlayTrack(16, 1);
        g_unklb1x0096399c = g_unk00ae05dc;
        if (status != 1) {
            status = Unk_005faae0((char *)status);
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
    g_unklb1x00a97d4c = 1.0f;
    g_unklb1x00acb7ac = 1;
    g_unklb1x00acb7a4 = 0;
    GameFog_Reset();
    CutSceneResetTextureAnimationsPrivate(cut);
    return 1;
}

// FUNCTION: LEGOINDY 0x005ffbd0
void CutScenes_Start(CutWorld *world) {
    for (i32 i = 0; i < g_unk00ace914; ++i) {
        CutScene_Start(world, (CUTINFO *)g_unk00ace8a0[i]);
    }
    g_unk00ace914 = 0;
}

void FUN_006a8240(void *p);
