// gameapi/unk_0064abc0.cpp: ported from lb1.
// gameapi/unk_lb1x00671b30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/sfx_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// 23 bytes, m in ecx, v in eax.
static void NuMtxSetDiagInline(f32 *m, f32 *v) {
    m[0] = v[0];
    m[5] = v[1];
    m[10] = v[2];
    m[15] = v[3];
}

// A second copy of NuAngSubInline's body; the header it came from is unknown.
static i32 NuRotDiffInline(i32 a, i32 b) {
    i32 d = (a - b) & 0xffff;
    if (d >= 0x8000) {
        d -= 0x10000;
    }
    return d;
}

struct NuVecAng_s {
    f32 x, y, z;
    i16 ax, ay, az;
};

struct Mtxlb1x00671fe0 {
    f32 m[16];
    Mtxlb1x00671fe0 *FUN_lb1x00671fe0(f32 *src);
};

extern char g_unk008394e8[];

static void MtxCopy_0064aae0(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

// from lb1 gameapi/unk_0064abc0.cpp
static void MtxMul_0064abe0(f32 *dst, f32 *a, f32 *b) {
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
    MtxCopy_0064aae0(dst, t);
}

struct Unk_0064add0_s {
    f32 m[4][4];
    void SetScale(const VuVec &v);
};

void Unk_0064add0_s::SetScale(const VuVec &v) {
    m[0][0] = v.x;
    m[1][1] = v.y;
    m[2][2] = v.z;
    m[3][3] = v.w;
}

void Unk_InlineUser_0064abe0(f32 *dst, f32 *a, f32 *b) {
    MtxMul_0064abe0(dst, a, b);
}

struct __declspec(align(16)) VuVec_64ada0 {
    f32 x, y, z, w;
    VuVec_64ada0 operator^(const VuVec_64ada0 &v) const;
};

// The cross product (Mac: VuVec::operator^).
VuVec_64ada0 VuVec_64ada0::operator^(const VuVec_64ada0 &v) const {
    VuVec_64ada0 r;
    NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)this, (struct nuvec_s *)&v);
    return r;
}

struct Unk_0064adf0_s {
    u8 unk_00[0x44];
    i32 value; // 0x44
    i32 Get();
};

i32 Unk_0064adf0_s::Get() {
    return value;
}

static i32 Customise_FindLetter(char character) {
    i32 letter;
    for (letter = 0; letter < 38; ++letter) {
        if (g_unk008394e8[letter] == character) {
            break;
        }
    }
    if (letter >= 38) {
        return 0;
    }
    return letter;
}

// Keeps Customise_FindLetter alive and static until its callers are in this
// file.
void Unk_InlineUser_0064ae00(char *s, i32 *out) {
    out[0] = Customise_FindLetter(s[0]);
    out[1] = Customise_FindLetter(s[1]);
}

void __stdcall Vec_SetRandomZ(NuVecAng_s *v) {
    v->az = 0;
    v->z = qrand() * 1.5259021893143654e-05 * 0.5 * 0.5;
    v->ax = 0;
    v->ay = 0;
    v->y = 0.0f;
    v->x = 0.0f;
}

extern "C" f32 FRAMETIME;

extern "C" i32 RotDiff(u16 current, u16 target);

struct CustomPieceAnim {
    f32 duration;      // 0x0
    f32 elapsed;       // 0x4
    f32 hold_time;     // 0x8
    u16 start_angle;   // 0xc
    u16 target_angle;  // 0xe
    u16 current_angle; // 0x10
};

