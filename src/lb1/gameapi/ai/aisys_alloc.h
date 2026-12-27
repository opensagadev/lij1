#pragma once
// AI system bump allocator (ai/aisys/AIBugPit.cpp).

#include "lb1/nu2api/nucore/common.h"

extern "C" void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, i32 size);
