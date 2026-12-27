// legoapi/fade.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// The name is saga-pc's, and it has two SetFades: the inline setter here
// (legoapi_types.h: `fade = value`) and an out-of-line two-argument one in
// fade.cpp. LIJ1's 0x491970 is the setter - thiscall, one f32 argument, a
// store to +0x04, no return value. The full class (FadeSystem : FADEINFO_s,
// 0x2c bytes there) is unproven for LIJ1 until more of it is matched.
class FadeSystem {
  public:
    void SetFade(f32 value);

    unsigned char pad_00[0x4];
    f32 fade; // 0x04
};

void FadeSystem::SetFade(f32 value) {
    fade = value;
}