void __stdcall UpdateCustomPieceAnim(CustomPieceAnim *anim, u16 minimum, u16 maximum) {
    if (anim->elapsed < anim->duration) {
        anim->elapsed += FRAMETIME;
        if (anim->elapsed >= anim->duration) {
            anim->elapsed = anim->duration;
            anim->hold_time = qrand() * 1.5259021893143654e-05 * 0.5 + 0.5;
        }
        f32 s = NuSinApprox(0x4000 - (i32)(anim->elapsed / anim->duration * -32768.0));
        f64 difference = RotDiff(anim->start_angle, anim->target_angle);
        anim->current_angle = (u16)(difference * (1.0 - (s + 1.0) * 0.5) + anim->start_angle);
    } else {
        anim->hold_time -= FRAMETIME;
        if (anim->hold_time <= 0.0f) {
            anim->start_angle = anim->current_angle;
            f64 difference = RotDiff(minimum, maximum);
            anim->target_angle = (u16)(qrand() * 1.5259021893143654e-05 * difference + minimum);
            anim->elapsed = 0.0f;
            anim->duration = qrand() * 1.5259021893143654e-05 + 1.0;
        }
    }
}

struct NameFlag0064b030 {
    const char *name;
    u32 a;
    u32 b;
};

extern NameFlag0064b030 g_nameFlags0064b030[];

struct Obj0064b030 {
    char pad0[0x910];
    const char *name;
};

struct Out0064b030 {
    char pad0[0x14];
    u32 a;
    u32 b;
};

void __stdcall Obj_ApplyNameFlags(Out0064b030 *out, Obj0064b030 *obj) {
    NameFlag0064b030 *e = g_nameFlags0064b030;
    if (e->name != 0) {
        do {
            if (NuStrICmp(obj->name, e->name) == 0) {
                out->a |= e->a;
                out->b |= e->b;
                return;
            }
            e++;
        } while (e->name != 0);
    }
}

struct Unklb1x_672_520View {
    char pad0[0x4c];
    i32 vals[8];
    f32 weights[8];
    i32 Get(i32 i);
};

struct Unklb1x_672_3b0View {
    char pad0[0x80];
    i32 v[16];
    i32 Sum();
    i32 FindNth(i32 n);
};

struct Unklb1x_672_310Inner {
    char pad0[0x2c];
    char *tbl[11];
    char pad1[0x17c - 0x58];
    u8 ids[11];
};

struct Unklb1x_672_310View {
    char pad0[4];
    Unklb1x_672_310Inner *inner;
    u32 Mask(u16 *idx, i32 sel, i32 unused, i32 mode);
};

extern "C" i32 GAMEDEMO;

extern "C" i32 Game_100PercentComplete();

i32 InCollectList_Index(i32 id, struct CollectEntry_s *list, i32 count);

extern "C" i32 Collection_Got(i32 id);

i32 FUN_00615650(i32 a, u32 mask);

struct Entry64b080 {
    char pad0[4];
    u16 id;
    char pad6[0xb];
    u8 b11;
    u16 f12;
    u32 f14;
};

struct Entlb1x00672d90 {
    char *name;
    char pad4[0xe];
    u16 f12;
};

struct Tab00672d90 {
    char pad0[0x2c];
    Entlb1x00672d90 *t[1];
};
struct Unklb1x_672_c00View;

struct Clslb1x00672d90 {
    char pad0[4];
    Tab00672d90 *p4;

    Tab00672d90 *GetTab() {
        return p4;
    }

    i32 Fn(i32 a, i32 b);
    i32 Check(Unklb1x_672_c00View *p);
    i32 Available(Entry64b080 *e);
};

i32 Clslb1x00672d90::Available(Entry64b080 *e) {
    if (GAMEDEMO) {
        if (!(e->f12 & 0x10)) {
            goto ok;
        }
        return 0;
    }
    if ((e->f12 & 0x180) && !Game_100PercentComplete()) {
        return 0;
    }
    if (e->id != 0xffff) {
        if (InCollectList_Index((i16)e->id, 0, 0) == -1) {
            goto ok;
        }
        if (!Collection_Got((i16)e->id)) {
            return 0;
        }
    }
    {
        u32 m = e->f14 & 0xc;
        if (m && !FUN_00615650(-1, m)) {
            return 0;
        }
    }
    if (e->b11 != 0xff && !FUN_00615650((i8)e->b11, 0)) {
        return 0;
    }
ok:
    return 1;
}

