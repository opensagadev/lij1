// legogame/unk_005b2150.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct GameObject_s;

struct nuhspecial_s;

struct BOLT_s;

#include <stdlib.h>
struct GAMECAMERA_s;

extern "C" GameObject_s *Player[8];
struct GAMEMESSAGE_s;
// UpdateGameObjects: the game object and character config as this function
// reads them.
struct UgoObj;

struct UgoCfg {
    u8 pad0[0x13c - 0x0];
    u32 flags13c; // 0x13c
    u8 pad1[0x14c - 0x140];

    union {
        u32 flags14c;

        struct {
            u32 : 25;
            u32 b14c_25 : 1;
        };
    }; // 0x14c

    u8 pad2[0x180 - 0x150];
    f32 update_distance[4]; // 0x180
    u8 update_interval[4];  // 0x190
    u8 pad3[0x21a - 0x194];
    i8 ride_locator; // 0x21a
    u8 pad4[0x22b - 0x21b];
    u8 variant; // 0x22b
    u8 pad5[0x237 - 0x22c];
    u8 b237; // 0x237
};

struct UgoCharData {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad1[0x24 - 0x8];
    UgoCfg *cfg; // 0x24
    u8 pad2[0x3c - 0x28];
    f32 model_scale; // 0x3c
    u8 pad3[0x4c - 0x40];
};

struct UgoGroup {
    u8 pad0[0x50 - 0x0];
    u8 flags; // 0x50
    u8 pad1[0x54 - 0x51];
};

struct UgoSock {
    u8 pad0[0x1 - 0x0];
    i8 index;    // 0x1
    i16 segment; // 0x2
    u8 pad1[0x38 - 0x4];
};

struct UgoLocator {
    u8 pad0[0x30 - 0x0];
    nuvec_s pos; // 0x30
    u8 pad1[0x40 - 0x3c];
};

