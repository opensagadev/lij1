// nu2api/nu3d/unk_00702760.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/nuthread.h"
#include <xmmintrin.h>

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numath_types.h"
#include <stdio.h>
#include <string.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuanim_gen.cpp"

typedef struct nuanimcurveset_s NUANIMCURVESET;

typedef struct nuanimdatachunk_s {
    int curve_set_count;         // 0x00
    int unk04;                   // 0x04
    NUANIMCURVESET **curve_sets; // 0x08
    void *curve_data;            // 0x0c
    void *shared_data;           // 0x10
} NUANIMDATACHUNK;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

typedef struct nuanimcurve_s {
    void *unk00; // 0x00
    void *data;  // 0x04
} NUANIMCURVE;

struct nuanimcurveset_s {
    void *unk00;          // 0x00
    void *curve_flags;    // 0x04
    NUANIMCURVE **curves; // 0x08
    signed char count;    // 0x0c
    unsigned char pad0d[3];
};

int NuFileRead(int file, void *dst, int size);

typedef struct nuanimdata_s {
    unsigned int pad00[2];
    int chunk_count;                // 0x08
    NUANIMDATACHUNK **chunks;       // 0x0c
    NUANIMDATACHUNK *chunk_data[1]; // 0x10
} NUANIMDATA;

// Not paired with a LIJ1 address: the functions here need it.
static void NuAnimCurveDestroy(NUANIMCURVE *curve) {
    if (curve->data != 0) {
        NuMemFreeFn(curve->data, ORIGINAL_FILE, 0x577);
    }
    NuMemFreeFn(curve, ORIGINAL_FILE, 0x578);
}

// Not paired with a LIJ1 address: the functions here need it.
inline void NuAnimCurveSetDestroy(NUANIMCURVESET *set, int destroy_curves) {
    if (set == 0) {
        return;
    }
    if (set->curves != 0) {
        if (destroy_curves != 0) {
            for (int i = 0; i < set->count; i++) {
                if (set->curves[i] != 0) {
                    NuAnimCurveDestroy(set->curves[i]);
                }
            }
        }
        NuMemFreeFn(set->curves, ORIGINAL_FILE, 0x58d);
    }
    if (set->curve_flags != 0) {
        NuMemFreeFn(set->curve_flags, ORIGINAL_FILE, 0x591);
    }
    NuMemFreeFn(set, ORIGINAL_FILE, 0x593);
}

typedef struct nuanimbuff_s {
    int joint_count;  // 0x00
    short max_joints; // 0x04
    short pad06;
    void *joints;               // 0x08
    unsigned char *joint_flags; // 0x0c
} NUANIMBUFF;

// GLOBAL: LEGOINDY 0x029f3b54
extern NUANIMBUFF *globalbuffer;

extern "C" void *NuScratchAlloc32(int size);

extern "C" void NuScratchRelease(void);

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;
extern i32 MaxAnimJoints;

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

struct AnimBuffAngles {
    i32 x;
    i32 y;
    i32 z;
};

#define LIMIT_JOINT_ANGLE(angle, maximum, minimum)                                                                                         \
    do {                                                                                                                                   \
        (angle) = (i32)((u32)(angle) & 0xffff);                                                                                            \
        if ((angle) >= 0x8000)                                                                                                             \
            (angle) -= 0x10000;                                                                                                            \
        if ((angle) > (maximum))                                                                                                           \
            (angle) = (maximum);                                                                                                           \
        else if ((angle) < (minimum))                                                                                                      \
            (angle) = (minimum);                                                                                                           \
    } while (0)
extern unsigned char ForceEulerToQuat;
extern int NumQuatPushes;
extern unsigned char QuatPushes[4];

typedef void (*Unk00703010JointFn)(NUMTX *matrix, void *data, void *extra);
extern Unk00703010JointFn g_unk029f3b48;
// GLOBAL: LEGOINDY 0x029f3b4c
extern void **g_unk029f3b4c;
// GLOBAL: LEGOINDY 0x029f3b50
extern i32 *g_unk029f3b50;

typedef struct ani3_animheader_s {
    unsigned int magic;         // 0x00
    unsigned short node_count;  // 0x04
    unsigned short key_count;   // 0x06
    unsigned short key_stride;  // 0x08
    unsigned short frame_count; // 0x0a
    unsigned short curve_count; // 0x0c
    unsigned short first_frame; // 0x0e
} ANI3_ANIMHEADER;

struct AnimLODTable {
    i16 count;
    i16 pad2;
    void **lods;
};

#include "lb1/nu2api/nu3d/nuspecial.h"

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// Not paired with a LIJ1 address: the functions here need it.
extern "C" inline float NuAnimEndFrameOld(void *animation_data) {
    ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
    if ((animation->magic & 0xffffff00) == 0x414e4900) {
        unsigned short override_end = *(unsigned short *)((char *)animation + 0x16);
        if (override_end != 0) {
            return (float)override_end;
        }
        return (float)(animation->first_frame + animation->frame_count);
    }
    return *(float *)animation_data;
}

struct GScnEndFrameEntry {
    u16 pad0;
    u16 end_frame;
    char pad4[8];
};

struct GScnEndFrameView {
    char pad0[0x54];
    void **instance_animation_data;
    char pad58[0x1e0 - 0x58];
    GScnEndFrameEntry *end_frame_lookup;
};

struct InstAnimEndFrameView {
    char pad0[0x50];
    u32 flags;
    char pad54[8];
    u16 animation_index;
};

// from saga-pc nu2api/nu3d_includes.cpp
// Not paired with a LIJ1 address: the functions here need it.
inline i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint) {
    i32 joint_count = object->joint_count;
    NUHGOBJ_EVAL_JOINT *joints = object->joints;
    i32 parent_index = joints[first_joint].parent_index;
    i32 end_joint;
    for (end_joint = first_joint + 1; end_joint < joint_count; ++end_joint) {
        if (joints[end_joint].parent_index == parent_index) {
            return end_joint - 1;
        }
    }
    return end_joint - 1;
}

#define NUANIM_1648_LAST_KEY(keys) ((u16)(((keys)[2] & 0xf000) >> 8 | ((keys)[3] & 0xf000) >> 4 | (keys)[1] >> 12))

#define NUANIM_1648_VALUE(scale_min, start, end, fraction)                                                                                 \
    (((f32)((i32)(end) - (i32)(start)) * (fraction) / 4095.0 + (start)) * (scale_min)->scale + (scale_min)->minimum)

// from saga-pc nu2api/nu3d_includes.cpp
// Not paired with a LIJ1 address: the functions here need it.
static void CalcValue1648Get2Values(char *data, i32 quarter, i32 stride, ANI3_SCALEMIN *scale_min, f32 *first, f32 *second) {
    u16 *keys = (u16 *)data;
    u16 *next = (u16 *)(data + stride);
    f32 fraction;

    switch (quarter) {
        case 0:
            fraction = keys[1] & 0xfff;
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = keys[2] & 0xfff;
            *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            break;
        case 1:
            fraction = keys[2] & 0xfff;
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = keys[3] & 0xfff;
            *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            break;
        case 2:
            fraction = keys[3] & 0xfff;
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = NUANIM_1648_LAST_KEY(keys);
            *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            break;
        case 3:
            fraction = NUANIM_1648_LAST_KEY(keys);
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = next[1] & 0xfff;
            *second = NUANIM_1648_VALUE(scale_min, next[0], next[(u32)stride / sizeof(u16)], fraction);
            break;
    }
}

#define ANI3_NODE_SCALE_COMPENSATE                                                                                                         \
    0x10 /* the parent's scale is divided out                                                                                              \
          */

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_BIND_ROTATION 0x20 /* the rotation is applied on top of the joint's bind matrix */

#define PC_LEGACY_LIMIT_ANGLE(destination, maximum, minimum)                                                                               \
    do {                                                                                                                                   \
        (destination) = (i32)((u32)(destination) & 0xffff);                                                                                \
        if ((destination) >= 0x8000)                                                                                                       \
            (destination) -= 0x10000;                                                                                                      \
        if ((destination) > (maximum))                                                                                                     \
            (destination) = (maximum);                                                                                                     \
        else if ((destination) < (minimum))                                                                                                \
            (destination) = (minimum);                                                                                                     \
    } while (0)

#define PC_NUANG_PER_RADIAN 10430.3779296875

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    void *encoded;
} DWA_CURVE_CELL;

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxScaleVU0(NUMTX *, NUVEC *);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesVecZero(NUVEC *v) {
    v->x = v->y = v->z = 0.0f;
}

void NuMtxMulRVU0(NUMTX *, NUMTX *, NUMTX *);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);

void NuMtxSetIdentity(numtx_s *m);

struct GlobalBufView {
    char pad0[8];
    f32 *animation_values;
};

typedef struct ani3_playheader_s { // size 0x3c
    i32 magic;                     // 0x00
    u16 node_count;                // 0x04
    u16 key_count;                 // 0x06
    u16 key_stride;                // 0x08
    u16 frame_count;               // 0x0a
    u16 curve_count;               // 0x0c
    u16 first_frame;               // 0x0e
    u8 end_frame;                  // 0x10
    u8 constant_index;             // 0x11
    u8 fixed_up;                   // 0x12
    u8 format_flags;               // 0x13
    u16 next_block;                // 0x14
    u16 declared_end_frame;        // 0x16
    u32 pad18;                     // 0x18
    f32 minimum;                   // 0x1c
    f32 scale;                     // 0x20
    ANI3_SCALEMIN *scale_min;      // 0x24
    i16 *constants;                // 0x28
    u16 *curve_types;              // 0x2c
    u8 *keys;                      // 0x30
    u8 *node_flags;                // 0x34
    void *extra_data;              // 0x38
} ANI3_PLAYHEADER;

extern f32 NuFmax(f32 a, f32 b);

f32 CalcValue1648(char *data, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);

f32 FUN_006e3970(char *data, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);

void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values, i32 node, char *curve_mask);

