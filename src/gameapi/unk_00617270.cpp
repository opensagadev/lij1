// gameapi/unk_00617270.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdlib.h>
#include <string.h>
struct PLAYERITEMTYPE_s;

// Types are 0x118 bytes each.
struct PLAYERITEMTYPESYS_s {
    u8 *types; // 0x00
    i32 count; // 0x04
};

struct Unk5d1cf0Type {
    char pad0[0x30];
    u64 flags;
};

struct Unk5d1cf0Item {
    char pad0[8];
    Unk5d1cf0Type *type;
    char pad0c[0x24 - 0xc];
    u8 f24;
    u8 f25;
};

struct Unk5edb70A {
    char pad0[0xf6];
    u16 f6;
};

struct Unk5edb70B {
    u32 flags;
    u32 f4;
};

struct UnkItemSlot {
    i32 f0, f4, f8, fc, f10, flags;
};

struct Unklb1x_5ed_c20World {
    char pad0[0x120];
    u32 f120;
    char pad124[0x5228 - 0x124];
    u32 f5228;
    char pad522c[4];
    char *f5230;
};
struct WORLDINFO_s;

struct Unklb1x_5ed_b90Id {
    u32 flags;
    u32 f4;
};

struct Unk5edb90Bits {
    u32 world : 10;
    u32 index : 10;
    u32 valid : 1;
};

struct UnkSrcView {
    u32 a;
    u32 b;
};

struct UnkDstView {
    char pad0[4];
    u32 f4;
    u32 f8;
    char pad1[8];
    u16 f14;
};
struct Unklb1x_639_100Obj;

struct Unk005edce0Ent {
    u32 a;
    u32 b;
    u32 c;
    f32 d;
    u16 e;
    u16 id;
    u16 flags;
};

struct Unklb1x_5ed_f00Type {
    char pad0[0x20];
    char name[0x10];
    u64 flags;
    char pad38[0xfb - 0x38];
    u8 id;
    char padFC[0x118 - 0xfc];
};

struct Unklb1x_5ee_210Loc {
    i16 id;
    u16 mask;
    f32 off0, off1, off2;
    i32 rot0, rot1, rot2;
    f32 scale;
    u8 flags;
    u8 pad21, pad22, pad23;
};

// Same layout as PLAYERITEMTYPE_s below; this is the whole of it.
struct ItemTypeDef {
    char name[0x20];               // 0x00
    char bolt_type[0x10];          // 0x20
    u64 flags;                     // 0x30
    f32 hold_time;                 // 0x38
    f32 respawn_time;              // 0x3c
    f32 lifetime;                  // 0x40
    nuvec_s special_offset;        // 0x44
    nuvec_s shoot_offset;          // 0x50
    Unklb1x_5ee_210Loc hold;       // 0x5c
    Unklb1x_5ee_210Loc putaway[2]; // 0x80
    i16 level_object;              // 0xc8
    i16 throw_action;
    i16 bash_action;
    i16 idle_action;
    i16 in_action;
    i16 out_action;
    i16 shoot_action;
    i16 shootback_action;
    i16 shootleft_action;
    i16 shootright_action;
    i16 run_action;
    i16 walk_action;
    i16 tiptoe_action;
    i16 jump_action;
    i16 land_action; // 0xe4
    i16 sfx_pickup;
    i16 sfx_putdown;
    i16 sfx_shoot;
    i16 sfx_smash;
    i16 sfx_update;
    i16 sfx_putaway;
    i16 sfx_takeout;
    i16 sfx_bash;     // 0xf4
    u16 plug_mask;    // 0xf6
    i16 terrain_id;   // 0xf8
    u8 max_ammo;      // 0xfa
    u8 bolt_id;       // 0xfb
    u8 rating;        // 0xfc
    i8 putaway_count; // 0xfd
    u8 index;         // 0xfe
    u8 padff;
    nuhspecial_s special; // 0x100
    i16 gdeb_kill[3];     // 0x10c
    i16 pdeb_kill[3];     // 0x112
};

struct ItemTypeDefs {
    ItemTypeDef *types;
    i32 count;
};

struct Unk5d4710View {
    char pad0[0x238];
    i32 field238;
};

struct Unklb1x_5f0_4d0Inner {
    u8 pad0[0x30];
    i32 f30;
    u8 pad34[0xe8 - 0x34];
    u16 fe8;
};

struct Unklb1x_5f0_4d0Obj {
    u8 pad0[0xcc];
    i32 fcc;
    u8 pad0d0[0x104 - 0xd0];
    i32 f104;
    u8 pad108[0x1ac - 0x108];
    i32 f1ac;
    u8 pad1b0[0x20c - 0x1b0];
    u16 f20c;
    u8 pad20e[0x220 - 0x20e];
    i32 f220;
    u8 pad224[0x230 - 0x224];
    i32 f230;
    i32 f234;
    i32 f238;
    u8 pad23c[0x244 - 0x23c];
    Unklb1x_5f0_4d0Inner *f244;
};

struct Unk5f0650Data {
    char pad0[0x3c];
    f32 f3c;
};

struct Unk5d46c0Obj {
    char pad0[0x100];
    f32 f100;
    char pad104[0x148 - 0x104];
    u32 f148;
    char pad14c[0x1c0 - 0x14c];
    i32 f1c0;
    char pad1c4[0x21a - 0x1c4];
    u8 f21a;
    char pad21b[0x23d - 0x21b];
    u8 f23d;
    char pad23e[0x244 - 0x23e];
    Unk5f0650Data *f244;
};

struct Unk5f06c0Data {
    char pad0[0x30];
    u64 flags;
    char pad38[0xe8 - 0x38];
    i16 sfx;
};

struct Unklb1x_5f0_6c0Obj {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0x80 - 0x3c];
    nuvec_s vel;
    char pad8c[0x244 - 0x8c];
    Unk5f06c0Data *f244;
};

struct Unklb1x_5f1_0c0Inner {
    char pad0[0xfb];
    signed char f_fb;
};

struct Unklb1x_5f1_0c0Mid {
    char pad0[8];
    Unklb1x_5f1_0c0Inner *inner;
};

struct Unklb1x_5f1_0c0View {
    char pad0[0xb20];
    Unklb1x_5f1_0c0Mid *mid;
};

struct Unklb1x_5f0_f60Slot {
    char pad0[0x82];
    u16 f82;
    char pad84[0x24 - 4];
};

struct Unklb1x_5f0_f60Inner {
    char pad0[0x82];
    Unklb1x_5f0_f60Slot slots_[1];
};

struct Unklb1x_5f0_f60Ptr {
    char pad0[2];
    u16 f2;
};

struct Unklb1x_5f0_f60Node {
    NULISTLNK link;
    char pad8[0x14 - 8];
    Unklb1x_5f0_f60Ptr *p14;
    char pad18[0x26 - 0x18];
    u8 b26;
};

