// legogame/gamestatus.cpp: ported from saga-pc.
#include <new>
#include <stdio.h>
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/utilities.h"
#include "legogame/gamestatus.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

f32 getFinishedStatusAlpha(STATUSPACKET_s *packet) {
    if (packet->stage->type == STATUS_STAGE_FADE || packet->stage->type == STATUS_STAGE_SAVE) {
        return 0.0f;
    }
    if (packet->stage->type == STATUS_STAGE_EXIT) {
        if (packet->stage->step_time < 1.0f) {
            f32 alpha = 1.0 - (f64)packet->stage->step_time;
            return alpha;
        }
        return 0.0f;
    }
    if (packet->stage->type == STATUS_STAGE_GOLD_BRICK) {
        if (packet->stage->step == STATUS_STEP_START) {
            return 1.0f;
        }
        if (packet->stage->step_time < 1.0f) {
            f32 alpha = 1.0 - (f64)packet->stage->step_time;
            return alpha;
        } else {
            f32 fade_start = (f64)packet->stage->step_duration - 1.0;
            if (packet->stage->step_time >= fade_start) {
                f32 alpha = ((f64)packet->stage->step_time - (f64)fade_start) / ((f64)packet->stage->step_duration - (f64)fade_start);
                return alpha;
            }
            return 0.0f;
        }
    }
    if (packet->stage == NULL) {
        return 0.0f;
    }
    return 1.0f;
}

void PlaySfx(char *name, nuvec_s *pos);

// from lb1 batman/unk_004782f0.cpp
void FUN_004775a0(STATUS_STAGE_s *stage, void *packet, f32 elapsed) {
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 6.5f;
            break;
        case 1: {
            f32 previous = stage->step_time;
            stage->step_time = stage->step_time + elapsed;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage((STATUSPACKET_s *)packet);
            } else if (previous < 0.5f && stage->step_time >= 0.5f) {
                GameAudio_PlaySfx(0x34, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (previous < 4.0f && stage->step_time >= 4.0f) {
                PlaySfx("Char_Icon_App", 0);
            }
            break;
        }
    }
}

// from lb1 batman/unk_004782f0.cpp
void FUN_00477d70(i32 unused, STATUSPACKET_s *packet) {
    NextStatusStage(packet);
}

f32 iconalphaoverride = 0;
f32 StatusAllMiniKitsY = -0.5f;
f32 StatusIconY = 0;

// from lb1 legogame/unk_00679840.cpp
extern char g_unk00ad33c0[];

const char *FUN_004751e0() {
    return g_unk00ad33c0;
}

struct oaMessage {
    int w0;
    int w4;
};

// from lb1 legogame/pc/openautomate_unk.cpp
extern "C" void oaInitMessage(struct oaMessage **message) {
    memset(*message, 0, sizeof(**message));
}

// from lb1 legogame/unk_00431950.cpp
i32 Unk_00475230(void) {
    return 0;
}

// from lb1 legogame/unk_00431950.cpp
i32 Unk_00475240(void) {
    return 0;
}

void Coins_LSW_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    u32 remaining;
    StatusIconY = StatusIconsOnOff(1.0f);
    remaining = packet->coins_remaining[0] + packet->coins_remaining[1];
    IncreaseScore(packet->score, remaining, 0);
    packet->coins_remaining[0] = 0;
    packet->coins_remaining[1] = 0;
    NextStatusStage(packet);
}

struct Unk47e300State {
    u8 gap0[0x14 - 0x0];
    i32 state;
    f32 time;
    f32 duration;
};

struct Unk47e030Area {
    u8 pad0[0x7c];
    u8 flags; // 0x7c
};

struct Unk47e030Packet {
    u8 gap0[0x14 - 0x0];
    Unk47e030Area *area;
    u8 pad18[0xac - 0x18];
    u8 active[2];
    u8 challenge;
    u8 mission;
    u8 padb0[0xb8 - 0xb0];
    u32 flags;
    u8 padbc[0xc2 - 0xbc];
    u8 choice;
    u8 padc3[0x124 - 0xc3];
    i16 next_area;
};

