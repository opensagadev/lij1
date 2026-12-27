// legogame/unk_004568b0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
extern u8 aicreature_sets_alive[16];

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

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

// from saga-pc legogame/gameaiscript.cpp
static ZIPUP *LocalGetRandomSpawnZipUp(ZIPUP **zipups, i32 count) {
    i32 index;
    i32 selection;
    ZIPUP *result;
    i32 eligible[32];
    i32 eligible_count;
    eligible_count = 0;
    result = NULL;
    if (count > 32) {
        count = 32;
    }
    for (index = 0; index < count; ++index) {
        if (zipups[index] != NULL && zipups[index]->active) {
            eligible[eligible_count++] = index;
        }
    }
    if (eligible_count != 0) {
        selection = qrand() / (65535 / eligible_count + 1);
        result = zipups[selection];
        zipups[selection] = NULL;
    }
    return result;
}

ZIPUP *Unk_InlineUser_00456d70(ZIPUP **zipups, i32 count) {
    return LocalGetRandomSpawnZipUp(zipups, count);
}
struct PART_s;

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

i32 Action_AddToSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj;
    i32 i;
    if (flags == 0 || packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 1;
    }
    obj = packet->pd0->obj;
    if (obj != NULL) {
        for (i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "Reset") == 0) {
                obj->process290[0xb4] = 0;
                continue;
            }
            i32 set = (i32)AIParamToFloat(process, args[i]);
            if ((u32)(set - 1) <= 15) {
                obj->process290[0xb4] = (u8)set;
                aicreature_sets_alive[set - 1]++;
            }
        }
    }
    return 1;
}

i32 Action_BreakFormation(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    // 0x144: the packet's formation; +0x50 bit 3: moving.
    if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0) {
        *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) &= ~8;
    }
    return 1;
}

i32 Action_FormationMove(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0) {
        *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) |= 8;
    }
    return 1;
}

extern "C" PART_s *Part;
extern i32 MAXPARTS;

extern "C" void KillPart(PART_s *part, i32 reason);

void PartKill_ForceThrow(PART_s *part, i32 reason);

i32 Action_RemoveThrownForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                    f32 time) {
    PART_s *part = Part;
    for (i32 i = 0; i < MAXPARTS; i++, part++) {
        if ((part->flags148 & 1) != 0 && part->kill_callback == PartKill_ForceThrow) {
            KillPart(part, 0);
        }
    }
    return 1;
}

struct AIGROUP_s {
    u8 pad0[7];
    u8 member_count; // 0x07
    u8 count_across; // 0x08
};

i32 Action_SetFormationCommander(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0 || packet->group == 0) {
        return 1;
    }
    AIGROUP_s *group = packet->group;
    if (packet->group_member_index != group->member_count - 1) {
        return 1;
    }
    if (group->count_across != 1 && group->member_count % group->count_across != 1) {
        return 1;
    }
    packet->movement_event_flags |= 0x1000000;
    return 1;
}

i32 Action_SetZeroAcceleration(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 on = 1;
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "player1") != 0 || NuStrIStr(args[i], "player") != 0) {
                obj = player;
            } else if (NuStrIStr(args[i], "player2") != 0) {
                obj = player2;
            } else if (NuStrIStr(args[i], "FALSE") != 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->zero_acceleration = on;
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetControlSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        obj->control_rotational = 0;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "rotational") == 0) {
                obj->control_rotational = 1;
            }
        }
    }
    return 1;
}