struct Unk5f0f60Cnt {
    char pad0[0xfd];
    signed char b_fd;
};

struct Unklb1x_5f0_f60Item {
    char pad0[8];
    Unk5f0f60Cnt *p8;
};

struct Unk5d47c0 {
    char pad0[0x30];
    nuvec_s pos;
    char pad1[0x80 - 0x3c];
    nuvec_s vel;
    char pad2[0xe8 - 0x8c];
    f32 f_e8;
    char pad3[0x140 - 0xec];
    u16 ang;
    char pad4[0x23d - 0x142];
    u8 flag;
};

struct Unk5d4940Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xf6 - 0x38];
    u16 f6;
};

struct Unk5d4940Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x70 - 0x3c];
    nuvec_s prev;
    char pad7c[4];
    nuvec_s vel;
    char pad8c[0xbc - 0x8c];
    nuvec_s src;
    nuvec_s dst;
    i32 fd4;
    void *fd8;
    char pad_dc[0xfc - 0xdc];
    f32 fc;
    char pad100[0x140 - 0x100];
    u16 ang;
    char pad142[0x148 - 0x142];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[0x230 - 0x1b8];
    u32 f230[2];
    char pad238[0x23c - 0x238];
    u8 kind;
    char pad23d[0x244 - 0x23d];
    Unk5d4940Type *type;
};
struct Unklb1x_5f0_ec0Pad;

struct Unklb1x_5f0_ec0Type {
    char pad0[0xe6];
    i16 sfx;
};

struct Unklb1x_5f0_ec0Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x112c - 0x8c];
    Unklb1x_5f0_ec0Pad **pad;
};
struct nuhspecial_s;
struct MkdCam;
// GLOBAL: LEGOINDY 0x00933024
extern MkdCam *GameCam;

struct Unklb1x_5f0_c80Type {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x_5f0_c80Raw {
    u32 d[16];
};

struct Unklb1x_5f0_c80Part {
    Unklb1x_5f0_c80Raw mtx;
    f32 f30[3];
    char pad4c[0x148 - 0x4c];
    u32 f148;
    u32 f14c;
    nuhspecial_s *f150;
    char pad154[0x21a - 0x154];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x244 - 0x220];
    Unklb1x_5f0_c80Type *type;
};

struct Unklb1x_5f1_000Type {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x_5f1_000Node {
    NULISTLNK link;
    Unklb1x_5f1_000Type *type; // 0x08
    char padc[0x26 - 0xc];
    u8 b26;
};

struct Unklb1x_5f1_000Obj {
    char pad0[0xb18];
    NULISTHDR list; // 0xb18
    char padb20[0xb38 - 0xb20];
    u64 flags; // 0xb38
};

struct Unklb1x_5f1_0f0Inner {
    char pad0[0x30];
    __int64 f30;
};

struct Unklb1x_5f1_0f0Mid {
    char pad0[8];
    Unklb1x_5f1_0f0Inner *inner;
};

struct Unklb1x_5f1_0f0View {
    char pad0[0xb20];
    Unklb1x_5f1_0f0Mid *mid;
};

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0xb - 4];
    signed char gizmo_type_id;  // 0x0b
    signed char alternate_type; // 0x0c
    u8 padd;
    signed char other_type; // 0x0e
};
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;

typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

struct PLAYERITEMTYPE_s {
    u32 pad0[0x30 / 4];
    u64 flags; // 0x30
    u32 pad38[(0xf8 - 0x38) / 4];
    i16 wf8; // 0xf8
};

struct Unklb1x005f1f50Inner {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x005f1f50Mid {
    char pad0[8];
    Unklb1x005f1f50Inner *inner;
};

struct Unklb1x005f1f50Obj {
    char pad0[0x9db];
    i8 b9db;
    char pad9dc[0xb20 - 0x9dc];
    Unklb1x005f1f50Mid *mid;
};

struct Unklb1x_5f1_810View {
    char pad0[0xb50];
    u16 field;
};

struct Unklb1x_5f1_330Mid {
    int pad0[2];
    int f8;
};

struct Unklb1x_5f1_330Obj {
    char pad0[0xb20];
    Unklb1x_5f1_330Mid *mid;
};

struct Unklb1x_5f1_2c0Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xfc - 0x38];
    i8 fc;
};

struct Unklb1x_5f1_2c0Node {
    NULISTLNK link;
    Unklb1x_5f1_2c0Type *type;
};

struct Unk5f1350Data {
    char pad0[0xc8];
    i16 sc8;
};

struct Unklb1x_5f1_350Item {
    char pad0[8];
    Unk5f1350Data *data;
};

struct Unklb1x_5f1_350Obj {
    char pad0[0xb20];
    Unklb1x_5f1_350Item *item;
};

struct Unklb1x_5f1_480Inner {
    char pad0[8];
    struct Unk5f1480Flags *p8;
    char pad0c[0x24 - 0xc];
    u8 b24;
};

struct Unk5f1480Flags {
    char pad0[0x30];
    u64 f30;
};

struct Unklb1x_5f1_480Obj {
    char pad0[0xb20];
    Unklb1x_5f1_480Inner *inner;
};

struct Unklb1x_5f1_3d0Item {
    char pad0[0x30];
    u64 f30;
    char pad38[0xf6 - 0x38];
    u16 sf6;
};

struct Unk5f13d0Ext {
    u32 flags;
    u32 val;
};

struct Unklb1x_5f1_3d0Node {
    char pad0[8];
    Unklb1x_5f1_3d0Item *item;
    Unk5f13d0Ext ext;
};

struct Unklb1x_5f1_3d0Obj {
    char pad0[0xb18];
    NULISTHDR list;
    char pad_list[0xb38 - 0xb18 - sizeof(NULISTHDR)];
    u64 f38;
    char pad40[0xb50 - 0xb40];
    u16 s50;
    u16 s52;
};

struct Sub2400 {
    char pad0[0x208];
    i8 f208;
};

struct Sub54 {
    char pad0[0x24];
    Sub2400 *f24;
};

struct Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Src005f1580 {
    char pad0[0x50];
    Sub50 *f50;
    Sub54 *f54;
    char pad1[0x80 - 0x58];
    nuvec_s f80;
    char pad2[0xbc8 - 0x8c];
    char fbc8[1];
};

struct Dstlb1x005f1580 {
    char pad0[0x30];
    nuvec_s f30;
    char pad1[0x80 - 0x3c];
    nuvec_s f80;
    char pad2[0x10c - 0x8c];
    u32 f10c;
    char pad3[0x148 - 0x110];
    u32 f148;
    char pad4[0x238 - 0x14c];
    Src005f1580 *f238;
    char pad5;
    u8 f23d;
    char pad6[0x248 - 0x23e];
    f32 f248;
};

