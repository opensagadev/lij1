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
#include "legoapi/render/core/render.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/lib/hub.h"
#include "legogame/worldmapdefaults.h"

static f32 g_unk0090ff18 = 0.5f;
static f32 g_unk0090ff20 = 0.3f;
static f32 g_unk0090ff28 = 1.1f;
static f32 g_unk0090ff30 = -0.7f;
static f32 g_unk0090ff34 = -0.7f;
static f32 g_unk0090ff3c = 0.6f;
static f32 g_unk0090ff40 = 1.2f;
static f32 g_unk0090ff44 = 0.8f;
static f32 g_unk0090fefc = 0.6f;

struct Unk00476510Area {
    u8 pad00[0x80];
    u8 index; // 0x80
};

extern f32 g_unk00a90c70;

extern u8 g_unk009ad3c6;
extern f32 g_unk00918a64;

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

extern "C" {
    static f32 NuFdiv(f32 a, f32 b) {
        if (a == 0.0f || b == 0.0f) {
            return 0.0f;
        }
        return a / b;
    }
}

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

SAGA_DEFINE_VUVEC_CONSTANTS()
static VuVec g_unk00910430(1.0f, 1.0f, 0.0f, 1.0f);
static f32 g_unk00910440 = 0.075f;
static f32 g_unk00910444 = 4.0f;
f32 g_unk0090fed4 = 0.5f;
f32 g_unk0090fed8 = 0.4f;
f32 g_unk0090fedc = 2.0f;
f32 g_unk0090fee0 = 1.0f;
f32 g_unk0090fee4 = 0.1f;
f32 g_unk0090fee8 = 0.7f;
f32 g_unk0090feec = -0.1f;
f32 g_unk0090fef0 = 0.7f;
f32 g_unk0090fef4 = 0.5f;
f32 g_unk0090fef8 = 0.025f;
f32 g_unk0090ff00 = 1.75f;
f32 g_unk0090ff04 = 0.7f;
f32 g_unk0090ff08 = 0.8f;
f32 g_unk0090ff0c = 0.3f;
f32 g_unk0090ff4c = 5.0f;

struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern f32 MissionPlayerIconSize;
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

struct TextFontView;
i32 Text_SelectFont(TextFontView *t);
struct TextResetView;
void TextResetState_0059ef00(TextResetView *view);
extern WORLDINFO_s *WORLD;
extern i32 g_unk00ad20f4;

struct GAMEMESSAGE_s;
void PlaySfx(char *name, nuvec_s *pos);

struct Unk009aceb4AreaSave { // size 0x10
    u8 pad00[2];
    u8 complete; // 0x02
    u8 pad03[2];
    u8 minikit_count; // 0x05
    u8 pad06[0xa];
};

extern Unk009aceb4AreaSave g_unk009aceb4[];
extern i32 g_unk00ad1db4;
extern i32 currentminikit;
int FindGameMsgs(int type, int clear, int player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
void FUN_006231c0(i32 count);
extern u32 PickupFlickerFrame;

struct GAMEPAD_s {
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

extern GAMEPAD_s GamePad[64];
extern u32 g_unk00933178;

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

static f32 g_unk0090ff1c = 1.4f;
static f32 g_unk0090ff24 = 0.6f;
static f32 g_unk0090ff2c = -0.3f;
static f32 g_unk0090ff38 = 0.6f;
static f32 g_unk009bc5cc;
extern i16 g_unk009c52b4;
void FUN_00622b50(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, STATUSPACKET_s *packet, f32 phase);
void DrawMiniKitCount(f32 scale, f32 number_scale, i32 count, i32 total);

void FUN_00476990(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha = 1.0f;
    if (current != 0) {
        f32 blend;
        i32 count;
        switch (stage->step) {
            case 0:
                alpha = 0.0f;
                break;
            case 1:
                alpha = stage->step_time;
                if (stage->step_time < 1.0f) {
                    blend = stage->step_time;
                } else if (stage->step_time < stage->step_duration) {
                    blend = 1.0f;
                } else {
                    blend = 1.0f;
                }
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
                if (stage->step_time <= stage->step_duration) {
                    FUN_00622b50(g_unk009bc5cc, (g_unk0090ff2c - g_unk0090ff1c) * blend + g_unk0090ff1c, g_unk0090ff28, g_unk0090ff24, 0.0f,
                                 currentminikit, packet, 0.0f);
                } else {
                    FUN_00622b50(g_unk009bc5cc, g_unk0090ff2c, g_unk0090ff28, g_unk0090ff24, 0.0f, currentminikit, packet, 0.0f);
                }
                if (packet->new_minikits <= 0) {
                    count = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count;
                } else {
                    count = currentminikit;
                }
                if (count < 0) {
                    count = 0;
                }
                DrawMiniKitCount(blend, 1.0f, count, packet->minikit_max);
                break;
            case 2: {
                f32 size;
                if (stage->step_time < stage->step_duration - 0.25) {
                    size = NuSinApprox((i32)(NuFdiv(stage->step_time, stage->step_duration - 0.25) * 16384.0 + 49152.0) + 0x4000) *
                           g_unk0090ff24;
                } else {
                    size = g_unk0090ff24;
                }
                FUN_00622b50(g_unk009bc5cc, g_unk0090ff2c, g_unk0090ff28, g_unk0090ff24, size, currentminikit + 1, packet, 0.0f);
                if (packet->new_minikits <= 0) {
                    count = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count;
                } else {
                    count = currentminikit;
                }
                if (count < 0) {
                    count = 0;
                }
                DrawMiniKitCount(1.0f, 1.0f, count, packet->minikit_max);
                break;
            }
            case 3: {
                f32 phase;
                f32 wave;
                if (stage->step_time > stage->step_duration - jibberlen) {
                    phase = (stage->step_time - (stage->step_duration - jibberlen)) / jibberlen;
                } else {
                    phase = 0.0f;
                }
                FUN_00622b50(g_unk009bc5cc, g_unk0090ff2c, g_unk0090ff28, g_unk0090ff24, g_unk0090ff24, currentminikit + 1, packet, phase);
                if (packet->new_minikits <= 0) {
                    count = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count;
                } else {
                    count = currentminikit;
                }
                if (phase >= 0.5f) {
                    count++;
                }
                if (count < 0) {
                    count = 0;
                }
                wave = 1.0 - NuFabs(NuSinApprox(0x4000 - (i32)(phase * -32768.0)));
                DrawMiniKitCount(1.0f, wave * 0.25 + 1.0, count, packet->minikit_max);
                break;
            }
            case 4:
                alpha = 1.0 - stage->step_time;
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(NuFdiv(stage->step_time, stage->step_duration) * -32768.0)) + 1.0) * 0.5;
                FUN_00622b50((g_unk0090ff30 - g_unk009bc5cc) * blend + g_unk009bc5cc,
                             (g_unk0090ff34 - g_unk0090ff2c) * blend + g_unk0090ff2c, g_unk0090ff28,
                             (g_unk0090ff20 - g_unk0090ff24) * blend + g_unk0090ff24, 1.0f,
                             g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count, packet, 0.0f);
                if (stage->step_time < 1.0f) {
                    blend = 1.0 - stage->step_time;
                } else {
                    blend = 0.0f;
                }
                DrawMiniKitCount(1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5, 1.0f,
                                 g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count, packet->minikit_max);
                break;
            case 6:
                alpha = 1.0 - stage->step_time;
                if (stage->step_time < 1.0f) {
                    blend = 1.0 - stage->step_time;
                } else {
                    blend = 0.0f;
                }
                if (stage->step_time < stage->step_duration) {
                    DrawMiniKitCount(1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5, 1.0f,
                                     g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count, packet->minikit_max);
                    FUN_00622b50(g_unk009bc5cc, g_unk0090ff2c, g_unk0090ff28, g_unk0090ff24, 1.0f,
                                 g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count, packet, 0.0f);
                }
                break;
        }
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        Text_SelectFont((TextFontView *)WORLD);
        Text3DEx(TTab[g_unk009c52b4], 0.0f, -STATSPOSY, 1.0f, g_unk0090ff38, g_unk0090ff38, g_unk0090ff38, 0, 0xff, 0xff, 0xff,
                 (u8)(alpha * 128.0));
        TextResetState_0059ef00((TextResetView *)WORLD);
    } else if (stage->shown != 0) {
        char text[64];
        alpha = getFinishedStatusAlpha(packet);
        f32 scale = NuSinApprox((i32)(alpha * 16384.0));
        i32 opacity = (i32)(alpha * 128.0);
        f32 pulse = g_unk00a90c70;
        u8 count;
        if (pulse > 0.25f) {
            pulse = 0.0f;
        }
        f32 wave = 1.0 - NuFabs(NuSinApprox(0x4000 - (i32)(pulse * -32768.0)));
        pulse = 1.0 + wave;
        count = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count;
        if (count > 0) {
            if (alpha > 0.0f) {
                FUN_00622b50(g_unk0090ff30, g_unk0090ff34, g_unk0090ff28, g_unk0090ff20 * scale, 1.0f, count, packet, 0.0f);
            }
        } else {
            Text3DEx("?", g_unk0090ff30, -STATSPOSY, g_unk0090ff28, g_unk0090ff40 * pulse, g_unk0090ff40 * pulse, g_unk0090ff40 * pulse, 0,
                     0xff, 0xff, 0xff, (u8)opacity);
        }
        if (g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count == packet->minikit_max) {
            Text3DEx("$", g_unk0090ff30, -STATSPOSY, 1.0f, g_unk0090ff44, g_unk0090ff44, g_unk0090ff44, 0, 0xff, 0, 0x7f, (u8)opacity);
        } else {
            sprintf(text, "%i/%i", g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count, packet->minikit_max);
            Text3DEx(text, g_unk0090ff30, -STATSPOSY, 1.0f, g_unk0090ff3c, g_unk0090ff3c, g_unk0090ff3c, 0, 0xff, 0, 0x7f, (u8)opacity);
        }
    }
}

static f32 g_unk0090ff48 = 0.4f;

