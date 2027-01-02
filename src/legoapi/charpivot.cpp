// legoapi/charpivot.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/characters/core/character.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static CHARPIVOT *CharPivot = 0;

struct Unk6757a0Ctx {
    u8 gap0[0x50 - 0x0];
    f32 f50;
    u8 pad54[0x58 - 0x54];
    f32 f58;
    u8 pad5c[0xf0 - 0x5c];
    u32 flags;
    u8 padf4[0x1a8 - 0xf4];
    signed char loc0;
    signed char loc1;
    u8 pad1aa[0x1c4 - 0x1aa];
    u8 state;
    u8 pad1c5[0x1c8 - 0x1c5];
};

struct Unk6757a0Data {
    char pad0[0x24];
    Unk6757a0Ctx *ctx;
};

void Unk636440(struct Unk636440Obj *obj, f32 *m, nuvec_s *out);
extern "C" f32 NuFsqrt(f32 f);

i32 RotDiff(u16 current, u16 target);
extern f32 FRAMETIME;

void CharPivot_Init(CHARPIVOT *table) {
    CharPivot = table;
    if (table != NULL) {
        for (; table->name != NULL; ++table) {
            table->character_id = (i16)CharIDFromName(table->name);
        }
    }
}

struct Unk6757a0Model {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

struct Unk6757a0Obj {
    u8 pad0[0x8];
    u8 animation[0x50 - 0x8];  // 0x08
    Unk6757a0Model *model;     // 0x50
    Unk6757a0Data *data;       // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    NUVEC position;            // 0x5c
    NUVEC velocity;            // 0x68
    u8 pad74[0x8c - 0x74];
    NUVEC start_position; // 0x8c
    u8 pad98[0x246 - 0x98];
    u16 movement_angle; // 0x246
    u8 pad248[0xb80 - 0x248];
    NUMTX locators[21]; // 0xb80
    u8 pad10c0[0x128c - 0x10c0];
    u32 flags128c; // 0x128c, 0x10 = locators are valid
    u8 pad1290[0x1506 - 0x1290];
    u16 previous_movement_angle; // 0x1506
    u8 pad1508[0x150c - 0x1508];
    i16 character_id; // 0x150c
};

// from lb1 gameapi/unk_00675470.cpp
static void CharPivot_Apply(Unk6757a0Obj *obj, NUVEC *pivot, NUVEC *out) {
    NUVEC a;
    NUVEC b;
    NUVEC c;
    i32 d = RotDiff(obj->previous_movement_angle, obj->movement_angle);
    a = *pivot;
    NuVecSub(&b, &a, &obj->position);
    NuVecRotateY(&c, &b, -d);
    NuVecAdd(&c, &c, &obj->start_position);
    NuVecSub(&b, &a, &c);
    NuVecScale(&b, &b, 1.0f / FRAMETIME);
    out->x -= b.x;
    out->z -= b.z;
}

// from lb1 gameapi/unk_00675470.cpp
void FUN_006337a0(Unk6757a0Obj *obj, NUVEC *out) {
    NUVEC a;
    NUVEC b;
    NUVEC corners[4];
    i32 state;
    f32 t;
    i32 k;
    if (obj->movement_angle == obj->previous_movement_angle) {
        return;
    }
    state = 0;
    if (obj->data->ctx->state != 0 && (obj->data->ctx->flags & 0x200000) != 0) {
        Unk636440((struct Unk636440Obj *)obj, 0, corners);
        b.x = (corners[0].x + corners[1].x) * 0.5;
        state = obj->data->ctx->state;
        b.z = (corners[0].z + corners[1].z) * 0.5;
        a.x = (corners[2].x + corners[3].x) * 0.5;
        a.z = (corners[2].z + corners[3].z) * 0.5;
    } else {
        k = obj->data->ctx->loc0;
        if (k != -1) {
            if (obj->model->points_of_interest[k] == 0) {
                return;
            }
            if ((obj->flags128c & 0x10) == 0) {
                return;
            }
            a.x = obj->locators[k].m30;
            state = 2;
            a.z = obj->locators[k].m32;
            b = a;
            k = obj->data->ctx->loc1;
            if (k != -1 && obj->model->points_of_interest[k] != 0) {
                b.x = obj->locators[k].m30;
                state = 4;
                b.z = obj->locators[k].m32;
            }
        }
    }
    if (state != 0) {
        if (state == 1) {
            t = 0.5f;
        } else if (state == 2) {
            t = 0.0f;
        } else if (state == 3) {
            t = 1.0f;
        } else {
            t = (NuFsqrt(obj->velocity.x * obj->velocity.x + obj->velocity.z * obj->velocity.z) - obj->data->ctx->f50) /
                (obj->data->ctx->f58 - obj->data->ctx->f50);
            t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
            if (state == 5) {
                t = 1.0f - t;
            }
        }
        a.x = t * (b.x - a.x) + a.x;
        a.z = a.z + (b.z - a.z) * t;
        CharPivot_Apply(obj, &a, out);
    }
    if (state == 0 && CharPivot != NULL) {
        for (CHARPIVOT *e = CharPivot; e->name != NULL; e++) {
            f32 *frame;
            if (obj->character_id == e->character_id &&
                (e->animation == -1 || ((frame = AnimPlaying((ANIMPACKET *)obj->animation, e->animation, 1, 1)) != NULL &&
                                        *frame >= e->start_frame && *frame <= e->end_frame))) {
                if (e->point_of_interest == -1) {
                    u16 angle = obj->previous_movement_angle;
                    obj->movement_angle = angle;
                    obj->facing_angle = angle;
                    obj->movement_facing_angle = angle;
                    return;
                }
                if (obj->model->points_of_interest[e->point_of_interest] != 0 && (obj->flags128c & 0x10) != 0) {
                    CharPivot_Apply(obj, (NUVEC *)&obj->locators[e->point_of_interest].m30, out);
                }
                return;
            }
        }
    }
}

struct Unk675ab0B {
    char pad0[0x24];
    char *p24;
};

struct Unk675ab0Obj {
    char pad0[0x50];
    int *p50;
    Unk675ab0B *p54;
};

// from lb1 gameapi/unk_006754a0.cpp
int FUN_00633aa0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals, int count) {
    int n = 0;
    int j = 0;
    int off = 0x38;
    do {
        if (n >= count) {
            break;
        }
        char *d = obj->p54->p24;
        int idx = d[j + 0x30];
        if (idx == -1) {
            break;
        }
        if (obj->p50[idx + 5] != 0) {
            out[n] = (char *)obj + idx * 64 + 0xbb0;
            if (flags) {
                flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
            }
            if (vals) {
                vals[n] = *(f32 *)(obj->p54->p24 + off);
            }
            n++;
        }
        j++;
        off += 4;
    } while (off < 0x48);
    return n;
}

