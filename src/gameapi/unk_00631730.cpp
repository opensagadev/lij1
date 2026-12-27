// gameapi/unk_00631730.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nuspecial.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
    NUVEC ambient;                        // 0x00
    NUVEC direction[3];                   // 0x0c
    NUVEC intensity[3];                   // 0x30
    NUVEC specular_direction;             // 0x54
    i32 specular_direction_missing;       // 0x60
    NUVEC4 specular_intensity;            // 0x64
    i32 specular_intensity_present;       // 0x74
} PC_GLOBAL_LIGHTING_STATE;

// Keeps that copy alive until a real caller keeps the call.
#pragma inline_depth(0)
#pragma inline_depth()

struct Unk_00612d70Obj {
    char pad0[6];
    char on;
    char pad1[0x12e8 - 7];
    i32 v;
    void Activate(i32 value);
};

struct LightVec4 {
    f32 x, y, z, w;

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }
};

struct Light612b70 {
    char pad0[0x10];
    LightVec4 light_position;   // 0x10
    LightVec4 light_direction4; // 0x20
    char pad30[0xe0 - 0x30];
    NUMTX view; // 0xe0
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

struct Unk00612c10Light {
    i32 parameter_4; // 0x00
    u8 pad4[0x120 - 4];
    f32 projection[16]; // 0x120
    void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane);
};

struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
};

struct LvlAmbient4 {
    f32 x, y, z, w;
};

struct Unk63de30Buf {
    int d[0xbb];
};

struct ShadowLightView {
    char pad0[4];
    char flag;
};

struct ShadowModeView {
    char pad0[0xd4];
    int mode;
};

struct ShadowObjView {
    char pad0[0x12c];
    ShadowModeView *info;
};

struct Unk614530Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x7fc - 0x200];
    nuvec_s pos;
    f32 f808;
};

struct Unk2ec {
    int d[0xbb];
};

struct PcShadowLightView {
    i32 f0;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[0x119];
    f32 mtx[16];
};

struct LgoWorld140 {
    char pad0[0x20c];
    void *f20c;
};

struct WorldView140 {
    char pad0[0x140];
    LgoWorld140 *p140;
    char pad144[0x5380 - 0x144];
    f32 amb[3];
    f32 scale;
};

struct LgoObj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x530 - 0x8c];
    char packet[0xb0];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x1410 - 0x870];
    u32 flags;
};

struct Unklb1x_63e_9b0GameChar {
    char pad0[0x13c];
    u32 f13c;
    char pad140[4];
    u32 f144;
};

struct Unk63e9b0CharData {
    char pad0[0x24];
    Unklb1x_63e_9b0GameChar *game_character;
};

struct Unklb1x_63e_9b0Obj {
    char pad0[0x54];
    Unk63e9b0CharData *character_data;
    char pad58[0x1fc - 0x58];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    signed char f24c;
    char pad24d[0x257 - 0x24d];
    u8 dead;
    char pad258[0x5e0 - 0x258];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x120c - 0x870];
    f32 f120c;
    char pad1210[0x1260 - 0x1210];
    f32 f1260;
    char pad1264[0x1534 - 0x1264];
    f32 f1534;
    char pad1538[0x154c - 0x1538];
    f32 f154c;
    char pad1550[0x15c6 - 0x1550];
    u8 f15c6;
    signed char f15c7;
};

struct Unklb1x_63e_9b0Owner {
    Unklb1x_63e_9b0Obj *owner;
};

struct Unk63f0f0Block {
    i32 active;
    f32 f1;
    f32 f2;
    f32 f3;
    u32 f4;
    u32 f5;
};

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowWorld_s {
    char pad0[0x12c];
    ShadowLevel_s *current_level; // 0x12c
    ShadowArea_s *area;           // 0x130
    char pad134[0x5284 - 0x134];
    ShadowEditor_s *shadow_editor; // 0x5284
};

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk612c60Obj *)PCShadowCurrentLight)

struct Unk70c9d0 {
    void FUN_0070c9d0(void *camera, f32 *splits, i32 count);
};

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

struct Shadow711220View {
    void FUN_00711220(void *p);
};

// TCS layout, from saga-pc legoapi/menus/screens/store.h

struct LightView_lb1x0063fc00 {
    char pad0[0x59];
    u8 flags;
};

struct RtlWorldView {
    char pad0[0x2af4];
    char *entries;
};

struct Unk_lb1x0063fc20Vec {
    i32 x, y, z;
};

struct Unk_lb1x0063fc20Obj {
    char pad0[0x18];
    Unk_lb1x0063fc20Vec a;
    Unk_lb1x0063fc20Vec b;
};

struct Unk_lb1x0063fc80Set {
    Unk_lb1x0063fc20Vec v[8];
    char flags[4];
    char ids[4];
    i32 count;
};

struct Unk_lb1x0063fc80Owner {
    char pad0[0x2b00];
    Unk_lb1x0063fc80Set *set;
};

struct Unk_lb1x0063fc80Src {
    char pad0[0x18];
    Unk_lb1x0063fc20Vec a;
    Unk_lb1x0063fc20Vec b;
    char pad1[0x59 - 0x30];
    u8 f59;
};

struct Unk_lb1x0063fc50Obj {
    char pad0[0x104];
    variptr_u buf;     // 0x104
    variptr_u buf_end; // 0x108
    char pad1[0x2b00 - 0x10c];
    void *set; // 0x2b00
};

