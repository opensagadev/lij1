// gameapi/unk_00636440.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct GCData00631be0 {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c;
    u8 padf4[0x100 - 0xf4];
    u32 flags14c;
    u8 pad104[0x164 - 0x104];
    u16 sfx;
    u8 pad166[0x1ee - 0x166];
};

struct Unk636440Inner {
    char pad0[0x20];
    f32 f20, f24, f28, f2c;
};

struct Unk636440Mid {
    char pad0[0x24];
    Unk636440Inner *inner;
};

struct Unk636440Obj {
    char pad0[0x54];
    Unk636440Mid *mid;
    char pad58[0x19c - 0x58];
    f32 pos[3];
    char pad1a8[0x246 - 0x1a8];
    u16 rot;
};

#include "lb1/nu2api/numath/nuvec_api.h"

void Unk636440(Unk636440Obj *obj, f32 *m, nuvec_s *out) {
    f32 local[12];
    i32 i;
    if (m == 0) {
        m = local;
    }
    m[0] = -obj->mid->inner->f20;
    m[1] = 0.0f;
    m[2] = obj->mid->inner->f24;
    m[3] = obj->mid->inner->f20;
    m[4] = 0.0f;
    m[5] = obj->mid->inner->f24;
    m[6] = obj->mid->inner->f28;
    m[7] = 0.0f;
    m[8] = obj->mid->inner->f2c;
    m[9] = -obj->mid->inner->f28;
    m[10] = 0.0f;
    m[11] = obj->mid->inner->f2c;
    if (out != 0) {
        for (i = 0; i < 4; i++) {
            NuVecRotateY(&out[i], &((nuvec_s *)m)[i], obj->rot);
            NuVecAdd(&out[i], &out[i], (nuvec_s *)obj->pos);
        }
    }
}

struct Unk00636900Obj {
    char pad0[0x16];
    u8 b16;
};

struct Area00631610 {
    char pad0[0x7c];
    u32 flags;
};

struct WORLDINFO_s {
    char pad0[0x12c];
    void *f12c;
    Area00631610 *area; // 0x130
};

extern WORLDINFO_s *WORLD;

struct GameObject_s {
    u8 pad0[0x50 - 0x0];
    struct CHARACTERMODEL_s *p50;
    struct CHARACTERDATA *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0x1dc - 0x8c];
    f32 radius;
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 movement_angle;
    u8 pad248[0x24c - 0x248];
    char b24c;
    i8 ground_flags;
    u8 pad24e[0x254 - 0x24e];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 pad258[0x980 - 0x258];
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    struct GameObject_s *force_target;
    u8 pad998[0x9ba - 0x998];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char character_context;
    u8 pad9c6[0x1114 - 0x9c6];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x11b0 - 0x1118];
    f32 delayed_turn_timer;
    u8 pad11b4[0x128c - 0x11b4];
    u32 flags1310; // 0x128c
    u8 pad1290[0x1298 - 0x1290];
    u8 jump_variant_state;
    u8 pad1299[0x1370 - 0x1299];
    u32 flags1370;
    u8 pad1374[0x13c8 - 0x1374];
    nuvec_s facing_direction;
    u8 pad13d4[0x15ac - 0x13d4];
    i16 jump_animation;
    u8 pad15ae[0x15b0 - 0x15ae];
};

extern GameObject_s *Player[8];

// from lb1 gameapi/unk_00631020.cpp
i32 FUN_00636900(Unk00636900Obj *obj) {
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    if (obj->b16 != 0) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        if (((GameObject_s *)Player[i]) != 0 && (((u8 *)Player[i])[0x128f] & 1)) {
            return 1;
        }
    }
    return 0;
}
struct nupad_s;

struct Unk631120Cls {
    u8 pad0[0x100 - 0x0];
    u32 flags14c; // 8 = rides, 0x2000/0x4000 = vehicle kinds
};

struct Unklb1x_631_120Mid {
    char pad0[0x24];
    Unk631120Cls *cls;
};

struct Unk631120Anim {
    char pad0[4];
    u8 flags4; // 2 = looping/none
};

struct Unk631120Anims {
    char pad0[8];
    Unk631120Anim **anims; // 0x08
    i32 *loaded;           // 0x0c
};

struct Unk631120C {
    char pad0[0xe4];
    i32 fe4;
};

struct Unk631120B {
    char pad0[4];
    Unk631120C *c; // 0x04
    char pad8[0x6c - 8];
    f32 f6c;
};

struct Unk631120A {
    char pad0[4];
    Unk631120B *b; // 0x04
};

struct Unk631120Ctl {
    nupad_s *pad; // 0x00
    char pad4[4];
    u32 f8;
};

