// gameapi/gizturret_unk.cpp: ported from lb1.

#include <new>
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
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 turret_gizmotype_id = -1;
u8 g_unk00939f68 = 7;
i32 g_unk00939f6c = 3640;
f32 g_unk00939f70 = 0.2f;
u16 g_unk0093a020 = 1024;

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
    i16 s10e;                           // 0x10e, room
    i16 s110;                           // 0x110
    i16 s112;                           // 0x112
    nuvec_s v114;                       // 0x114
    f32 f120;                           // 0x120
    i16 s124;                           // 0x124, resolved in PostLoad when flags bit 8 is set
    i16 sfx126;                         // 0x126
    i16 s128;                           // 0x128
    i16 sfx12a;                         // 0x12a
    i8 opponent_type;                   // 0x12c
    char b12d;                          // 0x12d
    u8 b12e;                            // 0x12e
    u8 b12f;                            // 0x12f
    u8 b130;                            // 0x130
    u8 shots;                           // 0x131
    u8 fired;                           // 0x132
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

extern "C" void GameAnimSet_SetVisibility(void *parts, i32 visible);

extern "C" i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
struct GAMEANIMSET_s;

typedef struct TURRETANIMOBJ_s {
    struct TURRETANIMOBJ_s *next; // 0x00
    u8 pad4[0x24 - 4];
    u8 *object_data; // 0x24
} TURRETANIMOBJ;

typedef struct TURRETANIMSET_s {
    u8 pad0[0x24];
    TURRETANIMOBJ *objects; // 0x24
} TURRETANIMSET;

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" void GizmoFileReadGameAnimSet(void *set, void *world, void (*fn)(TURRETANIMOBJ *, u8), u8 version, char *type_name, char *name);

extern "C" i32 GizmoBlowupGetNameTableId(char *name);

i32 GizmoFileReadName(char *name);

extern "C" i32 BoltType_FindIDByName(char *name, void *world);

struct Unk65efe0Vtx {
    u32 x, y, z;
    u32 pad0c[3];
    u32 color;
    u32 pad1c[2];
};

extern i32 g_unk00ad2c80;

struct Unk65f0d0Hdr {
    i16 count;
    i16 off;
    i32 pad4;
    char *data;
};

struct Unk65f0d0Elem {
    Unk65f0d0Hdr *hdr;
    u8 pad4[0x14];
};

extern "C" i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);
extern i32 g_unk009c41d8;

struct Unk65efe0Entry {
    i16 count;
    i16 off;
    i32 pad4;
    char *data;
};

struct Unk65efe0Obj {
    char pad0[0x30];
    i32 count;
    Unk65efe0Entry *entries;
};

void FUN_006385e0(Unk65efe0Obj *obj);

static void Unk_lb1x0065fa80(numtx_s *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    NuMtxSetRotationXYVU0(m, (NUANGVEC *)a);
}

static void GizTurret_ClearUnk00638c80(GIZTURRET_s *turret) {
    if (turret == NULL) {
        return;
    }
    void *parts = turret->parts;
    memset(turret, 0, sizeof(GIZTURRET_s));
    turret->flags108 |= 0x802;
    turret->ffc = 1.0f;
    turret->f100 = 8.0f;
    turret->f104 = 8.0f;
    turret->b0 = 0;
    turret->b11 = 0;
    turret->parts = parts;
    turret->b12f = 1;
    turret->shots = 1;
    turret->sfx12a = -1;
    turret->sfx126 = -1;
    turret->sfx138 = -1;
    turret->b130 = 1;
    turret->s124 = -1;
    turret->b12d = -1;
    if (WORLD->area != NULL && (WORLD->area->flags & 1)) {
        turret->f120 = 12.0f;
    } else {
        turret->f120 = 1.75f;
    }
}

static void GizTurret_ReadAnimSetData(TURRETANIMOBJ *object, u8 version) {
    if (object == NULL || version <= 2) {
        return;
    }
    u32 fallback;
    u8 *data = object->object_data;
    if (data == NULL) {
        data = (u8 *)&fallback;
    }
    if (g_unk00939f68 > 4) {
        data[0] = EdFileReadChar();
        data[1] = EdFileReadChar();
    } else {
        data[0] = (u8)EdFileReadShort();
    }
}

i32 GizTurrets_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
    char name[0x100];
    u8 version = EdFileReadChar();
    sys->count = EdFileReadShort();
    if (sys->count == 0) {
        return 1;
    }
    GIZTURRET_s *turret = sys->turrets;
    for (i32 i = 0; i < sys->count; i++, turret++) {
        GizTurret_ClearUnk00638c80(turret);
        EdFileRead(turret->name, 0x10);
        GizmoFileReadGameAnimSet(turret->parts, world, GizTurret_ReadAnimSetData, version, "GizTurret", turret->name);
        EdFileReadNuVec(&turret->position);
        EdFileReadNuVec(&turret->v30);
        EdFileReadNuVec(&turret->v3c);
        EdFileReadNuVec(&turret->v48);
        turret->i58 = EdFileReadInt();
        turret->i5c = EdFileReadInt();
        turret->i64 = EdFileReadInt();
        turret->i68 = EdFileReadInt();
        turret->i6c = EdFileReadInt();
        turret->i70 = EdFileReadInt();
        if (version > 1) {
            turret->flags108 = EdFileReadInt();
        }
        turret->b130 = EdFileReadChar();
        for (i32 k = 0; k < turret->b130; k++) {
            EdFileReadNuVec(&turret->v74[k]);
        }
        turret->fec = EdFileReadFloat();
        turret->ff0 = EdFileReadFloat();
        turret->ff4 = EdFileReadFloat();
        turret->ffc = EdFileReadFloat();
        turret->f100 = EdFileReadFloat();
        turret->f104 = EdFileReadFloat();
        turret->s10c = EdFileReadShort();
        turret->s110 = EdFileReadShort();
        turret->s112 = EdFileReadShort();
        EdFileReadNuVec(&turret->v114);
        if (version >= 6) {
            turret->f120 = EdFileReadFloat();
        } else if (world->area != NULL && (world->area->flags & 1)) {
            turret->f120 = 12.0f;
        } else {
            turret->f120 = 1.75f;
        }
        turret->b12f = EdFileReadChar();
        if (version > 3) {
            turret->shots = EdFileReadChar();
            turret->s128 = EdFileReadShort();
        }
        if (GizmoFileReadName(name)) {
            turret->b12d = BoltType_FindIDByName(name, world);
        }
        if (GizmoFileReadName(name)) {
            turret->sfx12a = GetSfxId(name);
        }
        if (GizmoFileReadName(name)) {
            turret->sfx126 = GetSfxId(name);
        }
        if (version >= 7 && GizmoFileReadName(name)) {
            turret->sfx138 = GetSfxId(name);
        }
        if (GizmoFileReadName(name)) {
            turret->s124 = GizmoBlowupGetNameTableId(name);
            if (turret->s124 != -1) {
                turret->b8 = 1;
            }
        }
        turret->s134 = EdFileReadShort();
        if (version <= 4) {
            i32 j = 0;
            for (TURRETANIMOBJ *obj = ((TURRETANIMSET *)turret->parts)->objects; obj != NULL; obj = obj->next, j++) {
                u8 *d = obj->object_data;
                if (j == 0) {
                    d[1] = 1;
                } else if (j == 1) {
                    d[1] = 2;
                } else if (d[0] & 1) {
                    d[1] = 3;
                }
            }
        }
    }
    return 1;
}