struct V5d56b0 {
    char pad0[0x30];
    nuvec_s f30;
    char pad1[0x80 - 0x3c];
    nuvec_s f80;
    char pad2[0xe0 - 0x8c];
    f32 fe0;
    char pad3[0x148 - 0xe4];
    u32 f148;
    char pad4[0x17c - 0x14c];
    f32 f17c;
    char pad5[0x188 - 0x180];
    f32 f188;
    char pad6[0x1dc - 0x18c];
    f32 f1dc;
    char pad7[0x21a - 0x1e0];
    u8 f21a;
    char pad8[0x244 - 0x21b];
    u32 *f244;
    char pad9[0x24c - 0x248];
    u8 f24c;
    char pad10[3];
};

struct V5f1620b {
    char pad0[0x5a];
    u16 f5a;
};

struct Unklb1x_5f1_830View {
    u8 unk_00[0xb52];
    u16 field; // 0xb52
};

struct Unklb1x0063a2f0Slot {
    char pad0[8];
    u64 flags;
};

struct Unk5f1850Best {
    u8 *found;
    u8 kind;
};

struct Unk5d5fb0View {
    char pad0[0xa0];
    u32 flags;
};

struct Unklb1x005f1fa0Info {
    char pad0[0xde];
    u16 id;
};

struct Unklb1x005f1fa0Ref {
    char pad0[8];
    Unklb1x005f1fa0Info *info;
};

struct Unklb1x005f1fa0Obj {
    char pad0[0x5a];
    u16 angle;
    char pad5c[0x9bc - 0x5c];
    Unklb1x005f1fa0Ref *ref;
    char pad9c0[0x9d0 - 0x9c0];
    u16 id9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da[0x112c - 0x9da];
    void *pad;
};

struct LightList005d6880 {
    NuDynamicLight **lights;
    u8 pad4;
    u8 flag5;
    u8 flag6;
};

struct Unklb1x005f2190Mtx {
    f32 m[16];
};

struct Unklb1x005f2190Item {
    char pad0[4];
    f32 pos[3];
    f32 rot[3];
    Unklb1x005f2190Item *info14;
};

struct Unklb1x005f2190Item14 {
    i16 idx;
};

struct Unklb1x005f2190Info {
    char pad0[0x10];
    f32 rot[3];
    u32 pad1c;
    u8 flags20;
};

struct Unklb1x005f2190Item2 {
    char pad0[0x14];
    Unklb1x005f2190Info *info;
};

struct Unk005f2190Cfg {
    char pad0[0x24];
    i8 *table;
};

struct Unklb1x005f2190Obj {
    char pad0[0x50];
    i32 *slots;

    struct {
        char pad0[0x24];
        char *chr;
    } *cfg;

    char pad58[0xb98 - 0x58];
    Unklb1x005f2190Mtx mtx[1];
};

struct Unk5f1Tgt {
    char pad0[8];
    char *p8;
    char pad1[0x58 - 0xc];
    f32 x;
    f32 pad5c;
    f32 z;
};

struct Unklb1x005f25e0Opts {
    char pad0[0xc];
    u8 flag; // 0xc
};

struct Unklb1x005f25e0Msg {
    char pad0[0xf4];
    u8 r, g, b, a; // 0xf4
};

// GLOBAL: LEGOINDY 0x00a9026c
extern const char *g_unk00a9026c;
// GLOBAL: LEGOINDY 0x00a90270
extern const char *g_unk00a90270;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

struct Unklb1x00492cb0 {
    u32 f0;
    u8 f4;
    u8 f5;
    char pad6[0x30 - 6];
    f32 f30;
    f32 f34;
    char pad38[0x48 - 0x38];
    nuvec_s col;
    void SetPos(const f32 *v);
};

struct Unklb1x_5f2_880Set {
    Unklb1x00492cb0 **entries;
    i8 cap;
    i8 count;
    i8 cur;
};

struct Unklb1x_5f2_ad0Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xfe - 0x38];
    u8 bit;
};

struct Unklb1x_5f2_ad0Terr {
    char pad0[0x1bac];
    i32 f1bac;
};

struct Unk5f2ad0Ctl {
    char pad0[0x148];
    u32 f148;
};

struct Unklb1x_5f2_ad0Mid {
    char pad0[0x24];
    Unk5f2ad0Ctl *f24;
};

struct Unklb1x_5f2_ad0Player {
    char pad0[0x54];
    Unklb1x_5f2_ad0Mid *f54;
    char pad58[0x80 - 0x58];
    nuvec_s f80;
    char pad8c[0x1dc - 0x8c];
    f32 f1dc;
    char pad1e0[0x1fc - 0x1e0];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    char pad24c[0x251 - 0x24c];
    char pad251[0x257 - 0x251];
    u8 f257;
};

struct Unklb1x_5f2_ad0Obj {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0xd4 - 0x3c];
    Unklb1x_5f2_ad0Player *fd4;
    char padd8[0xe4 - 0xd8];
    f32 fe4;
    char pade8[0x10c - 0xe8];
    u32 f10c;
    char pad110[0x148 - 0x110];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[0x21a - 0x1b8];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x230 - 0x220];
    u32 f230[2];
    Unklb1x_5f2_ad0Player *f238;
    char pad23c[0x244 - 0x23c];
    Unklb1x_5f2_ad0Type *type;
    f32 f248;
};
struct PLAYERITEMTYPE_s;

struct Unk5f3720Anim {
    i16 id;
};

struct Unklb1x_5f3_720Sub24 {
    char pad0[0x1dc];
    i8 f1dc[0x2c];
    i8 f208;
};

struct Unklb1x_5f3_720Sub54 {
    char pad0[0x24];
    Unklb1x_5f3_720Sub24 *f24;
};

struct Unklb1x_5f3_720Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unklb1x_5f3_720Type {
    u32 pad0[0x30 / 4];
    u64 flags;
};

struct Unklb1x_5f3_720Id {
    u32 a;
    u32 b;
};

struct Unklb1x_5f3_720Item {
    char pad0[8];
    Unklb1x_5f3_720Type *type;
    Unklb1x_5f3_720Id id;
    Unk5f3720Anim *anim;
    char pad18[8];
    f32 f20;
    char pad24[1];
    u8 f25;
};

struct Unklb1x_5f3_720Obj {
    char pad0[0x50];
    Unklb1x_5f3_720Sub50 *f50;
    Unklb1x_5f3_720Sub54 *f54;
    char pad58[2];
    u16 ang;
    char pad5c[0x68 - 0x5c];
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x80 - 0x74];
    nuvec_s pos;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[8];
    f32 f188;
    char pad18c[0xb98 - 0x18c];
    numtx_s mtx[1];
};

