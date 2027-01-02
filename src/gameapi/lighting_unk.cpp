// gameapi/lighting_unk.cpp: ported from lb1.

#include <new>
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/timer_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00938484 = -0.5f;
f32 g_unk00938488 = -0.5f;
f32 g_unk0093848c = 0.5f;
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

extern "C" struct RTL_SET_s *rtlLoadSet(char *path, variptr_u *buffer, variptr_u buffer_end);
extern "C" struct BURN_SET_s *edrtlBurnoutLoad(char *filename, variptr_u *buffer, i32 unused_end);

extern "C" void LoadLights(WORLDINFO_s *world_ptr, char *path) {
    WORLDINFO_s *world = world_ptr;
    char filename[256];
    sprintf(filename, "%s.rtl", path);
    world->rtl_set = rtlLoadSet(filename, &world->buf104, world->bufEnd108);
    sprintf(filename, "%s.bur", path);
    world->burnset = edrtlBurnoutLoad(filename, &world->buf104, world->bufEnd108.addr);
}

struct LgoObj {
    u8 pad0[0x80];
    nuvec_s pos; // 0x80
    u8 pad8c[0x21c - 0x8c];
    f32 floor_height; // 0x21c
    u8 pad220[0x251 - 0x220];
    i8 surface; // 0x251
    u8 pad252[0x530 - 0x252];
    char packet[0xb0];       // 0x530
    nuvec_s pk_intensity[3]; // 0x5e0
    nuvec_s pk_direction[3]; // 0x604
    nuvec_s pk_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s st_ambient;      // 0x81c
    nuvec_s st_intensity[3]; // 0x828
    nuvec_s st_direction[3]; // 0x84c
    u8 pad870[0x11d4 - 0x870];
    f32 ground_fade; // 0x11d4
    u8 pad11d8[0x1224 - 0x11d8];
    f32 f1224; // 0x1224
    u8 pad1228[0x1264 - 0x1228];
    i32 dynamic_light_id;                    // 0x1264
    struct NuDynamicLight *dynamic_light[2]; // 0x1268
    u8 pad1270[0x1374 - 0x1270];
    u32 flags; // 0x1374
    u8 pad1378[0x1498 - 0x1378];
    f32 f1498; // 0x1498
    u8 pad149c[0x14b0 - 0x149c];
    f32 flicker_time; // 0x14b0
    u8 pad14b4[0x1522 - 0x14b4];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x15b0 - 0x1524];
};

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

struct Unk63e9b0Owner {
    GameObject_s *owner;
};

int rtlDynamicAlloc(void);
i32 rtlDynamicSetType(i32 id, i32 type);
i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C" void rtlDynamicFree(int id);

// from lb1 gameapi/lighting_unk.cpp
void InitGameObjectLights(void) {
    for (i32 i = 0; i < 64; ++i) {
        ((LgoObj *)Obj)[i].dynamic_light_id = -1;
        for (i32 j = 0; j < 2; j++) {
            ((LgoObj *)Obj)[i].dynamic_light[j] = 0;
        }
    }
    GameObject_s *object = (GameObject_s *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
            object->dynamic_light_id = rtlDynamicAlloc();
            if (object->dynamic_light_id != -1) {
                rtlDynamicSetType(object->dynamic_light_id, 2);
                rtlDynamicEnable(object->dynamic_light_id, 0);
            }
        }
    }
}

// from lb1 gameapi/lighting_unk.cpp
extern "C" void FreeGameObjectLights(void) {
    i32 i = 0;
    LgoObj *object = (LgoObj *)Obj;
    for (; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((((GameObject_s *)object)->flags1fc & 1) && (((GameObject_s *)object)->flags1fc & 0x1000)) {
            if (object->dynamic_light_id != -1) {
                rtlDynamicFree(object->dynamic_light_id);
                object->dynamic_light_id = -1;
            }
            for (i32 j = 0; j < 2; j++) {
                if (object->dynamic_light[j] != 0) {
                    NuDynamicLight::destroy(object->dynamic_light[j]);
                    object->dynamic_light[j] = 0;
                }
            }
        }
    }
}

extern struct TERRSURFACE_s SurfaceTypes[32];
extern f32 FRAMETIME;

extern i32 FUN_006db550(void *a, nuvec_s *b, nuvec_s *c, nuvec_s *d);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 step);

