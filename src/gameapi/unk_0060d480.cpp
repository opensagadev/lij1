// gameapi/unk_0060d480.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>

// FUNCTION: LEGOINDY 0x0060d3b0
static f32 NuSinApprox(i32 angle);

#include "lb1/gameapi/gameobject_unk.h"

// TCS layout, from saga-pc legoapi/actions/character/tagging.h
typedef struct tag_transfer_s { // size 0x38
    GameObject_s *source;       // 0x00
    NUVEC previous[3];          // 0x04
    f32 height_fraction[3];     // 0x28
    f32 elapsed;                // 0x34
} TAG_TRANSFER;

// GLOBAL: LEGOINDY 0x00ad1018
static TAG_TRANSFER Tag_Transfer[2];

#define Tag_TransferResetTimer 0.5f
// GLOBAL: LEGOINDY 0x00ad1090
extern i32 g_unk00ad1090;
// GLOBAL: LEGOINDY 0x00938244
extern i32 g_unk00938244;
// GLOBAL: LEGOINDY 0x00ad108c
extern f32 g_unk00ad108c;

// FUNCTION: LEGOINDY 0x0060d480
void Tag_SetMode(i32 mode, f32 a, i32 b) {
    g_unk00938244 = mode;
    if (mode == 2) {
        g_unk00ad108c = a;
        g_unk00ad1090 = b;
    } else {
        g_unk00ad1090 = b;
    }
}

// FUNCTION: LEGOINDY 0x0060d4b0
i32 GetUnk00ad1090() {
    return g_unk00ad1090;
}

// FUNCTION: LEGOINDY 0x0060d4c0
void Tag_SetDone(char *obj) {
    if (*(u32 *)(obj + 0x1fc) & 0x80) {
        if (g_unk009c3080 == 0) {
            g_unk009c3080 = 1;
        } else if (g_unk009c3080 == 1) {
            g_unk009c3080 = 2;
        }
        g_unk009c307c = 1;
    }
}

struct TagEntry0060d9b0 {
    char *obj;
    char pad4[0x14 - 4];
    char name[0x10];
    u16 w24;
    u8 b26;
    i8 b27;
    i8 b28;
    char pad29[3];
};

struct TagWorldInner0060d9b0 {
    char pad0[0x64];
    u32 f64;
    char pad68[0xd8 - 0x68];
    i8 b_d8;
};

struct TagWorld00637c00 {
    char pad0[0x12c];
    TagWorldInner0060d9b0 *p12c;
};

// GLOBAL: LEGOINDY 0x00ad0eb8
extern TagEntry0060d9b0 g_unk00ad0eb8[8];
// GLOBAL: LEGOINDY 0x00ad1088
extern i32 g_unk00ad1088;

struct Unklb1x_637_a70Info {
    i32 pad0[2];
    u64 f8;
};

// GLOBAL: LEGOINDY 0x00938244
extern i32 g_unk00938244;
// GLOBAL: LEGOINDY 0x00aae1f0
extern char *Player[];

// FUNCTION: LEGOINDY 0x0060d990
void ClearTakeOverObjectSys(void) {
    memset(g_unk00ad0eb8, 0, 0x160);
    g_unk00ad1088 = 0;
}

struct Unk00637cf0Area {
    char pad0[0x108];
    u64 mask;
};

// g_unk00ad0eb8 as the take-over store and restore passes see it.
struct TakeOverlb1x00637e50 {
    GameObject_s *object; // 0x00
    NUVEC position;       // 0x04
    i32 heading;          // 0x10
    char script_name[16]; // 0x14
    i16 character_id;     // 0x24
    u8 source_creature;   // 0x26
    u8 registered_level;  // 0x27
    u8 current_level;     // 0x28
    u8 hitpoints;         // 0x29
    u8 contact_index;     // 0x2a
    u8 pad2b;
};

#define takeoverobjects ((TakeOverlb1x00637e50 *)g_unk00ad0eb8)
struct GameObject_s;
struct nuvec_s;

// FUNCTION: LEGOINDY 0x0060ddf0
static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
    f32 lower;
    point->x = object->v80.x;
    point->z = object->v80.z;
    lower = object->collision_min.y;
    point->y = lower + (object->collision_max.y - lower) * height;
}