void GizTurrets_PostLoad(void *world, void *sys_ptr) {
    GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZTURRET_s *turret = sys->turrets;
    for (i32 i = 0; i < sys->count; i++, turret++) {
        if (turret->b8) {
            turret->s124 = GizmoBlowupGetTypeFromNameTableId((WORLDINFO_s *)world, turret->s124);
            turret->b8 = 0;
        }
    }
}

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void GizTurrets_AddLevelSfx(void *, void *system_ptr, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    GIZTURRETSYS_s *system = static_cast<GIZTURRETSYS_s *>(system_ptr);
    if (system != NULL) {
        GIZTURRET_s *turret = system->turrets;
        for (i32 index = 0; index < system->count; ++index, ++turret) {
            if (turret->sfx12a != -1) {
                AddLevelSfxFromId(turret->sfx12a, sfx_ids, sfx_count, max_sfx);
            }
            if (turret->sfx126 != -1) {
                AddLevelSfxFromId(turret->sfx126, sfx_ids, sfx_count, max_sfx);
            }
            if (turret->sfx138 != -1) {
                AddLevelSfxFromId(turret->sfx138, sfx_ids, sfx_count, max_sfx);
            }
        }
    }
}

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *end, i32 object_data_size, i32 capacity);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *object_pool, GAMEANIMSYS_s *system);

// from lb1 gameapi/gizturret_unk.cpp
void *GizTurrets_ReserveBufferSpace(WORLDINFO_s *world) {
    GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZTURRETSYS_s));
    system->max = world->current_level->max_turrets;
    system->turrets = (GIZTURRET_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, system->max * sizeof(GIZTURRET_s));
    system->pool = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4, system->max * 2);
    for (i32 i = 0; i < system->max; ++i) {
        system->turrets[i].parts =
            GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)system->pool, world->game_anim_sys);
    }
    *(GIZTURRETSYS_s **)((char *)world + 0x4798) = system;
    return system;
}

// from saga-pc legoapi/gizturret.cpp
void GizmoTurret_Activate(GIZMO *gizmo, i32 active) {
    GIZTURRET_s *turret;
    if (gizmo != NULL) {
        turret = (GIZTURRET_s *)gizmo->object;
        turret->active = active != 0;
        if (turret->active) {
            turret->b4 = 0;
            turret->b5 = 0;
            turret->fired = 0;
        }
    }
}

i32 GizTurret_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
        if (query & 1) {
            if (turret->active) {
                return value;
            }
            turret->b4 = 0;
            return value == 0;
        }
        turret->active = value == 0;
        return 1;
    }
    return 0;
}

static void GizTurret_SetVisible(GIZTURRET_s *turret, i32 visible) {
    if (turret != NULL) {
        GameAnimSet_SetVisibility(turret->parts, visible);
        turret->visible = visible != 0;
    }
}

void GizTurret_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizTurret_SetVisible((GIZTURRET_s *)gizmo->object, visible);
    }
}

nuvec_s *GizTurret_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZTURRET_s *)gizmo->object)->position;
    }
    return NULL;
}
struct numtx_s;

extern "C" void CalculateInterceptVector(nuvec_s *origin, nuvec_s *target, nuvec_s *velocity, f32 speed, nuvec_s *direction,
                                         nuvec_s *intercept);

static f32 NuSinApprox(i32 angle);
extern char *g_unklb1x00ab364c;
struct nugscn_s;
struct nuhspecial_s;

struct TurretResetWorld {
    u8 pad0[0x140];
    nugscn_s *scn140; // 0x140
    u8 pad144[0x2964 - 0x144];
    i32 f2964; // 0x2964
};

struct TurretResetObjData {
    u8 pad0[1];
    u8 kind;  // 0x01
    i16 plat; // 0x02
};

struct TurretResetObj {
    TurretResetObj *next; // 0x00
    int special[3];       // 0x04
    u8 pad10[0x24 - 0x10];
    TurretResetObjData *data; // 0x24
};

struct TurretResetSet {
    u8 pad0[0x24];
    TurretResetObj *objects; // 0x24
};

struct TurretResetView {
    u8 pad0[0x18];
    TurretResetSet *set;   // 0x18
    TurretResetObj *obj1c; // 0x1c
    TurretResetObj *obj20; // 0x20
    nuvec_s position;      // 0x24
    nuvec_s v30;           // 0x30
    nuvec_s v3c;           // 0x3c
    u8 pad48[0xa4 - 0x48];
    u8 mtx[0x40]; // 0xa4
    u8 padE4[0xec - 0xe4];
    f32 fec; // 0xec
    f32 ff0; // 0xf0
    u8 padf4[0x108 - 0xf4];
    u32 flags108; // 0x108
    u8 pad10c[2];
    i16 s10e; // 0x10e
    u8 pad110[0x12e - 0x110];
    u8 b12e; // 0x12e
    u8 b12f; // 0x12f
    u8 pad130[2];
    u8 fired; // 0x132
    u8 pad133[0x13a - 0x133];
    u16 flags13a; // 0x13a
};

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *sp);

extern "C" i32 FindPlatInst(i32 instance);
struct NUGSCN_s;
struct nuvec_s;

extern "C" i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *pos);

i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position, i32 a, i32 b, i32 c);

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

static void GizTurret_ResetState(TurretResetView *t, TurretResetWorld *world) {
    TurretResetObj *object;
    TurretResetObjData *data;
    numtx_s *primary;
    numtx_s *secondary;

    t->flags13a |= 6;
    t->b12e = t->b12f;
    t->fired = 0;
    memset(&t->obj1c, 0, 8);
    if (t->set == NULL) {
        return;
    }
    for (object = t->set->objects; object != NULL; object = object->next) {
        data = object->data;
        if (data->kind == 1) {
            t->obj1c = object;
        } else if (data->kind == 2) {
            t->obj20 = object;
        }
        data->plat = -1;
        if (world->f2964 != 0 && NuSpecialExistsFn((nuhspecial_s *)object->special)) {
            data->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)object->special));
            if (data->plat != -1) {
                t->flags13a |= 0x200;
            }
        }
    }
    t->s10e = world->scn140 != NULL ? NuPortalWhichRoom((NUGSCN_s *)world->scn140, &t->position) : -1;
    if (t->flags108 & 2) {
        t->v30 = t->position;
        GameAnimSet_GetAveragePos((GAMEANIMSET_s *)t->set, &t->v30, 0, 1, 1);
        t->v3c = t->v30;
    }
    if (t->flags108 & 0x800) {
        t->ff0 = t->fec;
        t->v3c = t->v30;
    }
    GameAnimSet_EvaluateState((GAMEANIMSET_s *)t->set);
    if (t->obj1c != NULL && NuSpecialExistsFn((nuhspecial_s *)t->obj1c->special) && t->obj20 != NULL &&
        NuSpecialExistsFn((nuhspecial_s *)t->obj20->special)) {
        primary = NuSpecialGetMtx((nuhspecial_s *)t->obj1c->special);
        secondary = NuSpecialGetMtx((nuhspecial_s *)t->obj20->special);
        NuMtxInv((numtx_s *)t->mtx, secondary);
        NuMtxMul((numtx_s *)t->mtx, primary, (numtx_s *)t->mtx);
    }
}

void GizTurrets_ResetAll(TurretResetWorld *world, GIZTURRETSYS_s *system, void *progress_pointer) {
    GIZTURRETPROGRESS *progress = (GIZTURRETPROGRESS *)progress_pointer;
    GIZTURRET_s *turret = system->turrets;
    for (i32 index = 0; index < system->count; ++index, ++turret) {
        GizTurret_ResetState((TurretResetView *)turret, world);
        if (progress != NULL && index < 64) {
            i32 word = index / 32;
            u32 bit = 1 << (index & 31);
            turret->visible = (progress->visible[word] & bit) != 0;
            turret->active = (progress->active[word] & bit) != 0;
            turret->b3 = (progress->a10[word] & bit) != 0;
            turret->b4 = (progress->a18[word] & bit) != 0;
            turret->b5 = (progress->a20[word] & bit) != 0;
            turret->b10 = (progress->a28[word] & bit) != 0;
            if (progress->shots[index] != 0xff) {
                turret->b12e = progress->shots[index];
            }
        }
        TurretResetSet *set = (TurretResetSet *)turret->parts;
        if (set != NULL) {
            for (TurretResetObj *object = set->objects; object != NULL; object = object->next) {
                if (object->data->kind == 3) {
                    NuSpecialSetVisibility(object->special, turret->b5);
                }
            }
        }
    }
}

