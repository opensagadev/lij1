// legogame/text_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include <stdio.h>
#include <string.h>
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;

char *getbutton(i32 button, char *a, char *b);

// FUNCTION: LEGOINDY 0x00408350
void Unk_00408350(void) {
}

// FUNCTION: LEGOINDY 0x00408940
i32 Text_ExpandButtonString(char *input, char *output) {
    if (NuStrICmp(input, "[TAG]") == 0 || NuStrICmp(input, "[TRIANGLE]") == 0 || NuStrICmp(input, "[T]") == 0) {
        NuStrCpy(output, getbutton(0xc, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[ACTION]") == 0 || NuStrICmp(input, "[SQUARE]") == 0 || NuStrICmp(input, "[S]") == 0) {
        NuStrCpy(output, getbutton(0xf, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[SPECIAL]") == 0 || NuStrICmp(input, "[CIRCLE]") == 0 || NuStrICmp(input, "[O]") == 0) {
        NuStrCpy(output, getbutton(0xd, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[JUMP]") == 0 || NuStrICmp(input, "[CROSS]") == 0 || NuStrICmp(input, "[X]") == 0) {
        NuStrCpy(output, getbutton(0xe, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[TOGGLELEFT]") == 0) {
        NuStrCpy(output, getbutton(0x10, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[TOGGLERIGHT]") == 0) {
        NuStrCpy(output, getbutton(0x12, TTab[0x330], TTab[0x331]));
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00408b90
void TextNoOp(void) {
}

// GLOBAL: LEGOINDY 0x00933128
extern i32 g_unk00933128;
// GLOBAL: LEGOINDY 0x0093312c
extern i32 g_unk0093312c;
// GLOBAL: LEGOINDY 0x00933130
extern i32 g_unk00933130;
// GLOBAL: LEGOINDY 0x00933134
extern i32 g_unk00933134;
// GLOBAL: LEGOINDY 0x00933178
extern i32 g_unk00933178;
// GLOBAL: LEGOINDY 0x0093317c
extern i32 g_unk0093317c;

// FUNCTION: LEGOINDY 0x00408ba0
void FUN_00408ba0(void) {
    g_unk00933128 = 0x40;
    g_unk0093312c = 0x80;
    g_unk00933130 = 0x20;
    g_unk00933134 = 0x10;
    g_unk00933150 = 0x840;
    g_unk0093317c = 0x120;
    g_unk00933178 = 0x20;
    if (Text_Language != 0) {
        g_unk00933178 = 0x40;
    }
}

// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x00932cac
extern i32 Text_Language;
