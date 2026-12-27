// legogame/unk_004ff200.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"

extern "C" f32 INTROTEXT_Y;
extern "C" f32 INTROTEXT_SCALE;

void Text_SetLanguage_Game(i32 language) {
    switch (language) {
        case 4:
            INTROTEXT_Y = 0.13f;
            INTROTEXT_SCALE = 0.575f;
            break;
        case 5:
            INTROTEXT_Y = 0.115f;
            INTROTEXT_SCALE = 0.5f;
            break;
        case 6:
            INTROTEXT_Y = 0.14f;
            INTROTEXT_SCALE = 0.61f;
            break;
        case 10:
            INTROTEXT_Y = 0.15f;
            INTROTEXT_SCALE = 0.67f;
            break;
        case 7:
            INTROTEXT_Y = 0.17f;
            INTROTEXT_SCALE = 0.76f;
            break;
        default:
            INTROTEXT_Y = 0.175f;
            INTROTEXT_SCALE = 0.79f;
            break;
    }
}

extern "C" char **TTab;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009c5090;
extern i16 g_unk009c5094;
extern i16 g_unk009c5098;
extern i16 g_unk009c509c;
extern i16 g_unk009c50a0;
extern i16 g_unk009c50a4;
extern char *txt_NULL;
extern char *txt_UNKNOWN;
extern char *g_unk0096f8c8;
extern char *g_unk0096f8cc;
extern char *g_unk0096f8d0;
extern char *g_unk0096f8d4;
extern char *g_unk0096f8d8;
extern char *g_unk0096f8dc;

// from saga legoapi/menus/core/text.cpp (the language names are the six
// after tUNKNOWN)
void Text_InitDefaultStrings(void) {
    TTab[tNULL] = txt_NULL;
    TTab[tUNKNOWN] = txt_UNKNOWN;
    TTab[g_unk009c5090] = g_unk0096f8c8;
    TTab[g_unk009c5094] = g_unk0096f8cc;
    TTab[g_unk009c5098] = g_unk0096f8d0;
    TTab[g_unk009c509c] = g_unk0096f8d4;
    TTab[g_unk009c50a0] = g_unk0096f8d8;
    TTab[g_unk009c50a4] = g_unk0096f8dc;
}

extern "C" i32 NuStrCpy(char *dst, const char *src);

extern "C" i32 NuStrICmp(const char *a, const char *b);

void Text_DecodeButtons(char *in, char *out) {
    if (!NuStrICmp(in, "wibble")) {
        NuStrCpy(out, "cross");
    }
}

void Text_FillInExtendedSaveInfo(void) {
}
