// legogame/unk_004f9b60.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/legogame/game_types.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "legogame/worldmapdefaults.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static VuVec g_unk0091aa20(1.0f, 1.0f, 0.0f, 1.0f);
static f32 g_unk0091aa30 = 0.075f;
static f32 g_unk0091aa34 = 4.0f;
f32 g_unk0091a864 = 0.5f;
f32 g_unk0091a868 = 0.4f;
f32 g_unk0091a86c = 2.0f;
f32 g_unk0091a870 = 1.0f;

struct SpecialSlot {
    u32 v[3];
};

extern void *g_unklb1x009ccedc;
extern SpecialSlot g_unk009c4acc[2];
extern char g_unk0091a8f8[2][0x20];

extern "C" int NuSpecialFind(void *scene, SpecialSlot *out, char *name, int flag);

struct ClearView2 {
    i32 i0;
    char pad4[8];
    char a[0x22c];
    char pad238[0x258 - 0x238];
    char b[0x22c];
    i32 i484;
    void Clear();
};

void ClearView2::Clear() {
    memset(b, 0, 0x22c);
    i0 = 0;
    i484 = 0;
    memset(a, 0, 0x22c);
}

void ClearSpecialSlots(void) {
    g_unk009c4acc[0].v[0] = 0;
    g_unk009c4acc[0].v[1] = 0;
    g_unk009c4acc[0].v[2] = 0;
    g_unk009c4acc[1].v[0] = 0;
    g_unk009c4acc[1].v[1] = 0;
    g_unk009c4acc[1].v[2] = 0;
}

extern char g_unk0091a8b8[];

extern "C" void *NuGScnRead(u32 *p, i32 a, char *name);

i32 FUN_004f9be0(u32 *p, i32 a) {
    *p = (*p + 3) & ~3;
    void *s = NuGScnRead(p, a, g_unk0091a8b8);
    g_unklb1x009ccedc = s;
    return s != 0;
}

void FindSpecialSlots(void) {
    SpecialSlot *out = g_unk009c4acc;
    i32 name = (i32)g_unk0091a8f8;
    for (; name < (i32)g_unk0091a8f8 + 0x40; name += 0x20, out++) {
        memset(out, 0, sizeof(*out));
        if (g_unklb1x009ccedc != 0) {
            NuSpecialFind(g_unklb1x009ccedc, out, (char *)name, 1);
        }
    }
}

struct HintMtx {
    f32 m[4][4];
};

extern f32 g_unk0091a958;
extern f32 g_unk0091a95c;
extern void *g_unk009c4ac8;
extern u16 g_unk0091a950;
extern u16 g_unk0091a954;

extern void FUN_00613100(f32 v);

extern f32 g_unk0091a960;

int NuSpecialExistsFn(struct nuhspecial_s *sp);

extern SpecialSlot g_unk009c4acc[2];
extern nuvec_s g_unk0091a938;
extern nuvec_s g_unk0091a944;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;

extern i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *sp, numtx_s *m);

// from lb1 legogame/unk_004f6ca0.cpp
void FUN_004f9c80(f32 t, f32 p) {
    HintMtx m;
    nuvec_s v;
    i32 i;
    if (g_unk009c4ac8 == 0 || p == 0.0f || p >= g_unk0091a958 + g_unk0091a95c) {
        return;
    }
    NuVecRotateX(&v, &v001, g_unk0091a950);
    NuVecRotateY(&v, &v, g_unk0091a954);
    FUN_00613100(g_unk0091a960);
    for (i = 0; i < 2; i++) {
        if (NuSpecialExistsFn((nuhspecial_s *)&g_unk009c4acc[i])) {
            NuMtxSetScale((numtx_s *)&m, &g_unk0091a938);
            if (i == 1) {
                NuMtxRotateZ((numtx_s *)&m, (u16)(i32)((f64)NuFmod(t, 0.3f) / (f64)0.3f * 65536.0));
            }
            NuMtxRotateZ((numtx_s *)&m, (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 3.321f) / (f64)3.321f * 65536.0)) * 1638.0));
            if (p < g_unk0091a958) {
                f32 r = p / g_unk0091a958;
                f32 s = 1.0f - NuSinApprox((i32)(r * 16384.0));
                NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 65536.0));
            } else if (p > g_unk0091a958) {
                f32 r = (p - g_unk0091a958) / ((g_unk0091a95c + g_unk0091a958) - g_unk0091a958);
                f32 s = 1.0f - NuCosApprox(-(i32)(r * -16384.0));
                NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 49152.0));
            }
            NuMtxRotateX((numtx_s *)&m, (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 2.888f) / (f64)2.888f * 65536.0)) * 1092.0));
            NuMtxRotateY((numtx_s *)&m, (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.123f) / (f64)4.123f * 65536.0)) * 546.0));
            NuMtxRotateX((numtx_s *)&m, g_unk0091a950);
            NuMtxRotateY((numtx_s *)&m, g_unk0091a954);
            NuMtxTranslate((numtx_s *)&m, &g_unk0091a944);
            m.m[3][0] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.321f) / (f64)4.321f * 65536.0)) * 0.025f;
            m.m[3][1] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.999f) / (f64)4.999f * 65536.0)) * 0.025f;
            m.m[3][2] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 8.662f) / (f64)8.662f * 65536.0)) * 0.025f;
            f32 s;
            if (p < g_unk0091a958) {
                f32 r = p / g_unk0091a958;
                s = 1.0f - NuSinApprox((i32)(r * 16384.0));
                m.m[3][0] = m.m[3][0] - s;
                s = (f32)(s * 3.0);
                m.m[3][0] -= v.x * s;
                m.m[3][1] -= v.y * s;
                m.m[3][2] -= v.z * s;
            } else if (p > g_unk0091a958) {
                f32 r = (p - g_unk0091a958) / ((g_unk0091a95c + g_unk0091a958) - g_unk0091a958);
                f32 q = 1.0f - NuCosApprox(-(i32)(r * -16384.0));
                s = q + q;
                m.m[3][0] += v.x * s;
                m.m[3][1] += v.y * s;
                m.m[3][2] += v.z * s;
            }
            m.m[3][0] *= PANEL3DMULX;
            m.m[3][1] *= PANEL3DMULY;
            DrawPanel3DObjectMtxNoAlpha((nuhspecial_s *)&g_unk009c4acc[i], (numtx_s *)&m);
        }
    }
}

struct SpecialMtx {
    u32 v[16];
};

extern void *g_unk009c4aec;
struct nugscn_s;

extern "C" void NuGScnRemove(nugscn_s *);

void FUN_004fa3a0() {
    if (g_unklb1x009ccedc != 0) {
        NuGScnRemove((nugscn_s *)g_unklb1x009ccedc);
        g_unklb1x009ccedc = 0;
    }
}

extern "C" void NuRndrRect2di(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

struct nugscn_s;

nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);

extern "C" variptr_u permbuffer_ptr;
extern "C" variptr_u permbuffer_end;
typedef union variptr_u VARIPTR;

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);

extern "C" i32 Text_Language;
extern i32 g_unk00a90cb8;

extern "C" char *Text_GetLanguagePath(i32 language);

// from lb1 legogame/unk_004f9b60.cpp
static void Legal_GetName(char *buf) {
    i32 flag = g_unk00a90cb8;
    NuStrCpy(buf, "legal");
    if (!flag && (Text_Language == 2 || Text_Language == 3)) {
        NuStrCat(buf, "_us");
    } else if (!flag && Text_Language == 5) {
        NuStrCat(buf, "_usfrench");
    } else if (!flag && Text_Language == 6) {
        NuStrCat(buf, "_usspanish");
    } else {
        NuStrCat(buf, "_");
        NuStrCat(buf, Text_GetLanguagePath(Text_Language));
    }
}

extern variptr_u superbuffer_end;

extern i32 NuLanguageGet(void);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct PC_DEVICE_BACKEND {
    f32 GetActiveAspect();
};

