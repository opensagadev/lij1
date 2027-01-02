// legogame/unk_00434a90.cpp: ported from lb1.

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

extern "C" GAMECAMERA *GameCam;

#include <exception>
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

struct GameObject_s;
extern "C" GameObject_s *Player[8];

extern "C" void NewRumble(struct nupad_s *pad, float strength, i32);
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);

extern "C" GAMECAMERA *GameCam;
struct GameObject_s;
extern "C" i32 netclient;
extern "C" i32 netclient;
struct nuvec_s;
struct GameObject_s;
struct WORLDINFO_s;
struct gameobject_s;
struct numtx_s;
struct nuvec_s;
union variptr_u;
struct GAMEAUDIO;

struct BOLTTYPE_s { // size 0xa8
    u8 pad0[0x28 - 0x0];
    i16 object_ids[2]; // 0x28
    u8 pad2c[0xa8 - 0x2c];
};

extern "C" {
    extern i32 HubCompletionPoints;
    extern i32 EPISODECOUNT;
    extern i32 StartupGameFlag0;
    extern i32 StartupGameFlag1;
    extern variptr_u permbuffer_ptr;
    extern variptr_u permbuffer_end;
    extern BOLTTYPE_s GlobalBoltType[49];
    extern nuvec_s v000;
    void GameAudio_Init(GAMEAUDIO *audio);
}

extern "C" {
    i32 Hub_PanelBusy(void);
    extern i32 g_unk00916020;
    extern f32 TextScaleX;
    extern f32 TextScaleY;
    extern i32 (*GizBuildit_AutoBuildPosFn)(void *, struct nuvec_s *, struct nuvec_s *, u16 *);
    extern f32 CombatReactionHorizontalScale;
    extern f32 CombatReactionVerticalScale;
    extern f32 REDBRICKPOS2X;
    extern f32 REDBRICKPOS2Y;
    extern i32 LEGOCAMMODE_DOORCUT;
    extern i32 LEGOCAMMODE_OBSTACLE;
    extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
    extern i32 LEGOTHINGSSCENE_TER_SPINARM;
    extern i16 GizSpinnerGDeb_Fail[3];
    extern i32 g_unk00933c14;
    extern i32 ZipUpWallShuffleContext;
    extern i32 LEGOCONTEXT_COMBO;
    extern i32 LEGOCONTEXT_PUSH;
    extern i32 LEGOCONTEXT_WEAPONIN;
    extern i32 LEGOCONTEXT_WEAPONOUT;
    extern i32 ZipUpLandCombatRollContext;
    extern i32 LEGOCONTEXT_SPECIALMOVE_ATTACKER;
    extern i16 LEGOACT_IDLE;
    extern i16 LEGOACT_WALK;
    extern i16 LEGOACT_MAGNET_WALK_METAL;
    extern i32 LEGOMENU_NEWGAME;
    extern i32 LEGOMENU_CREDITS;
    extern i32 g_unk009361d0;
    extern i32 g_unk00936948;
    extern i32 PushBlockHintId;
    extern f32 CUTSUBTITLEDEFAULT_Y;
    extern f32 CUTSUBTITLEDEFAULT_SCALEX;
    extern f32 CUTSUBTITLEDEFAULT_SCALEY;
    extern i32 TrooperGameDebris[4];
    extern i32 StartupGameFlag1;
    extern i32 ForcePush_SuperMindTrick;
    extern i16 tUNKNOWN;
    extern i16 g_unk009c50d0;
    extern i16 dat_00880728;
    extern i16 g_unk009c5228;
    extern i16 tON;
    extern i16 tOFF;
    extern variptr_u permbuffer_end;
    extern void *SetSoundFadeDistCallBackFn;
    extern i32 (*GameAudio_ActionMusicFn)(void);
    extern i32 (*CheckMusicOtherFn)(void);
    extern i32 (*MatrixReflection_CanOverrideFn)(void);
    extern void *PauseGame_ExtraCodeFn;
    extern void *Game_100PercentFn;
    extern void *Game_AllGoldBricksFn;
    extern i32 g_unk00aae220;
    extern void *SetPlayerControlFn;
    extern void *FindSlamOrigin_UseCPosFn;
    extern i32 RenderBackdropBlack;
    extern void *GizBuildIt_FinishFn;
    extern void *GizmoPickups_Collide2DFn;
}

extern "C" BOLTTYPE_s GlobalBoltType[49];

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern i16 temp_xrot;

extern "C" i16 temp_yrot;

extern "C" void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

struct ShadowEd00439fd0;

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

extern "C" f32 NuFsqrt(f32 f);

struct RIPPLEEFFECT_s {
    RIPPLECOLOR start_color; // 0x00
    RIPPLECOLOR end_color;   // 0x04
    f32 lifetime;            // 0x08
    f32 initial_size;        // 0x0c
    f32 end_size;            // 0x10
    char texture_name[0x10]; // 0x14
    void *material;          // 0x24
};

f32 g_unk0090d3a8 = 0.15f;
f32 g_unk0090d3ac = 0.5f;
f32 g_unk0090d3b0 = 1e+02f;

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

struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;
struct BURN_SET;

void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time);

extern "C" NUCAMERA global_camera;
extern "C" f32 FRAMETIME;

void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);
i32 Players_AveragePos(struct nuvec_s *position, SOCKPOSITION *socket_position);

extern "C" nulight_s *PCShadowCurrentLight;

extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);
void UpdateShadowFlag(void);

// from lb1 legogame/unk_004395a0.cpp
void Unk_00435c00(void) {
}
