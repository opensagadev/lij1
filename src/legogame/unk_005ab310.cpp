// legogame/unk_005ab310.cpp: ported from lb1.
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

// The rest of this TU is the Mac's Lever file (.. Levers_RegisterGizmo
// 0x5bb4f0, Lever_MoveCode); callbacks named by their RegisterGizmo slot.

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
f32 g_unk009337c4 = 0.1441f;
i32 g_unk009337cc = -1;

typedef struct LEVER_s {
    u8 pad0[0x40 - 0x0];
    nuvec_s v40;     // 0x40
    nuvec_s v4c;     // 0x4c
    char name[0x10]; // 0x58
    nuvec_s pos68;   // 0x68
    f32 f74;         // 0x74
    f32 pull;        // 0x78
    f32 f7c;         // 0x7c
    f32 f80;         // 0x80
    f32 f84;         // 0x84
    u16 rot_y;       // 0x88
    u16 colour;      // 0x8a
    i16 plat;        // 0x8c, -1 = none
    u16 s8e;         // 0x8e
    u16 s90;         // 0x90
    u16 s92;         // 0x92

    union {
        struct {
            u16 b0 : 1;
            u16 being_pulled : 1;
            u16 goodie : 1;
            u16 baddie : 1;
            u16 visible : 1;
            u16 b5 : 1;
            u16 b6 : 1;
            u16 active : 1;
            u16 b8 : 1;
            u16 b9 : 1;
            u16 b10 : 1;
            u16 b11 : 1;
            u16 b12 : 1;
            u16 b13 : 1;
        };

        u16 state;
    };

    char colour_code; // 0x96
    u8 pad97[0xa0 - 0x97];
    nuhspecial_s special; // 0xa0
    f32 fac;              // 0xac
} LEVER;

extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

i32 Levers_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    char name[0x100];
    if (world->lever_count == 0) {
        i32 version = EdFileReadInt();
        world->lever_count = EdFileReadInt();
        for (i32 i = 0; i < world->lever_count; i++) {
            EdFileRead(world->levers[i].name, 0x10);
            EdFileReadNuVec(&world->levers[i].pos68);
            world->levers[i].rot_y = EdFileReadShort();
            world->levers[i].colour_code = EdFileReadChar();
            if (version >= 2) {
                world->levers[i].b5 = EdFileReadChar() & 1;
            }
            if (version >= 3) {
                world->levers[i].f80 = EdFileReadFloat();
            } else {
                world->levers[i].f80 = 2.0f;
            }
            if (version >= 4) {
                world->levers[i].b8 = EdFileReadChar() & 1;
            } else {
                world->levers[i].b8 = 0;
            }
            if (version >= 5) {
                EdFileReadNuVec(&world->levers[i].v4c);
                world->levers[i].f84 = EdFileReadFloat();
            } else {
                world->levers[i].v4c.x = world->levers[i].v4c.y = 0.0f;
                world->levers[i].v4c.z = -g_unk009337c4;
                world->levers[i].f84 = 1.0f;
            }
            if (version >= 6) {
                world->levers[i].b9 = EdFileReadChar() & 1;
            } else {
                world->levers[i].b9 = 0;
            }
            if (version >= 7) {
                i32 len = EdFileReadChar();
                if (len != 0) {
                    memset(name, 0, sizeof(name));
                    EdFileRead(name, len);
                    NuSpecialFind(world->scn140, &world->levers[i].special, name, 0);
                    if (!NuSpecialExistsFn(&world->levers[i].special)) {
                        memset(&world->levers[i].special, 0, sizeof(nuhspecial_s));
                    }
                }
            }
            if (version >= 8) {
                world->levers[i].b13 = EdFileReadChar() & 1;
            } else {
                world->levers[i].b13 = 0;
            }
            world->levers[i].plat = -1;
        }
        return 1;
    }
    return 0;
}

