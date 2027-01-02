// legogame/unk_004442e0.cpp: ported from lb1.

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
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0090d614 = 0.5f;
char AIProcessor_OutputName[92] = {'P', 'r', 'o', 'c', 'e', 's', 's', 'i', 'n', 'g', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, -92, -31, -127};
i32 g_unk0090d674 = -1;
i32 g_unk0090d678 = -1;
extern "C" {
    f32 g_unk0090d67c = 2.0f;
    f32 g_unk0090d680 = 1.0f;
    f32 idealgoalrange = 1.5f;
    f32 engagefiretime = 1.5f;
    f32 aitol = 0.5f;
    f32 direction_scale = 1e+02f;
}
f32 test_missile_scale = 8.0f;
f32 g_unk0090d6b4 = 0.1f;

extern f32 drop_back_in_timer;
extern i16 id_DUMMYCHAR;
extern i16 id_DUMMYCHARB;
extern i16 id_DUMMYCHARC;
extern nuvec_s plr_lastpos;

typedef struct ai_control_slot_s { // size 0xa8
    NULISTLNK links;               // 0x00

    union {
        u8 unknown_08[0xa0];

        struct {
            u8 pad8_c[0x4];
            f32 xz_range;
            u8 pad10_18[0x8];
            i32 gizmo_output;
            u32 on_flags;
            u32 off_flags;
            i32 on_frames[32];
            u8 target_type;
            u8 pada5_a6[0x1];
            u16 flags_word;
        };

        struct {
            u8 pad8_c_2[0x4];
            i32 fake_animation_id;
        };

        struct {
            u8 pad8_c_3[0x4];
            struct FLOWBOX *flowbox;
        };

        struct {
            u8 pad8_c_4[0x4];
            struct GIZBUILDIT_s *buildit;
        };

        struct {
            u8 pad8_c_5[0x4];
            struct GIZDIG_s *dig;
        };

        struct {
            u8 pad8_c_6[0x4];
            struct GIZFORCE_s *force;
        };

        struct {
            u8 pad8_c_7[0x4];
            struct GIZMOBLOWUP_s *blowup;
        };

        struct {
            u8 pad8_c_8[0x4];
            struct GIZMO_s *gizmo;
        };

        struct {
            u8 pad8_c_9[0x4];
            struct GIZOBSTACLE_s *obstacle;
        };

        struct {
            u8 pad8_c_10[0x4];
            struct GRAPPLE_s *grapple;
        };

        struct {
            u8 pad8_c_11[0x4];
            struct ZIPUP_s *zipup;
        };

        struct {
            u8 pad8_c_12[0x4];
            struct instnugcutscene_s *cutscene;
        };

        struct {
            u8 pad8_c_13[0x4];
            nuhspecial_s special;
        };
    }; // 0x08
} AI_CONTROL_SLOT;

typedef struct ai_control_system_s { // size 0x18
    i32 capacity;                    // 0x00
    AI_CONTROL_SLOT *controllers;    // 0x04
    NULISTHDR available;             // 0x08
    NULISTHDR active;                // 0x10
} AI_CONTROL_SYSTEM;

static i32 AtOnce_maxAttackers = 1;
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
extern float g_unk009bbee8[];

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

struct GIZFORCE_s;
struct instnugcutscene_s;
struct cut_scene_load_s;
typedef struct cut_scene_load_s CUT_SCENE_LOAD;

struct cut_load_camera_target_s {
    NUVEC *target;   // 0x00
    f32 start_frame; // 0x04
    f32 duration;    // 0x08
    i8 target_index; // 0x0c
    u8 unknown_d[3]; // 0x0d
};
typedef struct cut_load_camera_target_s CUT_LOAD_CAMERA_TARGET;

struct cut_load_camera_state_s {
    u8 flags;        // 0x00
    u8 event_index;  // 0x01
    u8 unknown_2[2]; // 0x02
};
typedef struct cut_load_camera_state_s CUT_LOAD_CAMERA_STATE;

struct cut_load_camera_instance_s {
    CUT_LOAD_CAMERA_TARGET *targets; // 0x00
    CUT_LOAD_CAMERA_STATE *states;   // 0x04
    u8 state_index;                  // 0x08
    i8 camera_index;                 // 0x09
    u8 next_target_index;            // 0x0a
    u8 target_capacity;              // 0x0b
    u8 target_count;                 // 0x0c
    u8 focus_state_index;            // 0x0d
    i8 focus_index;                  // 0x0e
    u8 unknown_f;                    // 0x0f
};
typedef struct cut_load_camera_instance_s CUT_LOAD_CAMERA_INSTANCE;

struct cut_load_rigid_instance_s {
    nuhspecial_s special; // 0x00
    u8 state_index;       // 0x0c
    u8 visible;           // 0x0d
    u8 unknown_e[2];      // 0x0e
};
typedef struct cut_load_rigid_instance_s CUT_LOAD_RIGID_INSTANCE;

struct cut_load_rigid_instance_system_s {
    CUT_LOAD_RIGID_INSTANCE *rigids; // 0x00
};
typedef struct cut_load_rigid_instance_system_s CUT_LOAD_RIGID_INSTANCE_SYSTEM;
struct cut_load_character_instance_s;
typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;

struct cut_load_character_instance_system_s {
    CUT_LOAD_CHARACTER_INSTANCE *characters; // 0x00
};
typedef struct cut_load_character_instance_system_s CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;
struct cut_load_locator_instance_system_s;

struct cut_load_trigger_entry_s {
    char *name;         // 0x00
    u8 unknown_4[0x30]; // 0x04
};
typedef struct cut_load_trigger_entry_s CUT_LOAD_TRIGGER_ENTRY;

struct cut_load_trigger_flag_s {
    u16 unknown_0; // 0x00
    u8 flags;      // 0x02
    u8 unknown_3;  // 0x03
};
typedef struct cut_load_trigger_flag_s CUT_LOAD_TRIGGER_FLAG;

struct cut_load_trigger_owner_s {
    u8 unknown_0[8]; // 0x00
    i32 count;       // 0x08

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRY *entries;
        CUT_LOAD_TRIGGER_FLAG *trigger_states;
    }; // 0x0c
};
typedef struct cut_load_trigger_owner_s CUT_LOAD_TRIGGER_OWNER;

struct cut_load_trigger_state_s {
    u8 state_index;  // 0x00
    u8 unknown_1[3]; // 0x01
};
typedef struct cut_load_trigger_state_s CUT_LOAD_TRIGGER_STATE;

struct cut_load_trigger_instance_s {
    CUT_LOAD_TRIGGER_OWNER *owner;  // 0x00
    CUT_LOAD_TRIGGER_STATE *states; // 0x04
};
typedef struct cut_load_trigger_instance_s CUT_LOAD_TRIGGER_INSTANCE;

struct instnugcutscene_s {
    struct instnugcutscene_s *next;     // 0x00
    struct instnugcutscene_s *previous; // 0x04
    char name[16];                      // 0x08
    NUMTX matrix;                       // 0x18
    CUT_SCENE_LOAD *scene;              // 0x58
    CUT_SCENE_LOAD *saved_scene;        // 0x5c
    NUVEC center;                       // 0x60
    NUVEC bounds_min;                   // 0x6c
    NUVEC bounds_max;                   // 0x78
    f32 radius_squared;                 // 0x84

    union {
        u32 flags_88; // CutInstFlag_e

        struct {
            u32 advancing : 1;        // 0x1
            u32 playing : 1;          // 0x2
            u32 paused : 1;           // 0x4
            u32 loop : 1;             // 0x8
            u32 ping_pong : 1;        // 0x10
            u32 hold_first_frame : 1; // 0x20
            u32 auto_start : 1;       // 0x40
            u32 flags_88_bits_7_9 : 3;
            u32 visible : 1;              // 0x400
            u32 suspended : 1;            // 0x800
            u32 ended : 1;                // 0x1000
            i32 repeat_count : 5;         // 0x88:13
            u32 reverse : 1;              // 0x40000
            u32 synchro : 8;              // 0x88:19
            u32 next_stream_ready : 1;    // 0x8000000
            i32 active_stream_buffer : 1; // 0x88:28
            u32 streamed : 1;             // 0x20000000
            u32 skipping : 1;             // 0x40000000
            u32 flags_88_bit_31 : 1;
        };
    }; // 0x88

