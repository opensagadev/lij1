// nu2api/nualloc.c: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/huffdecode.h"
#include "nu2api/nualloc.h"
#include "nu2api/nucore/numem.h"
#include <stdlib.h>
#include <string.h>
// GLOBAL: LEGOINDY 0x00b038b0
static void *NuAllocPeakEnd1 = 0;
// GLOBAL: LEGOINDY 0x00b0389c
NUALLOC_POOL *NuAllocPool = 0;
// GLOBAL: LEGOINDY 0x00b038a0
static u32 NuAllocRecordSerial = 0;
// GLOBAL: LEGOINDY 0x00b038a4
NUALLOC_ARENA *NuAllocArena = 0;
// GLOBAL: LEGOINDY 0x00b038a8
void *NuAllocManager = 0;
// GLOBAL: LEGOINDY 0x00b038ac
void *NuAllocPeakEnd0 = 0;

struct nualloc_record_s {              // size 0x20
    struct nualloc_record_s *next;     // 0x00
    struct nualloc_record_s *previous; // 0x04
    i32 source_line;                   // 0x08
    u32 serial;                        // 0x0c
    u32 requested_size;                // 0x10
    u32 header_metadata[3];            // 0x14
};

typedef struct nualloc_tail_s { // size 0xc
    u32 metadata[3];            // 0x0
} NUALLOC_TAIL;

struct nualloc_arena_s { // size 0x8
    u32 *cursor;         // 0x0
    u32 end;             // 0x4
};

struct nualloc_pool_s { // size 0x10
    u32 capacity;       // 0x0
    u32 remaining;      // 0x4
    u32 cursor;         // 0x8
    u32 unknown_0c;     // 0xc
};

/* Allocator state. */
// GLOBAL: LEGOINDY 0x00b03894
extern NUALLOC_RECORD *NuAllocRecordHead;
/* The PC copies these three dwords before the returned storage and after it. */
// GLOBAL: LEGOINDY 0x009708c0
extern u32 NuAllocHeaderMetadata[3];
/* Diagnostic hooks compiled out to a bare return; defined in nudebug.c. */

/* PC manager prefix and block header touched by the allocator. */

// GLOBAL: LEGOINDY 0x00b0388c
static NUALLOC_ARENA NuAllocArenaStorage;
// GLOBAL: LEGOINDY 0x00b03894
NUALLOC_RECORD *NuAllocRecordHead = 0;
// GLOBAL: LEGOINDY 0x00b03898
static u32 NuAllocTrackedBytes = 0;

/* Resets a pool so its storage starts right after the header. */
// FUNCTION: LEGOINDY 0x006b8740
void NuAllocPoolReset(NUALLOC_POOL *pool) {
    if (pool != NULL) {
        pool->cursor = (u32)(pool + 1);
        pool->remaining = pool->capacity;
    }
}

/* Routes allocations through a caller-owned cursor until it is cleared with NULL. */
// FUNCTION: LEGOINDY 0x006b8760
void NuAllocSetArena(u32 *cursor, u32 *end) {
    if (cursor != NULL) {
        NuAllocArenaStorage.cursor = cursor;
        NuAllocArena = &NuAllocArenaStorage;
        if (end != NULL) {
            NuAllocArenaStorage.end = *end;
        }
    } else {
        NuAllocArena = NULL;
    }
}

// FUNCTION: LEGOINDY 0x006b87a0
void *NuAllocGetPeakEnd(void) {
    return NuAllocPeakEnd1;
}

