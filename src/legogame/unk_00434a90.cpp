// legogame/unk_00434a90.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"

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
// GLOBAL: LEGOINDY 0x00933024
extern GAMECAMERA *GameCam;

#include <stddef.h>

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

void ReCalculateCompletionPoints(void);
// GLOBAL: LEGOINDY 0x00ad1da0
extern struct EPISODESAVE_s *EpisodeSave;

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOINDY 0x00431af0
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

// GLOBAL: LEGOINDY 0x009b5608
extern i32 g_unklb1x009c5a64;
struct SplashWorldView;

struct BLOWUPOBJ_s {
    char pad0[0x54];

    struct {
        char pad0[0x3c];
        f32 model_scale;
    } *character_data;

    char pad58[0xa8 - 0x58];
    f32 origin_scale;
    char padac[0x152c - 0xac];
    f32 collision_scale;
    char pad1530[0x1560 - 0x1530];
    f32 collision_scale_override;
};
struct GameObject_s;

// FUNCTION: LEGOINDY 0x00431fc0
void FUN_00431fc0() {
    g_unklb1x009c5a64 = 0;
}

// FUNCTION: LEGOINDY 0x00431fd0
i32 Unk_00431fd0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00431fe0
i32 Unk_00431fe0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00431ff0
i32 Unk_00431ff0(void) {
    return 0;
}
struct nuvec_s;

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOINDY 0x004323e0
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

// FUNCTION: LEGOINDY 0x00432480
void Unk00432480(void) {
}

// GLOBAL: LEGOINDY 0x00936660
extern i32 g_unk00936660;

// FUNCTION: LEGOINDY 0x00432490
i32 Unk_00432490(void) {
    return g_unk00936660;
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

void ReCalculateCompletionPoints();

void FUN_005f4a20();

// FUNCTION: LEGOINDY 0x00432570
void FUN_00432570() {
    if (g_unk00936660 != 0) {
        FUN_005f4a20();
    }
}

// only the fields this file uses
struct LEVELDATA {
    u8 pad00[0x60];
    i16 title_text_id; // 0x60
    u8 pad62[2];
    u32 flags; // 0x64
    u8 pad68[0xaa - 0x68];
    i8 episode;    // 0xaa
    i8 area_index; // 0xab
    u8 padac[0xd8 - 0xac];
    u8 area_level_index; // 0xd8
    u8 padd9[0xdd - 0xd9];
    u8 reflection_range; // 0xdd
    u8 raycast_step;     // 0xde
    u8 paddf[0x150 - 0xdf];
};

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

struct CHEATENTRY {
    CHEAT_s *cheat;
    u8 pad04[0x1c - 4];
};

struct CHEATSYSTEM_s {
    CHEATENTRY *entries;
    i32 count;
};

// from saga-pc legogame/game_deb.cpp (exact there, same size)
// GLOBAL: LEGOINDY 0x00a9af94
extern i16 temp_xrot;
// GLOBAL: LEGOINDY 0x00aaaf98
extern i16 temp_yrot;

void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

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
        char pad[0x13c];
        u32 f13c;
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

// FUNCTION: LEGOINDY 0x00434a90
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

// FUNCTION: LEGOINDY 0x00434b50
static f32 NuCosApprox(i32 angle) {
    return NuSinApprox_434b70(angle + 0x4000);
}

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from lb1 legogame/unk_00434a90.cpp
// FUNCTION: LEGOINDY 0x00434b70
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

// FUNCTION: LEGOINDY 0x00434ba0
u8 Unk_00434ba0_s::Get() {
    return value;
}
struct GameObject_s;
struct CHEAT_s;

void PlayFootStepSfx(GameObject_s *object_);

// FUNCTION: LEGOINDY 0x00435240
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

void NuMtlUpdate(numtl_s *mtl);

void NuMtlDestroy(MtlView435260 *mtl);

i32 NuTexRead(char *path, i32 *cursor, void *tex);

// FUNCTION: LEGOINDY 0x00435260
void MaterialCreateFromName(char *name, MtlView435260 **out, i32 *cursor, void **tex) {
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

// FUNCTION: LEGOINDY 0x004353e0
void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16, u16) {
    FindAnglesXY(normal, NULL, NULL);
    NuMtxSetRotationX(matrix, (u16)temp_xrot);
    NuMtxRotateY(matrix, (u16)temp_yrot);
    NuMtxTranslate(matrix, position);
}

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

struct ShadowEd00439fd0 {
    char pad0[0x28];
    f32 c0, c1, c2;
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
    char pad0[0x4808];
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
