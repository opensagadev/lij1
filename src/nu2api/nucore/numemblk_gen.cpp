// nu2api/nucore/numemblk_gen.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/common.h"
#include <string.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\numemblk_gen.cpp"

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

typedef struct numemblklink_s {
    struct numemblklink_s *next;
} NUMEMBLKLINK;

typedef struct numemblk_s {
    NUMEMBLKLINK *free_list; // 0x00
    u32 stride;              // 0x04
    i32 capacity;            // 0x08
    u16 flags;               // 0x0c, 1 = external storage
    i16 free_count;          // 0x0e
} NUMEMBLK;

// FUNCTION: LEGOINDY 0x006ab140
NUMEMBLK *NuMemBlkCreate(i32 element_size, i32 count, u32 alignment_mask) {
    if (element_size < (i32)sizeof(NUMEMBLKLINK)) {
        element_size = sizeof(NUMEMBLKLINK);
    }
    u32 stride = (element_size + alignment_mask) & ~alignment_mask;
    NUMEMBLK *pool =
        (NUMEMBLK *)NuMemAllocFn(((sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask) + stride * count, ORIGINAL_FILE, 0x6c);
    NUMEMBLKLINK *link = (NUMEMBLKLINK *)(((u32)pool + sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask);
    pool->stride = stride;
    pool->free_list = link;
    pool->capacity = count;
    pool->free_count = count;
    pool->flags = 0;
    u32 stride_words = stride / sizeof(u32);
    for (i32 i = 0; i < count - 1; i++) {
        link->next = (NUMEMBLKLINK *)((u32 *)link + stride_words);
        link = link->next;
    }
    link->next = NULL;
    return pool;
}

// FUNCTION: LEGOINDY 0x006ab1c0
NUMEMBLK *NuMemBlkCreateEx(i32 element_size, i32 count, u32 alignment_mask, void *storage) {
    if (element_size < (i32)sizeof(NUMEMBLKLINK)) {
        element_size = sizeof(NUMEMBLKLINK);
    }
    u32 stride = (element_size + alignment_mask) & ~alignment_mask;
    NUMEMBLK *pool = (NUMEMBLK *)storage;
    u32 data = (u32)pool;
    data += (sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask;
    pool->stride = stride;
    pool->capacity = count;
    pool->free_count = count;
    pool->flags = 1;
    if (count != 0) {
        pool->free_list = (NUMEMBLKLINK *)data;
        NUMEMBLKLINK *link = pool->free_list;
        u32 stride_words = stride / sizeof(u32);
        for (i32 i = 0; i < count - 1; i++) {
            link->next = (NUMEMBLKLINK *)((u32 *)link + stride_words);
            link = link->next;
        }
        link->next = NULL;
    } else {
        pool->free_list = NULL;
    }
    return pool;
}

// FUNCTION: LEGOINDY 0x006ab230
i32 NuMemBlkSize(i32 element_size, i32 count, i32 alignment_mask) {
    i32 header_size = (sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask;
    i32 stride = (element_size + alignment_mask) & ~alignment_mask;
    return stride * count + header_size;
}

// FUNCTION: LEGOINDY 0x006ab250
void NuMemBlkDestroy(NUMEMBLK *pool) {
    if (!(pool->flags & 1)) {
        NuMemFreeFn(pool, ORIGINAL_FILE, 0xda);
    }
}

// FUNCTION: LEGOINDY 0x006ab270
void NuMemBlkCheckFreeList(NUMEMBLK *pool) {
    for (NUMEMBLKLINK *link = pool->free_list; link != NULL; link = link->next)
        ;
}

// FUNCTION: LEGOINDY 0x006ab290
void *NuMemBlkAlloc(NUMEMBLK *pool) {
    NUMEMBLKLINK *block;
    if ((block = pool->free_list) != NULL) {
        pool->free_list = pool->free_list->next;
        pool->free_count--;
        memset(block, -1, pool->stride);
    }
    return block;
}

// FUNCTION: LEGOINDY 0x006ab2c0
void NuMemBlkFree(NUMEMBLK *pool, void *block) {
    NUMEMBLKLINK *link = (NUMEMBLKLINK *)block;
    pool->free_count++;
    memset(block, -2, pool->stride);
    link->next = pool->free_list;
    pool->free_list = link;
}
