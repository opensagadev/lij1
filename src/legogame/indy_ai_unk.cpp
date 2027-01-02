// legogame/indy_ai_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/numtl.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

#include "lb1/gameapi/timer_unk.h"
f32 g_unk00914290 = 0.25f;
f32 g_unk009142a4 = 0.1f;
f32 g_unk009142a8 = 1.5f;
f32 g_unk009142ac = -2.0f;
f32 g_unk009142b0 = 0.8f;
f32 g_unk009142b4 = 1.2f;
f32 g_unk009142b8 = 0.25f;
f32 g_unk009142bc = 1.25f;
f32 g_unk009142c0 = 0.5f;
i32 g_unk009142c4 = 1;
f32 g_unk009142c8 = 0.5f;
i32 g_unk009142cc = 1;

i32 FUN_004a0b20(void *, void *, GameObject_s *);
i32 FUN_004a1d30(void *, void *, struct GameObject_s *);
i32 FUN_004a2990(void *, void *, struct GameObject_s *);
i32 FUN_004a10c0(void *, struct Packet00411d90 *, struct GameObject_s *);
i32 FUN_004a1240(void *, struct AIPACKET_s *, struct GameObject_s *);
i32 FUN_004a1790(void *, void *, struct GameObject_s *);
i32 FUN_004a1930(void *, void *, GameObject_s *);
i32 FUN_004a1b80(void *, void *, GameObject_s *);
i32 FUN_004a2e10(void *, void *, struct GameObject_s *);
i32 FUN_004a27b0(struct AISYS_s *, struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_004a2f40(void *, struct Packet00411d90 *, struct Object00412f80 *);

i32 (*g_unk009142d0[11])(void *, void *, GameObject_s *) = {FUN_004a0b20,
                                                            FUN_004a1d30,
                                                            FUN_004a2990,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a10c0,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a1240,
                                                            FUN_004a1790,
                                                            FUN_004a1930,
                                                            FUN_004a1b80,
                                                            FUN_004a2e10,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a27b0,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a2f40};
f32 g_unk009142fc = 30.0f;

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

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct UnkAIResetView;
struct TeleportNodeView;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
extern "C" void ClearSpecialMove(UnkAIResetView *o);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern u32 g_unk00933128;

extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;

enum HubSwitchMode {};
struct nuvec_s;

#include "lb1/gameapi/fade_unk.h"

#include <stddef.h>

#include "lb1/gameapi/menu_unk.h"

#include "lb1/gameapi/area_unk.h"

extern "C" f32 FRAMETIME;

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/gamelib/listman.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "nu2api/nucore/nuvuvectype.h"

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct GameObject_s;

struct nuhspecial_s;
struct nuhspecial_s;

enum HubFreePlayMenuMode {
    FREEPLAY_MENU_OPENING,
    FREEPLAY_MENU_CHOOSING,
    FREEPLAY_MENU_CANCELLED,
    FREEPLAY_MENU_CONFIRMED,
    FREEPLAY_MENU_STARTING
};

i32 RotDiff(u16 current, u16 target);
extern void (*g_unk009c270c)(WORLDINFO_s *);
extern void (*g_unk009c2710)(WORLDINFO_s *);
extern void (*g_unk009c2714)(WORLDINFO_s *);
i32 RotDiff(u16 current, u16 target);
extern u32 g_unk00933128;
struct AIANTINODE;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/leveldata_unk.h"

struct AIPATHCNX_s {
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    f32 extra_cost;                  // 0x24
};

struct AIPATHNODE_s {
    char *name;                 // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    f32 radius_squared;         // 0x14
    f32 min_height;             // 0x18
    f32 min_height_offset;      // 0x1c
    f32 max_height;             // 0x20
    f32 max_height_offset;      // 0x24
    u8 connection_count;        // 0x28
    u8 flags;                   // 0x29
    u8 has_special;             // 0x2a
    u8 runtime_flags;           // 0x2b
    i16 path_flags;             // 0x2c
    u8 distance_cache_nodes[2]; // 0x2e
    u8 special_route_index;     // 0x30
    u8 pad31[0x34 - 0x31];
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};
struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct AIPATH_s {
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};
struct AIPATHCNXHELPER_s;
struct Ai445Obj;
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v);
struct Ai445Obj;
struct Ai445Entry;
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;

struct AIPATHCNXHELPER_s {
    i32 id;          // 0x00
    i32 targets[2];  // 0x04
    u8 bc;           // 0x0c
    u8 type;         // 0x0d
    u8 mode;         // 0x0e
    u8 padf;         // 0x0f
    f32 jump_off_dy; // 0x10
};

extern i32 g_unk00933c0c;
void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node);
struct AIPATHSYS_s;
struct AICREATURE_s;

struct AIROW_s {
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[0x34 - 0x32];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    }; // 0x34
};

struct AIGROUP_s {
    APIOBJECT_s *leader; // 0x00
    i16 rotation_speed;  // 0x04
    u8 row_count;        // 0x06
    u8 member_count;     // 0x07
    u8 count_across;     // 0x08
    u8 pad9[0xc - 0x9];
    APIOBJECT_s *members[16]; // 0x0c
    i32 member_is_alive;      // 0x4c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    }; // 0x50

    AIROW_s rows[4]; // 0x54
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct AISYS_s {
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    VARIPTR script_buffer;        // 0x10
    VARIPTR script_buffer_end;    // 0x14
    VARIPTR script_buffer_start;  // 0x18
    char *script_names[0x80];     // 0x1c
    AIPATHSYS_s *path_sys;        // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    NULISTHDR scripts;            // 0x228
    i32 locator_count;            // 0x230
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
    i32 area_count;               // 0x240
    AIAREA_s *areas;              // 0x244
    AIGROUP_s groups[16];         // 0x248
    i32 antinode_count;           // 0x1688
    AIANTINODE *antinodes;        // 0x168c
    u8 pad1690[0x1692 - 0x1690];
    u8 flags1692; // 0x1692
    u8 pad1693[0x1698 - 0x1693];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    nugscn_s *scene;       // 0x16a0
};
struct TERRAIN_SET;
extern struct TERRAIN_SET *CurTerr;
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern i32 g_unk00933c18;

struct Flags004a0b20 {
    u32 low : 14;
    u32 jump_pending : 1;
    u32 high : 17;
};

struct Packet00411d90;
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);
extern "C" nuvec_s v000;
extern "C" nuvec_s plr_lastpos;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

