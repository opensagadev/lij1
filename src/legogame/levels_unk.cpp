// legogame/levels_unk.cpp: ported from lb1.
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
i32 g_unk009361c4 = 100;

struct Unklb1x00503f10View {
    char pad0[0x28];
    f32 value;
};
struct GameObject_s;

struct Unk004fdce0Bolt {
    u8 pad0[0x100];
    i16 platform; // 0x100
};
struct nuvec_s;
struct PlayerView_lb1x0060cfb0;

#define FACT_ACT(o) ((o) && ((o)->flags & 1) && ((o)->flags & 2))

struct Unklb1x_504_850Msg {
    char pad0[0x28];
    f32 value;
};
struct Unklb1x00503f10View;
#define UNKlb1x_504_850_SHOW(G)                                                                                                            \
    if (((Unklb1x_504_850Msg *)g_unklb1x009ca268)->value < 2.0f) {                                                                         \
        i32 i;                                                                                                                             \
        for (i = 0; i < (G)->spec->count; i++) {                                                                                           \
            NuSpecialSetVisibility((G)->spec->items + i * 0x28 + 4, 1);                                                                    \
        }                                                                                                                                  \
    } else {                                                                                                                               \
        GizBuildit_SetVisibility((GIZBUILDIT *)(G), 1);                                                                                    \
    }
struct Unklb1x_510_3a0Obj;

struct __declspec(align(16)) V4_lb1x_509_410 {
    f32 x, y, z, w;

    V4_lb1x_509_410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {
    }
};
struct AILOCATORSET_s;
struct GameObject_s;
struct GameObject_s;
struct AIAREA_s;

struct Unk00509fe0AiSys {
    u8 pad0[0x244];
    struct AIAREA_s *areas; // 0x244
};

struct AIAREA_s {
    u8 pad0[0x38];
    Unk00509fe0AiSys *sys; // 0x38
    u8 pad3c[0x40 - 0x3c];
};
struct GameObject_s;

struct AILOCATORSET_s {
    char name[0x10];
    i8 locator_count;
    u8 pad11[3];
    u8 *locator_entries;
};
struct GAMEANIMSET_s;

typedef struct GAMEANIMSET_s GAMEANIMSET;

struct Unklb1x_510_3a0Obj {
    i32 i0;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[9];
    f32 v10[4];
    char pad20[0x10];
    f32 f30;
    f32 f34;
    f32 f38;
    char pad3c[4];
    f32 f40;
    char pad44[4];
    i32 v48[3];
};

struct __declspec(align(16)) Viewlb1x_50b_7f0Vec {
    f32 x, y, z, w;
};
struct AILOCATORSET_s;

// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(struct AISYS *, nuvec_s *, void *, nuvec_s *, struct AIPATH *, i32);

// A macro: the original reads the locator global again for every access.
#define UNK_lb1x00502810_LANE(special, locator)                                                                                            \
    if (NuSpecialExistsFn(&special)) {                                                                                                     \
        locator->pos = *NuSpecialGetDrawPos(&special);                                                                                     \
        locator->pos.z -= 1.0;                                                                                                             \
        locator->pos.y = GameShadow(NULL, &locator->pos, 0.2f, -1);                                                                        \
        ((Unk00449a10Fn)AISysGetPathPos2)((struct AISYS *)world->aiSys2bf8, &locator->pos, &locator->path, &locator->pos, NULL, 0xff);     \
    }
struct Unk004fdce0Bolt;
struct CABLE_s;

struct CABLE_s {
    GameObject_s *source; // 0x00
    GameObject_s *target; // 0x04
    nuvec_s points[2];    // 0x08
    u8 pad20[0x1eb - 0x20];
    u8 point_count; // 0x1eb
};

struct Unk505b70Entry {
    GameObject_s *obj;
    u8 flag;
    char pad5[3];
};

#define HELI_LIST ((Unk505b70Entry *)g_unklb1x009ce870)

#define UNK_PADCHECK(obj, msg, id)                                                                                                         \
    if (obj != NULL && msg != NULL && ((Unklb1x_504_850Msg *)msg)->value != 0.0f) {                                                        \
        if (((Unklb1x_504_850Msg *)msg)->value == 1.0f && (u16)player->type15b0 == id)                                                     \
            obj->flags &= 0xffffbfff;                                                                                                      \
        if (((Unklb1x_504_850Msg *)msg)->value == 2.0f && (u16)player2->type15b0 == id)                                                    \
            obj->flags &= 0xffffbfff;                                                                                                      \
    }

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/leveldata_unk.h"

struct VuVector {
    f32 x, y, z, w;
};

