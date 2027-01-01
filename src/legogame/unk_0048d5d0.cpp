// legogame/unk_0048d5d0.cpp: ported from lb1.

#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct GIZPANEL_s {
    u8 pad0[0x40];
    char name[0x10];  // 0x40
    nuvec_s position; // 0x50
    u16 y_rotation;   // 0x5c
    u8 pad5e[0x61 - 0x5e];
    u8 model_variant;       // 0x61
    u8 b62_0 : 1;           // 0x62
    u8 output : 1;          // 0x62 bit 1
    u8 b62_2 : 1;           // 0x62 bit 2
    u8 b62_3 : 1;           // 0x62 bit 3
    u8 b62_4 : 1;           // 0x62 bit 4
    u8 hide_base : 1;       // 0x62 bit 5
    u8 hide_target : 1;     // 0x62 bit 6
    u8 baddie : 1;          // 0x62 bit 7
    u8 alt_model : 1;       // 0x63
    u8 no_shadow_reset : 1; // 0x63 bit 1
    u8 legacy : 1;          // 0x63 bit 2
    u8 pad64[0x70 - 0x64];
    nuvec_s target_offset; // 0x70
    u16 arm_pitch;         // 0x7c
    u16 arm_roll;          // 0x7e
    u16 arm_x_rotation;    // 0x80
    u16 target_pitch;      // 0x82
    u16 target_roll;       // 0x84
    i16 platform_id;       // 0x86
    f32 activation_time;   // 0x88
    f32 target_scale;      // 0x8c
    f32 anim_time;         // 0x90
} GIZPANEL;

extern "C" i32 DeletePlatinst(i32 index);

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

extern "C" void PlatInstRotate(i32 id, i32 rotate);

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

f32 Unk_InlineUser_0048d4c0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0048d580(i32 angle) {
    return NuCosApprox(angle);
}

static void GizPanel_CreateTerrain(GIZPANEL *panel) {
    if (panel == NULL) {
        return;
    }
    if (panel->platform_id != -1) {
        DeletePlatinst(panel->platform_id);
    }
    if (panel->model_variant == 0) {
        panel->platform_id = NewPlatPickupInst(panel, 7);
    }
    PlatInstRotate(panel->platform_id, 1);
}

typedef struct GIZPANELSYS_s {
    i32 count;        // 0x00
    GIZPANEL *panels; // 0x04
} GIZPANELSYS;

struct Unk0048d630World {
    u8 pad0[0x5174 - 0x0];
    GIZPANELSYS *panels;
};

// from lb1 legogame/unk_0048eee0.cpp
void FUN_0048d630(Unk0048d630World *w) {
    if (w->panels != 0) {
        for (i32 i = 0; i < w->panels->count; i++) {
            w->panels->panels[i].platform_id = -1;
            GIZPANEL *p = &w->panels->panels[i];
            if (p != 0) {
                if (p->platform_id != -1) {
                    DeletePlatinst(p->platform_id);
                }
                if (p->model_variant == 0) {
                    p->platform_id = NewPlatPickupInst(p, 7);
                }
                PlatInstRotate(p->platform_id, 1);
            }
        }
    }
}

struct Unk0048d700Obj {
    char pad0[0x50];
    nuvec_s pos; // 0x50
};

// from lb1 legogame/unk_0048d5d0.cpp
static __declspec(noinline) void Unk_0048d700(Unk0048d700Obj *obj, nuvec_s *out) {
    *out = obj->pos;
}

void Unk_InlineUser_0048d700(nuvec_s *out, Unk0048d700Obj *obj) {
    Unk_0048d700(obj, out);
}

void Unk_InlineUser_0048da10(GIZMO *gizmo, i32 visible) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    GIZPANEL *panel = (GIZPANEL *)gizmo->object;
    i32 was_visible = panel->b62_2;
    panel->b62_2 = visible != 0;
    if (panel->b62_2 && !was_visible) {
        GizPanel_CreateTerrain(panel);
    } else if (!panel->b62_2 && was_visible) {
        DeletePlatinst(panel->platform_id);
    }
}

#define PANEL_IN_USE 0x1 /* a character works the panel */

void GizPanel_Reset(GIZPANEL_s *panel);

void GizPanel_Reset(GIZPANEL_s *o_);
