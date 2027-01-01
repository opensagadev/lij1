// legoapi/minicamcut.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/characters/core/players.h"
#include "legoapi/cutscenes/minicamcut.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/levels/levels.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
MINICAM MiniCam = {0};
NUVEC v000 = {0};

// 15 bytes, angle in eax (saga: NuCosApprox2).
static f32 NuCosApprox(i32 angle);

void Minicam_AddCommand(i32 type, f32 duration, i32 argument, void *target, NUVEC position) {
    if (type == MINICAM_COMMAND_MODE || type == MINICAM_COMMAND_EASING) {
        i32 i;
        for (i = MiniCam.command_count; i >= 0; --i) {
            if (MiniCam.duplicate_search[i].type == type) {
                if (MiniCam.duplicate_search[i].argument == argument) {
                    return;
                }
                i = -1;
            }
        }
    }
    if (MiniCam.command_count == 32) {
        return;
    }
    switch (type) {
        case MINICAM_COMMAND_START:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_START;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_END_TIME:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_END_TIME;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_BLEND:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_BLEND;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_HOLD:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_HOLD;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_MODE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_MODE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_EASING:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_EASING;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_FOCUS:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_FOCUS;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
            break;
        case MINICAM_COMMAND_DISTANCE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_DISTANCE;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_PITCH:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_YAW:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_ROLL:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_POSITION:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_POSITION;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = position;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_PITCH_RATE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH_RATE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_YAW_RATE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW_RATE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_ROLL_RATE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL_RATE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_SPLINE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_SPLINE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
            break;
    }
    ++MiniCam.command_count;
}

void MiniCam_ChangeMode(i32 mode) {
    if (mode == MINICAM_MODE_FOLLOW) {
        NUVEC delta;
        MiniCam.distance = NuVecDist(&MiniCam.target, &MiniCam.position, &delta);
        FindAnglesXY(&delta, &MiniCam.pitch, &MiniCam.yaw);
        MiniCam.yaw += 0x8000;
        MiniCam.pitch = -MiniCam.pitch;
        MiniCam.mode = MINICAM_MODE_FOLLOW;
    } else if (mode == MINICAM_MODE_STATIC) {
        MiniCam.mode = MINICAM_MODE_STATIC;
    } else if (mode == MINICAM_MODE_SPLINE) {
        MiniCam.mode = MINICAM_MODE_SPLINE;
    }
}

extern "C" float SeekLinearF(float current, float target, float step);

extern "C" f32 FRAMETIME;

extern "C" u16 SeekRot(u16 current, u16 target, f32 rate);

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

// 15 bytes, angle in eax (saga: NuCosApprox2).
static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

struct FLIGHTTURRET {
    u8 pad0[0xe4];
    nuvec_s *pe4; // 0xe4
    u8 pade8[0xf8 - 0xe8];
    f32 ff8; // 0xf8
    u8 padfc[0x12c - 0xfc];
    u8 b12c; // 0x12c
    u8 b12d; // 0x12d
    u8 pad12e[0x13a - 0x12e];
    u16 flags; // 0x13a
};

struct FLIGHTBLOWUP {
    u8 pad0[0xa0];
    u32 flags; // 0xa0
};

struct FLIGHTTURRETENT {
    FLIGHTTURRET *turret; // 0x00
    FLIGHTBLOWUP *blowup; // 0x04
    u16 count;            // 0x08
    u16 index;            // 0x0a
    nuvec_s *vecs;        // 0x0c
    u16 state;            // 0x10
    f32 timer;            // 0x14
};
typedef struct GIZAIMESSAGE_s GIZAIMESSAGE;
typedef struct FLIGHTOBJ_s FLIGHTOBJ;

typedef struct FLIGHTDATA_s {
    i32 count;
    FLIGHTTURRETENT ent[3];
    i32 vcount;
    nuvec_s vecs[10];
    GIZAIMESSAGE *mad_turret[2];
    FLIGHTOBJ *boss_chopper;
    u8 padd4[0x3fc - 0xd4];
} FLIGHTDATA;

extern MINICAM MiniCam;

