#pragma once

#include "lb1/nu2api/nucore/common.h"

typedef struct nunativetex_s {
    i32 width;
    i32 height;
    u8 checksum[16];
    i32 ref_count;
    void *image_data;
    u32 size;
    i32 platform;
} NUNATIVETEX;
