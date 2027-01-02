// gameapi/unk_006229b0.cpp: ported from lb1.
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/legogame/game_types.h"
#include <stdio.h>
f32 g_unk00966b44 = 6.0f;
f32 g_unk00966b60 = 0.715f;
f32 g_unk00966b64 = -0.666f;
f32 g_unk00966b68 = 0.6f;
f32 g_unk00938d14 = 0.035f;
f32 g_unk00938d24 = -0.5f;
f32 g_unk00966b88 = 0.5f;
f32 g_unk00966b8c = -0.425f;

struct Unk0064cdd0Entry {
    char pad0[0xc];
    i32 id;
    char pad1[0x2c - 0x10];
};

struct RumbleSlot621300 {
    f32 f0; // amount
    f32 f1; // time left
    f32 f2; // duration
    f32 f3; // buzz time
    u8 b;   // buzz frames
    u8 pad[3];
};

extern RumbleSlot621300 g_unk00ad2424[];
extern u8 g_unk00ad24a4[];

struct STATUS_STAGE_s {                                                                          // size 0x20
    void (*draw_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, i32 arg2);   // 0x00
    void (*update_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, f32 arg2); // 0x04
    void (*skip_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1);             // 0x08
    i32 type;                                                                                    // 0x0c
    i16 panel_object;  // 0x10 level object drawn on the background grid
    u8 shown;          // 0x12
    u8 pad_13;         // 0x13
    i32 step;          // 0x14
    f32 step_time;     // 0x18
    f32 step_duration; // 0x1c
};

extern "C" struct STATUS_STAGE_s *StatusStages;

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

/* STATUS_STAGE_s.step: StatusStage_Reset sets STATUS_STEP_WAITING until the status background starts the stage
 * (DrawStatusBG_*); each update callback sets itself up in STATUS_STEP_START. The stages with one timed step run
 * it as STATUS_STEP_RUNNING; the others name their steps in gamestatus.c and status_alternate.cpp. The prompt
 * stage waits for the choice in PROMPT_STEP_CHOOSE. */
#define STATUS_STEP_WAITING -1

struct EDATA_s {
    i16 name_id;      // 0x00
    i16 text_id;      // 0x02
    i16 area_ids[10]; // 0x04
    u8 area_count;    // 0x18
    u8 regular_areas; // 0x19
    u8 index;         // 0x1a
    u8 flags;         // 0x1b
};

struct StatusLighting64 {
    char pad0[0xb0];
    NUVEC colour[3];
    NUVEC direction[3];
    NUVEC ambient;
};

struct MISSIONDATA_s {
    i16 find_character;   // 0x00
    i16 level;            // 0x02
    i16 name_id;          // 0x04
    i16 text_id;          // 0x06
    i32 bounty;           // 0x08
    i32 alternate_bounty; // 0x0c
    u16 time;             // 0x10
    i8 index;             // 0x12
    u8 unknown_13[5];     // 0x13
};

struct MISSIONSYS {
    char pad0[4];
    struct MISSIONDATA_s *active;
    TIMER timer;
};

struct STATUSPACKET_s {
    void *lsw_packet;
    i32 (*init_callback)(void *world, STATUSPACKET_s *p);
    i32 (*finish_callback)(void *world, STATUSPACKET_s *packet, i32 arg); // 0x08
    void (*reset_callback)(STATUSPACKET_s *packet);                       // 0x0c
    void (*draw_background_callback)(STATUSPACKET_s *packet);
    void (*area_callback)(struct AREADATA_s *area);    // 0x14
    i32 (*completed_callback)(STATUSPACKET_s *packet); // 0x18
    struct AREADATA_s *area;                           // 0x1c
    struct EDATA_s *episode;                           // 0x20
    u32 *score;                                        // 0x24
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
    u32 new_best_score;
    u32 original_score;
    u32 reward_score;
    u32 time_reward_score;
    u32 final_reward_score;
    u32 coins_remaining[2];
    u32 coins_collected[2];
    i32 new_minikits;
    i32 fa0;
    u32 fa4;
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
    u8 stage_count;
    i8 current;
    u8 padc1[0xc2 - 0xc1];
    u8 choice;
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
    i8 episode_id;
    u8 gap127[0x128 - 0x127];
    STATUS_STAGE_s *previous2;
    STATUS_STAGE_s *previous;
    STATUS_STAGE_s *stage;
    STATUS_STAGE_s *next_stage;
    i16 messages[16];
};

static void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 buzz, i32 priority) {
    RumbleSlot621300 *r = g_unk00ad2424;
    for (i32 i = 0; i < 2; i++, r++) {
        if (g_unk00ad24a4[i] != 0 && (pad == -1 || pad == i)) {
            if (duration > 0.0f) {
                if (r->f1 <= 0.0f || r->f1 / r->f2 * r->f0 < duration) {
                    r->f1 = r->f2 = r->f0 = duration;
                }
            }
            if (buzz > r->f3) {
                r->f3 = buzz;
            }
            if (priority > 0 && ++priority > r->b) {
                r->b = (u8)priority;
            }
        }
    }
}

struct SCOREMULTIPLIER_s {
    u32 coins; // 0x00
};

struct MISSIONSAVE_s {
    f32 best_times[20]; // 0x00
    u8 completed[20];   // 0x50
};

struct STATUSPACKET_LSW_s {
    char pad0[7];
    u8 flags; // 0x07
};

typedef struct EPISODESAVE_s {
    f32 superstory_time_limit;   // 0x0
    u32 superstory_score_target; // 0x4
    u8 superstory_complete;      // 0x8
    u8 pad9[0xc - 0x9];
} EPISODESAVE;

extern STATUSPACKET_s g_unk00ad18a8;
extern "C" f32 StatusIconY;
extern i32 g_unk00ad1db4;
extern i32 currentminikit;
extern "C" f32 CoinTotalScale;
extern GameObject_s *Player[8];
extern i32 SuperStory;
extern "C" i32 FreePlay;
extern i32 ChallengeMode;
extern i32 g_unk009c43a4;
extern "C" struct MISSIONDATA_s *Mission_Active(MISSIONSYS *ms);
extern "C" i32 Mission_CurrentState(MISSIONSYS *system);
extern MISSIONSYS *MissionSys;
extern MISSIONSAVE_s *g_unk00ad08d0;
extern u32 *g_unk00aab284;
extern "C" STATUSCOLLECT_s *CustomiserCompletionSave;
extern AREADATA_s *ADataList;
extern AREASAVE_s *Game_AreaSave;
extern EDATA_s *EDataList;
extern struct EPISODESAVE_s *EpisodeSave;
extern LEVELDATA_s *NewLData;
extern LEVELDATA_s *STATUS_LDATA;
extern TIMER SuperStoryTimer;
extern TIMER ChallengeTimer;
extern TIMER_s g_unk00a90c18;
extern TIMER_s g_unk00a90c88;
extern i32 SuperStoryScore;
extern i32 BonusWinner;
extern i32 EpisodeGoldBrickForSuperStory;
extern i32 EpisodeGoldBrickForSuperBonus;
extern "C" i32 hub_from_superstory;
extern i32 hub_startoutsidebonusdoor_area;
extern i32 g_unk00aab22c;
extern i32 g_unk00aab2a8;
extern i32 g_unk00aab2ac;
extern i32 g_unk00aab2b0;
extern i32 g_unk00aab2b4;
extern i32 g_unk00aab2b8;
extern i32 g_unk00aab2bc;
extern i32 g_unk00aab2c0;
extern i32 g_unk00aab2c4;
extern i32 g_unk00aab2c8;
extern i32 g_unk00aab2e0;
extern i32 g_unk00aab2e4;
extern i32 g_unk00aab2e8;
extern i32 g_unk00aab2ec;
extern i32 g_unk00aab2f8;
extern i32 g_unk00aab2fc;
extern i32 g_unk00aab300;
extern i16 *g_unk00a902a4;
extern i16 *g_unk00a902ac;
extern i16 *g_unk00a902b0;
extern i16 *g_unk00a902b4;
extern i16 *g_unk00a902c4;
extern i16 *g_unk00a902c8;
extern "C" i16 dat_008806e8;
extern i16 g_unk009ad3d0;
extern i16 *g_unk00ad2550;
extern u8 *g_unk00ad1d3c;
extern i32 g_unk00aca428;
extern i32 g_unk00acc660;
extern i32 g_unk00ad20f4;
extern i32 g_unk009b5598;
void AddToCompletionPoints(u32 points);
void IncreaseScore(u32 *total, u64 amount, i32 apply_multiplier);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void FUN_0061ef70(i32 idx);
extern "C" i32 Episode_IsComplete(EDATA_s *episode, i32 *count);
i32 FUN_0061fcd0(EDATA_s *o, u32 mask, u32 value);
void FUN_005eb880(i32 v);
i32 HaveAllMiniKits(AREASAVE_s *save);
i32 AddToCollection(i32 id);

struct RUMBLE_PACKET_RESOURCE;
extern "C" void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
extern "C" void StatusPacket_Clear(STATUSPACKET_s *packet);
extern "C" i32 AddGoldBrickMessage(STATUSPACKET_s *packet, i16 brick);
extern "C" void AddStatusStage(STATUSPACKET_s *packet, i32 type, i32 gold_brick_enabled);
extern "C" void NextStatusStage(STATUSPACKET_s *packet);
STATUS_STAGE_s *FindStatusStage(i32 type);
extern i32 goldbrickmsgcount;

static void AddStageInline(STATUSPACKET_s *packet, i32 type, i32 gold) {
    packet->stage_types[packet->stage_count] = (i8)type;
    packet->stage_enabled[packet->stage_count] = (u8)gold;
    ++packet->stage_count;
}

static void StatusStage_Reset(STATUS_STAGE_s *stage) {
    if (stage != NULL) {
        stage->step = STATUS_STEP_WAITING;
        stage->step_time = 0.0f;
        stage->shown = 0;
        stage->step_duration = 1.0f;
    }
}

