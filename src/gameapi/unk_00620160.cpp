// gameapi/unk_00620160.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include <string.h>
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"

struct EpNufpar {
    char pad0[0x910];
    char *word;
};

struct EpArea {
    char pad0[0x7c];
    u32 flags;
};

struct EpisodeRec {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
};

struct Unklb1x00648d80Obj {
    char pad0[4];
    i16 ids[10];
    u8 count;
};

struct EpLevelEntry {
    i16 name_id;
    i16 text_id;
    i16 levels[10];
    u8 level_count;
    char pad19[0x1b - 0x19];
    u8 flags;
};

extern "C" EpLevelEntry *EDataList;

i32 Episode_ContainsArea(i32 level, i32 *level_index_out) {
    for (i32 i = 0; i < EPISODECOUNT; i++) {
        EpLevelEntry *e = &EDataList[i];
        for (i32 j = 0; j < e->level_count; j++) {
            if (e->levels[j] == level) {
                if (level_index_out != 0) {
                    *level_index_out = j;
                }
                return i;
            }
        }
    }
    if (level_index_out != 0) {
        *level_index_out = -1;
    }
    return -1;
}

struct AreaSaveEntrylb1x00648de0 {
    u8 story_complete;
    u8 freeplay_complete;
    u8 complete;
    char done;
    u8 pad4;
    u8 minikit_count;
    u8 minikit_complete;
    u8 red_brick_complete : 1;
    u8 challenge_complete : 1;
    f32 time_trial_time;
};

struct AreaListlb1x00648de0 {
    char pad0[4];
    i16 idx[10];
    char pad1[1];
    u8 count;
};

struct EpSaveEntrylb1x00648f60 {
    char pad0[8];
    u8 superstory_complete;
    char pad9[3];
};
struct MENU_s;
static i32 g_unk00ad1da4; // episode picked in the goto menu

struct MENU_s {
    char pad0[0xa];
    i16 selected_row; // 0x0a
    char pad0c[2];
    i16 first_row; // 0x0e
    char pad10[2];
    i16 last_row; // 0x12
    char pad14[0x64 - 0x14];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
};

struct Unk00620160World {
    char pad0[0x120];
    i32 level; // 0x120
    i32 area;  // 0x124
};
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;

typedef struct MISSIONSYS_s MISSIONSYS;
struct MISSIONDATA_s;

extern "C" MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

extern "C" void Mission_Clear(MISSIONSYS *ms);
extern "C" u8 *MissionSys;
extern i32 g_unk00935f14;
extern i32 g_unk009360ec;
struct menu_s;

extern "C" menu_s *NewMenu(i32 menu_id, i32 menu_y, i32 unused);

extern "C" void BackupMenu(void);

struct Unklb1x006496c0Level {
    char pad0[0x40];
    char name[0xd8 - 0x40];
    i8 sd8;
    char padd9[0x150 - 0xd9];
};
struct LEVELDATA_s;

typedef struct LEVELDATA_s LEVELDATA;

void Unk_00620160(MENU_s *menu) {
    if (menu->confirm != 0) {
        if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
            g_unk00935f14 = -1;
            Mission_Clear((MISSIONSYS *)MissionSys);
        }
        g_unk00ad1da4 = menu->selected_row - menu->first_row;
        i32 level_index;
        if (Episode_ContainsArea(((Unk00620160World *)WORLD)->area, &level_index) != g_unk00ad1da4) {
            level_index = -1;
        }
        NewMenu(g_unk009360ec, level_index, -1);
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}

extern i32 g_unk00ad1da4;
extern i32 g_unk00935f14;
static i32 g_unk00ad1da8;

struct Unk00649250World {
    char pad0[0x120];
    i32 level; // 0x120
    i32 area;  // 0x124
};

struct Unk006496c0Level {
    u8 pad0[0x40 - 0x0];
    char name[0xd8 - 0x40];
    i8 sd8;
    u8 padd9[0x148 - 0xd9];
};

extern "C" LEVELDATA_s *LDataList;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
extern i32 g_unk009630b0;

extern "C" char **TTab;
extern i16 *g_unk00a9028c;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