struct Unklb1x_5f3_720Mtx {
    nuvec_s r0;
    f32 w0;
    nuvec_s r1;
    f32 w1;
    nuvec_s r2;
    f32 w2;
    nuvec_s t;
    f32 w3;
};
struct Unklb1x_5f3_520Res;

struct Unk5f2d70Add {
    void *matrix;
    nuvec_s *position;
    void *velocity;
    void *owner;
    void *recipient;
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    f32 bounce;
    void *special;
    i32 part_id;
    u32 flags;
    void *fn30;
    void *fn34;
    void *fn38;
    void *fn3c;
    void *collision_fn;
    void *kill_fn;
    void *fn48;
    void *fn4c;
    void *stop_fn;
    void *fn54;
    void *draw_fn;
    u32 p5c;
    u32 p60;
    u32 p64;
    u32 p68;
    u32 p6c;
    u32 p70;
    u32 p74;
    u32 p78;
    u32 p7c;
    u32 p80;
    u32 p84;
    u32 p88;
    u32 p8c;
    u32 p90;
    u32 p94;
    u32 p98;
    f32 frametime;
    u32 pa0;
    u32 pa4;
    u32 pa8;
    u32 pac;
    u32 pb0;
    u32 pb4;
    u32 pb8;
    u32 pbc;
    u32 pc0;
    u32 pc4;
    u32 pc8;
    u32 pcc;
    u32 pd0;
    u32 pd4;
};

struct Unklb1x_5f2_d70Tgt {
    char *p;
    u8 kind;
};

struct Unklb1x_5f2_d70Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xc8 - 0x38];
    i16 partId;
    char padca[0x100 - 0xca];
    char special[4];
};

struct Unklb1x_5f2_d70Part {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0xbc - 0x3c];
    nuvec_s src;
    char padc8[0xd8 - 0xc8];
    char *fd8;
    char padDC[0x10c - 0xdc];
    u32 f10c;
    char pad110[0x148 - 0x110];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[4];
    void *f1bc;
    char pad1c0[0x21a - 0x1c0];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x228 - 0x220];
    u32 f228;
    f32 f22c;
    u32 f230[2];
    i32 f238;
    u8 kind;
    char pad23d[0x244 - 0x23d];
    void *type;
    f32 f248;
};

struct Unklb1x_5f3_520Res {
    char pad0[0x10c];
    u32 f10c;
    char pad110[0x23d - 0x110];
    u8 f23d;
    char pad23e[0x248 - 0x23e];
    f32 f248;
};

struct Unklb1x_5f3_520Inner {
    char pad0[0x106];
    u8 f106;
};

struct Unklb1x_5f3_520Target {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0xb0 - 0x3c];
    Unklb1x_5f3_520Inner *fb0;
};

struct Unklb1x_5f3_520Sub {
    char pad0[0x24];

    struct {
        char pad0[0x208];
        i8 f208;
    } *f24;
};

struct Unklb1x_5f3_520Src {
    char pad0[0x50];

    struct {
        char pad0[0x14];
        u32 f14[1];
    } *f50;

    Unklb1x_5f3_520Sub *f54;
};

struct Unklb1x_5f3_520Type {
    char pad0[0x40];
    f32 f40;
};

struct Unk5f3630Entry {
    char pad0[4];
    u8 f4;
};

struct Unk5d7690Set {
    Unk5f3630Entry **entries;
    i8 pad4;
    i8 count;
    u8 f6;
};
struct nuvec_s;

struct PlayerItemCountView {
    char pad0[8];
    int f8;
    char pad0c[0x18 - 0xc];
    f32 f18;
    char pad1c[0x24 - 0x1c];
    u8 count;
    u8 flags;
};

struct PlayerItemOwnerView {
    char pad0[0xb20];
    PlayerItemCountView *item;
};

struct Unklb1x_5f3_e70Type {
    char pad0[0x5e];
    u16 mask;
};

struct Unk5f3f00Bits {
    u32 lo : 25;
    u32 b25 : 1;
};

struct Unklb1x_5f4_0d0Type {
    u32 pad0[0x30 / 4];
    u64 flags;
    u32 pad38[(0x5c - 0x38) / 4];
    i16 anim;
    u16 pad5e;
    u32 pad60[(0xfc - 0x60) / 4];
    i8 prio;
    u8 pad_fd;
    u8 bit;
};

struct Unklb1x_5f4_0d0Item {
    NULISTLNK link;
    Unklb1x_5f4_0d0Type *type;
    u32 pad0c[(0x25 - 0xc) / 4];
    u8 pad24[1];
    u8 flags25;
    u8 state;
};

struct Unklb1x_5f4_270Sub24 {
    char pad0[0x148];
    u32 f148;
    char pad14c[0x1dc - 0x14c];
    i8 f1dc[0x2c];
    i8 f208;
};

struct Unklb1x_5f4_270Sub54 {
    char pad0[0x24];
    Unklb1x_5f4_270Sub24 *f24;
};

struct Unklb1x_5f4_270Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unklb1x_5f4_270Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0x40 - 0x38];
    f32 f40;
    char pad44[0xf8 - 0x44];
    i16 ff8;
    u8 ffa;
};

struct Unk5f4270Anim {
    i16 id;
    char pad2[0x1c - 2];
    f32 f1c;
};

struct Unklb1x_5f4_270Item {
    u32 w0, w1;
    Unklb1x_5f4_270Type *type;
    u32 w3, w4;
    Unk5f4270Anim *anim;
    u32 w6;
    f32 w7;
    f32 f20;
    u8 f24, f25, f26, f27;
};

struct Unklb1x_5f4_270Obj {
    char pad0[0x50];
    Unklb1x_5f4_270Sub50 *f50;
    Unklb1x_5f4_270Sub54 *f54;
    char pad58[0xb10 - 0x58];
    NULISTHDR freeItems;
    NULISTHDR items;
};

struct Unk5f4550Anim {
    i16 id;
};

struct Unklb1x_5f4_550Sub24 {
    char pad0[0x1dc];
    i8 f1dc[0x2c];
    i8 f208;
};

struct Unklb1x_5f4_550Sub54 {
    char pad0[0x24];
    Unklb1x_5f4_550Sub24 *f24;
};

struct Unklb1x_5f4_550Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unklb1x_5f4_550Type {
    u32 pad0[0x30 / 4];
    u64 flags;
};

struct Unklb1x_5f4_550Item {
    NULISTLNK link;
    Unklb1x_5f4_550Type *type;
    u32 pad0c[(0x14 - 0xc) / 4];
    Unk5f4550Anim *f14;
    u32 pad18[(0x26 - 0x18) / 4];
    u8 pad24[2];
    u8 state;
};

struct Unklb1x_5f4_550Obj {
    char pad0[0x50];
    Unklb1x_5f4_550Sub50 *f50;
    Unklb1x_5f4_550Sub54 *f54;
    char pad58[0x80 - 0x58];
    nuvec_s f80;
    char pad8c[0xbc8 - 0x8c];
    char fbc8[1];
};

