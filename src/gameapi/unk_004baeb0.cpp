// gameapi/unk_004baeb0.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x006320d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"

struct ListEntry004baf90 {
    char pad0[0xa80];
    u32 bit0 : 1;
    u32 bit1 : 1;
    char pad1[0xa84 - 0xa84 + 0];
};

struct List004baf90 {
    char *entries;
    char pad0[2];
    i16 count;
};
struct nuhspecial_s;

i32 NuSpecialExistsFn(nuhspecial_s *special);

struct V3_004baf10 {
    u32 x, y, z;
};

struct EntryPos004baf10 {
    V3_004baf10 cur;
    V3_004baf10 prev;
    char pad[0xa84 - 0x18];
};

struct EntryList004baf10 {
    EntryPos004baf10 *entries;
    char pad0[2];
    i16 count;
};

struct FUN_lb1x00632110_sys {
    char *forces;
    short count;
    short pad6;
};

struct FUN_lb1x00632110_ctx {
    char pad0[0x104];
    char buf104[4];
    char buf108[4];
    char pad10c[0x20];
    char *info;
    char pad130[0x515c];
    FUN_lb1x00632110_sys *sys;
};

struct Entrylb1x006323a0 {
    char pad0[0xa60];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    char pad70[0x10];
    u32 flag : 1;
};

struct Listlb1x006323a0 {
    Entrylb1x006323a0 *entries;
    char pad4[2];
    i16 count;
};

struct RailSyslb1x00632230 {
    char *entries;
    u16 count;
    i16 used;
};
struct Biglb1x006326e0;

struct Objlb1x00632480 {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x1648 - 0x258];
};

struct Entrylb1x00632480 {
    char pad0[0x18];
    char pk1[0x24];
    char pk2[0xa64 - 0x3c];
    i32 obj;
    i32 chr;
    char pad[0xa80 - 0xa6c];
    u32 flags;
};

struct CharSyslb1x00632480 {
    char pad0[0x18];
    char *models;
    u16 *map;
};

struct Listlb1x00632480 {
    char *entries;
    char pad4[2];
    i16 count;
};

// FUNCTION: LEGOINDY 0x004baeb0
void Rail_ClearRailSpecials(EntryList004baf10 *list, i32 index) {
    if (list && index > 0 && index < list->count) {
        memset(&list->entries[index].prev, 0, sizeof(V3_004baf10));
        memset(&list->entries[index].cur, 0, sizeof(V3_004baf10));
    }
}

// FUNCTION: LEGOINDY 0x004baf10
void Rail_SetRailSpecial(EntryList004baf10 *list, i32 index, u32 *pos) {
    if (list && index >= 0 && index <= list->count) {
        if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
            list->entries[index].prev = list->entries[index].cur;
            list->entries[index].cur = *(V3_004baf10 *)pos;
        }
    }
}

// FUNCTION: LEGOINDY 0x004baf90
void Rail_SetJump(List004baf90 *list, i32 index, i32 on) {
    if (list && index >= 0 && index <= list->count) {
        ((ListEntry004baf90 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
    }
}

struct Entrylb1x006326e0 {
    char pad0[0xa64];
    i32 key;
    char pad1[0xa84 - 0xa68];
};

struct Biglb1x006326e0 {
    char pad0[0x1648];
};

struct Entry004bb050 {
    char pad0[0x18];
    char anim[2][0x24];
    char poi[2][0x500];
    char padA60[0xa68 - 0xa60];
    i32 object[2];
    char padA70[0xa84 - 0xa70];
};

struct List004bb050 {
    Entry004bb050 *entries;
    char pad4[2];
    i16 count;
};

// FUNCTION: LEGOINDY 0x004bb050
i32 Rail_GetObjectId(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].object[side != 0];
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x004bb0a0
char *Rail_GetMiniAnim(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].anim[side != 0];
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x004bb0f0
char *Rail_GetPoiMtx(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].poi[side != 0];
    }
    return 0;
}

struct Rail00632800Ent {
    char pad[0xa7c];
    f32 f7c;
};

struct DrawRailSparksWorld {
    char pad0[0x138];
    char *p138;
};

struct Unk632a00Ent {
    char pad[0xa70];
    f32 f;
    f32 g;
    f32 h;
    f32 i;
    u32 flags;
};

struct Unklb1x_632_a00List {
    Unk632a00Ent *entries;
    char pad4[2];
    i16 count;
};

struct Unklb1x_632_a00Rd {
    char pad[0x2c];
    f32 fa;
    f32 fb;
};

int NuSpecialExistsFn(nuhspecial_s *sp);
