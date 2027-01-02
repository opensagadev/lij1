// gameapi/techno_unk.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include <stdio.h>
#include <stdlib.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
nuvec_s GrapplePointOffset = {0.0f, -0.023f, 0.169f};
f32 g_unk009333b0 = 1.0f;
i32 g_unk009333b4 = 1;
i32 g_unk009333b8 = 1;
u16 g_unk009333bc = 0x5555;
u32 g_unk009333c0 = 0xffffffff;
f32 g_unk009333c8[6] = {24.0f, 12.0f, 8.0f, 6.0f, 4.5f, 3.0f};
i32 g_unk009333e0 = 45;
struct nupad_s;
struct nuvec_s;

struct ViewA_lb1x005a7d20 {
    char pad0[0x78];
    char *p78;
    char pad1[0x8b - 0x7c];
    u8 f8b;
};

struct ViewB_lb1x005a7d20 {
    char pad0[0x1fc];
    u32 flags1fc;
    char pad1[0x112c - 0x200];
    nupad_s **pad112c;
};

struct TechnoSteerView {
    char pad0[0x5c];
    f32 x5c;
    char pad60[4];
    f32 x64;
    f32 x68, x6c, x70;
    char pad74[0x9bc - 0x74];
    TechnoSteerView *target; // 0x9bc
    char pad9c0[0x1440 - 0x9c0];
    f32 out0, out1, out2; // 0x1440
};

struct Unklb1x_5a7_d80Techno { // size 0xcc
    u8 pad0[0x8b];
    u8 f8b;
    u8 pad8c[0xb8 - 0x8c];
    void *fb8;
    u8 padbc[0xcc - 0xbc];
};

struct Unklb1x_5a7_d80Obj {
    u8 pad0[0x16];
    u8 f16;
};
struct WORLDINFO_s;

extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct nuhspecial_s;

struct TechnoWorldView {
    u8 pad0[0x2ad8 - 0x0];
    GIZMOSYS_s *gizmo_sys;
};

struct TechnoType_lb1x005a7e40 {
    u8 pad0[0x12];
    u16 flags12; // 0x12
    u8 pad14[0x1a - 0x14];
    i16 angle1a; // 0x1a
    u8 pad1c[0x58 - 0x1c];
    i16 s58; // 0x58
};

struct TECHNO_s {
    u8 pad0[0x68 - 0x0];
    f32 f68; // 0x68
    u8 pad6c[0x74 - 0x6c];
    f32 f74;                       // 0x74
    TechnoType_lb1x005a7e40 *type; // 0x78
    u8 pad7c[0x83 - 0x7c];
    u8 target_mode; // 0x83
    u8 flags84;     // 0x84
    u8 pad85[0x88 - 0x85];
    u16 angle88; // 0x88
    u8 pad8a[0x8b - 0x8a];
    u8 flags8b; // 0x8b
    u8 pad8c[0xb4 - 0x8c];
    void *controlled_object; // 0xb4
    f32 fb8;                 // 0xb8
    f32 fbc;                 // 0xbc
    u8 padc0[0xc4 - 0xc0];
};

struct TechnoArrayWorld_lb1x005a7e40 {
    u8 pad0[0x51ec];
    TECHNO_s *technos; // 0x51ec
    i32 count;         // 0x51f0
};

struct TechnoObstacleState_lb1x005a7e40 {
    u8 pad0[0x18];
    i32 i18; // 0x18
};

struct TechnoObstacle_lb1x005a7e40 {
    u8 pad0[0x34];
    TechnoObstacleState_lb1x005a7e40 *state; // 0x34
    u8 pad38[0xc4 - 0x38];
    u8 bc4; // 0xc4
};

struct TechnoModel_lb1x005a7e40 {
    u8 pad0[0xc];
    void **anims; // 0x0c
};

// Views of the model type for the stand-in below.
struct TechnoSlotA_lb1x005a7310 {
    i16 id;
    i8 axis;
    u8 scale;
    u16 angle;
    u16 pad6;
    nuvec_s v;
};

struct TechnoModelType_lb1x005a7310 {
    u8 pad0[0x1c];
    TechnoSlotA_lb1x005a7310 a[4];
};

struct TechnoEnt_lb1x005a7310 {
    u8 pad0[0x50];
    nuvec_s p50;
    u8 pad5c[0x78 - 0x5c];
    TechnoModelType_lb1x005a7310 *type; // 0x78
    i16 s7c;                            // 0x7c
    u8 pad7e[0x88 - 0x7e];
    i16 s88; // 0x88
};

struct GRAPPLEMTL_s {
    u32 head; // 0x00
    u8 pad4[0x40 - 4];
    u32 filter_mode : 4; // 0x40
    u32 alpha_mode : 2;
    u32 attrib6 : 2;
    u32 attrib8 : 2;
    u32 attrib10 : 2;
    u32 attrib12 : 2;
    u32 z_mode : 2;
    u32 attrib16 : 2;
    u32 attrib18 : 1;
    u32 attrib19 : 13;
    u8 pad44[0x70 - 0x44];
    f32 f70; // 0x70
    u16 tid; // 0x74
};

extern GRAPPLEMTL_s *GrappleMtls[4];

extern "C" numtl_s *NuMtlCreate(i32 count);

extern "C" void NuMtlUpdate(numtl_s *mtl);

extern "C" void NuMtlDestroy(GRAPPLEMTL_s *mtl);

extern "C" i32 NuTexRead(char *name, variptr_u *buffer, variptr_u buffer_end);

struct Unk59be40Inner {
    char pad0[0xa0];
    u32 flags;
};

struct Unk59be40Obj {
    char pad0[0x198];
    Unk59be40Inner **pp;
};

extern i32 g_unklb1x009604e0;
extern i32 g_unklb1x009604e4;
extern i32 g_unklb1x009604e8;
extern "C" i32 HIGHGAMEOBJECT;
extern char *g_unklb1x00ab364c;

extern "C" i32 LEGOCONTEXT_JUMP;

char *FindGameObjectByOwner(i32 a, char *skip, i32 c) {
    if (g_unklb1x009604e0 == -1 || g_unklb1x009604e4 == -1 || g_unklb1x009604e8 == -1) {
        return 0;
    }
    char *obj = g_unklb1x00ab364c;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x15b0) {
        u32 fl = *(u32 *)(obj + 0x1fc);
        if ((fl & 1) && (fl & 0x1000) && skip != obj) {
            i32 id = *(i8 *)(obj + 0x9c5);
            if (g_unklb1x009604e0 != -1 && (id == g_unklb1x009604e0 || id == g_unklb1x009604e4 || id == g_unklb1x009604e8) &&
                *(i32 *)(obj + 0x9a8) == a) {
                return obj;
            }
            if (c != 0 && *(i32 *)(obj + 0x3ec) == c && LEGOCONTEXT_JUMP != -1 && id == LEGOCONTEXT_JUMP) {
                return obj;
            }
        }
    }
    return 0;
}

static __declspec(noinline) Unk59be40Inner *Unk59be40(Unk59be40Obj *o) {
    if (o->pp != 0) {
        Unk59be40Inner *i = *o->pp;
        if (i != 0 && (i->flags & 0x4000) != 0 && (i->flags & 1) == 0) {
            return i;
        }
    }
    return 0;
}

struct Unk5a9b80Ent {
    u8 pad0[0x24];
    f32 f24;
    f32 f28;
    f32 f2c;
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3c[0x19c - 0x3c];
};

struct Unk5a9b80Obj {
    u8 pad0[0x5184 - 0x0];
    Unk5a9b80Ent *ents;
    i32 count;
};

// from lb1 gameapi/techno_unk.cpp
Unk5a9b80Ent *FUN_0059c210(Unk5a9b80Obj *obj, nuvec_s *pos) {
    nuvec_s center;
    Unk5a9b80Ent *found = 0;
    f32 best = 1e9f;
    Unk5a9b80Ent *e = obj->ents;
    i32 i;
    if (e == 0) {
        return 0;
    }
    for (i = 0; i < obj->count; i++, e++) {
        f32 d;
        f64 h = 0.5;
        center.x = (e->f30 + e->f24) * h;
        center.y = (e->f34 + e->f28) * h;
        center.z = (e->f38 + e->f2c) * h;
        d = NuVecDistSqr(&center, pos, 0);
        if (d < best) {
            best = d;
            found = e;
        }
    }
    return found;
}

struct Unklb1x_5a9_b80Obj {
    u8 pad0[0x51f4];
    Unk5a9b80Ent *ents;
    i32 count;
};

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "legoapi/core/input/qrand.h"
#include "lb1/gameapi/anim_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nurand.h"

typedef struct GRAPPLEROPEPOINT_s {
    nuvec_s pos; // 0x00
    u8 padc[0x24 - 0xc];
} GRAPPLEROPEPOINT;

typedef struct GRAPPLE_s {
    char name[0x10];         // 0x00
    nuvec_s position;        // 0x10
    u8 has_terrain_platform; // 0x1c
    u8 b1d;
    u16 active : 1;                  // 0x1e
    u16 visible : 1;                 // 0x1e bit 1
    u16 disabled : 1;                // 0x1e bit 2
    u16 reversed : 1;                // 0x1e bit 3
    u16 b4 : 1;                      // 0x1e bit 4
    u16 no_special : 1;              // 0x1e bit 5
    u16 b6 : 2;                      // 0x1e bits 6-7
    u16 b8 : 8;                      // 0x1f
    u16 y_rotation;                  // 0x20
    u16 x_rotation;                  // 0x22
    nuvec_s ground_position;         // 0x24
    nuvec_s hook_position;           // 0x30
    nuvec_s shadow_probe_position;   // 0x3c
    u16 ground_x_rotation;           // 0x48
    u16 ground_z_rotation;           // 0x4a
    f32 f4c;                         // 0x4c
    f32 rope_length;                 // 0x50
    void *attached_object;           // 0x54
    f32 f58;                         // 0x58
    GRAPPLEROPEPOINT rope_points[6]; // 0x5c
    nuvec_s target_rope_points[6];   // 0x134
    nuhspecial_s display_special;    // 0x17c
    char name2[0x10];                // 0x188
    struct GIZMO_s *gizmo;           // 0x198
} GRAPPLE;

struct Unklb1x_5a9_ab0Tech {
    u8 pad0[0x1dc];
    f32 f1dc;
    u8 pad1e0[0x24d - 0x1e0];
    u8 b24d;
};

struct Unk5a9860Ent {
    u8 pad0[0x1c];
    u8 b1c;
    u8 pad1d;
    u16 active : 1;
    u16 visible : 1;
    u16 disabled : 1;
    u16 rest : 13;
    u8 pad20[0x28 - 0x20];
    f32 f28;
    u8 pad2c[4];
    nuvec_s p30;
    u8 pad3c[4];
    f32 f40;
    u8 pad44[0x50 - 0x44];
    f32 f50;
    void *p54;
    u8 pad58[0x198 - 0x58];
    Unk59be40Inner **pp198;
};

struct Unklb1x_5a9_860Tech {
    u8 pad0[0x6c];
    f32 f6c;
    u8 pad70[0x84 - 0x70];
    f32 f84;
    u8 pad88[0x190 - 0x88];
    nuvec_s p190;
    u8 pad19c[0x1fc - 0x19c];
    u32 flags1fc;
    u8 pad200[0x24d - 0x200];
    u8 b24d;
    u8 pad24e[0x98c - 0x24e];
    f32 f98c;
    u8 pad990[0x9db - 0x990];
    i8 b9db;
    u8 pad9dc[0x1310 - 0x9dc];

    union {
        u32 flags1310;

        struct {
            u32 : 23;
            u32 bit23 : 1;
        };
    };
};

extern GRAPPLE DynamicGrapple[4];
static GRAPPLEMTL_s *g_unk00a92eec;

extern "C" struct numtl_s *NuMtlCreate3D(i32 count);

