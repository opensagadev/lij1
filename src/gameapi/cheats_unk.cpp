// gameapi/cheats_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"

typedef struct CHEATENTRY_s {
    CHEAT_s *cheat; // 0x00
    u8 pad4[0xf - 4];
    i8 b0f; // 0x0f
    u8 pad10[0x18 - 0x10];
    u8 enabled; // 0x18
    i8 b19;     // 0x19
    u8 pad1a[2];
} CHEATENTRY_s;

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    unsigned __int64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;
extern i32 ONEPLAYERPOWERUPS;
// GLOBAL: LEGOINDY 0x00acc2b0
static f32 Cheat_PowerUpTime;
extern i32 VehicleArea;

// Not paired with a LIJ1 address: the functions here need it.
void Cheats_SetFlags(void) {
    CheatSystem->flags = 0;
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if (CheatSystem->cheats[i].enabled != 0 || (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f &&
                                                    (VehicleArea != 0 ? (CheatSystem->cheats[i].cheat->flags & 0x20000) != 0
                                                                      : (CheatSystem->cheats[i].cheat->flags & 0x10000) != 0))) {
            CheatSystem->flags |= CheatSystem->cheats[i].cheat->flags;
        }
    }
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 FRAMETIME;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void ConstantRumble(GameObject_s *object, f32 a, f32 b);

// Not paired with a LIJ1 address: the functions here need it.
void Cheats_UpdatePowerUp005dc950(void) {
    if (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f) {
        Cheat_PowerUpTime -= FRAMETIME;
        if (Cheat_PowerUpTime <= 0.0f) {
            GameAudio_PlaySfx(0x75, 0, 0, 0);
        } else {
            GameAudio_PlaySfx(0x74, 0, 0, 0);
            ConstantRumble(0, qrand() * 1.5259021893143654e-05f * 0.5f, 0.0f);
        }
    }
}

// FUNCTION: LEGOINDY 0x005dc9e0
void Cheats_Reset(void) {
    Cheat_PowerUpTime = 0.0f;
    Cheats_SetFlags();
}

// FUNCTION: LEGOINDY 0x005dc9f0
void Cheats_Update(void) {
    Cheats_UpdatePowerUp005dc950();
    Cheats_SetFlags();
}

// GLOBAL: LEGOINDY 0x00acc2b8
extern u32 *g_unk00acc2b8;

// FUNCTION: LEGOINDY 0x005dca50
void UnlockCheat(i32 cheat) {
    if (g_unk00acc2b8 != 0) {
        g_unk00acc2b8[cheat / 32] |= 1 << (cheat & 31);
    }
}

// FUNCTION: LEGOINDY 0x005dca80
i32 CheatUnlocked(i32 cheat) {
    if (g_unk00acc2b8 != 0) {
        return g_unk00acc2b8[cheat / 32] & (1 << (cheat & 31));
    }
    return 0;
}

// The fields of the menu this file reads.
typedef struct CHEATMENU_s {
    u8 pad0[0x34];
    i32 selected; // 0x34
    u8 pad38[0x64 - 0x38];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
} CHEATMENU_s;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOINDY 0x005dec60
void SurfaceMaskOn(u32 *surface_mask) {
    *surface_mask = 0x20;
}

// FUNCTION: LEGOINDY 0x005dec70
void SurfaceMaskOff(u32 *surface_mask) {
    *surface_mask = 0;
}
