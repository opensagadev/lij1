// legogame/unk_00599fe0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
struct Unklb1x_5a7_210Obj;

typedef struct TECHNO_s {
    u8 pad0[0x40];
    char name[0x10];  // 0x40
    nuvec_s position; // 0x50
    nuvec_s v5c;      // 0x5c
    f32 f68;
    f32 f6c;                   // 0x6c
    void *p70;                 // 0x70
    f32 f74;                   // 0x74
    struct TECHNOTYPE_s *type; // 0x78
    i16 s7c;                   // 0x7c
    u16 s7e;
    u16 s80;
    u8 b82;  // 0x82
    u8 b83;  // 0x83
    i32 i84; // 0x84
    u16 s88;
    u8 pad8a;
    u8 active : 1;  // 0x8b
    u8 visible : 1; // 0x8b bit 1
    u8 b2 : 1;
    u8 b3 : 1;
    u8 done : 1; // 0x8b bit 4
    u8 b5 : 1;
    char name8c[0x10];              // 0x8c
    char name9c[0x1c];              // 0x9c
    struct Unklb1x_5a7_210Obj *pb8; // 0xb8
    f32 fbc;
    f32 fc0;
    f32 fc4;  // 0xc4
    i16 inst; // 0xc8, pickup platform instance, -1 when hidden
    u8 padca[0xcc - 0xca];
} TECHNO;

typedef struct TECHNOPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
    u32 done[1];    // 0x08
} TECHNOPROGRESS;

// GLOBAL: LEGOINDY 0x009332d8
static char *Techno_OutputNames[3] = {"Active", "Special Button Down", "Got Handle"};

typedef struct TECHNOTYPE_s {
    char *name; // 0x00
    u8 pad4[0x14 - 4];
    u8 b14;   // 0x14
    char b15; // 0x15, pickup platform type, -1 for none
    u8 pad16[0xa0 - 0x16];
} TECHNOTYPE;

struct PickupTypeView {
    char pad0[0x15];
    char b15;
};

struct PickupTechno {
    char pad0[0x78];
    PickupTypeView *type;
    char pad7c[0xc8 - 0x7c];
    short inst;
    char padca[0xcc - 0xca];
};

struct PickupWorld {
    char pad0[0x51ec];
    PickupTechno *technos;
    i32 count;
};

struct TechnoViewFlags {
    char pad0[0x12];
    u16 flags;
};

struct TechnoViewTech {
    char pad0[0x78];
    TechnoViewFlags *type;
};

struct TechnoViewInfo {
    char pad0[0x13c];
    u8 f13c;
    char pad13d[0x148 - 0x13d];
    u32 f148;
};

struct TechnoViewOwner {
    char pad0[0x24];
    TechnoViewInfo *info;
};

struct TechnoViewExtra {
    char pad0[0x14];
    u8 f14;
};

struct TechnoViewWorld {
    char pad0[0x54];
    TechnoViewOwner *owner;
    char pad58[0x1144 - 0x58];
    TechnoViewExtra *extra;
};

struct Unklb1x_5a7_010World {
    char pad0[0x51ec];
    TECHNO *ents;
    i32 count;
};

struct Unk5a7140Ent {
    char pad0[0x50];
    f32 p50[3];
    f32 p5c[3];
    f32 f68;
    char pad6c[0x8b - 0x6c];
    u8 flags8b;
    char pad8c[0xcc - 0x8c];
};

struct Unklb1x_5a7_140World {
    char pad0[0x51ec];
    Unk5a7140Ent *ents;
    i32 count;
};

struct Unklb1x_5a7_3d0Special {
    char pad0[0xe];
    u8 active;
    char padf;
};

struct Unklb1x_5a7_3d0SlotA {
    i16 id;
    i8 axis;
    u8 scale;
    u16 angle;
    u16 pad6;
    nuvec_s v;
};

struct Unklb1x_5a7_3d0SlotB {
    i16 id;
    char pad2[6];
    nuvec_s v;
};

struct Unklb1x_5a7_3d0Type {
    char pad0[0x12];
    u16 f12;
    char pad14[0x16 - 0x14];
    i16 id16;
    char pad18[0x1c - 0x18];
    Unklb1x_5a7_3d0SlotA a[4];
    Unklb1x_5a7_3d0SlotB b[2];
};

