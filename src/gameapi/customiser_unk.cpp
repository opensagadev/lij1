// gameapi/customiser_unk.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nuvec.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk009361f0 = -1;
i32 g_unk00936514 = -1;
i32 g_unk00936518 = -1;
i32 g_unk0093651c = -1;

struct nuvec_s;

extern "C" void PlaySfx(char *name, nuvec_s *position);

extern "C" void Hub_ClearStats(void);

void Text_FillInExtendedSaveInfo();

extern i32 TriggerAutoSave(void);
struct menu_s;

extern "C" menu_s *NewMenu(i32 a, i32 b, i32 c);
struct TIMER_s;

extern "C" void MenuRememberCursor(GAMEMENU_s *menu);

void MenuReset(void);

extern "C" void ResetTimer(TIMER_s *timer, float time);
extern GAMEMENU_s GameMenu[10];
extern i32 GameMenuLevel;
extern TIMER_s JoinInTimer; // customiser timer
extern u8 g_unk00acc8b8;
extern f32 g_unk00acc8d8;
extern i32 g_unk009366a4;
extern "C" i32 GAMEDEMO;
extern i32 g_unk00936690;
struct WORLDINFO_s;

class Customiser {
  public:
    static void Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end, i32 first_character, i32 second_character,
                          i32 (*weapon_from_name)(char *));
    static i32 HasChangedSinceSave();
    static void MenuEnd();
    static void MenuSaveAndExit();
    static void LoadAll(WORLDINFO_s *world);
    static void Draw3D();
};

struct PC_GEOMETRY_BASIS_VECTOR {
    f32 x, y, z, w;
    PC_GEOMETRY_BASIS_VECTOR(const NUVEC4 &vector);
};

struct Unk_lb1x0060fdd0_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
};

struct Unk_lb1x0060fde0_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    Unk_lb1x0060fde0_s(const Unk_lb1x0060fde0_s &v);
};

struct Unk_lb1x0060fe40_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 *Get();
};

struct Unk_lb1x0060fe50_s {
    u8 unk_00[0x48];
    i32 value; // 0x48
    i32 Get();
};

struct Unk_lb1x0060fe60_s {
    u8 unk_00[0x48];
    i32 value; // 0x48
    void Set(i32 v);
};

struct Unk_lb1x0060fe70_s {
    u8 unk_00[0x7c];
    i32 value; // 0x7c
    i32 Get();
};

struct Unk_lb1x0060fe80_s {
    Unk_lb1x0060fe80_s *Get();
};

struct PlayerView005f2af0 {
    char pad0[0x1fc];
    u8 flags_1fc; // 0x1fc, 0x80 = active
    char pad1fd[0x15b0 - 0x1fd];
    i16 id;
};

extern i32 g_unk_936664[];
extern i32 g_unk_936688[];

struct Unk_005f2970_s {
    Unk_005f2970_s *Get();
};

Unk_005f2970_s *Unk_005f2970_s::Get() {
    return this;
}

struct Unk_005f2980_s {
    Unk_005f2980_s *Get();
};

Unk_005f2980_s *Unk_005f2980_s::Get() {
    return this;
}

struct Unk_005f2a20_s {
    u8 unk_00[0xc0];
    i32 value; // 0xc0
    i32 Get();
};

i32 Unk_005f2a20_s::Get() {
    return value;
}

struct Unk_005f2a30_s {
    u8 unk_00[0x44];
    i32 value; // 0x44
    void Set(i32 v);
};

void Unk_005f2a30_s::Set(i32 v) {
    value = v;
}

struct Unk_005f2a40_s {
    u8 unk_00[0x70];
    i32 value; // 0x70
    i32 Get();
};

i32 Unk_005f2a40_s::Get() {
    return value;
}

struct Unk_005f2a50_s {
    Unk_005f2a50_s *Get();
};

Unk_005f2a50_s *Unk_005f2a50_s::Get() {
    return this;
}

extern u8 HubMissionActive0;
extern u8 HubMissionActive1;

i32 FUN_005f2a60(void) {
    if (HubMissionActive0 && HubMissionActive1) {
        return 1;
    }
    return 0;
}

void Unk_InlineUser_005f2540(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

f32 Unk_InlineUser_005f25e0(f32 *v) {
    return NuVecMagInline(v);
}

static void NuMtxCopyInline_005f2670(f32 *dst, f32 *src) {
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

void Unk_InlineUser_005f2670(f32 *dst, f32 *src) {
    NuMtxCopyInline_005f2670(dst, src);
}

// The last column is taken as 0, 0, 0, 1.
static void NuMtxMulInline(f32 *dst, f32 *a, f32 *b) {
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

static void NuMtxSetTranslationInline(f32 *m, f32 *v) {
    NuVec4Copy(&m[12], v);
    m[15] = 1.0f;
}

void Unk_InlineUser_005f26d0(f32 *m, f32 *v) {
    NuMtxSetTranslationInline(m, v);
}

i32 Unk_005f2a80(void) {
    return g_unk00936514;
}

extern i32 g_unk00accd1c;

void Unk_005f2a90(i32 value) {
    g_unk00accd1c = value;
}

i32 Unk_005f2aa0(void) {
    return g_unk00accd1c;
}

extern i32 g_unk00936598;

void Unk_005f2ab0(i32 value) {
    g_unk00936598 = value;
}

i32 Unk_005f2ac0(void) {
    return g_unk00936598;
}

void Unk_005f2ad0(i32 i, i32 v) {
    g_unk_936688[i] = 0;
    g_unk_936664[i] = v;
}

extern "C" i32 NuWindowsConfigValues[19];

// from lb1 legogame/pc/windows.cpp
i32 Customiser_GetSlotState_005f2af0(i32 index) {
    return NuWindowsConfigValues[index];
}

struct CustomiserOwnerView {
    u8 pad0[0x2ad4 - 0x0];
    i32 *table;
};

struct CustomiserChars {
    u8 pad0[0x78 - 0x0];
    i16 id_a;
    i16 id_b;
};

extern CustomiserChars *g_unk00936660;
extern i32 g_unk00995620;

// from lb1 gameapi/customiser_unk.cpp
i32 CustomiserEntryLoaded(CustomiserOwnerView *o) {
    if (g_unk00995620 == 0 && g_unk00936518 > -1 && o != NULL && o->table != NULL && o->table[g_unk00936518] != 0) {
        return 1;
    }
    return 0;
}

extern "C" u8 *g_obj00909c84;
extern u8 *g_unk00909c80;

// from lb1 gameapi/customiser_unk.cpp
u8 *Unk_005f2b40(i32 idx, i32 saved) {
    if (saved) {
        return (u8 *)((i32(*)[14])g_obj00909c84 + idx);
    }
    return (u8 *)((i32(*)[14])g_unk00909c80 + idx);
}

struct CamObjlb1x005f2b70 {
    char pad0[8];
    f32 *pos;
};

struct CamWorld00611d20 {
    u8 pad0[0x2ad4 - 0x0];
    CamObjlb1x005f2b70 **table;
};

struct Entlb1x00610ce0 {
    i32 v;
    char padA[0x10];
    i32 w;
    char padB[12];
};

struct World00610ce0 {
    char pad0[0x5294];
    Entlb1x00610ce0 *tbl[1];
};

struct Obj00672ad0 {
    void GetModes(i32 *a, i32 *b);
};

extern i32 g_unk009366d0;
extern nuvec_s g_unk00936724[2];
extern f32 g_unk009367b0;
extern f32 g_unk009367b4;
extern f32 g_unk009367b8;
extern f32 g_unk009367bc;
extern f32 g_unk009367c0;
extern i32 g_unk00accd54;
extern u8 HubMissionActive0;

struct V4_005f2b70 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f2b70(nuvec_s *position, nuvec_s *target) {
    __declspec(align(16)) nuvec_s look;
    __declspec(align(16)) nuvec_s cur;
    i32 mode_a = 0;
    i32 mode_b = 0;
    if (g_unk0093651c >= 0) {
        f32 *p = ((CamWorld00611d20 *)(World00610ce0 *)WORLD)->table[g_unk0093651c]->pos;
        cur.x = p[0];
        cur.y = p[1];
        cur.z = p[2];
        cur.y = cur.y + g_unk009367c0;
        ((Obj00672ad0 *)&g_unk00936660)->GetModes(&mode_a, &mode_b);
        look.x = g_unk00936724[0].x;
        look.y = g_unk00936724[0].y;
        look.z = g_unk00936724[0].z;
        NuVecAddInline(&look.x, &g_unk00936724[1].x, &look.x);
        NuVecScaleInline(&look.x, &look.x, 0.5f);
        look.y = look.y + g_unk009367bc;
        if (mode_b == 1 && g_unk00accd54 == 0) {
            i32 idx = g_unk009366d0;
            if (HubMissionActive0 == 0) {
                idx = (idx + 1) % 2;
            }
            look.x = g_unk00936724[idx].x;
            look.z = g_unk00936724[idx].z;
            V4_005f2b70 diff;
            V4_005f2b70 step;
            NuVecSubInline(&diff.x, &look.x, &cur.x);
            NuVecScaleInline(&step.x, &diff.x, g_unk009367b8);
            cur.x = cur.x + step.x;
            cur.y = cur.y + step.y;
            cur.z = cur.z + step.z;
        } else {
            V4_005f2b70 diff;
            V4_005f2b70 step;
            NuVecSubInline(&step.x, &look.x, &cur.x);
            NuVecScaleInline(&diff.x, &step.x, g_unk009367b4);
            cur.x = cur.x + diff.x;
            cur.y = cur.y + diff.y;
            cur.z = cur.z + diff.z;
        }
        cur.x = cur.x + NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 9.321f) / (f64)9.321f * 65536.0)) * (g_unk009367b0 * 0.5 * 0.1f);
        cur.y = cur.y + NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 5.792f) / (f64)5.792f * 65536.0)) * (g_unk009367b0 * 0.5 * 0.05f);
        cur.z = cur.z + NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 7.183f) / (f64)7.183f * 65536.0)) * (g_unk009367b0 * 0.5 * 0.05f);
        *position = cur;
        *target = look;
    }
}

extern "C" u8 *g_obj00909c84;
extern u8 *g_unk00909c80;

// from lb1 gameapi/customiser_unk.cpp
i32 Customiser::HasChangedSinceSave() {
    u8 *saved = g_obj00909c84;
    u8 *cur = g_unk00909c80;
    i32 changed = 0;
    if (memcmp(cur, saved, 0x70) != 0 || memcmp(cur + 0x14, saved + 0x14, 0x20) != 0) {
        changed = 1;
    }
    if (changed == 0 && cur[0x34] != saved[0x34]) {
        changed = 1;
    }
    if (changed == 0 && cur[0x6c] != saved[0x6c]) {
        changed = 1;
    }
    return changed;
}

struct CustomiserInternal005f3070 {
    void FUN_0064c0f0();
    void FUN_0064b430(i32 a, i32 b);
};

// from lb1 gameapi/customiser_unk.cpp
void Unk_005f3070(void) {
    CustomiserInternal005f3070 *customiser = (CustomiserInternal005f3070 *)&g_unk00936660;
    customiser->FUN_0064c0f0();
    customiser->FUN_0064b430(0, 0);
    customiser->FUN_0064b430(1, 0);
    g_unk009366a4 = 1;
}

struct Clslb1x00673370 {
    void Fn();
};

struct Unklb1x_672_490View {
    void Fn(i32 a, i32 b);
};
struct Custlb1x006130b0Obj;

void Unk_005f30b0(void) {
}

struct CustomiserInternal005f30c0 {
    i32 FUN_0064b4c0(i32 i);
    void MenuDrawNames();
};

extern "C" i32 MenuStopDraw;
extern u8 HubMissionActive0;
extern u8 HubMissionActive1;
extern i16 HubFreePlayModel[2];
extern f32 MissionDropInAlpha;
extern f32 MissionPlayerIconSize;
extern "C" f32 STATSPOSY;
extern f32 ICONX;
extern i16 tBACK;
extern i16 g_unk009c526c;
extern i16 g_unk009c58ac;
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g, i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);

void FUN_005f30c0(void) {
    i32 accept[2] = {1, 1};
    i32 back[2] = {1, 1};
    i32 i;
    if (MenuStopDraw == 0) {
        for (i = 0; i < 2; i++) {
            f32 alpha = (&HubMissionActive0)[i] ? 1.0f : MissionDropInAlpha;
            DrawCharIcon(HubFreePlayModel[i], (f32)(i != 0 ? 1 : -1) * ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, g_unk009361f0, alpha,
                         alpha, 1, NULL);
            i32 state = ((CustomiserInternal005f30c0 *)&g_unk00936660)->FUN_0064b4c0(i);
            back[i] &= state != 0xf;
            accept[i] &= (g_unk_936664[0] == 0) & (state >= 10) & back[i];
        }
        DrawPlayerIconPrompts(HubMissionActive0, accept[0] ? g_unk009c526c : -1, 1.0f, -1, back[0] ? tBACK : -1, -1, g_unk009c58ac,
                              HubMissionActive1, accept[1] ? g_unk009c526c : -1, 1.0f, -1, back[0] ? tBACK : -1, -1, g_unk009c58ac);
        ((CustomiserInternal005f30c0 *)&g_unk00936660)->MenuDrawNames();
    }
}

void Customiser::MenuEnd() {
    g_unk00acc8b8 = 1;
    g_unk00acc8d8 = 0.6f;
    MenuRememberCursor(&GameMenu[GameMenuLevel]);
    MenuReset();
    ResetTimer(&JoinInTimer, 0.0f);
    g_unk009366a4 = 0;
}

extern "C" f32 g_unk0093b7d0[16];

struct __declspec(align(16)) Vec4_5f28e0 {
    f32 x, y, z, w;

