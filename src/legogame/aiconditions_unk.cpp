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
extern "C" WORLDINFO_s *WORLD;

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
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;
extern "C" GameObject_s *Player[8];

struct Ai445230Data {
    u32 f0;
    u32 f4;
};
struct Unk445de0Obj;
struct WORLDINFO_s;
struct GameObject_s;
struct GameObject_s;
struct nuvec_s;
struct AISYS_s;
struct GoalSpeedObj;

struct GameObject_s;
struct AISYS_s;

i32 GameAIActionParseSpeed(char *, u8 *);
struct NuListHdrView;
struct NuListLnkView;

void NuLinkedListAppend(NuListHdrView *list, NuListLnkView *node);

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

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C++" void *NuSpecialGetInstAnim(void *sp);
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

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x44 - 0x1c];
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

extern "C++" void AISysCharacterSetPath(struct AIPACKET *packet, struct AIPATH *path);

extern "C++" void AISysGetCharacterPathPos(struct AISYS *system, struct APIOBJECT *object, struct AIPACKET *packet, i32 checks, i32 ground);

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

extern "C" i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

static GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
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

struct AILOCATOR {
    char pad0[0x10];
    nuvec_s position;
};

extern "C" f32 debug_condition = 0;

// from lb1 legogame/aiconditions_unk.cpp
i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared, f32 *distance_squared);

// from lb1 legogame/aiconditions_unk.cpp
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

i32 Unk_InlineUser_004485d0(GameObject_s *a, GameObject_s *b, GameObject_s *c);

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
extern "C" f32 Condition_PrefersBrawling(void *system, void *process, Packet_448f20 *packet, char *name, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        if ((packet->owner->character_data->model_flags & 0x80000000) != 0) {
            return 1.0f;
        }
        return 0.0f;
    }
    return 0.0f;
}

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

f32 Condition_IAmAGoody(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet == NULL || packet->pd0 == NULL) {
        return 0.0f;
    }
    if (OWNER(packet)->flags1f8 & 5) {
        return 0.0f;
    }
    return 1.0f;
}

