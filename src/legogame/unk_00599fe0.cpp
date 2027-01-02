// legogame/unk_00599fe0.cpp: ported from lb1.
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/nucore/nustring.h"

struct Unklb1x_5a7_210Obj;

typedef struct TECHNO_s {
    u8 pad0[0x40 - 0x0];
    char name[0x10];  // 0x40
    nuvec_s position; // 0x50
    nuvec_s v5c;      // 0x5c
    f32 f68;          // 0x68
    f32 f6c;          // 0x6c
    void *p70;        // 0x70
    f32 f74;          // 0x74
    i16 s7c;          // 0x78
    u16 s7e;          // 0x7a
    u16 s80;          // 0x7c
    u8 b82;           // 0x7e
    u8 b83;           // 0x7f
    i32 i84;          // 0x80
    u16 s88;          // 0x84
    u8 pad8a[0x87 - 0x86];
    u8 active : 1;
    u8 visible : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 done : 1;
    u8 b5 : 1;         // 0x87
    char name8c[0x10]; // 0x88
    u8 pad9c[0xb4 - 0x98];
    struct Unklb1x_5a7_210Obj *pb8; // 0xb4
    f32 fbc;                        // 0xb8
    f32 fc0;                        // 0xbc
    f32 fc4;                        // 0xc0
} TECHNO;

typedef struct TECHNOPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
    u32 done[1];    // 0x08
} TECHNOPROGRESS;

static char *Techno_OutputNames[3] = {"Active", "Special Button Down", "Got Handle"};
i32 g_unk009332d4 = 1;

typedef struct TECHNOTYPE_s {
    char *name; // 0x00
    u8 pad4[0xf - 0x4];
    u8 b0f;   // 0x0f
    char b10; // 0x10, pickup platform type, -1 for none
    u8 pad11[0x12 - 0x11];
    u16 flags;
    u8 pad14[0x16 - 0x14];
    i16 rest_angle;
    u8 pad18[0x9b - 0x18];
} TECHNOTYPE;

struct PickupTypeView {
    u8 pad0[0x10 - 0x0];
    char b10;
};

struct PickupTechno {
    u8 pad0[0x78 - 0x0];
    PickupTypeView *type;
    u8 pad7c[0xc0 - 0x7c];
    i16 inst;
    u8 padc2[0xc4 - 0xc2];
};

struct PickupWorld {
    u8 pad0[0x517c - 0x0];
    PickupTechno *technos;
    i32 count;
};

struct TechnoViewFlags {
    char pad0[0x12];
    u16 flags;
};

struct TechnoViewTech {
    char pad0[0x78];
    TechnoViewFlags *type;
};

struct TechnoViewInfo {
    char pad0[0x13c];
    u8 f13c;
    char pad13d[0x148 - 0x13d];
    u32 f148;
};

struct TechnoViewOwner {
    char pad0[0x24];
    TechnoViewInfo *info;
};

struct TechnoViewExtra {
    char pad0[0x14];
    u8 f14;
};

struct TechnoViewWorld {
    char pad0[0x54];
    TechnoViewOwner *owner;
    char pad58[0x1144 - 0x58];
    TechnoViewExtra *extra;
};

struct Unklb1x_5a7_010World {
    char pad0[0x51ec];
    TECHNO *ents;
    i32 count;
};

struct Unk5a7140Ent {
    u8 pad0[0x50 - 0x0];
    f32 p50[3];
    f32 p5c[3];
    f32 f68;
    u8 pad6c[0x87 - 0x6c];
    u8 flags8b;
    u8 pad88[0xc4 - 0x88];
};

struct Unklb1x_5a7_140World {
    char pad0[0x51ec];
    Unk5a7140Ent *ents;
    i32 count;
};

struct Unklb1x_5a7_3d0Special {
    char pad0[0xe];
    u8 active;
    char padf;
};

struct Unklb1x_5a7_3d0SlotA {
    i16 id;
    i8 axis;
    u8 scale;
    u16 angle;
    u16 pad6;
    nuvec_s v;
};

struct Unklb1x_5a7_3d0SlotB {
    i16 id;
    char pad2[6];
    nuvec_s v;
};

struct Unklb1x_5a7_3d0Type {
    char pad0[0x12];
    u16 f12;
    char pad14[0x16 - 0x14];
    i16 id16;
    char pad18[0x1c - 0x18];
    Unklb1x_5a7_3d0SlotA a[4];
    Unklb1x_5a7_3d0SlotB b[2];
};

struct Unklb1x_5a7_3d0PlayerRec {
    char pad0[0x13c];
    u32 f13c;
    char pad140[0x148 - 0x140];
    u32 f148;
};

struct Unklb1x_5a7_3d0PlayerMid {
    char pad0[0x24];
    Unklb1x_5a7_3d0PlayerRec *rec;
};

struct Unklb1x_5a7_3d0Link {
    char pad0[0x14];
    u8 b14;
};

struct Unklb1x_5a7_3d0Player {
    char pad0[0x54];
    Unklb1x_5a7_3d0PlayerMid *mid;
    char pad58[0x1144 - 0x58];
    Unklb1x_5a7_3d0Link *link;
};

struct Unk5a73d0Ent {
    u8 pad0[0x50 - 0x0];
    nuvec_s p50;
    nuvec_s p5c;
    f32 f68;
    u8 pad6c[0x74 - 0x6c];
    Unklb1x_5a7_3d0Type *type;
    i16 s78;
    i16 s7a;
    i16 s7c;
    u8 pad7e[0x84 - 0x7e];
    i16 s84;
    u8 pad86[0x87 - 0x86];
    u8 flags8b;
    u8 pad88[0xbc - 0x88];
    f32 fbc;
    u8 padc0[0xc4 - 0xc0];
};