struct UgoObj {
    u8 pad0[0x50 - 0x0];
    char *p50;       // 0x50
    UgoCharData *cd; // 0x54
    u8 pad1[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad2[0x80 - 0x74];
    nuvec_s v80; // 0x80
    nuvec_s v8c; // 0x8c
    u8 pad3[0xa8 - 0x98];
    f32 scale; // 0xa8
    u8 pad4[0x190 - 0xac];
    nuvec_s upper_position; // 0x190
    u8 pad5[0x1dc - 0x19c];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad6[0x1f8 - 0x1e4];
    u32 : 10;
    u32 b1f8_10 : 1; // 0x1f8
    u32 : 7;
    u32 b1f8_18 : 1;
    u32 : 0;
    u32 b1fc_0 : 1; // 0x1fc
    u32 : 1;
    u32 b1fc_2 : 1;
    u32 : 4;
    u32 b1fc_7 : 1;
    u32 : 4;
    u32 b1fc_12 : 1;
    u32 : 1;
    u32 jumping : 1;
    u32 : 0;
    u8 pad7[0x24a - 0x200];
    i16 platform;    // 0x24a
    i8 player_index; // 0x24c
    i8 b24d;         // 0x24d
    u8 pad8[0x254 - 0x24e];
    u8 drawn; // 0x254
    u8 pad9[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad10[0x259 - 0x258];
    u8 index; // 0x259
    u8 pad11[0x3d4 - 0x25a];
    UgoGroup *group; // 0x3d4
    u8 pad12[0x870 - 0x3d8];
    UgoSock sock; // 0x870
    u8 pad13[0x9d9 - 0x8a8];
    u8 b9d9; // 0x9d9
    u8 pad14[0x9db - 0x9da];
    i8 context; // 0x9db
    u8 pad15[0x9e8 - 0x9dc];
    f32 f9e8; // 0x9e8
    u8 pad16[0x9ed - 0x9ec];
    u8 b9ed; // 0x9ed
    u8 pad17[0x9f4 - 0x9ee];
    u8 sock_angles[4]; // 0x9f4
    u8 pad18[0xb88 - 0x9f8];
    struct COINPACKET_s *coin_packet; // 0xb88
    u8 pad19[0xb98 - 0xb8c];
    UgoLocator locator[21]; // 0xb98
    u8 pad20[0x10f0 - 0x10d8];
    nuvec_s screen_position; // 0x10f0
    u8 pad21[0x112c - 0x10fc];
    char *pad112c;          // 0x112c
    UgoSock *previous_sock; // 0x1130
    u8 pad22[0x1158 - 0x1134];
    void *p1158; // 0x1158
    u8 pad23[0x11d0 - 0x115c];
    f32 f11d0; // 0x11d0
    u8 pad24[0x11f4 - 0x11d4];
    f32 f11f4; // 0x11f4
    f32 f11f8; // 0x11f8
    f32 f11fc; // 0x11fc
    f32 f1200; // 0x1200
    u8 pad25[0x120c - 0x1204];
    f32 f120c; // 0x120c
    u8 pad26[0x1260 - 0x1210];
    f32 arrow_blend; // 0x1260
    u8 pad27[0x1278 - 0x1264];
    f32 f1278; // 0x1278
    u8 pad28[0x1284 - 0x127c];
    f32 f1284;              // 0x1284
    f32 f1288;              // 0x1288
    nuvec_s reset_velocity; // 0x128c
    u8 pad29[0x130a - 0x1298];
    u16 looping_sfx; // 0x130a

    union {
        u32 flags130c;

        struct {
            u32 : 5;
            u32 b130c_5 : 1;
        };
    }; // 0x130c

    u32 : 1;
    u32 b1310_1 : 1; // 0x1310
    u32 : 0;
    u8 pad30[0x133c - 0x1314];
    f32 f133c; // 0x133c
    u8 pad31[0x137c - 0x1340];
    void *movement_spline; // 0x137c
    u8 pad32[0x13c4 - 0x1380];
    void *p13c4; // 0x13c4
    u8 pad33[0x13e4 - 0x13c8];
    f32 f13e4; // 0x13e4
    u8 pad34[0x140c - 0x13e8];
    u32 b140c_0 : 5; // 0x140c
    u32 : 13;
    u32 b140c_18 : 1;
    u32 : 7;
    u32 b140c_26 : 1;
    u32 b140c_27 : 1;
    u32 : 3;
    u32 b140c_31 : 1;
    u8 pad35[0x1414 - 0x1410];

    union {
        u32 flags1414;

        struct {
            u32 : 5;
            u32 b1414_5 : 1;
            u32 b1414_6 : 1;
            u32 b1414_7 : 1;
            u32 b1414_8 : 1;
            u32 : 2;
            u32 b1414_11 : 1;
            u32 : 18;
            u32 b1414_30 : 1;
        };
    }; // 0x1414

    u32 : 16;
    u32 b1418_16 : 1; // 0x1418
    u8 pad36[0x152c - 0x141c];
    f32 collision_scale; // 0x152c
    u8 pad37[0x1534 - 0x1530];
    f32 f1534; // 0x1534
    u8 pad38[0x153c - 0x1538];
    f32 death_timer; // 0x153c
    f32 death_delay; // 0x1540
    u8 pad39[0x154c - 0x1544];
    f32 flicker_time; // 0x154c
    u8 pad40[0x1560 - 0x1550];
    f32 scale_override; // 0x1560
    u8 pad41[0x15b0 - 0x1564];
    i16 type15b0; // 0x15b0
    u8 pad42[0x15b6 - 0x15b2];
    i16 room; // 0x15b6
    u8 pad43[0x15c1 - 0x15b8];
    u8 b15c1; // 0x15c1
    u8 pad44[0x15f4 - 0x15c2];
    void (*move_fn)(UgoObj *object); // 0x15f4
    u8 pad45[0x1604 - 0x15f8];
    f32 ai_elapsed;         // 0x1604
    nuvec_s saved_position; // 0x1608
    f32 ai_vvel;            // 0x1614
    u8 pad46[0x1628 - 0x1618];
    u8 *trigger_set; // 0x1628
    u8 pad47[0x1648 - 0x162c];
};

struct GAMECAMERA_s;

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;

#define UGO_GAME(object) ((GameObject_s *)(object))

// Header static (copies at 0x5129a0, 0x5145f0, 0x60fc10, 0x671e10): dst =
// a * b with an affine result (column 3 = 0, 0, 0, 1), through a 16-byte
// aligned temporary.
// differs: x87 operand order in some products (the open NuMtxMul puzzle).
static void MtxMulAffineUnklb1x005c3b60(f32 *dst, f32 *a, f32 *b) {
    __declspec(align(16)) f32 t[16];
    t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
    t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
    t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
    t[3] = 0.0f;
    t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
    t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
    t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
    t[7] = 0.0f;
    t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
    t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
    t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
    t[11] = 0.0f;
    t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
    t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
    t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
    t[15] = 1.0f;
    NuMtxCopyInline(dst, t);
}

// Two 16-byte float types with their copy assignment out of line.
struct Unklb1x005c3d20Vec4_5b2150 {
    f32 x, y, z, w;
    Unklb1x005c3d20Vec4_5b2150 &operator=(const Unklb1x005c3d20Vec4_5b2150 &v);
};

struct Unklb1x005c3d40Vec4_5b2150 {
    f32 x, y, z, w;
    Unklb1x005c3d40Vec4_5b2150 &operator=(const Unklb1x005c3d40Vec4_5b2150 &v);
};

// The NUVEC4 of saga-pc's nuvec4.h, which has the operators.
struct Unk0064f750Vec4 {
    f32 x, y, z, w;

    Unk0064f750Vec4 &operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    Unk0064f750Vec4 &operator/=(f32 s);
};

Unk0064f750Vec4 &Unk0064f750Vec4::operator/=(f32 s) {
    return *this *= 1.0f / s;
}

typedef struct MISSIONSYS_s MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);
struct BOLT_s;
struct nuhspecial_s;

extern "C" PLAYERSTARTENTRY PlayerStart[8];

nuvec_s *Player_StartPos(GameObject_s *obj) {
    i32 index;
    if (obj->b24c >= 0 && obj->b24c < 8) {
        index = obj->b24c;
    } else {
        index = obj->b259;
    }
    index %= 8;
    return PlayerStart[index].pos != 0 ? PlayerStart[index].pos : PlayerStart[0].pos;
}

struct CHARACTERDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x16 - 8];
    i16 icon_special; // 0x16
    u8 pad18[0x48 - 0x18];
};

