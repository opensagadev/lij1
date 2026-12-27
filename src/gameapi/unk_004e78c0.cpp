// gameapi/unk_004e78c0.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x00629750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"

// The rest of this TU is the Mac's SecurityDoor file (SecurityDoors_Load ..
// SecurityDoors_RegisterGizmo 0x62bd30); callbacks named by their
// RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SECURITYDOOR_s {
    u8 pad0[0x140];
    char name[0x10];  // 0x140
    nuvec_s position; // 0x150
    u8 pad15c[0x160 - 0x15c];
    i16 plats[5];    // 0x160, -1 = none
    i16 s16a;        // 0x16a
    u16 active : 1;  // 0x16c
    u16 visible : 1; // 0x16c bit 1
    u16 open : 1;    // 0x16c bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1; // 0x16c bit 7, cleared every frame
    u16 b8 : 1; // 0x16c bit 8, cleared every frame
    u16 state;  // 0x16e, 8 = fully open
    u8 pad170[0x1ba - 0x170];
    char type; // 0x1ba
    u8 pad1bb[0x1c4 - 0x1bb];
    u32 special1c4[3]; // 0x1c4, nuhspecial_s
} SECURITYDOOR;

typedef struct SECURITYDOORSYS_s {
    SECURITYDOOR *doors; // 0x00
    i32 count;           // 0x04
} SECURITYDOORSYS;

typedef struct SECURITYDOORPROGRESS_s {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
    u32 open[1];    // 0x08
} SECURITYDOORPROGRESS;

// GLOBAL: LEGOINDY 0x00919084
extern char *SecurityDoor_OutputName;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" void PlatOnOff(i32 index, i32 enabled);

typedef struct SECURITYDOORTYPE_s {
    char *name;
    u8 pad4[0x8c - 4];
} SECURITYDOORTYPE;

static SECURITYDOORTYPE *SecurityDoorTypes = 0;
// GLOBAL: LEGOINDY 0x00919064
extern i32 g_unk00919064;

// Not paired with a LIJ1 address: the functions here need it.
i32 SecurityDoor_FindTypeIX(char *name) {
    SECURITYDOORTYPE *t = SecurityDoorTypes;
    if (t != 0) {
        i32 i = 0;
        if (t->name != 0) {
            do {
                if (NuStrICmp(name, t->name) == 0) {
                    return i;
                }
                t++;
                i++;
            } while (t->name != 0);
        }
    }
    return -1;
}

struct PosRotView {
    char pad0[0x150];
    f32 pos[3];
    char pad15c[0x16a - 0x15c];
    i16 rot;
    char pad16c[0x1c4 - 0x16c];
    u32 special[3];
};

struct DrawMtxView {
    char pad0[0x20];
    f32 f20;
    char pad24[4];
    f32 f28;
    char pad2c[4];
    f32 pos[3];
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

// Not paired with a LIJ1 address: the functions here need it.
static void SecurityDoor_GetCurrentPosAndYRot(PosRotView *o, f32 *pos, i16 *rot) {
    *(nuvec_s *)pos = *(nuvec_s *)o->pos;
    *rot = o->rot;
    if (NuSpecialExistsFn((nuhspecial_s *)o->special)) {
        DrawMtxView *m = (DrawMtxView *)NuSpecialGetDrawMtx((nuhspecial_s *)o->special);
        *rot = (i16)NuAtan2D(m->f20, m->f28);
        *(nuvec_s *)pos = *(nuvec_s *)m->pos;
    }
}

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);

struct Unklb1x_629_950Type {
    char *name; // 0x00
    char pad4[6 - 4];
    i16 anim0;     // 0x06
    u16 pad8;      // 0x08
    i16 anim1;     // 0x0a
    u16 pad0c;     // 0x0c
    i16 anim2;     // 0x0e
    u16 pad10;     // 0x10
    i16 anim3;     // 0x12
    u16 pad14;     // 0x14
    i16 anim4;     // 0x16
    char pad18[4]; // 0x18
    f32 a[3];      // 0x1c
    f32 b[3];      // 0x28
    char pad34[0x48 - 0x34];
    char *sfx_name[2]; // 0x48
    char pad50[0x52 - 0x50];
    i16 anim5; // 0x52
    char pad54[0x70 - 0x54];
    f32 f70;    // 0x70
    f32 f74;    // 0x74
    f32 f78;    // 0x78
    f32 f7c;    // 0x7c
    i16 sfx[2]; // 0x80
    f32 f84;    // 0x84
    f32 f88;    // 0x88
};

struct Unklb1x_629_950World {
    char pad0[0x2b04];
    char *anims; // 0x2b04, 0x10 bytes each
};

