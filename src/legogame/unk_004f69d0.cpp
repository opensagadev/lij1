// legogame/unk_004f69d0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Signal file (saga
// legoapi/props/objects/signal.cpp, .. Signals_RegisterGizmo 0x4f2170);
// callbacks named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

typedef struct SIGNAL_s {
    u8 pad0[0x30];
    nuvec_s v30; // 0x30
    u32 pad3c;
    char name[0x10];  // 0x40
    nuvec_s position; // 0x50
    u32 special5c[3]; // 0x5c, nuhspecial_s
    i16 s68;          // 0x68
    u16 ang6a;        // 0x6a
    u16 ang6c;        // 0x6c
    u16 s6e, s70, s72;
    char b74; // 0x74
    char b75; // 0x75
    u8 pad76;
    u8 visible : 1;                                    // 0x77
    u8 active : 1;                                     // 0x77 bit 1
    u8 b77_2 : 1;                                      // 0x77 bit 2
    u8 has_platform : 1;                               // 0x77 bit 3
    u8 cnt : 2;                                        // 0x77 bits 4-5
    u8 b77_6 : 1;                                      // 0x77 bit 6
    f32 f78, f7c;                                      // 0x78
    nuvec_s v80;                                       // 0x80
    char *item8c;                                      // 0x8c
    nuvec_s v90;                                       // 0x90
    nuvec_s v9c;                                       // 0x9c
    i16 platform_id;                                   // 0xa8
    u16 saa;                                           // 0xaa
    u16 sac;                                           // 0xac
    i16 sae;                                           // 0xae
    struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4]; // 0xb0
    f32 f3d0;                                          // 0x3d0
    f32 f3d4;                                          // 0x3d4
} SIGNAL;

typedef struct SIGNALPROGRESS_s {
    u8 suit_letters[0x20]; // 0x00
    u32 active_mask;       // 0x20
    u32 visible_mask;      // 0x24
} SIGNALPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

struct PickupHolder_s {
    char pad0[0x51d4];
    char *items;
    i32 count;
};

extern "C" i16 NewPlatPickupInst(void *object, i32 type);

// FUNCTION: LEGOINDY 0x004f69d0
void Signal_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((SIGNAL *)gizmo->object)->active = active != 0;
    }
}

// FUNCTION: LEGOINDY 0x004f6a00
i32 Signal_ActivateRev(GIZMO *gizmo, i32 active, i32 reverse) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    SIGNAL *signal = (SIGNAL *)gizmo->object;
    if ((reverse & 1) != 0) {
        return active == signal->active;
    }
    signal->active = active == 0;
    return 1;
}

extern "C" i16 NewPlatPickupInst(void *m, i32 type);

extern "C" i32 DeletePlatinst(i32 index);

// Not paired with a LIJ1 address: the functions here need it.
static void Signal_SetVisibility(SIGNAL *signal, i32 visible) {
    u8 was_visible = signal->visible;
    signal->visible = visible != 0;
    if (signal->visible && !was_visible) {
        signal->platform_id = NewPlatPickupInst(signal, 2);
        signal->has_platform = 1;
    } else if (!signal->visible && was_visible) {
        DeletePlatinst(signal->platform_id);
    }
}

// FUNCTION: LEGOINDY 0x004f6ad0
void Signal_SetGizmoVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        Signal_SetVisibility((SIGNAL *)gizmo->object, visible);
    }
}

// FUNCTION: LEGOINDY 0x004f6af0
nuvec_s *Signal_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((SIGNAL *)gizmo->object)->position;
    }
    return NULL;
}

struct Unklb1x004f0650View {
    char pad0[0x30];
    nuvec_s pos; // 0x30
    char pad3c[0x50 - 0x3c];
    nuvec_s pos2; // 0x50
};

struct Unk4f0c80Cam {
    char pad0[0x11c];
    f32 x, y, z;
};

struct Unklb1x_4f0_c80Sig {
    char pad0[0x50];
    f32 x, y, z;
    char pad1[0x76 - 0x5c];
    u8 b76;
};
struct SignalAnimView;

struct Unklb1x_4f0_970Sig {
    char pad0[0x77];
    u8 b0 : 1;
    u8 b1 : 1;
};

