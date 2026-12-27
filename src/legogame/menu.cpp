// legogame/menu.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "gameapi/edptl.h"
#include "gameframework/saveload.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/menu.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/hub.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/worldinfo.h"
#include "legogame/game.h"
#include "nu2api/PCInput.h"
#include "nu2api/nucore/nukeyboard.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvideo.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/nuwin32/Stubs.h"
#include "nu2api/nuwin32/d3dCore.h"
#include "nu2api/nuwin32/pcapi.h"
#include <stdio.h>
#include <string.h>
#include "legoapi/core/startup/text.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}

extern "C" {}
extern "C" {}
extern "C" {}

extern "C" { // GLOBAL: LEGOINDY 0x00916014
    extern f32 MenuSaveSlotsWidth;
    // GLOBAL: LEGOINDY 0x009c43b8
    extern f32 MenuSaveSlotsStepY;
}

extern "C" { // GLOBAL: LEGOINDY 0x00aab264
    i32 BonusWinFlag = 0;
    // GLOBAL: LEGOINDY 0x009c435c
    u32 MenuButtonHistory[15] = {0};
    // GLOBAL: LEGOINDY 0x009c43b8
    f32 MenuSaveSlotsStepY = 0;
    // GLOBAL: LEGOINDY 0x009c43cc
    i32 startnewgame_initiated = 0;
    // GLOBAL: LEGOINDY 0x009c43d0
    i32 startnewgame = 0;

    // FUNCTION: LEGOINDY 0x004b2150
    void MenuUpdateButtonHistory(void) {
        const i32 menu_id = GetMenuID();
        if (Paused != 0 || menu_id != -1) {
            memset(MenuButtonHistory, 0, sizeof(MenuButtonHistory));
        } else {
            /* F5 to F8 pick a command that this build no longer has: only the test for one is left at the end. */
            i32 command = 0;
            if (NuKeyboard_db(0x3f) != 0) {
                command = 1;
            }
            if (NuKeyboard_db(0x40) != 0) {
                command = 2;
            }
            if (NuKeyboard_db(0x41) != 0) {
                command = 3;
            }
            if (NuKeyboard_db(0x42) != 0) {
                command = 4;
            }
            const u32 buttons = GamePadStorage[0].buttons_pressed;
            if (buttons != 0) {
                for (i32 index = 14; index > 0; --index) {
                    MenuButtonHistory[index] = MenuButtonHistory[index - 1];
                }
                MenuButtonHistory[0] = buttons;
            }
            if (command == 0) {
                return;
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
extern "C" void DrawGameState(f32 x, f32 y, i32 highlight, i32 slot) {
    f32 spacing = (f32)(MENUDY * 0.75);
    f32 scale = (f32)(MenuTextScale * 0.75);
    char progress[32];
    char game_name[256];
    u8 red;
    u8 green;
    if (slot == -1) {
        NuStrCpy(game_name, TTab[dat_0088081c]);
    } else {
        sprintf(game_name, "%s %i", TTab[dat_00880820], slot + 1);
    }
    if (highlight != 0 && menu_flash != 0) {
        red = 0;
        green = 255;
    } else {
        red = 255;
        green = 0;
    }
    Text3DEx(game_name, x, (f32)(y - spacing * 1.5), 1.0f, scale, scale, scale, 0, red, green, 255, (u8)MenuA);
    if (slot == -1 || saveload_slotused[slot] != 0) {
        i32 completion = slot == -1 ? Game.completion_points : saveload_slotcode[slot];
        sprintf(progress, "%.1f%%", (f64)(completion * 100) / HubCompletionPoints);
        scale = (f32)(scale * 1.5);
        Text3DEx(progress, x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 255, 191, 0, (u8)MenuA);
    } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
        SmartTextEx(TTab[dat_008809ec], x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 0, 255, 0, 0.45f, 2, NULL, 0, MenuA);
    } else {
        SmartTextEx(TTab[dat_00880b0c], x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 255, 0, 0, 0.45f, 2, NULL, 0, MenuA);
    }
}

// FUNCTION: LEGOINDY 0x004b2620
static void DrawSaveSlotsImpl(MENU *menu, f32 y) {
    f32 width = MenuSaveSlotsWidth;
    f32 step_y = MenuSaveSlotsStepY;
    f32 x = (f32)(0.0f - (MenuSaveSlotsWidth + MenuSaveSlotsWidth) * 0.5);
    y = (f32)(y + (f64)0.3f);
    for (i32 slot = 0; slot < 6; ++slot) {
        if (slot == 3) {
            x = (f32)(0.0f - (width + width) * 0.5);
            y = (f32)(y - (f64)0.35f);
        }
        DrawGameState(x, y, menu->selected_row == menu->first_row && menu->selected_column == slot, slot);
        x += width;
        y += step_y;
    }
}

// FUNCTION: LEGOINDY 0x004b2720
extern "C" void DrawSaveSlots(MENU *menu, f32 y) {
    DrawSaveSlotsImpl(menu, y);
}

extern "C" {

    extern "C" {
        // from saga-pc legogame/menu.cpp
        // FUNCTION: LEGOINDY 0x004b2740
        static f32 OptionsMusicVolume(OPTIONSSAVE *options) {
            if (options->music_enabled == 0) {
                return 0.0f;
            }
            return GameGetMusicVolume(&TempOptions);
        }

#pragma inline_depth(0)

        f32 Unk_InlineUser_004b2740(OPTIONSSAVE *options) {
            return OptionsMusicVolume(options);
        }

#pragma inline_depth()
    }

    // from saga-pc legogame/menu.cpp
    // FUNCTION: LEGOINDY 0x004b2760
    static f32 ApplyOptionsMusicVolume(OPTIONSSAVE *options) {
        f32 volume = OptionsMusicVolume(options);
        legoSetMusicVolume(volume);
        return volume;
    }

    f32 Unk_InlineUser_004b2760(OPTIONSSAVE *options) {
        return ApplyOptionsMusicVolume(options);
    }

    // FUNCTION: LEGOINDY 0x004b27a0
    void MenuEnterOptions(MENU *menu) {
        i32 parent_menu;
        parent_menu = GetParentMenuID();
        if (parent_menu == MENU_PAUSE_MAIN || parent_menu == MENU_NEW_GAME) {
            TempOptions = Game.options_save;
        }
    }
}

extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x004b2ef0
    void MenuExitOptions(MENU *menu) {
        RestoreOptions();
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x004b3350
    void MenuEnterNewGame(MENU *menu) {
        if (MenuLoadOccurred == 0 && startnewgame_initiated == 0 && startnewgame == 0) {
            saveload_autosave = -1;
        }
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x004b39a0
    void MenuDrawSelectLanguage(MENU *menu) {
        for (i32 i = 0; i < LANGUAGECOUNT; ++i) {
            GameDrawMenuEntry(menu, Text_LanguageList[i].localized_name);
        }
    }
}
extern "C" {}
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00916014
    f32 MenuSaveSlotsWidth = 0.5f;

    // from lb1 legogame/unk_004b1dc0.cpp
    // FUNCTION: LEGOINDY 0x004b3f20
    void Unk_004b3f20(void) {
        PcControlDraw();
    }

    void Hub_UpdateKit(void);

    // from lb1 legogame/unk_004b1dc0.cpp
    // FUNCTION: LEGOINDY 0x004b5110
    void Unk_004b5110(void) {
        Hub_UpdateKit();
    }

    void FUN_00496130(MENU *menu);

    // from lb1 legogame/unk_004b1dc0.cpp
    // FUNCTION: LEGOINDY 0x004b5120
    void Unk_004b5120(MENU *menu) {
        FUN_00496130(menu);
    }

    // FUNCTION: LEGOINDY 0x004b5aa0
    void MenuUpdateBonusWin(MENU *menu) {
        if (menu->menu_time >= 5.0f) {
            CompleteLevel(WORLD);
        } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
            PlaySfx("Victory", NULL);
            BonusWinFlag = 1;
        }
    }

    // FUNCTION: LEGOINDY 0x004b5b10
    void MenuDrawBonusWin(MENU *unused0) {
        if (MenuStopDraw == 0) {
            i32 green;
            i32 red;
            char text[256];
            Text_MakeScore(1000000, text);
            red = 255;
            green = 191;
            if (menu_flash != 0) {
                red = 191;
                green = 143;
            }
            Text3D(text, 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0);
        }
    }

    // FUNCTION: LEGOINDY 0x004b5bd0
    void MenuUpdateBonusComplete(MENU *menu) {
        if (menu->menu_time >= 5.0f) {
            CompleteLevel(WORLD);
        } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
            PlaySfx("Victory", NULL);
            BonusWinFlag = 1;
        }
    }
}
void Text_SetLanguage(i32 language, i32 unused);

// FUNCTION: LEGOINDY 0x004b3950
void FUN_004b3950(MENU *menu) {
    if (menu->confirm_pressed || menu->time_04 >= 10.0f) {
        Text_SetLanguage(Text_LanguageList[menu->selected_item].language, 1);
        BackupMenu();
    }
}

extern f32 FRAMETIME;

extern struct FRAME_PAD **Game_NuPad;

// FUNCTION: LEGOINDY 0x004b3f30
// name is a pairing hint (saga-pc-guess): verify
void MenuUpdateControlSetup(MENU *) {
    i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
    if (DropInConfigurationPlayer >= 0) {
        if (result == 3) {
            DropInPendingPlayer = DropInConfigurationPlayer;
            DropInConfigurationPlayer = -1;
            ResumeGame(0);
        } else if (result == 2) {
            NuPadMapPlayerToPort(DropInConfigurationPlayer, -1);
            DropInConfigurationPlayer = -1;
            ResumeGame(0);
        }
    } else if (!result) {
        BackupMenu();
    }
}

MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

extern struct FRAME_PAD **g_unk00a90fb4;

// FUNCTION: LEGOINDY 0x004b4000
void MenuUpdateSelectControls(MENU *unused0) {
    i32 result = PcControlUpdate(g_unk00a90fb4[0], g_unk00a90fb4[1], FRAMETIME);
    if (result == 2) {
        BackupMenu();
    } else if (result == 3) {
        BackupMenu();
        NewMenuBatte(1, saveload_savepresent != 0, -1);
    }
}

extern i16 g_unk009c5258;

extern i16 g_unk009c5248;

extern i32 g_unk00ad8258;

extern u8 g_unk009c43ac;

extern u8 g_unk00916009;

extern u8 g_unk00916008;

extern u32 g_unk00acc8a4;

extern f32 g_unk0096f8a4;

extern f32 g_unk0096f8ac;

extern f32 g_unk00acc8a8;

extern i16 g_unk009c5224;

extern i32 g_unk00ad821c;

// FUNCTION: LEGOINDY 0x004b47c0
void MenuDrawPauseRestart(MENU *menu) {
    if (g_unk00ad821c == 0) {
        SmartTextEx(TTab[g_unk009c5224], g_unk00acc8a8, (f32)(menu->draw_y - g_unk0096f8ac * 1.5), 1.0f, g_unk0096f8a4, g_unk0096f8a4,
                    g_unk0096f8a4, g_unk00acc8a4, g_unk00916008, g_unk00916009, g_unk009c43ac, 1.7f, 1, 0, 0, g_unk00ad8258);
    }
    GameDrawMenuEntry(menu, TTab[g_unk009c5248]);
    GameDrawMenuEntry(menu, TTab[g_unk009c5258]);
}

// GLOBAL: LEGOINDY 0x00933128
extern i32 g_unk00933128;
// GLOBAL: LEGOINDY 0x0093312c
extern i32 g_unk0093312c;
// GLOBAL: LEGOINDY 0x00933130
extern i32 g_unk00933130;
// GLOBAL: LEGOINDY 0x00933134
extern i32 g_unk00933134;
// The pad buttons of a cheat sequence; nothing reads it.
// GLOBAL: LEGOINDY 0x009c43e8
u32 g_unk009c43e8[15] = {
    g_unk00933134, g_unk00933130, g_unk00933130, g_unk00933128, g_unk00933128, g_unk00933128, g_unk0093312c, g_unk0093312c,
    g_unk0093312c, g_unk0093312c, g_unk00933134, g_unk00933134, g_unk00933134, g_unk00933134, g_unk00933134,
};

// `dynamic initializer for 'g_unk009c43e8'' is byte-exact at 0x00818830, but not annotated: the linker groups initializers
// after all other code, which tools/manifest.py's layout check has no rule for.
