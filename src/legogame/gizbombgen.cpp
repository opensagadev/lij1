// legogame/gizbombgen.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// saga-pc's bomb generator (legoapi/gizmos/traps/gizbombgen.h), trimmed to
// what this function proves: the active flag, a byte at 0x2a.
struct GIZBOMBGEN_s {
    unsigned char pad_00[0x2a];
    u8 flags; // 0x2a: bit 0 = active
};

// saga-pc's GIZMO (legoapi/gizmo/base/gizmo.h), trimmed to what this
// function proves: the bomb_generator pointer at 0x00.
struct GIZMO {
    GIZBOMBGEN_s *bomb_generator; // 0x00
};

// the disassembly proves the value (it ANDs 1); saga-pc's name for the bit
#define GIZBOMBGEN_FLAG_ACTIVE 1

// from saga-pc legogame/gizbombgen.cpp
extern "C" i32 GizmoBombGen_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    return gizmo->bomb_generator->flags & GIZBOMBGEN_FLAG_ACTIVE;
}