    Vec4_5f28e0() {
    }

    Vec4_5f28e0(const nuvec_s &v);
    f32 Length() const;
    Vec4_5f28e0 operator-(const Vec4_5f28e0 &o) const;
};

f32 Vec4_5f28e0::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

struct VuVec_5f28b0 : VuVec {
    VuVec_5f28b0(const nuvec_s &v);
};

VuVec_5f28b0::VuVec_5f28b0(const nuvec_s &v) : VuVec(v.x, v.y, v.z, 1.0f) {
}

struct Vec3Add_5f2910 {
    float x, y, z;
    Vec3Add_5f2910 *Add(const Vec3Add_5f2910 *o);
};

Vec3Add_5f2910 *Vec3Add_5f2910::Add(const Vec3Add_5f2910 *o) {
    x = o->x + x;
    y = o->y + y;
    z = o->z + z;
    return this;
}

struct __declspec(align(16)) VuVec_5f2940 {
    f32 x, y, z, w;
    VuVec_5f2940 operator-(const VuVec_5f2940 &o) const;
};

VuVec_5f2940 VuVec_5f2940::operator-(const VuVec_5f2940 &o) const {
    VuVec_5f2940 r;
    r.x = x - o.x;
    r.y = y - o.y;
    r.z = z - o.z;
    return r;
}

struct __declspec(align(16)) VuMtx_5f2990 {
    f32 m[16];

    VuMtx_5f2990() {
    }

    VuMtx_5f2990(const numtx_s &o);
    VuMtx_5f2990 &operator=(const VuMtx_5f2990 &o);
    VuMtx_5f2990 &operator*=(const VuMtx_5f2990 &o);
    VuMtx_5f2990 operator*(const VuMtx_5f2990 &o) const;
};

VuMtx_5f2990::VuMtx_5f2990(const numtx_s &o) {
    NuMtxCopyInline_005f2670(m, (f32 *)&o);
}

VuMtx_5f2990 &VuMtx_5f2990::operator=(const VuMtx_5f2990 &o) {
    NuMtxCopyInline(m, (f32 *)o.m);
    return *this;
}

VuMtx_5f2990 &VuMtx_5f2990::operator*=(const VuMtx_5f2990 &o) {
    NuMtxMulInline(m, m, (f32 *)o.m);
    return *this;
}

VuMtx_5f2990 VuMtx_5f2990::operator*(const VuMtx_5f2990 &o) const {
    VuMtx_5f2990 r;
    NuMtxMulInline(r.m, (f32 *)m, (f32 *)o.m);
    return r;
}

VuVec_5f2940 operator*(f32 scale, const VuVec_5f2940 &v) {
    VuVec_5f2940 r;
    r.x = v.x * scale;
    r.y = v.y * scale;
    r.z = v.z * scale;
    return r;
}

struct Mtx005f32a0 {
    f32 m[16];
    void Unk_005f32a0();
};

void Mtx005f32a0::Unk_005f32a0() {
    NuMtxCopyInline(m, g_unk0093b7d0);
}

struct Customiser005f32b0 {
    u8 pad0[0x24];
    f32 f24;
    i32 f28;
    i32 f2c;
    u8 pad30[0x3c - 0x30];
    i32 f3c;
    i32 f40;
    i32 f44;
    u8 pad48[0x70 - 0x48];
    i32 f70;
    u8 pad74[0xb0 - 0x74];
    i32 fb0;
    i32 fb4;
    i32 fb8;
    i32 fbc;
    i32 fc0;
    Customiser005f32b0 *Init();
    void FUN_0064b430(i32 a, i32 b);
};

// from lb1 gameapi/customiser_unk.cpp
Customiser005f32b0 *Customiser005f32b0::Init() {
    fc0 = 1;
    fbc = 0;
    fb8 = 0;
    fb4 = 0;
    fb0 = 0;
    f44 = 0;
    FUN_0064b430(0, 0xe);
    FUN_0064b430(1, 0xe);
    f70 = 0;
    f24 = 0.0f;
    f40 = 0;
    f3c = 0;
    f2c = 0;
    f28 = 0;
    return this;
}

struct CustomItem005f3320 {
    char *name; // 0x00
    u8 pad4[0x28 - 0x4];
};

struct CustomTables005f3320 {
    u8 pad0[0x34];
    CustomItem005f3320 *items; // 0x34
};

extern nuvec_s g_unk00936724[2];

nuvec_s *Unk_005f3310(i32 index) {
    return &g_unk00936724[index];
}

struct CharData005f3320 {
    u8 pad0[6];
    u16 item; // 0x06
    u8 pad8[0x38 - 0x8];
};

extern u8 *g_unk00909c80;
extern CustomiserChars *g_unk00936660;
struct PLAYERITEMTYPE_s;
i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

PLAYERITEMTYPE_s *FUN_005f3320(i32 id) {
    CustomItem005f3320 *item = &((CustomTables005f3320 *)g_unk00936660)->items[((CharData005f3320 *)g_unk00909c80)[id].item];
    if (item == NULL) {
        return NULL;
    }
    u16 ix = PlayerItemType_FindIXFromName(item->name);
    return PlayerItemType_FindFromIx((i16)ix);
}

struct NuVecAng_s;
struct CustomPieceAnim;
struct Out00672220;
struct Obj00672220;

struct CustomPiece005f3370 {
    char *name;
    i16 character_id;
    i16 icon_character_id;
    i16 weapon_model;
    i16 part_slots[3];
    i8 bonus_group;
    i8 variant;
    u16 flags;
    u32 name_flags_a;
    u32 name_flags_b;
    u8 pad1c[0x28 - 0x1c];
};

NUFPAR *NuFParCreate(char *filename);
int NuFParGetLine(NUFPAR *parser);
int NuFParGetWord(NUFPAR *parser);

struct CustomSet00936520 {
    const char *name;
    i32 f4;
    const char *scene_path;
};

CustomSet00936520 g_unk00936520[10] = {{"hat", 130817, "chars\\weirdo\\all\\hat_all.gsc"},
                                       {"hair", 130817, "chars\\weirdo\\all\\hair_all.gsc"},
                                       {"head", 65281, "chars\\weirdo\\all\\head_all.gsc"},
                                       {NULL, 65280},
                                       {"arm", 66048},
                                       {"hand", 1024},
                                       {"cape", 0x20300},
                                       {"body", 0x30100},
                                       {"under_pants", 67072},
                                       {"leg", 0x20500}};
i32 g_unk00936598 = 1;
nuvec_s g_unk009365a0 = {0.21f, 0.0f, 0.0f};
nuvec_s g_unk009365ac = {0.21f, 0.0f, 0.0f};
f32 g_unk009367b0 = 0.6f;
f32 g_unk009367b4 = 0.2f;
f32 g_unk009367b8 = 0.48f;
f32 g_unk009367bc = 0.13f;
f32 g_unk009367c0 = -0.4f;
f32 g_unk009367c4 = 0.1f;

i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

struct Customiser005f3370 { // size 0xe00
    CustomSet00936520 *categories[10];
    CustomPiece005f3370 *piece_sets[10];
    i32 piece_counts[10];
    i16 character_ids[2]; // 0x78
    char pad7c[0x15c - 0x7c];
    i8 locator_indices[12]; // 0x15c
    i8 layer_indices[12];   // 0x168
    char pad174[0xd60 - 0x174];
    i16 default_pieces[2][10]; // 0xd60
    f32 x_offsets[10];
    f32 y_offsets[10];
    f32 z_offsets[10];
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

struct CustomiserInternal_5f3370 {
    i32 FindSetFromName(char *name);
    void Vec_SetRandomZ(NuVecAng_s *v);
    void UpdateCustomPieceAnim(CustomPieceAnim *anim, u16 minimum, u16 maximum);
    void Obj_ApplyNameFlags(Out00672220 *out, Obj00672220 *obj);
};

// from lb1 gameapi/customiser_unk.cpp
void Customiser::Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end, i32 first_character, i32 second_character,
                           i32 (*weapon_from_name)(char *)) {
    NUFPAR *parser;
    i32 category;
    i32 index;
    i32 locators[10];
    i32 layers[10];
    f32 x_offsets[10];
    f32 y_offsets[10];
    f32 z_offsets[10];
    u8 categories[440];
    CustomPiece005f3370 pieces[440];
    char *names;
    i32 count;

    if (first_character == -1 && second_character == -1) {
        return;
    }
    if (g_unk00936660 != NULL) {
        return;
    }
    parser = NuFParCreate(filename);
    if (parser == NULL) {
        return;
    }

    for (i32 i = 0; i < 10; i++) {
        locators[i] = -1;
        layers[i] = -1;
        x_offsets[i] = 0.0f;
        y_offsets[i] = 0.0f;
        z_offsets[i] = 0.0f;
    }
    memset(pieces, 0, sizeof(pieces));
    count = 0;
    names = buffer->char_ptr;
    while (count < 440) {
        if (NuFParGetLine(parser) == 0) {
            break;
        }
        if (NuFParGetWord(parser) == 0) {
            break;
        }
        category = ((CustomiserInternal_5f3370 *)&g_unk00936660)->FindSetFromName(parser->word_buf);
        if (category != -1 && NuFParGetWord(parser) != 0) {
            CustomPiece005f3370 *piece = &pieces[count];
            categories[count] = category;
            piece->name = names;
            piece->weapon_model = -1;
            piece->character_id = -1;
            piece->icon_character_id = -1;
            piece->part_slots[0] = -1;
            piece->part_slots[1] = -1;
            piece->part_slots[2] = -1;
            piece->bonus_group = -1;
            piece->variant = -1;
            piece->flags = 0;
            piece->name_flags_a = 0;
            piece->name_flags_b = 0;
            NuStrCpy(names, parser->word_buf);
            names += NuStrLen(parser->word_buf) + 1;
            NuStrLen(parser->word_buf);
            if (g_unk00936520[category].name == NULL && weapon_from_name != NULL) {
                piece->weapon_model = weapon_from_name(piece->name);
            }
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "from") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        piece->character_id = CharIDFromName(parser->word_buf);
                    }
                } else if (NuStrICmp(parser->word_buf, "icon_from") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        piece->icon_character_id = CharIDFromName(parser->word_buf);
                    }
                } else if (NuStrICmp(parser->word_buf, "from_variant") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        piece->variant = CharVariant_Find(parser->word_buf);
                    }
                } else if (NuStrICmp(parser->word_buf, "no_hat") == 0) {
                    piece->flags |= 1;
                } else if (NuStrICmp(parser->word_buf, "hat_off") == 0) {
                    piece->flags |= 0x20;
                } else if (NuStrICmp(parser->word_buf, "cape_off") == 0) {
                    piece->flags |= 0x40;
                } else if (NuStrICmp(parser->word_buf, "helmet") == 0) {
                    piece->flags |= 2;
                } else if (NuStrICmp(parser->word_buf, "big_head") == 0) {
                    piece->flags |= 4;
                } else if (NuStrICmp(parser->word_buf, "big_hat") == 0) {
                    piece->flags |= 8;
                } else if (NuStrICmp(parser->word_buf, "not_demo") == 0) {
                    piece->flags |= 0x10;
                } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        i32 side = NuAToI(parser->word_buf);
                        if (side == 1) {
                            piece->flags |= 0x80;
                        } else if (side == 2) {
                            piece->flags |= 0x100;
                        }
                    }
                } else if (NuStrICmp(parser->word_buf, "default") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        i32 side = NuAToI(parser->word_buf);
                        if (side == 1) {
                            piece->flags |= 0x200;
                        } else if (side == 2) {
                            piece->flags |= 0x400;
                        }
                    }
                } else {
                    ((CustomiserInternal_5f3370 *)&g_unk00936660)->Obj_ApplyNameFlags((Out00672220 *)piece, (Obj00672220 *)parser);
                }
            }
            count++;
        } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
            if (NuFParGetWord(parser) != 0) {
                category = ((CustomiserInternal_5f3370 *)&g_unk00936660)->FindSetFromName(parser->word_buf);
                if (category != -1) {
                    locators[category] = NuFParGetInt(parser);
                    if (locators[category] < 0 || locators[category] >= 20) {
                        locators[category] = -1;
                    }
                    while (NuFParGetWord(parser) != 0) {
                        if (NuStrICmp(parser->word_buf, "xoffset") == 0) {
                            x_offsets[category] = NuFParGetFloat(parser);
                        } else if (NuStrICmp(parser->word_buf, "yoffset") == 0) {
                            y_offsets[category] = NuFParGetFloat(parser);
                        } else if (NuStrICmp(parser->word_buf, "zoffset") == 0) {
                            z_offsets[category] = NuFParGetFloat(parser);
                        }
                    }
                }
            }
        } else if (NuStrICmp(parser->word_buf, "layer") == 0) {
            if (NuFParGetWord(parser) != 0) {
                category = ((CustomiserInternal_5f3370 *)&g_unk00936660)->FindSetFromName(parser->word_buf);
                if (category != -1) {
                    layers[category] = NuFParGetInt(parser);
                    if (layers[category] < 0 || layers[category] >= 32) {
                        layers[category] = -1;
                    }
                }
            }
        }
    }
    NuFParDestroy(parser);
    if (count > 0) {
        Customiser005f3370 *customiser;
        buffer->addr = ((u32)names + 3) & ~3u;
        customiser = (Customiser005f3370 *)buffer->void_ptr;
        memset(customiser, 0, sizeof(*customiser));
        buffer->addr = (buffer->addr + sizeof(*customiser) + 3) & ~3u;
        customiser->character_ids[0] = first_character;
        customiser->character_ids[1] = second_character;
        for (category = 0; category < 10; category++) {
            CustomPiece005f3370 *output;
            customiser->categories[category] = &g_unk00936520[category];
            customiser->piece_sets[category] = (CustomPiece005f3370 *)buffer->void_ptr;
            customiser->piece_counts[category] = 0;
            customiser->locator_indices[category] = locators[category];
            customiser->layer_indices[category] = layers[category];
            customiser->x_offsets[category] = x_offsets[category];
            customiser->y_offsets[category] = y_offsets[category];
            customiser->z_offsets[category] = z_offsets[category];
            output = customiser->piece_sets[category];
            for (index = 0; index < count; index++) {
                if (categories[index] == category) {
                    PCByteCopy(output, &pieces[index], sizeof(*output));
                    customiser->piece_counts[category]++;
                    output++;
                }
            }
            if (customiser->piece_counts[category] > 0) {
                buffer->addr = ((u32)output + 3) & ~3u;
            }
        }
        for (category = 0; category < 10; category++) {
            i32 second_found = 0;
            i32 first_found = 0;
            for (index = 0; index < customiser->piece_counts[category]; index++) {
                if (first_found && second_found) {
                    break;
                }
                if (customiser->piece_sets[category][index].flags & 0x200) {
                    customiser->default_pieces[0][category] = index;
                    first_found = 1;
                }
                if (customiser->piece_sets[category][index].flags & 0x400) {
                    customiser->default_pieces[1][category] = index;
                    second_found = 1;
                }
            }
        }
        g_unk00936660 = (CustomiserChars *)customiser;
    }
}

