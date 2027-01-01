// legoapi/gameantinode.cpp: from saga-pc's file of that name.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/ai/game/gameantinode.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct antinode_s {  // size 0x40
    NUVEC position;          // 0x00
    f32 radius;              // 0x0c
    f32 min_y;               // 0x10
    f32 max_y;               // 0x14
    f32 extent_x;            // 0x18
    f32 extent_z;            // 0x1c
    f32 remaining_time;      // 0x20
    u32 user_data[3];        // 0x24
    u16 angle;               // 0x30
    u8 shape;                // 0x32
    u8 grid_min_x;           // 0x33
    u8 grid_min_z;           // 0x34
    u8 grid_max_x;           // 0x35
    u8 grid_max_z;           // 0x36
    u8 reserved_37;          // 0x37
    struct antinode_s *next; // 0x38
    u8 unknown_3c[4];        // 0x3c
} ANTINODE;

typedef struct antinode_sys_s { // size 0x18
    ANTINODE *nodes;            // 0x00
    ANTINODE *active;           // 0x04
    ANTINODE *free;             // 0x08
    WORLDINFO *world;           // 0x0c
    i32 capacity;               // 0x10
    i32 count;                  // 0x14
} ANTINODE_SYS;

struct GCData00631be0 {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c;
    u8 padf4[0x100 - 0xf4];
    u32 flags14c;
    u8 pad104[0x164 - 0x104];
    u16 sfx;
    u8 pad166[0x1cc - 0x166];
};
struct GAMECHARACTERDATA_s;
extern "C" GAMECHARACTERDATA_s *GCDataList;
i32 GameAudio_GetSfxId(i32 id);

// from lb1 gameapi/unk_00631020.cpp
i32 GCData_GetSfxId(i32 index) {
    if ((i16)((GCData00631be0 *)GCDataList)[index].sfx != -1) {
        return (i16)((GCData00631be0 *)GCDataList)[index].sfx;
    }
    if ((((GCData00631be0 *)GCDataList)[index].flags13c & 0x100000) && !(((GCData00631be0 *)GCDataList)[index].flags14c & 0x1)) {
        return GameAudio_GetSfxId(0x5c);
    }
    return 0;
}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
f32 GameantinodeFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

void *GameAntnode_CreateSys(WORLDINFO *world, VARIPTR *buffer, VARIPTR *end, i32 count) {
    u32 node_bytes = (u32)count * sizeof(ANTINODE);
    u32 total_bytes = node_bytes + sizeof(ANTINODE_SYS);
    ANTINODE_SYS *system;
    ANTINODE *node;
    i32 i;
    buffer->addr = (buffer->addr + 15) & ~15u;
    if (count == 0 || buffer->addr + total_bytes > end->addr) {
        return NULL;
    }
    memset(buffer->void_ptr, 0, total_bytes);
    system = (ANTINODE_SYS *)buffer->void_ptr;
    buffer->addr += sizeof(ANTINODE_SYS);
    system->nodes = (ANTINODE *)buffer->void_ptr;
    system->capacity = count;
    system->world = world;
    system->free = system->nodes;
    node = system->nodes;
    for (i = 1; i < system->capacity - 1; ++i) {
        node->next = &system->nodes[i];
        node = node->next;
    }
    buffer->addr += node_bytes;
    return system;
}

void GameAntinode_UnregisterAntiNode(void *opaque_system, void *opaque_node) {
    ANTINODE_SYS *system = (ANTINODE_SYS *)opaque_system;
    ANTINODE *node = (ANTINODE *)opaque_node;
    ANTINODE *previous;
    if (!system || !system->active || !node) {
        return;
    }
    previous = system->active;
    if (previous == node) {
        system->active = previous->next;
        node->next = system->free;
        system->free = node;
    } else {
        while (previous->next) {
            if (previous->next == node) {
                previous->next = node->next;
                node->next = system->free;
                system->free = node;
                break;
            }
            previous = previous->next;
        }
    }
    --system->count;
}

extern "C" void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, i32 colour);

struct Unk637260Player {
    char pad0[0x84];
    f32 y;
};

extern "C" Unk637260Player *Player;

struct Unk65dc50Box {
    char pad0[0x14c];
    f32 x0;
    char pad150[4];
    f32 z0;
    f32 x1;
    char pad15c[4];
    f32 z1;
};

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

struct AntWorld {
    char pad0[0x14c];
    NUVEC level_min; // 0x14c
    NUVEC level_max; // 0x158
};

void GameAntinode_FindGridPosition(void *opaque_world, NUVEC *position, f32 radius_x, f32 radius_z, u8 *min_x, u8 *min_z, u8 *max_x,
                                   u8 *max_z) {
    AntWorld *world = (AntWorld *)opaque_world;
    f32 cell_x = (world->level_max.x - world->level_min.x) * (1.0 / 64.0);
    f32 cell_z = (world->level_max.z - world->level_min.z) * (1.0 / 64.0);
    f32 offset;
    if (min_x != NULL) {
        offset = position->x - radius_x - world->level_min.x;
        offset = NuFdiv(offset, cell_x);
        *min_x = (u8)offset;
        if (*min_x > 63) {
            *min_x = 63;
        }
    }
    if (max_x != NULL) {
        offset = position->x + radius_x - world->level_min.x;
        offset = NuFdiv(offset, cell_x);
        *max_x = (u8)offset;
        if (*max_x > 63) {
            *max_x = 63;
        }
    }
    if (min_z != NULL) {
        offset = position->z - radius_z - world->level_min.z;
        offset = NuFdiv(offset, cell_z);
        *min_z = (u8)offset;
        if (*min_z > 63) {
            *min_z = 63;
        }
    }
    if (max_z != NULL) {
        offset = position->z + radius_z - world->level_min.z;
        offset = NuFdiv(offset, cell_z);
        *max_z = (u8)offset;
        if (*max_z > 63) {
            *max_z = 63;
        }
    }
}

void FUN_00637260(Unk65dc50Box *b) {
    f32 cell_x = (b->x1 - b->x0) * (1.0 / 64.0);
    f32 cell_z = (b->z1 - b->z0) * (1.0 / 64.0);
    f32 i;
    f64 x;
    f64 z;
    nuvec_s start;
    nuvec_s end;
    for (i = 0.0f; i < 64.0f; i++) {
        x = i * cell_x + b->x0;
        start.x = x;
        start.y = Player->y;
        start.z = b->z0;
        end.x = x;
        end.y = Player->y;
        end.z = b->z1;
        NuRndrLine3dDbg(start.x, start.y, start.z, end.x, end.y, end.z, 0xff0000ff);
    }
    for (i = 0.0f; i < 64.0f; i++) {
        start.x = b->x0;
        start.y = Player->y;
        z = i * cell_z + b->z0;
        start.z = z;
        end.x = b->x1;
        end.y = Player->y;
        end.z = z;
        NuRndrLine3dDbg(start.x, start.y, start.z, end.x, end.y, end.z, 0xff00ff00);
    }
}