extern "C" PC_DEVICE_BACKEND PCDeviceBackend;

static void *g_unk009c4ae4;

// from lb1 legogame/unk_004f6ca0.cpp
static int FUN_004fa6c0(SpecialMtx *mtx, SpecialSlot *out) {
    char name[0x40];
    memset(out, 0, sizeof(*out));
    if (g_unk009c4ae4 != 0) {
        Legal_GetName(name);
        if (NuSpecialFind((nugscn_s *)g_unk009c4ae4, (SpecialSlot *)out, name, 1) != 0) {
            *mtx = *(SpecialMtx *)NuSpecialGetDrawMtx((nuhspecial_s *)out);
            ((f32 *)mtx)[0] *= (4.0f / 3.0f) / PCDeviceBackend.GetActiveAspect();
            return 1;
        }
    }
    return 0;
}

int Unk_InlineUser_004fa6c0(SpecialMtx *mtx, SpecialSlot *out) {
    return FUN_004fa6c0(mtx, out);
}

void Unk_InlineUser_004fa3d0(char *buf) {
    Legal_GetName(buf);
}

void FUN_004fa790(void) {
    if (g_unk009c4ae4 != NULL) {
        NuGScnRemove((nugscn_s *)g_unk009c4ae4);
        g_unk009c4ae4 = NULL;
    }
    if (g_unklb1x009ccedc != NULL) {
        NuGScnRemove((nugscn_s *)g_unklb1x009ccedc);
        g_unklb1x009ccedc = NULL;
    }
}

extern void *g_unk009c4aec;
extern char g_unk0091a898[32];

// from lb1 legogame/unk_004f6ca0.cpp
static int FindSpecialMtx_004fa7e0(SpecialSlot *out, SpecialMtx *mtx) {
    memset(out, 0, sizeof(*out));
    if (g_unk009c4aec != 0 && NuSpecialFind((nugscn_s *)g_unk009c4aec, (SpecialSlot *)out, g_unk0091a898, 1) != 0) {
        *mtx = *(SpecialMtx *)NuSpecialGetDrawMtx((nuhspecial_s *)out);
        ((f32 *)mtx)[0] *= (4.0f / 3.0f) / PCDeviceBackend.GetActiveAspect();
        return 1;
    }
    return 0;
}

int Unk_InlineUser_004fa7e0(SpecialSlot *out, SpecialMtx *mtx) {
    return FindSpecialMtx_004fa7e0(out, mtx);
}

__declspec(noinline) void Unk_004fa860() {
    if (g_unk009c4aec != 0) {
        NuGScnRemove((nugscn_s *)g_unk009c4aec);
        g_unk009c4aec = 0;
    }
}

void Unk_004fa890(void) {
}

i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights);
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name, i32 chunk_count, i32 key_count, i32 effect_count);

extern f32 debris_thinning_level;
extern i32 Grass_Available;

void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps, i32 individual_clumps, i32 units_per_clump);

// The fields of NUMTL that LoadPerm1 writes.
struct UnkMtl4f6230 {
    u8 pad00[0x40];
    u32 attribs;
    u32 attribs2;
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    u8 pad60[0x70 - 0x60];
    f32 opacity;
    i16 texture_id;
    i16 alpha_ref;
};

numtl_s *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d);

union PartVariPtr;

void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end);
int NuFileExists(char *name);
i32 edppLoadPage(char *path, i8 flag, struct nugscn_s *scene);

extern APIDEBRISSYS_s *perm_debrissys;

APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count, i32 flags, char **names, i32 page);

struct RIPPLE_SET;

void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end, i32 count);
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end);
void CreateUsefulMaterials(void);
void edgraClumpsReset(void);
void NuTexAnimProgSysInit(void);
void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer, variptr_u end);
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2, f32 cycle);
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
void edpartSetParticlePage(i32 page);
i32 edpartLoadPage(char *path, i8 mode, nugscn_s *scene);

extern nugscn_s *things_scene;

void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end);
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2);

// A script keyword and the parser it runs.
typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

void CharConfig_ConfigureAll(i32 count, nufpcomjmp_s *commands);

extern i32 PlayerID[2];

void ExtraCharacterFixUpAfterConfig(void);

void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buffer, VARIPTR buffer_end, i32 area_models,
                            void *pak_buffer, void *pak_buffer_end, i32 state);

struct Unk640420View;

void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f);

struct ShopSrc;

struct UnkCollection4f7920 {
    ShopSrc *list;
    u16 columns, count;
    u8 pad08[0x16 - 8];
    u8 flags;
    u8 pad17;
};

struct HubCollectionView;
extern HubCollectionView MiniKitCollection;

void Areas_ConfigurePlayersAndResidents(variptr_u *buffer);

struct SPECIALMOVEFIXUP_s;

void SpecialMoves_Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup);

extern i32 LEVELCOUNT;
extern LEVELDATA_s *LDataList;

struct UnkLevelMusic4f7920 {
    u8 pad0[0x130 - 0x0];
    i32 track1_alt, track1;
    i32 track2_alt, track2;
    i32 track20_alt, track20;
};

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

void initHose();

extern "C" nugscn_s *save_icon_scene;
extern char *g_unk00915ea8;
extern char *g_unk0090a92c;
extern "C" i32 StartupGameFlag0;

extern "C" void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);

// from saga-pc legogame/startup.cpp
void LoadPermLoadFonts(void) {
    if (StartupGameFlag0 != 0) {
        Text_LoadFont("stuff\\text\\font", &permbuffer_ptr, &permbuffer_end);
    } else if (StartupGameFlag1 != 0) {
        if (Text_Language == 0) {
            Text_LoadFont("stuff\\text\\starwars_font_j", &permbuffer_ptr, &permbuffer_end);
        } else {
            Text_LoadFont("stuff\\text\\starwars_font", &permbuffer_ptr, &permbuffer_end);
        }
    } else {
        Text_LoadFont("stuff\\text\\batman_font", &permbuffer_ptr, &permbuffer_end);
    }
}

void LoadPermLoadSaveIconScene(void) {
    if (StartupGameFlag1 != 0) {
        g_unk0090a92c = g_unk00915ea8;
        save_icon_scene = NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\pc_bits.gsc");
    } else {
        save_icon_scene = NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\save_icon.gsc");
    }
}

extern i32 g_unk009b5598;

i32 FUN_004fb630(void) {
    if (g_unk009b5598 != 0) {
        return 6;
    }
    return StartupGameFlag0 != 0 ? 3 : 1;
}

extern i32 g_unk009b5598;

i32 FUN_004fb600(void) {
    if (StartupGameFlag1 != 0) {
        return 2;
    }
    return g_unk009b5598 != 0 ? 6 : 5;
}

extern "C" i32 FadeMtl;

void FUN_004fb660(i32 unused, i32 unused2, f32 v) {
    u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
    NuRndrRect2di(0, 0, 0x2800, 0xe20, c, FadeMtl);
}

static f32 g_unk0091a968 = 0.3f;
static f32 g_unk0091a96c = 0.2f;

// from lb1 legogame/unk_004f6ca0.cpp
f32 FUN_004fb6d0(f32 t, f32 a) {
    if (t > 0.0f) {
        if (g_unk0091a968 + a + g_unk0091a968 + g_unk0091a96c > t) {
            if (t < g_unk0091a968) {
                return t / g_unk0091a968;
            }
            f32 u = g_unk0091a968 + a;
            if (u > t) {
                return 1.0f;
            }
            f32 v = u + g_unk0091a968;
            if (v > t) {
                return 1.0f - (t - u) / (v - u);
            }
        }
    }
    return 0.0f;
}

struct Unk4fb7a0 {
    int f0, f4, f8;
    char b0[0x22c];
    char pad238[8];
    int f240, f244, f248, f24c, f250;
    char f254;
    char pad255[3];
    char b258[0x22c];
    int f484;
    Unk4fb7a0 *FUN_004fb7a0();
};