struct Unklb1x_5a7_3d0World {
    char pad0[0x2b04];
    Unklb1x_5a7_3d0Special *specials;
    char pad2b08[0x51ec - 0x2b08];
    Unk5a73d0Ent *ents;
    i32 count;
};

struct Unklb1x_5a7_210Obj {
    char pad0[0x1fc];
    u32 flags1fc; // 0x1fc
    char pad200[0x257 - 0x200];
    u8 b257; // 0x257
    char pad258[0x9bc - 0x258];
    TECHNO *techno; // 0x9bc
    char pad9c0[0x9db - 0x9c0];
    i8 context; // 0x9db
    char pad9dc[0x1418 - 0x9dc];
    u32 flags1418; // 0x1418
    char pad141c[0x1648 - 0x141c];
};

// from lb1 gameapi/unk_005a63a0.cpp
void Technos_EarlyUpdate(WORLDINFO_s *world) {
    if (world && world->technos) {
        i32 i;
        TECHNO *techno = world->technos;
        for (i = 0; i < world->techno_count; i++, techno++) {
            techno->b2 = 0;
            techno->b5 = 0;
            techno->f74 = 0.0f;
            techno->p70 = 0;
        }
        GameObject_s *o = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && !o->b257 && o->b9db == LEGOCONTEXT_TECHNO) {
                TECHNO *controlled = o->techno;
                if (controlled) {
                    controlled->p70 = o;
                }
            }
        }
    }
}

struct TechnoConfigSlot {
    i16 id;
    i8 turn_axis;
    u8 turn_scale;
    u16 angle;
    u16 pad6;
    nuvec_s offset;
};

struct TechnoConfigView {
    nuvec_s ground_position; // 0x00
    i16 animation;           // 0x0c
    u8 flags;                // 0x0e
    i8 movement;             // 0x0f
    i8 plat_type;            // 0x10
    u8 pad11;
    i16 pulse_object; // 0x12
    i16 s14;
    i16 rest_angle;            // 0x16
    TechnoConfigSlot slots[6]; // 0x18
    char *sfx_name_90;
    char *sfx_name_94;
    i16 sfx_98;
    i16 sfx_9a;
};

extern TechnoConfigView g_unk00933238;
char *g_unk00933234 = (char *)&g_unk00933238;
TechnoConfigView g_unk00933238 = {
    {0.0f, 0.0f, 0.0f}, -1, 0, -1, 0, 0, -1, -1, 0, {{-1}, {-1}, {-1}, {-1}, {-1}, {-1, 9}}, NULL, NULL, -1, -1};

extern f32 FRAMETIME;
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *special, numtx_s *mtx, f32 alpha);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 yaw, u16 s80, f32 size, f32 alpha, i32, i32);

// from lb1 gameapi/unk_005a63a0.cpp
static void FUN_00599c90(TECHNO *techno, numtx_s *mtx, i32 index) {
    i8 axis = ((TechnoConfigView *)g_unk00933234)->slots[index].turn_axis;
    if (axis != 0) {
        u16 turn;
        if (axis < 0) {
            turn = -(((TechnoConfigView *)g_unk00933234)->slots[index].turn_scale * techno->s88);
        } else {
            turn = ((TechnoConfigView *)g_unk00933234)->slots[index].turn_scale * techno->s88;
        }
        turn += ((TechnoConfigView *)g_unk00933234)->slots[index].angle;
        if (((TechnoConfigView *)g_unk00933234)->slots[index].turn_axis == 1) {
            NuMtxSetRotationX(mtx, turn);
        } else if (axis == 2) {
            NuMtxSetRotationY(mtx, turn);
        } else {
            NuMtxSetRotationZ(mtx, turn);
        }
        NuMtxTranslate(mtx, &((TechnoConfigView *)g_unk00933234)->slots[index].offset);
    } else {
        NuMtxSetTranslation(mtx, &((TechnoConfigView *)g_unk00933234)->slots[index].offset);
    }
    NuMtxRotateY(mtx, (u16)techno->s7c);
    NuMtxTranslate(mtx, &techno->position);
}

// from lb1 gameapi/unk_005a63a0.cpp
void Technos_Draw(WORLDINFO_s *world) {
    TECHNO *techno = world->technos;
    numtx_s mtx;
    f32 pulse;
    i32 n;
    i32 i;
    i32 a;
    if (techno == 0) {
        return;
    }
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    pulse = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 0.15f + 0.85f;
    for (n = 0; n < world->techno_count; n++, techno++) {
        if (!techno->visible) {
            continue;
        }
        for (i = 0; i < 4; i++) {
            if (i != 3 || techno->done) {
                i16 id = ((TechnoConfigView *)g_unk00933234)->slots[i].id;
                if (id != -1 && world->lev_objs[id].active) {
                    FUN_00599c90(techno, &mtx, i);
                    NuSpecialDrawAt(&world->lev_objs[((TechnoConfigView *)g_unk00933234)->slots[i].id].special, &mtx);
                    if (i == 3 && techno->active) {
                        i32 pulse_id = ((TechnoConfigView *)g_unk00933234)->pulse_object;
                        if (pulse_id != -1 && world->lev_objs[pulse_id].active) {
                            NuSpecialDrawAtAlpha(&world->lev_objs[pulse_id].special, &mtx, pulse);
                        }
                    }
                }
            }
        }
        for (i = 0; i < 2; i++) {
            i16 id = ((TechnoConfigView *)g_unk00933234)->slots[i + 4].id;
            if (id != -1 && world->lev_objs[id].active) {
                a = (i32)((1.0 - (NuCosApprox(-(i32)(techno->f68 * -32768.0)) + 1.0f) * 0.5) * 29127.0);
                NuMtxSetRotationY(&mtx, i != 0 ? -a : a);
                NuMtxTranslate(&mtx, &((TechnoConfigView *)g_unk00933234)->slots[i + 4].offset);
                NuMtxRotateY(&mtx, (u16)techno->s7c);
                NuVecAdd((nuvec_s *)&mtx.m30, (nuvec_s *)&mtx.m30, &techno->position);
                NuSpecialDrawAt(&world->lev_objs[((TechnoConfigView *)g_unk00933234)->slots[i + 4].id].special, &mtx);
            }
        }
        if (techno->fc0 > 0.0f) {
            FloorTarget_Draw(world, &techno->v5c, techno->s7e, techno->s80, techno->fc0, 1.0f, -1, -1);
        }
    }
}

