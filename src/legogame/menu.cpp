// legogame/menu.cpp: from saga-pc's file of that name.
#include <new>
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
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
void NuPadSetConnected(i32 port, char connected);

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    u8 g_unk00916008[8] = {255, 191, 191, 95, 128, 255, 31, 128};
    f32 g_unk0091601c = 1.5f;
    i32 g_unk00916020 = -1;
    f32 g_unk00916024 = 0.225f;
    f32 g_unk00916028 = 0.225f;
    f32 g_unk0091602c = -0.5f;
    f32 g_unk00916030 = -0.575f;
    f32 g_unk00916034 = -0.175f;
    f32 g_unk00916038 = -0.275f;
    f32 g_unk0091603c = -0.375f;
}

extern "C" {}

extern "C" {}
extern "C" {}
extern "C" {}

extern "C" {
    extern f32 MenuSaveSlotsWidth;
    extern f32 MenuSaveSlotsStepY;
}

extern "C" {
    i32 BonusWinFlag = 0;
    u32 MenuButtonHistory[15] = {0};
    f32 MenuSaveSlotsStepY = 0;
    i32 startnewgame_initiated = 0;
    i32 startnewgame = 0;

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

extern i16 g_unk009c5200;
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
extern i16 g_unk009c5204;
// The original passes the colours as bytes (no zero extension).
typedef void (*Unk004b21f0TextFn)(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);
extern "C" i32 HubCompletionPoints;
extern i16 g_unk009c53ec;
extern i16 g_unk009c550c;

// from lb1 legogame/unk_004b18d0.cpp
void DrawGameState(f32 x, f32 y, i32 highlight, i32 slot) {
    f32 spacing = (f32)(MENUDY * 0.75);
    f32 scale = (f32)(MenuTextScale * 0.75);
    char progress[32];
    char game_name[256];
    u8 red;
    u8 green;
    u8 blue;
    if (slot == -1) {
        NuStrCpy(game_name, TTab[g_unk009c5200]);
    } else {
        ((i32(*)(char *dest, const char *format, ...))NuSPrintf)(game_name, "%s %i", TTab[g_unk009c5204], slot + 1);
    }
    if (highlight != 0 && menu_flash != 0) {
        red = MENUFLASH0R;
        green = MENUFLASH0G;
        blue = MENUFLASH0B;
    } else {
        red = MENUFLASH1R;
        green = MENUFLASH1G;
        blue = MENUFLASH1B;
    }
    ((Unk004b21f0TextFn)Text3DEx)(game_name, x, (f32)(y - spacing * 1.5), 1.0f, scale, scale, scale, 0, red, green, blue, (u8)MenuA);
    if (slot == -1 || saveload_slotused[slot] != 0) {
        i32 completion = slot == -1 ? Game.completion_points : saveload_slotcode[slot];
        ((i32(*)(char *dest, const char *format, ...))NuSPrintf)(progress, "%.1f%%", (f64)(completion * 100) / HubCompletionPoints);
        scale = (f32)(scale * 1.5);
        Text3DEx(progress, x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, MENUENTRYR, MENUENTRYG, MENUENTRYB, (u8)MenuA);
    } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
        SmartTextEx(TTab[g_unk009c53ec], x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 0, 0xff, 0, 0.45f, 2, 0, 0, MenuA);
    } else {
        SmartTextEx(TTab[g_unk009c550c], x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, MENUWARNR, MENUWARNG, MENUWARNB, 0.45f,
                    2, 0, 0, MenuA);
    }
}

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

extern "C" void DrawSaveSlots(MENU *menu, f32 y) {
    DrawSaveSlotsImpl(menu, y);
}

