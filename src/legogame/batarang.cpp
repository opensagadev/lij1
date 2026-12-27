// legogame/batarang.cpp: ported from saga-pc (tools/mapping/port.py).
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x0090870c
    i16 ID_DEFAULTCHARACTER_B = -1;
}

// FUNCTION: LEGOINDY 0x0040e890
extern "C" void Batarang_GetSightInfo(i32 character, i32 *red, i32 *green, i32 *blue, char *text) {
    if (character == ID_DEFAULTCHARACTER_B) {
        *red = 255;
        *green = 0;
        *blue = 31;
        if (text != NULL) {
            NuStrCpy(text, "\xc2\xb1");
        }
    } else {
        *red = 255;
        *green = 223;
        *blue = 0;
        if (text != NULL) {
            NuStrCpy(text, "\xc2\xa7");
        }
    }
}

extern "C" {}
