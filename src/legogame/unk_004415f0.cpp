// legogame/unk_004415f0.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/gameapi/ai/aisys_alloc.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"

struct SuitRouteRecord {
    u8 pad0[0x4 - 0x0];
    char *name;
    u8 pad8[0x44 - 0x8];
};

struct SuitRouteList {
    SuitRouteRecord *items;
    i32 count;
};

extern SuitRouteList *g_itemTable;

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
    i16 model_id;                        // 0x0
    i16 count;                           // 0x2
} APICHARACTERMODELLIST;
extern struct apicharactermodellist_s *CurrentStoryCList;

struct UnkAIArea {
    u8 pad[0x10];
    NUVEC position;
    f32 half_width;
    f32 height;
    f32 half_depth;
    i16 rotation;
};

struct AiMaskEntry {
    u32 cur0;
    u32 cur1;
    u32 src0;
    u32 src1;
    char pad10[0x28 - 0x10];
};

struct AiMaskGroup {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    AiMaskEntry *entries;
};

struct AiMaskList {
    u8 count;
    AiMaskGroup **groups;
};

struct AiMaskOwner {
    char pad0[0x21c];
    AiMaskList *list;
};

extern u32 g_aiMask;
struct AiAlertObj;

// TCS layout, from saga-pc AIPACKET
struct AiAlertPacket {
    char pad0[0xd4];
    AiAlertObj *nearest_opponent;         // 0xd4
    f32 nearest_opponent_metric;          // 0xd8
    AiAlertObj *pending_nearest_opponent; // 0xdc
    f32 pending_nearest_metric;           // 0xe0
    AiAlertObj *opponent;                 // 0xe4
    f32 opponent_metric;                  // 0xe8
    AiAlertObj *pending_opponent;         // 0xec
    f32 pending_opponent_metric;          // 0xf0
    char padf4[0x1f0 - 0xf4];
    u32 : 11;
    u32 opponent_is_a_threat : 1;         // 0x1f0 bit 11
    u32 pending_opponent_is_a_threat : 1; // 0x1f0 bit 12
    u32 : 1;
    u32 draws_attention : 1; // 0x1f0 bit 14
    u32 : 2;
    u32 needs_line_of_sight : 1; // 0x1f0 bit 17
    u32 : 14;
};

struct AiAlertObj {
    AiAlertObj *owner; // 0x00, the object itself
    AiAlertPacket *ai; // 0x04
    u8 pad8[0x54 - 0x8];

    struct {
        char pad0[4];
        u32 : 19;
        u32 untargetable : 1;
        u32 : 12;
        char pad8[0x24 - 8];

        struct {
            char pad0[0x13c];
            u32 flags;
        } *p;
    } *p54;

    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1f8 - 0x8c];
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 is_player : 1;
            u32 : 4;
            u32 is_character : 1;
            u32 : 19;
        };
    };

    u8 pad200[0x230 - 0x200];
    f32 view_distance;           // 0x230
    f32 hear_distance;           // 0x234
    f32 max_view_height;         // 0x238
    f32 min_view_height;         // 0x23c
    f32 ai_visibility_extension; // 0x240
    u8 pad244[0x259 - 0x244];
    u8 object_id; // 0x259
    u8 pad25a[0x270 - 0x25a];
    u64 awareness; // 0x270
    u8 pad278[0x9c5 - 0x278];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x1330 - 0x9c6];
    u64 seen_opponents;       // 0x1330
    u64 excluded_opponents;   // 0x1338
    AiAlertObj *alert_target; // 0x1340
    f32 alert_timer;          // 0x1344
    u8 pad1348[0x1374 - 0x1348];
    u32 : 15;
    u32 made_noise : 1;
    u32 : 12;
    u32 players_only : 1;
    u32 : 2;
    u32 sees_hidden : 1;
    u32 : 2;
    u32 prefers_players : 1;
    u32 : 2;
    u32 cannot_be_seen : 1;
    u32 : 26;
    u8 pad137c[0x1380 - 0x137c];
    u32 : 7;
    u32 shares_opponents : 1;
    u32 : 24;
    u8 pad1384[0x150c - 0x1384];
    i16 id; // 0x150c
    u8 pad150e[0x1512 - 0x150e];
    i16 portal_room; // 0x1512
    u8 pad1514[0x1548 - 0x1514];
    AiAlertObj *forced_opponent; // 0x1548
    u8 pad154c[0x1550 - 0x154c];
};

// The name the helpers below are recorded with; elsewhere it is WORLD.
extern WORLDINFO_s *WORLD;

struct AiSelectWorld {
    u8 pad0[0x29a0 - 0x0];

    struct {
        u32 f0;
        u32 f4;
        u64 line_of_sight[64];
    } *object_sys;

    u8 pad29a4[0x2aa8 - 0x29a4];
    u8 *rooms_visible_ptr; // 0x2aa8
};

#define AI_SELECT_WORLD ((AiSelectWorld *)WORLD)
extern GameObject_s *Player[8];

struct Ai445230Data {
    u32 f0;
    u32 f4;
};

// Local views of APIOBJECT and its AI packet for the 2D creature separation
// (offsets from the disassembly).
struct Ai2DPacket {
    u8 pad0[0x104];
    f32 destination_x; // 0x104
    f32 destination_y; // 0x108
    f32 destination_z; // 0x10c
    u8 pad110[4];
    f32 position_x;   // 0x114
    f32 position_y;   // 0x118
    f32 position_z;   // 0x11c
    f32 mover_height; // 0x120
    u8 pad124[0x190 - 0x124];
    f32 antinode_timer; // 0x190
    u8 pad194[0x1f0 - 0x194];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 : 14;
            u32 draws_attention : 1; // bit 14
            u32 clockwise : 1;       // bit 15
        };
    };
};

struct Ai2DObj {
    u8 pad0[4];
    Ai2DPacket *ai; // 0x4
    u8 pad8[0x5c - 8];
    nuvec_s position; // 0x5c
    u8 pad68[0x17c - 0x68];
    f32 min_y; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 max_y; // 0x188
    u8 pad18c[0x1f8 - 0x18c];
    u32 motion_flags; // 0x1f8
    u32 flags_low;    // 0x1fc
    u8 pad200[0x25e - 0x200];
    u16 priority;          // 0x25e
    u16 resolved_priority; // 0x260
    u8 pad262[2];
    Ai2DObj *collision_link; // 0x264
};