// from lb1 gameapi/gizturret_unk.cpp
char *GizTurret_FindTargetObject(void *unused, char *turret) {
    f32 best = 1e9f;
    nuvec_s v;
    nuvec_s d;
    char *result = 0;
    char *o;
    i32 i;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -1.0f;
    NuVecMtxRotate(&v, &v, (numtx_s *)turret);
    o = (char *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, o += 0x15b0) {
        u32 flags = *(u32 *)(o + 0x1fc);
        if ((flags & 1) && (flags & 0x1000) && *(u8 *)(o + 0x257) == 0 && (*(u8 *)(o + 0x1f8) & 1) && *(u8 *)(o + 0x254) != 0) {
            f32 dist2 = NuVecDistSqr((nuvec_s *)(o + 0x80), (nuvec_s *)(turret + 0x30), &d);
            if (dist2 < best) {
                f32 inv = NuFsqrt(dist2);
                if (inv > 0.0f) {
                    inv = 1.0f / inv;
                } else {
                    inv = 0.0f;
                }
                d.x = d.x * inv;
                d.y = d.y * inv;
                d.z = d.z * inv;
                f32 dot = NuVecDot(&d, &v);
                if (dot > NuCosApprox(g_unk00939f6c)) {
                    best = dist2;
                    result = o;
                }
            }
        }
    }
    return result;
}

char *GizTurret_FindTargetObject(void *unused, char *turret);

void GizTurret_CalculateInterceptVector(nuvec_s *origin, numtx_s *matrix, nuvec_s *target, nuvec_s *velocity, f32 speed,
                                        nuvec_s *intercept_out, nuvec_s *velocity_out, u32 fallback) {
    nuvec_s forward = {0.0f, 0.0f, -1.0f};
    NuVecMtxRotate(&forward, &forward, matrix);

    nuvec_s intercept;
    nuvec_s intercept_velocity;
    CalculateInterceptVector(origin, target, velocity, speed, &intercept, &intercept_velocity);

    nuvec_s direction;
    f32 distance = NuVecDistSqr(&intercept, origin, &direction);
    f32 length = NuFsqrt(distance);
    f32 scale;
    if (length > 0.0f) {
        scale = 1.0f / length;
    } else {
        scale = 0.0f;
    }
    direction.x *= scale;
    direction.y *= scale;
    direction.z *= scale;

    f32 dot = NuVecDot(&direction, &forward);
    if (dot > NuSinApprox(g_unk00939f6c + 0x4000) || fallback == 0) {
        if (intercept_out != NULL) {
            *intercept_out = intercept;
        }
        if (velocity_out != NULL) {
            *velocity_out = intercept_velocity;
        }
    } else {
        if (intercept_out != NULL) {
            *intercept_out = forward;
        }
        if (velocity_out != NULL) {
            *velocity_out = *origin;
        }
    }
}

extern "C" i32 VehicleArea;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct GAMECAMERA_s {
    SOCKPOSITION sock_position;       // 0x00
    NUMTX mtx;                        // 0x38
    NUMTX target_mtx;                 // 0x78
    NUMTX render_mtx;                 // 0xb8
    NUVEC shaken_right;               // 0xf8
    NUVEC shaken_up;                  // 0x104
    NUVEC dir;                        // 0x110
    NUVEC position;                   // 0x11c
    NUVEC target;                     // 0x128
    NUVEC blend_start_position;       // 0x134
    NUVEC desired_position;           // 0x140
    NUVEC blend_end_position;         // 0x14c
    NUVEC blend_destination_position; // 0x158
    NUVEC blend_start_target;         // 0x164
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;         // 0x17c
    NUVEC blend_destination_target; // 0x188
    NUVEC shake_offset;             // 0x194
    NUVEC shake_direction;          // 0x1a0
    NUVEC shake_target;             // 0x1ac
    i32 seek_override;              // 0x1b8
    f32 blend_time;                 // 0x1bc
    f32 blend_duration;             // 0x1c0
    f32 blend_curve;                // 0x1c4
    f32 judder_time;                // 0x1c8
    f32 judder_duration;            // 0x1cc
    f32 shake_amplitude;            // 0x1d0
    f32 shake_intensity;            // 0x1d4
    f32 shake_decay;                // 0x1d8
    f32 shake_freq;                 // 0x1dc
    f32 position_seek;              // 0x1e0
    f32 angle_seek;                 // 0x1e4
    f32 pullback_target;            // 0x1e8
    f32 pullback;                   // 0x1ec
    f32 lateral_target;             // 0x1f0
    f32 lateral;                    // 0x1f4
    i32 pitch;                      // 0x1f8

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll; // 0x200
    u8 pad204[0x21c - 0x204];
    u16 blend_start_pitch;   // 0x21c
    u16 desired_pitch;       // 0x21e
    u16 blend_start_yaw;     // 0x220
    u16 desired_yaw;         // 0x222
    u16 blend_start_roll;    // 0x224
    u16 desired_roll;        // 0x226
    u8 judder_reverse;       // 0x228
    u8 judder_axis;          // 0x229
    u8 reset_blend;          // 0x22a
    u8 blend_mode;           // 0x22b
    i8 mode;                 // 0x22c
    i8 previous_mode;        // 0x22d
    i8 previous_camera_mode; // 0x22e
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];        // 0x230, reset to 0, 0, 0, 1
    f32 look_pitch_target;     // 0x240
    f32 look_yaw_target;       // 0x244
    f32 look_pitch;            // 0x248
    f32 look_yaw;              // 0x24c
    f32 adjusted_pitch_offset; // 0x250
    f32 adjusted_yaw_offset;   // 0x254
} GAMECAMERA;

extern "C" GAMECAMERA_s *GameCam;

// from lb1 gameapi/gizturret_unk.cpp
i32 GizTurrets_UpdateHint(void *hint) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZTURRETSYS_s *system = *(GIZTURRETSYS_s **)((char *)world + 0x4798);
    if (world->area != NULL && (*((u8 *)world->area + 0x7c) & 0x40) != 0) {
        return 0;
    }
    if (VehicleArea != 0) {
        return 0;
    }
    if (system != NULL) {
        GIZTURRET_s *turret = system->turrets;
        for (i32 index = 0; index < system->count; ++index, ++turret) {
            if (turret->active && turret->visible && (turret->flags108 & 0x4000) != 0 && (turret->flags108 & 0x10) == 0 &&
                turret->opponent != NULL && NuVecDistSqr(&GameCam->position, &turret->position, NULL) < 36.0f) {
                return 1;
            }
        }
    }
    return 0;
}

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
    u8 pad255[0x1114 - 0x255];
    TurretPad *pad; // 0x1114
    u8 pad1118[0x1140 - 0x1118];
    void *rider; // 0x1140
};
struct BTWorld_s;
struct BoltTypeKw_s;
struct BoltObj_s;

struct TurretUpdateBoltType {
    u8 pad0[0x10];
    f32 speed; // 0x10
    u8 pad14[0x40 - 0x14];
    i32 spread; // 0x40
};

struct TurretBolt {
    u8 pad0[0xf0];
    u64 flags; // 0xf0
};

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
struct bolt_s;
struct nuvec_s;

bolt_s *Bolt_Add(BoltObj_s *owner, nuvec_s *position, numtx_s *matrix, i32 type_id, u32 hit_flags);

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

extern "C" i32 NuSpecialGetOnScreenFn(nuhspecial_s *special);

extern "C" void NuSpecialUpdate(nuhspecial_s *special);

extern "C" f32 NuRandFloat(void);