i32 Technos_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_technos;
    }
    return 0;
}

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

typedef struct ATTRACTO_s {
    numtx_s transform;
    char name[0x10];
    nuvec_s pos;
    u16 angle;
    u8 capacity;
    u8 collected_count;
    i16 platform_id;
    i8 f62;
    u8 active : 1;
    u8 visible : 1;
    u8 filled : 1;
    u8 drawn : 1;
    nuvec_s active_position;
    f32 scale;
    f32 timer;
    u16 ground_angle_z;
    u16 ground_angle_x;
    u8 pad7c[0xc4 - 0x7c];
} ATTRACTO;

// from lb1 legogame/unk_0040a860.cpp
void Technos_AddGizmos(GIZMOSYS *gizmo_sys, i32 type, void *context, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    for (i32 i = 0; i < world->techno_count; i++) {
        if (NuStrLen(world->technos[i].name) != 0) {
            AddGizmo(gizmo_sys, type, NULL, &world->technos[i]);
        }
    }
}

char *Techno_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TECHNO *)gizmo->object)->name : NULL;
}

i32 Techno_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

char *Techno_GetOutputName(GIZMO *gizmo, i32 output_index) {
    if ((u32)output_index <= 2) {
        return Techno_OutputNames[output_index];
    }
    return "Unknown";
}

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// from lb1 gameapi/unk_005a63c0.cpp
void *Technos_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TECHNOPROGRESS));
}

// from lb1 gameapi/unk_005a63c0.cpp
void Technos_ClearProgress(void *world, void *progress_ptr) {
    TECHNOPROGRESS *progress = (TECHNOPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
        progress->done[0] = 0;
    }
}

// from lb1 gameapi/unk_005a63c0.cpp
void Technos_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TECHNOPROGRESS *progress = (TECHNOPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Technos_ClearProgress(NULL, progress);
    if (world != NULL && world->technos != NULL) {
        TECHNO *techno = world->technos;
        for (i32 i = 0; i < world->techno_count; i++, techno++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!techno->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!techno->active) {
                progress->active[word] &= ~bit;
            }
            if (techno->done) {
                progress->done[word] |= bit;
            }
        }
    }
}

// from lb1 gameapi/unk_005a63c0.cpp
nuvec_s *Techno_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((TECHNO *)gizmo->object)->position;
    }
    return NULL;
}

struct Unk5a7970Anim {
    char pad0[0xe];
    u8 flags12;
    char pad13[0x9a - 0xf];
    i16 sfx;
};

struct Unklb1x_5a7_970Vt {
    char pad0[0x34];
    char *f34;
};

struct Unklb1x_5a7_970Gz {
    Unklb1x_5a7_970Vt *vt;
    char pad4[2];
    u8 type;
};

struct Unk5a7970Ent {
    u8 pad0[0x50 - 0x0];
    nuvec_s pos;
    u8 pad5c[0x74 - 0x5c];
    f32 f74;
    Unk5a7970Anim *anim;
    u8 pad7c[0x7f - 0x7c];
    u8 f7f;
    u8 f80;
    u8 pad81[0x87 - 0x81];
    u8 f87;
    u8 pad88[0xb4 - 0x88];
    Unklb1x_5a7_970Gz *gz;
};

struct Unk5a7970Obj {
    char pad0[8];
    char packet[0x9a8 - 8];
    Unk5a7970Ent *ent;
    char pad9c0[0x9ba - 0x9ac];
    i16 f9d0;
    char pad9d2[0x9c5 - 0x9bc];
    i8 f9db;
    char pad9dc[0x1114 - 0x9c6];
    void **pad;
};

struct Unk5a7970Vt {
    char pad0[0x34];
    char *f34;
};

struct Unk5a7970Gz {
    Unk5a7970Vt *vt;
    char pad4[2];
    u8 type;
};

extern i32 obstacle_gizmotype_id;
void PlaySfxById(i32 sfx_id, nuvec_s *position);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 FRAMETIME;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);

// from lb1 gameapi/unk_005a63c0.cpp
i32 FUN_0059a1c0(Unk5a7970Obj *obj, i32 anim, f32 *out) {
    if (LEGOCONTEXT_TECHNO != -1 && obj->f9db == LEGOCONTEXT_TECHNO && obj->ent != 0 && anim != -1 && obj->f9d0 == anim &&
        AnimPlaying((ANIMPACKET_s *)obj->packet, anim, 0, 0) != 0) {
        i32 kind = -1;
        Unk5a7970Gz *gz = (Unk5a7970Gz *)obj->ent->gz;
        if (gz != 0 && obj->ent->f7f == 3 && gz->type == obstacle_gizmotype_id) {
            kind = *(i32 *)(gz->vt->f34 + 0x18);
        }
        f32 val = obj->ent->f74;
        *out = val;
        if (!(obj->ent->f87 & 0x20)) {
            if (val < 0.0f ? (kind == 0 || (obj->ent->f80 & 1)) : (val > 0.0f && kind == 2)) {
                PlaySfxById(((Unk5a7970Anim *)g_unk00933234)->sfx, &obj->ent->pos);
                if (ParticlesPerSecond(NuFabs(*out) * 2.5, FRAMETIME) > 0) {
                    NewBuzzFrames((nupad_s *)(*obj->pad), 1, 0);
                } else {
                    *out = 0.0f;
                }
            }
        }
        if (((Unk5a7970Anim *)g_unk00933234)->flags12 & 4) {
            *out = -*out;
        }
        if (*out < -1.0f) {
            *out = -1.0f;
        } else if (*out > 1.0f) {
            *out = 1.0f;
        }
        return 1;
    }
    return 0;
}

