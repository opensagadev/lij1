// gameapi/unk_005c6510.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include <stdlib.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/anim_unk.h"

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s {     // size 0x20
    NUVEC normal;                 // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" nuvec_s ShadNorm;

extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern f32 g_unk00ac9444;

extern u32 g_unk00935634;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 NewRayCastGetImpactTerrainType(void);

void Unk_AdjustVec_005c6510(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9444);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern f32 g_unk00ac9440;

void Unk_AdjustVec_005c6550(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9440);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern u32 g_unk00935634;
extern u32 g_unk00acc314;

// from lb1 gameapi/unk_005e23d0.cpp
static i32 Climb_RayCheck_005c6590(char *obj, i32 type) {
    nuvec_s a;
    nuvec_s b;
    a.x = *(f32 *)(obj + 0x5c);
    a.y = *(f32 *)(obj + 0x60) + *(f32 *)(obj + 0x148c) * *(f32 *)(obj + 0xa8);
    a.z = *(f32 *)(obj + 0x64);
    b.y = b.x = 0.0f;
    b.z = (f32)((f64)0.05f + *(f32 *)(obj + 0x1dc));
    NuVecRotateY(&b, &b, *(u16 *)(obj + 0x5a));
    if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x5f | (g_unk00935634 | g_unk00acc314)) && NewRayCastGetImpactTerrainType() == type) {
        return 1;
    }
    return 0;
}

extern i32 g_unk00960494;
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
extern u32 g_unk0095f728;
i32 Climb_RayCheck_005e37b0(char *obj, i32 type);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void FUN_005cf890(char *obj, f32 a, i32 b);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
extern f32 FRAMETIME;

struct Unk5e2de0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk5e2de0A {
    char pad0[0x138];
    Unk5e2de0P138 *p138;
};

struct Unk5e2de0Inner {
    char pad0[0x174];
    u32 mask;
};

struct Unk5e2de0Mid {
    char pad0[0x24];
    Unk5e2de0Inner *inner;
};

struct Unk5e2de0B {
    u8 gap0[0x50 - 0x0];
    i32 *flags;
    Unk5e2de0Mid *mid;
    u8 gap58[0xbb0 - 0x58];
    f32 pos[20][16];
};

void FUN_005e2de0(Unk5e2de0A *a, Unk5e2de0B *b, f32 rate);
extern f32 g_unk00961720;

struct ClimbInfo_s {
    u8 pad0[0x28];
    f32 f28;
};

struct ClimbObj_s {
    u8 gap0[0x9ba - 0x0];
    i16 s9ba;
    u8 pad9bc[0x1114 - 0x9bc];
    ClimbInfo_s *info;
};

void ClimbObj_SelectAnim(ClimbObj_s *obj);
void Unk_AdjustVec_005e3770(char *obj, nuvec_s *vec);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern i16 g_unk00961914;
extern i16 g_unk00961918;
extern i16 g_unk00961910;
extern i32 g_unk009604a4;
extern i32 g_unk00933cec;
extern i32 g_unk0096049c;
extern i32 g_unk00960478;
i32 ClimbType_Allowed(void *obj, u32 type);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);
extern i32 g_unk00ad1fdc;

struct Unk5e4790Hit {
    char pad0[8];
    nuvec_s *verts;
};

struct Unk5e4080Obj {
    u8 gap0[0x50 - 0x0];
    void *model;
    u8 gap54[0x5a - 0x54];
    u16 angle;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s pos;
    u8 gap8c[0x1fc - 0x8c];
    u32 flags;
    u8 gap200[0x3a4 - 0x200];
    nuvec_s pos3a4;
    u8 gap3b0[0x958 - 0x3b0];
    nuvec_s pos958;
    u8 gap964[0x9ba - 0x964];
    u16 anim;
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 b9c5;
    u8 b9dd;
    u8 pad9c7[0x1114 - 0x9c7];
    ClimbInfo_s *info;
    u8 pad1118[0x13a4 - 0x1118];
    nuvec_s vel;
    u8 pad13b0[0x14dc - 0x13b0];
    Unk5e4790Hit **surf;
};

extern i16 g_unk0096191c;
extern i16 g_unk00961920;
extern i16 ClimbOverride;

struct Unk5e4790Anims {
    char pad0[0xc];
    i32 *slots;
};

f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00936f10[71];
extern i32 g_unk00960b04;
extern f32 g_unk00961714;
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c, f32 *d, f32 *e);
#define UNK005c6cd0_PULL2 3.0f

i32 FUN_005c6cd0(Unk5e4080Obj *o, u16 input);

i32 Unk_InlineUser_005c6590(char *obj, i32 type) {
    return Climb_RayCheck_005c6590(obj, type);
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

i32 ClimbType_Allowed(void *obj, u32 type);

// how hard the surface pulls: GOG's is a third of Steam's
#define UNKlb1x005E4080_PULL 3.0f

// from saga-pc legoapi/climbing.cpp
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
    CLIMB_SYSTEM *system = NULL;
    if (count != 0) {
        system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
        if (system != NULL) {
            system->capacity = (u16)count;
            system->objects = (CLIMB_SLOT *)GameBufferAlloc(buffer, end, system->capacity * sizeof(CLIMB_SLOT));
        }
    }
    return system;
}

void ClimbObject_FindNormal(CLIMB_SLOT *object);

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

extern ClimbType_s ClimbTypes[32];
extern i32 g_unk0093482c;

