// gameapi/unk_005c63b0.cpp: ported from lb1 (tools/mapping/port.py).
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

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct ClimbInfo_s {
    u8 pad0[0x28];
    f32 f28;
};

struct ClimbObj_s {
    u8 pad0[0x9d0];
    i16 s9d0;
    u8 pad9d2[0x112c - 0x9d2];
    ClimbInfo_s *info; // 0x112c
};

struct LedgeObj_s {
    char pad0[0x5c];
    nuvec_s position; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x194 - 0x8c];
    f32 upper_y; // 0x194
    char pad198[0x1dc - 0x198];
    f32 radius; // 0x1dc
    char pad1e0[0x224 - 0x1e0];
    f32 roof_height; // 0x224
    char pad228[0x8a8 - 0x228];
    nuvec_s contact_position; // 0x8a8
    nuvec_s contact_normal;   // 0x8b4
    signed char surface;      // 0x8c0
    char pad8c1[0x15c0 - 0x8c1];
    u8 contact_count; // 0x15c0
};

// GLOBAL: LEGOINDY 0x009f24b4
extern nuvec_s ShadNorm;

struct Unklb1x_5e2_5e0Pad {
    u8 pad0[8];
    u32 buttons_pressed; // 0x08
    u8 padc[0x28 - 0xc];
    f32 magnitude; // 0x28
};

struct Unklb1x_5e2_5e0Gravity {
    u8 pad0[0xb8];
    f32 gravity; // 0xb8
};

struct Unk5e25e0Data {
    u8 pad0[0x24];
    Unklb1x_5e2_5e0Gravity *game; // 0x24
};

struct Unklb1x_5e2_5e0Model {
    u8 pad0[0xc];
    void **slots; // 0x0c
};

struct Unklb1x_5e2_5e0Obj {
    u8 pad0[8];
    u8 packet[0x50 - 8];         // 0x08
    Unklb1x_5e2_5e0Model *model; // 0x50
    Unk5e25e0Data *data;         // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing;       // 0x5a
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x1fc - 0x74];
    u8 b1fc; // 0x1fc
    u8 pad1fd[0x24d - 0x1fd];
    u8 ground; // 0x24d
    u8 pad24e[0x94c - 0x24e];
    nuvec_s external_force; // 0x94c
    nuvec_s launch_origin;  // 0x958
    u8 pad964[0x988 - 0x964];
    f32 hover_target; // 0x988
    f32 timer;        // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 duration; // 0x998
    u8 pad99c[0x9a4 - 0x99c];
    f32 jump_start_height; // 0x9a4
    u8 pad9a8[0x9d0 - 0x9a8];
    i16 animation; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 phase; // 0x9d9
    u8 pad9da;
    i8 context; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    Unklb1x_5e2_5e0Pad *pad; // 0x112c
    u8 pad1130[0x1310 - 0x1130];
    u32 flags1310; // 0x1310
    u8 pad1314[0x1420 - 0x1314];
    u8 b1420; // 0x1420
    u8 pad1421[0x15b0 - 0x1421];
    i16 id; // 0x15b0
};

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct Unklb1x005e2c60Obj {
    char pad0[0x5a];
    u16 angle;
    char pad5c[0x190 - 0x5c];
    f32 f190, f194, f198;
    char pad19c[0x94c - 0x19c];
    f32 f94c, f950, f954;
    char pad958[0x1440 - 0x958];
    f32 f1440, f1444, f1448;
};

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
// GLOBAL: LEGOINDY 0x00ac9444
extern f32 g_unk00ac9444;

struct RotSeekView {
    char pad0[0x244];
    u16 r244;
    u16 r246;
    u16 r248;
    char pad24a[0x9c8 - 0x24a];
    u16 f9c8;
    char pad9ca[0x15c2 - 0x9ca];
    u8 b15c2;
};

struct Unklb1x_5e2_de0Inner {
    char pad0[0x174];
    u32 mask;
};

struct Unklb1x_5e2_de0Mid {
    char pad0[0x24];
    Unklb1x_5e2_de0Inner *inner;
};

struct Unklb1x_5e2_de0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk5e2de0A {
    char pad0[0x138];
    Unklb1x_5e2_de0P138 *p138;
};

struct Unk5e2de0B {
    char pad0[0x50];
    i32 *flags;
    Unklb1x_5e2_de0Mid *mid;
    char pad58[0xbc8 - 0x58];
    f32 pos[20][16];
};

// GLOBAL: LEGOINDY 0x00935634
extern u32 g_unk00935634;

i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 NewRayCastGetImpactTerrainType(void);

struct Unk5e2e90Ent {
    void *spline; // 0x00
    u32 p4;
    u32 sp[3]; // 0x08 nuhspecial_s
    i16 id;    // 0x14
    i16 p16;
};