void InitGrappleMtl(char *name, variptr_u *buffer, variptr_u *buffer_end) {
    g_unk00a92eec = 0;
    if (name != 0) {
        buffer->addr = (buffer->addr + 0xf) & ~0xf;
        i32 tid = NuTexRead(name, buffer, *buffer_end);
        if (tid == 0) {
            g_unk00a92eec = 0;
        } else {
            GRAPPLEMTL_s *mtl = (GRAPPLEMTL_s *)NuMtlCreate3D(1);
            g_unk00a92eec = mtl;
            mtl->f70 = 1.0f;
            mtl->filter_mode = 0;
            mtl->alpha_mode = 1;
            mtl->attrib8 = 0;
            mtl->attrib10 = 0;
            mtl->attrib12 = 2;
            mtl->z_mode = 0;
            mtl->attrib16 = 2;
            mtl->tid = tid;
            NuMtlUpdate((numtl_s *)mtl);
        }
    }
}

void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end) {
    char name[0x20];
    if (GrappleMtls[0] != 0) {
        GrappleMtls[0]->head = 0x04040404;
    }
    for (i32 i = 0; i < 4; i++) {
        GRAPPLEMTL_s *mtl = (GRAPPLEMTL_s *)NuMtlCreate(1);
        if (mtl != 0) {
            mtl->f70 = 1.0f;
            mtl->filter_mode = 1;
            mtl->alpha_mode = 1;
            mtl->attrib8 = 0;
            mtl->attrib10 = 0;
            mtl->attrib12 = 2;
            mtl->z_mode = 0;
            mtl->attrib16 = 2;
            sprintf(name, "stuff\\Rope%i", i + 1);
            buffer->addr = (buffer->addr + 0xf) & ~0xf;
            i32 tid = NuTexRead(name, buffer, *buffer_end);
            if (tid == 0) {
                NuMtlDestroy(mtl);
            } else {
                mtl->tid = tid;
                GrappleMtls[i] = mtl;
                NuMtlUpdate((numtl_s *)mtl);
            }
        }
    }
}

// The Grapple gizmo callbacks (Mac Grapples_*), named by their
// RegisterGizmo 0x5ab830 slot.

typedef struct GRAPPLEPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} GRAPPLEPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 FindGameObjectByOwner(GRAPPLE *grapple, i32 a, i32 b);

void Grapples_Update(void *world, void *unused, f32 dt);

void Grapples_Draw(void *world, void *unused, f32 dt);

extern "C" i32 EdFileReadInt(void);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" u16 EdFileReadUnsignedShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" char EdFileReadChar(void);

extern "C" u8 EdFileReadUnsignedChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

f32 Unk_InlineUser_0059b420(i32 angle) {
    return NuCosApprox(angle);
}

i32 Grapples_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    char special_name[256];
    if (world->grapple_count == 0) {
        i32 version = EdFileReadInt();
        world->grapple_count = EdFileReadInt();
        for (i32 index = 0; index < world->grapple_count; index++) {
            EdFileRead(world->grapples[index].name, 16);
            EdFileReadNuVec(&world->grapples[index].position);
            if (version >= 2) {
                world->grapples[index].y_rotation = EdFileReadUnsignedShort();
            } else {
                EdFileReadUnsignedShort();
                world->grapples[index].y_rotation = EdFileReadUnsignedShort();
            }
            if (version >= 3) {
                world->grapples[index].f4c = EdFileReadFloat();
            } else {
                world->grapples[index].f4c = 1.0f;
            }
            if (version >= 4) {
                world->grapples[index].disabled = EdFileReadChar() != 0;
                world->grapples[index].rope_length = EdFileReadFloat();
            } else {
                world->grapples[index].disabled = 0;
                world->grapples[index].rope_length = 2.0f;
            }
            if (version >= 5) {
                world->grapples[index].x_rotation = EdFileReadUnsignedShort();
            } else {
                world->grapples[index].x_rotation = 0;
            }
            if (version >= 6) {
                world->grapples[index].reversed = EdFileReadChar() != 0;
            } else {
                world->grapples[index].reversed = 0;
            }
            memset(&world->grapples[index].display_special, 0, sizeof(nuhspecial_s));
            if (version >= 7) {
                i32 name_length = EdFileReadUnsignedChar();
                if (name_length > 0) {
                    EdFileRead(special_name, name_length);
                    special_name[name_length] = '\0';
                    NuSpecialFind(world->scn140, &world->grapples[index].display_special, special_name, 1);
                }
            }
            if (version >= 8) {
                world->grapples[index].no_special = EdFileReadChar();
            } else if (NuSpecialExistsFn(&world->grapples[index].display_special)) {
                world->grapples[index].no_special = 0;
            } else {
                world->grapples[index].no_special = 1;
            }
            if (version >= 9) {
                world->grapples[index].b6 = EdFileReadChar();
            } else {
                world->grapples[index].b6 = 0;
            }
            if (version >= 10) {
                EdFileRead(world->grapples[index].name2, 16);
            } else {
                world->grapples[index].name2[0] = '\0';
            }
            if (version >= 11) {
                world->grapples[index].b8 = EdFileReadChar();
            } else {
                world->grapples[index].b8 = 0x80;
            }
        }
        return 1;
    }
    return 0;
}

void *Grapples_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->grapples = NULL;
    world->grapple_count = 0;
    if (world->current_level->max_grapples > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->grapples = (GRAPPLE *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_grapples * sizeof(GRAPPLE);
    }
    return world->grapples;
}

static void Grapple_ResetRopePoints(GRAPPLE *grapple) {
    f32 segment_length = grapple->rope_length / 6.0f;
    for (i32 i = 0; i < 6; i++) {
        grapple->target_rope_points[i].x = grapple->hook_position.x;
        grapple->target_rope_points[i].y = grapple->hook_position.y - (segment_length * (f32)i + segment_length);
        grapple->target_rope_points[i].z = grapple->hook_position.z;
    }
}

extern "C" void NewTerrPlatformsOff(void);

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

static void Grapple_ResetShadow(GRAPPLE *grapple, nuvec_s *offset, nuvec_s *position, i32 has_terrain_platform) {
    if (offset != NULL) {
        NuVecRotateX(&grapple->hook_position, offset, grapple->x_rotation);
        NuVecRotateY(&grapple->hook_position, &grapple->hook_position, grapple->y_rotation);
        NuVecAdd(&grapple->hook_position, &grapple->hook_position, position);
    } else {
        grapple->hook_position = *position;
    }
    grapple->position = *position;
    grapple->shadow_probe_position.x = grapple->hook_position.x;
    grapple->shadow_probe_position.y = grapple->hook_position.y - 0.1f;
    grapple->shadow_probe_position.z = grapple->hook_position.z;
    grapple->ground_position.x = grapple->hook_position.x;
    grapple->ground_position.z = grapple->hook_position.z;
    if (!has_terrain_platform) {
        NewTerrPlatformsOff();
    }
    f32 ground = GameShadow(NULL, &grapple->hook_position, 0.0f, -1);
    grapple->ground_position.y = ground;
    if (ground != 2000000.0) {
        grapple->ground_position.y = ground + 0.005f;
        FindAnglesZX(&ShadNorm, &grapple->ground_x_rotation, &grapple->ground_z_rotation);
    }
}

extern i32 blowup_gizmotype_id;

static void Grapple_Reset(GRAPPLE *grapple) {
    Grapple_ResetShadow(grapple, &GrapplePointOffset, &grapple->position, grapple->has_terrain_platform);
    if (grapple->ground_position.y != 2000000.0) {
        f32 available = grapple->hook_position.y - (grapple->ground_position.y + 0.1f);
        if (available < grapple->rope_length) {
            grapple->rope_length = available;
            if (grapple->rope_length < 0.7f) {
                grapple->rope_length = 0.7f;
            }
        }
    }
    Grapple_ResetRopePoints(grapple);
    for (i32 i = 0; i < 6; i++) {
        grapple->rope_points[i].pos = grapple->target_rope_points[i];
    }
    grapple->f58 = 0.0f;
    grapple->active = 1;
    grapple->visible = 1;
    grapple->has_terrain_platform = 0;
    if (grapple->name2[0] != '\0') {
        grapple->gizmo = GizmoFindByName(WorldInfo_CurrentlyActive()->gizmoSys2b0c, -1, grapple->name2);
        if (grapple->gizmo == NULL || grapple->gizmo->type_id == blowup_gizmotype_id) {
            return;
        }
    }
    grapple->gizmo = NULL;
}

GRAPPLE *DynamicGrapple_FindNearest(i32 unused, nuvec_s *pos) {
    f32 best = 1e9f;
    GRAPPLE *result = 0;
    GRAPPLE *g;
    i32 n;
    g = DynamicGrapple;
    n = 4;
    do {
        if (g->attached_object != 0) {
            f32 d = NuVecDistSqr(pos, &g->position, 0);
            if (d < best) {
                best = d;
                result = g;
            }
        }
        g++;
    } while (--n >= 1);
    return result;
}

GRAPPLE *DynamicGrapple_FindByName(char *name) {
    if (name == NULL) {
        return NULL;
    }
    GRAPPLE *g = DynamicGrapple;
    for (i32 i = 0; i < 4; i++, g++) {
        if (g->attached_object != NULL && NuStrICmp(g->name, name) != 0) {
            return g;
        }
    }
    return NULL;
}

extern i32 g_unk00936210;
extern "C" i32 editor_active;
extern u32 g_unk009359cc[][7];
extern "C" f32 EShadY;

extern "C" i32 EShadowInfo(void);

struct nuvtx_tc1_s {
    nuvec_s pnt;
    nuvec_s nrm;
    u32 diffuse;
    f32 u;
    f32 v;
};
struct numtl_s;

void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

void DrawRopeCurvedDC(nuvtx_tc1_s *start, nuvtx_tc1_s *verts, i32 count, i32 unused, numtl_s *material, f32 a, f32 b, u8 shade);

extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// Draws every dynamic grapple (register convention: world in edi, count in
// eax, first grapple in ecx).
static void Grapples_DrawList(char *world, GRAPPLE *g, i32 count) {
    if (world != 0 && g != 0) {
        numtx_s m;
        for (i32 i = 0; i < count; i++) {
            if (g->visible) {
                if (g->no_special && g_unk00936210 != -1 && *(u8 *)(*(char **)(world + 0x2ad0) + g_unk00936210 * 0x10 + 0xe) != 0) {
                    NuMtxSetRotationX(&m, g->x_rotation);
                    NuMtxRotateY(&m, g->y_rotation);
                    NuMtxTranslate(&m, &g->position);
                    NuSpecialDrawAt((nuhspecial_s *)(*(char **)(world + 0x2ad0) + g_unk00936210 * 0x10), &m);
                }
                if (g->active) {
                    if (g->disabled && FindGameObjectByOwner((i32)g, 0, 0) == 0) {
                        nuvtx_tc1_s start[2];
                        start[0].pnt = g->hook_position;
                        f32 a = 12.5f;
                        if (g->b6 == 3) {
                            a = 18.75f;
                        }
                        f32 b;
                        if (Unk59be40((Unk59be40Obj *)g) != 0) {
                            b = 0.0f;
                        } else {
                            b = g->rope_length;
                        }
                        DrawRopeCurvedDC(start, (nuvtx_tc1_s *)g->rope_points, 6, 0, (numtl_s *)GrappleMtls[g->b6], a, b, g->b8);
                        nuvec_s pos = g->rope_points[5].pos;
                        pos.y = GameShadow(0, &pos, 0.0f, -1);
                        if (pos.y != 2000000.0) {
                            i32 layer = EShadowInfo();
                            if (EShadY == 2000000.0 || (u32)layer > 0x10 || (g_unk009359cc[layer][0] & 1) == 0) {
                                pos.y = pos.y + 0.004999999888241291;
                                u32 xr;
                                u32 zr;
                                FindAnglesZX(&ShadNorm, (u16 *)&xr, (u16 *)&zr);
                                FloorTarget_Draw((WORLDINFO_s *)world, &pos, xr, zr, 1.0f, 0.333f, -1, -1);
                            }
                        }
                    }
                    if ((!g->disabled || editor_active != 0) && (g->has_terrain_platform == 0 || g->b4)) {
                        FloorTarget_Draw((WORLDINFO_s *)world, &g->ground_position, g->ground_x_rotation, g->ground_z_rotation, 1.0f, 1.0f,
                                         -1, -1);
                    }
                }
            }
            g++;
        }
    }
}