void FUN_00621640(WORLDINFO_s *world) {
    STATUSPACKET_s *p = &g_unk00ad18a8;
    i32 i;
    i32 area;
    i32 episode;
    i32 completed_episode;
    if (p->lsw_packet == 0) {
        return;
    }
    for (i = 0; StatusStages[i].type != -1; ++i) {
        StatusStage_Reset(&StatusStages[i]);
    }
    StatusPacket_Clear(p);
    StatusIconY = STATSPOSY;
    p->flags.init = 0;
    g_unk00ad1db4 = 0;
    currentminikit = 0;
    ResetRumble((RUMBLE_PACKET_RESOURCE *)p->rumble0);
    ResetRumble((RUMBLE_PACKET_RESOURCE *)p->rumble1);
    CoinTotalScale = 1.0f;
    goldbrickmsgcount = 0;
    if (netclient == 0) {
        for (i = 0; i < 2; ++i) {
            if (Player[i] != 0) {
                p->player_models[i] = Player[i]->type15b0;
                p->player_active[i] = (u8)((Player[i]->flags1fc >> 7) & 1);
                if (Player[i]->score_multiplier != 0) {
                    p->coins_remaining[i] = Player[i]->score_multiplier->coins;
                } else {
                    p->coins_remaining[i] = 0;
                }
                ++p->status_flags;
            } else {
                p->player_models[i] = -1;
            }
        }
    }
    if (p->status_flags == 2) {
        p->flags.super_story = SuperStory;
        p->flags.free_play = FreePlay;
        p->flags.paused = g_unk009c43a4;
        p->stage_count = 0;
        p->flags.f12 = 0;
        p->mission = Mission_Active(0);
        if (p->mission != 0) {
            p->mission_state = (u8)Mission_CurrentState(0);
        } else {
            p->mission_state = 0;
        }
        p->challenge_state = (u8)ChallengeMode;
        g_unk009c43a4 = 0;
        area = (i8)world->i124;
        p->flags.next_in_chapter = 0;
        p->score = g_unk00aab284;
        p->next_area = -1;
        p->pending_area = -1;
        p->previous_completion = CustomiserCompletionSave->completion_points;
        p->displayed_gold_bricks = p->previous_gold_bricks = CustomiserCompletionSave->gold_bricks;
        p->newly_completed = 0;
        p->completion_shown = 0;
        p->flags.vehicle = 0;
        p->flags.bonus = 0;
        p->flags.super_bonus = 0;
        p->area_id = (i16)area;
        if (area != -1) {
            p->area = &ADataList[area];
            p->episode_id = (i8)p->area->episode_index;
            episode = p->episode_id;
            if (episode != -1) {
                p->episode = &EDataList[(i8)p->area->episode_index];
            }
            p->chapter = (i8)p->area->area_index;
            if ((p->area->flags & 1) != 0) {
                p->flags.vehicle = 1;
            }
            if ((p->area->flags & 4) != 0) {
                p->flags.bonus = 1;
            }
            if ((p->area->flags & 0x100) != 0) {
                p->flags.super_bonus = 1;
            }
        } else {
            p->area = 0;
            p->episode = 0;
            area = -1;
            episode = -1;
            p->chapter = -1;
        }
        if (p->init_callback(world, p) != 0) {
            return;
        }
        if (p->flags.super_story) {
            if (NewLData == STATUS_LDATA || (WORLD->i114 && WORLD->current_level == STATUS_LDATA) ||
                (!WORLD->i114 && WORLD->current_level == STATUS_LDATA)) {
                i32 gold = 0;
                p->previous_best_score = (u32)EpisodeSave[episode].superstory_score_target;
                p->previous_best_time = EpisodeSave[episode].superstory_time_limit;
                p->superstory_time = SuperStoryTimer.time_elapsed;
                p->superstory_score = SuperStoryScore;
                if (episode != -1) {
                    if (EpisodeSave[episode].superstory_time_limit > p->superstory_time) {
                        p->new_best_time = p->superstory_time;
                        EpisodeSave[episode].superstory_time_limit = p->superstory_time;
                    } else {
                        p->new_best_time = 0.0f;
                    }
                    if (p->superstory_score > (u32)EpisodeSave[episode].superstory_score_target) {
                        p->new_best_score = p->superstory_score;
                        EpisodeSave[episode].superstory_score_target = p->superstory_score;
                    } else {
                        p->new_best_score = 0;
                    }
                    if (EpisodeSave[episode].superstory_complete == 0) {
                        EpisodeSave[episode].superstory_complete = 1;
                        AddToCompletionPoints(g_unk00aab2a8);
                        if (EpisodeGoldBrickForSuperStory != 0 && g_unk00a902c4 != 0) {
                            gold = AddGoldBrickMessage(p, *g_unk00a902c4);
                        }
                    }
                } else {
                    p->new_best_score = 0;
                    p->new_best_time = 0.0f;
                }
                p->time_reward_score = *p->score;
                if (p->new_best_time != 0.0f) {
                    u64 reward = (i32)(p->previous_best_time - p->new_best_time) * 100;
                    if (reward < 100) {
                        reward = 100;
                    }
                    IncreaseScore(&p->time_reward_score, reward, 0);
                }
                p->final_reward_score = p->time_reward_score;
                IncreaseScore(&p->final_reward_score, p->superstory_score, 0);
                AddStageInline(p, 0xe, gold);
                AddStageInline(p, 0xf, 0);
                AddStageInline(p, 0x10, 0);
                if (CustomiserCompletionSave->gold_bricks > p->previous_gold_bricks) {
                    AddStatusStage(p, 0x13, 0);
                }
                if (netclient == 0 && (p->new_best_time != 0.0f || p->new_best_score != 0 || p->superstory_score != 0)) {
                    AddStatusStage(p, 0xb, 0);
                }
                hub_from_superstory = (i8)p->area->episode_index;
            }
            AddStageInline(p, 0xa, 0);
            p->stage_types[p->stage_count] = -1;
            p->current = -1;
            p->next_stage = FindStatusStage(p->stage_types[0]);
            NextStatusStage(p);
            if (episode != -1 && p->chapter < EDataList[episode].regular_areas) {
                p->next_area = EDataList[episode].area_ids[p->chapter + 1];
                if (p->next_area != -1 && (ADataList[p->next_area].flags & 2) != 0) {
                    hub_from_superstory = episode;
                }
            }
            return;
        }
        if (p->flags.bonus && area != -1) {
            p->elapsed_time = g_unk00a90c18.time_elapsed;
            p->flags.bonus_winner = BonusWinner;
            p->previous_best_time = Game_AreaSave[area].challenge_trial_time;
            i32 gold = 0;
            if ((Game_AreaSave != 0 && Game_AreaSave[area].challenge_trial_time <= 0.0f) ||
                Game_AreaSave[area].challenge_trial_time > p->elapsed_time) {
                if (WORLD->area->challenge_trial_time > 0 &&
                    Game_AreaSave[area].challenge_trial_time >= WORLD->area->challenge_trial_time) {
                    AddToCompletionPoints(g_unk00aab2b0);
                    if (g_unk00aab2fc != 0 && g_unk00a902b4 != 0) {
                        gold = AddGoldBrickMessage(p, *g_unk00a902b4);
                    }
                }
                p->new_best_time = p->elapsed_time;
                Game_AreaSave[area].challenge_trial_time = p->elapsed_time;
            }
            if (p->flags.super_bonus) {
                if (Game_AreaSave != 0 && Game_AreaSave[p->area_id].area_complete == 0) {
                    Game_AreaSave[p->area_id].area_complete = 1;
                    AddToCompletionPoints(g_unk00aab2ac);
                    p->newly_completed = 1;
                    if (EpisodeGoldBrickForSuperBonus != 0 && g_unk00a902a4 != 0) {
                        gold = AddGoldBrickMessage(p, *g_unk00a902a4);
                    }
                }
                AddStatusStage(p, 0x16, gold);
                gold = 0;
            } else {
                AddStatusStage(p, 0x14, 0);
            }
            AddStatusStage(p, 0x15, gold);
            if (CustomiserCompletionSave->gold_bricks > p->previous_gold_bricks) {
                AddStatusStage(p, 0x13, 0);
            }
            AddStatusStage(p, 9, 0);
            AddStatusStage(p, 0xa, 0);
            if (netclient == 0) {
                AddStatusStage(p, 0xb, 0);
            }
            AddStatusStage(p, 0xc, 0);
            p->stage_types[p->stage_count] = -1;
            p->current = -1;
            p->next_stage = FindStatusStage(p->stage_types[0]);
            NextStatusStage(p);
            g_unk00ad20f4 = 1;
            return;
        }
        if (p->mission_state != 0) {
            i32 gold = 0;
            p->newly_completed = 0;
            p->original_score = *p->score;
            p->reward_score = p->original_score;
            p->elapsed_time = MissionSys->timer.time_elapsed;
            if (p->mission_state == 2) {
                if (g_unk00ad08d0 == 0 || g_unk00ad08d0->completed[MissionSys->active->index] == 0) {
                    if (g_unk00ad08d0 != 0) {
                        g_unk00ad08d0->completed[MissionSys->active->index] = 1;
                    }
                    AddToCompletionPoints(g_unk00aab2c8);
                    if (g_unk00aab300 != 0 && g_unk00a902b0 != 0) {
                        gold = AddGoldBrickMessage(p, *g_unk00a902b0);
                    }
                }
                u64 reward = (i32)(p->mission->time - p->elapsed_time) * 150;
                if (reward < 150) {
                    reward = 150;
                }
                IncreaseScore(&p->reward_score, reward, 0);
                if (g_unk00ad08d0 != 0) {
                    f32 *best = &g_unk00ad08d0->best_times[MissionSys->active->index];
                    if (*best == 0.0f || *best > p->elapsed_time) {
                        *best = p->elapsed_time;
                    }
                }
            }
            AddStatusStage(p, 0x1a, gold);
            if (CustomiserCompletionSave->gold_bricks > p->previous_gold_bricks) {
                AddStatusStage(p, 0x13, 0);
            }
            AddStageInline(p, 9, 0);
            AddStageInline(p, 0xa, 0);
            if (netclient == 0) {
                AddStatusStage(p, 0xb, 0);
            }
            AddStageInline(p, 0xc, 0);
            p->stage_types[p->stage_count] = -1;
            p->current = -1;
            p->next_stage = FindStatusStage(p->stage_types[0]);
            NextStatusStage(p);
            g_unk00ad20f4 = 1;
            return;
        }
        if (p->challenge_state != 0) {
            i32 gold = 0;
            p->elapsed_time = ChallengeTimer.time_elapsed;
            p->original_score = *p->score;
            p->reward_score = p->original_score;
            if (p->challenge_state == 2) {
                if ((Game_AreaSave[p->area_id].flags7 & 2) == 0) {
                    AddToCompletionPoints(g_unk00aab2b8);
                    if (g_unk00aab2f8 != 0) {
                        gold = AddGoldBrickMessage(p, dat_008806e8);
                    }
                    Game_AreaSave[p->area_id].flags7 |= 2;
                }
                u64 reward = (i32)(ADataList[p->area_id].challenge_trial_time - p->elapsed_time) * 500;
                if (reward < 500) {
                    reward = 500;
                }
                IncreaseScore(&p->reward_score, reward, 0);
            }
            AddStatusStage(p, 0x17, gold);
            if (p->challenge_state == 2 && gold != 0) {
                AddStatusStage(p, 0x19, 0);
            }
            AddStatusStage(p, 9, 0);
            AddStatusStage(p, 0xa, 0);
            if (netclient == 0) {
                AddStatusStage(p, 0xb, 0);
            }
            AddStatusStage(p, 0xc, 0);
            p->stage_types[p->stage_count] = -1;
            p->current = -1;
            p->next_stage = FindStatusStage(p->stage_types[0]);
            NextStatusStage(p);
            g_unk00ad20f4 = 1;
            return;
        }
        if ((u64)p->coins_remaining[0] + (u64)p->coins_remaining[1] < 4000000000ULL) {
            p->collected_score = (f32)(p->coins_remaining[0] + p->coins_remaining[1]);
        } else {
            p->collected_score = 4000000000.0f;
        }
        if (area != -1) {
            AREASAVE_s *save = &Game_AreaSave[area];
            p->minikit_count = (u8)(save->minikit_count + (u8)g_unk00aca428);
            p->minikit_max = (p->area->flags & 0x10) != 0 ? 10 : 0;
            if (p->minikit_count > p->minikit_max) {
                p->minikit_count = p->minikit_max;
            }
            p->true_hero_target = (f32)(u32)p->area->true_hero_targets[p->flags.free_play];
            if (g_unk00aab22c != 0) {
                p->collected_score = p->true_hero_target;
            }
            if (p->collected_score >= p->true_hero_target) {
                p->flags.true_hero = 1;
            }
        }
        p->area_time = g_unk00a90c88.time_elapsed;
        p->newly_completed = 0;
        completed_episode = 0;
        if (!p->flags.true_hero) {
            f32 target = p->true_hero_target;
            f32 numerator = (f64)p->collected_score * 100.0;
            p->true_hero_percent = NuFdiv(numerator, target);
            if (p->true_hero_percent > 99.0f) {
                p->true_hero_percent = 99.0f;
            }
        } else {
            p->true_hero_percent = 100.0f;
        }
        p->coins_collected[0] = p->coins_remaining[0];
        p->coins_collected[1] = p->coins_remaining[1];
        if (area != -1 && !p->flags.free_play && p->episode != 0 && p->chapter < p->episode->regular_areas) {
            p->next_area = p->episode->area_ids[p->chapter + 1];
            if (p->chapter < p->episode->regular_areas - 1) {
                p->flags.next_in_chapter = 1;
            }
        }
        g_unk00ad20f4 = 0;
        if (area != -1) {
            FUN_0061ef70(area);
        }
        i32 gold = 0;
        if (area != -1 && !p->flags.free_play && Game_AreaSave[area].area_complete == 0 && (p->area->flags & 0x26) == 0) {
            p->newly_completed = 1;
            Game_AreaSave[area].area_complete = 1;
            AddToCompletionPoints(g_unk00aab2b4);
            if (g_unk00aab2e4 != 0 && !p->flags.bonus && (p->area->flags & 0x800) == 0 && g_unk00a902a4 != 0) {
                gold = AddGoldBrickMessage(p, *g_unk00a902a4);
            }
            if (p->episode != 0 && Episode_IsComplete(p->episode, 0) != 0) {
                completed_episode = (i8)p->area->episode_index;
            }
            if (p->area_callback != 0) {
                p->area_callback(p->area);
            }
            if (p->flags.next_in_chapter) {
                Game_AreaSave[p->next_area].open = 1;
            } else if (p->episode != 0) {
                i32 bonus = FUN_0061fcd0(p->episode, 5, 4);
                i32 bonus2 = FUN_0061fcd0(p->episode, 5, 5);
                if (bonus != -1) {
                    Game_AreaSave[bonus].open = 1;
                }
                if (bonus2 != -1) {
                    Game_AreaSave[bonus2].open = 1;
                }
                hub_startoutsidebonusdoor_area = bonus2;
            }
        }
        if (p->newly_completed != 0) {
            AddStatusStage(p, 0xd, gold);
        }
        if (completed_episode != 0) {
            AddStatusStage(p, completed_episode + 29, 0);
        }
        if (p->area != 0 && p->area->cheat != -1 && (Game_AreaSave[area].flags7 & 1) == 0 && g_unk00acc660 != 0) {
            AddToCompletionPoints(g_unk00aab2c4);
            Game_AreaSave[area].flags7 |= 1;
            AddStatusStage(p, 0x12, 0);
        }
        if (p->newly_completed != 0 && p->completed_callback != 0 && p->completed_callback(p) > 0) {
            if (g_unk009b5598 != 0) {
                if ((((STATUSPACKET_LSW_s *)p->lsw_packet)->flags & 1) != 0) {
                    AddStatusStage(p, 5, 0);
                } else {
                    AddStatusStage(p, 6, 0);
                    AddStatusStage(p, 7, 0);
                }
            } else {
                AddStatusStage(p, 0x23, 0);
                AddStatusStage(p, 0x24, 0);
            }
            RememberPlayerIDs(1, p->player_models[0], p->player_models[1]);
        }
        if (area != -1 && (p->area->flags & 0x136) == 0x10) {
            if (g_unk00aab2e0 != 0) {
                if (Game_AreaSave[area].done[p->flags.free_play] == 0) {
                    if (p->flags.true_hero) {
                        Game_AreaSave[area].done[p->flags.free_play] = 1;
                        AddToCompletionPoints(g_unk00aab2c0);
                        if (g_unk00aab2ec != 0 && g_unk00a902c8 != 0) {
                            gold = AddGoldBrickMessage(p, *g_unk00a902c8);
                        }
                        AddStatusStage(p, 1, gold);
                    } else if (p->collected_score > 0.0f) {
                        AddStatusStage(p, 2, 0);
                    }
                }
            } else if (Game_AreaSave[area].done[0] == 0 && Game_AreaSave[area].done[1] == 0) {
                if (p->flags.true_hero) {
                    Game_AreaSave[area].done[1] = 1;
                    Game_AreaSave[area].done[0] = 1;
                    AddToCompletionPoints(g_unk00aab2c0);
                    if (g_unk00aab2ec != 0 && g_unk00a902c8 != 0) {
                        gold = AddGoldBrickMessage(p, *g_unk00a902c8);
                    }
                    AddStatusStage(p, 1, gold);
                } else if (p->collected_score > 0.0f && !p->flags.paused) {
                    AddStatusStage(p, 2, 0);
                }
            }
        }
        if (p->collected_score > 0.0f) {
            AddStatusStage(p, 3, 0);
        }
        if (p->minikit_max > 0 && (p->area->flags & 0x36) == 0x10 && Game_AreaSave[area].minikit_complete == 0 && g_unk00aca428 > 0) {
            p->new_minikits = g_unk00aca428;
            i32 gold2 = 0;
            if (Game_AreaSave[area].minikit_complete == 0 && Game_AreaSave[area].minikit_count >= p->minikit_max) {
                Game_AreaSave[area].minikit_complete = 1;
                if (g_unk009ad3d0 >= 0) {
                    --g_unk009ad3d0;
                }
                p->flags.minikit_gold = 1;
                if (g_unk00ad1d3c != 0) {
                    Game_AreaSave[area].minikit_order = *g_unk00ad1d3c;
                    ++*g_unk00ad1d3c;
                    FUN_005eb880(*g_unk00ad1d3c);
                }
                AddToCompletionPoints(g_unk00aab2bc);
                if (g_unk00aab2e8 != 0 && g_unk00a902ac != 0) {
                    gold2 = AddGoldBrickMessage(p, *g_unk00a902ac);
                }
            }
            if (g_unk009c43a4 == 0 || p->new_minikits != 0) {
                AddStatusStage(p, 4, gold2);
            }
            if (p->flags.minikit_gold && HaveAllMiniKits(Game_AreaSave) != 0 && g_unk00ad2550 != 0 && *g_unk00ad2550 != -1) {
                AddToCollection(*g_unk00ad2550);
                AddStatusStage(p, 0x11, 0);
            }
        }
        if (CustomiserCompletionSave->gold_bricks > p->previous_gold_bricks) {
            AddStatusStage(p, 0x13, 0);
        }
        if (!p->flags.paused) {
            AddStatusStage(p, 9, 0);
        }
        AddStatusStage(p, 0xa, 0);
        if (netclient == 0) {
            AddStatusStage(p, 0xb, 0);
        }
        AddStatusStage(p, 0xc, 0);
        p->stage_types[p->stage_count] = -1;
        p->current = -1;
        p->next_stage = FindStatusStage(p->stage_types[0]);
        NextStatusStage(p);
    } else {
        p->status_flags = 0;
    }
}