i32 FUN_004a08e0(GameObject_s *o) {
    char *object = (char *)o;
    i32 ready = 0;
    nuvec_s *pos;
    if (UAT(object, 0x418, char *) != 0) {
        if (UAT(object, 0x152a, i8) == 10) {
            pos = (nuvec_s *)(UAT(object, 0x418, char *) + 4);
            ready = 1;
        }
    } else {
        if (UAT(object, 4, Packet00411d90 *)->connection->traversal_flags[UAT(object, 4, Packet00411d90 *)->direction] &
            UAT(object, 4, Packet00411d90 *)->capabilities & 0x800) {
            Packet00411d90 *packet = UAT(object, 4, Packet00411d90 *);
            pos = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]].position;
            ready = 1;
        }
    }
    if (!ready) {
        return 0;
    }
    UAT(UAT(object, 0x360, char *), 0x5c, nuvec_s) = *pos;
    UAT(object, 0x98, nuvec_s) = UAT(UAT(object, 0x360, char *), 0x5c, nuvec_s);
    UAT(object, 0x80, nuvec_s) = UAT(UAT(object, 0x360, char *), 0x5c, nuvec_s);
    plr_lastpos = UAT(object, 0x80, nuvec_s);
    UAT(object, 0x8c, nuvec_s) = UAT(object, 0x80, nuvec_s);
    UAT(object, 0x68, nuvec_s) = v000;
    if (UAT(object, 0x1530, char *) != 0) {
        GameObjectSetCanUse(o, UAT(UAT(object, 0x1530, char *), 4 + (UAT(object, 0x3f0, u8) == 0) * 4, void *), 6, 0, 1.0f);
    }
    nuvec_s start = UAT(object, 0x80, nuvec_s);
    i32 angle;
    i32 hit = Ledge_AttachPoint(object, WORLD, &start.x, 0, 0, &angle, 0, 0, 0);
    if (hit != 0) {
        Ledge_AttachTo((struct Unk5e1230Obj *)object, hit, &start, angle);
    }
    return 1;
}

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a0b20(void *system, void *arg, GameObject_s *object) {
    AIPACKET_s *packet = (AIPACKET_s *)arg;
    GameObject_s *go = object->objptr;
    u32 capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    AIPATHNODE_s *source = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
    nuvec_s *look = &go->v153c;
    NuVecSub(look, &destination->position, &source->position);
    NuVecNorm(look, look);
    NuVecAdd(look, look, &destination->position);
    packet->look_target = look;
    if (capabilities & 0x800) {
        if (((AIPATHCNXHELPER_s *)go->u15d0) != 0) {
            if (FUN_005c5990((Ai445Obj *)go, 2) == 0) {
                go->u15d0 = 0;
            }
        }
        if (((AIPATHCNXHELPER_s *)go->u15d0) == 0) {
            go->u15d0 = (u32)(AIPATHCNXHELPER_s *)FUN_005c58f0((Unk5e2220Table *)WORLD->ai_path_cnx_helper_sys, (Ai445Obj *)go,
                                                               UAT(go, 0x3ec, i32), go->path_direction, 2, 0);
        }
        if (((AIPATHCNXHELPER_s *)go->u15d0) != 0) {
            GameObjectSetCanUse(go, (void *)((AIPATHCNXHELPER_s *)go->u15d0)->targets[packet->path_info.direction == 0], 6, 0, 1.0f);
        } else {
            GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
        }
        if (go->b9db == g_unk00933c0c) {
            ClearSpecialMove((UnkAIResetView *)go);
            return 0;
        }
    } else if (capabilities & 0x1000) {
        if (go->b9db == g_unk00933c18) {
            ClearSpecialMove((UnkAIResetView *)go);
            return 0;
        }
    } else {
        i8 context = go->b9db;
        if (context != 0x5b && context != 0x55) {
            GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
        } else {
            ((GAMEPAD_s *)go->p112c)->buttons_pressed |= g_unk00933128;
        }
    }
    AIPATHNODE_s *node = ((AIPATHNODE_s *)go->u418);
    i32 skip_inside;
    if (node->has_special != 0 && (node->runtime_flags & 2) != 0) {
        AIPATH_s *path = go->path;
        skip_inside = 1;
        if (path != 0) {
            i32 index = node - path->nodes;
            if ((path->updated_node_bits[index / 8] & (1 << (index % 8))) == 0) {
                AIPathNodeUpdatePos((AISYS_s *)system, path, node);
            }
        }
        if (go->b24d != 0 && go->supporting_platform_id != -1 && CurTerr != 0 &&
            NuSpecialGetInstanceix(&((AIPATHNODE_s *)go->u418)->special_handle) ==
                UAT(UAT(CurTerr, 0x68, char *), go->supporting_platform_id * 0x6c + 0x4a, i16)) {
            skip_inside = 0;
        }
    } else {
        skip_inside = 0;
    }
    if (object->respawn_timer > 2.0f ||
        (skip_inside == 0 && go->s3b4 == ((AIPATHNODE_s *)go->u418) - go->path->nodes && (capabilities & 0x800) == 0)) {
        ClearSpecialMove((UnkAIResetView *)go);
    } else if (go->b9db != 0 && go->b9db != 0x5b && go->b9db != 0x55 && go->b9db != 0x4e &&
               (go->position.y < ((AIPATHNODE_s *)go->u418)->min_height ||
                (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80000000) != 0 || go->f15d4 < -5.0f)) {
        ClearSpecialMove((UnkAIResetView *)go);
    }
    if (((AIPATHNODE_s *)go->u418) == 0) {
        return 0;
    }
    if (((Flags004a0b20 *)&go->flags140c)->jump_pending && go->velocity.y < 0.0f) {
        ((GAMEPAD_s *)go->p112c)->buttons_pressed |= g_unk00933128;
        ((Flags004a0b20 *)&go->flags140c)->jump_pending = 0;
    }
    go->movement_destination = ((AIPATHNODE_s *)go->u418)->position;
    go->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x4000;
    return 1;
}

char *FindClimbObject(void *sys, void *connection);

i32 FUN_004a0f90(Packet00411d90 *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    if (UAT(owner, 0x1558, char *) == 0 || UAT(UAT(owner, 0x1558, char *), 0x14, Connection00411d90 *) != packet->connection) {
        UAT(owner, 0x1558, char *) = FindClimbObject(UAT(WORLD, 0x4758, void *), packet->connection);
    }
    if (UAT(owner, 0x1558, char *) != 0) {
        PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
        PathNode00411d90 *source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) == 0) {
            if (destination->position.y > source->position.y) {
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 3);
                return 1;
            }
            if (UAT(owner, 0x24d, u8) != 0 && UAT(owner, 0x60, f32) < UAT(source, 0x18, f32)) {
                return 0;
            }
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 4);
        }
    }
    return 1;
}

i32 FUN_004a10c0(void *system, Packet00411d90 *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    f32 *climb = UAT(owner, 0x1558, f32 *);
    if (climb != 0 && UAT(climb, 0x14, Connection00411d90 *) == packet->connection) {
        PathNode00411d90 *destination = UAT(owner, 0x418, PathNode00411d90 *);
        if (UAT(owner, 0x194, f32) > UAT(destination, 0x20, f32)) {
            if (packet->connection->traversal_flags[packet->direction] & packet->capabilities & 4) {
                StartBigJump((GameObject_s *)owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, 0, 2);
                return 1;
            }
            UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
            SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), 0, 0);
            return 1;
        }
        if (UAT(owner, 0x9c5, i8) == 0x43) {
            packet->movement_destination.x = climb[3] - climb[0];
            packet->movement_destination.y = UAT(owner, 0x60, f32);
            packet->movement_destination.z = UAT(owner, 0x1558, f32 *)[4] - UAT(owner, 0x1558, f32 *)[2];
            UAT(owner, 0x3a0, f32) = 0.0f;
            return 1;
        }
        UAT(owner, 0x394, f32) = climb[3];
        UAT(owner, 0x398, f32) = destination->position.y;
        UAT(owner, 0x39c, f32) = climb[4];
        UAT(owner, 0x3a0, f32) = 0.0f;
        return 1;
    }
    ClearSpecialMove((UnkAIResetView *)owner);
    return 0;
}

#include "legoapi/actions/movement/climbing.h"
struct climb_slot_s;
struct AIPATHCNX_s;

void ClearSpecialMove(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1240(void *system, AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    climb_slot_s *zip = (climb_slot_s *)(*(char **)&owner->u1558);
    if (zip != 0 && (AIPATHCNX_s *)zip->connection == packet->path_info.connection) {
        if ((u8)owner->b9db == 0x43) {
            packet->movement_destination.x = zip->impact_x + zip->normal.x;
            packet->movement_destination.y = owner->position.y;
            climb_slot_s *zip2 = (climb_slot_s *)(*(char **)&owner->u1558);
            packet->movement_destination.z = zip2->impact_z + zip2->normal.z;
            packet->movement_stopping_distance = 0.0f;
            return 1;
        }
        u8 b = (u8)owner->b24d;
        if (b != 0 && owner->position.y < owner->previous_path_target->min_height) {
            goto reset;
        }
        if (owner->b24d != 0) {
            owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
            owner->movement_stopping_distance = 0.0f;
            return 1;
        }
        AIPATHNODE_s *node = (struct AIPATHNODE_s *)owner->u418;
        owner->movement_destination.x = zip->impact_x;
        owner->movement_destination.y = node->position.y;
        owner->movement_destination.z = zip->impact_z;
        owner->movement_stopping_distance = 0.0f;
        return 1;
    }
reset:
    ClearSpecialMove(owner);
    return 0;
}

char *FindGameObjectByOwner(i32 a, char *skip, i32 c);

i32 FUN_004a1380(AIPACKET_s *packet, GameObject_s *object) {
    i32 sys = *(i32 *)((char *)packet + 4);
    return FindGameObjectByOwner(sys, (char *)object, *(i32 *)((char *)object + 0x3ec)) != 0;
}

struct Unk5e2220Entry;
struct Unk5e2220Table;
struct Unk5e22c0;
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v);
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 a, f32 b, f32 c, f32 d);
extern "C" f32 ai_moveradius;