extern "C" void EnableShadowMapRendering(i32 enable);

extern "C" void ResetShadowMapRendering();

// from lb1 gameapi/techno_unk.cpp
void Grapples_Draw(void *world, void *unused, f32 dt) {
    NuFmod(GameTimer.time_elapsed, 5.0f);
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    EnableShadowMapRendering(0);
    Grapples_DrawList((char *)world, *(GRAPPLE **)((char *)world + 0x5184), *(i32 *)((char *)world + 0x5188));
    Grapples_DrawList((char *)world, DynamicGrapple, 4);
    ResetShadowMapRendering();
}

void Grapples_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
    if (world == NULL) {
        return;
    }
    GRAPPLE *grapple;
    i32 index;
    i32 word;
    u32 bit;
    grapple = world->grapples;
    if (grapple != NULL) {
        for (index = 0; index < world->grapple_count; ++index, ++grapple) {
            Grapple_Reset(&world->grapples[index]);
            if (progress != NULL && index < 32) {
                word = index / 32;
                bit = 1u << (index & 31);
                grapple->visible = (progress->visible[word] & bit) != 0;
                grapple->active = (progress->active[word] & bit) != 0;
            }
        }
    }
    grapple = DynamicGrapple;
    for (index = 0; index < 4; ++index, ++grapple) {
        sprintf(grapple->name, "dynamic%i", index + 1);
        grapple->visible = 0;
        grapple->y_rotation = 0;
        grapple->active = 1;
        grapple->attached_object = NULL;
        grapple->has_terrain_platform = 1;
    }
}

extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;
extern i32 g_unk00933c1c;

// from lb1 gameapi/techno_unk.cpp
static i32 FindTwoGameObjects(char **out, i32 a, char *skip, i32 c) {
    if (g_unk00933c5c == -1 || g_unk00933c60 == -1 || g_unk00933c64 == -1) {
        return 0;
    }
    if (out != 0) {
        out[1] = 0;
        out[0] = 0;
    }
    i32 n = 0;
    char *obj = (char *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x15b0) {
        u32 fl = *(u32 *)(obj + 0x1fc);
        if ((fl & 1) && (fl & 0x1000) && skip != obj) {
            if (g_unk00933c5c != -1 &&
                (*(i8 *)(obj + 0x9c5) == g_unk00933c5c || *(i8 *)(obj + 0x9c5) == g_unk00933c60 || *(i8 *)(obj + 0x9c5) == g_unk00933c64) &&
                *(i32 *)(obj + 0x9a8) == a) {
                if (out != 0) {
                    out[n] = obj;
                }
                n++;
            }
            if (n < 2) {
                if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk00933c1c != -1 && *(i8 *)(obj + 0x9c5) == g_unk00933c1c) {
                    if (out != 0) {
                        out[n] = obj;
                    }
                    n++;
                }
            }
            if (n == 2) {
                if (c == 0 && out != 0) {
                    char *p = out[1];
                    char *q = out[0];
                    if (*(f32 *)(p + 0x97c) < *(f32 *)(q + 0x97c)) {
                        out[0] = p;
                        out[1] = q;
                    }
                }
                return 2;
            }
        }
    }
    return n;
}

i32 Unk_InlineUser_0059bd10(char **out, i32 a, char *skip, i32 c) {
    return FindTwoGameObjects(out, a, skip, c);
}

// The fields read here sit behind a pointer to a struct not placed yet.
struct Unk5a9810Inner {
    u8 pad0[0xa0 - 0x0];
    u32 flags; // 0xa0
};

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;

struct GrappleCameraYaw {
    u8 pad0[0x1fc - 0x0];
    i32 yaw; // 0x1fc
};

// from lb1 gameapi/techno_unk.cpp
static void FUN_0059be70(GRAPPLE *grapple, i32 count, nuvec_s *pos, GameObject_s *object, void **out, f32 *dist) {
    nuvec_s v;
    for (i32 i = 0; i < count; ++i, ++grapple) {
        f32 d;
        if (object != 0) {
            if (!grapple->visible || !grapple->active) {
                continue;
            }
            if (grapple->has_terrain_platform != 0 && grapple->attached_object == 0) {
                continue;
            }
            if (grapple->disabled) {
                if (FindTwoGameObjects(0, (i32)grapple, 0, 0) >= 2) {
                    continue;
                }
                if (grapple->gizmo != 0) {
                    Unk5a9810Inner *inner = (Unk5a9810Inner *)grapple->gizmo->object;
                    if (inner != 0 && (inner->flags & 0x4000) != 0 && (inner->flags & 1) == 0) {
                        continue;
                    }
                }
                if (object->flags1fc & 0x80) {
                    if (object->b24d != 0 && !(object->flags1310 & 0x400000)) {
                        continue;
                    }
                    if (!(object->velocity.y <= 0.0f) && !(object->flags1310 & 0x400000)) {
                        continue;
                    }
                    if (object->b9db != -1) {
                        if (g_unk00933c1c == -1 || object->b9db != g_unk00933c1c) {
                            continue;
                        }
                        if (!(object->f98c >= 0.10000000149011612)) {
                            continue;
                        }
                    }
                }
            }
            if (!((!object->b1310_22 && object->upper_position.y < grapple->shadow_probe_position.y) ||
                  (object->b1310_22 && object->upper_position.y < grapple->hook_position.y))) {
                continue;
            }
            if (!((grapple->disabled &&
                   object->upper_position.y > grapple->hook_position.y - (grapple->rope_length + 0.10000000149011612)) ||
                  (!grapple->disabled && object->v80.y > grapple->ground_position.y))) {
                continue;
            }
            NuVecSub(&v, &object->upper_position, &grapple->hook_position);
            NuVecRotateY(&v, &v, -((GrappleCameraYaw *)GameCam)->yaw);
            f32 side = NuFabs(v.z);
            if (!(side < 0.5f)) {
                continue;
            }
            d = v.x * v.x;
            if (d < *dist) {
                *dist = d;
                *out = grapple;
            }
        } else {
            d = NuVecDistSqr(pos, &grapple->hook_position, 0);
            if (d < *dist) {
                *out = grapple;
                *dist = d;
            }
        }
    }
}

extern i32 g_unk00a92ee8;

// from lb1 gameapi/techno_unk.cpp
void *FUN_0059c150(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *object, f32 *out_dist) {
    void *found;
    f32 d;
    if (world->grapples == 0) {
        return 0;
    }
    found = 0;
    if (object) {
        d = object->radius;
        if (!object->b24d && g_unk00a92ee8 == 0) {
            d = d + d;
        }
        d = d + 0.25;
        d = d * d;
    } else {
        d = 1e9f;
    }
    FUN_0059be70((GRAPPLE *)world->grapples, world->grapple_count, pos, object, &found, &d);
    if (object) {
        FUN_0059be70(DynamicGrapple, 4, pos, object, &found, &d);
    }
    if (out_dist) {
        *out_dist = d;
    }
    return found;
}

extern i32 g_unk00a92f00;

// from lb1 gameapi/techno_unk.cpp
static i32 Grapple_GetAttachPoints(GameObject_s *object, nuvec_s *out, GRAPPLE *target) {
    i32 n = 1;
    i32 a = object->p54->p24->grapple_locator[0];
    if (a != -1 && object->p50->locator_present[a] != 0) {
        *out = *(nuvec_s *)&object->locator_mtx[a].m[12];
        i32 b = object->p54->p24->grapple_locator[1];
        if (b != -1 && object->p50->locator_present[b] != 0) {
            *(out + 1) = *(nuvec_s *)&object->locator_mtx[b].m[12];
            n = 2;
        }
    } else {
        if (((GRAPPLE *)object->techno)->disabled) {
            *out = object->v80;
        } else {
            *out = object->upper_position;
        }
    }
    if (n == 2) {
        nuvec_s *out2 = out + 1;
        if (g_unk00a92f00 != 0) {
            out->x = (out2->x + out->x) * 0.5;
            out->y = (out[1].y + out->y) * 0.5;
            out->z = (out[1].z + out->z) * 0.5;
            n = 1;
        } else {
            f64 d1 = NuVecDistSqr(out, &target->hook_position, 0);
            if (NuVecDistSqr(out2, &target->hook_position, 0) < d1) {
                nuvec_s t = *out;
                out[0] = out[1];
                out[1] = t;
            }
        }
    }
    return n;
}

numtx_s *NuCameraGetViewportMtx(void);

void MtxCalcCheapFaceY(f32 *m, f32 *pos) {
    f32 *vp = (f32 *)NuCameraGetViewportMtx();
    nuvec_s v;
    nuvec_s w;
    v.x = -vp[0];
    v.y = 0.0f;
    v.z = -vp[8];
    NuVecNorm(&v, &v);
    m[0] = v.x;
    m[1] = v.y;
    m[2] = v.z;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    w.x = -vp[2];
    w.y = 0.0f;
    w.z = -vp[10];
    NuVecNorm(&w, &w);
    m[8] = w.x;
    m[9] = w.y;
    m[10] = w.z;
    m[11] = 0.0f;
    m[7] = 0.0f;
    m[3] = 0.0f;
    m[15] = 1.0f;
    m[12] = pos[0];
    m[13] = pos[1];
    m[14] = pos[2];
}

extern i32 g_unk00936200;

// Draws one grapple rope (and, with an attached object, the rope to it).
// from lb1 gameapi/techno_unk.cpp
void FUN_0059ca00(GameObject_s *obj, GameObject_s *tgt) {
    nuvtx_tc1_s vtx[11];
    nuvtx_tc1_s start;
    nuvec_s ends[2][2];
    nuvec_s shadow;
    numtx_s m;
    i32 cnt[2];
    i32 n;
    f32 r;
    u16 xr;
    u16 zr;
    i32 i;
    i32 j;
    i32 k;

    if (!((GRAPPLE *)obj->techno)->disabled && (obj->flags9e4 & 0x800000)) {
        if (((void **)obj->p50->p0c)[obj->s9d0] != 0 && AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->s9d0, 0, 0) == 0) {
            return;
        }
    }
    if (obj->b9d9 > 0 && obj->b9db == g_unk00933c5c) {
        return;
    }
    for (i = 0; i < 11; i++) {
        vtx[i].diffuse = g_unk009333c0;
    }
    vtx->pnt = ((GRAPPLE *)obj->techno)->hook_position;
    cnt[0] = Grapple_GetAttachPoints(obj, ends[0], (GRAPPLE *)obj->techno);
    vtx[1].pnt = ends[0][0];
    k = 2;
    if (cnt[0] == 2) {
        vtx[2].pnt = ends[0][1];
        k = 3;
    }
    if (tgt != 0) {
        cnt[1] = Grapple_GetAttachPoints(tgt, ends[1], (GRAPPLE *)tgt->techno);
        vtx[k++].pnt = ends[1][0];
        if (cnt[1] == 2) {
            vtx[k++].pnt = ends[1][1];
        }
    }
    if (((GRAPPLE *)obj->techno)->disabled) {
        r = 12.5f;
        for (i = 0; i < 6; i++) {
            vtx[k + i].pnt = ((GRAPPLE *)obj->techno)->rope_points[i].pos;
        }
        k += 6;
        start.pnt = ((GRAPPLE *)obj->techno)->hook_position;
        if (((GRAPPLE *)obj->techno)->b6 == 3) {
            r = 21.875f;
        }
        DrawRopeCurvedDC(&start, vtx, k, 0, (numtl_s *)GrappleMtls[((GRAPPLE *)obj->techno)->b6], r, ((GRAPPLE *)obj->techno)->rope_length,
                         ((GRAPPLE *)obj->techno)->b8);
        shadow = ((GRAPPLE *)obj->techno)->rope_points[5].pos;
        shadow.y = GameShadow(0, &shadow, 0.0f, -1);
        if (shadow.y != 2000000.0) {
            shadow.y += 0.005f;
            FindAnglesZX(&ShadNorm, &xr, &zr);
            FloorTarget_Draw(WORLD, &shadow, xr, zr, 1.0f, 0.333f, -1, -1);
        }
        if (g_unk00a92f00 != 0 && g_unk00936200 != -1 && WORLD->lev_objs[g_unk00936200].active != 0) {
            nuvec_s p;
            nuvec_s d;
            p = vtx->pnt;
            i = 0;
            n = (i32)(((GRAPPLE *)obj->techno)->rope_length * 4.0);
            for (j = 0; j < n; j++) {
                NuVecSub(&d, &p, &vtx[i + 1].pnt);
                NuVecRotateY(&d, &d, -(i32)((GRAPPLE *)obj->techno)->y_rotation);
                FindAnglesZX(&d, &xr, &zr);
                NuMtxSetRotationY(&m, ((GRAPPLE *)obj->techno)->y_rotation);
                NuMtxRotateZ(&m, zr);
                NuMtxRotateX(&m, xr);
                NuMtxRotateY(&m, ((GRAPPLE *)obj->techno)->y_rotation);
                NuMtxTranslate(&m, &p);
                NuSpecialDrawAt(&WORLD->lev_objs[g_unk00936200].special, &m);
                r = 0.25f;
                do {
                    f32 dist = NuVecDist(&vtx[i + 1].pnt, &p, &d);
                    if (dist < r) {
                        r -= dist;
                        i++;
                        p = vtx[i].pnt;
                    } else {
                        NuVecNorm(&d, &d);
                        NuVecScale(&d, &d, r);
                        NuVecAdd(&p, &p, &d);
                        break;
                    }
                } while (r > 0.0f);
            }
        }
    }
}