f32 Condition_IAmABaddy(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (OWNER(packet)->flags1f8 & 0x10001) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_IAmANeutral(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (OWNER(packet)->flags1f8 & 4) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_IAmAGoodieBaddie(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (OWNER(packet)->flags1f8 & 0x10000) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_EitherPlayerIsInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

f32 Condition_EitherPlayerIs(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL && argument != NULL &&
        (((AISysPlayer1_s *)sys)->player_1 == argument || ((AISysPlayer1_s *)sys)->player_2 == argument)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_Player1Is(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL && argument != NULL && ((AISysPlayer1_s *)sys)->player_1 == argument) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_Player2Is(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL && argument != NULL && ((AISysPlayer1_s *)sys)->player_2 == argument) {
        return 1.0f;
    }
    return 0.0f;
}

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

struct GIZFORCE_s {
    u8 pad0[0xa0];
    u32 runtime_flags; // 0xa0
};

extern "C" i32 GizForce_GameObjUsingForce(GameObject_s *object, GIZFORCE_s *force);

f32 Condition_UsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (GizForce_GameObjUsingForce(packet->pd0->obj, (GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_PlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (GizForce_GameObjUsingForce(player, (GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_ForceBeingUsed(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZFORCE_s *force = (GIZFORCE_s *)argument;
    // 0x3c: current user.
    if (force != NULL && ((force->runtime_flags & 0x200000) != 0 || ((void **)force)[0x3c / 4] != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_Colliding(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x1f0: 64-bit mask of objects being collided with.
    if (packet != NULL && packet->pd0 != NULL && *(unsigned __int64 *)((char *)packet->pd0 + 0x1f0) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_PlayerXPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->v80.x;
    }
    return 0.0f;
}

f32 Condition_PlayerYPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->v80.y;
    }
    return 0.0f;
}

f32 Condition_PlayerZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->v80.z;
    }
    return 0.0f;
}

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

extern u8 aicreature_sets_alive[16];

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

f32 Condition_InLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24f == (i32)argument) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OpponentInLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pe4 != NULL && ((GameObject_s *)packet->pe4)->b24f == (i32)argument) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_GlynTest(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 1.0f;
}

f32 Condition_Active(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x13e: the packet's reset mode.
    if (packet != NULL && ((u8 *)packet)[0x13e] == 2) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ObstacleOpenedByPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
    if (obstacle != NULL && player != NULL && obstacle->pusher == player) {
        return 1.0f;
    }
    return 0.0f;
}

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

void *Condition_IsVisibleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name;
}

f32 Condition_IsVisible(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    nuhspecial_s special = {0};
    NuSpecialFind(WORLD->scn140, &special, (char *)argument, 1);
    if (NuSpecialExistsFn(&special) != 0) {
        return (f32)NuSpecialGetVisibilityFn(&special);
    }
    return 0.0f;
}

f32 Condition_MySet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return (f32)((u8 *)process)[0xb4];
}

void *Condition_ForcePushingInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
    return name != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(system, name) : NULL;
}

struct GIZTURRET_s {
    u8 pad0[0x13a];
    u16 flags; // 0x13a, bits 4-5: dead
};

// from saga-pc legogame/gameaiscript.cpp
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

f32 Condition_IAmAPartyCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c != -1) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_Player2Active(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player2 != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_NumBaddiesInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return NULL;
}

#include "lb1/legogame/leveldata_unk.h"

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

struct CDATA48_s {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

extern "C" CDATA48_s *CDataList;

i32 GizForce_Complete(GIZFORCE_s *force);

i32 GizForce_AnimComplete(GIZFORCE_s *force);

f32 Condition_EitherPlayerWearingHelmet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return 0.0f;
}

f32 Condition_ForceComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && GizForce_Complete((GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ForceFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && GizForce_AnimComplete((GIZFORCE_s *)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_DigComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        u8 *dig = *(u8 **)argument;
        if (dig != NULL && *(i16 *)(dig + 0x70) == 1) {
            return 1.0f;
        }
    }
    return 0.0f;
}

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

void *Condition_AIOverrideControlInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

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

void *Condition_IsOnScreenInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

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

f32 Condition_PlayerOnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (player != NULL && (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        u8 *object = (u8 *)packet->pd0->obj;
        if (object != NULL && (object[0x24d] != 0 || object[0x24e] != 0)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_InMud(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object != NULL && object->b24f == 6) {
            return 1.0f;
        }
    }
    return 0.0f;
}

static inline f32 NuFmin(f32 a, f32 b) {
    return a < b ? a : b;
}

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
void *Batman_Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

extern "C" void *CurrentTerrain;

extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *special);

extern "C" i32 FindPlatInst(i32 instance);

void *Condition_OnObjectInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    nuhspecial_s special;
    if (CurrentTerrain != NULL && NuSpecialFind(WORLD->scn140, &special, name, 1) != 0) {
        return (void *)FindPlatInst(NuSpecialGetInstanceix(&special));
    }
    return (void *)-1;
}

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

void *Condition_LocatorOnScreenInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return AIPathFindLocator(sys, name);
}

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

f32 Condition_Blocking(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object != NULL && ObjBlocking(object) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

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

f32 Condition_OnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
    if (force != NULL && packet != NULL && packet->pd0 != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object != NULL && (((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
            i16 platform = *(i16 *)((u8 *)object + 0x24a);
            if (platform == -1) {
                return 0.0f;
            }
            numtx_s *mtx = ((TerrPlatforms_s *)CurrentTerrain)->platforms[platform].mtx;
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

f32 Condition_PlayerOnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
    if (force != NULL && player != NULL) {
        GameObject_s *object = player;
        if ((((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
            i16 platform = *(i16 *)((u8 *)object + 0x24a);
            if (platform == -1) {
                return 0.0f;
            }
            numtx_s *mtx = ((TerrPlatforms_s *)CurrentTerrain)->platforms[platform].mtx;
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

f32 Condition_EitherPlayerOnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
    if (force != NULL && player != NULL) {
        i32 players = 0;
        if ((((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) && *(i16 *)((u8 *)player + 0x24a) != -1) {
            numtx_s *mtx = ((TerrPlatforms_s *)CurrentTerrain)->platforms[*(i16 *)((u8 *)player + 0x24a)].mtx;
            if (player->position.y >= mtx->m31) {
                players |= 1;
            }
        }
        if (player2 != NULL && (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) && *(i16 *)((u8 *)player2 + 0x24a) != -1) {
            numtx_s *mtx = ((TerrPlatforms_s *)CurrentTerrain)->platforms[*(i16 *)((u8 *)player2 + 0x24a)].mtx;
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

void *Condition_OffScreenTimerInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

void *Condition_RidingElephantInWaterInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

void *Condition_BeenHitByBatarangInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

void *Condition_BeenHitByWhipInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

void *Condition_HitPointsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

void *Condition_XYZPosInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

void *Condition_OnDynamicGrappleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

void *Condition_BeenHitInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}
