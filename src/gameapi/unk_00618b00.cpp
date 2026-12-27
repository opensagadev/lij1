// gameapi/unk_00618b00.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuvec_api.h"
extern u32 g_unk00acc690;
extern u32 *g_unk00ad17f4;

void Unk_00618b00(void) {
    g_unk00acc690 = 0xffffffff;
    if (g_unk00ad17f4) {
        *g_unk00ad17f4 = 0xffffffff;
    }
}

extern u32 *g_unk00ad17f4;
