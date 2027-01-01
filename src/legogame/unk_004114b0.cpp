// legogame/unk_004114b0.cpp: ported from lb1.

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct GameObject_s;
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
struct TeleportNodeView;
struct UnkAIResetView;
struct Unk5e2220Entry;
struct Unklb1x_5e2_2c0;

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);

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

typedef struct climb_slot_s {     // size 0x20
    nuvec_s normal;               // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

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
    SetSpecialMove((UnkAIResetView *)owner, (u32)destination, 0, 3);
    return 0;
}

struct Owner004115d0 {
    u8 pad0[0x418 - 0x0];
    char *node;
    u8 pad41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 pad964[0x9c5 - 0x964];
    u8 context;
};

struct Object004115d0 {
    Owner004115d0 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

extern "C" void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004115d0(void *system, void *packet, Object004115d0 *object) {
    Owner004115d0 *owner = object->owner;
    if (owner->context == 0x1f) {
        owner->launch_origin = *(nuvec_s *)(owner->node + 4);
        object->flags |= 0x4000;
        return 1;
    }
    ClearSpecialMove((UnkAIResetView *)owner);
    return 0;
}

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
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

struct Owner00412f80 {
    u8 pad0[0x418 - 0x0];
    char *node;
    u8 pad41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 pad964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_00411630(Packet00411d90 *packet, Object00412f80 *object) {
    PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
    char *owner = (char *)object->owner;
    if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 1, 0) != 0) {
        return 1;
    }
    if (UAT(owner, 0x9c5, i8) != 0x44 && UAT(owner, 0x1534, f32) <= 0.0f) {
        SetSpecialMove((UnkAIResetView *)owner, (u32)destination, 0, 4);
        object->flags |= 0x2000;
        return 1;
    }
    return 0;
}

extern "C" u32 GAMEPAD_JUMP;
void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004116d0(void *system, void *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
    UAT(owner, 0x3a0, f32) = 0.0f;
    object->flags |= 0x4000;
    UAT(owner, 0x1378, u32) |= 0x8000;
    if (UAT(owner, 0x152b, u8) == 0) {
        if (UAT(owner, 0x9c5, u8) == 0) {
            UAT(owner, 0x152b, u8) = 1;
        } else {
            UAT(UAT(owner, 0x1114, char *), 8, u32) |= GAMEPAD_JUMP;
            return 1;
        }
    }
    if (UAT(owner, 0x9c5, u8) == 0x44 ||
        (UAT(owner, 0x9c5, u8) != 0 && (UAT(owner, 0x24d, u8) != 0 || UAT(owner, 0x60, f32) < UAT(UAT(owner, 0x418, char *), 0x18, f32)))) {
        ClearSpecialMove((UnkAIResetView *)owner);
        return 0;
    }
    return 1;
}

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
CLIMB_SLOT *FindClimbObject(void *system, void *connection);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004117b0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    CLIMB_SLOT *slot = UAT(owner, 0x1558, CLIMB_SLOT *);
    if (slot == 0 || slot->connection != (struct AIPATHCNX *)packet->connection) {
        UAT(owner, 0x1558, CLIMB_SLOT *) = FindClimbObject(UAT(WORLD, 0x4758, void *), packet->connection);
    }
    if (UAT(owner, 0x1558, CLIMB_SLOT *) != 0) {
        PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
        PathNode00411d90 *source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        if ((packet->connection->traversal_flags[packet->direction] & 0x200000) != 0) {
            if (UAT(owner, 0x9c5, u8) != 0x43) {
                packet->movement_destination.x = UAT(owner, 0x1558, CLIMB_SLOT *)->impact_x - UAT(owner, 0x1558, CLIMB_SLOT *)->normal.x;
                packet->movement_destination.y = UAT(owner, 0x60, f32);
                packet->movement_destination.z = UAT(owner, 0x1558, CLIMB_SLOT *)->impact_z - UAT(owner, 0x1558, CLIMB_SLOT *)->normal.z;
                UAT(owner, 0x3a0, f32) = 0.0f;
                return 1;
            }
        } else {
            if (destination->position.y > source->position.y) {
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 5);
            } else {
                if (UAT(owner, 0x24d, u8) != 0 && UAT(owner, 0x60, f32) < source->min_height) {
                    return 0;
                }
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 6);
            }
        }
    }
    return 1;
}

