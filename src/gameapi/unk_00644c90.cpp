// gameapi/unk_00644c90.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Teleport file (saga
// legoapi/gizmos/transport/teleport.cpp, Teleports_Load ..
// Teleport_RegisterGizmo 0x66dcb0).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include <stddef.h>
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
nuvec_s g_unk0093a3e0 = {0.0f, 0.2515f};

typedef struct TELEPORT_s {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];

    union {
        struct {
            nuvec_s v40; // 0x40
            nuvec_s v4c; // 0x4c
            nuvec_s v58; // 0x58
            nuvec_s v64;
        };

        nuvec_s points[4];
    }; // 0x64

    union {
        struct {
            nuvec_s v70; // 0x70
            nuvec_s v7c;
        };

        nuvec_s ends[2];
    }; // 0x7c

    f32 f88; // 0x88
    f32 f8c; // 0x8c
    f32 f90; // 0x90
    f32 f94; // 0x94
    f32 f98; // 0x98
    f32 f9c; // 0x9c
    u8 pada0[0xaa - 0xa0];
    u16 saa;        // 0xaa
    u16 sac;        // 0xac
    u16 sae;        // 0xae
    u8 visible : 1; // 0xb0
    u8 enabled : 1; // 0xb0 bit 1
    u8 active : 1;  // 0xb0 bit 2, occupied
    u8 padb1[0xb4 - 0xb1];
    nuhspecial_s special_b4; // 0xb4
    nuhspecial_s special_c0; // 0xc0

    union {
        struct {
            nuhspecial_s special_cc; // 0xcc
            nuhspecial_s special_d8;
        };

        nuhspecial_s doors[2];
    }; // 0xd8

    union {
        u16 rot[4];

        struct {
            u16 rot_e4[2];
            u16 door_targets[2];
        };
    }; // 0xe4

    numtx_s mtx[2]; // 0xec
    u16 s16c;       // 0x16c
    u16 s16e;       // 0x16e
    u16 s170;       // 0x170
    u16 s172;       // 0x172
    f32 f174;       // 0x174
} TELEPORT;

typedef struct TELEPORTPROGRESS_s {
    u32 enabled[1]; // 0x00
    u32 visible[1]; // 0x04
} TELEPORTPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
static char *Teleport_Prefix = "TLT_";
static char *Teleport_OutputNames[2] = {"Occupied", "Not Occupied"};
i32 teleport_gizmotype_id = -1;

void *Teleports_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->teleports = NULL;
    world->teleport_count = 0;
    if (world->current_level->max_teleports > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->teleports = (TELEPORT *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_teleports * sizeof(TELEPORT);
    }
    return world->teleports;
}

void *Teleports_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TELEPORTPROGRESS));
}

void Teleports_ClearProgress(void *world, void *progress_ptr) {
    TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->enabled[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

void Teleports_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Teleports_ClearProgress(NULL, progress);
    if (world != NULL && world->teleports != NULL) {
        TELEPORT *teleport = world->teleports;
        for (i32 i = 0; i < world->teleport_count; i++, teleport++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i % 32);
            if (!teleport->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!teleport->enabled) {
                progress->enabled[word] &= ~bit;
            }
        }
    }
}

extern "C" void EnableShadowMapRendering(i32 enable);
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" nuvec_s v000;
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *pos, u16 rx, u16 rz, f32 scale, f32 alpha, i32 a, i32 b);
extern "C" void ResetShadowMapRendering(void);

// from lb1 gameapi/unk_0066c280.cpp
void Teleports_Draw(WORLDINFO_s *world) {
    TELEPORT *t = world->teleports;
    numtx_s m;
    nuvec_s p;
    if (t != NULL) {
        i32 i;
        EnableShadowMapRendering(0);
        for (i = 0; i < world->teleport_count; i++, t++) {
            if (t->visible) {
                i32 k;
                g_unk0093a3e0.y = t->f94;
                for (k = 0; k < 2; k++) {
                    NuMtxSetTranslation(&m, &(&t->v70)[k]);
                    NuMtxPreRotateY(&m, (&t->saa)[k]);
                    NuSpecialDrawAt(&t->special_c0, &m);
                    m = t->mtx[k];
                    *(nuvec_s *)&m.m30 = v000;
                    NuMtxRotateY(&m, (&t->saa)[k]);
                    p = (&t->v70)[k];
                    p.x += g_unk0093a3e0.x;
                    p.y += g_unk0093a3e0.y;
                    p.z += g_unk0093a3e0.z;
                    NuMtxTranslate(&m, &p);
                    NuSpecialDrawAt(&(&t->special_cc)[k], &m);
                }
                if (t->f174 > 0.0f) {
                    FloorTarget_Draw(world, &t->v40, t->s16c, t->s170, t->f174, 1.0f, -1, -1);
                    if ((*(u8 *)&t->sae & 1) == 0) {
                        FloorTarget_Draw(world, &t->v64, t->s16e, t->s172, t->f174, 1.0f, -1, -1);
                    }
                }
            }
        }
        ResetShadowMapRendering();
    }
}

