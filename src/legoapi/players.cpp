// legoapi/players.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include <stdlib.h>
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuplane.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/leveldata_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct GameObject_s;

struct nuhspecial_s;

extern i32 g_unk00933c3c;

i32 PlayerID[2] = {-1, -1};
struct GAMECAMERA_s;

extern "C" GameObject_s *Player[8];

struct GAMEMESSAGE_s;

struct GAMECAMERA_s;

extern "C" PLAYERSTARTENTRY PlayerStart[8];

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;

    union {
        void (*fn[5])(struct bolt_s *);

        struct {
            u8 pad44_48[0x4];
            u16 target_deg_near;
        };
    };

    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;

    union {
        nuhspecial_s obj;

        struct {
            u8 pad6c_70[0x4];
            f32 target_dist_mid;
            u16 target_deg_near_74;
            u16 target_deg_mid;
        };
    };

    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 Arcade_GetMode(u32 *flags);
extern i32 g_unk009604c0;
extern i32 g_unk00960524;
extern i32 g_unk009604c4;
extern CHARCONTEXTINFO *CInfo;

extern i32 PlayerStartSplineIndex;

extern i32 g_unk00acc650;

extern "C" i32 RenderHubFromCutscenePlayer;

extern i32 g_unk00ace83c;

extern "C" i32 hub_from_superstory;

struct EDATA_s {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
};

i32 FUN_0061fcd0(EDATA_s *o, u32 mask, u32 value);

extern EDATA_s *EDataList;

extern "C" u8 *Door_FindByIndex(WORLDINFO_s *ctx, i32 level, i32 id, nuvec_s *pos);

extern "C" i32 g_unk00936ca0;

typedef struct DOOR_s {
    char name[0x80];               // 0x00
    char camera_spline_name[0x20]; // 0x80
    nugspline_s *spline;           // 0xa0
    nuvec_s point0;                // 0xa4
    nuvec_s point1;                // 0xb0
    nuvec_s opposite_midpoint;     // 0xbc
    nuvec_s point3;                // 0xc8
    nuvec_s pos;                   // 0xd4
    f32 radius;                    // 0xe0
    nuvec_s normal;                // 0xe4
    i16 level;                     // 0xf0
    i16 level_f2;                  // 0xf2
    i16 freeplay_level;            // 0xf4
    u8 teleport_in;                // 0xf6, 0 = "air"
    u8 teleport_out;               // 0xf7, 0 = "air"
    i8 next_sock;                  // 0xf8
    u8 flags;                      // 0xf9
    i8 vehicle;                    // 0xfa
    u8 locked;                     // 0xfb, set from "FALSE" by the ActivateDoor action
    nugspline_s *camera_spline;    // 0xfc
    f32 camera_wait;               // 0x100
    f32 camera_blend_time;         // 0x104
    u64 takeover_character_mask;   // 0x108
    NUPLANE plane;                 // 0x110
    void *cutscene;                // 0x120
    u32 pad124;
} DOOR_s;

extern "C" DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);

extern i32 hub_from_arcade;

extern i32 hub_startoutsidebonusdoor_area;

extern AREADATA_s *ADataList;

extern char DoorExitName[];

extern "C" i32 StartDoorPositions(void);

extern nugspline_s *Door_CutSpline;

extern char Door_ExitCameraSplineName[];

extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

extern "C" nuvec_s Door_CutCamPos0;

extern "C" nuvec_s Door_CutCamPos1;

extern "C" i32 Door_UseCutCam;

struct PLAYER_SOCK_START {
    i32 f0;
    i32 f4;
};

union PLAYER_POSITION_SOCK {
    i32 sock[14];
    PLAYER_SOCK_START start;
};

