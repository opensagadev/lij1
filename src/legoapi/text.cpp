// legoapi/text.cpp: from saga-pc's file of that name.
#include <new>
#include "gameapi/apitext.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/gamemenuall.h"
#include "legoapi/world/area.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char *Text_ErrString = "Err...";
char *txtpath_ENGLISH = "english";
char *txtpath_eb74 = "french";
char *txtpath_eb78 = "german";
char *txtpath_eb7c = "italian";
char *txtpath_eb80 = "spanish";
char *txtpath_eb84 = "danish";
char *txtpath_eb88 = "japanese";
extern "C" {
    f32 TextCrawlScaleX = 0.01f;
    f32 TextCrawlScaleY = 0.01f;
    f32 TextCrawlLineWidth = 7.0f;
    f32 TextCrawlLineSpacing = 1.3f;
    u8 TextCrawlBlue = 255;
    u32 TextCrawlGreen = 111;
}
f32 g_unk00932cec = 1.0f;
f32 g_unk00932cf0 = 1.0f;
f32 g_unk00932cf4 = 1.0f;
f32 g_unk00932cf8 = 1.0f;
char **TTab = 0;
extern char *g_unk0096f8c8;
extern char *g_unk0096f8cc;
extern char *g_unk0096f8d0;
extern char *g_unk0096f8d4;
extern char *g_unk0096f8d8;
extern char *g_unk0096f8dc;
LANGUAGEDATA Text_LanguageList_Default[7] = {{2, g_unk0096f8c8}, {5, g_unk0096f8cc},  {4, g_unk0096f8d0}, {7, g_unk0096f8d4},
                                             {6, g_unk0096f8d8}, {10, g_unk0096f8dc}, {-1, NULL}};
LANGUAGEDATA *Text_LanguageList = Text_LanguageList_Default;
i32 LANGUAGECOUNT = 6;
i32 INTROTEXT_ID = -1;
f32 INTROTEXT_SCALE = 0.79f;
f32 INTROTEXT_Y = 0.175f;
static i32 Text_MaxStrings_Overall = 0;
static u32 *Text_StringBits = 0;

void Text_InitLanguageList(LANGUAGEDATA *language_list) {
    if (language_list != NULL) {
        Text_LanguageList = language_list;
    }
    LANGUAGECOUNT = 0;
    while (Text_LanguageList[LANGUAGECOUNT].language != -1) {
        ++LANGUAGECOUNT;
    }
}

i32 NuLanguageGet(void);

void Text_SetLanguage(void) {
    Text_Language = NuLanguageGet();
    if (Text_GameSetLanguageFn != NULL) {
        Text_GameSetLanguageFn(Text_Language);
    }
}

// saga legoapi/menus/core/text.cpp; case order from the jump targets
char *Text_GetLanguagePath(i32 language) {
    switch (language) {
        case 5:
            return txtpath_eb74;
        case 4:
            return txtpath_eb78;
        case 7:
            return txtpath_eb7c;
        case 6:
            return txtpath_eb80;
        case 10:
            return txtpath_eb84;
        case 0:
            return txtpath_eb88;
        default:
            return txtpath_ENGLISH;
    }
}

extern VUFNT *app_fnt;

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end) {
    create_qfont3dz = 1;
    app_fnt = LoadGameFont(path, path, buf, buf_end, 1);
    LoadButtonFont("stuff\\text\\buttons_PC", 0, buf, buf_end, 0);
}

void *Text_IsFontLoaded(void) {
    return Text_AppFont;
}

static char **TTab_Original = NULL;

void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *) {
    buf->addr = (buf->addr + 3) & ~3U;
    u32 table_size = (count + 1) * sizeof(char *);
    TTab_Original = (char **)buf->void_ptr;
    buf->addr = (buf->addr + table_size + 3) & ~3U;
    char **table = TTab_Original;
    memset(table, 0, table_size);
    table[0] = Text_ErrString;
    TTab = table + 1;
    Text_MaxStrings_Overall = count;
    Text_StringBits = (u32 *)buf->void_ptr;
    memset(Text_StringBits, 0, ((count + 31) / 32) * sizeof(u32));
    buf->addr += ((count + 31) / 32) * sizeof(u32);
}