extern "C" {

    extern "C" {
        // from saga-pc legogame/menu.cpp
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
    static f32 ApplyOptionsMusicVolume(OPTIONSSAVE *options) {
        f32 volume = OptionsMusicVolume(options);
        legoSetMusicVolume(volume);
        return volume;
    }

    f32 Unk_InlineUser_004b2760(OPTIONSSAVE *options) {
        return ApplyOptionsMusicVolume(options);
    }

    void MenuEnterOptions(MENU *menu) {
        i32 parent_menu;
        parent_menu = GetParentMenuID();
        if (parent_menu == MENU_PAUSE_MAIN || parent_menu == MENU_NEW_GAME) {
            TempOptions = Game.options_save;
        }
    }

    extern "C" f32 FRAMETIME;
    extern i32 g_unk009c43bc;
    extern i32 g_unk00ad511c;
    extern i32 g_unk009207e0;
    extern i32 g_unk009cc2fc;
    extern "C" i32 pause_i_pad;
    extern "C" int memcmp(const void *a, const void *b, unsigned int n);
    extern "C" MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

    struct PCSettingsManager {
        u8 pad0[0x43c];
        i32 sfx_volume;    // 0x43c
        i32 music_volume;  // 0x440
        i32 master_volume; // 0x444
        u8 music_enabled;  // 0x448

        void SetVolumes(i32 sfx, i32 second, i32 third, i32 enabled) {
            sfx_volume = sfx;
            music_volume = second;
            master_volume = third;
            music_enabled = enabled;
        }

        void FUN_0051ca30();
    };

    extern PCSettingsManager g_PCSettings;

    static inline i32 GetWidescreenMode(void) {
        return g_unk009207e0 == 3 ? g_unk009cc2fc : g_unk009207e0;
    }

    // from lb1 batman/unk_004b18d0.cpp
    void FUN_004b27f0(MENU *menu) {
        OPTIONSSAVE *options = &TempOptions;

        GameSetSoundVolume(options);
        if (*(LEVELDATA **)((char *)WORLD + 0x12c) == TITLES_LDATA) {
            f64 volume = (options->music_enabled == 0 ? 0.0f : GameGetMusicVolume(&TempOptions));
            legoSetMusicVolume(volume);
        } else {
            GameSetMusicVolume(options);
        }

        g_unk0091601c -= FRAMETIME;
        if (g_unk0091601c <= 0.0f) {
            g_unk0091601c += 1.5;
            g_unk009c43bc++;
            if (g_unk009c43bc == 1) {
                g_unk009c43bc = 0;
            }
        }

        if (menu->cancel_pressed != 0) {
            BackupMenu();
            MenuSFX = GameAudio_GetSfxId(0x3a);
        } else if (menu->selected_item == 0) {
            menu->selected_item_column = options->master_volume;
            if (menu->left_pressed != 0 && options->master_volume > 0) {
                --options->master_volume;
            } else if (menu->right_pressed != 0 && options->master_volume < 10) {
                ++options->master_volume;
            }
        } else if (menu->selected_item == 1) {
            if (menu->confirm_pressed != 0) {
                options->music_enabled = options->music_enabled == 0;
                MenuSFX = GameAudio_GetSfxId(0x39);
            }
        } else if (menu->selected_item == 2) {
            if (menu->confirm_pressed != 0) {
                NewMenuBatte(0x17, 0, -1);
            }
        } else if (menu->selected_item == 3 && menu->confirm_pressed != 0) {
            NewMenuBatte(0x401, 0, -1);
        } else if (menu->selected_item == 4 && menu->confirm_pressed != 0) {
            NewMenuBatte(0x402, 0, -1);
        } else if (menu->selected_item == 5 && menu->confirm_pressed != 0) {
            i32 sound = GameAudio_GetSfxId(memcmp(options, &Game.options_save, 13) == 0 ? 0x3a : 0x39);
            Game.options_save = *options;
            g_unk00ad511c = TempOptions.rumble[pause_i_pad] == 0;
            g_PCSettings.sfx_volume = TempOptions.sound_volume;
            g_PCSettings.music_volume = TempOptions.music_volume;
            g_PCSettings.master_volume = TempOptions.master_volume;
            g_PCSettings.music_enabled = TempOptions.music_enabled != 0;
            g_PCSettings.FUN_0051ca30();
            BackupMenu();
            MenuSFX = sound;
        }

        Game.options_save.widescreen = GetWidescreenMode() != 0;
        TempOptions.widescreen = GetWidescreenMode() != 0;
    }

    extern i16 tOPT_EXTRA;
    extern i32 g_pcStringsInit;
    void PCInitStrings(void);
    extern const char *g_pcStringTable[40];
    extern "C" int memcmp(const void *a, const void *b, unsigned int n);

    // from lb1 legogame/unk_004b18d0.cpp
    void MenuDrawOptions(MENU *menu) {
        char text[256];
        i32 changed;
        menu->item_scale = 1.0f;

        NuSPrintf(text, "%s: %i/%i", TTab[tAUDIOVOLUME], TempOptions.master_volume, 10);
        dme_sy = menu->item_scale;
        GameDrawMenuEntry(menu, text);

        NuStrCpy(text, TTab[tMUSIC]);
        NuStrCat(text, ": ");
        NuStrCat(text, TempOptions.music_enabled != 0 ? TTab[tON] : TTab[tOFF]);
        dme_sy = menu->item_scale;
        GameDrawMenuEntry(menu, text);

        GameDrawMenuEntry(menu, TTab[tOPT_EXTRA]);
        if (g_pcStringsInit == 0) {
            PCInitStrings();
        }
        GameDrawMenuEntry(menu, (char *)g_pcStringTable[18]);
        if (g_pcStringsInit == 0) {
            PCInitStrings();
        }
        GameDrawMenuEntry(menu, (char *)g_pcStringTable[29]);

        changed = memcmp(((char *)&(*(i32 *)((u8 *)(&TempOptions) + 0x0))), &Game.options_save, 13) != 0;
        if (menu->selected_row != menu->draw_item && changed && menu_flash != 0) {
            text[0] = '\0';
        } else if (changed) {
            NuStrCpy(text, TTab[tACCEPT]);
        } else {
            NuStrCpy(text, TTab[tBACK]);
        }
        dme_sy = menu->item_scale;
        GameDrawMenuEntry(menu, text);
    }

    i32 NuSPrintf(char *dest, const char *format, ...);
    extern i16 tOPT_EXTRA;
    extern i32 g_pcStringsInit;
    void PCInitStrings(void);
    extern const char *g_pcStringTable[40];
    extern "C" int memcmp(const void *a, const void *b, unsigned int n);
    struct GAMESAVE_s;
    extern GAMESAVE_s *Game_;
}

void FinishLoop(i32 frames);

extern "C" {
    void MenuExitOptions(MENU *menu) {
        RestoreOptions();
    }

    struct OPTIONSSAVE_s {
        union {
            i32 field_0;

            struct {
                u8 pad0_3[0x3];
                u8 sfx_volume;
            };
        };

        u8 music_volume;
        u8 master_volume;
        u8 music_enabled;
        u8 pad7[0xb - 0x7];
        u8 widescreen;
        u8 brightness;
        u8 padd[0xf - 0xd];
    };

    extern i32 g_unk009c4230;
    extern f32 g_unk009cace4;
    extern "C" f32 FRAMETIME;
    extern f32 g_unk009cadec;
    extern i32 g_unk00a28b4c;
    void FUN_0055acd0(void);
    i32 FUN_00674a00(const char *name, void *buffer, void **end, f32 frameTime, i32 (*callback)(void), f32 volume, i32 flag);

    struct Unk004b2f00Trailer {
        char *name;
        i32 unk4;
    };
    struct Trailer004b01d0;
    extern Trailer004b01d0 g_unk00936e80[];
    extern i32 g_unk009cae68;
    extern variptr_u characterbuffer_ptr;
    extern variptr_u characterbuffer_end;
    extern f32 g_unk00a95fe4;

    struct Unk004b2a10CutObj {
        char pad0[0x88];
        u8 flags; // 0x88
        char pad89[0x90 - 0x89];
        f32 speed; // 0x90
        char pad94[4];
        f32 rate; // 0x98
    };

    struct CUTINFO_s {
        f32 previous_frame;
        Unk004b2a10CutObj *object; // 0x4
        char pad8[0x54 - 8];
        f32 speed; // 0x54
        f32 time;  // 0x58
        char pad5c[4];
        f32 frames; // 0x60
    };

    CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
    struct Unk5a08a0Obj;
    struct Unk5a0960Flag;
    void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);

    struct TrailerEntry {
        char *name;
        i16 *text_id;
        i32 unk8;
    };

    extern TrailerEntry g_unk00915eb4[];
    extern f32 g_unk009c4350;
    extern f32 newgamealpha;
    extern i32 g_unk009c43d4;
    extern f32 g_unk00a90c2c;
    extern i32 NOSOUND;
    void FUN_00551170(void);
    void FUN_0064eb00(char *name, variptr_u *buffer, variptr_u *buffer_end, f32 f, i32 a, f32 volume);

    // from lb1 legogame/unk_004b18d0.cpp
    static i32 FUN_004b2f00(MENU *menu) {
        f32 music_volume;
        if (((u8 *)&Game)[0xa] == 0) {
            music_volume = 0.0f;
        } else {
            music_volume = GameGetMusicVolume((OPTIONSSAVE *)((char *)&TempOptions));
        }
        if (g_unk009c4230 != 0) {
            if (g_unk009c4230 == 1) {
                if (g_unk009c4350 > 0.0f) {
                    g_unk009c4350 -= FRAMETIME;
                } else {
                    newgamealpha += FRAMETIME * 2.0f;
                    if (newgamealpha > 1.0f) {
                        newgamealpha = 1.0f;
                        g_unk009c4230 = 0;
                    }
                }
            } else if (g_unk009c4350 > 0.0f) {
                music_volume = 0.0f;
                g_unk009c4350 -= FRAMETIME;
                if (g_unk009c4350 <= 0.0f) {
                    if (NOSOUND == 0) {
                        music_man.StopAll(0);
                        MusicClearAll();
                        FUN_00551170();
                    }
                    FUN_0064eb00(g_unk00915eb4[g_unk009c43d4].name, &characterbuffer_ptr, &characterbuffer_end, g_unk00a90c2c, 0,
                                 (f32)(((u8 *)&Game)[9] / 10.0));
                    FinishLoop(2);
                    g_unk009c43d4 = 0;
                    ResetTimer(&GameTimer, 0.0f);
                    menu->menu_time = 0.0f;
                    menu->time_04 = 0.0f;
                    if (GetMenuID() == 1) {
                        BackupMenu();
                    }
                    newgamealpha = 0.0f;
                    g_unk009c4230 = 1;
                    g_unk009c4350 = 0.5f;
                    if (NOSOUND == 0 && NOMUSIC == 0) {
                        music_man.StopAll(0);
                        GamePlayMusic(*(LEVELDATA **)((char *)WORLD + 0x12c), 0, (OPTIONSSAVE *)((u8 *)&Game + 4));
                    }
                }
            } else if (g_unk009c4230 == 2) {
                newgamealpha -= FRAMETIME * 2.0f;
                if (newgamealpha <= 0.0f) {
                    newgamealpha = 0.0f;
                    g_unk009c4350 = 0.1f;
                }
                music_volume *= newgamealpha;
            }
            legoSetMusicVolume(music_volume);
            return 1;
        }
        legoSetMusicVolume(music_volume);
        return 0;
    }

    i32 Unk_InlineUser_004b2f00(MENU *menu) {
        return FUN_004b2f00(menu);
    }

    extern struct TIMER_s g_unk00a90c38;

    struct Unk004b3200Opts {
        u8 gap0[0xb - 0x0];
        u8 flag;
    };

    extern OPTIONSSAVE_s *Game_OptionsSave;
    extern f32 g_unk009c43dc;
    extern f32 g_unk009c43d8;
    extern i16 g_unk009c520c;
    extern f32 newgamealpha;
    extern GIZMOBLOWUP_s *g_unk009c32f0[9];
    extern f32 g_unk009c3318;

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b3200(void) {
        f32 v[3]; // v[2] pulse, v[0] and v[1] the two screen offsets
        v[2] = NuSinApprox((i32)(NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.25f) * 4.0 * 65536.0)) * 0.25 + 0.75;
        v[0] =
            ((Unk004b3200Opts *)Game_OptionsSave != 0 && ((Unk004b3200Opts *)Game_OptionsSave)->flag != 0) ? g_unk009c43dc : g_unk009c43d8;
        v[1] =
            ((Unk004b3200Opts *)Game_OptionsSave != 0 && ((Unk004b3200Opts *)Game_OptionsSave)->flag != 0) ? g_unk00916028 : g_unk00916024;
        SmartTextEx(TTab[g_unk009c520c], v[1], v[0], 1.0f, 0.6f, 0.6f, 0.6f, 0, 0xff, 0xff, 0xff, 1.0f, 1, 0, 0,
                    (i32)(newgamealpha * 128.0 * v[2] * (*(f32 *)&g_unk009c32f0[8]) * g_unk009c3318));
    }

    void MenuEnterNewGame(MENU *menu) {
        if (MenuLoadOccurred == 0 && startnewgame_initiated == 0 && startnewgame == 0) {
            saveload_autosave = -1;
        }
    }

    struct SUPERCOUNTER;
    extern LEVELDATA *g_unk00acc930;
    extern LEVELDATA *g_unk00acc934;
    extern LEVELDATA *g_unk009c3884;
    extern i32 UsePlayerList;
    extern f32 g_unk009c43c8;
    extern "C" i32 newgamecam;
    extern i32 g_unk00933a90;
    extern u32 GAMEPAD_TOGGLELEFT;
    extern u32 g_unk0093313c;

    struct GAMEPAD_s {
        struct FRAME_PAD *bound_pad;
        u32 buttons_held;    // 0x4
        u32 buttons_pressed; // 0x8
        u32 left_held;       // 0xc
        u32 left_pressed;    // 0x10
        u8 pad14[0x24 - 0x14];
        u8 input_ready;
        u8 pad25[0x60 - 0x25];
    };

    extern "C" GAMEPAD_s GamePad[64];
    extern "C" u32 GAMEPAD_START;

    typedef struct PLAYERPROGRESS_s { // size 0x14
        i32 coins;                    // 0x00
        u16 helmet;                   // 0x04
        u8 active;                    // 0x06
        u8 weapon_out;                // 0x07
        u8 hitpoints;                 // 0x08
        u8 saved_hitpoints;           // 0x09
        u8 jump_variant;              // 0x0a
        u8 pad0b;
        f32 powerup_time;  // 0x0c
        i32 attract_count; // 0x10
    } PLAYERPROGRESS;

    extern "C" PLAYERPROGRESS PlayerProgress[8];
    extern "C" u32 GAMEPAD_DUP;
    extern "C" u32 GAMEPAD_DDOWN;
    extern "C" u32 GAMEPAD_DLEFT;
    extern "C" u32 GAMEPAD_DRIGHT;
    extern "C" i32 GAMEPAD_JUMP;
    extern "C" i32 GAMEPAD_ACTION;
    extern "C" i32 GAMEPAD_SPECIAL;
    extern "C" i32 GAMEPAD_TAG;
    extern "C" i32 GAMEDEMO;
    void Unk_005f8210();
    void SuperCounters_SetFromSave(SUPERCOUNTER *obj, u16 *mask, i32 n);
    extern SUPERCOUNTER *g_unk00aab334;
    void FUN_0042f130(void);

    static inline void StartNewGameCam(void) {
        g_unk009c43c8 = 0.0f;
        NewLData = g_unk00acc930;
        UsePlayerList = 2;
        newgamecam = 1;
    }

    // from lb1 batman/unk_004b18d0.cpp
    void FUN_004b3380(MENU *menu) {
        if (MenuLoadOccurred != 0) {
            MenuLoadOccurred = 0;
            NewLData = g_unk00acc934;
            UsePlayerList = 2;
            GameSetSoundVolume((OPTIONSSAVE *)((u8 *)&Game + 4));
            f32 volume = ((u8 *)&Game)[0xa] == 0 ? 0.0f : GameGetMusicVolume((OPTIONSSAVE *)((char *)&TempOptions));
            legoSetMusicVolume(volume);
            Unk_005f8210();
            newgamealpha = 0.0f;
            if (((u8 *)&Game)[0x10] > 20) {
                ((u8 *)&Game)[0x10] = 10;
            }
            f32 brightness = (f32)(((u8 *)&Game)[0x10] / 10.0);
            NuVideoSetBrightness(brightness);
            SuperCounters_SetFromSave(g_unk00aab334, (u16 *)((u8 *)&Game + 0x7f7c), 1);
            return;
        }
        if (FUN_004b2f00(menu)) {
            return;
        }
        if (menu->time_04 >= 30.0) {
            g_unk009c4230 = 2;
            return;
        }
        if (GameTimer.time_elapsed < 4.0f) {
            return;
        }

        for (i32 player = 0; player < 2; ++player) {
            if ((GamePad[player].buttons_held & GAMEPAD_START) != 0) {
                NuPadSetStatus(GamePad[player].bound_pad->device, 1);
            }
            if (GamePad[player].input_ready == 0 || (GamePad[player].bound_pad->flags & 4) == 0) {
                PlayerProgress[player].active = 0;
            } else if ((GamePad[player].buttons_held & (GAMEPAD_DUP | GAMEPAD_DDOWN | GAMEPAD_DLEFT | GAMEPAD_DRIGHT | GAMEPAD_START |
                                                        (*(u32 *)&GAMEPAD_JUMP) | (*(u32 *)&GAMEPAD_ACTION) | (*(u32 *)&GAMEPAD_SPECIAL) |
                                                        (*(u32 *)&GAMEPAD_TAG) | GAMEPAD_TOGGLELEFT | g_unk0093313c)) != 0 ||
                       (GamePad[player].left_held & (GAMEPAD_DUP | GAMEPAD_DDOWN | GAMEPAD_DLEFT | GAMEPAD_DRIGHT)) != 0) {
                PlayerProgress[player].active = 1;
            }
        }
        startnewgame = 0;
        if (startnewgame_initiated != 0) {
            startnewgame = 1;
            startnewgame_initiated = 0;
        }
        if (menu->confirm_pressed != 0 && startnewgame == 0) {
            MenuSFX = GameAudio_GetSfxId(0x39);
            i32 index = 1;
            if (menu->selected_item == 0) {
                if (GAMEDEMO == 0) {
                    NewMenu(0x3fe, -1, -1);
                    startnewgame_initiated = 1;
                } else {
                    startnewgame = 1;
                }
            } else {
                if (GAMEDEMO == 0) {
                    if (menu->selected_item == index++) {
                        NewMenu(0x3f4, -1, -1);
                        goto done;
                    }
                    if (g_unk00916020 != -1) {
                        if (menu->selected_item == index++) {
                            g_unk009c43d4 = g_unk00916020;
                            g_unk009c4230 = 2;
                            goto done;
                        }
                    }
                }
                if (menu->selected_item == index) {
                    NewMenu(4, -1, -1);
                } else if (menu->selected_item == ++index) {
                    if (GAMEDEMO != 0 && g_unk00933a90 != 0) {
                        GAMEDEMO = 2;
                        NewLData = g_unk009c3884;
                    } else {
                        NewMenu(0x405, -1, -1);
                    }
                }
            }
        }
    done:
        if (startnewgame != 0) {
            startnewgame = 0;
            FUN_0042f130();
            StartNewGameCam();
        }
    }

    extern f32 newgamealpha;
    extern i32 g_unk009c43c0;
    static f32 g_unk00916004 = -0.5f;
    void DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
    extern i32 GAMEDEMO;

    struct Unk00aca554Area {
        u8 gap0[0x78 - 0x0];
        i16 name;
        u8 gap7a[0xac - 0x7a];
    };

    struct Unk00ad11c0 {
        i32 unk00;
        i16 area; // 0x4
        char pad06[0x24 - 6];
        i16 area_24; // 0x24
        char pad26[0x66 - 0x26];
        i16 area_66; // 0x66
        char pad68[0xa4 - 0x68];
        i16 area_a4; // 0xa4
    };
    struct EDATA_s;
    extern EDATA_s *EDataList;
    extern i16 g_unk009c5208;
    extern i16 g_unk009c52e0;
    extern i16 g_unk009c593c;
    extern i16 g_unk009c5234;
    void FUN_004b3200(void);

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b3750(MENU *menu) {
        i32 menu_alpha = (i32)((f32)MenuA * newgamealpha);
        if (MenuLoadOccurred != 0 || g_unk009c43c0 != 0) {
            return;
        }
        f32 title_alpha;
        if (GameTimer.time_elapsed < 3.5) {
            title_alpha = 0.0f;
        } else if (GameTimer.time_elapsed < 4.0f) {
            title_alpha = NuSinApprox((i32)((GameTimer.time_elapsed - 3.5) * 16384.0 * 2.0));
        } else {
            title_alpha = 1.0f;
        }
        menu->draw_y = g_unk00916004 - menu->centre_offset;
        i32 alpha = (i32)((f32)menu_alpha * title_alpha);
        DrawMenuEntryEx(menu,
                        TTab[GAMEDEMO != 0 && EPISODECOUNT > 0 ? (i32)((Unk00aca554Area *)ADataList)[((Unk00ad11c0 *)EDataList)->area].name
                                                               : (i32)g_unk009c5208],
                        alpha);
        if (GAMEDEMO == 0) {
            DrawMenuEntryEx(menu, TTab[g_unk009c52e0], alpha);
        }
        if (GAMEDEMO == 0 && g_unk00916020 != -1) {
            DrawMenuEntryEx(menu, TTab[g_unk009c593c], alpha);
        }
        DrawMenuEntryEx(menu, TTab[g_unk009c5234], alpha);
        if (g_pcStringsInit == 0) {
            PCInitStrings();
        }
        DrawMenuEntryEx(menu, (char *)g_pcStringTable[1], alpha);
        if (GAMEDEMO != 0) {
            FUN_004b3200();
        }
    }

    void MenuDrawSelectLanguage(MENU *menu) {
        for (i32 i = 0; i < LANGUAGECOUNT; ++i) {
            GameDrawMenuEntry(menu, Text_LanguageList[i].localized_name);
        }
    }

    extern "C" i32 Menu_InSaveFlow;
    extern i32 g_unk00ad8244;
    extern i32 g_unk00995618;
    extern u32 g_unk00933154;
    i32 Unk_00496bd0();
    extern u8 g_unk009c4493;
    extern "C" i32 g_unk009c439c;

    struct GAMEMENU_s {
        u8 pad0[0x14 - 0x0];
        i16 menu; // 0x14
        u8 pad16[0xe0 - 0x16];
    };
    struct GameObject_s;
    extern "C" GameObject_s *Player[8];
    struct Unk_GameObject112c;
    struct GameObject_s;

    struct CUSTOMISERSLOT_s {
        u8 pad0[0x14 - 0x0];
        char name[0x20];   // 0x14
        u8 use_saved_name; // 0x34
        u8 b35;            // 0x35
        u8 b36;            // 0x36
        u8 b37;            // 0x37
    };

    struct MISSIONSAVE_s {
        f32 best_times[20]; // 0x00
        u8 completed[20];   // 0x50
    };

    extern "C" i32 readpads_always;
    extern "C" i32 editor_active;
    extern i32 g_unklb1x00935284;
    extern "C" i32 NewMode;
    i32 FUN_00696e30(u32 held, u32 pressed, u32 alternate_held, u32 alternate_pressed, f32 frametime, u32 select, u32 cancel, u32 start,
                     u32 back);
    extern u32 g_unk00933178;
    extern u32 g_unk0093317c;
    extern u32 g_unklb1x0095e754;
    extern i32 g_unk00accd60;
    extern i32 g_unk00acc7a8;

    // from lb1 batman/unk_004b18d0.cpp
    void FUN_004b39e0(GAMEPAD_s *pad, i32 check_buttons) {
        MENU *menu;
        i32 menu_id = GetMenuID();
        i32 menu_active;
        i32 both_pads;
        i32 second_active;
        i32 first_active;
        i32 previous_item;
        i32 previous_column;
        i32 result;
        i32 previous_menu;
        i32 widescreen;
        if (check_buttons != 0 && WORLD != 0) {
            MenuUpdateButtonHistory();
        }
        menu_active = GetMenuID() != -1;
        if (WORLD != 0 && (UAT(UAT(WORLD, 0x12c, char *), 0x64, u32) & 0x400) != 0) {
            menu_active = 1;
        }
        if (Unk_00496bd0() != 0) {
            menu_active = 0;
        }
        if (Menu_InSaveFlow != 0 || g_unk00ad8244 != 0) {
            menu_active = 1;
        }
        if (menu_active != 0) {
            if (g_unk009c4493 == 0) {
                TextInputSetKeyboardOverride(1);
                g_unk009c4493 = 1;
            }
        } else if (g_unk009c4493 != 0) {
            PcInput_SetCtrlStringPlayer(-1);
            TextInputSetKeyboardOverride(0);
            g_unk009c4493 = 0;
            g_unk009c439c = 0;
        }
        menu = (MENU *)&((struct GAMEMENU_s *)GameMenu)[GameMenuLevel];
        previous_menu = menu->menu;
        both_pads = 0;
        if ((Paused != 0 || NetPaused != 0) && pause_i_pad != -1) {
            pad = &GamePad[pause_i_pad];
        } else if (WORLD == 0) {
            both_pads = 1;
        } else if (menu_id != -1 && UAT(WORLD, 0x12c, LEVELDATA *) == TITLES_LDATA) {
            both_pads = 0;
        } else if ((menu_id == 0x14 && PlayerProgress->active != 0 && PlayerProgress[1].active != 0) ||
                   (Player[0] != 0 && (UAT(Player[0], 0x1fc, u32) & 0x80) != 0 && Player[1] != 0 &&
                    (UAT(Player[1], 0x1fc, u32) & 0x80) != 0)) {
            both_pads = 1;
        } else if (pad == GamePad) {
            if (UAT(WORLD, 0x12c, LEVELDATA *) == CREDITS_LDATA) {
                first_active = PlayerProgress->active;
                second_active = PlayerProgress[1].active;
                if (second_active != 0 && first_active == 0) {
                    pad = &GamePad[1];
                }
            } else if (Player[0] != 0 && Player[1] != 0) {
                first_active = (UAT(Player[0], 0x1fc, u32) >> 7) & 1;
                second_active = (UAT(Player[1], 0x1fc, u32) >> 7) & 1;
                if ((UAT(Player[0], 0x1f8, u32) & 0x40000) != 0) {
                    first_active = 0;
                }
                if ((UAT(Player[1], 0x1f8, u32) & 0x40000) != 0) {
                    second_active = 0;
                }
                if (second_active != 0 && first_active == 0) {
                    pad = UAT(Player[1], 0x1114, GAMEPAD_s *);
                }
            } else {
                first_active = 0;
                second_active = 0;
            }
            if (first_active == 0 && second_active == 0) {
                both_pads = 1;
                readpads_always = 1;
            }
            if (GameMenuLevel != 0) {
                if (first_active == 0 && both_pads == 0) {
                    PcInput_SetCtrlStringPlayer(1);
                } else {
                    PcInput_SetCtrlStringPlayer(0);
                }
            }
        }
        if (editor_active == 0) {
            widescreen = Game.options_save.widescreen;
            if (g_unk00995618 != 0 && saveload_status != 1) {
                loadsaveCallEachFrame();
                if (saveload_status == 1) {
                    Game.options_save.rumble[1] = 0;
                    Game.options_save.rumble[0] = 0;
                }
            } else {
                loadsaveCallEachFrame();
            }
            Game.options_save.widescreen = widescreen;
        }
        if (!(FadeSys.fade > 0.0f) && NewMode == 0 && NewLData == 0 && editor_active == 0) {
            u32 held;
            u32 pressed;
            u32 alternate_held;
            u32 alternate_pressed;
            if (menu_id == 1 && GameTimer.time_elapsed < 4.0f) {
                pressed = 0;
                held = 0;
                alternate_pressed = 0;
                alternate_held = 0;
            } else if (both_pads != 0) {
                held = GamePad->buttons_held | GamePad[1].buttons_held;
                pressed = GamePad->buttons_pressed | GamePad[1].buttons_pressed;
                alternate_held = GamePad->left_held | GamePad[1].left_held;
                alternate_pressed = GamePad->left_pressed | GamePad[1].left_pressed;
            } else {
                GAMEPAD_s *input = pad;
                held = input->buttons_held;
                pressed = input->buttons_pressed;
                alternate_held = input->left_held;
                alternate_pressed = input->left_pressed;
            }
            previous_item = menu->selected_item;
            previous_column = menu->selected_item_column;
            result = FUN_00696e30(held, pressed, alternate_held, alternate_pressed, FRAMETIME, g_unk00933178, g_unk0093317c, GAMEPAD_START,
                                  g_unk00933154);
            if (MenuSFX == -1 && menu->selected_item != -1 && menu->selected_item_column != -1 && previous_item != -1 &&
                previous_column != -1 && (menu->selected_item != previous_item || menu->selected_item_column != previous_column) &&
                GetMenuID() == menu_id) {
                GameAudio_PlaySfx(0x38, 0, 0, 0);
            }
            if (result == 1 && Paused != 0) {
                ResumeGame(1);
            }
        }
        if (previous_menu != -1 && NewLData != 0 && g_unk00accd60 == 0) {
            g_unk00acc7a8 = 1;
        }
    }

    void FUN_004b1c60();
    i32 Unk_00499190();
    extern u8 g_unk009caf28;
    extern "C" i32 g_unk009cae30;
    extern i32 g_unk0099e384;
    extern GAMEPAD_s GamePad[64];

    extern PLAYERPROGRESS PlayerProgress[8];

    struct Unk_GameObject112c {
        u8 pad0[0x5c - 0x0];
    };

    struct GameObject_s {
        u8 pad0[0x1f8 - 0x0];
        u32 flags1f8;
        u32 flags1fc;
        u8 pad200[0x1114 - 0x200];
        Unk_GameObject112c *p112c; // 0x1114
        u8 pad1118[0x1374 - 0x1118];

        union {
            u32 flags1410;

            struct {
                u32 : 6;
                u32 dont_move : 1;
                u32 dont_set_stopped : 1;
                u32 : 5;
                u32 doomed_take_damage : 1;
                u32 still_do_take_hit_anim : 1;
                u32 : 8;
                u32 b1410_25 : 1;
                u32 invulnerable : 1;
                u32 : 1;
                u32 not_with_party : 1;
            };
        }; // 0x1374

        u8 pad1378[0x15b0 - 0x1378];
    };

    extern GameObject_s *Player[8];
    extern i32 readpads_always;
    extern i32 editor_active;
    extern i32 g_unk00936284;
    extern i32 NewMode;
    i32 FUN_006bfaf0(u32 held, u32 pressed, u32 alternate_held, u32 alternate_pressed, f32 frametime, u32 select, u32 cancel, u32 start,
                     u32 back);
    extern u32 g_unk0095f778;
    extern u32 g_unk0095f77c;
    extern u32 g_unk0095f724;
    extern u32 g_unk0095f754;
    extern i32 g_unk00acafd0;
    extern i32 g_unk00aca570;
}