struct gameobject_s;
extern "C" void PushAway(nuvec_s *position, f32 radius, nuvec_s *a, nuvec_s *b, gameobject_s *object, gameobject_s *skip, f32 speed,
                         u32 mask);
extern "C" void PlatOnOff(i32 platform, i32 on);
extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
struct Obj006320b0;
f32 Obj_GetAnimSpeed(Obj006320b0 *object);
void FUN_0061adf0(char *object, f32 *position, f32 *tip);
extern u32 g_unk00935634;
extern i32 g_unk00933cec;

struct Unk633b50Data {
    u8 pad0[0x58];
    f32 run_speed; // 0x58
    u8 pad5c[0x100 - 0x5c];
    u32 flags100; // 0x100
    u8 pad104[0x196 - 0x104];
    i8 locator196; // 0x196
    u8 pad197[0x1c2 - 0x197];
    i8 locator1c2; // 0x1c2
};

struct Unk633b50Type {
    u8 pad0[0x24];
    Unk633b50Data *data; // 0x24
};

struct Unk633b50Model {
    u8 pad0[0x14];
    void *locator_present[1]; // 0x14
};

struct Unk633b50Obj {
    u8 pad0[0x50];
    Unk633b50Model *model; // 0x50
    Unk633b50Type *type;   // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x21c - 0x1fd];
    f32 f21c; // 0x21c
    u8 pad220[0x254 - 0x220];
    u8 b254; // 0x254
    u8 pad255[0x258 - 0x255];
    u8 b258; // 0x258
    u8 pad259[0x9c5 - 0x259];
    i8 context; // 0x9c5
    u8 pad9c6[0xb80 - 0x9c6];
    numtx_s locators[1]; // 0xb80
    u8 padbc0[0x1378 - 0xbc0];
    u32 flags1378; // 0x1378
    u8 pad137c[0x1518 - 0x137c];
    i16 platform; // 0x1518
};

