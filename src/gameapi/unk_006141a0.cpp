// gameapi/unk_006141a0.cpp: ported from lb1.

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nucore/nustring.h"

i32 LightingSetAmbientLight(NUVEC *ambient);

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
static i32 LightingSetAmbientLight(NUVEC *ambient);

// Keeps that copy alive until a real caller keeps the call.
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

struct Unk_00612d70Obj {
    char pad0[6];
    char on;
    char pad1[0x12e8 - 7];
    i32 v;
    void Activate(i32 value);
};

struct LightVec4 {
    void NormaliseXYZ();
    f32 x, y, z, w;

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }
};

struct Light612b70 {
    char pad0[0x10];
    LightVec4 light_position;   // 0x10
    LightVec4 light_direction4; // 0x20
    char pad30[0xe0 - 0x30];
    NUMTX view; // 0xe0
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target, NUVEC *up);

void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source);

struct Unk00612c10Light {
    i32 parameter_4; // 0x00
    u8 pad4[0x120 - 4];
    f32 projection[16]; // 0x120
    void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane);
};

struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
};

void FUN_00612e00(void *a, f32 b);

void SetLights_Specular_RTLDATA(void *a, f32 b);

extern void FUN_005825b0(void *a);

void FUN_00612e00(void *a, f32 b);

void SetLights_Specular_RTLDATA(void *a, f32 b);

void NuLightSpotFadeSet(u32 fade);
extern i32 g_shadowMethod;
extern u8 g_shadowsEnabled;
struct nulight_s;
static nulight_s *PCShadowCurrentLight = 0;

void NuSpecialAddShadowLight(nulight_s *light);

struct ShadowLightView {
    char pad0[4];
    char flag;
};

struct ShadowModeView {
    char pad0[0xd4];
    int mode;
};

struct ShadowObjView {
    char pad0[0x12c];
    ShadowModeView *info;
};

struct Unk614530Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x7fc - 0x200];
    nuvec_s pos;
    f32 f808;
};

void FUN_005825b0(char *obj);

struct PcShadowLightView {
    i32 f0;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[0x119];
    f32 mtx[16];
};

extern "C" PcShadowLightView *FUN_0070af70(void);

extern "C" void NuDynamicLightSetParameterf(void *light, i32 idx, f32 v);

struct LgoWorld140 {
    char pad0[0x20c];
    void *f20c;
};

struct WorldView140 {
    u8 pad0[0x140 - 0x0];
    LgoWorld140 *p140;
    u8 pad144[0x5304 - 0x144];
    f32 amb[3];
    f32 scale;
};

struct Unk63f0f0Block {
    i32 active;
    f32 f1;
    f32 f2;
    f32 f3;
    u32 f4;
    u32 f5;
};

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

extern "C" f32 NuCameraFOVToFocalLen(f32 x);

extern "C" f32 NuCameraCalcAperture(f32 focal, f32 root);

extern "C" numtx_s *NuCameraGetMtx(void);

extern "C" void NuVecInvMtxTransformVU0(nuvec_s *out, nuvec_s *v, numtx_s *m);

void Unk_006ec390(Unk63f0f0Block *src);
extern "C" i32 CutStopInfo;
extern u32 g_unk009385c8;
extern "C" u8 CutSceneCameraCTRL;
extern u8 g_unk00ad84a6;
extern i32 g_unk00ad84a8;
extern "C" i32 editor_active;
extern i32 g_unk00ad1730;
extern f32 g_unk00ad173c;
extern f32 g_unk00ac1580;
extern "C" i32 MiniCutCam;
extern f32 g_unk029f39c0;
extern f32 g_unk009385c4;
extern f32 g_unk009385c0;
extern f32 g_unk00ad84b8;
extern f32 g_unk00ad84ac;
extern f32 g_unk00ad84b0;
extern nuvec_s g_unk00ad8460;
static const f32 g_unklb1x0086e14c = 22.0f;
extern f32 g_unklb1x008515b0;