// The fifth 12-bit sample of a type 5 key, spread over the high nibbles of
// the other three.
#define ANI3_1648_LAST_KEY(keys) ((((keys)[2] & 0xf000) >> 8) | (((keys)[3] & 0xf000) >> 4) | ((keys)[1] >> 12))

// from saga-pc nu2api/nu3d_includes.cpp
// Not paired with a LIJ1 address: the functions here need it.
static u32 ANI_GetKeyParts2(u8 *keys, u32 *blend_bits) {
    u32 v = *(u32 *)keys;
    *blend_bits = v >> 8;
    return (u8)v;
}

// from saga-pc nu2api/nu3d_includes.cpp
// Not paired with a LIJ1 address: the functions here need it.
static f32 ANI_GetBlend2(u32 bits, i32 sub_key) {
    return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

extern u8 ForceEulerToQuat;
extern u8 CurveGroupMasks[];
extern u8 KeyStructSizes[];

void NuEulerToQuatUnk(NUQUAT *q, i32 ax, i32 ay, i32 az);

void FUN_006e3b10(unsigned char *data, int quarter, int stride, float *scale, float *out0, float *out1);
// GLOBAL: LEGOINDY 0x0093b7d0
extern struct numtx_s vumtx_identity;

// Quaternion joint player (saga-pc ANI_SimpleAni3PlayerV4Joint_EulerQuat with
// the original's 6th argument, the object whose int at +0x168 is the joint
// capacity; joints past the clip up to that capacity are reset).
// Not paired with a LIJ1 address: the functions here need it.
static i32 FUN_006e3c40(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer, i32 joint_count, i32 first_joint, void *object) {
    u8 *node_flags = anim->node_flags;
    i32 whole;
    i32 quarter;
    f32 fraction;
    f32 *out;
    u16 *curve_types;
    u8 *keys;
    u16 *constants;
    ANI3_SCALEMIN *scale_min;
    i32 stride;
    i32 count;
    i32 group;
    i32 i;
    u8 *end_flags;
    u8 *joint_flags;
    u8 flags;
    u16 type;
#define ANI_OBJ_MAX_JOINTS (*(i32 *)((char *)object + 0x168))

    buffer->use_quaternions = 1;
    if (anim->key_count == 1) {
        frame = 0.0f;
    } else {
        f32 last_key = (f32)(anim->key_count - 1);
        f32 key = frame - (f32)(i32)anim->first_frame;
        key = key * last_key;
        frame = key / (anim->frame_count - 1);
        if (frame < 0.0f) {
            frame = 0.0f;
        }
        if (frame >= last_key) {
            frame = last_key;
        }
    }
    out = buffer->animation_values;
    whole = (i32)frame;
    quarter = whole & 3;
    stride = anim->key_stride;
    curve_types = anim->curve_types;
    scale_min = anim->scale_min;
    fraction = frame - (f32)whole;
    constants = (u16 *)anim->constants - 16;
    keys = anim->keys + whole / 4 * stride;
    count = joint_count;
    if (first_joint + count > ANI_OBJ_MAX_JOINTS) {
        count = ANI_OBJ_MAX_JOINTS - first_joint;
    }
    if (anim->node_count < count) {
        count = anim->node_count;
    }
    end_flags = node_flags + first_joint;
    joint_flags = buffer->joint_flags + first_joint;
    for (; node_flags < end_flags; ++node_flags) {
        for (group = 0; group < 3; ++group) {
            if ((*node_flags & CurveGroupMasks[group]) == 0) {
                out += 4;
                curve_types += 3;
            } else {
                for (i = 0; i < 3; ++i) {
                    type = *curve_types++;
                    if (type < 16) {
                        keys += KeyStructSizes[type];
                        ++scale_min;
                    }
                }
                out += 4;
            }
        }
    }
    end_flags += count;
    for (; node_flags < end_flags; ++node_flags) {
        flags = *node_flags;
        *joint_flags++ = flags;
        for (group = 0; group < 3; ++group) {
            if ((flags & CurveGroupMasks[group]) == 0) {
                if (group == 0) {
                    out[0] = out[1] = out[2] = 0.0f;
                } else if (group == 1) {
                    out[0] = out[1] = out[2] = 0.0f;
                    out[3] = 1.0f;
                } else {
                    out[0] = out[1] = out[2] = 1.0f;
                }
                out += 4;
                curve_types += 3;
            } else if (group == 1) {
                f32 first[3];
                f32 second[3];
                __declspec(align(16)) NUQUAT first_quat;
                __declspec(align(16)) NUQUAT second_quat;
                i32 constant_count = 0;
                for (i = 0; i < 3; ++i) {
                    type = *curve_types++;
                    switch (type) {
                        case 6:
                            FUN_006e3b10(keys, quarter, stride, (f32 *)scale_min, &first[i], &second[i]);
                            keys += 4;
                            ++scale_min;
                            break;
                        case 7:
                            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min, &first[i], &second[i]);
                            keys += 8;
                            ++scale_min;
                            break;
                        default:
                            ++constant_count;
                            second[i] = first[i] = (f32)constants[type] * anim->scale + anim->minimum;
                            break;
                    }
                }
                if (constant_count == 3) {
                    NuEulerToQuatUnk((NUQUAT *)out, (i32)(first[0] * (f64)10430.378f), (i32)(first[1] * (f64)10430.378f),
                                     (i32)(first[2] * (f64)10430.378f));
                } else {
                    __m128 products;
                    __m128 result;
                    __m128 second_v;
                    __m128 first_v;
                    NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f), (i32)(first[1] * (f64)10430.378f),
                                     (i32)(first[2] * (f64)10430.378f));
                    NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f), (i32)(second[1] * (f64)10430.378f),
                                     (i32)(second[2] * (f64)10430.378f));
                    first_v = _mm_load_ps(&first_quat.x);
                    second_v = _mm_load_ps(&second_quat.x);
                    products = _mm_mul_ps(second_v, first_v);
                    products = _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
                    products = _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products);
                    if (products.m128_f32[0] < 0.0f) {
                        second_v = _mm_sub_ps(_mm_setzero_ps(), second_v);
                        _mm_store_ps(&second_quat.x, second_v);
                    }
                    result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(second_v, first_v), _mm_set1_ps(fraction)), first_v);
                    products = _mm_mul_ps(result, result);
                    products = _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
                    products = _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
                    products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(products));
                    _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
                }
                out += 4;
            } else {
                for (i = 3; i != 0; --i) {
                    type = *curve_types++;
                    switch (type) {
                        case 6:
                            *out = FUN_006e3970((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 4;
                            ++scale_min;
                            break;
                        case 7:
                            *out = CalcValue1648((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 8;
                            ++scale_min;
                            break;
                        default:
                            *out = (f32)constants[type] * anim->scale + anim->minimum;
                            break;
                    }
                    ++out;
                }
                ++out;
            }
        }
    }
    if (first_joint + count < ANI_OBJ_MAX_JOINTS) {
        end_flags += ANI_OBJ_MAX_JOINTS - first_joint - count;
        for (; node_flags < end_flags; ++node_flags) {
            *joint_flags++ = 0;
            out[0] = out[1] = out[2] = 0.0f;
            out[4] = out[5] = out[6] = 0.0f;
            out[7] = 1.0f;
            out[8] = out[9] = out[10] = 1.0f;
        }
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
inline i32 FUN_006e4260(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer, i32 joint_count, i32 first_joint, void *object) {
    i32 whole;
    i32 quarter;
    f32 fraction;
    f32 *out;
    u16 *curve_types;
    u8 *keys;
    u16 *constants;
    ANI3_SCALEMIN *scale_min;
    i32 stride;
    i32 count;
    i32 group;
    i32 i;
    u8 *node_flags;
    u8 *end_flags;
    u8 *joint_flags;
    u16 type;

    if (ForceEulerToQuat != 0) {
        return FUN_006e3c40(anim, frame, buffer, joint_count, first_joint, object);
    }
    buffer->use_quaternions = 0;
    node_flags = anim->node_flags;
    if (anim->key_count == 1) {
        frame = 0.0f;
    } else {
        f32 last_key;
        frame -= (f32)(i32)anim->first_frame;
        last_key = (f32)(anim->key_count - 1);
        frame *= last_key;
        frame /= anim->frame_count - 1;
        frame = NuFmax(frame, 0.0f);
        last_key = (f32)(anim->key_count - 1);
        if (frame >= last_key) {
            frame = last_key;
        }
    }
    out = buffer->animation_values;
    whole = (i32)frame;
    curve_types = anim->curve_types;
    scale_min = anim->scale_min;
    fraction = frame - whole;
    quarter = whole & 3;
    stride = anim->key_stride;
    constants = (u16 *)anim->constants - 16;
    keys = anim->keys + whole / 4 * stride;
    count = joint_count;
    if (anim->node_count < count) {
        count = anim->node_count;
    }
    end_flags = node_flags + first_joint;
    joint_flags = buffer->joint_flags + first_joint;
    for (; node_flags < end_flags; ++node_flags) {
        u8 flags = *node_flags;
        for (group = 0; group < 3; ++group) {
            if ((flags & CurveGroupMasks[group]) == 0) {
                out += 4;
                curve_types += 3;
            } else {
                for (i = 0; i < 3; ++i) {
                    type = *curve_types++;
                    if (type < 16) {
                        keys += 4;
                        ++scale_min;
                    }
                }
                out += 4;
            }
        }
    }
    end_flags += count;
    for (; node_flags < end_flags; ++node_flags) {
        u8 flags = *node_flags;
        *joint_flags++ = flags;
        for (group = 0; group < 3; ++group) {
            if ((flags & CurveGroupMasks[group]) == 0) {
                if (group != 2) {
                    out[0] = out[1] = out[2] = 0.0f;
                } else {
                    out[0] = out[1] = out[2] = 1.0f;
                }
                out += 4;
                curve_types += 3;
            } else {
                for (i = 3; i != 0; --i) {
                    type = *curve_types++;
                    switch (type) {
                        case 6:
                            *out = FUN_006e3970((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 4;
                            ++scale_min;
                            break;
                        case 7:
                            *out = CalcValue1648((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 8;
                            ++scale_min;
                            break;
                        default:
                            *out = (f32)constants[type] * anim->scale + anim->minimum;
                            break;
                    }
                    ++out;
                }
                ++out;
            }
        }
    }
    return 0;
}

extern "C" f32 NuFsqrt(f32 f);

void NuQuatHarmonize(NUQUAT *a, NUQUAT *b);

void VuQuatSlerpFast(NUQUAT *out, NUQUAT *a, NUQUAT *b, f32 blend);

// Blend variant of the quaternion player (saga-pc
// ANI_SimpleAni3PlayerV4Joint_Blend_EulerQuat) with the original's extra
// arguments: `root` is a whole joint (0x30 B) that receives the first joint's
// sampled pose, and `object` holds the joint capacity at +0x168.
// Not paired with a LIJ1 address: the functions here need it.
static i32 FUN_006e4be0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer, f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                        void *object) {
    f32 inverse_blend = 1.0f - blend;
    __declspec(align(16)) NUQUAT identity = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 *root_start = root;
    u8 *node_flags = anim->node_flags;
    f32 *out;
    i32 whole;
    i32 quarter;
    f32 fraction;
    i32 stride;
    u8 *keys;
    u16 *constants;
    ANI3_SCALEMIN *scale_min;
    u16 *curve_types;
    i32 count;
    u8 *end_flags;
    u8 *joint_flags;
    i32 group;
    i32 i;
    u8 flags;
    u32 type;

    frame = frame - (f32)anim->first_frame;
    frame = frame * (anim->key_count - 1);
    if (anim->frame_count > 1) {
        frame = frame / (anim->frame_count - 1);
    }
    frame = NuFmax(frame, 0.0f);
    if (frame >= anim->key_count) {
        frame = (f32)(anim->key_count - 1);
    }
    out = buffer->animation_values;
    whole = (i32)frame;
    fraction = frame - (f32)whole;
    quarter = whole & 3;
    curve_types = anim->curve_types;
    scale_min = anim->scale_min;
    stride = anim->key_stride;
    constants = (u16 *)anim->constants - 16;
    keys = anim->keys + whole / 4 * stride;
    count = joint_count;
    if (first_joint + count > *(i32 *)((char *)object + 0x168)) {
        count = *(i32 *)((char *)object + 0x168) - first_joint;
    }
    if (anim->node_count < count) {
        count = anim->node_count;
    }
    end_flags = node_flags + first_joint;
    joint_flags = buffer->joint_flags + first_joint;
    if (first_joint != 0) {
        root = 0;
    } else if (root != 0) {
        root[0] = root[1] = root[2] = 0.0f;
        root[4] = root[5] = root[6] = 0.0f;
        root[7] = 1.0f;
        root[8] = root[9] = root[10] = 1.0f;
    }
    for (; node_flags < end_flags; ++node_flags) {
        for (group = 0; group < 3; ++group) {
            if ((*node_flags & CurveGroupMasks[group]) == 0) {
                curve_types += 3;
            } else {
                for (i = 0; i < 3; ++i) {
                    type = *curve_types++;
                    if (type < 16) {
                        keys += KeyStructSizes[type];
                        ++scale_min;
                    }
                }
            }
            out += 4;
        }
    }
    end_flags += count;
    for (; node_flags < end_flags; ++node_flags) {
        flags = *node_flags;
        *joint_flags++ |= flags;
        for (group = 0; group < 3; ++group) {
            if ((flags & CurveGroupMasks[group]) == 0) {
                if (group == 0) {
                    out[0] *= inverse_blend;
                    out[1] *= inverse_blend;
                    out[2] *= inverse_blend;
                } else if (group == 1) {
                    NUQUAT current = *(NUQUAT *)out;
                    __m128 products;
                    __m128 result;
                    __m128 current_v;
                    current_v = _mm_load_ps(&current.x);
                    products = _mm_mul_ps(*(__m128 *)&identity, current_v);
                    products = _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
                    products = _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products);
                    if (products.m128_f32[0] < 0.0f) {
                        *(__m128 *)&identity = _mm_sub_ps(_mm_setzero_ps(), *(__m128 *)&identity);
                    }
                    result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(*(__m128 *)&identity, current_v), _mm_set1_ps(blend)), current_v);
                    products = _mm_mul_ps(result, result);
                    products = _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
                    products = _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
                    products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(products));
                    _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
                } else {
                    out[0] = out[0] * inverse_blend + blend;
                    out[1] = out[1] * inverse_blend + blend;
                    out[2] = out[2] * inverse_blend + blend;
                }
                out += 4;
                curve_types += 3;
            } else if (group == 1) {
                f32 first[3];
                f32 second[3];
                __declspec(align(16)) NUQUAT first_quat;
                __declspec(align(16)) NUQUAT second_quat;
                __declspec(align(16)) NUQUAT sampled;
                __m128 products;
                __m128 result;
                __m128 second_v;
                __m128 first_v;
                for (i = 0; i < 3; ++i) {
                    type = *curve_types++;
                    switch (type) {
                        case 6:
                            FUN_006e3b10(keys, quarter, stride, (f32 *)scale_min, &first[i], &second[i]);
                            keys += 4;
                            ++scale_min;
                            break;
                        case 7:
                            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min, &first[i], &second[i]);
                            keys += 8;
                            ++scale_min;
                            break;
                        default:
                            second[i] = first[i] = (f32)constants[type] * anim->scale + anim->minimum;
                            break;
                    }
                }
                NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f), (i32)(first[1] * (f64)10430.378f),
                                 (i32)(first[2] * (f64)10430.378f));
                NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f), (i32)(second[1] * (f64)10430.378f),
                                 (i32)(second[2] * (f64)10430.378f));
                first_v = _mm_load_ps(&first_quat.x);
                second_v = _mm_load_ps(&second_quat.x);
                products = _mm_mul_ps(second_v, first_v);
                products = _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
                products = _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products);
                if (products.m128_f32[0] < 0.0f) {
                    second_v = _mm_sub_ps(_mm_setzero_ps(), second_v);
                    _mm_store_ps(&second_quat.x, second_v);
                }
                result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(second_v, first_v), _mm_set1_ps(fraction)), first_v);
                products = _mm_mul_ps(result, result);
                products = _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
                products = _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
                products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(products));
                _mm_store_ps(&sampled.x, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
                VuQuatSlerpFast((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
                if (root != 0) {
                    *(NUQUAT *)(root + 4) = sampled;
                }
                out += 4;
            } else {
                for (i = 0; i < 3; ++i) {
                    f32 value;
                    f32 delta;
                    type = *curve_types++;
                    switch (type) {
                        case 6:
                            value = FUN_006e3970((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 4;
                            ++scale_min;
                            break;
                        case 7:
                            value = CalcValue1648((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 8;
                            ++scale_min;
                            break;
                        default:
                            value = (f32)constants[type] * anim->scale + anim->minimum;
                            break;
                    }
                    if (root != 0) {
                        root[group * 4 + i] = value;
                    }
                    delta = value - *out;
                    *out = delta * blend + *out;
                    ++out;
                }
                ++out;
            }
        }
        root = 0;
    }
    if (root_start != 0) {
        root_start[2] = -root_start[2];
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
inline i32 FUN_006e5300(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer, f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                        void *object) {
    f32 inverse_blend = 1.0f - blend;
    f32 *root_start = root;
    i32 whole;
    i32 quarter;
    f32 fraction;
    f32 *out;
    u16 *curve_types;
    u8 *keys;
    u16 *constants;
    ANI3_SCALEMIN *scale_min;
    i32 stride;
    i32 count;
    i32 group;
    i32 i;
    u8 *node_flags;
    u8 *end_flags;
    u8 *joint_flags;

    if (buffer->use_quaternions != 0) {
        return FUN_006e4be0(anim, frame, buffer, blend, joint_count, first_joint, root, object);
    }
    node_flags = anim->node_flags;
    frame -= (f32)(i32)anim->first_frame;
    frame *= (f32)(anim->key_count - 1);
    frame /= (f32)(anim->frame_count - 1);
    frame = NuFmax(frame, 0.0f);
    if (frame >= anim->key_count) {
        frame = (f32)(anim->key_count - 1);
    }
    out = buffer->animation_values;
    whole = (i32)frame;
    scale_min = anim->scale_min;
    quarter = whole & 3;
    fraction = frame - whole;
    stride = anim->key_stride;
    curve_types = anim->curve_types;
    constants = (u16 *)anim->constants - 16;
    keys = anim->keys + whole / 4 * stride;
    count = joint_count;
    if (anim->node_count < count) {
        count = anim->node_count;
    }
    end_flags = node_flags + first_joint;
    joint_flags = buffer->joint_flags + first_joint;
    if (first_joint != 0) {
        root = 0;
    } else if (root != 0) {
        root[0] = root[1] = root[2] = 0.0f;
        root[4] = root[5] = root[6] = 0.0f;
        root[8] = root[9] = root[10] = 1.0f;
    }
    for (; node_flags < end_flags; ++node_flags) {
        u8 flags = *node_flags;
        for (group = 0; group < 3; ++group) {
            if ((flags & CurveGroupMasks[group]) == 0) {
                out += 4;
                curve_types += 3;
            } else {
                for (i = 0; i < 3; ++i) {
                    u32 type = *curve_types++;
                    if (type < 16) {
                        keys += KeyStructSizes[type];
                        ++scale_min;
                    }
                }
                out += 4;
            }
        }
    }
    end_flags += count;
    for (; node_flags < end_flags; ++node_flags) {
        u8 flags = *node_flags;
        *joint_flags++ |= flags;
        for (group = 0; group < 3; ++group) {
            if ((flags & CurveGroupMasks[group]) == 0) {
                if (group != 2) {
                    out[0] *= inverse_blend;
                    out[1] *= inverse_blend;
                    out[2] *= inverse_blend;
                } else {
                    out[0] = out[0] * inverse_blend + blend;
                    out[1] = out[1] * inverse_blend + blend;
                    out[2] = out[2] * inverse_blend + blend;
                }
                out += 4;
                curve_types += 3;
            } else {
                for (i = 0; i < 3; ++i) {
                    f32 value;
                    f32 delta;
                    u32 type = *curve_types++;
                    switch (type) {
                        case 6:
                            value = FUN_006e3970((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 4;
                            ++scale_min;
                            break;
                        case 7:
                            value = CalcValue1648((char *)keys, quarter, stride, fraction, scale_min);
                            keys += 8;
                            ++scale_min;
                            break;
                        default:
                            value = (f32)constants[type] * anim->scale + anim->minimum;
                            break;
                    }
                    if (root != 0) {
                        root[group * 4 + i] = value;
                    }
                    delta = value - *out;
                    if (group == 1 && (delta > 3.1415927410125732 || delta < -3.1415927410125732)) {
                        i32 angle = (i32)(delta * 65536.0 / 6.2831854820251465) & 0xffff;
                        if (angle >= 0x8000) {
                            angle -= 0x10000;
                        }
                        delta = (f32)(angle * 9.58738019107841e-05);
                    }
                    *out = delta * blend + *out;
                    ++out;
                }
                ++out;
            }
        }
        root = 0;
    }
    if (root_start != 0) {
        root_start[2] = -root_start[2];
    }
    return 0;
}

extern i32 special_debug;

struct Unk006e6720Special { // size 0x50
    char pad0[0x44];
    char *name;
    char pad48[0x50 - 0x48];
};

struct Unk0070ed20Display { // size 0xd0
    char pad0[0xb4];
    char *name;
    char padb8[0xd0 - 0xb8];
};

struct Unk006e6720List {
    char pad0[0x6c];
    i32 special_count;
    Unk0070ed20Display *specials;
};

struct Unk006e6720Scene {
    char pad0[0x24];
    i32 special_count;
    Unk006e6720Special *specials;
    char pad2c[0x110 - 0x2c];
    Unk006e6720List *display_list;
};

// FUNCTION: LEGOINDY 0x00702760
void NuAnimDataChunkDestroy(NUANIMDATACHUNK *chunk) {
    int destroy_curves = chunk->shared_data == 0;

    for (int i = 0; i < chunk->curve_set_count; i++) {
        if (chunk->curve_sets[i] != 0) {
            NuAnimCurveSetDestroy(chunk->curve_sets[i], destroy_curves);
        }
    }

    if (chunk->curve_data != 0) {
        NuMemFreeFn(chunk->curve_data, ORIGINAL_FILE, 0x551);
    }
    if (chunk->shared_data != 0) {
        NuMemFreeFn(chunk->shared_data, ORIGINAL_FILE, 0x553);
    }
    if (chunk->curve_sets != 0) {
        NuMemFreeFn(chunk->curve_sets, ORIGINAL_FILE, 0x556);
    }
    NuMemFreeFn(chunk, ORIGINAL_FILE, 0x558);
}

void NuDisplayListUpdateSpecial(struct nuhspecial_s *special);

#define NUSPECIAL_LEGACY_OF(handle) ((NUSPECIAL_LEGACY *)(handle)->special)

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuspecial_legacy_s { // size 0x4c
    NUMTX matrix;                   // 0x00
    struct nuinstance_s *instance;  // 0x40
    char *name;                     // 0x44
    u32 flags;                      // 0x48
} NUSPECIAL_LEGACY;

void NuDisplayListBurstRndrSpecial(struct nuhspecial_s *handle, u32 count, struct numtx_s *matrices, i32 clip);

i32 NuRndrGobj(void *object, struct numtx_s *matrix);

struct SpecialEndInstance {
    char pad0[0x48];
    void *animation;
};

struct SpecialEndLegacy {
    char pad0[0x40];
    SpecialEndInstance *instance;
};

struct SpecialEndDisplay {
    char pad0[0xc4];
    void *instance_animation;
};

struct SpecialEndView {
    GScnEndFrameView *scene;
    SpecialEndLegacy *special;
    SpecialEndDisplay *display_special;
};

// FUNCTION: LEGOINDY 0x00702800
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special_) {
    SpecialEndView *special = (SpecialEndView *)special_;
    SpecialEndLegacy *legacy;
    SpecialEndDisplay *display;
    InstAnimEndFrameView *animation_instance;
    GScnEndFrameView *fallback_table;
    void *animation;
    void *animation_data;
    u32 animation_index;

    if (special == NULL || special->scene == NULL) {
        return 0.0f;
    }
    legacy = special->special;
    if (legacy != NULL) {
        animation = legacy->instance->animation;
    } else {
        display = special->display_special;
        if (display == NULL || display->instance_animation == (void *)-1 || display->instance_animation == NULL) {
            return 0.0f;
        }
        animation = display->instance_animation;
    }
    if (animation == NULL) {
        return 0.0f;
    }

    animation_instance = (InstAnimEndFrameView *)animation;
    animation_data = special->scene->instance_animation_data[animation_instance->animation_index];
    if (animation_data != NULL) {
        return NuAnimEndFrameOld(animation_data);
    }

    animation_index = animation_instance->flags >> 22;
    if (animation_index == 0) {
        return 0.0f;
    }
    fallback_table = special->scene;
    if (fallback_table->end_frame_lookup == NULL) {
        return 0.0f;
    }
    return (f32)fallback_table->end_frame_lookup[animation_index - 1].end_frame;
}

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);
// GLOBAL: LEGOINDY 0x02a108b0
extern NUVEC g_unk02a108b0[256];

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

void *NuScratchAlloc128(i32 size);

void NuMtxPreScale(NUMTX *m, NUVEC *s);

void Unk_006d46c0(void);

NUVEC NuMtxGetScale(NUMTX *m);

void NuMtxToQuat(NUMTX *m, NUQUAT *out);

void NuQuatToMtx(NUQUAT *quat, NUMTX *out);

void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// Not paired with a LIJ1 address: the functions here need it.
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
    __m128 q = _mm_load_ps(rotation);
    __m128 p = _mm_load_ps(parent);
    __m128 a = q;
    __m128 b;
    __m128 c;
    __m128 d;
    __m128 lo0;
    __m128 lo1;
    __m128 hi1;
    __m128 sum;
    q = _mm_shuffle_ps(q, q, 0x1b);
    b = q;
    q = _mm_shuffle_ps(q, q, 0xb1);
    c = q;
    a = _mm_sub_ps(_mm_setzero_ps(), _mm_mul_ps(a, p));
    b = _mm_mul_ps(b, p);
    c = _mm_mul_ps(c, p);
    q = _mm_shuffle_ps(q, q, 0x1b);
    d = _mm_mul_ps(q, p);
    c = _mm_shuffle_ps(c, c, 0x36);
    d = _mm_shuffle_ps(d, d, 0x6c);
    b = _mm_shuffle_ps(b, b, 0xb4);
    lo0 = _mm_unpacklo_ps(d, a);
    d = _mm_unpackhi_ps(d, a);
    lo1 = _mm_unpacklo_ps(b, c);
    hi1 = _mm_unpackhi_ps(b, c);
    sum = _mm_add_ps(_mm_add_ps(_mm_movelh_ps(lo1, lo0), _mm_movehl_ps(lo0, lo1)), _mm_movelh_ps(hi1, d));
    _mm_store_ps(out, _mm_sub_ps(sum, _mm_movehl_ps(d, hi1)));
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void NuMtxMirrorZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3_QuatB)
// The two equal arms after the failed allocation are a guess: they leave no
// code, but without the second read of `scales` the callback loop swaps ebx and
// esi. They may have been two error messages that this build drops.
// FUNCTION: LEGOINDY 0x00702880
void FUN_00702880(NUMTX *base, ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices, Unk00703010RootFn root_fn,
                  NUVEC *root_translation, void *root_data) {
    void *callback_data[256];
    __declspec(align(16)) NUQUAT identity;
    NUQUAT *quaternions;
    NUQUAT *rotation;
    NUVEC *scales;
    NUVEC *scale;
    NUVEC *parent_scale;
    NUVEC *root_scale;
    NUVEC root_values;
    NUVEC *root_unscaled = NULL;
    ANI3_JOINT *joint;
    NUHGOBJ_EVAL_JOINT *nodes;
    NUMTX *matrix;
    i32 count;
    i32 index;
    i32 parent;
    u8 flags;
    u8 *joint_flags;
    ANI3_BUFFER *evaluated;

    count = buffer->joint_count;
    if (count > object->joint_count) {
        count = object->joint_count;
    }
    quaternions = (NUQUAT *)NuScratchAlloc128((count + 2) * sizeof(NUQUAT));
    scales = (NUVEC *)NuScratchAlloc32((count + 2) * sizeof(NUVEC));
    if (quaternions == NULL || scales == NULL) {
        if (((u32)scales & 3) != 0) {
            Unk_006d46c0();
        } else {
            Unk_006d46c0();
        }
    }
    identity.x = identity.y = identity.z = 0.0f;
    quaternions = (NUQUAT *)(((u32)quaternions + 15) & ~15);
    rotation = quaternions;
    identity.w = 1.0f;
    evaluated = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
    if (g_unk029f3b4c != NULL && g_unk029f3b50 != NULL) {
        memset(callback_data, 0, object->joint_count * sizeof(void *));
        for (index = 0; g_unk029f3b4c[index] != NULL; ++index) {
            if (g_unk029f3b50[index] >= 0 && g_unk029f3b50[index] < object->joint_override_map_count) {
                parent = object->joint_override_map[g_unk029f3b50[index]];
                if (parent != 255) {
                    callback_data[parent] = g_unk029f3b4c[index];
                }
            }
        }
    }
    root_scale = &scales[count];
    if (base != NULL) {
        *root_scale = NuMtxGetScale(base);
        NuMtxToQuat(base, &quaternions[count]);
    } else {
        root_scale->x = root_scale->y = root_scale->z = 1.0f;
        quaternions[count] = identity;
    }
    joint = evaluated->joints;
    nodes = object->joints;
    matrix = matrices;
    scale = scales;
    root_values.x = root_values.y = root_values.z = 0.0f;
    joint_flags = evaluated->joint_flags;
    for (index = 0; index < count; ++index, ++rotation, ++nodes, ++joint, ++matrix, ++scale) {
        parent = nodes->parent_index;
        flags = *joint_flags++;
        if ((flags & 1) != 0) {
            *rotation = *(NUQUAT *)&joint->rotation;
        } else {
            *rotation = identity;
        }
        if (parent != 255) {
            NuQuatMulAligned((f32 *)rotation, (f32 *)&quaternions[parent], (f32 *)rotation);
            parent_scale = &scales[parent];
        } else {
            parent_scale = root_scale;
        }
        NuQuatToMtx(rotation, matrix);
        if ((flags & 0x10) != 0) {
            if ((flags & 8) != 0) {
                scale->x = joint->scale.x;
                scale->y = joint->scale.y;
                scale->z = joint->scale.z;
                if (root_unscaled != NULL) {
                    scale->x *= root_unscaled->x;
                    scale->y = root_unscaled->y * scale->y;
                    scale->z = root_unscaled->z * scale->z;
                }
            } else {
                *scale = *root_scale;
            }
        } else {
            if ((flags & 8) != 0) {
                scale->x = joint->scale.x * parent_scale->x;
                scale->y = parent_scale->y * joint->scale.y;
                scale->z = parent_scale->z * joint->scale.z;
            } else {
                *scale = *parent_scale;
            }
        }
        if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
            NuMtxPreScaleVU0(matrix, scale);
        }
        if ((flags & 2) != 0) {
            root_values.x = joint->translation.x;
            root_values.y = joint->translation.y;
            root_values.z = -joint->translation.z;
            if (parent != 255) {
                NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation, &matrices[parent]);
            } else if (base != NULL) {
                NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation, base);
            } else {
                *(NUVEC *)&matrix->m30 = *(NUVEC *)&joint->translation;
            }
        } else if (parent != 255) {
            matrix->m30 = matrices[parent].m30;
            matrix->m31 = matrices[parent].m31;
            matrix->m32 = matrices[parent].m32;
            matrix->m33 = matrices[parent].m33;
        } else if (base != NULL) {
            matrix->m30 = base->m30;
            matrix->m31 = base->m31;
            matrix->m32 = base->m32;
            matrix->m33 = base->m33;
        }
        if (parent == 255) {
            if (root_fn != NULL) {
                root_fn(matrix, root_data, &root_values, &root_values, root_translation, 0.0f);
                root_fn = NULL;
            }
            if ((flags & 0x40) != 0) {
                root_unscaled = scale;
                *root_scale = *scale;
            }
        }
        if (g_unk029f3b48 != NULL && callback_data[index] != NULL) {
            NuMtxMirrorZ(matrix);
            g_unk029f3b48(matrix, callback_data[index], rotation);
            NuMtxMirrorZ(matrix);
            NuMtxToQuat(matrix, rotation);
        }
    }
    matrix -= count;
    for (index = 0; index < count; ++index, ++matrix) {
        NuMtxMirrorZ(matrix);
    }
    for (; index < object->joint_count; ++index, ++matrix) {
        matrix->m00 = vumtx_identity.m00;
        matrix->m01 = vumtx_identity.m01;
        matrix->m02 = vumtx_identity.m02;
        matrix->m03 = vumtx_identity.m03;
        matrix->m10 = vumtx_identity.m10;
        matrix->m11 = vumtx_identity.m11;
        matrix->m12 = vumtx_identity.m12;
        matrix->m13 = vumtx_identity.m13;
        matrix->m20 = vumtx_identity.m20;
        matrix->m21 = vumtx_identity.m21;
        matrix->m22 = vumtx_identity.m22;
        matrix->m23 = vumtx_identity.m23;
        matrix->m30 = vumtx_identity.m30;
        matrix->m31 = vumtx_identity.m31;
        matrix->m32 = vumtx_identity.m32;
        matrix->m33 = vumtx_identity.m33;
    }
    g_unk029f3b48 = NULL;
    g_unk029f3b4c = NULL;
    g_unk029f3b50 = NULL;
    NuScratchRelease();
    NuScratchRelease();
}

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3)
// FUNCTION: LEGOINDY 0x00703010
void FUN_00703010(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices, Unk00703010RootFn root_fn, NUVEC *root_translation,
                  void *root_data) {
    void *callback_data[256];
    ANI3_BUFFER *current;
    ANI3_JOINT *joint;
    NUHGOBJ_EVAL_JOINT *hierarchy_joint;
    NUVEC *scale;
    NUVEC *parent_scale;
    NUVEC inverse;
    NUVEC translation;
    NUVEC root_values;
    NUVEC rotation;
    NUANGVEC angles;
    NUMTX *matrix;
    i32 index;
    i32 count;
    i32 parent;
    u8 flags;
    u8 *joint_flags;
    ANI3_BUFFER *requested = buffer;

    current = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
    if (current->use_quaternions != 0) {
        FUN_00702880(NULL, current, object, matrices, root_fn, root_translation, root_data);
        return;
    }
    if (g_unk029f3b4c != NULL && g_unk029f3b50 != NULL) {
        memset(callback_data, 0, object->joint_count * sizeof(void *));
        for (index = 0; g_unk029f3b4c[index] != NULL; ++index) {
            if (g_unk029f3b50[index] >= 0 && g_unk029f3b50[index] < object->joint_override_map_count) {
                parent = object->joint_override_map[g_unk029f3b50[index]];
                if (parent != 255) {
                    callback_data[parent] = g_unk029f3b4c[index];
                }
            }
        }
    }
    g_unk02a108b0[255].x = g_unk02a108b0[255].y = g_unk02a108b0[255].z = 1.0f;
    matrix = matrices;
    hierarchy_joint = object->joints;
    joint = current->joints;
    count = requested->joint_count;
    if (count > object->joint_count) {
        count = object->joint_count;
    }
    root_values.x = root_values.y = root_values.z = 0.0f;
    joint_flags = current->joint_flags;
    scale = g_unk02a108b0;
    for (index = 0; index < count; ++index, ++matrix, ++joint, ++scale, ++hierarchy_joint) {
        parent = hierarchy_joint->parent_index;
        flags = *joint_flags++;
        if ((flags & 1) != 0) {
            rotation.x = joint->rotation.x;
            rotation.y = joint->rotation.y;
            rotation.z = joint->rotation.z;
            angles.x = (i32)(rotation.x * 10430.3779296875);
            angles.y = (i32)(rotation.y * 10430.3779296875);
            angles.z = (i32)(rotation.z * 10430.3779296875);
            NuMtxSetRotateXYZVU0(matrix, &angles);
            if ((flags & 0x20) != 0) {
                NuMtxMulRVU0(matrix, matrix, &hierarchy_joint->bind_matrix);
            }
        } else {
            if ((flags & 0x20) != 0) {
                NuMtxCopyRaw((f32 *)matrix, (f32 *)&hierarchy_joint->bind_matrix);
            } else {
                NuMtxCopyRaw((f32 *)matrix, (f32 *)&vumtx_identity);
            }
        }
        if ((flags & 8) != 0) {
            scale->x = joint->scale.x;
            scale->y = joint->scale.y;
            scale->z = joint->scale.z;
            NuMtxPreScaleVU0(matrix, scale);
            parent_scale = &g_unk02a108b0[parent];
            scale->x = parent_scale->x * scale->x;
            scale->y = parent_scale->y * scale->y;
            scale->z = parent_scale->z * scale->z;
        } else {
            *scale = g_unk02a108b0[object->joints[index].parent_index];
        }
        if ((flags & 0x10) != 0) {
            parent_scale = &g_unk02a108b0[parent];
            if (parent_scale->x != 0.0f && parent_scale->y != 0.0f && parent_scale->z != 0.0f) {
                f32 sx = parent_scale->x;
                inverse.x = 1.0f / sx;
                inverse.y = 1.0f / parent_scale->y;
                inverse.z = 1.0f / parent_scale->z;
                scale->x *= inverse.x;
                scale->y *= inverse.y;
                scale->z *= inverse.z;
            } else {
                inverse.x = inverse.y = inverse.z = 0.0f;
                scale->x = scale->y = scale->z = 0.0f;
            }
            NuMtxScaleVU0(matrix, &inverse);
        }
        if ((flags & 2) != 0) {
            translation.x = joint->translation.x;
            translation.y = joint->translation.y;
            translation.z = joint->translation.z;
            root_values.x = translation.x;
            root_values.y = translation.y;
            root_values.z = -translation.z;
            NuMtxTranslate(matrix, &translation);
        }
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
        if (root_fn != NULL) {
            root_fn(matrix, root_data, &root_values, &root_values, root_translation, 0.0f);
            root_fn = NULL;
        }
        if (parent == 255) {
            if ((flags & 0x40) != 0) {
                scale->x = scale->y = scale->z = 1.0f;
            }
        } else {
            NuMtxMulVU0(matrix, matrix, &matrices[parent]);
        }
        if (g_unk029f3b48 != NULL && callback_data[index] != NULL) {
            g_unk029f3b48(matrix, callback_data[index], NULL);
        }
    }
    for (; index < object->joint_count; ++index, ++matrix) {
        matrix->m00 = vumtx_identity.m00;
        matrix->m01 = vumtx_identity.m01;
        matrix->m02 = vumtx_identity.m02;
        matrix->m03 = vumtx_identity.m03;
        matrix->m10 = vumtx_identity.m10;
        matrix->m11 = vumtx_identity.m11;
        matrix->m12 = vumtx_identity.m12;
        matrix->m13 = vumtx_identity.m13;
        matrix->m20 = vumtx_identity.m20;
        matrix->m21 = vumtx_identity.m21;
        matrix->m22 = vumtx_identity.m22;
        matrix->m23 = vumtx_identity.m23;
        matrix->m30 = vumtx_identity.m30;
        matrix->m31 = vumtx_identity.m31;
        matrix->m32 = vumtx_identity.m32;
        matrix->m33 = vumtx_identity.m33;
    }
    g_unk029f3b48 = NULL;
    g_unk029f3b4c = NULL;
    g_unk029f3b50 = NULL;
}

