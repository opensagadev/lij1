// gameapi/unk_00631730.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nuspecial.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"

// Keeps that copy alive until a real caller keeps the call.
struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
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

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

extern "C" f32 FRAMETIME;

// Keeps Unk_00618d50 alive and static until its caller is in this file.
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

struct Unk6425e0Cam {
    char pad0[0x110];
    f32 f110, f114, f118;
    u32 v[3];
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

extern "C" Unk6425e0Cam *GameCam;

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos, i32 count, f32 time, i32 a, i32 b, i32 c);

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

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))