struct Unk6723b0View {
    char pad0[0x74];
    i32 v[15];
    i32 Sum();
    i32 FindNth(i32 n);
};

// from lb1 gameapi/unk_00671b30.cpp
i32 Unk6723b0View::FindNth(i32 n) {
    i32 count = 0;
    for (i32 i = 0; i < 15; i++) {
        if (v[i] != 0) {
            if (count == n) {
                return i;
            }
            count++;
        }
    }
    return 15;
}

// from lb1 gameapi/unk_00671b30.cpp
i32 Unk6723b0View::Sum() {
    i32 s = 0;
    for (i32 i = 0; i < 15; i++) {
        s += v[i];
    }
    return s;
}

struct Unk6723e0View {
    char pad0[0x70];
    i32 f7c;
    i32 Select(i32 arg);
};

struct Unk6723e0Player {
    char pad0[0x1fc];
    u32 flags1fc;

    u32 Bit7() const {
        return (flags1fc >> 7) & 1;
    }
};

extern "C" GameObject_s *Player[8];

// from lb1 gameapi/unk_00671b30.cpp
i32 Unk6723e0View::Select(i32 arg) {
    u32 p1 = ((Unk6723e0Player *)Player[0])->Bit7();
    Unk6723e0Player *q = (Unk6723e0Player *)Player[1];

    if (p1 && (q->flags1fc & 0x80)) {
        return arg;
    }
    if (((Unk6723e0Player *)Player[0])->Bit7()) {
        if (f7c && arg == 1) {
            return 0;
        }
        if (!f7c && arg == 0) {
            return 0;
        }
    }
    if (((Unk6723e0Player *)Player[1])->Bit7()) {
        if (f7c && arg == 0) {
            return 1;
        }
        if (!f7c && arg == 1) {
            return 1;
        }
    }
    return -1;
}

struct Unk672520View {
    char pad0[0x48];
    i32 vals[6];
    f32 weights[6];
    i32 Get(i32 i);
};

// from lb1 gameapi/unk_00671b30.cpp
i32 Unk672520View::Get(i32 i) {
    if (weights[i] == 0.0f) {
        return vals[i];
    }
    return 0xf;
}

struct Cls0064b4e0 {
    char pad0[0x40];
    i32 f40[2];
    char pad48[4];
    i32 f4c[2];
    f32 f54[2];
    f32 f5c[2];
    f32 f64[2];
    f32 f6c[2];
    f32 f74[2];
    void Fn(i32 i);
};

struct Acc00672540 {
    f32 v[2];

    Acc00672540() {
        v[0] = 1.0f;
        v[1] = 1.0f;
    }
};

extern const f32 kAcc;
extern const f32 kMax;
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern const f32 kMin;

struct Unk672490View {
    u8 pad0[0x48 - 0x0];
    i32 f48[2];
    f32 f50[2];
    u8 pad58[0x60 - 0x58];
    f32 f60[2];
    void Fn(i32 a, i32 b);
};

struct Unklb1x_672_460View {
    char pad0[0x1bc];
    f32 f1bc[1];
    i32 Check(i32 i);
};

struct Unklb1x_672_3e0Player {
    char pad0[0x1fc];
    u32 flags1fc;

    u32 Bit7() const {
        return (flags1fc >> 7) & 1;
    }
};

struct Unklb1x_672_3e0View {
    char pad0[0x7c];
    i32 f7c;
    i32 Select(i32 arg);
};

struct Unklb1x_672_490View {
    char pad0[0x4c];
    i32 f4c[2];
    f32 f54[2];
    char pad5c[0x64 - 0x5c];
    f32 f64[2];
    void Fn(i32 a, i32 b);
};

