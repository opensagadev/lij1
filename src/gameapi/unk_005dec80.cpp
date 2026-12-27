// gameapi/unk_005dec80.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"

extern u32 LAYER_HOVERIGNORE;
extern u32 g_unkacc30c;
extern u32 g_unkacc310;

struct Ent005dec80 {
    u8 flags;
    char pad[0x1b];
};

extern Ent005dec80 g_unk0093564c[];

void FUN_005dec80() {
    u32 i;
    LAYER_HOVERIGNORE = 0x10;
    g_unkacc30c = 0;
    g_unkacc310 = 0;
    for (i = 0; i < 32; ++i) {
        i32 surface_bit = 1 << i;
        if (g_unk0093564c[i].flags & 4) {
            g_unkacc30c |= surface_bit;
        } else {
            g_unkacc310 |= surface_bit;
        }
    }
}

#pragma intrinsic(fabs)