// from lb1 gameapi/lighting_unk.cpp
void LightGameObject(LgoObj *object, void *set) {
    i32 index;
    f32 target;
    rtlResetEx(object->packet, 1);
    if (((WorldView140 *)WORLD)->p140 != NULL && ((WorldView140 *)WORLD)->p140->f20c != NULL) {
        if (FUN_006db550(((WorldView140 *)WORLD)->p140->f20c, &object->pos, &object->pk_intensity[0], &object->pk_direction[0]) != 0) {
            object->pk_intensity[0].x *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[0].y *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[0].z *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[1].x *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[1].y *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[1].z *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[2].x *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[2].y *= ((WorldView140 *)WORLD)->scale;
            object->pk_intensity[2].z *= ((WorldView140 *)WORLD)->scale;
            object->pk_ambient.x = ((WorldView140 *)WORLD)->amb[0];
            object->pk_ambient.y = ((WorldView140 *)WORLD)->amb[1];
            object->pk_ambient.z = ((WorldView140 *)WORLD)->amb[2];
        } else {
            rtlApplySetScale(set, object->packet, &object->pos, 0, -1, 1.0f, 0);
        }
    } else {
        rtlApplySetScale(set, object->packet, &object->pos, 0, -1, 1.0f, 0);
    }
    if (object->floor_height == 2000000.0f) {
        target = 0.0f;
    } else if ((SurfaceTypes[object->surface].flags_14 & 8) != 0) {
        target = 1.0f;
    } else {
        target = 0.0f;
    }
    if (object->flags & 0x200) {
        object->ground_fade = target;
    } else {
        object->ground_fade = SeekLinearF(object->ground_fade, target, (f32)(FRAMETIME * 3.0));
    }
    if (object->flags & 0x200) {
        object->st_ambient = object->pk_ambient;
    } else {
        object->st_ambient.x = SeekValF(object->st_ambient.x, object->pk_ambient.x, 5.0f);
        object->st_ambient.y = SeekValF(object->st_ambient.y, object->pk_ambient.y, 5.0f);
        object->st_ambient.z = SeekValF(object->st_ambient.z, object->pk_ambient.z, 5.0f);
    }
    for (index = 0; index < 3; ++index) {
        if (object->flags & 0x200) {
            object->st_intensity[index] = object->pk_intensity[index];
            object->st_direction[index] = object->pk_direction[index];
        } else {
            object->st_intensity[index].x = SeekValF(object->st_intensity[index].x, object->pk_intensity[index].x, 5.0f);
            object->st_intensity[index].y = SeekValF(object->st_intensity[index].y, object->pk_intensity[index].y, 5.0f);
            object->st_intensity[index].z = SeekValF(object->st_intensity[index].z, object->pk_intensity[index].z, 5.0f);
            object->st_direction[index].x = SeekValF(object->st_direction[index].x, object->pk_direction[index].x, 5.0f);
            object->st_direction[index].y = SeekValF(object->st_direction[index].y, object->pk_direction[index].y, 5.0f);
            object->st_direction[index].z = SeekValF(object->st_direction[index].z, object->pk_direction[index].z, 5.0f);
        }
        if (object->st_direction[index].x != 0.0f || object->st_direction[index].y != 0.0f || object->st_direction[index].z != 0.0f) {
            NuVecNorm(&object->st_direction[index], &object->st_direction[index]);
        } else {
            object->st_direction[index] = object->pk_direction[index];
        }
    }
    object->flags &= ~0x200u;
}

i32 Cheats_CheckFlags(u32 flags);
f32 NuFmod(f32 a, f32 b);
i32 qrand(void);
extern i32 g_unk00ad1714;
extern i32 g_unk00ad1718;
extern f32 g_unk00ad171c;
extern f32 g_unk00ad1720;
extern f32 g_unk00ad1724;
extern i32 (*g_unk00ad1728)(GameObject_s *);

