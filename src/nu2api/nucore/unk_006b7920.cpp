// nu2api/nucore/unk_006b7920.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/common.h"
#include <string.h>

void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len, i32 pre_pad);

// FUNCTION: LEGOINDY 0x006b7950
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, 0);
}

// FUNCTION: LEGOINDY 0x006b7920
void *NuFilePakLoadKey(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, key, key_len, 0);
}

// FUNCTION: LEGOINDY 0x006b7980
void *NuFilePakLoadPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, i32 pre_pad) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, pre_pad);
}
