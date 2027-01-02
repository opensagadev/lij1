// legoapi/snake.cpp: ported from saga-pc.
#include <new>
#include "legoapi/actions/character/snake.h"
#include "legoapi/characters/motion.h"
#include "legoapi/misc/utilities.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk009388b4 = 1.0f;
static nuhspecial_s snake_hspecials[3] = {0};
SNAKE_BODY snakebodies[4] = {0};

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static void SnakeMtxSetRotationXY(NUMTX *matrix, NUANG x, NUANG y) {
    NUANGVEC angles;
    angles.x = x;
    angles.y = y;
    NuMtxSetRotationXYVU0(matrix, &angles);
}

static f32 SnakeFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

/* Unit-local copy of the NuASin polynomial (the snake unit carries its own instance). */
extern "C" i32 SnakeASin(f32 sin) {
    f32 abs;
    f32 sqrt;
    f32 magnitude;
    f32 range_sign;
    f32 value_sign;
    f32 octant;

    abs = SnakeFabs(sin);
    sqrt = NuFsqrt(1.0f - sin * sin);

    magnitude = MIN(sqrt, abs);

    range_sign = MAX(MIN((abs - 0.70710677f) * 3.40282e+38f, 1.0f), -1.0f);

    value_sign = MIN(sin * 3.40282e+38f, 1.0f);
    value_sign = MAX(value_sign, -1.0f);

    octant = range_sign * value_sign + value_sign;

    return (NEG_3_OVER_40 * POW2(range_sign * value_sign * magnitude) * POW3(range_sign * value_sign * magnitude) +
            (octant * PI_OVER_4 + (-1.0f * (range_sign * value_sign * magnitude)) +
             NEG_1_OVER_6 * (range_sign * value_sign * magnitude) * POW2(range_sign * value_sign * magnitude)) +
            NEG_5_OVER_112 * POW3(range_sign * value_sign * magnitude) * POW4(range_sign * value_sign * magnitude) +
            NEG_35_OVER_1152 * POW4(range_sign * value_sign * magnitude) * POW5(range_sign * value_sign * magnitude)) *
           MAX_SHORT_OVER_PI;
}

f32 SnakeSegmentSpacing = 0.15f;
f32 SnakeHeadHeight = 0.15f;
f32 SnakeYawSeekRate = 5.0f;
f32 SnakeSegmentHeight = 0.02f;
static f32 SnakeBodyDefaultScale = 1.0f;

SNAKE_BODY *CreateSnakeBody(GAMEOBJECT *object, i32 segment_count) {
    SNAKE_BODY *body;
    i32 slot;
    i32 index;

    for (slot = 0; slot < 4; slot++) {
        body = &snakebodies[slot];
        if ((body->flags & 1) == 0) {
            object->snake_body = body;
            body->scale = SnakeBodyDefaultScale;
            body->flags |= 1;
            body->segment_count = (u16)segment_count;
            for (index = 0; index < body->segment_count; index++) {
                body->segments[index].yaw = object->movement_angle;
                body->segments[index].pitch = 0;
                body->segments[index].ground_height = 1000000000.0f;
            }
            return body;
        }
    }
    return NULL;
}

void UpdateSnakeBody(GAMEOBJECT *object) {
    NUVEC position;
    NUVEC offset;
    i32 index;
    f32 ground;
    f32 shadow;
    f32 length;
    if (object == NULL || object->snake_body == NULL) {
        return;
    }
    object->collision_scale = object->snake_body->scale;
    position = object->lower_position;
    position.y += object->snake_body->scale * SnakeHeadHeight;
    for (index = 0; index < object->snake_body->segment_count; ++index) {
        object->snake_body->segments[index].position = position;
        object->snake_body->segments[index].yaw =
            SeekRot((u16)object->snake_body->segments[index].yaw,
                    index != 0 ? object->snake_body->segments[index - 1].yaw : object->movement_angle, SnakeYawSeekRate);
        object->snake_body->segments[index].pitch = 0;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -(object->snake_body->scale * SnakeSegmentSpacing);
        NuVecRotateY(&offset, &offset, object->snake_body->segments[index].yaw);
        NuVecAdd(&position, &object->snake_body->segments[index].position, &offset);
        shadow = GameShadow(NULL, &position, 5.0f, 0x1f);
        ground = shadow == 2000000.0f ? object->snake_body->segments[index].position.y : shadow;
        if (object->snake_body->segments[index].ground_height == 1000000000.0f) {
            object->snake_body->segments[index].ground_height = ground;
        } else {
            object->snake_body->segments[index].ground_height = SeekValF(object->snake_body->segments[index].ground_height, ground, 10.0f);
        }
        if (object->snake_body->segments[index].ground_height != 2000000.0f) {
            position.y = object->snake_body->segments[index].ground_height;
            length = NuVecDist(&position, &object->snake_body->segments[index].position, &offset);
            NuVecScale(&offset, &offset, object->snake_body->scale * SnakeSegmentSpacing / length);
            NuVecAdd(&position, &object->snake_body->segments[index].position, &offset);
            object->snake_body->segments[index].pitch = (i16)SnakeASin(-offset.y / (object->snake_body->scale * SnakeSegmentSpacing));
        }
    }
}

