// gameapi/unk_0062ce40.cpp: ported from lb1.

#include "lb1/nu2api/nu3d/nuspecial.h"

#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/pulses.cpp
typedef struct PULSE {    // size 0x34
    nuhspecial_s special; // 0x00
    f32 on_time;          // 0x0c
    f32 off_time;         // 0x10
    f32 timer;            // 0x14
    f32 start_wait;       // 0x18
    u16 active;           // 0x1c
    u16 disabled;         // 0x1e
    char gizmo_name[16];  // 0x20
    void *gizmo;          // 0x30
} PULSE;

// TCS layout, from saga-pc legoapi/pulses.cpp
struct level_sfx_pulse_prefix_s {    // size 0x20
    PULSE *pulses;                   // 0x00
    u16 pulse_count;                 // 0x04
    i16 sfx_turn_on;                 // 0x06
    i16 sfx_turn_off;                // 0x08
    i16 sfx_on_loop;                 // 0x0a
    i16 sfx_off_loop;                // 0x0c
    i16 sfx_hit_player;              // 0x0e
    f32 collide_radius;              // 0x10
    f32 hit_direction_line;          // 0x14
    f32 hit_direction_radius_origin; // 0x18
    i16 debris_hit_player;           // 0x1c
    u8 radial_hit_direction;         // 0x1e
    u8 unknown_1f;                   // 0x1f
};

// TCS layout, from saga-pc legoapi/items/fx/pulses.h
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
struct GIZMOSYS_s;

struct WorldView2b0c {
    u8 pad0[0x2ad8 - 0x0];
    GIZMOSYS_s *gizmo_sys;
};

struct PulseDebrisEntry {
    i32 effect;
    char pad4[0x14 - 4];
};

struct PulseDebrisSys {
    char pad0[8];
    PulseDebrisEntry *entries; // 0x08
};

struct PulseWorld {
    u8 pad0[0x104 - 0x0];
    u32 giz_buffer_addr; // 0x104
    u8 pad108[0x138 - 0x108];
    PulseDebrisSys *game_debris_sys; // 0x138
    u8 pad13c[0x140 - 0x13c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x2ad8 - 0x144];
    GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x5154 - 0x2adc];
    LEVEL_SFX_PULSE *pulses_sys; // 0x5154
};

struct PulsePlayer {
    char pad0[0x68];
    f32 velocity_x; // 0x68
    char pad6c[4];
    f32 velocity_z; // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 flags; // 0x1fc
    char pad200[0x257 - 0x200];
    u8 dead; // 0x257
    char pad258[0x9db - 0x258];
    i8 context; // 0x9db
    char pad9dc[0x1310 - 0x9dc];
    u32 bits1310_low : 19; // 0x1310
    u32 hit_side : 3;
    u32 bits1310_high : 10;
    char pad1314[0x1410 - 0x1314];
    u32 flags_ef0; // 0x1410
    char pad1414[0x1534 - 0x1414];
    f32 spawn_protection_timer; // 0x1534
    char pad1538[0x154c - 0x1538];
    f32 vehicle_hit_timer; // 0x154c
};

// from saga-pc legoapi/pulses.cpp
void Pulses_AddSfx(LEVEL_SFX_PULSE *system, i32 *ids, i32 *count, i32 capacity) {
    if (system == NULL) {
        return;
    }
    if (system->sfx_on_loop != -1) {
        AddLevelSfxFromId(system->sfx_on_loop, ids, count, capacity);
    }
    if (system->sfx_off_loop != -1) {
        AddLevelSfxFromId(system->sfx_off_loop, ids, count, capacity);
    }
    if (system->sfx_turn_on != -1) {
        AddLevelSfxFromId(system->sfx_turn_on, ids, count, capacity);
    }
    if (system->sfx_turn_off != -1) {
        AddLevelSfxFromId(system->sfx_turn_off, ids, count, capacity);
    }
    if (system->sfx_hit_player != -1) {
        AddLevelSfxFromId(system->sfx_hit_player, ids, count, capacity);
    }
}

// from lb1 gameapi/unk_006573a0.cpp
void Unk_0062cee0(void) {
}
