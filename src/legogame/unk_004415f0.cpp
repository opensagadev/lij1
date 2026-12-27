// legogame/unk_004415f0.cpp: ported from lb1 (tools/mapping/port.py).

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

// The name the helpers below are recorded with; elsewhere it is WORLD.
extern WORLDINFO_s *WORLD;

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

i32 Unk_InlineUser_00442bb0(char *a, char *b, char *c) {
    return IsSpecialRouteCharacterSkipped(a) + IsSpecialRouteCharacterSkipped(b) + IsSpecialRouteCharacterSkipped(c);
}

char *FUN_00442d90(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL && CurrentStoryCList[index].model_id != -1) {
        return apicharsys->chars[CurrentStoryCList[index].model_id].name;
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