// FUNCTION: LEGOINDY 0x00703540
void FUN_00703540(ANI3_BUFFER *buffer, ANI3_PLAYHEADER *anim, f32 frame, i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out) {
    i32 count;
    NUHGOBJ_EVAL *eval = (NUHGOBJ_EVAL *)object;
    if (buffer == NULL) {
        buffer = (ANI3_BUFFER *)globalbuffer;
    }
    buffer->joint_count = anim->node_count;
    if (first_joint != 0) {
        count = findrange(eval, first_joint) + 1;
    } else {
        count = eval->joint_count;
    }
    count -= first_joint;
    if (blend_anim != 0) {
        FUN_006e4260(anim, frame - 1.0f, buffer, count, first_joint, eval);
        if (out != NULL) {
            out->translation.x = buffer->joints->translation.x;
            out->translation.y = buffer->joints->translation.y;
            out->translation.z = -buffer->joints->translation.z;
            out->rotation.x = buffer->joints->rotation.x;
            out->rotation.y = buffer->joints->rotation.y;
            out->rotation.z = buffer->joints->rotation.z;
            out->scale.x = buffer->joints->scale.x;
            out->scale.y = buffer->joints->scale.y;
            out->scale.z = buffer->joints->scale.z;
        }
    } else {
        FUN_006e5300(anim, frame - 1.0f, buffer, blend, count, first_joint, (f32 *)out, eval);
    }
}

