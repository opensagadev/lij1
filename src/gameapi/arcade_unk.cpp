// gameapi/arcade_unk.cpp: ported from lb1.
#include <stddef.h>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/worldinfo_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00938b78 = -0.55f;
i32 Arcade;
static f32 Arcade_NeedTwoPlayers_Scale = 1.0f;
TIMER GameTimer;

i32 Players_BothActive();

bool Arcade_BothPlayersActive(void) {
    return Players_BothActive() != 0;
}

extern signed char g_unk00913958;

i32 FUN_0061f0f0(void) {
    if (Arcade == 0) {
        return g_unk00913958;
    }
    return -1;
}

struct ArcLevel {
    char pad0[0x80];
    u8 idx;
};

struct HubArcadeEntry {
    i16 *text;
    i8 index;
    u8 count;
};

extern HubArcadeEntry HubArcadeEntries[5];

struct ArcSave {
    char b[16];
};

extern AREASAVE_s *Game_AreaSave;

// from lb1 gameapi/arcade_unk.cpp
ArcLevel *FUN_0061f110(i32 *out, ArcLevel **tbl[]) {
    ArcLevel *l = *tbl[HubArcadeEntries[0].index];
    if (l && ((ArcSave *)Game_AreaSave) && ((ArcSave *)Game_AreaSave)[l->idx].b[2] != 0) {
        return l;
    }
    if (out) {
        *out = 1;
    }
    return 0;
}

struct ARCADE_MODE_s {
    i16 *text;
    i32 target;
    u32 flags;
};

struct ARCADEITEM_s {
    char pad0[0xc];
    i8 mode;
};

extern ARCADE_MODE_s Arcade_Mode[];
extern ARCADEITEM_s ArcadeItem;

