// nu2api/listman.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

// The free-list node: NuLstGetFree's `free + 1` adds 0x10, so the node is
// 16 bytes; its own members come with the functions that need them.
struct NULNKHDR {
    unsigned char data[16]; // 0x00..0x10
};

// saga-pc's list header, trimmed to what this function proves: the free
// list head at 0x00 (saga-pc's own layout puts it there).
typedef struct nulsthdr_s {
    NULNKHDR *free; // 0x00
} NULSTHDR;

// from saga-pc nu2api/listman.c
NULNKHDR *NuLstGetFree(NULSTHDR *list) {
    return list->free + 1;
}

typedef struct nulst_s NULST;
typedef struct nulstnode_s NULSTNODE;
NULSTNODE *NuLstAllocHead(NULST *list);

// from lb1 nu2api/gamelib/listman_gen.cpp
NULSTNODE *NuLstAlloc(NULST *list) {
    return NuLstAllocHead(list);
}

void Unk_00655830(void) {
}

void Unk_00655840(void) {
}
