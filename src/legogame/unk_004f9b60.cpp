// legogame/unk_004f9b60.cpp: ported from lb1.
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

SAGA_DEFINE_VUVEC_CONSTANTS()

struct SpecialSlot {
    u32 v[3];
};

extern void *g_unklb1x009ccedc;
extern SpecialSlot g_unk009c4acc[2];
extern char g_unk0091a8f8[2][0x20];

extern "C" int NuSpecialFind(void *scene, SpecialSlot *out, char *name, int flag);

struct SpecialE {
    f32 f0, f1, f2, pad0c, f4, f5, f6, pad1c;
    i32 i20;
    f32 f24;
    i32 i28, i2c, i30, i34, i38;
    f32 f3c;
    i32 i40;
    char pad44[0xc];
};

struct SpecialInit {
    char pad0[0x10];
    SpecialE e[16];
    char pad510[4];
    f32 f514, f518, f51c, f520, f524, f528, f52c, f530, f534, f538, f53c, f540, f544;
    SpecialInit();
};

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

struct Unk_lb1x004f44c0_s {
    u8 unk_00[0x10];
    char name[1]; // 0x10
    void SetName(const char *src);
};

struct Unk_lb1x004f44e0_s {
    u8 unk_00[0x4];
    i32 field_04; // 0x4
    u8 unk_08[0x1c];
    i32 field_24; // 0x24
    Unk_lb1x004f44e0_s();
};

struct Unk_lb1x004f44f0_s {
    f32 v00[3]; // 0x00
    u8 pad0c[0x10 - 0x0c];
    f32 f10, f14, f18; // 0x10
    u8 pad1c[0x20 - 0x1c];
    i32 f20;           // 0x20
    f32 f24;           // 0x24
    i32 f28, f2c, f30; // 0x28
    i32 f34, f38;      // 0x34
    f32 f3c;           // 0x3c
    i32 f40;           // 0x40
    Unk_lb1x004f44f0_s();
};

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

struct Unklb1x_4f4_ea0Game {
    char pad0[0x10];
    u8 f10;
};

struct Unk4f4ea0Cam {
    char pad0[0x48];
    f32 f48;
};
struct nugscn_s;

extern "C" void NuGScnRemove(nugscn_s *);

void FUN_004fa3a0() {
    if (g_unklb1x009ccedc != 0) {
        NuGScnRemove((nugscn_s *)g_unklb1x009ccedc);
        g_unklb1x009ccedc = 0;
    }
}

struct Unklb1x_4f5_000Tbl {
    char pad0[8];
    const char *name;
    int pad0c;
};

struct Unk4f5000Ent {
    u8 pad0[0x14 - 0x0];
    char *name; // 0x14
    u8 pad18[0x24 - 0x18];
    Unklb1x_4f5_000Tbl *tbl; // 0x24
    i32 f28;
    u8 pad2c[0x30 - 0x2c];
    u8 f30;
    u8 pad31[0x32 - 0x31];
    u8 f32;
    u8 pad33[0x34 - 0x33];
    u8 f34;
    u8 pad35[0x38 - 0x35];
};

struct Unklb1x_4f5_000List {
    Unk4f5000Ent *base;
    u16 count;
};

struct Unklb1x_4f5_000Obj {
    char pad0[0x18];
    Unklb1x_4f5_000List *list;
    i32 *p1c;
};

struct BatIdentChar {
    void *result;
    char *dir;
    char *file;
    int pad;
};

struct ShModel {
    char pad0[0x168];
    i32 c168;
    char pad16c[0x24];
    i32 c190;
};

struct ShSrc {
    ShModel *model;
    i32 pad4, pad8;
    u32 mask;
};

struct ShEntry {
    ShSrc *src;
    i32 pad4, pad8;
    f32 t;
    i32 pad10, pad14;
};

struct ShRec {
    char pad0[0x48];
    void *anim;
    void *shadow;
    char pad50[0xc];
    u8 f5c;
};

struct ShBase {
    char pad0[0x18];
    char *base;
};

struct ShQ {
    char pad0[0x18];
    i32 *recs;
    char pad1c[0x25];
    u8 f41;
};

struct ShOwner {
    char pad0[0x18];
    f32 mtx[16];
    char pad58[0];
};

struct ShObj {
    char pad0[0x18];
    char mtx[0x40];
    ShQ *q;
    char pad5c[0x2c];
    u8 f88;
    char pad89[0x1b];
    ShEntry **entries;
};

struct Slotlb1x_944_158 {
    void *p;
    char pad[12];
};

struct Camlb1x_4f5_ae0 {
    u32 m[16];
    f32 f40;
    f32 pad44, pad48;
    f32 f4c, f50;
};

extern "C" void NuRndrRect2di(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

struct F90View {
    char pad[0x90];
    f32 f90;
};

struct F8View {
    char pad[8];
    f32 f8;
};

struct nugscn_s;

nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
extern "C" variptr_u permbuffer_ptr;
extern "C" variptr_u permbuffer_end;

typedef union variptr_u VARIPTR;

// The fields of NUMTL that LoadPerm1 writes.
struct UnkMtllb1x_4f6_230 {
    u8 pad00[0x40];
    u32 attribs;
    u32 attribs2;
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    u8 pad60[0x70 - 0x60];
    f32 opacity;
    i16 texture_id;
};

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

extern void *g_unk009cd0c0;
extern i32 g_unk009cd0c4;
extern variptr_u superbuffer_end;
extern int g_unk00944150;
extern VARIPTR permbuffer_base;
extern i32 NuLanguageGet(void);
extern char g_unk00944058[9];
extern void *g_unk009cd0c8;
extern void *g_unk009ccedc;
extern char g_unk0094409c[32];
extern f32 g_unk009cd0d8;

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct CD3DCoreGrab;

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
void Unk_SetGlobal_00560ba0(i32 v);
extern f32 debris_thinning_level;
void Unk_SetGlobal_0055fe60(i32 v);
extern NUCAMERA global_camera;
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

extern UnkMtl4f6230 *g_unk009cd0cc;
numtl_s *NuMtlCreateEx(i32 count, u32 plane);
struct DdMaterial;
extern DdMaterial *DebMat[];
void NuMtlUpdate(numtl_s *mtl);
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d);
void FUN_006e6fc0();
union PartVariPtr;
void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end);
void FUN_00562be0(void);
int NuFileExists(char *name);
extern i32 g_unk009665e4;
i32 edppLoadPage(char *path, i8 flag, struct nugscn_s *scene);
extern i32 g_unk009665e8;
extern APIDEBRISSYS_s *perm_debrissys;
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count, i32 flags, char **names, i32 page);
extern char *g_unk0093a4d0[400];
void FUN_005d8480(u32 *cursor, void *tex, char *path);
void FUN_005ff920(char *name, VARIPTR *buffer, void **tex);
struct RIPPLE_SET;
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end, i32 count);
extern RIPPLE_SET *g_unk009c5b24;
void FUN_00649e40(void *a, u32 *cursor, i32 *c);
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end);
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end);
void FUN_006ed4e0(u8 *random);
void CreateUsefulMaterials(void);
void edgraClumpsReset(void);
void EdResetPages(void);
void NuTexAnimProgSysInit(void);
void NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end);
void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer, variptr_u end);
void LoadThingsScene();
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2, f32 cycle);
void FUN_00620950(char *path, void *buf, void *buf_end);
extern i32 g_unk009c5a04;
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
void edpartSetParticlePage(i32 page);
extern i32 g_unk009622f8;
i32 edpartLoadPage(char *path, i8 mode, nugscn_s *scene);
extern nugscn_s *things_scene;
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end);
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);

struct BTFixUp_s {
    char *name;                     // 0x00
    i32 *id;                        // 0x04, receives the type id
    void (*fn[5])(struct bolt_s *); // 0x08
};

struct GizForceBoltSys {
    void *types;       // 0x00
    BTFixUp_s *fixups; // 0x04
    i32 count;         // 0x08
    void *fn[6];       // 0x0c
};

void BoltSys_Init(char *path, GizForceBoltSys *system, void *buf, void *buf_end);
extern GizForceBoltSys g_unk00935c04;

void LoadPerm2(void);
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2);
void Unk_LoadActionIndex(char *filename, char **arena);

// A script keyword and the parser it runs.
typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

void CharConfig_ConfigureAll(i32 count, nufpcomjmp_s *commands);
extern nufpcomjmp_s g_unk00936288[5];
void SetPlayerIDs(i32 id0, i32 id1);
extern i32 PlayerID[2];
void ExtraCharacterFixUpAfterConfig(void);
extern i32 g_unk00a94750;
extern i32 g_unk00963fc4;
void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buffer, VARIPTR buffer_end, i32 area_models,
                            void *pak_buffer, void *pak_buffer_end, i32 state);
extern char g_unk00936570[8];
extern f32 g_unk0096595c;
struct Unk640420View;
void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f);
struct Collection00434630;
extern Collection00434630 g_unk00ad0bd8;
struct ShopSrc;

struct UnkCollection4f7920 {
    ShopSrc *list;
    u16 columns, count;
    u8 pad08[0x16 - 8];
    u8 flags;
    u8 pad17;
};

void FUN_006404a0(char *name, void *list, UnkCollection4f7920 *collection, i32 flags0, i32 flags1, i32 a, i32 b, i32 count,
                  variptr_u *buffer, variptr_u *buffer_end, i32 c, f32 scale, i32 (*check)(i32));
extern i32 g_unk009cd804[2];

struct COLLECTION_s {
    struct COLLECTID *list; // 0x00
    u16 count_x;            // 0x04
    u16 count_y;            // 0x06
    u8 pad8[0x10 - 0x8];
    f32 unknown_10; // 0x10
    f32 unknown_14; // 0x14
};

extern COLLECTION_s g_unk009c58b8;
extern UnkCollection4f7920 g_unk009c58d4;
struct HubCollectionView;
extern HubCollectionView MiniKitCollection;
extern UnkCollection4f7920 g_unk009c58ec;
extern COLLECTION_s g_unk009c58a0;
i32 Collection_CheckDrivingVehicleFn(i32 id);
extern COLLECTION_s g_unk009c5934;
i32 Collection_CheckFloatingVehicleFn(i32 id);
extern COLLECTION_s g_unk009c5904;
i32 Collection_CheckFlyingVehicleFn(i32 id);
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer);
struct SPECIALMOVEFIXUP_s;
void SpecialMoves_Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup);
extern SPECIALMOVEFIXUP_s *g_unk00acd808;
void CharFlagsUpdate_00433600();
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
f32 g_unk0091aaa4[3] = {0.8f, 1.2f, 1.5f};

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

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

