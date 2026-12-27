// nu2api/nu3d/unk_0066a840.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nu2api_types.h"
struct Unk693340Desc;
struct Unk66a940Mtl;

struct PC_SHADER_MATERIAL_DESC {
    u8 pad0[0x44];
    u8 layer_index[3]; // 0x44, 0xff = layer absent
    u8 pad47[0x13c - 0x47];
    u32 flags; // 0x13c
    u8 pad140[0x1b4 - 0x140];
    u8 byte1b4; // 0x1b4
    u8 pad1b5[0x1b8 - 0x1b5];
    u32 layer_flags; // 0x1b8, bit 0x40 << layer - 1
};

class PC_SHADER_MATERIAL_FILTER {
  public:
    PC_SHADER_MATERIAL_DESC *desc;

    bool HasVertexSkin();
    bool HasVertexSkinAlt();
    bool UnfilteredHasLayer(i32 layer);
    bool HasVertexRaw();
    bool HasVertexGroup();
    bool HasWaterCoefAmplitude();
    bool HasVertexPlant();
    i32 Unk_0066a8b0();
    i32 HasShadowSetLayer(i32 layer);
};

// Layout of ShaderMtlDescFilter (0x20 B); the shared header only models it as
// eight words.
struct Unk693340Filter {
    Unk693340Desc *desc; // 0x00
    Unk66a940Mtl *mtl;   // 0x04
    i32 f8;              // 0x08
    i32 a;               // 0x0c
    u8 b10, b11, b12, b13, b14, b15, b16, b17, b18;
    u8 pad19[3];
    i32 b; // 0x1c
};

// FUNCTION: LEGOINDY 0x0066a840
bool PC_SHADER_MATERIAL_FILTER::HasVertexRaw() {
    return (desc->flags >> 18) & 1;
}

// FUNCTION: LEGOINDY 0x0066a850
bool PC_SHADER_MATERIAL_FILTER::HasVertexSkin() {
    u32 f = desc->flags;
    return (f & 0x30000) != 0 && (f & 0x400000) == 0;
}

// FUNCTION: LEGOINDY 0x0066a870
bool PC_SHADER_MATERIAL_FILTER::HasVertexSkinAlt() {
    u32 f = desc->flags;
    return (f & 0x30000) != 0 && (f & 0x400000) != 0;
}

// FUNCTION: LEGOINDY 0x0066a890
bool PC_SHADER_MATERIAL_FILTER::HasVertexGroup() {
    return (desc->flags >> 19) & 1;
}

// FUNCTION: LEGOINDY 0x0066a8a0
bool PC_SHADER_MATERIAL_FILTER::HasWaterCoefAmplitude() {
    return (desc->flags >> 24) & 1;
}

// FUNCTION: LEGOINDY 0x0066a8b0
i32 PC_SHADER_MATERIAL_FILTER::Unk_0066a8b0() {
    return (desc->byte1b4 & 0xf) != 0;
}

// FUNCTION: LEGOINDY 0x0066a8d0
i32 PC_SHADER_MATERIAL_FILTER::HasShadowSetLayer(i32 layer) {
    if (layer == 0) {
        return desc->byte1b4 & 1;
    }
    return 0;
}

struct Unk0066a8f0Obj {
    u8 pad0[0x10];
    u8 byte10; // 0x10
    i32 Unk0066a8f0() const;
};

// FUNCTION: LEGOINDY 0x0066a8f0
i32 Unk0066a8f0Obj::Unk0066a8f0() const {
    return byte10 == 0;
}

// FUNCTION: LEGOINDY 0x0066a900
bool PC_SHADER_MATERIAL_FILTER::HasVertexPlant() {
    return (desc->flags >> 25) & 1;
}

struct Unk0066a910Obj {
    PC_SHADER_MATERIAL_DESC *desc;
    u8 pad4[0x10 - 4];
    u8 byte10; // 0x10
    u8 pad11[0x16 - 0x11];
    u8 byte16; // 0x16
    i32 Unk0066a910() const;
};