struct Unk5f4730Anim {
    char pad0[0xce];
    i16 sce;
    char padd0[2];
    i16 sd2;
    char padd4[0xde - 0xd4];
    i16 sde;
};

struct Unklb1x_5f4_730Inner {
    char pad0[0x106];
    i8 b106;
};

struct Unklb1x_5f4_730Gizmo {
    char pad0[8];
    Unk5f4730Anim *anim;
    char padc[0x27 - 0xc];
    u8 b27;
    char pad28[0xa0 - 0x28];
    u32 fa0;
    char pada4[0xb0 - 0xa4];
    Unklb1x_5f4_730Inner *fb0;
    char padb4[0x122 - 0xb4];
    u16 f122;
};

struct Unk5f4730Ctl {
    char pad0[8];
    u32 f8;
    char padc[0x28 - 0xc];
    f32 f28;
};

struct Unklb1x_5f4_730Info {
    char pad0[0xa0];
    f32 fa0;
};

struct Unklb1x_5f4_730Mid {
    char pad0[0x24];
    Unklb1x_5f4_730Info *p24;
};

struct Unklb1x_5f4_730Obj {
    char pad0[0x50];
    void *p50;
    Unklb1x_5f4_730Mid *p54;
    u16 w58;
    u16 w5a;
    char pad5c[0x68 - 0x5c];
    nuvec_s vel;
    char pad74[0xa8 - 0x74];
    f32 fa8;
    char pada8[0x1fc - 0xac];
    u32 f1fc;
    char pad200[0x246 - 0x200];
    u16 w246;
    char pad248[0x98c - 0x248];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9b8 - 0x99c];
    void *p9b8;
    Unklb1x_5f4_730Gizmo *p9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad9e8[0xb54 - 0x9e8];
    i16 sb54;
    char padb56;
    u8 bb57;
    char padb58[0x112c - 0xb58];
    Unk5f4730Ctl *p112c;
    char pad1130[0x15b0 - 0x1130];
    i16 s15b0;
};

struct Unklb1x_5f4_b50Slot {
    PLAYERITEMTYPE_s *type;
    u32 id;
    u32 f4;
    f32 f8;
    u16 fc;
    i16 player;
    u16 flags;
    u16 pad16;
};

struct Unklb1x_5f4_b50Obj {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x9bc - 0x200];
    void *f9bc;
    char pad9c0[0x9d9 - 0x9c0];
    u8 b9d9;
    char pad9da;
    i8 b9db;
};

struct Unklb1x_5f4_b50Type {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x_5f4_b50Node {
    char pad0[8];
    Unklb1x_5f4_b50Type *type;
};

struct Unklb1x_5f4_b50Res {
    char pad0[0xc];
    u32 fc;
    u32 f10;
};

struct Unklb1x_5f5_2c0Inner {
    char pad0[0x1cc];
    short ix;
};

struct Unklb1x_5f5_2c0Mid {
    char pad0[0x24];
    Unklb1x_5f5_2c0Inner *inner;
};

struct Unklb1x_5f5_2c0Obj {
    char pad0[0x54];
    Unklb1x_5f5_2c0Mid *mid;
};
struct Unk63a200Ent;

struct Unklb1x_5f4_e00Seek {
    char pad0[0x1c];
    f32 f1c;
};

struct Unklb1x_5f4_e00Type {
    char pad0[4];
    u32 f4;
    char pad8[0x30 - 8];
    u64 flags;
    f32 f38;
    char pad3c[4];
    f32 f40;
    char pad44[0x5c - 0x44];
    Unklb1x_5f4_e00Seek f5c;
};

struct Unklb1x_5f4_e00Node {
    char pad0[8];
    Unklb1x_5f4_e00Type *type;
    u32 fc;
    char pad10[4];
    Unklb1x_5f4_e00Seek *p14;
    f32 f18;
    f32 f1c;
    f32 f20;
    u8 b24;
    u8 b25;
    u8 b26;
    u8 b27;
};

struct Unklb1x_5f4_e00Slot {
    char pad0[4];
    u32 f4;
};

struct Unklb1x_5f4_e00Mid {
    char pad0[8];
    Unklb1x_5f4_e00Slot **slots;
};

struct Unk5f4e00Cfg {
    char pad0[0x24];
    struct Unk5f4e00Cfg2 *p24;
};

struct Unk5f4e00Cfg2 {
    char pad0[0x148];
    u32 f148;
};

struct Unklb1x_5f4_e00Obj {
    char pad0[0x3e];
    i16 s3e;
    char pad40[0x50 - 0x40];
    Unklb1x_5f4_e00Mid *p50;
    Unk5f4e00Cfg *p54;
    char pad58[0x24c - 0x58];
    u8 b24c;
    char pad24d[0x9bc - 0x24d];
    Unklb1x_5f4_e00Node *p9bc;
    char pad9c0[0x9d9 - 0x9c0];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0xb20 - 0x9dc];
    Unklb1x_5f4_e00Node *pb20;
    char padb24[0xb48 - 0xb24];
    u32 fb48;
    u32 fb4c;
};

struct Unklb1x_5f5_2c0Type {
    char pad0[0x40];
    f32 f40;
};

struct Unklb1x_5f5_350Inner {
    char pad0[0x106];
    i8 f106;
};

struct Unklb1x_5f5_350TgtA {
    char pad0[0x58];
    nuvec_s pos;
    char pad64[0xa8 - 0x64];
    u8 fa8;
    char pada9[0xb0 - 0xa9];
    Unklb1x_5f5_350Inner *fb0;
};

struct Unklb1x_5f5_350Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xc8 - 0x38];
    i16 fc8;
    char padca[6];
    u16 fd0;
};

struct Unklb1x_5f5_350TgtB {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x244 - 0x3c];
    Unklb1x_5f5_350Type *f244;
};

struct Unklb1x_5f5_350Sub {
    char pad0[0x148];
    i32 f148;
};

struct Unklb1x_5f5_350Mid {
    char pad0[0x24];
    Unklb1x_5f5_350Sub *f24;
};

struct Unklb1x_5f5_350Obj {
    char pad0[0x54];
    Unklb1x_5f5_350Mid *f54;
    char pad58[2];
    u16 ang;
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x84 - 0x68];
    f32 f84;
    char pad88[0x98c - 0x88];
    f32 f98c;
    char pad990[0x9bc - 0x990];
    void *f9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 f9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 f9d9;
    char pad9da;
    u8 f9db;
    char pad9dc[0x9e1 - 0x9dc];
    u8 f9e1;
    char pad9e2[2];
    u32 f9e4;
    char pad9e8[0x1418 - 0x9e8];
    u32 f1418;
    char pad141c[0x15b0 - 0x141c];
    i16 f15b0;
};

