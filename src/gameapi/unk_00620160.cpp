// gameapi/unk_00620160.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include <string.h>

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
    EpArea *intro_area;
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
    char pad1c[0x20 - 0x1c];
};

extern EpLevelEntry *EDataList;

// Not paired with a LIJ1 address: the functions here need it.
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out) {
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
    short idx[10];
    char pad1[1];
    u8 count;
};

struct EpSaveEntrylb1x00648f60 {
    char pad0[8];
    u8 superstory_complete;
    char pad9[3];
};
struct MENU_s;
// GLOBAL: LEGOINDY 0x00ad1da4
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
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

typedef struct MISSIONSYS_s MISSIONSYS;
struct MISSIONDATA_s;

MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

void Mission_Clear(MISSIONSYS *ms);
// GLOBAL: LEGOINDY 0x00ad08cc
extern u8 *MissionSys;
// GLOBAL: LEGOINDY 0x00935f14
extern i32 g_unk00935f14;
// GLOBAL: LEGOINDY 0x009360ec
extern i32 g_unk009360ec;
struct menu_s;

menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

void BackupMenu(void);

struct Unklb1x006496c0Level {
    char pad0[0x40];
    char name[0xd8 - 0x40];
    i8 sd8;
    char padd9[0x150 - 0xd9];
};
struct LEVELDATA_s;

typedef struct LEVELDATA_s LEVELDATA;

// FUNCTION: LEGOINDY 0x00620160
void Unk_00620160(MENU_s *menu) {
    if (menu->confirm != 0) {
        if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
            g_unk00935f14 = -1;
            Mission_Clear((MISSIONSYS *)MissionSys);
        }
        g_unk00ad1da4 = menu->selected_row - menu->first_row;
        i32 level_index;
        if (FindEpisodeOfLevel(((Unk00620160World *)WORLD)->area, &level_index) != g_unk00ad1da4) {
            level_index = -1;
        }
        NewMenuBatte(g_unk009360ec, level_index, -1);
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}
