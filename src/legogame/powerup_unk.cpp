// legogame/powerup_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>

static f32 NuFdiv(f32 a, f32 b);
// GLOBAL: LEGOINDY 0x00ad1758
extern f32 AreaPickupScale;
// GLOBAL: LEGOINDY 0x0099d6fc
extern struct nuvec_s g_unk0099d6fc;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00acc6cc
extern i32 VehicleArea;

// FUNCTION: LEGOINDY 0x00489870
void FUN_00489870(char *world, nuvec_s *pos) {
    if (VehicleArea == 0) {
        if (ParticlesPerSecond(10.0f, FRAMETIME) > 0) {
            AddGameDebris((APIDEBRISSYS_s *)(*(void **)(world + 0x138)), g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], pos);
        }
    }
}

extern WORLDINFO_s *WORLD;
#include "lb1/nu2api/numath/numtx_api.h"
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOINDY 0x00918a60
extern f32 g_unklb1x00943814, STATSPOSY;

f32 FUN_004dcc60(i32 index);

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *m);

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x00489900
void Pup_UpdatePowerUp(char *world, char *pickup) {
    FUN_00489870(world, (nuvec_s *)(pickup + 8));
    PlaySfx("Grv_GuardWeaponLp", (nuvec_s *)(pickup + 8));
}

