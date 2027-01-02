// gameapi/unk_004e78c0.cpp: ported from lb1.
// gameapi/unk_lb1x00629750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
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
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00919068[7] = {17.0f, 25.0f, 30.0f, 35.0f, 44.0f, 59.0f, 68.0f};
char *SecurityDoor_OutputName = "Opened";

typedef struct SECURITYDOOR_s {
    numtx_s parts[5];
    char name[0x10];       // 0x140
    nuvec_s position;      // 0x150
    struct DoorUser *user; // 0x15c
    i16 plats[5];          // 0x160, -1 = none
    i16 s16a;              // 0x16a
    u16 active : 1;        // 0x16c
    u16 visible : 1;       // 0x16c bit 1
    u16 open : 1;          // 0x16c bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1; // 0x16c bit 7, cleared every frame
    u16 b8 : 1; // 0x16c bit 8, cleared every frame
    u16 b9 : 1;
    u16 b10 : 1; // the guard has an opening animation
    u16 b11 : 1; // the guard has a refusing animation
    u16 b12 : 1; // the guard has an idle animation
    u16 state;   // 0x16e, 8 = fully open
    u16 target_y_rotation;
    u8 pad172[0x174 - 0x172];
    nuvec_s target_position;

    union {
        nuvec_s guard_head;

        struct {
            u8 pad180_182[0x2];
            u16 target_z_rotation;
            f32 frame;       // 0x184
            u8 mini_anim[4]; // 0x188, start of a MINIANIMPACKET_s
        };
    };

    u8 pad18c[0x1a0 - 0x18c];
    u8 anim_flags; // 0x1a0, bit 0: the animation has ended
    u8 pad1a1[0x1a6 - 0x1a1];
    i16 s1a6;           // 0x1a6
    i16 s1a8;           // 0x1a8
    i16 next_animation; // 0x1aa
    i16 guard_id;
    char type; // 0x1ae
    u8 pad1af[0x1b0 - 0x1af];
    f32 target_alpha;
    f32 target_frame;
    nuhspecial_s special; // 0x1b8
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

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" void PlatOnOff(i32 index, i32 enabled);

struct SECURITYDOORPART_s {
    i16 object;
    i16 i2;
};

typedef struct SECURITYDOORTYPE_s {
    char *name;
    u8 locked;                   // 0x04, opens for one character type only
    SECURITYDOORPART_s parts[5]; // 0x06: frame, hatch, hatch closed, two leaves
    u16 u1a;                     // 0x1a
    nuvec_s hatch_offset;        // 0x1c
    nuvec_s leaf_offset;         // 0x28, the second leaf's x is the negative
    nuvec_s guard_offset;        // 0x34
    char *item_name;             // 0x40, name of the player item that opens the door
    u32 flags;                   // 0x44
    char *sfx_name[2];           // 0x48, of sfx
    u16 use_animation;           // 0x50
    i16 target_object;           // 0x52
    nuvec_s target_offset;       // 0x54
    i16 item_id;                 // 0x60
    void *layer_callback;        // 0x64
    i32 i68[3];                  // 0x68
    u16 sfx[2];                  // 0x74, set from sfx_name
    f32 target_end_frame;        // 0x78
    i32 i7c;                     // 0x7c
} SECURITYDOORTYPE;

SECURITYDOORTYPE g_unk00919088[5] = {{"Enemy",
                                      1,
                                      {{82, -1}, {84, -1}, {83, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.1524f, 0.0f, 0.0457f},
                                      {0},
                                      {0.0f, -0.2f, 0.1f},
                                      "Grenade",
                                      0,
                                      {"access_Enemy_Door_Open", "access_Enemy_Door_Shut"},
                                      173,
                                      -1,
                                      {0},
                                      942},
                                     {"Thuggee",
                                      1,
                                      {{87, 11}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0},
                                      {0},
                                      {0},
                                      0,
                                      5,
                                      {"rumble_kali_worship", ""},
                                      441,
                                      -1,
                                      {0},
                                      941},
                                     {"Desert",
                                      1,
                                      {{88, -1}, {90, -1}, {89, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.1524f, 0.0f, 0.0457f},
                                      {0},
                                      {0.0f, -0.2f, 0.1f},
                                      0,
                                      0,
                                      {"access_Desert_Door_Open", "access_Desert_Door_Shut"},
                                      441,
                                      -1,
                                      {0},
                                      -1},
                                     {"PostBox",
                                      1,
                                      {{91, 3}, {-1, -1}, {92, -1}, {-1, -1}, {-1, -1}},
                                      0,
                                      {0.0f, 0.1143f, 0.0762f},
                                      {0},
                                      {0},
                                      0,
                                      2,
                                      {"access_Desert_Door_Open", "access_Desert_Door_Shut"},
                                      434,
                                      255,
                                      {0.0f, 0.265f, 0.28f},
                                      -1},
                                     {0}};
SECURITYDOORTYPE g_unk00919308[3] = {
    {"Default",
     0,
     {{-1, -1}, {-1, -1}, {78, -1}, {76, -1}, {77, -1}},
     0,
     {0.1143f, 0.4191f, -0.0229f},
     {0.2667f},
     {0},
     0,
     0,
     {NULL},
     0xffff,
     -1,
     {0},
     -1},
    {"NoDoor", 0, {{79, -1}, {81, -1}, {80, -1}, {-1, -1}, {-1, -1}}, 0, {0.15f, 0.0f, 0.05f}, {0}, {0}, 0, 0, {NULL}, 0xffff, -1, {0}, -1},
    {0}};

SECURITYDOORTYPE *SecurityDoorTypes = 0;

f32 Unk_InlineUser_004e6ed0(i32 angle) {
    return NuSinApprox(angle);
}

static i32 g_unk00919064 = -1;
extern "C" i32 StartupGameFlag0;

void SecurityDoors_InitTypes(void) {
    SecurityDoorTypes = StartupGameFlag0 ? g_unk00919088 : g_unk00919308;
    g_unk00919064 = -1;
    for (i32 i = 0; SecurityDoorTypes[i].name != NULL; i++) {
        if ((SecurityDoorTypes[i].flags & 2) != 0) {
            g_unk00919064 = i;
            return;
        }
    }
}

struct SecurityDoorAlias {
    char *name;
    char *type_name;
};

extern "C" i32 StartupGameFlag0;

i32 SecurityDoor_FindTypeIX(char *name) {
    if (StartupGameFlag0) {
        SecurityDoorAlias aliases[3] = {{"German", "Enemy"}, {"Arab", "Desert"}, {NULL, NULL}};
        for (i32 a = 0; aliases[a].name != NULL && aliases[a].type_name != NULL; a++) {
            if (NuStrICmp(aliases[a].name, name) == 0) {
                return SecurityDoor_FindTypeIX(aliases[a].type_name);
            }
        }
    }
    SECURITYDOORTYPE *type = SecurityDoorTypes;
    if (type != NULL) {
        for (i32 i = 0; type->name != NULL; type++, i++) {
            if (NuStrICmp(name, type->name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

char *FUN_004e7110(i32 index) {
    SECURITYDOORTYPE *type = SecurityDoorTypes;
    for (i32 i = 0; type->name != NULL; type++, i++) {
        if (i == index) {
            SecurityDoorAlias aliases[] = {{"German", "Enemy"}, {"Arab", "Desert"}, {NULL}};
            for (i32 a = 0; aliases[a].name != NULL; a++) {
                if (NuStrICmp(type->name, aliases[a].name) == 0) {
                    return aliases[a].type_name;
                }
            }
            return type->name;
        }
    }
    return NULL;
}

struct PosRotView {
    u8 pad0[0x150 - 0x0];
    f32 pos[3];
    u8 pad15c[0x16a - 0x15c];
    i16 rot;
    u8 pad16c[0x1b8 - 0x16c];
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

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

static void SecurityDoor_GetCurrentPosAndYRot(PosRotView *o, f32 *pos, i16 *rot) {
    *(nuvec_s *)pos = *(nuvec_s *)o->pos;
    *rot = o->rot;
    if (NuSpecialExistsFn((nuhspecial_s *)o->special)) {
        DrawMtxView *m = (DrawMtxView *)NuSpecialGetDrawMtx((nuhspecial_s *)o->special);
        *rot = (i16)NuAtan2D(m->f20, m->f28);
        *(nuvec_s *)pos = *(nuvec_s *)m->pos;
    }
}

extern "C" void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);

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
    char pad34[0x44 - 0x34];
    u32 flags;         // 0x44
    char *sfx_name[2]; // 0x48
    char pad50[0x52 - 0x50];
    i16 anim5; // 0x52
    char pad54[0x60 - 0x54];
    i16 hint; // 0x60
    char pad62[0x64 - 0x62];
    f32 f64;    // 0x64
    f32 f68;    // 0x68
    f32 f6c;    // 0x6c
    f32 f70;    // 0x70
    i16 sfx[2]; // 0x74
    f32 f78;    // 0x78
    f32 f7c;    // 0x7c
};

struct Unklb1x_629_950World {
    char pad0[0x2ad0];
    char *anims; // 0x2ad0, 0x10 bytes each
};

#define DT (((Unklb1x_629_950Type *)SecurityDoorTypes)[door->type])

static void FUN_004e7260(SECURITYDOOR *door, Unklb1x_629_950World *world, f32 frame_a, f32 frame_b) {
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

struct Unk629eb0List {
    char *data;
    i32 count;
};

struct Unk629eb0Obj {
    u8 pad0[0x51ac - 0x0];
    Unk629eb0List *list;
};

void SecurityDoor_CreatePlats(SECURITYDOOR *door);

// from lb1 gameapi/unk_00629750.cpp
void Unk_004e7910(Unk629eb0Obj *obj) {
    if (obj) {
        Unk629eb0List *l = obj->list;
        if (l) {
            for (i32 i = 0; i < l->count; i++) {
                SecurityDoor_CreatePlats((SECURITYDOOR *)(l->data + i * 0x1c4));
            }
        }
    }
}

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 GizmoFileReadName(char *name);

i32 SecurityDoors_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    char name[0x40];
    if (world != NULL && sys != NULL && sys->count == 0) {
        i32 version = EdFileReadInt();
        sys->count = EdFileReadInt();
        SECURITYDOOR *door = sys->doors;
        for (i32 i = 0; i < sys->count; i++, door++) {
            EdFileRead(door->name, 0x10);
            EdFileReadNuVec(&door->position);
            door->s16a = EdFileReadShort();
            door->type = 0;
            if (version >= 2 && GizmoFileReadName(name)) {
                door->type = SecurityDoor_FindTypeIX(name);
            }
            if (version <= 3 && NuStrICmp(SecurityDoorTypes[door->type].name, "Thuggee") == 0) {
                door->position.y -= 0.14f;
            }
            memset(&door->special, 0, sizeof(door->special));
            if (version >= 3 && GizmoFileReadName(name)) {
                NuSpecialFind(world->scn140, &door->special, name, 1);
            }
        }
        return 1;
    }
    return 0;
}

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

// from lb1 gameapi/unk_00629750.cpp
void SecurityDoor_CreatePlats(SECURITYDOOR *door) {
    i32 i = 0;
    char *obj = (char *)door;
    i16 *plat = door->plats;
    do {
        struct E {
            u16 v;
            u16 p;
        };

        struct T {
            char pad[8];
            E e[1];
            char pad2[0x80 - 12];
        };

        u16 t;
        T *types;
        *plat = -1;
        types = (T *)SecurityDoorTypes;
        t = types[door->type].e[i].v;
        if (t != 0xffff) {
            *plat = NewPlatPickupInst(obj, (i16)t);
        }
        i++;
        plat++;
        obj += 0x40;
    } while (i < 5);
}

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

void SecurityDoor_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL && gizmo->object != NULL) {
        SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
        door->visible = visible != 0;
        SecurityDoor_PlatsOnOff(door, door->visible);
    }
}

extern f32 g_unklb1x009ca98c;
extern "C" f32 ShadNorm[];
extern char *g_unk00a8f1ac;
extern char *g_unklb1x00acd774;

extern i16 g_unklb1x00961aec;
extern i16 g_unklb1x00961af0;
extern i16 g_unklb1x00961af4;

extern "C" void NewTerrPlatformsOff(void);

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 a);

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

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
    char pad0[0x1c8];
    i8 c1c8;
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
        FindAnglesZX((nuvec_s *)ShadNorm, (u16 *)(o + 0x180), (u16 *)(o + 0x182));
    }
    *(f32 *)(o + 0x1b4) = 1.0f;
    *(f32 *)(o + 0x1b0) = 0.0f;
    *(i16 *)(o + 0x16e) = 0;
    *(u16 *)(o + 0x16c) = (*(u16 *)(o + 0x16c) & 0xffb3) | 3;
    *(f32 *)(o + 0x184) = 1.0f;
    FUN_004e7260((SECURITYDOOR *)o, (Unklb1x_629_950World *)WORLD, 1.0f, 1.0f);
    pi = (i16 *)(o + 0x160);
    n = 5;
    do {
        PlatInstRotate(*pi, 1);
        pi++;
        n--;
    } while (n != 0);
    *(u16 *)(o + 0x16c) &= 0xe1ff;
    *(i16 *)(o + 0x1ac) = -1;
    for (i = 0; i < ((Sys4e7a30 *)g_unk00a8f1ac)->count; i++) {
        i16 s = ((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].id;
        if (((Sys4e7a30 *)g_unk00a8f1ac)->chars[s].data->c1c8 == *(i8 *)(o + 0x1ae)) {
            *(i16 *)(o + 0x1ac) = s;
            if (((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[0x141] != 0 &&
                (((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[0x142] != 0 ||
                 (*(u8 *)(*(i8 *)(o + 0x1ae) * 0x80 + 0x44 + (char *)SecurityDoorTypes) & 4))) {
                *(u16 *)(o + 0x16c) |= 0x400;
                if (((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[0x142] != 0) {
                    *(u16 *)(o + 0x16c) |= 0x800;
                }
                if (((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[1] != 0) {
                    *(u16 *)(o + 0x16c) |= 0x200;
                }
                if (((Sys4e7a30 *)g_unk00a8f1ac)->ents[i].tab[0xf] != 0) {
                    *(u16 *)(o + 0x16c) |= 0x1000;
                }
                break;
            }
        }
    }
    if ((*(u8 *)(*(i8 *)(o + 0x1ae) * 0x80 + 0x44 + (char *)SecurityDoorTypes) & 1) && (*(u16 *)(o + 0x16c) & 0x200)) {
        ResetMiniAnimPacket((MINIANIMPACKET_s *)(o + 0x188), 1);
    } else {
        ResetMiniAnimPacket((MINIANIMPACKET_s *)(o + 0x188), 0x141);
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

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

extern "C" f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

extern "C" i32 GetSfxId(const char *name);

#define ANIM_PTR(ix) (&((Unk62a250Anim *)world->anims)[ix])
#define DT (((Unklb1x_629_950Type *)SecurityDoorTypes)[door->type])

void SecurityDoors_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
    Unklb1x_629_950World *world = (Unklb1x_629_950World *)world_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
    f32 frame = 0.0f;
    if (world != NULL && sys != NULL) {
        for (Unklb1x_629_950Type *t = (Unklb1x_629_950Type *)SecurityDoorTypes; t != NULL && t->name != NULL; t++) {
            t->f70 = t->f6c = 1.0f;
            if (t->anim3 != -1 && ANIM_PTR(t->anim3)->exists) {
                t->f6c = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim3)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim3));
                if (a != NULL) {
                    t->f70 = a->tfactor;
                }
            }
            if (t->anim4 != -1 && ANIM_PTR(t->anim4)->exists) {
                frame = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim4)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim4));
                if (a != NULL) {
                    t->f70 = a->tfactor;
                }
            }
            if (frame > t->f6c) {
                t->f6c = frame;
            }
            t->f68 = t->f64 = 1.0f;
            if (t->anim1 != -1 && ANIM_PTR(t->anim1)->exists) {
                t->f64 = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim1)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim1));
                if (a != NULL) {
                    t->f68 = a->tfactor;
                }
            }
            if (t->anim2 != -1 && ANIM_PTR(t->anim2)->exists) {
                frame = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim2)));
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim2));
                if (a != NULL) {
                    t->f68 = a->tfactor;
                }
            }
            if (frame > t->f64) {
                t->f64 = frame;
            }
            t->sfx[0] = -1;
            if (t->sfx_name[0] != NULL) {
                t->sfx[0] = GetSfxId(t->sfx_name[0]);
            }
            if (t->sfx_name[1] != NULL) {
                t->sfx[1] = GetSfxId(t->sfx_name[1]);
            }
            t->f7c = 1.0f;
            if (t->anim5 != -1 && ANIM_PTR(t->anim5)->exists) {
                Unk4e7d40InstAnim *a = (Unk4e7d40InstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim5));
                if (a != NULL) {
                    t->f7c = a->tfactor;
                }
                t->f78 = NuSpecialGetAnimEndFrame((nuhspecial_s *)((SpecialEndView *)ANIM_PTR(t->anim5)));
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
                        *(f32 *)((char *)door + 0x184) = 1.0f;
                        door->state = 9;
                        *(i32 *)((char *)door + 0x15c) = 0;
                        FUN_004e7260(door, world, DT.f64, DT.f6c);
                    }
                }
                SecurityDoor_PlatsOnOff(door, door->visible);
            }
        }
    }
}

