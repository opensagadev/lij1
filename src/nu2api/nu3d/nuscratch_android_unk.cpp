// nu2api/nu3d/nuscratch_android_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <stddef.h>
// GLOBAL: LEGOINDY 0x009ccb90
u8 PS2_SCRATCH_BASE[0x8000];
// GLOBAL: LEGOINDY 0x00921c00
static u8 *ps2_scratch_free = PS2_SCRATCH_BASE;

struct BGPROC_HANDLER {
    BGPROC_HANDLER *next;  // 0x0
    u32 unk4;              // 0x4
    void (*handler)(void); // 0x8
};

// GLOBAL: LEGOINDY 0x009d0bdc
extern i32 PcHandlersRunning;
// GLOBAL: LEGOINDY 0x009d0be8
extern BGPROC_HANDLER *PcFrameHandlers;
// GLOBAL: LEGOINDY 0x009d0bec
extern i32 g_unk009d0bec;
// GLOBAL: LEGOINDY 0x009d0bf0
extern i32 PcVBlankHandlersEnabled;
// GLOBAL: LEGOINDY 0x009d0bf8
extern BGPROC_HANDLER *PcVBlankHandlers;
// GLOBAL: LEGOINDY 0x009d0c24
extern volatile i32 g_unk009d0c24;

// FUNCTION: LEGOINDY 0x00520cc0
i32 BgProcRunHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    for (handler = PcFrameHandlers; handler != NULL; handler = handler->next) {
        handler->handler();
    }
    PcHandlersRunning = 0;
    return 1;
}

// FUNCTION: LEGOINDY 0x00520d00
void Unk_00520d00(void) {
}

// FUNCTION: LEGOINDY 0x00520d10
void Unk_00520d10(void) {
}

// FUNCTION: LEGOINDY 0x00520d20
void Unk_00520d20(void) {
}

// FUNCTION: LEGOINDY 0x00520d30
void Unk_00520d30(void) {
}

// FUNCTION: LEGOINDY 0x00520d40
i32 PcRunVBlankHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    ++g_unk009d0c24;
    if (PcVBlankHandlersEnabled) {
        for (handler = PcVBlankHandlers; handler != NULL; handler = handler->next) {
            handler->handler();
        }
    }
    PcHandlersRunning = 0;
    return 1;
}

// FUNCTION: LEGOINDY 0x00520da0
void Unk_00520da0(void) {
}

// FUNCTION: LEGOINDY 0x00520db0
void Unk_00520db0(void) {
}

// FUNCTION: LEGOINDY 0x00520dc0
void Unk_00520dc0(void) {
    if (PcVBlankHandlersEnabled) {
        PcRunVBlankHandlers();
    }
}

// FUNCTION: LEGOINDY 0x00520dd0
void Unk_00520dd0(void) {
    if (g_unk009d0bec) {
        BgProcRunHandlers();
    }
}

// FUNCTION: LEGOINDY 0x00520de0
void Unk_00520de0(void) {
}

// FUNCTION: LEGOINDY 0x00520df0
void Unk_00520df0(void) {
}

// FUNCTION: LEGOINDY 0x00520e00
void NuScratchReset(void) {
    ps2_scratch_free = PS2_SCRATCH_BASE;
}