namespace CustomiserMenu {
    struct Head {
        u8 *saved;
        CustomiserChars *chars;
    };

    extern "C" Head g_obj0093665c;
} // namespace CustomiserMenu

struct Item005f3bf0 {
    i32 id;
    u32 flags;
    char pad[0x28 - 8];
};

struct Itemlb1x005f3bf0 {
    i32 id;
    u32 flags;
    char pad[0x28 - 8];
};

struct CData00610c80 {
    char pad0[0x10];
    Itemlb1x005f3bf0 *items;
    char pad1[0x48 - 0x14];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

struct Chars00610300 {
    u8 gap0[0x78 - 0x0];
    i16 ids[2];
};

// from lb1 gameapi/customiser_unk.cpp
void Customiser_ClearFlags_005f3bf0(i32 keep) {
    if (CustomiserMenu::g_obj0093665c.chars != NULL) {
        for (i32 k = 0; k < 2; k++) {
            Item005f3bf0 *it =
                (Item005f3bf0 *)((CData00610c80 *)CDataList)[((Chars00610300 *)CustomiserMenu::g_obj0093665c.chars)->ids[k]].items;
            if (it != NULL && it->id != 0) {
                do {
                    if (keep == 0) {
                        it->flags &= ~0x400;
                    }
                    it++;
                } while (it->id != 0);
            }
        }
    }
}

struct CustSlotMtlList611070 {
    char pad0[0xc];
    void **arr;
};

struct CustSlotHolder611070 {
    char pad0[4];
    CustSlotMtlList611070 *list;
};

struct CustSlot611070 {
    i32 ptr0;
    char pad4[0xc];
    i16 v10;
    char pad12[2];
    i32 p14;
    char pad18[4];
    i32 idx1c;
    struct CustSlotHolder611070 *h20;
};

struct CustCategory005f3c50 {
    char *name;      // 0x00
    u8 uses_special; // 0x04
    i8 material_tag; // 0x05
    i16 pad6;
    char *scene_file; // 0x08
};

struct CustPiece005f3c50 { // size 0x28
    char *name;            // 0x00
    u8 pad4[0x12 - 0x4];
    u8 flags; // 0x12
    u8 pad13[0x28 - 0x13];
};

struct CustTables005f3c50 {
    CustCategory005f3c50 *cats[10]; // 0x00
    CustPiece005f3c50 *sets[10];    // 0x28
    i32 counts[10];                 // 0x50
    i16 id_a;                       // 0x78
    i16 id_b;                       // 0x7a
};

struct CustMaterial005f3c50 {
    u8 pad0[0x74];
    i16 tex_id; // 0x74
    u8 pad76[0x9a - 0x76];
    u8 tag; // 0x9a
};

struct CustMaterials005f3c50 {
    u8 pad0[0xc];
    CustMaterial005f3c50 **materials; // 0x0c
    i32 material_count;               // 0x10
};

struct CustModel005f3c50 { // size 0x6c
    u8 pad0[4];
    CustMaterials005f3c50 *hierarchy; // 0x04
    u8 pad8[0x6c - 0x8];
};

struct CustApiChars005f3c50 {
    u8 pad0[0x18];
    CustModel005f3c50 *models; // 0x18
    i16 *model_ids;            // 0x1c
};

struct CustResource005f3c50 { // size 0x24
    nugscn_s *scene;          // 0x00
    nuhspecial_s special;     // 0x04
    i32 original_tex;         // 0x10
    i32 tex;                  // 0x14
    i32 pad18;
    i32 material_index;       // 0x1c
    CustModel005f3c50 *model; // 0x20
};

struct CustSlotPieces005f3c50 {
    u16 pieces[10]; // 0x00
};

struct CustModelRef005f3c50 {
    i16 id; // 0x00
    i16 pad2;
};

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;

extern CustSlot611070 g_unk00acc9f8[2][10];
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
typedef i32 (*TexReadFn005f3c50)(char *path, variptr_u *buf, variptr_u buf_end);
void NuMtlUpdate(numtl_s *mtl);
struct nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f3c50(CustModelRef005f3c50 *list, variptr_u *buf, variptr_u buf_end) {
    char piece_name[0x80];
    char path[0x80];
    i32 side;
    i32 cat;
    i32 i;
    i32 id;
    CustModel005f3c50 *model;
    CustResource005f3c50 *res;
    if (g_unk00936660 == NULL) {
        return;
    }
    for (id = list->id; id != -1; ++list, id = list->id) {
        if (id == ((CustTables005f3c50 *)g_unk00936660)->id_a) {
            side = 0;
        } else if (id == ((CustTables005f3c50 *)g_unk00936660)->id_b) {
            side = 1;
        } else {
            continue;
        }
        model = &((CustApiChars005f3c50 *)apicharsys)->models[((CustApiChars005f3c50 *)apicharsys)->model_ids[id]];
        res = (CustResource005f3c50 *)g_unk00acc9f8[side];
        for (cat = 0; cat < 10; ++cat, ++res) {
            memset(res, 0, sizeof(*res));
            if (((CustTables005f3c50 *)g_unk00936660)->cats[cat]->name == NULL || ((CustTables005f3c50 *)g_unk00936660)->counts[cat] <= 0) {
                continue;
            }
            res->model = model;
            NuStrCpy(piece_name,
                     ((CustTables005f3c50 *)g_unk00936660)->sets[cat][((CustSlotPieces005f3c50 *)Unk_005f2b40(side, 0))->pieces[cat]].name);
            NuStrCpy(path, "chars\\weirdo\\");
            NuStrCat(path, ((CustTables005f3c50 *)g_unk00936660)->cats[cat]->name);
            NuStrCat(path, "\\");
            NuStrCat(path, piece_name);
            if (((CustTables005f3c50 *)g_unk00936660)->cats[cat]->uses_special != 0) {
                NuStrCat(path, ".gsc");
                res->scene = NuGScnRead(buf, buf_end, path);
                if (res->scene != NULL) {
                    NuSpecialFind(res->scene, &res->special, piece_name, 1);
                }
            } else if (((CustTables005f3c50 *)g_unk00936660)->cats[cat]->material_tag != -1) {
                NuStrCat(path, ".pnt");
                res->tex = ((TexReadFn005f3c50)NuTexRead)(path, buf, buf_end);
                if (res->tex != 0) {
                    for (i = 0; i < model->hierarchy->material_count; ++i) {
                        if (model->hierarchy->materials[i]->tag == ((CustTables005f3c50 *)g_unk00936660)->cats[cat]->material_tag) {
                            res->material_index = i;
                            res->original_tex = model->hierarchy->materials[i]->tex_id;
                            model->hierarchy->materials[i]->tex_id = (i16)res->tex;
                            NuMtlUpdate((numtl_s *)model->hierarchy->materials[i]);
                        }
                    }
                }
            }
        }
    }
    g_unk00accd1c = 1;
}

struct CustomiserPiece005f3f00 { // size 0x28
    char *name;
    i16 character_id;
    i16 icon_character_id;
    i16 weapon_model;
    i16 part_slots[3];
    i8 bonus_group;
    i8 variant;
    u16 flags; // 0x12
    u32 name_flags_a;
    u32 name_flags_b;
    u8 pad1c[0x28 - 0x1c];
};

struct CustomiserAnim005f3f00 { // size 0x48, ANIMPACKET_s
    u8 pad0[0x36];
    i16 animation;           // 0x36
    i16 previous_animation;  // 0x38
    i16 requested_animation; // 0x3a
    u8 pad3c[0x48 - 0x3c];
};

// What g_unk00936660 points at.
struct CustomiserData005f3f00 { // size 0xe00
    CustCategory005f3c50 *categories[10];
    CustomiserPiece005f3f00 *piece_sets[10]; // 0x28
    i32 piece_counts[10];                    // 0x50
    i16 character_ids[2];                    // 0x78
    CustomiserAnim005f3f00 animations[2];    // 0x7c
    i32 texture_ids[2][10];                  // 0x10c
    i8 locator_indices[12];                  // 0x15c
    i8 layer_indices[12];                    // 0x168
    numtx_s locators[2][20];                 // 0x174
    u8 states[2];                            // 0xb74
    u8 padb76[0xb78 - 0xb76];
    f32 times[2]; // 0xb78
    u8 padb80[0xd60 - 0xb80];
    i16 default_pieces[2][10]; // 0xd60
    f32 x_offsets[10];         // 0xd88
    f32 y_offsets[10];         // 0xdb0
    f32 z_offsets[10];         // 0xdd8
};

struct CustomiserSlot005f3f00 { // size 0x38, CUSTOMISERSLOT_s
    u16 pieces[10];
    u8 pad14[0x36 - 0x14];
    u8 has_hat; // 0x36
    u8 pad37;
};

struct CharConfig005f3f00 {
    u8 pad0[0x196];
    i8 head_locator; // 0x196
    u8 pad197[0x19a - 0x197];
    i8 hat_locator; // 0x19a
};

struct CharEntry005f3f00 {
    u8 pad0[0x24];
    CharConfig005f3f00 *config; // 0x24
};

struct CharModel005f3f00 {
    u8 pad0[0x14];
    i32 points_of_interest[1]; // 0x14
};

struct Object005f3f00 {
    u8 pad0[0x50];
    CharModel005f3f00 *model; // 0x50
    CharEntry005f3f00 *entry; // 0x54
    u8 pad58[0xb80 - 0x58];
    numtx_s locator_matrices[1]; // 0xb80
    u8 padbc0[0x14ac - 0xbc0];
    f32 reflect_plane; // 0x14ac
    u8 pad14b0[0x14d8 - 0x14b0];
    void *hat; // 0x14d8
    u8 pad14dc[0x150c - 0x14dc];
    i16 character_id; // 0x150c
    u8 pad150e[0x151f - 0x150e];
    u8 reflection_axis;   // 0x151f
    u8 reflection_active; // 0x1520
};

struct Level005f3f00 {
    u8 pad0[0xd0];
    f32 reflect_y; // 0xd0
};

struct World005f3f00 {
    u8 pad0[0x12c];
    Level005f3f00 *level; // 0x12c
    u8 pad130[0x2ac4 - 0x130];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x5224 - 0x2ac8];
    CustResource005f3c50 *resources[10]; // 0x5224
};