struct PLAYERITEMTYPE_s;
i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 FUN_005d5550(nuvec_s *a, nuvec_s *b, nuvec_s *out);
struct Unklb1x_5f3_520Res;
Unklb1x_5f3_520Res *FUN_005d6dd0(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f, i32 g, void *h, f32 i);

void FUN_004e8180(SECURITYDOOR_s *door) {
    if (door != NULL) {
        char **item = &SecurityDoorTypes[door->type].item_name;
        if (SecurityDoorTypes[door->type].item_name != NULL) {
            PLAYERITEMTYPE_s *type = PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(*item));
            if (type != NULL) {
                nuvec_s position;
                nuvec_s direction;
                numtx_s matrix;
                i16 rotation;
                SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &position.x, &rotation);
                NuMtxSetTranslation(&matrix, &position);
                NuMtxPreRotateY(&matrix, (u16)rotation);
                if (FUN_005d5550(&position, &door->target_position, &direction) == 0) {
                    NuVecRotateY(&direction, &v001, (u16)rotation);
                }
                FUN_005d6dd0(0, &matrix, &direction, type, NULL, 2, 0, NULL, *(f32 *)((char *)type + 0x40));
            }
        }
    }
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, struct GameObject_s *owner, i32 random_types, i32 panel);
extern u16 g_unk00910dee;