// from saga-pc legogame/gizmopickup.cpp (PowerUp_UpdateMsg)
// FUNCTION: LEGOINDY 0x00489930
static void FUN_00489930(void *message) {
    *(u16 *)((char *)message + 0xe2) = (u16)(i32)(*(u16 *)((char *)message + 0xe2) + 16384.0 * FRAMETIME);
    if (*(i8 *)((char *)message + 0x101) == 0 || *(i8 *)((char *)message + 0x101) == 1) {
        *(f32 *)((char *)message + 0x8c) = FUN_004dcc60(*(i8 *)((char *)message + 0x101)) + STATSPOSY;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x0048b910(i32 flag) {
    nuvec_s v;
    ADDGAMEMSG msg;
    v.x = flag ? g_unklb1x00943814 : -g_unklb1x00943814;
    v.y = FUN_004dcc60(flag) + STATSPOSY;
    WORLDINFO_s *w = WORLD;
    msg = AddGameMsg_Default;
    v.z = 1.0f;
    *(i16 *)((char *)&msg + 0x26) = 0x23;
    msg.special = (nuhspecial_s *)&w->lev_objs[0x23].special;
    msg.scale = 0.6f;
    msg.target_scale = 0.0f;
    msg.duration = 0.3f;
    msg.position = &v;
    msg.flags = 0x20;
    AddGameMsg(&msg);
}

int FindGameMsgs(int type, int unused, int clear, int player, struct GAMEMESSAGE_s *exclude, struct GAMEMESSAGE_s **out);

// from saga-pc legogame/gizmopickup.cpp (PowerUp_EndMsg)
// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x0048b9d0(void *message) {
    GameAudio_PlaySfx(0x39, 0, 0, 0);
    if (FindGameMsgs(7, 0, 0, *(i8 *)((char *)message + 0x101), (GAMEMESSAGE_s *)message, 0)) {
        FUN_lb1x0048b910(*(i8 *)((char *)message + 0x101));
    }
}

extern i32 ONEPLAYERPOWERUPS;
extern f32 g_unklb1x009437d4;
extern i16 g_unklb1x009c8f2c[];

u16 FUN_lb1x005a28f0(struct Unklb1x_5a2_8f0 *camera);

i32 RotDiff(u16 current, u16 target);
struct nupad_s;

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

void Cheat_StartPowerUp(nuvec_s *position, GameObject_s *object);

static void FUN_lb1x0048b9d0(void *);

// from saga-pc legogame/gizmopickup.cpp
// Not paired with a LIJ1 address: the functions here need it.
void FUN_00489ae0(char *object, nuvec_s *position, u16 rotation, i32 flags) {
    nuvec_s target;
    ADDGAMEMSG msg;
    u16 panel_rotation;
    if (object == 0 || (*(i8 *)(object + 0x24c) != 0 && *(i8 *)(object + 0x24c) != 1)) {
        return;
    }
    if (ONEPLAYERPOWERUPS != 0) {
        panel_rotation = (u16)(rotation - RotDiff(0, FUN_lb1x005a28f0(0)));
        target.x = *(i8 *)(object + 0x24c) != 0 ? g_unklb1x00943814 : -g_unklb1x00943814;
        target.y = FUN_004dcc60(*(i8 *)(object + 0x24c)) + STATSPOSY;
        target.z = 1.0f;
        if (*(f32 *)(object + 0x1278) > 0.0f) {
            FUN_lb1x0048b910(*(i8 *)(object + 0x24c));
        }
        msg = AddGameMsg_Default;
        *(i16 *)((char *)&msg + 0x26) = 0xb2;
        msg.special = (nuhspecial_s *)&WORLD->lev_objs[0xb2].special;
        msg.scale = AreaPickupScale;
        msg.target_scale = g_unklb1x009437d4;
        msg.position = position;
        msg.duration = 1.0f;
        msg.target_position = &target;
        *(void **)((char *)&msg + 0x3c) = (void *)FUN_00489930;
        *(void **)((char *)&msg + 0x48) = (void *)FUN_lb1x0048b9d0;
        *(u8 *)((char *)&msg + 0x4d) = 1;
        msg.flags = 0x2112d;
        *(u8 *)((char *)&msg + 0x4c) = *(u8 *)(object + 0x24c);
        *(u8 *)((char *)&msg + 0x4e) = 7;
        char *queued = (char *)AddGameMsg(&msg);
        if (queued != 0) {
            *(u16 *)(queued + 0xe2) = panel_rotation;
            g_unklb1x009c8f2c[*(i8 *)(object + 0x24c)] = panel_rotation;
        }
    }
    Cheat_StartPowerUp(position, (GameObject_s *)object);
    NewRumble(**(nupad_s ***)(object + 0x112c), 1.0f, 0);
    NewBuzz(**(nupad_s ***)(object + 0x112c), 0.2f, 0);
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x00489ce0
void Pup_CollectPowerUp(void *world, char *pickup, i32 type, char *object, i32 flags) {
    FUN_00489ae0(object, (nuvec_s *)(pickup + 8), *(u16 *)(pickup + 0x26), flags);
}

struct Unklb1x0048d210Obj {
    char pad0[0x100];
    f32 f100;
    char pad104[0x148 - 0x104];
    u32 flags148;
    char pad14c[4];
    char special150[4];
};

extern WORLDINFO_s *WORLD;

struct Unk489f20Tbl {
    char pad0[8];
    i32 *ids;
};

struct Unklb1x_48b_f70Msg {
    char pad0[0xdc];
    u32 score;
    char pade0[0xe6 - 0xe0];
    u16 icon;
    char pade8[0x101 - 0xe8];
    i8 player_index;
};

struct Unklb1x_48b_f70Packet {
    u32 coins;
    f32 scale;
    i16 last_coin;
};

struct Unklb1x_48b_f70Obj {
    char pad0[0xb88];
    Unklb1x_48b_f70Packet *packet;
};

void PlaySfx(char *name, nuvec_s *position);

struct CoinPickupType {
    i16 first_model_id;
    u16 score;
    char pad4[56];
};

struct CoinPlayerView {
    char pad0[0x1fc];
    u8 flags_1fc;
};

struct CoinMultPacket {
    char pad0[0xa];
    u8 multiplier;
};

struct CoinObjView {
    char pad0[0x24c];
    i8 player_index;
    char pad24d[0xb88 - 0x24d];
    CoinMultPacket *packet;
};

void NewBuzz(void *pad, f32 duration, i32 mode);

void PlaySfx(char *name, nuvec_s *position);

struct Unklb1x_48c_ae0Piece {
    char name[8];
    i16 level;
    i16 pad;
};

f32 NuFmod(f32 a, f32 b);

i32 RotDiff(u16 current, u16 target);

struct CoinPartViewImpact {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0x142 - 0x8c];
    i16 part_id; // 0x142
};

GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                    i32 animation, i32 character_id, i32 player_index, f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));