Unk4fb7a0 *Unk4fb7a0::FUN_004fb7a0() {
    f240 = 0;
    f244 = 0;
    f24c = 0;
    f250 = 0;
    f4 = 0;
    f8 = 0;
    f254 = 0;
    memset(b258, 0, 0x22c);
    f0 = 0;
    f484 = 0;
    memset(b0, 0, 0x22c);
    return this;
}

struct Unk4fb820 {
    int f0, f4, f8;
    char b0[0x22c];
    int f238, f23c, f240, f244, f248, f24c, f250;
    char f254;
    char pad255[3];
    char b258[0x22c];
    int f484;
    void FUN_004fb820(int *cursor, int unused, int size);
};

extern Unk4fb820 g_unk009c4b00;

Unk4fb820 *g_unk0091a874 = &g_unk009c4b00;
char g_unk0091a878[32] = "esrb_ten";
char g_unk0091a898[32] = "esrb_ten";
char g_unk0091a8b8[32] = "stuff\\biplane.gsc";
char g_unk0091a8d8[32] = "stuff";
char g_unk0091a8f8[2][0x20] = {"biplane", "prop"};
nuvec_s g_unk0091a938 = {0.16f, 0.16f, 0.16f};
nuvec_s g_unk0091a944 = {-0.5f, -0.5f, 1.0f};
u16 g_unk0091a950 = 2730;
u16 g_unk0091a954 = 0x6000;
f32 g_unk0091a958 = 2.0f;
f32 g_unk0091a95c = 1.0f;
f32 g_unk0091a960 = 1.0f;
f32 g_unk009c4afc = g_unk0091a958 + g_unk0091a95c;

extern "C" {
    volatile i32 PermDataLoaded = 1;
}

i32 (*g_unk0091a970)(void) = FUN_004fb600;
i32 (*g_unk0091a974)(void) = FUN_004fb630;

void Unk4fb820::FUN_004fb820(int *cursor, int unused, int size) {
    *cursor = (*cursor + 0xf) & ~0xf;
    f238 = *cursor;
    *cursor += size;
    f23c = *cursor;
    int *a = &f238;
    f240 = (int)a;
    f244 = (int)&f23c;
    f24c = 0;
    f250 = f23c - *a;
    f4 = 0;
    f8 = 0;
    f254 = 0;
    f248 = 0;
    memset(b258, 0, 0x22c);
    f0 = 0;
    f484 = 0;
    memset(b0, 0, 0x22c);
}

// from lb1 legogame/unk_004117f0.cpp
// (StarWars_PreparingForSpecialMove)

union variptr_u;

// Mac: class VuVec (16 bytes, the display corners and axes).

typedef union variptr_u VARIPTR;

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

struct vufnt_s;
struct PC_CONTROL_ITEM;

struct PC_CONTROL_CONFIG {
    struct vufnt_s *font;
    void (*draw_background)(f32, f32, f32);
    PC_CONTROL_ITEM **rows;
    void (*play_sound)(i32);
    const char *blocked_keys;
};

typedef struct nusound_filename_info_s nusound_filename_info_s;

#define THINGS_BUF (&permbuffer_ptr)
#define THINGS_END (&permbuffer_end)

struct vufnt_s;

#include "lb1/gameapi/gamepads_unk.h"

struct TEXTENTRY {
    i16 *text_id;
    i16 value;
    i16 pad;
};

extern TEXTENTRY g_unk0091abe8[384];
extern TEXTENTRY g_unk0091b7e8[238];

extern "C" f32 FRAMETIME;
extern i32 g_unk009c4ae8;
extern f32 g_unk009c4afc;
extern "C" i32 StartupGameFlag1;

// from lb1 batman/unk_004f6ca0.cpp
void FUN_004fa480(void) {
    char path[0x80];
    char name[0x40];
    u32 cur;
    i32 end;
    if (g_unk009c4ae4 == 0 && g_unk009c4ae8 == 0) {
        end = superbuffer_end.addr;
        cur = end - 0x400000;
        Text_Language = NuLanguageGet();
        Legal_GetName(name);
        if (StartupGameFlag1 != 0) {
            NuStrCpy(path, "stuff\\");
            NuStrCat(path, name);
        } else {
            NuStrCpy(path, "stuff\\legal\\");
            NuStrCat(path, "PC");
            NuStrCat(path, "\\");
            NuStrCat(path, name);
        }
        NuStrFixExt(path, path, "gsc", 0x80);
        cur = (cur + 3) & ~3u;
        g_unk009c4ae4 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
        NuStrCpy(path, "stuff\\legal\\");
        NuStrCat(path, "PC");
        NuStrCat(path, "\\");
        NuStrCat(path, g_unk0091a878);
        NuStrCat(path, ".gsc");
        cur = (cur + 3) & ~3u;
        g_unk009c4aec = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
        cur = (cur + 3) & ~3u;
        g_unk009c4ac8 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, g_unk0091a8b8);
        if (g_unk009c4ac8 != 0) {
            FindSpecialSlots();
        } else {
            g_unk009c4afc = 999.999f;
        }
        g_unk009c4ae8 = 1;
    }
}

class WorldMapBase {
  public:
    void InitializePerm(variptr_u *buf, variptr_u *end);
};

class Customiser {
  public:
    static void Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end, i32 first_character, i32 second_character,
                          i32 (*find)(char *));
};

struct APICHARACTERMODELLIST_s;
extern WorldMapBase g_unk00ad33c0;
extern nufpcomjmp_s g_unk009085e4[1];
extern APICHARACTERMODELLIST_s g_unk00908ae0[1];
extern i32 g_unk00937304;
extern i32 g_unk00a8f1bc;
extern f32 g_unk0093860c;
extern Unk640420View g_unk009956b0;
extern "C" UnkCollection4f7920 CharacterCollection;
extern "C" UnkCollection4f7920 VehicleCollection;
extern UnkCollection4f7920 g_unk0099569c;
extern UnkCollection4f7920 g_unk00995688;
extern UnkCollection4f7920 g_unk009956fc;
extern UnkCollection4f7920 g_unk0099565c;
extern i16 g_unk009c51bc[2];
extern i16 g_unk009c51c0[2];
extern i16 g_unk009c518c[2];
extern i16 g_unk009c5b08[2];
extern i16 id_weirdo1;
extern i16 id_weirdo2;

void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buffer, VARIPTR buffer_end, i32 area_models,
                            void *pak_buffer, void *pak_buffer_end, i32 state);

void FUN_00615280(char *name, void *list, UnkCollection4f7920 *collection, i32 flags0, i32 flags1, i32 a, i32 b, i32 count,
                  variptr_u *buffer, variptr_u *buffer_end, i32 c, f32 scale);

void Areas_ConfigurePlayersAndResidents(variptr_u *buffer, variptr_u *buffer_end);
void SpecialMoves_Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end);
extern "C" i32 LevelObject_FindIndexFromName(char *name);
void FUN_0042e700(void);
void FUN_0042e7b0(void);

