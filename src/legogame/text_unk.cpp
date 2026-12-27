// legogame/text_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include <stdio.h>
#include <string.h>
extern "C" char **TTab;

extern "C" char *TextButtonString(i32 button, char *a, char *b);

void Unk_00408350(void) {
}

extern "C" i32 Text_ExpandButtonString(char *input, char *output) {
    if (NuStrICmp(input, "[TAG]") == 0 || NuStrICmp(input, "[TRIANGLE]") == 0 || NuStrICmp(input, "[T]") == 0) {
        NuStrCpy(output, TextButtonString(0xc, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[ACTION]") == 0 || NuStrICmp(input, "[SQUARE]") == 0 || NuStrICmp(input, "[S]") == 0) {
        NuStrCpy(output, TextButtonString(0xf, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[SPECIAL]") == 0 || NuStrICmp(input, "[CIRCLE]") == 0 || NuStrICmp(input, "[O]") == 0) {
        NuStrCpy(output, TextButtonString(0xd, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[JUMP]") == 0 || NuStrICmp(input, "[CROSS]") == 0 || NuStrICmp(input, "[X]") == 0) {
        NuStrCpy(output, TextButtonString(0xe, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[TOGGLELEFT]") == 0) {
        NuStrCpy(output, TextButtonString(0x10, TTab[0x330], TTab[0x331]));
        return 1;
    }
    if (NuStrICmp(input, "[TOGGLERIGHT]") == 0) {
        NuStrCpy(output, TextButtonString(0x12, TTab[0x330], TTab[0x331]));
        return 1;
    }
    return 0;
}

void TextNoOp(void) {
}

extern "C" i32 GAMEPAD_JUMP;
extern "C" i32 GAMEPAD_ACTION;
extern "C" i32 GAMEPAD_SPECIAL;
extern i32 g_unk00933134;
extern i32 g_unk00933178;
extern i32 g_unk0093317c;

void FUN_00408ba0(void) {
    GAMEPAD_JUMP = 0x40;
    GAMEPAD_ACTION = 0x80;
    GAMEPAD_SPECIAL = 0x20;
    g_unk00933134 = 0x10;
    GAMEPAD_SKIP = 0x840;
    g_unk0093317c = 0x120;
    g_unk00933178 = 0x20;
    if (Text_Language != 0) {
        g_unk00933178 = 0x40;
    }
}