i32 FUN_004a13b0(Packet00411d90 *packet, void *creature, void *start) {
    char *owner = UAT(creature, 0, char *);
    PathNode00411d90 *source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
    PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
    if (UAT(owner, 0x1530, char *) != 0) {
        if (FUN_005c5990((struct Ai445Obj *)owner, 1) != 0) {
            char *held = UAT(UAT(owner, 0x1530, char *), 4, char *);
            if (!(g_unk00933c5c != -1 &&
                  (UAT(owner, 0x9c5, i8) == g_unk00933c5c || UAT(owner, 0x9c5, i8) == g_unk00933c60 ||
                   UAT(owner, 0x9c5, i8) == g_unk00933c64) &&
                  UAT(owner, 0x9a8, char *) == held) &&
                FindGameObjectByOwner((i32)held, owner, (i32)packet->connection) != 0) {
                UAT(owner, 0x1530, char *) = 0;
            }
        } else {
            UAT(owner, 0x1530, char *) = 0;
        }
    }
    if (UAT(owner, 0x1530, char *) == 0) {
        UAT(owner, 0x1530, Ai445Entry *) = FUN_005c58f0(UAT(WORLD, 0x4750, Unk5e2220Table *), (struct Ai445Obj *)owner, 0, 0, 1,
                                                        (i32(*)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8))FUN_004a1380);
    }
    if (UAT(owner, 0x1530, char *) != 0) {
        char *target = UAT(UAT(owner, 0x1530, char *), 4, char *);
        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        GameObjectSetCanUse((GameObject_s *)owner, target, 1, 0x32, 0.0f);
        if (g_unk00933c5c != -1 &&
            (UAT(owner, 0x9c5, i8) == g_unk00933c5c || UAT(owner, 0x9c5, i8) == g_unk00933c60 || UAT(owner, 0x9c5, i8) == g_unk00933c64) &&
            UAT(owner, 0x9a8, char *) == target) {
            UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
            UAT(owner, 0x3a0, f32) = 0.0f;
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 6);
            if (UAT(owner, 0x152c, u8) != 0) {
                UAT(owner, 0x152b, u8) = 0x32;
                UAT(owner, 0x152c, u8) = 0;
            }
            return 1;
        }
        nuvec_s offset;
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        f32 radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->connection->horizontal_distance);
        nuvec_s *position = &packet->movement_destination;
        NuVecAdd(position, &source->position, &offset);
        UAT(owner, 0x3a0, f32) = 0.0f;
        GameObject_s *other = (GameObject_s *)FindGameObjectByOwner((i32)target, owner, (i32)packet->connection);
        if (other != 0) {
            UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
            UAT(owner, 0x47c, char *) = (char *)other + 0x80;
            SetObjAsHeadTarget((GameObject_s *)owner, other, 6, 1.0f, 0.0f, 0.0f);
            return 1;
        }
        f32 dist = NuVecXZDistSqr(&UAT(creature, 0x5c, nuvec_s), position, &offset);
        if (start != 0 && dist < ai_moveradius * ai_moveradius) {
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 5);
        }
        return 1;
    }
    UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
    UAT(owner, 0x3a0, f32) = 0.0f;
    return 1;
}

extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;

i32 FUN_004a1790(void *system, void *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    char *target = UAT(UAT(owner, 0x1530, char *), 4, char *);
    GameObjectSetCanUse((GameObject_s *)owner, target, 1, 0x32, 0.0f);
    if (g_unk00933c5c != -1 &&
        (UAT(owner, 0x9c5, i8) == g_unk00933c5c || UAT(owner, 0x9c5, i8) == g_unk00933c60 || UAT(owner, 0x9c5, i8) == g_unk00933c64) &&
        UAT(owner, 0x9a8, char *) == target) {
        UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
        UAT(owner, 0x3a0, f32) = 0.0f;
        SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), UAT(owner, 0x1538, u32), 6);
        return 1;
    }
    if (UAT(owner, 0x1534, f32) < -1.0f && UAT(owner, 0x9c5, i8) != 0) {
        ClearSpecialMove((UnkAIResetView *)owner);
        return 0;
    }
    if (UAT(owner, 0x1534, f32) < g_unk009142ac && UAT(owner, 0x9c5, i8) != g_unk00933c5c && UAT(owner, 0x9c5, i8) != g_unk00933c60 &&
        UAT(owner, 0x9c5, i8) != g_unk00933c64) {
        ClearSpecialMove((UnkAIResetView *)owner);
        return 0;
    }
    UAT(owner, 0x394, nuvec_s) = UAT(target, 0x24, nuvec_s);
    UAT(owner, 0x3a0, f32) = 0.0f;
    if (UAT(owner, 0x9c5, i8) != 0) {
        UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
        UAT(owner, 0x1370, u32) |= 0x4000;
    }
    return 1;
}

extern f32 g_unk009142a4;

i32 FUN_004a1930(void *system, void *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    char *helper = UAT(owner, 0x1530, char *);
    char *target = UAT(helper, 4, char *);
    if (g_unk00933c5c != -1 &&
        (UAT(owner, 0x9c5, i8) == g_unk00933c5c || UAT(owner, 0x9c5, i8) == g_unk00933c60 || UAT(owner, 0x9c5, i8) == g_unk00933c64) &&
        UAT(owner, 0x9a8, char *) == target) {
        GameObjectSetCanUse((GameObject_s *)owner, target, 1, 0x32, 0.0f);
        UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
        UAT(owner, 0x3a0, f32) = 0.0f;
        if (UAT(owner, 0x464, i32) == UAT(owner, 0x3ec, i32)) {
            f32 dy = UAT(owner, 0x44c, f32) - UAT(owner, 0x60, f32);
            if (dy > g_unk009142a4) {
                UAT(owner, 0x151a, u8) = 1;
            } else if (dy < -g_unk009142a4) {
                UAT(owner, 0x151a, u8) = 2;
            }
            UAT(owner, 0x152b, u8) = 0x32;
            return 1;
        }
        if (UAT(owner, 0x152b, u8) != 0) {
            UAT(owner, 0x152b, u8)--;
            if (UAT(owner, 0x152b, u8) == 0 || (UAT(owner, 0x46e, u8) & 1)) {
                ClearSpecialMove((UnkAIResetView *)owner);
                return 0;
            }
        } else {
            f32 dy = UAT(UAT(owner, 0x1530, char *), 0x10, f32) + UAT(UAT(owner, 0x418, char *), 8, f32) - UAT(owner, 0x60, f32);
            i32 move = 1;
            if (dy > g_unk009142a4) {
                UAT(owner, 0x151a, u8) = 1;
                move = 0;
                if (UAT(owner, 0x97c, f32) <= 0.0f) {
                    move = 1;
                }
            } else if (dy < -g_unk009142a4) {
                UAT(owner, 0x151a, u8) = 2;
                move = 0;
                if (UAT(owner, 0x128c, u32) & 0x200) {
                    move = 1;
                }
            }
            if (move || (UAT(target, 0x1e, u8) & 8)) {
                UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
                UAT(owner, 0x3a0, f32) = 0.0f;
                SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), UAT(owner, 0x1538, u32), 7);
            }
        }
        return 1;
    }
    ClearSpecialMove((UnkAIResetView *)owner);
    return 0;
}

