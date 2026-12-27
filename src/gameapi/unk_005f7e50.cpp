// gameapi/unk_005f7e50.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f7e50
i32 Hint_CurrentId(void) {
    return hintsys.active_hint != NULL ? hintsys.active_hint->id : -1;
}

// FUNCTION: LEGOINDY 0x005f7e70
HINT *Hint_FindHint(i32 id) {
    HINT *h;
    if (id != -1) {
        h = hintsys.hints;
        if (h != NULL) {
            while (h->id != -1) {
                if (h->id == id) {
                    return h;
                }
                h++;
            }
        }
    }
    return NULL;
}

// GLOBAL: LEGOINDY 0x00acce9c
extern HINT *g_unk00acce9c;
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;

// FUNCTION: LEGOINDY 0x005f7eb0
i32 Hint_isAvailable(i32 id) {
    HINT *h;
    if (g_unk00acce9c == NULL || g_unk00acce9c->id != id) {
        if (id >= 0 && TTab[id] != NULL) {
            h = Hint_FindHint(id);
            if (h != NULL && h->unknown_15[1] == 0 && !(h->cooldown > 0.0f)) {
                return 1;
            }
        }
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00acce98
extern i32 g_unk00acce98;

// FUNCTION: LEGOINDY 0x005f7f00
u32 Hint_isComplete(i32 id) {
    if (g_unk00acce98 != 0) {
        HINT *h = Hint_FindHint(id);
        if (h != NULL) {
            return ((u8 *)h)[0x16];
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005f7f30
unsigned int Unk_GetByte16_005f7f30(const unsigned char *p) {
    return p[0x16];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f7f40
extern "C" void HintSys_Dismiss(void) {
    hintsys.state = 2;
    hintsys.display_elapsed = 0.0f;
    hintsys.active_hint = NULL;
}

// from saga-pc legoapi/hint.cpp
// GLOBAL: LEGOINDY 0x00acce94
extern void *g_unk00acce94;
// GLOBAL: LEGOINDY 0x00accea8
extern i32 g_unk00acce98, g_unk00accea4, g_unk00accea8;
// GLOBAL: LEGOINDY 0x00accea1
extern u8 g_unk00accea1;
// GLOBAL: LEGOINDY 0x00acceac
extern f32 g_unk00acceac;

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f7f60
void RegisterWithHintSys(void (*draw_fn)(HINT *, i32), HINT *hints, u32 *save_bits, i32 save_word_count) {
    hintsys.display_elapsed = 0.0f;
    hintsys.draw_fn = draw_fn;
    hintsys.hints = hints;
    hintsys.save_bits = save_bits;
    hintsys.save_word_count = save_word_count;
    hintsys.state = 2;
    hintsys.active_hint = NULL;
}

// FUNCTION: LEGOINDY 0x005f7fa0
void Hint_CancelCurrent(void) {
    HINT *hint = hintsys.active_hint;
    if (hint != NULL) {
        if (hint->display_duration != 0.0f && (f64)hint->display_duration - 0.5 > hintsys.display_elapsed) {
            hintsys.display_elapsed = (f32)((f64)hint->display_duration - 0.5);
        }
        hint->cooldown = 0.0f;
    }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f7fe0
void Hint_Reset(void) {
    HINT *hint = hintsys.hints;
    if (hint == NULL) {
        return;
    }
    while (hint->id != -1) {
        hint->cooldown = 0.0f;
        ++hint;
    }
    hintsys.display_elapsed = 0.0f;
    hintsys.state = 2;
    hintsys.alpha = 0.0f;
    hintsys.active_hint = NULL;
}

struct HintEnt005f8060 {
    i16 id;
    char pad2[0x12];
    i16 f14;
    u8 f16;
    char pad17[5];
};

// FUNCTION: LEGOINDY 0x005f8020
void Hint_ResetHint(i32 hint_id, i32 reset_completed) {
    HintEnt005f8060 *hint = (HintEnt005f8060 *)g_unk00acce98;
    if (hint == 0) {
        return;
    }
    while (hint->id != -1) {
        if (hint->id == hint_id) {
            if (reset_completed == 1) {
                hint->f16 = 0;
            }
            g_unk00acceac = 0.0f;
            return;
        }
        ++hint;
    }
}

// FUNCTION: LEGOINDY 0x005f8060
void Unk_005f8060() {
    HintEnt005f8060 *e = (HintEnt005f8060 *)g_unk00acce98;
    g_unk009c3080 = 0;
    g_unk009c307c = 0;
    if (e != 0) {
        while (e->id != -1) {
            e->f16 = 0;
            e->f14 = 0;
            e++;
        }
    }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f80e0
extern "C" void Hint_SaveBits(i32 index, i32 set) {
    i32 word = index / 32;
    if (word < hintsys.save_word_count) {
        if (set == 1) {
            hintsys.save_bits[word] |= 1 << (index & 31);
        } else {
            hintsys.save_bits[word] &= ~(1 << (index & 31));
        }
    }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f8120
void Hint_SaveGameState(HINT *hint) {
    HINT *candidate;
    i32 index;
    if (hintsys.hints == NULL || hintsys.save_bits == NULL) {
        return;
    }
    for (candidate = hintsys.hints, index = 0; candidate->id != -1; ++candidate, ++index) {
        if ((u16)candidate->id == (u16)hint->id) {
            if (index / 32 < hintsys.save_word_count) {
                hintsys.save_bits[index / 32] |= 1u << (index & 31);
            }
            return;
        }
    }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f8190
void Hint_SaveAllGameState(void) {
    HINT *hint = hintsys.hints;
    i32 index;
    if (hint == NULL || hintsys.save_bits == NULL) {
        return;
    }
    for (index = 0; hint->id != -1; ++hint, ++index) {
        if (((u8 *)hint)[0x16]) {
            Hint_SaveBits(index, 1);
        } else {
            Hint_SaveBits(index, 0);
        }
    }
}

// FUNCTION: LEGOINDY 0x005f8210
void Unk_005f8210() {
    HintEnt005f8060 *e = (HintEnt005f8060 *)g_unk00acce98;
    if (e != 0 && g_unk00accea4 != 0) {
        i32 i = 0;
        while (e->id != -1) {
            i32 word = i / 32;
            if (word >= g_unk00accea8) {
                break;
            }
            e->f16 = (((u32 *)g_unk00accea4)[word] & (1 << (i % 32))) != 0;
            e++;
            i++;
        }
    }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f8280
void Hint_Draw(i32 viewport) {
    if (hintsys.active_hint != NULL && g_unk00acce94 != NULL) {
        ((void (*)(HINT *, i32))g_unk00acce94)(hintsys.active_hint, viewport);
    }
}

void Hint_SetHint(HINT *, i32, i32);

HINT *Hint_FindHint(i32);
// GLOBAL: LEGOINDY 0x00a90268
extern char **TTab;
// GLOBAL: LEGOINDY 0x00acceb0
extern float g_HintFloat_00acceb0;

// FUNCTION: LEGOINDY 0x005f82a0
void Unk_ClearHintFloat_005f82a0(void) {
    g_HintFloat_00acceb0 = 0.0f;
}

struct Unk5f82b0Hint {
    char pad0[2];
    u8 flags;
    char pad3[0x9];
    f32 repeat_delay;
    char pad10[4];
    u16 count;
    u8 completed;
    char pad17;
    f32 cooldown;
};

// GLOBAL: LEGOINDY 0x00acceb0
extern f32 g_unk00acceb0;

struct Sellb1x005d5150 {
    char pad0[2];
    char kind;
    char pad1;
    void *p;
};

// write it here

// FUNCTION: LEGOINDY 0x005f82b0
void Hint_SetHint(Unk5f82b0Hint *h, i32 force, i32 arg3) {
    if (g_unk00acce9c != NULL && (Unk5f82b0Hint *)g_unk00acce9c == h) {
        return;
    }
    if (h != NULL) {
        if (force == 0) {
            if (h->completed != 0 && arg3 == 0) {
                return;
            }
            if (h->cooldown > 0.0f) {
                return;
            }
        }
        g_unk00acceb0 = g_unk00acceac = 0.0f;
    } else {
        g_unk00acce9c = NULL;
        return;
    }
    g_unk00acce9c = (HINT *)h;
    if (force == 0) {
        h->count += 1;
        if (h->flags & 1) {
            h->completed = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
    i32 r;
    do {
        r = qrand() / 0x4000;
    } while (r == g_unk00accea1);
    g_unk00accea1 = (u8)r;
    g_unk00acceb0 = 0.0f;
    h->cooldown = h->repeat_delay;
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOINDY 0x005f8370
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
    HINT *hint;
    if (hintsys.active_hint != NULL && hintsys.active_hint->id == hint_id) {
        return;
    }
    if (hint_id < 0 || TTab[hint_id] == NULL) {
        hintsys.active_hint = NULL;
        return;
    }
    hint = Hint_FindHint(hint_id);
    if (hint != NULL) {
        Hint_SetHint(hint, force, allow_completed);
    }
}

struct Unk005f8400View {
    char pad[0x14];
    u16 f14;
    u8 f16;
};

// FUNCTION: LEGOINDY 0x005f83c0
void Hint_SetComplete(i32 id) {
    if (id != -1) {
        Unk005f8400View *h = (Unk005f8400View *)Hint_FindHint(id);
        if (h != NULL && h->f16 == 0 && h->f14 != 0) {
            h->f16 = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
}

// FUNCTION: LEGOINDY 0x005f8400
void Unk_005f8400(Unk005f8400View *h) {
    if (h != NULL && h->f16 == 0 && h->f14 != 0) {
        h->f16 = 1;
        Hint_SaveGameState((HINT *)h);
    }
}