struct Clslb1x00672540 {
    char pad0[0x40];
    i32 f40[2];
    char pad48[4];
    i32 f4c[2];
    f32 f54[2];
    f32 f5c[2];
    f32 f64[2];
    f32 f6c[2];
    f32 f74[2];
    void Fn(i32 i);
};

enum MenuItemType {
    MENUITEM_HAT,
    MENUITEM_HAIR,
    MENUITEM_HEAD,
    MENUITEM_WEAPON,
    MENUITEM_SPECIAL,
    MENUITEM_ARMS,
    MENUITEM_HANDS,
    MENUITEM_CAPE,
    MENUITEM_BODY,
    MENUITEM_UNDERPANTS,
    MENUITEM_LEGS,
    MENUITEM_RANDOM,
    MENUITEM_NAME,
    MENUITEM_SWAP,
    MENUITEM_TEST,
    MENUITEM_EXIT
};
struct Unklb1x_672_870Vec;

struct CustomiserInternal {
    void FUN_lb1x00672980(Unklb1x_672_870Vec *pos, f32 value, i32 count);
    void FUN_lb1x00672870(Unklb1x_672_870Vec *pos, Unklb1x_672_870Vec *fwd, Unklb1x_672_870Vec *right, Unklb1x_672_870Vec *up);
    static char *__stdcall MenuGetItemName(MenuItemType type);
    i32 FindSetFromName(char *name);
};

extern char HubMissionActive0;
extern char HubMissionActive1;

struct Unklb1x_672_870Vec {
    f32 x, y, z, w;
};

struct __declspec(align(16)) Unk672870Al {
    f32 x, y, z, w;
};
struct nuvec_s;

struct Obj0064ba80 {
    void GetModes(i32 *a, i32 *b);
};

void Obj0064ba80::GetModes(i32 *a, i32 *b) {
    if (HubMissionActive0) {
        if (!HubMissionActive1) {
            *a = 0;
            *b = 1;
            return;
        }
    } else if (HubMissionActive1) {
        *a = 1;
        *b = 1;
        return;
    }
    *a = 0;
    *b = 2;
}

i32 Customiser_GetSlotState_005f2af0(i32 i);

i32 __stdcall Unk_NextSlotState_0064bae0(i32 i) {
    return (Customiser_GetSlotState_005f2af0(i) + 1) % 3;
}

// from lb1 gameapi/unk_00671b30.cpp
i32 CustomiserInternal::FindSetFromName(char *name) {
    if (NuStrICmp(name, "hat") == 0) {
        return 0;
    }
    if (NuStrICmp(name, "hair") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "head") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "cape") == 0) {
        return 6;
    }
    if (NuStrICmp(name, "body") == 0) {
        return 7;
    }
    if (NuStrICmp(name, "arms") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "hands") == 0) {
        return 5;
    }
    if (NuStrICmp(name, "weapon") == 0) {
        return 3;
    }
    if (NuStrICmp(name, "underpants") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "legs") == 0) {
        return 9;
    }
    return -1;
}

struct Cls0064be70 {
    struct {
        char pad[0x50];
        i32 cnt[1];
    } *p4;

    i32 Fn(i32 start, i32 cat, i32 step);
};

struct Unk672c00View {
    char pad0[0x12];
    u16 flags12;
    char pad14[0x14];
    i32 mode28;
};

struct Entry672270 {
    u16 id;
    u8 pad2[0xd - 0x2];
    u8 b0d;
    u16 f0e;
    u32 f10;
};

struct Cls00672d90 {
    Tab00672d90 *p4;

    Tab00672d90 *GetTab() {
        return p4;
    }

    i32 Fn(i32 a, i32 b);
    i32 Check(Unk672c00View *p);
    i32 Available(Entry672270 *e);
};

struct Cls0064d020 {
    char pad0[0x6c];
    f32 f6c[2];
    f32 f74[2];
    i32 f7c;
    char pad80[0xc0 - 0x80];
    i32 fc0[2];
    i32 fc8[2];
    void Fn();
};