// from lb1 gameapi/lighting_unk.cpp
extern "C" void FUN_006139f0(Unk63e9b0Owner *object) {
    LgoObj *lgo = (LgoObj *)object->owner;
    GameObject_s *owner = object->owner;
    nuvec_s ambient;
    nuvec_s intensity[3];
    nuvec_s direction[3];
    f32 red;
    f32 green;
    f32 blue;
    f32 scale;
    f64 fade;
    i32 index;
    if (Cheats_CheckFlags(1) != 0) {
        SetZeroLights();
        return;
    }
    if (owner->b257 != 0) {
        SetLights(&lgo->pk_intensity[0], &lgo->pk_direction[0], &lgo->pk_intensity[1], &lgo->pk_direction[1], &lgo->pk_intensity[2],
                  &lgo->pk_direction[2], &lgo->pk_ambient);
        return;
    }
    red = green = blue = 1.0f;
    ambient = lgo->st_ambient;
    intensity[0] = lgo->st_intensity[0];
    direction[0] = lgo->st_direction[0];
    intensity[1] = lgo->st_intensity[1];
    direction[1] = lgo->st_direction[1];
    intensity[2] = lgo->st_intensity[2];
    direction[2] = lgo->st_direction[2];
    if (g_unk00938510 == 1.0f && g_unk00938514 == 1.0f && g_unk00938518 == 1.0f) {
        if (lgo->flicker_time > 0.0f) {
            scale = (f32)(lgo->flicker_time / (f64)0.4f);
            if (owner->p54->p24->flags144 & 0x40000) {
                f32 white = (f32)(scale + 1.0);
                red = white;
                green = white;
                blue = white;
            } else {
                red = (f32)(((f64)g_unk009384ec - 1.0) * scale + 1.0);
                green = (f32)(((f64)g_unk00ad171c - 1.0) * scale + 1.0);
                blue = (f32)(((f64)g_unk00ad1720 - 1.0) * scale + 1.0);
            }
        } else if (g_unk00ad1718 != 0 && (owner->b1fc & 0x80) && owner->f120c > 0.0f &&
                   (owner->f120c >= 2.0f || (f64)NuFmod(owner->f120c, 0.4f) >= (f64)0.2f)) {
            if (owner->b24c == 1) {
                red = 1.7f;
                green = 2.0f;
                blue = 1.4f;
            } else {
                red = 1.4f;
                green = 1.85f;
                blue = 2.0f;
            }
        } else if ((owner->p54->p24->flags13c & 0x8000) && !(owner->b1fc & 0x80)) {
            red = 1.4f;
            green = 1.85f;
            blue = 2.0f;
        } else if (g_unk00ad1728 != NULL && g_unk00ad1728(owner) != 0) {
            scale = qrand() < 0x8000 ? 1.0f : 0.25f;
            if (owner->p54->p24->flags144 & 0x40000) {
                red = green = blue = scale + scale;
            } else {
                red = g_unk00ad1724 * scale;
                green = g_unk009384f0 * scale;
                blue = g_unk009384f4 * scale;
            }
        } else if (lgo->f1224 > 0.0f) {
            i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0);
            red = green = blue = (f32)(NuSinApprox(angle) * (lgo->f1224 * 0.5) + 1.0);
        } else if (g_unk00ad1714 != 0 && (owner->b1fc & 0x80) && lgo->current_hp == 1 && lgo->hitpoints > 1 && lgo->flicker_time < -0.5f) {
            scale = (f32)((1.0 - NuCosApprox(-(i32)(((1.0f - -lgo->flicker_time) + (1.0f - -lgo->flicker_time)) * -65536.0))) * 0.5 *
                          (f64)0.333f);
            red = (f32)(((f64)g_unk009384ec - 1.0) * scale + 1.0);
            green = (f32)(((f64)g_unk00ad171c - 1.0) * scale + 1.0);
            blue = (f32)(((f64)g_unk00ad1720 - 1.0) * scale + 1.0);
        } else if (lgo->f1498 > 0.0f && owner->b24c != -1) {
            u16 angle = (u16)(NuFmod((f32)(2.5 - lgo->f1498), 0.5f) * 2.0f * 65536.0);
            red = green = blue = (f32)(NuSinApprox(angle) + 1.0);
        }
    } else {
        red = g_unk00938510;
        green = g_unk00938514;
        blue = g_unk00938518;
        g_unk00938510 = g_unk00938514 = g_unk00938518 = 1.0f;
    }
    if (lgo->ground_fade > 0.0f) {
        fade = lgo->ground_fade * -0.334f;
        scale = (f32)(fade + 1.0);
        red *= scale;
        green *= scale;
        blue *= scale;
    }
    if (owner->p54->p24->flags13c & 0x8000) {
        red *= g_unk00938490;
        if (red > 2.0f) {
            red = 2.0f;
        }
        green *= g_unk00938490;
        if (green > 2.0f) {
            green = 2.0f;
        }
        blue *= g_unk00938490;
        if (blue > 2.0f) {
            blue = 2.0f;
        }
    }
    if (red != 1.0f) {
        ambient.x *= red;
        for (index = 0; index < 3; ++index) {
            intensity[index].x *= red;
        }
    }
    if (green != 1.0f) {
        ambient.y *= green;
        for (index = 0; index < 3; ++index) {
            intensity[index].y *= green;
        }
    }
    if (blue != 1.0f) {
        ambient.z *= blue;
        for (index = 0; index < 3; ++index) {
            intensity[index].z *= blue;
        }
    }
    ZeroLightSetupPrivate(&direction[0], &intensity[0], &direction[1], &intensity[1], &direction[2], &intensity[2]);
    LightingSetAmbientLight(&ambient);
}

