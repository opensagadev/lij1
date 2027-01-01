// nu2api/nu3d/nuscratch_android_unk.cpp: ported from lb1.
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
u8 PS2_SCRATCH_BASE[0x4000];
static u8 *ps2_scratch_free = PS2_SCRATCH_BASE;

struct BGPROC_HANDLER {
    BGPROC_HANDLER *next;  // 0x0
    u32 unk4;              // 0x4
    void (*handler)(void); // 0x8
};

extern i32 PcHandlersRunning;
extern BGPROC_HANDLER *PcFrameHandlers;
extern i32 g_unk009d0bec;
extern i32 PcVBlankHandlersEnabled;
extern BGPROC_HANDLER *PcVBlankHandlers;
extern volatile i32 g_unk009d0c24;

i32 BgProcRunHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    for (handler = PcFrameHandlers; handler != NULL; handler = handler->next) {
        handler->handler();
    }
    PcHandlersRunning = 0;
    return 1;
}

void Unk_00520d00(void) {
}

void Unk_00520d10(void) {
}

void Unk_00520d20(void) {
}

void Unk_00520d30(void) {
}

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

void Unk_00520da0(void) {
}

void Unk_00520db0(void) {
}

void Unk_00520dc0(void) {
    if (PcVBlankHandlersEnabled) {
        PcRunVBlankHandlers();
    }
}

void Unk_00520dd0(void) {
    if (g_unk009d0bec) {
        BgProcRunHandlers();
    }
}

void Unk_00520de0(void) {
}

void Unk_00520df0(void) {
}

void NuScratchReset(void) {
    ps2_scratch_free = PS2_SCRATCH_BASE;
}

extern "C" void *NuScratchAlloc32(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

void *NuScratchAlloc64(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

void *NuScratchAlloc128(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

extern "C" void NuScratchRelease(void) {
    ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

extern "C" i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

void Unk_00520eb0(void) {
}

void Unk_00520ec0(void) {
}

void Unk_00520ed0(void) {
}

void Unk_00520ee0(void) {
}

i32 Unk_00520ef0(void) {
    return -1;
}

i32 Unk_00520f00(void) {
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
i32 NuDebugPadRead(FRAME_PAD *pad) {
    return GamePadReadBackend(pad, -1);
}

void Unk_00520f20(void) {
}

void Unk_00520f30(void) {
}

void Unk_00520f40(void) {
}

void Unk_00520f50(void) {
}

i32 Unk_00520f60(void) {
    return 0;
}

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

extern DmaTagPc g_dmaTag00921d00;
extern u32 *g_dmaPacket009d0b90;

void Unk_00520f80(void) {
}

void Unk_00520f90(void) {
}

// name is a pairing hint (saga-pc-guess): verify
u32 *FUN_00520fa0(u32 *end) {
    *(u16 *)g_dmaPacket009d0b90 = (u16)((u32)((u8 *)end - (u8 *)g_dmaPacket009d0b90) / 16 - 1);
    g_dmaPacket009d0b90 = 0;
    return end;
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
u32 *FUN_00520fd0(u32 *packet, u32 vif_code0, u32 vif_code1) {
    DmaTagPc *tag = (DmaTagPc *)packet;
    DmaTagHalfPc vif_codes = {vif_code0, vif_code1};
    g_dmaPacket009d0b90 = packet;
    tag->transfer = g_dmaTag00921d00.transfer;
    tag->vif_codes = vif_codes;
    g_dmaTag00921d00.vif_codes = vif_codes;
    return packet + 4;
}

void Unk_00521010(void) {
}

extern i32 g_unk009ccb78;

i32 Unk_00521020(void) {
    return g_unk009ccb78;
}

void Unk_00521030(void) {
}

i32 Unk_00521040(void) {
    return 0;
}

extern i32 g_unk009d0c14;

void Unk_00521050(void) {
    g_unk009d0c14 = 1;
}

extern NUMTX g_unk009d0b98;

void Unk_00521060(NUVEC *out, NUVEC *in) {
    out->x = in->z * g_unk009d0b98.m20 + (in->x * g_unk009d0b98.m00 + in->y * g_unk009d0b98.m10) + g_unk009d0b98.m30;
    out->y = in->z * g_unk009d0b98.m21 + (in->x * g_unk009d0b98.m01 + in->y * g_unk009d0b98.m11) + g_unk009d0b98.m31;
    out->z = in->z * g_unk009d0b98.m22 + (in->x * g_unk009d0b98.m02 + in->y * g_unk009d0b98.m12) + g_unk009d0b98.m32;
}

i32 Unk_005210e0(void) {
    return 0;
}

i32 Unk_005210f0(void) {
    return 0;
}

void Unk_00521100(void) {
}

void Unk_00521110(void) {
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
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

i32 Unk_00521160(void) {
    return 1;
}

i32 Unk_00521170(void) {
    return 1;
}

void Unk_00521180(void) {
}

void Unk_00521190(void) {
}

i32 Unk_005211a0(void) {
    return 0;
}

i32 Unk_005211b0(void) {
    return 0;
}

i32 Unk_005211c0(void) {
    return 0;
}

i32 Unk_005211d0(void) {
    return 0;
}

i32 Unk_005211e0(void) {
    return 0;
}

void Unk_005211f0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
extern "C" i32 fun_lb1x006decf0(i32 *value) {
    *value = 0;
    return 0;
}

struct PCStringEntry {
    i32 id;          // 0x00
    const char *str; // 0x04
};

extern PCStringEntry g_pcStrings_default[39];
i32 NuLanguageGet(void);
extern PCStringEntry g_pcStrings_lang3[39];
extern PCStringEntry g_pcStrings_lang5[39];
extern PCStringEntry g_pcStrings_lang4[39];
extern PCStringEntry g_pcStrings_lang7[39];
extern PCStringEntry g_pcStrings_lang6[39];
extern PCStringEntry g_pcStrings_lang10[39];
extern const char *g_pcStringTable[38];
extern i32 g_pcStringsInit;

// from lb1 nu2api/nu3d/unk_00528c90.cpp
void PCInitStrings(void) {
    PCStringEntry *e = g_pcStrings_default;

    switch (NuLanguageGet()) {
        case 3:
            e = g_pcStrings_lang3;
            break;
        case 5:
            e = g_pcStrings_lang5;
            break;
        case 4:
            e = g_pcStrings_lang4;
            break;
        case 7:
            e = g_pcStrings_lang7;
            break;
        case 6:
            e = g_pcStrings_lang6;
            break;
        case 10:
            e = g_pcStrings_lang10;
            break;
    }
    memset(g_pcStringTable, 0, sizeof(g_pcStringTable));
    while (e->str != 0) {
        g_pcStringTable[e->id] = e->str;
        e++;
    }
    g_pcStringsInit = 1;
}

// from lb1 nu2api/nu3d/unk_00528cb0.cpp
void Unk_00521350(void) {
}

// from lb1 nu2api/nu3d/unk_00528cb0.cpp
void Unk_00521360(void) {
}

struct Unk_00521390_s {
    u8 unk_00[0x438];
    u8 value; // 0x438
    u8 Get();
};