static void SecurityDoor_DropPickups(SECURITYDOOR *door) {
    nuvec_s direction;
    nuvec_s position;
    position.x = door->position.x;
    position.y = door->position.y + (f64)0.21f;
    position.z = door->position.z;
    NuVecRotateX(&direction, &v001, -0x2aaa);
    NuVecRotateY(&direction, &direction, (u16)door->s16a);
    AddPickups(g_unk00910dee, 0, 0, 0, &position, &direction, 0.0f, -1, 2.0f, 2000000.0f, NULL, 0, 0);
    door->b5 = 1;
}

void Unk_InlineUser_004e8290(SECURITYDOOR *door) {
    SecurityDoor_DropPickups(door);
}

void SecurityDoors_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (world != NULL && sys != NULL) {
        SECURITYDOOR *door = sys->doors;
        if (door != NULL) {
            for (i32 i = 0; i < sys->count; i++, door++) {
                door->b7 = 0;
                if (DT.flags & 1) {
                    door->s1a8 = door->s1a6;
                }
            }
        }
    }
}

struct Unk4e83e0Obj {
    char pad0[0x1fc];
    u32 flags1fc; // 0x1fc
    char pad200[0x257 - 0x200];
    u8 f257;
    char pad258[0x9c5 - 0x258];
    i8 context; // 0x9c5
};

struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct GameObject_s;
extern "C" f32 FRAMETIME;
extern "C" i32 editor_active;
extern i32 g_unklb1x0096059c;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

void UpdateMiniAnimPacket(CHARACTERMODEL_s *model, MINIANIMPACKET_s *mini_packet, f32 frame_step, f32 movement_speed, f32 blend_step);

void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);

extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

void PlayGruntSfx(GameObject_s *object);

extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);

void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

void SecurityDoors_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt);

struct Unk62acf0Entry {
    char pad0[0x150];
    nuvec_s pos150;
    nuvec_s pos15c_pad;
    char pad168[4];
    u16 flags16c;
    u16 state; // 0x16e
    char pad170[4];
    nuvec_s pos174;
    char pad180[0x1ae - 0x180];
    i8 f1ae;
    char pad1af[0x1c4 - 0x1af];
};

struct Unk4e8c10List {
    Unk62acf0Entry *entries;
    i32 count;
};

struct Unk4e8c10World {
    char pad0[0x124];
    i32 area_index; // 0x124
    char pad128[0x51ac - 0x128];
    Unk4e8c10List *list;
};
struct numtx_s;
struct nuhspecial_s;
struct APICHARACTERMODEL;
struct SecCharSys_lb1x0062b540;
extern "C" SecCharSys_lb1x0062b540 *apicharsys;

APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

extern "C" i32 Cheats_CheckFlags(i32 flags);

