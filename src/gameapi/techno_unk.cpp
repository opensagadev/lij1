// gameapi/techno_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include <stdio.h>
#include <stdlib.h>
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

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct nuhspecial_s;

struct TechnoWorldView {
    char pad0[0x2b0c];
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
    u8 pad0[0x68];
    f32 f68; // 0x68
    u8 pad6c[0x74 - 0x6c];
    f32 f74;                       // 0x74
    TechnoType_lb1x005a7e40 *type; // 0x78
    u8 pad7c[0x83 - 0x7c];
    u8 target_mode; // 0x83
    u8 flags84;     // 0x84
    u8 pad85[0x88 - 0x85];
    u16 angle88; // 0x88
    u8 pad8a;
    u8 flags8b; // 0x8b
    u8 pad8c[0xb8 - 0x8c];
    void *controlled_object; // 0xb8
    f32 fbc;                 // 0xbc
    f32 fc0;                 // 0xc0
    u8 padc4[0xcc - 0xc4];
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

// GLOBAL: LEGOINDY 0x00a92ef0
extern GRAPPLEMTL_s *GrappleMtls[4];

numtl_s *NuMtlCreate(i32 count);

void NuMtlUpdate(numtl_s *mtl);

void NuMtlDestroy(GRAPPLEMTL_s *mtl);

i32 NuTexRead(char *name, variptr_u *buffer, variptr_u buffer_end);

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
extern i32 HIGHGAMEOBJECT;
extern char *g_unklb1x00ab364c;

// Not paired with a LIJ1 address: the functions here need it.
char *FindGameObjectByOwner(i32 a, char *skip, i32 c) {
    if (g_unklb1x009604e0 == -1 || g_unklb1x009604e4 == -1 || g_unklb1x009604e8 == -1) {
        return 0;
    }
    char *obj = g_unklb1x00ab364c;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
        u32 fl = *(u32 *)(obj + 0x1fc);
        if ((fl & 1) && (fl & 0x1000) && skip != obj) {
            i8 id = *(i8 *)(obj + 0x9db);
            if (id != -1 && (id == g_unklb1x009604e0 || id == g_unklb1x009604e4 || id == g_unklb1x009604e8) && *(i32 *)(obj + 0x9bc) == a) {
                return obj;
            }
            if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unklb1x0096049c != -1 && id == g_unklb1x0096049c) {
                return obj;
            }
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0059be40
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

struct Unklb1x_5a9_b80Obj {
    u8 pad0[0x51f4];
    Unk5a9b80Ent *ents;
    i32 count;
};

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GRAPPLEROPEPOINT_s {
    nuvec_s pos; // 0x00
    u8 padc[0x24 - 0xc];
} GRAPPLEROPEPOINT;

typedef struct GRAPPLE_s {
    char name[0x10];         // 0x00
    nuvec_s position;        // 0x10
    u8 has_terrain_platform; // 0x1c
    u8 pad1d;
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

// GLOBAL: LEGOINDY 0x00a92878
extern GRAPPLE DynamicGrapple[4];
// GLOBAL: LEGOINDY 0x00a92eec
static GRAPPLEMTL_s *g_unk00a92eec;

struct numtl_s *NuMtlCreate3D(i32 count);

// FUNCTION: LEGOINDY 0x0059c800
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

// FUNCTION: LEGOINDY 0x0059c880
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

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 FindGameObjectByOwner(GRAPPLE *grapple, i32 a, i32 b);

void Grapples_Update(void *world, void *unused, f32 dt);

void Grapples_Draw(void *world, void *unused, f32 dt);

extern "C" i32 EdFileReadInt(void);

int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" u16 EdFileReadUnsignedShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" char EdFileReadChar(void);

extern "C" u8 EdFileReadUnsignedChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x0059b7d0
static void Grapple_ResetRopePoints(GRAPPLE *grapple) {
    f32 segment_length = grapple->rope_length / 6.0f;
    for (i32 i = 0; i < 6; i++) {
        grapple->target_rope_points[i].x = grapple->hook_position.x;
        grapple->target_rope_points[i].y = grapple->hook_position.y - (segment_length * (f32)i + segment_length);
        grapple->target_rope_points[i].z = grapple->hook_position.z;
    }
}

extern "C" void NewTerrPlatformsOff(void);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
// GLOBAL: LEGOINDY 0x009f24b4
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

// FUNCTION: LEGOINDY 0x0059b8d0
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

// Not paired with a LIJ1 address: the functions here need it.
static void Grapple_Reset(GRAPPLE *grapple, nuvec_s *offset) {
    Grapple_ResetShadow(grapple, offset, &grapple->position, grapple->has_terrain_platform);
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

extern nuvec_s GrapplePointOffset;
// GLOBAL: LEGOINDY 0x00a92878
extern GRAPPLE DynamicGrapple[4];

// FUNCTION: LEGOINDY 0x0059c2d0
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

// FUNCTION: LEGOINDY 0x0059c340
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

extern i32 g_unklb1x009631ec;
extern i32 g_unk009c4170;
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

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// Draws every dynamic grapple (register convention: world in edi, count in
// eax, first grapple in ecx).
// Not paired with a LIJ1 address: the functions here need it.
static void Grapples_DrawList(char *world, GRAPPLE *g, i32 count) {
    if (world != 0 && g != 0) {
        numtx_s m;
        for (i32 i = 0; i < count; i++) {
            if (g->visible) {
                if (g->no_special && g_unklb1x009631ec != -1 && *(u8 *)(*(char **)(world + 0x2b04) + g_unklb1x009631ec * 0x10 + 0xe) != 0) {
                    NuMtxSetRotationX(&m, g->x_rotation);
                    NuMtxRotateY(&m, g->y_rotation);
                    NuMtxTranslate(&m, &g->position);
                    NuSpecialDrawAt((nuhspecial_s *)(*(char **)(world + 0x2b04) + g_unklb1x009631ec * 0x10), &m);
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
                    if ((!g->disabled || g_unk009c4170 != 0) && (g->has_terrain_platform == 0 || g->b4)) {
                        FloorTarget_Draw((WORLDINFO_s *)world, &g->ground_position, g->ground_x_rotation, g->ground_z_rotation, 1.0f, 1.0f,
                                         -1, -1);
                    }
                }
            }
            g++;
        }
    }
}

void EnableShadowMapRendering(i32 enable);

void ResetShadowMapRendering();

// Not paired with a LIJ1 address: the functions here need it.
void Grapples_Draw(void *world, void *unused, f32 dt) {
    NuFmod(GameTimer.time_elapsed, 5.0f);
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    EnableShadowMapRendering(0);
    Grapples_DrawList((char *)world, *(GRAPPLE **)((char *)world + 0x51f4), *(i32 *)((char *)world + 0x51f8));
    Grapples_DrawList((char *)world, DynamicGrapple, 4);
    ResetShadowMapRendering();
}

// Not paired with a LIJ1 address: the functions here need it.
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
            Grapple_Reset(&world->grapples[index], &GrapplePointOffset);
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
        NuSPrintf(grapple->name, "dynamic%i", index + 1);
        grapple->visible = 0;
        grapple->y_rotation = 0;
        grapple->active = 1;
        grapple->attached_object = NULL;
        grapple->has_terrain_platform = 1;
    }
}

numtx_s *NuCameraGetViewportMtx(void);

// FUNCTION: LEGOINDY 0x0059c940
void MtxCalcCheapFaceY(f32 *m, f32 *pos) {
    f32 *vp = (f32 *)NuCameraGetViewportMtx();
    nuvec_s v;
    nuvec_s w;
    v.x = -vp[0];
    v.y = 0.0f;
    v.z = -vp[8];
    NuVecNorm((nuvec_s *)&v, (nuvec_s *)&v);
    m[0] = v.x;
    m[1] = v.y;
    m[2] = v.z;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    w.x = -vp[2];
    w.y = 0.0f;
    w.z = -vp[10];
    NuVecNorm((nuvec_s *)&w, (nuvec_s *)&w);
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
struct __declspec(align(16)) VuVec {
    f32 x, y, z;

    VuVec(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }

    VuVec(const nuvec_s &v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }

    VuVec operator+(const VuVec &v) const {
        return VuVec(x + v.x, y + v.y, z + v.z);
    }

    VuVec operator-(const VuVec &v) const {
        return VuVec(x - v.x, y - v.y, z - v.z);
    }

    VuVec operator*(f32 s) const {
        return VuVec(x * s, y * s, z * s);
    }

    f32 Length() const {
        return NuFsqrt(x * x + y * y + z * z);
    }

    nuvec_s &Vec() {
        return *(nuvec_s *)this;
    }
};

// FUNCTION: LEGOINDY 0x0059d030
void Grapple_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
        grapple->active = active != 0;
        if (grapple->active) {
            grapple->f58 = 1.0f;
        }
    }
}

// FUNCTION: LEGOINDY 0x0059d060
void Grapple_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((GRAPPLE *)gizmo->object)->visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x0059d080
i32 Grapples_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_grapples;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Grapples_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->grapple_count; i++) {
        if (NuStrLen(world->grapples[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->grapples[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x0059d110
char *Grapple_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GRAPPLE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x0059d120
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

// FUNCTION: LEGOINDY 0x0059d170
char *Grapple_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 1:
            return "Occupied";
        case 2:
            return "Occupied By 2";
    }
    return "Active";
}

// FUNCTION: LEGOINDY 0x0059d190
i32 Grapple_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

// FUNCTION: LEGOINDY 0x0059d1a0
void *Grapples_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GRAPPLEPROGRESS));
}