#define DT (((Unklb1x_629_950Type *)SecurityDoorTypes)[door->type])

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x00629950(SECURITYDOOR *door, Unklb1x_629_950World *world, f32 frame_a, f32 frame_b) {
    nuvec_s pos;
    nuvec_s v = {0.0f, 0.0f, 0.0f};
    i16 rot;
    char *m = (char *)door;
    SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, &rot);
    if (DT.anim0 != -1) {
        NuMtxSetTranslation((numtx_s *)m, &v);
        NuMtxRotateY((numtx_s *)m, (u16)rot);
        NuMtxTranslate((numtx_s *)m, &pos);
    }
    {
        i16 a = DT.anim3;
        if (a != -1) {
            EvalAnim((nuhspecial_s *)(world->anims + (a << 4)), frame_b, (numtx_s *)(m + 0xc0), 0);
            v.x = DT.b[0];
            v.y = DT.b[1];
            v.z = DT.b[2];
            NuMtxTranslate((numtx_s *)(m + 0xc0), &v);
            NuMtxRotateY((numtx_s *)(m + 0xc0), (u16)rot);
            NuMtxTranslate((numtx_s *)(m + 0xc0), &pos);
        }
    }
    {
        i16 a = DT.anim4;
        if (a != -1) {
            EvalAnim((nuhspecial_s *)(world->anims + (a << 4)), frame_b, (numtx_s *)(m + 0x100), 0);
            v.x = -DT.b[0];
            v.y = DT.b[1];
            v.z = DT.b[2];
            NuMtxTranslate((numtx_s *)(m + 0x100), &v);
            NuMtxRotateY((numtx_s *)(m + 0x100), (u16)rot);
            NuMtxTranslate((numtx_s *)(m + 0x100), &pos);
        }
    }
    {
        i16 a = DT.anim1;
        if (a != -1) {
            EvalAnim((nuhspecial_s *)(world->anims + (a << 4)), frame_a, (numtx_s *)(m + 0x40), 0);
            if (DT.anim3 != -1) {
                v.x = DT.a[0] - DT.b[0];
                v.y = DT.a[1] - DT.b[0];
                v.z = DT.a[2] - DT.b[0];
                NuMtxTranslate((numtx_s *)(m + 0x40), &v);
                NuMtxMul((numtx_s *)(m + 0x40), (numtx_s *)(m + 0x40), (numtx_s *)(m + 0xc0));
            } else {
                v.x = DT.a[0];
                v.y = DT.a[1];
                v.z = DT.a[2];
                NuMtxTranslate((numtx_s *)(m + 0x40), &v);
                NuMtxRotateY((numtx_s *)(m + 0x40), (u16)rot);
                NuMtxTranslate((numtx_s *)(m + 0x40), &pos);
            }
        }
    }
    {
        i16 a = DT.anim2;
        if (a != -1) {
            EvalAnim((nuhspecial_s *)(world->anims + (a << 4)), frame_a, (numtx_s *)(m + 0x80), 0);
            if (DT.anim4 != -1) {
                v.x = -DT.a[0] - -DT.b[0];
                v.y = DT.a[1] - DT.b[1];
                v.z = DT.a[2] - DT.b[2];
                NuMtxTranslate((numtx_s *)(m + 0x80), &v);
                NuMtxMul((numtx_s *)(m + 0x80), (numtx_s *)(m + 0x80), (numtx_s *)(m + 0x100));
            } else {
                v.x = -DT.a[0];
                v.y = DT.a[1];
                v.z = DT.a[2];
                NuMtxTranslate((numtx_s *)(m + 0x80), &v);
                NuMtxRotateY((numtx_s *)(m + 0x80), (u16)rot);
                NuMtxTranslate((numtx_s *)(m + 0x80), &pos);
            }
        }
    }
}

#undef DT

// FUNCTION: LEGOINDY 0x004e78c0
static __declspec(noinline) void SecurityDoor_PlatsOnOff(SECURITYDOOR *door, i32 on) {
    i16 *plat = door->plats;
    i32 n = 5;
    do {
        if (*plat != -1) {
            PlatOnOff(*plat, on);
        }
        plat++;
    } while (--n);
}

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 GizmoFileReadName(char *name);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// Not paired with a LIJ1 address: the functions here need it.
i32 SecurityDoors_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    char name[0x40];
    if (world != NULL && sys != NULL && sys->count == 0) {
        i32 version = EdFileReadInt();
        i32 count = EdFileReadInt();
        SECURITYDOOR *door = sys->doors;
        for (i32 i = 0; i < count; i++) {
            EdFileRead(door->name, 0x10);
            EdFileReadNuVec(&door->position);
            door->s16a = EdFileReadShort();
            door->type = 0;
            if (version >= 2 && GizmoFileReadName(name)) {
                door->type = SecurityDoor_FindTypeIX(name);
            }
            memset(door->special1c4, 0, sizeof(door->special1c4));
            if (version >= 3 && GizmoFileReadName(name)) {
                NuSpecialFind(world->scn140, (nuhspecial_s *)door->special1c4, name, 1);
            }
            if (door->type != -1) {
                sys->count++;
                door++;
            }
        }
        return 1;
    }
    return 0;
}

struct Unklb1x_629_eb0List {
    char *data;
    i32 count;
};

struct Unklb1x_629_eb0Obj {
    char pad0[0x521c];
    Unklb1x_629_eb0List *list;
};

// Not paired with a LIJ1 address: the functions here need it.
void *SecurityDoors_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SECURITYDOORSYS *sys = NULL;
    if (world->current_level->max_securitydoors > 0) {
        sys = (SECURITYDOORSYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(SECURITYDOORSYS));
        if (sys != NULL) {
            world->securitydoor_sys = sys;
            sys->doors = (SECURITYDOOR *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                                         world->current_level->max_securitydoors * sizeof(SECURITYDOOR));
        }
    }
    return sys;
}

// FUNCTION: LEGOINDY 0x004e79e0
void SecurityDoor_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL && gizmo->object != NULL) {
        SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
        door->visible = visible != 0;
        SecurityDoor_PlatsOnOff(door, door->visible);
    }
}

extern f32 g_unklb1x009ca98c;
extern f32 g_unk009f24b4[];
extern char *g_unk00a8f1ac;
extern char *g_unklb1x00acd774;
extern i16 g_unklb1x00961ae4;
extern i16 g_unklb1x00961ae8;
extern i16 g_unklb1x00961aec;
extern i16 g_unklb1x00961af0;
extern i16 g_unklb1x00961af4;
extern i16 g_unklb1x00961b04;
extern i16 g_unklb1x00961b08;

extern "C" void NewTerrPlatformsOff(void);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 a);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

extern "C" void PlatInstRotate(i32 index, i32 rotate);
struct MINIANIMPACKET_s;

void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);