struct TpFindObj {
    u8 pad0[0xac];
    f32 radius; // 0xac
    u8 padb0[0x19c - 0xb0];
    nuvec_s pos; // 0x19c
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern i32 g_unk00ad333c;

// from lb1 gameapi/unk_0066c280.cpp
TELEPORT *FUN_00643de0(TpFindObj *object, f32 range, TELEPORT *only) {
    TELEPORT *t = WORLD->teleports;
    if (t == NULL) {
        return NULL;
    }
    TELEPORT *best = NULL;
    f32 radius_sq = object->radius * 2.0f;
    radius_sq *= radius_sq;
    f32 best_dist = 100000000.0f;
    for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
        if (only != NULL) {
            t = only;
            i = WORLD->teleport_count;
        }
        if (t->active || !t->enabled) {
            continue;
        }
        if (NuSpecialExistsFn(&t->special_b4)) {
            nuinstanim_s *anim = NuSpecialGetInstAnim(&t->special_b4);
            if (anim != NULL) {
                if ((anim->flags50 & 1) || anim->ltime == 1.0f) {
                    continue;
                }
            } else if (NuSpecialGetVisibilityFn(&t->special_b4)) {
                continue;
            }
        }
        i32 range_flag = t->sae & 2;
        f32 dist = NuVecDistSqr(&object->pos, &t->v40, 0);
        if ((range != 0.0f ? dist < range : dist < (f64)(0.35f * 0.35f)) && (best == NULL || dist < best_dist)) {
            best_dist = dist;
            best = t;
            g_unk00ad333c = 0;
        }
        if (t->sae & 1) {
            continue;
        }
        dist = NuVecDistSqr(&object->pos, &t->v64, 0);
        if (((range != 0.0f && dist < range) || (range_flag ? dist < (f64)(0.35f * 0.35f) : dist < radius_sq)) &&
            (best == NULL || dist < best_dist)) {
            best_dist = dist;
            best = t;
            g_unk00ad333c = 1;
        }
    }
    return best;
}

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

// from lb1 gameapi/unk_0066c250.cpp
static void FUN_00643ff0(GameObject_s *o, i32 *a, i32 *b) {
    if (((TELEPORT *)o->techno)->sae & 4) {
        if (o->flags9e4 & 0x800) {
            *a = 0;
            *b = 3;
        } else {
            *a = 3;
            *b = 0;
        }
    } else if (o->flags9e4 & 0x800) {
        if (o->b9da > 0) {
            *a = 2;
            *b = 3;
        } else {
            *a = 0;
            *b = 1;
        }
    } else {
        if (o->b9da > 0) {
            *a = 1;
            *b = 0;
        } else {
            *a = 3;
            *b = 2;
        }
    }
}

// from lb1 gameapi/unk_0066c280.cpp
static void FUN_00644080(char *o, i32 to, i32 from) {
    if ((*(i32 ***)(o + 0x50))[3][*(i16 *)(o + 0x9ba)] != 0) {
        f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(o + 0x50), *(i16 *)(o + 0x9ba));
        if (speed != 0.0f) {
            *(f32 *)(o + 0x988) =
                NuVecXZDist((nuvec_s *)(*(char **)(o + 0x9a8) + to * 12 + 0x40), (nuvec_s *)(*(char **)(o + 0x9a8) + from * 12 + 0x40), 0) /
                NuFabs(speed);
            return;
        }
    }
    if (*(u8 *)(*(char **)(o + 0x9a8) + 0xae) & 4) {
        *(f32 *)(o + 0x988) = 3.0f;
    } else {
        *(f32 *)(o + 0x988) = 1.0f;
    }
}

