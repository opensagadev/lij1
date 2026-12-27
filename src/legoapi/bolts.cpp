// legoapi/bolts.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/core/input/qrand.h"
#include "legoapi/items/collect/torpedo.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Bolts unit: bolts.c and the bolt runtime are one translation unit, so
   private helpers inline into their callers. C entry points keep C linkage
   via extern "C". */

extern "C" {
    typedef i32 (*BOLT_HIT_PART_FN)(BOLT *, PART *);
}
extern "C" {
    void BT_damage(NUFPAR *parser);

    void BT_duration(NUFPAR *parser);

    void BT_radius(NUFPAR *parser);

    void BT_rand_angle(NUFPAR *parser);

    void BT_scale(NUFPAR *parser);

    void BT_speed(NUFPAR *parser);
}
extern "C" {}
extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x005cca70
extern "C" void Bolt_Reflect(NUVEC *normal, NUVEC *incoming, NUVEC *out) {
    f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y + normal->z * incoming->z) * 2.0f;
    out->x = incoming->x - normal->x * twice_dot;
    out->y = incoming->y - normal->y * twice_dot;
    out->z = incoming->z - normal->z * twice_dot;
}

extern "C" {}
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00ac9558
    static BOLTTYPE *BT_bolttype = 0;

    // FUNCTION: LEGOINDY 0x005cd040
    void BT_speed(NUFPAR *parser) {
        BT_bolttype->speed = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd060
    void BT_duration(NUFPAR *parser) {
        BT_bolttype->lifetime = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd080
    void BT_radius(NUFPAR *parser) {
        BT_bolttype->radius = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd0a0
    void BT_scale(NUFPAR *parser) {
        BT_bolttype->scale = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd0c0
    void BT_rand_angle(NUFPAR *parser) {
        BT_bolttype->spread = (i32)((f64)NuFParGetFloat(parser) * (f64)(65536.0f / 360.0f));
    }

    // FUNCTION: LEGOINDY 0x005cd4b0
    void BT_damage(NUFPAR *parser) {
        BT_bolttype->damage = (u8)(NuFParGetInt(parser));
    }

    // FUNCTION: LEGOINDY 0x005cd830
    void Bolt_GetShootOrigin_Default(GAMEOBJECT *object, NUVEC *position) {
        *position = object->collision_position;
    }

    // FUNCTION: LEGOINDY 0x005cd8b0
    f32 Bolt_ObjTargetPosYAdjust(GAMEOBJECT *object) {
        f32 height = object->collision_half_height;
        f64 random = qrand();
        return (f32)(random * ((height * 2.0f) / 65535.0) - height);
    }
}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// Private rotation leaves take the matrix in EAX and angle in ECX (VC8 internal ABI).

extern "C" {}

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

struct BTVec_s {
    i32 x, y, z;
};

// Raw view of GameObject_s for the default shoot origin.
struct BTObject_s {
    u8 pad00[0x5a];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    BTVec_s collision_position; // 0x80
    u8 pad8c[0xb0 - 0x8c];
    f32 collision_height; // 0xb0
};

// FUNCTION: LEGOINDY 0x005cd860
u16 Bolt_GetShootDirection_Default(BTObject_s *object, nuvec_s *direction, BOLTTYPE_s *type) {
    if (direction != NULL) {
        direction->x = NuSinApprox(object->facing_angle);
        direction->y = 0.0f;
        direction->z = NuSinApprox(object->facing_angle + 0x4000);
    }
    return object->facing_angle;
}