extern "C" CHARACTERDATA_s *CDataList;

struct Unk00a94740Entry {
    u8 pad0[0xc];
    i32 *abilities; // 0x0c
    u8 pad10[0x6c - 0x10];
};

struct Unk00a8f1ac {
    i32 count; // 0x00, AvailableToPlayer loop bound
    u8 pad4[0x18 - 4];
    Unk00a94740Entry *entries; // 0x18
    i16 *character_entry;      // 0x1c, -1 = none
};

extern "C" Unk00a8f1ac *apicharsys;
extern i16 g_unk00934b34;

extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

// from saga-pc legoapi/players.cpp
extern "C" void SetPlayer(void) {
    if (Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0) {
        player = Player[0];
        if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0) {
            player2 = Player[1];
            return;
        }
    } else if (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0) {
        player = Player[1];
    } else {
        player = NULL;
        return;
    }
    player2 = NULL;
}

i32 CanPullLevers(i32 character_id) {
    u32 flags = CDataList[character_id].model_flags;
    if ((flags & 0x01000010) == 0x01000010) {
        return 0;
    }
    if (flags & 0x00040088) {
        return 1;
    }
    if (g_unk00934b34 != 0) {
        i16 entry = apicharsys->character_entry[character_id];
        if (entry != -1 && apicharsys->entries[entry].abilities[g_unk00934b34] != 0) {
            return 1;
        }
    }
    return 0;
}

struct GAMECAMERA_s {
    u8 pad0[0x1fc];
    u16 input_yaw; // 0x1fc
};
struct GAMECHARACTERDATA_s;

typedef struct BOLT_s {
    u8 pad0[0xf0];
    unsigned __int64 flags; // 0xf0
} BOLT_s;

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
    u8 pad0[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x22b - 0x140];
    i8 weapon22b; // 0x22b
    u8 pad22c[0x240 - 0x22c];
} GCDATA;

struct GAMEMESSAGE_s {
    u8 pad000[0x101];
    i8 player; // 0x101, 0/1 = that player's pad, else all players
};
struct VuVec;

struct __declspec(align(16)) IDVEC2_s {
    f32 x, y, z, w;
};

// Mac: class VuVec; the clipper's operators (xyz only).
struct __declspec(align(16)) ClipVec {
    f32 x, y, z, w;

    ClipVec operator-(const ClipVec &o) const {
        ClipVec r;
        r.x = x - o.x;
        r.y = y - o.y;
        r.z = z - o.z;
        return r;
    }

    ClipVec operator*(f32 s) const {
        ClipVec r;
        r.x = x * s;
        r.y = y * s;
        r.z = z * s;
        return r;
    }