struct Unk0072d640Anim {
    char pad0[0x34];
    unsigned char *node_flags;
};

struct Unk00703650Vals {
    f32 translation[3];
    f32 rot[3];
    NUVEC scale;
};

struct Unk0072d640Ang {
    i32 x, y, z;
};

void NuMtxSetRotateXYZUnk(numtx_s *m, Unk0072d640Ang *a);

void NuMtxPreScale(numtx_s *m, nuvec_s *s);

// FUNCTION: LEGOINDY 0x00703650
void FUN_00703650(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix) {
    Unk0072d640Ang angles;
    u32 flags = anim->node_flags[node];
    Unk00703650Vals *values = (Unk00703650Vals *)((GlobalBufView *)globalbuffer)->animation_values;
    ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0, (f32 *)values, node, 0);
    if (flags & 1) {
        angles.x = (i32)(values->rot[0] * 10430.3779296875);
        angles.y = (i32)(values->rot[1] * 10430.3779296875);
        angles.z = (i32)(values->rot[2] * 10430.3779296875);
        NuMtxSetRotateXYZUnk(matrix, &angles);
    } else {
        NuMtxSetIdentity(matrix);
    }
    if (flags & 8) {
        NuMtxPreScale(matrix, &values->scale);
    }
    NuMtxTranslate(matrix, (nuvec_s *)values);
    Nu3dIncludesMtxFlipZ(matrix);
}