void FUN_00476510(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous;
    f32 jibber_start;
    switch (stage->step) {
        case 0:
            g_unk00ad1db4 = packet->new_minikits;
            if (g_unk00ad1db4 <= 0) {
                currentminikit = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count;
            } else {
                currentminikit = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count - g_unk00ad1db4;
            }
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = 1.0f;
            break;
        case 1:
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                if (g_unk00ad1db4 == 0) {
                    PlaySfx("TrueJedi_NOT", 0);
                    stage->step_duration = 1.0f;
                    stage->step = 4;
                } else {
                    stage->step = 2;
                    stage->step_duration = 0.5f;
                    slideseek = 1.0f;
                }
            }
            break;
        case 2:
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 3;
                stage->step_duration = g_unk0090ff48;
                PlaySfx("Jp_Ana_Jump", 0);
            }
            break;
        case 3:
            if (g_unk00ad1db4 > 0) {
                previous = stage->step_time;
                stage->step_time += elapsed;
                jibber_start = stage->step_duration - jibberlen;
                if (previous < jibber_start && stage->step_time >= jibber_start) {
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("MK-Panel", 0);
                }
                if (UpdateNewMiniKits(packet, stage) == 1) {
                    if (currentminikit >= packet->minikit_count) {
                        stage->step_duration = 1.0f;
                        stage->step_time = 0.0f;
                        stage->step = 4;
                    } else {
                        stage->step = 2;
                        stage->step_duration = 0.5f;
                        stage->step_time = 0.0f;
                    }
                }
            } else {
                stage->step_time = 0.0f;
                stage->step_duration = 3.0f;
                stage->step = 4;
            }
            if (stage->step == 4) {
                if (packet->flags_word & 0x10) {
                    stage->step = 6;
                    stage->step_duration = 1.0f;
                } else {
                    PlaySfx("TrueJedi_NOT", 0);
                }
            }
            break;
        case 4:
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
            }
            break;
        case 6:
            SetDrawGoldBrick(packet, packet->current_gold_brick);
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                if (previous < stage->step_duration) {
                    FUN_006231c0(10);
                    NewStatusRumbleBuzz(-1, 1.0f, 0.1f, 0);
                    GameAudio_PlaySfx(0x70, 0, 0, 0);
                } else if (FindGameMsgs(1, 0, -1, (GAMEMESSAGE_s *)NULL, (GAMEMESSAGE_s **)NULL) == 0) {
                    PlaySfx("Shop_BuyCheat", 0);
                    NextStatusStage(packet);
                }
            } else if (PickupFlickerFrame % 6 < 3 && (PickupFlickerFrame - 1) % 6 >= 3) {
                NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 2);
            }
            break;
    }
}

extern i16 g_unk009bc5d8;
extern f32 g_unk009bc5e8;

void FUN_004753c0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous;
    f32 target;
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 1.0f;
            break;
        case 1:
            stage->step_time = elapsed + stage->step_time;
            if (stage->step_time >= stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step = 2;
                stage->step_duration = 3.0f;
                packet->true_hero_percent = 0.0f;
                g_unk0090ff4c = 5.0f;
            }
            break;
        case 2:
            SetDrawGoldBrick(packet, packet->current_gold_brick);
            if (!(packet->flags_word & 4)) {
                target = packet->collected_score * 100.0 / packet->true_hero_target;
                if (target > 99.0f) {
                    target = 99.0f;
                }
            } else {
                target = 100.0f;
            }
            stage->step_time = elapsed + stage->step_time;
            packet->true_hero_percent = elapsed * (100.0 / stage->step_duration) + packet->true_hero_percent;
            if (packet->true_hero_percent > target) {
                packet->true_hero_percent = target;
            } else if (packet->true_hero_percent >= g_unk0090ff4c) {
                PlaySfx("Status_GoldBarDec", 0);
                g_unk0090ff4c += 10.0;
            }
            if (stage->step_time > stage->step_duration) {
                stage->step_time = 0.0f;
                stage->step_duration = 1.0f;
                if (stage->type == 2) {
                    stage->step = 6;
                    PlaySfx("TrueJedi_NOT", 0);
                } else {
                    stage->step = 3;
                    GameAudio_PlaySfx(0x35, 0, 0, 0);
                }
            }
            break;
        case 4:
            previous = stage->step_time;
            stage->step_time = elapsed + stage->step_time;
            if (stage->step_time >= stage->step_duration) {
                if (previous < stage->step_duration) {
                    FUN_006231c0(5);
                    NewStatusRumbleBuzz(-1, 1.0f, 0.1f, 0);
                    GameAudio_PlaySfx(0x70, 0, 0, 0);
                } else if (FindGameMsgs(1, 0, -1, (GAMEMESSAGE_s *)NULL, (GAMEMESSAGE_s **)NULL) == 0) {
                    PlaySfx("Shop_BuyCheat", 0);
                    if (stage->step_time > 2.0f) {
                        g_unk009bc5d8 = 0;
                        NextStatusStage(packet);
                    }
                }
            } else if (PickupFlickerFrame % 6 < 3 && (PickupFlickerFrame - 1) % 6 >= 3) {
                NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 2);
            }
            break;
        case 3:
            stage->step_time = elapsed + stage->step_time;
            if (stage->step_time >= stage->step_duration) {
                stage->step = 4;
                stage->step_time = 0.0f;
                stage->step_duration = 1.0f;
                g_unk009bc5e8 = 0.0f;
            }
            break;
        case 6:
            stage->step_time = elapsed + stage->step_time;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
            }
            break;
    }
}

extern i32 g_unk00aab2e0;
extern i16 g_unk009c5288;
extern i16 g_unk009c528c;
extern i16 g_unk009c5944;
extern i16 g_unk009bc5d8;
extern f32 g_unk00938cf0;
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);

void FUN_004757b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
    f32 alpha = 1.0f;
    if (draw != 0) {
        char text[0x100];
        f32 blend;
        switch (stage->step) {
            case 0:
                alpha = 0.0f;
                break;
            case 1:
                alpha = stage->step_time;
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(NuFdiv(stage->step_time, stage->step_duration) * -32768.0)) + 1.0) * 0.5;
                FUN_004deae0(0.0f, (g_unk0090ff04 - g_unk00918a64) * NuSinApprox((i32)(blend * 16384.0)) + g_unk00918a64, 0, 100, 1.0f,
                             (g_unk0090ff00 - 1.0f) * blend + 1.0f, 1.0f, 0);
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                } else if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                break;
            case 2:
                blend = stage->step_time;
                if (blend > 1.0f) {
                    blend = 1.0f;
                }
                FUN_004deae0(0.0f, g_unk0090ff04, (i32)packet->true_hero_percent, 100, 1.0f, g_unk0090ff00, 1.0f, 0);
                sprintf(text, "%i%%", (i32)packet->true_hero_percent);
                Text_SelectFont((TextFontView *)WORLD);
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
                Text3DEx(text, 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08, g_unk0090ff08, g_unk0090ff08, 0, 0xff, 0xbf, 0,
                         (u8)(blend * 128.0));
                TextResetState_0059ef00((TextResetView *)WORLD);
                break;
            case 3:
                if (stage->step_time < 1.0f) {
                    blend = stage->step_time;
                } else if (stage->step_time < stage->step_duration) {
                    blend = 1.0f;
                } else {
                    blend = 1.0f;
                }
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
                if (blend < 1.0f) {
                    f32 grow = 1.0 + blend * 0.5;
                    f32 shrink = 1.0 - blend * 0.5;
                    Text_SelectFont((TextFontView *)WORLD);
                    Text3DEx("100%", 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08 * grow, g_unk0090ff08 * grow, g_unk0090ff08 * grow, 0, 0xff,
                             0xbf, 0, (u8)((1.0 - blend) * 64.0));
                    Text3DEx("100%", 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08 * shrink, g_unk0090ff08 * shrink, g_unk0090ff08 * shrink, 0,
                             0xff, 0xbf, 0, (u8)((1.0 - blend) * 64.0));
                    TextResetState_0059ef00((TextResetView *)WORLD);
                }
                if (stage->step_time < 1.0f) {
                    blend = 1.0 - stage->step_time;
                } else {
                    blend = 0.0f;
                }
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
                FUN_004deae0(0.0f, (g_unk0090ff04 - g_unk00918a64) * NuSinApprox((i32)(blend * 16384.0)) + g_unk00918a64,
                             (i32)packet->true_hero_percent, 100, 1.0f, (g_unk0090ff00 - 1.0f) * blend + 1.0f, 1.0f, 0);
                break;
            case 4: {
                if (stage->step_time < 1.0f) {
                    blend = stage->step_time;
                } else if (stage->step_time < stage->step_duration) {
                    blend = 1.0f;
                } else {
                    blend = 1.0f;
                }
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
                f32 total;
                if (FindGameMsgs(1, 0, -1, (GAMEMESSAGE_s *)NULL, (GAMEMESSAGE_s **)NULL) != 0) {
                    total = 1.0f;
                } else if (stage->step_time > stage->step_duration &&
                           FindGameMsgs(1, 0, -1, (GAMEMESSAGE_s *)NULL, (GAMEMESSAGE_s **)NULL) == 0) {
                    if (stage->step_time > stage->step_duration && g_unk009bc5d8 == 0) {
                        stage->step_time = 1.01f;
                        g_unk009bc5d8 = 1;
                    }
                    total = NuFdiv(stage->step_time, stage->step_duration);
                } else {
                    total = NuFdiv(stage->step_time, stage->step_duration);
                }
                f32 grow = 1.0 + blend * 0.5;
                f32 shrink = 1.0 - blend * 0.5;
                Text_SelectFont((TextFontView *)WORLD);
                Text3DEx("100%", 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08 * grow, g_unk0090ff08 * grow, g_unk0090ff08 * grow, 0, 0xff, 0xbf,
                         0, (u8)((1.0 - blend) * 64.0));
                Text3DEx("100%", 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08 * shrink, g_unk0090ff08 * shrink, g_unk0090ff08 * shrink, 0, 0xff,
                         0xbf, 0, (u8)((1.0 - blend) * 64.0));
                sprintf(text, "%i%%", (i32)packet->true_hero_percent);
                Text3DEx(text, 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08, g_unk0090ff08, g_unk0090ff08, 0, 0xff, 0xbf, 0,
                         (u8)(blend * 128.0));
                TextResetState_0059ef00((TextResetView *)WORLD);
                CoinTotal_Draw(*packet->score, (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(total * 16384.0)) + g_unk00918a64,
                               CoinTotalScale, 1, 1.0f, 0xff, 0xbf, 0);
                break;
            }
            case 6:
                alpha = 1.0 - stage->step_time;
                if (stage->type == 2 && alpha > 0.0f) {
                    sprintf(text, "%i%%", (i32)packet->true_hero_percent);
                    Text_SelectFont((TextFontView *)WORLD);
                    Text3DEx(text, 0.0f, g_unk0090ff0c, 1.0f, g_unk0090ff08, g_unk0090ff08, g_unk0090ff08, 0, 0xff, 0xbf, 0,
                             (u8)(alpha * 128.0));
                    TextResetState_0059ef00((TextResetView *)WORLD);
                }
                if (stage->step_time < 1.0f) {
                    blend = 1.0 - stage->step_time;
                } else {
                    blend = 0.0f;
                }
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
                FUN_004deae0(0.0f, (g_unk0090ff04 - g_unk00918a64) * NuSinApprox((i32)(blend * 16384.0)) + g_unk00918a64,
                             (i32)packet->true_hero_percent, 100, 1.0f, (g_unk0090ff00 - 1.0f) * blend + 1.0f, 1.0f, 0);
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                } else if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                break;
        }
        NuStrCpy(text, TTab[g_unk009c5944]);
        if (g_unk00aab2e0 != 0) {
            NuStrCat(text, " - ");
            i16 mode = packet->free_play ? g_unk009c528c : g_unk009c5288;
            NuStrCat(text, TTab[mode]);
        }
        Text_SelectFont((TextFontView *)WORLD);
        SmartTextEx(text, 0.0f, g_unk00938cf0, 1.0f, g_unk0090ff18, g_unk0090ff18, g_unk0090ff18, 0, 0xff, 0xff, 0xff, 1.7f, 1, NULL, 0,
                    (i32)(alpha * 128.0));
        TextResetState_0059ef00((TextResetView *)WORLD);
    }
}

