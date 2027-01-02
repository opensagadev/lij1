// legogame/pcbatman.cpp: ported from saga-pc.
#include <new>
#include "legoapi/misc/buffers.h"
#include "legoapi/core/input/gamepads.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk0090546c = 1;
i32 g_unk00905470 = 0x140000;
char *g_unk00905474 = "stuff\\pc_bits.gsc";
i32 g_unk00905478 = 1;
i32 CHARACTERBUFFERSIZE = 0x2800000;
char *g_unk0090555c[5] = {"GAME.DAT", "RAIDERS.DAT", "TEMPLE.DAT", "CRUSADE.DAT"};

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
