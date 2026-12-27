// legogame/unk_00451030.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

extern "C" int sprintf(char *buf, const char *fmt, ...);

extern "C" i32 NuRand(void *seed);

i32 Batman_Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 dt) {
    f32 best_dist = 1000000000.0f;
    char *name = NULL;
    i32 personal = 0;
    i32 indexed = 0;
    i32 nearest = 0;
    i32 random_count = 0;
    Unk_AIPacketObj *target = NULL;
    AILOCATOR_s *locator = NULL;
    AILOCATOR_s *best = NULL;
    char buf[64];
    nuvec_s d;
    if (!first_time) {
        return 1;
    }
    if (packet != NULL && packet->pd0 != NULL) {
        target = packet->pd0;
    }
    if (param_count == 0) {
        return 1;
    }
    for (i32 index = 0; index < param_count; index++) {
        char *value = NuStrIStr(params[index], "name=");
        if (value != NULL) {
            name = value + 5;
        } else if (NuStrICmp(params[index], "personal") == 0) {
            personal = 1;
        } else if (NuStrICmp(params[index], "indexed") == 0) {
            indexed = 1;
        } else if (NuStrICmp(params[index], "nearest") == 0) {
            nearest = 1;
        } else if ((value = NuStrIStr(params[index], "random=")) != NULL) {
            random_count = (i32)AIParamToFloat(process, value + 7);
        } else if ((value = NuStrIStr(params[index], "character=")) != NULL && GetNamedAPIObjectFn != NULL) {
            target = GetNamedAPIObjectFn(sys, value + 10);
        }
    }
    if (name != NULL) {
        if (nearest) {
            AILOCATOR_s *loc;
            i32 i = 0;
            do {
                sprintf(buf, "%s_%d", name, i++);
                loc = AIPathFindLocator(sys, buf);
                if (loc != NULL) {
                    f32 dist = NuVecDistSqr(&packet->pos14c, (nuvec_s *)((u8 *)loc + 0x10), &d);
                    if (dist < best_dist) {
                        best_dist = dist;
                        best = loc;
                    }
                }
            } while (loc != NULL);
            locator = best;
        } else if (packet != NULL) {
            if (indexed && packet->pd0->b24c != -1) {
                sprintf(buf, "%s_%d", name, (i8)packet->pd0->b24c);
            } else if (personal && packet->pd0->character != NULL) {
                sprintf(buf, "%s_%s", name, packet->pd0->character->file);
            } else if (random_count != 0) {
                sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
            } else {
                sprintf(buf, name);
            }
            locator = AIPathFindLocator(sys, buf);
        }
    }
    if (target != NULL) {
        ((AIPACKET_s *)target->ai)->locator = locator;
    }
    return 1;
}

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

struct AILOCATOR_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 angle;        // 0x1c
    u8 pad1e[2];
    AIPATHINFO path_info; // 0x20
    u8 pad3c[0x44 - 0x3c];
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

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
