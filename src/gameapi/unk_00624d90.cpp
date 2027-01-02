// gameapi/unk_00624d90.cpp: ported from lb1.
// gameapi/unk_lb1x00651200.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00938e88 = 0;
extern "C" f32 CreditsAlpha;
extern "C" i32 CreditsFlag;
static f32 Credits_Duration = 120.0f;
static i32 CreditsThreeColumns = 1;

struct CreditsType { // size 0x18
    const char *name;
    f32 scale;            // 0x04
    f32 width;            // 0x08
    u8 default_colour[4]; // 0x0c
    u8 colour[4];         // 0x10
    u8 pad14[3];
    u8 type; // 0x17
};

static CreditsType CreditsTypes[6] = {
    {"heading", 0.4f, 1.65f, {255, 255, 255, 128}}, {"company", 0.6f, 1.65f, {255, 255, 255, 128}},
    {"title", 0.45f, 0.825f, {255, 255, 255, 128}}, {"name", 0.45f, 0.825f, {255, 255, 255, 128}},
    {"credit", 0.45f, 1.65f, {255, 255, 255, 128}}, {"thanks", 0.3f, 0.5f, {255, 255, 255, 128}},
};

CreditsType *CreditsFindType(const char *name) {
    for (i32 i = 0; i < 6; i++) {
        if (NuStrICmp(CreditsTypes[i].name, name) == 0) {
            return &CreditsTypes[i];
        }
    }
    return NULL;
}

extern f32 CreditsTime;
extern f32 CreditsFinishedTime;
extern "C" void *LastLData;
extern void *STATUS_LDATA;

extern "C" void BackDrop_ResetColours(void);

struct CreditsEntry {
    char *name;
    f32 x, y, z;
    u8 b10, b11, b12, b13, b14;
    signed char type; // 0x15
    u16 flags;
};

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" NUFPAR *NuFParCreate(char *filename);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

extern "C" void NuFParDestroy(NUFPAR *parser);

static void FUN_00624de0(NUFPAR *parser, u8 *out, i32 value) {
    if (NuFParGetWord(parser) != 0) {
        f32 scale = NuAToF(parser->word_buf);
        if (scale > 1.0f) {
            scale = 1.0f;
        } else if (scale < 0.0f) {
            scale = 0.0f;
        }
        if (value > 0xff) {
            value = 0xff;
        } else if (value < 0) {
            value = 0;
        }
        *out = (u8)(i32)((f32)value * scale);
    }
}

static char *CreditsCopyString(char *text, variptr_u *buf, variptr_u *buf_end) {
    char *copy = NULL;
    i32 length = NuStrLen(text);
    if (length != 0) {
        copy = (char *)GameBufferAlloc(buf, buf_end, length + 1);
        NuStrCpy(copy, text);
    }
    return copy;
}

// Keeps CreditsCopyString alive and static until its callers are in this file.
void Unk_InlineUser_00624e90(char **text, variptr_u *buf, variptr_u *buf_end) {
    text[0] = CreditsCopyString(text[0], buf, buf_end);
    text[1] = CreditsCopyString(text[1], buf, buf_end);
}

static void FUN_00624ed0(CreditsEntry *e, const char *name, f32 x, f32 y, f32 z, u8 b0, u8 b1, u8 b2, u8 b3, u8 b4, variptr_u *buf,
                         variptr_u *buf_end) {
    char *s = NULL;
    i32 len = NuStrLen(name);
    if (len != 0) {
        s = (char *)GameBufferAlloc(buf, buf_end, len + 1);
        NuStrCpy(s, name);
    }
    e->x = x;
    e->y = y;
    e->z = z;
    e->flags &= ~1;
    e->name = s;
    e->b10 = b0;
    e->b11 = b1;
    e->b12 = b2;
    e->b13 = b3;
    e->b14 = b4;
}
struct WORLDINFO_s;

extern "C" char *Text_GetLanguagePath(i32 language);

void Unk_lb1x006511f0(char *line);
extern "C" i32 Text_Language;       // language
extern CreditsEntry *g_unk00ad2598; // CreditList
extern i32 g_unklb1x00ad1a5c;       // CreditCount
extern f32 CreditsSize;

