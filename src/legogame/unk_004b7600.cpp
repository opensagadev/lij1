// legogame/unk_004b7600.cpp: ported from lb1.
#include <new>
struct WORLDINFO_s;
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

// Raw view of the WORLDINFO_s level buffer (0x104).
struct HTWORLD_s {
    u8 pad0[0x104];
    variptr_u buf;     // 0x104
    variptr_u buf_end; // 0x108
};

class DynamicMaterialManager {
  public:
    static u32 StringToHash(char const *str);
    static i32 IsDynamicMaterial(numtl_s *mtl);
    numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

    static DynamicMaterialManager m_oSingleton;

    numtl_s *mtls[2]; // 0x0, LIJ1 has room for 2 (TCS for 0x20)
};

struct HiresTexture {
    HiresTexture() : tid(0), name(0) {
    }

    WORLDINFO_s *world; // 0x0
    i32 tid;            // 0x4
    char *name;         // 0x8
};

class HiresTextureManager {
    HiresTexture *textures[0x10]; // 0x00
    u8 pad40[0xe0 - 0x40];

  public:
    i32 IsLoaded(char *name, WORLDINFO_s *world);
    i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
};

i32 DynamicMaterialManager::IsDynamicMaterial(numtl_s *mtl) {
    if (mtl != 0) {
        for (i32 i = 0; i < 2; i++) {
            if (m_oSingleton.mtls[i] == mtl) {
                return 1;
            }
        }
    }
    return 0;
}

void Unk_004b7900(void) {
}

f32 Unk_InlineUser_004b7910(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_004b7930(f32 f) {
    return NuFsign(f);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_004b7b30(i32 angle) {
    return NuSinApprox(angle);
}