void SetZeroLights(void);

void SetLevelLights(void *set, f32 scale);

i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix, numtx_s *secondary, numtx_s *reflection, numtx_s *auxiliary,
                           char *object, u32 flags, void *character_data);

void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

struct Unk62adf0AnimPacket {
    u32 data[0x12];
};

struct Unk4e8d50Special {
    char pad0[0xe];
    u8 active; // 0x0e
    u8 padf;
};

struct Unk4e8d50World {
    char pad0[0x2ac4];
    void *rtl_set; // 0x2ac4
    char pad2ac8[0x2ad0 - 0x2ac8];
    Unk4e8d50Special *specials; // 0x2ad0
};

struct Unk62adf0Door {
    numtx_s mtx[5];
    char pad140[0x16c - 0x140];
    u16 flags; // 0x16c
    u16 state; // 0x16e
    u16 yrot;  // 0x170
    u16 pad172;
    nuvec_s target;  // 0x174
    u16 target_xrot; // 0x180
    u16 target_zrot; // 0x182
    u32 pad184;      // 0x184
    u32 mini[8];     // 0x188
    u8 pad1a8[0x1ac - 0x1a8];
    i16 character_id; // 0x1ac
    i8 type;          // 0x1ae
    u8 pad1af;
    f32 target_alpha; // 0x1b0
    f32 frame;        // 0x1b4
    char pad1b8[0x1c4 - 0x1b8];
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
    char pad40[0x44 - 0x40];
    u8 flags; // 0x44
    char pad45[0x52 - 0x45];
    i16 anim5;      // 0x52
    nuvec_s offset; // 0x54
    char pad60[0x78 - 0x60];
    f32 frame_max; // 0x78
    char pad7c[0x80 - 0x7c];
};

struct Unk62adf0CharInfo {
    char pad0[0x108];
    u32 draw_flags; // 0x108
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
        door->flags &= ~8;
        if (!(door->flags & 2)) {
            continue;
        }
        type = &((Unk4e8d50Type *)SecurityDoorTypes)[door->type];
        for (i16 k = 0; k < 5; k++) {
            if (type->anim[k].id != -1 && world->specials[type->anim[k].id].active) {
                mtx = door->mtx[k];
                if (NuSpecialDrawAt((nuhspecial_s *)&world->specials[type->anim[k].id], &mtx)) {
                    door->flags |= 8;
                }
            }
        }
        SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, (f32 *)&pos, (i16 *)&rot);
        if (door->character_id >= 0 && (door->state != 0 || (type->flags & 1)) && APICharacterLoaded(door->character_id) != NULL) {
            Unk62adf0AnimPacket packet;
            numtx_s locators[20];
            NuMtxSetTranslation(&mtx, &type->hold);
            NuMtxRotateY(&mtx, rot + 0x8000);
            NuMtxTranslate(&mtx, &pos);
            AnimPacket_MiniToFull((MINIANIMPACKET_s *)door->mini, (ANIMPACKET_s *)&packet);
            if (Cheats_CheckFlags(1)) {
                SetZeroLights();
            }
            if (GameDrawCharacterModel((char *)&UNK62ADF0_SYS->models[UNK62ADF0_SYS->model_ids[door->character_id]], &packet, &mtx, NULL,
                                       NULL, locators, NULL, UNK62ADF0_SYS->char_data[door->character_id].info->draw_flags,
                                       &UNK62ADF0_SYS->char_data[door->character_id])) {
                door->flags |= 8;
            }
            if (Cheats_CheckFlags(1)) {
                SetLevelLights(world->rtl_set, 1.0f);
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
            NuMtxPreRotateY(&mtx, door->yrot);
            NuSpecialDrawAt((nuhspecial_s *)&world->specials[type->anim5], &mtx);
        }
    }
}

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
        if (id1 != -1 && e->f1ae != id1) {
            continue;
        }
        if (id2 != -1 && e->f1ae == id2) {
            continue;
        }
        if (mode != 0) {
            if (!(e->flags16c & 2) || !(e->flags16c & 1) || (e->flags16c & 4) || e->state != 0) {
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

i32 SecurityDoors_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_securitydoors;
    }
    return 0;
}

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

char *SecurityDoor_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SECURITYDOOR *)gizmo->object)->name : NULL;
}

i32 SecurityDoor_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    return door->open;
}

char *SecurityDoor_GetOutputName(GIZMO *gizmo, i32 output) {
    return SecurityDoor_OutputName;
}

i32 SecurityDoor_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *SecurityDoors_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SECURITYDOORPROGRESS));
}

void SecurityDoors_ClearProgress(void *world, void *progress_ptr) {
    SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->visible[0] = 0xffffffff;
        progress->active[0] = 0xffffffff;
        progress->open[0] = 0;
    }
}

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