// from lb1 gameapi/unk_00648920.cpp
void MenuDrawGotoEpisode(MENU_s *menu) {
    char text[0x100];
    for (i32 i = 0; i < EPISODECOUNT; i++) {
        if (EDataList[i].name_id != -1 && (g_unk00a9028c == NULL || EDataList[i].name_id != *g_unk00a9028c) &&
            TTab[EDataList[i].name_id] != NULL) {
            NuSPrintf(text, "%i. %s", i + 1, TTab[EDataList[i].name_id]);
        } else {
            NuSPrintf(text, "Episode %i", i + 1);
        }
        if (EDataList[i].flags & 1) {
            NuStrCat(text, " ~2(Hero)");
        } else if (EDataList[i].flags & 2) {
            NuStrCat(text, " ~1(Villain)");
        }
        GameDrawMenuEntry((menu_s *)menu, text);
    }
}

// from lb1 gameapi/unk_00648950.cpp
void MenuUpdateGotoEpisodeArea(MENU_s *menu) {
    if (menu->confirm != 0) {
        i32 count = ((EpLevelEntry *)EDataList)[g_unk00ad1da4].level_count;
        i32 row = menu->selected_row - menu->first_row;
        menu->last_row = (i16)(menu->first_row + count - 1);
        if (row > count - 1) {
            row = count - 1;
        } else if (row < 0) {
            row = 0;
        }
        if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
            g_unk00935f14 = -1;
            Mission_Clear((MISSIONSYS *)MissionSys);
        }
        i32 y;
        i32 area = ((EpLevelEntry *)EDataList)[g_unk00ad1da4].levels[row];
        g_unk00ad1da8 = area;
        if (area == ((Unk00649250World *)WORLD)->area) {
            y = ((Unk006496c0Level *)LDataList)[((Unk00649250World *)WORLD)->level].sd8;
        } else {
            y = -1;
        }
        NewMenuBatte(g_unk009630b0, y, -1);
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}

struct Unk00648d80Area {
    u8 pad0[0x40 - 0x0];
    char name[0x20];
    i16 levels[14];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x88 - 0x82];
    u16 time_trial_time;
    u8 pad8a[0xac - 0x8a];
};

extern "C" AREADATA_s *ADataList;

// from lb1 gameapi/unk_00648950.cpp
void MenuDrawGotoEpisodeArea(MENU_s *menu) {
    char text[0x80];
    for (i32 i = 0; i < ((EpLevelEntry *)EDataList)[g_unk00ad1da4].level_count; i++) {
        Unk00648d80Area *area = &((Unk00648d80Area *)ADataList)[((EpLevelEntry *)EDataList)[g_unk00ad1da4].levels[i]];
        NuSPrintf(text, "%i. %s", i + 1, area->name);
        if (area->flags & 0x4000) {
            NuStrCat(text, " ~2(Hero)");
        } else if (area->flags & 0x8000) {
            NuStrCat(text, " ~1(Villain)");
        }
        GameDrawMenuEntry((menu_s *)menu, text);
    }
}

extern "C" AREADATA_s *ADataList;
extern i32 g_unk00935f14;
extern "C" i32 ChallengeMode;
void FUN_005f1d80(LEVELDATA *cur, i32 b, i32 c, i32 d);

extern "C" LEVELDATA_s *LDataList;

// from lb1 gameapi/unk_00648950.cpp
void Unk_00620500(MENU_s *menu) {
    if (menu->confirm != 0) {
        i32 count = ((Unk00648d80Area *)ADataList)[g_unk00ad1da8].level_count;
        i32 row = menu->selected_row - menu->first_row;
        menu->last_row = (i16)(menu->first_row + count - 1);
        if (row > count - 1) {
            row = count - 1;
        } else if (row < 0) {
            row = 0;
        }
        if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
            g_unk00935f14 = -1;
            Mission_Clear((MISSIONSYS *)MissionSys);
        }
        ChallengeMode = 0;
        FUN_005f1d80((LEVELDATA *)&((Unk006496c0Level *)LDataList)[((Unk00648d80Area *)ADataList)[g_unk00ad1da8].levels[row]], -1, -1, 1);
    } else if (menu->cancel != 0) {
        BackupMenu();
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

struct Unklb1x00649690Level {
    u8 pad0[0x40 - 0x0];
    char name[0xd8 - 0x40]; // 0x40
    i8 sd8;                 // 0xd8
    u8 padd9[0x148 - 0xd9];
};

// from lb1 gameapi/unk_00648920.cpp
void Unk_006205d0(menu_s *menu) {
    char text[0x80];
    for (i32 i = 0; i < ADataList[g_unk00ad1da8].level_count; i++) {
        NuStrCpy(text, ((Unklb1x00649690Level *)LDataList)[ADataList[g_unk00ad1da8].levels_60[i]].name);
        GameDrawMenuEntry(menu, text);
    }
}

// from lb1 gameapi/unk_00649780.cpp
void Unk_00620680(void) {
}