f32 g_unk009385c0 = 4.0f;
f32 g_unk009385c4 = 0.004f;
u32 g_unk009385c8 = 1;
f32 g_unk009385cc = 0.9f;
static f32 g_unk009385d0 = 5.0f;
NUVEC g_unk009385d4 = {0.0f, 1.0f, 0.0f};
f32 g_unk009385e0 = 1.5f;
f32 g_unk009385e4 = 3.0f;
f32 g_unk009385e8 = 5.0f;
f32 g_unk009385ec = 20.0f;
f32 g_unk009385f0 = -2.0f;

i32 LightingSetAmbientLight(NUVEC *ambient);

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
static i32 LightingSetAmbientLight(NUVEC *ambient);

// Keeps that copy alive until a real caller keeps the call.
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target, NUVEC *up);

void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source);

void FUN_00612e00(void *a, f32 b);

void SetLights_Specular_RTLDATA(void *a, f32 b);

extern void FUN_005825b0(void *a);

void FUN_00612e00(void *a, f32 b);

void SetLights_Specular_RTLDATA(void *a, f32 b);

void NuLightSpotFadeSet(u32 fade);
extern i32 g_shadowMethod;
extern u8 g_shadowsEnabled;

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
extern "C" u8 CutSceneCameraCTRL;
extern u8 g_unk00ad84a6;
extern i32 g_unk00ad84a8;
extern "C" i32 editor_active;
extern i32 g_unk00ad1730;
extern f32 g_unk00ad173c;
extern f32 g_unk00ac1580;
extern "C" i32 MiniCutCam;
extern f32 g_unk029f39c0;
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

struct GAMECAMERA_s {
    u8 pad0[0xb8];
    NUMTX render_mtx; // 0xb8
    u8 padf8[0x11c - 0xf8];
    nuvec_s position; // 0x11c
    nuvec_s target;   // 0x128
};

struct Unk70c9d0 {
    void FUN_0070c9d0(void *camera, f32 *splits, i32 count);
};

extern "C" NUCAMERA *NuCameraGetAxes(void);
extern "C" NUCAMERA *pNuCam;
f32 NuPowCached(f32 value, f32 power);
extern i32 g_unk00ad1738;