struct TeleportE8 {
    char pad0[0xe8];
    i32 f_e8;
    char pad1[0x178 - 0xec];
};

// from lb1 gameapi/unk_0066c280.cpp
void Teleports_ClearE8(WORLDINFO_s *world) {
    TeleportE8 *t = (TeleportE8 *)world->teleports;
    if (t != NULL) {
        for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
            t->f_e8 = 0;
        }
    }
}

extern "C++" u16 SeekRot(u16 cur, u16 tgt, f32 rate);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern i32 g_unk00933cc0;
extern "C" i32 editor_active;
extern "C" f32 SeekLinearF(f32 cur, f32 tgt, f32 step);
extern f32 FRAMETIME;

// from lb1 gameapi/unk_0066c280.cpp
void FUN_00644180(WORLDINFO_s *world) {
    TELEPORT *t = world->teleports;
    if (t != NULL) {
        for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
            for (i32 j = 0; j < 2; j++) {
                numtx_s *m = &t->mtx[j];
                nuhspecial_s *sp = &(&t->special_cc)[j];
                u16 *rot = &t->rot[j];
                *rot = SeekRot(*rot, rot[2], 5.0f);
                if (NuSpecialExistsFn(sp)) {
                    *m = *NuSpecialGetDrawMtx(sp);
                    NuMtxPreRotateX(m, *rot);
                }
            }
            if (g_unk00933cc0 != -1 && t->active) {
                i32 k;
                for (k = 0; k < HIGHGAMEOBJECT; k++) {
                    char *o = ((char *)Obj) + k * 0x15b0;
                    if ((o[0x1fc] & 1) && o[0x9c5] == g_unk00933cc0) {
                        break;
                    }
                }
                if (k == HIGHGAMEOBJECT) {
                    t->active = 0;
                }
            }
            f32 target;
            if (editor_active) {
                target = 1.0f;
            } else if (t->visible && t->enabled && !t->active) {
                target = 1.0f;
            } else {
                target = 0.0f;
            }
            if (t->f174 != target) {
                t->f174 = SeekLinearF(t->f174, target, (f32)(FRAMETIME * 4.0));
            }
        }
    }
}

#define TELEPORT_RESET_END(pos, mid, side, angle, x_rot, z_rot)                                                                            \
    {                                                                                                                                      \
        Teleport_SetOffset(&v);                                                                                                            \
        NuVecRotateY(&v, &v, angle);                                                                                                       \
        NuVecAdd(&side, &mid, &v);                                                                                                         \
        NuVecSub(&pos, &mid, &v);                                                                                                          \
        NewTerrPlatformsOff();                                                                                                             \
        f32 h = GameShadow(NULL, &pos, 0.2f, -1);                                                                                          \
        f32 d;                                                                                                                             \
        if (h != 2000000.0f && (d = NuFabs(h - pos.y)) < 0.2f) {                                                                           \
            pos.y = h + 0.005f;                                                                                                            \
            FindAnglesZX(&ShadNorm, &x_rot, &z_rot);                                                                                       \
        } else {                                                                                                                           \
            x_rot = z_rot = 0;                                                                                                             \
        }                                                                                                                                  \
    }

struct Objlb1x0066ce30Inner {
    char pad0[0xae];
    u8 fae;
};

struct Objlb1x0066ce30 {
    char pad0[0x9bc];
    Objlb1x0066ce30Inner *p9bc;
    char pad1[0x9da - 0x9c0];
    u8 f9da;
    char pad2[0x9e4 - 0x9db];
    u32 f9e4;
};

#define O66D(T, off) (*(T *)(o + (off)))
#undef O66D

struct ClearFlagInner {
    char pad0[0xb0];
    u8 low : 2;
    u8 bit2 : 1;
};

struct ClearFlagObj {
    u8 pad0[0x9a8 - 0x0];
    ClearFlagInner *inner;
    u8 pad9ac[0x9c5 - 0x9ac];
    char id;
};

// Partial view of a player object; only the fields FUN_lb1x0066da00 touches.
struct Unk0066da00Data {
    u32 u0;
    u32 flags; // 0x04
};

struct Unklb1x0066da00Obj {
    u8 pad0[0x54];
    Unk0066da00Data *data; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x1310 - 0x200];
    u8 flags1310; // 0x1310
};