extern i16 g_unk00908890;

void FUN_00477570(i32 unused, STATUSPACKET_s *packet) {
    AddToCollection(g_unk00908890);
    NextStatusStage(packet);
}

void FUN_00476490(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (!(packet->result_flags & 2)) {
        currentminikit += g_unk00ad1db4;
        if (packet->result_flags & 0x10) {
            if (!(stage->step == 6 && stage->step_time >= stage->step_duration)) {
                IncreaseScore(packet->score, 50000, 0);
            }
        }
    }
    NextStatusStage(packet);
}

void FUN_00475360(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (packet->collected_score > 0.0f && stage->step != 4 && stage->type != 2) {
        IncreaseScore(packet->score, 25000, 0);
    }
    NextStatusStage(packet);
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

extern i16 g_unk009c5124;
void FUN_00622b50(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, STATUSPACKET_s *packet, f32 phase);

// from lb1 batman/unk_004782f0.cpp
void FUN_004776d0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    if (current != 0) {
        f32 icon_alpha = 0.0f;
        i32 sliding;
        if (stage->step <= 0) {
            return;
        }
        sliding = 1;
        if (stage->step_time < 0.5f) {
            alpha = stage->step_time * 2.0f;
        } else if (stage->step_time < 3.5) {
            alpha = 1.0f;
        } else if (stage->step_time < 4.0f) {
            icon_alpha = (stage->step_time - 3.5) * 2.0;
            alpha = 1.0f - icon_alpha;
        } else {
            alpha = 0.0f;
            if (stage->step_time < 6.0f) {
                icon_alpha = 1.0f;
            } else if (stage->step_time < 6.5) {
                icon_alpha = 1.0f - (stage->step_time - 6.0) * 2.0;
                sliding = 0;
            } else {
                return;
            }
        }
        if (icon_alpha > 0.0f) {
            DrawCharIcon(g_unk00908890, 0.0f, (sliding ? (1.0f - NuSinApprox((i32)(icon_alpha * 16384.0f))) * -0.5f : 0.0f) + 0.225f, 0.0f,
                         0.4f, 0xd1, icon_alpha, icon_alpha, 1, NULL);
            SmartTextEx(TTab[((Unk4a6580Cdata *)CDataList)[g_unk00908890].f0], 0.0f, -0.1f, 1.0f, g_unk0090fefc, g_unk0090fefc,
                        g_unk0090fefc, 0, (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (i32)(icon_alpha * 128.0f));
        }
        if (alpha > 0.0f) {
            Text_SelectFont((TextFontView *)WORLD);
            Text3DEx(TTab[g_unk009c5124], 0.0f, 0.225f, 1.0f, g_unk0090fef0, g_unk0090fef0, g_unk0090fef0, 0, (u8)StatusRed,
                     (u8)StatusGreen, (u8)StatusBlue, (u8)(alpha * 128.0));
            TextResetState_0059ef00((TextResetView *)WORLD);
        }
    } else if (stage->shown != 0) {
        char text[64];
        alpha = getFinishedStatusAlpha(packet);
        f32 scale = NuSinApprox((i32)(alpha * 16384.0));
        i32 opacity = (i32)(alpha * 128.0);
        f32 pulse = g_unk00a90c70;
        u8 count;
        if (pulse > 0.25f) {
            pulse = 0.0f;
        }
        f32 wave = 1.0 - NuFabs(NuSinApprox(0x4000 - (i32)(pulse * -32768.0)));
        pulse = 1.0 + wave;
        count = g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count;
        if (count > 0) {
            FUN_00622b50(g_unk0090ff30, g_unk0090ff34, g_unk0090ff28, g_unk0090ff20 * scale, 1.0f, count, packet, 0.0f);
        } else {
            Text3DEx("?", g_unk0090ff30, -STATSPOSY, g_unk0090ff28, g_unk0090ff40 * pulse, g_unk0090ff40 * pulse, g_unk0090ff40 * pulse, 0,
                     0xff, 0xff, 0xff, (u8)opacity);
        }
        if (g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count == packet->minikit_max) {
            Text3DEx("$", g_unk0090ff30, -STATSPOSY, 1.0f, g_unk0090ff44, g_unk0090ff44, g_unk0090ff44, 0, 0xff, 0, 0x7f, (u8)opacity);
        } else {
            sprintf(text, "%i/%i", g_unk009aceb4[((Unk00476510Area *)packet->area)->index].minikit_count, packet->minikit_max);
            Text3DEx(text, g_unk0090ff30, -STATSPOSY, 1.0f, g_unk0090ff3c, g_unk0090ff3c, g_unk0090ff3c, 0, 0xff, 0, 0x7f, (u8)opacity);
        }
    }
}

// from lb1 batman/unk_004782f0.cpp
void FUN_00477d70(i32 unused, STATUSPACKET_s *packet) {
    NextStatusStage(packet);
}

// from lb1 batman/unk_004782f0.cpp
void FUN_00477d80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 5.0f;
            break;
        case 1: {
            f32 previous = stage->step_time;
            f32 now = stage->step_time + elapsed;
            stage->step_time = now;
            if (stage->step_duration <= now) {
                NextStatusStage(packet);
            } else if (previous < 0.75f && now >= 0.75f) {
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            break;
        }
    }
}

struct Unk00477e70Area {
    u8 pad00[0x82];
    i8 cheat; // 0x82
};

struct Unk00477e70Text {
    u8 pad00[4];
    i16 *id; // 0x04
};

struct Unk00477e70Cheat {  // size 0x18
    Unk00477e70Text *text; // 0x00
    u8 pad04[0x14];
};

struct CHEATSYSTEM_s {
    Unk00477e70Cheat *cheats; // 0x00
};

extern CHEATSYSTEM_s *CheatSystem;
extern i16 g_unk009c512c;
extern TIMER g_unk00a90c38;

void FUN_00477e70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    u16 rotation;
    if (current == 0 || stage->step <= 0) {
        return;
    }
    if (stage->step_time < 1.0f) {
        alpha = NuSinApprox((i32)(stage->step_time * 16384.0));
    } else {
        f32 end = stage->step_duration - 1.0;
        if (stage->step_time < end) {
            alpha = 1.0f;
        } else {
            alpha = NuSinApprox((i32)((1.0 - (stage->step_time - end)) * 16384.0));
        }
    }
    f64 y = (0.5f - 1.5f) * alpha;
    Text_SelectFont((TextFontView *)WORLD);
    SmartTextEx(TTab[g_unk009c512c], 0.0f, 0.15f, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0, (u8)StatusRed, (u8)StatusGreen,
                (u8)StatusBlue, 1.7f, 1, NULL, 0, (i32)(alpha * 128.0));
    SmartTextEx(TTab[*CheatSystem->cheats[((Unk00477e70Area *)packet->area)->cheat].text->id], 0.0f, y + 1.5, 1.0f, g_unk0090fee8,
                g_unk0090fee8, g_unk0090fee8, 0, 0xff, 0xff, 0xff, 1.7f, 1, NULL, 0, 0x80);
    TextResetState_0059ef00((TextResetView *)WORLD);
    rotation = (u16)(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25 * 65536.0);
    DrawPanel3DObjectNoAlpha(0.0f, (-0.5f - -1.5f) * alpha + -1.5f, 1.0f, 1.0f, 1.0f, 1.0f, (u16)(NuSinApprox(rotation * 2) * 1820.0),
                             rotation, 0, &WORLD->level_objects[255].special, 2);
}

f32 iconalphaoverride = 0;
f32 StatusAllMiniKitsY = -0.5f;
f32 StatusIconY = 0;

// from lb1 legogame/unk_00679840.cpp
extern char g_unk00ad33c0[];

const char *FUN_004751e0() {
    return g_unk00ad33c0;
}

struct Unk004751f0 {
    u8 pad00[0x3e8];
    f32 a; // 0x3e8
    f32 b; // 0x3ec
    void Set(f32 x, f32 y);
};