// from lb1 gameapi/lighting_unk.cpp
void SetShadowLight(void) {
    nuvec_s center;
    nuvec_s target;
    nuvec_s eye;
    nuvec_s direction;
    nuvec_s camera_position;
    __declspec(align(16)) NUVEC4 view_direction;
    f32 splits[3];
    f32 secondary_strength;
    f32 range;
    i32 count;
    NUCAMERA *camera;
    if (CutStopInfo != 0) {
        NUMTX *current = &NuCameraGetAxes()->mtx;
        center.x = (f64)current->m20 * 2.0 + current->m30;
        center.y = (f64)current->m21 * 2.0 + current->m31;
        center.z = (f64)current->m22 * 2.0 + current->m32;
        g_unk009385f0 = -2.0f;
    } else {
        if (Players_AveragePos(&center, 0) == 0) {
            if (PCShadowCurrentLight != NULL) {
                ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
            }
            return;
        }
        g_unk009385f0 = ((ShadowWorld_s *)WORLD)->shadow_editor->height_offset;
    }
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 1;
    if (((ShadowWorld_s *)WORLD)->shadow_editor == NULL) {
        ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
        return;
    }
    switch (((ShadowWorld_s *)WORLD)->current_level->mode) {
        case 0:
            ((ShadowLightView *)PCShadowCurrentLight)->flag = 1;
            break;
        case 2:
            ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
            break;
    }
    target.x = center.x;
    target.y = g_unk009385f0 + center.y;
    target.z = center.z;
    i32 alternate = ((ShadowWorld_s *)WORLD) != NULL && ((ShadowWorld_s *)WORLD)->area != NULL &&
                    (((ShadowWorld_s *)WORLD)->area->flags & 0x100) != 0 && (((ShadowWorld_s *)WORLD)->current_level->flags & 0x400) == 0;
    if (CutStopInfo != 0) {
        direction = ((ShadowWorld_s *)WORLD)->shadow_editor->direction;
        secondary_strength = ((ShadowWorld_s *)WORLD)->shadow_editor->secondary_strength;
        eye = center;
        eye.x -= g_unk009385ec * direction.x;
        eye.y -= g_unk009385ec * direction.y;
        eye.z -= g_unk009385ec * direction.z;
    } else if (FUN_00614530(&direction, &secondary_strength) != 0 && secondary_strength >= 0.0f) {
        NuVecAdd(&direction, &direction, &((ShadowWorld_s *)WORLD)->shadow_editor->direction);
        NuVecNorm(&direction, &direction);
        eye = center;
        eye.x -= g_unk009385ec * direction.x;
        eye.y -= g_unk009385ec * direction.y;
        eye.z -= g_unk009385ec * direction.z;
    } else {
        eye = g_unk00933024->position;
        eye.x = (f64)eye.x - 1.2f;
        eye.y = g_unk009385e8;
        eye.z = (f64)eye.z - 1.5;
    }
    if (alternate) {
        secondary_strength = 0.5f;
    }
    if (CutStopInfo != 0) {
        f32 forward_y = g_unk00933024->render_mtx.m21;
        f32 forward_z = g_unk00933024->render_mtx.m22;
        view_direction.x = g_unk00933024->render_mtx.m20;
        view_direction.y = forward_y;
        view_direction.z = forward_z;
        view_direction.w = 1.0f;
        camera_position = *(nuvec_s *)&g_unk00933024->render_mtx.m30;
        camera = pNuCam;
    } else {
        NuVecSub((nuvec_s *)&view_direction, &g_unk00933024->target, &g_unk00933024->position);
        camera_position = g_unk00933024->position;
        camera = pNuCam;
    }
    NuVecNorm((nuvec_s *)&view_direction, (nuvec_s *)&view_direction);
    view_direction.w = 1.0f;
    f64 weight = 1.0 < 1.0 + (f64)view_direction.y ? 1.0 : 1.0 + (f64)view_direction.y;
    f32 distance = NuVecDist(&camera_position, &target, 0);
    range = ((ShadowWorld_s *)WORLD)->shadow_editor->distance20;
    f32 power = NuPowCached((f32)weight, g_unk009385e4);
    if (alternate) {
        range = 16.0f;
    }
    if (CutStopInfo != 0) {
        splits[0] = pNuCam->near_clip;
        splits[1] = pNuCam->near_clip + g_unk009385e0;
        g_unk00ad1738 = 3;
        count = 3;
        splits[2] = (range - distance) * power + distance;
    } else {
        splits[0] = pNuCam->near_clip;
        count = 2;
        g_unk00ad1738 = 1;
        splits[1] = (range - distance) * power + distance;
    }
    ShadowEditor_s *editor = ((ShadowWorld_s *)WORLD)->shadow_editor;
    f32 parameter = editor->secondary_strength;
    if (alternate) {
        parameter = secondary_strength;
    }
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(0, parameter);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(1, editor->spread);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(2, editor->falloff);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(12, editor->softness);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(9, editor->bias);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(6, g_unk009385d0);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(17, editor->softness);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(15, editor->bias);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(8, g_unk009385d0);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(19, splits[count - 1] * g_unk009385cc);
    ((Unk612c60Obj *)PCShadowCurrentLight)->SetParam(20, splits[count - 1]);
    ((Light612b70 *)PCShadowCurrentLight)->SetLookAt(&eye, &center, &g_unk009385d4);
    ((Unk70c9d0 *)PCShadowCurrentLight)->FUN_0070c9d0(camera, splits, count);
}

// from lb1 gameapi/lighting_unk.cpp
void CollectionConfigDiagnostic(void) {
}

// from lb1 gameapi/lighting_unk.cpp
void Unk_00614d70(void) {
}
