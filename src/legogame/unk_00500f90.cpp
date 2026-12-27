// legogame/unk_00500f90.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/legogame/worldinfo_unk.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct TORPEDOPACKET { // size 0x88
    u8 count;                  // 0x00
    u8 flags;                  // 0x01
    u8 ricochet_count;         // 0x02
    u8 pickup_state;           // 0x03
    u8 target_type;            // 0x04
    u8 unknown_05[3];          // 0x05
    f32 pickup_timer;          // 0x08
    f32 ricochet_time;         // 0x0c
    f32 steal_timer;           // 0x10
    u32 pickup_data[5];        // 0x14
    u32 pickup_flags[5];       // 0x28
    NUVEC pickup_positions[5]; // 0x3c
    NUVEC ricochet_position;   // 0x78

    union { // size 0x4 by target_type (TORPEDO_TARGET_*)
        void *target;
        struct GIZMOBLOWUP *target_blowup;
        struct GIZTURRET_s *target_turret;
        struct gizobstacle_s *target_obstacle;
    }; // 0x84
} TORPEDOPACKET;

// GLOBAL: LEGOINDY 0x009c5e70
static TORPEDOPACKET TorpedoPackets[16] = {0};

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOINDY 0x00500f90
extern "C" void InitTorpedoPackets(void) {
    memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOINDY 0x00500fb0
TORPEDOPACKET *GetTorpedoPacket(void) {
    i32 index;
    for (index = 0; index < 16; ++index) {
        if ((TorpedoPackets[index].flags & 1) == 0) {
            TorpedoPackets[index].flags |= 1;
            return &TorpedoPackets[index];
        }
    }
    return NULL;
}

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOINDY 0x00501000
void FreeTorpedoPacket(TORPEDOPACKET **packet) {
    i32 index;
    if (packet == NULL || *packet == NULL) {
        return;
    }
    for (index = 0; index < 16; ++index) {
        if (*packet == &TorpedoPackets[index] && (TorpedoPackets[index].flags & 1) != 0) {
            memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
            *packet = NULL;
            return;
        }
    }
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
// GLOBAL: LEGOINDY 0x009334b0
extern NUVEC v010;

struct Unklb1x004fc380Info {
    u8 unk_00[0x114c];
    void *packet; // 0x114c
};

struct Unklb1x004fc380Obj {
    i32 unk_00;
    Unklb1x004fc380Info *info; // 0x4
};

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOINDY 0x00501070
void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
    i32 index;
    if (packet == NULL || count == 0) {
        return;
    }
    if (count > packet->count) {
        count = packet->count;
    } else if (count < 0) {
        return;
    }
    for (index = 1; index <= count; ++index) {
        AddPickups(0, 0, 1, 0, &packet->pickup_positions[packet->count - index], &v010, 5.0f, -1, 1.0f, 2000000.0f, NULL, 1, 0);
    }
    packet->count = (u8)(packet->count - count);
}

struct Unklb1x004fc450Obj {
    char pad[0x15b0];
    u16 f15b0;
};
struct nuvec_s;

// 0x12c-byte entries of the list at world+0x5230
struct Unk004fcca0Ent {
    char pad0[0x58];
    f32 pos[3]; // 0x58
    char pad64[0xa0 - 0x64];
    u32 fa0; // 0xa0
    u32 fa4; // 0xa4
    char pada8[0x126 - 0xa8];
    u16 f126; // 0x126
    char pad128[0x12c - 0x128];
};

// 0x13c-byte entries of the list at world+0x47cc
struct Unk004fcca0Anim {
    char pad0[0x1c];
    char *f1c; // 0x1c, special at +4
    char pad20[0x108 - 0x20];
    u32 f108; // 0x108
    char pad10c[0x13a - 0x10c];
    u16 f13a; // 0x13a
};

struct Unk004fcca0AnimList {
    Unk004fcca0Anim *items; // 0x00
    char pad4[4];
    u16 count; // 0x08
};

struct Unklb1x004fcca0World {
    char pad0[0x12c];
    u32 f12c; // 0x12c
    char pad130[0x47cc - 0x130];
    Unk004fcca0AnimList *anims; // 0x47cc
    char pad47d0[0x5228 - 0x47d0];
    i32 count; // 0x5228
    char pad522c[4];
    Unk004fcca0Ent *list; // 0x5230
};

struct CInfoEntry {
    char pad0[8];
    u64 f8; // 0x08
};

// 0x1648-byte game objects
struct Unklb1x004fcca0Info {
    char pad0[0x24];
    u8 *f24; // 0x24, byte at +0x144
};

struct Unklb1x004fcca0Obj {
    char pad0[0x54];
    Unklb1x004fcca0Info *f54; // 0x54
    char pad58[0x80 - 0x58];
    f32 pos80[3]; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 f1fc; // 0x1fc
    char pad200[0x24c - 0x200];
    i8 f24c; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 f257; // 0x257
    char pad258[0x9db - 0x258];
    i8 f9db; // 0x9db
    char pad9dc[0x1310 - 0x9dc];
    u32 f1310; // 0x1310
    char pad1314[0x15b0 - 0x1314];
    u16 f15b0; // 0x15b0
    char pad15b2[0x1648 - 0x15b2];
};

struct TorpObj {
    char pad0[0x50];
    char *f50; // 0x50
    char *f54; // 0x54
    char pad58[0x5c - 0x58];
    NUVEC position; // 0x5c
    char pad68[0x80 - 0x68];
    NUVEC collision_position; // 0x80
    char pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    char pad1e0[0x1fc - 0x1e0];
    u32 flags1fc; // 0x1fc
    char pad200[0x246 - 0x200];
    u16 angle; // 0x246
    char pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    char pad258[0x114c - 0x258];
    TORPEDOPACKET *packet; // 0x114c
    char pad1150[0x1306 - 0x1150];
    i16 lean; // 0x1306
    char pad1308[0x130c - 0x1308];
    u8 f130c; // 0x130c
    char pad130d[0x1323 - 0x130d];
    u8 f1323; // 0x1323
    char pad1324[0x15b0 - 0x1324];
    u16 model; // 0x15b0
};

// The twin's object is the parameter itself (a local copy changes operand
// order), but GameObject_s is the shared header's type: view it in place.
#define object ((TorpObj *)obj)
#undef object

struct TorpBoltOwner {
    char pad0[0x80];
    NUVEC position; // 0x80
    char pad8c[0x1dc - 0x8c];
    f32 bounds_radius; // 0x1dc
    char pad1e0[0x24c - 0x1e0];
    i8 player_index; // 0x24c
    char pad24d[0x964 - 0x24d];
    f32 f964; // 0x964
    char pad968[0x114c - 0x968];
    TORPEDOPACKET *packet; // 0x114c
};

struct TorpBolt {
    char pad0[4];
    TorpBoltOwner *owner; // 0x04
    f32 orientation[16];  // 0x08
    char pad48[0x88 - 0x48];
    NUVEC position; // 0x88
    char pad94[0xa0 - 0x94];
    NUVEC velocity;  // 0xa0
    NUVEC direction; // 0xac
    char padb8[0xc8 - 0xb8];
    f32 time;     // 0xc8
    f32 speed;    // 0xcc
    f32 lifetime; // 0xd0
    char padd4[4];
    f32 collision_radius; // 0xd8
    char paddc[0xf0 - 0xdc];
    i32 target_arg;  // 0xf0
    u32 target_mask; // 0xf4
    char padf8[0x108 - 0xf8];
    NUVEC bounds_min; // 0x108
    NUVEC bounds_max; // 0x114
};

struct TorpBoltType {
    char pad0[0x14];
    f32 lifetime; // 0x14
};
struct GameObject_s;

struct Unk004fdce0BoltSys {
    char pad0[0x18];
    i32 (*shoot_direction)(char *object, nuvec_s *direction, void *bolt); // 0x18
};

struct Unk004fdce0Bolt {
    char pad0[0xf0];
    u64 f0; // 0xf0
    u32 f8; // 0xf8
};

struct Unklb1x004fdce0Obj {
    char pad0[0x1fc];

    union {
        u32 f1fc; // 0x1fc

        struct {
            u32 f1fc_low : 7;
            u32 player_active : 1;
        };
    };

    char pad1[0x114c - 0x200];
    char *f114c; // 0x114c
    char pad2[0x15b0 - 0x1150];
    u16 f15b0; // 0x15b0
    char pad3[0x1600 - 0x15b2];
    i16 f1600; // 0x1600
};
struct nuvec_s;

struct BoltTypeKw_s {
    u8 pad0[0x20];
    f32 scale; // 0x20
};
struct nupad_s;

struct Entrylb1x004919b0 {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    f32 f1c;     // 0x1c
    char pad20[0x28 - 0x20];
    u16 type; // 0x28
    char pad2a[0x2d - 0x2a];
    u8 flags; // 0x2d
    char pad2e[2];
};

struct Unk004fe0c0Area {
    u8 pad00[0x7c];
    u8 flag7c_0 : 2;
    u8 flag7c_2 : 1;
};

struct Unklb1x004fe0c0Info {
    char pad0[4];
    u8 f4; // 0x04
    char pad5[0x24 - 5];
    u8 *f24; // 0x24, byte at +0x144
};

struct Unklb1x004fe0c0Obj {
    char pad0[0x54];
    Unklb1x004fe0c0Info *f54; // 0x54
    char pad58[0x5c - 0x58];
    NUVEC position; // 0x5c
    char pad68[0x80 - 0x68];
    NUVEC collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 flags1fc_low : 7;
            u32 player_active : 1;
        };
    };

    char pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    char pad258[0x9db - 0x258];
    i8 f9db; // 0x9db
    char pad9dc[0xb6c - 0x9dc];
    f32 target_timer; // 0xb6c
    char padb70[0x112c - 0xb70];
    nupad_s **pad; // 0x112c
    char pad1130[0x114c - 0x1130];
    TORPEDOPACKET *packet; // 0x114c
    char pad1150[0x1208 - 0x1150];
    f32 cooldown; // 0x1208
    char pad120c[0x130c - 0x120c];
    u32 f130c; // 0x130c
    char pad1310[0x1323 - 0x1310];
    u8 f1323; // 0x1323
    char pad1324[0x140c - 0x1324];
    u32 f140c; // 0x140c
    char pad1410[0x15b0 - 0x1410];
    u16 model; // 0x15b0
    char pad15b2[0x1600 - 0x15b2];
    i16 bolt_type; // 0x1600
};

