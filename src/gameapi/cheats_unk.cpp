// gameapi/cheats_unk.cpp: ported from lb1.
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
f32 g_unk00935410 = 0.15f;
f32 g_unk00935414 = 0.6f;

typedef struct CHEATENTRY_s {
    CHEAT_s *cheat; // 0x00
    i32 price;      // 0x04
    char code[7];   // 0x08
    i8 b0f;         // 0x0f
    char *name;     // 0x10
    u8 enabled;     // 0x14
    i8 b15;         // 0x15
    u8 pad16[2];
} CHEATENTRY_s;

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 flags;            // 0x0c
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;
extern i32 ONEPLAYERPOWERUPS;
static f32 Cheat_PowerUpTime;
extern "C" i32 VehicleArea;

void Cheats_SetFlags(void);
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

extern "C" i32 AREACOUNT;

// from lb1 gameapi/cheats_unk.cpp
void Cheat_SetArea(i32 cheat, i32 area_id) {
    if (cheat >= 0 && cheat < CheatSystem->cheats_count && area_id >= 0 && area_id < AREACOUNT) {
        CheatSystem->cheats[cheat].b0f = area_id;
        CheatSystem->cheats[cheat].b15 = CheatSystem->i08;
        CheatSystem->i08++;
    }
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

typedef struct MENU_s {
    u8 pad0[0xa];
    i16 selected_row; // 0x0a
    u8 padc[0x34 - 0xc];
    i32 i34; // 0x34
    u8 pad38[0x64 - 0x38];
    i32 i64; // 0x64
    i32 i68; // 0x68
    u8 pad6c[0x90 - 0x6c];
    f32 item_scale; // 0x90
    f32 draw_x;     // 0x94
    f32 draw_y;     // 0x98
} MENU;

extern "C" i32 BonusArea;
extern "C" i32 MenuSFX;
i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern "C" void BackupMenu(void);
extern "C" i32 GameAudio_GetSfxId(i32 sfx);

static inline u32 Cheat_HasFlag(i32 cheat, u32 flags) {
    if (cheat >= 0 && cheat < CheatSystem->cheats_count) {
        return CheatSystem->cheats[cheat].cheat->flags & flags;
    }
    return 0;
}

void MenuUpdateExtras(MENU *menu) {
    if (menu->i64 != 0) {
        i32 i = menu->i34;
        if (CheatUnlocked(i) && !(BonusArea != 0 && Cheat_HasFlag(i, 0x200000))) {
            CHEAT_s *cheat = CheatSystem->cheats[i].cheat;
            Cheat_SetOn(cheat, !Cheat_IsOn(cheat), 1);
            GameAudio_PlaySfx(0x39, 0, 0, 0);
        } else {
            GameAudio_PlaySfx(0x3b, 0, 0, 0);
        }
    } else if (menu->i68 != 0) {
        BackupMenu();
        MenuSFX = GameAudio_GetSfxId(0x3a);
    }
}

struct menu_s {
    f32 menu_time;            // 0x00
    f32 time_4;               // 0x04
    i16 selected_column;      // 0x08
    i16 selected_row;         // 0x0a
    i16 first_column;         // 0x0c
    i16 first_row;            // 0x0e
    i16 last_column;          // 0x10
    i16 last_row;             // 0x12
    i16 menu;                 // 0x14
    i8 previous_menu;         // 0x16
    i8 flags_17;              // 0x17
    f32 transition_time;      // 0x18
    f32 transition_duration;  // 0x1c
    f32 repeat_up_time;       // 0x20
    f32 repeat_down_time;     // 0x24
    f32 repeat_left_time;     // 0x28
    f32 repeat_right_time;    // 0x2c
    u8 repeat_up_count;       // 0x30
    u8 repeat_down_count;     // 0x31
    u8 repeat_left_count;     // 0x32
    u8 repeat_right_count;    // 0x33
    i32 selected_item;        // 0x34
    i32 selected_item_column; // 0x38
    i32 previous_item;        // 0x3c
    u32 buttons_held;         // 0x40
    u32 buttons_pressed;      // 0x44
    i32 column_count;         // 0x48
    i32 row_count;            // 0x4c
    i32 enter_state;          // 0x50
    i32 up_pressed;           // 0x54
    i32 down_pressed;         // 0x58
    i32 left_pressed;         // 0x5c
    i32 right_pressed;        // 0x60
    i32 confirm_pressed;      // 0x64
    i32 cancel_pressed;       // 0x68
    i32 up_held;              // 0x6c
    i32 down_held;            // 0x70
    i32 left_held;            // 0x74
    i32 right_held;           // 0x78
    u32 start_pressed;        // 0x7c
    u32 select_pressed;       // 0x80
    u32 action_04_pressed;    // 0x84
    u32 action_08_pressed;    // 0x88
    i32 draw_item;            // 0x8c
    f32 item_scale;           // 0x90
    f32 draw_x;               // 0x94
    f32 draw_y;               // 0x98
    f32 draw_z;               // 0x9c
    f32 draw_offset;          // 0xa0
    f32 centre_offset;        // 0xa4
    u8 reserved_a8[4];        // 0xa8
    i32 paused;               // 0xac
    i32 state_b0;             // 0xb0
    i32 state_b4;             // 0xb4
    i32 state_b8;             // 0xb8
    i32 state_bc;             // 0xbc
    i32 state_c0;             // 0xc0
    f32 *item_offsets;        // 0xc4
    f32 item_offset_scale;    // 0xc8
    u8 unknown_00cc[4];       // 0xcc
    f32 item_scale_x;         // 0xd0
    f32 item_spacing;         // 0xd4
    i32 input_disabled;       // 0xd8
    i32 state;                // 0xdc
};

extern f32 MENUDY;
extern AREASAVE_s *Game_AreaSave;
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern i16 *g_unk00a902d4;
extern char **TTab;
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
extern "C" void NuStrCat(char *str, const char *ext);
extern i16 *g_unk00a902d8;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i16 *g_unk00a902dc;
extern i16 *g_unk00a902e0;
extern i16 *g_unk00a902e4;
extern "C" f32 dme_sy;
extern u8 dme_r;
extern u8 dme_g;
extern u8 dme_b;
extern "C" i32 dme_rgb;

// from lb1 nu2api/numath/nuinline_scalar_unk.h
static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern "C" i32 dme_align;
extern i32 PauseMenus_Align;
extern "C" f32 PauseMenus_X;
void DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
extern "C" i32 MenuA;

// from lb1 gameapi/cheats_unk.cpp
void MenuDrawExtras(MENU *menu) {
    char text[256];
    char number[64];
    menu->draw_y = -menu->selected_row * MENUDY * menu->item_scale;
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        f32 alpha;
        CHEAT_s *cheat = CheatSystem->cheats[i].cheat;
        if (!CheatUnlocked(i) && CheatSystem->cheats[i].b0f != -1 && !(Game_AreaSave[CheatSystem->cheats[i].b0f].flags7 & 1)) {
            alpha = 0.5f;
            NuStrCpy(text, g_unk00a902d4 ? TTab[*g_unk00a902d4] : "Power Brick");
            NuSPrintf(number, " %i: ", CheatSystem->cheats[i].b15 + 1);
            NuStrCat(text, number);
            NuStrCat(text, g_unk00a902d8 ? TTab[*g_unk00a902d8] : "Locked");
        } else {
            if ((CheatUnlocked(i) || (CheatSystem->cheats[i].cheat->flags & 0x1000000) != 0) &&
                (CheatSystem->cheats[i].cheat->flags & 0x2000000) == 0 && !Cheat_HasFlag(i, 0x4000000)) {
                alpha = 1.0f;
                if (Cheat_IsOn(cheat)) {
                    NuStrCpy(number, g_unk00a902dc ? TTab[*g_unk00a902dc] : "On");
                } else {
                    NuStrCpy(number, g_unk00a902e0 ? TTab[*g_unk00a902e0] : "Off");
                }
                if (BonusArea && Cheat_HasFlag(i, 0x200000)) {
                    alpha = 0.5f;
                }
            } else if (!Cheat_HasFlag(i, 0x2000000) && !Cheat_HasFlag(i, 0x4000000)) {
                alpha = 0.5f;
                NuStrCpy(number, g_unk00a902e4 ? TTab[*g_unk00a902e4] : "Available To Buy");
            }
            if (!Cheat_HasFlag(i, 0x2000000) && !Cheat_HasFlag(i, 0x4000000)) {
                NuSPrintf(text, "%s: %s", TTab[*cheat->text_id], number);
            }
        }
        dme_sy = menu->item_scale;
        if ((CheatSystem->cheats[i].cheat->flags & 0x1000000) != 0) {
            dme_r = 0xbf;
            dme_g = 0;
            dme_b = 0x7f;
            dme_rgb = 1;
        } else if (CheatSystem->cheats[i].b0f != -1) {
            dme_r = 0xdf;
            dme_g = 0x3f;
            dme_b = 0;
            dme_rgb = 1;
        }
        f32 magnitude = NuFabs(menu->draw_y);
        if (magnitude > g_unk00935410) {
            if (magnitude > g_unk00935414) {
                alpha = 0.0f;
            } else {
                alpha *= 1.0f - (magnitude - g_unk00935410) / (g_unk00935414 - g_unk00935410);
            }
        }
        if (Paused) {
            dme_align = PauseMenus_Align;
            menu->draw_x = PauseMenus_X;
        }
        if (!Cheat_HasFlag(i, 0x2000000) && !Cheat_HasFlag(i, 0x4000000)) {
            DrawMenuEntryEx(menu, text, (u8)(MenuA * alpha));
        }
    }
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
