#pragma once

#include "lb1/nu2api/nucore/common.h"

struct nupad_s;

i32 NuSoundUnk0052bb10(i32 which);
void NuSoundAddRumble(struct nupad_s *pad, f32 duration, i32 amount, f32 unk, f32 strength);