// Pushes other objects away from the character's own points (or from the weapon or swim locator).
void FUN_00633b50(gameobject_s *object, i32 weapon, i32 swimming) {
    Unk633b50Obj *o = (Unk633b50Obj *)object;
    nuvec_s *points[8] = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};
    i32 flags[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    f32 radius[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    i32 count;
    nuvec_s from;
    nuvec_s delta;
    nuvec_s side;
    nuvec_s hit;
    nuvec_s base;
    nuvec_s tips[8];
    if (o->b258 == 0 || o->b254 == 0) {
        return;
    }
    if (swimming) {
        if (!(o->flags1fc & 0x80) || g_unk00933cec == -1 || o->context != g_unk00933cec) {
            return;
        }
        i8 locator = o->type->data->locator196;
        if (locator == -1 || o->model->locator_present[locator] == NULL) {
            return;
        }
        points[0] = (nuvec_s *)&o->locators[locator].m30;
        radius[0] = 0.075f;
        flags[0] = 1;
        count = 1;
    } else if (weapon) {
        FUN_0061adf0((char *)object, &base.x, &tips[0].x);
        points[0] = tips;
        radius[0] = 0.1f;
        flags[0] = 1;
        count = 1;
    } else {
        count = FUN_00633aa0((Unk675ab0Obj *)object, (void **)points, (int *)flags, radius, 8);
    }
    for (i32 i = 0; i < count; i++) {
        nuvec_s *point = points[i];
        if (point == NULL) {
            continue;
        }
        u32 mask = 1;
        if (o->platform != -1) {
            i8 locator = o->type->data->locator1c2;
            if (locator != -1 && o->model->locator_present[locator] != NULL) {
                mask = 0x21;
            }
        }
        PushAway(point, radius[i], NULL, NULL, NULL, object, 2.0f, mask);
        if (flags[i] == 0) {
            continue;
        }
        if (!(o->flags1fc & 0x80) && !(o->flags1378 & 0x100) && !(o->type->data->flags100 & 0x10)) {
            continue;
        }
        i32 flat;
        if (flags[i] == 1) {
            from = o->position;
            if (o->f21c != 2000000.0) {
                f32 half = (f32)(radius[i] * 0.5);
                if (point->y - half < o->f21c) {
                    continue;
                }
            }
            flat = 0;
        } else {
            flat = 1;
            from.x = o->position.x;
            from.y = o->position.y;
            from.z = o->position.z;
        }
        NuVecSub(&delta, point, &from);
        if (flat) {
            delta.y = 0.0f;
        }
        NuVecNorm(&side, &delta);
        NuVecScale(&side, &side, radius[i]);
        NuVecAdd(&delta, &delta, &side);
        if (o->platform != -1) {
            PlatOnOff(o->platform, 0);
        }
        if (NewRayCastScaleYMask(&from, &delta, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f) != 0) {
            NuVecAdd(&hit, &from, &delta);
            f32 speed = 3.0f;
            if (swimming) {
                speed = (f32)(Obj_GetAnimSpeed((Obj006320b0 *)object) / o->type->data->run_speed * 1.25);
            }
            PushAway(&hit, 10.0f, NULL, NULL, object, NULL, speed, 1);
        }
        if (o->platform != -1) {
            PlatOnOff(o->platform, 1);
        }
    }
}

f32 Fabs_00633f40(f32 f) {
    f32 result;
    *(i32 *)&result = *(i32 *)&f & 0x7fffffff;
    return result;
}

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_00633f60(i32 angle) {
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
