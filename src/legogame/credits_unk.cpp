// legogame/credits_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

struct V3 {
    int x, y, z;
};

struct Unklb1x_4a8_4c0Vec {
    f32 x, y, z;
};

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
    u8 pad0[0x1b];
    u8 flags1b; // 0x1b
    u8 pad1[0x20 - 0x1c];
};

struct Unk_LastAData {
    u8 pad0[0x8e];
    char b8e; // 0x8e
};

extern f32 g_unk_00acc8c8;

extern f32 g_unk_00acc8cc;

void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

struct Unk4a64e0Entry {
    i16 id;
    u8 b2;
    u8 b3;
};

// Annotated where the class is defined (unk_lb1x00512060.cpp).
struct LoadScreenDisplay {
    static i32 m_bForceAllVisible;
};

struct Unk4a6580Area {
    char dir[0x40];
    char file[0x78 - 0x40];
    i16 s78; // text id
    i16 s7a;

    union {
        u32 flags; // 0x7c

        struct {
            u32 : 2;
            u32 bonus_area : 1;
        };
    };

    u8 pad80[0x8e - 0x80];
    i8 b8e;
    u8 pad8f[0xa0 - 0x8f];
    i16 first_line; // 0xa0
    u8 line_count;  // 0xa2
    u8 pada3[0xac - 0xa3];
    Unk4a64e0Entry *hub_ids;
    void *player_item_types; // 0xb0
    u8 padb4[0xbc - 0xb4];
};

struct Unk4a6580Coll {
    u8 *list;
    u16 pad4;
    u16 count;
};

struct Unk4a84c0Cd2 {
    u8 pad0[0xa8];
    f32 fa8;
    f32 fac;
    u8 padb0[0x221 - 0xb0];
    i8 b221;
};

struct Unk4a6580Cdata {
    u32 f0;
    u32 flags;
    u32 f8;
    u32 fc;
    i32 f10;
    u8 pad14[0x24 - 0x14];
    Unk4a84c0Cd2 *p24;
    u8 pad28[0x34 - 0x28];
    f32 f34;
    u8 pad38[0x48 - 0x38];
};

struct Unklb1x_4a6_580Gc {
    i32 f0;
    u8 pad4[0x140 - 4];
    i32 f140;
    u8 pad144[0x158 - 0x144];
    u32 f158;
    u8 pad15c[0x214 - 0x15c];
    i8 b214;
    u8 pad215[0x240 - 0x215];
};

struct Unk4a6580Arcade {
    u32 f0;
    u32 f4;
    u32 f8;
};

struct Unk4a6580Coll;

struct SCENESPECIALPROGRESS {
    u32 a;
    u32 b;
};

struct SCENEPROGRESS {
    SCENESPECIALPROGRESS specials[1];
};

int NuSpecialGetNumSpecials(nugscn_s *scene);

int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags);

void NuSpecialGetNext(nuhspecial_s *special);

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

extern nuhspecial_s g_unk009c33b8[];

extern f32 g_unk009c3310;

extern f32 g_unk009c3318;

extern f32 FRAMETIME;

f32 SeekLinearF(f32 current, f32 target, f32 step);

i32 GetMenuID();

i32 NuSpecialExistsFn(nuhspecial_s *special);

extern i32 Text_Language;

extern Unk4a64e0Entry g_unk009c30f8[];

extern i32 g_unk009c3d08;

extern i16 g_unk00aadf90[];

// from lb1 legogame/credits_unk.cpp
static i32 Unk_AddCreditEntry(i32 id, u8 flag) {
    i32 count;
    i32 i;
    if (id == -1) {
    full:
        return 0;
    }
    count = g_unk009c3d08;
    if (count >= 0x30) {
        goto full;
    }
    if (count < 2) {
        g_unk00aadf90[count] = (i16)id;
    }
    for (i = 0; i < count; i++) {
        if (g_unk009c30f8[i].id == id) {
            return 0;
        }
    }
    g_unk009c30f8[count].id = (i16)id;
    g_unk009c30f8[count].b2 = 1;
    g_unk009c30f8[count].b3 = flag;
    count++;
    g_unk009c3d08 = count;
    g_unk009c30f8[count].id = -1;
    return 1;
}