    union {
        u32 flags_8c; // CutPlayFlag_e

        struct {
            i32 skip_frames : 4;
            u32 skippable : 1;       // 0x10
            u32 sfx_fixup : 1;       // 0x20
            u32 hold_last_frame : 1; // 0x40
            u32 stream_loading : 1;  // 0x80
            u32 flags_8c_bit_8 : 1;
            u32 lock_player : 1; // 0x200
            u32 stream_skip : 1; // 0x400
            u32 flags_8c_bit_11 : 1;
            u32 camera_changed : 1; // 0x1000
            i32 flags_8c_bit_13 : 1;
            u32 flags_8c_bit_14 : 1;
        };
    }; // 0x8c

    f32 current_frame;                                           // 0x90
    f32 render_frame;                                            // 0x94
    f32 rate;                                                    // 0x98
    CUT_LOAD_CAMERA_INSTANCE *camera_instance;                   // 0x9c
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xa0
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xa4
    struct cut_load_locator_instance_system_s *locator_instance; // 0xa8
    CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xac
    struct instnugcutscene_s *chained_instance;                  // 0xb0
    void (*end_callback)(struct instnugcutscene_s *);            // 0xb4
    u32 unknown_b8;                                              // 0xb8

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    }; // 0xbc
    struct nugscn_s *scene_owner;                     // 0xc4
    CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;        // 0xc8
    u8 unknown_cc[12];                                // 0xcc
    u16 skip_countdown;                               // 0xd8
    u8 unknown_da[5];                                 // 0xda
    u8 stream_index;                                  // 0xdf
    f32 accumulated_duration;                         // 0xe0
    f32 elapsed;                                      // 0xe4
    f32 alpha;                                        // 0xe8
    volatile VARIPTR pending_stream;                  // 0xec
    u32 allocation_size;                              // 0xf0
    struct instnugcutscene_s *queued_stream_instance; // 0xf4
};

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);

struct cut_load_camera_s {
    NUMTX matrix;      // 0x00
    u8 flags;          // 0x40
    u8 unknown_41;     // 0x41
    u8 animation_node; // 0x42
    u8 focus_flags;    // 0x43
    f32 focal_length;  // 0x44
    f32 f_stop;        // 0x48
    u8 unknown_4c[4];  // 0x4c
};
typedef struct cut_load_camera_s CUT_LOAD_CAMERA;

struct state_anim_s {
    u16 count;        // 0x00
    u16 unknown_0002; // 0x02
    f32 *times;       // 0x04
    u8 *values;       // 0x08
};
typedef struct state_anim_s STATE_ANIM;

struct cut_load_camera_system_s {
    i32 count;                         // 0x00
    CUT_LOAD_CAMERA *cameras;          // 0x04
    void *animation;                   // 0x08
    STATE_ANIM *state_animation;       // 0x0c
    i8 starting_camera;                // 0x10
    i8 target_camera_map[11];          // 0x11
    void *focus_animation;             // 0x1c
    STATE_ANIM *focus_state_animation; // 0x20
};
typedef struct cut_load_camera_system_s CUT_LOAD_CAMERA_SYSTEM;
struct NUANIMDATA2_SKELETAL;

struct cut_load_locator_s {
    NUMTX matrix;                           // 0x00
    NUVEC pivot;                            // 0x40
    f32 scale;                              // 0x4c
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u32 unknown_54;                         // 0x54
    u8 flags;                               // 0x58
    u8 type_index;                          // 0x59
    u8 joint_index;                         // 0x5a
    u8 tracks_self;                         // 0x5b
    u8 unknown_5c[8];                       // 0x5c
};
typedef struct cut_load_locator_s CUT_LOAD_LOCATOR;

struct cut_load_rigid_s {
    NUMTX matrix;                           // 0x00
    char *name;                             // 0x40
    struct nugscn_s *scene;                 // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIM *state_animation;            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    }; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 unknown_5b;    // 0x5b
};
typedef struct cut_load_rigid_s CUT_LOAD_RIGID;

struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids; // 0x00
    u16 count;              // 0x04
    u16 unused;             // 0x06
};
typedef struct cut_load_rigid_system_s CUT_LOAD_RIGID_SYSTEM;
struct cut_load_character_s;
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters; // 0x00
    u16 count;                      // 0x04
};
typedef struct cut_load_character_system_s CUT_LOAD_CHARACTER_SYSTEM;

struct cut_load_locator_type_s {
    char *name;         // 0x00
    u8 flags;           // 0x04
    u8 unknown_5;       // 0x05
    u16 function_index; // 0x06
    u32 unknown_8;      // 0x08
};
typedef struct cut_load_locator_type_s CUT_LOAD_LOCATOR_TYPE;

struct cut_load_locator_system_s {
    CUT_LOAD_LOCATOR *locators;   // 0x00
    CUT_LOAD_LOCATOR_TYPE *types; // 0x04
    u8 count;                     // 0x08
    u8 type_count;                // 0x09
    u8 unknown_a[2];              // 0x0a
};
typedef struct cut_load_locator_system_s CUT_LOAD_LOCATOR_SYSTEM;

struct cut_load_trigger_event_s {
    i16 index;                   // 0x00
    u16 unknown_2;               // 0x02
    char *name;                  // 0x04
    STATE_ANIM *state_animation; // 0x08
};
typedef struct cut_load_trigger_event_s CUT_LOAD_TRIGGER_EVENT;

struct cut_load_trigger_system_s {
    i32 count;                      // 0x00
    CUT_LOAD_TRIGGER_EVENT *events; // 0x04
};
typedef struct cut_load_trigger_system_s CUT_LOAD_TRIGGER_SYSTEM;
struct cut_load_character_animation_s;

struct cut_scene_load_s {
    i32 version;                                                 // 0x00
    i32 string_delta;                                            // 0x04
    f32 duration;                                                // 0x08
    char *strings;                                               // 0x0c
    CUT_LOAD_CAMERA_SYSTEM *camera_system;                       // 0x10
    CUT_LOAD_RIGID_SYSTEM *rigid_system;                         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system;                 // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;                     // 0x1c
    CUT_LOAD_BOUNDS *bounds;                                     // 0x20
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system;                     // 0x24
    i32 relocation_delta;                                        // 0x28
    char *filename;                                              // 0x2c
    void *stream_buffer_0;                                       // 0x30
    void *stream_buffer_1;                                       // 0x34
    u32 flags;                                                   // 0x38
    i32 stream_buffer_size;                                      // 0x3c
    u8 last_stream;                                              // 0x40
    u8 unknown_41;                                               // 0x41
    u16 total_stream_frames;                                     // 0x42
    struct nugscn_s *scene;                                      // 0x44
    void *extra_scene;                                           // 0x48
    u32 stream_buffer_offset;                                    // 0x4c
    struct cut_load_character_animation_s *character_animations; // 0x50
    u16 *focus_indices;                                          // 0x54
    i32 loaded_size;                                             // 0x58
};

struct GIZBUILDIT_s {
    u8 pad0[0x6d];
    u8 build_state; // 0x6d
};