// Status stage and packet, at the offsets this file's functions use.
struct StatusPacket64;

struct StatusStage64 {
    void (*draw_callback)(StatusStage64 *stage, StatusPacket64 *packet, i32 current);
    u8 pad4[0xc - 0x4];
    i32 type;
    u8 pad10[0x12 - 0x10];
    u8 shown;
    u8 pad13[0x14 - 0x13];
    i32 step;
    f32 step_time;
    f32 f1c;
};

struct StatusPacket64 {
    u8 pad0[0x10 - 0x0];
    void (*draw_background_callback)(StatusPacket64 *packet);
    u8 pad14[0x20 - 0x14];
    void *area;
    u8 pad24[0x2c - 0x24];
    char rumble0[0x14];
    char rumble1[0x14];
    u8 pad54[0x64 - 0x54];
    f32 previous_best;
    f32 new_best;
    f32 elapsed;
    f32 stage_delay;
    u8 pad74[0xae - 0x74];
    u8 challenge;
    u8 mission;
    u8 padb0[0xb8 - 0xb0];
    u32 flags;
    u8 status_flags;    // 0xbc
    u8 minikit_current; // 0xbd
    u8 minikit_max;
    u8 minikit_count; // 0xbf
    i8 current;
    u8 padc1[0xc3 - 0xc1];
    u8 newly_completed;
    u8 padc4[0xd0 - 0xc4];
    i8 stage_types[0x128 - 0xd6];
    i16 area_id;
    i16 next_area;
    u8 pad126[0x128 - 0x126];
    StatusStage64 *previous2;
    StatusStage64 *previous;
    StatusStage64 *stage;
    StatusStage64 *next;
};

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/legogame/worldinfo_unk.h"