struct Unk5a7b30Obj {
    u8 pad0[0x7f - 0x0];
    u8 kind;
    u8 pad80[0xb4 - 0x80];
    void *target;
};

struct TechnoTarget_s {
    u8 pad0[0x7f - 0x0];
    u8 target_mode;
    u8 pad80[0x88 - 0x80];
    char target_name[0x20];
    u8 special[0xc];
    void *controlled;
};

void *Technos_FindTgt(struct TechnoTarget_s *techno);

struct Unk5a7b30Target {
    char pad0[0x1fc];
    u32 flags;
};

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// from lb1 gameapi/unk_005a63c0.cpp
i32 Unk5a7b30(Unk5a7b30Obj *obj) {
    if (obj) {
        if (obj->target == 0) {
            Technos_FindTgt((struct TechnoTarget_s *)obj);
        }
        switch (obj->kind) {
            case 1: {
                Unk5a7b30Target *t = (Unk5a7b30Target *)obj->target;
                if (t && (t->flags & 1) && (t->flags & 0x1000)) {
                    return 1;
                }
                break;
            }
            case 2:
                if (NuSpecialGetVisibilityFn((nuhspecial_s *)obj->target)) {
                    return 1;
                }
                break;
            case 3:
                if (obj->target != 0) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

extern GameObject_s *Player[8];

struct TechnoType_005a7e40 {
    u8 gap0[0x12 - 0x0];
    u16 flags12;
    u8 gap14[0x16 - 0x14];
    i16 angle1a;
    u8 pad18[0x54 - 0x18];
    i16 s54;
};

struct TechnoView_0059a400 {
    u8 gap0[0x68 - 0x0];
    f32 f68;
    u8 gap6c[0x74 - 0x6c];
    f32 f74;
    TechnoType_005a7e40 *type;
    u8 gap7c[0x7f - 0x7c];
    u8 target_mode;
    u8 flags84;
    u8 pad81[0x84 - 0x81];
    u16 angle88;
    u8 pad86[0x87 - 0x86];
    u8 flags8b;
    u8 pad88[0xb4 - 0x88];
    void *controlled_object;
    f32 fbc;
    f32 fc0;
    u8 padc0[0xc4 - 0xc0];
};

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 gameapi/unk_005a63c0.cpp
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, GameObject_s **operator_object) {
    GAMEPAD_s **pad = (GAMEPAD_s **)pad_;
    if (LEGOCONTEXT_TECHNO == -1) {
        return 0;
    }
    for (i32 index = 0; index < 8; ++index) {
        if (Player[index] != 0 && Player[index]->b9db == LEGOCONTEXT_TECHNO && Player[index]->techno != 0) {
            TechnoView_0059a400 *techno = (TechnoView_0059a400 *)Player[index]->techno;
            if ((techno->target_mode == 2 && NuSpecialCompare((nuhspecial_s *)target, (nuhspecial_s *)techno->controlled_object) != 0) ||
                Player[index]->techno->pb8 == target) {
                if (pad != 0) {
                    *pad = (GAMEPAD_s *)Player[index]->p112c;
                }
                if (operator_object != 0) {
                    *operator_object = Player[index];
                }
                return 1;
            }
        }
    }
    return 0;
}

// from lb1 gameapi/unk_005a63c0.cpp
char *Unk_0059a4b0(char *obj) {
    if (LEGOCONTEXT_TECHNO != -1 && obj) {
        char *o = *(char **)(obj + 0x70);
        if (o && *(signed char *)(o + 0x9c5) == LEGOCONTEXT_TECHNO && *(char **)(o + 0x9a8) == obj) {
            return o;
        }
    }
    return 0;
}

struct Unk678170Target {
    u8 pad0[0x5c - 0x0];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
};

struct Unk678170Obj {
    u8 pad0[0x5c - 0x0];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    u8 pad68[0x9a8 - 0x68];
    Unk678170Target *target;
    u8 pad9ac[0x13a4 - 0x9ac];
    f32 f13a4;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 f13ac;
};

// from lb1 gameapi/unk_006763d0.cpp
i32 FUN_0059a4f0(Unk678170Obj *o) {
    Unk678170Target *t = o->target;
    o->f13a4 = (t->f5c - o->f5c) * 5.0;
    o->f13ac = (t->f64 - o->f64) * 5.0;
    return 0;
}

struct ViewA_0059a530 {
    u8 gap0[0x78 - 0x0];
    char *p78;
    u8 pad7c[0x87 - 0x7c];
    u8 f87;
};

void Hint_SetComplete(i32 id);
extern i32 g_unk00936998;

// from lb1 gameapi/unk_005a63c0.cpp
void FUN_0059a530(ViewA_0059a530 *a, GameObject_s *b) {
    a->f87 |= 0x10;
    NewBuzzFrames(b->p112c->pad, 2, 0);
    PlaySfxById(*(i16 *)(g_unk00933234 + 0x98), (nuvec_s *)((char *)b + 0x80));
    if (b->flags1fc & 0x80) {
        Hint_SetComplete(g_unk00936998);
    }
}

struct HINT_0059a590 {
    i16 id;
    u8 pad2[0x16 - 0x2];
    u8 done; // 0x16
};

extern i32 g_unk0093699c;
extern i32 g_unk009369a0;
extern i32 g_unk009369a4;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 ActivePlayerInRange(nuvec_s *position, f32 range, f32 *distance);

// Is the hint about a techno due?
i32 FUN_0059a590(HINT_0059a590 *hint) {
    WORLDINFO_s *world;
    TECHNO *techno;
    i32 i;
    if (hint->done) {
        return 0;
    }
    world = WorldInfo_CurrentlyActive();
    techno = world->technos;
    if (techno == 0) {
        return 0;
    }
    for (i = 0; i < world->techno_count; i++, techno++) {
        if (techno->active && techno->visible && techno->b2) {
            if (((TechnoConfigView *)g_unk00933234)->slots[3].id != -1) {
                if (Unk_0059a4b0((char *)techno)) {
                    if (techno->done && !(techno->i84 & 1) && g_unk009369a0 != -1 && hint->id == g_unk009369a0 &&
                        ActivePlayerInRange(&techno->v5c, 0.4f * 0.4f, 0)) {
                        return 1;
                    }
                } else if (!techno->done) {
                    if (g_unk00936998 != -1 && hint->id == g_unk00936998 && ActivePlayerInRange(&techno->v5c, 0.4f * 0.4f, 0)) {
                        return 1;
                    }
                } else if (ActivePlayerInRange(&techno->v5c, 0.4f * 0.4f, 0) && g_unk0093699c != -1 && hint->id == g_unk0093699c &&
                           ActivePlayerInRange(&techno->v5c, 0.4f * 0.4f, 0)) {
                    return 1;
                }
            } else if (g_unk009369a4 != -1 && hint->id == g_unk009369a4 && ActivePlayerInRange(&techno->v5c, 0.4f * 0.4f, 0)) {
                return 1;
            }
        }
    }
    return 0;
}

void *Technos_FindTgt(struct TechnoTarget_s *techno);
extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
extern "C" void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo);

struct TechnoWorldView {
    u8 pad0[0x2ad8 - 0x0];
    GIZMOSYS_s *gizmo_sys;
};

// from lb1 gameapi/unk_005a63c0.cpp
void *FUN_0059a740(char *obj) {
    if (obj == 0) {
        return 0;
    }
    if (*(void **)(obj + 0xb4) == 0) {
        Technos_FindTgt((struct TechnoTarget_s *)obj);
    }
    switch (*(u8 *)(obj + 0x7f)) {
        case 1:
            return *(char **)(obj + 0xb4) + 0x80;
        case 2:
            return NuSpecialGetPos(*(nuhspecial_s **)(obj + 0xb4));
        case 3:
            return GizmoGetPos(((TechnoWorldView *)WORLD)->gizmo_sys, *(GIZMO **)(obj + 0xb4));
    }
    return 0;
}

extern i32 obstacle_gizmotype_id;
extern LEVELDATA_s *g_unk009c395c;
struct GIZOBSTACLE_s;
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 direction);
extern GameObject_s *player;
extern GameObject_s *player2;
struct CHARACTERMODEL_s;
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
f32 SeekLinearF(f32 value, f32 target, f32 step);
u16 TurnRot(u16 angle, u16 target, i32 rate, i32 *done);
void *AddPulseGameMsg(void *position, f32 scale);