typedef struct SOCKSEGMENT_s { // size 0x80
    NUVEC min;                 // 0x00
    NUVEC max;                 // 0x0c
    NUVEC planes[6];           // 0x18
    NUVEC midpoint;            // 0x60
    NUVEC next_midpoint;       // 0x6c
    f32 length;                // 0x78
    f32 distance_from_start;   // 0x7c
} SOCKSEGMENT;

// LB1 layout: 0x184 bytes, 32 per system. Offsets up to 0xd8 follow saga-pc
// socksys.h; from 0xdc LB1 has a single overlap mask dword.
struct SockObject {
    u8 pad[0xc];
};

typedef struct SOCK_s {
    struct nugspline_s *cam;     // 0x00
    struct nugspline_s *a;       // 0x04
    struct nugspline_s *b;       // 0x08
    struct nugspline_s *c;       // 0x0c
    struct nugspline_s *d;       // 0x10
    struct nugspline_s *mid;     // 0x14
    struct nugspline_s *left;    // 0x18
    struct nugspline_s *right;   // 0x1c
    struct nugspline_s *look;    // 0x20
    struct nugspline_s *lateral; // 0x24
    struct nugspline_s *trackin; // 0x28
    struct nugspline_s *limit;   // 0x2c
    u16 length;                  // 0x30
    u8 valid;                    // 0x32

    union {
        u8 looped;
        u8 looping; // 0x33
    };

    SOCKSEGMENT *segments;          // 0x34
    SOCKROT *cam_rotations;         // 0x38
    SOCKROT *mid_rotations;         // 0x3c
    NUVEC min;                      // 0x40
    NUVEC max;                      // 0x4c
    NUVEC center;                   // 0x58
    f32 extent;                     // 0x64
    u16 flags;                      // 0x68 (0x100 = turned off)
    u16 player_flags;               // 0x6a, 1 = one player only, 2 = two only
    u8 pad6c;                       // 0x6c
    u8 look_ahead_segments;         // 0x6d
    u16 input_yaw;                  // 0x6e
    u8 pad70[0x74 - 0x70];          // 0x70
    f32 mid_force_inner_radius;     // 0x074, saga-pc socksys.h
    f32 mid_force_outer_radius;     // 0x078, saga-pc socksys.h
    f32 look_scale;                 // 0x07c
    f32 look_width;                 // 0x080
    f32 look_height;                // 0x084
    f32 look_ratio_xz;              // 0x088
    f32 look_ratio_y;               // 0x08c
    f32 camera_position_seek;       // 0x090
    f32 camera_angle_seek;          // 0x094
    f32 loop_length;                // 0x098
    f32 camera_local_x_ratio;       // 0x09c
    f32 camera_vertical_ratio;      // 0x0a0
    f32 camera_lateral_ratio;       // 0x0a4
    NUVEC camera_arena_offset;      // 0x0a8, saga-pc socksys.h
    f32 camera_rail_offset;         // 0x0b4, saga-pc socksys.h
    NUVEC camera_arena_blend;       // 0x0b8, saga-pc socksys.h
    f32 camera_distance_to_target;  // 0x0c4
    f32 camera_pullback_ratio;      // 0x0c8
    f32 single_player_pullback;     // 0x0cc
    f32 two_player_pullback;        // 0x0d0
    f32 camera_height_above_ground; // 0x0d4
    f32 camera_shake;               // 0x0d8
    u32 overlap_exclusion_mask[1];  // 0xdc
    char name[0x10];                // 0xe0
    f32 overlap_blend_ratio;        // 0xf0
    struct SockObject *objects;     // 0xf4
    u16 object_count;               // 0xf8
    u8 pad3[0xfc - 0xfa];

    struct {
        u8 value;
        i8 edge;
    } blend_entries[4]; // 0xfc

    i32 blend_count; // 0x104
    f32 f108;
    f32 f10c;
    f32 f110;
    f32 f114;
    f32 f118;
    f32 f11c;
    f32 camera_tilt_angle_change; // 0x120, saga-pc socksys.h
    f32 camera_tilt_angle_rate;   // 0x124, saga-pc socksys.h
    f32 f128;
    i32 f12c;
    f32 f130;
    i32 f134;
    i32 f138;
    u8 pad4[0x184 - 0x13c];
} SOCK;