void DestroySnakeBody(GAMEOBJECT *object) {
    if (object != NULL && object->snake_body != NULL) {
        memset(object->snake_body, 0, sizeof(*object->snake_body));
        object->snake_body = NULL;
    }
}

void DrawSnakeBody(GAMEOBJECT *object) {
    i32 segment_index;
    i32 special_index;
    NUVEC scale;
    NUMTX matrix;
    if (object == NULL || object->snake_body == NULL) {
        return;
    }
    for (segment_index = 0; segment_index < object->snake_body->segment_count; ++segment_index) {
        object->collision_scale = object->snake_body->scale;
        SnakeMtxSetRotationXY(&matrix, object->snake_body->segments[segment_index].pitch,
                              NuAngAdd(object->snake_body->segments[segment_index].yaw, 0x8000));
        if (object->snake_body->scale != 1.0f) {
            scale.z = object->snake_body->scale;
            scale.y = scale.z;
            scale.x = scale.y;
            NuMtxPreScale(&matrix, &scale);
        }
        matrix.m30 = object->snake_body->segments[segment_index].position.x + matrix.m30;
        matrix.m31 = object->snake_body->scale * SnakeSegmentHeight + object->snake_body->segments[segment_index].position.y + matrix.m31;
        matrix.m32 = object->snake_body->segments[segment_index].position.z + matrix.m32;
        special_index = segment_index == object->snake_body->segment_count - 1 ? 2 : segment_index % 2;
        if (NuSpecialExistsFn(&snake_hspecials[special_index])) {
            NuSpecialDrawAt(&snake_hspecials[special_index], &matrix);
        }
    }
}

struct SnakeObject_s;
struct SnakeBody_s;

struct SnakeObject_s {
    u8 pad0[0x19c - 0x0];
    NUVEC lower_position; // 0x19c
    u8 pad1a8[0x246 - 0x1a8];
    u16 movement_angle; // 0x246
    u8 pad248[0x530 - 0x248];
    u8 lighting_packet[0x152c - 0x530]; // 0x530
    f32 collision_scale;                // 0x152c
    u8 pad1530[0x1550 - 0x1530];
    SnakeBody_s *snake_body; // 0x1550
};
struct GameObject_s;
struct AddPartLightData;

struct AddPartParams {
    NUMTX *matrix;                   // 0x00
    NUVEC *position;                 // 0x04
    NUVEC *velocity;                 // 0x08
    struct GameObject_s *owner;      // 0x0c
    struct GameObject_s *recipient;  // 0x10
    f32 start_radius;                // 0x14
    f32 end_radius;                  // 0x18
    f32 gravity;                     // 0x1c
    f32 bounce;                      // 0x20
    nuhspecial_s *special;           // 0x24
    i32 part_id;                     // 0x28
    u32 flags;                       // 0x2c
    PART_ACTION callback_30;         // 0x30
    PART_MOVE move_fn;               // 0x34
    PART_ACTION deflect_fn;          // 0x38
    PART_ACTION impact_fn;           // 0x3c
    PART_ACTION collision_fn;        // 0x40
    PART_KILL kill_fn;               // 0x44
    PART_ACTION unknown_fn_48;       // 0x48
    PART_ACTION update_fn;           // 0x4c
    PART_ACTION stop_fn;             // 0x50
    PART_ACTION destroy_fn;          // 0x54
    PART_DRAW draw_fn;               // 0x58
    i32 effect_id_5c;                // 0x5c
    i32 *debris_handle;              // 0x60
    i32 trail_effect_a;              // 0x64
    i32 trail_effect_b;              // 0x68
    f32 trail_rate_a;                // 0x6c
    f32 trail_rate_b;                // 0x70
    i32 impact_effect;               // 0x74
    i32 impact_part;                 // 0x78
    i32 kill_effect;                 // 0x7c
    f32 effect_scale;                // 0x80
    i32 word_84;                     // 0x84
    i32 word_88;                     // 0x88
    f32 float_8c;                    // 0x8c
    i32 *lighting_handle;            // 0x90
    i32 lighting_id;                 // 0x94
    f32 lifetime;                    // 0x98
    f32 time_step;                   // 0x9c
    u32 hostility_group;             // 0xa0
    AddPartLightData *lighting_data; // 0xa4
    f32 lighting_scale_x;            // 0xa8
    f32 lighting_scale_y;            // 0xac
    f32 lighting_scale_z;            // 0xb0
    f32 fade_time;                   // 0xb4
    u32 rotation_parameters[6];      // 0xb8
    f32 model_scale;                 // 0xd0
    u8 flicker_flags;                // 0xd4
};

struct SnakeSegment_s {
    NUVEC position;    // 0x00
    f32 ground_height; // 0x0c
    i32 yaw;           // 0x10
    i32 pitch;         // 0x14
};