// FUNCTION: LEGOINDY 0x0066a910
i32 Unk0066a910Obj::Unk0066a910() const {
    if (byte10 == 0 && byte16 == 0) {
        return desc->layer_flags >> 31;
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

// FUNCTION: LEGOINDY 0x0066a930
i32 FUN_0066a930(void) {
    return g_unk009cc4c4;
}

struct Unk693340Desc {
    char pad0[0x13c];
    u32 vf;
};

// Not paired with a LIJ1 address: the functions here need it.
static inline u8 Sh18(Unk693340Desc *d) {
    return d->vf >> 0x12;
}

struct Unk66a940Mtl {
    char pad0[0x40];
    u32 word;
    char pad44[0x26e - 0x44];
    u8 f26e;
};

// FUNCTION: LEGOINDY 0x0066a940
void ShaderMtlDescFilter::Init(nushadermtldesc_s const *desc_, numtl_s const *mtl_, i32 a, i32 b) {
    Unk693340Filter *f = (Unk693340Filter *)this;
    Unk693340Desc *desc = (Unk693340Desc *)desc_;
    Unk66a940Mtl *mtl = (Unk66a940Mtl *)mtl_;
    f->desc = desc;
    f->mtl = mtl;
    f->f8 = g_unk009cc4c4;
    f->b = b;
    f->a = a;
    u8 b10;
    if ((Sh18(desc) & 1) == 0 && (a & 1) != 0) {
        b10 = 1;
    } else {
        b10 = 0;
    }
    f->b10 = b10;
    u8 b15;
    u32 m;
    if ((Sh18(desc) & 1) == 0 && b10 == 0 && ((m = mtl->word >> 0xe & 3) == 0 || m == 2) && (a & 0x10) != 0) {
        b15 = 1;
    } else {
        b15 = 0;
    }
    f->b15 = b15;
    f->b16 = 0;
    if (b15) {
        f->b11 = 1;
        f->b12 = 1;
        f->b13 = 0;
        f->b14 = 1;
    } else {
        f->b11 = 0;
        u8 b12;
        if ((Sh18(desc) & 1) == 0 && b10 == 0 && ((m = mtl->word >> 0xe & 3) == 0 || m == 2) && (a & 0x10) != 0) {
            b12 = 1;
        } else {
            b12 = 0;
        }
        f->b12 = b12;
        u8 b13;
        if ((Sh18(desc) & 1) == 0 && b10 == 0 && ((m = mtl->word >> 0xe & 3) == 0 || m == 2) && (a & 0x20) != 0) {
            b13 = 1;
        } else {
            b13 = 0;
        }
        f->b14 = b12;
        f->b13 = b13;
    }
    f->b17 = (mtl->word & 0xf) != 0 && (mtl->f26e & 1) == 0;
    f->b18 = b10 == 0;
    if (f->b12) {
        f->b18++;
    }
    if (f->b11) {
        f->b18++;
    }
    if (f->b14) {
        f->b18++;
    }
    if (f->b13) {
        f->b18++;
    }
    if (b10) {
        f->b18 = 1;
    }
}

// from saga-pc nu2api/nushadermanager_gen.cpp
// FUNCTION: LEGOINDY 0x0066aaa0
bool PC_SHADER_MATERIAL_FILTER::UnfilteredHasLayer(i32 layer) {
    switch (layer) {
        case 0:
            return true;
        case 1:
            return (desc->layer_flags & 0x40) != 0 && desc->layer_index[0] != 0xff;
        case 2:
            return (desc->layer_flags & 0x80) != 0 && desc->layer_index[1] != 0xff;
        case 3:
            return (desc->layer_flags & 0x100) != 0 && desc->layer_index[2] != 0xff;
        default:
            return false;
    }
}

struct LayerOwnerView {
    char pad0[4];
    i32 f4, f8, fc, f10;
    char pad14[0x1b4 - 0x14];
    u8 flags1b4;
};

struct LayerOtherView {
    char pad0[0x74];
    i16 s74;
};

struct LayerCheck {
    LayerOwnerView *owner;
    LayerOtherView *other;
    i32 f8;
    char padc[4];
    u8 b10;
    char pad11[0x1c - 0x11];
    i32 f1c;
    bool Check(i32 idx);
};

// FUNCTION: LEGOINDY 0x0066ab20
bool LayerCheck::Check(i32 idx) {
    if (idx == 0 || f8 > 1) {
        if (b10 == 0 || (owner->flags1b4 & 0xf) != 0) {
            switch (idx) {
                case 0:
                    return owner->f4 > f1c || (other != 0 && other->s74 > f1c);
                case 1:
                    return owner->f8 > f1c;
                case 2:
                    return owner->fc > f1c;
                case 3:
                    return owner->f10 > f1c;
            }
        }
    }
    return false;
}
