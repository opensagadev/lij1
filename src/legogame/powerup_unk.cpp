// legogame/powerup_unk.cpp: ported from lb1.
#include <new>

#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00910d24 = 5.0f;

extern "C" f32 AreaPickupScale;
extern struct nuvec_s g_unk0099d6fc;

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern "C" f32 FRAMETIME;
extern "C" i32 VehicleArea;

void FUN_00489870(char *world, nuvec_s *pos) {
    if (VehicleArea == 0) {
        if (ParticlesPerSecond(10.0f, FRAMETIME) > 0) {
            AddGameDebris((APIDEBRISSYS_s *)(*(void **)(world + 0x138)), g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], pos);
        }
    }
}

#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"

struct GAMEMESSAGE_s {
    char *text;              // 0x00, NULL: text_buffer
    char text_buffer[0x78];  // 0x04
    nuvec_s position_a;      // 0x7c
    nuvec_s target_position; // 0x88
    nuvec_s position;        // 0x94
    nuvec_s start_position;  // 0xa0
    f32 scale_initial;       // 0xac
    f32 target_scale;        // 0xb0
    f32 scale_start;         // 0xb4
    f32 scale_current;       // 0xb8
    f32 elapsed;             // 0xbc
    f32 duration;            // 0xc0
    f32 c4;                  // 0xc4
    f32 c8;                  // 0xc8
    f32 scale_multiplier;    // 0xcc
    f32 delay;               // 0xd0
    f32 clamp;               // 0xd4, how far from the centre it may be drawn
    u32 flags;               // 0xd8
    u32 score;               // 0xdc
    u16 rotation_x;          // 0xe0
    u16 rotation_y;          // 0xe2
    u16 rotation_z;          // 0xe4
    u16 icon;                // 0xe6
    nuhspecial_s special;    // 0xe8
    u8 red;                  // 0xf4
    u8 green;                // 0xf5
    u8 blue;                 // 0xf6
    u8 alpha;                // 0xf7
    u8 start_alpha;          // 0xf8
    u8 pad_f9;
    u16 rotation_speed;                               // 0xfa
    u8 active;                                        // 0xfc
    u8 has_start;                                     // 0xfd
    u8 expired;                                       // 0xfe
    u8 behind_camera;                                 // 0xff
    u8 alignment;                                     // 0x100
    i8 player_index;                                  // 0x101, 0/1 = that player's pad, else all players
    i8 type;                                          // 0x102
    u8 temporary;                                     // 0x103
    void (*delay_fn)(GAMEMESSAGE_s *);                // 0x104
    void (*tick_fn)(GAMEMESSAGE_s *);                 // 0x108
    void (*update_fn)(GAMEMESSAGE_s *);               // 0x10c
    void (*draw_fn)(GAMEMESSAGE_s *, nuvec_s *, f32); // 0x110
    void (*end_fn)(GAMEMESSAGE_s *);                  // 0x114
};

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

struct Unk0048d210Obj {
    char pad0[0x100];
    f32 f100;
    char pad104[0x148 - 0x104];
    u32 flags148;
    char pad14c[4];
    char special150[4];
};

extern AddPartParams Default_ADDPART;
extern f32 AreaPickupGravity;
void PartStop_Flickerer(PART_s *part);
void PartCollide_2D(PART_s *part);
void PartCollide_3D(PART_s *part);
PART_s *AddPart(AddPartParams *part);
void PartUpdate_Heart(struct Unk00636080Obj *o);
i32 PartDraw_Flickerer(PART_s *part);
extern "C" ADDGAMEMSG AddGameMsg_Default;
extern "C" f32 g_unk00918a6c, STATSPOSY;

f32 FUN_004dcc60(i32 index);

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *m);

// from saga-pc legogame/gizmopickup.cpp
void Pup_UpdatePowerUp(char *world, char *pickup) {
    FUN_00489870(world, (nuvec_s *)(pickup + 8));
    PlaySfx("Grv_GuardWeaponLp", (nuvec_s *)(pickup + 8));
}

// from saga-pc legogame/gizmopickup.cpp (PowerUp_UpdateMsg)
static void FUN_00489930(void *message) {
    *(u16 *)((char *)message + 0xe2) = (u16)(i32)(*(u16 *)((char *)message + 0xe2) + 16384.0 * FRAMETIME);
    if (*(i8 *)((char *)message + 0x101) == 0 || *(i8 *)((char *)message + 0x101) == 1) {
        *(f32 *)((char *)message + 0x8c) = FUN_004dcc60(*(i8 *)((char *)message + 0x101)) + STATSPOSY;
    }
}

static void FUN_004899d0(i32 flag) {
    nuvec_s v;
    ADDGAMEMSG msg;
    v.x = flag ? g_unk00918a6c : -g_unk00918a6c;
    v.y = FUN_004dcc60(flag) + STATSPOSY;
    WORLDINFO_s *w = WORLD;
    msg = AddGameMsg_Default;
    v.z = 1.0f;
    *(i16 *)((char *)&msg + 0x26) = 0x38;
    msg.special = &w->lev_objs[0x38].special;
    msg.scale = 0.6f;
    msg.target_scale = 0.0f;
    msg.duration = 0.3f;
    msg.position = &v;
    msg.flags = 0x20;
    AddGameMsg(&msg);
}

int FindGameMsgs(int type, int clear, int player, struct GAMEMESSAGE_s *exclude, struct GAMEMESSAGE_s **out);

// from saga-pc legogame/gizmopickup.cpp (PowerUp_EndMsg)
static void FUN_00489a90(void *message) {
    GameAudio_PlaySfx(0x2f, 0, 0, 0);
    if (FindGameMsgs(8, 0, *(i8 *)((char *)message + 0x101), (GAMEMESSAGE_s *)message, 0)) {
        FUN_004899d0(*(i8 *)((char *)message + 0x101));
    }
}

extern i32 ONEPLAYERPOWERUPS;
extern f32 g_unk00918a14;
extern i16 g_unk009c1f3c[];

u16 FUN_00597e70(struct Unklb1x_5a2_8f0 *camera);

