// gameapi/unk_00586890.cpp: ported from lb1.
#include "gameapi/job_unk.h"

// This file was built without optimisation, the header's inline functions included.
#pragma optimize("", off)
#pragma inline_depth(0)
#include "nu2api/nucore/nuvuvec.h"
#include <string.h>

SAGA_DEFINE_VUVEC_CONSTANTS()

template <typename N> N AtlAlignUp(N n, u32 nAlign) {
    return (N)((n + (nAlign - 1)) & ~(N)(nAlign - 1));
}

Unk00586570Obj *Unk_00586890(i32 key) {
    return Unk00585970(key);
}

void Unk005868b0Obj::Call() {
    Unk_005856a0((Unk005856a0Obj *)this);
}

void Unk005868d0Obj::Fn() {
    if (flag) {
        Unk_005861e0();
    }
    Unk_00586180((Unk00585720Obj *)this);
}

void Unk00586900Obj::Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g) {
    Unk005909e0Block *block;
    i32 ident;
    Unk005909e0Chunk *chunk;
    chunk = &chunks[index];
    ident = b;
    block = blocks[index];
    if (locked == 0) {
        chunk->size = AtlAlignUp<i32>(0x40, 0x10);
        block->f0 = 0;
        block->f10 = 0;
        block->f34 = f;
        block->f38 = g;
        chunk->data = (char *)block + chunk->size;
        chunk->dataSize = AtlAlignUp<i32>(size, 0x10);
        if (index != 0) {
            blocks[index - 1]->f10 = (char *)block - (char *)blocks[index - 1];
        }
        blocks[index] = block;
        end = (char *)blocks[index] + chunk->size + chunk->dataSize;
        if (index + 1 < 9) {
            blocks[index + 1] = (Unk005909e0Block *)end;
        }
    }
    block->f28 = 0;
    block->f30 = c;
    block->f4 = ident;
    *(i64 *)&block->f18 = a;
    block->f8 = chunk->size;
    if (src != 0) {
        memcpy(chunk->data, src, size);
    }
    index++;
}
