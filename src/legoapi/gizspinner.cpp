// legoapi/gizspinner.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}
extern "C" {}
extern "C" {}

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizSpinner_WithinOutput(GIZSPINNER_s *spinner) {
    NUINSTANIM *instance;
    if (spinner != NULL && spinner->anim_set != NULL && spinner->primary_anim_obj != NULL &&
        (instance = spinner->primary_anim_obj->instance_animation) != NULL) {
        f32 length = (f64)spinner->primary_anim_obj->end_frame - spinner->primary_anim_obj->start_frame + 1.0;
        f32 margin = length / 40.0;
        for (i32 output = 0; output < spinner->output_count - 1; ++output) {
            f32 point = spinner->animation_points[output + 1];
            if (instance->ltime < (f64)point + margin && instance->ltime > (f64)point - margin) {
                return output;
            }
        }
        if (instance->ltime < (f64)length + margin && instance->ltime > (f64)length - margin) {
            return spinner->output_count - 1;
        }
    }
    return -1;
}

extern "C" {}

// FUNCTION: LEGOINDY 0x005a61b0
extern "C" NUVEC *GizSpinner_GetPos(GIZMO *gizmo_pointer) {
    GIZMO *gizmo = gizmo_pointer;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &gizmo->spinner->position;
}

struct nuspecial_s;
struct NUDISPLAYSPECIAL;
struct nugscn_s;
struct SpinnerAntiNode;

typedef struct GIZMO_s_5a6430 {
    void *object;   // 0x00, the type's own record (TECHNO_s, GIZOBSTACLE_s, ...)
    i16 user_index; // 0x04
    u8 type_id;     // 0x06
    u8 pad7;
} GIZMO_5a6430;

struct nuhspecial_s_5a6430 {
    nugscn_s *scene;
    nuspecial_s *special;
    NUDISPLAYSPECIAL *display_special;
};

typedef struct SPINNERARM_s {
    numtx_s mtx;     // 0x00
    i16 platform_id; // 0x40
    u8 pad42[2];
} SPINNERARM;

typedef struct SPINNER_s {
    numtx_s mtx;                 // 0x00
    char name[0x10];             // 0x40
    nuhspecial_s_5a6430 special; // 0x50
    nuvec_s position;            // 0x5c
    void *parts;                 // 0x68
    GAMEANIMOBJ *anim_obj;       // 0x6c
    f32 f70;                     // 0x70
    u8 pad74[0x78 - 0x74];
    f32 f78;     // 0x78
    u16 s7c;     // 0x7c
    u16 s7e;     // 0x7e
    u16 s80;     // 0x80
    u16 s82;     // 0x82
    u32 flags84; // 0x84
    u8 pad88;
    u8 b89;  // 0x89
    u8 b8a;  // 0x8a
    u8 type; // 0x8b, arm count
    u16 s8c; // 0x8c
    u8 pad8e[2];
    f32 f90; // 0x90
    f32 f94; // 0x94, arm length
    f32 f98; // 0x98, arm height
    f32 f9c; // 0x9c, half extent
    f32 fa0; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u8 num_outputs; // 0xa8
    u8 pada9;

    union {
        struct {
            u16 add_gizmo : 1; // 0xaa
            u16 paused : 1;    // 0xaa bit 1
            u16 baa_2 : 1;     // 0xaa bit 2
            u16 baa_3 : 2;     // 0xaa bits 3-4
            u16 baa_5 : 1;     // 0xaa bit 5
            u16 baa_6 : 1;     // 0xaa bit 6
            u16 baa_7 : 1;     // 0xaa bit 7
            u16 baa_8 : 1;     // 0xaa bit 8
            u16 baa_9 : 1;     // 0xaa bit 9
        };

        i16 flagsaa;  // 0xaa
        u16 uflagsaa; // 0xaa
    };

    i16 platform_id; // 0xac
    u8 padae[2];
    SPINNERARM arms[8];               // 0xb0
    f32 f2d0;                         // 0x2d0
    f32 f2d4;                         // 0x2d4
    f32 f2d8;                         // 0x2d8, spring-back speed
    i32 i2dc;                         // 0x2dc, frame the animation is driven to
    f32 output_frames[8];             // 0x2e0
    f32 f300;                         // 0x300
    struct SpinnerAntiNode *antinode; // 0x304
    nuhspecial_s_5a6430 special308;   // 0x308
} SPINNER;

void SpinnerSetVisibilityUnk005a61d0(SPINNER *spinner, i32 visible);

// from lb1 gameapi/unk_005a4410.cpp
// FUNCTION: LEGOINDY 0x005a6430
void GizSpinner_SetVisibility(GIZMO_5a6430 *gizmo, i32 visible) {
    if (gizmo != NULL) {
        SpinnerSetVisibilityUnk005a61d0((SPINNER *)gizmo->object, visible);
    }
}

// FUNCTION: LEGOINDY 0x005a6450
extern "C" void GizSpinner_GetSpinnerPos(GIZSPINNER_s *spinner, NUVEC *position) {
    if (position != NULL && spinner != NULL) {
        *position = spinner->position;
    }
}

extern "C" {}

// FUNCTION: LEGOINDY 0x005a6e40
extern "C" i32 GizSpinner_GetOutput(GIZMO *gizmo_pointer, i32 output_index, i32 unused) {
    GIZSPINNER_s *spinner = gizmo_pointer->spinner;
    if (spinner != NULL) {
        return GizSpinner_WithinOutput(spinner) == output_index;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005a79d0
extern "C" f32 GizSpinner_GetNearestTargetPoint(GIZSPINNER_s *spinner, NUVEC *origin, NUVEC *position, NUVEC *direction,
                                                i32 check_direction) {
    NUVEC positions[8];
    NUVEC directions[8];
    f32 nearest_distance = 1000000000.0f;
    NUVEC *nearest_position = NULL;
    NUVEC *nearest_direction = NULL;
    i32 in_front = 0;
    i32 count = GizSpinner_GetTargetPoints(spinner, positions, directions);
    if (count == 0 || origin == NULL) {
        return -1.0f;
    }
    for (i32 i = 0; i < count; ++i) {
        f32 distance = NuVecDistSqr(origin, &positions[i], NULL);
        if (check_direction != 0) {
            u16 angle = spinner->angle_offset - (0x10000 / spinner->type) * i - spinner->rotation - spinner->initial_rotation + 0x4000;
            NUVEC offset;
            in_front = 0;
            NuVecSub(&offset, origin, &spinner->position);
            NuVecRotateY(&offset, &offset, angle);
            if (offset.z >= 0.0f) {
                in_front = 1;
            }
        }
        if (distance < nearest_distance) {
            if (check_direction != 0) {
                if (in_front != 0) {
                    nearest_distance = distance;
                    nearest_position = &positions[i];
                    nearest_direction = &directions[i];
                }
            } else {
                nearest_distance = distance;
                nearest_position = &positions[i];
                nearest_direction = &directions[i];
            }
        }
    }
    if (nearest_position == NULL) {
        return -1.0f;
    }
    *position = *nearest_position;
    *direction = *nearest_direction;
    return nearest_distance;
}
