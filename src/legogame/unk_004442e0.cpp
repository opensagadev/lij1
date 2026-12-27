// legogame/unk_004442e0.cpp: ported from lb1 (tools/mapping/port.py).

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
struct GIZMOSYS_s;
struct GIZMO_s;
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

extern char AIProcessor_OutputName[];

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
