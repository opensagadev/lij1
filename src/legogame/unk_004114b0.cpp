// legogame/unk_004114b0.cpp: ported from lb1 (tools/mapping/port.py).

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct GameObject_s;
#include "lb1/nu2api/numath/nuvec_api.h"
struct TeleportNodeView;
struct UnkAIResetView;
struct Unk5e2220Entry;
struct Unklb1x_5e2_2c0;

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c);

#define TAIL_lb1x_411_890(tpv)                                                                                                             \
    {                                                                                                                                      \
        UAT(UAT(o, 0x360, char *), 0x5c, nuvec_s) = *(nuvec_s *)(tpv);                                                                     \
        char *t = UAT(o, 0x360, char *);                                                                                                   \
        UAT(o, 0x98, nuvec_s) = UAT(t, 0x5c, nuvec_s);                                                                                     \
        UAT(o, 0x80, nuvec_s) = UAT(t, 0x5c, nuvec_s);                                                                                     \
        plr_lastpos = UAT(o, 0x80, nuvec_s);                                                                                               \
        UAT(o, 0x8c, nuvec_s) = UAT(o, 0x80, nuvec_s);                                                                                     \
        UAT(o, 0x68, nuvec_s) = v000;                                                                                                      \
        if (UAT(o, 0x15d0, i32) != 0) {                                                                                                    \
            if (FUN_lb1x005e22c0((Unklb1x_5e2_2c0 *)o, 2) == 0)                                                                            \
                UAT(o, 0x15d0, i32) = 0;                                                                                                   \
        }                                                                                                                                  \
        if (UAT(o, 0x15d0, i32) == 0)                                                                                                      \
            UAT(o, 0x15d0, void *) =                                                                                                       \
                FUN_005c58f0(UAT(WORLD, 0x4784, Unk5c58f0Table *), (Unklb1x_5e2_2c0 *)o, UAT(o, 0x3ec, i32), UAT(o, 0x3f0, u8), 2, 0);     \
        if (UAT(o, 0x15d0, i32) != 0)                                                                                                      \
            GameObjectSetCanUse(go, UAT(UAT(o, 0x15d0, char *), 4 + (UAT(o, 0x3f0, u8) == 0) * 4, void *), 6, 0, 1.0f);                    \
        loc[0] = UAT(o, 0x80, u32);                                                                                                        \
        loc[1] = UAT(o, 0x84, u32);                                                                                                        \
        loc[2] = UAT(o, 0x88, u32);                                                                                                        \
        hit = Ledge_AttachPoint(o, WORLD, (f32 *)loc, 0, 0, &out, 0, 0, 0);                                                                \
        if (hit != 0)                                                                                                                      \
            Ledge_AttachTo(o, hit, (f32 *)loc, out);                                                                                       \
        AISysGetCharacterPathPos(UAT(WORLD, 0x2bf8, AISYS_s *), o, o + 0x290, 0xff, 1);                                                    \
        return 1;                                                                                                                          \
    }
struct AIPATH;

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Pathlb1x00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connectionlb1x00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Flagslb1x00411d90 { // GameObject +0x140c
    u32 low : 16;
    u32 jump_pending : 1;
    u32 high : 15;
};

struct Packetlb1x00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Pathlb1x00411d90 *path;
    Connectionlb1x00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

struct Ownerlb1x00412f80 {
    char pad0[0x418];
    char *node; // 0x418
    char pad41c[0x958 - 0x41c];
    nuvec_s launch_origin; // 0x958
    char pad964[0x9db - 0x964];
    u8 context; // 0x9db
};

struct Objectlb1x00412f80 {
    Ownerlb1x00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

// from saga-pc legogame/hub.cpp (Indy_PrepareBigJump)
// FUNCTION: LEGOINDY 0x004114b0
i32 FUN_004114b0(Packetlb1x00411d90 *packet, Objectlb1x00412f80 *object) {
    char *owner = (char *)object->owner;
    PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
    if ((packet->connection->traversal_flags[packet->direction] & 0x800) != 0) {
        packet->movement_destination = packet->path->nodes[packet->connection->node_indices[packet->direction]].position;
        packet->flags |= 0x800000;
        packet->movement_stopping_distance = 0.0f;
        object->flags |= 0x2000;
        return 1;
    }
    if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
        return 1;
    }
    StartBigJump((GameObject_s *)owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
    UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 3);
    return 0;
}

typedef struct climb_slot_s {     // size 0x20
    nuvec_s normal;               // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

typedef struct climb_system_s CLIMB_SYSTEM;

typedef i32 (*PrepareSpecialMoveFnlb1x00414670)(Packetlb1x00411d90 *, Objectlb1x00412f80 *, i32);

struct PrepareSpecialMove00414670 {
    u32 capabilities;
    PrepareSpecialMoveFnlb1x00414670 prepare;
};

typedef i32 (*MidSpecialMoveFnlb1x00414850)(void *, void *, Objectlb1x00412f80 *);

struct LineVertexlb1x004148f0 {
    nuvec_s position;
    nuvec_s normal;
    u32 colour;
    f32 u;
    f32 v;
};