i32 Unk_InlineUser_004a7e90(i32 id, u8 flag) {
    return Unk_AddCreditEntry(id, flag);
}

static void Titles_GetName(char *name, char *name2) {
    switch (Text_Language) {
        case 5:
            NuStrCpy(name, "titles_french");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_french");
            }
            break;
        case 4:
            NuStrCpy(name, "titles_german");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_german");
            }
            break;
        case 7:
            NuStrCpy(name, "titles_italian");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_italian");
            }
            break;
        case 6:
            NuStrCpy(name, "titles_spanish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_spanish");
            }
            break;
        case 10:
            NuStrCpy(name, "titles_danish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_danish");
            }
            break;
        default:
            if (Text_Language == 3) {
                NuStrCpy(name, "titles_us");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_us");
                }
            } else {
                NuStrCpy(name, "titles_uk");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_uk");
                }
            }
            break;
    }
}

void Unk_InlineUser_004a87a0(char *name, char *name2) {
    Titles_GetName(name, name2);
}

void Titles_Update(WORLDINFO_s *world) {
    if (NuSpecialExistsFn(&g_unk009c33b8[0]) != 0) {
        i32 menu = GetMenuID();
        f32 target = (menu == -1 || menu == 0 || menu == 1) ? 1.0f : 0.0f;
        g_unk009c3310 = SeekLinearF(g_unk009c3310, target, FRAMETIME + FRAMETIME);
    }
    g_unk009c3318 = SeekLinearF(g_unk009c3318, 1.0f, FRAMETIME + FRAMETIME);
    g_unk_00acc8cc = (GetMenuID() == 0 && GameTimer.time_elapsed >= 4.0f) ? 1.0f : 0.0f;
    g_unk_00acc8c8 = SeekLinearF(g_unk_00acc8c8, g_unk_00acc8cc, FRAMETIME + FRAMETIME);
}

struct TitleFade {
    f32 x, y, z, t0, t1;
};

struct UnkBitWorld {
    u8 pad0[0x2e7c];
    u32 bits[4]; // 0x2e7c
};

struct Unklb1x_4a7_630Progress {
    u8 pad0[0x2dbc];
    char disabled_effect_names[12][16]; // 0x2dbc
};

// 0xdc-byte entries of WORLDINFO_s::processors.
struct LEVELSCRIPTPROCESS_s {
    char name[0x10]; // 0x00

    struct {
        u8 pad0[0x14];
        f32 params[4]; // 0x24
        u8 pad24[0xcc - 0x24];
    } processor; // 0x10, AISCRIPTPROCESS
};

struct LEVEL_PROGRESS_SCRIPT {
    char name[0x10];
    f32 params[4];
};

struct LEVEL_PROGRESS {
    u8 pad0[0x2828];
    LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x2828
};

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

struct LEVELDATA_s;

struct GAMEANIMSYS_s;

// from lb1 legogame/credits_unk.cpp
static void FUN_004a9390(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *processor, LEVEL_PROGRESS *progress) {
    i32 index;
    i32 parameter;

    if (progress == NULL || processor == NULL || NuStrLen(processor->name) == 0) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(progress->scripts[index].name) == 0) {
            NuStrCpy(WORLD_PROGRESS(world)->scripts[index].name, processor->name);
            for (parameter = 0; parameter < 4; ++parameter) {
                progress->scripts[index].params[parameter] = processor->processor.params[parameter];
            }
            break;
        } else if (NuStrICmp(progress->scripts[index].name, processor->name) == 0) {
            for (parameter = 0; parameter < 4; ++parameter) {
                progress->scripts[index].params[parameter] = processor->processor.params[parameter];
            }
            break;
        }
    }
}

void Unk_InlineUser_004a9390(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *processor, LEVEL_PROGRESS *progress) {
    FUN_004a9390(world, processor, progress);
}

void LevelScriptReStoreProgress(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *process) {
    i32 index;
    i32 parameter;
    if (WORLD_PROGRESS(world) == NULL || process == NULL || NuStrLen(process->name) == 0) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(WORLD_PROGRESS(world)->scripts[index].name) == 0) {
            break;
        }
        if (NuStrICmp(WORLD_PROGRESS(world)->scripts[index].name, process->name) == 0) {
            for (parameter = 0; parameter < 4; ++parameter) {
                process->processor.params[parameter] = WORLD_PROGRESS(world)->scripts[index].params[parameter];
            }
            break;
        }
    }
}

