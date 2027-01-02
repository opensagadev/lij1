// gameapi/unk_004eb5f0.cpp: ported from lb1.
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
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk0091a484 = -1;
i32 g_unk0091a488 = -1;
i32 g_unk0091a48c = -1;
i32 g_unk0091a490 = -1;
i32 g_unk0091a4e4 = 128;
f32 g_unk0091a544 = 0.02f;
f32 g_unk0091a548 = 0.05f;
f32 g_unk0091a574 = 0.8f;
f32 g_unk0091a578 = 1.2f;
f32 g_unk0091a57c = 1.0f;
f32 g_unk0091a580 = 0.0125f;

typedef struct SECURITYDOORTYPE_s {
    char *name;
    u8 pad4[0x18 - 0x4];
} SECURITYDOORTYPE;

static SECURITYDOORTYPE *SecurityDoorTypes = 0;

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
    char pad34[0x48 - 0x34];
    char *sfx_name[2]; // 0x48
    char pad50[0x52 - 0x50];
    i16 anim5; // 0x52
    char pad54[0x70 - 0x54];
    f32 f70;    // 0x70
    f32 f74;    // 0x74
    f32 f78;    // 0x78
    f32 f7c;    // 0x7c
    i16 sfx[2]; // 0x80
    f32 f84;    // 0x84
    f32 f88;    // 0x88
};

#define DT (((Unklb1x_629_950Type *)SecurityDoorTypes)[door->type])

#undef DT
struct MINIANIMPACKET_s;
struct nuhspecial_s;

struct Unk62a250Anim {
    char pad0[0xe];
    char exists; // 0x0e
    char padf;
};

#define ANIM_PTR(ix) (&((Unk62a250Anim *)world->anims)[ix])
#define DT (((Unklb1x_629_950Type *)SecurityDoorTypes)[door->type])

// 0x8c-byte SecurityDoorTypes entry, fields the late update reads.
struct Unk4e83e0Type {
    char pad0[0x34];
    nuvec_s hold; // 0x34
    char pad40[0x44 - 0x40];
    u32 type_flags; // 0x44
    char pad48[0x52 - 0x48];
    u16 anim52; // 0x52
    char pad54[0x68 - 0x54];
    void (*callback)(void *door, nuvec_s *pos, i32 arg); // 0x68
    char pad6c[0x70 - 0x6c];
    f32 frame_max;  // 0x70
    f32 frame_rate; // 0x74
    char pad78[0x80 - 0x78];
    u16 sfx_open;  // 0x80
    u16 sfx_close; // 0x82
    f32 f84;       // 0x84
    f32 f88;       // 0x88
};
struct MINIANIMPACKET_s;
struct GameObject_s;

#define UNK62A600_TYPE(d) (&((Unk4e83e0Type *)SecurityDoorTypes)[(d)->type])
struct numtx_s;
struct nuhspecial_s;
struct SecCharSys_lb1x0062b540;
extern SecCharSys_lb1x0062b540 *apicharsys;

struct Unk62adf0CharInfo {
    char pad0[0x158];
    u32 draw_flags; // 0x158
    char pad15c[0x214 - 0x15c];
    i8 locator; // 0x214
    char pad215[0x229 - 0x215];
    i8 hide_layer; // 0x229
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

struct GameObject_s;

#define SEC_FLAGS(p) (((SecPlayer_lb1x0062b680 *)(p))->l54->ch->flags)

void SecurityDoor_Activate(GIZMO *gizmo, i32 active);

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

struct NUANGVEC {
    i32 x;
    i32 y;
    i32 z;
};

extern "C" void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);

// from lb1 legogame/shop_unk.cpp
static void FUN_004eb6d0(i32 matrix, i32 x, i32 y, i32 z) {
    NUANGVEC angles;
    angles.x = x;
    angles.y = y;
    angles.z = z;
    NuMtxSetRotateXYZVU0((numtx_s *)matrix, &angles);
}

void Unk_InlineUser_004eb6d0(i32 *p) {
    FUN_004eb6d0(p[0], p[1], p[2], p[3]);
    FUN_004eb6d0(p[4], p[5], p[6], p[7]);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

void NuMtxRotateYInline(f32 *m, i32 a);

static void NuVec4Set_4eb700(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_004eb700(f32 *v, f32 a) {
    NuVec4Set_4eb700(v, a, a, a, a);
}

// from lb1 legogame/shop_unk.cpp
static void NuMtxRotateZInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

// from lb1 legogame/shop_unk.cpp
void FUN_004eba30(char *s, i32 b, f32 t) {
    *(f32 *)(s + 0x11c8) = *(f32 *)(s + 0x11cc) = t;
    *(i32 *)(s + 0x11d0) = b;
}

void NuMtxRotateXInline(f32 *m, i32 a);

// from lb1 legogame/shop_unk.cpp
static void NuMtxRotateXInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

void Unk_InlineUser_004eb730(f32 *v, i32 i) {
    NuMtxRotateXInline(v + 16, i);
    NuMtxRotateZInline(v + 16, i);
}

static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

void Unk_InlineUser_004eb830(f32 *v, f32 a, i32 i) {
    NuMtxRotateYInline(v + 16, i);
}
