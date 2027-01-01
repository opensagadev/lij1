// nu2api/nu3d/unk_00673dd0.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"

#include <string.h>

#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc nu2api/nu3d/nushader.h
typedef struct shader_uniform_record_s { // size 0x5c
    const char *vertex_name;             // 0x00
    const char *fragment_name;           // 0x04
    i32 value_count;                     // 0x08
    i32 register_count;                  // 0x0c
    i32 stage_mask;                      // 0x10
    i32 register_index;                  // 0x14
    i32 binding_scope;                   // 0x18
    f32 values[16];                      // 0x1c
#ifdef __cplusplus
    bool HasRegister() const {
        return register_index >= 0;
    }
#endif
} ShaderUniformRecord;

extern ShaderUniformRecord ShaderUniformRecords[119];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shaderSemantics.cpp
ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
    i32 i;
    for (i = 0; i < 119; ++i) {
        if ((ShaderUniformRecords[i].fragment_name != NULL && strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
            (ShaderUniformRecords[i].vertex_name != NULL && strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
            return &ShaderUniformRecords[i];
        }
    }
    return NULL;
}

static void VuVecSet_00673e70(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00673e70(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00673e70(v, x, y, z, w);
}

// from lb1 nu2api/nu3d/unk_0069c950.cpp
static void Unk_00673e90(i32 *p) {
    *p = 0;
}

void Unk_InlineUser_00673e90(i32 *p) {
    Unk_00673e90(p);
}

// from lb1 nu2api/nu3d/unk_0069c950.cpp
void Unk_00673ea0(void) {
}

struct Unk0069c990Entry {
    i16 index;
    u8 pad2[12 - 2];
};

struct Unk00673eb0Table {
    u8 pad0[0x1c];
    Unk0069c990Entry entries[1];
};

// from lb1 nu2api/nu3d/unk_0069c950.cpp
static i32 Unk_00673eb0(Unk00673eb0Table *table, i32 i) {
    return table->entries[i].index >= 0;
}

i32 Unk_InlineUser_00673eb0(Unk00673eb0Table *table, i32 i) {
    return Unk_00673eb0(table, i);
}
