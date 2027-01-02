#pragma once

// The defaults of the hub's map. Each compiland that saw this header has its own copy of the two values.

#include "lb1/nu2api/nucore/common.h"

static const f32 WORLDMAP_ZOOM_MAX = 0.75f;
static const f32 WORLDMAP_LINE_WIDTH = 0.005f;

// Not the original's names: nothing calls them, and what is left of them is that the values are in the objects.
inline f32 WorldMapDefaultZoomMax() {
    return WORLDMAP_ZOOM_MAX;
}

inline f32 WorldMapDefaultLineWidth() {
    return WORLDMAP_LINE_WIDTH;
}
