// gameapi/unk_0064ea60.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// The movie player's state (set here, read by the per-frame callback).
extern f32 g_unk00ad4a78;
extern i32 g_unk00ad4a7c;
extern i32 (*g_unk00ad4a80)(void);
extern f32 g_unk00ad4a88;

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/nucore/nustring.h"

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

extern GameThingslb1x004afd60 *g_sfxThingManager;

i32 FUN_0064ea60(void) {
    char *pads[2];
    i32 skipped = 0;
    MovieFrameData frame;

    if (g_unk00ad4a80 != 0 && g_unk00ad4a80() != 0 && g_unk00ad4a78 >= (f64)0.2f) {
        skipped = 1;
        g_unk00ad4a7c = 1;
    }
    pads[0] = (char *)GamePadStorage[0].bound_pad;
    pads[1] = (char *)GamePadStorage[1].bound_pad;
    frame.frame_time = g_unk00ad4a88;
    frame.paused = Paused;
    frame.pads = pads;
    frame.controller_count = 2;
    g_sfxThingManager->ProcessThings(&frame);
    g_unk00ad4a78 = g_unk00ad4a88 + g_unk00ad4a78;
    return skipped;
}

extern i32 g_unk00ad2a44;
void FUN_006748a0(const char *name, char *bik, char *sub);
extern i32 g_unk00a96070;
extern i32 g_unk00a28b4c;
void NuSoundMgrUnk00536140();
void NuSound3Update();
extern f32 g_unk00ad2a40;
extern i32 (*g_unk00ad2a48)(void);
extern f32 g_unk00ad2a4c;
i32 FUN_005a39b0(void);
i32 NuFmvPlayV(i32 option, ...);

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

struct Unk_0064ed20_s {
    u8 unk_00[0x4ac];
    u8 value; // 0x4ac
    u8 Get();
};

u8 Unk_0064ed20_s::Get() {
    return value;
}

Unk0064f750Vec4 &Unk0064f750Vec4::operator/=(f32 s) {
    return *this *= 1.0f / s;
}
