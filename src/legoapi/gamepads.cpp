// legoapi/gamepads.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/players.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/lib/text.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nukeyboard.h"
#include "nu2api/nusound/nusound3_include.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
u32 GAMEPAD_SKIP = PAD_BUTTON_TRIANGLE | PAD_BUTTON_CROSS | PAD_BUTTON_START;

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

GAMEPAD GamePadStorage[64] = {0};

extern "C" void GamePads_NetClient(void) {
}

extern "C" void GamePads_NetHost(void) {
}

extern "C" void GamePads_NetReset(void) {
}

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

void ResetRumble(RUMBLE_PACKET_RESOURCE *packet) {
    packet->duration = 0.0f;
    packet->amount = 0.0f;
    packet->active = 0;
}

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

void NewBuzz(void *pad, f32 duration, i32 ignored) {
    if (pad != NULL) {
        NuSound3AddRumble(pad, duration, 0, 0.0f, 0.0f);
    }
}

void NewBuzzFrames(void *pad, i32 frames, i32 ignored) {
    if (pad != NULL) {
        NuSound3AddRumble(pad, (f32)frames / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
}

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 player_index) {
    i32 index;
    GAMEOBJECT *object;

    if (frames > 0) {
        f32 rounded_duration = (f64)frames / DEFAULTFPS;
        if (rounded_duration > duration) {
            duration = rounded_duration;
        }
    }
    for (index = 0; index < 8; index++) {
        object = Player[index];
        if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.pad->bound_pad != NULL) {
            NuSound3AddRumble(object->player.pad->bound_pad, duration, (i32)((f64)strength * 255.0), 0.0f, strength);
        }
    }
}

void DieRumble(GAMEOBJECT *object) {
    if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        NewRumble(object->player.pad->bound_pad, 1.0f, 0);
        NewBuzz(object->player.pad->bound_pad, 0.3f, 0);
    }
}

void HitRumble(GAMEOBJECT *object) {
    FRAME_PAD *pad;
    if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        NewRumble(object->player.pad->bound_pad, 0.5f, 0);
        pad = object->player.pad->bound_pad;
        if (pad != NULL) {
            NuSound3AddRumble(pad, 2.0f / DEFAULTFPS, 0, 0.0f, 0.0f);
        }
    }
}

void TakeHitRumble(GAMEOBJECT *object, f32 strength) {
    if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        NewRumble(object->player.pad->bound_pad, strength, 0);
        NewBuzz(object->player.pad->bound_pad, 0.1f, 0);
    }
}

i32 LEGOMENU_CREDITS = -1;

extern "C" i32 GamePad_InputAllowed(i32 index, i32 require_ready) {
    i32 menu = GetMenuID();
    if ((require_ready && !GamePadStorage[index].input_ready) || (GamePadStorage[index].bound_pad->flags & 4) ||
        (LEGOMENU_NEWGAME != -1 && menu == LEGOMENU_NEWGAME) || (LEGOMENU_CREDITS != -1 && menu == LEGOMENU_CREDITS)) {
        return 0;
    }
    return 1;
}

i32 (*GamePads_IgnoreInputFn)(void) = NULL;
FRAME_PAD *pActivePad = 0;
i32 readpads_always = 0;
u32 GAMEPAD_START = PAD_BUTTON_START;
i32 PLAYERCOUNT = 0;

void Unk_005987d0(void) {
}

