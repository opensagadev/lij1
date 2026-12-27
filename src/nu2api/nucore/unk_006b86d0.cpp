// nu2api/nucore/unk_006b86d0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/common.h"
#include <string.h>

// Empty debug hooks (allocation failure / bad size reports).
// FUNCTION: LEGOINDY 0x006b86d0
void NuMemDebugUnk006b86d0(...) {
}

// FUNCTION: LEGOINDY 0x006b86e0
void Unk_006b86e0(void) {
}

// FUNCTION: LEGOINDY 0x006b86f0
void NuMemDebugUnk006b86f0(...) {
}

// numem.cpp (saga) small entry points.

struct NUMEMDISCARDABLE {
    i32 capacity;  // 0x00
    i32 remaining; // 0x04
    u8 *cursor;    // 0x08
    u32 pad0c;
};

struct NUMEMEXTERNAL {
    variptr_u *cursor; // 0x00
    variptr_u end;     // 0x04
};

// GLOBAL: LEGOINDY 0x00b038a8
void *NuMem_Heap;
// GLOBAL: LEGOINDY 0x00b0389c
static NUMEMDISCARDABLE *discardbuff;

// --- NuMemAllocFn (matohero numem.c shape plus LB debug hooks) --------------

struct MEMBLK_HEAD {
    MEMBLK_HEAD *succ; // 0x00
    MEMBLK_HEAD *prev; // 0x04
    i32 line;          // 0x08
    i32 cnt;           // 0x0c
    i32 size;          // 0x10
    char mark[12];     // 0x14
};

struct MEMBLK_TAIL {
    char mark[12];
};

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from lb1 nu2api/nucore/numem_unk.cpp
// FUNCTION: LEGOINDY 0x006b8700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_006b8700(f32 *v, f32 a, i32 i) {
    NuVec4Set(v, a, a, a, a);
}

// FUNCTION: LEGOINDY 0x006b8720
void *NuMemSetHeap(void *heap) {
    void *previous = NuMem_Heap;
    NuMem_Heap = heap;
    return previous;
}

// FUNCTION: LEGOINDY 0x006b8730
NUMEMDISCARDABLE *NuMemSetDiscardable(NUMEMDISCARDABLE *buffer) {
    NUMEMDISCARDABLE *previous = discardbuff;
    discardbuff = buffer;
    return previous;
}