struct Unk4a7e70Dialog {
    char pad0[0xa0];
    i16 first_line;
    u8 line_count;
};

struct Objlb1x_4a9_b20 {
    char pad0[0x1f8];
    u32 f1f8;
    u8 f1fc;
    char pad1[0x114c - 0x1fd];
    void *f114c;
    char pad2[0x1648 - 0x1150];
};

struct Unklb1x_4a8_340Level {
    char pad0[0x62];
    i16 index; // 0x62
    u32 f64;
    char pad68[0xab - 0x68];
    i8 area; // 0xab
    char padac[0x150 - 0xac];
};

struct Unk4a8340Entry {
    char pad0[0x7c];
    u32 flags;
    char pad80[0x94 - 0x80];
    i16 s94;
    char pad96[0xbc - 0x96];
};

struct Unklb1x_4a8_4c0Model;

struct Unklb1x_4a8_4c0Mp4 {
    u8 pad0[0x1a0];
    u8 f1a0;
};

struct Unklb1x_4a8_4c0Model {
    i16 id;
    u8 b2;
    u8 loaded;
    Unklb1x_4a8_4c0Mp4 *p4;
    i32 pad8;
    i32 *anims;
};

// The first 0x280 bytes of a GameObject_s (saga APIOBJECT).
struct Unk4a84c0Api {
    i32 pad0[0x14];
    Unklb1x_4a8_4c0Model *model;    // 0x50
    Unk4a6580Cdata *character_data; // 0x54
    i32 pad58[0x8a];
};

struct Unk4a9310DisplayList {
    u8 pad0[0x74];
    u32 flags; // 0x74
};

struct Unk4a9310CharEntry {
    i16 id;
    i16 pad2;
    void *ptr; // 0x04
    u8 pad8[0x6c - 8];
};

struct Unk4a9310CharSys {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[4];
    Unk4a9310CharEntry *entries; // 0x18
    i16 *remap;                  // 0x1c
};

struct SPROG_ENTRY {
    u32 frame : 11;
    u32 visible : 1;
    u32 playing : 1;
    u32 waiting : 1;
    u32 repeating : 1;
    u32 unused : 17;
    f32 tfactor;
};

struct SPROG {
    SPROG_ENTRY specials[0x500];
};

struct SPROG_SCN {
    char pad0[0x54];
    void **anim_data;
};

struct SPROG_ANIM {
    char pad0[0x40];
    f32 tfactor;
    char pad44[8];
    f32 ltime;
    u32 flags;
    f32 fparam1;
    char pad58[4];
    u16 animation_index;
};

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

void StoreSceneProgress(SPROG_SCN *scene, SPROG *progress, i32 copy_tfactor) {
    nuhspecial_s special;
    SPROG_ANIM *animation;
    i32 count;
    i32 i;

    if (scene == NULL || progress == NULL) {
        return;
    }
    memset(progress, 0, sizeof(*progress));
    count = NuSpecialGetNumSpecials((nugscn_s *)scene);
    for (i = 0; i < count; ++i) {
        if (i != 0) {
            NuSpecialGetNext(&special);
        } else {
            NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
        }
        progress->specials[i].visible = NuSpecialGetVisibilityFn(&special);
        if (scene->anim_data == NULL) {
            continue;
        }
        animation = (SPROG_ANIM *)NuSpecialGetInstAnim(&special);
        if (animation == NULL || scene->anim_data[animation->animation_index] == NULL) {
            continue;
        }
        if (animation->ltime <= 2048.0f && animation->ltime >= 0.0f) {
            progress->specials[i].frame = (u32)animation->ltime;
        } else {
            progress->specials[i].frame = 1;
        }
        progress->specials[i].playing = animation->flags & 1;
        progress->specials[i].waiting = (animation->flags >> 2) & 1;
        progress->specials[i].repeating = (animation->flags >> 3) & 1;
        progress->specials[i].tfactor = animation->tfactor;
        if (copy_tfactor != 0) {
            animation->fparam1 = animation->tfactor;
        }
    }
}

struct RS_M {
    f32 m[16];
};

