
#pragma once

#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nuvec.h"

typedef struct nucamera_s { // size 0x6c
    NUMTX mtx;              // 0x00
    f32 fov;                // 0x40
    f32 unknown_44;         // 0x44
    f32 aspect;             // 0x48
    f32 near_clip;          // 0x4c
    f32 far_clip;           // 0x50
    f32 near_clip_override; // 0x54 [likely]
    f32 far_clip_override;  // 0x58 [likely: DrawGameObjects caps it per frame]
    f32 portal_nearclip;    // 0x5c
    NUVEC scale;            // 0x60
} NUCAMERA;
