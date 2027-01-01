// gameapi/unk_0060c920.cpp: ported from lb1.
// gameapi/unk_lb1x00631d30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/numath/nuinline_unk.h"

#include "lb1/nu2api/nu3d/nuspecial.h"

// TCS layout, from saga-pc legoapi/shovesys.cpp
typedef struct shove_object_s { // size 0x18
    nuhspecial_s *special;      // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    i16 platform_id;            // 0x14
    i16 padding;                // 0x16
} SHOVE_OBJECT;

// TCS layout, from saga-pc legoapi/shovesys.cpp
typedef struct shove_system_s { // size 0x184
    SHOVE_OBJECT objects[16];   // 0x000
    i32 count;                  // 0x180
} SHOVE_SYSTEM;

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

extern "C" void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);
static SHOVE_SYSTEM ShoveSystem = {0};

// from lb1 gameapi/unk_00631d30.cpp
void ResetShoveSystem(void) {
    ShoveSystem.count = 0;
}

// from saga-pc legoapi/shovesys.cpp
void AddShoveObject(nuhspecial_s *special, i16 platform_id) {
    NUMTX *matrix;
    if (NuSpecialExistsFn(special) && ShoveSystem.count < 16) {
        ShoveSystem.objects[ShoveSystem.count].special = special;
        ShoveSystem.objects[ShoveSystem.count].platform_id = platform_id;
        NuSpecialGetRadius(special, &ShoveSystem.objects[ShoveSystem.count].position, &ShoveSystem.objects[ShoveSystem.count].radius);
        matrix = NuSpecialGetDrawMtx(special);
        NuVecMtxTransform(&ShoveSystem.objects[ShoveSystem.count].position, &ShoveSystem.objects[ShoveSystem.count].position, matrix);
        ++ShoveSystem.count;
    }
}

struct ShoveGameObjectView {
    u8 pad0[0x80];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 bounds_radius; // 0x1dc
    u8 pad1e0[0x200 - 0x1e0];
    f32 movement_direction_x; // 0x200
    u8 pad204[0x208 - 0x204];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x24a - 0x20c];
    i16 supporting_platform_id; // 0x24a
    u8 pad24c[0x8b8 - 0x24c];
    f32 contact_normal_y; // 0x8b8
    u8 pad8bc[0x1410 - 0x8bc];
    u32 flags1410; // 0x1410, 0x10 = ignores the shove system
    u8 pad1414[0x15ba - 0x1414];
    i16 excluded_platform_id; // 0x15ba
};