i32 Text_GetMaxOverallStrings(void) {
    return Text_MaxStrings_Overall;
}

struct TextParser_593560 {
    char pad0[0x910];
    char *word_buf;
    char pad914[0x978 - 0x914];
    char is_utf16;
    char is_utf8;
};

i32 NuFParGetLineW(NUFPAR *parser);
i32 NuFParGetWordW(NUFPAR *parser);

// from lb1 legogame/textload_unk.cpp
static i32 Text_PlatformSpecificIgnore(NUFPAR *parser) {
    if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "360") == 0) {
        return 1;
    }
    if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "gc") == 0) {
        return 1;
    }
    if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "ps2") == 0) {
        return 1;
    }
    if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "ps3") == 0) {
        return 1;
    }
    if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "psp") == 0) {
        return 1;
    }
    if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "pc") == 0) {
        NuFParGetWord(parser);
    } else if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "wii") == 0) {
        return 1;
    } else if (NuStrICmp(((TextParser_593560 *)parser)->word_buf, "xbox") == 0) {
        return 1;
    }
    return 0;
}

// from lb1 legogame/textload_unk.cpp
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer, char **table, i32 count) {
    unsigned char *out = *buffer;
    NUFPAR *parser = NuFParCreate((char *)filename);
    i32 index;
    i32 length;

    if (parser != 0) {
        if (((TextParser_593560 *)parser)->is_utf16 != 0) {
            while (NuFParGetLineW(parser) != 0) {
                index = NuFParGetInt(parser);
                if (index > 0 && index < count) {
                    u16 *word;
                    NuFParGetWordW(parser);
                    word = (u16 *)((TextParser_593560 *)parser)->word_buf;
                    length = NuStrLenW(word);
                    if (length > 0) {
                        table[index] = (char *)out;
                        do {
                            out = NuUTF8CharFromUnicode(out, *word);
                            word++;
                            length--;
                        } while (length > 0);
                        *out++ = '\0';
                    }
                }
            }
        } else if (((TextParser_593560 *)parser)->is_utf8 != 0) {
            while (NuFParGetLine(parser) != 0) {
                NuFParGetWord(parser);
                if (((TextParser_593560 *)parser)->word_buf[0] != '\0') {
                    index = NuAToI(((TextParser_593560 *)parser)->word_buf);
                    if (index > 0 && index < count) {
                        NuFParGetWord(parser);
                        if (Text_PlatformSpecificIgnore(parser) == 0) {
                            length = NuStrLen(((TextParser_593560 *)parser)->word_buf);
                            table[index] = (char *)out;
                            NuStrCpy((char *)out, ((TextParser_593560 *)parser)->word_buf);
                            out += length + 1;
                        }
                    }
                }
            }
        } else {
            while (NuFParGetLine(parser) != 0) {
                index = NuFParGetInt(parser);
                if (index > 0 && index < count) {
                    NuFParGetWord(parser);
                    if (Text_PlatformSpecificIgnore(parser) == 0) {
                        u8 *word = (u8 *)((TextParser_593560 *)parser)->word_buf;
                        length = NuStrLen((char *)word);
                        if (length > 0) {
                            table[index] = (char *)out;
                            do {
                                if (*word < 0x80) {
                                    *out++ = *word;
                                } else {
                                    u16 c = *word;
                                    out = NuUTF8CharFromUnicode(out, c);
                                }
                                ++word;
                            } while (--length > 0);
                            *out++ = '\0';
                        }
                    }
                }
            }
        }
        NuFParDestroy(parser);
    }
    *buffer = out;
}

void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last) {
    i32 index = 0;
    u32 *bits;
    if (entry == NULL) {
        return;
    }
    bits = Text_StringBits;
    do {
        if (entry->text_id != NULL && entry->value != -1) {
            index = entry->value;
            if (index >= first && index <= last) {
                entry->value = (i16)index;
                *entry->text_id = (i16)index;
            }
            ++index;
            ++entry;
        }
        while (entry->text_id != NULL && entry->value == -1) {
            if (index >= first && index <= last) {
                entry->value = (i16)index;
                *entry->text_id = (i16)index;
                bits[index / 32] |= 1U << (index & 31);
            } else {
                entry->value = 0;
                *entry->text_id = 0;
            }
            ++entry;
            ++index;
        }
    } while (entry->text_id != NULL);
}

