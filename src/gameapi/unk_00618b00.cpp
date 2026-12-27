// gameapi/unk_00618b00.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuvec_api.h"
// GLOBAL: LEGOINDY 0x00acc690
extern u32 g_unk00acc690;
// GLOBAL: LEGOINDY 0x00ad17f4
extern u32 *g_unk00ad17f4;

// FUNCTION: LEGOINDY 0x00618b00
void Unk_00618b00(void) {
    g_unk00acc690 = 0xffffffff;
    if (g_unk00ad17f4) {
        *g_unk00ad17f4 = 0xffffffff;
    }
}

// GLOBAL: LEGOINDY 0x00ad17f4
extern u32 *g_unk00ad17f4;