void ClimbObject_FindNormal(char *p) {
    u8 *info = *(u8 **)(p + 0x14);
    char *tab = *(char **)(*(char **)(p + 0x18) + 0x7c);
    char *e0 = tab + info[0x10] * 0x5c;
    char *e1 = tab + info[0x11] * 0x5c;
    char *s = e1;
    if (*(f32 *)(e0 + 8) < *(f32 *)(e1 + 8)) {
        s = e0;
    }
    for (i32 i = 0; i < g_unk0093482c; i++) {
        nuvec_s v;
        nuvec_s w;
        nuvec_s o;
        v.x = (f32)(*(f32 *)(s + 0x10) + 0.5);
        v.y = 0.0f;
        v.z = 0.0f;
        NuVecRotateY(&v, &v, (i * 0x10000) / g_unk0093482c);
        w.x = *(f32 *)(s + 4);
        w.y = (f32)((*(f32 *)(s + 0x20) + *(f32 *)(s + 0x18)) * 0.5);
        w.z = *(f32 *)(s + 0xc);
        NuVecAdd(&o, &v, &w);
        if (NewRayCastScaleYMask(&w, &v, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f)) {
            i32 t = (i8)NewRayCastGetImpactTerrainType();
            if (ClimbTypes[t].flags & 0x10000) {
                *(u32 *)(p + 0x1c) |= 1;
                *(nuvec_s *)p = ShadNorm;
                *(f32 *)(p + 0xc) = w.x + v.x;
                *(f32 *)(p + 0x10) = w.z + v.z;
                return;
            }
        }
    }
}

struct Unk5e4b30Item {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    u32 *entries;
};

struct Unk5e4b30List {
    u8 n;
    char pad1[3];
    Unk5e4b30Item **items;
};

struct Unk5e4b30Sys {
    char pad0[0x21c];
    Unk5e4b30List *list;
};

struct Unk5e4b30Buf {
    char *data;
    u16 count;
    u16 cap;
};

struct Unk5e4b30World {
    u8 pad0[0x2bc4 - 0x0];
    Unk5e4b30Sys *sys;
    u8 pad2bc8[0x4758 - 0x2bc8];
    Unk5e4b30Buf *buf;
};

extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;

// from lb1 gameapi/unk_005e23d0.cpp
void FUN_005c7500(Unk5e4b30World *w) {
    if (w && w->sys && w->sys->list && w->buf) {
        w->buf->count = 0;
        memset(w->buf->data, 0, w->buf->cap << 5);
        for (i32 i = 0; i < w->sys->list->n; i++) {
            Unk5e4b30Item *it = w->sys->list->items[i];
            if (it) {
                u32 *e = it->entries;
                for (i32 j = 0; j < it->count; j++, e += 10) {
                    if (w->buf->count < w->buf->cap && ((LEGO_AIPATHCNX_VARIANT_FLAG0 | LEGO_AIPATHCNX_VARIANT_FLAG1) & (e[1] | e[0]))) {
                        char *slot = w->buf->data + (w->buf->count << 5);
                        w->buf->count++;
                        *(u32 **)(slot + 0x14) = e;
                        *(Unk5e4b30Item **)(slot + 0x18) = it;
                        ClimbObject_FindNormal((climb_slot_s *)slot);
                    }
                }
            }
        }
    }
}

struct AIPATHCNX_s;

struct World005e4c60 {
    u8 gap0[0x2bc4 - 0x0];
    i32 f2bc4;
    u8 pad2bc8[0x4758 - 0x2bc8];
    CLIMB_SYSTEM *climb;
};
struct AIPATH_s;

struct ClimbInfo005c7630 {
    char pad0[0x10];
    f32 f10;
    char pad14[4];
    f32 f18;
    i32 f1c;
    AIPATH_s *f20;
};

extern "C" nuvec_s v001;

// from lb1 gameapi/unk_005e23d0.cpp
void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection, struct AILOCATOR_s *locator) {
    World005e4c60 *world = (World005e4c60 *)world_;
    ClimbInfo005c7630 *info = (ClimbInfo005c7630 *)locator;
    if (world != 0 && world->f2bc4 != 0 && world->climb != 0) {
        if (connection != 0 && info != 0) {
            CLIMB_SLOT *object = 0;
            for (i32 i = 0; i < world->climb->count; i++) {
                if (world->climb->objects[i].connection == (AIPATHCNX *)connection) {
                    object = &world->climb->objects[i];
                    break;
                }
            }
            if (object == 0) {
                if (world->climb->count < world->climb->capacity) {
                    object = &world->climb->objects[world->climb->count++];
                }
            }
            if (object != 0) {
                object->flags = (object->flags & ~2) | 1;
                object->connection = (AIPATHCNX *)connection;
                object->path = (AIPATH *)info->f20;
                object->impact_x = info->f10;
                object->impact_z = info->f18;
                object->normal = v001;
                NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
            }
        }
    }
}

// from saga-pc legoapi/climbing.cpp
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX *connection) {
    i32 index;
    CLIMB_SLOT *object;
    if (system != NULL) {
        object = system->objects;
        for (index = 0; index < system->count; ++index, ++object) {
            if (object->connection != connection) {
                continue;
            }
            if (object->flags & 2) {
                return NULL;
            }
            if (object->flags & 1) {
                return object;
            }
            ClimbObject_FindNormal(object);
            if (object->flags & 1) {
                return object;
            }
            object->flags |= 2;
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_005e23d0.cpp
void Unk_005c7790(void) {
}

i32 ClimbType_Allowed(void *obj, u32 type);
