// nu2api/nu3d/unk_006ffb20.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: leaked __FILE__ at 0x701e80.
// NuProcessColourFilterGen (RTTI vtable 0x897cfc; saga
// nupostfilter_generic.cpp).

#include <math.h>
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuvec.h"

extern "C" f32 NuFsqrt(f32 f);

void FUN_006f2f30(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, u32 colour);

// Draws a wireframe sphere of radius 0.1 around center.
// FUNCTION: LEGOINDY 0x006ffb20
void Unk_006ffb20(NUVEC *center, u32 colour) {
    const f32 radius = 0.1f;
    NUVEC first;
    NUVEC second;
    f64 radius_squared = radius * radius;
    f32 first_radius;
    f32 second_radius;
    f32 first_height;
    f32 second_height;
    i32 latitude;
    i32 angle;
    f32 cosine;
    f32 sine;

    for (latitude = 0; latitude < 8; latitude++) {
        if (latitude < 4) {
            first_radius = radius * NuSinApprox(latitude * 0x1000);
        } else {
            first_radius = radius * NuSinApprox((8 - latitude) * 0x1000);
        }
        if (latitude < 3) {
            second_radius = radius * NuSinApprox((latitude + 1) * 0x1000);
        } else {
            second_radius = radius * NuSinApprox((7 - latitude) * 0x1000);
        }
        first_height = NuFsqrt(radius_squared - first_radius * first_radius);
        second_height = NuFsqrt((radius * radius) - second_radius * second_radius);
        if (latitude > 4) {
            first_height = -first_height;
        }
        if (latitude > 3) {
            second_height = -second_height;
        }
        first_height += center->y;
        second_height += center->y;
        for (angle = 0; angle < 0x10000; angle += 0x2000) {
            cosine = NuSinApprox(angle + 0x4000);
            sine = NuSinApprox(angle);
            first.x = center->x + first_radius * cosine;
            first.y = first_height;
            first.z = center->z + first_radius * sine;
            second.x = center->x + second_radius * cosine;
            second.y = second_height;
            second.z = center->z + second_radius * sine;
            FUN_006f2f30(first.x, first.y, first.z, second.x, second.y, second.z, colour);
            if (latitude != 0) {
                second.x = center->x + first_radius * NuSinApprox(angle + 0x6000);
                second.y = first_height;
                second.z = center->z + first_radius * NuSinApprox(angle + 0x2000);
                FUN_006f2f30(first.x, first.y, first.z, second.x, second.y, second.z, colour);
            }
        }
    }
}
