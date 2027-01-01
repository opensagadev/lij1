// gameapi/unk_0064a150.cpp: ported from lb1.
#include <math.h>
#include <new>
#include <stdio.h>
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's GizMiniCut file (saga
// legoapi/gizmos/trigger/gizminicut.cpp, GizMiniCut_Load ..
// MiniCut_RegisterGizmo 0x670b20).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nuinline_unk.h"

typedef struct MINICUTPART_s {
    char name[0x20];            // 0x00
    nuvec_s *resolved_position; // 0x20
    f32 f24;                    // 0x24
    f32 f28;                    // 0x28
    f32 f2c;                    // 0x2c
    f32 f30;                    // 0x30
    i16 s34;                    // 0x34
    i16 s36;                    // 0x36
    i16 s38;                    // 0x38
    u8 pad3a[0x3c - 0x3a];
    f32 f3c; // 0x3c
    f32 f40; // 0x40
} MINICUTPART;

typedef struct MINICUT_s {
    char name[0x10];    // 0x00
    MINICUTPART *parts; // 0x10
    i32 part_count;     // 0x14
    u8 state;           // 0x18
    u8 pad19;
    u16 guid; // 0x1a
    f32 f1c;  // 0x1c
    f32 f20;  // 0x20
    f32 f24;  // 0x24
    f32 f28;  // 0x28
    f32 f2c;  // 0x2c
} MINICUT;

void GizMiniCut_Reset(MINICUT *minicut, WORLDINFO_s *world);

extern "C" i32 MiniCutCam;
extern "C" i32 editor_active;

void GameCameraMakeMiniCut3(i32 flags, f32 f30, i32 s34, i32 s36, i32 s38, nuvec_s *position, i32 zero, nuvec_s *offset, f32 f1c, f32 f24,
                            f32 f20, f32 f28, f32 f3c, f32 f40, f32 f2c, i32 a, i32 b, i8 c, i8 d);

static void GizMiniCut_Play(MINICUT *cut) {
    if (editor_active == 0 && MiniCutCam != 0) {
        cut->state = 1;
        return;
    }
    for (i32 i = 0; i < cut->part_count; i++) {
        nuvec_s v;
        MINICUTPART *p = &cut->parts[i];
        i32 flags;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->f30;
        NuVecRotateX(&v, &v, (u16)p->s34);
        NuVecRotateY(&v, &v, (u16)p->s36);
        NuVecAdd(&v, &v, p->resolved_position);
        flags = 0x8f;
        if (i == 0) {
            flags = 0x28f;
        }
        if (i == cut->part_count - 1) {
            flags |= 0x400;
        }
        if (p->f3c >= 0.0f) {
            flags |= 0x800;
        }
        if (p->f40 > 0.0f) {
            flags |= 0x1000;
        }
        GameCameraMakeMiniCut3(flags, p->f30, (u16)p->s34, (u16)p->s36, (u16)p->s38, p->resolved_position, 0, &v, cut->f1c, cut->f24,
                               cut->f20, cut->f28, p->f3c, p->f40, cut->f2c, 0, 0, -1, 2);
        if (editor_active == 0) {
            cut->state = 2;
        }
    }
}

extern "C" i32 editor_active;

typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

#define MINICAM_EASING_SLOWFASTSLOW 2

typedef struct minicut_part_s { // size 0x44
    char name[32];              // 0x00
    NUVEC *resolved_position;   // 0x20
    NUVEC position;             // 0x24
    f32 distance;               // 0x30
    u16 pitch;                  // 0x34
    u16 yaw;                    // 0x36
    u16 roll;                   // 0x38
    u16 padding;                // 0x3a
    f32 duration;               // 0x3c
    f32 field_of_view;          // 0x40
} MINICUT_PART;

typedef struct minicut_s_64a550 { // size 0x30
    char name[16];                // 0x00
    MINICUT_PART *parts;          // 0x10
    i32 part_count;               // 0x14
    u8 played;                    // 0x18
    u8 padding[1];                // 0x19
    u16 id;                       // 0x1a
    f32 blend_in;                 // 0x1c
    f32 tracking_speed;           // 0x20
    f32 blend_out;                // 0x24
    f32 hold_time;                // 0x28
    f32 end_time;                 // 0x2c
} MINICUT_64a550;

// from saga-pc legoapi/gizminicut.cpp
static void GizMiniCut_Play(MINICUT_64a550 *cut) {
    i32 i;
    for (i = 0; i < cut->part_count; ++i) {
        MINICUT_PART *part = &cut->parts[i];
        NUVEC position;
        u32 flags;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = part->distance;
        NuVecRotateX(&position, &position, part->pitch);
        NuVecRotateY(&position, &position, part->yaw);
        NuVecAdd(&position, &position, part->resolved_position);
        flags = 0x8f;
        if (i == 0) {
            flags = 0x28f;
        }
        if (i == cut->part_count - 1) {
            flags |= 0x400;
        }
        if (part->duration >= 0.0f) {
            flags |= 0x800;
        }
        if (part->field_of_view > 0.0f) {
            flags |= 0x1000;
        }
        ((void (*)(u32, f32, i32, i32, i32, void *, i32, NUVEC *, f32, f32, f32, f32, f32, f32, f32, i32, NUGSPLINE *, i8,
                   i8))GameCameraMakeMiniCut3)(flags, part->distance, part->pitch, part->yaw, part->roll, part->resolved_position, 0,
                                               &position, cut->blend_in, cut->blend_out, cut->tracking_speed, cut->hold_time,
                                               part->duration, part->field_of_view, cut->end_time, 0, NULL, -1,
                                               MINICAM_EASING_SLOWFASTSLOW);
        if (editor_active == 0) {
            cut->played = 1;
        }
    }
}

