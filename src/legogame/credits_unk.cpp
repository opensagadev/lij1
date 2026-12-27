// legogame/credits_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"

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

// GLOBAL: LEGOINDY 0x00acc8c8
extern f32 g_unk_00acc8c8;
// GLOBAL: LEGOINDY 0x00acc8cc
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
// GLOBAL: LEGOINDY 0x009c33b8
extern nuhspecial_s g_unk009c33b8[];
// GLOBAL: LEGOINDY 0x009c3310
extern f32 g_unk009c3310;
// GLOBAL: LEGOINDY 0x009c3318
extern f32 g_unk009c3318;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

f32 SeekLinearF(f32 current, f32 target, f32 step);

i32 GetMenuID();

i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOINDY 0x004a8b20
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

#include <string.h>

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
extern struct GAMEANIMSYS_s;

// from lb1 legogame/credits_unk.cpp
// FUNCTION: LEGOINDY 0x004a9390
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

// FUNCTION: LEGOINDY 0x004a9470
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

i32 NuSpecialExistsFn(nuhspecial_s *sp);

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

#include <string.h>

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

// FUNCTION: LEGOINDY 0x004ab8d0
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

// FUNCTION: LEGOINDY 0x004abab0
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

// FUNCTION: LEGOINDY 0x004abcc0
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

// GLOBAL: LEGOINDY 0x00aaaf9c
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

// FUNCTION: LEGOINDY 0x004abd70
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

f32 SeekLinearF(f32 current, f32 target, f32 step);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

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
