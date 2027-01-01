// legogame/unk_005c9e20.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/gameapi/anim_unk.h"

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

struct Unk5e76b0Ent {
    i16 f0;
    char pad2[2];
    i16 anim;
    char pad6[2];
    f32 lo;
    f32 hi;
    char pad10[4];
    u32 flags;
    char pad18[0x2c - 0x18];
};

struct Unk5e76b0Sub {
    char pad0[0x28];
    Unk5e76b0Ent *list;
};

struct Unk5e76b0Obj {
    char pad0[8];
    char packet[0x4c];
    Unk5e76b0Sub *sub;
};

i32 CurrentAnim(ANIMPACKET_s *packet);

// from lb1 gameapi/unk_005e5e90.cpp
i32 FUN_005c9ed0(Unk5e76b0Obj *o) {
    if (o->sub->list == 0) {
        return 0;
    }
    i32 cur = CurrentAnim((ANIMPACKET_s *)o->packet);
    if (cur == -1) {
        return 0;
    }
    f32 *pt = AnimPlaying((ANIMPACKET_s *)o->packet, cur, 1, 0);
    if (pt == 0) {
        return 0;
    }
    f32 t = *pt;
    f32 one = 1.0f;
    Unk5e76b0Ent *e = o->sub->list;
    for (; e->f0 != -1; e++) {
        if (e->anim != cur || !(e->flags & 0x10000000)) {
            continue;
        }
        if (e->hi > one && e->hi < e->lo) {
            if (e->lo <= t || e->hi >= t) {
                return 1;
            }
        } else if (e->lo <= t && (e->hi <= one || (e->hi > e->lo && e->hi >= t))) {
            return 1;
        }
    }
    return 0;
}

struct Unk5e7900Obj {
    u8 gap0[0x8 - 0x0];
    char packet[0x50 - 8];
    void *model;
    u8 gap54[0x9ba - 0x54];
    i16 anim;
    u8 pad9bc[0x9be - 0x9bc];
};

// from lb1 gameapi/unk_005e5e90.cpp
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out) {
    f32 frame = AnimListFrame((CHARACTERMODEL_s *)c->model, c->anim, 2);
    f32 *p;
    if (frame > 0.0f) {
        p = AnimPlaying((ANIMPACKET_s *)c->packet, c->anim, 1, 0);
        if (p != NULL && *p >= frame) {
            return 1;
        }
        return 0;
    }
    return 1;
}

// from lb1 gameapi/unk_005dfa40.cpp
void Unk_005ca030(void) {
}
