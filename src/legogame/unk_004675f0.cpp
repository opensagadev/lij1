// legogame/unk_004675f0.cpp: ported from lb1.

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

extern i32 lightning_type;
extern f32 lightning_sizew[2];
extern f32 lightning_sizel[2];
extern f32 lightning_sizewab[2];
extern f32 lightning_endw[2];
extern i32 lightning_col[2];

extern "C" void ForceLightning_Origin(GameObject_s *obj, nuvec_s *primary, nuvec_s *secondary);

extern "C" void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);

extern "C" void PlaySfx(char *name, nuvec_s *pos);

i32 Action_ForceLightning(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 dt) {
    GameObject_s *obj = NULL;
    nuvec_s target;
    nuvec_s dir;
    nuvec_s origin[2];
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        obj = packet->pd0->obj;
    }
    if (first_time && param_count > 0) {
        for (i32 i = 0; i < param_count; i++) {
            char *value = NuStrIStr(params[i], "locator=");
            if (value != NULL) {
                AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
                if (loc != NULL) {
                    process->action_pos = *(nuvec_s *)((u8 *)loc + 0x10);
                    process->action_data_1 = 1;
                }
            } else if ((value = NuStrIStr(params[i], "randxz=")) != NULL) {
                process->action_data_4 = AIParamToFloat(process, value + 7);
            }
        }
    }
    if (obj == NULL || process->action_data_1 == 0) {
        return 0;
    }
    ForceLightning_Origin(obj, &origin[0], &origin[1]);
    target = process->action_pos;
    if (process->action_data_4 > 0.0f) {
        target.x += process->action_data_4 - NuRandFloat() * (process->action_data_4 + process->action_data_4);
        target.z += process->action_data_4 - NuRandFloat() * (process->action_data_4 + process->action_data_4);
    }
    for (i32 i = 0; i < 2; i++) {
        if (origin[i].y != 1000000000.0) {
            f32 dist = NuVecDist(&target, &origin[i], &dir);
            NuLgtLaser(lightning_type, lightning_sizew[0], lightning_sizel[0], lightning_sizewab[0], &origin[i], &dir, lightning_col[0],
                       lightning_endw[0], dist);
            PlaySfx("ForceLightningLp", &process->action_pos);
        }
    }
    packet->look_target = &process->action_pos;
    return 0;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

void UnkSetClampedF32B(f32 dist);

i32 Action_SetAO_InitRowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "Dist");
            if (s != 0) {
                UnkSetClampedF32B(AIParamToFloat(process, s + 5));
            }
        }
    }
    return 1;
}

void UnkSetClampedF32(f32 dist);

i32 Action_SetAO_RowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "Dist");
            if (s != 0) {
                UnkSetClampedF32(AIParamToFloat(process, s + 5));
            }
        }
    }
    return 1;
}

void oneAtOnce_SetAttackersPerRow(i32 count);

i32 Action_SetAO_AttackersPerRow(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "num");
                if (s != 0) {
                    oneAtOnce_SetAttackersPerRow((i32)AIParamToFloat(process, s + 4));
                }
            }
        }
    }
    return 1;
}

static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

// from lb1 batman/aiactions_unk.cpp
i32 Action_SetUseOneAtOnce(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = NULL;
    i32 enabled = 1;
    if (flags != 0) {
        if (packet != NULL) {
            obj = packet->pd0->obj;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *value = NuStrIStr(args[i], "character");
                if (value != NULL) {
                    value += 10;
                    if (NuStrICmp(value, "myself") == 0 && packet != NULL) {
                        obj = packet->pd0->obj;
                    } else {
                        obj = GetNamedGameObjectInl(WORLD->aiSys2bf8, value);
                    }
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    enabled = 0;
                }
            }
        }
        if (obj != NULL) {
            obj->use_one_at_once = enabled;
        }
    }
    return 1;
}

void oneAtOnce_SetNumAttackers(i32 count);

i32 Action_SetAO_MaxAttackers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "max");
                if (s != 0) {
                    oneAtOnce_SetNumAttackers((i32)AIParamToFloat(process, s + 4));
                }
            }
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