void PcControlInit(i32 count, i32 player, i32 resolve_bank);

void FUN_004b3ef0(menu_s *menu) {
    GameAudio_PlaySfx(0x39, 0, 0, 0);
    PcControlInit(2, -1, -1);
}

extern "C" {
    f32 g_unk00916010 = 0.5f;
    f32 MenuSaveSlotsWidth = 0.5f;
    const char *g_unk00916018 = "PickupCoinB";

    // from lb1 legogame/unk_004b1dc0.cpp
    void Unk_004b3f20(void) {
        PcControlDraw();
    }

    void Hub_UpdateKit(void);

    void Unk_004b4060(void) {
    }

    struct MenuPlayerSlot {
        u8 unk_00[6];
        u8 b6; // 0x06
        u8 unk_07[0x14 - 7];
    };

    extern MenuPlayerSlot g_unk00aadef0[8];
    void NuPadResetState(i32 pad);
    extern "C" void NuPadInit(void);

    void FUN_004b4070(void) {
        NuPadResetState(1);
        for (i32 i = 0; i < 8; i++) {
            g_unk00aadef0[i].b6 = 0;
        }
        NuPadInit();
    }

    i32 FUN_004b2a10(MENU *menu);
    void PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
    MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b40a0(MENU *menu) {
        i32 kind;
        i32 value;
        if (FUN_004b2f00(menu)) {
            return;
        }
        if (menu->menu_time >= 30.0) {
            g_unk009c4230 = 2;
            return;
        }
        if (!(GameTimer.time_elapsed >= 3.0f)) {
            return;
        }
        PcInput_SetCtrlStringPlayer(0);
        i32 port = PcInput_ScanForAnyInput(0, 26, &kind, &value, 1);
        if (port < 0) {
            return;
        }
        port = PcInput_RemapVirtualKeyboard(port, 0);
        NuPadMapPlayerToPort(0, port);
        NuPadSetConnected(port, 1);
        PcInput_SetCtrlStringPlayer(0);
        if (((char (*)(i32, i32, i32))PcInput_SelectConfiguration)(port, 0, -1)) {
            NewMenu(1, saveload_savepresent != 0, -1);
        } else {
            NewMenu(0x18, 0, -1);
        }
    }

    struct Unk004b2d90Opts {
        u8 gap0[0xb - 0x0];
        u8 flag;
    };

    extern u16 *g_txt_GEN_PCPRESSSTARTFE;
    extern f32 newgamealpha;
    void FUN_004b3200(void);

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b41a0(MENU *menu) {
        if (GameTimer.time_elapsed >= 3.0f && GameTimer.time_elapsed_mod_seconds < 0.666f) {
            f32 y = (Unk004b2d90Opts *)Game_OptionsSave != 0 && ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0 ? g_unk00916030
                                                                                                                 : g_unk0091602c;
            SmartTextEx((char *)g_txt_GEN_PCPRESSSTARTFE, 0.0f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, 255, 255, 255,
                        1.7f, 1, 0, 0, (i32)((f32)MenuA * newgamealpha));
        }
        if (GAMEDEMO != 0 && GameTimer.time_elapsed >= 3.0f) {
            FUN_004b3200();
        }
    }

    extern i32 Players_BothActive(void);
    extern "C" i32 g_unk009c439c;
    MENU *NewMenu(i32 menu_id, i32 menu_y, i32 unused);
    extern i32 GAMEDEMO;
    extern i32 SuperStory;

    extern GameObject_s *Player[8];
    void FUN_00429f70(i32 player, i32 resume, i32 quiet, i32 unused);

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b42c0(MENU *menu) {
        if (!menu->confirm_pressed) {
            return;
        }
        i32 both = Players_BothActive();
        if (g_unk009c439c) {
            both = 0;
        }
        MenuSFX = GameAudio_GetSfxId(0x39);
        i32 item = menu->selected_item;
        if (item == 0) {
            ResumeGame(1);
            return;
        }
        i32 next = 2;
        if (item == 1) {
            NewMenu(4, -1, -1);
            return;
        }
        if (!GAMEDEMO) {
            next = 3;
            if (item == 2) {
                if (SuperStory || ChallengeMode || Mission_Active(0)) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else {
                    NewMenu(5, -1, -1);
                }
                return;
            }
        }
        if (both) {
            i32 drop_item = next++;
            if (item == drop_item) {
                i32 player = -1;
                for (i32 i = 0; i < 8; ++i) {
                    if (((GameObject_s *)Player[i]) &&
                        ((GameObject_s *)Player[i])->p112c == (Unk_GameObject112c *)&GamePadStorage[pause_i_pad]) {
                        player = i;
                    }
                    if ((GameObject_s *)Player[i]) {
                        ((GameObject_s *)Player[i])->flags1410 &= ~0x800000u;
                    }
                }
                if (player != -1) {
                    FUN_00429f70(player, 1, 0, 0);
                }
                return;
            }
        }
        if (item == next) {
            NewMenu(6, CanSaveAndExit((WORLDINFO_s *)WORLD) != 0 ? 2 : 1, -1);
        }
    }

    extern i16 g_unk009c521c;
    extern i16 g_unk009c52f0;
    extern i16 g_unk009c5280;
    extern "C" i16 g_unk009c52d0;
    extern "C" i16 g_unk009c50d0;
    extern i16 g_unk009c5244;

    // from lb1 batman/unk_004b18d0.cpp
    void FUN_004b4530(MENU *menu) {
        i32 both = Players_BothActive();
        if (g_unk009c439c != 0) {
            both = 0;
        }
        dme_r = 0;
        dme_g = 0xff;
        dme_b = 0x3f;
        GameDrawMenuEntry(menu, TTab[g_unk009c521c]);
        GameDrawMenuEntry(menu, TTab[g_unk009c5234]);
        if (GAMEDEMO == 0) {
            if (SuperStory == 0 && ChallengeMode == 0 && (struct MISSIONDATA_s *)Mission_Active((struct mission_sys_s *)0) == 0) {
                GameDrawMenuEntry(menu, TTab[g_unk009c52f0]);
            } else {
                DrawMenuEntryEx(menu, TTab[g_unk009c52f0], (u8)(i32)(MenuA * 0.5));
            }
        }
        if (both) {
            GameDrawMenuEntry(menu, TTab[g_unk009c5280]);
        }
        char *last_entry;
        if ((*(u32 *)(*(char **)((char *)WORLD + 0x12c) + 0x64) & 0x1000000) == 0) {
            if (GAMEDEMO != 0) {
                last_entry = TTab[g_unk009c52d0];
            } else {
                last_entry = TTab[g_unk009c50d0];
            }
        } else {
            last_entry = TTab[g_unk009c5244];
        }
        GameDrawMenuEntry(menu, last_entry);
    }

    extern "C" i32 g_unk009cae30;
    extern i16 g_unk009cd86c;
    extern i16 g_unk009cd884;
    extern i16 g_unk009cd948;
    void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
    extern i16 g_unk009cd8d0;

    struct WorldView {
        char pad0[0x12c];
        char *p12c;
        char *p130;
    };

#define WORLD_V ((WorldView *)WORLD)
    extern i16 g_unk009cd928;
    void FUN_00499f20(i32 unused, i32 *a, i32 *b);
    extern i16 g_unk009cd894;

    extern i16 g_unk009c50d0;

    extern i16 g_unk009c5244;
    extern i16 g_unk009c52d0;

    void Door_Reset();
    void Players_InitPositions(WORLDINFO_s *world);
    extern i32 reset_restart;
    void Whippers_RestartSfxUnk005e50f0(WORLDINFO_s *world);

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b4730(MENU *menu) {
        if (menu->confirm_pressed != 0) {
            if (menu->selected_item == 0) {
                Door_Reset();
                Players_InitPositions((WORLDINFO_s *)WORLD);
                NewGameMode();
                ResetBits |= 0x21;
                reset_restart = 1;
                MenuSFX = GameAudio_GetSfxId(0x39);
                Whippers_RestartSfxUnk005e50f0((WORLDINFO_s *)WORLD);
            } else {
                BackupMenu();
                MenuSFX = GameAudio_GetSfxId(0x3a);
            }
        } else if (menu->cancel_pressed != 0) {
            BackupMenu();
            MenuSFX = GameAudio_GetSfxId(0x3a);
        }
    }

    // from lb1 legogame/unk_004b1dc0.cpp
    void Unk_004b5110(void) {
        Hub_UpdateKit();
    }

    void FUN_00496130(MENU *menu);

    // from lb1 legogame/unk_004b1dc0.cpp
    void Unk_004b5120(MENU *menu) {
        FUN_00496130(menu);
    }

    extern i16 g_unk009c534c;
    extern u8 g_unk009c43ac[3];

    struct Unk004b1a20Obj {
        char pad0[0x98];
        f32 y; // 0x98
    };

    void FUN_004b1f10(char *text, Unk004b1a20Obj *obj, f32 y_offset, i32 big);
    extern i16 g_unk009c5350;
    extern u8 MissionPacket[];
    struct Unk_GameObject1144;
    typedef struct nuhspecial_s NUHSPECIAL;
    void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                      i32 draw_icon, NUHSPECIAL *special);
    extern i16 HubFreePlayModel[2];
    extern f32 MissionPlayerIconSize;
    void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g, i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
    extern i16 g_unk009c526c;
    extern i16 g_unk009c58ac;
    extern i16 g_unk009c5248;
    extern i16 g_unk009c5258;

    // from lb1 legogame/unk_004b18d0.cpp
    void FUN_004b57c0(MENU *menu) {
        if (MenuStopDraw == 0) {
            SmartTextEx(TTab[g_unk009c534c], PauseMenus_X, (f32)(menu->draw_y - MENUDY * 1.5), 1.0f, MenuTextScale, MenuTextScale,
                        MenuTextScale, PauseMenus_Align, g_unk00916008[0], g_unk00916008[1], g_unk009c43ac[0], 1.7f, 1, 0, 0, MenuA);
            if (menu->selected_item == menu->first_row) {
                FUN_004b1f10(TTab[g_unk009c5350], (Unk004b1a20Obj *)menu, 1.5f, 0);
            }
            DrawCoinTotalTime = 1.0f;
            const f32 first_alpha = (f32)(i32)(MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha);
            DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, first_alpha, first_alpha, 1, 0);
            const f32 second_alpha = (f32)(i32)(MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha);
            DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, second_alpha, second_alpha, 1, 0);
            DrawPlayerIconPrompts(MissionPacket[0], g_unk009c526c, 1.0f, -1, tBACK, -1, g_unk009c58ac, MissionPacket[1], g_unk009c526c,
                                  1.0f, -1, tBACK, -1, g_unk009c58ac);
        }
        GameDrawMenuEntry(menu, TTab[g_unk009c5248]);
        GameDrawMenuEntry(menu, TTab[g_unk009c5258]);
    }

    extern u8 MissionPacket[];
    struct Unk_GameObject1144;

    void FUN_00600cc0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                      i32 draw_icon, NUHSPECIAL *special);
    extern i16 HubFreePlayModel[2];
    extern f32 MissionPlayerIconSize;
    extern i32 g_unk00acb6dc;
    i32 FUN_004974c0();
    i32 Unk_004975a0(i32 area);
    extern "C" i16 g_unk009c52a8;
    void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g, i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
    extern i16 g_unk009c5228;
    extern i16 g_unk009c58ac;
    void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions, f32 icon_phase, i32 red, i32 green, i32 blue);
    i32 Hub_GetUnk00497590();
    extern f32 g_unk009c43b4;
    bool Hub_HasUnk00491b70();
    extern struct TIMER_s g_unk00a90c38;
    extern f32 g_unk009c26fc;
    extern i16 g_unk009c526c;

    // from lb1 legogame/unk_004b18d0.cpp
    void MenuDrawMiniKit(MENU *menu) {
        f32 alpha;
        f32 pulse;
        f32 scale;
        i32 colour;
        i32 opacity;
        f32 prompt_scale;
        i32 text_id;
        if (MenuStopDraw != 0) {
            return;
        }
        alpha = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
        DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, alpha, alpha, 1, 0);
        alpha = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
        DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, alpha, alpha, 1, 0);
        prompt_scale = FUN_004974c0() != 0 ? 1.0f : 0.25f;
        if (Unk_004975a0(HubMiniKitArea) == 0 && ((u8 *)Game_AreaSave)[HubMiniKitArea * 16 + 6] == 0) {
            DrawCoinTotalTime = 1.0f;
            text_id = g_unk009c52a8;
        } else {
            text_id = -1;
        }
        DrawPlayerIconPrompts(MissionPacket[0], text_id, prompt_scale, -1, g_unk009c5228, -1, g_unk009c58ac, MissionPacket[1], text_id,
                              prompt_scale, -1, g_unk009c5228, -1, g_unk009c58ac);
        if (MenuStopDraw == 0 && FUN_004974c0() != 0) {
            CoinTotal_Draw(Hub_GetUnk00497590(), g_unk009c43b4, 1.5f, 0, MenuAlpha, 0xff, 0xbf, 0);
        }
        // The original tests the whole of eax here.
        if (((i32(*)())Hub_HasUnk00491b70)() != 0) {
            NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f);
            pulse = NuSinApprox((u16)(NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 0.05f;
            colour = menu_flash != 0 ? 191 : 255;
            opacity = (i32)(MenuAlpha * 128.0);
            if (g_unk009c26fc > 0.0f) {
                opacity = (i32)((1.0 - NuSinApprox((i32)(g_unk009c26fc * 32768.0))) * opacity);
            }
            if (MissionPacket[0] != 0) {
                scale = (f32)(0.5 - pulse);
                Text3DEx("[[lb]]", -ICONX, g_unk00916034 + STATSPOSY, 1.0f, scale, scale, scale, 0, 0xff, 0xff, 0xff, opacity);
                scale = (f32)(pulse + 0.5);
                Text3DEx("[[rb]]", -ICONX, g_unk00916038 + STATSPOSY, 1.0f, scale, scale, scale, 0, 0xff, 0xff, 0xff, opacity);
                SmartTextEx(TTab[g_unk009c526c], -ICONX, g_unk0091603c + STATSPOSY, 1.0f, 0.3f, 0.3f, 0.3f, 0, colour, colour, colour,
                            0.15f, 1, 0, 0, opacity);
            }
            if (MissionPacket[1] != 0) {
                scale = (f32)(0.5 - pulse);
                Text3DEx("[[lb]]", ICONX, g_unk00916034 + STATSPOSY, 1.0f, scale, scale, scale, 0, 0xff, 0xff, 0xff, opacity);
                scale = (f32)(pulse + 0.5);
                Text3DEx("[[rb]]", ICONX, g_unk00916038 + STATSPOSY, 1.0f, scale, scale, scale, 0, 0xff, 0xff, 0xff, opacity);
                SmartTextEx(TTab[g_unk009c526c], ICONX, g_unk0091603c + STATSPOSY, 1.0f, 0.3f, 0.3f, 0.3f, 0, colour, colour, colour, 0.15f,
                            1, 0, 0, opacity);
            }
        }
    }

    void MenuUpdateBonusWin(MENU *menu) {
        if (menu->menu_time >= 5.0f) {
            CompleteLevel(WORLD);
        } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
            PlaySfx("Victory", NULL);
            BonusWinFlag = 1;
        }
    }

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

