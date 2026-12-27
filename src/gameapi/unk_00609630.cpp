// gameapi/unk_00609630.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/timer_unk.h"

struct Unklb1x0062bf50 {
    unsigned char pad[0xb68];
    int field_b68;
};

struct Unk00609630 {
    char pad0[0xc];
    i32 c;
    i32 d;
    f32 f14;
    f32 f18;
    f32 f1c;
    char pad20[4];
    f32 f24;
};

// FUNCTION: LEGOINDY 0x00609630
void Unk00609630_Init(Unk00609630 *p) {
    p->f14 = 0.0f;
    p->f18 = 0.0f;
    p->c = 0;
    p->f24 = 0.0f;
    p->d = 0;
    p->f1c = 0.2f;
}

typedef struct MISSIONDATA_s MISSIONDATA;

typedef struct MISSIONSYS_s {
    int unk0;                      // 0x00
    MISSIONDATA *mission;          // 0x04
    unsigned char timer[0x1d - 8]; // 0x08 TIMER_s
    unsigned char active;          // 0x1d
    unsigned char flags;           // 0x1e (bit 0 = pickups, saga-pc missions.h)
    unsigned char party_count;     // 0x1f
    short party[1];                // 0x20 characters required
} MISSIONSYS;

struct SHADOWMTL_s {
    u8 pad0[0x40];
    u32 filter_mode : 4; // 0x40
    u32 alpha_mode : 2;
    u32 attrib6 : 2;
    u32 attrib8 : 2;
    u32 attrib10 : 2;
    u32 attrib12 : 2;
    u32 z_mode : 2;
    u32 attrib16 : 2;
    u32 attrib18 : 1;
    u32 attrib19 : 1;
    u32 attrib20 : 3;
    u32 attrib23 : 9;
    u8 pad44[0x54 - 0x44];
    f32 f54; // 0x54
    f32 f58; // 0x58
    f32 f5c; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 f70; // 0x70
    u16 tid; // 0x74
    u16 w76; // 0x76
    u8 pad78[0x270 - 0x78];
    u32 flags270; // 0x270
};

struct Unk_0062c5b0Entry {
    i32 v[3];
};

struct Unklb1x0062c0f0Target {
    char pad0[0x148];
    u32 flags;
};