// The status screen packet, as InitStatusScreen (saga name) fills it.
struct StatusAreaData64d2c0 {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0x82 - 0x80];
    i8 cheat;
    u8 pad83[0x88 - 0x83];
    u16 trial_time;
    i8 episode_index;
    i8 area_index;
    u8 pad8c[0x94 - 0x8c];
    u32 true_hero_targets[2];
    u8 pad9c[0xac - 0x9c];
};

struct StatusEpisode64d2c0 {
    char pad0[4];
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    char pad1a[0x20 - 0x1a];
};

struct StatusAreaSave64d2c0 {
    u8 true_hero[2];  // 0x0
    u8 complete;      // 0x2
    u8 area_complete; // 0x3
    u8 minikits;      // 0x4
    u8 minikit_count; // 0x5
    u8 minikit_done;  // 0x6
    u8 flags;         // 0x7
    f32 best_time;    // 0x8
};
struct StatusPacketlb1x_64d_2c0;

struct StatusPacketlb1x_64d_2c0 {
    void *lsw_packet;
    i32 (*init_callback)(void *world, StatusPacketlb1x_64d_2c0 *p);
    char pad8[0x14 - 8];
    void (*area_callback)(StatusAreaData64d2c0 *area);       // 0x14
    void (*completed_callback)(StatusPacketlb1x_64d_2c0 *p); // 0x18
    void (*final_callback)(StatusPacketlb1x_64d_2c0 *p);     // 0x1c
    StatusAreaData64d2c0 *area;                              // 0x20
    StatusEpisode64d2c0 *episode;                            // 0x24
    u32 *score;                                              // 0x28
    struct MISSIONDATA_s *mission;                           // 0x2c
    char rumble0[0x14];                                      // 0x30
    char rumble1[0x14];                                      // 0x44
    f32 area_time;                                           // 0x58
    f32 collected_score;                                     // 0x5c
    f32 true_hero_target;                                    // 0x60
    f32 true_hero_percent;                                   // 0x64
    f32 previous_best_time;                                  // 0x68
    f32 new_best_time;                                       // 0x6c
    f32 elapsed_time;                                        // 0x70
    f32 f74;
    u32 previous_best_score; // 0x78
    u32 new_best_score;      // 0x7c
    u32 original_score;      // 0x80
    u32 reward_score;        // 0x84
    u32 time_reward_score;   // 0x88
    u32 final_reward_score;  // 0x8c
    u32 coins_remaining[2];  // 0x90
    u32 coins_collected[2];  // 0x98
    i32 new_minikits;        // 0xa0
    i32 fa4;                 // 0xa4
    i32 fa8;
    i16 player_models[2]; // 0xac
    u8 player_active[2];  // 0xb0
    u8 challenge_state;   // 0xb2
    u8 mission_state;     // 0xb3
    f32 superstory_time;  // 0xb4
    u32 superstory_score; // 0xb8

    struct { // 0xbc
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

    u8 status_flags;  // 0xc0
    u8 minikit_count; // 0xc1
    u8 fc2;           // 0xc2
    u8 minikit_max;   // 0xc3
    u8 fc4;           // 0xc4
    u8 stage_count;   // 0xc5
    i8 current;       // 0xc6
    char padc7[0xc9 - 0xc7];
    u8 newly_completed;       // 0xc9
    u8 previous_completion;   // 0xca
    u8 previous_gold_bricks;  // 0xcb
    u8 displayed_gold_bricks; // 0xcc
    u8 completion_shown;      // 0xcd
    i8 pending_area;          // 0xce
    char padcf[0xd6 - 0xcf];
    i8 stage_types[0x28];   // 0xd6
    u8 stage_enabled[0x28]; // 0xfe
    i8 chapter;             // 0x126
    char pad127;
    i16 area_id;   // 0x128
    i16 next_area; // 0x12a
    i8 episode_id; // 0x12c
    char pad12d[0x13c - 0x12d];
    Unk0064cdd0Entry *next_stage; // 0x13c
};

struct StatusWorld64d2c0 {
    char pad0[0x114];
    i32 loaded;
    char pad118[0x12c - 0x118];
    i32 current_level;
    StatusAreaData64d2c0 *area;
};

struct StatusInitObjectlb1x_64d_2c0 {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0xb88 - 0x200];
    u32 *coin_packet;
    char padb8c[0x15b0 - 0xb8c];
    i16 id;
};

typedef struct MISSIONDATA_s MISSIONDATA;
struct StatusWorld64;
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;
struct StatusArea64;

#define STATUS_AREA(i) (((StatusAreaData64d2c0 *)g_unklb1x00aca554)[i])
#define STATUS_EPISODE(i) (((StatusEpisode64d2c0 *)g_unklb1x00ad11c0)[i])
#define STATUS_SAVE ((StatusAreaSave64d2c0 *)g_unklb1x00aca594)
#define STATUS_WORLD ((StatusWorld64d2c0 *)WORLD)
#define STATUS_PLAYER(i) ((StatusInitObjectlb1x_64d_2c0 *)Player[i])
extern "C" void *PCInputInstance;
extern i32(__stdcall *g_unk02a17b60)(void *, i32, i32, i32);

// name is a pairing hint (saga-pc-guess): verify
void fun_lb1x00485010(void) {
    g_unk02a17b60(PCInputInstance, 0x10, 0, 0);
}

struct Obj64e720 {
    u8 gap0[0xa8 - 0x0];
    i16 anim[2];
    u8 flags[2];
};

extern f32 ICONX;
extern i32 g_unk00939784;
extern i32 g_unk00939788;
void FUN_00600cc0(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon, NUHSPECIAL *special);
extern f32 MissionPlayerIconSize;

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_006229d0(Obj64e720 *o, f32 a, f32 b) {
    for (i32 i = 0; i < 2; i++) {
        f32 x;
        i32 c;
        if (i == 0) {
            x = -ICONX;
            c = g_unk00939784;
        } else {
            x = ICONX;
            c = g_unk00939788;
        }
        f32 k;
        if (o->flags[i] != 0) {
            k = 1.0f;
        } else {
            k = 0.25f;
        }
        FUN_00600cc0(o->anim[i], x, a, 0.0f, MissionPlayerIconSize, c, k * b, k * b, 1, 0);
    }
}

extern f32 g_unk00918a64;

extern "C" f32 StatusIconsOnOff(f32 blend) {
    i32 angle = (i32)((f64)blend * 16384.0);
    f32 position = (STATSPOSY - g_unk00918a64) * NuSinApprox(angle) + g_unk00918a64;
    return position;
}
struct StatusWorld64;

extern i32 g_unk00939940;
struct StatusWorld64;

extern "C" i32 AddGameDebris(void *system, i32 type, NUVEC *position);

void FUN_00623150(void *message);

f32 slidetime = 0.25f;

extern f32 jibberlen;

extern f32 slideseek;

f32 pop_timer = 0.0f;

i32 currentminikit = 0;

i32 UpdateNewMiniKits(STATUSPACKET_s *packet, STATUS_STAGE_s *stage) {
    if (stage->step_time > stage->step_duration) {
        stage->step_time = 0.0f;
        currentminikit = (i32)((u32)currentminikit + 1u);
        pop_timer = 0.5f;
        slideseek = 1.0f;
        return 1;
    }
    if (stage->step_time > stage->step_duration - jibberlen - slidetime && stage->step_time <= stage->step_duration - jibberlen) {
        slideseek = (stage->step_duration - stage->step_time - jibberlen) / slidetime;
    }
    return 0;
}

struct Unk47e300Player;

struct StatusMtx64 {
    f32 m[4][4];
};

struct StatusPiece64 {
    char pad0[0xc];
    StatusMtx64 matrix; // 0x0c
    char pad4c[0x64 - 0x4c];
    i8 direction; // 0x64
    u8 pad65[2];
    u8 direction_index; // 0x67
};

// One minikit model set of the world, 0x18 each from 0x2994.
struct StatusMiniKitSet64 {
    void *scene;
    StatusPiece64 *pieces;
    u8 piece_count;
    char pad9[0x18 - 9];
};

struct StatusWorldMiniKitSets64 {
    char pad0[0x2994];
    StatusMiniKitSet64 minikit[1];
};

extern i32 g_unk00ad15ac;
extern f32 g_unk00966b74;
extern f32 g_unk00ad1280;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;

struct StatusMiniKitCache64 {
    StatusMtx64 matrix;
    StatusPiece64 *piece;
    i32 active;
};

extern StatusMiniKitCache64 g_unk00ad15b0[10];

struct StatusObject64 {
    char pad0[0xe];
    u8 exists;
    u8 padf;
};

struct StatusWorldObjects64 {
    u8 gap0[0x138 - 0x0];
    void *debris;
    u8 gap13c[0x2ad0 - 0x13c];
    StatusObject64 *objects;
};

extern i32 g_unk00967730;
i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix);

void FUN_00622b50(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, Unk47e300Player *player, f32 phase, i32 area);

void FUN_00623150(void *message) {
    NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 1);
    AddGameDebris(*(void **)((char *)WORLD + 0x138), g_unk00939940, (NUVEC *)((char *)message + 0x7c));
}

