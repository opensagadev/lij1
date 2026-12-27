// gameapi/arcade_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOINDY 0x0061f020
static f32 NuSinApprox(i32 angle);

#include "lb1/gameapi/timer_unk.h"
// GLOBAL: LEGOINDY 0x00ad1d50
i32 Arcade;
// GLOBAL: LEGOINDY 0x00938b74
static f32 Arcade_NeedTwoPlayers_Scale = 1.0f;
// GLOBAL: LEGOINDY 0x00a90c68
TIMER GameTimer;

i32 Players_BothActive();

// FUNCTION: LEGOINDY 0x0061f0e0
bool ArcadeBothPlayersActive(void) {
    return Players_BothActive() != 0;
}

// GLOBAL: LEGOINDY 0x00913958
extern signed char g_unk00913958;
// GLOBAL: LEGOINDY 0x00ad1d50
extern i32 Arcade;

// FUNCTION: LEGOINDY 0x0061f0f0
i32 FUN_0061f0f0(void) {
    if (Arcade == 0) {
        return g_unk00913958;
    }
    return -1;
}

struct ARCADE_MODE_s {
    i16 *text;
    i32 target;
    u32 flags;
};

struct ARCADEITEM_s {
    char pad0[0xc];
    i8 mode;
};

// GLOBAL: LEGOINDY 0x00913900
extern ARCADE_MODE_s Arcade_Mode[];
// GLOBAL: LEGOINDY 0x00913954
extern ARCADEITEM_s ArcadeItem;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x0061f150
i32 Arcade_GetMode(u32 *flags) {
    if (Arcade == 0) {
        if (flags != NULL) {
            *flags = 0;
        }
        return -1;
    }
    if (flags != NULL) {
        *flags = Arcade_Mode[ArcadeItem.mode].flags;
    }
    return ArcadeItem.mode;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOINDY 0x0061f190
void Arcade_ResetPanel() {
    Arcade_NeedTwoPlayers_Scale = 1.0f;
}

i32 Players_BothActive();
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x00ad1d54
extern i16 *g_unk00ad1d54;

// alpha as i32 here: with u32 VC8 folds the cast into a float-to-unsigned.
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOINDY 0x0061f230
void Arcade_DrawPanel(i32 paused) {
    if (Arcade != 0 && paused == 0 && Players_BothActive() == 0 && g_unk00ad1d54 != 0) {
        f32 pulse = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * (f64)0.2f + (f64)0.8f;
        SmartTextEx(TTab[*g_unk00ad1d54], 0.0f, -0.55f, 1.0f, Arcade_NeedTwoPlayers_Scale * (f64)0.6f,
                    Arcade_NeedTwoPlayers_Scale * (f64)0.6f, Arcade_NeedTwoPlayers_Scale * (f64)0.6f, 0, 255, 0, 0,
                    Arcade_NeedTwoPlayers_Scale * (f64)1.7f, 1, 0, 0, (i32)(pulse * 128.0));
    }
}

void Arcade_AwardPoint(i32 player_index, i32 a, i32 extra);
// GLOBAL: LEGOINDY 0x00acc680
extern i32 Arcade_PlayerKills[2];

// FUNCTION: LEGOINDY 0x0061f680
void Arcade_PlayerKilled(i32 player_index, i32 extra) {
    if ((player_index == 0 || player_index == 1) && (Arcade_Mode[ArcadeItem.mode].flags & 1) != 0) {
        if (Players_BothActive()) {
            ++Arcade_PlayerKills[player_index];
            Arcade_AwardPoint(player_index, 0, extra);
        } else {
            Arcade_AwardPoint(player_index, 0, 0);
        }
    }
}