// from lb1 batman/unk_004f6ca0.cpp
void FUN_004fb040(void) {
    g_unk00ad33c0.InitializePerm(&permbuffer_ptr, &permbuffer_end);
    AnimInclude_Init("chars\\animincludes.txt", &permbuffer_ptr, &permbuffer_end);
    CharConfig_ConfigureAll(1, g_unk009085e4);
    ExtraCharacterFixUpAfterConfig();
    g_unk00a8f1bc = g_unk00937304 == 0;
    APILoadCharacterModels(g_unk00908ae0, 1, &permbuffer_ptr, permbuffer_end, 1, 0, 0, 1);
    if (StartupGameFlag0 != 0) {
        Collection_Init((void *)"All", NULL, &g_unk009956b0, 15, g_unk0093860c);
        FUN_00615280("Characters", g_unk009c51bc, &CharacterCollection, 0, 0x4002000, 0, 0, 17, &permbuffer_ptr, &permbuffer_end, 0,
                     g_unk0093860c);
        FUN_00615280("Shop", NULL, &g_unk0099569c, 0, 0, 0, 1, 10, &permbuffer_ptr, &permbuffer_end, 0, g_unk0093860c);
    } else {
        Collection_Init((void *)"All", NULL, &g_unk009956b0, 15, g_unk0093860c);
        FUN_00615280("Characters", g_unk009c51bc, &CharacterCollection, 0, 0x4002000, 0, 0, 22, &permbuffer_ptr, &permbuffer_end, 0,
                     0.515f);
        FUN_00615280("Vehicles", NULL, &VehicleCollection, 0x2000, 0x4000000, 0, 0, 7, &permbuffer_ptr, &permbuffer_end, 0, g_unk0093860c);
        FUN_00615280("Minikits", NULL, (UnkCollection4f7920 *)&MiniKitCollection, 0x4000000, 0, 0, 0, 12, &permbuffer_ptr, &permbuffer_end,
                     0, g_unk0093860c);
        FUN_00615280("Shop", NULL, &g_unk0099569c, 0, 0, 0, 1, 10, &permbuffer_ptr, &permbuffer_end, 0, g_unk0093860c);
        FUN_00615280("Jedi", g_unk009c5b08, &g_unk00995688, 8, 0, 0, 0, 7, &permbuffer_ptr, &permbuffer_end, 0, g_unk0093860c);
        FUN_00615280("BlasterZipUps", g_unk009c51c0, &g_unk009956fc, 0x100080, 0x1000000, 0, 0, 11, &permbuffer_ptr, &permbuffer_end, 0,
                     g_unk0093860c);
        FUN_00615280("BountyHunters", g_unk009c518c, &g_unk0099565c, 0x1000000, 0, 0, 0, 4, &permbuffer_ptr, &permbuffer_end, 0,
                     g_unk0093860c);
    }
    Areas_ConfigurePlayersAndResidents(&permbuffer_ptr, &permbuffer_end);
    Customiser::Configure("chars\\weirdo\\customiser_data.txt", &permbuffer_ptr, &permbuffer_end, id_weirdo1, id_weirdo2,
                          LevelObject_FindIndexFromName);
    SpecialMoves_Configure("chars\\specialmoves.txt", &permbuffer_ptr, &permbuffer_end);
    if (g_unk009b5598 != 0) {
        FUN_0042e700();
    } else if (StartupGameFlag0 != 0) {
        FUN_0042e7b0();
    }
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (LDataList[i].flags & 0x400) {
            LDataList[i].music_tracks[0][1] = music_man.GetTrackHandle(1, "IJ_StatusScreen");
            LDataList[i].music_tracks[0][0] = LDataList[i].music_tracks[0][1];
            LDataList[i].music_tracks[1][1] = music_man.GetTrackHandle(2, "IJ_StatusScreen");
            LDataList[i].music_tracks[1][0] = LDataList[i].music_tracks[1][1];
            LDataList[i].music_tracks[2][1] = music_man.GetTrackHandle(0x20, "IJ_StatusScreen");
            LDataList[i].music_tracks[2][0] = LDataList[i].music_tracks[2][1];
        }
    }
    initHose();
}

extern NUVEC g_nuWindCamX;
extern UnkMtl4f6230 *g_unk009c4af0;
extern UnkMtl4f6230 *g_unk009f2444;
extern UnkMtl4f6230 *g_unk009956c4;
extern "C" i32 DEBPAGE_GENERAL;
extern "C" i32 DEBPAGE_CHARACTER;
extern char *g_unk0090ca28[0xbc];
extern RIPPLE_SET *g_unk009bbccc;
extern char *g_unk0090a29c[];
extern char *g_unk0090c098[];
extern char *g_unk0090c0b8[];
extern void *g_unk00a90318;
extern i32 g_unk00935334;

void Unk_SetGlobal_00556ee0(i32 v);
void Unk_SetGlobal_005561a0(i32 v);
void FUN_006bdb00(void);
void FUN_00558ed0(void);
extern "C" void InitStreaks(VARIPTR *buffer, VARIPTR end, char *name);
void FUN_005e2ae0(char *name, VARIPTR *buffer, void **tex);
void FUN_0062f9b0(void *a, u32 *cursor, i32 *c);
extern "C" numtl_s *NuMtlCreate3D(i32 count);
i32 NuTexRead(char *path, u32 *cursor, u32 limit);
void FUN_006c3d10(u8 *random);
extern "C" void CreateFadeMaterials(void);
void edanimParamReset(void);
void InitTexAnimScripts(char **table);
void Unk_00557880(i32 value);

extern "C" void *TerrainInitEx(i32 level_num, void *buf, void *buf_end, i32 options, char *path, void *gscn, i32 scene_id,
                               i32 max_group_indices, i32 a, i32 b);

extern "C" void terrainpickupinit(char *, void **);
void FUN_00601bf0(char *path, void *buf, void *buf_end);

