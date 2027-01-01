// legogame/unk_00468270.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
extern "C" i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};
struct WORLDINFO_s;

typedef i16 (*GlobalTypeFn_lb1x0045c1d0)(i16 id);

// from saga-pc legogame/gameaiscript.cpp
struct gameobject_s;

typedef struct zipup_s ZIPUP;

struct zipup_s {   // size 0x7c
    char name[16]; // 0x00

    union { // size 0x24
        NUVEC endpoints[3];

        struct {                  // size 0x24
            NUVEC lower_position; // 0x10
            NUVEC hook_origin;    // 0x1c
            NUVEC upper_position; // 0x28
        };
    }; // 0x10

    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    NUVEC hook_position;           // 0x38
    NUVEC rider_start_offset;      // 0x44
    NUVEC rider_target_position;   // 0x50
    struct gameobject_s *occupant; // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 unknown_66[2];              // 0x66

    union { // size 0x2
        u16 flags_word;

        struct {              // size 0x2
            u8 flags;         // 0x68
            u8 runtime_flags; // 0x69
        };

        struct {            // size 0x2
            u16 bit_01 : 1; // 0x68:0
            u16 bit_02 : 1; // 0x68:1
            u16 bit_04 : 1; // 0x68:2
            u16 bit_08 : 1; // 0x68:3
            u16 bit_10 : 1; // 0x68:4
            u16 bit_20 : 1; // 0x68:5
        } config;

        struct {                  // size 0x2
            u16 unknown_bits : 6; // 0x68:0
            u16 active : 1;       // 0x68:6
            u16 visible : 1;      // 0x68:7
        };
    }; // 0x68

    u8 unknown_6a[2]; // 0x6a

    union { // size 0x10

        struct {                         // size 0x10
            f32 lower_ground_height;     // 0x6c
            f32 upper_ground_height;     // 0x70
            u16 lower_ground_x_rotation; // 0x74
            u16 upper_ground_x_rotation; // 0x76
            u16 lower_ground_z_rotation; // 0x78
            u16 upper_ground_z_rotation; // 0x7a
        };

        struct {                       // size 0x10
            f32 ground_heights[2];     // 0x6c
            u16 ground_x_rotations[2]; // 0x74
            u16 ground_z_rotations[2]; // 0x78
        };
    }; // 0x6c
};

struct GFPPacket {
    u8 pad0[0xd0];
    u8 *owner;
    u8 pad1[0x13f - 0xd4];
    u8 goal_speed[0x45];
    f32 param;
};

struct GFPProc {
    u8 pad0[0x68];
    u8 data1;
    u8 data2;
    u8 pad6a[2];
    void *data3;
};

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)
#undef packet
#undef processor

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_CircleLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    u8 *locator;
    i32 index;
    char *value;
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL || packet->path_set == NULL || packet->path_node == NULL) {
        return 1;
    }
    if (flags != 0) {
        process->action_data_1 = 0;
        process->action_data_3 = process->locator;
        if (argc != 0) {
            for (index = 0; index < argc; ++index) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(args[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                value = NuStrIStr(args[index], "name=");
                if (value != NULL || (value = NuStrIStr(args[index], "teleport")) != NULL) {
                    value += NuStrLen("name=");
                    process->action_data_3 = AIPathFindLocator(sys, value);
                } else if ((value = NuStrIStr(args[index], "goalrange")) != NULL) {
                    value += NuStrLen("goalrange") + 1;
                    packet->movement_param = AIParamToFloatEx(packet, process, value);
                } else if (NuStrICmp(args[index], "reverse") == 0) {
                    packet->circle_clockwise = !packet->circle_clockwise;
                } else if (NuStrICmp(args[index], "anticlockwise") == 0) {
                    packet->circle_clockwise = 0;
                } else if (NuStrICmp(args[index], "clockwise") == 0) {
                    packet->circle_clockwise = 1;
                } else {
                    packet->movement_param = AIParamToFloatEx(packet, process, args[index]);
                }
            }
        }
    }
    locator = (u8 *)process->action_data_3;
    if (locator == NULL) {
        return 1;
    }
    AIMoveInstruction(packet, (nuvec_s *)(locator + 0x10), packet->movement_param, (AIPATHINFO *)(locator + 0x20), 3,
                      packet->movement_param);
    return 0;
}

extern "C" void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 a);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_GizmoActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GIZMO_s *gizmo = 0;
    i32 active = 1;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, -1, s);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                active = 0;
            }
        }
        if (gizmo != 0) {
            GizmoActivate(WORLD->gizmoSys2b0c, gizmo, active, 1);
        }
    }
    return 1;
}

void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 a);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_GizmoSetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GIZMO_s *gizmo = 0;
    i32 visible = 1;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, -1, s);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                visible = 0;
            }
        }
        if (gizmo != 0) {
            GizmoSetVisibility(WORLD->gizmoSys2b0c, gizmo, visible, 1);
        }
    }
    return 1;
}
struct Unk_WorldInfo5220Entry;

extern "C" Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);

void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on);

i32 Action_TurnOnPickup(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    Unk_WorldInfo5220Entry *pickup = 0;
    i32 on = 1;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                pickup = GizmoPickup_FindByName(WORLD, s);
            } else if (NuStrICmp(args[i], "OFF") == 0) {
                on = 0;
            }
        }
        if (pickup != 0) {
            GizmoPickup_TurnOnPickup(pickup, on);
        }
    }
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_OnlyActiveWhenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                   f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    if (flags != 0) {
        *(u32 *)((u8 *)object + 0x1378) |= 0x40000;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                *(u32 *)((u8 *)object + 0x1378) &= ~0x40000;
            }
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