void FUN_004b3950(MENU *menu) {
    if (menu->confirm_pressed || menu->time_04 >= 10.0f) {
        Text_SetLanguage(Text_LanguageList[menu->selected_item].language, 1);
        BackupMenu();
    }
}

extern "C" f32 FRAMETIME;

extern "C" struct FRAME_PAD **Game_NuPad;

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

void PcControlInit(i32 a, i32 b, i32 c);

// from lb1 legogame/unk_004b18d0.cpp
void MenuPlayBonusSfx(void) {
    GameAudio_PlaySfx(0x39, NULL, 0, 0);
    PcControlInit(1, -1, -1);
}

MENU *NewMenu(i32 menu_id, i32 menu_y, i32 unused);

extern "C" struct FRAME_PAD **Game_NuPad;

void MenuUpdateSelectControls(MENU *unused0) {
    i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
    if (result == 2) {
        BackupMenu();
    } else if (result == 3) {
        BackupMenu();
        NewMenu(1, saveload_savepresent != 0, -1);
    }
}

extern i16 g_unk009c5258;

extern i16 g_unk009c5248;

extern i32 MenuA;

extern u8 g_unk009c43ac[3];

extern u32 g_unk00acc8a4;

extern f32 MenuTextScale;

extern f32 MENUDY;