nuvec_s *SecurityDoor_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((SECURITYDOOR *)gizmo->object)->position;
}

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void SecurityDoors_AddLevelSfx(void *world, void *sys_ptr, i32 *ids, i32 *count, i32 capacity) {
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (sys != NULL) {
        for (Unklb1x_629_950Type *t = (Unklb1x_629_950Type *)SecurityDoorTypes; t != NULL && t->name != NULL; t++) {
            t->sfx[0] = -1;
            if (t->sfx_name[0] != NULL) {
                t->sfx[0] = GetSfxId(t->sfx_name[0]);
            }
            if (t->sfx_name[1] != NULL) {
                t->sfx[1] = GetSfxId(t->sfx_name[1]);
            }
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

extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 a, f32 b, i32 c);

struct DoorUserGameCharacter {
    u8 pad0[0xf0];
    u32 flags; // 0xf0
    u8 padf4[0x1c9 - 0xf4];
    char door_type; // 0x1c9, the doors that open for it
};

struct DoorUserCharacter {
    u8 pad0[0x24];
    DoorUserGameCharacter *game_character; // 0x24
};

struct DoorUserPad {
    struct nupad_s *pad; // 0x00
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

// The object of a player who uses a door, as far as it is used here.
struct DoorUser {
    u8 pad0[0x50];
    CHARACTERMODEL_s *model;      // 0x50
    DoorUserCharacter *character; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s center; // 0x80
    u8 pad8c[0x19c - 0x8c];
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x1dc - 0x1a8];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x24d - 0x200];
    u8 ground_flags; // 0x24d
    u8 pad24e[0x980 - 0x24e];
    f32 context_time; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x9a8 - 0x98c];

    union {
        SECURITYDOOR *door;           // 0x9a8
        struct GIZMOBLOWUP_s *blowup; // the carried bomb
    };

    u8 pad9ac[0x9b6 - 0x9ac];
    u16 start_angle; // 0x9b6
    u8 pad9b8[0x9ba - 0x9b8];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 context; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 context_state; // 0x9c8
    u8 pad9c9[0x9cc - 0x9c9];
    u32 context_flags; // 0x9cc
    u8 pad9d0[0x1114 - 0x9d0];
    DoorUserPad *pad; // 0x1114
    u8 pad1118[0x14d8 - 0x1118];
    DoorUserCharacter *hat; // 0x14d8
    u8 pad14dc[0x150c - 0x14dc];
    i16 character_id; // 0x150c
};

static void SecurityDoor_StartUse(DoorUser *user, SECURITYDOOR *door, i32 behind) {
    SECURITYDOORTYPE *type = &SecurityDoorTypes[door->type];
    user->context = 0x5c;
    user->door = door;
    if (type->use_animation != 0xffff) {
        user->context_animation = type->use_animation;
    } else {
        user->context_animation = 0xad;
    }
    user->context_time = 0.0f;
    user->context_flags &= ~0x40;
    user->context_state = 0;
    door->user = user;
    user->context_duration = AnimDuration(user->character_id, user->context_animation, 0.0f, 0.0f, 1);
    if (user->context_duration <= 0.0f) {
        user->context_duration = 1.0f;
    }
    user->context_flags &= ~0x200;
    user->door->b4 = 0;
    user->context_flags |= 0x20;
    if (behind != 0) {
        user->facing_angle = user->door->s16a + 0x8000;
        user->door->state = 1;
        user->door->b8 = (user->flags1fc & 0x80) != 0;
    } else {
        user->facing_angle = user->door->s16a;
    }
}

void Unk_InlineUser_004e9540(DoorUser *user, SECURITYDOOR *door, i32 behind) {
    SecurityDoor_StartUse(user, door, behind);
}

void SecurityDoor_Activate(GIZMO *gizmo, i32 active);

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

struct Unk4e96a0Obj {
    char pad0[0x19c];
    nuvec_s pos19c;
    char pad1a8[0x1dc - 0x1a8];
    f32 f1dc;
};

extern void *g_unk00ac939c;

void *SuperCarry_CarryingType(void *object, void *type);

static inline bool IsLess(f32 a, f32 b) {
    return a < b;
}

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

struct SteerTarget {
    char pad0[0x174];
    f32 x;
    char pad1[4];
    f32 z;
};

struct SteerObj {
    u8 pad0[0x5c - 0x0];
    f32 px;
    u8 pad60[0x64 - 0x60];
    f32 pz;
    u8 pad68[0x9a8 - 0x68];
    SteerTarget *target;
    u8 pad9ac[0x13a4 - 0x9ac];
    f32 outx;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 outz;
};

// from lb1 gameapi/unk_00629750.cpp
i32 SteerTowardsTarget(SteerObj *o) {
    SteerTarget *t = o->target;
    o->outx = (t->x - o->px) * 5.0;
    o->outz = (t->z - o->pz) * 5.0;
    return 0;
}

struct WorldInfoDoors_004e9d70 {
    u8 pad0[0x51ac];
    SECURITYDOORSYS *security_doors; // 0x51ac
};
extern "C" struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);

i32 SecurityDoors_UsesGuard(i16 *id) {
    WorldInfoDoors_004e9d70 *world = (WorldInfoDoors_004e9d70 *)WorldInfo_CurrentlyActive();
    if (world != NULL && world->security_doors != NULL) {
        SECURITYDOOR *door = world->security_doors->doors;
        for (i32 i = 0; i < world->security_doors->count; i++, door++) {
            if (door->b7 && *id == SecurityDoorTypes[door->type].item_id) {
                return 1;
            }
        }
    }
    return 0;
}

struct GameObject_s;

#define SEC_FLAGS(p) (((SecPlayer_lb1x0062b680 *)(p))->l54->ch->flags)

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

void NuMtxRotateYInline(f32 *m, i32 a);

void NuMtxRotateXInline(f32 *m, i32 a);

void NuMtxRotateXInline(f32 *m, i32 a);

void NuMtxRotateYInline(f32 *m, i32 a);

struct AREASAVE_004e9750 { // size 0x10
    u8 pad0[7];
    u8 flags; // 0x07
    u8 pad8[8];
};

