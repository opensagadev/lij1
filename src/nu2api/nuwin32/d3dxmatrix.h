#pragma once

#include "nu2api/nucore/common.h"

/* The D3DX matrix type with its sixteen-float constructor (only the parts used here). */
struct D3DXMATRIX { // size 0x40
    f32 m11;        // 0x00
    f32 m12;        // 0x04
    f32 m13;        // 0x08
    f32 m14;        // 0x0c
    f32 m21;        // 0x10
    f32 m22;        // 0x14
    f32 m23;        // 0x18
    f32 m24;        // 0x1c
    f32 m31;        // 0x20
    f32 m32;        // 0x24
    f32 m33;        // 0x28
    f32 m34;        // 0x2c
    f32 m41;        // 0x30
    f32 m42;        // 0x34
    f32 m43;        // 0x38
    f32 m44;        // 0x3c

    D3DXMATRIX(f32 n11, f32 n12, f32 n13, f32 n14, f32 n21, f32 n22, f32 n23, f32 n24, f32 n31, f32 n32, f32 n33, f32 n34, f32 n41, f32 n42,
               f32 n43, f32 n44) {
        m11 = n11;
        m12 = n12;
        m13 = n13;
        m14 = n14;
        m21 = n21;
        m22 = n22;
        m23 = n23;
        m24 = n24;
        m31 = n31;
        m32 = n32;
        m33 = n33;
        m34 = n34;
        m41 = n41;
        m42 = n42;
        m43 = n43;
        m44 = n44;
    }
};
