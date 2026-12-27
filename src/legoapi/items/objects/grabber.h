#pragma once

#include "nu2api/nucore/common.h"

#include "legoapi/items/base/animpacket.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuvec.h"

/* The grab machine of the Death Star and Jabba levels (grabber.c); WORLDINFO.grabber. */
typedef struct grabber_s { // size 0x669
    NUMTX matrix;          // 0x000
    NUMTX grab_matrix;     // 0x040
    u8 unknown_0080[0x70]; // 0x0080

    union { // size 0x1
        u8 flags;

        struct {                   // size 0x1
            u8 flag_0 : 1;         // 0x0f0:0
            u8 lifted : 1;         // 0x0f0:1
            u8 switch_latched : 1; // 0x0f0:2
            u8 rotate : 1;         // 0x0f0:3
        } bits;
    }; // 0x0f0

    u16 yaw;                                        // 0x0f1
    u16 target_yaw;                                 // 0x0f3
    i16 character_id;                               // 0x0f5
    i16 platform_id;                                // 0x0f7
    u8 move_xy;                                     // 0x0f9
    u8 invert_x;                                    // 0x0fa
    u8 unknown_00fb[0x345];                         // 0x00fb
    NUMTX carried_matrix;                           // 0x440
    u8 unknown_0480[0x100];                         // 0x0480
    NUVEC initial_position;                         // 0x580
    NUVEC grab_position;                            // 0x58c
    NUVEC velocity;                                 // 0x598
    NUVEC target_velocity;                          // 0x5a4
    struct CHARACTER_MODEL_LAYERS *character_model; // 0x5b0
    ANIMPACKET animation;                           // 0x5b4
    u8 unknown_05f8[0x4];                           // 0x05f8
    nuhspecial_s special;                           // 0x5fc
    nuhspecial_s shadow_special;                    // 0x608
    struct gameobject_s *victim;                    // 0x614
    struct gizobstacle_s *action_switch;            // 0x618
    struct gizobstacle_s *direction_switches[4];    // 0x61c
    struct GIZMOBLOWUP *carried_blowup;             // 0x62c
    f32 scale;                                      // 0x630
    f32 speed;                                      // 0x634
    f32 radius;                                     // 0x638
    f32 stuck_timer;                                // 0x63c
    f32 shadow_height;                              // 0x640
    f32 carried_height_offset;                      // 0x644
    u8 unknown_0648[0x10];                          // 0x0648
    u16 shadow_z_angle;                             // 0x658
    u16 shadow_x_angle;                             // 0x65a
    f32 floor_height;                               // 0x65c
    f32 animation_timer;                            // 0x660
    f32 platform_contact_timer;                     // 0x664
    u8 state;                                       // 0x668
} GRABBER;

#ifdef __cplusplus
extern "C" {
#endif
    void Grabber_StoreProgress(WORLDINFO *world, LEVEL_PROGRESS *progress);

    extern i16 GrabMachineId;
    extern i16 GrabMagnetId;
    extern i16 RobotBaseId;
    void Grabber_Configure(WORLDINFO *, char *);
    void Grabber_Reset(WORLDINFO *world);
    void Grabber_Draw(WORLDINFO *world);
    void Grabber_Update(WORLDINFO *world);
#ifdef __cplusplus
}
#endif

/* grabber_s.flags: the bits of its bit-field; rotate and shadow are the grabbers config keywords. */
#define GRABBER_DRAWN 0x1          /* APIDrawCharacterModel drew the grabber this frame */
#define GRABBER_LIFTED 0x2         /* the load has been lifted (pick-up frame, Grabber_Drop) */
#define GRABBER_SWITCH_LATCHED 0x4 /* released without a controller: wait for the action switch to reset */
#define GRABBER_ROTATE 0x8         /* "rotate" */
#define GRABBER_SHADOW 0x10        /* "shadow" (on unless "shadow off") */