// from lb1 batman/unk_004f6ca0.cpp
void LoadPerm1(void) {
    char path[0x100];
    u8 shadow_random[0x800];
    i32 i;

    rtlInitDynamic(&permbuffer_ptr, superbuffer_end, 0x40);
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
    DebrisSetup(&permbuffer_ptr, permbuffer_end, "stuff\\particle", 0x100, 0x100, 0xc0);
    Unk_SetGlobal_00556ee0(0);
    debris_thinning_level = 1.0f;
    Unk_SetGlobal_005561a0((i32)&g_nuWindCamX);
    if (Grass_Available != 0) {
        edgraSetup(&permbuffer_ptr, (variptr_u *)permbuffer_end.void_ptr, 0x80, 0x10, 0x20);
    }
    g_unk009c4af0 = (UnkMtl4f6230 *)NuMtlCreateEx(1, 10);
    g_unk009c4af0->diffuse_b = 1.0f;
    g_unk009c4af0->diffuse_g = 1.0f;
    g_unk009c4af0->diffuse_r = 1.0f;
    g_unk009c4af0->attribs = (g_unk009c4af0->attribs & ~0x1000u) | 0x2000u;
    g_unk009c4af0->attribs = (g_unk009c4af0->attribs & ~0x8000u) | 0x4000u;
    g_unk009c4af0->attribs = (g_unk009c4af0->attribs & ~0x20u) | 0x10u;
    g_unk009c4af0->opacity = 0.999f;
    g_unk009c4af0->attribs = (g_unk009c4af0->attribs & ~0xdu) | 2u;
    g_unk009c4af0->attribs = (g_unk009c4af0->attribs & ~0x200u) | 0x100u;
    g_unk009c4af0->attribs = (g_unk009c4af0->attribs & ~0x800u) | 0x400u;
    g_unk009c4af0->texture_id = g_unk009f2444->texture_id;
    g_unk009c4af0->attribs2 = (g_unk009c4af0->attribs2 & ~2u) | 1u;
    NuMtlUpdate((numtl_s *)g_unk009c4af0);
    NuLgtSetArcMat((i32)g_unk009c4af0, 0.0f, 0.50390625f, 0.25f, 0.5625f);
    FUN_006bdb00();
    ((void (*)(i32, variptr_u *, variptr_u *))InitParts)(0x40, &permbuffer_ptr, &permbuffer_end);
    FUN_00558ed0();
    NuStrCpy(path, "stuff\\general.ptl");
    if (NuFileExists(path) != 0) {
        DEBPAGE_GENERAL = edppLoadPage(path, 0, NULL);
    }
    NuStrCpy(path, "stuff\\char.ptl");
    if (NuFileExists(path) != 0) {
        DEBPAGE_CHARACTER = edppLoadPage(path, 5, NULL);
    }
    perm_debrissys = ((APIDEBRISSYS_s * (*)(variptr_u *, variptr_u *, i32, i32, char **, i32))
                          InitGameDebris)(&permbuffer_ptr, &permbuffer_end, 0x190, 0xbc, g_unk0090ca28, 0);
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
    InitStreaks(&permbuffer_ptr, permbuffer_end, "stuff\\streak.pnt");
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
    FUN_005e2ae0("rope", &permbuffer_ptr, &permbuffer_end.void_ptr);
    InitRipples(&g_unk009bbccc, &permbuffer_ptr, &permbuffer_end, 0x40);
    FUN_0062f9b0((void *)"stuff\\streak.pnt", &permbuffer_ptr.addr, (i32 *)&permbuffer_end.addr);
    InitGrappleMtls(&permbuffer_ptr, &permbuffer_end);
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 0xff) & ~0xffu;
    g_unk009956c4 = (UnkMtl4f6230 *)NuMtlCreate3D(1);
    g_unk009956c4->diffuse_r = 1.0f;
    g_unk009956c4->diffuse_g = 1.0f;
    g_unk009956c4->diffuse_b = 1.0f;
    g_unk009956c4->attribs = (g_unk009956c4->attribs & ~0x1000u) | 0x2000u;
    g_unk009956c4->attribs = (g_unk009956c4->attribs & ~0x8000u) | 0x4000u;
    g_unk009956c4->opacity = 0.999f;
    g_unk009956c4->attribs = (g_unk009956c4->attribs & ~0xeu) | 1u;
    g_unk009956c4->attribs = (g_unk009956c4->attribs & ~0x600000u) | 0x100000u;
    g_unk009956c4->alpha_ref = 0xff;
    g_unk009956c4->attribs = (g_unk009956c4->attribs & ~0x10000u) | 0x20000u;
    g_unk009956c4->texture_id = NuTexRead("stuff\\gradient", &permbuffer_ptr.addr, permbuffer_end.addr);
    NuMtlUpdate((numtl_s *)g_unk009956c4);
    for (i = 0; i < 0x800; i++) {
        shadow_random[i] = (u8)(qrand() >> 8);
    }
    FUN_006c3d10(shadow_random);
    CreateFadeMaterials();
    CreateUsefulMaterials();
    edgraClumpsReset();
    edanimParamReset();
    NuTexAnimProgSysInit();
    if (g_unk009b5598 != 0) {
        InitTexAnimScripts(g_unk0090a29c);
    } else if (StartupGameFlag0 != 0) {
        InitTexAnimScripts(g_unk0090c098);
    } else {
        InitTexAnimScripts(g_unk0090c0b8);
    }
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
    things_scene = NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\things.gsc");
    if (things_scene != NULL) {
        Unk_00557880((i32)things_scene);
        if (things_scene->display_list != NULL) {
            *(u32 *)((u8 *)things_scene->display_list + 0x74) |= 0x10;
        }
    }
    if (StartupGameFlag0 != 0) {
        FloorTarget_Init("target", 9.973f, "targetb", 24.111f, 0.75f);
    } else {
        FloorTarget_Init("target", 5.0f, NULL, 0.0f, 0.5f);
    }
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
    g_unk00a90318 = TerrainInitEx(-1, &permbuffer_ptr, permbuffer_end.void_ptr, 0, "stuff\\things", things_scene, 0, 20, 20, 20);
    terrainpickupinit("stuff\\things", &g_unk00a90318);
    FUN_00601bf0("chars\\defined_locators.txt", &permbuffer_ptr, &permbuffer_end);
    if (StartupGameFlag1 != 0) {
        BackDrop_Init("stuff\\starfield.gsc", &permbuffer_ptr, &permbuffer_end);
    }
    NuMtlSetCurrentRenderPlane(15);
    edpartSetParticlePage(DEBPAGE_GENERAL);
    NuStrCpy(path, "stuff\\general.par");
    if (NuFileExists(path) != 0) {
        g_unk00935334 = edpartLoadPage(path, 0, things_scene);
    }
    NuMtlSetCurrentRenderPlane(0);
    PlayerItemTypeSys_LoadGlobal("Chars\\PlayerItemTypes.txt", things_scene, &permbuffer_ptr, &permbuffer_end);
    AIScriptLoadAll("scripts", &permbuffer_ptr, &permbuffer_end, NULL);
}

struct AISYS_s;

#include "lb1/gameapi/fade_unk.h"

class FadeSystem {
  public:
    void Init();
    int AddFade(FadeBase *fade);
};

extern FadeSystem FadeSys;
extern FadeSystem *g_unk009c4168;
extern Fade g_unk00934228;
extern BlackWipe g_unk00934230;
extern StillScreenWipe g_unk00934238;
extern StillScreen g_unk00934240;
extern SpinWipe g_unk00934248;
extern CrossFade g_unk00934250;
extern BlackCrossFade g_unk00934258;
struct ANI3_BUFFER;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
struct SFX_FILE_INFO;
struct LEVELOBJECT;
struct levelspline_s;
struct CHEATENTRY_s;
struct CHARFIXUP;
struct ACTIONINFO_s;
struct EXTRAACTIONDATA_s;
struct APICHARDATA;
struct AREADATA_s;
struct EPISODEDATA_s;
struct GIZAIMESSAGESYS_s;
struct VUFNT;

class GameThingManager {
  public:
    void Unk_0064e120();
};

extern "C" {
    extern volatile i32 LoadPerm_LanguageSelect;
    extern volatile i32 LoadPerm_StringsLoaded;
    extern void *OldLevelHackData;
    extern void *LevelHackData;
    extern i32 LevelHackDataSize;
    extern i16 ID_DEFAULTCHARACTER_B;
    extern i32 CHARCOUNT;
    extern i32 AREACOUNT;
    extern i32 EPISODECOUNT;
    extern APICHARDATA *CDataList;
    extern AREADATA_s *ADataList;
    extern EPISODEDATA_s *EDataList;
    extern void *GCDataList;
    extern GIZAIMESSAGESYS_s *gizaimessagesys;

    void Text_InitStringTable(i32 count, VARIPTR *buf, VARIPTR *buf_end);
    void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last);
    void Text_LoadStrings(VARIPTR *buffer, VARIPTR *buffer_end);
    void Text_InitDefaultStrings(void);
    void NuStringFilterLoad(char *path, VARIPTR *buf, VARIPTR buf_end);
    nusound_filename_info_s *ConfigureMusic(char *path, VARIPTR *buffer, VARIPTR *buffer_end);
    void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file);
    void *GameBufferAlloc(VARIPTR *buf, VARIPTR *end, i32 size);
    void Movies_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end);
    void CharScenes_Init(VARIPTR *buffer, VARIPTR *end);
    void IconScenes_Init(char *path, VARIPTR *buffer, VARIPTR *end);
    void CharVariants_Init(char **variants, i32 count);
    void CutScenes_ConfigureList(char *path, VARIPTR *buffer, VARIPTR end);
    void PcInput_SetStringUCGfxRemapFn(void (*callback)(i32, char *));
    void FUN_006139f0(void *object);
}

extern SFX_FILE_INFO *g_unk00a90364;
extern i32 g_unk00ad1c84;
extern i32 g_unk00935184;
extern LEVELOBJECT g_unk0090a928[];
extern levelspline_s g_unk0090a788[];
extern void *g_unk00ab06e0;
extern void *g_unk00ac738c;
extern void *g_unk00acbd8c;
extern void *g_unk00ac955c;
extern void *g_unk00ac9560;
extern CHARFIXUP g_unk00908ae8[];
extern i16 g_unk00908704;
extern i16 g_unk00908706;
extern i16 g_unk00908708;
extern i16 g_unk009089e4;
extern i16 g_unk009089fc;
extern CHEATENTRY_s g_unk0090a518[];
extern CHEATENTRY_s g_unk0090a2a8[];
extern char *g_unk00909cc8[0x19];
extern ACTIONINFO_s *g_unk00917eb8;
extern char g_unk00917ec0[];
extern GameThingManager *g_sfxThingManager;
extern VUFNT *SmartTextFont;
extern VUFNT *g_unk00ad8388;

