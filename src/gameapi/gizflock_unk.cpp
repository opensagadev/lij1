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
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/anim_unk.h"

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include <stdlib.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 flock_gizmotype_id = -1;

void GizFlock_Config_anim_speed(struct nufpar_s *);

struct NUFPCOMJMP {
    char *keyword;
    void (*callback)(struct nufpar_s *parser);
};

NUFPCOMJMP g_unk0093a198[2] = {{"anim_speed", GizFlock_Config_anim_speed}, {0}};

extern u8 g_unk00ad3220;

// from lb1 gameapi/gizflock_unk.cpp
void FUN_0063d750(u8 v) {
    g_unk00ad3220 = v;
}

extern u16 g_unk00ad3224;

// from lb1 gameapi/gizflock_unk.cpp
void SetUnk00ad2594(u16 v) {
    g_unk00ad3224 = v;
}

extern u8 g_unk00ad3221;

// from lb1 gameapi/gizflock_unk.cpp
void SetUnk00ad2590(u8 v) {
    g_unk00ad3221 = v;
}

struct Unk6665f10Inner {
    u8 pad0[0x30 - 0x0];

    struct {
        void *ptr;
        i32 extra;
    } ents[1];

    u8 pad38[0x40 - 0x38];
    u8 count;
    u8 pad41[0x44 - 0x41];
};

struct Unk665f10 {
    u8 pad0[0x47e4 - 0x0];
    Unk6665f10Inner *inner;
};

extern void NuGScnRemove(nugscn_s *p);

// from lb1 gameapi/gizflock_unk.cpp
void FUN_0063d780(Unk665f10 *o) {
    if (o != 0) {
        Unk6665f10Inner *in = o->inner;
        if (in != 0) {
            for (i32 i = 0; i < in->count; i++) {
                if (in->ents[i].ptr != 0) {
                    NuGScnRemove((nugscn_s *)in->ents[i].ptr);
                    in->ents[i].ptr = 0;
                }
            }
        }
    }
}

typedef struct GIZFLOCKEXTRA_s {
    u32 pad0_0;
    f32 anim_speed; // 0x04
} GIZFLOCKEXTRA;

static GIZFLOCKEXTRA *g_unk00ad321c;
extern "C" f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_Config_anim_speed(NUFPAR *parser) {
    g_unk00ad321c->anim_speed = NuFParGetFloat(parser);
}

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
    f32 f74;           // 0x74
    u16 w54;           // 0x78
    u16 pad56;
    f32 f58[5]; // 0x7c
    f32 f90;
    f32 f94;
    f32 f98;
    f32 fa0;               // 0x9c
    f32 at_a0;             // 0xa0
    f32 ones[3];           // 0xa4, GizFlock_Load sets 1.0f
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

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/gizflock_unk.cpp
GIZFLOCK *GizFlock_FindByName(const char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    sGizFlockSys *sys;
    if (wi == NULL || (sys = *(sGizFlockSys **)((char *)wi + 0x47e4)) == NULL) {
        return NULL;
    }
    i32 i;
    for (i = 0; i < sys->count; i++) {
        if (NuStrCmp(sys->flocks[i].name, name) == 0) {
            return &sys->flocks[i];
        }
    }
    for (i = 0; i < sys->dyn_count; i++) {
        if (NuStrCmp(sys->dyn_flocks[i].name, name) == 0) {
            return &sys->dyn_flocks[i];
        }
    }
    return NULL;
}

struct Ent0063da50 {
    char pad0[0x20];
    char name[0x40];
};

struct List0063da50 {
    char pad0[0x18];
    Ent0063da50 *a;
    u16 a_count;
    char pad1e[0x28 - 0x1e];
    Ent0063da50 *b;
    u16 b_count;
};

// from lb1 gameapi/gizflock_unk.cpp
struct sGizFlockAntinode *GizFlock_FindAntinodeByName(char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    List0063da50 *l;
    i32 i;
    if (wi != 0) {
        l = *(List0063da50 **)((char *)wi + 0x47e4);
        if (l != 0) {
            for (i = 0; i < l->a_count; i++) {
                if (NuStrCmp(l->a[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->a[i];
                }
            }
            for (i = 0; i < l->b_count; i++) {
                if (NuStrCmp(l->b[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->b[i];
                }
            }
            return 0;
        }
    }
    return 0;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_ConfigureExtras(WORLDINFO_s *world, const char *config) {
    sGizFlockSys *sys;
    NUFPAR *parser;
    i32 inside;
    char path[0x40];

    if (world == 0) {
        return;
    }
    sys = world->gizflock_sys;
    if (sys == 0 || config == 0) {
        return;
    }
    parser = NuFParCreateMem("flock_extras", (char *)config, 0xffff);
    if (parser == 0) {
        return;
    }
    inside = 0;
    NuFParPushCom(parser, g_unk0093a198);
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser) == 0) {
            continue;
        }
        g_unk00ad321c = (GIZFLOCKEXTRA *)&sys->extras[sys->extra_count].scene;
        if (inside) {
            if (NuStrICmp(parser->word_buf, "flock_extra_end") == 0) {
                inside = 0;
                ++sys->extra_count;
                if (sys->extra_count >= 2) {
                    break;
                }
            } else if (NuStrICmp(parser->word_buf, "name") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuStrCpy(path, "stuff\\extras\\");
                    NuStrCat(path, parser->word_buf);
                    NuStrCat(path, ".gsc");
                    world->buf104.addr = (world->buf104.addr + 3) & ~3;
                    *(nugscn_s **)g_unk00ad321c = NuGScnRead(&world->buf104, world->bufEnd108, path);
                }
            } else {
                NuFParInterpretWord(parser);
            }
        } else if (NuStrICmp(parser->word_buf, "flock_extra_start") == 0) {
            inside = 1;
            GIZFLOCKEXTRA *e = g_unk00ad321c;
            e->anim_speed = 0.0f;
            (*(u32 *)((u8 *)e + 0x0)) = 0;
        }
    }
    NuFParDestroy(parser);
}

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

extern "C" void InitSplinePosition(SPLINEPOS_s *position, struct nugspline_s *spline, f32 distance, i32 looping);
extern "C" f32 NuRandFloat(void);
extern "C" f32 GameShadow(struct GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern "C" i32 editor_active;
extern i16 g_unk00934b44;
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))