typedef struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
} SOCKSYS;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

extern "C" void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);

static void VuVecSet_005b1be0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

// from lb1 gameapi/unk_005c1280.cpp
void Players_InitPositions(WORLDINFO_s *world) {
    i32 bonus = world->area != NULL && (world->area->flags & 4) != 0;
    nugspline_s *spline;
    i32 first_pair;
    i32 index;
    for (index = 0; index < 8; ++index) {
        PlayerStart[index].pos = &v000;
        PlayerStart[index].angle = 0;
    }
    if (world->start_door != NULL && !bonus) {
        spline = world->start_door->spline;
        first_pair = 2;
    } else {
        if (PlayerStartSplineIndex != -1) {
            spline = world->camera_splines[PlayerStartSplineIndex];
        } else {
            spline = NULL;
        }
        first_pair = 0;
    }
    if (spline != NULL) {
        i32 pair = first_pair;
        for (index = 0; index < 8; ++index) {
            nuvec_s direction;
            i32 point = pair * 2;
            PlayerStart[index].pos = &spline->pts[point];
            NuVecSub(&direction, &spline->pts[point + 1], PlayerStart[index].pos);
            PlayerStart[index].angle = NuAtan2D(direction.x, direction.z);
            ++pair;
            if (pair * 2 + 2 > spline->length) {
                pair = first_pair;
            }
        }
        if (bonus && spline->length >= 4) {
            i32 count = spline->length / 4;
            i32 start = qrand() / (65535 / count + 1) * 4;
            PlayerStart->pos = &spline->pts[start];
            PlayerStart->angle = NuAtan2D(spline->pts[start + 1].x - PlayerStart->pos->x, spline->pts[start + 1].z - PlayerStart->pos->z);
            PlayerStart[1].pos = &spline->pts[start + 2];
            PlayerStart[1].angle =
                NuAtan2D(spline->pts[start + 3].x - PlayerStart->pos->x, spline->pts[start + 3].z - PlayerStart[1].pos->z);
        }
    }
    if ((world->area != NULL && (world->area->flags & 0x40) != 0 && g_unk00acc650 != world->i124 && RenderHubFromCutscenePlayer == 0) ||
        g_unk00ace83c != 0) {
        void *door = NULL;
        if (hub_from_superstory != -1) {
            i32 area = FUN_0061fcd0(&EDataList[hub_from_superstory], 5, 5);
            door = Door_FindByIndex(world, area, -1, NULL);
        } else if (g_unk00936ca0 != -1) {
            door = Door_FindByName(world, "mission_door");
        } else if (hub_from_arcade != -1) {
            door = Door_FindByName(world, "door_to_network");
        } else if (hub_startoutsidebonusdoor_area != -1) {
            door = Door_FindByIndex(world, hub_startoutsidebonusdoor_area, -1, NULL);
        } else if (g_unk00ace83c != 0) {
            door = Door_FindByName(world, "door_from_cutscene");
        } else if (g_unk00acc650 != -1) {
            i32 area;
            i32 episode;
            if ((ADataList[g_unk00acc650].flags & 4) != 0 && (episode = (i8)ADataList[g_unk00acc650].episode_index) != -1) {
                area = FUN_0061fcd0(&EDataList[episode], 5, 5);
                if (area == -1) {
                    area = g_unk00acc650;
                }
            } else {
                area = g_unk00acc650;
            }
            door = Door_FindByIndex(world, area, -1, NULL);
        }
        if (door != NULL) {
            NuStrCpy(DoorExitName, (const char *)door);
        }
    }
    StartDoorPositions();
    Door_CutSpline = NULL;
    if (Door_ExitCameraSplineName[0] != '\0') {
        nugspline_s *camera = NuSplineFind(world->scn140, Door_ExitCameraSplineName);
        Door_CutSpline = camera;
        if (camera != NULL) {
            Door_CutCamPos0 = camera->pts[0];
            Door_CutCamPos1 = camera->pts[1];
        } else {
            Door_UseCutCam = 0;
        }
    }
    Door_ExitCameraSplineName[0] = '\0';
    for (index = 0; index < 8; ++index) {
        PLAYER_POSITION_SOCK position;
        ComplexSockPosition(world->sock_sys, PlayerStart[index].pos, -1, -1, (SOCKPOSITION *)&position);
        *(PLAYER_SOCK_START *)PlayerStart[index].pad_0x4 = position.start;
    }
    if (world->area != NULL && (world->area->flags & 0x40) != 0) {
        hub_from_superstory = -1;
        g_unk00936ca0 = -1;
        hub_from_arcade = -1;
        RenderHubFromCutscenePlayer = 0;
    }
}