struct Unklb1x_5a7_3d0PlayerRec {
    char pad0[0x13c];
    u32 f13c;
    char pad140[0x148 - 0x140];
    u32 f148;
};

struct Unklb1x_5a7_3d0PlayerMid {
    char pad0[0x24];
    Unklb1x_5a7_3d0PlayerRec *rec;
};

struct Unklb1x_5a7_3d0Link {
    char pad0[0x14];
    u8 b14;
};

struct Unklb1x_5a7_3d0Player {
    char pad0[0x54];
    Unklb1x_5a7_3d0PlayerMid *mid;
    char pad58[0x1144 - 0x58];
    Unklb1x_5a7_3d0Link *link;
};

struct Unk5a73d0Ent {
    char pad0[0x50];
    nuvec_s p50;
    nuvec_s p5c;
    f32 f68;
    char pad6c[0x78 - 0x6c];
    Unklb1x_5a7_3d0Type *type;
    i16 s7c;
    i16 s7e;
    i16 s80;
    char pad82[0x88 - 0x82];
    i16 s88;
    char pad8a;
    u8 flags8b;
    char pad8c[0xc0 - 0x8c];
    f32 fc0;
    char padc4[0xcc - 0xc4];
};

struct Unklb1x_5a7_3d0World {
    char pad0[0x2b04];
    Unklb1x_5a7_3d0Special *specials;
    char pad2b08[0x51ec - 0x2b08];
    Unk5a73d0Ent *ents;
    i32 count;
};

struct Unklb1x_5a7_210Obj {
    char pad0[0x1fc];
    u32 flags1fc; // 0x1fc
    char pad200[0x257 - 0x200];
    u8 b257; // 0x257
    char pad258[0x9bc - 0x258];
    TECHNO *techno; // 0x9bc
    char pad9c0[0x9db - 0x9c0];
    i8 context; // 0x9db
    char pad9dc[0x1418 - 0x9dc];
    u32 flags1418; // 0x1418
    char pad141c[0x1648 - 0x141c];
};

// FUNCTION: LEGOINDY 0x00599fe0
i32 Technos_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_technos;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0059a070
char *Techno_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TECHNO *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x0059a090
i32 Techno_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

// FUNCTION: LEGOINDY 0x0059a0a0
char *Techno_GetOutputName(GIZMO *gizmo, i32 output_index) {
    if ((u32)output_index <= 2) {
        return Techno_OutputNames[output_index];
    }
    return "Unknown";
}

struct TechnoFlagView {
    char pad0[0x1418];
    u32 flags;
};
struct nuvec_s;

struct Unklb1x_5a7_8f0Inner {
    char pad0[0x12];
    u8 flags;
};

struct Unklb1x_5a7_8f0Target {
    char pad0[0x5c];
    char pos[12];
    char pad68[0x78 - 0x68];
    Unklb1x_5a7_8f0Inner *inner;
};

struct Unklb1x_5a7_8f0Obj {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x9bc - 0x5c];
    Unklb1x_5a7_8f0Target *target;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
    char pad9dc[0x9ed - 0x9dc];
    u8 b9ed;
};

struct Unklb1x_5a7_b30Obj {
    char pad0[0x83];
    u8 kind;
    char pad84[0xb8 - 0x84];
    void *target;
};

struct Unklb1x_5a7_b30Target {
    char pad0[0x1fc];
    u32 flags;
};

struct Unklb1x_5a7_970Vt {
    char pad0[0x34];
    char *f34;
};

struct Unklb1x_5a7_970Gz {
    Unklb1x_5a7_970Vt *vt;
    char pad4[2];
    u8 type;
};

struct Unk5a7970Anim {
    char pad0[0x12];
    u8 flags12;
    char pad13[0x9e - 0x13];
    i16 sfx;
};

struct Unk5a7970Ent {
    char pad0[0x50];
    nuvec_s pos;
    char pad5c[0x74 - 0x5c];
    f32 f74;
    Unk5a7970Anim *anim;
    char pad7c[0x83 - 0x7c];
    u8 f83;
    u8 f84;
    char pad85[0x8b - 0x85];
    u8 f8b;
    char pad8c[0xb8 - 0x8c];
    Unklb1x_5a7_970Gz *gz;
};

struct Unklb1x_5a7_970Obj {
    char pad0[8];
    char packet[0x9bc - 8];
    Unk5a7970Ent *ent;
    char pad9c0[0x9d0 - 0x9c0];
    i16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    i8 f9db;
    char pad9dc[0x112c - 0x9dc];
    void **pad;
};
struct TechnoHoldPlayer;

