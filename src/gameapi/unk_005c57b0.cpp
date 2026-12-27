// gameapi/unk_005c57b0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/ai/aisys_alloc.h"

struct Unklb1x_5e2_2c0Inner {
    i32 id;
    char pad[8];
    u8 b0c;
    u8 b0d;
};

struct Unklb1x_5e2_2c0 {
    char pad0[0x3ec];
    i32 f3ec;
    u8 f3f0;
    char pad1[0x15d0 - 0x3f1];
    Unklb1x_5e2_2c0Inner *inner;
};

struct Unk5e2220Entry {
    i32 id;

    union {
        char pad[8];
        i32 target;
    };

    u8 b0c;
    u8 b0d;
    char pad0e[6];
};

struct Unk5c58f0Table {
    i16 f0;
    i16 count;
    Unk5e2220Entry *entries;
};

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

struct Unk5e20e0Buf {
    u16 count;
    void *data;
};

// FUNCTION: LEGOINDY 0x005c57b0
Unk5e20e0Buf *FUN_005c57b0(void *cursor, void *end, i32 n) {
    Unk5e20e0Buf *b = 0;
    if (n != 0) {
        b = (Unk5e20e0Buf *)AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, 8);
        if (b != 0) {
            b->data = AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, n * 20);
            if (b->data != 0) {
                b->count = (u16)n;
            }
        }
    }
    return b;
}

#include <string.h>

struct Unk5e2130Buf {
    unsigned short pad0;
    short count;
    void *data;
};

extern void (*g_unk00ac9434)(void *);
struct WORLDINFO_s;

// FUNCTION: LEGOINDY 0x005c5800
void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b) {
    if (b != 0) {
        if (b->count != 0) {
            memset(b->data, 0, b->count * 20);
            b->count = 0;
        }
        if (g_unk00ac9434 != 0) {
            g_unk00ac9434(ctx);
        }
    }
}

// FUNCTION: LEGOINDY 0x005c5850
Unk5e2220Entry *FUN_005c5850(Unk5c58f0Table *t, i32 id, u8 b, i32 c, u8 d) {
    Unk5e2220Entry *helper = NULL;
    if (t != NULL) {
        if (t->count < t->f0 && id != 0) {
            Unk5e2220Entry *existing = t->entries;
            i32 index;
            for (index = 0; index < t->count; ++index, ++existing) {
                if (existing->id == id && d == existing->b0d && c == existing->target) {
                    if (existing->b0c != b) {
                        existing->b0c = 0xff;
                    }
                    return existing;
                }
            }
            helper = &t->entries[t->count];
            t->count++;
            helper->id = id;
            helper->b0c = b;
            helper->target = c;
            helper->b0d = d;
        }
    }
    return helper;
}

// FUNCTION: LEGOINDY 0x005c58f0
Unk5e2220Entry *FUN_005c58f0(Unk5c58f0Table *t, Unklb1x_5e2_2c0 *p, i32 id, u8 a, u8 b, Unk5e2220Cb cb) {
    if (id == 0 && p != 0) {
        id = p->f3ec;
        a = p->f3f0;
    }
    if (t != 0 && id != 0) {
        Unk5e2220Entry *e = t->entries;
        for (i32 i = 0; i < t->count; i++, e++) {
            if (e->id == id && (e->b0c == 0xff || e->b0c == a) && b == e->b0d) {
                if (cb == 0 || !cb(e, p, id, a, b)) {
                    return e;
                }
            }
        }
    }
    return 0;
}
