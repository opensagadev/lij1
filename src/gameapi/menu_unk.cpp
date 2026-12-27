// gameapi/menu_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

static f32 NuSinApprox(i32 angle);

static void NuPrim2DAddCLR(u32 c);

static void NuPrimPushCoordSystemInline(i32 cs);

static void NuPrimPopCoordSystemInline(void);

typedef struct MENUFNINFO_s {
    u32 data[5];
    i16 memory_x;
    i16 memory_y;
    u32 data2;
} MENUFNINFO;

#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/gameapi/menu_unk.h"
// GLOBAL: LEGOINDY 0x0096f9c0
extern MENUFNINFO MenuInfo[0x64]; // first 0x1f reserved
// GLOBAL: LEGOINDY 0x0096f86c
extern i32 MenusUsed;
// GLOBAL: LEGOINDY 0x0096f868
extern i32 MenuLanguages;
// GLOBAL: LEGOINDY 0x00ad82a6
static u8 g_unk00ad82a6 = 0;
// GLOBAL: LEGOINDY 0x00ad82a4
extern u8 MENUNORMALB;
// GLOBAL: LEGOINDY 0x00ad82a5
extern u8 MENUENTRYR;
// GLOBAL: LEGOINDY 0x00ad82a7
extern u8 MENUWARNG;
// GLOBAL: LEGOINDY 0x00ad82a8
extern u8 MENUWARNB;
// GLOBAL: LEGOINDY 0x00ad82a9
extern u8 MENUFLASH0R;
// GLOBAL: LEGOINDY 0x00ad82aa
extern u8 MENUFLASH1G;
// GLOBAL: LEGOINDY 0x00ad7924
static i32 g_unk00ad7924 = 0;
// GLOBAL: LEGOINDY 0x00ad78e0
extern char MenuHeader[];
// GLOBAL: LEGOINDY 0x0096f8b4
static u8 MENUHEADERR = 0x7f;
// GLOBAL: LEGOINDY 0x0096f8b5
static u8 MENUHEADERG = 0xff;
// GLOBAL: LEGOINDY 0x00ad78d0
static i32 header_r = 0;
// GLOBAL: LEGOINDY 0x00ad78dc
static i32 header_g = 0;
extern void (*drawslotinfofn)(f32, f32, i32, i32);
// GLOBAL: LEGOINDY 0x00ad825c
extern i32 MenuFadeEnabled;
// GLOBAL: LEGOINDY 0x00ad8270
extern i32 MenuDrawDropShadows;
// GLOBAL: LEGOINDY 0x00ad8284
extern NUMTL *MenuFadeMtl;

NUMTL *NuMtlCreate(i32 count);

void NuMtlUpdate(NUMTL *mtl);

void Unk_00519930(i32 unk);
// GLOBAL: LEGOINDY 0x00920808
extern i32 g_shadowMethod;
// GLOBAL: LEGOINDY 0x009cc340
extern i32 g_menuShadowsLocked;
// GLOBAL: LEGOINDY 0x009cc308
extern i32 g_menuMultisampleMode;
// GLOBAL: LEGOINDY 0x009cc30c
extern u8 g_menuMultisampleAvailable;
// GLOBAL: LEGOINDY 0x009cc310
extern i32 g_menuMultisampleLevels[5];

struct MenuFlagsView {
    char pad0[0x471];
    char a;
    char b;
    int Check();
};

struct MenuFlagsView2 {
    char pad0[0x477];
    char a;
    char b;
    int Check();
};

struct Unk696310 {
    i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void Fill();
    void Apply();
    bool Differs();
};

struct Unklb1x005329c0View {
    i32 FUN_lb1x005329c0();
};

struct Unk_lb1x006bedf0_s {
    u8 unk_00[0x47d];
    u8 value; // 0x47d
    u8 Get();
};

struct Unk_lb1x006bee00_s {
    u8 unk_00[0x478];
    u8 value; // 0x478
    void Set(u8 v);
};

struct Unk_lb1x006bee10_s {
    u8 unk_00[0x480];
    i32 value; // 0x480
    void Set(i32 v);
};

struct PC_DISPLAY_MODE {
    u8 unk_00[0x10];
};

// TCS layout; only the fields the functions below read are kept.
struct PC_DEVICE_BACKEND {
    u8 unk_00[0x61c];
    PC_DISPLAY_MODE *display_modes; // 0x61c
    u8 unk_620[0x1c];
    u8 multisample_enabled;     // 0x63c
    u8 pad63d[3];               // 0x63d
    i32 multisample_quality[5]; // 0x640

    bool SupportsMultisample(i32 type) {
        return multisample_enabled && multisample_quality[type] != -1;
    }

    PC_DISPLAY_MODE *GetDisplayMode(i32 index);
    u8 SupportsAnyMultisample();
};

// name is a pairing hint (saga-pc-guess): verify
// SYNTHETIC: LEGOINDY 0x00695f50 NuSinApprox
// SYNTHETIC: LEGOINDY 0x00696010 NuPrim2DAddCLR

// FUNCTION: LEGOINDY 0x00696120
int MenuFlagsView::Check() {
    return b && a;
}

