// nu2api/nucore/nuheapalloc_unk.c: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/common.h"
#include <stddef.h>

void *NuHeapAllocAlignedNamed(void *heap, u32 size, u32 alignment, char *name);

void *NuHeapAlloc(void *heap, u32 size) {
    return NuHeapAllocAlignedNamed(heap, size, 4, NULL);
}

void *NuHeapAllocNamed(void *heap, u32 size, char *name) {
    return NuHeapAllocAlignedNamed(heap, size, 4, name);
}

void *NuAllocManagerAllocateAligned(void *heap, u32 size, u32 alignment) {
    return NuHeapAllocAlignedNamed(heap, size, alignment, NULL);
}
