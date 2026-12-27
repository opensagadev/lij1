// nu2api/nu3d/unk_00673ec0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"
// GLOBAL: LEGOINDY 0x0096ef10
extern f32 PCShaderWaterThetaStep;

struct nushaderobjectbase_s {
    i32 field0;
    i32 field1;
    u32 key;
    i32 field3;
};

typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

struct Unk0069c990Entry {
    i16 index;
    u8 pad2[12 - 2];
};

struct Unklb1x0069c990Table {
    u8 pad0[0x1c];
    Unk0069c990Entry entries[1];
};

// from saga nu2api/nu3d/nushaderobjectbase.cpp
// FUNCTION: LEGOINDY 0x00673ec0
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader) {
    shader->field0 = -1;
    shader->field1 = 0;
    shader->field3 = 0;
    shader->key = 0;
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
// FUNCTION: LEGOINDY 0x00673ee0
void NuShaderObjectBaseDestroy(NUSHADEROBJECTBASE *shader) {
    shader->field1 = 0;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOINDY 0x00673ef0
void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key, i32 index) {
    shader->key = *key;
    shader->field0 = index;
}

struct ShaderObjView00673f10 {
    i32 a;
    i32 b;

    union {
        i32 d;

        struct {
            u16 lo;
            u16 hi;
        } w;
    } c;
};

// FUNCTION: LEGOINDY 0x00673f10
void NuShaderObjectBaseReset(ShaderObjView00673f10 *s) {
    s->c.d = 0;
    s->c.w.hi = 0;
    s->c.w.lo = 0;
    s->b = 0;
    s->a = -1;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOINDY 0x00673f30
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed) {
    PCShaderWaterThetaStep = (f32)((f64)speed * (f64)0.1f);
}