extern "C" i32 NuAngSub(i32 a, i32 b);

extern "C" i32 NuAngAdd(i32 a, i32 b);
extern "C" f32 ai_moveradius;

static void CreatureInteractionOrbit(Ai2DObj *object, nuvec_s *difference, Ai2DObj *centre, f32 radius) {
    f32 fraction;
    i32 turn;
    nuvec_s *difference_local = difference;
    Ai2DObj *object_local = object;
    i32 limit;
    i32 angle;
    f32 radius_local = radius;
    f32 squared_distance;
    squared_distance = (difference_local->z * difference_local->z) + (difference_local->x * difference_local->x);
    if (squared_distance < (f64)radius_local * radius_local) {
        f32 centre_x;
        difference_local->x = object_local->position.x - centre->position.x;
        difference_local->z = object_local->position.z - centre->position.z;
        angle = NuAtan2D(difference_local->x, difference_local->z);
        centre_x = centre->position.x;
        difference_local->x = object_local->ai->destination_x - centre_x;
        difference_local->z = object_local->ai->destination_z - centre->position.z;
        i32 a2 = NuAtan2D(difference_local->x, difference_local->z);
        turn = NuAngSub(a2, angle);
        fraction = ai_moveradius / radius_local;
        limit = (i32)(fraction * (f64)10430.378f);
        if (turn > limit) {
            turn = limit;
        } else if (turn < -limit) {
            turn = -limit;
        }
        angle = NuAngAdd(angle, turn);
        difference_local->x = 0.0f;
        difference_local->y = 0.0f;
        difference_local->z = radius_local;
        NuVecRotateY(difference_local, difference_local, angle);
        object_local->ai->position_x = difference_local->x + centre->position.x;
        object_local->ai->position_y = object_local->ai->destination_y;
        object_local->ai->position_z = centre->position.z + difference_local->z;
    }
}

extern f32 g_unk0096f780; // antinode_time

void FUN_0067f990(void *system, i32 count, Ai2DObj **objects, i32 *immovable);

void GameCreatureInteraction2D(void *system, i32 object_count, Ai2DObj **objects, i32 *immovable, f32 delta_time) {
    i32 index;
    i32 first_index;
    i32 second_index;
    i32 first_fixed;
    i32 second_fixed;
    Ai2DObj *first;
    Ai2DObj *second;
    nuvec_s difference;
    f32 radius;
    f32 minimum;
    for (index = 0; index < object_count; ++index) {
        first = objects[index];
        first->ai->antinode_timer -= delta_time;
        if (first->ai->antinode_timer < 0.0f) {
            first->ai->antinode_timer = 0.0f;
        }
    }
    for (first_index = 0; first_index < object_count - 1; ++first_index) {
        first = objects[first_index];
        for (second_index = first_index + 1; second_index < object_count; ++second_index) {
            second = objects[second_index];
            radius = first->ai->mover_height + second->ai->mover_height;
            difference.x = first->ai->position_x - second->ai->position_x;
            if (difference.x > radius || (minimum = -radius) > difference.x) {
                continue;
            }
            difference.z = first->ai->position_z - second->ai->position_z;
            if (difference.z > radius || difference.z < minimum) {
                continue;
            }
            if (first->min_y > second->max_y || second->min_y > first->max_y) {
                continue;
            }
            if (first->collision_link == second || second->collision_link == first) {
                continue;
            }
            if (immovable != NULL) {
                first_fixed = immovable[first_index];
                second_fixed = immovable[second_index];
            } else {
                first_fixed = 0;
                second_fixed = 0;
            }
            if (first->flags_low & 0x80) {
                first_fixed = 1;
            }
            if (second->flags_low & 0x80) {
                second_fixed = 1;
            }
            if (second->priority < first->priority) {
                first_fixed = 1;
            } else if (second->priority > first->priority) {
                second_fixed = 1;
            } else {
                continue;
            }
            if (first_fixed && second_fixed) {
                continue;
            }
            if (!(NuFsqrt(difference.x * difference.x + difference.z * difference.z) < radius)) {
                continue;
            }
            difference.y = 0.0f;
            if (first_fixed) {
                if (first->priority > second->resolved_priority) {
                    second->resolved_priority = first->priority;
                    difference.x = -difference.x;
                    difference.z = -difference.z;
                    CreatureInteractionOrbit(second, &difference, first, radius);
                }
            } else if (second_fixed) {
                if (second->priority > first->resolved_priority) {
                    first->resolved_priority = second->priority;
                    CreatureInteractionOrbit(first, &difference, second, radius);
                }
            } else {
                first->resolved_priority = second->priority;
                difference.x = -difference.x;
                difference.z = -difference.z;
                CreatureInteractionOrbit(second, &difference, first, radius);
            }
            if (first->ai->antinode_timer > g_unk0096f780 && second->ai->antinode_timer > g_unk0096f780) {
                if (first->ai->antinode_timer > second->ai->antinode_timer) {
                    second->ai->antinode_timer = first->ai->antinode_timer;
                    second->ai->clockwise = first->ai->clockwise;
                } else {
                    first->ai->antinode_timer = second->ai->antinode_timer;
                    first->ai->clockwise = second->ai->clockwise;
                }
            } else if (second->ai->antinode_timer > g_unk0096f780) {
                first->ai->antinode_timer = second->ai->antinode_timer;
                first->ai->clockwise = second->ai->clockwise;
            } else if (first->ai->antinode_timer > 0.0f) {
                second->ai->antinode_timer = first->ai->antinode_timer;
                second->ai->clockwise = first->ai->clockwise;
            }
            if ((first->motion_flags ^ second->motion_flags) & 1) {
                first->ai->draws_attention = 1;
                second->ai->draws_attention = 1;
            }
        }
    }
    FUN_0067f990(system, object_count, objects, immovable);
}

struct Ai445Entry {
    char pad0[0xe];
    u8 b0e;
};