void Unk_00644340(void) {
}

#define O66D(T, off) (*(T *)(o + (off)))
i32 SuperWeirdo(GameObject_s *object);
extern i32 g_unk00933cc0;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
extern f32 FRAMETIME;

struct Obj0066ce30Inner {
    char pad0[0xae];
    u8 fae;
};

struct Obj0066ce30 {
    u8 gap0[0x9a8 - 0x0];
    Obj0066ce30Inner *p9a8;
    u8 pad9ac[0x9c4 - 0x9ac];
    u8 f9c4;
    u8 pad9c5[0x9cc - 0x9c5];
    u32 f9cc;
};

i32 CurrentAnim(ANIMPACKET_s *packet);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern GAMECAMERA_s *GameCam;
struct Unk0062c540Target;
i32 ObjLandReady(GameObject_s *obj);
extern i32 g_unk009604a4;
i32 NetCharMatches(struct NetCharView *p, i32 v);
struct Unk0062bf50;
i32 IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
TELEPORT *FUN_00643de0(TpFindObj *object, f32 range, TELEPORT *only);
void FUN_0062c880(char *obj, i32 item, i32 flag);
struct Unk0062c540Obj;
Unk0062c540Target *FUN_0062c540(Unk0062c540Obj *o);
extern i32 g_unk00ad2614;
void PlayGruntSfx(GameObject_s *object);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960dc0;
extern i32 g_unk00936964;
extern i16 g_unk00961a48;

extern i32 g_unk00933cc0;

// from lb1 gameapi/unk_0066c280.cpp
void ClearInnerFlag4(GameObject_s *object) {
    ClearFlagObj *o = (ClearFlagObj *)object;
    if (g_unk00933cc0 != -1 && o->id == g_unk00933cc0) {
        if (o->inner && o->inner->bit2) {
            o->inner->bit2 = 0;
        }
    }
}

extern i32 g_unk00aae218;
extern GameObject_s *Player[8];

extern "C" i32 ZipUpWallShuffleContext;

struct Unk_GameObject1144 {
    u8 pad0[0xc];
    u32 flagsc; // 0x0c
};

