// legoapi/status_alternate.cpp: ported from saga-pc.
#include <new>
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/utilities.h"
#include "legogame/gamestatus.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct IndexEntryView {
    char *name; // 0x00
    i32 *idx;   // 0x04
};

extern i32 g_unk009bc56c;
extern i32 g_unk009bc568;
extern i32 g_unk009bc558;
extern i32 g_unk009bc574;

IndexEntryView dat_lb1x0093c674[5] = {{"flock_batman", &g_unk009bc56c},
                                      {"climb_batman", &g_unk009bc568},
                                      {"pushobstacle_batman", &g_unk009bc558},
                                      {"penguin_bomb", &g_unk009bc574},
                                      {0}};

extern i32 g_unk009bc560;
extern i32 g_unk009bc564;
extern i32 g_unk009bc570;
extern i32 g_unk009bc55c;
extern i32 g_unk009bc554;

IndexEntryView g_unk0090f96c[6] = {{"flock_indy", &g_unk009bc560},    {"climb_indy", &g_unk009bc564}, {"pushobstacle_indy", &g_unk009bc570},
                                   {"minekart_indy", &g_unk009bc55c}, {"Bug_Swarm", &g_unk009bc554},  {0}};
f32 g_unk0090faa8 = -0.25f;

struct StatusStageType {
    void *draw;     // 0x00
    void *update;   // 0x04
    void *skip;     // 0x08
    i32 type;       // 0x0c
    i16 object;     // 0x10
    i32 special[3]; // 0x14, an nuhspecial_s
};

