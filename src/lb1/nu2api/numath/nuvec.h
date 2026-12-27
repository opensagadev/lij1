#pragma once
// Layout from saga's src/nu2api/numath/nuvec.h.

#include "lb1/nu2api/nucore/common.h"

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

#ifdef __cplusplus
extern "C"
#endif
    f32
    NuVecMag(NUVEC *v);