struct Unk_00696160_s {
    u8 unk_00[0x434];
    i32 value; // 0x434
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x00696160
void Unk_00696160_s::Set(i32 v) {
    value = v;
}

struct Unk_00696180_s {
    u8 unk_00[0x476];
    u8 value; // 0x476
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x00696180
void Unk_00696180_s::Set(u8 v) {
    value = v;
}

// FUNCTION: LEGOINDY 0x006961a0
PC_DISPLAY_MODE *PC_DEVICE_BACKEND::GetDisplayMode(i32 index) {
    return &display_modes[index];
}

struct Unk_006961b0_s {
    u8 unk_00[0x638];
    i32 value; // 0x638
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006961b0
i32 Unk_006961b0_s::Get() {
    return value;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x006961c0
u8 PC_DEVICE_BACKEND::SupportsAnyMultisample() {
    for (i32 index = 0; index != 5; index++) {
        if (index != 0 && SupportsMultisample(index)) {
            return 1;
        }
    }
    return 0;
}

struct Unk_006961f0_s {
    u8 unk_00[0x668];
    i32 value; // 0x668
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006961f0
i32 Unk_006961f0_s::Get() {
    return value;
}

struct Unk_00696200_s {
    u8 unk_00[0x66c];
    u8 value; // 0x66c
    u8 Get();
};

// FUNCTION: LEGOINDY 0x00696200
u8 Unk_00696200_s::Get() {
    return value;
}

struct Unk_00696210_s {
    u8 unk_00[0x670];
    i32 value; // 0x670
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00696210
i32 Unk_00696210_s::Get() {
    return value;
}

struct Unk6963e0Settings {
    void SetV(i32 v);
    void FUN_0051ca30();
};

// GLOBAL: LEGOINDY 0x00ad81ec
extern Unk696310 g_unk00ad81ec;

// FUNCTION: LEGOINDY 0x00696480
void Unk_00696480(void) {
    g_unk00ad81ec.Fill();
}

// FUNCTION: LEGOINDY 0x00696490
void Unk_00696490(void) {
}

// FUNCTION: LEGOINDY 0x006964a0
i32 MenuCanChangeMultisample(void) {
    i32 i;
    for (i = 0; i != 5; i++) {
        if (i != 0 && g_menuMultisampleAvailable != 0 && g_menuMultisampleLevels[i] != -1) {
            if (g_menuMultisampleMode == 6) {
                break;
            }
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006964e0
i32 MenuCanChangeShadows(void) {
    return g_menuShadowsLocked == 0 || g_shadowMethod == 1;
}

// FUNCTION: LEGOINDY 0x00696500
void Unk_00696500(void) {
    g_unk00ad81ec.Fill();
}

// FUNCTION: LEGOINDY 0x00696510
void Unk_00696510(void) {
}

// GLOBAL: LEGOINDY 0x00ad8210
extern f32 MenuVideoConfirmDuration;
// GLOBAL: LEGOINDY 0x00ad8214
extern i32 MenuVideoConfirmWait;

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x00696520
void MenuEnterVideoConfirm(MENU *menu) {
    MenuVideoConfirmDuration = 15.0f;
    MenuVideoConfirmWait = 3;
    menu->selected_row = 1;
}

// FUNCTION: LEGOINDY 0x00696550
void Unk_00696550(void) {
}

// FUNCTION: LEGOINDY 0x00696560
void Unk_00696560(i16 *menu) {
    menu[5] = 0;
}

// FUNCTION: LEGOINDY 0x00696570
void Unk_00696570(void) {
}

// FUNCTION: LEGOINDY 0x00696580
void Unk_00696580(i16 *menu) {
    menu[5] = 0;
}

// FUNCTION: LEGOINDY 0x00696590
void Unk_00696590(void) {
}

// FUNCTION: LEGOINDY 0x006965a0
void Unk_006965a0(void) {
}

// FUNCTION: LEGOINDY 0x006965b0
void Unk_006965b0(void) {
}

// FUNCTION: LEGOINDY 0x006965c0
void Unk_006965c0(void) {
}

// FUNCTION: LEGOINDY 0x006965d0
void Unk_006965d0(void) {
}

// FUNCTION: LEGOINDY 0x006965e0
void MenuInitialiseEx(MENUFNINFO *menu_info, i32 menu_id_count, i32 language_count, void (*draw_save_slots_info_fn)(f32, f32, i32, i32),
                      i32 is_fade_enabled, i32 is_shadow_enabled) {
    char menus_used_str[64];

    if (menu_id_count + 0x1f > 0x64) {
        menu_id_count = 0x45;
    }
    for (i32 i = 0; i < menu_id_count; i++) {
        MenuInfo[0x1f + i] = menu_info[i];
    }

    MenusUsed = menu_id_count + 0x1f;
    sprintf(menus_used_str, "Menus used: %d", MenusUsed);

    MenuLanguages = language_count;
    g_unk00ad7924 = g_unk00ad82a6;
    MenuHeader[0] = '\0';
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;

    if (draw_save_slots_info_fn != 0) {
        drawslotinfofn = draw_save_slots_info_fn;
    }

    MenuFadeEnabled = is_fade_enabled;
    MenuDrawDropShadows = is_shadow_enabled;

    MenuFadeMtl = NuMtlCreate(1);
    MenuFadeMtl->attribs.z_mode = 3;
    MenuFadeMtl->attribs.filter_mode = 1;
    MenuFadeMtl->attribs.lighting = 2;
    MenuFadeMtl->attribs.u_address = 1;
    MenuFadeMtl->attribs.v_address = 1;
    MenuFadeMtl->attribs.vertex_colour = 1;
    MenuFadeMtl->attribs.alpha_mode = 1;
    NuMtlUpdate(MenuFadeMtl);
    Unk_00519930(-1);
}

// GLOBAL: LEGOINDY 0x00ad7928
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOINDY 0x0096f860
extern i32 MenuSFX;
// GLOBAL: LEGOINDY 0x0096f864
extern i32 GameMenuLevel;
// from saga-pc gameapi/gamemenuall.cpp
struct menu_s;
extern void (*drawslotsfn)(struct menu_s *, f32);

// FUNCTION: LEGOINDY 0x00696750
void MenuInitialise(MENUFNINFO *menu_info, i32 menu_id_count, i32 language_count, void (*draw_save_slots_fn)(struct menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled) {
    MenuInitialiseEx(menu_info, menu_id_count, language_count, NULL, is_fade_enabled, is_shadow_enabled);
    if (draw_save_slots_fn != NULL) {
        drawslotsfn = draw_save_slots_fn;
    }
}

// GLOBAL: LEGOINDY 0x0096f8b0
u8 MENUNORMALR = 255;
// GLOBAL: LEGOINDY 0x0096f8b1
u8 MENUNORMALG = 127;
// GLOBAL: LEGOINDY 0x00ad82a4
u8 MENUNORMALB = 0;
// GLOBAL: LEGOINDY 0x00ad82a5
u8 MENUENTRYR = 0;
// GLOBAL: LEGOINDY 0x0096f8b2
u8 MENUENTRYG = 127;
// GLOBAL: LEGOINDY 0x0096f8b3
u8 MENUENTRYB = 255;
// GLOBAL: LEGOINDY 0x0096f8b6
static u8 MENUHEADERB = 0xff;
// GLOBAL: LEGOINDY 0x00ad82a7
u8 MENUWARNG = 0;
// GLOBAL: LEGOINDY 0x00ad82a8
u8 MENUWARNB = 0;
// GLOBAL: LEGOINDY 0x00ad82a9
u8 MENUFLASH0R = 0;
// GLOBAL: LEGOINDY 0x0096f8b7
u8 MENUFLASH0G = 255;
// GLOBAL: LEGOINDY 0x0096f8b8
u8 MENUFLASH0B = 255;
// GLOBAL: LEGOINDY 0x0096f8b9
u8 MENUFLASH1R = 127;
// GLOBAL: LEGOINDY 0x00ad82aa
u8 MENUFLASH1G = 0;
// GLOBAL: LEGOINDY 0x0096f8ba
u8 MENUFLASH1B = 255;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00696790
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r, u8 entry_g, u8 entry_b, u8 header_r, u8 header_g, u8 header_b,
                    u8 warn_r, u8 warn_g, u8 warn_b, u8 flash0_r, u8 flash0_g, u8 flash0_b, u8 flash1_r, u8 flash1_g, u8 flash1_b) {
    MENUNORMALR = normal_r;
    MENUNORMALG = normal_g;
    MENUNORMALB = normal_b;
    MENUENTRYR = entry_r;
    MENUENTRYG = entry_g;
    MENUENTRYB = entry_b;
    g_unk00ad82a6 = header_r;
    MENUHEADERR = header_g;
    MENUHEADERG = header_b;
    MENUHEADERB = warn_r;
    MENUWARNG = warn_g;
    MENUWARNB = warn_b;
    MENUFLASH0R = flash0_r;
    MENUFLASH0G = flash0_g;
    MENUFLASH0B = flash0_b;
    MENUFLASH1R = flash1_r;
    MENUFLASH1G = flash1_g;
    MENUFLASH1B = flash1_b;
}

// GLOBAL: LEGOINDY 0x00ad8264
extern f32 menu_pulsate_speed;

// FUNCTION: LEGOINDY 0x00696840
void MenuSetPulsateSpeed(f32 speed) {
    menu_pulsate_speed = speed;
}

// GLOBAL: LEGOINDY 0x0096f894
extern f32 g_unk0096f894;
// GLOBAL: LEGOINDY 0x0096f898
extern f32 MENUBOTY;

// FUNCTION: LEGOINDY 0x00696850
void _MenuSetTopBottom(f32 top, f32 bottom) {
    g_unk0096f894 = top;
    MENUBOTY = bottom;
}
struct menu_s;
extern void (*predrawfn)(menu_s *menu);
extern void (*headerdrawfn)(void);

// FUNCTION: LEGOINDY 0x00696870
void MenuSetPreDrawFn(void (*fn)(menu_s *menu)) {
    predrawfn = fn;
}

// FUNCTION: LEGOINDY 0x00696880
void MenuSetHeaderDrawFn(void (*fn)(void)) {
    headerdrawfn = fn;
}

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00696890
void MenuReset(void) {
    memset(GameMenu, 0, sizeof(GameMenu));
    GameMenu[0].menu = -1;
    MenuSFX = -1;
    GameMenuLevel = 0;
    Unk_00519930(-1);
}

// GLOBAL: LEGOINDY 0x00ad50d0
extern "C" i32 saveload_slotused[];
// GLOBAL: LEGOINDY 0x00ad82bc
extern i32 memcard_slot;
// GLOBAL: LEGOINDY 0x0096f87c
extern i32 MENUSFX_MENUNOENTRY;
// GLOBAL: LEGOINDY 0x009704b0
extern i32 SAVESLOTS;
// GLOBAL: LEGOINDY 0x00ad824c
extern i32 Menu_InHeaderSave;
// GLOBAL: LEGOINDY 0x0096f870
extern int g_Unk0096f870;
// GLOBAL: LEGOINDY 0x0096f874
extern int g_Unk0096f874;
// GLOBAL: LEGOINDY 0x0096f878
extern int g_Unk0096f878;
// GLOBAL: LEGOINDY 0x0096f87c
extern int g_Unk0096f87c;

// FUNCTION: LEGOINDY 0x006968d0
void MenuRegisterSoundFX(int a, int b, int c, int d) {
    g_Unk0096f870 = a;
    g_Unk0096f874 = b;
    g_Unk0096f878 = c;
    g_Unk0096f87c = d;
}

// does not compile yet: C2039: 'memory_x' : is not a member of 'MENUFNINFO_s'

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00696900
void MenuRememberCursor(MENU *menu) {
    if (menu->menu == -1) {
        return;
    }
    if (MenuInfo[menu->menu].memory_x != -1) {
        MenuInfo[menu->menu].memory_x = menu->selected_column;
    }
    if (MenuInfo[menu->menu].memory_y != -1) {
        MenuInfo[menu->menu].memory_y = menu->selected_row;
    }
}

// GLOBAL: LEGOINDY 0x0096f878
extern i32 g_menuback_sfx;
// GLOBAL: LEGOINDY 0x00ad8258
extern i32 MenuA;
// GLOBAL: LEGOINDY 0x00ad823c
extern i32 MenuValidated;
// GLOBAL: LEGOINDY 0x00ad821c
extern i32 MenuStopDraw;
// GLOBAL: LEGOINDY 0x00ad8254
extern f32 MenuAlpha;
// GLOBAL: LEGOINDY 0x00ad828c
extern i32 CurrentMenuId;

typedef void (*MENUEXITFN)(MENU *);

// FUNCTION: LEGOINDY 0x00696960
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused) {
    MENU *menu = 0;
    i32 index;
    i32 selected = -1;
    i32 previous_index;
    Unk_00519930(1);
    CurrentMenuId = menu_id;
    for (index = 0; index < MenusUsed; index++) {
        if ((i32)MenuInfo[index].data[0] == menu_id) {
            selected = index;
            break;
        }
    }
    ((MENU *)&GameMenu[GameMenuLevel])->state_bc = 0;
    previous_index = ((MENU *)&GameMenu[GameMenuLevel])->menu;
    MenuRememberCursor((MENU *)&GameMenu[GameMenuLevel]);
    if (selected != -1) {
        GameMenuLevel++;
        if (GameMenuLevel >= 10) {
            GameMenuLevel--;
        }
        menu = (MENU *)&GameMenu[GameMenuLevel];
        menu->menu_time = 0.0f;
        menu->time_04 = 0.0f;
        menu->first_column = 0;
        menu->first_row = 0;
        menu->last_column = 0;
        menu->last_row = 0;
        menu->state = 0;
        menu->draw_item = 0;
        menu->state_b8 = 1;
        menu->state_b4 = 1;
        menu->state_b0 = 0;
        menu->state_c0 = 0;
        menu->enter_state = 0;
        menu->previous_menu = (i8)previous_index;
        menu->menu = (i16)selected;
        MenuStopDraw = 1;
        if ((i32)MenuInfo[menu->menu].data[0] != -1 && ((MENUEXITFN)MenuInfo[menu->menu].data[2]) != 0) {
            ((MENUEXITFN)MenuInfo[menu->menu].data[2])(menu);
        }
        menu->last_row = (i16)((i16)menu->draw_item - 1);
        MenuStopDraw = 0;
        if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
            menu->selected_row = (i16)menu_y;
        } else {
            menu->selected_row = 0;
        }
        menu->selected_column = 0;
        if (((MENUEXITFN)MenuInfo[menu->menu].data[1]) != 0) {
            ((MENUEXITFN)MenuInfo[menu->menu].data[1])(menu);
        }
        if (MenuInfo[menu->menu].memory_x != -1) {
            menu->selected_column = MenuInfo[menu->menu].memory_x;
        }
        if (menu->selected_column < menu->first_column) {
            menu->selected_column = menu->first_column;
        } else if (menu->selected_column > menu->last_column) {
            menu->selected_column = menu->last_column;
        }
        if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
            menu->selected_row = (i16)menu_y;
        } else {
            if (MenuInfo[menu->menu].memory_y != -1) {
                menu->selected_row = MenuInfo[menu->menu].memory_y;
            }
            if (menu->selected_row < menu->first_row) {
                menu->selected_row = menu->first_row;
            } else if (menu->selected_row > menu->last_row) {
                menu->selected_row = menu->last_row;
            }
        }
        menu->menu_time = 0.0f;
        menu->time_04 = 0.0f;
        menu->flags_17 = -1;
        menu->transition_duration = 0.0f;
        menu->transition_time = 0.0f;
    } else {
        ((MENU *)&GameMenu[GameMenuLevel])->menu = -1;
    }
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuValidated = 0;
    return menu;
}

// FUNCTION: LEGOINDY 0x00696be0
void BackupMenu(void) {
    i32 level = GameMenuLevel;
    if (level != 0) {
        MENU *menu = (MENU *)&GameMenu[level];
        MENU *view = menu;
        MENU *parent;
        if (((MENUEXITFN)MenuInfo[menu->menu].data[4]) != NULL) {
            ((MENUEXITFN)MenuInfo[menu->menu].data[4])(menu);
            level = GameMenuLevel;
        }
        MenuRememberCursor(menu);
        view->menu = -1;
        view->state_b4 = 0;
        view->state_b8 = 1;
        view->state_bc = 0;
        --level;
        parent = (MENU *)&GameMenu[level];
        parent->state_b8 = 1;
        parent->menu_time = 0.0f;
        parent->state_b4 = 1;
        GameMenuLevel = level;
        parent->state_b0 = 0;
        parent->state_c0 = 0;
        if (parent->menu != -1 && ((MENUEXITFN)MenuInfo[parent->menu].data[1]) != NULL) {
            ((MENUEXITFN)MenuInfo[parent->menu].data[1])(parent);
            level = GameMenuLevel;
        }
        if (MenuSFX == -1) {
            MenuSFX = g_menuback_sfx;
        }
        MenuAlpha = 0.0f;
        MenuA = 0;
        MenuValidated = 0;
        if (level == 0) {
            Unk_00519930(-1);
        }
    }
}

// FUNCTION: LEGOINDY 0x00696cf0
void BackupMenuNoFn(void) {
    i32 level = GameMenuLevel;
    if (level != 0) {
        MENU *menu = (MENU *)&GameMenu[level];
        MENU *view = menu;
        MENU *parent;
        if (((MENUEXITFN)MenuInfo[menu->menu].data[4]) != NULL) {
            ((MENUEXITFN)MenuInfo[menu->menu].data[4])(menu);
            level = GameMenuLevel;
        }
        MenuRememberCursor(menu);
        view->state_b4 = 0;
        view->state_b8 = 1;
        view->state_bc = 0;
        --level;
        parent = (MENU *)&GameMenu[level];
        view->menu = -1;
        parent->menu_time = 0.0f;
        GameMenuLevel = level;
        parent->state_b8 = 1;
        parent->state_b4 = 1;
        parent->state_b0 = 0;
        parent->state_c0 = 0;
        if (MenuSFX == -1) {
            MenuSFX = g_menuback_sfx;
        }
        if (level == 0) {
            Unk_00519930(-1);
        }
        MenuA = 0;
        MenuAlpha = 0.0f;
        MenuValidated = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00696dd0
void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count, f32 interval, f32 elapsed) {
    if (*held != 0) {
        if (*repeat_time > 0.0f) {
            *repeat_time -= elapsed;
            if (*repeat_time <= 0.0f) {
                *repeat = 1;
                *repeat_time = interval;
                ++*repeat_count;
            }
        }
    } else {
        *repeat_time = 0.5f;
        *repeat_count = 0;
    }
}

// GLOBAL: LEGOINDY 0x00ad822c
extern i32 MenuResult;
// GLOBAL: LEGOINDY 0x00ad8260
extern i32 menu_pulsate_angle;
// GLOBAL: LEGOINDY 0x00ad8268
extern f32 menu_pulsate;
// GLOBAL: LEGOINDY 0x00ad82a0
extern f32 sfx_wait;
// GLOBAL: LEGOINDY 0x0096f884
extern f32 g_menuPromptAlphaMin;
// GLOBAL: LEGOINDY 0x00ad8290
extern i32 MenuSuppressUpHeld;
// GLOBAL: LEGOINDY 0x00ad8294
extern i32 MenuSuppressDownHeld;
// GLOBAL: LEGOINDY 0x00ad8298
extern i32 MenuSuppressLeftHeld;
// GLOBAL: LEGOINDY 0x00ad829c
extern i32 MenuSuppressRightHeld;
// GLOBAL: LEGOINDY 0x0096f870
extern i32 MENUSFX_MENUMOVE;

typedef void (*MENUUPDATEFN)(MENU *menu);
struct nuvec_s;

void PlaySfxById(i32 sfx_id, nuvec_s *position);

// FUNCTION: LEGOINDY 0x00696e30
i32 FUN_00696e30(u32 primary_held, u32 primary_pressed, u32 alternate_held, u32 alternate_pressed, f32 elapsed, u32 confirm_mask,
                 u32 cancel_mask, u32 start_mask, u32 select_mask) {
    i32 previous_item = 0;
    MENU *menu;
    u32 held;
    u32 pressed;
    i32 up_pressed;
    i32 down_pressed;
    i32 left_pressed;
    i32 right_pressed;
    i32 up_held;
    i32 down_held;
    i32 left_held;
    i32 right_held;
    i32 confirm_pressed;
    i32 cancel_pressed;
    u32 start_pressed;
    u32 select_pressed;
    u32 action_04_pressed;
    u32 action_08_pressed;
    i32 output_up_pressed;
    i32 output_down_pressed;
    i32 column_count;
    i32 row_count;
    i32 row_clamped;
    i16 first_column;
    i16 last_column;
    i16 first_row;
    i16 last_row;

    MenuResult = 0;
    if (MenuValidated == 0) {
        return 0;
    }

    menu = (MENU *)&GameMenu[GameMenuLevel];
    if (MenuFadeEnabled != 0) {
        if (MenuAlpha < 1.0f) {
            MenuAlpha += elapsed + elapsed;
            if (MenuAlpha > 1.0f) {
                MenuAlpha = 1.0f;
            }
        }
    } else {
        MenuAlpha = 1.0f;
    }

    MenuA = (i32)(NuSinApprox((i32)(MenuAlpha * 16384.0)) * 128.0);

    if (menu_pulsate_speed > 0.0f) {
        menu_pulsate_angle += (i32)(elapsed * 65536.0 * menu_pulsate_speed);
        menu_pulsate = (NuSinApprox(menu_pulsate_angle) + 1.0) * 0.5;
    } else {
        menu_pulsate = 0.0f;
    }
    MenuSFX = -1;
    if (sfx_wait > 0.0f) {
        sfx_wait -= elapsed;
    }
    if (menu->menu == -1) {
        return 0;
    }

    held = primary_held;
    pressed = primary_pressed;
    if ((held & 0xf000) == 0) {
        held |= alternate_held;
    }
    if ((pressed & 0xf000) == 0) {
        pressed |= alternate_pressed;
    }

    if (MenuAlpha < g_menuPromptAlphaMin) {
        held = 0;
        pressed = 0;
    }

    up_pressed = pressed & 0x1000;
    down_pressed = pressed & 0x4000;
    left_pressed = pressed & 0x8000;
    right_pressed = pressed & 0x2000;
    up_held = held & 0x1000;
    if (MenuSuppressUpHeld != 0) {
        if (up_held != 0) {
            up_held = 0;
        } else {
            MenuSuppressUpHeld = 0;
        }
    }
    down_held = held & 0x4000;
    if (MenuSuppressDownHeld != 0) {
        if (down_held != 0) {
            down_held = 0;
        } else {
            MenuSuppressDownHeld = 0;
        }
    }
    left_held = held & 0x8000;
    if (MenuSuppressLeftHeld != 0) {
        if (left_held != 0) {
            left_held = 0;
        } else {
            MenuSuppressLeftHeld = 0;
        }
    }
    right_held = held & 0x2000;
    if (MenuSuppressRightHeld != 0) {
        if (right_held != 0) {
            right_held = 0;
        } else {
            MenuSuppressRightHeld = 0;
        }
    }

    action_04_pressed = pressed & 4;
    action_08_pressed = pressed & 8;
    confirm_pressed = pressed & confirm_mask;
    cancel_pressed = pressed & cancel_mask;
    start_pressed = pressed & start_mask;
    select_pressed = pressed & select_mask;
    if (menu->time_04 == 0.0f) {
        confirm_pressed = cancel_pressed = 0;
    }

    if (up_pressed != 0 && down_pressed != 0) {
        up_pressed = down_pressed = 0;
    }
    if (left_pressed != 0 && right_pressed != 0) {
        left_pressed = right_pressed = 0;
    }
    if (up_held != 0 && down_held != 0) {
        up_held = down_held = 0;
    }
    if (left_held != 0 && right_held != 0) {
        left_held = right_held = 0;
    }
    if (action_04_pressed != 0 && action_08_pressed != 0) {
        action_04_pressed = action_08_pressed = 0;
    }

    output_up_pressed = up_pressed;
    output_down_pressed = down_pressed;
    if (menu->input_disabled != 0) {
        up_pressed = 0;
        down_pressed = 0;
        start_pressed = 0;
        confirm_pressed = 0;
        cancel_pressed = 0;
    }

    MenuRepeat(&up_held, &up_pressed, &menu->repeat_up_time, &menu->repeat_up_count, 0.1f, elapsed);
    MenuRepeat(&down_held, &down_pressed, &menu->repeat_down_time, &menu->repeat_down_count, 0.1f, elapsed);
    MenuRepeat(&left_held, &left_pressed, &menu->repeat_left_time, &menu->repeat_left_count, 0.1f, elapsed);
    MenuRepeat(&right_held, &right_pressed, &menu->repeat_right_time, &menu->repeat_right_count, 0.1f, elapsed);

    first_column = menu->first_column;
    last_column = menu->last_column;
    column_count = last_column - first_column + 1;
    first_row = menu->first_row;
    last_row = menu->last_row;
    row_count = last_row - first_row + 1;
    if (menu->transition_time < menu->transition_duration) {
        confirm_pressed = cancel_pressed = 0;
        menu->transition_time += elapsed;
        if (menu->transition_time >= menu->transition_duration) {
            menu->transition_time = menu->transition_duration;
            if (menu->flags_17 != -1) {
                NewMenuBatte(menu->flags_17, -1, -1);
            }
        }
    } else {
        row_clamped = 0;
        previous_item = menu->selected_row;
        if (menu->selected_row < first_row) {
            menu->selected_row = first_row;
            row_clamped = 1;
        } else if (menu->selected_row > last_row) {
            menu->selected_row = last_row;
            row_clamped = 1;
        } else if (*(u8 *)&MenuInfo[menu->menu].data2 != 0) {
            if (down_pressed != 0) {
                if (++menu->selected_row > last_row) {
                    menu->selected_row = first_row;
                }
            } else if (up_pressed != 0) {
                if (--menu->selected_row < first_row) {
                    menu->selected_row = last_row;
                }
            }
        } else if (down_pressed != 0 && menu->selected_row < last_row) {
            ++menu->selected_row;
        } else if (up_pressed != 0 && menu->selected_row > first_row) {
            --menu->selected_row;
        }
        if (menu->selected_row != previous_item) {
            menu->time_04 = 0.0f;
            if (row_clamped == 0) {
                MenuSFX = MENUSFX_MENUMOVE;
            }
        }
        if (menu->state == 1 || (menu->state == 2 && menu->selected_row == 0) || (menu->state == 3 && menu->selected_row != last_row)) {
            previous_item = menu->selected_column;
            if (menu->selected_column < menu->first_column) {
                menu->selected_column = menu->first_column;
            } else if (menu->selected_column > menu->last_column) {
                menu->selected_column = menu->last_column;
            }
            if (right_pressed != 0 && menu->selected_column < menu->last_column) {
                ++menu->selected_column;
            } else if (left_pressed != 0 && menu->selected_column > menu->first_column) {
                --menu->selected_column;
            }
            if (menu->selected_column != previous_item) {
                MenuSFX = MENUSFX_MENUMOVE;
                menu->time_04 = 0.0f;
            }
        }
    }
    menu->selected_item = menu->selected_row;
    menu->selected_item_column = menu->selected_column;
    menu->previous_item = previous_item;
    menu->buttons_held = held;
    menu->buttons_pressed = pressed;
    menu->column_count = column_count;
    menu->row_count = row_count;
    menu->up_pressed = output_up_pressed;
    menu->down_pressed = output_down_pressed;
    menu->left_pressed = left_pressed;
    menu->right_pressed = right_pressed;
    menu->confirm_pressed = confirm_pressed;
    menu->cancel_pressed = cancel_pressed;
    menu->up_held = up_held;
    menu->down_held = down_held;
    menu->left_held = left_held;
    menu->right_held = right_held;
    menu->start_pressed = start_pressed;
    menu->select_pressed = select_pressed;
    menu->action_04_pressed = action_04_pressed;
    menu->action_08_pressed = action_08_pressed;
    menu->menu_time += elapsed;
    menu->time_04 += elapsed;

    if ((MENUUPDATEFN)MenuInfo[menu->menu].data[3] != 0) {
        ((MENUUPDATEFN)MenuInfo[menu->menu].data[3])(menu);
    }
    if (MenuSFX != -1 && menu->input_disabled == 0) {
        PlaySfxById(MenuSFX, 0);
        MenuSFX = -1;
    }
    return MenuResult;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697510
extern "C" i32 GameMenuIsOpen(void) {
    return GameMenu[GameMenuLevel].menu != -1;
}

// GLOBAL: LEGOINDY 0x00ad82d4
extern i32 memcard_loadcorrupt;
// GLOBAL: LEGOINDY 0x00ad82d0
extern i32 memcard_loadfailed;
// GLOBAL: LEGOINDY 0x00ad82cc
extern i32 memcard_loadstarted;
// GLOBAL: LEGOINDY 0x00ad82c8
extern i32 memcard_loadneeded;
// GLOBAL: LEGOINDY 0x00ad8224
extern i32 MenuLoadStarted;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697530
extern "C" void MenuRequestLoad(void) {
    MenuLoadStarted = 1;
    memcard_loadneeded = 1;
    memcard_loadstarted = 0;
    memcard_loadfailed = 0;
    memcard_loadcorrupt = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697560
extern "C" void MenuRequestSave(void) {
    memcard_saveneeded = 1;
    memcard_savestarted = 0;
    memcard_savefailed = 0;
}

// GLOBAL: LEGOINDY 0x009704b8
extern i32 SAVESIZE;
// GLOBAL: LEGOINDY 0x009704bc
extern i32 SAVESIZE_ADDITIONAL;
// GLOBAL: LEGOINDY 0x0093b1b4
extern i32 saveload_freespace;
// GLOBAL: LEGOINDY 0x0093b1b0
extern i32 saveload_cardtype;
// GLOBAL: LEGOINDY 0x0093b1b8
extern i32 saveload_cardformatted;
// GLOBAL: LEGOINDY 0x00ad5120
extern i32 saveload_filecorrupt;
// GLOBAL: LEGOINDY 0x00ad510c
extern i32 saveload_savepresent;
// GLOBAL: LEGOINDY 0x00ad8380
extern i32 memcard_slotsused;
// GLOBAL: LEGOINDY 0x00ad8228
extern i32 MenuSaveOccurred;
// GLOBAL: LEGOINDY 0x00ad8358
extern i32 memcard_cardchanged;
// GLOBAL: LEGOINDY 0x00ad8274
extern i32 Menu_DisableCancel;
// GLOBAL: LEGOINDY 0x00ad8240
extern i32 Menu_InSaveFlow;
// GLOBAL: LEGOINDY 0x00ad8250
extern i32 Menu_LastFlow;
// GLOBAL: LEGOINDY 0x00ad8278
extern i32 lastslot;
// GLOBAL: LEGOINDY 0x00ad827c
extern i32 slideright;
// GLOBAL: LEGOINDY 0x00ad8280
extern i32 slideleft;
// GLOBAL: LEGOINDY 0x0096f90c
extern char *apitxt_SAVEGAME;

// FUNCTION: LEGOINDY 0x00697580
void MenuEnterSave(MENU *menu) {
    MenuSaveOccurred = 0;
    memcard_cardchanged = 0;
    Menu_DisableCancel = 0;
    Menu_InSaveFlow = 1;
    Menu_LastFlow = 2;
    lastslot = 0;
    if (SAVESLOTS <= 6) {
        menu->last_column = (i16)(SAVESLOTS - 1);
        for (i32 i = 0; i < SAVESLOTS; i++) {
            if (saveload_slotused[i] == 0) {
                menu->selected_column = (i16)i;
                lastslot = menu->selected_column;
                break;
            }
        }
    } else {
        menu->last_column = (i16)memcard_slotsused;
        if (memcard_slotsused == SAVESLOTS || saveload_freespace < SAVESIZE_ADDITIONAL) {
            --menu->last_column;
        }
        menu->selected_column = menu->last_column;
        lastslot = menu->selected_column;
    }
    menu->state = 2;
    slideleft = slideright = 0;
    NuStrCpy(MenuHeader, apitxt_SAVEGAME);
    menu->last_row = 1;
    g_unk00ad7924 = g_unk00ad82a6;
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    if (saveload_cardtype != 2) {
        NewMenuBatte(0x3ea, -1, -1);
    } else if (saveload_filecorrupt != 0) {
        NewMenuBatte(0x3fc, -1, -1);
    } else if (saveload_cardformatted == 0) {
        NewMenuBatte(0x3ee, 1, -1);
    } else if (saveload_savepresent == 0 && saveload_freespace < SAVESIZE) {
        NewMenuBatte(0x3eb, -1, -1);
    } else if (Menu_InHeaderSave != 0) {
        memcard_slot = -1;
        NewMenuBatte(0x3f0, 1, -1);
    }
}

// FUNCTION: LEGOINDY 0x00697730
void Unk_00697730(void) {
}

// FUNCTION: LEGOINDY 0x00697740
void Unk_00697740(void) {
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697750
void MenuEnterSaveConfirm(MENU *menu) {
    i32 slot = Menu_InHeaderSave != 0 ? SAVESLOTS : memcard_slot;
    Menu_Overwriteflag = saveload_slotused[slot] != 0;
}

// GLOBAL: LEGOINDY 0x00ad82f8
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOINDY 0x00ad8354
extern i32 memcard_autosaveenabled;
// GLOBAL: LEGOINDY 0x00ad8238
extern i32 MenuASCancelFinished;

// FUNCTION: LEGOINDY 0x00697780
void Unk_00697780(void) {
    memcard_autosaveenabled = 1;
    memcard_autosavedisabled = 0;
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x006977a0
void MenuEnterAutoSaveCancel(MENU *menu) {
    if (MenuASCancelFinished == 0) {
        memcard_autosaveenabled = 0;
        memcard_autosavedisabled = 0;
        menu->last_row = 0;
    }
}

// GLOBAL: LEGOINDY 0x0093b1bc
extern i32 g_saveSlotPrev;
// GLOBAL: LEGOINDY 0x00ad8220
extern i32 MenuLoadOccurred;
// GLOBAL: LEGOINDY 0x00ad8244
extern i32 g_unk00ad8244;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x006977c0
void FUN_006977c0(MENU *menu) {
    memcard_cardchanged = 0;
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    g_saveSlotPrev = -1;
    i32 last_column = SAVESLOTS <= 6 ? SAVESLOTS : memcard_slotsused;
    menu->last_column = (i16)(last_column - 1);
    menu->state = 2;
    menu->last_row = 1;
    slideleft = slideright = lastslot = 0;
    g_unk00ad8244 = 1;
    Menu_LastFlow = 3;
    MenuLoadOccurred = 0;
    MenuLoadStarted = 0;
    if (saveload_filecorrupt != 0) {
        NewMenuBatte(0x3fc, -1, -1);
    } else if (saveload_cardtype != 2) {
        NewMenuBatte(0x3ec, -1, -1);
    } else if (saveload_savepresent == 0 || saveload_cardformatted == 0) {
        NewMenuBatte(0x3ed, -1, -1);
    }
}

void BackupMenu(void);

// FUNCTION: LEGOINDY 0x00697890
void Unk_00697890(void) {
    memcard_cardchanged = 0;
}

// GLOBAL: LEGOINDY 0x00ad8234
extern i32 g_unk00ad8234;

// FUNCTION: LEGOINDY 0x006978a0
void Unk_006978a0(void) {
    g_unk00ad8234 = 0;
    memcard_cardchanged = 0;
}

// GLOBAL: LEGOINDY 0x00ad824c
extern i32 g_unk00ad824c;

// FUNCTION: LEGOINDY 0x006978b0
void MenuEnterHeaderSave(void) {
    g_unk00ad824c = 1;
    BackupMenuNoFn();
    NewMenuBatte(0x3e8, -1, -1);
}

// FUNCTION: LEGOINDY 0x006978e0
void Unk_006978e0(void) {
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    g_saveSlotPrev = -1;
    BackupMenu();
}

// FUNCTION: LEGOINDY 0x00697900
void Unk_00697900(void) {
    Menu_InSaveFlow = 0;
}

// FUNCTION: LEGOINDY 0x00697910
void Unk_00697910(void) {
    g_unk00ad8244 = 0;
}

// GLOBAL: LEGOINDY 0x00ad8248
extern i32 g_unk00ad8248;

// FUNCTION: LEGOINDY 0x00697920
void Unk_00697920(void) {
    g_unk00ad8248 = 0;
}

// FUNCTION: LEGOINDY 0x00697930
void Unk_00697930(void) {
}

// FUNCTION: LEGOINDY 0x00697940
void Unk_00697940(void) {
}

// FUNCTION: LEGOINDY 0x00697950
void Unk_00697950(void) {
}

// FUNCTION: LEGOINDY 0x00697960
void Unk_00697960(void) {
}

// FUNCTION: LEGOINDY 0x00697970
void Unk_00697970(void) {
}

// FUNCTION: LEGOINDY 0x00697980
void Unk_00697980(void) {
}

// FUNCTION: LEGOINDY 0x00697990
void Unk_00697990(void) {
}

// FUNCTION: LEGOINDY 0x006979a0
void Unk_006979a0(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        MenuEnterSave(menu);
    }
    i32 slot = menu->selected_column - menu->first_column;
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        if (menu->selected_row == 0) {
            if (saveload_slotused[slot] == 0 && saveload_freespace < SAVESIZE_ADDITIONAL) {
                MenuSFX = MENUSFX_MENUNOENTRY;
                return;
            }
            memcard_slot = slot;
            NewMenuBatte(0x3f0, 1, -1);
        } else if (menu->selected_row == menu->last_row && Menu_DisableCancel == 0) {
            NewMenuBatte(0x3f8, 1, -1);
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697a50
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu) {
    if (menu->menu_time > 2.0f && saveload_status == 1) {
        BackupMenu();
    }
}

// GLOBAL: LEGOINDY 0x00ad8340
extern f32 memcard_formatresult_delay;

// FUNCTION: LEGOINDY 0x00697a80
void MenuUpdateNotEnoughSpace(MENU *menu) {
    if (menu->confirm_pressed != 0 && menu->selected_row == menu->last_row) {
        MenuSFX = g_Unk0096f874;
        BackupMenuNoFn();
        NewMenuBatte(0x3f8, 1, -1);
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697ac0
void MenuUpdateNoMemoryCard(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        if (menu->selected_row == 0) {
            BackupMenu();
        } else {
            BackupMenuNoFn();
            NewMenuBatte(0x3f9, 1, -1);
        }
    }
    if (menu->cancel_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        BackupMenuNoFn();
        NewMenuBatte(0x3f9, 1, -1);
    }
}

// FUNCTION: LEGOINDY 0x00697b30
void Unk_00697b30(void) {
}

// GLOBAL: LEGOINDY 0x0096f874
extern i32 g_unk0096f874;

// FUNCTION: LEGOINDY 0x00697b40
void Unk_00697b40(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenuNoFn();
        BackupMenu();
    }
}

// FUNCTION: LEGOINDY 0x00697b70
void Unk_00697b70(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697b90
void FUN_00697b90(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        i32 id = (i32)MenuInfo[GameMenu[GameMenuLevel - 1].menu].data[0];
        if (id == 0x3e8) {
            BackupMenuNoFn();
            NewMenuBatte(0x3f8, 1, -1);
        } else if (id == 0x3fb) {
            g_unk00ad8234 = 3;
            memcard_cardchanged = 0;
            BackupMenuNoFn();
        } else {
            BackupMenuNoFn();
            NewMenuBatte(0x3f9, 1, -1);
        }
    }
}

// FUNCTION: LEGOINDY 0x00697c30
void MenuUpdateFormatting(MENU *menu) {
    if (memcard_formatme != 0) {
        memcard_formatmessage_delay = 1.5f;
    }
    if (memcard_formatme != 0 || memcard_formatting != 0 || memcard_formatmessage_delay > 0.0f) {
        memcard_formatresult_delay = 1.5f;
        if (memcard_formatme != 0 && memcard_cardchanged != 0) {
            memcard_formatme = 0;
            memcard_formatfailed = 1;
        }
    }
    if (memcard_formatresult_delay <= 0.0f) {
        BackupMenu();
    }
}

// GLOBAL: LEGOINDY 0x00ad8300
extern i32 memcard_deletestarted;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697ca0
void MenuUpdateDeleteConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            memcard_slot = -1;
            memcard_deleteneeded = 1;
            memcard_deletestarted = 0;
            BackupMenuNoFn();
            BackupMenuNoFn();
            NewMenuBatte(0x3f7, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        BackupMenu();
    }
}

// GLOBAL: LEGOINDY 0x00ad8348
extern f32 memcard_deleteresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697d20
void MenuUpdateDeleting(MENU *menu) {
    if (memcard_deleteneeded != 0 || memcard_deletemessage_delay > 0.0f) {
        memcard_deleteresult_delay = 1.5f;
        if (memcard_deleteneeded != 0 && memcard_cardchanged != 0) {
            memcard_deleteneeded = 0;
            memcard_deletefailed = 1;
        }
    }
    if (memcard_deleteresult_delay <= 0.0f) {
        BackupMenu();
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697d80
void MenuUpdateSaveConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            memcard_saveneeded = 1;
            memcard_savestarted = 0;
            memcard_savefailed = 0;
            BackupMenuNoFn();
            NewMenuBatte(0x3f1, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_Unk0096f874;
    }
}

// GLOBAL: LEGOINDY 0x00ad82dc
extern i32 memcard_savestarted;
// GLOBAL: LEGOINDY 0x00ad8328
extern f32 memcard_savemessage_delay;
// GLOBAL: LEGOINDY 0x00ad833c
extern f32 memcard_saveresult_delay;
// GLOBAL: LEGOINDY 0x00ad8368
extern i32 memcard_autosave;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697df0
void MenuUpdateSaving(MENU *menu) {
    if (memcard_saveneeded != 0) {
        memcard_savemessage_delay = 1.5f;
    }
    if (memcard_saveneeded != 0 || memcard_savestarted != 0 || memcard_savemessage_delay > 0.0f) {
        memcard_saveresult_delay = 1.5f;
        if (memcard_saveneeded != 0 && (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
            memcard_saveneeded = 0;
            memcard_savefailed = 1;
        }
    }
    if (memcard_saveresult_delay <= 0.0f) {
        if (memcard_savefailed != 0) {
            BackupMenu();
        } else if (memcard_autosave != 0 && g_saveSlotPrev != -1) {
            BackupMenuNoFn();
            BackupMenuNoFn();
            NewMenuBatte(0x3f2, 1, -1);
        } else {
            BackupMenuNoFn();
            BackupMenu();
        }
    }
}

// FUNCTION: LEGOINDY 0x00697eb0
void FUN_00697eb0(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        BackupMenuNoFn();
        NewMenuBatte(0x3f3, 0, -1);
    }
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        BackupMenu();
    }
}

// FUNCTION: LEGOINDY 0x00697f00
void FUN_00697f00(MENU *menu) {
    if (MenuASCancelFinished != 0) {
        MenuResult = 1;
        MenuASCancelFinished = 0;
        BackupMenu();
        return;
    }
    if (menu->confirm_pressed != 0) {
        if (memcard_savefailed != 0) {
            NewMenuBatte(0x3e8, -1, -1);
        }
        MenuSFX = g_Unk0096f874;
        MenuASCancelFinished = 1;
    }
}

void FUN_006977c0(MENU *menu);
// GLOBAL: LEGOINDY 0x00ad50d0
extern i32 saveload_slotused[];
// GLOBAL: LEGOINDY 0x00ad82bc
extern i32 g_unk00ad82bc;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697f60
void FUN_00697f60(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        FUN_006977c0(menu);
        return;
    }
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        if (menu->selected_row == 0) {
            g_unk00ad82bc = menu->selected_column - menu->first_column;
            if (saveload_slotused[g_unk00ad82bc] != 0) {
                NewMenuBatte(0x3f5, 1, -1);
            } else {
                MenuSFX = g_Unk0096f87c;
            }
        } else if (menu->selected_row == menu->last_row) {
            NewMenuBatte(0x3f9, 1, -1);
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00697ff0
void MenuUpdateLoadConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            MenuLoadStarted = 1;
            memcard_loadneeded = 1;
            memcard_loadstarted = 0;
            memcard_loadfailed = 0;
            memcard_loadcorrupt = 0;
            BackupMenuNoFn();
            NewMenuBatte(0x3f6, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        BackupMenu();
    }
}

// GLOBAL: LEGOINDY 0x00ad8324
extern f32 memcard_loadmessage_delay;
// GLOBAL: LEGOINDY 0x00ad8338
extern f32 memcard_loadresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00698070
void MenuUpdateLoading(MENU *menu) {
    if (memcard_loadneeded != 0) {
        memcard_loadmessage_delay = 1.5f;
    }
    if (memcard_loadneeded != 0 || memcard_loadstarted != 0 || memcard_loadmessage_delay > 0.0f) {
        memcard_loadresult_delay = 1.5f;
        if (memcard_loadneeded != 0 && (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
            memcard_loadneeded = 0;
            memcard_loadfailed = 1;
        }
    }
    if (memcard_loadresult_delay <= 0.0f) {
        if (memcard_loadfailed == 0 && memcard_loadcorrupt == 0) {
            if (memcard_autosave != 0 && g_saveSlotPrev != -1) {
                BackupMenuNoFn();
                BackupMenuNoFn();
                NewMenuBatte(0x3f2, 1, -1);
                return;
            }
            BackupMenuNoFn();
        }
        BackupMenu();
    }
}

// FUNCTION: LEGOINDY 0x00698130
void Unk_00698130(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_Unk0096f874;
        } else {
            BackupMenu();
            MenuSFX = g_Unk0096f874;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_Unk0096f874;
    }
}

// FUNCTION: LEGOINDY 0x00698180
void Unk_00698180(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_Unk0096f874;
        } else {
            BackupMenu();
            MenuSFX = g_Unk0096f874;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_Unk0096f874;
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x006981d0
void MenuUpdateFormatCancel(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            MenuSFX = g_Unk0096f874;
            if ((i32)MenuInfo[((MENU *)&GameMenu[GameMenuLevel - 1])->menu].data[0] == 0x3e8) {
                BackupMenuNoFn();
                NewMenuBatte(0x3f8, 1, -1);
            } else if ((i32)MenuInfo[((MENU *)&GameMenu[GameMenuLevel - 1])->menu].data[0] == 0x3f4) {
                BackupMenuNoFn();
                NewMenuBatte(0x3f9, 1, -1);
            } else {
                BackupMenu();
            }
        } else {
            MenuSFX = g_Unk0096f874;
            BackupMenuNoFn();
            NewMenuBatte(0x3ee, 1, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_Unk0096f874;
        BackupMenuNoFn();
        NewMenuBatte(0x3ee, 1, -1);
    }
}

// GLOBAL: LEGOINDY 0x00ad50fc
extern i32 g_unk00ad50fc;

// FUNCTION: LEGOINDY 0x00698280
void FUN_00698280(MENU *menu) {
    g_unk00ad8234 = 3;
    menu->previous_item = g_unk00ad8234;
    switch (g_unk00ad8234) {
        case 7:
            if (menu->confirm_pressed != 0) {
                g_unk00ad8234 = 3;
                MenuSFX = g_Unk0096f874;
                BackupMenu();
                return;
            }
            break;
        case 0:
            if (g_unk00ad50fc == 1) {
                g_unk00ad8248 = 1;
                Menu_LastFlow = 1;
            }
            break;
    }
    if (g_unk00ad8234 == 3) {
        BackupMenu();
        return;
    }
    if (g_unk00ad8234 != menu->previous_item) {
        if (g_unk00ad8234 != 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
        }
        menu->time_04 = 0.0f;
    }
}

// GLOBAL: LEGOINDY 0x00ad82f4
extern i32 memcard_autosaveinprogress;
// GLOBAL: LEGOINDY 0x00ad82e4
extern i32 memcard_autosaveneeded;
// GLOBAL: LEGOINDY 0x00ad833c
extern f32 g_unk00ad833c;
// GLOBAL: LEGOINDY 0x00ad82f0
extern f32 g_unk00ad82f0;
// GLOBAL: LEGOINDY 0x00ad823c
extern i32 g_unk00ad823c;

struct MenuIdxA {
    i16 menu;
    char pad[0xde];
};

struct MenuIdB {
    i32 id;
    char pad[0x18];
};

// GLOBAL: LEGOINDY 0x00ad793c
extern MenuIdxA g_unk00ad793c[];
// GLOBAL: LEGOINDY 0x0096f9c0
extern MenuIdB g_unk0096f9c0[];
// GLOBAL: LEGOINDY 0x00ad82bc
extern i32 g_unk00ad82bc;

// FUNCTION: LEGOINDY 0x00698300
i32 Unk_00698300(void) {
    return g_unk00ad82bc;
}

// FUNCTION: LEGOINDY 0x00698310
i32 MenuAutosaveBusyCheck(void) {
    i32 i = g_unk0096f864;
    if (i == -1) {
        return 0;
    }
    if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
        if (!(g_unk00ad833c > 0.0f) && !(g_unk00ad82f0 > 0.0f)) {
            if (g_unk00ad823c == 0) {
                return 0;
            }
            i32 id = g_unk0096f9c0[g_unk00ad793c[i].menu].id;
            if (id < 1000) {
                return 0;
            }
            if (id >= 1031) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00698390
i32 FUN_00698390(void) {
    if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
        if (!(g_unk00ad833c > 0.0f) && !(g_unk00ad82f0 > 0.0f)) {
            if (g_unk00ad823c == 0) {
                return 0;
            }
            switch (g_unk0096f9c0[g_unk00ad793c[g_unk0096f864].menu].id) {
                case 1001:
                case 1007:
                case 1009:
                case 1014:
                case 1015:
                    return 1;
                default:
                    return 0;
            }
        }
    }
    return 1;
}

extern void NuStringTableSetBank(unsigned int value);

extern void NuStringTableSetFormat(int value);

extern int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language);

extern unsigned short *NuStringTableGetByName(char *name);
// GLOBAL: LEGOINDY 0x0097077c
extern unsigned short *g_txt_GAMENAME;
// GLOBAL: LEGOINDY 0x00970780
extern unsigned short *g_txt_GAMETITLE;
// GLOBAL: LEGOINDY 0x00970784
extern unsigned short *g_txt_GAMESUBTITLE;
// GLOBAL: LEGOINDY 0x0096f8e4
extern unsigned short *g_txt_GEN_YES;
// GLOBAL: LEGOINDY 0x0096f8e8
extern unsigned short *g_txt_GEN_NO;
// GLOBAL: LEGOINDY 0x0096f8ec
extern unsigned short *g_txt_GEN_OK;
// GLOBAL: LEGOINDY 0x0096f8f0
extern unsigned short *g_txt_GEN_CANCEL;
// GLOBAL: LEGOINDY 0x0096f8f4
extern unsigned short *g_txt_GEN_RETRY;
// GLOBAL: LEGOINDY 0x0096f8f8
extern unsigned short *g_txt_GEN_SLOT;
// GLOBAL: LEGOINDY 0x0096f8fc
extern unsigned short *g_txt_GEN_PRESENT;
// GLOBAL: LEGOINDY 0x0096f900
extern unsigned short *g_txt_GEN_EMPTY;
// GLOBAL: LEGOINDY 0x0096f904
extern unsigned short *g_txt_GEN_NOSPACE;
// GLOBAL: LEGOINDY 0x0096f908
extern unsigned short *g_txt_GEN_CONTINUE;
// GLOBAL: LEGOINDY 0x0096f90c
extern unsigned short *g_txt_GEN_SAVEGAME;
// GLOBAL: LEGOINDY 0x0096f910
extern unsigned short *g_txt_GEN_LOADGAME;
// GLOBAL: LEGOINDY 0x0096f914
extern unsigned short *g_txt_GEN_DELETEGAME;
// GLOBAL: LEGOINDY 0x0096f918
extern unsigned short *g_txt_GEN_GAMESAVED;
// GLOBAL: LEGOINDY 0x0096f91c
extern unsigned short *g_txt_GEN_GAMEOVERWRITTEN;
// GLOBAL: LEGOINDY 0x0096f920
extern unsigned short *g_txt_GEN_GAMELOADED;
// GLOBAL: LEGOINDY 0x0096f924
extern unsigned short *g_txt_GEN_DELETING;
// GLOBAL: LEGOINDY 0x0096f928
extern unsigned short *g_txt_GEN_FORMATTING;
// GLOBAL: LEGOINDY 0x0096f930
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
// GLOBAL: LEGOINDY 0x0096f934
extern unsigned short *g_txt_GEN_CONFIRMLOAD;
// GLOBAL: LEGOINDY 0x0096f938
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
// GLOBAL: LEGOINDY 0x0096f93c
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
// GLOBAL: LEGOINDY 0x0096f940
extern unsigned short *g_txt_GEN_DOYOUWANTTOSTART;
// GLOBAL: LEGOINDY 0x0096f944
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
// GLOBAL: LEGOINDY 0x0096f948
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
// GLOBAL: LEGOINDY 0x0096f94c
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTFORMAT;
// GLOBAL: LEGOINDY 0x0096f950
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTSAVING;
// GLOBAL: LEGOINDY 0x0096f92c
extern unsigned short *g_txt_GEN_GAMEOVERWRITING;
// GLOBAL: LEGOINDY 0x0096f954
extern unsigned short *g_txt_GEN_NEWSAVE;
// GLOBAL: LEGOINDY 0x0096f958
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTLOADING;
// GLOBAL: LEGOINDY 0x0096f95c
extern unsigned short *g_txt_GEN_COMPLETED;
// GLOBAL: LEGOINDY 0x0096f960
extern unsigned short *g_txt_GEN_SELECT;
// GLOBAL: LEGOINDY 0x0096f964
extern unsigned short *g_txt_GEN_BACK;
// GLOBAL: LEGOINDY 0x0096f968
extern unsigned short *g_txt_GEN_VIBRATION;
// GLOBAL: LEGOINDY 0x0096f96c
extern unsigned short *g_txt_GEN_CONFIRMDELETE;
// GLOBAL: LEGOINDY 0x0096f970
extern unsigned short *g_txt_GEN_PROGRESS;
// GLOBAL: LEGOINDY 0x0096f974
extern unsigned short *g_txt_GEN_TIMEPLAYED;
// GLOBAL: LEGOINDY 0x0096f97c
extern unsigned short *g_txt_GEN_PCPRESSSTART;
// GLOBAL: LEGOINDY 0x0096f988
extern unsigned short *g_txt_GEN_PCPRESSSTARTFE;
// GLOBAL: LEGOINDY 0x0096f98c
extern unsigned short *g_txt_GEN_PCPRESSSTARTP1;
// GLOBAL: LEGOINDY 0x0096f990
extern unsigned short *g_txt_GEN_PCPRESSSTARTP2;
// GLOBAL: LEGOINDY 0x0096f980
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
// GLOBAL: LEGOINDY 0x0096f984
extern unsigned short *g_txt_GEN_CONFIRMDISABLESAVE;
// GLOBAL: LEGOINDY 0x0096f994
extern unsigned short *g_txt_PC_GAMESAVING;
// GLOBAL: LEGOINDY 0x0096f998
extern unsigned short *g_txt_PC_GAMELOADING;
// GLOBAL: LEGOINDY 0x0096f99c
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
// GLOBAL: LEGOINDY 0x0096f9a0
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
// GLOBAL: LEGOINDY 0x0096f9a4
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
// GLOBAL: LEGOINDY 0x0096f9a8
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
// GLOBAL: LEGOINDY 0x0096f9ac
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
// GLOBAL: LEGOINDY 0x0096f9b0
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
// GLOBAL: LEGOINDY 0x0096f9b4
extern unsigned short *g_txt_PC_DELETECOMPLETE;
// GLOBAL: LEGOINDY 0x0096f9b8
extern unsigned short *g_txt_PC_NOTENOUGHSPACE;
// GLOBAL: LEGOINDY 0x0096f978
extern unsigned short *g_txt_PC_CONTROLLERREMOVED;
struct PrimMtl;

void FUN_006cc500(u32 primitive_type, u32 vertex_format, PrimMtl *material);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

// FUNCTION: LEGOINDY 0x00698430
i32 Unk_00698430(void) {
    return MenuValidated != 0 ? g_unk00ad8244 : 0;
}

// FUNCTION: LEGOINDY 0x00698440
i32 Unk_00698440(void) {
    return MenuValidated != 0 ? g_unk00ad8248 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x00698450
i32 Menu_CurrentId(void) {
    return MenuInfo[g_unk00ad793c[g_unk0096f864].menu].data[0];
}

// GLOBAL: LEGOINDY 0x00ad83c8
extern i32 MenuMemCardFade;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00698480
void MenuDrawMemCardFade(void) {
    if (FUN_00698390()) {
        if (MenuMemCardFade < 0x80) {
            MenuMemCardFade += 8;
        }
    } else if (MenuMemCardFade > 0) {
        MenuMemCardFade -= 5;
    }
    if (MenuMemCardFade > 0) {
        NuPrimPushCoordSystemInline(2);
        FUN_006cc500(0x10, 5, (PrimMtl *)MenuFadeMtl);
        NuPrim2DAddCLR(MenuMemCardFade << 24);
        NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
        NuPrim2DAddCLR(MenuMemCardFade << 24);
        NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
        NuPrimFlushCount();
        NuPrimPopCoordSystemInline();
    }
}

// FUNCTION: LEGOINDY 0x00698540
void MenuLoadTechnicalStrings(char *filepath, char *language, VARIPTR *buffer, VARIPTR buffer_end) {
    NuStringTableSetBank(2);
    NuStringTableSetFormat(0);
    NuStringTableLoadCSV(filepath, buffer, buffer_end, "LABEL", language);
    g_txt_GAMENAME = NuStringTableGetByName("GAMENAME");
    g_txt_GAMETITLE = NuStringTableGetByName("GAMETITLE");
    g_txt_GAMESUBTITLE = NuStringTableGetByName("GAMESUBTITLE");
    g_txt_GEN_YES = NuStringTableGetByName("GEN_YES");
    g_txt_GEN_NO = NuStringTableGetByName("GEN_NO");
    g_txt_GEN_OK = NuStringTableGetByName("GEN_OK");
    g_txt_GEN_CANCEL = NuStringTableGetByName("GEN_CANCEL");
    g_txt_GEN_RETRY = NuStringTableGetByName("GEN_RETRY");
    g_txt_GEN_SLOT = NuStringTableGetByName("GEN_SLOT");
    g_txt_GEN_PRESENT = NuStringTableGetByName("GEN_PRESENT");
    g_txt_GEN_EMPTY = NuStringTableGetByName("GEN_EMPTY");
    g_txt_GEN_NOSPACE = NuStringTableGetByName("GEN_NOSPACE");
    g_txt_GEN_CONTINUE = NuStringTableGetByName("GEN_CONTINUE");
    g_txt_GEN_SAVEGAME = NuStringTableGetByName("GEN_SAVEGAME");
    g_txt_GEN_LOADGAME = NuStringTableGetByName("GEN_LOADGAME");
    g_txt_GEN_DELETEGAME = NuStringTableGetByName("GEN_DELETEGAME");
    g_txt_GEN_GAMESAVED = NuStringTableGetByName("GEN_GAMESAVED");
    g_txt_GEN_GAMEOVERWRITTEN = NuStringTableGetByName("GEN_GAMEOVERWRITTEN");
    g_txt_GEN_GAMELOADED = NuStringTableGetByName("GEN_GAMELOADED");
    g_txt_GEN_DELETING = NuStringTableGetByName("GEN_DELETING");
    g_txt_GEN_FORMATTING = NuStringTableGetByName("GEN_FORMATTING");
    g_txt_GEN_CORRUPTLOAD = NuStringTableGetByName("GEN_CORRUPTLOAD");
    g_txt_GEN_CONFIRMLOAD = NuStringTableGetByName("GEN_CONFIRMLOAD");
    g_txt_GEN_CONFIRMSAVE = NuStringTableGetByName("GEN_CONFIRMSAVE");
    g_txt_GEN_CONFIRMOVERWRITE = NuStringTableGetByName("GEN_CONFIRMOVERWRITE");
    g_txt_GEN_DOYOUWANTTOSTART = NuStringTableGetByName("GEN_DOYOUWANTTOSTART");
    g_txt_GEN_DOYOUWANTTOABORT = NuStringTableGetByName("GEN_DOYOUWANTTOABORT");
    g_txt_GEN_DOYOUWANTTOABORTLOAD = NuStringTableGetByName("GEN_DOYOUWANTTOABORTLOAD");
    g_txt_GEN_DOYOUWANTTOABORTFORMAT = NuStringTableGetByName("GEN_DOYOUWANTTOABORTFORMAT");
    g_txt_GEN_CONTINUEWITHOUTSAVING = NuStringTableGetByName("GEN_CONTINUEWITHOUTSAVING");
    g_txt_GEN_GAMEOVERWRITING = NuStringTableGetByName("GEN_GAMEOVERWRITING");
    g_txt_GEN_NEWSAVE = NuStringTableGetByName("GEN_NEWSAVE");
    g_txt_GEN_CONTINUEWITHOUTLOADING = NuStringTableGetByName("GEN_CONTINUEWITHOUTLOADING");
    g_txt_GEN_COMPLETED = NuStringTableGetByName("GEN_COMPLETED");
    g_txt_GEN_SELECT = NuStringTableGetByName("GEN_SELECT");
    g_txt_GEN_BACK = NuStringTableGetByName("GEN_BACK");
    g_txt_GEN_VIBRATION = NuStringTableGetByName("GEN_VIBRATION");
    g_txt_GEN_CONFIRMDELETE = NuStringTableGetByName("GEN_CONFIRMDELETE");
    g_txt_GEN_PROGRESS = NuStringTableGetByName("GEN_PROGRESS");
    g_txt_GEN_TIMEPLAYED = NuStringTableGetByName("GEN_TIMEPLAYED");
    g_txt_GEN_PCPRESSSTART = NuStringTableGetByName("GEN_PCPRESSSTART");
    g_txt_GEN_PCPRESSSTARTFE = NuStringTableGetByName("GEN_PCPRESSSTARTFE");
    g_txt_GEN_PCPRESSSTARTP1 = NuStringTableGetByName("GEN_PCPRESSSTARTP1");
    g_txt_GEN_PCPRESSSTARTP2 = NuStringTableGetByName("GEN_PCPRESSSTARTP2");
    g_txt_GEN_OVERWRITEWARNING = NuStringTableGetByName("GEN_OVERWRITEWARNING");
    g_txt_GEN_CONFIRMDISABLESAVE = NuStringTableGetByName("GEN_CONFIRMDISABLESAVE");
    g_txt_PC_GAMESAVING = NuStringTableGetByName("PC_GAMESAVING");
    g_txt_PC_GAMELOADING = NuStringTableGetByName("PC_GAMELOADING");
    g_txt_PC_FAILEDTOLOAD = NuStringTableGetByName("PC_FAILEDTOLOAD");
    g_txt_PC_FAILEDTOSAVE = NuStringTableGetByName("PC_FAILEDTOSAVE");
    g_txt_PC_FAILEDTOOVERWRITE = NuStringTableGetByName("PC_FAILEDTOOVERWRITE");
    g_txt_PC_NODATAAVAILABLE = NuStringTableGetByName("PC_NODATAAVAILABLE");
    g_txt_PC_AUTOSAVE_ENABLED = NuStringTableGetByName("PC_AUTOSAVE_ENABLED");
    g_txt_PC_FORMATTINGCOMPLETE = NuStringTableGetByName("PC_FORMATTINGCOMPLETE");
    g_txt_PC_DELETECOMPLETE = NuStringTableGetByName("PC_DELETECOMPLETE");
    g_txt_PC_NOTENOUGHSPACE = NuStringTableGetByName("PC_NOTENOUGHSPACE");
    g_txt_PC_CONTROLLERREMOVED = NuStringTableGetByName("PC_CONTROLLERREMOVED");
}