extern i32 g_unk00ad1270;

struct GAMEPAD_s {
    u8 pad0[0x8 - 0x0];
    u32 buttons_pressed; // 0x8
    u8 padc[0x10 - 0xc];
    u32 left_pressed; // 0x10
    u8 pad14[0x60 - 0x14];
};

extern GAMEPAD_s GamePad[64];
extern u32 g_unk00933178;

struct Unk47e030Save {
    u8 complete;
    u8 pad1[11];
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern i32 g_unk00ad1884;
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad0[0x14 - 0x0];
    u8 *area;
    u8 pad18[0x1c - 0x18];
    u32 *score;
    u8 pad20[0x84 - 0x20];
    u32 remaining[2];
    u32 collected[2];
    u8 pad94[0xae - 0x94];
    u8 challenge;
    u8 mission;
    u8 padb0[0xb8 - 0xb0];
    u32 flags;
    u8 padbc[0xbd - 0xbc];
    u8 count_c1;
    u8 padbe[0x134 - 0xbe];
    Unk47c410Kind *kind;
};

void CollectCharcters_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (stage->step == 0) {
        stage->step = 1;
    }
    while (StatusNewCharacterIds[(i32)((u32)stage->step - 1u)] != -1) {
        AddToCollection(StatusNewCharacterIds[(i32)((u32)stage->step - 1u)]);
        stage->step = (i32)((u32)stage->step + 1u);
    }
    NextStatusStage(packet);
    NextStatusStage(packet);
}

typedef struct AREADATA_s {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0xac - 0x80];
} AREADATA;

COLLECTION_s *VehicleArea_GetCollection(AREADATA *area);
extern COLLECTION_s g_unk009c58b8;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern f32 g_unk00965968;
#define FUN_0073c990(e) ((i32)(e))

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}
struct Unk00640b80Collection;
extern i16 g_unk00ad1260[];
extern i32 g_unk009c6214;
void PlaySfx(char *name, nuvec_s *pos);
extern i32 g_unk009c6218;
struct CollectEntry_s;
extern f32 MissionPlayerIconSize;
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;

struct Unk47ea60Name {
    i16 text;
};

struct Unk_GameObject1144 {
    char pad0[0x10];
    Unk47ea60Name *name; // 0x10
    char pad14[0x18 - 0x14];
    u8 type; // 0x18
    char pad19[0x50 - 0x19];
};
typedef struct nuhspecial_s NUHSPECIAL;
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);
struct TextFontView;
i32 Text_SelectFont(TextFontView *t);
extern WORLDINFO_s *WORLD;
struct Unk4a84c0Cd2;

struct Unk4a6580Cdata {
    u32 f0;
    u32 flags;
    u32 f8;
    u32 fc;
    i32 f10;
    u8 pad14[0x24 - 0x14];
    Unk4a84c0Cd2 *p24;
    u8 pad28[0x34 - 0x28];
    f32 f34;
    u8 pad38[0x48 - 0x38];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern i32 g_unk00966b58;
extern i32 g_unk00966b5c;
extern i32 g_unk00ad1a08;
struct TextResetView;
void TextResetState_0059ef00(TextResetView *view);

void FUN_00479820(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);

f32 StatusCollectionY = -0.5f;

void CollectCharactersOff_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
}

void CollectCharactersOff_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case STATUS_STEP_START:
            stage->step = STATUS_STEP_RUNNING;
            stage->step_time = 0.0f;
            stage->step_duration = 1.0f;
            break;
        case STATUS_STEP_RUNNING: {
            f32 accumulated = stage->step_time;
            accumulated += elapsed;
            stage->step_time = accumulated;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
            }
            break;
        }
    }
}

