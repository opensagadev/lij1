// legogame/starwars_gameai.cpp: ported from saga-pc.
#include <new>
#include "legoapi/core/input/gamepads.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 StarWars_MidSpecialMove_StartJump(AISYS *system, AIPACKET *packet, APIOBJECT *object) {
    GAMEOBJECT *owner = object->owner;
    if (owner->player.character_context == CHARACTER_CONTEXT_JUMP) {
        SetSpecialMove(owner, owner->ai_packet.special_move_node, NULL, 0);
        owner->ai_packet.movement_destination = owner->ai_packet.special_move_node->position;
        owner->ai_packet.movement_stopping_distance = 0.0f;
    } else {
        owner->player.pad->buttons_pressed |= GAMEPAD_JUMP;
        ((GAMEOBJECT *)object)->ai_collision_priority |= 0x4000;
    }
    return 1;
}

i32 StarWars_PrepareObstacle(AIPACKET *packet, APIOBJECT *object, i32 checks_unused) {
    i32 far_index;
    AIPATHNODE *near_node;
    AIPATHNODE *far_node;
    NUVEC offset;
    f32 radius;
    f32 distance;
    AIPATHCNX *destination;
    AIPATHCNX *current;
    f32 edge;
    i32 reset;

    if (packet->path_info.distance > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];

    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        destination = packet->fallback_path_info.connection;
        current = packet->path_info.connection;
        reset = 0;
        if (destination == current) {
            edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.distance < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.distance > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_connection_state = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_connection_state) {
                case 0:
                    if (current->open == 0) {
                        packet->path_connection_state = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove(object->owner, far_node, NULL, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_connection_state = 0;
    }
    ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
    return 1;
}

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
    u8 gap0[0x418 - 0x0];
    char *node;
    u8 gap41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 gap964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

struct GameObject_s {
    struct GameObject_s *objptr;
    struct AIPACKET_s *p4;
    u8 pad8[0x54 - 0x8];
    struct CHARACTERDATA *p54;
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s v98;
    u8 pada4[0x1dc - 0xa4];
    f32 radius; // 0x1dc
    u8 pad1e0[0x25e - 0x1e0];
    u16 collision_priority;
    u8 pad260[0x290 - 0x260];
    u32 u290;
    u8 pad294[0x360 - 0x294];
    struct GameObject_s *ai_owner;

    union {
        struct {
            u8 pad364[0x3f0 - 0x364];
            u8 path_direction;
            u8 pad3f1[0x418 - 0x3f1];
        };

        struct {
            u8 pad364_3e8[0x84];
            AIPATHINFO path_info;
        };
    };
    struct AIPATHNODE_s *path_target;
    u8 pad41c[0x9c5 - 0x41c];
    char character_context;
    u8 pad9c6[0x9d5 - 0x9c6];
    u8 tag_flags;
    u8 pad9d6[0x1324 - 0x9d6];
    struct GameObject_s *takeover_target;
    u8 pad1328[0x152a - 0x1328];
    u8 b152a;
    u8 pad152b[0x1530 - 0x152b];
    struct AIPATHCNXHELPER_s *path_helper;
    f32 f1534;
    u8 pad1538[0x15b0 - 0x1538];
};
struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
struct Unk5e5a20Obj;
int FUN_005c81f0(Unk5e5a20Obj *o);
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct UnkAIResetView;

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004124c0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    Connection00411d90 *connection = packet->connection;
    i32 from = connection->node_indices[packet->direction];
    i32 to = connection->node_indices[packet->direction == 0];
    PathNode00411d90 *target = &packet->path->nodes[to];
    packet->movement_destination = packet->path->nodes[from].position;
    packet->movement_stopping_distance = 0.0f;
    if ((connection->traversal_flags[packet->direction] & 0x200) == 0 && (packet->path->inside_node_bits[to / 8] & (1 << (to % 8))) != 0) {
        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)target, 0, 0) != 0) {
            return 1;
        }
        packet->path_connection_state = 0;
    } else {
        if (packet->path_connection_state != 0 && FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)target, 0, 0) != 0) {
            return 1;
        }
        switch (packet->path_connection_state) {
            case 0:
                if (FUN_005c81f0((Unk5e5a20Obj *)owner) == 0) {
                    break;
                }
                packet->path_connection_state = 1;
            case 1:
                if (FUN_005c81f0((Unk5e5a20Obj *)owner) != 0 &&
                    !(UAT(owner, 0x17c, f32) > UAT(UAT(owner, 0x9a8, char *), 0x34, f32) && UAT(owner, 0x6c, f32) > 0.0f)) {
                    break;
                }
                packet->path_connection_state = 2;
            case 2:
                packet->path_connection_state = 0;
                ((void (*)(UnkAIResetView *o, u32 a, u32 b, u8 c))SetSpecialMove)((UnkAIResetView *)owner, (u32)target, 0, 0);
                packet->movement_destination = target->position;
                packet->movement_stopping_distance = 0.0f;
                break;
        }
    }
    object->flags |= 0x2000;
    return 1;
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004126e0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(UAT(UAT(owner, 0x54, char *), 0x24, char *), 0xf0, u8) & 0x40) {
        GameObject_s *participant = UAT(owner, 0x1140, GameObject_s *);
        if (participant != 0) {
            PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
            ReleaseTakeOver(participant, 1);
            StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
            ((void (*)(UnkAIResetView *o, u32 a, u32 b, u8 c))SetSpecialMove)((UnkAIResetView *)participant, (u32)destination, 0, 3);
        }
        return 1;
    }
    return 0;
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern i16 g_unk009349ec;