extern u32 g_unk0093312c;
extern f32 HubBlipL[8];
extern GAMEPAD_s GamePad[64];
extern u8 MissionPacket[];

static __inline i32 Unk_Slot0064d020(i32 k, i32 solo) {
    if ((!MissionPacket[0] || !MissionPacket[1]) && solo != 0) {
        return (k + 1) % 2;
    }
    return k;
}

i32 Customiser_GetSlotState_00610300(i32 i);
extern i16 HubFreePlayModel[2];
extern u32 g_unk0095f740;

struct Cls00674230 {
    char pad0[4];

    struct {
        char pad[0x58];
        i32 cnt[11];
    } *p4;

    char pad8[0x2c - 8];
    i32 f2c[2];
    i32 f34[3];
    i32 f40[2];
    char pad48[0x4c - 0x48];
    i32 f4c[2];
    char pad54[0x6c - 0x54];
    f32 f6c[2];
    char pad74[0x188 - 0x74];
    f32 f188[2];
    void Fn(i32 i, i32 d);
};

extern u32 g_unk0095f744;
extern u32 g_unk0095f748;

struct Cls00674140 {
    char pad0[0x2c];
    i32 f2c[1];
    char pad1[0x54 - 0x30];
    f32 f54[2];
    f32 f5c[6];
    f32 f74[6];
    char pad2[0xc0 - 0x8c];
    i32 fc0[2];
    i32 fc8[1];
    void Fn(i32 i, i32 d);
};

extern u32 g_unk0095f74c;
extern u32 g_unk0095f778;

struct Cls00674010 {
    char pad0[0x4c];
    i32 f4c[2];
    char pad1[0x6c - 0x54];
    f32 f6c[2];
    char pad2[0x7c - 0x74];
    i32 f7c;
    char pad3[0xc0 - 0x80];
    i32 fc0[2];
    i32 fc8[2];

    i32 GetOption(i32 i) {
        if (f6c[i] == 0.0f) {
            return f4c[i];
        }
        return 0x10;
    }

    void Fn(i32 i);

    i32 State(i32 i) const {
        if (f6c[i] == 0.0f) {
            return f4c[i];
        }
        return 0x10;
    }
};

extern u32 g_unk0093317c;
void Unk_0060ff20(i32 i, i32 v);

struct Vec00674140 {
    char pad[0x40];
};
struct Unk00acad34;

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active;
    f32 f2c;
    u8 pad2c[0x30 - 0x2c];
    f32 position[3];
    i32 unknown_3c[5];
    i32 angle;
    i32 unknown_54[3];
};

struct Cust006130b0Obj {
    u8 *saved;
    Unk00acad34 *chars;
    i32 unknown_08[8];
    f32 f28;
    i32 f2c[2];
    u8 pad34[0x40 - 0x34];
    i32 f34;
    f32 f38[2];
    i32 f40[2];
    i32 f48;
    u8 pad58[0x88 - 0x58];
    i32 f7c;
    u8 pad8c[0xd4 - 0x8c];
    i32 fc8[2];
    f32 mtx[32];
    f32 f150[2][4];
    i32 rot[6];
    f32 f188[2];
    CustomiserRecord00acaec0 records[2];
    void *material;
    u32 buffer_start;
    u32 buffer;
    u32 buffer_end;
    u32 load_state;
    u8 pad270[0x27c - 0x270];
    f32 f27c;
    i32 f280;
    Cust006130b0Obj();
};

extern "C" Cust006130b0Obj g_obj00909c84;

extern f32 g_unklb1x0086ede8[];
extern f32 g_unklb1x00ad2a20[];

static __declspec(noinline) i32 FUN_lb1x00672b50(i32 index) {
    if (g_unklb1x00a95ff0 - g_unklb1x00ad2a20[index] < g_unklb1x0086ede8[index]) {
        return 0;
    }
    g_unklb1x00ad2a20[index] = g_unklb1x00a95ff0;
    return 1;
}