extern f32 PauseMenus_X;

extern i16 g_unk009c5224;

extern i32 MenuStopDraw;

void MenuDrawPauseRestart(MENU *menu) {
    if (MenuStopDraw == 0) {
        SmartTextEx(TTab[g_unk009c5224], PauseMenus_X, (f32)(menu->draw_y - MENUDY * 1.5), 1.0f, MenuTextScale, MenuTextScale,
                    MenuTextScale, g_unk00acc8a4, g_unk00916008[0], g_unk00916008[1], g_unk009c43ac[0], 1.7f, 1, 0, 0, MenuA);
    }
    GameDrawMenuEntry(menu, TTab[g_unk009c5248]);
    GameDrawMenuEntry(menu, TTab[g_unk009c5258]);
}

typedef void (*LoadLevelFn004b48d0)(LEVELDATA *, i32, i32, i32);
void FUN_005f1d80(LEVELDATA *cur, i32 b, i32 c, i32 d);
extern LEVELDATA *(*g_unk00936cac)(i32);
extern i32 g_unk009c43a4;
extern i32 HubArcadePointGoals[];

struct HubArcadeEntry {
    i16 *text;
    i8 index;
    u8 count;
};

extern HubArcadeEntry HubArcadeEntries[5];
extern i32 g_unk00ad1d40[2];
extern i32 HubArcadeScore[2];

