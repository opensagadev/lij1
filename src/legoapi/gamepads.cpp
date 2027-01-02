// legoapi/gamepads.cpp: ported from saga-pc.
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
u32 g_unk00933128 = 64;
u32 g_unk0093312c = 128;
u32 g_unk00933130 = 32;
u32 g_unk00933134 = 16;
extern "C" {
    u32 GAMEPAD_TOGGLELEFT = 5;
    u32 g_unk0093313c = 10;
    u32 GAMEPAD_DUP = 4096;
    u32 GAMEPAD_DDOWN = 0x4000;
}
u32 g_unk00933148 = 0x8000;
u32 g_unk0093314c = 8192;
extern "C" {
    u32 g_unk00933154 = 256;
}
i32 g_unk00933158 = 4;
i32 g_unk0093315c = 1;
i32 g_unk00933160 = 512;
i32 g_unk00933164 = 8;
i32 g_unk00933168 = 2;
i32 g_unk0093316c = 1024;
u32 GAMEPAD_LIFT = 8;
i32 g_unk00933174 = 64;
extern "C" {
    u32 g_unk00933178 = 64;
    u32 g_unk0093317c = 16;
}
f32 g_unk00933180 = 0.4f;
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

// TCS layout, from saga-pc legoapi/characters/motion/move.h. The tag is the Mac
// signatures' (GamePad_InputAngle).
struct GAMEPAD_s {                 // size 0x60
    struct FRAME_PAD *bound_pad;   // 0x00
    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c

    RUMBLE_PACKET_RESOURCE rumble; // 0x40

    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;

        struct {               // size 0x2
            u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
            u16 : 2;           // 0x5a:1
            u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 12;          // 0x5a:4
        };
    }; // 0x5a

    u8 pad_5c[4]; // 0x5c
};

struct PlayerObj005980b0 {
    u8 pad0[0x1114 - 0x0];
    GAMEPAD_s *pad;
};

extern f32 g_unk00a927cc[2];
extern f32 g_unk00a927c0[2];
extern u16 g_unk00a90fb0[2];
extern u16 g_unk00a927c8[2];

// from lb1 gameapi/gamepads_unk.cpp
f32 FUN_005980b0(PlayerObj005980b0 *object) {
    GAMEPAD_s *pad;
    i32 index;
    i32 current_delta;
    i32 previous_delta;
    if (object == (PlayerObj005980b0 *)Player[0]) {
        index = 0;
    } else if (object == (PlayerObj005980b0 *)Player[1]) {
        index = 1;
    } else {
        return 0.0f;
    }
    pad = object->pad;
    if (pad->input_magnitude != 0.0f && g_unk00a927cc[index] != 0.0f && g_unk00a927c0[index] != 0.0f) {
        current_delta = RotDiff(g_unk00a90fb0[index], pad->input_angle);
        previous_delta = RotDiff(g_unk00a927c8[index], g_unk00a90fb0[index]);
        i32 limit = pad->input_mode == 1 ? 0x6aaa : 0x2000;
        if ((current_delta < 0 && previous_delta < 0 && current_delta > -limit && previous_delta > -limit) ||
            (current_delta > 0 && previous_delta > 0 && current_delta < limit && previous_delta < limit)) {
            return (f32)(((f64)current_delta * (1.0 / 65536.0)) / FRAMETIME);
        }
    }
    return 0.0f;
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

// from lb1 gameapi/gamepads_unk.cpp
void PlayerRumblePulse(GAMEOBJECT *object) {
    FRAME_PAD *pad;
    if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        NewRumble(object->player.pad->bound_pad, 0.7f, 0);
        pad = object->player.pad->bound_pad;
        if (pad != NULL) {
            NuSound3AddRumble(pad, 0.1f, 0, 0.0f, 0.0f);
        }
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

typedef struct nupad_s {
    u8 pad0[0xa4 - 0x0];
} NUPAD;

struct Unk_GameObject112c {
    nupad_s *pad; // 0x0
    u8 pad4[0x5c - 0x4];
};

struct GameObject_s {
    u8 pad0[0x1fc - 0x0];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x9c5 - 0x200];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x1114 - 0x9c6];
    Unk_GameObject112c *p112c; // 0x1114
    u8 pad1118[0x15b0 - 0x1118];
};

extern "C" float NuFmod(float a, float b);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_00597fa0(f32 *v, f32 a) {
    NuVec4Set(v, a, a, a, a);
}