/* Allocates zeroed storage without a tracking record. */
// FUNCTION: LEGOINDY 0x006b87b0
void *NuAllocUntracked(u32 size) {
    void *user_data;
    void *allocation_end;
    NUALLOC_ARENA *arena;
    NUALLOC_POOL *pool;

    arena = NuAllocArena;
    if (arena != NULL) {
        *arena->cursor = (*arena->cursor + 15) & 0xfffffff0U;
        if (arena->end - *arena->cursor >= size) {
            user_data = (void *)*arena->cursor;
            *arena->cursor += size;
            return user_data;
        }
        return NULL;
    }
    pool = NuAllocPool;
    if (pool != NULL) {
        u32 aligned_size = (size + 15) & 0xfffffff0U;
        if ((i32)aligned_size < (i32)pool->remaining) {
            user_data = (void *)pool->cursor;
            pool->cursor += aligned_size;
            pool->remaining -= aligned_size;
            return user_data;
        }
        return NULL;
    }
    NuAllocTrackedBytes += size;
    if (NuAllocManager != NULL) {
        user_data = NuAllocManagerAllocateAligned(NuAllocManager, size, 4);
    } else {
        user_data = malloc(size);
    }
    memset(user_data, 0, size);
    allocation_end = (u8 *)user_data + size;
    if ((i32)allocation_end > (i32)NuAllocPeakEnd0) {
        NuAllocPeakEnd0 = allocation_end;
    }
    if ((i32)allocation_end > (i32)NuAllocPeakEnd1) {
        NuAllocPeakEnd1 = allocation_end;
    }
    return user_data;
}

// FUNCTION: LEGOINDY 0x006b8870
void NuFreeUntracked(void *memory) {
    if (NuAllocManager != NULL) {
        NuAllocManagerFree(NuAllocManager, memory);
        return;
    }
    free(memory);
}

// GLOBAL: LEGOINDY 0x009708c0
u32 NuAllocHeaderMetadata[3] = {0x424d454d, 0x45484b4c, 0x52454441};
// GLOBAL: LEGOINDY 0x009708d0
u32 NuAllocTailMetadata[3] = {0x424d454d, 0x41544b4c, 0x31304c49};

// FUNCTION: LEGOINDY 0x006b8890
void *NuAlloc(i32 size, const char *file, i32 line) {
    NUALLOC_ARENA *arena;
    NUALLOC_POOL *pool;
    NUALLOC_RECORD *record;
    NUALLOC_RECORD *old_head;
    NUALLOC_TAIL *tail;
    NUALLOC_MANAGER_PREFIX *manager;
    void *user_data;
    void *allocation_end;
    u32 i;
    u32 serial;

    if (size <= 0) {
        NuAllocBadPointer(size, file, line);
    }
    arena = NuAllocArena;
    if (arena != NULL) {
        *arena->cursor = (*arena->cursor + 15) & 0xfffffff0U;
        if (arena->end - *arena->cursor >= (u32)size) {
            user_data = (void *)*arena->cursor;
            *arena->cursor += (u32)size;
            return user_data;
        }
        NuAllocBadPointer(size, file, line);
        return NULL;
    }
    pool = NuAllocPool;
    if (pool != NULL) {
        u32 aligned_size = ((u32)size + 15) & 0xfffffff0U;
        if ((i32)aligned_size < (i32)pool->remaining) {
            user_data = (void *)pool->cursor;
            pool->cursor += aligned_size;
            pool->remaining -= aligned_size;
            return user_data;
        }
        return NULL;
    }
    manager = NuAllocManager;
    if (manager != NULL) {
        record = NuAllocManagerAllocateAligned(manager, strlen(file) + (u32)size + 0x2d, 4);
    } else {
        record = malloc(strlen(file) + (u32)size + 0x2d);
        if (record != NULL) {
            memset(record, 0, strlen(file) + (u32)size + 0x2d);
        }
    }
    if (record == NULL) {
        NuAllocReport((const void *)(u32)size, file, line);
        NuAllocBadPointer(size, file, line);
    } else {
        memset(record, 0, strlen(file) + (u32)size + 0x2d);
        NuAllocTrackedBytes += (u32)size;
        record->requested_size = (u32)size;
        for (i = 0; i < sizeof(record->header_metadata) / sizeof(record->header_metadata[0]); ++i) {
            record->header_metadata[i] = NuAllocHeaderMetadata[i];
        }
        tail = (NUALLOC_TAIL *)((u8 *)(record + 1) + size);
        for (i = 0; i < sizeof(tail->metadata) / sizeof(tail->metadata[0]); ++i) {
            tail->metadata[i] = NuAllocTailMetadata[i];
        }
        strcpy((char *)(tail + 1), file);
        serial = NuAllocRecordSerial;
        record->serial = serial;
        NuAllocRecordSerial = serial + 1;
        old_head = NuAllocRecordHead;
        record->source_line = line;
        record->next = old_head;
        if (record->next != NULL) {
            record->next->previous = record;
        }
        record->previous = NULL;
        NuAllocRecordHead = record;
        record++;
    }
    allocation_end = (u8 *)record + size;
    if ((i32)allocation_end > (i32)NuAllocPeakEnd0) {
        NuAllocPeakEnd0 = allocation_end;
    }
    if ((i32)allocation_end > (i32)NuAllocPeakEnd1) {
        NuAllocPeakEnd1 = allocation_end;
    }
    return record;
}

