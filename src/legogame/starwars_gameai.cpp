// legogame/starwars_gameai.cpp: ported from saga-pc.
#include <new>
#include "legoapi/core/input/gamepads.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 FUN_00410330(AISYS *, AIPACKET *, APIOBJECT *);
extern "C" i32 StarWars_MidSpecialMove_StartJump(AISYS *system, AIPACKET *packet, APIOBJECT *object);
extern "C" i32 Batman_MidSpecialMove_SpecialUse(AISYS *, AIPACKET *, APIOBJECT *);
i32 FUN_004115d0(void *, void *, struct Object004115d0 *);
i32 FUN_004116d0(void *, void *, struct Object00412f80 *);
i32 FUN_004119d0(void *, struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_00411af0(void *, struct Packet00411d90 *, struct Object00412f80 *);
i32 Unk_00411c30(void);
i32 FUN_00411db0(void *, void *, void *);

AI_MID_SPECIAL_MOVE g_unk00905a80[10] = {FUN_00410330,
                                         StarWars_MidSpecialMove_StartJump,
                                         Batman_MidSpecialMove_SpecialUse,
                                         (AI_MID_SPECIAL_MOVE)FUN_004115d0,
                                         (AI_MID_SPECIAL_MOVE)FUN_004116d0,
                                         (AI_MID_SPECIAL_MOVE)FUN_004119d0,
                                         (AI_MID_SPECIAL_MOVE)FUN_00411af0,
                                         (AI_MID_SPECIAL_MOVE)Unk_00411c30,
                                         (AI_MID_SPECIAL_MOVE)FUN_00411db0};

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

extern f32 FRAMETIME;

// from lb1 batman/unk_004117f0.cpp
i32 Batman_MidSpecialMove(AISYS *system, AIPACKET *packet, APIOBJECT *object) {
    GAMEOBJECT *owner = object->owner;
    owner->special_move_timer -= FRAMETIME;
    if (owner->ai_packet.special_move_node != 0) {
        if (owner->helper_type != 4 &&
            FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)owner->ai_packet.special_move_node, 0, 0) != 0) {
            ClearSpecialMove(owner);
        } else {
            AI_MID_SPECIAL_MOVE function = g_unk00905a80[(i8)owner->helper_type];
            if (function != 0) {
                return function(system, packet, object);
            }
        }
    }
    return 0;
}

typedef struct PREPARE_SPECIAL_MOVE {
    u32 capabilities;
    i32 (*prepare)(AIPACKET *packet, APIOBJECT *object, i32 checks);
} PREPARE_SPECIAL_MOVE;