extern "C" i32 RotDiff(u16 current, u16 target);
struct nupad_s;

extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

void Cheat_StartPowerUp(nuvec_s *position, GameObject_s *object);

// from saga-pc legogame/gizmopickup.cpp
void FUN_00489ae0(char *object, nuvec_s *position, u16 rotation, i32 flags) {
    nuvec_s target;
    ADDGAMEMSG msg;
    u16 panel_rotation;
    if (object == 0 || (*(i8 *)(object + 0x24c) != 0 && *(i8 *)(object + 0x24c) != 1)) {
        return;
    }
    if (ONEPLAYERPOWERUPS != 0) {
        panel_rotation = (u16)(rotation - RotDiff(0, FUN_00597e70(0)));
        target.x = *(i8 *)(object + 0x24c) != 0 ? g_unk00918a6c : -g_unk00918a6c;
        target.y = FUN_004dcc60(*(i8 *)(object + 0x24c)) + STATSPOSY;
        target.z = 1.0f;
        if (*(f32 *)(object + 0x123c) > 0.0f) {
            FUN_004899d0(*(i8 *)(object + 0x24c));
        }
        msg = AddGameMsg_Default;
        *(i16 *)((char *)&msg + 0x26) = 0xfd;
        msg.special = &WORLD->lev_objs[0xfd].special;
        msg.scale = AreaPickupScale;
        msg.target_scale = g_unk00918a14;
        msg.position = position;
        msg.duration = 1.0f;
        msg.target_position = &target;
        *(void **)((char *)&msg + 0x3c) = (void *)FUN_00489930;
        *(void **)((char *)&msg + 0x48) = (void *)FUN_00489a90;
        *(u8 *)((char *)&msg + 0x4d) = 1;
        msg.flags = 0x2112d;
        *(u8 *)((char *)&msg + 0x4c) = *(u8 *)(object + 0x24c);
        *(u8 *)((char *)&msg + 0x4e) = 8;
        char *queued = (char *)AddGameMsg(&msg);
        if (queued != 0) {
            *(u16 *)(queued + 0xe2) = panel_rotation;
            g_unk009c1f3c[*(i8 *)(object + 0x24c)] = panel_rotation;
        }
    }
    Cheat_StartPowerUp(position, (GameObject_s *)object);
    NewRumble(**(nupad_s ***)(object + 0x1114), 1.0f, 0);
    NewBuzz(**(nupad_s ***)(object + 0x1114), 0.2f, 0);
}

// from saga-pc legogame/gizmopickup.cpp
void Pup_CollectPowerUp(void *world, char *pickup, i32 type, char *object, i32 flags) {
    FUN_00489ae0(object, (nuvec_s *)(pickup + 8), *(u16 *)(pickup + 0x26), flags);
}

void ConstantRumble(GameObject_s *obj, f32 a, f32 b);

// from lb1 legogame/powerup_unk.cpp
void PowerupTimerTick(char *obj) {
    if (*(f32 *)(obj + 0x123c) > 0.0f) {
        f32 t = *(f32 *)(obj + 0x123c) - FRAMETIME;
        *(f32 *)(obj + 0x123c) = t;
        if (t <= 0.0f) {
            GameAudio_PlaySfx(0x63, 0, 0, 0);
            return;
        }
        GameAudio_PlaySfx(0x62, 0, 0, 0);
        ConstantRumble((GameObject_s *)obj, (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.5), 0.0f);
    }
}

extern f32 g_unk00938a7c, g_unk00938a80, g_unk00938a90, g_unk00938a8c;
// The game message callbacks (gameapi/carrying_unk.cpp).
struct Unk00647b60Obj;
void FUN_0061eb50(Unk00647b60Obj *o);
struct Unk00647dd0Msg;
void MiniKit_End(Unk00647dd0Msg *message);
extern f32 DrawMiniKitTime;
extern i32 g_unk00acc674;

// from lb1 legogame/powerup_unk.cpp
void FUN_00489dc0(void *world, char *pickup, i32 type, char *object, i32 flags) {
    NewBuzz(**(nupad_s ***)(object + 0x1114), 0.2f, 0);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x13, (nuvec_s *)(pickup + 8));
    if (WORLD->lev_objs[0xfc].active != 0) {
        nuvec_s target;
        ADDGAMEMSG msg;
        char *queued;
        target.x = g_unk00938a7c;
        target.y = g_unk00938a80 + g_unk00938a90;
        target.z = 1.0f;
        msg = AddGameMsg_Default;
        msg.position = (nuvec_s *)(pickup + 8);
        msg.target_position = &target;
        msg.scale = AreaPickupScale;
        msg.target_scale = g_unk00938a8c;
        msg.flags = 0x2112d;
        msg.duration = 1.0f;
        msg.icon = 0xfc;
        msg.special = (nuhspecial_s *)&WORLD->lev_objs[0xfc].special;
        msg.tick_fn = (void (*)(GAMEMESSAGE_s *))FUN_0061eb50;
        msg.end_fn = (void (*)(GAMEMESSAGE_s *))MiniKit_End;
        msg.allow_temp = 1;
        queued = (char *)AddGameMsg(&msg);
        if (queued != 0) {
            *(u8 *)(queued + 0x102) = 7;
        }
        DrawMiniKitTime = 2.0f;
        if (g_unk00acc674 < 10) {
            ++g_unk00acc674;
        }
    }
}

struct Unk489f20Tbl {
    char pad0[8];
    i32 *ids;
};

void NewBuzz(void *pad, f32 duration, i32 mode);

extern "C" GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                               i32 animation, i32 character_id, i32 player_index, f32 *distance_squared,
                                               i32 horizontal_only, i32 (*filter)(GameObject_s *));

extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legogame/gizmopickup.cpp (PartMove_VehiclePickup)
typedef struct AREADATA_s {
    char dir[0x40];  // 0x00
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60, level ids into LDataList
    u32 flags;       // 0x7c, bit 0x40: keep area models in cutscenes
    u8 index;        // 0x80
    u8 level_count;  // 0x81
    u8 pad82[0x88 - 0x82];
    u16 challenge_trial_time; // 0x88
    u8 episode_index;         // 0x8a, set by InitGameAfterConfig
    u8 area_index;            // 0x8b, its place in that episode
    u8 pad8c[0x8e - 0x8c];
    i16 minikit_id;           // 0x8e
    i32 true_hero_targets[2]; // 0x90, indexed by FreePlay (TrueHeroBarActive)
    u8 pad98[0xac - 0x98];
} AREADATA;