f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legogame/gizmopickup.cpp (PartMove_VehiclePickup)
typedef struct AREADATA_s {
    char dir[0x40];           // 0x00
    char file[0x20];          // 0x40
    i16 levels[0xe];          // 0x60, level ids into LDataList
    u32 flags;                // 0x7c, bit 0x40: keep area models in cutscenes
    f32 object_scale;         // 0x80, ScaleGameObject's radius multiplier
    u8 index;                 // 0x84
    u8 level_count;           // 0x85
    u8 pad86[0x8c - 0x86];    // 0x86
    u16 challenge_trial_time; // 0x8c
    u8 episode_index;         // 0x8e, set by InitGameAfterConfig
    u8 area_index;            // 0x8f, its place in that episode
    u8 pad90[0x92 - 0x90];    // 0x90
    i16 minikit_id;           // 0x92
    u8 pad94[0x98 - 0x94];    // 0x94
    i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
    u8 pada0[0xbc - 0xa0];    // 0xa0
} AREADATA;

extern f32 g_unk00910d24;

void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation);

// from lb1 legogame/powerup_unk.cpp
// FUNCTION: LEGOINDY 0x00489f20
static void FUN_00489f20(i32 index, nuvec_s *position) {
    i32 effect = ((Unk489f20Tbl *)WORLD->p138)->ids[index * 5];
    i32 count;
    if (effect == -1) {
        return;
    }
    count = ParticlesPerSecond(WORLD->area != NULL && (WORLD->area->flags & 0x104) == 4 ? g_unk00910d24 * 0.5 : g_unk00910d24, FRAMETIME);
    if (count > 0) {
        AddVariableShotDebrisEffect(effect, position, count, 0, 0);
    }
}

void Unk_InlineUser_00489f20(i32 index, nuvec_s *position) {
    FUN_00489f20(index, position);
}

struct GizmoPickup_489fd0 {
    u8 pad00[8];
    nuvec_s position; // 0x08
    u8 pad14[3];
    u8 flags; // 0x17, 0x10 = drawn, 0x20 = visible
};

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x00489fd0
void Pup_UpdateBlueCoin(WORLDINFO_s *world, GizmoPickup_489fd0 *pickup) {
    if ((pickup->flags & 0x10) != 0 && (pickup->flags & 0x20) != 0) {
        FUN_00489f20(56, &pickup->position);
    }
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x0048a000
void Pup_UpdatePurpleCoin(WORLDINFO_s *world, GizmoPickup_489fd0 *pickup) {
    if ((pickup->flags & 0x10) != 0 && (pickup->flags & 0x20) != 0) {
        FUN_00489f20(57, &pickup->position);
    }
}

// FUNCTION: LEGOINDY 0x0048af20
void FUN_0048af20(PART_s *part, f32 timestep) {
    f32 gain;
    if (*(f32 *)((char *)part + 0x104) == 0.0f) {
        gain = 0.0f;
    } else {
        gain = 1.0f - NuFdiv(*(f32 *)((char *)part + 0xfc), *(f32 *)((char *)part + 0x104));
    }
    if (gain <= 0.0f) {
        part->flags148 |= 2;
        if (part->stop_callback != NULL) {
            part->stop_callback(part);
        }
        return;
    }
    GameObject_s *object = FindNearestGameObject(&part->pos, NULL, 0, 0.0f, 0.0f, -1, -1, 99, NULL, 0, NULL);
    if (object != NULL) {
        f32 target = (f32)((f64)(*(f32 *)((char *)object + 0x84) - part->pos.y) * 3.0);
        part->v80.y = SeekValF(part->v80.y, target, 3.0f);
    }
    part->pos.x += part->v80.x * gain * FRAMETIME;
    part->pos.y += part->v80.y * gain * FRAMETIME;
    part->pos.z += part->v80.z * gain * FRAMETIME;
}

struct Unk48d2c0Add {
    u32 pad0;
    void *matrix;
    void *velocity;
    u32 padc[(0x14 - 0xc) / 4];
    f32 f14;
    f32 f18;
    f32 gravity;
    u32 pad20;
    void *special;
    i32 f28;
    u32 flags;
    u32 f30;
    u32 f34;
    u32 pad38;
    void *f3c;
    void *f40;
    u32 pad44[(0x4c - 0x44) / 4];
    u32 f4c;
    void *f50;
    u32 f54;
    void *f58;
    u32 pad5c[(0x98 - 0x5c) / 4];
    f32 f98;
    f32 time_step;
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fade_time;
    u32 padb8[(0xd0 - 0xb8) / 4];
    f32 fd0;
    u32 padd4;
};
struct PART_s;

// FUNCTION: LEGOINDY 0x0048b4f0
void AddOffsetToVec80(char *obj) {
    struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
    NuVecAdd(v, &g_unk0099d6fc, v);
}
struct numtx_s;
struct PART_s;

// The early returns are written as !(mag >= lo) / !(vol > 0.0f): the
// NaN-aware `test ah, 0x41/5; jp` forms.
// FUNCTION: LEGOINDY 0x0048b6c0
void PowerUp_ImpactPart(PART_s *part) {
    f32 lo = AreaPickupScale * 0.1f;
    f32 hi = AreaPickupScale * 2.5f;
    f32 mag = NuVecMag(&part->v80);
    f32 vol;
    if (mag >= hi) {
        vol = 1.0f;
    } else {
        if (!(mag >= lo)) {
            return;
        }
        vol = (mag - lo) / (hi - lo);
        if (!(vol > 0.0f)) {
            return;
        }
    }
    PlaySfxAndSetVolume("Gungan_BlueOrbBounce", &part->pos, vol);
}

// GLOBAL: LEGOINDY 0x00910f80
extern u8 CoinTab[4];

struct Unk0048be00Obj {
    char pad0[0x16];
    u8 v16;
    char pad17[0x25 - 0x17];
    u8 v25;
};

struct Unk0048b790Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x13e - 0x3c];
    u16 f13e;
};