// FUNCTION: LEGOINDY 0x00520e10
extern "C" void *NuScratchAlloc32(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

// FUNCTION: LEGOINDY 0x00520e40
void *NuScratchAlloc64(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

// FUNCTION: LEGOINDY 0x00520e70
void *NuScratchAlloc128(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

// FUNCTION: LEGOINDY 0x00520ea0
extern "C" void NuScratchRelease(void) {
    ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

// FUNCTION: LEGOINDY 0x00520eb0
void Unk_00520eb0(void) {
}

// FUNCTION: LEGOINDY 0x00520ec0
void Unk_00520ec0(void) {
}

// FUNCTION: LEGOINDY 0x00520ed0
void Unk_00520ed0(void) {
}

// FUNCTION: LEGOINDY 0x00520ee0
void Unk_00520ee0(void) {
}

// FUNCTION: LEGOINDY 0x00520ef0
i32 Unk_00520ef0(void) {
    return -1;
}

// FUNCTION: LEGOINDY 0x00520f00
i32 Unk_00520f00(void) {
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOINDY 0x00520f10
i32 NuDebugPadRead(FRAME_PAD *pad) {
    return GamePadReadBackend(pad, -1);
}

// FUNCTION: LEGOINDY 0x00520f20
void Unk_00520f20(void) {
}

// FUNCTION: LEGOINDY 0x00520f30
void Unk_00520f30(void) {
}

// FUNCTION: LEGOINDY 0x00520f40
void Unk_00520f40(void) {
}

// FUNCTION: LEGOINDY 0x00520f50
void Unk_00520f50(void) {
}

// FUNCTION: LEGOINDY 0x00520f60
i32 Unk_00520f60(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00520f70
void Unk_00520f70(void) {
}

// One half of a 16-byte PS2 DMA tag: the transfer words, then the two VIF
// codes.
struct DmaTagHalfPc {
    u32 word0;
    u32 word1;
};

struct DmaTagPc {
    DmaTagHalfPc transfer;
    DmaTagHalfPc vif_codes;
};

// GLOBAL: LEGOINDY 0x00921d00
extern DmaTagPc g_dmaTag00921d00;
// GLOBAL: LEGOINDY 0x009d0b90
extern u32 *g_dmaPacket009d0b90;

// FUNCTION: LEGOINDY 0x00520f80
void Unk_00520f80(void) {
}

// FUNCTION: LEGOINDY 0x00520f90
void Unk_00520f90(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x00520fa0
u32 *FUN_00520fa0(u32 *end) {
    *(u16 *)g_dmaPacket009d0b90 = (u16)((u32)((u8 *)end - (u8 *)g_dmaPacket009d0b90) / 16 - 1);
    g_dmaPacket009d0b90 = 0;
    return end;
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOINDY 0x00520fd0
u32 *FUN_00520fd0(u32 *packet, u32 vif_code0, u32 vif_code1) {
    DmaTagPc *tag = (DmaTagPc *)packet;
    DmaTagHalfPc vif_codes = {vif_code0, vif_code1};
    g_dmaPacket009d0b90 = packet;
    tag->transfer = g_dmaTag00921d00.transfer;
    tag->vif_codes = vif_codes;
    g_dmaTag00921d00.vif_codes = vif_codes;
    return packet + 4;
}

// FUNCTION: LEGOINDY 0x00521010
void Unk_00521010(void) {
}

// GLOBAL: LEGOINDY 0x009ccb78
extern i32 g_unk009ccb78;

// FUNCTION: LEGOINDY 0x00521020
i32 Unk_00521020(void) {
    return g_unk009ccb78;
}

// FUNCTION: LEGOINDY 0x00521030
void Unk_00521030(void) {
}

// FUNCTION: LEGOINDY 0x00521040
i32 Unk_00521040(void) {
    return 0;
}

// GLOBAL: LEGOINDY 0x009d0c14
extern i32 g_unk009d0c14;

// FUNCTION: LEGOINDY 0x00521050
void Unk_00521050(void) {
    g_unk009d0c14 = 1;
}

// GLOBAL: LEGOINDY 0x009d0b98
extern NUMTX g_unk009d0b98;

// FUNCTION: LEGOINDY 0x00521060
void Unk_00521060(NUVEC *out, NUVEC *in) {
    out->x = in->z * g_unk009d0b98.m20 + (in->x * g_unk009d0b98.m00 + in->y * g_unk009d0b98.m10) + g_unk009d0b98.m30;
    out->y = in->z * g_unk009d0b98.m21 + (in->x * g_unk009d0b98.m01 + in->y * g_unk009d0b98.m11) + g_unk009d0b98.m31;
    out->z = in->z * g_unk009d0b98.m22 + (in->x * g_unk009d0b98.m02 + in->y * g_unk009d0b98.m12) + g_unk009d0b98.m32;
}

// FUNCTION: LEGOINDY 0x005210e0
i32 Unk_005210e0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005210f0
i32 Unk_005210f0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521100
void Unk_00521100(void) {
}

// FUNCTION: LEGOINDY 0x00521110
void Unk_00521110(void) {
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOINDY 0x00521120
i32 NuPs2ApplyDeadZone(i32 v, i32 deadrng) {
    i32 dx;

    v -= 128;
    if (v > deadrng) {
        dx = (v - deadrng) * 127 / (127 - deadrng);
    } else if (v < -deadrng) {
        dx = (v + deadrng) * 127 / (127 - deadrng);
    } else {
        dx = 0;
    }
    return dx;
}

// FUNCTION: LEGOINDY 0x00521160
i32 Unk_00521160(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00521170
i32 Unk_00521170(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00521180
void Unk_00521180(void) {
}

// FUNCTION: LEGOINDY 0x00521190
void Unk_00521190(void) {
}

// FUNCTION: LEGOINDY 0x005211a0
i32 Unk_005211a0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005211b0
i32 Unk_005211b0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005211c0
i32 Unk_005211c0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005211d0
i32 Unk_005211d0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005211e0
i32 Unk_005211e0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005211f0
void Unk_005211f0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOINDY 0x00521200
extern "C" i32 fun_lb1x006decf0(i32 *value) {
    *value = 0;
    return 0;
}