// from saga-pc legoapi/tagging.cpp
// FUNCTION: LEGOINDY 0x0060de30
void Tag_ResetTransfers(void) {
    Tag_Transfer[0].elapsed = Tag_TransferResetTimer;
    Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

struct TagObjDef {
    char pad0[0x144];
    u32 flags;
};

struct TagObjInner {
    char pad0[0x24];
    TagObjDef *def;
};

struct TagObjList {
    char pad0[0xc];
    i32 *entries;
};

struct TagObj {
    char pad0[0x50];
    TagObjList *list;
    TagObjInner *inner;
};

struct Unk006380a0Entry {
    void *src;
    nuvec_s pts[3];
    f32 r[3];
    f32 f34;
};

// GLOBAL: LEGOINDY 0x00ad1018
extern Unk006380a0Entry g_unk00ad1018[2];

struct Unk0060de50Src {
    char pad0[0x80];
    f32 f80;
    char pad84[4];
    f32 f88;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[8];
    f32 f188;
};

struct Unk0060de50Player {
    char pad0[0x24c];
    i8 b24c;
};

// FUNCTION: LEGOINDY 0x0060de50
void FUN_0060de50(Unk0060de50Src *s, Unk0060de50Player *p) {
    if (g_unk00ad1090 & 2) {
        if (p->b24c == 0 || p->b24c == 1) {
            g_unk00ad1018[p->b24c].src = s;
            g_unk00ad1018[p->b24c].f34 = 0.0f;
            for (i32 i = 0; i < 3; i++) {
                g_unk00ad1018[p->b24c].r[i] = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
                f32 r = g_unk00ad1018[p->b24c].r[i];
                nuvec_s *pt = &g_unk00ad1018[p->b24c].pts[i];
                pt->x = s->f80;
                pt->z = s->f88;
                f32 a = s->f17c;
                pt->y = a + (s->f188 - a) * r;
            }
        }
    }
}

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// Not paired with a LIJ1 address: the functions here need it.
static inline void TagGetPoint(char *obj, NUVEC *out, f32 fraction) {
    out->x = *(f32 *)(obj + 0x80);
    out->z = *(f32 *)(obj + 0x88);
    f32 bottom = *(f32 *)(obj + 0x17c);
    out->y = (*(f32 *)(obj + 0x188) - bottom) * fraction + bottom;
}

// from saga-pc legoapi/tagging.cpp Tag_UpdateTransfers
// FUNCTION: LEGOINDY 0x0060df70
void FUN_0060df70(i32 effect0, i32 effect1, i32 count) {
    f32 phase;
    TAG_TRANSFER *transfer = Tag_Transfer;
    for (i32 player = 0; player < 2; ++player, ++transfer) {
        if (Player[player] == 0) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        if (!(transfer->elapsed < Tag_TransferResetTimer)) {
            continue;
        }
        f64 t = transfer->elapsed + FRAMETIME;
        phase = t;
        transfer->elapsed = t;
        if (phase > Tag_TransferResetTimer) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        phase = phase + phase;
        for (i32 particle = 0; particle < 3; ++particle) {
            NUVEC from;
            NUVEC to;
            TagGetPoint((char *)transfer->source, &from, transfer->height_fraction[particle]);
            TagGetPoint(Player[player], &to, transfer->height_fraction[particle]);
            if (particle == 1) {
                phase = NuSinApprox((i32)(phase * 16384.0));
            } else if (particle == 2) {
                phase = 1.0f - NuSinApprox((i32)(phase * 16384.0 + 16384.0));
            }
            to.x = from.x + (to.x - from.x) * phase;
            to.y = from.y + (to.y - from.y) * phase;
            f32 target_z = to.z;
            to.z = from.z + (target_z - from.z) * phase;
            if (particle == 1) {
                to.y += NuSinApprox((i32)(phase * 65536.0)) * (f64)0.005f;
            } else if (particle == 2) {
                to.y += NuSinApprox(0x4000 - (i32)(phase * -32768.0)) * (f64)0.01f;
            }
            AddVariableShotDebrisEffectTimed1(player == 0 ? effect0 : effect1, &to, count, FRAMETIME, 0, 0, 0);
            transfer->previous[particle] = to;
        }
    }
}

struct Unklb1x00638420Inner {
    char padb8[0xb8];
    f32 fb8;
    char padbc[0xc8 - 0xbc];
    f32 fc8;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00aae1f0
extern char *Player[];

struct Unk638900Ent {
    f32 x, m, y;
    f32 pad[13];
};

struct Unklb1x_638_900Tab {
    char pad0[0x14];
    i32 present[20];
};

struct Unklb1x_638_900World {
    char pad0[0x130];
    char *area;
    char pad134[0x2b04 - 0x134];
    char *items;
};
