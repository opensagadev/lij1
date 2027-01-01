// legogame/unk_0044b890.cpp: ported from lb1 (tools/mapping/port.py).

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

extern i32 party_under_cover;
// The name the helpers below are recorded with; elsewhere it is WORLD.
extern "C" WORLDINFO_s *WORLD;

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
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;
extern "C" GameObject_s *Player[8];
extern i32 nbaddies_can_see_players;

struct Ai445230Data {
    u32 f0;
    u32 f4;
};

extern "C" i32 NuAngSub(i32 a, i32 b);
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

extern "C" i32 StartupGameFlag0;

void AIPathCnxControlSysReset(Unk443e30View *system);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C++" void *NuSpecialGetInstAnim(void *sp);

extern "C" float NuAnimEndFrameOld(void *animation_data);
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

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x44 - 0x1c];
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

extern f32 drop_back_in_timer;

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))

static GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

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

// AISYS_s is opaque here; only player_1 is evidenced.
struct AISysPlayer1_s {
    u8 pad0[0x1698];
    GameObject_s *player_1; // 0x1698
    GameObject_s *player_2; // 0x169c
};

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

struct GIZFORCE_s {
    u8 pad0[0xa0];
    u32 runtime_flags; // 0xa0
};

#define GIZBUILDIT_BUILD_BUILT 2

struct AILOCATORSET_s;
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// from saga-pc legogame/gameaiscript.cpp
extern "C" i32 FreePlay;

extern "C" struct nugspline_s *ObstacleCamSpl;

extern "C" i32 MiniCutCam;

extern "C" struct GIZSPINNER_s *GizSpinner_FindBySpecialName(struct WORLDINFO_s *world_ptr, char *name);

extern "C" AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

#include "lb1/legogame/leveldata_unk.h"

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

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

i32 instNuGCutSceneIsFinished(void *instance);

struct CUTINFO_s {
    u8 pad0[4];
    u8 *instance; // 0x04, byte 0x88 bit 1: started
};

struct CUTINFO_s *CutScene_Find(struct cutsys_s *system, char *name);

struct SOCK_s { // size 0x184
    u8 pad0[0x184];
};

typedef struct SOCKSYS_s {
    SOCK_s *socks; // 0x00
} SOCKSYS;

struct SOCKPOSITION_s;

f32 MidDistanceFromSockStart(SOCKSYS_s *system, SOCKPOSITION_s *position);

extern "C" SOCK_s *FindSock(SOCKSYS_s *system, char *name);

i32 Hint_CurrentId(void);

i32 Hint_isAvailable(i32 id);

u32 Hint_isComplete(i32 id);

struct MISSIONDATA_s;

struct MISSIONSYS_s;

extern "C" MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

extern "C" u8 *MissionSys;

extern "C" i32 ChallengeMode;

struct AITRIGGERTARGET_s {
    u8 pad0[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[4];
    AIPATHINFO path; // 0x20
    u8 pad3c[0x44 - 0x3c];
};

struct AITRIGGERSET_s { // size 0x254
    u8 pad0[4];
    GIZMO_s *triggers[8];         // 0x04
    AITRIGGERTARGET_s targets[8]; // 0x24
    u8 pad244[0x24c - 0x244];
    u8 trigger_count; // 0x24c
    u8 pad24d[0x24e - 0x24d];
    i16 active; // 0x24e
    u16 flags;  // 0x250
    u8 pad252[0x254 - 0x252];
};

struct AITRIGGERSETSYS_s {
    AITRIGGERSET_s sets[32];
    i8 assigned_set[64];     // 0x4a80, by object index
    i8 assigned_trigger[64]; // 0x4ac0
};

struct Unk00ad1c60 *SuperCarry_FindCoopCarryByObj(void *key);

struct CDATA48_s {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

extern "C" CDATA48_s *CDataList;

i32 GizForce_Complete(GIZFORCE_s *force);

extern "C" i32 GetMenuID();

extern f32 g_unk00ac16a0;

struct Unk_WorldApiObjSys {
    u8 pad0[8];
    u64 line_of_sight[64]; // 0x08, bit per object index
};

struct AILocatorSetIds_s {
    u8 pad0[0x10];
    i8 count; // 0x10
    u8 pad11[0x14 - 0x11];
    u8 *ids; // 0x14
};

// 0xa8-byte entries at AISYS_s +0x224, picked by AIPACKET_s::origin_index.
struct AIORIGIN_s {
    u8 pad0[0x20];
    nuvec_s pos; // 0x20
    u8 pad2c[0xa8 - 0x2c];
};

extern "C" i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);

f32 Condition_ScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    i32 index = (i32)argument;
    if (index >= 0) {
        return process->params[index];
    }
    return 0.0f;
}