extern StatusLighting64 g_unk00ad1e08;
extern nuvec_s PanelLightingColours[3];
extern NUVEC g_unk009384bc;
extern NUVEC g_unk009384c8;
extern NUVEC g_unk009384d4;
extern nuvec_s PanelLightingAmbient;
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
PART_s *AddPart(AddPartParams *part);
struct Unklb1x0093d348;
extern "C" Unklb1x0093d348 GizmoPickupType[];
extern ADDGAMEMSG AddGameMsg_Default;
extern f32 g_unk009c472c[];
extern "C" f32 COINTOTAL_COINSIZE;
extern "C" f32 COINMSGTIME;

struct GAMEMESSAGE_s {
    char *text;                                       // 0x00
    char text_buffer[0x78];                           // 0x04
    nuvec_s position_a;                               // 0x7c
    nuvec_s target_position;                          // 0x88
    nuvec_s position;                                 // 0x94
    nuvec_s start_position;                           // 0xa0
    f32 scale_initial;                                // 0xac
    f32 target_scale;                                 // 0xb0
    f32 scale_start;                                  // 0xb4
    f32 scale_current;                                // 0xb8
    f32 elapsed;                                      // 0xbc
    f32 duration;                                     // 0xc0
    f32 c4;                                           // 0xc4
    f32 c8;                                           // 0xc8
    f32 scale_multiplier;                             // 0xcc
    f32 delay;                                        // 0xd0
    f32 clamp;                                        // 0xd4
    u32 flags;                                        // 0xd8
    u32 score;                                        // 0xdc
    u16 rotation_x;                                   // 0xe0
    u16 rotation_y;                                   // 0xe2
    u16 rotation_z;                                   // 0xe4
    u16 icon;                                         // 0xe6
    nuhspecial_s special;                             // 0xe8
    u8 red;                                           // 0xf4
    u8 green;                                         // 0xf5
    u8 blue;                                          // 0xf6
    u8 alpha;                                         // 0xf7
    u8 start_alpha;                                   // 0xf8
    u8 pad_f9;                                        // 0xf9
    u16 rotation_speed;                               // 0xfa
    u8 active;                                        // 0xfc
    u8 has_start;                                     // 0xfd
    u8 expired;                                       // 0xfe
    u8 behind_camera;                                 // 0xff
    u8 alignment;                                     // 0x100
    i8 player_index;                                  // 0x101
    i8 type;                                          // 0x102
    u8 temporary;                                     // 0x103
    void (*delay_fn)(GAMEMESSAGE_s *);                // 0x104
    void (*tick_fn)(GAMEMESSAGE_s *);                 // 0x108
    void (*update_fn)(GAMEMESSAGE_s *);               // 0x10c
    void (*draw_fn)(GAMEMESSAGE_s *, nuvec_s *, f32); // 0x110
    void (*end_fn)(GAMEMESSAGE_s *);                  // 0x114
};
struct Unk48bf70Msg;
void EndScoreMessage(struct Unk48bf70Msg *message);
struct Unk00636060Msg;
void GameMsg_DrawAdjustNewPos_CoinToTotal(struct Unk00636060Msg *msg);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
void FUN_00613100(f32 intensity);

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_006231c0(i32 count) {
    f32 delay = 0.0f;
    NUVEC target = {0.0f, STATSPOSY, 1.0f};
    g_unk00ad1e08.colour[0] = PanelLightingColours[0];
    g_unk00ad1e08.direction[0] = g_unk009384bc;
    g_unk00ad1e08.colour[1] = PanelLightingColours[1];
    g_unk00ad1e08.direction[1] = g_unk009384c8;
    g_unk00ad1e08.colour[2] = PanelLightingColours[2];
    g_unk00ad1e08.direction[2] = g_unk009384d4;
    g_unk00ad1e08.ambient = PanelLightingAmbient;
    for (i32 i = 0; i < count; ++i) {
        if (g_unk00ad15b0[i].active == 0 && count != 5) {
            continue;
        }
        if (count == 10) {
            NUVEC velocity;
            velocity.x = velocity.z = 0.0f;
            velocity.y = (f32)qrand() * (1.0f / 65535.0f) * 0.25f + 0.25f;
            NuVecRotateZ(&velocity, &velocity, qrand());
            AddPartParams part = Default_ADDPART;
            part.matrix = (numtx_s *)&g_unk00ad15b0[i];
            part.velocity = &velocity;
            part.lighting_data = (AddPartLightData *)&g_unk00ad1e08;
            part.special = (nuhspecial_s *)g_unk00ad15b0[i].piece;
            part.flags = 0x480;
            part.gravity = 0.0f;
            part.time_step = FRAMETIME;
            AddPart(&part);
        }
        for (i32 coin = 0; coin < 5; ++coin) {
            NUVEC position = {0.0f, (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f), 1.0f};
            NuVecRotateZ(&position, &position, qrand());
            ADDGAMEMSG message = AddGameMsg_Default;
            message.position = &position;
            message.target_scale = 0.75f;
            message.player = (i8)(qrand() / 0x8000);
            target.x = g_unk009c472c[message.player];
            message.target_position = &target;
            message.target_scale = COINTOTAL_COINSIZE;
            message.icon = qrand() / 0x4000 + 0xed;
            message.special = &WORLD->lev_objs[message.icon].special;
            message.flags = 0x112d;
            message.duration = COINMSGTIME;
            message.b4e = 1;
            message.score = 1000;
            message.delay_fn = (void (*)(GAMEMESSAGE_s *))FUN_00623150;
            message.delay = delay;
            if (!(delay > 0.0f)) {
                message.delay_fn = 0;
            }
            message.end_fn = (void (*)(struct GAMEMESSAGE_s *))EndScoreMessage;
            message.update_fn = (void (*)(struct GAMEMESSAGE_s *))GameMsg_DrawAdjustNewPos_CoinToTotal;
            AddGameMsg(&message);
            if (delay == 0.0f) {
                NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 1);
                AddGameDebris(((struct APIDEBRISSYS_s *)WORLD->p138), g_unk00939940, &position);
            }
            delay = (f64)delay + (f64)0.1f;
        }
    }
    FUN_00613100(1.0f);
}

void FUN_00499f20(i32 unused, i32 *a, i32 *b);
extern i16 *g_unk00a95854;
extern i16 *g_unk00a95830;
extern i16 *g_unk00a95824;

struct StatusArea64 {
    u8 pad0[0x60 - 0x0];
    i16 level;
    u8 pad62[0x7c - 0x62];
    u8 flags;
    u8 pad7d[0x80 - 0x7d];
    u8 index;
    u8 pad81[0x8a - 0x81];
    u8 episode;
    u8 area_index;
    u8 pad8c[0xac - 0x8c];
};

extern AREADATA_s *ADataList;
extern AREASAVE_s *Game_AreaSave;
extern f32 g_unk00966b80;
extern f32 g_unk00966b78;
extern i16 *g_unk00a9582c;
extern i16 *g_unk00a9584c;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" char **TTab;
extern i32 g_unk00960e58;
struct EDATA_s;
extern EDATA_s *EDataList;
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed);
void Hint_Draw(i32 viewport);
extern f32 g_unk00966b7c;
struct TextFontView;
i32 Text_SelectFont(TextFontView *t);
extern i32 g_unk00ad1884;
extern i32 menu_flash;
extern i32 g_unk00966b58;
extern i32 g_unk00966b5c;
extern i32 g_unk00ad1a08;
struct TextResetView;
void TextResetState_0059ef00(TextResetView *view);
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;

extern StatusLighting64 g_unk00ad12c0;
extern nuvec_s PanelLightingColours[3];
extern NUVEC g_unk0096580c[3];
extern nuvec_s PanelLightingAmbient;

struct StatusPart64 {
    void *matrix;    // 0x00
    u32 pad4;        // 0x04
    NUVEC *velocity; // 0x08
    u32 padc[4];     // 0x0c
    f32 gravity;     // 0x1c
    u32 pad20;       // 0x20
    void *special;   // 0x24
    u32 pad28;       // 0x28
    u32 flags;       // 0x2c
    u32 pad30[(0x9c - 0x30) / 4];
    f32 time_step; // 0x9c
    u32 pada0;
    void *lighting; // 0xa4
    u32 pada8[(0xd8 - 0xa8) / 4];
};

extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
PART_s *AddPart(AddPartParams *part);

struct StatusMiniKitRow64 {
    i16 icon;
    u16 score;
    char pad4[0x3c - 4];
};
struct Unk0093e348;
extern Unk0093e348 g_unk00910d28[];
extern ADDGAMEMSG AddGameMsg_Default;
extern f32 g_unk00acd9c4[];
extern f32 g_unk0096530c;
extern f32 g_unk009652c8;
struct GAMEMESSAGE_s;
void FUN_0064eea0(void *message);
void EndScoreMessage(struct Unk48bf70Msg *message);
void GameMsg_DrawAdjustNewPos_CoinToTotal(struct Unk00636060Msg *msg);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
extern i32 g_unk00966618;
void FUN_0063e140(f32 intensity);

extern i16 Area_PlayerIDList[];
extern i16 g_unk00ad1260[8];
i32 EpisodeObjMatchesFirst(struct EpisodeCheckObj *obj);
struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);

struct Unk0064f380Entry {
    char pad0[8];
    u8 flags; // 0x08
    u8 bonus; // 0x09
};
struct Collection00434630;
extern Collection00434630 g_unk00ad0bd8;
void AddToCompletionPoints(u32 points);
extern i32 g_unk00ab08d0;

// from lb1 gameapi/gamestatus_lsw_unk.cpp
int FUN_006235b0(u8 *p) {
    int n = 0;
    for (i32 i = 0; Area_PlayerIDList[i] != -1 && n < 7; i++) {
        i32 id = Area_PlayerIDList[i];
        int k = 0;
        if (n > 0) {
            for (; k < n; k++) {
                if (g_unk00ad1260[k] == id) {
                    break;
                }
            }
        }
        if (k == n) {
            if (Game_CharacterSave == 0 || (Game_CharacterSave[id] & 1) == 0 || EpisodeObjMatchesFirst((struct EpisodeCheckObj *)p) != 0) {
                i32 idx = InCollectList_Index(id, (CollectEntry_s *)(*(Unk0064f380Entry **)&g_unk00ad0bd8), ((u16 *)&g_unk00ad0bd8)[3]);
                if (idx != -1) {
                    u8 *fl = (u8 *)(*(Unk0064f380Entry **)&g_unk00ad0bd8) + idx * 28;
                    if (fl[8] == 0) {
                        g_unk00ad1260[n++] = (i16)id;
                        if (fl[9] != 0) {
                            AddToCompletionPoints(g_unk00ab08d0);
                        }
                    }
                }
            }
        }
    }
    g_unk00ad1260[n] = -1;
    return n;
}