extern f32 g_unk009142a8;
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

i32 FUN_004a1b80(void *system, void *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    char *target = UAT(UAT(owner, 0x1530, char *), 4, char *);
    GameObjectSetCanUse((GameObject_s *)owner, target, 1, 0x32, 0.0f);
    UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
    UAT(owner, 0x3a0, f32) = 0.0f;
    if (UAT(owner, 0x9c5, i8) == 0) {
        SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), 0, 0);
        GameObjectSetCanUse((GameObject_s *)owner, 0, 0, 0, 0.0f);
    } else if (g_unk00933c5c != -1 &&
               (UAT(owner, 0x9c5, i8) == g_unk00933c5c || UAT(owner, 0x9c5, i8) == g_unk00933c60 ||
                UAT(owner, 0x9c5, i8) == g_unk00933c64) &&
               UAT(owner, 0x9a8, char *) == target) {
        if (UAT(target, 0x4c, f32) == 0.0f) {
            UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
            UAT(object, 0x25e, u16) |= 0x4000;
        } else {
            f32 distance = NuVecXZDistSqr(&UAT(UAT(owner, 0x418, char *), 4, nuvec_s), &UAT(owner, 0x5c, nuvec_s), 0);
            if (distance < g_unk009142a8 * g_unk009142a8) {
                UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
                UAT(object, 0x25e, u16) |= 0x4000;
                UAT(owner, 0x1370, u32) |= 0x4000;
            }
        }
    } else {
        ClearSpecialMove((UnkAIResetView *)owner);
        return 0;
    }
    return 1;
}

struct UnkAIResetView;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1d30(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0) {
        SetSpecialMove((struct UnkAIResetView *)owner, (u32)(struct AIPATHNODE_s *)owner->u418, (u32)0, 0);
        owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
    } else {
        ((struct GAMEPAD_s *)owner->p112c)->buttons_pressed |= g_unk00933128;
        object->collision_priority |= 0x4000;
    }
    return 1;
}

enum { AIJUMP_NONE, AIJUMP_APPROACH, AIJUMP_BACK_UP, AIJUMP_RUN_UP, AIJUMP_TAKE_OFF, AIJUMP_JUMP };

extern f32 jump_stuck_time;
extern "C" f32 ai_moveradius;
extern i32 g_unk00933c0c;
struct BugPitCyl;
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern GameObject_s *player;
extern "C" i32 HIGHGAMEOBJECT;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1dd0(void *self, void *p2, void *p3) {
    Packet00411d90 *packet = (Packet00411d90 *)self;
    i32 index;
    char *owner;
    u32 flags;
    i32 destination_index = 0;
    PathNode00411d90 *source = 0;
    PathNode00411d90 *destination = 0;
    nuvec_s offset;
    Connection00411d90 *connection;
    f32 distance;
    f32 radius;
    i32 ready = 0;
    f32 jump_distance;
    char *other;

    owner = UAT(p2, 0, char *);
    flags = packet->connection->traversal_flags[packet->direction] & packet->capabilities;
    if (packet->path_flags & 1) {
        source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        destination_index = packet->connection->node_indices[packet->direction == 0];
        destination = &packet->path->nodes[destination_index];
        if ((flags & 0x800) == 0 && UAT(owner, 0x9c5, i8) != g_unk00933c0c) {
            distance = NuVecXZDistSqr(&UAT(p2, 0x5c, nuvec_s), &destination->position, &offset);
            if (!(distance < destination->radius_squared)) {
                if ((packet->connection->traversal_flags[packet->direction] & 0x20) == 0 && packet->inside_path_node != destination_index &&
                    (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                    if (UAT(owner, 0x9c5, u8) != 0x67 && FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                        return 1;
                    }
                    packet->path_connection_state = AIJUMP_APPROACH;
                } else if (packet->path_connection_state == AIJUMP_NONE) {
                    distance = packet->path_distance * packet->connection->horizontal_distance;
                    packet->path_connection_state = AIJUMP_APPROACH;
                    if (packet->direction != 0) {
                        if (distance < source->radius) {
                            packet->path_connection_state = AIJUMP_NONE;
                        }
                    } else if (distance > packet->connection->horizontal_distance - destination->radius) {
                        packet->path_connection_state = AIJUMP_NONE;
                    }
                }
            } else {
                packet->path_connection_state = AIJUMP_NONE;
            }
        } else {
            if (UAT(owner, 0x9c5, i8) == g_unk00933c0c) {
                nuvec_s pos;
                pos.x = UAT(owner, 0x5c, f32);
                pos.y = UAT(owner, 0x950, f32);
                pos.z = UAT(owner, 0x64, f32);
                if (BugPitPosInCylinder(&pos, (struct BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            if (packet->path_connection_state == AIJUMP_NONE) {
                packet->path_connection_state = AIJUMP_APPROACH;
            }
        }
    } else {
        packet->path_connection_state = AIJUMP_NONE;
    }
    if (packet->path_connection_state != AIJUMP_NONE) {
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &source->position, &offset);
        distance = NuVecXZDistSqr(&UAT(p2, 0x5c, nuvec_s), &packet->movement_destination, &offset);
        if (UAT(owner, 0x9c5, i8) == 0x67) {
            packet->movement_destination = UAT(p2, 0x5c, nuvec_s);
            packet->movement_look_target = &destination->position;
        } else if (p3 != 0 && (distance < ai_moveradius * ai_moveradius || UAT(owner, 0x1d8, f32) > jump_stuck_time ||
                               (flags & 0x800) != 0 || UAT(owner, 0x9c5, i8) == g_unk00933c0c || UAT(owner, 0x9c5, i8) == 0x44)) {
            ready = 1;
            packet->movement_destination = UAT(p2, 0x5c, nuvec_s);
        }
        packet->movement_stopping_distance = 0.0f;
        if (flags & 2) {
            jump_distance = g_unk009142b4;
        } else {
            jump_distance = g_unk009142b0;
        }
        if (packet->connection->traversal_flags[packet->direction] & 0x80) {
            packet->flags |= 0x800000;
            packet->path_connection_state = AIJUMP_APPROACH;
        }
        switch (packet->path_connection_state) {
            case AIJUMP_APPROACH:
                if (ready != 0) {
                    u32 traversal = packet->connection->traversal_flags[packet->direction];
                    if ((traversal & 0x20) == 0 && packet->inside_path_node != destination_index &&
                        (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                            return 1;
                        }
                    } else if ((traversal & 0x80) == 0) {
                        if ((traversal & 0x40) != 0 || ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
                            NuSpecialCompare((nuhspecial_s *)source->special_handle, (nuhspecial_s *)destination->special_handle) != 0) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                        } else {
                            packet->path_connection_state = AIJUMP_BACK_UP;
                        }
                    }
                }
                break;
            case AIJUMP_BACK_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x40) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&UAT(p2, 0x5c, nuvec_s), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius > jump_distance) {
                        packet->path_connection_state = AIJUMP_RUN_UP;
                        if ((destination->runtime_flags & 2) == 0) {
                            UAT(owner, 0x1350, f32) = distance;
                        } else {
                            UAT(owner, 0x1350, f32) = 0.0f;
                        }
                    }
                }
                break;
            case AIJUMP_RUN_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x40) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&UAT(p2, 0x5c, nuvec_s), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius < jump_distance) {
                        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0) {
                            UAT(owner, 0x1350, f32) = 0.0f;
                        }
                        if (distance > UAT(owner, 0x1350, f32)) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                            UAT(owner, 0x1350, f32) = 0.0f;
                        } else {
                            UAT(owner, 0x1350, f32) = distance;
                        }
                    }
                }
                break;
            case AIJUMP_TAKE_OFF:
                if (packet->connection->traversal_flags[packet->direction] & 0x2) {
                    if (UAT(owner, 0x1190, f32) <= 0.0f) {
                        packet->path_connection_state = AIJUMP_JUMP;
                        UAT(owner, 0x1370, u32) |= 0x4000;
                    }
                    break;
                }
                packet->path_connection_state = AIJUMP_JUMP;
                UAT(owner, 0x1370, u32) &= ~0x4000u;
            case AIJUMP_JUMP:
                if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                    return 1;
                }
                connection = packet->connection;
                if ((connection->traversal_flags[packet->direction] & 0x20) == 0) {
                    other = (char *)Obj;
                    for (index = 0; index < HIGHGAMEOBJECT; ++index, other += 0x15b0) {
                        if ((UAT(other, 0x1fc, u32) & 1) == 0 || other == owner || (UAT(other, 0x1fc, u32) & 0x1000) == 0 ||
                            UAT(other, 0x257, u8) != 0) {
                            continue;
                        }
                        if (other != (char *)player && UAT(other, 0x3ec, Connection00411d90 *) == connection &&
                            UAT(other, 0x418, void *) == 0 && UAT(other, 0x3c9, u8) < packet->path_connection_state) {
                            continue;
                        }
                        if (UAT(owner, 0x17c, f32) > destination->position.y + 0.5 * ai_moveradius) {
                            if (UAT(other, 0x17c, f32) > destination->position.y + 0.5 * ai_moveradius) {
                                continue;
                            }
                        } else if (destination->position.y - 0.5 * ai_moveradius > UAT(owner, 0x17c, f32) &&
                                   destination->position.y - 0.5 * ai_moveradius > UAT(other, 0x17c, f32)) {
                            continue;
                        }
                        radius = UAT(other, 0x3b0, f32) + UAT(other, 0x3b0, f32) + packet->mover_height;
                        offset.x = UAT(other, 0x5c, f32) - destination->position.x;
                        if (!(offset.x < radius && offset.x > -radius)) {
                            continue;
                        }
                        offset.z = UAT(other, 0x64, f32) - destination->position.z;
                        if (!(offset.z < radius && offset.x > -radius) || !(UAT(other, 0x188, f32) >= destination->position.y) ||
                            !(UAT(other, 0x17c, f32) <= destination->position.y + UAT(owner, 0xb4, f32))) {
                            continue;
                        }
                        distance = offset.x * offset.x + offset.z * offset.z;
                        if (!(distance < radius * radius)) {
                            continue;
                        }
                        packet->path_connection_state = AIJUMP_APPROACH;
                        UAT(p2, 0x25e, u16) |= 0x2000;
                        return 1;
                    }
                }
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)0, 1);
                UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
                break;
        }
        UAT(p2, 0x25e, u16) |= 0x2000;
        return 1;
    }
    return 0;
}

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);
struct UnkAIResetView;
extern "C" void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a27b0(AISYS_s *system, Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(owner, 0x9c5, u8) == 0xf) {
        char *node = UAT(owner, 0x418, char *);
        UAT(owner, 0x394, nuvec_s) = *(nuvec_s *)(node + 4);
        UAT(owner, 0x3a0, f32) = 0.0f;
        object->flags |= 0x4000;
        return 1;
    }
    UAT(owner, 0x1534, f32) = 1.0f;
    u32 flags = UAT(owner, 0x48c, u32);
    UAT(owner, 0x152b, u8) = 1;
    UAT(owner, 0x48c, u32) = flags & ~0x4000;
    AISysGetCharacterPathPos(system, (GameObject_s *)owner, (AIPACKET_s *)(owner + 0x290), 0xff, 1);
    UAT(owner, 0x48c, u32) = flags;
    ((void (*)(UnkAIResetView *o))ClearSpecialMove)((UnkAIResetView *)owner);
    return 0;
}

struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2880(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80) != 0) {
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_event_flags |= 0x800000;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (FUN_00447e80(owner, (struct TeleportNodeView *)destination, 0, 0) != 0) {
        return 1;
    }
    StartBigJump(owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
    SetSpecialMove((struct UnkAIResetView *)owner, (u32)destination, (u32)0, 2);
    return 0;
}

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2990(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0x1f) {
        owner->v958 = ((struct AIPATHNODE_s *)owner->u418)->position;
        object->collision_priority |= 0x4000;
        return 1;
    }
    ClearSpecialMove(owner);
    return 0;
}

extern "C" f32 ai_moveradius;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a29f0(AIPACKET_s *packet, GameObject_s *object) {
    i32 far_index;
    if (packet->path_info.dist > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    AIPATHNODE_s *near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    AIPATHNODE_s *far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];
    nuvec_s offset;
    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    f32 radius = near_node->radius - packet->mover_height;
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
    f32 distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        AIPATHCNX_s *current = packet->path_info.connection;
        i32 reset = 0;
        if (packet->fallback_path_info.connection == current) {
            f32 edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.dist < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.dist > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_update_flag = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_update_flag) {
                case 0:
                    if (current->open == 0) {
                        packet->path_update_flag = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove((struct UnkAIResetView *)object->objptr, (u32)far_node, (u32)0, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_update_flag = 0;
    }
    object->collision_priority |= 0x2000;
    return 1;
}

extern "C" u32 GAMEPAD_SPECIAL;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2c50(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *destination =
            &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if (((u8)owner->b9db) == 0x47) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((struct UnkAIResetView *)owner, (u32)destination, (u32)0, 8);
            object->collision_priority |= 0x2000;
            return 1;
        }
        if (FUN_00447e80(owner, (struct TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_stopping_distance = 0.0f;
        ((struct GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
        ((struct GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse(owner, 0, 4, 1, 0.0f);
        object->collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
}

i32 FUN_004a2e10(void *system, void *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    switch (UAT(owner, 0x152b, i8)) {
        case 0:
            if (UAT(owner, 0x9c5, u8) == 0x47) {
                UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
                UAT(owner, 0x3a0, f32) = 0.0f;
                UAT(object, 0x25e, u16) |= 0x4000;
                return 1;
            }
            UAT(owner, 0x152b, i8) = 1;
            UAT(owner, 0x1534, f32) = 1.0f;
        case 1:
            UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
            UAT(owner, 0x3a0, f32) = 0.0f;
            if (UAT(owner, 0x3b4, i16) == (UAT(owner, 0x418, char *) - UAT(UAT(owner, 0x3e8, char *), 0x7c, char *)) / 0x5c ||
                UAT(owner, 0x1534, f32) <= 0.0f) {
                ClearSpecialMove((UnkAIResetView *)owner);
                return 0;
            }
            UAT(object, 0x25e, u16) |= 0x4000;
            return 1;
    }
    return 0;
}

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
struct UnkAIResetView;
extern "C" void ClearSpecialMove(UnkAIResetView *o);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a2f40(void *system, Packet00411d90 *packet, Object00412f80 *object) {
    Owner00412f80 *owner = object->owner;
    if (owner->context == 0x1f && UAT(owner, 0x9c3, u8) == 1) {
        owner->launch_origin = *(nuvec_s *)(owner->node + 4);
        owner->launch_origin.y = owner->launch_origin.y - (UAT(owner, 0x194, f32) - UAT(owner, 0x60, f32));
        object->flags |= 0x4000;
        return 1;
    }
    GameObjectSetCanUse((GameObject_s *)owner, UAT(UAT(owner, 0x1530, char *), 4 + (packet->direction == 0) * 4, void *), 6, 0, 1.0f);
    ClearSpecialMove((UnkAIResetView *)owner);
    nuvec_s pos = UAT(owner, 0x80, nuvec_s);
    i32 angle;
    i32 hit = Ledge_AttachPoint(owner, WORLD, &pos.x, 0, 0, &angle, 0, 0, 0);
    if (hit != 0) {
        Ledge_AttachTo((struct Unk5e1230Obj *)owner, hit, (nuvec_s *)&pos.x, angle);
    }
    return 0;
}

#define STOP004a3080(packet, p2)                                                                                                           \
    {                                                                                                                                      \
        (packet)->movement_stopping_distance = 0.0f;                                                                                       \
        UAT(p2, 0x25e, u16) |= 0x2000;                                                                                                     \
        return 1;                                                                                                                          \
    }
struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 FUN_004a08e0(GameObject_s *o);
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v);
struct Unk5e2220Entry;
struct Unk5e2220Table;
struct Unk5e22c0;
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
extern i32 g_unk00933c0c;
struct BugPitCyl;
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
i32 FUN_004a1dd0(void *self, void *p2, void *p3);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a3080(Packet00411d90 *packet, void *p2, void *p3) {
    char *go = UAT(p2, 0, char *);
    nuvec_s pos;
    if (UAT(go, 0x1534, f32) <= g_unk009142c8) {
        Connection00411d90 *connection = packet->connection;
        u8 dir = packet->direction;
        PathNode00411d90 *source = &packet->path->nodes[connection->node_indices[dir]];
        PathNode00411d90 *destination = &packet->path->nodes[connection->node_indices[dir == 0]];
        if (connection->traversal_flags[dir] & 0x80) {
            packet->movement_destination = source->position;
            packet->flags |= 0x800000;
            STOP004a3080(packet, p2);
        }
        if (FUN_00447e80((GameObject_s *)go, (TeleportNodeView *)destination, 0, FUN_004a08e0)) {
            return 1;
        }
        if (UAT(go, 0x1530, i32) != 0) {
            if (FUN_005c5990((struct Ai445Obj *)go, 2) == 0) {
                UAT(go, 0x1530, i32) = 0;
            }
        }
        if (UAT(go, 0x1530, i32) == 0) {
            UAT(go, 0x1530, void *) = (Unk5e2220Entry *)FUN_005c58f0(UAT(WORLD, 0x4750, Unk5e2220Table *), (struct Ai445Obj *)go,
                                                                     UAT(go, 0x3ec, i32), UAT(go, 0x3f0, u8), 2, 0);
        }
        if (UAT(go, 0x1530, i32) != 0) {
            void *other = UAT(UAT(go, 0x1530, char *), 4 + (packet->direction == 0) * 4, void *);
            if (UAT(go, 0x9c5, i8) == g_unk00933c0c && (other == UAT(go, 0x9a8, void *) || other == 0)) {
                pos.x = UAT(go, 0x5c, f32);
                pos.y = UAT(go, 0x950, f32);
                pos.z = UAT(go, 0x64, f32);
                if (BugPitPosInCylinder((nuvec_s *)&pos, (BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            pos = destination->position;
            pos.y = pos.y - (UAT(go, 0x194, f32) - UAT(go, 0x60, f32));
            StartBigJump((GameObject_s *)go, &pos, 0, g_unk009142b8, 1.0f, 0, 0);
            if (UAT(go, 0x9c5, i8) == 0x1f) {
                if (other != 0) {
                    UAT(go, 0x246, i16) = UAT(go, 0x58, i16) = UAT(go, 0x5a, i16) = UAT(other, 0x44, i16) + (i16)0x8000;
                }
                SetSpecialMove((UnkAIResetView *)go, (u32)destination, 0, 10);
                f32 d = g_unk009142c4 != 0 ? NuVecDist(&source->position, &pos, 0) : NuVecDist((nuvec_s *)(go + 0x80), &pos, 0);
                if (g_unk009142bc > 0.0f) {
                    d = NuFdiv(d, g_unk009142bc * UAT(UAT(UAT(go, 0x54, char *), 0x24, char *), 0x58, f32));
                    UAT(go, 0x988, f32) = d;
                    if (UAT(go, 0x988, f32) < g_unk009142c0) {
                        UAT(go, 0x988, f32) = g_unk009142c0;
                    }
                }
            }
        } else {
            return FUN_004a1dd0(packet, p2, p3);
        }
    }
    packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
    STOP004a3080(packet, p2);
}

i32 FUN_004a3430(Packet00411d90 *packet, void *p2, void *p3) {
    GameObject_s *owner = UAT(p2, 0, GameObject_s *);
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags & 0x2003) {
        if (UAT(packet, 0x1fc, u32) & flags & 0x2003) {
            if (g_unk009142cc != 0) {
                return FUN_004a3080(packet, p2, p3);
            }
            return FUN_004a1dd0(packet, p2, p3);
        }
        return 1;
    }
    GameObjectSetCanUse(owner, 0, 6, 0, 1.0f);
    return 0;
}

i32 FUN_004a34d0(Packet00411d90 *packet, void *p2, void *p3) {
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags & 0x2003) {
        if (*(u32 *)((char *)packet + 0x1fc) & flags & 0x2003) {
            return FUN_004a1dd0(packet, p2, p3);
        }
        return 1;
    }
    return 0;
}

struct AIPATHNODE_s;

extern "C" u32 GAMEPAD_SPECIAL;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a3520(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *destination =
            &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if ((u8)owner->b9db == 0xf) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)0, 9);
            object->collision_priority |= 0x2000;
            return 1;
        }
        if (FUN_00447e80(owner, (TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_stopping_distance = 0.0f;
        ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse(owner, 0, 3, 1, 0.0f);
        object->collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
}

struct SpecialMoveStart {
    u32 flags;
    i32 (*start)(Packet00411d90 *packet, void *object, void *arg);
};

i32 FUN_004a13b0(Packet00411d90 *, void *, void *);

SpecialMoveStart g_unk00914300[10] = {{2048, FUN_004a3430},
                                      {8195, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a1dd0},
                                      {8, FUN_004a13b0},
                                      {16, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a0f90},
                                      {4, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a2880},
                                      {0x20000000, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a29f0},
                                      {1024, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a2c50},
                                      {4096, FUN_004a34d0},
                                      {0x4000, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a3520},
                                      {0}};
f32 g_unk00914350 = 10.0f;
f32 g_unk00914354 = 5.0f;
i32 g_unk00914358 = 30;
i32 g_unk0091435c = 60;

extern f32 drop_back_in_timer;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a36e0(Packet00411d90 *packet, void *object, void *arg) {
    char *owner = UAT(object, 0, char *);
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags != 0 && !(flags & 0x40000000)) {
        u32 usable = packet->capabilities & flags;
        if (usable == 0 || flags & 0x98000000) {
            packet->movement_destination = UAT(object, 0x5c, nuvec_s);
            packet->movement_stopping_distance = 0.0f;
            UAT(object, 0x25e, u16) |= 0x2000;
            packet->path_connection_state = 0;
            return 1;
        }
        for (SpecialMoveStart *move = g_unk00914300; move->start != 0; move++) {
            if (move->flags & usable) {
                if (move->start(packet, object, arg) != 0) {
                    return 1;
                }
                break;
            }
        }
    }
    packet->path_connection_state = 0;
    if (packet->flags & 0x20000000 && !(UAT(owner, 0x9d5, u8) & 2) && drop_back_in_timer > 0.0f &&
        !(packet->connection->traversal_flags[packet->direction] & 0xd8000000)) {
        FUN_00447e80((GameObject_s *)owner,
                     (TeleportNodeView *)&packet->path->nodes[packet->connection->node_indices[packet->direction == 0]], 0, 0);
    }
    return 0;
}

extern f32 FRAMETIME;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a3850(void *self, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    UAT(owner, 0x1534, f32) -= FRAMETIME;
    if (UAT(owner, 0x418, void *) != 0) {
        if (FUN_00447e80(owner, UAT(owner, 0x418, TeleportNodeView *), 0, FUN_004a08e0) != 0) {
            ClearSpecialMove((UnkAIResetView *)owner);
            return 0;
        }
    } else {
        return 0;
    }
    i32 (*move)(void *, void *, GameObject_s *) = g_unk009142d0[UAT(owner, 0x152a, i8)];
    if (move != 0) {
        return move(self, packet, object);
    }
    return 0;
}

struct AIPathNodeView {
    u8 unk_00[4];
    nuvec_s position; // 0x04
    u8 unk_10[8];
    f32 min_height; // 0x18
    u8 unk_1c[4];
    f32 max_height; // 0x20
    u8 unk_24[0x5c - 0x24];
};

struct AIPathCnxView {
    u32 flags[2]; // 0x00
    u8 unk_08[8];
    u8 nodes[2];  // 0x10
    u16 rotation; // 0x12
    u8 unk_14[0x28 - 0x14];
};

struct AIPathView {
    u8 unk_00[0x12];
    u16 connection_count; // 0x12
    u8 unk_14[0x7c - 0x14];
    AIPathNodeView *nodes;      // 0x7c
    AIPathCnxView *connections; // 0x80
};

struct AIPathSysView {
    u8 path_count; // 0x00
    u8 unk_01[3];
    AIPathView **paths; // 0x04
};
struct Unk5a9b80Ent;
struct Unk5a9b80Obj;
Unk5a9b80Ent *FUN_0059c210(Unk5a9b80Obj *world, nuvec_s *position);
struct Unk5e2220Table;
struct AIPATHCNXHELPER_s *FUN_005c5850(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

// from lb1 batman/unk_004117f0.cpp
void FUN_004a38e0(WORLDINFO_s *world) {
    AIPathSysView *system;
    if (world != NULL && UAT(world, 0x2bc4, char *) != NULL && (system = UAT(UAT(world, 0x2bc4, char *), 0x21c, AIPathSysView *)) != NULL) {
        for (i32 i = 0; i < UAT(UAT(world, 0x2bc4, char *), 0x21c, AIPathSysView *)->path_count; i++) {
            AIPathView *path = UAT(UAT(world, 0x2bc4, char *), 0x21c, AIPathSysView *)->paths[i];
            if (path != NULL) {
                AIPathCnxView *connection = path->connections;
                for (i32 k = 0; k < path->connection_count; k++, connection++) {
                    for (u16 j = 0; j < 2; j++) {
                        nuvec_s position;
                        if (connection->flags[j] & 8) {
                            if (connection->flags[j == 0] & 8) {
                                j = 0xff;
                            }
                            AIPathNodeView *first = &path->nodes[connection->nodes[0]];
                            AIPathNodeView *second = &path->nodes[connection->nodes[1]];
                            position.x = (second->position.x + first->position.x) * 0.5;
                            position.y = (second->position.y + first->position.y) * 0.5;
                            position.z = (second->position.z + first->position.z) * 0.5;
                            i32 target = (i32)FUN_0059c210((Unk5a9b80Obj *)world, &position);
                            if (target != 0) {
                                FUN_005c5850(UAT(world, 0x4750, Unk5e2220Table *), (i32)connection, j, target, 1);
                            }
                        }
                        if (connection->flags[j] & 0x800) {
                            j = 0xff;
                            i32 turned = 0;
                            AIPathNodeView *first = &path->nodes[connection->nodes[0]];
                            AIPathNodeView *second = &path->nodes[connection->nodes[1]];
                            nuvec_s high;
                            nuvec_s low;
                            i32 angle;
                            position.x = (second->position.x + first->position.x) * 0.5;
                            position.y = (second->position.y + first->position.y) * 0.5;
                            position.z = (second->position.z + first->position.z) * 0.5;
                            low.x = -1000000000.0f;
                            low.y = (second->min_height + first->min_height) * 0.5;
                            low.z = -1000000000.0f;
                            high.x = 1000000000.0f;
                            high.y = (second->max_height + first->max_height) * 0.5;
                            high.z = 1000000000.0f;
                            if (Ledge_AttachPoint(0, world, &position.x, &low.x, &high.x, &angle, 0, 0, 0) != 0 &&
                                RotDiff(connection->rotation, angle) < 0) {
                                turned = 1;
                            }
                            position = first->position;
                            low.y = first->min_height;
                            high.y = first->max_height;
                            i32 from = Ledge_AttachPoint(0, world, &position.x, &low.x, &high.x, &angle, 0, 0, 0);
                            position = second->position;
                            low.y = second->min_height;
                            high.y = second->max_height;
                            i32 to = Ledge_AttachPoint(0, world, &position.x, &low.x, &high.x, &angle, 0, 0, 0);
                            AIPATHCNXHELPER_s *helper = FUN_005c5850(UAT(world, 0x4750, Unk5e2220Table *), (i32)connection, 0xff, from, 2);
                            if (helper != NULL) {
                                UAT(helper, 0xe, u8) = turned;
                                UAT(helper, 8, i32) = to;
                            }
                        }
                    }
                }
            }
        }
    }
}

extern u32 g_unk00aab1e8;
extern "C" u32 LEGO_AIPATHCNX_FORGOODIES;
extern "C" u32 LEGO_AIPATHCNX_FORBADDIES;
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern u32 LEGO_AIPATHCNX_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 g_unk00aab1dc;
extern u32 g_unk00aab1e0;
extern u32 g_unk00aab214;
void SetUnk00ad78b0(i32 a);
void SetUnk00ad78b4(i32 a);
void FUN_004a4610(WORLDINFO_s *world);
void FUN_004a4870(WORLDINFO_s *world);
void FUN_004a5020(WORLDINFO_s *world);
void FUN_004a38e0(WORLDINFO_s *world);
extern void (*g_unk009c270c)(WORLDINFO_s *);
extern void (*g_unk009c2710)(WORLDINFO_s *);
extern void (*g_unk009c2714)(WORLDINFO_s *);
extern "C" void (*AIPathCnxHelperSysInitFn)(WORLDINFO_s *);

void FUN_004a3ca0(void) {
    g_unk00aab1e8 = 1;
    LEGO_AIPATHCNX_FORGOODIES = 0x100;
    LEGO_AIPATHCNX_FORBADDIES = 0x200;
    LEGO_AIPATHCNX_BIGJUMP = 4;
    LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x20;
    LEGO_AIPATHCNX_JUMP_NOW = 0x40;
    LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x80;
    LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x10;
    g_unk00aab1dc = 0x800;
    g_unk00aab1e0 = 0x1000;
    g_unk00aab214 = 8;
    SetUnk00ad78b0((i32)FUN_004a36e0);
    SetUnk00ad78b4((i32)FUN_004a3850);
    g_unk009c270c = FUN_004a4610;
    g_unk009c2710 = FUN_004a4870;
    g_unk009c2714 = FUN_004a5020;
    AIPathCnxHelperSysInitFn = FUN_004a38e0;
}

extern i16 g_unk009349ec;
extern i16 g_unk009349f8;

void FUN_004a3d80(GameObject_s *object) {
    UAT(object, 0x48c, u32) = 0x20000000;
    if (UAT(object, 0x1f8, u32) & 1) {
        UAT(object, 0x48c, u32) |= 0x200;
    } else if (!(UAT(object, 0x1f8, u32) & 4)) {
        UAT(object, 0x48c, u32) |= 0x100;
    }
    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), 0x18, void *) != 0) {
        UAT(object, 0x48c, u32) |= 3;
    }
    if (UAT(object, 0x1378, u32) & 0x1000) {
        UAT(object, 0x48c, u32) |= 0x2000;
    }
    if (!(UAT(UAT(object, 0x54, char *), 4, u32) & 0x200000)) {
        UAT(object, 0x48c, u32) |= 4;
    }
    if (UAT(UAT(object, 0x54, char *), 4, u32) & 0x100000) {
        UAT(object, 0x48c, u32) |= 8;
    }
    if (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xf8, u32) & 0x80000000 && !(UAT(object, 0x137c, u32) & 0x100000)) {
        UAT(object, 0x48c, u32) |= 0x400;
    }
    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), 0x338, void *) != 0) {
        UAT(object, 0x48c, u32) |= 0x10;
    }
    if (g_unk009349ec != -1 && UAT(UAT(object, 0x50, char *), 0xc, void **)[g_unk009349ec] != 0) {
        UAT(object, 0x48c, u32) |= 0x800;
    }
    if (g_unk009349f8 != -1 && UAT(UAT(object, 0x50, char *), 0xc, void **)[g_unk009349f8] != 0) {
        UAT(object, 0x48c, u32) |= 0x1000;
    }
    if (UAT(UAT(object, 0x54, char *), 4, u32) & 0x40000) {
        UAT(object, 0x48c, u32) |= 0x4000;
    }
    if (UAT(UAT(object, 0x54, char *), 4, u32) & 0x40000000) {
        UAT(object, 0x48c, u32) |= 0x8000;
    }
}

// from lb1 batman/aiactions_unk.cpp
u32 AIPathParseIndyFlag(char *name) {
    if (NuStrICmp(name, "DBLJUMP") == 0) {
        return 0x2;
    }
    if (NuStrICmp(name, "HIGHJUMP") == 0) {
        return 0x2000;
    }
    if (NuStrICmp(name, "BIGJUMP") == 0) {
        return 0x4;
    }
    if (NuStrICmp(name, "JUMP") == 0) {
        return 0x1;
    }
    if (NuStrICmp(name, "GRAPPLE") == 0) {
        return 0x8;
    }
    if (NuStrICmp(name, "CLIMB") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "LEDGEMOVE") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "NO_DEST_CHECK") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "JUMP_NOW") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "DONT_JUMP_NOW") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "FORGOODIES") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "FORBADDIES") == 0) {
        return 0x200;
    }
    if (NuStrICmp(name, "OBSTACLE") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "WHIPSWING") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "HANG") == 0) {
        return 0x1000;
    }
    if (NuStrICmp(name, "USEHATCH") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "BEAST") == 0) {
        return 0x8000;
    }
    return 0;
}