// from lb1 gameapi/unk_0066c250.cpp
void FUN_00644350(GameObject_s *o, i32 arg2) {
    i32 start;
    i32 end;
    f32 blend;
    if (!(o->p54->model_flags & 0x40000)) {
        if (o->p1144 == NULL || !(o->p1144->flagsc & 0x400)) {
            if (SuperWeirdo(o) == 0) {
                return;
            }
        }
    }
    if (o->b9db == g_unk00933cc0) {
        if (o->b9d9 == 0) {
            u32 rot = (~(o->flags9e4 << 4) & 0x8000) | 0x4000;
            i32 i;
            for (i = 0; i < 2; i++) {
                if (NuSpecialExistsFn(&((TELEPORT *)o->techno)->doors[i]) != 0) {
                    f32 height = o->lower_position.y - ((TELEPORT *)o->techno)->ends[i].y;
                    f32 dy = NuFabs(height);
                    if ((f64)dy < (f64)0.4f && (f64)NuVecXZDistSqr(&o->v80, &((TELEPORT *)o->techno)->ends[i], 0) < (f64)(0.35f * 0.35f)) {
                        ((TELEPORT *)o->techno)->door_targets[i] = i == 0 ? -(u16)rot : (u16)rot;
                        if (!(o->saved_pitch & (1 << i))) {
                            o->saved_pitch |= (u16)(1 << i);
                            GameAudio_PlaySfx(0x81, &o->v80, 0, 0);
                            NewBuzzFrames((nupad_s *)o->p112c->pad, 2, 0);
                        }
                    } else if ((o->saved_pitch & (1 << i)) && !(o->saved_roll & (1 << i))) {
                        o->saved_roll |= (u16)(1 << i);
                        GameAudio_PlaySfx(0x82, &o->v80, 0, 0);
                        NewBuzzFrames((nupad_s *)o->p112c->pad, 1, 0);
                    }
                }
            }
        }
        switch (o->b9d9) {
            case 1: {
                blend = o->f98c - FRAMETIME;
                o->f98c = blend;
                if (blend <= 0.0f) {
                    TELEPORT *t;
                    nuvec_s *pa;
                    nuvec_s *pb;
                    blend = 1.0f;
                    o->b9d9 = 0;
                    FUN_00643ff0(o, &start, &end);
                    FUN_00644080((char *)o, start, end);
                    o->f98c = o->f998;
                    t = (TELEPORT *)o->techno;
                    pa = &t->points[start];
                    pb = &t->points[end];
                    (*(u16 *)&o->facing_angle) = o->yaw58 = o->u246 = (u16)NuAtan2D(pb->x - pa->x, pb->z - pa->z);
                } else {
                    blend = (f32)(1.0 - (f64)blend * 0.5);
                }
                {
                    i32 ia;
                    i32 ib;
                    if (o->flags9e4 & 0x800) {
                        ia = 1;
                        ib = ia + 1;
                    } else {
                        ia = 2;
                        ib = 1;
                    }
                    TELEPORT *t = (TELEPORT *)o->techno;
                    nuvec_s *pa = &t->points[ia];
                    nuvec_s *pb = &t->points[ib];
                    o->position.x = (pb->x - pa->x) * blend + pa->x;
                    o->position.y = (pb->y - pa->y) * blend + pa->y;
                    o->position.z = (pb->z - pa->z) * blend + pa->z;
                    o->velocity = v000;
                }
                break;
            }
            case 0: {
                i32 done = 0;
                TELEPORT *t;
                nuvec_s *pa;
                nuvec_s *pb;
                nuvec_s tgt;
                if (((i32 **)((struct CHARACTERMODEL_s *)o->p50)->model_data_b)[o->s9d0] == 0 ||
                    CurrentAnim((ANIMPACKET_s *)o->anim_packet) == o->s9d0) {
                    blend = o->f98c - FRAMETIME;
                    o->f98c = blend;
                    if (blend <= 0.0f) {
                        o->f98c = 0.0f;
                        o->b9db = (i8)0xff;
                        done = 1;
                        AlertSurroundingCreatures(o, &o->v80);
                    }
                }
                blend = 1.0f - o->f98c / o->f998;
                FUN_00643ff0(o, &start, &end);
                t = (TELEPORT *)o->techno;
                pa = &t->points[start];
                pb = &t->points[end];
                tgt.x = (pb->x - pa->x) * blend + pa->x;
                tgt.y = (pb->y - pa->y) * blend + pa->y;
                tgt.z = (pb->z - pa->z) * blend + pa->z;
                SeekVec(&o->position, &o->position, &tgt, 10.0f);
                o->velocity = v000;
                o->position.y += blend * 0.0025f;
                if (done) {
                    t = (TELEPORT *)o->techno;
                    if (!(t->sae & 4) && o->b9da == 0) {
                        i32 idx = (o->flags9e4 & 0x800) ? 1 : 2;
                        u32 m;
                        o->b9da = 1;
                        o->b9db = (i8)g_unk00933cc0;
                        o->b9d9 = 1;
                        o->f98c = 2.0f;
                        pa = &t->points[idx];
                        o->v8c = *pa;
                        o->position = *pa;
                        GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
                        m = ~(o->flags9e4 >> 11) & 1;
                        if (o->saved_roll & (1 << m)) {
                            return;
                        }
                        o->saved_roll |= 1 << m;
                    } else {
                        o->b24d = 0;
                        o->velocity.y = -0.1f;
                        t->active = 0;
                        if (o->saved_roll == 3) {
                            return;
                        }
                    }
                    GameAudio_PlaySfx(0x82, &o->v80, 0, 0);
                    NewBuzzFrames((nupad_s *)o->p112c->pad, 1, 0);
                }
                break;
            }
        }
    } else {
        TELEPORT *tgt;
        Unk0062c540Target *target;
        if (o->b24d == 0 || o->b257 != 0) {
            return;
        }
        if (!(o->b1fc & 0x80) && o->use_action != 3) {
            return;
        }
        if (!ObjLandReady(o)) {
            if (ZipUpWallShuffleContext == -1 || o->b9db != ZipUpWallShuffleContext) {
                if (!NetCharMatches((NetCharView *)o, g_unk00933cc0)) {
                    return;
                }
            }
        }
        if (IsUnk0062bf50Clear((Unk0062bf50 *)o, 0x21)) {
            TELEPORT *r = FUN_00643de0((TpFindObj *)o, 0.0f, 0);
            if (r) {
                FUN_0062c880((char *)o, (i32)(char *)r, 0x21);
            }
        }
        target = FUN_0062c540((Unk0062c540Obj *)o);
        if (!target) {
            return;
        }
        tgt = FUN_00643de0((TpFindObj *)o, 0.0f, (TELEPORT *)target);
        if (!tgt) {
            return;
        }
        if (NetCharMatches((NetCharView *)o, g_unk00933cc0)) {
            f32 rem = o->f98c - FRAMETIME;
            o->f98c = rem;
            if (rem <= 0.0f) {
                o->b9db = (i8)0xff;
                o->p9b0_9b0 = 0;
            }
        }
        if (!arg2 && !(NetCharMatches((NetCharView *)o, g_unk00933cc0) && o->p9b0_9b0)) {
            if (o->b1fc & 0x80) {
                o->flags1310 |= 0x40;
            }
            return;
        }
        {
            TELEPORT *t;
            nuvec_s *pa;
            nuvec_s *pb;
            o->b9db = (i8)g_unk00933cc0;
            o->techno = (struct TECHNO_s *)tgt;
            tgt->active = 1;
            o->b9e4_11 = g_unk00ad333c == 0;
            PlayGruntSfx(o);
            GameCam_Blend(0, 0.5f, 0.0f, 1);
            if (o->b1fc & 0x80) {
                Hint_SetComplete(g_unk00960dc0);
                Hint_SetComplete(g_unk00936964);
            }
            o->s9d0 = g_unk00961a48;
            o->b9d9 = 0;
            o->b9da = 0;
            FUN_00643ff0(o, &start, &end);
            FUN_00644080((char *)o, start, end);
            o->f98c = o->f998;
            t = (TELEPORT *)o->techno;
            pa = &t->points[start];
            pb = &t->points[end];
            (*(u16 *)&o->facing_angle) = (u16)NuAtan2D(pb->x - pa->x, pb->z - pa->z);
            o->velocity = v000;
            o->saved_pitch = 0;
            o->saved_roll = 0;
        }
    }
}