struct Ent4e7a30 {
    i16 id;
    char pad0[0xc - 2];
    i32 *tab;
    char pad1[0x6c - 0x10];
};

struct Data629fa0 {
    char pad0[0x234];
    i8 c234;
};

struct Char4e7a30 {
    char pad0[0x24];
    Data629fa0 *data;
    char pad1[0x48 - 0x28];
};

struct Sys4e7a30 {
    char pad0[0x10];
    i32 count;
    char pad1[4];
    Ent4e7a30 *ents;
    char pad2[4];
    Char4e7a30 *chars;
};

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_004e7a30(char *o) {
    i32 i;
    i16 *pi;
    i32 n;
    f32 shadow;
    *(f32 *)(o + 0x178) = 0.0f;
    *(f32 *)(o + 0x174) = 0.0f;
    *(f32 *)(o + 0x17c) = 0.4f;
    NuVecRotateY((nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x174), *(u16 *)(o + 0x16a));
    NuVecAdd((nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x150));
    NewTerrPlatformsOff();
    shadow = GameShadow(0, (nuvec_s *)(o + 0x174), g_unklb1x009ca98c, -1);
    i = 0;
    *(f32 *)(o + 0x178) = shadow;
    if (shadow != 2000000.0) {
        *(f32 *)(o + 0x178) = shadow + (f64)0.005f;
        FindAnglesZX((nuvec_s *)g_unk009f24b4, (u16 *)(o + 0x18c), (u16 *)(o + 0x18e));
    }
    *(f32 *)(o + 0x1c0) = 1.0f;
    *(f32 *)(o + 0x1bc) = 0.0f;
    *(i16 *)(o + 0x16e) = 0;
    *(u16 *)(o + 0x16c) = (*(u16 *)(o + 0x16c) & 0xffb3) | 3;
    *(f32 *)(o + 0x190) = 1.0f;
    FUN_lb1x00629950((SECURITYDOOR *)o, (Unklb1x_629_950World *)WORLD, 1.0f, 1.0f);
    pi = (i16 *)(o + 0x160);
    n = 5;
    do {
        PlatInstRotate(*pi, 1);
        pi++;
        n--;
    } while (n != 0);
    *(u16 *)(o + 0x16c) &= 0xc3ff;
    *(i16 *)(o + 0x1b8) = -1;
    for (i = 0; i < ((Sys4e7a30 *)g_unk00a8f1ac)->count; i++) {
        i16 s = ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].id;
        if (((Sys4e7a30 *)g_unk00a8f1ac)->chars[s].data->c234 == *(i8 *)(o + 0x1ba)) {
            *(i16 *)(o + 0x1b8) = s;
            if (g_unklb1x00961b04 != -1 && ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[g_unklb1x00961b04] != 0) {
                *(u16 *)(o + 0x16c) |= 0x400;
            }
            if (g_unklb1x00961b08 != -1 && ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[g_unklb1x00961b08] != 0) {
                *(u16 *)(o + 0x16c) |= 0x2000;
            }
            if (g_unklb1x00961ae8 != -1 && ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[g_unklb1x00961ae8] != 0) {
                *(u16 *)(o + 0x16c) |= 0x1000;
            }
            if (g_unklb1x00961aec != -1 && ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[g_unklb1x00961aec] != 0 && g_unklb1x00961af0 != -1 &&
                ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[g_unklb1x00961af0] != 0 && g_unklb1x00961af4 != -1 &&
                ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[g_unklb1x00961af4] != 0) {
                *(u16 *)(o + 0x16c) |= 0x800;
                break;
            }
        }
    }
    if ((*(u8 *)(*(i8 *)(o + 0x1ba) * 0x8c + 0x44 + g_unklb1x00acd774) & 1) && (*(u16 *)(o + 0x16c) & 0x400)) {
        ResetMiniAnimPacket((MINIANIMPACKET_s *)(o + 0x194), g_unklb1x00961b04);
    } else {
        ResetMiniAnimPacket((MINIANIMPACKET_s *)(o + 0x194), g_unklb1x00961ae4);
    }
}
struct nuhspecial_s;
struct SpecialEndView;

struct Unk4e7d40InstAnim {
    char pad0[0x40];
    f32 tfactor; // 0x40
};

struct Unk62a250Anim {
    char pad0[0xe];
    char exists; // 0x0e
    char padf;
};
struct nuinstanim_s;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

i32 GetSfxId(const char *name);

#define ANIM_PTR(ix) (&((Unk62a250Anim *)world->anims)[ix])
#define DT (((Unklb1x_629_950Type *)SecurityDoorTypes)[door->type])