extern "C" void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation);

// from lb1 legogame/powerup_unk.cpp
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
void Pup_UpdateBlueCoin(WORLDINFO_s *world, GizmoPickup_489fd0 *pickup) {
    if ((pickup->flags & 0x10) != 0 && (pickup->flags & 0x20) != 0) {
        FUN_00489f20(56, &pickup->position);
    }
}

// from saga-pc legogame/gizmopickup.cpp
void Pup_UpdatePurpleCoin(WORLDINFO_s *world, GizmoPickup_489fd0 *pickup) {
    if ((pickup->flags & 0x10) != 0 && (pickup->flags & 0x20) != 0) {
        FUN_00489f20(57, &pickup->position);
    }
}

struct Unk0048a030Msg {
    u8 unk_00[0x88];
    f32 x; // 0x88
    u8 unk_8c[0x101 - 0x8c];
    i8 index; // 0x101
};

extern f32 g_unk009c472c[2];

// from lb1 gameapi/unk_006334f0.cpp
extern "C" void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk0048a030Msg *msg) {
    msg->x = g_unk009c472c[msg->index];
}

struct CoinMultPacket {
    char pad0[0xa];
    u8 multiplier;
};

struct CoinObjView {
    u8 gap0[0x24c - 0x0];
    i8 player_index;
    u8 gap24d[0xb70 - 0x24d];
    CoinMultPacket *packet;
};

struct CoinPlayerView {
    char pad0[0x1fc];
    u8 flags_1fc;
};

extern GameObject_s *Player[8];
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
extern f32 DoubleScoreTime;
i32 CoinsGoToMainTotal(void);
extern f32 g_unk00acd9c4[2];
extern f32 DrawCoinTotalTime;
extern f32 g_unk009652c8;
extern f32 g_unk0096530c;
extern f32 PANEL_COINX;
extern f32 PANEL_COINY;
extern f32 DrawBuildUpTime;
extern f32 PANEL_COINSCALE_END;

struct Unk0093e348 {
    char *name;
    char *model_name;
    char *appear_sfx;
    u8 code;
    u8 random_model_count;
    u8 flags;
    u8 disabled;
    i16 first_model_id;
    u16 score;
    f32 radius;
    f32 f18;
    f32 f1c;
    f32 f20;
    void *f24;
    void *collect;
    i16 f2c;
    i16 f2e;
    i16 f30;
    i16 pad32;
    f32 height;
    u32 f38;
};

extern "C" void Pup_CollectCoin(struct WORLDINFO_s *world, struct GIZMOPICKUP_s *pickup, i32 type, struct GameObject_s *object, i32 flags);
void FUN_0048c3c0(void *, struct PupPickupView *, i32, void *, i32);
extern "C" void Pup_CollectHeart(struct WORLDINFO_s *world, struct GIZMOPICKUP_s *pickup, i32 type, struct GameObject_s *object, i32 flags);
extern "C" void Pup_CollectRedBrick(struct WORLDINFO_s *world, struct GIZMOPICKUP_s *pickup, i32 type, struct GameObject_s *object,
                                    i32 flags);

Unk0093e348 g_unk00910d28[10] = {
    {"Silver Coin", NULL, NULL, 's', 4, 0x40, 0, 225, 10, 0.045f, 0.045f, 10.0f, 0.0f, NULL, (void *)Pup_CollectCoin, -1, -1, -1},
    {"Gold Coin", NULL, NULL, 'g', 4, 0x40, 0, 233, 100, 0.045f, 0.045f, 10.0f, 0.0f, NULL, (void *)Pup_CollectCoin, -1, -1, -1},
    {"Blue Coin", "PickupCoinB", NULL, 'b', 4, 0x40, 0, 241, 1000, 0.045f, 0.045f, 6.0f, 0.0f, (void *)Pup_UpdateBlueCoin,
     (void *)Pup_CollectCoin, 8, -1, -1},
    {"Purple Coin", "PickupCoinB", NULL, 'p', 4, 0x40, 0, 258, 10000, 0.045f, 0.045f, 6.0f, 0.0f, (void *)Pup_UpdatePurpleCoin,
     (void *)Pup_CollectCoin, 8, -1, -1},
    {"Minikit", "MK-Appear", NULL, 'm', 0, 0x45, 0, 248, 0, 0.125f, 0.15f, 2.0f, 0.05f, NULL, (void *)FUN_0048c3c0, 20, 249, 250},
    {"Heart", NULL, NULL, 'h', 0, 0x2, 0, 245, 0, 0.1f, 0.08f, 4.0f, 0.0f, NULL, (void *)Pup_CollectHeart, -1, -1, -1},
    {"Red Brick", "MK-Appear", NULL, 'r', 0, 0x49, 0, 255, 0, 0.12f, 0.06f, 2.0f, 0.1f, NULL, (void *)Pup_CollectRedBrick, 102, -1, -1},
    {"Charkit", "MK-Appear", "MK-Pickup", 'c', 0, 0x21, 0, 252, 0, 0.125f, 0.15f, 2.0f, 0.05f, NULL, (void *)FUN_00489dc0, 20, -1, -1},
    {"Torpedo", NULL, NULL, 't', 0, 0x2, 0, 163, 0, 0.1f, 0.1f, 5.0f, 0.0f, NULL, NULL, -1, -1, -1},
    {"Power Up", "MK-Appear", NULL, 'u', 0, 0x1, 0, 253, 0, 0.125f, 0.125f, 2.0f, 0.05f, (void *)Pup_UpdatePowerUp,
     (void *)Pup_CollectPowerUp, -1, 254, -1}};