struct __declspec(align(16)) VuMtx {
    f32 m[12];
    f32 t[4]; // 0x30

    void SetTranslation(const VuVector &v);
    void FUN_lb1x00512c00(const VuVector &v);
    VuMtx FUN_lb1x00512c90(const VuMtx &b) const;
    void FUN_lb1x00512c30(i32 *rot);
    VuMtx &FUN_lb1x00512c50(const VuMtx &b);
    VuMtx &FUN_lb1x00512c70(const VuMtx &b);
    void FUN_lb1x005133e0();
    void FUN_lb1x00516690();
};
struct SCMTL_s;

struct __declspec(align(16)) ShopTextVec {
    f32 x, y, z, w;

    ShopTextVec() {
    }

    ShopTextVec(f32 a, f32 b, f32 c, f32 d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct SCMTL_s {
    u8 pad0[0x40];
    u32 flags; // 0x40
    u8 pad44[0x54 - 0x44];

    struct {
        f32 x, y, z;
    } v54; // 0x54

    u8 pad60[0x70 - 0x60];
    f32 f70; // 0x70
    u16 tid; // 0x74
    u8 pad76[0xb8 - 0x76];
    u16 tid_b8; // 0xb8
};

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" i32 NuFParInterpretWord(NUFPAR *parser);

extern "C" void NuFParDestroy(NUFPAR *parser);

struct __declspec(align(16)) Unklb1x_517_d90Vec {
    f32 x, y, z, w;
};

struct PlayerView_lb1x0060cfb0 {
    char pad0[0x1fc];
    u32 flags;
    char pad1[0x15b0 - 0x200];
    u16 w;
};

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

void LC_AL_sfx_ambient(struct nufpar_s *);
void LC_AL_conveyor(struct nufpar_s *);
void LC_AL_char_clip_dist(struct nufpar_s *);

nufpcomjmp_s g_unk00936438[4] = {
    {"sfx_ambient", LC_AL_sfx_ambient}, {"conveyor", LC_AL_conveyor}, {"char_clip_dist", LC_AL_char_clip_dist}, {0}};

void LC_BL_mipmapmode(struct nufpar_s *);
void LC_BL_fix_strobing_anims(struct nufpar_s *);
void LC_BL_max_ter_groups(struct nufpar_s *);
void LC_BL_max_ter_platforms(struct nufpar_s *);

nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5] = {{"mipmapmode", LC_BL_mipmapmode},
                                                          {"fix_strobing_anims", LC_BL_fix_strobing_anims},
                                                          {"max_ter_groups", LC_BL_max_ter_groups},
                                                          {"max_ter_platforms", LC_BL_max_ter_platforms},
                                                          {0}};

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);

extern "C" i32 NuFParPushCom2(nufpar_s *parser, void *a, void *b);

extern "C" LEVELDATA *levelconfig_ldata;

typedef void (*LEVELFIXUPFN)(void);

void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords) {
    NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
    if (parser == 0) {
        return;
    }

    levelconfig_ldata = level;
    NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
    }
    NuFParDestroy(parser);
}

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 legogame/levels_unk.cpp
static void LC_AL_SetFlags(NUFPAR *parser, u32 flag) {
    levelconfig_ldata->flags |= flag;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~flag;
    }
}

void Unk_InlineUser_005f0980(NUFPAR *parser, u32 a, u32 b) {
    LC_AL_SetFlags(parser, a);
    LC_AL_SetFlags(parser, b);
}

void LC_AL_conveyor(NUFPAR *fp) {
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
            levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
        } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
            levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
        }
    }
}
struct Unklb1x_60f_100Mission;

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern nufpcomjmp_s *g_unk00acc94c;
extern i32 g_unk_00acc950;

// from lb1 legogame/unk_0060d0d0.cpp
void Unk_SetPair_005efda0(i32 a, i32 b) {
    (*(i32 *)&g_unk00acc94c) = a;
    g_unk_00acc950 = b;
}

extern "C" NUFPAR *NuFParCreate(char *filename);
void Unk_005efcc0(...);
extern LEVELDATA *g_unk00acc930;
extern LEVELDATA *g_unk00acc934;
struct NuPadUnk006dd5b0;