void Text_InsertCommasIntoNumber(char *number, char *text, i32 length) {
    char separator = ',';
    if (Text_Language == 5 || (Text_Language != 2 && Text_Language != 3)) {
        separator = '.';
    }

    i32 count = length < 0 ? NuStrLen(number) : length;

    i32 output = 0;
    for (i32 digit = 0; digit < count; ++digit) {
        text[output++] = number[digit];
        const i32 remaining = count - digit - 1;
        if (remaining != 0 && remaining % 3 == 0) {
            text[output++] = separator;
        }
    }
    text[output] = '\0';
}

void Text_MakeScore(u32 score, char *text) {
    char digits[64];
    char *end = &digits[63];
    char *first = end - 1;
    *end = '\0';
    *first = (char)('0' + score % 10);
    score /= 10;
    while (score != 0) {
        *--first = (char)('0' + score % 10);
        score /= 10;
    }

    Text_InsertCommasIntoNumber(first, text, end - first);
}

extern "C" i32 Text_StripComments(char *text, char *dest, i32 separators) {
    i32 count = 0;
    char *end = text + NuStrLen(text);

    while (text <= end) {
        char character = *text;
        if (character == ';' || character == '#' || (character == '/' && *++text == '/')) {
            ++text;
            while ((character = *text) != '\r' && character != '\n' && character != '\0') {
                ++text;
            }
        }
        character = *text++;
        if (separators != 0 && (character == '=' || character == ',')) {
            character = ' ';
        }
        *dest++ = character;
        ++count;
    }
    *dest = '\0';
    return count;
}

void IntroText_SetTextID(i32 id) {
    if (id > 0 && TTab[id] != NULL) {
        INTROTEXT_ID = id;
    }
}

void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text) {
    i32 hours;
    i32 minutes;
    i32 seconds;
    i32 centiseconds;
    if (time < 0.0f) {
        time = 0.0f;
    }
    if (show_hours != 0) {
        hours = (i32)(time / 3600.0);
        minutes = (i32)NuFmod((f32)(time / 60.0), 60.0f);
    } else {
        hours = 0;
        minutes = (i32)(time / 60.0);
    }
    if (show_hours != 0 || show_minutes != 0) {
        seconds = (i32)NuFmod(time, 60.0f);
    } else {
        seconds = (i32)time;
    }
    centiseconds = (i32)(NuFmod(time, 1.0f) * 100.0);
    if (text == NULL) {
        return;
    }
    if (show_hours != 0) {
        if (show_centiseconds != 0) {
            sprintf(text, "%i:%.2i:%.2i.%.2i", hours, minutes, seconds, centiseconds);
        } else {
            sprintf(text, "%i:%.2i:%.2i", hours, minutes, seconds);
        }
    } else if (show_minutes != 0) {
        if (show_centiseconds != 0) {
            sprintf(text, "%i:%.2i.%.2i", minutes, seconds, centiseconds);
        } else {
            sprintf(text, "%i:%.2i", minutes, seconds);
        }
    } else if (show_centiseconds != 0) {
        sprintf(text, "%i.%.2i", seconds, centiseconds);
    } else {
        sprintf(text, "%i", seconds);
    }
}

void Text_ExpandAllButtonStrings(char *input, char *output) {
    char token[256];
    char expanded[64];

    *output = '\0';
    while (*input != '\0') {
        i32 token_length;
        if (*input == '[') {
            token[0] = *input;
            token_length = 1;
            while (input[token_length] != '\0' && input[token_length] != ']') {
                token[token_length] = input[token_length];
                ++token_length;
            }
            if (input[token_length] != '\0') {
                token[token_length++] = ']';
                token[token_length] = '\0';
                token_length = NuStrLen(token);
                if (token_length > 0 && Text_ExpandButtonString(token, expanded) != 0) {
                    char *character = expanded;
                    while (*character != '\0') {
                        *output = *character;
                        output[1] = '\0';
                        ++character;
                        ++output;
                    }
                    NuStrCat(output, expanded);
                    input += token_length;
                    continue;
                }
            }
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        } else {
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        }
    }
    *output = '\0';
}

