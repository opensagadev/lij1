// nu2api/nu3d/unk_0066abe0.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d/unk_lb1x006935c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
struct PC_SHADER_KEY_VERTEX {
    u8 bytes[4];
    PC_SHADER_KEY_VERTEX(i32 vertex_flags);
};

class PC_SHADER_MATERIAL_FILTER {
  public:
    // The vertex format word; the bit names follow saga-pc's getters.
    struct VertexBits {
        u32 unk0 : 8;
        u32 has_diffuse : 1;
        u32 tex_coord_sets : 2;
        u32 unk11 : 5;
        u32 skin_a : 1;
        u32 skin_b : 1;
        u32 raw : 1;
        u32 group : 1;
        u32 unk20 : 2;
        u32 skin_alt : 1;
        u32 unk23 : 1;
        u32 water : 1;
        u32 plant : 1;
        u32 unk26 : 6;
    };

    struct Desc {
        u8 pad0[0x38];
        i32 unk38;
        u8 pad3c[0xc];
        i32 unk48;
        u8 pad4c[0xf0];

        union {
            u32 flags13c;
            VertexBits vertex;
        };

        u8 pad140[0x74];
        u8 flags1b4;
        u8 pad1b5[3];
        u32 flags1b8;
        u32 flags1bc;
        u8 pad1c0[0x24];
        i32 extra_texture;
        i32 environment_texture;
    };

    Desc *desc;
    u32 pad4;
    i32 count;
    u32 padc;
    u8 filtered;
    u8 flag11;
    u8 flag12;
    u8 flag13;
    u8 flag14;
    u8 flag15;
    u8 flag16;
    u8 flag17;
    u32 pad18;
    i32 unk1c;

    // Force-inlined copies of the layer tests GetVertexFlags expands.
    __forceinline bool LayerPresent(i32 layer) {
        switch (layer) {
            case 0:
                return true;
            case 1:
                return (desc->flags1b8 & 0x40) && ((u8 *)desc)[0x44] != 0xff;
            case 2:
                return (desc->flags1b8 & 0x80) && ((u8 *)desc)[0x45] != 0xff;
            case 3:
                return (desc->flags1b8 & 0x100) && ((u8 *)desc)[0x46] != 0xff;
            default:
                return false;
        }
    }

    __forceinline bool LayerUsed(i32 layer) {
        if (layer != 0 && count <= 1) {
            return false;
        }
        if (filtered) {
            return LayerPresent(layer) && layer == 0 && (desc->flags1b4 & 1);
        }
        return LayerPresent(layer);
    }

    __forceinline bool EnoughLayers(i32 layer) {
        if (filtered && (desc->flags1b4 & 0xf) == 0) {
            return false;
        }
        return LayerUsed(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer;
    }

    __forceinline bool LayerVertexFlag8(i32 layer) {
        if ((filtered && (desc->flags1b4 & 0xf) == 0) || layer != 0) {
            return false;
        }
        return (desc->flags13c >> 8) & 1 ? true : false;
    }

    bool HasVertexRaw() {
        return desc->vertex.raw;
    }

    bool HasVertexSkin() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && !desc->vertex.skin_alt;
    }

    bool HasVertexSkinAlt() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && desc->vertex.skin_alt;
    }

    bool HasVertexGroup() {
        return desc->vertex.group;
    }

    bool HasWaterCoefAmplitude() {
        return desc->vertex.water;
    }

    bool HasVertexPlant() {
        return desc->vertex.plant;
    }

    u8 HasPrelightFx() {
        return filtered || flag16 ? 0 : (u8)(desc->flags1b8 >> 31);
    }

    u32 GetVertexFlags();
    bool HasLayerVertexFlag8(i32 layer);

    struct LayerWord {
        u32 flags;
        u32 flags4;
    };

    LayerWord GetLayerWord();

    bool UnfilteredHasLayer(i32 layer);
    __declspec(noinline) bool HasLayer(i32 layer);
    i32 HasEnoughLayers(i32 layer);
    i32 Unk_0066ae40();
    i32 Unk_0066ae90();
    i32 Unk_0066aea0();
    i32 Unk_0066aeb0();
    i32 Unk_0066aec0();
    i32 Unk_0066b050();
    i32 Unk_0066ae60();
    i32 Unk_0066aed0();
    i32 Unk_0066aef0();
    i32 Unk_0066af10();
    i32 Unk_0066af30();
    i32 Unk_0066af50();
    i32 Unk_0066af80();
    i32 Unk_0066afa0();
    i32 Unk_0066afd0();
    i32 Unk_0066aff0();
    i32 Unk_0066b010();
    bool HasExtraTexture();
    bool HasEnvironmentTexture();
};

