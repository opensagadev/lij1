// legoapi/charplatforms.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i16 g_unk009383c8 = -1;

GAMEOBJECT *CharPlatform_FindObjFromPlatID(CHARPLATFORMSYS_s *platforms, i32 id) {
    i32 i;
    if (platforms == NULL) {
        return NULL;
    }
    for (i = 0; i < platforms->platform_count; ++i) {
        if (platforms->platforms[i].object != NULL && platforms->platforms[i].platform_id == id) {
            return platforms->platforms[i].object;
        }
    }
    return NULL;
}

struct TagObjList {
    char pad0[0xc];
    i32 *entries;
};

struct TagObjDef {
    u8 pad0[0xf8 - 0x0];
    u32 flags;
};

struct TagObjInner {
    char pad0[0x24];
    TagObjDef *def;
};

struct TagObj {
    char pad0[0x50];
    TagObjList *list;
    TagObjInner *inner;
};

extern i32 g_unk00933cac;
extern i16 g_unk00934ad8;

void Unk_0060ea50(void) {
}

static f32 NuFdiv_0060ea80(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

f32 Unk_InlineUser_0060ea80(f32 a, f32 b) {
    return NuFdiv_0060ea80(a, b);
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

extern i32 g_unk009604c8;
extern GameObject_s *Player[8];

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern nuvec_s v010;

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0060eb60(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 gameapi/unk_0060ec30.cpp
static f32 FUN_0060ec30(nuvec_s *axis) {
    nuvec_s normal;
    f32 vertical;
    NuVecNorm(&normal, axis);
    vertical = NuFabs(NuVecDot(&normal, &v010));
    f32 product = (1.0f - NuSinApprox(0x4000 - (i32)(vertical * -16384.0))) * vertical;
    f32 factor = 1.0f - product;
    return factor;
}

typedef struct GIZBUILDIT_60eca0 {
    char name[0x10];
    void *parts;
    void *p14;
    void *p18;
    nuvec_s v1c;
    nuvec_s start_position;
    nuvec_s position;
    f32 bounds_radius;
    f32 step_timer;
    f32 step_duration;
    f32 f4c;
    f32 f50;
    i16 s54;
    u16 completion_score;
    i16 s58;
    i16 s5a;
    nuvec_s v5c;
    f32 f68;
    u8 anim_object_count;
    u8 build_state;
    u8 b6e;
    u8 built_object_count;
    u8 b70;
    u8 b71;

    union {
        struct {
            u8 b76_0 : 1;
            u8 turn_off_when_complete : 1;
        };

        u16 flags76;
    };

    i16 s74;
    i16 room_index;
    i16 s78;
    u16 active : 1;
    u16 visible : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 b8 : 1;
    u16 b9 : 1;
} GIZBUILDIT_60eca0;

// from lb1 gameapi/unk_005caa40.cpp
// The nearest build-it in reach. mode 1: only ones nobody is building;
// mode 2: any.
GIZBUILDIT_60eca0 *FUN_0060eca0(WORLDINFO_s *world, GameObject_s *player, i32 mode, i32 arg3) {
    if (world->giz_buildit_sys == NULL || player == NULL) {
        return NULL;
    }
    nuvec_s position = player->v80;
    f32 lower_y = player->lower_position.y;
    f32 upper_y = player->upper_position.y;
    f32 nearest_distance = 1000000.0f;
    GIZBUILDIT_60eca0 *nearest = NULL;
    nuvec_s direction;
    NuVecRotateY(&direction, &v001, (u16)player->facing_angle);
    GIZBUILDIT_60eca0 *buildit = (GIZBUILDIT_60eca0 *)world->giz_buildit_sys->buildits;
    for (i32 i = 0; i < world->giz_buildit_sys->count; i++, buildit++) {
        if (mode != 2) {
            if (!buildit->visible || !buildit->active || ((u8 *)buildit->parts)[9] == 0 ||
                ((*((u8 *)buildit + 0x72) & 0x80) && arg3 == 0)) {
                continue;
            }
            if (mode == 1) {
                if (buildit->build_state != 0 || g_unk009604c8 == -1) {
                    continue;
                }
                i32 p;
                for (p = 0; p < 8; p++) {
                    GameObject_s *object = Player[p];
                    if (object != NULL && object->b9db == g_unk009604c8 && object->techno == (TECHNO_s *)buildit) {
                        break;
                    }
                }
                if (p < 8) {
                    continue;
                }
            }
        }
        f32 height = buildit->b71 / 100.0 * buildit->bounds_radius;
        if (upper_y < buildit->start_position.y - height || lower_y > buildit->start_position.y + height) {
            continue;
        }
        f32 radius = buildit->bounds_radius + (f64)0.3f;
        nuvec_s delta;
        f32 distance = NuVecXZDistSqr(&buildit->start_position, &position, &delta);
        radius = radius * radius;
        if (distance < radius && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = buildit;
        }
    }
    return nearest;
}

extern i32 g_unk009604c8;
extern GameObject_s *Player[8];

// from lb1 gameapi/unk_005caa40.cpp
// The nearest build-it in reach. mode 1: only ones nobody is building;
// mode 2: any.

f32 Unk_InlineUser_0060ec30(nuvec_s *axis) {
    return FUN_0060ec30(axis);
}