struct Unklb1x_4f0_a70Item {
    char pad0[0x50];
    nuvec_s position;
    char pad5c[0x77 - 0x5c];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 4;
    u8 b6 : 1;
    char pad78[0x8c - 0x78];
    char *item;
    char pad90[0xae - 0x90];
    i16 id;
    char padb0[0x3d8 - 0xb0];
};

#define UNK_4F0A70_PLAYER(j) ((Unklb1x_4f0_a70Object *)g_unk00aae1f0[j])

struct Unklb1x_4f0_a70Object {
    char pad0[0x80];
    nuvec_s position;
    char pad8c[0x1fc - 0x8c];
    u32 flags;
    char pad200[0x257 - 0x200];
    u8 state257;
    char pad258[0x1144 - 0x258];
    char *item;
    char pad1148[0x15b0 - 0x1148];
    i16 id;
};

struct SignalCharModelInner {
    char pad0[0x550];
    i32 f550;
};

struct SignalCharModel {
    char pad0[0xc];
    SignalCharModelInner *inner;
    char pad10[0x6c - 0x10];
};

struct SignalCharSys {
    char pad0[0x18];
    SignalCharModel *models;
    i16 *model_ids;
};

struct SignalAnimView {
    char pad0[0xae];
    i16 char_index;
};

struct Unklb1x_4f1_1a0World {
    char pad0[0x51d4];
    char *signals;
    i32 signal_count;
};

struct Unklb1x_4f1_1a0Item {
    u8 pad0[0x48];
    u16 id48; // 0x48
    u16 id4a; // 0x4a
};

struct Unklb1x_4f1_1a0Object {
    u8 pad0[0x15b0];
    i16 character_id; // 0x15b0
};

struct Unk4f1550Anim {
    f32 first;
    u32 rest[0x44 / 4];
};

struct Unk4f1a00Blowup {
    u8 pad0[0x40];
    nuvec_s pos;
    u8 pad4c[0xa0 - 0x4c];
    u32 flags;
};

// FUNCTION: LEGOINDY 0x004f7c40
i32 Signals_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_signals;
    }
    return 0;
}

struct SHARD_s;
struct SUIT_INITIALIZER_RECORD;
struct NUPORTAL;
struct TUBE;
struct techno_s;
struct level_script_process_s;
struct gizobstacle_s;
struct gizforce_s;
struct GIZTURRET_s;
struct GIZSPECIAL_s;
struct pushblock_s;
struct GIZSPINNER_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct LEDGE_s;
struct zipup_s;
struct GIZMOPICKUP;
struct gizaimessage_s;

typedef struct NUVEC4 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

struct SIGNAL_s_4f7ce0 {   // size 0x94
    char name[16];         // 0x00
    NUMTX matrix;          // 0x10
    NUVEC position;        // 0x50
    u16 yaw;               // 0x5c
    u16 terrain_pitch;     // 0x5e
    u16 terrain_roll;      // 0x60
    i16 animation_0;       // 0x62
    i16 animation_1;       // 0x64
    i16 animation_2;       // 0x66
    char character_letter; // 0x68
    char suit_letter;      // 0x69

    union { // size 0x1
        u8 flags;

        struct {                   // size 0x1
            u8 visible : 1;        // 0x6a:0
            u8 active : 1;         // 0x6a:1
            u8 in_use : 1;         // 0x6a:2
            u8 reserved_flags : 5; // 0x6a:3
        };
    }; // 0x6a

    u8 pad_6b;                            // 0x6b
    f32 radius;                           // 0x6c
    f32 scale;                            // 0x70
    NUVEC normal;                         // 0x74
    struct SUIT_INITIALIZER_RECORD *suit; // 0x80
    NUVEC target_position;                // 0x84
    i16 platform_id;                      // 0x90
    u16 pad_92;                           // 0x92
};

/* The record of the gizmo's type, one member per type. */
typedef struct gizmo_s_4f7ce0 { // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s_4f7ce0 *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    i16 user_index; // 0x4
    u8 type_id;     // 0x6
    u8 unknown_07;  // 0x7
} GIZMO_4f7ce0;