// from lb1 batman/hub_unk.cpp
void Unk004751f0::Set(f32 x, f32 y) {
    b = y;
    a = x;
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

void FUN_00475250(STATUSPACKET_s *packet) {
    if (packet->stage->step == -1) {
        packet->stage->step_time = 0.0f;
        packet->stage->step = 0;
    }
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

extern i16 g_unk009c5944;
extern i32 g_unk00aab2e0;
extern i16 g_unk009c528c;
extern i16 g_unk009c5288;
extern "C" i32 GOLDBRICKPOINTS;
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);
extern "C" void AddFancyMessage(char *text, f32 x, f32 y, f32 scale, f32 duration, i32 message_id, i32 colour_type);

void FUN_00478a90(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    i32 last = g_unk009ad3c6 - packet->previous_gold_bricks - 1;
    f32 previous;
    i32 i;
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = last * 2.5 + 2.0 + 3.0 + 1.0 + 1.0;
            break;
        case 1:
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
                break;
            }
            for (i = 0; i <= last; i++) {
                f32 start = i * 2.5 + 2.0;
                if (previous < start && stage->step_time >= start) {
                    char text[256];
                    nuvec_s position;
                    i16 message_id;
                    char *message;
                    i32 gold_bricks;
                    GameAudio_PlaySfx(0x35, 0, 0, 0);
                    NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                    gold_bricks = packet->previous_gold_bricks + i + 1;
                    sprintf(text, "%i/%i", gold_bricks, GOLDBRICKPOINTS);
                    AddFancyMessage(text, 0.0f, 0.3f, 0.75f, 1.25f, 1, 1);
                    position.x = 0.0f;
                    position.y = 0.0375f;
                    position.z = 1.0f;
                    message_id = packet->gold_brick_messages[i];
                    if (message_id == g_unk009c5944) {
                        NuStrCpy(text, TTab[message_id]);
                        if (g_unk00aab2e0 != 0) {
                            NuStrCat(text, " - ");
                            NuStrCat(text, TTab[(packet->flags_word & 0x40) != 0 ? g_unk009c528c : g_unk009c5288]);
                        }
                        message = text;
                    } else {
                        message = TTab[message_id];
                    }
                    AddGameMessage(message, &position, 0.7f, &position, 0.7f, 255, 0, 127, 0x4020, 2.0f);
                    if (gold_bricks > 60) {
                        IncreaseScore(packet->score, 100000, 0);
                        CoinTotalScale = 1.5f;
                        PlaySfx("Shop_BuyCheat", 0);
                        Text_MakeScore(100000, text);
                        AddFancyMessage(text, 0.0f, -STATSPOSY, 0.5f, 1.25f, 0, 0);
                    }
                }
            }
            break;
    }
}

extern "C" i32 GOLDBRICKPOINTS;
extern TIMER g_unk00a90c38;
extern f32 iconalphaoverride;

void FUN_00478ea0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    char text[256];
    f32 alpha;
    i32 last;
    i32 gold_bricks;
    u16 rotation;
    if (current == 0) {
        return;
    }
    if (stage->step > 0 && stage->step_time >= 1.0f && stage->step_time < stage->step_duration - 1.0) {
        i32 total = g_unk009ad3c6;
        i32 previous = packet->previous_gold_bricks;
        last = total - previous - 1;
        if (stage->step_time < 2.0f) {
            alpha = NuSinApprox((i32)((stage->step_time - 1.0) * 16384.0));
        } else {
            f32 end = stage->step_duration - 2.0;
            if (stage->step_time < end) {
                alpha = 1.0f;
            } else {
                alpha = NuSinApprox((i32)((1.0 - (stage->step_time - end)) * 16384.0));
            }
        }
        if (stage->step_time < 2.0f) {
            gold_bricks = previous;
        } else if (stage->step_time < last * 2.5 + 2.0) {
            gold_bricks = (i32)((stage->step_time - 2.0) / 2.5 + (f32)(previous + 1));
        } else {
            gold_bricks = total;
        }
        f64 y = (0.3f - 1.3f) * alpha;
        sprintf(text, "%i/%i", gold_bricks, GOLDBRICKPOINTS);
        SmartTextEx(text, 0.0f, y + 1.3f, 1.0f, 1.5f, 1.5f, 1.5f, 0, 0xff, 0xff, 0xff, 1.7f, 1, NULL, 0, (i32)(alpha * 128.0));
        rotation = (u16)(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25 * 65536.0);
        DrawPanel3DObjectNoAlpha(0.0f, (-0.3f - -1.3f) * alpha + -1.3f, 1.0f, 1.0f, 1.0f, 1.0f, (u16)(NuSinApprox(rotation * 2) * 1820.0),
                                 rotation, 0, &WORLD->level_objects[256].special, 2);
        if (g_unk009ad3c6 > 60) {
            CoinTotal_Draw(*packet->score, (STATSPOSY - g_unk00918a64) * alpha + g_unk00918a64, CoinTotalScale, 1, 1.0f, 0xff, 0xbf, 0);
        }
    }
    if ((stage->step == 0 || stage->step_time < 1.0f) && packet->mission_state != 0 && g_unk009ad3c6 > packet->previous_gold_bricks) {
        iconalphaoverride = 0.0f;
    }
}

static f32 g_unk0090ff10 = 0.3f;
static f32 g_unk0090ff14 = 2.0f;
extern f32 g_unk00938cf0;
extern i16 g_unk009c52b8;
extern f32 g_unk00918a3c;
extern f32 g_unk00918a48;
extern f32 MissionDropInAlpha;

void FUN_00478440(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 title_alpha;
    f32 players_y;
    f32 total_y;
    f32 total_scale;
    f32 blend;
    i32 player;
    f32 alpha;
    char text[256];
    if (current != 0) {
        title_alpha = 1.0f;
        players_y = g_unk00918a64;
        total_y = players_y;
        total_scale = g_unk0090ff14;
        switch (stage->step) {
            case 0:
                title_alpha = 0.0f;
                break;
            case 1: {
                title_alpha = stage->step_time;
                f32 ratio = stage->step_time / stage->step_duration;
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(ratio * -32768.0)) + 1.0) * 0.5;
                StatusIconY = StatusIconsOnOff(NuFdiv(stage->step_time, stage->step_duration));
                total_y = (g_unk0090ff10 - g_unk00918a64) * blend + g_unk00918a64;
                players_y = (STATSPOSY - g_unk00918a64) * blend + g_unk00918a64;
                total_scale = g_unk0090ff14;
                break;
            }
            case 2:
                total_y = g_unk0090ff10;
                players_y = STATSPOSY;
                total_scale = g_unk0090ff14;
                break;
            case 3: {
                title_alpha = 1.0 - stage->step_time;
                f32 ratio = 1.0 - stage->step_time / stage->step_duration;
                blend = 1.0 - (NuSinApprox(0x4000 - (i32)(ratio * -32768.0)) + 1.0) * 0.5;
                total_y = (g_unk0090ff10 - STATSPOSY) * blend + STATSPOSY;
                players_y = (STATSPOSY - g_unk00918a64) * blend + g_unk00918a64;
                total_scale = (g_unk0090ff14 - CoinTotalScale) * blend + CoinTotalScale;
                break;
            }
        }
        if (stage->step > 0) {
            for (player = 0; player < 2; player++) {
                f32 coin_x;
                f32 text_x;
                u32 alignment;
                u32 coins;
                i32 object_index;
                if (packet->player_active[player] != 0) {
                    alpha = 1.0f;
                } else {
                    alpha = MissionDropInAlpha;
                }
                if (player == 0) {
                    coin_x = -PANEL_COINX;
                    alignment = 2;
                    text_x = -g_unk00918a3c;
                } else {
                    coin_x = PANEL_COINX;
                    alignment = 8;
                    text_x = g_unk00918a3c;
                }
                coins = packet->coins_remaining[player];
                object_index = coins >= 1000 ? 0xed : coins >= 100 ? 0xe5 : 0xdd;
                if (WORLD->level_objects[object_index].active != 0) {
                    DrawPanel3DObject(coin_x, players_y, 1.0f, PANEL_COINSCALE_END, PANEL_COINSCALE_END, PANEL_COINSCALE_END, 0, 0, 0,
                                      &WORLD->level_objects[object_index].special, 0, alpha);
                }
                Text_MakeScore(packet->coins_remaining[player], text);
                Text3DEx(text, text_x, players_y, 1.0f, g_unk00918a48, g_unk00918a48, g_unk00918a48, alignment, 0xff, 0xbf, 0,
                         (u8)(alpha * 128.0));
            }
            CoinTotal_Draw(*packet->score, total_y, total_scale, 1, 1.0f, 0xff, 0xbf, 0);
        }
        if (title_alpha < 0.0f) {
            title_alpha = 0.0f;
        } else if (title_alpha > 1.0f) {
            title_alpha = 1.0f;
        }
        Text_SelectFont((TextFontView *)WORLD);
        Text3DEx(TTab[g_unk009c52b8], 0.0f, g_unk00938cf0, 1.0f, g_unk0090ff18, g_unk0090ff18, g_unk0090ff18, 0, 0xff, 0xff, 0xff,
                 (u8)(title_alpha * 128.0));
        TextResetState_0059ef00((TextResetView *)WORLD);
    } else if (stage->shown != 0) {
        CoinTotal_Draw(*packet->score,
                       (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(getFinishedStatusAlpha(packet) * 16384.0)) + g_unk00918a64,
                       CoinTotalScale, 1, 1.0f, 0xff, 0xbf, 0);
    }
}

void FUN_00623690(STATUSPACKET_s *packet, i32 current, f32 alpha);
extern i16 g_unk009c526c;
extern i16 g_unk009c58ac;
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0, i32 back0, i32 alternate0, i32 selecting0, i32 active1,
                           i32 select1, f32 alpha1, i32 other1, i32 back1, i32 alternate1, i32 selecting1);

void FUN_00479560(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    if (current == 0) {
        return;
    }
    if (stage->step_time < 0.5f) {
        alpha = NuSinApprox((i32)((stage->step_time + stage->step_time) * 16384.0));
        if (stage->step == 1) {
            alpha = 1.0f - alpha;
        }
        FUN_00623690(packet, 0, alpha);
        g_unk00ad20f4 = 1;
    } else {
        FUN_00623690(packet, 1, 1.0f);
        DrawPlayerIconPrompts(packet->player_active[0], g_unk009c526c, 1.0f, -1, -1, -1, g_unk009c58ac, packet->player_active[1],
                              g_unk009c526c, 1.0f, -1, -1, -1, g_unk009c58ac);
    }
}

