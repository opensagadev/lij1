// gameapi/gizflock_unk.cpp: ported from lb1.

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

#include <math.h>
#include <stddef.h>
#include <string.h>
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/anim_unk.h"

void GizFlock_ActivateAntinode(char *p, int on) {
    if (p) {
        if (on) {
            p[0x1d] |= 4;
        } else {
            p[0x1d] &= ~4;
        }
    }
}

struct Entry0063db20 {
    u32 pos[3];
    char pad0[0x18 - 12];
    f32 val;
    u8 b1c;
    u8 b1d;
    char pad1[0x60 - 0x1e];
};

struct Pool0063db20 {
    u8 pad0[0x4 - 0x0];
    u16 enabled;
    u8 pad6[0x28 - 0x6];
    Entry0063db20 *entries;
    u16 used;
    u8 pad2e[0x46 - 0x2e];
    u16 capacity;
};

struct Owner0063db20 {
    u8 pad0[0x47e4 - 0x0];
    Pool0063db20 *pool;
};

// from lb1 gameapi/gizflock_unk.cpp
Entry0063db20 *GizFlock_AddDynamicAntinodeSphere(Owner0063db20 *o, Entry0063db20 *src, f32 val) {
    Pool0063db20 *p;
    if (o && (p = o->pool) && p->enabled && p->used < p->capacity) {
        Entry0063db20 *e = &p->entries[p->used++];
        e->b1d = 0xc;
        e->b1c = 0;
        e->pos[0] = src->pos[0];
        e->pos[1] = src->pos[1];
        e->pos[2] = src->pos[2];
        e->val = val;
        return e;
    }
    return 0;
}

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_flocks;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

typedef struct GIZFLOCKCREATURE_s {
    nuvec_s pos; // 0x00
    nuvec_s dir; // 0x0c
    f32 angle;   // 0x18
    f32 turn;    // 0x1c
    f32 climb;   // 0x20
} GIZFLOCKCREATURE;

// Editor waypoints of a flock, 0x60 bytes each.
typedef struct GIZFLOCKPOINT_s {
    nuvec_s pos; // 0x00
    nuvec_s v0c; // 0x0c
    f32 f18;     // 0x18
    u8 type;     // 0x1c

    union {
        u8 flags; // 0x1d, 1 moved to the end

        struct {
            u8 moved : 1;
            u8 start_active : 1;
            u8 active : 1;
        };
    };

    u16 pad1e;      // 0x1e
    u32 name[0x10]; // 0x20
} GIZFLOCKPOINT;

struct SPLINEPOS_s {            // size 0x20
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

typedef struct sGizFlock {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];
    GIZFLOCKCREATURE *creatures; // 0x40
    u16 creature_count;          // 0x44
    u16 pad16;

    union {
        u32 flags; // 0x48

        struct {
            u32 flags_lo : 16;
            u32 extra_special : 1; // bit 16
            u32 char_special : 1;  // bit 17
            u32 flags_hi : 14;
        };
    };

    nuvec_s position;  // 0x4c
    f32 area_radius;   // 0x58
    nuvec_s area_size; // 0x5c
    f32 f68[3];        // 0x68
    u8 pad74[0x78 - 0x74];
    u16 w54; // 0x78
    u16 pad56;
    f32 f58[5]; // 0x7c
    f32 f90;
    u8 pad94[0x9c - 0x94];
    f32 fa0; // 0x9c
    u8 pada0[0xb0 - 0xa0];
    GIZFLOCKPOINT *points; // 0xb0
    u16 point_count;       // 0xb4
    u16 padaa;
    SPLINEPOS_s spline_pos; // 0xb8
    f32 fb4;                // 0xd8
    f32 fdc;                // 0xdc
    f32 fb8;                // 0xe0

    union {
        struct {
            nuhspecial_s special; // 0xe4
            f32 anim_speed;       // 0xf0
            f32 anim_time;        // 0xf4
        };

        struct {
            u8 pade4_ec[0x8];
            nuhspecial_s special_ec;
        };
    };

