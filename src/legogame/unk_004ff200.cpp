// legogame/unk_004ff200.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"

// GLOBAL: LEGOINDY 0x00932cc0
extern f32 INTROTEXT_Y;
// GLOBAL: LEGOINDY 0x00932cbc
extern f32 INTROTEXT_SCALE;

// FUNCTION: LEGOINDY 0x004ff200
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

// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x009c5088
extern i16 tNULL;
// GLOBAL: LEGOINDY 0x009c508c
extern i16 tUNKNOWN;
// GLOBAL: LEGOINDY 0x009c5090
extern i16 g_unk009c5090;
// GLOBAL: LEGOINDY 0x009c5094
extern i16 g_unk009c5094;
// GLOBAL: LEGOINDY 0x009c5098
extern i16 g_unk009c5098;
// GLOBAL: LEGOINDY 0x009c509c
extern i16 g_unk009c509c;
// GLOBAL: LEGOINDY 0x009c50a0
extern i16 g_unk009c50a0;
// GLOBAL: LEGOINDY 0x009c50a4
extern i16 g_unk009c50a4;
// GLOBAL: LEGOINDY 0x00932c88
extern char *txt_NULL;
// GLOBAL: LEGOINDY 0x00932c8c
extern char *txt_UNKNOWN;
// GLOBAL: LEGOINDY 0x0096f8c8
extern char *g_unk0096f8c8;
// GLOBAL: LEGOINDY 0x0096f8cc
extern char *g_unk0096f8cc;
// GLOBAL: LEGOINDY 0x0096f8d0
extern char *g_unk0096f8d0;
// GLOBAL: LEGOINDY 0x0096f8d4
extern char *g_unk0096f8d4;
// GLOBAL: LEGOINDY 0x0096f8d8
extern char *g_unk0096f8d8;
// GLOBAL: LEGOINDY 0x0096f8dc
extern char *g_unk0096f8dc;

// from saga legoapi/menus/core/text.cpp (the language names are the six
// after tUNKNOWN)
// FUNCTION: LEGOINDY 0x004ff300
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

i32 NuStrCpy(char *dst, const char *src);

i32 NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOINDY 0x004ff3e0
void Text_DecodeButtons(char *in, char *out) {
    if (!NuStrICmp(in, "wibble")) {
        NuStrCpy(out, "cross");
    }
}

// FUNCTION: LEGOINDY 0x004ff420
void Unk_004ff420(void) {
}
