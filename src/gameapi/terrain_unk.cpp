// gameapi/terrain_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gamelib/terrain_init.h"
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;

#include "lb1/legogame/leveldata_unk.h"

typedef struct AREADATA_s {
    unsigned char pad0[0x7c];
    u32 flags; // 0x7c
    unsigned char pad80[0x8e - 0x80];
    i8 episode_index; // 0x8e
    unsigned char pad8f[0xbc - 0x8f];
} AREADATA;

typedef struct LEVELPROGRESS_s {
    unsigned char scene_progress[0x2800];
    u32 flags; // 0x2800
    unsigned char pad2804[0x2e90 - 0x2804];
} LEVELPROGRESS;

struct CutSceneRecord_unk {
    u32 pad0;
    void *instance;
};

struct cutsys_s {
    CutSceneRecord_unk **records;
    i32 count;
};

struct APIOBJECTSYS_s {
    u32 pad0;
    void *objects; // 0x4
};

typedef struct PORTALDOOR_s {
    u32 pad0[3];
    u16 flags; // 0xc
    u16 pade;
} PORTALDOOR;

typedef struct WORLDINFO_s { // size 0x5330
    char name[0x80];
    char config_file[0x80]; // 0x80
    u32 buffer_start;       // 0x100
    u32 giz_buffer;         // 0x104
    void *giz_buffer_end;   // 0x108
    u32 pad10c;
    i32 unk110;
    i32 loaded;      // 0x114
    i32 initialized; // 0x118
    i32 reset_flags; // 0x11c
    i32 level_idx;   // 0x120
    i32 area_index;  // 0x124
    i32 episode_index;
    LEVELDATA *current_level;      // 0x12c
    AREADATA *area;                // 0x130
    LEVELPROGRESS *level_progress; // 0x134
    unsigned char pad138[0x140 - 0x138];
    struct WorldScene_s *current_gscn; // 0x140
    void *unk144;
    void *unk148;
    unsigned char pad14c[0x164 - 0x14c];
    unsigned char scene_progress[0x2800]; // 0x164
    void *terrain;                        // 0x2964
    unsigned char pad49a0[0x2978 - 0x2968];
    void *icons_scene; // 0x2978
    unsigned char pad297c[0x29d0 - 0x297c];
    APIOBJECTSYS_s *object_sys; // 0x29d0
    u8 room_visibility_flag;    // 0x29d4
    u8 rooms_visible[0x100];    // 0x29d5
    unsigned char pad2ad5[3];
    u8 *rooms_visible_ptr; // 0x2ad8
    i32 page_pp;           // 0x2adc
    i32 page_part;         // 0x2ae0
    i32 page_anim;         // 0x2ae4
    i32 page_grass;        // 0x2ae8
    u32 pad3334;
    struct cutsys_s *cutscene_sys; // 0x2af0
    u32 rtl_set;                   // 0x2af4
    unsigned char p9c45e4[0x47a8 - 0x2af8];
    struct DOOR_s *doors; // 0x47a8
    i32 door_count;       // 0x47ac
    unsigned char pad47b0[0x51bc - 0x47b0];
    PORTALDOOR *portal_doors; // 0x51bc
    i32 portal_door_count;    // 0x51c0
    unsigned char pad51c4[0x5304 - 0x51c4];
    i32 belt_active; // 0x5304
    u32 ripple_mtls; // 0x5308
    unsigned char pad530c[0x5330 - 0x530c];
} WORLDINFO;

// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
    unsigned char pad0[0x74];
    i32 num_rooms; // 0x74
    u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};

extern "C" WORLDINFO WorldInfo[]; // 0xa660 bytes in all

#include "lb1/nu2api/numath/nuvec_api.h"

struct DOOR_s {
    unsigned char pad0[0xd4];
    nuvec_s pos; // 0xd4
    unsigned char pade0[0x128 - 0xe0];
};

extern char *LDataList;

void LoadTerrainFile(WORLDINFO *world) {
    world->terrain = 0;
    if ((world->current_level->flags & 8) != 0) {
        LEVELDATA *level = world->current_level;
        world->giz_buffer = (world->giz_buffer + 3) & ~3;
        world->terrain = TerrainInitEx(world->level_idx, &world->giz_buffer, world->giz_buffer_end, 0, world->config_file,
                                       world->current_gscn, 0, level->max_ter_groups, level->max_ter_groups, level->max_ter_platforms);
    }
}

#define LOG_INFO(...)

void ResetLevSfx(WORLDINFO_s *world);
extern LEVELPROGRESS *g_unklb1x009ca958;
extern char *ADataList;
extern "C" int TITLES_LDATA;
extern int g_unk009c43a0;
extern int g_unk00915eb0;
extern char g_unk00ab3598[];

void WorldInfo_Dump(WORLDINFO *world);

// from saga-pc legoapi/worldinfo.cpp WorldInfo_Reset
i32 FUN_005b41d0(WORLDINFO *world, i32 level_index) {
    if (world->loaded != 0 && world->level_idx == level_index && ((LEVELDATA *)LDataList)[level_index].area_index != -1 &&
        g_unk009c43a0 == 0) {
        return 0;
    }
    WorldInfo_Dump(world);
    if (g_unk009c43a0 != 0) {
        WORLDINFO *other = world == &WorldInfo[0] ? (WORLDINFO *)g_unk00ab3598 : &WorldInfo[0];
        if (other->loaded != 0 && other->level_idx == level_index) {
            WorldInfo_Dump(other);
        }
    }
    u32 start = world->buffer_start;
    void *end = world->giz_buffer_end;
    memset(world, 0, sizeof(*world));
    world->giz_buffer_end = end;
    world->buffer_start = start;
    world->giz_buffer = start;
    i32 buffer_size = (i32)end - (i32)start;
    if (buffer_size > 0) {
        memset((void *)start, 0, buffer_size);
    }
    world->level_idx = level_index;
    world->area_index = -1;
    world->episode_index = -1;
    if (level_index != -1) {
        world->current_level = &((LEVELDATA *)LDataList)[level_index];
        world->area_index = world->current_level->area_index;
        if (world->area_index != -1) {
            world->area = &((AREADATA *)ADataList)[world->area_index];
            world->episode_index = ((AREADATA *)ADataList)[world->area_index].episode_index;
        }
        world->page_pp = -1;
        world->page_anim = -1;
        world->page_grass = -1;
        world->page_part = -1;
        i32 progress_index = ((LEVELDATA *)LDataList)[level_index].area_level_index;
        if (progress_index != -1 && progress_index < 12) {
            world->level_progress = &g_unklb1x009ca958[progress_index];
        } else {
            world->level_progress = NULL;
        }
        NuStrCpy(world->name, "levels\\");
        NuStrCat(world->name, world->current_level->dir);
        NuStrCpy(world->config_file, world->name);
        NuStrCat(world->config_file, "\\");
        NuStrCat(world->config_file, world->current_level->name);
        ResetLevSfx(world);
    }
    return 1;
}

extern "C" int LastLData;
extern int g_unk00935f14;
extern int g_unk00acc650;
extern int g_unk00933ea8;

void WorldInfo_ClearAllIfScreenFaded(void) {
    if (LastLData == TITLES_LDATA || g_unk009c43a0 != 0 || g_unk00935f14 != g_unk00acc650 || g_unk00915eb0 == 0) {
        FUN_005b41d0(WorldInfo, -1);
        FUN_005b41d0((WORLDINFO *)g_unk00ab3598, -1);
        g_unk00933ea8 = -1;
    }
}