struct TechnoObstaclePart {
    u8 pad0[0x18];
    i32 state; // 0x18
};

struct TechnoObstacleView {
    u8 pad0[0x34];
    TechnoObstaclePart *parts; // 0x34
    u8 pad38[0xc0 - 0x38];
    u8 type; // 0xc0
};

// from lb1 gameapi/unk_005a63a0.cpp
void Technos_LateUpdate(WORLDINFO_s *world, void *unused, f32 dt) {
    if (world == 0) {
        return;
    }
    TECHNO *techno = world->technos;
    if (techno == 0) {
        return;
    }
    for (i32 i = 0; i < world->techno_count; i++, techno++) {
        if (techno->active && !(techno->i84 & 1) && techno->pb8 && techno->b83 == 3 &&
            ((GIZMO *)techno->pb8)->type_id == obstacle_gizmotype_id) {
            TechnoObstacleView *obstacle = (TechnoObstacleView *)((GIZMO *)techno->pb8)->object;
            if (obstacle->type == 4 && techno->p70 == 0 && obstacle->parts->state != 0) {
                GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obstacle, -1.0f);
                techno->b5 = 1;
            }
        }

        f32 target = techno->b2 ? 1.0f : 0.0f;
        techno->f68 = SeekLinearF(techno->f68, target, FRAMETIME * 2.5);

        if (((TechnoConfigView *)g_unk00933234)->slots[3].id != -1) {
            GameObject_s *o = (GameObject_s *)Unk_0059a4b0((char *)techno);
            f32 *time;
            if (o && ((void **)o->p50->p0c)[o->s9d0] && (time = AnimPlaying((ANIMPACKET_s *)o->anim_packet, o->s9d0, 0, 0)) != 0) {
                f32 ratio = (f32)((*time - 1.0) / (AnimEndFrame((CHARACTERMODEL_s *)o->p50, o->s9d0) - 1.0));
                i32 turn = (i32)(ratio * 65536.0);
                TechnoConfigView *config = (TechnoConfigView *)g_unk00933234;
                if (config->flags & 0x20) {
                    turn /= 2;
                }
                if (config->flags & 4) {
                    turn = -turn;
                }
                techno->s88 = (u16)(config->rest_angle + (u16)turn);
            } else if (techno->s88 != ((TechnoConfigView *)g_unk00933234)->rest_angle) {
                techno->s88 = TurnRot(techno->s88, ((TechnoConfigView *)g_unk00933234)->rest_angle, 0x20000, 0);
            }
        }

        if (techno->done) {
            target = 0.0f;
        } else if (player && (PlayerItems_GetAllCarriedItemFlags(player) & 0x200)) {
            target = 1.0f;
        } else if (player2 && (PlayerItems_GetAllCarriedItemFlags(player2) & 0x200)) {
            target = 1.0f;
        } else {
            target = 0.0f;
        }
        if (WORLD->current_level == g_unk009c395c && player && NuVecDistSqr(&player->v80, &techno->v5c, 0) > 100.0) {
            target = 0.0f;
        }
        if (techno->fbc != target) {
            techno->fbc = SeekLinearF(techno->fbc, target, FRAMETIME * 3.0);
        }
        if (techno->fbc > 0.0f) {
            numtx_s mtx;
            FUN_00599c90(techno, &mtx, 3);
            AddPulseGameMsg(&mtx.m30, techno->fbc);
        }

        target = 0.0f;
        if (techno->active) {
            if (techno->done) {
                target = 1.0f;
            } else if (techno->fbc > 0.0f) {
                target = 0.5f;
            }
        }
        if (techno->fc0 != target) {
            techno->fc0 = SeekLinearF(techno->fc0, target, FRAMETIME * 3.0);
        }
    }
}