// Not paired with a LIJ1 address: the functions here need it.
static inline void LoadSfx(i16 *sfx, const char *name) {
    if (name != NULL) {
        *sfx = GetSfxId(name);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
    Unklb1x_629_950World *world = (Unklb1x_629_950World *)world_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
    f32 frame = 0.0f;
    if (world != NULL && sys != NULL) {
        for (Unklb1x_629_950Type *t = (Unklb1x_629_950Type *)SecurityDoorTypes; t != NULL && t->name != NULL; t++) {
            t->f7c = t->f78 = 1.0f;
            if (t->anim3 != -1 && ANIM_PTR(t->anim3)->exists) {
                t->f78 = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim3)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim3));
                if (a != NULL) {
                    t->f7c = a->tfactor;
                }
            }
            if (t->anim4 != -1 && ANIM_PTR(t->anim4)->exists) {
                frame = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim4)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim4));
                if (a != NULL) {
                    t->f7c = a->tfactor;
                }
            }
            if (frame > t->f78) {
                t->f78 = frame;
            }
            t->f74 = t->f70 = 1.0f;
            if (t->anim1 != -1 && ANIM_PTR(t->anim1)->exists) {
                t->f70 = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim1)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim1));
                if (a != NULL) {
                    t->f74 = a->tfactor;
                }
            }
            if (t->anim2 != -1 && ANIM_PTR(t->anim2)->exists) {
                frame = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim2)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim2));
                if (a != NULL) {
                    t->f74 = a->tfactor;
                }
            }
            if (frame > t->f70) {
                t->f70 = frame;
            }
            t->sfx[0] = -1;
            LoadSfx(&t->sfx[0], t->sfx_name[0]);
            LoadSfx(&t->sfx[1], t->sfx_name[1]);
            t->f88 = 1.0f;
            if (t->anim5 != -1 && ANIM_PTR(t->anim5)->exists) {
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim5));
                if (a != NULL) {
                    t->f88 = a->tfactor;
                }
                t->f84 = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim5)));
            }
        }
        SECURITYDOOR *door = sys->doors;
        if (door != NULL) {
            for (i32 i = 0; i < sys->count; i++, door++) {
                FUN_004e7a30((char *)door);
                if (progress != NULL && i < 32) {
                    i32 word = i / 32;
                    u32 bit = 1 << (i & 31);
                    door->visible = (progress->visible[word] & bit) != 0;
                    door->active = (progress->active[word] & bit) != 0;
                    door->open = (progress->open[word] & bit) != 0;
                    if (door->open) {
                        *(f32 *)((char *)door + 0x190) = 1.0f;
                        door->state = 8;
                        *(i32 *)((char *)door + 0x15c) = 0;
                        FUN_lb1x00629950(door, world, DT.f70, DT.f78);
                    }
                }
                SecurityDoor_PlatsOnOff(door, door->visible);
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (world != NULL && sys != NULL) {
        SECURITYDOOR *door = sys->doors;
        if (door != NULL) {
            for (i32 i = 0; i < sys->count; i++, door++) {
                door->b7 = 0;
                door->b8 = 0;
            }
        }
    }
}

struct Unk4e83e0Obj {
    char pad0[0x257];
    u8 f257;
    char pad258[0x9db - 0x258];
    i8 f9db;
};

// 0x8c-byte SecurityDoorTypes entry, fields the late update reads.
struct Unk4e83e0Type {
    char pad0[0x34];
    nuvec_s hold; // 0x34
    char pad40[0x44 - 0x40];
    u32 type_flags; // 0x44
    char pad48[0x52 - 0x48];
    u16 anim52; // 0x52
    char pad54[0x68 - 0x54];
    void (*callback)(void *door, nuvec_s *pos, i32 arg); // 0x68
    char pad6c[0x70 - 0x6c];
    f32 frame_max;  // 0x70
    f32 frame_rate; // 0x74
    char pad78[0x80 - 0x78];
    u16 sfx_open;  // 0x80
    u16 sfx_close; // 0x82
    f32 f84;       // 0x84
    f32 f88;       // 0x88
};

struct Unk62a600Door {
    char pad0[0x150];
    nuvec_s pos;       // 0x150
    Unk4e83e0Obj *obj; // 0x15c
    char pad160[0x16c - 0x160];
    u16 flags; // 0x16c
    u16 state; // 0x16e
    char pad170[0x190 - 0x170];
    f32 frame;   // 0x190
    u32 mini[6]; // 0x194
    u8 f1ac;     // 0x1ac
    char pad1ad[0x1b2 - 0x1ad];
    i16 s1b2; // 0x1b2
    i16 s1b4; // 0x1b4
    i16 s1b6; // 0x1b6
    u16 s1b8; // 0x1b8
    i8 type;  // 0x1ba
    char pad1bb[0x1bc - 0x1bb];
    f32 f1bc; // 0x1bc
    f32 f1c0; // 0x1c0
    char pad1c4[0x1d0 - 0x1c4];
};
struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct GameObject_s;
extern f32 FRAMETIME;
extern i32 g_unk009c4170;
extern i32 g_unklb1x0096059c;

f32 SeekLinearF(f32 current, f32 target, f32 step);

void UpdateMiniAnimPacket(CHARACTERMODEL_s *model, MINIANIMPACKET_s *mini_packet, f32 frame_step, f32 movement_speed, f32 blend_step);

void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

void PlayGruntSfx(GameObject_s *object);

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);

void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