    ClipVec operator/(f32 s) const {
        ClipVec r;
        f32 inv = 1.0f / s;
        r.x = x * inv;
        r.y = y * inv;
        r.z = z * inv;
        return r;
    }

    ClipVec operator+(const ClipVec &o) const {
        ClipVec r;
        r.x = o.x + x;
        r.y = o.y + y;
        r.z = o.z + z;
        return r;
    }

    ClipVec &operator=(const ClipVec &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct __declspec(align(16)) IDVec {
    f32 x, y, z, w;

    IDVec operator*(f32 s) const {
        IDVec r;
        f32 rx = x * s;
        f32 ry = y * s;
        f32 rz = z * s;
        r.x = rx;
        r.y = ry;
        r.z = rz;
        return r;
    }

    IDVec &operator+=(const IDVec &o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }

    IDVec &operator-=(const IDVec &o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }

    void SetCopy(const f32 *src) {
        x = src[0];
        y = src[1];
        z = src[2];
        w = src[3];
    }
};

struct __declspec(align(16)) Unklb1x005c63c0V {
    f32 x, y, z, w;
};

// Mac: class VuVec (16 bytes, 16-aligned) and its inline operators, as far as
// they are used here.
struct __declspec(align(16)) VuVec {
    f32 x, y, z, w;

    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z, f32 w) {
        NuVec4Set(&this->x, x, y, z, w);
    }

    VuVec &operator=(const VuVec &v) {
        NuVec4Copy(&x, (f32 *)&v.x);
        return *this;
    }

    VuVec operator+(const VuVec &v) const {
        VuVec r;
        NuVecAddInline(&r.x, (f32 *)&x, (f32 *)&v.x);
        return r;
    }

    VuVec operator-(const VuVec &v) const {
        VuVec r;
        NuVecSubInline(&r.x, (f32 *)&x, (f32 *)&v.x);
        return r;
    }

    VuVec operator*(f32 s) const {
        VuVec r;
        NuVecScaleInline(&r.x, (f32 *)&x, s);
        return r;
    }

    VuVec operator^(const VuVec &v) const {
        VuVec r;
        NuVecCrossInline(&r.x, (f32 *)&x, (f32 *)&v.x);
        return r;
    }

    VuVec operator*(const numtx_s &m) const {
        VuVec r;
        NuVecMtxTransformInline(&r.x, (f32 *)&x, (f32 *)&m);
        return r;
    }

    VuVec &operator*=(f32 s) {
        NuVecScaleInline(&x, &x, s);
        return *this;
    }

    f32 Dot(const VuVec &v) const {
        return NuVecDotInline((f32 *)&x, (f32 *)&v.x);
    }

    f32 LengthSq() const {
        return NuVecMagSqrInline((f32 *)&x);
    }

    f32 Length() const {
        return NuFsqrt(LengthSq());
    }

    void Normalise() {
        NuVec4NormInline(&x, &x);
    }
};

struct __declspec(align(16)) VuMtx {
    f32 m[16];

    VuMtx() {
    }

    VuMtx(const f32 *s) {
        NuMtxCopyInline(m, (f32 *)s);
    }

    VuMtx operator*(const VuMtx &b) const {
        VuMtx r;
        MtxMulAffineUnklb1x005c3b60(r.m, (f32 *)m, (f32 *)b.m);
        return r;
    }

    VuMtx &operator=(const VuMtx &s) {
        NuMtxCopyInline(m, (f32 *)s.m);
        return *this;
    }

    void SetRotX(i32 angle) {
        f32 c = NuSinApprox(angle + 0x4000);
        f32 s = NuSinApprox(angle);
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        NuVec4Set(m + 4, 0.0f, c, s, m[7]);
        NuVec4Set(m + 8, 0.0f, -s, c, m[11]);
    }

    void SetRotY(i32 angle) {
        f32 c = NuSinApprox(angle + 0x4000);
        f32 s = NuSinApprox(angle);
        m[0] = c;
        m[1] = 0.0f;
        m[2] = -s;
        NuVec4Set(m + 4, 0.0f, 1.0f, 0.0f, m[7]);
        NuVec4Set(m + 8, s, 0.0f, c, m[11]);
    }
};

// A 16-byte vector member viewed as the class.
#define IDV(v) (*(VuVec *)(v))
