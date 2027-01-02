#pragma once

#include "lb1/nu2api/nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
    void *memset(void *, int, unsigned int);
    void *memcpy(void *, const void *, unsigned int);
    void PCByteCopy(void *destination, const void *source, u32 count);
#ifdef __cplusplus
}
#endif
