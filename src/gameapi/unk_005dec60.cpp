// gameapi/unk_005dec60.cpp: ported from lb1.
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void SurfaceMaskOn(u32 *surface_mask) {
    *surface_mask = 0x20;
}

void SurfaceMaskOff(u32 *surface_mask) {
    *surface_mask = 0;
}