void FUN_004740f0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00473c80(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
extern "C" void FUN_00473c20(struct STATUS_STAGE_s *stage, struct STATUSPACKET_s *packet);
void FUN_00470aa0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00470730(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_00470720(i32, struct StatusPacket64 *);
void FUN_00473160(void);
void FUN_00472eb0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
extern "C" void FUN_00472ea0(i32 unused, struct STATUSPACKET_s *packet);
extern "C" void Unk_00473c10(void);
extern "C" void Unk_00473c00(void);
extern "C" void Stage6_Alt_Skip(struct STATUS_STAGE_s *, struct STATUSPACKET_s *);
void FUN_00471340(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00471030(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
extern "C" void Coins_Alt_Skip(struct STATUS_STAGE_s *, struct STATUSPACKET_s *);
void FUN_0046ec90(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0046e6d0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0046e6c0(i32, struct STATUSPACKET_s *);
void FUN_0046fb90(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0046f650(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0046f5d0(struct Unk47e300State *, struct StatusPacket64 *);
void FUN_004703d0(struct STATUS_STAGE_s *, void *, i32);
void FUN_004702a0(struct Unk47e300State *, void *, f32);
void FUN_00470270(i32, struct StatusPacket64 *);
void FUN_004723b0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_00471ce0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_00471cc0(i32, struct STATUSPACKET_s *);
extern "C" void BonusComplete_Alt_Draw(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
extern "C" void FUN_00474ab0(struct STATUS_STAGE_s *stage, struct STATUSPACKET_s *packet, f32 elapsed);
extern "C" void FUN_00474aa0(i32 unused, struct STATUSPACKET_s *packet);
void FUN_00472d60(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
extern "C" void FUN_00472ac0(struct STATUS_STAGE_s *ctx, struct STATUSPACKET_s *packet, f32 elapsed);
extern "C" void FUN_00474d50(struct STATUS_STAGE_s *stage, struct STATUSPACKET_s *packet, f32 elapsed);
extern "C" void FUN_00474dd0(struct STATUS_STAGE_s *s, struct STATUSPACKET_s *p, f32 dt);
extern "C" void Fade_Alt_Update(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);

StatusStageType g_unk0090faf0[20] = {{(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 13, 3},
                                     {(void *)FUN_00470aa0, (void *)FUN_00470730, (void *)FUN_00470720, 18, 4},
                                     {FUN_00473160, (void *)FUN_00472eb0, (void *)FUN_00472ea0, 5, 5},
                                     {(void *)Unk_00473c10, (void *)Unk_00473c00, (void *)Stage6_Alt_Skip, 6, 6},
                                     {(void *)FUN_00471340, (void *)FUN_00471030, (void *)Coins_Alt_Skip, 3, 7},
                                     {(void *)FUN_0046ec90, (void *)FUN_0046e6d0, (void *)FUN_0046e6c0, 1, 8},
                                     {(void *)FUN_0046ec90, (void *)FUN_0046e6d0, (void *)FUN_0046e6c0, 2, 3},
                                     {(void *)FUN_0046fb90, (void *)FUN_0046f650, (void *)FUN_0046f5d0, 4, 4},
                                     {(void *)FUN_004703d0, (void *)FUN_004702a0, (void *)FUN_00470270, 17, 5},
                                     {(void *)FUN_004723b0, (void *)FUN_00471ce0, (void *)FUN_00471cc0, 19, 6},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 8, 7},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 14, 8},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 23, 3},
                                     {(void *)FUN_004740f0, (void *)FUN_00473c80, (void *)FUN_00473c20, 26, 4},
                                     {(void *)BonusComplete_Alt_Draw, (void *)FUN_00474ab0, (void *)FUN_00474aa0, 22, 5},
                                     {(void *)FUN_00472d60, (void *)FUN_00472ac0, NULL, 9, 6},
                                     {NULL, (void *)FUN_00474d50, NULL, 10, -1},
                                     {NULL, (void *)FUN_00474dd0, NULL, 11, -1},
                                     {NULL, (void *)Fade_Alt_Update, NULL, 12, -1},
                                     {NULL, NULL, NULL, -1, -1}};

/* A second status-screen stage set, registered from the non-LSW branch of
   LoadPermData. The functions below compile to the same code as their LSW
   counterparts; the stage type in each comment comes from its stage table. */

extern "C" {
    static f32 StatusAltScale = 1.0f;
    static f32 StatusAltTitleY = 0.5f;

    void Coins_Alt_Skip(STATUS_STAGE_s *, STATUSPACKET_s *);

    void Stage6_Alt_Skip(STATUS_STAGE_s *, STATUSPACKET_s *);

    void BonusComplete_Alt_Draw(STATUS_STAGE_s *, STATUSPACKET_s *, i32);

    void Fade_Alt_Update(STATUS_STAGE_s *, STATUSPACKET_s *, f32);

    void Unk_00473c00(void) {
    }

    void Unk_00473c10(void) {
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00473c20(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        if (stage->type == 0x1a && packet->mission_state == 2) {
            *packet->score = packet->reward_score;
        }
        if (stage->type == 0x17 && packet->challenge_state == 2) {
            *packet->score = packet->reward_score;
        }
        NextStatusStage(packet);
    }

    extern i32 g_unk00ad20f4;

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474ab0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
        switch (stage->step) {
            case 0:
                stage->step_time = 0.0f;
                stage->step = 1;
                stage->step_duration = packet->newly_completed != 0 ? 4.0f : 0.5f;
                g_unk00ad20f4 = 1;
                break;
            case 1: {
                f32 previous = stage->step_time;
                f32 now = stage->step_time + elapsed;
                stage->step_time = now;
                if (stage->step_duration <= now) {
                    NextStatusStage(packet);
                } else if (packet->newly_completed != 0 && previous < 0.5f && now >= 0.5f) {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                    NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                }
                break;
            }
        }
    }

    static f32 StatusAltTextScale = StatusAltScale;

    /* Stage type 6. */
    void Stage6_Alt_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        if (stage->step == STATUS_STEP_START) {
            stage->step = STATUS_STEP_RUNNING;
        }
        NextStatusStage(packet);
        if (packet->stage->type == 7) {
            NextStatusStage(packet);
        }
    }

    /* Stage type 12. */
    void Fade_Alt_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
        switch (stage->step) {
            case STATUS_STEP_START:
                stage->step = STATUS_STEP_RUNNING;
                stage->step_time = 0.0f;
                stage->step_duration = 0.6f;
                break;
            case STATUS_STEP_RUNNING: {
                f32 accumulated = stage->step_time;
                accumulated += elapsed;
                stage->step_time = accumulated;
                if (stage->step_time >= stage->step_duration) {
                    FinishStatusPacket(packet->prompt_choice);
                }
                break;
            }
        }
    }

    struct Unk0064cdd0Entry;
    extern "C++" void FUN_00624840(Unk0064cdd0Entry *entry, i32 count, u32 *src);
    extern "C++" i32 FUN_0046d990(i32 unused, struct Unk0046d970Value **entry);
    extern "C++" i32 Unk_0046d9f0(void);
    extern "C++" i32 FUN_0046d970(struct Unk0046d970Flags **entry);
    extern "C++" void FUN_0046e0b0(struct Unk478810Obj *obj);
    extern "C++" i32 FUN_0046e1a0(struct Unk0046d970Value **entry);
    extern "C++" void FUN_0046e1f0(STATUSPACKET_s *packet);
    extern u8 g_unk009bc5ac[];

    void FUN_00474fd0(void) {
        u32 buf[11];
        memset(buf, 0, sizeof(buf));
        *(f32 *)&buf[7] = 2.0f;
        buf[0] = (u32)g_unk009bc5ac;
        buf[1] = (u32)FUN_0046d990;
        buf[3] = (u32)FUN_0046d970;
        buf[2] = (u32)Unk_0046d9f0;
        buf[5] = (u32)FUN_0046e0b0;
        buf[6] = (u32)FUN_0046e1a0;
        buf[4] = (u32)FUN_0046e1f0;
        FUN_00624840((struct Unk0064cdd0Entry *)g_unk0090faf0, 0, buf);
    }

    // from lb1 batman/aiactions_unk.cpp
    f32 NuSinApprox(i32 angle) {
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

    // from lb1 batman/aiactions_unk.cpp
    f32 NuFdiv(f32 a, f32 b) {
        if (a == 0.0f || b == 0.0f) {
            return 0.0f;
        }
        return a / b;
    }

    // from lb1 batman/aiactions_unk.cpp
    f32 NuFabs(f32 f) {
        u32 bits = *(u32 *)&f & 0x7fffffff;
        return *(f32 *)&bits;
    }

    /* Stage type 3. */
    void Coins_Alt_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        u32 remaining;
        remaining = packet->coins_remaining[0] + packet->coins_remaining[1];
        IncreaseScore(packet->score, remaining, 0);
        packet->coins_remaining[0] = 0;
        packet->coins_remaining[1] = 0;
        NextStatusStage(packet);
    }

    struct GAMEPAD_s { // size 0x60
        u8 pad0[0x8 - 0x0];
        u32 buttons_pressed; // 0x8
        u8 padc[0x10 - 0xc];
        u32 left_pressed; // 0x10
        u8 pad14[0x60 - 0x14];
    };

    typedef struct AREADATA_s {
        u8 pad0[0x7c - 0x0];
        u32 flags;
        u8 pad80[0xac - 0x80];
    } AREADATA;

    extern "C++" GAMEPAD_s GamePad[64];
    extern "C++" u32 g_unk00933178;
    extern "C" i32 status_prompt;
    extern "C" u32 GAMEPAD_DUP;
    extern "C" u32 GAMEPAD_DDOWN;

    struct Unk009aceb4AreaSave { // size 0x10
        u8 pad00[2];
        u8 complete; // 0x02
        u8 pad03[0xd];
    };

    extern "C++" Unk009aceb4AreaSave g_unk009aceb4[];

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00472ac0(STATUS_STAGE_s *ctx, STATUSPACKET_s *packet, f32 elapsed) {
        i32 selected = 0;
        i32 moved_up = 0;
        i32 moved_down = 0;
        f32 t;
        if (ctx->step == 0) {
            t = elapsed + ctx->step_time;
            ctx->step_time = t;
            if (t >= 0.5f) {
                for (i32 i = 0; i < 2 && selected == 0 && moved_up == 0 && moved_down == 0; i++) {
                    GAMEPAD_s *pad = &GamePad[i];
                    if (packet->player_active[i] != 0) {
                        if (pad->buttons_pressed & g_unk00933178) {
                            selected = 1;
                        } else if ((!(packet->flags_word & 0x40) && (packet->flags_word & 8) &&
                                    (packet->next_area == -1 || (((struct AREADATA_s *)packet->area)->flags & 2) != 0 ||
                                     g_unk009aceb4[packet->next_area].complete != 0)) ||
                                   (packet->flags_word & 0x100) || packet->challenge_state != 0 || packet->mission_state != 0) {
                            if (status_prompt > 0 && ((pad->left_pressed & GAMEPAD_DUP) || (pad->buttons_pressed & GAMEPAD_DUP))) {
                                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                                status_prompt--;
                                moved_up = 1;
                            } else if (status_prompt < 1 &&
                                       ((pad->left_pressed & GAMEPAD_DDOWN) || (pad->buttons_pressed & GAMEPAD_DDOWN))) {
                                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                                status_prompt++;
                                moved_down = 1;
                            }
                        }
                    }
                }
                if (selected != 0) {
                    if ((packet->flags_word & 8) && packet->next_area != -1 && !(((struct AREADATA_s *)packet->area)->flags & 2) &&
                        g_unk009aceb4[packet->next_area].complete == 0) {
                        packet->prompt_choice = 1;
                    } else {
                        packet->prompt_choice = (u8)status_prompt;
                    }
                    GameAudio_PlaySfx(0x39, NULL, 0, 0);
                    ctx->step_time = 0.0f;
                    ctx->step = 1;
                    ctx->step_duration = 0.5f;
                }
            }
        } else if (ctx->step == 1) {
            t = elapsed + ctx->step_time;
            ctx->step_time = t;
            if (t > ctx->step_duration) {
                NextStatusStage(packet);
            }
        }
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00472ea0(i32 unused, STATUSPACKET_s *packet) {
        NextStatusStage(packet);
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474aa0(i32 unused, STATUSPACKET_s *packet) {
        NextStatusStage(packet);
    }

    void BonusComplete_Alt_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
        if (current == 0) {
            return;
        }
        if (stage->step > STATUS_STEP_START && packet->newly_completed != 0) {
            f32 alpha;
            if (stage->step_time < 0.5f) {
                alpha = (f64)stage->step_time * 2.0;
            } else if (stage->step_time < 3.5) {
                alpha = 1.0f;
            } else {
                alpha = 1.0 - ((f64)stage->step_time - 3.5) * 2.0;
            }
            if (alpha > 0.0f) {
                i32 opacity = (i32)((f64)alpha * 128.0);
                SmartTextEx(TTab[dat_00880728], 0.0f, StatusAltTitleY, 1.0f, StatusAltTextScale, StatusAltTextScale, StatusAltTextScale, 0,
                            (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (u32)opacity);
            }
        }
    }

    // from lb1 batman/unk_004782f0.cpp
    void FUN_00474d50(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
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
    void FUN_00474dd0(STATUS_STAGE_s *s, STATUSPACKET_s *p, f32 dt) {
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
}