// from lb1 legogame/unk_0050bda0.cpp
void FUN_005f8790(WORLDINFO *world) {
    memset(&(*(FLIGHTDATA *)&MiniCam), 0, sizeof((*(FLIGHTDATA *)&MiniCam)));
}

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

void Minicam_AddDeltas(float duration) {
    f32 fraction = NuFdiv(MiniCam.delta_time, duration);
    if (fraction < 0.0f) {
        fraction = 0.0f;
    } else if (fraction > 1.0f) {
        fraction = 1.0f;
    }
    switch (MiniCam.easing) {
        case 1:
            fraction = NuCosApprox((i32)(fraction * 16384.0f + 32768.0f)) + 1.0f;
            break;
        case 2:
            fraction = 1.0f - (NuSinApprox(0x4000 - (i32)(fraction * -32768.0f)) + 1.0f) * 0.5f;
            break;
        case 3:
            fraction = NuCosApprox((i32)(fraction * 16384.0f + 49152.0f));
            break;
        case 4:
            if (fraction < 0.5f) {
                fraction = fraction + fraction;
                fraction = NuSinApprox((i32)(fraction * 16384.0f)) * 0.5f;
            } else if (fraction > 0.5f) {
                fraction = (fraction - 0.5f) * 2.0f;
                fraction = (1.0f - NuSinApprox((i32)(fraction * 16384.0f + 16384.0f))) * 0.5f + 0.5f;
            } else {
                fraction = 0.5f;
            }
            break;
    }
    if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
        i32 pitch_delta = RotDiff(MiniCam.start_pitch, MiniCam.target_pitch);
        i32 yaw_delta = RotDiff(MiniCam.start_yaw, MiniCam.target_yaw);
        i32 roll_delta = RotDiff(MiniCam.start_roll, MiniCam.target_roll);
        MiniCam.pitch = SeekRot(MiniCam.pitch, (u16)(i32)(MiniCam.start_pitch + pitch_delta * fraction), 10.0f);
        MiniCam.yaw = SeekRot(MiniCam.yaw, (u16)(i32)(MiniCam.start_yaw + yaw_delta * fraction), 10.0f);
        MiniCam.roll = SeekRot(MiniCam.roll, (u16)(i32)(MiniCam.start_roll + roll_delta * fraction), 10.0f);
        MiniCam.distance = (MiniCam.target_distance - MiniCam.start_distance) * fraction + MiniCam.start_distance;
    } else if (MiniCam.mode == MINICAM_MODE_STATIC) {
        MiniCam.position.x += MiniCam.position_velocity.x * FRAMETIME;
        MiniCam.position.y += MiniCam.position_velocity.y * FRAMETIME;
        MiniCam.position.z += MiniCam.position_velocity.z * FRAMETIME;
    } else if (MiniCam.mode == MINICAM_MODE_SPLINE) {
        PointAlongSpline(MiniCam.position_spline, fraction, &MiniCam.position, NULL, NULL, 0);
    }
    MiniCam.focus_offset.x -= MiniCam.focus_velocity.x * FRAMETIME;
    MiniCam.focus_offset.y -= MiniCam.focus_velocity.y * FRAMETIME;
    MiniCam.focus_offset.z -= MiniCam.focus_velocity.z * FRAMETIME;
    if (MiniCam.focus != NULL) {
        NUVEC target;
        NuVecAdd(&target, MiniCam.focus, &MiniCam.focus_offset);
        MiniCam.target.x = SeekLinearF(MiniCam.target.x, target.x, 10.0f);
        MiniCam.target.y = SeekLinearF(MiniCam.target.y, target.y, 10.0f);
        MiniCam.target.z = SeekLinearF(MiniCam.target.z, target.z, 10.0f);
    }
}

void Minicam_ClearDeltas(void) {
    MiniCam.start_distance = MiniCam.target_distance = MiniCam.distance;
    MiniCam.start_pitch = MiniCam.target_pitch = MiniCam.pitch;
    MiniCam.start_yaw = MiniCam.target_yaw = MiniCam.yaw;
    MiniCam.start_roll = MiniCam.target_roll = MiniCam.roll;
    MiniCam.focus_offset = MiniCam.focus_velocity = v000;
}