#define UNK62A600_TYPE(d) (&((Unk4e83e0Type *)SecurityDoorTypes)[(d)->type])

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void SecurityDoor_Close(Unk62a600Door *door, Unk4e83e0Type *type) {
    door->state = 6;
    door->frame = type->frame_max;
    if (door->flags & 0x800) {
        door->s1b6 = g_unklb1x00961af4;
    }
    if (type->sfx_close != 0xffff) {
        GameAudio_PlaySfxById((i16)type->sfx_close, &door->pos, 0, 0);
    }
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
}

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
    Unklb1x_629_950World *world = (Unklb1x_629_950World *)world_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (world == NULL || sys == NULL) {
        return;
    }
    Unk62a600Door *door = (Unk62a600Door *)sys->doors;
    if (door == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++, door++) {
        Unk4e83e0Type *type = UNK62A600_TYPE(door);
        f32 t;
        f32 want;
        if (type->type_flags & 1) {
            door->flags |= 0x4000;
        } else {
            door->flags &= 0xbfff;
        }
        switch (door->state) {
            case 0:
                if (door->flags & 0x80) {
                    door->frame = 1.0f;
                    door->state = 1;
                    if (door->flags & 0x800) {
                        door->flags |= 0x4000;
                        if (type->type_flags & 1) {
                            door->s1b6 = g_unklb1x00961aec;
                        } else {
                            ResetMiniAnimPacket((MINIANIMPACKET_s *)&door->mini, g_unklb1x00961aec);
                        }
                        if (type->sfx_open != 0xffff) {
                            GameAudio_PlaySfxById((i16)type->sfx_open, &door->pos, 0, 0);
                        }
                    } else {
                        if (type->sfx_open != 0xffff) {
                            GameAudio_PlaySfxById((i16)type->sfx_open, &door->pos, 0, 0);
                        }
                    }
                    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
                }
                break;
            case 1:
                door->flags |= 0x4000;
                t = (f32)(FRAMETIME * 60.0 * type->frame_rate + door->frame);
                door->frame = t;
                if (type->frame_max <= t) {
                    door->frame = type->frame_max;
                    if (door->flags & 0x800) {
                        door->flags |= 0x4000;
                        if (door->f1ac & 1) {
                            door->state = 2;
                            door->s1b6 = g_unklb1x00961af0;
                        }
                    } else {
                        door->state = 2;
                    }
                }
                t = door->frame;
                goto call_frames;
            case 2:
                door->flags |= 0x4000;
                if (!(door->flags & 0x80)) {
                    SecurityDoor_Close(door, type);
                }
                break;
            case 3:
                door->flags |= 0x4000;
                if (door->obj == NULL || (door->f1ac & 1)) {
                    door->flags |= 4;
                }
                if (door->flags & 4) {
                    SecurityDoor_Close(door, type);
                }
                break;
            case 4:
                door->flags |= 0x4000;
                if (door->flags & 0x800) {
                    if (door->f1ac & 1) {
                        door->state = 2;
                        door->s1b6 = g_unklb1x00961af0;
                    }
                } else {
                    door->state = 2;
                }
                if (door->state == 2) {
                    Unk4e83e0Obj *o = door->obj;
                    if (o != NULL && o->f9db == g_unklb1x0096059c) {
                        o->f9db = -1;
                    }
                }
                break;
            case 5:
                door->flags |= 0x4000;
                break;
            case 6:
                door->flags |= 0x4000;
                {
                    u32 full[18];
                    if (!(door->flags & 0x800) || door->s1b6 != g_unklb1x00961af4 ||
                        (AnimPacket_MiniToFull((MINIANIMPACKET_s *)&door->mini, (ANIMPACKET_s *)full),
                         AnimPlaying((ANIMPACKET_s *)full, door->s1b6, 1, 0) != NULL)) {
                        door->state = 7;
                    }
                }
                if (door->state != 7) {
                    break;
                }
            case 7:
                door->flags |= 0x4000;
                t = (f32)(door->frame - FRAMETIME * 60.0 * type->frame_rate);
                door->frame = t;
                if (t <= 1.0f) {
                    door->frame = 1.0f;
                    if (door->flags & 0x800) {
                        door->flags |= 0x4000;
                        if (door->f1ac & 1) {
                            door->state = 0;
                        }
                    } else {
                        door->state = 0;
                    }
                }
                t = door->frame;
                if ((door->flags & 4) && door->state == 0) {
                    door->state = 8;
                }
            call_frames:
                FUN_lb1x00629950((SECURITYDOOR *)door, world, t, 1.0f);
                break;
        }
        if ((door->flags & 0x4000) && (i16)door->s1b8 >= 0) {
            door->s1b4 = door->s1b2;
            UpdateMiniAnimPacket(
                (CHARACTERMODEL_s *)(*(char **)(g_unk00a8f1ac + 0x18) + ((i16 *)*(char **)(g_unk00a8f1ac + 0x1c))[(i16)door->s1b8] * 0x6c),
                (MINIANIMPACKET_s *)&door->mini, (f32)(FRAMETIME * 30.0), 1.0f, FRAMETIME);
        }
        if (g_unk009c4170 != 0) {
            want = 1.0f;
        } else if ((door->flags & 1) && (door->flags & 2) && !(door->flags & 4) && door->state != 0 && door->state != 1 &&
                   door->state != 6 && door->state != 7 && door->state != 8) {
            want = 1.0f;
        } else {
            want = 0.0f;
        }
        if (UNK62A600_TYPE(door)->callback != NULL) {
            nuvec_s pos;
            i16 rot;
            nuvec_s v;
            SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, &rot);
            v = type->hold;
            NuVecRotateY(&v, &v, (u16)rot + 0x8000);
            NuVecAdd(&v, &v, &pos);
            UNK62A600_TYPE(door)->callback(door, &v, 0);
        }
        if (door->f1bc != want) {
            door->f1bc = SeekLinearF(door->f1bc, want, (f32)(FRAMETIME * 4.0));
        }
        if (door->flags & 0x40) {
            u16 a = type->anim52;
            if (a != 0xffff && world->anims[((i16)a << 4) + 0xe] != 0) {
                f32 prev = door->f1c0;
                f32 cur = (f32)(FRAMETIME * 60.0 * type->f88 + door->f1c0);
                door->f1c0 = cur;
                if (type->f84 <= cur) {
                    door->f1c0 = type->f84;
                }
                Unk4e83e0Obj *o = door->obj;
                if (o != NULL && o->f257 == 0) {
                    if (25.0 > prev && door->f1c0 >= 25.0) {
                        PlayGruntSfx((GameObject_s *)o);
                    }
                }
                if (prev < 40.0f && door->f1c0 >= 40.0f) {
                    GameAudio_PlaySfx(0x97, &door->pos, 0, 0);
                }
            }
        }
    }
}

struct Unk62acf0Entry {
    char pad0[0x150];
    nuvec_s pos150;
    nuvec_s pos15c_pad;
    char pad168[4];
    u16 flags16c;
    char pad16e[6];
    nuvec_s pos174;
    char pad180[0x1ba - 0x180];
    i8 f1ba;
    char pad1bb[0x1d0 - 0x1bb];
};

struct Unk4e8c10List {
    Unk62acf0Entry *entries;
    i32 count;
};

