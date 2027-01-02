// gameapi/lighting_unk.cpp: ported from lb1.

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/nucamera.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00938490 = 1.0f;
f32 g_unk00938494 = 1.0f;
NUVEC PanelLightingColours[3] = {{1.0f, 0.5f, 0.5f}, {0.5f, 1.0f, 0.5f}, {0.5f, 0.5f, 1.0f}};
NUVEC g_unk009384bc = {-1.0f};
NUVEC g_unk009384c8 = {0.0f, 1.0f, 1.0f};
NUVEC g_unk009384d4 = {0.0f, 0.0f, -1.0f};
NUVEC PanelLightingAmbient = {1.0f, 1.0f, 1.0f};
f32 g_unk009384ec = 2.0f;
f32 g_unk009384f0 = 2.0f;
f32 g_unk009384f4 = 2.0f;
i32 g_unk009384f8 = 1;
NUVEC g_unk009384fc = {0.5f, 1.0f, -1.0f};
i32 g_unk00938508 = 45;
i32 g_unk0093850c = -135;
f32 g_unk00938510 = 1.0f;
f32 g_unk00938514 = 1.0f;
f32 g_unk00938518 = 1.0f;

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
extern "C" PC_GLOBAL_LIGHTING_STATE PCGlobalLightingState;

static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return NuRndrSetAmbientLightPS(ambient);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_006128c0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_00612960(i32 angle) {
    return NuCosApprox(angle);
}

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

static void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target, NUVEC *up) {
    NuMtxLookAtD3D(view, eye, target, up);
}

static void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source) {
    NuVecNorm((nuvec_s *)&destination, (nuvec_s *)&source);
    destination.w = 1.0f;
}

// from saga-pc legoapi/lighting.cpp
void LightVec4::NormaliseXYZ() {
    NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
    w = 1.0f;
}

struct Unk_00612b50_s {
    u8 unk_00[0x460];
    u8 value; // 0x460
    u8 Get();
};

u8 Unk_00612b50_s::Get() {
    return value;
}

struct Unk_00612b60_s {
    u8 unk_00[0x6];
    u8 value; // 0x6
    void Set(u8 v);
};

void Unk_00612b60_s::Set(u8 v) {
    value = v;
}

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

void Unk00612c10Light::SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane) {
    parameter_4 = 0;
    NuMtxSetOrthoBlend((numtx_s *)projection, left, right, bottom, top, near_plane, far_plane);
}

struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
};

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

void Unk_00612d70Obj::Activate(i32 value) {
    if (on) {
        nuspecial_shadow_manager.AddUnk006e1e20(this);
        v = value;
        g_ShadowDirty = 1;
    }
}

void Unk_00612da0(void) {
}

// from saga-pc legoapi/lighting.cpp
void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2, NUVEC *ambient) {
    ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2, colour2);
    LightingSetAmbientLight(ambient);
}

extern "C" NUVEC APIObjectZeroMomentumPC;
extern NUVEC LightingUnitDirection;

extern void rtlResetEx(void *a, i32 b);

extern void rtlApplySetScale(void *a, void *b, void *c, i32 d, i32 e, f32 f, i32 g);

void FUN_00612e00(void *a, f32 b);

void SetLights_Specular_RTLDATA(void *a, f32 b);

struct Unk63de30Buf {
    int d[0xbb];
};

extern void FUN_005825b0(void *a);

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

f32 rtlSpecularValue(char *p);
extern u8 LevelLightingData[0x2ec];

struct LvlAmbient4 {
    f32 x, y, z, w;
};

extern NUCAMERA global_camera;
void Unk_00582d30(char *p, f32 v);
void FUN_00612e00(void *a, f32 b);
void FUN_00582660(char *obj);
i32 NuRndrSetAmbientLightSpecular(const nuvec4_s *colour);

// from lb1 gameapi/lighting_unk.cpp
void SetLevelLights(void *set, f32 scale) {
    f32 old_specular = rtlSpecularValue(((char *)LevelLightingData));
    LvlAmbient4 ambient;
    rtlResetEx((char *)(((char *)LevelLightingData)), 1);
    ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(set, ((char *)LevelLightingData),
                                                                             (NUVEC *)&global_camera.mtx.m30, 0, 0x10, 1.0f, 2);
    SetLights_Specular_RTLDATA(((char *)LevelLightingData), scale);
    ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(set, ((char *)LevelLightingData),
                                                                             (NUVEC *)&global_camera.mtx.m30, 0, 0x10, 1.0f, 0);
    if (rtlSpecularValue(((char *)LevelLightingData)) == 0.0f) {
        Unk_00582d30(((char *)LevelLightingData), old_specular);
    }
    FUN_00612e00(((char *)LevelLightingData), scale);
    FUN_00582660(((char *)LevelLightingData));
    ambient.x = ((f32 *)&LevelLightingData[0xf8])[0];
    ambient.y = ((f32 *)&LevelLightingData[0xf8])[1];
    ambient.z = ((f32 *)&LevelLightingData[0xf8])[2];
    ambient.w = 128.0f;
    NuRndrSetAmbientLightSpecular((const nuvec4_s *)&ambient);
}

extern NUVEC g_unk029f265c;
extern i32 g_unk029f2668;
extern NUVEC4 g_unk029f266c;
extern i32 g_unk029f267c;

extern "C" i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

static inline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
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

static __forceinline void PanelLightScale(NUVEC *out, const NUVEC *in, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

// from saga-pc legoapi/lighting.cpp SetPanelLights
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

void FUN_00613220(void *c, void *b, void *a) {
    rtlResetEx(b, 1);
    if (c != NULL) {
        rtlApplySetScale(a, b, c, 0, -1, 1.0f, 0);
    }
}

const char *rtlGetEnvPath(void) {
    return g_str0081e3b1;
}

char *rtlGetEnvSceneName(void) {
    return WORLD->config_file;
}

// from lb1 gameapi/lighting_unk.cpp
void *FUN_00613280(void) {
    return WORLD->rtl_set;
}

// from saga-pc legoapi/lighting.cpp
void SetZeroLights(void) {
    NUVEC black = {0, 0, 0};
    ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection, &black, &LightingUnitDirection, &black);
    LightingSetAmbientLight(&APIObjectZeroMomentumPC);
}
struct nulight_s;
static nulight_s *PCShadowCurrentLight = 0;

extern i32 SetUnk00932350(i32 value);

void FUN_005825b0(char *obj);

struct Unk2ec {
    int d[0xbb];
};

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