extern "C" f32 NuAtan2(f32 x, f32 y);

extern "C" i32 NuAngAdd(i32 a, i32 b);

extern "C" i32 qrand(void);

extern "C" u16 SeekRot(u16 current, u16 target, f32 rate);

extern "C" void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

extern "C" i32 IsSfxLooping(i32 id);

extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);
extern "C" u32 GAMEPAD_ACTION;
extern "C" i32 MiniCutCam;
extern u16 temp_xrot;
extern "C" u16 temp_yrot;
extern "C" TurretCandidate *player;
extern "C" TurretCandidate *player2;
extern i32 g_unk00acbd84;

void GizTurrets_Update(void *context, void *system_ptr, f32 frame_time) {
    numtx_s fallback_draw;
    numtx_s fallback_base;
    nuvec_s local_direction;
    numtx_s muzzle_matrix;
    numtx_s direction_matrix;
    nuvec_s direction;
    i32 should_fire;
    GIZTURRETSYS_s *system = static_cast<GIZTURRETSYS_s *>(system_ptr);
    if (system != NULL) {
        GIZTURRET_s *turret = system->turrets;
        for (i32 index = 0; index < system->count; ++index, ++turret) {
            turret->b7 = 0;
            u32 rotation_sound_playing = turret->b11;
            turret->b11 = 0;
            if (turret->visible) {
                if (turret->active) {
                    if (!turret->b5) {
                        TurretUpdateBoltType *bolt_type = (TurretUpdateBoltType *)BoltType_FindByID(turret->b12d, (BTWorld_s *)context);
                        TurretCandidate *autoaim_target = NULL;
                        should_fire = 0;
                        numtx_s *primary_draw;
                        numtx_s *primary_base;
                        numtx_s *secondary_draw;
                        numtx_s *secondary_base;
                        numtx_s *reference;
                        u16 home_yaw = 0;
                        if (turret->anim1c != NULL && NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4))) {
                            primary_draw = NuSpecialGetDrawMtx((nuhspecial_s *)(turret->anim1c + 4));
                            primary_base = NuSpecialGetMtx((nuhspecial_s *)(turret->anim1c + 4));
                            if (turret->anim20 != NULL && NuSpecialExistsFn((nuhspecial_s *)(turret->anim20 + 4))) {
                                secondary_base = NuSpecialGetMtx((nuhspecial_s *)(turret->anim20 + 4));
                                secondary_draw = NuSpecialGetDrawMtx((nuhspecial_s *)(turret->anim20 + 4));
                                reference = secondary_base;
                            } else {
                                secondary_base = NULL;
                                secondary_draw = NULL;
                                reference = primary_base;
                            }
                        } else {
                            NuMtxSetTranslation(&fallback_draw, &turret->position);
                            NuMtxPreRotateX(&fallback_draw, turret->pitch);
                            NuMtxPreRotateY(&fallback_draw, turret->yaw);
                            NuMtxSetTranslation(&fallback_base, &turret->position);
                            NuMtxPreRotateY(&fallback_base, turret->s128);
                            home_yaw = turret->s128;
                            primary_draw = &fallback_draw;
                            reference = &fallback_base;
                            primary_base = NULL;
                            secondary_base = NULL;
                            secondary_draw = NULL;
                        }
                        turret->fire_cooldown -= frame_time;
                        if (turret->fire_cooldown < 0.0f) {
                            turret->fire_cooldown = 0.0f;
                        }
                        i32 desired_pitch = 0;
                        i32 desired_yaw = static_cast<i16>(home_yaw);
                        if (turret->controller != NULL) {
                            TurretCandidate *controller = turret->controller;
                            if (controller->rider != NULL && controller->player_active) {
                                TurretPad *pad = controller->pad;
                                f32 pitch_rate = -pad->input_direction_x * turret->f100;
                                if (pitch_rate < 0.0f) {
                                    desired_pitch = turret->i58;
                                    pitch_rate = -pitch_rate;
                                } else if (pitch_rate > 0.0f) {
                                    desired_pitch = turret->i5c;
                                } else {
                                    desired_pitch = turret->pitch;
                                }
                                f32 yaw_rate = -pad->input_direction_z * turret->f104;
                                if (yaw_rate < 0.0f) {
                                    desired_yaw = turret->i64;
                                    yaw_rate = -yaw_rate;
                                } else if (yaw_rate > 0.0f) {
                                    desired_yaw = turret->i68;
                                } else {
                                    desired_yaw = turret->yaw;
                                }
                                turret->pitch = SeekRot(turret->pitch, desired_pitch, pitch_rate);
                                turret->yaw = SeekRot(turret->yaw, desired_yaw, yaw_rate);
                                if (turret->fire_cooldown > 0.0f && (turret->controller->pad->buttons_pressed & GAMEPAD_ACTION)) {
                                    if (turret->fire_cooldown > turret->ffc * g_unk00939f70) {
                                        turret->fire_cooldown = turret->ffc * g_unk00939f70;
                                    }
                                    turret->b6 = 1;
                                }
                                if (turret->fire_cooldown == 0.0f &&
                                    ((turret->controller->pad->buttons_held & GAMEPAD_ACTION) || (turret->b6))) {
                                    should_fire = 1;
                                    if (turret->b6) {
                                        turret->fire_cooldown = turret->ffc * g_unk00939f70;
                                    } else {
                                        turret->fire_cooldown = turret->ffc;
                                    }
                                    turret->b6 = 0;
                                    if (turret->flags108 & 0x200) {
                                        autoaim_target = (TurretCandidate *)GizTurret_FindTargetObject(turret, (char *)primary_draw);
                                    }
                                }
                            } else {
                                turret->pitch = SeekRot(turret->pitch, 0, turret->f100);
                                turret->yaw = SeekRot(turret->yaw, desired_yaw, turret->f104);
                                turret->b6 = 0;
                            }
                        } else {
                            nuvec_s *target_velocity = NULL;
                            nuvec_s *target_position = NULL;
                            f32 distance;
                            if (!turret->b3) {
                                if (turret->b4) {
                                    desired_pitch = turret->i6c;
                                    desired_yaw = turret->i70;
                                } else if ((turret->flags108 & 0xc0) == 0xc0) {
                                    if (!((turret->flags108 & 0x100) && turret->anim1c != NULL &&
                                          NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)) &&
                                          !NuSpecialGetOnScreenFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                                        if (turret->fire_cooldown == 0.0f) {
                                            turret->fire_cooldown = (NuRandFloat() + 0.5f) * turret->ffc;
                                            should_fire = 1;
                                        }
                                    }
                                } else {
                                    if (turret->opponent != NULL) {
                                        switch (turret->opponent_type) {
                                            case 0: {
                                                TurretCandidate *target = static_cast<TurretCandidate *>(turret->opponent);
                                                target_position = &target->collision_position;
                                                target_velocity = &target->velocity;
                                                distance = NuVecDistSqr(target_position, &turret->v3c, &local_direction);
                                                break;
                                            }
                                            case 1:
                                                target_position = reinterpret_cast<nuvec_s *>(static_cast<u8 *>(turret->opponent) + 0x11c);
                                                distance = NuVecDistSqr(target_position, &turret->v3c, &local_direction);
                                                break;
                                            case 2:
                                                target_position = static_cast<nuvec_s *>(turret->opponent);
                                                distance = NuVecDistSqr(target_position, &turret->v3c, &local_direction);
                                                break;
                                        }
                                    } else {
                                        // The original performs this initial home seek before the
                                        // common aiming seek.
                                        turret->pitch = SeekRot(turret->pitch, 0, turret->f100);
                                        turret->yaw = SeekRot(turret->yaw, home_yaw, turret->f104);
                                        turret->b6 = 0;
                                    }
                                    if (target_position != NULL) {
                                        u32 player_controlled = 0;
                                        if (turret->controller != NULL) {
                                            player_controlled = 1;
                                        }
                                        if ((turret->flags108 & 0x200) && target_velocity != NULL && bolt_type != NULL) {
                                            GizTurret_CalculateInterceptVector((nuvec_s *)&reference->m30, primary_draw, target_position,
                                                                               target_velocity, bolt_type->speed, &direction, NULL,
                                                                               player_controlled);
                                        } else {
                                            NuVecSub(&direction, target_position, (nuvec_s *)&reference->m30);
                                        }
                                        if ((turret->flags108 & 0xc0) != 0xc0) {
                                            NuVecInvMtxRotate(&local_direction, &direction, reference);
                                            if (!(turret->flags108 & 0x80)) {
                                                i32 angle = static_cast<i32>(NuAtan2(-local_direction.x, -local_direction.z) * 10430.378f);
                                                desired_yaw = NuAngAdd(angle, 0);
                                                if (turret->i64 != 0 && desired_yaw > turret->i64) {
                                                    desired_yaw = turret->i64;
                                                } else if (turret->i68 != 0 && desired_yaw < turret->i68) {
                                                    desired_yaw = turret->i68;
                                                }
                                            }
                                            if (!(turret->flags108 & 0x40)) {
                                                NuVecRotateY(&local_direction, &local_direction, -desired_yaw);
                                                if (secondary_base != NULL) {
                                                    local_direction.y -= turret->mtxa4.m31;
                                                    NuVecInvMtxRotate(&local_direction, &local_direction, &turret->mtxa4);
                                                    local_direction.y -= turret->v74[0].y;
                                                }
                                                f32 length =
                                                    NuFsqrt(local_direction.x * local_direction.x + local_direction.z * local_direction.z);
                                                i32 angle = static_cast<i32>(NuAtan2(local_direction.y, length) * 10430.378f);
                                                desired_pitch = NuAngAdd(angle, 0);
                                                if (turret->i58 != 0 && desired_pitch > turret->i58) {
                                                    desired_pitch = turret->i58;
                                                } else if (turret->i5c != 0 && desired_pitch < turret->i5c) {
                                                    desired_pitch = turret->i5c;
                                                }
                                            }
                                        }
                                        if (!((turret->flags108 & 0x100) && turret->anim1c != NULL &&
                                              NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)) &&
                                              !NuSpecialGetOnScreenFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                                            if (distance < turret->ff0 * turret->ff0 && turret->fire_cooldown == 0.0f) {
                                                turret->fire_cooldown = (NuRandFloat() + 0.5f) * turret->ffc;
                                                should_fire = 1;
                                            }
                                        }
                                    }
                                }
                            }
                            if (!(turret->anim1c != NULL && NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                                desired_yaw = NuAngAdd(desired_yaw, turret->s128);
                            }
                            if (turret->flags108 & 0x400) {
                                turret->pitch = desired_pitch;
                                turret->yaw = desired_yaw;
                            } else {
                                turret->pitch = SeekRot(turret->pitch, desired_pitch, turret->f100);
                                turret->yaw = SeekRot(turret->yaw, desired_yaw, turret->f104);
                            }
                        }
                        if (turret->anim1c != NULL && NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4))) {
                            if (secondary_base != NULL) {
                                *secondary_draw = *secondary_base;
                                if (turret->yaw != 0) {
                                    NuMtxPreRotateY(secondary_draw, turret->yaw);
                                }
                                NuMtxMul(primary_draw, &turret->mtxa4, secondary_draw);
                                if (turret->pitch != 0 && !(turret->flags108 & 0x40)) {
                                    NuMtxPreRotateX(primary_draw, turret->pitch);
                                }
                            } else {
                                *primary_draw = *primary_base;
                                if (turret->yaw != 0) {
                                    NuMtxPreRotateY(primary_draw, turret->yaw);
                                }
                                if (turret->pitch != 0 && !(turret->flags108 & 0x40)) {
                                    NuMtxPreRotateX(primary_draw, turret->pitch);
                                }
                            }
                        }
                        if (turret->anim1c != NULL) {
                            NuSpecialUpdate((nuhspecial_s *)(turret->anim1c + 4));
                        }
                        if (turret->anim20 != NULL) {
                            NuSpecialUpdate((nuhspecial_s *)(turret->anim20 + 4));
                        }
                        if (turret->sfx126 != -1) {
                            nuvec_s *position = (nuvec_s *)&reference->m30;
                            if (player != NULL) {
                                bool nearby = WORLD->area != NULL && (WORLD->area->flags & 1);
                                if (!nearby) {
                                    f32 delta_x = position->x - player->collision_position.x;
                                    f32 delta_y = position->y - player->collision_position.y;
                                    f32 delta_z = position->z - player->collision_position.z;
                                    nearby =
                                        delta_x * delta_x + delta_y * delta_y + delta_z * delta_z < 9.0f && player->model_draw_result != 0;
                                    if (!nearby && player2 != NULL) {
                                        f32 delta_x = position->x - player2->collision_position.x;
                                        f32 delta_y = position->y - player2->collision_position.y;
                                        f32 delta_z = position->z - player2->collision_position.z;
                                        nearby = delta_x * delta_x + delta_y * delta_y + delta_z * delta_z < 9.0f &&
                                                 player2->model_draw_result != 0;
                                    }
                                }
                                // These are absolute differences of unsigned angles, not
                                // wrapped rotation differences.
                                if (nearby && (abs((static_cast<u16>(desired_pitch)) - (static_cast<u16>(turret->pitch))) > g_unk0093a020 ||
                                               abs((static_cast<u16>(desired_yaw)) - (static_cast<u16>(turret->yaw))) > g_unk0093a020)) {
                                    if (!rotation_sound_playing || IsSfxLooping(turret->sfx126)) {
                                        GameAudio_PlaySfxById(turret->sfx126, position, 0, 0);
                                    }
                                    turret->b11 = 1;
                                }
                            }
                        }
                        if (should_fire && bolt_type != NULL && MiniCutCam == 0 && (turret->flags108 & 0x4000) == 0) {
                            if (turret->sfx12a != -1) {
                                GameAudio_PlaySfxById(turret->sfx12a, (nuvec_s *)&reference->m30, 0, 0);
                                g_unk00acbd84 = 1;
                            }
                            i32 scatter_pitch;
                            i32 scatter_yaw;
                            if (bolt_type->spread != 0) {
                                scatter_pitch = (i32)((f64)bolt_type->spread - (f64)bolt_type->spread * NuRandFloat() * 2.0) / 2;
                                scatter_yaw = (i32)((f64)bolt_type->spread - (f64)bolt_type->spread * NuRandFloat() * 2.0);
                            } else {
                                scatter_pitch = 0;
                                scatter_yaw = 0;
                            }
                            i32 sound_muzzle;
                            if (turret->b130 != 0) {
                                sound_muzzle = qrand() / (65535 / turret->b130 + 1);
                            } else {
                                sound_muzzle = 0;
                            }
                            turret->b7 = 1;
                            for (i32 muzzle = 0; muzzle < turret->b130; ++muzzle) {
                                nuvec_s *offset = &turret->v74[muzzle];
                                muzzle_matrix = *primary_draw;
                                if (offset->x != 0.0f || offset->y != 0.0f || offset->z != 0.0f) {
                                    NuMtxPreRotateY(&muzzle_matrix, 0x8000);
                                    NuMtxPreTranslate(&muzzle_matrix, offset);
                                }
                                direction_matrix = *primary_draw;
                                if (turret->flags108 & 0x40) {
                                    NuMtxPreRotateX(&direction_matrix, turret->pitch);
                                }
                                NuMtxPreRotateY(&direction_matrix, 0x8000);
                                if (bolt_type->spread != 0) {
                                    NuMtxPreRotateX(&direction_matrix, scatter_pitch);
                                    NuMtxPreRotateY(&direction_matrix, scatter_yaw);
                                }
                                if (autoaim_target != NULL) {
                                    f32 speed = bolt_type->speed;
                                    u32 player_controlled = 0;
                                    if (turret->controller != NULL) {
                                        player_controlled = 1;
                                    }
                                    GizTurret_CalculateInterceptVector((nuvec_s *)&muzzle_matrix.m30, primary_draw,
                                                                       &autoaim_target->collision_position, &autoaim_target->velocity,
                                                                       speed, &direction, NULL, player_controlled);
                                    FindAnglesXY(&direction, NULL, NULL);
                                    Unk_lb1x0065fa80(&direction_matrix, temp_xrot, temp_yrot);
                                }
                                i32 flags = turret->controller != NULL ? 4 : 2;
                                if (muzzle != sound_muzzle) {
                                    g_unk00acbd84 = 1;
                                }
                                TurretBolt *bolt =
                                    (TurretBolt *)Bolt_Add(NULL, (nuvec_s *)&muzzle_matrix.m30, &direction_matrix, turret->b12d, flags);
                                if (bolt != NULL && (turret->flags108 & 0x8000)) {
                                    bolt->flags |= 0x10;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

static i32 GizTurretPointWithinBounds(GIZTURRET_s *turret, nuvec_s *position) {
    nuvec_s local;
    if (turret->flags108 & 1) {
        NuVecSub(&local, position, &turret->v30);
        NuVecRotateY(&local, &local, -(u16)turret->s134);
        if (local.x > turret->v48.x) {
            return 0;
        }
        if (local.x < -turret->v48.x) {
            return 0;
        }
        if (local.y > turret->v48.y) {
            return 0;
        }
        if (local.y < 0.0f) {
            return 0;
        }
        if (local.z > turret->v48.z) {
            return 0;
        }
        if (local.z < -turret->v48.z) {
            return 0;
        }
    }
    return 1;
}

struct TurretApiObject {
    TurretCandidate *owner;
};

// The turret's opponent fields.
struct TurretOpponentView {
    u8 pad0[0xe4];
    TurretCandidate *opponent; // 0xe4
    u8 pade8[0x12c - 0xe8];
    u8 opponent_type; // 0x12c
};

extern "C" void GizTurrets_OpponentSelection(GIZTURRETSYS_s *system, i32 goody_count, TurretApiObject **goodies, i32 baddy_count,
                                             TurretApiObject **baddies) {
    f32 selected_distance = 1e9f;
    TurretCandidate *selected = NULL;
    GIZTURRET_s *turret;
    TurretApiObject **candidates;
    i32 count;

    if (system == NULL || system->count == 0) {
        return;
    }
    if (++system->opponent_cursor >= system->count) {
        system->opponent_cursor = 0;
    }
    turret = &system->turrets[system->opponent_cursor];
    if (turret->b0) {
        return;
    }
    ((TurretOpponentView *)turret)->opponent = NULL;
    if (!turret->visible || !turret->active || turret->b3 || turret->b4 || turret->b5) {
        return;
    }
    if (turret->flags108 & 4) {
        count = baddy_count;
        candidates = baddies;
    } else {
        count = goody_count;
        candidates = goodies;
    }
    if (count == 0 || candidates == NULL) {
        return;
    }
    for (i32 i = 0; i < count; ++i) {
        TurretCandidate *candidate = candidates[i]->owner;
        if (!(turret->flags108 & 0x4000) && (candidate->data->model_flags & 0x80000)) {
            continue;
        }
        if ((turret->flags108 & 0x20) && candidate->rider == NULL) {
            continue;
        }
        f32 distance = NuVecDistSqr(&candidate->collision_position, &turret->v30, NULL);
        if (!(distance < turret->fec * turret->fec)) {
            continue;
        }
        if (!GizTurretPointWithinBounds(turret, &candidate->collision_position)) {
            continue;
        }
        if (turret->flags108 & 0x10) {
            if (selected != NULL) {
                u32 droid = candidate->data->model_flags & 0x10;
                if (!droid || (selected->data->model_flags & 0x10)) {
                    if (droid != (selected->data->model_flags & 0x10)) {
                        continue;
                    }
                    if (!(distance < selected_distance)) {
                        continue;
                    }
                }
            }
        } else if (turret->flags108 & 8) {
            if (selected != NULL) {
                u32 active = candidate->player_active;
                if (!active || selected->player_active) {
                    if (active != selected->player_active) {
                        continue;
                    }
                    if (!(distance < selected_distance)) {
                        continue;
                    }
                }
            }
        } else if (!(distance < selected_distance)) {
            continue;
        }
        selected = candidate;
        selected_distance = distance;
    }
    if (selected != NULL) {
        ((TurretOpponentView *)turret)->opponent = selected;
        ((TurretOpponentView *)turret)->opponent_type = 0;
    }
}

extern "C" GIZTURRET_s *GizTurret_FindNearest(GIZTURRETSYS_s *system, nuvec_s *position, GameObject_s *, f32 *distance) {
    if (system != NULL) {
        GIZTURRET_s *turret = system->turrets;
        GIZTURRET_s *nearest = NULL;
        f32 nearest_distance = 1e9f;
        for (i32 i = 0; i < system->count; ++i, ++turret) {
            if (!turret->visible) {
                continue;
            }
            if (!turret->active) {
                continue;
            }
            const f32 current_distance = NuVecDistSqr(position, &turret->position, NULL);
            if (current_distance < nearest_distance) {
                nearest = turret;
                nearest_distance = current_distance;
            }
        }
        if (distance != NULL) {
            *distance = nearest_distance;
        }
        return nearest;
    }
    return NULL;
}

void GameAnimSet_DrawReflection(GAMEANIMSET_s *set, i32 axis, f32 offset, numtx_s *flag);

extern "C" void GizTurrets_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
    if (sys != NULL) {
        GIZTURRET_s *turret = sys->turrets;
        for (i32 i = 0; i < sys->count; i++, turret++) {
            if (turret->visible && (turret->s10e < 0 || world->p2ad8[turret->s10e] != 0)) {
                if (turret->flags108 & 0x1000) {
                    GameAnimSet_DrawReflection((GAMEANIMSET_s *)turret->parts, 2, turret->ff4, NULL);
                }
            }
        }
    }
}

extern "C" void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern char GizTurret_OutputNameBuf[];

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

extern "C" void GizTurrets_ClearProgress(void *world, void *progress_ptr) {
    GIZTURRETPROGRESS *progress = (GIZTURRETPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
        memset(progress->a10, 0, sizeof(progress->a10));
        memset(progress->a18, 0, sizeof(progress->a18));
        memset(progress->a20, 0, sizeof(progress->a20));
        memset(progress->a28, 0, sizeof(progress->a28));
        memset(progress->shots, 0xff, sizeof(progress->shots));
    }
}

extern "C" GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name) {
    GIZTURRET_s *turret = NULL;
    if (system != NULL && name != NULL) {
        turret = system->turrets;
        for (i32 i = 0; i < system->count; ++i, ++turret) {
            if (NuStrICmp(turret->name, name) == 0) {
                return turret;
            }
        }
    }
    return turret;
}

extern "C" void GizTurrets_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
    GIZTURRETPROGRESS *progress = (GIZTURRETPROGRESS *)progress_ptr;
    GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)data;
    GIZTURRET_s *turret;
    i32 index;
    i32 word;
    u32 bit;
    if (progress == NULL) {
        return;
    }
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a10, 0, sizeof(progress->a10));
    memset(progress->a18, 0, sizeof(progress->a18));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a28, 0, sizeof(progress->a28));
    memset(progress->shots, 0xff, sizeof(progress->shots));

    turret = system->turrets;
    for (index = 0; index < system->count; ++index, ++turret) {
        if (index >= 64) {
            break;
        }
        word = index / 32;
        bit = 1u << (index & 31);
        if (!turret->visible) {
            progress->visible[word] &= ~bit;
        }
        if (!turret->active) {
            progress->active[word] &= ~bit;
        }
        if (turret->b3) {
            progress->a10[word] |= bit;
        }
        if (turret->b4) {
            progress->a18[word] |= bit;
        }
        if (turret->b5) {
            progress->a20[word] |= bit;
        }
        if (turret->b10) {
            progress->a28[word] |= bit;
        }
        progress->shots[index] = turret->b12e;
    }
}

