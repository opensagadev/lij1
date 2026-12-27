// legogame/unk_004ac8e0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"

static f32 NuSinApprox(i32 angle);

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

// GLOBAL: LEGOINDY 0x009c33b8
extern nuhspecial_s g_unk009c33b8[];
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

f32 SeekLinearF(f32 current, f32 target, f32 step);

i32 NuSpecialExistsFn(nuhspecial_s *special);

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

void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);

f32 SeekLinearF(f32 current, f32 target, f32 step);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x004acba0
void Credits_Update_Game(void) {
    i32 flag;

    Credits_GetInfo(0, &flag, 0);
    g_unk_00acc8cc = (flag == 0) ? 1.0f : 0.0f;
    g_unk_00acc8c8 = SeekLinearF(g_unk_00acc8c8, g_unk_00acc8cc, FRAMETIME * 2.0f);
}

// GLOBAL: LEGOINDY 0x00aab318
extern i32 GAMEDEMO;

i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00aab318
extern i32 GAMEDEMO;
// GLOBAL: LEGOINDY 0x00acc924
extern i32 g_unk00acc924;

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// FUNCTION: LEGOINDY 0x004acf90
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

// GLOBAL: LEGOINDY 0x00acc92c
extern void *g_unk00acc92c;
// GLOBAL: LEGOINDY 0x00acc940
extern void *g_unk00acc940;

// FUNCTION: LEGOINDY 0x004ad840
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

struct CreditsObj_s {
    char pad0[0x134];
    void *p134;
};

void FUN_0061b610(CreditsObj_s *obj);

void FUN_004ada60(CreditsObj_s *obj, void *p, i32 a);

void FUN_005d1e90(CreditsObj_s *obj);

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

// FUNCTION: LEGOINDY 0x004adbc0
void CreditsObjRelease(CreditsObj_s *obj) {
    FUN_0061b610(obj);
    if (obj != 0) {
        FUN_004ada60(obj, obj->p134, 0);
    }
    FUN_005d1e90(obj);
}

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
i32 NuStrICmp(const char *a, const char *b);

const char *HubAreaNames[10] = {"MAINROOM", "EPISODE1", "EPISODE2", "EPISODE3", "EPISODE4",
                                "EPISODE5", "EPISODE6", "JUNKYARD", "BONUS",    "BOUNTY"};

typedef struct AISCRIPT AISCRIPT;

typedef struct AISYS AISYS;

// FUNCTION: LEGOINDY 0x004af430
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
// FUNCTION: LEGOINDY 0x004af510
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
