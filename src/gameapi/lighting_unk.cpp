// gameapi/lighting_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
    NUVEC ambient;                        // 0x00
    NUVEC direction[3];                   // 0x0c
    NUVEC intensity[3];                   // 0x30
    NUVEC specular_direction;             // 0x54
    i32 specular_direction_missing;       // 0x60
    NUVEC4 specular_intensity;            // 0x64
    i32 specular_intensity_present;       // 0x74
} PC_GLOBAL_LIGHTING_STATE;

i32 NuRndrSetDirectionalLightsPS(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);

i32 NuRndrSetAmbientLightPS(const NUVEC *colour);
// GLOBAL: LEGOINDY 0x029f25c0
extern PC_GLOBAL_LIGHTING_STATE PCGlobalLightingState;

// FUNCTION: LEGOINDY 0x00612a30
static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return NuRndrSetAmbientLightPS(ambient);
}

// FUNCTION: LEGOINDY 0x00612970
static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0, NUVEC *direction1, NUVEC *colour1, NUVEC *direction2, NUVEC *colour2) {
    PCGlobalLightingState.direction[0] = *direction0;
    PCGlobalLightingState.direction[1] = *direction1;
    PCGlobalLightingState.direction[2] = *direction2;
    PCGlobalLightingState.intensity[0] = *colour0;
    PCGlobalLightingState.intensity[1] = *colour1;
    PCGlobalLightingState.intensity[2] = *colour2;
    NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1, direction2, colour2);
}

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
static i32 LightingSetAmbientLight(NUVEC *ambient);

// Keeps that copy alive until a real caller keeps the call.
#pragma inline_depth(0)
#pragma inline_depth()
// GLOBAL: LEGOINDY 0x029e72a0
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

// FUNCTION: LEGOINDY 0x006128a0
static void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target, NUVEC *up) {
    NuMtxLookAtD3D(view, eye, target, up);
}

// FUNCTION: LEGOINDY 0x00612b10
static void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source) {
    NuVecNorm((nuvec_s *)&destination, (nuvec_s *)&source);
    destination.w = 1.0f;
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOINDY 0x00612b30
void LightVec4::NormaliseXYZ() {
    NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
    w = 1.0f;
}

// FUNCTION: LEGOINDY 0x00612b70
void Light612b70::SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up) {
    light_direction4.SetXYZW(target->x - eye->x, target->y - eye->y, target->z - eye->z, 0.0f);
    NormaliseLightVec4(light_direction4, light_direction4);
    light_position.SetXYZW(eye->x, eye->y, eye->z, 1.0f);
    light_position.w = 1.0f;
    LightingLookAtD3D(&view, eye, target, up);
}

struct Unk00612c10Light {
    i32 parameter_4; // 0x00
    u8 pad4[0x120 - 4];
    f32 projection[16]; // 0x120
    void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane);
};

// FUNCTION: LEGOINDY 0x00612c10
void Unk00612c10Light::SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane) {
    parameter_4 = 0;
    NuMtxSetOrthoBlend((numtx_s *)projection, left, right, bottom, top, near_plane, far_plane);
}

struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
};

// FUNCTION: LEGOINDY 0x00612c60
void Unk612c60Obj::SetParam(i32 id, f32 v) {
    char *p = (char *)this;
    switch (id) {
        case 0:
            *(f32 *)(p + 0x160) = v;
            break;
        case 1:
            *(f32 *)(p + 0x164) = v;
            break;
        case 2:
            *(f32 *)(p + 0x168) = v;
            break;
        case 3:
            *(f32 *)(p + 0x16c) = v;
            break;
        case 6:
        case 7:
            *(f32 *)(p + 0x250) = v;
            break;
        case 8:
            *(f32 *)(p + 0x520) = v;
            break;
        case 9:
        case 10:
        case 11:
            *(f32 *)(p + 0x244) = v;
            break;
        case 15:
        case 16:
            *(f32 *)(p + 0x514) = v;
            break;
        case 12:
        case 13:
        case 14:
            *(f32 *)(p + 0x240) = v;
            break;
        case 17:
        case 18:
            *(f32 *)(p + 0x510) = v;
            break;
        case 19:
            *(f32 *)(p + 0x170) = v;
            break;
        case 20:
            *(f32 *)(p + 0x174) = v;
            break;
    }
}

// FUNCTION: LEGOINDY 0x00612d70
void Unk_00612d70Obj::Activate(i32 value) {
    if (on) {
        nuspecial_shadow_manager.AddUnk006e1e20(this);
        v = value;
        g_unk029f27e8 = 1;
    }
}