// from lb1 legogame/unk_004b18d0.cpp
void FUN_004b48d0(MENU *menu) {
    if (menu->confirm_pressed) {
        LEVELDATA *save_level = CanSaveAndExit(WORLD);
        if (save_level) {
            if (menu->selected_item == 0) {
                ((LoadLevelFn004b48d0)FUN_005f1d80)(g_unk00936cac(*(i32 *)&WORLD->current_level), -1, -1, 1);
                MenuSFX = GameAudio_GetSfxId(0x39);
                return;
            }
            if (menu->selected_item == 1) {
                g_unk009c43a4 = 1;
                FADETYPE fade_type = {(FADETYPE_VALUE)6};
                (*(i32 *)&NewLData) = (i32)save_level;
                FadeSys.SetFade(fade_type, 0);
                MenuSFX = GameAudio_GetSfxId(0x39);
                return;
            }
        } else if (menu->selected_item == 0) {
            if (GAMEDEMO != 0) {
                ((LoadLevelFn004b48d0)FUN_005f1d80)(TITLES_LDATA, -1, -1, 1);
            } else {
                if ((*(u32 *)(*(i32 *)&WORLD->current_level + 0x64) & 0x1000000) == 0) {
                    ((LoadLevelFn004b48d0)FUN_005f1d80)(g_unk00936cac(*(i32 *)&WORLD->current_level), -1, -1, 1);
                    if (Arcade != 0 && pause_i_pad != -1) {
                        i32 other = pause_i_pad == 0;
                        if (HubArcadePointGoals[HubArcadeEntries[2].index] > 0 && g_unk00ad1d40[pause_i_pad] < g_unk00ad1d40[other]) {
                            HubArcadeScore[other]++;
                        }
                    }
                } else {
                    NuPadResetState(0);
                    NuPadSetStatus(0, 0);
                    NuPadSetStatus(1, 0);
                    ((LoadLevelFn004b48d0)FUN_005f1d80)(TITLES_LDATA, -1, -1, 0);
                }
            }
            MenuSFX = GameAudio_GetSfxId(0x39);
            return;
        }
    } else if (!menu->cancel_pressed) {
        return;
    }
    BackupMenu();
    MenuSFX = GameAudio_GetSfxId(0x3a);
}