struct TechnoView_005a7bd0 {
    u8 gap0[0x68 - 0x0];
    f32 f68;
    u8 gap6c[0x74 - 0x6c];
    f32 f74;
    TechnoType_005a7e40 *type;
    u8 gap7c[0x7f - 0x7c];
    u8 target_mode;
    u8 flags84;
    u8 pad81[0x84 - 0x81];
    u16 angle88;
    u8 pad86[0x87 - 0x86];
    u8 flags8b;
    u8 pad88[0xb4 - 0x88];
    void *controlled_object;
    f32 fbc;
    f32 fc0;
    u8 padc0[0xc4 - 0xc0];
};

extern GIZMOTYPES_s *gizmotypes;
char *Unk_0059a4b0(char *obj);
extern u32 g_unk00933130;

// from lb1 gameapi/unk_005a63c0.cpp
i32 Techno_GetOutput(GIZMO_s *gizmo, i32 output, i32 unused) {
    if (gizmo && gizmo->object) {
        TechnoView_005a7bd0 *techno = (TechnoView_005a7bd0 *)gizmo->object;
        if (!(techno->flags8b & 2) || !(techno->flags8b & 1) || !techno->controlled_object) {
            return 0;
        }
        switch (output) {
            case 0:
                switch (techno->target_mode) {
                    case 0:
                    case 2:
                        return 0;
                    case 1:
                        if (techno->flags8b & 8) {
                            return 1;
                        }
                        return 0;
                    case 3:
                        if (NuStrICmp(gizmotypes->types[((GIZMO *)techno->controlled_object)->type_id].name, "GIZOBSTACLE") == 0) {
                            return *(i32 *)(*(char **)((char *)((GIZMO *)techno->controlled_object)->object + 0x34) + 0x18) == 2;
                        }
                        break;
                }
                break;
            case 1: {
                GameObject_s *o = (GameObject_s *)Unk_0059a4b0((char *)techno);
                if (o) {
                    if (!(o->b1fc & 0x80)) {
                        if (o->use_action == 2) {
                            return 1;
                        }
                    } else {
                        if (((u32 *)o->p112c)[1] & g_unk00933130) {
                            return 1;
                        }
                        if (o->techno->f74 > 0.0f) {
                            return 1;
                        }
                    }
                }
                break;
            }
            case 2:
                if (techno->flags8b & 0x10) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

struct Unk5a7010World {
    u8 gap0[0x517c - 0x0];
    TECHNO *ents;
    i32 count;
};

void Technos_EarlyUpdate(WORLDINFO_s *world);
void Technos_LateUpdate(WORLDINFO_s *world, void *unused, f32 dt);
void Technos_Draw(WORLDINFO_s *world);
void Techno_Activate(GIZMO *gizmo, i32 active);
void Techno_SetVisibility(GIZMO *gizmo, i32 visible);
void Technos_Reset(Unk5a7010World *world, i32 unused, u32 *mask);
void *Technos_ReserveBufferSpace(WORLDINFO_s *world);
i32 Technos_Load(void *world, void *unused);
extern i32 techno_gizmotype_id;

// from lb1 gameapi/unk_005a63c0.cpp
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id) {
    static char *name = "Techno";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(TECHNOPROGRESS);
    addtype.fns.get_max_gizmos_fn = Technos_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Technos_AddGizmos;
    addtype.fns.early_update_fn = ((void (*)(void *, void *, f32))Technos_EarlyUpdate);
    addtype.fns.late_update_fn = ((void (*)(void *, void *, f32))Technos_LateUpdate);
    addtype.fns.draw_fn = ((void (*)(void *, void *, f32))Technos_Draw);
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Techno_GetGizmoName;
    addtype.fns.get_output_fn = Techno_GetOutput;
    addtype.fns.get_output_name_fn = Techno_GetOutputName;
    addtype.fns.get_num_outputs_fn = Techno_GetNumOutputs;
    addtype.fns.activate_fn = Techno_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = Techno_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = Techno_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Technos_AllocateProgressData;
    addtype.fns.clear_progress_fn = Technos_ClearProgress;
    addtype.fns.store_progress_fn = Technos_StoreProgress;
    addtype.fns.reset_fn = ((void (*)(void *, void *, void *))Technos_Reset);
    addtype.fns.reserve_buffer_space_fn = ((void *(*)(void *))Technos_ReserveBufferSpace);
    addtype.fns.load_fn = Technos_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    techno_gizmotype_id = type_id;
    return &addtype;
}

u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
extern "C" TECHNO *Techno_FindNearest(WORLDINFO_s *world, nuvec_s *position, GameObject_s *object, f32 *distance);
struct Unk00609660;
bool IsUnk0062bf50Clear(Unk00609660 *object, i32 kind);
struct Unk00609b50Target;
struct Unk00609b50Obj;
Unk00609b50Target *FUN_00609b50(Unk00609b50Obj *object);
void FUN_00609ef0(char *object, i32 glow_object, i32 kind);
extern "C" i32 ObjLandReady(GameObject_s *object);
void FUN_00599240(char *techno, char *object);
struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 start, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32, i32);
f32 AnimDuration(i32 character, i32 animation, f32 start, f32 end, i32 mode);
extern u32 g_unk00933134;
extern i32 g_playeritem_lb1x_960_550;
extern i16 g_unk00934bb8;
extern f32 g_unk00a927f0[];

// from lb1 gameapi/unk_005a63a0.cpp
void FUN_0059adb0(WORLDINFO_s *world, GameObject_s *player) {
    TECHNO *techno;
    f32 dist;
    f32 radius;
    f32 near_radius;
    i32 able = 0;
    if (LEGOCONTEXT_TECHNO == -1) {
        return;
    }
    u32 was_near = player->near_techno;
    player->near_techno = 0;
    if ((player->b1fc & 0x80) || player->use_action == 2) {
        if (!(((TechnoConfigView *)g_unk00933234)->flags & 2) || (player->p1144 != NULL && (((u8 *)player->p1144)[0xc] & 0x20))) {
            able = 1;
        }
    }
    if (player->b9db == LEGOCONTEXT_TECHNO) {
        if (player->techno != NULL) {
            dist = NuVecDistSqr(&player->lower_position, &player->techno->v5c, 0);
            radius = player->radius;
            radius = (f32)(radius + 0.25);
            if (dist > radius * radius) {
                player->b9db = -1;
                return;
            }
        }
        player->techno->p70 = player;
        player->techno->b2 = 1;
        if (((void **)player->p50->p0c)[player->s9d0] != 0 && AnimPlaying((ANIMPACKET_s *)player->anim_packet, player->s9d0, 1, 0) == 0) {
            return;
        }
        player->f98c = FRAMETIME + player->f98c;
        if (!(((u32 *)player->p112c)[2] & g_unk00933134) && able && player->techno->active) {
            FUN_00599240((char *)player->techno, (char *)player);
            return;
        }
        if (player->techno->f6c > 0.0f) {
            GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
        }
        player->b9ed_lo = 1;
        player->b9db = -1;
        if (((TechnoConfigView *)g_unk00933234)->flags & 1) {
            player->facing_angle += 0x8000;
        }
        FUN_00599240((char *)player->techno, 0);
        return;
    }
    if (!able) {
        return;
    }
    radius = (f32)(player->radius + 0.25);
    near_radius = (f32)(radius * 2.5);
    if (((i32(*)(Unk00609660 *, i32))IsUnk0062bf50Clear)((Unk00609660 *)player, 0x1e)) {
        techno = Techno_FindNearest(world, &player->lower_position, player, &dist);
        if (techno != NULL && dist < near_radius * near_radius) {
            techno->b2 = 1;
            player->near_techno = 1;
            if (!techno->done && techno->b2 && (PlayerItems_GetAllCarriedItemFlags(player) & 0x200) && !was_near) {
                Unk_005d8120((u8 *)player, 0x200, 0, 1, 0);
            }
            if (dist < radius * radius) {
                if (techno->done) {
                    if (Unk5a7b30((Unk5a7b30Obj *)techno)) {
                        FUN_00609ef0((char *)player, (i32)techno, 0x1e);
                    }
                } else if (PlayerItems_GetAllCarriedItemFlags(player) & 0x200) {
                    FUN_00609ef0((char *)player, (i32)techno, 0x1e);
                }
            }
        }
    }
    if (player->glow_object != NULL && player->glow_kind == 0x1e) {
        techno = (TECHNO *)FUN_00609b50((Unk00609b50Obj *)player);
        if (techno != NULL) {
            dist = NuVecDistSqr(&player->lower_position, &techno->v5c, 0);
            if (player->b24d != 0 && ObjLandReady(player)) {
                if (techno->done && dist < radius * radius && ((((u32 *)player->p112c)[2] & g_unk00933130) || player->use_action == 2)) {
                    if (Unk5a7b30((Unk5a7b30Obj *)techno)) {
                        player->b9db = (char)LEGOCONTEXT_TECHNO;
                        player->techno = techno;
                        player->s9d0 = ((TechnoConfigView *)g_unk00933234)->animation;
                        player->f98c = 0.0f;
                        player->techno->p70 = player;
                        player->facing_angle = player->techno->s7c;
                        if (player->techno->f6c > 0.0f) {
                            GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
                        }
                        if (player->b24c == 0 || player->b24c == 1) {
                            g_unk00a927f0[player->b24c] = 0.0f;
                        }
                        player->f98c = 0.0f;
                        player->flags9e4 &= ~0x400000;
                        if (player->techno->b82 == 2) {
                            if (player->b1fc & 0x80) {
                                Hint_SetComplete(g_unk0093699c);
                            }
                            if (!(((TechnoConfigView *)g_unk00933234)->flags & 0x40) && (player->techno->i84 & 4)) {
                                player->flags9e4 |= 0x400000;
                            }
                        }
                    } else {
                        GameAudio_PlaySfx(0x3b, &techno->position, 0, 0);
                    }
                } else if ((((u32 *)player->p112c)[2] & g_unk00933130) && !techno->done && techno->b2 &&
                           (PlayerItems_GetAllCarriedItemFlags(player) & 0x200)) {
                    TECHNO *item = (TECHNO *)Unk_005d8120((u8 *)player, 0x200, 0, 1, 1);
                    if (item != NULL) {
                        player->b9db = (char)g_playeritem_lb1x_960_550;
                        player->b9d9 = 7;
                        player->techno = item;
                        player->p9a4 = techno;
                        player->s9d0 = g_unk00934bb8;
                        player->external_force = techno->v5c;
                        player->facing_angle = techno->s7c;
                        f32 duration = AnimDuration(player->type15b0, player->s9d0, 0.0f, 0.0f, 1);
                        player->f98c = duration;
                        if (duration <= 0.0f) {
                            player->f98c = 0.5f;
                        }
                    }
                }
            }
        }
    }
}

// from lb1 gameapi/unk_005a63c0.cpp
void Unk_0059b350(void) {
}

struct TechnoFlagView {
    char pad0[0x1418];
    u32 flags;
};
struct nuvec_s;

struct Unklb1x_5a7_8f0Inner {
    char pad0[0x12];
    u8 flags;
};

struct Unklb1x_5a7_8f0Target {
    char pad0[0x5c];
    char pos[12];
    char pad68[0x78 - 0x68];
    Unklb1x_5a7_8f0Inner *inner;
};

struct Unklb1x_5a7_8f0Obj {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x9bc - 0x5c];
    Unklb1x_5a7_8f0Target *target;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
    char pad9dc[0x9ed - 0x9dc];
    u8 b9ed;
};