// FUNCTION: LEGOINDY 0x00612da0
void Unk_00612da0(void) {
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOINDY 0x00612db0
void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2, NUVEC *ambient) {
    ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2, colour2);
    LightingSetAmbientLight(ambient);
}

// GLOBAL: LEGOINDY 0x00ad5840
extern NUVEC APIObjectZeroMomentumPC;
// GLOBAL: LEGOINDY 0x0093b798
extern NUVEC LightingUnitDirection;

extern void rtlResetEx(void *a, i32 b);

extern void rtlApplySetScale(void *a, void *b, void *c, i32 d, i32 e, f32 f, i32 g);

void FUN_00612e00(void *a, f32 b);

void SetLights_Specular_RTLDATA(void *a, f32 b);

struct LvlAmbient4 {
    f32 x, y, z, w;
};

struct Unk63de30Buf {
    int d[0xbb];
};

extern void FUN_005825b0(void *a);

// FUNCTION: LEGOINDY 0x00612e00
void FUN_00612e00(void *a, f32 b) {
    Unk63de30Buf local = *(Unk63de30Buf *)a;
    f32 *p = (f32 *)&local;
    p[0x2c] *= b;
    p[0x2d] *= b;
    p[0x2e] *= b;
    p[0x2f] *= b;
    p[0x30] *= b;
    p[0x31] *= b;
    p[0x32] *= b;
    p[0x33] *= b;
    p[0x34] *= b;
    p[0x3e] *= b;
    p[0x3f] *= b;
    p[0x40] *= b;
    FUN_005825b0(&local);
}

extern void FUN_00582620(void *a);

// FUNCTION: LEGOINDY 0x00612f00
void SetLights_Specular_RTLDATA(void *a, f32 b) {
    Unk63de30Buf local = *(Unk63de30Buf *)a;
    f32 *p = (f32 *)&local;
    p[0x2c] *= b;
    p[0x2d] *= b;
    p[0x2e] *= b;
    p[0x2f] *= b;
    p[0x30] *= b;
    p[0x31] *= b;
    p[0x32] *= b;
    p[0x33] *= b;
    p[0x34] *= b;
    p[0x3e] *= b;
    p[0x3f] *= b;
    p[0x40] *= b;
    FUN_00582620(&local);
}

// GLOBAL: LEGOINDY 0x00938498
extern NUVEC PanelLightingColours[3];
// GLOBAL: LEGOINDY 0x009384bc
extern NUVEC g_unk009384bc;
// GLOBAL: LEGOINDY 0x009384c8
extern NUVEC g_unk009384c8;
// GLOBAL: LEGOINDY 0x009384d4
extern NUVEC g_unk009384d4;
// GLOBAL: LEGOINDY 0x009384e0
extern NUVEC PanelLightingAmbient;
// GLOBAL: LEGOINDY 0x009384fc
extern NUVEC g_unk009384fc;
// GLOBAL: LEGOINDY 0x029f265c
extern NUVEC g_unk029f265c;
// GLOBAL: LEGOINDY 0x029f2668
extern i32 g_unk029f2668;
extern NUVEC4 g_unk029f266c;
// GLOBAL: LEGOINDY 0x029f267c
extern i32 g_unk029f267c;