    u16 char_id; // 0xf8
    u8 padfa[0xfc - 0xfa];
    MINIANIMPACKET_s packets[3]; // 0xfc
    f32 f188;                    // 0x168
    f32 f18c;                    // 0x16c
    u8 trigger_type;             // 0x170
    u8 b191;                     // 0x171
    u8 pad172[0x174 - 0x172];
    nuvec_s trigger_offset;   // 0x174
    f32 trigger_radius;       // 0x180
    nuvec_s trigger_size;     // 0x184
    nuvec_s center;           // 0x190
    nuvec_s trigger_position; // 0x19c
    u16 b0 : 1;
    u16 active : 1;    // 0x1a8 bit 1
    u16 triggered : 1; // 0x1a8 bit 2
    u16 finished : 1;  // 0x1a8 bit 3
    u16 b4 : 1;        // 0x1a8 bit 4
    u8 pad1aa[0x1ac - 0x1aa];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
    nugscn_s *scene; // 0x00
    f32 anim_speed;  // 0x04
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
    GIZFLOCK *flocks; // 0x00
    u16 count;        // 0x04
    u16 pad6;
    GIZFLOCKCREATURE *creatures; // 0x08
    GIZFLOCK *dyn_flocks;        // 0x0c
    u16 dyn_count;               // 0x10
    u16 pad12;
    GIZFLOCKCREATURE *dyn_creatures; // 0x14
    GIZFLOCKPOINT *points;           // 0x18
    u16 point_count;                 // 0x1c
    u16 pad1e;
    GIZFLOCKPOINT *points_end; // 0x20
    u16 moved_count;           // 0x24
    u16 pad26;
    GIZFLOCKPOINT *points_top; // 0x28
    u16 w2c;                   // 0x2c
    u16 pad2e;
    GIZFLOCKEXTRASCENE extras[2]; // 0x30
    u8 extra_count;               // 0x40
    u8 pad41;
    u16 dyn_flock_cap;    // 0x42
    u16 dyn_creature_cap; // 0x44
    u16 dyn_point_cap;    // 0x46
};

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizflock_sys->count; i++) {
        if (NuStrLen(world->gizflock_sys->flocks[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->gizflock_sys->flocks[i]);
        }
    }
}

// from lb1 gameapi/gizflock_unk.cpp
i32 Unk_0063dc10(i32 a) {
    return a;
}

// from lb1 gameapi/gizflock_unk.cpp
GIZFLOCK *GizFlock_FindByName(const char *name, WORLDINFO_s *world) {
    i32 i;
    for (i = 0; i < world->gizflock_sys->count; i++) {
        if (NuStrICmp(world->gizflock_sys->flocks[i].name, name) == 0) {
            return &world->gizflock_sys->flocks[i];
        }
    }
    for (i = 0; i < world->gizflock_sys->dyn_count; i++) {
        if (NuStrICmp(world->gizflock_sys->dyn_flocks[i].name, name) == 0) {
            return &world->gizflock_sys->dyn_flocks[i];
        }
    }
    return NULL;
}

// from lb1 gameapi/gizflock_unk.cpp
char *GizFlock_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZFLOCK *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZFLOCK *flock = (GIZFLOCK *)gizmo->object;
        if (flock->b0 || b != 0) {
            switch (output) {
                case 0:
                    if (flock->triggered) {
                        return 1;
                    }
                    break;
                case 1:
                    if (flock->b0) {
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

// from lb1 gameapi/gizflock_unk.cpp
char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "Finished";
        case 1:
            return "Started";
    }
    return NULL;
}

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZFLOCK *flock = (GIZFLOCK *)gizmo->object;
        if (active != 0) {
            flock->b0 = 1;
            flock->active = 1;
            flock->triggered = 0;
        } else {
            flock->b0 = 0;
            flock->active = 0;
            flock->triggered = 1;
        }
    }
}

// from lb1 gameapi/gizflock_unk.cpp
nuvec_s *GizFlock_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZFLOCK *)gizmo->object)->position;
    }
    return NULL;
}

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

typedef struct GIZOBSTACLEPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
    u32 a08[1];     // 0x08
} GIZOBSTACLEPROGRESS;

// from lb1 gameapi/unk_005b6c50.cpp
void *GizObstacles_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZOBSTACLEPROGRESS));
}

struct WHIPPERPROGRESS_s {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
    u32 whipped[1]; // 0x08
};
typedef struct WHIPPERPROGRESS_s WHIPPERPROGRESS;