i32 Hub_AnyCustomiserSlotState2(void);
i32 NuSpecialExistsFn(nuhspecial_s *special);
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *mtx);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f3f00(GameObject_s *object, numtx_s *matrices) {
    Object005f3f00 *obj = (Object005f3f00 *)object;
    CharConfig005f3f00 *config = obj->entry->config;
    i32 side;
    i32 cat;
    CustomiserData005f3f00 *chars = (CustomiserData005f3f00 *)g_unk00936660;
    if (chars != NULL) {
        side = obj->character_id != chars->character_ids[0];
        for (cat = 0; cat < 10; cat++) {
            i32 joint;
            CustResource005f3c50 *res;
            if (Hub_AnyCustomiserSlotState2()) {
                res = &((World005f3f00 *)WORLD)->resources[cat][((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->pieces[cat]];
            } else {
                res = (CustResource005f3c50 *)&g_unk00acc9f8[side][cat];
            }
            if (cat == 0) {
                joint = config->hat_locator;
            } else if (cat == 2 || cat == 1) {
                joint = config->head_locator;
            } else {
                continue;
            }
            if ((joint == -1 || obj->model->points_of_interest[joint] != 0) && chars->piece_counts[cat] > 0 && cat != 3) {
                if (cat == 0) {
                    CustomiserSlot005f3f00 *slot = (CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0);
                    if (slot->has_hat == 0) {
                        continue;
                    }
                    if ((chars->piece_sets[0][slot->pieces[0]].flags & 0x20) != 0) {
                        continue;
                    }
                    if ((chars->piece_sets[2][slot->pieces[2]].flags & 1) != 0) {
                        continue;
                    }
                    if (obj->hat != NULL) {
                        continue;
                    }
                } else if (cat == 1) {
                    if (((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->has_hat != 0) {
                        continue;
                    }
                }
                if (NuSpecialExistsFn(&res->special) != 0) {
                    numtx_s draw;
                    numtx_s reflection;
                    if (matrices != NULL) {
                        draw = matrices[joint];
                    } else {
                        draw = obj->locator_matrices[joint];
                    }
                    NuSpecialDrawAt(&res->special, &draw);
                    if (obj->reflection_active != 0 && MatrixReflection(&draw, obj->reflection_axis, obj->reflect_plane,
                                                                        ((World005f3f00 *)WORLD)->level->reflect_y, &reflection) != 0) {
                        NuRndrStartReflectionRender(0);
                        NuSpecialDrawAt(&res->special, &reflection);
                        NuRndrEndReflectionRender();
                    }
                }
                chars = (CustomiserData005f3f00 *)g_unk00936660;
            }
        }
    }
}

struct KILLOBJ_s;
typedef void (*PART_ACTION)(PART_s *part);
typedef i32 (*PART_DRAW)(PART_s *part);

struct AddPartParams {
    numtx_s *matrix;       // 0x00
    nuvec_s *position;     // 0x04
    nuvec_s *velocity;     // 0x08
    void *owner;           // 0x0c
    void *recipient;       // 0x10
    f32 start_radius;      // 0x14
    f32 end_radius;        // 0x18
    f32 gravity;           // 0x1c
    f32 bounce;            // 0x20
    nuhspecial_s *special; // 0x24
    i32 part_id;           // 0x28
    u32 flags;             // 0x2c
    i32 pad30[(0x3c - 0x30) / 4];
    PART_ACTION impact_fn; // 0x3c
    i32 pad40[(0x50 - 0x40) / 4];
    PART_ACTION stop_fn; // 0x50
    i32 pad54[(0x58 - 0x54) / 4];
    PART_DRAW draw_fn; // 0x58
    i32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;       // 0x9c
    u32 hostility_group; // 0xa0
    void *lighting_data; // 0xa4
    i32 pada8[(0xd8 - 0xa8) / 4];
};

struct KillObject005f4130 {
    u8 pad0[0x50];
    CharModel005f3f00 *model; // 0x50
    CharEntry005f3f00 *entry; // 0x54
    u8 pad58[0x530 - 0x58];
    u8 lighting_packet[0xb80 - 0x530]; // 0x530
    numtx_s locator_matrices[1];       // 0xb80
    u8 padbc0[0x150c - 0xbc0];
    i16 character_id; // 0x150c
};

extern "C" f32 FRAMETIME;
void SetKillPartMom(nuvec_s *v);
extern AddPartParams Default_ADDPART;
i32 Cheats_CheckFlags(u32 flags);
extern char ZeroRTL[];
void PartStop_Flickerer(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
PART_s *AddPart(AddPartParams *params);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f4130(KILLOBJ_s *killed, i32 a, i32 b, f32 off) {
    i32 joint = ((i8 *)((KillObject005f4130 *)killed)->entry->config)[0x199];
    if (((CustomiserData005f3f00 *)g_unk00936660) != NULL && joint != -1 &&
        ((KillObject005f4130 *)killed)->model->points_of_interest[joint] != 0) {
        i32 cat;
        CustomiserSlot005f3f00 *slot;
        CustResource005f3c50 *res;
        u32 side = ((KillObject005f4130 *)killed)->character_id != ((CustomiserData005f3f00 *)g_unk00936660)->character_ids[0];
        for (cat = 0; cat < 10; cat++) {
            if (Hub_AnyCustomiserSlotState2()) {
                res = &((World005f3f00 *)WORLD)->resources[cat][((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->pieces[cat]];
            } else {
                res = &((CustResource005f3c50 *)g_unk00acc9f8)[side * 10 + cat];
            }
            if (res != NULL && cat != 3) {
                if (cat == 0) {
                    slot = (CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0);
                    if (slot->has_hat == 0) {
                        continue;
                    }
                    if ((((CustomiserData005f3f00 *)g_unk00936660)->piece_sets[2][slot->pieces[2]].flags & 1) != 0) {
                        continue;
                    }
                    if ((((CustomiserData005f3f00 *)CustomiserMenu::g_obj0093665c.chars)->piece_sets[0][slot->pieces[0]].flags & 0x20) !=
                        0) {
                        continue;
                    }
                } else if (cat == 1) {
                    if (((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->has_hat != 0) {
                        continue;
                    }
                }
                if (NuSpecialExistsFn(&res->special) != 0) {
                    nuvec_s mom;
                    AddPartParams p;
                    SetKillPartMom(&mom);
                    mom.y = mom.y + off;
                    if (a != -1) {
                        mom.y += 1.0;
                    }
                    p = Default_ADDPART;
                    p.matrix = &((KillObject005f4130 *)killed)->locator_matrices[joint];
                    p.velocity = &mom;
                    p.start_radius = 0.1f;
                    p.end_radius = 0.1f;
                    p.gravity = -5.0f;
                    p.special = &res->special;
                    if (Cheats_CheckFlags(1) != 0) {
                        p.lighting_data = ZeroRTL;
                    } else {
                        p.lighting_data = ((KillObject005f4130 *)killed)->lighting_packet;
                    }
                    p.time_step = FRAMETIME;
                    p.flags = (b != 0 ? 0x10 : 0x400) + 0x80;
                    p.stop_fn = PartStop_Flickerer;
                    p.draw_fn = PartDraw_Flickerer;
                    p.impact_fn = PartImpact_Brick;
                    AddPart(&p);
                }
            }
        }
    }
}

struct Res005f4450;

struct World006111a0 {
    char pad0[0x104];
    variptr_u buf;
    variptr_u buf_end;
    char pad10c[0x5224 - 0x10c];
    Res005f4450 *res[10];
    void *shared[10];
    void *pack;
};

struct Cat005f4450_5f4450 {
    char *name;
    u8 uses_special;
    i8 material_tag;
    i16 pad6;
    char *scene_file;
};

struct Piece006111a0 {
    char *name;
    i32 pad4[9];
};

struct Cust005f4450_5f4450 {
    Cat005f4450_5f4450 *cats[10];
    Piece006111a0 *sets[10];
    i32 counts[10];
};

extern i32 g_unk00accd18;

struct Res005f4450 {
    void *scene;
    i32 special[4];
    i32 tex;
    i32 pad18[3];
};

extern i32 g_unk00937304;
void *NuFilePakLoad(char *path, variptr_u *buf, variptr_u buf_end, i32 align);
extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr, i32 *size);
void *NuPtrBlockFix(void *block);
i32 NuTexCreateNative(void *tex);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
numtl_s *NuMtlCreate(i32 count);

struct CustApiChars611070 {
    char pad0[0x1c];
    i16 *tab;
};
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;

struct CustCategory611070 {
    i32 name;
};

struct CustomiserCfg611070 {
    CustCategory611070 *categories[10];
    u8 gap28[0x78 - 0x28];
    i16 ids[2];
};

extern CustSlot611070 g_unk00acc9f8[2][10];
void NuGScnRemove(nugscn_s *p);

struct CustSlotMtl611070 {
    char pad0[0x74];
    i16 v74;
};

void NuMtlUpdate(numtl_s *mtl);
void NuTexDestroy(i32 tex_id);

// from lb1 gameapi/customiser_unk.cpp
void CustomiserFlushMaterials(void) {
    i32 side;
    i32 category;
    CustSlot611070 *resource;
    if (g_unk00936660 == NULL || g_unk00accd1c != 1) {
        return;
    }
    g_unk00accd1c = 0;
    for (side = 0; side < 2; ++side) {
        if (((CustApiChars611070 *)apicharsys)->tab[((CustomiserCfg611070 *)g_unk00936660)->ids[side]] == -1) {
            continue;
        }
        resource = g_unk00acc9f8[side];
        for (category = 0; category < 10; ++category, ++resource) {
            if (((CustomiserCfg611070 *)g_unk00936660)->categories[category]->name == NULL) {
                continue;
            }
            if (resource->ptr0 != 0) {
                NuGScnRemove((nugscn_s *)resource->ptr0);
                resource->ptr0 = 0;
            } else if (resource->p14 != 0) {
                i32 material_index = resource->idx1c;
                ((CustSlotMtl611070 *)resource->h20->list->arr[material_index])->v74 = resource->v10;
                NuMtlUpdate((numtl_s *)resource->h20->list->arr[material_index]);
                NuTexDestroy((i32)resource->p14);
            }
        }
    }
}

void Unk_005f2490(char *path);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);

// from lb1 gameapi/customiser_unk.cpp
void Customiser::LoadAll(WORLDINFO_s *world_in) {
    char path[0x80];
    char piece_name[0x80];
    char converted_path[0x80];
    char icon_path[0x400];
    void *texture_pack;
    i32 size;
    i32 cat;
    i32 piece;
    World006111a0 *world = (World006111a0 *)world_in;
    if (g_unk00936660 == NULL || g_unk00995620 != 0 || g_unk00936518 <= -1 || world_in == NULL ||
        ((CamWorld00611d20 *)world_in)->table == NULL || ((CamWorld00611d20 *)world_in)->table[g_unk00936518] == 0) {
        return;
    }
    g_unk00accd18 = (i32)world_in;
    world->buf.addr = (world->buf.addr + 3) & ~3u;
    for (cat = 0; cat < 10; cat++) {
        if (((Cust005f4450_5f4450 *)g_unk00936660)->counts[cat] > 0 && ((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->name != NULL) {
            world->res[cat] = (Res005f4450 *)world->buf.void_ptr;
            size = ((Cust005f4450_5f4450 *)g_unk00936660)->counts[cat] * sizeof(Res005f4450);
            memset(world->res[cat], 0, size);
            world->buf.addr += size;
        } else {
            world->res[cat] = NULL;
        }
    }
    if (g_unk00937304 != 0) {
        texture_pack = NuFilePakLoad("chars\\weirdo\\all_textures.fpk", &world->buf, world->buf_end, 0x20);
    } else {
        texture_pack = NULL;
    }
    NuStrCpy(icon_path, "chars\\weirdo\\icons\\MENUICON_ALL.gsc");
    world->pack = NuGScnRead(&world->buf, world->buf_end, icon_path);
    for (cat = 0; cat < 10; cat++) {
        world->shared[cat] = NULL;
        if (world->res[cat] != NULL) {
            Res005f4450 *res = world->res[cat];
            if (g_unk00936598 != 0 && ((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->uses_special != 0 &&
                ((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->scene_file != NULL) {
                world->shared[cat] = NuGScnRead(&world->buf, world->buf_end, ((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->scene_file);
                if (world->shared[cat] != NULL) {
                    Unk_005f2490(((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->scene_file);
                } else {
                    Unk_005f2490(((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->scene_file);
                }
            }
            for (piece = 0; piece < ((Cust005f4450_5f4450 *)g_unk00936660)->counts[cat]; piece++, res++) {
                NuStrCpy(piece_name, ((Cust005f4450_5f4450 *)g_unk00936660)->sets[cat][piece].name);
                NuStrCpy(path, "chars\\weirdo\\");
                NuStrCat(path, ((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->name);
                NuStrCat(path, "\\");
                NuStrCat(path, piece_name);
                if (((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->uses_special != 0) {
                    if (world->shared[cat] != NULL) {
                        res->scene = world->shared[cat];
                    } else {
                        NuStrCat(path, ".gsc");
                        world->buf.addr = (world->buf.addr + 0x3f) & ~0x3fu;
                        res->scene = NuGScnRead(&world->buf, world->buf_end, path);
                        if (res->scene != NULL) {
                            Unk_005f2490(path);
                        } else {
                            Unk_005f2490(path);
                        }
                    }
                    if (res->scene != NULL) {
                        NuSpecialFind((nugscn_s *)res->scene, (nuhspecial_s *)res->special, piece_name, 1);
                    }
                } else if (((Cust005f4450_5f4450 *)g_unk00936660)->cats[cat]->material_tag != -1) {
                    NuStrCat(path, ".pnt");
                    if (texture_pack != NULL) {
                        void *data;
                        NuFileExtConvert(converted_path, path, 0x80);
                        i32 item = NuFilePakGetItem(texture_pack, converted_path);
                        if (item != -1 && NuFilePakGetItemInfo(texture_pack, item, &data, &size) != 0) {
                            data = NuPtrBlockFix(data);
                            res->tex = NuTexCreateNative(data);
                            if (res->tex != 0) {
                                Unk_005f2490(path);
                            } else {
                                Unk_005f2490(path);
                            }
                        }
                    }
                    if (res->tex == 0) {
                        res->tex = NuTexRead(path, (struct Unk6e6060Tex **)&world->buf, world->buf_end.void_ptr);
                        if (res->tex != 0) {
                            Unk_005f2490(path);
                        } else {
                            Unk_005f2490(path);
                        }
                    }
                }
            }
        }
    }
    g_unk00accd1c = 2;
}

struct Chars005f48a0 {
    u8 gap0[0x10c - 0x0];
    i32 v[22];
};

// from lb1 gameapi/customiser_unk.cpp
// Returns the -1 it stores (that keeps it in eax); nothing without a
// customiser.
i32 FUN_005f48a0() {
    if (g_unk00936660 != 0) {
        Chars005f48a0 *c = (Chars005f48a0 *)g_unk00936660;
        c->v[19] = c->v[18] = c->v[17] = c->v[16] = c->v[15] = c->v[14] = c->v[13] = c->v[12] = c->v[11] = c->v[10] = c->v[9] = c->v[8] =
            c->v[7] = c->v[6] = c->v[5] = c->v[4] = c->v[3] = c->v[2] = c->v[1] = c->v[0] = -1;
        return -1;
    }
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

struct Unklb1x_611_640Slot {
    char pad0[5];
    i8 f5;
};

struct Unk611640Chars {
    Unklb1x_611_640Slot *slots[11];
    u8 pad2c[0x78 - 0x2c];
    i16 ids[2];
    u8 pad7c[0x10c - 0x7c];
    i32 vals[2][10];
};

struct Unk611640Mtl {
    char pad0[0x74];
    u16 f74;
    char pad76[0x9a - 0x76];
    u8 f9a;
};

struct Unk611640List {
    char pad0[0xc];
    Unk611640Mtl **arr;
    i32 count;
};

struct Unk611640Model {
    char pad0[3];
    u8 loaded;
    Unk611640List *list;
};
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f4930() {
    Unk611640Chars *obj = (Unk611640Chars *)g_unk00936660;
    if (obj) {
        for (i32 i = 0; i < 2; i++) {
            Unk611640Model *model = (Unk611640Model *)APICharacterLoaded(obj->ids[i]);
            if (model && model->loaded) {
                for (i32 j = 0; j < 10; j++) {
                    if (obj->vals[i][j] != -1) {
                        for (i32 k = 0; k < model->list->count; k++) {
                            if (model->list->arr[k]->f9a == obj->slots[j]->f5) {
                                model->list->arr[k]->f74 = (u16)obj->vals[i][j];
                                NuMtlUpdate((numtl_s *)model->list->arr[k]);
                                obj->vals[i][j] = -1;
                            }
                        }
                    }
                }
            }
        }
    }
}

struct Unk005f4a20Piece {
    u8 pad0[0x12 - 0x0];
    u16 flags;
    u8 pad14[0x28 - 0x14];
};

struct Unk00611730Cust {
    char pad0[0x28];
    Unk005f4a20Piece *sets[10];
    i32 counts[10];
};

u8 *Unk_005f2b40(i32 idx, i32 saved);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f4a20() {
    Unk00611730Cust *c = (Unk00611730Cust *)g_unk00936660;
    if (c != NULL) {
        for (i32 cat = 0; cat < 10; cat++) {
            if (c->counts[cat] > 0) {
                for (i32 i = 0; i < c->counts[cat]; i++) {
                    if (c->sets[cat][i].flags & 0x80) {
                        ((u16 *)Unk_005f2b40(0, 0))[cat] = i;
                    }
                    if (c->sets[cat][i].flags & 0x100) {
                        ((u16 *)Unk_005f2b40(1, 0))[cat] = i;
                    }
                }
            }
        }
    }
}

struct Unk005f4aa0Piece {
    const char *name;
    u8 gap4[0x28 - 0x4];
};

struct Unklb1x005f4aa0Piece {
    const char *name;
    u8 pad4[0x28 - 0x4];
};

struct Unk006117b0Cust {
    char pad0[0x28];
    Unklb1x005f4aa0Piece *sets[10];
    i32 counts[10];
};

// from lb1 gameapi/customiser_unk.cpp
Unk005f4aa0Piece *FUN_005f4aa0(char *name, i32 *category, i32 *index) {
    if (g_unk00936660 == NULL) {
        return NULL;
    }
    for (i32 i = 0; i < 10; i++) {
        for (i32 j = 0; j < ((Unk006117b0Cust *)g_unk00936660)->counts[i]; j++) {
            if (NuStrICmp(name, ((Unk006117b0Cust *)g_unk00936660)->sets[i][j].name) == 0) {
                if (category != NULL) {
                    *category = i;
                }
                if (index != NULL) {
                    *index = j;
                }
                return (Unk005f4aa0Piece *)&((Unk006117b0Cust *)g_unk00936660)->sets[i][j];
            }
        }
    }
    return NULL;
}

struct CustomiserInternal005f4b40 {
    CustomiserChars *chars;
    i32 FUN_0064bef0(i32 i);
};

struct CUSTOMISERSLOT_s {
    u8 pad0[0x14];
    char name[0x20];   // 0x14
    u8 use_saved_name; // 0x34
    u8 b35;
    u8 b36;
    u8 b37;
};

struct CharacterIcon005f4b40 {
    u8 pad0[0x16];
    i16 icon_model; // 0x16
    u8 pad18[0x48 - 0x18];
};

extern char **TTab;
extern i16 g_unk009c5948;

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f4b40(i32 a, i32 b) {
    for (i32 i = 0; i < 2; i++) {
        if (a == -1 || i == a) {
            if (g_unk00936660 != NULL) {
                CustomiserChars *chars = g_unk00936660;
                ((CharacterIcon005f4b40 *)CDataList)[(&chars->id_a)[i]].icon_model =
                    ((CustomiserInternal005f4b40 *)&g_unk00936660)->FUN_0064bef0(i);
            }
            if (b == 0) {
                char *name = ((CUSTOMISERSLOT_s *)g_unk00909c80)[i].name;
                *name = 0;
                sprintf(name, "%s %i", TTab[g_unk009c5948], i + 1);
            }
        }
    }
}

struct CustomiserInternal005f4bd0 {
    void Vec_SetRandomZ(void *ang);
    i32 FUN_0064be70(i32 piece, i32 cat, i32 step);
};

struct CustStand005f4bd0 {
    nuvec_s position; // 0x00
    nuvec_s target;   // 0x0c
};

struct CustEntry005f4bd0 {
    u8 pad0[8];
    CustStand005f4bd0 *stands; // 0x08
};

struct CustSpring005f4bd0 {
    u8 pad0[0x14];
};

struct CustState005f4bd0 {
    CustomiserChars *chars; // 0x00
    i32 modes[2];           // 0x04
    f32 fc;                 // 0x0c
    f32 f10;                // 0x10
    f32 f14;                // 0x14
    u8 pad18[0x20 - 0x18];
    f32 f20;    // 0x20
    f32 f24;    // 0x24
    i32 f28[2]; // 0x28
};

struct CustAnims005f4bd0 {
    u8 pad0[0x7c];
    u8 anims[2][0x48]; // 0x7c, ANIMPACKET_s
    u8 pad10c[0xb74 - 0x10c];
    u8 states[2]; // 0xb74
    u8 padb76[0xb78 - 0xb76];
    f32 times[2]; // 0xb78
};

struct CustCounts005f4bd0 {
    u8 pad0[0x50];
    i32 counts[10]; // 0x50
};

extern CustSpring005f4bd0 g_unk00acccf0[2];
extern CustSpring005f4bd0 g_unk00acc9d0[2];
extern CustSpring005f4bd0 g_unk00acccc8[2];
extern nuvec_s g_unk00936724[2];
extern u16 g_unk00936740[2];
struct ANIMPACKET_s;
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 action);
extern "C" i32 NuAtan2D(f32 x, f32 y);

void FUN_005f4bd0(CustomiserOwnerView *owner, i32 a, i32 b, i32 c) {
    i32 i;
    i32 j;
    g_unk00936514 = a;
    g_unk00936518 = b;
    g_unk0093651c = c;
    if (CustomiserEntryLoaded(owner) && g_unk00936660 != NULL) {
        for (i = 0; i < 2; i++) {
            ResetAnimPacket((struct ANIMPACKET_s *)((CustAnims005f4bd0 *)g_unk00936660)->anims[i], -1);
            ((CustAnims005f4bd0 *)g_unk00936660)->times[i] = 0.0f;
            ((CustAnims005f4bd0 *)g_unk00936660)->states[i] = 2;
            ((CustState005f4bd0 *)&g_unk00936660)->f28[i] = 0;
            ((CustState005f4bd0 *)&g_unk00936660)->modes[i] = 0;
        }
        if (((CustomiserOwnerView *)WORLD)->table[g_unk00936518] != 0) {
            for (i = 0; i < 2; i++) {
                g_unk00936724[i] = ((CustEntry005f4bd0 **)((CustomiserOwnerView *)WORLD)->table)[g_unk00936518]->stands[i].position;
                nuvec_s *target = &((CustEntry005f4bd0 **)((CustomiserOwnerView *)WORLD)->table)[g_unk00936518]->stands[i].target;
                g_unk00936740[i] = NuAtan2D(target->x - g_unk00936724[i].x, target->z - g_unk00936724[i].z);
                ((CustomiserInternal005f4bd0 *)&g_unk00936660)->Vec_SetRandomZ(&g_unk00acccf0[i]);
                ((CustomiserInternal005f4bd0 *)&g_unk00936660)->Vec_SetRandomZ(&g_unk00acc9d0[i]);
                ((CustomiserInternal005f4bd0 *)&g_unk00936660)->Vec_SetRandomZ(&g_unk00acccc8[i]);
            }
        }
        for (i = 0; i < 2; i++) {
            if (g_unk00936660 != NULL) {
                CustomiserChars *chars = g_unk00936660;
                ((CharacterIcon005f4b40 *)CDataList)[(&chars->id_a)[i]].icon_model =
                    ((CustomiserInternal005f4b40 *)&g_unk00936660)->FUN_0064bef0(i);
            }
        }
        ((CustState005f4bd0 *)&g_unk00936660)->f24 = 0.0f;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 10; j++) {
                if (((CustCounts005f4bd0 *)g_unk00936660)->counts[j] > 0) {
                    ((u16 *)Unk_005f2b40(i, 0))[j] =
                        ((CustomiserInternal005f4bd0 *)&g_unk00936660)->FUN_0064be70(((u16 *)Unk_005f2b40(i, 0))[j] - 1, j, 1);
                }
            }
        }
        ((CustState005f4bd0 *)&g_unk00936660)->f20 = 0.0f;
        ((CustState005f4bd0 *)&g_unk00936660)->f14 = 0.0f;
        ((CustState005f4bd0 *)&g_unk00936660)->f10 = 1.0f;
        ((CustState005f4bd0 *)&g_unk00936660)->fc = 1.0f;
    }
}

struct CustomiserChars005f4e50 {
    u8 pad0[0x7c];
    u8 anims[2][0x48]; // 0x7c, ANIMPACKET_s
    u8 pad10c[0xb74 - 0x10c];
    u8 states[2]; // 0xb74
    u8 padb76[0xb78 - 0xb76];
    f32 times[2]; // 0xb78
};

struct ANIMPACKET_s;
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 action);
extern f32 g_unk00936694[2];

void FUN_005f4e50(void) {
    CustomiserChars005f4e50 *chars = (CustomiserChars005f4e50 *)g_unk00936660;
    if (chars == NULL) {
        return;
    }
    for (i32 i = 0; i < 2; i++) {
        g_unk00936694[i] = 0.0f;
        ResetAnimPacket((ANIMPACKET_s *)chars->anims[i], -1);
        chars->times[i] = 0.0f;
        chars->states[i] = 2;
    }
}

struct CustomiserInternal005f4eb0 {
    i32 Select(i32 i);
};

struct CustSlotState005f4eb0 { // size 0x30
    i32 away;
    u8 pad4[0x30 - 0x4];
};

struct __declspec(align(16)) VuVec_5f4eb0 {
    f32 x, y, z, w;

    VuVec_5f4eb0() {
    }

    VuVec_5f4eb0(const nuvec_s &v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

extern "C" GameObject_s *Player[8];
extern CustSlotState005f4eb0 g_unk00936774[2];
extern i32 g_unk00936718[2];
extern u8 HubMissionActive0;
extern u8 HubMissionActive1;
extern nuvec_s g_unk00936724[2];

i32 FUN_005f4eb0(void) {
    i32 near_stand[2] = {0, 0};
    i32 i;
    for (i = 0; i < 2; i++) {
        if (g_unk_936664[i] == 2) {
            i32 player = ((CustomiserInternal005f4eb0 *)&g_unk00936660)->Select(i);
            if (player < 0) {
                near_stand[i] = 0;
            } else {
                VuVec_5f4eb0 stand(g_unk00936724[i]);
                VuVec_5f4eb0 position(*(nuvec_s *)((u8 *)Player[player] + 0x5c));
                VuVec_5f4eb0 delta;
                delta.x = position.x - stand.x;
                delta.y = position.y - stand.y;
                delta.z = position.z - stand.z;
                f32 distance = NuFsqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
                if (g_unk00936774[i].away == 0) {
                    g_unk00936774[i].away = distance > g_unk009367c4;
                    near_stand[i] = 0;
                } else {
                    near_stand[i] = distance <= g_unk009367c4;
                }
            }
        } else {
            near_stand[i] = 0;
        }
    }
    if (g_unk_936664[0] == 2) {
        g_unk00936718[0] = near_stand[0];
    }
    if (g_unk_936664[1] == 2) {
        g_unk00936718[1] = near_stand[1];
    }
    if (HubMissionActive0 && HubMissionActive1) {
        return near_stand[0] && near_stand[1];
    }
    return near_stand[0] || near_stand[1];
}

struct CustomiserInternal005f5050 {
    void GetModes(i32 *side, i32 *count);
    void UpdateCustomPieceAnim(void *anim, u16 minimum, u16 maximum);
};

struct CharModel005f5050 {
    u8 pad0[3];
    u8 loaded;                        // 0x03
    CustMaterials005f3c50 *hierarchy; // 0x04
    u8 pad8[0x14 - 0x8];
    i32 points_of_interest[1]; // 0x14
};

struct CustomiserItem005f5050 { // PLAYERITEMTYPE_s
    u8 pad0[0x50];
    i16 locator; // 0x50
    u8 pad52[0x60 - 0x52];
    i32 rotation[3]; // 0x60, NuAngVecUnk
    u8 pad6c[0xc2 - 0x6c];
    i16 animation; // 0xc2
    u8 padc4[0xf4 - 0xc4];
    nuhspecial_s special; // 0xf4
};

extern u16 g_unk0093673c[2];
extern u16 g_unk00936744[2];
extern f32 g_unk00936684;
extern nuvec_s g_unk00accd28[2];
extern nuvec_s g_unk00accd40[2];
extern "C" f32 SeekLinearF(f32 value, f32 target, f32 rate);
extern "C" f32 SeekValF(f32 value, f32 target, f32 rate);
extern "C" i32 UpdateAnimPacket(void *model, void *packet, f32 a, f32 b, f32 c, f32 d);
i32 Unk_JumpSlotFromId(i32 id, i32 *out);
extern "C" f32 FRAMETIME;
extern "C" i32 GetMenuID(void);
void PushAway(nuvec_s *position, f32 radius, i32 a, i32 b, i32 c, i32 d, f32 strength, i32 flags);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f5050(CustomiserOwnerView *world) {
    CustomiserData005f3f00 *chars = (CustomiserData005f3f00 *)g_unk00936660;
    i32 x_step = (i32)(FRAMETIME * 12379.0);
    i32 z_step = (i32)(FRAMETIME * 10376.0);
    i32 active_side;
    i32 active_count;
    i32 side;
    i32 cat;
    i32 i;
    if (g_unk00accd1c != 2 || chars == NULL) {
        return;
    }
    if (CustomiserEntryLoaded(world) == 0) {
        return;
    }
    ((CustomiserInternal005f5050 *)&g_unk00936660)->GetModes(&active_side, &active_count);
    for (side = 0; side < 2; side++) {
        CharModel005f5050 *model;
        g_unk0093673c[side] += x_step;
        g_unk00936744[side] += z_step;
        ((CustomiserInternal005f5050 *)&g_unk00936660)->UpdateCustomPieceAnim(&g_unk00acccf0[side], 0xd556, 0x2aaa);
        ((CustomiserInternal005f5050 *)&g_unk00936660)->UpdateCustomPieceAnim(&g_unk00acc9d0[side], 0x1555, 0x4000);
        ((CustomiserInternal005f5050 *)&g_unk00936660)->UpdateCustomPieceAnim(&g_unk00acccc8[side], 0xe000, 0x4000);
        g_unk00accd28[side].x =
            SeekValF(g_unk00accd28[side].x,
                     ((CustomiserSlot005f3f00 *)g_unk00909c80)[side].has_hat != 0 ? g_unk009365a0.x * (2.0 * 0.4f) : 0.0, 10.0f);
        g_unk00accd40[side].x =
            SeekValF(g_unk00accd40[side].x,
                     ((CustomiserSlot005f3f00 *)g_unk00909c80)[side].has_hat == 0 ? g_unk009365ac.x * (2.0 * 0.4f) : 0.0, 10.0f);
        g_unk00936694[side] += FRAMETIME;
        model = (CharModel005f5050 *)APICharacterLoaded(chars->character_ids[side]);
        if (model != NULL && model->loaded != 0) {
            Unk_JumpSlotFromId(chars->piece_sets[3][((CustomiserSlot005f3f00 *)g_unk00909c80)[side].pieces[3]].weapon_model, 0);
            if (chars->states[side] > 0) {
                chars->states[side]--;
            }
            ((CustomiserData005f3f00 *)g_unk00936660)->animations[side].previous_animation =
                ((CustomiserData005f3f00 *)g_unk00936660)->animations[side].animation;
            CustomiserItem005f5050 *item = (CustomiserItem005f5050 *)FUN_005f3320(side);
            if (item != NULL) {
                ((CustomiserData005f3f00 *)g_unk00936660)->animations[side].requested_animation = item->animation;
            }
            UpdateAnimPacket(model, &chars->animations[side], FRAMETIME * 30.0, 0.0f, FRAMETIME, 0.0f);
            for (cat = 0; cat < 10; cat++) {
                CustResource005f3c50 *resource = ((World005f3f00 *)world)->resources[cat];
                if (resource == NULL || chars->piece_counts[cat] <= 0) {
                    continue;
                }
                if (chars->categories[cat]->uses_special != 0 || chars->categories[cat]->material_tag == -1) {
                    continue;
                }
                resource += ((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->pieces[cat];
                if (resource->tex == 0) {
                    continue;
                }
                for (i = 0; i < model->hierarchy->material_count; i++) {
                    if (model->hierarchy->materials[i]->tag == chars->categories[cat]->material_tag &&
                        model->hierarchy->materials[i]->tex_id != resource->tex) {
                        if (chars->texture_ids[side][cat] == -1) {
                            chars->texture_ids[side][cat] = model->hierarchy->materials[i]->tex_id;
                        }
                        model->hierarchy->materials[i]->tex_id = (i16)resource->tex;
                        NuMtlUpdate((numtl_s *)model->hierarchy->materials[i]);
                    }
                }
            }
        }
        if (g_unk_936664[side] != 2) {
            PushAway(&g_unk00936724[side], 0.5f, 0, 0, 0, 0, 2.5f, 5);
        }
    }
    g_unk00936684 = SeekLinearF(g_unk00936684, GetMenuID() == g_unk00936514 && g_unk00936690 == 0 ? 1.0f : 0.0f, FRAMETIME * 1.5);
}

struct CharConfig005f5500 { // size 0x1cc, GAMECHARACTERDATA_s
    u8 pad0[0x196];
    i8 head_locator; // 0x196
    u8 pad197[0x19a - 0x197];
    i8 hat_locator; // 0x19a
    u8 pad19b[0x1cc - 0x19b];
};

struct CustomiserInternal005f5500 {
    CustomiserData005f3f00 *data;
    i32 states[2]; // 0x04
    u8 padc[0x3c - 0xc];
    i32 selected[2]; // 0x3c
    u8 pad44[0xb8 - 0x44];
    i32 near_stand[2];    // 0xb8
    i32 fc0;              // 0xc0
    nuvec_s positions[2]; // 0xc4
    u16 unkdc[2];         // 0xdc
    u16 angles[2];        // 0xe0

    i32 Select(i32 i);
    i32 FUN_0064b4c0(i32 i);
    u32 FUN_0064b120(CustomiserSlot005f3f00 *slot, i32 selected, void *config, i32 pass);
    void FUN_0064c900(i32 i);
};

extern f32 g_unk00a90c38;
extern f32 g_unk009367c8;
extern f32 g_unk009367cc;
extern f32 g_unk009367d0;
extern f32 g_unk009367d4;
extern i32 g_unk0093669c[2];
extern i32 g_unk00936720;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 angle_x, u16 angle_z, f32 scale, f32 alpha, i32 a, i32 b);
void rtlResetEx(char *lights, i32 a);
struct RtlSrchView;
void rtlApplySetScale(void *set, RtlSrchView *lights, void *position, i32 a, void *b, f32 scale, i32 c);
void FUN_00612e00(void *lights, f32 scale);
void SetLevelLights(void *set, f32 scale);
extern "C" void NuMtxSetRotationY(numtx_s *m, i32 angle);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
struct NuAngVecUnk;
void NuMtxSetRotateXYZ(numtx_s *m, NuAngVecUnk *angles);
i32 GameDrawCharacterModel(char *model, void *anim, numtx_s *mtx, numtx_s *a, numtx_s *b, numtx_s *locators, i32 c, u32 mask, void *d);
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);

#define CUSTOMISER_5F5500 ((CustomiserInternal005f5500 *)&g_unk00936660)

void FUN_005f5500(void) {
    World005f3f00 *world = (World005f3f00 *)WorldInfo_CurrentlyActive();
    i32 in_menu = GetMenuID() == g_unk00936514 && g_unk00936690 == 0;
    f32 glow = NuSinApprox((i32)(g_unk00a90c38 * 360.0 * g_unk009367d4 * 65536.0 / 360.0)) * ((g_unk009367d0 - g_unk009367cc) * 0.5) + 1.0;
    i32 i;
    if (g_unk00936660 == NULL || !CustomiserEntryLoaded((CustomiserOwnerView *)world) || g_unk00accd1c != 2) {
        return;
    }
    CustomiserSlot005f3f00 *slot = (CustomiserSlot005f3f00 *)g_unk00909c80;
    for (i = 0; i < 2; i++, slot++) {
        i32 side = i;
        if (CUSTOMISER_5F5500->Select(side) >= 0 && CUSTOMISER_5F5500->states[side] == 2) {
            f32 scale = CUSTOMISER_5F5500->near_stand[(side + 1) % 2] != 0 ? glow : 1.0f;
            f32 size = scale - g_unk009367cc;
            size *= g_unk009367c8;
            size += g_unk009367cc;
            FloorTarget_Draw(WORLD, &CUSTOMISER_5F5500->positions[side], 0, 0, size, 1.0f, -1, -1);
        } else {
            i32 id = CUSTOMISER_5F5500->data->character_ids[side];
            CharModel005f5050 *model = (CharModel005f5050 *)APICharacterLoaded(id);
            if (model != NULL && model->loaded != 0 && CUSTOMISER_5F5500->data->states[side] <= 0) {
                CharConfig005f5500 *config = &((CharConfig005f5500 *)GCDataList)[id];
                i32 selected = in_menu ? CUSTOMISER_5F5500->selected[side] : -1;
                f32 lights[0x2ec / 4];
                VuMtx_5f2990 rotation;
                VuMtx_5f2990 copy;
                numtx_s mtx;
                u32 mask[2];
                i32 drawn;
                i32 pass;
                i32 cat;
                if (CUSTOMISER_5F5500->FUN_0064b4c0(side) >= 10) {
                    selected = -1;
                }
                rtlResetEx((char *)lights, 1);
                rtlApplySetScale(world->rtl_set, (RtlSrchView *)lights, &CUSTOMISER_5F5500->positions[side], 0, (void *)-1, 1.0f, 0);
                FUN_00612e00(lights, 1.0f);
                CUSTOMISER_5F5500->FUN_0064c900(side);
                NuMtxSetRotationY(&mtx, CUSTOMISER_5F5500->angles[side] + 0x8000);
                NuMtxTranslate(&mtx, &CUSTOMISER_5F5500->positions[side]);
                mask[0] = CUSTOMISER_5F5500->FUN_0064b120(slot, selected, config, 0);
                mask[1] = CUSTOMISER_5F5500->FUN_0064b120(slot, selected, config, 1);
                for (pass = 0; pass < 2; pass++) {
                    if (pass != 0) {
                        SetLevelLights(world->rtl_set, glow);
                    }
                    drawn = GameDrawCharacterModel((char *)model, &CUSTOMISER_5F5500->data->animations[side], &mtx, NULL, NULL,
                                                   CUSTOMISER_5F5500->data->locators[side], 0, mask[pass], NULL);
                    if (pass != 0) {
                        SetLevelLights(world->rtl_set, 1.0f);
                    }
                    if (mask[1] == 0) {
                        break;
                    }
                }
                if (drawn != 0) {
                    for (cat = 0; cat < 10; cat++) {
                        i32 joint;
                        if (cat == 0) {
                            joint = config->hat_locator;
                        } else if (cat == 2 || cat == 1) {
                            joint = config->head_locator;
                        } else {
                            continue;
                        }
                        if (joint != -1 && model->points_of_interest[joint] == 0) {
                            continue;
                        }
                        CustResource005f3c50 *resource = world->resources[cat];
                        if (resource != NULL && CUSTOMISER_5F5500->data->piece_counts[cat] > 0 &&
                            CUSTOMISER_5F5500->data->categories[cat]->uses_special != 0) {
                            if (CUSTOMISER_5F5500->fc0 != 0) {
                                if (cat == 0) {
                                    if (((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->has_hat == 0) {
                                        continue;
                                    }
                                } else if (cat == 1) {
                                    if (((CustomiserSlot005f3f00 *)Unk_005f2b40(side, 0))->has_hat != 0) {
                                        continue;
                                    }
                                }
                            }
                            CustResource005f3c50 *piece = &resource[slot->pieces[cat]];
                            if (NuSpecialExistsFn(&piece->special) != 0) {
                                VuMtx_5f2990 draw = *(VuMtx_5f2990 *)&CUSTOMISER_5F5500->data->locators[side][joint];
                                VuVec_5f2940 offset;
                                offset.x = CUSTOMISER_5F5500->data->x_offsets[cat];
                                offset.y = CUSTOMISER_5F5500->data->y_offsets[cat];
                                offset.z = CUSTOMISER_5F5500->data->z_offsets[cat];
                                VuMtx_5f2990 translation;
                                NuMtxCopyInline(translation.m, g_unk0093b7d0);
                                translation.m[12] = offset.x;
                                translation.m[13] = offset.y;
                                translation.m[14] = offset.z;
                                translation.m[15] = 1.0f;
                                NuMtxMulInline(rotation.m, translation.m, draw.m);
                                draw = rotation;
                                if (cat == selected) {
                                    SetLevelLights(world->rtl_set, glow);
                                }
                                NuSpecialDrawAt(&piece->special, (numtx_s *)&draw);
                                if (cat == selected) {
                                    SetLevelLights(world->rtl_set, 1.0f);
                                }
                            }
                        }
                    }
                    if (CUSTOMISER_5F5500->data->piece_counts[3] > 0) {
                        CustomiserItem005f5050 *item = (CustomiserItem005f5050 *)FUN_005f3320(side);
                        if (item != NULL) {
                            i32 locator = item->locator;
                            if (locator != -1 && model->points_of_interest[locator] != 0) {
                                if (selected == 3) {
                                    SetLevelLights(world->rtl_set, glow);
                                }
                                mtx = CUSTOMISER_5F5500->data->locators[side][locator];

                                NuMtxCopyInline(rotation.m, g_unk0093b7d0);
                                NuMtxSetRotateXYZ((numtx_s *)&rotation, (NuAngVecUnk *)item->rotation);
                                NuMtxCopyInline_005f2670(copy.m, (f32 *)&mtx);
                                rotation *= copy;
                                NuSpecialDrawAt(&item->special, (numtx_s *)&rotation);
                                if (selected == 3) {
                                    SetLevelLights(world->rtl_set, 1.0f);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    SetLevelLights(world->rtl_set, 1.0f);
}

struct CharConfig005f5bd0 {
    u8 pad0[0xf0];
    u32 special_flags; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flagsf8; // 0xf8
    u8 padfc[0x104 - 0xfc];
    u32 layer_mask;         // 0x104
    u32 layer_mask_medium;  // 0x108
    u32 layer_mask_low;     // 0x10c
    u32 layer_mask_special; // 0x110
    u32 layer_mask_dead;    // 0x114
    u8 pad118[0x16e - 0x118];
    i16 default_item; // 0x16e
    u8 pad170[0x1c9 - 0x170];
    i8 security_access; // 0x1c9
};

struct CharData005f5bd0 { // size 0x48, CHARACTERDATA
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x16 - 0x8];
    i16 icon_model; // 0x16
    u8 pad18[0x24 - 0x18];
    CharConfig005f5bd0 *config; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct CustomiserInternal005f5bd0 {
    u32 FUN_0064b120(CustomiserSlot005f3f00 *slot, i32 selected, void *config, i32 pass);
};

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f5bd0(void) {
    CustomiserData005f3f00 *chars = (CustomiserData005f3f00 *)g_unk00936660;
    CustomiserSlot005f3f00 *slot = (CustomiserSlot005f3f00 *)g_unk00909c80;
    i32 side;
    if (chars != NULL) {
        for (side = 0; side < 2; side++, slot++) {
            i32 id = chars->character_ids[side];
            if (id != -1) {
                CharData005f5bd0 *data = &((CharData005f5bd0 *)CDataList)[id];
                CharConfig005f5bd0 *config = data->config;
                i32 cat;
                i32 base;
                config->flagsf8 |= 0x80000000;
                config->special_flags = 0;
                base = chars->piece_sets[0][slot->pieces[0]].icon_character_id;
                config->security_access = base >= 0 ? ((CharData005f5bd0 *)CDataList)[base].config->security_access : -1;
                u32 mask = ((CustomiserInternal005f5bd0 *)&g_unk00936660)->FUN_0064b120(slot, -1, config, 0);
                config->layer_mask |= mask;
                config->layer_mask_medium |= mask;
                config->layer_mask_low |= mask;
                config->layer_mask_special |= mask;
                config->layer_mask_dead |= mask;
                data->model_flags &= 3;
                for (cat = 0; cat < 10; cat++) {
                    if (chars->piece_counts[cat] > 0) {
                        if (cat != 0 || (chars->piece_sets[2][slot->pieces[2]].flags & 1) == 0) {
                            data->model_flags |= chars->piece_sets[cat][slot->pieces[cat]].name_flags_a;
                        }
                        if ((data->model_flags & 0x80) != 0) {
                            data->model_flags |= 0x10000000;
                        }
                        config->special_flags |= chars->piece_sets[cat][slot->pieces[cat]].name_flags_b | 0x10000000;
                    }
                }
                if ((chars->piece_sets[2][slot->pieces[2]].flags & 1) != 0) {
                    config->special_flags |= 0x10;
                }
                CustomiserPiece005f3f00 *piece =
                    &((CustomiserData005f3f00 *)g_unk00936660)->piece_sets[3][((CustomiserSlot005f3f00 *)g_unk00909c80)[side].pieces[3]];
                config->default_item = PlayerItemType_FindIXFromName(piece->name);
            }
        }
        for (side = 0; side < 2; side++) {
            CustomiserData005f3f00 *icons = (CustomiserData005f3f00 *)g_unk00936660;
            if (icons != NULL) {
                ((CharData005f5bd0 *)CDataList)[icons->character_ids[side]].icon_model =
                    ((CustomiserInternal005f4b40 *)&g_unk00936660)->FUN_0064bef0(side);
            }
        }
    }
}

struct CustomiserModel {
    char pad0[3];
    u8 loaded;
};

// from lb1 gameapi/customiser_unk.cpp
i32 CustomiserCharactersLoaded() {
    CustomiserModel *a;
    CustomiserModel *b;
    a = (CustomiserModel *)APICharacterLoaded(g_unk00936660->id_a);
    b = (CustomiserModel *)APICharacterLoaded(g_unk00936660->id_b);
    if (g_unk00936660 != NULL && a != NULL && a->loaded != 0 && b != NULL) {
        return 1;
    }
    return 0;
}

struct Chars005f2af0 {
    char pad0[0x84];
    i16 ids[2];
};

// The globals from 0xacad30 on are one object: a store to a slot's state makes
// the compiler read `chars` again.
struct CustomiserSlots {
    u8 *saved;
    Chars005f2af0 *chars;
    i32 state[2];
};

#define CUSTOMISER_SLOTS ((CustomiserSlots *)&g_unklb1x00acad30)

struct Customiserlb1x006101c0 {
    i32 f0;
    char pad4[0x24];
    f32 f28;
    i32 f2c;
    i32 f30;
    char pad34[0xc];
    i32 f40;
    i32 f44;
    i32 f48;
    char pad4c[0x30];
    i32 f7c;
    char pad80[0x40];
    i32 fc0;
    i32 fc4;
    i32 fc8;
    i32 fcc;
    char padd0[0x190];
    i32 f260;
    void FUN_lb1x00672490(i32 a, i32 b);
    Customiserlb1x006101c0 *Init();
};

struct Unklb1x_610_260Item {
    char *name;
    char pad[0x18];
    char unk1c[0x10];
};

struct Unk610260Chars {
    char pad[0x38];
    Unklb1x_610_260Item *items;
};

struct CustomSetlb1x00963510 {
    const char *name;
    i32 f4;
    i32 f8;
};

struct Customiserlb1x00610360 {
    CustomSetlb1x00963510 *categories[11];
    CustomPiece005f3370 *piece_sets[11];
    i32 piece_counts[11];
    i16 character_ids[2];
    char pad88[0x170 - 0x88];
    i8 locator_indices[12];
    i8 layer_indices[12];
    char pad188[0xda4 - 0x188];
    i16 default_pieces[2][12];
    f32 x_offsets[11];
    f32 y_offsets[11];
    f32 z_offsets[11];
};

struct CustomiserInternal {
    void MenuDrawNames();
    i32 FindSetFromName(char *name);
    void FUN_0064b030(CustomPiece005f3370 *piece, NUFPAR *parser);
};

struct CustSlotlb1x_611_070 {
    i32 ptr0;
    char pad4[0xc];
    i16 v10;
    char pad12[2];
    i32 p14;
    char pad18[4];
    i32 idx1c;
    struct CustSlotHolderlb1x_611_070 *h20;
};

struct CustSlotMtlListlb1x_611_070 {
    char pad0[0xc];
    void **arr;
};

struct CustSlotHolderlb1x_611_070 {
    char pad0[4];
    CustSlotMtlListlb1x_611_070 *list;
};

struct CustSlotMtllb1x_611_070 {
    char pad0[0x74];
    i16 v74;
};

struct CustApiCharslb1x_611_070 {
    char pad0[0x1c];
    i16 *tab;
};

struct CustCategorylb1x_611_070 {
    i32 name;
};

struct CustomiserCfglb1x_611_070 {
    CustCategorylb1x_611_070 *categories[11];
    char pad2c[0x84 - 0x2c];
    i16 ids[2];
};

struct Reslb1x00610df0 {
    i32 pad0;
    i32 special[8];
};

struct Piece00610df0 {
    char pad0[0x12];
    u8 f12;
    char pad13[0x19];
};

struct CharData00610df0 {
    char pad0[0x214];
    i8 loc214;
    char pad215[3];
    i8 loc218;
};

struct Modellb1x00610df0 {
    char pad0[0x14];
    i32 poi[1];
};

struct Objlb1x00610df0 {
    char pad0[0x50];
    Modellb1x00610df0 *model;

    struct {
        char pad0[0x24];
        CharData00610df0 *data;
    } *cd;

    char pad58[0xb98 - 0x58];
    numtx_s locators[1];
    char padbd8[0x1548 - 0xbd8];
    f32 f1548;
    char pad154c[0x1574 - 0x154c];
    i32 helmet;
    char pad1578[0x15b0 - 0x1578];
    i16 id;
    char pad15b2[0x15c3 - 0x15b2];
    u8 f15c3;
    u8 f15c4;
};

struct Custlb1x00610df0 {
    char pad0[0x2c];
    Piece00610df0 *sets[11];
    i32 counts[11];
    i16 ids[2];
    char pad88[0xdd4 - 0x88];
    f32 vx[11];
    f32 vy[11];
    f32 vz[11];
};

struct World00610df0 {
    char pad0[0x12c];

    struct {
        char pad0[0xd0];
        f32 f_d0;
    } *level;
};

struct Cat005f4450 {
    char *name;
    u8 uses_special;
    i8 material_tag;
    i16 pad6;
    char *scene_file;
};

struct Cust005f4450 {
    Cat005f4450 *cats[11];
    Piece006111a0 *sets[11];
    i32 counts[11];
};

struct Mtl005f4450 {
    char pad0[0x40];
    u32 flags;
    char pad44[0x10];
    f32 f54;
    f32 f58;
    f32 f5c;
    char pad60[0x10];
    f32 f70;
    i16 f74;
    char pad76[0x9a - 0x76];
    u8 f9a;
};

#define MTL005f4450 ((Mtl005f4450 *)g_unklb1x00acaf80)
#undef world
#undef customiser
#undef world

struct Charslb1x006115a0 {
    char pad0[0x118];
    i32 v[22];

    __forceinline void Reset() {
        v[21] = v[20] = v[19] = v[18] = v[17] = v[16] = v[15] = v[14] = v[13] = v[12] = v[11] = v[10] = v[9] = v[8] = v[7] = v[6] = v[5] =
            v[4] = v[3] = v[2] = v[1] = v[0] = -1;
    }
};

struct Objlb1x00672ed0 {
    i16 Fn(i32 i);
    i32 FnSetUp(u16 *sel, i32 a, void *cfg, i32 b);
    i32 FnDist(i32 i);
};

struct CData00611850 {
    char pad0[0x16];
    i16 f16;
    char pad18[0x48 - 0x18];
};

struct Unklb1x_611_640Mtl {
    char pad0[0x74];
    u16 f74;
    char pad76[0x9a - 0x76];
    u8 f9a;
};

struct Unklb1x_611_640List {
    char pad0[0xc];
    Unklb1x_611_640Mtl **arr;
    i32 count;
};

struct Unklb1x_611_640Model {
    char pad0[3];
    u8 loaded;
    Unklb1x_611_640List *list;
};

// Mac: class VuVec (16 bytes, 16-aligned).
struct __declspec(align(16)) VuVec00612dd0 {
    f32 x, y, z, w;

    VuVec00612dd0() {
    }

    VuVec00612dd0(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }

    VuVec00612dd0(f32 ax, f32 ay, f32 az, f32 aw) {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }

    VuVec00612dd0(const f32 *p) {
        x = p[0];
        y = p[1];
        z = p[2];
        w = 1.0f;
    }

    VuVec00612dd0 operator+(const VuVec00612dd0 &o) const {
        return VuVec00612dd0(x + o.x, y + o.y, z + o.z);
    }

    VuVec00612dd0 operator-(const VuVec00612dd0 &o) const {
        return VuVec00612dd0(x - o.x, y - o.y, z - o.z);
    }

    f32 LengthSq() const {
        return x * x + y * y + z * z;
    }

    f32 Length() const {
        return NuFsqrt(LengthSq());
    }
};

struct Speciallb1x006118e0 {
    char *name;
    char pad4[0x18];
    i32 special[4];
};

struct Custlb1x006118e0 {
    char pad0[0x38];
    Speciallb1x006118e0 *specials;
    char pad3c[0x58 - 0x3c];
    i32 counts[11];
    i16 ids[2];
    char anim[2][0x48];
    char pad118[0xb88 - 0x118];
    u8 flag_b88[2];
    char padb8a[2];
    f32 f_b8c[2];
};

// Customiser from its second member on.
struct CustomiserTaillb1x006118e0 {
    Custlb1x006118e0 *chars;
    i32 state[2];
    f32 fc;
    f32 f10;
    f32 f14;
    char pad18[8];
    f32 f20;
    f32 f24;
    i32 f28[2];
    char pad30[0xcc - 0x30];
    f32 mtx[2][16];
    char pad14c[0x16c - 0x14c];
    i32 rot[2][3];
    char pad184[0x1b8 - 0x184];

    struct {
        f32 f0;
        char pad4[0x60 - 4];
    } anim[2];
};

#define CUST_TAILlb1x006118E0 ((CustomiserTaillb1x006118e0 *)&g_unk00936660)
#define CUSTlb1x006118E0 ((Custlb1x006118e0 *)g_unk00936660)

struct Objlb1x00672e50 {
    i32 Fn(i32 start, i32 cat, i32 step);
};

struct Obj0064ae30 {
    void SetRandomZ(f32 *v);
};

struct CData006118e0 {
    char pad0[0x16];
    i16 f16;
    char pad18[0x48 - 0x18];
};

struct World006118e0 {
    u8 pad0[0x2ad4 - 0x0];
    i32 **table;
};

struct CamSlotlb1x00611d20 {
    f32 x;
    f32 y;
    f32 z;
    f32 pad[13];
};

struct V4_lb1x00611d20 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct Obj0064ba80 {
    void GetModes(i32 *a, i32 *b);
};
struct Hold00612dd0;

struct Piece00612090 {
    char *name;
    char pad4[2];
    i16 f6;
    char pad8[0xa];
    u8 f12;
    char pad13;
    u32 f14;
    u32 f18;
    char pad1c[0x10];
};

struct Custlb1x00612090 {
    char pad0[0x2c];
    Piece00612090 *sets[11];
    i32 counts[11];
    i16 ids[2];
};

struct CharCfglb1x00612090 {
    char pad0[0x13c];
    u32 f13c;
    char pad140[0x14];
    i32 f154;
    i32 f158;
    i32 f15c;
    i32 f160;
    i32 f164;
    char pad168[0x62];
    i16 f1ca;
    i16 f1cc;
    char pad1ce[0x67];
    i8 f235;
};

struct CData00612090 {
    char pad0[4];
    u32 flags;
    char pad8[0xe];
    i16 f16;
    char pad18[0xc];
    CharCfglb1x00612090 *cfg;
    char pad28[0x20];
};

#define CDL ((CData00612090 *)CDataList)

void Customiser::MenuSaveAndExit() {
    PlaySfx("menuBack", 0);
    g_unk00936690 = 1;
    if (GAMEDEMO == 0 && HasChangedSinceSave()) {
        Hub_ClearStats();
        Text_FillInExtendedSaveInfo();
        if (TriggerAutoSave() != 0) {
            MenuEnd();
            return;
        }
        MenuEnd();
        NewMenu(1000, -1, -1);
        return;
    }
    MenuEnd();
}

extern f32 g_unk009367d8;

struct CustomiserInternal005f5fe0 {
    void FUN_0064bfa0(i32 i);
    void FUN_0064d020();
};

struct CustomiserTail005f5fe0 {
    u8 pad0[0xb0];
    i32 quit[2];   // 0xb0
    i32 select[2]; // 0xb8
};

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f5fe0(f32 *timer) {
    CustomiserTail005f5fe0 *obj = (CustomiserTail005f5fe0 *)&g_unk00936660;
    if (*timer > g_unk009367d8) {
        ((CustomiserInternal005f5fe0 *)obj)->FUN_0064d020();
    }
    i32 quit1 = obj->quit[1];
    i32 quit0 = obj->quit[0];
    if ((FUN_005f2a60() && quit0 == 1 && quit1 == 1) || (!FUN_005f2a60() && (quit0 || quit1))) {
        Customiser::MenuSaveAndExit();
    }
    if ((FUN_005f2a60() && obj->select[0] == 1 && obj->select[1] == 1) || (!FUN_005f2a60() && (obj->select[0] || obj->select[1]))) {
        if (obj->select[0] != 0 && g_unk_936664[0] != 2) {
            obj->select[0] = 0;
            ((CustomiserInternal005f5fe0 *)obj)->FUN_0064bfa0(0);
        }
        if (obj->select[1] != 0 && g_unk_936664[1] != 2) {
            obj->select[1] = 0;
            ((CustomiserInternal005f5fe0 *)obj)->FUN_0064bfa0(1);
        }
    }
}

struct CustItem005f60b0 {
    i32 ptr0;
    char pad4[0x10];
    i32 p14;
    char pad18[0xc];
};

struct CustOwner005f60b0 {
    char pad0[0x5224];
    CustItem005f60b0 *items[10];
    i32 slots[10];
    i32 f5274;
};

struct CustCounts005f60b0 {
    u8 gap0[0x50 - 0x0];
    i32 counts[10];
};

void NuMtlDestroy(struct MtlFlags *material);

// from lb1 gameapi/customiser_unk.cpp
void FUN_005f60b0(CustOwner005f60b0 *owner) {
    if (g_unk00936660 != NULL && g_unk00accd1c == 2) {
        g_unk00accd1c = 0;
        FUN_005f4930();
        if (owner == NULL) {
            owner = (CustOwner005f60b0 *)g_unk00accd18;
            if (owner == NULL) {
                return;
            }
        }
        for (i32 i = 0; i < 0xa; i++) {
            CustItem005f60b0 *it = owner->items[i];
            if (it != NULL) {
                for (i32 j = 0; j < ((CustCounts005f60b0 *)g_unk00936660)->counts[i]; j++, it++) {
                    if (it->ptr0 != 0) {
                        if (it->ptr0 != owner->slots[i]) {
                            NuGScnRemove((nugscn_s *)it->ptr0);
                        }
                        it->ptr0 = 0;
                    } else if (it->p14 != 0) {
                        NuTexDestroy((i32)it->p14);
                    }
                }
                if (owner->slots[i] != 0) {
                    NuGScnRemove((nugscn_s *)owner->slots[i]);
                    owner->slots[i] = 0;
                }
            }
        }
        if (owner->f5274 != 0) {
            NuGScnRemove((nugscn_s *)owner->f5274);
            owner->f5274 = 0;
        }
        g_unk00accd18 = 0;
    }
}

extern u8 *g_unk00909c80;
u8 *Unk_005f2b40(i32 idx, i32 saved);
void FUN_005f4b40(i32 a, i32 b);

// from lb1 gameapi/customiser_unk.cpp
void Customiser_UpperNames_005f61c0(void) {
    i32 i;
    i32 len;
    for (i = 0; i < 2; i++) {
        NuStrUpr((*(char **)&g_unk00909c80) + i * 0x38 + 0x14, (*(char **)&g_unk00909c80) + i * 0x38 + 0x14);
        len = NuStrLen((*(char **)&g_unk00909c80) + i * 0x38 + 0x14);
        for (; len < 0xf; len++) {
            Unk_005f2b40(i, 0)[len + 0x14] = ' ';
        }
        (*(char **)&g_unk00909c80)[i * 0x38 + 0x23] = 0;
        FUN_005f4b40(i, 0);
    }
}

extern u8 *g_unk009c59d0;
void Customiser_UpperNames_005f61c0(void);

// from lb1 gameapi/customiser_unk.cpp
struct CustomiserDefaults {
    u8 pad0[0xd60];
    u16 default_pieces[2][10]; // 0xd60
};

struct CustomiserSaved { // size 0x38
    u8 pad0[0x36];
    u8 changed; // 0x36
    u8 pad37;
};

void Customiser_CopyNames_005f6240(void) {
    if (g_unk00936660 != NULL) {
        for (i32 i = 0; i < 2; i++) {
            for (i32 k = 0; k < 10; k++) {
                u16 *current = (u16 *)Unk_005f2b40(i, 0);
                current[k] = ((CustomiserDefaults *)g_unk00936660)->default_pieces[i][k];
            }
            ((CustomiserSaved *)g_unk00909c80)[i].changed = 1;
        }
    }
    Customiser_UpperNames_005f61c0();
}

// from lb1 gameapi/customiser_unk.cpp
void Unk_005f62a0(void) {
}

struct Unklb1x_672_520View {
    i32 Get(i32 i);
};

typedef Reslb1x00610df0 Reslb1x00612960;

struct AddPartlb1x00612960 {
    void *matrix;
    u32 p4;
    f32 *vel;
    u32 pc[2];
    f32 f14;
    f32 f18;
    f32 f1c;
    u32 p20;
    i32 *special;
    u32 p28;
    u32 flags;
    u32 p30[3];
    void (*f3c)(void *);
    u32 p40[4];
    void (*f50)(void *);
    u32 p54;
    void (*f58)(void *);
    u32 p5c[16];
    f32 time_step;
    u32 pa0;
    void *owner;
    u32 pa8[12];
};

struct Slotlb1x00612960 {
    char pad0[0x14];
    i32 tbl[11];
};

struct Chrlb1x00612960 {
    char pad0[0x24];
    i8 pad24[0x217 - 0x24];
};

struct Objlb1x00612960 {
    char pad0[0x50];
    Slotlb1x00612960 *slots;
    char *pad54;
    char pad58[0x530 - 0x58];
    char pad530[0x15b0 - 0x530];
    u16 f15b0;
};

struct World00612960 {
    char pad0[0x5294];
    char *res[11];
};

struct Cvlb1x00612960 {
    char pad0[0x2c];
    char *sets[11];
    char pad58[0x84 - 0x58];
    u16 f84;
};

struct ModelRef006125f0 {
    i16 id;
    i16 pad2;
};

struct Hierlb1x006125f0 {
    char pad0[0xc];
    Mtl005f4450 **materials;
    i32 material_count;
};

struct Modellb1x006125f0 {
    i32 pad0;
    Hierlb1x006125f0 *hierarchy;
    char pad8[0x6c - 8];
};

struct ApiCharslb1x006125f0 {
    char pad0[0x18];
    Modellb1x006125f0 *models;
    i16 *tab;
};

struct Speciallb1x006125f0 {
    void *scene;
    void *special;
    void *instance;
};

struct Reslb1x006125f0 {
    void *scene;
    Speciallb1x006125f0 special;
    i32 original_tex;
    i32 tex;
    i32 pad18;
    i32 material_index;
    Modellb1x006125f0 *model;
};

#define G9C (*(char **)&g_unklb1x009c59d0)

struct CustItemlb1x00612c20 {
    i32 ptr0;
    char pad4[0x10];
    i32 p14;
    char pad18[0xc];
};

struct CustOwnerlb1x00612c20 {
    char pad0[0x5294];
    CustItemlb1x00612c20 *items[0xb];
    i32 slots[0xb];
    i32 f52ec;
};

struct CustCountslb1x00612c20 {
    char pad0[0x58];
    i32 counts[10];
};

struct Pllb1x00612dd0 {
    char pad0[0x5c];
    f32 pos[3];
    char pad68[0x1fc - 0x68];
    u8 f1fc;
    char pad1fd[0x15b0 - 0x1fd];
    i16 id;
};

struct Hold00612dd0 {
    f32 pos[3];
    f32 pad0c[13];
};

struct Nearlb1x00612dd0 {
    i32 active;
    f32 f4;
    i32 pad8[22];
};

struct WorldHdrlb1x00612dd0 {
    char pad0[0x12c];
    char *level;
};

#define PLlb1x00612DD0(n) ((Pllb1x00612dd0 *)Player[n])

struct Custlb1x006130b0Obj {
    void GetModes(i32 *a, i32 *b);
    i32 Check(i32 i);
    void Fn(f32 dt, i32 i);
    void Seek(i32 *value, i32 target, i32 rate);
};

struct __declspec(align(16)) Vec006130b0 { // VuVec
    f32 x, y, z, w;

    Vec006130b0() {
    }

    Vec006130b0(f32 a, f32 b, f32 c) {
        x = a;
        y = b;
        z = c;
    }

    Vec006130b0 operator*(f32 s) const {
        return Vec006130b0(x * s, y * s, z * s);
    }

    Vec006130b0 &operator=(const Vec006130b0 &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }

    Vec006130b0 &operator+=(const Vec006130b0 &v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
};

struct Piece006130b0 {
    char *name;
    i32 availability_flags;
    i16 weapon_model; // 0x08
    u8 pada[0x28 - 0xa];
};

struct Packetlb1x006130b0 {
    u8 pad0[0x36];
    u16 animation_index;     // 0x36
    u16 previous_animation;  // 0x38
    u16 requested_animation; // 0x3a
    u8 pad3c[0x48 - 0x3c];
};

struct Custlb1x_613_0b0 {
    Cat005f4450 *categories[11];
    Piece006130b0 *piece_sets[11];           // 0x2c
    i32 piece_counts[11];                    // 0x58
    i16 character_ids[2];                    // 0x84
    Packetlb1x006130b0 animation_packets[2]; // 0x88
    i32 texture_ids[2][11];                  // 0x118
    u8 pad170[0xb88 - 0x170];
    u8 animation_state[2]; // 0xb88
};

struct Save006130b0 { // 0x3c
    u16 pieces[29];
    u8 b3a;
    u8 b3b;
};

struct Objlb1x_613_0b0 {
    u8 pad0[0xce];
    u16 animation; // 0xce
};

#define CUSTlb1x006130B0 ((Custlb1x_613_0b0 *)g_unk00936660)

struct Unklb1x_672_310View {
    u32 Mask(u16 *idx, i32 sel, i32 unused, i32 mode);
};

struct Unklb1x_672_3e0View {
    i32 Select(i32 arg);
};

struct Unklb1x_672_460View {
    i32 Check(i32 i);
};

struct Clslb1x00673be0 {
    void Fn(i32 a);
};

struct Reslb1x006137e0 {
    i32 f0;
    i32 special[8];
};

struct World006137e0 {
    u8 pad0[0x2ac0 - 0x0];
    void *lights;
    char p9c45e4[0x2b08 - 0x2af8];
    i32 **table;
    u8 pad2ad8[0x5260 - 0x2ad8];
    Reslb1x006137e0 *specials[11];
};

struct Modellb1x006137e0 {
    char pad0[3];
    u8 loaded;
    char pad4[0x10];
    i32 poi[1];
};

struct Catlb1x006137e0 {
    char *name;
    u8 uses_special;
};

struct Custlb1x006137e0 {
    Catlb1x006137e0 *cats[11];
    char pad2c[0x58 - 0x2c];
    i32 counts[11];
    i16 ids[2];
    char anim[2][0x48];
    char pad118[0x188 - 0x118];
    f32 mtx[40][16];
    u8 flag_b88[2];
    char padb8a[0xdd4 - 0xb8a];
    f32 vx[11];
    f32 vy[11];
    f32 vz[11];
};

#define CUSTlb1x006137E0 ((Custlb1x006137e0 *)g_unk00936660)
struct VuVector;

struct nuvec_s;
#define SETROWlb1x006137E0(v, i, joint)                                                                                                    \
    NuVec4Set(v, CUSTlb1x006137E0->mtx[i * 20 + joint][12], CUSTlb1x006137E0->mtx[i * 20 + joint][13],                                     \
              CUSTlb1x006137E0->mtx[i * 20 + joint][14], CUSTlb1x006137E0->mtx[i * 20 + joint][15])

// The customiser settings object at 0xacad30, as this function sees it.
struct Clslb1x00674420 {
    void Fn();
};

struct Clslb1x00674610 {
    void Fn(i32 a);
};

struct Objlb1x00614400 {
    char pad0[0xc0];
    i32 fc0[2]; // 0xc0
    i32 fc8[2]; // 0xc8
};

struct Playerlb1x00614400 {
    char pad0[0x1fc];
    u32 pad1fc : 7;
    u32 active : 1;
};

struct Charslb1x00614650 {
    char pad0[0x84];
    i16 ids[2];
    char anim[2][0x48];
    char pad118[0xb88 - 0x118];
    u8 flag_b88[2];
    u8 padb8a[2];
    f32 f_b8c[2];
};