extern "C" i32 FUN_005a0050(void);

void GameCam_Judder(void *camera, f32 amount, i32 axis, nuvec_s *source);

extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *a, f32 *b, f32 *c, i32 d, i32 e, i32 f);

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);

extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);

extern "C" void Hint_SetComplete(i32 id);

extern "C" void NewBuzz(nupad_s *pad, f32 duration, i32 a);
extern "C" nuvec_s v010;
extern i32 g_unk00936948;
extern "C" GameObject_s *Player[8];

extern "C" i32 GizTurrets_Hit(WORLDINFO_s *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage) {
    f32 judder;
    TurretResetObj *object;
    nuvec_s centre;
    nuvec_s position;
    nuvec_s direction;
    if ((i8)turret->b12e > 0) {
        if (damage == -1) {
            turret->b12e = 0;
        } else {
            turret->b12e = (u8)(turret->b12e - (u8)damage);
        }
    } else {
        return 0;
    }
    if ((i8)turret->b12e <= 0) {
        turret->b12e = 0;
        judder = FUN_005a0050() < 0x8000 ? 0.4f : -0.4f;
        GameCam_Judder(GameCam, judder, 2, NULL);
        NewRumbleAllPlayers(1.0f, 0.0f, 0, 0);
        if (turret->flags108 & 0x2000) {
            turret->b4 = 1;
        } else {
            turret->b5 = 1;
            GameAnimSet_SetVisibility(turret->parts, 0);
            TurretResetSet *set = (TurretResetSet *)turret->parts;
            if (set != NULL) {
                for (object = set->objects; object != NULL; object = object->next) {
                    if (object->data->kind == 3) {
                        NuSpecialSetVisibility(object->special, 1);
                    }
                }
            }
        }
        if (turret->s124 != -1) {
            GizmoBlowUpTypeBlowUp(world, turret->s124, NuSpecialGetDrawPos((nuhspecial_s *)(turret->anim1c + 4)));
        }
        centre = turret->position;
        GameAnimSet_GetCentreAndRadius((GAMEANIMSET_s *)turret->parts, &centre, NULL, 0, 2, 1, 1);
        if (turret->sfx138 != -1) {
            GameAudio_PlaySfxById(turret->sfx138, &centre, 0, 0);
        }
        if (turret->s10c != 0 && (!turret->b10 || (turret->flags108 & 0x40000) != 0)) {
            NuVecAdd(&position, &centre, &turret->v114);
            NuVecRotateX(&direction, &v010, (u16)turret->s110);
            NuVecRotateY(&direction, &direction, (u16)turret->s112);
            AddPickups((u16)turret->s10c, 0, 0, 0, &position, &direction, 2.0f, -1, turret->f120, 2000000.0f, NULL, 1, 0);
            turret->b10 = 1;
        }
        if ((turret->flags108 & 0x4000) && !(turret->flags108 & 0x10) && g_unk00936948 != -1) {
            Hint_SetComplete(g_unk00936948);
        }
    } else if (player != -1 && (Player[player]->flags1fc & 0x80) != 0) {
        NewBuzz((nupad_s *)Player[player]->p112c->pad, 0.1f, 0);
    }
    return 1;
}