struct Owner00412f80 {
    u8 gap0[0x418 - 0x0];
    char *node;
    u8 gap41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 gap964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

typedef i32 (*PrepareSpecialMoveFn004fe170)(Packet00411d90 *, Object00412f80 *, i32);

struct PrepareSpecialMove00414670 {
    u32 capabilities;
    PrepareSpecialMoveFn004fe170 prepare;
};

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct Unk006be0e0Proc;
extern PrepareSpecialMove00414670 g_unk009359c0[12];
extern f32 drop_back_in_timer;
struct TeleportNodeView;
i32 FUN_0044c150(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

// from lb1 legogame/unk_004117f0.cpp
// (StarWars_PreparingForSpecialMove)

struct NuVec {
    f32 x, y, z;
    f32 LengthSquared() const;
};
union variptr_u;

// Mac: class VuVec (16 bytes, the display corners and axes).

// Mac: WorldMapInfo (0x554 bytes on both), constructed in WorldMapBase.
struct WorldMapInfo {
    WorldMapInfo();
    u8 pad000[0x528];
    f32 pointer_radius; // 0x528
    u8 pad52c[0x554 - 0x52c];
};

struct ShopSlot_lb1x004f7210 {
    i32 a;
    u8 pad04[0x20 - 4];
    i32 b;
    u8 pad24[4];

    ShopSlot_lb1x004f7210() {
        a = 0;
        b = 0;
    }
};

// Raw view of WORLD->area (0x130) and its flags byte (0x7c).
struct LFO_AREADATA {
    u8 pad0[0x3 - 0x0];
    u8 flags; // 0x03, 0x40 = lights flicker
};

struct LFO_WORLD {
    u8 pad[0x130];
    LFO_AREADATA *area; // 0x130
};

struct Unk00ace880 {
    u8 pad00[0x54];
    f32 f54; // 0x54
};

inline void *operator new(size_t, void *p) {
    return p;
}

#define PERMPTR (*(u32 *)&permbuffer_ptr)
#define PERMALIGN (PERMPTR = (PERMPTR + 15) & ~15u)

typedef union variptr_u VARIPTR;

struct UnkCollectionlb1x_4f7_920 {
    u8 pad00[0x16];
    u8 flags;
    u8 pad17;
};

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
extern "C" i32 NuStrICmp(const char *a, const char *b);

static void VuVecSet_004fd090(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

#include "lb1/gameapi/gamepads_unk.h"
struct AIPATHCNX_s;

struct AIPATHNODE_s {
    char *name;                 // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    f32 radius_squared;         // 0x14
    f32 min_height;             // 0x18
    f32 min_height_offset;      // 0x1c
    f32 max_height;             // 0x20
    f32 max_height_offset;      // 0x24
    u8 connection_count;        // 0x28
    u8 flags;                   // 0x29
    u8 has_special;             // 0x2a
    u8 runtime_flags;           // 0x2b
    i16 path_flags;             // 0x2c
    u8 distance_cache_nodes[2]; // 0x2e
    u8 special_route_index;     // 0x30
    u8 pad31[0x34 - 0x31];
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

extern "C" void SetSpecialMove(GameObject_s *o, AIPATHNODE_s *target, AIPATHNODE_s *previous, u8 state);
extern "C" u32 GAMEPAD_JUMP;

struct AIPATHCNX_s {
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    f32 extra_cost;                  // 0x24
};
struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct AIPATH_s {
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fd460(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0) {
        SetSpecialMove(owner, (struct AIPATHNODE_s *)owner->u418, 0, 0);
        owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
    } else {
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
        object->collision_priority |= 0x4000;
    }
    return 1;
}

i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *));

i32 FUN_004fd500(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *to = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    AIPATHNODE_s *from = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
    nuvec_s offset;
    f32 distance;
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x800) != 0) {
        offset.x = to->position.x - from->position.x;
        offset.y = 0.0f;
        offset.z = to->position.z - from->position.z;
        f32 radius = from->radius - packet->mover_height;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &from->position, &offset);
        packet->movement_stopping_distance = 0.0f;
        packet->movement_event_flags |= 0x800000;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (packet->pos14c.y >= to->min_height &&
        (distance = NuVecXZDistSqr(&object->position, &to->position, &offset)) >= to->radius_squared &&
        FUN_00447e80(owner, to, 0, 0) == 0) {
        packet->path_update_flag = 0;
        SetSpecialMove(owner, to, from, 0);
        ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_JUMP;
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
        packet->movement_destination = (*(AIPATHNODE_s **)packet->pad188)->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    return 0;
}

i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *));
extern "C" u32 GAMEPAD_SPECIAL;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

i32 FUN_004fd710(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *to = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if (owner->b9db != 0xf && owner->b9db != 0x47 && (owner->b9db != 0 || owner->b9df != 6)) {
            if (FUN_00447e80(owner, to, 0, 0) != 0) {
                return 1;
            }
            packet->movement_destination =
                packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
            packet->movement_stopping_distance = 0.0f;
            ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
            ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
            u32 capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
            if ((capabilities & 0x10) != 0) {
                GameObjectSetCanUse(owner, 0, 3, 1, 0.0f);
            } else if ((capabilities & 8) != 0) {
                GameObjectSetCanUse(owner, 0, 4, 1, 0.0f);
            }
            object->collision_priority |= 0x2000;
            return 1;
        }
        packet->movement_destination = to->position;
        packet->movement_stopping_distance = 0.0f;
        SetSpecialMove(owner, to, 0, 2);
        object->collision_priority |= 0x2000;
        return 1;
    }
    packet->movement_destination = object->position;
    packet->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x2000;
    return 1;
}

void ClearSpecialMove(GameObject_s *o);

i32 FUN_004fd940(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *node;
    switch ((i8)owner->b15cb) {
        case 0:
            if (owner->b9db == 0xf || owner->b9db == 0x47 || (owner->b9db == 0 && owner->b9df == 6)) {
                owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
                owner->movement_stopping_distance = 0.0f;
                object->collision_priority |= 0x4000;
                return 1;
            }
            owner->b15cb = 1;
            owner->f15d4 = 1.0f;
        case 1:
            node = (struct AIPATHNODE_s *)owner->u418;
            owner->movement_destination = node->position;
            owner->movement_stopping_distance = 0.0f;
            if (owner->s3b4 == node - owner->path->nodes || owner->f15d4 <= 0.0f) {
                ClearSpecialMove(owner);
                return 0;
            }
            object->collision_priority |= 0x4000;
            return 1;
    }
    return 0;
}

i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *));
int FUN_005c81f0(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fdaa0(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHCNX_s *connection = packet->path_info.connection;
    i32 from = connection->node_indices[packet->path_info.direction];
    i32 to = connection->node_indices[packet->path_info.direction == 0];
    AIPATHNODE_s *target = &packet->path_info.path->nodes[to];
    packet->movement_destination = packet->path_info.path->nodes[from].position;
    packet->movement_stopping_distance = 0.0f;
    if ((connection->traversal_flags[packet->path_info.direction] & 0x200) == 0 &&
        (packet->path_info.path->previous_inside_node_bits[to / 8] & (1 << (to % 8))) != 0) {
        if (FUN_00447e80(owner, target, 0, 0) != 0) {
            return 1;
        }
        packet->path_update_flag = 0;
    } else {
        if (packet->path_update_flag != 0 && FUN_00447e80(owner, target, 0, 0) != 0) {
            return 1;
        }
        switch (packet->path_update_flag) {
            case 0:
                if (FUN_005c81f0(owner) == 0) {
                    break;
                }
                packet->path_update_flag = 1;
            case 1:
                if (FUN_005c81f0(owner) != 0 &&
                    !(owner->collision_min.y > (*(f32 *)((char *)owner->techno + 0x34)) && owner->velocity.y > 0.0f)) {
                    break;
                }
                packet->path_update_flag = 2;
            case 2:
                packet->path_update_flag = 0;
                SetSpecialMove(owner, target, 0, 0);
                packet->movement_destination = target->position;
                packet->movement_stopping_distance = 0.0f;
                break;
        }
    }
    object->collision_priority |= 0x2000;
    return 1;
}

i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fdcc0(AIPACKET_s *packet, GameObject_s *object, i32 checks) {
    GameObject_s *owner = object->objptr;
    i32 current = owner->s3b4;
    i32 index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
    AIPATHNODE_s *destination = &packet->path_info.path->nodes[index];
    if (current == index || owner->b9db == 0x2b) {
        return 0;
    }
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x800) != 0) {
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_event_flags |= 0x800000;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (FUN_00447e80(owner, destination, 0, 0) != 0) {
        return 1;
    }
    StartBigJump(owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
    SetSpecialMove(owner, destination, 0, 3);
    return 0;
}

void ClearSpecialMove(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fde00(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0x1f) {
        owner->v958 = ((struct AIPATHNODE_s *)owner->u418)->position;
        object->collision_priority |= 0x4000;
        return 1;
    }
    ClearSpecialMove(owner);
    return 0;
}

struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x50 - 0x44];
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1c4 - 0x1a5];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fde60(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (((struct CHARACTERDATA *)owner->p54)->game_character->b13c & 0x40) {
        GameObject_s *participant = owner->p1158;
        if (participant != 0) {
            AIPATHNODE_s *destination =
                &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
            ReleaseTakeOver(participant, 1);
            StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
            SetSpecialMove(participant, destination, 0, 3);
        }
        return 1;
    }
    return 0;
}

struct AIPATHNODE_s;