void Minicam_ResetForNextCommand(void) {
    i32 i;
    Minicam_ClearDeltas();
    for (i = 0; MiniCam.current_command + i + 1 < MiniCam.command_count; i++) {
        MiniCam.commands[i] = MiniCam.commands[MiniCam.current_command + i + 1];
    }
    MiniCam.command_count = (u8)i;
    memset(&MiniCam.commands[MiniCam.command_count], 0, (32 - MiniCam.command_count) * sizeof(MINICAM_COMMAND));
    MiniCam.current_command = 0;
    MiniCam.delta_time = 0.0f;
}

extern "C" void MiniCam_Clear(void) {
    memset(&MiniCam, 0, sizeof(MiniCam));
}

u16 ObstacleCamRotZ = 0;

void Minicam_CalcCamPos(void) {
    if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
        MiniCam.position.y = MiniCam.position.x = 0.0f;
        MiniCam.position.z = MiniCam.distance;
        NuVecRotateX(&MiniCam.position, &MiniCam.position, MiniCam.pitch);
        NuVecRotateY(&MiniCam.position, &MiniCam.position, MiniCam.yaw);
        ObstacleCamRotZ = MiniCam.roll;
        NuVecAdd(&MiniCam.position, &MiniCam.position, &MiniCam.target);
    }
}

f32 ObstacleCamBlendInTime = 0;
u8 ObstacleCamAlwaysSnapAngles = 0;
i32 ObstacleCamBorders = 0;
NUGSPLINE *ObstacleCamSpl = 0;
f32 ObstacleCamEnd = 0;
f32 ObstacleCamBlendOutTime = 0;
f32 ObstacleCamStart = 0;
i32 ObstacleCamHoldUntilPlayersMove = 0;
f32 ObstacleCamTime = 0;
NUVEC *ObstacleCamCutTgtPtr = 0;
NUVEC *ObstacleCamCutCamPtr = 0;

void GameCameraMakeMiniCut(NUGSPLINE *spline, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 borders, i32 hold_until_players_move) {
    if (spline == NULL) {
        return;
    }
    ObstacleCamSpl = spline;
    ObstacleCamStart = start;
    ObstacleCamEnd = end;
    ObstacleCamTime = 0.0f;
    ObstacleCamRotZ = 0;
    ObstacleCamBlendInTime = blend_in;
    ObstacleCamBlendOutTime = blend_out;
    ObstacleCamCutTgtPtr = NULL;
    ObstacleCamCutCamPtr = NULL;
    ObstacleCamBorders = borders;
    ObstacleCamHoldUntilPlayersMove = VehicleArea == 0 ? hold_until_players_move : 0;
    if (borders != 0) {
        if (start == 0.0f && blend_in <= 0.0f) {
            CutBorderScale = 1.0f;
        }
    }
    if (start <= 0.0f && blend_in <= 0.0f) {
        GameCam->mode = GAMECAM_MODE_NONE;
        GameCam->blend_time = GameCam->blend_duration;
    }
    Hint_CancelCurrent();
    ObstacleCamAlwaysSnapAngles = 0;
}

struct DoorCamState {
    i16 w0;
    i16 w2;
    i32 pad4;
    nuvec_s *pts;
    i32 v;
};

extern DoorCamState g_unk00acced8;
extern nuvec_s g_unk00acd2e4[2];
void GameCameraMakeMiniCut(NUGSPLINE *spline, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 borders, i32 hold_until_players_move);
extern "C" nuvec_s *ObstacleCamCutTgtPtr;
extern "C" nuvec_s *ObstacleCamCutCamPtr;

// from lb1 gameapi/unk_006162c0.cpp
void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 target_guid, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 follow_target,
                      i32 follow_camera, i32 borders) {
    g_unk00acced8.w0 = 2;
    g_unk00acced8.w2 = 0xc;
    g_unk00acced8.pts = g_unk00acd2e4;
    g_unk00acced8.v = target_guid;
    memset(&MiniCam, 0, sizeof(MiniCam));
    if (camera != NULL) {
        g_unk00acd2e4[0] = *camera;
    }
    if (target != NULL) {
        g_unk00acd2e4[1] = *target;
    }
    ((void (*)(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6))GameCameraMakeMiniCut)((i32)&g_unk00acced8, start, end, blend_in,
                                                                                              blend_out, borders, 0);
    if (target != NULL && follow_target != 0) {
        ObstacleCamCutTgtPtr = target;
    }
    if (camera != NULL && follow_camera != 0) {
        ObstacleCamCutCamPtr = camera;
    }
}

