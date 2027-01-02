// legogame/unk_00434a90.cpp: ported from lb1.

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char *g_unk0090ca28[400] = {
    "BULLET_SPARK",   "SABRE_RED",     "SABER_GREEN",   "SABER_BLUE",     "SABER_PURPLE",  "EXPLD_1A",      "JS_THRUST",     "S1_THRUST",
    "COIN_BLUE",      "COIN_GOLD",     "COIN_SILVER",   "R2D2THRUSTER",   "R2Q5THRUSTER",  "SPLASH",        "RIPPLE",        "HEART",
    "HEART_BIG",      "EXPLOSION",     "MINI_01",       "MINI_02",        "MINI_03",       "TER_SPARK",     "TER_SPARK2",    "EXPOL_02",
    "SPEEDERDUST",    "POD_DUST",      "CAVE_DUST",     "JANGOTHRUSTER",  "EXPLO_DROID",   "EXPLO_NAB",     "NAB_SMOKE",     "NAB_BOOST",
    "MIKESMOKE",      "EXPLO_05",      "EXPLO_06",      "EXPLO_07",       "EXPLO_11",      "MIKESTALL",     "TRAINING_01",   "TAG_BLUE",
    "TAG_GREEN",      "ZIP_TARGET",    "DOOKU_BALL",    "WALKER_01",      "WALKER_02",     "ENG_BLOW",      "DogImpact",     "DogEngine",
    "DogSmoke",       "DogTrail",      "YODA_HOVER_01", "K_Bolt",         "DUK_P2",        "PodHaze",       "PodDust10",     "rock_pop1",
    "BlueTrail",      "PurpleTrail",   "LavaDie",       "ComboRed",       "ComboGreen",    "ComboBlue",     "ComboPurple",   "REPAIR",
    "SABER_RED1",     "SABER_GREEN1",  "SABER_BLUE1",   "SABER_PURPLE1",  "XWING_1",       "MOUSE_POP",     "PHOTON",        "PHOTON_EXPLO",
    "PHOTON_EXPLO_S", "EXPLO_ORAN_1B", "EXPLO_ORAN_1D", "EXPLO_ORAN_2A",  "EXPLO_ORAN_2B", "EXPLO_ORAN_2C", "BUILD_IT1",     "BUILD_IT2",
    "BUILD_IT3",      "BUILD_IT4",     "BUILD_IT5",     "BUILD_IT6",      "BUILD_IT7",     "DRAG_POP_1",    "DRAG_POP_2",    "DRAG_POP_4",
    "GenoGun",        "SNOW_SPEEDER1", "LEVER_SPARK",   "ZAPPER_1",       "V_BOLT_RED",    "V_BOLT_GREEN",  "CHAR_SMOKE1",   "CHAR_SMOKE2",
    "POWER_P_1",      "POWER_P_2",     "POWER_P_3",     "TIE_HIT1",       "BRICK_01",      "BRICK_02",      "BRICK_03",      "BUMP_01",
    "BUMP_02",        "LAND_S_DUST1",  "LAND_S_DUST2",  "LAND_S_THRUST",  "LAND_S_HAZE",   "EXPLO_06",      "EXPLO_06b",     "BUMP_03",
    "FORCE_BLUE",     "FORCE_RED",     "SCAN3",         "REPULSOR",       "WEE_POP",       "EXIT_FIRE_1",   "EXIT_FIRE_2",   "EWOK_POP1",
    "EXPLO_02",       "ATAT_POP_1",    "ATAT_POP_2",    "ATAT_POP_3",     "FIRE_1",        "RAIN_1",        "CHAR_BUBBLE",   "CHAR_GHOST",
    "DEATH_1",        "DEATH_2",       "BOULDER_2",     "DISH_1",         "DISH_2",        "SNOW_POP_1",    "SNOW_POP_2",    "TREE_POP_1",
    "TREE_POP_4",     "SPEEDER_HIT",   "FALCONGLOW",    "FALCONTHRUSTER", "SPEED_SPARK",   "PUNCH_1",       "PUNCH_2",       "GUNSHIP_01",
    "GUNSHIP_02",     "SandBlast",     "BULLET1",       "BULLET2",        "BULLET_HIT",    "POD_SPARK",     "BLACKSLEEP1",   "BLACKSLEEP2",
    "BLACKSLEEP3",    "BLACKSLEEP4",   "TRANS_IMP",     "FREEZE_1",       "Freeze_2",      "Freeze_3",      "Grow_1",        "Grow_2",
    "Grow_3",         "EXPLO_ICE_1A",  "EXPLO_ICE_1B",  "SONAR_1",        "TORCH_1",       "TORCH_2",       "TORCH_3",       "DIG1",
    "DIG2",           "MECH1",         "MECH2",         "JOKER_PAN1",     "BAT_TARG",      "ROBIN_TARG",    "EXPLO_ORAN_2C", "SNOW",
    "VEHICLE_DUST",   "VEHICLE_MUD",   "BOAT_HIT1",     "BOAT_HIT2",      "BOAT_HIT3",     "BOAT_HIT4",     "BOAT_WAKE",     "BOMB",
    "PISTOL_F",       "EXPLO_ORAN_1C", "DIG_IN",        "CHROME1"};
char *g_unk0090d068[64] = {"TRAINING_P", "PART_MOUSE", "PART_BLACK_3", "DRAG_PART_1", "SMALL_PART_2", "RAT_PART", "BOULDER_PART",
                           "POPCORN",    "PART_THROW", "ENG_POP",      "DOOKU_PART",  "MAUL_P_1",     "MAUL_P_2", "MAUL_P_3",
                           "SPEAR_HIT",  "RED_BRICK",  "POD_ROCK",     "BROWN_2",     "DIG_OUT"};
f32 g_unk0090991c = 32768.0f;
extern "C" {
    i32 StartupGameFlag0 = 1;
}
i32 g_unk00909928 = 1;
f32 g_unk0090992c = 0.01f;
f32 g_unk00909930 = -0.025f;
i32 g_unk00909934 = -1;
i32 g_unk00909938[3] = {16777215, 65535, 255};
u8 g_unk00909944[5][4] = {{0}, {1}, {1, 1}, {1, 1, 1}, {1, 1, 1, 1}};
u8 (*g_unk00909958)[4] = g_unk00909944;
char *g_unk0090995c[5] = {"\xc2\xab", "\xc2\xa3", "<", ">", "\xc2\xa4"};

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockrot_s { // size 0x4
    u16 x;                 // 0x0
    u16 y;                 // 0x2
} SOCKROT;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockposition_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20

    union { // size 0x4
        SOCKROT midpoint_rotation;

        struct {                // size 0x4
            u16 midpoint_pitch; // 0x24
            u16 heading;        // 0x26
        };
    }; // 0x24

    i16 next_segment;        // 0x28
    i8 candidate_count;      // 0x2a
    u8 flags;                // 0x2b
    f32 distance;            // 0x2c
    f32 normalized_distance; // 0x30
    u32 candidate_mask;      // 0x34
} SOCKPOSITION;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct gamecamera_s { // size 0x230

    union { // size 0x38
        SOCKPOSITION sock_position;

        struct {           // size 0x2
            u8 unknown_00; // 0x000
            u8 sock;       // 0x001
        };
    }; // 0x000

    NUMTX mtx;                        // 0x038
    NUMTX target_mtx;                 // 0x078
    NUMTX render_mtx;                 // 0x0b8
    NUVEC shaken_right;               // 0x0f8
    NUVEC shaken_up;                  // 0x104
    NUVEC dir;                        // 0x110
    NUVEC position;                   // 0x11c
    NUVEC target;                     // 0x128
    NUVEC blend_start_position;       // 0x134
    NUVEC desired_position;           // 0x140
    NUVEC blend_end_position;         // 0x14c
    NUVEC blend_destination_position; // 0x158
    NUVEC blend_start_target;         // 0x164
    u8 unknown_170[0xc];              // 0x170
    NUVEC blend_end_target;           // 0x17c
    NUVEC blend_destination_target;   // 0x188
    NUVEC shake_offset;               // 0x194
    NUVEC shake_direction;            // 0x1a0
    NUVEC shake_target;               // 0x1ac
    i32 seek_override;                // 0x1b8
    f32 blend_time;                   // 0x1bc
    f32 blend_duration;               // 0x1c0
    f32 blend_curve;                  // 0x1c4
    f32 judder_time;                  // 0x1c8
    f32 judder_duration;              // 0x1cc
    f32 shake_amplitude;              // 0x1d0
    f32 shake_intensity;              // 0x1d4
    f32 shake_decay;                  // 0x1d8
    f32 shake_freq;                   // 0x1dc
    f32 position_seek;                // 0x1e0
    f32 angle_seek;                   // 0x1e4
    f32 pullback_target;              // 0x1e8
    f32 pullback;                     // 0x1ec
    f32 lateral_target;               // 0x1f0
    f32 lateral;                      // 0x1f4
    i32 pitch;                        // 0x1f8

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    i32 roll;                  // 0x200
    f32 look_pitch_target;     // 0x204
    f32 look_yaw_target;       // 0x208
    f32 look_pitch;            // 0x20c
    f32 look_yaw;              // 0x210
    f32 adjusted_pitch_offset; // 0x214
    f32 adjusted_yaw_offset;   // 0x218
    u16 blend_start_pitch;     // 0x21c
    u16 desired_pitch;         // 0x21e
    u16 blend_start_yaw;       // 0x220
    u16 desired_yaw;           // 0x222
    u16 blend_start_roll;      // 0x224
    u16 desired_roll;          // 0x226
    u8 judder_reverse;         // 0x228
    u8 judder_axis;            // 0x229
    u8 reset_blend;            // 0x22a
    u8 blend_mode;             // 0x22b
    i8 mode;                   // 0x22c
    i8 previous_mode;          // 0x22d
    u8 previous_camera_mode;   // 0x22e
} GAMECAMERA;

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);
extern "C" GAMECAMERA *GameCam;

#include <stddef.h>
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gamemsg_unk.h"

struct LEVELDATA_s;
struct AREADATA_s;

struct World_00431910 {
    u8 pad0[0x12c];
    LEVELDATA_s *level; // 0x12c
    AREADATA_s *area;   // 0x130
    u8 pad134[0x138 - 0x134];
    struct APIDEBRISSYS_s *debris_sys;       // 0x138
    struct partdebrissys_s *part_debris_sys; // 0x13c
};

struct BlowupType_00432000 {
    u8 pad0[0x30];
    i32 special; // 0x30
};

struct Blowup_00432000 {
    u8 pad0[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0xb0 - 0x3c];
    BlowupType_00432000 *type; // 0xb0
};

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {           // size 0xc
    f32 superstory_time_limit;   // 0x0
    i32 superstory_score_target; // 0x4

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u8 superstory_complete; // 0x8
            u8 reserved_0x9[3];     // 0x9
        };
    }; // 0x8
};

extern "C" void ReCalculateCompletionPoints(void);
extern struct EPISODESAVE_s *EpisodeSave;

struct GameObject_s;
extern "C" GameObject_s *Player[8];
void NewBuzz(nupad_s *pad, f32 duration, i32 a);
extern "C" void NewRumble(struct nupad_s *pad, float strength, i32);

// from lb1 legogame/unk_00431950.cpp
void Game_KillPart(char *obj, i32 mode) {
    if (mode == 1) {
        u8 flags = obj[0x216];
        if (flags != 0xff) {
            if (flags & 1) {
                if ((char *)Player[0] != 0) {
                    NewBuzz((nupad_s *)(**(void ***)((char *)Player[0] + 0x1114)), 0.2f, 0);
                    NewRumble((nupad_s *)(**(void ***)((char *)Player[0] + 0x1114)), 0.8f, 0);
                }
            }
            if (obj[0x216] & 2) {
                if ((char *)Player[1] != 0) {
                    NewBuzz((nupad_s *)(**(void ***)((char *)Player[1] + 0x1114)), 0.2f, 0);
                    NewRumble((nupad_s *)(**(void ***)((char *)Player[1] + 0x1114)), 0.8f, 0);
                }
            }
        }
    }
}

struct PART_s;

struct Part_00431910 {
    u8 pad0[0x30];
    nuvec_s position; // 0x30
};

extern LEVELDATA_s *g_unk009c3b30;
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern "C" i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void AddPartDebris(struct partdebrissys_s *system, i32 type, nuvec_s *position);
extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 a, i32 b);
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, nuvec_s *position);
extern "C" void GameCam_NewShake(GAMECAMERA *camera, f32 a, f32 b, f32 c);
extern "C" GAMECAMERA *GameCam;

// from lb1 batman/unk_00431950.cpp
void PartKill_ForceThrow(PART_s *part_, i32 reason) {
    Part_00431910 *part = (Part_00431910 *)part_;
    if (((World_00431910 *)WorldInfo_CurrentlyActive())->level == g_unk009c3b30) {
        AddGameDebris(((World_00431910 *)WORLD)->debris_sys, 0x78, &part->position);
        AddPartDebris(((World_00431910 *)WORLD)->part_debris_sys, 8, &part->position);
    }
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
    f32 amount = qrand() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, amount, 2, 0);
    GameCam_NewShake(GameCam, 0.6f, 0.6f, 1.0f);
    GameAudio_PlaySfx(0x70, &part->position, 0, 0);
}

struct AreaSave_00431a20 { // size 0x10
    u8 done[2];
    u8 open;             // 0x02
    u8 area_complete;    // 0x03
    u8 minikit_order;    // 0x04
    u8 minikit_count;    // 0x05
    u8 minikit_complete; // 0x06
    u8 flags;            // 0x07
    u8 pad8[0xc - 0x8];
    f32 challenge_trial_time; // 0x0c
};

struct AreaData_00431a20 { // size 0xac
    u8 pad0[0x88];
    u16 challenge_trial_time; // 0x88
    u8 pad8a[0xac - 0x8a];
};

struct LevelData_00431a20 {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

extern AreaSave_00431a20 g_unk009aceb4[];
extern u8 g_unk009a568b;
struct AREADATA_s;
extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
void Unk_00494cb0(WORLDINFO_s *world);

// from lb1 batman/unk_00431950.cpp
void Areas_OpenAll(i32 flag) {
    i32 i;
    for (i = 0; i < AREACOUNT; i++) {
        g_unk009aceb4[i].open = 1;
        g_unk009aceb4[i].area_complete = 1;
        u16 time = ((AreaData_00431a20 *)ADataList)[i].challenge_trial_time;
        if (time > 0) {
            g_unk009aceb4[i].challenge_trial_time = (f32)((f64)time - 0.5);
        }
        if (flag != 0) {
            g_unk009aceb4[i].flags |= 2;
        }
    }
    g_unk009a568b = 1;
    if (WORLD != NULL && ((World_00431910 *)WORLD)->level != NULL &&
        (((LevelData_00431a20 *)((World_00431910 *)WORLD)->level)->flags & 0x1000000) != 0) {
        Unk_00494cb0(WORLD);
    }
    ReCalculateCompletionPoints();
}

// from saga-pc legogame/game.cpp
void Episodes_CompleteAllSuperStories(void) {
    i32 i;

    if (EpisodeSave != NULL) {
        for (i = 0; i < EPISODECOUNT; i++) {
            EpisodeSave[i].superstory_complete = 1;
            if (EpisodeSave[i].superstory_score_target == 0) {
                EpisodeSave[i].superstory_score_target = 1234560;
            }
            if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
                EpisodeSave[i].superstory_time_limit = 3598.76f;
            }
        }
        ReCalculateCompletionPoints();
    }
}

u16 GetGenericGoon(i32 second, i32 random);
struct Unk009cac90Area;
extern Unk009cac90Area *g_unk009c3c08;
extern i16 id_PENGUIN_BOMB;
float NuFloatRand(struct NURAND *rand);
struct NURAND_s;
extern NURAND_s GAMERAND;
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
i32 ReleaseHearts(void);

struct BLOWUPOBJ_s {
    u8 pad0[0x54 - 0x0];

    struct {
        char pad0[0x3c];
        f32 model_scale;
    } *character_data;

