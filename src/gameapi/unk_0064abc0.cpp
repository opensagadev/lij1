// gameapi/unk_0064abc0.cpp: the customiser menu. TU of unknown name, found by its header-static copies.

#include <new>
#include <stdio.h>
#include <stdlib.h>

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
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char *g_unk0093a9d4[15] = {"MenuIcon_Hat",    "MenuIcon_Hair",       "MenuIcon_Head", "MenuIcon_Weapons",    "MenuIcon_Arms",
                           "MenuIcon_Hands",  "MenuIcon_Cape",       "MenuIcon_Body", "MenuIcon_Underpants", "MenuIcon_Legs",
                           "MenuIcon_Random", "MenuIcon_ChangeName", "MenuIcon_Swap", "MenuIcon_TestDrive",  "MenuIcon_Exit"};

// 23 bytes, m in ecx, v in eax.
void Unk_InlineUser_0064ab40(f32 *dst, f32 *src) {
    NuMtxCopyInline(dst, src);
}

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

extern char g_unk008394e8[];

f32 Unk_InlineUser_0064aa00(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_0064aa10(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

void Unk_InlineUser_0064aa50(f32 *out, f32 *a, f32 *b) {
    NuVecAddInline(out, a, b);
}

void Unk_InlineUser_0064aa70(f32 *out, f32 *a, f32 *b) {
    NuVecSubInline(out, a, b);
}

void Unk_InlineUser_0064aa90(f32 *dst, f32 *src, f32 s) {
    NuVecScaleInline(dst, src, s);
}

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
    NuVecCrossInline(&r.x, (f32 *)&x, (f32 *)&v.x);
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

NameFlag0064b030 g_nameFlags0064b030[9] = {{"bountyhunter", 0x1000000},
                                           {"combat_roll", 0, 0x40000000},
                                           {"zipup", 0x100000},
                                           {"jedi", 8},
                                           {"sith", 12, 2},
                                           {"blaster", 0x100080, 0x40000000},
                                           {"alreadygothat", 0, 16},
                                           {"stormtrooperhelmet", 0, 0x40000},
                                           {0}};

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

extern "C" i32 GAMEDEMO;
extern "C" i32 Game_100PercentComplete();
i32 InCollectList_Index(i32 id, struct CollectEntry_s *list, i32 count);
extern "C" i32 Collection_Got(i32 id);
i32 FUN_00615650(i32 a, u32 mask);
extern "C" GameObject_s *Player[8];
extern "C" i32 FreePlay;
extern "C" i32 StartupGameFlag0;
extern char HubMissionActive0;
extern char HubMissionActive1;
extern i16 HubFreePlayModel[2];
extern f32 HubBlipL[8];
extern GAMEPAD_s GamePad[64];
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
extern u32 g_unk00933178;
extern u32 g_unk0093317c;
extern "C" f32 ICONX;
extern "C" f32 STATSPOSY;
extern "C" f32 MissionPlayerIconSize;
extern "C" i32 menu_flash;
extern "C" WORLDINFO_s *WORLD;
extern char *g_unk0090995c[];
extern char *g_unk00909960;
extern nuvec_s g_unk00936724[2];
extern u16 g_unk00936740[2];
extern i32 g_unk009361e8;
extern i32 g_unk009361f8;

extern "C" f32 g_unk00a90c38; // seconds since the level started

struct GAMECAMERA_s {
    u8 pad0[0xb8];
    f32 render_mtx[16]; // 0xb8
    u8 padf8[0x11c - 0xf8];
    nuvec_s position; // 0x11c
};

extern "C" GAMECAMERA_s *GameCam;

struct CHARACTERDATA { // size 0x48
    u8 pad0[0x16];
    i16 icon_model;
    u8 pad18[0x48 - 0x18];
};

extern "C" CHARACTERDATA *CDataList;

f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 Customiser_GetSlotState_005f2af0(i32 i);
void Unk_005f2ad0(i32 i, i32 state);
u8 *Unk_005f2b40(i32 idx, i32 saved);
void FUN_005f4b40(i32 a, i32 b);
void FUN_005f5bd0(void);
void FUN_005b29e0(GameObject_s *object, i32 direction, i32 a3);
char *FUN_005b1990(i32 model, GameObject_s *object, char *buffer, i32 a4);
i16 PlayerItemType_FindIXFromName(char *name);
struct PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 NuVideoGetAspect(void);
i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" f32 NuAtan2(f32 y, f32 x);
extern "C" void NewBuzzFrames(struct nupad_s *pad, i32 frames, i32 ignored);
extern "C" void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 a4);
extern "C" struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, f32 scale, nuvec_s *target_position, f32 target_scale,
                                                u8 red, u8 green, u8 blue, u32 flags, f32 duration);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 align, u8 red, u8 green, u8 blue,
                            f32 a12, i32 a13, void *a14, i32 a15, i32 a16);
extern "C" i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 xrot, u16 yrot, u16 zrot,
                                 nuhspecial_s *special, i32 a11, f32 alpha);
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, struct numtx_s *matrix, f32 alpha);

struct __declspec(align(16)) MenuVec {
    f32 x, y, z, w;
};