extern u8 g_unk00accec6;

// from lb1 gameapi/unk_006162c0.cpp
// TCS Minicam_Update.
void Minicam_Update(void) {
    f32 distance = MiniCam.distance;
    i32 pitch = MiniCam.pitch;
    i32 yaw = MiniCam.yaw;
    i32 roll = MiniCam.roll;
    i32 pitch_rate = 0;
    i32 yaw_rate = 0;
    i32 roll_rate = 0;
    NUVEC *focus = MiniCam.focus;
    NUVEC position = MiniCam.position;
    f32 command_duration = 0.0f;
    i32 type;
    i32 done = 0;

    while (!done && MiniCam.current_command < MiniCam.command_count) {
        switch (MiniCam.commands[MiniCam.current_command].type) {
            case 0:
                return;
            case 1:
            case 3:
            case 4:
                command_duration = MiniCam.commands[MiniCam.current_command].duration;
                done = 1;
                break;
            case 2:
                done = 1;
                break;
            case 5:
                command_duration = MiniCam.commands[MiniCam.current_command].duration;
                Minicam_ClearDeltas();
                done = 1;
                break;
            case 6: {
                i32 target_pitch;
                i32 old_yaw;
                i32 old_roll;
                f32 old_distance;
                MiniCam_ChangeMode(MiniCam.commands[MiniCam.current_command].argument);
                MiniCam.target_pitch = pitch_rate == 0 ? pitch : (i32)(pitch_rate * 0.0);
                MiniCam.start_pitch = MiniCam.pitch;
                old_yaw = MiniCam.target_yaw;
                old_roll = MiniCam.target_roll;
                old_distance = MiniCam.target_distance;
                target_pitch = MiniCam.target_pitch;
                Minicam_ClearDeltas();
                if (target_pitch == pitch) {
                    pitch = MiniCam.target_pitch;
                }
                if (old_yaw == yaw) {
                    yaw = MiniCam.target_yaw;
                }
                if (old_roll == roll) {
                    roll = MiniCam.target_roll;
                }
                if (old_distance == distance) {
                    distance = MiniCam.target_distance;
                }
                ++MiniCam.current_command;
                break;
            }
            case 7:
                MiniCam.easing = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 8:
                focus = MiniCam.commands[MiniCam.current_command].target;
                ++MiniCam.current_command;
                break;
            case 9:
                distance = MiniCam.commands[MiniCam.current_command].duration;
                ++MiniCam.current_command;
                break;
            case 10:
                pitch = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 11:
                yaw = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 12:
                roll = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 13:
                pitch_rate = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 14:
                yaw_rate = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 15:
                roll_rate = MiniCam.commands[MiniCam.current_command].argument;
                ++MiniCam.current_command;
                break;
            case 16:
                position = MiniCam.commands[MiniCam.current_command].position;
                ++MiniCam.current_command;
                break;
            case 17:
                MiniCam.position_spline = (NUGSPLINE *)MiniCam.commands[MiniCam.current_command].target;
                ++MiniCam.current_command;
                break;
            default:
                ++MiniCam.current_command;
                return;
        }
    }

    MiniCam.elapsed_time += FRAMETIME;
    if (MiniCam.duration != 0.0f && MiniCam.elapsed_time > MiniCam.duration) {
        Minicam_AddDeltas(command_duration);
        Minicam_CalcCamPos();
        ObstacleCamEnd = 0.0f;
        if (ObstacleCamBlendOutTime == 0.0f) {
            GameCam->mode = 0xff;
            Minicam_ResetForNextCommand();
        }
        if (MiniCutCam == 0) {
            Minicam_ResetForNextCommand();
        }
        return;
    }
    if (MiniCam.current_command >= MiniCam.command_count) {
        Minicam_AddDeltas(1000000000.0f);
        Minicam_CalcCamPos();
        return;
    }
    type = MiniCam.commands[MiniCam.current_command].type;
    if (type == 1) {
        if (MiniCam.delta_time < command_duration) {
            MiniCam.delta_time += FRAMETIME;
        } else {
            NUVEC delta;
            MiniCam.distance = NuVecDist((nuvec_s *)&GameCam->render_mtx.m30, MiniCam.focus, &delta);
            MiniCam.start_distance = MiniCam.distance;
            MiniCam.pitch = GameCam->pitch + 0x8000;
            MiniCam.start_pitch = MiniCam.pitch;
            MiniCam.yaw = GameCam->input_yaw;
            MiniCam.start_yaw = MiniCam.yaw;
            MiniCam.position = GameCam->position;
            Minicam_ResetForNextCommand();
        }
        return;
    }
    if (type == 3) {
        if (MiniCam.delta_time < command_duration) {
            MiniCam.delta_time += FRAMETIME;
            Minicam_AddDeltas(command_duration);
            Minicam_CalcCamPos();
            return;
        }
        g_unk00accec6 = 0;
        Minicam_CalcCamPos();
        ObstacleCamEnd = ObstacleCamTime;
        if (ObstacleCamBlendOutTime == 0.0f) {
            GameCam->mode = 0xff;
            Minicam_ResetForNextCommand();
        }
        Minicam_ResetForNextCommand();
        return;
    }
    if (type == 4 && MiniCam.delta_time == 0.0f) {
        if (command_duration == 0.0f) {
            MiniCam.focus = focus;
            MiniCam.distance = distance;
            MiniCam.focus_offset = v000;
            MiniCam.position = position;
            MiniCam.pitch = pitch;
            MiniCam.yaw = yaw;
            MiniCam.roll = roll;
            Minicam_ClearDeltas();
            GameCam->mode = 0xff;
        } else {
            if (pitch_rate == 0) {
                MiniCam.target_pitch = pitch;
            } else {
                MiniCam.target_pitch = (i32)(pitch_rate * command_duration);
            }
            MiniCam.start_pitch = MiniCam.pitch;
            if (yaw_rate == 0) {
                MiniCam.target_yaw = yaw;
            } else {
                MiniCam.target_yaw = (i32)(yaw_rate * command_duration);
            }
            MiniCam.start_yaw = MiniCam.yaw;
            if (roll_rate == 0) {
                MiniCam.target_roll = roll;
            } else {
                MiniCam.target_roll = (i32)(roll_rate * command_duration);
            }
            MiniCam.target_distance = distance;
            MiniCam.start_roll = MiniCam.roll;
            MiniCam.start_distance = MiniCam.distance;
            if (focus != MiniCam.focus) {
                NuVecSub(&MiniCam.focus_offset, MiniCam.focus, focus);
                NuVecScale(&MiniCam.focus_velocity, &MiniCam.focus_offset, 1.0f / command_duration);
                MiniCam.focus = focus;
            }
            NuVecSub(&MiniCam.position_velocity, &position, &MiniCam.position);
            NuVecScale(&MiniCam.position_velocity, &MiniCam.position_velocity, 1.0f / command_duration);
        }
    }
    MiniCam.delta_time += FRAMETIME;
    if (MiniCam.delta_time >= command_duration) {
        Minicam_AddDeltas(command_duration);
        Minicam_ResetForNextCommand();
    } else {
        Minicam_AddDeltas(command_duration);
    }
    Minicam_CalcCamPos();
}

