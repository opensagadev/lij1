// nu2api/nufile/nufile_unk.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nufile/nufile.cpp (saga): the typed readers over NuFileRead. PC
// order is float, int, uint, short, ushort, char, uchar, wchar; the twins
// (int/uint, short/ushort) compile identically, so which is which follows
// that grouping, not the code.

#include "lb1/nu2api/nucore/common.h"

extern "C" int NuFileRead(int file, void *dst, int size);

f32 NuFileReadFloat(int file) {
    f32 value;
    NuFileRead(file, &value, sizeof(f32));
    return value;
}

i32 NuFileReadInt(int file) {
    i32 value;
    NuFileRead(file, &value, sizeof(i32));
    return value;
}

typedef i32 NUFILE;

u32 NuFileReadUnsignedInt(NUFILE file) {
    u32 value;
    NuFileRead(file, &value, sizeof(u32));
    return value;
}

u16 NuFileReadUnsignedShort(NUFILE file) {
    u16 value;
    NuFileRead(file, &value, sizeof(u16));
    return value;
}

i16 NuFileReadShort(NUFILE file) {
    i16 value;
    NuFileRead(file, &value, sizeof(i16));
    return value;
}

u8 Unk_006b5810(int file) {
    u8 value = 0;
    NuFileRead(file, &value, sizeof(u8));
    return value;
}

u8 NuFileReadUnsignedChar(int file) {
    u8 value = 0;
    NuFileRead(file, &value, sizeof(u8));
    return value;
}