    u8 pad58[0xa8 - 0x58];
    f32 origin_scale;
    u8 padac[0x1490 - 0xac];
    f32 collision_scale;
    u8 pad1494[0x14c4 - 0x1494];
    f32 collision_scale_override;
};
struct DynGroup;
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, struct AIPATHINFO_s *path_info_,
                                 struct DynGroup *group, i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset,
                                 i32 spline_mode, i32 creature_set, struct PLAYERITEMTYPE_s *item);

// from lb1 legogame/unk_00431950.cpp
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup) {
    i32 coins;
    nuvec_s direction;
    char script[32] = "GoonBox";
    i32 model = ((i16(*)(i32))GetGenericGoon)(0);
    f32 choice;
    i32 i;
    i32 count;
    if (*(i32 *)((char *)WORLD + 0x130) == (i32)g_unk009c3c08) {
        NuStrCpy(script, "PenguinBox");
        model = id_PENGUIN_BOMB;
    }
    choice = qrand() * (1.0f / 65535.0f) * 100.0f;
    if (choice < 50.0f) {
        coins = ((i32)(NuFloatRand((struct NURAND *)&GAMERAND) * 1000.0f) / 100) * 100;
        if (coins < 100) {
            coins = 100;
        }
        direction = v010;
        NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
        NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
        AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction, 0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
        return;
    }
    choice -= 50.0f;
    if (choice < 50.0f) {
        count = 1 - (i32)(NuFloatRand((struct NURAND *)&GAMERAND) * -3.0f);
        for (i = 0; i < count; ++i) {
            u16 angle = (u16)(NuFloatRand((struct NURAND *)&GAMERAND) * 65536.0f);
            BLOWUPOBJ_s *object =
                (BLOWUPOBJ_s *)AddDynamicCreature(model, &blowup->mid_position, angle, script, NULL, NULL, 1, NULL, NULL, 0, -1, NULL);
            if (object != NULL) {
                object->collision_scale_override = 0.0f;
                object->collision_scale = 0.0f;
                object->origin_scale = 0.0f * object->character_data->model_scale;
            } else {
                coins = ((i32)(NuFloatRand((struct NURAND *)&GAMERAND) * 1000.0f) / 100) * 100;
                if (coins < 100) {
                    coins = 100;
                }
                direction = v010;
                NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
                NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
                AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction, 0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
            }
        }
        return;
    }
    choice -= 50.0f;
    if (choice < 0.0f) {
        return;
    }
    coins = ((i32)(NuFloatRand((struct NURAND *)&GAMERAND) * 1000.0f) / 100) * 100;
    if (coins < 100) {
        coins = 100;
    }
    direction = v010;
    NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
    NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
    AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction, 0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
}

extern i32 g_unklb1x009c5a64;
struct SplashWorldView;

struct GameObject_s;

void FUN_00431fc0() {
    g_unklb1x009c5a64 = 0;
}

i32 Unk_00431fd0(void) {
    return 0;
}

i32 Unk_00431fe0(void) {
    return 0;
}

i32 Unk_00431ff0(void) {
    return 0;
}

extern "C" char *NuSpecialGetName(nuhspecial_s *special);
extern "C" i32 netclient;
extern AREADATA_s *g_unk009c3bac;
extern u8 aicreature_sets_alive[];
extern i16 g_unk00908a14;

struct AreaFlags_00432180 {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

extern AREADATA_s *g_unk009c3c60;
extern AREADATA_s *g_unk009c3c64;

// from lb1 batman/unk_00431950.cpp
void FUN_00432180(Blowup_00432000 *blowup) {
    char *name;
    if (blowup != NULL && blowup->type != NULL) {
        if (((World_00431910 *)WORLD)->area != NULL && netclient == 0) {
            if (((World_00431910 *)WORLD)->area == g_unk009c3c64 ||
                (((AreaFlags_00432180 *)((World_00431910 *)WORLD)->area)->flags & 0x40) != 0) {
                name = NuSpecialGetName((nuhspecial_s *)&blowup->type->special);
                if (name != NULL && NuStrIStr(name, "bin_lid") == NULL) {
                    NuStrIStr(name, "bin");
                }
            } else if (((World_00431910 *)WORLD)->area == g_unk009c3c60) {
                NuSpecialGetName((nuhspecial_s *)&blowup->type->special);
            } else if (((World_00431910 *)WORLD)->area == g_unk009c3bac && aicreature_sets_alive[15] < 5) {
                name = NuSpecialGetName((nuhspecial_s *)&blowup->type->special);
                if (name != NULL && (NuStrIStr(name, "bush") != NULL || NuStrIStr(name, "web") != NULL)) {
                    AddDynamicCreature(g_unk00908a14, &blowup->position, 0, "blowup_spider", NULL, NULL, 1, NULL, NULL, 0, 0x10, NULL);
                }
            }
        }
    }
}

extern AREADATA_s *g_unk009c3bac;
extern LEVELDATA_s *g_unk009c38c4;
extern "C" i32 netclient;
extern u8 aicreature_sets_alive[];
extern i16 g_unk00908a14;

extern "C" char *NuSpecialGetName(nuhspecial_s *special);

// from lb1 batman/unk_00431950.cpp
void FUN_00432000(Blowup_00432000 *blowup) {
    char *name;
    if (blowup != NULL && blowup->type != NULL) {
        if (((World_00431910 *)WORLD)->area != NULL && netclient == 0) {
            if (g_unk009c3bac != NULL && ((World_00431910 *)WORLD)->area == g_unk009c3bac) {
                if (aicreature_sets_alive[15] < 5) {
                    name = NuSpecialGetName((nuhspecial_s *)&blowup->type->special);
                    if (name != NULL && (NuStrIStr(name, "bush") != NULL || NuStrIStr(name, "web") != NULL)) {
                        AddDynamicCreature(g_unk00908a14, &blowup->position, 0, "spider", NULL, NULL, 1, NULL, NULL, 0, 0x10, NULL);
                    }
                }
            } else if (((World_00431910 *)WORLD)->level == g_unk009c38c4 && aicreature_sets_alive[15] < 5) {
                name = NuSpecialGetName((nuhspecial_s *)&blowup->type->special);
                if (name != NULL && NuStrIStr(name, "_plant4_") != NULL) {
                    AddDynamicCreature(g_unk00908a14, &blowup->position, 0, "spider", NULL, NULL, 1, NULL, NULL, 0, 0x10, NULL);
                }
            }
        }
    }
}

// from lb1 legogame/unk_00431950.cpp
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
    if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
        obstacle->sfx[0] = (i16)GetSfxId("SwPPad");
    }
}
struct nuvec_s;

// from saga-pc legogame/game.cpp
void SpeedBlur_Update(void) {
    static NUMTX cameraMtxs[2];
    static i32 lastCameraMtx = -1;
    if (lastCameraMtx < 0) {
        cameraMtxs[0] = cameraMtxs[1] = GameCam->render_mtx;
        lastCameraMtx = 0;
    }
    NuLightSpeedBlurOldCameraPos(&cameraMtxs[lastCameraMtx]);
    lastCameraMtx = 1 - lastCameraMtx;
    cameraMtxs[lastCameraMtx] = GameCam->render_mtx;
}

void Unk00432480(void) {
}

extern i32 g_unk00936660;

i32 Unk_00432490(void) {
    return g_unk00936660;
}

struct AreaView004324a0 {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct WorldView004324a0 {
    u8 pad0[0x130];
    AreaView004324a0 *area; // 0x130
    u8 pad134[0x13c - 0x134];
    PARTDEBRISSYS *part_debris_sys; // 0x13c
};
struct HubSpecialView;
extern HubSpecialView *g_unk009c3098[12];
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration, i32 message_id, u8 red, u8 green, u8 blue);
extern char **TTab;
extern i16 g_unk009c5998;
void FUN_0042fab0();
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position);

struct BuildItView004324a0 {
    u8 pad0[0x34];
    NUVEC position; // 0x34
};

extern u8 g_unk009ad3c8;

// from lb1 legogame/unk_00431950.cpp
// Hub build-it finish callback (saga-pc GizBuildIt_FinishFn_Game).
void FUN_004324a0(void *buildit) {
    if (((WorldView004324a0 *)WORLD)->area != NULL && (((WorldView004324a0 *)WORLD)->area->flags & 0x40) != 0 &&
        buildit == g_unk009c3098[0] && (g_unk009ad3c8 & 0x80) == 0) {
        AddFancyMessageRGB(TTab[g_unk009c5998], 0.0f, 0.0f, 0.6f, 1.25f, 1, 255, 0, 0);
        FUN_0042fab0();
        ReCalculateCompletionPoints();
        AddPartDebris(((WorldView004324a0 *)WORLD)->part_debris_sys, 0xf, &((BuildItView004324a0 *)g_unk009c3098[0])->position);
    }
}

struct AreaViewlb1x004374e0 {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct WorldViewlb1x004374e0 {
    u8 pad0[0x130];
    AreaViewlb1x004374e0 *area; // 0x130
    u8 pad134[0x13c - 0x134];
    PARTDEBRISSYS *part_debris_sys; // 0x13c
};

struct BuildItViewlb1x004374e0 {
    u8 pad0[0x34];
    NUVEC position; // 0x34
};

void FUN_005f4a20();

void FUN_00432570() {
    if (g_unk00936660 != 0) {
        FUN_005f4a20();
    }
}

extern i32 g_unk00ab08d0;
extern i32 g_unk00ab08d8;
extern i32 g_unk00ab08dc;
extern i32 g_unk00ab08e0;
extern i32 g_unk00ab08e8;
extern i32 g_unk00ab08ec;
extern i32 g_unk00ab08f0;
extern i32 g_unk00ab08f4;
extern i32 g_unk00ab08f8;
extern i32 g_unk00ab08fc;
extern i32 g_unk00ab0900;

struct Unk004e59a0Ent {
    i16 id;
    u8 b2;
    i8 b3;
    void *area;
    u32 f8;
};

void Unk_004e59a0(struct Unk004e59a0Ent *e);
extern Unk004e59a0Ent g_unk00937928[55];
extern i32 COMPLETIONPOINTS;
extern i32 g_unk00ab08d4;
extern i32 CompletionPointInfo[7];
extern i32 EpisodeGoldBrickForSuperStory;
extern i32 GOLDBRICKPOINTS;
extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out);
extern i32 EpisodeGoldBrickForSuperBonus;
extern i32 g_unk00ab0928;
extern i32 g_unk00ab0910;
extern i32 g_unk00ab0914;
extern i32 g_unk00ab0918;
extern i32 g_unk00ab090c;
extern i32 g_unk00ab08e4;
extern i32 g_unk00ab0924;

// only the fields this file uses
struct LEVELDATA {
    u8 pad0[0x60 - 0x0];
    i16 title_text_id; // 0x60
    u8 pad62[0x64 - 0x62];
    u32 flags; // 0x64
    u8 pad68[0xaa - 0x68];
    i8 episode;    // 0xaa
    i8 area_index; // 0xab
    u8 padac[0xd8 - 0xac];
    u8 area_level_index; // 0xd8
    u8 padd9[0xdd - 0xd9];
    u8 reflection_range; // 0xdd
    u8 raycast_step;     // 0xde
    u8 paddf[0x148 - 0xdf];
};

extern LEVELDATA_s *LDataList;
extern i32 LEVELCOUNT;
extern i16 tUNKNOWN;
void Unk_SetPair_0060d0f0(i32 a, i32 b);

// A script keyword and the parser it runs.
typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

extern nufpcomjmp_s g_unk0093faa8[56];
extern char g_unk009ca9a0[];
void FUN_005fc400(VARIPTR *cursor, VARIPTR end);
extern variptr_u permbuffer_ptr;
extern variptr_u permbuffer_end;
void Unk_InitItemTable(char *items, i32 count);

// An entry of the table Unk_InitItemTable works on.
struct Unk00937608Item {
    char *name;
    char *name2;
    char *model;
    char *kind;
    i16 *text_id;
    i32 i14;
    i8 c18[2];
    i16 s1a;
    u32 colour1[4];
    u32 u2c;
    u32 colour2[4];
    i32 i40;
    i32 i44;
    i16 id1;
    i16 id2;
    u8 index;
};

extern Unk00937608Item g_unk00937608[10];
extern i16 id_GLIDEPACK;
extern i32 g_unk00966470;
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end);
extern i32 g_unk00ad0bf8;
extern i16 **g_unk00acb6d0;
extern i16 *g_unk00937bbc[8];
extern i16 **g_unk00acb6d4;
extern i16 *g_unk009c5a18[1];
extern i32 g_unk00a97d28;
extern i32 g_unk00965840;
extern i32 g_unk0096583c;
struct Unk5a1770Pl;
extern i32 (*g_unk00a96094)(struct Unk5a1770Pl *);

struct Unk434040Obj {
    u8 gap0[0x9c3 - 0x0];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 id;
};

i32 Unk_00434040(struct Unk434040Obj *obj);
extern i32 g_unk00a9475c;
void SurfaceMaskOn(u32 *surface_mask);
extern u32 g_unk009623b4;
void FUN_005f8b20(int *p);
extern u32 g_unk00aca1f0;
extern u32 g_unk00aca1f4;
extern u32 g_unk00aca1f8;
extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
extern i32 (*g_unk00a95d90)(i32 a);
i32 Unk_00432e50(void);
extern f32 g_unk00ac74f8;
struct AiAlertObj;
extern i32 (*g_unk009c5ff0)(struct AiAlertObj *);
i32 Unk_005d7750(GameObject_s *);
extern i32 g_unk00961228;
extern f32 PUNCHGAP;
extern i32 g_unk00960da4;
extern i32 g_unk00962178;
extern f32 g_unk00965608;
struct Unk63e9b0Obj;
extern i32 (*g_unk00ad0bc0)(struct Unk63e9b0Obj *);
struct JObj;
i32 FUN_004b8610(JObj *);
extern ADDGAMEMSG AddGameMsg_Default;

struct Unk00432860Obj {
    char pad0[0x7c];
    f32 pos[3];
    char pad88[0x94 - 0x88];
    f32 f94;
    f32 f98;
    f32 f9c;
    char pada0[0xdc - 0xa0];
    u32 cdc;
    char pade0[0xfd - 0xe0];
    u8 bfd;
    char padfe[0x102 - 0xfe];
    u8 b102;
};