extern "C" {
    extern u8 CoinTab[4];

    struct PICKUP_TYPE_SYSTEM { // size 0x10
        Unk0093e348 *types;     // 0x0
        u8 *random_coin_types;  // 0x4
        u16 type_count;         // 0x8
        i8 minikit_type;        // 0xa
        i8 gizmo_type_id;       // 0xb
        i8 alternate_type;      // 0xc
    };

    PICKUP_TYPE_SYSTEM GizmoPickupSys_Game = {g_unk00910d28, CoinTab, 10, 4, 4, 2};
}
f32 g_unk00910f94 = 1.0f;
f32 g_unk00910f98 = 2.0f;
f32 g_unk00910f9c = 3.0f;
f32 g_unk00910fa0 = 4.0f;
f32 g_unk00910fa4 = 7.5f;
f32 g_unk00910fa8 = 5.0f;

extern i32 g_unk009cca68;
extern i32 g_unk009c5a04;
extern i32 g_unk00909924;
extern i32 g_unk009c5a04, g_unk00909924, g_unk00960b0c;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount, i32 max, f32 time);
extern f32 g_unk009437fc;

struct Unk48bf70Msg {
    char pad0[0xdc];
    u32 score;
    char pade0[0xe6 - 0xe0];
    u16 icon;
    char pade8[0x101 - 0xe8];
    i8 player_index;
};

void EndScoreMessage(Unk48bf70Msg *message);

extern i32 g_unk00aca430;
i32 CoinsGoToMainTotal(void);
extern i32 g_unk00918acc[];
extern f32 CoinTotalScale;
extern i32 SuperStory;
void IncreaseScore(u32 *total, u64 amount, i32 apply_multiplier);
extern i32 SuperStoryScore;
extern i32 g_unk00aab248;
extern u32 g_unk00aab258;
void SetBonusWinner(i32 player);
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void ResetGameMessages(void);
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

struct Unk48bf70Packet {
    u32 coins;
    f32 scale;
    i16 last_coin;
};

struct Unk48bf70Obj {
    u8 gap0[0xb70 - 0x0];
    Unk48bf70Packet *packet;
};

extern GameObject_s *Player[8];
extern i32 g_unk00aab22c;
extern f32 BuildUpScale;
extern i32 Arcade;
void FUN_0061f7f0(i32 player_index, u32 *score, u32 previous_score);
extern f32 DoubleScoreTime;
void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count, f32 interval, nuvec_s *position);

extern u32 g_unk009ad3c0;

// from lb1 legogame/powerup_unk.cpp
void EndScoreMessage(Unk48bf70Msg *message) {
    if (CoinsGoToMainTotal()) {
        if (message->icon != 0xffff) {
            i32 icon = (i16)message->icon;
            if ((u32)(icon - 0xe1) <= 3) {
                icon -= 4;
            } else if ((u32)(icon - 0xe9) <= 3) {
                icon -= 4;
            } else if ((u32)(icon - 0xf1) <= 3) {
                icon -= 4;
            } else if ((u32)(icon - 0x102) <= 3) {
                icon += 4;
            }
            g_unk00918acc[message->player_index] = icon;
        }
        CoinTotalScale = 1.5f;
        if (SuperStory != 0) {
            IncreaseScore((u32 *)&SuperStoryScore, message->score, 0);
        } else {
            WORLDINFO_s *world = WorldInfo_CurrentlyActive();
            if (world->area != NULL && (world->area->flags & 0x100)) {
                if ((u32)g_unk00aab248 < g_unk00aab258) {
                    IncreaseScore((u32 *)&g_unk00aab248, message->score, 0);
                    if ((u32)g_unk00aab248 >= g_unk00aab258) {
                        g_unk00aab248 = g_unk00aab258;
                        SetBonusWinner(message->player_index);
                        BonusWinFlag = 0;
                        NewMenuBatte(0x16, -1, -1);
                        PlaySfx("MK-Panel", NULL);
                        ResetGameMessages();
                    }
                }
            } else {
                IncreaseScore((u32 *)&g_unk009ad3c0, message->score, 1);
            }
        }
    } else if (message->player_index == 0 || message->player_index == 1) {
        Unk48bf70Obj *player = (Unk48bf70Obj *)Player[message->player_index];
        if (player != NULL && player->packet != NULL) {
            u32 old_coins = player->packet->coins;
            if ((i16)message->icon != -1) {
                player->packet->last_coin = (i16)message->icon;
            }
            if (BonusWinner == -1) {
                IncreaseScore(&player->packet->coins, message->score, 1);
                player->packet->scale = 1.5f;
            }
            if (g_unk00aab22c == 0) {
                BuildUpScale = 1.5f;
            }
            if (Arcade != 0) {
                FUN_0061f7f0(message->player_index, &player->packet->coins, old_coins);
            } else if (BonusArea != 0 && BonusWinner == -1 && player->packet->coins >= 1000000u) {
                player->packet->coins = 1000000;
                SetBonusWinner(message->player_index);
                BonusWinFlag = 0;
                NewMenuBatte(0x15, -1, -1);
                PlaySfx("MK-Panel", NULL);
                ResetGameMessages();
            }
        }
    }
    if (DoubleScoreTime > 0.0f) {
        PlayRepeatSfx("Counter", -1, 0.0f, 2, 0.1f, NULL);
    } else {
        PlaySfx("Counter", NULL);
    }
}

struct GAMEPAD_s;
extern "C" f32 COINMSGTIME;
extern "C" f32 COINTOTAL_COINSIZE;

struct Unklb1x0093d348 {
    char *name;            // 0x00
    char *model_name;      // 0x04
    char *appear_sfx;      // 0x08
    u8 code;               // 0x0c
    u8 random_model_count; // 0x0d
    u8 flags;              // 0x0e
    u8 disabled;           // 0x0f
    i16 first_model_id;    // 0x10
    u16 score;             // 0x12
    f32 radius;            // 0x14
    f32 f18;               // 0x18
    f32 f1c;               // 0x1c
    f32 f20;               // 0x20
    void *f24;             // 0x24
    void *collect;         // 0x28
    i16 f2c;               // 0x2c
    i16 f2e;               // 0x2e
    i16 f30;               // 0x30
    i16 pad32;             // 0x32
    f32 height;            // 0x34
    u32 f38;               // 0x38
};

