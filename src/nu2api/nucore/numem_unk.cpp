// nu2api/nucore/numem_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/common.h"
#include <string.h>

// from saga-pc nu2api/nucore_includes.c (PCByteCopy there)
// FUNCTION: LEGOINDY 0x006b8fb0
void NuMemCpy(void *destination, const void *source, u32 count) {
    u8 *dst = (u8 *)destination;
    const u8 *src = (const u8 *)source;

    if (dst < src) {
        while (count != 0) {
            count--;
            *dst = *src;
            dst = dst + 1;
            src = src + 1;
        }
    } else {
        dst += count;
        src += count;
        while (count != 0) {
            count--;
            dst--;
            src--;
            *dst = *src;
        }
    }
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

// GLOBAL: LEGOINDY 0x00b0389c
static NUMEMDISCARDABLE *discardbuff;
// GLOBAL: LEGOINDY 0x00b038a4
static NUMEMEXTERNAL *memexternal;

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

// Not paired with a LIJ1 address: the functions here need it.
static NUMEMDISCARDABLE *NuMemSetDiscardable(NUMEMDISCARDABLE *buffer) {
    NUMEMDISCARDABLE *previous = discardbuff;
    discardbuff = buffer;
    return previous;
}

// Mac order after NuMemCpy: numeminit, NuMemGetExternal, NuMemSet128,
// NuMemCheck, NuMemAllocFn, NuMemCreateDiscardable, NuMemCopy128.

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// FUNCTION: LEGOINDY 0x006b9010
int numeminit(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006b9020
NUMEMEXTERNAL *NuMemGetExternal(void) {
    return memexternal;
}

// FUNCTION: LEGOINDY 0x006b9030
void NuMemSet128(void *dst, u8 value, i32 count) {
    memset(dst, value, count << 4);
}

// FUNCTION: LEGOINDY 0x006b9050
void NuMemCopy128(void *dst, void *src, i32 count) {
    NuMemCpy((unsigned char *)dst, (unsigned char *)src, count << 4);
}

// FUNCTION: LEGOINDY 0x006b9070
NUMEMDISCARDABLE *NuMemCreateDiscardable(i32 size) {
    NUMEMDISCARDABLE *previous = NuMemSetDiscardable(0);
    NUMEMDISCARDABLE *pool = (NUMEMDISCARDABLE *)NuMemAllocFn(size + sizeof(NUMEMDISCARDABLE), ".\\numem_gen.cpp", 0x7b);
    if (pool != 0) {
        NuMemSetDiscardable(previous);
        pool->capacity = size;
        pool->remaining = size;
        pool->cursor = (u8 *)(pool + 1);
    } else {
        NuMemSetDiscardable(previous);
    }
    return pool;
}

// FUNCTION: LEGOINDY 0x006b90c0
void NuMemDestroyDiscardable(NUMEMDISCARDABLE *buffer) {
    NuMemFreeFn(buffer, ".\\numem_gen.cpp", 0x8a);
}

// FUNCTION: LEGOINDY 0x006b90f0
void Unk_006b90f0(i32 unused) {
}