void FUN_00432860(struct Unk00432860Obj *obj);
extern void *g_unk00abe178;
void CreditsGetUnk004ab9e0(char *, i32 *);
extern void *g_unk00abe17c;
void FUN_004aba20(WORLDINFO_s *);
extern TERRSURFACE_s SurfaceTypes[32];
extern i32 g_unk00abe2cc;
extern f32 (*g_unk00a9473c)(f32, f32, f32);
f32 SeekValF(f32 current, f32 target, f32 rate);
extern i32 (*g_unk00ad1dc0)(char *obj);
i32 Unk_004340d0(struct GameObject_s *obj);
extern i16 ClimbDefault;
extern i16 ClimbAlt;
extern i16 g_unk009618b0;
extern i16 g_unk009618b4;
extern i16 g_unk009618b8;
extern i16 g_unk009618bc;
extern i16 g_unk009618c0;
extern i16 g_unk009618c4;
extern i16 g_unk009618c8;
extern i16 g_unk009618cc;
extern i16 g_unk009349c0;
extern i16 g_unk009618d4;
extern i16 g_unk009618d8;
extern i16 g_unk009618dc;
extern i16 g_unk009618e0;
extern i16 g_unk009618e4;
extern i16 g_unk009618e8;
extern i16 g_unk009618ec;
extern i16 g_unk009618f0;
extern i16 g_unk009618f4;
extern i16 g_unk009618f8;
extern i16 g_unk009618fc;
extern i16 g_unk00961900;
extern i16 g_unk00961904;
extern i16 g_unk00961908;
extern i16 g_unk0096190c;
extern i16 g_unk00961910;
extern i16 g_unk00961914;
extern i16 g_unk00961918;
extern i16 g_unk0096191c;
extern i16 g_unk00961920;
extern i16 g_unk00961924;
extern i16 g_unk00961928;
extern i16 g_unk0096192c;
extern i16 g_unk00961930;
extern i16 g_unk00961934;
extern i16 g_unk00961938;
extern i16 g_unk0096193c;
extern i16 g_unk00961940;
extern i16 g_unk00961944;
extern i16 g_unk00961948;
extern i16 g_unk00961ac4;
extern i16 g_unk0096194c;
extern i16 g_unk00961950;
extern i16 g_unk00961954;
extern i16 g_unk00961958;
extern u16 g_unk0096195c;
extern i16 g_unk00961960;
extern i16 g_unk00961964;
extern i16 g_unk00961968;
extern i16 g_unk0096196c;
extern i16 g_unk00961970;
extern i16 g_unk00961974;
extern i16 g_unk00961978;
extern i16 g_unk0096197c;
extern i16 LEGOACT_SUPERCARRY_IDLE;
extern i16 LEGOACT_SUPERCARRY_WALK;
extern i16 LEGOACT_SUPERCARRY_THROW;
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
extern i16 LEGOACT_SUPERCARRY_BASH;
extern i16 LEGOACT_SUPERCARRY_JUMP;
extern i16 LEGOACT_SUPERCARRY_LAND;
extern i16 g_unk0096199c;
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
extern i16 g_unk00961b0c;
extern i16 ClimbOverride;
extern i16 g_unk009619a8;
extern i16 g_unk009619ac;
extern i16 g_unk009619b0;
extern i16 g_unk009619b4;
extern i16 g_unk009619b8;
extern i16 g_unk009619bc;
extern i16 g_unk009619c0;
extern i16 g_unk009619c4;
extern i16 g_unk009619c8;
extern i16 g_unk009619cc;
extern i16 g_unk009619d0;
extern i16 g_unk009619d4;
extern i16 g_unk009619d8;
extern i16 g_unk009619dc;
extern i16 g_unk009619e0;
extern i16 g_unk009619e4;
extern i16 g_unk009619e8;
extern i16 g_unk009619ec;
extern i16 g_unk00961a40;
extern i16 g_unk00961a44;
extern i16 g_unk00961a48;
extern i16 g_unk00934b3c;
extern i16 g_unk00961a50;
extern i16 g_unk00961a54;
extern i16 g_unk00961a58;
extern i16 g_unk00961a5c;
extern i16 g_unk00961a60;
extern i16 g_unk00961a7c;
extern i16 g_unk00961a80;
extern i16 g_unk00961a84;
extern i16 g_unk00961a88;
extern u16 g_unk00961a8c;
extern u16 g_unk00961a90;
extern i16 g_unk00961a94;
extern i16 g_anim0065cc10;
extern i16 g_unk00961a9c;
extern i16 g_unk00961aa0;
extern i16 g_unk00961aa4;
extern i16 g_unk00961aa8;
extern i16 g_unk00961ac0;
extern i16 g_unk00961ac8;
extern i16 g_unk00961acc;
extern i16 g_unk00961ad0;
extern i16 g_unk00961ad4;
extern i16 g_unk00961ad8;
extern i16 g_unk009618ac;
extern i16 g_unk00961adc;
extern i16 DAT_00961ae0;
extern i16 g_unk00961ae4;
extern i16 g_unk00961ae8;
extern i16 g_unk00961aec;
extern i16 g_unk00961af0;
extern i16 g_unk00961af4;
extern i16 DAT_00961af8;
extern i16 g_unk00961afc;
extern i16 g_unk00961b00;
extern i16 g_unk00961b04;
extern i16 g_unk00961b08;
extern u16 g_unk00961b10;
extern i16 g_unk00961b14;
extern i16 g_unk00961b18;
extern i16 g_unk00961b1c;
extern i16 g_unk009619f4;
extern i16 g_unk009619fc;
extern i16 g_unk00961a04;
extern i32 g_unk00960474;
extern i32 g_unk00960478;
extern i32 g_unk0096047c;
extern i32 g_unk00960480;
extern i32 g_unk00960484;
extern i32 g_unk00933c08;
extern i32 g_unk0096048c;
extern i32 g_unk00960490;
extern i32 g_unk00960494;
extern i32 g_unk00960538;
extern i32 g_unk00960498;
extern i32 g_unk0096049c;
extern i32 g_unk00933c20;
extern i32 g_unk009604a4;
extern i32 g_unk009604a8;
extern i32 g_unk009604ac;
extern i32 g_unk009604b0;
extern i32 g_unk009604b4;
extern i32 g_unk009604b8;
extern i32 g_unk009604bc;
extern i32 g_unk009604c0;
extern i32 g_unk009604c4;
extern i32 g_unk009604c8;
extern i32 g_unk009604cc;
extern i32 LEGOCONTEXT_WEAPONIN;
extern i32 LEGOCONTEXT_WEAPONOUT;
extern i32 g_unk009604d8;
extern i32 g_unk009604dc;
extern i32 g_unk009604e0;
extern i32 g_unk009604e4;
extern i32 g_unk009604e8;
extern i32 g_unk009604ec;
extern i32 g_unk009604f0;
extern i32 g_unk009604f4;
extern i32 g_unk009604f8;
extern i32 LEGOCONTEXT_SUPERCARRY;
extern i32 g_unk00960500;
extern i32 g_unk00960504;
extern i32 g_unk00960508;
extern i32 g_unk0096050c;
extern i32 g_unk00960510;
extern i32 g_unk00960514;
extern i32 g_unk00960518;
extern i32 g_unk0096051c;
extern i32 g_unk00960520;
extern i32 g_unk00960524;
extern i32 LEGOCONTEXT_SPECIALMOVE;
extern i32 g_unk0096052c;
extern i32 g_unk00960530;
extern i32 g_unk00960534;
extern i32 g_unk0096053c;
extern i32 g_unk00960540;
extern i32 g_unk00933cc0;
extern i32 g_unk00933cc8;
extern i32 g_unk00960550;
extern i32 g_unk00933cd0;
extern i32 g_unk0096055c;
extern i32 g_unk00960560;
extern i32 g_unk00960568;
extern i32 g_unk0096056c;
extern i32 g_unk00960570;
extern i32 g_unk00960564;
extern i32 g_unk00933cec;
extern i32 g_unk00960578;
extern i32 g_unk0096057c;
extern i32 g_unk00960580;
extern i32 g_unk00933cfc;
extern i32 g_unk00960588;
extern i32 g_unk0096058c;
extern i32 g_unk00960590;
extern i32 g_unk00960594;
extern i32 g_unk00960598;
extern i32 g_unk0096059c;
extern i32 g_unk009605a0;
extern i32 g_unk009605a4;
extern i32 g_unk009605a8;
extern i32 g_unk009605ac;
extern i32 g_unk009605b0;
extern i32 g_unk009605b4;
extern i32 g_unk009605b8;
extern i32 g_unk009605bc;
extern i32 g_unk009605c0;
extern i32 g_unk009652d4;
extern i32 g_unk009652d8;
extern i32 g_unk009652dc;
extern i32 g_unk00963084;
extern i32 g_unk00963088;
extern i32 g_unk0096308c;
extern i32 g_unk009630cc;
extern i32 g_unk00963094;
extern i32 g_unk009630a4;
extern i32 g_unk009630b4;
extern i32 g_unk009630b8;
extern i32 g_unk009630bc;
extern i32 g_unk009630c0;
extern i32 g_unk0095f628;
extern i32 g_unk0095f62c;
extern i32 g_unk009631a8;
extern i32 g_unk009631ac;
extern i32 g_unk009631b0;
extern i32 g_unk009631b4;
extern i32 g_unk009631b8;
extern i32 g_unk009631bc;
extern i32 g_unk009631c0;
extern i32 g_unk009631c4;
extern i32 g_unk009631c8;
extern i32 g_unk009631cc;
extern i32 g_unk009631d0;
extern i32 g_unk009631d4;
extern i32 g_unk009631d8;
extern i32 g_unk009631dc;
extern u32 g_unk00ab06d4;
extern i32 g_unk00963190;
extern i32 PlayerStartSplineIndex;
extern char *g_unk00a957fc;
extern char *g_unk00936e6c[5];
extern char *g_unk00a95800;
extern char *g_unk00a95804;
extern char *g_unk00a95808;
extern char *LEGOASCII_BIGARROW;
extern i32 g_unk009665f0;
extern i32 g_unk009665f4;
extern i32 g_unk009665f8;
extern i32 g_unk0096661c;
extern i32 g_unk009665fc;
extern i32 g_unk00966600;
extern i32 g_unk00966604;
extern i32 g_unk00966608;
extern i32 g_unk0096660c;
extern i32 g_unk00966610;
extern i32 g_unk00966614;
extern i32 g_unk00966618;
extern i32 g_unk00966620;
extern i32 g_unk00966624;
extern i32 g_unk00966630;
extern i32 g_unk00966634;
extern i32 g_unk00966638;
extern i32 g_unk0096663c;
extern i32 g_unk00966640;
extern i32 g_unk00966644;
extern i32 g_unk00966650;
extern i32 g_unk00966648;
extern i32 g_unk0096664c;
extern i32 g_unk00966654[1];
extern i32 g_unk00966658;
extern i32 g_unk0096665c;
extern i32 g_unk00966628;
extern i32 g_unk0096662c;
extern i16 g_unk00960a2c[];
extern i16 GizSpinnerGDeb_Fail[3];
extern i32 (*g_unk00a97bb4)(void *);
struct LevelData004afd60;

struct Unk434000Obj {
    char pad0[0x12c];
    LevelData004afd60 *level;
};

i32 FUN_00434000(struct Unk434000Obj *obj);
extern void (*g_unk00acb084)(struct WORLDINFO_s *, struct DOOR_s *);
void Unk_004321c0(void);
extern void *g_unk00ac73ac;
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *);
extern void *g_unk00ac738c;
void GameBlowUpBlownUpFn_Batman(GIZMOBLOWUP_s *blowup);
extern i32 g_unk009c582c;
struct CfgClip_unk;
extern int (*g_cutAccept_acb808)(struct CfgClip_unk *);
i32 Unk_004332f0(void);
extern i32 g_unk00936e34;
extern void *g_unk00ab06e8;

struct Unk4321d0Obj {
    char pad0[0x94];
    u32 flags94;
    char pad98[0xc5 - 0x98];
    u8 type;
};

void Unk_004321d0(struct Unk4321d0Obj *obj, i32 n);
extern f32 g_unk00962c44;
extern i32 g_unk00acd810;
extern i32 (*ClimbCheckFn)(char *);

struct Unk432200Data {
    u8 gap0[0xc - 0x0];
    u32 flags14;
};

struct Unk432200Obj {
    u8 gap0[0x112c - 0x0];
    Unk432200Data *data1144;
};

i32 Unk_00432200(struct Unk432200Obj *obj);
extern f32 g_unk00965964;
extern void *(*g_unk00ad1d58)(void *, void *);

struct Unk432230Data {
    u8 gap0[0xf0 - 0x0];
    u32 flags;
};

struct Unk432230Char {
    char pad0[0x24];
    Unk432230Data *data;
};

struct Unk432230Obj {
    char pad0[0x54];
    Unk432230Char *chr;
};

i32 Unk_00432230(struct Unk432230Obj *obj, struct Unk4321d0Obj *other);
extern f32 g_unk00965968;
extern i32 (*CanSuperCarryFn)(GameObject_s *object);
i32 Unk_00432280(void);
extern void *g_unk00aca78c;

struct Unk432290Data {
    u8 gap0[0xf0 - 0x0];
    u32 flags;
};

struct Unk432290Char {
    char pad0[0x24];
    Unk432290Data *data;
};

struct Unk432290Obj {
    char pad0[0x54];
    Unk432290Char *chr;
};

u32 FUN_00432290(struct Unk432290Obj *obj);
extern i32 (*g_unk00abe2ec)(GameObject_s *);

struct Unk4322d0Data {
    u8 gap0[0xfc - 0x0];
    u32 flags144;
};

struct Unk4322d0Char {
    char pad0[0x24];
    Unk4322d0Data *data;
};

struct Unk4322d0Ride {
    u8 gap0[0xc - 0x0];
    u8 flags14;
};

struct Unk4322d0Obj {
    u8 gap0[0x54 - 0x0];
    Unk4322d0Char *chr;
    u8 gap58[0x112c - 0x58];
    Unk4322d0Ride *p112c;
};

i32 Unk_004322d0(struct Unk4322d0Obj *obj);
extern i32 (*g_unk00ac757c)(char *, i32);
i32 FUN_00432310(i32, char **);
extern i32 (*g_unk00ace090)(char *);
i32 FUN_00432330(struct Unk432290Obj *obj);
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);
void GameObject_Release_00432420(GameObject_s *, i32);
extern void (*SetPlayerControlFn)(GameObject_s *object);
void FUN_00432780(struct GameObject_s *obj);
extern i32 g_unk00962ec8;
extern i32 g_unk00962ecc;
extern void *g_unk00aca004;
void FUN_004e2810(u8 *, u8 *, u8 *);
struct Unk5f04d0Obj;
extern i32 (*g_unk00ac9ff4)(struct Unk5f04d0Obj *, i32);
void FUN_004e29d0(struct Unk_004e29d0_Obj *obj);
extern void *g_unk00ac9ff8;
void PartCollide_3D(PART_s *part);
extern void (*g_unkac9ffc)(char *, numtx_s *, char *, f32);
void FUN_004e2b10(char *, numtx_s *, char *, f32);
extern void *g_unk00aca000;
void FUN_004e3060(char *, char *, char *, char *, f32, char *, u32);
extern i32 (*g_unk00aca00c)(void *, void *);
i32 Unk_ReturnZero_004e3370(void);
extern i32 (*g_unk00aca010)(void *, void *);
i32 Unk_004e3380(void);
extern i32 (*g_unk00967808)(char *obj, nuvec_s *v);
i32 Unk_00433880(void *, f32 *);
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
extern i32 LEGOTHINGSSCENE_TER_SPINARM;
extern i32 g_unk0096004c;
extern i32 (*GizBuildit_AutoBuildPosFn)(void *context, nuvec_s *position, nuvec_s *result, u16 *angle);
i32 GizBuildit_AutoBuildPos_Game(void *, nuvec_s *, nuvec_s *, u16 *);
extern void *g_unk00abe20c;
struct GIZBUILDIT_s;
void Attracto_SetBuildItStepTime(GIZBUILDIT_s *);
extern void *g_unk00abe214;

struct Unk40c550Obj {
    u8 gap0[0x14 - 0x0];
    u8 f14;
    u8 pad15[0x18 - 0x15];
    u8 f18;
};

i32 Unk_00432810(void *context, struct Unk40c550Obj *obj, i32 a);
extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);
i32 Unk_00432840(char *);
extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
i32 Unk_00432850(char *);
extern i32 g_unk009631e0;
extern i32 g_unk009631e4;
extern i32 g_unk009631e8;
extern i32 g_unk009631ec;
extern i32 g_unk009631f4;
extern i32 g_unk009631f8;
extern i32 g_unk009631fc;
extern i32 g_unk00963200[9];
extern i32 g_unk00963224;
extern i32 g_unk00963228;
extern i32 g_unk0096322c;
extern i32 g_unk00963234;
extern i32 (*g_unk00abe2e8)(GameObject_s *, i32);

struct Unk432380Obj {
    char pad0[0x24c];
    u8 b24c;
};

i32 Unk_GetDefaultSfx(struct Unk432380Obj *obj, i32 sfx);
extern i32 (*g_unk00ab39a4)(char *);
i32 Unk_004323f0(struct Unk432200Obj *obj);
extern i32 Grass_Available;
extern void *PauseGame_ExtraCodeFn;
void FUN_00432ea0(void);
extern i32 (*g_unk00acb6c4)(void);
extern "C" i32 Hub_PanelBusy(void);
extern i32 (*GizBuildIt_CanStartBuildingFn)(struct GIZBUILDIT_s *, struct GameObject_s *);

