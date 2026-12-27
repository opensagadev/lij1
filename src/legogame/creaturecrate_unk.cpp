// legogame/creaturecrate_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>

struct CC_Part_s {
    u8 pad0[0x1b4];
    u32 f1b4;
    u8 pad1b8[0x1d8 - 0x1b8];
    u32 f1d8;
    u8 pad1dc[0x21c - 0x1dc];
    f32 f21c;
    u8 pad220[0x228 - 0x220];
    u32 f228;
};

// FUNCTION: LEGOINDY 0x00435ea0
void FUN_00435ea0(CC_Part_s *part, f32 elapsed) {
    part->f21c -= elapsed;
    if (part->f21c <= 0.0f) {
        part->f1b4 = 0;
        part->f1d8 = 0;
    }
}

// FUNCTION: LEGOINDY 0x00435ef0
i32 FUN_00435ef0(CC_Part_s *part) {
    if (part->f21c > 0.0f) {
        return 0;
    }
    return 1;
}

struct CC_AddPart_s {
    numtx_s *matrix;
    u32 pad4;
    nuvec_s *velocity;
    void *obj;
    u32 pad10;
    f32 f14;
    f32 f18;
    f32 gravity;
    u32 pad20;
    nuhspecial_s *special;
    u32 pad28;
    u32 flags;
    u32 pad30;
    void *fn34;
    u32 pad38[(0x50 - 0x38) / 4];
    void *fn50;
    u32 pad54;
    void *fn58;
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;
    u32 pada0[(0xd8 - 0xa0) / 4];
};

struct CC_Obj_s {
    u8 pad0[0x80];
    nuvec_s v80;
    u8 pad8c[0x1fc - 0x8c];
    u32 f1fc;
    u8 pad200[0x3ce - 0x200];
    u8 b3ce;
};
struct TORPEDOPACKET;

struct MGO_Area_s {
    u8 pad0[0x40];
};

struct MGO_Creature_s {
    u8 pad0[0x54];
    u8 count; // 0x54
    u8 pad55[0x74 - 0x55];
    MGO_Area_s *activate_area; // 0x74
    u8 pad78[0x84 - 0x78];
    u8 activation_difficulty; // 0x84
    i8 min_respawn_count;     // 0x85
    i8 max_respawn_count;     // 0x86
    u8 activation_type;       // 0x87
    f32 min_respawn_time;     // 0x88
    f32 max_respawn_time;     // 0x8c
    f32 start_stagger;        // 0x90
    u8 pad94[0xa8 - 0x94];
};

struct MGO_Sys_s {
    u8 pad0[0x224];
    MGO_Creature_s *creatures; // 0x224
    u8 pad228[0x244 - 0x228];
    MGO_Area_s *areas; // 0x244
};
struct MGO_Obj_s;

struct MGO_Member_s {
    MGO_Obj_s *owner;
};

struct MGO_Row_s {
    u8 pad0[0x31];
    u8 is_alive; // 0x31
    u8 pad32[0x38 - 0x32];
};

struct MGO_Group_s {
    MGO_Member_s *leader; // 0x00
    u8 pad4[7 - 4];
    u8 member_count; // 0x07
    u8 count_across; // 0x08
    u8 pad9[0xc - 9];
    MGO_Member_s *members[16]; // 0x0c
    u32 member_is_alive;       // 0x4c
    u32 flags;                 // 0x50
    MGO_Row_s rows[4];         // 0x54
};

