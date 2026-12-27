// gameapi/unk_0063ac10.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct GIZTURRET_s {
    u32 pad0[2];
    char name[0x10];                    // 0x08
    void *parts;                        // 0x18
    char *anim1c;                       // 0x1c, primary anim object (special at +4)
    char *anim20;                       // 0x20, secondary anim object
    nuvec_s position;                   // 0x24
    nuvec_s v30;                        // 0x30
    nuvec_s v3c;                        // 0x3c
    nuvec_s v48;                        // 0x48
    i32 pitch;                          // 0x54
    i32 i58;                            // 0x58
    i32 i5c;                            // 0x5c
    i32 yaw;                            // 0x60
    i32 i64;                            // 0x64
    i32 i68;                            // 0x68
    i32 i6c;                            // 0x6c
    i32 i70;                            // 0x70
    nuvec_s v74[4];                     // 0x74, muzzle offsets
    numtx_s mtxa4;                      // 0xa4, primary relative to secondary
    void *opponent;                     // 0xe4
    struct TurretCandidate *controller; // 0xe8
    f32 fec;                            // 0xec
    f32 ff0;                            // 0xf0
    f32 ff4;                            // 0xf4
    f32 fire_cooldown;                  // 0xf8
    f32 ffc;                            // 0xfc
    f32 f100;                           // 0x100
    f32 f104;                           // 0x104
    u32 flags108;                       // 0x108
    i16 s10c;                           // 0x10c
    u8 pad10e[0x110 - 0x10e];
    i16 s110;         // 0x110
    i16 s112;         // 0x112
    nuvec_s v114;     // 0x114
    f32 f120;         // 0x120
    i16 s124;         // 0x124, resolved in PostLoad when flags bit 8 is set
    i16 sfx126;       // 0x126
    i16 s128;         // 0x128
    i16 sfx12a;       // 0x12a
    i8 opponent_type; // 0x12c
    char b12d;        // 0x12d
    u8 b12e;          // 0x12e
    u8 b12f;          // 0x12f
    u8 b130;          // 0x130
    u8 shots;         // 0x131
    u8 fired;         // 0x132
    u8 pad133;
    i16 s134; // 0x134
    u8 pad136[0x138 - 0x136];
    i16 sfx138; // 0x138
    u16 b0 : 1;
    u16 active : 1;  // 0x13a bit 1
    u16 visible : 1; // 0x13a bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 b8 : 1;
    u16 b9 : 1;
    u16 b10 : 1;
    u16 b11 : 1;
    u16 b12 : 1;
    u16 b13 : 1;
} GIZTURRET_s;

typedef struct GIZTURRETSYS_s {
    GIZTURRET_s *turrets; // 0x00
    void *pool;           // 0x04
    u16 count;            // 0x08
    u16 max;              // 0x0a
    i8 opponent_cursor;   // 0x0c
} GIZTURRETSYS_s;

typedef struct GIZTURRETPROGRESS_s {
    u32 active[2];  // 0x00
    u32 visible[2]; // 0x08
    u32 a10[2];     // 0x10
    u32 a18[2];     // 0x18
    u32 a20[2];     // 0x20
    u32 a28[2];     // 0x28
    u8 shots[0x40]; // 0x30
} GIZTURRETPROGRESS;

extern "C" void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" int sprintf(char *buf, const char *fmt, ...);
extern char GizTurret_OutputNameBuf[];
struct numtx_s;
struct nuvec_s;

struct TurretPad {
    u8 pad0[4];
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
    u8 padc[0x2c - 0xc];
    f32 input_direction_z; // 0x2c
    f32 input_direction_x; // 0x30
};

struct TurretCandidateData {
    u32 pad0;
    u32 model_flags; // 0x04
};

struct TurretCandidate {
    u8 pad0[0x54];
    TurretCandidateData *data; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u32 b0_6 : 7; // 0x1fc
    u32 player_active : 1;
    u8 pad200[0x254 - 0x200];
    u8 model_draw_result; // 0x254
    u8 pad255[0x112c - 0x255];
    TurretPad *pad; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    void *rider; // 0x1158
};
struct BTWorld_s;
struct BoltTypeKw_s;
struct bolt_s;
struct nuvec_s;

i32 GizTurrets_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_turrets;
    }
    return 0;
}

void GizTurrets_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->turrets[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->turrets[i]);
        }
    }
}

char *GizTurret_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZTURRET_s *)gizmo->object)->name : NULL;
}

i32 GizTurret_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
    switch (output) {
        case 0:
            if (turret->b4 || turret->b5) {
                return 1;
            }
            break;
        case 1:
            if (turret->b7) {
                return 1;
            }
            break;
        case 2:
            if (turret->fired >= turret->shots) {
                return 1;
            }
            break;
    }
    return 0;
}

char *GizTurret_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "destroyed";
        case 1:
            return "fired";
        case 2:
            if (gizmo->object != NULL) {
                sprintf(GizTurret_OutputNameBuf, "Fired %d Shots", ((GIZTURRET_s *)gizmo->object)->shots);
                return GizTurret_OutputNameBuf;
            }
            break;
    }
    return NULL;
}

i32 GizTurret_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

void *GizTurrets_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZTURRETPROGRESS));
}

#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
struct BTWorld_s;
struct BoltTypeKw_s;
struct bolt_s;
struct BTWorld_s;
struct bolt_s;
struct BoltTypeKw_s;

typedef struct GIZMOSYS_s GIZMOSYS;