struct PIItemType {
    char pad0[0x30];
    u64 flags; // 0x30
    f32 f38;   // 0x38
    char pad3c[4];
    f32 f40; // 0x40
    char pad44[0x5c - 0x44];
    Unklb1x_5f4_e00Seek held_seek; // 0x5c
    char pad7c[0x9c - 0x7c];
    f32 holstered_scale; // 0x9c
    char pada0[0xca - 0xa0];
    u16 throw_anim; // 0xca
    u16 swing_anim; // 0xcc
    char padce[0xf4 - 0xce];
    u16 hit_sfx; // 0xf4
    char padf6[0xfd - 0xf6];
    u8 bfd;   // 0xfd
    u8 index; // 0xfe
};

struct PIItemId {
    u32 flags;
    u32 plug_flags;
};

struct PIItem {
    NULISTLNK link;
    PIItemType *type;          // 0x08
    PIItemId id;               // 0x0c
    Unklb1x_5f4_e00Seek *seek; // 0x14
    f32 f18;                   // 0x18
    f32 scale;                 // 0x1c
    f32 f20;                   // 0x20
    u8 b24;                    // 0x24
    u8 b25;                    // 0x25
    u8 state;                  // 0x26, 2 in the hand
    u8 b27;                    // 0x27, 1 valid, 2 in use
};

struct PIBlowup {
    char pad0[0x68];
    f32 f68; // 0x68
    char pad6c[0x74 - 0x6c];
    f32 f74; // 0x74
    char pad78[0xa0 - 0x78];
    u32 flags; // 0xa0
    u8 ba4;    // 0xa4
    char pada5[0xb0 - 0xa5];
    Unklb1x_5f5_350Inner *kind; // 0xb0
    char padb4[0x122 - 0xb4];
    u16 f122; // 0x122
};

struct PIPart {
    char pad0[0x148];
    u8 b148; // 0x148
    char pad149[0x1c4 - 0x149];
    void *f1c4; // 0x1c4
    char pad1c8[0x21c - 0x1c8];
    f32 f21c; // 0x21c
    char pad220[0x230 - 0x220];
    u32 id; // 0x230
    char pad234[0x244 - 0x234];
    PIItemType *type; // 0x244
};

struct PIPlug {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x22 - 0x1c];
    u16 plug_flags; // 0x22
    char pad24[0x2c - 0x24];
    i16 plugged; // 0x2c
    char pad2e[0x40 - 0x2e];
    f32 radius; // 0x40
    char pad44[0x8b - 0x44];
    u8 b8b; // 0x8b
};

struct PITargets {
    GameObject_s *opponent;
    PIBlowup *blowup;
    void *p8;
    void *part;
};

struct PIPad {
    nupad_s *pad;
    char pad4[0x28 - 4];
    f32 stick; // 0x28
};

struct PIModel {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct PIObj {
    char pad0[8];
    char anim_packet[0x50 - 8]; // 0x08
    PIModel *model;             // 0x50
    Unk5f4e00Cfg *config;       // 0x54
    char pad58[2];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x1fc - 0x18c];
    u8 flags; // 0x1fc
    char pad1fd[0x24d - 0x1fd];
    u8 ground_flags; // 0x24d
    char pad24e[0x98c - 0x24e];
    f32 timer; // 0x98c
    char pad990[0x9a8 - 0x990];
    PITargets targets; // 0x9a8
    PIPlug *plug;      // 0x9b8
    void *item;        // 0x9bc, item, blowup or part
    char pad9c0[0x9d0 - 0x9c0];
    i16 anim; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 stage; // 0x9d9
    char pad9da;
    i8 context; // 0x9db
    char pad9dc[0x9e1 - 0x9dc];
    i8 b9e1; // 0x9e1
    char pad9e2[2];
    u32 f9e4; // 0x9e4
    char pad9e8[0xb18 - 0x9e8];
    NULISTHDR items;  // 0xb18
    PIItem *current;  // 0xb20
    void *aim_target; // 0xb24
    u8 aim_type;      // 0xb28
    char padb29[0xb38 - 0xb29];
    u64 item_flags; // 0xb38
    char padb40[0xb48 - 0xb40];
    u64 thrown; // 0xb48
    char padb50[0xb64 - 0xb50];
    void *queued; // 0xb64
    char padb68[0xb82 - 0xb68];
    u8 queued_type; // 0xb82
    char padb83;
    f32 fb84; // 0xb84
    char padb88[0x112c - 0xb88];
    PIPad *pad; // 0x112c
    char pad1130[0x1418 - 0x1130];
    u32 f1418; // 0x1418
    char pad141c[0x1420 - 0x141c];
    u8 b1420; // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character; // 0x15b0
};

#define PIOBJ(object) ((PIObj *)(object))

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct GameObject_s;

// FUNCTION: LEGOINDY 0x00617270
void GizmoPickups_PostLoad(void *a, void *b) {
}

struct Pk635180Ent {
    char pad0[8];
    f32 x;
    f32 y;
    f32 z;
    char pad14[4];
    u16 flags;
    char pad1a[0xb];
    u8 player;
    char pad26[6];
};

struct Pklb1x_635_180Set {
    Pk635180Ent *ents;
    i32 pad4;
    i32 count;
};

struct Pk635180Area {
    char pad0[0x5220];
    Pklb1x_635_180Set *set;
};

struct Pklb1x_635_180Type {
    char pad0[0xf];
    u8 off;
    char pad10[0x24];
    f32 radius;
    char pad38[4];
};

struct Pklb1x_635_180Sys {
    Pklb1x_635_180Type *types;
};

struct Pk6352d0Char {
    u32 pad0;
    u32 flags; // 0x04
};

struct Pklb1x_635_2d0Obj {
    char pad0[0x54];
    Pk6352d0Char *cd; // 0x54
    char pad58[0x80 - 0x58];
    nuvec_s position; // 0x80
    char pad8c[0xac - 0x8c];
    f32 collision_radius; // 0xac
    char padb0[0x178 - 0xb0];
    nuvec_s min; // 0x178
    nuvec_s max; // 0x184
    char pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    char pad1e4[0x1158 - 0x1e4];
    i32 rider; // 0x1158
    char plb1x_ad1_15c[0x1278 - 0x115c];
    f32 powerup_time; // 0x1278
};

struct MiniKitMsg {
    char *text;
    char text_buffer[0x90];
    nuvec_s position;
    char pad_a0[0x54];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    char pad_f8[7];
    u8 parameter_fb;
    u8 parameter_fc;
};

struct MkdLevel {
    char pad[0xdd];
    u8 reflection_range;
};

struct MkdWorld {
    char pad[0x12c];
    MkdLevel *current_level;
};

struct MkdCam {
    char pad[0x11c];
    nuvec_s position;
};