void CollectCharactersOff_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    COLLECTION_BUILD *collection = (packet->result_flags & STATUSPACKET_VEHICLE_AREA) != 0 ? &VehicleCollection : &CharacterCollection;
    if (current == 0) {
        return;
    }
    if (stage->step <= STATUS_STEP_START) {
        alpha = 1.0f;
    } else {
        f32 time = stage->step_time;
        f32 duration = stage->step_duration;
        f32 ratio;
        if (time != 0.0f && duration != 0.0f) {
            ratio = time / duration;
        } else {
            ratio = 0.0f;
        }
        alpha = 1.0f - ratio;
    }
    Collection_Draw(collection, 0.0f, StatusCollectionY, collection->scale, NULL, alpha, 0);
}

// from lb1 batman/unk_004782f0.cpp
void FUN_00479e90(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (stage->type == 0x1a && packet->mission_state == 2) {
        *packet->score = packet->reward_score;
    }
    if (stage->type == 0x17 && packet->challenge_state == 2) {
        *packet->score = packet->reward_score;
    }
    NextStatusStage(packet);
}

// from lb1 legogame/unk_004782f0.cpp
void Unk_0047ade0(void *stage, STATUSPACKET_s *packet) {
    NextStatusStage((STATUSPACKET_s *)((struct StatusPacket64 *)packet));
}

void Unk_0047b140(void) {
}

// from lb1 legogame/unk_004782f0.cpp
void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
    f32 prev;
    f32 now;
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 4.0f;
            break;
        case 1:
            SetDrawGoldBrick(packet, packet->current_gold_brick);
            prev = stage->step_time;
            now = stage->step_time + dt;
            stage->step_time = now;
            if (stage->step_duration <= now) {
                NextStatusStage(packet);
                return;
            }
            if (prev < 0.5f && now >= 0.5f) {
                if (packet->new_best_time != 0.0f) {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            break;
    }
}

void FUN_0064fa60(StatusPacket64 *packet, f32 position, i32 alpha);

void Unk_0047c150(void) {
}

extern f32 g_unk00ad12a4;
extern i16 g_unk009cd788;
void FUN_004de370(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);
struct Unk0064cdd0Entry;

struct StatusPacket64d2c0 {
    void *lsw_packet;
    i32 (*init_callback)(void *world, StatusPacket64d2c0 *p);
    void *callback_08;
    void *callback_0c;
    void *callback_10;
    void (*area_callback)(struct StatusAreaData64d2c0 *area);
    void (*completed_callback)(StatusPacket64d2c0 *p);
    void (*final_callback)(StatusPacket64d2c0 *p);
    struct StatusAreaData64d2c0 *area;
    struct StatusEpisode64d2c0 *episode;
    struct MISSIONDATA_s *mission;
    char rumble0[0x14];
    char rumble1[0x14];
    f32 area_time;
    f32 collected_score;
    f32 true_hero_target;
    f32 true_hero_percent;
    f32 previous_best_time;
    f32 new_best_time;
    f32 elapsed_time;
    f32 f70;
    u32 previous_best_score;
    u8 pad78[0x7c - 0x78];
    u32 new_best_score;
    u32 reward_score;
    u32 time_reward_score;
    u32 final_reward_score;
    u32 coins_remaining[2];
    u32 coins_collected[2];
    i32 new_minikits;
    i32 fa0;
    i32 fa4;
    i16 player_models[2];
    u8 player_active[2];
    u8 challenge_state;
    u8 mission_state;
    f32 superstory_time;
    u32 superstory_score;

    union {
        struct {
            u32 init : 1;
            u32 f1 : 1;
            u32 true_hero : 1;
            u32 next_in_chapter : 1;
            u32 minikit_gold : 1;
            u32 bonus_winner : 1;
            u32 free_play : 1;
            u32 vehicle : 1;
            u32 bonus : 1;
            u32 super_bonus : 1;
            u32 super_story : 1;
            u32 paused : 1;
            u32 f12 : 1;
        } flags;

        u32 flag_bits;
    };