struct RS_ANIM {
    RS_M matrix;
    f32 tfactor;
    char pad44[8];
    f32 ltime;
    u32 flags;
    char pad54[4];
    f32 prev_eval_time;
    u16 animation_index;
    char pad5e[2];
};

struct RS_SCN {
    char pad0[0x4c];
    RS_ANIM *instance_animations;
    RS_M *instance_animation_matrices;
    void **instance_animation_data;
};

struct RS_PROG {
    SPROG_ENTRY specials[0x500];
};

extern "C" void NuAnimData2CalcMatrix(void *data, int a, f32 t, void *mtx);

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);

void NuSpecialUpdate(nuhspecial_s *sp);

void ResetScene(RS_SCN *scene, RS_PROG *progress) {
    i32 count;
    i32 i;
    nuhspecial_s special;
    RS_ANIM *animation;
    void *data;
    RS_M *base;
    u32 packed;
    if (scene == NULL || progress == NULL) {
        return;
    }
    count = NuSpecialGetNumSpecials((nugscn_s *)scene);
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; ++i) {
        if (i != 0) {
            NuSpecialGetNext(&special);
        } else {
            NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
        }
        packed = ((u32 *)progress)[i * 2];
        NuSpecialSetVisibility(&special, (packed >> 11) & 1);
        base = (RS_M *)NuSpecialGetMtx(&special);
        NuSpecialSetDrawMtx(&special, (numtx_s *)base);
        NuSpecialUpdate(&special);
        if (scene->instance_animation_data == NULL) {
            continue;
        }
        animation = (RS_ANIM *)NuSpecialGetInstAnim(&special);
        if (animation == NULL) {
            continue;
        }
        data = scene->instance_animation_data[animation->animation_index];
        if (data == NULL) {
            continue;
        }
        animation->ltime = (f32)(((u32 *)progress)[i * 2] & 0x7ff);
        packed = ((u32 *)progress)[i * 2];
        animation->flags = (animation->flags & ~1u) | ((packed >> 12) & 1);
        packed = ((u32 *)progress)[i * 2];
        animation->flags = (animation->flags & ~4u) | ((packed >> 11) & 4);
        packed = ((u32 *)progress)[i * 2];
        animation->flags = (animation->flags & ~8u) | ((packed >> 11) & 8);
        animation->tfactor = ((f32 *)progress)[i * 2 + 1];
        animation->prev_eval_time = animation->ltime;
        NuAnimData2CalcMatrix(data, 0, animation->ltime, &animation->matrix);
        scene->instance_animation_matrices[animation - scene->instance_animations] = animation->matrix;
        animation->matrix.m[12] += base->m[12];
        animation->matrix.m[13] += base->m[13];
        animation->matrix.m[14] += base->m[14];
    }
}

extern "C" SCENESPECIALPROGRESS *FindSceneStateObj(nugscn_s *scene, SCENEPROGRESS *progress, nuhspecial_s *target) {
    i32 count;
    i32 i;
    nuhspecial_s special;
    if (scene != 0 && progress != 0 && target != 0) {
        count = NuSpecialGetNumSpecials(scene);
        if (count == 0) {
            return 0;
        }
        for (i = 0; i < count; ++i) {
            if (i != 0) {
                NuSpecialGetNext(&special);
            } else {
                NuSpecialGetFirst(scene, &special, 1);
            }
            if (NuSpecialCompare(&special, target)) {
                return &progress->specials[i];
            }
        }
    }
    return 0;
}

extern nuvec_s v000;

// Views of the portal fields of nugscn_s and its display list.
struct Unk4abd70Vec4 {
    f32 x, y, z, w;
};

struct Unk4aa1b0Bounds {
    Unk4abd70Vec4 center;
    Unk4abd70Vec4 extent;
};

struct Unk4aa1b0DisplayList {
    u8 pad0[0x74];
    u32 : 5;
    u32 material_layer_mask : 8;
    u32 : 1;
    u32 center_extent_bounds : 1; // 0x74 bit 14
};

struct Unk4abd70Gscn {
    u8 pad0[0xf4];
    i32 portal_instance_count; // 0xf4
    u8 padf8[0xfc - 0xf8];
    Unk4aa1b0Bounds *portal_boxes; // 0xfc
    u8 pad100[0x110 - 0x100];
    Unk4aa1b0DisplayList *display_list; // 0x110
};

