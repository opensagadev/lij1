// legogame/unk_00461ab0.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>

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

i32 Action_PlayOverlay(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    char *name = 0;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                name = s + NuStrLen("name") + 1;
            }
        }
        if (name != 0) {
            i32 handle = music_man.GetTrackHandle(8, name);
            if (handle != -1) {
                music_man.SelectTrackByHandle(8, handle);
                music_man.PlayTrack(8);
            }
        }
    }
    return 1;
}

i32 Action_FaceCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                process->action_data_3 = GetNamedGameObjectInl(sys, s + 10);
            } else {
                process->action_timer = AIParamToFloat(process, args[i]);
            }
        }
    }
    if (packet != 0 && process->action_data_3 != 0) {
        packet->look_target = &((GameObject_s *)process->action_data_3)->position;
    }
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

// from lb1 batman/aiactions_unk.cpp
i32 Action_TurnToFaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, i32 argc, i32 flags, f32 time) {
    Unk_AIPacketObj *opponent;
    if (packet == 0) {
        return 1;
    }
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s;
            if ((s = NuStrIStr(args[i], "speed")) != 0) {
                process->action_data_4 = AIParamToFloatEx(packet, process, s + 6);
            } else if (NuStrICmp(args[i], "nearest_opponent") == 0) {
                process->action_data_1 = 1;
            } else {
                process->action_timer = AIParamToFloatEx(packet, process, args[i]);
            }
        }
        if (process->action_timer == 0.0f) {
            process->action_timer = 1.0f;
        }
    }
    if (process->action_data_1 != 0) {
        opponent = packet->pd4;
    } else {
        opponent = packet->pe4;
    }
    if (opponent != NULL && opponent->ai != NULL) {
        nuvec_s dir;
        nuvec_s fwd;
        dir.x = opponent->pos5c.x - packet->pd0->pos5c.x;
        dir.z = opponent->pos5c.z - packet->pd0->pos5c.z;
        dir.y = 0.0f;
        NuVecNorm(&dir, &dir);
        fwd.y = 0.0f;
        fwd.x = 0.0f;
        fwd.z = 1.0f;
        NuVecRotateY(&fwd, &fwd, *(u16 *)((u8 *)packet->pd0 + 0x246));
        NuVecNorm(&fwd, &fwd);
        if (fwd.x * dir.x + fwd.z * dir.z >= 0.95f) {
            return 1;
        }
        NuVecScale(&dir, &dir, process->action_data_4);
        process->action_pos.x = packet->pd0->pos5c.x + dir.x + fwd.x;
        process->action_pos.y = opponent->pos5c.y;
        process->action_pos.z = packet->pd0->pos5c.z + dir.z + fwd.z;
        packet->look_target = &process->action_pos;
    }
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

extern "C" numtx_s *NuCameraGetMtx(void);

extern "C" void SetHeadTarget(GameObject_s *obj, nuvec_s *target, i32 a, f32 b, f32 c, f32 d);

i32 Action_FaceCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s;
            if (NuStrICmp("look_at_camera", args[i]) == 0) {
                process->hold_special_button = 1;
            } else if ((s = NuStrIStr(args[i], "mintime")) != 0) {
                min_time = AIParamToFloatEx(packet, process, s + 8);
            } else if ((s = NuStrIStr(args[i], "maxtime")) != 0) {
                max_time = AIParamToFloatEx(packet, process, s + 8);
            } else {
                process->action_timer = AIParamToFloat(process, args[i]);
            }
        }
        if (process->action_timer == 0.0f && max_time > min_time) {
            process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
        }
    }
    numtx_s *cam = NuCameraGetMtx();
    if (cam != 0) {
        packet->look_target = (nuvec_s *)&cam->m30;
        if (process->hold_special_button != 0) {
            SetHeadTarget(obj, obj->look_target, 7, 1.0f, 0.0f, 0.0f);
        }
    }
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SpinOnSpot(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "mintime=");
            if (s != 0) {
                min_time = AIParamToFloatEx(packet, process, s + 8);
            } else if ((s = NuStrIStr(args[i], "maxtime=")) != 0) {
                max_time = AIParamToFloatEx(packet, process, s + 8);
            } else if ((s = NuStrIStr(args[i], "time=")) != 0) {
                process->action_timer = AIParamToFloatEx(packet, process, s + 5);
            } else if ((s = NuStrIStr(args[i], "rot_rate=")) != 0) {
                process->action_data_4 = (f32)(i32)(AIParamToFloatEx(packet, process, s + 9) * 182.04444885253906);
            }
        }
        if (min_time != max_time) {
            process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
        }
        process->action_data_6 = obj->u246;
    }
    process->action_data_6 += (i16)(process->action_data_4 * time);
    process->action_pos.x = 0.0f;
    process->action_pos.y = 0.0f;
    process->action_pos.z = 1.0f;
    NuVecRotateY(&process->action_pos, &process->action_pos, process->action_data_6);
    NuVecAdd(&process->action_pos, &process->action_pos, &obj->v80);
    packet->look_target = &process->action_pos;
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}