// from lb1 gameapi/gamepads_unk.cpp
void ConstantRumble(GameObject_s *object, float strength, float phase) {
    phase = NuFmod(phase + GameTimer.time_elapsed, 1.25f);
    f32 weight;
    if (phase < 1.0f) {
        weight = 1.0f - NuFabs(NuCosApprox(-(i32)(phase * -32768.0f)));
    } else {
        weight = 0.0f;
    }
    strength = weight * strength;
    if (object != 0) {
        if (object->b1fc & 0x80) {
            NewRumble(object->p112c->pad, strength, 0);
        }
    } else {
        NewRumbleAllPlayers(strength, 0.0f, 0, 0);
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

struct PlrB {
    char pad0[0x64];
    u32 flags64;
};

struct PlrA {
    char pad0[0x7c];
    u32 flags7c;
};

struct PlrView {
    char pad0[0x12c];
    PlrB *b;
    PlrA *a;
};

extern GAMEPAD_s GamePad[64];
extern "C" i32 LEGOMENU_NEWGAME;
extern "C" i32 LEGOMENU_CREDITS;
extern i32 NewMode;
extern i32 (*GamePads_IgnoreInputFn)(void);
extern i32 g_unk00ace8ec;

int CutScene_IsSkippable(struct CUTINFO_s *cut);
extern void *g_unk00ace880;

// from lb1 gameapi/gamepads_unk.cpp
void FUN_005986c0(i32 pad, PlrView *plr) {
    if (Paused != 0) {
        return;
    }
    i32 menu = GetMenuID();

    if (GamePad[pad].input_ready == 0) {
        return;
    }
    if ((GamePad[pad].bound_pad->flags & 4) != 0) {
        return;
    }
    if (LEGOMENU_NEWGAME != -1 && menu == LEGOMENU_NEWGAME) {
        return;
    }
    if (LEGOMENU_CREDITS != -1 && menu == LEGOMENU_CREDITS) {
        return;
    }
    if (NewMode != 0 || NewLData != 0) {
        return;
    }
    if (FadeSys.fade != 0.0f) {
        return;
    }
    if (GamePads_IgnoreInputFn != 0 && GamePads_IgnoreInputFn() != 0) {
        return;
    }
    if (MiniCutCam != 0 && MiniCutCam != 3) {
        return;
    }
    if (plr->a != 0 && (plr->a->flags7c & 2) != 0) {
        return;
    }
    if ((plr->b->flags64 & 0xe0) != 0) {
        return;
    }
    if (GetMenuID() != -1) {
        return;
    }
    if (CUTSTOPGAME != 0 && CutScene_IsSkippable((CUTINFO_s *)g_unk00ace880) == 0) {
        return;
    }
    if (g_unk00ace8ec != 0) {
        return;
    }
    PauseGame(pad);
}

void Unk_InlineUser_005986c0(i32 pad, PlrView *plr) {
    FUN_005986c0(pad, plr);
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

i32 PlayersDropInOut(void);
i32 NuPadGetPort(i32 i);
extern i32 g_unk00933c04;
extern "C" i32 g_unk009c439c;
extern i32 editor_active;
extern i32 GameMenuLevel;

struct GAMEMENU_s {
    i16 menu;
    u8 pad2[0xe0 - 2];
};

extern GAMEMENU_s g_unk00ad793c[];
extern i32 memcard_autosavestarted;
extern f32 memcard_autosavepostdelay;
extern f32 memcard_autosavepredelay;
extern i32 NetPaused;
extern i32 pause_i_pad;
extern f32 g_unk00ac16a0;
extern u32 PickupFlickerFrame;
extern "C" void ResumeGame(i32 play_sound);
extern "C" void RestoreOptions(void);

// from lb1 gameapi/gamepads_unk.cpp
void FUN_00598a70(WORLDINFO_s *world) {
    i32 input[2];
    i32 keyboard_port;
    i32 changed;
    i32 index;
    if (world == NULL) {
        world = WorldInfo_CurrentlyActive();
    }
    for (index = 0; index < 2; ++index) {
        input[index] = ReadPad(index);
    }
    keyboard_port = -1;
    if (NuPadGetPort(0) >= 10 && NuPadGetPort(0) < 14) {
        keyboard_port = 0;
    }
    if (NuPadGetPort(1) >= 10 && NuPadGetPort(1) < 14) {
        keyboard_port = 1;
    }
    changed = PlayersDropInOut();
    for (index = 0; index < 2; ++index) {
        GameObject_s *player = (GameObject_s *)Player[index];
        FRAME_PAD *pad = GamePad[index].bound_pad;
        if (GamePads_IgnoreInputFn != NULL && GamePads_IgnoreInputFn() != 0) {
            continue;
        }
        if (input[index] == 0 || input[index] == 1) {
            if (player != NULL && (player->b1fc & 0x80) && (MiniCutCam == 0 || MiniCutCam == 3)) {
                FUN_005986c0(index, (PlrView *)world);
            }
            continue;
        }
        if (changed) {
            continue;
        }
        if (player != NULL) {
            if (!(player->b1fc & 0x80)) {
                continue;
            }
            if (g_unk00933c04 != -1 && player->character_context == g_unk00933c04) {
                continue;
            }
        }
        i32 start = pad->digital_buttons_pressed & GAMEPAD_START;
        if (!start && GetMenuID() == -1) {
            if (keyboard_port >= 0) {
                if (NuKeyboard_db(1)) {
                    start = 1;
                    g_unk009c439c = 1;
                }
            } else if (NuKeyboard_db(1) || NuKeyboard_db(14) || NuKeyboard_db(197)) {
                start = 1;
                g_unk009c439c = 1;
            }
        }
        if (!start) {
            continue;
        }
        if (player == NULL || NewMode != 0 || NewLData != NULL || g_unk00ac16a0 != 0.0f || editor_active != 0 ||
            !(GameTimer.time_elapsed > 0.0f) || world == NULL || world->current_level == TITLES_LDATA) {
            continue;
        }
        if (Paused == 0 && g_unk00ad793c[GameMenuLevel].menu == -1 && g_unk00ace8ec == 0 &&
            (CUTSTOPGAME == 0 || CutScene_IsSkippable((CUTINFO_s *)g_unk00ace880) != 0) && MiniCutCam == 0 &&
            memcard_autosavestarted == 0 && !(memcard_autosavepostdelay > 0.0f) && !(memcard_autosavepredelay > 0.0f) &&
            PickupFlickerFrame > 0) {
            PauseGame((GAMEPAD_s *)player->p112c - GamePad);
            changed = 1;
        } else if ((Paused != 0 || NetPaused != 0) && (pause_i_pad == -1 || index == pause_i_pad)) {
            ResumeGame(1);
            RestoreOptions();
        }
    }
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

// from lb1 gameapi/screen_unk.cpp
void Unk_00598ea0(char *unused) {
}

// from lb1 legogame/levels_unk.cpp
void Unk_00598eb0(...) {
}
