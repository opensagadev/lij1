// gameapi/unk_005c6510.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include <stdlib.h>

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

extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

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

i32 ClimbType_Allowed(void *obj, u32 type);