extern "C" i32 DoubleScore;
extern i32 g_unklb1x0095fb0c;
extern CHEAT_s g_unklb1x00935f10[71];
extern f32 g_unk00918a40;

// from lb1 batman/powerup_unk.cpp
extern "C" void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position, i32 type_index, i32 model_variant, GameObject_s *object,
                                        i32 ignored) {
    i32 player_index;
    i32 player0_active;
    i32 player1_active;
    i32 main_total;
    i32 model_id;
    i32 multiplier;
    nuvec_s target;
    f32 target_scale;
    ADDGAMEMSG message;
    if (object != 0) {
        player_index = object->b24c;
    } else {
        player0_active = ((CoinPlayerView **)Player)[0] != 0 && (((CoinPlayerView **)Player)[0]->flags_1fc & 0x80) != 0;
        player1_active = ((CoinPlayerView **)Player)[1] != 0 && (((CoinPlayerView **)Player)[1]->flags_1fc & 0x80) != 0;
        if (player0_active && player1_active) {
            player_index = qrand() / 32768;
        } else if (player0_active) {
            player_index = 0;
        } else if (player1_active) {
            player_index = 1;
        } else {
            return;
        }
    }
    if (player_index != 0 && player_index != 1) {
        return;
    }
    switch (type_index) {
        case 2:
        case 3:
            if (object != 0) {
                if (world->area != 0 && (world->area->flags & 0x104) == 4) {
                    NewBuzzFrames((nupad_s *)(*(void **)((struct GAMEPAD_s *)object->p112c)), 1, 0);
                } else {
                    NewBuzz((nupad_s *)(*(void **)((struct GAMEPAD_s *)object->p112c)), 0.1f, 0);
                }
            }
            break;
    }
    if (DoubleScoreTime > 0.0f || type_index == 2 || type_index == 3) {
        PlaySfx("PickupCoinB", position);
    } else {
        PlaySfx("PickupCoin", position);
    }
    if (CoinsGoToMainTotal()) {
        target.x = g_unk009c472c[player_index];
        main_total = 1;
        target.y = STATSPOSY;
        DrawCoinTotalTime = (f32)(COINMSGTIME + 1.0);
        target_scale = COINTOTAL_COINSIZE;
    } else {
        target.x = player_index == 1 ? PANEL_COINX : -PANEL_COINX;
        main_total = 0;
        target.y = PANEL_COINY + STATSPOSY;
        DrawBuildUpTime = (f32)(COINMSGTIME + 1.0);
        target_scale = PANEL_COINSCALE_END;
    }
    target.z = 1.0f;
    model_id = ((struct Unklb1x0093d348 *)g_unk00910d28)[type_index].first_model_id + model_variant;
    if (model_id == -1 || world->lev_objs[model_id].active == 0) {
        return;
    }
    multiplier = 0;
    message = AddGameMsg_Default;
    message.icon = (i16)model_id;
    message.special = &world->lev_objs[message.icon].special;
    message.player = (i8)player_index;
    message.score = ((struct Unklb1x0093d348 *)g_unk00910d28)[type_index].score;
    if (object != 0 && ((struct COINPACKET_s *)object->score_multiplier) != 0) {
        if (DoubleScore & (1 << player_index)) {
            if (StartupGameFlag1 != 0) {
                message.score = message.score + message.score;
            } else {
                multiplier = ((struct COINPACKET_s *)object->score_multiplier)->active;
                message.score *= ((struct COINPACKET_s *)object->score_multiplier)->active;
                if (((struct COINPACKET_s *)object->score_multiplier)->active < 10) {
                    ++((struct COINPACKET_s *)object->score_multiplier)->active;
                }
                ((struct COINPACKET_s *)object->score_multiplier)->double_score_timer = 0.5f;
            }
        }
        if (object->f1278 > 0.0f) {
            message.score = message.score + message.score;
        }
    }
    if (main_total) {
        message.update_fn = (void (*)(struct GAMEMESSAGE_s *))GameMsg_DrawAdjustNewPos_CoinToTotal;
    }
    message.scale = g_unk00918a40 * AreaPickupScale;
    message.position = position;
    message.target_position = &target;
    message.target_scale = target_scale;
    message.flags = 0x2012d;
    message.duration = COINMSGTIME;
    message.end_fn = (void (*)(GAMEMESSAGE_s *))EndScoreMessage;
    AddGameMsg(&message);
    if (multiplier > 0) {
        char text[8];
        sprintf(text, "x%i", multiplier);
        message = AddGameMsg_Default;
        message.scale = 2.0f;
        message.target_scale = 2.0f;
        message.duration = 0.25f;
        message.text = text;
        message.position = position;
        message.target_position = position;
        message.flags = 0x8007;
        AddGameMsg(&message);
    }
}

extern i32 g_unk00acc660;
extern f32 RedBrickScale;
extern "C" void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
extern "C" void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" GAMECAMERA_s *GameCam;

// from lb1 legogame/powerup_unk.cpp
void FUN_0048a890(void *message) {
    if (g_unk00acc660 != 0) {
        g_unk00acc660 = 2;
    }
    RedBrickScale = 2.0f;
    GameAudio_PlaySfx(0x2f, 0, 0, 0);
    NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
}

extern f32 REDBRICKPOSX;
extern f32 REDBRICKPOSY;
extern f32 PANEL_REDBRICKSCALE;
void MiniKit_Tick(Unk00647b60Obj *o);
void FUN_0048c8e0(void *message);
extern f32 DrawRedBrickTime;
extern i32 g_unk00aca420;

void FUN_0048a890(void *msg);
extern i32 g_unk00acc660;
extern "C" i32 GetSfxId(const char *name);
extern "C" void GameAudio_PlaySfxById(i32 id, nuvec_s *pos, i32 a, i32 b);
struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;

