// gameapi/menu_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

// Empty and never called, like the debug reports of AIBugPit.cpp.
void Unk_00695f30(void) {
}

void Unk_00695f40(void) {
}

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 MenuSFX = -1;
}
i32 GameMenuLevel = -1;
i32 MenuLanguages = 1;
i32 MenusUsed = 31;
i32 MENUSFX_MENUMOVE = -1;
i32 g_unk0096f874 = -1;
i32 MENUSFX_MENUBACK = -1;
i32 MENUSFX_MENUNOENTRY = -1;
i32 g_enableButtonPrompts = 1;
f32 g_menuPromptAlphaMin = 0.3f;

// What the menu with this id does. MenuInfo holds these.
typedef struct MENUFNINFO_s {
    i32 id;
    void (*enter_fn)(struct menu_s *menu);
    void (*draw_fn)(struct menu_s *menu);
    void (*update_fn)(struct menu_s *menu);
    void (*exit_fn)(struct menu_s *menu);
    i16 memory_x;
    i16 memory_y;
    u8 wrap_rows;
    i8 confirm_prompt;
    i8 cancel_prompt;
} MENUFNINFO;

#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/legogame/windowoptions_unk.h"
extern MENUFNINFO MenuInfo[0x64]; // first 0x1f reserved
static u8 MENUHEADERR = 0;
extern u8 MENUNORMALB;
extern "C" u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern "C" u8 MENUFLASH0R;
extern "C" u8 MENUFLASH1G;
static i32 header_r = 0;
extern char MenuHeader[];
static u8 MENUHEADERG = 0x7f;
static u8 MENUHEADERB = 0xff;
static i32 header_g = 0;
static i32 header_b = 0;
extern void (*drawslotinfofn)(f32, f32, i32, i32);
extern i32 MenuFadeEnabled;
extern i32 MenuDrawDropShadows;
extern NUMTL *MenuFadeMtl;

extern "C" NUMTL *NuMtlCreate(i32 count);

extern "C" void NuMtlUpdate(NUMTL *mtl);

void Unk_00519930(i32 unk);
extern i32 g_shadowMethod;
extern i32 g_menuShadowsLocked;
extern i32 g_menuMultisampleMode;
extern u8 g_menuMultisampleAvailable;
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

struct Unk_006960d0_s {
    u8 unk_00[0x434];
    i32 value; // 0x434
    i32 Get();
};

extern i32 g_pcStringsInit;
void PCInitStrings(void);
extern const char *g_pcStringTable[40];

i32 Unk_006960d0_s::Get() {
    return value;
}

struct Unk_006960e0_s {
    u8 unk_00[0x452];
    u8 a; // 0x452
    u8 b; // 0x453
    i32 Get();
};

// from lb1 legogame/pc/unk_00532960.cpp
i32 Unk_006960e0_s::Get() {
    if (b && a) {
        return 1;
    }
    return 0;
}

struct Unk_00696100 {
    i32 FUN_00696100();
    char pad[0x46d];
    u8 a;
    u8 b;
};

// from lb1 legogame/pc/unk_00532960.cpp
i32 Unk_00696100::FUN_00696100() {
    if (b && a) {
        return 1;
    }
    return 0;
}

int MenuFlagsView::Check() {
    return b && a;
}

struct Unk_00696160_s {
    u8 unk_00[0x434];
    i32 value; // 0x434
    void Set(i32 v);
};

struct Unk_00696140_s {
    u8 unk_00[0x476];
    u8 value; // 0x476
    u8 Get();
};

u8 Unk_00696140_s::Get() {
    return value;
}

struct Unk_00696150_s {
    u8 unk_00[0x477];
    u8 value; // 0x477
    u8 Get();
};

u8 Unk_00696150_s::Get() {
    return value;
}

void Unk_00696160_s::Set(i32 v) {
    value = v;
}

struct Unk_00696180_s {
    u8 unk_00[0x476];
    u8 value; // 0x476
    void Set(u8 v);
};

struct Unk_00696170_s {
    u8 unk_00[0x472];
    u8 value; // 0x472
    void Set(u8 v);
};

void Unk_00696170_s::Set(u8 v) {
    value = v;
}

void Unk_00696180_s::Set(u8 v) {
    value = v;
}

struct Unk_00696190_s {
    u8 unk_00[0x47c];
    i32 value; // 0x47c
    void Set(i32 v);
};

void Unk_00696190_s::Set(i32 v) {
    value = v;
}

PC_DISPLAY_MODE *PC_DEVICE_BACKEND::GetDisplayMode(i32 index) {
    return &display_modes[index];
}

struct Unk_006961b0_s {
    u8 unk_00[0x638];
    i32 value; // 0x638
    i32 Get();
};

i32 Unk_006961b0_s::Get() {
    return value;
}

// name is a pairing hint (saga-pc-guess): verify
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

i32 Unk_006961f0_s::Get() {
    return value;
}

struct Unk_00696200_s {
    u8 unk_00[0x66c];
    u8 value; // 0x66c
    u8 Get();
};

u8 Unk_00696200_s::Get() {
    return value;
}

struct Unk_00696210_s {
    u8 unk_00[0x670];
    i32 value; // 0x670
    i32 Get();
};

i32 Unk_00696210_s::Get() {
    return value;
}

struct PCSettingsManager {
    i32 file_version;
    char path[0x400];
    const char *p404;
    u8 f408;
    u8 gap409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 gap429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 gap43a[0x43c - 0x43a];
    i32 f43c;
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 gap44d[0x450 - 0x44d];
    bool invert_y;
    bool vibration;
    bool f452;
    bool bloom_enabled;
    bool f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457[0x458 - 0x457];
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    u8 f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool allow_vendor_extensions;
    u8 use_hires;
    u8 use_hires_pending;
    u8 f477;
    u8 f478;

    i32 FUN_00696100();
    i32 FUN_00696120();
    void FUN_0051ca30();
    void SetV(i32 v);
};

extern PCSettingsManager g_PCSettings;

// from lb1 gameapi/menu_unk.cpp
bool Unk696310::Differs() {
    i32 both97;
    i32 both9a;
    if (f0 != g_PCSettings.widescreen) {
        return true;
    }
    if ((f4 == 1) != g_PCSettings.shadows_enabled) {
        return true;
    }
    if (f8 != g_PCSettings.f464) {
        return true;
    }
    if ((fc == 1) != (u8)(both97 = g_PCSettings.bloom_enabled && g_PCSettings.f452)) {
        return true;
    }
    if ((f10 == 1) != (u8)(both9a = g_PCSettings.dof_enabled && g_PCSettings.f455)) {
        return true;
    }
    if ((f14 == 1) != (u8)g_PCSettings.FUN_00696100()) {
        return true;
    }
    if ((f18 == 1) != g_PCSettings.use_hires_pending) {
        return true;
    }
    if (f1c != g_PCSettings.texture_quality) {
        return true;
    }
    if ((f20 == 1) != (u8)g_PCSettings.FUN_00696120()) {
        return true;
    }
    return false;
}