struct Unk4e8c10World {
    char pad0[0x521c];
    Unk4e8c10List *list;
};
struct numtx_s;
struct nuhspecial_s;
struct APICHARACTERMODEL;
struct SecCharSys_lb1x0062b540;
extern SecCharSys_lb1x0062b540 *apicharsys;

APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

void SetZeroLights(void);

void SetLevelLights(void *set, f32 scale);

i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix, numtx_s *secondary, numtx_s *reflection, numtx_s *auxiliary,
                           char *object, u32 flags, void *character_data);

void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

struct Unk62adf0AnimPacket {
    u32 data[0x12];
};

struct Unk4e8d50Special {
    char pad0[0xe];
    u8 active; // 0x0e
    u8 padf;
};

struct Unk4e8d50World {
    char pad0[0x2af4];
    void *rtl_set; // 0x2af4
    char p9c45e4[0x2b04 - 0x2af8];
    Unk4e8d50Special *specials; // 0x2b04
};

struct Unk62adf0Door {
    numtx_s mtx[5];
    char pad140[0x16c - 0x140];
    u16 flags;  // 0x16c
    u16 pad16e; // 0x16e
    u16 yrot;   // 0x170
    u16 pad172;
    nuvec_s target;  // 0x174
    nuvec_s locator; // 0x180
    u16 target_xrot; // 0x18c
    u16 target_zrot; // 0x18e
    u32 pad190;      // 0x190
    u32 mini[8];     // 0x194
    u8 pad1b4[0x1b8 - 0x1b4];
    i16 character_id; // 0x1b8
    i8 type;          // 0x1ba
    u8 pad1bb;
    f32 target_alpha; // 0x1bc
    f32 frame;        // 0x1c0
    char pad1c4[0x1d0 - 0x1c4];
};

struct Unk62adf0Anim {
    i16 id;
    u16 pad2;
};

struct Unk4e8d50Type {
    char pad0[6];
    Unk62adf0Anim anim[5]; // 0x06
    char pad1a[0x34 - 0x1a];
    nuvec_s hold; // 0x34
    char pad40[0x52 - 0x40];
    i16 anim5;      // 0x52
    nuvec_s offset; // 0x54
    char pad60[0x64 - 0x60];
    u32 (*callback)(void *door, void *character_data, u32 flags); // 0x64
    char pad68[0x84 - 0x68];
    f32 frame_max; // 0x84
    char pad88[0x8c - 0x88];
};

struct Unk62adf0CharInfo {
    char pad0[0x158];
    u32 draw_flags; // 0x158
    char pad15c[0x214 - 0x15c];
    i8 locator; // 0x214
    char pad215[0x229 - 0x215];
    i8 hide_layer; // 0x229
};

struct Unk62adf0CharData {
    char pad0[0x24];
    Unk62adf0CharInfo *info; // 0x24
    char pad28[0x48 - 0x28];
};

struct Unk4e8d50Model {
    char pad0[0x6c];
};

struct Unk62adf0CharSys {
    char pad0[0x18];
    Unk4e8d50Model *models;       // 0x18
    i16 *model_ids;               // 0x1c
    Unk62adf0CharData *char_data; // 0x20
};