struct MGO_Obj_s {
    u8 pad0[0x54];
    Unk_GameObject54 *p54; // 0x54
    u16 yaw58;             // 0x58
    u16 facing_angle;      // 0x5a
    nuvec_s position;      // 0x5c
    nuvec_s velocity;      // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s v80; // 0x80
    nuvec_s v8c; // 0x8c
    u8 pad98[0x190 - 0x98];
    nuvec_s upper_position; // 0x190
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x1e8 - 0x1a8];
    unsigned __int64 collide_mask; // 0x1e8
    unsigned __int64 contact_mask; // 0x1f0
    u32 flags1f8;                  // 0x1f8

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 13;
            u32 b1fc_13 : 1;
        };

        u8 b1fc;
    };

    u8 pad200[0x246 - 0x200];
    u16 u246; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    u8 pad258;
    u8 index; // 0x259
    u8 pad25a[0x270 - 0x25a];
    unsigned __int64 mask270; // 0x270
    u8 pad278[0x290 - 0x278];
    u8 process290[0x338 - 0x290];
    void *locator; // 0x338
    u8 pad33c[0x344 - 0x33c];
    u8 creature_set; // 0x344
    u8 pad345[0x364 - 0x345];
    u32 u364; // 0x364
    u8 pad368[0x36c - 0x368];
    u32 u36c;         // 0x36c
    f32 alert_timer;  // 0x370
    u32 alert_target; // 0x374
    u8 pad378[0x37c - 0x378];
    u32 u37c;      // 0x37c
    f32 metric380; // 0x380
    u8 pad384[0x3c8 - 0x384];
    u8 creature_index; // 0x3c8
    u8 pad3c9[0x3ce - 0x3c9];
    u8 reset_mode; // 0x3ce
    u8 pad3cf[0x3d4 - 0x3cf];
    MGO_Group_s *group; // 0x3d4
    u8 group_index;     // 0x3d8
    u8 pad3d9;
    u8 group_row; // 0x3da
    u8 pad3db[0x444 - 0x3db];
    void *respawn_locator; // 0x444
    u8 pad448[0x480 - 0x448];
    u32 flags480; // 0x480
    u8 pad484[0x494 - 0x484];
    u32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x9a8 - 0x49c];
    MGO_Obj_s *force_target; // 0x9a8
    u8 pad9ac[0x9db - 0x9ac];
    i8 context; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    Unk_GameObject112c *p112c; // 0x112c
    u8 pad1130[0x114c - 0x1130];
    TORPEDOPACKET *torpedo; // 0x114c
    u8 pad1150[0x1158 - 0x1150];
    MGO_Obj_s *rider;         // 0x1158
    MGO_Obj_s *last_takeover; // 0x115c
    u8 plb1x_ad1_160[0x11b8 - 0x1160];
    MGO_Obj_s *collision_target; // 0x11b8
    u8 plb1x_ad1_1bc[0x1304 - 0x11bc];
    u16 lean_angle; // 0x1304
    u8 pad1306[0x130c - 0x1306];
    u32 flags130c; // 0x130c
    u8 pad1310[0x131d - 0x1310];
    u8 weapon_draw_state; // 0x131d
    u8 pad131e[0x1321 - 0x131e];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322
    u8 pad1323[0x13bc - 0x1323];
    MGO_Obj_s *reciprocal_target;      // 0x13bc
    void (*tag_callback)(MGO_Obj_s *); // 0x13c0
    u8 pad13c4[0x13c8 - 0x13c4];
    unsigned __int64 mask13c8; // 0x13c8
    unsigned __int64 mask13d0; // 0x13d0
    u32 u13d8;                 // 0x13d8
    f32 f13dc;                 // 0x13dc
    u8 pad13e0[0x140c - 0x13e0];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 24;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
        };
    };

    u32 flags1410; // 0x1410
    u8 pad1414[0x1418 - 0x1414];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1534 - 0x141c];
    f32 f1534; // 0x1534
    u8 pad1538[0x153c - 0x1538];
    f32 death_timer;        // 0x153c
    f32 death_delay;        // 0x1540
    f32 invulnerable_timer; // 0x1544
    u8 pad1548[0x1574 - 0x1548];
    void *hat; // 0x1574
    u8 pad1578[0x15b0 - 0x1578];
    i16 id; // 0x15b0
    u8 pad15b2[0x15c6 - 0x15b2];
    u8 hitpoints;  // 0x15c6
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x15e8 - 0x15c8];
    u32 u15e8; // 0x15e8
    u8 pad15ec[0x1608 - 0x15ec];
    nuvec_s saved_position; // 0x1608
    u8 pad1614[0x1648 - 0x1614];
};

#define MGO_SYS ((MGO_Sys_s *)WORLD->aiSys2bf8)

struct TORPEDOPACKET {
    u8 count; // 0x00
    u8 pad1[0x3c - 1];
    nuvec_s positions[1]; // 0x3c
};

struct EXPLOSION {
    u8 pad0[8];
    GameObject_s *target; // 0x08
    u8 pad0c[0x1c - 0xc];
    f32 time;     // 0x1c
    f32 duration; // 0x20
    u8 pad24[0x38 - 0x24];
};

struct BOLT {
    u8 pad0[4];
    GameObject_s *owner; // 0x04
    u8 pad8[0x102 - 8];
    u8 active; // 0x102
    u8 pad103[0x138 - 0x103];
};

#define object ((MGO_Obj_s *)obj)

#undef object

struct PTH_Tab_s {
    char pad0[4];
    u32 f4;
};

struct PTH_P50_s {
    char pad0[8];
    PTH_Tab_s **p8;
    void **pc;
};

struct PTH_Obj_s {
    char pad0[0x50];
    PTH_P50_s *p50;
    char pad54[0x58 - 0x54];
    i16 s58;
    i16 s5a;
    char pad5c[0x80 - 0x5c];
    f32 x80;
    char pad84[4];
    f32 z88;
    char pad8c[0x246 - 0x8c];
    i16 s246;
    char pad248[0x98c - 0x248];
    f32 f98c;
    char pad990[0x9a8 - 0x990];
    PTH_Obj_s *p9a8;
    char pad9ac[0x9d0 - 0x9ac];
    i16 s9d0;
    char pad9d2[0x9db - 0x9d2];
    i8 b9db;
    char pad9dc[0x1158 - 0x9dc];
    PTH_Obj_s *p1158;
    char plb1x_ad1_15c[0x131c - 0x115c];
    u8 b131c;
    char pad131d[0x140c - 0x131d];
    u32 f140c;
    char pad1410[0x1418 - 0x1410];
    u32 f1418;
    char pad141c[0x15b0 - 0x141c];
    i16 s15b0;
};

struct SGO_Action_s {
    i32 f0;
    u32 flags;
};

struct SGO_Obj_s {
    char pad0[8];
    char anim_packet[0x50 - 8];
    PTH_P50_s *p50;

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x128];
            f32 f128;
        } *p24;
    } *p54;

    i16 s58;
    i16 s5a;
    char pad5c[0x80 - 0x5c];
    nuvec_s v80;
    char pad8c[0x1fc - 0x8c];
    u8 b1fc;
    char pad1fd[0x246 - 0x1fd];
    i16 s246;
    char pad248[0x24c - 0x248];
    i8 b24c;
    char pad24d[0x954 - 0x24d];
    f32 f954;
    char pad958[0x988 - 0x958];
    f32 f988;
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x131c - 0x9dc];
    u8 b131c;
    char pad131d[0x1418 - 0x131d];
    u32 f1418;
    char pad141c[0x15b0 - 0x141c];
    i16 s15b0;
    char pad15b2[0x162c - 0x15b2];
    i16 s162c;
};
