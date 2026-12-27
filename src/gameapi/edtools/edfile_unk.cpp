// gameapi/edtools/edfile_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/numath/nuvec.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef i32 NUFILE;
// GLOBAL: LEGOINDY 0x00a90208
i32 g_unklb1x00a95798;

// FUNCTION: LEGOINDY 0x00592850
i32 edmainQueryLocVec(void) {
    return g_unklb1x00a95798;
}