// from saga-pc legogame/signal.cpp
// FUNCTION: LEGOINDY 0x004f7ce0
extern "C" char *Signal_GetGizmoName(GIZMO_4f7ce0 *gizmo) {
    SIGNAL_s_4f7ce0 *signal = gizmo != NULL ? gizmo->signal : NULL;
    return signal != NULL ? signal->name : NULL;
}

// FUNCTION: LEGOINDY 0x004f7d00
i32 Signal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    SIGNAL *signal = (SIGNAL *)gizmo->object;
    if (signal->visible && signal->active) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x004f7d20
char *Signal_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

// FUNCTION: LEGOINDY 0x004f7d30
i32 Signal_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x004f7d40
void *Signals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SIGNALPROGRESS));
}

// FUNCTION: LEGOINDY 0x004f7d60
void Signals_ClearProgress(void *world, void *progress_data) {
    SIGNALPROGRESS *progress = (SIGNALPROGRESS *)progress_data;
    if (progress != NULL) {
        memset(progress->suit_letters, 0, sizeof(progress->suit_letters));
        progress->active_mask = 0xffffffff;
        progress->visible_mask = 0xffffffff;
    }
}

struct SignalWorldView {
    char pad0[0x51d4];
    char *signals;
    i32 signal_count;
};

struct Unklb1x_4f2_070Signal {
    char pad0[0x77];
    u8 f77;
    char pad78[0x8c - 0x78];
    char *p8c;
    char pad90[0x3d8 - 0x90];
};

struct Unklb1x_4f2_070Progress {
    char state[0x20];
    i32 m20[1];
    i32 m24[1];
};

struct PlayerCheckInfo {
    char pad0[0x48];
    u16 id_a;
    u16 id_b;
};

struct PlayerCheckA {
    char pad0[0x1fc];
    u32 flags;
    char pad1[0x1144 - 0x200];
    void *target;
    char pad2[0x15b0 - 0x1148];
    u16 id;
};

struct PlayerCheckB {
    char pad0[0x7c];
    f32 value;
    char pad1[0x8c - 0x80];
    PlayerCheckInfo *info;
};
struct nupad_s;

struct SignalSuit {
    u8 pad0[0x44];
    u32 character_flags; // 0x44
    u8 pad48[0x50 - 0x48];
};

struct SignalSuitTable {
    SignalSuit *items;
    i32 count;
};

struct SignalMoveModel {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct SignalContextInfo {
    u8 pad0[8];
    u64 flags; // 0x08
};

struct SignalPad {
    nupad_s *nupad;
};

struct SignalObject {
    u8 pad0[0x50];
    SignalMoveModel *model; // 0x50
    u8 pad54[0x80 - 0x54];
    nuvec_s position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 h246; // 0x246
    u8 pad248[0x24d - 0x248];
    u8 f24d; // 0x24d
    u8 pad24e[0x48c - 0x24e];
    u32 capabilities; // 0x48c
    u8 pad490[0x98c - 0x490];
    f32 context_timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    u8 pad99c[0x9bc - 0x99c];
    SIGNAL *signal; // 0x9bc
    u8 pad9c0[0x9c4 - 0x9c0];
    SIGNAL *f9c4; // 0x9c4
    u8 pad9c8[0x9ca - 0x9c8];
    u16 h9ca; // 0x9ca
    u8 pad9cc[0x9d0 - 0x9cc];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9db - 0x9d2];
    signed char context; // 0x9db
    u8 pad9dc[0x9e4 - 0x9dc];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0x112c - 0x9e8];
    SignalPad *pad; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    SignalSuit *suit; // 0x1144
    u8 pad1148[0x15b0 - 0x1148];
    i16 character_id; // 0x15b0
    u8 pad15b2[0x15b8 - 0x15b2];
    i16 platform_id; // 0x15b8
};

struct Unklb1x004f2810Target {
    char pad0[0x90];
    f32 x;
    f32 y;
    f32 z;
};

struct Unklb1x004f2810 {
    char pad0[0x80];
    f32 px;
    f32 py;
    f32 pz;
    char pad1[0x9bc - 0x8c];
    Unklb1x004f2810Target *target;
    char pad2[0x1440 - 0x9c0];
    f32 vx;
    f32 vy;
    f32 vz;
};
