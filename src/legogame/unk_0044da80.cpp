// legogame/unk_0044da80.cpp: ported from lb1.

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

struct AIPATHSYS_s;
struct AIANTINODE;
struct CHARACTERANIM_s;
struct GameObject_s;
struct GAMECHARACTERDATA_s;
struct WORLDINFO_s;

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

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};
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

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

struct GIZFORCE_s {
    u8 pad0[0xa0];
    u32 runtime_flags; // 0xa0
};

#define GIZBUILDIT_BUILD_BUILT 2

extern "C" i32 radios_playing;

extern "C" void *CharIDFromName(char *name);

extern u8 g_unk009a5692;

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

struct AREA_SAVE_s { // size 0x10
    u8 pad0[3];
    u8 area_complete; // 0x03
    u8 pad4[0x10 - 4];
};

struct GAMESAVE_s {
    u8 pad0[0x782c];
    AREA_SAVE_s area_save[72]; // 0x782c
};

extern "C" GAMESAVE_s Game;

struct GameObjectAIView_s {
    u8 pad0[0x374];
    Unk_AIPacketObj *opponent; // 0x374
    f32 opponent_metric;       // 0x378
    u8 pad37c[0x480 - 0x37c];
    u32 flags480; // 0x480
};

extern i16 id_bat;

extern i16 id_snake;

void *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);

i32 RideObject_FindByObj(GameObject_s *object);

extern i32 g_unk00933c7c;

i32 SuperCarry_Carrying(GameObject_s *object);

void *SuperCarry_CarryingType(void *object, void *type);

struct ANIMPACKET_s;

extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

extern u8 g_unk009c475d;

i32 FUN_004b7670(GameObject_s *object);

i16 PlayerItemType_FindIXFromName(char *name);

void *PlayerItemType_Get005d2350(i32 index);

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

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/nucore/numem.h"

extern CHARACTERDATA *CDataList;

struct CHARACTERDATA;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

i32 GizForce_Complete(GIZFORCE_s *force);

f32 Condition_CanHearRadio(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (radios_playing != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_BeingTowed(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && (packet->pd0->obj->flags1414 & 0x400) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// from saga-pc legogame/gameaiscript.cpp
extern "C" f32 Condition_MusicOn(void *system, void *process, void *packet, char *name, void *argument) {
    if (g_unk009a5692 != 0) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_CharacterLoadedInit(AISYS_s *sys, char *argument, AISCRIPT_s *script) {
    return argument != NULL ? CharIDFromName(argument) : NULL;
}

extern "C" f32 Condition_CharacterLoaded(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (argument != NULL && APICharacterLoaded((i32)argument) != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_AreaCompleteInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    return name != NULL ? Area_FindByName(name, NULL) : NULL;
}

f32 Condition_AreaComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    AREADATA_s *area = (AREADATA_s *)argument;
    if (area != NULL && Game.area_save[area->index].area_complete == 1) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ShouldAttackOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        GameObjectAIView_s *object = (GameObjectAIView_s *)packet->pd0->obj;
        if (object->opponent != NULL && object->opponent->obj != NULL && (object->flags480 & 0x800) != 0 &&
            object->opponent_metric < 1.0f && (object->opponent->obj->type15b0 == id_bat || object->opponent->obj->type15b0 == id_snake)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_InSwamp(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && packet->pd0->obj->b24f == 9) {
        return 1.0f;
    }
    return 0.0f;
}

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

f32 Condition_NetworkGameOnGoing(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return 0;
}

void *Condition_EitherPlayerSuperCarryingInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    char *type;
    if (name != NULL && (type = NuStrIStr(name, "type=")) != NULL) {
        return GizmoBlowup_FindType(type + 5, WorldInfo_CurrentlyActive());
    }
    return NULL;
}

f32 Condition_EitherPlayerSuperCarrying(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
            (data != NULL ? (i32)SuperCarry_CarryingType(Player[i], data) : SuperCarry_Carrying(Player[i])) != 0 && g_unk00933c7c != -1 &&
            Player[i]->b9d9 != g_unk00933c7c) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_IsContextAnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && packet->pd0->obj->f98c <= 0.0f) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ContextAnimationFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        GameObject_s *object = packet->pd0->obj;
        f32 *frame = AnimPlaying((ANIMPACKET_s *)((char *)object + 8), object->s9d0, 1, 0);
        if (frame != NULL) {
            return *frame;
        }
    }
    return 0.0f;
}

f32 Condition_OnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && RideObject_FindByObj(packet->pd0->obj) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_AnyPartyOnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL && RideObject_FindByObj(Player[i]) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_NumberOfActiveSwords(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    return g_unk009c475d;
}

f32 Condition_MonkeyHasBanana(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && FUN_004b7670(packet->pd0->obj) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

void *Condition_IsCarryingPlayerItemInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    if (name != NULL) {
        i32 index = PlayerItemType_FindIXFromName(name);
        if (index != -1) {
            return PlayerItemType_Get005d2350(index);
        }
    }
    return NULL;
}

f32 Condition_IsCarryingPlayerItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        NULISTLNK *node = NuLinkedListGetHead((NULISTHDR *)((char *)obj + 0xb00));
        while (node != NULL) {
            if (data == NULL || data == ((void **)node)[2]) {
                return 1.0f;
            }
            node = NuLinkedListGetNext((NULISTHDR *)((char *)obj + 0xb00), node);
        }
    }
    return 0.0f;
}