struct GIZDIG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u8 pad1c[0x28 - 0x1c];
    nuvec_s v28;             // 0x28
    GAMEANIMSET_s *anim_set; // 0x34
    void *p38;               // 0x38
    void *p3c;               // 0x3c
    void *p40;               // 0x40
    f32 f44;                 // 0x44
    f32 f48;                 // 0x48
    f32 f4c;                 // 0x4c
    u8 pad50[0x58 - 0x50];
    u32 flags58; // 0x58
    u8 pad5c[0x6c - 0x5c];
    f32 f6c; // 0x6c
    u16 u70; // 0x70
    u16 u72; // 0x72
    u16 u74; // 0x74
    u16 u76; // 0x76
    u8 pad78[0x7a - 0x78];
    i16 sfx_process; // 0x7a
    i16 s7c;         // 0x7c
    u16 score;       // 0x7e
    i16 s80;         // 0x80
    i16 s82;         // 0x82
    nuvec_s v84;     // 0x84
    f32 f90;         // 0x90
    u8 pad94[0x98 - 0x94];
    u8 b98; // 0x98
    u8 pad99[0x9c - 0x99];

    union {
        u32 flags; // 0x9c

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 : 8;
            u32 b10 : 1;
            u32 : 1;
            u32 b12 : 1;
            u32 : 2;
            u32 b15 : 1;
            u32 : 5;
            u32 b21 : 1;
        };
    }; // 0x9c
};

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
    union {
        numtx_s matrix; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    nuvec_s initial_position; // 0x40
    nuvec_s screen_pos;       // 0x4c
    nuvec_s mid_position;     // 0x58
    nuvec_s bounds_min;       // 0x64
    nuvec_s bounds_max;       // 0x70
    nuvec_s decal_offset;     // 0x7c
    nuvec_s f88;              // 0x88
    nuvec_s shadow_offset;    // 0x94

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    }; // 0xa0

    u32 draw_flags;                 // 0xa4
    u16 sa8;                        // 0xa8
    u16 saa;                        // 0xaa
    i32 score;                      // 0xac
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    f32 fb8;                        // 0xb8
    f32 fbc;                        // 0xbc
    f32 fc0;                        // 0xc0
    f32 fc4;                        // 0xc4
    f32 fc8;                        // 0xc8
    f32 decal_scale;                // 0xcc
    f32 fd0;                        // 0xd0
    f32 fd4;                        // 0xd4
    f32 respawn_timer;              // 0xd8
    f32 fdc;                        // 0xdc
    f32 reflect_y;                  // 0xe0
    void *antinode;                 // 0xe4
    u16 decal_rot_x;                // 0xe8
    u16 decal_rot_y;                // 0xea
    u16 decal_rot_z;                // 0xec
    u16 shadow_rot_x;               // 0xee
    u16 shadow_rot_y;               // 0xf0
    u16 shadow_rot_z;               // 0xf2
    u16 rot_x;                      // 0xf4
    u16 rot_y;                      // 0xf6
    u16 rot_z;                      // 0xf8
    u16 pickup_x_rotation;          // 0xfa
    u16 pickup_y_rotation;          // 0xfc
    char name[0x10];                // 0xfe
    i16 platform_id;                // 0x10e
    i16 platform_id2;               // 0x110
    u8 pad112[0x118 - 0x112];
    u8 b118;         // 0x118
    i8 score_mult;   // 0x119
    u8 b11a;         // 0x11a
    u8 b11b;         // 0x11b
    i8 b11c;         // 0x11c
    u8 b11d;         // 0x11d
    i8 throw_spin_x; // 0x11e

    union {
        struct {
            u16 b122_0 : 1;         // 0x122
            u16 transform_type : 2; // 0x122 bits 1-2
            u16 b122_3 : 1;         // 0x122 bit 3
            u16 b122_4 : 1;         // 0x122 bit 4
            u16 b122_5 : 1;         // 0x122 bit 5
            u16 b122_6 : 1;         // 0x122 bit 6
            u16 b122_7 : 1;         // 0x122 bit 7
            u16 b122_8 : 1;         // 0x122 bit 8
            u16 b122_9 : 1;         // 0x122 bit 9
            u16 b122_10 : 1;        // 0x122 bit 10
        };

        u16 b122; // 0x122
    }; // 0x11f

    u8 b121; // 0x121
    u16 torpedo_type : 3;
    f32 scale; // 0x124
};
struct FLOWBOXACTION_s;

struct FLOWBOX {
    u8 parent_count;      // 0x00
    u8 loop_parent_count; // 0x01
    u8 child_count;       // 0x02
    u8 type;              // 0x03

    union { // size 0x4
        i32 runtime_id;

        struct {                            // size 0x4
            u8 ai_trigger_group;            // 0x04
            u8 unknown_05_trigger_group[3]; // 0x05
        };
    }; // 0x04

    u8 last_process_frame; // 0x08
    u8 loop_checksum;      // 0x09

    union { // size 0x2
        u16 state_flags;

        struct {                       // size 0x2
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
            u16 unk0b : 1;             // 0x0a:11
            u16 output_only : 1;       // 0x0a:12
            u16 story_mode : 1;        // 0x0a:13
            u16 freeplay : 1;          // 0x0a:14
        };
    }; // 0x0a

    union {
        void *data;                      // 0x0c
        u8 *condition_data;              // 0x0c
        struct FLOWBOXACTION_s *actions; // 0x0c
    }; // 0x0c

    FLOWBOX **parents;  // 0x10
    FLOWBOX **children; // 0x14
    u8 *output_indices; // 0x18
    char *name;         // 0x1c
};

extern float g_unk009bc36c[1];
struct Giz00485520;
i32 GizForce_Complete(Giz00485520 *g);
struct Giz00485520;

struct ZIPUP_s {
    char name[0x10];               // 0x00
    nuvec_s lower_position;        // 0x10
    nuvec_s hook_origin;           // 0x1c
    nuvec_s upper_position;        // 0x28
    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    nuvec_s hook_position;         // 0x38
    nuvec_s rider_start_offset;    // 0x44
    nuvec_s rider_target_position; // 0x50
    GameObject_s *occupant;        // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 pad66[0x68 - 0x66];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1;
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;
    u16 visible : 1;
    u16 in_use : 1;
    u16 b9 : 1;
    u16 b10 : 1;
    u8 pad6a[0x6c - 0x6a];
    f32 lower_ground_height; // 0x6c
    f32 upper_ground_height; // 0x70
    u16 lower_x_rotation;    // 0x74
    u16 upper_x_rotation;    // 0x76
    u16 lower_z_rotation;    // 0x78
    u16 upper_z_rotation;    // 0x7a
    i16 lower_sfx;           // 0x7c
    i16 upper_sfx;           // 0x7e
    u8 lower_b100;           // 0x80
    u8 upper_b101;           // 0x81
};

struct GRAPPLEROPEPOINT_s {
    nuvec_s pos; // 0x00
    u8 padc[0x24 - 0xc];
};
typedef struct GRAPPLEROPEPOINT_s GRAPPLEROPEPOINT;

struct GRAPPLE_s {
    char name[0x10];         // 0x00
    nuvec_s position;        // 0x10
    u8 has_terrain_platform; // 0x1c
    u8 b1d;                  // 0x1d

    union {
        u8 b1e; // 0x1e, the low byte of the flags

        struct {
            u16 active : 1;     // 0x1e
            u16 visible : 1;    // 0x1e bit 1
            u16 disabled : 1;   // 0x1e bit 2
            u16 reversed : 1;   // 0x1e bit 3
            u16 b4 : 1;         // 0x1e bit 4
            u16 no_special : 1; // 0x1e bit 5
            u16 b6 : 2;         // 0x1e bits 6-7
            u16 b8 : 8;         // 0x1f
        };
    }; // 0x1e

    u16 y_rotation;                  // 0x20
    u16 x_rotation;                  // 0x22
    nuvec_s ground_position;         // 0x24
    nuvec_s hook_position;           // 0x30
    nuvec_s shadow_probe_position;   // 0x3c
    u16 ground_x_rotation;           // 0x48
    u16 ground_z_rotation;           // 0x4a
    f32 f4c;                         // 0x4c
    f32 rope_length;                 // 0x50
    void *attached_object;           // 0x54
    f32 f58;                         // 0x58
    GRAPPLEROPEPOINT rope_points[6]; // 0x5c
    nuvec_s target_rope_points[6];   // 0x134
    nuhspecial_s display_special;    // 0x17c
    char name2[0x10];                // 0x188
    struct GIZMO_s *gizmo;           // 0x198
};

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