extern "C" f32 ai_moveradius;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fdf10(AIPACKET_s *packet, GameObject_s *object) {
    i32 far_index;
    if (packet->path_info.dist > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    AIPATHNODE_s *near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    AIPATHNODE_s *far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];
    nuvec_s offset;
    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    f32 radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    f32 distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        AIPATHCNX_s *current = packet->path_info.connection;
        i32 reset = 0;
        if (packet->fallback_path_info.connection == current) {
            f32 edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.dist < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.dist > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_update_flag = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_update_flag) {
                case 0:
                    if (current->open == 0) {
                        packet->path_update_flag = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove(object->objptr, far_node, 0, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_update_flag = 0;
    }
    object->collision_priority |= 0x2000;
    return 1;
}

struct AISCRIPTPROCESS_s;
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
extern u32 g_unk00933128;
extern PrepareSpecialMove00414670 g_unk0091aac0[];

// from lb1 batman/unk_004117f0.cpp
i32 StarWars_PreparingForSpecialMove(AIPACKET_s *packet, GameObject_s *object, i32 checks) {
    GameObject_s *owner = object->objptr;
    u32 capabilities;
    PrepareSpecialMove00414670 *entry;

    if (owner->b9db == 0x5b) {
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= g_unk00933128;
    }
    if (packet->path_info.connection->traversal_flags[packet->path_info.direction] != 0 &&
        (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x40000000) == 0) {
        capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
        if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x8000) != 0 &&
            (((struct CHARACTERDATA *)owner->p54)->game_character->b13c & 0x40) == 0 && owner->takeover_target == 0 &&
            owner->b9db != 0x3c && (capabilities & 0xffff7fff) == 0) {
            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)object->p4, "TakeOverJump");
            return 1;
        }
        if (capabilities != 0 && (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x98000000) == 0) {
            for (entry = g_unk0091aac0; entry->prepare != 0; ++entry) {
                if ((entry->capabilities & capabilities) != 0) {
                    if (entry->prepare((Packet00411d90 *)packet, (Object00412f80 *)object, checks) != 0) {
                        return 1;
                    }
                    break;
                }
            }
        } else {
            packet->movement_destination = object->position;
            packet->movement_stopping_distance = 0.0f;
            object->collision_priority |= 0x2000;
            return 1;
        }
    }
    if ((packet->movement_event_flags & 0x20000000) != 0 && !owner->tag_disabled && drop_back_in_timer > 0.0f &&
        (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0xd8000000) == 0) {
        FUN_00447e80(owner, &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]], 0,
                     0);
    }
    return 0;
}

extern i16 id_snake;

void SetPathCapabilities(GameObject_s *object) {
    CHARACTERDATA *character = (struct CHARACTERDATA *)object->p54;
    object->capabilities = character->ai_path_capabilities | 0x20180040;
    if ((object->flags1f8 & 1) != 0) {
        object->capabilities |= 0x100;
    } else if ((object->flags1f8 & 4) == 0) {
        object->capabilities |= 0x80;
    }
    if (((i32 *)object->p50->p0c)[6] != 0) {
        object->capabilities |= 1;
    }
    if ((character->model_flags & 0x200000) == 0 && (character->model_flags & 8) != 0) {
        object->capabilities |= 0x1000;
    }
    if ((character->model_flags & 8) != 0) {
        object->capabilities |= 3;
    }
    if ((character->game_character->flags13c & 0x400000) != 0) {
        object->capabilities |= 0x23;
    }
    if ((character->model_flags & 0x40000) != 0) {
        object->capabilities |= 0x10;
    }
    if ((character->model_flags & 0x40) != 0) {
        object->capabilities |= 0x4004;
    }
    if ((character->model_flags & 0x100000) != 0) {
        object->capabilities |= 8;
    }
    if ((character->model_flags & 0x2000) != 0) {
        object->capabilities |= 0x10000;
    }
    if ((character->model_flags & 0x88) != 0 || (character->game_character->flags13c & 0x40) != 0) {
        object->capabilities |= 0x8000;
    }
    if (object->b24c != -1) {
        object->capabilities |= 0x20000;
    }
    if (object->type15b0 == id_snake) {
        object->capabilities |= 0x4000;
    }
}

i32 StarWars_PreparingForSpecialMove(AIPACKET_s *packet, GameObject_s *object, i32 checks);
i32 StarWars_MidSpecialMove(void *system, void *packet, GameObject_s *object);
extern "C" void SetUnk00ad78b0(void *fn);
extern "C" void SetUnk00ad78b4(void *fn);
extern u32 LEGO_AIPATHCNX_JUMP;
extern u32 LEGO_AIPATHCNX_R2D2GLIDE;
extern "C" u32 LEGO_AIPATHCNX_FORGOODIES;
extern "C" u32 LEGO_AIPATHCNX_FORBADDIES;
extern u32 g_aiMask;
extern u32 LEGO_AIPATHCNX_DONTTOGGLE;
extern u32 LEGO_AIPATHCNX_FULLTERRAIN;
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern "C" u32 LEGO_AIPATHCNX_JUMP_NOW;
extern "C" u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;

void StarWars_InitSpecialMoves(void) {
    LEGO_AIPATHCNX_JUMP = 1;
    LEGO_AIPATHCNX_R2D2GLIDE = 4;
    LEGO_AIPATHCNX_FORGOODIES = 0x80;
    LEGO_AIPATHCNX_FORBADDIES = 0x100;
    g_aiMask = 0x40000;
    LEGO_AIPATHCNX_DONTTOGGLE = 0x80000;
    LEGO_AIPATHCNX_FULLTERRAIN = 0x100000;
    LEGO_AIPATHCNX_BIGJUMP = 0x1000;
    LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
    LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
    LEGO_AIPATHCNX_JUMP_NOW = 0x400;
    LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x800;
    SetUnk00ad78b0(StarWars_PreparingForSpecialMove);
    SetUnk00ad78b4(StarWars_MidSpecialMove);
}

typedef i32 (*MidSpecialMoveFn004fe360)(void *system, void *packet, GameObject_s *object);

i32 FUN_004fd0c0(struct AISYS_s *, struct AIPACKET_s *, struct GameObject_s *);

MidSpecialMoveFn004fe360 g_unk0091aab0[4] = {(MidSpecialMoveFn004fe360)FUN_004fd0c0, FUN_004fd460, FUN_004fd940, FUN_004fde00};

i32 FUN_004fe880(struct AIPACKET_s *, struct GameObject_s *, i32);
i32 FUN_004fd500(Packet00411d90 *, Object00412f80 *, i32);

PrepareSpecialMove00414670 g_unk0091aac0[8] = {
    {35, (PrepareSpecialMoveFn004fe170)FUN_004fe880},         {4, FUN_004fd500},
    {24, (PrepareSpecialMoveFn004fe170)FUN_004fd710},         {64, (PrepareSpecialMoveFn004fe170)FUN_004fdaa0},
    {4096, (PrepareSpecialMoveFn004fe170)FUN_004fdcc0},       {0x8000, (PrepareSpecialMoveFn004fe170)FUN_004fde60},
    {0x20000000, (PrepareSpecialMoveFn004fe170)FUN_004fdf10}, {0}};

struct TEXTENTRY {
    i16 *text_id;
    i16 value;
    i16 pad;
};

extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009c5090;
extern i16 g_unk009c5094;
extern i16 g_unk009c5098;
extern i16 g_unk009c509c;
extern i16 g_unk009c50a0;
extern i16 g_unk009c50a4;
extern i16 g_unk009c50a8;
extern i16 g_unk009c50ac;
extern i16 g_unk009c50bc;
extern "C" i16 dat_008806e8;
extern i16 g_unk009c5930;
extern "C" i16 g_unk009c593c;
extern i16 g_unk009c50cc;
extern i16 g_unk009c50d0;
extern i16 g_unk009c50d4;
extern i16 g_unk009c50dc;
extern i16 g_unk009c50e0;
extern i16 g_unk009c50e4;
extern i16 g_unk009c50e8;
extern i16 g_unk009c50ec;
extern i16 g_unk009c50f0;
extern i16 g_unk009cd734;
extern i16 g_unk009c50f8;
extern i16 g_unk009c50fc;
extern i16 g_unk009c5100;
extern i16 g_unk009c5104;
extern i16 g_unk009c5108;
extern "C" i16 dat_00880728;
extern i16 g_unk009c5110;
extern i16 g_unk009c5114;
extern i16 g_unk009c5118;
extern i16 g_unk009c511c;
extern i16 g_unk009c5120;
extern i16 g_unk009c5124;
extern i16 g_unk009c5940;
extern i16 g_unk009c5944;
extern i16 g_unk009c5128;
extern i16 g_unk009c512c;
extern i16 g_unk009c5130;
extern i16 g_unk009c5134;
extern i16 g_unk009c5138;
extern i16 g_unk009c513c;
extern "C" i16 g_unk009c5140;
extern i16 g_unk009c5948;
extern i16 g_unk009c5144;
extern i16 g_unk009c537c;
extern i16 g_unk009c5148;
extern i16 g_unk009c594c;
extern i16 g_unk009c514c;
extern i16 g_unk009c5950;
extern i16 g_unk009c5954;
extern i16 g_unk009c5958;
extern i16 g_unk009c595c;
extern i16 g_unk009c5960;
extern i16 g_unk009c5964;
extern i16 g_unk009c5968;
extern i16 g_unk009c596c;
extern i16 g_unk009c5150;
extern i16 g_unk009c50b0;
extern i16 g_unk009c52c0;
extern i16 g_unk009c5154;
extern i16 g_unk009c5a74;
extern i16 g_unk009c50d8;
extern i16 g_unk009c599c;
extern i16 g_unk009c5998;
extern i16 g_unk009c59a0;
extern i16 g_unk009c59a4;
extern i16 g_unk009c59a8;
extern i16 g_unk009c59ac;
extern i16 g_unk009c5170;
extern i16 g_unk009c59b4;
extern i16 g_unk009c5174;
extern i16 g_unk009c5178;
extern i16 g_unk009c51e4;
extern i16 g_unk009c51e8;
extern i16 g_unk009c51ec;
extern i16 g_unk009c51f0;
extern i16 g_unk009c51f4;
extern i16 g_unk009c51f8;
extern i16 g_unk009c51fc;
extern i16 g_unk009c5420;
extern "C" i16 g_unk009c520c;
extern i16 g_unk009c51c8;
extern i16 g_unk009c51cc;
extern i16 g_unk009c51d0;
extern i16 g_unk009c51d8;
extern i16 g_unk009c52e8;
extern i16 g_unk009c52ec;
extern i16 g_unk009c52f0;
extern i16 g_unk009c53d4;
extern i16 g_unk009c53bc;
extern i16 g_unk009c5380;
extern i16 g_unk009c59f4;
extern i16 g_unk009c5384;
extern i16 g_unk009c53c0;
extern i16 g_unk009c5a1c;
extern i16 g_unk009c5a24;
extern i16 g_unk009c5a28;
extern i16 g_unk009c5a2c;
extern i16 g_unk009c5a20;
extern i16 g_unk009c5a3c;
extern i16 g_unk009c5a60;
extern i16 g_unk009c5390;
extern i16 g_unk009c5394;
extern i16 g_unk009c5398;
extern i16 g_unk009c539c;
extern i16 g_unk009c53a0;
extern i16 g_unk009c53a4;
extern i16 g_unk009c53a8;
extern i16 g_unk009c53b4;
extern i16 g_unk009c53b8;
extern i16 g_unk009c5a64;
extern i16 g_unk009c5a68;
extern i16 g_unk009c5a6c;
extern i16 g_unk009c5a70;
extern i16 g_unk009c5204;
extern "C" i16 g_unk009c5208;
extern "C" i16 g_unk009c52e0;
extern i16 g_unk009c5210;
extern i16 g_unk009c5214;
extern i16 g_unk009c5218;
extern i16 g_unk009c521c;
extern i16 g_unk009c5220;
extern i16 g_unk009c5224;
extern "C" i16 g_unk009c5228;
extern i16 g_unk009c522c;
extern i16 g_unk009c5230;
extern "C" i16 g_unk009c5234;
extern i16 g_unk009c5238;
extern i16 g_unk009c523c;
extern i16 g_unk009c5240;
extern i16 g_unk009c5244;
extern "C" i16 g_unk009c5248;
extern i16 g_unk009c524c;
extern i16 g_unk009c5250;
extern i16 g_unk009c5254;
extern "C" i16 g_unk009c5258;
extern "C" i16 tON;
extern "C" i16 tOFF;
extern i16 g_unk009c5264;
extern "C" i16 tACCEPT;
extern i16 g_unk009c526c;
extern i16 tBACK;
extern i16 g_unk009c5274;
extern i16 g_unk009c5310;
extern i16 g_unk009c5314;
extern i16 g_unk009c5318;
extern i16 g_unk009c531c;
extern i16 g_unk009c5320;
extern "C" i16 tMUSIC;
extern i16 g_unk009c5348;
extern i16 g_unk009c5340;
extern i16 g_unk009c5344;
extern i16 g_unk009c53d8;
extern i16 g_unk009c5328;
extern i16 g_unk009c532c;
extern i16 g_unk009c53dc;
extern i16 g_unk009c52c4;
extern i16 g_unk009c52c8;
extern i16 g_unk009c5200;
extern i16 g_unk009c52cc;
extern i16 g_unk009c5a7c;
extern i16 g_unk009c5a80;
extern i16 g_unk009c5330;
extern i16 g_unk009c5334;
extern i16 g_unk009c5338;
extern "C" i16 g_unk009c534c;
extern "C" i16 g_unk009c5350;
extern i16 g_unk009c52f8;
extern i16 g_unk009c5278;
extern i16 g_unk009c527c;
extern i16 g_unk009c5280;
extern i16 g_unk009c5284;
extern i16 g_unk009c5290;
extern i16 g_unk009c5294;
extern i16 g_unk009c5288;
extern i16 g_unk009c528c;
extern i16 g_unk009c5298;
extern i16 g_unk009c54d8;
extern i16 g_unk009c54dc;
extern i16 g_unk009c5a84;
extern i16 g_unk009c5a88;
extern i16 g_unk009c533c;
extern i16 g_unk009c529c;
extern i16 g_unk009c52a0;
extern i16 g_unk009c52a4;
extern i16 g_unk009c52a8;
extern i16 g_unk009c52fc;
extern "C" i16 tAUDIOVOLUME;
extern i16 g_unk009c5304;
extern i16 g_unk009c52b0;
extern i16 g_unk009c52b4;
extern i16 g_unk009c52b8;
extern i16 g_unk009c52bc;
extern i16 g_unk009c5308;
extern i16 g_unk009c52d0;
extern i16 g_unk009c52d4;
extern "C" i16 tOPT_EXTRA;
extern i16 g_unk009c5bb4;
extern i16 g_unk009c5bb8;
extern i16 g_unk009c5bbc;
extern i16 g_unk009c5bc0;
extern i16 g_unk009c5bc4;
extern i16 g_unk009c5bc8;
extern i16 g_unk009c5bcc;
extern i16 g_unk009c5bd0;
extern i16 g_unk009c5bd4;
extern i16 g_unk009c5bf8;
extern i16 g_unk009c5bd8;
extern i16 g_unk009c5bdc;
extern i16 g_unk009c5be0;
extern i16 g_unk009c5be4;
extern i16 g_unk009c5be8;
extern i16 g_unk009c5bec;
extern i16 g_unk009c5bf0;
extern i16 g_unk009c5bf4;
extern i16 g_unk009c5bfc;
extern i16 g_unk009c5c00;
extern i16 g_unk009c5c04;
extern i16 g_unk009c5634;
extern i16 g_unk009c5638;
extern i16 g_unk009c563c;
extern i16 g_unk009c5640;
extern i16 g_unk009c5644;
extern i16 g_unk009c5648;
extern i16 g_unk009c564c;
extern i16 g_unk009c5650;
extern i16 g_unk009c5654;
extern i16 g_unk009c5658;
extern i16 g_unk009c565c;
extern i16 g_unk009c5670;
extern i16 g_unk009c5674;
extern i16 g_unk009c5678;
extern i16 g_unk009c567c;
extern i16 g_unk009c5680;
extern i16 g_unk009c5684;
extern i16 g_unk009c5688;
extern i16 g_unk009c568c;
extern i16 g_unk009c5690;
extern i16 g_unk009c5694;
extern i16 g_unk009c5698;
extern i16 g_unk009c569c;
extern i16 g_unk009c56a0;
extern i16 g_unk009c56ac;
extern i16 g_unk009c56b0;
extern i16 g_unk009c56b4;
extern i16 g_unk009c56b8;
extern i16 g_unk009c56bc;
extern i16 g_unk009c56c0;
extern i16 g_unk009c56c4;
extern i16 g_unk009c56c8;
extern i16 g_unk009c56cc;
extern i16 g_unk009c56d0;
extern i16 g_unk009c56d4;
extern i16 g_unk009c56d8;
extern i16 g_unk009c56dc;
extern i16 g_unk009c56fc;
extern i16 g_unk009c5700;
extern i16 g_unk009c5704;
extern i16 g_unk009c5708;
extern i16 g_unk009c570c;
extern i16 g_unk009c5710;
extern i16 g_unk009c5714;
extern i16 g_unk009c5718;
extern i16 g_unk009c571c;
extern i16 g_unk009c5720;
extern i16 g_unk009c5724;
extern i16 g_unk009c5728;
extern i16 g_unk009c572c;
extern i16 g_unk009c5730;
extern i16 g_unk009c5734;
extern i16 g_unk009c5738;
extern i16 g_unk009c573c;
extern i16 g_unk009c5740;
extern i16 g_unk009c5744;
extern i16 g_unk009c5748;
extern i16 g_unk009c574c;
extern i16 g_unk009c5750;
extern i16 g_unk009c5754;
extern i16 g_unk009c5758;
extern i16 g_unk009c575c;
extern i16 g_unk009c5760;
extern i16 g_unk009c5764;
extern i16 g_unk009c5768;
extern i16 g_unk009c576c;
extern i16 g_unk009c5770;
extern i16 g_unk009c5774;
extern i16 g_unk009c5778;
extern i16 g_unk009c577c;
extern i16 g_unk009c5780;
extern i16 g_unk009c5784;
extern i16 g_unk009c5788;
extern i16 g_unk009c578c;
extern i16 g_unk009c5790;
extern i16 g_unk009c5794;
extern i16 g_unk009c5b68;
extern i16 g_unk009c5b6c;
extern i16 g_unk009c5b70;
extern i16 g_unk009c5b74;
extern i16 g_unk009c5b78;
extern i16 g_unk009c5b7c;
extern i16 g_unk009c5b80;
extern i16 g_unk009c5b84;
extern i16 g_unk009c5b88;
extern i16 g_unk009c5b8c;
extern i16 g_unk009c5b90;
extern i16 g_unk009c5b94;
extern i16 g_unk009c5b98;
extern i16 g_unk009c5b9c;
extern i16 g_unk009c5ba0;
extern i16 g_unk009c5ba4;
extern i16 g_unk009c5ba8;
extern i16 g_unk009c5bac;
extern i16 g_unk009c5bb0;
extern i16 g_unk009c5808;
extern i16 g_unk009c580c;
extern i16 g_unk009c5810;
extern i16 g_unk009c5814;
extern i16 g_unk009c5818;
extern i16 g_unk009c581c;
extern i16 g_unk009c5820;
extern i16 g_unk009c5824;
extern i16 g_unk009c5828;
extern i16 g_unk009c582c;
extern i16 g_unk009c5830;
extern i16 g_unk009c5834;
extern i16 g_unk009c5838;
extern i16 g_unk009c583c;
extern i16 g_unk009c5840;
extern i16 g_unk009c5844;
extern i16 g_unk009c5848;
extern i16 g_unk009c584c;
extern i16 g_unk009c5850;
extern i16 g_unk009c5854;
extern i16 g_unk009c5858;
extern i16 g_unk009c585c;
extern i16 g_unk009c5860;
extern i16 g_unk009c5864;
extern i16 g_unk009c5868;
extern i16 g_unk009c586c;
extern i16 g_unk009c5870;
extern i16 g_unk009c5874;
extern i16 g_unk009c5878;
extern i16 g_unk009c587c;
extern i16 g_unk009c5880;
extern i16 g_unk009c5884;
extern i16 g_unk009c5888;
extern i16 g_unk009c588c;
extern i16 g_unk009c5890;
extern i16 g_unk009c5894;
extern i16 g_unk009c5898;
extern i16 g_unk009c589c;
extern i16 g_unk009c58a4;
extern i16 g_unk009c58a8;
extern i16 g_unk009c58ac;
extern i16 g_unk009c58b0;
extern i16 g_unk009c58b4;
extern i16 g_unk009c58bc;
extern i16 g_unk009c58c0;
extern i16 g_unk009c58c4;
extern i16 g_unk009c58cc;
extern i16 g_unk009c58c8;
extern i16 g_unk009c58d0;
extern i16 g_unk009c58d8;
extern i16 g_unk009c58dc;
extern i16 g_unk009c58e0;
extern i16 g_unk009c58e4;
extern i16 g_unk009c58f0;
extern i16 g_unk009c58f4;
extern i16 g_unk009c58f8;
extern i16 g_unk009c58e8;
extern i16 g_unk009c58fc;
extern i16 g_unk009c5900;
extern i16 g_unk009c530c;

