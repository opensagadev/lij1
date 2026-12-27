// gameapi/customiser_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nuvec.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

static void NuMtxCopyInline(f32 *dst, f32 *src);
struct nuvec_s;

void PlaySfx(char *name, nuvec_s *position);

extern "C" void Hub_ClearStats(void);

void Text_FillInExtendedSaveInfo();

extern i32 TriggerAutoSave(void);
struct menu_s;

extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
struct TIMER_s;

extern "C" void MenuRememberCursor(GAMEMENU_s *menu);

void MenuReset(void);

void ResetTimer(TIMER_s *timer, float time);
// GLOBAL: LEGOINDY 0x00ad7928
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOINDY 0x0096f864
extern i32 GameMenuLevel;
// GLOBAL: LEGOINDY 0x00a90c54
extern TIMER_s g_unk00a90c54; // customiser timer
// GLOBAL: LEGOINDY 0x00acc8b8
extern u8 g_unk00acc8b8;
// GLOBAL: LEGOINDY 0x00acc8d8
extern f32 g_unk00acc8d8;
// GLOBAL: LEGOINDY 0x009366a4
extern i32 g_unk009366a4;
// GLOBAL: LEGOINDY 0x00aab318
extern i32 g_unk00aab318;
// GLOBAL: LEGOINDY 0x00936690
extern i32 g_unk00936690;
struct WORLDINFO_s;

class Customiser {
  public:
    static void Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end, i32 first_character, i32 second_character, i32 menu_id,
                          i32 special_index, i32 camera_index, i32 (*weapon_from_name)(char *));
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

// GLOBAL: LEGOINDY 0x00936664
extern i32 g_unk_936664[];
// GLOBAL: LEGOINDY 0x00936688
extern i32 g_unk_936688[];

// FUNCTION: LEGOINDY 0x005f2ad0
void Unk_005f2ad0(i32 i, i32 v) {
    g_unk_936688[i] = 0;
    g_unk_936664[i] = v;
}

struct Clslb1x00673370 {
    void Fn();
};

struct Unklb1x_672_490View {
    void Fn(i32 a, i32 b);
};
struct Custlb1x006130b0Obj;

// FUNCTION: LEGOINDY 0x005f30b0
void Unk_005f30b0(void) {
}

// FUNCTION: LEGOINDY 0x005f3250
void Customiser::MenuEnd() {
    g_unk00acc8b8 = 1;
    g_unk00acc8d8 = 0.6f;
    MenuRememberCursor(&GameMenu[GameMenuLevel]);
    MenuReset();
    ResetTimer(&g_unk00a90c54, 0.0f);
    g_unk009366a4 = 0;
}

// GLOBAL: LEGOINDY 0x0093b7d0
extern f32 g_unk0093b7d0[16];

struct __declspec(align(16)) Vec4_5f28e0 {
    f32 x, y, z, w;

    Vec4_5f28e0() {
    }

    Vec4_5f28e0(const nuvec_s &v);
    f32 Length() const;
    Vec4_5f28e0 operator-(const Vec4_5f28e0 &o) const;
};

// FUNCTION: LEGOINDY 0x005f28e0
f32 Vec4_5f28e0::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

struct Vec3Add_5f2910 {
    float x, y, z;
    Vec3Add_5f2910 *Add(const Vec3Add_5f2910 *o);
};

// FUNCTION: LEGOINDY 0x005f2910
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

// FUNCTION: LEGOINDY 0x005f2940
VuVec_5f2940 VuVec_5f2940::operator-(const VuVec_5f2940 &o) const {
    VuVec_5f2940 r;
    r.x = x - o.x;
    r.y = y - o.y;
    r.z = z - o.z;
    return r;
}

struct Mtx005f32a0 {
    f32 m[16];
    void Unk_005f32a0();
};

// SYNTHETIC: LEGOINDY 0x005f2610 NuMtxCopyInline

// FUNCTION: LEGOINDY 0x005f32a0
void Mtx005f32a0::Unk_005f32a0() {
    NuMtxCopyInline(m, g_unk0093b7d0);
}