#define UNK62ADF0_SYS ((Unk62adf0CharSys *)apicharsys)

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
    if (world_ptr == NULL) {
        return;
    }
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    Unk4e8d50World *world = (Unk4e8d50World *)world_ptr;
    if (sys->doors == NULL || ((Unk62adf0Door *)sys->doors)->type < 0) {
        return;
    }
    Unk62adf0Door *door = (Unk62adf0Door *)sys->doors;
    NuFmod(GameTimer.time_elapsed, 5.0f);
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    for (i32 i = 0; i < sys->count; i++, door++) {
        Unk4e8d50Type *type;
        nuvec_s pos;
        u16 rot;
        numtx_s mtx;
        door->flags &= 0x7ff7;
        if (!(door->flags & 2)) {
            continue;
        }
        type = &((Unk4e8d50Type *)SecurityDoorTypes)[door->type];
        for (i16 k = 0; k < 5; k++) {
            if (type->anim[k].id != -1 && world->specials[type->anim[k].id].active) {
                mtx = door->mtx[k];
                if (NuSpecialDrawAt((nuhspecial_s *)&world->specials[type->anim[k].id], (numtx_s *)&mtx)) {
                    door->flags |= 8;
                }
            }
        }
        SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, (f32 *)&pos, (i16 *)&rot);
        if (door->character_id >= 0 && (door->flags & 0x4000) && APICharacterLoaded(door->character_id) != NULL) {
            Unk62adf0AnimPacket packet;
            numtx_s locators[20];
            NuMtxSetTranslation(&mtx, &type->hold);
            NuMtxRotateY(&mtx, rot + 0x8000);
            NuMtxTranslate(&mtx, &pos);
            AnimPacket_MiniToFull((MINIANIMPACKET_s *)door->mini, (ANIMPACKET_s *)&packet);
            if (Cheats_CheckFlags(1)) {
                SetZeroLights();
            }
            u32 flags = UNK62ADF0_SYS->char_data[door->character_id].info->draw_flags;
            i32 layer = UNK62ADF0_SYS->char_data[door->character_id].info->hide_layer;
            if (layer != -1) {
                flags &= ~(1 << layer);
            }
            if (((Unk4e8d50Type *)SecurityDoorTypes)[door->type].callback != 0) {
                flags =
                    ((Unk4e8d50Type *)SecurityDoorTypes)[door->type].callback(door, &UNK62ADF0_SYS->char_data[door->character_id], flags);
            }
            if (GameDrawCharacterModel((char *)&UNK62ADF0_SYS->models[UNK62ADF0_SYS->model_ids[door->character_id]], &packet, &mtx, NULL,
                                       NULL, locators, NULL, flags, &UNK62ADF0_SYS->char_data[door->character_id])) {
                door->flags |= 8;
            }
            if (Cheats_CheckFlags(1)) {
                SetLevelLights(world->rtl_set, 1.0f);
            }
            i32 locator = UNK62ADF0_SYS->char_data[door->character_id].info->locator;
            if (locator != -1) {
                NuMtxGetTranslation((numtx_s *)&locators[locator], &door->locator);
                door->flags |= 0x8000;
            }
        }
        if (door->target_alpha > 0.0f) {
            FloorTarget_Draw((WORLDINFO_s *)world, &door->target, door->target_xrot, door->target_zrot, door->target_alpha, 1.0f, -1, -1);
        }
        if (type->anim5 != -1 && (door->flags & 0x40) && door->frame < type->frame_max && world->specials[type->anim5].active) {
            EvalAnim((nuhspecial_s *)&world->specials[type->anim5], door->frame, &mtx, 0);
            NuMtxTranslate(&mtx, &type->offset);
            NuMtxRotateY(&mtx, rot);
            NuMtxTranslate(&mtx, &pos);
            NuMtxPreRotateY((numtx_s *)&mtx, door->yrot);
            NuSpecialDrawAt((nuhspecial_s *)&world->specials[type->anim5], (numtx_s *)&mtx);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
Unk62acf0Entry *SecurityDoor_FindNearest(Unk4e8c10World *world, nuvec_s *pos, i32 mode, f32 *out, i32 id1, i32 id2) {
    f32 best = 1e9f;
    Unk62acf0Entry *result;
    Unk62acf0Entry *e;
    Unk4e8c10List *list;
    i32 i;
    result = 0;
    if (world == 0) {
        return 0;
    }
    list = world->list;
    if (list == 0) {
        return 0;
    }
    e = list->entries;
    for (i = 0; i < list->count; i++, e++) {
        f32 d;
        if (id1 != -1 && e->f1ba != id1) {
            continue;
        }
        if (id2 != -1 && e->f1ba == id2) {
            continue;
        }
        if (mode != 0) {
            if (!(e->flags16c & 2) || !(e->flags16c & 1) || (e->flags16c & 4)) {
                continue;
            }
            d = NuVecDistSqr(pos, &e->pos174, 0);
        } else {
            d = NuVecDistSqr(pos, &e->pos150, 0);
        }
        if (d < best) {
            best = d;
            result = e;
        }
    }
    if (out != 0) {
        *out = best;
    }
    return result;
}

// FUNCTION: LEGOINDY 0x004e91e0
i32 SecurityDoors_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_securitydoors;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->doors[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->doors[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x004e9280
char *SecurityDoor_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SECURITYDOOR *)gizmo->object)->name : NULL;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 SecurityDoor_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    if (door->open && door->state == 8) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x004e92c0
char *SecurityDoor_GetOutputName(GIZMO *gizmo, i32 output) {
    return SecurityDoor_OutputName;
}

// FUNCTION: LEGOINDY 0x004e92d0
i32 SecurityDoor_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x004e92e0
void *SecurityDoors_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SECURITYDOORPROGRESS));
}

