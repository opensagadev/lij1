#pragma once

#include "lb1/nu2api/nucore/common.h"
#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nuvec.h"

typedef struct bolt_s {        // size 0x140
    struct BoltTypeKw_s *type; // 0x000
    struct BoltObj_s *owner;   // 0x004
    NUMTX orientation;         // 0x008
    NUMTX effect_orientation;  // 0x048
    NUVEC position;            // 0x088
    NUVEC previous_position;   // 0x094
    NUVEC velocity;            // 0x0a0
    NUVEC direction;           // 0x0ac
    NUVEC ray_end;             // 0x0b8
    f32 scale;                 // 0x0c4
    f32 time;                  // 0x0c8
    f32 speed;                 // 0x0cc
    f32 lifetime;              // 0x0d0
    f32 radius;                // 0x0d4
    f32 collision_radius;      // 0x0d8
    f32 ray_time;              // 0x0dc
    f32 ray_radius;            // 0x0e0
    f32 floor_height;          // 0x0e4
    f32 reflection_height;     // 0x0e8
    f32 acceleration_y;        // 0x0ec
    u64 flags;                 // 0x0f0
    u32 hit_flags;             // 0x0f8

    union {
        u32 unknown_0fc;

        struct {
            u8 padfc_fe[0x2];
            u16 surface_z_rotation_fe;
        };
    }; // 0x0fc

    u16 surface_x_rotation;      // 0x100
    u16 surface_z_rotation;      // 0x102
    i16 hit_platform;            // 0x104
    u8 active;                   // 0x106
    u8 type_id;                  // 0x107
    u8 drawn;                    // 0x108
    u8 index;                    // 0x109
    i8 impact_surface;           // 0x10a
    i8 owner_surface;            // 0x10b
    NUVEC bounds_min;            // 0x10c
    NUVEC bounds_max;            // 0x118
    NUVEC hit_normal;            // 0x124
    NUVEC dogfight_hit_position; // 0x130
    u32 unknown_13c;             // 0x13c
} BOLT;
