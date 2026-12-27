#pragma once

#include "lb1/nu2api/nucore/common.h"

#ifdef __cplusplus
extern "C" f32 NuFsqrt(f32 f);
extern "C" float NuFmod(float a, float b);
#else
f32 NuFsqrt(f32 f);
#endif
