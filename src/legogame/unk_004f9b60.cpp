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
void LoadPermData(u32 *p, i32 end);

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct CD3DCoreGrab;

struct PC_DEVICE_BACKEND {
    f32 GetActiveAspect();
};

extern "C" PC_DEVICE_BACKEND PCDeviceBackend;

extern void *g_unk009c4ae4;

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

extern void *g_unk009c4ae4;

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

extern char g_unk0091a898[9];
extern void *g_unk009c4aec;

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
i32 NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end);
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

extern "C" i32 FadeMtl;

void FUN_004fb660(i32 unused, i32 unused2, f32 v) {
    u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
    NuRndrRect2di(0, 0, 0x2800, 0xe20, c, FadeMtl);
}

extern f32 g_unk0091a968;
extern f32 g_unk0091a96c;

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
