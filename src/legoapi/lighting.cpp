// legoapi/lighting.cpp: ported from saga-pc.
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/world/world_shared.h"
#include "legogame/startup.h"
#include "nu2api/nuanimation_gen.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    void LoadLights(WORLDINFO *world_ptr, char *path) {
        WORLDINFO *world = world_ptr;
        char filename[256];
        sprintf(filename, "%s.rtl", path);
        world->rtl_set = rtlLoadSet(filename, &world->giz_buffer, world->buffer_end);
        sprintf(filename, "%s.bur", path);
        world->burnset = edrtlBurnoutLoad(filename, &world->giz_buffer, world->buffer_end.addr);
    }
}

struct LgoObj {
    u8 gap0[0x80 - 0x0];
    nuvec_s pos;
    u8 gap8c[0x530 - 0x8c];
    char packet[0xb0];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    u8 gap634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    u8 gap870[0x1374 - 0x870];
    u32 flags;
};

struct LgoWorld140 {
    char pad0[0x20c];
    void *f20c;
};

struct WorldView140 {
    u8 gap0[0x140 - 0x0];
    LgoWorld140 *p140;
    u8 gap144[0x5304 - 0x144];
    f32 amb[3];
    f32 scale;
};

extern i32 FUN_00703d20(void *a, nuvec_s *b, nuvec_s *c, nuvec_s *d);
f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk_GameObject54_24 {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags144; // 0xf8
    u8 padfc[0x19c - 0xfc];
};

struct Unk_GameObject54 {
    u8 pad0[0x24 - 0x0];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

struct GameObject_s {
    struct GameObject_s *objptr;
    u8 pad4[0x54 - 0x4];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x1fc - 0x58];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x24c - 0x200];
    char b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    char b257; // 0x257
    u8 pad258[0x5e0 - 0x258];
    nuvec_s light_intensity[3]; // 0x5e0
    nuvec_s light_direction[3]; // 0x604
    nuvec_s light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s old_light_ambient;      // 0x81c
    nuvec_s old_light_intensity[3]; // 0x828
    nuvec_s old_light_direction[3]; // 0x84c
    u8 pad870[0x11c8 - 0x870];
    f32 f120c; // 0x11c8
    u8 pad11cc[0x1224 - 0x11cc];
    f32 f1224;
    u8 pad1228[0x1260 - 0x1228];
    f32 f1260; // 0x1260
    i32 dynamic_light_id;
    u8 pad1268[0x1498 - 0x1268];
    f32 f1498;
    u8 pad149c[0x14b0 - 0x149c];
    f32 flicker_time; // 0x14b0
    u8 pad14b4[0x1522 - 0x14b4];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x1534 - 0x1524];
    f32 f15d4; // 0x1534
    u8 pad1538[0x15b0 - 0x1538];
};

struct Unk63e9b0Owner {
    GameObject_s *owner;
};

u64 Cheats_CheckFlags(u64 flags);
extern f32 g_unk00965868;
extern f32 g_unk0096586c;
extern f32 g_unk00965870;
extern f32 g_unk00965844;
extern f32 g_unk00ad0bb4;
extern f32 g_unk00ad0bb8;
extern i32 g_unk00965840;
float NuFmod(float a, float b);
extern i32 (*g_unk00ad0bc0)(GameObject_s *);
i32 qrand(void);
extern f32 g_unk00ad0bbc;
extern f32 g_unk00965848;
extern f32 g_unk0096584c;
f32 NuSinApprox(i32 angle);
extern i32 g_unk0096583c;

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

extern f32 g_unk009657e0;
void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0, NUVEC *direction1, NUVEC *colour1, NUVEC *direction2, NUVEC *colour2);
void NuRndrSetAmbientLightPS(NUVEC *colour);

static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return ((i32(*)(const NUVEC *))NuRndrSetAmbientLightPS)(ambient);
}

extern "C" void FUN_006139f0(Unk63e9b0Owner *object);

// Its own header: declaring it in nu3d_types.h changes FUN_006f9060's code.
struct NuDynamicLight {
    unsigned int data[0x12f0 / 4];
    NuDynamicLight();  // 0x0073a5b0
    ~NuDynamicLight(); // 0x006fec50
    static void destroy(NuDynamicLight *light);
};

// from lb1 gameapi/lighting_unk.cpp
void FreeGameObjectLights() {
    i32 i = 0;
    GameObject_s *object = (GameObject_s *)Obj;
    for (; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
            if (object->dynamic_light_id != -1) {
                rtlDynamicFree(object->dynamic_light_id);
                object->dynamic_light_id = -1;
            }
            for (i32 j = 0; j < 2; j++) {
                if (((NuDynamicLight **)(&object->dynamic_light_id + 1))[j] != 0) {
                    NuDynamicLight::destroy(((NuDynamicLight **)(&object->dynamic_light_id + 1))[j]);
                    ((NuDynamicLight **)(&object->dynamic_light_id + 1))[j] = 0;
                }
            }
        }
    }
}
