// nu2api/nufile/nufile_unk.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nufile/nufile.cpp (saga): the typed readers over NuFileRead. PC
// order is float, int, uint, short, ushort, char, uchar, wchar; the twins
// (int/uint, short/ushort) compile identically, so which is which follows
// that grouping, not the code.

#include "lb1/nu2api/nucore/common.h"

int NuFileRead(int file, void *dst, int size);

// FUNCTION: LEGOINDY 0x006b5770
f32 NuFileReadFloat(int file) {
    f32 value;
    NuFileRead(file, &value, sizeof(f32));
    return value;
}

// FUNCTION: LEGOINDY 0x006b5790
i32 NuFileReadInt(int file) {
    i32 value;
    NuFileRead(file, &value, sizeof(i32));
    return value;
}

typedef i32 NUFILE;

// FUNCTION: LEGOINDY 0x006b57b0
u32 NuFileReadUnsignedInt(NUFILE file) {
    u32 value;
    NuFileRead(file, &value, sizeof(u32));
    return value;
}

// FUNCTION: LEGOINDY 0x006b57d0
u16 NuFileReadUnsignedShort(NUFILE file) {
    u16 value;
    NuFileRead(file, &value, sizeof(u16));
    return value;
}

// FUNCTION: LEGOINDY 0x006b57f0
i16 NuFileReadShort(NUFILE file) {
    i16 value;
    NuFileRead(file, &value, sizeof(i16));
    return value;
}

// FUNCTION: LEGOINDY 0x006b5810
u8 Unk_006b5810(int file) {
    u8 value = 0;
    NuFileRead(file, &value, sizeof(u8));
    return value;
}

// FUNCTION: LEGOINDY 0x006b5830
u8 NuFileReadUnsignedChar(int file) {
    u8 value = 0;
    NuFileRead(file, &value, sizeof(u8));
    return value;
}