struct Ai445Obj {
    u8 gap0[0x190 - 0x0];
    f32 x190;
    f32 y194;
    f32 z198;
    u8 gap19c[0x246 - 0x19c];
    u16 u246;
    u8 gap248[0x3a4 - 0x248];
    f32 x3a4;
    f32 y3a8;
    f32 z3ac;
    u8 gap3b0[0x3ec - 0x3b0];
    i32 f3ec;
    u8 f3f0;
    u8 gap3f1[0x1530 - 0x3f1];
    Ai445Entry *p1530;
};

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter);
extern "C++" i32 FUN_005c5990(Ai445Obj *p, u8 v);
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;
extern "C++" Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, Ai445Obj *p, i32 id, u8 a, u8 b,
                                      i32 (*cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8));

struct Ai445World {
    u8 gap0[0x4750 - 0x0];
    void *tbl;
};

// from lb1 legogame/gameai_unk.cpp
static i32 FUN_00441d80(Ai445Obj *o) {
    GameObjectSetCanUse((GameObject_s *)o, 0, 6, 0, 1.0f);
    NUVEC d;
    d.x = o->x3a4 - o->x190;
    d.y = 0.0f;
    d.z = o->z3ac - o->z198;
    f32 mag = NuVecMag(&d);
    if (o->p1530 != 0) {
        i32 r = FUN_005c5990(o, 2);
        if (r == 0) {
            o->p1530 = 0;
        }
    }
    if (o->p1530 == 0) {
        o->p1530 = FUN_005c58f0((Unk5e2220Table *)((Ai445World *)WORLD)->tbl, o, o->f3ec, o->f3f0, 2, 0);
    }
    i32 c;
    if ((o->p1530 != NULL) ? o->p1530->b0e : 0) {
        c = o->f3f0;
    } else {
        c = o->f3f0 == 0;
    }
    NUVEC v;
    v.x = c ? mag : -mag;
    v.y = 0.0f;
    v.z = 0.0f;
    NuVecRotateY(&d, &v, o->u246);
    o->x3a4 = d.x + o->x190;
    o->y3a8 = o->y194;
    o->z3ac = d.z + o->z198;
    return 1;
}

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern u32 g_unk00935634;
extern u32 g_unk00acc314;

struct AIPATHCNX_s {                 // size 0x28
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
    u32 unknown_24;                  // 0x24
};

struct AIPATHROUTE_s {     // size 0x28
    char *name;            // 0x00
    u8 *node_routes;       // 0x04
    u8 *node_directions;   // 0x08
    u8 *exit_nodes;        // 0x0c
    u8 route_count;        // 0x10
    u8 exit_node_count;    // 0x11
    u8 pad_12[2];          // 0x12
    u8 **route_nodes;      // 0x14
    u32 character_mask[4]; // 0x18
};

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {    // size 0x4
    u8 node_index;           // 0x0
    u8 unknown_1;            // 0x1
    i16 special_route_index; // 0x2
};

struct AIPATH_s {                     // size 0xa8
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

// from lb1 legogame/gameai_unk.cpp
static i32 GameAIWallShuffle(GameObject_s *object) {
    nuvec_s wall_direction = {0.0f, 0.0f, 0.0f};
    nuvec_s lateral;
    nuvec_s ray;
    nuvec_s opposite;
    nuvec_s movement;
    f32 first_distance;
    f32 second_distance;
    f32 distance;
    f32 scale;
    u16 angle;
    u8 *other_node;
    u8 *node;

    object->flags1414 |= 0x10000;
    other_node = (u8 *)object->path->nodes + object->path_connection->node_indices[object->path_direction == 0] * 0x5c;
    node = (u8 *)object->path->nodes + object->path_connection->node_indices[object->path_direction] * 0x5c;
    if (object->b9db == 0x45) {
        angle = object->start_angle;
        wall_direction.x = 0.0f;
        wall_direction.y = 0.0f;
        wall_direction.z = 1.0f;
        NuVecRotateY(&wall_direction, &wall_direction, angle);
    } else {
        NuVecSub(&lateral, (nuvec_s *)(other_node + 4), (nuvec_s *)(node + 4));
        lateral.y = 0.0f;
        NuVecNorm(&lateral, &lateral);
        NuVecRotateY(&lateral, &lateral, 0x4000);
        opposite.x = -lateral.x;
        opposite.y = 0.0f;
        opposite.z = -lateral.z;
        ray = lateral;
        if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f) != 0) {
            first_distance = NuVecMag(&ray);
        } else {
            first_distance = 1e9f;
        }
        ray = opposite;
        if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f) != 0) {
            second_distance = NuVecMag(&ray);
        } else {
            second_distance = 1e9f;
        }
        if (first_distance < 1e9 || second_distance < 1e9) {
            if (second_distance > first_distance) {
                wall_direction = lateral;
            } else {
                wall_direction = opposite;
            }
        }
        angle = (u16)NuAtan2D(wall_direction.x, wall_direction.z);
    }
    movement.x = (*(nuvec_s *)((u8 *)(object) + 0x3a4)).x - object->position.x;
    movement.y = 0.0f;
    movement.z = (*(nuvec_s *)((u8 *)(object) + 0x3a4)).z - object->position.z;
    distance = NuVecMag(&movement);
    if (distance > ai_moveradius) {
        scale = ai_moveradius / distance;
        scale = scale * 2.0;
        NuVecScale(&movement, &movement, scale);
    }
    NuVecRotateY(&movement, &movement, -angle);
    movement.z = 0.0f;
    NuVecRotateY(&movement, &movement, angle);
    NuVecScale(&wall_direction, &wall_direction, ai_moveradius);
    NuVecAdd(&movement, &movement, &wall_direction);
    (*(nuvec_s *)((u8 *)(object) + 0x3a4)).x = object->position.x + movement.x;
    (*(nuvec_s *)((u8 *)(object) + 0x3a4)).y = object->position.y;
    (*(nuvec_s *)((u8 *)(object) + 0x3a4)).z = object->position.z + movement.z;
    return 1;
}

struct CLIMBSLOT_s {
    f32 impact_x; // 0x00
    u8 pad4[0x8 - 0x4];
    f32 impact_z;                  // 0x08
    f32 normal_x;                  // 0x0c
    f32 normal_z;                  // 0x10
    struct CLIMBCNX_s *connection; // 0x14
};