struct AISCRIPTPROCESS_s;
struct AICREATURE_s;
struct AISCRIPT_s;
struct AISTATE_s;
extern "C" void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                                      char *script_name, char *start_state_name, i32 can_use_default, AISCRIPT_s *script,
                                      AISTATE_s *start_state);
AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);

void SleepDartWake(GameObject_s *object) {
    UAT(object, 0x12c4, f32) = 0.0f;
    if (UAT(object, 0x12c0, AISCRIPT_s *) != 0) {
        AICREATURE_s *creature = 0;
        if (UAT(WORLD, 0x2bc4, char *) != 0 && UAT(object, 0x3c8, u8) != 0xff) {
            creature = (AICREATURE_s *)(UAT(UAT(WORLD, 0x2bc4, char *), 0x224, char *) + UAT(object, 0x3c8, u8) * 0xa8);
        }
        UAT(object, 0x290, i32) = 0;
        UAT(object, 0x2f4, i32) = 0;
        UAT(object, 0x1f8, u32) = (UAT(object, 0x1f8, u32) & ~0x10005) | UAT(object, 0x12c8, u32);
        AIScriptProcessorInit(UAT(WORLD, 0x2bc4, AISYS_s *), (AIPACKET_s *)((char *)object + 0x290),
                              (AISCRIPTPROCESS_s *)((char *)object + 0x290), creature, 0, 0, 0, UAT(object, 0x12c0, AISCRIPT_s *), 0);
        UAT(object, 0x12c0, AISCRIPT_s *) = 0;
    }
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i32 a, i32 b, i32 c);
void FUN_00437b50(GameObject_s *object, f32 time, i32 flags);
extern f32 FRAMETIME;