struct Unklb1x_672_c00View {
    char pad0[0x12];
    u16 flags12;
    char pad14[0x14];
    i32 mode28;
};

struct Unklb1x_672_b80World {
    char pad0[0x14];
    i32 f14;
    char pad18[0x130 - 0x18];
    char *p130;
    char pad134[0x5294 - 0x134];
    char *arr5294[1];
};

struct Unk672b80Entry {
    char pad0[4];
    char b4;
};

struct Unklb1x_672_b80View {
    char pad0[4];
    Unk672b80Entry **p4;
    i32 Exists(i32 a, i32 b);
};

struct Entlb1x00672ed0 {
    u16 w0;
    u16 w2;
    u16 w4;
    char pad6[0x3a - 6];
    u8 b3a;
};

struct Rec00672ed0 {
    char pad0[4];
    i16 s4;
    i16 s6;
    char pad8[0x12 - 8];
    u8 f12;
    char pad13[0x2c - 0x13];
};

struct Tab00672ed0 {
    char pad0[0x2c];
    Rec00672ed0 *t2c;
    Rec00672ed0 *t30;
    Rec00672ed0 *t34;
};

struct Cd00672ed0 {
    char pad0[0x16];
    i16 s16;
    char pad18[0x48 - 0x18];
};

struct Clslb1x00672ed0 {
    char pad0[4];
    Tab00672ed0 *p4;
    i32 Fn(i32 x);
};

struct Clslb1x00672e50 {
    char pad0[4];

    struct {
        char pad[0x58];
        i32 cnt[1];
    } *p4;

    i32 Fn(i32 start, i32 cat, i32 step);
};

struct Mtxlb1x00672f60 {
    f32 m[16];
    void FUN_lb1x00672f60();
};

#include <stdlib.h>

struct Slotlb1x00672f80 {
    char pad0[0x1bc];
    f32 timer;
    f32 pos[4];
    f32 tgt[4];
    i32 pad24;
    i32 val;
};

struct Clslb1x00672f80 {
    char pad0[0x150];
    f32 f150[4][4];
    char pad190[0x1bc - 0x190];
    void Fn(f32 dt, i32 i);
};

struct Clslb1x00674140 {
    char pad0[0x2c];
    i32 f2c[1];
    char pad1[0x54 - 0x30];
    f32 f54[2];
    f32 f5c[6];
    f32 f74[6];
    char pad2[0xc0 - 0x8c];
    i32 fc0[2];
    i32 fc8[1];
    void Fn(i32 i, i32 d);
};

struct Entlb1x00673ef0 {
    char pad0[0x3a];
    u8 b3a;
};

struct Clslb1x00673ef0 {
    char pad0[4];

    struct {
        char pad[0x58];
        i32 cnt[11];
    } *p4;

    char pad8[0x7c - 8];
    i32 f7c;
    char pad80[0x188 - 0x80];
    f32 f188[1];
    void RandomizeCharacter(i32 i);
};

struct Slotlb1x00673130 {
    i32 f190;
    char pad4[0x10 - 4];
    nuvec_s v1a0;
    char pad1c[4];
    u16 f1b0;
    char pad22[0x2c - 0x22];
    f32 timer;
    f32 pos[4];
    f32 tgt[4];
    i32 yaw;
    i32 val;
    char pad58[0x60 - 0x58];
};

struct Clslb1x00673370 {
    char pad0[4];

    struct {
        char pad[0x58];
        i32 cnt[11];
    } *p4;

    char pad8[0x80 - 8];
    i32 f80[13];
    i32 fb4;
    i32 fb8;
    i32 fbc;
    i32 fc0;
    i32 fc4;
    i32 fc8;
    i32 fcc;
    char padd0[0x190 - 0xd0];
    Slotlb1x00673130 slots[2];
    void FUN_lb1x00673130(i32 a, i32 b);
    void Fn();
};