// FUNCTION: LEGOINDY 0x0048b790
void FUN_0048b790(Unk0048b790Obj *o) {
    nuvec_s pos = o->pos;
    o->f13e = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    NuMtxSetRotationY((numtx_s *)o, o->f13e);
    NuMtxTranslate((numtx_s *)o, &pos);
    FUN_00489870((char *)WorldInfo_CurrentlyActive(), &pos);
    PlaySfx("Grv_GuardWeaponLp", &pos);
}

u32 GizmoPickups_TotalScore(void *world);

u32 GizmoBlowups_TotalScore(void *world);

u32 GizBuildIts_TotalScore(void *world);

u32 GizForce_TotalScore(void *world);

i32 FUN_005aa920(void *world);

i32 GizTurrets_TotalScore(void *world);

i32 FUN_00445de0(void);

// FUNCTION: LEGOINDY 0x0048ba90
i32 FUN_0048ba90(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5, i32 *o6, i32 *o7) {
    i32 total = GizmoPickups_TotalScore(world);
    if (o1) {
        *o1 = total;
    }
    i32 v = GizmoBlowups_TotalScore(world);
    total += v;
    if (o2) {
        *o2 = v;
    }
    v = GizBuildIts_TotalScore(world);
    total += v;
    if (o3) {
        *o3 = v;
    }
    v = GizForce_TotalScore(world);
    total += v;
    if (o4) {
        *o4 = v;
    }
    v = FUN_005aa920(world);
    total += v;
    if (o5) {
        *o5 = v;
    }
    v = GizTurrets_TotalScore(world);
    total += v;
    if (o6) {
        *o6 = v;
    }
    char *w = *(char **)(world + 0x130);
    v = (w && (*(u32 *)(w + 0x7c) & 0x100)) ? FUN_00445de0() : 0;
    total += v;
    if (o7) {
        *o7 = v;
    }
    return total;
}