// from lb1 gameapi/unk_00605610.cpp
void Whippers_ClearProgress_0063e3c0(void *world, void *progress_ptr) {
    WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
        progress->whipped[0] = 0;
    }
}

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_StoreProgress(i32 enable, sGizFlockSys *set, u32 *bits) {
    GIZFLOCK *flock;
    i32 i;
    if (bits == NULL) {
        return;
    }
    if (set == NULL) {
        return;
    }
    bits[1] = 0xffffffff;
    bits[0] = 0xffffffff;
    bits[2] = 0;
    if (enable == 0 || set->count == 0) {
        return;
    }
    flock = set->flocks;
    for (i = 0; i < set->count; ++i, ++flock) {
        i32 word = i / 32;
        u32 mask = 1 << (i & 31);
        if (!flock->active) {
            bits[word] &= ~mask;
        }
        if (!flock->b0) {
            bits[word + 1] &= ~mask;
        }
        if (flock->triggered) {
            bits[word + 2] |= mask;
        }
    }
}

void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count, sGizFlockSys *sys);

struct GizFlockAlloc {
    u8 gap0[0xc - 0x0];
    GIZFLOCK *items;
    u16 next;
    u16 pad12;
    GIZFLOCKCREATURE *creatures; // 0x14
    u8 pad18[0x42 - 0x18];
    u16 capacity;
    u16 max_creatures;
};

struct GizFlockAllocOwner {
    u8 gap0[0x47e4 - 0x0];
    GizFlockAlloc *alloc;
};

// from lb1 gameapi/gizflock_unk.cpp
static GIZFLOCKCREATURE *FUN_00640270(GizFlockAllocOwner *owner, u16 *out) {
    GizFlockAlloc *a;
    GIZFLOCKCREATURE *creature;
    i16 remaining;
    i32 i;

    if (owner == NULL || (a = owner->alloc) == NULL) {
        return NULL;
    }
    creature = a->creatures;
    if (creature == NULL) {
        return NULL;
    }
    remaining = a->max_creatures;
    i = a->next;
    if (i > 0) {
        u8 *p = (u8 *)a->items + 0x44;
        do {
            remaining -= *(u16 *)p;
            creature += *(u16 *)p;
            p += 0x1ac;
        } while (--i != 0);
    }
    if (remaining <= 0) {
        goto none;
    }
    if (remaining < *out) {
        *out = remaining;
    }
    return creature;
none:
    return NULL;
}

// from lb1 gameapi/gizflock_unk.cpp
static i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name, f32 *anim_speed) {
    sGizFlockSys *sys;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL) {
        return 0;
    }
    for (i = 0; i < sys->extra_count; i++) {
        nugscn_s *scene = sys->extras[i].scene;
        if (NuSpecialFind(scene, special, name, 1)) {
            *anim_speed = sys->extras[i].anim_speed;
            return 1;
        }
    }
    return 0;
}

extern i32 flock_gizmotype_id;
void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys);
void GizFlock_Draw(void *unused, u8 *sys);
void GizFlock_Activate(GIZMO *gizmo, i32 active);
void *GizObstacles_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);
void GizFlock_ClearProgress(void *world, void *progress_ptr);

struct Rec00667340 {
    char pad0[0x1d0];
    u8 mask;
    char pad1d1[0x1d4 - 0x1d1];
};

struct Set00667340 {
    Rec00667340 *recs;
    u16 count;
};

void GizFlock_StoreProgress(i32 enable, sGizFlockSys *set, u32 *bits);
void GizFlock_Reset(void *world, void *unused, void *progress);
sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world);
i32 GizFlock_Load(void *world_ptr, void *sys_ptr);