extern i16 g_unk009c52f8;
extern i16 g_unk009c52d4;
extern i32 HubArcadePointGoals[];

extern HubArcadeEntry HubArcadeEntries[5];
extern i32 g_unk00ad1d40[2];
extern i16 g_unk009c51b4;
extern i16 g_unk009c51b8;
extern i16 g_unk009c52fc;
extern i16 g_unk009c5230;
extern i16 g_unk009c5178;

extern u8 g_unk009c43ac[3];
void FUN_004b1f10(char *text, Unk004b1a20Obj *obj, f32 y_offset, i32 big);
extern i16 g_unk009c50d8;
extern i32 memcard_autosave_blocked;
extern i16 g_unk009cd82c;
extern i16 g_unk009c5138;
extern i16 g_unk009c5274;
extern i16 g_unk009c5248;
extern i16 g_unk009c5258;

extern i16 g_unk009c50d4;

// from lb1 legogame/unk_004b18d0.cpp
void FUN_004b4b00(MENU *menu) {
    i32 big = (i32)CanSaveAndExit((WORLDINFO_s *)WORLD);
    f32 k = 1.5f;
    char *text;
    char *sub;
    if (big != 0) {
        text = TTab[g_unk009c50d4];
        sub = TTab[g_unk009c52f8];
        k = 2.0f;
    } else if (GAMEDEMO != 0) {
        text = TTab[g_unk009c52d4];
        sub = TTab[g_unk009c52f8];
    } else if ((*(u32 *)(WORLD_V->p12c + 0x64) & 0x1000000) == 0) {
        text = TTab[g_unk009c50d4];
        if (Arcade != 0) {
            sub = 0;
            if (pause_i_pad != -1) {
                if (HubArcadePointGoals[HubArcadeEntries[2].index] > 0 && g_unk00ad1d40[pause_i_pad] < g_unk00ad1d40[pause_i_pad == 0]) {
                    sub = TTab[g_unk009c51b4];
                } else {
                    sub = TTab[g_unk009c51b8];
                }
            }
        } else {
            if (SuperStory != 0) {
                sub = TTab[g_unk009c52fc];
            } else {
                sub = TTab[g_unk009c52f8];
            }
        }
    } else {
        text = TTab[g_unk009c5230];
        sub = TTab[g_unk009c5178];
    }
    if (MenuStopDraw == 0) {
        SmartTextEx(text, PauseMenus_X, ((Unk004b1a20Obj *)menu)->y - MENUDY * k, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale,
                    PauseMenus_Align, g_unk00916008[0], g_unk00916008[1], g_unk009c43ac[0], 1.7f, 1, 0, 0, MenuA);
        if (sub != 0 && menu->selected_item == menu->first_row) {
            FUN_004b1f10(sub, (Unk004b1a20Obj *)menu, k, big);
        }
    }
    if (big != 0) {
        GameDrawMenuEntry(menu, TTab[g_unk009c50d8]);
        GameDrawMenuEntry(menu, TTab[g_unk009c5138]);
        GameDrawMenuEntry(menu, TTab[g_unk009c5274]);
    } else {
        GameDrawMenuEntry(menu, TTab[g_unk009c5248]);
        GameDrawMenuEntry(menu, TTab[g_unk009c5258]);
    }
}