void SfxSetFileTable(SFX_FILE_INFO *records);
void FUN_005ba970(i32 a, i32 b);
void FUN_004a92c0(u32 *p);
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end, i32 max, i32 name_table_size);
void LevelSplines_InitForGame(levelspline_s *table);
void SfxThingManager_Create(void);
void GameAnimSys_AllocateLevelProgressData(VARIPTR *buf, VARIPTR *buf_end, i32 capacity, i32 level_count);
void RegisterLswGizmoTypes(VARIPTR *buffer, VARIPTR *buffer_end);
void FUN_004887e0(VARIPTR *buffer, VARIPTR *buffer_end);
void FUN_00488ab0(VARIPTR *buffer, VARIPTR *buffer_end);
void FUN_0047cf30(void);
void FUN_0046d7a0(void);
void FUN_00474fd0(void);
void Status_LoadVec(void);
void FUN_0046d6c0(void);
void FUN_0046d700(void);
void FUN_00432000(void);
void FUN_00432180(void);
void FUN_00432340(void);
void FUN_00432390(void);
i32 Unk_00431fd0(void);
i32 Unk_00431fe0(void);
i32 Unk_00431ff0(void);
void GizObstacle_SetDefaultSFXFn_BATMAN(void);
void NuAnimBuffProceduralAnimation(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *model, i32 count, NUHGOBJ_JOINT_OVERRIDE *overrides);
void SetProceduralAnimationFn(void *function);

APICHARDATA *ConfigureCharacterList(char *file, VARIPTR *buffer, VARIPTR *buffer_end, i32 maximum, i32 *count_out, i32 game_stride,
                                    void **game_data_out);

void FixUpCharacters(CHARFIXUP *fixup);
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end);
void CheatSys_Init(CHEATENTRY_s *list);

LEVELDATA_s *Levels_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out,
                                  void (*set_defaults_fn)(LEVELDATA_s *));

void FUN_004ad640(LEVELDATA_s *level);
void FixUpLevels(void);
AREADATA_s *Areas_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out);
void FUN_004ad7f0(void);
EPISODEDATA_s *Episodes_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out);
void FUN_0042f130(void);
void InitGameAfterConfig(void);

void APICharacterSysInit(VARIPTR *cursor, VARIPTR end, i32 character_count, i32 model_capacity, i32 model_id_capacity,
                         i32 animation_capacity, APICHARDATA *characters, void *lights);

void SetActionInfo(ACTIONINFO_s *action_info, EXTRAACTIONDATA_s *extra_action_data);
GIZAIMESSAGESYS_s *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end, i32 count);
void LoadVersionName(char *file);
void FUN_005af150(char *path, VARIPTR *buffer, VARIPTR end, i32 flag);
void CopyTables_005df5c0(u8 **cursor);
void Unk_005fa260(void);
void FUN_00408360(i32 sound);
void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer, VARIPTR *end);
void TextInputGlyphName(i32 code, char *destination);

void LoadPermData(void *process) {
    char blocked_keys[4];
    PC_CONTROL_CONFIG config;

    LoadPermLoadFonts();
    while (LoadPerm_LanguageSelect != 3) {
    }
    Text_InitStringTable(0x70d, &permbuffer_ptr, &permbuffer_end);
    if (StartupGameFlag0 != 0) {
        Text_InitTable(g_unk0091abe8, 0, 0x70c);
    } else {
        Text_InitTable(g_unk0091b7e8, 0, 0x70c);
    }
    Text_LoadStrings(&permbuffer_ptr, &permbuffer_end);
    Text_InitDefaultStrings();
    LoadPerm_StringsLoaded = 1;
    if (process != NULL) {
        FUN_004fa480();
    }
    NuStringFilterLoad("stuff\\text\\badwords.txt", &permbuffer_ptr, permbuffer_end);
    g_unk00a90364 = (SFX_FILE_INFO *)ConfigureMusic("audio\\music.txt", &permbuffer_ptr, &permbuffer_end);
    SfxSetFileTable(g_unk00a90364);
    InitSfx(&permbuffer_ptr, permbuffer_end, "Audio\\Audio.cfg");
    ((void (*)(VARIPTR *, VARIPTR))FUN_005ba970)(&permbuffer_ptr, permbuffer_end);
    OldLevelHackData = GameBufferAlloc(&permbuffer_ptr, &permbuffer_end, 0x80);
    LevelHackData = GameBufferAlloc(&permbuffer_ptr, &permbuffer_end, 0x80);
    LevelHackDataSize = 0;
    ((void (*)(VARIPTR *, VARIPTR))FUN_004a92c0)(&permbuffer_ptr, permbuffer_end);
    FadeSys.Init();
    FadeSys.AddFade(&g_unk00934228);
    FadeSys.AddFade(&g_unk00934230);
    FadeSys.AddFade(&g_unk00934238);
    FadeSys.AddFade(&g_unk00934240);
    FadeSys.AddFade(&g_unk00934250);
    FadeSys.AddFade(&g_unk00934248);
    FadeSys.AddFade(&g_unk00934258);
    g_unk009c4168 = &FadeSys;
    if (g_unk009b5598 != 0) {
        g_unk00ad1c84 = 1;
        g_unk00935184 = 0;
    }
    LevelObjects_InitForGame(g_unk0090a928, &permbuffer_ptr, &permbuffer_end, 0x2ee, 0x1f40);
    LevelSplines_InitForGame(g_unk0090a788);
    LoadPermLoadSaveIconScene();
    g_unk0091a874->FUN_004fb820((int *)&permbuffer_ptr, (int)&permbuffer_end, 0x200);
    SfxThingManager_Create();
    if (StartupGameFlag0 != 0) {
        FUN_004887e0(&permbuffer_ptr, &permbuffer_end);
        GameAnimSys_AllocateLevelProgressData(&permbuffer_ptr, &permbuffer_end, 0x280, 12);
        FUN_0047cf30();
        FUN_0046d7a0();
        g_unk00ab06e0 = FUN_00432340;
        g_unk00ac738c = FUN_00432000;
    } else if (g_unk009b5598 != 0) {
        RegisterLswGizmoTypes(&permbuffer_ptr, &permbuffer_end);
        GameAnimSys_AllocateLevelProgressData(&permbuffer_ptr, &permbuffer_end, 0x280, 12);
        FUN_00474fd0();
        Status_LoadVec();
        g_unk00ab06e0 = FUN_00432390;
    } else {
        FUN_00488ab0(&permbuffer_ptr, &permbuffer_end);
        GameAnimSys_AllocateLevelProgressData(&permbuffer_ptr, &permbuffer_end, 0x280, 12);
        FUN_0047cf30();
        g_unk00acbd8c = Unk_00431fd0;
        g_unk00ac955c = Unk_00431fe0;
        g_unk00ac9560 = Unk_00431ff0;
        g_unk00ac738c = FUN_00432180;
        g_unk00ab06e0 = GizObstacle_SetDefaultSFXFn_BATMAN;
    }
    if (StartupGameFlag0 != 0) {
        FUN_0046d6c0();
    } else if (g_unk009b5598 != 0) {
        FUN_0046d700();
    }
    Movies_ConfigureList("movies\\movies.txt", &permbuffer_ptr, &permbuffer_end);
    SetProceduralAnimationFn(NuAnimBuffProceduralAnimation);
    CDataList = ConfigureCharacterList("chars\\chars.txt", &permbuffer_ptr, &permbuffer_end, 0x154, &CHARCOUNT, 0x1cc, &GCDataList);
    CharScenes_Init(&permbuffer_ptr, &permbuffer_end);
    IconScenes_Init("stuff\\icons\\", &permbuffer_ptr, &permbuffer_end);
    FixUpCharacters(g_unk00908ae8);
    MiniKits_Init(&permbuffer_ptr, &permbuffer_end);
    if (g_unk009b5598 != 0) {
        g_unk00908704 = g_unk00908708;
        g_unk00908706 = ID_DEFAULTCHARACTER_B;
        CheatSys_Init(g_unk0090a518);
    } else if (StartupGameFlag0 != 0) {
        g_unk00908704 = g_unk009089e4;
        g_unk00908706 = g_unk009089fc;
        CheatSys_Init(g_unk0090a2a8);
    }
    PlayerID[0] = g_unk00908704;
    PlayerID[1] = g_unk00908706;
    CharVariants_Init(g_unk00909cc8, 0x19);
    LDataList = Levels_ConfigureList("levels\\levels.txt", &permbuffer_ptr, &permbuffer_end, 0x16d, &LEVELCOUNT, FUN_004ad640);
    FixUpLevels();
    ADataList = Areas_ConfigureList("levels\\areas.txt", &permbuffer_ptr, &permbuffer_end, 0x48, &AREACOUNT);
    FUN_004ad7f0();
    EDataList = Episodes_ConfigureList("levels\\episodes.txt", &permbuffer_ptr, &permbuffer_end, 6, &EPISODECOUNT);
    FUN_0042f130();
    InitGameAfterConfig();
    CutScenes_ConfigureList("cut\\cutscenes.txt", &permbuffer_ptr, permbuffer_end);
    APICharacterSysInit(&permbuffer_ptr, permbuffer_end, CHARCOUNT, 0x30, 0x1ef, 0x900, CDataList, FUN_006139f0);
    SetActionInfo(g_unk00917eb8, (EXTRAACTIONDATA_s *)g_unk00917ec0);
    gizaimessagesys = CreateGizAIMessageSys(&permbuffer_ptr, &permbuffer_end, 0x40);
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 0xf) & ~0xf;
    LoadVersionName("stuff\\version.txt");
    if (StartupGameFlag1 != 0) {
        BackDrop_Init("stuff\\starfield.gsc", &permbuffer_ptr, &permbuffer_end);
    }
    LoadPerm1();
    FUN_004fb040();
    FUN_005af150("stuff\\game.txt", &permbuffer_ptr, permbuffer_end, 1);
    ((void (*)(VARIPTR *, VARIPTR))CopyTables_005df5c0)(&permbuffer_ptr, permbuffer_end);
    g_sfxThingManager->Unk_0064e120();
    Unk_005fa260();
    blocked_keys[0] = 0x3b;
    blocked_keys[1] = 0x3c;
    blocked_keys[2] = 1;
    blocked_keys[3] = 0;
    config.font = (vufnt_s *)(SmartTextFont != NULL ? SmartTextFont : g_unk00ad8388);
    config.draw_background = (void (*)(f32, f32, f32))FUN_004fb660;
    config.rows = NULL;
    config.play_sound = FUN_00408360;
    config.blocked_keys = blocked_keys;
    PcControlRegister(&config, &permbuffer_ptr, &permbuffer_end);
    PcInput_SetStringUCGfxRemapFn(TextInputGlyphName);
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 0xf) & ~0xf;
    PermDataLoaded = 1;
}

