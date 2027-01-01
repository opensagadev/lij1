// gameapi/unk_00618b00.cpp: ported from lb1.
#include "lb1/nu2api/numath/nuvec_api.h"
extern u32 g_unk00acc690;
extern u32 *g_unk00ad17f4;

void Unk_00618b00(void) {
    g_unk00acc690 = 0xffffffff;
    if (g_unk00ad17f4) {
        *g_unk00ad17f4 = 0xffffffff;
    }
}

struct ItemTable {
    char *items;
    i32 count;
};
struct SuitRouteRecord;

struct SuitRouteList {
    SuitRouteRecord *items;
    i32 count;
};

extern SuitRouteList *g_itemTable;

// from lb1 gameapi/unk_006410f0.cpp
char *Unk_NextItem(char *obj) {
    return ((ItemTable *)g_itemTable)->items + ((*(u8 *)(obj + 0x42) + 1) % ((ItemTable *)g_itemTable)->count) * 0x44;
}

struct ItemTableEntry {
    u8 pad0[0x40];
    i16 id; // 0x40
    u8 pad42[0x44 - 0x42];
};

ItemTableEntry *ItemTable_FindById(i32 id, i32 check_mask) {
    i32 i;
    for (i = g_itemTable->count - 1; i >= 0; i--) {
        if ((check_mask == 0 || (g_unk00acc690 & (1 << i)) != 0) && ((ItemTableEntry *)g_itemTable->items)[i].id == id) {
            return &((ItemTableEntry *)g_itemTable->items)[i];
        }
    }
    return NULL;
}
