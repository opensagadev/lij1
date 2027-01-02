// gameapi/unk_005853e0.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/memorymanager_unk.h"
#include "lb1/gameapi/rtlhelper_unk.h"
#include <stddef.h>
struct RTL_LIGHT;
struct RTL_SET;
struct Unk585280Light;

void FUN_00581be0(RTL_SET *set, VARIPTR *buffer, void *buffer_end);

void rtlFree(RTL_LIGHT *light);

extern RTL_LIGHT *curr_set;

extern MemoryManager *g_unk02a1220c;
extern signed char Placeable_CurrentLedFile;
extern f32 g_unk00932348;

struct Unk585280IV3 {
    i32 a, b, c;
};

extern "C" Unk585280IV3 APIObjectZeroMomentumPC;
extern Unk585280IV3 g_unk0093b7b0;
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

static inline Unk585280Light *rtlAlloc(void) {
    i32 i;
    if (curr_set != NULL) {
        for (i = 0; i < 128; ++i) {
            if (((Unk585280Set *)curr_set)->lights[i].type == 0) {
                return &((Unk585280Set *)curr_set)->lights[i];
            }
        }
    }
    return NULL;
}

void *RTLHelper::CreateObject(void *data, i32 index, i32 flags) {
    i32 slot = Placeable_CurrentLedFile;
    if (tables[slot] == 0) {
        tables[slot] = g_unk02a1220c->_AllocPool(0x6fac, 1, "c:\\projects\\indy_branch\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
        *(i32 *)(tables[slot] + 0x4f84) = 0;
    }
    curr_set = (RTL_LIGHT *)tables[slot];
    Unk585280Light *light = rtlAlloc();
    if (light != NULL) {
        g_unk00a31ed4 = 0;
        light->pos = APIObjectZeroMomentumPC;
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
        light->chain = ((Unk585280Set *)curr_set)->lights;
        light->slot = Placeable_CurrentLedFile;
    }
    return light;
}

void RTLHelper::DestroyObject(void *object, i32 flags) {
    char c = ((char *)object)[0x80];
    curr_set = (RTL_LIGHT *)tables[c];
    if (curr_set) {
        rtlFree((RTL_LIGHT *)object);
    }
}

RTL_SET *RTLHelper::GetIndexedSet(u32 i) {
    if (i <= 31 && tables[i] != 0) {
        curr_set = (RTL_LIGHT *)tables[i];
        if (GetObjectCount() > 0) {
            // The lookup grid is taken from the table array itself, not tables[i].
            u8 *set = (u8 *)tables;
            u8 *index = set + 0x4f84;
            if (*(i32 *)index == 0) {
                VARIPTR buffer;
                buffer.void_ptr = index;
                FUN_00581be0((RTL_SET *)set, &buffer, index + 0x2028);
            }
            return (RTL_SET *)tables[i];
        }
    }
    return 0;
}

struct RtlFog00585470 {
    f32 start;
    f32 end;
    u32 colour;
    i32 low_quality_density;
    i32 low_quality_colour;
    i32 type;
    u8 depth_of_field_fstop;
    char pad19[0x1c - 0x19];
    f32 radius;
    i32 position[3];
    f32 density;
    f32 start_psp;
    f32 end_psp;
    u8 led_file;
    char pad39[0x3c - 0x39];
    f32 density_wii;
    f32 f40;
    f32 f44;
    char pad48[0x4c - 0x48];
};

struct RtlSet00585470 {
    char pad0[0x4604];
    RtlFog00585470 fog[32];
};

static inline RtlFog00585470 *fogAlloc(void) {
    i32 i;
    if (curr_set != NULL) {
        for (i = 0; i < 32; ++i) {
            if (((RtlSet00585470 *)curr_set)->fog[i].type == 0) {
                return &((RtlSet00585470 *)curr_set)->fog[i];
            }
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_0058b6b0.cpp
void *FogHelper::CreateObject(void *data, i32 index, i32 flags) {
    i32 slot = Placeable_CurrentLedFile;
    if (theRTLHelper.tables[slot] == 0) {
        theRTLHelper.tables[slot] = g_unk02a1220c->_AllocPool(0x6fac, 1, "c:\\projects\\indy_branch\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
        *(i32 *)(theRTLHelper.tables[slot] + 0x4f84) = 0;
    }
    curr_set = (RTL_LIGHT *)theRTLHelper.tables[slot];
    RtlFog00585470 *fog = fogAlloc();
    if (fog != 0) {
        fog->type = 1;
        *(Unk585280IV3 *)fog->position = APIObjectZeroMomentumPC;
        fog->radius = g_unk0093234c;
        fog->start = 10.0f;
        fog->end = 100.0f;
        fog->start_psp = 10.0f;
        fog->end_psp = 100.0f;
        fog->colour = 0x80808080;
        fog->low_quality_density = 0;
        fog->low_quality_colour = 0;
        fog->density = 0.0f;
        fog->density_wii = 0.0f;
        fog->depth_of_field_fstop = 1;
        fog->led_file = Placeable_CurrentLedFile;
    }
    return fog;
}

extern f32 g_unk0093234c;

struct rtl_fog_migration_s;
void FUN_00581b30(rtl_fog_migration_s *fog);

void FogHelper::DestroyObject(void *object, i32 flags) {
    char *set = theRTLHelper.tables[((char *)object)[0x38]];
    (*(char **)&curr_set) = set;
    if (set) {
        FUN_00581b30((rtl_fog_migration_s *)object);
    }
}
