// legogame/gizgame.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/props/objects/tightrope.h"
#include <stdio.h>

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 GizObstacle_CheckExcludeFlagsFn_LSW(GIZOBSTACLE *obstacle, GAMEOBJECT *object) {
    if ((obstacle->exclude_flags & 1) != 0 && object->character_data->game_character->variant != CHARVARIANT_TIE) {
        return 1;
    }
    if ((obstacle->exclude_flags & 2) != 0 && object->character_data->move_fn != Move_BEAST) {
        return 1;
    }
    /* A level and a field of the obstacle are tested here, but every path returns zero: both names are guesses. */
    if (WORLD->current_level == DEATHSTAR2BATTLEE_LDATA && obstacle->anim_set == NULL) {
        return 0;
    }
    return 0;
}

struct GIZOBSTACLE_s;
struct GameObject_s;

struct GIZOBSTACLE_s {
    char name[0x10];        // 0x00
    nuvec_s position;       // 0x10
    nuvec_s position2;      // 0x1c
    nuvec_s v28;            // 0x28
    GAMEANIMSET *parts;     // 0x34
    GameObject_s *pusher;   // 0x38
    GameObject_s *object3c; // 0x3c
    char name40[0x10];      // 0x40
    f32 f50;                // 0x50
    f32 f54;                // 0x54
    f32 trigger_radius;     // 0x58
    f32 control;            // 0x5c
    f32 f60;                // 0x60
    f32 f64;                // 0x64
    f32 f68;                // 0x68
    f32 f6c;                // 0x6c
    f32 f70;                // 0x70
    f32 f74;                // 0x74
    f32 f78;                // 0x78
    f32 f7c;                // 0x7c
    nuvec_s v80;            // 0x80
    u32 flags8c;            // 0x8c
    i32 i90;                // 0x90
    u32 u94;                // 0x94
    u32 i98;                // 0x98
    u32 ia0;                // 0x9c
    nuvec_s va4;            // 0xa0
    f32 fb0;                // 0xac
    i16 sb4;                // 0xb0
    i16 sb6;                // 0xb2
    i16 sb8;                // 0xb4
    i16 sba;                // 0xb6
    i16 sbc;                // 0xb8
    i16 sbe;                // 0xba
    i16 sfx[2];             // 0xbc
    u8 bc4;                 // 0xc0
    u8 mode;                // 0xc1
    u8 bc6;                 // 0xc2
    u8 padc3[0xc4 - 0xc3];

    union {
        u32 flags; // 0xc8

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    }; // 0xc4
};

// from lb1 batman/unk_0048a7c0.cpp
void Unk_00489180(GIZOBSTACLE_s *obstacle, i32 on) {
    if (on == 1) {
        if (obstacle->i90 & 1) {
            obstacle->flags8c |= 0x800;
        } else {
            obstacle->flags8c &= ~0x800u;
        }
    }
}

#define NUSINAPPROX_LINKAGE static

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_00489760(i32 angle) {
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

// from lb1 batman/aiactions_unk.cpp
f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}