// FUNCTION: LEGOINDY 0x006b8bd0
void NuFree(void *user_data, const char *file, i32 line) {
    NUALLOC_RECORD *record;
    NUALLOC_TAIL *tail;
    u32 *header;
    i32 different;

    if (NuAllocArena != NULL) {
        NuAllocBadPointer();
    }

    if (user_data == NULL) {
        NuAllocReport(file, line);
        return;
    }

    record = (NUALLOC_RECORD *)user_data - 1;
    tail = (NUALLOC_TAIL *)((char *)user_data + record->requested_size);
    different = memcmp(tail, NuAllocTailMetadata, sizeof(*tail));
    if (different != 0) {
        NuAllocReport(file, line, tail);
    }
    header = record->header_metadata;
    different = memcmp(header, NuAllocHeaderMetadata, sizeof(record->header_metadata));
    if (different != 0) {
        NuAllocReport(file, line, header);
    }

    if (record->next == NULL && record->previous == NULL) {
        NuAllocReport(file, line);
    }
    if (record->next != NULL) {
        record->next->previous = record->previous;
    }
    if (record->previous != NULL) {
        record->previous->next = record->next;
    } else {
        NuAllocRecordHead = record->next;
    }

    NuAllocTrackedBytes -= record->requested_size;
    record->next = NULL;
    record->previous = NULL;

    if (NuAllocManager != NULL) {
        NuAllocManagerFree(NuAllocManager, record);
        return;
    }

    free(record);
}

/* Resizes a tracked allocation in place through the CRT, re-linking its record at the list head. */
// FUNCTION: LEGOINDY 0x006b8a70
void *NuReAlloc(void *user_data, u32 size, const char *file, i32 line) {
    NUALLOC_RECORD *record;
    NUALLOC_RECORD *old_head;
    NUALLOC_TAIL *tail;
    NUALLOC_ARENA *arena;
    NUALLOC_POOL *pool;
    void *allocation_end;
    u32 i;

    arena = NuAllocArena;
    if (arena != NULL) {
        NuAllocBadPointer();
        *arena->cursor = (*arena->cursor + 15) & 0xfffffff0U;
        if (arena->end - *arena->cursor >= size) {
            user_data = (void *)*arena->cursor;
            *arena->cursor += size;
            return user_data;
        }
        return NULL;
    }
    pool = NuAllocPool;
    if (pool != NULL) {
        u32 aligned_size = (size + 15) & 0xfffffff0U;
        if ((i32)aligned_size < (i32)pool->remaining) {
            user_data = (void *)pool->cursor;
            pool->cursor += aligned_size;
            pool->remaining -= aligned_size;
            return user_data;
        }
        return NULL;
    }

    record = (NUALLOC_RECORD *)user_data - 1;
    if (record->next != NULL) {
        record->next->previous = record->previous;
    }
    if (record->previous != NULL) {
        old_head = NuAllocRecordHead;
        record->previous->next = record->next;
    } else {
        old_head = record->next;
        NuAllocRecordHead = old_head;
    }

    record = realloc(record, strlen(file) + size + 0x2d);
    if (record == NULL) {
        NuAllocReport((const void *)size, file, line);
    } else {
        NuAllocTrackedBytes += size - record->requested_size;
        record->requested_size = size;
        tail = (NUALLOC_TAIL *)((u8 *)(record + 1) + size);
        for (i = 0; i < sizeof(tail->metadata) / sizeof(tail->metadata[0]); ++i) {
            tail->metadata[i] = NuAllocTailMetadata[i];
        }
        strcpy((char *)(tail + 1), file);
        record->source_line = line;
        record->next = old_head;
        if (record->next != NULL) {
            record->next->previous = record;
        }
        record->previous = NULL;
        NuAllocRecordHead = record;
        record++;
    }
    allocation_end = (u8 *)record + size;
    if ((i32)allocation_end > (i32)NuAllocPeakEnd0) {
        NuAllocPeakEnd0 = allocation_end;
    }
    if ((i32)allocation_end > (i32)NuAllocPeakEnd1) {
        NuAllocPeakEnd1 = allocation_end;
    }
    return record;
}