// FUNCTION: LEGOINDY 0x0066abe0
bool PC_SHADER_MATERIAL_FILTER::HasLayerVertexFlag8(i32 layer) {
    if ((filtered && (desc->flags1b4 & 0xf) == 0) || layer != 0) {
        return false;
    }
    u32 flag8 = (desc->flags13c >> 8) & 1;
    return flag8;
}

// FUNCTION: LEGOINDY 0x0066ac10
bool PC_SHADER_MATERIAL_FILTER::HasLayer(i32 layer) {
    if (layer != 0 && count <= 1) {
        return false;
    }
    bool r = UnfilteredHasLayer(layer);
    if (filtered) {
        return r && (layer == 0 ? desc->flags1b4 & 1 : 0);
    }
    return r;
}

// FUNCTION: LEGOINDY 0x0066ac60
i32 PC_SHADER_MATERIAL_FILTER::HasEnoughLayers(i32 layer) {
    if (filtered && (desc->flags1b4 & 0xf) == 0) {
        return 0;
    }
    if (HasLayer(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0066acb0
u32 PC_SHADER_MATERIAL_FILTER::GetVertexFlags() {
    u32 result = 0;
    if (HasVertexRaw()) {
        result |= 1;
    }
    if (HasVertexSkin()) {
        result |= 2;
    }
    if (EnoughLayers(1)) {
        result |= 4;
    }
    if (EnoughLayers(2)) {
        result |= 8;
    }
    if (EnoughLayers(3)) {
        result |= 0x10;
    }
    if (HasVertexSkinAlt()) {
        result |= 0x40;
    }
    if (HasVertexGroup()) {
        result |= 0x80;
    }
    if (HasWaterCoefAmplitude()) {
        result |= 0x100;
    }
    if (HasVertexPlant()) {
        result |= 0x400;
    }
    if (HasPrelightFx()) {
        result |= 0x800;
    }
    if (LayerVertexFlag8(0)) {
        result |= 0x1000;
    }
    return result;
}

struct Unk_0066ae30_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0066ae30
i32 Unk_0066ae30_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x0066ae40
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066ae40() {
    return filtered != 0;
}

// FUNCTION: LEGOINDY 0x0066ae50
u8 Unk_0066ae50(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x0066ae60
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066ae60() {
    if (filtered) {
        return 0;
    }
    return desc->unk48 > unk1c;
}

// FUNCTION: LEGOINDY 0x0066ae80
u8 Unk_0066ae80(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x0066ae90
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066ae90() {
    return flag12 != 0;
}

// FUNCTION: LEGOINDY 0x0066aea0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066aea0() {
    return flag14 != 0;
}

// FUNCTION: LEGOINDY 0x0066aeb0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066aeb0() {
    return flag13 != 0;
}

// FUNCTION: LEGOINDY 0x0066aec0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066aec0() {
    return flag17 != 0;
}

// FUNCTION: LEGOINDY 0x0066aed0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066aed0() {
    if (filtered) {
        return 0;
    }
    return (desc->flags1b4 >> 4) & 7;
}

// FUNCTION: LEGOINDY 0x0066aef0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066aef0() {
    if (filtered) {
        return 0;
    }
    return desc->flags1b4 >> 7;
}

// FUNCTION: LEGOINDY 0x0066af10
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066af10() {
    if (filtered) {
        return 0;
    }
    return (desc->flags1b8 >> 20) & 1;
}

// FUNCTION: LEGOINDY 0x0066af30
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066af30() {
    if (filtered) {
        return 0;
    }
    return (desc->flags1b8 >> 1) & 1;
}