// from lb1 legogame/powerup_unk.cpp
void CollectRedBrick(nuvec_s *pos) {
    AddGameDebris((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 0x65, pos);
    GameAudio_PlaySfxById(GetSfxId("MK-Pickup"), pos, 3, 0);
    i32 i = *(i32 *)((char *)WORLD + 0x124);
    if (i == -1 || !(((u8 *)&Game)[i * 16 + 0x7833] & 1)) {
        nuvec_s v;
        ADDGAMEMSG msg;
        v.x = REDBRICKPOSX;
        v.y = REDBRICKPOSY;
        v.z = 1.0f;
        msg = AddGameMsg_Default;
        *(i16 *)((char *)&msg + 0x26) = 0xff;
        *(void **)((char *)&msg + 0x28) = &WORLD->lev_objs[0xff].special;
        msg.scale = AreaPickupScale;
        msg.target_scale = PANEL_REDBRICKSCALE;
        *(f32 *)((char *)&msg + 0x1c) = 1.0f;
        msg.position = pos;
        msg.target_position = &v;
        *(u32 *)((char *)&msg + 0x3c) = (u32)FUN_0061eb50;
        *(void **)((char *)&msg + 0x48) = (void *)FUN_0048a890;
        *(u8 *)((char *)&msg + 0x4d) = 1;
        *(u32 *)((char *)&msg + 0x18) = 0x2112d;
        AddGameMsg(&msg);
        DrawRedBrickTime = 2.0f;
        if (*(i32 *)((char *)WORLD + 0x124) != -1) {
            g_unk00acc660 = 1;
        }
    }
}

extern f32 g_unk0096681c, g_unk00966820, g_unk00966830, g_unk0096682c;

// One message on the screen, GameMsgs[128].
struct Unk00647c10Msg;
void FUN_00647c10(Unk00647c10Msg *msg, NUVEC *pos, f32 scale);
extern struct TIMER_s g_unk00a95ff0;

struct Unk48cae0Piece {
    char name[8];
    i16 level;
    i16 pad;
};
struct SC_MINI;
extern SC_MINI g_unk00ad10e0[];
extern i32 g_unk00aca428;
extern "C" i32 g_unk00aca424, GAMEDEMO;
void Hint_SetHintFromId(i32 id, i32 force, i32 allow_completed);

struct OPTIONSSAVE_s { // size 0xd
    u8 rumble[2];
    u8 dolby_surround;
    u8 sfx_volume;    // 0x3
    u8 music_volume;  // 0x4
    u8 master_volume; // 0x5
    u8 music_enabled; // 0x6
    u8 option7[4];    // 0x7
    u8 widescreen;    // 0xb
    u8 brightness;    // 0xc
};

struct SC_LEVELSAVE { // size 0x54, the minikits picked up in a level
    char minikit_names[10][8];
    u8 minikit_count; // 0x50
    u8 pad51[3];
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

struct GAMESAVE_s { // size 0x7e4c
    u8 b0;
    u8 adaptive_difficulty; // 0x01
    u8 b2;
    u8 b3;
    OPTIONSSAVE_s options;          // 0x04
    u8 pad11[3];                    // 0x11
    SC_LEVELSAVE levels[366];       // 0x14
    AREASAVE_s areas[72];           // 0x782c
    EPISODESAVE_s episodes[6];      // 0x7cac
    u32 shop_hints[3];              // 0x7cf4
    u32 shop_characters[4];         // 0x7d00
    u32 shop_cheats[2];             // 0x7d10
    u32 shop_gold_bricks[1];        // 0x7d18
    u8 pad7d1c[0x7d38 - 0x7d1c];    // 0x7d1c
    u32 coins;                      // 0x7d38
    u16 completion_points;          // 0x7d3c
    u8 gold_bricks;                 // 0x7d3e
    u8 pad7d3f;                     // 0x7d3f
    u8 hub_flags;                   // 0x7d40
    u8 b7bd9;                       // 0x7d41
    u8 pad7d42[2];                  // 0x7d42
    f32 game_time;                  // 0x7d44
    u8 customiser[2][0x38];         // 0x7d48
    u8 missions[0x64];              // 0x7db8
    u8 characters[0x7e4c - 0x7e1c]; // 0x7e1c
};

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

typedef struct GAMECAMERA_s {
    SOCKPOSITION sock_position;
    NUMTX mtx;
    NUMTX target_mtx;
    NUMTX render_mtx;
    NUVEC shaken_right;
    NUVEC shaken_up;
    NUVEC dir;
    NUVEC position;
    NUVEC target;
    NUVEC blend_start_position;
    NUVEC desired_position;
    NUVEC blend_end_position;
    NUVEC blend_destination_position;
    NUVEC blend_start_target;
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;
    NUVEC blend_destination_target;
    NUVEC shake_offset;
    NUVEC shake_direction;
    NUVEC shake_target;
    i32 seek_override;
    f32 blend_time;
    f32 blend_duration;
    f32 blend_curve;
    f32 judder_time;
    f32 judder_duration;
    f32 shake_amplitude;
    f32 shake_intensity;
    f32 shake_decay;
    f32 shake_freq;
    f32 position_seek;
    f32 angle_seek;
    f32 pullback_target;
    f32 pullback;
    f32 lateral_target;
    f32 lateral;
    i32 pitch;

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll;
    u8 pad204[0x21c - 0x204];
    u16 blend_start_pitch;
    u16 desired_pitch;
    u16 blend_start_yaw;
    u16 desired_yaw;
    u16 blend_start_roll;
    u16 desired_roll;
    u8 judder_reverse;
    u8 judder_axis;
    u8 reset_blend;
    u8 blend_mode;
    i8 mode;
    i8 previous_mode;
    i8 previous_camera_mode;
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];
    f32 look_pitch_target;
    f32 look_yaw_target;
    f32 look_pitch;
    f32 look_yaw;
    f32 adjusted_pitch_offset;
    f32 adjusted_yaw_offset;
} GAMECAMERA;

// from lb1 legogame/powerup_unk.cpp
void FUN_0048aa80(nuvec_s *position, char *name, u16 rotation) {
    ADDGAMEMSG msg;
    nuvec_s target;
    i32 area_id;
    if (WORLD->lev_objs[248].active == 0) {
        return;
    }
    target.x = g_unk0096681c;
    target.y = g_unk00966820 + g_unk00966830;
    target.z = 1.0f;
    area_id = WORLD->i124;
    msg = AddGameMsg_Default;
    msg.position = position;
    msg.target_position = &target;
    msg.scale = AreaPickupScale;
    msg.target_scale = g_unk0096682c;
    msg.flags = 0x2112d;
    msg.duration = 1.0f;
    msg.icon = 0xf8;
    msg.special = &WORLD->lev_objs[248].special;
    msg.tick_fn = (void (*)(GAMEMESSAGE_s *))MiniKit_Tick;
    msg.draw_fn = (void *)FUN_00647c10;
    msg.end_fn = (void(__cdecl *)(GAMEMESSAGE_s *))MiniKit_End;
    msg.allow_temp = 1;
    GAMEMESSAGE_s *queued = AddGameMsg(&msg);
    if (queued != 0) {
        queued->type = 6;
        queued->rotation_y = RotDiff(*(u16 *)&GameCam->input_yaw, rotation);
        queued->rotation_speed = RotDiff(queued->rotation_y, (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0));
    }
    DrawMiniKitTime = 2.0f;
    if (area_id != -1 && (*(u8 *)((u8 *)(&Game.areas[area_id]) + 0x5)) < 10) {
        if (NuStrLen(name) <= 8) {
            NuStrCpy(((Unk48cae0Piece *)g_unk00ad10e0)[g_unk00aca428].name, name);
        } else {
            ((Unk48cae0Piece *)g_unk00ad10e0)[g_unk00aca428].name[0] = 0;
        }
        ((Unk48cae0Piece *)g_unk00ad10e0)[g_unk00aca428].level = *(i16 *)&WORLD->level_idx;
        ++g_unk00aca428;
        ++g_unk00aca424;
        if (GAMEDEMO != 0) {
            if (g_unk00aca424 == 1) {
                Hint_SetHintFromId(0x26d, 0, 0);
            } else if (g_unk00aca424 == 10) {
                Hint_SetHintFromId(0x26e, 0, 0);
            }
        }
    }
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x13, position);
    GameAudio_PlaySfxById(GetSfxId("MK-Pickup"), position, 3, 0);
}