struct Unklb1x0062c0f0Obj {
    char pad0[0xb64];
    Unklb1x0062c0f0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c070Inner {
    char pad0[0x18];
    i32 v18;
};

struct Unklb1x0062c070Target {
    char pad0[0x34];
    Unklb1x0062c070Inner *inner;
    char pad38[0xc8 - 0x38];
    u32 flags;
};

struct Unklb1x0062c070Obj {
    char pad0[0xb64];
    Unklb1x0062c070Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062bff0Target {
    char pad0[0xa0];
    u32 flags;
};

struct Unklb1x0062bff0Obj {
    char pad0[0xb64];
    Unklb1x0062bff0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062bf60Target {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x1544 - 0x258];
    f32 f1544;
};

struct Unklb1x0062bf60Obj {
    char pad0[0xb64];
    Unklb1x0062bf60Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c540Target {
    char pad0[0xb0];
    u8 flags;
};

struct Unklb1x0062c540Obj {
    char pad0[0xb64];
    Unklb1x0062c540Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c1d0Target {
    char pad0[0x6f];
    u8 flags;
};

struct Unklb1x0062c1d0Obj {
    char pad0[0xb64];
    Unklb1x0062c1d0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c450Target {
    char pad0[0x54];
    u16 flags;
};

struct Unklb1x0062c450Obj {
    char pad0[0xb64];
    Unklb1x0062c450Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c340Target {
    char pad0[0x78];
    f32 f78;
    char pad7c[0x18];
    u16 flags;
};

struct Unklb1x0062c340 {
    char pad0[0xb64];
    Unklb1x0062c340Target *target;
    i32 f68;
    f32 f6c;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7c;
    char pad80[2];
    u8 idx;
};

struct Unk0062c340Entry {
    i32 a;
    i32 b;
    i32 c;
};

struct Unklb1x0062c240Target {
    char pad0[0x71];
    u8 f71;
    char pad72[0xc];
    u16 flags;
};

struct Unklb1x0062c240Obj {
    char pad0[0xb64];
    Unklb1x0062c240Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c240Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x57];
    u8 b257;
    char pad258[0x764];
    Unklb1x0062c240Target *p9bc;
    char pad9c0[0x1b];
    i8 b9db;
    char pad9dc[0xb68];
    f32 f1544;
};

struct Unklb1x0062c3c0Target {
    char pad0[0x3c];
    i32 f3c;
    i32 f40;
    char pad44[0x2c];
    u16 f70;
    char pad72[0x2a];
    u32 flags;
};

struct Unklb1x0062c3c0Obj {
    char pad0[0xb64];
    Unklb1x0062c3c0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    f32 fb78;
    f32 fb7c;
    char pad80[2];
    u8 index;
};

struct Unklb1x0062c160Target {
    char pad0[0x26];
    u8 flags;
    char pad27[5];
    u16 f2c;
};

struct Unklb1x0062c160Obj {
    char pad0[0xb64];
    Unklb1x0062c160Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x0062c4c0Target {
    char pad0[0x8b];
    u8 flags;
};

struct Unklb1x0062c4c0Obj {
    char pad0[0xb64];
    Unklb1x0062c4c0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 index;
};

struct Unklb1x_62c_8e0Obj {
    char pad0[0x1fc];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    i8 f24c;
    char pad24d[0x257 - 0x24d];
    u8 f257;
    char pad258[0xb64 - 0x258];
    i32 fb64;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    char padb78[4];
    f32 fb7c;
    char padb80[2];
    u8 fb82;
    u8 fb83;
};

struct Unklb1x_62c_8e0Msg {
    char pad0[0xf4];
    u8 fF4;
    u8 fF5;
    u8 fF6;
    u8 fF7;
    char padf8[0x100 - 0xf8];
    u8 f100;
    char pad101[0x110 - 0x101];
    void (*fn110)(void *);
};

struct Unk62c8e0Cam {
    char pad0[0xb8];
    f32 fb8;
};

struct Unklb1x_62c_8e0World {
    char pad0[0x130];
    Unk62c8e0Cam *cam;
};

struct Unklb1x_62c_8e0Rgb {
    u8 r;
    u8 g;
    u8 b;
};

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVEC position;                          // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

// from saga-pc legoapi/charshadows.cpp

// from lb1 gameapi/unk_00609630.cpp
// FUNCTION: LEGOINDY 0x0060a4f0
static __declspec(noinline) void Unk_0060a4f0(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_0060a4f0(f32 *v, f32 a) {
    Unk_0060a4f0(v, a, a, a, a);
}

// FUNCTION: LEGOINDY 0x0060a510
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet) {
    packet->shadows[0].position.y = 2000000.0f;
    packet->shadows[1].position.y = 2000000.0f;
    packet->shadows[2].position.y = 2000000.0f;
    packet->shadows[3].position.y = 2000000.0f;
    packet->shadows[4].position.y = 2000000.0f;
}

struct Unk0062d160Data {
    u8 pad0[0x120];
    f32 shadow_radius; // 0x120
    u8 pad124[0x13c - 0x124];
    u32 flags; // 0x13c
    u8 pad140[0x174 - 0x140];
    i32 shadow_locators; // 0x174
    u8 pad178[0x1da - 0x178];
    u8 blob_shadow_alpha; // 0x1da
};

struct Unk0062d160Char {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    Unk0062d160Data *game_character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
};

struct Unklb1x0062d160Model {
    u8 pad0[0x14];
    void *points_of_interest[20]; // 0x14
};

struct Unklb1x0062d160Matrix {
    u8 pad0[0x30];
    nuvec_s translation; // 0x30
    u8 pad3c[4];
};

// view of GameObject_s (0x1648 bytes)
struct Unklb1x0062d160Obj {
    u8 pad0[0x50];
    Unklb1x0062d160Model *character_model; // 0x50
    Unk0062d160Char *character_data;       // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s position; // 0x80
    u8 pad8c[0xa8 - 0x8c];
    f32 origin_scale; // 0xa8
    u8 padac[0x1e0 - 0xac];
    f32 height; // 0x1e0
    u8 pad1e4[0x1fc - 0x1e4];
    u32 flags; // 0x1fc
    u8 pad200[0x21c - 0x200];
    f32 floor_height; // 0x21c
    u8 pad220[0x254 - 0x220];
    u8 use_model_origin; // 0x254
    u8 pad255[2];
    u8 dead; // 0x257
    u8 pad258[0x8c8 - 0x258];
    CHARACTER_SHADOW_PACKET shadows; // 0x8c8
    u8 pad92c[0x9db - 0x92c];
    i8 context; // 0x9db
    u8 pad9dc[0xb98 - 0x9dc];
    Unklb1x0062d160Matrix locator_matrices[20]; // 0xb98
    u8 pad1098[0x130c - 0x1098];
    u8 flags_130c; // 0x130c
    u8 pad130d[0x1410 - 0x130d];
    u32 flags_1410; // 0x1410
    u8 pad1414[0x1450 - 0x1414];
    f32 floor_shadow_opacity; // 0x1450
    u8 pad1454[0x1554 - 0x1454];
    f32 shadow_opacity; // 0x1554
    f32 shadow_radius;  // 0x1558
    u8 pad155c[0x1594 - 0x155c];
    i32 shadow_joint_mask; // 0x1594
    u8 pad1598[0x15a2 - 0x1598];
    u16 floor_x_rotation; // 0x15a2
    u16 floor_z_rotation; // 0x15a4
    u8 pad15a6[0x15c1 - 0x15a6];
    u8 model_draw_result; // 0x15c1
    u8 pad15c2[0x1648 - 0x15c2];
};

// FUNCTION: LEGOINDY 0x0060aab0
void Unk_0060aab0(char *unused) {
}

struct MISSIONDATA_s { // saga-pc legoapi/world/mission.h
    i16 find_character;
};

struct UnkMissionEntry {
    char pad[0x10];
    u16 time;
    char pad2[6];
};

struct UnkMissionSysView {
    UnkMissionEntry *missions;
    char pad[0x18];
    u8 count;
};

struct UnkMissionSave {
    f32 best_times[20];
    u8 completed[1];
};