// from lb1 gameapi/menu_unk.cpp
void Unk696310::Fill() {
    f0 = g_PCSettings.widescreen;
    f4 = g_PCSettings.shadows_enabled != 0;
    f8 = g_PCSettings.f464;
    i32 v = g_PCSettings.bloom_enabled && g_PCSettings.f452;
    fc = (u8)v != 0;
    v = g_PCSettings.dof_enabled && g_PCSettings.f455;
    f10 = (u8)v != 0;
    v = g_PCSettings.speed_blur_enabled && g_PCSettings.f46d;
    f14 = (u8)v != 0;
    f18 = g_PCSettings.use_hires_pending != 0;
    f1c = g_PCSettings.texture_quality;
    v = g_PCSettings.edge_aaenabled && g_PCSettings.f471;
    f20 = (u8)v;
}

extern i32 g_unk009cc2fc;
extern i32 g_unk00ae05a8;

// from lb1 gameapi/menu_unk.cpp
void Unk696310::Apply() {
    g_PCSettings.SetV(f0);
    g_PCSettings.FUN_0051ca30();
    i32 t = g_PCSettings.widescreen;
    if (t == 3) {
        t = g_unk009cc2fc;
    }
    g_unk00ae05a8 = t;
    g_PCSettings.shadows_enabled = f4 == 1;
    g_PCSettings.f464 = f8;
    g_PCSettings.bloom_enabled = fc == 1;
    g_PCSettings.dof_enabled = f10 == 1;
    g_PCSettings.speed_blur_enabled = f14 == 1;
    g_PCSettings.use_hires_pending = f18 == 1;
    g_PCSettings.texture_quality = f1c;
    g_PCSettings.edge_aaenabled = f20 == 1;
    g_PCSettings.FUN_0051ca30();
}

struct Unk6befa0 {
    i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void Fill();
    void Apply();
    bool Differs();
};

extern "C" PC_WINDOW_OPTIONS PcWindowOptions;

struct Unk_005329c0 {
    i32 FUN_005329c0();
};

struct Unk6963e0Settings {
    void SetV(i32 v);
    void FUN_0051ca30();
};

extern Unk696310 g_unk00ad81ec;

void Unk_00696480(void) {
    g_unk00ad81ec.Fill();
}

void Unk_00696490(void) {
}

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

i32 MenuCanChangeShadows(void) {
    return g_menuShadowsLocked == 0 || g_shadowMethod == 1;
}

void Unk_00696500(void) {
    g_unk00ad81ec.Fill();
}

void Unk_00696510(void) {
}

extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;

// name is a pairing hint (saga-pc-guess): verify
void MenuEnterVideoConfirm(MENU *menu) {
    MenuVideoConfirmDuration = 15.0f;
    MenuVideoConfirmWait = 3;
    menu->selected_row = 1;
}

void Unk_00696550(void) {
}

void Unk_00696560(i16 *menu) {
    menu[5] = 0;
}

void Unk_00696570(void) {
}

void Unk_00696580(i16 *menu) {
    menu[5] = 0;
}

void Unk_00696590(void) {
}

void Unk_006965a0(void) {
}

void Unk_006965b0(void) {
}

void Unk_006965c0(void) {
}

void Unk_006965d0(void) {
}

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
    header_r = MENUHEADERR;
    MenuHeader[0] = '\0';
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;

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

extern GAMEMENU_s GameMenu[10];
// from saga-pc gameapi/gamemenuall.cpp
struct menu_s;
extern void (*drawslotsfn)(struct menu_s *, f32);

void MenuInitialise(MENUFNINFO *menu_info, i32 menu_id_count, i32 language_count, void (*draw_save_slots_fn)(struct menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled) {
    MenuInitialiseEx(menu_info, menu_id_count, language_count, NULL, is_fade_enabled, is_shadow_enabled);
    if (draw_save_slots_fn != NULL) {
        drawslotsfn = draw_save_slots_fn;
    }
}

u8 MENUNORMALR = 255;
u8 MENUNORMALG = 127;
u8 MENUNORMALB = 0;
u8 MENUENTRYR = 0;
u8 MENUENTRYG = 127;
u8 MENUENTRYB = 255;
u8 MENUWARNR = 0xff;
u8 MENUWARNG = 0;
u8 MENUWARNB = 0;
u8 MENUFLASH0R = 0;
u8 MENUFLASH0G = 255;
u8 MENUFLASH0B = 255;
u8 MENUFLASH1R = 127;
u8 MENUFLASH1G = 0;
u8 MENUFLASH1B = 255;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r, u8 entry_g, u8 entry_b, u8 header_r, u8 header_g, u8 header_b,
                    u8 warn_r, u8 warn_g, u8 warn_b, u8 flash0_r, u8 flash0_g, u8 flash0_b, u8 flash1_r, u8 flash1_g, u8 flash1_b) {
    MENUNORMALR = normal_r;
    MENUNORMALG = normal_g;
    MENUNORMALB = normal_b;
    MENUENTRYR = entry_r;
    MENUENTRYG = entry_g;
    MENUENTRYB = entry_b;
    MENUHEADERR = header_r;
    MENUHEADERG = header_g;
    MENUHEADERB = header_b;
    MENUWARNR = warn_r;
    MENUWARNG = warn_g;
    MENUWARNB = warn_b;
    MENUFLASH0R = flash0_r;
    MENUFLASH0G = flash0_g;
    MENUFLASH0B = flash0_b;
    MENUFLASH1R = flash1_r;
    MENUFLASH1G = flash1_g;
    MENUFLASH1B = flash1_b;
}

extern f32 menu_pulsate_speed;

void MenuSetPulsateSpeed(f32 speed) {
    menu_pulsate_speed = speed;
}

extern f32 MenuTopY;
extern f32 MENUBOTY;

void _MenuSetTopBottom(f32 top, f32 bottom) {
    MenuTopY = top;
    MENUBOTY = bottom;
}
struct menu_s;
extern void (*predrawfn)(menu_s *menu);
extern void (*headerdrawfn)(void);

void MenuSetPreDrawFn(void (*fn)(menu_s *menu)) {
    predrawfn = fn;
}

void MenuSetHeaderDrawFn(void (*fn)(void)) {
    headerdrawfn = fn;
}

// from saga legoapi/menus/screens/gamemenuall.cpp
void MenuReset(void) {
    memset(GameMenu, 0, sizeof(GameMenu));
    GameMenu[0].menu = -1;
    MenuSFX = -1;
    GameMenuLevel = 0;
    Unk_00519930(-1);
}

extern "C" i32 saveload_slotused[];
extern i32 memcard_slot;
extern i32 Menu_InHeaderSave;