// from lb1 gameapi/techno_unk.cpp
void FUN_0059cfc0(char *world) {
    char *e = *(char **)(world + 0x5184);
    if (e != 0) {
        for (i32 i = 0; i < *(i32 *)(world + 0x5188); i++) {
            u16 f = *(u16 *)(e + 0x1e);
            if ((f & 4) && (f & 1) && (f & 2)) {
                char *pair[2];
                if (FindTwoGameObjects(pair, (i32)e, 0, 0) > 0) {
                    FUN_0059ca00((GameObject_s *)pair[0], (GameObject_s *)pair[1]);
                }
            }
            e += 0x19c;
        }
    }
}

void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 speed);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern f32 FRAMETIME;
extern i32 g_unk00933c3c;
extern GameObject_s *Player[8];

struct GrappleTarget {
    u8 pad0[0x58 - 0x0];
    nuvec_s mid_position; // 0x58
    u8 pad64[0xa0 - 0x64];
    u32 flags; // 0xa0
};

// from lb1 gameapi/techno_unk.cpp
void Grapples_Update(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GRAPPLE *g = world->grapples;
    GameObject_s *occupant;
    f32 ground;
    f32 slack;
    f32 length;
    f32 scale;
    nuvec_s attachment;
    nuvec_s direction;
    i32 point;
    for (i32 idx = 0; idx < world->grapple_count; idx++, g++) {
        if (!(g->active && g->visible)) {
            continue;
        }
        if (g->f58 > 0.0f) {
            g->f58 = g->f58 - FRAMETIME;
        }
        if (NuSpecialExistsFn(&g->display_special)) {
            nuvec_s *dp = NuSpecialGetDrawPos(&g->display_special);
            g->hook_position = *dp;
            g->position = *dp;
            g->shadow_probe_position.x = g->hook_position.x;
            g->shadow_probe_position.y = g->hook_position.y - 0.10000000149011612;
            g->shadow_probe_position.z = g->hook_position.z;
            g->ground_position.x = g->hook_position.x;
            g->ground_position.z = g->hook_position.z;
            ground = GameShadow(0, &g->hook_position, 0.0f, -1);
            g->ground_position.y = ground;
            if (ground != 2000000.0) {
                g->ground_position.y = ground + (f64)0.005f;
                FindAnglesZX(&ShadNorm, &g->ground_x_rotation, &g->ground_z_rotation);
            }
        }
        if (!g->disabled) {
            continue;
        }
        GIZMO_s *att = g->gizmo;
        if (att && att->object && ((GrappleTarget *)att->object)->flags & 0x4000 && !(((GrappleTarget *)att->object)->flags & 1)) {
            NuVecSub(&direction, &((GrappleTarget *)att->object)->mid_position, &g->hook_position);
            for (point = 0; point < 6; point++) {
                scale = (point + 1) / 6.0;
                g->target_rope_points[point].x = direction.x * scale + g->hook_position.x;
                g->target_rope_points[point].y = direction.y * scale + g->hook_position.y;
                g->target_rope_points[point].z = direction.z * scale + g->hook_position.z;
                if (point < 5) {
                    g->target_rope_points[point].x +=
                        NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + point * 0x2000) *
                        (scale * 0.02500000037252903);
                    g->target_rope_points[point].y +=
                        NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 2.88f) / 2.880000114440918 * 65536.0) + point * 0x160b) *
                        (scale * 0.02500000037252903);
                    g->target_rope_points[point].z +=
                        NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.217f) / 1.2170000076293945 * 65536.0) + point * 0x2666) *
                        (scale * 0.02500000037252903);
                    f32 sag = NuFabs(direction.y);
                    g->target_rope_points[point].y -= NuSinApprox((i32)(scale * 32768.0)) * (sag / 6.0);
                }
            }
        } else {
            GameObject_s *pair[2];
            i32 count = FindTwoGameObjects((char **)pair, (i32)g, 0, 0);
            if (count > 0) {
                nuvec_s out[2];
                occupant = count == 1 ? pair[0] : pair[1];
                if (Grapple_GetAttachPoints(occupant, out, g) == 2) {
                    attachment = out[1];
                } else {
                    attachment = out[0];
                }
            } else {
                occupant = 0;
                length = g->rope_length * 0.3330000042915344;
                scale = g->rope_length * 0.012500000186264515;
                attachment.x =
                    NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + idx * 0x2000) * scale + g->hook_position.x;
                attachment.y = g->hook_position.y - length;
                attachment.z =
                    NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.217f) / 1.2170000076293945 * 65536.0) + idx * 0x2666) * scale +
                    g->hook_position.z;
            }
            length = NuVecDist(&attachment, &g->hook_position, &direction);
            if (length < g->rope_length) {
                scale = 1.0f / length;
                direction.x *= scale;
                direction.y *= scale;
                direction.z *= scale;
                slack = g->rope_length - length;
                length = slack / 6.0;
            } else {
                slack = 0.0f;
                length = 0.0f;
            }
            for (point = 0; point < 6; point++) {
                scale = point * length + length;
                g->target_rope_points[point].x = direction.x * scale + attachment.x;
                g->target_rope_points[point].y = direction.y * scale + attachment.y;
                g->target_rope_points[point].z = direction.z * scale + attachment.z;
                if (occupant && slack > 0.0f) {
                    f32 amp = slack * 0.10000000149011612;
                    scale = amp * ((point + 1) / 6.0);
                    g->target_rope_points[point].x +=
                        NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + idx * 0x2000) * scale;
                    g->target_rope_points[point].z +=
                        NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 1.217f) / 1.2170000076293945 * 65536.0) + idx * 0x2666) * scale;
                }
            }
        }
        for (point = 0; point < 6; point++) {
            SeekVec(&g->rope_points[point].pos, &g->rope_points[point].pos, &g->target_rope_points[point], g_unk009333c8[point]);
        }
    }
    GRAPPLE *dg = DynamicGrapple;
    for (i32 k = 0; k < 4; k++, dg++) {
        if (dg->f58 > 0.0f) {
            dg->f58 = dg->f58 - FRAMETIME;
        }
        GameObject_s *o = (GameObject_s *)dg->attached_object;
        if (!o) {
            continue;
        }
        dg->b4 = 1;
        if (Player[0]) {
            i32 id = Player[0]->b9db;
            if ((id == g_unk00933c5c || id == g_unk00933c60 || id == g_unk00933c64) && (GRAPPLE *)Player[0]->techno == dg) {
                dg->b4 = 0;
            }
        }
        if (Player[1]) {
            i32 id = Player[1]->b9db;
            if ((id == g_unk00933c5c || id == g_unk00933c60 || id == g_unk00933c64) && (GRAPPLE *)Player[1]->techno == dg) {
                dg->b4 = 0;
            }
        }
        if (dg->b1d) {
            continue;
        }
        u32 fl = o->flags1fc;
        if ((fl & 1) && (fl & 0x1000) && o->b257 == 0) {
            GameObject_s *pl = o->p1158;
            if (pl && g_unk00933c3c != -1 && pl->b9db == g_unk00933c3c) {
                dg->position = o->lower_position;
                dg->y_rotation = o->u246 + 0x8000;
                Grapple_Reset(dg);
                dg->has_terrain_platform = 1;
                continue;
            }
        } else {
            dg->attached_object = 0;
        }
        dg->visible = 0;
    }
}

struct Pair_lb1x005aabd0 {
    i32 a, b;
};

struct Unklb1x_5aa_370Vtx {
    nuvec_s pos;
    f32 nx, ny, nz;
    u32 color;
    f32 u, v;
};

#define UNK5AA370_GRAPPLE(object) (*(GRAPPLE **)((object) + 0x9bc))

// A 16-byte aligned nuvec_s with operators.

void Grapple_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
        grapple->active = active != 0;
        if (grapple->active) {
            grapple->f58 = 1.0f;
        }
    }
}

void Grapple_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((GRAPPLE *)gizmo->object)->visible = visible != 0;
    }
}

i32 Grapples_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_grapples;
    }
    return 0;
}

void Grapples_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->grapple_count; i++) {
        if (NuStrLen(world->grapples[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->grapples[i]);
        }
    }
}

char *Grapple_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GRAPPLE *)gizmo->object)->name : NULL;
}

i32 Grapple_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
    if (!grapple->visible || !grapple->active) {
        return 0;
    }
    switch (output) {
        default:
            return 1;
        case 1:
            if (FindGameObjectByOwner(grapple, 0, 0)) {
                return 1;
            }
            break;
        case 2:
            if (FindGameObjectByOwner(grapple, 0, 0)) {
                return 1;
            }
            break;
    }
    return 0;
}

char *Grapple_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 1:
            return "Occupied";
        case 2:
            return "Occupied By 2";
    }
    return "Active";
}

i32 Grapple_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

void *Grapples_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GRAPPLEPROGRESS));
}

void Grapples_ClearProgress(void *world, void *progress_ptr) {
    GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

void Grapples_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Grapples_ClearProgress(NULL, progress);
    if (world != NULL && world->grapples != NULL) {
        GRAPPLE *grapple = world->grapples;
        for (i32 i = 0; i < world->grapple_count; i++, grapple++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!grapple->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!grapple->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

extern f32 FRAMETIME;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 speed);
extern GameObject_s *Player[8];

i32 grapple_gizmotype_id = -1;

struct Unklb1x_5aa_e80Plr {
    u8 pad0[0x80];
    u8 pos80[0x17c];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    u8 b257;
};

ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id) {
    static char *name = "Grapple";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GRAPPLEPROGRESS);
    addtype.fns.get_max_gizmos_fn = Grapples_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Grapples_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Grapples_Update;
    addtype.fns.draw_fn = Grapples_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Grapple_GetGizmoName;
    addtype.fns.get_output_fn = Grapple_GetOutput;
    addtype.fns.get_output_name_fn = Grapple_GetOutputName;
    addtype.fns.get_num_outputs_fn = Grapple_GetNumOutputs;
    addtype.fns.activate_fn = Grapple_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = Grapple_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Grapples_AllocateProgressData;
    addtype.fns.clear_progress_fn = Grapples_ClearProgress;
    addtype.fns.store_progress_fn = Grapples_StoreProgress;
    addtype.fns.reset_fn = Grapples_Reset;
    addtype.fns.reserve_buffer_space_fn = Grapples_ReserveBufferSpace;
    addtype.fns.load_fn = Grapples_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    grapple_gizmotype_id = type_id;
    return &addtype;
}

struct GrappleAngleObj {
    u8 pad[0x20];
    u16 angle; // 0x20
};