extern f32 g_unk0096681c, g_unk00966820, g_unk00938a90, g_unk00938a8c;
void MiniKit_Tick(Unk00647b60Obj *o);
struct Unk00647c10Msg;
void FUN_00647c10(Unk00647c10Msg *msg, NUVEC *pos, f32 scale);
extern struct TIMER_s g_unk00a90c38;

struct SC_MINI;
extern SC_MINI g_unk00ad1cc0[];
extern i32 g_unk00acc668;
extern "C" i32 g_unk00aca424, GAMEDEMO;
void Hint_SetHintFromId(i32 id, i32 force, i32 allow_completed);

struct CoinPartViewImpact {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0x142 - 0x8c];
    i16 part_id; // 0x142
};

extern f32 g_unk009c1f40;
extern "C" const f64 _real;
extern i32 g_unk00acc668;
extern "C" i32 g_unk00aca424, GAMEDEMO;
extern struct nuvec_s g_unk0099d6fc;

// from lb1 legogame/powerup_unk.cpp
void PartImpact_Coin(PART_s *part) {
    CoinPartViewImpact *p = (CoinPartViewImpact *)part;
    if (g_unk009c1f40 <= 0.0f) {
        f32 speed = NuVecMag(&p->velocity);
        if (speed > 0.0f) {
            if (speed > 1.5f) {
                speed = 1.5f;
            }
            speed = NuCosApprox(-(i32)((_real - speed) / _real * -16384.0));
            if (GAMEDEMO != 0) {
                PlaySfxAndSetVolume("PickupCoin", &p->position, speed);
                g_unk009c1f40 = 0.1f;
            } else if (p->part_id >= 0xe1 && p->part_id <= 0xe4) {
                PlaySfxAndSetVolume("CoinDropS", &p->position, speed);
            } else {
                PlaySfxAndSetVolume("CoinDropG", &p->position, speed);
            }
        }
    }
    NuVecAdd(&p->velocity, &g_unk0099d6fc, &p->velocity);
}

// from lb1 batman/powerup_unk.cpp
void FUN_0048cf20(PART_s *part) {
    if (part->flags148 & 0x200) {
        FUN_00489f20(0x38, &part->pos);
    }
}

// from lb1 batman/powerup_unk.cpp
void FUN_0048cf50(PART_s *part) {
    if (part->flags148 & 0x200) {
        FUN_00489f20(0x39, &part->pos);
    }
}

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

extern f32 g_unk0093e5b4;
extern f32 g_unk0093e5b8;

extern AREADATA_s *g_unk009c3cd4;

// from lb1 legogame/powerup_unk.cpp
void FUN_0048b0c0(char *o) {
    char *t = *(char **)(o + 0xd8);
    f32 s = 1.0f - *(f32 *)(o + 0x100) / g_unk00910f94;
    nuvec_s a;
    f32 height;
    if (g_unk009c3cd4 != NULL && WORLD->area == g_unk009c3cd4) {
        NuVecAdd(&a, (nuvec_s *)(t + 0x80), (nuvec_s *)(o + 0xc8));
        height = g_unk00910f98;
    } else {
        a = *(nuvec_s *)(o + 0xc8);
        height = g_unk00910f9c;
    }
    *(f32 *)(o + 0x30) = a.x + (*(f32 *)(t + 0x80) - a.x) * s;
    *(f32 *)(o + 0x34) = a.y + (*(f32 *)(t + 0x84) - a.y) * s + NuSinApprox((i32)(s * 32768.0)) * height;
    *(f32 *)(o + 0x38) = a.z + (*(f32 *)(t + 0x88) - a.z) * s;
}