extern i32 VehicleArea;

extern i32 GAMEDEMO;

struct RememberLevelData_s {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

struct RememberCharData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x48 - 8];
};

struct CHARACTERDATA_s {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
    u8 pad8[0xc - 8];
    char *file; // 0x0c
    u8 pad10[0x16 - 0x10];
    i16 icon_special; // 0x16
    u8 pad18[0x48 - 0x18];
};

extern "C" CHARACTERDATA_s *CDataList;

i32 Collection_Got(i32 id);

struct RememberGameCharData_s {
    u8 gap0[0xf8 - 0x0];
    u32 flags148;
    u8 padfc[0x1a0 - 0xfc];
    u8 b22b;
    u8 pad1dc[0x1cc - 0x1a1];
};

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
    u8 pad0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags13c; // 0xf0
    u8 padf4[0x1df - 0xf4];
    i8 weapon22b; // 0x1df
    u8 pad1e0[0x1f4 - 0x1e0];
} GCDATA;

extern GAMECHARACTERDATA_s *GCDataList;

// from lb1 gameapi/unk_005c1280.cpp
void RememberPlayerIDs(i32 a, i32 b, i32 c) {
    if (VehicleArea != 0 || GAMEDEMO != 0) {
        return;
    }
    if (a == 0) {
        u32 flags = ((RememberLevelData_s *)WORLD->current_level)->flags;
        if (!(flags & 2) || (flags & 0x4e0)) {
            return;
        }
    }
    i32 ids[2];
    ids[0] = b;
    ids[1] = c;
    for (i32 i = 0; i < 2; i++) {
        i32 id = ids[i];
        if (id != -1 && !(((RememberCharData_s *)CDataList)[id].model_flags & 0x2000) && id != PlayerID[i]) {
            i32 got = Collection_Got(id);
            if (got != 0 && got == 1) {
                if (((RememberGameCharData_s *)GCDataList)[id].b22b != 0 && id != PlayerID[(i - 1) & 1]) {
                    PlayerID[i] = id;
                }
            }
        }
    }
    if (b != c && b == PlayerID[1] && c == PlayerID[0]) {
        i32 tmp = PlayerID[0];
        PlayerID[0] = PlayerID[1];
        PlayerID[1] = tmp;
    }
}

// from lb1 gameapi/unk_005c1280.cpp
GameObject_s *Player_FindByID(i32 id) {
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *object = Player[i];
        if (object != 0 && (object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->type15b0 == id) {
            return object;
        }
    }
    return 0;
}

nuvec_s *Player_StartPos(GameObject_s *obj) {
    i32 index;
    if (obj->b24c >= 0 && obj->b24c < 8) {
        index = obj->b24c;
    } else {
        index = obj->b259;
    }
    index %= 8;
    return PlayerStart[index].pos != 0 ? PlayerStart[index].pos : PlayerStart[0].pos;
}