struct EDATA_s;
extern i16 *g_unk00a902a8;
extern i16 *g_unk00a902c0;
extern i16 *g_unk00a9029c;
extern i16 *g_unk00a90290;
extern f32 g_unk00938cf0;
extern f32 g_unk00938d18;
extern f32 g_unk00938d20;
extern i32 g_unk009b5598;
extern i16 *g_unk00a90298;
extern i16 *g_unk00a902b8;
extern i32 g_unk009369f8;
extern f32 g_unk00938d1c;
extern "C" i32 status_prompt;
extern "C" i32 StatusRed;
extern "C" i32 StatusGreen;
extern "C" i32 StatusBlue;

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_00623690(STATUSPACKET_s *packet, i32 selected, f32 alpha) {
    i32 labels[2];
    i32 locked = 0;
    i32 prompt = g_unk00a902a8 ? *g_unk00a902a8 : -1;
    i32 label_a = g_unk00a902c0 ? *g_unk00a902c0 : -1;
    i32 label_b = g_unk00a9029c ? *g_unk00a9029c : -1;
    i32 label_c = g_unk00a90290 ? *g_unk00a90290 : -1;
    labels[1] = -1;
    u32 flags = packet->flag_bits;
    if ((flags & 0x100) != 0) {
        labels[0] = label_a;
        labels[1] = prompt;
    } else if (packet->challenge_state != 0) {
        labels[0] = label_a;
        labels[1] = prompt;
    } else if (packet->mission_state != 0) {
        labels[0] = label_a;
        labels[1] = prompt;
    } else if ((flags & 0x40) != 0) {
        labels[0] = prompt;
    } else if (packet->area_id != -1 && (*(i8 *)&ADataList[packet->area_id].episode_index) == -1) {
        labels[0] = prompt;
    } else {
        u32 chapter = (flags >> 3) & 1;
        if (chapter != 0 && packet->next_area != -1 && (ADataList[packet->next_area].flags & 2) == 0 &&
            Game_AreaSave[packet->next_area].open == 0) {
            labels[0] = prompt;
            locked = 1;
        } else {
            if (packet->next_area != -1 && (ADataList[packet->next_area].flags & 2) != 0) {
                labels[0] = label_b;
            } else {
                labels[0] = label_c;
            }
            if (chapter != 0) {
                labels[1] = prompt;
            }
        }
    }
    i32 count;
    f32 step = g_unk009b5598 ? -(g_unk00938cf0 * 2.0f) : g_unk00938d20;
    f32 y;
    if (labels[1] == -1) {
        y = g_unk009b5598 ? g_unk00938cf0 : g_unk00938d18;
        count = 1;
        if (locked != 0 && g_unk00a90298 != 0 && g_unk00a902b8 != 0) {
            i16 label = ADataList[packet->next_area].area_index == 5 ? *g_unk00a90298 : *g_unk00a902b8;
            SmartTextEx(TTab[label], 0.0f, 0.325f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 63, 0, 1.7f, 1, 0, 0, (i32)((f64)alpha * 128.0));
        }
    } else {
        y = 0.0f;
        if (g_unk009369f8 != -1 && packet->newly_completed != 0 && EPISODECOUNT > 0 && packet->area_id == EDataList->area_ids[0]) {
            Hint_SetHintFromId(g_unk009369f8, 0, 1);
            Hint_Draw(-1);
            y = g_unk00938d1c;
        }
        count = 2;
        y = (f64)y - (f64)step * 0.5;
    }
    if ((packet->flag_bits & 0x100) != 0) {
        y = (f64)y + (f64)0.075f;
    }
    if (Text_SelectFont((struct TextFontView *)WORLD)) {
        for (i32 row = 0; row < count; ++row) {
            i32 shade;
            if (selected != 0 && status_prompt == row) {
                shade = menu_flash ? 0x80 : 0x50;
            } else {
                shade = 0x40;
            }
            SmartTextEx(TTab[labels[row]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 0xff, 0xff, 0xff, 1.7f, 1, 0, 0, (i32)(shade * alpha));
            y = y + step;
        }
        TextResetState_0059ef00((struct TextResetView *)WORLD);
    } else {
        for (i32 row = 0; row < count; ++row) {
            i32 red;
            i32 green;
            i32 blue;
            if (selected != 0 && status_prompt == row) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    f64 inverse = 1.0 - (f64)menu_pulsate;
                    red = (i32)((f64)(u32)MENUFLASH0R * (f64)menu_pulsate + (f64)(u32)MENUFLASH1R * inverse);
                    green = (i32)((f64)(u32)MENUFLASH0G * (f64)menu_pulsate + (f64)(u32)MENUFLASH1G * inverse);
                    blue = (i32)((f64)(u32)MENUFLASH0B * (f64)menu_pulsate + (f64)(u32)MENUFLASH1B * inverse);
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            SmartTextEx(TTab[labels[row]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, blue, 1.7f, 1, 0, 0, (i32)((f64)alpha * 128.0));
            y = y + step;
        }
    }
}

extern i16 *g_unk00a902b4;
extern "C" char **TTab;
extern i16 *g_unk00a902bc;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_00623c00(StatusPacket64 *packet, f32 position, i32 alpha) {
    f32 y = g_unk00938d24 * position;
    char time[256];
    char previous[256];
    char *title;
    i32 red;
    i32 green;
    if (packet->new_best != 0.0f) {
        title = g_unk00a902b4 ? TTab[*g_unk00a902b4] : TTab[-1];
        red = 0;
        green = 255;
    } else {
        title = g_unk00a902bc ? TTab[*g_unk00a902bc] : TTab[-1];
        red = 255;
        green = 0;
    }
    {
        f32 title_y = (f64)y + (f64)0.15f;
        SmartTextEx(title, 0.0f, title_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, 0, 1.7f, 1, 0, 0, (u8)alpha);
    }
    {
        f32 value = packet->new_best != 0.0f ? packet->new_best : packet->elapsed;
        Text_MakeTime(value, 1, 1, 1, time);
    }
    {
        f32 time_y = (f64)y + 0.0;
        Text3DEx(time, 0.0f, time_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255, alpha);
    }
    Text_MakeTime(packet->previous_best, 1, 1, 1, time);
    NuStrCpy(previous, "(");
    NuStrCat(previous, time);
    NuStrCat(previous, ")");
    {
        f32 previous_y = (f64)y - (f64)0.15f;
        Text3DEx(previous, 0.0f, previous_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255, (u8)alpha >> 1);
    }
}

extern const i32 g_unk0085ad44;
extern f32 g_unk00ad12a4;

extern StatusMiniKitCache64 g_unk00ad15b0[10];
extern i32 GAMEDEMO;
extern i32 g_unk0096030c;

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
extern i16 *g_unk00a95834;
extern i32 g_pcStringsInit;
void PCInitStrings(void);
extern const char *g_pcStringTable[40];
extern f32 MENUDY;
extern i32 g_unk00ad1a10;
extern i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);
extern f32 MenuTextScale;
struct Unk432ff0Stage;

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
    i32 fa8;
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

extern StatusPacket64d2c0 g_unk00ad23f8;
void NuRndrEndScene(void);
i32 NuRndrBeginScene(i32);
extern i32 g_unk00ad12bc;
extern i32 g_unk00ad12b8;
extern struct TIMER_s g_unk00a90c38;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

extern i32 g_unk0096772c;
extern Unk0064cdd0Entry *g_unk00ad23cc;
extern f32 g_unk00ad127c;
void FUN_0064e720(Obj64e720 *o, f32 a, f32 b);
extern f32 g_unk00ad1258;

extern STATUSPACKET_s g_unk00ad18a8;
extern struct TIMER_s g_unk00a95ff0;
extern STATUS_STAGE_s *g_unk00ad1880;

extern i32 g_unk00ad20f4;

void DrawStatusScreen(void) {
    g_unk00ad12a4 = -1.0f;
    memset(g_unk00ad15b0, 0, sizeof(StatusMiniKitCache64) * 10);
    if (GAMEDEMO != 0) {
        if (GAMEDEMO != 1 || g_unk0096030c == 0 || FadeSys.fade != 0.0f) {
            return;
        }
        char *labels[2];
        labels[0] = TTab[*g_unk00a95834];
        if (g_pcStringsInit == 0) {
            PCInitStrings();
        }
        labels[1] = (char *)g_pcStringTable[1];
        f32 y = g_unk00966b8c - MENUDY * 0.5;
        for (i32 option = 0; option < 2; ++option) {
            i32 red;
            i32 green;
            i32 blue;
            if (option == g_unk00ad1a10) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                    green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            Text3D(labels[option], g_unk00966b88, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue);
            y += MENUDY;
        }
        return;
    }
    if (FadeSys.fade > 0.0f) {
        return;
    }
    STATUSPACKET_s &packet = g_unk00ad18a8;
    if (packet.status_flags != 0) {
        if (packet.draw_background_callback != NULL) {
            packet.draw_background_callback(&packet);
        }
        if (g_unk00ad12bc != -1 && g_unk00ad12b8 != -1 && packet.stage->step == g_unk00ad12bc && packet.current == g_unk00ad12b8) {
            f32 duration;
            if (g_unk00ad12bc == 4) {
                if (packet.stage->step_time >= 5.5f) {
                    goto draw_stages;
                }
                duration = 5.5f;
            } else {
                duration = packet.stage->step_duration;
            }
            u16 rotation = (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25f * 65536.0f);
            u16 tilt = (u16)(NuSinApprox(rotation * 2) * 1820.0f);
            f32 quarter = duration * 0.25f;
            f32 three_quarters = duration * 0.75f;
            f32 alpha;
            if (packet.stage->step_time < quarter) {
                alpha = NuSinApprox((i32)(packet.stage->step_time / quarter * 16384.0f));
            } else if (packet.stage->step_time < three_quarters) {
                alpha = 1.0f;
            } else {
                alpha = NuSinApprox((i32)((1.0f - (packet.stage->step_time - three_quarters) / (duration - three_quarters)) * 16384.0f));
            }
            f32 scale = g_unk00966b68 * alpha;
            DrawPanel3DObjectNoAlpha(g_unk00966b60, g_unk00966b64, 1.0f, scale, scale, scale, tilt, rotation, 0,
                                     &WORLD->lev_objs[g_unk0096772c].special, 2);
            Text3DEx((char *)"+1", g_unk00966b60, g_unk00966b64 - 0.15f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 255, (u8)(alpha * 128.0f));
        }
    draw_stages:
        for (i32 i = 0; -1 != g_unk00ad1880[i].type; i++) {
            STATUS_STAGE_s *stage = &g_unk00ad1880[i];
            if (stage->draw_callback != NULL) {
                if (stage == packet.stage) {
                    packet.stage->draw_callback(packet.stage, &packet, 1);
                } else {
                    stage->draw_callback(stage, &packet, 0);
                }
            }
        }
        f32 alpha;
        if (packet.stage->type == 0xb) {
            return;
        }
        if (packet.stage->type == 0xc) {
            alpha = 0.0f;
        } else if (packet.stage->type == 0xa) {
            if (packet.stage->step_time < 1.0f) {
                alpha = 1.0f - packet.stage->step_time;
            } else {
                alpha = 0.0f;
            }
        } else if (packet.stage->type == 0x13) {
            if (packet.stage->step == 0) {
                alpha = 1.0f;
            } else if (packet.stage->step_time < 1.0f) {
                alpha = 1.0f - packet.stage->step_time;
            } else {
                f32 fade_start = packet.stage->step_duration - 1.0;
                if (packet.stage->step_time >= fade_start) {
                    alpha = (packet.stage->step_time - fade_start) / (packet.stage->step_duration - fade_start);
                } else {
                    alpha = 0.0f;
                }
            }
        } else {
            alpha = 1.0f;
        }
        if (g_unk00ad20f4 != 0) {
            FUN_0064e720((Obj64e720 *)&packet, g_unk00ad1258, g_unk00ad12a4 >= 0.0f ? g_unk00ad12a4 : alpha);
        }
    } else {
        char time[256];
        f32 remaining = g_unk00966b44 - GameTimer.time_elapsed;
        if (remaining < 0.0f) {
            remaining = 0.0f;
        }
        Text_MakeTime(remaining, 0, 0, 0, time);
        Text3D(time, NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 0.432f) / 0.432f * 65536.0f)) * 0.01f,
               NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 0.5f) * 2.0f * 65536.0f)) * 0.01f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 255, 191, 0);
    }
}