// from lb1 legogame/unk_0060d0d0.cpp
LEVELDATA *Levels_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out,
                                void (*set_defaults_fn)(LEVELDATA *)) {
    NUFPAR *parser;
    LEVELDATA *level_data;
    LEVELDATA *current_level;
    i32 in_level_config;
    i32 level_count;

    parser = NuFParCreate(path);
    if (parser == 0) {
        Unk_005efcc0(path);
    }
    g_unk009361c4 = max_count;
    level_data = (LEVELDATA *)((buffer->addr + 3) & ~3u);
    buffer->void_ptr = level_data;
    current_level = level_data;
    level_count = 0;
    in_level_config = 0;

    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (parser->word_buf[0] == '\0') {
            continue;
        }

        if (in_level_config) {
            if (NuStrICmp(parser->word_buf, "level_end") == 0) {
                in_level_config = 0;
                if (current_level->dir[0] == '\0' || current_level->name[0] == '\0' || (current_level->flags & 0x200) != 0) {
                    continue;
                }

                if ((current_level->flags & 0x10000) != 0) {
                    g_unk00acc930 = current_level;
                }
                if ((current_level->flags & 0x20000) != 0) {
                    g_unk00acc934 = current_level;
                }

                level_count++;
                current_level++;
                continue;
            }

            if (NuStrICmp(parser->word_buf, "dir") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
                    NuStrCpy(current_level->dir, parser->word_buf);
                }
            } else if (NuStrICmp(parser->word_buf, "file") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x20) {
                    NuStrCpy(current_level->name, parser->word_buf);
                }
            }

            if (NuStrICmp(parser->word_buf, "test_level") == 0) {
                current_level->flags |= 0x200;
            } else if (NuStrICmp(parser->word_buf, "hub_level") == 0) {
                current_level->flags |= 0x1000000;
            } else if (NuStrICmp(parser->word_buf, "shop_level") == 0) {
                current_level->flags |= 0x8000000;
            } else if (NuStrICmp(parser->word_buf, "minikit_level") == 0) {
                current_level->flags |= 0x2000000;
            } else if (NuStrICmp(parser->word_buf, "customiser_level") == 0) {
                current_level->flags |= 0x4000000;
            } else if (NuStrICmp(parser->word_buf, "intro_level") == 0) {
                current_level->flags |= 0x20;
            } else if (NuStrICmp(parser->word_buf, "midtro_level") == 0 || NuStrICmp(parser->word_buf, "cutscene_level") == 0) {
                current_level->flags |= 0x40;
            } else if (NuStrICmp(parser->word_buf, "outro_level") == 0) {
                current_level->flags |= 0x80;
            } else if (NuStrICmp(parser->word_buf, "status_level") == 0) {
                current_level->flags &= ~2;
                current_level->flags &= ~8;
                current_level->flags |= 0x400;
            } else if (NuStrICmp(parser->word_buf, "newgame_level") == 0) {
                if (g_unk00acc930 == 0) {
                    current_level->flags |= 0x10000;
                }
            } else if (NuStrICmp(parser->word_buf, "loadgame_level") == 0) {
                if (g_unk00acc934 == 0) {
                    current_level->flags |= 0x20000;
                }
            } else if (NuStrICmp(parser->word_buf, "name_id") == 0 || NuStrICmp(parser->word_buf, "name") == 0) {
                current_level->name_id = NuFParGetInt(parser);
            }
            continue;
        }

        if (NuStrICmp(parser->word_buf, "level_start") == 0 && level_count < g_unk009361c4) {
            in_level_config = 1;
            current_level->dir[0] = '\0';
            current_level->name[0] = '\0';
            current_level->name_id = -1;
            current_level->index = (i16)level_count;
            current_level->flags = 0xe;
            current_level->fns[0] = 0;
            current_level->fns[1] = 0;
            current_level->fns[2] = 0;
            current_level->fns[3] = 0;
            current_level->fns[4] = 0;
            current_level->fns[5] = 0;
            current_level->fns[6] = 0;
            current_level->fns[7] = 0;

            current_level->farclip_hack = 0.1f;
            current_level->nearclip = 0.15f;
            current_level->farclip = 20000;
            current_level->backr_bottom = 0;
            current_level->backr_top = 0;
            current_level->backg_bottom = 0;
            current_level->backg_top = 0;
            current_level->backb_bottom = 0;
            current_level->backb_top = 0;

            current_level->sfx_ambient = -1;
            current_level->max_ter_platforms = 0x80;
            current_level->max_ter_groups = 0x100;
            current_level->music_other_index = -1;
            current_level->mipmapmode = 3;
            current_level->blobshadow_alpha = 0x7f;
            current_level->dfs_mode = -1;
            current_level->area_index = -1;
            current_level->cam_tilt = 0.0f;
            current_level->hover_height = 0.0f;

            current_level->waterripple_startcol_r = 0x50;
            current_level->waterripple_startcol_g = 0x50;
            current_level->waterripple_startcol_b = 0x50;
            current_level->waterripple_startcol_a = 0x32;
            current_level->waterripple_endcol_r = 0;
            current_level->waterripple_endcol_g = 0;
            current_level->waterripple_endcol_b = 0;
            current_level->waterripple_endcol_a = 0;

            current_level->waterripple_life = 0.5f;
            current_level->cam_pullback_dist = 0.0f;
            current_level->cam_lateral_dist = 0.0f;
            current_level->cam_look_rot_mul_x = 1.0f;
            current_level->cam_look_rot_mul_y = 1.0f;
            current_level->reflect_y = 2000000.0f;
            current_level->area_level_index = -1;
            current_level->blob_shadow_fade_near = 5;
            current_level->blob_shadow_fade_far = 10;
            current_level->campos_seek = 5;
            current_level->camang_seek = 5;
            current_level->reflect_range = 10;
            current_level->raycaststep = 5;
            current_level->plat_scan_dist = 5;
            current_level->conveyor_x_speed = 0.0f;
            current_level->conveyor_z_speed = 0.0f;
            current_level->char_clip_dist = 0.0f;

            current_level->music_tracks[0][0] = -1;
            current_level->music_tracks[1][0] = -1;
            current_level->music_tracks[2][0] = -1;
            current_level->music_tracks[0][1] = -1;
            current_level->music_tracks[1][1] = -1;
            current_level->music_tracks[2][1] = -1;

            if (set_defaults_fn != 0) {
                set_defaults_fn(current_level);
            }
        }
    }

    NuFParDestroy((nufpar_s *)((struct NuPadUnk006dd5b0 *)parser));
    if (level_count > 0) {
        buffer->void_ptr = current_level;
        if (count_out != 0) {
            *count_out = level_count;
        }
        return level_data;
    }
    Unk_005efcc0(path);
    return 0;
}

