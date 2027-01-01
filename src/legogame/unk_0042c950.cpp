// legogame/game.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include "../nu2api/numath/nuvec.h"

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

struct Unk0042cdc0Creature { // size 0xa8
    u8 pad0[0x20];
    nuvec_s position; // 0x20
    u8 pad2c[0xa8 - 0x2c];
};

struct Unk0042cdc0AiSys {
    u8 pad0[0x224];
    Unk0042cdc0Creature *creatures; // 0x224
};

struct Unk0042cdc0Level {
    u8 pad0[0x62];
    i16 index; // 0x62
};

struct Unk0042cdc0World {
    u8 pad0[0x12c];
    Unk0042cdc0Level *level; // 0x12c
    u8 pad130[0x2bc4 - 0x130];
    Unk0042cdc0AiSys *ai_sys; // 0x2bc4
};

struct Unk0042cdc0Link {
    u8 pad0[0x138];
    u8 creature_index; // 0x138
};

struct Unk0042cdc0Obj {
    u8 pad0[0x4];
    Unk0042cdc0Link *link; // 0x04
    u8 pad8[0x80 - 0x8];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x98 - 0x8c];
    nuvec_s previous_position; // 0x98
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s start_position; // 0x1b4
};

struct Unk0042cdc0Area {
    u8 pad0[0xf0];
    i16 level_index; // 0xf0
};

extern f32 g_unk009c4628;
extern Unk0042cdc0Level *g_unk009c38a8;
extern "C" f32 GetVehicleAreaRememberSpeed(void);
extern "C" Unk0042cdc0Obj *GetNamedGameObject(Unk0042cdc0AiSys *sys, char *name);

void FUN_0042cdc0(Unk0042cdc0World *world, Unk0042cdc0Area *area) {
    Unk0042cdc0Obj *obj;
    i32 index;
    g_unk009c4628 = GetVehicleAreaRememberSpeed();
    if (area->level_index == world->level->index && world->level == g_unk009c38a8) {
        obj = GetNamedGameObject(world->ai_sys, "staffcar");
        if (obj != NULL) {
            index = obj->link->creature_index;
            if (index != -1) {
                obj->start_position = world->ai_sys->creatures[index].position;
                obj->previous_position = obj->start_position;
                obj->collision_position = obj->start_position;
            }
        }
        obj = GetNamedGameObject(world->ai_sys, "motorbike");
        if (obj != NULL) {
            index = obj->link->creature_index;
            if (index != -1) {
                obj->start_position = world->ai_sys->creatures[index].position;
                obj->previous_position = obj->start_position;
                obj->collision_position = obj->start_position;
            }
        }
        obj = GetNamedGameObject(world->ai_sys, "bicycle");
        if (obj != NULL) {
            index = obj->link->creature_index;
            if (index != -1) {
                obj->start_position = world->ai_sys->creatures[index].position;
                obj->previous_position = obj->start_position;
                obj->collision_position = obj->start_position;
            }
        }
    }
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

struct Unk0042d0d0Data {
    u8 pad0[0xf0 - 0x0];
    u32 flags;
    u8 padf4[0xfc - 0xf4];
    u32 flagsfc;
};

struct Unk0042d0d0Char {
    char pad0[0x4];
    u32 model_flags; // 0x04
    char pad8[0x24 - 0x8];
    Unk0042d0d0Data *data;
};

struct Unk0042d0d0Obj {
    char pad0[0x54];
    Unk0042d0d0Char *chr;
};

i32 FUN_0042d0d0(Unk0042d0d0Obj *obj) {
    if (StartupGameFlag0 != 0) {
        if ((obj->chr->data->flagsfc & 4) != 0) {
            return 1;
        }
        if ((obj->chr->model_flags & 0x40000000) == 0) {
            return 1;
        }
    }
    return (obj->chr->data->flags & 0x800000) != 0;
}

// from lb1 batman/unk_00431950.cpp
i32 FUN_0042d0a0(Unk432290Obj *obj) {
    if (StartupGameFlag0 != 0) {
        return 1;
    }
    return (obj->chr->data->flags & 0x800000) != 0;
}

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