i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// FUNCTION: LEGOINDY 0x00612a60
static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        g_unk029f265c = *direction;
        g_unk029f2668 = 0;
    } else {
        g_unk029f2668 = 1;
    }
    if (intensity != NULL) {
        g_unk029f266c = *intensity;
        g_unk029f267c = 1;
    } else {
        g_unk029f267c = 0;
    }
    return NuRndrSetSpecularLightPS(direction, intensity);
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void PanelLightScale(NUVEC *out, const NUVEC *in, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

// from saga-pc legoapi/lighting.cpp SetPanelLights
// FUNCTION: LEGOINDY 0x00613100
void FUN_00613100(f32 intensity) {
    NUVEC colours[3];
    NUVEC ambient;
    NUVEC *selected_colours;
    NUVEC *selected_ambient;
    intensity *= 0.5;
    if (intensity != 1.0f) {
        i32 i = 0;
        do {
            PanelLightScale(&colours[i], &PanelLightingColours[i], intensity);
            i++;
        } while (i < 3);
        PanelLightScale(&ambient, &PanelLightingAmbient, intensity);
        selected_colours = colours;
        selected_ambient = &ambient;
    } else {
        selected_colours = PanelLightingColours;
        selected_ambient = &PanelLightingAmbient;
    }
    ZeroLightSetupPrivate(&g_unk009384bc, &selected_colours[0], &g_unk009384c8, &selected_colours[1], &g_unk009384d4, &selected_colours[2]);
    LightingSetAmbientLight(selected_ambient);
    LightingSetSpecularLight(&g_unk009384fc, NULL);
}

// FUNCTION: LEGOINDY 0x00613220
void FUN_00613220(void *c, void *b, void *a) {
    rtlResetEx(b, 1);
    if (c != NULL) {
        rtlApplySetScale(a, b, c, 0, -1, 1.0f, 0);
    }
}

// GLOBAL: LEGOINDY 0x0081e3b1
extern const char g_str0081e3b1[];

// FUNCTION: LEGOINDY 0x00613260
const char *rtlGetEnvPath(void) {
    return g_str0081e3b1;
}

// FUNCTION: LEGOINDY 0x00613270
char *rtlGetEnvSceneName(void) {
    return WORLD->config_file;
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOINDY 0x00613290
void SetZeroLights(void) {
    NUVEC black = {0, 0, 0};
    ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection, &black, &LightingUnitDirection, &black);
    LightingSetAmbientLight(&APIObjectZeroMomentumPC);
}

void NuLightSpotFadeSet(u32 fade);
// GLOBAL: LEGOINDY 0x00920808
extern i32 g_shadowMethod;
// GLOBAL: LEGOINDY 0x00920810
extern u8 g_shadowsEnabled;
struct nulight_s;
// GLOBAL: LEGOINDY 0x00ad1734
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

extern i32 SetUnk00932350(i32 value);

void FUN_005825b0(char *obj);

struct Unk2ec {
    int d[0xbb];
};

// FUNCTION: LEGOINDY 0x006132f0
void FUN_006132f0(void *c, f32 f, void *a, void *buf) {
    Unk2ec local;
    if (buf == NULL) {
        buf = &local;
    }
    memset(buf, 0, 0x2ec);
    rtlResetEx(buf, 1);
    SetUnk00932350(0);
    rtlApplySetScale(a, buf, c, 0, -1, f, 0);
    SetUnk00932350(1);
    FUN_005825b0(buf);
}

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
    char pad0[0x140];
    LgoWorld140 *p140;
    char pad144[0x5380 - 0x144];
    f32 amb[3];
    f32 scale;
};

struct LgoObj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x530 - 0x8c];
    char packet[0xb0];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x1410 - 0x870];
    u32 flags;
};
struct WORLDINFO_s;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unklb1x_63e_9b0GameChar {
    char pad0[0x13c];
    u32 f13c;
    char pad140[4];
    u32 f144;
};

struct Unk63e9b0CharData {
    char pad0[0x24];
    Unklb1x_63e_9b0GameChar *game_character;
};

struct Unklb1x_63e_9b0Obj {
    char pad0[0x54];
    Unk63e9b0CharData *character_data;
    char pad58[0x1fc - 0x58];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    signed char f24c;
    char pad24d[0x257 - 0x24d];
    u8 dead;
    char pad258[0x5e0 - 0x258];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x120c - 0x870];
    f32 f120c;
    char pad1210[0x1260 - 0x1210];
    f32 f1260;
    char pad1264[0x1534 - 0x1264];
    f32 f1534;
    char pad1538[0x154c - 0x1538];
    f32 f154c;
    char pad1550[0x15c6 - 0x1550];
    u8 f15c6;
    signed char f15c7;
};