// from lb1 gameapi/unk_005c1280.cpp
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position) {
    nuvec_s total = {0.0f, 0.0f, 0.0f};
    f32 player_count = 0.0f;

    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && (Player[i]->flags1fc & 0x80)) {
            NuVecAdd(&total, &total, &Player[i]->position);
            player_count += 1.0f;
        }
    }

    if (player_count > 0.0f) {
        NuVecScale(position, &total, 1.0f / player_count);
        if (socket_position != 0) {
            ComplexSockPosition(WORLD->sock_sys, position, -1, -1, socket_position);
        }
        return 1;
    }

    if (socket_position != 0) {
        socket_position->sock_index = -1;
    }
    return 0;
}

struct Unk00a94740Entry {
    u8 pad0[0xc];
    i32 *abilities; // 0x0c
    u8 pad10[0x6c - 0x10];
};

struct Unk00a8f1ac {
    i32 count; // 0x00, AvailableToPlayer loop bound
    u8 pad4[0x18 - 4];
    Unk00a94740Entry *entries; // 0x18
    i16 *character_entry;      // 0x1c, -1 = none
};

extern "C" Unk00a8f1ac *apicharsys;

extern i16 g_unk00934b34;

extern "C" GameObject_s *player;

extern "C" GameObject_s *player2;

extern "C" void SetPlayer(void) {
    if (Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0) {
        player = Player[0];
        if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0) {
            player2 = Player[1];
            return;
        }
    } else if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0) {
        player = Player[1];
    } else {
        player = NULL;
        return;
    }
    player2 = NULL;
}

i32 CanPullLevers(i32 character_id) {
    u32 flags = CDataList[character_id].model_flags;
    if ((flags & 0x01000010) == 0x01000010) {
        return 0;
    }
    if (flags & 0x00040088) {
        return 1;
    }
    if (g_unk00934b34 != 0) {
        i16 entry = apicharsys->character_entry[character_id];
        if (entry != -1 && apicharsys->entries[entry].abilities[g_unk00934b34] != 0) {
            return 1;
        }
    }
    return 0;
}

void ReleaseBuildIt(GameObject_s *object, i32 a);

void FUN_0062dfd0(GameObject_s *object);

extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);

void FUN_005e64a0(GameObject_s *object);

void SuperCarry_Release(GameObject_s *object);

i32 FUN_0060c120(GameObject_s *object);

void ClearInnerFlag4(GameObject_s *object);

void Unk005d5fe0(GameObject_s *object);

// from lb1 gameapi/unk_005c1280.cpp
void Player_ClearContext(GameObject_s *object, i32 mode) {
    ReleaseBuildIt(object, 0);
    FUN_0062dfd0(object);
    if (Player_ClearContextFn != 0) {
        Player_ClearContextFn(object, mode);
    }
    FUN_005e64a0(object);
    SuperCarry_Release(object);
    FUN_0060c120(object);
    object->flags1310 &= ~0x3000;
    ClearInnerFlag4(object);
    Unk005d5fe0(object);
}

void ReleaseTakeOver(GameObject_s *object, i32 unk);

// from lb1 gameapi/unk_005c1280.cpp
void Player_ResetContexts(GameObject_s *object) {
    object->f9e8 = 0.0f;
    object->b9ec = -1;
    if (object->flags130c & 0x40000) {
        object->weapon_scale = 1.0f;
    } else {
        object->weapon_scale = 0.0f;
    }
    object->weapon_scale_rate = 5.0f;
    object->f11cc = 0.0f;
    object->weapon_scale_state = 0;
    object->f11d4 = 0.0f;
    object->b9db = -1;
    object->f11c4 = 0.0f;
    object->b9e0 = 0;
    object->b9df = 0;
    object->p112c->runtime_flags &= ~4;
    object->p112c->runtime_flags &= ~0x10;
    object->flags130c &= ~0x400;
    object->i11bc = 0;
    object->i11b0 = 0;
    i32 r = qrand();
    object->f1204 = 0.0f;
    object->f1208 = 0.0f;
    object->f11d0 = 0.0f;
    object->b132b = r / 0x8000;
    object->f1228 = 0.0f;
    object->f123c = 0.0f;
    object->s12fc = -1;
    object->s1300 = -1;
    object->s1302 = -1;
    object->s9d2 = 0;
    object->b9d8 = 0;
    object->b131c = 0;
    if (object->b9db == g_unk00933c3c) {
        ReleaseTakeOver(object, 1);
    }
    object->f1250 = 0.0f;
    object->f1264 = 0.0f;
    object->f1270 = 0.0f;
    object->f1274 = 0.0f;
}