TEXTENTRY g_unk0091abe8[384] = {{&tNULL, -1},
                                {&tUNKNOWN, -1},
                                {&g_unk009c5090, -1},
                                {&g_unk009c5094, -1},
                                {&g_unk009c5098, -1},
                                {&g_unk009c509c, -1},
                                {&g_unk009c50a0, -1},
                                {&g_unk009c50a4, -1},
                                {&g_unk009c50a8, -1},
                                {&g_unk009c50ac, 20},
                                {&g_unk009c50bc, 49},
                                {&dat_008806e8, 50},
                                {&g_unk009c5930, -1},
                                {(i16 *)&g_unk009c5934, -1},
                                {&g_unk009c593c, -1},
                                {&g_unk009c50cc, -1},
                                {&g_unk009c50d0, -1},
                                {&g_unk009c50d4, -1},
                                {&g_unk009c50dc, -1},
                                {&g_unk009c50e0, -1},
                                {&g_unk009c50e4, -1},
                                {&g_unk009c50e8, -1},
                                {&g_unk009c50ec, -1},
                                {&g_unk009c50f0, -1},
                                {&g_unk009cd734, -1},
                                {&g_unk009c50f8, -1},
                                {&g_unk009c50fc, -1},
                                {&g_unk009c5100, -1},
                                {&g_unk009c5104, -1},
                                {&g_unk009c5108, -1},
                                {&dat_00880728, -1},
                                {&g_unk009c5110, -1},
                                {&g_unk009c5114, -1},
                                {&g_unk009c5118, -1},
                                {&g_unk009c511c, -1},
                                {&g_unk009c5120, -1},
                                {&g_unk009c5124, -1},
                                {&g_unk009c5940, -1},
                                {&g_unk009c5944, -1},
                                {&g_unk009c5128, -1},
                                {&g_unk009c512c, -1},
                                {&g_unk009c5130, -1},
                                {&g_unk009c5134, -1},
                                {&g_unk009c5138, -1},
                                {&g_unk009c513c, -1},
                                {&g_unk009c5140, -1},
                                {&g_unk009c5948, -1},
                                {&g_unk009c5144, -1},
                                {&g_unk009c537c, -1},
                                {&g_unk009c5148, -1},
                                {&g_unk009c594c, -1},
                                {&g_unk009c514c, -1},
                                {&g_unk009c5950, -1},
                                {&g_unk009c5954, -1},
                                {&g_unk009c5958, -1},
                                {&g_unk009c595c, -1},
                                {&g_unk009c5960, -1},
                                {&g_unk009c5964, -1},
                                {&g_unk009c5968, -1},
                                {&g_unk009c596c, -1},
                                {&g_unk009c5150, -1},
                                {&g_unk009c50b0, 77},
                                {&g_unk009c52c0, 740},
                                {&g_unk009c5154, 1656},
                                {&g_unk009c5a74, 295},
                                {&g_unk009c50d8, 296},
                                {&g_unk009c599c, 1673},
                                {&g_unk009c5998, 1674},
                                {&g_unk009c59a0, 336},
                                {&g_unk009c59a4, -1},
                                {&g_unk009c59a8, -1},
                                {&g_unk009c59ac, -1},
                                {&g_unk009c5170, -1},
                                {&g_unk009c59b4, 342},
                                {&g_unk009c5174, -1},
                                {&g_unk009c5178, -1},
                                {&g_unk009c51e4, 345},
                                {&g_unk009c51e8, 346},
                                {&g_unk009c51ec, -1},
                                {&g_unk009c51f0, -1},
                                {&g_unk009c51f4, -1},
                                {&g_unk009c51f8, -1},
                                {&g_unk009c51fc, -1},
                                {&g_unk009c5420, -1},
                                {&g_unk009c520c, -1},
                                {&g_unk009c51c8, 1433},
                                {&g_unk009c51cc, -1},
                                {&g_unk009c51d0, -1},
                                {&g_unk009c51d8, 1441},
                                {&g_unk009c52e8, 660},
                                {&g_unk009c52ec, -1},
                                {&g_unk009c52f0, -1},
                                {&g_unk009c53d4, -1},
                                {&g_unk009c53bc, -1},
                                {&g_unk009c5380, -1},
                                {&g_unk009c59f4, -1},
                                {&g_unk009c5384, -1},
                                {&g_unk009c53c0, -1},
                                {&g_unk009c5a1c, -1},
                                {&g_unk009c5a24, -1},
                                {&g_unk009c5a28, -1},
                                {&g_unk009c5a2c, -1},
                                {&g_unk009c5a20, -1},
                                {&g_unk009c5a3c, -1},
                                {&g_unk009c5a60, -1},
                                {&g_unk009c5390, -1},
                                {&g_unk009c5394, -1},
                                {&g_unk009c5398, -1},
                                {&g_unk009c539c, -1},
                                {&g_unk009c53a0, -1},
                                {&g_unk009c53a4, -1},
                                {&g_unk009c53a8, -1},
                                {&g_unk009c53b4, -1},
                                {&g_unk009c53b8, -1},
                                {&g_unk009c5a64, -1},
                                {&g_unk009c5a68, -1},
                                {&g_unk009c5a6c, -1},
                                {&g_unk009c5a70, -1},
                                {&g_unk009c5204, 700},
                                {&g_unk009c5208, -1},
                                {&g_unk009c52e0, -1},
                                {&g_unk009c5210, -1},
                                {&g_unk009c5214, -1},
                                {&g_unk009c5218, -1},
                                {&g_unk009c521c, -1},
                                {&g_unk009c5220, -1},
                                {&g_unk009c5224, -1},
                                {&g_unk009c5228, -1},
                                {&g_unk009c522c, -1},
                                {&g_unk009c5230, -1},
                                {&g_unk009c5234, -1},
                                {&g_unk009c5238, -1},
                                {&g_unk009c523c, -1},
                                {&g_unk009c5240, -1},
                                {&g_unk009c5244, -1},
                                {&g_unk009c5248, -1},
                                {&g_unk009c524c, -1},
                                {&g_unk009c5250, -1},
                                {&g_unk009c5254, -1},
                                {&g_unk009c5258, -1},
                                {&tON, -1},
                                {&tOFF, -1},
                                {&g_unk009c5264, -1},
                                {&tACCEPT, -1},
                                {&g_unk009c526c, -1},
                                {&tBACK, -1},
                                {&g_unk009c5274, -1},
                                {&g_unk009c5310, -1},
                                {&g_unk009c5314, -1},
                                {&g_unk009c5318, -1},
                                {&g_unk009c531c, -1},
                                {&g_unk009c5320, -1},
                                {&tMUSIC, -1},
                                {&g_unk009c5348, -1},
                                {&g_unk009c5340, 1267},
                                {&g_unk009c5344, 735},
                                {&g_unk009c53d8, -1},
                                {&g_unk009c5328, -1},
                                {&g_unk009c532c, -1},
                                {&g_unk009c53dc, -1},
                                {&g_unk009c52c0, -1},
                                {&g_unk009c52c4, -1},
                                {&g_unk009c52c8, -1},
                                {&g_unk009c5200, -1},
                                {&g_unk009c52cc, -1},
                                {&g_unk009c5a7c, -1},
                                {&g_unk009c5a80, -1},
                                {&g_unk009c5330, -1},
                                {&g_unk009c5334, -1},
                                {&g_unk009c5338, -1},
                                {&g_unk009c534c, -1},
                                {&g_unk009c5350, -1},
                                {&g_unk009c52f8, 790},
                                {&g_unk009c5278, 816},
                                {&g_unk009c527c, -1},
                                {&g_unk009c5280, 819},
                                {&g_unk009c5284, -1},
                                {&g_unk009c5290, -1},
                                {&g_unk009c5294, -1},
                                {&g_unk009c5288, -1},
                                {&g_unk009c528c, -1},
                                {&g_unk009c5298, -1},
                                {&g_unk009c54d8, -1},
                                {&g_unk009c54dc, -1},
                                {&g_unk009c5a84, -1},
                                {&g_unk009c5a88, -1},
                                {&g_unk009c533c, -1},
                                {&g_unk009c529c, -1},
                                {&g_unk009c52a0, -1},
                                {&g_unk009c52a4, -1},
                                {&g_unk009c52a8, -1},
                                {&g_unk009c52fc, 846},
                                {&tAUDIOVOLUME, 848},
                                {&g_unk009c5304, -1},
                                {&g_unk009c52b0, -1},
                                {&g_unk009c52b4, -1},
                                {&g_unk009c52b8, -1},
                                {&g_unk009c52bc, -1},
                                {&g_unk009c5308, 856},
                                {&g_unk009c52d0, -1},
                                {&g_unk009c52d4, -1},
                                {&tOPT_EXTRA, 1270},
                                {&g_unk009c5bb4, -1},
                                {&g_unk009c5bb8, -1},
                                {&g_unk009c5bbc, -1},
                                {&g_unk009c5bc0, -1},
                                {&g_unk009c5bc4, -1},
                                {&g_unk009c5bc8, -1},
                                {&g_unk009c5bcc, -1},
                                {&g_unk009c5bd0, -1},
                                {&g_unk009c5bd4, -1},
                                {&g_unk009c5bf8, -1},
                                {&g_unk009c5bd8, -1},
                                {&g_unk009c5bdc, -1},
                                {&g_unk009c5be0, -1},
                                {&g_unk009c5be4, -1},
                                {&g_unk009c5be8, -1},
                                {&g_unk009c5bec, -1},
                                {&g_unk009c5bf0, -1},
                                {&g_unk009c5bf4, -1},
                                {&g_unk009c5bfc, -1},
                                {&g_unk009c5c00, -1},
                                {&g_unk009c5c04, -1},
                                {&g_unk009c5634, 1187},
                                {&g_unk009c5638, -1},
                                {&g_unk009c563c, -1},
                                {&g_unk009c5640, -1},
                                {&g_unk009c5644, -1},
                                {&g_unk009c5648, -1},
                                {&g_unk009c564c, -1},
                                {&g_unk009c5650, -1},
                                {&g_unk009c5654, -1},
                                {&g_unk009c5658, -1},
                                {&g_unk009c565c, -1},
                                {&g_unk009c5670, 1203},
                                {&g_unk009c5674, -1},
                                {&g_unk009c5678, -1},
                                {&g_unk009c567c, -1},
                                {&g_unk009c5680, -1},
                                {&g_unk009c5684, -1},
                                {&g_unk009c5688, -1},
                                {&g_unk009c568c, 1211},
                                {&g_unk009c5690, -1},
                                {&g_unk009c5694, -1},
                                {&g_unk009c5698, -1},
                                {&g_unk009c569c, 1216},
                                {&g_unk009c56a0, -1},
                                {&g_unk009c56ac, 1227},
                                {&g_unk009c56b0, -1},
                                {&g_unk009c56b4, -1},
                                {&g_unk009c56b8, -1},
                                {&g_unk009c56bc, -1},
                                {&g_unk009c56c0, -1},
                                {&g_unk009c56c4, -1},
                                {&g_unk009c56c8, -1},
                                {&g_unk009c56cc, -1},
                                {&g_unk009c56d0, -1},
                                {&g_unk009c56d4, -1},
                                {&g_unk009c56d8, -1},
                                {&g_unk009c56dc, -1},
                                {&g_unk009c56fc, 1248},
                                {&g_unk009c5700, -1},
                                {&g_unk009c5704, -1},
                                {&g_unk009c5708, -1},
                                {&g_unk009c570c, -1},
                                {&g_unk009c5710, -1},
                                {&g_unk009c5714, -1},
                                {&g_unk009c5718, -1},
                                {&g_unk009c571c, -1},
                                {&g_unk009c5720, -1},
                                {&g_unk009c5724, -1},
                                {&g_unk009c5728, -1},
                                {&g_unk009c572c, -1},
                                {&g_unk009c5730, -1},
                                {&g_unk009c5734, -1},
                                {&g_unk009c5738, -1},
                                {&g_unk009c573c, -1},
                                {&g_unk009c5740, -1},
                                {&g_unk009c5744, -1},
                                {&g_unk009c5748, 1450},
                                {&g_unk009c574c, -1},
                                {&g_unk009c5750, -1},
                                {&g_unk009c5754, -1},
                                {&g_unk009c5758, -1},
                                {&g_unk009c575c, -1},
                                {&g_unk009c5760, -1},
                                {&g_unk009c5764, -1},
                                {&g_unk009c5768, -1},
                                {&g_unk009c576c, -1},
                                {&g_unk009c5770, -1},
                                {&g_unk009c5774, -1},
                                {&g_unk009c5778, -1},
                                {&g_unk009c577c, -1},
                                {&g_unk009c5780, -1},
                                {&g_unk009c5784, -1},
                                {&g_unk009c5788, -1},
                                {&g_unk009c578c, -1},
                                {&g_unk009c5790, -1},
                                {&g_unk009c5794, -1},
                                {&g_unk009c5b68, -1},
                                {&g_unk009c5b6c, -1},
                                {&g_unk009c5b70, -1},
                                {&g_unk009c5b74, -1},
                                {&g_unk009c5b78, -1},
                                {&g_unk009c5b7c, -1},
                                {&g_unk009c5b80, -1},
                                {&g_unk009c5b84, -1},
                                {&g_unk009c5b88, -1},
                                {&g_unk009c5b8c, -1},
                                {&g_unk009c5b90, -1},
                                {&g_unk009c5b94, -1},
                                {&g_unk009c5b98, -1},
                                {&g_unk009c5b9c, -1},
                                {&g_unk009c5ba0, -1},
                                {&g_unk009c5ba4, -1},
                                {&g_unk009c5ba8, -1},
                                {&g_unk009c5bac, -1},
                                {&g_unk009c5bb0, -1},
                                {&g_unk009c5808, 1700},
                                {&g_unk009c580c, 1701},
                                {&g_unk009c5810, -1},
                                {&g_unk009c5814, -1},
                                {&g_unk009c5818, -1},
                                {&g_unk009c581c, -1},
                                {&g_unk009c5820, -1},
                                {&g_unk009c5824, -1},
                                {&g_unk009c5828, -1},
                                {&g_unk009c582c, -1},
                                {&g_unk009c5830, 1764},
                                {&g_unk009c5834, 1711},
                                {&g_unk009c5838, -1},
                                {&g_unk009c583c, -1},
                                {&g_unk009c5840, -1},
                                {&g_unk009c5844, -1},
                                {&g_unk009c5848, -1},
                                {&g_unk009c584c, -1},
                                {&g_unk009c5850, -1},
                                {&g_unk009c5854, -1},
                                {&g_unk009c5858, -1},
                                {&g_unk009c585c, -1},
                                {&g_unk009c5860, -1},
                                {&g_unk009c5864, -1},
                                {&g_unk009c5868, -1},
                                {&g_unk009c586c, -1},
                                {&g_unk009c5870, -1},
                                {&g_unk009c5874, -1},
                                {&g_unk009c5878, -1},
                                {&g_unk009c587c, -1},
                                {&g_unk009c5880, -1},
                                {&g_unk009c5884, -1},
                                {&g_unk009c5888, -1},
                                {&g_unk009c588c, 1734},
                                {&g_unk009c5890, -1},
                                {&g_unk009c5894, -1},
                                {&g_unk009c5898, -1},
                                {&g_unk009c589c, -1},
                                {(i16 *)&g_unk009c58a0, -1},
                                {&g_unk009c58a4, -1},
                                {&g_unk009c58a8, 1742},
                                {&g_unk009c58ac, -1},
                                {&g_unk009c58b0, -1},
                                {&g_unk009c58b4, -1},
                                {(i16 *)&g_unk009c58b8, -1},
                                {&g_unk009c58bc, -1},
                                {&g_unk009c58c0, -1},
                                {&g_unk009c58c4, -1},
                                {&g_unk009c58cc, -1},
                                {&g_unk009c58c8, 1751},
                                {&g_unk009c58d0, -1},
                                {(i16 *)&g_unk009c58d4, -1},
                                {&g_unk009c58d8, -1},
                                {&g_unk009c58dc, -1},
                                {&g_unk009c58e0, -1},
                                {&g_unk009c58e4, -1},
                                {&g_unk009c58f0, -1},
                                {&g_unk009c58f4, -1},
                                {&g_unk009c58f8, -1},
                                {&g_unk009c58e8, -1},
                                {(i16 *)&g_unk009c58ec, -1},
                                {&g_unk009c58fc, -1},
                                {&g_unk009c5900, -1},
                                {(i16 *)&g_unk009c5904, -1},
                                {&g_unk009c530c, 1343},
                                {NULL, -1}};