// from lb1 gameapi/unk_0066c280.cpp
i32 FUN_00644bc0(i16 *id) {
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40) != 0) {
        return 0;
    }
    if (*id == g_unk00936964) {
        if (WORLD->teleport_count != 0) {
            for (i32 i = 0; i < g_unk00aae218; i++) {
                GameObject_s *o = (GameObject_s *)Player[i];
                if (o != NULL && (o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 && (o->flags1fc & 0x80) != 0 &&
                    (o->p54->model_flags & 0x40000) == 0 && (char *)FUN_00643de0((TpFindObj *)o, 0.0f, NULL) != NULL) {
                    return 1;
                }
            }
        }
    } else if (WORLD->teleport_count > 0) {
        if ((Player[0] != NULL && (((GameObject_s *)Player[0])->flags1310 & 0x40) != 0) ||
            (Player[1] != NULL && (((GameObject_s *)Player[1])->flags1310 & 0x40) != 0)) {
            return 1;
        }
    }
    return 0;
}

i32 Teleport_ActivateRev(GIZMO *gizmo, i32 activate, i32 flags) {
    if (gizmo == NULL) {
        return 0;
    }
    TELEPORT *teleport = (TELEPORT *)gizmo->object;
    if (teleport == NULL) {
        return 0;
    }
    if ((flags & 1) != 0 && teleport->enabled != activate) {
        return 0;
    }
    if (activate != 0) {
        teleport->enabled = 0;
    } else if (teleport->enabled == 0) {
        teleport->enabled = 1;
    }
    return 1;
}

void Teleport_Activate(GIZMO *gizmo, i32 activate) {
    TELEPORT *teleport = (TELEPORT *)gizmo->object;
    if (activate != 0) {
        teleport->active = 0;
        teleport->enabled = 1;
    } else {
        teleport->enabled = 0;
    }
}

i32 Teleport_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_teleports : 0;
}

void Teleport_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL && world->teleports != NULL) {
        for (i32 i = 0; i < world->teleport_count; i++) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->teleports[i]);
        }
    }
}

char *Teleport_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return (char *)gizmo->object;
    }
    return NULL;
}