void FUN_00478200(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    i32 finished = 0;
    i32 i;
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = 1.0f;
            g_unk00ad20f4 = 1;
            break;
        case 1:
            stage->step_time = elapsed + stage->step_time;
            if (stage->step_time >= stage->step_duration) {
                stage->step = 2;
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                u32 remaining = packet->coins_remaining[i];
                if (remaining > 0) {
                    u32 limit = 100;
                    i32 rate = 35;
                    u32 amount;
                    while (packet->coins_remaining[i] >= limit) {
                        limit *= 10;
                        rate *= 10;
                    }
                    amount = (u32)((u32)rate * elapsed);
                    if (amount > remaining) {
                        amount = remaining;
                    } else if (amount < 1) {
                        amount = 1;
                    }
                    packet->coins_remaining[i] = remaining - amount;
                    IncreaseScore(packet->score, amount, 0);
                    if (packet->coins_remaining[i] == 0) {
                        finished++;
                    }
                } else {
                    finished++;
                }
            }
            PlaySfx("PickupCoin", 0);
            if (finished == 2) {
                stage->step = 3;
                stage->step_time = 0.0f;
                stage->step_duration = 1.0f;
                if (packet->coins_collected[0] + packet->coins_collected[1] == 0) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else {
                    PlaySfx("Shop_BuyCheat", 0);
                }
            }
            break;
        case 3:
            stage->step_time = elapsed + stage->step_time;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
            }
            break;
    }
}

extern "C" i32 status_prompt;
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;

// from lb1 batman/unk_004782f0.cpp
void FUN_004792c0(STATUS_STAGE_s *ctx, STATUSPACKET_s *packet, f32 elapsed) {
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
                        } else if (status_prompt < 1 && ((pad->left_pressed & GAMEPAD_DDOWN) || (pad->buttons_pressed & GAMEPAD_DDOWN))) {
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

void FUN_00478a70(i32 unused, STATUSPACKET_s *packet) {
    if (g_unk009ad3c6 <= 60) {
        NextStatusStage(packet);
    }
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

void FUN_004796e0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    if (stage->step != 0) {
        stage->step_time = elapsed + stage->step_time;
        if (stage->step_time >= stage->step_duration) {
            AddToCollection(StatusNewCharacterIds[stage->step - 1]);
            PlaySfx("LegoClicks", 0);
            stage->step_time = 0.0f;
            stage->step++;
            stage->step_duration = 3.0f;
            if (StatusNewCharacterIds[stage->step - 1] == -1) {
                NextStatusStage(packet);
            }
        }
    } else {
        stage->step_duration = 1.0f;
        stage->step_time = elapsed + stage->step_time;
        if (stage->step_time >= stage->step_duration) {
            stage->step = 1;
            if (StatusNewCharacterIds[0] == -1) {
                GameAudio_PlaySfx(0x3b, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                NextStatusStage(packet);
            } else {
                stage->step_time = 0.0f;
                stage->step_duration = 3.0f;
            }
        }
    }
}

static i32 g_unk009bc5d0;
static i32 g_unk009bc5d4;

struct Unk00479820Options {
    u8 pad00[0xb];
    u8 widescreen; // 0x0b
};

// from lb1 batman/unk_004782f0.cpp
void FUN_00479820(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
    COLLECTION_BUILD *collection = (packet->result_flags & STATUSPACKET_VEHICLE_AREA) != 0 ? &VehicleCollection : &CharacterCollection;
    if (!draw) {
        return;
    }
    if (stage->step != 0) {
        i32 id = StatusNewCharacterIds[stage->step - 1];
        if (id == -1) {
            return;
        }
        Collection_Draw(collection, 0.0f, StatusCollectionY, collection->scale, NULL, 1.0f, 0);
        f32 x = 0.0f;
        f32 y = g_unk0090fef4;
        f32 size = 0.4f;
        f32 alpha;
        f32 fade;
        f32 px;
        f32 py;
        f32 t;
        if (stage->step_time < 0.5f) {
            if (stage->step_time > 0.25f && g_unk009bc5d0 == 0) {
                PlaySfx("Char_Icon_App", 0);
                g_unk009bc5d0 = 1;
            }
            px = 0.0f;
            t = stage->step_time * 2.0f;
            alpha = t;
            fade = NuSinApprox((i32)(t * 16384.0));
        } else if (stage->step_time < 2.0f) {
            fade = 1.0f;
            alpha = 1.0f;
            g_unk009bc5d0 = 0;
            g_unk009bc5d4 = 0;
        } else {
            t = (f32)(stage->step_time - 2.0);
            alpha = 1.0f;
            fade = 1.0f - NuSinApprox((i32)(t * 16384.0));
            if (g_unk009bc5d4 == 0) {
                PlaySfx("Char_Icon_Slide", 0);
                g_unk009bc5d4 = 1;
            }
            t = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(t * -32768.0)) + 1.0f) * 0.5);
            if (InCollectList_Index(id, collection->list, collection->count) != -1) {
                Collection_GetPos((COLLECTION_s *)collection, id, &px, &py);
                f32 target = collection->scale * MissionPlayerIconSize;
                if (Game_OptionsSave != NULL && ((Unk00479820Options *)Game_OptionsSave)->widescreen != 0) {
                    target = (f32)(target * 0.875);
                }
                x = x + (px - x) * t;
                y = y + (py - y) * t;
                size = size + (target - size) * t;
            }
        }
        DrawCharIcon(id, x, y, 0.0f, size, 0xd1, alpha, alpha, 1, NULL);
        Text_SelectFont((TextFontView *)WORLD);
        SmartTextEx(TTab[((Unk4a6580Cdata *)CDataList)[id].f0], 0.0f, g_unk0090fef8, 1.0f, g_unk0090fefc, g_unk0090fefc, g_unk0090fefc, 0,
                    (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (i32)(fade * 128.0));
        TextResetState_0059ef00((TextResetView *)WORLD);
    } else {
        f32 start = -((1.0f - NuFabs(StatusCollectionY)) + 1.0f);
        Collection_Draw(collection, 0.0f,
                        (StatusCollectionY - start) * NuSinApprox((i32)(NuFdiv(stage->step_time, stage->step_duration) * 16384.0)) + start,
                        collection->scale, NULL, 1.0f, 0);
    }
}

COLLECTION_s *VehicleArea_GetCollection(AREADATA *area);
extern COLLECTION_s g_unk009c58b8;

extern f32 g_unk00965968;
#define FUN_0073c990(e) ((i32)(e))

struct Unk00640b80Collection;
extern i16 g_unk00ad1260[];
extern i32 g_unk009c6214;
void PlaySfx(char *name, nuvec_s *pos);
extern i32 g_unk009c6218;
struct CollectEntry_s;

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

struct StatusStageType {
    void *draw;     // 0x00
    void *update;   // 0x04
    void *skip;     // 0x08
    i32 type;       // 0x0c
    i16 object;     // 0x10
    i32 special[3]; // 0x14, an nuhspecial_s
};