struct Unklb1x_5a7_b30Obj {
    char pad0[0x83];
    u8 kind;
    char pad84[0xb8 - 0x84];
    void *target;
};

struct Unklb1x_5a7_b30Target {
    char pad0[0x1fc];
    u32 flags;
};

struct Unklb1x_5a7_970Obj {
    char pad0[8];
    char packet[0x9bc - 8];
    Unk5a7970Ent *ent;
    char pad9c0[0x9d0 - 0x9c0];
    i16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    i8 f9db;
    char pad9dc[0x112c - 0x9dc];
    void **pad;
};
struct TechnoHoldPlayer;

struct TechnoHoldType {
    u8 pad0[0x10];
    i16 action; // 0x10
    u8 flags;   // 0x12
};

struct TechnoHoldTarget {
    u8 pad0[0x50 - 0x0];
    nuvec_s pos;       // 0x50
    nuvec_s stand_pos; // 0x5c
    u8 pad68[0x6c - 0x68];
    f32 camera_time;          // 0x6c
    TechnoHoldPlayer *player; // 0x70
    u8 pad74[0x78 - 0x74];
    TechnoHoldType *type; // 0x78
    u16 angle;            // 0x7c
    u8 kind;              // 0x7e
    u8 pad7f[0x80 - 0x7f];
    u8 flags84; // 0x80
    u8 pad81[0x87 - 0x81];
    u8 in_use : 1;
    u8 unk1 : 1;
    u8 near_player : 1;
    u8 unk3 : 1;
    u8 built : 1;
    u8 pad88[0xb4 - 0x88];
    TechnoHoldPlayer *partner; // 0xb4
    u8 padb8[0xc0 - 0xb8];
    f32 range; // 0xc0
};