// from lb1 batman/gameai_unk.cpp
void FUN_00444440(AI_CONTROL_SYSTEM *system) {
    AI_CONTROL_SLOT *controller;
    i32 end;
    i32 frame;
    nuinstanim_s *animation;
    instnugcutscene_s *cut;
    i32 active;
    u16 flags;
    if (system == NULL) {
        return;
    }
    controller = (AI_CONTROL_SLOT *)NuLinkedListGetHead(&system->active);
    while (controller != NULL) {
        controller->flags_word &= (u16)~0x20u;
        active = 1;
        switch (controller->target_type) {
            case 0: {
                if ((controller->flags_word & 4) != 0 && NuSpecialGetVisibilityFn(&controller->special) == 0) {
                    active = 0;
                    break;
                }
                nuhspecial_s *sp = &controller->special;
                animation = (struct nuinstanim_s *)NuSpecialGetInstAnim(sp);
                if (animation != NULL && sp->scene->instance_animation_data[animation->anim_ix] != NULL) {
                    void *data = sp->scene->instance_animation_data[animation->anim_ix];
                    end = (i32)NuAnimEndFrameOld(data);
                    if (end > 1024) {
                        end = 1024;
                    }
                    frame = (i32)animation->ltime;
                    if (frame < 1) {
                        frame = 1;
                    } else if (frame > end) {
                        frame = end;
                    }
                } else {
                    frame = 1;
                }
                --frame;
                active = controller->on_frames[frame / 32] & (1 << (frame % 32));
                break;
            }
            case 1:
                cut = controller->cutscene;
                end = (i32)cut->scene->duration;
                if (end > 1024) {
                    end = 1024;
                }
                frame = (i32)cut->current_frame;
                if (frame < 1) {
                    frame = 1;
                } else if (frame > end) {
                    frame = end;
                }
                --frame;
                active = controller->on_frames[frame / 32] & (1 << (frame % 32));
                break;
            case 2:
                if (controller->buildit->build_state != 2) {
                    active = 0;
                }
                break;
            case 11:
                if (controller->dig->u70 != 1) {
                    active = 0;
                }
                break;
            case 3:
                if (GizmoGetOutput(WORLD->gizmoSys2b0c, controller->gizmo, controller->gizmo_output, 1) == 0) {
                    active = 0;
                }
                break;
            case 4:
                if ((controller->blowup->output_flags & 1) != 0) {
                    active = 0;
                } else {
                    active = 1;
                }
                break;
            case 6:
                if (controller->flowbox->finished == 0) {
                    active = 0;
                }
                break;
            case 5:
                end = (i32)g_unk009bbee8[controller->fake_animation_id];
                if (end > 1024) {
                    end = 1024;
                }
                frame = (i32)g_unk009bc36c[controller->fake_animation_id];
                if (frame < 1) {
                    frame = 1;
                } else if (frame > end) {
                    frame = end;
                }
                --frame;
                active = controller->on_frames[frame / 32] & (1 << (frame % 32));
                break;
            case 7:
                if (GizForce_Complete((struct Giz00485520 *)controller->force) == 0) {
                    active = 0;
                }
                break;
            case 8:
                if (controller->obstacle->parts->state != 2) {
                    active = 0;
                }
                break;
            case 9: {
                if (!controller->zipup->active || !controller->zipup->visible) {
                    active = 0;
                }
                break;
            }
            case 10: {
                if (!controller->grapple->active || !controller->grapple->visible) {
                    active = 0;
                }
                break;
            }
        }
        if (active != 0) {
            controller->flags_word |= 0x20;
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->open = (u8)((controller->flags_word >> 3) & 1);
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] &= ~controller->off_flags;
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] |= controller->on_flags;
            flags = controller->flags_word;
            if ((flags & 2) != 0) {
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~flags & 1] &= ~controller->off_flags;
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~controller->flags_word & 1] |= controller->on_flags;
            }
        } else {
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->open = (u8)((controller->flags_word >> 4) & 1);
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] &= ~controller->on_flags;
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] |= controller->off_flags;
            flags = controller->flags_word;
            if ((flags & 2) != 0) {
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~flags & 1] &= ~controller->on_flags;
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~controller->flags_word & 1] |=
                    controller->off_flags;
            }
        }
        controller = (AI_CONTROL_SLOT *)NuLinkedListGetNext(&system->active, &controller->links);
    }
}

// from lb1 batman/gameai_unk.cpp
extern "C" i32 oneAtOnce_CanAttack(GameObject_s *obj, GameObject_s *target) {
    if (obj == NULL) {
        return 0;
    }
    if ((*(u32 *)((u8 *)obj + 0x1378) & 0x4000) == 0) {
        return 1;
    }
    if (obj->b1528 == 0xff) {
        return 0;
    }
    return Player[obj->b1528] == target;
}

struct Unk448a10Inner {
    char pad0[0x24c];
    i8 group;
};

struct Unk448a10Owner {
    char pad0[0x374];
    Unk448a10Inner *inner;
};
struct Unk448a10Api;

struct Unklb1x_448_a10Obj {
    u8 pad0[0x80 - 0x0];
    nuvec_s collision_position;
    u8 pad8c[0x1fc - 0x8c];
    u32 flags_1fc;
    u8 pad200[0x374 - 0x200];
    Unk448a10Api *opponent;
    u8 pad378[0x1416 - 0x378];
    u8 flags_1416;
    u8 pad1417[0x1528 - 0x1417];
    u8 slot;
    u8 pad1529[0x15a8 - 0x1529];
};

struct Unk448a10Api {
    Unklb1x_448_a10Obj *owner; // 0x0
};

struct Unk448a10Obj {
    u8 pad0[0x80 - 0x0];
    nuvec_s collision_position;
    u8 pad8c[0x1fc - 0x8c];
    u32 flags_1fc;
    u8 pad200[0x374 - 0x200];
    Unk448a10Api *opponent;
    u8 pad378[0x1378 - 0x378];
    u32 flags_1416; // 0x1378
    u8 pad137c[0x1528 - 0x137c];
    u8 slot;
    u8 pad1529[0x15b0 - 0x1529];
};

struct Unk448a10Ent {
    Unk448a10Obj *obj;
    f32 distance;
};

struct Unk448a10Row {
    Unk448a10Ent ents[17];
};

extern Unk448a10Row g_unk009bbf00[8];
extern f32 g_unk0090d4f0;
extern f32 g_unk0090d4f4;
extern i32 AtOnce_attackersPerRow;

// from lb1 legogame/gameai_unk.cpp
extern "C" f32 oneAtOnce_GetHoldRange(GameObject_s *owner_) {
    Unk448a10Owner *owner = (Unk448a10Owner *)owner_;
    i32 n = 0;
    i32 row = 0;
    i32 group = owner->inner->group;
    if ((u32)group <= 8) {
        i32 j = 0;
        Unk448a10Obj *o = g_unk009bbf00[group].ents[0].obj;
        while (o != 0 && j < 17) {
            if ((void *)o == (void *)owner) {
                return (f32)row * g_unk0090d4f0 + g_unk0090d4f4;
            }
            if (o->slot == 0xff) {
                n++;
            }
            if (n >= AtOnce_attackersPerRow) {
                row++;
                n = 0;
            }
            j++;
            o = g_unk009bbf00[group].ents[j].obj;
        }
        return g_unk0090d4f4;
    }
    return 0.75f;
}
struct GIZMOSYS_s;
struct GIZMO_s;
struct Giz00485520;

i32 GizForce_Complete(Giz00485520 *g);
struct Unklb1x_448_a10Obj;

extern f32 g_unk0090d4f0;
extern f32 g_unk0090d4f4;

// from saga-pc legogame/gameai.cpp
void oneAtOnce_SetNumAttackers(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    if (attackers > 4) {
        attackers = 4;
    }
    AtOnce_maxAttackers = attackers;
}

