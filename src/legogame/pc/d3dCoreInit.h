#pragma once

#include "lb1/nu2api/nucore/common.h"
#include <d3d9.h>

// The whole CD3DCore layout as its constructor writes it.
struct CD3DCoreInit {
    u32 f0;
    u32 d3d;               // 0x004
    u32 device;            // 0x008
    i32 adapter;           // 0x00c
    u8 caps[0x130];        // 0x010
    u8 parameters[0x38];   // 0x140
    D3DVIEWPORT9 viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;
    u8 identifier[0x44c]; // 0x1ac
    u32 device_type;      // 0x5f8
    u32 creation_flags;   // 0x5fc
    u8 f600;
    u32 present_result;          // 0x604
    D3DDISPLAYMODE desktop_mode; // 0x608
    u32 mode_count;              // 0x618
    void *modes;                 // 0x61c
    u32 current_mode;            // 0x620
    u32 aspect_mode;             // 0x624
    f32 aspect;                  // 0x628
    u32 aspect_mode2;            // 0x62c
    f32 aspect2;                 // 0x630
    u8 f634;
    u32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    u32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    u32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    u32 f744;
    u32 f748;
    u32 f74c;
    u8 f750;
    u8 f751;

    CD3DCoreInit();
    ~CD3DCoreInit();
};

extern CD3DCoreInit g_d3dCoreGrab; // defined in windows.cpp