struct vufnt_s;
struct WORLDINFO_s;
struct BGPROCREQ;
struct TIMER_s;
struct menu_s;
struct APIOBJECTSYS_s;
extern i32 g_unk009c4ac4;
extern APIOBJECTSYS_s *g_unk009c4ac0;
extern i32 g_unk00915eb0;
extern i32 g_unk009c41b0;
extern u8 g_unk009a5697;

static f32 g_unk0091a978 = 4.0f;

extern f32 g_unk00a90c2c;
extern TIMER_s g_unk00a90c38;
extern f32 g_unk00a90c40;
extern f32 g_unk00a90c64;
extern f32 g_unk00ac16a0;
extern numtx_s numtx_identity;
extern NUCAMERA g_unk029f3980;
extern i32 menu_flash;
extern GAMEPAD_s GamePad[];
extern i32 GAMEDEMO;
extern i32 GameMenuLevel;
extern i32 saveload_status;

extern "C" {
    extern f32 FRAMETIME;
    extern WORLDINFO_s *WORLD;
    extern nucamera_s *pNuCam;
    extern i32 readpads_always;
    extern i32 NOSOUND;
    extern i32 INTROTEXT_ID;
    extern i32 CUTSTOPGAME;
    void NuSound3Update(void);
    vufnt_s *Text_IsFontLoaded(void);
    void IntroText_Draw(f32 alpha);
}

APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void Unk_005966d0(void);
void NuCameraSet(i32 camera);
void InitPanel(i32 flag);
i32 NuQFntSetCoordinateSystem(i32 mode);
BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void ReadPads(void);
void FUN_004b39e0(GAMEPAD_s *pad, i32 check_buttons);
void UpdateTimer(TIMER_s *timer);
f32 NuFmod(f32 a, f32 b);
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 depth);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
void DrawMenu(i32 paused);

// How long a start-up screen stays: two fades, the hold and the gap after it.

#define LOADPERM_STAGE_TIME(hold) (g_unk0091a968 + (hold) + g_unk0091a968 + g_unk0091a96c)