extern i16 g_unk009c50b8;
extern i16 g_unk009c50c4;
extern i16 g_unk009c5158;
extern i16 g_unk009c515c;
extern i16 g_unk009c5160;
extern i16 g_unk009c5164;
extern i16 g_unk009c5168;
extern i16 g_unk009c516c;
extern i16 g_unk009c52ac;
extern i16 g_unk009c52d8;
extern i16 g_unk009c52dc;
extern i16 g_unk009c52e4;
extern i16 g_unk009c5354;
extern i16 g_unk009c5358;
extern i16 g_unk009c535c;
extern i16 g_unk009c5360;
extern i16 g_unk009c5364;
extern i16 g_unk009c5368;
extern i16 g_unk009c536c;
extern i16 g_unk009c5370;
extern i16 g_unk009c5374;
extern i16 g_unk009c5378;
extern i16 g_unk009c50b4;
extern i16 g_unk009c52f4;
extern i16 g_unk009c5388;
extern i16 g_unk009c538c;
extern i16 g_unk009c53ac;
extern i16 g_unk009c53b0;
extern i16 g_unk009c53c4;
extern i16 g_unk009c53c8;
extern i16 g_unk009c53cc;
extern i16 g_unk009c53d0;

TEXTENTRY g_unk0091b7e8[238] = {{&tNULL},
                                {&tUNKNOWN, 1},
                                {&g_unk009c5090, 2},
                                {&g_unk009c5094, 3},
                                {&g_unk009c5098, 4},
                                {&g_unk009c509c, 5},
                                {&g_unk009c50a0, 6},
                                {&g_unk009c50a4, 7},
                                {&g_unk009c50a8, 8},
                                {&g_unk009c50ac, 200},
                                {&g_unk009c50b8, -1},
                                {&dat_008806e8, -1},
                                {&g_unk009c50c4, -1},
                                {&g_unk009c50d8, -1},
                                {&g_unk009c50cc, -1},
                                {&g_unk009c50d0, -1},
                                {&g_unk009c50d4, -1},
                                {&g_unk009c50dc, -1},
                                {&g_unk009c50e0, -1},
                                {&g_unk009c50e4, -1},
                                {&g_unk009c50e8, -1},
                                {&g_unk009c50ec, -1},
                                {&g_unk009c50f0, -1},
                                {&g_unk009cd734, -1},
                                {&g_unk009c50f8, -1},
                                {&g_unk009c50fc, -1},
                                {&g_unk009c5100, -1},
                                {&g_unk009c5104, -1},
                                {&g_unk009c5108, -1},
                                {&dat_00880728, -1},
                                {&g_unk009c5110, -1},
                                {&g_unk009c5114, -1},
                                {&g_unk009c5118, -1},
                                {&g_unk009c511c, -1},
                                {&g_unk009c5120, -1},
                                {&g_unk009c5124, -1},
                                {&g_unk009c5128, -1},
                                {&g_unk009c512c, -1},
                                {&g_unk009c5130, -1},
                                {&g_unk009c5134, -1},
                                {&g_unk009c5138, -1},
                                {&g_unk009c513c, -1},
                                {&g_unk009c5140, -1},
                                {&g_unk009c5144, -1},
                                {&g_unk009c5148, -1},
                                {&g_unk009c514c, -1},
                                {&g_unk009c5150, -1},
                                {&g_unk009c5158, -1},
                                {&g_unk009c515c, -1},
                                {&g_unk009c5160, -1},
                                {&g_unk009c5164, 241},
                                {&g_unk009c5168, -1},
                                {&g_unk009c516c, -1},
                                {&g_unk009c5170, -1},
                                {&g_unk009c5174, -1},
                                {&g_unk009c5178, -1},
                                {&g_unk009c51e8, -1},
                                {&g_unk009c51ec, -1},
                                {&g_unk009c50b0, -1},
                                {&g_unk009c5200, -1},
                                {&g_unk009c5204, -1},
                                {&g_unk009c5208, -1},
                                {&g_unk009c520c, -1},
                                {&g_unk009c5210, -1},
                                {&g_unk009c5214, -1},
                                {&g_unk009c5218, -1},
                                {&g_unk009c521c, -1},
                                {&g_unk009c5220, -1},
                                {&g_unk009c5224, -1},
                                {&g_unk009c5228, -1},
                                {&g_unk009c522c, -1},
                                {&g_unk009c5230, -1},
                                {&g_unk009c5234, -1},
                                {&g_unk009c5238, -1},
                                {&g_unk009c523c, -1},
                                {&g_unk009c5240, -1},
                                {&g_unk009c5244, -1},
                                {&g_unk009c5248, -1},
                                {&g_unk009c524c, -1},
                                {&g_unk009c5250, -1},
                                {&g_unk009c5254, -1},
                                {&g_unk009c5258, -1},
                                {&tON, -1},
                                {&tOFF, -1},
                                {&g_unk009c5264, -1},
                                {&tACCEPT, -1},
                                {&g_unk009c526c, -1},
                                {&tBACK, -1},
                                {&g_unk009c5274, -1},
                                {&g_unk009c5278, -1},
                                {&g_unk009c527c, -1},
                                {&g_unk009c5280, -1},
                                {&g_unk009c5284, -1},
                                {&g_unk009c5288, -1},
                                {&g_unk009c528c, -1},
                                {&g_unk009c5290, -1},
                                {&g_unk009c5294, -1},
                                {&g_unk009c5298, -1},
                                {&g_unk009c529c, -1},
                                {&g_unk009c52a0, -1},
                                {&g_unk009c52a4, -1},
                                {&g_unk009c52a8, -1},
                                {&g_unk009c52ac, -1},
                                {&g_unk009c52b0, -1},
                                {&g_unk009c52b4, -1},
                                {&g_unk009c52b8, -1},
                                {&g_unk009c52bc, -1},
                                {&g_unk009c52c0, -1},
                                {&g_unk009c52c4, -1},
                                {&g_unk009c52c8, -1},
                                {&g_unk009c52cc, -1},
                                {&g_unk009c52d0, -1},
                                {&g_unk009c52d4, -1},
                                {&g_unk009c52d8, -1},
                                {&g_unk009c52dc, -1},
                                {&g_unk009c52e0, -1},
                                {&g_unk009c52e4, -1},
                                {&g_unk009c52e8, -1},
                                {&g_unk009c52ec, -1},
                                {&g_unk009c52f0, -1},
                                {&g_unk009c52f8, -1},
                                {&g_unk009c52fc, -1},
                                {&tAUDIOVOLUME, -1},
                                {&g_unk009c5304, -1},
                                {&g_unk009c5308, -1},
                                {&g_unk009c5310, -1},
                                {&g_unk009c5314, -1},
                                {&g_unk009c5318, -1},
                                {&g_unk009c531c, -1},
                                {&g_unk009c5320, -1},
                                {&tMUSIC, -1},
                                {&g_unk009c5328, -1},
                                {&g_unk009c532c, -1},
                                {&g_unk009c5330, -1},
                                {&g_unk009c5334, -1},
                                {&g_unk009c5338, -1},
                                {&g_unk009c533c, -1},
                                {&g_unk009c5344, -1},
                                {&g_unk009c5348, -1},
                                {&g_unk009c5354, 330},
                                {&g_unk009c5358, -1},
                                {&g_unk009c535c, -1},
                                {&g_unk009c5360, -1},
                                {&g_unk009c5364, -1},
                                {&g_unk009c5368, -1},
                                {&g_unk009c536c, -1},
                                {&g_unk009c5370, -1},
                                {&g_unk009c5374, -1},
                                {&g_unk009c5378, -1},
                                {&g_unk009c537c, -1},
                                {&g_unk009c50b4, -1},
                                {&g_unk009c52f4, -1},
                                {&g_unk009c5380, 600},
                                {&g_unk009c5384, -1},
                                {&g_unk009c5388, -1},
                                {&g_unk009c538c, -1},
                                {&g_unk009c5390, -1},
                                {&g_unk009c5394, -1},
                                {&g_unk009c5398, -1},
                                {&g_unk009c539c, -1},
                                {&g_unk009c53a0, -1},
                                {&g_unk009c53a4, -1},
                                {&g_unk009c53a8, -1},
                                {&g_unk009c53ac, -1},
                                {&g_unk009c53b0, -1},
                                {&g_unk009c53b4, -1},
                                {&g_unk009c53b8, -1},
                                {&g_unk009c53bc, -1},
                                {&g_unk009c53c4, -1},
                                {&g_unk009c53c8, -1},
                                {&g_unk009c53cc, -1},
                                {&g_unk009c53d0, -1},
                                {&g_unk009c530c, 1343},
                                {&g_unk009c5808, 1701},
                                {&g_unk009c580c, 1701},
                                {&g_unk009c5810, -1},
                                {&g_unk009c5814, -1},
                                {&g_unk009c5818, -1},
                                {&g_unk009c581c, -1},
                                {&g_unk009c5820, -1},
                                {&g_unk009c5824, -1},
                                {&g_unk009c5828, -1},
                                {&g_unk009c582c, -1},
                                {&g_unk009c5830, 1712},
                                {&g_unk009c5834, 1713},
                                {&g_unk009c5838, -1},
                                {&g_unk009c583c, -1},
                                {&g_unk009c5840, -1},
                                {&g_unk009c5844, -1},
                                {&g_unk009c5848, -1},
                                {&g_unk009c584c, -1},
                                {&g_unk009c5850, -1},
                                {&g_unk009c5854, -1},
                                {&g_unk009c5858, -1},
                                {&g_unk009c585c, -1},
                                {&g_unk009c5860, -1},
                                {&g_unk009c5864, -1},
                                {&g_unk009c5868, -1},
                                {&g_unk009c586c, -1},
                                {&g_unk009c5870, -1},
                                {&g_unk009c5874, -1},
                                {&g_unk009c5878, -1},
                                {&g_unk009c587c, -1},
                                {&g_unk009c5880, -1},
                                {&g_unk009c5884, -1},
                                {&g_unk009c5888, -1},
                                {&g_unk009c588c, -1},
                                {&g_unk009c5890, -1},
                                {&g_unk009c5894, -1},
                                {&g_unk009c5898, -1},
                                {&g_unk009c589c, -1},
                                {(i16 *)&g_unk009c58b8, -1},
                                {&g_unk009c58bc, -1},
                                {&g_unk009c58c0, -1},
                                {(i16 *)&g_unk009c58a0, -1},
                                {&g_unk009c58a4, -1},
                                {&g_unk009c58a8, -1},
                                {&g_unk009c58ac, -1},
                                {&g_unk009c58b0, -1},
                                {&g_unk009c58b4, -1},
                                {&g_unk009c58c4, -1},
                                {&g_unk009c58cc, -1},
                                {&g_unk009c58c8, -1},
                                {&g_unk009c58d0, -1},
                                {(i16 *)&g_unk009c58d4, -1},
                                {&g_unk009c58d8, -1},
                                {&g_unk009c58dc, -1},
                                {&g_unk009c58e0, -1},
                                {&g_unk009c58e4, -1},
                                {&g_unk009c58f0, -1},
                                {&g_unk009c58f4, -1},
                                {&g_unk009c58f8, -1},
                                {&g_unk009c58e8, -1},
                                {(i16 *)&g_unk009c58ec, -1},
                                {&g_unk009c58fc, -1},
                                {&g_unk009c5900, -1},
                                {(i16 *)&g_unk009c5904, -1},
                                {NULL, -1}};