#define GSCN(world) ((Unk4abd70Gscn *)(world)->scn140)

void FUN_004abd70(WORLDINFO_s *world) {
    nuvec_s minimum = v000;
    nuvec_s maximum = v000;
    i32 index;

    if (world == NULL || GSCN(world) == NULL) {
        return;
    }
    for (index = 0; index < GSCN(world)->portal_instance_count * 2; index += 2) {
        nuvec_s box_minimum;
        nuvec_s box_maximum;

        if (GSCN(world)->display_list != NULL && GSCN(world)->display_list->center_extent_bounds > 0) {
            box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x - (&GSCN(world)->portal_boxes->center)[index + 1].x;
            box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y - (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z - (&GSCN(world)->portal_boxes->center)[index + 1].z;
            box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x + (&GSCN(world)->portal_boxes->center)[index].x;
            box_maximum.y = (&GSCN(world)->portal_boxes->center)[index].y + (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_maximum.z = (&GSCN(world)->portal_boxes->center)[index].z + (&GSCN(world)->portal_boxes->center)[index + 1].z;
        } else {
            box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x;
            box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y;
            box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z;
            box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x;
            box_maximum.y = (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_maximum.z = (&GSCN(world)->portal_boxes->center)[index + 1].z;
        }
        if (box_minimum.x < minimum.x) {
            minimum.x = box_minimum.x;
        }
        if (box_maximum.x > maximum.x) {
            maximum.x = box_maximum.x;
        }
        if (box_minimum.y < minimum.y) {
            minimum.y = box_minimum.y;
        }
        if (box_maximum.y > maximum.y) {
            maximum.y = box_maximum.y;
        }
        if (box_minimum.z < minimum.z) {
            minimum.z = box_minimum.z;
        }
        if (box_maximum.z > maximum.z) {
            maximum.z = box_maximum.z;
        }
    }
    *(nuvec_s *)((u8 *)world + 0x158) = maximum; // level_max
    *(nuvec_s *)((u8 *)world + 0x14c) = minimum; // level_min
}

struct CreditsObj_s {
    char pad0[0x134];
    void *p134;
};

struct LP2e90 {
    char pad[0x2814];
    f32 f2814;
    char pad2[0xc];
    i32 f2824;
    char pad3[0x2e90 - 0x2828];
};

struct Unk12 {
    i32 a, b, c;
};

#define WRLD ((char *)WORLD)

struct Unk14 {
    u8 b;
    u8 p1;
    u16 p2;
    u32 p4, p8, pc, p10;
};

struct FadeSystem {
    i32 mask; // 0x00
    f32 fade; // 0x04
    f32 rate; // 0x08
    u8 pad0c[0x30 - 0x0c];
    i32 current; // 0x30
    i32 i34;     // 0x34

    void Update();
    void Draw();
    void SetStage(char stage);
    i32 SetFade(FADETYPE const &type, u32 frames);
};

struct PC_DEVICE_BACKEND {
    f32 GetActiveAspect();
};

struct Unk00ad4a74 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28(i32 a);
};

#define LEV(p) ((Unklb1x_4a8_340Level *)(p))

#define AREA_HAS(bits) (g_unk00935f14 != -1 && (g_unklb1x00aca554_ad[g_unk00935f14].flags & (bits)) != 0)

#undef AREA_HAS

#undef LEV

typedef struct WORLDINFO_s WORLDINFO;

struct MINIKIT {
    nugscn_s *gscn; // 0x00
    u8 pad4[0x18 - 4];
};

struct nugscn_s;

#define WF(off, T) (*(T *)((char *)world + (off)))

#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))

#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF

#undef LEVF

#undef AREAF

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

extern LEVELDATA *levelconfig_ldata;

void LC_BL_max_tightropes(NUFPAR *parser) {
    levelconfig_ldata->max_tightropes = NuFParGetInt(parser);
}

void LC_BL_max_signals(NUFPAR *parser) {
    levelconfig_ldata->max_signals = NuFParGetInt(parser);
}

void LC_BL_max_levers(NUFPAR *parser) {
    levelconfig_ldata->max_levers = NuFParGetInt(parser);
}

void LC_BL_max_technos(NUFPAR *parser) {
    levelconfig_ldata->max_technos = NuFParGetInt(parser);
}

void LC_BL_max_zipups(NUFPAR *parser) {
    levelconfig_ldata->max_zipups = NuFParGetInt(parser);
}

void LC_BL_max_grapples(NUFPAR *parser) {
    levelconfig_ldata->max_grapples = NuFParGetInt(parser);
}

void LC_BL_max_obstacles(NUFPAR *parser) {
    levelconfig_ldata->max_obstacles = NuFParGetInt(parser);
}

void LC_BL_max_obstacle_objects(NUFPAR *parser) {
    levelconfig_ldata->max_obstacle_objects = NuFParGetInt(parser);
}

void LC_BL_maxdig(NUFPAR *parser) {
    levelconfig_ldata->maxdig = NuFParGetInt(parser);
}

void LC_BL_maxdig_objects(NUFPAR *parser) {
    levelconfig_ldata->maxdig_objects = NuFParGetInt(parser);
}

void LC_BL_max_turrets(NUFPAR *parser) {
    levelconfig_ldata->max_turrets = NuFParGetInt(parser);
}

void LC_BL_max_buildits(NUFPAR *parser) {
    levelconfig_ldata->max_buildits = NuFParGetInt(parser);
}

void LC_BL_max_buildit_objects(NUFPAR *parser) {
    levelconfig_ldata->max_buildit_objects = NuFParGetInt(parser);
}

void LC_BL_max_spinneranim_objs(NUFPAR *parser) {
    levelconfig_ldata->max_spinneranim_objs = NuFParGetInt(parser);
}

void LC_BL_max_climb_objects(NUFPAR *parser) {
    levelconfig_ldata->max_climb_objects = NuFParGetInt(parser);
}

void LC_BL_max_shards(NUFPAR *parser) {
    levelconfig_ldata->max_shards = NuFParGetInt(parser);
}

void LC_BL_max_minicuts(NUFPAR *parser) {
    levelconfig_ldata->max_minicuts = NuFParGetInt(parser);
}

// keyword "max_minicut_stages"
void LC_BL_max_minicutParts(NUFPAR *parser) {
    levelconfig_ldata->max_minicutParts = NuFParGetInt(parser);
}

void LC_BL_max_attractos(NUFPAR *parser) {
    levelconfig_ldata->max_attractos = NuFParGetInt(parser);
}

void LC_BL_max_whippers(NUFPAR *parser) {
    levelconfig_ldata->max_whippers = NuFParGetInt(parser);
}

void LC_BL_max_timers(NUFPAR *parser) {
    levelconfig_ldata->max_timers = NuFParGetInt(parser);
}

void LC_BL_max_ledges(NUFPAR *parser) {
    levelconfig_ldata->max_ledges = NuFParGetInt(parser);
}

void LC_BL_max_securitydoors(NUFPAR *parser) {
    levelconfig_ldata->max_securitydoors = NuFParGetInt(parser);
}

void LC_BL_max_tubes(NUFPAR *parser) {
    levelconfig_ldata->max_tubes = NuFParGetInt(parser);
}

void LC_BL_max_pickups(NUFPAR *parser) {
    levelconfig_ldata->max_pickups = NuFParGetInt(parser);
}

void LC_BL_max_gameantinodes(NUFPAR *parser) {
    levelconfig_ldata->max_gameantinodes = NuFParGetInt(parser);
}

void LC_BL_max_gizpanels(NUFPAR *parser) {
    levelconfig_ldata->max_gizpanels = NuFParGetInt(parser);
}

void LC_BL_max_force(NUFPAR *parser) {
    levelconfig_ldata->max_force = NuFParGetInt(parser);
}

void LC_BL_max_force_objects(NUFPAR *parser) {
    levelconfig_ldata->max_force_objects = NuFParGetInt(parser);
}

void LC_BL_max_bombgen_objects(NUFPAR *parser) {
    levelconfig_ldata->max_bombgen_objects = NuFParGetInt(parser);
}

void LC_BL_max_bombgens(NUFPAR *parser) {
    levelconfig_ldata->max_bombgens = NuFParGetInt(parser);
}

void LC_BL_max_gizspecials(NUFPAR *parser) {
    levelconfig_ldata->max_gizspecials = NuFParGetInt(parser);
}

void LC_BL_max_doors(NUFPAR *parser) {
    levelconfig_ldata->max_doors = NuFParGetInt(parser);
}

void LC_BL_max_teleports(NUFPAR *parser) {
    levelconfig_ldata->max_teleports = NuFParGetInt(parser);
}

void LC_BL_max_puzzles(NUFPAR *parser) {
    levelconfig_ldata->max_puzzles = NuFParGetInt(parser);
}

void LC_BL_max_gizrandoms(NUFPAR *parser) {
    levelconfig_ldata->max_gizrandoms = NuFParGetInt(parser);
}

void LC_BL_max_torpmachines(NUFPAR *parser) {
    levelconfig_ldata->max_torpmachines = NuFParGetInt(parser);
}

void LC_BL_max_plugs(NUFPAR *parser) {
    levelconfig_ldata->max_plugs = NuFParGetInt(parser);
}

void LC_BL_max_railcreatures(NUFPAR *parser) {
    levelconfig_ldata->max_railcreatures = NuFParGetInt(parser);
}

void LC_BL_max_flocks(NUFPAR *parser) {
    levelconfig_ldata->max_flocks = NuFParGetInt(parser);
}

void LC_BL_max_flock_creatures(NUFPAR *parser) {
    levelconfig_ldata->max_flock_creatures = NuFParGetInt(parser);
}

void LC_BL_max_flock_antinodes(NUFPAR *parser) {
    levelconfig_ldata->max_flock_antinodes = NuFParGetInt(parser);
}

void LC_BL_max_dynamic_flocks(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flocks = NuFParGetInt(parser);
}

void LC_BL_max_dynamic_flock_creatures(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_creatures = NuFParGetInt(parser);
}

void LC_BL_max_dynamic_flock_antinodes(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_antinodes = NuFParGetInt(parser);
}

// keyword "windspeed"
void LC_BL_wind_speed(NUFPAR *parser) {
    levelconfig_ldata->wind_speed = NuFParGetFloat(parser);
}

// keyword "windsize"
void LC_BL_wind_size(NUFPAR *parser) {
    levelconfig_ldata->wind_size = NuFParGetFloat(parser);
}

void LC_BL_max_spinners(NUFPAR *parser) {
    levelconfig_ldata->max_spinners = NuFParGetInt(parser);
    if (levelconfig_ldata->max_spinners > 0x20) {
        levelconfig_ldata->max_spinners = 0x20;
    }
}

void LC_BL_max_pushblocks(NUFPAR *parser) {
    levelconfig_ldata->max_pushblocks = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblocks > 16) {
        levelconfig_ldata->max_pushblocks = 16;
    }
}

void LC_BL_max_pushblock_endpos(NUFPAR *parser) {
    levelconfig_ldata->max_pushblock_endpos = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblock_endpos > 0x40) {
        levelconfig_ldata->max_pushblock_endpos = 0x40;
    }
}