void *Condition_AnimationFinishedInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    nuhspecial_s special;
    NuSpecialFind(WORLD->scn140, &special, name, 1);
    return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special) : NULL;
}

f32 Condition_AnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    nuinstanim_s *animation = (nuinstanim_s *)argument;
    if (animation != NULL && !(animation->flags50 & 1)) {
        void *data = WORLD->scn140->instance_animation_data[animation->anim_ix];
        if (data != NULL && animation->ltime >= NuAnimEndFrameOld(data)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

void *Condition_RigidAnimFrameInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    nuhspecial_s special;
    NuSpecialFind(WORLD->scn140, &special, name, 1);
    return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special) : NULL;
}

f32 Condition_RigidAnimFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    nuinstanim_s *animation = (nuinstanim_s *)argument;
    if (animation != NULL) {
        return animation->ltime;
    }
    return 1.0f;
}

void *Condition_CutSceneStartedInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

f32 Condition_CutSceneStarted(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    CUTINFO_s *cut = (CUTINFO_s *)argument;
    if (cut != NULL && cut->instance != NULL && (cut->instance[0x88] & 2) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_CutSceneFinishedInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

f32 Condition_CutSceneFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    CUTINFO_s *cut = (CUTINFO_s *)argument;
    if (cut != NULL && cut->instance != NULL && instNuGCutSceneIsFinished(cut->instance) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_CutSceneExistsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

f32 Condition_CutSceneExists(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_CutScenePlayingInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

f32 Condition_CutScenePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return 0.0f;
}

void *Condition_PlayerInSockInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return FindSock(WORLD->sock_sys, name);
}

f32 Condition_PlayerInSock(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && WORLD->sock_sys != NULL && &WORLD->sock_sys->socks[player->sock_id] == argument) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_SockDistanceToPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && player != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        if (player->sock_id != -1 && player->sock_id == obj->sock_id) {
            return MidDistanceFromSockStart(WORLD->sock_sys, (SOCKPOSITION_s *)&player->sock_pos870) -
                   MidDistanceFromSockStart(WORLD->sock_sys, (SOCKPOSITION_s *)&obj->sock_pos870);
        }
    }
    return 0.0f;
}

f32 Condition_SockDistanceToOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        GameObject_s *opponent = packet->pe4->obj;
        if (obj != NULL && opponent != NULL && opponent->sock_id != -1 && opponent->sock_id == obj->sock_id) {
            return MidDistanceFromSockStart(WORLD->sock_sys, (SOCKPOSITION_s *)&opponent->sock_pos870) -
                   MidDistanceFromSockStart(WORLD->sock_sys, (SOCKPOSITION_s *)&obj->sock_pos870);
        }
    }
    return 0.0f;
}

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

f32 Condition_PlayerDistanceAlongSock(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        return player->sock_distance;
    }
    return 0.0f;
}

f32 Condition_FurthestPlayerDistanceAlongSock(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (player != NULL) {
        if (player2 != NULL && player2->sock_distance > player->sock_distance) {
            return player2->sock_distance;
        }
        return player->sock_distance;
    }
    return 0.0f;
}

f32 Condition_FinishedSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        GameObject_s *object = packet->pd0->obj;
        if (object->movement_spline != NULL) {
            if (object->movement_spline_finished != 0) {
                return 1.0f;
            }
            return 0.0f;
        }
        return 1.0f;
    }
    return -1.0f;
}

f32 Condition_CurrentHintId(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return Hint_CurrentId();
}

