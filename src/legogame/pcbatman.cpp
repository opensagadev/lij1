// legogame/pcbatman.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/misc/buffers.h"
#include "legoapi/core/input/gamepads.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    i32 SUPERBUFFERSIZE = 0x09600000;
    VARIPTR original_permbuffer_base = {0};
}

/* Allocates the permanent arena (InitOnce does the same inline). */
extern "C" void fun_004010c0(void) {
    permbuffer_base.void_ptr = NuAlloc(SUPERBUFFERSIZE, ".\\pcbatman.cpp", 0x6d);
    superbuffer_end.addr = permbuffer_base.addr + (u32)SUPERBUFFERSIZE;
    original_permbuffer_base = permbuffer_base;
}