struct Unk63fd30Data {
    char pad0[0x68];
    i32 count;
};

struct Unklb1x_63f_d30Owner {
    char pad0[0x2b00];
    char *data;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

i32 NuFileExists(char *name);

struct SnakeSegment_s {
    NUVEC position;
    f32 ground_height; // 0x0c
    i32 yaw;           // 0x10
    i32 pitch;         // 0x14
};

struct SnakeBody_s {
    SnakeSegment_s segments[11];
    f32 scale;         // 0x108
    u16 segment_count; // 0x10c
    u16 flags;         // 0x10e
};

struct SnakeObject_s {
    u8 pad0[0x19c];
    NUVEC lower_position; // 0x19c
    u8 pad1a8[0x246 - 0x1a8];
    u16 movement_angle; // 0x246
    u8 pad248[0x530 - 0x248];
    u8 lighting_packet[0x152c - 0x530]; // 0x530
    f32 collision_scale;                // 0x152c
    u8 pad1530[0x15f0 - 0x1530];
    SnakeBody_s *snake_body; // 0x15f0
};

// Keeps Unk_00618d50 alive and static until its caller is in this file.
#pragma inline_depth(0)
#pragma inline_depth()
struct NUGSCN_s;

i32 edppLoadPage(char *path, i8 a, NUGSCN_s *scene);

struct LightingWorld_s {
    char pad0[0x152c];
    f32 f152c;
    char pad1[0x15f0 - 0x1530];
    void *p15f0;
};
struct PART_s;

struct SnakeAddPart_s {
    NUMTX *matrix; // 0x00
    i32 pad04;
    NUVEC *velocity; // 0x08
    i32 pad0c[2];
    f32 start_radius; // 0x14
    f32 end_radius;   // 0x18
    f32 gravity;      // 0x1c
    i32 pad20;
    nuhspecial_s *special; // 0x24
    i32 pad28;
    u32 flags; // 0x2c
    i32 pad30[3];
    void (*impact_fn)(PART_s *); // 0x3c
    i32 pad40[4];
    void (*stop_fn)(PART_s *); // 0x50
    i32 pad54;
    void (*draw_fn)(PART_s *); // 0x58
    i32 pad5c[16];
    f32 time_step; // 0x9c
    i32 padA0;
    void *lighting_data; // 0xa4
    i32 padA8[12];
};

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
    u32 pad0[0x58 / 4];
    nuvec_s pos; // 0x58
    u32 pad64[(0xa0 - 0x64) / 4];
    u32 flags; // 0xa0
    u32 pada4[(0x10c - 0xa4) / 4];
    u16 pad10c;
    i16 platform; // 0x10e
    u32 pad110[(0x120 - 0x110) / 4];
    u16 pad120;
    u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

void edppClearPage(i8);

void edppStopPage(i8);
// GLOBAL: LEGOINDY 0x0093991c
extern i32 DEBPAGE_AREA;

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOINDY 0x00631730
void Particles_LoadAreaPage(char *path) {
    DEBPAGE_AREA = -1;
    if (NuFileExists(path) != 0) {
        DEBPAGE_AREA = edppLoadPage(path, 1, 0);
    }
}

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOINDY 0x00631760
void Particles_DumpAreaPage() {
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)(DEBPAGE_AREA));
        edppClearPage((i8)(DEBPAGE_AREA));
        DEBPAGE_AREA = -1;
    }
}

struct UnkWorldPage {
    char pad0[0x2adc];
    u8 page; // 0x2adc
};

struct UnkWorldPage2 {
    char pad0[0x2adc];
    u8 page;
    char pad1[7];
    i32 startPage;
};

void edppStopPage(i8 page);

struct Unk6425e0Cam {
    char pad0[0x110];
    f32 f110, f114, f118;
    u32 v[3];
};

struct Unk6425e0Fx {
    char pad0[8];
    i32 (*effects)[5];
};

struct Unk6318a0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk6318a0Obj {
    char pad0[0x12c];

    struct {
        char pad0[0x64];
        u32 flags;
    } *p12c;

    char pad1[8];
    Unk6318a0P138 *p138;
};

// GLOBAL: LEGOINDY 0x00933024
extern Unk6425e0Cam *GameCam;

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos, i32 count, f32 time, i32 a, i32 b, i32 c);

// FUNCTION: LEGOINDY 0x006318a0
void FUN_006318a0(Unk6318a0Obj *o, i32 i) {
    if (o->p12c->flags & 0x4000) {
        f32 t[3];
        ((u32 *)t)[0] = GameCam->v[0];
        ((u32 *)t)[1] = GameCam->v[1];
        ((u32 *)t)[2] = GameCam->v[2];
        t[0] = GameCam->f110 * 2.0 + t[0];
        t[1] = GameCam->f114 * 2.0 + t[1];
        t[2] = GameCam->f118 * 2.0 + t[2];
        AddVariableShotDebrisEffectTimed1(o->p138->effects[i * 5], t, 0x3c, FRAMETIME, 0, 0, 0);
    }
}

struct Unk61b610Gizmo {
    char pad0[0xa0];
    u32 f_a0;
};

struct Unk61b610Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x9bc - 0x200];
    Unk61b610Gizmo *gizmo;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
};

struct SCSlot {
    u8 used;
    u8 b1;
    u8 pad2[2];
    f32 f4;
    void *p[2];
    void *blowup;
    char pad14[0xc];
};

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))