void MenuRegisterSoundFX(int a, int b, int c, int d) {
    MENUSFX_MENUMOVE = a;
    g_unk0096f874 = b;
    MENUSFX_MENUBACK = c;
    MENUSFX_MENUNOENTRY = d;
}

// does not compile yet: C2039: 'memory_x' : is not a member of 'MENUFNINFO_s'

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRememberCursor(MENU *menu) {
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

extern "C" i32 MenuA;
extern i32 MenuValidated;
extern i32 CurrentMenuId;

typedef void (*MENUEXITFN)(MENU *);

void APIMenuDrawMemCardSlots(struct menu_s *, f32);

void (*drawslotsfn)(MENU *, f32) = APIMenuDrawMemCardSlots;

void DrawMenuHeader(void);

void (*headerdrawfn)(void) = DrawMenuHeader;
f32 MenuTopY = 0.8f;
f32 MENUBOTY = -0.75f;
f32 g_unk0096f89c = -0.8f;
f32 g_unk0096f8a0 = 0.8f;
extern "C" {
    f32 dme_sx = 1.0f;
    f32 dme_sy = 1.0f;
}
f32 g_unk0096f8c4 = 1.25f;
char *g_unk0096f8c8 = "English";
char *g_unk0096f8cc = "Fran\xc3\xa7"
                      "ais";
char *g_unk0096f8d0 = "Deutsch";
char *g_unk0096f8d4 = "Italiano";
char *g_unk0096f8d8 = "Espa\xc3\xb1ol";
char *g_unk0096f8dc = "Dansk";
char *g_unk0096f8e0 = "Nederlands";
u16 *apitxt_YES = (u16 *)"Yes";
u16 *apitxt_NO = (u16 *)"No";
u16 *apitxt_OK = (u16 *)"OK";
u16 *apitxt_CANCEL = (u16 *)"Cancel";
u16 *apitxt_RETRY = (u16 *)"Retry";
u16 *apitxt_SLOT = (u16 *)"Profile";
u16 *apitxt_PRESENT = (u16 *)"Present";
u16 *apitxt_EMPTY = (u16 *)"Empty";
u16 *apitxt_NOSPACE = (u16 *)"No Space";

u16 *g_txt_GEN_CONTINUE = (u16 *)"Continue";
char *apitxt_SAVEGAME = "Save Game";
u16 *apitxt_LOADGAME = (u16 *)"Load Game";
u16 *apitxt_DELETEGAME = (u16 *)"Delete Game";
u16 *apitxt_GAMESAVED = (u16 *)"Save Successful";

u16 *g_txt_GEN_GAMEOVERWRITTEN = (u16 *)"Overwrite Successful";
u16 *apitxt_GAMELOADED = (u16 *)"Game Loaded";
u16 *apitxt_DELETING = (u16 *)"Deleting data.";
u16 *apitxt_FORMATTING = (u16 *)"Formatting.";

u16 *g_txt_GEN_GAMEOVERWRITING = (u16 *)"Overwriting data.";
u16 *g_txt_GEN_CORRUPTLOAD = (u16 *)"Load Corrupted";
u16 *apitxt_CONFIRMLOAD = (u16 *)"Confirm Load?";
u16 *apitxt_CONFIRMSAVE = (u16 *)"Confirm Save?";
u16 *apitxt_CONFIRMOVERWRITE = (u16 *)"Are you sure you wish to overwrite this save file?";

u16 *g_txt_GEN_DOYOUWANTTOSTART = (u16 *)"Do you want to start the game?";
u16 *apitxt_DOYOUWANTTOABORT = (u16 *)"Do you want to cancel the Save?";
u16 *apitxt_DOYOUWANTTOABORTLOAD = (u16 *)"Do you want to cancel the Load?";
u16 *apitxt_DOYOUWANTTOABORTFORMAT = (u16 *)"Do you want to cancel the Format?";

u16 *g_txt_GEN_CONTINUEWITHOUTSAVING = (u16 *)"Continue without Saving";

u16 *g_txt_GEN_CONTINUEWITHOUTLOADING = (u16 *)"Continue without loading";

u16 *g_txt_GEN_COMPLETED = (u16 *)"Completed";

u16 *g_txt_GEN_SELECT = (u16 *)"Select";
u16 *g_txt_GEN_BACK = (u16 *)"Back";
u16 *g_txt_GEN_VIBRATION = (u16 *)"Vibration";
u16 *apitxt_CONFIRMDELETE = (u16 *)"Are you sure you wish to delete this save file?";

u16 *g_txt_GEN_PROGRESS = (u16 *)"Progress: %.1f%%";

u16 *g_txt_GEN_TIMEPLAYED = (u16 *)"Time Played: %s";

u16 *g_txt_PC_CONTROLLERREMOVED = (u16 *)"The controller in controller port %i has been removed. Please insert a controller into "
                                         "controller port %i to continue with the game.";

u16 *g_txt_GEN_PCPRESSSTART = (u16 *)"Press START";
u16 *g_txt_GEN_OVERWRITEWARNING = (u16 *)"Overwriting this save file will delete all previous progress stored in that file.";

u16 *g_txt_GEN_CONFIRMDISABLESAVE = (u16 *)"Are you sure you want to continue without progress being saved?";

extern "C" {
    u16 *g_txt_GEN_PCPRESSSTARTFE = (u16 *)"FE Start?";
}

u16 *g_txt_GEN_PCPRESSSTARTP1 = (u16 *)"P1 ?";

u16 *g_txt_GEN_PCPRESSSTARTP2 = (u16 *)"P2 ?";
u16 *apitxt_GAMESAVING = (u16 *)"Saving game...";
u16 *apitxt_GAMELOADING = (u16 *)"Loading game...";
u16 *apitxt_FAILEDTOLOAD = (u16 *)"Failed to Load";
u16 *apitxt_FAILEDTOSAVE = (u16 *)"Failed to Save";
u16 *apitxt_FAILEDTOOVERWRITE = (u16 *)"Failed to Overwrite";
u16 *apitxt_NODATAAVAILABLE = (u16 *)"No %s data present";
u16 *g_txt_PC_AUTOSAVE_ENABLED = (u16 *)"Autosave will now use Game %i";
u16 *apitxt_FORMATTINGCOMPLETE = (u16 *)"Formatting complete";
u16 *apitxt_DELETECOMPLETE = (u16 *)"Delete complete";
u16 *apitxt_NOTENOUGHSPACE = (u16 *)"Insufficient drive space to save games.";
char *g_unk0096f9bc = " ";

void MenuEnterSave(struct menu_s *);
void MenuDrawSave(struct menu_s *);
void Unk_006979a0(struct menu_s *);
void Unk_00697900(void);
void Unk_00697980(void);
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu);
void Unk_00697730(void);
void Unk_0069e320(void);
void MenuUpdateNotEnoughSpace(struct menu_s *);
void Unk_00697740(void);
void MenuDrawNoMemoryCard(struct menu_s *);
void MenuUpdateNoMemoryCard(struct menu_s *);
void MenuDrawNotEnoughSpace(struct menu_s *);
void Unk_00697b30(void);
void MenuDrawWarningCancel(struct menu_s *);
void Unk_00697b40(struct menu_s *);
void Unk_00697990(void);
void Unk_00697b70(struct menu_s *);
extern "C" void MenuDrawFormatting(menu_s *);
void MenuUpdateFormatting(struct menu_s *);
void MenuEnterSaveConfirm(struct menu_s *);
void MenuDrawSaveConfirm(struct menu_s *);
void MenuUpdateSaveConfirm(struct menu_s *);
void MenuDrawSaving(struct menu_s *);
void MenuUpdateSaving(struct menu_s *);
void Unk_00697780(void);
void MenuDrawWarningOk(struct menu_s *);
void FUN_00697eb0(struct menu_s *);
void MenuEnterAutoSaveCancel(struct menu_s *);
void MenuDrawAutoSaveCancel(struct menu_s *);
void FUN_00697f00(struct menu_s *);
void FUN_006977c0(struct menu_s *);
void MenuDrawLoad(struct menu_s *);
void FUN_00697f60(struct menu_s *);
void Unk_00697910(void);
void MenuDrawLoadConfirm(struct menu_s *);
void MenuUpdateLoadConfirm(struct menu_s *);
void MenuDrawLoading(struct menu_s *);
void MenuUpdateLoading(struct menu_s *);
void MenuDrawDeleting(struct menu_s *);
void MenuUpdateDeleting(struct menu_s *);
void Unk_00697890(void);
void MenuDrawSaveCancel(struct menu_s *);
void Unk_00698130(struct menu_s *);
void MenuDrawLoadCancel(struct menu_s *);
void Unk_00698180(struct menu_s *);
void MenuDrawFormatCancel(struct menu_s *);
void MenuUpdateFormatCancel(struct menu_s *);
void Unk_006978a0(void);
void Unk_0069f190(void);
void FUN_00698280(struct menu_s *);
void Unk_00697920(void);
void MenuDrawFileCorrupt(struct menu_s *);
void FUN_00697b90(struct menu_s *);
void MenuEnterHeaderSave(void);
void Unk_006978e0(void);
void MenuDrawDeleteConfirm(struct menu_s *);
void MenuUpdateDeleteConfirm(struct menu_s *);
extern "C" void MenuPCVideoSettingsDraw(menu_s *);
void Unk_0069c0f0(struct menu_s *);
void FUN_0069f5f0(menu_s *);
void FUN_0069c2e0(menu_s *);
extern "C" void MenuPCConfirmSettingsDraw(menu_s *);
void Unk_0069c500(struct menu_s *);
void FUN_0069fca0(struct menu_s *);
void MenuUpdateHiresNotice(struct menu_s *);
void MenuDrawQuit(struct menu_s *);
extern "C" void MenuUpdateQuit(menu_s *);