void FUN_006141a0(void) {
    Unk63f0f0Block blk;
    nuvec_s pos;
    f32 target;
    blk.active = 0;
    if (CutStopInfo != 0) {
        blk.f4 = g_unk009385c8;
    } else {
        blk.f4 = 1;
    }
    blk.f5 = (CutStopInfo == 0);
    if (CutSceneCameraCTRL == 0 && g_unk00ad84a8 <= 0) {
        if (Players_AveragePos(&pos, 0) != 0 || editor_active != 0) {
            if (g_unk00ad1730 != 0) {
                g_unk00ad173c = g_unk00ac1580;
                g_unk00ad1730 = 0;
            }
            target = MiniCutCam != 0 ? 23.0f : g_unk00ac1580;
            g_unk00ad173c = (target - g_unk00ad173c) * 0.00390625 + g_unk00ad173c;
            if (g_unk00ad173c > 0.0f && g_unk00ad173c < g_unklb1x0086e14c) {
                blk.f3 = NuVecDist((nuvec_s *)((char *)g_unk00933024 + 0x11c), &pos, 0);
                blk.f2 = NuCameraFOVToFocalLen(g_unk029f39c0);
                blk.f1 = NuCameraCalcAperture(blk.f2, g_unk00ad173c);
                blk.f2 = g_unk009385c4 * blk.f2;
                blk.active = 1;
                blk.f1 = g_unk009385c0 * blk.f1;
            }
        }
    } else {
        g_unk00ad84a8 -= 1;
        if (!(g_unk00ad84b8 > 1.0f)) {
            return;
        }
        if (!(g_unklb1x008515b0 > g_unk00ad84b8)) {
            return;
        }
        blk.f2 = g_unk00ad84ac;
        if (g_unk00ad84a6 != 0) {
            NuVecInvMtxTransformVU0(&pos, &g_unk00ad8460, NuCameraGetMtx());
            blk.f3 = pos.z;
        } else {
            blk.f3 = g_unk00ad84b0 * 10.0;
        }
        if (blk.f3 > 0.0f) {
            blk.f1 = NuCameraCalcAperture(blk.f2, g_unk00ad84b8);
            blk.active = 1;
        }
    }
    if (blk.active != 0) {
        Unk_006ec390(&blk);
    }
}

void FUN_006143f0(void) {
    PcShadowLightView *l = FUN_0070af70();
    *(PcShadowLightView **)&PCShadowCurrentLight = l;
    l->b5 = 0;
    ((PcShadowLightView *)PCShadowCurrentLight)->b6 = 1;
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 0, 0.85f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 1, 3.5f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 2, 0.4f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 3, 0.2f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xe, 0.0001f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xb, 0.0001f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x12, 0.0001f);
    NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x10, 0.0001f);
    PcShadowLightView *p = (PcShadowLightView *)PCShadowCurrentLight;
    p->f0 = 0;
    NuMtxSetOrthoBlend((numtx_s *)p->mtx, -60.0f, 60.0f, -60.0f, 60.0f, 0.0f, 300.0f);
}

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowWorld_s {
    u8 pad0[0x12c - 0x0];
    ShadowLevel_s *current_level; // 0x12c
    ShadowArea_s *area;           // 0x130
    u8 pad134[0x5214 - 0x134];
    ShadowEditor_s *shadow_editor; // 0x5214
};

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk612c60Obj *)PCShadowCurrentLight)

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

extern "C" void *Player[];

extern "C" nuvec_s APIObjectZeroMomentumPC;

// from lb1 gameapi/lighting_unk.cpp
static i32 FUN_00614530(nuvec_s *out, f32 *min_val) {
    *out = APIObjectZeroMomentumPC;
    *min_val = -1.0f;
    i32 n = 0;
    for (void **pp = Player; (i32)pp < (i32)(Player + 2); pp++) {
        if (*pp != 0 && (((Unk614530Player *)*pp)->flags & 0x80) != 0) {
            NuVecAdd(out, out, &((Unk614530Player *)*pp)->pos);
            f32 v = (*min_val > ((Unk614530Player *)*pp)->f808) ? *min_val : ((Unk614530Player *)*pp)->f808;
            n++;
            *min_val = v;
        }
    }
    if (n > 0) {
        NuVecScale(out, out, 1.0f / (f32)n);
    }
    return n;
}

i32 Unk_InlineUser_00614530(nuvec_s *out, f32 *min_val) {
    return FUN_00614530(out, min_val);
}

void ShadowLightSetFlag(ShadowObjView *obj) {
    switch (obj->info->mode) {
        case 0: {
            ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
            if (l != NULL) {
                l->flag = 1;
            }
            break;
        }
        case 2: {
            ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
            if (l != NULL) {
                l->flag = 0;
            }
            break;
        }
    }
}

struct Shadow711220View {
    void FUN_00711220(void *p);
};

int NuSpecialSetClipping(int enabled, int state);

void NuSpecialClearShadowLights(void);

void NuSpecialClearShadowClipTestResults(void);

extern "C" i32 NuRndrBeginScene(i32 flags);

extern "C" void NuRndrEndScene(void);

void FUN_00614630(i32 unused) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 2 && PCShadowCurrentLight != NULL &&
        ((ShadowLightView *)PCShadowCurrentLight)->flag != 0) {
        int old = NuSpecialSetClipping(1, 1);
        NuSpecialClearShadowLights();
        NuSpecialAddShadowLight(PCShadowCurrentLight);
        NuSpecialClearShadowClipTestResults();
        NuRndrBeginScene(1);
        ((Unk_00612d70Obj *)PCShadowCurrentLight)->Activate(0);
        if (((WorldView140 *)WORLD)->p140 != NULL) {
            ((Shadow711220View *)PCShadowCurrentLight)->FUN_00711220(((WorldView140 *)WORLD)->p140);
        }
        NuSpecialSetClipping(0, old);
        NuRndrEndScene();
        NuSpecialClearShadowLights();
    }
}