void IntroText_Draw(f32 alpha) {
    u16 encoded[128];
    u32 colour;
    if (INTROTEXT_ID == -1) {
        return;
    }
    SetQFont2D();
    NuQFntSetSpaceWidth(QFont2D, 8.0f);
    Text3DStringEncode(TTab[INTROTEXT_ID], encoded);
    NuQFntSetJustifiedTolerances(1.0f, 1.0f);
    colour = ((u32)((f64)alpha * 128.0) << 24) | 0x7f5f00;
    NuQFntPrintJustifiedW(QFont2D, encoded, -0.85f, INTROTEXT_Y, 1.0f, INTROTEXT_SCALE, INTROTEXT_SCALE, 1.7f, 1.0f, colour, NULL);
}

static TEXTCRAWL *TextCrawlCurrent = 0;
u16 TextCrawlRotateY = 0;
u16 TextCrawlRotateZ = 0;
static NUMTX TextCrawlMatrix = {0};
void *Text_AppFont = 0;
static NUVEC TextCrawlOffset = {0.0f, -1.0f, 10.0f};
u16 TextCrawlRotateX = 13107;

void TextCrawl_Init(TEXTCRAWL *crawl, i32 id, i32 reset) {
    if (crawl == NULL || QFont3DZ == NULL) {
        return;
    }
    TextCrawlCurrent = crawl;
    crawl->area = (i8)(id >= 0 && id < AREACOUNT ? id : -1);
    NuMtxSetRotationX(&TextCrawlMatrix, TextCrawlRotateX);
    NuMtxRotateY(&TextCrawlMatrix, TextCrawlRotateY);
    NuMtxRotateZ(&TextCrawlMatrix, TextCrawlRotateZ);
    NuMtxTranslate(&TextCrawlMatrix, &TextCrawlOffset);
    if (reset != 0) {
        TextCrawlTime = 0.0f;
    }
}

struct TextCrawlArea {
    u8 gap0[0x78 - 0x0];
    i16 name_id;
    u8 gap7a[0x7c - 0x7a];
    i32 flags;
    u8 gap80[0x8a - 0x80];
    i8 episode_index;
    i8 area_index;
    u8 pad8c[0x98 - 0x8c];
    i16 text_id;
    u8 paragraph_count;
    u8 pad9b[0xac - 0x9b];
};

struct MISSIONDATA_s { // size 0x18 (saga-pc legoapi/world/mission.h)
    i16 find_character;
    i16 level;
    i16 name_id;
    i16 text_id;
    i32 bounty;
    i32 alternate_bounty;
    u16 time;
    i8 index;
    u8 unknown_13[5];
};
typedef struct MISSIONDATA_s MISSIONDATA;
typedef struct MISSIONSAVE_s MISSIONSAVE;

struct MISSIONSYS_s {
    MISSIONDATA *missions;       // mission table
    MISSIONDATA *active_mission; // 0x04 (pointer to the active mission entry)
    TIMER timer;                 // 0x08
    MISSIONSAVE *mission_save;   // 0x18
    u8 count;                    // 0x1c
    u8 state;                    // 0x1d (mission state)
    u8 flags;                    // 0x1e
    u8 character_count;          // 0x1f
    i16 character_ids[8];        // 0x20
};
struct MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
extern i32 Arcade_TextCrawlID;
extern i32 Arcade_TextCrawlParagraphs;

struct EDATA_s {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
};

extern EDATA_s *EDataList;