GRAPPLE *DynamicGrapple_Attach(void *object, u8 value) {
    for (i32 i = 0; i < 4; i++) {
        if (DynamicGrapple[i].attached_object == object) {
            return &DynamicGrapple[i];
        }
    }
    for (i32 i = 0; i < 4; i++) {
        if (DynamicGrapple[i].attached_object == NULL) {
            DynamicGrapple[i].visible = 1;
            DynamicGrapple[i].b4 = 1;
            DynamicGrapple[i].attached_object = object;
            DynamicGrapple[i].b1d = value;
            return &DynamicGrapple[i];
        }
    }
    return NULL;
}

GRAPPLE *DynamicGrapple_Detach(void *object) {
    for (i32 i = 0; i < 4; i++) {
        if (DynamicGrapple[i].attached_object == object) {
            DynamicGrapple[i].visible = 0;
            DynamicGrapple[i].attached_object = NULL;
            return &DynamicGrapple[i];
        }
    }
    return NULL;
}

struct Unk5aba20Inner {
    u8 pad0[0x1e];
    u8 flags1e;
    u8 pad1f[0x28 - 0x1f];
    f32 f28;
    u8 pad2c[0x40 - 0x2c];
    f32 f40;
    u8 pad44[0x50 - 0x44];
    f32 f50;
};

struct Unk5aba20 {
    u8 pad0[0x17c];
    f32 f17c;
    u8 pad180[0x188 - 0x180];
    f32 f188;
    u8 pad18c[0x194 - 0x18c];
    f32 f194;
    u8 pad198[0x1a0 - 0x198];
    f32 f1a0;
    u8 pad1a4[0x9a8 - 0x1a4];
    Unk5aba20Inner *p9bc;
    f32 Calc();
};

// from lb1 gameapi/techno_unk.cpp
f32 Unk5aba20::Calc() {
    f32 t = f188 - f17c + p9bc->f28 + 0.10000000149011612;
    f32 r;
    if (p9bc->f28 != 2000000.0) {
        r = p9bc->f40 - t;
        if (r < 0.0f) {
            r = 0.0f;
        }
    } else {
        r = 6.0 - t;
    }
    if (p9bc->flags1e & 4) {
        f32 v = p9bc->f50 - (0.10000000149011612 + (f194 - f1a0) * 0.5);
        if (v < r) {
            r = v;
        }
    }
    return r;
}

struct Unklb1x_5ab_a20Inner {
    u8 pad0[0x1e];
    u8 flags1e;
    u8 pad1f[0x28 - 0x1f];
    f32 f28;
    u8 pad2c[0x40 - 0x2c];
    f32 f40;
    u8 pad44[0x50 - 0x44];
    f32 f50;
};

struct Unklb1x_5ab_a20 {
    u8 pad0[0x17c];
    f32 f17c;
    u8 pad180[0x188 - 0x180];
    f32 f188;
    u8 pad18c[0x194 - 0x18c];
    f32 f194;
    u8 pad198[0x1a0 - 0x198];
    f32 f1a0;
    u8 pad1a4[0x9bc - 0x1a4];
    Unklb1x_5ab_a20Inner *p9bc;
    f32 Calc();
};

struct GrappleSelView {
    u8 pad0[0x9a8 - 0x0];
    struct GrappleSelA *a;
    u8 pad9ac[0x1114 - 0x9ac];
    struct GrappleSelB *b;
};

struct GrappleSelA {
    char pad0[0x1e];
    u8 flags;
    char pad1;
    u16 target;
};

struct GrappleSelB {
    char pad0[0x26];
    u16 base;
};

struct Unklb1x_5ab_b10Inner {
    u8 pad0[0x28];
    f32 f28;
};

struct Unklb1x_5ab_b10 {
    u8 pad0[0x5a];
    u16 s5a;
    u8 pad5c[0x68 - 0x5c];
    f32 f68;
    u8 pad6c[0x70 - 0x6c];
    f32 f70;
    u8 pad74[0x9bc - 0x74];
    GrappleAngleObj *p9bc;
    u8 pad9c0[0x9ca - 0x9c0];
    u16 s9ca;
    u8 pad9cc[0x112c - 0x9cc];
    Unklb1x_5ab_b10Inner *p112c;
};

struct Unklb1x_5ab_bd0Inner2 {
    u8 padb0[0xb0];
    f32 fb0; // 0xb0
    u8 padb4[0xb8 - 0xb4];
    f32 fb8; // 0xb8
};

struct Unklb1x_5ab_bd0Inner1 {
    u8 pad0[0x24];
    Unklb1x_5ab_bd0Inner2 *p24;
};

struct Unklb1x_5ab_bd0Target {
    u8 pad0[0x14];
    f32 f14;
    u8 pad18[0x1c - 0x18];
    u8 c1c;
    u8 pad1d;
    u8 c1e;
    u8 pad1f[0x4c - 0x1f];
    f32 f4c;
};

struct Unklb1x_5ab_bd0Pad {
    u8 pad0[0x28];
    f32 f28;
};

struct Unklb1x_5ab_bd0Obj {
    u8 pad0[0x54];
    Unklb1x_5ab_bd0Inner1 *p54; // 0x54
    u8 pad58[0x5c - 0x58];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    f32 f68;
    f32 f6c;
    f32 f70;
    u8 pad74[0x80 - 0x74];
    nuvec_s pos80; // 0x80
    f32 f8c;
    u8 pad90[0x94 - 0x90];
    f32 f94;
    u8 pad98[0x1a0 - 0x98];
    f32 f1a0;
    u8 pad1a4[0x9bc - 0x1a4];
    Unklb1x_5ab_bd0Target *p9bc; // 0x9bc
    u8 pad9c0[0x9d9 - 0x9c0];
    u8 c9d9;
    u8 pad9da[0x112c - 0x9da];
    Unklb1x_5ab_bd0Pad *p112c; // 0x112c
    u8 pad1130[0x1310 - 0x1130];
    u32 f1310;
    u8 pad1314[0x133c - 0x1314];
    f32 f133c;
};
struct GameObject_s;

struct Unklb1x_5ab_df0Obj {
    char pad0[0x50];
    void *model;
    char pad54[0x1fc - 0x54];
    u32 flags;
    char pad200[0x9d0 - 0x200];
    u16 anim;
};

struct TechnoView_lb1x005ade50 {
    char pad0[0x9d9];
    u8 a;
    char pad1[0x15c2 - 0x9da];
    u8 b;
};

struct TechnoView_lb1x005adb00 {
    char pad0[0x998];
    f32 f998;
    char pad1[0x9d9 - 0x99c];
    u8 a;
    char pad2[0x9db - 0x9da];
    signed char id;
};

struct TechnoView_lb1x005ac110 {
    char pad0[0x9bc];

    struct {
        char pad[0x20];
        u16 target;
    } *p9bc;

    char pad1[0x9cc - 0x9c0];
    u16 f9cc;
    char pad2[0x9e4 - 0x9ce];
    u32 flags;
};

struct TechnoView_lb1x005abf70 {
    char pad0[0x5a];
    u16 f5a;
    char pad1[0x9bc - 0x5c];

    struct {
        char pad[0x1e];

        union {
            u8 flags1e;

            struct {
                u16 : 2;
                u16 b16 : 1;
            };
        };

        u16 target;
        char pad2[0x4c - 0x22];
        f32 f4c;
    } *p9bc;

    char pad2[0x9e4 - 0x9c0];
    u32 flags;
    char pad3[0x112c - 0x9e8];

    struct {
        char pad[0x28];
        f32 f28;
    } *p112c;

    char pad4[0x15be - 0x1130];
    u8 f15be;
};

struct GrappleMoveTarget {
    char pad0[0x10];
    nuvec_s position; // 0x10
    u8 unk1c;
    char pad1d;
    u16 active : 1; // 0x1e
    u16 flag2 : 1;
    u16 swings : 1; // the player hangs from it and swings
    u16 paired : 1; // two players hang from it
    u16 angle;      // 0x20
    u16 pitch;      // 0x22
    char pad24[0x28 - 0x24];
    f32 ground; // 0x28, 2000000.0 when there is none
    char pad2c[0x30 - 0x2c];
    nuvec_s look_at; // 0x30
    char pad3c[0x40 - 0x3c];
    f32 top; // 0x40
    char pad44[0x4c - 0x44];
    f32 unk4c;
    char pad50[0x54 - 0x50];
    i32 unk54;
    f32 cooldown; // 0x58
};

struct GrappleMovePad {
    char pad0[8];
    u32 pressed; // 0x08
    char padc[0x26 - 0xc];
    u16 stick_angle; // 0x26
    f32 stick;       // 0x28
};

struct GrappleMoveInfo {
    char pad0[0xb0];
    f32 run_speed; // 0xb0
};

struct GrappleMoveCharacter {
    char pad0[0x24];
    GrappleMoveInfo *info; // 0x24
};

struct GrappleMoveModel {
    char pad0[0xc];
    void **animations; // 0x0c
};

struct GrappleMoveObj {
    u8 pad0[0x8 - 0x0];
    char packet_start[4]; // 0x08, the animation packet
    u8 padc[0x50 - 0xc];
    GrappleMoveModel *model;         // 0x50
    GrappleMoveCharacter *character; // 0x54
    u16 angle58;                     // 0x58
    u16 angle5a;                     // 0x5a
    u8 pad5c[0x68 - 0x5c];
    f32 velocity_x; // 0x68
    u8 pad6c[0x70 - 0x6c];
    f32 velocity_z; // 0x70
    u8 pad74[0x80 - 0x74];
    nuvec_s position80; // 0x80
    u8 pad8c[0x17c - 0x8c];
    f32 unk17c;
    u8 pad180[0x188 - 0x180];
    f32 unk188;
    u8 pad18c[0x190 - 0x18c];
    nuvec_s position190; // 0x190
    u8 pad19c[0x1dc - 0x19c];
    f32 unk1dc;
    u8 pad1e0[0x1fc - 0x1e0];
    u8 flags1fc; // 0x1fc: a player
    u8 pad1fd[0x246 - 0x1fd];
    u16 angle246;
    u8 pad248[0x24d - 0x248];
    u8 in_air24d;
    u8 pad24e[0x94c - 0x24e];
    nuvec_s rope_end; // 0x94c
    u8 pad958[0x96c - 0x958];
    f32 grunt_timer; // 0x96c
    u8 pad970[0x978 - 0x970];
    f32 turn_delay;  // 0x978
    f32 rope_length; // 0x97c
    f32 throw_timer; // 0x980
    u8 pad984[0x98c - 0x984];
    f32 timer998;
    u8 pad990[0x9a8 - 0x990];
    GrappleMoveTarget *target; // 0x9a8
    i32 unk9ac;
    i32 unk9b0;
    u16 unk9b4;
    u16 facing;      // 0x9b6
    u16 swing_phase; // 0x9b8
    u8 pad9ba[0x9bc - 0x9ba];
    i16 animation; // 0x9bc
    u8 pad9be[0x9c5 - 0x9be];
    u8 state;   // 0x9c5
    u8 swing;   // 0x9c6, up to 60
    i8 context; // 0x9c7
    u8 pad9c8[0x9d0 - 0x9c8];

    union {
        u32 flags9e4;

        struct {
            u32 pad_bits : 23;
            u32 swing_forward : 1;
        };
    };

    u8 pad9d4[0x1114 - 0x9d4];
    GrappleMovePad *pad; // 0x1114
    u8 pad1118[0x1258 - 0x1118];
    f32 unk1258;
    u8 pad125c[0x128c - 0x125c];
    u32 flags1310;
    u8 pad1290[0x1398 - 0x1290];
    GrappleMoveTarget *ai_target; // 0x1398
    u8 ai_action;                 // 0x139c
    u8 pad139d[0x152c - 0x139d];
    i16 character_id; // 0x152c
    u8 pad152e[0x153a - 0x152e];

    union {
        u8 unk15be;

        struct {
            u8 unk15be_bit0 : 1;
            u8 unk15be_bit1 : 1;
        };
    };

    u8 pad153b[0x153c - 0x153b];
};

struct GrappleCameraView {
    char pad0[0x11c];
    nuvec_s position; // 0x11c
};

#define GRAPPLE_PACKET(obj) ((ANIMPACKET_s *)((char *)(obj) + 8))
#define GRAPPLE_CAMERA ((GrappleCameraView *)GameCam)