i32 FUN_004b7600(GameObject_s *object);

f32 FUN_0044e040(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && FUN_004b7600(packet->pd0->obj) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_IAmWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL && (packet->pd0->obj->flags1418 & 0x8000) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_ImAGirl(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        return (f32)((packet->pd0->obj->flags1414 >> 12) & 1);
    }
    return 0.0f;
}

void *Condition_CanGetToNodeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
    AIPATHNODE_s *node;
    if (sys != NULL && ((AISysPathFind_s *)sys)->pathfind != NULL && ((AISysPathFind_s *)sys)->pathfind->set != NULL &&
        (node = AIPathFindNode(sys, ((AISysPathFind_s *)sys)->pathfind->set, name)) != NULL) {
        return (void *)(node - ((AISysPathFind_s *)sys)->pathfind->set->nodes);
    }
    return (void *)-1;
}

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

struct AIPATHSYS_s;
struct AIANTINODE;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;       // 0x48
    f32 idle_speed;       // 0x4c
    f32 tiptoe_speed;     // 0x50
    f32 walk_speed;       // 0x54
    f32 run_speed;        // 0x58
    f32 backwards_factor; // 0x5c
    f32 air_gravity;      // 0x60
    f32 hover_height;     // 0x64
    f32 jump_speed;       // 0x68
    f32 jump_duration;    // 0x6c
    f32 jump_height;      // 0x70
    f32 jump_2_speed;     // 0x74
    u8 pad78[0xd0 - 0x78];
    f32 jump_2_duration;       // 0xd0
    f32 jump_2_height;         // 0xd4
    f32 acceleration;          // 0xd8
    f32 hover_time;            // 0xdc
    f32 collision_radius;      // 0xe0
    f32 maxheadturn;           // 0xe4
    f32 maxheadtilt;           // 0xe8
    f32 headrotrate;           // 0xec
    f32 cloak_up_angle;        // 0xf0
    f32 cloak_down_angle;      // 0xf4
    f32 viewrange;             // 0xf8
    f32 heardistance;          // 0xfc
    f32 max_viewheight;        // 0x100
    f32 min_viewheight;        // 0x104
    f32 turn_rate;             // 0x108
    f32 high_speed_turn_rate;  // 0x10c
    f32 speed_up_time;         // 0x110
    f32 slow_down_time;        // 0x114
    f32 jump_move_speed_scale; // 0x118
    f32 loop_height;           // 0x11c
    f32 blobshadow_size;       // 0x120
    f32 weight;                // 0x124
    f32 stun_die_chance;       // 0x128
    f32 die_air_punch_chance;  // 0x12c

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0x130

    u32 abilities; // 0x134

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0x138

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0x13c

    u32 layer_mask_special;     // 0x140
    u32 layer_mask;             // 0x144
    u32 layer_mask_medium;      // 0x148
    u32 layer_mask_low;         // 0x14c
    u32 layer_mask_dead;        // 0x150
    u32 ride_layers_off;        // 0x154
    f32 mediumres_swapdist;     // 0x158
    f32 lowres_swapdist;        // 0x15c
    u32 shadow_locators;        // 0x160
    u32 thrust_locators;        // 0x164
    u32 splat_locators;         // 0x168
    f32 ai_update_distance[4];  // 0x16c
    u8 ai_update_interval[4];   // 0x17c
    i16 sfx_misc[6];            // 0x180
    i16 sfx_punch_hit;          // 0x18c
    i16 sfx_beepbeep;           // 0x18e
    i16 sfx_phobia;             // 0x190
    i16 s192;                   // 0x192
    i16 weapon_model;           // 0x194
    i16 default_items[5];       // 0x196
    i16 rider_action;           // 0x1a0
    u16 coin_value;             // 0x1a2
    i8 weapon_locator[4];       // 0x1a4
    i8 weapon_shoot_locator[4]; // 0x1a8
    i8 streak_joints[4][2];     // 0x1ac
    i8 hand_locators[2];        // 0x1b4
    i8 grapple_locator[2];      // 0x1b6
    i8 shield_locator;          // 0x1b8
    i8 head_locator;            // 0x1b9
    i8 collision_locator;       // 0x1ba
    i8 thingy_locator;          // 0x1bb
    i8 helmet_locator;          // 0x1bc
    i8 hat_locator;             // 0x1bd
    i8 throw_locator;           // 0x1be
    i8 ride_locator;            // 0x1bf
    i8 poo_locator;             // 0x1c0

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1c1

    u8 pad1c2[0x1c4 - 0x1c2];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};