struct CustomiserWorld {
    u8 pad0[0x130];
    char *p130;
    u8 pad134[0x5224 - 0x134];
    char *arr5224[10];
};

struct Unk6723e0Player {
    char pad0[0x1fc];
    u32 flags1fc;

    u32 Bit7() const {
        return (flags1fc >> 7) & 1;
    }
};

static f32 g_unk0093ab20 = 5.0f;
static f32 g_unk0093ab24 = 10.0f;
static f32 g_unk0093ab28 = 1.0f;

struct MenuAcceleration {
    f32 v[2];

    MenuAcceleration() {
        v[0] = g_unk0093ab28;
        v[1] = g_unk0093ab28;
    }
};

enum MenuItemType {
    MENUITEM_HAT,
    MENUITEM_HAIR,
    MENUITEM_HEAD,
    MENUITEM_WEAPON,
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

static __inline i32 GetPadSlot(i32 pad, i32 swapped) {
    if ((!HubMissionActive0 || !HubMissionActive1) && swapped != 0) {
        return (pad + 1) % 2;
    }
    return pad;
}

struct CustomiserPiece { // size 0x28
    char *name;
    i16 id4;
    i16 id6;
    u8 pad8[0x11 - 0x8];
    u8 b11;
    u16 flags12;
    u32 f14;
    u8 pad18[0x28 - 0x18];
};

struct CustomiserCategory {
    char pad0[4];
    char b4;
};

struct CustomiserPieces {
    CustomiserCategory *categories[10];
    CustomiserPiece *lists[10]; // 0x28
    i32 counts[10];             // 0x50
    i16 character_ids[2];       // 0x78
    u8 pad7c[0x168 - 0x7c];
    i8 locators[10]; // 0x168
};

struct CustomiserSelection { // size 0x38
    u16 pieces[10];
    char name[0x22];
    u8 use_hat; // 0x36
};

struct CustomiserRecord { // size 0x30
    i32 free_play;
    i32 character_id;
    u8 pad8[0x10 - 0x8];
    f32 position[4];
    i32 angle;
    i32 f24;
    u8 pad28[0x30 - 0x28];
};

struct CustomiserInternal {
    CustomiserPieces *pieces;
    u8 pad4[0x14 - 0x4];
    f32 f14[2];
    u8 pad1c[0x24 - 0x1c];
    f32 alpha;     // 0x24
    i32 cursor[2]; // 0x28
    u8 pad30[0x3c - 0x30];
    i32 category[2]; // 0x3c
    i32 active;      // 0x44
    i32 item[2];     // 0x48
    f32 target[2];   // 0x50
    f32 current[2];  // 0x58
    f32 speed[2];    // 0x60
    f32 move[2];     // 0x68
    i32 swapped;     // 0x70
    i32 enabled[15]; // 0x74
    i32 leaving[2];  // 0xb0
    i32 testing[2];  // 0xb8
    i32 has_hair;    // 0xc0
    u8 padc4[0xf0 - 0xc4];
    CustomiserRecord records[2]; // 0xf0

    CustomiserPieces *Pieces() {
        return pieces;
    }