// from lb1 gameapi/gizflock_unk.cpp
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.progress_size = 0;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    flock_gizmotype_id = type_id;
    addtype.name = "GizFlock";
    addtype.prefix = "";
    addtype.fns.get_max_gizmos_fn = GizFlock_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizFlock_AddGizmos;
    addtype.fns.early_update_fn = ((void (*)(void *, void *, f32))GizFlock_UpdateAllBoids);
    addtype.fns.draw_fn = ((void (*)(void *, void *, f32))GizFlock_Draw);
    addtype.fns.get_gizmo_name_fn = GizFlock_GetGizmoName;
    addtype.fns.get_output_fn = GizFlock_GetOutput;
    addtype.fns.get_output_name_fn = GizFlock_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizFlock_GetNumOutputs;
    addtype.fns.activate_fn = GizFlock_Activate;
    addtype.fns.get_pos_fn = GizFlock_GetPos;
    addtype.fns.allocate_progress_data_fn = GizObstacles_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizFlock_ClearProgress;
    addtype.fns.store_progress_fn = ((void (*)(void *, void *, void *))GizFlock_StoreProgress);
    addtype.fns.reset_fn = GizFlock_Reset;
    addtype.fns.reserve_buffer_space_fn = ((void *(*)(void *))GizFlock_ReserveBufferSpace);
    addtype.fns.load_fn = GizFlock_Load;
    return &addtype;
}

i32 Unk_InlineUser_006405b0(WORLDINFO_s *world, nuhspecial_s *special, char *name, f32 *anim_speed) {
    return GizFlock_FindExtraSpecial(world, special, name, anim_speed);
}

i32 edSpline_GetNumSplines(WORLDINFO_s *p_);
i32 edSpline_GetSplineType(WORLDINFO_s *p_, i32 i);
extern i32 dat_00ad1fd0;
i32 edSpline_GetSplinePtr(WORLDINFO_s *p_, i32 i);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void GizFlock_CalcSplineLengths(WORLDINFO_s *world);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern i32 (*g_unk00ad68fc)(i32 id);
extern char *(*g_unk00ad6904)(i32 id);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" f32 EdFileReadFloat(void);
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p_, i32 *q);
extern "C" u8 EdFileReadUnsignedChar(void);
static i32 GizFlock_AssignCreatures(WORLDINFO_s *world);
static void GizFlock_SortPoints(sGizFlockSys *sys);

typedef struct sGizFlock_640620 {
    char name[0x10];
    GIZFLOCKCREATURE *creatures;
    u16 creature_count;
    u16 pad16;
    u32 flags_lo : 16;
    u32 extra_special : 1;
    u32 char_special : 1;
    u32 flags_hi : 14;
    nuvec_s position;
    u8 pad28[0x2c - 0x28];
    f32 f2c;
    u8 pad30[0x34 - 0x30];
    f32 f34[4];
    f32 f44[4];
    u16 w54;
    u16 pad56;
    f32 f58[5];
    f32 f6c[5];
    f32 f80;
    u8 pad84[0x90 - 0x84];
    f32 f90;
    nuvec_s v94;
    f32 fa0;
    GIZFLOCKPOINT *points;
    u16 point_count;
    u16 padaa;
    void *pac;
    u8 padb0[0xb4 - 0xb0];
    f32 fb4;
    f32 fb8;
    nuhspecial_s special;
    f32 anim_speed;
    u8 padcc[0xd0 - 0xcc];
    u16 char_id;
    u8 padd2[0x188 - 0xd2];
    f32 f188;
    f32 f18c;
    u8 b190;
    u8 b191;
    u8 pad192[2];
    nuvec_s v194;
    f32 f1a0;
    nuvec_s v1a4;
    nuvec_s v1b0;
    u16 w1bc;
    u8 pad1be[0x1c4 - 0x1be];
    nuvec_s v1c4;
    u16 b0 : 1;
    u16 active : 1;
    u16 triggered : 1;
    u16 finished : 1;
    u16 b4 : 1;
    u8 pad1d2[0x1d4 - 0x1d2];
} sGizFlock_640620;

// from lb1 gameapi/gizflock_unk.cpp
static i32 GizFlock_AssignCreatures(WORLDINFO_s *world) {
    sGizFlockSys *sys;
    GIZFLOCKCREATURE *creature;
    i16 remaining;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL) {
        return 0;
    }
    remaining = world->current_level->max_flock_creatures;
    creature = sys->creatures;
    for (i = 0; i < sys->count; i++) {
        if (remaining <= 0) {
            sys->flocks[i].creatures = NULL;
            sys->flocks[i].creature_count = 0;
        } else {
            GIZFLOCK *flocks = sys->flocks;

            flocks[i].creatures = creature;
            if (sys->flocks[i].creature_count > remaining) {
                sys->flocks[i].creature_count = remaining;
            }
            creature += sys->flocks[i].creature_count;
            remaining -= sys->flocks[i].creature_count;
        }
    }
    return 1;
}