MENUFNINFO MenuInfo[0x64] = {
    {1000, MenuEnterSave, MenuDrawSave, Unk_006979a0, (void (*)(struct menu_s *))Unk_00697900, -1, -1, 0, 1},
    {1001, NULL, (void (*)(struct menu_s *))Unk_00697980, MenuUpdateDoNotRemoveCard, NULL, -1, -1},
    {1002, (void (*)(struct menu_s *))Unk_00697730, (void (*)(struct menu_s *))Unk_0069e320, MenuUpdateNotEnoughSpace, NULL, -1, -1, 0, 1},
    {1004, (void (*)(struct menu_s *))Unk_00697740, MenuDrawNoMemoryCard, MenuUpdateNoMemoryCard, NULL, -1, -1, 0, 1},
    {1003, NULL, MenuDrawNotEnoughSpace, (void (*)(struct menu_s *))Unk_00697b30, NULL, -1, -1, 0, 1},
    {1005, NULL, MenuDrawWarningCancel, Unk_00697b40, NULL, -1, -1, 0, 1},
    {1006, NULL, (void (*)(struct menu_s *))Unk_00697990, Unk_00697b70, NULL, -1, -1, 0, 1},
    {1007, NULL, MenuDrawFormatting, MenuUpdateFormatting, NULL, -1, -1},
    {1008, MenuEnterSaveConfirm, MenuDrawSaveConfirm, MenuUpdateSaveConfirm, NULL, -1, -1, 0, 1, 1},
    {1009, NULL, MenuDrawSaving, MenuUpdateSaving, NULL, -1, -1},
    {1010, (void (*)(struct menu_s *))Unk_00697780, MenuDrawWarningOk, FUN_00697eb0, NULL, -1, -1, 0, 1},
    {1011, MenuEnterAutoSaveCancel, MenuDrawAutoSaveCancel, FUN_00697f00, NULL, -1, -1, 0, 1},
    {1012, FUN_006977c0, MenuDrawLoad, FUN_00697f60, (void (*)(struct menu_s *))Unk_00697910, -1, -1, 0, 1},
    {1013, NULL, MenuDrawLoadConfirm, MenuUpdateLoadConfirm, NULL, -1, -1, 0, 1, 1},
    {1014, NULL, MenuDrawLoading, MenuUpdateLoading, NULL, -1, -1},
    {1015, NULL, MenuDrawDeleting, MenuUpdateDeleting, NULL, -1, -1},
    {1016, (void (*)(struct menu_s *))Unk_00697890, MenuDrawSaveCancel, Unk_00698130, NULL, -1, -1, 0, 1, 1},
    {1017, NULL, MenuDrawLoadCancel, Unk_00698180, NULL, -1, -1, 0, 1, 1},
    {1018, NULL, MenuDrawFormatCancel, MenuUpdateFormatCancel, NULL, -1, -1, 0, 1, 1},
    {1019, (void (*)(struct menu_s *))Unk_006978a0, (void (*)(struct menu_s *))Unk_0069f190, FUN_00698280,
     (void (*)(struct menu_s *))Unk_00697920, -1, -1, 0, 1},
    {1020, NULL, MenuDrawFileCorrupt, FUN_00697b90, NULL, -1, -1, 0, 1},
    {1021, (void (*)(struct menu_s *))MenuEnterHeaderSave, NULL, NULL, NULL, -1, -1},
    {1022, (void (*)(struct menu_s *))Unk_006978e0, NULL, NULL, NULL, -1, -1},
    {1023, NULL, MenuDrawDeleteConfirm, MenuUpdateDeleteConfirm, NULL, -1, -1, 0, 1, 1},
    {1024, NULL, NULL, NULL, NULL, -1, -1},
    {1025, (void (*)(struct menu_s *))Unk_00696480, MenuPCVideoSettingsDraw, Unk_0069c0f0, (void (*)(struct menu_s *))Unk_00696490, -1, -1,
     0, 1, 1},
    {1026, (void (*)(struct menu_s *))Unk_00696500, FUN_0069f5f0, FUN_0069c2e0, (void (*)(struct menu_s *))Unk_00696510, -1, -1, 0, 1, 1},
    {1027, MenuEnterVideoConfirm, MenuPCConfirmSettingsDraw, Unk_0069c500, (void (*)(struct menu_s *))Unk_00696550, -1, -1},
    {1028, (void (*)(struct menu_s *))Unk_00696560, FUN_0069fca0, MenuUpdateHiresNotice, (void (*)(struct menu_s *))Unk_00696570, -1, -1},
    {1029, (void (*)(struct menu_s *))Unk_00696580, MenuDrawQuit, MenuUpdateQuit, (void (*)(struct menu_s *))Unk_00696590, -1, -1},
    {1030, (void (*)(struct menu_s *))Unk_006965a0, (void (*)(struct menu_s *))Unk_006965b0, (void (*)(struct menu_s *))Unk_006965c0,
     (void (*)(struct menu_s *))Unk_006965d0, -1, -1},
    {0}};