// from lb1 legogame/unk_0059d680.cpp
void TextCrawl_Draw(f32 dt, i32 paragraphs, f32 alpha, char *text) {
    TextCrawlArea *area;
    MISSIONDATA_s *mission;
    i32 body_text_id;
    i32 episode_index;
    i32 area_index;
    i32 paragraph_count;
    char *lines[4];
    char chapter_buffer[0x40];
    NUMTX matrix;
    f32 colour_scale;
    f32 alpha_scale;
    f32 y;
    i32 red;
    i32 green;
    u32 colour;
    u16 encoded[1024];
    i32 i;

    if (TextCrawlCurrent == NULL || QFont3DZ == NULL) {
        return;
    }
    NuQFntSetJustifiedTolerances(1.2f, 1.2f);
    if (paragraphs == 0 && TextCrawlTime >= 60.0) {
        return;
    }
    if (TextCrawlCurrent->area != -1) {
        area = &((TextCrawlArea *)ADataList)[TextCrawlCurrent->area];
        body_text_id = area->text_id;
        episode_index = area->episode_index;
        area_index = area->area_index;
    } else {
        area = NULL;
        body_text_id = -1;
        area_index = -1;
        episode_index = -1;
    }
    lines[0] = NULL;
    lines[1] = NULL;
    lines[2] = NULL;
    lines[3] = NULL;
    paragraph_count = 0;
    if (text != NULL) {
        lines[0] = text;
        body_text_id = -1;
    } else {
        mission = Mission_Active(NULL);
        if (mission != NULL) {
            i32 name_id = mission->name_id;
            if (name_id != -1 && TTab[name_id] != NULL) {
                lines[3] = TTab[name_id];
            }
            body_text_id = mission->text_id;
            paragraph_count = 3;
        } else if (Arcade != 0) {
            if (area != NULL && area->name_id != -1) {
                lines[3] = TTab[area->name_id];
            }
            body_text_id = Arcade_TextCrawlID;
            paragraph_count = Arcade_TextCrawlParagraphs;
        } else {
            if (episode_index != -1) {
                if (EDataList[episode_index].name_id != -1) {
                    lines[0] = TTab[EDataList[episode_index].name_id];
                }
                if (EDataList[episode_index].text_id != -1) {
                    lines[1] = TTab[EDataList[episode_index].text_id];
                }
            } else {
                if (area != NULL && area->name_id != -1) {
                    lines[3] = TTab[area->name_id];
                }
            }
            if (episode_index != -1 && area_index != -1) {
                if (area->flags & 4) {
                    if (area->flags & 1) {
                        if (TextCrawlCurrent->vehicle_bonus_text != NULL) {
                            lines[2] = TTab[*TextCrawlCurrent->vehicle_bonus_text];
                        }
                    } else {
                        if (TextCrawlCurrent->character_bonus_text != NULL) {
                            lines[2] = TTab[*TextCrawlCurrent->character_bonus_text];
                        }
                    }
                } else {
                    if (TextCrawlCurrent->heading_text != NULL) {
                        sprintf(chapter_buffer, "%s %i", TTab[*TextCrawlCurrent->heading_text], area_index + 1);
                        lines[2] = chapter_buffer;
                    }
                }
                if (area->name_id != -1) {
                    lines[3] = TTab[area->name_id];
                }
            }
        }
    }
    TextCrawlTime += dt;
    if (TextCrawlTime >= 60.0) {
        if (paragraphs == 0) {
            return;
        }
        TextCrawlTime = 0.0f;
    }
    NuMtxMul(&matrix, &TextCrawlMatrix, NuCameraGetMtx());
    NuQFntSet(QFont3DZ);
    NuQFntSetMtx(QFont3DZ, &matrix);
    NuQFntPushPrintMode(4);
    NuQFntSetCoordinateSystem(4);
    alpha_scale = 128.0f;
    red = TextCrawlRed;
    green = TextCrawlGreen;
    if (paragraphs == 0 && TextCrawlTime >= 55.0) {
        colour_scale = (f32)(1.0 - (TextCrawlTime - 55.0) / 5.0);
        alpha_scale = (f32)(128.0 * colour_scale);
        green = (i32)(TextCrawlGreen * colour_scale);
        red = (i32)(TextCrawlRed * colour_scale);
    }
    colour = ((((((u32)(alpha_scale * alpha) << 8) | (u8)red) << 8) | (u8)green) << 8) | (u8)TextCrawlBlue;
    NuQFntSetColour(QFont3DZ, colour);
    y = (f32)(TextCrawlTime * (f64)0.4f - 4.5);
    if (lines[0] != NULL) {
        if (text != NULL && NuStrCmp(text, "?") == 0) {
            NuQFntSetScale(QFont3DZ, (f32)(TextCrawlScaleX * 2.0), (f32)(TextCrawlScaleY * 3.0));
        } else {
            NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
        }
        Text3DStringEncode(lines[0], encoded);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y, 0.0f);
        NuQFntPrintW(QFont3DZ, encoded);
        y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
    }
    if (lines[1] != NULL) {
        NuQFntSetScale(QFont3DZ, TextCrawlScaleX, (f32)(TextCrawlScaleY * 2.0));
        Text3DStringEncode(lines[1], encoded);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y, 0.0f);
        NuQFntPrintW(QFont3DZ, encoded);
        y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
    }
    if (lines[2] != NULL) {
        NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
        Text3DStringEncode(lines[2], encoded);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y, 0.0f);
        NuQFntPrintW(QFont3DZ, encoded);
        y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
    }
    if (lines[3] != NULL) {
        NuQFntSetScale(QFont3DZ, TextCrawlScaleX, (f32)(TextCrawlScaleY * 2.0));
        Text3DStringEncode(lines[3], encoded);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y, 0.0f);
        NuQFntPrintW(QFont3DZ, encoded);
        y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
    }
    if (body_text_id != -1) {
        NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
        if (paragraph_count == 0) {
            if (area != NULL) {
                paragraph_count = area->paragraph_count;
            } else {
                paragraph_count = TextCrawlCurrent->paragraph_count;
            }
        }
        for (i = 0; i < paragraph_count; i++) {
            if (TTab[body_text_id + i] == NULL || *TTab[body_text_id + i] == '\0') {
                break;
            }
            Text3DStringEncode(TTab[body_text_id + i], encoded);
            y += NuQFntPrintJustifiedW(QFont3DZ, encoded, (f32)(-TextCrawlLineWidth * 0.5), y, 0.0f, TextCrawlScaleX, TextCrawlScaleY,
                                       TextCrawlLineWidth, TextCrawlLineSpacing, colour, &matrix);
            y += NuQFntHeight(QFont3DZ);
        }
    }
    NuQFntPopPrintMode();
}