struct Flags1fc {
    u32 pad : 7;
    u32 active : 1;
};

struct SetControlObject {
    u8 pad0[0x1fc];
    Flags1fc flags; // 0x1fc
};

extern "C" void (*SetPlayerControlFn)(GameObject_s *object);

// from lb1 gameapi/unk_005c1260.cpp
void SetPlayerControl(GameObject_s *object, i32 on) {
    ((SetControlObject *)object)->flags.active = on;
    if (SetPlayerControlFn != 0) {
        SetPlayerControlFn(object);
    }
}

extern GameObject_s *Obj;

extern i32 HIGHGAMEOBJECT;

extern CHARCONTEXTINFO_s *CInfo;

i32 NuAtan2D(f32 dx, f32 dy);

f32 SeekValF(f32 current, f32 target, f32 rate);

// from lb1 gameapi/unk_005c1260.cpp
void PushAway(nuvec_s *position, f32 radius, nuvec_s *minimum, nuvec_s *maximum, GameObject_s *object, GameObject_s *excluded,
              f32 speed_multiplier, u32 flags) {
    i32 count;
    nuvec_s bounds_min;
    nuvec_s bounds_max;
    nuvec_s target;
    if (object == NULL) {
        object = Obj;
        count = HIGHGAMEOBJECT;
    } else {
        count = 1;
    }
    if (minimum == NULL || maximum == NULL) {
        bounds_min.x = position->x - radius;
        bounds_min.y = position->y - radius;
        bounds_min.z = position->z - radius;
        bounds_max.x = position->x + radius;
        bounds_max.y = position->y + radius;
        bounds_max.z = position->z + radius;
        minimum = &bounds_min;
        maximum = &bounds_max;
    }
    for (i32 i = 0; i < count; ++i, ++object) {
        if (object == excluded) {
            continue;
        }
        u32 state = object->flags1fc;
        if (!(state & 1) || !(state & 0x1000) || object->b257 != 0 || (object->flags130c & 0x20) != 0) {
            continue;
        }
        if (flags & 4) {
            if (!(state & 0x80)) {
                continue;
            }
        } else if (flags & 8) {
            if (state & 0x80) {
                continue;
            }
        }
        if (flags & 0x10) {
            if (object->b24c == -1) {
                continue;
            }
        } else if (flags & 0x20) {
            if (object->b24c != -1) {
                continue;
            }
        }
        if ((flags & 2) && object->b24d == 0) {
            continue;
        }
        if (CInfo[object->b9db].flags & 0x40000000) {
            continue;
        }
        if (object->p54->p24->flags13c & 0x8000) {
            continue;
        }
        if (minimum->x > object->collision_max.x || maximum->x < object->collision_min.x || minimum->z > object->collision_max.z ||
            maximum->z < object->collision_min.z) {
            continue;
        }
        if ((flags & 1) && (minimum->y > object->collision_max.y || maximum->y < object->collision_min.y)) {
            continue;
        }
        f32 combined_radius = object->radius + radius;
        f32 dx = object->position.x - position->x;
        f32 dz = object->position.z - position->z;
        combined_radius *= combined_radius;
        if (dx * dx + dz * dz < combined_radius) {
            u16 angle;
            if (dx == 0.0f && dz == 0.0f) {
                angle = qrand();
            } else {
                angle = NuAtan2D(dx, dz);
            }
            f32 speed = object->p54->p24->run_speed * speed_multiplier;
            if (speed < 1.0f) {
                speed = 1.0f;
            } else if (speed > 3.0f) {
                speed = 3.0f;
            }
            target.x = speed * NuSinApprox(angle);
            target.z = speed * NuCosApprox(angle);
            object->velocity.x = SeekValF(object->velocity.x, target.x, 10.0f);
            object->velocity.z = SeekValF(object->velocity.z, target.z, 10.0f);
        }
    }
}

