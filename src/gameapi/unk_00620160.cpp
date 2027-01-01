// gameapi/unk_00620160.cpp: ported from lb1 (tools/mapping/port.py).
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
extern i32 g_unk00ad1da8;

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
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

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
extern i32 g_unk00ad1da8;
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

// from lb1 gameapi/unk_00649780.cpp
void Unk_00620680(void) {
}