struct Unk432f70BuildIt {
    u8 gap0[0x6c - 0x0];
    u8 anim_object_count;
};

i32 FUN_00432f70(struct Unk432f70BuildIt *input);
extern void *GizBuildIt_FinishFn;
extern void *g_unk00acd770;
u8 Unk_00433110(void);
extern void *g_unk00a97d48;
void FUN_00432ff0(f32 *);
extern void *Game_100PercentFn;
extern void *Game_AllGoldBricksFn;
void Unk_00433120(void);
extern i32 (*LastSafePosExtraFn)(GameObject_s *object);
i32 Unk_00433130(void);
extern i32 (*g_unk00a95da0)(void);
i32 FUN_00433150(void);
extern i32 (*g_unk00a97d68)(void);
i32 Unk_004332c0(void);
struct Unk5cfc30Obj;
extern i32 (*g_unk00abe2e4)(struct Unk5cfc30Obj *);
i32 Unk_004332d0(void);
struct MoveObj;
extern i32 (*g_unk00ac73b0)(struct WORLDINFO_s *, struct MoveObj *);
i32 Unk_00433570(void);
extern i32 g_unk00acd9cc;
extern i32 (*MatrixReflection_CanOverrideFn)(void);
i32 Unk_004332e0(void);
extern i32 (*g_unk00abe2d8)(GameObject_s *);
i32 Unk_00433300(void);
extern void *g_unk00aca1fc;

struct Unk433310Obj {
    u8 gap0[0x5c - 0x0];
    NUVEC pos;
    u8 gap68[0x14ac - 0x68];
    f32 f14ac;
    u8 pad14b0[0x151f - 0x14b0];
    u8 b151f;
};

void FUN_00433310(struct Unk433310Obj *obj);
extern f32 (*g_unk00ac6f44)(void);
f32 Unk_00433420(void);
extern i32 Arcade_TextCrawlID;
extern i32 Arcade_TextCrawlParagraphs;
struct Pk6352d0Obj;
extern i32 (*g_unk00acd9c0)(struct Pk6352d0Obj *, f32 *);
i32 Unk_00433460(void *, f32 *);
extern i32 g_unk009631f0;
extern void *g_unk00ad0c00;
void FUN_004334d0(i16 *);
extern nuhspecial_s *(*g_unk00ac6efc)(void *message);
char *Unk_004335a0(char *);
extern void *g_unk00abe2dc;
void Unk_004335d0(void);
extern void *g_unk00abe2e0;
void Unk_004335e0(void);
extern i16 *g_unk00ad117c;
extern i16 g_unk009cd7ec;

typedef struct ZIPUPSTATE {
    u16 hook;            // 0x00
    u16 swirl_a;         // 0x02
    u16 swirl_b;         // 0x04
    u16 endpoint;        // 0x06
    u16 marker;          // 0x08
    u16 marker_alt;      // 0x0a
    nuvec_s hook_offset; // 0x0c
    f32 f18;             // 0x18
    f32 f1c;             // 0x1c
    f32 f20;             // 0x20
    f32 f24;             // 0x24
    f32 hook_z;          // 0x28
    f32 hook_y;          // 0x2c

    union {
        u32 flags; // 0x30

        struct {
            u32 flat_hook : 1; // 0x30 bit 0
        };
    };

    i16 sfx; // 0x34
} ZIPUPSTATE;

extern ZIPUPSTATE *ZipUp_State;
extern ZIPUPSTATE g_unk009375cc;
extern i16 (*g_unk00ad1dc4)(void *);
i32 Unk_00433850(void);
extern void *g_unk00a95da8;
void FUN_00433c40(char *);
void LoadGameAudioSfx(char *filename, i32 a, i32 b);
i32 Unk_00433de0(void);
i32 Unk_00433df0(void);
extern i32 (*Player_ToggleSubCharacterFn)(GameObject_s *, i32, i32);
i32 FUN_004329d0(struct GameObject_s *obj, i32 reverse, i32 playSfx);
extern void (*Player_ToggledCharacterFn)(GameObject_s *, i32);
void FUN_00432c60(struct GameObject_s *obj, i32 flag);
extern i32 g_unk00960674;
extern i32 g_unk00960678;
extern i32 g_unk00ab3990;
extern void *g_unk00ace0a4;

struct AnimSfxObj {
    char pad0[0x50];
    void *model;
    char pad1[0x80 - 0x54];
    char position[0x9d0 - 0x80];
    i16 anim;
};

void AnimSfxPlay_00432df0(AnimSfxObj *, void *);
extern i32 g_unk00ace098;
extern i32 g_unk00ace0ac;
extern i32 g_unk00ace0b0;

struct Unk60f560Entry {
    i32 *key;
    u32 mask;
    u16 idx;
};

extern Unk60f560Entry *g_unk00aca90c;
extern Unk60f560Entry g_unk00937d84[5];
extern i32 g_unk00aca908;

struct Unk5a64b0Entry {
    char *f0;
    i32 i04;
    i32 i08;
    f32 f0c;
    i32 i10;
    i32 i14;
    i32 i18;
    i32 i1c;
    i32 a20[5];
    i32 a34[5];
    i32 a48[5];
    i32 a5c[4];

    struct {
        i32 id;
        f32 v[4];
    } pos[2];

    i32 name1;
    i32 name2;
    i16 sfx1;
    i16 sfx2;
};

struct Unk5a64b0Block {
    Unk5a64b0Entry *entries;
};

void FUN_005a64b0(struct Unk5a64b0Block *b);
extern Unk5a64b0Block g_unk009373cc;
typedef struct HUBAREAINFO_s HUBAREAINFO;
void HubAreaInfo_Set(HUBAREAINFO *info);
extern HUBAREAINFO g_unk0093ea80[];
typedef struct HUBEPISODEINFO_s HUBEPISODEINFO;
void HubEpisodeInfo_Set(HUBEPISODEINFO *info);
extern HUBEPISODEINFO g_unk0093f2c0[];
extern i32 g_unk009cb0b0;
extern i32 g_unk009cb0ac;
extern i32 g_unk00ad10ac;
extern i32 g_unk00ad10b0;
extern i32 g_unk00ad10b4;
void ShardSys_Init(SHARDSYS_s *sys);
extern SHARDSYS g_unk009375c0;
extern f32 g_unk00ac7444;
extern f32 g_unk00ac7448;
extern f32 g_unk00965064;
extern f32 g_unk00965068;
extern f32 g_unk0096506c;
extern f32 g_unk00abe2f0;
extern u16 *g_unk00966a78;
extern u16 g_unk00937604[2];
extern f32 g_unk00960be4;
extern u32 g_unk00acd814;
extern u32 g_unk0095f728;
extern i16 POWERUP_TEXTID;
extern i16 g_unk009cdaa8;
extern i32 g_unk00ac73b4;
extern f32 HudScoreScale;
extern f32 g_unk00965308;
extern f32 g_unk00965314;
void DetonatorSys_Init(int count, int a, int b, int c, int d, VARIPTR *buf, VARIPTR end);

typedef struct DETONATOR_s {
    nuvec_s pos;
    nuvec_s v0c;
    f32 screen_x;
    f32 screen_y;
    u32 pad20;
    GameObject_s *owner;
    u8 gap28[0x29 - 0x28];
    u8 flags;
    u8 gap2a[0x30 - 0x2a];
    f32 timer;
    u8 pad34[0x38 - 0x34];
    GameObject_s *character;
    void *node;
    u32 pad3c[(0x5c - 0x3c) / 4];
} DETONATOR_s;

void DetonatorSys_RegisterCallbacks(void (*callback)(DETONATOR_s *, float &));
void FUN_0050a950(DETONATOR_s *obj_, f32 *out);

typedef struct DETONATORTYPE_s {
    f32 f00;
    f32 f04;
    i16 u08;
    i16 u0a;
    i16 light; // 0x0c
    i16 u0e;
    nuvec_s v10;
    i16 pad1c;
    i16 u1e;
    i16 u20;
    i16 u22;
    i16 u24;
    i16 u26;
    i16 u28;
    i16 u2a;
    char name[0x10]; // 0x2c
    void *callback;  // 0x3c
} DETONATORTYPE;

u16 DetonatorSys_RegisterType(DETONATORTYPE *type);
void FUN_0050bc50(struct Unk0050bc50Obj *p);
extern f32 g_unk00965488;
extern f32 g_unk0096548c;
extern i32 (*g_unk00ace078)(void *obj);
i32 Unk_004334c0(void);
extern void (*g_unk00ace074)(GameObject_s *obj);
void FUN_00433e00(char *);
extern void (*g_unk00ab08a0)(GameObject_s *object);
void FUN_0040f1e0(void *);
extern i32 (*g_unk00ab08a4)(char *);
i32 FUN_0040e790(char *);
extern i32 (*g_unk00ab08a8)(char *);
struct Unk40f840Obj;
i32 Unk_0040f840(Unk40f840Obj *obj);
extern i32 dat_00aca904;
struct TRANSFORM_TYPE_s;
void RegisterTransformTypes(TRANSFORM_TYPE_s *types, i32 count);
extern TRANSFORM_TYPE_s g_unk009450e4[3];
struct TORPEDO_TYPE_s;
void RegisterTorpedoTypes(TORPEDO_TYPE_s *types, i32 count);
extern TORPEDO_TYPE_s g_unk00944fd4[5];
extern i16 *g_unk00a9585c;
extern i16 g_unk009cd6ec;
extern i16 *g_unk00a95860;
extern i16 g_unk009cd6f0;
extern i16 g_unk009cd6f8;
extern i32 g_unk00acb7f0;
extern f32 g_unk00965614;
extern i32 g_unk00acb7e0;
extern i32 g_unk00ace094;
extern i32 g_unk00960e04;
extern i32 g_unk009cceb0;
extern i32 g_unk009cceb4;
extern i32 g_unk00960a28;
extern char g_unk00963c98[26];
extern i32 g_unk0095fc20;
extern i32 (*g_unk00a95d9c)(void);
i32 NearbyPlayerCheck_00432eb0(void);
extern i32 Unk009cb0ec;
extern LEVELDATA_s *(*g_unk009638ac)(i32);

struct Unk433f50Obj {
    char pad0[0x64];
    u32 flags;
    char pad68[0xab - 0x68];
    i8 area;
};

void *FUN_00433f50(struct Unk433f50Obj *obj);
extern char *(*g_unk00a95d88)(void);
i32 Unk_00433870(void);
extern char *(*g_unk00a95d8c)(void);
i32 Unk_00433860(void);

typedef struct EXTRAMODEL_s {
    i16 *required;
    i32 type;
    i16 *list;
} EXTRAMODEL;

extern i16 g_unk00908708;
extern i16 id_GLIDE_PACK;
extern i16 g_unk0090872c;
extern i16 g_unk00908730;
extern "C" i16 id_PENGUIN;
extern "C" i16 id_UMBRELLA;

EXTRAMODEL_s g_unk00909970[5] = {{&g_unk00908708, -1, &id_GLIDE_PACK},
                                 {&g_unk0090872c, -1, &g_unk00908730},
                                 {&id_PENGUIN, -1, &id_UMBRELLA},
                                 {&id_PENGUIN, -1, &id_PENGUIN_BOMB},
                                 {NULL, -1}};

extern i16 id_youngindy;
extern i16 g_unk00908818;
extern i16 g_unk0090881c;

EXTRAMODEL_s g_unk009099ac[5] = {{NULL, 23, &g_unk00908730},
                                 {&id_youngindy, -1, &g_unk00908730},
                                 {&g_unk00908818, -1, &g_unk00908730},
                                 {&g_unk0090881c, -1, &g_unk00908730},
                                 {NULL, -1}};

extern i16 g_unk009c5380;
extern i16 g_unk009c59f4;
extern i16 g_unk009c5384;
extern i16 g_unk009c5a00;
extern i16 g_unk009c59f0;
extern i16 g_unk009c5a04;
extern i16 g_unk009c53c0;
extern i16 g_unk009c5a1c;
extern i16 g_unk009c5a70;
extern i16 g_unk009c5a24;
extern i16 g_unk009c5a48;
extern i16 g_unk009c5a28;
extern i16 g_unk009c5a2c;
extern i16 g_unk009c5a34;
extern i16 g_unk009c5a20;
extern i16 g_unk009c5a3c;
extern i16 g_unk009c5a60;
extern i16 g_unk009c5a4c;
extern i16 g_unk009c5a40;
extern i16 g_unk009c5a50;
extern i16 g_unk009c5a44;
extern i16 g_unk009c5a54;
extern i16 g_unk009c5a5c;
extern i16 g_unk009c5a38;
extern i16 g_unk009c5a30;
extern i16 g_unk009c5a58;
extern i16 g_unk009c5388;
extern i16 g_unk009c538c;
extern i16 g_unk009c59ec;
extern i16 g_unk009c5a10;
extern i16 g_unk009c5390;
extern i16 g_unk009c5394;
extern "C" i16 tSELFDESTRUCT;
extern i16 g_unk009c5398;
extern i16 g_unk009c539c;
extern i16 g_unk009c53a0;
extern i16 g_unk009c53a4;
extern i16 g_unk009c53a8;
extern i16 g_unk009c53ac;
extern i16 g_unk009c53b0;
extern i16 g_unk009c53b4;
extern i16 g_unk009c5a14;
extern i16 g_unk009c5a0c;
extern i16 g_unk009c53b8;
extern i16 g_unk009c5a64;
extern i16 g_unk009c5a68;
extern i16 g_unk009c5a6c;
extern i16 g_unk009c53bc;
extern i16 g_unk009c53c4;
extern i16 g_unk009c53c8;
extern i16 g_unk009c53cc;
extern i16 g_unk009c53d0;

CHEAT_s g_unk009099e8[54] = {{"extratoggle", &g_unk009c5380, 256},
                             {"poo", &g_unk009c59f4},
                             {"disguises", &g_unk009c5384},
                             {"daisychains", &g_unk009c5a00},
                             {"c3pobits", &g_unk009c59f0},
                             {"towdeathstar", &g_unk009c5a04},
                             {"silhouettes", &g_unk009c53c0, 1},
                             {"beepbeep", &g_unk009c5a1c},
                             {"icerink", &g_unk009c5a70, 0x20000000},
                             {"supergonk", (i16 *)g_unk009c5a18},
                             {"poomoney", &g_unk009c5a24, 0x200000},
                             {"walkietalkiedisable", &g_unk009c5a48},
                             {"powerbrickdetector", &g_unk009c5a28, 0x40000},
                             {"superslap", &g_unk009c5a2c},
                             {"forcezipup", &g_unk009c5a34, 0x800000},
                             {"coinmagnet", &g_unk009c5a20, 0x238000},
                             {"disarmtroopers", &g_unk009c5a3c},
                             {"characterstuds", &g_unk009c5a60, 0x200000},
                             {"perfectdeflect", &g_unk009c5a4c, 0x100000},
                             {"explodingblasterbolts", &g_unk009c5a40},
                             {"forcepull", &g_unk009c5a50},
                             {"vehiclesmartbomb", &g_unk009c5a44},
                             {"superastromech", &g_unk009c5a54},
                             {"superjedislam", &g_unk009c5a5c},
                             {"superthermaldetonator", &g_unk009c5a38},
                             {"deflectbolts", &g_unk009c5a30, 0xb0000},
                             {"darkside", &g_unk009c5a58},
                             {"superblasters", &g_unk009c5388, 0x32002},
                             {"fastforce", &g_unk009c538c, 0x412000},
                             {"supersabres", &g_unk009c59ec, 0x12400},
                             {"tractorbeam", &g_unk009c5a10, 0x20000},
                             {"invincibility", &g_unk009c5390, 0x32080},
                             {"scorex2", &g_unk009c5394, 0x230004},
                             {"selfdestruct", &tSELFDESTRUCT},
                             {"fastbuild", &g_unk009c5398, 0x16000},
                             {"scorex4", &g_unk009c539c, 0x200008},
                             {"regenerate", &g_unk009c53a0, 0x33000},
                             {"minikitdetector", &g_unk009c53a4, 512},
                             {"scorex6", &g_unk009c53a8, 0x200010},
                             {"superzapper", &g_unk009c53ac, 8192},
                             {"rockets", &g_unk009c53b0, 8192},
                             {"scorex8", &g_unk009c53b4, 0x200020},
                             {"superewokcatapult", &g_unk009c5a14},
                             {"infinitetorpedos", &g_unk009c5a0c},
                             {"scorex10", &g_unk009c53b8, 0x200040},
                             {"fastdig", &g_unk009c5a64, 0x8012000},
                             {"fastmechanic", &g_unk009c5a68, 0x10012000},
                             {"sonardisable", &g_unk009c5a6c, 0x10000},
                             {"adaptivedifficulty", &g_unk009c53bc, 0x1000000},
                             {"sonar360", &g_unk009c53c4, 0x2000000},
                             {"detonatorsuit", &g_unk009c53c8, 0x2000000},
                             {"glidesuit", &g_unk009c53cc, 0x2000000},
                             {"magnetsuit", &g_unk009c53d0, 0x2000000},
                             {0}};