struct CLIMBNODE_s {
    u8 pad0[4];
    nuvec_s position; // 0x04
    u8 pad10[0x5c - 0x10];
};

struct CLIMBPATH_s {
    u8 pad0[0x7c];
    CLIMBNODE_s *nodes; // 0x7c
};

struct CLIMBSPLINE_s {
    i16 length; // 0x00
    u8 pad2[0x8 - 0x2];
    nuvec_s *pts; // 0x08
};

struct CLIMBCNX_s {
    u8 pad0[0x10];
    u8 node_indices[2]; // 0x10
};

struct CLIMBOBJ_s {
    u8 pad0[0x60];
    f32 f60; // 0x60
    u8 pad64[0x80 - 0x64];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x394 - 0x8c];
    nuvec_s goal;     // 0x394
    f32 f3a0;         // 0x3a0
    nuvec_s goal_3a4; // 0x3a4
    u8 pad3b0[0x3e8 - 0x3b0];
    CLIMBPATH_s *path;      // 0x3e8
    CLIMBCNX_s *connection; // 0x3ec
    u8 direction;           // 0x3f0
    u8 pad3f1[0x14dc - 0x3f1];
    CLIMBSPLINE_s **spline; // 0x14dc
    u8 pad14e0[0x1558 - 0x14e0];
    CLIMBSLOT_s *climb; // 0x1558
};

CLIMBSLOT_s *FindClimbObject(void *system, CLIMBCNX_s *connection);
f32 FUN_00638800(CLIMBSPLINE_s *spline, nuvec_s *point, nuvec_s *nearest, i32 *point_1, i32 *point_2);

struct CLIMBWORLD_s {
    u8 pad0[0x4758];
    void *climb_sys; // 0x4758
};

// from lb1 legogame/gameai_unk.cpp
static void FUN_004422f0(CLIMBOBJ_s *o) {
    i32 near_a;
    i32 near_b;
    i32 near_from;
    nuvec_s *p;
    if (o->climb == NULL || o->climb->connection != o->connection) {
        o->climb = FindClimbObject(((CLIMBWORLD_s *)WORLD)->climb_sys, o->connection);
        return;
    }
    if (o->spline != NULL) {
        CLIMBNODE_s *an = &o->path->nodes[o->connection->node_indices[o->direction == 0]];
        CLIMBNODE_s *bn = &o->path->nodes[o->connection->node_indices[o->direction]];
        FUN_00638800(*o->spline, &an->position, NULL, &near_a, NULL);
        FUN_00638800(*o->spline, &bn->position, NULL, &near_b, NULL);
        FUN_00638800(*o->spline, &o->collision_position, NULL, &near_from, NULL);
        p = NULL;
        if (near_a > near_b) {
            if (near_from < (*o->spline)->length - 1) {
                p = &(*o->spline)->pts[near_from + 1];
            }
        } else if (near_from > 0) {
            p = &(*o->spline)->pts[near_from - 1];
        }
        if (p != NULL) {
            o->goal_3a4.x = p->x;
            o->goal_3a4.y = p->y;
            o->goal_3a4.z = p->z;
            o->f3a0 = 0.0f;
        }
    } else {
        nuvec_s *d = &o->goal;
        d->x = o->climb->normal_x + o->climb->impact_x;
        d->y = o->f60;
        d->z = o->climb->normal_z + o->climb->impact_z;
        o->f3a0 = 0.0f;
    }
}

void Unk_InlineUser_004422f0(CLIMBOBJ_s *o) {
    FUN_004422f0(o);
}

i32 Unk_InlineUser_00441f00(GameObject_s *object) {
    return GameAIWallShuffle(object);
}

i32 Unk_InlineUser_00441d80(Ai445Obj *o) {
    return FUN_00441d80(o);
}

void AiApplyMask(AiMaskOwner *owner) {
    AiMaskList *list = owner->list;
    if (list == 0) {
        return;
    }
    for (i32 i = 0; i < list->count; i++) {
        AiMaskGroup *g = list->groups[i];
        for (i32 j = 0; j < g->count; j++) {
            AiMaskEntry *e = &g->entries[j];
            e->cur0 = e->src0;
            if (g_aiMask != 0) {
                e->cur0 = ~g_aiMask & e->src0;
            }
            u32 v = e->src1;
            e->cur1 = v;
            if (g_aiMask != 0) {
                e->cur1 = ~g_aiMask & v;
            }
        }
        list = owner->list;
    }
}

struct Unk4467c0Area {
    char pad0[0x10];
    NUVEC pos;
    f32 w;
    f32 h;
    f32 d;
    i16 rot;
    u8 flags;
    char pad2b[0x40 - 0x2b];
};

struct Unk4467c0Sub {
    char pad0[0x244];
    Unk4467c0Area *areas;
};

struct Unk4467c0World {
    u8 gap0[0x2bc4 - 0x0];
    Unk4467c0Sub *sub;
};

struct Unk4467c0Obj {
    u8 gap0[0x5c - 0x0];
    NUVEC pos;
    u8 gap68[0x1f8 - 0x68];
    u32 f1f8;
    u32 f1fc;
    u8 gap200[0x257 - 0x200];
    u8 b257;
    u8 gap258[0x278 - 0x258];
    u64 mask;
    u8 gap280[0x14a8 - 0x280];
    f32 f14a8;
    u8 pad14ac[0x15b0 - 0x14ac];
};

struct Unk449f70Inner {
    u8 gap0[0xf0 - 0x0];
    u8 f0f0;
    u8 padf1[0x17a - 0xf1];
    u16 f17a;
};

struct Unk449f70Mid {
    char pad0[0x24];
    Unk449f70Inner *inner;
};

struct Unk449f70Obj {
    u8 gap0[0x54 - 0x0];
    Unk449f70Mid *mid;
    u8 gap58[0x1f8 - 0x58];
    u32 f1f8;
    u8 f1fc;
    u8 gap1fd[0x3c8 - 0x1fd];
    u8 f3c8;
    u8 gap3c9[0x15b0 - 0x3c9];
};

