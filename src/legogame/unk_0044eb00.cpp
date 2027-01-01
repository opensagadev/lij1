// legogame/unk_0044eb00.cpp: ported from lb1.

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

i32 PlayerItems_DropCurrentItem(GameObject_s *obj, i32 can_pickup_again, nuvec_s *vel);

typedef Unk_AIPacketObj APIOBJECT;

struct CDATA48_s {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_SetTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 dt) {
    f32 nearest = 1000000000.0f;
    GameObject_s *target = NULL;
    GameObject_s *object = NULL;
    i32 type = -1;
    i32 check_takeover = 0;
    char *type_name = NULL;
    if (first_time) {
        if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
            object = packet->pd0->obj;
        }
        for (i32 index = 0; index < param_count; index++) {
            char *value = NuStrIStr(params[index], "type=");
            if (value != NULL) {
                type_name = value + 5;
            } else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
                APIOBJECT *api;
                if (GetNamedAPIObjectFn != NULL && (api = GetNamedAPIObjectFn(sys, value + 9)) != NULL) {
                    target = api->obj;
                } else {
                    target = NULL;
                }
            } else if ((value = NuStrIStr(params[index], "maxrange=")) != NULL) {
                f32 range = AIParamToFloat(process, value + 9);
                nearest = range * range;
            } else if (NuStrICmp(params[index], "ifCanTakeover") == 0) {
                check_takeover = 1;
            }
        }
        if (type_name == NULL && target == NULL) {
            return 1;
        }
        for (i32 index = 0; index < CHARCOUNT && type == -1; index++) {
            if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, type_name) == 0) {
                type = index;
            }
        }
        for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
            GameObject_s *candidate = &Obj[index];
            if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) || candidate->type15b0 != type) {
                continue;
            }
            if (candidate->takeover_target != NULL && candidate->takeover_target != object) {
                continue;
            }
            if (candidate->p1158 != NULL && (candidate->p1158->b9db == 0x3b || candidate->b9db != 0x3b)) {
                continue;
            }
            nuvec_s difference;
            NuVecSub(&difference, &candidate->v80, &((GameObject_s *)packet->pd0)->v80);
            f32 distance = NuVecMagSqr(&difference);
            if (distance < nearest) {
                nearest = distance;
                target = candidate;
            }
        }
        if (target == NULL) {
            if (object != NULL) {
                object->takeover_target = NULL;
            }
            return 1;
        }
        if (object == NULL) {
            return 1;
        }
        if (check_takeover && (target->p1158 != NULL || !(target->p54->p24->flags13c & 0x40) || (object->p54->model_flags & 0x10))) {
            return 1;
        }
        GameObject_s *previous = object->takeover_target;
        if (previous != NULL && previous->takeover_target != NULL && previous->takeover_target == object) {
            previous->takeover_target = NULL;
        }
        object->takeover_target = target;
        target->takeover_target = object;
    }
    return 1;
}

i32 Action_DropCurrentItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    nuvec_s vel;
    vel.x = vel.y = vel.z = 0.0f;
    i32 can_pickup_again = 0;
    if (flags != 0) {
        GameObject_s *obj = packet->pd0->obj;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "can_pickup_again") == 0) {
                can_pickup_again = 1;
            }
        }
        PlayerItems_DropCurrentItem(obj, can_pickup_again, &vel);
    }
    return 1;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
