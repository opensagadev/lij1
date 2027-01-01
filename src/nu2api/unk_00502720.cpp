// nu2api/PCInput.cpp: from saga-pc's file of that name.
#define _WIN32_WINNT 0x0501
#include <WbemIdl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/platform_files.h"
#include "pc_fmv_native.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gizmoblowup_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// Uncompiled PC control-flow reconstruction. All indexed records require native initialized domains.
extern u8 PcMouseAxisModes[8];
extern "C" const char *PcKeyboardLayoutNames[256];
extern "C" char PcKeyboardLayoutText[512];

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 PCInputFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" {
    extern u8 PcMouseAxisModes[8];
}

extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 player_index);

extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *position);

extern "C" GAMECAMERA *GameCam;

extern "C" i32 qrand(void);

extern "C" void TorpedoHitTarget(BOLT *bolt);

void Torpedo_EndBolt(BOLT *bolt) {
    f32 judder;
    TorpedoHitTarget(bolt);
    judder = qrand() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, judder, 2, NULL);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);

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

f32 Unk_InlineUser_00503540(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_00503600(i32 angle) {
    return NuCosApprox(angle);
}

static void NuMtxRotateZInline_00503650(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

void Unk_InlineUser_00503650(f32 *m, i32 a) {
    NuMtxRotateZInline_00503650(m, a);
}

// from lb1 legogame/unk_004ff120.cpp
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *blowup) {
    if (!(blowup->flags & 0x80000000) && (blowup->b122 & 6)) {
        Transform_DrawTarget((blowup->b122 >> 1) & 3, 0, &blowup->mid_position, blowup->fb4 * 1.4f, 0.4f);
    }
}

extern const char *PcInputBindingKindNames[14];

extern "C" {
    extern const char *PcKeyboardLayoutNames[256];
    extern char PcKeyboardLayoutText[512];
}

inline NuKeyboardOwner::~NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_count = 0;
    rescan_timer = 0.0f;
    device_count = 0;
}

extern "C" {
    extern PC_DI_MOUSE_STATE PcMouseSamples[2];
    static i32 nu_keyboard_device_flags = 0;
    extern i8 PcMouseSampleIndex;
}

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

class InputRemapClass;