    u8 status_flags;
    u8 minikit_count;
    u8 minikit_max;
    u8 fc4;
    i8 current;
    u8 padc1[0xc3 - 0xc1];
    u8 newly_completed;
    u8 previous_completion;
    u8 previous_gold_bricks;
    u8 displayed_gold_bricks;
    u8 completion_shown;
    i8 pending_area;
    u8 padc9[0xd0 - 0xc9];
    i8 stage_types[0x28];
    u8 stage_enabled[0x28];
    i8 chapter;
    u8 pad121[0x122 - 0x121];
    i16 area_id;
    i16 next_area;
    u8 pad126[0x12c - 0x126];
    i8 episode_id;
    u8 gap12d[0x130 - 0x12d];
    struct Unk432ff0Stage *stage;
    struct Unk0064cdd0Entry *next_stage;
};

extern StatusPacket64d2c0 g_unk00ad18a8;
extern i32 g_unk00ab0878[];

void Unk_0047c6d0(void) {
}

void ChallangeCash_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    NUVEC position = {0.0f, StatusAllMiniKitsY, 1.0f};
    if (current == 0) {
        return;
    }
    if (stage->step == STATUS_STEP_START) {
        iconalphaoverride = 0.0f;
        return;
    }
    if (stage->step_time >= 0.5f) {
        iconalphaoverride = 1.0f;
    } else {
        iconalphaoverride = stage->step_time + stage->step_time;
    }
    if (stage->step_time < 2.0f && NuFmod(stage->step_time, 0.2f) >= (f64)0.1f) {
        i32 second_player = (packet->flags_word >> 5) & 1;
        f32 winner_x = second_player == 0 ? -0.675f : 0.675f;
        SmartTextEx(TTab[g_unk009c5140], winner_x, STATSPOSY, 1.0f, 0.7f, 0.7f, 0.7f, second_player != 0 ? 8 : 2, 0, 255, 0, 0.35f, 1, NULL,
                    0, (i32)(iconalphaoverride * 128.0));
    }
    if (stage->step == CHALLENGE_CASH_STEP_COUNT) {
        AddGameMessage(TTab[dat_008806e8], &position, 0.7f, &position, 0.7f, 255, 0, 127, GAMEMSG_DRAW_SCALE | GAMEMSG_FADE, 2.0f);
    }
}

// from lb1 batman/unk_004782f0.cpp
void FUN_0047cc10(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    if (stage->step >= 0) {
        stage->step_time = (f64)elapsed + (f64)stage->step_time;
    }
    if (stage->step_time >= stage->step_duration) {
        NextStatusStage(packet);
        if (packet->current_gold_brick < packet->stage_count - 1) {
            stage->step_duration = 0.1f;
        } else {
            FinishStatusPacket(packet->prompt_choice);
        }
    }
}

i32 MenuAutosaveBusyCheck(void);
void Text_FillInExtendedSaveInfo(void);
i32 TriggerAutoSave(void);

// from lb1 batman/unk_004782f0.cpp
void FUN_0047cc90(STATUS_STAGE_s *s, STATUSPACKET_s *p, f32 dt) {
    f32 x;
    switch (s->step) {
        case 0:
            s->step = 1;
            s->step_time = 0.0f;
            s->step_duration = 0.5f;
            return;
        case 1:
            x = dt + s->step_time;
            s->step_time = x;
            if (s->step_duration < x) {
                if (MenuAutosaveBusyCheck() == 0) {
                    s->step = 2;
                    Text_FillInExtendedSaveInfo();
                    if (TriggerAutoSave() == 0) {
                        s->step = 3;
                        NewMenu(1000, -1, -1);
                    }
                }
            }
            return;
        case 2:
        case 3:
            if (MenuAutosaveBusyCheck() == 0) {
                s->step = 4;
                s->step_time = 0.0f;
                s->step_duration = 1.0f;
            }
            return;
        case 4:
            x = dt + s->step_time;
            s->step_time = x;
            if (s->step_duration <= x) {
                u32 f = p->flags_word;
                if (!(f & 0x400) && p->prompt_choice == 0 && !(f & 0x40) && p->mission_state == 0 && p->challenge_state == 0) {
                    p->flags_word = f | 0x1000;
                }
                NextStatusStage(p);
            }
            return;
    }
}
