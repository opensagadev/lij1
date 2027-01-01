// gameapi/cheats_unk.cpp: ported from lb1.
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"

typedef struct CHEATENTRY_s {
    CHEAT_s *cheat; // 0x00
    u8 pad4[0xf - 4];
    i8 b0f; // 0x0f
    u8 pad10[0x15 - 0x10];
    i8 b15;
    u8 pad16[0x18 - 0x16];
    u8 enabled; // 0x18
    i8 b19;     // 0x19
    u8 pad1a[2];
} CHEATENTRY_s;

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    u64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;
extern i32 ONEPLAYERPOWERUPS;
static f32 Cheat_PowerUpTime;
extern "C" i32 VehicleArea;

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
extern "C" f32 FRAMETIME;

void ConstantRumble(GameObject_s *object, f32 a, f32 b);

void Cheats_UpdatePowerUp005dc950(void);

void Cheats_Reset(void) {
    Cheat_PowerUpTime = 0.0f;
    Cheats_SetFlags();
}

void Cheats_Update(void) {
    Cheats_UpdatePowerUp005dc950();
    Cheats_SetFlags();
}

extern u32 *g_unk00acc2b8;

void UnlockCheat(i32 cheat) {
    if (g_unk00acc2b8 != 0) {
        g_unk00acc2b8[cheat / 32] |= 1 << (cheat & 31);
    }
}

i32 CheatUnlocked(i32 cheat) {
    if (g_unk00acc2b8 != 0) {
        return g_unk00acc2b8[cheat / 32] & (1 << (cheat & 31));
    }
    return 0;
}

struct Obj005dd0d0 {
    u8 pad0[0x80 - 0x0];
    nuvec_s v80;
    u8 pad8c[0x1498 - 0x8c];
    f32 f1498;
    u8 pad149c[0x14b0 - 0x149c];
    f32 f14b0;
    u8 pad14b4[0x1522 - 0x14b4];
    u8 b1522;
    signed char b1523;
};

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
