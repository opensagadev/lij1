// gameapi/unk_005dec80.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"

struct SurfaceInfolb1x005f8fb0 {
    u32 flags;
    char pad[0x18];
};

struct Objlb1x005f8fb0 {
    char pad0[0x84];
    f32 a;
    char pad1[0x220 - 0x88];
    f32 b;
    char pad2[0x24f - 0x224];
    char surface;
};

struct WorldOffsetInner {
    char pad0[0xe0];
    f32 off_x;
    f32 off_z;
};

struct WorldOffsetView {
    char pad0[0x12c];
    WorldOffsetInner *inner;
    char pad1[0x5304 - 0x130];
    i32 enabled;
};

// GLOBAL: LEGOINDY 0x009334d4
extern u32 LAYER_HOVERIGNORE;
// GLOBAL: LEGOINDY 0x00acc30c
extern u32 g_unkacc30c;
// GLOBAL: LEGOINDY 0x00acc310
extern u32 g_unkacc310;

struct Ent005dec80 {
    u8 flags;
    char pad[0x1b];
};

// GLOBAL: LEGOINDY 0x0093564c
extern Ent005dec80 g_unk0093564c[];

// FUNCTION: LEGOINDY 0x005dec80
void FUN_005dec80() {
    u32 i;
    LAYER_HOVERIGNORE = 0x10;
    g_unkacc30c = 0;
    g_unkacc310 = 0;
    for (i = 0; i < 32; ++i) {
        i32 surface_bit = 1 << i;
        if (g_unk0093564c[i].flags & 4) {
            g_unkacc30c |= surface_bit;
        } else {
            g_unkacc310 |= surface_bit;
        }
    }
}

// The fields of GameObject_s the surface functions touch.
struct SurfaceObjView {
    char pad0[0x54];
    char *character_data;
    char pad58[0x5c - 0x58];
    nuvec_s position;
    char pad68[0x21c - 0x68];
    f32 floor_height;
    f32 water_height;
    f32 roof_height;
    char pad228[0x24f - 0x228];
    i8 ground_layer;
    i8 roof_surface_id;
    u8 jump_animation_state;
    u8 in_water;
    u8 water_intersects;
    char pad254[0x132c - 0x254];
    u8 raw_surface_id;
    char pad132d[0x1418 - 0x132d];
    u32 flags1418_0 : 28;
    u32 flag_surface6 : 1;
    u32 flags1418_29 : 3;
    char pad141c[0x144c - 0x141c];
    nuvec_s surface_normal;
    nuvec_s water_normal;
    char pad1464[0x1548 - 0x1464];
    f32 reflection_height;
    char pad154c[0x159e - 0x154c];
    i16 shadow_pitch;
    i16 shadow_roll;
    i16 surface_pitch;
    i16 surface_roll;
    i16 tilt_target_pitch;
    i16 tilt_target_roll;
    char pad15aa[0x15b8 - 0x15aa];
    i16 terrain_platform_id;
    char pad15ba[0x15c3 - 0x15ba];
    u8 reflection_enabled;
};

struct Unklb1x_5f8_e80View {
    char pad0[0x60];
    f32 f60;
    char pad64[0x6c - 0x64];
    f32 f6c;
    char pad70[0x84 - 0x70];
    f32 f84;
    char pad88[0x9c - 0x88];
    f32 f9c;
    char pada0[0xa8 - 0xa0];
    f32 fa8;
    char padac[0x17c - 0xac];
    f32 f17c;
    char pad180[0x21c - 0x180];
    f32 f21c;
    char pad220[0x1524 - 0x220];
    f32 f1524;
};

// GLOBAL: LEGOINDY 0x009359b8
extern char g_unk00935638[], g_unk009359b8[];
// GLOBAL: LEGOINDY 0x00acc31c
static u8 *g_unk00acc31c = 0;
// GLOBAL: LEGOINDY 0x00acc320
static u8 *g_unk00acc320 = 0;

struct Unklb1x_5f9_060View {
    char pad0[0x60];
    f32 f60;
    char pad64[0x220 - 0x64];
    f32 f220;
    char pad224[0x24f - 0x224];
    char f24f;
};

struct Unk5f9000Entry {
    u32 flags;
    char pad4[0x1c - 4];
};

struct Unklb1x_5f9_000View {
    char pad0[0x17c];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x220 - 0x18c];
    f32 f220;
    char pad224[0x24f - 0x224];
    char f24f;
};

struct Unklb1x_5f9_090View {
    char pad0[0x80];
    char v80[0xc];
    char pad8c[0x1e0 - 0x8c];
    f32 f1e0;
    char pad1e4[0x21c - 0x1e4];
    f32 f21c;
    f32 f220;
};

extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x005df180
void Surface_Deflect(NUVEC *normal, NUVEC *movement, NUVEC *result, i32 mode) {
    f32 correction;
    correction = (-movement->x * normal->x) + (-movement->y * normal->y) + (-movement->z * normal->z);
    if (mode == 2) {
        correction = correction + FRAMETIME * (f64)0.015f;
    } else if (mode == 1) {
        correction = correction - FRAMETIME * (f64)0.006f;
    }
    result->x = movement->x + normal->x * correction;
    result->y = movement->y + normal->y * correction;
    result->z = movement->z + normal->z * correction;
}

// FUNCTION: LEGOINDY 0x005df210
i32 FindNameInTable(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(g_unk00935638 + i * 0x1c, name) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005df250
i32 FindNameInTable2(const char *name) {
    for (i32 i = 0; i < 17; i++) {
        if (NuStrICmp(g_unk009359b8 + i * 0x1c, name) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005df5c0
void CopyTables_005df5c0(u8 **cursor) {
    u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
    *cursor = p;
    g_unk00acc31c = p;
    NuMemCpy(p, g_unk00935638, 0x380);
    p = (u8 *)(((u32)*cursor + 0x383) & ~3);
    *cursor = p;
    g_unk00acc320 = p;
    NuMemCpy(p, g_unk009359b8, 0x1dc);
    *cursor += 0x1dc;
}

struct Fparlb1x005f95d0 {
    char pad0[0x910];
    char *word; // 0x910
};

#pragma intrinsic(fabs)

i32 FindNameInTable(const char *name);

i32 FindNameInTable2(const char *name);

struct Unk005f9e70Entry {
    f32 v[7];
};

struct Objlb1x005f9ce0 {
    char pad0[0x5a];
    u16 ang;
    char pad1[0x1e0 - 0x5c];
    f32 f1e0;
    char pad2[0x24d - 0x1e4];
    u8 b24d;
    char pad3[0x94c - 0x24e];
    f32 vx;
    char pad4[4];
    f32 vz;
    char pad5[0x1440 - 0x958];
    f32 ox;
    char pad6[4];
    f32 oz;
};

extern u32 g_climbTypes_93564c[][7];

extern i32 (*g_climbCallback_ac943c)(void *obj);

// from lb1 gameapi/unk_005dec80.cpp
// FUNCTION: LEGOINDY 0x005df990
static i32 ClimbTypeAllowed(u32 type, void *obj) {
    if (type <= 0x1f && (g_climbTypes_93564c[type][0] & 0x400)) {
        if (type == 5 && g_climbCallback_ac943c != 0 && g_climbCallback_ac943c(obj) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

i32 Unk_InlineUser_005df990(u32 type, void *obj) {
    return ClimbTypeAllowed(type, obj);
}