// from lb1 legogame/unk_004117f0.cpp
void BuildObjectStateFlags(void *obj) {
    void *s = UAT(obj, 0x54, void *);
    void *d = UAT(obj, 0x50, void *);
    UAT(obj, 0x48c, u32) = UAT(s, 0x40, u32) | 0x20000040;
    if (UAT(UAT(d, 0xc, void *), 0x220, i32) != 0 && UAT(UAT(d, 0xc, void *), 0x224, i32) != 0) {
        if (UAT(UAT(s, 0x24, void *), 0xf0, u32) & 0x80000) {
            UAT(obj, 0x48c, u32) |= 0x40000;
        } else {
            UAT(obj, 0x48c, u32) |= 0x80000;
        }
    }
    void *c = UAT(d, 0xc, void *);
    if (UAT(c, 0x228, i32) != 0 && UAT(c, 0x22c, i32) != 0 && UAT(c, 0x230, i32) != 0) {
        UAT(obj, 0x48c, u32) |= 0x400000;
    }
    if (UAT(UAT(d, 0xc, void *), 0x338, i32) != 0) {
        UAT(obj, 0x48c, u32) |= 0x100000;
    }
    if (UAT(UAT(d, 0xc, void *), 0x18, i32) != 0) {
        UAT(obj, 0x48c, u32) |= 1;
    }
    if (UAT(UAT(s, 0x24, void *), 0xf0, u32) & 0x400000) {
        UAT(obj, 0x48c, u32) |= 0x20;
    }
    if (UAT(UAT(s, 0x24, void *), 0xf0, u32) & 0x40000000) {
        UAT(obj, 0x48c, u32) |= 2;
    }
    void *p = UAT(obj, 0x112c, void *);
    if (p != 0) {
        UAT(obj, 0x48c, u32) |= UAT(p, 0x3c, u32);
    }
    if (UAT(UAT(s, 0x24, void *), 0xf8, u32) & 0x100) {
        UAT(obj, 0x48c, u32) |= 4;
    }
    u32 f = UAT(obj, 0x1f8, u32);
    if (f & 1) {
        UAT(obj, 0x48c, u32) |= 0x100;
    } else if (!(f & 4)) {
        UAT(obj, 0x48c, u32) |= 0x80;
    }
    UAT(obj, 0x48c, u32) |= 0x1000;
    if (UAT(s, 4, u32) & 0x40000) {
        u32 g = UAT(obj, 0x48c, u32);
        g |= 0x10;
        UAT(obj, 0x48c, u32) = g;
    }
    if (UAT(s, 4, u32) & 0x100000) {
        UAT(obj, 0x48c, u32) |= 8;
    }
    if (UAT(s, 4, u32) & 0x2000) {
        UAT(obj, 0x48c, u32) |= 0x10000;
    }
    if ((UAT(s, 4, u8) & 0x88) != 0 || (UAT(UAT(s, 0x24, void *), 0xf0, u8) & 0x40) != 0) {
        UAT(obj, 0x48c, u32) |= 0x8000;
    }
    if (UAT(obj, 0x24c, u8) != 0xff) {
        UAT(obj, 0x48c, u32) |= 0x20000;
    }
    if (UAT(UAT(s, 0x24, void *), 0xf0, u32) & 0x4000000) {
        UAT(obj, 0x48c, u32) |= 0x800000;
    }
    u16 idx = g_unk009349ec;
    if ((i16)idx != -1 && UAT(UAT(d, 0xc, void *), (short)idx * 4, i32) != 0) {
        UAT(obj, 0x48c, u32) |= 0x1000000;
    }
}

extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

struct Unk415c20Set {
    u8 pad0[0x2d0 - 0x0];
    i32 effect;
};

struct Unk415c20Debris {
    char pad0[8];
    Unk415c20Set *set; // 0x8
};

struct Unk415d00World {
    char pad0[0x138];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
};

// from lb1 legogame/unk_00415b90.cpp
void FUN_00413300(char *part) {
    AddVariableShotDebrisEffect(((Unk415c20Debris *)((Unk415d00World *)WORLD)->debris)->set->effect, (nuvec_s *)((NUVEC *)(part + 0x88)), 2,
                                0, 0);
}

struct APIDEBRISSYS_s {
    u8 pad0[0xc - 0x0];
};

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
i32 qrand(void);
void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, nuvec_s *source);
extern GAMECAMERA *GameCam;
void GameCam_NewShake(GAMECAMERA *camera, f32 amount, f32 duration, f32 speed);
void PlaySfx(char *name, nuvec_s *position);

EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);

// from lb1 legogame/unk_00415b90.cpp
EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius) {
    AddGameDebris((APIDEBRISSYS_s *)((Unk415d00World *)WORLD)->debris, 0x4b, position);
    AddGameDebris((APIDEBRISSYS_s *)((Unk415d00World *)WORLD)->debris, 0x4c, position);
    AddGameDebris((APIDEBRISSYS_s *)((Unk415d00World *)WORLD)->debris, 0x4d, position);
    AddPartDebris((partdebrissys_s *)((Unk415d00World *)WORLD)->part_debris, 2, position);
    NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
    GameAudio_PlaySfx(0x71, position, 0, 0);
    f32 strength = 0.5f;
    if (flags & 0x1000) {
        radius *= 1.75;
        strength = 0.875f;
        f32 side = qrand() < 0x8000 ? -1.0f : 1.0f;
        GameCam_Judder(GameCam, side + side, 2, position);
        GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
        PlaySfx("exp_thermalDet", position);
    } else {
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    }
    if (radius > 0.0f) {
        return AddExplosion(position, radius, strength, (GameObject_s *)0, -1, (u16)flags | 0x67);
    }
    return (EXPLOSION *)0;
}

// from lb1 legogame/unk_00415b90.cpp
f32 Unk_004135c0(f32 x) {
    return (f32)ceil((f64)x);
}

// from lb1 legogame/unk_00415b90.cpp
f32 Unk_004135f0(f32 x) {
    return (f32)ceil((f64)x);
}
