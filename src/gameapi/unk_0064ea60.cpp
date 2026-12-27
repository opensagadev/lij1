// gameapi/unk_0064ea60.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
// The movie player's state (set here, read by the per-frame callback).
// GLOBAL: LEGOINDY 0x00ad4a78
extern f32 g_unk00ad4a78;
// GLOBAL: LEGOINDY 0x00ad4a7c
extern i32 g_unk00ad4a7c;
extern i32 (*g_unk00ad4a80)(void);
// GLOBAL: LEGOINDY 0x00ad4a88
extern f32 g_unk00ad4a88;

#include "lb1/gameapi/gamepads_unk.h"
// GLOBAL: LEGOINDY 0x00aab308
extern i32 Paused;

struct MovieFrameData {
    f32 frame_time;
    i32 paused;
    char **pads;
    i32 controller_count;
};

struct GameThingslb1x004afd60 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void ProcessThings(void *p);
};

// GLOBAL: LEGOINDY 0x00ad4a74
extern GameThingslb1x004afd60 *g_unk00ad4a74;

// FUNCTION: LEGOINDY 0x0064ea60
i32 FUN_0064ea60(void) {
    char *pads[2];
    i32 skipped = 0;
    MovieFrameData frame;

    if (g_unk00ad4a80 != 0 && g_unk00ad4a80() != 0 && g_unk00ad4a78 >= (f64)0.2f) {
        skipped = 1;
        g_unk00ad4a7c = 1;
    }
    pads[0] = (char *)GamePad[0].bound_pad;
    pads[1] = (char *)GamePad[1].bound_pad;
    frame.frame_time = g_unk00ad4a88;
    frame.paused = Paused;
    frame.pads = pads;
    frame.controller_count = 2;
    g_unk00ad4a74->ProcessThings(&frame);
    g_unk00ad4a78 = g_unk00ad4a88 + g_unk00ad4a78;
    return skipped;
}

struct Unk0064f750Vec4 {
    f32 x, y, z, w;

    Unk0064f750Vec4 &operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    Unk0064f750Vec4 &operator/=(f32 s);
};

// FUNCTION: LEGOINDY 0x0064f750
Unk0064f750Vec4 &Unk0064f750Vec4::operator/=(f32 s) {
    return *this *= 1.0f / s;
}