struct TurretTargetSet {
    i32 pad0;
    i32 count; // 0x04
    i32 pad8;
    GIZMO *gizmos; // 0x0c
};

struct TurretTargetBoltType {
    u8 pad0[0x60];
    u64 flags; // 0x60
};

struct TurretTargetObject {
    u8 pad0[0x1138];
    GIZMO *collision_target; // 0x1138
};

extern "C" nuvec_s v001;

struct BoltHitPad {
    nupad_s *bound_pad;
};

struct BoltHitOwner {
    u8 pad0[0x1fc - 0x0];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player_index; // 0x24c
    u8 pad24d[0x1114 - 0x24d];
    BoltHitPad *pad; // 0x1114
    u8 pad1118[0x1140 - 0x1118];
    i32 f1140; // 0x1140
};

struct BoltHitBolt {
    u8 pad0[4];
    BoltHitOwner *owner; // 0x04
    u8 pad8[0x88 - 8];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0xf0 - 0xb8];
    u64 flags; // 0xf0
    u8 padf8[0x100 - 0xf8];
    i16 platform_id; // 0x100
    u8 pad102[0x107 - 0x102];
    u8 type_id; // 0x107
    u8 pad108[0x120 - 0x104];
    nuvec_s normal; // 0x120
};

struct BoltHitBoltType {
    u8 pad0[0x3c];
    u8 damage; // 0x3c
};
struct bolt_s;