void FUN_005987e0(f32 *v) {
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

i32 Unk_005987f0(void) {
    return 0;
}

i32 ReadPad(i32 port) {
    GAMEPAD *gamepad = &GamePadStorage[port];
    FRAME_PAD *pad = gamepad->bound_pad;
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 mode;
    f32 axis_x;
    f32 axis_y;
    if (GamePads_IgnoreInputFn != NULL && GamePads_IgnoreInputFn() != 0) {
        mode = 1;
    } else if (readpads_always != 0 || world == NULL || world->current_level == NULL || world->current_level == TITLES_LDATA ||
               world->current_level == CREDITS_LDATA || (world->current_level->flags & LEVEL_STATUS) != 0) {
        mode = 2;
    } else {
        mode = 1;
        if (port < PLAYERCOUNT && Player[port] != NULL) {
            mode = 2;
            if ((Player[port]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
                mode = 3;
            }
        }
    }

    gamepad->left_held = 0;
    gamepad->left_pressed = 0;
    gamepad->right_held = 0;
    gamepad->right_pressed = 0;
    gamepad->buttons_held = 0;
    gamepad->buttons_pressed = 0;
    if (pad == NULL || GamePadReadBackend(pad, 0) == 0) {
        if (mode != 1) {
            mode = 0;
        }
    } else if (mode != 1) {
        if (mode == 3) {
            gamepad->buttons_pressed |= pad->digital_buttons_pressed & GAMEPAD_START;
        } else {
            gamepad->left_held = 0;
            axis_x = pad->analog_left_x - 127.5;
            if (axis_x < -85.0f) {
                gamepad->left_held = GAMEPAD_DLEFT;
            } else if (axis_x > 85.0f) {
                gamepad->left_held = GAMEPAD_DRIGHT;
            }
            axis_y = pad->analog_left_y - 127.5;
            if (axis_y < -85.0f) {
                gamepad->left_held |= GAMEPAD_DUP;
            } else if (axis_y > 85.0f) {
                gamepad->left_held |= GAMEPAD_DDOWN;
            }
            gamepad->left_pressed = (gamepad->left_previous ^ gamepad->left_held) & gamepad->left_held;
            gamepad->left_previous = gamepad->left_held;
            gamepad->right_held = 0;
            axis_x = pad->analog_right_x - 127.5;
            if (axis_x < -85.0f) {
                gamepad->right_held = GAMEPAD_DLEFT;
            } else if (axis_x > 85.0f) {
                gamepad->right_held = GAMEPAD_DRIGHT;
            }
            axis_y = pad->analog_right_y - 127.5;
            if (axis_y < -85.0f) {
                gamepad->right_held |= GAMEPAD_DUP;
            } else if (axis_y > 85.0f) {
                gamepad->right_held |= GAMEPAD_DDOWN;
            }
            gamepad->right_pressed = (gamepad->right_previous ^ gamepad->right_held) & gamepad->right_held;
            gamepad->right_previous = gamepad->right_held;
            gamepad->input_ready = 1;
            gamepad->buttons_held = pad->digital_buttons;
            gamepad->buttons_pressed = pad->digital_buttons_pressed;
            pActivePad = gamepad->bound_pad;
        }
    }
    return mode;
}

void ReadPads(void) {
    i32 port;
    for (port = 0; port < 2; ++port) {
        ReadPad(port);
    }
    readpads_always = 0;
}

u16 GamePad_InputAngle(GAMEOBJECT *object, GAMEPAD *pad) {
    if ((object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->sock_position.sock_index != -1) {
        if ((WORLD->sock_sys->socks[object->sock_position.sock_index].flags & SOCK_FLAG_MOVE_ANGLE) != 0) {
            return (u16)(pad->input_angle + object->sock_heading + WORLD->sock_sys->socks[object->sock_position.sock_index].input_yaw);
        }
    }
    return (u16)(pad->input_angle + GameCam->input_yaw);
}

i32 GamePads_SkipMovie(void) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 skipped = 0;
    i32 pressed_device = 0;
    i32 kind;
    i32 value;
    i32 port;
    for (port = 0; port < 2; ++port) {
        ReadPad(port);
    }
    readpads_always = 0;
    if ((world == NULL && GAMEDEMO != 0) || (world != NULL && world->current_level == TITLES_LDATA)) {
        if (PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 1) >= 0) {
            pressed_device = 1;
        }
    }
    if ((GamePadStorage[0].buttons_held & GAMEPAD_SKIP) != 0 || pressed_device != 0 ||
        (GamePadStorage[1].buttons_held & GAMEPAD_SKIP) != 0) {
        skipped = 1;
    }
    PCPresentationPlatformLeaf();
    if (NuKeyboard_db(0x1c) != 0 || NuKeyboard_db(0x39) != 0 || 0 != NuKeyboard_db(1)) {
        skipped = 1;
    }
    return skipped;
}