struct Unklb1x005ade70Inner {
    char pad0[0x30];
    f32 x;
    f32 y;
    f32 z;
};

struct Unklb1x005ade70 {
    char pad0[0x988];
    f32 yoff;
    char pad1[0x9bc - 0x98c];
    Unklb1x005ade70Inner *inner;
};

// from lb1 gameapi/utilities_unk.cpp
extern "C" i32 RotDiff(u16 current, u16 target);

// from lb1 gameapi/techno_unk.cpp
static u16 Grapple_QuantizeAngle(GrappleAngleObj *obj, u16 angle) {
    if (abs(RotDiff(angle, (u16)(obj->angle + 0x4000))) <= 0x4000) {
        return obj->angle + 0x4000;
    }
    return obj->angle - 0x4000;
}

struct Unk5abb10Inner {
    u8 pad0[0x28];
    f32 f28;
};

struct Unk5abb10 {
    u8 gap0[0x5a - 0x0];
    u16 s5a;
    u8 gap5c[0x68 - 0x5c];
    f32 f68;
    u8 gap6c[0x70 - 0x6c];
    f32 f70;
    u8 gap74[0x9a8 - 0x74];
    GrappleAngleObj *p9a8;
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 s9b6;
    u8 pad9b8[0x1114 - 0x9b8];
    Unk5abb10Inner *p1114;
};

// from lb1 gameapi/techno_unk.cpp
static void Unk_0059dde0(Unk5abb10 *obj) {
    if (obj->p1114->f28 > 0.0f || (obj->f68 == 0.0f && obj->f70 == 0.0f)) {
        obj->s9b6 = obj->s5a;
    } else {
        obj->s9b6 = NuAtan2D(obj->f68, obj->f70);
    }
    if (g_unk009333b4 == 1) {
        obj->s9b6 = Grapple_QuantizeAngle(obj->p9a8, obj->s9b6);
    }
}

void FUN_005b5f40(char *object, i32 a, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32, i32);
void Hint_SetComplete(i32 id);
struct GAMEPAD_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
extern i32 g_unk00936958;

// from lb1 gameapi/techno_unk.cpp
static void FUN_0059dea0(GameObject_s *object) {
    GRAPPLE *grapple;
    FUN_005b5f40((char *)object, 0, -1);
    object->flags1310 |= 0x4000;
    GameAudio_PlaySfx(0x54, &object->v80, 0, 0);
    if (object->b1fc & 0x80) {
        Hint_SetComplete(g_unk00936958);
    }
    grapple = (GRAPPLE *)object->techno;
    if (grapple->has_terrain_platform == 0 && object->b9d9 == 1) {
        f32 d = grapple->position.y + 0.10000000149011612 - object->lower_position.y;
        if (d > 0.0f) {
            f32 s = NuFsqrt(object->p54->p24->air_gravity * -2.0 * d);
            if (s > object->velocity.y) {
                object->velocity.y = s;
            }
        }
    } else if (grapple->disabled && (object->b1fc & 0x80) && grapple->f4c > 0.0f) {
        nuvec_s v;
        v.x = (object->position.x - object->v8c.x) / FRAMETIME;
        v.z = (object->position.z - object->v8c.z) / FRAMETIME;
        f32 m2 = v.x * v.x + v.z * v.z;
        Unk_GameObject54 *character = object->p54;
        if (m2 > character->p24->run_speed * character->p24->run_speed) {
            f32 scale = character->p24->run_speed / NuFsqrt(m2);
            v.x *= scale;
            v.z *= scale;
        }
        if (object->p112c->input_magnitude > 0.0f) {
            u16 angle = GamePad_InputAngle(object, (GAMEPAD_s *)object->p112c);
            f32 s = NuSinApprox(angle) * object->p112c->input_magnitude;
            v.x = (s + v.x) * 0.5;
            s = NuCosApprox(angle) * object->p112c->input_magnitude;
            v.z = (s + v.z) * 0.5;
        }
        object->velocity.x = v.x;
        object->velocity.z = v.z;
        object->seek_scale133c = 1.0f - ((GRAPPLE *)object->techno)->f4c;
    }
}

// from lb1 gameapi/techno_unk.cpp
static u16 Grapple_SelectAngle(GrappleSelView *obj, u16 angle) {
    u32 base = obj->b->base;
    GrappleSelA *a = obj->a;
    if (a->flags & 8) {
        if (RotDiff(angle, a->target) < 0) {
            base += 0xc000;
        } else {
            base += 0x4000;
        }
    }
    return (u16)base;
}

struct TechnoView_0059e100 {
    u8 gap0[0x5a - 0x0];
    u16 f5a;
    u8 pad5c[0x9a8 - 0x5c];

    struct {
        char pad[0x1e];

        union {
            u8 flags1e;

            struct {
                u16 : 2;
                u16 b16 : 1;
            };
        };

        u16 target;
        char pad2[0x4c - 0x22];
        f32 f4c;
    } *p9a8;

    u8 pad9ac[0x9cc - 0x9ac];
    u32 flags;
    u8 pad9d0[0x1114 - 0x9d0];

    struct {
        char pad[0x28];
        f32 f28;
    } *p1114;

    u8 pad1118[0x151a - 0x1118];
    u8 f151a;
    u8 pad151b[0x151c - 0x151b];
};

extern i32 g_95fc34;

struct TechnoView_0059e280 {
    u8 gap0[0x9a8 - 0x0];

    struct {
        char pad[0x20];
        u16 target;
    } *p9a8;

    u8 pad9ac[0x9b8 - 0x9ac];
    u16 f9b8;
    u8 pad9ba[0x9cc - 0x9ba];
    u32 flags;
};

// from lb1 gameapi/techno_unk.cpp
static void FUN_0059e280(TechnoView_0059e280 *t, u16 angle, i32 flag) {
    if (flag) {
        t->flags |= 0x1000000;
        t->f9b8 = 0xa000;
    } else {
        t->flags &= 0xfeffffff;
        t->f9b8 = 0xe000;
    }
    if (abs(RotDiff(angle, t->p9a8->target)) >= 0x4000) {
        t->flags |= 0x20000000;
    } else {
        t->flags &= 0xdfffffff;
    }
}

// from lb1 gameapi/techno_unk.cpp
static void FUN_0059e100(TechnoView_0059e100 *t, u16 target, u16 angle, i32 *o1, i32 *o2, i32 *o3, i32 *o4) {
    i32 r1 = 0;
    i32 r2 = 0;
    i32 a = 0;
    i32 b = 0;
    i32 d = RotDiff(0, target);
    u8 f = t->f151a;
    if (f & 1) {
        r1 = 1;
    } else if (f & 2) {
        r2 = 1;
    } else {
        i32 ad = abs(d);
        if (ad <= 0x2000) {
            r1 = 1;
        } else if (ad >= 0x6000) {
            r2 = 1;
        } else {
            if (!(t->p9a8->b16 && t->p9a8->f4c == 0.0f)) {
                if (d > 0) {
                    b = 1;
                    if (t->p1114->f28 > 0.0f) {
                        t->f5a = t->p9a8->target - 0x4000;
                        t->flags &= 0xffbfffff;
                        if (RotDiff(angle, t->f5a) < 0) {
                            t->f5a += 0x8000;
                            t->flags |= 0x400000;
                        }
                        t->flags |= 0x40;
                    }
                } else {
                    a = 1;
                    if (t->p1114->f28 > 0.0f) {
                        t->f5a = t->p9a8->target + 0x4000;
                        t->flags |= 0x400000;
                        if (RotDiff(angle, t->f5a) > 0) {
                            t->f5a += 0x8000;
                            t->flags &= 0xffbfffff;
                        }
                        t->flags |= 0x40;
                    }
                }
            }
        }
    }
    if (t->p9a8->flags1e & 8) {
        r2 = 0;
        r1 = 0;
    }
    *o1 = r1;
    *o2 = r2;
    *o3 = a;
    *o4 = b;
}

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
void PlayGruntSfx(GameObject_s *object);
extern "C" void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern "C" void SetWeaponIn(GameObject_s *object);
extern "C" void SetHeadTarget(GameObject_s *obj, nuvec_s *target, i32 a, f32 b, f32 c, f32 d);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern "C" i32 ObjLandReady(GameObject_s *obj);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 NuAnimEndFrame(void *animation_data);
i32 AnimBlendingFromTo(CHARACTERMODEL_s *model, ANIMPACKET_s *packet, i32 from, i32 to);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern "C" i32 LEGOCONTEXT_GLIDE;
extern u32 g_unk00933128;
extern u32 g_unk00933130;
extern i16 g_unk009349e4;
extern i16 g_unk009349ec;
extern i16 g_unk00934a4c;
extern i16 g_unk00934a50;
extern i16 g_unk00934a54;
extern i16 g_unk00934a58;
extern i16 g_unk00934a5c;
extern i16 g_unk00934a60;
extern void (*g_unk00aab27c)(GameObject_s *object);