static f32 CreditsFabs(f32 f) {
    f32 rv;
    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// 0: not a condition, 1: the condition holds, 2: it does not.
static __forceinline i32 CreditsCheckCondition(NUFPAR *parser) {
    if (NuStrICmp(parser->word_buf, "360_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "pc_only") == 0) {
        return 1;
    }
    if (NuStrICmp(parser->word_buf, "ps2_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "ps3_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "psp_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "wii_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "english_only") == 0) {
        return Text_Language == 2 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "american_only") == 0) {
        return Text_Language == 3 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "french_only") == 0) {
        return Text_Language == 5 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "german_only") == 0) {
        return Text_Language == 4 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "italian_only") == 0) {
        return Text_Language == 7 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "spanish_only") == 0) {
        return Text_Language == 6 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "danish_only") == 0) {
        return Text_Language == 10 ? 1 : 2;
    }
    return 0;
}

void Credits_Load(WORLDINFO_s *world, variptr_u *buffer, variptr_u *end) {
    char filename[256];
    CreditsEntry *credit;
    CreditsEntry *previous;
    NUFPAR *parser;
    CreditsType *type;
    f32 y;
    i32 column;
    i32 i;
    CreditsSize = 0.0f;
    Credits_Duration = 120.0f;
    for (i = 0; i < 6; ++i) {
        CreditsTypes[i].type = (u8)i;
        CreditsTypes[i].colour[0] = CreditsTypes[i].default_colour[0];
        CreditsTypes[i].colour[1] = CreditsTypes[i].default_colour[1];
        CreditsTypes[i].colour[2] = CreditsTypes[i].default_colour[2];
        CreditsTypes[i].colour[3] = CreditsTypes[i].default_colour[3];
    }
    NuStrCpy(filename, "stuff\\text\\");
    NuStrCat(filename, Text_GetLanguagePath(Text_Language));
    NuStrCat(filename, "_credits.txt");
    g_unk00ad2598 = (CreditsEntry *)GameBufferAlloc(buffer, end, 24000);
    credit = g_unk00ad2598;
    g_unklb1x00ad1a5c = 0;
    previous = NULL;
    if (credit == NULL) {
        return;
    }
    parser = NuFParCreate(filename);
    if (parser == NULL) {
        return;
    }
    y = 0.0f;
    column = 0;
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
            i32 condition = CreditsCheckCondition(parser);
            if (condition == 1 && NuFParGetWord(parser) == 0) {
                condition = 2;
            }
            if (condition == 2) {
                Unk_lb1x006511f0(parser->line_buf);
            } else if (NuStrICmp(parser->word_buf, "duration") == 0) {
                if (NuFParGetWord(parser) && Credits_Duration == 120.0) {
                    f32 duration = NuAToF(parser->word_buf);
                    if (duration > 0.0f) {
                        Credits_Duration = duration;
                    }
                }
            } else {
                type = CreditsFindType(parser->word_buf);
                if (type != NULL && NuFParGetWord(parser)) {
                    if (NuStrICmp(parser->word_buf, "colour") == 0) {
                        FUN_00624de0(parser, &type->colour[0], 255);
                        FUN_00624de0(parser, &type->colour[1], 255);
                        FUN_00624de0(parser, &type->colour[2], 255);
                        FUN_00624de0(parser, &type->colour[3], 128);
                    } else if (NuStrICmp(parser->word_buf, "scale") == 0) {
                        type->scale = CreditsFabs(NuFParGetFloat(parser));
                    } else if (g_unklb1x00ad1a5c < 1000) {
                        credit->type = type->type;
                        if (previous != NULL && previous->type == 5 && (column >= 3 || credit->type != 5)) {
                            column = 0;
                            y = (f32)(y + CreditsTypes[5].scale / CreditsTypes[1].scale * (f64)0.2f);
                        }
                        switch (credit->type) {
                            case 0:
                                if (previous == NULL || previous->type != 1) {
                                    y = (f32)(y + CreditsTypes[0].scale / CreditsTypes[1].scale * (f64)0.2f);
                                }
                                FUN_00624ed0(credit, parser->word_buf, 0.0f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 1, buffer, end);
                                y = (f32)(y + CreditsTypes[0].scale / CreditsTypes[1].scale * (f64)0.2f);
                                y = (f32)(y + (f64)0.1f);
                                break;
                            case 1:
                                if (previous != NULL && previous->type != 0 && previous->type != 1) {
                                    y = (f32)(y + CreditsTypes[1].scale / CreditsTypes[1].scale * (f64)0.2f);
                                }
                                FUN_00624ed0(credit, parser->word_buf, 0.0f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 1, buffer, end);
                                y = (f32)(y + CreditsTypes[1].scale / CreditsTypes[1].scale * (f64)0.2f);
                                credit->flags |= 1;
                                break;
                            case 2:
                                FUN_00624ed0(credit, parser->word_buf, -0.015f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 9, buffer, end);
                                break;
                            case 3:
                                FUN_00624ed0(credit, parser->word_buf, 0.015f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 3, buffer, end);
                                y = (f32)(y + CreditsTypes[3].scale / CreditsTypes[1].scale * (f64)0.2f);
                                break;
                            case 4:
                                FUN_00624ed0(credit, parser->word_buf, 0.0f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 1, buffer, end);
                                y = (f32)(y + CreditsTypes[4].scale / CreditsTypes[1].scale * (f64)0.2f);
                                break;
                            case 5: {
                                f32 x;
                                i32 alignment;
                                if (column == 0) {
                                    if (CreditsThreeColumns != 0) {
                                        x = -0.6f;
                                        alignment = 1;
                                    } else {
                                        x = -0.85f;
                                        alignment = 3;
                                    }
                                } else if (column == 1) {
                                    x = 0.0f;
                                    alignment = 1;
                                } else if (CreditsThreeColumns != 0) {
                                    x = 0.6f;
                                    alignment = 1;
                                } else {
                                    x = 0.85f;
                                    alignment = 9;
                                }
                                FUN_00624ed0(credit, parser->word_buf, x, y, type->scale, type->colour[0], type->colour[1], type->colour[2],
                                             type->colour[3], alignment, buffer, end);
                                ++column;
                                break;
                            }
                        }
                        previous = credit;
                        ++credit;
                        ++g_unklb1x00ad1a5c;
                    }
                }
            }
        }
        CreditsSize = (f32)(y + (f64)2.2f);
    }
    NuFParDestroy(parser);
}

