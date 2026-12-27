#pragma once

#include "lb1/nu2api/nucore/common.h"

extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);
