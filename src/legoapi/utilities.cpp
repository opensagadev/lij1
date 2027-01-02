// legoapi/utilities.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/core/config/cheat.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"

#include <stdlib.h>
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    nuvec_s v010 = {0.0f, 1.0f};
}
nuvec_s g_unk009334c8 = {1.0f, 1.0f, 1.0f};
u32 LAYER_HOVERIGNORE = 0xffffffff;
u64 CharacterMaskAll = 0xffffffffffffffff;
f32 g_unk009334e0 = 0.00762f;
f32 g_unk009334e4 = 0.9f;
extern "C" {
    i32 dco_id = -1;
    f32 dco_reflectcoord = 2e+06f;
}

static f32 UtilitiesFabs(f32 value);

/* The SDK's inline NuFdiv: a quotient that is 0 when either operand is 0. */
static f32 UtilitiesFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static void NuMtxCopyInline(NUMTX *result, NUMTX *source) {
    result->m00 = source->m00;
    result->m01 = source->m01;
    result->m02 = source->m02;
    result->m03 = source->m03;
    result->m10 = source->m10;
    result->m11 = source->m11;
    result->m12 = source->m12;
    result->m13 = source->m13;
    result->m20 = source->m20;
    result->m21 = source->m21;
    result->m22 = source->m22;
    result->m23 = source->m23;
    result->m30 = source->m30;
    result->m31 = source->m31;
    result->m32 = source->m32;
    result->m33 = source->m33;
}

NUVEC v001 = {0.0f, 0.0f, 1.0f};
NURAND GAMERAND = {0x1f3ad27f};
i32 qseed = 0x3039;

i32 Unk_005a0070(void) {
    return qseed;
}

void ResetSeeds(void) {
    // The PC runtime uses srand.
    srand(0);
    qseed = 0x3039;
    GAMERAND.value = 0x1f3ad27f;
    NuRandSeed(0);
    DebrisSetSeed(0);
    NuRandSetSeed(NULL, 0);
    NuPartSetSeed(0);
}

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step) {
    if (current > target) {
        current -= step;
        if (current < target) {
            current = target;
        }
    } else if (current < target) {
        current += step;
        if (current > target) {
            current = target;
        }
    }
    return current;
}

extern "C" f32 SeekValF(f32 current, f32 target, f32 rate) {
    f32 blend;

    blend = rate * FRAMETIME;
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    return current + (target - current) * blend;
}

extern "C" void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate) {
    f32 blend;

    blend = rate * FRAMETIME;
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    result->x = current->x + (target->x - current->x) * blend;
    result->y = current->y + (target->y - current->y) * blend;
    result->z = current->z + (target->z - current->z) * blend;
}

extern "C" void CapVec(NUVEC *input, f32 maximum, NUVEC *output) {
    f32 length_squared = input->x * input->x + input->y * input->y + input->z * input->z;
    if (length_squared > maximum * maximum) {
        f32 factor = maximum / NuFsqrt(length_squared);
        output->x *= factor;
        output->y *= factor;
        output->z *= factor;
    }
}

i32 SphereSphereOverlap(NUVEC *a, f32 radius_a, NUVEC *b, f32 radius_b) {
    f32 x = b->x - a->x;
    f32 y = b->y - a->y;
    f32 z = b->z - a->z;
    f32 radius = radius_a + radius_b;
    return x * x + y * y + z * z <= radius * radius;
}

i32 SphereSphereOverlapScaleY(NUVEC *position_a, f32 radius_a, f32 y_radius_a, NUVEC *position_b, f32 radius_b, f32 y_radius_b) {
    f32 dx = position_b->x - position_a->x;
    f32 dz = position_b->z - position_a->z;
    f32 dy = position_b->y - position_a->y;
    f32 radius;
    if (radius_a != y_radius_a || radius_b != y_radius_b) {
        dy *= (radius_a + radius_b) / (y_radius_a + y_radius_b);
    }
    radius = radius_a + radius_b;
    return dx * dx + dy * dy + dz * dz <= radius * radius;
}

i32 OnOrInsidePlane(NUVEC *point, NUVEC *plane_point, NUVEC *plane_normal, NUVEC *corrected_point, f32 normal_offset, f32 *distance_out) {
    NUVEC test_point;
    f32 distance;
    f32 correction;
    if (normal_offset == 0.0f) {
        test_point = *point;
    } else {
        NuVecScale(&test_point, plane_normal, normal_offset);
        NuVecAdd(&test_point, &test_point, point);
    }
    distance = (f32)(((f64)test_point.x - (f64)plane_point->x) * (f64)plane_normal->x +
                     ((f64)test_point.y - (f64)plane_point->y) * (f64)plane_normal->y +
                     ((f64)test_point.z - (f64)plane_point->z) * (f64)plane_normal->z);
    if (distance_out != NULL) {
        *distance_out = distance;
    }
    if (distance <= 0.0f) {
        if (corrected_point != NULL) {
            correction = (f32)(-((f64)distance - 0.5));
            NuVecScale(corrected_point, plane_normal, correction);
            NuVecAdd(corrected_point, corrected_point, point);
        }
        return 1;
    }
    return 0;
}

extern "C" i32 OnOrOutsidePlane(NUVEC *point, NUVEC *plane_point, NUVEC *normal) {
    return (point->y - plane_point->y) * normal->y + (point->x - plane_point->x) * normal->x + (point->z - plane_point->z) * normal->z >=
           0.0;
}

u16 temp_xrot = 0;
u16 temp_zrot = 0;

void FindAnglesZX(NUVEC *normal, u16 *x_rotation, u16 *z_rotation) {
    u16 x_angle = (u16)NuAtan2D(normal->z, normal->y);
    NUVEC rotated;
    u16 z_angle;

    if (x_rotation != NULL) {
        *x_rotation = x_angle;
    }
    temp_zrot = x_angle;
    NuVecRotateX(&rotated, normal, 0 - x_angle);
    z_angle = (u16)NuAtan2D(rotated.x, rotated.y);
    if (z_rotation != NULL) {
        *z_rotation = (u16)-z_angle;
    }
    temp_xrot = (u16)-z_angle;
}

i32 i_temp_xrot = 0;
u16 temp_yrot = 0;

void FindAnglesXY(NUVEC *direction, u16 *x_rotation, u16 *y_rotation) {
    f32 horizontal_squared;
    temp_yrot = (u16)NuAtan2D(direction->x, direction->z);
    if (y_rotation) {
        *y_rotation = temp_yrot;
    }
    horizontal_squared = direction->x * direction->x + direction->z * direction->z;
    i_temp_xrot = -NuAtan2D(direction->y, NuFsqrt(horizontal_squared));
    temp_zrot = (u16)i_temp_xrot;
    if (x_rotation) {
        *x_rotation = temp_zrot;
    }
}

void GetRotationAngles(NUVEC *direction, u16 *x_rotation, u16 *y_rotation) {
    NUVEC rotated;
    NUVEC copy = *direction;
    u16 y_angle = (u16)-NuAtan2D(copy.z, copy.x);
    NuVecRotateY(&rotated, &copy, -y_angle);
    *x_rotation = (u16)-NuAtan2D(rotated.x, rotated.y);
    *y_rotation = y_angle;
}

i32 RotDiff(u16 current, u16 target) {
    i32 difference = target - current;

    if (difference > 0x8000) {
        difference -= 0x10000;
    } else if (difference < -0x8000) {
        difference += 0x10000;
    }
    return difference;
}

extern "C" u16 SeekRot(u16 current, u16 target, f32 rate) {
    f32 blend;
    i32 difference;
    i32 angle;

    blend = rate * FRAMETIME;
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    difference = target - current;
    if (difference > 0x8000) {
        difference -= 0x10000;
    } else if (difference < -0x8000) {
        difference += 0x10000;
    }
    angle = (i32)((f32)current + (f32)difference * blend);
    return (u16)angle;
}

u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference) {
    if (target == current) {
        return target;
    }
    i32 step = (i32)(rate * FRAMETIME);
    if (step == 0) {
        return current;
    }
    i32 diff = RotDiff(current, target);
    if (difference != NULL) {
        *difference = diff;
    }
    if (diff > 0) {
        if (diff <= step) {
            return target;
        }
        return current + step;
    }
    if (diff >= -step) {
        return target;
    }
    return current - step;
}

u16 TurnRotClockwise(u16 current, u16 target, i32 rate) {
    if (target == current) {
        return target;
    }
    rate = abs(rate);
    i32 step = (i32)(rate * FRAMETIME);
    if (step == 0) {
        return current;
    }
    i32 from = current;
    i32 to = target;
    if (to < from) {
        to += 0x10000;
    }
    if (to - from > step) {
        return from + step;
    }
    return to;
}

u16 TurnRotAntiClockwise(u16 current, u16 target, i32 rate) {
    if (target == current) {
        return target;
    }
    rate = abs(rate);
    i32 step = (i32)(rate * FRAMETIME);
    if (step == 0) {
        return current;
    }
    i32 from = current;
    i32 to = target;
    if (from < to) {
        to -= 0x10000;
    }
    if (abs(to - from) <= step) {
        return to;
    }
    return from - step;
}

f32 PushingTowardsAngle(u16 input_angle, u16 direction) {
    NUVEC input;
    NUVEC target;
    NuVecRotateY(&input, &v001, input_angle);
    NuVecRotateY(&target, &v001, direction);
    return input.x * target.x + input.z * target.z;
}