// from lb1 gameapi/gizflock_unk.cpp
void FUN_0063dde0(GIZFLOCK *flock) {
    f32 rx;
    f32 ry;
    f32 rz;
    nuvec_s v;
    nuvec_s sum;
    i32 i;
    i32 j;
    i32 pass;

    if (flock->flags & 4) {
        rx = ry = rz = flock->area_radius;
    } else if (flock->flags & 8) {
        rx = flock->area_size.x;
        ry = flock->area_size.y;
        rz = flock->area_size.z;
    }
    if (editor_active == 0 && flock->spline_pos.spline != NULL) {
        InitSplinePosition(&flock->spline_pos, flock->spline_pos.spline, 0.0f, (flock->flags >> 7) & 1);
        flock->fdc = 0.0f;
        flock->center = flock->spline_pos.position;
    } else {
        flock->center = flock->position;
    }
    for (i = 0; i < flock->creature_count; i++) {
        v.x = (NuRandFloat() * 2.0 - 1.0) * rx;
        v.y = (NuRandFloat() * 2.0 - 1.0) * ry;
        v.z = (NuRandFloat() * 2.0 - 1.0) * rz;
        if (!(flock->flags & 2) || (flock->flags & 0x40000)) {
            v.y = 0.0f;
        }
        NUVEC *pos = &flock->creatures[i].pos;
        *pos = v;
        v.x = NuRandFloat() * 2.0 - 1.0;
        v.y = NuRandFloat() * 2.0 - 1.0;
        v.z = NuRandFloat() * 2.0 - 1.0;
        if (!(flock->flags & 2)) {
            v.y = 0.0f;
        } else if (flock->flags & 0x40000) {
            if (v.y < 0.0f) {
                v.y = -v.y;
            }
            if (v.y < 0.3f) {
                v.y = 0.3f;
            }
        }
        NuVecNorm(&flock->creatures[i].dir, &v);
        flock->creatures[i].turn = 0.0f;
        flock->creatures[i].climb = 0.0f;
    }
    pass = 8;
    while (pass != 0) {
        pass--;
        for (i = 0; i < flock->creature_count; i++) {
            sum.z = 0.0f;
            sum.y = 0.0f;
            sum.x = 0.0f;
            for (j = 0; j < flock->creature_count; j++) {
                NuVecSub(&v, &flock->creatures[i].pos, &flock->creatures[j].pos);
                if (NuVecMagSqr(&v) < 0.15f * 0.15f) {
                    NuVecAdd(&sum, &sum, &v);
                }
            }
            NuVecAdd(&flock->creatures[i].pos, &flock->creatures[i].pos, &sum);
        }
    }
    for (i = 0; i < flock->creature_count; i++) {
        NuVecAdd(&flock->creatures[i].pos, &flock->creatures[i].pos, &flock->center);
    }
    if (flock->flags & 0x80000) {
        for (i = 0; i < flock->creature_count; i++) {
            flock->creatures[i].pos.y = GameShadow(NULL, &flock->creatures[i].pos, 1.0f, -1);
        }
    }
    flock->triggered = 0;
    flock->b0 = (flock->trigger_type == 0);
    flock->active = !((flock->flags >> 15) & 1);
    flock->finished = (flock->trigger_type == 2 || flock->trigger_type == 3 || flock->trigger_type == 4 || flock->trigger_type == 5);
    NuVecAdd(&flock->trigger_position, &flock->position, &flock->trigger_offset);
    if (flock->trigger_type == 4 || flock->trigger_type == 5) {
        flock->trigger_radius = FLOCK_MAX(flock->trigger_size.x, FLOCK_MAX(flock->trigger_size.y, flock->trigger_size.z));
    }
    flock->anim_time = 0.0f;
    if (flock->flags & 0x20000) {
        for (i = 0; i < 3; i++) {
            ResetMiniAnimPacket(&flock->packets[i], g_unk00934b44);
        }
    }
}

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_Reset(void *world, void *data, void *progress_ptr) {
    sGizFlockSys *sys = (sGizFlockSys *)data;
    u32 *progress = (u32 *)progress_ptr;
    i32 i;
    if (world == NULL || sys == NULL) {
        return;
    }
    if (sys->count != 0) {
        GIZFLOCK *flock = sys->flocks;
        for (i = 0; i < sys->count; i++, flock++) {
            if (progress != NULL && i < 16) {
                i32 word = i / 32;
                flock->active = (progress[word] & (1 << (i & 31))) != 0;
                flock->b0 = (progress[word + 1] & (1 << (i & 31))) != 0;
                flock->triggered = (progress[word + 2] & (1 << (i & 31))) != 0;
            }
        }
    }
    for (i = 0; i < sys->count; i++) {
        FUN_0063dde0(&sys->flocks[i]);
    }
    for (i = 0; i < sys->dyn_count; i++) {
        FUN_0063dde0(&sys->dyn_flocks[i]);
    }
    for (i = 0; i < sys->point_count; i++) {
        sys->points[i].flags &= ~4;
        if (sys->points[i].flags & 2) {
            sys->points[i].flags |= 4;
        }
    }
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

struct Blk8 {
    f32 blend; // 0x00
    i32 f4;
    i32 frame;      // 0x08
    i32 next_frame; // 0x0c
    i32 red;        // 0x10
    i32 green;      // 0x14
    i32 blue;       // 0x18
    i32 alpha;      // 0x1c
};

struct APICHARSYS_s {
    u8 pad0[0x18];
    CHARACTERMODEL_s *models;        // 0x18
    i16 *playermodelids;             // 0x1c
    struct CHARACTERDATA *char_data; // 0x20
};

struct CHARACTERGAMEDATA_s {
    u8 pad0[0x110];
    u32 layer_mask_low; // 0x110
};

struct CHARACTERDATA {
    u8 pad0[0x24];
    CHARACTERGAMEDATA_s *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

extern "C" nuvec_s v001;
extern "C" APICHARSYS_s *apicharsys;
extern i16 g_unk00934bc8;
extern "C" f32 FRAMETIME;
i32 SetRndrBlock(Blk8 *src, i32 value);
extern "C" f32 NuAnimEndFrame(void *animation_data);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model, MINIANIMPACKET_s *mini_packet, f32 frame_step, f32 movement_speed, f32 blend_step);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);
extern "C" i32 GameDrawCharacterModel(CHARACTERMODEL_s *model, ANIMPACKET_s *packet, numtx_s *mtx, numtx_s *a, numtx_s *b,
                                      numtx_s *locators, GameObject_s *object, u32 layers, void *d);