struct TechnoHoldType {
    u8 pad0[0x10];
    i16 action; // 0x10
    u8 flags;   // 0x12
};

struct TechnoHoldTarget {
    u8 pad0[0x50];
    nuvec_s pos;       // 0x50
    nuvec_s stand_pos; // 0x5c
    u8 pad68[0x6c - 0x68];
    f32 camera_time;          // 0x6c
    TechnoHoldPlayer *player; // 0x70
    u8 pad74[0x78 - 0x74];
    TechnoHoldType *type; // 0x78
    u16 angle;            // 0x7c
    u8 pad7e[0x82 - 0x7e];
    u8 kind; // 0x82
    u8 pad83;
    u8 flags84; // 0x84
    u8 pad85[0x8b - 0x85];
    u8 in_use : 1; // 0x8b
    u8 unk1 : 1;
    u8 near_player : 1;
    u8 unk3 : 1;
    u8 built : 1;
    u8 pad8c[0xb8 - 0x8c];
    TechnoHoldPlayer *partner; // 0xb8
    u8 padbc[0xc4 - 0xbc];
    f32 range; // 0xc4
};

struct TechnoHoldAnims {
    u8 pad0[0xc];
    i32 *anims; // 0x0c
};

struct TechnoHoldPad {
    u32 pad0[2];
    u32 pressed; // 0x08
};

struct TechnoHoldPlayer {
    u8 pad0[8];
    u8 anim_packet[0x50 - 8]; // 0x08
    TechnoHoldAnims *model;   // 0x50
    u8 pad54[0x5a - 0x54];
    u16 angle;    // 0x5a
    nuvec_s feet; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s pos; // 0x80
    u8 pad8c[0x19c - 0x8c];
    nuvec_s reach_pos; // 0x19c
    u8 pad1a8[0x1b4 - 0x1a8];
    nuvec_s kill_pos; // 0x1b4
    u8 pad1c0[0x1dc - 0x1c0];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player; // 0x24c
    u8 b24d;   // 0x24d
    u8 pad24e[0x257 - 0x24e];
    u8 dead; // 0x257
    u8 pad258[0x290 - 0x258];
    char name[0x94c - 0x290]; // 0x290
    nuvec_s start_pos;        // 0x94c
    u8 pad958[0x98c - 0x958];
    f32 timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 duration; // 0x998
    u8 pad99c[0x9b8 - 0x99c];
    TechnoHoldTarget *build;  // 0x9b8
    TechnoHoldTarget *techno; // 0x9bc
    u8 pad9c0[0x9ca - 0x9c0];
    u16 start_angle; // 0x9ca
    u8 pad9cc[0x9d0 - 0x9cc];
    i16 action; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 step; // 0x9d9
    u8 pad9da;
    i8 context; // 0x9db
    u8 pad9dc[0x9e4 - 0x9dc];
    u32 flags9e4; // 0x9e4
    u8 pad9e8[0xb64 - 0x9e8];
    void *fb64; // 0xb64
    u8 padb68[0xb82 - 0xb68];
    u8 b82; // 0xb82
    u8 padb83[0x112c - 0xb83];
    TechnoHoldPad *pad; // 0x112c
    u8 pad1130[0x140c - 0x1130];
    u32 flags140c; // 0x140c
    u8 pad1410[0x1414 - 0x1410];
    u32 flags1414;     // 0x1414
    u32 bits1418 : 21; // 0x1418
    u32 near_techno : 1;
    u32 bits1418b : 10;
    u8 pad141c[0x1420 - 0x141c];
    u8 b1420; // 0x1420
    u8 pad1421[0x1544 - 0x1421];
    f32 f1544; // 0x1544
    u8 pad1548[0x15b0 - 0x1548];
    i16 character; // 0x15b0
    u8 pad15b2[0x1640 - 0x15b2];
    i16 hold_action; // 0x1640
};

struct TechnoHoldEffect {
    i32 id;
    i32 unk[4];
};

struct TechnoHoldEffects {
    u32 pad0[2];
    TechnoHoldEffect *list; // 0x08
};

struct TechnoHoldWorld {
    u8 pad0[0x138];
    TechnoHoldEffects *effects; // 0x138
};