void MenuEnterSave(struct menu_s *);
void MenuDrawSave(struct menu_s *);
void Unk_006979a0(struct menu_s *);
void Unk_00697900(void);
void Unk_00697980(void);
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu);
void Unk_00697730(void);
void Unk_0069e320(void);
void MenuUpdateNotEnoughSpace(struct menu_s *);
void Unk_00697740(void);
void MenuDrawNoMemoryCard(struct menu_s *);
void MenuUpdateNoMemoryCard(struct menu_s *);
void MenuDrawNotEnoughSpace(struct menu_s *);
void Unk_00697b30(void);
void MenuDrawWarningCancel(struct menu_s *);
void Unk_00697b40(struct menu_s *);
void Unk_00697990(void);
void Unk_00697b70(struct menu_s *);
extern "C" void MenuDrawFormatting(menu_s *);
void MenuUpdateFormatting(struct menu_s *);
void MenuEnterSaveConfirm(struct menu_s *);
void MenuDrawSaveConfirm(struct menu_s *);
void MenuUpdateSaveConfirm(struct menu_s *);
void MenuDrawSaving(struct menu_s *);
void MenuUpdateSaving(struct menu_s *);
void Unk_00697780(void);
void MenuDrawWarningOk(struct menu_s *);
void FUN_00697eb0(struct menu_s *);
void MenuEnterAutoSaveCancel(struct menu_s *);
void MenuDrawAutoSaveCancel(struct menu_s *);
void FUN_00697f00(struct menu_s *);
void FUN_006977c0(struct menu_s *);
void MenuDrawLoad(struct menu_s *);
void FUN_00697f60(struct menu_s *);
void Unk_00697910(void);
void MenuDrawLoadConfirm(struct menu_s *);
void MenuUpdateLoadConfirm(struct menu_s *);
void MenuDrawLoading(struct menu_s *);
void MenuUpdateLoading(struct menu_s *);
void MenuDrawDeleting(struct menu_s *);
void MenuUpdateDeleting(struct menu_s *);
void Unk_00697890(void);
void MenuDrawSaveCancel(struct menu_s *);
void Unk_00698130(struct menu_s *);
void MenuDrawLoadCancel(struct menu_s *);
void Unk_00698180(struct menu_s *);
void MenuDrawFormatCancel(struct menu_s *);
void MenuUpdateFormatCancel(struct menu_s *);
void Unk_006978a0(void);
void Unk_0069f190(void);
void FUN_00698280(struct menu_s *);
void Unk_00697920(void);
void MenuDrawFileCorrupt(struct menu_s *);
void FUN_00697b90(struct menu_s *);
void MenuEnterHeaderSave(void);
void Unk_006978e0(void);
void MenuDrawDeleteConfirm(struct menu_s *);
void MenuUpdateDeleteConfirm(struct menu_s *);
extern "C" void MenuPCVideoSettingsDraw(menu_s *);
void Unk_0069c0f0(struct menu_s *);
void FUN_0069f5f0(menu_s *);
void FUN_0069c2e0(menu_s *);
extern "C" void MenuPCConfirmSettingsDraw(menu_s *);
void Unk_0069c500(struct menu_s *);
void FUN_0069fca0(struct menu_s *);
void MenuUpdateHiresNotice(struct menu_s *);
void MenuDrawQuit(struct menu_s *);
extern "C" void MenuUpdateQuit(menu_s *);

i32 SAVESLOTS = 6;
f32 memcard_autosavecanceldelay = 1.5f;
i32 SAVESIZE = 50;
extern "C" {
    i32 SAVESIZE_ADDITIONAL = 3;
}
i32 g_unk009704c0 = 55;
extern "C" {
    f32 TextScaleX = 1.0f;
    f32 TextScaleY = 1.0f;
}
f32 g_unk009704cc = 1.0f;
f32 g_unk009704d0 = 1.0f;
f32 g_unk009704d4 = 1.5f;
f32 g_unk009704d8 = 0.004f;
f32 g_unk00970508 = 1.0f;
f32 g_unk0097050c = 1.0f;
i32 Unk00970550 = -1;
i32 g_unk00970554 = -1;
i32 Unk00970558 = -1;
u16 *apiGameName = (u16 *)"Game";

u16 *g_txt_GAMETITLE = (u16 *)"Game";
u16 *g_txt_GAMESUBTITLE = (u16 *)"";