static i32 AtOnce_attackersPerRow = 32;

// from saga-pc legogame/gameai.cpp
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    AtOnce_attackersPerRow = attackers;
}

// TCS layout, from saga-pc nu2api/nucore/nulist.h

// TCS layout, from saga-pc legoapi/ai/core/gameai.h

void AIPathCnxControlSysReset(AI_CONTROL_SYSTEM *);

void UnkSetClampedF32(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0090d4f0 = x;
}

void UnkSetClampedF32B(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0090d4f4 = x;
}

extern Unk448a10Row g_unk009bbf00[8];

// from lb1 legogame/gameai_unk.cpp
void oneAtOnce_MaintainArray(void) {
    Unk448a10Obj *previous_attackers[8][4];
    i32 attacker_count[8] = {0, 0, 0, 0};
    i32 previous_count[8] = {0, 0, 0, 0};
    Unk448a10Obj *object;
    i32 index;
    i32 player_index;
    i32 slot;
    i32 previous;
    i32 sort_slot;
    u8 old_player;
    f32 distance;

    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        object = &((Unk448a10Obj *)Obj)[index];
        if (object == NULL || (object->flags_1fc & 1) == 0 || (object->flags_1fc & 0x1000) == 0 || object->opponent == NULL ||
            (object->flags_1416 & 0x4000) == 0) {
            continue;
        }
        old_player = object->slot;
        if (old_player != 0xff) {
            previous_attackers[old_player][previous_count[old_player]++] = object;
        }
        object->slot = 0xff;
        for (player_index = 0; player_index < 8; ++player_index) {
            if (Player[player_index] != NULL && object->opponent->owner == (Unklb1x_448_a10Obj *)Player[player_index]) {
                slot = attacker_count[player_index];
                g_unk009bbf00[player_index].ents[slot].obj = object;
                g_unk009bbf00[player_index].ents[slot].distance =
                    NuVecDistSqr(&((Unk448a10Obj *)Player[player_index])->collision_position, &object->collision_position, NULL);
                ++attacker_count[player_index];
                break;
            }
        }
    }
    for (player_index = 0; player_index < 8; ++player_index) {
        g_unk009bbf00[player_index].ents[attacker_count[player_index]].obj = NULL;
        g_unk009bbf00[player_index].ents[attacker_count[player_index]].distance = 1e9f;
    }
    for (player_index = 0; player_index < 8; ++player_index) {
        if (Player[player_index] == NULL) {
            continue;
        }
        for (slot = 0; g_unk009bbf00[player_index].ents[slot].obj != NULL; ++slot) {
            for (previous = 0; previous < 4; ++previous) {
                if (previous_attackers[player_index][previous] == g_unk009bbf00[player_index].ents[slot].obj) {
                    g_unk009bbf00[player_index].ents[slot].distance = (f32)((f64)g_unk009bbf00[player_index].ents[slot].distance * 0.75);
                }
            }
            for (sort_slot = 0; sort_slot < attacker_count[player_index] - slot; ++sort_slot) {
                if (g_unk009bbf00[player_index].ents[sort_slot].distance > g_unk009bbf00[player_index].ents[sort_slot + 1].distance) {
                    distance = g_unk009bbf00[player_index].ents[sort_slot].distance;
                    object = g_unk009bbf00[player_index].ents[sort_slot].obj;
                    g_unk009bbf00[player_index].ents[sort_slot].obj = g_unk009bbf00[player_index].ents[sort_slot + 1].obj;
                    g_unk009bbf00[player_index].ents[sort_slot].distance = g_unk009bbf00[player_index].ents[sort_slot + 1].distance;
                    g_unk009bbf00[player_index].ents[sort_slot + 1].obj = object;
                    g_unk009bbf00[player_index].ents[sort_slot + 1].distance = distance;
                }
            }
        }
        for (slot = 0; slot < AtOnce_maxAttackers && g_unk009bbf00[player_index].ents[slot].obj != NULL; ++slot) {
            g_unk009bbf00[player_index].ents[slot].obj->slot = (u8)player_index;
        }
    }
}

struct AIGROUP_s;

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
    i16 in_action;                // 0xc4
    i16 out_action;               // 0xc6
    i16 shoot_action;             // 0xc8
    i16 shootback_action;         // 0xca
    i16 shootleft_action;         // 0xcc
    i16 shootright_action;        // 0xce
    i16 run_action;               // 0xd0
    i16 walk_action;              // 0xd2
    i16 tiptoe_action;            // 0xd4
    i16 jump_action;              // 0xd6
    i16 land_action;              // 0xd8
    i16 sfx_pickup;               // 0xda
    i16 sfx_putdown;              // 0xdc
    i16 sfx_shoot;                // 0xde
    i16 sfx_smash;                // 0xe0
    i16 sfx_update;               // 0xe2
    i16 sfx_putaway;              // 0xe4
    i16 sfx_takeout;              // 0xe6
    i16 sfx_bash;                 // 0xe8
    u16 plug_mask;                // 0xea
    i16 terrain_id;               // 0xec
    u8 max_ammo;                  // 0xee
    u8 bolt_id;                   // 0xef
    i8 rating;                    // 0xf0
    i8 putaway_count;             // 0xf1
    u8 index;                     // 0xf2
    u8 padff;                     // 0xf3
    nuhspecial_s special;         // 0xf4
    i16 gdeb_kill[3];             // 0x100
    i16 pdeb_kill[3];             // 0x106
};

extern i32 g_unk009c4198;
i32 Arcade_GetMode(u32 *flags);
struct CHARACTERMODEL_s;
struct CHARACTERDATA;
struct APIANIMATION_s;

struct APICHARSYS_s {
    i32 character_count;        // 0x00
    i32 model_capacity;         // 0x04
    i32 model_id_capacity;      // 0x08
    i32 permanent_model_count;  // 0x0c
    i32 loaded_model_count;     // 0x10
    i32 animation_capacity;     // 0x14
    CHARACTERMODEL_s *models;   // 0x18
    i16 *playermodelids;        // 0x1c
    CHARACTERDATA *char_data;   // 0x20
    APIANIMATION_s *animations; // 0x24
    i32 i28;                    // 0x28
    i32 animation_count;        // 0x2c
    i32 i30;                    // 0x30
    void *set_creature_lights;  // 0x34
};

extern APICHARSYS_s *apicharsys;
GameObject_s *AddCreature(u32 idx, void *arg);
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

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

struct GAMECHARACTERDATA_s {
    u8 pad0[0xa0];
    f32 viewrange;      // 0xa0
    f32 heardistance;   // 0xa4
    f32 max_viewheight; // 0xa8
    f32 min_viewheight; // 0xac
    u8 padb0[0x17c - 0xb0];
    u8 hit_points;        // 0x17c
    u8 shield_hit_points; // 0x17d
};

void InitPlayerAI(GameObject_s *object_);
struct PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, struct PLAYERITEMTYPE_s *type, struct GIZMOBLOWUP_s *blowup, i32 held,
                                         i32 current, i32 def, f32 f);
void FUN_005d9300(GameObject_s *obj, i32 current);
struct SPLINEPOS_s;
extern "C" void InitSplinePosition(struct SPLINEPOS_s *position, struct nugspline_s *spline, f32 distance, i32 looping);

struct SPLINEPOS_s {
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

extern "C" void PointAlongSpline(struct nugspline_s *spline, f32 along, NUVEC *position, u16 *angle, u16 *pitch, i32 looping);
void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);
void ResetPlayerMoves(GameObject_s *object_);
void GetTopBot(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
struct RUMBLE_PACKET_RESOURCE;
void ResetRumble(struct RUMBLE_PACKET_RESOURCE *packet);

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};
struct RTL_DATA;
void FUN_00613220(void *c, RTL_DATA *b, void *a);
struct RTL_SET;

struct SOCKROT_s {
    u16 x; // 0x00
    u16 y; // 0x02
};
typedef struct SOCKROT_s SOCKROT;