struct Pllb1x00673130 {
    char pad0[0x58];
    u16 a58;
    u16 a5a;
    nuvec_s pos;
    char pad68[0x15b0 - 0x68];
    i16 f15b0;
};

typedef struct numtx_s numtx_s;

struct Itemlb1x00673420 {
    char pad0[0x12];
    u8 bits0 : 6;
    u8 none : 1;
    u8 bit7 : 1;
    char pad13[0x2c - 0x13];
};

struct Tab00673420 {
    char pad[0x2c];
    Itemlb1x00673420 *tab[11];
};

struct Clslb1x00673420 {
    char pad0[4];
    Tab00673420 *p4;
    char *MenuGetItemName(i32 type);
    void MenuDrawItem(nuvec_s *pos, f32 scale, i32 type, i32 pl);
};

struct Clslb1x00673610 {
    char pad0[4];
    char *p4;
    char pad8[0x18 - 8];
    f32 f18[2];
    char pad20[0x28 - 0x20];
    f32 f28;
    i32 f2c[2];
    char pad34[0x7c - 0x34];
    i32 f7c;
    char pad80[0xc0 - 0x80];
    i32 fc0[2];
    i32 fc8[2];
    void MenuDrawNames();
};

struct Clslb1x00673be0 {
    char pad0[0x48];
    i32 f48;
    char pad4c[0x64 - 0x4c];
    f32 f64[2];
    char pad6c[0x80 - 0x6c];
    i32 f80[16];
    void Fn(i32 a);
};

struct Clslb1x00674010 {
    char pad0[0x4c];
    i32 f4c[2];
    char pad1[0x6c - 0x54];
    f32 f6c[2];
    char pad2[0x7c - 0x74];
    i32 f7c;
    char pad3[0xc0 - 0x80];
    i32 fc0[2];
    i32 fc8[2];

    i32 GetOption(i32 i) {
        if (f6c[i] == 0.0f) {
            return f4c[i];
        }
        return 0x10;
    }

    void FUN_lb1x00672490(i32 a, i32 b);
    void Fn(i32 i);

    i32 State(i32 i) const {
        if (f6c[i] == 0.0f) {
            return f4c[i];
        }
        return 0x10;
    }
};

struct Clslb1x00674230 {
    char pad0[4];

    struct {
        char pad[0x58];
        i32 cnt[11];
    } *p4;

    char pad8[0x2c - 8];
    i32 f2c[2];
    i32 f34[3];
    i32 f40[2];
    char pad48[0x4c - 0x48];
    i32 f4c[2];
    char pad54[0x6c - 0x54];
    f32 f6c[2];
    char pad74[0x188 - 0x74];
    f32 f188[2];
    void Fn(i32 i, i32 d);
};

struct Clslb1x00674420 {
    char pad0[0x6c];
    f32 f6c[2];
    f32 f74[2];
    i32 f7c;
    char pad80[0xc0 - 0x80];
    i32 fc0[2];
    i32 fc8[2];
    void Fn();
};

struct Pllb1x00674610 {
    char pad0[8];
    char anim[0x58 - 8];
    u16 a58;
    u16 a5a;
    f32 pos[3];
    f32 vel[3];
    char pad74[0x98c - 0x74];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    i16 f9d0;
    char pad9d2[0x15b0 - 0x9d2];
    i16 f15b0;
};

struct Slotlb1x00674610 {
    char pad0[0x190];
    i32 f190;
    char pad194[0x1a0 - 0x194];
    f32 v1a0[4];
    i32 f1b0;
    i32 f1b4;
    f32 f1b8;
};

struct Clslb1x00674610 {
    char pad0[4];
    char *p4;
    char pad8[0xc0 - 8];
    i32 fc0[2];
    char padc8[0x150 - 0xc8];
    f32 v150[2][4];
    void FUN_lb1x00673130(i32 a, i32 b);
    void Fn(i32 a);
};

void Unk_InlineUser_0064abc0(f32 *v) {
    NuMtxSetDiagInline(v + 16, v);
}