// from lb1 batman/aiactions_unk.cpp
i32 Action_SetTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 dt) {
    f32 nearest = 1000000000.0f;
    GameObject_s *target = NULL;
    GameObject_s *object = NULL;
    i32 type = -1;
    i32 check_takeover = 0;
    char *type_name = NULL;
    if (first_time) {
        if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
            object = packet->pd0->obj;
        }
        for (i32 index = 0; index < param_count; index++) {
            char *value = NuStrIStr(params[index], "type=");
            if (value != NULL) {
                type_name = value + 5;
            } else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
                Unk_AIPacketObj *api;
                if (GetNamedAPIObjectFn != NULL && (api = GetNamedAPIObjectFn(sys, value + 9)) != NULL) {
                    target = api->obj;
                } else {
                    target = NULL;
                }
            } else if ((value = NuStrIStr(params[index], "maxrange=")) != NULL) {
                f32 range = AIParamToFloat(process, value + 9);
                nearest = range * range;
            } else if (NuStrICmp(params[index], "ifCanTakeover") == 0) {
                check_takeover = 1;
            }
        }
        if (type_name == NULL && target == NULL) {
            return 1;
        }
        for (i32 index = 0; index < CHARCOUNT && type == -1; index++) {
            if (NuStrICmp(CDataList[index].file, type_name) == 0) {
                type = index;
            }
        }
        for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
            GameObject_s *candidate = &Obj[index];
            if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) || candidate->type15b0 != type) {
                continue;
            }
            if (candidate->takeover_target != NULL && candidate->takeover_target != object) {
                continue;
            }
            if (candidate->p1158 != NULL && (candidate->p1158->b9db == 0x3b || candidate->b9db != 0x3b)) {
                continue;
            }
            nuvec_s difference;
            NuVecSub(&difference, &candidate->v80, &packet->pd0->collision_position);
            f32 distance = NuVecMagSqr(&difference);
            if (distance < nearest) {
                nearest = distance;
                target = candidate;
            }
        }
        if (target == NULL && object != NULL) {
            object->takeover_target = NULL;
            return 1;
        }
        if (check_takeover &&
            (target->p1158 != NULL || !(((GameAICharacter *)((struct CHARACTERDATA *)target->p54)->game_character)->flags_13c & 0x40) ||
             (((struct CHARACTERDATA *)object->p54)->model_flags & 0x10))) {
            return 1;
        }
        GameObject_s *previous = object->takeover_target;
        if (previous != NULL && previous->takeover_target != NULL && previous->takeover_target == object) {
            previous->takeover_target = NULL;
        }
        object->takeover_target = target;
        target->takeover_target = object;
    }
    return 1;
}

struct AIPATHSYS_s;
struct AIANTINODE;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