extern "C" void AnglesBetweenPoints(NUVEC *from, NUVEC *to, u16 *vertical, u16 *horizontal) {
    f32 x = to->x - from->x;
    f32 y = to->y - from->y;
    f32 z = to->z - from->z;
    *vertical = NuAtan2D(y, NuFsqrt(x * x + z * z));
    *horizontal = NuAtan2D(x, z);
}

void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity, f32 speed, NUVEC *direction, NUVEC *intercept) {
    NUVEC prediction = *target;
    i32 i;
    for (i = 0; i < 3; ++i) {
        f32 distance;
        f32 time;
        NuVecSub(direction, &prediction, origin);
        distance = NuVecMag(direction);
        time = UtilitiesFdiv(distance, speed);
        NuVecAddScale(&prediction, target, velocity, time);
    }
    NuVecSub(direction, &prediction, origin);
    if (intercept != NULL) {
        *intercept = prediction;
    }
}

void RotateGameMatrix(NUMTX *matrix, i32 order, u16 x, u16 y, u16 z) {
    switch (order) {
        case 0:
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            break;
        case 1:
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            break;
        case 2:
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            break;
        case 3:
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            break;
    }
}

i32 MatrixReflection(NUMTX *matrix, i32 axis, f32 plane, f32 override_plane, NUMTX *result) {
    switch (axis) {
        case 1:
            *result = *matrix;
            result->m00 = -result->m00;
            result->m10 = -result->m10;
            result->m20 = -result->m20;
            result->m30 = plane - (result->m30 - plane);
            return 1;
        case 2:
            if ((f64)override_plane != 2000000.0 && (MatrixReflection_CanOverrideFn == NULL || MatrixReflection_CanOverrideFn() != 0)) {
                plane = override_plane;
            }
            *result = *matrix;
            result->m01 = -result->m01;
            result->m11 = -result->m11;
            result->m21 = -result->m21;
            result->m31 = plane - (result->m31 - plane);
            return 1;
        case 3:
            *result = *matrix;
            result->m02 = -result->m02;
            result->m12 = -result->m12;
            result->m22 = -result->m22;
            result->m32 = plane - (result->m32 - plane);
            return 1;
        default:
            return 0;
    }
}

i32 MatrixReflectionVU0_AXISY(NUMTX *matrix, f32 plane, f32 override_plane, NUMTX *result) {
    if ((f64)override_plane != 2000000.0 && (MatrixReflection_CanOverrideFn == NULL || MatrixReflection_CanOverrideFn() != 0)) {
        plane = override_plane;
    }
    NuMtxCopyInline(result, matrix);
    result->m01 = -result->m01;
    result->m11 = -result->m11;
    result->m21 = -result->m21;
    result->m31 = plane - (result->m31 - plane);
    return 1;
}

extern "C" void InterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second, float fraction) {
    SeekVec(NUMTX_GET_ROW_VEC(result, 0), NUMTX_GET_ROW_VEC(first, 0), NUMTX_GET_ROW_VEC(second, 0), fraction);
    SeekVec(NUMTX_GET_ROW_VEC(result, 1), NUMTX_GET_ROW_VEC(first, 1), NUMTX_GET_ROW_VEC(second, 1), fraction);
    SeekVec(NUMTX_GET_ROW_VEC(result, 2), NUMTX_GET_ROW_VEC(first, 2), NUMTX_GET_ROW_VEC(second, 2), fraction);
    NuVecNorm(NUMTX_GET_ROW_VEC(result, 0), NUMTX_GET_ROW_VEC(result, 0));
    NuVecNorm(NUMTX_GET_ROW_VEC(result, 1), NUMTX_GET_ROW_VEC(result, 1));
    NuVecNorm(NUMTX_GET_ROW_VEC(result, 2), NUMTX_GET_ROW_VEC(result, 2));
}

void QuatInterpolateRotationMatrix(NUMTX *out, NUMTX *left, NUMTX *right, f32 fraction) {
    NUQUAT a;
    NUQUAT b;
    NUQUAT value;
    NuMtxToQuat(right, &b);
    NuMtxToQuat(left, &a);
    NuQuatSlerp(&value, &a, &b, fraction);
    NuQuatToMtx(&value, out);
}

extern i32 VehicleArea;
void PlatOnOff(i32 index, i32 enabled);
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1c4 - 0x1a5];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

extern "C" f32 NewShadowEx(nuvec_s *position, f32 unk, f32 height_above, f32 height_below, i32 terrain_mask);

// from lb1 gameapi/utilities_unk.cpp
extern "C" f32 GameShadow(struct gameobject_s *object_, nuvec_s *position, f32 probe_height, i32 terrain_mask) {
    struct GameObject_s *object = (struct GameObject_s *)object_;
    i32 disabled_platforms[16];
    i32 disabled_platform_count = 0;

    if (object != 0) {
        WORLDINFO_s *world = WorldInfo_CurrentlyActive();
        if (object->platform_id != -1) {
            disabled_platforms[disabled_platform_count++] = object->platform_id;
        }

        if (world != 0 && world->shadow_platform_list != 0 && VehicleArea == 0 && (object->flags1fc & 0x80) == 0) {
            CHARPLATFORMSYS_s *system = world->shadow_platform_list;
            for (i32 i = 0; i < system->platform_count; i++) {
                if (((struct GameObject_s *)system->platforms[i].object) != 0) {
                    disabled_platforms[disabled_platform_count++] = ((struct GameObject_s *)system->platforms[i].object)->platform_id;
                }
            }
        }

        for (i32 i = 0; i < disabled_platform_count; i++) {
            PlatOnOff(disabled_platforms[i], 0);
        }

        if (LAYER_HOVERIGNORE != 0xffffffff && ((struct CHARACTERDATA *)object->p54)->game_character->hover_height == 0.0f) {
            terrain_mask &= ~LAYER_HOVERIGNORE;
        }
    }

    f32 shadow_height = NewShadowEx(position, 0.0f, probe_height, probe_height, terrain_mask);

    if (object != 0 && object->platform_id != -1) {
        PlatOnOff(object->platform_id, 1);
    }
    for (i32 i = 0; i < disabled_platform_count; i++) {
        PlatOnOff(disabled_platforms[i], 1);
    }
    return shadow_height;
}

f32 BlobShadowFade(NUVEC *position, f32 fade_start, f32 fade_end, f32 alpha) {
    NUVEC delta;
    f32 distance_squared;
    if (alpha <= 0.0f) {
        return 0.0f;
    }
    NuVecSub(&delta, position, &pNuCam->mtx.translation);
    distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (distance_squared < fade_end * fade_end) {
        if (distance_squared > fade_start * fade_start) {
            return (1.0f - (NuFsqrt(distance_squared) - fade_start) / (fade_end - fade_start)) * alpha;
        }
        return alpha;
    }
    return 0.0f;
}

static void SplinePointAngles(NUGSPLINE *spline, i32 index, i32 looping, u16 *pitch, u16 *angle) {
    NUVEC *current;
    NUVEC *previous;
    NUVEC *next;
    i32 previous_index;
    i32 next_index;
    f32 dx;
    f32 dy;
    f32 dz;

    if (pitch == NULL && angle == NULL) {
        return;
    }
    dx = dy = dz = 0.0f;
    current = &spline->pts[index];
    previous = NULL;
    previous_index = index - 1;
    if (previous_index < 0 && looping) {
        previous = &spline->pts[spline->length - 1];
    } else if (previous_index >= 0) {
        previous = &spline->pts[previous_index];
    }
    if (previous != NULL) {
        dx += current->x - previous->x;
        dy += current->y - previous->y;
        dz += current->z - previous->z;
    }
    next = NULL;
    next_index = index + 1;
    if (next_index >= spline->length && looping) {
        next = spline->pts;
    } else if (next_index < spline->length) {
        next = &spline->pts[next_index];
    }
    if (next != NULL) {
        dx += next->x - current->x;
        dy += next->y - current->y;
        dz += next->z - current->z;
    }
    if (pitch != NULL) {
        *pitch = NuAtan2D(dy, NuFsqrt(dx * dx + dz * dz));
    }
    if (angle != NULL) {
        *angle = NuAtan2D(dx, dz);
    }
}

void PointAlongSpline(NUGSPLINE *spline, f32 along, NUVEC *position, u16 *angle, u16 *pitch, i32 looping) {
    u32 extent;
    u32 fixed;
    i32 index;
    i32 next_index;
    NUVEC *current;
    NUVEC *next;
    f32 fraction;
    u16 next_angle;
    u16 next_pitch;

    if (angle != NULL) {
        *angle = 0;
    }
    if (pitch != NULL) {
        *pitch = 0;
    }
    if (spline == NULL) {
        return;
    }
    if (along > 1.0f) {
        along = 1.0f;
    } else if (along < 0.0f) {
        along = 0.0f;
    }

    if (looping) {
        extent = (u32)spline->length << 16;
    } else {
        extent = (u32)(spline->length - 1) << 16;
    }
    fixed = (u32)(i32)((f32)extent * along);
    index = (i32)(fixed >> 16);
    current = &spline->pts[index];
    *position = *current;
    SplinePointAngles(spline, index, looping, pitch, angle);
    next_index = index + 1;
    if (next_index >= spline->length) {
        if (!looping) {
            return;
        }
        next_index = 0;
    } else if (next_index < 0) {
        return;
    }
    fixed &= 0xffff;
    if (fixed == 0) {
        return;
    }

    next = &spline->pts[next_index];
    fraction = fixed * (1.0f / 65536.0f);
    position->x += (next->x - current->x) * fraction;
    position->y += (next->y - current->y) * fraction;
    position->z += (next->z - current->z) * fraction;
    SplinePointAngles(spline, next_index, looping, pitch != NULL ? &next_pitch : NULL, angle != NULL ? &next_angle : NULL);
    if (angle != NULL) {
        *angle += (i32)(RotDiff(*angle, next_angle) * fraction);
    }
    if (pitch != NULL) {
        *pitch += (i32)(RotDiff(*pitch, next_pitch) * fraction);
    }
}

