// nu2api/nucore/numemhigh_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/common.h"

struct NUMEMHIGHBLOCK {
    NUMEMHIGHBLOCK *next;
    u32 units;
    u8 reserved[8];
};

// GLOBAL: LEGOINDY 0x00b0380c
static NUMEMHIGHBLOCK *freep;

// FUNCTION: LEGOINDY 0x006ab2f0
void NuAllocHighInit(u32 buffer, u32 size) {
    // The masks are the original's (it never rounded correctly).
    if (buffer & 15) {
        buffer = (buffer - 1) & 15;
        size -= 15;
    }
    if (size & 15) {
        size = (size + 1) & 15;
    }
    freep = (NUMEMHIGHBLOCK *)buffer;
    freep->next = freep;
    freep->units = size;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOINDY 0x006ab320
void *NuAllocHigh(u32 size) {
    NUMEMHIGHBLOCK *block;
    NUMEMHIGHBLOCK *previous;
    u32 units;

    units = (size + sizeof(NUMEMHIGHBLOCK) - 1) / sizeof(NUMEMHIGHBLOCK) + 1;
    previous = freep;
    for (block = previous->next;; previous = block, block = block->next) {
        if (block->units >= units) {
            if (block->units == units) {
                previous->next = block->next;
            } else {
                block->units -= units;
                block += block->units;
                block->units = units;
            }
            freep = previous;
            return block + 1;
        }
        if (block == freep) {
            return 0;
        }
    }
}

// FUNCTION: LEGOINDY 0x006ab380
void NuFreeHigh(void *ptr) {
    NUMEMHIGHBLOCK *previous;
    NUMEMHIGHBLOCK *block = (NUMEMHIGHBLOCK *)ptr - 1;

    previous = freep;
    while (!(block > previous && block < previous->next)) {
        if (previous >= previous->next && (block > previous || block < previous->next)) {
            break;
        }
        previous = previous->next;
    }
    if (block + block->units == previous->next) {
        block->units += previous->next->units;
        block->next = previous->next->next;
    } else {
        block->next = previous->next;
    }
    if (previous + previous->units == block) {
        previous->units += block->units;
        previous->next = block->next;
    } else {
        previous->next = block;
    }
    freep = previous;
}