void SleepDartUpdate(GameObject_s *object) {
    if (UAT(object, 0x12c4, f32) > 0.0f) {
        UAT(object, 0x12c4, f32) = UAT(object, 0x12c4, f32) - FRAMETIME;
        if (UAT(object, 0x12c4, f32) <= 0.0f) {
            GameAudio_PlaySfx(0x92, (nuvec_s *)((char *)object + 0x80), 0, 0);
            SleepDartWake(object);
            FUN_00437b50(object, g_unk00914354, 0);
        } else {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xbb8, i32),
                                              (nuvec_s *)((char *)object + 0x80), g_unk00914358, FRAMETIME, 0, 0, 0);
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xbcc, i32),
                                              (nuvec_s *)((char *)object + 0x80), g_unk0091435c, FRAMETIME, 0, 0, 0);
        }
    }
}

extern "C" i32 qrand(void);

void SleepDartHit(GameObject_s *object, GameObject_s *other) {
    if (object == other || object == 0 || UAT(object, 0x24c, i8) != -1 || !(UAT(object, 0x1f8, u32) & 0x10005)) {
        return;
    }
    if (other != 0 && UAT(other, 0x1f8, u8) & 1) {
        if (UAT(object, 0x1523, i8) != 0) {
            UAT(object, 0x1523, i8) += 2;
            if (UAT(object, 0x1523, i8) > UAT(object, 0x1522, u8)) {
                UAT(object, 0x1523, i8) = UAT(object, 0x1522, u8);
            }
        }
        return;
    }
    if (UAT(object, 0x12c4, f32) == 0.0f) {
        UAT(object, 0x1378, u32) &= ~0x4000;
        UAT(object, 0x12c0, AISCRIPT_s *) = UAT(object, 0x290, AISCRIPT_s *);
        UAT(object, 0x290, i32) = 0;
        UAT(object, 0x2f4, i32) = 0;
        UAT(object, 0x12c8, u32) = UAT(object, 0x1f8, u32) & 0x10005;
        UAT(object, 0x1f8, u32) &= ~0x10005;
        if (AIScriptFind(UAT(WORLD, 0x2bc4, AISYS_s *), "blacksleep", 0, 1, 0) != 0) {
            AIScriptProcessorInit(UAT(WORLD, 0x2bc4, AISYS_s *), (AIPACKET_s *)((char *)object + 0x290),
                                  (AISCRIPTPROCESS_s *)((char *)object + 0x290), 0, "blacksleep", 0, 1, 0, 0);
        } else {
            AIScriptProcessorInit(UAT(WORLD, 0x2bc4, AISYS_s *), (AIPACKET_s *)((char *)object + 0x290),
                                  (AISCRIPTPROCESS_s *)((char *)object + 0x290), 0, "GeneralParty", 0, 1, 0, 0);
        }
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((char *)object + 0x80), 0, 0);
    UAT(object, 0x12c4, f32) = qrand() * (g_unk00914350 / 65535.0) + g_unk009142fc;
}

extern char *g_unklb1x00ab364c;
extern i32 HIGHGAMEOBJECT;

void SleepDartHitRadius(GameObject_s *source, nuvec_s *pos, f32 radius) {
    char *object = g_unklb1x00ab364c;
    f32 radius_sq = radius * radius;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
        if (object != (char *)source && UAT(object, 0x1fc, u32) & 1 && UAT(object, 0x1fc, u32) & 0x1000 && UAT(object, 0x257, u8) == 0 &&
            UAT(object, 0x1f8, u32) & 0x10005 && !(UAT(UAT(object, 0x54, char *), 4, u32) & 0x2000)) {
            f32 dx = UAT(object, 0x5c, f32) - pos->x;
            f32 dz = UAT(object, 0x64, f32) - pos->z;
            f32 d = dx * dx + dz * dz;
            if (d < radius_sq) {
                SleepDartHit((GameObject_s *)object, source);
            }
        }
    }
}

extern i32 HIGHGAMEOBJECT;
extern char *g_unklb1x00ab364c;
extern GameObject_s *player;

extern "C" i32 NuStrICmp(const char *a, const char *b);
extern u32 g_unk00933128;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;
extern GameObject_s *Obj;
