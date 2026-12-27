// legogame/game.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// The u16 MakeSaveHash returns, at 0x9ad3c4 in the zeroed part of .data.
// Its identity is unproven: saga-pc's MakeSaveHash returns a field of the
// Game global, and whether this game's global at this address is that is
// open - the bytes prove only a u16 here. The name is the pairing's; the
// global takes the repo's unknown-name form.
static u16 g_unk009ad3c4 = 0;

// from saga-pc legogame/game.cpp; not static, as there nothing references
// it here and a static would never be emitted
i32 MakeSaveHash(void) {
    return g_unk009ad3c4;
}
