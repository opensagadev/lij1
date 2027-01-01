// legoapi/shovesys.cpp: ported from saga-pc.
#include <new>
#include "legoapi/items/base/apiobject.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static f32 ShoveMaximumSpeed = 2.0f;
static f32 ShoveMaximumPenetration = 0.1f;
static f32 ShoveCollisionExpansion = 0.1f;

typedef struct shove_object_s { // size 0x18
    nuhspecial_s *special;      // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    i16 platform_id;            // 0x14
    i16 padding;                // 0x16
} SHOVE_OBJECT;

typedef struct shove_system_s { // size 0x184
    SHOVE_OBJECT objects[16];   // 0x000
    i32 count;                  // 0x180
} SHOVE_SYSTEM;

static SHOVE_SYSTEM ShoveSystem = {0};

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 ShovesysFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

void ShoveSystemCheckGameObject(GAMEOBJECT *object) {
    f32 best_penetration = 0.0f;
    SHOVE_OBJECT *shove;
    i32 i;
    if (object->flags_ef0 & APIOBJECT_IGNORE_SHOVE_SYSTEM) {
        return;
    }
    for (i = 0, shove = ShoveSystem.objects; i < ShoveSystem.count; ++i, ++shove) {
        f64 reach;
        f32 delta;
        f32 absolute_x;
        f32 absolute_z;
        f32 distance;
        f32 penetration;
        f32 speed;
        NUVEC offset;
        NUMTX *matrix;
        NUVEC minimum;
        NUVEC maximum;
        NUVEC point;
        if (shove->platform_id != -1 && shove->platform_id == object->supporting_platform_id && object->contact_normal.y > 0.707f) {
            continue;
        }
        delta = object->collision_position.x - shove->position.x;
        absolute_x = ShovesysFabs(delta);
        reach = (f64)object->bounds_radius + shove->radius + ShoveCollisionExpansion;
        if (!(reach > absolute_x)) {
            continue;
        }
        delta = object->collision_position.z - shove->position.z;
        absolute_z = ShovesysFabs(delta);
        if (!(reach > absolute_z)) {
            continue;
        }
        if (!(object->collision_min.y < shove->position.y + shove->radius)) {
            continue;
        }
        matrix = NuSpecialGetDrawMtx(shove->special);
        NuSpecialGetBounds(shove->special, &minimum, &maximum);
        if (!BoundingBoxToLine(&minimum, &maximum, matrix, &object->collision_min, &object->collision_max,
                               object->bounds_radius + ShoveCollisionExpansion, &point)) {
            continue;
        }
        if (point.x == 0.0f && point.y == 0.0f && point.z == 0.0f) {
            point = object->collision_position;
        } else {
            NuVecMtxTransform(&point, &point, matrix);
        }
        offset.x = point.x - shove->position.x;
        offset.z = point.z - shove->position.z;
        if (offset.x == 0.0f && offset.z == 0.0f) {
            object->movement_direction_x = ShoveMaximumSpeed;
            object->movement_direction_z = 0.0f;
            object->excluded_platform_id = shove->platform_id;
            return;
        }
        distance = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
        penetration = shove->radius + ShoveCollisionExpansion - distance;
        if (!(penetration > best_penetration)) {
            continue;
        }
        best_penetration = penetration;
        if (penetration > ShoveMaximumPenetration) {
            penetration = ShoveMaximumPenetration;
        }
        speed = (penetration * ShoveMaximumSpeed) / ShoveMaximumPenetration;
        object->movement_direction_x = (offset.x * speed) / distance;
        object->movement_direction_z = (offset.z * speed) / distance;
        object->excluded_platform_id = shove->platform_id;
    }
}

#define NUSINAPPROX_LINKAGE static

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_0060cc70(i32 angle) {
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

extern i32 g_unk00ad0eb0;

struct Unk636f40V3 {
    u32 x, y, z;
};

struct Unk006370f0Ent {
    u32 x, y, z;
    f32 r, r2;
};

extern Unk006370f0Ent g_unk00ad0a70[16];
struct AIVec;

class bugThing {
  public:
    void BugPitAddLight(AIVec &at, f32 radius, f32 light);
};

struct Unk636f40Aux {
    char pad0[0x30];
    bugThing bugs;
};

struct Unk636f40World {
    u8 gap0[0x5220 - 0x0];
    Unk636f40Aux *aux;
};

struct WORLDINFO_s {
    u8 pad0[0x5330 - 0x0];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct Entry006663a0 *GizFlock_AddDynamicAntinodeSphere(struct Owner006663a0 *o, struct Entry006663a0 *src, f32 val);

struct __declspec(align(16)) Unk636f40V4 {
    f32 x, y, z, w;
};

struct TIMER_s {
    union {
        struct {
            f32 time_elapsed;
            f32 last_time_elapsed;
            f32 time_elapsed_mod_seconds;
        };

        nuvec_s elapsed_components;
    };

    i32 update_count;
};
extern struct TIMER_s g_unk00a90ca8;

// from lb1 gameapi/unk_00636e70.cpp
void FUN_0060cd40(f32 *pos, f32 r) {
    if (pos != 0) {
        if (g_unk00ad0eb0 < 16) {
            i32 i = g_unk00ad0eb0;
            Unk636f40V3 *temp2 = (Unk636f40V3 *)&g_unk00ad0a70[i];

            *temp2 = *(Unk636f40V3 *)pos;
            g_unk00ad0a70[i].r = r;
            f32 r2 = r * r;
            g_unk00ad0eb0 = i + 1;
            g_unk00ad0a70[i].r2 = r2;
        }
        Unk636f40World *w = (Unk636f40World *)WorldInfo_CurrentlyActive();
        if (w != 0) {
            GizFlock_AddDynamicAntinodeSphere((struct Owner006663a0 *)w, (struct Entry006663a0 *)pos, r);
        }
        Unk636f40Aux *a = w->aux;
        if (a != 0) {
            Unk636f40V3 t = *(Unk636f40V3 *)pos;
            nuvec_s f;
            f.x = *(f32 *)&t.x;
            f.y = *(f32 *)&t.y;
            Unk636f40V4 v;
            v.x = f.x;
            f.z = *(f32 *)&t.z;
            v.y = f.y;
            v.z = f.z;
            v.w = 1.0f;
            a->bugs.BugPitAddLight(*(AIVec *)&v, r, g_unk00a90ca8.time_elapsed);
        }
    }
}