// Shares the field with max_dynamic_flock_antinodes in the shipped code.
void LC_BL_flock_extras(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_antinodes = NuFParGetInt(parser);
}

void LC_BL_max_gizmoblowuptypes(NUFPAR *parser) {
    levelconfig_ldata->max_gizmoblowuptypes = NuFParGetInt(parser);
    if (levelconfig_ldata->max_gizmoblowuptypes > 0xff) {
        levelconfig_ldata->max_gizmoblowuptypes = 0xff;
    }
}

void LC_BL_max_gizmoblowups(NUFPAR *parser) {
    levelconfig_ldata->max_gizmoblowups = NuFParGetInt(parser);
    if (levelconfig_ldata->max_gizmoblowups > 0x200) {
        levelconfig_ldata->max_gizmoblowups = 0x200;
    }
}

extern i32 g_a90cb8;

i32 NuStrCpy(char *dst, const char *src);

void NuStrCat(char *str, const char *ext);

char *Text_GetLanguagePath(i32 language);

// from lb1 legogame/credits_unk.cpp
static void DemoLevelPath(char *dst) {
    i32 flag = 0;
    if (g_a90cb8 == flag) {
        flag = 1;
    }
    NuStrCpy(dst, "demo_");
    if (flag) {
        if (Text_Language == 5) {
            NuStrCat(dst, "usfrench");
        } else if (Text_Language == 6) {
            NuStrCat(dst, "usspanish");
        } else {
            NuStrCat(dst, "us");
        }
    } else {
        NuStrCat(dst, Text_GetLanguagePath(Text_Language));
    }
}