extern "C" MENU *NewMenu(i32 menu_id, i32 menu_y, i32 unused) {
    MENU *menu = 0;
    i32 index;
    i32 selected = -1;
    i32 previous_index;
    Unk_00519930(1);
    CurrentMenuId = menu_id;
    for (index = 0; index < MenusUsed; index++) {
        if (MenuInfo[index].id == menu_id) {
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
        if (MenuInfo[menu->menu].id != -1 && MenuInfo[menu->menu].draw_fn != 0) {
            MenuInfo[menu->menu].draw_fn(menu);
        }
        menu->last_row = (i16)((i16)menu->draw_item - 1);
        MenuStopDraw = 0;
        if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
            menu->selected_row = (i16)menu_y;
        } else {
            menu->selected_row = 0;
        }
        menu->selected_column = 0;
        if (MenuInfo[menu->menu].enter_fn != 0) {
            MenuInfo[menu->menu].enter_fn(menu);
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

extern "C" void BackupMenu(void) {
    i32 level = GameMenuLevel;
    if (level != 0) {
        MENU *menu = (MENU *)&GameMenu[level];
        MENU *view = menu;
        MENU *parent;
        if (MenuInfo[menu->menu].exit_fn != NULL) {
            MenuInfo[menu->menu].exit_fn(menu);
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
        if (parent->menu != -1 && MenuInfo[parent->menu].enter_fn != NULL) {
            MenuInfo[parent->menu].enter_fn(parent);
            level = GameMenuLevel;
        }
        if (MenuSFX == -1) {
            MenuSFX = MENUSFX_MENUBACK;
        }
        MenuAlpha = 0.0f;
        MenuA = 0;
        MenuValidated = 0;
        if (level == 0) {
            Unk_00519930(-1);
        }
    }
}

void BackupMenuNoFn(void) {
    i32 level = GameMenuLevel;
    if (level != 0) {
        MENU *menu = (MENU *)&GameMenu[level];
        MENU *view = menu;
        MENU *parent;
        if (MenuInfo[menu->menu].exit_fn != NULL) {
            MenuInfo[menu->menu].exit_fn(menu);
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
            MenuSFX = MENUSFX_MENUBACK;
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

extern i32 MenuResult;
extern i32 menu_pulsate_angle;
extern "C" f32 menu_pulsate;
extern f32 sfx_wait;
extern i32 MenuSuppressUpHeld;
extern i32 MenuSuppressDownHeld;
extern i32 MenuSuppressLeftHeld;
extern i32 MenuSuppressRightHeld;

typedef void (*MENUUPDATEFN)(MENU *menu);
struct nuvec_s;

extern "C" void PlaySfxById(i32 sfx_id, nuvec_s *position);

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
                NewMenu(menu->flags_17, -1, -1);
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
        } else if (MenuInfo[menu->menu].wrap_rows != 0) {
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

    if (MenuInfo[menu->menu].update_fn != 0) {
        MenuInfo[menu->menu].update_fn(menu);
    }
    if (MenuSFX != -1 && menu->input_disabled == 0) {
        PlaySfxById(MenuSFX, 0);
        MenuSFX = -1;
    }
    return MenuResult;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" i32 GameMenuIsOpen(void) {
    return GameMenu[GameMenuLevel].menu != -1;
}

extern i32 memcard_loadcorrupt;
extern i32 memcard_loadfailed;
extern i32 memcard_loadstarted;
extern i32 memcard_loadneeded;
extern i32 MenuLoadStarted;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRequestLoad(void) {
    MenuLoadStarted = 1;
    memcard_loadneeded = 1;
    memcard_loadstarted = 0;
    memcard_loadfailed = 0;
    memcard_loadcorrupt = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRequestSave(void) {
    memcard_saveneeded = 1;
    memcard_savestarted = 0;
    memcard_savefailed = 0;
}

extern "C" i32 saveload_freespace;
extern i32 saveload_cardtype;
extern i32 saveload_cardformatted;
extern i32 saveload_filecorrupt;
extern i32 memcard_slotsused;
extern i32 MenuSaveOccurred;
extern i32 Menu_DisableCancel;
extern i32 Menu_InSaveFlow;
extern i32 Menu_LastFlow;
extern i32 lastslot;
extern i32 slideright;
extern i32 slideleft;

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
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (saveload_cardtype != 2) {
        NewMenu(0x3ea, -1, -1);
    } else if (saveload_filecorrupt != 0) {
        NewMenu(0x3fc, -1, -1);
    } else if (saveload_cardformatted == 0) {
        NewMenu(0x3ee, 1, -1);
    } else if (saveload_savepresent == 0 && saveload_freespace < SAVESIZE) {
        NewMenu(0x3eb, -1, -1);
    } else if (Menu_InHeaderSave != 0) {
        memcard_slot = -1;
        NewMenu(0x3f0, 1, -1);
    }
}

void Unk_00697730(void) {
}

void Unk_00697740(void) {
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuEnterSaveConfirm(MENU *menu) {
    i32 slot = Menu_InHeaderSave != 0 ? SAVESLOTS : memcard_slot;
    Menu_Overwriteflag = saveload_slotused[slot] != 0;
}

extern i32 memcard_autosavedisabled;
extern i32 memcard_autosaveenabled;
extern i32 MenuASCancelFinished;

void Unk_00697780(void) {
    memcard_autosaveenabled = 1;
    memcard_autosavedisabled = 0;
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuEnterAutoSaveCancel(MENU *menu) {
    if (MenuASCancelFinished == 0) {
        memcard_autosaveenabled = 0;
        memcard_autosavedisabled = 0;
        menu->last_row = 0;
    }
}

extern "C" i32 saveload_autosave;
extern "C" i32 MenuLoadOccurred;
extern i32 g_unk00ad8244;

// from saga-pc gameapi/gamemenuall.cpp
void FUN_006977c0(MENU *menu) {
    memcard_cardchanged = 0;
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    saveload_autosave = -1;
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
        NewMenu(0x3fc, -1, -1);
    } else if (saveload_cardtype != 2) {
        NewMenu(0x3ec, -1, -1);
    } else if (saveload_savepresent == 0 || saveload_cardformatted == 0) {
        NewMenu(0x3ed, -1, -1);
    }
}

void Unk_00697890(void) {
    memcard_cardchanged = 0;
}

extern i32 g_unk00ad8234;

void Unk_006978a0(void) {
    g_unk00ad8234 = 0;
    memcard_cardchanged = 0;
}

extern i32 Menu_InHeaderSave;

void MenuEnterHeaderSave(void) {
    Menu_InHeaderSave = 1;
    BackupMenuNoFn();
    NewMenu(0x3e8, -1, -1);
}

void Unk_006978e0(void) {
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    saveload_autosave = -1;
    BackupMenu();
}

void Unk_00697900(void) {
    Menu_InSaveFlow = 0;
}

void Unk_00697910(void) {
    g_unk00ad8244 = 0;
}

extern i32 g_unk00ad8248;

void Unk_00697920(void) {
    g_unk00ad8248 = 0;
}

void Unk_00697930(void) {
}

void Unk_00697940(void) {
}

void Unk_00697950(void) {
}

void Unk_00697960(void) {
}

void Unk_00697970(void) {
}

void Unk_00697980(void) {
}

void Unk_00697990(void) {
}

void Unk_006979a0(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        MenuEnterSave(menu);
    }
    i32 slot = menu->selected_column - menu->first_column;
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        if (menu->selected_row == 0) {
            if (saveload_slotused[slot] == 0 && saveload_freespace < SAVESIZE_ADDITIONAL) {
                MenuSFX = MENUSFX_MENUNOENTRY;
                return;
            }
            memcard_slot = slot;
            NewMenu(0x3f0, 1, -1);
        } else if (menu->selected_row == menu->last_row && Menu_DisableCancel == 0) {
            NewMenu(0x3f8, 1, -1);
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu) {
    if (menu->menu_time > 2.0f && saveload_status == 1) {
        BackupMenu();
    }
}

extern f32 memcard_formatresult_delay;

void MenuUpdateNotEnoughSpace(MENU *menu) {
    if (menu->confirm_pressed != 0 && menu->selected_row == menu->last_row) {
        MenuSFX = g_unk0096f874;
        BackupMenuNoFn();
        NewMenu(0x3f8, 1, -1);
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateNoMemoryCard(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        if (menu->selected_row == 0) {
            BackupMenu();
        } else {
            BackupMenuNoFn();
            NewMenu(0x3f9, 1, -1);
        }
    }
    if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenuNoFn();
        NewMenu(0x3f9, 1, -1);
    }
}

void Unk_00697b30(void) {
}

void Unk_00697b40(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenuNoFn();
        BackupMenu();
    }
}

void Unk_00697b70(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void FUN_00697b90(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        i32 id = MenuInfo[GameMenu[GameMenuLevel - 1].menu].id;
        if (id == 0x3e8) {
            BackupMenuNoFn();
            NewMenu(0x3f8, 1, -1);
        } else if (id == 0x3fb) {
            g_unk00ad8234 = 3;
            memcard_cardchanged = 0;
            BackupMenuNoFn();
        } else {
            BackupMenuNoFn();
            NewMenu(0x3f9, 1, -1);
        }
    }
}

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

extern i32 memcard_deletestarted;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateDeleteConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            memcard_slot = -1;
            memcard_deleteneeded = 1;
            memcard_deletestarted = 0;
            BackupMenuNoFn();
            BackupMenuNoFn();
            NewMenu(0x3f7, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenu();
    }
}

extern f32 memcard_deleteresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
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
void MenuUpdateSaveConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            memcard_saveneeded = 1;
            memcard_savestarted = 0;
            memcard_savefailed = 0;
            BackupMenuNoFn();
            NewMenu(0x3f1, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk0096f874;
    }
}

extern f32 memcard_savemessage_delay;
extern f32 memcard_saveresult_delay;
extern i32 memcard_autosave;

// from saga-pc gameapi/gamemenuall.cpp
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
        } else if (memcard_autosave != 0 && saveload_autosave != -1) {
            BackupMenuNoFn();
            BackupMenuNoFn();
            NewMenu(0x3f2, 1, -1);
        } else {
            BackupMenuNoFn();
            BackupMenu();
        }
    }
}

void FUN_00697eb0(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        BackupMenuNoFn();
        NewMenu(0x3f3, 0, -1);
    }
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenu();
    }
}