struct Unklb1x_5e2_e90World {
    char pad0[0x138];
    Unklb1x_5e2_de0P138 *p138; // 0x138
    char pad13c[0x481c - 0x13c];
    Unk5e2e90Ent *ents; // 0x481c
    i32 count;          // 0x4820
};

struct SPLINEPOS_s {
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    u8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

struct Unk5e3410Ent {
    char pad0[0x4c];
    nuvec_s *pts; // 0x4c
    i32 n;        // 0x50
};

struct Unklb1x_5e3_0f0World {
    char pad0[0x481c];
    Unk5e2e90Ent *ents; // 0x481c
    i32 count;          // 0x4820
    u32 pad4824[(0x53a4 - 0x4824) / 4];
    Unk5e3410Ent *tbl; // 0x53a4
    i32 tblcount;      // 0x53a8
};

// FUNCTION: LEGOINDY 0x005c6510
void Unk_AdjustVec_005c6510(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9444);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

// GLOBAL: LEGOINDY 0x00ac9440
extern f32 g_unk00ac9440;

// FUNCTION: LEGOINDY 0x005c6550
void Unk_AdjustVec_005c6550(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9440);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct Unklb1x_5e3_850Model {
    char pad0[0xc];
    void **slots; // 0x0c
};

struct Unk5e3850Flags {
    char pad0[0xb0];
    f32 fb0; // 0xb0
    char pad0b4[0x13c - 0xb4];
    u32 f13c; // 0x13c
    char pad140[6];
    u8 b146; // 0x146
    char pad147[5];
    u32 f14c; // 0x14c
};

struct Unklb1x_5e3_850Info {
    char pad0[8];
    u32 buttons; // 0x08
    char pad0c[0x28 - 0xc];
    f32 f28; // 0x28
};

struct Unklb1x_5e3_850Obj {
    char pad0[0x50];
    Unklb1x_5e3_850Model *model; // 0x50

    struct {
        char pad0[0x24];
        Unk5e3850Flags *flags; // 0x24
    } *p54;

    u8 pad58[2];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    f32 f68;     // 0x68
    f32 f6c;     // 0x6c
    f32 f70;     // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s pos80;
    nuvec_s pos8c;
    char pad98[0x17c - 0x98];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x1fc - 0x18c];
    u8 b1fc;
    char pad1fd[0x220 - 0x1fd];
    f32 f220;
    char pad224[0x24d - 0x224];
    u8 b24d;
    char pad24e[3];
    i8 b251;
    char pad252[0x3a4 - 0x252];
    nuvec_s pos3a4;
    char pad3b0[0x8a8 - 0x3b0];
    nuvec_s v8a8;
    nuvec_s v8b4;
    i8 b8c0;
    char pad8c1[0x94c - 0x8c1];
    nuvec_s v94c;
    nuvec_s v958;
    nuvec_s v964;
    char pad970[0x98c - 0x970];
    f32 f98c;
    char pad990[8];
    f32 f998;
    char pad99c[0x9bc - 0x99c];
    i32 i9bc;
    char pad9c0[8];
    u16 a9c8;
    char pad9ca[6];
    i16 s9d0;
    char pad9d2[9];
    i8 b9db;
    char pad9dc;
    i8 b9dd;
    char pad9de[6];
    u32 f9e4;
    char pad9e8[0x112c - 0x9e8];
    Unklb1x_5e3_850Info *info; // 0x112c
    char pad1130[0x1308 - 0x1130];
    u16 a1308;
    char pad130a[6];
    u32 f1310;
    char pad1314[0x1420 - 0x1314];
    u8 b1420;
    char pad1421[0x1528 - 0x1421];
    f32 f1528;
    char pad152c[0x1578 - 0x152c];
    void *surf; // 0x1578
    char pad157c[0x15c0 - 0x157c];
    u8 b15c0;
};

i32 ClimbType_Allowed(void *obj, u32 type);

struct Unklb1x_5e4_790Hit {
    char pad0[8];
    nuvec_s *verts;
};

struct Unklb1x_5e4_790Obj {
    char pad0[0x50];
    void *model; // 0x50
    char pad54[0x5a - 0x54];
    u16 angle; // 0x5a
    char pad5c[0x80 - 0x5c];
    nuvec_s pos; // 0x80
    char pad8c[0x9d0 - 0x8c];
    i16 anim; // 0x9d0
    char pad9d2[0x9dd - 0x9d2];
    u8 b9dd;
    char pad9de[0x112c - 0x9de];
    ClimbInfo_s *info; // 0x112c
    char pad1130[0x1440 - 0x1130];
    nuvec_s vel; // 0x1440
    char pad144c[0x1578 - 0x144c];
    Unklb1x_5e4_790Hit **surf; // 0x1578
};

