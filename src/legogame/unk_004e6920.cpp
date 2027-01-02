// legogame/unk_004e6920.cpp: ported from lb1.
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <string.h>

#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "nu2api/nucore/nuvuvectype.h"

i32 g_unk00919054 = 3;
f32 g_unk00919058 = 0.5f;

// A point, with w = 1 when it is made from one without.
struct Unk004e6920 : NUVEC4 {
    Unk004e6920();
    Unk004e6920(const nuvec_s &v);
};

Unk004e6920::Unk004e6920() {
}

Unk004e6920::Unk004e6920(const nuvec_s &v) {
    NuVec4Set(&x, v.x, v.y, v.z, 1.0f);
}

struct nuvtx_tc1_s {
    nuvec_s pnt;
    nuvec_s nrm;
    u32 diffuse;
    f32 u;
    f32 v;
};

extern "C" i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

struct USEFULMTL_s {
    u8 pad0[0x40];
    u32 filter_mode : 4; // 0x40
    u32 attrib4 : 10;
    u32 z_mode : 2;
    u32 attrib16 : 2;
    u32 attrib18 : 1;
    u32 attrib19 : 13;
};

extern "C" USEFULMTL_s *ZipUpLineMaterial;

// from lb1 gameapi/utilities_unk.cpp
void DrawRopeCurved(nuvec_s *start, nuvtx_tc1_s *verts, i32 count, i32 unused, numtl_s *material) {
    nuvtx_tc1_s line[2];
    nuvec_s previous;
    nuvec_s middle;
    i32 index;
    nuvtx_tc1_s *current;
    nuvtx_tc1_s *next;
    if (count < 3) {
        return;
    }
    current = verts;
    line[0].diffuse = -1;
    line[1].diffuse = -1;
    previous.x = ((f64)current->pnt.x - start->x) * 0.5 + start->x;
    previous.y = ((f64)current->pnt.y - start->y) * 0.5 + start->y;
    previous.z = ((f64)current->pnt.z - start->z) * 0.5 + start->z;
    line[0].pnt = *start;
    line[1].pnt = previous;
    NuRndrLine3d((struct RndrVtx3d_s *)line, (numtl_s *)ZipUpLineMaterial, 0);
    f32 step = 1.0 / g_unk00919054;
    for (index = 0; index < count - 1; ++index) {
        next = &verts[index + 1];
        middle.x = ((f64)next->pnt.x - current->pnt.x) * 0.5 + current->pnt.x;
        middle.y = ((f64)next->pnt.y - current->pnt.y) * 0.5 + current->pnt.y;
        middle.z = ((f64)next->pnt.z - current->pnt.z) * 0.5 + current->pnt.z;
        line[0].pnt = previous;
        f32 phase = 1.0f - step;
        for (i32 sample = 0; sample < g_unk00919054; ++sample, phase -= step) {
            f32 complement = 1.0f - phase;
            f32 phase_squared = phase * phase;
            f32 complement_squared = complement * complement;
            f64 mixed = 2.0f * phase * complement;
            line[1].pnt.x = ((f64)phase_squared * previous.x + current->pnt.x * mixed) + (f64)complement_squared * middle.x;
            line[1].pnt.y = ((f64)phase_squared * previous.y + current->pnt.y * mixed) + (f64)complement_squared * middle.y;
            line[1].pnt.z = ((f64)phase_squared * previous.z + current->pnt.z * mixed) + (f64)complement_squared * middle.z;
            NuRndrLine3d((struct RndrVtx3d_s *)line, (numtl_s *)ZipUpLineMaterial, 0);
            line[0] = line[1];
        }
        previous = middle;
        current = next;
    }
    line[1].pnt = verts[index].pnt;
    NuRndrLine3d((struct RndrVtx3d_s *)line, (numtl_s *)ZipUpLineMaterial, 0);
}

extern "C" void NuRndrCurve(f32 *points, i32 count, i32 a, f32 b, f32 c, numtl_s *material, u32 colour, f32 d);

// from lb1 gameapi/utilities_unk.cpp
void DrawRopeCurvedDC(nuvtx_tc1_s *start, nuvtx_tc1_s *verts, i32 count, i32 unused, numtl_s *material, f32 a, f32 b, u8 shade) {
    __declspec(align(16)) f32 points[32][4];
    if (count < 2) {
        return;
    }
    if (count > 32) {
        count = 32;
    }
    NuVec4Set(points[0], start->pnt.x, start->pnt.y, start->pnt.z, 1.0f);
    for (i32 i = 1; i <= count; i++) {
        nuvec_s *p = &verts[i - 1].pnt;
        NuVec4Set(points[i], p->x, p->y, p->z, 1.0f);
    }
    NuRndrCurve(points[0], count + 1, 3, a, g_unk00919058, material, 0x80000000 | (shade << 16) | (shade << 8) | shade, b);
}

// from lb1 gameapi/charconfig_unk.cpp
void Unk_004e6ec0(void) {
}
