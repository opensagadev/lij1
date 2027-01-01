#pragma once

#include "nu2api/nucore/common.h"

#include "legoapi/items/base/apiobject.h"
#include "legoapi/world/world.h"
#include "nu2api/numath/nuvec.h"

struct TIGHTROPE_s;
struct addgizmotype_s;

#ifdef __cplusplus
extern "C" {
#endif
    struct TIGHTROPE_s *TightRope_InRange(GAMEOBJECT *, WORLDINFO *, NUVEC *);
    void TightRope_MoveCode(GAMEOBJECT *, i32);
    i32 TightRope_SnapTo(GAMEOBJECT *, NUVEC *);
    struct addgizmotype_s *TightRopes_RegisterGizmo(i32);
#ifdef __cplusplus
}
#endif
typedef struct TIGHTROPE_s TIGHTROPE_s;

struct TIGHTROPE_s { // size 0x64

    union { // size 0x18

        struct {                  // size 0x18
            NUVEC start_position; // 0x00
            NUVEC end_position;   // 0x0c
        };

        struct {         // size 0x18
            NUVEC start; // 0x00
            NUVEC end;   // 0x0c
        };

        NUVEC positions[2];
    }; // 0x00

    union { // size 0x4

        struct {             // size 0x4
            u16 start_pitch; // 0x18
            u16 end_pitch;   // 0x1a
        };

        u16 pitch[2];
    }; // 0x18

    union { // size 0x4

        struct {           // size 0x4
            u16 start_yaw; // 0x1c
            u16 end_yaw;   // 0x1e
        };

        u16 yaw[2];
    }; // 0x1c

    union { // size 0x2

        struct {                   // size 0x2
            u8 start_post_variant; // 0x20
            u8 end_post_variant;   // 0x21
        };

        u8 post_variant[2];
    }; // 0x20

    i8 show_start_post;   // 0x22
    u8 pad_33;            // 0x23
    u8 unknown_0024[0xc]; // 0x0024
    NUVEC direction;      // 0x30

    union {
        u8 unknown_003c[0x1c];

        struct {
            char name[16];
            u16 s4c;
            u16 s4e;
            u16 s50;
            u16 s52;
            u8 b54;
            u8 b55;
            i8 b56;
        };
    }; // 0x003c

    union { // size 0x4
        f32 length;
        f32 horizontal_length;
    }; // 0x58

    union { // size 0x2
        u16 rotation;
        u16 y_rotation;
        u16 angle;
    }; // 0x5c

    union { // size 0x1
        u8 visible;
        u8 enabled;

        struct {
            u8 visible_5e : 1;
            u8 active_5e : 1;
            u8 steep : 1;
        };
    }; // 0x5e

    union { // size 0x1
        u8 active;
        u8 available;
    }; // 0x5f

    u8 unknown_0060[0x4]; // 0x0060
};
