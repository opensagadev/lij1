// legogame/powerup_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>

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

extern f32 g_unk00910d24;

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

extern Unk0093e348 g_unk00910d28[10];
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
void MiniKit_Tick(Unk00647b60Obj *o);
struct Unk00647c10Msg;
void FUN_00647c10(Unk00647c10Msg *msg, NUVEC *pos, f32 scale);
extern struct TIMER_s g_unk00a90c38;

struct Unk48cae0Piece {
    char name[8];
    i16 level;
    i16 pad;
    u8 padc[0x13 - 0xc];
};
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

extern f32 g_unk00910f94;
extern f32 g_unk00910f98;
extern f32 g_unk00910f9c;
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

extern AddPartParams Default_ADDPART;
extern f32 AreaPickupGravity;
void PartStop_Flickerer(PART_s *part);
void PartCollide_2D(PART_s *part);
void PartCollide_3D(PART_s *part);
int Unk_004fdf00(numtx_s *mtx);
void FUN_0048cf80(PART_s *part, f32 timestep);
PART_s *AddPart(AddPartParams *part);

struct PART_s;

void AddOffsetToVec80(char *obj) {
    struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
    NuVecAdd(v, &g_unk0099d6fc, v);
}

void PartUpdate_Heart(struct Unk00636080Obj *o);
i32 FUN_006338d0(struct PickV *o);
void FUN_0048d120(char *o);

struct Unk0048d210Obj {
    char pad0[0x100];
    f32 f100;
    char pad104[0x148 - 0x104];
    u32 flags148;
    char pad14c[4];
    char special150[4];
};

i32 FUN_0048d210(Unk0048d210Obj *o);
i32 PartDraw_Flickerer(PART_s *part);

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