struct GAMECAMERA_s {
    u8 pad0[0x1bc - 0x0];
    f32 blend_time;
    f32 blend_duration;
    u8 pad1c4[0x1fc - 0x1c4];
    u16 input_yaw; // 0x1fc
};
struct GAMECHARACTERDATA_s;

struct GAMEMESSAGE_s {
    u8 pad000[0x101];
    i8 player; // 0x101, 0/1 = that player's pad, else all players
};
struct VuVec;

extern CHARCONTEXTINFO *CInfo;

extern i32 (*LastSafePosExtraFn)(GameObject_s *object);

u8 g_unk00933dc4 = 4;
extern "C" f32 TOGGLEHOLDTIME = 1.0f;
extern "C" GameObject_s *player = 0;
extern "C" i32 RotDiff(u16 current, u16 target);

extern "C" GAMECAMERA_s *GameCam;

i32 MovingBackwards(GameObject_s *object) {
    Unk_GameObject112c *pad = object->p112c;
    i32 difference;
    if (pad->operator_data != 0 && pad->input_magnitude != 0.0f) {
        difference = RotDiff(object->p112c->input_angle + GameCam->input_yaw, object->u246);
        if (difference < -0x4000 || difference > 0x4000) {
            return 1;
        }
    }
    return 0;
}

extern "C" u8 FindNearestPlayerToVec(nuvec_s *position, GameObject_s **nearest_player, f32 *distance_squared, u8 require_character_flags,
                                     u32 character_flags) {
    i32 index;
    *nearest_player = NULL;
    *distance_squared = 0.0f;
    for (index = 0; index < 8; ++index) {
        GameObject_s *candidate = Player[index];
        if (candidate != NULL && (candidate->b1fc & 0x80) != 0) {
            f32 candidate_distance = NuVecDistSqr(&candidate->position, position, NULL);
            if (candidate_distance < *distance_squared || *nearest_player == NULL) {
                if (require_character_flags == 0 || (Player[index]->p54->p24->flags13c & character_flags) != 0) {
                    *distance_squared = candidate_distance;
                    *nearest_player = Player[index];
                }
            }
        }
    }
    if (*nearest_player != NULL) {
        return 1;
    }
    return 0;
}

extern "C" u8 FindFurthestPlayerFromVec(nuvec_s *position, GameObject_s **furthest_player, f32 *distance_squared,
                                        u8 require_character_flags, u32 character_flags) {
    i32 index;
    // Bug in the original: clears the parameter, not *furthest_player, so the loop dereferences NULL.
    furthest_player = NULL;
    *distance_squared = 0.0f;
    for (index = 0; index < 8; ++index) {
        GameObject_s *candidate = Player[index];
        if (candidate != NULL && (candidate->b1fc & 0x80) != 0) {
            f32 candidate_distance = NuVecDistSqr(&candidate->position, position, NULL);
            if (candidate_distance > *distance_squared || *furthest_player == NULL) {
                if (require_character_flags == 0 || (Player[index]->p54->p24->flags13c & character_flags) != 0) {
                    *distance_squared = candidate_distance;
                    *furthest_player = Player[index];
                }
            }
        }
    }
    if (*furthest_player != NULL) {
        return 1;
    }
    return 0;
}
