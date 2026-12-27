// legogame/unk_0045af80.cpp: ported from lb1 (tools/mapping/port.py).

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

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);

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

extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

i32 Action_SetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 visible = 1;
    if (flags != 0) {
        nuhspecial_s special;
        memset(&special, 0, sizeof(special));
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
            } else if (NuStrIStr(args[i], "FALSE") != 0) {
                visible = 0;
            }
        }
        if (NuSpecialExistsFn(&special) != 0) {
            NuSpecialSetVisibility(&special, visible);
        }
    }
    return 1;
}

void NuSpecialSetDrawPos(nuhspecial_s *special, nuvec_s *pos);

i32 Action_SpecialObjSetPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    nuvec_s pos;
    pos.x = 1000000000.0f;
    pos.y = 1000000000.0f;
    pos.z = 1000000000.0f;
    if (flags != 0) {
        nuhspecial_s special;
        memset(&special, 0, sizeof(special));
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
            } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
                pos.x = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
                pos.y = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "z=")) != 0) {
                pos.z = AIParamToFloat(process, s + 2);
            }
        }
        if (NuSpecialExistsFn(&special) != 0) {
            nuvec_s *cur = NuSpecialGetDrawPos(&special);
            if (cur != 0) {
                if (pos.x == 1000000000.0) {
                    pos.x = cur->x;
                }
                if (pos.y == 1000000000.0) {
                    pos.y = cur->y;
                }
                if (pos.z == 1000000000.0) {
                    pos.z = cur->z;
                }
                NuSpecialSetDrawPos(&special, &pos);
            }
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