struct CustomiserChars {
    char pad0[0x84];
    i16 id_a;
    i16 id_b;
};

struct CustomiserModel {
    char pad0[3];
    u8 loaded;
};

struct CustomiserOwnerView {
    char pad0[0x2b08];
    i32 *table;
};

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

struct Itemlb1x00610c80 {
    i32 id;
    u32 flags;
    char pad[0x28 - 8];
};

struct CData00610c80 {
    char pad0[0x10];
    Itemlb1x00610c80 *items;
    char pad1[0x48 - 0x14];
};

struct CustomPiece00610360 {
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
    char pad1c[0x28 - 0x1c];
    i32 all_minikits;
};

struct CustomSetlb1x00963510 {
    const char *name;
    i32 f4;
    i32 f8;
};

struct Customiserlb1x00610360 {
    CustomSetlb1x00963510 *categories[11];
    CustomPiece00610360 *piece_sets[11];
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
    void FUN_0064b030(CustomPiece00610360 *piece, NUFPAR *parser);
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

// GLOBAL: LEGOINDY 0x0093b7d0
extern f32 g_unk0093b7d0[16];

struct Cat005f4450 {
    char *name;
    u8 uses_special;
    i8 material_tag;
    i16 pad6;
    char *scene_file;
};

struct Piece006111a0 {
    char *name;
    i32 pad4[10];
};

struct Cust005f4450 {
    Cat005f4450 *cats[11];
    Piece006111a0 *sets[11];
    i32 counts[11];
};

struct Res005f4450 {
    void *scene;
    i32 special[4];
    i32 tex;
    i32 pad18[3];
};

struct World006111a0 {
    char pad0[0x104];
    variptr_u buf;
    variptr_u buf_end;
    char pad10c[0x5294 - 0x10c];
    Res005f4450 *res[11];
    void *shared[11];
    void *pack;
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

struct Unklb1x_611_640Slot {
    char pad0[5];
    i8 f5;
};

struct Unk611640Chars {
    Unklb1x_611_640Slot *slots[11];
    char pad2c[0x84 - 0x2c];
    i16 ids[2];
    char pad88[0x118 - 0x88];
    i32 vals[2][11];
};

struct Unk005f4a20Piece {
    char pad0[0x12];
    u16 flags;
    char pad14[0x2c - 0x14];
};

struct Unk00611730Cust {
    char pad0[0x2c];
    Unk005f4a20Piece *sets[11];
    i32 counts[11];
};

struct Unklb1x006117b0Piece {
    const char *name;
    char pad4[0x2c - 0x4];
};

struct Unk006117b0Cust {
    char pad0[0x2c];
    Unklb1x006117b0Piece *sets[11];
    i32 counts[11];
};

extern "C" f32 NuFsqrt(f32 f);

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
    char pad0[0x2b08];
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

struct CamObjlb1x00611d20 {
    char pad0[8];
    f32 *pos;
};

struct CamWorld00611d20 {
    char pad0[0x2b08];
    CamObjlb1x00611d20 **table;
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

// FUNCTION: LEGOINDY 0x005f5f80
void Customiser::MenuSaveAndExit() {
    PlaySfx("menuBack", 0);
    g_unk00936690 = 1;
    if (g_unk00aab318 == 0 && HasChangedSinceSave()) {
        Hub_ClearStats();
        Text_FillInExtendedSaveInfo();
        if (TriggerAutoSave() != 0) {
            MenuEnd();
            return;
        }
        MenuEnd();
        NewMenuBatte(1000, -1, -1);
        return;
    }
    MenuEnd();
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
    i32 counts[0xb];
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

extern "C" f32 NuFsqrt(f32 f);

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
    u8 pada[0x2c - 0xa];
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
    char pad0[0x2af4];
    void *lights;
    char p9c45e4[0x2b08 - 0x2af8];
    i32 **table;
    char pad2b0c[0x5294 - 0x2b0c];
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

struct __declspec(align(16)) VuMtx {
    f32 m[12];
    f32 t[4];
    void SetTranslation(const VuVector &v);
};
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
