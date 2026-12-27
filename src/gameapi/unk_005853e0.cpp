// gameapi/unk_005853e0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
struct RTL_LIGHT;
struct RTL_SET;
struct Unk585280Light;

void FUN_00581be0(RTL_SET *set, VARIPTR *buffer, void *buffer_end);

void rtlFree(RTL_LIGHT *light);

struct Unk005853e0Set {
    char pad4[0xc - 4];
    RTL_LIGHT *slots[32]; // 0x0c
    virtual void Unk0();
    virtual void Unk4();
    virtual i32 GetNumObjects();
    Unk585280Light *Create(i32 a, i32 b, i32 c);
    void Release(char *light, int unused);
    RTL_SET *GetIndexedSet(u32 index);
};

// GLOBAL: LEGOINDY 0x00a31e90
extern RTL_LIGHT *g_Unk00a31e90;

struct Unk58f350ChainOwner {
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
};

// GLOBAL: LEGOINDY 0x02a1220c
extern Unk58f350ChainOwner *g_unk02a1220c;
// GLOBAL: LEGOINDY 0x02a121ff
extern signed char Placeable_CurrentLedFile;
// GLOBAL: LEGOINDY 0x00932348
extern f32 g_unk00932348;

struct Unk585280IV3 {
    i32 a, b, c;
};

// GLOBAL: LEGOINDY 0x00ad5840
extern Unk585280IV3 nuvec_zero;
// GLOBAL: LEGOINDY 0x0093b7b0
extern Unk585280IV3 g_unk0093b7b0;
// GLOBAL: LEGOINDY 0x00a31ed4
extern i32 g_unk00a31ed4;
#include "lb1/nu2api/numath/nuvec_api.h"

struct Unk585280Light {
    Unk585280IV3 pos;
    Unk585280IV3 dir;
    char pad18[0xc];
    nuvec_s colour;
    nuvec_s colour2;
    f32 f3c, f40;
    f32 params[4];
    f32 f54;
    u8 type;
    u8 flags;
    i16 w5a;
    i16 w5c;
    i16 w5e;
    i16 w60;
    char pad62[2];
    f32 f64;
    char pad68[0x79 - 0x68];
    signed char b79, b7a;
    u8 b7b;
    void *chain;
    u8 slot;
    char pad81[0x8c - 0x81 - 0xb + 0xb];
};

struct Unk585280Set {
    char pad0[4];
    Unk585280Light lights[128];
};

// Not paired with a LIJ1 address: the functions here need it.
static inline Unk585280Light *rtlAlloc(void) {
    i32 i;
    if (g_Unk00a31e90 != NULL) {
        for (i = 0; i < 128; ++i) {
            if (((Unk585280Set *)g_Unk00a31e90)->lights[i].type == 0) {
                return &((Unk585280Set *)g_Unk00a31e90)->lights[i];
            }
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00585280
Unk585280Light *Unk005853e0Set::Create(i32 a, i32 b, i32 c) {
    i32 slot = Placeable_CurrentLedFile;
    if (slots[slot] == 0) {
        slots[slot] = (RTL_LIGHT *)g_unk02a1220c->Alloc(0x6fac, 1, (i32) "c:\\projects\\indy_branch\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
        *(i32 *)((char *)slots[slot] + 0x4f84) = 0;
    }
    g_Unk00a31e90 = slots[slot];
    Unk585280Light *light = rtlAlloc();
    if (light != NULL) {
        g_unk00a31ed4 = 0;
        light->pos = nuvec_zero;
        light->f3c = g_unk0093234c;
        light->f40 = g_unk00932348;
        light->colour.x = 1.0f;
        light->colour.y = 1.0f;
        light->colour.z = 1.0f;
        light->colour2.x = 0.5f;
        light->colour2.y = 0.5f;
        light->colour2.z = 0.5f;
        light->type = 2;
        light->flags &= static_cast<u8>(~1);
        light->w5e = 0;
        light->w60 = 0;
        light->params[0] = 0.1f;
        light->params[1] = 0.1f;
        light->params[2] = 0.1f;
        light->params[3] = 0.1f;
        light->f54 = 0.0f;
        light->w5a = 0;
        light->w5c = 0;
        light->dir = g_unk0093b7b0;
        light->f64 = 0.0f;
        NuVecRotateX((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5a);
        NuVecRotateY((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5c);
        light->b79 = -1;
        light->b7a = -1;
        light->b7b = 0;
        light->chain = ((Unk585280Set *)g_Unk00a31e90)->lights;
        light->slot = Placeable_CurrentLedFile;
    }
    return light;
}

// FUNCTION: LEGOINDY 0x005853e0
void Unk005853e0Set::Release(char *light, int unused) {
    char c = light[0x80];
    g_Unk00a31e90 = slots[c];
    if (g_Unk00a31e90) {
        rtlFree((RTL_LIGHT *)light);
    }
}

// FUNCTION: LEGOINDY 0x00585410
RTL_SET *Unk005853e0Set::GetIndexedSet(u32 i) {
    if (i <= 31 && slots[i] != 0) {
        g_Unk00a31e90 = slots[i];
        if (GetNumObjects() > 0) {
            // The lookup grid is taken from the slot array itself, not slots[i].
            u8 *set = (u8 *)slots;
            u8 *index = set + 0x4f84;
            if (*(i32 *)index == 0) {
                VARIPTR buffer;
                buffer.void_ptr = index;
                FUN_00581be0((RTL_SET *)set, &buffer, index + 0x2028);
            }
            return (RTL_SET *)slots[i];
        }
    }
    return 0;
}