extern "C" i32 LEVELCOUNT;
extern "C" LEVELDATA *LDataList;

// from lb1 legogame/unk_0060d0d0.cpp
LEVELDATA *Level_FindByName(char *name, i32 *idx_out) {
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (NuStrICmp(LDataList[i].name, name) == 0) {
            if (idx_out != 0) {
                *idx_out = i;
            }

            return &LDataList[i];
        }
    }

    if (idx_out != 0) {
        *idx_out = -1;
    }

    return 0;
}

// from lb1 legogame/unk_0060d0d0.cpp
LEVELDATA *Level_FindByFlags(u32 mask, u32 value, i32 *idx_out) {
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if ((LDataList[i].flags & mask) == value) {
            if (idx_out != 0) {
                *idx_out = i;
            }
            return &LDataList[i];
        }
    }

    if (idx_out != 0) {
        *idx_out = -1;
    }
    return 0;
}

// Batman's table carries ten callbacks (saga has seven), copied to
// LEVELDATA +0x68..+0x8c.
typedef struct LEVELFIXUP {
    char *name;
    LEVELDATA **level;
    LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

// from lb1 legogame/unk_0060d0d0.cpp
void Levels_FixUp(LEVELFIXUP *fixup) {
    if (fixup == NULL) {
        return;
    }
    for (; fixup->name != NULL; fixup++) {
        if (fixup->level == NULL || *fixup->level != NULL) {
            continue;
        }
        LEVELDATA *level = Level_FindByName(fixup->name, NULL);
        *fixup->level = level;
        if (level == NULL) {
            continue;
        }
        if (fixup->fns[0] != NULL) {
            level->fns[0] = fixup->fns[0];
        }
        if (fixup->fns[1] != NULL) {
            level->fns[1] = fixup->fns[1];
        }
        if (fixup->fns[2] != NULL) {
            level->fns[2] = fixup->fns[2];
        }
        if (fixup->fns[3] != NULL) {
            level->fns[3] = fixup->fns[3];
        }
        if (fixup->fns[4] != NULL) {
            level->fns[4] = fixup->fns[4];
        }
        if (fixup->fns[5] != NULL) {
            level->fns[5] = fixup->fns[5];
        }
        if (fixup->fns[6] != NULL) {
            level->fns[6] = fixup->fns[6];
        }
        if (fixup->fns[7] != NULL) {
            level->fns[7] = fixup->fns[7];
        }
        if (fixup->fns[8] != NULL) {
            level->fns[8] = fixup->fns[8];
        }
        if (fixup->fns[9] != NULL) {
            level->fns[9] = fixup->fns[9];
        }
    }
}

void LC_BL_mipmapmode(NUFPAR *parser) {
    levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

void LC_BL_max_ter_groups(NUFPAR *parser) {
    levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

void LC_BL_max_ter_platforms(NUFPAR *parser) {
    levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

void LC_AL_backr_top(NUFPAR *parser) {
    levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

void LC_AL_backg_top(NUFPAR *parser) {
    levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

void LC_AL_backb_top(NUFPAR *parser) {
    levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

void LC_AL_backr_bottom(NUFPAR *parser) {
    levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

void LC_AL_backg_bottom(NUFPAR *parser) {
    levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

void LC_AL_backb_bottom(NUFPAR *parser) {
    levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

void LC_AL_hover_height(NUFPAR *parser) {
    levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

void LC_AL_blobshadow_alpha(NUFPAR *parser) {
    levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
    levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
    levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

void LC_AL_reflect_range(NUFPAR *parser) {
    levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

void LC_AL_reflect_y(NUFPAR *parser) {
    levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

void LC_AL_cam_tilt(NUFPAR *parser) {
    levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

void LC_AL_raycaststep(NUFPAR *parser) {
    levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

void LC_AL_plat_scan_dist(NUFPAR *parser) {
    levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

void LC_AL_waterripple_life(NUFPAR *parser) {
    levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
    levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
    levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

void LC_AL_campos_seek(NUFPAR *parser) {
    levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

void LC_AL_camang_seek(NUFPAR *parser) {
    levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

void LC_AL_shadowtype(NUFPAR *parser) {
    levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

void LC_AL_char_clip_dist(NUFPAR *parser) {
    levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

void LC_AL_backr(NUFPAR *parser) {
    levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

void LC_AL_backg(NUFPAR *parser) {
    levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

void LC_AL_backb(NUFPAR *parser) {
    levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

void LC_BL_fix_strobing_anims(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x100;
}

void LC_AL_metal(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x1000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x1000;
    }
}

void LC_AL_in_space(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x40000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x40000;
    }
}

void LC_AL_override_nopickupgravity(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x400000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x400000;
    }
}

void LC_AL_pickups_to_panel(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x80000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x80000;
    }
}

void LC_AL_forget_takeovers(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x100000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x100000;
    }
}

void LC_AL_narrow_socks(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x200000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x200000;
    }
}

void LC_AL_camera_rain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x4000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x4000;
    }
}

void LC_AL_terrain_rain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x8000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x8000;
    }
}

void LC_AL_double_score(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x800;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x800;
    }
}

void LC_AL_flat_terrain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x10;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x10;
    }
}

extern "C" i32 GetSfxId(char *name);

void LC_AL_farclip_hack(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.1f) {
        v = 0.1f;
    } else if (v > 50.0f) {
        v = 50.0f;
    }
    levelconfig_ldata->farclip_hack = v;
}

void LC_AL_farclip(NUFPAR *parser) {
    i32 v = NuFParGetInt(parser);
    if (v < 10) {
        v = 10;
    } else if (v > 20000) {
        v = 20000;
    }
    levelconfig_ldata->farclip = v;
}

void LC_AL_nearclip(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.001f) {
        v = 0.001f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    levelconfig_ldata->nearclip = v;
}

void LC_AL_hidden_icons(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            levelconfig_ldata->flags &= ~0x800000;
            return;
        }
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            levelconfig_ldata->flags |= 0x800000;
        }
    }
}

void LC_AL_cam_pullback_dist(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.0f) {
        v = 0.0f;
    }
    levelconfig_ldata->cam_pullback_dist = v;
}

void LC_AL_cam_lateral_dist(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.0f) {
        v = 0.0f;
    }
    levelconfig_ldata->cam_lateral_dist = v;
}

void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    levelconfig_ldata->cam_look_rot_mul_y = v;
    levelconfig_ldata->cam_look_rot_mul_x = v;
}

void LC_AL_music(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->music_tracks[0][0] = music_man.GetTrackHandle(1, parser->word_buf);
        levelconfig_ldata->music_tracks[1][0] = music_man.GetTrackHandle(2, parser->word_buf);
        levelconfig_ldata->music_tracks[2][0] = music_man.GetTrackHandle(0x20, parser->word_buf);
    }
}

void LC_AL_music_other(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->music_tracks[0][1] = music_man.GetTrackHandle(1, parser->word_buf);
        levelconfig_ldata->music_tracks[1][1] = music_man.GetTrackHandle(2, parser->word_buf);
        levelconfig_ldata->music_tracks[2][1] = music_man.GetTrackHandle(0x20, parser->word_buf);
    }
}

void LC_AL_sfx_ambient(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->sfx_ambient = GetSfxId(parser->word_buf);
    }
}

struct Unklb1x_60f_100Mission {
    char pad0[0x12];
    i8 v;
};

typedef void (*LoadLevelFnlb1x0060f2c0)(LEVELDATA *, i32, i32, i32);