struct Unklb1x_631_120Obj {
    char pad0[8];
    u8 packet[1]; // 0x08
    char pad9[0x50 - 9];
    Unk631120Anims *anims;   // 0x50
    Unklb1x_631_120Mid *mid; // 0x54
    char pad58[0x6c - 0x58];
    f32 f6c; // 0x6c
    char pad70[0x80 - 0x70];
    nuvec_s pos; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 f1fc; // 0x1fc, 0x80 = player controlled
    char pad200[0x24c - 0x200];
    u8 b24c; // 0x24c
    u8 b24d; // 0x24d
    char pad24e[0x251 - 0x24e];
    i8 b251; // 0x251, climb type index
    char pad252[0x988 - 0x252];
    f32 f988; // 0x988
    f32 f98c; // 0x98c
    char pad990[4];
    f32 f994; // 0x994
    f32 f998; // 0x998
    char pad99c[0x9d0 - 0x99c];
    i16 anim; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 kind; // 0x9db
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4; // 0x9e4, 0x40 = entered, 0x200 = rumble hold
    char pad9e8[0x112c - 0x9e8];
    Unk631120Ctl *ctl; // 0x112c
    char pad1130[0x1228 - 0x1130];
    f32 f1228; // 0x1228
    char pad122c[0x1310 - 0x122c];
    u32 f1310;
    char pad1314[0x157c - 0x1314];
    Unk631120A *a; // 0x157c
    char pad1580[0x15b0 - 0x1580];
    i16 f15b0; // 0x15b0
};

struct Unk631120ClimbType {
    u32 flags;
    char pad[24];
};

#define UNKlb1x_631_120_CLIMB_200(o) ((o)->b251 >= 0 && (o)->b251 < 0x20 && (ClimbTypes[(o)->b251].flags & 0x200))

struct Unklb1x00631610Obj {
    char pad0[0x16];
    u8 b16;
};

struct Unklb1x_631_670Rec {
    char pad0[0xbc];
    f32 fbc;
    char pad0c0[0x13c - 0xc0];
    u32 f13c;
    char pad140[0x14c - 0x140];
    u32 f14c;
};

struct Unklb1x_631_670Mid {
    char pad0[0x24];
    Unklb1x_631_670Rec *inner;
};

struct Unklb1x_631_670Tab {
    char pad0[0xc];
    i32 *slots;
};

struct Unklb1x_631_670Obj {
    char pad0[0x50];
    Unklb1x_631_670Tab *tab;
    Unklb1x_631_670Mid *mid;
    u16 f58;
    u16 f5a;
    nuvec_s position;
    f32 f68;
    char pad6c[0x70 - 0x6c];
    f32 f70;
    char pad74[0x80 - 0x74];
    nuvec_s pos;
    char pad8c[0x1dc - 0x8c];
    f32 radius;
    char pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    char pad200[0x246 - 0x200];
    u16 f246;
    char pad248[0x24c - 0x248];
    i8 b24c;
    u8 b24d;
    char pad24e[0x254 - 0x24e];
    u8 b254;
    char pad255[0x257 - 0x255];
    u8 dead;
    char pad258[0x98c - 0x258];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9a8 - 0x99c];
    Unklb1x_631_670Obj *f9a8;
    char pad9ac[0x9d0 - 0x9ac];
    i16 f9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x112c - 0x9dc];
    nupad_s **pads;
    char pad1130[0x11e4 - 0x1130];
    f32 f11e4;
    char pad11e8[0x131c - 0x11e8];
    u8 b131c;
    char pad131d[0x140c - 0x131d];
    u32 f140c;
    char pad1410[0x1464 - 0x1410];
    f32 f1464;
    char pad1468[4];
    f32 f146c;
    char pad1470[0x1640 - 0x1470];
    i16 anim;
    char pad1642[0x1648 - 0x1642];
};
struct nuvec_s;

typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;

struct Unklb1x_631_c30Obj {
    char pad0[0x9d9];
    u8 b9d9;
    char pad9da;
    signed char b9db;
};

struct Animlb1x_631_c70 {
    u8 n;
    char pad1[0x13];
    i32 a[5];
    i32 b[16];
};

struct Objlb1x_631_c70 {
    char pad0[0x58];
    u16 f58;
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
    char pad248[0x114c - 0x248];
    Animlb1x_631_c70 *anim;
    char pad1150[0x1254 - 0x1150];
    f32 f1254;
    char plb1x_ad1_258[0x1304 - 0x1258];
    u16 f1304;
    u16 f1306;
    u16 f1308;
    char pad130a[6];
    u32 flags;
};
