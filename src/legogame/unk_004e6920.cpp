// legogame/unk_004e6920.cpp: ported from lb1.
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <string.h>

#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "nu2api/nucore/nuvuvec.h"

struct SECURITYDOORPART_s {
    i16 object;
    i16 i2;
};

typedef struct SECURITYDOORTYPE_s {
    char *name;
    u16 locked;                  // 0x04, opens for one character type only
    SECURITYDOORPART_s parts[5]; // 0x06: frame, hatch, hatch closed, two leaves
    u16 u1a;                     // 0x1a
    nuvec_s hatch_offset;        // 0x1c
    nuvec_s leaf_offset;         // 0x28, the second leaf's x is the negative
    nuvec_s guard_offset;        // 0x34
    char *s40;                   // 0x40
    u32 flags;                   // 0x44
    char *sfx_name[2];           // 0x48, of sfx
    u16 use_animation;           // 0x50
    i16 target_object;           // 0x52
    nuvec_s target_offset;       // 0x54
    i32 i60;                     // 0x60
    void *layer_callback;        // 0x64
    i32 i68[3];                  // 0x68
    u16 sfx[2];                  // 0x74, set from sfx_name
    f32 target_end_frame;        // 0x78
    i32 i7c;                     // 0x7c
} SECURITYDOORTYPE;

extern SECURITYDOORTYPE *SecurityDoorTypes;

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00919054 = 3;
f32 g_unk00919058 = 0.5f;
SECURITYDOORTYPE g_unk00919088[5] = {{"Enemy",
                                      1,
                                      {{82, -1}, {84, -1}, {83, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.1524f, 0.0f, 0.0457f},
                                      {0},
                                      {0.0f, -0.2f, 0.1f},
                                      "Grenade",
                                      0,
                                      {"access_Enemy_Door_Open", "access_Enemy_Door_Shut"},
                                      173,
                                      -1,
                                      {0},
                                      942},
                                     {"Thuggee",
                                      1,
                                      {{87, 11}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0},
                                      {0},
                                      {0},
                                      0,
                                      5,
                                      {"rumble_kali_worship", ""},
                                      441,
                                      -1,
                                      {0},
                                      941},
                                     {"Desert",
                                      1,
                                      {{88, -1}, {90, -1}, {89, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.1524f, 0.0f, 0.0457f},
                                      {0},
                                      {0.0f, -0.2f, 0.1f},
                                      0,
                                      0,
                                      {"access_Desert_Door_Open", "access_Desert_Door_Shut"},
                                      441,
                                      -1,
                                      {0},
                                      65535},
                                     {"PostBox",
                                      1,
                                      {{91, 3}, {-1, -1}, {92, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.0f, 0.1143f, 0.0762f},
                                      {0},
                                      {0},
                                      0,
                                      2,
                                      {"access_Desert_Door_Open", "access_Desert_Door_Shut"},
                                      434,
                                      255,
                                      {0.0f, 0.265f, 0.28f},
                                      65535},
                                     {0}};
SECURITYDOORTYPE g_unk00919308[3] = {{"Default",
                                      0,
                                      {{-1, -1}, {-1, -1}, {78, -1}, {76, -1}, {77, -1}},
                                      0,
                                      {0.1143f, 0.4191f, -0.0229f},
                                      {0.2667f},
                                      {0},
                                      0,
                                      0,
                                      {NULL},
                                      0xffff,
                                      -1,
                                      {0},
                                      65535},
                                     {"NoDoor",
                                      0,
                                      {{79, -1}, {81, -1}, {80, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.15f, 0.0f, 0.05f},
                                      {0},
                                      {0},
                                      0,
                                      0,
                                      {NULL},
                                      0xffff,
                                      -1,
                                      {0},
                                      65535},
                                     {0}};

struct Unk004e6920 {
    Unk004e6920();
};

Unk004e6920::Unk004e6920() {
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

static i32 g_unk00919064 = -1;
extern "C" i32 StartupGameFlag0;

void SecurityDoors_InitTypes(void) {
    SecurityDoorTypes = StartupGameFlag0 ? g_unk00919088 : g_unk00919308;
    g_unk00919064 = -1;
    for (i32 i = 0; SecurityDoorTypes[i].name != NULL; i++) {
        if ((SecurityDoorTypes[i].flags & 2) != 0) {
            g_unk00919064 = i;
            return;
        }
    }
}

typedef struct SECURITYDOOR_s {
    u8 gap0[0x140 - 0x0];
    char name[0x10];
    nuvec_s position;
    u8 gap15c[0x160 - 0x15c];
    i16 plats[5];
    i16 s16a;
    u16 active : 1;
    u16 visible : 1;
    u16 open : 1;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 b8 : 1;
    u16 state;
    u8 gap170[0x1ae - 0x170];
    char type;
    u8 pad1af[0x1b8 - 0x1af];
    u32 special1c4[3];
} SECURITYDOOR;

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

void SecurityDoor_CreatePlats(SECURITYDOOR *door);