void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

void GameCam_HitJudder(void);

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

extern "C" i32 GizTurrets_BoltHitPlat(WORLDINFO_s *world, void *system_ptr, BoltHitBolt *bolt, u8 *hit_flags) {
    GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_ptr;
    if (system != NULL) {
        i32 count = system->count;
        GIZTURRET_s *turret = system->turrets;
        for (i32 index = 0; index < count; ++index, ++turret) {
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || !turret->b9) {
                continue;
            }
            TurretResetSet *set = (TurretResetSet *)turret->parts;
            for (TurretResetObj *object = set->objects; object != NULL; object = object->next) {
                if (object->data->plat == bolt->platform_id) {
                    BoltHitBoltType *type = (BoltHitBoltType *)BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
                    i32 damage;
                    if (bolt->owner != NULL && (turret->flags108 & 0x10000) && bolt->owner->f1140 == 0) {
                        damage = 0;
                    } else if (bolt->owner != NULL && (turret->flags108 & 0x20000) && !(bolt->owner->flags1fc & 0x80)) {
                        damage = 0;
                    } else {
                        damage = type->damage;
                    }
                    GizTurrets_Hit(world, turret, &bolt->position, bolt->owner != NULL ? bolt->owner->player_index : -1, damage);
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern f32 g_unk009c31e0;
extern f32 g_unk009c3314;
extern u16 g_unk009c3214;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;

// from lb1 gameapi/gizturret_unk.cpp
GIZMO *GizTurrets_GetBestBoltTarget(TurretTargetSet *set, f32 *output_distance, nuvec_s *output_position, nuvec_s *output_velocity,
                                    TurretTargetObject *object, nuvec_s *origin, nuvec_s *direction, f32 radius, f32 range_squared,
                                    i32 directional, i32 planar, i32 bolt_id) {
    TurretTargetBoltType *type = (TurretTargetBoltType *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    nuvec_s *previous_position = 0;
    nuvec_s *best_position = 0;
    f32 near_distance = g_unk009c31e0;
    u16 near_angle = g_unk009c3214;
    f32 mid_distance = g_unk009c3314;
    u16 mid_angle = g_unk009c30ec;
    u16 far_angle = g_unk009c30f0;
    GIZMO *gizmo;
    GIZTURRET_s *turret;
    nuvec_s *position;
    GIZMO *best;
    GIZMO *previous;
    f32 best_distance;
    nuvec_s direction_copy;
    nuvec_s delta;
    nuvec_s minimum;
    nuvec_s maximum;
    f32 distance;
    f32 dot;
    u16 target_angle;
    i32 index;
    if (set != 0 && type != 0) {
        best_distance = 1000000000.0f;
        best = 0;
        previous = 0;
        direction_copy = *direction;
        minimum.x = origin->x - radius;
        minimum.z = origin->z - radius;
        maximum.x = origin->x + radius;
        maximum.z = origin->z + radius;
        if (directional != 0 && (type->flags & 0x20000) != 0) {
            direction_copy.y = 0.0f;
            NuVecNorm(&direction_copy, &direction_copy);
        }
        gizmo = set->gizmos;
        for (index = 0; index < set->count; ++index, ++gizmo) {
            turret = (GIZTURRET_s *)gizmo->object;
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || turret->anim1c == 0) {
                continue;
            }
            position = NuSpecialGetDrawPos((nuhspecial_s *)(turret->anim1c + 4));
            if (position == 0) {
                continue;
            }
            if (position->x < minimum.x || position->x > maximum.x || position->z < minimum.z || position->z > maximum.z) {
                continue;
            }
            if (planar == 0) {
                distance = NuVecDistSqr(position, origin, &delta);
            } else {
                distance = NuVecXZDistSqr(position, origin, &delta);
            }
            if (!(distance < range_squared)) {
                continue;
            }
            if (directional == 0) {
                NuVecRotateY(&direction_copy, &v001, NuAtan2D(position->x - origin->x, position->z - origin->z));
            }
            if ((type->flags & 0x20000) != 0) {
                delta.y = 0.0f;
            }
            NuVecNorm(&delta, &delta);
            dot = NuVecDot(&delta, &direction_copy);
            if (distance < near_distance && directional != 0) {
                target_angle = near_angle;
            } else if (mid_distance > distance) {
                target_angle = mid_angle;
            } else {
                target_angle = far_angle;
            }
            if (!(dot > NuSinApprox(target_angle + 0x4000)) || !(distance < best_distance)) {
                continue;
            }
            if (object != 0 && gizmo == object->collision_target) {
                previous = gizmo;
                previous_position = position;
            } else {
                best_distance = distance;
                best = gizmo;
                best_position = position;
            }
        }
        if (best != 0) {
            *output_position = *best_position;
            *output_distance = best_distance;
            output_velocity->x = 0.0f;
            output_velocity->y = 0.0f;
            output_velocity->z = 0.0f;
            return best;
        }
        if (previous != 0) {
            *output_position = *previous_position;
            *output_distance = 1000000000.0f;
            output_velocity->x = 0.0f;
            output_velocity->y = 0.0f;
            output_velocity->z = 0.0f;
            return previous;
        }
    }
    return 0;
}

struct BoltHitObject {
    u8 pad0[0x80 - 0x0];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1114 - 0x8c];
    BoltHitPad *pad; // 0x1114
};

struct GizTurretBoltSys {
    u8 pad0[0x8 - 0x0];
    void (*stop_targeting)(void *object, nuvec_s *points); // 0x08
};

extern GizTurretBoltSys *BoltSys;

u32 Cheats_CheckFlags(u32 flags);

i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);

extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);

extern "C" i32 GizTurrets_BoltHit(WORLDINFO_s *world, GIZTURRETSYS_s *system, BoltHitObject *object, nuvec_s *points, i32 point_count,
                                  f32 radius, nuvec_s *minimum, nuvec_s *maximum, BoltHitBolt *bolt, i32 hit_type, u8 *hit_flags) {
    GIZTURRET_s *best = NULL;
    f32 best_distance = 1000000000.0f;
    GIZTURRET_s *turret;
    nuvec_s *centre;
    nuvec_s normal;
    f32 turret_radius;
    f32 distance;
    i32 index;
    i32 point;
    i32 damage;
    if (system != NULL) {
        turret = system->turrets;
        for (index = 0; index < system->count; ++index, ++turret) {
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || turret->anim1c == NULL || turret->b9) {
                continue;
            }
            turret_radius = NuSpecialGetOriginRadius((nuhspecial_s *)(turret->anim1c + 4));
            centre = NuSpecialGetDrawPos((nuhspecial_s *)(turret->anim1c + 4));
            if (maximum->x < centre->x - turret_radius) {
                continue;
            }
            if (minimum->x > centre->x + turret_radius) {
                continue;
            }
            if (maximum->z < centre->z - turret_radius) {
                continue;
            }
            if (minimum->z > centre->z + turret_radius) {
                continue;
            }
            if (maximum->y < centre->y - turret_radius) {
                continue;
            }
            if (minimum->y > centre->y + turret_radius) {
                continue;
            }
            for (point = point_count - 1; point >= 0; --point) {
                if (SphereSphereOverlap(centre, turret_radius, &points[point], radius) != 0) {
                    distance = NuVecDistSqr(object != NULL ? &object->collision_position : &points[point], centre, NULL);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best = turret;
                    }
                    break;
                }
            }
        }
    }
    if (best != NULL) {
        if (hit_type == 2 || hit_type == 7) {
            damage = -1;
        } else {
            damage = 1;
            if (bolt != NULL) {
                damage = ((BoltHitBoltType *)BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD))->damage;
                if (Cheats_CheckFlags(2)) {
                    damage *= 2;
                }
            }
        }
        BoltHitBoltType *type = (BoltHitBoltType *)BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
        if (GizTurrets_Hit(world, best, &bolt->position, bolt->owner != NULL ? bolt->owner->player_index : -1, type->damage) != 0) {
            if (object != NULL) {
                NewRumble(object->pad->bound_pad, 0.4f, 0);
                GameCam_HitJudder();
            }
        } else {
            NuVecSub(&normal, &best->position, &bolt->position);
            NuVecNorm(&normal, &normal);
            Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
        }
        if (BoltSys->stop_targeting != NULL) {
            BoltSys->stop_targeting(object, points);
        }
        return 1;
    }
    return 0;
}