extern "C" f32 FRAMETIME;

// from lb1 batman/unk_004117f0.cpp
i32 StarWars_MidSpecialMove(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    owner->f15d4 -= FRAMETIME;
    if (owner->u418 != 0) {
        if (FUN_00447e80(owner, (struct AIPATHNODE_s *)owner->u418, 0, 0) != 0) {
            ClearSpecialMove(owner);
        } else {
            MidSpecialMoveFn004fe360 function = g_unk0091aab0[(i8)owner->b15ca];
            if (function != 0) {
                return function(system, packet, object);
            }
        }
    }
    return 0;
}

void Unk_InlineUser_004fd090(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_004fd090(v, x, y, z, w);
}

u32 AIPathParseStarWarsFlag(char *name) {
    if (NuStrICmp(name, "DBLJUMP") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "R2D2GLIDE") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "ZIPUP") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "USEHATCH") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "JARJARJUMP") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "HOVERTUBE") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "SWAMP") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "TAKEOVER") == 0) {
        return 0x8000;
    }
    if (NuStrICmp(name, "VEHICLE") == 0) {
        return 0x10000;
    }
    if (NuStrICmp(name, "PARTY") == 0) {
        return 0x20000;
    }
    if (NuStrICmp(name, "FORGOODIES") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "FORBADDIES") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "OBSTACLE") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "JUMP_NOW") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "DONT_JUMP_NOW") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "BLOCKAGE") == 0) {
        return 0x40000;
    }
    if (NuStrICmp(name, "JUMP") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "DONTTOGGLE") == 0) {
        return 0x80000;
    }
    if (NuStrICmp(name, "FULLTERRAIN") == 0) {
        return 0x100000;
    }
    return 0;
}