    CustomiserInternal();
    i32 Available(CustomiserPiece *piece);
    u32 FUN_0064b120(CustomiserSelection *selection, i32 category, void *character, i32 mode);
    i32 FindNth(i32 n);
    i32 Sum();
    i32 Select(i32 arg);
    void FUN_0064b380(i32 i);
    void FUN_0064b430(i32 i, i32 wanted);
    i32 FUN_0064b4c0(i32 i);
    void FUN_0064b4e0(i32 i);
    char *MenuGetItemName(MenuItemType type);
    void FUN_0064b800(VuVec *pos, VuVec *forward, VuVec *right, VuVec *up);
    void FUN_0064b930(VuVec *pos, f32 scale, i32 type);
    void GetModes(i32 *a, i32 *b);
    void FUN_0064bb30(i32 i, i32 step);
    i32 FUN_0064bc00(i32 category, i32 index);
    i32 FUN_0064bc80(CustomiserPiece *piece);
    i32 FindSetFromName(char *name);
    i32 FUN_0064bdb0(i32 category, i32 index);
    i32 FUN_0064be70(i32 start, i32 category, i32 step);
    i32 FUN_0064bef0(i32 i);
    void FUN_0064bfa0(i32 i);
    void FUN_0064c0f0();
    void MenuDrawItem(nuvec_s *pos, f32 scale, i32 type);
    void MenuDrawNames();
    void FUN_0064c900(i32 i);
    void RandomizeCharacter(i32 i);
    void FUN_0064ccf0(i32 i);
    void FUN_0064ce10(i32 i, i32 step);
    void FUN_0064d020();
};

inline CustomiserInternal::CustomiserInternal() : has_hair(1) {
    FUN_0064b430(0, 0xe);
    FUN_0064b430(1, 0xe);
    swapped = 0;
    alpha = 0.0f;
    category[0] = category[1] = 0;
    cursor[0] = cursor[1] = 0;
}

CustomiserInternal g_unk00936660;

i32 CustomiserInternal::Available(CustomiserPiece *e) {
    if (GAMEDEMO) {
        if (!(e->flags12 & 0x10)) {
            goto ok;
        }
        return 0;
    }
    if ((e->flags12 & 0x180) && !Game_100PercentComplete()) {
        return 0;
    }
    if ((u16)e->id4 != 0xffff) {
        if (InCollectList_Index(e->id4, 0, 0) == -1) {
            goto ok;
        }
        if (!Collection_Got(e->id4)) {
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

// The layers that the locators of the categories use: without one category, or with it alone.
u32 CustomiserInternal::FUN_0064b120(CustomiserSelection *selection, i32 category, void *character, i32 mode) {
    u32 mask = 0;
    for (i32 i = 0; i < 10; i++) {
        if (pieces->locators[i] != -1) {
            if ((mode == 0 && i != category) || (mode == 1 && i == category)) {
                mask |= 1 << pieces->locators[i];
            }
        }
    }
    return mask;
}

i32 CustomiserInternal::FindNth(i32 n) {
    i32 count = 0;
    for (i32 i = 0; i < 15; i++) {
        if (enabled[i] != 0) {
            if (count == n) {
                return i;
            }
            count++;
        }
    }
    return 15;
}

i32 CustomiserInternal::Sum() {
    i32 s = 0;
    for (i32 i = 0; i < 15; i++) {
        s += enabled[i];
    }
    return s;
}

i32 FUN_0064b290(i32 player, i32 character_id) {
    for (i32 i = 0; i <= CHARCOUNT; i++) {
        if (Player[player]->type15b0 == character_id) {
            break;
        }
        FUN_005b29e0(Player[player], -1, 0);
    }
    return Player[player]->type15b0 == character_id;
}

i32 CustomiserInternal::Select(i32 arg) {
    u32 p1 = ((Unk6723e0Player *)Player[0])->Bit7();
    Unk6723e0Player *q = (Unk6723e0Player *)Player[1];

    if (p1 && (q->flags1fc & 0x80)) {
        return arg;
    }
    if (((Unk6723e0Player *)Player[0])->Bit7()) {
        if (swapped && arg == 1) {
            return 0;
        }
        if (!swapped && arg == 0) {
            return 0;
        }
    }
    if (((Unk6723e0Player *)Player[1])->Bit7()) {
        if (swapped && arg == 0) {
            return 1;
        }
        if (!swapped && arg == 1) {
            return 1;
        }
    }
    return -1;
}

// Puts the player back where the test drive began.
void CustomiserInternal::FUN_0064b380(i32 i) {
    i32 player = Select(i);
    if (player < 0) {
        return;
    }
    FreePlay = 1;
    FUN_0064b290(player, records[i].character_id);
    Player[player]->position = *(nuvec_s *)records[i].position;
    Player[player]->yaw58 = (u16)records[i].angle;
    Player[player]->facing_angle = Player[player]->yaw58;
    FreePlay = records[i].free_play;
    testing[i] = 0;
    Unk_005f2ad0(i, 0);
}

// Moves the wheel of player i to an item.
void CustomiserInternal::FUN_0064b430(i32 i, i32 wanted) {
    i32 total = Sum();
    for (i32 n = 0; n < total; n++) {
        if (FindNth(n) == wanted) {
            item[i] = wanted;
            target[i] = current[i] = (f32)n;
        }
    }
}

// The item in front, or 15 while the wheel turns.
i32 CustomiserInternal::FUN_0064b4c0(i32 i) {
    if (speed[i] == 0.0f) {
        return item[i];
    }
    return 0xf;
}

// Turns the wheel.
void CustomiserInternal::FUN_0064b4e0(i32 i) {
    i32 slot = i;
    f32 previous = current[slot];
    if (move[slot] != 0.0f) {
        i32 step;
        if (move[slot] > 0.0f) {
            step = 1;
        } else {
            step = -1;
        }
        target[slot] = (f32)((i32)(current[slot] + 0.5) + step);
    }
    static MenuAcceleration acceleration;
    f64 wanted;
    if (move[slot] != 0.0f) {
        f32 v = acceleration.v[slot];
        v += FRAMETIME * g_unk0093ab24;
        acceleration.v[slot] = v;
        acceleration.v[slot] = v < g_unk0093ab20 ? v : g_unk0093ab20;
        if (move[slot] != 0.0f) {
            wanted = current[slot] + move[slot];
        } else {
            wanted = target[slot];
        }
    } else {
        wanted = target[slot];
    }
    f32 *p = &current[slot];
    *p = SeekLinearF(*p, wanted, acceleration.v[slot] * FRAMETIME);
    speed[slot] = (*p - previous) / FRAMETIME;
    if (current[slot] == target[slot] && move[slot] == 0.0f) {
        acceleration.v[slot] = g_unk0093ab28;
        speed[slot] = 0.0f;
        i32 n = Sum();
        while (current[slot] < 0.0f) {
            current[slot] += (f32)n;
        }
        while (current[slot] >= (f32)n) {
            current[slot] -= (f32)n;
        }
        target[slot] = current[slot];
        FUN_0064b430(slot, FindNth((i32)current[slot] % n));
        if (speed[slot] == 0.0f && item[slot] < 10) {
            category[slot] = speed[slot] != 0.0f ? 0xf : item[slot];
        }
    }
}

char *CustomiserInternal::MenuGetItemName(MenuItemType type) {
    switch (type) {
        case MENUITEM_HAT:
            return "Hat";
        case MENUITEM_HAIR:
            return "Hair";
        case MENUITEM_HEAD:
            return "Head";
        case MENUITEM_WEAPON:
            return "Weapon";
        case MENUITEM_ARMS:
            return "Arms";
        case MENUITEM_HANDS:
            return "Hands";
        case MENUITEM_CAPE:
            return "Cape";
        case MENUITEM_BODY:
            return "Body";
        case MENUITEM_UNDERPANTS:
            return "Underpants";
        case MENUITEM_LEGS:
            return "Legs";
        case MENUITEM_RANDOM:
            return "[Random]";
        case MENUITEM_NAME:
            return "[Name]";
        case MENUITEM_SWAP:
            return "[Swap]";
        case MENUITEM_TEST:
            return "[Test]";
        case MENUITEM_EXIT:
            return "[Exit]";
    }
    return "!UNKNOWN!";
}

void CustomiserInternal::FUN_0064b800(VuVec *pos, VuVec *forward, VuVec *right, VuVec *up) {
    MenuVec r;
    MenuVec camera;
    MenuVec cross;
    camera.x = GameCam->position.x;
    camera.y = GameCam->position.y;
    camera.z = GameCam->position.z;
    r.x = camera.x - pos->x;
    r.y = camera.y - pos->y;
    r.z = camera.z - pos->z;
    forward->x = r.x;
    forward->y = r.y;
    forward->z = r.z;
    forward->w = r.w;
    f32 slope = forward->x / forward->z;
    f32 length = NuFsqrt(1.0f / (slope * slope + 1.0f));
    right->x = length;
    right->y = 0.0f;
    right->z = -length * slope;
    NuVecCrossInline(&cross.x, &forward->x, &right->x);
    up->x = cross.x;
    up->y = cross.y;
    up->z = cross.z;
    up->w = cross.w;
    NuVec4NormInline(&up->x, &up->x);
    if (up->y < 0.0f) {
        right->x *= -1.0;
        right->y *= -1.0;
        right->z *= -1.0;
        up->x *= -1.0;
        up->y *= -1.0;
        up->z *= -1.0;
    }
}

static f32 g_unk0093ab2c = 2.1f;
static f32 g_unk0093ab30 = 0.75f;

void CustomiserInternal::FUN_0064b930(VuVec *pos, f32 scale, i32 type) {
    if (type <= 9) {
        VuVec forward;
        VuVec right;
        VuVec up;
        FUN_0064b800(pos, &forward, &right, &up);
        f32 uy = up.y;
        f32 s = scale * g_unk0093ab30 * g_unk0093ab2c;
        MenuVec d;
        f32 ux = up.x;
        f32 uz = up.z;
        d.x = ux * s;
        d.y = uy * s;
        d.z = uz * s;
        MenuVec p;
        p.x = pos->x + d.x;
        p.y = pos->y + d.y;
        p.z = pos->z + d.z;
        AddGameMessage(g_unk0090995c[0], (nuvec_s *)&p, g_unk0093ab30, 0, g_unk0093ab30, 255, 255, 255, 0x87, 0.0f);
        MenuVec q;
        q.x = pos->x - d.x;
        q.y = pos->y - d.y;
        q.z = pos->z - d.z;
        p.x = q.x;
        p.y = q.y;
        p.z = q.z;
        p.w = q.w;
        AddGameMessage(g_unk00909960, (nuvec_s *)&p, g_unk0093ab30, 0, g_unk0093ab30, 255, 255, 255, 0x87, 0.0f);
    }
}

void CustomiserInternal::GetModes(i32 *a, i32 *b) {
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

i32 __stdcall Unk_NextSlotState_0064bae0(i32 i) {
    return (Customiser_GetSlotState_005f2af0(i) + 1) % 3;
}

static f32 g_unk0093ab34 = 0.25f;
static f32 g_unk00ad4a50;

static i32 FUN_0064bb00(void) {
    if (g_unk00a90c38 - g_unk00ad4a50 < g_unk0093ab34) {
        return 0;
    }
    g_unk00ad4a50 = g_unk00a90c38;
    return 1;
}

static f32 g_unk0093ab38 = 1.0f;

// Left and right.
void CustomiserInternal::FUN_0064bb30(i32 i, i32 step) {
    if (Customiser_GetSlotState_005f2af0(i) == 0) {
        move[i] = 0.0f;
        if (abs(step) < 10 && step != 0) {
            testing[i] = 0;
            leaving[i] = 0;
            move[i] = step > 0 ? g_unk0093ab38 : -g_unk0093ab38;
        }
        return;
    }
    if (step == 0) {
        return;
    }
    if (!FUN_0064bb00()) {
        return;
    }
    cursor[i] += step;
    while (cursor[i] < 0) {
        cursor[i] += 15;
    }
    cursor[i] %= 15;
}

i32 CustomiserInternal::FUN_0064bc00(i32 a, i32 b) {
    if (a == 3) {
        return 1;
    }
    CustomiserWorld *w = (CustomiserWorld *)WorldInfo_CurrentlyActive();
    if (w == 0 || w->p130 == 0 || !(w->p130[0x7c] & 0x40)) {
        return 1;
    }
    char *base = w->arr5224[a];
    if (base == 0) {
        return 0;
    }
    char *sp = base + b * 0x24;
    if (pieces->categories[a]->b4 != 0) {
        if (NuSpecialExistsFn((nuhspecial_s *)(sp + 4)) == 0) {
            return 0;
        }
    } else if (*(i32 *)(sp + 0x14) == 0) {
        return 0;
    }
    return 1;
}

i32 CustomiserInternal::FUN_0064bc80(CustomiserPiece *piece) {
    if ((piece->flags12 & 0x180) && !Game_100PercentComplete()) {
        return 0;
    }
    return 1;
}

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

// Whether a piece can be chosen.
i32 CustomiserInternal::FUN_0064bdb0(i32 a, i32 b) {
    if (StartupGameFlag0 != 0) {
        if (a == 6) {
            return 0;
        }
        if (a == 3) {
            CustomiserPiece *piece = &Pieces()->lists[a][b];
            i32 ix = PlayerItemType_FindIXFromName(piece->name);
            return PlayerItemType_FindFromIx(ix) != 0;
        }
    }
    i32 exists = FUN_0064bc00(a, b);
    i32 checked = FUN_0064bc80(&Pieces()->lists[a][b]);
    i32 available = Available(&Pieces()->lists[a][b]);
    if (exists && checked && available) {
        return 1;
    }
    return 0;
}

// The next usable piece.
i32 CustomiserInternal::FUN_0064be70(i32 start, i32 cat, i32 step) {
    i32 n = pieces->counts[cat];
    if (pieces != 0) {
        i32 i = 0;
        if (n > 0) {
            i32 cur = start;
            do {
                cur += step;
                if (step > 0 && cur >= n) {
                    cur = 0;
                } else if (step < 0 && cur < 0) {
                    cur = n - 1;
                }
                if (FUN_0064bdb0(cat, cur) != 0) {
                    break;
                }
                i++;
            } while (i < n);
            return cur;
        }
        return start;
    }
    return start;
}

i32 CustomiserInternal::FUN_0064bef0(i32 i) {
    CustomiserSelection *e = (CustomiserSelection *)Unk_005f2b40(i, 0);
    i32 v = -1;
    if (e->use_hat != 0 && !(pieces->lists[0][e->pieces[0]].flags12 & 0x20) && !(pieces->lists[2][e->pieces[2]].flags12 & 1)) {
        v = pieces->lists[0][e->pieces[0]].id6;
        if (v == -1) {
            v = pieces->lists[0][e->pieces[0]].id4;
        }
    }
    if (v == -1) {
        v = pieces->lists[1][e->pieces[1]].id6;
        if (v == -1) {
            v = pieces->lists[1][e->pieces[1]].id4;
        }
    }
    if (v != -1) {
        return CDataList[v].icon_model;
    }
    return g_unk009361f8;
}

struct Mtx_0064bf80 {
    f32 m[16];
    void FUN_0064bf80();
};

void Mtx_0064bf80::FUN_0064bf80() {
    MtxCopy_0064aae0(m, (f32 *)&vumtx_identity);
}

u16 *FUN_0064bf90(i32 i) {
    return &g_unk00936740[i];
}

// Starts the test drive.
void CustomiserInternal::FUN_0064bfa0(i32 i) {
    i32 player = Select(i);
    if (player < 0) {
        return;
    }
    Unk_005f2ad0(i, 2);
    records[i].free_play = FreePlay;
    records[i].character_id = Player[player]->type15b0;
    nuvec_s *v = &Player[player]->position;
    NuVec4Set(records[i].position, v->x, v->y, v->z, 1.0f);
    records[i].angle = (u16)Player[player]->facing_angle;
    records[i].f24 = 0;
    FUN_005f5bd0();
    FreePlay = 1;
    i32 character_id = pieces->character_ids[i];
    if (FUN_0064b290(player, character_id) == 0) {
        FUN_0064b380(i);
        return;
    }
    FreePlay = 0;
    Player[player]->position = g_unk00936724[i];
    Player[player]->facing_angle = g_unk00936740[i];
    Player[player]->yaw58 = Player[player]->facing_angle;
    leaving[player] = 1;
}

void CustomiserInternal::FUN_0064c0f0() {
    for (i32 i = 0; i < 2; i++) {
        if (Customiser_GetSlotState_005f2af0(i) == 2) {
            FUN_0064b380(i);
        }
    }
    for (i32 i = 0; i < 15; i++) {
        enabled[i] = 1;
    }
    if (has_hair != 0) {
        enabled[1] = 0;
    }
    enabled[14] = 0;
    if (StartupGameFlag0 != 0) {
        enabled[6] = 0;
    }
    if ((HubMissionActive0 && HubMissionActive1) || (!HubMissionActive0 && !HubMissionActive1)) {
        enabled[12] = 0;
    }
    leaving[1] = 0;
    leaving[0] = 0;
    testing[1] = 0;
    testing[0] = 0;
}

static f32 g_unk0093ab3c = 0.15f;

void CustomiserInternal::MenuDrawItem(nuvec_s *pos, f32 scale, i32 type) {
    __declspec(align(16)) f32 cam[16];
    __declspec(align(16)) f32 m1[16];
    __declspec(align(16)) f32 m3[16];
    nuhspecial_s special;
    NuMtxCopyInline(cam, GameCam->render_mtx);
    NuMtxSetTransInline(cam, (f32 *)&VuVec_Zero);
    if (NuSpecialFind(*(nugscn_s **)((char *)WORLD + 0x5274), &special, g_unk0093a9d4[type], 1) != 0) {
        MtxCopy_0064aae0(m1, (f32 *)&vumtx_identity);
        m1[0] = scale;
        m1[5] = scale;
        m1[10] = scale;
        m1[15] = 1.0f;
        MtxMul_0064abe0(m3, m1, cam);
        MtxCopy_0064aae0(m1, m3);
        NuMtxSetTransInline(m1, (f32 *)pos);
        NuSpecialDrawAtAlpha(&special, (numtx_s *)m1, 1.0f);
        return;
    }
    AddGameMessage(MenuGetItemName((MenuItemType)type), pos, g_unk0093ab3c, 0, 0.0f, 255, 255, 255, 0x87, 0.0f);
}

static f32 g_unk0093ab40 = 0.07f;
static f32 g_unk0093ab44 = 0.25f;
static f32 g_unk0093ab48 = 0.9f;
static f32 g_unk0093ab4c = 0.7f;
static f32 g_unk0093ab50 = 0.075f;
static f32 g_unk0093ab54 = 0.05f;
static f32 g_unk0093ab58 = 0.5f;

void CustomiserInternal::MenuDrawNames() {
    static f32 sx = ICONX + 0.07f;
    static f32 sy = -STATSPOSY;
    static f32 sx2 = ICONX;
    static f32 sy2 = sy + 0.205f;
    static f32 sc = g_unk0093ab58 * 0.75f;
    i32 red[2] = {0, 0x7f};
    i32 green[2] = {0xbf, 0xff};
    i32 blue[2] = {0xff, 0};
    if (pieces == 0 || alpha <= 0.0f) {
        return;
    }
    i32 pl;
    i32 count;
    GetModes(&pl, &count);
    if (count == 1 && swapped != 0) {
        pl = (pl == 0);
    }
    f32 step = g_unk0093ab54;
    if (NuVideoGetAspect() != 0) {
        step *= 0.8f;
    }
    for (i32 n = 0; n < count; n++) {
        f32 tx;
        f32 px;
        if (pl == 0) {
            tx = -sx;
            px = -sx2;
        } else {
            tx = sx;
            px = sx2;
        }
        f32 cx = tx;
        u32 align = (pl != 0 ? 6 : 0) + 2;
        if (Customiser_GetSlotState_005f2af0(pl) == 1) {
            char c[2] = {0, 0};
            i32 last = 15;
            do {
                if (((CustomiserSelection *)Unk_005f2b40(pl, 0))->name[last - 1] != ' ') {
                    break;
                }
                last--;
            } while (last > 0);
            i32 rev = 15;
            while (rev != 0) {
                i32 ci = pl != 0 ? rev - 1 : 15 - rev;
                c[0] = ((CustomiserSelection *)Unk_005f2b40(pl, 0))->name[ci];
                if (ci == cursor[pl]) {
                    u32 sh = menu_flash != 0 ? 0xff - 0x40 : 0xff;
                    SmartTextEx(g_unk0090995c[0], cx, sy + g_unk0093ab50, 1.0f, sc, sc, sc, align, sh, sh, sh, 1.0f, 1, 0, 0, 0x80);
                    SmartTextEx(g_unk00909960, cx, sy - g_unk0093ab50, 1.0f, sc, sc, sc, align, sh, sh, sh, 1.0f, 1, 0, 0, 0x80);
                } else if (ci > cursor[pl] && ci >= last && c[0] == ' ') {
                    c[0] = '.';
                }
                f32 wide = c[0] == 'W' ? g_unk0093ab4c : 1.0f;
                f32 sz = wide * g_unk0093ab58;
                f32 narrow = c[0] == 'M' ? g_unk0093ab48 : 1.0f;
                SmartTextEx(c, cx, sy, 1.0f, sz * narrow, g_unk0093ab58, g_unk0093ab58, align, (u8)red[pl], (u8)green[pl], (u8)blue[pl],
                            0.75f, 2, 0, 0, (i32)(alpha * 128.0));
                rev--;
                cx += pl != 0 ? -step : step;
            }
        } else {
            char name[16];
            FUN_005b1990(pieces->character_ids[pl], 0, name, 0);
            SmartTextEx(name, tx, sy, 1.0f, g_unk0093ab58, g_unk0093ab58, g_unk0093ab58, align, (u8)red[pl], (u8)green[pl], (u8)blue[pl],
                        0.75f, 2, 0, 0, (i32)(alpha * 128.0));
            if (leaving[pl] != 0 || testing[pl] != 0) {
                SmartTextEx("waiting...", tx, sy + g_unk0093ab40, 1.0f, g_unk0093ab44, g_unk0093ab44, g_unk0093ab44, align, (u8)red[pl],
                            (u8)green[pl], (u8)blue[pl], 0.75f, 2, 0, 0, (i32)(alpha * 128.0));
            }
        }
        f32 fade = (1.0f - f14[pl]) * alpha;
        DrawPanel3DObject(px, sy2, 1.0f, MissionPlayerIconSize, MissionPlayerIconSize, MissionPlayerIconSize, 0, 0, 0,
                          (nuhspecial_s *)(g_unk009361e8 * 0x10 + *(i32 *)((char *)WORLD + 0x2ad0)), 0, fade);
        i32 icon = FUN_0064bef0(pl);
        if (icon != -1) {
            if (icon != g_unk009361f8) {
                icon++;
            }
            DrawPanel3DObject(px, sy2, 1.0f, MissionPlayerIconSize, MissionPlayerIconSize, MissionPlayerIconSize, 0, 0, 0,
                              (nuhspecial_s *)(icon * 0x10 + *(i32 *)((char *)WORLD + 0x2ad0)), 0, fade);
        }
        pl++;
    }
}

static f32 g_unk0093ab5c = 0.03f;
static f32 g_unk0093ab60 = 0.15f;
static f32 g_unk0093ab64 = 0.8f;
static f32 g_unk0093ab68 = 1.5f;
static f32 g_unk0093ab6c = 8.0f;
static f32 g_unk0093ab70 = 0.05f;
static f32 g_unk0093ab74 = 0.2f;

static f32 CustomiserFabs(f32 value) {
    i32 bits = *(i32 *)&value & 0x7fffffff;
    f32 result = *(f32 *)&bits;
    return result;
}

// Draws the wheel.
void CustomiserInternal::FUN_0064c900(i32 a) {
    if (active == 0) {
        return;
    }
    FUN_0064b4e0(a);
    i32 n = Sum();
    MenuVec centre;
    MenuVec pos;
    MenuVec dir;
    f32 *src = &g_unk00936724[a].x;
    f32 *dst = &centre.x;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    pos.x = GameCam->position.x;
    pos.z = GameCam->position.z;
    dir.x = pos.x - centre.x;
    dir.z = pos.z - centre.z;
    f32 ang = (f32)(NuAtan2(dir.x, dir.z) * 180.0 / 3.1415927410125732);
    f32 base = (f32)(ang + current[a] * 360.0 / n);
    for (i32 j = 0; j < n; j++) {
        i32 ang1 = (i32)(base * 182.04444885253906) - j * 0x10000 / n;
        pos.x = NuSinApprox(ang1) * g_unk0093ab74;
        pos.z = NuCosApprox(ang1) * g_unk0093ab74;
        pos.x = centre.x + pos.x;
        pos.y = dst[1] + g_unk0093ab70;
        pos.z = centre.z + pos.z;
        i32 type = FindNth(j);
        i32 d = -((i32)(ang * -182.04444885253906) + ang1) & 0xffff;
        if (d >= 0x8000) {
            d -= 0x10000;
        }
        f32 t = d * (1.0f / 65536.0f);
        t = t * g_unk0093ab6c;
        t = t + 0.5;
        t = !(t > 0.0f) ? 0.0f : t < 1.0f ? t : 1.0f;
        f32 s = 1.0f - CustomiserFabs(NuSinApprox(0x4000 - (i32)(t * -32768.0f)));
        s = (g_unk0093ab68 - g_unk0093ab64) * s + g_unk0093ab64;
        MenuDrawItem((nuvec_s *)&pos, g_unk0093ab60 * s, type);
        if (FUN_0064b4c0(a) == type && Customiser_GetSlotState_005f2af0(a) == 0) {
            FUN_0064b930((VuVec *)&pos, g_unk0093ab5c * s, type);
        }
    }
}

void CustomiserInternal::RandomizeCharacter(i32 i) {
    PlaySfx("ToggleChar", &g_unk00936724[i]);
    i32 j;
    if (swapped != 0) {
        j = (i + 1) % 2;
    } else {
        j = i;
    }
    NewBuzzFrames((nupad_s *)GamePad[j].bound_pad, 1, 0);
    for (i32 k = 0; k < 10; k++) {
        i32 n = pieces->counts[k];
        if (n >= 1) {
            i32 steps = qrand() / (0xffff / (n - 1) + 1);
            i32 cur = 0;
            while (steps > 0) {
                cur = FUN_0064be70(cur, k, 1);
                steps--;
            }
            ((CustomiserSelection *)Unk_005f2b40(i, 0))->pieces[k] = (u16)cur;
        }
    }
    u8 hat = qrand() / 0x8000 != 0;
    ((CustomiserSelection *)Unk_005f2b40(i, 0))->use_hat = hat;
    FUN_005f4b40(i, 1);
}

// The jump button.
void CustomiserInternal::FUN_0064ccf0(i32 i) {
    if (Customiser_GetSlotState_005f2af0(i) != 0) {
        return;
    }
    if (speed[i] != 0.0f) {
        return;
    }
    switch (FUN_0064b4c0(i)) {
        case MENUITEM_RANDOM:
            RandomizeCharacter(i);
            break;
        case MENUITEM_NAME:
            Unk_005f2ad0(i, 1);
            break;
        case MENUITEM_SWAP:
            swapped = (swapped + 1) % 2;
            FUN_0064b430(0, MENUITEM_SWAP);
            FUN_0064b430(1, MENUITEM_SWAP);
            GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            NewBuzzFrames((nupad_s *)Player[i]->p112c->pad, 1, 0);
            break;
        case MENUITEM_TEST:
            testing[i] = 1;
            break;
        case MENUITEM_EXIT:
            leaving[i] = 1;
            break;
    }
}

// Up and down.
void CustomiserInternal::FUN_0064ce10(i32 i, i32 step) {
    if (step == 0) {
        return;
    }
    if (!FUN_0064bb00()) {
        return;
    }
    if (Customiser_GetSlotState_005f2af0(i) == 0) {
        if (speed[i] != 0.0f) {
            return;
        }
        if (item[i] >= 10) {
            return;
        }
        if (speed[i] != 0.0f) {
            return;
        }
        u8 *use_hat = &((CustomiserSelection *)Unk_005f2b40(i, 0))->use_hat;
        i32 cat = category[i];
        if (cat == 0 && has_hair != 0 && *use_hat == 0) {
            cat = 1;
        }
        if (pieces->counts[cat] == 0) {
            return;
        }
        i32 old = ((CustomiserSelection *)Unk_005f2b40(i, 0))->pieces[cat];
        i32 now = FUN_0064be70(old, cat, step);
        if ((cat == 0 || cat == 1) && has_hair != 0) {
            i32 wrapped = step > 0 ? now < old : now > old;
            if (wrapped) {
                *use_hat = !*use_hat;
                cat = *use_hat != 0 ? 0 : 1;
                i32 count = pieces->counts[cat];
                now = FUN_0064be70(count, cat, step);
            }
        } else if (cat == 0) {
            ((CustomiserSelection *)Unk_005f2b40(i, 0))->use_hat = 1;
        } else if (cat == 1) {
            ((CustomiserSelection *)Unk_005f2b40(i, 0))->use_hat = 0;
        }
        i16 *selected = (i16 *)Unk_005f2b40(i, 0);
        selected[cat] = (i16)now;
    } else {
        char *p = (char *)Unk_005f2b40(i, 0) + cursor[i] + 0x14;
        char character = *p;
        i32 j;
        for (j = 0; j < 38; j++) {
            if ("- ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"[j] == character) {
                break;
            }
        }
        i32 letter;
        if (j < 38) {
            letter = j;
        } else {
            letter = 0;
        }
        letter += step;
        while (letter < 0) {
            letter += 38;
        }
        letter %= 38;
        *p = "- ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"[letter];
    }
}

// Reads the pads.
void CustomiserInternal::FUN_0064d020() {
    HubBlipL[7] = 0.0f;
    HubBlipL[6] = 0.0f;
    HubBlipL[5] = 0.0f;
    HubBlipL[4] = 0.0f;
    HubBlipL[3] = 0.0f;
    HubBlipL[2] = 0.0f;
    HubBlipL[1] = 0.0f;
    HubBlipL[0] = 0.0f;
    for (i32 k = 0; k < 2; k++) {
        u32 held = GamePad[k].left_held | GamePad[k].buttons_held;
        u32 pressed = GamePad[k].left_pressed | GamePad[k].buttons_pressed;
        i32 slot = GetPadSlot(k, swapped);
        if (Customiser_GetSlotState_005f2af0(slot) == 0) {
            move[slot] = 0.0f;
        }
        // HubMissionActive0 and 1 lie right after HubFreePlayModel[2].
        if (((u8 *)&HubFreePlayModel[2])[k] != 0) {
            if ((pressed & GAMEPAD_DUP) != 0 || (held & GAMEPAD_DUP) != 0) {
                FUN_0064ce10(slot, 1);
            } else if ((pressed & GAMEPAD_DDOWN) != 0 || (held & GAMEPAD_DDOWN) != 0) {
                FUN_0064ce10(slot, -1);
            } else if ((pressed & GAMEPAD_DLEFT) != 0 || (held & GAMEPAD_DLEFT) != 0) {
                FUN_0064bb30(slot, -1);
            } else if ((pressed & GAMEPAD_DRIGHT) != 0 || (held & GAMEPAD_DRIGHT) != 0) {
                FUN_0064bb30(slot, 1);
            } else if ((g_unk00933178 & GamePad[k].buttons_pressed) != 0) {
                FUN_0064ccf0(slot);
            } else if ((GamePad[k].buttons_pressed & g_unk0093317c) != 0) {
                if (Customiser_GetSlotState_005f2af0(slot) == 1) {
                    Unk_005f2ad0(slot, 0);
                } else {
                    leaving[slot] = 1;
                }
            }
        }
    }
}

void Unk_InlineUser_0064abc0(f32 *v) {
    NuMtxSetDiagInline(v + 16, v);
}
