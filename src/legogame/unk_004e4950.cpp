// legogame/unk_004e4950.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>

// GLOBAL: LEGOINDY 0x009c475c
extern char g_Unk_009c475c_bytes[2];

// FUNCTION: LEGOINDY 0x004e4950
void Unk_Shift_004e4950(void) {
    g_Unk_009c475c_bytes[0] = g_Unk_009c475c_bytes[1];
    g_Unk_009c475c_bytes[1] = 0;
}

#define DEBRIS_FX(off) (*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + (off)))