struct Unklb1x_63e_9b0Owner {
    Unklb1x_63e_9b0Obj *owner;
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

extern "C" f32 FUN_006ee8b0(f32 x);

extern "C" f32 NuCameraCalcAperture(f32 focal, f32 root);

numtx_s *NuCameraGetAxes2(void);

void NuVecInvMtxRotateTranslate_00669a00(nuvec_s *out, nuvec_s *v, numtx_s *m);

void Unk_006ec390(Unk63f0f0Block *src);
// GLOBAL: LEGOINDY 0x00ace880
extern i32 g_unk00ace880;
// GLOBAL: LEGOINDY 0x009385c8
extern u32 g_unk009385c8;
// GLOBAL: LEGOINDY 0x00ad84a5
extern u8 g_unk00ad84a5;
// GLOBAL: LEGOINDY 0x00ad84a6
extern u8 g_unk00ad84a6;
// GLOBAL: LEGOINDY 0x00ad84a8
extern i32 g_unk00ad84a8;
// GLOBAL: LEGOINDY 0x009c4170
extern i32 g_unk009c4170;
// GLOBAL: LEGOINDY 0x00ad1730
extern i32 g_unk00ad1730;
// GLOBAL: LEGOINDY 0x00ad173c
extern f32 g_unk00ad173c;
// GLOBAL: LEGOINDY 0x00ac1580
extern f32 g_unk00ac1580;
// GLOBAL: LEGOINDY 0x009955f8
extern i32 g_unk009955f8;
// GLOBAL: LEGOINDY 0x029f39c0
extern f32 g_unk029f39c0;
// GLOBAL: LEGOINDY 0x009385c4
extern f32 g_unk009385c4;
// GLOBAL: LEGOINDY 0x009385c0
extern f32 g_unk009385c0;
// GLOBAL: LEGOINDY 0x00ad84b8
extern f32 g_unk00ad84b8;
// GLOBAL: LEGOINDY 0x00ad84ac
extern f32 g_unk00ad84ac;
// GLOBAL: LEGOINDY 0x00ad84b0
extern f32 g_unk00ad84b0;
// GLOBAL: LEGOINDY 0x00ad8460
extern nuvec_s g_unk00ad8460;
// GLOBAL: LEGOINDY 0x00838750
static const f32 g_unklb1x0086e14c = 22.0f;
// GLOBAL: LEGOINDY 0x0082c1e8
extern f32 g_unklb1x008515b0;

// FUNCTION: LEGOINDY 0x006141a0
void FUN_006141a0(void) {
    Unk63f0f0Block blk;
    nuvec_s pos;
    f32 target;
    blk.active = 0;
    if (g_unk00ace880 != 0) {
        blk.f4 = g_unk009385c8;
    } else {
        blk.f4 = 1;
    }
    blk.f5 = (g_unk00ace880 == 0);
    if (g_unk00ad84a5 == 0 && g_unk00ad84a8 <= 0) {
        if (Players_AveragePos(&pos, 0) != 0 || g_unk009c4170 != 0) {
            if (g_unk00ad1730 != 0) {
                g_unk00ad173c = g_unk00ac1580;
                g_unk00ad1730 = 0;
            }
            target = g_unk009955f8 != 0 ? 23.0f : g_unk00ac1580;
            g_unk00ad173c = (target - g_unk00ad173c) * 0.00390625 + g_unk00ad173c;
            if (g_unk00ad173c > 0.0f && g_unk00ad173c < g_unklb1x0086e14c) {
                blk.f3 = NuVecDist((nuvec_s *)((char *)g_unk00933024 + 0x11c), &pos, 0);
                blk.f2 = FUN_006ee8b0(g_unk029f39c0);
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
            NuVecInvMtxRotateTranslate_00669a00(&pos, &g_unk00ad8460, (numtx_s *)NuCameraGetAxes2());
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

// FUNCTION: LEGOINDY 0x006143f0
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
    char pad0[0x12c];
    ShadowLevel_s *current_level; // 0x12c
    ShadowArea_s *area;           // 0x130
    char pad134[0x5284 - 0x134];
    ShadowEditor_s *shadow_editor; // 0x5284
};

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk612c60Obj *)PCShadowCurrentLight)

struct Unk70c9d0 {
    void FUN_0070c9d0(void *camera, f32 *splits, i32 count);
};

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

extern void *Player[];

extern nuvec_s nuvec_zero;

// from lb1 gameapi/lighting_unk.cpp
// FUNCTION: LEGOINDY 0x00614530
static i32 FUN_00614530(nuvec_s *out, f32 *min_val) {
    *out = nuvec_zero;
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

// FUNCTION: LEGOINDY 0x006145f0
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

i32 NuRndrBeginScene(i32 flags);

void NuRndrEndScene(void);

// FUNCTION: LEGOINDY 0x00614630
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
// FUNCTION: LEGOINDY 0x006146d0
void EnableShadowMapRendering(i32) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 2) {
        NuSpecialAddShadowLight(PCShadowCurrentLight);
    }
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOINDY 0x00614700
void ResetShadowMapRendering(void) {
    NuSpecialClearShadowLights();
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOINDY 0x00614710
extern "C" void SetSpotLightMode(void) {
    NuLightSpotFadeSet(0x80808080);
}

// FUNCTION: LEGOINDY 0x00614720
void ResetShadowMapRenderingFn(void) {
    NuSpecialClearShadowLights();
}

// FUNCTION: LEGOINDY 0x00614730
void EnableShadowMapRenderingFn(void) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 2) {
        NuSpecialAddShadowLight(PCShadowCurrentLight);
    }
}

// TCS layout, from saga-pc legoapi/menus/screens/store.h

struct LightView_lb1x0063fc00 {
    char pad0[0x59];
    u8 flags;
};

struct RtlWorldView {
    char pad0[0x2af4];
    char *entries;
};

struct Unk_lb1x0063fc20Vec {
    i32 x, y, z;
};

struct Unk_lb1x0063fc20Obj {
    char pad0[0x18];
    Unk_lb1x0063fc20Vec a;
    Unk_lb1x0063fc20Vec b;
};

struct Unk_lb1x0063fc80Set {
    Unk_lb1x0063fc20Vec v[8];
    char flags[4];
    char ids[4];
    i32 count;
};

struct Unk_lb1x0063fc80Owner {
    char pad0[0x2b00];
    Unk_lb1x0063fc80Set *set;
};

struct Unk_lb1x0063fc80Src {
    char pad0[0x18];
    Unk_lb1x0063fc20Vec a;
    Unk_lb1x0063fc20Vec b;
    char pad1[0x59 - 0x30];
    u8 f59;
};

struct Unk_lb1x0063fc50Obj {
    char pad0[0x104];
    variptr_u buf;     // 0x104
    variptr_u buf_end; // 0x108
    char pad1[0x2b00 - 0x10c];
    void *set; // 0x2b00
};

struct Unk63fd30Data {
    char pad0[0x68];
    i32 count;
};

struct Unklb1x_63f_d30Owner {
    char pad0[0x2b00];
    char *data;
};

struct SnakeSegment_s {
    NUVEC position;
    f32 ground_height; // 0x0c
    i32 yaw;           // 0x10
    i32 pitch;         // 0x14
};

struct SnakeBody_s {
    SnakeSegment_s segments[11];
    f32 scale;         // 0x108
    u16 segment_count; // 0x10c
    u16 flags;         // 0x10e
};

struct SnakeObject_s {
    u8 pad0[0x19c];
    NUVEC lower_position; // 0x19c
    u8 pad1a8[0x246 - 0x1a8];
    u16 movement_angle; // 0x246
    u8 pad248[0x530 - 0x248];
    u8 lighting_packet[0x152c - 0x530]; // 0x530
    f32 collision_scale;                // 0x152c
    u8 pad1530[0x15f0 - 0x1530];
    SnakeBody_s *snake_body; // 0x15f0
};

// Keeps Unk_00618d50 alive and static until its caller is in this file.
#pragma inline_depth(0)
#pragma inline_depth()

struct LightingWorld_s {
    char pad0[0x152c];
    f32 f152c;
    char pad1[0x15f0 - 0x1530];
    void *p15f0;
};
struct PART_s;

struct SnakeAddPart_s {
    NUMTX *matrix; // 0x00
    i32 pad04;
    NUVEC *velocity; // 0x08
    i32 pad0c[2];
    f32 start_radius; // 0x14
    f32 end_radius;   // 0x18
    f32 gravity;      // 0x1c
    i32 pad20;
    nuhspecial_s *special; // 0x24
    i32 pad28;
    u32 flags; // 0x2c
    i32 pad30[3];
    void (*impact_fn)(PART_s *); // 0x3c
    i32 pad40[4];
    void (*stop_fn)(PART_s *); // 0x50
    i32 pad54;
    void (*draw_fn)(PART_s *); // 0x58
    i32 pad5c[16];
    f32 time_step; // 0x9c
    i32 padA0;
    void *lighting_data; // 0xa4
    i32 padA8[12];
};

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

struct UnkWorldPage {
    char pad0[0x2adc];
    u8 page; // 0x2adc
};

struct UnkWorldPage2 {
    char pad0[0x2adc];
    u8 page;
    char pad1[7];
    i32 startPage;
};

struct Unk6425e0Cam {
    char pad0[0x110];
    f32 f110, f114, f118;
    u32 v[3];
};

struct Unk6425e0Fx {
    char pad0[8];
    i32 (*effects)[5];
};

struct Unk6318a0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk6318a0Obj {
    char pad0[0x12c];

    struct {
        char pad0[0x64];
        u32 flags;
    } *p12c;

    char pad1[8];
    Unk6318a0P138 *p138;
};

struct Unk61b610Gizmo {
    char pad0[0xa0];
    u32 f_a0;
};

struct Unk61b610Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x9bc - 0x200];
    Unk61b610Gizmo *gizmo;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
};

struct SCSlot {
    u8 used;
    u8 b1;
    u8 pad2[2];
    f32 f4;
    void *p[2];
    void *blowup;
    char pad14[0xc];
};

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

// FUNCTION: LEGOINDY 0x00614750
extern "C" f32 LightLerp(f32 *from, f32 *to, f32 *t) {
    return (*to - *from) * *t + *from;
}
