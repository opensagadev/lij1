// gameapi/unk_005fb000.cpp: ported from lb1.

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/legogame/leveldata_unk.h"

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
    f32 stop_debris;     // 0x198
    f32 unknown_1a0;     // 0x19c, cleared on start, read by CS_fade_factor
    f32 fade_up_time;    // 0x1a0
    f32 fade_down_time;  // 0x1a4
};

static CUTINFO_s *CS_CutInfo;

extern "C" i32 NuFParGetWord(NUFPAR *parser);

void CS_in_game(NUFPAR *parser) {
    CS_CutInfo->flags = (CS_CutInfo->flags & ~3) | 0x800;
}

void CS_blobshadow_alpha(NUFPAR *parser) {
    i32 alpha = NuFParGetInt(parser);
    if (alpha > 0xfe) {
        alpha = 0xfe;
    } else if (alpha < 0) {
        alpha = 0;
    }
    CS_CutInfo->blob_shadow_alpha = alpha;
}

void CS_blobshadow_fadenear(NUFPAR *parser) {
    CS_CutInfo->blob_shadow_fadenear = NuFParGetInt(parser);
}

void CS_blobshadow_fadefar(NUFPAR *parser) {
    CS_CutInfo->blob_shadow_fadefar = NuFParGetInt(parser);
}

void CS_reflect_range(NUFPAR *parser) {
    CS_CutInfo->reflect_range = NuFParGetInt(parser);
}

void CS_render_group(NUFPAR *parser) {
    CS_CutInfo->render_group = NuFParGetInt(parser);
}

void CS_deb_page(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "level") == 0) {
            CS_CutInfo->flags |= 8;
        } else {
            CS_CutInfo->flags &= ~8;
        }
    }
}

void CS_burnout_threshold(NUFPAR *parser) {
    CS_CutInfo->burnout_threshold = NuFParGetFloat(parser);
    CS_CutInfo->flags |= 0x80;
}

void CS_burnout_intensity(NUFPAR *parser) {
    CS_CutInfo->burnout_intensity = NuFParGetFloat(parser);
    CS_CutInfo->flags |= 0x80;
}

void CS_burnout_flare(NUFPAR *parser) {
    CS_CutInfo->burnout_flare = NuFParGetFloat(parser);
    CS_CutInfo->flags |= 0x80;
}

void CS_draw_world(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            CS_CutInfo->flags |= 2;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
            CS_CutInfo->flags &= ~2;
        }
    }
}

void CS_draw_gizmo_sys(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            CS_CutInfo->flags |= 0x8000;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
            CS_CutInfo->flags &= ~0x8000;
        }
    }
}

void CS_always_load(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x10000;
}

void CS_stop_debris(NUFPAR *parser) {
    CS_CutInfo->stop_debris = NuFParGetFloat(parser);
}

void CS_snap_out(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x10;
}

void CS_cam_only(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x20;
}

void CS_wipe_out(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x100;
}

void CS_new_mode(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x400;
}

void CS_replace_players(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x40;
}

void CS_looping(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x200;
}

void CS_start_cam(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x2000;
}

void CS_super_widescreen(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x4000;
}

void CS_go_through_door(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x10) {
        NuStrCpy(CS_CutInfo->door_name, parser->word_buf);
    }
}

void CS_sfx(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CS_CutInfo->music_handle = music_man.GetTrackHandle(0x10, parser->word_buf);
    }
}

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

extern "C" LEVELDATA *HUB_LDATA;
extern "C" LEVELDATA *LDataList;
extern "C" LEVELDATA *Level_FindByName(char *name, i32 *index);

struct CS_AREADATA_s {
    u8 pad0[0xac];
};

extern "C" CS_AREADATA_s *ADataList;
extern "C" i32 Area_FindStatusLevel(CS_AREADATA_s *area, i32 *index);
extern i32 g_unk00ace884;

void CS_goto_level(NUFPAR *parser) {
    i32 level_index;
    i32 status_index;
    if (NuFParGetWord(parser) == 0) {
        return;
    }
    if (HUB_LDATA != 0 && NuStrICmp(parser->word_buf, "hub") == 0) {
        level_index = HUB_LDATA->index;
    } else {
        Level_FindByName(parser->word_buf, &level_index);
    }
    if (level_index != -1 && (LDataList[level_index].flags & 0x1000000) && g_unk00ace884 != -1) {
        Area_FindStatusLevel(&ADataList[g_unk00ace884], &status_index);
        if (status_index != -1) {
            level_index = status_index;
        }
    }
    CS_CutInfo->goto_level = (i16)level_index;
}

void CS_next_cut_scene(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
        NuStrCpy(CS_CutInfo->next_cutscene, parser->word_buf);
        CS_CutInfo->linked_audio = 1;
    }
}

void CS_level_intro(NUFPAR *parser) {
    CS_CutInfo->flags |= 0x1000;
}

void CS_nearclip(NUFPAR *parser) {
    CS_CutInfo->near_clip = NuFParGetFloat(parser);
}

void CS_farclip(NUFPAR *parser) {
    CS_CutInfo->far_clip = (u16)NuFParGetInt(parser);
}

void CS_hold_audio(NUFPAR *parser) {
    CS_CutInfo->linked_audio = 1;
}

static i32 CS_texanimcount;

void CS_tex_anim(NUFPAR *parser) {
    if (CS_texanimcount < 4) {
        if ((CS_CutInfo->texture_animations[CS_texanimcount].index = NuFParGetInt(parser)) != -1) {
            if ((CS_CutInfo->texture_animations[CS_texanimcount].frame = NuFParGetInt(parser)) >= 1.0f) {
                CS_texanimcount++;
            }
        }
    }
}

static i32 g_unk00ace900;

static void CS_fade(NUFPAR *parser, i32 type) {
    f32 f;
    if (g_unk00ace900 < 2) {
        f = NuFParGetFloat(parser);
        CS_CutInfo->fades[g_unk00ace900].time = f;
        if (f >= 0.0f) {
            f = NuFParGetFloat(parser);
            CS_CutInfo->fades[g_unk00ace900].r = f;
            if (f >= 0.0f) {
                f = NuFParGetFloat(parser);
                CS_CutInfo->fades[g_unk00ace900].g = f;
                if (f >= 0.0f) {
                    f = NuFParGetFloat(parser);
                    CS_CutInfo->fades[g_unk00ace900].b = f;
                    if (f >= 0.0f) {
                        CS_CutInfo->fade_type[g_unk00ace900] = type;
                        g_unk00ace900++;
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

static CS_WORLDINFO_s *CS_worldinfo;

void CS_fadescreen(NUFPAR *parser) {
    CS_fade(parser, 0);
}

void CS_fadefog(NUFPAR *parser) {
    CS_fade(parser, 1);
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