struct SOCKPOSITION_s {
    u8 unknown_0;              // 0x00
    i8 sock_index;             // 0x01
    i16 segment;               // 0x02
    f32 ratio;                 // 0x04
    NUVEC midpoint;            // 0x08
    NUVEC camera_position;     // 0x14
    SOCKROT camera_rotation;   // 0x20
    SOCKROT midpoint_rotation; // 0x24
    i16 next_segment;          // 0x28
    i8 candidate_count;        // 0x2a
    u8 flags;                  // 0x2b
    f32 distance;              // 0x2c
    f32 normalized_distance;   // 0x30
    u32 candidate_mask;        // 0x34
};

extern i32 Door_NextSock;

struct SOCKSEGMENT_s {
    NUVEC min;               // 0x00
    NUVEC max;               // 0x0c
    NUVEC planes[6];         // 0x18
    NUVEC midpoint;          // 0x60
    NUVEC next_midpoint;     // 0x6c
    f32 length;              // 0x78
    f32 distance_from_start; // 0x7c
};
typedef struct SOCKSEGMENT_s SOCKSEGMENT;
struct SockObject;

struct SOCK_s {
    struct nugspline_s *cam;     // 0x00
    struct nugspline_s *a;       // 0x04
    struct nugspline_s *b;       // 0x08
    struct nugspline_s *c;       // 0x0c
    struct nugspline_s *d;       // 0x10
    struct nugspline_s *mid;     // 0x14
    struct nugspline_s *left;    // 0x18
    struct nugspline_s *right;   // 0x1c
    struct nugspline_s *look;    // 0x20
    struct nugspline_s *lateral; // 0x24
    struct nugspline_s *trackin; // 0x28
    struct nugspline_s *limit;   // 0x2c
    u16 length;                  // 0x30
    u8 valid;                    // 0x32

    union {
        u8 looped;
        u8 looping; // 0x33
    }; // 0x33

    SOCKSEGMENT *segments;  // 0x34
    SOCKROT *cam_rotations; // 0x38
    SOCKROT *mid_rotations; // 0x3c
    NUVEC min;              // 0x40
    NUVEC max;              // 0x4c
    NUVEC center;           // 0x58
    f32 extent;             // 0x64
    u16 flags;              // 0x68
    u16 player_flags;       // 0x6a
    u8 pad6c;               // 0x6c
    u8 look_ahead_segments; // 0x6d
    u16 input_yaw;          // 0x6e
    u8 pad70[0x74 - 0x70];
    f32 mid_force_inner_radius;     // 0x74
    f32 mid_force_outer_radius;     // 0x78
    f32 look_scale;                 // 0x7c
    f32 look_width;                 // 0x80
    f32 look_height;                // 0x84
    f32 look_ratio_xz;              // 0x88
    f32 look_ratio_y;               // 0x8c
    f32 camera_position_seek;       // 0x90
    f32 camera_angle_seek;          // 0x94
    f32 loop_length;                // 0x98
    f32 camera_local_x_ratio;       // 0x9c
    f32 camera_vertical_ratio;      // 0xa0
    f32 camera_lateral_ratio;       // 0xa4
    NUVEC camera_arena_offset;      // 0xa8
    f32 camera_rail_offset;         // 0xb4
    NUVEC camera_arena_blend;       // 0xb8
    f32 camera_distance_to_target;  // 0xc4
    f32 camera_pullback_ratio;      // 0xc8
    f32 single_player_pullback;     // 0xcc
    f32 two_player_pullback;        // 0xd0
    f32 camera_height_above_ground; // 0xd4
    f32 camera_shake;               // 0xd8
    u32 overlap_exclusion_mask[1];  // 0xdc
    char name[0x10];                // 0xe0
    f32 overlap_blend_ratio;        // 0xf0
    struct SockObject *objects;     // 0xf4
    u16 object_count;               // 0xf8

    struct {
        u8 value;
        i8 edge;
    }; // 0xfa

    struct {
        u8 value;
        i8 edge;
    } blend_entries[4]; // 0xfc

    i32 blend_count;              // 0x104
    f32 f108;                     // 0x108
    f32 f10c;                     // 0x10c
    f32 f110;                     // 0x110
    f32 f114;                     // 0x114
    f32 f118;                     // 0x118
    f32 f11c;                     // 0x11c
    f32 camera_tilt_angle_change; // 0x120
    f32 camera_tilt_angle_rate;   // 0x124
    f32 f128;                     // 0x128
    i32 f12c;                     // 0x12c
    f32 f130;                     // 0x130
    i32 f134;                     // 0x134
    i32 f138;                     // 0x138
    u8 pad13c[0x184 - 0x13c];
};
typedef struct SOCK_s SOCK;

struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
};

extern i32 complexsockposition_forcesock;
typedef struct SOCKSYS_s SOCKSYS;
typedef struct SOCKPOSITION_s SOCKPOSITION;
void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);
void ComplexSockAngles(SOCKROT *angles);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room, i16 room, struct nugscn_s *scene);
extern "C" i32 reset_restart;
struct AIPACKET;
struct AIPATH;
void AISysCharacterSetPath(struct AIPACKET *packet, struct AIPATH *path);
struct AIPACKET;
struct AIPATH;
void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position, AIPATHCNX_s *connection, i32 direction);
struct AISYS;
struct APIOBJECT;
struct AIPACKET;
void AISysGetCharacterPathPos(struct AISYS *system, struct APIOBJECT *object, struct AIPACKET *packet, i32 checks, i32 ground);
struct AISYS;
struct APIOBJECT;
struct AIPACKET;
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);
void FUN_004b8c70(GameObject_s *obj);
void FUN_004dc920(GameObject_s *o_);
void GameObjectOrigin(GameObject_s *object);
extern u8 aicreature_sets_alive[16];
int rtlDynamicAlloc(void);
i32 rtlDynamicSetType(i32 id, i32 type);
i32 rtlDynamicEnable(i32 id, i32 enabled);

extern i16 g_unk00908850;