void Unk_InlineUser_004ac8e0(char *dst) {
    DemoLevelPath(dst);
}

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

#define GSCN(world) ((Unk4abd70Gscn *)(world)->scn140)

void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);

void Credits_Update_Game(void) {
    i32 flag;

    Credits_GetInfo(0, &flag, 0);
    g_unk_00acc8cc = (flag == 0) ? 1.0f : 0.0f;
    g_unk_00acc8c8 = SeekLinearF(g_unk_00acc8c8, g_unk_00acc8cc, FRAMETIME * 2.0f);
}

extern i32 GAMEDEMO;

i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

extern i32 g_unk00acc924;

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void FUN_004acf90(void) {
    f32 ft = FRAMETIME;
    g_unk_00acc8c8 = g_unk_00acc8c8 + ft;
    if (g_unk_00acc8c8 > 9.3f && GAMEDEMO == 1 && g_unk00acc924 == 0) {
        g_unk_00acc8c8 = 9.3f;
    }
    if (NuSpecialExistsFn(g_unk009c33b8) != 0 && g_unk_00acc8c8 < 9.9f) {
        numtx_s mtx = *NuSpecialGetDrawMtx(g_unk009c33b8);
        f32 alpha;
        if (g_unk_00acc8c8 <= 9.3f) {
            alpha = 1.0f;
        } else {
            alpha = NuSinApprox(0x4000 - (i32)(((g_unk_00acc8c8 - (f64)9.3f) / (f64)0.6f) * -16384.0));
        }
        NuSpecialDrawAtAlpha(g_unk009c33b8, &mtx, alpha);
    }
}