// from lb1 legogame/unk_004f6ca0.cpp
void Unk_004ff1c0(void) {
}

enum AIJUMP_STATE {
    AIJUMP_NONE,
    AIJUMP_APPROACH,
    AIJUMP_BACK_UP,
    AIJUMP_RUN_UP,
    AIJUMP_TAKE_OFF,
    AIJUMP_JUMP,
};

extern f32 g_unk0090d50c;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;
extern u32 g_unk00933128;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fe880(AIPACKET_s *packet, GameObject_s *object, i32 checks) {
    i32 index;
    GameObject_s *owner;
    u32 flags;
    i32 destination_index = 0;
    AIPATHNODE_s *source = 0;
    AIPATHNODE_s *destination = 0;
    nuvec_s offset;
    AIPATHCNX_s *connection;
    f32 distance;
    f32 radius;
    i32 ready = 0;
    f32 jump_distance;
    GameObject_s *other;

    owner = object->objptr;
    if ((owner->flags1414 & 0x40000000) != 0) {
        return FUN_004fdcc0(packet, object, checks);
    }
    flags = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
    if (packet->path_info.flags & 1) {
        source = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
        destination_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
        destination = &packet->path_info.path->nodes[destination_index];
        distance = NuVecXZDistSqr(&object->position, &destination->position, &offset);
        if (!(distance < destination->radius_squared)) {
            if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x200) == 0 &&
                packet->inside_path_node != destination_index &&
                (packet->path_info.path->previous_inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                if (FUN_00447e80(owner, destination, 0, 0) != 0) {
                    return 1;
                }
                packet->path_update_flag = AIJUMP_APPROACH;
            } else if (packet->path_update_flag == AIJUMP_NONE) {
                distance = packet->path_info.dist * packet->path_info.connection->horizontal_distance;
                packet->path_update_flag = AIJUMP_APPROACH;
                if (packet->path_info.direction != 0) {
                    if (distance < source->radius) {
                        packet->path_update_flag = AIJUMP_NONE;
                    }
                } else if (distance > packet->path_info.connection->horizontal_distance - destination->radius) {
                    packet->path_update_flag = AIJUMP_NONE;
                }
            }
        } else {
            packet->path_update_flag = AIJUMP_NONE;
        }
    } else {
        packet->path_update_flag = AIJUMP_NONE;
    }
    if (packet->path_update_flag != AIJUMP_NONE) {
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &source->position, &offset);
        distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
        if (checks != 0 && (distance < ai_moveradius * ai_moveradius || owner->respawn_timer > g_unk0090d50c || owner->b9db == 0x44)) {
            ready = 1;
            packet->movement_destination = object->position;
        }
        packet->movement_stopping_distance = 0.0f;
        if (flags & 0x20) {
            jump_distance = g_unk0091aaa4[2];
        } else if (flags & 2) {
            jump_distance = g_unk0091aaa4[1];
        } else {
            jump_distance = g_unk0091aaa4[0];
        }
        if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x800) {
            packet->movement_event_flags |= 0x800000;
            packet->path_update_flag = AIJUMP_APPROACH;
        }
        switch (packet->path_update_flag) {
            case AIJUMP_APPROACH:
                if (ready != 0) {
                    u32 traversal = packet->path_info.connection->traversal_flags[packet->path_info.direction];
                    if ((traversal & 0x200) == 0 && packet->inside_path_node != destination_index &&
                        (packet->path_info.path->previous_inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                        if (FUN_00447e80(owner, destination, 0, 0) != 0) {
                            return 1;
                        }
                    } else if ((traversal & 0x800) == 0) {
                        if ((traversal & 0x400) != 0 || ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
                            NuSpecialCompare(&source->special_handle, &destination->special_handle) != 0) {
                            packet->path_update_flag = AIJUMP_TAKE_OFF;
                        } else {
                            packet->path_update_flag = AIJUMP_BACK_UP;
                        }
                    }
                }
                break;
            case AIJUMP_BACK_UP:
                if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x400) {
                    packet->path_update_flag = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&object->position, &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius > jump_distance) {
                        packet->path_update_flag = AIJUMP_RUN_UP;
                        if ((destination->runtime_flags & 2) == 0) {
                            owner->f1350 = distance;
                        } else {
                            owner->f1350 = 0.0f;
                        }
                    }
                }
                break;
            case AIJUMP_RUN_UP:
                if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x400) {
                    packet->path_update_flag = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&object->position, &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius < jump_distance) {
                        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0) {
                            owner->f1350 = 0.0f;
                        }
                        if (distance > owner->f1350) {
                            packet->path_update_flag = AIJUMP_TAKE_OFF;
                            owner->f1350 = 0.0f;
                        } else {
                            owner->f1350 = distance;
                        }
                    }
                }
                break;
            case AIJUMP_TAKE_OFF:
                if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x22) {
                    if (owner->f11c4 <= 0.0f) {
                        packet->path_update_flag = AIJUMP_JUMP;
                        owner->flags140c |= 0x4000;
                    }
                    break;
                }
                packet->path_update_flag = AIJUMP_JUMP;
                owner->flags140c &= ~0x4000;
            case AIJUMP_JUMP:
                if (FUN_00447e80(owner, destination, 0, 0) != 0) {
                    return 1;
                }
                connection = packet->path_info.connection;
                if ((connection->traversal_flags[packet->path_info.direction] & 0x200) == 0) {
                    other = Obj;
                    for (index = 0; index < HIGHGAMEOBJECT; ++index, other++) {
                        if ((other->flags1fc & 1) == 0 || other == owner || (other->flags1fc & 0x1000) == 0 || other->b257 != 0) {
                            continue;
                        }
                        if (other != player && other->path_connection == connection && other->u418 == 0 &&
                            other->path_update_flag < packet->path_update_flag) {
                            continue;
                        }
                        if (owner->collision_min.y > destination->position.y + 0.5 * ai_moveradius) {
                            if (other->collision_min.y > destination->position.y + 0.5 * ai_moveradius) {
                                continue;
                            }
                        } else if (destination->position.y - 0.5 * ai_moveradius > owner->collision_min.y &&
                                   destination->position.y - 0.5 * ai_moveradius > other->collision_min.y) {
                            continue;
                        }
                        radius = other->mover_height + other->mover_height + packet->mover_height;
                        offset.x = other->position.x - destination->position.x;
                        if (!(offset.x < radius && offset.x > -radius)) {
                            continue;
                        }
                        offset.z = other->position.z - destination->position.z;
                        if (!(offset.z < radius && offset.x > -radius) || !(other->collision_max.y >= destination->position.y) ||
                            !(other->collision_min.y <= destination->position.y + owner->scaled_height)) {
                            continue;
                        }
                        distance = offset.x * offset.x + offset.z * offset.z;
                        if (!(distance < radius * radius)) {
                            continue;
                        }
                        packet->path_update_flag = AIJUMP_APPROACH;
                        object->collision_priority |= 0x2000;
                        return 1;
                    }
                }
                SetSpecialMove(owner, destination, 0, 1);
                owner->p112c->buttons_pressed |= g_unk00933128;
                break;
        }
        object->collision_priority |= 0x2000;
        return 1;
    }
    return 0;
}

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

struct Unk6e6060Tex;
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
struct TERRAIN_SET;
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node);
extern "C" TERRAIN_SET *CurTerr;

struct TERRPLATFORM_004fd0c0 { // size 0x6c
    u8 pad0[0x4a];
    i16 instance; // 0x4a
    u8 pad4c[0x6c - 0x4c];
};

struct TERRAIN_SET {
    u8 pad0[0x68];
    TERRPLATFORM_004fd0c0 *platforms; // 0x68
};

struct APIOBJECT_004fd0c0 {
    u8 pad0[0x1d8];
    f32 respawn_timer; // 0x1d8
};

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fd0c0(AISYS_s *system, AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    u32 capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    nuvec_s *look = &owner->v153c;
    i32 skip_inside;

    NuVecSub(look, &destination->position,
             &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position);
    NuVecNorm(look, look);
    NuVecAdd(look, look, &destination->position);
    packet->look_target = look;
    AIPATHNODE_s *node = (AIPATHNODE_s *)owner->u418;
    if (node->has_special != 0 && (node->runtime_flags & 2) != 0) {
        AIPATH_s *path = owner->path;
        skip_inside = 1;
        if (path != NULL) {
            i32 index = node - path->nodes;
            if ((path->updated_node_bits[index / 8] & (1 << (index % 8))) == 0) {
                AIPathNodeUpdatePos(system, owner->path, (AIPATHNODE_s *)owner->u418);
            }
        }
        if (owner->b24d != 0 && owner->supporting_platform_id != -1 && CurTerr != NULL &&
            NuSpecialGetInstanceix(&((AIPATHNODE_s *)owner->u418)->special_handle) ==
                CurTerr->platforms[owner->supporting_platform_id].instance) {
            skip_inside = 0;
        }
    } else {
        skip_inside = 0;
    }
    if (((APIOBJECT_004fd0c0 *)object)->respawn_timer > 2.0f ||
        (skip_inside == 0 && owner->s3b4 == (AIPATHNODE_s *)owner->u418 - owner->path->nodes)) {
        ClearSpecialMove(owner);
    } else if (owner->b9db != 0 && (owner->position.y < ((AIPATHNODE_s *)owner->u418)->min_height ||
                                    (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80000000) != 0 ||
                                    ((capabilities & 0x40) != 0 && owner->b24d != 0))) {
        ClearSpecialMove(owner);
    }
    if (owner->u418 != 0) {
        if ((capabilities & 0x40) == 0) {
            if ((capabilities & 4) != 0) {
                if (packet->pos14c.y >= destination->min_height) {
                    ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_JUMP;
                    if (owner->b131c == 0 || owner->b131c == 3) {
                        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                    }
                }
            } else if ((owner->flags140c & 0x4000) != 0 && owner->velocity.y < 0.0f) {
                ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                owner->flags140c &= ~0x4000;
            }
        }
        owner->movement_destination = ((AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x4000;
        return 1;
    }
    return 0;
}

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

struct TEXTENTRY;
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