// from lb1 gameapi/techno_unk.cpp
void Grapple_MoveObject(GameObject_s *obj) {
    i32 difference;
    i32 left;
    i32 right;
    i32 down;
    i32 up;
    i32 busy;
    f32 target;
    f32 limit;
    f32 speed;
    u16 camera_angle;
    u16 angle;
    f32 stick;
    GameObject_s *both[2];
    nuvec_s offset;

    obj->flags1310 &= ~0x200;
    if (g_unk00933c5c == -1 || g_unk00933c60 == -1 || g_unk00933c64 == -1) {
        return;
    }
    if (obj->b9db == g_unk00933c5c || obj->b9db == g_unk00933c60 || obj->b9db == g_unk00933c64) {
        if (obj->b1fc & 0x80) {
            GameObjectSetCanUse(obj, 0, 1, 0x32, 0.0f);
        } else {
            i32 wants_target = 0;
            if (obj->use_action == 1 && (obj->can_use_object == 0 || obj->can_use_object == ((GRAPPLE *)obj->techno))) {
                wants_target = 1;
            }
            if (!wants_target) {
                ((GRAPPLE *)obj->techno)->f58 = 0.0f;
                obj->b9db = -1;
                return;
            }
        }
        if (obj->flags9e4 & 0x4000000) {
            obj->v964.z = obj->v964.z - FRAMETIME;
            if (obj->v964.z <= 0.0f && obj->p112c->input_magnitude == 0.0f) {
                obj->flags9e4 &= ~0x4000000;
            }
        }
        camera_angle = NuAtan2D(((GRAPPLE *)obj->techno)->position.x - GRAPPLE_CAMERA->position.x,
                                ((GRAPPLE *)obj->techno)->position.z - GRAPPLE_CAMERA->position.z);
        NuVecRotateX(&offset, &GrapplePointOffset, ((GRAPPLE *)obj->techno)->x_rotation);
        offset.z += obj->radius;
        NuVecRotateY(&offset, &offset, ((GRAPPLE *)obj->techno)->y_rotation);
        NuVecAdd(&obj->external_force, &((GRAPPLE *)obj->techno)->position, &offset);
        if (obj->b9d9 == 1) {
            if (obj->p112c->buttons_pressed & g_unk00933128) {
                FUN_0059dea0(obj);
                return;
            }
            if (((GRAPPLE *)obj->techno)->disabled) {
                return;
            }
            if ((obj->p112c->input_magnitude != 0.0f && obj->p112c->input_angle > 0x6000 && obj->p112c->input_angle < 0xa000) ||
                (obj->p112c->buttons_pressed & g_unk00933130)) {
                obj->b9d9 = 0;
                obj->s9d0 = g_unk00934a4c;
                obj->saved_roll = 0x2000;
                obj->f998 = 0.0f;
                obj->b9da = 0;
                obj->flags9e4 &= ~0x240;
                obj->f988 = 0.1f;
                ResetAnimPacket(GRAPPLE_PACKET(obj), -1);
                obj->attach_offset.z = 0.3f;
            }
            return;
        }
        if (obj->b9d9 == 2) {
            obj->f998 -= FRAMETIME;
            obj->yaw58 = obj->u246 = obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation + 0x8000;
            if (obj->f998 <= 0.0f) {
                i32 animation;
                if (g_unk00934a58 != -1 && ((void **)obj->p50->p0c)[g_unk00934a58] != 0) {
                    animation = g_unk00934a58;
                } else if (g_unk009349ec != -1 && ((void **)obj->p50->p0c)[g_unk009349ec] != 0) {
                    animation = g_unk009349ec;
                } else {
                    animation = -1;
                }
                if (animation != -1) {
                    obj->s9d0 = animation;
                    obj->b9d9 = 1;
                    obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation + 0x8000;
                    obj->attach_offset.z = 0.0f;
                    ResetAnimPacket(GRAPPLE_PACKET(obj), -1);
                }
            }
            return;
        }
        if (obj->attach_offset.z > 0.0f) {
            obj->attach_offset.z -= FRAMETIME;
        }
        obj->f98c += FRAMETIME;
        if (obj->p112c->buttons_pressed & g_unk00933128) {
            if (((GRAPPLE *)obj->techno)->disabled) {
                ((GRAPPLE *)obj->techno)->f58 = 1.0f;
            }
            FUN_0059dea0(obj);
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (((GRAPPLE *)obj->techno)->disabled && (obj->p112c->buttons_pressed & g_unk00933130)) {
            obj->flags1310 |= 0x400000;
            obj->b9db = -1;
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (((GRAPPLE *)obj->techno)->active && ((GRAPPLE *)obj->techno)->visible &&
                   (((GRAPPLE *)obj->techno)->has_terrain_platform == 0 ||
                    (((GRAPPLE *)obj->techno)->attached_object != 0 && ((GRAPPLE *)obj->techno)->ground_position.y != 2000000.0))) {
            busy = 0;
            down = 0;
            up = 0;
            right = 0;
            left = 0;
            if (obj->p112c->input_magnitude == 0.0f && !((GRAPPLE *)obj->techno)->disabled) {
                if (obj->p112c->buttons_pressed & g_unk00933130) {
                    if (obj->flags9e4 & 0x200) {
                        obj->flags9e4 &= ~0x200;
                    } else {
                        obj->flags9e4 |= 0x200;
                        obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation + 0x8000;
                    }
                }
            } else {
                obj->flags9e4 &= ~0x200;
            }
            if (obj->f1270 >= 0.25f && obj->batarang != 0 && g_unk00aab27c != 0 && obj->b9db == g_unk00933c5c) {
                g_unk00aab27c(obj);
            }
            stick = obj->p112c->input_magnitude;
            if (obj->p112c->input_magnitude > 0.0f) {
                angle = Grapple_SelectAngle((GrappleSelView *)obj, camera_angle);
            } else {
                FindTwoGameObjects((char **)both, (i32)((GRAPPLE *)obj->techno), 0, 0);
                GameObject_s *other = 0;
                if (both[1] != 0) {
                    if (obj == both[0]) {
                        other = both[1];
                    } else if (obj == both[1]) {
                        other = both[0];
                    }
                }
                if (other != 0) {
                    stick = other->p112c->input_magnitude;
                    if (stick > 0.0f) {
                        angle = Grapple_SelectAngle((GrappleSelView *)other, camera_angle);
                    }
                }
            }
            if ((stick > 0.0f || obj->ai_frame_event != 0) && obj->b9db != g_unk00933c60) {
                FUN_0059e100((TechnoView_0059e100 *)obj, angle, camera_angle, &up, &down, &left, &right);
                if (up) {
                    if ((g_unk009333bc == 0 || !((GRAPPLE *)obj->techno)->disabled) && obj->attach_offset.z <= 0.0f) {
                        obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation + 0x8000;
                    }
                } else if (down) {
                    if ((g_unk009333bc == 0 || !((GRAPPLE *)obj->techno)->disabled) && obj->attach_offset.z <= 0.0f) {
                        obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation;
                    }
                }
                if (!left && !right) {
                    busy = 1;
                }
                if ((up || down) && (obj->b1fc & 0x80) && obj->p112c->input_magnitude == 0.0f) {
                    down = 0;
                    up = 0;
                }
            } else {
                busy = 1;
            }
            if (AnimBlendingFromTo((CHARACTERMODEL_s *)obj->p50, GRAPPLE_PACKET(obj), g_unk00934a58, g_unk00934a4c) ||
                AnimBlendingFromTo((CHARACTERMODEL_s *)obj->p50, GRAPPLE_PACKET(obj), g_unk009349ec, g_unk00934a4c)) {
                obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation + 0x8000;
            }
            obj->s9d0 = g_unk00934a4c;
            i32 lower = 0;
            i32 raise = 0;
            if (((GRAPPLE *)obj->techno)->disabled) {
                FindTwoGameObjects((char **)both, (i32)((GRAPPLE *)obj->techno), 0, 0);
                if (both[0] != 0 && both[1] != 0 &&
                    (((GRAPPLE *)obj->techno)->reversed ||
                     both[0]->collision_max.y - both[0]->collision_min.y + both[0]->f988 > both[1]->f988)) {
                    if (((GRAPPLE *)obj->techno)->reversed) {
                        limit = ((Unk5aba20 *)obj)->Calc();
                        target = 0.0f;
                        if (obj == both[0]) {
                            target = limit - (0.05000000074505806 + (both[1]->collision_max.y - both[1]->collision_min.y) +
                                              (both[0]->collision_max.y - both[0]->collision_min.y));
                        } else if (obj == both[1]) {
                            target = limit - (both[1]->collision_max.y - both[1]->collision_min.y);
                        }
                        if (target != 0.0f) {
                            if (obj->f988 < target - 0.05000000074505806) {
                                lower = 1;
                            } else if (obj->f988 > target + 0.05000000074505806) {
                                raise = 1;
                            }
                        }
                    } else if (obj == both[0]) {
                        raise = 1;
                    } else if (obj == both[1]) {
                        lower = 1;
                    }
                } else if (((GRAPPLE *)obj->techno)->reversed) {
                    target = ((Unk5aba20 *)obj)->Calc() - (obj->collision_max.y - obj->collision_min.y);
                    if (obj->f988 < target - 0.05000000074505806) {
                        lower = 1;
                    } else if (obj->f988 > target + 0.05000000074505806) {
                        raise = 1;
                    }
                }
            } else {
                both[1] = 0;
                both[0] = 0;
            }
            if (!(obj->flags9e4 & 0x200) && (obj->b9da > 0x5a || !up || lower) && !raise) {
                if (obj->b9da <= 0x5a || lower) {
                    if (obj->p112c->input_magnitude == 0.0f && !down && !lower) {
                        if (!((GRAPPLE *)obj->techno)->disabled && obj->f988 < 0.10000000149011612) {
                            obj->f988 += FRAMETIME * 0.75;
                            if (obj->f988 > 0.10000000149011612) {
                                obj->f988 = 0.1f;
                            }
                        }
                    } else if (down || lower) {
                        if (g_unk00934a54 != -1 && ((void **)obj->p50->p0c)[g_unk00934a54] != 0) {
                            obj->s9d0 = g_unk00934a54;
                            speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->p50, obj->s9d0);
                            if (speed <= 0.0f) {
                                speed = 0.75f;
                            } else if (speed < 0.5f) {
                                speed = 0.5f;
                            }
                        } else {
                            speed = 0.75f;
                        }
                        limit = ((Unk5aba20 *)obj)->Calc();
                        if (obj->f988 < limit) {
                            if (obj->b1fc & 0x80) {
                                GameAudio_PlaySfx(0x80, &obj->v80, 0, 0);
                            }
                            obj->f988 += FRAMETIME * speed;
                            if (obj->f988 > limit) {
                                obj->flags1310 |= 0x200;
                                obj->f988 = limit;
                            }
                            obj->f998 = 0.0f;
                            if (((GRAPPLE *)obj->techno)->disabled) {
                                if (g_unk009333bc != 0) {
                                    ((Unk5abb10 *)obj)->s5a += (u16)(g_unk009333bc * FRAMETIME);
                                }
                                busy = 1;
                            }
                        } else {
                            obj->flags1310 |= 0x200;
                            obj->s9d0 = g_unk00934a4c;
                            obj->f998 += FRAMETIME;
                            if (obj->f998 >= 0.5f && (obj->b1fc & 0x80)) {
                                obj->f998 = 0.0f;
                                obj->b9db = -1;
                                obj->flags1310 |= 0x400000;
                            }
                        }
                    }
                }
            } else {
                if (obj->f988 > 0.0f) {
                    if (g_unk00934a50 != -1 && ((void **)obj->p50->p0c)[g_unk00934a50] != 0) {
                        obj->s9d0 = g_unk00934a50;
                        speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->p50, obj->s9d0);
                        if (speed <= 0.0f) {
                            speed = g_unk009333b0;
                        } else if (speed < 0.5f) {
                            speed = 0.5f;
                        }
                    } else {
                        speed = g_unk009333b0;
                    }
                    obj->f988 -= FRAMETIME * speed;
                    if (obj->f988 < 0.0f) {
                        obj->f988 = 0.0f;
                    }
                    if (((GRAPPLE *)obj->techno)->disabled) {
                        if (g_unk009333bc != 0) {
                            ((Unk5abb10 *)obj)->s5a += (u16)(g_unk009333bc * FRAMETIME);
                        }
                        busy = 1;
                    }
                    if ((obj->b1fc & 0x80) && !(obj->flags9e4 & 0x4000000) && obj->v964.z <= 0.0f && g_unk00934a50 != -1) {
                        if (AnimPlaying(GRAPPLE_PACKET(obj), g_unk00934a50, 0, 0) != 0) {
                            PlayGruntSfx(obj);
                            obj->v964.z = 1.0f;
                            obj->flags9e4 |= 0x4000000;
                        }
                    }
                }
                if (obj->f988 <= 0.0f && ((GRAPPLE *)obj->techno)->has_terrain_platform == 0 && !((GRAPPLE *)obj->techno)->disabled) {
                    f32 above = obj->external_force.y - obj->collision_max.y;
                    if (above > 0.0f && above < 0.125f) {
                        if (g_unk009349e4 != -1 && ((void **)obj->p50->p0c)[g_unk009349e4] != 0) {
                            obj->s9d0 = g_unk009349e4;
                            obj->b9d9 = 2;
                            obj->f998 = AnimDuration(obj->type15b0, g_unk009349e4, 0.0f, 0.0f, 1);
                        } else {
                            i32 animation;
                            if (g_unk00934a58 != -1 && ((void **)obj->p50->p0c)[g_unk00934a58] != 0) {
                                animation = g_unk00934a58;
                            } else if (g_unk009349ec != -1 && ((void **)obj->p50->p0c)[g_unk009349ec] != 0) {
                                animation = g_unk009349ec;
                            } else {
                                animation = -1;
                            }
                            if (animation != -1) {
                                obj->s9d0 = animation;
                                obj->b9d9 = 1;
                                obj->facing_angle = ((GRAPPLE *)obj->techno)->y_rotation + 0x8000;
                                obj->attach_offset.z = 0.0f;
                                ResetAnimPacket(GRAPPLE_PACKET(obj), -1);
                                obj->yaw58 = obj->u246 = obj->facing_angle;
                            }
                        }
                    } else {
                        obj->f998 = 0.0f;
                    }
                } else {
                    obj->f998 = 0.0f;
                }
            }
            if (g_unk009333b4 == 0) {
                u16 old_facing = obj->start_angle;
                u16 wanted = obj->facing_angle;
                if (wanted >= 0x8000) {
                    wanted += 0x8000;
                }
                obj->start_angle = TurnRot(obj->start_angle * 2, wanted * 2, 0x2000, &difference) >> 1;
                if ((difference > 0 && obj->start_angle < old_facing) || (difference < 0 && obj->start_angle > old_facing)) {
                    obj->saved_roll += 0x8000;
                }
            }
            obj->saved_pitch = 0;
            u16 old_phase = obj->saved_roll;
            f32 length;
            if (FindTwoGameObjects((char **)both, (i32)((GRAPPLE *)obj->techno), 0, 0) && both[1] != 0 && obj == both[0]) {
                length = both[1]->f988;
            } else {
                length = obj->f988;
            }
            length += 1.0f;
            // end_right is the swing direction here.
            if (obj->end_right) {
                obj->saved_roll = (u16)(obj->saved_roll + FRAMETIME * 65536.0 * (1.0f / length));
            } else {
                obj->saved_roll = (u16)(obj->saved_roll - FRAMETIME * 65536.0 * (1.0f / length));
            }
            if (stick > 0.0f && obj->b9da == 0 && (g_unk009333b4 == 0 || (g_unk009333b4 == 1 && (left || right)))) {
                Unk_0059dde0((Unk5abb10 *)obj);
                GameAudio_PlaySfx(0x53, &obj->v80, 0, 0);
                obj->flags9e4 &= ~0x40;
                obj->b9da = 10;
                obj->saved_roll = 0x2000;
                FUN_0059e280((TechnoView_0059e280 *)obj, camera_angle, left);
            } else if ((obj->end_right && ((old_phase < 0x8000 && obj->saved_roll >= 0x8000) || obj->saved_roll < old_phase)) ||
                       (!obj->end_right && ((old_phase > 0x8000 && obj->saved_roll <= 0x8000) || obj->saved_roll > old_phase))) {
                if (stick == 0.0f) {
                    difference = -10;
                } else {
                    u16 heading;
                    if (obj->b9da != 0 && (obj->velocity.x != 0.0f || obj->velocity.z != 0.0f)) {
                        heading = NuAtan2D(obj->velocity.x, obj->velocity.z);
                    } else {
                        heading = obj->facing_angle;
                    }
                    if (g_unk009333b4 == 1) {
                        heading = Grapple_QuantizeAngle((GrappleAngleObj *)((GRAPPLE *)obj->techno), heading);
                    }
                    if (g_unk009333b4 == 0) {
                        difference = abs(RotDiff(heading, angle)) < 0x4000 ? 10 : -20;
                    } else if (g_unk009333b4 == 1) {
                        if (!left && !right) {
                            difference = -20;
                        } else {
                            difference = 10;
                        }
                    }
                }
                if (g_unk009333b4 != 2) {
                    if (difference > 0) {
                        obj->b9da += difference;
                        if (obj->b9da > 0x3c) {
                            obj->b9da = 0x3c;
                        }
                    } else if (difference < 0) {
                        u8 swing = obj->b9da;
                        if (swing + difference < 0) {
                            obj->b9da = 0;
                        } else {
                            obj->b9da = difference + swing;
                        }
                    }
                    if (obj->b9da > 0) {
                        GameAudio_PlaySfx(0x53, &obj->v80, 0, 0);
                    }
                }
            }
            if (((GRAPPLE *)obj->techno)->disabled && ((GRAPPLE *)obj->techno)->f4c >= 0.25f && obj->b9da > 0 &&
                obj->f988 > 0.4000000059604645 && !busy && obj->p112c->input_magnitude > 0.0f && g_unk00934a5c != -1 &&
                ((void **)obj->p50->p0c)[g_unk00934a5c] != 0) {
                obj->s9d0 = g_unk00934a5c;
                f32 *frame = AnimPlaying(GRAPPLE_PACKET(obj), obj->s9d0, 1, 1);
                if (frame != 0) {
                    u16 phase = obj->saved_roll + 0x8000;
                    if ((obj->flags9e4 & 0x40) && (obj->flags9e4 & 0x400000)) {
                        phase += 0x8000;
                    }
                    if (obj->flags9e4 & 0x20000000) {
                        phase += 0x8000;
                    }
                    if (obj->end_right) {
                        phase += g_unk009333e0 * 0x10000 / 360;
                    } else {
                        phase += -g_unk009333e0 * 0x10000 / 360;
                    }
                    f32 fraction = phase * 1.52587890625e-05;
                    if (!obj->end_right) {
                        fraction = 1.0f - fraction;
                    }
                    f32 range = NuAnimEndFrame((void *)((void **)obj->p50->p0c)[obj->s9d0]) - 1.0f;
                    *frame = range * fraction + 1.0f;
                }
            }
        } else {
            ((GRAPPLE *)obj->techno)->f58 = 0.0f;
            obj->b9db = -1;
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        }
        if (obj->flags9e4 & 0x800000) {
            if (AnimPlaying(GRAPPLE_PACKET(obj), obj->s9d0, 0, 0) != 0) {
                obj->flags9e4 &= ~0x800000;
            }
        }
        return;
    }
    if (g_unk009333b8 == 0) {
        return;
    }
    if (!(obj->b1fc & 0x80) && obj->use_action != 1) {
        return;
    }
    if (ObjLandReady(obj) || (obj->flags1310 & 0x400000) || (g_unk00933c1c != -1 && obj->b9db == g_unk00933c1c) ||
        (LEGOCONTEXT_GLIDE != -1 && obj->b9db == LEGOCONTEXT_GLIDE && g_unk00934a60 != -1 && obj->s9d0 == g_unk00934a60 &&
         ((GRAPPLE *)obj->techno) == 0)) {
        GRAPPLE *found = (GRAPPLE *)FUN_0059c150(WORLD, &obj->v80, obj, 0);
        if (found != 0) {
            if (!(obj->b1fc & 0x80) && obj->can_use_object != 0 && obj->can_use_object != found) {
                found = 0;
            }
        }
        if (found != 0) {
            if (obj->flags1310 & 0x400000) {
                return;
            }
            if ((found->disabled && found->f58 <= 0.0f && (obj->p112c->input_magnitude > 0.0f || obj->b24d == 0)) ||
                (!found->disabled && ((obj->p112c->buttons_pressed & g_unk00933130) || (obj->i9ac == 4 && obj->p9b0_9b0 != 0)))) {
                if (obj->b9db != g_unk00933c60) {
                    obj->b9db = g_unk00933c5c;
                }
                obj->techno = (TECHNO_s *)found;
                obj->s9d0 = g_unk00934a4c;
                obj->f998 = 0.0f;
                obj->f98c = 0.0f;
                obj->f998 = 0.0f;
                obj->f988 = NuFabs(found->shadow_probe_position.y - obj->upper_position.y);
                obj->flags9e4 |= 0x800000;
                obj->b9d9 = 0;
                if (found->disabled) {
                    obj->flags9e4 &= ~0x200;
                    SetWeaponIn(obj);
                } else {
                    obj->flags9e4 |= 0x200;
                    obj->facing_angle = found->y_rotation + 0x8000;
                }
                GameCam_Blend(0, 0.5f, 0.0f, 1);
                Unk_0059dde0((Unk5abb10 *)obj);
                camera_angle = NuAtan2D(((GRAPPLE *)obj->techno)->position.x - GRAPPLE_CAMERA->position.x,
                                        ((GRAPPLE *)obj->techno)->position.z - GRAPPLE_CAMERA->position.z);
                limit = ((Unk5aba20 *)obj)->Calc();
                obj->f988 += FRAMETIME * 0.75;
                if (obj->f988 > limit) {
                    obj->f988 = limit;
                }
                obj->flags9e4 &= ~0x40;
                obj->saved_roll = 0x2000;
                obj->b9da = 0;
                if (obj->p112c->input_magnitude > 0.0f && (obj->b1fc & 0x80)) {
                    right = 0;
                    left = 0;
                    angle = Grapple_SelectAngle((GrappleSelView *)obj, camera_angle);
                    FUN_0059e100((TechnoView_0059e100 *)obj, angle, camera_angle, &up, &down, &left, &right);
                    if (!left && !right) {
                        obj->b9da = 0;
                    } else {
                        obj->b9da = (u8)(obj->p112c->input_magnitude / obj->p54->p24->run_speed * 30.0);
                    }
                    if (obj->b9da > 0) {
                        GameAudio_PlaySfx(0x53, &obj->v80, 0, 0);
                        if (obj->b9da > 0x3c) {
                            obj->b9da = 0x3c;
                        }
                        FUN_0059e280((TechnoView_0059e280 *)obj, camera_angle, left);
                    }
                }
                GameAudio_PlaySfx(0x52, &obj->upper_position, 0, 0);
                PlayGruntSfx(obj);
                obj->v964.z = 1.0f;
                obj->flags9e4 |= 0x4000000;
                obj->attach_offset.z = 0.0f;
                obj->b131c = 0;
            } else {
                SetHeadTarget(obj, &found->hook_position, 5, 2.0f, 1.0f, 2.0f);
            }
        } else {
            obj->flags1310 &= ~0x400000;
        }
    }
}