void FUN_00697f00(MENU *menu) {
    if (MenuASCancelFinished != 0) {
        MenuResult = 1;
        MenuASCancelFinished = 0;
        BackupMenu();
        return;
    }
    if (menu->confirm_pressed != 0) {
        if (memcard_savefailed != 0) {
            NewMenu(0x3e8, -1, -1);
        }
        MenuSFX = g_unk0096f874;
        MenuASCancelFinished = 1;
    }
}

extern i32 memcard_slot;

// from saga-pc gameapi/gamemenuall.cpp
void FUN_00697f60(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        FUN_006977c0(menu);
        return;
    }
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        if (menu->selected_row == 0) {
            memcard_slot = menu->selected_column - menu->first_column;
            if (saveload_slotused[memcard_slot] != 0) {
                NewMenu(0x3f5, 1, -1);
            } else {
                MenuSFX = MENUSFX_MENUNOENTRY;
            }
        } else if (menu->selected_row == menu->last_row) {
            NewMenu(0x3f9, 1, -1);
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateLoadConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk0096f874;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            MenuLoadStarted = 1;
            memcard_loadneeded = 1;
            memcard_loadstarted = 0;
            memcard_loadfailed = 0;
            memcard_loadcorrupt = 0;
            BackupMenuNoFn();
            NewMenu(0x3f6, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenu();
    }
}

extern f32 memcard_loadmessage_delay;
extern f32 memcard_loadresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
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
            if (memcard_autosave != 0 && saveload_autosave != -1) {
                BackupMenuNoFn();
                BackupMenuNoFn();
                NewMenu(0x3f2, 1, -1);
                return;
            }
            BackupMenuNoFn();
        }
        BackupMenu();
    }
}

void Unk_00698130(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_unk0096f874;
        } else {
            BackupMenu();
            MenuSFX = g_unk0096f874;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk0096f874;
    }
}