struct GAMESAVE_004e9750 {
    u8 pad0[0x782c];
    AREASAVE_004e9750 areas[76]; // 0x782c
};

extern "C" GAMESAVE_004e9750 Game;
extern i16 id_ENEMYARMY;
extern i32 g_unk00933c7c;
extern i32 g_unk00acc660;
extern f32 DrawRedBrickTime;
extern "C" u32 GAMEPAD_SPECIAL;

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern "C" void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
extern "C" i32 ObjLandReady(void *object);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 c, GameObject_s *owner, i32 d);

// from lb1 gameapi/unk_00629720.cpp
void FUN_004e9750(Unk4e8c10World *world, DoorUser *user) {
    f32 *playing = NULL;

    if (user->context == 0x5c) {
        if ((*(void ***)((u8 *)user->model + 0xc))[user->context_animation] != NULL) {
            playing = AnimPlaying((ANIMPACKET_s *)((u8 *)user + 8), user->context_animation, 1, 0);
            if (playing == NULL) {
                return;
            }
        }
        i32 open = 0;
        f32 time = user->context_time + FRAMETIME;
        user->context_time = time;
        if (user->context_duration <= time) {
            user->context = 0xff;
            if ((user->context_flags & 0x40) == 0) {
                open = 1;
            }
        } else if (playing != NULL) {
            f32 frame = AnimListFrame(user->model, user->context_animation, 0);
            if (frame >= 1.0f && *playing >= frame) {
                open = 1;
            }
            if (user->door->type == 0) {
                for (i32 i = 0; i < 7; i++) {
                    if ((user->context_state & (1 << i)) == 0 && *playing >= g_unk00919068[i]) {
                        user->context_state |= 1 << i;
                        GameAudio_PlaySfx(0x8f, &user->center, 0, 0);
                    }
                }
            }
        }
        if (open != 0 && (user->context_flags & 0x20) != 0) {
            SECURITYDOORTYPE *type = &SecurityDoorTypes[user->door->type];
            user->context_flags |= 0x40;
            NewRumble(user->pad->pad, 0.4f, 0);
            if ((user->context_flags & 0x200) == 0 && type->locked != 0 && (user->character->game_character->flags & 0x2000000) == 0 &&
                user->character->game_character->door_type != user->door->type &&
                (user->hat == NULL || user->hat->game_character->door_type != user->door->type) &&
                (user->character_id != id_ENEMYARMY || NuStrICmp(type->name, "Enemy") != 0)) {
                user->door->state = 6;
                if ((type->flags & 1) != 0 && user->door->b11 != 0) {
                    user->door->next_animation = 0x142;
                } else {
                    ResetMiniAnimPacket((MINIANIMPACKET_s *)user->door->mini_anim, 0x142);
                }
            } else {
                user->door->state = 2;
                if ((type->flags & 1) != 0 && user->door->b10 != 0) {
                    user->door->next_animation = 0x141;
                } else {
                    ResetMiniAnimPacket((MINIANIMPACKET_s *)user->door->mini_anim, 0x141);
                }
                user->door->b6 = 1;
            }
            if (type->sfx[0] != 0xffff) {
                GameAudio_PlaySfxById((i16)type->sfx[0], &user->door->position, 0, 0);
            }
            NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
        }
    } else if ((user->flags1fc & 0x80) != 0 && user->ground_flags != 0) {
        i32 id1 = -1;
        i32 id2 = -1;
        GIZMOBLOWUP_s *blowup = NULL;
        SECURITYDOOR *door;
        f32 distance;
        f32 radius;
        if (ObjLandReady(user) != 0) {
            id2 = g_unk00919064;
        } else if (g_unk00919064 != -1 && SuperCarry_CarryingType(user, g_unk00ac939c) != NULL &&
                   (g_unk00933c7c == -1 || user->context_phase != g_unk00933c7c)) {
            id1 = g_unk00919064;
            blowup = user->blowup;
        } else {
            return;
        }
        radius = user->radius + 0.25;
        door = (SECURITYDOOR *)SecurityDoor_FindNearest(world, &user->lower_position, (i32)user, &distance, id1, id2);
        if (door == NULL) {
            return;
        }
        radius *= radius;
        if (distance < radius) {
            if ((user->flags1fc & 0x80) != 0) {
                door->b7 = 1;
            }
            if ((user->pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
                u16 angle = user->start_angle;
                SecurityDoor_StartUse(user, door, 1);
                if (blowup != NULL) {
                    GizmoBlowupBlowup(blowup, 0, -1, -1, NULL, 1);
                    user->context_flags |= 0x200;
                    user->door->state = 2;
                    user->door->b6 = 1;
                    user->door->target_y_rotation = angle;
                    if (world->area_index != -1 && (Game.areas[world->area_index].flags & 1) == 0) {
                        DrawRedBrickTime = 4.0f;
                        g_unk00acc660 = 2;
                    } else {
                        door->b5 = 0;
                        door->b4 = 1;
                    }
                }
            }
        }
    }
}

i32 qrand(void);
void ConstantRumble(GameObject_s *object, f32 strength, f32 b);
extern "C" void Hint_SetComplete(i32 id);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
void FUN_004e8180(SECURITYDOOR *door);

// from lb1 gameapi/unk_00629720.cpp
void SecurityDoors_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
    Unklb1x_629_950World *world = (Unklb1x_629_950World *)world_ptr;
    SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
    if (world == NULL || sys == NULL) {
        return;
    }
    SECURITYDOOR *door = sys->doors;
    if (door == NULL) {
        return;
    }
    i32 opened = 0;
    for (i32 i = 0; i < sys->count; i++, door++) {
        Unklb1x_629_950Type *type = &DT;
        f32 frame_b = 1.0f;
        f32 frame_a = 1.0f;
        i32 update = 0;
        u32 guard = type->flags & 1;
        i32 animate = guard ? 1 : 0;
        f32 want;
        switch (door->state) {
            case 0:
            case 1:
                if (guard) {
                    door->next_animation = 1;
                }
                break;
            case 2:
            case 6: {
                f32 t = FRAMETIME * 60.0 * type->f68 + door->frame;
                door->frame = t;
                if (type->f64 <= t) {
                    door->frame = 1.0f;
                    frame_a = type->f64;
                    if (door->state == 2) {
                        door->state = 3;
                        if (door->b4 && !door->b5) {
                            SecurityDoor_DropPickups(door);
                        }
                    } else {
                        door->state = 7;
                    }
                } else {
                    frame_a = t;
                }
                update = 1;
                break;
            }
            case 3:
                if (door->b10) {
                    if (door->type == 1) {
                        ConstantRumble(NULL, qrand() * (f64)(1.0f / 65535.0f) * 0.5, 0.0f);
                    }
                    animate = 1;
                    if (!(door->anim_flags & 1)) {
                        break;
                    }
                }
                door->frame = type->f64;
                door->state = 4;
                if (type->sfx[1] != -1) {
                    GameAudio_PlaySfxById(type->sfx[1], &door->position, 0, 0);
                }
                NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
                opened = 1;
                break;
            case 7:
                if (door->b11) {
                    if (door->type == 1) {
                        ConstantRumble(NULL, qrand() * (f64)(1.0f / 65535.0f) * 0.5, 0.0f);
                    }
                    animate = 1;
                    if (!(door->anim_flags & 1)) {
                        break;
                    }
                    FUN_004e8180(door);
                }
                door->frame = type->f64;
                door->state = 8;
                if (type->sfx[1] != -1) {
                    GameAudio_PlaySfxById(type->sfx[1], &door->position, 0, 0);
                }
                NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
                opened = 1;
                break;
            case 4:
            case 8: {
                f32 t = door->frame - FRAMETIME * 60.0 * type->f68;
                door->frame = t;
                if (t <= 1.0f) {
                    door->frame = 1.0f;
                    frame_a = 1.0f;
                    door->state = door->state == 4 ? 5 : 0;
                } else {
                    frame_a = t;
                }
                update = 1;
                break;
            }
            case 5: {
                f32 t = FRAMETIME * 60.0 * type->f70 + door->frame;
                door->frame = t;
                if (type->f6c <= t) {
                    door->frame = 1.0f;
                    frame_b = type->f6c;
                    door->open = 1;
                    door->state = 9;
                    door->user = NULL;
                    if (door->b8) {
                        Hint_SetComplete(type->hint);
                    }
                } else {
                    frame_b = t;
                }
                update = 1;
                break;
            }
            case 9:
                if (guard) {
                    if (door->b12) {
                        door->next_animation = 0xf;
                    } else if (door->b10) {
                        door->next_animation = 0x141;
                    }
                }
                break;
        }
        if (door->state == 1 && (door->user == NULL || !(((Unk4e83e0Obj *)door->user)->flags1fc & 1) ||
                                 ((Unk4e83e0Obj *)door->user)->f257 != 0 || ((Unk4e83e0Obj *)door->user)->context != 0x5c)) {
            door->state = 0;
            door->user = NULL;
        }
        if (NuSpecialExistsFn(&door->special)) {
            if (door->state == 3 || door->state == 7 || opened != 0) {
                frame_a = type->f64;
            }
            update = 1;
        }
        if (update != 0) {
            FUN_004e7260(door, world, frame_a, frame_b);
        }
        if (animate != 0 && door->guard_id >= 0) {
            UpdateMiniAnimPacket(
                (CHARACTERMODEL_s *)(*(char **)(g_unk00a8f1ac + 0x18) + ((i16 *)*(char **)(g_unk00a8f1ac + 0x1c))[door->guard_id] * 0x6c),
                (MINIANIMPACKET_s *)door->mini_anim, FRAMETIME * 30.0, 1.0f, FRAMETIME);
        }
        if (editor_active != 0) {
            want = 1.0f;
        } else if (door->active && door->visible && !door->open && door->state == 0) {
            want = 1.0f;
        } else {
            want = 0.0f;
        }
        if (door->target_alpha != want) {
            door->target_alpha = SeekLinearF(door->target_alpha, want, FRAMETIME * 4.0);
        }
        if (door->b6) {
            if (type->anim5 != -1 && world->anims[(type->anim5 << 4) + 0xe] != 0) {
                want = door->target_frame;
                f32 cur = FRAMETIME * 60.0 * type->f7c + door->target_frame;
                door->target_frame = cur;
                if (type->f78 <= cur) {
                    door->target_frame = type->f78;
                }
                if (door->user != NULL && ((Unk4e83e0Obj *)door->user)->f257 == 0) {
                    if (25.0 > want && door->target_frame >= 25.0) {
                        PlayGruntSfx((GameObject_s *)door->user);
                    }
                }
                if (want < 40.0f && door->target_frame >= 40.0f) {
                    GameAudio_PlaySfx(0x7f, &door->position, 0, 0);
                }
            }
        }
    }
}