struct Unklb1x004fdfa0Obj {
    char pad0[0x114c];
    TORPEDOPACKET *packet; // 0x114c
    char pad1150[0x15b0 - 0x1150];
    u16 model; // 0x15b0
};

#define UNK_PLAYER(i) ((Unklb1x004fdfa0Obj *)Player[i])
#undef UNK_PLAYER

struct Unklb1x004fecd0Obj {
    char pad0[0x246];
    u16 f246; // 0x246
    char pad248[0x114c - 0x248];
    TORPEDOPACKET *packet; // 0x114c
    char pad1150[0x159e - 0x1150];
    u16 f159e; // 0x159e
    char pad15a0[0x15b0 - 0x15a0];
    u16 f15b0; // 0x15b0
};

struct GIZMOBLOWUP_s;
struct GIZTURRET_s;
struct GIZOBSTACLE_s;

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage, GameObject_s *obj, i32 c);

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage);

i32 GizObstacles_Hit(void *world, GIZOBSTACLE_s *obstacle, nuvec_s *hit_position, i32 player, i32 damage);

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOINDY 0x005011b0
static void TorpedoHitDispatch(void *target, nuvec_s *position, i32 player, u8 target_type) {
    if (target == NULL) {
        return;
    }
    switch (target_type) {
        case 0:
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)target, 1, 11, 1, NULL, 1);
            break;
        case 1:
            GizTurrets_Hit(WORLD, (GIZTURRET_s *)target, position, player, -1);
            break;
        case 2:
            GizObstacles_Hit(WORLD, (GIZOBSTACLE_s *)target, position, player, -1);
            break;
    }
}

void Unk_InlineUser_005011b0(void **t, nuvec_s *p, i32 *player, u8 *type) {
    TorpedoHitDispatch(t[0], &p[0], player[0], type[0]);
    TorpedoHitDispatch(t[1], &p[1], player[1], type[1]);
}

// FUNCTION: LEGOINDY 0x005024e0
extern "C" void fun_004d3450(void) {
}