struct CutDrawSystem {
    CHEAT_s *cheat; // 0x00
    i16 s04;
    i16 s06;
    i16 object_id;    // 0x08
    u8 normal_layers; // 0x0a
    i32 i0c;
};

CutDrawSystem g_unk00909c70 = {&g_unk009099e8[2], 133, 134, 283, 1, 1};

extern u8 g_unk009ad3d8;

u8 *g_unk00909c80 = &g_unk009ad3d8;

extern u8 g_unk009a5458;

extern "C" {
    u8 *g_obj00909c84 = &g_unk009a5458;
}
struct BOLT_s;
struct bolt_s;

struct BTSys_s {
    struct BOLTTYPE_s *types;                                    // 0x00
    i32 count;                                                   // 0x04
    void (*stop_targeting)(struct GameObject_s *, NUVEC *);      // 0x08
    void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x0c
    void (*shoot_origin)(struct gameobject_s *, NUVEC *);        // 0x10
    u16 (*shoot_direction)(struct gameobject_s *, NUVEC *);      // 0x14
    i32 (*hit_part)(struct bolt_s *, void *);                    // 0x18
    i32 (*alternate_fire)(struct BoltObj_s *, i32);              // 0x1c
};

extern "C" BOLTTYPE_s GlobalBoltType[49];
void AlertSurroundingCreatures(struct GameObject_s *, struct nuvec_s *);
u16 GetObjAimAngle(struct gameobject_s *, struct nuvec_s *);

BTSys_s g_unk00909c88 = {GlobalBoltType, 49, AlertSurroundingCreatures, NULL, NULL, GetObjAimAngle};
BTSys_s g_unk00909ca8 = {GlobalBoltType, 49, AlertSurroundingCreatures, NULL, NULL, GetObjAimAngle};
char *g_unk00909cc8[25] = {"weirdo",      "stormtrooper",    "fett",       "macewindu",    "battledroid",
                           "wookiee",     "obiwankenobi",    "leia",       "clone",        "rebel",
                           "tie",         "lando",           "luke",       "hansolo",      "padme",
                           "walker2legs", "walker4legs",     "hoverdroid", "critter",      "naboostarfighter",
                           "pod",         "republicgunship", "henchman",   "indianajones", "enemysoldier"};

extern i16 g_unk00909e74[8];

SHARDSYS g_unk00909d2c = {g_unk00909e74, {240, 230, 66}};

struct TechnoSlot {
    i16 id;
    i16 s02;
    f32 v[4];
};

struct TechnoConfig {
    i32 i00;
    i32 i04;
    f32 f08;
    i16 animation; // 0x0c
    u8 flags;      // 0x0e
    i8 movement;   // 0x0f
    i8 plat_type;  // 0x10
    u8 b11;
    i16 s12;
    i16 s14;
    i16 s16;
    TechnoSlot slots[6]; // 0x18
    char *sfx_name_90;
    char *sfx_name_94;
    i16 sfx_98;
    i16 sfx_9a;
};

TechnoConfig g_unk00909d38 = {
    0,  0, 0.2f, 153, 3, -1,
    -1, 0, -1,   95,  0, {{45}, {-1}, {-1}, {-1}, {46, 0, {0.0f, 0.0991f, 0.0f, 0.0762f}}, {47, 0, {0.0f, -0.0991f, 0.0f, 0.0762f}}}};
u16 g_unk00909dd4[2] = {66, 67};
TechnoConfig g_unk00909dd8 = {
    0,
    0,
    -0.275f,
    233,
    120,
    2,
    10,
    0,
    -1,
    96,
    -16384,
    {{48}, {51, 509, {0.0f, 0.0f, -0.0381f}}, {52, 515, {0.0f, 0.0f, 0.1143f}}, {108, 509, {0.0f, 0.0f, -0.0381f, -0.0991f}}, {-1}, {-1}},
    "LegoClicks2",
    "GrapWindLp"};
i16 g_unk00909e74[8] = {68, 69, 70, 71, 72, 73, 74, -1};
ZIPUPSTATE g_unk00909e84 = {93,      95,   96,     279,   0xffff, 0xffff, {0.0f, -0.1143f, -0.0859f}, 0.8896f, 0.0f,
                            1.9884f, 0.0f, 1.439f, 0.84f, {1},    -1};
ZIPUPSTATE g_unk00909ebc = {93, 95, 96, 279, 280, 281, {0}, 0.8896f, 0.0f, 1.9884f, 0.0f, 1.439f, 0.84f, {12}, 2};

struct WHIPPERSTATE_s {
    i16 s00;
    i16 s02;
    f32 f4; // 0x04
    f32 f8; // 0x08
    f32 f0c[7];
    i16 sfx; // 0x28
    i16 s2a;
    i16 s2c;
    i16 s2e;
};

WHIPPERSTATE_s g_unk00909ef4 = {280, 281, 0.2f, 1.0f, {0.0f, -0.17526f, 1.0401f, 0.0f, -1.0577f, 0.0f, 0.25f}, 2, 174, 17, 1};
i16 g_unk00909f24[2] = {400, -1};

struct SUIT_s {
    char *character;          // 0x00
    char *name;               // 0x04
    i16 *text_id;             // 0x08
    i32 flags14;              // 0x0c
    u8 type;                  // 0x10
    char key;                 // 0x11
    i16 model_id;             // 0x12
    u32 layer_masks[5];       // 0x14
    u32 other_layer_masks[4]; // 0x28
    i32 i38;                  // 0x38
    u32 character_flags;      // 0x3c
    i16 character_id;         // 0x40
    i16 other_character_id;   // 0x42
};

extern i16 g_unk009c5354;
extern i16 g_unk009c5358;
extern i16 g_unk009c535c;
extern i16 g_unk009c5360;
extern i16 g_unk009c5364;
extern i16 g_unk009c5368;
extern i16 g_unk009c536c;
extern i16 g_unk009c5370;
extern i16 g_unk009c5374;
extern i16 g_unk009c5378;

SUIT_s g_unk00909f28[10] = {
    {"batman",
     "batman",
     &g_unk009c5354,
     0,
     98,
     'b',
     0,
     {0x10040299, 0x10040299, 0x10040499, 0x10040899, 0x1040008},
     {0x40210, 0x40210, 0x40410, 0x40810},
     0x1040000},
    {"batman",
     "batman_heat",
     &g_unk009c5358,
     1,
     98,
     'i',
     0,
     {0x20248099, 0x20248099, 0x20250099, 0x20260099, 0x2200008},
     {0x248090, 0x248090, 0x250090, 0x260090},
     0x2200000},
    {"batman",
     "batman_glide",
     &g_unk009c535c,
     770,
     98,
     'a',
     0,
     {0x10040219, 0x10040219, 0x10040419, 0x10040819, 0x1040008},
     {0x40210, 0x40210, 0x40410, 0x40810},
     0x1040000,
     4},
    {"batman",
     "batman_demolition",
     &g_unk009c5360,
     772,
     98,
     'c',
     0,
     {0x1050024c, 0x1050024c, 0x1050044c, 0x1050084c, 0x8400008},
     {0x500240, 0x500240, 0x500440, 0x500840},
     0x8400000},
    {"batman",
     "batman_sonar",
     &g_unk009c5364,
     8,
     98,
     'h',
     0,
     {0x1088112a, 0x1088112a, 0x1088212a, 0x1088412a, 0x4080008},
     {0x881020, 0x881020, 0x882020, 0x884020},
     0x4080000},
    {"robin", "robin", &g_unk009c5368, 0, 114, 'r', 0, {2457, 2457, 4761, 9369, 0x1000018}, {2208, 2208, 2208, 2208}},
    {"robin",
     "robin_water",
     &g_unk009c536c,
     272,
     114,
     'w',
     0,
     {0x20004109, 0x20004109, 0x20008209, 0x20010409, 0x22000008},
     {0x20004020, 0x20004020, 0x20004020, 0x20004020}},
    {"robin",
     "robin_technology",
     &g_unk009c5370,
     288,
     114,
     't',
     0,
     {0x40100119, 0x40100119, 0x40200219, 0x40400419, 0x48000018},
     {0x40100020, 0x40100020, 0x40100020, 0x40100020}},
    {"robin",
     "robin_magnet",
     &g_unk009c5374,
     64,
     114,
     'm',
     0,
     {0x10020119, 0x10020119, 0x10040219, 0x10080419, 0x14000018},
     {0x10080020, 0x10080020, 0x10080020, 0x10080020},
     0,
     0x200000},
    {"robin",
     "robin_attract",
     &g_unk009c5378,
     384,
     114,
     'd',
     0,
     {0x80000919, 0x80000919, 0x80001219, 0x80002419, 0x81000018},
     {0x80000820, 0x80000820, 0x80000820, 0x80000820}}};
i16 g_unk0090a1d0[4] = {-1};

extern i32 g_unk009c3858;

Unk60f560Entry g_unk0090a1d8[9] = {{&g_unk009c3858, 8, 562},   {&g_unk009c3858, 4, 563},   {&g_unk009c3858, 16, 565},
                                   {&g_unk009c3858, 128, 566}, {&g_unk009c3858, 1, 567},   {&g_unk009c3858, 64, 568},
                                   {&g_unk009c3858, 32, 571},  {&g_unk009c3858, 256, 573}, {0}};

extern i16 g_unk00908a90;
extern i16 g_unk00908aac;

i16 *g_unk0090a244[5] = {&g_unk00908a90, &g_unk00908818, &g_unk0090881c, &g_unk00908aac};

extern i16 g_unk00908a30;
extern i16 g_unk00908ab8;
extern i16 g_unk00908ab4;

i16 *g_unk0090a258[4] = {&g_unk00908a30, &g_unk00908ab8, &g_unk00908ab4};
char *g_unk0090a268[5] = {"Map_Raiders_1of3", "Map_Raiders_2of3", "Map_Raiders_3of3", "Map_TempleOfDoom", "Map_LastCrusade"};
char *g_unk0090a27c = "IJ_Titles";
char *g_unk0090a280 = "IJ_Credits";
char *g_unk0090a284 = "batman_credits";
nuvec_s g_unk0090a288 = {9.88f, 2.13f, 0.08f};
i32 g_unk0090a294 = 204;
i32 g_unk0090a298 = 205;
char *g_unk0090a29c[3] = {"coin", "coin_pause"};

struct CHEATENTRY_s {
    CHEAT_s *cheat;
    i32 price;
    char code[7];
    i8 b0f;
    char *name;
    u8 enabled;
    i8 b15;
};

extern CHEAT_s g_unk00909c28;
extern CHEAT_s g_unk00909a84;
extern CHEAT_s g_unk00909ab4[];

CHEATENTRY_s g_unk0090a2a8[26] = {{&g_unk00909c28, 0, "------", -1},
                                  {g_unk009099e8, 25000, "3x44aa", -1, "extras_1"},
                                  {&g_unk009099e8[1], 7500, "b1gw1f", -1, "extras_2"},
                                  {&g_unk009099e8[2], 12500, "4id1n6", -1, "extras_3"},
                                  {&g_unk009099e8[6], 10000, "3he85h", -1, "extras_4"},
                                  {&g_unk009099e8[7], 7500, "vnf59q", -1, "extras_5"},
                                  {&g_unk009099e8[8], 15000, "33gm7j", -1, "extras_6"},
                                  {&g_unk009099e8[46], 30000, "fj59ws", -1, "extras_7"},
                                  {&g_unk00909a84, 25000, "0p1ta5", -1, "extras_8"},
                                  {&g_unk009099e8[32], 1000000, "vm4ts9", -1, "extras_9"},
                                  {&g_unk009099e8[45], 50000, "378rs6", -1, "extras_10"},
                                  {&g_unk009099e8[34], 40000, "v83slo", -1, "extras_11"},
                                  {&g_unk009099e8[37], 250000, "viked7", -1, "extras_12"},
                                  {&g_unk009099e8[35], 2000000, "vlwen3", -1, "extras_13"},
                                  {&g_unk009099e8[10], 70000, "wwq1sa", -1, "extras_14"},
                                  {&g_unk009099e8[47], 80000, "vn3r7s", -1, "extras_15"},
                                  {g_unk00909ab4, 100000, "vies2r", -1, "extras_16"},
                                  {&g_unk009099e8[38], 3000000, "v84rys", -1, "extras_17"},
                                  {&g_unk009099e8[36], 150000, "mdlp69", -1, "extras_18"},
                                  {&g_unk009099e8[12], 125000, "vut673", -1, "extras_19"},
                                  {&g_unk009099e8[16], 100000, "vkrns9", -1, "extras_20"},
                                  {&g_unk009099e8[41], 4000000, "a72e1m", -1, "extras_21"},
                                  {&g_unk009099e8[15], 100000, "h86la2", -1, "extras_22"},
                                  {&g_unk009099e8[44], 5000000, "vi3ps8", -1, "extras_23"},
                                  {&g_unk009099e8[31], 1000000, "b83ea1", -1, "extras_24"},
                                  {0}};
CHEATENTRY_s g_unk0090a518[26] = {{&g_unk00909c28, 0, "------", -1},
                                  {g_unk009099e8, 25000, "------", -1, "shopextra01"},
                                  {&g_unk009099e8[1], 8000, "------", -1, "shopextra02"},
                                  {&g_unk009099e8[2], 10000, "------", -1, "shopextra03"},
                                  {&g_unk009099e8[6], 10000, "------", -1, "shopextra04"},
                                  {&g_unk009099e8[7], 7500, "------", -1, "shopextra05"},
                                  {&g_unk009099e8[10], 100000, "------", -1, "brickextra01"},
                                  {&g_unk009099e8[12], 125000, "------", -1, "brickextra02"},
                                  {&g_unk00909a84, 5000, "------", -1, "brickextra03"},
                                  {&g_unk009099e8[15], 100000, "------", -1, "brickextra04"},
                                  {&g_unk009099e8[16], 100000, "------", -1, "brickextra05"},
                                  {g_unk00909ab4, 100000, "------", -1, "brickextra06"},
                                  {&g_unk009099e8[31], 1000000, "------", -1, "brickextra07"},
                                  {&g_unk009099e8[32], 1250000, "0P1TA5", -1, "brickextra08"},
                                  {&g_unk009099e8[34], 30000, "------", -1, "brickextra09"},
                                  {&g_unk009099e8[35], 2500000, "------", -1, "brickextra10"},
                                  {&g_unk009099e8[36], 150000, "------", -1, "brickextra11"},
                                  {&g_unk009099e8[37], 250000, "------", -1, "brickextra12"},
                                  {&g_unk009099e8[38], 5000000, "------", -1, "brickextra13"},
                                  {&g_unk009099e8[41], 10000000, "------", -1, "brickextra14"},
                                  {&g_unk009099e8[44], 20000000, "------", -1, "brickextra15"},
                                  {&g_unk009099e8[49], 2500, "------", -1, "suitupgrade01"},
                                  {&g_unk009099e8[50], 5000, "------", -1, "suitupgrade02"},
                                  {&g_unk009099e8[51], 7500, "------", -1, "suitupgrade03"},
                                  {&g_unk009099e8[52], 10000, "------", -1, "suitupgrade04"},
                                  {0}};

