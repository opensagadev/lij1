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

#define NUSINAPPROX_LINKAGE static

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
extern i32 g_unk0090d678;
extern i32 g_unk0090d674;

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
extern f32 drop_back_in_timer;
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
extern i16 id_DUMMYCHAR;
extern i16 id_DUMMYCHARB;
extern i16 id_DUMMYCHARC;
extern "C++" i32 FUN_0064b500(GameObject_s *obj, nuvec_s *pos);
extern nuvec_s plr_lastpos;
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