// from lb1 gameapi/techno_unk.cpp
i32 FUN_0059fa50(GameObject_s *object) {
    if (g_unk00933c5c != -1 && g_unk00933c60 != -1 && g_unk00933c64 != -1) {
        i32 id = object->b9db;
        if (id == g_unk00933c5c || id == g_unk00933c60 || id == g_unk00933c64) {
            u8 a = object->b9d9;
            if (a == 1 || (a == 0 && object->f998 >= 0.5f)) {
                return 1;
            }
        }
    }
    return 0;
}

struct Pair_005aabd0 {
    i32 a, b;
};

// from lb1 gameapi/techno_unk.cpp
void FUN_0059fac0(char *self, nuvec_s *out) {
    char *tgt = *(char **)(self + 0x9a8);
    Pair_005aabd0 p;
    FindTwoGameObjects((char **)&p, (i32)tgt, 0, 0);
    if (p.b != 0 && self == (char *)p.b) {
        NuVecSub(out, (nuvec_s *)(p.a + 0x190), (nuvec_s *)(tgt + 0x30));
        NuVecNorm(out, out);
        NuVecScale(out, out, *(f32 *)(self + 0x97c));
        NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x9a8) + 0x3c));
    } else {
        out->x = 0.0f;
        out->y = -*(f32 *)(self + 0x97c);
        out->z = 0.0f;
        f32 s = NuSinApprox(*(u16 *)(self + 0x9b8));
        i32 n = ((i32)(*(u8 *)(self + 0x9c4) << 16)) / 360;
        NuVecRotateX(out, out, (i32)(s * n * *(f32 *)(*(char **)(self + 0x9a8) + 0x4c)));
        NuVecRotateY(out, out, *(u16 *)(self + 0x9b6));
        NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x9a8) + 0x3c));
    }
}

extern i16 g_unk00961974;

// from lb1 gameapi/techno_unk.cpp
i32 FUN_0059fbd0(char *self) {
    GameObject_s *object = (GameObject_s *)self;
    nuvec_s v;
    GRAPPLE *grapple;
    if (object->b9d9 == 1) {
        object->v13a4.x = (object->external_force.x - object->upper_position.x) * 20.0;
        object->v13a4.y = (object->external_force.y - object->upper_position.y) * 20.0;
        object->v13a4.z = (object->external_force.z - object->upper_position.z) * 20.0;
        return 1;
    }
    if (object->b9d9 == 2) {
        object->v13a4.x = (object->external_force.x - object->upper_position.x) * 20.0;
        object->v13a4.y = (object->external_force.y - object->upper_position.y) * 20.0;
        object->v13a4.z = (object->external_force.z - object->upper_position.z) * 20.0;
        return 1;
    }
    FUN_0059fac0(self, &v);
    object->v13a4.x = (v.x - object->upper_position.x) * 5.0;
    object->v13a4.y = (v.y - object->upper_position.y) * 5.0;
    object->v13a4.z = (v.z - object->upper_position.z) * 5.0;
    grapple = (GRAPPLE *)object->techno;
    if (grapple != 0 && grapple->disabled && object->b9da == 0) {
        f32 amp = (f32)(object->f988 * (f64)0.075f);
        f64 sa = NuSinApprox(object->saved_roll) * amp;
        object->v13a4.x = (f32)(sa + ((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.10000000149011612 + object->v13a4.x);
        f32 c = NuCosApprox(object->saved_roll);
        object->v13a4.z = (f32)(((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.10000000149011612 + c * amp + object->v13a4.z);
    }
    return 1;
}

void FUN_005adb60(char *self, nuvec_s *out);

struct TechnoView_0059fd60 {
    u8 pad0[0x9c3 - 0x0];
    u8 a;
    u8 pad9c4[0x151e - 0x9c4];
    u8 b;
};

// from lb1 gameapi/techno_unk.cpp
void Techno_SetUnk15c2(TechnoView_0059fd60 *t) {
    if (t->a != 1) {
        t->b = 2;
    }
}
