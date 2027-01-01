// legogame/unk_00462900.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/numath/nutrig_unk.h"
extern "C" i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

extern "C" i32 NuRand(void *seed);
extern "C" GameObject_s *player;

extern "C" i32 NuAngAdd(i32 a, i32 b);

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

i32 Action_MoveForward(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 count, i32 first_time,
                       f32 elapsed) {
    GameObject_s *object;
    i32 random_direction = 0;
    i32 minimum_turn = 0;
    i32 maximum_turn = 0;
    i32 turn;
    i32 index;
    char *value;
    nuvec_s destination;
    if ((player != NULL) && (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)) {
        object = packet->pd0->obj;
        if (first_time != 0) {
            *(f32 *)((u8 *)processor + 0x70) = (f32) * (u16 *)((u8 *)object + 0x246);
            turn = 0;
            for (index = 0; index < count; index++) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                value = NuStrIStr(params[index], "min_turn");
                if (value != NULL) {
                    minimum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) * (f64)(65536.0f / 360.0f));
                    continue;
                }
                value = NuStrIStr(params[index], "max_turn");
                if (value != NULL) {
                    maximum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) * (f64)(65536.0f / 360.0f));
                    continue;
                }
                if (NuStrIStr(params[index], "rand_turn_dir") != NULL) {
                    random_direction = 1;
                    continue;
                }
                value = NuStrIStr(params[index], "turn");
                if (value != NULL) {
                    turn = (i32)((i32)AIParamToFloat(processor, value + 5) * (f64)(65536.0f / 360.0f));
                }
            }
            if (maximum_turn != 0) {
                turn = (i32)((f32)(maximum_turn - minimum_turn) * NuRandFloat()) + minimum_turn;
            }
            if (turn != 0) {
                if (random_direction != 0 && (NuRand(NULL) & 1) != 0) {
                    turn = -turn;
                }
                *(f32 *)((u8 *)processor + 0x70) = (f32)NuAngAdd((i32) * (f32 *)((u8 *)processor + 0x70), turn);
            }
        }
        if ((*((u8 *)packet + 0x166) & 1) != 0) {
            destination.x = 0.0f;
            destination.y = 0.0f;
            destination.z = 10.0f;
            NuVecRotateY(&destination, &destination, (i32) * (f32 *)((u8 *)processor + 0x70));
            NuVecAdd(&destination, &destination, (nuvec_s *)((u8 *)object + 0x5c));
            AIMoveInstruction(packet, &destination, 0.0f, (AIPATHINFO *)((u8 *)packet + 0x158), 1, 0.01f);
        }
    }
    return 0;
}

struct Unk00ad1080 {
    u8 active;
    u8 busy;
    u8 pad2[2];
    f32 f4;
    GameObject_s *p[2];
    void *blowup;
    nuvec_s position;
};
struct Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj);
extern f32 g_unk0090d6b4;
extern "C" i32 RotDiff(u16 current, u16 target);
extern void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate);

// from lb1 legogame/aiactions_unk.cpp
i32 FUN_00463400(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet) {
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 0;
    }
    u8 *obj = (u8 *)packet->pd0->obj;
    u8 *other = (u8 *)Obj;
    if (obj == other) {
        other += 0x15b0;
    }
    Unk00ad1080 *carry = SuperCarry_FindCoopCarryByObj((GameObject_s *)other);
    if (carry == NULL) {
        return 0;
    }
    if (carry->busy != 0) {
        if (*(f32 *)(*(u8 **)(other + 0x1114) + 0x28) != 0.0f) {
            u16 angle = *(u16 *)(other + 0x246) + 0x8000;
            *(f32 *)(obj + 0x13a4) = NuSinApprox(angle) * *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0x58) * 0.5;
            *(f32 *)(obj + 0x13ac) = NuCosApprox(angle) * *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0x58) * 0.5;
        }
    } else {
        nuvec_s delta;
        NuVecSub(&delta, (nuvec_s *)(obj + 0x80), &carry->position);
        f32 distance = NuVecMagSqr(&delta);
        if (distance < g_unk0090d6b4) {
            if ((u16)RotDiff(*(u16 *)(obj + 0x58), *(u16 *)(other + 0x58) + 0x8000) > 0x2d8) {
                *(u16 *)(obj + 0x5a) = *(u16 *)(other + 0x58) + 0x8000;
            } else {
                SuperCarry_Start((GameObject_s *)obj, carry->blowup, 0);
            }
        } else {
            AIMoveInstruction(packet, &carry->position, 0.0f, NULL, 7, packet->movement_param);
        }
    }
    return 0;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
