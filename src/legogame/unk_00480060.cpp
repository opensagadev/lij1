// legogame/unk_00480060.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"

typedef struct GIZBOMBGEN_s {
    char name[0x10];    // 0x00
    nuvec_s position;   // 0x10
    nuvec_s v1c;        // 0x1c, position at the last reset
    void *anim_set;     // 0x28
    i32 interval;       // 0x2c
    GameObject_s *bomb; // 0x30
    f32 f34;            // 0x34
    u8 pad38[0x3a - 0x38];
    u16 active : 1;  // 0x3a
    u16 visible : 1; // 0x3a bit 1
} GIZBOMBGEN;

typedef struct GIZBOMBGENSYS_s {
    GIZBOMBGEN *bomb_generators; // 0x00
    u16 count;                   // 0x04
    u16 capacity;                // 0x06
    void *anim_object_pool;      // 0x08
    i16 reset : 1;               // 0x0c
    i16 kill_bombs_on_reset : 1; // 0x0c bit 1
    void *progress;              // 0x10
} GIZBOMBGENSYS;

typedef struct GIZBOMBGENPROGRESS_s {
    u32 active_masks[3];  // 0x00
    u32 visible_masks[3]; // 0x0c
} GIZBOMBGENPROGRESS;

typedef struct GIZMOSYS_s GIZMOSYS;
// GLOBAL: LEGOINDY 0x009b5604
extern i32 g_unk009b5604; // saga: come_from_an_editor

// FUNCTION: LEGOINDY 0x00480060
nuvec_s *GizmoBombGen_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &((GIZBOMBGEN *)gizmo->object)->position;
}

// View of WORLDINFO_s reset words.
struct Unk4800d0World {
    u8 pad0[0x118];
    u32 reset_words[2]; // 0x118
};

// FUNCTION: LEGOINDY 0x004800d0
void GizBombGens_SetResetFlag(void *world_ptr, void *system_ptr, void *progress_ptr) {
    Unk4800d0World *world = (Unk4800d0World *)world_ptr;
    GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
    system->reset = 1;
    if (g_unk009b5604 != 0) {
        system->kill_bombs_on_reset = 0;
    } else {
        system->kill_bombs_on_reset = world->reset_words[1];
    }
    system->progress = progress_ptr;
}

struct CABLE_s {
    GameObject_s *source; // 0x00
    GameObject_s *target; // 0x04
    u8 pad8[0x1d0 - 8];
    f32 max_length; // 0x1d0
};

// View of APICHARACTERSYS_s.
struct Unk485540CharSys {
    u8 pad0[0x1c];
    i16 *playermodelids; // 0x1c
};

// FUNCTION: LEGOINDY 0x00480680
i32 GizBombGens_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_bombgens : 0;
}

struct level_script_process_s;
struct gameobject_s;
struct gameanimset_s;
struct gizobstacle_s;
struct gizforce_s;
struct GIZTURRET_s;
struct GIZSPECIAL_s;
struct pushblock_s;
struct GIZSPINNER_s;
struct GIZMOBLOWUP;
extern struct SHARD_s;

extern struct SIGNAL_s;

extern struct NUPORTAL;

extern struct TUBE;

extern struct techno_s;

extern struct GIZMOPICKUP;

extern struct GIZBUILDIT;

/* The record of the gizmo's type, one member per type. */
typedef struct gizmo_s_4806a0 { // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s_4806a0 *bomb_generator;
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
} GIZMO_4806a0;

typedef struct gizmosys_s_4806a0 {
    GIZMOSET *sets;
    char *error_log;
    u16 flags;
    u16 padding;
} GIZMOSYS_4806a0;

GIZMO_4806a0 *AddGizmo(void *system, i32 type_id, char *name, void *object);

struct GIZBOMBGEN_s_4806a0 {             // size 0x2c
    char name[16];                       // 0x00
    NUVEC position;                      // 0x10
    struct gameanimset_s *anim_set;      // 0x1c
    i32 interval;                        // 0x20
    struct gameobject_s *generated_bomb; // 0x24
    i16 unknown_28;                      // 0x28

    union { // size 0x2
        u16 flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x2a:0
            u16 visible : 1;         // 0x2a:1
            u16 reserved_flags : 14; // 0x2a:2
        };
    }; // 0x2a
};

struct GIZBOMBGENSYS_s_4806a0 {                  // size 0x14
    struct GIZBOMBGEN_s_4806a0 *bomb_generators; // 0x00
    u16 count;                                   // 0x04
    u16 capacity;                                // 0x06
    void *anim_object_pool;                      // 0x08

    union { // size 0x2
        i16 flags;

        struct {                         // size 0x2
            i16 reset : 1;               // 0x0c:0
            i16 reset_saved : 1;         // 0x0c:1
            i16 reset_flags_unused : 14; // 0x0c:2
        };
    }; // 0x0c

    u16 unknown_0e; // 0x0e
    void *progress; // 0x10
};

extern struct LEDGE_s;

extern struct zipup_s;

i32 NuStrLen(const char *text);

// from saga-pc legogame/gizbombgen.cpp
// FUNCTION: LEGOINDY 0x004806a0
extern "C" void GizBombGens_AddGizmos(GIZMOSYS_4806a0 *giz, i32 type, void *world, void *data) {
    GIZBOMBGENSYS_s_4806a0 *s = (GIZBOMBGENSYS_s_4806a0 *)data;
    i32 i;
    if (s == NULL) {
        return;
    }
    for (i = 0; i < s->count; ++i) {
        if (NuStrLen(s->bomb_generators[i].name) != 0) {
            AddGizmo(giz, type, NULL, &s->bomb_generators[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x00480710
char *GizmoBombGen_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZBOMBGEN *)gizmo->object)->name : NULL;
}