i32 FUN_004107d0(void *, void *, void *);
i32 FUN_00411c40(struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_004111c0(struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_004114b0(struct Packetlb1x00411d90 *, struct Objectlb1x00412f80 *);
i32 FUN_00411630(struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_004117b0(struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_00411940(struct Packet00411d90 *, struct Object00412f80 *, void *);

PREPARE_SPECIAL_MOVE g_unk00905aa8[13] = {
    {4, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004107d0},         {35, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004107d0},
    {8, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_00411c40},         {0x20000000, StarWars_PrepareObstacle},
    {16, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004111c0},        {64, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004124c0},
    {4096, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004114b0},      {0x8000, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004126e0},
    {0xc0000, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_00411630},   {0x300000, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_004117b0},
    {0x1000000, (i32(*)(AIPACKET *, APIOBJECT *, i32))FUN_00411940}, {0}};
extern "C" void Torpedo_InitBolt(bolt_s *);
extern "C" void Torpedo_UpdateBolt(bolt_s *);
void Torpedo_EndBolt(struct bolt_s *);
extern "C" void Torpedo_InitRicochet(bolt_s *, nuvec_s *);
extern "C" float Torpedo_Scale(bolt_s *);
void FUN_00413300(char *);
void FUN_00413530(u8 *);

BOLTTYPE_s GlobalBoltType[49] = {
    {"red",
     4.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{55, -1, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"green",
     4.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{55, -1, -1}, -1, 2, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"blue",
     4.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{55, -1, -1}, -1, 3, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"trainingremote",
     4.0f,
     0.5f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     0x800000},
    {"blasterbolt_red",
     8.0f,
     1.0f,
     0.0f,
     0.125f,
     3.0f,
     0.1f,
     {{{135, 136, -1}, 1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     256},
    {"spaceship", 40.0f, 0.75f, 0.0f, 0.125f,      8.0f,          0.1f, {{{135, 136, -1}, -1, 92, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,        NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"xwing", 40.0f, 0.75f, 0.0f, 0.125f,      5.0f,          0.1f, {{{155, 156, -1}, -1, 92, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,    NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"falcon", 40.0f, 0.75f, 0.0f, 0.125f,      5.0f,          0.1f, {{{155, 156, -1}, -1, 92, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,     NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"falcon_a", 45.0f, 1.5f, 0.0f, 0.125f,      5.0f,          0.1f,   {{{155, 156, -1}, -1, 92, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,       NULL,  NULL, NULL, {"Blaster"}, {"Blast_Hit"}, 0x20500},
    {"falcon360", 40.0f, 0.75f, 0.0f, 0.125f,      5.0f,          0.1f,  {{{155, 156, -1}, -1, 92, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,        NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 0x4500},
    {"speederbike", 15.0f, 0.75f, 0.0f, 0.125f,      2.5f,          0.1f, {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,          NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 256},
    {"snowspeeder", 30.0f, 0.75f, 0.0f, 0.125f,      5.0f,          0.1f, {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,          NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"tiefighter", 40.0f, 0.75f, 0.0f, 0.125f,      5.0f,          0.1f, {{{157, 158, -1}, -1, 93, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,         NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"tiefighter_d", 60.0f, 1.0f, 0.0f, 0.125f,      5.0f,          0.1f, {{{157, 158, -1}, -1, 93, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,           NULL,  NULL, NULL, {"Blaster"}, {"Blast_Hit"}, 1288},
    {"tiefighter_dog",
     40.0f,
     0.75f,
     0.0f,
     0.125f,
     5.0f,
     0.1f,
     {{{137, 138, -1}, -1, 93, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     1280},
    {"photontorpedo",
     30.0f,
     2.0f,
     -2.5f,
     0.1f,
     3.0f,
     0.4f,
     {{{163, 164, -1}, -1, 71, {-1, -1}, {0}, -1}},
     10,
     -1,
     0,
     0,
     Torpedo_InitBolt,
     Torpedo_UpdateBolt,
     Torpedo_EndBolt,
     Torpedo_InitRicochet,
     Torpedo_Scale,
     {"XWing_Torpedo"},
     {"imp_proton_torp"},
     0x2109b0c},
    {"photontorpedo_s",
     10.0f,
     2.0f,
     -2.5f,
     0.1f,
     3.0f,
     0.4f,
     {{{163, 164, -1}, -1, 72, {-1, -1}, {0}, -1}},
     10,
     -1,
     0,
     0,
     Torpedo_InitBolt,
     Torpedo_UpdateBolt,
     Torpedo_EndBolt,
     Torpedo_InitRicochet,
     Torpedo_Scale,
     {"XWing_Torpedo"},
     {"imp_proton_torp"},
     0x2109b0c},
    {"dd_double", 4.0f, 2.0f, 0.0f, 0.125f,      1.0f,          0.1f,     {{{141, 142, -1}, -1, 1, {-1, -1}, {0}, -1}}, 2, 18, 0, 0, NULL,
     NULL,        NULL, NULL, NULL, {"Blaster"}, {"Blast_Hit"}, 0x4002000},
    {"dd_deflected",
     4.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     0x4002000},
    {"geonosian",
     4.0f,
     2.0f,
     0.0f,
     0.1f,
     1.0f,
     0.1f,
     {{{159, 160, -1}, -1, 2, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"cannon",
     8.0f,
     2.0f,
     0.0f,
     0.125f,
     2.0f,
     0.1f,
     {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"minikitred", 12.0f, 0.75f, 0.0f, 0.125f,      2.0f,          0.1f, {{{155, 156, -1}, -1, 1, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,         NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"minifalcon360",
     12.0f,
     0.75f,
     0.0f,
     0.125f,
     2.0f,
     0.1f,
     {{{155, 156, -1}, -1, 92, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     0x4500},
    {"minikitgreen", 12.0f, 0.75f, 0.0f, 0.125f,      2.0f,          0.1f, {{{157, 158, -1}, -1, 2, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,           NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"atat", 30.0f, 1.0f, 0.0f, 0.125f,      5.0f,          0.1f, {{{135, 136, -1}, -1, 92, {-1, -1}, {0}, -1}}, 2, -1, 0, 0, NULL,
     NULL,   NULL,  NULL, NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"walker", 30.0f, 1.0f, 0.0f, 0.125f,      3.0f,          0.1f, {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,     NULL,  NULL, NULL, {"Blaster"}, {"Blast_Hit"}, 256},
    {"bobafett",
     6.0f,
     1.34f,
     0.0f,
     0.125f,
     2.0f,
     0.1f,
     {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}},
     2,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"ewokpebble",
     4.0f,
     2.0f,
     -6.0f,
     0.06f,
     1.0f,
     0.0f,
     {{{293, -1, -1}, -1, 119, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"imp_impacts"},
     0x401208},
    {"wicketpebble",
     4.0f,
     2.0f,
     -6.0f,
     0.06f,
     1.0f,
     0.0f,
     {{{296, -1, -1}, -1, 119, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"imp_impacts"},
     0x401208},
    {"boulder",
     6.0f,
     1.34f,
     -6.0f,
     0.18f,
     1.0f,
     0.0f,
     {{{292, -1, -1}, -1, 119, {-1, -1}, {0}, -1}},
     3,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"imp_impacts"},
     0x301308},
    {"jedistarfighter",
     40.0f,
     1.85f,
     0.0f,
     0.125f,
     0.75f,
     0.1f,
     {{{359, 360, -1}, -1, 93, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     1280},
    {"jfightergreen",
     40.0f,
     0.75f,
     0.0f,
     0.125f,
     7.0f,
     0.1f,
     {{{137, 138, -1}, -1, 93, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     1280},
    {"naboofighter", 40.0f, 0.75f, 0.0f, 0.125f,      6.0f,          0.1f, {{{137, 138, -1}, -1, 93, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,           NULL,  NULL,  NULL, {"Blaster"}, {"Blast_Hit"}, 1280},
    {"bonrepgunshipa",
     30.0f,
     0.75f,
     0.0f,
     1.0f,
     1.0f,
     0.1f,
     {{{166, 167, -1}, -1, 143, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     0x8000500},
    {"bonrepgunshipb",
     45.0f,
     0.5f,
     0.0f,
     1.0f,
     1.0f,
     0.1f,
     {{{166, 167, -1}, -1, 143, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     1280},
    {"bonrepgunshipa",
     30.0f,
     0.75f,
     0.0f,
     1.0f,
     1.0f,
     0.1f,
     {{{166, 167, -1}, -1, 143, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     1280},
    {"bonrepgunshipb",
     45.0f,
     0.5f,
     0.0f,
     1.0f,
     1.0f,
     0.1f,
     {{{166, 167, -1}, -1, 143, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     1280},
    {"spaceship",
     16.0f,
     0.75f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{135, 136, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"herotracer",
     8.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{102, 103, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"villiantracer",
     8.0f,
     2.0f,
     0.0f,
     0.125f,
     2.0f,
     0.1f,
     {{{104, 105, -1}, -1, 1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"}},
    {"freeze", 8.0f, 2.0f, 0.0f, 0.125f,      2.0f,          0.1f,       {{{102, 103, -1}, -1, 1, {-1, -1}, {0}, -1}}, 0, -1, 0, 0, NULL,
     NULL,     NULL, NULL, NULL, {"Blaster"}, {"Blast_Hit"}, 0x100000100},
    {"rocket",
     8.0f,
     2.0f,
     0.0f,
     0.125f,
     2.0f,
     0.1f,
     {{{284, -1, -1}, -1, 119, {-1, -1}, {0}, -1}},
     0,
     -1,
     0,
     0,
     NULL,
     NULL,
     (void (*)(struct bolt_s *))FUN_00413300,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     0x100300},
    {"Water_blob",
     16.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{107, -1, -1}, -1, 1, {-1, -1}, {0}, -1}},
     0,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"Blaster"},
     {"Blast_Hit"},
     0x400000100},
    {"podracesniper",
     50.0f,
     2.0f,
     0.0f,
     0.125f,
     8.0f,
     0.1f,
     {{{135, 136, -1}, -1, 145, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"PodX_TuskenBlast"},
     {"Blast_Hit"}},
    {"podracesniper",
     27.5f,
     2.0f,
     0.0f,
     0.125f,
     4.4f,
     0.1f,
     {{{135, 136, -1}, -1, 145, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"PodX_TuskenBlast"},
     {"Blast_Hit"}},
    {"bullet", 4.0f, 2.0f, 0.0f, 0.125f,      1.0f,          0.1f,      {{{55, -1, -1}, 184, 1, {-1, -1}, {0}, -1}}, 1, -1, 0, 0, NULL,
     NULL,     NULL, NULL, NULL, {"GunShot"}, {"Blast_Hit"}, 0x20000200},
    {"spear",
     3.0f,
     2.0f,
     -3.0f,
     0.15f,
     1.0f,
     0.1f,
     {{{27, -1, -1}, -1, -1, {-1, -1}, {0}, 14}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"wpn_axe_swing"},
     {"wpn_bib_stab"},
     0xc2401000},
    {"arrow",
     3.0f,
     2.0f,
     0.0f,
     0.15f,
     1.0f,
     0.1f,
     {{{124, -1, -1}, -1, -1, {-1, -1}, {0}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     {"wpn_axe_swing"},
     {"wpn_bib_stab"}},
    {"bazooka",
     4.0f,
     2.0f,
     0.0f,
     0.125f,
     1.0f,
     0.1f,
     {{{115, -1, -1}, -1, 148, {146, 147}, {100, 25}, -1}},
     1,
     -1,
     0,
     0,
     NULL,
     NULL,
     (void (*)(struct bolt_s *))FUN_00413530,
     NULL,
     NULL,
     {"GunShot"},
     {"Blast_Hit"},
     0x222000200}};

extern f32 drop_back_in_timer;

// from lb1 batman/unk_004117f0.cpp
i32 Batman_PreparingForSpecialMove(AIPACKET *packet, APIOBJECT *object, i32 checks) {
    GAMEOBJECT *owner = object->owner;
    u32 capabilities;
    PREPARE_SPECIAL_MOVE *entry;

    if (owner->player.character_context == 0x5b) {
        owner->player.pad->buttons_pressed |= GAMEPAD_JUMP;
    }
    if (packet->path_info.connection->traversal_flags[packet->path_info.direction] != 0 &&
        (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x40000000) == 0) {
        capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->capabilities;
        if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x8000) != 0 &&
            (UAT(UAT(owner->character_data, 0x24, char *), 0xf0, u8) & 0x40) == 0 && owner->takeover_target == 0 &&
            owner->player.character_context != 0x3c && (capabilities & 0xffff7fff) == 0) {
            AIScriptSetBaseScriptStateByName(&object->ai->script_processor, "TakeOverJump");
            return 1;
        }
        if (capabilities != 0 && (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x98000000) == 0) {
            for (entry = g_unk00905aa8; entry->prepare != 0; ++entry) {
                if ((entry->capabilities & capabilities) != 0) {
                    if (entry->prepare(packet, object, checks) != 0) {
                        return 1;
                    }
                    break;
                }
            }
        } else {
            packet->movement_destination = object->position;
            packet->movement_stopping_distance = 0.0f;
            ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
            return 1;
        }
    }
    if ((packet->flags & 0x20000000) != 0 && (owner->player.tag_flags & 2) == 0 && drop_back_in_timer > 0.0f &&
        (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0xd8000000) == 0) {
        FUN_00447e80((GameObject_s *)owner,
                     (TeleportNodeView *)&packet->path_info.path
                         ->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]],
                     0, 0);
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

void SetUnk00ad78b0(i32 v);
void SetUnk00ad78b4(i32 v);
void FUN_00412de0(WORLDINFO *world);
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;
extern u32 g_aiMask;
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 g_unk00aab1dc;
extern u32 g_unk00aab1e4;
extern u32 g_unk00aab1e8;
extern u32 g_unk00aab214;
extern "C" void (*AIPathCnxHelperSysInitFn)(WORLDINFO *world);

// from saga-pc legogame/batarang.cpp
extern "C" void Batman_GameAISysInit(void) {
    g_aiMask = 0x4000;
    g_unk00aab1e4 = 0x400000;
    LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x100000;
    LEGO_AIPATHCNX_VARIANT_FLAG1 = 0x200000;
    g_unk00aab1e8 = 1;
    LEGO_AIPATHCNX_FORGOODIES = 0x80;
    LEGO_AIPATHCNX_FORBADDIES = 0x100;
    LEGO_AIPATHCNX_BIGJUMP = 0x1000;
    LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
    LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
    LEGO_AIPATHCNX_JUMP_NOW = 0x400;
    LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x800;
    g_unk00aab1dc = 0x1000000;
    g_unk00aab214 = 8;
    SetUnk00ad78b0((i32)Batman_PreparingForSpecialMove);
    SetUnk00ad78b4((i32)Batman_MidSpecialMove);
    AIPathCnxHelperSysInitFn = FUN_00412de0;
}

i32 BoltType_FindIDByName(const char *name, WORLDINFO *world);
struct Unk5f1330Obj;
struct Unk5f1330Mid;
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *object);
extern i16 g_unk00908770;
extern i16 g_unk00908774;
extern i16 g_unk00908778;
extern i16 g_unk0090877c;
extern i16 g_unk00908784;
extern i16 g_unk009089e4;
extern i16 g_unk00908a08;
extern i16 g_unk00908a78;
extern i16 g_unk00908a9c;
extern i16 id_UBOATCANNON;

i32 FUN_00413190(GAMEOBJECT *object, i32 bolt_type) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    if (object == 0) {
        return bolt_type;
    }
    Unk5f1330Mid *item = PlayerItems_CurrentItem((Unk5f1330Obj *)object);
    if (item != 0) {
        i8 type = UAT(UAT(item, 8, char *), 0xef, i8);
        if (type != -1) {
            return type;
        }
    }
    i32 id = object->id;
    if (id == g_unk00908a08) {
        return 0x2e;
    }
    if (id == id_UBOATCANNON || id == g_unk00908a78) {
        return 0x30;
    }
    if (id == g_unk009089e4) {
        bolt_type = 0x2d;
        if (UAT(WORLD->level_objects, GlobalBoltType[45].object_ids[0] * 0x10 + 0xe, u8) == 0) {
            bolt_type = 0;
        }
        return bolt_type;
    }
    if (id == g_unk00908778) {
        return 0x27;
    }
    if (id == g_unk00908774) {
        return 0x29;
    }
    if (id == g_unk00908770) {
        return 0x26;
    }
    if (id == g_unk0090877c || id == g_unk00908784) {
        return 0x28;
    }
    if (id == g_unk00908a9c) {
        return BoltType_FindIDByName("Water_Blob", WORLD);
    }
    return bolt_type;
}

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
extern "C" i32 RotDiff(u16 current, u16 target);
struct Unk5c58f0Table;

struct Unk5e2220Entry {
    i32 id;
    i32 targets[2];
    u8 b0c;
    u8 b0d;
    u8 mode;
    u8 pad0f[5];
};

Unk5e2220Entry *FUN_005c5850(Unk5c58f0Table *t, i32 id, u8 b, i32 c, u8 d);

// from lb1 batman/unk_004117f0.cpp
void FUN_00412de0(WORLDINFO *world) {
    if (world != 0 && world->ai_sys != 0 && world->ai_sys->path_sys != 0) {
        for (i32 i = 0; i < world->ai_sys->path_sys->path_count; i++) {
            AIPATH *path = world->ai_sys->path_sys->paths[i];
            if (path != 0) {
                AIPATHCNX *connection = path->connections;
                for (i32 k = 0; k < path->connection_count; k++, connection++) {
                    for (u16 j = 0; j < 2; j++) {
                        if ((connection->traversal_flags[j] & 0x1000000) != 0) {
                            if ((connection->traversal_flags[j == 0] & 0x1000000) != 0) {
                                j = 0xff;
                            }
                            i32 mode = 0;
                            AIPATHNODE *first = &path->nodes[connection->node_indices[0]];
                            AIPATHNODE *second = &path->nodes[connection->node_indices[1]];
                            NUVEC position;
                            i32 angle;
                            position.x = (second->position.x + first->position.x) * 0.5;
                            position.y = (second->position.y + first->position.y) * 0.5;
                            position.z = (second->position.z + first->position.z) * 0.5;
                            if (Ledge_AttachPoint(0, world, &position.x, 0, 0, &angle, 0, 0, 0) != 0 &&
                                RotDiff((u16)connection->rotation, angle) < 0) {
                                mode = 1;
                            }
                            position = first->position;
                            i32 first_ledge = Ledge_AttachPoint(0, world, &position.x, 0, 0, &angle, 0, 0, 0);
                            position = second->position;
                            i32 second_ledge = Ledge_AttachPoint(0, world, &position.x, 0, 0, &angle, 0, 0, 0);
                            Unk5e2220Entry *helper = FUN_005c5850(UAT(world, 0x4750, Unk5c58f0Table *), (i32)connection, j, first_ledge, 2);
                            if (helper != 0) {
                                helper->mode = mode;
                                helper->targets[1] = second_ledge;
                            }
                        }
                    }
                }
            }
        }
    }
}

i32 NuStrICmp(const char *a, const char *b);

// from lb1 gameapi/unk_00671b00.cpp
i32 FUN_00412c50(char *name) {
    if (NuStrICmp(name, "JUMP") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "COMBATROLL") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "BATGLIDE") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "GRAPPLE") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "USEHATCH") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "HOVERTUBE") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "FORGOODIES") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "FORBADDIES") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "OBSTACLE") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "JUMP_NOW") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "DONT_JUMP_NOW") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "LEDGEMOVE") == 0) {
        return 0x1000000;
    }
    return 0;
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

struct CHEAT_s { // size 0xc
    u8 pad0[0xc];
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[54];

// from lb1 batman/unk_00415b90.cpp
void FUN_00413530(u8 *part) {
    u8 *owner = *(u8 **)(part + 4);
    i32 flags = 0x200;
    if (owner != NULL && (owner[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009099e8[24])) {
        flags = 0x1200;
    }
    u8 *explosion = (u8 *)Detonate((nuvec_s *)(part + 0x88), flags, 0.75f);
    if (explosion != NULL) {
        u8 *who = *(u8 **)(part + 4);
        if (who != NULL) {
            u8 slot = who[0x24c];
            if (slot == 0 || slot == 1) {
                explosion[0x33] = slot;
            }
        }
    }
}

// from lb1 legogame/unk_00415b90.cpp
f32 Unk_004135c0(f32 x) {
    return (f32)ceil((f64)x);
}

// from lb1 legogame/unk_00415b90.cpp
f32 Unk_004135f0(f32 x) {
    return (f32)ceil((f64)x);
}