extern "C" i32 StartupGameFlag1;
void RememberPlayerIDs(i32 a, i32 b, i32 c);
extern STATUSPACKET_s g_unk00ad18a8;
extern LEVELDATA_s *NewLData;
extern LEVELDATA_s *(*g_unk00936cac)(i32);
LEVELDATA_s *Area_FindNextPlayLevel(i32 level);
extern u32 ResetBits;
extern i32 g_unk00acc7a8;
extern i32 (*g_unk0091a970)(void);
void NeedScreenGrab(i32 needed);
void FUN_005bacd0(void);
void InitChallenge(i32 area);
void InitMission(MISSIONSYS *system, i32 index);
extern MISSIONSYS *MissionSys;
struct StatusMission64;

extern LEVELDATA_s *LDataList;
extern LEVELDATA_s *g_unklb1x00aca6e0;
extern "C" i32 LevelCompletionFallbackFlagPC;
extern i32 g_unk009c3d1c;
extern i32 g_unk00ac166c;
extern LEVELDATA_s *CREDITS_LDATA;
extern "C" i32 g_unk00936ca0;
extern i32 g_unk00aab218;
extern i32 g_unk00aab21c;
extern i32 g_unk00aab250[];
extern i32 g_unk00aab254;
void NuSound3StopRumble(void);

// from lb1 gameapi/gamestatus_lsw_unk.cpp
extern "C" void FinishStatusPacket(i32 choice) {
    RememberPlayerIDs(1, g_unk00ad18a8.player_models[0], g_unk00ad18a8.player_models[1]);
    if (g_unk00ad18a8.finish_callback != 0 && g_unk00ad18a8.finish_callback(((StatusWorld64 *)WORLD), &g_unk00ad18a8, choice)) {
        return;
    }
    NewLData = (*(LEVELDATA_s * (*(*))(i32)) & g_unk00936cac)(*(i32 *)&WORLD->current_level);

    if (choice == 0 && ((g_unk00ad18a8.flag_bits & 0x100) != 0 ||
                        (StartupGameFlag1 != 0 && (g_unk00ad18a8.challenge_state != 0 || g_unk00ad18a8.mission_state != 0)))) {
        NewLData = Area_FindNextPlayLevel(ADataList[g_unk00ad18a8.area->index].levels_60[0]);
        ResetBits = 0xffffffbf;
        g_unk00acc7a8 = 1;
        FADETYPE fade;
        fade.type = g_unk0091a970();
        FadeSys.SetFade(fade, 0);
        NeedScreenGrab(1);
        FUN_005bacd0();
        if (g_unk00ad18a8.challenge_state != 0) {
            InitChallenge(g_unk00ad18a8.area->index);
        }
        if (g_unk00ad18a8.mission_state != 0) {
            InitMission(MissionSys, ((struct MISSIONDATA_s *)MissionSys->active)->index);
            NewLData = &LDataList[((struct MISSIONDATA_s *)MissionSys->active)->level];
        }
    } else if (choice == 0 && g_unk00ad18a8.next_area != -1) {
        NewLData = &LDataList[ADataList[g_unk00ad18a8.next_area].levels_60[0]];
        if ((ADataList[g_unk00ad18a8.next_area].flags & 2) != 0) {
            LevelCompletionFallbackFlagPC = 1;
        } else {
            g_unk009c3d1c = 1;
            if ((g_unk00ad18a8.flag_bits & 0x400) != 0) {
                g_unk00ac166c = 1;
            }
        }
    } else if (StartupGameFlag1 != 0 && ((g_unk00ad18a8.flag_bits & 0x400) != 0 ||
                                         ((g_unk00ad18a8.area->flags & 4) != 0 && (g_unk00ad18a8.flag_bits & 0x40) == 0))) {
        NewLData = CREDITS_LDATA;
    }
    if ((g_unk00ad18a8.flag_bits & 0x800) != 0) {
        NewLData = (*(LEVELDATA_s * (*(*))(i32)) & g_unk00936cac)(*(i32 *)&WORLD->current_level);
    }
    if (NewLData->area_index != -1 && (ADataList[NewLData->area_index].flags & 0x40) != 0 && g_unk00ad18a8.mission_state != 0 &&
        ((struct MISSIONDATA_s *)MissionSys->active) != 0) {
        g_unk00936ca0 = ((struct MISSIONDATA_s *)MissionSys->active)->index;
    }
    if ((NewLData->flags & 0x1000000) != 0) {
        g_unk00aab218 = g_unk00aab21c = 0;
    } else {
        g_unk00aab218 = g_unk00aab250[0];
        g_unk00aab21c = g_unk00aab254;
    }
    NuSound3StopRumble();
}

void RememberPlayerIDs(i32 a, i32 b, i32 c);

struct StatusWorld64 {
    char pad0[0x12c];
    i32 f12c;
};

struct StatusLevel64 {
    u8 gap0[0x64 - 0x0];
    u32 flags;
    u8 gap68[0xab - 0x68];
    i8 area;
    u8 gapac[0x148 - 0xac];
};

extern LEVELDATA_s *NewLData;
extern LEVELDATA_s *(*g_unk009638ac)(i32);
LEVELDATA_s *Area_FindNextPlayLevel(i32 level);

extern AREADATA_s *ADataList;
extern u32 ResetBits;
extern i32 g_unk00aca570;
extern i32 (*g_unk009441a0)(void);
void NeedScreenGrab(i32 needed);
void FUN_005a57d0(void);
void InitChallenge(i32 area);

struct StatusMission64 {
    char pad0[2];
    i16 level;
    char pad4[0x12 - 4];
    i8 index;
};

void InitMission(MISSIONSYS *system, i32 index);
extern MISSIONSYS *MissionSys;
extern LEVELDATA_s *LDataList;
extern LEVELDATA_s *g_unk00acb6e0;
extern i32 g_unk00a97d5c;
extern i32 g_unk009ca990;
extern i32 g_unk00a97d3c;
extern LEVELDATA_s *CREDITS_LDATA;
extern i32 g_unk009638a0;
extern i32 g_unk00ab0840;
extern i32 g_unk00ab0844;
extern i32 g_unk00ab0878[];
extern i32 g_unk00ab087c;
void NuSound3StopRumble(void);

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void Unk_00624830(void) {
}

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_00624840(Unk0064cdd0Entry *entry, i32 count, u32 *src) {
    g_unk00ad23cc = entry;
    g_unk00ad23f8.lsw_packet = (void *)src[0];
    g_unk00ad23f8.init_callback = (i32(*)(void *, StatusPacket64d2c0 *))src[1];
    g_unk00ad23f8.callback_08 = (void *)src[2];
    g_unk00ad23f8.callback_0c = (void *)src[3];
    g_unk00ad23f8.callback_10 = (void *)src[4];
    g_unk00ad23f8.area_callback = (void (*)(StatusAreaData64d2c0 *))src[5];
    g_unk00ad23f8.completed_callback = (void (*)(StatusPacket64d2c0 *))src[6];
    g_unk00ad23f8.f70 = ((f32 *)src)[7];
}

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_006248a0(AREADATA_s *o) {
    if (Game_AreaSave != 0 && o != 0 && EPISODECOUNT > 0 && EDataList->area_ids[0] == o->index) {
        for (i32 i = 1; i < EPISODECOUNT; i++) {
            Game_AreaSave[EDataList[i].area_ids[0]].open = 1;
        }
    }
}

