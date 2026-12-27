// nu2api/nucore/nuheapalloc_unk.c: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/common.h"
#include <stddef.h>

void *NuHeapAllocAlignedNamed(void *heap, u32 size, u32 alignment, char *name);

// FUNCTION: LEGOINDY 0x006afd50
void *NuHeapAlloc(void *heap, u32 size) {
    return NuHeapAllocAlignedNamed(heap, size, 4, NULL);
}

// FUNCTION: LEGOINDY 0x006afd70
void *NuHeapAllocNamed(void *heap, u32 size, char *name) {
    return NuHeapAllocAlignedNamed(heap, size, 4, name);
}

// FUNCTION: LEGOINDY 0x006afd90
void *NuHeapAllocAligned(void *heap, u32 size, u32 alignment) {
    return NuHeapAllocAlignedNamed(heap, size, alignment, NULL);
}