void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 target_guid, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 follow_target,
                      i32 follow_camera, i32 borders);

// from lb1 gameapi/unk_006162c0.cpp
// TCS GameCameraMakeMiniCut3.
void GameCameraMakeMiniCut3(i32 flags, f32 distance, i32 pitch, i32 yaw, i32 roll, nuvec_s *focus, i32 target_guid, nuvec_s *position,
                            f32 start_time, f32 blend_in_time, f32 end_time, f32 blend_out_time, f32 blend_time, f32 hold_time,
                            f32 max_time, i32 borders, i32 spline, i8 mode, i8 easing) {
    f32 remaining;
    GameCam->blend_time = GameCam->blend_duration;
    MiniCam.borders = borders;
    if (flags & 0x200) {
        MiniCam.duration = max_time;
        if ((flags & 0x80) && focus != NULL) {
            Door_SetCamState(&MiniCam.position, &MiniCam.target, target_guid, start_time, 1000000000.0f, blend_in_time, 0.0f, 1, 1,
                             MiniCam.borders);
            MiniCam.focus = focus;
            MiniCam.focus_offset = v000;
            MiniCam.target = *focus;
            MiniCam.position = *position;
        } else {
            Door_SetCamState(&MiniCam.position, NULL, target_guid, start_time, 1000000000.0f, blend_in_time, 0.0f, 1, 1, MiniCam.borders);
            MiniCam.focus = &MiniCam.target;
            MiniCam.focus_offset = v000;
            MiniCam.target = v000;
            MiniCam.position = *position;
        }
        Minicam_AddCommand(MINICAM_COMMAND_START, blend_in_time, 0, NULL, v000);
    }
    if ((flags & 0x1c00) == 0) {
        blend_time = 0.0f;
        flags |= 0x800;
    }
    if (flags & 0x80) {
        Minicam_AddCommand(MINICAM_COMMAND_FOCUS, 0.0f, 0, focus, v000);
    }
    if (flags & 0x100) {
        Minicam_AddCommand(MINICAM_COMMAND_POSITION, 0.0f, 0, NULL, *position);
    } else if (flags & 0x2000) {
        Minicam_AddCommand(17, 0.0f, 0, (void *)spline, v000);
    } else if (flags & 1) {
        Minicam_AddCommand(MINICAM_COMMAND_DISTANCE, distance, 0, NULL, v000);
    }
    if (flags & 0x10) {
        Minicam_AddCommand(MINICAM_COMMAND_PITCH_RATE, 0.0f, pitch, NULL, v000);
    } else if (flags & 2) {
        Minicam_AddCommand(MINICAM_COMMAND_PITCH, 0.0f, pitch, NULL, v000);
    }
    if (flags & 0x20) {
        Minicam_AddCommand(14, 0.0f, yaw, NULL, v000);
    } else if (flags & 4) {
        Minicam_AddCommand(MINICAM_COMMAND_YAW, 0.0f, yaw, NULL, v000);
    }
    if (flags & 0x40) {
        Minicam_AddCommand(15, 0.0f, roll, NULL, v000);
    }
    if (flags & 8) {
        Minicam_AddCommand(MINICAM_COMMAND_ROLL, 0.0f, roll, NULL, v000);
    }
    if (mode != -1) {
        Minicam_AddCommand(MINICAM_COMMAND_MODE, 0.0f, mode, NULL, v000);
    }
    if (easing != -1) {
        Minicam_AddCommand(MINICAM_COMMAND_EASING, 0.0f, easing, NULL, v000);
    }
    if ((flags & 1) && (flags & 4) && blend_in_time > 0.0f && blend_time == 0.0f) {
        blend_time = 0.01f;
    }
    if ((flags & 0x800) && (flags & 0x1000)) {
        if (hold_time > blend_time) {
            Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
            Minicam_AddCommand(MINICAM_COMMAND_HOLD, hold_time - blend_time, 0, NULL, v000);
        } else {
            Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
        }
    } else if (flags & 0x800) {
        Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
    } else if (flags & 0x1000) {
        Minicam_AddCommand(MINICAM_COMMAND_HOLD, hold_time, 0, NULL, v000);
    }
    if (flags & 0x400) {
        remaining = end_time;
        if ((flags & 0x800) && (flags & 0x1000)) {
            if (hold_time > blend_time) {
                remaining = end_time - hold_time;
            } else {
                remaining = end_time - blend_time;
            }
        } else if (flags & 0x800) {
            remaining = end_time - blend_time;
        } else if (flags & 0x1000) {
            remaining = end_time - hold_time;
        }
        if (remaining < 0.0f) {
            remaining = 0.0f;
        }
        Minicam_AddCommand(MINICAM_COMMAND_END_TIME, remaining, 0, NULL, v000);
        ObstacleCamBlendOutTime = blend_out_time;
    }
}

static void VuVecSet_005fa240(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_005fa240(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_005fa240(v, x, y, z, w);
}

// from lb1 legogame/unk_004db8b0.cpp
void Unk_005fa260(void) {
}