// from saga-pc legogame/hub.cpp
i32 Arcade_GetMode(u32 *flags) {
    if (Arcade == 0) {
        if (flags != NULL) {
            *flags = 0;
        }
        return -1;
    }
    if (flags != NULL) {
        *flags = Arcade_Mode[ArcadeItem.mode].flags;
    }
    return ArcadeItem.mode;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/menus/screens/arcade.cpp
void Arcade_ResetPanel() {
    Arcade_NeedTwoPlayers_Scale = 1.0f;
}

extern "C" float SeekLinearF(float current, float target, float step);
extern "C" f32 FRAMETIME;

// from lb1 gameapi/arcade_unk.cpp
void Arcade_UpdatePanel(i32 paused) {
    if (Arcade == 0 || paused != 0 || Players_BothActive()) {
        Arcade_NeedTwoPlayers_Scale = 1.0f;
    } else {
        Arcade_NeedTwoPlayers_Scale = SeekLinearF(Arcade_NeedTwoPlayers_Scale, 1.0f, FRAMETIME);
        if (static_cast<i32>(GameTimer.time_elapsed * 2.0f) != static_cast<i32>(GameTimer.last_time_elapsed * 2.0f)) {
            GameAudio_PlaySfx(0x3e, NULL, 0, 0); // saga (TCS) plays 0x35
        }
    }
}

extern "C" char **TTab;
extern i16 *g_unk00ad1d54;

// alpha as i32 here: with u32 VC8 folds the cast into a float-to-unsigned.
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

// from saga legoapi/menus/screens/arcade.cpp
void Arcade_DrawPanel(i32 paused) {
    if (Arcade != 0 && paused == 0 && Players_BothActive() == 0 && g_unk00ad1d54 != 0) {
        f32 pulse = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * (f64)0.2f + (f64)0.8f;
        SmartTextEx(TTab[*g_unk00ad1d54], 0.0f, -0.55f, 1.0f, Arcade_NeedTwoPlayers_Scale * (f64)0.6f,
                    Arcade_NeedTwoPlayers_Scale * (f64)0.6f, Arcade_NeedTwoPlayers_Scale * (f64)0.6f, 0, 255, 0, 0,
                    Arcade_NeedTwoPlayers_Scale * (f64)1.7f, 1, 0, 0, (i32)(pulse * 128.0));
    }
}

extern ADDGAMEMSG AddGameMsg_Default;
extern i32 HubArcadeScore[2];
extern i32 g_unk00911484[5];
extern i32 g_unk00ad1d40[2];
extern "C" void SetBonusWinner(i32 player);
menu_s *NewMenuBatte(i32, i32, i32);
extern i32 g_unk009360e4;
extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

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

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" void GameCam_NewShake(struct GAMECAMERA_s *camera, f32 amount, f32 duration, f32 extra);
extern GAMECAMERA_s *GameCam;
struct GAMEMESSAGE_s;
extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

struct ArcPlayerB88 {
    u32 count;
    f32 f4;
};

struct ArcPlayer {
    u8 gap0[0xb70 - 0x0];
    ArcPlayerB88 *b88;
};

extern GameObject_s *Player[8];

struct ArcCData {
    char pad0[0x16];
    i16 icon_model;
    char pad18[0x30];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

struct ArcGCData {
    u8 pad0[0x1a0 - 0x0];
    u8 variant;
    u8 pad1a1[0x1cc - 0x1a1];
};
struct GAMECHARACTERDATA_s;
extern "C" GAMECHARACTERDATA_s *GCDataList;
extern i32 g_unk009361f8;
extern i32 g_unk009361f0;
extern i32 g_unk009361ec;

// from lb1 gameapi/arcade_unk.cpp
void Arcade_AwardPoint(i32 player_index, i32 reset_score, i32 unused) {
    ADDGAMEMSG message = AddGameMsg_Default;
    NUVEC position;
    char text[32];
    i32 earned;
    i32 goal;
    i32 icon;
    i32 character_id;
    if (reset_score != 0) {
        HubArcadeScore[player_index] = 0;
        earned = 1;
    } else {
        if (BonusWinner != -1) {
            return;
        }
        if (Players_BothActive()) {
            earned = 1;
            goal = g_unk00911484[HubArcadeEntries[2].index];
            g_unk00ad1d40[player_index]++;
            if (goal > 0 && g_unk00ad1d40[player_index] >= goal) {
                SetBonusWinner(player_index);
                BonusWinFlag = 0;
                NewMenuBatte(g_unk009360e4, -1, -1);
                HubArcadeScore[player_index]++;
            }
        } else {
            earned = 0;
            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
            NewRumbleAllPlayers(0.0f, 0.2f, 0, 1);
        }
    }
    if (earned != 0) {
        GameCam_Judder(NULL, qrand() < 0x8000 ? -0.6f : 0.6f, 2, 0);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 1);
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        GameAudio_PlaySfx(0x35, NULL, 0, 0);
        GameAudio_PlaySfx(0x2f, NULL, 0, 0);
    }
    if (reset_score != 0) {
        NuSPrintf(text, "%i", HubArcadeScore[player_index]);
    } else {
        NuSPrintf(text, "%i", g_unk00ad1d40[player_index]);
    }
    if (player_index == 0) {
        position.x = -0.015f;
        message.b4f = 8;
    } else {
        position.x = 0.015f;
        message.b4f = 2;
    }
    position.y = STATSPOSY;
    position.z = 1.0f;
    message.text = text;
    message.target_position = message.position = &position;
    message.scale = 0.7f;
    message.target_scale = 2.1f;
    message.flags = 0x4028;
    message.duration = 2.0f;
    AddGameMsg(&message);
    if (reset_score != 0) {
        return;
    }
    if (earned == 0) {
        Arcade_NeedTwoPlayers_Scale = 1.5f;
        return;
    }
    character_id = *(i16 *)((char *)((ArcPlayer *)Player[player_index]) + 0x150c);
    icon = ((ArcCData *)CDataList)[character_id].icon_model;
    if (icon == -1) {
        return;
    }
    if (((ArcGCData *)GCDataList)[character_id].variant == 0 && icon != g_unk009361f8) {
        icon++;
    }
    position.x = 0.0f;
    position.y = g_unk00938b78;
    position.z = 1.0f;
    message = AddGameMsg_Default;
    message.scale = 0.333f;
    message.target_scale = 0.555f;
    message.position = &position;
    message.special = &WORLD->lev_objs[icon].special;
    message.flags = 0x14120;
    message.duration = 2.5f;
    AddGameMsg(&message);
    {
        i32 marker = player_index == 0 ? g_unk009361f0 : g_unk009361ec;
        if (WORLD->lev_objs[marker].active != 0) {
            message.special = &WORLD->lev_objs[marker].special;
            AddGameMsg(&message);
        }
    }
}

void Arcade_AwardPoint(i32 player_index, i32 a, i32 extra);
extern i32 Arcade_PlayerKills[2];

void Arcade_PlayerKilled(i32 player_index, i32 extra) {
    if ((player_index == 0 || player_index == 1) && (Arcade_Mode[ArcadeItem.mode].flags & 1) != 0) {
        if (Players_BothActive()) {
            ++Arcade_PlayerKills[player_index];
            Arcade_AwardPoint(player_index, 0, extra);
        } else {
            Arcade_AwardPoint(player_index, 0, 0);
        }
    }
}

struct HubArcadeMode {
    i16 *text;
    u32 target;
    u32 flags;
};

extern ARCADE_MODE_s Arcade_Mode[];
extern i32 g_unk00acc688[2];

// from lb1 gameapi/arcade_unk.cpp
void Arcade_AIKilled(i32 p) {
    if ((p == 0 || p == 1) && (((HubArcadeMode *)&Arcade_Mode)[HubArcadeEntries[1].index].flags & 2)) {
        if (Players_BothActive()) {
            g_unk00acc688[p] += 1;
            PlaySfx("env_padLight_on", NULL);
            if (((ArcPlayer *)Player[p]) && ((ArcPlayer *)Player[p])->b88) {
                ((ArcPlayer *)Player[p])->b88->f4 = 1.5f;
            }
            if (g_unk00acc688[p] >= ((HubArcadeMode *)&Arcade_Mode)[HubArcadeEntries[1].index].target) {
                Arcade_AwardPoint(p, 0, 0);
                g_unk00acc688[0] = 0;
                g_unk00acc688[1] = 0;
                if (((ArcPlayer *)Player[p == 0]) && ((ArcPlayer *)Player[p == 0])->b88) {
                    ((ArcPlayer *)Player[p == 0])->b88->f4 = 1.5f;
                }
            }
        } else {
            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
            if (((ArcPlayer *)Player[p]) && ((ArcPlayer *)Player[p])->b88) {
                ((ArcPlayer *)Player[p])->b88->f4 = 1.5f;
            }
            Arcade_NeedTwoPlayers_Scale = 1.5f;
        }
    }
}

extern ARCADE_MODE_s Arcade_Mode[];

// from lb1 gameapi/arcade_unk.cpp
void FUN_0061f7f0(i32 player_index, u32 *score, u32 previous_score) {
    ArcPlayer *object;
    ArcPlayerB88 *packet;
    i32 other;
    if ((player_index != 0 && player_index != 1) || (((HubArcadeMode *)&Arcade_Mode)[HubArcadeEntries[1].index].flags & 4) == 0) {
        return;
    }
    if (Players_BothActive()) {
        object = (ArcPlayer *)Player[player_index];
        if (object == NULL || object->b88 == NULL) {
            return;
        }
        packet = object->b88;
        if (packet->count < ((HubArcadeMode *)&Arcade_Mode)[HubArcadeEntries[1].index].target) {
            return;
        }
        Arcade_AwardPoint(player_index, 0, 0);
        object = (ArcPlayer *)Player[0];
        if (object != NULL && object->b88 != NULL) {
            object->b88->count = 0;
        }
        object = (ArcPlayer *)Player[1];
        if (object != NULL && object->b88 != NULL) {
            object->b88->count = 0;
        }
        if (player_index == 0) {
            other = 1;
        } else {
            other = 0;
        }
        object = (ArcPlayer *)Player[other];
        if (object != NULL && object->b88 != NULL) {
            object->b88->f4 = 1.5f;
        }
    } else {
        *score = previous_score;
        Arcade_NeedTwoPlayers_Scale = 1.25f;
    }
}

// from lb1 gameapi/unk_00648950.cpp
// The empty report function: variadic, and its callers keep ecx across it.
void Unk_0061f8e0(...) {
}