// from lb1 batman/unk_004f6ca0.cpp
// The start-up screens: shows the legal/logo objects, each faded in, held and
// faded out in turn, while LoadPermData loads the permanent data in the
// background. Without them the data is loaded in the foreground.
void FUN_004fc070(void) {
    WORLDINFO_s *world;
    if (g_unk009c4ac4 == 0) {
        g_unk009c4ac0 = APIObjectSysInit(0x15b0, THINGS_BUF, THINGS_END);
    }
    ((void (*)(i32))Unk_005966d0)(1);
    PermDataLoaded = 0;
    world = WORLD;
    WORLD = NULL;
    if (g_unk00915eb0 != 0 && g_unk009c41b0 == 0) {
        SpecialSlot save_icon;
        SpecialSlot legal;
        SpecialSlot logo;
        HintMtx save_icon_mtx;
        SpecialMtx legal_mtx;
        SpecialMtx logo_mtx;
        nuvec_s scale;
        f32 save_icon_time;
        f32 menu_time;
        f32 card_time;
        f32 legal_time;
        f32 logo_time;
        f32 intro_time;
        f32 elapsed;
        f32 fade_out;
        f32 alpha;
        FRAMETIME = g_unk00a90c2c;
        (*(SpecialMtx *)&pNuCam->mtx.m00) = (*(SpecialMtx *)&numtx_identity.m00);
        elapsed = 0.0f;
        fade_out = g_unk0091a96c;
        NuCameraSet((i32)pNuCam);
        InitPanel(g_unk009a5697);
        NuQFntSetCoordinateSystem(3);
        memset(&save_icon, 0, sizeof(save_icon));
        scale.x = scale.y = scale.z = 0.125f;
        NuMtxSetScale((numtx_s *)&save_icon_mtx, &scale);
        save_icon_mtx.m[3][2] = 1.0f;
        save_icon_time = LOADPERM_STAGE_TIME(2.5f);
        LoadPerm_LanguageSelect = 3;
        menu_time = 0.0f;
        card_time = 0.0f;
        if (GAMEDEMO != 0) {
            card_time = LOADPERM_STAGE_TIME(0.2f);
        }
        memset(&legal, 0, sizeof(legal));
        legal_time = 0.0f;
        if (g_unk00a90cb8 == 0) {
            logo_time = 0.0f;
        } else {
            logo_time = LOADPERM_STAGE_TIME(g_unk0091a978);
        }
        g_unk009c4afc = 0.0f;
        memset(&logo, 0, sizeof(logo));
        memset(g_unk009c4acc, 0, sizeof(g_unk009c4acc));
        intro_time = 0.0f;
        bgPostRequest((void *)LoadPermData, NULL, NULL, 0);
        while (PermDataLoaded == 0 || fade_out > 0.0f) {
            NuFrameBegin();
            NuCameraSet((i32)&g_unk029f3980);
            readpads_always = 1;
            ReadPads();
            FUN_004b39e0(GamePad, 0);
            if (g_unk009c4ac8 != NULL && legal_time >= LOADPERM_STAGE_TIME(5.0f) && logo_time >= LOADPERM_STAGE_TIME(g_unk0091a978) &&
                g_unk009c4afc < g_unk0091a958 + g_unk0091a95c + 0.1f) {
                if (g_unk009c4afc < g_unk0091a958) {
                    g_unk009c4afc += FRAMETIME;
                    if (g_unk009c4afc > g_unk0091a958) {
                        g_unk009c4afc = g_unk0091a958;
                    }
                } else if (PermDataLoaded != 0) {
                    g_unk009c4afc += FRAMETIME;
                }
            }
            elapsed += FRAMETIME;
            UpdateTimer(&g_unk00a90c38);
            menu_flash = NuFmod(g_unk00a90c40, 0.2f) < 0.1f ? 1 : 0;
            if (NOSOUND == 0) {
                NuSound3Update();
            }
            if (save_icon_time < LOADPERM_STAGE_TIME(2.5f) && save_icon_scene != NULL) {
                if (save_icon_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&save_icon)) {
                    if (!NuSpecialFind((nugscn_s *)save_icon_scene, &save_icon, g_unk0090a92c, 1)) {
                        save_icon_time = LOADPERM_STAGE_TIME(2.5f);
                    }
                } else {
                    save_icon_time += FRAMETIME;
                    if (save_icon_time > LOADPERM_STAGE_TIME(2.5f)) {
                        save_icon_time = LOADPERM_STAGE_TIME(2.5f);
                    }
                }
            }
            if (menu_time < g_unk0091a968 + g_unk0091a96c && save_icon_time >= LOADPERM_STAGE_TIME(2.5f) && Text_IsFontLoaded()) {
                if (LoadPerm_LanguageSelect == 0) {
                    NewMenuBatte(7, 0, -1);
                    g_unk00ac16a0 = -1.0f;
                    LoadPerm_LanguageSelect = 1;
                }
                if (LoadPerm_LanguageSelect == 1 && GameMenuLevel == 0) {
                    LoadPerm_LanguageSelect = 2;
                }
                if (LoadPerm_LanguageSelect == 2) {
                    menu_time += FRAMETIME;
                    if (menu_time >= g_unk0091a968 + g_unk0091a96c) {
                        LoadPerm_LanguageSelect = 3;
                    }
                }
            }
            if (card_time < LOADPERM_STAGE_TIME(0.2f) && save_icon_time >= LOADPERM_STAGE_TIME(2.5f) && LoadPerm_LanguageSelect == 3 &&
                LoadPerm_StringsLoaded != 0 && saveload_status == 1 && GameMenuLevel == 0) {
                card_time += FRAMETIME;
                if (card_time >= LOADPERM_STAGE_TIME(0.2f)) {
                    card_time = LOADPERM_STAGE_TIME(0.2f);
                }
            }
            if (legal_time < LOADPERM_STAGE_TIME(5.0f) && save_icon_time >= LOADPERM_STAGE_TIME(2.5f) && LoadPerm_LanguageSelect == 3 &&
                card_time >= LOADPERM_STAGE_TIME(0.2f) && g_unk009c4ae8 != 0) {
                if (legal_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&legal)) {
                    if (g_unk009c4ae4 == NULL || !FUN_004fa6c0(&legal_mtx, &legal)) {
                        legal_time = LOADPERM_STAGE_TIME(5.0f);
                    }
                } else {
                    legal_time += FRAMETIME;
                    if (legal_time > LOADPERM_STAGE_TIME(5.0f)) {
                        legal_time = LOADPERM_STAGE_TIME(5.0f);
                    }
                }
            }
            if (logo_time < LOADPERM_STAGE_TIME(g_unk0091a978) && save_icon_time >= LOADPERM_STAGE_TIME(2.5f) &&
                LoadPerm_LanguageSelect == 3 && card_time >= LOADPERM_STAGE_TIME(0.2f) && legal_time >= LOADPERM_STAGE_TIME(5.0f) &&
                g_unk009c4ae8 != 0) {
                if (logo_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&logo)) {
                    if (g_unk009c4aec == NULL || !FindSpecialMtx_004fa7e0(&logo, &logo_mtx)) {
                        logo_time = LOADPERM_STAGE_TIME(g_unk0091a978);
                    }
                } else {
                    logo_time += FRAMETIME;
                    if (logo_time > LOADPERM_STAGE_TIME(g_unk0091a978)) {
                        logo_time = LOADPERM_STAGE_TIME(g_unk0091a978);
                    }
                }
            }
            if (intro_time < LOADPERM_STAGE_TIME(3.0f) && save_icon_time >= LOADPERM_STAGE_TIME(2.5f) && LoadPerm_LanguageSelect == 3 &&
                card_time >= LOADPERM_STAGE_TIME(0.2f) && legal_time >= LOADPERM_STAGE_TIME(5.0f) &&
                logo_time >= LOADPERM_STAGE_TIME(g_unk0091a978) && Text_IsFontLoaded() && LoadPerm_StringsLoaded != 0 &&
                (StartupGameFlag1 == 0 || INTROTEXT_ID != -1)) {
                intro_time += FRAMETIME;
                if (intro_time > LOADPERM_STAGE_TIME(3.0f)) {
                    intro_time = LOADPERM_STAGE_TIME(3.0f);
                }
            }
            if (PermDataLoaded != 0 && save_icon_time >= LOADPERM_STAGE_TIME(2.5f) && LoadPerm_LanguageSelect == 3 &&
                card_time >= LOADPERM_STAGE_TIME(0.2f) && legal_time >= LOADPERM_STAGE_TIME(5.0f) &&
                logo_time >= LOADPERM_STAGE_TIME(g_unk0091a978) && intro_time >= LOADPERM_STAGE_TIME(3.0f) &&
                g_unk009c4afc >= g_unk0091a95c + g_unk0091a958) {
                fade_out -= FRAMETIME;
                if (fade_out < 0.0f) {
                    fade_out = 0.0f;
                }
            }
            NuRndrBeginScene(1);
            NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
            if (fade_out == g_unk0091a96c) {
                alpha = FUN_004fb6d0(save_icon_time, 2.5f);
                if (alpha > 0.0f) {
                    NuSpecialDrawAtAlpha((nuhspecial_s *)&save_icon, (numtx_s *)&save_icon_mtx, alpha);
                }
                DrawMenu(0);
                alpha = FUN_004fb6d0(legal_time, 5.0f);
                if (alpha > 0.0f) {
                    NuSpecialDrawAtAlpha((nuhspecial_s *)&legal, (numtx_s *)&legal_mtx, alpha);
                }
                alpha = FUN_004fb6d0(logo_time, g_unk0091a978);
                if (alpha > 0.0f) {
                    NuSpecialDrawAtAlpha((nuhspecial_s *)&logo, (numtx_s *)&logo_mtx, alpha);
                }
                FUN_004f9c80(elapsed, g_unk009c4afc);
                alpha = FUN_004fb6d0(intro_time, 3.0f);
                if (alpha > 0.0f && StartupGameFlag1 != 0) {
                    IntroText_Draw(alpha);
                }
            }
            NuRndrEndScene();
            FRAMETIME = NuFrameEnd();
            if (FRAMETIME > g_unk00a90c64 && CUTSTOPGAME == 0) {
                FRAMETIME = g_unk00a90c64;
            }
        }
        FUN_004fa790();
        if (g_unk009c4aec != NULL) {
            NuGScnRemove((nugscn_s *)g_unk009c4aec);
            g_unk009c4aec = NULL;
        }
        WORLD = world;
    } else {
        LoadPerm_LanguageSelect = 3;
        LoadPermData(NULL);
        if (g_unk009c4ae4 != NULL) {
            NuGScnRemove((nugscn_s *)g_unk009c4ae4);
            g_unk009c4ae4 = NULL;
        }
        if (g_unk009c4ac8 != NULL) {
            NuGScnRemove((nugscn_s *)g_unk009c4ac8);
            g_unk009c4ac8 = NULL;
        }
        if (g_unk009c4aec != NULL) {
            NuGScnRemove((nugscn_s *)g_unk009c4aec);
            g_unk009c4aec = NULL;
        }
        WORLD = world;
    }
}
