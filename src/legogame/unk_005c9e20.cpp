// legogame/unk_005c9e20.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct __declspec(align(16)) NUVEC4 {
    f32 x, y, z, w;

    NUVEC4() {
    }

    f32 Length() const;
    NUVEC4 operator-(const NUVEC4 &o) const;
};

inline NUVEC4 operator*(f32 s, const NUVEC4 &v) {
    NUVEC4 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 CollectMatching(Unk5c9e20Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask, i16 *out, i32 max) {
    i32 found = 0;
    for (i32 i = 0; i < n; i++) {
        if (mask == 0 || (ents[i].mask & mask) == mask) {
            if (obj->flags[i] != 0 && found < max) {
                out[found] = (i16)i;
                found++;
            }
        }
    }
    return found;
}

i32 PickRandomExcluding_005c9e80(i16 *list, i32 count, i32 exclude) {
    i32 v;
    if (list == 0 || count < 1) {
        return -1;
    }
    if (count == 1) {
        return list[0];
    }
    do {
        v = list[qrand() / (0xffff / count + 1)];
    } while (exclude != -1 && v == exclude);
    return v;
}