extern "C" f32 NuVecDot(nuvec_s *a, nuvec_s *b);
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *mtx);

extern "C" nuvec_s v010;
extern "C" void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);

struct Danger00ad2e98 {
    u16 type;     // 0x00, 1 = something the flock swims towards
    nuvec_s pos;  // 0x04
    f32 radius;   // 0x10
    f32 range;    // 0x14
    f32 strength; // 0x18
};

static Danger00ad2e98 g_unk00ad2e98[32];
static u32 g_unk00ad3218;

static inline f32 FlockFabs(f32 f) {
    f32 result;
    *(i32 *)&result = *(i32 *)&f & 0x7fffffff;
    return result;
}

// Moves every creature of a flock: wander, keep together, line up, keep apart,
// avoid the characters and the antinodes, stay inside the area.
static void FUN_0063e480(sGizFlockSys *sys, GIZFLOCK *flock) {
    nuvec_s v;
    f32 t;
    nuvec_s side;
    nuvec_s steer;
    f32 range;
    f32 distance;
    f32 margin;
    nuvec_s next;
    f32 area_radius;
    nuvec_s avoid;
    nuvec_s area_size;
    nuvec_s depth;
    nuvec_s right;
    u32 i;
    u32 j;
    u32 near_count;

    if (flock->spline_pos.spline != NULL) {
        MoveSplinePosition(&flock->spline_pos, flock->fb4 * FRAMETIME);
        if (flock->flags & 0x10) {
            NuVecSub(&v, &flock->spline_pos.position, &flock->center);
            for (j = 0; j < flock->creature_count; j++) {
                NuVecAdd(&flock->creatures[j].pos, &flock->creatures[j].pos, &v);
            }
        }
        flock->center = flock->spline_pos.position;
        area_radius = (flock->area_radius * flock->fb8 - flock->area_radius) * flock->spline_pos.along + flock->area_radius;
        area_size.x = (flock->area_size.x * flock->fb8 - flock->area_size.x) * flock->spline_pos.along + flock->area_size.x;
        area_size.y = (flock->area_size.y * flock->fb8 - flock->area_size.y) * flock->spline_pos.along + flock->area_size.y;
        area_size.z = (flock->area_size.z * flock->fb8 - flock->area_size.z) * flock->spline_pos.along + flock->area_size.z;
        margin = (flock->fa0 * flock->fb8 - flock->fa0) * flock->spline_pos.along + flock->fa0;
        if (!(flock->flags & 0x40) && flock->spline_pos.along >= 1.0f) {
            flock->b0 = 0;
            flock->active = 0;
            flock->triggered = 1;
        }
    } else {
        area_radius = flock->area_radius;
        area_size = flock->area_size;
        margin = flock->fa0;
    }
    for (i = 0; i < flock->creature_count; i++) {
        NuVecZeroInline(&steer.x);
        NuVecZeroInline(&avoid.x);
        NuVecCross(&right, &flock->creatures[i].dir, &v010);
        flock->creatures[i].turn += (NuRandFloat() - 0.5) * flock->f68[0] * FRAMETIME;
        if (flock->creatures[i].turn < -flock->f68[1]) {
            flock->creatures[i].turn = -flock->f68[1];
        } else if (flock->creatures[i].turn > flock->f68[1]) {
            flock->creatures[i].turn = flock->f68[1];
        }
        NuVecScale(&v, &right, flock->creatures[i].turn);
        NuVecAdd(&steer, &steer, &v);
        flock->creatures[i].turn *= 0.9f;
        if (flock->flags & 2) {
            flock->creatures[i].climb += (NuRandFloat() - 0.5) * flock->f68[2] * FRAMETIME;
            if (flock->creatures[i].climb < -flock->f74) {
                flock->creatures[i].climb = -flock->f74;
            } else if (flock->creatures[i].climb > flock->f74) {
                flock->creatures[i].climb = flock->f74;
            }
            NuVecScale(&v, &v010, flock->creatures[i].climb);
            NuVecAdd(&steer, &steer, &v);
            flock->creatures[i].climb *= 0.9f;
        }
        if (flock->flags & 1) {
            for (j = 0; j < flock->creature_count; j++) {
                NuVecSub(&v, &flock->creatures[j].pos, &flock->creatures[i].pos);
                flock->creatures[j].angle = NuVecMagSqr(&v);
            }
            NuVecZeroInline(&v.x);
            near_count = 0;
            range = flock->f58[1] * flock->f58[1];
            for (j = 0; j < flock->creature_count; j++) {
                if (j != i && flock->creatures[j].angle < range) {
                    NuVecAdd(&v, &v, &flock->creatures[j].pos);
                    near_count++;
                }
            }
            if (near_count != 0) {
                NuVecScale(&v, &v, 1.0f / near_count);
                NuVecSub(&v, &v, &flock->creatures[i].pos);
                if (near_count > flock->w54) {
                    NuVecScale(&v, &v, -flock->ones[0] * flock->f58[0]);
                } else {
                    NuVecScale(&v, &v, flock->ones[0] * flock->f58[0]);
                }
                NuVecAdd(&steer, &steer, &v);
            }
            NuVecZeroInline(&v.x);
            near_count = 0;
            range = flock->f58[4] * flock->f58[4];
            for (j = 0; j < flock->creature_count; j++) {
                if (j != i && flock->creatures[j].angle < range) {
                    NuVecAdd(&v, &v, &flock->creatures[j].dir);
                    near_count++;
                }
            }
            if (near_count != 0) {
                NuVecScale(&v, &v, 1.0f / near_count);
                NuVecSub(&v, &v, &flock->creatures[i].dir);
                if (near_count > flock->w54) {
                    NuVecScale(&v, &v, -flock->ones[2] * flock->f58[3] * 4.0);
                } else {
                    NuVecScale(&v, &v, flock->ones[2] * flock->f58[3] * 4.0);
                }
                NuVecAdd(&steer, &steer, &v);
            }
            NuVecZeroInline(&v.x);
            range = flock->f58[2] * flock->f58[2];
            for (j = 0; j < flock->creature_count; j++) {
                if (j != i && flock->creatures[j].angle < range) {
                    NuVecSub(&side, &flock->creatures[j].pos, &flock->creatures[i].pos);
                    NuVecSub(&v, &v, &side);
                }
            }
            NuVecScale(&avoid, &v, flock->ones[1]);
        }
        NuVecAdd(&v, &flock->creatures[i].dir, &steer);
        NuVecAdd(&v, &v, &avoid);
        NuVecScale(&v, &v, FRAMETIME);
        NuVecAdd(&next, &flock->creatures[i].pos, &v);
        for (j = 0; j < g_unk00ad3218; j++) {
            NuVecSub(&v, &g_unk00ad2e98[j].pos, &next);
            NuVecAdd(&side, &flock->creatures[i].dir, &steer);
            if (NuVecDot(&side, &v) >= 0.0f) {
                t = NuVecMagSqr(&v);
                range = g_unk00ad2e98[j].range + g_unk00ad2e98[j].radius;
                if (t < range * range) {
                    t = (range - NuFsqrt(t)) / g_unk00ad2e98[j].range;
                    if (t <= 1.0f) {
                        NuVecScale(&side, &v, g_unk00ad2e98[j].strength);
                        NuVecScale(&side, &side, -t);
                        NuVecAdd(&steer, &steer, &side);
                        NuVecNorm(&v, &v);
                        NuVecCross(&side, &v, &v010);
                        if (NuVecDot(&v, &side) >= 0.0f) {
                            NuVecNeg(&side, &side);
                        }
                        NuVecAdd(&steer, &steer, &side);
                    } else {
                        NuVecScale(&v, &flock->creatures[i].dir, -2.0f);
                        NuVecAdd(&steer, &steer, &v);
                    }
                    NuVecScale(&v, &steer, FRAMETIME);
                    NuVecAdd(&next, &next, &v);
                }
            }
        }
        GIZFLOCKPOINT *point = flock->points;
        for (j = 0; j < (u32)(flock->point_count + sys->moved_count + sys->w2c); j++, point++) {
            if (j == flock->point_count) {
                point = sys->points_end;
            }
            if (point->flags & 4) {
                NuVecSub(&v, &point->pos, &next);
                NuVecAdd(&side, &flock->creatures[i].dir, &steer);
                if (NuVecDot(&side, &v) >= 0.0f) {
                    t = NuVecMagSqr(&v);
                    if (point->type == 0) {
                        range = point->f18 + flock->fa0;
                        if (t < range * range) {
                            t = (range - NuFsqrt(t)) / flock->fa0;
                            if (t <= 1.0f) {
                                NuVecScale(&side, &v, -t);
                                NuVecAdd(&steer, &steer, &side);
                                NuVecNorm(&v, &v);
                                NuVecCross(&side, &v, &v010);
                                if (NuVecDot(&v, &side) >= 0.0f) {
                                    NuVecNeg(&side, &side);
                                }
                                NuVecAdd(&steer, &steer, &side);
                            } else {
                                NuVecScale(&v, &flock->creatures[i].dir, -2.0f);
                                NuVecAdd(&steer, &steer, &v);
                            }
                            NuVecScale(&v, &steer, FRAMETIME);
                            NuVecAdd(&next, &next, &v);
                        }
                    } else {
                        side.x = side.y = side.z = flock->fa0;
                        NuVecAdd(&side, &side, &point->v0c);
                        range = side.x * side.x + side.y * side.y + side.z * side.z;
                        if (t < range) {
                            depth.x = FlockFabs(v.x) - side.x;
                            depth.y = FlockFabs(v.y) - side.y;
                            depth.z = FlockFabs(v.z) - side.z;
                            if (depth.x < 0.0f && depth.z < 0.0f && (!(flock->flags & 2) || depth.y < 0.0f)) {
                                t = 0.0f;
                                if ((v.x < 0.0f && flock->creatures[i].dir.x < 0.0f) || (v.x > 0.0f && flock->creatures[i].dir.x > 0.0f)) {
                                    t = -depth.x / flock->fa0;
                                    steer.x -= flock->creatures[i].dir.x * t;
                                }
                                if ((v.z < 0.0f && flock->creatures[i].dir.z < 0.0f) || (v.z > 0.0f && flock->creatures[i].dir.z > 0.0f)) {
                                    f32 push = -depth.z / flock->fa0;
                                    steer.z -= flock->creatures[i].dir.z * push;
                                    if (push > t) {
                                        t = push;
                                    }
                                }
                                if (flock->flags & 2) {
                                    if ((v.y < 0.0f && flock->creatures[i].dir.y < 0.0f) ||
                                        (v.y > 0.0f && flock->creatures[i].dir.y > 0.0f)) {
                                        f32 push = -depth.y / flock->fa0;
                                        steer.y -= flock->creatures[i].dir.y * push;
                                        if (push > t) {
                                            t = push;
                                        }
                                    }
                                }
                                if (t > 0.0f) {
                                    NuVecNorm(&v, &v);
                                    NuVecCross(&side, &v, &v010);
                                    if (NuVecDot(&v, &side) >= 0.0f) {
                                        NuVecNeg(&side, &side);
                                    }
                                    NuVecAdd(&steer, &steer, &side);
                                }
                                NuVecScale(&side, &steer, FRAMETIME);
                                NuVecAdd(&next, &next, &side);
                            }
                        }
                    }
                }
            }
        }
        if (NuVecDot(&flock->creatures[i].dir, &steer) >= 0.0f) {
            distance = NuVecMagSqr(&steer);
            range = flock->f98 * FRAMETIME;
            if (distance > range * range) {
                NuVecScale(&steer, &steer, range / NuFsqrt(distance));
            }
        }
        NuVecAdd(&flock->creatures[i].dir, &flock->creatures[i].dir, &steer);
        distance = NuVecMagSqr(&flock->creatures[i].dir);
        if (distance > flock->f94 * flock->f94) {
            NuVecScale(&flock->creatures[i].dir, &flock->creatures[i].dir, flock->f94 / NuFsqrt(distance));
        } else if (distance < flock->f90 * flock->f90) {
            NuVecScale(&flock->creatures[i].dir, &flock->creatures[i].dir, flock->f90 / NuFsqrt(distance));
        }
        NuVecAdd(&v, &flock->creatures[i].dir, &avoid);
        NuVecScale(&v, &v, FRAMETIME);
        NuVecAdd(&next, &flock->creatures[i].pos, &v);
        NuVecZeroInline(&steer.x);
        NuVecSub(&v, &flock->center, &next);
        NuVecScale(&v, &v, flock->at_a0);
        NuVecAdd(&steer, &steer, &v);
        NuVecAdd(&flock->creatures[i].dir, &flock->creatures[i].dir, &steer);
        if (!(flock->flags & 0x4000)) {
            if (flock->flags & 4) {
                NuVecSub(&v, &flock->center, &next);
                t = NuVecMagSqr(&v);
                range = area_radius - margin;
                if (t > range * range) {
                    t = (range - NuFsqrt(t)) / margin;
                    if (t <= 1.0f) {
                        NuVecScale(&side, &v, -t);
                        NuVecAdd(&steer, &steer, &side);
                        NuVecCross(&side, &flock->creatures[i].dir, &v010);
                        if (NuVecDot(&v, &side) < 0.0f) {
                            NuVecNeg(&side, &side);
                        }
                        NuVecAdd(&steer, &steer, &side);
                    } else {
                        NuVecScale(&v, &flock->creatures[i].dir, -2.0f);
                        NuVecAdd(&steer, &steer, &v);
                    }
                }
            } else if (flock->flags & 8) {
                side.x = side.y = side.z = -margin;
                NuVecAdd(&side, &side, &area_size);
                NuVecSub(&v, &flock->center, &side);
                NuVecAdd(&side, &side, &flock->center);
                if (flock->creatures[i].dir.x < 0.0f && next.x < v.x) {
                    distance = (v.x - next.x) / margin;
                    flock->creatures[i].dir.x = flock->creatures[i].dir.x * distance * -1.0;
                    next.x += flock->creatures[i].dir.x * FRAMETIME;
                } else if (flock->creatures[i].dir.x >= 0.0f && next.x > side.x) {
                    distance = (next.x - side.x) / margin;
                    flock->creatures[i].dir.x = flock->creatures[i].dir.x * distance * -1.0;
                    next.x += flock->creatures[i].dir.x * FRAMETIME;
                }
                if (flock->creatures[i].dir.z < 0.0f && next.z < v.z) {
                    distance = (v.z - next.z) / margin;
                    flock->creatures[i].dir.z = flock->creatures[i].dir.z * distance * -1.0;
                    next.z += flock->creatures[i].dir.z * FRAMETIME;
                } else if (flock->creatures[i].dir.z >= 0.0f && next.z > side.z) {
                    distance = (next.z - side.z) / margin;
                    flock->creatures[i].dir.z = flock->creatures[i].dir.z * distance * -1.0;
                    next.z += flock->creatures[i].dir.z * FRAMETIME;
                }
                if (flock->flags & 2) {
                    if (flock->creatures[i].dir.y < 0.0f && next.y < v.y) {
                        distance = (v.y - next.y) / margin;
                        flock->creatures[i].dir.y = flock->creatures[i].dir.y * distance * -1.0;
                    } else if (flock->creatures[i].dir.y >= 0.0f && next.y > side.y) {
                        distance = (next.y - side.y) / margin;
                        flock->creatures[i].dir.y = flock->creatures[i].dir.y * distance * -1.0;
                    }
                }
            }
        }
        if (!(flock->flags & 2)) {
            flock->creatures[i].dir.y = steer.y = 0.0f;
            flock->creatures[i].pos.y = flock->center.y;
        }
        NuVecAdd(&v, &flock->creatures[i].dir, &avoid);
        NuVecScale(&v, &v, FRAMETIME);
        NuVecAdd(&flock->creatures[i].pos, &flock->creatures[i].pos, &v);
    }
}