i32 Teleport_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        TELEPORT *teleport = (TELEPORT *)gizmo->object;
        switch (output_index) {
            case 0:
                if (teleport->active) {
                    return 1;
                }
                break;
            case 1:
                if (!teleport->active) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

char *Teleport_GetOutputName(GIZMO *gizmo, i32 output_index) {
    if ((u32)output_index <= 1) {
        return Teleport_OutputNames[output_index];
    }
    return NULL;
}

i32 Teleport_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

void Teleport_SetVisibility(GIZMO *gizmo, i32 visible) {
    ((TELEPORT *)gizmo->object)->visible = visible;
}

i32 Teleport_GetVisibility(GIZMO *gizmo) {
    if (gizmo != NULL && ((TELEPORT *)gizmo->object)->visible) {
        return 1;
    }
    return 0;
}

void Teleports_Draw(void *world, void *unused, f32 dt);

void Teleports_Reset(void *world, void *unused, void *progress);

i32 Teleports_Load(void *world, void *unused);

ADDGIZMOTYPE *Teleport_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "Teleport";
    addtype.prefix = Teleport_Prefix;
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = Teleport_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Teleport_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = Teleports_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Teleport_GetGizmoName;
    addtype.fns.get_output_fn = Teleport_GetOutput;
    addtype.fns.get_output_name_fn = Teleport_GetOutputName;
    addtype.fns.get_num_outputs_fn = Teleport_GetNumOutputs;
    addtype.fns.activate_fn = Teleport_Activate;
    addtype.fns.activate_rev_fn = Teleport_ActivateRev;
    addtype.fns.set_visibility_fn = Teleport_SetVisibility;
    addtype.fns.get_visibility_fn = Teleport_GetVisibility;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Teleports_AllocateProgressData;
    addtype.fns.clear_progress_fn = Teleports_ClearProgress;
    addtype.fns.store_progress_fn = Teleports_StoreProgress;
    addtype.fns.reset_fn = Teleports_Reset;
    addtype.fns.reserve_buffer_space_fn = Teleports_ReserveBufferSpace;
    addtype.fns.load_fn = Teleports_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    teleport_gizmotype_id = type_id;
    return &addtype;
}

// from lb1 legogame/unk_00679840.cpp
void Unk_00644f90(void) {
}

extern "C" nuvec_s ShadNorm;

void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

#define TELEPORT_RESET_INLINE(pos, mid, side, angle, x_rot, z_rot)                                                                         \
    {                                                                                                                                      \
        v.x = v.y = 0.0f;                                                                                                                  \
        v.z = 0.3f;                                                                                                                        \
        NuVecRotateY(&v, &v, angle);                                                                                                       \
        NuVecAdd(&side, &mid, &v);                                                                                                         \
        NuVecSub(&pos, &mid, &v);                                                                                                          \
        NewTerrPlatformsOff();                                                                                                             \
        f32 h = GameShadow(NULL, &pos, 0.2f, -1);                                                                                          \
        f32 d;                                                                                                                             \
        if (h != 2000000.0f && (d = NuFabs(h - pos.y)) < 0.2f) {                                                                           \
            pos.y = h + 0.005f;                                                                                                            \
            FindAnglesZX(&ShadNorm, &x_rot, &z_rot);                                                                                       \
        } else {                                                                                                                           \
            x_rot = z_rot = 0;                                                                                                             \
        }                                                                                                                                  \
    }

// from lb1 gameapi/unk_0066c250.cpp
void Teleports_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
    TELEPORT *t = world->teleports;
    nuvec_s v;
    if (t == NULL) {
        return;
    }
    for (i32 i = 0; i < world->teleport_count; i++, t++) {
        t->active = 0;
        t->visible = 1;
        t->enabled = 1;
        for (i32 k = 0; k < 2; k++) {
            t->rot_e4[k] = t->rot_e4[k + 2] = 0;
        }
        TELEPORT_RESET_INLINE(t->points[0], t->ends[0], t->points[1], t->saa, t->s16c, t->s170);
        TELEPORT_RESET_INLINE(t->points[3], t->ends[1], t->points[2], t->sac, t->s16e, t->s172);
        t->f174 = 0.0f;
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i % 32);
            t->visible = (progress->visible[word] & bit) != 0;
            t->enabled = (progress->enabled[word] & bit) != 0;
        }
    }
}

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_00645000(i32 angle) {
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