struct PLAYERITEMPLACE_s {
    i16 id;    // 0x00
    u16 mask;  // 0x02
    f32 off0;  // 0x04
    f32 off1;  // 0x08
    f32 off2;  // 0x0c
    i32 rot0;  // 0x10
    i32 rot1;  // 0x14
    i32 rot2;  // 0x18
    f32 scale; // 0x1c
    u8 flags;  // 0x20
    u8 pad21;  // 0x21
    u8 pad22;  // 0x22
    u8 pad23;  // 0x23
};

struct PLAYERITEMTYPE_s {
    char name[0x20];              // 0x00
    char bolt_type[0x10];         // 0x20
    u64 flags;                    // 0x30
    f32 hold_time;                // 0x38
    f32 respawn_time;             // 0x3c
    f32 lifetime;                 // 0x40
    nuvec_s shoot_offset;         // 0x44
    PLAYERITEMPLACE_s hold;       // 0x50
    PLAYERITEMPLACE_s putaway[2]; // 0x74
    i16 level_object;             // 0xbc
    i16 throw_action;             // 0xbe
    i16 bash_action;              // 0xc0
    i16 idle_action;              // 0xc2
    u8 padc4[0xd0 - 0xc4];
    i16 in_action;         // 0xd0
    i16 out_action;        // 0xd2
    i16 shoot_action;      // 0xd4
    i16 shootback_action;  // 0xd6
    i16 shootleft_action;  // 0xd8
    i16 shootright_action; // 0xda
    i16 run_action;        // 0xdc
    i16 walk_action;       // 0xde
    i16 tiptoe_action;     // 0xe0
    i16 jump_action;       // 0xe2
    i16 land_action;       // 0xe4
    i16 sfx_pickup;        // 0xe6
    i16 sfx_putdown;       // 0xe8
    i16 sfx_shoot;         // 0xea
    i16 sfx_smash;         // 0xec
    i16 sfx_update;        // 0xee
    i16 sfx_putaway;       // 0xf0
    i16 sfx_takeout;       // 0xf2
    i16 sfx_bash;          // 0xf4
    u16 plug_mask;         // 0xf6
    i16 terrain_id;        // 0xf8
    u8 max_ammo;           // 0xfa
    u8 bolt_id;            // 0xfb
    i8 rating;             // 0xfc
    i8 putaway_count;      // 0xfd
    u8 index;              // 0xfe
    u8 padff;              // 0xff
    nuhspecial_s special;  // 0x100
    i16 gdeb_kill[3];      // 0x10c
    i16 pdeb_kill[3];      // 0x112
};
struct Unk5f1330Mid;
struct Unk5f1330Obj;
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p);
struct Unk5f1330Obj;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;
extern i32 g_playeritem_lb1x_960_550;
struct TECHNO_s;

struct TECHNO_s {
    u8 pad0[0x40 - 0x0];
    char name[0x10];           // 0x40
    nuvec_s position;          // 0x50
    nuvec_s ground_position;   // 0x5c
    f32 f68;                   // 0x68
    f32 f6c;                   // 0x6c
    struct GameObject_s *user; // 0x70
    f32 f74;                   // 0x74
    i16 s78;                   // 0x78
    u16 s7a;                   // 0x7a
    u8 pad7c[0x80 - 0x7c];
    u16 s80;        // 0x80
    u8 b82;         // 0x82
    u8 target_mode; // 0x83

    union {
        i32 i84; // 0x84
        u8 b84;
    }; // 0x84

    u16 s88;  // 0x88
    u8 pad8a; // 0x8a

    union {
        u8 flags8b; // 0x8b

        struct {
            u8 active : 1;   // bit 0
            u8 visible : 1;  // bit 1
            u8 b2 : 1;       // bit 2
            u8 complete : 1; // bit 3
            u8 done : 1;     // bit 4
            u8 b5 : 1;       // bit 5
        };
    }; // 0x8b

    char name8c[0x10]; // 0x8c
    char name9c[0x1c]; // 0x9c

    union {
        struct GameObject_s *pb8;     // 0xb8, target_mode 1
        struct nuhspecial_s *special; // 0xb8, target_mode 2
        struct GIZMO_s *gizmo;        // 0xb8, target_mode 3
        void *target;
    }; // 0xb8

    f32 fbc;  // 0xbc
    f32 fc0;  // 0xc0
    i16 inst; // 0xc4
};
struct NUHGOBJ_EVAL;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
GameObject_s *FUN_004b7700(GameObject_s *object);
extern i16 g_unk00908a30;