static i16 NuACos(f32 cosine) {
    return 0x4000 - NuASin(cosine);
}

static void GizFlock_SetCreatureMtx(numtx_s *mtx, nuvec_s *position, nuvec_s *direction) {
    i32 angle = NuACos(NuVecDot(direction, &v001));
    if (direction->x < 0.0f) {
        angle = 0x10000 - angle;
    }
    NuMtxSetRotationY(mtx, angle + 0x8000);
    mtx->m30 = position->x;
    mtx->m31 = position->y;
    mtx->m32 = position->z;
}

// from lb1 gameapi/gizflock_unk.cpp
void FUN_0063f950(GIZFLOCK *flock) {
    Blk8 block;
    nuvec_s direction;
    numtx_s mtx;
    ANIMPACKET_s full;
    f32 step;
    f32 time;
    i32 i;
    i32 index;
    i32 per;
    i32 frame;
    if (flock->flags & 0x10000) {
        memset(&block, 0, sizeof(block));
        frame = (i32)flock->anim_time;
        block.blend = 1.0f - (flock->anim_time - frame);
        block.frame = frame;
        frame++;
        if (frame >= 8) {
            frame = 0;
        }
        block.next_frame = frame;
        flock->anim_time = flock->anim_speed * FRAMETIME + flock->anim_time;
        if (flock->anim_time >= 8.0f) {
            flock->anim_time = 0.0f;
        }
        block.red = block.green = block.blue = 0x80;
        block.alpha = 0x20;
        SetRndrBlock(&block, 1);
    } else if (flock->flags & 0x20000) {
        if ((i16)flock->char_id >= 0) {
            if (flock->b0) {
                if (flock->packets[0].requested_animation_id != g_unk00934bc8) {
                    step = NuAnimEndFrame(apicharsys->models[apicharsys->playermodelids[(i16)flock->char_id]].model_data_b[g_unk00934bc8]) /
                           4.0;
                    time = 0.0f;
                    for (i = 0; i < 3; i++) {
                        flock->packets[i].requested_animation_id = g_unk00934bc8;
                        ResetMiniAnimPacket(&flock->packets[i], g_unk00934bc8);
                        flock->packets[i].previous_time = time;
                        flock->packets[i].current_time = time;
                        time = time + step;
                    }
                }
            } else if (flock->packets[0].requested_animation_id != g_unk00934b44) {
                step =
                    NuAnimEndFrame(apicharsys->models[apicharsys->playermodelids[(i16)flock->char_id]].model_data_b[g_unk00934b44]) / 4.0;
                time = 0.0f;
                for (i = 0; i < 3; i++) {
                    flock->packets[i].requested_animation_id = g_unk00934b44;
                    ResetMiniAnimPacket(&flock->packets[i], g_unk00934b44);
                    flock->packets[i].previous_time = time;
                    flock->packets[i].current_time = time;
                    time = time + step;
                }
            }
        }
    }
    if ((flock->flags & 0x20000) && (i16)flock->char_id >= 0) {
        per = (i32)flock->creature_count / 3;
        index = 0;
        UpdateMiniAnimPacket(&apicharsys->models[apicharsys->playermodelids[(i16)flock->char_id]], &flock->packets[0], FRAMETIME * 30.0,
                             1.0f, FRAMETIME);
        AnimPacket_MiniToFull(&flock->packets[0], &full);
        for (i = 0; i < flock->creature_count; i++) {
            NuVecNorm(&direction, &flock->creatures[i].dir);
            GizFlock_SetCreatureMtx(&mtx, &flock->creatures[i].pos, &direction);
            GameDrawCharacterModel(&apicharsys->models[apicharsys->playermodelids[(i16)flock->char_id]], &full, &mtx, 0, 0, 0, 0,
                                   apicharsys->char_data[(i16)flock->char_id].game_character->layer_mask_low, 0);
            if (--per == 0) {
                index++;
                per = (i32)flock->creature_count / 3;
                if (index < 3) {
                    UpdateMiniAnimPacket(&apicharsys->models[apicharsys->playermodelids[(i16)flock->char_id]], &flock->packets[index],
                                         FRAMETIME * 30.0, 1.0f, FRAMETIME);
                    AnimPacket_MiniToFull(&flock->packets[index], &full);
                }
            }
        }
    } else {
        for (i = 0; i < flock->creature_count; i++) {
            NuVecNorm(&direction, &flock->creatures[i].dir);
            GizFlock_SetCreatureMtx(&mtx, &flock->creatures[i].pos, &direction);
            NuSpecialDrawAt(&flock->special, &mtx);
        }
    }
}