// from lb1 batman/gameai_unk.cpp
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, AIPATHINFO_s *path_info_, AIGROUP_s *group,
                                 i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item) {
    AIPATHINFO_s *path_info = path_info_;
    GameObject_s *obj;
    GameObject_s *object;
    NUVEC point;
    NUVEC offset;
    u16 yaw;
    i32 pitch;
    AIROW_s *row;
    u32 column;
    if (position == NULL && spline == NULL) {
        return NULL;
    }
    if (g_unk009c4198 != 0 && model != g_unk00908850) {
        return NULL;
    }
    if (Arcade_GetMode(NULL) == 0 || (u32)model > 0x153 || apicharsys->playermodelids[model] == -1) {
        return NULL;
    }
    obj = AddCreature(model, NULL);
    object = obj;
    if (object != NULL) {
        object->flags1f8 |= 0x400;
        if (WORLD->area != NULL && (WORLD->area->flags & 0x8000) != 0) {
            if ((apicharsys->char_data[model].model_flags & 0x200) != 0) {
                object->flags1f8 |= 4;
            } else if ((apicharsys->char_data[model].model_flags & 4) == 0) {
                object->flags1f8 |= 1;
            }
        } else {
            if ((apicharsys->char_data[model].model_flags & 0x200) != 0) {
                object->flags1f8 |= 4;
            } else if ((apicharsys->char_data[model].model_flags & 4) != 0) {
                object->flags1f8 |= 1;
            }
        }
        object->flags1580 |= 1;
        if ((apicharsys->char_data[model].model_flags & 0x1000) != 0) {
            object->flags1580 |= 4;
        }
        object->view_distance = apicharsys->char_data[model].game_character->viewrange;
        object->hear_distance = apicharsys->char_data[model].game_character->heardistance;
        object->max_view_height = apicharsys->char_data[model].game_character->max_viewheight;
        object->min_view_height = apicharsys->char_data[model].game_character->min_viewheight;
        object->flags480 &= ~0x5000;
        object->flags140c &= ~0x2007;
        object->nearest_opponent = NULL;
        object->antinode_timer = 0.0f;
        object->pending_nearest_opponent = NULL;
        object->pending_nearest_metric = 1000000000.0f;
        (*(struct GameObject_s **)&object->p374) = NULL;
        object->pending_opponent = NULL;
        object->pending_opponent_metric = 1000000000.0f;
        object->mask270 = 0;
        object->mask13c8 = 0;
        object->alert_target_timer = 0.0f;
        object->f13e4 = 0.0f;
        object->alert_target = NULL;
        InitPlayerAI(obj);
        if (item != NULL) {
            if (item != (struct PLAYERITEMTYPE_s *)-1) {
                PlayerItems_AddItem(obj, item, NULL, 1, 1, 1, item->lifetime);
            }
        } else {
            FUN_005d9300(obj, 1);
        }
        if (spline != NULL) {
            InitSplinePosition(&(*(struct SPLINEPOS_s *)&object->movement_spline), spline, 0.0f, spline_mode);
            PointAlongSpline((*(struct SPLINEPOS_s *)&object->movement_spline).spline,
                             (*(struct SPLINEPOS_s *)&object->movement_spline).along, &point, &yaw, (u16 *)&pitch,
                             (*(struct SPLINEPOS_s *)&object->movement_spline).looping);
            object->u246 = object->yaw58 = (*(u16 *)&object->facing_angle) = yaw;
            object->pitch_angle = (u16)-pitch;
            if (spline_offset != NULL) {
                object->movement_spline_offset = *spline_offset;
                if (object->movement_spline_offset.x != 0.0f || object->movement_spline_offset.y != 0.0f ||
                    object->movement_spline_offset.z != 0.0f) {
                    NuVecRotateX(&offset, &object->movement_spline_offset, object->pitch_angle);
                    NuVecRotateY(&offset, &offset, object->u246);
                    NuVecAdd(&point, &point, &offset);
                }
            }
            object->position = point;
        } else {
            object->position = *position;
            (*(u16 *)&object->facing_angle) = object->yaw58 = object->u246 = (u16)angle;
            if (group != NULL) {
                AddToAIGroup(group, (APIOBJECT_s *)object);
                offset.x = ((object->group_column + 1) / 2) * group->x_spacing;
                if ((object->group_column & 1) != 0) {
                    offset.x = -offset.x;
                }
                offset.y = 0.0f;
                offset.z = -group->z_spacing * object->group_row;
                NuVecRotateY(&offset, &offset, angle);
                NuVecAdd(&object->position, &object->position, &offset);
            }
        }
        ResetPlayerMoves(object);
        object->v80 = object->position;
        object->v98 = object->v80;
        plr_lastpos = object->v80;
        object->v8c = object->v80;
        object->velocity = v000;
        GetTopBot(obj);
        GameObjectDimensions(obj);
        ResetRumble(&((struct GAMEPAD_s *)object->p112c)->rumble);
        FUN_00613220(&object->position, (RTL_DATA *)&object->lighting_packet, ((struct RTL_SET *)WORLD->rtl_set));
        (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index = -1;
        (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment = -1;
        if (WORLD->sock_sys != NULL) {
            if (Door_NextSock != -1 && WORLD->sock_sys->socks[Door_NextSock].valid != 0) {
                complexsockposition_forcesock = Door_NextSock;
            }
            ComplexSockPosition(WORLD->sock_sys, &object->position, (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index,
                                (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment,
                                &(*(struct SOCKPOSITION_s *)&object->sock_pos870));
            ComplexSockAngles(&(*(struct SOCKROT_s *)&object->sock_angles));
        }
        NuVecSinCosScale(&object->facing_direction.x, 1.0f, object->u246);
        object->flags1410 &= ~0x100000;
        object->b254 = 1;
        object->b15c1 = 0;
        object->b258 = 0;
        if (spline == NULL) {
            InitSurfaceInfo(obj);
            if (set_on_surface != 0) {
                SetObjOnSurface(obj, 0);
            }
        }
        PortalGameObject(obj, 1, 1, -1, WORLD->scn140);
        if (reset_restart != 0) {
            object->current_hp = object->hitpoints = ((struct CHARACTERDATA *)object->p54)->game_character->hit_points;
            object->shield_hitpoints = ((struct CHARACTERDATA *)object->p54)->game_character->shield_hit_points;
            object->shield_state = 4;
        }
        object->flags1fc &= ~4;
        object->f152c = 1.0f;
        object->b257 = 0;
        object->b9db = 0xff;
        object->effect_flags = 0;
        object->flags1f8 |= 0x100;
        object->flags1f8 ^= 0x100;
        memset(&(*(struct AIPATHINFO_s *)&object->path), 0, sizeof((*(struct AIPATHINFO_s *)&object->path)));
        object->s3b4 = -1;
        object->b3cc = 0xff;
        object->b3cd = 0;
        if (spline == NULL) {
            if (path_info != NULL) {
                AISysCharacterSetPath((struct AIPACKET *)(AIPACKET_s *)&(*(u32 *)&object->process290), (struct AIPATH *)path_info->path);
                AISysCharacterSetPathCnx((AIPACKET_s *)&(*(u32 *)&object->process290), &object->position, path_info->connection,
                                         path_info->direction);
            }
            if (object->path_connection == NULL) {
                AISysGetCharacterPathPos((struct AISYS *)WORLD->aiSys2bf8, (struct APIOBJECT *)object,
                                         (struct AIPACKET *)(AIPACKET_s *)&(*(u32 *)&object->process290), 0xff, object->b24d);
            }
        }
        AIScriptProcessorInit(WORLD->aiSys2bf8, (AIPACKET_s *)&(*(u32 *)&object->process290),
                              (AISCRIPTPROCESS_s *)&(*(u32 *)&object->process290), 0, (char *)((int)script_name), 0, 1, NULL, NULL);
        object->previous_floor_height = 2000000.0f;
        if (object->group != NULL) {
            object->group->member_is_alive |= (u32)((u64)1 << object->group_member_index);
            row = &object->group->rows[object->group_row];
            column = object->group_member_index - object->group_row * object->group->count_across;
            row->is_alive |= (u8)((u64)1 << column);
            if (object->group_column == 0) {
                row->position = object->position;
                row->path_info = (*(struct AIPATHINFO_s *)&object->path);
                row->rotation = object->u246;
                row->next_connection = NULL;
                row->flags &= ~2;
            }
        }
        FUN_004b8c70(obj);
        FUN_004dc920(obj);
        GameObjectOrigin(obj);
        object->saved_position = object->last_safe_position = object->position;
        if ((u32)(creature_set - 1) <= 15) {
            object->creature_set = (u8)creature_set;
            ++aicreature_sets_alive[creature_set - 1];
        }
        object->dynamic_light_id = rtlDynamicAlloc();
        if (object->dynamic_light_id != -1) {
            rtlDynamicSetType(object->dynamic_light_id, 2);
            rtlDynamicEnable(object->dynamic_light_id, 0);
        }
    }
    return obj;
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

void Unk_00448220(void) {
}

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_004482a0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

extern i32 StartupGameFlag0;
extern i32 g_unk009b5598;
extern struct AREADATA_s *g_unk009c3bbc;
extern u16 g_unk00908a1c;
extern u16 g_unk00908a20;
extern u16 g_unk00908788;
extern u16 g_unk00908738;
extern u16 g_unk0090873c;
extern u16 g_unk00908740;
extern u16 g_unk00908744;
extern i16 g_unk00908748;
extern u16 g_unk0090874c;
i32 APICharacterLoaded(i32 id);

// from lb1 legogame/aiactions_unk.cpp
u16 GetGenericGoon(i32 second, i32 random) {
    if (second != 0) {
        if (g_unk0090d674 != -1) {
            return g_unk0090d674;
        }
    } else if (g_unk0090d678 != -1) {
        return g_unk0090d678;
    }
    if (StartupGameFlag0 != 0) {
        if (WORLD->area != NULL && WORLD->area == g_unk009c3bbc) {
            return g_unk00908a20;
        }
        return g_unk00908a1c;
    }
    if (g_unk009b5598 != 0) {
        if ((WORLD->area->flags & 0x8000) && g_unk00908788 != 0xffff && APICharacterLoaded((i16)g_unk00908788)) {
            return g_unk00908788;
        }
        if (second != 0) {
            if (g_unk0090873c != 0xffff && APICharacterLoaded((i16)g_unk0090873c)) {
                return g_unk0090873c;
            }
            if (g_unk00908744 != 0xffff && APICharacterLoaded((i16)g_unk00908744)) {
                return g_unk00908744;
            }
            if (g_unk0090874c != 0xffff && APICharacterLoaded((i16)g_unk0090874c)) {
                return g_unk0090874c;
            }
        } else {
            if (g_unk00908738 != 0xffff && APICharacterLoaded((i16)g_unk00908738)) {
                return g_unk00908738;
            }
            if (g_unk00908740 != 0xffff && APICharacterLoaded((i16)g_unk00908740)) {
                return g_unk00908740;
            }
            if (g_unk00908748 != -1 && APICharacterLoaded(g_unk00908748)) {
                return g_unk00908748;
            }
        }
    }
    return 0xffff;
}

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

// AIProcessor gizmo callbacks (RegisterGizmo 0x449e50, prefix "ai_"): one
// gizmo per level script processor.

typedef struct AIPROCESSORGIZMO_s {
    u8 pad0[0x60];
    u32 b0 : 1;
    u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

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

extern "C" void AISysGetPathPos2(struct AISYS *system, nuvec_s *position, void *path_info, nuvec_s *path_position, struct AIPATH *path) {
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

static i32 AIProcessor_GetMaxGizmos(void *world) {
    return 0x20;
}

struct LevelScriptProcessView_s {
    char name[0x10];         // 0x00
    u8 processor[4];         // 0x10, AISCRIPTPROCESS
    LevelScriptView *script; // 0x14
    u8 pad18[0xb4 - 0x18];
    char *trigger_area; // 0xb4
    char *locator;      // 0xb8
    char *locator_set;  // 0xbc
    u8 padc0[0xdc - 0xc0];
};

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 legogame/gameai_unk.cpp
static void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    i32 i;
    LevelScriptProcessView_s *item = (LevelScriptProcessView_s *)((WORLDINFO_s *)world_ptr)->processors;
    if (item == NULL) {
        return;
    }
    for (i = 0; i < ((WORLDINFO_s *)world_ptr)->processor_count; ++i) {
        AddGizmo(gizmo_sys, type_id, NULL, &item[i]);
    }
}

void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused);

static char g_unk009bc494[0x10];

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

static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
    }
    return 0;
}

static i32 AIProcessor_GetNumOutputs(GIZMO_s *gizmo) {
    return 1;
}

char *AIProcessor_GetOutputName(GIZMO_s *gizmo, i32 output) {
    return AIProcessor_OutputName;
}

void AIProcessor_Activate(GIZMO_s *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        ((AIPROCESSORGIZMO *)gizmo->object)->disabled = active == 0;
    }
}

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

struct Unk449f70Inner {
    u8 pad0[0xf0 - 0x0];
    u8 f0f0;
    u8 padf1[0x17a - 0xf1];
    u16 f17a;
};

struct Unk449f70Mid {
    char pad0[0x24];
    Unk449f70Inner *inner;
};

struct Unk449f70Obj {
    u8 pad0[0x54 - 0x0];
    Unk449f70Mid *mid;
    u8 pad58[0x1f8 - 0x58];
    u32 f1f8;
    u8 f1fc;
    u8 pad1fd[0x3c8 - 0x1fd];
    u8 f3c8;
    u8 pad3c9[0x15b0 - 0x3c9];
};

// from lb1 legogame/gameai_unk.cpp
i32 FUN_00445de0() {
    i32 sum = 0;
    Unk449f70Obj *o = (Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1f8 & 0x400) && o->f3c8 != 0xff && (o->mid->inner->f0f0 & 0x40) == 0) {
            sum += o->mid->inner->f17a;
        }
    }
    return sum;
}