struct SnakeBody_s {
    SnakeSegment_s segments[11]; // 0x00
    f32 scale;                   // 0x108
    u16 segment_count;           // 0x10c
    u16 flags;                   // 0x10e
};

// from lb1 gameapi/unk_00641980.cpp
static void Unk_00641960(NUMTX *m, i32 x, i32 y) {
    i32 angles[3];
    angles[0] = x;
    angles[1] = y;
    NuMtxSetRotationXYVU0(m, (struct NUANGVEC *)angles);
}

void SetKillPartMom(NUVEC *momentum);
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
struct PART_s;
void PartStop_Flickerer(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
PART_s *AddPart(AddPartParams *params);

// from lb1 gameapi/unk_00641980.cpp
extern "C" void BlowUpSnakeBody(struct gameobject_s *object_) {
    struct SnakeObject_s *object = (struct SnakeObject_s *)object_;
    i32 index;
    NUMTX matrix;
    NUVEC scale;
    NUVEC momentum;
    AddPartParams params;
    if (object == NULL || object->snake_body == NULL) {
        return;
    }
    for (index = 0; index < object->snake_body->segment_count; ++index) {
        Unk_00641960(&matrix, object->snake_body->segments[index].pitch, NuAngAdd(object->snake_body->segments[index].yaw, 0x8000));
        if (object->snake_body->scale != 1.0f) {
            scale.x = scale.y = scale.z = object->snake_body->scale;
            NuMtxPreScale(&matrix, &scale);
        }
        matrix.m30 = matrix.m30 + object->snake_body->segments[index].position.x;
        matrix.m31 = (object->snake_body->scale * SnakeSegmentHeight) + object->snake_body->segments[index].position.y + matrix.m31;
        matrix.m32 = object->snake_body->segments[index].position.z + matrix.m32;
        i32 special_index = index == object->snake_body->segment_count - 1 ? 2 : index % 2;
        nuhspecial_s *special = &snake_hspecials[special_index];
        if (NuSpecialExistsFn(special)) {
            SetKillPartMom(&momentum);
            momentum.y += g_unk009388b4;
            params = Default_ADDPART;
            params.matrix = &matrix;
            params.velocity = &momentum;
            params.start_radius = 0.1f;
            params.end_radius = 0.1f;
            params.gravity = -5.0f;
            params.special = special;
            params.time_step = FRAMETIME;
            params.lighting_data = (AddPartLightData *)object->lighting_packet;
            params.flags = 0x90;
            params.stop_fn = (PART_ACTION)PartStop_Flickerer;
            params.draw_fn = (PART_DRAW)PartDraw_Flickerer;
            params.impact_fn = (PART_ACTION)PartImpact_Brick;
            AddPart(&params);
        }
    }
    if (object->snake_body != NULL) {
        memset(object->snake_body, 0, sizeof(*object->snake_body));
        object->snake_body = NULL;
    }
}

// from lb1 gameapi/unk_00641980.cpp
extern "C" void SnakeBeenHit(struct gameobject_s *object_) {
    struct SnakeObject_s *object = (struct SnakeObject_s *)object_;
    i32 i;
    NUMTX matrix;
    NUVEC scale;
    NUVEC momentum;
    AddPartParams params;
    if (object == NULL || object->snake_body == NULL || object->snake_body->segment_count <= 2) {
        return;
    }
    for (i = 0; i < 2; ++i) {
        i32 index = object->snake_body->segment_count - i - 1;
        SnakeBody_s *body = object->snake_body;
        Unk_00641960(&matrix, object->snake_body->segments[index].pitch, NuAngAdd(body->segments[index].yaw, 0x8000));
        if (object->snake_body->scale != 1.0f) {
            scale.x = scale.y = scale.z = object->snake_body->scale;
            NuMtxPreScale(&matrix, &scale);
        }
        matrix.m30 += object->snake_body->segments[index].position.x;
        matrix.m31 += object->snake_body->segments[index].position.y + object->snake_body->scale * SnakeSegmentHeight;
        matrix.m32 += object->snake_body->segments[index].position.z;
        i32 special_index = index == object->snake_body->segment_count - 1 ? 2 : index % 2;
        nuhspecial_s *special = &snake_hspecials[special_index];
        if (NuSpecialExistsFn(special)) {
            SetKillPartMom(&momentum);
            momentum.y += g_unk009388b4;
            params = Default_ADDPART;
            params.matrix = &matrix;
            params.velocity = &momentum;
            params.start_radius = 0.1f;
            params.end_radius = 0.1f;
            params.gravity = -5.0f;
            params.special = special;
            params.time_step = FRAMETIME;
            params.lighting_data = (AddPartLightData *)object->lighting_packet;
            params.flags = 0x90;
            (*(PART_ACTION *)&params.stop_fn) = (PART_ACTION)PartStop_Flickerer;
            (*(PART_DRAW *)&params.draw_fn) = (PART_DRAW)PartDraw_Flickerer;
            (*(PART_ACTION *)&params.impact_fn) = (PART_ACTION)PartImpact_Brick;
            AddPart(&params);
        }
    }
    object->snake_body->segment_count -= 2;
}