struct TextCrawlMission {
    char pad0[4];
    i16 name_id; // 0x4
    i16 text_id; // 0x6
};
struct MISSIONSYS_s;
struct MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
extern i32 Arcade_TextCrawlID;
extern i32 Arcade_TextCrawlParagraphs;

struct TextCrawlEpisode { // size 0x20
    i16 name_id;          // 0x0
    i16 text_id;          // 0x2
    char pad4[0x20 - 4];
};
struct EDATA_s;
extern EDATA_s *EDataList;

struct MENU_s {
    u8 pad0[0x0a];
    i16 selected_row; // 0x0a
    u8 pad0c[2];
    i16 first_row; // 0x0e
    u8 pad10[2];
    i16 last_row; // 0x12
    u8 pad14[0x34 - 0x14];
    i32 selected_item; // 0x34
    u8 pad38[0x68 - 0x38];
    i32 cancel_pressed; // 0x68
    i32 up_held;        // 0x6c
    i32 down_held;      // 0x70
    u8 pad74[0x90 - 0x74];
    f32 item_scale; // 0x90
    f32 draw_x;     // 0x94
    f32 draw_y;     // 0x98
    u8 pad9c[0xa4 - 0x9c];
    f32 centre_offset; // 0xa4
};
struct GameObject_s;
extern "C" GameObject_s *Player[8];

struct TextViewPad {
    u32 pad0;
    u32 buttons_held; // 0x04
};

struct TextViewPlayer {
    u8 pad0[0x1114 - 0x0];
    TextViewPad *pad;
};

extern u32 g_unk00933178;

// from lb1 legogame/unk_0059d680.cpp
void MenuUpdateViewTextStrings(MENU_s *menu) {
    if (menu->cancel_pressed != 0) {
        BackupMenu();
        return;
    }
    if ((Player[0] == NULL || (((TextViewPlayer *)Player[0])->pad->buttons_held & g_unk00933178) == 0) &&
        (Player[1] == NULL || (((TextViewPlayer *)Player[1])->pad->buttons_held & g_unk00933178) == 0)) {
        return;
    }
    if (menu->up_held != 0) {
        menu->selected_row -= 5;
        if (menu->selected_row < menu->first_row) {
            menu->selected_row = menu->last_row;
        }
        menu->selected_item = menu->selected_row - menu->first_row;
    } else if (menu->down_held != 0) {
        menu->selected_row += 5;
        if (menu->selected_row > menu->last_row) {
            menu->selected_row = menu->first_row;
        }
        menu->selected_item = menu->selected_row - menu->first_row;
    }
}