struct Unk5e4790Anims {
    char pad0[0xc];
    i32 *slots;
};

struct Unklb1x_5e4_080Obj {
    char pad0[0x50];
    void *model; // 0x50
    char pad54[0x5a - 0x54];
    u16 angle; // 0x5a
    char pad5c[0x80 - 0x5c];
    nuvec_s pos; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 flags; // 0x1fc
    char pad200[0x3a4 - 0x200];
    nuvec_s pos3a4; // 0x3a4
    char pad3b0[0x958 - 0x3b0];
    nuvec_s pos958; // 0x958
    char pad964[0x9d0 - 0x964];
    u16 anim; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 b9db;
    char pad9dc;
    u8 b9dd;
    char pad9de[0x112c - 0x9de];
    ClimbInfo_s *info; // 0x112c
    char pad1130[0x1440 - 0x1130];
    nuvec_s vel; // 0x1440
    char pad144c[0x1578 - 0x144c];
    Unklb1x_5e4_790Hit **surf; // 0x1578
};

// how hard the surface pulls: GOG's is a third of Steam's
#define UNKlb1x005E4080_PULL 3.0f

struct Unklb1x_5e4_500Pad {
    char pad0[8];
    u32 buttons; // 0x08
};

struct Unklb1x_5e4_500Ref {
    char pad0[0x14];
    u8 b14;
};

struct Unklb1x_5e4_500Obj {
    char pad0[0x6c];
    f32 vel_y; // 0x6c
    char pad70[0x80 - 0x70];
    nuvec_s pos; // 0x80
    char pad8c[0x24d - 0x8c];
    u8 b24d;
    char pad24e[0x250 - 0x24e];
    u8 b250;
    char pad251[0x8b4 - 0x251];
    nuvec_s normal; // 0x8b4
    u8 b8c0;
    char pad8c1[0x94c - 0x8c1];
    nuvec_s v94c; // 0x94c
    char pad958[0x964 - 0x958];
    nuvec_s v964; // 0x964
    char pad970[0x98c - 0x970];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9c8 - 0x99c];
    u16 a9c8;
    char pad9ca[0x9d0 - 0x9ca];
    i16 anim; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 b9db;
    char pad9dc;
    u8 b9dd;
    char pad9de[0x112c - 0x9de];
    Unklb1x_5e4_500Pad *input; // 0x112c, ClimbInfo_s in the other views
    char pad1130[0x1144 - 0x1130];
    Unklb1x_5e4_500Ref *p1144;
    char pad1148[0x1578 - 0x1148];
    void *surf; // 0x1578
    char pad157c[0x15c0 - 0x157c];
    u8 b15c0;
};

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOINDY 0x005c7350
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

struct ClimbInfolb1x005e4c60 {
    char pad0[0x10];
    f32 f10;
    char pad14[4];
    f32 f18;
    i32 f1c;
    struct AIPATH *f20;
};

struct World005e4c60 {
    char pad0[0x2bf8];
    i32 f2bf8;
    char pad1[0x478c - 0x2bfc];
    CLIMB_SYSTEM *climb;
};

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

// GLOBAL: LEGOINDY 0x0093564c
extern ClimbType_s ClimbTypes[32];
// GLOBAL: LEGOINDY 0x0093482c
extern i32 g_unk0093482c;
// GLOBAL: LEGOINDY 0x009f24b4
extern nuvec_s ShadNorm;

// FUNCTION: LEGOINDY 0x005c73a0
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

struct Unk5e4b30Buf {
    char *data;
    u16 count;
    u16 cap;
};

struct Unklb1x_5e4_b30Item {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    u32 *entries;
};

struct Unklb1x_5e4_b30List {
    u8 n;
    char pad1[3];
    Unklb1x_5e4_b30Item **items;
};

struct Unklb1x_5e4_b30Sys {
    char pad0[0x21c];
    Unklb1x_5e4_b30List *list;
};

struct Unklb1x_5e4_b30World {
    char pad0[0x2bf8];
    Unklb1x_5e4_b30Sys *sys;
    char pad2bfc[0x478c - 0x2bfc];
    Unk5e4b30Buf *buf;
};

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOINDY 0x005c7720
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

extern i32 (*ClimbCheckFn)(void *obj);

// FUNCTION: LEGOINDY 0x005c63b0
i32 ClimbType_Allowed(void *obj, u32 type) {
    if (type <= 0x1f && (ClimbTypes[type].flags & 0x10000)) {
        if (type == 5) {
            if (ClimbCheckFn == NULL) {
                return 0;
            }
            if (ClimbCheckFn(obj) == 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