struct TechnoHoldAnims {
    u8 pad0[0xc];
    i32 *anims; // 0x0c
};

struct TechnoHoldPad {
    u32 pad0[2];
    u32 pressed; // 0x08
};

struct TechnoHoldPlayer {
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x50 - 8]; // 0x08
    TechnoHoldAnims *model;   // 0x50
    u8 pad54[0x5a - 0x54];
    u16 angle;    // 0x5a
    nuvec_s feet; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s pos; // 0x80
    u8 pad8c[0x19c - 0x8c];
    nuvec_s reach_pos; // 0x19c
    u8 pad1a8[0x1b4 - 0x1a8];
    nuvec_s kill_pos; // 0x1b4
    u8 pad1c0[0x1dc - 0x1c0];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player; // 0x24c
    u8 b24d;   // 0x24d
    u8 pad24e[0x257 - 0x24e];
    u8 dead; // 0x257
    u8 pad258[0x290 - 0x258];
    char name[0x94c - 0x290]; // 0x290
    nuvec_s start_pos;        // 0x94c
    u8 pad958[0x98c - 0x958];
    f32 timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 duration; // 0x998
    u8 pad99c[0x9a4 - 0x99c];
    TechnoHoldTarget *build;  // 0x9a4
    TechnoHoldTarget *techno; // 0x9a8
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 start_angle; // 0x9b6
    u8 pad9b8[0x9bc - 0x9b8];
    i16 action; // 0x9bc
    u8 pad9be[0x9c5 - 0x9be];
    u8 step; // 0x9c5
    u8 pad9c6[0x9c7 - 0x9c6];
    i8 context; // 0x9c7
    u8 pad9c8[0x9d0 - 0x9c8];
    u32 flags9e4; // 0x9d0
    u8 pad9d4[0xb50 - 0x9d4];
    void *fb64; // 0xb50
    u8 padb54[0xb6e - 0xb54];
    u8 b82; // 0xb6e
    u8 padb6f[0x1114 - 0xb6f];
    TechnoHoldPad *pad; // 0x1114
    u8 pad1118[0x13f4 - 0x1118];
    u32 flags140c; // 0x13f4
    u8 pad13f8[0x13fc - 0x13f8];
    u32 flags1414; // 0x13fc
    u32 bits1418 : 21;
    u32 near_techno : 1;
    u32 bits1418b : 10;
    u8 pad1404[0x1408 - 0x1404];
    u8 b1408; // 0x1408
    u8 pad1409[0x152c - 0x1409];
    f32 f152c; // 0x152c
    u8 pad1530[0x1598 - 0x1530];
    i16 character; // 0x1598
    u8 pad159a[0x1628 - 0x159a];
    i16 hold_action; // 0x1628
    u8 pad162a[0x162c - 0x162a];
};

struct TechnoHoldEffect {
    i32 id;
    i32 unk[4];
};

struct TechnoHoldEffects {
    u32 pad0[2];
    TechnoHoldEffect *list; // 0x08
};

struct TechnoHoldWorld {
    u8 pad0[0x138];
    TechnoHoldEffects *effects; // 0x138
};