// GLOBAL: LEGOINDY 0x00a9026c
extern const char *g_unk00a9026c;
// GLOBAL: LEGOINDY 0x00a90270
extern const char *g_unk00a90270;
// GLOBAL: LEGOINDY 0x00933024
extern MkdCam *GameCam;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// FUNCTION: LEGOINDY 0x00617800
void GameMsg_Draw_MiniKitDetector(MiniKitMsg *message, nuvec_s *position, f32 scale) {
    f32 excess = 1e9f;
    nuvec_s screen = *position;
    i32 clipped = 0;
    f32 y;
    f32 distance;
    i32 alpha;
    if (message->parameter_fb != 0) {
        NuVecNeg(&screen, &screen);
        clipped = 1;
        screen.x = screen.x < 0.0f ? -0.825f : 0.825f;
        screen.y = screen.y < 0.0f ? -0.825f : 0.825f;
    }
    if (screen.x >= 0.825f) {
        excess = screen.x - 0.825f;
        screen.x = 0.825f;
        clipped = 1;
        NuStrCpy(message->text_buffer, ">");
    } else if (screen.x <= -0.825f) {
        excess = -0.825f - screen.x;
        screen.x = -0.825f;
        clipped = 1;
        NuStrCpy(message->text_buffer, "<");
    }
    if (screen.y >= 0.825f) {
        y = screen.y - 0.825f;
        screen.y = 0.825f;
        if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
            clipped = 1;
            NuStrCpy(message->text_buffer, g_unk00a9026c != NULL ? g_unk00a9026c : "?");
        }
    } else if (screen.y <= -0.825f) {
        y = -0.825f - screen.y;
        screen.y = -0.825f;
        if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
            clipped = 1;
            NuStrCpy(message->text_buffer, g_unk00a90270 != NULL ? g_unk00a90270 : "?");
        }
    }
    distance = NuVecDist(&message->position, &GameCam->position, NULL);
    distance = distance / (f32)((MkdWorld *)WorldInfo_CurrentlyActive())->current_level->reflection_range;
    if (distance > 1.0f) {
        distance = 1.0f;
    }
    if (distance < 0.25f) {
        alpha = 0x80;
    } else if (distance < 0.75f) {
        alpha = (i32)((1.0f - (distance - 0.25f) * 2.0f) * 64.0f + 64.0f);
    } else {
        alpha = 0x40;
    }
    if (clipped != 0) {
        message->red = 0xff;
        if (message->parameter_fb != 0) {
            message->blue = 0;
            message->green = 0;
        } else {
            message->blue = 0xff;
            message->green = 0xff;
        }
        message->parameter_fc = 0;
    } else {
        message->red = 0;
        message->green = 0xff;
        message->blue = 0;
        message->parameter_fc = 4;
    }
    message->alpha = (u8)alpha;
    Text3DEx(message->text != NULL ? message->text : message->text_buffer, screen.x, screen.y, screen.z, scale, scale, scale,
             message->parameter_fc, message->red, message->green, message->blue, alpha);
}

struct Unklb1x00635e30Obj {
    char pad0[0xe];
    u8 active;
    u8 padf;
};

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
#include <stddef.h>

struct CHARPLATFORM_s {
    nuhspecial_s special; // 0x00
    i16 object_id;        // 0x0c
    i16 platform_id;      // 0x0e
    GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
    nugscn_s *scene; // 0x00
    i32 platform_count;
    CHARPLATFORM_s platforms[1];
};

struct Unk00617d50Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x13e - 0x3c];
    u16 s13e;
};

struct Unklb1x00636060Msg {
    u8 unk_00[0x88];
    f32 x; // 0x88
    u8 unk_8c[0x101 - 0x8c];
    i8 index; // 0x101
};

struct Cfglb1x00636110 {
    char pad0[0x7c];
    u32 f7c;
    char pad1[0xb4 - 0x80];
    u32 fb4;
};

struct Objlb1x00636110 {
    char pad0[0x130];
    Cfglb1x00636110 *cfg;
};

struct PlatEnt3c {
    char pad0[0x18];
    char name2[0x10];
    char name[8];
    void *g30;
    void *g34;
    u32 f38;
};

struct PlatSys3c {
    PlatEnt3c *items;
    i32 count;
};

struct PlatWorld {
    char pad0[0x2b0c];
    void *gizmo_sys;
    char pad2b10[0x51c8 - 0x2b10];
    PlatSys3c *sys;
};

struct MiniKitScene {
    char pad0[0x54];
    void **anim_data;
};

struct MiniKitSpecial {
    MiniKitScene *scene;
    i32 pad4;
    i32 pad8;
};

struct MiniKitInstAnim {
    char pad0[0x5c];
    u16 anim_index;
};

struct MiniKit {
    MiniKitSpecial special;
    MiniKitInstAnim *inst_anim;
    void *anim_data;
    f32 end_frame;
    char special_name[16];
    char pickup_name[8];
    void *at_gizmo;
    void *pickup;
    u32 flags;
};

struct MiniKitSys {
    MiniKit *items;
    i32 count;
};

struct MiniKitWorld {
    char pad0[0x104];
    u32 buf;
    char pad108[0x140 - 0x108];
    void *scn140;
    char pad144[0x51c8 - 0x144];
    MiniKitSys *minikits;
};

struct Unk618830Sys {
    int a, b, c;
};

struct Unk618830Obj {
    char pad0[0x5220];
    Unk618830Sys *sys;
};

struct Unklb1x_636_930Item {
    char name[8];
    nuvec_s position; // 0x08
    char pad14[4];
    u16 flags; // 0x18
    char pad1a[0x25 - 0x1a];
    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
};

struct Unklb1x_636_930Gizmo {
    u8 *object;
    u8 pad4[2];
    u8 type_id; // 0x06
};

struct SC_PICKUP {
    char pad0[4];
    Unklb1x_636_930Gizmo *position_gizmo;
};
struct nuvec_s;

struct Unk636930Counter {
    u8 pad0[0x51b];
    u8 processed_flags; // 0x51b
};

struct Unklb1x_636_930Type {
    u8 pad0[0xf];
    u8 disabled; // 0x0f
    u8 pad10[0x24 - 0x10];
    void (*update_fn)(Unk618830Obj *, Unklb1x_636_930Item *); // 0x24
};

struct CharPlatformEntry {
    u8 pad00[2];
    i16 plat_id;
    GameObject_s *object;
    u8 pad08[0x0c];
};

struct CharPlatformSys {
    u8 pad00[4];
    i32 count;
    u8 pad08[0x0c];
    CharPlatformEntry entries[1];
};

struct Unklb1x_639_100Obj {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x15bc - 0x200];
    i16 plat;
    char pad15be[0x1648 - 0x15be];
};

