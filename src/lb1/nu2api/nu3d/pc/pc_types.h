#pragma once

#include "lb1/nu2api/nucore/common.h"

class CD3DCoreGrab {
  public:
    u8 pad_0x0[0x1];
    void FUN_00523480();
    void FUN_00523b40(const void *vp);
    void FUN_00526530();
    i32 SaveBackBufferAsBMPInMemory(i32 width, i32 height, u8 **bitmap);
    void FUN_005235b0();
    void FUN_lb1x0052b0e0(char flag);
    void FUN_00523ee0(char a, char b, i32 mode);
};

typedef float f32;