// FUNCTION: LEGOINDY 0x0059d1c0
void Grapples_ClearProgress(void *world, void *progress_ptr) {
    GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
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

// GLOBAL: LEGOINDY 0x009333c4
i32 grapple_gizmotype_id = -1;

struct Unklb1x_5aa_e80Plr {
    u8 pad0[0x80];
    u8 pos80[0x17c];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    u8 b257;
};

f32 NuFmod(f32 a, f32 b);

// FUNCTION: LEGOINDY 0x0059db00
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

// FUNCTION: LEGOINDY 0x0059dc20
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
            DynamicGrapple[i].pad1d = value;
            return &DynamicGrapple[i];
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0059dca0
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
    char pad0[0x9bc];
    struct GrappleSelA *a;
    char pad1[0x112c - 0x9c0];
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

extern i32 g_unklb1x009604e0;
extern i32 g_unklb1x009604e4;
extern i32 g_unklb1x009604e8;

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
    char pad0[8];
    char packet_start[4]; // 0x08, the animation packet
    char padc[0x50 - 0xc];
    GrappleMoveModel *model;         // 0x50
    GrappleMoveCharacter *character; // 0x54
    u16 angle58;                     // 0x58
    u16 angle5a;                     // 0x5a
    char pad5c[0x68 - 0x5c];
    f32 velocity_x; // 0x68
    char pad6c[4];
    f32 velocity_z; // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s position80; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 unk17c;
    char pad180[0x188 - 0x180];
    f32 unk188;
    char pad18c[0x190 - 0x18c];
    nuvec_s position190; // 0x190
    char pad19c[0x1dc - 0x19c];
    f32 unk1dc;
    char pad1e0[0x1fc - 0x1e0];
    u8 flags1fc; // 0x80: a player
    char pad1fd[0x246 - 0x1fd];
    u16 angle246;
    char pad248[0x24d - 0x248];
    u8 in_air24d;
    char pad24e[0x94c - 0x24e];
    nuvec_s rope_end; // 0x94c
    char pad958[0x96c - 0x958];
    f32 grunt_timer; // 0x96c
    char pad970[0x978 - 0x970];
    f32 turn_delay; // 0x978
    char pad97c[0x988 - 0x97c];
    f32 rope_length; // 0x988
    f32 throw_timer; // 0x98c
    char pad990[0x998 - 0x990];
    f32 timer998;
    char pad99c[0x9bc - 0x99c];
    GrappleMoveTarget *target; // 0x9bc
    i32 unk9c0;
    i32 unk9c4;
    u16 unk9c8;
    u16 facing;      // 0x9ca
    u16 swing_phase; // 0x9cc
    char pad9ce[2];
    i16 animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 state;   // 0x9d9
    u8 swing;   // 0x9da, up to 60
    i8 context; // 0x9db
    char pad9dc[0x9e4 - 0x9dc];

    union {
        u32 flags9e4;

        struct {
            u32 pad_bits : 23;
            u32 swing_forward : 1;
        };
    };

    char pad9e8[0x112c - 0x9e8];
    GrappleMovePad *pad; // 0x112c
    char pad1130[0x1270 - 0x1130];
    f32 unk1270;
    char plb1x_ad1_274[0x1310 - 0x1274];
    u32 flags1310;
    char pad1314[0x131c - 0x1314];
    u8 unk131c;
    char pad131d[0x141c - 0x131d];
    GrappleMoveTarget *ai_target; // 0x141c
    u8 ai_action;                 // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character_id; // 0x15b0
    char pad15b2[0x15be - 0x15b2];

    union {
        u8 unk15be;

        struct {
            u8 unk15be_bit0 : 1;
            u8 unk15be_bit1 : 1;
        };
    };
};

struct GrappleCameraView {
    char pad0[0x11c];
    nuvec_s position; // 0x11c
};

#define GRAPPLE_PACKET(obj) ((ANIMPACKET_s *)((char *)(obj) + 8))
#define GRAPPLE_CAMERA ((GrappleCameraView *)GameCam)

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern i32 g_unklb1x009604e0;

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
i32 RotDiff(u16 current, u16 target);

// from lb1 gameapi/techno_unk.cpp
// FUNCTION: LEGOINDY 0x0059ddb0
static u16 Grapple_QuantizeAngle(GrappleAngleObj *obj, u16 angle) {
    if (abs(RotDiff(angle, (u16)(obj->angle + 0x4000))) <= 0x4000) {
        return obj->angle + 0x4000;
    }
    return obj->angle - 0x4000;
}

void Unk_InlineUser_0059ddb0(GrappleAngleObj *obj, u16 angle, u16 *out) {
    out[0] = Grapple_QuantizeAngle(obj, angle);
}