// FUNCTION: LEGOINDY 0x0066af50
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066af50() {
    if (!filtered && (desc->flags1b8 & 2) && desc->unk38 > unk1c) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0066af80
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066af80() {
    if (filtered) {
        return 0;
    }
    return desc->flags1b8 & 1;
}

// FUNCTION: LEGOINDY 0x0066afa0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066afa0() {
    if (!filtered && (desc->flags1b8 & 1) && desc->unk38 > unk1c) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0066afd0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066afd0() {
    if (!filtered && !flag16) {
        return (desc->flags1b8 >> 14) & 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0066aff0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066aff0() {
    if (filtered) {
        return 0;
    }
    return (desc->flags1b8 >> 13) & 1;
}

// FUNCTION: LEGOINDY 0x0066b010
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066b010() {
    if (filtered) {
        return 0;
    }
    return (desc->flags1b8 >> 21) & 1;
}

// FUNCTION: LEGOINDY 0x0066b030
bool PC_SHADER_MATERIAL_FILTER::HasExtraTexture() {
    return desc->extra_texture > 0;
}

// FUNCTION: LEGOINDY 0x0066b040
bool PC_SHADER_MATERIAL_FILTER::HasEnvironmentTexture() {
    return desc->environment_texture > 0;
}

// FUNCTION: LEGOINDY 0x0066b050
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066b050() {
    return (desc->flags1bc >> 11) & 1;
}

struct Unk0066b0a0Pair {
    u32 lo, hi;
};

struct Unk0066b0a0Key {
    Unk0066b0a0Pair pair;
    Unk0066b0a0Key *Set(Unk0066b0a0Pair value);
};

// FUNCTION: LEGOINDY 0x0066b0a0
Unk0066b0a0Key *Unk0066b0a0Key::Set(Unk0066b0a0Pair value) {
    NuMemCpy(this, &value, sizeof(value));
    return this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOINDY 0x0066b0c0
PC_SHADER_KEY_VERTEX::PC_SHADER_KEY_VERTEX(i32 vertex_flags) {
    bytes[0] = vertex_flags;
    bytes[1] = vertex_flags >> 8;
    bytes[2] = vertex_flags >> 16;
    bytes[3] = vertex_flags >> 24;
}

#include <string.h>

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
class PC_SHADER_KEY_BYTES {
  public:
    u8 bytes[104];
    PC_SHADER_KEY_BYTES();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOINDY 0x0066b0f0
PC_SHADER_KEY_BYTES::PC_SHADER_KEY_BYTES() {
    memset(this, 0, sizeof(*this));
}

// GLOBAL: LEGOINDY 0x0096be1c
extern u32 ShaderProgramHashPC[4];
// GLOBAL: LEGOINDY 0x00ad5900
extern "C" u8 NuShaderKeyHash[16];

class CRC16 {
  public:
    static u32 hash(const unsigned char *, i32);
    static u32 hashInverse(const unsigned char *, i32);
};

// GLOBAL: LEGOINDY 0x0096be1c
extern u32 g_unk0096be1c;
// GLOBAL: LEGOINDY 0x0096be20
extern u32 g_unk0096be20;

struct Unk66b110Key {
    u32 w0;
    u8 b4[8];
    u32 wc;
    u32 w10;
    u8 b14;
    u8 pad15[0x68 - 0x15];
};

// FUNCTION: LEGOINDY 0x0066b110
void FUN_0066b110(u32 *out, u32 a, u32 b) {
    u32 tmp[2];
    Unk66b110Key key;
    memset(&key, 0, sizeof(key));
    key.wc = g_unk0096be1c;
    key.w10 = g_unk0096be20;
    tmp[0] = a;
    key.b14 = 1;
    tmp[1] = b;
    NuMemCpy(key.b4, tmp, 8);
    *out = (i16)CRC16::hashInverse((const unsigned char *)&key, 0x68) << 16;
    *out |= (u16)CRC16::hash((const unsigned char *)&key, 0x68);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOINDY 0x0066b1b0
extern "C" void NuShaderObjectKeySetUberShaderHash(const u8 *hash) {
    if (hash == NULL) {
        hash = NuShaderKeyHash;
    }
    for (i32 i = 0; i < 16; i++) {
        reinterpret_cast<u8 *>(ShaderProgramHashPC)[i] = hash[i];
    }
}