void *Condition_HintAvailableInit(AISYS_s *sys, char *argument, AISCRIPT_s *script) {
    return argument != NULL ? (void *)NuAToI(argument) : NULL;
}

f32 Condition_HintAvailable(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && Hint_isAvailable((i32)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_HintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && Hint_isComplete((i32)argument) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

extern "C" f32 Condition_Freeplay(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    return (f32)FreePlay;
}

extern "C" f32 Condition_Indy(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    return (f32)StartupGameFlag0;
}

f32 Condition_MissionMode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (Mission_Active(NULL) != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_MissionWon(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (MissionSys != NULL && MissionSys[0x1d] == 2) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ChallengeMode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (ChallengeMode != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_PSP(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

f32 Condition_BoltsDontGetDeflectedBack(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && (packet->pd0->obj->flags1410 & 0x20) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_PS2(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

f32 Condition_CheatProgress(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

f32 Condition_BigJumpComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj->b9db == 0x1f) {
        return 0.0f;
    }
    return 1.0f;
}

void *Condition_RespawnLocatorIsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? AIPathFindLocator(sys, name) : NULL;
}

f32 Condition_RespawnLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x1b4: the packet's respawn locator.
    if (argument != NULL && packet != NULL && ((void **)packet)[0x1b4 / 4] == argument) {
        return 1.0f;
    }
    return 0.0f;
}

extern "C" f32 Condition_InMiniCut(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (MiniCutCam != 0 || (name != NULL && ObstacleCamSpl != NULL)) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_DropBackInTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return drop_back_in_timer;
}

f32 Condition_PartyUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (party_under_cover != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_NumBaddiesThatCanSeePlayers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return (f32)nbaddies_can_see_players;
}

f32 Condition_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (WORLD->ai_trigger_set_sys == NULL) {
        return 0.0f;
    }
    if (packet != NULL && packet->pd0 != NULL) {
        u8 index = OWNER(packet)->b259;
        if (WORLD->ai_trigger_set_sys->assigned_trigger[index] != -1 &&
            WORLD->ai_trigger_set_sys->sets[WORLD->ai_trigger_set_sys->assigned_set[index]].active != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_HelpWithCarry(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    GameObject_s *obj;
    if (packet != NULL && packet->pd0 != NULL && ((obj = packet->pd0->obj) == Player[0] || obj == Player[1])) {
        GameObject_s *other = Obj;
        if (packet->pd0->obj == other) {
            other++;
        }
        if (SuperCarry_FindCoopCarryByObj(other) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_PartyContainsDroids(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    for (i32 index = 0; index < 8; ++index) {
        GameObject_s *object = Player[index];
        if (object != NULL && (object->flags1fc & 1) && (object->flags1fc & 0x1000) && (object->flags1410 & 0x4000000) == 0 &&
            (object->p54->model_flags & 0x10) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_CannotReachDestination(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x1f0: packet runtime flags.
    if (packet != NULL && (((u32 *)packet)[0x1f0 / 4] & 0x400000) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

extern "C" void *Condition_EitherPlayerPushingSpinnerInit(AISYS *system, char *name, AISCRIPT *script) {
    return GizSpinner_FindBySpecialName(WORLD, name);
}

f32 Condition_EitherPlayerPushingSpinner(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    void *spinner = argument;
    if (spinner != NULL) {
        if (player != NULL && player->b9db == 0x28 && (void *)player->techno == spinner) {
            return 1.0f;
        }
        if (player2 != NULL && player2->b9db == 0x28 && (void *)player2->techno == spinner) {
            return 1.0f;
        }
    }
    return 0.0f;
}

void *Condition_CharacterRangeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

f32 Condition_CharacterRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (packet != NULL && packet->pd0 != NULL && object != NULL) {
        nuvec_s difference;
        return NuVecDist(&object->position, &packet->pd0->pos5c, &difference);
    }
    return 1.0e9f;
}

f32 Condition_BeenSpawned(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    // 0x138: the packet's spawn slot, -1 when not spawned.
    if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c == -1 && ((u8 *)packet)[0x138] == 0xff) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_TakeOverTargetInTriggerAreaInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? AISysFindArea(sys, name) : NULL;
}

f32 Condition_TakeOverTargetInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL) {
        AIAREA_s *area = (AIAREA_s *)data;
        GameObject_s *target = NULL;
        i32 index;
        if (area == NULL) {
            area = ((AIAREA_s **)process)[0xa4 / 4];
        }
        index = area - ((AIAreaOwner_s *)WORLD->aiSys2bf8)->areas;
        if (packet->pd0->obj != NULL) {
            target = packet->pd0->obj->takeover_target;
        }
        if (((AISysPlayer1_s *)sys)->player_1 != NULL && target != NULL && (target->area_mask & ((u64)1 << index)) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_EitherPlayerInMyTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
#define AREA (((AIAREA_s **)process)[0xa4 / 4])
    AISysPlayer1_s *system = (AISysPlayer1_s *)sys;
    if (system != NULL && AREA != NULL) {
        if (system->player_1 != NULL && AREA->owner != NULL &&
            (system->player_1->area_mask & ((u64)1 << (AREA - AREA->owner->areas))) != 0) {
            return 1.0f;
        }
        if (system->player_2 != NULL && AREA->owner != NULL &&
            (system->player_2->area_mask & ((u64)1 << (AREA - AREA->owner->areas))) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
#undef AREA
}

void *Condition_AnyPartyInTriggerAreaInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? AISysFindArea(sys, name) : NULL;
}

f32 Condition_AnyPartyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (sys != NULL) {
        AIAREA_s *area = (AIAREA_s *)data;
        if (area == NULL) {
            area = ((AIAREA_s **)process)[0xa4 / 4];
        }
        if (area != NULL) {
            for (i32 i = 0; i < 8; i++) {
                GameObject_s *obj = Player[i];
                if (obj != NULL && area->owner != NULL && (obj->area_mask & ((u64)1 << (area - area->owner->areas))) != 0) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

void *Condition_TakenOverInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

f32 Condition_TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    GameObject_s *obj = (GameObject_s *)data;
    if (obj == NULL) {
        if (str != NULL) {
            if (NuStrICmp(str, "Opponent") == 0) {
                obj = packet->pd0->obj;
                if (((AIPACKET_s *)obj->process290)->pe4 == NULL) {
                    return 0.0f;
                }
                obj = ((AIPACKET_s *)obj->process290)->pe4->obj;
            } else if (NuStrICmp(str, "TakeoverTarget") == 0) {
                obj = packet->pd0->obj;
                if (obj != NULL && obj->takeover_target != NULL) {
                    obj = obj->takeover_target;
                } else {
                    obj = NULL;
                }
            }
        } else if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
            obj = packet->pd0->obj;
        }
    }
    if (obj != NULL && obj->p1158 != NULL && obj->b9db != 0x3b) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_PlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (player != NULL && player->p1158 != NULL && player->b9db != 0x3b) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_EitherPlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    GameObject_s *obj = NULL;
    if (str != NULL) {
        obj = GetNamedGameObject(sys, str);
    }
    if (str == NULL) {
        if ((player != NULL && player->p1158 != NULL && player->b9db != 0x3b) ||
            (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b)) {
            return 1.0f;
        }
    } else if (obj != NULL) {
        if (player != NULL && player->p1158 != NULL && NuStrICmp(player->p54->file, str) == 0 && player->b9db != 0x3b) {
            return 1.0f;
        }
        if (player2 != NULL && player2->p1158 != NULL && NuStrICmp(player2->p54->file, str) == 0 && player2->b9db != 0x3b) {
            return 1.0f;
        }
    }
    return 0.0f;
}

void *Condition_BeenTakenOverInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

f32 Condition_BeenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object == NULL && packet->pd0 != NULL) {
        object = packet->pd0->obj;
    }
    if (object != NULL && object->p1158 != NULL && object->b9db == 0x3b) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_OnSpeederBikeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

f32 Condition_OnSpeederBike(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

void *Condition_UnderPlayerControlInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

f32 Condition_UnderPlayerControl(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    GameObject_s *object = (GameObject_s *)argument;
    if (object != NULL && (object->flags1fc & 0x80) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_CharacterExistsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    GameObject_s *obj = NULL;
    if (name != NULL && sys != NULL) {
        obj = GetNamedGameObject(sys, name);
    }
    return obj;
}

f32 Condition_CharacterExists(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_CharacterTypeExists(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    i32 type = (i32)data;
    if (type != 0) {
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
            GameObject_s *object = &Obj[i];
            if (object->type15b0 == type) {
                return 1.0f;
            }
        }
        return 0.0f;
    }
    return 0.0f;
}

f32 Condition_LastAttackerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        if (obj->last_attacker != NULL) {
            nuvec_s d;
            return NuVecDist(&obj->position, &obj->last_attacker->position, &d);
        }
    }
    return 1000000000.0f;
}

f32 Condition_LastAttackerIsActivePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL) {
        GameObject_s *attacker = packet->pd0->obj->last_attacker;
        if (attacker != NULL && (attacker->b1fc & 0x80)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

void *Condition_GotLocatorInSetInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return AIPathFindLocatorSet(sys, name);
}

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

f32 Condition_GotOpponentLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    GameObject_s *object;
    GameObject_s *opponent;
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        object = packet->pd0->obj;
        if (object->b9db == 0x1b) {
            opponent = object->force_target;
            if (opponent != NULL && (WORLD->api_object_sys->line_of_sight[OWNER(packet)->b259] & ((u64)1 << opponent->b259)) != 0) {
                return 1.0f;
            }
        } else {
            opponent = (GameObject_s *)packet->pe4;
            if (opponent != NULL && (WORLD->api_object_sys->line_of_sight[OWNER(packet)->b259] & ((u64)1 << opponent->b259)) != 0) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_EmptyTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *name, void *data) {
    i32 character = -1;
    if (name != NULL && sys != NULL) {
        for (i32 index = 0; index < CHARCOUNT && character == -1; ++index) {
            if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, name) == 0) {
                character = index;
            }
        }
        for (i32 i = 0; i < HIGHGAMEOBJECT; ++i) {
            GameObject_s *object = &Obj[i];
            if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && (object->flags1f8 & 0x400) && object->type15b0 == character) {
                if (object->takeover_target == NULL || object->p1158 == NULL || object->p1158->b9db != 0x3b) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

f32 Condition_HasTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && packet->pd0->obj->takeover_target != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_TakeOverRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        GameObject_s *target = packet->pd0->obj->takeover_target;
        if (target != NULL) {
            return NuVecDist(&target->position, &packet->pd0->pos5c, NULL);
        }
    }
    return 1e9f;
}

f32 Condition_GotVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL && (((u8 *)packet->pd0)[0x128c] & 2)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ScreenWipe(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (g_unk00ac16a0 > 0.0f) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_HeadTurnRestricted(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        return (f32)((packet->pd0->obj->flags1410 >> 18) & 1);
    }
    return 0.0f;
}

f32 Condition_ShopActive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (GetMenuID() == 0xd) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_OpponentToPlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL && sys != NULL && ((AISysPlayer1_s *)sys)->player_1 != NULL) {
        nuvec_s difference;
        return NuVecDist(&((AISysPlayer1_s *)sys)->player_1->position, &packet->pe4->pos5c, &difference);
    }
    return 1.0e9f;
}

f32 Condition_OpponentPathPosRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    AISCRIPTPROCESS_s *ai;
    if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL && (ai = packet->pe4->ai) != NULL) {
        nuvec_s difference;
        return NuVecDist(&packet->pd0->pos5c, (nuvec_s *)((char *)ai + 0x174), &difference);
    }
    return 1.0e9f;
}

f32 Condition_OpponentRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pe4 != NULL) {
        return NuFabs(packet->pe4->pos5c.y - packet->pd0->pos5c.y);
    }
    return 1.0e9f;
}

void *Condition_GizmoOutputInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? GizmoFindByName(WORLD->gizmoSys2b0c, -1, name) : NULL;
}

f32 Condition_GizmoOutput0(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 0, 1);
    }
    return 0.0f;
}

f32 Condition_GizmoOutput1(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 1, 1);
    }
    return 0.0f;
}

f32 Condition_GizmoOutput2(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL) {
        return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 2, 1);
    }
    return 0.0f;
}
