// legogame/unk_0045df40.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>

extern "C" void Player_ClearContext(GameObject_s *obj, i32 mode);

static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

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

void Player_ResetContexts(GameObject_s *obj);

i32 Action_ResetContext(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0) {
            obj = packet->pd0->obj;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "character=");
                if (s != 0) {
                    obj = GetNamedGameObjectInl(sys, s + 10);
                }
            }
        }
        if (obj != 0) {
            Player_ClearContext(obj, 1);
            Player_ResetContexts(obj);
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_PrefersPlayers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1410 |= 0x1;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1410 &= ~0x1;
            }
        }
    }
    return 1;
}

i32 Action_SetBoltsDontGetDeflectedBack(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1410 |= 0x20;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1410 &= ~0x20;
            }
        }
    }
    return 1;
}

i32 Action_CanShootObstructions(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags140c |= 0x40000000;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags140c &= ~0x40000000;
            }
        }
    }
    return 1;
}

i32 Action_UseBigJumpToJump(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1414 |= 0x40000000;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1414 &= ~0x40000000;
            }
        }
    }
    return 1;
}

i32 Action_IgnoreTurnAroundSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1414 |= 0x80000000;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1414 &= ~0x80000000;
            }
        }
    }
    return 1;
}

i32 Action_CanMoveWhenDeactivated(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1418 |= 0x1;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1418 &= ~0x1;
            }
        }
    }
    return 1;
}

i32 Action_ProcessScriptWhenDeactivated(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1418 |= 0x2;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1418 &= ~0x2;
            }
        }
    }
    return 1;
}

i32 Action_DontAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1418 |= 0x4;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1418 &= ~0x4;
            }
        }
    }
    return 1;
}

i32 Action_CanPullLevers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *object = packet->pd0->obj;
    object->flags1410 |= 0x2000000;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags1410 &= ~0x2000000;
            }
        }
    }
    return 1;
}
