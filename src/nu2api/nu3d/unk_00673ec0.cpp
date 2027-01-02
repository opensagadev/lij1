// nu2api/nu3d/unk_00673ec0.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 PCShaderWaterThetaStep = 0.26666668f;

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
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader) {
    shader->field0 = -1;
    shader->field1 = 0;
    shader->field3 = 0;
    shader->key = 0;
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
void NuShaderObjectBaseDestroy(NUSHADEROBJECTBASE *shader) {
    shader->field1 = 0;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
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

void NuShaderObjectBaseUnInit(ShaderObjView00673f10 *s) {
    s->c.d = 0;
    s->c.w.hi = 0;
    s->c.w.lo = 0;
    s->b = 0;
    s->a = -1;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed) {
    PCShaderWaterThetaStep = (f32)((f64)speed * (f64)0.1f);
}