extern "C" f32 SplineLength(NUGSPLINE *spline, i32 closed) {
    i32 segment_count;
    i32 segment;
    f32 length;
    NUVEC *previous;
    if (spline == NULL) {
        return 0.0f;
    }
    if (spline->length < 2) {
        return 0.0f;
    }
    segment_count = closed ? spline->length : spline->length - 1;
    length = 0.0f;
    previous = spline->pts;
    for (segment = 0; segment < segment_count; ++segment) {
        NUVEC *next = &spline->pts[segment == spline->length - 1 ? 0 : segment + 1];
        NUVEC difference;
        NuVecSub(&difference, next, previous);
        length += NuVecMag(&difference);
        previous = next;
    }
    return length;
}

i32 StreamingInsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1) {
    return (x - x0) * (z1 - z0) + (z - z0) * (x0 - x1) >= 0.0f;
}

extern "C" i32 LineCrossedXZ(f32 ax, f32 az, f32 bx, f32 bz, f32 cx, f32 cz, f32 dx, f32 dz) {
    i32 result;
    if (!((bx - cx) * (dz - cz) + (bz - cz) * (cx - dx) >= 0.0f) && (ax - cx) * (dz - cz) + (az - cz) * (cx - dx) >= 0.0f) {
        result = 1;
        if ((bx - ax) * (cz - az) + (bz - az) * (ax - cx) >= 0.0f && (bx - dx) * (az - dz) + (bz - dz) * (dx - ax) >= 0.0f) {
            result = 2;
        }
    } else {
        result = 0;
    }
    return result;
}

extern "C" f32 DistanceToLineXZ(NUVEC *position, NUVEC *first, NUVEC *second);

f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

// from lb1 gameapi/utilities_unk.cpp
f32 RatioAlongLineXZ(nuvec_s *point, nuvec_s *start, nuvec_s *end) {
    f32 dx = end->x - start->x;
    f32 dz = end->z - start->z;
    u16 angle = -NuAtan2D(dx, dz);
    f32 sine = NuSinApprox(angle);
    f32 cosine = NuCosApprox(angle);
    f32 along = (point->z - start->z) * cosine - (point->x - start->x) * sine;
    if (along <= 0.0f) {
        return 0.0f;
    }
    f32 length = dz * cosine - dx * sine;
    if (along >= length) {
        return 1.0f;
    }
    return along / length;
}

extern i32 g_unk00933c5c;

// from lb1 gameapi/techno_unk.cpp
void FUN_0059fdc0(char *o, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    if (*(u8 *)(o + 0x9c3) == 1 && *(i8 *)(o + 0x9c5) == g_unk00933c5c) {
        out[0] = *(f32 *)(o + 0x94c);
        out[1] = *(f32 *)(o + 0x950) - (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c));
        out[2] = *(f32 *)(o + 0x954);
    } else {
        ((u32 *)out)[0] = *(u32 *)(o + 0x5c);
        ((u32 *)out)[1] = *(u32 *)(o + 0x60);
        ((u32 *)out)[2] = *(u32 *)(o + 0x64);
    }
}

extern "C" i32 HIGHGAMEOBJECT;
// ? Obj
extern i32 g_unk00933c1c;
extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;

static i32 FindTwoGameObjects(char **out, i32 a, char *skip, i32 c) {
    if (g_unk00933c5c == -1 || g_unk00933c60 == -1 || g_unk00933c64 == -1) {
        return 0;
    }
    if (out != 0) {
        out[1] = 0;
        out[0] = 0;
    }
    i32 n = 0;
    char *obj = (char *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x15b0) {
        u32 fl = *(u32 *)(obj + 0x1fc);
        if ((fl & 1) && (fl & 0x1000) && skip != obj) {
            if (g_unk00933c5c != -1 &&
                (*(i8 *)(obj + 0x9c5) == g_unk00933c5c || *(i8 *)(obj + 0x9c5) == g_unk00933c60 || *(i8 *)(obj + 0x9c5) == g_unk00933c64) &&
                *(i32 *)(obj + 0x9a8) == a) {
                if (out != 0) {
                    out[n] = obj;
                }
                n++;
            }
            if (n < 2) {
                if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk00933c1c != -1 && *(i8 *)(obj + 0x9c5) == g_unk00933c1c) {
                    if (out != 0) {
                        out[n] = obj;
                    }
                    n++;
                }
            }
            if (n == 2) {
                if (c == 0 && out != 0) {
                    char *p = out[1];
                    char *q = out[0];
                    if (*(f32 *)(p + 0x97c) < *(f32 *)(q + 0x97c)) {
                        out[0] = p;
                        out[1] = q;
                    }
                }
                return 2;
            }
        }
    }
    return n;
}

// from lb1 gameapi/techno_unk.cpp
void FUN_0059fe20(char *obj, f32 *out) {
    char *t = *(char **)(obj + 0x9a8);
    char *pair[2];
    if (FindTwoGameObjects(pair, (i32)t, 0, 0) == 2 && pair[1] == obj) {
        *(nuvec_s *)out = *(nuvec_s *)(pair[0] + 0x190);
    } else {
        *(nuvec_s *)out = *(nuvec_s *)(t + 0x30);
    }
}

// from lb1 legogame/unk_005c3640.cpp
void Unk_0059fea0(void) {
}

// from lb1 gameapi/techno_unk.cpp
void NuTexAnimScriptMissing(void) {
}

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

// from lb1 gameapi/utilities_unk.cpp
f32 DistanceToLineXZ(NUVEC *position, NUVEC *first, NUVEC *second) {
    u16 angle = -NuAtan2D(second->x - first->x, second->z - first->z);
    return NuFabs((position->x - first->x) * NuCosApprox(angle) + (position->z - first->z) * NuSinApprox(angle));
}

extern "C" f32 RatioBetweenEdgesXZ(NUVEC *point, NUVEC *edge_a0, NUVEC *edge_a1, NUVEC *edge_b0, NUVEC *edge_b1) {
    f32 distance_a = DistanceToLineXZ(point, edge_a0, edge_a1);
    f32 distance_b = DistanceToLineXZ(point, edge_b0, edge_b1);
    return distance_a / (distance_a + distance_b);
}

