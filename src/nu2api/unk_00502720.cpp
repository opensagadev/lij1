// nu2api/PCInput.cpp: from saga-pc's file of that name (tools/mapping/port.py).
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