void Unk_00698180(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_unk0096f874;
        } else {
            BackupMenu();
            MenuSFX = g_unk0096f874;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk0096f874;
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateFormatCancel(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            MenuSFX = g_unk0096f874;
            if (MenuInfo[((MENU *)&GameMenu[GameMenuLevel - 1])->menu].id == 0x3e8) {
                BackupMenuNoFn();
                NewMenu(0x3f8, 1, -1);
            } else if (MenuInfo[((MENU *)&GameMenu[GameMenuLevel - 1])->menu].id == 0x3f4) {
                BackupMenuNoFn();
                NewMenu(0x3f9, 1, -1);
            } else {
                BackupMenu();
            }
        } else {
            MenuSFX = g_unk0096f874;
            BackupMenuNoFn();
            NewMenu(0x3ee, 1, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk0096f874;
        BackupMenuNoFn();
        NewMenu(0x3ee, 1, -1);
    }
}

extern i32 saveload_status;

void FUN_00698280(MENU *menu) {
    g_unk00ad8234 = 3;
    menu->previous_item = g_unk00ad8234;
    switch (g_unk00ad8234) {
        case 7:
            if (menu->confirm_pressed != 0) {
                g_unk00ad8234 = 3;
                MenuSFX = g_unk0096f874;
                BackupMenu();
                return;
            }
            break;
        case 0:
            if (saveload_status == 1) {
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

extern "C" i32 memcard_autosaveinprogress;
extern "C" i32 memcard_autosaveneeded;
extern f32 memcard_saveresult_delay;
extern f32 memcard_autosavepostdelay;
extern i32 MenuValidated;

struct MenuIdxA {
    i16 menu;
    char pad[0xde];
};

struct MenuIdB {
    i32 id;
    char pad[0x18];
};

extern MenuIdxA g_unk00ad793c[];
extern MenuIdB g_unk0096f9c0[];

i32 Unk_00698300(void) {
    return memcard_slot;
}

i32 MenuAutosaveBusyCheck(void) {
    i32 i = GameMenuLevel;
    if (i == -1) {
        return 0;
    }
    if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
        if (!(memcard_saveresult_delay > 0.0f) && !(memcard_autosavepostdelay > 0.0f)) {
            if (MenuValidated == 0) {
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

i32 FUN_00698390(void) {
    if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
        if (!(memcard_saveresult_delay > 0.0f) && !(memcard_autosavepostdelay > 0.0f)) {
            if (MenuValidated == 0) {
                return 0;
            }
            switch (g_unk0096f9c0[g_unk00ad793c[GameMenuLevel].menu].id) {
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

extern u16 *NuStringTableGetByName(char *name);
extern u16 *apitxt_NEWSAVE;
struct PrimMtl;

void FUN_006cc500(u32 primitive_type, u32 vertex_format, PrimMtl *material);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

i32 Unk_00698430(void) {
    return MenuValidated != 0 ? g_unk00ad8244 : 0;
}

i32 Unk_00698440(void) {
    return MenuValidated != 0 ? g_unk00ad8248 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
i32 Menu_CurrentId(void) {
    return MenuInfo[g_unk00ad793c[GameMenuLevel].menu].id;
}

extern i32 MenuMemCardFade;

// from saga-pc gameapi/gamemenuall.cpp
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

void MenuLoadTechnicalStrings(char *filepath, char *language, VARIPTR *buffer, VARIPTR buffer_end) {
    NuStringTableSetBank(2);
    NuStringTableSetFormat(0);
    NuStringTableLoadCSV(filepath, buffer, buffer_end, "LABEL", language);
    apiGameName = NuStringTableGetByName("GAMENAME");
    g_txt_GAMETITLE = NuStringTableGetByName("GAMETITLE");
    g_txt_GAMESUBTITLE = NuStringTableGetByName("GAMESUBTITLE");
    apitxt_YES = NuStringTableGetByName("GEN_YES");
    apitxt_NO = NuStringTableGetByName("GEN_NO");
    apitxt_OK = NuStringTableGetByName("GEN_OK");
    apitxt_CANCEL = NuStringTableGetByName("GEN_CANCEL");
    apitxt_RETRY = NuStringTableGetByName("GEN_RETRY");
    apitxt_SLOT = NuStringTableGetByName("GEN_SLOT");
    apitxt_PRESENT = NuStringTableGetByName("GEN_PRESENT");
    apitxt_EMPTY = NuStringTableGetByName("GEN_EMPTY");
    apitxt_NOSPACE = NuStringTableGetByName("GEN_NOSPACE");
    g_txt_GEN_CONTINUE = NuStringTableGetByName("GEN_CONTINUE");
    apitxt_SAVEGAME = (char *)NuStringTableGetByName("GEN_SAVEGAME");
    apitxt_LOADGAME = NuStringTableGetByName("GEN_LOADGAME");
    apitxt_DELETEGAME = NuStringTableGetByName("GEN_DELETEGAME");
    apitxt_GAMESAVED = NuStringTableGetByName("GEN_GAMESAVED");
    g_txt_GEN_GAMEOVERWRITTEN = NuStringTableGetByName("GEN_GAMEOVERWRITTEN");
    apitxt_GAMELOADED = NuStringTableGetByName("GEN_GAMELOADED");
    apitxt_DELETING = NuStringTableGetByName("GEN_DELETING");
    apitxt_FORMATTING = NuStringTableGetByName("GEN_FORMATTING");
    g_txt_GEN_CORRUPTLOAD = NuStringTableGetByName("GEN_CORRUPTLOAD");
    apitxt_CONFIRMLOAD = NuStringTableGetByName("GEN_CONFIRMLOAD");
    apitxt_CONFIRMSAVE = NuStringTableGetByName("GEN_CONFIRMSAVE");
    apitxt_CONFIRMOVERWRITE = NuStringTableGetByName("GEN_CONFIRMOVERWRITE");
    g_txt_GEN_DOYOUWANTTOSTART = NuStringTableGetByName("GEN_DOYOUWANTTOSTART");
    apitxt_DOYOUWANTTOABORT = NuStringTableGetByName("GEN_DOYOUWANTTOABORT");
    apitxt_DOYOUWANTTOABORTLOAD = NuStringTableGetByName("GEN_DOYOUWANTTOABORTLOAD");
    apitxt_DOYOUWANTTOABORTFORMAT = NuStringTableGetByName("GEN_DOYOUWANTTOABORTFORMAT");
    g_txt_GEN_CONTINUEWITHOUTSAVING = NuStringTableGetByName("GEN_CONTINUEWITHOUTSAVING");
    g_txt_GEN_GAMEOVERWRITING = NuStringTableGetByName("GEN_GAMEOVERWRITING");
    apitxt_NEWSAVE = NuStringTableGetByName("GEN_NEWSAVE");
    g_txt_GEN_CONTINUEWITHOUTLOADING = NuStringTableGetByName("GEN_CONTINUEWITHOUTLOADING");
    g_txt_GEN_COMPLETED = NuStringTableGetByName("GEN_COMPLETED");
    g_txt_GEN_SELECT = NuStringTableGetByName("GEN_SELECT");
    g_txt_GEN_BACK = NuStringTableGetByName("GEN_BACK");
    g_txt_GEN_VIBRATION = NuStringTableGetByName("GEN_VIBRATION");
    apitxt_CONFIRMDELETE = NuStringTableGetByName("GEN_CONFIRMDELETE");
    g_txt_GEN_PROGRESS = NuStringTableGetByName("GEN_PROGRESS");
    g_txt_GEN_TIMEPLAYED = NuStringTableGetByName("GEN_TIMEPLAYED");
    g_txt_GEN_PCPRESSSTART = NuStringTableGetByName("GEN_PCPRESSSTART");
    g_txt_GEN_PCPRESSSTARTFE = NuStringTableGetByName("GEN_PCPRESSSTARTFE");
    g_txt_GEN_PCPRESSSTARTP1 = NuStringTableGetByName("GEN_PCPRESSSTARTP1");
    g_txt_GEN_PCPRESSSTARTP2 = NuStringTableGetByName("GEN_PCPRESSSTARTP2");
    g_txt_GEN_OVERWRITEWARNING = NuStringTableGetByName("GEN_OVERWRITEWARNING");
    g_txt_GEN_CONFIRMDISABLESAVE = NuStringTableGetByName("GEN_CONFIRMDISABLESAVE");
    apitxt_GAMESAVING = NuStringTableGetByName("PC_GAMESAVING");
    apitxt_GAMELOADING = NuStringTableGetByName("PC_GAMELOADING");
    apitxt_FAILEDTOLOAD = NuStringTableGetByName("PC_FAILEDTOLOAD");
    apitxt_FAILEDTOSAVE = NuStringTableGetByName("PC_FAILEDTOSAVE");
    apitxt_FAILEDTOOVERWRITE = NuStringTableGetByName("PC_FAILEDTOOVERWRITE");
    apitxt_NODATAAVAILABLE = NuStringTableGetByName("PC_NODATAAVAILABLE");
    g_txt_PC_AUTOSAVE_ENABLED = NuStringTableGetByName("PC_AUTOSAVE_ENABLED");
    apitxt_FORMATTINGCOMPLETE = NuStringTableGetByName("PC_FORMATTINGCOMPLETE");
    apitxt_DELETECOMPLETE = NuStringTableGetByName("PC_DELETECOMPLETE");
    apitxt_NOTENOUGHSPACE = NuStringTableGetByName("PC_NOTENOUGHSPACE");
    g_txt_PC_CONTROLLERREMOVED = NuStringTableGetByName("PC_CONTROLLERREMOVED");
}