// FUNCTION: LEGOINDY 0x004e9300
void SecurityDoors_ClearProgress(void *world, void *progress_ptr) {
    SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->visible[0] = 0xffffffff;
        progress->active[0] = 0xffffffff;
        progress->open[0] = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
    SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    SecurityDoors_ClearProgress(NULL, progress);
    if (sys != NULL && progress != NULL) {
        SECURITYDOOR *door = sys->doors;
        for (i32 i = 0; i < sys->count; i++, door++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!door->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!door->active) {
                progress->active[word] &= ~bit;
            }
            if (door->open) {
                progress->open[word] |= bit;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x004e93e0
nuvec_s *SecurityDoor_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((SECURITYDOOR *)gizmo->object)->position;
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// Not paired with a LIJ1 address: the functions here need it.
void SecurityDoors_AddLevelSfx(void *world, void *sys_ptr, i32 *ids, i32 *count, i32 capacity) {
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (sys != NULL) {
        for (Unklb1x_629_950Type *t = (Unklb1x_629_950Type *)SecurityDoorTypes; t != NULL && t->name != NULL; t++) {
            t->sfx[0] = -1;
            LoadSfx(&t->sfx[0], t->sfx_name[0]);
            LoadSfx(&t->sfx[1], t->sfx_name[1]);
        }
        if (SecurityDoorTypes != NULL) {
            SECURITYDOOR *door = sys->doors;
            for (i32 i = 0; i < sys->count; i++, door++) {
                if (DT.sfx[0] != -1) {
                    AddLevelSfxFromId(DT.sfx[0], ids, count, capacity);
                }
                if (DT.sfx[1] != -1) {
                    AddLevelSfxFromId(DT.sfx[1], ids, count, capacity);
                }
            }
        }
    }
}

void SecurityDoor_Activate(GIZMO *gizmo, i32 active);

struct SteerTarget {
    char pad0[0x174];
    f32 x;
    char pad1[4];
    f32 z;
};

struct SteerObj {
    char pad0[0x5c];
    f32 px;
    char pad1[4];
    f32 pz;
    char pad2[0x9bc - 0x68];
    SteerTarget *target;
    char pad3[0x1440 - 0x9c0];
    f32 outx;
    char pad4[4];
    f32 outz;
};

struct SecDoorView_lb1x0062b680 {
    char pad0[0x1ba];
    signed char type;
};

struct SecChar_lb1x0062b680 {
    char pad0[0x13c];
    u32 flags;
    char pad1[0x235 - 0x140];
    signed char c235;
};

struct SecLink_lb1x0062b680 {
    char pad0[0x24];
    SecChar_lb1x0062b680 *ch;
};

struct SecPlayer_lb1x0062b680 {
    char pad0[0x54];
    SecLink_lb1x0062b680 *l54;
    char pad1[0x1574 - 0x58];
    SecLink_lb1x0062b680 *l1574;
};

struct SecCharEnt_lb1x0062b540 {
    char pad0[0xc];
    i32 *tab;
    char pad1[0x6c - 0x10];
};

struct SecCharSys_lb1x0062b540 {
    char pad0[0x18];
    SecCharEnt_lb1x0062b540 *ents;
    i16 *map;
};

struct SecDoorView_lb1x0062b540 {
    char pad0[0x1b8];
    i16 c1b8;
    signed char type;
};

struct SecObj_lb1x0062b540 {
    char pad0[0x50];
    SecCharEnt_lb1x0062b540 *ent;
};

extern SecCharSys_lb1x0062b540 *apicharsys;
extern i32 g_unklb1x0096059c;

void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

struct Unk4e96a0Obj {
    char pad0[0x19c];
    nuvec_s pos19c;
    char pad1a8[0x1dc - 0x1a8];
    f32 f1dc;
};

// GLOBAL: LEGOINDY 0x00ac939c
extern void *g_unk00ac939c;

void *SuperCarry_CarryingType(void *object, void *type);

// Not paired with a LIJ1 address: the functions here need it.
static inline bool IsLess(f32 a, f32 b) {
    return a < b;
}

// FUNCTION: LEGOINDY 0x004e96a0
i32 FUN_004e96a0(Unk4e8c10World *world, Unk4e96a0Obj *obj) {
    f32 y;
    f32 d;
    if (SuperCarry_CarryingType(obj, g_unk00ac939c) != 0) {
        y = obj->f1dc + 0.25;
        if (SecurityDoor_FindNearest(world, &obj->pos19c, (i32)obj, &d, g_unk00919064, -1) != 0) {
            if (IsLess(d, y * y)) {
                return 1;
            }
        }
    }
    return 0;
}

extern f32 FRAMETIME;

f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
struct GameObject_s;

#define SEC_FLAGS(p) (((SecPlayer_lb1x0062b680 *)(p))->l54->ch->flags)

// FUNCTION: LEGOINDY 0x004e9df0
void SecurityDoor_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
        if (door != NULL) {
            if (active != 0 && !door->active) {
                i32 visible = door->visible;
                FUN_004e7a30((char *)door);
                door->visible = visible;
                SecurityDoor_PlatsOnOff(door, door->visible);
            }
            door->active = active != 0;
        }
    }
}

// FUNCTION: LEGOINDY 0x004e9e90
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id) {
    static char *name = "SecurityDoor";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(SECURITYDOORPROGRESS);
    addtype.fns.get_max_gizmos_fn = SecurityDoors_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = SecurityDoors_AddGizmos;
    addtype.fns.early_update_fn = SecurityDoors_EarlyUpdate;
    addtype.fns.late_update_fn = SecurityDoors_LateUpdate;
    addtype.fns.draw_fn = SecurityDoors_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = SecurityDoor_GetGizmoName;
    addtype.fns.get_output_fn = SecurityDoor_GetOutput;
    addtype.fns.get_output_name_fn = SecurityDoor_GetOutputName;
    addtype.fns.get_num_outputs_fn = SecurityDoor_GetNumOutputs;
    addtype.fns.activate_fn = SecurityDoor_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = SecurityDoor_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = SecurityDoor_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = SecurityDoors_AllocateProgressData;
    addtype.fns.clear_progress_fn = SecurityDoors_ClearProgress;
    addtype.fns.store_progress_fn = SecurityDoors_StoreProgress;
    addtype.fns.reset_fn = SecurityDoors_Reset;
    addtype.fns.reserve_buffer_space_fn = SecurityDoors_ReserveBufferSpace;
    addtype.fns.load_fn = SecurityDoors_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = SecurityDoors_AddLevelSfx;
    return &addtype;
}

// FUNCTION: LEGOINDY 0x004eb5f0
static f32 NuSinApprox(i32 angle) {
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

struct NUANGVEC {
    i32 x;
    i32 y;
    i32 z;
};

void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);

// from lb1 legogame/shop_unk.cpp
// FUNCTION: LEGOINDY 0x004eb6d0
static void FUN_004eb6d0(i32 matrix, i32 x, i32 y, i32 z) {
    NUANGVEC angles;
    angles.x = x;
    angles.y = y;
    angles.z = z;
    NuMtxSetRotateXYZVU0((numtx_s *)matrix, &angles);
}

void Unk_InlineUser_004eb6d0(i32 *p) {
    FUN_004eb6d0(p[0], p[1], p[2], p[3]);
    FUN_004eb6d0(p[4], p[5], p[6], p[7]);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOINDY 0x004eb700
static void NuVec4Set_4eb700(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_004eb700(f32 *v, f32 a) {
    NuVec4Set_4eb700(v, a, a, a, a);
}

// from lb1 legogame/shop_unk.cpp
// FUNCTION: LEGOINDY 0x004eb930
static void NuMtxRotateZInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

void NuMtxRotateXInline(f32 *m, i32 a);

// from lb1 legogame/shop_unk.cpp
// FUNCTION: LEGOINDY 0x004eb730
static void NuMtxRotateXInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

void Unk_InlineUser_004eb730(f32 *v, i32 i) {
    NuMtxRotateXInline(v + 16, i);
    NuMtxRotateZInline(v + 16, i);
}

// FUNCTION: LEGOINDY 0x004eb830
static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

void Unk_InlineUser_004eb830(f32 *v, f32 a, i32 i) {
    NuMtxRotateYInline(v + 16, i);
}
