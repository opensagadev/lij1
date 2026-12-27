// legogame/aiconditions_unk.cpp: ported from lb1 (tools/mapping/port.py).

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
// GLOBAL: LEGOINDY 0x0090d4e8
static i32 AtOnce_maxAttackers = 1;

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
    i16 model_id;                        // 0x0
    i16 count;                           // 0x2
} APICHARACTERMODELLIST;
// GLOBAL: LEGOINDY 0x00acc7bc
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

// GLOBAL: LEGOINDY 0x00aab1d8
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
    AiAlertObj *owner; // 0x0, the object itself
    AiAlertPacket *ai; // 0x4
    char pad8[0x54 - 8];

    struct {
        char pad0[4];
        u32 : 19;
        u32 untargetable : 1; // 0x4 bit 19
        u32 : 12;
        char pad8[0x24 - 8];

        struct {
            char pad0[0x13c];
            u32 flags;
        } *p;
    } *p54;

    char pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1f8 - 0x8c];
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 is_player : 1; // 0x1fc bit 7
            u32 : 4;
            u32 is_character : 1; // 0x1fc bit 12
            u32 : 19;
        };
    };

    char pad200[0x230 - 0x200];
    f32 view_distance;           // 0x230
    f32 hear_distance;           // 0x234
    f32 max_view_height;         // 0x238
    f32 min_view_height;         // 0x23c
    f32 ai_visibility_extension; // 0x240
    char pad244[0x259 - 0x244];
    u8 object_id; // 0x259
    char pad25a[0x270 - 0x25a];
    u64 awareness; // 0x270
    char pad278[0x9db - 0x278];
    u8 character_context; // 0x9db
    char pad9dc[0x13c8 - 0x9dc];
    u64 seen_opponents;       // 0x13c8
    u64 excluded_opponents;   // 0x13d0
    AiAlertObj *alert_target; // 0x13d8
    f32 alert_timer;          // 0x13dc
    char pad13e0[0x140c - 0x13e0];
    u32 : 15;
    u32 made_noise : 1; // 0x140c bit 15
    u32 : 12;
    u32 players_only : 1; // 0x140c bit 28
    u32 : 2;
    u32 sees_hidden : 1; // 0x140c bit 31
    u32 : 2;
    u32 prefers_players : 1; // 0x1410 bit 2
    u32 : 2;
    u32 cannot_be_seen : 1; // 0x1410 bit 5
    u32 : 26;
    char pad1414[4];
    u32 : 7;
    u32 shares_opponents : 1; // 0x1418 bit 7
    u32 : 24;
    char pad141c[0x15b0 - 0x141c];
    i16 id; // 0x15b0
    char pad15b2[0x15b6 - 0x15b2];
    i16 portal_room; // 0x15b6
    char pad15b8[0x15e8 - 0x15b8];
    AiAlertObj *forced_opponent; // 0x15e8
};

struct Unklb1x_443_cf0Obj {
    struct Inner {
        char pad0[0x140c];
        u32 f140c;
        char pad1410[0x1464 - 0x1410];
        f32 f1464;
        char pad1468[4];
        f32 f146c;
    };

    struct Mid {
        char pad0[0x24];

        struct {
            char pad0[0x14c];
            u32 f14c;
        } *p24;
    };

    Inner *p0;
    char pad4[0x54 - 4];
    Mid *p54;
    char pad58[0x1f8 - 0x58];
    u32 f1f8;
    u32 f1fc;
    char pad200[0x234 - 0x200];
    f32 f234;
    char pad238[0x259 - 0x238];
    u8 f259;
};

struct Unklb1x_443_cf0World {
    char pad0[0x29d0];

    struct {
        u32 a;
        u32 b;
        u64 mask;
    } *f29d0;
};

// GLOBAL: LEGOINDY 0x009bc370
extern i32 party_under_cover;
// The name the helpers below are recorded with; elsewhere it is WORLD.
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *g_unk00933e94;

struct AiSelectSys {
    char pad0[0x1691];
    u8 goody_idx;    // 0x1691
    i16 reset_flags; // 0x1692
};

struct AiSelectWorld {
    char pad0[0x29d0];

    struct {
        u32 f0;
        u32 f4;
        u64 line_of_sight[64]; // 0x8
    } *object_sys;             // 0x29d0

    char pad29d4[0x2ad8 - 0x29d4];
    u8 *rooms_visible_ptr; // 0x2ad8
};

#define AI_SELECT_WORLD ((AiSelectWorld *)g_unk00933e94)
// GLOBAL: LEGOINDY 0x00aae210
extern GameObject_s *player;
// GLOBAL: LEGOINDY 0x00aae214
extern GameObject_s *player2;
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];
// GLOBAL: LEGOINDY 0x009bbee0
extern i32 nbaddies_can_see_players;

struct Ai445230Data {
    u32 f0;
    u32 f4;
};

struct Ailb1x_445_230Obj {
    u8 pad0[0x54];
    Ai445230Data *data; // 0x54
    u8 pad58[0x1f8 - 0x58];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    u8 pad200[0x257 - 0x200];
    u8 dead; // 0x257
    u8 pad258;
    u8 object_id; // 0x259
    u8 pad25a[0x270 - 0x25a];
    u64 awareness; // 0x270
    u8 pad278[0x364 - 0x278];
    void *opponent;              // 0x364
    f32 opponent_metric;         // 0x368
    void *nearest_opponent;      // 0x36c
    f32 nearest_opponent_metric; // 0x370
    void *pending_nearest;       // 0x374
    f32 pending_nearest_metric;  // 0x378
    void *pending_opponent;      // 0x37c
    f32 pending_opponent_metric; // 0x380
    u8 pad384[0x480 - 0x384];
    u32 ai_flags; // 0x480
    u8 pad484[0x1158 - 0x484];
    void *takeover_source; // 0x1158
    u8 plb1x_ad1_15c[0x13c8 - 0x115c];
    u64 seen_opponents; // 0x13c8
    u8 pad13d0[0x13d8 - 0x13d0];
    void *alert_target; // 0x13d8
    u8 pad13dc[0x1410 - 0x13dc];
    u32 flags1410; // 0x1410
    u8 pad1414[0x1574 - 0x1414];
    Ai445230Data *disguise; // 0x1574
    u8 pad1578[0x1648 - 0x1578];
};

// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

struct Ai445Entry {
    char pad0[0xe];
    u8 b0e;
};

struct Ai445Obj {
    char pad0[0x190];
    f32 x190;
    f32 y194;
    f32 z198;
    char pad19c[0x246 - 0x19c];
    u16 u246;
    char pad248[0x3a4 - 0x248];
    f32 x3a4;
    f32 y3a8;
    f32 z3ac;
    char pad3b0[0x3ec - 0x3b0];
    i32 f3ec;
    u8 f3f0;
    char pad3f1[0x15d0 - 0x3f1];
    Ai445Entry *p15d0;
};