struct Unk639100Entry {
    char pad0[0xc];
    i16 id;
    i16 plat;
    GameObject_s *object;
};

struct Unklb1x_639_100Sys {
    char pad0[4];
    i32 count;
    Unk639100Entry entries[1];
};

struct Unklb1x_639_1b0Obj {
    char pad0[0x50];
    char *p50;
    char *p54;
    char pad58[0xb8 - 0x58];
    f32 mtx[16];
    char padf8[0x1fc - 0xf8];
    u32 flags;
    char pad200[0x257 - 0x200];
    char b257;
    char pad258[0x1310 - 0x258];
    u32 f1310;
    char pad1314[0x15bc - 0x1314];
    i16 plat;
    char pad15be[0x1648 - 0x15be];
};

struct Unk0063a2f0Def {
    char pad0[0x13c];
    u32 flags;
};

struct Unklb1x0063a2f0Inner {
    char pad0[0x24];
    Unk0063a2f0Def *def;
};

struct Unklb1x0063a2f0Obj {
    char pad0[0x54];
    Unklb1x0063a2f0Inner *inner;
    char pad58[0x9db - 0x58];
    i8 b9db;
    char pad9dc[3];
    u8 b9df;
};

struct Unklb1x0063a2a0Obj {
    char pad0[0x80];
    nuvec_s v80;
    char pad8c[0x9a8 - 0x8c];
    void *p9a8;
};

struct Unklb1x_63a_200Sys {
    char pad0[8];
    i32 count;
};

struct Unk63a200Ent {
    i32 a;
    u32 flags;
};

struct Unk63a200Fl {
    char pad0[0xc];
    i32 *flags;
};

struct Unklb1x_63a_200Obj {
    char pad0[0x50];
    Unk63a200Fl *p50;
    char pad54[0x9d0 - 0x54];
    i16 s9d0;
    char pad9d2[0x12fc - 0x9d2];
    i16 s12fc;
};

struct Objlb1x0063a110 {
    char pad0[0x11d8];
    f32 f11d8;
    f32 f11dc;
    char pad1[0x130c - 0x11e0];
    u32 f130c;
    char pad2[0x131d - 0x1310];
    u8 f131d;
};

struct Unklb1x0063a360Obj {
    char pad0[0x50];
    void *model;               // 0x50
    Unklb1x0063a2f0Inner *p54; // 0x54
    char pad58[2];
    u16 facing; // 0x5a
    char pad5c[0x80 - 0x5c];
    nuvec_s v80; // 0x80
    char pad8c[0xac - 0x8c];
    f32 radius; // 0xac
    char padb0[0x1dc - 0xb0];
    f32 bounds_radius; // 0x1dc
    char pad1e0[0x9a8 - 0x1e0];
    Unklb1x0063a360Obj *force_target; // 0x9a8
    char *blowup;                     // 0x9ac
    char pad9b0[0x9d0 - 0x9b0];
    i16 s9d0; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 b9db; // 0x9db
    char pad9dc[3];
    u8 b9df; // 0x9df
    char pad9e0[0x1440 - 0x9e0];
    f32 velocity_x; // 0x1440
    f32 f1444;
    f32 velocity_z; // 0x1448
};

struct Unklb1x0063a5a0View {
    char pad0[0x80];
    nuvec_s v80;
    char pad8c[0x9a8 - 0x8c];
    void *p9a8;
    char pad9ac[0x9e4 - 0x9ac];
    u32 f9e4;
    char pad9e8[0x131e - 0x9e8];
    u8 b131e;
    u8 b131f;
};
struct nuvec_s;

struct Unklb1x_63a_cd0Inner {
    char pad0[0x14e];
    u8 b14e;
};

struct Unklb1x_63a_cd0Link {
    char pad0[0x24];
    Unklb1x_63a_cd0Inner *p24;
};

struct Unklb1x_63a_cd0Obj {
    char pad0[0x50];
    Unk5c9e20Obj *p50;
    Unklb1x_63a_cd0Link *p54;
};

struct Unk63a750Anim {
    u8 pad0[0xa];
    u8 locator;
};

struct Unklb1x_63a_750Model {
    u8 pad0[8];
    Unk63a750Anim **anims;
};

struct Unk63a750CharData {
    u8 pad0[0xb0];
    f32 movement_speed; // 0xb0
    u8 padb4[0x13c - 0xb4];
    u32 flags13c;
    u8 pad140[0x148 - 0x140];
    u32 flags148;
    u8 pad14c[0x1b4 - 0x14c];
    u16 sfx;
};

struct Unk63a750Def {
    u8 pad0[4];
    u32 flags4;
    u8 pad8[0x24 - 8];
    Unk63a750CharData *data;
};

struct Unk63a750Blowup {
    u8 pad0[0x58];
    nuvec_s mid_position; // 0x58
    u8 pad64[0x68 - 0x64];
    f32 min_y; // 0x68
    u8 pad6c[0x74 - 0x6c];
    f32 max_y; // 0x74
    u8 pad78[0xa0 - 0x78];
    u32 status; // 0xa0
};

struct Unklb1x_63a_750Obj {
    u8 pad0[0x50];
    Unklb1x_63a_750Model *model; // 0x50
    Unk63a750Def *def;           // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing; // 0x5a
    u8 pad5c[0x68 - 0x5c];
    f32 velocity_x; // 0x68
    u8 pad6c[0x70 - 0x6c];
    f32 velocity_z; // 0x70
    u8 pad74[0x80 - 0x74];
    nuvec_s position; // 0x80
    u8 pad8c[0xa4 - 0x8c];
    f32 scale; // 0xa4
    u8 pada8[0x17c - 0xa8];
    f32 min_y; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 max_y; // 0x188
    u8 pad18c[0x1fc - 0x18c];
    u32 flags; // 0x1fc
    u8 pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257;
    u8 pad258[0x9ac - 0x258];
    Unk63a750Blowup *blowup; // 0x9ac
    u8 pad9b0[0x9d0 - 0x9b0];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9da - 0x9d2];
    u8 multiplier_count; // 0x9da
    i8 context;          // 0x9db
    u8 pad9dc[0x9df - 0x9dc];
    u8 movement_state; // 0x9df
    u8 pad9e0[0x9e4 - 0x9e0];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0xb88 - 0x9e8];
    Unk63a750Anim *pb88;
    u8 padb8c[0x112c - 0xb8c];
    nupad_s **pad; // 0x112c
    u8 pad1130[0x1310 - 0x1130];
    u32 runtime_flags; // 0x1310
    u8 pad1314[0x1327 - 0x1314];
    u8 attack_locator; // 0x1327
    u8 pad1328[0x1410 - 0x1328];
    u32 f1410;
    u8 pad1414[0x1534 - 0x1414];
    f32 f1534;
    u8 pad1538[0x15b0 - 0x1538];
    u16 w15b0;
};