void Credits_Init(void) {
    CreditsAlpha = 1.0f;
    CreditsTime = 0.0f;
    CreditsFinishedTime = 0.0f;
    CreditsFlag = 0;
    if (LastLData != STATUS_LDATA) {
        BackDrop_ResetColours();
    }
}
struct TextFontView;
struct TextResetView;

i32 Text_SelectFont(TextFontView *t);

void TextResetState_00594b60(TextResetView *view);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" WORLDINFO_s *WORLD;
extern "C" void *CustomiserCompletionSave;
extern "C" i32 HubCompletionPoints;

static void FUN_00625750(CreditsEntry *credit, f32 time) {
    char percentage[32];
    f32 x;
    if (CreditsFlag == 0) {
        x = time / Credits_Duration * CreditsSize;
        while (credit->name != NULL) {
            if (x >= credit->y && x <= credit->y + (f64)2.2f) {
                f32 y = (f32)(-1.0 - (credit->y - x));
                i32 alpha = (i32)(credit->b13 * CreditsAlpha);
                i32 red;
                i32 green;
                i32 blue;
                if (credit->flags & 1) {
                    Text_SelectFont((TextFontView *)WORLD);
                    red = green = blue = 255;
                } else {
                    red = credit->b10;
                    green = credit->b11;
                    blue = credit->b12;
                }
                SmartTextEx(credit->name, credit->x, y, 1.0f, credit->z, credit->z, credit->z, credit->b14, red, green, blue,
                            CreditsTypes[credit->type].width, 1, NULL, 0, alpha);
                if (credit->flags & 1) {
                    TextResetState_00594b60((TextResetView *)WORLD);
                }
            }
            credit++;
        }
    } else {
        i32 points = CustomiserCompletionSave != NULL ? *(u16 *)CustomiserCompletionSave : 0;
        sprintf(percentage, "%.1f%%", (f64)(points * 100) / HubCompletionPoints);
        x = 0.0f;
        if (CreditsFlag == 1) {
            x = (f32)((f64)0.1f + (x - (f64)0.1f) * CreditsAlpha);
        } else if (CreditsFlag == 3) {
            x = (f32)(x - (1.0 - CreditsAlpha) * (f64)0.1f);
        }
        i32 alpha = (i32)(CreditsAlpha * 128.0);
        Text_SelectFont((TextFontView *)WORLD);
        alpha = (i32)(alpha * 0.25);
        SmartTextEx(percentage, x, 0.0f, 1.0f, 1.75f, 1.75f, 1.75f, 0, 255, 191, 0, 1.7f, 1, NULL, 0, alpha);
        TextResetState_00594b60((TextResetView *)WORLD);
    }
}