struct Ai445World {
    char pad0[0x4784];
    void *tbl;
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

i32 NuAngSub(i32 a, i32 b);

i32 NuAngAdd(i32 a, i32 b);
// GLOBAL: LEGOINDY 0x0096f778
extern f32 ai_moveradius;

// FUNCTION: LEGOINDY 0x004415f0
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

// GLOBAL: LEGOINDY 0x0096f780
extern f32 g_unk0096f780; // antinode_time

void FUN_0067f990(void *system, i32 count, Ai2DObj **objects, i32 *immovable);

// FUNCTION: LEGOINDY 0x00441780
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

struct WallShuffleConn {
    u8 pad0[0x10];
    u8 node_indices[2]; // 0x10
};

struct WallShufflePath {
    u8 pad0[0x7c];
    u8 *nodes; // 0x7c, stride 0x5c, position at +4
};

struct WallShuffleObj {
    u8 pad0[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x3a4 - 0x68];
    nuvec_s movement_position; // 0x3a4
    u8 pad3b0[0x3e8 - 0x3b0];
    WallShufflePath *path; // 0x3e8
    WallShuffleConn *conn; // 0x3ec
    u8 direction;          // 0x3f0
    u8 pad3f1[0x9ca - 0x3f1];
    u16 takeover_angle; // 0x9ca
    u8 pad9cc[0x9db - 0x9cc];
    u8 character_context; // 0x9db, 0x45 = wall shuffle
    u8 pad9dc[0x1414 - 0x9dc];
    u32 flags_1414; // 0x1414
};

typedef struct climb_slot_s {     // size 0x20
    nuvec_s normal;               // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

struct Ailb1x_446_470Node {
    char pad0[4];
    nuvec_s pos; // 0x4
    char pad10[0x5c - 0x10];
};

struct Ai446470Conn {
    char pad0[0x7c];
    Ailb1x_446_470Node *nodes; // 0x7c
};

struct Ailb1x_446_470Surf {
    i16 count; // 0x0
    char pad2[6];
    nuvec_s *verts; // 0x8
};

struct Ailb1x_446_470Obj {
    char pad0[0x60];
    f32 f60; // 0x60
    char pad64[0x80 - 0x64];
    nuvec_s pos; // 0x80
    char pad8c[0x394 - 0x8c];
    f32 f394, f398, f39c, f3a0;
    nuvec_s pos3a4; // 0x3a4
    char pad3b0[0x3e8 - 0x3b0];
    Ai446470Conn *conn; // 0x3e8
    struct AIPATHCNX *f3ec;
    u8 f3f0;
    char pad3f1[0x958 - 0x3f1];
    nuvec_s pos958; // 0x958
    char pad964[0x9db - 0x964];
    i8 b9db;
    char pad9dc[0x1578 - 0x9dc];
    Ailb1x_446_470Surf **surf; // 0x1578
    char pad157c[0x15f8 - 0x157c];
    CLIMB_SLOT *climb; // 0x15f8
};

struct Ailb1x_446_470World {
    char pad0[0x478c];
    CLIMB_SYSTEM *climb; // 0x478c
};

// FUNCTION: LEGOINDY 0x004424e0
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

struct Unklb1x_446_7c0Obj {
    char pad0[0x5c];
    NUVEC pos;
    char pad68[0x1f8 - 0x68];
    u32 f1f8;
    u32 f1fc;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x278 - 0x258];
    u64 mask;
    char pad280[0x1544 - 0x280];
    f32 f1544;
    char pad1548[0x1648 - 0x1548];
};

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

struct Unklb1x_446_7c0Sub {
    char pad0[0x244];
    Unk4467c0Area *areas;
};

struct Unklb1x_446_7c0World {
    char pad0[0x2bf8];
    Unklb1x_446_7c0Sub *sub;
};
struct Unk445de0Obj;
struct WORLDINFO_s;

struct Ailb1x_446_990Path {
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

struct Ailb1x_446_990PathSys {
    u8 count;
    u8 pad1[3];
    Ailb1x_446_990Path **paths; // 0x4
};

struct Ailb1x_446_990Sys {
    u8 pad0[0x21c];
    Ailb1x_446_990PathSys *path_sys; // 0x21c
    u8 pad220[0x240 - 0x220];
    i32 area_count;       // 0x240
    Unk4467c0Area *areas; // 0x244
    u8 pad248[0x1690 - 0x248];
    u8 next_area_check; // 0x1690
};

// FUNCTION: LEGOINDY 0x00442a00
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
    char pad0[0xf8];
    f32 view_range;      // 0xf8
    f32 hear_distance;   // 0xfc
    f32 max_view_height; // 0x100
    f32 min_view_height; // 0x104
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

// GLOBAL: LEGOINDY 0x00a8f1ac
extern CharSysNameView *apicharsys;

// FUNCTION: LEGOINDY 0x00442b20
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

struct SuitRouteRecord {
    u8 pad0[8];
    char *name; // 0x8
    u8 padc[0x50 - 0xc];
};

struct SuitRouteList {
    SuitRouteRecord *items;
    i32 count;
};

// from saga-pc legogame/gameai.cpp (LevelCharacterName)
extern char *g_unk0090d524[];

// from lb1 legogame/aiconditions_unk.cpp
// FUNCTION: LEGOINDY 0x00442bb0
static i32 IsSpecialRouteCharacterSkipped(char *name) {
    for (i32 i = 0; g_unk0090d524[i] != NULL; ++i) {
        if (NuStrICmp(name, g_unk0090d524[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

i32 Unk_InlineUser_00442bb0(char *a, char *b, char *c) {
    return IsSpecialRouteCharacterSkipped(a) + IsSpecialRouteCharacterSkipped(b) + IsSpecialRouteCharacterSkipped(c);
}

// FUNCTION: LEGOINDY 0x00442d90
char *FUN_00442d90(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL && CurrentStoryCList[index].model_id != -1) {
        return apicharsys->chars[CurrentStoryCList[index].model_id].name;
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x00442f00
extern "C" i32 LevelCharacterGlobalID(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL) {
        return CurrentStoryCList[index].model_id;
    }
    return -1;
}
struct GameObject_s;
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

struct UnkPlayerSlotView {
    u8 pad0[0x1416];
    u8 flags1416; // 0x1416
    u8 pad1417[0x15c8 - 0x1417];
    u8 player_index; // 0x15c8
};

struct UnkTargetView {
    u8 pad0[0x24c];
    u8 b24c; // 0x24c
};

struct CharItemsView {
    char pad0[0x1cc];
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

// FUNCTION: LEGOINDY 0x004431d0
char *FUN_004431d0(i32 id) {
    if (id != -1 && id < apicharsys->count) {
        return apicharsys->chars[id].name;
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterHGobj)
// FUNCTION: LEGOINDY 0x00443200
void *FUN_00443200(i32 id) {
    if (id != -1) {
        i16 model = apicharsys->model_index[id];
        if (model != -1) {
            return apicharsys->models[model].hierarchy;
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00443600
NUVEC *FUN_00443600(char *ctx, char *obj) {
    if (ctx == NULL || obj == NULL) {
        return NULL;
    }
    u8 idx = *(u8 *)(obj + 0x138);
    if (idx == 0xff) {
        return NULL;
    }
    if ((*(u32 *)(obj + 0x1f4) & 8) == 0) {
        char *e = *(char **)(ctx + 0x224) + idx * 0xa8;
        u8 b = *(u8 *)(obj + 0x149);
        NUVEC v;
        v.x = (f32)((b + 1) / 2) * *(f32 *)(e + 0x5c);
        if (b & 1) {
            v.x = -v.x;
        }
        v.y = 0.0f;
        v.z = (f32) * (u8 *)(obj + 0x14a) * -*(f32 *)(e + 0x60);
        NuVecRotateY(&v, &v, *(i32 *)(e + 0x2c));
        NuVecAdd((NUVEC *)(obj + 0xf8), &v, (NUVEC *)(e + 0x20));
        *(u32 *)(obj + 0x1f4) |= 8;
    }
    return (NUVEC *)(obj + 0xf8);
}

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

// FUNCTION: LEGOINDY 0x00443710
void FUN_00443710(char *obj, i32 version) {
    char tag[8];
    VARIPTR cursor;
    i32 i, j, k;
    if (version <= 11 && *(u8 **)(obj + 0x21c) != NULL) {
        for (i = 0; i < **(u8 **)(obj + 0x21c); i++) {
            char *ent = (*(char ***)(*(char **)(obj + 0x21c) + 4))[i];
            for (j = 0; j < *(u16 *)(ent + 0x12); j++) {
                i32 *slot = (i32 *)(*(char **)(ent + 0x80) + j * 0x28);
                for (k = 0; k < 2; k++) {
                    slot[k] = 0;
                    slot[k + 2] = 0;
                }
            }
        }
    }
    i32 len = EdFileReadChar();
    if (len != 0 && len <= 8) {
        EdFileRead(tag, len);
        if (NuStrICmp(tag, "LEGO") == 0) {
            EdFileReadInt();
            *(void **)(obj + 0x1694) = AISysBufferAlloc(&cursor, (VARIPTR *)(obj + 4), 4);
        }
    }
}
struct GameObject_s;
struct nuvec_s;
struct AISYS_s;

i32 EquivalentObject_Find(WORLDINFO_s *world, nuhspecial_s *special);

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x00443ae0
i32 GameFindAlternativeSpecialObject(AISYS_s *system, nuhspecial_s *special) {
    return EquivalentObject_Find(WorldInfo_CurrentlyActive(), special);
}

struct Unklb1x_447_c70Obj {
    char pad0[0x1fc];
    u32 flags; // 0x1fc
    char pad200[0x257 - 0x200];
    u8 dead; // 0x257
    char pad258[0x3ce - 0x258];
    u8 reset_mode; // 0x3ce
    char pad3cf[0x1544 - 0x3cf];
    f32 invulnerable_timer; // 0x1544
    char pad1548[0x1648 - 0x1548];
};

struct UnkAIResetView {
    char pad0[0x418];
    u32 f418;
    char pad41c[0x15ca - 0x41c];
    u8 b15ca;
    u8 b15cb;
    char pad15cc[8];
    f32 f15d4;
    u32 f15d8;
};
struct GoalSpeedObj;

i32 GameFindAlternativeSpecialObject(AISYS_s *system, nuhspecial_s *special);
struct GameObject_s;
struct AISYS_s;

i32 GameAIActionParseSpeed(char *, u8 *);
struct NuListHdrView;
struct NuListLnkView;

void NuListAppend(NuListHdrView *list, NuListLnkView *node);

void NuListRemove(NuListHdrView *list, NuListLnkView *node);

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

void Batman_GameAISysInit(void);

void StarWars_GameAISysInit(void);

extern i32 StartupGameFlag1;

void Indy_GameAISysInit(void);

extern i32 StartupGameFlag0;

extern void (*AIPathCnxHelperSysInitFn)(struct WORLDINFO_s *);

// FUNCTION: LEGOINDY 0x00443b70
void GameAISysSetGame(void) {
    AIPathCnxHelperSysInitFn = NULL;
    if (StartupGameFlag0 != 0) {
        Indy_GameAISysInit();
    } else if (StartupGameFlag1 != 0) {
        StarWars_GameAISysInit();
    } else {
        Batman_GameAISysInit();
    }
}

// FUNCTION: LEGOINDY 0x00443e30
void AIPathCnxControlSysReset(Unk443e30View *system) {
    i32 index;
    if (system == NULL) {
        return;
    }
    memset(&system->available, 0, sizeof(system->available));
    memset(&system->active, 0, sizeof(system->active));
    memset(system->controllers, 0, (u32)system->capacity * sizeof(Unk443e30Slot));
    for (index = 0; index < system->capacity; ++index) {
        NuListAppend((NuListHdrView *)&system->available, (NuListLnkView *)&system->controllers[index].links);
    }
}

struct Ailb1x_447_fb0PathSys {
    u8 count;
    u8 pad1[3];
    void **paths; // 0x4
};

struct Ai447fb0Ai {
    u8 pad0[0x21c];
    Ailb1x_447_fb0PathSys *path_sys; // 0x21c
    u8 pad220[0x16a0 - 0x220];
    nugscn_s *scene; // 0x16a0 (only read through the 0x16a0 offset)
};

struct Ailb1x_447_fb0System {
    u8 pad0[8];
    NULISTHDR available; // 0x8
    NULISTHDR active;    // 0x10
};

struct Ai447fb0Controller {
    NULISTLNK links;  // 0x0
    void *connection; // 0x8

    union {
        void *target; // 0xc
        nuhspecial_s special;
        i32 fake_animation_id;
    };

    i32 gizmo_output; // 0x18
    u8 pad1c[0xa4 - 0x1c];
    u8 target_type;    // 0xa4
    u8 path_index;     // 0xa5
    u16 direction : 1; // 0xa6
    u16 flags_rest : 15;
};

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOINDY 0x00444290
void AIPathCnxControllerDestroy(char *owner, char *node) {
    if (owner != NULL && node != NULL) {
        NuListRemove((NuListHdrView *)(owner + 0x10), (NuListLnkView *)node);
        memset(node, 0, 0xa8);
        NuListAppend((NuListHdrView *)(owner + 8), (NuListLnkView *)node);
    }
}

struct Unk4442e0Special {
    u8 pad0[0x54];
    void **anims;
    void *p58;
};

struct Unk4483e0Anim {
    u8 pad0[0x5c];
    u16 index;
};

extern "C++" void *NuSpecialGetInstAnim(void *sp);

extern "C" float NuAnimEndFrameOld(void *animation_data);
// GLOBAL: LEGOINDY 0x009bbee8
extern float g_unk009bbee8[];

// FUNCTION: LEGOINDY 0x004442e0
void FUN_004442e0(char *o, i32 first, i32 last) {
    if (o == NULL) {
        return;
    }
    i32 n = 1;
    switch (*(u8 *)(o + 0xa4)) {
        case 2:
        case 3:
        case 4:
        case 6:
        case 11:
            return;
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        case 0: {
            Unk4442e0Special **sp = (Unk4442e0Special **)(o + 0xc);
            Unk4483e0Anim *anim = (Unk4483e0Anim *)NuSpecialGetInstAnim(sp);
            if (anim != NULL) {
                void *data = (*sp)->anims[anim->index];
                if (data != NULL) {
                    n = (i32)NuAnimEndFrameOld(data);
                    if (n > 0x400) {
                        n = 0x400;
                    }
                }
            }
            break;
        }
        case 1:
            n = (i32) * (float *)((char *)(*(Unk4442e0Special **)(o + 0xc))->p58 + 8);
            if (n > 0x400) {
                n = 0x400;
            }
            break;
        case 5:
            n = (i32)g_unk009bbee8[*(i32 *)(o + 0xc)];
            if (n > 0x400) {
                n = 0x400;
            }
            break;
    }
    if (first == -1) {
        first = n;
    } else if (first == -2) {
        first = n - 1;
    }
    if (last == -1) {
        last = n;
    } else if (last == -2) {
        last = n - 1;
    }
    if (first < 1) {
        first = 1;
    }
    if (last > n) {
        last = n;
    }
    last--;
    for (i32 i = first - 1; i <= last; i++) {
        ((u32 *)(o + 0x24))[i / 32] |= 1 << (i % 32);
    }
}

struct Ai448540Connection {
    u32 traversal_flags[2]; // 0x0
    u8 pad8[0x16 - 8];
    u8 open; // 0x16
    u8 pad17[0x1c - 0x17];
    f32 level; // 0x1c
};

struct Ai448540Controller {
    NULISTLNK links;                // 0x0
    Ai448540Connection *connection; // 0x8

    union {
        void *target; // 0xc
        u8 *target_bytes;
        Unk4442e0Special *special;
        i32 fake_animation_id;
        f32 level;
    };

    u8 pad10[0x18 - 0x10];
    i32 gizmo_output;  // 0x18
    u32 on_flags;      // 0x1c
    u32 off_flags;     // 0x20
    i32 on_frames[32]; // 0x24
    u8 target_type;    // 0xa4
    u8 path_index;     // 0xa5
    u16 flags_word;    // 0xa6
};

struct Ailb1x_448_540Scene {
    u8 pad0[8];
    f32 duration; // 0x8
};

struct Ai448540Cutscene {
    u8 pad0[0x58];
    Ailb1x_448_540Scene *scene; // 0x58
    u8 pad5c[0x90 - 0x5c];
    f32 current_frame; // 0x90
};

struct Ailb1x_448_540Instance {
    u8 pad0[0x4c];
    f32 ltime; // 0x4c
    u8 pad50[0x5c - 0x50];
    u16 index; // 0x5c
};

struct Ailb1x_448_540Obstacle {
    u8 pad0[0x34];
    i32 *anim_set; // 0x34, state at 0x18
};
struct GIZMOSYS_s;
struct GIZMO_s;
struct Giz00485520;

i32 GizForce_Complete(Giz00485520 *g);

extern "C++" i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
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

struct Unklb1x_448_a10Inner {
    char pad0[0x24c];
    i8 group;
};

struct Unklb1x_448_a10Owner {
    char pad0[0x374];
    Unklb1x_448_a10Inner *inner;
};

struct Unk448a10Ent {
    Unklb1x_448_a10Obj *obj;
    f32 distance;
};

struct Unklb1x_448_a10Row {
    Unk448a10Ent ents[17];
};

// GLOBAL: LEGOINDY 0x0090d4f0
extern f32 g_unk0090d4f0;
// GLOBAL: LEGOINDY 0x0090d4f4
extern f32 g_unk0090d4f4;

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x004449a0
void oneAtOnce_SetNumAttackers(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    if (attackers > 4) {
        attackers = 4;
    }
    AtOnce_maxAttackers = attackers;
}

// GLOBAL: LEGOINDY 0x0090d4ec
static i32 AtOnce_attackersPerRow = 32;

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x004449d0
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    AtOnce_attackersPerRow = attackers;
}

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
// GLOBAL: LEGOINDY 0x0090d4f0
extern f32 g_unk0090d4f0;

// FUNCTION: LEGOINDY 0x004449f0
void UnkSetClampedF32(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0090d4f0 = x;
}

// GLOBAL: LEGOINDY 0x0090d4f4
extern f32 g_unk0090d4f4;

// FUNCTION: LEGOINDY 0x00444a30
void UnkSetClampedF32B(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0090d4f4 = x;
}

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

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x004481a0
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count) {
    AI_CONTROL_SYSTEM *system = (AI_CONTROL_SYSTEM *)AISysBufferAlloc(buffer, end, sizeof(*system));
    if (system != NULL) {
        memset(system, 0, sizeof(*system));
        system->controllers = (AI_CONTROL_SLOT *)AISysBufferAlloc(buffer, end, (u32)count * sizeof(AI_CONTROL_SLOT));
        if (system->controllers != NULL) {
            system->capacity = count;
            AIPathCnxControlSysReset(system);
        }
    }
    return system;
}

// FUNCTION: LEGOINDY 0x00448220
void Unk_00448220(void) {
}

// FUNCTION: LEGOINDY 0x00448230
static f32 NuFabs(f32 f);

i32 NuAngSub(i32 a, i32 b);

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x44 - 0x1c];
};

// FUNCTION: LEGOINDY 0x00443240
i32 GameAIActionParseSpeed(char *str, u8 *out) {
    if (!NuStrICmp(str, "RUN")) {
        *out = 0;
        return 1;
    }
    if (!NuStrICmp(str, "WALK")) {
        *out = 1;
        return 1;
    }
    if (!NuStrICmp(str, "TIPTOE")) {
        *out = 2;
        return 1;
    }
    return 0;
}

struct GoalSpeedGameChar {
    u8 pad0[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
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

struct GetNamedAICreature_s {
    char name[0xa8];
};

struct GetNamedAISys_s {
    u8 pad0[0x224];
    GetNamedAICreature_s *creatures; // 0x224
};

// GLOBAL: LEGOINDY 0x00aae210
extern GameObject_s *player;
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

struct LevelScriptView {
    u8 pad0[8];
    char *name; // 0x8
};

struct LEVELSCRIPTPROCESS_s {
    char name[0x10];         // 0x00
    u8 processor[4];         // 0x10, AISCRIPTPROCESS
    LevelScriptView *script; // 0x14
    u8 pad18[0xb4 - 0x18];
    char *trigger_area; // 0xb4
    char *locator;      // 0xb8
    char *locator_set;  // 0xbc
    u8 padc0[0xdc - 0xc0];
};

void AIPathCnxControlSysReset(void *sys);

// AIProcessor gizmo callbacks (RegisterGizmo 0x449e50, prefix "ai_"): one
// gizmo per level script processor.

typedef struct AIPROCESSORGIZMO_s {
    u8 pad0[0x60];
    u32 b0 : 1;
    u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

// GLOBAL: LEGOINDY 0x0090d618
extern char AIProcessor_OutputName[];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// ---- AddDynamicCreature (0x448f80): local views, offsets from the disassembly
// ----
struct DynPathInfo {
    void *path;       // 0x00
    void *connection; // 0x04
    u8 direction;     // 0x08
    u8 pad9[0x1c - 9];
};

struct DynRow {
    DynPathInfo path_info; // 0x00
    NUVEC position;        // 0x1c
    i32 rotation;          // 0x28
    void *next_connection; // 0x2c
    u8 pad30;              // 0x30
    u8 is_alive;           // 0x31
    u8 pad32[2];
    u32 flags; // 0x34
};

struct DynGroup {
    u8 pad0[8];
    u8 count_across; // 0x08
    u8 pad9[0x4c - 9];
    u32 member_is_alive; // 0x4c
    u8 pad50[4];
    DynRow rows[1]; // 0x54, stride 0x38
};

struct DynSplinePos {
    void *spline; // 0x00
    u8 pad4[2];
    i8 looping; // 0x06
    u8 pad7[0x1c - 7];
    f32 along;    // 0x1c
    NUVEC offset; // 0x20
    u8 pad2c[0x4c - 0x2c];
};

struct DynCharGame {
    u8 pad0[0xf8];
    f32 view_distance;   // 0xf8
    f32 hear_distance;   // 0xfc
    f32 max_view_height; // 0x100
    f32 min_view_height; // 0x104
};

struct DynCharData {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    DynCharGame *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct DynCharSys {
    u8 pad0[0x1c];
    i16 *playermodelids;    // 0x1c
    DynCharData *char_data; // 0x20
};

struct DynSock {
    u8 pad0[0x32];
    u8 valid; // 0x32
    u8 pad33[0x184 - 0x33];
};

struct DynSockSys {
    DynSock *socks;
};

struct DynW130 {
    u8 pad0[0x7c];
    u32 flags7c; // 0x7c
};

struct DynWorld {
    u8 pad0[0x130];
    DynW130 *p130; // 0x130
    u8 pad134[0x140 - 0x134];
    struct nugscn_s *current_gscn; // 0x140
    u8 pad144[0x29cc - 0x144];
    DynSockSys *sock_sys; // 0x29cc
    u8 pad29d0[0x2af4 - 0x29d0];
    void *rtl_set; // 0x2af4
    u8 p9c45e4[0x2bf8 - 0x2af8];
    void *ai_sys; // 0x2bf8
};

struct DynP54Game {
    u8 pad0[0x226];
    u8 hitpoints;        // 0x226
    u8 shield_hitpoints; // 0x227
};

struct DynP54 {
    u8 pad0[0x24];
    DynP54Game *game_character; // 0x24
};

struct DynCreature {
    u8 pad0[0x54];
    DynP54 *p54;               // 0x54
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    NUVEC position;            // 0x5c
    NUVEC velocity;            // 0x68
    u8 pad74[0xc];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    NUVEC initial_position;   // 0x98
    u8 pada4[0x110];
    NUVEC ai_update_position; // 0x1b4
    u8 pad1c0[0x38];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x18];
    f32 previous_floor_height; // 0x218
    u8 pad21c[0x14];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    u8 pad240[0x4];
    u16 pitch_angle;    // 0x244
    u16 movement_angle; // 0x246
    u8 pad248[0x5];
    i8 ground_flags; // 0x24d
    u8 pad24e[0x6];
    u8 model_draw_result; // 0x254
    u8 effect_flags;      // 0x255
    u8 pad256[0x1];
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259[0x17];
    u64 awareness; // 0x270
    u8 pad278[0x18];
    u8 ai_packet; // 0x290
    u8 pad291[0xb3];
    u8 creature_set; // 0x344
    u8 pad345[0x1f];
    void *nearest_opponent; // 0x364
    u8 pad368[0x4];
    void *pending_nearest_opponent; // 0x36c
    f32 pending_nearest_metric;     // 0x370
    void *opponent;                 // 0x374
    u8 pad378[0x4];
    void *pending_opponent;      // 0x37c
    f32 pending_opponent_metric; // 0x380
    u8 pad384[0x30];
    i16 inside_path_node; // 0x3b4
    u8 pad3b6[0x16];
    u8 current_route; // 0x3cc
    u8 next_route;    // 0x3cd
    u8 pad3ce[0x6];
    DynGroup *group;       // 0x3d4
    u8 group_member_index; // 0x3d8
    u8 group_column;       // 0x3d9
    u8 group_row;          // 0x3da
    u8 pad3db[0xd];
    DynPathInfo path_info; // 0x3e8
    u8 pad404[0x1c];
    f32 antinode_timer; // 0x420
    u8 pad424[0x5c];
    u32 ai_flags; // 0x480
    u8 pad484[0xac];
    u8 lighting_packet; // 0x530
    u8 pad531[0x33f];
    u8 sock_position; // 0x870
    i8 sock_index;    // 0x871
    i16 sock_segment; // 0x872
    u8 pad874[0x167];
    u8 character_context; // 0x9db
    u8 pad9dc[0x18];
    u8 sock_angles; // 0x9f4
    u8 pad9f5[0x737];
    u8 *pad112c; // 0x112c
    u8 pad1130[0x168];
    i32 dynamic_light_id; // 0x1298
    u8 pad129c[0x85];
    u8 shield_hitpoints;     // 0x1321
    u8 vehicle_secondary_hp; // 0x1322
    u8 pad1323[0x59];
    DynSplinePos spline_pos; // 0x137c
    u64 seen_opponents;      // 0x13c8
    u8 pad13d0[0x8];
    void *alert_target; // 0x13d8
    f32 alert_timer;    // 0x13dc
    u8 pad13e0[0x4];
    f32 timer_ecc; // 0x13e4
    u8 pad13e8[0x24];
    u32 portal_flags; // 0x140c
    u32 flags_ef0;    // 0x1410
    u8 pad1414[0x50];
    NUVEC facing_direction; // 0x1464
    u8 pad1470[0xbc];
    f32 collision_scale; // 0x152c
    u8 pad1530[0x50];
    u32 flags_1044; // 0x1580
    u8 pad1584[0x3d];
    u8 use_model_origin; // 0x15c1
    u8 pad15c2[0x4];
    u8 max_hitpoints; // 0x15c6
    u8 current_hp;    // 0x15c7
    u8 pad15c8[0x40];
    NUVEC last_safe_position; // 0x1608
};

extern "C++" void AISysCharacterSetPath(struct AIPACKET *packet, struct AIPATH *path);

extern "C++" void AISysGetCharacterPathPos(struct AISYS *system, struct APIOBJECT *object, struct AIPACKET *packet, i32 checks, i32 ground);

struct PathPosBlk4 {
    u32 a;
};

struct PathPosBlk8 {
    PathPosBlk4 a, b;
};

struct PathPosBlk16 {
    PathPosBlk8 a, b;
};

struct PathPosBlk32 {
    PathPosBlk16 a, b;
};

struct PathPosBlk64 {
    PathPosBlk32 a, b;
};

struct PathPosBlk128 {
    PathPosBlk64 a, b;
};

struct PathPosBlk256 {
    PathPosBlk128 a, b;
};

struct PathPosObject {
    u32 pad0;
    void *ai; // 0x04
    PathPosBlk64 pad8;
    PathPosBlk16 pad48;
    PathPosBlk4 pad58;
    nuvec_s position; // 0x5c
    PathPosBlk256 pad68;
    PathPosBlk256 pad168;
    PathPosBlk16 pad268;
    PathPosBlk8 pad278;
};

struct PathPosPacket {
    u8 pad0[0x14c];
    nuvec_s terrain_origin;     // 0x14c
    u8 path_info[0x1c];         // 0x158
    nuvec_s last_path_position; // 0x174
    u8 pad180[0x2a0 - 0x180];
};

// FUNCTION: LEGOINDY 0x00445880
void AISysGetPathPos2(struct AISYS *system, nuvec_s *position, void *path_info, nuvec_s *path_position, struct AIPATH *path) {
    if (system != NULL && position != NULL && path_info != NULL) {
        PathPosPacket packet;
        PathPosObject object;
        memset(&object, 0, sizeof(object));
        memset(&packet, 0, sizeof(packet));
        object.ai = &packet;
        object.position = *position;
        packet.terrain_origin = *position;
        if (path != NULL) {
            AISysCharacterSetPath((struct AIPACKET *)&packet, path);
        }
        AISysGetCharacterPathPos(system, (struct APIOBJECT *)&object, (struct AIPACKET *)&packet, 0xff, 1);
        memcpy(path_info, packet.path_info, 0x1c);
        if (path_position != NULL) {
            *path_position = packet.last_path_position;
        }
    }
}

// FUNCTION: LEGOINDY 0x00445a10
static i32 AIProcessor_GetMaxGizmos(void *world) {
    return 0x20;
}

// Not paired with a LIJ1 address: the functions here need it.
void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    i32 i;
    LEVELSCRIPTPROCESS_s *item = (LEVELSCRIPTPROCESS_s *)((WORLDINFO_s *)world_ptr)->processors;
    if (item == NULL) {
        return;
    }
    for (i = 0; i < ((WORLDINFO_s *)world_ptr)->processor_count; ++i) {
        AddGizmo(gizmo_sys, type_id, NULL, &item[i]);
    }
}

// GLOBAL: LEGOINDY 0x009bc494
static char g_unk009bc494[0x10];

// FUNCTION: LEGOINDY 0x00445a80
static char *AIProcessor_GetGizmoName(GIZMO_s *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    LEVELSCRIPTPROCESS_s *process = (LEVELSCRIPTPROCESS_s *)gizmo->object;
    if (NuStrLen(process->name) != 0) {
        return process->name;
    }
    if (process->script != NULL && process->script->name != NULL) {
        NuStrNCpy(g_unk009bc494, process->script->name, sizeof(g_unk009bc494));
    } else {
        NuStrCpy(g_unk009bc494, "");
    }
    i8 length = (i8)NuStrLen(g_unk009bc494);
    if (process->locator_set != NULL) {
        length += (i8)NuStrLen("()");
        length += (i8)NuStrLen(process->locator_set);
        if (length < 16) {
            NuStrCat(g_unk009bc494, "(");
            NuStrCat(g_unk009bc494, process->locator_set);
            NuStrCat(g_unk009bc494, ")");
        }
    } else if (process->locator != NULL) {
        length += (i8)NuStrLen("()");
        length += (i8)NuStrLen(process->locator);
        if (length < 16) {
            NuStrCat(g_unk009bc494, "(");
            NuStrCat(g_unk009bc494, process->locator);
            NuStrCat(g_unk009bc494, ")");
        }
    } else if (process->trigger_area != NULL) {
        length += (i8)NuStrLen("()");
        length += (i8)NuStrLen(process->trigger_area);
        if (length < 16) {
            NuStrCat(g_unk009bc494, "(");
            NuStrCat(g_unk009bc494, process->trigger_area);
            NuStrCat(g_unk009bc494, ")");
        }
    }
    return g_unk009bc494;
}

// FUNCTION: LEGOINDY 0x00445c40
static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00445c70
static i32 AIProcessor_GetNumOutputs(GIZMO_s *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00445c80
char *AIProcessor_GetOutputName(GIZMO_s *gizmo, i32 output) {
    return AIProcessor_OutputName;
}

// FUNCTION: LEGOINDY 0x00445c90
void AIProcessor_Activate(GIZMO_s *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        ((AIPROCESSORGIZMO *)gizmo->object)->disabled = active == 0;
    }
}

// FUNCTION: LEGOINDY 0x00445cc0
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.progress_size = 0;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = NULL;
    addtype.fns.reserve_buffer_space_fn = NULL;
    addtype.fns.load_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    addtype.name = "AIProcessor";
    addtype.prefix = "ai_";
    addtype.fns.get_max_gizmos_fn = AIProcessor_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = AIProcessor_AddGizmos;
    addtype.fns.get_gizmo_name_fn = AIProcessor_GetGizmoName;
    addtype.fns.get_output_fn = AIProcessor_GetOutput;
    addtype.fns.get_output_name_fn = AIProcessor_GetOutputName;
    addtype.fns.get_num_outputs_fn = AIProcessor_GetNumOutputs;
    addtype.fns.activate_fn = AIProcessor_Activate;
    return &addtype;
}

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
    u8 pad0[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    u8 padb0[0x13c - 0xb0];
    u32 flags_13c; // 0x13c
    u8 pad140[0x148 - 0x140];
    u32 flags_148; // 0x148
    u32 flags_14c; // 0x14c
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
    GameAIObj *owner; // 0x0, the object itself
    GameAIPacket *ai; // 0x4
    u8 pad8[0x54 - 8];
    GameAICharacterData *character_data; // 0x54
    u8 pad58[2];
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
    u8 pad255[2];
    u8 dead; // 0x257
    u8 pad258;
    u8 object_id; // 0x259
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;          // 0x25e
    u16 resolved_collision_priority; // 0x260
    u8 pad262[0x270 - 0x262];
    u64 awareness; // 0x270
    u8 pad278[0x290 - 0x278];
    GameAIPacket ai_packet; // 0x290
    u8 pad494[0x9db - 0x494];
    i8 character_context; // 0x9db
    u8 pad9dc;
    i8 context_variant; // 0x9dd
    u8 pad9de[0x9ed - 0x9de];
    u8 tag_flags; // 0x9ed
    u8 pad9ee[0x10f0 - 0x9ee];
    nuvec_s camera_screen_position; // 0x10f0
    u8 pad10fc[0x112c - 0x10fc];
    GameAIPad *pad; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    char *item; // 0x1144
    u8 pad1148[0x1158 - 0x1148];
    void *takeover_source; // 0x1158
    u8 plb1x_ad1_15c[0x1234 - 0x115c];
    f32 input_toggle_hold_time; // 0x1234
    u8 pad1238[0x1274 - 0x1238];
    f32 ai_hop_timer; // 0x1274
    u8 plb1x_ad1_278[0x127c - 0x1278];
    f32 timer_127c; // 0x127c
    u8 plb1x_ad1_280[0x130c - 0x1280];
    u32 flags_130c; // 0x130c
    u8 pad1310[0x131c - 0x1310];
    u8 jump_variant_state; // 0x131c
    u8 weapon_draw_state;  // 0x131d
    u8 pad131e[0x1364 - 0x131e];
    nuvec_s script_target_position;          // 0x1364
    nuvec_s previous_script_target_position; // 0x1370
    u8 pad137c[0x13b8 - 0x137c];
    GameAIObj *script_fire_target; // 0x13b8
    u8 pad13bc[0x13c4 - 0x13bc];
    void *context_target_position; // 0x13c4
    u8 pad13c8[0x13d0 - 0x13c8];
    u64 excluded_opponents; // 0x13d0
    void *alert_target;     // 0x13d8
    f32 alert_timer;        // 0x13dc
    u8 pad13e0[0x140c - 0x13e0];
    u32 flags_140c;       // 0x140c
    u32 flags_1410;       // 0x1410
    u32 flags_1414;       // 0x1414
    u32 flags_1418;       // 0x1418
    void *can_use_object; // 0x141c
    u8 use_action;        // 0x1420
    u8 use_action_frames; // 0x1421
    u8 pad1422[2];
    f32 use_action_parameter; // 0x1424
    u32 route_frame_state;    // 0x1428
    u8 pad142c[0x1544 - 0x142c];
    f32 invulnerable_timer; // 0x1544
    u8 pad1548[0x1574 - 0x1548];
    Ai445230Data *disguise; // 0x1574
    u8 pad1578[0x1592 - 0x1578];
    u8 route_start_index; // 0x1592
    u8 pad1593[0x15b0 - 0x1593];
    i16 id;                 // 0x15b0
    i16 route_character_id; // 0x15b2
    i16 route_item_index;   // 0x15b4
    u8 pad15b6[0x15be - 0x15b6];
    u8 ai_frame_event; // 0x15be
    u8 pad15bf[0x15cc - 0x15bf];
    u8 helper_retry_delay; // 0x15cc
    u8 route_search_index; // 0x15cd
    u8 pad15ce[0x15e8 - 0x15ce];
    GameAIObj *opponent; // 0x15e8
    u8 pad15ec[0x1604 - 0x15ec];
    f32 ai_elapsed_time; // 0x1604
    u8 pad1608[0x1628 - 0x1608];
    void *active_trigger_set; // 0x1628
    u8 pad162c[0x1648 - 0x162c];
};

struct GameAILevel {
    u8 pad0[0x64];
    u32 flags_64; // 0x64
    u8 pad68[0xde - 0x68];
    u8 raycast_step; // 0xde
};

struct GameAIWorld {
    u8 pad0[0x12c];
    GameAILevel *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    struct APIDEBRISSYS_s *game_debris_sys; // 0x138
    u8 pad13c[0x29d0 - 0x13c];
    struct APIOBJECTSYS_s *object_sys; // 0x29d0
    u8 pad29d4[0x2bf8 - 0x29d4];
    struct AISYS *ai_sys; // 0x2bf8
    u8 pad2bfc[0x4788 - 0x2bfc];
    char *ai_trigger_set; // 0x4788
    u8 pad478c[0x47cc - 0x478c];
    struct GIZTURRETSYS_s *giz_turret_sys; // 0x47cc
};

#define GAME_AI_WORLD ((GameAIWorld *)g_unk00933e94)
#define GAME_AI_PLAYER(index) ((GameAIObj *)Player[index])

struct BoltTypeKw_s {
    u8 pad0[0x10];
    f32 speed;    // 0x10
    f32 lifetime; // 0x14
};

// GLOBAL: LEGOINDY 0x009bc38c
extern f32 drop_back_in_timer;

struct TeleportNodeView {
    u8 pad0[4];
    nuvec_s position; // 0x04
    u8 pad10[0x28 - 0x10];
    u8 count28; // 0x28
    u8 pad29[0x34 - 0x29];
    u32 **flags_list; // 0x34, entries whose words 0 and 1 may carry bit 0x4000
};

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))
// GLOBAL: LEGOINDY 0x009bc38c
extern f32 drop_back_in_timer;

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

// SYNTHETIC: LEGOINDY 0x00448250 NuFdiv

// FUNCTION: LEGOINDY 0x004485a0
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

struct Unk44cf80A {
    char pad0[0x10];
    char f10;
    char pad11[3];
    u8 *f14;
};

struct Unk44cf80B {
    char pad0[0x234];
    char *f234;
};

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

struct AILOCATOR {
    char pad0[0x10];
    nuvec_s position;
};

// GLOBAL: LEGOINDY 0x009bc540
extern "C" f32 debug_condition = 0;

// from lb1 legogame/aiconditions_unk.cpp
i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared, f32 *distance_squared);

// from lb1 legogame/aiconditions_unk.cpp
// FUNCTION: LEGOINDY 0x004485d0
static i32 PartyMemberInWay(GameObject_s *object, GameObject_s *opponent) {
    nuvec_s difference;
    nuvec_s direction;
    f32 target_distance;
    f32 length;
    f32 inverse;
    f32 radius;
    f32 radius_squared;
    i32 index;
    GameObject_s *member;
    if ((object->flags1f8 & 5) != 0) {
        return 0;
    }
    target_distance = NuVecDistSqr(&opponent->v80, &object->v80, &difference);
    length = NuFsqrt(target_distance);
    inverse = NuFdiv(1.0f, length);
    NuVecScale(&direction, &difference, inverse);
    for (index = 0; index < 8; index++) {
        member = Player[index];
        if (member == NULL || (member->flags1fc & 1) == 0 || (member->flags1fc & 0x1000) == 0 || member == object || member == opponent) {
            continue;
        }
        if (NuVecDistSqr(&object->v80, &member->v80, &difference) < target_distance) {
            member = Player[index];
            radius = (f32)(member->radius + 0.125);
            radius_squared = radius * radius;
            if (LineIntersectSphere(&object->v80, &direction, &member->v80, radius_squared, NULL) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

i32 Unk_InlineUser_004485d0(GameObject_s *a, GameObject_s *b, GameObject_s *c) {
    return PartyMemberInWay(a, b) + PartyMemberInWay(a, c);
}

// FUNCTION: LEGOINDY 0x004489b0
static AILOCATOR *LocalGetNearestLocator(AILOCATOR **locators, i32 count, f32 clip_radius, nuvec_s *position, f32 max_distance,
                                         i32 outside_camera, f32 max_delta_y, f32 min_delta_y) {
    f32 nearest_distance;
    i32 candidates[64];
    i32 candidate_count;
    i32 i;
    i32 nearest;
    AILOCATOR *result;
    nuvec_s delta;
    f32 distance;
    nearest = -1;
    candidate_count = 0;
    result = NULL;
    if (max_distance == 1000000000.0f) {
        nearest_distance = 1000000000.0f;
    } else {
        nearest_distance = max_distance * max_distance;
    }
    if (count > 64) {
        count = 64;
    }
    for (i = 0; i < count; ++i) {
        if (locators[i] != NULL) {
            if (outside_camera != 0) {
                if (NuCameraClipTestSphere(&locators[i]->position, 0.0f, &numtx_identity) == 0) {
                    candidates[candidate_count++] = i;
                }
            } else if (clip_radius > 0.0f) {
                if (NuCameraClipTestSphere(&locators[i]->position, clip_radius, &numtx_identity) != 0) {
                    candidates[candidate_count++] = i;
                }
            } else {
                candidates[candidate_count++] = i;
            }
        }
    }
    if (candidate_count != 0) {
        for (i = 0; i < candidate_count; ++i) {
            distance = NuVecDistSqr(position, &locators[candidates[i]]->position, &delta);
            if ((min_delta_y == 1000000000.0f || !(delta.y < min_delta_y)) && (max_delta_y == 1000000000.0f || !(delta.y > max_delta_y)) &&
                distance < nearest_distance) {
                nearest_distance = distance;
                nearest = i;
            }
        }
        if (nearest != -1) {
            result = locators[candidates[nearest]];
            locators[candidates[nearest]] = NULL;
        }
    }
    return result;
}

AILOCATOR *Unk_InlineUser_004489b0(AILOCATOR **l, i32 n, f32 r, nuvec_s *p, f32 d, i32 o, f32 hi, f32 lo) {
    AILOCATOR *a = LocalGetNearestLocator(l, n, r, p, d, o, hi, lo);
    if (a == NULL) {
        a = LocalGetNearestLocator(l, n, r, p, d, o, hi, lo);
    }
    return a;
}

// from lb1 legogame/aiconditions_unk.cpp
// FUNCTION: LEGOINDY 0x00448bf0
static __declspec(noinline) char *__fastcall Unk448bf0(Unk44cf80A *a, Unk44cf80B *b) {
    char *result = 0;
    if (a && a->f10) {
        u32 i = *a->f14;
        result = b->f234 + i * 0x44;
    }
    return result;
}

char *Unk_InlineUser_00448bf0(Unk44cf80A *a, Unk44cf80B *b) {
    return Unk448bf0(a, b);
}

struct AILOCATOR_s {
    char name[0x10];
    nuvec_s position;
    char pad1c[0x44 - 0x1c];
};

struct AssignLocatorAISys_s {
    char pad0[0x234];
    AILOCATOR_s *locators;
};
struct Unk686600Obj;
struct Unk6af250Arg;
void AILocatorSet_CheckLocatorsStillAssigned(Unk686600Obj *, Unk6af250Arg *);

// from lb1 legogame/aiactions_unk.cpp
// FUNCTION: LEGOINDY 0x00448c20
static void GizActionNextLocator(Unk_AIPacketObj *object, AISYS_s *sys, AILOCATORSET_s *set, i32 looping, i32 finish_at_end,
                                 i32 ignore_assigned) {
    i32 passed_start = 0;
    i32 current;
    i32 direction;
    i32 candidate;
    AILOCATOR_s *locator;
#define locators (((AssignLocatorAISys_s *)sys)->locators)
    if (set == NULL || set->locator_count <= 1 || object == NULL) {
        return;
    }
    if (ignore_assigned != 0) {
        AILocatorSet_CheckLocatorsStillAssigned((Unk686600Obj *)sys, (Unk6af250Arg *)set);
    }
    locator = ((AIPACKET_s *)object->ai)->locator;
    direction = (object->flags1fc & 0x100000) == 0 ? 1 : -1;
    current = set->locator_count;
    if (locator != NULL) {
        i32 index;
        for (index = 0; index < set->locator_count; ++index) {
            if (&locators[set->locator_entries[index]] == locator) {
                set->assigned[index] = 0xff;
                current = index;
                break;
            }
        }
    }
    if (current == set->locator_count) {
        current = qrand() / (0xffff / set->locator_count + 1);
    }
    candidate = current;
    for (;;) {
        i32 count = set->locator_count;
        candidate += direction;
        if (candidate >= count) {
            if (finish_at_end != 0) {
                ((AIPACKET_s *)object->ai)->locator = NULL;
                return;
            }
            if (looping != 0) {
                candidate = 0;
            } else {
                direction = -1;
                object->flags1fc |= 0x100000;
                candidate = count - 2;
            }
        } else if (candidate < 0) {
            if (looping != 0) {
                candidate = count - 1;
            } else {
                object->flags1fc &= ~0x100000;
                candidate = 1;
                direction = 1;
            }
        }
        if (candidate == current) {
            if (looping != 0 || ++passed_start > 1) {
                break;
            }
        } else if (ignore_assigned == 0 || set->assigned[candidate] == 0xff) {
            break;
        }
    }
    ((AIPACKET_s *)object->ai)->locator = &locators[set->locator_entries[candidate]];
    set->assigned[candidate] = object->b259;
#undef locators
}

void Unk_InlineUser_00448c20(Unk_AIPacketObj *object, AISYS_s *sys, AILOCATORSET_s *set, i32 looping, i32 finish_at_end,
                             i32 ignore_assigned) {
    GizActionNextLocator(object, sys, set, looping, finish_at_end, ignore_assigned);
}

// FUNCTION: LEGOINDY 0x00448e50
extern "C" f32 Condition_Debug(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    return debug_condition;
}

struct Model_448f20 {
    u32 pad0;
    u32 model_flags;
};

struct Owner_448f20 {
    char pad0[0x54];
    Model_448f20 *character_data;
};

struct Packet_448f20 {
    char pad0[0xd0];
    Owner_448f20 *owner;
};

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x00448f20
extern "C" f32 Condition_PrefersBrawling(void *system, void *process, Packet_448f20 *packet, char *name, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        if ((packet->owner->character_data->model_flags & 0x80000000) != 0) {
            return 1.0f;
        }
        return 0.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449600
i32 Condition_BeenHitByInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
    if (!str || !sys) {
        return 0;
    }
    i32 result = 0;
    if (!NuStrICmp(str, "PLAYER")) {
        result = 4;
    } else if (!NuStrICmp(str, "AI")) {
        result = 2;
    } else if (!NuStrICmp(str, "BADDY")) {
        result = 0x10;
    } else if (!NuStrICmp(str, "GOODY")) {
        result = 8;
    } else if (!NuStrICmp(str, "NEUTRAL")) {
        result = 0x20;
    }
    return result;
}

// AISYS_s is opaque here; only player_1 is evidenced.
struct AISysPlayer1_s {
    u8 pad0[0x1698];
    GameObject_s *player_1; // 0x1698
    GameObject_s *player_2; // 0x169c
};

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

// FUNCTION: LEGOINDY 0x00449730
f32 Condition_IAmAGoody(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet == NULL || packet->pd0 == NULL) {
        return 0.0f;
    }
    if (OWNER(packet)->flags1f8 & 5) {
        return 0.0f;
    }
    return 1.0f;
}

// FUNCTION: LEGOINDY 0x00449760
f32 Condition_IAmABaddy(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (OWNER(packet)->flags1f8 & 0x10001) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449790
f32 Condition_IAmANeutral(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (OWNER(packet)->flags1f8 & 4) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x004497c0
f32 Condition_IAmAGoodieBaddie(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (OWNER(packet)->flags1f8 & 0x10000) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x004497f0
void *Condition_EitherPlayerIsInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

// FUNCTION: LEGOINDY 0x00449820
f32 Condition_EitherPlayerIs(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL && argument != NULL &&
        (((AISysPlayer1_s *)sys)->player_1 == argument || ((AISysPlayer1_s *)sys)->player_2 == argument)) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449850
f32 Condition_Player1Is(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL && argument != NULL && ((AISysPlayer1_s *)sys)->player_1 == argument) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449880
f32 Condition_Player2Is(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL && argument != NULL && ((AISysPlayer1_s *)sys)->player_2 == argument) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x004498b0
f32 Condition_IAmPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL) {
        if (player == Player[0]) {
            if (packet->pd0->obj == Player[1]) {
                return 1.0f;
            }
        } else if (player == Player[1]) {
            if (packet->pd0->obj == Player[0]) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x00aae214
extern GameObject_s *player2;

struct GIZFORCE_s {
    u8 pad0[0xa0];
    u32 runtime_flags; // 0xa0
};

i32 GizForce_GameObjUsingForce(GameObject_s *object, GIZFORCE_s *force);

// FUNCTION: LEGOINDY 0x00449950
f32 Condition_UsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (GizForce_GameObjUsingForce(packet->pd0->obj, (GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449980
f32 Condition_PlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (GizForce_GameObjUsingForce(player, (GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x004499b0
f32 Condition_EitherPlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZFORCE_s *force = (GIZFORCE_s *)argument;
    if (GizForce_GameObjUsingForce(player, force) != 0) {
        return 1.0f;
    }
    if (GizForce_GameObjUsingForce(player2, force) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449ce0
f32 Condition_ForceBeingUsed(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZFORCE_s *force = (GIZFORCE_s *)argument;
    // 0x3c: current user.
    if (force != NULL && ((force->runtime_flags & 0x200000) != 0 || ((void **)force)[0x3c / 4] != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

struct UnkInterfaceTarget4a {
    char pad0[0x58];
    char name[1];
};

struct UnkInterfaceTarget {
    char pad0[0x40];
    char name[1];
};

struct UnkInterfaceUser {
    char pad0[0x9bc];
    void *target; // 0x9bc
    char pad9c0[0x9db - 0x9c0];
    u8 context; // 0x9db
};

#define GIZBUILDIT_BUILD_BUILT 2

/* A build-it: a pile of bricks the players build into the anim_objects, one batch per step. Indexed by the
 * GIZBUILDITSYS_s; the gizmo system's buildit gizmos point at these records. */
typedef struct GIZBUILDIT {              // size 0x7c
    char name[16];                       // 0x00
    struct gameanimset_s *anim_set;      // 0x10
    struct gameanimobj_s **anim_objects; // 0x14
    struct GIZBUILDIT *linked_buildit;   // 0x18
    NUVEC file_position;                 // 0x1c
    NUVEC start_position;                // 0x28
    NUVEC position;                      // 0x34
    f32 bounds_radius;                   // 0x40
    f32 step_timer;                      // 0x44
    f32 step_duration;                   // 0x48
    f32 interaction_radius;              // 0x4c
    f32 reflection_height;               // 0x50
    i16 wobble_parameter;                // 0x54
    u16 completion_score;                // 0x56
    i16 reward_pitch;                    // 0x58
    i16 reward_yaw;                      // 0x5a
    NUVEC effect_position;               // 0x5c
    f32 activation_radius;               // 0x68
    u8 anim_object_count;                // 0x6c
    u8 build_state;                      // 0x6d
    u8 builders_active;                  // 0x6e
    u8 built_object_count;               // 0x6f
    u8 batch_size;                       // 0x70
    u8 progress;                         // 0x71
    u16 state_flags;                     // 0x72
    u16 linked_rotation;                 // 0x74
    i16 room_index;                      // 0x76
    i16 blowup_type;                     // 0x78

    union { // size 0x2
        u16 availability_flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x7a:0
            u16 visible : 1;         // 0x7a:1
            u16 flag_04 : 1;         // 0x7a:2
            u16 unknown_bits_3 : 4;  // 0x7a:3
            u16 flag_80 : 1;         // 0x7a:7
            u16 unknown_bit_8 : 1;   // 0x7a:8
            u16 reward_released : 1; // 0x7a:9
        } availability;
    }; // 0x7a
} GIZBUILDIT;

// FUNCTION: LEGOINDY 0x0044a0b0
extern "C" f32 Condition_BuildItComplete(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    GIZMO *gizmo = (GIZMO *)argument;
    GIZBUILDIT *buildit;
    if (gizmo != NULL) {
        buildit = (GIZBUILDIT *)gizmo->object;
        if (buildit != NULL && buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044ae70
f32 Condition_Colliding(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x1f0: 64-bit mask of objects being collided with.
    if (packet != NULL && packet->pd0 != NULL && *(unsigned __int64 *)((char *)packet->pd0 + 0x1f0) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044aee0
f32 Condition_XPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object == NULL) {
        object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
    }
    if (object != NULL) {
        return object->v80.x;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044af20
f32 Condition_YPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object == NULL) {
        object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
    }
    if (object != NULL) {
        return object->v80.y;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044af60
f32 Condition_ZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object == NULL) {
        object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
    }
    if (object != NULL) {
        return object->v80.z;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044afa0
f32 Condition_PlayerXPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->v80.x;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044afc0
f32 Condition_PlayerYPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->v80.y;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044afe0
f32 Condition_PlayerZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->v80.z;
    }
    return 0.0f;
}

int NuAToI(const char *s);

// FUNCTION: LEGOINDY 0x0044b000
void *Condition_IsSetAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    if (arg != NULL) {
        if (NuStrICmp(arg, "myset") == 0) {
            return (void *)-1;
        }
        i32 set = NuAToI(arg);
        if (set >= 1 && set <= 16) {
            return (void *)set;
        }
    }
    return NULL;
}

// GLOBAL: LEGOINDY 0x009bbef0
extern u8 aicreature_sets_alive[16];

// FUNCTION: LEGOINDY 0x0044b050
f32 Condition_IsSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    i32 set = (i32)argument;
    if (set == -1) {
        set = ((u8 *)process)[0xb4];
    }
    if (set != 0 && aicreature_sets_alive[set - 1] != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044b080
f32 Condition_NumInSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    i32 set = (i32)argument;
    if (set == -1) {
        set = ((u8 *)process)[0xb4];
    }
    if (set != 0) {
        return aicreature_sets_alive[set - 1];
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044b3e0
f32 Condition_InLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL && (i8)OWNER(packet)->b24f == (i32)argument) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044b410
f32 Condition_OpponentInLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pe4 != NULL && (i8)((GameObject_s *)packet->pe4)->b24f == (i32)argument) {
        return 1.0f;
    }
    return 0.0f;
}

void *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// FUNCTION: LEGOINDY 0x00448e40
f32 Condition_GlynTest(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 1.0f;
}

// FUNCTION: LEGOINDY 0x00448e60
f32 Condition_Active(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x13e: the packet's reset mode.
    if (packet != NULL && ((u8 *)packet)[0x13e] == 2) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449120
f32 Condition_ObstacleOpenedByPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
    if (obstacle != NULL && player != NULL && obstacle->pusher == player) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449150
f32 Condition_ObstacleOpenedByEitherPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
    if (obstacle != NULL) {
        if (player != NULL && obstacle->pusher == player) {
            return 1.0f;
        }
        if (player2 != NULL && obstacle->pusher == player2) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449240
void *Condition_IsVisibleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name;
}

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);

i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOINDY 0x00449250
f32 Condition_IsVisible(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    nuhspecial_s special = {0};
    NuSpecialFind(g_unk00933e94->scn140, &special, (char *)argument, 1);
    if (NuSpecialExistsFn(&special) != 0) {
        return (f32)NuSpecialGetVisibilityFn(&special);
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x004492d0
f32 Condition_MySet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return (f32)((u8 *)process)[0xb4];
}

// FUNCTION: LEGOINDY 0x004492f0
void *Condition_ForcePushingInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    return name != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(system, name) : NULL;
}

struct GIZTURRET_s {
    u8 pad0[0x13a];
    u16 flags; // 0x13a, bits 4-5: dead
};

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x004493b0
f32 Condition_TurretAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZTURRET_s *turret = (GIZTURRET_s *)argument;
    u16 flags;
    if (turret != NULL) {
        memcpy(&flags, &turret->flags, sizeof(flags));
        if ((flags & 0x30) == 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x004493d0
f32 Condition_IAmAPartyCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c != -1) {
        return 1.0f;
    }
    return 0.0f;
}

// from saga-pc legogame/gameaiscript.cpp
extern i32 FreePlay;

// FUNCTION: LEGOINDY 0x0044bfe0
extern "C" f32 Condition_Freeplay(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    return (f32)FreePlay;
}

// FUNCTION: LEGOINDY 0x0044bff0
extern "C" f32 Condition_Indy(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    return (f32)StartupGameFlag0;
}

extern struct nugspline_s *ObstacleCamSpl;

extern i32 MiniCutCam;

// FUNCTION: LEGOINDY 0x0044c130
extern "C" f32 Condition_InMiniCut(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (MiniCutCam != 0 || (name != NULL && ObstacleCamSpl != NULL)) {
        return 1.0f;
    }
    return 0.0f;
}

struct GIZSPINNER_s *GizSpinner_FindBySpecialName(struct WORLDINFO_s *world_ptr, char *name);

// FUNCTION: LEGOINDY 0x0044c440
extern "C" void *Condition_EitherPlayerPushingSpinnerInit(AISYS *system, char *name, AISCRIPT *script) {
    return GizSpinner_FindBySpecialName(WORLD, name);
}

// FUNCTION: LEGOINDY 0x0044d100
i32 Condition_SideInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
    if (str != NULL) {
        if (NuStrICmp(str, "baddy") == 0 || NuStrICmp(str, "baddie") == 0) {
            return -1;
        }
        if (NuStrICmp(str, "goody") == 0 || NuStrICmp(str, "goodie") == 0) {
            return 1;
        }
        if (NuStrICmp(str, "goodybaddy") == 0 || NuStrICmp(str, "goodiebaddie") == 0) {
            return 2;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0044d520
f32 Condition_OpponentToPlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL && sys != NULL && ((AISysPlayer1_s *)sys)->player_1 != NULL) {
        nuvec_s difference;
        return NuVecDist(&((AISysPlayer1_s *)sys)->player_1->position, &packet->pe4->pos5c, &difference);
    }
    return 1.0e9f;
}

// FUNCTION: LEGOINDY 0x0044d590
f32 Condition_OpponentPathPosRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    AISCRIPTPROCESS_s *ai;
    if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL && (ai = packet->pe4->ai) != NULL) {
        nuvec_s difference;
        return NuVecDist(&packet->pd0->pos5c, (nuvec_s *)((char *)ai + 0x174), &difference);
    }
    return 1.0e9f;
}

// FUNCTION: LEGOINDY 0x0044d5f0
f32 Condition_OpponentRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pe4 != NULL) {
        return NuFabs(packet->pe4->pos5c.y - packet->pd0->pos5c.y);
    }
    return 1.0e9f;
}

struct FLOWBOX_s {
    u8 pad0[0xa];
    u8 state_flags_low; // 0x0a
};

// FUNCTION: LEGOINDY 0x0044d870
f32 Condition_FlowBoxComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    FLOWBOX_s *box = (FLOWBOX_s *)argument;
    if (box != NULL) {
        return (box->state_flags_low & 2) != 0 ? 1.0 : 0.0;
    }
    return 0.0f;
}

Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);

i32 GizmoPickup_BeenTurnedOn(void *pickup);

// FUNCTION: LEGOINDY 0x0044d8a0
extern "C" void *Condition_AngleAboutMyLocatorToPlayerInit(AISYS *unused0, char *name, AISCRIPT *unused2) {
    return (void *)(name != NULL && NuStrICmp(name, "player1") == 0 ? 1 : -1);
}

// FUNCTION: LEGOINDY 0x0044da20
void *Condition_PickupBeenTurnedOnInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GizmoPickup_FindByName(g_unk00933e94, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044da50
f32 Condition_PickupBeenTurnedOn(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return (f32)GizmoPickup_BeenTurnedOn(argument);
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x009c4770
extern i32 radios_playing;

// FUNCTION: LEGOINDY 0x0044da80
f32 Condition_CanHearRadio(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (radios_playing != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// Only the fields the conditions read are evidenced.
struct GAMESAVE_s {
    u8 pad0[0xb];
    u8 music_enabled; // 0x0b
    u8 pad0c[0x77d0 - 0xc];

    struct {
        u8 pad0[0xb];
        u8 area_complete; // 0x0b
    } area_save[1];       // 0x77d0, 12 bytes each
};

void *CharIDFromName(char *name);

// GLOBAL: LEGOINDY 0x009a5692
extern u8 g_unk009a5692;

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x0044dad0
extern "C" f32 Condition_MusicOn(void *system, void *process, void *packet, char *name, void *argument) {
    if (g_unk009a5692 != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044daf0
void *Condition_CharacterLoadedInit(AISYS_s *sys, char *argument, AISCRIPT_s *script) {
    return argument != NULL ? CharIDFromName(argument) : NULL;
}

AREADATA *Area_FindByName(char *name, i32 *indexDest);

typedef struct CHARACTERANIM_CONFIG { // size 0x4c
    char *name;                       // 0x00
    u32 flags;                        // 0x04
    i16 action_id;                    // 0x08
    u8 load_group;                    // 0x0a
    u8 priority;                      // 0x0b
    u8 minimum_repetitions;           // 0x0c
    u8 maximum_repetitions;           // 0x0d
    u8 unknown_0e[2];                 // 0x0e
    f32 blend_in_time;                // 0x10
    f32 blend_out_time;               // 0x14
    f32 playback_rate;                // 0x18
    f32 movement_speed;               // 0x1c
    f32 movement_rate_cap;            // 0x20
    f32 action_speed;                 // 0x24

    union { // size 0x10

        struct {               // size 0x10
            f32 event_frame_1; // 0x28
            f32 event_frame_2; // 0x2c
            f32 event_frame_3; // 0x30
            f32 event_frame_4; // 0x34
        };

        f32 event_frames[4];
    }; // 0x28

    f32 stop_frame;         // 0x38
    NUVEC root_translation; // 0x3c
    u16 misc_flags;         // 0x48
    u8 locator;             // 0x4a
    u8 unknown_4b;          // 0x4b
} CHARACTERANIM_CONFIG;

typedef struct CHARACTER_MODEL_LAYERS { // size 0x54
    i16 model_id;                       // 0x00
    u8 area : 1;                        // 0x02:0
    u8 state;                           // 0x03
    struct NUHGOBJ_EVAL *hierarchy;     // 0x04

    union { // size 0x4
        struct CHARACTER_ANIMATION_LOCATOR **animations;
        CHARACTERANIM_CONFIG **animation_configs;
    }; // 0x08

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c
    struct NUANIMDATA2 **model_data_c; // 0x10
    void *points_of_interest[16];      // 0x14
} CHARACTER_MODEL_LAYERS;

CHARACTER_MODEL_LAYERS *APICharacterLoaded(i32);

// FUNCTION: LEGOINDY 0x0044db10
extern "C" f32 Condition_CharacterLoaded(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (argument != NULL && APICharacterLoaded((i32)argument) != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044db40
void *Condition_AreaCompleteInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? Area_FindByName(name, NULL) : NULL;
}

// Fields of the AI process embedded at GameObject_s 0x290 (+0xe4 opponent,
// +0xe8 opponent metric) and the 0x480 flag word.
struct GameObjectAIView_s {
    u8 pad0[0x374];
    Unk_AIPacketObj *opponent; // 0x374
    f32 opponent_metric;       // 0x378
    u8 pad37c[0x480 - 0x37c];
    u32 flags480; // 0x480
};

// FUNCTION: LEGOINDY 0x0044dc10
f32 Condition_InSwamp(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && packet->pd0->obj->b24f == 9) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044dc50
f32 Condition_InSameTriggerAreaAsNearestPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    f32 distance = 1.0e9f;
    GameObject_s *nearest = NULL;
    if (packet != NULL && packet->pd0 != NULL) {
        if (player != NULL) {
            distance = NuVecXZDistSqr(&player->position, &OWNER(packet)->position, NULL);
            nearest = player;
        }
        if (player2 != NULL && NuVecXZDistSqr(&player2->position, &OWNER(packet)->position, NULL) < distance) {
            nearest = player2;
        }
        if (nearest != NULL && (OWNER(packet)->area_mask & nearest->area_mask) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044dd40
f32 Condition_NetworkGameOnGoing(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0;
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

void *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);

// FUNCTION: LEGOINDY 0x0044dd50
void *Condition_EitherPlayerSuperCarryingInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    char *type;
    if (name != NULL && (type = NuStrIStr(name, "type=")) != NULL) {
        return GizmoBlowup_FindType(type + 5, WorldInfo_CurrentlyActive());
    }
    return NULL;
}

i32 RideObject_FindByObj(GameObject_s *object);

// FUNCTION: LEGOINDY 0x0044dec0
f32 Condition_OnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && RideObject_FindByObj(packet->pd0->obj) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044df00
f32 Condition_AnyPartyOnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL && RideObject_FindByObj(Player[i]) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x009c475d
extern u8 g_unk009c475d;

// FUNCTION: LEGOINDY 0x0044df40
f32 Condition_NumberOfActiveSwords(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return g_unk009c475d;
}

i16 PlayerItemType_FindIXFromName(char *name);

void *PlayerItemType_Get005d2350(i32 index);

// FUNCTION: LEGOINDY 0x0044dfa0
void *Condition_IsCarryingPlayerItemInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    if (name != NULL) {
        i32 index = PlayerItemType_FindIXFromName(name);
        if (index != -1) {
            return PlayerItemType_Get005d2350(index);
        }
    }
    return NULL;
}

struct AIPATHNODE_s {
    u8 pad0[0x10];
    u8 index; // 0x10
    u8 pad11[0x5c - 0x11];
};

struct AIPATHSET_s {
    u8 pad0[0x7c];
    AIPATHNODE_s *nodes; // 0x7c
    u8 pad80[4];
    i8 **reachable; // 0x84, [from][to] != -1 when a route exists
};

struct AIPATHFIND_s {
    u8 pad0[8];
    AIPATHSET_s *set; // 0x08
};

// AISYS_s is opaque here; only the path finder is evidenced.
struct AISysPathFind_s {
    u8 pad0[0x21c];
    AIPATHFIND_s *pathfind; // 0x21c
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATHSET_s *set, char *name);

// FUNCTION: LEGOINDY 0x0044e110
void *Condition_CanGetToNodeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    AIPATHNODE_s *node;
    if (sys != NULL && ((AISysPathFind_s *)sys)->pathfind != NULL && ((AISysPathFind_s *)sys)->pathfind->set != NULL &&
        (node = AIPathFindNode(sys, ((AISysPathFind_s *)sys)->pathfind->set, name)) != NULL) {
        return (void *)(node - ((AISysPathFind_s *)sys)->pathfind->set->nodes);
    }
    return (void *)-1;
}

// FUNCTION: LEGOINDY 0x0044e180
f32 Condition_CanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    i32 target = (i32)data;
    if (target >= 0 && packet != NULL && packet->path_node != NULL && packet->path_set == ((AISysPathFind_s *)sys)->pathfind->set) {
        i32 from = packet->path_node->index;
        if (target == from) {
            return 1.0f;
        }
        if (packet->path_set->reachable[from][target] != -1) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044e1f0
f32 Condition_PlayerCanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // The object's AI packet sits at 0x290.
#define PLAYER_PACKET ((AIPACKET_s *)((char *)player + 0x290))
    i32 target = (i32)data;
    if (target >= 0 && player != NULL && PLAYER_PACKET->path_node != NULL &&
        PLAYER_PACKET->path_set == ((AISysPathFind_s *)sys)->pathfind->set) {
        if (target == PLAYER_PACKET->path_node->index) {
            return 1.0f;
        }
        if (PLAYER_PACKET->path_set->reachable[PLAYER_PACKET->path_node->index][target] != -1) {
            return 1.0f;
        }
    }
    return 0.0f;
#undef PLAYER_PACKET
}

void *AIPathFindLocatorSet(AISYS_s *sys, char *name);

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

// FUNCTION: LEGOINDY 0x0044b590
f32 Condition_Player2Active(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player2 != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044b5b0
void *Condition_NumBaddiesInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return NULL;
}

// FUNCTION: LEGOINDY 0x0044b620
void *Condition_NumForceObjectsInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    i32 flags = 0;
    if (name != NULL && system != NULL) {
        if (NuStrIStr(name, "throwable") != NULL) {
            flags = 1;
        }
        if (NuStrIStr(name, "inrange") != NULL) {
            flags |= 2;
        }
    }
    return (void *)flags;
}

#include "lb1/legogame/leveldata_unk.h"
// GLOBAL: LEGOINDY 0x00acc920
extern LEVELDATA_s *LastLData;

// FUNCTION: LEGOINDY 0x0044b810
f32 Condition_LastLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (LastLData != NULL && LastLData->index == (i32)argument) {
        return 1.0f;
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x00ad25b4
extern GIZAIMESSAGESYS_s *gizaimessagesys;

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x0044b830
void *Condition_MessageInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    void *message = NULL;
    if (name != NULL && system != NULL && gizaimessagesys != NULL) {
        message = CheckGizAIMessage(gizaimessagesys, name, NULL);
    }
    return message;
}

// FUNCTION: LEGOINDY 0x0044b870
f32 Condition_Message(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return ((f32 *)argument)[0x28 / 4];
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044b890
void *Condition_ScriptParamInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    if (name != NULL) {
        for (i32 index = 0; index < 4; ++index) {
            if (script->params[index].name != NULL && NuStrICmp(script->params[index].name, name) == 0) {
                return (void *)index;
            }
        }
        return (void *)NuAToI(name);
    }
    return (void *)-1;
}

// FUNCTION: LEGOINDY 0x0044b8f0
f32 Condition_ScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    i32 index = (i32)argument;
    if (index >= 0) {
        return process->params[index];
    }
    return 0.0f;
}

i32 NuSpecialExistsFn(nuhspecial_s *special);

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

// FUNCTION: LEGOINDY 0x0044b910
void *Condition_AnimationFinishedInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    nuhspecial_s special;
    NuSpecialFind(g_unk00933e94->scn140, &special, name, 1);
    return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special) : NULL;
}

float NuAnimEndFrameOld(void *data);

// FUNCTION: LEGOINDY 0x0044b970
f32 Condition_AnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    nuinstanim_s *animation = (nuinstanim_s *)argument;
    if (animation != NULL && !(animation->flags50 & 1)) {
        void *data = g_unk00933e94->scn140->instance_animation_data[animation->anim_ix];
        if (data != NULL && animation->ltime >= NuAnimEndFrameOld(data)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044b9e0
void *Condition_RigidAnimFrameInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    nuhspecial_s special;
    NuSpecialFind(g_unk00933e94->scn140, &special, name, 1);
    return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special) : NULL;
}

// FUNCTION: LEGOINDY 0x0044ba40
f32 Condition_RigidAnimFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    nuinstanim_s *animation = (nuinstanim_s *)argument;
    if (animation != NULL) {
        return animation->ltime;
    }
    return 1.0f;
}

i32 instNuGCutSceneIsFinished(void *instance);

struct CUTINFO_s {
    u8 pad0[4];
    u8 *instance; // 0x04, byte 0x88 bit 1: started
};

// FUNCTION: LEGOINDY 0x0044ba90
f32 Condition_CutSceneStarted(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    CUTINFO_s *cut = (CUTINFO_s *)argument;
    if (cut != NULL && cut->instance != NULL && (cut->instance[0x88] & 2) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044baf0
f32 Condition_CutSceneFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    CUTINFO_s *cut = (CUTINFO_s *)argument;
    if (cut != NULL && cut->instance != NULL && instNuGCutSceneIsFinished(cut->instance) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044bb50
f32 Condition_CutSceneExists(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044bb90
f32 Condition_CutScenePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return 0.0f;
}

struct SOCK184_s {
    u8 pad0[0x184];
};

struct SOCKSYS_s {
    SOCK184_s *sock; // 0x00
};

// FUNCTION: LEGOINDY 0x0044bd90
f32 Condition_SockXDistanceToPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    nuvec_s player_offset;
    nuvec_s object_offset;
    if (packet != NULL && packet->pd0 != NULL && player != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        if (player->sock_id != -1 && player->sock_id == obj->sock_id) {
            NuVecSub(&player_offset, &player->position, &player->sock_mid);
            NuVecRotateY(&player_offset, &player_offset, -player->sock_mid_rot_y);
            NuVecSub(&object_offset, &obj->position, &obj->sock_mid);
            NuVecRotateY(&object_offset, &object_offset, -obj->sock_mid_rot_y);
            return player_offset.x - object_offset.x;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044be80
f32 Condition_PlayerDistanceAlongSock(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->sock_distance;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044bea0
f32 Condition_FurthestPlayerDistanceAlongSock(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        if (player2 != NULL && player2->sock_distance > player->sock_distance) {
            return player2->sock_distance;
        }
        return player->sock_distance;
    }
    return 0.0f;
}

i32 Hint_CurrentId(void);

i32 Hint_isAvailable(i32 id);

u32 Hint_isComplete(i32 id);

// FUNCTION: LEGOINDY 0x0044bf40
f32 Condition_CurrentHintId(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return Hint_CurrentId();
}

// FUNCTION: LEGOINDY 0x0044bf60
void *Condition_HintAvailableInit(AISYS_s *sys, char *argument, AISCRIPT_s *script) {
    return argument != NULL ? (void *)NuAToI(argument) : NULL;
}

// FUNCTION: LEGOINDY 0x0044bf80
f32 Condition_HintAvailable(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && Hint_isAvailable((i32)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044bfb0
f32 Condition_HintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && Hint_isComplete((i32)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}
struct MISSIONDATA_s;
struct MISSIONSYS_s;

MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

// FUNCTION: LEGOINDY 0x0044c000
f32 Condition_MissionMode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (Mission_Active(NULL) != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x00ad08cc
extern u8 *MissionSys;

// FUNCTION: LEGOINDY 0x0044c020
f32 Condition_MissionWon(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (MissionSys != NULL && MissionSys[0x1d] == 2) {
        return 1.0f;
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x00aab224
extern i32 ChallengeMode;

// FUNCTION: LEGOINDY 0x0044c040
f32 Condition_ChallengeMode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (ChallengeMode != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c060
f32 Condition_PSP(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c090
f32 Condition_PS2(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c0a0
f32 Condition_CheatProgress(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c0e0
void *Condition_RespawnLocatorIsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? AIPathFindLocator(sys, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044c100
f32 Condition_RespawnLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x1b4: the packet's respawn locator.
    if (argument != NULL && packet != NULL && ((void **)packet)[0x1b4 / 4] == argument) {
        return 1.0f;
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x009bc38c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOINDY 0x009bc370
extern i32 party_under_cover;
// GLOBAL: LEGOINDY 0x009bbee0
extern i32 nbaddies_can_see_players;

// FUNCTION: LEGOINDY 0x0044c2b0
f32 Condition_DropBackInTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return drop_back_in_timer;
}

// FUNCTION: LEGOINDY 0x0044c2c0
f32 Condition_PartyUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (party_under_cover != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c2e0
f32 Condition_NumBaddiesThatCanSeePlayers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return (f32)nbaddies_can_see_players;
}

// FUNCTION: LEGOINDY 0x0044c420
f32 Condition_CannotReachDestination(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x1f0: packet runtime flags.
    if (packet != NULL && (((u32 *)packet)[0x1f0 / 4] & 0x400000) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c500
f32 Condition_CharacterRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (packet != NULL && packet->pd0 != NULL && object != NULL) {
        nuvec_s difference;
        return NuVecDist(&object->position, &packet->pd0->pos5c, &difference);
    }
    return 1.0e9f;
}

// FUNCTION: LEGOINDY 0x0044c550
f32 Condition_BeenSpawned(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x138: the packet's spawn slot, -1 when not spawned.
    if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c == -1 && ((u8 *)packet)[0x138] == 0xff) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c590
void *Condition_TakeOverTargetInTriggerAreaInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044c720
void *Condition_AnyPartyInTriggerAreaInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044cb00
f32 Condition_OnSpeederBike(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044cb50
f32 Condition_UnderPlayerControl(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object != NULL && (object->flags1fc & 0x80) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044cbb0
f32 Condition_CharacterExists(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

struct CDATA48_s {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

// GLOBAL: LEGOINDY 0x00ace978
extern CDATA48_s *CDataList;
// GLOBAL: LEGOINDY 0x00ace97c
extern i32 CHARCOUNT;

// FUNCTION: LEGOINDY 0x0044cbc0
void *Condition_CharacterTypeExistsInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    if (name != NULL && system != NULL) {
        for (i32 index = 0; index < CHARCOUNT; ++index) {
            if (NuStrICmp(CDataList[index].file, name) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)-1;
}

i32 GizForce_Complete(GIZFORCE_s *force);

i32 GizForce_AnimComplete(GIZFORCE_s *force);

// FUNCTION: LEGOINDY 0x00449fd0
f32 Condition_EitherPlayerWearingHelmet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a020
f32 Condition_ForceComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && GizForce_Complete((GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a050
f32 Condition_ForceFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && GizForce_AnimComplete((GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a100
f32 Condition_DigComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        u8 *dig = *(u8 **)argument;
        if (dig != NULL && *(i16 *)(dig + 0x70) == 1) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a200
void *Condition_IsAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

struct AIGroupUnk_s {
    u8 pad0[7];
    u8 count; // 0x07
    u8 pad8[0xc - 8];
    GameObject_s *members[1]; // 0x0c
};

struct IsAliveAIUnk_s {
    u8 pad0[0x144];
    AIGroupUnk_s *group; // 0x144
};

struct IsAliveObjUnk_s {
    u8 pad0[4];
    IsAliveAIUnk_s *ai; // 0x04
};

// FUNCTION: LEGOINDY 0x0044a230
f32 Condition_IsAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    IsAliveObjUnk_s *object = (IsAliveObjUnk_s *)argument;
    GameObject_s *member;
    i32 index;
    i32 count;
    if (object != NULL) {
        if (object->ai->group != NULL) {
            count = object->ai->group->count;
            for (index = 0; index < count; ++index) {
                if (object->ai->group->members[index] != NULL && (object->ai->group->members[index]->flags1fc & 1) != 0 &&
                    (object->ai->group->members[index]->flags1fc & 0x1000) != 0 && object->ai->group->members[index]->b257 == 0) {
                    return 1.0f;
                }
            }
        } else {
            member = (GameObject_s *)object;
            if ((member->flags1fc & 0x1000) != 0 && member->b257 == 0) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a2c0
void *Condition_AIOverrideControlInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

// FUNCTION: LEGOINDY 0x0044a2f0
f32 Condition_AIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object == NULL) {
        if (packet == NULL || (object = (GameObject_s *)packet->pd0) == NULL) {
            return 0.0f;
        }
    }
    if (object->flags1fc & 0x100) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a330
void *Condition_IsOnScreenInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

// FUNCTION: LEGOINDY 0x0044a360
f32 Condition_IsOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    u8 *object = (u8 *)argument;
    if (object == NULL) {
        if (packet == NULL || (object = (u8 *)packet->pd0) == NULL) {
            return 0.0f;
        }
    }
    // 0x254: the model's draw result.
    if (object[0x254] != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a410
f32 Condition_PlayerOnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (player != NULL && (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a440
f32 Condition_OnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        u8 *object = (u8 *)packet->pd0->obj;
        if (object != NULL && (object[0x24d] != 0 || object[0x24e] != 0)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a480
f32 Condition_InMud(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object != NULL && object->b24f == 6) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 NuFmin(f32 a, f32 b) {
    return a < b ? a : b;
}

// FUNCTION: LEGOINDY 0x0044a700
f32 Condition_EitherPlayerLocatorRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    nuvec_s difference;
    AILocator44_s *locator = (AILocator44_s *)data;
    if (locator == NULL && process != NULL) {
        locator = (AILocator44_s *)process->locator;
    }
    if (locator != NULL) {
        f32 first = 1.0e9f;
        f32 second = 1.0e9f;
        if (player != NULL) {
            first = NuVecXZDist(&player->position, &locator->pos, &difference);
        }
        if (player2 != NULL) {
            second = NuVecXZDist(&player2->position, &locator->pos, &difference);
        }
        return NuFmin(first, second);
    }
    return 1.0e9f;
}

// The game's own copy; the AI library's is in gameapi/ai/aisys/AIBugPit.cpp.
// FUNCTION: LEGOINDY 0x0044a6e0
void *Batman_Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// GLOBAL: LEGOINDY 0x009f2364
extern "C" void *CurTerr;

i32 NuSpecialGetInstanceix(nuhspecial_s *special);

extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOINDY 0x0044a580
void *Condition_OnObjectInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    nuhspecial_s special;
    if (CurTerr != NULL && NuSpecialFind(g_unk00933e94->scn140, &special, name, 1) != 0) {
        return (void *)FindPlatInst(NuSpecialGetInstanceix(&special));
    }
    return (void *)-1;
}

// FUNCTION: LEGOINDY 0x0044a8e0
f32 Condition_SpawnCount(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x204: respawn count.
    if (packet != NULL) {
        return (f32) * (u32 *)((u8 *)packet + 0x204);
    }
    return 0.0f;
}

struct GAMECAMERA_s {
    u8 pad0[0x110];
    nuvec_s dir; // 0x110
    nuvec_s pos; // 0x11c
};

// FUNCTION: LEGOINDY 0x0044a910
f32 Condition_BehindCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        if (obj != NULL) {
            nuvec_s delta;
            NuVecSub(&delta, &obj->v80, &g_unk00933024->pos);
            if (delta.x * g_unk00933024->dir.x + delta.y * g_unk00933024->dir.y + delta.z * g_unk00933024->dir.z < 0.0f) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a9b0
void *Condition_LocatorOnScreenInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return AIPathFindLocator(sys, name);
}

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

// FUNCTION: LEGOINDY 0x0044a9d0
f32 Condition_LocatorOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL) {
        locator = (u8 *)process->locator;
    }
    if (locator != NULL && NuCameraClipTestSphere((nuvec_s *)(locator + 0x10), 0.0f, &numtx_identity) == 0) {
        return 1.0f;
    }
    return 0.0f;
}

i32 ObjBlocking(GameObject_s *object);

// FUNCTION: LEGOINDY 0x0044aa20
f32 Condition_Blocking(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object != NULL && ObjBlocking(object) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044ac70
f32 Condition_CollidingWithOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x1f0: colliding-objects mask; 0x1e8: collision identity mask.
    if (packet != NULL && packet->pe4 != NULL && packet->pd0 != NULL &&
        (*(unsigned __int64 *)((u8 *)packet->pd0 + 0x1f0) & *(unsigned __int64 *)((u8 *)packet->pe4 + 0x1e8)) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

struct ForcePlatAnimData_s {
    u8 pad0[2];
    i16 platform_id; // 0x02
};

struct ForcePlatAnimObj_s {
    ForcePlatAnimObj_s *next; // 0x00
    u8 pad4[0x24 - 4];
    ForcePlatAnimData_s *data; // 0x24
};

struct ForcePlatAnimSet_s {
    u8 pad0[0x24];
    ForcePlatAnimObj_s *objects; // 0x24
};

struct ForcePlatGizmo_s {
    u8 pad0[0x28];
    ForcePlatAnimSet_s *anim_set; // 0x28
};

struct TerrPlatform_s {
    u8 pad0[0x40];
    numtx_s *mtx; // 0x40
    u8 pad44[0x6c - 0x44];
};

struct TerrPlatforms_s {
    u8 pad0[0x68];
    TerrPlatform_s *platforms; // 0x68
};

// FUNCTION: LEGOINDY 0x00449a50
f32 Condition_OnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
    if (force != NULL && packet != NULL && packet->pd0 != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object != NULL && (((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
            i16 platform = *(i16 *)((u8 *)object + 0x24a);
            if (platform == -1) {
                return 0.0f;
            }
            numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
            if (object->position.y >= mtx->m31) {
                for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL; anim = anim->next) {
                    if (platform == anim->data->platform_id) {
                        return 1.0f;
                    }
                }
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449b00
f32 Condition_PlayerOnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
    if (force != NULL && player != NULL) {
        GameObject_s *object = player;
        if ((((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
            i16 platform = *(i16 *)((u8 *)object + 0x24a);
            if (platform == -1) {
                return 0.0f;
            }
            numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
            if (object->position.y >= mtx->m31) {
                for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL; anim = anim->next) {
                    if (platform == anim->data->platform_id) {
                        return 1.0f;
                    }
                }
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449ba0
f32 Condition_EitherPlayerOnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
    if (force != NULL && player != NULL) {
        i32 players = 0;
        if ((((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) && *(i16 *)((u8 *)player + 0x24a) != -1) {
            numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[*(i16 *)((u8 *)player + 0x24a)].mtx;
            if (player->position.y >= mtx->m31) {
                players |= 1;
            }
        }
        if (player2 != NULL && (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) && *(i16 *)((u8 *)player2 + 0x24a) != -1) {
            numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[*(i16 *)((u8 *)player2 + 0x24a)].mtx;
            if (player2->position.y >= mtx->m31) {
                players |= 2;
            }
        }
        if (players != 0) {
            for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL; anim = anim->next) {
                if ((players & 1) && *(i16 *)((u8 *)player + 0x24a) == anim->data->platform_id) {
                    return 1.0f;
                }
                if ((players & 2) && *(i16 *)((u8 *)player2 + 0x24a) == anim->data->platform_id) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00449400
void *Condition_IAmAInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    if (name != NULL && system != NULL) {
        for (i32 index = 0; index < CHARCOUNT; ++index) {
            if (NuStrICmp(CDataList[index].file, name) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)-1;
}

// FUNCTION: LEGOINDY 0x004494b0
void *Condition_OpponentIsAInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    if (name != NULL && system != NULL) {
        for (i32 index = 0; index < CHARCOUNT; ++index) {
            if (NuStrICmp(CDataList[index].file, name) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)-1;
}

i32 GetMenuID();

// FUNCTION: LEGOINDY 0x0044d0e0
f32 Condition_ShopActive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (GetMenuID() == 0xd) {
        return 1.0f;
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x00ac16a0
extern f32 g_unk00ac16a0;

// FUNCTION: LEGOINDY 0x0044d070
f32 Condition_ScreenWipe(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (g_unk00ac16a0 > 0.0f) {
        return 1.0f;
    }
    return 0.0f;
}

struct AILocatorSetIds_s {
    u8 pad0[0x10];
    i8 count; // 0x10
    u8 pad11[0x14 - 0x11];
    u8 *ids; // 0x14
};

// FUNCTION: LEGOINDY 0x0044cdc0
f32 Condition_LocatorIsFirstInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // process +0xa8/+0xac: current locator and set; sys +0x234: locators.
#define PROC_LOCATOR(p) (*(AILocator44_s **)((u8 *)(p) + 0xa8))
#define PROC_SET(p) (*(AILocatorSetIds_s **)((u8 *)(p) + 0xac))
    if (PROC_LOCATOR(process) != NULL && PROC_SET(process) != NULL &&
        PROC_LOCATOR(process) == &(*(AILocator44_s **)((u8 *)sys + 0x234))[PROC_SET(process)->ids[0]]) {
        return 1.0f;
    }
    return 0.0f;
}

struct Unk_WorldApiObjSys {
    u8 pad0[8];
    unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
};

// FUNCTION: LEGOINDY 0x0044cd50
f32 Condition_GotLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    AILocatorSetIds_s *set = (AILocatorSetIds_s *)argument;
    if (set != NULL) {
        AILocator44_s *locator = (AILocator44_s *)process->locator;
        if (locator != NULL) {
            u8 index = locator - *(AILocator44_s **)((u8 *)sys + 0x234);
            for (i32 i = 0; i < set->count; i++) {
                if (index == set->ids[i]) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044acc0
f32 Condition_CollidingWithObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    char *name;
    if (NuStrICmp(str, "Player") == 0) {
        if (((AISysPlayer1_s *)sys)->player_1 != NULL && (OWNER(packet)->collide_with & player->collide_mask) != 0) {
            return 1.0f;
        }
        if (((AISysPlayer1_s *)sys)->player_2 != NULL && (OWNER(packet)->collide_with & player2->collide_mask) != 0) {
            return 1.0f;
        }
    } else if ((name = NuStrIStr(str, "PlayerTakenOver=")) != NULL) {
        name += 16;
        for (i32 i = 0; i < 8; i++) {
            if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) && NuStrICmp(Player[i]->p54->file, name) == 0 &&
                (OWNER(packet)->collide_with & Player[i]->collide_mask) != 0) {
                return 1.0f;
            }
        }
    } else {
        GameObject_s *obj = GetNamedGameObject(sys, str);
        if (obj != NULL && (OWNER(packet)->collide_with & obj->collide_mask) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044a3a0
void *Condition_OffScreenTimerInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044a4b0
void *Condition_RidingElephantInWaterInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044aae0
void *Condition_BeenHitByBatarangInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044ab50
void *Condition_BeenHitByWhipInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOINDY 0x0044abf0
void *Condition_HitPointsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044aea0
void *Condition_XYZPosInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044b440
void *Condition_OnDynamicGrappleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044aa60
void *Condition_BeenHitInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// Counts nothing, as saga-pc's: both arms return 0.
// FUNCTION: LEGOINDY 0x0044b680
f32 Condition_NumForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (OWNER(packet) == NULL) {
        return 0.0f;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c4c0
void *Condition_CharacterRangeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044ca30
void *Condition_BeenTakenOverInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044cac0
void *Condition_OnSpeederBikeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044cb10
void *Condition_UnderPlayerControlInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044cb70
void *Condition_CharacterExistsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// FUNCTION: LEGOINDY 0x0044cd30
void *Condition_GotLocatorInSetInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return AIPathFindLocatorSet(sys, name);
}

// 0x254-byte trigger sets, then per-object set indices.
struct AITRIGGERSETSYS_s {
    struct {
        u8 pad[0x24e];
        i16 active; // 0x24e
        u8 pad250[0x254 - 0x250];
    } sets[32]; // 0x0

    i8 set_index[0x40];  // 0x4a80
    i8 area_index[0x40]; // 0x4ac0
};

// FUNCTION: LEGOINDY 0x0044c160
f32 Condition_MaulShouldRunAway(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    nuvec_s d;
    if (packet->pd0 != NULL) {
        i32 angle;
        d.x = OWNER(packet)->v80.x - 5.5f;
        d.z = OWNER(packet)->v80.z - 3.65f;
        angle = NuAtan2D(d.x, d.z);
        for (i32 i = 0; i < 2; i++) {
            GameObject_s *obj = Player[i];
            if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
                d.x = obj->v80.x - 5.5f;
                d.z = obj->v80.z - 3.65f;
                if (d.x * d.x + d.z * d.z < 25.0f) {
                    i32 a = NuAtan2D(d.x, d.z);
                    if (NuAngSub(a, angle) < 0xe38) {
                        return 1.0f;
                    }
                }
            }
        }
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

// FUNCTION: LEGOINDY 0x0044d1b0
f32 Condition_Side(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL) {
        i32 side = (i32)data;
        if (side == 2) {
            if (packet->pd0->flags1f8 & 0x10000) {
                return 1.0f;
            }
        } else if (side == 1) {
            if ((packet->pd0->flags1f8 & 5) == 0) {
                return 1.0f;
            }
        } else if (side == -1) {
            if (packet->pd0->flags1f8 & 1) {
                return 1.0f;
            }
        } else if (side == 0) {
            if (packet->pd0->flags1f8 & 4) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044d230
f32 Condition_NearestPartyRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    f32 nearest = 1.0e9f;
    if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
        nuvec_s difference;
        for (i32 i = 0; i < 8; i++) {
            GameObject_s *obj = Player[i];
            if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
                f32 distance = NuVecDistSqr(&obj->position, &OWNER(packet)->position, &difference);
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
        if (nearest != 1.0e9f) {
            nearest = NuFsqrt(nearest);
        }
    }
    return nearest;
}

// 0xa8-byte entries at AISYS_s +0x224, picked by AIPACKET_s::origin_index.
struct AIORIGIN_s {
    u8 pad0[0x20];
    nuvec_s pos; // 0x20
    u8 pad2c[0xa8 - 0x2c];
};

// FUNCTION: LEGOINDY 0x0044d320
f32 Condition_NearestPartyRangeToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    f32 nearest = 1.0e9f;
    if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
        AIORIGIN_s *origin = &(*(AIORIGIN_s **)((u8 *)sys + 0x224))[packet->origin_index];
        nuvec_s difference;
        for (i32 i = 0; i < 8; i++) {
            GameObject_s *obj = Player[i];
            if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
                f32 distance = NuVecDistSqr(&obj->position, &origin->pos, &difference);
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
        if (nearest != 1.0e9f) {
            nearest = NuFsqrt(nearest);
        }
    }
    return nearest;
}

// FUNCTION: LEGOINDY 0x0044d430
f32 Condition_NearestPartyXZRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    f32 nearest = 1.0e9f;
    if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
        nuvec_s difference;
        for (i32 i = 0; i < 8; i++) {
            GameObject_s *obj = Player[i];
            if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
                f32 distance = NuVecXZDistSqr(&obj->position, &OWNER(packet)->position, &difference);
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
        if (nearest != 1.0e9f) {
            nearest = NuFsqrt(nearest);
        }
    }
    return nearest;
}

// FUNCTION: LEGOINDY 0x0044c650
f32 Condition_EitherPlayerInMyTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
#define AREA (((AIAREA_s **)process)[0xa4 / 4])
    AISysPlayer1_s *system = (AISysPlayer1_s *)sys;
    if (system != NULL && AREA != NULL) {
        if (system->player_1 != NULL && AREA->owner != NULL &&
            (system->player_1->area_mask & ((unsigned __int64)1 << (AREA - AREA->owner->areas))) != 0) {
            return 1.0f;
        }
        if (system->player_2 != NULL && AREA->owner != NULL &&
            (system->player_2->area_mask & ((unsigned __int64)1 << (AREA - AREA->owner->areas))) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
#undef AREA
}

// FUNCTION: LEGOINDY 0x0044c740
f32 Condition_AnyPartyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (sys != NULL) {
        AIAREA_s *area = (AIAREA_s *)data;
        if (area == NULL) {
            area = ((AIAREA_s **)process)[0xa4 / 4];
        }
        if (area != NULL) {
            for (i32 i = 0; i < 8; i++) {
                GameObject_s *obj = Player[i];
                if (obj != NULL && area->owner != NULL && (obj->area_mask & ((unsigned __int64)1 << (area - area->owner->areas))) != 0) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x0044c7d0
void *Condition_TakenOverInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

// What Action_ThrowItem reads of a carried item: the list node at
// GameObject_s +0xb18 (also the current item) and its type record.
struct ThrowItemType {
    u8 pad0[0xca];
    i16 animation; // 0xca
};

struct ThrowItemNode {
    NULISTLNK links;
    ThrowItemType *type; // 0x8
};

i16 PlayerItemType_FindIXFromName(char *name);