extern AREADATA_s *BONUS_GUNSHIP_ADATA;
extern AREADATA_s *GUNSHIP_ADATA;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// from lb1 batman/powerup_unk.cpp
i32 FUN_0048b200(Unk0048d210Obj *o) {
    nuvec_s v;
    if (g_unk009c3cd4 != NULL && WORLD->area == g_unk009c3cd4) {
        v.x = g_unk00910fa0;
    } else if ((BONUS_GUNSHIP_ADATA != NULL && WORLD->area == BONUS_GUNSHIP_ADATA) ||
               (GUNSHIP_ADATA != NULL && WORLD->area == GUNSHIP_ADATA)) {
        v.x = g_unk00910fa4;
    } else {
        v.x = g_unk00910fa8;
    }
    v.x = (1.0f - o->f100 / g_unk00910f94) * v.x;
    if (v.x > 0.0f) {
        numtx_s m = *(numtx_s *)o;
        v.z = v.x;
        v.y = v.x;
        NuMtxPreScale(&m, &v);
        if (NuSpecialDrawAt((nuhspecial_s *)o->special150, &m)) {
            o->flags148 |= 0x600;
        }
    }
    return 0;
}

int Unk_005028a0(numtx_s *mtx);

struct PowerupMachineSys {
    void *machines;
    i32 count;
    f32 scale; // 0x08
};

struct PowerupWorld {
    u8 pad0[0x5204];
    PowerupMachineSys *machines; // 0x5204
};

// from lb1 batman/powerup_unk.cpp
void FUN_0048b320(void *a, void *b, f32 c, f32 d, i32 unused) {
    AddPartParams p;
    WORLDINFO_s *w = WorldInfo_CurrentlyActive();
    p = Default_ADDPART;
    p.position = (nuvec_s *)a;
    p.velocity = (nuvec_s *)b;
    p.start_radius = ((PowerupWorld *)WORLD)->machines->scale * 4.0f * g_unk00910d28[8].radius;
    p.end_radius = ((PowerupWorld *)WORLD)->machines->scale * 4.0f * g_unk00910d28[8].height;
    p.part_id = 0xa3;
    p.special = &w->lev_objs[163].special;
    p.gravity = AreaPickupGravity;
    if (p.gravity == 0.0f) {
        p.fade_time = 5.0f;
    } else {
        p.stop_fn = PartStop_Flickerer;
    }
    p.lifetime = d;
    p.collision_fn = PartCollide_2D;
    if (VehicleArea == 0) {
        p.collision_fn = PartCollide_3D;
    }
    p.draw_fn = (PART_DRAW)Unk_005028a0;
    p.update_fn = 0;
    p.flags = 0x256;
    if (p.gravity == 0.0f) {
        p.move_fn = FUN_0048af20;
    }
    p.time_step = FRAMETIME;
    p.model_scale = c;
    PART_s *r = AddPart(&p);
    if (r != 0) {
        r->rotation_y = qrand();
        r->force_player_mask = 3;
        *(f32 *)((u8 *)r + 0x224) = NuSinApprox(0x4000) * (((PowerupWorld *)WORLD)->machines->scale * 4.0f);
    }
}

int Unk_004fdf00(numtx_s *mtx);
void FUN_0048cf80(PART_s *part, f32 timestep);

struct PART_s;

void AddOffsetToVec80(char *obj) {
    struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
    NuVecAdd(v, &g_unk0099d6fc, v);
}

struct Pup48b510Level {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

i32 FUN_0048b200(Unk0048d210Obj *o);

// from lb1 batman/powerup_unk.cpp
void FUN_0048b510(void *a, void *b, void *c, f32 d, f32 e, i32 unused) {
    AddPartParams p;
    WORLDINFO_s *w = WorldInfo_CurrentlyActive();
    if (a == 0) {
        return;
    }
    p = Default_ADDPART;
    p.start_radius = g_unk00910d28[5].radius * d;
    p.end_radius = d * g_unk00910d28[5].height;
    p.gravity = AreaPickupGravity;
    p.position = (nuvec_s *)b;
    p.velocity = (nuvec_s *)c;
    p.part_id = 0xf5;
    p.special = &w->lev_objs[245].special;
    p.lifetime = e;
    p.collision_fn = PartCollide_2D;
    if (VehicleArea == 0) {
        p.collision_fn = PartCollide_3D;
    }
    p.update_fn = (PART_ACTION)PartUpdate_Heart;
    p.impact_fn = (PART_ACTION)AddOffsetToVec80;
    p.flags = 0x256;
    if (((Pup48b510Level *)w->current_level)->flags & 0x80000) {
        p.move_fn = (PART_MOVE)FUN_0048b0c0;
        p.recipient = (GameObject_s *)a;
        p.fade_time = g_unk00910f94;
        p.draw_fn = (PART_DRAW)FUN_0048b200;
        p.flags |= 0x400;
    } else {
        p.stop_fn = PartStop_Flickerer;
        p.draw_fn = PartDraw_Flickerer;
        if (p.gravity == 0.0f) {
            p.move_fn = FUN_0048af20;
        }
    }
    p.time_step = FRAMETIME;
    p.model_scale = d;
    PART_s *r = AddPart(&p);
    if (r != 0) {
        r->rotation_y = qrand();
    }
}

i32 FUN_006338d0(struct PickV *o);
void FUN_0048d120(char *o);

i32 FUN_0048d210(Unk0048d210Obj *o);

struct numtx_s;
struct PART_s;

// The early returns are written as !(mag >= lo) / !(vol > 0.0f): the
// NaN-aware `test ah, 0x41/5; jp` forms.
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

struct Unk0048b790Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x13e - 0x3c];
    u16 f13e;
};

void FUN_0048b790(Unk0048b790Obj *o) {
    nuvec_s pos = o->pos;
    o->f13e = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    NuMtxSetRotationY((numtx_s *)o, o->f13e);
    NuMtxTranslate((numtx_s *)o, &pos);
    FUN_00489870((char *)WorldInfo_CurrentlyActive(), &pos);
    PlaySfx("Grv_GuardWeaponLp", &pos);
}

extern i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// from lb1 legogame/unk_004fbc90.cpp
int Unk_0048b870(numtx_s *mtx) {
    int r = PartDraw_Flickerer((PART_s *)mtx);
    if (r != 0) {
        if (WORLD->lev_objs[0xfe].active != 0) {
            numtx_s tmp = *mtx;
            NuSpecialDrawAt(&WORLD->lev_objs[0xfe].special, &tmp);
        }
    }
    return r;
}