typedef struct levelspline_s { // size 0x10
    struct NUGSCN_s **scene;   // 0x0
    const char *name;          // 0x4
    u16 min_points;            // 0x8
    u16 max_points;            // 0xa
    i16 level;                 // 0xc
    i16 area;                  // 0xe
} LEVELSPLINE;

levelspline_s g_unk0090a788[26] = {{NULL, "start", 2, 0, -1, -1},
                                   {NULL, "start_cam", 2, 0, -1, -1},
                                   {NULL, "point_cam", 2, 2, -1, -1},
                                   {NULL, "finish_line", 2, 2, -1, -1},
                                   {NULL, "cam_start", 2, 2, -1, -1},
                                   {NULL, "split", 2, 2, -1, -1},
                                   {NULL, "map_cam", 2, 0, -1, -1},
                                   {NULL, "map_look", 2, 0, -1, -1},
                                   {NULL, "e1_entrance", 2, 2, -1, -1},
                                   {NULL, "e2_entrance", 2, 2, -1, -1},
                                   {NULL, "e3_entrance", 2, 2, -1, -1},
                                   {NULL, "e4_entrance", 2, 2, -1, -1},
                                   {NULL, "e5_entrance", 2, 2, -1, -1},
                                   {NULL, "e6_entrance", 2, 2, -1, -1},
                                   {NULL, "jabba_entrance1", 2, 2, -1, -1},
                                   {NULL, "custom_cam", 2, 2, -1, -1},
                                   {NULL, "Turn_Around_1", 2, 1024, -1, -1},
                                   {NULL, "Turn_Around_2", 2, 1024, -1, -1},
                                   {NULL, "custard", 4, 4, -1, -1},
                                   {NULL, "bonus_zone_1", 3, 0, -1, -1},
                                   {NULL, "bonus_zone_2", 3, 0, -1, -1},
                                   {NULL, "bonus_zone_3", 3, 0, -1, -1},
                                   {NULL, "bonus_zone_4", 3, 0, -1, -1},
                                   {NULL, "bonus_zone_5", 3, 0, -1, -1},
                                   {NULL, "mission_cam", 2, 2, -1, -1},
                                   {0}};

struct LEVELOBJECT {
    u8 type;
    char pad1[3];
    char *name;
};

LEVELOBJECT g_unk0090a928[750] = {{4, {0}, "save_icon"},
                                  {1, {0}, "parallax"},
                                  {1, {0}, "legal"},
                                  {1, {0}, "status_01"},
                                  {1, {0}, "status_02"},
                                  {1, {0}, "status_03"},
                                  {1, {0}, "status_04"},
                                  {1, {0}, "status_05"},
                                  {1, {0}, "status_06"},
                                  {1, {0}, "rod"},
                                  {1, {0}, "phone"},
                                  {1, {0}, "slave1_level"},
                                  {0, {0}, "machinegun"},
                                  {0, {0}, "blaster"},
                                  {0, {0}, "walkie_talkie"},
                                  {0, {0}, "pistolgrey"},
                                  {0, {0}, "pistolchrome"},
                                  {0, {0}, "lightsabrehandle"},
                                  {0, {0}, "doublelightsabrehandle"},
                                  {0, {0}, "bentlightsabre"},
                                  {0, {0}, "gun"},
                                  {0, {0}, "bowcaster"},
                                  {0, {0}, "blaster_blue"},
                                  {0, {0}, "submachinegun"},
                                  {0, {0}, "poop"},
                                  {0, {0}, "peri"},
                                  {0, {0}, "spear"},
                                  {0, {0}, "spearblack"},
                                  {0, {0}, "storm_target"},
                                  {0, {0}, "bounty_target"},
                                  {0, {0}, "lever"},
                                  {0, {0}, "leverb"},
                                  {0, {0}, "lever_base"},
                                  {0, {0}, "lever_nob1"},
                                  {0, {0}, "lever_nob2"},
                                  {0, {0}, "lever_nob3"},
                                  {0, {0}, "lever_nob4"},
                                  {0, {0}, "lever_nob5"},
                                  {0, {0}, "lever_nob6"},
                                  {0, {0}, "lever_nob7"},
                                  {0, {0}, "lever_nob8"},
                                  {0, {0}, "lever_nob9"},
                                  {0, {0}, "lever_glow"},
                                  {0, {0}, "lever_on"},
                                  {0, {0}, "lever_off"},
                                  {0, {0}, "hack_control"},
                                  {0, {0}, "hack_door1"},
                                  {0, {0}, "hack_door2"},
                                  {0, {0}, "winch_base"},
                                  {0, {0}, "winch_cog"},
                                  {0, {0}, "winch_handle"},
                                  {0, {0}, "cog1"},
                                  {0, {0}, "cog2"},
                                  {0, {0}, "batarang"},
                                  {0, {0}, "robinarang"},
                                  {0, {0}, "bullet"},
                                  {0, {1}, "pistolflash"},
                                  {0, {0}, "signal_base"},
                                  {0, {0}, "bat_signal_off"},
                                  {0, {0}, "bat_signal_on"},
                                  {0, {0}, "bat_signal_light"},
                                  {0, {0}, "robin_signal_off"},
                                  {0, {0}, "robin_signal_on"},
                                  {0, {0}, "robin_signal_light"},
                                  {0, {0}, "grapple_point"},
                                  {0, {0}, "grapple_point1"},
                                  {0, {0}, "tightrope_base1"},
                                  {0, {0}, "tightrope_base2"},
                                  {0, {0}, "metal_bit1"},
                                  {0, {0}, "metal_bit2"},
                                  {0, {0}, "metal_bit3"},
                                  {0, {0}, "metal_bit4"},
                                  {0, {0}, "metal_bit5"},
                                  {0, {0}, "metal_bit6"},
                                  {0, {0}, "metal_bit7"},
                                  {0, {0}, "attract_o_matic"},
                                  {0, {0}, "door_1_l"},
                                  {0, {0}, "door_1_r"},
                                  {0, {0}, "Door_hatch1"},
                                  {0, {0}, "AccessBase"},
                                  {0, {0}, "Access1"},
                                  {0, {0}, "Access2"},
                                  {0, {0}, "EnemyAcBase"},
                                  {0, {0}, "EnemyAc1"},
                                  {0, {0}, "EnemyAc2"},
                                  {0, {0}, "BotCSAcBase"},
                                  {0, {0}, "BotCSAc1"},
                                  {0, {0}, "StatueTerr"},
                                  {0, {0}, "DesertAcBase"},
                                  {0, {0}, "DesertAc1"},
                                  {0, {0}, "DesertAc2"},
                                  {0, {0}, "PostBoxBase"},
                                  {0, {0}, "PostBox1"},
                                  {0, {0}, "zipup_hook"},
                                  {0, {0}, "zipup_hook1"},
                                  {0, {0}, "zipup_target"},
                                  {0, {0}, "target"},
                                  {0, {0}, "targetb"},
                                  {0, {0}, "Spinner_default_Base"},
                                  {0, {0}, "Spinner_default_Arm"},
                                  {0, {0}, "carrot"},
                                  {1, {0}, "basketball"},
                                  {0, {0}, "hero_bolt"},
                                  {0, {0}, "hero_glow"},
                                  {0, {0}, "Villain_Bolt"},
                                  {0, {0}, "Villain_Glow"},
                                  {0, {0}, "ice_cube"},
                                  {1, {0}, "Water_droplet"},
                                  {0, {0}, "Crank"},
                                  {0, {0}, "Book"},
                                  {0, {0}, "Spanner"},
                                  {0, {0}, "Grenade"},
                                  {0, {0}, "Banana"},
                                  {0, {0}, "Spade"},
                                  {0, {0}, "Bazooka"},
                                  {0, {0}, "BazookaBullet"},
                                  {0, {0}, "Torch"},
                                  {0, {0}, "MegaPhone"},
                                  {0, {0}, "Sword"},
                                  {0, {0}, "SpearDarkGrey"},
                                  {0, {0}, "SpearBrown"},
                                  {0, {0}, "Bottle"},
                                  {0, {0}, "Rifle"},
                                  {0, {0}, "BowArrow"},
                                  {0, {0}, "Arrow"},
                                  {0, {0}, "Target1"},
                                  {0, {0}, "BlackSleep"},
                                  {0, {0}, "Bulb"},
                                  {0, {0}, "Dynamite"},
                                  {0, {0}, "Bush"},
                                  {0, {0}, "GrailSword"},
                                  {0, {0}, "crank_glow"},
                                  {2, {0}, "cork"},
                                  {0, {0, 1}, "blasterbolt"},
                                  {3, {0, 1}, "blasterboltglow"},
                                  {3, {0, 1}, "blasterbolt_red"},
                                  {3, {0, 1}, "blasterboltglow_red"},
                                  {0, {0, 1}, "blasterbolt_green"},
                                  {0, {0, 1}, "blasterboltglow_green"},
                                  {0, {0, 1}, "blasterbolt_blue"},
                                  {0, {0, 1}, "blasterboltglow_blue"},
                                  {0, {0, 1}, "double_blasterBolt"},
                                  {0, {0, 1}, "double_blasterBoltglow"},
                                  {0, {0, 1}, "lightsabrered"},
                                  {0, {0, 1}, "lightsabreglowred"},
                                  {0, {0, 1}, "lightsabregreen"},
                                  {0, {0, 1}, "lightsabreglowgreen"},
                                  {0, {0, 1}, "lightsabreblue"},
                                  {0, {0, 1}, "lightsabreglow"},
                                  {0, {0, 1}, "lightsabrepurple"},
                                  {0, {0, 1}, "lightsabreglowpurple"},
                                  {0, {0, 1}, "doublelightsabrered"},
                                  {0, {0, 1}, "doublelightsabreglow"},
                                  {3, {0, 1}, "destroyershield"},
                                  {3, {0, 1}, "destroyershield_red"},
                                  {5, {0, 1}, "xwingbolt"},
                                  {5, {0, 1}, "xwingboltglow"},
                                  {5, {0, 1}, "laser_green"},
                                  {5, {0, 1}, "laser_green_glow"},
                                  {0, {0, 1}, "green_blob"},
                                  {0, {0, 1}, "green_blob_glow"},
                                  {5, {0, 1}, "xwing_thruster"},
                                  {5, {0, 1}, "xwing_thruster_glow"},
                                  {5, {0, 1}, "photontorpedo"},
                                  {5, {0, 1}, "photontorpedoglow"},
                                  {5, {0, 1}, "photontorpedoglow1"},
                                  {5, {0, 1}, "jedi_starfighter_blasterBolt"},
                                  {5, {0, 1}, "jedi_starfighter_blasterBoltglow"},
                                  {0, {0, 2}, "blasterbolt_ref"},
                                  {0, {0, 2}, "blasterboltglow_ref"},
                                  {0, {0, 2}, "blasterbolt_red_ref"},
                                  {0, {0, 2}, "blasterboltglow_red_ref"},
                                  {0, {0, 2}, "blasterbolt_green_ref"},
                                  {0, {0, 2}, "blasterboltglow_green_ref"},
                                  {0, {0, 2}, "blasterbolt_blue_ref"},
                                  {0, {0, 2}, "blasterboltglow_blue_ref"},
                                  {0, {0, 2}, "double_blasterbolt_ref"},
                                  {0, {0, 2}, "double_blasterboltGlow_ref"},
                                  {0, {0, 2}, "lightsabrered_ref"},
                                  {0, {0, 2}, "lightsabreglowred_ref"},
                                  {0, {0, 2}, "lightsabregreen_ref"},
                                  {0, {0, 2}, "lightsabreglowgreen_ref"},
                                  {0, {0, 2}, "lightsabreblue_ref"},
                                  {0, {0, 2}, "lightsabreglow_ref"},
                                  {0, {0, 2}, "lightsabrepurple_ref"},
                                  {0, {0, 2}, "lightsabreglowpurple_ref"},
                                  {0, {0, 2}, "doublelightsabrered_ref"},
                                  {0, {0, 2}, "doublelightsabreglow_ref"},
                                  {3, {0, 2}, "destroyershield_ref"},
                                  {3, {0, 2}, "destroyershield_red_ref"},
                                  {0, {0, 2}, "xwingbolt_ref"},
                                  {0, {0, 2}, "xwingboltglow_ref"},
                                  {0, {0, 2}, "laser_green_ref"},
                                  {0, {0, 2}, "laserglow_green_ref"},
                                  {0, {0, 2}, "green_blob_ref"},
                                  {0, {0, 2}, "green_blob_glow_ref"},
                                  {0, {0, 2}, "xwing_thruster_ref"},
                                  {0, {0, 2}, "xwing_thruster_glow_ref"},
                                  {0, {0, 2}, "photontorpedo_ref"},
                                  {0, {0, 2}, "photontorpedo_glow_ref"},
                                  {0, {0, 2}, "photontorpedo_glow1_ref"},
                                  {5, {0, 2}, "jedi_starfighter_blasterBolt_ref"},
                                  {5, {0, 2}, "jedi_starfighter_blasterBoltglow_ref"},
                                  {3, {0}, "question_icon"},
                                  {3, {0}, "mouse_glow"},
                                  {3, {0}, "silhouette_icon"},
                                  {3, {0}, "silhouette_icon"},
                                  {0, {0}, "icon_back_green"},
                                  {0, {0}, "icon_back_blue"},
                                  {0, {0}, "icon_back_neutral"},
                                  {0, {0}, "icon_back_gold"},
                                  {0, {0}, "coin_side1"},
                                  {0, {0}, "coin_side2"},
                                  {0, {0}, "coin_side3"},
                                  {0, {0}, "coin_side4"},
                                  {0, {0}, "coin_side5"},
                                  {0, {0}, "coin_side6"},
                                  {0, {0}, "coin_side7"},
                                  {0, {0}, "coin_side8"},
                                  {0, {0}, "coin_side9"},
                                  {0, {0}, "coin_side10"},
                                  {0, {0}, "silver_pan_coin1"},
                                  {0, {0}, "silver_pan_coin2"},
                                  {0, {0}, "silver_pan_coin3"},
                                  {0, {0}, "silver_pan_coin4"},
                                  {0, {0}, "silver_coin1"},
                                  {0, {0}, "silver_coin2"},
                                  {0, {0}, "silver_coin3"},
                                  {0, {0}, "silver_coin4"},
                                  {0, {0}, "gold_pan_coin1"},
                                  {0, {0}, "gold_pan_coin2"},
                                  {0, {0}, "gold_pan_coin3"},
                                  {0, {0}, "gold_pan_coin4"},
                                  {0, {0}, "gold_coin1"},
                                  {0, {0}, "gold_coin2"},
                                  {0, {0}, "gold_coin3"},
                                  {0, {0}, "gold_coin4"},
                                  {0, {0}, "blue_pan_coin1"},
                                  {0, {0}, "blue_pan_coin2"},
                                  {0, {0}, "blue_pan_coin3"},
                                  {0, {0}, "blue_pan_coin4"},
                                  {0, {0}, "blue_coin1"},
                                  {0, {0}, "blue_coin2"},
                                  {0, {0}, "blue_coin3"},
                                  {0, {0}, "blue_coin4"},
                                  {0, {0}, "heart"},
                                  {0, {0}, "flat_heart"},
                                  {0, {0}, "silver_heart"},
                                  {0, {0}, "mini_kit_pickup"},
                                  {0, {0}, "chestglow1"},
                                  {0, {0}, "chestglow2"},
                                  {0, {0}, "itemglow1"},
                                  {0, {0}, "char_pickup"},
                                  {0, {0}, "plop"},
                                  {0, {0}, "power_up_glow"},
                                  {0, {0}, "red_brick"},
                                  {0, {0}, "gold_brick"},
                                  {0, {0}, "info"},
                                  {0, {0}, "purple_coin1"},
                                  {0, {0}, "purple_coin2"},
                                  {0, {0}, "purple_coin3"},
                                  {0, {0}, "purple_coin4"},
                                  {0, {0}, "purple_pan_coin1"},
                                  {0, {0}, "purple_pan_coin2"},
                                  {0, {0}, "purple_pan_coin3"},
                                  {0, {0}, "purple_pan_coin4"},
                                  {0, {0}, "ripple_green"},
                                  {0, {0}, "ripple_green1"},
                                  {0, {0}, "ripple_red"},
                                  {0, {0}, "ripple_red1"},
                                  {0, {0}, "ripple_blue"},
                                  {0, {0}, "ripple_blue1"},
                                  {0, {0}, "ripple_purple"},
                                  {0, {0}, "ripple_purple1"},
                                  {0, {0}, "signalglow1a"},
                                  {0, {0}, "signalglow1b"},
                                  {0, {0}, "transform1a"},
                                  {0, {0}, "transform1b"},
                                  {0, {0}, "Transform1c"},
                                  {0, {0}, "zip_ring"},
                                  {0, {0}, "WhipPlat1"},
                                  {0, {0}, "WhipPlat2"},
                                  {0, {0}, "crate"},
                                  {0, {0}, "moustache"},
                                  {0, {0}, "rocket"},
                                  {0, {0}, "thermal"},
                                  {0, {0}, "thermal_red_off"},
                                  {0, {0}, "thermal_red_on"},
                                  {0, {0}, "bomb_main"},
                                  {0, {0}, "bomb_off"},
                                  {0, {0}, "bomb_red_off"},
                                  {0, {0}, "bomb_red_on"},
                                  {3, {0}, "part_boulder"},
                                  {3, {0}, "pebble_ewok"},
                                  {3, {0}, "photontorpedo_ewok"},
                                  {3, {0}, "photontorpedoglow_ewok"},
                                  {3, {0}, "pebble_wicket"},
                                  {3, {0}, "photontorpedo_wicket"},
                                  {3, {0}, "photontorpedoglow_wicket"},
                                  {3, {0}, "umbrella1"},
                                  {3, {0}, "umbrella2"},
                                  {3, {0}, "parachute"},
                                  {3, {0}, "twoface_coin"},
                                  {0, {0}, "Transform_Gun"},
                                  {0, {0}, "hat_1"},
                                  {0, {0}, "hat_3"},
                                  {0, {0}, "hat_4"},
                                  {0, {0}, "hat_5"},
                                  {0, {0}, "stormTrooperHelmet"},
                                  {0, {0}, "bountyHelmet"},
                                  {0, {0}, "Thuggee"},
                                  {0, {0}, "Brother"},
                                  {0, {0}, "German"},
                                  {0, {0}, "Arab"},
                                  {0, {0}, "C3PO_base"},
                                  {0, {0}, "C3PO_pic"},
                                  {0, {0}, "TC14_pic"},
                                  {0, {0}, "C3PO_static"},
                                  {0, {0}, "C3PO_light_on"},
                                  {0, {0}, "C3PO_light_off"},
                                  {0, {0}, "R2_base"},
                                  {0, {0}, "R2_base1"},
                                  {0, {0}, "R2_pic"},
                                  {0, {0}, "R4_pic"},
                                  {0, {0}, "R2_static"},
                                  {0, {0}, "R2_light_on"},
                                  {0, {0}, "R2_light_off"},
                                  {0, {0}, "Bounty_base"},
                                  {0, {0}, "Bounty_pic"},
                                  {0, {0}, "Bounty_static"},
                                  {0, {0}, "Bounty_light_on"},
                                  {0, {0}, "Bounty_light_off"},
                                  {0, {0}, "Bounty_cam"},
                                  {0, {0}, "Bounty_Target"},
                                  {0, {0}, "Storm_base"},
                                  {0, {0}, "Storm_pic"},
                                  {0, {0}, "Storm_static"},
                                  {0, {0}, "Storm_light_on"},
                                  {0, {0}, "Storm_light_off"},
                                  {0, {0}, "Storm_cam"},
                                  {0, {0}, "Storm_Target"},
                                  {0, {0}, "Hat_machine_base"},
                                  {0, {0}, "Hat_machine_down"},
                                  {0, {0}, "Hat_machine_out"},
                                  {0, {0}, "Hat_machine_on"},
                                  {0, {0}, "Hat_machine_off"},
                                  {0, {0}, "lever_helmet"},
                                  {0, {0}, "Hat_machine_down1"},
                                  {0, {0}, "photon2"},
                                  {0, {0}, "photon1"},
                                  {0, {0}, "zip_flower1"},
                                  {0, {0}, "zip_flower2"},
                                  {0, {0}, "zip_flower3"},
                                  {5, {0}, "FalconGlow"},
                                  {5, {0}, "ATAT_PART_1"},
                                  {1, {0}, "vd"},
                                  {1, {0}, "bvd"},
                                  {1, {0}, "dtf"},
                                  {1, {0}, "ca"},
                                  {1, {0}, "blasterbolt"},
                                  {1, {0}, "blasterglow"},
                                  {3, {0}, "blasterbolt_red"},
                                  {3, {0}, "blasterglow_red"},
                                  {1, {0}, "blasterbolt_blue"},
                                  {1, {0}, "blasterglow_blue"},
                                  {1, {0}, "missile"},
                                  {5, {0}, "arrow"},
                                  {5, {0}, "death_star"},
                                  {5, {0}, "lap1"},
                                  {5, {0}, "lap2"},
                                  {5, {0}, "lap3"},
                                  {0, {0}, "Network_Icon"},
                                  {0, {0}, "Network_Icon_Glow"},
                                  {0, {0}, "joker_base"},
                                  {0, {0}, "joker_ant_1"},
                                  {0, {0}, "joker_ant_2"},
                                  {3, {0}, "skeleton_base"},
                                  {3, {0}, "PistolHan"},
                                  {3, {0}, "blasterBolt_red"},
                                  {3, {0}, "blasterBoltGlow_red"},
                                  {255},
                                  {0}};