f32 MenuTextScale = 0.5f;
f32 MENUDY = -0.10664f;

extern "C" void MenuDrawViewTextStrings(MENU *menu) {
    char text[2048];
    i32 i;
    menu->item_scale = 2.0f;
    menu->centre_offset = MENUDY * 2.0f;
    menu->draw_x = -0.75f;
    menu->draw_y = (f32)-menu->selected_row * menu->centre_offset;
    for (i = 0; i < Text_MaxStrings_Overall; ++i) {
        f32 y;
        i32 red;
        i32 green;
        i32 blue;
        dme_sx = 0.6f;
        dme_sy = menu->item_scale;
        dme_align = 0;
        GameDrawMenuEntry(menu, " ");
        y = menu->draw_y - menu->centre_offset;
        if (MenuStopDraw != 0) {
            continue;
        }
        if (!(y >= -1.25f && y < 1.25f)) {
            continue;
        }
        if ((Text_StringBits[i / 32] & (1U << (i & 31))) != 0) {
            if (i == menu->selected_item) {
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
                    red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                    green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
        } else {
            if (i == menu->selected_item) {
                if (menu_flash != 0) {
                    red = green = blue = 255;
                } else {
                    red = 255;
                    green = 191;
                    blue = 0;
                }
            } else {
                red = 255;
                green = blue = 0;
            }
        }
        dme_r = (u8)red;
        dme_g = (u8)green;
        dme_b = (u8)blue;
        dme_rgb = 1;
        sprintf(text, "%i", i);
        SmartTextEx(text, -0.76f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 8, red, green, blue, 0.09000003f, 1, NULL, 0,
                    MenuA);
        if (TTab[i] != NULL) {
            dme_rgb = 1;
            Text_ExpandAllButtonStrings(TTab[i], text);
            SmartTextEx(text, -0.74f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 2, red, green, blue, 1.59f, 2, NULL, 0, MenuA);
        }
    }
}

struct TextFontView {
    u8 pad0[0x5328 - 0x0];
    VUFNT *font;
};

void SetUnk00ad839c(i32 v);
extern i32 Unk00970550;
extern i32 g_unk00970554;
extern i32 Unk00970558;

// from lb1 legogame/unk_0059d680.cpp
i32 Text_SelectFont(TextFontView *t) {
    if (t->font) {
        NuQFntSet(t->font);
        SetUnk00ad839c((i32)t->font);
        NuQFntSetSpaceWidth(t->font, 24.0f);
        g_unk00932cec = TextScaleX;
        g_unk00932cf0 = TextScaleY;
        Unk00970550 = 0xff;
        g_unk00970554 = 0xff;
        Unk00970558 = 0xff;
        TextScaleX = TextScaleX * g_unk00932cf4;
        TextScaleY = TextScaleY * g_unk00932cf8;
        return 1;
    }
    return 0;
}

struct TextResetView {
    u8 pad0[0x5328 - 0x0];
    i32 enabled;
};

void SetUnk00ad839c(i32 v);
extern i32 Unk00970550;
extern i32 g_unk00970554;
extern i32 Unk00970558;

// from lb1 legogame/unk_0059d680.cpp
void TextResetState_00594b60(TextResetView *view) {
    if (view->enabled != 0) {
        SetUnk00ad839c((i32)QFont2D);
        SetQFont2D();
        TextScaleX = g_unk00932cec;
        Unk00970550 = -1;
        TextScaleY = g_unk00932cf0;
        g_unk00970554 = -1;
        Unk00970558 = -1;
    }
}

extern variptr_u characterbuffer_end;
extern VARIPTR characterbuffer_base;

// from lb1 gameapi/unk_0059ef50.cpp
u32 FUN_00594bd0(void) {
    return (*(u32 *)&characterbuffer_end) - (*(u32 *)&characterbuffer_base);
}

extern i32 CHARACTERBUFFERSIZE;

// from lb1 gameapi/unk_0059ef50.cpp
i32 FUN_00594be0(void) {
    return CHARACTERBUFFERSIZE;
}