extern "C" GAMEPAD_s GamePad[];
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern u32 g_unk00933128;
extern "C" u32 g_unk00933178;
extern "C" f32 CoinTotalScale;
extern i32 g_unk0096030c;
extern f32 g_unk00ac16a0;
extern i32 g_unk00ad1a10;
extern LEVELDATA_s *g_unk009c3864;
extern "C" i32 NextArea_FreePlay;
extern "C" i32 FreePlay;
extern f32 g_unk00ad37ac;
extern f32 g_unk00ad37a8;
extern i32 g_unk00aab31c;
extern i32 g_unk009c43a0;
extern LEVELDATA_s *g_unk00acc92c;

struct NuMusic {
    void SetFader(f32 target, f32 rate);
};

extern NuMusic music_man;
extern "C" void GameAudio_PlaySfx(i32 id, nuvec_s *position, i32 a, i32 b);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FUN_0042f080(void);
void Unk_UpdateAllRumble(void);

void FUN_00624910(void) {
    f32 delta = FRAMETIME;
    i32 confirm = 0;
    i32 up = 0;
    i32 down = 0;
    CoinTotalScale = SeekLinearF(CoinTotalScale, 1.0f, (f32)(FRAMETIME * 3.0));
    g_unk00ad12b8 = g_unk00ad12bc = -1;
    if (GAMEDEMO != 0) {
        if (g_unk0096030c != 0) {
            switch (GAMEDEMO) {
                case 1:
                    if (g_unk00ac16a0 == 0.0f && NewLData == NULL) {
                        for (i32 i = 0; i < 2; i++) {
                            if (confirm != 0 || up != 0 || down != 0) {
                                break;
                            }
                            if (g_unk00ad24a4[i] != 0) {
                                if ((GamePad[i].buttons_pressed & g_unk00933178) != 0) {
                                    confirm = 1;
                                } else if ((GAMEPAD_DUP & GamePad[i].left_pressed) != 0 ||
                                           (GAMEPAD_DUP & GamePad[i].buttons_pressed) != 0) {
                                    up = 1;
                                } else if ((GAMEPAD_DDOWN & GamePad[i].left_pressed) != 0 ||
                                           (GAMEPAD_DDOWN & GamePad[i].buttons_pressed) != 0) {
                                    down = 1;
                                }
                            }
                        }
                        if (confirm != 0) {
                            GameAudio_PlaySfx(0x39, NULL, 0, 0);
                            switch (g_unk00ad1a10) {
                                case 0:
                                    GAMEDEMO = 2;
                                    NewLData = g_unk009c3864;
                                    NextArea_FreePlay = 1;
                                    FreePlay = 1;
                                    FUN_0042f080();
                                    g_unk00ad37ac = 1.0f;
                                    g_unk00aab31c = 1;
                                    g_unk009c43a0 = 1;
                                    g_unk00ad37a8 = 0.0f;
                                    break;
                                case 1:
                                    g_unk02a17b60(PCInputInstance, 0x10, 0, 0);
                                    break;
                            }
                        } else if (up != 0) {
                            if (g_unk00ad1a10 > 0) {
                                g_unk00ad1a10--;
                                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                            }
                        } else if (down != 0) {
                            if (g_unk00ad1a10 < 1) {
                                g_unk00ad1a10++;
                                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                            }
                        }
                    }
                    break;
                case 2:
                    if (GameTimer.time_elapsed >= 8.0f) {
                        g_unk02a17b60(PCInputInstance, 0x10, 0, 0);
                    }
                    break;
            }
        } else {
            if (GameTimer.last_time_elapsed < 8.0f && GameTimer.time_elapsed >= 8.0f) {
                music_man.SetFader(0.0f, 1.75f);
            }
            if (GameTimer.time_elapsed >= 10.0f) {
                NewLData = g_unk00acc92c;
            }
        }
        return;
    }
    if (g_unk00ad18a8.status_flags == 0) {
        if (GameTimer.time_elapsed >= 15.0) {
            FinishStatusPacket(0);
        }
        if (g_unk00ad18a8.status_flags == 0) {
            return;
        }
    }
    if (g_unk00ad18a8.newly_completed == 0 || g_unk00ad18a8.episode_id != 0 || EDataList == NULL || EDataList->area_ids == NULL ||
        g_unk00ad18a8.area_id != EDataList->area_ids[0]) {
        u32 button = g_unk00933178;
        if (Text_Language != 0) {
            button = g_unk00933128;
        }
        if (((g_unk00ad24a4[0] != 0 && (GamePad[0].buttons_pressed & button) != 0) ||
             (g_unk00ad24a4[1] != 0 && (GamePad[1].buttons_pressed & button) != 0) || (g_unk00ad18a8.flag_bits & 2) != 0) &&
            (g_unk00ad18a8.flag_bits & 0x2000) == 0) {
            if (g_unk00ad18a8.stage != NULL && g_unk00ad18a8.stage->skip_callback != NULL) {
                g_unk00ad18a8.stage->skip_callback(g_unk00ad18a8.stage, &g_unk00ad18a8);
            }
        }
    }
    if (g_unk00ad18a8.stage != NULL && g_unk00ad18a8.stage->update_callback != NULL) {
        if ((g_unk00ad18a8.flag_bits & 0x2000) != 0) {
            g_unk00ad18a8.stage->update_callback(g_unk00ad18a8.stage, &g_unk00ad18a8, 0.0f);
        } else {
            g_unk00ad18a8.stage->update_callback(g_unk00ad18a8.stage, &g_unk00ad18a8, delta);
        }
    }
    Unk_UpdateAllRumble();
}

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void Unk_00624ca0(char *unused) {
}

struct StatusWorld64;
struct WORLDINFO_s;

struct EDATA_s;
struct HUBMINIKITPIECE_s;

struct MINIKIT {
    nugscn_s *gscn;            // 0x00
    HUBMINIKITPIECE_s *pieces; // 0x04
    u8 piece_count;            // 0x08
    i8 field_0x9;              // 0x09
    i16 id;                    // 0x0a
    nuhspecial_s shadow;       // 0x0c
};

struct HUBMINIKITPIECE_s {
    nuhspecial_s special; // 0x00
    numtx_s matrix;       // 0x0c
    u8 pad4c[0x64 - 0x4c];
    u8 direction;       // 0x64
    u8 pad65;           // 0x65
    u8 enabled;         // 0x66
    u8 direction_index; // 0x67
};

extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern StatusMiniKitCache64 g_unk00ad15b0[10];
extern i32 g_unk00939790;
i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix);

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_00622b50(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, STATUSPACKET_s *packet, f32 phase) {
    if ((*(struct MINIKIT *)&WORLD->minikit).gscn == 0 || (*(struct MINIKIT *)&WORLD->minikit).pieces == 0) {
        return;
    }
    NUVEC offset = v000;
    NUVEC done;
    done.x = done.y = done.z = scale;
    NUVEC growing;
    growing.x = growing.y = growing.z = collected_scale;
    switch ((i8)(*(struct MINIKIT *)&WORLD->minikit).pieces[currentminikit].direction) {
        case 0:
            offset.x += NuSinApprox((i32)(phase * 32768.0)) * g_unk00938d14;
            break;
        case 1:
            offset.x -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00938d14;
            break;
        case 2:
            offset.y += NuSinApprox((i32)(phase * 32768.0)) * g_unk00938d14;
            break;
        case 3:
            offset.y -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00938d14;
            break;
        case 4:
            offset.z -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00938d14;
            break;
        case 5:
            offset.z += NuSinApprox((i32)(phase * 32768.0)) * g_unk00938d14;
            break;
    }
    for (i32 index = 0; index < packet->minikit_max; index++) {
        if (index >= (*(struct MINIKIT *)&WORLD->minikit).piece_count || index >= max_pieces) {
            break;
        }
        StatusMtx64 matrix = (*(StatusMtx64 *)&(*(struct MINIKIT *)&WORLD->minikit).pieces[index].matrix.m00);
        if (index >= currentminikit) {
            NuMtxScale((numtx_s *)&matrix, &growing);
            f32 reveal = index == currentminikit ? slideseek : 1.0f;
            reveal = NuCosApprox((i32)(reveal * 16384.0 + 49152.0));
            StatusPiece64 *piece = &*(StatusPiece64 *)&(*(struct MINIKIT *)&WORLD->minikit).pieces[index].special.scene;
            switch (piece->direction) {
                case 0:
                    matrix.m[3][0] -= (piece->direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 1:
                    matrix.m[3][0] += (piece->direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 2:
                    matrix.m[3][1] -= (piece->direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 3:
                    matrix.m[3][1] += (piece->direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 4:
                    matrix.m[3][2] += (piece->direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 5:
                    matrix.m[3][2] -= ((*(struct MINIKIT *)&WORLD->minikit).pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
            }
        } else {
            NuMtxScale((numtx_s *)&matrix, &done);
        }
        if (index <= currentminikit) {
            matrix.m[3][0] += offset.x;
            matrix.m[3][1] += offset.y;
            matrix.m[3][2] += offset.z;
        }
        NuMtxRotateYInline(&matrix.m[0][0], (u16)(NuFmod(GameTimer.time_elapsed, 2.0f) * 0.5 * 65536.0));
        NuMtxRotateZInline(&matrix.m[0][0], (u16)(NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 2.24f) / 2.24f * 65536.0)) * 2730.0));
        NuMtxRotateXInline(&matrix.m[0][0],
                           (u16)(NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.87f) / 1.87f * 65536.0)) * 2730.0 - 5461.0));
        matrix.m[3][0] += PANEL3DMULX * x;
        matrix.m[3][1] += PANEL3DMULY * y;
        matrix.m[3][2] += z;
        if (index < 10) {
            g_unk00ad15b0[index].matrix = matrix;
            g_unk00ad15b0[index].piece = &*(StatusPiece64 *)&(*(struct MINIKIT *)&WORLD->minikit).pieces[index].special.scene;
            g_unk00ad15b0[index].active = 1;
        }
        if (WORLD->lev_objs[g_unk00939790].active != 0) {
            DrawPanel3DObjectMtxNoAlpha(&(*(struct MINIKIT *)&WORLD->minikit).pieces[index].special, (numtx_s *)&matrix);
        }
    }
}