// from lb1 legogame/gameai_unk.cpp
static void GameAIUpdateArea(Unk4467c0Area *area) {
    i32 idx = area - ((Unk4467c0World *)WORLD)->sub->areas;
    area->flags &= 0xf8;
    Unk4467c0Obj *o = (Unk4467c0Obj *)(struct Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x1000)) {
            if (o->b257 != 0 && !(o->f14a8 > 0.0f) && !(o->f1fc & 0x80)) {
                continue;
            }
            NUVEC d;
            NuVecSub(&d, &o->pos, &area->pos);
            NuVecRotateY(&d, &d, -area->rot);
            if (d.x >= -area->w && (f64)d.y >= (f64)-0.1f && d.z >= -area->d && d.x <= area->w && d.y <= area->h && d.z <= area->d) {
                o->mask |= (u64)1 << idx;
                if (o->f1fc & 0x80) {
                    area->flags |= 1;
                }
                if (o->f1f8 & 1) {
                    area->flags |= 4;
                } else if (!(o->f1f8 & 4)) {
                    area->flags |= 2;
                }
            } else {
                o->mask &= ~((u64)1 << idx);
            }
        }
    }
}

struct Ai446990Path {
    u8 pad0[0x12];
    u16 connection_count; // 0x12
    u8 pad14[0x18 - 0x14];
    u32 updated_node_bits[8];    // 0x18
    u32 previous_inside_bits[8]; // 0x38
    u32 inside_bits[8];          // 0x58
    u8 pad78[0x7c - 0x78];
    u8 *nodes;       // 0x7c, stride 0x5c
    u8 *connections; // 0x80, stride 0x28, node indices at +0x10/+0x11
};

struct Ai446990PathSys {
    u8 count;
    u8 pad1[3];
    Ai446990Path **paths; // 0x4
};

struct Ai446990Sys {
    u8 pad0[0x21c];
    Ai446990PathSys *path_sys; // 0x21c
    u8 pad220[0x240 - 0x220];
    i32 area_count;  // 0x240
    AIAREA_s *areas; // 0x244
    u8 pad248[0x1690 - 0x248];
    u8 next_area_check; // 0x1690
};

struct AIPATHNODE_s {            // size 0x5c
    char *name;                  // 0x00
    NUVEC position;              // 0x04
    f32 radius;                  // 0x10
    f32 radius_squared;          // 0x14
    f32 min_height;              // 0x18
    f32 min_height_offset;       // 0x1c
    f32 max_height;              // 0x20
    f32 max_height_offset;       // 0x24
    u8 connection_count;         // 0x28
    u8 flags;                    // 0x29
    u8 has_special;              // 0x2a
    u8 runtime_flags;            // 0x2b
    i16 path_flags;              // 0x2c
    u8 distance_cache_nodes[2];  // 0x2e
    u8 special_route_index;      // 0x30
    u8 pad_31[3];                // 0x31
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

void NuMemCpy(void *destination, const void *source, u32 count);
void AIPathNodeUpdatePos(AISYS_s *system, AIPATH_s *path, AIPATHNODE_s *node);
extern f32 FRAMETIME;

// from lb1 legogame/gameai_unk.cpp
void GameAISysStartFrame(Ai446990Sys *system) {
    i32 path_index;
    i32 connection_index;
    i32 script_index;
    Ai446990Path *path;
    u8 *connection;
    AIPATHNODE_s *node;

    if (system == NULL || netclient != 0) {
        return;
    }
    if (system->path_sys != NULL) {
        for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
            memset(system->path_sys->paths[path_index]->updated_node_bits, 0, 0x20);
            NuMemCpy(system->path_sys->paths[path_index]->previous_inside_bits, system->path_sys->paths[path_index]->inside_bits, 0x20);
            memset(system->path_sys->paths[path_index]->inside_bits, 0, 0x20);
        }
        for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
            for (connection_index = 0; connection_index < system->path_sys->paths[path_index]->connection_count; ++connection_index) {
                path = system->path_sys->paths[path_index];
                connection = path->connections + connection_index * 0x28;
                node = (AIPATHNODE_s *)(system->path_sys->paths[path_index]->nodes + connection[0x10] * 0x5c);
                if (node->has_special != 0) {
                    AIPathNodeUpdatePos((AISYS_s *)system, (AIPATH_s *)system->path_sys->paths[path_index], node);
                }
                path = system->path_sys->paths[path_index];
                node = (AIPATHNODE_s *)(path->nodes + connection[0x11] * 0x5c);
                if (node->has_special != 0) {
                    AIPathNodeUpdatePos((AISYS_s *)system, (AIPATH_s *)path, node);
                }
            }
        }
    }
    if (system->next_area_check < system->area_count) {
        GameAIUpdateArea((Unk4467c0Area *)&system->areas[system->next_area_check]);
        ++system->next_area_check;
        if (system->next_area_check >= system->area_count) {
            system->next_area_check = 0;
        }
    }
    for (script_index = 0; script_index < WORLD->processor_count; ++script_index) {
        u8 *processor = WORLD->processors + script_index * 0xdc;
        if ((processor[0x60] & 2) == 0) {
            AIScriptProcess((AISYS_s *)system, NULL, NULL, (AISCRIPTPROCESS_s *)(processor + 0x10), FRAMETIME);
        }
    }
}

void Unk_InlineUser_00442590(Unk4467c0Area *area) {
    GameAIUpdateArea(area);
}
struct Unk445de0Obj;
struct WORLDINFO_s;

i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
    NUVEC local_position;
    if (area == NULL || position == NULL) {
        return 0;
    }

    NuVecSub(&local_position, position, &area->position);
    NuVecRotateY(&local_position, &local_position, -area->rotation);

    return local_position.x + tolerance >= -area->half_width && local_position.y + tolerance >= -0.1f &&
           local_position.z + tolerance >= -area->half_depth && local_position.x - tolerance <= area->half_width &&
           local_position.y - tolerance <= area->height && local_position.z - tolerance <= area->half_depth;
}

struct CharRangeView {
    u8 pad0[0xa0 - 0x0];
    f32 view_range;      // 0xa0
    f32 hear_distance;   // 0xa4
    f32 max_view_height; // 0xa8
    f32 min_view_height; // 0xac
};

struct CharNameView {
    char pad0[0xc];
    char *name;
    char pad10[0x24 - 0x10];
    CharRangeView *range; // 0x24
    char pad28[0x48 - 0x28];
};