i32 FUN_004ebb20(struct ShopArg *a);
class InteractiveDisplay;

class InteractiveDisplayManager {
  public:
    InteractiveDisplayManager();
    static void AddDisplay(InteractiveDisplay *display);
    static void InitializeLevel(WORLDINFO_s *world);
    static void ActivateLevel(WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
    void UpdateInputs();
    void UpdateInternal(f32 dt);
    static InteractiveDisplay *GetTransitioningDisplay();
    static InteractiveDisplay *GetCameraTarget();
    void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
    static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
    static i32 NumDisplaysOfClassRegistered(char const *name);
    static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
    static void Render(i32 scene);
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x00aca638
    static InteractiveDisplayManager m_oSingleton;

    InteractiveDisplay *displays[16]; // 0x00
    i32 count;                        // 0x40
    f32 time;                         // 0x44
    f32 f48;                          // 0x48
    f32 f4c;                          // 0x4c
    f32 f50;                          // 0x50
    i32 i54;                          // 0x54, confirm pressed
    i32 i58;                          // 0x58, cancel pressed
    i32 level_load_render;            // 0x5c
    i32 i60;                          // 0x60
};

extern i32 g_unk0096f864;
extern "C" void ReCalculateCompletionPoints(void);

// from lb1 legogame/unk_004b18d0.cpp
void FUN_004b4dd0(void) {
    LevTime[0] = 0.6f;
    LevLock[0] = 1;
    if (FUN_004ebb20((struct ShopArg *)WORLD) != 0) {
        DrawCoinTotalTime = 2.0f;
    }
    MenuRememberCursor((menu_s *)(((char *)GameMenu) + g_unk0096f864 * 0xe0));
    MenuReset();
    ReCalculateCompletionPoints();
}

extern i32 g_unk009c43e4;
i32 FUN_004f56f0(i32 x);
extern f32 g_unk009c48ec;
extern i32 SHOPACTIVE;
extern i32 g_unk009c43e0;
extern i32 g_unk009c26e4;

struct SaveCopy {
    u8 pad0[0x7d4c];
    f32 play_time; // 0x7d4c
    u8 pad7d50[0x7f80 - 0x7d50];
};

extern SaveCopy g_unk00995770;
void Unk_00624830(i32 a);
extern "C" void Hub_ClearStats(void);

// from lb1 batman/unk_004b18d0.cpp
void FUN_004b4e40(MENU *menu) {
    if (g_unk009c43e4 != 0) {
        FUN_004b4dd0();
        g_unk009c43e4 = 0;
        return;
    }
    if (FUN_004f56f0((i32)menu) == 0) {
        return;
    }
    GameAudio_PlaySfx(0x3a, 0, 0, 0);
    g_unk009c48ec = 0.0f;
    SHOPACTIVE = 0;
    g_unk009c43e0 = 1;
    i32 done = 1;
    if (g_unk009c26e4 == 0) {
        g_unk00995770.play_time = ((SaveCopy *)&Game)->play_time;
    }
    if (g_unk009c26e4 != 0 || memcmp(&g_unk00995770, &Game, sizeof(SaveCopy))) {
        g_unk009c26e4 = 0;
        Unk_00624830(0);
        Hub_ClearStats();
        Text_FillInExtendedSaveInfo();
        done = TriggerAutoSave();
    }
    if (done != 0) {
        FUN_004b4dd0();
    } else {
        g_unk009c43e4 = 1;
        NewMenuBatte(0x3e8, -1, -1);
    }
}

extern i32 g_unk009c43e0;
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);
void FUN_004f5d10(void);

// from lb1 legogame/unk_004b18d0.cpp
void FUN_004b4fe0(MENU *menu) {
    if (MenuStopDraw == 0 && g_unk009c43e0 == 0) {
        const f32 first_alpha = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
        DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, first_alpha, first_alpha, 1, 0);
        const f32 second_alpha = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
        DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, second_alpha, second_alpha, 1, 0);
        FUN_004f5d10();
    }
}

extern i32 g_unk009cae78;
void FUN_004b49e0(void);
i32 FUN_004ef8e0(i32 x);
extern f32 g_unk009ccbe4;
extern i32 g_unk009ccd14;
extern i32 g_unk009c43e0;
extern i32 g_unk009c96e4;
extern "C" void ReCalculateCompletionPoints(void);
void Unk_006506b0(void);
extern "C" void Hub_ClearStats(void);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

extern "C" i32 GAMEPAD_JUMP;
extern "C" i32 GAMEPAD_ACTION;
extern "C" i32 GAMEPAD_SPECIAL;
extern "C" i32 GAMEPAD_TAG;
// The pad buttons of a cheat sequence; nothing reads it.
u32 g_unk009c43e8[15] = {
    GAMEPAD_TAG,    GAMEPAD_SPECIAL, GAMEPAD_SPECIAL, GAMEPAD_JUMP, GAMEPAD_JUMP, GAMEPAD_JUMP, GAMEPAD_ACTION, GAMEPAD_ACTION,
    GAMEPAD_ACTION, GAMEPAD_ACTION,  GAMEPAD_TAG,     GAMEPAD_TAG,  GAMEPAD_TAG,  GAMEPAD_TAG,  GAMEPAD_TAG,
};