// from lb1 legogame/unk_005b9e30.cpp
void Levers_InitTerrain(WORLDINFO_s *world) {
    if (world->levers == NULL || g_unk009337cc == -1) {
        return;
    }
    for (i32 i = 0; i < world->lever_count; i++) {
        world->levers[i].plat = NewPlatPickupInst(&world->levers[i], g_unk009337cc);
        PlatInstRotate(world->levers[i].plat, 1);
    }
}

// from lb1 legogame/unk_005b9e30.cpp
void *Levers_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->levers = NULL;
    world->lever_count = 0;
    if (world->current_level->max_levers > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->levers = (LEVER *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_levers * sizeof(LEVER);
    }
    return world->levers;
}

extern i32 g_unk00933cbc;

// from lb1 batman/unk_005b9e10.cpp
void Lever_Release(GameObject_s *obj) {
    if (obj->b9db == g_unk00933cbc && obj->techno != NULL && !((LEVER *)obj->techno)->being_pulled) {
        ((LEVER *)obj->techno)->b0 = 0;
    }
}

extern "C" void DeletePlatinst(i32 index);

void Lever_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL && gizmo->object != NULL) {
        LEVER *lever = (LEVER *)gizmo->object;
        i32 was_visible = lever->visible;
        lever->visible = visible != 0;
        if (g_unk009337cc != -1) {
            if (lever->visible && !was_visible) {
                lever->plat = NewPlatPickupInst(lever, g_unk009337cc);
                PlatInstRotate(lever->plat, 1);
            } else if (!lever->visible && was_visible) {
                DeletePlatinst(lever->plat);
                lever->plat = -1;
            }
        }
    }
}

extern i32 g_unk0096055c;

typedef struct ZIPUP_s {
    numtx_s lower_mtx;             // 0x00
    numtx_s upper_mtx;             // 0x40
    char name[0x10];               // 0x80
    nuvec_s lower_position;        // 0x90
    nuvec_s hook_origin;           // 0x9c
    nuvec_s upper_position;        // 0xa8
    u16 hook_x_rotation;           // 0xb4
    u16 hook_y_rotation;           // 0xb6
    nuvec_s hook_position;         // 0xb8
    nuvec_s rider_start_offset;    // 0xc4
    nuvec_s rider_target_position; // 0xd0
    GameObject_s *occupant;        // 0xdc
    u16 pitch_adjustment;          // 0xe0
    u16 direction;                 // 0xe2
    u16 facing_angle;              // 0xe4
    u8 pade6[0xe8 - 0xe6];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0xe8 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0xe8 bit 6
    u16 visible : 1; // 0xe8 bit 7
    u16 in_use : 1;  // 0xe8 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0xe8 bit 10
    u8 pade9[0xec - 0xea];
    f32 lower_ground_height; // 0xec
    f32 upper_ground_height; // 0xf0
    u16 lower_x_rotation;    // 0xf4
    u16 upper_x_rotation;    // 0xf6
    u16 lower_z_rotation;    // 0xf8
    u16 upper_z_rotation;    // 0xfa
    i16 lower_sfx;           // 0xfc
    i16 upper_sfx;           // 0xfe
    u8 lower_b100;           // 0x100
    u8 upper_b101;           // 0x101
    u8 pad102[0x104 - 0x102];
} ZIPUP;

struct ZipUpUse_005ab230 {
    u8 pad0[0x94];
    u16 in_use : 1; // 0x94 bit 0
    u16 keep : 1;   // 0x94 bit 1
};

i32 Lever_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL && gizmo->object != NULL) {
        LEVER *lever = (LEVER *)gizmo->object;
        if (query & 1) {
            if (lever->active) {
                return value;
            }
            return value == 0;
        }
        lever->active = value == 0;
    }
    return 1;
}

extern "C" void Lever_GetAbsTargetPos(LEVER *lever, nuvec_s *out) {
    if (lever != NULL && out != NULL) {
        nuvec_s t = lever->v40;
        t.y += 0.005f;
        *out = t;
    }
}
struct nuvec_s;
