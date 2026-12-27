// legogame/levels_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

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
    u8 pad8[0x14 - 0x8];
    nuvec_s points[2]; // 0x14
    u8 pad2c[0x1f7 - 0x2c];
    u8 point_count; // 0x1f7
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
#include "lb1/nu2api/numath/nuinline_unk.h"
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

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);

extern "C" i32 NuFParPushCom2(nufpar_s *parser, void *a, void *b);

extern "C" LEVELDATA *levelconfig_ldata;
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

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