// Local view of the material at its used offsets.
struct Mtl6fdbf0 {
    u16 in_use : 1;
    u16 unk_bit1 : 1;
    u16 flag_04 : 1;
    u16 unk_bit3 : 1;
    u16 sort_layer : 8;
    u16 unk_bits12 : 4;
    char pad0[0x30 - 2];
    Mtl6fdbf0 *next;
    char pad1[0x3c - 0x34];
    void *display_list;

    union {
        u32 word;

        struct {
            u32 alpha_mode : 4;
        } attribs;
    };

    u32 word2;
    char pad2[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    char pad3[0x70 - 0x60];
    f32 opacity;
    i16 texture_id;
    char pad4[0x1f0 - 0x76];
    u32 flags1f0_lo : 18;
    u32 is_2d : 1;
    u32 flags1f0_hi : 13;
    char pad5[0x2c0 - 0x1f4];
    u16 version;
    u16 pad6;
};

extern "C" void NuMtlUpdatePS(Mtl6fdbf0 *material);

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuMtlUpdate(Mtl6fdbf0 *material) {
    NuMtlUpdatePS(material);
    ++material->version;
}

struct Unk0072d730Clip {
    i32 material_count;
    i32 *material_ids;
};

struct Unk0072d730Display {
    char pad0[0xb0];
    Unk0072d730Clip *clip_objects;
};

struct Unk00703740List {
    char pad0[0x50];
    Mtl6fdbf0 **display_materials;
};

struct Unk00703740Scene {
    char pad0[0x110];
    Unk00703740List *display_list;
};

struct Unk00703740Handle {
    Unk00703740Scene *scene;
    void *special;
    Unk0072d730Display *display_special;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00703740
i32 NuSpecialSetAlphaBlend(Unk00703740Handle *special) {
    i32 found = 0;
    if (special->scene == NULL) {
        return 0;
    }
    Unk00703740List *list = special->scene->display_list;
    Unk0072d730Display *display = special->display_special;
    Unk0072d730Clip *clip = display->clip_objects;
    for (i32 i = 0; i < clip->material_count; ++i) {
        Mtl6fdbf0 *material = list->display_materials[clip->material_ids[i]];
        if (material == NULL) {
            break;
        }
        found = 1;
        for (; material != NULL; material = material->next) {
            material->attribs.alpha_mode = 1;
            NuMtlUpdate(material);
        }
    }
    return found;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x007037d0
void NuSpecialBurstDrawAt(nuhspecial_s *special, u32 count, NUMTX *matrices, i32 clip) {
    NUSPECIAL_LEGACY *runtime;
    nuhspecial_s *handle = special;
    if (handle == NULL || handle->scene == NULL) {
        return;
    }

    runtime = NUSPECIAL_LEGACY_OF(handle);
    if (runtime != NULL && runtime->instance != NULL) {
        /* Legacy specials draw their scene object once per matrix. */
        void *object = handle->scene->objects[runtime->instance->object_index];
        i32 i;
        for (i = 0; i < (i32)count; ++i) {
            NuRndrGobj(object, &matrices[i]);
        }
        return;
    }
    if (handle->display_special == NULL) {
        return;
    }
    NuDisplayListBurstRndrSpecial(special, count, matrices, clip);
}

struct SetMtxM {
    f32 m[16];
};

struct SetMtxList {
    char p[0x76];
    u8 vis;
};

struct SetMtxScene {
    char p[0x110];
    SetMtxList *display_list;
};

struct SetMtxLegacy {
    char p[0x40];
    SetMtxM *matrix;
};

struct SetMtxDisplay {
    char p[0x40];
    SetMtxM draw_matrix;
    char p2[0xb8 - 0x80];
    u32 flags;
};

struct SetMtxSpecial {
    SetMtxScene *scene;
    SetMtxLegacy *special;
    SetMtxDisplay *display_special;
};

// FUNCTION: LEGOINDY 0x00703830
void NuSpecialSetDrawMtx(SetMtxSpecial *special, SetMtxM *matrix) {
    SetMtxLegacy *legacy;
    SetMtxDisplay *display;
    SetMtxList *display_list;

    if (special == NULL || special->scene == NULL) {
        return;
    }
    legacy = special->special;
    if (legacy != NULL) {
        *legacy->matrix = *matrix;
        return;
    }
    display = special->display_special;
    display->draw_matrix = *matrix;
    display_list = special->scene->display_list;
    if ((display_list->vis & 1) != 0) {
        NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
        special->display_special->flags |= 0x400;
    }
}

struct SetPosInstance {
    char pad0[0x30];
    f32 x, y, z;
};

struct SetPosLegacy {
    char pad0[0x40];
    SetPosInstance *instance;
};

struct SetPosDisplay {
    char pad0[0x70];
    f32 x, y, z;
    char pad1[0xb8 - 0x7c];
    u32 flags;
};

struct SetPosList {
    char pad0[0x76];
    u8 vis;
};

struct SetPosScene {
    char pad0[0x110];
    SetPosList *display_list;
};

struct SetPosSpecial {
    SetPosScene *scene;
    SetPosLegacy *special;
    SetPosDisplay *display_special;
};

// FUNCTION: LEGOINDY 0x00703890
void NuSpecialSetDrawPos(SetPosSpecial *special, nuvec_s *position_) {
    f32 *position = (f32 *)position_;
    SetPosList *display_list;
    if (special == NULL || special->scene == NULL) {
        return;
    }
    if (special->special != NULL) {
        special->special->instance->x = position[0];
        special->special->instance->y = position[1];
        special->special->instance->z = position[2];
    } else {
        special->display_special->x = position[0];
        special->display_special->y = position[1];
        special->display_special->z = position[2];
        display_list = special->scene->display_list;
        if ((display_list->vis & 1) != 0) {
            NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
            special->display_special->flags |= 0x400;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00703920
void NuSpecialUpdate(nuhspecial_s *special) {
    if (special == NULL || special->display_special == NULL || special->scene == NULL) {
        return;
    }
    if (special->scene->display_list == NULL || (special->scene->display_list->instance_visibility_enabled & 1) == 0) {
        return;
    }
    special->display_special->flags |= 0x400;
    NuDisplayListUpdateSpecial(special);
}
struct vufnt_s;

typedef struct vufnt_s VUFNT;

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);

struct QFntGlyphView {
    u32 a;
    u32 b;
    f32 width;
};

struct QFntView {
    u8 pad0[0x10];
    i32 count;
    f32 height;
    u8 pad18[0x2c - 0x18];
    f32 *scale_x;
    f32 *scale_y;
    QFntGlyphView *glyphs;
    void *unicode_map;
};

u16 UnicodeToIndexFast(vucharidx_s *map, i32 count, u16 unicode);

void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale);
// GLOBAL: LEGOINDY 0x029f3b94
extern u32 g_unk029f3b94;
// GLOBAL: LEGOINDY 0x029f3b8c
extern QFntView *g_unk029f3b8c;

// Not paired with a LIJ1 address: the functions here need it.
static inline u16 QFntEncodeM(QFntView *font) {
    if (font == NULL) {
        font = g_unk029f3b8c;
    }
    if (font == NULL) {
        return 0xffff;
    }
    return UnicodeToIndexFast((vucharidx_s *)font->unicode_map, font->count, 'M');
}

struct QFntDestroyView {
    char pad0[6];
    u8 flags;
    char pad1[0x39];
    char *material;
};

void NuMtlDestroy(void *material);

void NuTexDestroy(int);

// FUNCTION: LEGOINDY 0x00703960
void NuQFntDestroy(VUFNT *fontp) {
    QFntDestroyView *font = (QFntDestroyView *)fontp;
    if (font != NULL) {
        i32 texture_id = *(i16 *)(font->material + 0x74);
        NuMtlDestroy(font->material);
        if ((font->flags & 1) == 0) {
            NuTexDestroy(texture_id);
        }
    }
}

struct QFntLoadResult {
    char pad0[0x24];
    f32 scale;
};

// GLOBAL: LEGOINDY 0x00973910
extern char g_unk00973910[];

QFntLoadResult *FUN_00703b10(const char **path, i32 a, i32 b);

extern void *NuPtrBlockFix(void *block);
struct nunativetex_s;

i32 NuTexCreateNative(nunativetex_s *tex);

QFntLoadResult *NuQFntReadPS(void *a, i32 b, i32 c, i32 d, void *e, i32 f);
extern Mtl6fdbf0 *g_unk029ef2e8;
extern i32 g_unk029f2320;
extern i32 g_unk029f424c;
extern i32 g_unk029f4104;
extern Mtl6fdbf0 **g_unk029f4108;
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

extern "C" void NuMtlUpdatePS(Mtl6fdbf0 *material);

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) Mtl6fdbf0 *FUN_006fdbf0(i32 is_3d, i32 count, u32 plane) {
    Mtl6fdbf0 *m = NULL;
    Mtl6fdbf0 *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = (u8 *)g_unk029ef2e8;
            for (i = 0; i < g_unk029f2320; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = (u8 *)g_unk029ef2e8 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                NuErrorUnk006d46c0();
            }
            m = (Mtl6fdbf0 *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
            if (is_3d != 0) {
                NuThreadCriticalSectionBegin(g_unk029f424c);
                if (g_unk029f4104 == 0x80) {
                    NuErrorUnk006d46c0();
                } else {
                    g_unk029f4108[g_unk029f4104] = m;
                    g_unk029f4104++;
                    NuThreadCriticalSectionEnd(g_unk029f424c);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            m->is_2d = is_3d == 0;
            *(Mtl6fdbf0 **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS((NUMTL_PS *)m, is_3d);
    return m;
}

struct QDesc {
    u32 flags;
    i32 diffuse_map_ids[1];
    char pad2[0x14 - 8];
    u32 diffuse_colours[1];
    char pad3[0x24 - 0x18];
    f32 default_scale;
    char pad4[0x13c - 0x28];
    u32 vertex_format;
    char pad5[0x1b8 - 0x140];
    u32 layer_flags;
    char pad6[0x208 - 0x1bc];
};

struct NUQFNT_RENDER_DATA {
    u32 colour;
    char pad0[0x50 - 4];
    f32 x_scale;
    f32 y_scale;
};

struct QFntW {
    char pad0[0x2c];
    f32 *x_scale;
    f32 *y_scale;
    char pad1[0x3c - 0x34];
    void *hdr;
    Mtl6fdbf0 *material;
    u32 *color_abgr;
    NUQFNT_RENDER_DATA *platform_data;
};

struct QBuffer {
    u32 addr;
};
struct MtlColourView;
struct MtlShaderDescBlob;

void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);

// FUNCTION: LEGOINDY 0x00703990
QFntLoadResult *NuQFntReadPS(void *font, i32 texture_id, i32 flags, i32 plane, void *buffer_in, i32 end) {
    QDesc description;
    QFntW *reader = (QFntW *)font;
    NUQFNT_RENDER_DATA *platform;
    QBuffer *buffer = (QBuffer *)buffer_in;
    reader->material = FUN_006fdbf0(0, 1, numtl_renderplane);
    reader->material->diffuse_r = 1.0f;
    reader->material->diffuse_g = 1.0f;
    reader->material->diffuse_b = 1.0f;
    reader->material->word = (reader->material->word & ~0x1000U) | 0x2000U;
    reader->material->word |= 0xc000U;
    reader->material->opacity = 1.0f;
    reader->material->word = (reader->material->word & ~14U) | 1U;
    reader->material->word |= 0x40000U;
    reader->material->texture_id = (i16)texture_id;
    reader->material->word = (reader->material->word & ~0x200U) | 0x100U;
    reader->material->word = (reader->material->word & ~0x800U) | 0x400U;
    memset(&description, 0, sizeof(description));
    description.default_scale = 1.0f;
    description.layer_flags |= 0x1000;
    description.flags = 0x1000;
    description.diffuse_map_ids[0] = texture_id;
    description.diffuse_colours[0] = 0xffffffff;
    description.vertex_format = (description.vertex_format & ~0x3000U) | 0x40901U;
    NuMtlSetShaderDesc((MtlColourView *)reader->material, (MtlShaderDescBlob *)&description);
    NuMtlUpdate(reader->material);
    platform = (NUQFNT_RENDER_DATA *)((buffer->addr + 15) & ~15U);
    reader->platform_data = platform;
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(*platform);
    platform = reader->platform_data;
    reader->x_scale = &platform->x_scale;
    reader->y_scale = &platform->y_scale;
    reader->color_abgr = &platform->colour;
    reader->hdr = NULL;
    return 0;
}

// FUNCTION: LEGOINDY 0x00703b10
__declspec(noinline) QFntLoadResult *FUN_00703b10(const char **path, i32 a, i32 b) {
    if (*path == NULL) {
        return NULL;
    }
    i32 *blk = (i32 *)NuPtrBlockFix((void *)*path);
    QFntLoadResult *font = (QFntLoadResult *)blk[0];
    i32 v = blk[1];
    char **pp = (char **)a;
    char *tex = *pp;
    *pp = tex + 0x80;
    *(i32 *)(tex + 0x74) = v;
    *(i32 *)(tex + 0x78) = 0x200000;
    i32 id = NuTexCreateNative((nunativetex_s *)tex);
    NuQFntReadPS(font, id, 4, 0, pp, b);
    return font;
}

extern i64 NuFileOpenSize(i32 id);

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_006d46d0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006d46d0_702760(void *p) {
    Unk_006d46d0(p);
}

// FUNCTION: LEGOINDY 0x00703b60
QFntLoadResult *FUN_00703b60(char *name, u32 *cursor, u32 limit) {
    char path[0x404];
    if (!NuStrFixExtPlatform(path, name, "fnt", 0x400, "pc")) {
        Unk_006d46d0();
        return 0;
    }
    if (*cursor < limit && *cursor != 0 && limit != 0) {
        i32 file = NuFileOpen(path, 0);
        if (file == 0) {
            return 0;
        }
        u32 size = (u32)NuFileOpenSize(file);
        u32 old = *cursor;
        *cursor = (old + 0x1f) & 0xffffffe0;
        const char *buf = (const char *)*cursor;
        *cursor += size;
        if (*cursor > limit) {
            *cursor = old;
            return 0;
        }
        NuFileRead(file, (void *)buf, size);
        NuFileClose(file);
        return FUN_00703b10(&buf, (i32)cursor, limit);
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00703c90
void FUN_00703c90(i32 a, i32 b) {
    const char *path = g_unk00973910;
    QFntLoadResult *font = FUN_00703b10(&path, a, b);
    *(QFntLoadResult **)&g_unk029f3b8c = font;
    if (font != NULL) {
        font->scale = 1.0f;
    }
}

// FUNCTION: LEGOINDY 0x00703cc0
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height) {
    u16 glyph_index;
    f32 x_scale;
    f32 y_scale;
    QFntView *font = (QFntView *)fontp;
    if (font == NULL) {
        font = g_unk029f3b8c;
    }
    if (font == NULL) {
        return;
    }
    glyph_index = QFntEncodeM(font);
    if (glyph_index != 0xffff) {
        x_scale = (f32)(width * 7.0 / font->glyphs[glyph_index].width);
        y_scale = (f32)(height * 18.0 / font->height);
    } else {
        y_scale = (f32)(height * 18.0 / font->height);
        x_scale = y_scale / height;
    }
    *font->scale_x = x_scale;
    if (g_unk029f3b94 & 4) {
        *font->scale_y = y_scale;
    } else {
        *font->scale_y = (f32)(y_scale * 0.5);
    }
    NuQFntSetScale2d((VUFNT *)font, x_scale, y_scale);
}

// FUNCTION: LEGOINDY 0x00703da0
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z) {
    void *stream;
    if (font == NULL) {
        font = system_qfont;
        if (font == NULL) {
            return;
        }
    }
    if (NuQFntMode & 2) {
        stream = NULL;
    } else {
        stream = (char *)*(void **)((char *)font + 0x40) + 4;
    }
    NuQFntMoveRS(stream, font, x, y, z);
}

void NuVpGetPosition2(f32 *x, f32 *y);
extern u32 g_unk029f27b8;
extern i32 g_unk029f27bc;
extern f32 g_unk029f27c0;
extern f32 g_unk029f27c4;
extern f32 g_unk029f27c8;
extern f32 g_unk029f27cc;
extern f32 g_unk029f27d0;
extern i32 g_unk029e4bc8;
extern i32 g_unk029e4bcc;
extern i32 g_unk029f3bd0;
extern i32 g_unk029f3bd4;
extern i32 g_unk00973304;
extern i32 g_unk00973308;

struct QfMtl {
    char pad0[0x40];
    u32 word;
    u32 word2;
    char pad1[0x74 - 0x48];
    i16 texture_id;
    i16 sort_priority;
    char pad2[0x2c0 - 0x78];
    u16 count;
    char pad3[2];
};

struct QfGlyph {
    f32 u0, v0, u1, v1;
    u32 unk;
};

struct QfLegacy {
    char pad0[0xc];
    i16 height;
    char pad1[6];
    i16 baseline;
    i16 ic_gap;
    QfMtl *material;
    i32 glyph_count;
    u8 character_map[256];
    QfGlyph glyphs[256];
};

struct QfRender {
    u32 colour;
    f32 x, y, z;
    char pad[0x40];
    f32 x_scale, y_scale;
};

struct QfDim {
    i32 width;
    i32 height;
};

struct QfVucharidx {
    u16 unicode;
    u16 index;
};

struct QfVufntChar {
    f32 x, y, width;
};

struct QfVufnt {
    u8 unknown_0000[6];
    u16 flags;
    i32 size;
    i32 glyph_count;
    i32 unicode_count;
    f32 height;
    f32 baseline;
    f32 space_width;
    i32 mode;
    f32 ic_gap;
    void *legacy_font;
    f32 *x_scale;
    f32 *y_scale;
    QfVufntChar *glyphs;
    QfVucharidx *unicode_map;
    void *hdr;
    QfMtl *material;
    u32 *color_abgr;
    QfRender *platform_data;
};

// GLOBAL: LEGOINDY 0x029f2308
extern QfDim **g_unk029f2308;

void Unk_006c69c0(QfMtl *mtl, i32 plane);

void _NuMtlUpdatePS(QfMtl *mtl);

extern "C" void *FUN_00712940(void *p, int v, u32 n);

// FUNCTION: LEGOINDY 0x00703df0
QfVufnt *NuQFntCreate(QfLegacy *font, i32 flags, i32 options, VARIPTR *buffer, VARIPTR *end) {
    i32 sort_priority = options >> 16;
    options &= 0xffff;
    f32 width = (f32)g_unk029f2308[font->material->texture_id - 1]->width;
    f32 height = (f32)g_unk029f2308[font->material->texture_id - 1]->height;
    QfVufnt *result = (QfVufnt *)((buffer->addr + 15) & ~15U);
    i32 i;
    i32 index;
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(*result) + sizeof(QfRender);
    FUN_00712940(result, 0, sizeof(*result) + sizeof(QfRender));
    result->platform_data = (QfRender *)(result + 1);
    result->glyph_count = font->glyph_count;
    result->legacy_font = font;
    result->height = font->height;
    result->baseline = font->baseline;
    result->ic_gap = font->ic_gap;
    result->space_width = font->glyphs[0].u1 * width - font->glyphs[0].u0 * width;
    result->hdr = buffer->void_ptr;
    *buffer->f32_ptr = result->ic_gap;
    buffer->addr += 4;
    *buffer->f32_ptr = result->height;
    buffer->addr += 4;
    *buffer->f32_ptr = 1.0f / width;
    buffer->addr += 4;
    *buffer->f32_ptr = 1.0f / height;
    buffer->addr += 4;
    *(i32 *)buffer->void_ptr = 0;
    buffer->addr += 4;
    *(i32 *)buffer->void_ptr = 0;
    buffer->addr += 4;
    *buffer->f32_ptr = result->space_width;
    buffer->addr += 4;
    *(i32 *)buffer->void_ptr = 0;
    buffer->addr += 4;
    result->x_scale = buffer->f32_ptr;
    *buffer->f32_ptr = 1.0f;
    buffer->addr += 4;
    result->y_scale = buffer->f32_ptr;
    *buffer->f32_ptr = 0.5f;
    buffer->addr += 4;
    result->glyphs = (QfVufntChar *)buffer->void_ptr;
    for (i = 0; i < (font->glyph_count < 256 ? font->glyph_count : 256); ++i) {
        f32 x = font->glyphs[i].u0 * width;
        *buffer->f32_ptr = x;
        buffer->addr += 4;
        *buffer->f32_ptr = font->glyphs[i].v0 * height;
        buffer->addr += 4;
        *buffer->f32_ptr = font->glyphs[i].u1 * width - font->glyphs[i].u0 * width;
        buffer->addr += 4;
    }
    result->unicode_map = (QfVucharidx *)buffer->void_ptr;
    for (i = 0; i < 256; ++i) {
        index = font->character_map[i];
        if (index == 255) {
            index = 0;
        }
        *buffer->char_ptr++ = (char)(i == 32 ? font->glyph_count : index);
    }
    result->material = (QfMtl *)((buffer->addr + 15) & ~15U);
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(QfMtl);
    memcpy(result->material, font->material, sizeof(QfMtl));
    Unk_006c69c0(result->material, options);
    if (flags & 8) {
        result->material->word2 &= ~4U;
    } else {
        result->material->word2 |= 4U;
    }
    result->material->word = (result->material->word & ~0x10000U) | 0x20000U;
    if (flags & 2) {
        result->material->word &= ~15U;
    } else {
        result->material->word = (result->material->word & ~14U) | 1U;
    }
    if (flags & 0x40) {
        result->material->word &= ~0xc000U;
    } else if (flags & 0x20) {
        result->material->word = (result->material->word & ~0x8000U) | 0x4000U;
    } else {
        result->material->word |= 0xc000U;
    }
    if (flags & 4) {
        result->material->word = (result->material->word & ~0x20U) | 0x10U;
    } else if (flags & 0x10) {
        result->material->word = (result->material->word & ~0x10U) | 0x20U;
    } else {
        result->material->word &= ~0x30U;
    }
    result->material->sort_priority = (i16)sort_priority;
    QfMtl *m = result->material;
    _NuMtlUpdatePS(m);
    m->count += 1;
    result->platform_data->x = result->platform_data->y = result->platform_data->z = 0.0f;
    return result;
}
struct PrimMtl;
extern f32 g_unk029f3b88;

void FUN_006cc6a0(u32 primitive_type, u32 vertex_format, PrimMtl *material, NUMTX *matrix);

void FUN_006cc500(u32 primitive_type, u32 vertex_format, PrimMtl *material);

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) u16 UnicodeToIndexFast(QfVucharidx *map, i32 count, u16 unicode) {
    i32 middle = count / 2;
    i32 low;
    i32 high;
    if (unicode > map[count - 1].unicode) {
        return 0xffff;
    }
    low = 0;
    high = count - 1;
    while (map[middle].unicode != unicode) {
        if (high == low + 1) {
            if (map[high].unicode == unicode) {
                return map[high].index;
            }
            if (map[low].unicode == unicode) {
                return map[low].index;
            }
            return 0xffff;
        }
        if (map[middle].unicode > unicode) {
            high = middle;
            middle = (low + high) >> 1;
        } else if (map[middle].unicode < unicode) {
            low = middle;
            middle = (low + high) >> 1;
        } else if (high == low) {
            return 0xffff;
        }
    }
    return map[middle].index;
}

namespace {}

// namespace

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

#define QFNT_VERTEX(colour, X, Y, Z, U, V)                                                                                                 \
    do {                                                                                                                                   \
        NuPrim2DAddCLR(colour);                                                                                                            \
        NuPrim2DAddUVInline(U, V);                                                                                                         \
        NuPrim2DAddXYZInline(X, Y, Z);                                                                                                     \
    } while (0)

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintCharW)
// The font behind the opaque VUFNT. A cast to a QfVufnt local would add a
// symbol and change the order of the float operands.
struct vufnt_s : QfVufnt {};

struct Unk029f2cbcBlur {
    i32 enabled;
    NUMTX previous;
    NUMTX current;
    f32 frame_time;
    f32 scale;
};

extern Unk029f2cbcBlur g_unk029f293c;
extern i32 g_unk00978328;
extern NUMTX g_unk02a114b0;

void NuMtxGetTranslation(NUMTX *matrix, NUVEC *translation);
extern "C" NUMTX CameraMtx;
static Mtl6fdbf0 *g_unk029f3bf0 = 0;

struct SCREENGRAB_TILE_PARAMS {
    i8 channels[4];
    u16 width; // 0x4
};

// The BMP headers, as in wingdi.h.
#pragma pack(push, 2)

struct ScreenGrabBmpFileHeader {
    u16 bfType;
    u32 bfSize;
    u16 bfReserved1;
    u16 bfReserved2;
    u32 bfOffBits;
};

#pragma pack(pop)

struct ScreenGrabBmpInfoHeader {
    u32 biSize;
    i32 biWidth;
    i32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    i32 biXPelsPerMeter;
    i32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

struct NUVISIOCTREENODE {
    NUVEC minimum;
    u32 pad0c;
    NUVEC maximum;
    u32 pad1c;
    NUVISIOCTREENODE *children[8];
    i32 child_count;
    i32 inside_count;       // 0x44
    i32 *inside_instances;  // 0x48
    i32 partial_count;      // 0x4c
    i32 *partial_instances; // 0x50
    i32 pad54;
    f32 far_clip;
};

struct OCTREE_STACK_ENTRY {
    NUVISIOCTREENODE *node;
    i32 next_child;
};

struct Unk00705d60Octree {
    NUVISIOCTREENODE *root;
};

struct Unk00705d60Result {
    i32 instance_count;        // 0x00
    Unk00705d60Octree *octree; // 0x04
    char pad8[0x20 - 8];
    u8 *clip_results; // 0x20
    u32 pad24;
    u32 flags; // 0x28
};

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

struct Unk0072fd90Cam {
    NUMTX mtx;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
    f32 f50;
    f32 f54;
    f32 f58;
    char pad5c[4];
    NUVEC scale;
};

struct Unk00705fd0Occlusion {
    u8 initialized;
    u8 enabled;
    char pad2[0x152];

    struct Set {
        char pad0[0x14];
        u8 queries_prepared;
    } *current_set;
};

extern i32 g_unk029f3bd0;
extern i32 g_unk029f3bd4;

struct TbView {
    i32 uses_buffer;
    i32 slot_count;
    i32 *a[8];
    i32 visible;
};

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutimebar_gen.cpp"