struct TurretEntryView {
    char pad0[0x10c];
    u16 count;
    char pad1[0x13c - 0x10e];
};

struct TurretListView {
    TurretEntryView *entries;
    char pad0[4];
    u16 num;
};

struct TurretOwnerView {
    u8 pad0[0x4798 - 0x0];
    TurretListView *list;
};

// from lb1 gameapi/gizturret_unk.cpp
i32 GizTurrets_TotalScore(TurretOwnerView *owner) {
    i32 sum = 0;
    TurretListView *l = owner->list;
    if (l != NULL) {
        TurretEntryView *e = l->entries;
        if (e != NULL) {
            i32 n = l->num;
            if (n > 0) {
                do {
                    sum += e->count;
                    e++;
                    n--;
                } while (n != 0);
            }
        }
    }
    return sum;
}

ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id) {
    static char *name = "GizTurret";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZTURRETPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizTurrets_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizTurrets_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizTurrets_Update;
    addtype.fns.draw_fn = GizTurrets_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizTurret_GetGizmoName;
    addtype.fns.get_output_fn = GizTurret_GetOutput;
    addtype.fns.get_output_name_fn = GizTurret_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizTurret_GetNumOutputs;
    addtype.fns.activate_fn = GizmoTurret_Activate;
    addtype.fns.activate_rev_fn = GizTurret_ActivateRev;
    addtype.fns.set_visibility_fn = GizTurret_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizTurret_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizTurrets_BoltHitPlat;
    addtype.fns.get_best_bolt_target_fn = (void *)GizTurrets_GetBestBoltTarget;
    addtype.fns.bolt_hit_fn = (void *)GizTurrets_BoltHit;
    addtype.fns.allocate_progress_data_fn = GizTurrets_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizTurrets_ClearProgress;
    addtype.fns.store_progress_fn = GizTurrets_StoreProgress;
    addtype.fns.reset_fn = (void (*)(void *, void *, void *))GizTurrets_ResetAll;
    addtype.fns.reserve_buffer_space_fn = (void *(*)(void *))GizTurrets_ReserveBufferSpace;
    addtype.fns.load_fn = GizTurrets_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizTurrets_PostLoad;
    addtype.fns.add_level_sfx_fn = GizTurrets_AddLevelSfx;
    turret_gizmotype_id = type_id;
    return &addtype;
}

// from lb1 gameapi/gizturret_unk.cpp
void Unk_0063bb00(void) {
}
