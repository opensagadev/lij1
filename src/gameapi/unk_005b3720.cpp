// gameapi/unk_005b3720.cpp: ported from lb1 (tools/mapping/port.py).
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
WORLDINFO *WORLD = &WorldInfo[0];

// from saga legoapi/world/world.cpp
extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void) {
    return WORLD;
}

i32 WorldInfo_OtherLevel(WORLDINFO *world) {
    WORLDINFO *other = &WorldInfo[0];
    if (world == &WorldInfo[0]) {
        other = &WorldInfo[1];
    }
    if (other->loaded != 0) {
        return other->level_idx;
    }
    return -1;
}

extern "C" void SetUnk00a23770(void *value);

void Unk_00556ef0(void);

extern "C" void SetUnk00a23778(void *value);

void WorldInfo_Register(WORLDINFO *world) {
    SetUnk00a23770(world->current_gscn);
    ((void (*)(void *))Unk_00556ef0)(world->current_gscn);
    SetUnk00a23778(world->terrain);
}

void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param) {
    u8 *vis = world->rooms_visible;
    world->room_visibility_flag = 1;
    world->rooms_visible_ptr = vis;
    memset(vis, 0, 0x100);
    WorldScene_s *gscn;
    i32 count;
    if (param == 0 && (gscn = world->current_gscn) != 0 && (count = gscn->num_rooms) > 0) {
        u8 *room = gscn->rooms;
        u8 *out = world->rooms_visible_ptr;
        for (i32 i = 0; i < count; i++) {
            *out = (room[0x10] >> 2) & 1;
            room += 0x18;
            out++;
        }
    }
}

#include "lb1/nu2api/numath/nuvec_api.h"

struct WorldScene110 {
    char pad0[0x110];
    i32 f110;
};

struct WorldView140 {
    char pad0[0x140];
    WorldScene110 *scene;
};

extern i32 g_unk00ace8c8;

void NuPortalInit(void);

void NuPortalVisibility(WorldScene110 *);
struct nugscn_s;

void FUN_006c6fd0(nugscn_s *);

void FUN_005b38a0(WorldView140 *w) {
    if (w->scene != 0) {
        if (g_unk00ace8c8 == 0 && w->scene->f110 == 0) {
            NuPortalInit();
            NuPortalVisibility(w->scene);
            WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
        }
        FUN_006c6fd0((nugscn_s *)w->scene);
        if (w->scene->f110 != 0) {
            WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
        }
    }
}

struct DOOR_s {
    unsigned char pad0[0xd4];
    nuvec_s pos; // 0xd4
    unsigned char pade0[0x128 - 0xe0];
};

#define LOG_INFO(...)