struct MENU_s {
    u8 pad0[0x44];
    u32 buttons_pressed; // 0x44
};

struct FadeSystem {
    i32 SetFade(FADETYPE const &type, u32 frames);
    i32 f0;
    f32 fade; // 0x04
};
struct LEVELDATA_s;
struct OPTIONSSAVE_s;
extern LEVELDATA_s *NewLData; // NewLData

void Credits_DrawPanel(void) {
    FUN_00625750(g_unk00ad2598, CreditsTime);
}

extern OPTIONSSAVE_s *Game_OptionsSave;
f32 SetMusicVolumeFromOptions005950a0(OPTIONSSAVE_s *options);
void legoSetMusicVolume(float v);
extern f32 FRAMETIME;
void MusicClearAll(void);
void FUN_00551170(void);
extern LEVELDATA_s *g_unk00acb6e0;
extern LEVELDATA_s *BatcaveLevelE;
extern FadeSystem FadeSys;
extern i32 g_unk00933150;

// from lb1 gameapi/unk_00651200.cpp
void Credits_UpdateMenu(MENU_s *menu) {
    f32 volume = Game_OptionsSave != NULL ? SetMusicVolumeFromOptions005950a0(Game_OptionsSave) : 1.0f;
    f32 previous_time = CreditsTime;
    if (CreditsFlag != 0) {
        f32 progress;
        legoSetMusicVolume(0.0f);
        CreditsTime += FRAMETIME;
        switch (CreditsFlag) {
            case 1:
                if (previous_time < (f64)0.1f && CreditsTime >= (f64)0.1f) {
                    music_man.StopAll(0);
                    MusicClearAll();
                    FUN_00551170();
                }
                if (CreditsTime >= 1.0f) {
                    CreditsFlag = 2;
                    GameAudio_PlaySfx(0x34, NULL, 0, 0);
                    progress = 1.0f;
                } else {
                    progress = CreditsTime;
                }
                break;
            case 2:
                if (CreditsTime >= 3.0f) {
                    CreditsFlag = 3;
                    CreditsTime = 0.0f;
                }
                progress = 1.0f;
                break;
            default:
                if (CreditsTime >= 1.1f) {
                    FADETYPE fade_type;
                    (*(LEVELDATA_s **)&NewLData) = BatcaveLevelE;
                    fade_type.type = 3;
                    FadeSys.SetFade(fade_type, 0);
                }
                progress = 1.0f - CreditsTime;
                if (progress < 0.0f) {
                    progress = 0.0f;
                }
                break;
        }
        CreditsAlpha = NuSinApprox((i32)(progress * 16384.0));
    } else {
        if (FadeSys.fade == 0.0f) {
            CreditsTime += FRAMETIME;
        }
        if (CreditsFinishedTime > 0.0f) {
            CreditsFinishedTime += FRAMETIME;
            if (CreditsFinishedTime >= 1.1f) {
                CreditsFlag = 1;
                CreditsAlpha = 0.0f;
                CreditsTime = 0.0f;
            }
            if (CreditsAlpha > 0.0f) {
                CreditsAlpha -= FRAMETIME;
                if (CreditsAlpha < 0.0f) {
                    CreditsAlpha = 0.0f;
                }
            }
        } else if ((menu->buttons_pressed & g_unk00933150) != 0 || CreditsTime >= Credits_Duration) {
            CreditsFinishedTime = 0.001f;
        }
        legoSetMusicVolume(CreditsAlpha * volume);
    }
}

// from saga-pc legoapi/credits.cpp
void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha) {
    if (duration != NULL) {
        *duration = Credits_Duration;
    }
    if (flag != NULL) {
        *flag = CreditsFlag;
    }
    if (alpha != NULL) {
        *alpha = CreditsAlpha;
    }
}