// from saga legoapi/render/light/lighting.cpp
extern "C" void EnableShadowMapRendering(i32) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 2) {
        NuSpecialAddShadowLight(PCShadowCurrentLight);
    }
}

// from saga-pc legoapi/lighting.cpp
extern "C" void ResetShadowMapRendering(void) {
    NuSpecialClearShadowLights();
}

// from saga-pc legoapi/lighting.cpp
extern "C" void SetSpotLightMode(void) {
    NuLightSpotFadeSet(0x80808080);
}

void ResetShadowMapRenderingFn(void) {
    NuSpecialClearShadowLights();
}

void EnableShadowMapRenderingFn(void) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 2) {
        NuSpecialAddShadowLight(PCShadowCurrentLight);
    }
}

// Keeps Unk_00618d50 alive and static until its caller is in this file.
// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
    u32 pad0[0x58 / 4];
    nuvec_s pos; // 0x58
    u32 pad64[(0xa0 - 0x64) / 4];
    u32 flags; // 0xa0
    u32 pada4[(0x10c - 0xa4) / 4];
    u16 pad10c;
    i16 platform; // 0x10e
    u32 pad110[(0x120 - 0x110) / 4];
    u16 pad120;
    u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

extern "C" f32 LightLerp(f32 *from, f32 *to, f32 *t) {
    return (*to - *from) * *t + *from;
}

extern NUVEC g_unk029f265c;
extern i32 g_unk029f2668;
extern NUVEC4 g_unklb1x029f0bec;
extern i32 g_unk029f267c;
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// from lb1 gameapi/lighting_unk.cpp
static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        g_unk029f265c = *direction;
        g_unk029f2668 = 0;
    } else {
        g_unk029f2668 = 1;
    }
    if (intensity != NULL) {
        g_unklb1x029f0bec = *intensity;
        g_unk029f267c = 1;
    } else {
        g_unk029f267c = 0;
    }
    return NuRndrSetSpecularLightPS(direction, intensity);
}

// from lb1 gameapi/lighting_unk.cpp
static void FUN_0063daa0(NUVEC *direction, NUVEC4 *intensity) {
    LightingSetSpecularLight(direction, intensity);
}

// from lb1 nu2api/numath/nuinline_fn_unk.h
static void NuVec4NormInline(f32 *out, f32 *v) {
    NuVecNorm((struct nuvec_s *)out, (struct nuvec_s *)v);
    out[3] = 1.0f;
}

struct RtlUpdView;
void FUN_00584610(struct RtlUpdView *view, f32 v);
extern f32 FRAMETIME;
struct LgoObj;
void LightGameObject(LgoObj *object, void *set);

struct LgoObj {
    u8 pad0[0x80 - 0x0];
    nuvec_s pos; // 0x80
    u8 pad8c[0x530 - 0x8c];
    char packet[0xb0];       // 0x530
    nuvec_s pk_intensity[3]; // 0x5e0
    nuvec_s pk_direction[3]; // 0x604
    nuvec_s pk_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s st_ambient;      // 0x81c
    nuvec_s st_intensity[3]; // 0x828
    nuvec_s st_direction[3]; // 0x84c
    u8 pad870[0x1374 - 0x870];
    u32 flags; // 0x1374
};

// from lb1 gameapi/lighting_unk.cpp
void FUN_00614770(void *set) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        FUN_0063daa0(0, 0);
        NuVec4NormInline(0, 0);
    }
    FUN_00584610((struct RtlUpdView *)set, FRAMETIME);
    GameObject_s *object = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
            object->flags1410 |= 0x200;
            LightGameObject((LgoObj *)object, set);
        }
    }
}

// from lb1 gameapi/lighting_unk.cpp
void CollectionConfigDiagnostic(void) {
}

// from lb1 gameapi/lighting_unk.cpp
void Unk_00614d70(void) {
}

struct CollectEntry_s {
    i16 id;
    char pad2[0x1c - 2];
};

extern "C" CollectEntry_s *g_unk00ad1744;

struct GCDataView_s {
    char pad0[0x13c];
    u32 f13c;
    char pad140[0x16a - 0x140];
    i16 s16a;
    char pad16c[0x1cc - 0x16c];
};
struct GAMECHARACTERDATA_s;
extern "C" GAMECHARACTERDATA_s *GCDataList;

i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);

NUFPAR *NuFParCreate(char *filename);

struct CollectCfg_s {
    i16 id;        // 0x00
    u8 type;       // 0x02
    u8 area_index; // 0x03
    i32 price;     // 0x04
    u8 flags;      // 0x08, bit0 debug, bit1 buy, bit2 counts
    u8 pad9;
    u16 gold_bricks;     // 0x0a
    char cheat_code[16]; // 0x0c
};

extern CollectEntry_s *g_unk00ad0bf4;
extern i32 g_unk00ad0bf0;
extern i32 g_unk00ad0bf8;
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 CharIDFromName(char *name);
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
i32 NuFParGetInt(NUFPAR *parser);
extern "C" int abs(int);
void NuFParDestroy(NUFPAR *parser);
