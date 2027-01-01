// legogame/unk_004e1d70.cpp: ported from lb1.

#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/gameapi/gameapi_types.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern f32 g_unk00ac16a0;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
struct NUGSPLINE;

struct WorldViewlb1x_04d_e700 {
    char pad0[0x124];
    i32 area_index;
    char pad0b[4];

    struct {
        char pad[0x64];
        u32 flags;
    } *f12c;

    struct {
        char pad[0x7c];
        u32 flags;
        char pad2[0x98 - 0x80];
        u32 true_hero_targets[2];
    } *f130;

    char pad1[0x2b04 - 0x134];
    char *level_objects;

    struct SplineSet {
        NUGSPLINE *camera_splines[24];
    } *splines;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

extern "C" f32 FRAMETIME;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);
struct NUGSPLINE;
struct nuvec_s;
struct WORLDINFO_s;

extern f32 g_unk00918af8;
extern i32 g_unk009207e0;
extern i32 g_unk009cc2fc;
extern f32 g_unk009189d4;
extern f32 g_unk009189d8;
extern f32 g_unk00918b20;
extern f32 g_unk00918b24;
extern "C" f32 PANEL3DMULX;
extern "C" f32 PANEL3DMULY;

extern f32 g_unk00918b14;
extern f32 g_unk00918b18;
extern f32 g_unk00918b1c;

void DrawTimer(i32 value, i32 flag, i32 reset) {
    char buf[16];
    if (reset != 0) {
        g_unk00918b18 = 1.0f;
        g_unk00918b1c = 0.0f;
        return;
    }
    if (flag != 0) {
        g_unk00918b18 = 2.0f;
    }
    g_unk00918b18 = SeekLinearF(g_unk00918b18, 1.0f, FRAMETIME + FRAMETIME);
    if (g_unk00ac16a0 == 0.0f) {
        if (g_unk00918b1c < 1.0f) {
            g_unk00918b1c = g_unk00918b1c + (FRAMETIME + FRAMETIME);
            if (g_unk00918b1c > 1.0f) {
                g_unk00918b1c = 1.0f;
            }
        }
        NuSPrintf(buf, "%d", value);
        f32 t = g_unk00918b14 * g_unk00918b18;
        Text3DEx(buf, 0.0f, g_unk00918af8, 1.0f, t, t, t, 0, 0xff, 0, 0xff, (u8)(i32)(g_unk00918b1c * 128.0));
    }
}

void InitPanel(i32 flag) {
    f32 w;
    f32 h;
    if (flag) {
        i32 mode = g_unk009207e0;
        if (mode == 3) {
            mode = g_unk009cc2fc;
        }
        if (mode == 2) {
            w = 700.0f;
            h = 407.0f;
        } else {
            w = g_unk00918b20;
            h = g_unk00918b24;
        }
    } else {
        w = 640.0f;
        h = 448.0f;
    }
    PANEL3DMULX = (f32)(640.0 / (640.0 / w * g_unk009189d4));
    PANEL3DMULY = (f32)(224.0 / (224.0 / h * g_unk009189d8));
}

extern i32 VehicleArea;
extern i32 g_unk00ab0938;

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
void FUN_004e2000(char *obj, i32 alpha);
struct AISYS_s;

struct Unk432480World {
    u8 gap0[0x12c - 0x0];
    char *level;
    void *area;
    u8 gap134[0x2bc4 - 0x134];
    AISYS_s *aiSys;
};

extern i32 (*g_unk00ad1098)(void *obj);
extern f32 g_unk00a90cc0;

// from lb1 legogame/unk_00431950.cpp
void FUN_004e28b0(char *obj) {
    if (VehicleArea != 0) {
        return;
    }
    if (g_unk00ac16a0 == 0.0f && (*(u8 *)(obj + 0x1fc) & 0x80)) {
        if (*(f32 *)(obj + 0x11c8) > 0.0f) {
            if (*(f32 *)(obj + 0x11c8) >= 2.0f || NuFmod(*(f32 *)(obj + 0x11c8), 0.4f) >= (f64)0.2f) {
                FUN_004e2000(obj, 0x80);
                return;
            }
        }
        if (*(f32 *)(obj + 0x1368) > 0.0f && !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
            (g_unk00ad1098 == 0 || !g_unk00ad1098(obj))) {
            FUN_004e2000(obj, (i32)((g_unk00a90cc0 * (f64)0.2f + (f64)0.8f) * 128.0 * *(f32 *)(obj + 0x1368)));
        }
    }
}

struct Unk00acad34;

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active; // 0x24
    f32 f28;    // 0x28
    u8 pad2c[0x30 - 0x2c];
    f32 position[3]; // 0x30
    i32 unknown_3c[5];
    i32 angle; // 0x50
    i32 unknown_54[3];
};

struct Cust006130b0Obj {   // size 0x278
    u8 *saved;             // 0x00
    Unk00acad34 *chars;    // 0x04
    i32 unknown_08[8];     // 0x08
    f32 f28;               // 0x28
    i32 f2c[2];            // 0x2c
    i32 f34;               // 0x34
    f32 f38[2];            // 0x38
    i32 f40[2];            // 0x40
    i32 f48;               // 0x48
    u8 pad4c[0x7c - 0x4c]; // Unk672490View's selections
    i32 f7c;               // 0x7c
    u8 pad80[0xc8 - 0x80];
    i32 fc8[2];                          // 0xc8
    f32 mtx[32];                         // 0xd0, two matrices
    f32 f150[2][4];                      // 0x150
    i32 rot[6];                          // 0x170, two sets of angles
    f32 f188[2];                         // 0x188
    CustomiserRecord00acaec0 records[2]; // 0x190
    void *material;                      // 0x250
    u32 buffer_start;                    // 0x254
    u32 buffer;                          // 0x258
    u32 buffer_end;                      // 0x25c
    u32 load_state;                      // 0x260
    u8 pad264[0x270 - 0x264];
    f32 f270; // 0x270
    i32 f274; // 0x274

    Cust006130b0Obj();
};

extern "C" Cust006130b0Obj g_obj0093665c;

// from lb1 legogame/unk_004dbbc0.cpp
i32 Unk_004e2c60(void) {
    return g_obj0093665c.f34;
}

extern char g_Unk_009c475c_bytes[2];

f32 Unk_InlineUser_004e4830(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_004e48f0(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/unk_004e26d0.cpp
void Unk_ClearShort_004e4940(void) {
    (*(i16 *)g_Unk_009c475c_bytes) = 0;
}

struct Unklb1x004e0d90Player {
    char pad0[0x5c];
    nuvec_s position; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u8 flags_1fc;
};

struct Unklb1x004e0d90Level {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0x84 - 0x68];
    void (*draw_panel)(WorldViewlb1x_04d_e700 *world); // 0x84
};

#define PLAYER(object) ((Unklb1x004e0d90Player *)(object))
#define LEVEL (*(Unklb1x004e0d90Level **)((char *)WORLD + 0x12c))
#define ACTIVE_MISSION (MissionSys->missions[MissionSys->active_mission->index])