// from lb1 batman/aiactions_unk.cpp
i32 Action_ThrowItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time, f32 dt) {
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 1;
    }
    f32 nearest = 1000000000.0f;
    GameObject_s *target = NULL;
    PLAYERITEM_s *item = NULL;
    i32 type = -1;
    char *type_name = NULL;
    i32 missing = 0;
    i32 no_target = 0;
    if (first_time) {
        GameObject_s *object = packet->pd0->obj;
        for (i32 i = 0; i < param_count; i++) {
            char *value = NuStrIStr(params[i], "chartype=");
            if (value != NULL) {
                type_name = value + 9;
            } else if ((value = NuStrIStr(params[i], "opponent=")) != NULL) {
                target = GetNamedGameObject(sys, value + 9);
            } else if (NuStrIStr(params[i], "monkey_throw") != NULL) {
                target = FUN_004b7700(object);
            } else if (NuStrIStr(params[i], "no_target") != NULL) {
                no_target = 1;
            } else if ((value = NuStrIStr(params[i], "maxrange=")) != NULL) {
                f32 range = AIParamToFloat(process, value + 9);
                nearest = range * range;
            } else if ((value = NuStrIStr(params[i], "item=")) != NULL) {
                PLAYERITEMTYPE_s *item_type = PlayerItemType_FindFromIx((i16)PlayerItemType_FindIXFromName(value + 5));
                if (item_type != NULL) {
                    NULISTHDR *list = &(*(struct nulisthdr_s *)&object->items);
                    for (NULISTLNK *node = NuLinkedListGetHead(list); node != NULL; node = NuLinkedListGetNext(list, node)) {
                        if (((PLAYERITEM_s *)node)->type == item_type) {
                            item = (PLAYERITEM_s *)node;
                            break;
                        }
                    }
                }
                if (item == NULL) {
                    missing = 1;
                }
            }
        }
        if (type_name != NULL || target != NULL || no_target) {
            if (item == NULL && !missing) {
                item = (struct PLAYERITEM_s *)PlayerItems_CurrentItem((struct Unk5f1330Obj *)object);
            }
            if (target == NULL && !no_target) {
                for (i32 i = 0; i < CHARCOUNT; i++) {
                    if (NuStrICmp(CDataList[i].file, type_name) == 0) {
                        type = i;
                        break;
                    }
                }
                for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
                    GameObject_s *candidate = &Obj[index];
                    if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) || candidate->type15b0 != type) {
                        continue;
                    }
                    nuvec_s difference;
                    NuVecSub(&difference, &candidate->v80, &packet->pd0->collision_position);
                    f32 distance = NuVecMagSqr(&difference);
                    if (distance < nearest) {
                        nearest = distance;
                        target = candidate;
                    }
                }
                if (target == NULL) {
                    return 1;
                }
            }
            if (item != NULL) {
                object->b9db = (char)g_playeritem_lb1x_960_550;
                object->flags9e4 &= ~0x40000;
                object->techno = (TECHNO_s *)item;
                object->b9d9 = 2;
                memset(&object->force_target, 0, 0x10);
                object->force_target = target;
                PLAYERITEMTYPE_s *item_type = ((PLAYERITEM_s *)object->techno)->type;
                if (item_type != NULL && item_type->throw_action != -1 &&
                    ((struct CHARACTERMODEL_s *)object->p50)->animations[item_type->throw_action] != NULL) {
                    object->s9d0 = item_type->throw_action;
                } else {
                    object->s9d0 = 0x120;
                }
                if (object->type15b0 == g_unk00908a30) {
                    object->s9d0 = 0x1b3;
                    ((u8 *)object)[0xb3e] = 1;
                }
                object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                if (object->f98c <= 0.0f) {
                    object->f98c = 0.5f;
                }
            }
        }
    }
    return 1;
}

struct ThrowItemType {
    u8 gap0[0xbe - 0x0];
    i16 animation;
};

struct ThrowItemNode {
    NULISTLNK links;
    ThrowItemType *type; // 0x8
};

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
NULISTLNK *NuListGetHead(NULISTHDR *list);
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
struct Unk5f1330Mid;
struct Unk5f1330Obj;
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p);

struct CDATA48_s {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

extern i32 g_unk00960550;
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