extern "C" i32 AISysSetLevelPath(AISYS_s *sys, const char *name);
extern "C" int sprintf(char *buf, const char *fmt, ...);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);
void LevelScriptReStoreProgress(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *process);
void AiApplyMask(AISYS_s *sys);
void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, struct Unk5e2130Buf *b);
void InitAICreatures(AISYS_s *sys);
extern "C" void ResetAICreatures(AISYS_s *sys);
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, struct GIZFLOW_s *giz_flow, WORLDINFO_s *world);

// from lb1 legogame/gameai_unk.cpp
void GameAISysReset(AISYS_s *system) {
    if (system == NULL) {
        return;
    }

    AISysSetLevelPath(system, NULL);

    WORLD->processor_count = 0;
    for (i32 script_index = 0; script_index < 32; ++script_index) {
        char script_name[32];
        if (script_index != 0) {
            sprintf(script_name, "Level%d", script_index);
        } else {
            sprintf(script_name, "Level");
        }

        if (AIScriptFind(WORLD->aiSys2bf8, script_name, 0, 1, 0) == NULL) {
            continue;
        }

        AIScriptProcessorInit(system, NULL,
                              (AISCRIPTPROCESS_s *)(&((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count].processor), NULL,
                              script_name, NULL, 0, NULL, NULL);
        NuStrCpy(((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count].name, script_name);
        LevelScriptReStoreProgress(WORLD, &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]);
        ++WORLD->processor_count;
    }

    AiApplyMask(system);
    AIPathCnxControlSysReset((ai_control_system_s *)WORLD->ai_path_cnx_control_sys);
    AIPathCnxHelperSysReset(WORLD, (struct Unk5e2130Buf *)WORLD->ai_path_cnx_helper_sys);
    InitAICreatures(system);
    ResetAICreatures(system);
    if (WORLD->processor_count != 0) {
        GizmoSysAddGizmos(WORLD->gizmoSys2b0c, (struct GIZFLOW_s *)WORLD->p2b10, WORLD);
    }
    g_unk0090d678 = g_unk0090d674 = -1;
}

struct TeleportNodeView {
    u8 pad0[4];
    nuvec_s position; // 0x04
    u8 pad10[0x28 - 0x10];
    u8 count28; // 0x28
    u8 pad29[0x34 - 0x29];
    u32 **flags_list; // 0x34, entries whose words 0 and 1 may carry bit 0x4000
};

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))
extern i32 g_unk009ca7dc;
extern f32 g_unk0093af9c;
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

struct UnkAIResetView {
    u8 gap0[0x418 - 0x0];
    u32 f418;
    u8 gap41c[0x152a - 0x41c];
    u8 b152a;
    u8 b152b;
    u8 pad152c[0x1534 - 0x152c];
    f32 f1534;
    u32 f1538;
};

void UnkAIReset(UnkAIResetView *o);
extern "C++" i32 FUN_0064b500(GameObject_s *obj, nuvec_s *pos);
extern "C++" void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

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

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

// from lb1 legogame/aiconditions_unk.cpp
extern "C" i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared, f32 *distance_squared);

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

i32 Unk_InlineUser_004485d0(GameObject_s *a, GameObject_s *b, GameObject_s *c) {
    return PartyMemberInWay(a, b) + PartyMemberInWay(a, c);
}

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

struct GIZFORCE_s {
    u8 pad0[0xa0];
    u32 runtime_flags; // 0xa0
};

#define GIZBUILDIT_BUILD_BUILT 2

f32 Unk_InlineUser_0044d5f0(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->pe4 != NULL) {
        return NuFabs(packet->pe4->pos5c.y - packet->pd0->pos5c.y);
    }
    return 1.0e9f;
}

#include "lb1/legogame/leveldata_unk.h"

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

i32 GizForce_Complete(GIZFORCE_s *force);