static void FUN_0063fe20(sGizFlockSys *sys, GIZFLOCK *flocks, u16 count) {
    i32 j;
    if (flocks == NULL) {
        return;
    }
    for (i32 i = 0; i < count; i++) {
        GIZFLOCK *flock = &flocks[i];
        if (!flock->b0 && !flock->triggered) {
            if (flock->finished) {
                for (j = 0; j < HIGHGAMEOBJECT; j++) {
                    if (!(Obj[j].flags1fc & 0x1000) || Obj[j].b257 != 0) {
                        continue;
                    }
                    if ((flocks[i].b191 & 1) && Obj[j].b24c == -1) {
                        continue;
                    }
                    if ((flocks[i].b191 & 2) && !(Obj[j].flags1f8 & 1)) {
                        continue;
                    }
                    if ((flocks[i].b191 & 4) && !(Obj[j].p54->model_flags & 0x2000)) {
                        continue;
                    }
                    f32 distance = NuVecDistSqr(&Obj[j].v80, &flocks[i].trigger_position, NULL);
                    if (distance < flocks[i].trigger_radius * flocks[i].trigger_radius) {
                        if (flocks[i].trigger_type == 4 || flocks[i].trigger_type == 5) {
                            if (Obj[j].v80.x < flocks[i].trigger_position.x - flocks[i].trigger_size.x ||
                                Obj[j].v80.x > flocks[i].trigger_position.x + flocks[i].trigger_size.x ||
                                Obj[j].v80.z < flocks[i].trigger_position.z - flocks[i].trigger_size.z ||
                                Obj[j].v80.z > flocks[i].trigger_size.z + flocks[i].trigger_position.z ||
                                Obj[j].v80.y < flocks[i].trigger_position.y - flocks[i].trigger_size.y ||
                                Obj[j].v80.y > flocks[i].trigger_size.y + flocks[i].trigger_position.y) {
                                continue;
                            }
                        }
                        flocks[i].b0 = 1;
                        flocks[i].active = 1;
                        break;
                    }
                }
            }
        } else {
            g_unk00ad3218 = 0;
            for (j = 0; j < HIGHGAMEOBJECT; j++) {
                if ((Obj[j].flags1fc & 0x1000) && Obj[j].b257 == 0) {
                    g_unk00ad2e98[g_unk00ad3218].type = 0;
                    g_unk00ad2e98[g_unk00ad3218].pos = Obj[j].v80;
                    if (!(flocks[i].flags & 2)) {
                        g_unk00ad2e98[j].pos.y = flocks[i].position.y;
                    }
                    g_unk00ad2e98[g_unk00ad3218].radius = Obj[j].collision_height;
                    g_unk00ad2e98[g_unk00ad3218].range = 0.3f;
                    if (Obj[j].flags1f8 & 1) {
                        if (flocks[i].flags & 0x800) {
                            g_unk00ad2e98[g_unk00ad3218].type = 0;
                            g_unk00ad2e98[g_unk00ad3218].range = g_unk00ad2e98[g_unk00ad3218].range + flocks[i].f188;
                            g_unk00ad2e98[g_unk00ad3218].strength = flocks[i].f188 + 1.0f;
                        } else if (flocks[i].flags & 0x2000) {
                            g_unk00ad2e98[g_unk00ad3218].type = 1;
                            g_unk00ad2e98[g_unk00ad3218].range = g_unk00ad2e98[g_unk00ad3218].range + flocks[i].f18c;
                            g_unk00ad2e98[g_unk00ad3218].strength = -(flocks[i].f18c + 1.0f);
                        }
                    } else {
                        if (flocks[i].flags & 0x400) {
                            g_unk00ad2e98[g_unk00ad3218].type = 0;
                            g_unk00ad2e98[g_unk00ad3218].range = g_unk00ad2e98[g_unk00ad3218].range + flocks[i].f188;
                            g_unk00ad2e98[g_unk00ad3218].strength = flocks[i].f188 + 1.0f;
                        } else if (flocks[i].flags & 0x1000) {
                            g_unk00ad2e98[g_unk00ad3218].type = 1;
                            g_unk00ad2e98[g_unk00ad3218].range = g_unk00ad2e98[g_unk00ad3218].range + flocks[i].f18c;
                            g_unk00ad2e98[g_unk00ad3218].strength = -(flocks[i].f18c + 1.0f);
                        }
                    }
                    g_unk00ad3218++;
                }
            }
            FUN_0063e480(sys, &flocks[i]);
        }
    }
}

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys) {
    if (sys->count != 0) {
        FUN_0063fe20(sys, sys->flocks, sys->count);
    }
    if (sys->dyn_count != 0) {
        FUN_0063fe20(sys, sys->dyn_flocks, sys->dyn_count);
    }
    sys->w2c = 0;
}

