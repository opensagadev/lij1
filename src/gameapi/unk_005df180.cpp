// gameapi/unk_005df180.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"

extern char g_unk00935638[], g_unk009359b8[];
static u8 *g_unk00acc31c = 0;
static u8 *g_unk00acc320 = 0;

extern f32 FRAMETIME;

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

i32 FindNameInTable(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(g_unk00935638 + i * 0x1c, name) == 0) {
            return i;
        }
    }
    return -1;
}

i32 FindNameInTable2(const char *name) {
    for (i32 i = 0; i < 17; i++) {
        if (NuStrICmp(g_unk009359b8 + i * 0x1c, name) == 0) {
            return i;
        }
    }
    return -1;
}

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

extern u32 g_climbTypes_93564c[][7];

extern i32 (*g_climbCallback_ac943c)(void *obj);

// from lb1 gameapi/unk_005dec80.cpp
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
