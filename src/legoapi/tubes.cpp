// legoapi/tubes.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/transport/tubes.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/world/world.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void Tubes_Draw(void *world, void *unused, f32 dt) {
}

typedef struct tube_progress_s { // size 0x8
    /* Indexes both masks by tube / 32, although only 32 tubes are stored. */
    u32 visible_mask[1]; // 0x0
    u32 active_mask[1];  // 0x4
} TUBE_PROGRESS;

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
int NuSpecialExistsFn(nuhspecial_s *sp);

typedef struct ZIPUP_s {
    numtx_s lower_mtx;             // 0x00
    numtx_s upper_mtx;             // 0x40
    char name[0x10];               // 0x80
    nuvec_s lower_position;        // 0x90
    nuvec_s hook_origin;           // 0x9c
    nuvec_s upper_position;        // 0xa8
    u16 hook_x_rotation;           // 0xb4
    u16 hook_y_rotation;           // 0xb6
    nuvec_s hook_position;         // 0xb8
    nuvec_s rider_start_offset;    // 0xc4
    nuvec_s rider_target_position; // 0xd0
    GameObject_s *occupant;        // 0xdc
    u16 pitch_adjustment;          // 0xe0
    u16 direction;                 // 0xe2
    u16 facing_angle;              // 0xe4
    u8 pade6[0xe8 - 0xe6];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0xe8 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0xe8 bit 6
    u16 visible : 1; // 0xe8 bit 7
    u16 in_use : 1;  // 0xe8 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0xe8 bit 10
    u8 pade9[0xec - 0xea];
    f32 lower_ground_height; // 0xec
    f32 upper_ground_height; // 0xf0
    u16 lower_x_rotation;    // 0xf4
    u16 upper_x_rotation;    // 0xf6
    u16 lower_z_rotation;    // 0xf8
    u16 upper_z_rotation;    // 0xfa
    i16 lower_sfx;           // 0xfc
    i16 upper_sfx;           // 0xfe
    u8 lower_b100;           // 0x100
    u8 upper_b101;           // 0x101
    u8 pad102[0x104 - 0x102];
} ZIPUP;

f32 Unk_InlineUser_005c77a0(f32 f) {
    return NuFabs(f);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_005c77c0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

// from lb1 gameapi/unk_005e4da0.cpp
i32 Tubes_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    i32 i = 0;
    if (world->tube_count == 0) {
        i32 version = EdFileReadInt();
        world->tube_count = EdFileReadInt();
        TUBE *tube = ((struct TUBE *)world->tubes);
        for (i = 0; i < world->tube_count; i++, tube++) {
            EdFileRead(tube->name, 0x10);
            EdFileReadNuVec(&tube->position);
            tube->height = EdFileReadFloat();
            tube->radius = EdFileReadFloat();
            if (version >= 2) {
                tube->b2 = EdFileReadChar() != 0;
            } else {
                tube->b2 = 0;
            }
            tube->momentum_y = 1.25f;
            if (version >= 3) {
                i32 len = EdFileReadChar();
                if (len != 0) {
                    char name[0x100] = {0};
                    EdFileRead(name, len);
                    NuSpecialFind(world->current_gscn, (nuhspecial_s *)&((struct TUBE *)world->tubes)[i].unknown_0010, name, 0);
                    if (!NuSpecialExistsFn((nuhspecial_s *)&((struct TUBE *)world->tubes)[i].unknown_0010)) {
                        memset(&((struct TUBE *)world->tubes)[i].unknown_0010, 0, 0xc);
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

f32 Unk_InlineUser_005c7860(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 gameapi/unk_005fcc40.cpp
void *Tubes_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->tubes = NULL;
    world->tube_count = 0;
    if (((u8 *)world->current_level)[0x10e] > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 15) & ~15;
        world->tubes = (TUBE *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += ((u8 *)world->current_level)[0x10e] * sizeof(TUBE);
    }
    return world->tubes;
}

// from lb1 gameapi/unk_005e4da0.cpp
void Tube_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((TUBE *)gizmo->object)->active_40 = active != 0;
    }
}

i32 Tube_ActivateRev(GIZMO *gizmo, i32 reverse, i32 check_only) {
    TUBE *tube;
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    tube = (TUBE *)gizmo->object;
    if (check_only & 1) {
        return reverse != (((tube->flags >> 3) & 1));
    }
    if (reverse) {
        tube->flags = (u8)((tube->flags & ~TUBE_ACTIVE) | TUBE_REVERSED);
    } else {
        tube->flags = (u8)((tube->flags & ~TUBE_REVERSED) | TUBE_ACTIVE);
    }
    return 1;
}

// from lb1 gameapi/unk_005e4da0.cpp
void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((TUBE *)gizmo->object)->visible_40 = visible != 0;
    }
}

/* Derived cylinder values; an out-of-line copy is kept before Tubes_Reset. */
static void Tube_ResetDerived(TUBE *tube) {
    tube->top = tube->position.y + tube->height;
    tube->radius_squared = tube->radius * tube->radius;
    tube->flags |= TUBE_ACTIVE | TUBE_VISIBLE;
}

void Tubes_Reset(void *world_ptr, void *data, void *progress_ptr) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    TUBE_PROGRESS *progress = (TUBE_PROGRESS *)progress_ptr;
    TUBE *tube;
    i32 i;
    if (world == NULL || world->tubes == NULL) {
        return;
    }
    tube = world->tubes;
    for (i = 0; i < world->tube_count; ++i, ++tube) {
        Tube_ResetDerived(tube);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1u << (i & 31);
            tube->bits.visible = (progress->visible_mask[word] & bit) != 0;
            tube->bits.active = (progress->active_mask[word] & bit) != 0;
        }
    }
}