struct PowerObjView {
    char pad0[0x54];
    char *p54;
    char pad58[0x68 - 0x58];
    nuvec_s v68;
    char pad74[0x1322 - 0x74];
    u8 b1322;
    char pad1323[0x15c6 - 0x1323];
    u8 b15c6;
    i8 b15c7;
};

i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 a, nuvec_s *b);

void NewBuzz(nupad_s *pad, f32 duration, i32);

// Not paired with a LIJ1 address: the functions here need it.
void FUN_0048bb70(PowerObjView *obj, nuvec_s *pos) {
    nuvec_s tmp;
    if ((obj->b15c7 > 0 && obj->b15c7 < obj->b15c6) || (obj->b15c7 > 0 && obj->b15c7 < obj->b15c6)) {
        obj->b15c7++;
    }
    if (obj->b1322 < 4) {
        obj->b1322++;
    }
    if (*(u32 *)(obj->p54 + 4) & 0x2000) {
        NuVecScale(&tmp, &obj->v68, 0.5f);
        AddGameDebrisMom((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 10, pos, 15, &tmp);
    } else {
        AddGameDebris((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 9, pos);
    }
    GameAudio_PlaySfx(0x3a, pos, 0, 0);
    NewBuzz(**(void ***)((char *)obj + 0x112c), 0.1f, 0);
}

struct HeartPlayerView {
    u8 pad0[0x257];
    u8 dead; // 0x257
    u8 pad258[0x15c6 - 0x258];
    u8 max_hitpoints; // 0x15c6
    i8 current_hp;    // 0x15c7
};

struct HeartPartView {
    u8 pad0[0x142];
    u16 part_id; // 0x142
    u8 pad144[0x148 - 0x144];
    u32 active; // 0x148
    u8 pad14c[0x250 - 0x14c];
};

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x0048bea0
i32 GetRandomCoinType() {
    return CoinTab[qrand() / 16384];
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x0048bec0
extern "C" i32 IsACoinType(i32 type) {
    i32 i;
    for (i = 0; i < 4; ++i) {
        if (CoinTab[i] == type) {
            return 1;
        }
    }
    return 0;
}

struct Unklb1x0093e348 {
    char pad0[0xd];
    u8 random_model_count;
    char pade;
    u8 disabled;
    i16 first_model_id;
    u16 score;
    f32 radius;
    char pad18[0x34 - 0x18];
    f32 height;
    char pad38[0x3c - 0x38];
};

struct Unklb1x0048df00Obj {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x13c];
            u32 flags;
        } *p24;
    } *p54;

    char pad58[0xb88 - 0x58];
    u32 *pb88;
};

struct PupPickupView {
    char pad0[8];
    char position[14];
    unsigned char model_variant;
};

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *pos, i32 type, i32 variant, GameObject_s *object, i32 flags);

// FUNCTION: LEGOINDY 0x0048c380
void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object, int flags) {
    GizmoPickup_CollectCoin((WORLDINFO_s *)world, (nuvec_s *)&pickup->position, type, pickup->model_variant, (GameObject_s *)object, flags);
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOINDY 0x0048c460
void Pup_CollectHeart(void *world, PupPickupView *pickup, int type, void *object, int flags) {
    ((void (*)(PowerObjView *, nuvec_s *, i32))FUN_0048bb70)((PowerObjView *)object, (nuvec_s *)&pickup->position, flags);
}

struct CoinRuntimeView {
    char pad0[8];
    nuvec_s position; // 0x8
    char pad14[2];
    u8 model_variant; // 0x16
    char pad17;
    u16 flags; // 0x18
    char pad1a[2];
    f32 floor;              // 0x1c
    u16 shadow_x, shadow_z; // 0x20
    u8 room;                // 0x24
    u8 type_index;          // 0x25
    u16 rotation;           // 0x26
    f32 timer;              // 0x28
};

struct CoinRuntimeSysView {
    i32 pad0;
    CoinRuntimeView *temporary; // 0x4
    i32 pad8;
    i32 cursor; // 0xc
};

struct CoinPartView {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x142 - 0x3c];
    i16 part_id; // 0x142
    char pad144[4];
    u32 active; // 0x148
};