void Unk_InlineUser_0064a550(MINICUT_64a550 *cut) {
    GizMiniCut_Play(cut);
}

i32 GizMiniCut_GetGuid(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return -1;
    }
    return ((MINICUT *)gizmo->object)->guid;
}

struct Special0064a6a0_64a6a0 {
    int a, b, c;
};

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// from lb1 gameapi/unk_00670260.cpp
void GizMiniCut_Reset(MINICUT *minicut, WORLDINFO_s *world) {
    Special0064a6a0_64a6a0 special = {0};
    if (minicut == NULL) {
        return;
    }
    minicut->state = 0;
    for (i32 i = 0; i < minicut->part_count; i++) {
        MINICUTPART *part = &minicut->parts[i];
        char *object = (char *)GetNamedGameObject(world->aiSys2bf8, part->name);
        if (object == NULL) {
            NuSpecialFind(world->scn140, (nuhspecial_s *)&special, part->name, 0);
            if (NuSpecialExistsFn((nuhspecial_s *)&special) == 0) {
                char *locator = (char *)AIPathFindLocator(world->aiSys2bf8, part->name);
                if (locator != NULL) {
                    part->resolved_position = (nuvec_s *)(locator + 0x10);
                }
            } else {
                part->resolved_position = NuSpecialGetDrawPos((nuhspecial_s *)&special);
            }
        } else {
            part->resolved_position = (nuvec_s *)(object + 0x80);
        }
        if (part->resolved_position == NULL) {
            part->resolved_position = (nuvec_s *)&part->f24;
        }
    }
}

struct Special0064a6a0 {
    int a, b, c;
};

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// from lb1 gameapi/unk_00670260.cpp
void GizMiniCut_ResetAll(void *world_ptr, void *a, void *b) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->minicut_count; i++) {
        GizMiniCut_Reset(&world->minicuts[i], world);
    }
}

void GizMiniCut_Activate(GIZMO *gizmo, i32 active);

void GizMiniCut_Activate(GIZMO *gizmo, i32 active) {
    if (active != 0) {
        MINICUT *cut = (MINICUT *)gizmo->object;
        GizMiniCut_Reset(cut, WORLD);
        GizMiniCut_Play(cut);
    }
}

i32 GizMiniCut_GetMaxGizmos(void *world_ptr);
void GizMiniCut_AddGizmos(GIZMOSYS_s *system, i32 type_id, void *world_ptr, void *data);
void GizMiniCut_Update(void *world_ptr, void *data, f32 delta_time);
char *GizMiniCut_GetGizmoName(GIZMO *gizmo);
i32 GizMiniCut_GetOutput(GIZMO *gizmo, i32 output_index, i32 b);
char *GizMiniCut_GetOutputName(GIZMO *gizmo, i32 output);
i32 GizMiniCut_GetNumOutputs(GIZMO *gizmo);
nuvec_s *GizMiniCut_GetPos(GIZMO *gizmo);
i32 GizMiniCut_UsingSpecial(void *results, void *world_ptr, i32 capacity, char *name);
void *GizMiniCut_ReserveBufferSpace(void *world);
extern "C" i32 GizMiniCut_Load(void *world_ptr, void *data);

ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "MiniCut";
    addtype.prefix = "";
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = GizMiniCut_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizMiniCut_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizMiniCut_Update;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizMiniCut_GetGizmoName;
    addtype.fns.get_output_fn = GizMiniCut_GetOutput;
    addtype.fns.get_output_name_fn = GizMiniCut_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizMiniCut_GetNumOutputs;
    addtype.fns.activate_fn = GizMiniCut_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizMiniCut_GetPos;
    addtype.fns.using_special_fn = GizMiniCut_UsingSpecial;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = GizMiniCut_ResetAll;
    addtype.fns.reserve_buffer_space_fn = GizMiniCut_ReserveBufferSpace;
    addtype.fns.load_fn = GizMiniCut_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    return &addtype;
}

// from lb1 gameapi/unk_00671b30.cpp
// A second copy of NuAngSubInline's body; the header it came from is unknown.
f32 Unk_InlineUser_0064a900(f32 f) {
    return NuFabs(f);
}

i32 Unk_InlineUser_0064a920(i32 a, i32 b) {
    return NuAngSubInline(a, b);
}

static i32 NuRotDiffInline(i32 a, i32 b) {
    i32 d = (a - b) & 0xffff;
    if (d >= 0x8000) {
        d -= 0x10000;
    }
    return d;
}

i32 Unk_InlineUser_0064a940(i32 a, i32 b) {
    return NuRotDiffInline(a, b);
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

f32 Unk_InlineUser_0064a960(i32 angle) {
    return NuSinApprox(angle);
}