i32 LineIntersectXY(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *first, NUVEC *second) {
    f32 t_numerator = (d->x - c->x) * (a->y - c->y) - (d->y - c->y) * (a->x - c->x);
    f32 t_denominator = (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
    f32 u_numerator = (b->x - a->x) * (a->y - c->y) - (b->y - a->y) * (a->x - c->x);
    f32 u_denominator = (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
    f32 t;
    f32 u;

    if (t_numerator == 0.0f && t_denominator == 0.0f && u_numerator == 0.0f && u_denominator == 0.0f) {
        return 0;
    }
    if (t_denominator == 0.0f || u_denominator == 0.0f) {
        return 0;
    }
    t = t_numerator / t_denominator;
    u = u_numerator / u_denominator;
    if (first != NULL) {
        first->x = (b->x - a->x) * t + a->x;
        first->y = (b->y - a->y) * t + a->y;
    }
    if (second != NULL) {
        second->x = (d->x - c->x) * u + c->x;
        second->y = (d->y - c->y) * u + c->y;
    }
    return t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f;
}

i32 XZLinesIntersect(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, float *first, float *second) {
    i32 angle;
    NUVEC ac;
    NUVEC bc;
    NUVEC ca;
    NUVEC da;
    NUVEC direction;
    NuVecSub(&direction, b, a);
    angle = NuAtan2D(direction.x, direction.z);
    NuVecSub(&ca, c, a);
    NuVecRotateY(&ca, &ca, -angle);
    NuVecSub(&da, d, a);
    NuVecRotateY(&da, &da, -angle);
    if (NuFsign(ca.x) != NuFsign(da.x)) {
        NuVecSub(&direction, d, c);
        angle = NuAtan2D(direction.x, direction.z);
        NuVecSub(&ac, a, c);
        NuVecRotateY(&ac, &ac, -angle);
        NuVecSub(&bc, b, c);
        NuVecRotateY(&bc, &bc, -angle);
        if (NuFsign(ac.x) != NuFsign(bc.x)) {
            if (first != NULL) {
                *first = UtilitiesFabs(ac.x) / (UtilitiesFabs(ac.x) + UtilitiesFabs(bc.x));
            }
            if (second != NULL) {
                *second = UtilitiesFabs(ca.x) / (UtilitiesFabs(ca.x) + UtilitiesFabs(da.x));
            }
            return 1;
        }
    }
    return 0;
}

/* Original source name unknown. XZ distance from a point, given in the segment's
   rotated frame, to the segment from start to end; also returns the fraction
   along the segment. */
static f32 XZPointToSegment(NUVEC *point, f32 *fraction, NUVEC *start, NUVEC *end, f32 length) {
    if (point->z < 0.0f) {
        *fraction = 0.0f;
        return NuVecXZDist(start, point, NULL);
    }
    if (point->z > length) {
        *fraction = 1.0f;
        return NuVecXZDist(end, point, NULL);
    }
    *fraction = point->z / length;
    return UtilitiesFabs(point->x);
}

f32 XZLinesClosest(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, f32 *first, f32 *second) {
    i32 angle;
    f32 ab_length;
    f32 cd_length;
    f32 closest;
    f32 distance;
    f32 fraction;
    NUVEC direction;
    NUVEC ca;
    NUVEC da;
    NUVEC ac;
    NUVEC bc;
    closest = 1000000000.0f;
    NuVecSub(&direction, b, a);
    angle = NuAtan2D(direction.x, direction.z);
    NuVecSub(&ca, c, a);
    NuVecRotateY(&ca, &ca, -angle);
    NuVecSub(&da, d, a);
    NuVecRotateY(&da, &da, -angle);
    NuVecSub(&direction, d, c);
    angle = NuAtan2D(direction.x, direction.z);
    NuVecSub(&ac, a, c);
    NuVecRotateY(&ac, &ac, -angle);
    NuVecSub(&bc, b, c);
    NuVecRotateY(&bc, &bc, -angle);

    if (NuFsign(ca.x) != NuFsign(da.x) && NuFsign(ac.x) != NuFsign(bc.x)) {
        *first = UtilitiesFabs(ac.x) / (UtilitiesFabs(ac.x) + UtilitiesFabs(bc.x));
        *second = UtilitiesFabs(ca.x) / (UtilitiesFabs(ca.x) + UtilitiesFabs(da.x));
        return 0.0f;
    }

    ab_length = NuVecXZDist(b, a, NULL);
    cd_length = NuVecXZDist(d, c, NULL);

    distance = XZPointToSegment(&ca, &fraction, a, b, ab_length);
    if (distance < closest) {
        closest = distance;
        *first = fraction;
        *second = 0.0f;
    }
    distance = XZPointToSegment(&da, &fraction, a, b, ab_length);
    if (distance < closest) {
        closest = distance;
        *first = fraction;
        *second = 1.0f;
    }
    distance = XZPointToSegment(&ac, &fraction, c, d, cd_length);
    if (distance < closest) {
        closest = distance;
        *second = fraction;
        *first = 0.0f;
    }
    distance = XZPointToSegment(&bc, &fraction, c, d, cd_length);
    if (distance < closest) {
        closest = distance;
        *second = fraction;
        *first = 1.0f;
    }
    return closest;
}

i32 LineIntersectSphere(NUVEC *origin, NUVEC *direction, NUVEC *center, f32 radius_squared, f32 *distance_squared) {
    NUVEC delta;
    f32 projection;
    f32 point_squared;
    f32 projection_squared;
    f32 distance;
    delta.x = center->x - origin->x;
    delta.y = center->y - origin->y;
    delta.z = center->z - origin->z;
    projection = direction->x * delta.x + direction->y * delta.y + direction->z * delta.z;
    if (projection < 0.0f) {
        return 0;
    }
    point_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    projection_squared = projection * projection;
    distance = point_squared - projection_squared;
    if (distance <= radius_squared) {
        if (distance_squared != NULL) {
            *distance_squared = distance;
        }
        return 1;
    }
    return 0;
}

i32 LineIntersectCircle(NUVEC *origin, NUVEC *direction, NUVEC *center, f32 radius_squared) {
    NUVEC delta;
    f32 projection;
    f32 point_squared;
    f32 projection_squared;
    f32 distance;
    delta.x = center->x - origin->x;
    delta.z = center->z - origin->z;
    projection = direction->x * delta.x + direction->z * delta.z;
    if (projection < 0.0f) {
        return 0;
    }
    point_squared = delta.x * delta.x + delta.z * delta.z;
    projection_squared = projection * projection;
    distance = point_squared - projection_squared;
    if (distance <= radius_squared) {
        return 1;
    }
    return 0;
}

void MoveSplinePosition(SPLINEPOS *position, f32 distance) {
    i32 points;
    NUVEC offset;
    NUVEC *current;
    NUVEC *next;
    f32 fraction;

    if (position == NULL || position->spline == NULL || position->spline->length <= 1) {
        return;
    }
    if (position->looping) {
        points = position->spline->length + 1;
    } else {
        points = position->spline->length;
    }
    if (position->segment >= points - 1) {
        return;
    }

    if (distance >= 0.0f) {
        if (distance > 0.0f) {
            do {
                position->segment_distance += distance;
                if (!(position->segment_distance >= position->segment_length)) {
                    current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
                    next = (NUVEC *)((u8 *)(position->spline)->pts +
                                     ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
                    NuVecSub(&offset, next, current);
                    fraction = position->segment_length != 0.0f ? position->segment_distance / position->segment_length : 0.0f;
                    NuVecScale(&offset, &offset, fraction);
                    NuVecAdd(&position->position, current, &offset);
                    break;
                }
                distance = position->segment_distance - position->segment_length;
                position->segment++;
                if (position->segment >= points - 1) {
                    if (!position->looping) {
                        position->finished = 1;
                        position->position = *((NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size));
                        position->segment--;
                        position->along = 1.0f;
                        position->segment_distance = position->segment_length;
                        return;
                    }
                    position->segment = 0;
                }
                current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
                next = (NUVEC *)((u8 *)(position->spline)->pts +
                                 ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
                position->segment_distance = 0.0f;
                position->segment_length = NuVecDist(next, current, &offset);
                if (distance == 0.0f) {
                    position->position = *current;
                }
            } while (distance > 0.0f);
        }
    } else if (position->segment >= 0 && distance < 0.0f) {
        do {
            position->segment_distance += distance;
            if (!(position->segment_distance < 0.0f)) {
                current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
                next = (NUVEC *)((u8 *)(position->spline)->pts +
                                 ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
                NuVecSub(&offset, next, current);
                fraction = position->segment_length != 0.0f ? position->segment_distance / position->segment_length : 0.0f;
                NuVecScale(&offset, &offset, fraction);
                NuVecAdd(&position->position, current, &offset);
                break;
            }
            distance = position->segment_distance;
            position->segment--;
            if (position->segment < 0) {
                if (!position->looping) {
                    position->finished = 1;
                    position->position = *((NUVEC *)((u8 *)(position->spline)->pts + 0 * (position->spline)->pt_size));
                    position->segment++;
                    position->along = 0.0f;
                    position->segment_distance = 0.0f;
                    return;
                }
                position->segment = (i16)(points - 2);
            }
            current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
            next = (NUVEC *)((u8 *)(position->spline)->pts +
                             ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
            position->segment_length = NuVecDist(next, current, &offset);
            position->segment_distance = position->segment_length;
            if (distance == 0.0f) {
                position->position = *next;
            }
        } while (distance < 0.0f);
    }
    fraction = position->segment_distance / position->segment_length;
    position->along = (fraction + position->segment) / (points - 1);
}

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from lb1 gameapi/utilities_unk.cpp
static void NuMtxCopyInline(f32 *dst, f32 *src) {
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

void Unk_InlineUser_0059fff0(f32 *dst, f32 *src) {
    NuMtxCopyInline(dst, src);
}

// from saga legoapi/core/input/qrand.cpp
extern "C" i32 qrand(void) {
    qseed = qseed * 0x24cd + 1 & 0xffff;

    return qseed;
}

// Nearest control point of a spline to a position.
void Unk005a22f0(nuvec_s *origin, SPLINEPOS_s *result, nugspline_s *spline, i32 looping, i16 first_point, i16 last_point) {
    f32 nearest = 1e9f;
    i32 logical_count;
    i32 index;
    i32 stride;
    NUVEC *point;
    NUVEC *current;
    NUVEC *next;
    NUVEC offset;

    if (result == NULL) {
        return;
    }
    memset(result, 0, sizeof(*result));
    if (origin == NULL || spline == NULL || spline->length <= 1) {
        return;
    }
    result->spline = spline;
    result->looping = (u8)looping;
    logical_count = result->looping ? spline->length + 1 : spline->length;
    if (first_point >= 0) {
        index = first_point;
        if (index >= logical_count) {
            return;
        }
    } else {
        index = 0;
    }
    if (last_point < 0) {
        last_point = spline->length;
    } else if (last_point > spline->length) {
        last_point = spline->length;
    }
    point = (NUVEC *)((u8 *)spline->pts + index * spline->pt_size);
    do {
        f32 distance = NuVecDistSqr(origin, point, &offset);
        if (distance < nearest) {
            nearest = distance;
            result->segment = (i16)index;
        }
        point = (NUVEC *)((u8 *)point + result->spline->pt_size);
        index++;
    } while (index < last_point);

    spline = result->spline;
    stride = spline->pt_size;
    current = (NUVEC *)((u8 *)spline->pts + result->segment * stride);
    next = (NUVEC *)((u8 *)spline->pts + ((result->segment + 1) % spline->length) * stride);
    result->distance = 0.0f;
    result->segment_length = NuVecDist(next, current, &offset);
    result->position = *current;
    result->along = (NuFdiv(result->distance, result->segment_length) + result->segment) / (logical_count - 1);
}

extern "C" void EvaluateSplineXZIntersection(NUGSPLINE *first, i32 first_looping, SPLINEPOS *first_position, NUGSPLINE *second,
                                             i32 second_looping, SPLINEPOS *second_position) {
    f32 closest = 1000000000.0f;
    i32 first_count;
    i32 second_count;
    i32 i;
    i32 j;
    i32 first_segment;
    i32 second_segment;
    NUVEC *first_start;
    NUVEC *first_end;
    NUVEC *second_start;
    NUVEC *second_end;
    f32 distance;
    f32 first_fraction;
    f32 second_fraction;
    NUVEC direction;

    memset(first_position, 0, sizeof(*first_position));
    memset(second_position, 0, sizeof(*second_position));
    first_position->spline = first;
    first_position->looping = (i8)first_looping;
    second_position->spline = second;
    second_position->looping = (i8)second_looping;
    if (first == NULL || second == NULL || first->length == 0 || second->length == 0) {
        return;
    }
    first_count = first->length;
    if (first_looping) {
        first_count++;
    }
    second_count = second->length;
    if (second_looping) {
        second_count++;
    }
    for (i = 0; i < first_count - 1; ++i) {
        first_segment = i % first->length;
        first_start = &first->pts[first_segment];
        first_end = &first->pts[(i + 1) % first->length];
        /* Includes the wraparound segment of the second spline even
         * without looping, and only stops this inner scan at an intersection. */
        for (j = 0; j < second_count; ++j) {
            second_segment = j % second->length;
            second_start = &second->pts[second_segment];
            second_end = &second->pts[(j + 1) % second->length];
            distance = XZLinesClosest(first_start, first_end, second_start, second_end, &first_fraction, &second_fraction);
            if (distance < closest) {
                closest = distance;
                first_position->segment = (i16)first_segment;
                first_position->segment_distance = first_fraction;
                second_position->segment = (i16)second_segment;
                second_position->segment_distance = second_fraction;
                if (distance == 0.0f) {
                    break;
                }
            }
        }
    }
    first_start = &first->pts[first_position->segment];
    first_end = &first->pts[(first_position->segment + 1) % first->length];
    first_position->segment_length = NuVecDist(first_end, first_start, &direction);
    first_position->segment_distance *= first_position->segment_length;
    MoveSplinePosition(first_position, 0.00001f);
    second_start = &second->pts[second_position->segment];
    second_end = &second->pts[(second_position->segment + 1) % second->length];
    second_position->segment_length = NuVecDist(second_end, second_start, &direction);
    second_position->segment_distance *= second_position->segment_length;
    MoveSplinePosition(second_position, 0.00001f);
}

i32 OutSideSplineArea(NUVEC *position, NUGSPLINE *spline, NUVEC *edge_end, NUVEC *edge_start, i32 inside) {
    f32 best = 1000000000.0f;
    i32 closest_index;
    i32 count;
    i32 i;
    NUVEC closest;

    if (position == NULL || spline == NULL) {
        return 0;
    }
    {
        NUVEC ray_start;
        NUVEC ray_end;
        NUVEC end;
        f32 start_y;
        f32 end_y;
        i32 intersections;
        i32 odd;
        ray_end = *position;
        ray_start = *position;
        start_y = ray_start.y;
        ray_start.y = -ray_start.z;
        ray_start.z = start_y;
        ray_end.z = ray_end.y;
        ray_end.y = 100000.0f;
        end = spline->pts[0];
        end_y = end.y;
        end.y = -end.z;
        end.z = end_y;
        intersections = 0;
        for (i = 1; i < spline->length; ++i) {
            NUVEC start = end;
            f32 next_y;
            end = spline->pts[i];
            next_y = end.y;
            end.y = -end.z;
            end.z = next_y;
            intersections += LineIntersectXY(&ray_start, &ray_end, &start, &end, NULL, NULL);
        }
        odd = intersections & 1;
        if (inside == 0) {
            if (odd != 0) {
                return 0;
            }
        } else if (odd == 0) {
            return 0;
        }
    }
    closest_index = 0;
    closest = spline->pts[0];
    count = spline->length;
    for (i = 0; i < count - 1; ++i) {
        NUVEC point = spline->pts[i];
        NUVEC delta;
        f32 distance;
        delta.x = point.x - position->x;
        delta.z = point.z - position->z;
        distance = delta.x * delta.x + delta.z * delta.z;
        if (distance < best) {
            closest = point;
            closest_index = i;
            best = distance;
        }
    }
    {
        NUVEC next_point;
        NUVEC previous_point;
        NUVEC start_point;
        i32 previous;
        i32 next;
        NUVEC to_next;
        NUVEC to_previous;
        f32 next_distance;
        f32 previous_distance;
        if (closest_index == 0) {
            next = closest_index + 1;
            previous = count - 2;
        } else if (closest_index == count - 2) {
            next = 0;
            previous = count - 3;
        } else {
            next = closest_index + 1;
            previous = closest_index - 1;
        }
        next_point = spline->pts[next];
        previous_point = spline->pts[previous];
        to_next.x = next_point.x - position->x;
        to_next.z = next_point.z - position->z;
        to_previous.x = previous_point.x - position->x;
        to_previous.z = previous_point.z - position->z;
        next_distance = to_next.x * to_next.x + to_next.z * to_next.z;
        previous_distance = to_previous.x * to_previous.x + to_previous.z * to_previous.z;
        if (next_distance < previous_distance) {
            start_point = closest;
            closest = next_point;
        } else {
            start_point = previous_point;
        }
        if (edge_end != NULL) {
            *edge_end = closest;
        }
        if (edge_start != NULL) {
            *edge_start = start_point;
        }
    }
    return 1;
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

void VecRotateAxis(nuvec_s *vector, u16 angle, nuvec_s *axis) {
    f32 cosine;
    f32 sine;
    nuvec_s result;
    f64 complement;
    f64 tx;
    f64 ty;
    f64 tz;
    f64 xy;
    f64 xz;
    f64 yz;
    f64 sx;
    f64 sy;
    f64 sz;
    NuVecNorm(axis, axis);
    cosine = NuSinApprox(angle + 0x4000);
    sine = NuSinApprox(angle);
    f64 c = cosine;
    complement = 1.0 - c;
    tx = axis->x * complement;
    xy = axis->y * tx;
    sz = axis->z * sine;
    xz = axis->z * tx;
    sy = sine * axis->y;
    result.x = 0.0;
    result.x += (axis->x * tx + cosine) * vector->x;
    result.x += (xy - sz) * vector->y;
    result.x += (sy + xz) * vector->z;
    ty = axis->y * complement;
    yz = axis->z * ty;
    sx = axis->x * sine;
    result.y = 0.0;
    result.y += (xy + sz) * vector->x;
    result.y += (axis->y * ty + cosine) * vector->y;
    result.y += (yz - sx) * vector->z;
    tz = axis->z * complement;
    result.z = 0.0;
    result.z += (xz - sy) * vector->x;
    result.z += (sx + yz) * vector->y;
    result.z += (axis->z * tz + cosine) * vector->z;
    vector->x = result.x;
    vector->y = result.y;
    vector->z = result.z;
}

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size) {
    void *ptr = 0;
    if (buf != 0 && buf_end != 0 && buf->addr + size < buf_end->addr) {
        ptr = (void *)((buf->addr + 15) & ~15);
        buf->addr = ((buf->addr + 15) & ~15) + size;
        if (ptr != 0) {
            memset(ptr, 0, size);
        }
    }
    return ptr;
}

struct nuinstance_s;
struct nugobject_s;
struct nugspline_s;
struct NUDISPLAYSPECIAL;
struct nudisplaylist_s;
struct nuspecial_s_5a2d70;
struct nugscn_s_5a2d70;

struct nuhspecial_s_5a2d70 {
    nugscn_s_5a2d70 *scene;
    nuspecial_s_5a2d70 *special;
    NUDISPLAYSPECIAL *display_special;
};

struct nuinstanim_s_5a2d70 {
    numtx_s mtx;   // 0x00, matrix-first record
    float tfactor; // 0x40, saved to 0x54 by SaveSceneObjectAnimTFactors
    unsigned char pad0[0x4c - 0x44];
    float ltime;           // 0x4c
    unsigned char flags50; // 0x50, bit 0: playing
    unsigned char pad1[0x54 - 0x51];
    float saved_tfactor;  // 0x54
    float prev_eval_time; // 0x58 (EvalAnim2)
    u16 anim_ix;          // 0x5c, index into nugscn_s_5a2d70::instance_animation_data
};

// Legacy scene special, 0x50 bytes (saga NuSpecialLegacyLayout).
struct nuspecial_s_5a2d70 {
    unsigned char pad0[0x30];
    nuvec_s pos; // 0x30
    unsigned char pad1[0x40 - 0x3c];
    nuinstance_s *instance; // 0x40
    char *name;             // 0x44
    unsigned int flags;     // 0x48, 0x200 = collision
    void *app_data;         // 0x4c
};

struct nugscn_s_5a2d70 {
    unsigned char pad0[0x18];
    nugobject_s **objects;        // 0x18, indexed by nuinstance_s::object_index
    int instance_count;           // 0x1c
    nuinstance_s *instances;      // 0x20
    int numspecial;               // 0x24
    nuspecial_s_5a2d70 *specials; // 0x28
    unsigned char pad2[0x30 - 0x2c];
    int numsplines;       // 0x30
    nugspline_s *splines; // 0x34
    unsigned char pad3[0x4c - 0x38];
    nuinstanim_s_5a2d70 *instance_animations; // 0x4c, 0x60 bytes each (EvalAnim2)
    numtx_s *instance_animation_matrices;     // 0x50, parallel to 0x4c
    void **instance_animation_data;           // 0x54
    unsigned char pad4[0x110 - 0x58];
    struct nudisplaylist_s *display_list; // 0x110, non-zero once specials became display specials
};

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s_5a2d70 *special);

nuinstanim_s_5a2d70 *NuSpecialGetInstAnim(nuhspecial_s_5a2d70 *sp);

void NuAnimData2CalcMatrix(void *animation, i32 unused, f32 frame, numtx_s *matrix);

// from lb1 gameapi/utilities_unk.cpp
extern "C" void EvalAnim(nuhspecial_s_5a2d70 *special, float frame, numtx_s *matrix, i32 include_instance_translation) {
    if (special == NULL) {
        return;
    }
    if (matrix == NULL) {
        return;
    }
    nuinstanim_s_5a2d70 *instance_animation = NuSpecialGetInstAnim(special);
    if (instance_animation != NULL) {
        void *animation = special->scene->instance_animation_data[instance_animation->anim_ix];
        if (animation != NULL) {
            NuAnimData2CalcMatrix(animation, 0, frame, matrix);
            if (include_instance_translation != 0) {
                numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
                if (instance_matrix != NULL) {
                    matrix->m30 += instance_matrix->m30;
                    matrix->m31 += instance_matrix->m31;
                    matrix->m32 += instance_matrix->m32;
                }
            }
            return;
        }
    } else if (include_instance_translation != 0) {
        numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
        if (instance_matrix != NULL) {
            *matrix = *instance_matrix;
            return;
        }
    }
    NuMtxSetIdentity(matrix);
}

void EvalAnim2(nuhspecial_s *special, f32 frame) {
    NUINSTANIM *instance_animation;
    ANI3_HEADER *animation;
    NUGSCN *scene;
    NUMTX *instance_matrix;
    i32 animation_index;

    instance_animation = (NUINSTANIM *)NuSpecialGetInstAnim(special);
    if (instance_animation == NULL) {
        return;
    }
    scene = special->scene;
    animation = (ANI3_HEADER *)scene->instance_animation_data[instance_animation->animation_index];
    if (animation == NULL || instance_animation->prev_eval_time == frame) {
        return;
    }
    instance_matrix = NuSpecialGetInstanceMtx(special);
    NuAnimData2CalcMatrix(animation, 0, frame, &instance_animation->matrix);
    instance_animation->prev_eval_time = frame;
    animation_index = instance_animation - scene->instance_animations;
    scene->instance_animation_matrices[animation_index] = instance_animation->matrix;
    instance_animation->matrix.m30 += instance_matrix->m30;
    instance_animation->matrix.m31 += instance_matrix->m31;
    instance_animation->matrix.m32 += instance_matrix->m32;
    NuSpecialUpdate(special);
}

struct nuinstance_s;
struct nugobject_s;
struct nugspline_s;
struct NUDISPLAYSPECIAL;
struct nudisplaylist_s;
struct nuspecial_s_5a2ee0;
struct nugscn_s_5a2ee0;

struct nuhspecial_s_5a2ee0 {
    nugscn_s_5a2ee0 *scene;
    nuspecial_s_5a2ee0 *special;
    NUDISPLAYSPECIAL *display_special;
};

struct nuinstanim_s_5a2ee0 {
    numtx_s mtx;   // 0x00, matrix-first record
    float tfactor; // 0x40, saved to 0x54 by SaveSceneObjectAnimTFactors
    unsigned char pad0[0x4c - 0x44];
    float ltime;           // 0x4c
    unsigned char flags50; // 0x50, bit 0: playing
    unsigned char pad1[0x54 - 0x51];
    float saved_tfactor;  // 0x54
    float prev_eval_time; // 0x58 (EvalAnim2)
    u16 anim_ix;          // 0x5c, index into nugscn_s_5a2ee0::instance_animation_data
};

// Legacy scene special, 0x50 bytes (saga NuSpecialLegacyLayout).
struct nuspecial_s_5a2ee0 {
    unsigned char pad0[0x30];
    nuvec_s pos; // 0x30
    unsigned char pad1[0x40 - 0x3c];
    nuinstance_s *instance; // 0x40
    char *name;             // 0x44
    unsigned int flags;     // 0x48, 0x200 = collision
    void *app_data;         // 0x4c
};

struct nugscn_s_5a2ee0 {
    unsigned char pad0[0x18];
    nugobject_s **objects;        // 0x18, indexed by nuinstance_s::object_index
    int instance_count;           // 0x1c
    nuinstance_s *instances;      // 0x20
    int numspecial;               // 0x24
    nuspecial_s_5a2ee0 *specials; // 0x28
    unsigned char pad2[0x30 - 0x2c];
    int numsplines;       // 0x30
    nugspline_s *splines; // 0x34
    unsigned char pad3[0x4c - 0x38];
    nuinstanim_s_5a2ee0 *instance_animations; // 0x4c, 0x60 bytes each (EvalAnim2)
    numtx_s *instance_animation_matrices;     // 0x50, parallel to 0x4c
    void **instance_animation_data;           // 0x54
    unsigned char pad4[0x110 - 0x58];
    struct nudisplaylist_s *display_list; // 0x110, non-zero once specials became display specials
};

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s_5a2ee0 *special);

nuinstanim_s_5a2ee0 *NuSpecialGetInstAnim(nuhspecial_s_5a2ee0 *sp);

int NuSpecialExistsFn(nuhspecial_s_5a2ee0 *sp);

// from lb1 gameapi/utilities_unk.cpp
void SetAnimFrame(nuhspecial_s_5a2ee0 *special, f32 frame) {
    numtx_s matrix;
    nuinstanim_s_5a2ee0 *instance_animation;
    f32 **animation;
    numtx_s *instance_matrix;
    f32 end_frame;
    if (NuSpecialExistsFn(special) == 0) {
        return;
    }
    NuMtxSetIdentity(&matrix);
    instance_animation = NuSpecialGetInstAnim(special);
    if (instance_animation == NULL) {
        return;
    }
    if (special->scene->instance_animation_data[instance_animation->anim_ix] == NULL) {
        return;
    }
    animation = (f32 **)&special->scene->instance_animation_data[instance_animation->anim_ix];

    end_frame = **animation;
    if ((f64)frame == 1000000000.0) {
        frame = end_frame;
    }
    if (!(frame >= 1.0f && frame <= end_frame)) {
        return;
    }
    if (*animation != NULL) {
        NuAnimData2CalcMatrix(*animation, 0, frame, &matrix);
    }
    instance_animation->mtx = matrix;
    instance_matrix = NuSpecialGetInstanceMtx(special);
    instance_animation->mtx.m30 = instance_matrix->m30;
    instance_animation->mtx.m31 = instance_matrix->m31;
    instance_animation->mtx.m32 = instance_matrix->m32;
    instance_animation->ltime = frame;
}

extern "C" f32 NuSpecialGetAnimPos(nuhspecial_s *special) {
    f32 end_frame;
    f32 position = 0.0f;
    NUINSTANIM *animation = (NUINSTANIM *)NuSpecialGetInstAnim(special);
    if (animation != NULL && special->scene->instance_animation_data[animation->animation_index] != NULL) {
        end_frame = NuSpecialGetAnimEndFrame(special);
        position = (animation->ltime - 1.0f) / (end_frame - 1.0f);
        if (position < 0.0f) {
            position = 0.0f;
        } else if (position > 1.0f) {
            position = 1.0f;
        }
    }
    return position;
}

void SaveSceneObjectAnimTFactors(NUGSCN *scene) {
    NUINSTANCE *instance;
    i32 count;

    if (scene == NULL || scene->display_list != NULL) {
        return;
    }
    count = scene->num_instances;
    instance = scene->instances + count;
    if (count == 0) {
        return;
    }
    do {
        NUINSTANIM *animation;
        --instance;
        --count;
        animation = instance->animation;
        if (animation != NULL) {
            animation->fparam1 = animation->tfactor;
        }
    } while (count != 0);
}

extern "C" void DrawRectRGBA(f32 x, f32 y, f32 width, f32 height, i32 colour, NUMTL *material, i32 alignment, f32 scale) {
    i32 rect_width;
    i32 rect_height;
    width *= scale;
    height *= scale;
    rect_width = width * 10240.0 * 0.5;
    rect_height = height * 3584.0 * 0.5;
    if ((alignment & 5) == 4) {
        y += height;
    } else if ((alignment & 5) == 0) {
        y += height * 0.5;
    }
    alignment &= TEXT_ALIGN_LEFT | TEXT_ALIGN_RIGHT;
    if (alignment == TEXT_ALIGN_RIGHT) {
        x -= width;
    } else if (alignment == 0) {
        x -= width * 0.5;
    }
    NuRndrRect2di(((x + 1.0) * 0.5 * 10240.0), ((2.0 - (y + 1.0)) * 0.5 * 3584.0), rect_width, rect_height, colour, material);
}

char **TexAnimScriptTable = 0;

void InitTexAnimScripts(char **table) {
    char path[0x40];
    char **entry;
    TexAnimScriptTable = table;
    if (table == NULL) {
        return;
    }
    for (entry = table; *entry != NULL; ++entry) {
        permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
        NuStrCpy(path, "stuff\\ats\\");
        NuStrCat(path, *entry);
        NuStrCat(path, ".ats");
        if (NuTexAnimProgReadScript(path, &permbuffer_ptr, permbuffer_end, (i32)DEFAULTFPS) == NULL) {
            NuTexAnimScriptMissing(path);
        }
    }
    permbuffer_ptr.addr = (permbuffer_ptr.addr + 15) & ~15u;
}

u32 texanimbits = 0;

void SetTexAnimSignals() {
    NuTexAnimSetSignals(texanimbits);
}

// from lb1 gameapi/utilities_unk.cpp
i32 Draw3DObject(WORLDINFO_s *world, i32 object_index, nuvec_s *position, u16 x_rotation, u16 y_rotation, u16 z_rotation, f32 scale_x,
                 f32 scale_y, f32 scale_z, i32 rotate_order) {
    if (object_index == -1) {
        return 1;
    }
    if (world == NULL) {
        world = WorldInfo_CurrentlyActive();
        if (world == NULL) {
            return 1;
        }
    }
    if (world->level_objects[object_index].active != 0 && (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
        nuvec_s scale = {scale_x, scale_y, scale_z};
        numtx_s matrix;
        NuMtxSetScale(&matrix, &scale);
        RotateGameMatrix(&matrix, rotate_order, x_rotation, y_rotation, z_rotation);
        NuMtxTranslate(&matrix, position);
        return NuSpecialDrawAt(&world->level_objects[object_index].special, &matrix);
    }
    return 0;
}

// from lb1 gameapi/utilities_unk.cpp
i32 Draw3DObjectMtx(WORLDINFO_s *world, i32 object_index, numtx_s *mtx) {
    numtx_s aligned;
    if (object_index == -1) {
        return 1;
    }
    if (world == NULL) {
        world = WorldInfo_CurrentlyActive();
        if (world == NULL) {
            return 1;
        }
    }
    if (world->level_objects[object_index].active != 0) {
        if ((u32)mtx & 0xf) {
            aligned = *mtx;
            mtx = &aligned;
        }
        return NuSpecialDrawAt(&world->level_objects[object_index].special, mtx);
    }
    return 0;
}

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha) {
    if (alpha > 0.0f && special != NULL && NuSpecialExistsFn(special) != 0 && (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
        NUVEC scale = {scale_x, scale_y, scale_z};
        NUMTX matrix;
        NuMtxSetScale(&matrix, &scale);
        RotateGameMatrix(&matrix, rotate_order, rotate_x, rotate_y, rotate_z);
        matrix.translation.x = x * PANEL3DMULX;
        matrix.translation.y = y * PANEL3DMULY;
        matrix.translation.z = z;
        NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
        NuSpecialDrawAtAlpha(special, &matrix, alpha);
    }
    return 0;
}

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order) {
    if (special != NULL && NuSpecialExistsFn(special) != 0 && (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
        NUVEC scale = {scale_x, scale_y, scale_z};
        NUMTX matrix;
        NuMtxSetScale(&matrix, &scale);
        RotateGameMatrix(&matrix, rotate_order, rotate_x, rotate_y, rotate_z);
        matrix.translation.x = x * PANEL3DMULX;
        matrix.translation.y = y * PANEL3DMULY;
        matrix.translation.z = z;
        NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
        NuSpecialDrawAt(special, &matrix);
    }
    return 0;
}

i32 DrawPanel3DObjectMtx(nuhspecial_s *special, numtx_s *matrix, float alpha) {
    if (alpha <= 0.0f) {
        return 0;
    }
    numtx_s aligned;
    if ((u32)matrix & 0xf) {
        aligned = *matrix;
        matrix = &aligned;
    }
    if (special != NULL && NuSpecialExistsFn(special) != 0) {
        NuMtxMulVU0(matrix, matrix, NuCameraGetMtx());
        NuSpecialDrawAtAlpha(special, matrix, alpha);
    }
    return 0;
}

i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix) {
    numtx_s aligned;
    if ((u32)matrix & 0xf) {
        aligned = *matrix;
        matrix = &aligned;
    }
    if (special == NULL || NuSpecialExistsFn(special) == 0) {
        return 0;
    }
    NuMtxMulVU0(matrix, matrix, NuCameraGetMtx());
    return NuSpecialDrawAt(special, matrix);
}

struct DcoModel {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

extern i32 dco_locatorposonly;
extern i32 dco_normalize;

struct DcoCutScene {
    u8 pad0[4];
    i16 blaster_object_0; // 0x4
    i16 blaster_object_1; // 0x6
    i16 object_id;
    i16 s0a;
};

extern DcoCutScene *CutSceneSys;
extern i32 DisguiseAdjustFn;

struct DcoObjTab {
    u8 pad0;
    u8 use_alpha;
    u8 pad2[6];
};

extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// from lb1 gameapi/utilities_unk.cpp
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj, i32 object_id, nuhspecial_s *special, i32 locator, i32 second_locator,
                           numtx_s *joints, i32 reflect, u32 layers, numtx_s *rotation, nuvec_s *translation, f32 alpha, f32 scale,
                           i32 extra, numtx_s *out) {
    GameObject_s *object = gobj;
    f32 plane;
    i32 axis;
    i32 use_alpha;

    DcoModel *model;
    i32 position_only;
    numtx_s local;
    nuvec_s adjustment = v000;
    numtx_s reflected;
    nuvec_s offset = v000;
    numtx_s *mp = out;
    if (mp == NULL) {
        mp = &local;
    }

    position_only = dco_locatorposonly;
    i32 prerotatez = (u16)dco_prerotatez;
    dco_locatorposonly = 0;
    dco_prerotatez = 0;
    if (object != NULL) {
        model = (DcoModel *)object->p50;
        plane = object->f1548;
        axis = (*((u8 *)(object) + 0x151f));
    } else {
        if (-1 == dco_id || dco_gcdata == NULL || (model = (DcoModel *)dco_cmodel) == NULL) {
            return;
        }
        plane = dco_reflectcoord;
        axis = dco_reflectaxis;
    }
    dco_id = -1;
    dco_reflectcoord = 2000000.0f;
    dco_gcdata = NULL;
    dco_cmodel = NULL;
    dco_reflectaxis = 0;
    if (NULL == world) {
        world = WorldInfo_CurrentlyActive();
    }
    if (object_id != -1) {
        if (!world->level_objects[object_id].active) {
            return;
        }
    } else if (!special || !NuSpecialExistsFn(special)) {
        return;
    }
    if (locator == -1 || NULL == model->points_of_interest[locator]) {
        return;
    }
    if (position_only) {
        NuMtxSetTranslation(mp, (nuvec_s *)&joints[locator].m30);
    } else {
        *mp = joints[locator];
    }
    if (-1 != second_locator && NULL != model->points_of_interest[second_locator]) {
        nuvec_s position = *(nuvec_s *)&mp->m30;
        if (!position_only) {
            numtx_s first = *mp;
            numtx_s second;
            first.m30 = first.m31 = first.m32 = 0.0f;
            second = joints[second_locator];
            second.m30 = second.m31 = second.m32 = 0.0f;
            QuatInterpolateRotationMatrix(mp, &first, &second, 0.5f);
        }
        mp->m30 = 0.5 * (f64)(position.x + joints[second_locator].m30);
        mp->m31 = (f64)(joints[second_locator].m31 + position.y) * 0.5;
        mp->m32 = (f64)(joints[second_locator].m32 + position.z) * 0.5;
    }
    if (0 != (u16)prerotatez) {
        NuMtxPreRotateZ(mp, (u16)prerotatez);
    }
    if (object_id != -1 && object_id == CutSceneSys->object_id && DisguiseAdjustFn != 0) {
        if (adjustment.x != 1.0f || adjustment.y != 1.0f || adjustment.z != 1.0) {
            NuMtxPreScale(mp, &adjustment);
        }
        if (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f) {
            NuMtxPreTranslate(mp, &offset);
        }
    }
    if (translation != NULL && 0 != extra) {
        NuMtxPreTranslate(mp, translation);
    }
    if (rotation != NULL) {
        nuvec_s position = *(nuvec_s *)&mp->m30;
        NuMtxMulR(mp, rotation, mp);
        *(nuvec_s *)&mp->m30 = position;
    }
    if (translation != NULL) {
        if (extra == 0) {
            NuMtxTranslate(mp, translation);
        }
    }
    use_alpha = 0;
    if (object_id != -1) {
        special = &world->level_objects[object_id].special;
        if (NULL != (DcoObjTab *)ObjTabList) {
            use_alpha = ((DcoObjTab *)ObjTabList)[object_id].use_alpha;
        }
    }
    if (scale != 1.0f) {
        NuMtxPreScaleU(mp, scale);
    }
    if (use_alpha) {
        NuSpecialDrawAtAlpha(special, mp, alpha);
    } else {
        NuSpecialDrawAt(special, mp);
    }
    if (reflect && MatrixReflection(mp, axis, plane, world->current_level->reflection_y, &reflected)) {
        NuRndrStartReflectionRender(0);
        if (use_alpha) {
            NuSpecialDrawAtAlpha(special, &reflected, alpha);
        } else {
            NuSpecialDrawAt(special, &reflected);
        }
        NuRndrEndReflectionRender();
    }
}

struct DcoObject {
    u8 gap0[0x50 - 0x0];
    DcoModel *model;
    u8 gap54[0x14ac - 0x54];
    f32 reflection_height;
    u8 pad14b0[0x151f - 0x14b0];
    u8 reflection_enabled;
};

extern i32 dco_locatorposonly;
extern i32 dco_normalize;

extern DcoCutScene *CutSceneSys;
extern i32 DisguiseAdjustFn;

struct DcoLevel {
    u8 pad0[0xd0];
    f32 reflection_y; // 0xd0
};

extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

void CreateUsefulMaterials(void) {
    SolidMtl = NuMtlCreate(1);
    SolidMtl->attribs.word &= 0xffff3fffu;
    SolidMtl->attribs.word &= 0xfffffff0u;
    SolidMtl->attribs.word |= 0x40000u;
    NuMtlUpdate(SolidMtl);
    ZipUpLineMaterial = NuMtlCreate3D(1);
    ZipUpLineMaterial->attribs.word &= 0xffff3fffu;
    ZipUpLineMaterial->attribs.word &= 0xfffffff0u;
    ZipUpLineMaterial->attribs.word |= 0x40000u;
    NuMtlUpdate(ZipUpLineMaterial);
}

void IncreaseScore(u32 *total, u64 amount, i32 apply_multiplier) {
    u64 score;
    if (apply_multiplier != 0 && BonusArea == 0) {
        if (Cheats_CheckFlags(CHEAT_SCORE_X2) != 0) {
            amount *= 2;
        }
        if (Cheats_CheckFlags(CHEAT_SCORE_X4) != 0) {
            amount *= 4;
        }
        if (Cheats_CheckFlags(CHEAT_SCORE_X6) != 0) {
            amount *= 6;
        }
        if (Cheats_CheckFlags(CHEAT_SCORE_X8) != 0) {
            amount *= 8;
        }
        if (Cheats_CheckFlags(CHEAT_SCORE_X10) != 0) {
            amount *= 10;
        }
    }
    score = *total;
    score += amount;
    if (score > 4000000000ULL) {
        score = 4000000000ULL;
    }
    *total = (u32)score;
}

struct TERRSURFACE_s {
    f32 f0;
    u32 flags; // 0x04
    u32 pad8[5];
};

extern TERRSURFACE_s TerSurface[32];

extern "C" i32 ShadowInfo(void);

extern "C" f32 NewShadowEx(nuvec_s *position, f32 unk, f32 height_above, f32 height_below, i32 terrain_mask);

extern f32 g_unklb1x009ca98c;

extern "C" void NewTerrPlatformsOff(void);

struct nuinstanim_s;
struct nuinstance_s;
struct nugobject_s;
struct nugspline_s;
struct NUDISPLAYSPECIAL;
struct nudisplaylist_s;
struct nuspecial_s;
struct nugscn_s;

struct nuhspecial_s_5a3cf0 {
    nugscn_s *scene;
    nuspecial_s *special;
    NUDISPLAYSPECIAL *display_special;
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s_5a3cf0 *dest, char *name, i32 flags);

// Legacy scene special, 0x50 bytes (saga NuSpecialLegacyLayout).
struct nuspecial_s {
    unsigned char pad0[0x30];
    nuvec_s pos; // 0x30
    unsigned char pad1[0x40 - 0x3c];
    nuinstance_s *instance; // 0x40
    char *name;             // 0x44
    unsigned int flags;     // 0x48, 0x200 = collision
    void *app_data;         // 0x4c
};

struct nugscn_s {
    unsigned char pad0[0x18];
    nugobject_s **objects;   // 0x18, indexed by nuinstance_s::object_index
    int instance_count;      // 0x1c
    nuinstance_s *instances; // 0x20
    int numspecial;          // 0x24
    nuspecial_s *specials;   // 0x28
    unsigned char pad2[0x30 - 0x2c];
    int numsplines;       // 0x30
    nugspline_s *splines; // 0x34
    unsigned char pad3[0x4c - 0x38];
    nuinstanim_s *instance_animations;    // 0x4c, 0x60 bytes each (EvalAnim2)
    numtx_s *instance_animation_matrices; // 0x50, parallel to 0x4c
    void **instance_animation_data;       // 0x54
    unsigned char pad4[0x110 - 0x58];
    struct nudisplaylist_s *display_list; // 0x110, non-zero once specials became display specials
};

typedef struct FLOORTARGETOBJ_s {
    nuhspecial_s_5a3cf0 special; // 0x00
    f32 period;                  // 0x0c
    u16 angle;                   // 0x10
    u16 pad12;
} FLOORTARGETOBJ;

typedef struct FLOORTARGET_s {
    FLOORTARGETOBJ obj[2]; // 0x00
    f32 cycle;             // 0x28
    f32 timer;             // 0x2c
} FLOORTARGET;

FLOORTARGET FloorTarget = {{{0}}, 0.5f};

extern "C" nugscn_s *things_scene;

// from lb1 gameapi/utilities_unk.cpp
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2, f32 cycle) {
    if (name != NULL) {
        NuSpecialFind(things_scene, &FloorTarget.obj[0].special, name, 1);
        FloorTarget.obj[0].period = period;
        FloorTarget.obj[0].angle = qrand();
    } else {
        memset(&FloorTarget.obj[0], 0, sizeof(FLOORTARGETOBJ));
    }
    if (name2 != NULL) {
        NuSpecialFind(things_scene, &FloorTarget.obj[1].special, name2, 1);
        FloorTarget.obj[1].period = period2;
        FloorTarget.obj[1].angle = qrand();
    } else {
        memset(&FloorTarget.obj[1], 0, sizeof(FLOORTARGETOBJ));
    }
    if (cycle > 0.0f) {
        FloorTarget.cycle = cycle;
    }
    FloorTarget.timer = 0.0f;
}

// from lb1 gameapi/utilities_unk.cpp
void FloorTarget_Update(void) {
    for (i32 i = 0; i < 2; i++) {
        if (FloorTarget.obj[i].period != 0.0f) {
            FloorTarget.obj[i].angle += (1.0f / FloorTarget.obj[i].period) * 65536.0f * FRAMETIME;
        }
    }
    FloorTarget.timer += FRAMETIME;
    if (FRAMETIME > 0.0f) {
        while (FloorTarget.timer > FloorTarget.cycle) {
            FloorTarget.timer -= FloorTarget.cycle;
        }
    }
}

// from lb1 gameapi/utilities_unk.cpp
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1) {
    if (position->y == 2000000.0f || scale <= 0.0f) {
        return;
    }
    i32 objects[2];
    numtx_s matrix;
    objects[0] = object0;
    objects[1] = object1;
    f32 pulse = NuSinApprox((i32)(FloorTarget.timer / FloorTarget.cycle * 65536.0f)) * 0.2f + 0.8f;
    pulse *= alpha;
    for (i32 i = 0; i < 2; i++) {
        nuhspecial_s *special;
        if (objects[i] != -1) {
            if (world->level_objects[objects[i]].active == 0) {
                continue;
            }
            special = &world->level_objects[objects[i]].special;
        } else {
            special = (nuhspecial_s *)&FloorTarget.obj[i].special;
            if (NuSpecialExistsFn(special) == 0) {
                continue;
            }
        }
        NuMtxSetRotationY(&matrix, FloorTarget.obj[i].angle);
        if (z_rotation != 0) {
            NuMtxRotateZ(&matrix, z_rotation);
        }
        if (x_rotation != 0) {
            NuMtxRotateX(&matrix, x_rotation);
        }
        if (scale != 1.0f) {
            NuMtxPreScaleU(&matrix, scale);
        }
        NuMtxTranslate(&matrix, position);
        NuSpecialDrawAtAlpha(special, &matrix, pulse);
    }
}

f32 FindReflectionNoPlatforms(nuvec_s *position) {
    NewTerrPlatformsOff();
    f32 height = NewShadowEx(position, 0.0f, g_unklb1x009ca98c, g_unklb1x009ca98c, -1);
    if (height != 2000000.0f) {
        u32 surface = ShadowInfo();
        if (surface <= 31 && (TerSurface[surface].flags & 2) != 0) {
            return height;
        }
    }
    return 2000000.0f;
}

void InitSplinePosition(SPLINEPOS *position, NUGSPLINE *spline, f32 distance, i32 looping) {
    NUVEC offset;
    NUVEC *first;
    NUVEC *second;

    if (position == NULL) {
        return;
    }
    memset(position, 0, sizeof(*position));
    if (spline == NULL || spline->length <= 1) {
        return;
    }
    position->spline = spline;
    position->looping = (i8)looping;
    first = (NUVEC *)((u8 *)(spline)->pts + 0 * (spline)->pt_size);
    second = (NUVEC *)((u8 *)(spline)->pts + 1 * (spline)->pt_size);
    position->segment_length = NuVecDist(second, first, &offset);
    if (distance > 0.0f) {
        MoveSplinePosition(position, distance);
    } else {
        position->position = *first;
        position->along = 0.0f;
    }
}

void Unk_005a4130(void) {
}

void Unk_005a4140(void) {
}

static __inline f32 UtilitiesFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}
