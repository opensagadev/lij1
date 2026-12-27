// legoapi/gamepads.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/core/input/gamepads.h"
#include "legoapi/lib/text.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "nu2api/nusound/nusound3_include.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00597fc0
GAMEPAD *GamePad_Allocate(void) {
    i32 index;
    for (index = 0; index < 64; ++index) {
        if ((GamePadStorage[index].runtime_flags & 1) == 0) {
            GamePadStorage[index].runtime_flags |= 1;
            return &GamePadStorage[index];
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00598000
void GamePads_Init(void) {
    i32 i;

    memset(GamePadStorage, 0, sizeof(GamePadStorage));
    GamePadStorage[0].bound_pad = Game_NuPad[0];
    if (GamePadStorage[0].bound_pad != NULL) {
        GamePadStorage[0].bound_pad->deadzone = 0x2a;
        GamePadStorage[0].bound_pad->deadzone_max = 0x60;
        GamePadStorage[0].bound_pad->button_threshold = 0x38;
    }

    GamePadStorage[1].bound_pad = Game_NuPad[1];
    if (GamePadStorage[1].bound_pad != NULL) {
        GamePadStorage[1].bound_pad->deadzone = 0x2a;
        GamePadStorage[1].bound_pad->deadzone_max = 0x60;
        GamePadStorage[1].bound_pad->button_threshold = 0x38;
    }
}

// FUNCTION: LEGOINDY 0x00598080
extern "C" void GamePads_NetClient(void) {
}

// FUNCTION: LEGOINDY 0x00598090
extern "C" void GamePads_NetHost(void) {
}

// FUNCTION: LEGOINDY 0x005980a0
extern "C" void GamePads_NetReset(void) {
}

// GLOBAL: LEGOINDY 0x00a90fb8
GAMEPAD GamePadStorage[64] = {0};

// FUNCTION: LEGOINDY 0x005981b0
i32 GamePad_Waggle(GAMEPAD *pad) {
    if (pad->input_magnitude != 0.0f && abs(RotDiff(pad->previous_input_angle, pad->input_angle)) > 0x2000) {
        return 1;
    }
    if (pad->input_magnitude != 0.0f && pad->previous_input_magnitude == 0.0f) {
        return 1;
    }
    if (pad->input_magnitude == 0.0f && pad->previous_input_magnitude != 0.0f) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00598230
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet) {
    packet->duration = 0.0f;
    packet->amount = 0.0f;
    packet->active = 0;
}

// FUNCTION: LEGOINDY 0x00598250
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet) {
    if (packet->duration > 0.0f) {
        packet->duration -= FRAMETIME;
    }
    if (packet->amount > 0.0f) {
        packet->amount -= FRAMETIME;
    }
    if (packet->active > 0) {
        --packet->active;
    }
}

// FUNCTION: LEGOINDY 0x00598290
void NewRumble(void *pad, f32 strength, i32 ignored) {
    i32 amount;
    if (pad != NULL) {
        amount = (i32)(strength * 255.0);
        if (amount > 255) {
            amount = 255;
        }
        NuSound3AddRumble(pad, 0.0f, amount, 0.0f, strength);
    }
}

// FUNCTION: LEGOINDY 0x005982e0
void NewBuzz(void *pad, f32 duration, i32 ignored) {
    if (pad != NULL) {
        NuSound3AddRumble(pad, duration, 0, 0.0f, 0.0f);
    }
}

// FUNCTION: LEGOINDY 0x00598310
void NewBuzzFrames(void *pad, i32 frames, i32 ignored) {
    if (pad != NULL) {
        NuSound3AddRumble(pad, (f32)frames / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
}

// GLOBAL: LEGOINDY 0x009360d4
i32 LEGOMENU_CREDITS = -1;

// FUNCTION: LEGOINDY 0x00598660
extern "C" i32 GamePad_InputAllowed(i32 index, i32 require_ready) {
    i32 menu = GetMenuID();
    if ((require_ready && !GamePadStorage[index].input_ready) || (GamePadStorage[index].bound_pad->flags & 4) ||
        (LEGOMENU_NEWGAME != -1 && menu == LEGOMENU_NEWGAME) || (LEGOMENU_CREDITS != -1 && menu == LEGOMENU_CREDITS)) {
        return 0;
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x00a927d8
i32 readpads_always = 0;

// FUNCTION: LEGOINDY 0x005987d0
void Unk_005987d0(void) {
}

// FUNCTION: LEGOINDY 0x005987e0
void FUN_005987e0(f32 *v) {
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

// FUNCTION: LEGOINDY 0x005987f0
i32 Unk_005987f0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00598a50
void ReadPads(void) {
    i32 port;
    for (port = 0; port < 2; ++port) {
        ReadPad(port);
    }
    readpads_always = 0;
}