i32 FUN_004107d0(void *self, void *p2, void *p3);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_00411940(Packet00411d90 *packet, Object00412f80 *object, void *p3) {
    GameObject_s *owner = (GameObject_s *)object->owner;
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags & 0x2003) {
        if (packet->capabilities & flags & 0x2003) {
            return FUN_004107d0(packet, object, p3);
        }
        return 1;
    }
    GameObjectSetCanUse(owner, 0, 6, 0, 1.0f);
    return 0;
}

extern "C" u32 GAMEPAD_JUMP;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004119d0(void *system, Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    char *zip = UAT(owner, 0x1558, char *);
    if (zip != 0 && UAT(zip, 0x14, Connection00411d90 *) == packet->connection) {
        char *node = UAT(owner, 0x418, char *);
        if (UAT(owner, 0x194, f32) > UAT(node, 0x20, f32)) {
            UAT(UAT(owner, 0x1114, char *), 8, u32) |= GAMEPAD_JUMP;
            SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), 0, 0);
            return 1;
        }
        if (UAT(owner, 0x9c5, u8) == 0x43) {
            packet->movement_destination.x = UAT(zip, 0xc, f32) - UAT(zip, 0, f32);
            packet->movement_destination.y = UAT(owner, 0x60, f32);
            char *zip2 = UAT(owner, 0x1558, char *);
            packet->movement_destination.z = UAT(zip2, 0x10, f32) - UAT(zip2, 8, f32);
            UAT(owner, 0x3a0, f32) = 0.0f;
            return 1;
        }
        UAT(owner, 0x394, f32) = UAT(zip, 0xc, f32);
        UAT(owner, 0x398, f32) = UAT(node, 8, f32);
        UAT(owner, 0x39c, f32) = UAT(zip, 0x10, f32);
        UAT(owner, 0x3a0, f32) = 0.0f;
        return 1;
    }
    ClearSpecialMove((UnkAIResetView *)owner);
    return 0;
}

void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_00411af0(void *system, Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    char *zip = UAT(owner, 0x1558, char *);
    if (zip != 0 && UAT(zip, 0x14, Connection00411d90 *) == packet->connection) {
        if (UAT(owner, 0x9c5, u8) == 0x43) {
            packet->movement_destination.x = UAT(zip, 0xc, f32) + UAT(zip, 0, f32);
            packet->movement_destination.y = UAT(owner, 0x60, f32);
            char *zip2 = UAT(owner, 0x1558, char *);
            packet->movement_destination.z = UAT(zip2, 0x10, f32) + UAT(zip2, 8, f32);
            packet->movement_stopping_distance = 0.0f;
            return 1;
        }
        u8 b = UAT(owner, 0x24d, u8);
        if (b != 0 && UAT(owner, 0x60, f32) < UAT(UAT(owner, 0x1538, char *), 0x18, f32)) {
            goto reset;
        }
        if (UAT(owner, 0x24d, u8) != 0) {
            UAT(owner, 0x394, nuvec_s) = *(nuvec_s *)(UAT(owner, 0x418, char *) + 4);
            UAT(owner, 0x3a0, f32) = 0.0f;
            return 1;
        }
        char *node = UAT(owner, 0x418, char *);
        UAT(owner, 0x394, f32) = UAT(zip, 0xc, f32);
        UAT(owner, 0x398, f32) = UAT(node, 8, f32);
        UAT(owner, 0x39c, f32) = UAT(zip, 0x10, f32);
        UAT(owner, 0x3a0, f32) = 0.0f;
        return 1;
    }
reset:
    ClearSpecialMove((UnkAIResetView *)owner);
    return 0;
}

// from lb1 legogame/unk_004117f0.cpp
i32 Unk_00411c30(void) {
    return 0;
}

i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
extern "C" u32 GAMEPAD_SPECIAL;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_00411c40(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    PathNode00411d90 *source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
    PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
    if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) == 0) {
        object->flags |= 0x2000;
        if (UAT(owner, 0x9c5, u8) != 0x46 && UAT(owner, 0x9c5, u8) != 0x6b && UAT(owner, 0x9c5, u8) != 0x6c) {
            packet->movement_destination = source->position;
            packet->movement_stopping_distance = 0.0f;
            if (UAT(owner, 0x1534, f32) <= 0.0f) {
                GameObjectSetCanUse((GameObject_s *)owner, 0, 1, 0x32, 0.0f);
                UAT(UAT(owner, 0x1114, char *), 4, u32) |= GAMEPAD_SPECIAL;
                UAT(UAT(owner, 0x1114, char *), 8, u32) |= GAMEPAD_SPECIAL;
            }
            return 0;
        }
        GameObjectSetCanUse((GameObject_s *)owner, UAT(owner, 0x9a8, void *), 1, 0x32, 0.0f);
        SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 8);
        UAT(owner, 0x1534, f32) = 1.0f;
        return 1;
    } else {
        return 1;
    }
}