char *g_unk0090c098[7] = {"coin", "coin_pause", "vadershadow", "indyarrive", "snakepoly", "watercaustics"};
f32 g_unk0090c0b4 = 0.5f;
char *g_unk0090c0b8[33] = {"arrow",          "blink_01",       "blink_02",      "blink_03",   "coin",          "coin_pause", "control",
                           "ds_esc_intro_1", "ds_esc_intro_2", "ds_1",          "helpmeobi",  "lightening1",   "plasma",     "screen",
                           "Dso_screen",     "anakinbows",     "anakinkilling", "anakinspod", "boost1",        "boost2",     "boost3",
                           "boost4",         "gasganospod",    "helpobi",       "hologram1",  "hologramnoise", "play8",      "quidie",
                           "sebulbaspod",    "sidius",         "crowd",         "snake"};

extern EXTRAMODEL_s *g_unk009363ac;
extern EXTRAMODEL g_unk00936eb0[7];
extern i32 g_unk009c34f8;
extern i32 g_unk00ac73a8;
extern void *g_unk00ad39dc;
void FUN_004159b0(nufpar_s *, void *);

struct CHEATENTRY {
    CHEAT_s *cheat;
    u8 pad04[0x1c - 4];
};

struct CHEATSYSTEM_s {
    CHEATENTRY *entries;
    i32 count;
};

extern CHEATSYSTEM_s *CheatSystem;
extern i32 g_unk00ab0908;
extern void *g_unk00a95818;
extern i16 tNULL;
extern i16 *g_unk00a9581c;
extern i16 *g_unk00a95824;
extern i16 g_unk009cd71c;
extern void *g_unk00a95828;
extern "C" i16 g_unk009cd878;
extern i16 *g_unk00a9582c;
extern i16 g_unk009cd7b8;
extern i16 *g_unk00a95830;
extern i16 g_unk009cd768;
extern i16 *g_unk00a95834;
extern i16 g_unk009c528c;
extern i16 *g_unk00a95838;
extern i16 g_unk009cd74c;
extern void *g_unk00a9583c;
extern i16 g_unk009cd710;
extern i16 *g_unk00a95840;
extern i16 g_unk009cd904;
extern i16 *g_unk00a95844;
extern i16 g_unk009cd6f4;
extern i16 *g_unk00a95848;
extern i16 g_unk009cd738;
extern i16 *g_unk00a9584c;
extern i16 g_unk009cd7bc;
extern i16 *g_unk00a95850;
extern i16 g_unk009cd758;
extern i16 *g_unk00a95854;
extern i16 g_unk009cd870;
extern i16 *g_unk00a95858;
extern i16 g_unk009cd760;
extern i16 *g_unk00a9586c;
extern i16 g_unk009cd770;
extern i16 *g_unk00a95870;
extern i16 g_unk009cd720;
extern i16 *g_unk00a95874;
extern i16 tON;
extern i16 *g_unk00a95878;
extern i16 tOFF;
extern i16 *g_unk00a9587c;
extern i16 g_unk009cd790;
extern i16 *g_unk00a95868;
extern i16 g_unk009cd708;
extern i32 g_unk00967724;
extern i32 g_unk00967728;
extern i32 g_unk0096772c;
extern i32 g_unk00967730;
extern i32 g_unk00960b00;
extern i32 g_unk00960b04;
extern i32 g_unk00960b08;
extern i32 g_unk00960b0c;
extern i32 g_unk00960b10;
extern i32 g_unk00961664;
extern i32 g_unk00965318[];
extern i32 g_unk0096531c;
extern i32 (*g_unk00acd9ac)(void);
i32 GetRandomCoinType();
extern void *g_unk00acd9b0;
void FUN_0048de90(i32, u8 *);
extern void *g_unk00acd9b4;
void FUN_0048ee10(u8 *, i32, i32, f32, f32, f32);

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern i16 temp_xrot;
extern "C" i16 temp_yrot;

extern "C" void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

struct SplashPadView {
    void *pad;
};

struct SplashObjView {
    char pad0[0x80];
    nuvec_s pos80;
    char pad1[0x1e0 - 0x8c];
    f32 f1e0;
    char pad2[0x21c - 0x1e4];
    f32 f21c;
    f32 f220;
    char pad3[0x112c - 0x224];
    SplashPadView *p112c;
};
struct ShadowEd00439fd0;

struct SplashWorldView {
    char pad0[0x138];
    void *debris;
    char pad13c[0x2aec - 0x13c];
    void *burnset;
    char pad3338[0x5284 - 0x2af0];
    ShadowEd00439fd0 *shadow_editor;
};

struct Funlb1x_439_6c0Inner {
    char pad0[0x24];

    struct {
        char pad[0xf0];
        u32 f13c; // 0xf0
    } *c;
};

struct Funlb1x_439_6c0Obj {
    char pad0[0x54];
    Funlb1x_439_6c0Inner *a;
    char pad1[0x80 - 0x58];
    nuvec_s pos;
    char pad2[0xac - 0x8c];
    f32 f0ac;
    char pad3[0x1fc - 0xb0];
    u32 f1fc;
    char pad4[0x257 - 0x200];
    u8 f257;
    char pad5[0x1410 - 0x258];
    u32 f1410;
    char pad6[0x1534 - 0x1414];
    f32 f1534;
    f32 f1538;
    char pad7[0x154c - 0x153c];
    f32 f154c;
};

struct Unk_00434ba0_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    u8 Get();
};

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

f32 Unk_InlineUser_00434a90(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuSinApprox_434b70(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox_434b70(angle + 0x4000);
}

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from lb1 legogame/unk_00434a90.cpp
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_00434b70(f32 *v, f32 a, i32 i) {
    v[0] = NuSinApprox_434b70(i);
    v[1] = NuCosApprox(i);
    NuVec4Set(v, a, a, a, a);
}

u8 Unk_00434ba0_s::Get() {
    return value;
}

i32 DebrisPreCheckCollisions(void *position, f32 radius);

struct Fun4396c0Inner {
    char pad0[0x24];

    struct {
        char pad[0xf0];
        u32 f13c; // 0xf0
    } *c;
};

struct Fun4396c0Obj {
    char pad0[0x54];
    Fun4396c0Inner *a;
    char pad1[0x80 - 0x58];
    nuvec_s pos;
    char pad2[0xac - 0x8c];
    f32 f0ac;
    char pad3[0x1fc - 0xb0];
    u32 f1fc;
    char pad4[0x257 - 0x200];
    u8 f257;
    char pad5[0x1374 - 0x258];
    u32 flags1374_low : 24; // 0x1374
    u32 f1410 : 1;          // 0x1377 bit 0
    u32 flags1374_high : 7;
    char pad6[0x1498 - 0x1378];
    f32 f1534; // 0x1498
    f32 f1538; // 0x149c
    char pad7[0x14b0 - 0x14a0];
    f32 f154c; // 0x14b0
};

i32 CannotKill(struct Obj005dfb50 *obj);
extern "C" i32 Player_HasInvincibility(void *object);
i32 DebrisCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c, i32 context);
i32 DebrisTorusCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);

// from lb1 legogame/unk_004395a0.cpp
void FUN_00434bb0(void) {
    DebrisPreCheckCollisions((char *)GameCam + 0x11c, 50.0f);
    f32 z = 0.0f;
    for (Fun4396c0Obj **pp = (Fun4396c0Obj **)Player; (i32)pp < (i32)(((Fun4396c0Obj **)Player) + 8); pp++) {
        Fun4396c0Obj *p = *pp;
        if (p && (p->f1fc & 0x1000) && p->f257 == 0 && p->f154c <= z && !(p->f1534 > z) && !p->f1410 &&
            CannotKill((struct Obj005dfb50 *)p) == 0 && Player_HasInvincibility(p) == 0 && !(p->a->c->f13c & 0x4008000)) {
            if (DebrisCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
                ObjHitObj(0, (GameObject_s *)p, 1, 0, 0, 1);
            }
            if (DebrisTorusCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
                ObjHitObj(0, (GameObject_s *)p, 1, 0, 0, 1);
            }
        }
    }
}

extern TERRSURFACE_s LayerTypes[17];
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  NUMTX *particle_orientation);
extern "C" f32 FRAMETIME;
extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

// from lb1 legogame/unk_004395a0.cpp
void FUN_00434d40(char *obj) {
    char *world = (char *)WorldInfo_CurrentlyActive();
    if (*(i8 *)(obj + 0x257) != 0 || *(i8 *)(obj + 0x9c5) == 0x2b) {
        return;
    }
    i8 c = *(i8 *)(obj + 0x24f);
    if (c != -1 && (LayerTypes[c].flags & 1) != 0) {
        return;
    }
    if (*(f32 *)(obj + 0x21c) == 2000000.0 || c != 4 || !(*(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220))) {
        return;
    }
    nuvec_s pos;
    f32 amount = *(f32 *)(obj + 0x22c);
    f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50), 0xe7);
    f32 zero = 0.0f;
    if (speed <= zero) {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x58) * 0.5;
    }
    f32 top = *(f32 *)(obj + 0x220);
    if (*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0xdac) == -1) {
        return;
    }
    if (!(speed <= zero)) {
        f32 scale = 1.0f;
        f32 rate = (amount / speed) * 50.0;
        if (rate < zero) {
            rate = zero;
        }
        rate *= scale;
        if (2000000.0 != top) {
            pos.x = *(f32 *)(obj + 0x5c);
            pos.y = *(f32 *)(obj + 0x220);
            pos.z = *(f32 *)(obj + 0x64);
            AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0xdac), (nuvec_s *)&pos,
                                              (i32)rate, FRAMETIME, 0, 0, 0);
            return;
        }
        nuvec_s a;
        nuvec_s b;
        a.x = *(f32 *)(obj + 0x5c);
        a.y = *(f32 *)(obj + 0x21c);
        a.z = *(f32 *)(obj + 0x64);
        if (*(f32 *)(obj + 0x218) != 2000000.0) {
            b.x = *(f32 *)(obj + 0x8c);
            b.y = *(f32 *)(obj + 0x218);
            b.z = *(f32 *)(obj + 0x94);
        } else {
            b = a;
        }
        i32 n = ParticlesPerSecond(rate, FRAMETIME);
        if (n > 0) {
            f64 dx = a.x - b.x;
            f64 dz = a.z - b.z;
            do {
                f32 r = qrand() * (f64)(1.0f / 65535.0f);
                pos.x = dx * r + b.x;
                if (top == 2000000.0) {
                    pos.y = b.y + r * (a.y - b.y);
                } else {
                    pos.y = top;
                }
                pos.z = dz * r + b.z;
                AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0xdac), (nuvec_s *)&pos, 1, 0, 0);
                n--;
            } while (n > 0);
        }
    }
}

