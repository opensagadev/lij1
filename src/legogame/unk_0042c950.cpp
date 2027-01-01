// legogame/game.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// The u16 MakeSaveHash returns, at 0x9ad3c4 in the zeroed part of .data.
// Its identity is unproven: saga-pc's MakeSaveHash returns a field of the
// Game global, and whether this game's global at this address is that is
// open - the bytes prove only a u16 here. The name is the pairing's; the
// global takes the repo's unknown-name form.
static u16 g_unk009ad3c4 = 0;

// from saga-pc legogame/game.cpp; not static, as there nothing references
// it here and a static would never be emitted
i32 MakeSaveHash(void) {
    return g_unk009ad3c4;
}

struct Unk432200Data {
    u8 pad0[0xc - 0x0];
    u32 flags14;
};

struct Unk432200Obj {
    u8 pad0[0x112c - 0x0];
    Unk432200Data *data1144;
};

// from lb1 legogame/unk_00431950.cpp
i32 Unk_0042d070(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x40) != 0) {
        return 1;
    }
    return 0;
}

struct Unk432290Data {
    u8 pad0[0xf0 - 0x0];
    u32 flags;
};

struct Unk432290Char {
    char pad0[0x24];
    Unk432290Data *data;
};

struct Unk432290Obj {
    char pad0[0x54];
    Unk432290Char *chr;
};

extern "C" i32 StartupGameFlag0;
extern "C" i32 StartupGameFlag1;

// from lb1 legogame/unk_00431950.cpp
u32 FUN_0042d120(Unk432290Obj *obj) {
    if (StartupGameFlag0 != 0) {
        return 1;
    }
    if (StartupGameFlag1 != 0) {
        return 1;
    }
    return (obj->chr->data->flags & 0x800000) != 0;
}

// from lb1 batman/unk_00431950.cpp
i32 Unk_0042d160(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x2) != 0) {
        return 1;
    }
    return 0;
}