void FUN_00477e70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void CollectCharactersOff_Draw(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void CollectCharactersOff_Update(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void CollectCharactersOff_Skip(struct STATUS_STAGE_s *, struct STATUSPACKET_s *);
void FUN_004757b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void FUN_00479820(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void FUN_00478ea0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void FUN_0047a160(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void FUN_00479ef0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);
void FUN_00479e90(struct STATUS_STAGE_s *, struct STATUSPACKET_s *);
void FUN_0047b270(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void BonusTime_Update(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void Unk_0047b140(void);
void ChallangeCash_Draw(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0047c6e0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void Unk_0047c6d0(void);
void FUN_0047b670(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0047b3c0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0047b3a0(i32, struct STATUSPACKET_s *);
void FUN_0047bd50(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0047baa0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0047ba80(i32, struct STATUSPACKET_s *);
void FUN_0047af50(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void FUN_0047adf0(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void Unk_0047ade0(void *, struct STATUSPACKET_s *);
void BonusWin_Draw(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, i32);
void BonusWin_Update(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void Unk_0047c150(void);
void FUN_0047cc10(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0047cc90(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);
void FUN_0047ce20(struct STATUS_STAGE_s *, struct STATUSPACKET_s *, f32);

StatusStageType g_unk0090ff50[34] = {
    {(void *)FUN_00477e70, (void *)FUN_00477d80, (void *)FUN_00477d70, 18, -1},
    {(void *)FUN_00479820, (void *)FUN_004796e0, (void *)CollectCharcters_Skip, 35, -1},
    {(void *)CollectCharactersOff_Draw, (void *)CollectCharactersOff_Update, (void *)CollectCharactersOff_Skip, 36, -1},
    {(void *)FUN_00478440, (void *)FUN_00478200, (void *)Coins_LSW_Skip, 3, -1},
    {(void *)FUN_004757b0, (void *)FUN_004753c0, (void *)FUN_00475360, 1, -1},
    {(void *)FUN_004757b0, (void *)FUN_004753c0, (void *)FUN_00475360, 2, -1},
    {(void *)FUN_00476990, (void *)FUN_00476510, (void *)FUN_00476490, 4, -1},
    {(void *)FUN_004776d0, (void *)FUN_004775a0, (void *)FUN_00477570, 17, -1},
    {(void *)FUN_00478ea0, (void *)FUN_00478a90, (void *)FUN_00478a70, 19, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 13, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 8, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 28, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 29, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 30, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 31, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 32, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 33, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 34, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 14, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 23, -1},
    {(void *)FUN_0047b270, (void *)BonusTime_Update, (void *)Unk_0047b140, 24, -1},
    {(void *)ChallangeCash_Draw, (void *)FUN_0047c6e0, (void *)Unk_0047c6d0, 25, -1},
    {(void *)FUN_0047a160, (void *)FUN_00479ef0, (void *)FUN_00479e90, 26, -1},
    {(void *)FUN_0047b270, (void *)BonusTime_Update, (void *)Unk_0047b140, 27, -1},
    {(void *)FUN_0047b670, (void *)FUN_0047b3c0, (void *)FUN_0047b3a0, 15, -1},
    {(void *)FUN_0047bd50, (void *)FUN_0047baa0, (void *)FUN_0047ba80, 16, -1},
    {(void *)FUN_0047af50, (void *)FUN_0047adf0, (void *)Unk_0047ade0, 22, -1},
    {(void *)BonusWin_Draw, (void *)BonusWin_Update, (void *)Unk_0047c150, 20, -1},
    {(void *)FUN_0047b270, (void *)BonusTime_Update, (void *)Unk_0047b140, 21, -1},
    {(void *)FUN_00479560, (void *)FUN_004792c0, NULL, 9, -1},
    {NULL, (void *)FUN_0047cc10, NULL, 10, -1},
    {NULL, (void *)FUN_0047cc90, NULL, 11, -1},
    {NULL, (void *)FUN_0047ce20, NULL, 12, -1},
    {NULL, NULL, NULL, -1, -1}};
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);

extern i32 g_unk00966b58;
extern i32 g_unk00966b5c;
extern i32 g_unk00ad1a08;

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

void FUN_006248a0(struct AREADATA_s *area);

void FUN_00479e80(struct AREADATA_s *area) {
    FUN_006248a0(area);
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

void FUN_00479ef0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous;
    f32 end;
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = 4.0f;
            break;
        case 1:
            SetDrawGoldBrick(packet, packet->current_gold_brick);
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                if (stage->type == 0x1a && packet->mission_state == 2) {
                    *packet->score = packet->reward_score;
                }
                if (stage->type == 0x17 && packet->challenge_state == 2) {
                    *packet->score = packet->reward_score;
                }
                NextStatusStage(packet);
            } else if (previous < 0.5f && stage->step_time >= 0.5f) {
                if (stage->type == 0x17 && packet->challenge_state == 3) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else if (stage->type == 0x1a && packet->mission_state == 3) {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (stage->type == 0x1a && packet->mission_state == 2) {
                end = stage->step_duration - 0.75;
                if (previous < end && stage->step_time >= end) {
                    CoinTotalScale = 1.5f;
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("Shop_BuyCheat", 0);
                } else if (stage->step_time >= 0.75f && stage->step_time < end) {
                    PlaySfx("PickupCoin", 0);
                }
            } else if (stage->type == 0x17 && packet->challenge_state == 2) {
                end = stage->step_duration - 0.75;
                if (previous < end && stage->step_time >= end) {
                    CoinTotalScale = 1.5f;
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("Shop_BuyCheat", 0);
                } else if (stage->step_time >= 0.75f && stage->step_time < end) {
                    PlaySfx("PickupCoin", 0);
                }
            }
            break;
    }
}

extern AREADATA_s *g_unk009c3cd4;
extern i16 g_unk009c5120;
extern i16 g_unk009c5110;
extern i16 g_unk009c5a84;
extern i16 g_unk009c5a88;
extern i16 g_unk009c50ec;
extern i16 g_unk009c50cc;
extern i16 g_unk009c59b4;
extern i16 g_unk009c50b8;
extern i16 g_unk009c52c4;
extern f32 iconalphaoverride;

struct EDATA_s { // size 0x1c
    i16 name_id; // 0x00
    i16 text_id; // 0x02
    u8 pad04[0x1c - 4];
};

extern EDATA_s *EDataList;
extern "C" area_data_s *BONUS_GUNSHIP_ADATA;

void FUN_0047a160(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
    char text[0x100];
    f32 alpha;
    f32 value;
    if (draw != 0) {
        if (stage->step > 0) {
            if (stage->step_time < 0.5f) {
                alpha = stage->step_time * 2.0;
            } else if (stage->step_time < 3.5) {
                alpha = 1.0f;
            } else {
                alpha = 1.0 - (stage->step_time - 3.5) * 2.0;
            }
            if (alpha > 0.0f) {
                Text_SelectFont((TextFontView *)WORLD);
                i32 opacity = (i32)(alpha * 128.0);
                if (stage->type == 0xe) {
                    sprintf(text, "%s", TTab[EDataList[packet->chapter].text_id]);
                    value = g_unk0090fee8 * 0.75;
                    SmartTextEx(text, 0.0f, g_unk0090fee4, 1.0f, value, value, value, 0, (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue,
                                1.7f, 1, NULL, 0, opacity);
                    SmartTextEx(TTab[g_unk009c5120], 0.0f, g_unk0090feec, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0,
                                (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                } else if (stage->type == 0xd) {
                    if ((g_unk009c3cd4 != NULL && packet->area == (area_data_s *)g_unk009c3cd4) ||
                        (BONUS_GUNSHIP_ADATA != NULL && packet->area == BONUS_GUNSHIP_ADATA)) {
                        SmartTextEx(TTab[dat_00880728], 0.0f, (g_unk0090feec + g_unk0090fee4) * 0.5, 1.0f, g_unk0090fee8, g_unk0090fee8,
                                    g_unk0090fee8, 0, (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                    } else {
                        SmartTextEx(TTab[dat_00880728], 0.0f, g_unk0090fee4, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0,
                                    (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                        SmartTextEx(TTab[g_unk009c5110], 0.0f, g_unk0090feec, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0,
                                    (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                    }
                } else if (stage->type == 8) {
                    SmartTextEx(TTab[g_unk009c5a84], 0.0f, g_unk0090fee4, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0,
                                (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                    SmartTextEx(TTab[g_unk009c5a88], 0.0f, g_unk0090feec, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0,
                                (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                } else if (stage->type == 0x1c) {
                    SmartTextEx(TTab[g_unk009c50ec], 0.0f, 0.0f, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0, (u8)StatusRed,
                                (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                } else if (stage->type == 0x17) {
                    i32 id;
                    i32 red;
                    i32 green;
                    i32 blue;
                    if (packet->challenge_state == 2) {
                        id = dat_008806e8;
                        red = green = blue = 0xff;
                    } else {
                        red = StatusRed;
                        green = StatusGreen;
                        blue = StatusBlue;
                        if (packet->challenge_state == 3) {
                            id = g_unk009c50cc;
                        } else {
                            id = g_unk009c59b4;
                        }
                    }
                    SmartTextEx(TTab[id], 0.0f, 0.0f, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0, red, green, blue, 1.7f, 1, NULL,
                                0, opacity);
                } else if (stage->type == 0x1a) {
                    i32 id;
                    i32 red;
                    i32 green;
                    i32 blue;
                    if (packet->mission_state == 2) {
                        id = g_unk009c50b8;
                        red = green = blue = 0xff;
                    } else {
                        red = StatusRed;
                        green = StatusGreen;
                        blue = StatusBlue;
                        id = g_unk009c50cc;
                    }
                    SmartTextEx(TTab[id], 0.0f, 0.0f, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0, red, green, blue, 1.7f, 1, NULL,
                                0, opacity);
                } else {
                    char *message;
                    if (stage->type == 0x1d) {
                        message = TTab[EDataList[0].text_id];
                    } else if (stage->type == 0x1e) {
                        message = TTab[EDataList[1].text_id];
                    } else {
                        message = TTab[EDataList[2].text_id];
                    }
                    SmartTextEx(message, 0.0f, g_unk0090fee4, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0, (u8)StatusRed,
                                (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                    SmartTextEx(TTab[g_unk009c52c4], 0.0f, g_unk0090feec, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0,
                                (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, opacity);
                }
                TextResetState_0059ef00((TextResetView *)WORLD);
            }
        }
        if (stage->type == 0x17 || stage->type == 0x1a) {
            if (stage->step == 0) {
                iconalphaoverride = 0.0f;
            } else {
                value = stage->step_duration - 0.5;
                if (stage->step_time < value) {
                    iconalphaoverride = 0.0f;
                } else {
                    iconalphaoverride = (stage->step_time - value) * 2.0;
                }
            }
            if (stage->type == 0x1a && packet->mission_state == 2) {
                if (g_unk009ad3c6 > packet->previous_gold_bricks) {
                    iconalphaoverride = 0.0f;
                }
            } else if (stage->type != 0x17 || packet->challenge_state != 2) {
                return;
            }
            f32 shown;
            f32 progress;
            if (stage->step_time < 0.75f) {
                shown = stage->step_time / 0.699999988079071;
                progress = 0.0f;
            } else {
                value = stage->step_duration - 0.75;
                if (stage->step_time < value) {
                    shown = 1.0f;
                    progress = (stage->step_time - 0.75) / (value - 0.75);
                } else {
                    shown = 1.0 - (stage->step_time - value) / 0.75;
                    progress = 1.0f;
                }
            }
            value = shown;
            if (stage->step_time >= 0.75f) {
                value = 1.0f;
            }
            u32 score = packet->original_score;
            IncreaseScore(&score, (i32)((packet->reward_score - packet->original_score) * progress), 0);
            CoinTotal_Draw(score, (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(value * 16384.0)) + g_unk00918a64, CoinTotalScale, 1,
                           1.0f, 0xff, 0xbf, 0);
            if (stage->type == 0x1a) {
                value = *(u16 *)((char *)packet->mission + 0x10) - packet->elapsed_time;
                if (value < 0.0f) {
                    value = 0.0f;
                }
                Text_MakeTime(value * (1.0f - progress), 0, 1, 1, text);
                Text3D(text, 0.0f, -((STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(shown * 16384.0)) + g_unk00918a64), 1.0f, 0.6f, 0.6f,
                       0.6f, 0, 0xff, 0xbf, 0);
            }
            if (stage->type == 0x17) {
                value = *(u16 *)((char *)packet->area + 0x88) - packet->elapsed_time;
                if (value < 0.0f) {
                    value = 0.0f;
                }
                Text_MakeTime(value * (1.0f - progress), 0, 1, 1, text);
                Text3D(text, 0.0f, -((STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(shown * 16384.0)) + g_unk00918a64), 1.0f, 0.6f, 0.6f,
                       0.6f, 0, 0xff, 0xbf, 0);
            }
        }
    } else if (stage->shown != 0) {
        alpha = getFinishedStatusAlpha(packet);
        if ((stage->type == 0x1a && packet->mission_state == 2) || (stage->type == 0x17 && packet->challenge_state == 2)) {
            CoinTotal_Draw(*packet->score, STATSPOSY, CoinTotalScale, 1, alpha, 0xff, 0xbf, 0);
        }
    }
}

// from lb1 legogame/unk_004782f0.cpp
void Unk_0047ade0(void *stage, STATUSPACKET_s *packet) {
    NextStatusStage((STATUSPACKET_s *)((struct StatusPacket64 *)packet));
}

extern f32 iconalphaoverride;

void FUN_0047af50(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    f32 end;
    if (current == 0) {
        return;
    }
    if (stage->step > 0 && packet->newly_completed != 0) {
        if (stage->step_time < 0.5f) {
            alpha = stage->step_time * 2.0;
        } else if (stage->step_time < 3.5) {
            alpha = 1.0f;
        } else {
            alpha = 1.0 - (stage->step_time - 3.5) * 2.0;
        }
        if (alpha > 0.0f) {
            Text_SelectFont((TextFontView *)WORLD);
            SmartTextEx(TTab[dat_00880728], 0.0f, 0.0f, 1.0f, g_unk0090fee8, g_unk0090fee8, g_unk0090fee8, 0, (u8)StatusRed,
                        (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (i32)(alpha * 128.0));
            TextResetState_0059ef00((TextResetView *)WORLD);
        }
    }
    if (stage->step == 0) {
        iconalphaoverride = 0.0f;
    } else if (packet->newly_completed == 0) {
        iconalphaoverride = stage->step_time / stage->step_duration;
    } else {
        end = stage->step_duration - 0.5;
        if (stage->step_time < end) {
            iconalphaoverride = 0.0f;
        } else {
            iconalphaoverride = (stage->step_time - end) * 2.0;
        }
    }
}

// from lb1 batman/unk_004782f0.cpp
void FUN_0047adf0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = packet->newly_completed != 0 ? 4.0f : 0.5f;
            g_unk00ad20f4 = 1;
            break;
        case 1: {
            SetDrawGoldBrick(packet, packet->current_gold_brick);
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

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);
extern i16 g_unk009c50f8;
extern i16 g_unk009c5118;
extern "C" void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

void FUN_0047b670(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    char text[256];
    char total[256];
    f32 alpha;
    f32 total_ratio;
    f32 ratio;
    f32 time;
    i32 opacity;
    i32 red;
    i32 green;
    char *title;
    if (current == 0 || stage->step <= 0) {
        return;
    }
    if (stage->step_time < 0.5f) {
        alpha = stage->step_time * 2.0;
        total_ratio = alpha;
    } else {
        total_ratio = 1.0f;
        if (stage->step_time < 4.5f) {
            alpha = 1.0f;
        } else {
            alpha = 1.0 - (stage->step_time - 4.5) * 2.0;
        }
    }
    opacity = (i32)(alpha * 128.0);
    CoinTotal_Draw(*packet->score, (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(total_ratio * 16384.0)) + g_unk00918a64, CoinTotalScale,
                   1, 1.0f, 0xff, 0xbf, 0);
    if (packet->new_best_time != 0.0f) {
        title = TTab[g_unk009c50f8];
        red = 0;
        green = 0xff;
    } else {
        title = TTab[g_unk009c5118];
        red = 0xff;
        green = 0;
    }
    Text_SelectFont((TextFontView *)WORLD);
    SmartTextEx(title, 0.0f, 0.2f, 1.0f, 0.7f, 0.7f, 0.7f, 0, (u8)red, (u8)green, 0, 1.7f, 1, NULL, 0, opacity);
    TextResetState_0059ef00((TextResetView *)WORLD);
    if (packet->new_best_time != 0.0f) {
        if (stage->step_time < 0.5f) {
            ratio = 0.0f;
        } else if (stage->step_time < 4.0f) {
            ratio = (stage->step_time - 0.5) / 3.5;
        } else {
            ratio = 1.0f;
        }
        time = (packet->new_best_time - packet->previous_best_time) * ratio + packet->previous_best_time;
    } else {
        time = packet->superstory_time;
    }
    Text_MakeTime(time, 1, 1, 1, text);
    Text3DEx(text, 0.0f, 0.0f, 1.0f, 0.7f, 0.7f, 0.7f, 0, 0xff, 0xff, 0xff, (u8)opacity);
    Text_MakeTime(packet->previous_best_time, 1, 1, 1, text);
    NuStrCpy(total, "(");
    NuStrCat(total, text);
    NuStrCat(total, ")");
    Text3DEx(total, 0.0f, -0.2f, 1.0f, 0.7f, 0.7f, 0.7f, 0, 0xff, 0xff, 0xff, (u8)(opacity / 2));
}

void FUN_0047baa0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous;
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = 5.0f;
            packet->original_score = *packet->score;
            break;
        case 1:
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                *packet->score = packet->final_reward_score;
                NextStatusStage(packet);
            } else if (previous < 0.5f && stage->step_time >= 0.5f) {
                if (packet->new_best_score != 0) {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            if (packet->final_reward_score != packet->original_score) {
                if (previous < 4.0f && stage->step_time >= 4.0f) {
                    CoinTotalScale = 1.5f;
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("Shop_BuyCheat", 0);
                }
                if (stage->step_time >= 4.0f) {
                    *packet->score = packet->final_reward_score;
                } else if (stage->step_time >= 0.5f && stage->step_time < 4.0f) {
                    u32 original = packet->original_score;
                    i32 amount;
                    f32 ratio = (stage->step_time - 0.5) / 3.5;
                    amount = (i32)((f32)(1.0 - NuSinApprox(0x4000 - (i32)(ratio * -16384.0))) * (packet->final_reward_score - original));
                    *packet->score = original;
                    IncreaseScore(packet->score, amount, 0);
                    if ((i32)(previous / 0.2f) != (i32)(stage->step_time / 0.2f)) {
                        PlaySfx("PickupCoin", 0);
                    }
                }
            }
            break;
    }
}

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);
extern i16 g_unk009c50fc;
extern i16 g_unk009c511c;

void FUN_0047bd50(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    char text[256];
    char total[256];
    f32 alpha;
    f32 total_ratio;
    f32 ratio;
    i32 opacity;
    u8 red;
    u8 green;
    char *title;
    if (current == 0) {
        return;
    }
    if (stage->step > 0) {
        if (stage->step_time < 0.5f) {
            alpha = stage->step_time * 2.0;
            total_ratio = 1.0f;
        } else if (stage->step_time < 4.5f) {
            total_ratio = 1.0f;
            alpha = 1.0f;
        } else {
            total_ratio = 1.0 - (stage->step_time - 4.5) * 2.0;
            alpha = total_ratio;
        }
        opacity = (i32)(alpha * 128.0);
        if (packet->new_best_score != 0) {
            title = TTab[g_unk009c50fc];
            red = 0;
            green = 0xff;
        } else {
            title = TTab[g_unk009c511c];
            red = 0xff;
            green = 0;
        }
        Text_SelectFont((TextFontView *)WORLD);
        SmartTextEx(title, 0.0f, 0.2f, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, 0, 1.7f, 1, NULL, 0, opacity);
        TextResetState_0059ef00((TextResetView *)WORLD);
        if (stage->step_time < 0.5f) {
            ratio = 0.0f;
        } else if (stage->step_time < 4.0f) {
            ratio = (stage->step_time - 0.5) / 3.5;
        } else {
            ratio = 1.0f;
        }
        Text_MakeScore((u32)(packet->superstory_score * ratio), text);
        Text3DEx(text, 0.0f, 0.0f, 1.0f, 0.7f, 0.7f, 0.7f, 0, 0xff, 0xff, 0xff, (u8)opacity);
        Text_MakeScore(packet->previous_best_score, text);
        NuStrCpy(total, "(");
        NuStrCat(total, text);
        NuStrCat(total, ")");
        Text3DEx(total, 0.0f, -0.2f, 1.0f, 0.7f, 0.7f, 0.7f, 0, 0xff, 0xff, 0xff, (u8)(opacity / 2));
    } else {
        total_ratio = 1.0f;
    }
    CoinTotal_Draw(*packet->score, (STATSPOSY - g_unk00918a64) * NuSinApprox((i32)(total_ratio * 16384.0)) + g_unk00918a64, CoinTotalScale,
                   1, 1.0f, 0xff, 0xbf, 0);
}

void FUN_0047b3c0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous;
    f32 ratio;
    switch (stage->step) {
        case 0:
            stage->step_time = 0.0f;
            stage->step = 1;
            stage->step_duration = 5.0f;
            packet->original_score = *packet->score;
            break;
        case 1:
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                *packet->score = packet->time_reward_score;
                NextStatusStage(packet);
            } else if (previous < 0.5f && stage->step_time >= 0.5f) {
                if (packet->new_best_time != 0.0f) {
                    GameAudio_PlaySfx(0x34, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x3b, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            if (packet->new_best_time != 0.0f) {
                if (previous < 4.0f && stage->step_time >= 4.0f) {
                    CoinTotalScale = 1.5f;
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("Shop_BuyCheat", 0);
                }
                if (stage->step_time >= 4.5f) {
                    *packet->score = packet->time_reward_score;
                } else if (stage->step_time >= 0.5f && stage->step_time < 4.0f) {
                    u32 original = packet->original_score;
                    i32 amount;
                    ratio = (stage->step_time - 0.5) / 3.5;
                    amount = (i32)(NuSinApprox((i32)(ratio * 16384.0)) * (packet->time_reward_score - original));
                    *packet->score = original;
                    IncreaseScore(packet->score, amount, 0);
                    if ((i32)(previous / 0.2f) != (i32)(stage->step_time / 0.2f)) {
                        PlaySfx("PickupCoin", 0);
                    }
                }
            }
            break;
    }
}

void FUN_00623c00(STATUSPACKET_s *packet, f32 position, i32 alpha);

// from lb1 batman/unk_004782f0.cpp
void FUN_0047b270(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    if (current != 0) {
        if (stage->step > 0) {
            f32 time = 0.0f;
            if (stage->step_time < 0.5f) {
                alpha = (f64)stage->step_time + (f64)stage->step_time;
            } else {
                alpha = 1.0f;
                if (stage->step_time < 3.0f) {
                    time = 0.0f;
                } else {
                    time = (f64)stage->step_time - 3.0;
                }
            }
            { FUN_00623c00(packet, 1.0 - ((f64)NuSinApprox(0x4000 - (i32)((f64)time * -32768.0)) + 1.0) * 0.5, (i32)((f64)alpha * 128.0)); }
        }
    } else if (stage->shown != 0) {
        i32 opacity = (i32)((f64)getFinishedStatusAlpha(packet) * 128.0);
        FUN_00623c00(packet, 1.0f, opacity);
    }
}

void FUN_0047ba80(i32 unused, STATUSPACKET_s *packet) {
    *packet->score = packet->final_reward_score;
    NextStatusStage(packet);
}

void FUN_0047b3a0(i32 unused, STATUSPACKET_s *packet) {
    *packet->score = packet->time_reward_score;
    NextStatusStage(packet);
}

void FUN_0064fa60(StatusPacket64 *packet, f32 position, i32 alpha);

void Unk_0047c150(void) {
}

void FUN_004df250(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);
struct TextResetView;
void TextResetState_00594b60(TextResetView *view);
extern i32 g_unk00aab250[];
extern f32 STATSPOSY;
extern i16 g_unk009c5140;
extern STATUSPACKET_s g_unk00ad23f8;

// from lb1 batman/unk_004782f0.cpp
void BonusWin_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    if (current != 0) {
        if (stage->step == 0) {
            iconalphaoverride = 0.0f;
            return;
        }
        if (stage->step_time >= 0.5f) {
            iconalphaoverride = 1.0f;
        } else {
            iconalphaoverride = (f64)stage->step_time + (f64)stage->step_time;
        }
        if (stage->step_time < 2.0f && (f64)NuFmod(stage->step_time, 0.2f) >= (f64)0.1f) {
            i32 second;
            f32 winner_x;
            Text_SelectFont((TextFontView *)WORLD);
            second = (packet->flags_word >> 5) & 1;
            winner_x = second == 0 ? -0.675f : 0.675f;
            SmartTextEx(TTab[g_unk009c5140], winner_x, STATSPOSY, 1.0f, 0.7f, 0.7f, 0.7f, second != 0 ? 8 : 2, 0, 255, 0, 0.35f, 1, 0, 0,
                        (i32)((f64)iconalphaoverride * 128.0));
            TextResetState_00594b60((TextResetView *)WORLD);
        }
        FUN_004df250(STATSPOSY, g_unk00ad23f8.player_active[0], g_unk00ad23f8.player_active[1], iconalphaoverride, g_unk00aab250);
    } else if (stage->shown != 0) {
        if (packet->stage->type != 0x19) {
            FUN_004df250(STATSPOSY, g_unk00ad23f8.player_active[0], g_unk00ad23f8.player_active[1], getFinishedStatusAlpha(packet),
                         g_unk00aab250);
        }
    }
}

struct GAMEMESSAGE_s;

struct ADDGAMEMSG_s {
    char *text;                         // 0x00
    nuvec_s *position;                  // 0x04
    nuvec_s *target_position;           // 0x08
    f32 scale;                          // 0x0c
    f32 target_scale;                   // 0x10
    u8 red;                             // 0x14
    u8 green;                           // 0x15
    u8 blue;                            // 0x16
    u8 alpha;                           // 0x17
    u32 flags;                          // 0x18
    f32 duration;                       // 0x1c
    f32 delay;                          // 0x20
    u16 field_0x24;                     // 0x24
    i16 icon;                           // 0x26
    nuhspecial_s *special;              // 0x28
    u32 score;                          // 0x2c
    f32 c4;                             // 0x30
    f32 c8;                             // 0x34
    void (*delay_fn)(GAMEMESSAGE_s *);  // 0x38
    void (*tick_fn)(GAMEMESSAGE_s *);   // 0x3c
    void (*update_fn)(GAMEMESSAGE_s *); // 0x40
    void *draw_fn;                      // 0x44
    void (*end_fn)(GAMEMESSAGE_s *);    // 0x48
    i8 player;                          // 0x4c
    u8 allow_temp;                      // 0x4d
    u8 b4e;                             // 0x4e
    u8 b4f;                             // 0x4f
};
typedef struct ADDGAMEMSG_s ADDGAMEMSG;
extern i32 g_unk00aab250[];
extern i32 g_unk00ad20f4;
extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// from lb1 batman/unk_004782f0.cpp
void BonusWin_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 4.0f;
            g_unk00ad20f4 = 1;
            break;
        case 1: {
            f32 previous = stage->step_time;
            f32 accumulated = stage->step_time + elapsed;
            stage->step_time = accumulated;
            if (stage->step_duration <= accumulated) {
                NextStatusStage(packet);
            } else if (previous < 2.0f && accumulated >= 2.0f) {
                ADDGAMEMSG message = (*(struct ADDGAMEMSG_s *)&AddGameMsg_Default);
                char text[256];
                nuvec_s position;
                GameAudio_PlaySfx(0x35, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                g_unk00aab250[(packet->flags_word >> 5) & 1]++;
                sprintf(text, "%i", g_unk00aab250[(packet->flags_word >> 5) & 1]);
                if ((packet->flags_word & 0x20) == 0) {
                    position.x = -0.015f;
                    message.b4f = 8;
                } else {
                    position.x = 0.015f;
                    message.b4f = 2;
                }
                position.y = STATSPOSY;
                position.z = 1.0f;
                message.text = text;
                message.position = &position;
                message.target_position = &position;
                message.scale = 0.7f;
                message.target_scale = 2.1f;
                message.flags = 0x4028;
                message.duration = 1.0f;
                AddGameMsg(&message);
            } else if (accumulated < 2.0f && (f64)NuFmod(previous, 0.2f) < (f64)0.1f && (f64)NuFmod(stage->step_time, 0.2f) >= (f64)0.1f) {
                PlaySfx("PickupHeart", 0);
            }
            break;
        }
    }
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

extern "C" i32 qrand(void);
struct game_message_s;
extern "C" void EndScoreMessage(struct game_message_s *message);
extern "C" void GameMsg_DrawAdjustNewPos_CoinToTotal(struct game_message_s *message);
extern "C" i32 AddGameDebris(APIDEBRISSYS *debris, i32 type, NUVEC *position);

struct Unk00910db0 {
    i16 model_id; // 0x00
    u16 score;    // 0x02
};

extern Unk00910db0 g_unk00910db0;
extern f32 g_unk009c472c[2];
extern "C" f32 COINMSGTIME;

void FUN_0047c6e0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 delay = 0.0f;
    nuvec_s target;
    f32 previous;
    i32 i;
    target.x = 0.0f;
    target.y = STATSPOSY;
    target.z = 1.0f;
    switch (stage->step) {
        case 0:
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 4.0f;
            break;
        case 1:
            previous = stage->step_time;
            stage->step_time += elapsed;
            if (stage->step_time >= 1.5f && FindGameMsgs(1, 0, -1, (GAMEMESSAGE_s *)NULL, (GAMEMESSAGE_s **)NULL) == 0) {
                stage->step_time = 0.0f;
                stage->step = 2;
                stage->step_duration = 1.0f;
            } else if (previous < 1.0f && stage->step_time >= 1.0f) {
                for (i = 0; i < 50; i++) {
                    nuvec_s position;
                    ADD_GAME_MESSAGE message;
                    position.x = 0.0f;
                    position.y = qrand() * 1.525902189314365e-05f * 0.1f;
                    position.z = 1.0f;
                    NuVecRotateZ(&position, &position, qrand());
                    message = AddGameMsg_Default;
                    message.target_scale = 0.75f;
                    message.position = &position;
                    message.player_index = (i8)(qrand() / 32768);
                    target.x = g_unk009c472c[message.player_index];
                    message.icon = g_unk00910db0.model_id;
                    message.target_scale = COINTOTAL_COINSIZE;
                    message.target_position = &target;
                    message.special = &WORLD->level_objects[message.icon];
                    message.duration = COINMSGTIME;
                    message.delay = delay;
                    message.flags = 0x112d;
                    message.target_is_coin_total = 1;
                    message.score = g_unk00910db0.score;
                    message.end_fn = EndScoreMessage;
                    message.update_fn = GameMsg_DrawAdjustNewPos_CoinToTotal;
                    AddGameMsg((ADDGAMEMSG *)&message);
                    if (delay == 0.0f) {
                        NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 1);
                        AddGameDebris(WORLD->game_debris_sys, 0x38, &position);
                    }
                    delay += 0.1f;
                }
            }
            break;
        case 2:
            stage->step_time += elapsed;
            if (stage->step_time > stage->step_duration) {
                PlaySfx("Shop_BuyCheat", 0);
                NextStatusStage(packet);
            }
            break;
    }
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

extern f32 g_unk00ad37ac;
extern f32 g_unk00ad37a8;

void FUN_0047ce20(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case 0:
            g_unk00ad37ac = 0.0f;
            g_unk00ad37a8 = 1.0f;
            stage->step = 1;
            stage->step_time = 0.0f;
            stage->step_duration = 0.4f;
            break;
        case 1:
            stage->step_time += elapsed;
            if (stage->step_time >= stage->step_duration) {
                FinishStatusPacket(packet->prompt_choice);
            }
            StatusIconY = -StatusIconsOnOff(NuFdiv(stage->step_time, stage->step_duration));
            break;
    }
}

struct Unk0064cdd0Entry;
void FUN_00624840(Unk0064cdd0Entry *entry, i32 count, u32 *src);
i32 FUN_006235b0(u8 *p);
void FUN_00475250(STATUSPACKET_s *packet);
extern u8 g_unk009bc5dc[];

void FUN_0047cf30(void) {
    u32 buf[11];
    memset(buf, 0, sizeof(buf));
    *(f32 *)&buf[7] = 0.0f;
    buf[0] = (u32)g_unk009bc5dc;
    buf[1] = (u32)Unk_00475230;
    buf[3] = (u32)oaInitMessage;
    buf[2] = (u32)Unk_00475240;
    buf[4] = (u32)FUN_00475250;
    buf[5] = (u32)FUN_00479e80;
    buf[6] = (u32)FUN_006235b0;
    FUN_00624840((Unk0064cdd0Entry *)g_unk0090ff50, 0, buf);
}

static f32 NuCosApprox_00475190(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_00475190(i32 angle) {
    return NuCosApprox_00475190(angle);
}
