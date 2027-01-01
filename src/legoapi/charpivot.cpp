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
