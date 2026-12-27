// legogame/unk_0045ced0.cpp: ported from lb1 (tools/mapping/port.py).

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

struct SetPathAIPath_s {
    char name[1];
};

extern "C" void AISysCharacterSetPath(void *ai, SetPathAIPath_s *path);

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

struct GoToLevelPathCnx_s {
    u8 pad0[0x28];
};

void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *pos, GoToLevelPathCnx_s *cnx, i32 a);

struct GoOrigNode_s {
    u8 pad0[4];
    nuvec_s pos; // 0x04
    u8 pad10[0x14 - 0x10];
    f32 radius_sqr; // 0x14
    u8 pad18[0x2b - 0x18];
    u8 runtime_flags; // 0x2b
    u16 connection;   // 0x2c
    u8 pad2e[0x5c - 0x2e];
};

struct GoOrigCnx_s {
    u8 pad0[0x10];
    u8 node_index0; // 0x10
    u8 pad11;
    i16 rotation; // 0x12
    u8 pad14[0x1c - 0x14];
    f32 horizontal_distance; // 0x1c
    u8 pad20[0x28 - 0x20];
};

struct GoOrigPath_s {
    u8 pad0[0x10];
    u8 node_count; // 0x10
    u8 flags;      // 0x11
    u8 pad12[0x7c - 0x12];
    GoOrigNode_s *nodes;      // 0x7c
    GoOrigCnx_s *connections; // 0x80
};

struct GoOrigSysPathSys_s {
    u8 pad0[8];
    GoOrigPath_s *active_path; // 0x08
};

struct GoOrigSys_s {
    u8 pad0[0x21c];
    GoOrigSysPathSys_s *path_sys; // 0x21c
    u8 pad220[0x224 - 0x220];
    u8 *creatures; // 0x224
};

i32 Action_GoToOriginalPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    nuvec_s difference;
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    GoOrigSys_s *gsys = (GoOrigSys_s *)sys;
    if (gsys == NULL || gsys->path_sys == NULL || !(obj->flags1f8 & 0x400) || obj->b3c8 == 0xff) {
        return 0;
    }
    GoOrigPath_s *original_path = *(GoOrigPath_s **)(gsys->creatures + packet->origin_index * 0xa8 + 0x30);
    GoOrigPath_s *current_path = (GoOrigPath_s *)packet->path_set;
    if (flags != 0) {
        if (current_path == original_path) {
            return 1;
        }
        for (i32 i = 0; i < argc; i++) {
            if (AIActionParseSpeedFn != NULL) {
                AIActionParseSpeedFn(args[i], &packet->goal_speed_mode);
            }
        }
        current_path = (GoOrigPath_s *)packet->path_set;
        *(void **)((u8 *)packet + 0x180) = NULL;
        if (current_path == NULL) {
            return 0;
        }
        if (current_path != gsys->path_sys->active_path || packet->path_node == NULL || (original_path->flags & 2) == 0) {
            return 0;
        }
        for (i32 n = 0; n < original_path->node_count; n++) {
            GoOrigNode_s *node = &original_path->nodes[n];
            if (node->runtime_flags & 1) {
                process->action_data_3 = node;
                AISysCharacterSetPath(packet, (SetPathAIPath_s *)packet->path_set);
                process->path_info.connection = (AIPATHCNX_s *)&gsys->path_sys->active_path->connections[node->connection];
                *(u16 *)((u8 *)process + 0x92) |= 1;
                process->path_info.direction = 0;
                GoOrigCnx_s *cnx = (GoOrigCnx_s *)process->path_info.connection;
                GoOrigNode_s *target = &((GoOrigPath_s *)process->path_info.path)->nodes[cnx->node_index0];
                difference.x = node->pos.x - target->pos.x;
                difference.z = node->pos.z - target->pos.z;
                NuVecRotateY(&difference, &difference, -cnx->rotation);
                process->path_info.dist = difference.z / ((GoOrigCnx_s *)process->path_info.connection)->horizontal_distance;
                process->path_info.width = difference.x;
                AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1, packet->movement_param);
                return 0;
            }
        }
        return 1;
    }
    GoOrigNode_s *node = (GoOrigNode_s *)process->action_data_3;
    if (node == NULL) {
        return 0;
    }
    f32 distance = NuVecXZDistSqr(&packet->pd0->pos5c, &node->pos, &difference);
    if (distance < node->radius_sqr) {
        memset(&packet->path_set, 0, 0x1c);
        AISysCharacterSetPath(packet, (SetPathAIPath_s *)original_path);
        AISysCharacterSetPathCnx(packet, &packet->pd0->pos5c, *(GoToLevelPathCnx_s **)((u8 *)packet + 0x1d4), 0);
        return 1;
    }
    AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1, packet->movement_param);
    return 0;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