extern void *g_unk00acc92c;

extern void *g_unk00acc940;

void CreditsGetUnk004ad840(char *obj, i32 *out) {
    void *v = *(void **)(obj + 0x12c);
    if (v == g_unk00acc92c) {
        *out = 0;
        return;
    }
    if (v == g_unk00acc940) {
        *out = 0x14;
    }
}

void FUN_0061b610(CreditsObj_s *obj);

void FUN_004ada60(CreditsObj_s *obj, void *p, i32 a);

void FUN_005d1e90(CreditsObj_s *obj);

void CreditsObjRelease(CreditsObj_s *obj) {
    FUN_0061b610(obj);
    if (obj != 0) {
        FUN_004ada60(obj, obj->p134, 0);
    }
    FUN_005d1e90(obj);
}

#define WRLD ((char *)WORLD)

#define LEV(p) ((Unklb1x_4a8_340Level *)(p))

#define AREA_HAS(bits) (g_unk00935f14 != -1 && (g_unklb1x00aca554_ad[g_unk00935f14].flags & (bits)) != 0)

#undef AREA_HAS

#undef LEV

#define WF(off, T) (*(T *)((char *)world + (off)))

#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))

#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF

#undef LEVF

#undef AREAF

i32 NuStrICmp(const char *a, const char *b);

const char *HubAreaNames[10] = {"MAINROOM", "EPISODE1", "EPISODE2", "EPISODE3", "EPISODE4",
                                "EPISODE5", "EPISODE6", "JUNKYARD", "BONUS",    "BOUNTY"};

typedef struct AISCRIPT AISCRIPT;

typedef struct AISYS AISYS;

void *Condition_InHubAreaInit(AISYS *system, char *name, AISCRIPT *script) {
    i32 index;
    if (name != NULL) {
        for (index = 0; index < 10; ++index) {
            if (NuStrICmp(name, HubAreaNames[index]) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)-1;
}

void UpdateDebrisRenderStackPriority(void);

void SortDebrisRenderStack(void);

extern i32 g_unk009c4170;

void DebrisDraw(i32 unused, i32 pass);

// from lb1 legogame/unk_004af510.cpp
static void DrawSortedDebris(i32 paused) {
    UpdateDebrisRenderStackPriority();
    SortDebrisRenderStack();
    DebrisDraw(paused ^ g_unk009c4170, 1);
    DebrisDraw(paused ^ g_unk009c4170, 0);
}

void Unk_InlineUser_004af510(i32 paused) {
    DrawSortedDebris(paused);
    DrawSortedDebris(paused);
    DrawSortedDebris(paused);
}