i32 Unk_InlineUser_006401c0(WORLDINFO_s *world) {
    return GizFlock_AssignCreatures(world);
}

// from lb1 gameapi/gizflock_unk.cpp
char *FUN_006402e0(GizFlockAllocOwner *owner, u16 value) {
    GizFlockAlloc *a = owner->alloc;
    GIZFLOCK *item = NULL;
    u16 idx = a->next;
    if (idx < a->capacity) {
        item = a->items + idx;
        GIZFLOCKCREATURE *r = FUN_00640270(owner, &value);
        item->creatures = r;
        if (r == 0) {
            return NULL;
        }
        item->creature_count = value;
        a->next += 1;
    }
    return (char *)item;
}

extern u8 g_unk00ad3221;
extern u8 g_unk00ad3220;
extern u16 g_unk00ad3224;

// from lb1 gameapi/gizflock_unk.cpp
sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world) {
    sGizFlockSys *sys;
    sys = (sGizFlockSys *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x48);
    if (world->current_level->max_flocks > 0) {
        sys->flocks = (GIZFLOCK *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_flocks * 0x1ac);
    }
    if ((u16)world->current_level->max_flock_creatures > 0) {
        sys->creatures =
            (GIZFLOCKCREATURE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, (u16)world->current_level->max_flock_creatures * 0x24);
    }
    i32 points = world->current_level->max_dynamic_flock_antinodes + world->current_level->max_flock_antinodes + g_unk00ad3221;
    if (points != 0) {
        sys->points = (GIZFLOCKPOINT *)GameBufferAlloc(&world->buf104, &world->bufEnd108, points * 0x60);
        sys->points_top = &sys->points[world->current_level->max_flock_antinodes];
    }
    sys->dyn_point_cap = world->current_level->max_dynamic_flock_antinodes + g_unk00ad3221;
    sys->dyn_flock_cap = world->current_level->max_dynamic_flocks + g_unk00ad3220;
    if (sys->dyn_flock_cap != 0) {
        sys->dyn_flocks = (GIZFLOCK *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->dyn_flock_cap * 0x1ac);
    }
    sys->dyn_creature_cap = world->current_level->max_dynamic_flock_creatures + g_unk00ad3224;
    if (sys->dyn_creature_cap != 0) {
        sys->dyn_creatures = (GIZFLOCKCREATURE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->dyn_creature_cap * 0x24);
    }
    sys->count = 0;
    sys->dyn_count = 0;
    sys->point_count = 0;
    sys->w2c = 0;
    world->gizflock_sys = sys;
    return sys;
}

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern u8 g_unk00ad2591;
extern u8 g_unk00ad2590;
extern u16 g_unk00ad2594;

// from lb1 gameapi/gizflock_unk.cpp
static void GizFlock_SortPoints(sGizFlockSys *sys) {
    GIZFLOCKPOINT tmp;
    GIZFLOCKPOINT *last;
    i32 i;
    i32 j;
    i32 k;

    sys->points_end = sys->points_top = &sys->points[sys->point_count];
    last = sys->points_end - 1;
    sys->moved_count = 0;
    for (i = 0; i < sys->point_count; i++) {
        if (sys->points[i].flags & 1) {
            tmp = sys->points[i];
            sys->point_count--;
            for (j = i; j < sys->point_count + sys->moved_count; j++) {
                sys->points[j] = sys->points[j + 1];
            }
            *last = tmp;
            sys->points_end--;
            sys->moved_count++;
            for (k = 0; k < sys->count; k++) {
                if (sys->flocks[k].points > &sys->points[i]) {
                    sys->flocks[k].points--;
                }
            }
            i--;
        }
    }
}

void Unk_InlineUser_006404a0(sGizFlockSys *sys) {
    GizFlock_SortPoints(sys);
}

// from lb1 gameapi/gizflock_unk.cpp
void Unk_00640b90(void) {
}

#include <stdlib.h>

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))
#define GFO(p, T, o) (*(T *)((char *)(p) + (o)))