/* Walks every tracked allocation and returns the first guard block that no longer matches. */
// FUNCTION: LEGOINDY 0x006b8da0
void *NuAllocCheckRecords(void) {
    NUALLOC_RECORD *record;
    NUALLOC_TAIL *tail;
    char *data;
    char *file;
    i32 different;

    record = NuAllocRecordHead;
    while (record != NULL) {
        data = (char *)(record + 1);
        tail = (NUALLOC_TAIL *)(data + record->requested_size);
        file = data + record->requested_size + sizeof(NUALLOC_TAIL);
        different = memcmp(record->header_metadata, NuAllocHeaderMetadata, sizeof(record->header_metadata));
        if (different != 0) {
            NuAllocReport(record, file, record->source_line);
            return record;
        }
        different = memcmp(tail, NuAllocTailMetadata, sizeof(*tail));
        if (different != 0) {
            NuAllocReport(tail, file, record->source_line);
            return tail;
        }
        record = record->next;
    }
    return NULL;
}

/* Lists every tracked allocation of at least min_size bytes, then the running total. */
// FUNCTION: LEGOINDY 0x006b8f10
void NuAllocDumpRecords(i32 min_size) {
    NUALLOC_RECORD *record = NuAllocRecordHead;
    NUALLOC_RECORD *next;

    while (record != NULL) {
        char *file = (char *)(record + 1) + record->requested_size + sizeof(NUALLOC_TAIL);
        if ((i32)record->requested_size >= min_size) {
            NuAllocReport(file, record->source_line, record->serial, record->requested_size);
        }
        next = record->next;
        if (record->next == (NUALLOC_RECORD *)0xfefefefe) {
            NuAllocBadPointer();
        }
        if (next != NULL && next->next == (NUALLOC_RECORD *)0xfefefefe) {
            NuAllocBadPointer();
        }
        record = next;
    }
    NuAllocReport((const void *)NuAllocTrackedBytes);
}

/* Releases every tracked record straight to the CRT. */
// FUNCTION: LEGOINDY 0x006b8f80
void NuAllocFreeRecords(void) {
    NUALLOC_RECORD *record = NuAllocRecordHead;
    NUALLOC_RECORD *next;

    while (record != NULL) {
        next = record->next;
        free(record);
        record = next;
    }
}

/* The allocator's two reports; the bad pointer report is called without its format. Their prints are compiled out
 * of the shipped build; what is left stores through a pointer to its own local, which emits nothing but keeps every
 * call. */
// Not paired with a LIJ1 address: the functions here need it.
void NuAllocBadPointer(const char *format) {
    i32 length;
    i32 *out = &length;
    *out = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void NuAllocReport(const void *message, ...) {
    i32 length;
    i32 *out = &length;
    *out = 0;
}