struct Object_004350d0 {
    u8 pad0[0x80];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x220 - 0x8c];
    f32 water_height; // 0x220
    u8 pad224[0x1114 - 0x224];
    nupad_s **pad; // 0x1114
};

struct World_004350d0 {
    u8 pad0[0x138];
    struct APIDEBRISSYS_s *debris_sys; // 0x138
};

i32 AddGameDebrisXYZ(struct APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z);
extern "C" void NewBuzzFrames(nupad_s *pad, i32 frames, i32 a);

// from lb1 batman/unk_004395a0.cpp
void FUN_004350d0(Object_004350d0 *obj, nuvec_s *pos) {
    AddGameDebrisXYZ(((World_004350d0 *)WORLD)->debris_sys, 0xd, pos->x, obj->water_height, pos->z);
    GameAudio_PlaySfx(0x55, &obj->collision_position, 0, 0);
    NewRumble(*obj->pad, 0.5f, 0);
    NewBuzzFrames(*obj->pad, 1, 0);
}

struct gameobject_s;
struct EXPLOSION;

struct Explosion_00435170 {
    u8 pad0[0x32];
    u8 b32; // 0x32
};

void FindSlamOrigin(gameobject_s *obj, nuvec_s *start, nuvec_s *end);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00909afc;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);

// from lb1 batman/unk_004395a0.cpp
void FUN_00435170(GameObject_s *obj) {
    nuvec_s pos;
    f32 radius;
    f32 strength;
    i32 flags;
    i32 b;
    FindSlamOrigin((gameobject_s *)obj, &pos, NULL);
    flags = 0x17;
    if ((*(u8 *)((char *)obj + 0x1fc) & 0x80) && Cheat_IsOn(&g_unk00909afc)) {
        radius = 1.0f;
        flags = 0x37;
        b = flags - 0x35;
        strength = 0.5f;
    } else {
        radius = 0.6f;
        b = 1;
        strength = 0.3f;
    }
    Explosion_00435170 *explosion = (Explosion_00435170 *)AddExplosion(&pos, radius, strength, obj, *(i8 *)((char *)obj + 0x12a6), flags);
    if (explosion != NULL) {
        explosion->b32 = b;
    }
}
struct GameObject_s;
struct CHEAT_s;

void PlayFootStepSfx(GameObject_s *object_);

void FUN_00435240(i32 unused, GameObject_s **object) {
    PlayFootStepSfx(*object);
}

struct MtlView435260 {
    u8 pad0[0x40];
    u32 f40;
    u8 pad44[0x70 - 0x44];
    f32 f70;
    u16 s74;
};

numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);

extern "C" void NuMtlUpdate(numtl_s *mtl);

extern "C" void NuMtlDestroy(MtlView435260 *mtl);

extern "C" i32 NuTexRead(char *path, i32 *cursor, void *tex);

extern "C" void InitRippleMtl(char *name, MtlView435260 **out, i32 *cursor, void **tex) {
    char path[0x40] = "stuff\\";
    if (name != NULL) {
        *out = (MtlView435260 *)NuMtlCreateEx3D(1, 1);
        (*out)->f40 &= 0xfffffcff;
        (*out)->f40 &= 0xfffff3ff;
        (*out)->f70 = 1.0f;
        (*out)->f40 = ((*out)->f40 & 0xffff7fff) | 0x4000;
        (*out)->f40 = ((*out)->f40 & 0xfffffff2) | 2;
        (*out)->f40 = ((*out)->f40 & 0xffffffdf) | 0x10;
        (*out)->f40 = ((*out)->f40 & 0xfffeffff) | 0x20000;
        NuStrCat(path, name);
        *cursor = (*cursor + 0xf) & 0xfffffff0;
        (*out)->s74 = (u16)NuTexRead(path, cursor, *tex);
        if ((*out)->s74 == 0) {
            NuMtlDestroy(*out);
            *out = NULL;
        } else {
            NuMtlUpdate((numtl_s *)(*out));
        }
        return;
    }
    *out = NULL;
}

void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16, u16) {
    FindAnglesXY(normal, NULL, NULL);
    NuMtxSetRotationX(matrix, (u16)temp_xrot);
    NuMtxRotateY(matrix, (u16)temp_yrot);
    NuMtxTranslate(matrix, position);
}

struct BurnParams00435430_435430 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStop00435430_435430 {
    char pad0[0x50];
    u32 flags;
};
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;

struct BurnWorld00439fd0 {
    u8 pad0[0x2abc - 0x0];
    void *burnset;
};
struct BURN_SET;
void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time);
extern "C" NUCAMERA global_camera;
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);
i32 Players_AveragePos(struct nuvec_s *position, SOCKPOSITION *socket_position);

struct Light00435430_435430 {
    char pad0[4];
    u8 enabled;
};

extern "C" nulight_s *PCShadowCurrentLight;
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);

struct ShadowEd00439fd0 {
    char pad0[0x28];
    f32 c0, c1, c2;
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowWorld_s {
    u8 pad0[0x12c - 0x0];
    ShadowLevel_s *current_level;
    ShadowArea_s *area;
    u8 pad134[0x5214 - 0x134];
    ShadowEditor_s *shadow_editor;
};

void UpdateShadowFlag(void);

// from lb1 gameapi/lighting_unk.cpp
void FUN_00435430(void *view) {
    BurnParams00435430_435430 parameters;
    nuvec_s average;
    parameters.enabled = 0;
    memset(&parameters.w1, 0, 0x50);
    if (((CutStop00435430_435430 *)g_unk00ace880 == NULL || (((CutStop00435430_435430 *)g_unk00ace880)->flags & 0x80) == 0) &&
        ((BurnWorld00439fd0 *)WORLD)->burnset != NULL) {
        edrtlCalculateBurnoutEx((struct BURN_SET *)(((BurnWorld00439fd0 *)WORLD)->burnset), (BURN_PARAMETERS *)&parameters,
                                (nuvec_s *)(((char *)(NUVEC *)&global_camera.mtx.m30)), FRAMETIME);
    }
    if (parameters.intensity > 0.0f) {
        Unk_SetPostBlock(view, (BURN_PARAMETERS *)&parameters);
    }
    if ((Players_AveragePos(&average, NULL) != 0 || netclient != 0) && ((Light00435430_435430 *)PCShadowCurrentLight)->enabled != 0) {
        NuRndrSetShadowCoefficient(0, ((ShadowEd00439fd0 *)((ShadowWorld_s *)WORLD)->shadow_editor)->c0);
        NuRndrSetShadowCoefficient(1, ((ShadowEd00439fd0 *)((ShadowWorld_s *)WORLD)->shadow_editor)->c1);
        NuRndrSetShadowCoefficient(2, ((ShadowEd00439fd0 *)((ShadowWorld_s *)WORLD)->shadow_editor)->c2);
        UpdateShadowFlag();
    }
}

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x1dc - 0x17e];
    i8 defined_locators[0x10];  // 0x1dc
    i8 weapon_locator[4];       // 0x1ec
    i8 weapon_shoot_locator[4]; // 0x1f0
    i8 streak_joints[4][2];     // 0x1f4
    i8 hand_locators[2];        // 0x1fc
    i8 grapple_locator[2];      // 0x1fe
    i8 shield_locator;          // 0x200
    i8 head_locator;            // 0x201
    i8 collision_locator;       // 0x202
    i8 thingy_locator;          // 0x203
    i8 helmet_locator;          // 0x204
    i8 hat_locator;             // 0x205
    i8 throw_locator;           // 0x206
    i8 ride_locator;            // 0x207
    i8 poo_locator;             // 0x208
    u8 pad209[0x220 - 0x209];
    i8 place_locator; // 0x220

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x221

    u8 wheel_pivot;    // 0x222
    u8 pad223;         // 0x223
    u8 phobias;        // 0x224
    u8 chatter_delay;  // 0x225
    i8 security_guard; // 0x226
    u8 layer_count;    // 0x227
};
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

extern "C" void VecRotateAxis(nuvec_s *vector, u16 angle, nuvec_s *axis);
struct RIPPLE_SET;
union RIPPLECOLOR;
void AddRipple(struct RIPPLE_SET *set, NUMTX *matrix, f32 size, f32 growth, f32 lifetime, f32 delay, RIPPLECOLOR start_color,
               RIPPLECOLOR end_color, i32 flags, void *material, NUVEC *velocity);
extern RIPPLE_SET *g_unk009bbccc;

union RIPPLECOLOR {
    u8 rgba[4];
    u32 value;
};

struct RIPPLEEFFECT_s {
    RIPPLECOLOR start_color; // 0x00
    RIPPLECOLOR end_color;   // 0x04
    f32 lifetime;            // 0x08
    f32 initial_size;        // 0x0c
    f32 end_size;            // 0x10
    char texture_name[0x10]; // 0x14
    void *material;          // 0x24
};

extern "C" f32 NuFsqrt(f32 f);
extern f32 g_unk0090d3a8;
extern f32 g_unk0090d3ac;
extern f32 g_unk0090d3b0;

// from lb1 batman/unk_004395a0.cpp
void FUN_00435570(GameObject_s *obj) {
    GameObject_s *object = obj;
    NUVEC position;
    NUVEC normal;
    NUVEC seed;
    NUVEC velocity;
    NUMTX matrix;
    if (WORLD->ripple_effects == NULL || object->b257 != 0) {
        return;
    }
    if (object->contact_count == 1) {
        if (object->contact_material[0] == 0xd || object->contact_material[0] == 0xc) {
            f32 rate = ((struct GAMEPAD_s *)object->p112c)->input_magnitude /
                       ((struct CHARACTERDATA *)object->p54)->game_character->run_speed * g_unk0090d3b0;
            if (rate < 0.5f) {
                rate = 0.5f;
            }
            i32 count = ParticlesPerSecond(rate, FRAMETIME);
            if (count > 0) {
                position = object->contact_position;
                normal = object->contact_normal;
                BuildRippleMtx(&matrix, &normal, &position, 0, 0);
                seed = normal;
                seed.x = FRAMETIME * seed.x;
                seed.y = FRAMETIME * seed.y;
                seed.z = FRAMETIME * seed.z;
                f32 swap_y = seed.y;
                seed.y = -seed.z;
                f32 swap_x = seed.x;
                seed.x = swap_y;
                seed.z = -swap_x;
                for (i32 i = 0; i < count; ++i) {
                    u16 angle = (u16)qrand();
                    velocity = seed;
                    VecRotateAxis(&velocity, angle, &normal);
                    AddRipple(g_unk009bbccc, &matrix, WORLD->ripple_effects[WORLD->sabre_ripple_effect].initial_size,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].end_size,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].lifetime, 0.0f,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].start_color,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].end_color, 15,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].material, &velocity);
                }
            }
            // The position stays unwritten when no particles are emitted.
            if (object->ripple_sfx_timer <= 0.0f) {
                PlaySfx("SabFField", &position);
                object->ripple_sfx_timer = g_unk0090d3ac;
            }
        }
        if (object->ripple_sfx_timer > 0.0f) {
            object->ripple_sfx_timer -= FRAMETIME;
        }
    } else {
        if (object->intersects_water == 0 || object->b254 == 0) {
            return;
        }
        f32 speed = NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z) /
                    ((struct CHARACTERDATA *)object->p54)->game_character->run_speed;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        f32 rate = speed * 7.5;
        if (rate < 1.0f) {
            rate = 1.0f;
        }
        i32 count = ParticlesPerSecond(rate, FRAMETIME);
        if (count <= 0) {
            return;
        }
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        BuildRippleMtx(&matrix, &v010, &position, 0, 0);
        for (i32 i = 0; i < count; ++i) {
            f32 size;
            f32 growth;
            matrix.m30 = (qrand() * (f64)(1.0f / 65535.0f) - 0.5) * g_unk0090d3a8 + object->v80.x;
            matrix.m31 = object->f220 + (f64)0.001f;
            matrix.m32 = (qrand() * (f64)(1.0f / 65535.0f) - 0.5) * g_unk0090d3a8 + object->v80.z;
            f32 offset = object->radius * 0.75 * speed;
            matrix.m30 += NuSinApprox(object->u246) * offset;
            matrix.m32 += NuCosApprox(object->u246) * offset;
            size = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 0.0) * object->radius;
            if (size < (f64)0.2f) {
                size = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + (f64)0.15f;
            }
            growth = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.25) * object->radius;
            if (growth < 0.3f) {
                growth = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + 0.25;
            }
            AddRipple(g_unk009bbccc, &matrix, size, growth, WORLD->ripple_effects[(*(i32 *)&WORLD->ripple_effect_indices)].lifetime, 0.0f,
                      WORLD->ripple_effects[(*(i32 *)&WORLD->ripple_effect_indices)].start_color,
                      WORLD->ripple_effects[(*(i32 *)&WORLD->ripple_effect_indices)].end_color, 7,
                      WORLD->ripple_effects[(*(i32 *)&WORLD->ripple_effect_indices)].material, NULL);
        }
    }
}

struct BurnParams00435430 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStop00435430 {
    char pad0[0x50];
    u32 flags;
};
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;

struct BURN_SET;
void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time);
extern "C" NUCAMERA global_camera;
extern "C" f32 FRAMETIME;
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);
i32 Players_AveragePos(struct nuvec_s *position, SOCKPOSITION *socket_position);

struct Light00435430 {
    char pad0[4];
    u8 enabled;
};

extern "C" nulight_s *PCShadowCurrentLight;
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);

void UpdateShadowFlag(void);

// from lb1 legogame/unk_004395a0.cpp
void Unk_00435c00(void) {
}

extern "C" i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

struct BurnParamslb1x00439fd0 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStoplb1x00439fd0 {
    char pad0[0x50];
    u32 flags;
};

struct Lightlb1x00439fd0 {
    char pad0[4];
    u8 enabled;
};

// 0x28 bytes, the array at world+0x4808
union RippleColorlb1x0043a110 {
    u32 value;

    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };
};

struct RippleType0043a110 {
    RippleColorlb1x0043a110 start_color;
    RippleColorlb1x0043a110 end_color;
    f32 lifetime;
    f32 initial_size;
    f32 end_size;
    char pad14[0x24 - 0x14];
    void *material;
};

struct World0043a110 {
    u8 pad0[0x47d4 - 0x0];
    RippleType0043a110 *ripple_effects;
    i32 ripple_effect_count;

    union {
        struct {
            i32 water_ripple_effect;
            i32 sabre_ripple_effect;
        };

        i32 ripple_effect_of_type[2];
    };
};

struct Objlb1x0043a110 {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0xb0];
            f32 run_speed;
        } *game_character;
    } *character_data;

    char pad58[0x68 - 0x58];
    nuvec_s velocity;
    char pad74[0x80 - 0x74];
    nuvec_s collision_position;
    char pad8c[0x1dc - 0x8c];
    f32 bounds_radius;
    char pad1e0[0x220 - 0x1e0];
    f32 water_height;
    char pad224[0x246 - 0x224];
    u16 angle;
    char pad248[0x253 - 0x248];
    u8 water_intersects;
    u8 model_draw_result;
    char pad255[0x257 - 0x255];
    u8 dead;
    char pad258[0x8a8 - 0x258];
    nuvec_s contact_position;
    nuvec_s contact_normal;
    u8 contact_material;
    char pad8c1[0x112c - 0x8c1];

    struct {
        char pad0[0x28];
        f32 input_magnitude;
    } *pad;

    char pad1130[0x15c0 - 0x1130];
    u8 contact_count;
};