void GizFlock_Draw(void *unused, u8 *data) {
    sGizFlockSys *sys = (sGizFlockSys *)data;
    i32 i;
    i32 j;
    for (i = 0; i < sys->count; i++) {
        if (sys->flocks[i].active) {
            FUN_0063f950(&sys->flocks[i]);
        }
    }
    for (j = 0; j < sys->dyn_count; j++) {
        if (sys->dyn_flocks[j].active) {
            FUN_0063f950(&sys->dyn_flocks[j]);
        }
    }
}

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

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
static i32 GizFlock_AssignCreatures(WORLDINFO_s *world);
static void GizFlock_SortPoints(sGizFlockSys *sys);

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

extern "C" void EdFileRead(void *buf, i32 len);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
extern i32 (*LevelCharacterGlobalIDFn)(i32 id);
extern char *(*g_lb1x_ad6_904)(i32 id);

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    sGizFlockSys *sys = (sGizFlockSys *)sys_ptr;
    char name[0x100];
    GIZFLOCK *flock;
    i32 version;
    i32 i;
    i32 j;
    i32 n;
    GIZFLOCKPOINT *point;

    if (sys->count == 0) {
        version = EdFileReadInt();
        sys->count = EdFileReadShort();
        point = sys->points;
        flock = sys->flocks;
        for (i = 0; i < sys->count; i++, flock++) {
            n = EdFileReadChar();
            if (n != 0) {
                EdFileRead(flock->name, n);
                ((u32 *)flock->name)[n] = 0;
            }
            n = EdFileReadChar();
            memset(&flock->special, 0, sizeof(flock->special));
            if (n != 0) {
                EdFileRead(name, n);
                name[n] = 0;
                if (GizFlock_FindExtraSpecial(world, &flock->special, name, &flock->anim_speed)) {
                    flock->char_special = 0;
                    flock->extra_special = 1;
                } else if (LevelCharacterGlobalIDFn != NULL && g_lb1x_ad6_904 != NULL) {
                    i32 id;
                    for (j = 0; (id = LevelCharacterGlobalIDFn(j)) != -1; j++) {
                        if (NuStrCmp(name, g_lb1x_ad6_904(id)) == 0) {
                            flock->char_id = id;
                            flock->extra_special = 0;
                            flock->char_special = 1;
                            break;
                        }
                    }
                }
            }
            flock->creature_count = EdFileReadShort();
            if (version >= 3) {
                flock->flags = EdFileReadUnsignedInt();
            } else {
                flock->flags = EdFileReadShort();
            }
            EdFileReadNuVec(&flock->position);
            flock->f68[0] = EdFileReadFloat();
            flock->f68[1] = EdFileReadFloat();
            flock->f68[2] = EdFileReadFloat();
            flock->f74 = EdFileReadFloat();
            flock->w54 = EdFileReadShort();
            flock->f58[0] = EdFileReadFloat();
            flock->f58[1] = EdFileReadFloat();
            flock->f58[2] = EdFileReadFloat();
            flock->f58[3] = EdFileReadFloat();
            flock->f58[4] = EdFileReadFloat();
            flock->f90 = EdFileReadFloat();
            flock->f94 = EdFileReadFloat();
            flock->f98 = EdFileReadFloat();
            flock->area_radius = EdFileReadFloat();
            EdFileReadNuVec(&flock->area_size);
            flock->fa0 = EdFileReadFloat();
            flock->at_a0 = EdFileReadFloat();
            n = EdFileReadChar();
            if (n != 0) {
                EdFileRead(name, n);
                name[n] = 0;
                flock->spline_pos.spline = (nugspline_s *)edSpline_SplineFind(world, name);
            }
            flock->fb4 = EdFileReadFloat();
            flock->fb8 = EdFileReadFloat();
            flock->f188 = EdFileReadFloat();
            flock->f18c = EdFileReadFloat();
            flock->point_count = EdFileReadShort();
            if (flock->point_count != 0) {
                flock->points = point;
                for (j = 0; j < flock->point_count; point++, j++) {
                    flock->points[j].type = EdFileReadUnsignedChar();
                    if (version >= 2) {
                        flock->points[j].flags = EdFileReadUnsignedChar();
                        n = EdFileReadChar();
                        if (n != 0) {
                            EdFileRead(flock->points[j].name, n);
                            flock->points[j].name[n] = 0;
                        }
                    }
                    EdFileReadNuVec(&flock->points[j].pos);
                    if (flock->points[j].type == 0) {
                        flock->points[j].f18 = EdFileReadFloat();
                    } else if (flock->points[j].type == 1) {
                        EdFileReadNuVec(&flock->points[j].v0c);
                    }
                    sys->point_count++;
                }
            }
            if (version >= 1) {
                flock->trigger_type = EdFileReadUnsignedChar();
                flock->b191 = EdFileReadUnsignedChar();
                EdFileReadNuVec(&flock->trigger_offset);
                if (flock->trigger_type == 2 || flock->trigger_type == 3) {
                    flock->trigger_radius = EdFileReadFloat();
                } else if (flock->trigger_type == 4 || flock->trigger_type == 5) {
                    EdFileReadNuVec(&flock->trigger_size);
                }
            }
            flock->ones[2] = flock->ones[1] = flock->ones[0] = 1.0f;
        }
        GizFlock_AssignCreatures(world);
        GizFlock_SortPoints(sys);
        return 1;
    }
    return 0;
}

// from lb1 gameapi/gizflock_unk.cpp
void Unk_00640b90(void) {
}

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))
#define GFO(p, T, o) (*(T *)((char *)(p) + (o)))