i32 NuSpecialExistsFn(nuhspecial_s *special);
extern u32 g_unk00933130;
void UnkAIReset(UnkAIResetView *o);
extern u32 g_unk00933128;
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c);
struct TechnoView_005adb00;
i32 FUN_005adb00(TechnoView_005adb00 *t);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_00411db0(void *self, void *unused, void *p3) {
    char *go = UAT(p3, 0, char *);
    char *n = UAT(UAT(go, 0x3ec, char *), (UAT(go, 0x3f0, u8) == 0) + 0x10, u8) * 0x5c + UAT(UAT(go, 0x3e8, char *), 0x7c, char *);
    i8 t = UAT(go, 0x9c5, i8);
    char *tg;
    char *p;
    char *c;
    f32 d1;
    f32 d2;
    if (t == 0x46 || t == 0x6b || t == 0x6c) {
        GameObjectSetCanUse((GameObject_s *)go, UAT(go, 0x9a8, void *), 1, 0x32, 0.0f);
        if (NuSpecialExistsFn((nuhspecial_s *)(UAT(go, 0x9a8, char *) + 0x17c)) != 0) {
            p = UAT(go, 0x1538, char *);
            c = go + 0x80;
            if (NuFabs(UAT(p, 8, f32) - UAT(n, 8, f32)) > UAT(p, 0x14, f32) + UAT(n, 0x14, f32)) {
                d1 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
                d2 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(n + 4), 0);
            } else {
                d1 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
                d2 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(n + 4), 0);
            }
            if (d1 > UAT(UAT(go, 0x1538, char *), 0x14, f32) + 0.5 && d2 > UAT(n, 0x14, f32) + 0.5) {
                UAT(go, 0x152b, u8) = 1;
                UAT(UAT(go, 0x1114, char *), 4, u32) |= g_unk00933130;
                UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                UAT(go, 0x3a0, f32) = 0.0f;
                return 1;
            }
            if (UAT(go, 0x152b, u8) == 0) {
                if (UAT(go, 0x1534, f32) < 0.0f) {
                    UnkAIReset((UnkAIResetView *)go);
                    return 0;
                }
                UAT(UAT(go, 0x1114, char *), 4, u32) |= g_unk00933130;
                UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                UAT(go, 0x3a0, f32) = 0.0f;
                return 1;
            } else {
                UAT(go, 0x394, nuvec_s) = UAT(UAT(go, 0x418, char *), 4, nuvec_s);
                UAT(go, 0x3a0, f32) = 0.0f;
                UAT(UAT(go, 0x1114, char *), 8, u32) |= g_unk00933128;
                UnkAISet((UnkAIResetView *)go, UAT(go, 0x418, u32), 0, 0);
                UAT(go, 0x152b, u8) = 0;
                return 1;
            }
        } else {
            tg = UAT(go, 0x418, char *);
            if (UAT(tg, 8, f32) > UAT(UAT(go, 0x1538, char *), 8, f32)) {
                if (FUN_005adb00((TechnoView_005adb00 *)go) != 0) {
                    UAT(go, 0x394, nuvec_s) = UAT(UAT(go, 0x418, char *), 4, nuvec_s);
                    UAT(go, 0x3a0, f32) = 0.0f;
                    UAT(UAT(go, 0x1114, char *), 8, u32) |= g_unk00933128;
                    UnkAISet((UnkAIResetView *)go, UAT(go, 0x418, u32), 0, 0);
                    return 1;
                } else {
                    UAT(UAT(go, 0x1114, char *), 4, u32) |= g_unk00933130;
                    UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                    UAT(go, 0x3a0, f32) = 0.0f;
                    return 1;
                }
            } else if ((UAT(go, 0x128c, u32) & 0x200) != 0) {
                UAT(go, 0x394, nuvec_s) = UAT(UAT(go, 0x418, char *), 4, nuvec_s);
                UAT(go, 0x3a0, f32) = 0.0f;
                UAT(UAT(go, 0x1114, char *), 8, u32) |= g_unk00933128;
                UnkAISet((UnkAIResetView *)go, UAT(go, 0x418, u32), 0, 0);
                return 1;
            } else {
                UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                UAT(go, 0x3a0, f32) = 0.0f;
                return 1;
            }
        }
    }
    UnkAIReset((UnkAIResetView *)go);
    return 0;
}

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