struct CharModelView {
    char pad0[4];
    void *hierarchy;
    char pad8[0x6c - 8];
};

struct CharSysNameView {
    i32 count;
    char pad4[0x18 - 4];
    CharModelView *models; // 0x18
    i16 *model_index;      // 0x1c
    CharNameView *chars;   // 0x20
};

extern "C" CharSysNameView *apicharsys;

char FindStoryCharByName(char *name) {
    if (NuStrICmp(name, "Everyone") == 0) {
        return 0x40;
    }
    if (CurrentStoryCList != NULL) {
        i32 i = 0;
        while (CurrentStoryCList[i].model_id != -1 && i < 0x40) {
            if (NuStrICmp(name, apicharsys->chars[CurrentStoryCList[i].model_id].name) == 0) {
                return (char)i;
            }
            i++;
        }
    }
    return -1;
}

// from saga-pc legogame/gameai.cpp (LevelCharacterName)
extern char *g_unk0090d524[];

// from lb1 legogame/aiconditions_unk.cpp
static i32 IsSpecialRouteCharacterSkipped(char *name) {
    for (i32 i = 0; g_unk0090d524[i] != NULL; ++i) {
        if (NuStrICmp(name, g_unk0090d524[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

extern char *g_unk0090d524[];
extern SuitRouteList *g_itemTable;

// from lb1 batman/gameai_unk.cpp
char SpecialRouteCharacterTypeID(char *name) {
    i32 skipped = 0;
    if (NuStrICmp(name, "Everyone") == 0) {
        return 0x40;
    }
    if (g_itemTable->items != NULL) {
        for (i32 suit = 0; suit < g_itemTable->count; ++suit) {
            if (NuStrICmp(name, g_itemTable->items[suit].name) == 0) {
                return (char)suit;
            }
        }
    }
    if (CurrentStoryCList != NULL) {
        i32 route = 0;
        while (CurrentStoryCList[route].model_id != -1 && route < 0x40) {
            if (IsSpecialRouteCharacterSkipped(((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name)) {
                ++skipped;
            } else {
                if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name) == 0) {
                    return (char)(route + 10);
                }
                ++route;
            }
        }
    }
    return -1;
}

i32 Unk_InlineUser_00442bb0(char *a, char *b, char *c) {
    return IsSpecialRouteCharacterSkipped(a) + IsSpecialRouteCharacterSkipped(b) + IsSpecialRouteCharacterSkipped(c);
}

char *FUN_00442d90(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL && CurrentStoryCList[index].model_id != -1) {
        return apicharsys->chars[CurrentStoryCList[index].model_id].name;
    }
    return NULL;
}

// from lb1 legogame/gameai_unk.cpp
char *FUN_00442de0(u8 id) {
    i32 skipped = 0;
    if (id != 0xff) {
        if (g_itemTable->items != NULL && id < g_itemTable->count) {
            return g_itemTable->items[id].name;
        }
        i32 route = 0;
        while (CurrentStoryCList[route + skipped].model_id != -1 && route + skipped < 0x40) {
            if (IsSpecialRouteCharacterSkipped(((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name)) {
                ++skipped;
            } else {
                if (10 + route == id) {
                    return ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name;
                }
                ++route;
            }
        }
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp
extern "C" i32 LevelCharacterGlobalID(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL) {
        return CurrentStoryCList[index].model_id;
    }
    return -1;
}

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

struct CharItemsView {
    u8 pad0[0x16e - 0x0];
    i16 items[5];
};

struct CharItemsEntry {
    char pad0[0x24];
    CharItemsView *data;
    char pad28[0x48 - 0x28];
};

struct CharItemsSys {
    char pad0[0x20];
    CharItemsEntry *chars;
};

// from lb1 legogame/gameai_unk.cpp
// Name of one of a character's items (the item type starts with its name).
const char *FUN_00442f30(i32 charidx, i16 item) {
    if (item == -1) {
        return "NONE";
    }
    if (charidx < CHARCOUNT && item < 5) {
        const char *name =
            (const char *)PlayerItemType_Get005d2350(((CharItemsSys *)(CharSysNameView *)apicharsys)->chars[charidx].data->items[item]);
        if (name != NULL) {
            return name;
        }
    }
    return NULL;
}

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

// from lb1 legogame/gameai_unk.cpp
i16 FindCharItemByName(i32 charidx, const char *name) {
    if (NuStrICmp("NONE", name) == 0) {
        return -1;
    }
    if (charidx < CHARCOUNT && name != NULL) {
        i16 i = 0;
        do {
            const char *temp4 =
                (const char *)PlayerItemType_Get005d2350(((CharItemsSys *)(CharSysNameView *)apicharsys)->chars[charidx].data->items[i]);
            if (NuStrICmp(name, temp4) == 0) {
                return i;
            }
            i++;
        } while (i < 5);
    }
    return 0;
}

extern "C" i32 StartupGameFlag0;

struct Unk443050Character {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

struct Unk443050CharSys {
    i32 count; // 0x00
    u8 pad4[0x20 - 0x4];
    Unk443050Character *characters; // 0x20
};

i32 FUN_00443050(char *name) {
    i32 i;
    if (StartupGameFlag0 != 0) {
        char *aliases[][2] = {
            {"GermanGoon_Cairo", "EnemyGoon_Cairo"},
            {"Arab_Digger", "Desert_Digger"},
            {"Arab_Masked", "Desert_Masked"},
            {"Arab_Monkeyman", "Desert_MonkeyMan"},
            {"Arab_Swordsman", "Desert_Swordsman"},
            {"Salah_Arab", "Salah_Desert"},
            {"IndianaJones_Arab", "IndianaJones_Disguised"},
            {"indianajones_GermanArmy", "indianajones_EnemyArmy"},
            {NULL, NULL},
        };
        for (i = 0; aliases[i][0] != NULL && aliases[i][1] != NULL; ++i) {
            if (NuStrICmp(aliases[i][0], name) == 0) {
                return FUN_00443050(aliases[i][1]);
            }
        }
    }
    for (i = 0; i < ((Unk443050CharSys *)apicharsys)->count; ++i) {
        if (NuStrICmp(name, ((Unk443050CharSys *)apicharsys)->characters[i].file) == 0) {
            return i;
        }
    }
    return -1;
}
struct GameObject_s;

char *FUN_004431d0(i32 id) {
    if (id != -1 && id < apicharsys->count) {
        return apicharsys->chars[id].name;
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterHGobj)
void *FUN_00443200(i32 id) {
    if (id != -1) {
        i16 model = apicharsys->model_index[id];
        if (model != -1) {
            return apicharsys->models[model].hierarchy;
        }
    }
    return NULL;
}
struct GameObject_s;
struct nuvec_s;
struct AISYS_s;
struct GoalSpeedObj;

struct GameObject_s;
struct AISYS_s;

i32 GameAIActionParseSpeed(char *, u8 *);

struct Unk443e30Slot {
    NULISTLNK links; // 0x0
    u8 pad8[0xa8 - 0x8];
};

struct Unk443e30View {
    i32 capacity;               // 0x0
    Unk443e30Slot *controllers; // 0x4
    NULISTHDR available;        // 0x8
    NULISTHDR active;           // 0x10
};

void AIPathCnxControlSysReset(Unk443e30View *system);

extern "C++" void *NuSpecialGetInstAnim(void *sp);
struct Giz00485520;

i32 GizForce_Complete(Giz00485520 *g);
struct Unklb1x_448_a10Obj;

struct Unk448a10Api {
    Unklb1x_448_a10Obj *owner; // 0x0
};

struct Unklb1x_448_a10Obj {
    char pad0[0x80];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 flags_1fc; // 0x1fc
    char pad200[0x374 - 0x200];
    Unk448a10Api *opponent; // 0x374
    char pad378[0x1414 - 0x378];
    u8 pad1414[2];
    u8 flags_1416; // 0x1416 bit 0 = use one-at-once
    char pad1417[0x15c8 - 0x1417];
    u8 slot;
    char pad15c9[0x1648 - 0x15c9];
};

// TCS layout, from saga-pc nu2api/nucore/nulist.h
typedef struct ai_control_slot_s { // size 0xa8
    NULISTLNK links;               // 0x00
    u8 unknown_08[0xa0];           // 0x08
} AI_CONTROL_SLOT;

// TCS layout, from saga-pc legoapi/ai/core/gameai.h
typedef struct ai_control_system_s { // size 0x18
    i32 capacity;                    // 0x00
    AI_CONTROL_SLOT *controllers;    // 0x04
    NULISTHDR available;             // 0x08
    NULISTHDR active;                // 0x10
} AI_CONTROL_SYSTEM;

void AIPathCnxControlSysReset(AI_CONTROL_SYSTEM *);

struct Unk445de0Inner {
    char pad0[0x13c];
    u8 f13c;
    char pad13d[0x1d8 - 0x13d];
    u16 f1d8;
};

struct Unk445de0Mid {
    char pad0[0x24];
    Unk445de0Inner *inner;
};

struct Unk445de0Obj {
    char pad0[0x54];
    Unk445de0Mid *mid;
    char pad58[0x1f8 - 0x58];
    u32 f1f8;
    u8 f1fc;
    char pad1fd[0x3c8 - 0x1fd];
    u8 f3c8;
    char pad3c9[0x1648 - 0x3c9];
};

i32 GameAIActionParseSpeed(char *str, u8 *out);

struct GoalSpeedGameChar {
    u8 pad0[0x50 - 0x0];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    f32 run_speed;    // 0x58
};

struct GoalSpeedCharData {
    u8 pad0[0x24];
    GoalSpeedGameChar *game_character; // 0x24
};

struct GoalSpeedAI {
    u8 pad0[0x13f];
    u8 goal_speed_mode; // 0x13f
};

struct GoalSpeedObj {
    u8 pad0[4];
    GoalSpeedAI *ai; // 0x4
    u8 pad8[0x54 - 8];
    GoalSpeedCharData *character_data; // 0x54
};

// Local views for GameAIProcess (offsets from the disassembly).
struct GameAIPad {
    void *bound_pad;     // 0x0
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    i32 left_held;       // 0xc
    i32 left_pressed;    // 0x10
    i32 left_previous;   // 0x14
    i32 right_held;      // 0x18
    i32 right_pressed;   // 0x1c
    i32 right_previous;  // 0x20
    u8 pad24[4];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x5a - 0x2c];
    u8 runtime_flags; // 0x5a
};

struct GameAICharacter {
    u8 pad0[0x50 - 0x0];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    u8 pad58[0xf0 - 0x58];
    u32 flags_13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags_148; // 0xf8
    u32 flags_14c; // 0xfc
};

struct GameAICharacterData {
    u8 pad0[4];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 8];
    GameAICharacter *game_character; // 0x24
};

struct GameAIConnection {
    u32 traversal_flags[2];          // 0x0, per direction
    u32 original_traversal_flags[2]; // 0x8
    u8 pad10[4];
    u16 route_mask; // 0x14
};
struct GameAIObj;

struct GameAIPacket {
    u8 pad0[0xd4];
    GameAIObj *nearest_opponent;         // 0xd4
    f32 nearest_opponent_metric;         // 0xd8
    GameAIObj *pending_nearest_opponent; // 0xdc
    f32 pending_nearest_metric;          // 0xe0
    GameAIObj *opponent;                 // 0xe4
    f32 opponent_metric;                 // 0xe8
    GameAIObj *pending_opponent;         // 0xec
    f32 pending_opponent_metric;         // 0xf0
    u8 padf4[0x108 - 0xf4];
    f32 movement_destination_y; // 0x108
    u8 pad10c[0x120 - 0x10c];
    f32 mover_height; // 0x120
    u8 pad124[0x139 - 0x124];
    u8 path_update_flag; // 0x139
    u8 pad13a[0x13c - 0x13a];
    u8 current_route; // 0x13c
    u8 next_route;    // 0x13d
    u8 pad13e[0x15c - 0x13e];
    GameAIConnection *connection; // 0x15c
    u8 direction;                 // 0x160
    u8 pad161[0x166 - 0x161];
    u8 path_flags; // 0x166
    u8 pad167[0x1b8 - 0x167];
    nuvec_s fallback_destination; // 0x1b8
    u8 pad1c4[0x1c8 - 0x1c4];
    f32 movement_parameter; // 0x1c8
    u8 pad1cc[0x1f0 - 0x1cc];
    u32 flags;            // 0x1f0
    u32 navigation_flags; // 0x1f4
    u8 pad1f8[0x1fc - 0x1f8];
    u32 capabilities; // 0x1fc
    u32 frame_state;  // 0x200
};

struct GameAIObj {
    GameAIObj *owner; // 0x00, the object itself
    GameAIPacket *ai; // 0x04
    u8 pad8[0x54 - 0x8];
    GameAICharacterData *character_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    u8 pad98[0x1b4 - 0x98];
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0x1d8 - 0x1c0];
    f32 respawn_timer; // 0x1d8
    u8 pad1dc[0x1f8 - 0x1dc];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x240 - 0x200];
    f32 ai_visibility_extension; // 0x240
    u8 pad244[0x246 - 0x244];
    u16 movement_angle; // 0x246
    u8 pad248[0x24a - 0x248];
    i16 supporting_platform_id; // 0x24a
    i8 player_index;            // 0x24c
    u8 ground_flags;            // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x259 - 0x258];
    u8 object_id; // 0x259
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;          // 0x25e
    u16 resolved_collision_priority; // 0x260
    u8 pad262[0x270 - 0x262];
    u64 awareness; // 0x270
    u8 pad278[0x290 - 0x278];
    GameAIPacket ai_packet; // 0x290
    u8 pad494[0x9c5 - 0x494];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x9c7 - 0x9c6];
    i8 context_variant; // 0x9c7
    u8 pad9c8[0x9d5 - 0x9c8];
    u8 tag_flags; // 0x9d5
    u8 pad9d6[0x10d8 - 0x9d6];
    nuvec_s camera_screen_position; // 0x10d8
    u8 pad10e4[0x1114 - 0x10e4];
    GameAIPad *pad; // 0x1114
    u8 pad1118[0x112c - 0x1118];
    char *item; // 0x112c
    u8 pad1130[0x1140 - 0x1130];
    void *takeover_source; // 0x1140
    u8 pad1144[0x11f4 - 0x1144];
    f32 input_toggle_hold_time; // 0x11f4
    u8 pad11f8[0x1238 - 0x11f8];
    f32 ai_hop_timer; // 0x1238
    u8 plb1x_ad1_278[0x127c - 0x1278];
    f32 timer_127c; // 0x1240
    u8 pad1244[0x1288 - 0x1244];
    u32 flags_130c; // 0x1288
    u8 pad128c[0x1298 - 0x128c];
    u8 jump_variant_state; // 0x1298
    u8 weapon_draw_state;  // 0x1299
    u8 pad129a[0x12cc - 0x129a];
    nuvec_s script_target_position;          // 0x12cc
    nuvec_s previous_script_target_position; // 0x12d8
    u8 pad12e4[0x1320 - 0x12e4];
    GameAIObj *script_fire_target; // 0x1320
    u8 pad1324[0x132c - 0x1324];
    void *context_target_position; // 0x132c
    u8 pad1330[0x1338 - 0x1330];
    u64 excluded_opponents; // 0x1338
    void *alert_target;     // 0x1340
    f32 alert_timer;        // 0x1344
    u8 pad1348[0x1370 - 0x1348];
    u32 flags_140c;       // 0x1370
    u32 flags_1410;       // 0x1374
    u32 flags_1414;       // 0x1378
    u32 flags_1418;       // 0x137c
    void *can_use_object; // 0x1380
    u8 use_action;        // 0x1384
    u8 use_action_frames; // 0x1385
    u8 pad1386[0x1388 - 0x1386];
    f32 use_action_parameter; // 0x1388
    u32 route_frame_state;    // 0x138c
    u8 pad1390[0x14a8 - 0x1390];
    f32 invulnerable_timer; // 0x14a8
    u8 pad14ac[0x14d8 - 0x14ac];
    Ai445230Data *disguise; // 0x14d8
    u8 pad14dc[0x14f6 - 0x14dc];
    u8 route_start_index; // 0x14f6
    u8 pad14f7[0x150c - 0x14f7];
    i16 id;                 // 0x150c
    i16 route_character_id; // 0x150e
    i16 route_item_index;   // 0x1510
    u8 pad1512[0x151a - 0x1512];
    u8 ai_frame_event; // 0x151a
    u8 pad151b[0x1528 - 0x151b];
    u8 helper_retry_delay; // 0x1528
    u8 pad1529[0x152d - 0x1529];
    u8 route_search_index; // 0x152d
    u8 pad152e[0x1548 - 0x152e];
    GameAIObj *opponent; // 0x1548
    u8 pad154c[0x155c - 0x154c];
    f32 ai_elapsed_time; // 0x155c
    u8 pad1560[0x1580 - 0x1560];
    void *active_trigger_set; // 0x1580
    u8 pad1584[0x15b0 - 0x1584];
};

struct GameAILevel {
    u8 pad0[0x64];
    u32 flags_64; // 0x64
    u8 pad68[0xde - 0x68];
    u8 raycast_step; // 0xde
};

struct GameAIWorld {
    u8 pad0[0x12c - 0x0];
    GameAILevel *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    struct APIDEBRISSYS_s *game_debris_sys; // 0x138
    u8 pad13c[0x29a0 - 0x13c];
    struct APIOBJECTSYS_s *object_sys; // 0x29a0
    u8 pad29a4[0x2bc4 - 0x29a4];
    struct AISYS *ai_sys; // 0x2bc4
    u8 pad2bc8[0x4754 - 0x2bc8];
    char *ai_trigger_set; // 0x4754
    u8 pad4758[0x4798 - 0x4758];
    struct GIZTURRETSYS_s *giz_turret_sys; // 0x4798
};

#define GAME_AI_WORLD ((GameAIWorld *)WORLD)
#define GAME_AI_PLAYER(index) ((GameAIObj *)Player[index])

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

struct GIZFORCE_s {
    u8 pad0[0xa0];
    u32 runtime_flags; // 0xa0
};

#define GIZBUILDIT_BUILD_BUILT 2

#include "lb1/legogame/leveldata_unk.h"

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

i32 GizForce_Complete(GIZFORCE_s *force);
