// legogame/unk_00459cf0.cpp: ported from lb1.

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

struct Unklb1x0045ef10Part {
    nuvec_s mtx_rows[3]; // 0x00, transform rows
    nuvec_s pad_rows;    // 0x24..0x30
    nuvec_s position;    // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    u8 pad8c[0xd8 - 0x8c];
    GameObject_s *recipient; // 0xd8
    u8 padd8[0xe8 - 0xdc];
    f32 gravity; // 0xe8
    u8 padec[0xfc - 0xec];
    f32 scale_time; // 0xfc
    u8 pad100[0x10c - 0x100];
    u32 flags; // 0x10c
    u8 pad110[0x134 - 0x110];
    i32 spin_rate; // 0x134
    u8 pad138[0x13c - 0x138];
    u16 rot_x; // 0x13c
    u16 rot_y; // 0x13e
    u16 rot_z; // 0x140
    u8 pad142[0x148 - 0x142];
    u32 active; // 0x148
};

void PartRandomizeSeedsUnk(char *p);

// PART view for GuidedMissile_Move (LB1 PART_s is 0x250 bytes; offsets from
// the disassembly).
struct Unk0045ef10Part {
    nuvec_s mtx_rows[3]; // 0x00, transform rows
    nuvec_s pad_rows;    // 0x24..0x30
    nuvec_s position;    // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    u8 pad8c[0xd8 - 0x8c];
    GameObject_s *recipient; // 0xd8
    u8 padd8[0xe8 - 0xdc];
    f32 gravity; // 0xe8
    u8 padec[0xfc - 0xec];
    f32 scale_time; // 0xfc
    u8 pad100[0x10c - 0x100];
    u32 flags; // 0x10c
    u8 pad110[0x134 - 0x110];
    i32 spin_rate; // 0x134
    u8 pad138[0x13c - 0x138];
    u16 rot_x; // 0x13c
    u16 rot_y; // 0x13e
    u16 rot_z; // 0x140
    u8 pad142[0x148 - 0x142];
    u32 active; // 0x148
};

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern "C" void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);
extern "C" GAMECAMERA_s *GameCam;
void Game_KillPart(char *obj, i32 mode);
extern "C" void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);

void FUN_00459cf0(Unklb1x0045ef10Part *part) {
    part->flags = (part->flags & ~0x4000) | 0x80;
    PartRandomizeSeedsUnk((char *)part);
}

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
