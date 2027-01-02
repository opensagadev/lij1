#pragma once

#include "nu2api/nucore/nuvumtx.h"
#include "nu2api/nucore/nuvuvectype.h"

#ifdef __cplusplus
// 247 objects of the game start their .data with these seven constants, and their constructors are what keeps the
// VuVecSet copy of each. Instantiate them only in a compiland that owns a native copy.
#define SAGA_DEFINE_VUVEC_CONSTANTS()                                                                                                      \
    static const VuVec VuVec_X(1, 0, 0, 1);                                                                                                \
    static const VuVec VuVec_Y(0, 1, 0, 1);                                                                                                \
    static const VuVec VuVec_Z(0, 0, 1, 1);                                                                                                \
    static const VuVec VuVec_Up(0, 1, 0, 1);                                                                                               \
    static const VuVec VuVec_Down(0, -1, 0, 1);                                                                                            \
    static const VuVec VuVec_Zero(0, 0, 0, 1);                                                                                             \
    static const VuMtx VuMtx_Identity(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1);
#else
// In C the same seven are plain initialised data.
#define SAGA_DEFINE_VUVEC_CONSTANTS()                                                                                                      \
    static NUVEC4 VuVec_X = {1, 0, 0, 1};                                                                                                  \
    static NUVEC4 VuVec_Y = {0, 1, 0, 1};                                                                                                  \
    static NUVEC4 VuVec_Z = {0, 0, 1, 1};                                                                                                  \
    static NUVEC4 VuVec_Up = {0, 1, 0, 1};                                                                                                 \
    static NUVEC4 VuVec_Down = {0, -1, 0, 1};                                                                                              \
    static NUVEC4 VuVec_Zero = {0, 0, 0, 1};                                                                                               \
    static NUMTX VuMtx_Identity = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
#endif
