#pragma once

#include "nu2api/nucore/common.h"

#include "nu2api/numath/nuvec.h"

struct GAMEPAD;
struct WORLDINFO_s;
struct addgizmotype_s;
struct gameobject_s;
struct gizmo_s;
struct nuhspecial_s;

/* The techno target_mode: what kind of object target_name names (Technos_FindTgt looks it up by its kind, or
 * any kind first and records the one it found). */
#define TECHNO_TARGET_ANY 0
#define TECHNO_TARGET_CHARACTER 1 /* GetNamedGameObject */
#define TECHNO_TARGET_SPECIAL 2   /* NuSpecialFind */
#define TECHNO_TARGET_GIZMO 3     /* GizmoFindByName */

/* TECHNO.flags, the bitfields */
#define TECHNO_FLAG_ACTIVE 0x1
#define TECHNO_FLAG_VISIBLE 0x2
#define TECHNO_FLAG_USED_THIS_FRAME 0x4 /* a character worked it this frame: the ground marker rises */
#define TECHNO_FLAG_COMPLETE 0x8        /* the gizmo output */

/* TECHNO.movement: the pad input that drives the target (the level file's byte, or an AI script's Move_*). */
#define TECHNO_MOVE_WAGGLE 0x1
#define TECHNO_MOVE_SPIN 0x2
#define TECHNO_MOVE_VERTICAL 0x4
#define TECHNO_MOVE_HORIZONTAL 0x8

typedef struct techno_s {  // size 0xc4
    char name[16];         // 0x00
    u8 unknown_0010[0x40]; // 0x0010
    NUVEC position;        // 0x50
    NUVEC ground_position; // 0x5c
    f32 ground_offset;     // 0x68
    f32 scale;             // 0x6c
    u16 y_rotation;        // 0x70
    u16 ground_x_rotation; // 0x72
    u16 ground_z_rotation; // 0x74

    union {
        u8 unknown_0076[0x8];

        struct {
            u8 pad76_78[0x2];
            i16 s78;
            u16 s7a;
            u16 s7c;
        };
    }; // 0x0076

    u8 movement;          // 0x7e
    u8 target_mode;       // 0x7f
    i32 output;           // 0x80
    u8 unknown_0084[0x3]; // 0x0084

    union { // size 0x1
        u8 flags;

        struct {                    // size 0x1
            u8 active : 1;          // 0x87:0
            u8 visible : 1;         // 0x87:1
            u8 used_this_frame : 1; // 0x87:2
            u8 complete : 1;        // 0x87:3
            u8 reserved_flags : 4;  // 0x87:4
        };

        struct {
            u8 : 4;
            u8 done : 1;
        };
    }; // 0x87

    char target_name[16];  // 0x88
    u8 unknown_0098[0x1c]; // 0x0098

    union { // size 0x4
        void *controlled_object;
        struct gameobject_s *controlled_player;
        struct nuhspecial_s *controlled_special;
        struct gizmo_s *controlled_gizmo;
    }; // 0xb4

    union {
        u8 unknown_00b8[0xc];

        struct {
            u8 padb8_bc[0x4];
            f32 fc0;
            i16 inst;
        };
    }; // 0x00b8
} TECHNO;

typedef struct techno_config_s { // size 0x4c
    f32 interaction_time;        // 0x00
    i16 idle_object_ids[4];      // 0x04
    NUVEC idle_offsets[3];       // 0x0c
    i16 hand_object_ids[2];      // 0x30
    NUVEC hand_offsets[2];       // 0x34
} TECHNO_CONFIG;

#ifdef __cplusplus
extern "C" {
#endif
    extern char *TechnoRegistrationName;
    extern TECHNO_CONFIG TechnoSys;
    extern i32 techno_gizmotype_id;
    struct addgizmotype_s *Technos_RegisterGizmo(i32 type_id);
    extern TECHNO_CONFIG TechnoSys;
    extern char *TechnoRegistrationName;
    extern i32 techno_gizmotype_id;
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
    TECHNO *Technos_FindControllingTechno(struct gameobject_s *);

    i32 Techno_FindOperator(void *, struct GAMEPAD **, struct gameobject_s **);
    void *Technos_FindTgt(TECHNO *techno);
    NUVEC *Technos_TgtPos(TECHNO *techno);
    i32 GizTechno_CanUseTechno(struct gameobject_s *object, TECHNO *techno);
    void Techno_MoveCode(struct WORLDINFO_s *, struct gameobject_s *);
    void TechnoTargetDiagnostic(char *name, ...);
#ifdef __cplusplus
}
#endif
