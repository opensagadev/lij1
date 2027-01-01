// legogame/unk_00500f90.cpp: ported from lb1.
#include "lb1/legogame/worldinfo_unk.h"

#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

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

static TORPEDOPACKET TorpedoPackets[16] = {0};

#include <string.h>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

void Unk_InlineUser_00500d00(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

void Unk_InlineUser_00500d50(f32 *dst, f32 *src) {
    NuMtxCopyInline(dst, src);
}

void Unk_InlineUser_00500e90(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

// from saga-pc legogame/torpedo.cpp
extern "C" void InitTorpedoPackets(void) {
    memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

// from saga-pc legogame/torpedo.cpp
extern "C" TORPEDOPACKET *GetTorpedoPacket(void) {
    i32 index;
    for (index = 0; index < 16; ++index) {
        if ((TorpedoPackets[index].flags & 1) == 0) {
            TorpedoPackets[index].flags |= 1;
            return &TorpedoPackets[index];
        }
    }
    return NULL;
}

// from saga-pc legogame/torpedo.cpp
extern "C" void FreeTorpedoPacket(TORPEDOPACKET **packet) {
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
extern "C" NUVEC v010;

// from saga-pc legogame/torpedo.cpp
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
struct nuvec_s;

struct TorpObj {
    u8 pad0[0x50 - 0x0];
    char *f50; // 0x50
    char *f54; // 0x54
    u8 pad58[0x5c - 0x58];
    NUVEC position; // 0x5c
    u8 pad68[0x80 - 0x68];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 angle; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    u8 pad258[0x1134 - 0x258];
    TORPEDOPACKET *packet; // 0x1134
    u8 pad1138[0x1282 - 0x1138];
    i16 lean; // 0x1282
    u8 pad1284[0x1288 - 0x1284];
    u8 f1288; // 0x1288
    u8 pad1289[0x129f - 0x1289];
    u8 f129f; // 0x129f
    u8 pad12a0[0x152c - 0x12a0];
    u16 model; // 0x152c
    u8 pad152e[0x1530 - 0x152e];
};

// The twin's object is the parameter itself (a local copy changes operand
// order), but GameObject_s is the shared header's type: view it in place.
#define object ((TorpObj *)obj)
#undef object
struct GameObject_s;
struct nuvec_s;

struct Unklb1x004fdfa0Obj {
    char pad0[0x114c];
    TORPEDOPACKET *packet; // 0x114c
    char pad1150[0x15b0 - 0x1150];
    u16 model; // 0x15b0
};

#define UNK_PLAYER(i) ((Unklb1x004fdfa0Obj *)Player[i])
#undef UNK_PLAYER

struct GIZMOBLOWUP_s;
struct GIZTURRET_s;
struct GIZOBSTACLE_s;

extern "C" i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage, GameObject_s *obj, i32 c);

extern "C" i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage);

i32 GizObstacles_Hit(void *world, GIZOBSTACLE_s *obstacle, nuvec_s *hit_position, i32 player, i32 damage);

i32 Unk_00501120(void) {
    return 3;
}

// from saga-pc legogame/torpedo.cpp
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
