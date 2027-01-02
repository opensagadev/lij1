// legogame/creaturecrate_unk.cpp: ported from lb1.
#include <new>

#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/sfx_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include <stddef.h>
#include <stdio.h>
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include <stdlib.h>
#include "lb1/legogame/leveldata_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
const f32 g_unk00822bc8 = 10.0f;
f32 g_unk0090d3a8 = 0.15f;
f32 g_unk0090d3ac = 0.5f;
f32 g_unk0090d3b0 = 1e+02f;
f32 g_unk0090d3d0 = 0.7f;
i32 g_unk0090d3d4 = 1;
i32 g_unk0090d3dc = 3;
f32 g_unk0090d3e0 = 3.0f;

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

struct BurnParams00435430 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStop00435430 {
    char pad0[0x50];
    u32 flags;
};
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;

struct BurnWorld00439fd0 {
    u8 pad0[0x2abc - 0x0];
    void *burnset;
};
struct BURN_SET;
void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time);
extern "C" NUCAMERA global_camera;
extern "C" f32 FRAMETIME;
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

struct Light00435430 {
    char pad0[4];
    u8 enabled;
};
struct nulight_s;
extern "C" nulight_s *PCShadowCurrentLight;
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);

struct ShadowEd00439fd0 {
    char pad0[0x28];
    f32 c0, c1, c2;
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowWorld_s {
    u8 pad0[0x12c - 0x0];
    ShadowLevel_s *current_level;
    ShadowArea_s *area;
    u8 pad134[0x5214 - 0x134];
    ShadowEditor_s *shadow_editor;
};

void UpdateShadowFlag(void);

extern "C" i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
struct GAMECAMERA_s;
extern "C" GAMECAMERA_s *GameCam;
extern "C" void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

f32 Unk_InlineUser_00435c10(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_00435c30(f32 a, f32 b) {
    return NuFdiv(a, b);
}

f32 Unk_InlineUser_00435c80(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_00435d40(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/players_unk.cpp
void CreatureCrate_Stop(PART_s *part) {
    GameObject_s *obj = part->objd4;
    if (obj) {
        i16 debris = FindGameDebris((APIDEBRISSYS_s *)WORLD->p138, "CRATE_POP");
        if (debris != -1) {
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, debris, &part->pos);
        }
        i32 type = PARTLookupType("CRATE_PART");
        if (type != -1) {
            AddFiniteShotPART(type, &part->pos, 1);
        }
        obj->flags1fc |= 0x1000;
        obj->b3ce = 2;
        GameAudio_PlaySfx(0x70, &part->pos, 0, 0);
        GameCam_Judder(GameCam, 0.1f, 0, 0);
        NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
    }
}

void FUN_00435ea0(CC_Part_s *part, f32 elapsed) {
    part->f21c -= elapsed;
    if (part->f21c <= 0.0f) {
        part->f1b4 = 0;
        part->f1d8 = 0;
    }
}

i32 FUN_00435ef0(CC_Part_s *part) {
    if (part->f21c > 0.0f) {
        return 0;
    }
    return 1;
}

typedef void (*PART_ACTION)(PART_s *part);
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef void (*PART_KILL)(PART_s *part, i32 mode);
typedef i32 (*PART_DRAW)(PART_s *part);
struct AddPartLightData;

extern i32 g_unk009b5598;
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
extern AddPartParams Default_ADDPART;
PART_s *AddPart(AddPartParams *params);
i32 ObjHitObj_Flags(GameObject_s *obj);

// from lb1 batman/players_unk.cpp
void CreateCrateDebrisPart(GameObject_s *obj, f32 y_offset, f32 arg3) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuFdiv(0, 0);
        NuCosApprox(0);
    }
    nuvec_s velocity = {0.0f, 0.0f, 0.0f};
    numtx_s matrix;
    AddPartParams parameters;
    PART_s *part;
    i32 index = g_unk009b5598 ? 0xff : 0x11a;
    if (NuSpecialExistsFn(&WORLD->lev_objs[index].special) == 0) {
        return;
    }
    NuMtxSetTranslation(&matrix, &obj->v80);
    matrix.m31 += y_offset;
    parameters = Default_ADDPART;
    parameters.matrix = &matrix;
    parameters.velocity = &velocity;
    parameters.start_radius = 0.1f;
    parameters.end_radius = 0.1f;
    parameters.special = &WORLD->lev_objs[index].special;
    parameters.time_step = FRAMETIME;
    parameters.gravity = -2.0f;
    parameters.flags = 0x313;
    parameters.owner = obj;
    parameters.draw_fn = (i32(*)(PART_s *))FUN_00435ef0;
    parameters.move_fn = (void (*)(PART_s *, f32))FUN_00435ea0;
    parameters.stop_fn = CreatureCrate_Stop;
    part = AddPart(&parameters);
    if (part == NULL) {
        return;
    }
    part->force_flags = ObjHitObj_Flags(obj);
    if (arg3 > 0.0f) {
        part->item_lifetime = arg3;
    } else {
        part->move_callback = 0;
        part->draw_callback = 0;
        part->item_lifetime = 0.0f;
    }
    obj->flags1fc &= ~0x1000;
    obj->b3ce = 3;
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
    u64 collide_mask; // 0x1e8
    u64 contact_mask; // 0x1f0
    u32 flags1f8;     // 0x1f8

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
    u64 mask270; // 0x270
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
    u64 mask13c8; // 0x13c8
    u64 mask13d0; // 0x13d0
    u32 u13d8;    // 0x13d8
    f32 f13dc;    // 0x13dc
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

struct RemoveRow_004360e0 { // size 0x38
    u8 pad0[0x31];
    u8 is_alive; // 0x31
    u8 pad32[0x38 - 0x32];
};

struct RemoveGroup_004360e0 {
    GameObject_s **leader; // 0x0
    u8 pad4[0x7 - 0x4];
    u8 member_count; // 0x7
    u8 pad8[0xc - 0x8];
    GameObject_s **members[16]; // 0xc
    u32 member_is_alive;        // 0x4c
    u32 flags;                  // 0x50
    RemoveRow_004360e0 rows[4]; // 0x54
};

struct ProcessConfig_004360e0 {
    u8 pad0[0x14 - 0x0];
    u8 icon_special[0xc]; // 0x14
    u8 pad20[0x17d - 0x20];
    u8 shield_hit_points; // 0x17d
};

struct ProcessCharacter_004360e0 {
    u8 pad0[0x24 - 0x0];
    ProcessConfig_004360e0 *game_character; // 0x24
};

struct ProcessObject_004360e0 {
    u8 pad0[0x54 - 0x0];
    ProcessCharacter_004360e0 *character; // 0x54
    u16 yaw58;                            // 0x58
    u16 facing_angle;                     // 0x5a
    nuvec_s position;                     // 0x5c
    nuvec_s velocity;                     // 0x68
    u8 pad74[0x1e8 - 0x74];
    u64 collide_mask; // 0x1e8
    u64 collide_with; // 0x1f0
    u32 flags1f8;     // 0x1f8

    union {
        u32 flags1fc;

        struct {
            u32 : 13;
            u32 b1fc_13 : 1;
        };
    }; // 0x1fc

    u8 pad200[0x246 - 0x200];
    u16 u246; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    u8 pad258;
    u8 index; // 0x259
    u8 pad25a[0x270 - 0x25a];
    u64 mask270;   // 0x270
    u64 area_mask; // 0x278
    u8 pad280[0x290 - 0x280];
    u8 process290[0xa8]; // 0x290
    void *ai_locator;    // 0x338
    u8 pad33c[0x344 - 0x33c];
    u8 creature_set; // 0x344
    u8 pad345[0x3c8 - 0x345];
    u8 creature_index; // 0x3c8
    u8 pad3c9[0x3ce - 0x3c9];
    u8 reset_mode; // 0x3ce
    u8 pad3cf[0x3d4 - 0x3cf];
    RemoveGroup_004360e0 *group; // 0x3d4
    u8 group_member_index;       // 0x3d8
    u8 pad3d9[0x444 - 0x3d9];
    void *respawn_locator; // 0x444
    u8 pad448[0x494 - 0x448];
    u32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x9c5 - 0x49c];
    i8 context; // 0x9c5
    u8 pad9c6[0x1134 - 0x9c6];
    struct TORPEDOPACKET_s *torpedo; // 0x1134
    u8 pad1138[0x1140 - 0x1138];
    ProcessObject_004360e0 *rider;         // 0x1140
    ProcessObject_004360e0 *last_takeover; // 0x1144
    u8 pad1148[0x129d - 0x1148];
    u8 shield_hitpoints; // 0x129d
    u8 shield_state;     // 0x129e
    u8 pad129f[0x1328 - 0x129f];
    void (*tag_callback)(ProcessObject_004360e0 *); // 0x1328
    u8 pad132c[0x1330 - 0x132c];
    u64 mask1330; // 0x1330
    u64 mask1338; // 0x1338
    u8 pad1340[0x1370 - 0x1340];

    union {
        u32 flags1370;

        struct {
            u32 : 22;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
        };
    }; // 0x1370

    u32 flags1374; // 0x1374
    u8 pad1378[0x1498 - 0x1378];
    f32 f1498; // 0x1498
    u8 pad149c[0x14a0 - 0x149c];
    f32 death_timer;        // 0x14a0
    f32 death_delay;        // 0x14a4
    f32 invulnerable_timer; // 0x14a8
    u8 pad14ac[0x14d8 - 0x14ac];
    ProcessCharacter_004360e0 *hat; // 0x14d8
    u8 pad14dc[0x1522 - 0x14dc];
    u8 hitpoints;  // 0x1522
    u8 current_hp; // 0x1523
    u8 pad1524[0x15b0 - 0x1524];
};

struct ProcessWorld_004360e0 {
    u8 pad0[0x12c];
    struct LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x2bc4 - 0x130];
    MGO_Sys_s *ai_sys; // 0x2bc4
};

struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
struct GAMECAMERA_s;
struct TORPEDOPACKET_s;
extern "C" i32 HIGHGAMEOBJECT;
extern u8 aicreature_sets_alive[16];
extern "C" GameObject_s *player;
extern u8 g_unk009a5689;
extern i32 g_unk00acd53c;
extern LEVELDATA_s *g_unk009c3b3c;
extern i32 disable_narrow_socks;
void AiClear144(void *group);
void FreeTorpedoPacket(TORPEDOPACKET_s **packet);
void RemoveGameObject(GameObject_s *object, i32 mode);
void AIScriptProcess(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, AISCRIPTPROCESS_s *process, f32 elapsed);
extern "C" void ResetAICreature(GameObject_s *object, AISYS_s *system);
void SetToLastSafePos(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
extern "C" void ResetPlayerMoves(GameObject_s *object);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);
void Obj_GetSlotPos_004a5e10(GameObject_s *object, nuvec_s *position);
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

// from lb1 batman/players_unk.cpp
void FUN_004360e0(void) {
    i32 i;
    i32 j;
    ProcessObject_004360e0 *object = (ProcessObject_004360e0 *)Obj;
    memset(aicreature_sets_alive, 0, sizeof(aicreature_sets_alive));
    for (i = 0; i < HIGHGAMEOBJECT; ++i) {
        ProcessObject_004360e0 *candidate = &object[i];
        if ((candidate->flags1fc & 0x1000) != 0 && candidate->dead == 0 && candidate->creature_set != 0) {
            ++aicreature_sets_alive[candidate->creature_set - 1];
        }
    }
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) == 0) {
            continue;
        }
        if ((object->flags1f8 & 0x40000) == 0) {
            if ((object->flags1fc & 0x1000) == 0) {
                if (object->creature_index == 0xff) {
                    if (object->reset_mode == 1) {
                        object->spawn_delay -= FRAMETIME;
                        if (object->spawn_delay <= 0.0f) {
                            object->flags1fc |= 0x1000;
                            object->spawn_delay = 0.0f;
                            object->reset_mode = 2;
                        }
                    } else if (object->reset_mode != 3) {
                        if ((object->flags1f8 & 0x4000) == 0) {
                            if (object->group) {
                                i32 alive = 0;
                                i32 j;
                                for (j = 0; j < 4; ++j) {
                                    if (object->group->rows[j].is_alive) {
                                        alive = 1;
                                        break;
                                    }
                                }
                                if (!alive) {
                                    AiClear144(object->group);
                                } else {
                                    for (j = 0; j < object->group->member_count; ++j) {
                                        if (object->group->members[j] == (GameObject_s **)object) {
                                            object->group->members[j] = 0;
                                        }
                                    }
                                }
                            }
                            FreeTorpedoPacket(&object->torpedo);
                            RemoveGameObject((GameObject_s *)object, 1);
                        } else {
                            AIScriptProcess((AISYS_s *)((ProcessWorld_004360e0 *)WORLD)->ai_sys, (GameObject_s *)object,
                                            (AIPACKET_s *)object->process290, (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
                        }
                    }
                } else {
                    MGO_Sys_s *system = ((ProcessWorld_004360e0 *)WORLD)->ai_sys;
                    MGO_Creature_s *creature = &system->creatures[object->creature_index];
                    switch (object->reset_mode) {
                        case 0:
                            switch (creature->activation_type) {
                                case 0:
                                    if (g_unk009a5689 >= creature->activation_difficulty) {
                                        ResetAICreature((GameObject_s *)object, (AISYS_s *)system);
                                    } else {
                                        object->reset_mode = 4;
                                    }
                                    break;
                                case 1:
                                    if (creature->activate_area != 0) {
                                        if (player != 0) {
                                            i32 area = creature->activate_area - system->areas;
                                            u64 mask = (u64)1 << area;
                                            if ((((ProcessObject_004360e0 *)player)->area_mask & mask) != 0) {
                                                if (g_unk009a5689 >= creature->activation_difficulty) {
                                                    if (creature->count > 1 && creature->start_stagger > 0.0f &&
                                                        object->group_member_index != 0) {
                                                        object->spawn_delay = (f32)object->group_member_index * creature->start_stagger;
                                                        object->reset_mode = 1;
                                                    } else {
                                                        ResetAICreature((GameObject_s *)object, (AISYS_s *)system);
                                                    }
                                                } else {
                                                    object->reset_mode = 4;
                                                }
                                            }
                                        }
                                    } else {
                                        creature->activation_type = 0;
                                    }
                                    break;
                                case 2:
                                    if (g_unk009a5689 >= creature->activation_difficulty) {
                                        AIScriptProcess((AISYS_s *)system, (GameObject_s *)object, (AIPACKET_s *)object->process290,
                                                        (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
                                    }
                                    break;
                            }
                            break;
                        case 1: {
                            RemoveGroup_004360e0 *group = object->group;
                            if (group != 0 && (group->flags & 2) == 0) {
                                break;
                            }
                            i32 alive = 1;
                            if (creature->activation_type == 1) {
                                if (player == 0 ||
                                    (((ProcessObject_004360e0 *)player)->area_mask &
                                     ((u64)1 << (i32)(creature->activate_area - system->areas))) == 0 ||
                                    g_unk009a5689 < creature->activation_difficulty) {
                                    alive = 0;
                                }
                            }
                            if (alive) {
                                object->spawn_delay -= FRAMETIME;
                                if (object->spawn_delay <= 0.0f) {
                                    if (group != 0) {
                                        void *locator = object->ai_locator;
                                        void *respawn_locator = object->respawn_locator;
                                        for (j = 0; j < object->group->member_count; ++j) {
                                            if (object->group->members[j] != 0) {
                                                ProcessObject_004360e0 *target = (ProcessObject_004360e0 *)*object->group->members[j];
                                                target->spawn_delay = 0.0f;
                                                target->ai_locator = locator;
                                                target->respawn_locator = respawn_locator;
                                                ResetAICreature((GameObject_s *)target,
                                                                (AISYS_s *)((ProcessWorld_004360e0 *)WORLD)->ai_sys);
                                                if (object->group->leader == 0) {
                                                    object->group->leader = object->group->members[j];
                                                }
                                            }
                                        }
                                        object->group->flags &= ~8;
                                        object->group->flags &= ~4;
                                    } else {
                                        object->spawn_delay = 0.0f;
                                        ResetAICreature((GameObject_s *)object, (AISYS_s *)((ProcessWorld_004360e0 *)WORLD)->ai_sys);
                                    }
                                }
                            } else if (creature->count > 1 && creature->start_stagger > 0.0f) {
                                object->spawn_delay = (f32)object->group_member_index * creature->start_stagger;
                            }
                            break;
                        }
                    }
                }
            } else if (object->dead != 0) {
                if (object->tag_callback != 0) {
                    object->tag_callback(object);
                    object->tag_callback = 0;
                }
                if (object->invulnerable_timer > 0.0f) {
                    object->invulnerable_timer -= FRAMETIME;
                    if (object->invulnerable_timer <= 0.0f) {
                        object->invulnerable_timer = 0.0f;
                        SetToLastSafePos((GameObject_s *)object);
                        GameObjectOrigin((GameObject_s *)object);
                        object->velocity.x = object->velocity.z = 0.0f;
                        object->velocity.y = -0.1f;
                        object->u246 = object->yaw58 = object->facing_angle;
                        u32 saved_flags = object->b1fc_13;
                        ResetPlayerMoves((GameObject_s *)object);
                        object->dead = 0;
                        object->b1fc_13 = saved_flags;
                        object->current_hp = object->hitpoints;
                        object->shield_hitpoints = object->character->game_character->shield_hit_points;
                        object->shield_state = 4;
                        object->hat = 0;
                        if (NuSpecialExistsFn((nuhspecial_s *)object->character->game_character->icon_special)) {
                            object->hat = object->character;
                        }
                        object->flags1374 |= 0x200;
                        object->context = -1;
                        if (object->player_index != -1) {
                            object->f1498 = 2.5f;
                        }
                        AISysGetCharacterPathPos((AISYS_s *)((ProcessWorld_004360e0 *)WORLD)->ai_sys, (GameObject_s *)object,
                                                 (AIPACKET_s *)object->process290, 0xff, 1);
                        ProcessObject_004360e0 *vehicle = object->last_takeover;
                        if (vehicle != 0 && (vehicle->rider == 0 || vehicle->rider == object) && (vehicle->flags1fc & 0x1000) != 0 &&
                            vehicle->context != 0x2b && vehicle->dead == 0) {
                            Obj_GetSlotPos_004a5e10((GameObject_s *)vehicle, &object->position);
                            TakeOverGameObject((GameObject_s *)object, (GameObject_s *)object->last_takeover, 0, 1);
                        }
                        if ((object->flags1fc & 0x80) != 0 && ((ProcessWorld_004360e0 *)WORLD)->current_level == g_unk009c3b3c &&
                            disable_narrow_socks == 0) {
                            GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 0);
                        }
                    }
                } else {
                    if ((object->death_timer += FRAMETIME) >= object->death_delay) {
                        object->death_timer = object->death_delay;
                        ProcessObject_004360e0 *other = (ProcessObject_004360e0 *)Obj;
                        for (j = 0; j < HIGHGAMEOBJECT; ++j, ++other) {
                            other->collide_with &= ~object->collide_mask;
                            other->mask270 &= ~((u64)1 << object->index);
                            other->mask1330 &= ~((u64)1 << object->index);
                            other->mask1338 &= ~((u64)1 << object->index);
                        }
                        if ((object->flags1f8 & 0x4000) != 0) {
                            if ((object->flags1f8 & 0x400) == 0) {
                                object->invulnerable_timer = 2.0f;
                            } else {
                                MGO_Creature_s *creature = &((ProcessWorld_004360e0 *)WORLD)->ai_sys->creatures[object->creature_index];
                                u32 persistent = object->respawnable;
                                u32 respawn = object->respawn_at_origin;
                                if (!persistent) {
                                    u32 limit;
                                    if (creature->max_respawn_count != -1 && object->respawn_locator == 0) {
                                        limit = creature->min_respawn_count +
                                                (g_unk009a5689 - 1) * (creature->max_respawn_count - creature->min_respawn_count) / 9 + 1;
                                    } else {
                                        limit = object->respawn_count + 1;
                                    }
                                    if (object->respawn_count < limit) {
                                        persistent = 1;
                                        respawn = 1;
                                    }
                                }
                                if (!persistent) {
                                    object->flags1fc &= ~0x1000;
                                    object->reset_mode = 4;
                                } else if (respawn) {
                                    object->flags1fc &= ~0x1000;
                                    object->reset_mode = 1;
                                    object->spawn_delay = 1.0 - ((f64)g_unk009a5689 - 1.0) / 9.0;
                                    object->spawn_delay = creature->max_respawn_time * object->spawn_delay +
                                                          creature->min_respawn_time * (1.0f - object->spawn_delay);
                                } else {
                                    object->invulnerable_timer = 1.0f;
                                }
                            }
                        } else if (object->respawnable) {
                            object->invulnerable_timer = 1.0f;
                        } else {
                            if (object->group) {
                                i32 alive = 0;
                                i32 j;
                                for (j = 0; j < 4; ++j) {
                                    if (object->group->rows[j].is_alive) {
                                        alive = 1;
                                        break;
                                    }
                                }
                                if (!alive) {
                                    AiClear144(object->group);
                                } else {
                                    for (j = 0; j < object->group->member_count; ++j) {
                                        if (object->group->members[j] == (GameObject_s **)object) {
                                            object->group->members[j] = 0;
                                        }
                                    }
                                }
                            }
                            FreeTorpedoPacket(&object->torpedo);
                            RemoveGameObject((GameObject_s *)object, 1);
                        }
                    }
                }
            }
        } else if (g_unk00acd53c != 0 && (object->flags1fc & 0x1000) == 0 && object->creature_index == 0xff && object->reset_mode != 1 &&
                   object->reset_mode != 3 && (object->flags1f8 & 0x4000) != 0) {
            AIScriptProcess((AISYS_s *)((ProcessWorld_004360e0 *)WORLD)->ai_sys, (GameObject_s *)object, (AIPACKET_s *)object->process290,
                            (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
        }
    }
}

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
extern "C" i32 ForcePushed_SuperPush_Occurring(GameObject_s *a, GameObject_s *b);
i32 FUN_0058cfa0(APIOBJECT_s *first, APIOBJECT_s *second);
struct SUPERCOUNTER;
struct AREACUTSCENECHARACTER;
struct PLAYERITEMTYPESYS_s;

struct Unk440960Flags {
    u32 pad0 : 3;
    u32 explodes : 1;
    u32 pad4 : 3;
    u32 crushes : 1;
};
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct CHARACTERANIM_s;

struct GAMECHARACTERDATA_s {
    u8 pad0[0x58 - 0x0];
    f32 run_speed;
    u8 pad5c[0x64 - 0x5c];
    f32 hover_height; // 0x64
    u8 pad68[0xd0 - 0x68];
    f32 stun_die_chance;
    f32 die_air_punch_chance;
    u8 padd8[0xf0 - 0xd8];
    u32 flags13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u8 b0f8;
    u8 padf9[0xfc - 0xf9];
    u32 flags148; // 0xfc

    union {
        u32 flags100;

        struct {
            u32 : 25;
            u32 b14c_25 : 1;
        };
    };

    u8 pad104[0x130 - 0x104];
    f32 ai_update_distance[4];
    u8 ai_update_interval[4];
    u8 pad144[0x19c - 0x144];
    i8 ride_locator;
    u8 pad19d[0x1a0 - 0x19d];
    u8 hover_fall_mode;
    u8 pad1a1[0x1c2 - 0x1a1];
    i8 charplatform_locator; // 0x1c2
    u8 pad1c3[0x1cb - 0x1c3];
    u8 transformatron_type;
    u8 pad1cc[0x1df - 0x1cc];
    i8 weapon22b; // 0x1df
    u8 pad1e0[0x1f4 - 0x1e0];
};

struct KillGroupMember;

struct KillGroupRow { // size 0x38
    u8 pad0[0x31];
    u8 is_alive; // 0x31
    u8 pad32[0x38 - 0x32];
};

struct AIGROUP_s {
    KillGroupMember *leader; // 0x00
    u8 pad4[0x7 - 0x4];
    u8 member_count; // 0x07
    u8 count_across; // 0x08
    u8 pad9[0xc - 0x9];
    KillGroupMember *members[16]; // 0x0c
    u32 member_is_alive;          // 0x4c
    u32 flags;                    // 0x50
    KillGroupRow rows[4];         // 0x54
};

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

extern i16 id_PENGUIN_BOMB;
struct DETONATOR_s;
DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character);
extern i32 VehicleArea;
struct Unk631640Obj;
i32 FUN_00636950(Unk631640Obj *a, Unk631640Obj *b);

struct DETWORLD_s;
void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *detonator);

// from lb1 batman/players_unk.cpp
i32 Collide2Objects(APIOBJECT_s *first_api, APIOBJECT_s *second_api) {
    GameObject_s *first = (GameObject_s *)first_api;
    GameObject_s *second = (GameObject_s *)second_api;
    f32 first_vertical_velocity = first->velocity.y;
    f32 second_vertical_velocity = second->velocity.y;
    GameObject_s *a = first->objptr;
    GameObject_s *b = second->objptr;
    i32 result = ForcePushed_SuperPush_Occurring(a, b);
    if (result != 0) {
        result = (b->collide_mask & a->collide_with) || (b->collide_with & a->collide_mask) ? 1 : 2;
        first->collide_with |= second->collide_mask;
        second->collide_with |= first->collide_mask;
        return result;
    }
    result = FUN_0058cfa0(first_api, second_api);
    if (result == 2) {
        if (a->type15b0 == id_PENGUIN_BOMB) {
            DETONATOR_s *detonator = (DETONATOR_s *)a->techno;
            if (detonator != 0 && (*(GameObject_s **)((char *)detonator + 0x24)) != b) {
                Detonator_Explode((DETWORLD_s *)WorldInfo_CurrentlyActive(), detonator);
            }
        }
        if (b->type15b0 == id_PENGUIN_BOMB) {
            DETONATOR_s *detonator = (DETONATOR_s *)b->techno;
            if (detonator != 0 && (*(GameObject_s **)((char *)detonator + 0x24)) != a) {
                Detonator_Explode((DETWORLD_s *)WorldInfo_CurrentlyActive(), detonator);
            }
        }
        if (VehicleArea == 0) {
            if ((((struct CHARACTERDATA *)a->p54)->game_character->flags13c & 0x1000) &&
                ((((struct CHARACTERDATA *)b->p54)->game_character->flags148 & 0x10000000) ||
                 first->horizontal_velocity_magnitude > ((struct CHARACTERDATA *)a->p54)->game_character->run_speed * 0.5) &&
                FUN_00636950((Unk631640Obj *)a, (Unk631640Obj *)b)) {
            } else if ((((struct CHARACTERDATA *)b->p54)->game_character->flags13c & 0x1000) &&
                       ((((struct CHARACTERDATA *)a->p54)->game_character->flags148 & 0x10000000) ||
                        second->horizontal_velocity_magnitude > ((struct CHARACTERDATA *)b->p54)->game_character->run_speed * 0.5) &&
                       FUN_00636950((Unk631640Obj *)b, (Unk631640Obj *)a)) {
            } else if (second_vertical_velocity < 0.0f && (((struct CHARACTERDATA *)a->p54)->game_character->flags13c & 0x40) &&
                       a->platform_id == -1) {
                first->velocity.y = first->velocity.y + (second_vertical_velocity * 0.5);
            } else if (first_vertical_velocity < 0.0f && (((struct CHARACTERDATA *)b->p54)->game_character->flags13c & 0x40) &&
                       b->platform_id == -1) {
                second->velocity.y += first_vertical_velocity * 0.5;
            }
        }
    }
    {
        f32 maximum_velocity = ((struct CHARACTERDATA *)first->p54)->game_character->run_speed * 1.25;
        if (maximum_velocity < 1.0f) {
            maximum_velocity = 1.0f;
        }
        f32 velocity_squared = first->velocity.x * first->velocity.x + first->velocity.z * first->velocity.z;
        f32 maximum_squared = maximum_velocity * maximum_velocity;
        if (velocity_squared > maximum_squared) {
            f32 scale = maximum_velocity / NuFsqrt(velocity_squared);
            first->velocity.x *= scale;
            first->velocity.z *= scale;
        }
    }
    {
        f32 maximum_velocity = ((struct CHARACTERDATA *)second->p54)->game_character->run_speed * 1.25;
        if (maximum_velocity < 1.0f) {
            maximum_velocity = 1.0f;
        }
        f32 velocity_squared = second->velocity.x * second->velocity.x + second->velocity.z * second->velocity.z;
        f32 maximum_squared = maximum_velocity * maximum_velocity;
        if (velocity_squared > maximum_squared) {
            f32 scale = maximum_velocity / NuFsqrt(velocity_squared);
            second->velocity.x *= scale;
            second->velocity.z *= scale;
        }
    }
    return result;
}

struct ContextTechno {
    u8 pad0[0x1e];
    u8 flags1e; // 0x1e
    u8 pad1f[0x68 - 0x1f];
    u8 flags68; // 0x68
};

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern CHARCONTEXTINFO *CInfo;
extern i32 VehicleArea;
extern i16 id_Boss_Spider;
extern i16 id_transportTruck;
extern "C" GameObject_s *Player[8];
extern "C" i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
void APIObjectCollisions(i32 count, APIOBJECT_s **objects, nuvec_s *minimums, nuvec_s *maximums,
                         i32 (*collide)(APIOBJECT_s *, APIOBJECT_s *));

// from lb1 batman/players_unk.cpp
void CollideGameObjects(WORLDINFO_s *world) {
    i32 index;
    i32 player;
    i32 collision_count = 0;
    u32 player_slot_mask = 0;
    u32 hover_mask = 0;
    u32 no_hover_mask = 0;
    u32 player_collision_mask = 0;
    u32 flattened_mask = 0;
    u32 target_mask = 0;
    u32 spider_mask = 0;
    GameObject_s *object;
    GameObject_s *selected_player;
    APIOBJECT_s *collision_objects[64];
    APIOBJECT_s **object_cursor;
    nuvec_s collision_minimums[64];
    nuvec_s collision_maximums[64];
    nuvec_s *minimum_cursor;
    nuvec_s *maximum_cursor;
    nuvec_s direction;
    GAMECHARACTERDATA_s *data;
    u64 bit;
    u32 flags;
    u32 is_player;
    i8 context;
    if (world->i124 != -1 && (world->area->flags & 0x80)) {
        return;
    }
    for (index = 0, object = Obj; index < HIGHGAMEOBJECT; ++index, ++object) {
        flags = object->flags1fc;
        if (flags & 1) {
            bit = (u64)1 << object->b259;
            if (object->b24c != -1) {
                player_slot_mask |= bit;
            }
            data = ((CHARACTERDATA *)object->p54)->game_character;
            if (data->hover_height > 0.0f) {
                hover_mask |= bit;
            } else {
                no_hover_mask |= bit;
            }
            is_player = (object->flags1fc >> 7) & 1;
            if ((is_player || (object->flags1414 & 0x80000)) && !(data->flags13c & 0x40)) {
                player_collision_mask |= bit;
            }
            if (object->b9db == 0x3d && !is_player) {
                flattened_mask |= bit;
            }
            if (object->b9db == 0x46 && object->techno != 0 && (((ContextTechno *)object->techno)->flags1e & 4)) {
                target_mask |= bit;
            }
            if (object->type15b0 == id_Boss_Spider) {
                spider_mask |= bit;
            }
        }
    }
    object_cursor = collision_objects;
    object = Obj;
    minimum_cursor = collision_minimums;
    maximum_cursor = collision_maximums;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->b257 == 0 && object->b254 != 0 && object->b15c1 >= 2) {
            context = object->b9db;
            if (!(CInfo[context].flags & 0x8000) && context != 0x3b && context != 0x3c && context != 0xf && context != 0x68 &&
                context != 0x39 && !(context == 0x26 && object->special_move != -1 && (object->flags9e4 & 0x400)) &&
                !(object->b9db == 0x1f && object->b9d9 == 1)) {
                data = ((CHARACTERDATA *)object->p54)->game_character;
                if (!(data->flags13c & 0x8000) && !(object->flags1418 & 0x400000) && !(object->flags130c & 0x20) &&
                    !(context == 0x47 && (((ContextTechno *)object->techno)->flags68 & 1))) {
                    *minimum_cursor++ = object->collision_min;
                    *maximum_cursor++ = object->collision_max;
                    *object_cursor++ = (APIOBJECT_s *)object;
                    ++collision_count;
                    object->collision_exclusion_bits = 0;
                    data = ((CHARACTERDATA *)object->p54)->game_character;
                    if (data->flags13c & 0x1000) {
                        object->collision_exclusion_bits = flattened_mask;
                    }
                    if (object->type15b0 == id_Boss_Spider && object->b9db == 0x26 && !(object->flags9e4 & 0x80000000)) {
                        object->collision_exclusion_bits |= spider_mask;
                    }
                    if (object->platform_id != -1) {
                        i8 locator = ((CHARACTERDATA *)object->p54)->game_character->charplatform_locator;
                        if (locator == -1 || ((CHARACTERMODEL_s *)object->p50)->points_of_interest[locator] == 0) {
                            object->collision_exclusion_bits |= player_collision_mask;
                            for (player = 0; player < 8; ++player) {
                                selected_player = Player[player];
                                if (selected_player == 0 || !(selected_player->flags1fc & 1) || !(selected_player->flags1fc & 0x1000) ||
                                    object == selected_player || (object->type15b0 == id_transportTruck && (object->flags1fc & 2)) ||
                                    !(selected_player->f1250 > 0.0f) ||
                                    (u16)selected_player->supporting_platform_id != (u16)object->platform_id ||
                                    ((u16)selected_player->s15b8 == (u16)object->platform_id &&
                                     (selected_player->b24d != 0 || GameObjectNearFloor(selected_player, 3.0f, 0) != 0))) {
                                    continue;
                                }
                                direction.x = object->v80.x - selected_player->v80.x;
                                direction.y = 0.0f;
                                direction.z = object->v80.z - selected_player->v80.z;
                                NuVecNorm(&direction, &direction);
                                object->v200.x = direction.x;
                                object->v200.z = direction.z;
                            }
                        }
                    }
                    if (object->b9db == 0 && object->airborne_collision_target != 0) {
                        object->collision_exclusion_bits |= (u64)1 << object->airborne_collision_target->b259;
                    }
                    if (object->b9db == 0x46 && object->techno != 0 && (((ContextTechno *)object->techno)->flags1e & 4)) {
                        object->collision_exclusion_bits |= target_mask;
                    }
                    if (object->sb54 != -1 && object->bb57 != 0) {
                        object->collision_exclusion_bits = (u64)-1;
                    }
                    if (VehicleArea != 0) {
                        if (object->b24c != -1) {
                            if (((CHARACTERDATA *)object->p54)->game_character->hover_height != 0.0f) {
                                object->collision_exclusion_bits |= hover_mask;
                            } else {
                                object->collision_exclusion_bits |= ~player_slot_mask & hover_mask;
                            }
                        } else {
                            if (((CHARACTERDATA *)object->p54)->game_character->hover_height != 0.0f) {
                                object->collision_exclusion_bits |= (hover_mask & player_slot_mask) | no_hover_mask;
                            } else {
                                object->collision_exclusion_bits |= ~player_slot_mask & hover_mask;
                            }
                        }
                    }
                }
            }
        }
    }
    APIObjectCollisions(collision_count, collision_objects, collision_minimums, collision_maximums, Collide2Objects);
}

struct TORPEDOPACKET {
    u8 count; // 0x00
    u8 pad1[0x3c - 1];
    nuvec_s positions[1]; // 0x3c
};

struct BOLT {
    u8 pad0[0x4 - 0x0];
    GameObject_s *owner; // 0x04
    u8 pad8[0x102 - 0x8];
    u8 active; // 0x102
    u8 pad103[0x140 - 0x103];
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
    u8 pad0[0x50 - 0x0];
    PTH_P50_s *p50;
    u8 pad54[0x58 - 0x54];
    i16 s58;
    i16 s5a;
    u8 pad5c[0x80 - 0x5c];
    f32 x80;
    u8 pad84[0x88 - 0x84];
    f32 z88;
    u8 pad8c[0x246 - 0x8c];
    i16 s246;
    u8 pad248[0x980 - 0x248];
    f32 f980;
    u8 pad984[0x99c - 0x984];
    PTH_Obj_s *p99c;
    u8 pad9a0[0x9ba - 0x9a0];
    i16 s9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 b9c5;
    u8 pad9c6[0x1140 - 0x9c6];
    PTH_Obj_s *p1140;
    u8 pad1144[0x1298 - 0x1144];
    u8 b1298;
    u8 pad1299[0x1388 - 0x1299];
    u32 f1388;
    u8 pad138c[0x1394 - 0x138c];
    u32 f1394;
    u8 pad1398[0x150c - 0x1398];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

struct SGO_Obj_s {
    u8 pad0[0x8 - 0x0];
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
    u8 pad5c[0x80 - 0x5c];
    nuvec_s v80;
    u8 pad8c[0x1fc - 0x8c];
    u8 b1fc;
    u8 pad1fd[0x246 - 0x1fd];
    i16 s246;
    u8 pad248[0x24c - 0x248];
    i8 b24c;
    u8 pad24d[0x954 - 0x24d];
    f32 f954;
    u8 pad958[0x97c - 0x958];
    f32 f97c;
    f32 f980;
    u8 pad984[0x9ba - 0x984];
    i16 s9ba;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 b9c5;
    u8 pad9c6[0x1298 - 0x9c6];
    u8 b1298;
    u8 pad1299[0x1394 - 0x1299];
    u32 f1394;
    u8 pad1398[0x150c - 0x1398];
    i16 s150c;
    u8 pad150e[0x1598 - 0x150e];
    i16 s1598;
    u8 pad159a[0x159c - 0x159a];
};

struct ANIMPACKET_s;

struct HitModel_00437890 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct HitObject_00437890 {
    u8 pad0[0x8];
    i32 anim_packet; // 0x08
    u8 padc[0x50 - 0xc];
    HitModel_00437890 *model; // 0x50
    u8 pad54[0x58 - 0x54];
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x246 - 0x8c];
    u16 movement_angle; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 pad24d[0x980 - 0x24d];
    f32 context_timer; // 0x980
    u8 pad984[0x994 - 0x984];
    HitObject_00437890 *force_target; // 0x994
    u8 pad998[0x9ba - 0x998];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 context; // 0x9c5
    u8 pad9c6[0x1298 - 0x9c6];
    u8 jump_variant; // 0x1298
    u8 pad1299[0x1370 - 0x1299];
    u32 flags1370;
    u8 pad1374[0x137c - 0x1374];
    u32 flags137c;
    u8 pad1380[0x150c - 0x1380];
    i16 character_id; // 0x150c
};
struct GameObject_s;
extern i32 g_unk00933cf0;
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void SetFlicker(GameObject_s *object, float duration);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 AnimDuration(i32 id, i32 animation, f32 a, f32 b, i32 c);
extern "C" i32 NuAtan2D(f32 y, f32 x);

// from lb1 batman/players_unk.cpp
void PlayerTakeHit(GameObject_s *obj, GameObject_s *attacker_) {
    HitObject_00437890 *object = (HitObject_00437890 *)obj;
    HitObject_00437890 *attacker = (HitObject_00437890 *)attacker_;
    i32 animation;
    if (object->player_index != -1) {
        return;
    }
    animation = -1;
    if (object->jump_variant == 1 && object->model->animations[0x3e] != NULL) {
        animation = 0x3e;
    } else if (object->jump_variant != 1 && object->model->animations[0x3d] != NULL) {
        animation = 0x3d;
    }
    if (animation != -1 && (object->flags137c & 0x1000) == 0 && (g_unk00933cf0 == -1 || object->context != g_unk00933cf0)) {
        i32 saved = object->jump_variant;
        f32 duration;
        if (object->context == 0x1b && object->force_target != NULL && object->force_target->context == 0x1c) {
            object->force_target->context = -1;
        }
        Player_ClearContext(obj, 1);
        Player_ResetContexts(obj);
        object->context = 0x15;
        object->context_animation = (i16)animation;
        ResetAnimPacket((ANIMPACKET_s *)&object->anim_packet, animation);
        duration = AnimDuration(object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        object->context_timer = duration;
        if (duration <= 0.0f) {
            object->context_timer = 1.0f;
        }
        object->jump_variant = saved;
        SetFlicker(obj, 0.4f);
        if (attacker != NULL) {
            object->facing_angle = object->movement_facing_angle = object->movement_angle =
                NuAtan2D(attacker->collision_position.x - object->collision_position.x,
                         attacker->collision_position.z - object->collision_position.z);
        }
    } else if ((object->flags1370 & 0x20000000) != 0) {
        Player_ClearContext(obj, 1);
        Player_ResetContexts(obj);
    }
}

struct GameObject_s;
extern "C" nuvec_s v000;
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);
extern i32 g_unk00933cf0;

struct Object_00437aa0 {
    u8 pad0[0x68];
    nuvec_s velocity; // 0x68
    u8 pad74[0x97c - 0x74];
    f32 f97c;
    u8 pad980[0x9c5 - 0x980];
    i8 context; // 0x9c5
    u8 pad9c6[0x137c - 0x9c6];
    u32 flags137c;
};

i32 FUN_00437aa0(Object_00437aa0 *object) {
    object->velocity = v000;
    if ((object->flags137c & 0x1000) == 0 && (g_unk00933cf0 == -1 || object->context != g_unk00933cf0)) {
        ReleaseTakeOver((GameObject_s *)object, 1);
        object->flags137c |= 0x1000;
        object->context = 0x1e;
        object->f97c = g_unk00822bc8;
        return 1;
    }
    if (object->f97c < 9.25f) {
        object->f97c = 9.25f;
    }
    return 1;
}

i32 g_unk0090d3c4 = 1;
i32 g_unk0090d3c8 = 1;
i32 g_unk0090d3cc = 3;
NUVEC g_unk0090d4c0 = {0.0f, 0.0f, -0.05f};
u8 g_unk0090d4d0[3] = {6, 8, 7};
struct GameObject_s;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

struct bolt_s {
    void *type;          // 0x00
    GameObject_s *owner; // 0x04
    u8 pad8[0x106 - 0x8];
    u8 active; // 0x106
    u8 pad107[0x140 - 0x107];
};

struct TORPEDOPACKET_s {
    u8 count; // 0x00
    u8 pad1[0x3c - 0x1];
    nuvec_s pickup_positions[5]; // 0x3c
};

struct CHARACTERANIM_s;
struct GameObject_s;
struct GAMECHARACTERDATA_s;

struct CHARACTERANIM_s;
struct GameObject_s;
struct GAMECHARACTERDATA_s;

struct AiSelectSys {
    char pad0[0x1691];
    u8 goody_idx;    // 0x1691
    i16 reset_flags; // 0x1692
};

struct Unk440fd0Data {
    u8 pad0[0x64 - 0x0];
    f32 hover_height; // 0x64
    u8 pad68[0xf0 - 0x68];
    u32 flags13c; // 0xf0
    u8 padf4[0x100 - 0xf4];
    u32 flags14c; // 0x100
    u8 pad104[0x1c2 - 0x104];
    i8 platform_locator; // 0x1c2
    u8 pad1c3[0x1c4 - 0x1c3];
};

struct Unk440fd0CharacterData {
    u8 pad0[0x24];
    Unk440fd0Data *game_character; // 0x24
};

i32 PartDraw_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

struct GameObject_s;

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
u32 FUN_004227a0(u32 bits, struct GameObject_s *obj);

struct ModelAnimConfig_s {
    u8 pad0[0x4];
    u32 flags; // 0x4
};

struct ModelView_s {
    u8 pad0[0x8];
    ModelAnimConfig_s **animation_configs; // 0x8
    void **animations;                     // 0xc
};

struct ActivatedCharacter_s {
    u8 pad0[0x1a0];
    u8 droid_type; // 0x1a0
};

struct gameobject_s;
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
extern "C" void NewBuzz(nupad_s *pad, f32 time, i32 a);
extern "C" void SetProtocolDroidDeactivatedAction(gameobject_s *object);

// from lb1 batman/players_unk.cpp
i32 DeactivatePlayer(GameObject_s *object, f32 time, GameObject_s *by) {
    f32 saved;
    AISCRIPTPROCESS_s *process;
    if (object->b9db != 0x17 || object->f98c < time) {
        saved = object->f11cc;
        Player_ClearContext(object, 1);
        if (object->b9db != 0x3e) {
            Player_ResetContexts(object);
            object->f11cc = saved;
            process = (AISCRIPTPROCESS_s *)object->process290;
            object->b9db = 0x17;
            if (AIScriptSetBaseScriptStateByName(process, (char *)"BeenDeactivated")) {
                AIScriptProcess(WORLD->aiSys2bf8, object, (AIPACKET_s *)process, process, FRAMETIME);
            }
            if (by != NULL && (by->p54->model_flags & 0x40) != 0 && ((ActivatedCharacter_s *)object->p54->p24)->droid_type == 1 &&
                ((ModelView_s *)object->p50)->animations[0x62] != NULL) {
                object->s9d0 = 0x62;
                time = 4.0f;
            } else if (((ModelView_s *)object->p50)->animations[0x81] != NULL &&
                       !(((ModelView_s *)object->p50)->animation_configs[0x81]->flags & 2)) {
                object->s9d0 = 0x81;
            } else if (((ModelView_s *)object->p50)->animations[0x41] != NULL) {
                object->s9d0 = 0x41;
            } else {
                object->s9d0 = object->s162c;
            }
            if (object->p54->model_flags & 0x20) {
                SetProtocolDroidDeactivatedAction((gameobject_s *)object);
            }
            object->f98c = time;
            object->f998 = 0.0f;
            object->b9df = 0;
            object->f988 = 0.0f;
            NewBuzz(object->p112c->pad, 0.1f, 0);
            return 1;
        }
    }
    return 0;
}

extern "C" void ActivatePlayer(GameObject_s *object) {
    object->b9db = -1;
    if (((ModelView_s *)object->p50)->animations[0x80] != NULL) {
        object->b9db = 0x41;
        object->s9d0 = 0x80;
        object->f98c = AnimDuration(object->type15b0, 0x80, 0.0f, 0.0f, 1);
        object->f998 = 0.0f;
    }
}

extern "C" f32 DEFENDTIME;
GameObject_s *Player_FindByID(i32 id);

struct WeaponObject_s {
    u8 pad0[0x1fc];
    u32 : 7;
    u32 player_controlled : 1; // 0x1fc bit 7
    u32 : 24;
    u8 pad200[0x11a4 - 0x200];
    f32 weapon_scale; // 0x11a4
    u8 pad11a8[0x1288 - 0x11a8];
    u32 : 18;
    u32 weapon_animation : 1; // 0x1288 bit 18
    u32 : 13;
    u8 pad128c[0x134c - 0x128c];
    f32 defend_timer; // 0x134c
};

// from lb1 batman/players_unk.cpp
void FindPlayerAndSetWeapon(i32 id, i32 weapon) {
    WeaponObject_s *object = (WeaponObject_s *)Player_FindByID(id);
    if (object == NULL) {
        return;
    }
    object->weapon_animation = weapon;
    if (weapon != 0) {
        object->weapon_scale = 1.0f;
        if (!object->player_controlled) {
            object->defend_timer = DEFENDTIME;
        }
    } else {
        object->weapon_scale = 0.0f;
    }
}

struct LayerGameCharacter_s {
    u8 pad0[0xf8];
    u32 flags; // 0xf8
    u8 padfc[0x108 - 0xfc];
    u32 layer_mask;        // 0x108
    u32 layer_mask_medium; // 0x10c
    u32 layer_mask_low;    // 0x110
    u32 layer_mask_dead;   // 0x114
    u8 pad118[0x11c - 0x118];
    f32 mediumres_swapdist; // 0x11c
    f32 lowres_swapdist;    // 0x120
};

struct LayerCharacterData_s { // size 0x48
    u8 pad0[0x24];
    LayerGameCharacter_s *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct LayerCharSys_s {
    u8 pad0[0x20];
    LayerCharacterData_s *char_data; // 0x20
};

extern u32 PickupFlickerFrame;
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
u32 FUN_004227a0(u32 bits, struct GameObject_s *obj);

// from lb1 batman/players_unk.cpp
void FUN_00437e30(GameObject_s *object) {
    LayerGameCharacter_s *data;
    u32 mask;

    if (PickupFlickerFrame != 0 && object->camera_distance < WORLD->current_level->blob_shadow_fade_far) {
        if (object->camera_distance > WORLD->current_level->blob_shadow_fade_near) {
            object->shadow_opacity = 1.0f - (object->camera_distance - WORLD->current_level->blob_shadow_fade_near) /
                                                (WORLD->current_level->blob_shadow_fade_far - WORLD->current_level->blob_shadow_fade_near);
        } else {
            object->shadow_opacity = 1.0f;
        }
    } else {
        object->shadow_opacity = 0.0f;
    }
    if (PickupFlickerFrame > 0) {
        data = ((LayerCharacterData_s *)object->p54)->game_character;
        if ((data->flags & 0x20) == 0) {
            if (object->b257 != 0 &&
                (mask = ((LayerCharSys_s *)apicharsys)->char_data[*(i16 *)object->p50].game_character->layer_mask_dead) != 0) {
                object->u1584 = mask;
            } else if (object->camera_distance > data->lowres_swapdist) {
                object->u1584 = data->layer_mask_low;
            } else if (object->camera_distance > data->mediumres_swapdist) {
                object->u1584 = data->layer_mask_medium;
            } else {
                object->u1584 = data->layer_mask;
            }
            object->u1584 |= object->extra_layers;
            object->u1584 = FUN_004227a0(object->u1584, object);
        }
    }
}

// from saga-pc legogame/game_obj.cpp
void SetKillPartMom(NUVEC *momentum) {
    momentum->x = 0.0f;
    momentum->y = 1.0f;
    momentum->z = 0.0f;
    NuVecRotateZ(momentum, momentum, qrand());
    NuVecRotateX(momentum, momentum, qrand());
}

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
struct partdebrissys_s;

void AddPartDebris(partdebrissys_s *system, i32 type, nuvec_s *position);

// from lb1 legogame/players_unk.cpp
void FUN_00438020(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x6d, position);
}

// from lb1 legogame/players_unk.cpp
void FUN_00438050(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x6e, position);
    AddPartDebris((partdebrissys_s *)WORLD->p13c, 0x3, position);
}

// from lb1 legogame/players_unk.cpp
void FUN_004380a0(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x6d, position);
}

struct Unklb1x_43e_b20Stat {
    char pad0[0x12c];
    f32 thresh;
};

struct Unklb1x_43e_b20Tgt {
    char pad0[0x54];
};

struct Unklb1x_43e_b20Hold {
    char pad0[0x24];
    Unklb1x_43e_b20Stat *stat;
};

struct Unklb1x_43e_b20Tgt2 {
    char pad0[0x54];
    Unklb1x_43e_b20Hold *hold;
};

struct Unklb1x_43e_b20Obj {
    char pad0[0x24c];
    u8 b24c;
    char pad1[0x9db - 0x24d];
    char b9db;
    char pad2[0x140c - 0x9dc];
    u32 f140c;
    char pad3[0x1418 - 0x1410];
    u32 f1418;
};

struct Unklb1x_43e_ab0Obj {
    char pad0[0x1160];
    void *f1160;
};

struct Unk43d9d0Fx {
    char pad0[0x80c];
    i32 f80c;
};

struct Unk4380d0P8 {
    char pad0[8];
    Unk43d9d0Fx *p8;
};

struct Unk4380d0World {
    char pad0[0x138];
    Unk4380d0P8 *p138;
};

struct Unk4380d0Obj {
    f32 mtx[12];
    f32 px, py, pz;
    char pad3c[0x80 - 0x3c];
    f32 dx, dy, dz;
    char pad8c[0x140 - 0x8c];
    u16 f140;
};

extern "C" f32 FRAMETIME;

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos, i32 count, f32 time, i32 a, i32 b, i32 c);

static void FUN_004380d0(Unk4380d0Obj *o, f32 f) {
    f32 t[3];
    t[0] = o->dx * f + o->px;
    t[1] = o->dy * f + o->py;
    t[2] = o->dz * f + o->pz;
    NuMtxRotateZ((numtx_s *)o, o->f140);
    o->px = t[0];
    o->py = t[1];
    o->pz = t[2];
    AddVariableShotDebrisEffectTimed1(((Unk4380d0World *)WORLD)->p138->p8->f80c, t, 10, FRAMETIME, 0, 0, 0);
}

struct Unk43d9d0Obj {
    f32 mtx[12];
    f32 px, py, pz;
    char pad3c[0x80 - 0x3c];
    f32 dx, dy, dz;
    char pad8c[0x140 - 0x8c];
    u16 f140;
};

extern i32 g_unk0093ae68;
extern f32 g_unk0093af50[4];
void FUN_0043d9d0(Unk43d9d0Obj *o, f32 f);
extern f32 g_unk0093af4c;
void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);

struct Unk43d9d0P8 {
    char pad0[8];
    Unk43d9d0Fx *p8;
};

struct Unk43d9d0World {
    char pad0[0x138];
    Unk43d9d0P8 *p138;
};

struct Unk43d9d0Fx_438570 {
    char pad0[0x960];
    i32 f960;
};

struct Obj00438190 {
    u8 gap0[0x30 - 0x0];
    char pos[0x908];
    u8 pad938[0x97c - 0x938];
    f32 f97c;
    u8 pad980[0x9c3 - 0x980];
    char b9c3;
    u8 pad9c4[0x9c6 - 0x9c4];
};

void HitRumble(GameObject_s *object);

void PartStop_Flickerer(PART_s *part);

// from lb1 gameapi/unk_0065c4a0.cpp
void FUN_00438190(Obj00438190 *obj) {
    GameAudio_PlaySfx(0x70, (nuvec_s *)obj->pos, 0, 0);
    PartStop_Flickerer((PART_s *)obj);
}

struct FLICKERFX_s {
    u8 pad0[0x974];
    i32 f974; // 0x974
    u8 pad978[0x988 - 0x978];
    i32 f988; // 0x988
    u8 pad98c[0x99c - 0x98c];
    i32 f99c; // 0x99c
};

struct FLICKERLEVEL_s {
    u8 pad0[8];
    FLICKERFX_s *debris; // 0x08
};

struct FLICKERWORLD_s {
    u8 pad0[0x138];
    FLICKERLEVEL_s *level_data; // 0x138
};

struct NURAND_s;
extern NURAND_s GAMERAND;
float NuFloatRand(struct NURAND_s *rand);

void Unk_004381c0(PART_s *part) {
    f32 chance = NuFloatRand(&GAMERAND) * 100.0 + 1.0;
    if (part->scale_time < 1.0f) {
        AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f974, &part->pos.x, (i32)(part->scale_time * 20.0),
                                          FRAMETIME, 0, 0, 0);
    } else if (part->scale_time < 2.0f) {
        if (chance < g_unk00822bc8) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f99c, &part->pos.x,
                                              (i32)(part->scale_time * 3.0), FRAMETIME, qrand(), qrand(), 0);
        } else if (chance > 90.0f) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f99c, &part->pos.x,
                                              (i32)(part->scale_time * 15.0), FRAMETIME, qrand(), qrand(), 0);
        }
    } else if (part->scale_time < 5.0f) {
        if (chance < g_unk00822bc8) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f99c, &part->pos.x, 15, FRAMETIME, qrand(),
                                              qrand(), 0);
        } else if (chance > 70.0f) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f99c, &part->pos.x, 30, FRAMETIME, qrand(),
                                              qrand(), 0);
        }
        if (chance < 30.0) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f988, &part->pos.x, 1, FRAMETIME, qrand(),
                                              qrand(), 0);
        } else if (chance < 70.0f) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f988, &part->pos.x, 3, FRAMETIME, qrand(),
                                              qrand(), 0);
        } else {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f988, &part->pos.x, 20, FRAMETIME, qrand(),
                                              qrand(), 0);
        }
    } else if (part->scale_time < g_unk00822bc8) {
        if (chance < 30.0) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f988, &part->pos.x, 1, FRAMETIME, qrand(),
                                              qrand(), 0);
        } else if (chance < 70.0f) {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f988, &part->pos.x, 3, FRAMETIME, qrand(),
                                              qrand(), 0);
        } else {
            AddVariableShotDebrisEffectTimed1(((FLICKERWORLD_s *)WORLD)->level_data->debris->f988, &part->pos.x, 20, FRAMETIME, qrand(),
                                              qrand(), 0);
        }
    }
}

static i32 g_unk0090d3d8 = 200000;
static f32 g_unk0090d4bc = 0.1f;

// from lb1 batman/players_unk.cpp
void FUN_00438570(PART_s *part, f32 elapsed) {
    nuvec_s v;
    part->spin_rate = g_unk0090d3d8;
    part->rotation_z = (u16)((f32)g_unk0090d3d8 * FRAMETIME);
    NuMtxPreTranslate((numtx_s *)part, &g_unk0090d4c0);
    FUN_004380d0((Unk4380d0Obj *)part, elapsed);
    v.x = part->v80.x * g_unk0090d4bc;
    v.y = part->v80.y * g_unk0090d4bc;
    v.z = part->v80.z * g_unk0090d4bc;
    AddVariableShotDebrisEffectTimed3(*(i32 *)(*(u8 **)((u8 *)WORLD->p138 + 8) + 0x7bc), &part->pos, &v, 10, FRAMETIME, 0, 0);
}

// from saga-pc legogame/game_obj.cpp (TiePart_Move)
void FUN_00438670(Unk4380d0Obj *o, f32 f) {
    *(i32 *)((char *)o + 0x134) = -32768;
    o->f140 = (u16)(i32)(-32768.0 * FRAMETIME);
    FUN_004380d0(o, f);
}

struct Unk4386e0Character {
    u8 pad0[0x58];
    f32 run_speed; // 0x58
};

struct Unk4386e0Obj {
    u8 pad0[0x54];
    Unk440fd0CharacterData *character_data; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s v80; // 0x80
    u8 pad8c[0x22c - 0x8c];
    f32 horizontal_speed; // 0x22c
};

PART_s *AddPart(AddPartParams *params);
void FUN_00438570(PART_s *part, f32 elapsed);

// from lb1 batman/players_unk.cpp
void KillParts_VEHICLE(AddPartParams *params, i32 part, i32 mode, GameObject_s *object, i32 variant, u16 xrot, u16 yrot,
                       nuvec_s *velocity) {
    Unk4386e0Obj *obj = (Unk4386e0Obj *)object;
    if (mode != 0) {
        params->flags = 0x10;
    } else {
        params->flags = 0x400;
    }
    if (obj->horizontal_speed / ((Unk4386e0Character *)obj->character_data->game_character)->run_speed <= 0.25) {
        params->flags = 0x90;
        params->stop_fn = PartStop_Flickerer;
        params->draw_fn = PartDraw_Flickerer;
        params->impact_fn = PartImpact_Brick;
        params->gravity = -8.0f;
        params->velocity = velocity;
        AddPart(params);
        return;
    }
    switch (variant) {
        default:
            params->bounce = 0.5f;
            params->flags = 0x91;
            params->kill_fn = (PART_KILL)FUN_00438020;
            params->draw_fn = PartDraw_Flickerer;
            params->impact_fn = (PART_ACTION)FUN_004380a0;
            params->velocity = velocity;
            break;
        case 1: {
            nuvec_s spin;
            params->flags = 0x111;
            spin.x = obj->velocity.x * 0.75;
            spin.y = obj->velocity.x * 0.75;
            spin.z = obj->velocity.z * 0.75;
            if (part == 5) {
                NuVecRotateX(&spin, &spin, -yrot);
                NuVecRotateY(&spin, &spin, -xrot);
                params->move_fn = (PART_MOVE)FUN_00438670;
            } else {
                NuVecRotateX(&spin, &spin, yrot);
                NuVecRotateY(&spin, &spin, xrot);
                params->move_fn = FUN_00438570;
            }
            params->fade_time = 2.0f;
            params->kill_fn = (PART_KILL)FUN_00438020;
            params->impact_fn = (PART_ACTION)FUN_004380a0;
            params->velocity = &spin;
            PlaySfx("Tie_Spins", &obj->v80);
            break;
        }
        case 0:
            params->flags = 0x111;
            params->kill_fn = (PART_KILL)FUN_00438050;
            params->fade_time = FRAMETIME;
            params->velocity = &v000;
            break;
    }
    AddPart(params);
}

struct KnPartParams {
    numtx_s *matrix;
    u32 pad04;
    nuvec_s *velocity;
    u32 pad0c[1];
    f32 f14;
    f32 f18;
    u8 pad18[0x1c - 0x18];
    f32 gravity;
    f32 bounce;
    void *special;
    u32 pad28;
    u32 flags;
    u32 pad30;
    void *move;
    u32 pad38;
    void (*impact)(void *);
    u32 pad40;
    void (*kill)(void *);
    u32 pad48[1];
    void (*stop)(void *);
    u32 pad54;
    void (*draw)(void *);
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;
    u32 pada0;
    void *lighting;
    u32 pada8[(0xb4 - 0xa8) / 4];
    u8 padb0[0xb4 - 0xb0];
    f32 fade_time;
    u32 padb8[(0xd4 - 0xb8) / 4];
    u8 bd4;
    u8 padd5[0xd6 - 0xd5];
    u16 padd6;
};

struct KnRenderPart {
    u32 pad0;
    void **specials; // 0x04
    u32 pad8[3];
};

struct KnHierarchy {
    u32 pad0[0x168 / 4];
    i32 joint_count; // 0x168
    u32 pad16c[(0x194 - 0x16c) / 4];
    KnRenderPart *render_parts; // 0x194
};

struct KnModel {
    u32 pad0;
    KnHierarchy *hier; // 0x04
};

struct KnGameChar {
    void *make_layer_list;
    u32 pad04[(0x14 - 4) / 4];
    u32 special14[3];
    u8 pad20[0x58 - 0x20];
    f32 run_speed;
    u32 pad5c[(0xbc - 0xb4) / 4];
    u8 pad64[0x68 - 0x64];
    f32 f68;
    u32 pad068[(0x13c - 0xc0) / 4];
    u8 pade8[0xf4 - 0xe8];
    u32 flags13c;
    u32 pad0f4;
    u32 flags144;
    u32 pad0fc;
    u8 pad104[0x118 - 0x104];
    i32 layer_mask_dead;
    u32 pad118[(0x228 - 0x168) / 4];
    u8 pad1dc[0x1dd - 0x1dc];
    i8 b1dd;
    u8 pad1de[0x1df - 0x1de];
    u8 b1df;
};

struct KnCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad08[(0x24 - 8) / 4];
    KnGameChar *gc; // 0x24
};

struct KnObj {
    u32 pad0[1];
    u32 packet[(0x50 - 8) / 4];
    KnModel *model;
    u8 pad50[0x54 - 0x50];
    KnCharData *cd;
    u32 pad58[(0x68 - 0x58) / 4];
    f32 vx, vy, vz;
    u32 pad74[(0x80 - 0x74) / 4];
    nuvec_s pos80;
    u32 pad8c[(0xb8 - 0x8c) / 4];
    numtx_s world;
    u32 pad0f8[(0x22c - 0xf8) / 4];
    f32 speed;
    u32 pad230[(0x530 - 0x230) / 4];
    u32 light_data[1];
    u8 pad534[0x9c2 - 0x534];
    u16 pad9c2;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 b9c5;
    u8 pad9c6[0x11e8 - 0x9c6];
    f32 rvx, rvy, rvz;
    u32 pad11f4[(0x140c - 0x1298) / 4];
    u32 f1368;
    u32 pad136c[(0x1418 - 0x1410) / 4];
    u32 f1374;
    u32 pad1378[(0x1574 - 0x141c) / 4];
    u32 f14d0;
    u32 pad14d4[(0x1584 - 0x1578) / 4];
    u32 layers1584;
    u32 pad14e4[(0x1590 - 0x1588) / 4];
    u8 b14ec;
    u8 pad14ed[0x14f0 - 0x14ed];
    u32 pad14f0[(0x15b0 - 0x1594) / 4];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

extern i32 VehicleArea;
PART_s *AddPart(AddPartParams *params);
void FUN_0043d8c0(void *part);
void FUN_0043d9a0(void *part);

void FUN_0043db90(Unk43d9d0Obj *o, f32 f);
void FUN_0043da90(Unk43d9d0Obj *o, f32 f);
void FUN_0043d8f0(void *part);
void FUN_0043d950(void *part);

struct KnMiniPiece {
    u32 special[3]; // 0x00
    numtx_s matrix; // 0x0c
    u32 pad4c[(0x68 - 0x4c) / 4];
};

struct KnMiniKit {
    u32 pad0;
    KnMiniPiece *pieces; // 0x04
    u8 count;            // 0x08
};

struct nuhspecial_s;

struct BOLT_s;

extern i32 g_unk00933cf0;

struct AiAlertObj;
extern nuvec_s g_unk009bc360;
extern f32 g_unk009bc384;
extern GameObject_s *player;
extern GameObject_s *player2;
extern i32 nbaddies_can_see_players;

struct GAMECAMERA_s;

// Item type as the hit sound reads it.
struct Unklb1x0043ee70ItemType {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xf4 - 0x38];
    i16 hit_sfx; // 0xf4, -1 = none
};

struct Unklb1x_5f1_330Mid {
    i32 pad0[2];
    Unklb1x0043ee70ItemType *type; // 0x08
};

struct Unklb1x0043ee70Level {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

// CollideGameObjects: the techno (context 0x46) as this function reads it.
struct Unklb1x_440_fd0Target {
    u8 pad0[0x1c];
    u8 b1c; // 0x1c
    u8 b1d; // 0x1d
    u8 b1e; // 0x1e
    u8 pad1f[0x54 - 0x1f];
    GameObject_s *user; // 0x54
    u8 pad58[0xe8 - 0x58];
    u8 be8; // 0xe8
};

// GameObject_s with the fields CollideGameObjects needs.
struct Unklb1x_440_fd0Obj {
    u8 pad0[0x50];
    Unk_GameObject50 *p50;                  // 0x50
    Unk440fd0CharacterData *character_data; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1f8 - 0x190];
    u32 flags1f8;             // 0x1f8
    u32 flags1fc;             // 0x1fc
    f32 movement_direction_x; // 0x200
    u8 pad204[4];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x24a - 0x20c];
    u16 supporting_platform_id; // 0x24a
    i8 player_index;            // 0x24c
    i8 ground_flags;            // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 model_draw_result; // 0x254
    u8 pad255[2];
    u8 dead; // 0x257
    u8 pad258;
    u8 object_id; // 0x259
    u8 pad25a[0x268 - 0x25a];
    u64 collision_exclusion_bits; // 0x268
    u8 pad270[0x9a8 - 0x270];
    Unklb1x_440_fd0Obj *force_target; // 0x9a8
    u8 pad9ac[0x9bc - 0x9ac];
    Unklb1x_440_fd0Target *context_target; // 0x9bc
    u8 pad9c0[0x9d9 - 0x9c0];
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 context; // 0x9db
    u8 pad9dc[2];
    i8 special_move; // 0x9de
    u8 pad9df[0xb54 - 0x9df];
    i16 sb54; // 0xb54
    u8 padb56;
    u8 bb57; // 0xb57
    u8 padb58[0x1160 - 0xb58];
    Unklb1x_440_fd0Obj *coupled_trailer; // 0x1160
    i32 i1164;                           // 0x1164
    u8 pad1d40[0x11b8 - 0x1168];
    Unklb1x_440_fd0Obj *airborne_collision_target; // 0x11b8
    u8 plb1x_ad1_1bc[0x1250 - 0x11bc];
    f32 platform_push_timer; // 0x1250
    u8 pad1254[0x130c - 0x1254];
    u32 flags130c; // 0x130c
    u8 pad1310[0x1414 - 0x1310];
    u32 flags1414; // 0x1414
    u32 pad1418 : 24;
    u32 no_object_collision : 1; // 0x1418 bit 24
    u8 pad141c[0x15b8 - 0x141c];
    u16 terrain_platform_id; // 0x15b8
    u8 pad15ba[2];
    i16 platform_id; // 0x15bc
    u8 pad15be[0x15c1 - 0x15be];
    u8 b15c1; // 0x15c1
    u8 pad15c2[0x1648 - 0x15c2];
};
struct GAMEMESSAGE_s;
// UpdateGameObjects: the game object and character config as this function
// reads them.
struct UgoObj;

struct UgoCfg {
    u8 pad0[0xf0 - 0x0];
    u32 flags13c; // 0xf0
    u8 padf4[0x100 - 0xf4];

    union {
        u32 flags14c;

        struct {
            u32 : 25;
            u32 b14c_25 : 1;
        };
    };

    u8 pad104[0x130 - 0x104];
    f32 update_distance[4]; // 0x130
    u8 update_interval[4];  // 0x140
    u8 pad144[0x1ca - 0x144];
    i8 ride_locator; // 0x1ca
    u8 pad1cb[0x1db - 0x1cb];
    u8 variant; // 0x1db
    u8 pad1dc[0x1e7 - 0x1dc];
    u8 b1e7; // 0x1e7
}; // 0x14c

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
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s v80; // 0x80
    nuvec_s v8c; // 0x8c
    u8 pad98[0xa8 - 0x98];
    f32 scale; // 0xa8
    u8 padac[0x190 - 0xac];
    nuvec_s upper_position; // 0x190
    u8 pad19c[0x1dc - 0x19c];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 : 10;
    u32 b1f8_10 : 1;
    u32 : 7;
    u32 b1f8_18 : 1;
    u32 : 0;
    u32 b1fc_0 : 1;
    u32 : 1;
    u32 b1fc_2 : 1;
    u32 : 4;
    u32 b1fc_7 : 1;
    u32 : 4;
    u32 b1fc_12 : 1;
    u32 : 1;
    u32 jumping : 1;
    u32 : 0;
    u8 pad204[0x24e - 0x204];
    i16 platform;    // 0x24e
    i8 player_index; // 0x250
    i8 b24d;         // 0x251
    u8 pad252[0x258 - 0x252];
    u8 drawn; // 0x258
    u8 pad259[0x25b - 0x259];
    u8 dead; // 0x25b
    u8 pad25c[0x25d - 0x25c];
    u8 index; // 0x25d
    u8 pad25e[0x3d8 - 0x25e];
    UgoGroup *group; // 0x3d8
    u8 pad3dc[0x874 - 0x3dc];
    UgoSock sock; // 0x874
    u8 pad8ac[0x9dd - 0x8ac];
    u8 b9d9; // 0x9dd
    u8 pad9de[0x9df - 0x9de];
    i8 context; // 0x9df
    u8 pad9e0[0x9ec - 0x9e0];
    f32 f9e8; // 0x9ec
    u8 pad9f0[0x9f1 - 0x9f0];
    u8 b9ed; // 0x9f1
    u8 pad9f2[0x9f8 - 0x9f2];
    u8 sock_angles[4]; // 0x9f8
    u8 pad9fc[0xb8c - 0x9fc];
    struct COINPACKET_s *coin_packet; // 0xb8c
    u8 padb90[0xb9c - 0xb90];
    UgoLocator locator[21]; // 0xb9c
    u8 pad10dc[0x10f4 - 0x10dc];
    nuvec_s screen_position; // 0x10f4
    u8 pad1100[0x1118 - 0x1100];
    char *pad112c;          // 0x1118
    UgoSock *previous_sock; // 0x111c
    u8 pad1120[0x1144 - 0x1120];
    void *p1158; // 0x1144
    u8 pad1148[0x1174 - 0x1148];
    f32 f11d0; // 0x1174
    u8 pad1178[0x1198 - 0x1178];
    f32 f11f4; // 0x1198
    f32 f11f8; // 0x119c
    u8 pad11a0[0x11bc - 0x11a0];
    f32 f11fc; // 0x11bc
    f32 f1200; // 0x11c0
    u8 pad11c4[0x11cc - 0x11c4];
    f32 f120c; // 0x11cc
    u8 pad11d0[0x1220 - 0x11d0];
    f32 arrow_blend; // 0x1220
    u8 pad1224[0x1238 - 0x1224];
    f32 f1278; // 0x1238
    u8 pad123c[0x1254 - 0x123c];
    f32 f1284;              // 0x1254
    f32 f1288;              // 0x1258
    nuvec_s reset_velocity; // 0x125c
    u8 pad1268[0x12da - 0x1268];
    u16 looping_sfx; // 0x12da

    union {
        u32 flags130c;

        struct {
            u32 : 5;
            u32 b130c_5 : 1;
        };
    };

    u32 : 1;
    u32 b1310_1 : 1;
    u32 : 0;
    u8 pad12e8[0x1310 - 0x12e8];
    f32 f133c; // 0x1310
    u8 pad1314[0x1350 - 0x1314];
    void *movement_spline; // 0x1350
    void *p13c4;           // 0x1354
    u8 pad1358[0x1374 - 0x1358];
    f32 f13e4; // 0x1374
    u32 b140c_0 : 5;
    u32 : 13;
    u32 b140c_18 : 1;
    u32 : 7;
    u32 b140c_26 : 1;
    u32 b140c_27 : 1;
    u32 : 3;
    u32 b140c_31 : 1;
    u8 pad137c[0x1380 - 0x137c];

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
    };

    u32 : 16;
    u32 b1418_16 : 1;
    u8 pad1388[0x1498 - 0x1388];
    f32 collision_scale; // 0x1498
    u8 pad149c[0x14a0 - 0x149c];
    f32 f1534; // 0x14a0
    u8 pad14a4[0x14a8 - 0x14a4];
    f32 death_timer; // 0x14a8
    f32 death_delay; // 0x14ac
    u8 pad14b0[0x14b8 - 0x14b0];
    f32 flicker_time; // 0x14b8
    u8 pad14bc[0x14cc - 0x14bc];
    f32 scale_override; // 0x14cc
    u8 pad14d0[0x151c - 0x14d0];
    i16 type15b0; // 0x151c
    u8 pad151e[0x1522 - 0x151e];
    i16 room; // 0x1522
    u8 pad1524[0x152d - 0x1524];
    u8 b15c1; // 0x152d
    u8 pad152e[0x1560 - 0x152e];
    void (*move_fn)(UgoObj *object); // 0x15f4
    f32 ai_elapsed;                  // 0x1564
    nuvec_s saved_position;          // 0x1568
    f32 ai_vvel;                     // 0x1574
    u8 pad1578[0x1588 - 0x1578];
    u8 *trigger_set; // 0x1588
    u8 pad158c[0x15a8 - 0x158c];
}; // 0x1414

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
struct Unklb1x005c3d20Vec4_437fe0 {
    f32 x, y, z, w;
    Unklb1x005c3d20Vec4_437fe0 &operator=(const Unklb1x005c3d20Vec4_437fe0 &v);
};

Unklb1x005c3d20Vec4_437fe0 &Unklb1x005c3d20Vec4_437fe0::operator=(const Unklb1x005c3d20Vec4_437fe0 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
}

struct Unklb1x005c3d40Vec4_437fe0 {
    f32 x, y, z, w;
    Unklb1x005c3d40Vec4_437fe0 &operator=(const Unklb1x005c3d40Vec4_437fe0 &v);
};

Unklb1x005c3d40Vec4_437fe0 &Unklb1x005c3d40Vec4_437fe0::operator=(const Unklb1x005c3d40Vec4_437fe0 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
}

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
struct RiaScene;

struct PortalRefOut {
    RiaScene *scene;
    char *a;
    char *b;
};

struct GIZACTIONDEFN_s {
    char *name; // 0x00
    u8 pad4[8];
};
struct BOLT_s;
struct nugscn_s;
struct nuhspecial_s;

struct GIZFLOW_s {
    u8 pad0[0xd];
    u8 pointers_need_reset; // 0x0d
};

struct CHARACTERDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x16 - 8];
    i16 icon_special; // 0x16
    u8 pad18[0x48 - 0x18];
};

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

struct Flags1fc {
    u32 low : 7;
    u32 active : 1; // bit 7
    u32 high : 24;
};

struct GAMECAMERA_s {
    u8 pad0[0x11c - 0x0];
    NUVEC position;
    u8 pad128[0x1fc - 0x128];
    u16 input_yaw; // 0x1fc
};

struct Unk005c2250Area {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};

struct Unklb1x005c2250World {
    u8 pad0[0x130];
    Unk005c2250Area *area; // 0x130
};

struct Unklb1x005c2250Pad {
    u32 pad0;
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

struct Unklb1x005c2250Model {
    i16 id;     // 0x00
    u8 flags02; // 0x02
    u8 pad3[0x6c - 3];
};

struct Unk005c2250CharSys {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[4];
    Unklb1x005c2250Model *models; // 0x18
};

struct Unk005c2250CharData {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[4];
    char *file; // 0x0c
    u8 pad10[0x34 - 0x10];
    f32 bottom; // 0x34
    f32 top;    // 0x38
    u8 pad3c[0x48 - 0x3c];
};

struct Unklb1x005c2250GameChar {
    u8 pad0[0xbc];
    f32 hover_height; // 0xbc
    u8 padc0[0x13c - 0xc0];
    u32 flags13c; // 0x13c
    u8 pad140[0x148 - 0x140];
    u32 flags148; // 0x148
    u8 pad14c[0x240 - 0x14c];
};

struct Unk005c2250CharData54 {
    u8 pad0[0x18];
    void (*move_fn)(GameObject_s *); // 0x18
};

struct Unklb1x005c2250TerLayer {
    u32 flags;
    u32 pad4[6];
};

struct Unk005c2250AreaSave {
    u8 pad0[6];
    u8 minikit_complete; // 0x06
    u8 pad7[5];
};

struct Unk005c2250FreePlay {
    i16 id;
    i16 pad2;
};

struct Unk005c2250Block {
    u32 words[0x27];
};
struct GAMECHARACTERDATA_s;

struct HINT_s {
    u8 pad0[0x16];
    u8 b16; // 0x16, PlayerToggle_UpdateHint: nonzero = no toggle hint
};

struct Unk_GameObject1144 {
    u8 pad0[0x14];
    u8 flags14; // 0x14
};

typedef struct BOLT_s {
    u8 pad0[0xf0];
    u64 flags; // 0xf0
} BOLT_s;

struct GAMEMESSAGE_s {
    u8 pad000[0x101];
    i8 player; // 0x101, 0/1 = that player's pad, else all players
};

// Mac: struct HEARTPOS (0x18 bytes: the heart LoseHitPoints sends flying).
typedef struct HEARTPOS_s {
    u32 pad00[3];
    f32 scale; // 0x0c
    u32 pad10;
    i32 index; // 0x14, into WORLD->lev_objs
} HEARTPOS;

struct IDMTL_s {
    u8 pad0[0x74];
    u16 tid; // 0x74
};
struct VuVec;
struct numtl_s;

struct IDVEC_s {
    f32 x, y, z, w;
};

struct __declspec(align(16)) IDVEC2_s {
    f32 x, y, z, w;
};

struct IDSub0 {
    f32 Unklb1x00401e97();
    u8 pad[0x10];
};

struct InteractiveDisplay {
    void Unklb1x005c6df0(f32 *pos, f32 *target);
    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderRectangle(VuVec const &pos, f32 width, f32 height, u32 const &colour, numtl_s *mtl, f32 depth) const;
    void RenderSquare(VuVec const &pos, f32 size, u32 const &colour, numtl_s *mtl, f32 depth) const;
    i32 Unklb1x005c3ed0(WORLDINFO_s *world);
    void UpdateWhiteNoise(f32 dt);
    void RenderWhiteNoise(f32 alpha) const;
    void UpdateInGameSurfaceData();

    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
    virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
    virtual void DumpLevel(WORLDINFO_s *world);                              // 3
    virtual i32 GetDoesLevelLoadRender() const;                              // 4
    virtual const char *GetClassNameA() const;                               // 5
    virtual i32 GetUsesStrobePattern() const;                                // 6
    virtual i32 GetUsesWhiteNoise() const;                                   // 7
    virtual i32 GetUsesInterlacePattern() const;                             // 8
    virtual i32 GetUsesOverlayTexture() const;                               // 9
    virtual void Update(f32 dt);                                             // 10
    virtual void Render();                                                   // 11
    virtual i32 ShouldUpdate() const;                                        // 12
    virtual i32 IsVisible() const;                                           // 13
    virtual i32 RenderWhenPaused() const;                                    // 14
    virtual i32 IsCameraTarget() const;                                      // 15
    virtual i32 IsInteractiveMode() const;                                   // 16
    virtual f32 GetDisplayAspectRatio() const;                               // 17
    virtual void LoadSettings(char *name);                                   // 18
    virtual f32 GetTextScaleMultiplier() const;                              // 19
    virtual void Vfn20();                                                    // 20
    virtual i32 IsCameraTransitioning() const;                               // 21

    void UpdateBackgroundAlpha(f32 dt);
    void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character, i32 alt) const;
    void Unklb1x005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame, f32 alpha, f32 alpha2, i32 u0, i32 u1);
    i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw);
    void Unklb1x005c5070(f32 *c, f32 r, i32 p4, i32 segs, void *mtl, u32 colour);
    void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
    void Unklb1x005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl, u32 colour, i32 closed, i32 aspect, f32 *cap_a,
                         f32 *cap_b);
    void Unklb1x005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
    void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
    void Unklb1x005c3f20(const IDVEC_s &v);
    static const char *Unklb1x005c3f50();
    char *Unklb1x005c3f60();
    IDMTL_s *Unklb1x005c3f70() const;
    char *Unklb1x005c3f80();
    void RenderStrobePattern();
    void RenderInterlacePattern();
    void RenderOverlay();
    void RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl);
    u8 Unklb1x005c3f90() const;
    void Unklb1x005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl, f32 depth, i32 flag) const;
    void RenderRectangle(IDVEC2_s *pos, f32 a, f32 b, u32 *colour, numtl_s *mtl, f32 depth) const;
    void Unklb1x005c3fd0(void *a, void *b);
    __declspec(noinline) void Unklb1x005c45a0(f32 x, f32 y, f32 z) const;

    u8 pad4[0x10 - 4];
    char level_name[0x40];      // 0x010
    char transition_name[0x40]; // 0x050
    nuhspecial_s special90;     // 0x090
    f32 f9c;                    // 0x09c
    f32 fa0;                    // 0x0a0
    u8 pad0a4[0xb0 - 0xa4];
    f32 vb0[4];    // 0x0b0
    f32 vc0[4];    // 0x0c0
    IDSub0 sub0d0; // 0x0d0
    f32 e0[4];     // 0x0e0
    f32 f0[4];     // 0x0f0
    IDVEC_s v100;  // 0x100
    f32 v110[4];   // 0x110
    f32 m120[16];  // 0x120
    f32 m160[16];  // 0x160
    f32 f1a0;      // 0x1a0
    u8 pad1a4[0x1b0 - 0x1a4];
    f32 v1b0[4];               // 0x1b0
    f32 v1c0[4];               // 0x1c0
    f32 v1d0[4];               // 0x1d0
    f32 v1e0[4];               // 0x1e0
    f32 v1f0[4];               // 0x1f0
    IDVEC_s v200;              // 0x200
    IDVEC_s v210;              // 0x210
    f32 f220;                  // 0x220
    i32 i224;                  // 0x224
    i32 i228;                  // 0x228
    f32 f22c;                  // 0x22c
    i32 i230;                  // 0x230
    f32 f234;                  // 0x234
    f32 f238;                  // 0x238, strobe phase
    char texture_name_a[0x40]; // 0x23c
    char texture_name_b[0x40]; // 0x27c
    IDMTL_s *mtl_a;            // 0x2bc
    IDMTL_s *mtl_b;            // 0x2c0
    IDMTL_s *interlace_mtl;    // 0x2c4
    IDMTL_s *strobe_mtl;       // 0x2c8
    IDMTL_s *white_noise_mtl;  // 0x2cc
    u16 noise[50];             // 0x2d0
    f32 f334;                  // 0x334
    f32 f338;                  // 0x338
    i32 i33c;                  // 0x33c
};

struct IDWorldScene_s {
    u8 pad0[0x140];
    nugscn_s *scene; // 0x140
};

struct IDProj {
    u32 pad0[0x9c / 4];
    f32 f9c, fa0;
    u32 pad1[3];
    f32 pos[3];
    u32 pad2;
    f32 c[3];
    u32 pad3;
    f32 d[3];
    u32 pad4;
    f32 e[3];
    u32 pad5;
    f32 fallback[4];
    u32 pad6[4];
    f32 g[3];
    u32 pad7[0x94 / 4];
    f32 pos2[3];
    u32 pad8;
    f32 c2[3];
    u32 pad9;
    f32 d2[3];
    u32 pad10;
    f32 e2[3];
    u32 pad11;
    f32 g2[3];
    void Unklb1x005c40b0(f32 *out, f32 *in);
    void Unklb1x005c4310(f32 *out, f32 x, f32 y, f32 z);
    void Unklb1x005c4550(f32 *screen, f32 x, f32 y, f32 z);
};

struct IDV4 {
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

struct NearestPlayerView {
    char pad0[0xb0];
    NUVEC pos;
    f32 NearestPlayerDist();
};

struct __declspec(align(16)) Unklb1x005c63c0V {
    f32 x, y, z, w;
};

struct IDSTROBEMTL_s {
    u8 pad0[0x54];
    f32 r, g, b;
};

struct IDU4 {
    u32 a, b, c, d;
};

// Mac: class VuVec (16 bytes, 16-aligned) and its inline operators, as far as
// they are used here.

// A 16-byte vector member viewed as the class.
#define IDV(v) (*(VuVec *)(v))

typedef struct SPLINEPOS_s {    // size 0x20
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06

    union { // size 0x1
        u8 reached_end;
        u8 finished;
    }; // 0x07

    union { // size 0x4
        f32 segment_distance;
        f32 distance;
    }; // 0x08

    f32 segment_length; // 0x0c
    NUVEC position;     // 0x10

    union { // size 0x4
        f32 along;
        f32 normalized_position;
    }; // 0x1c
} SPLINEPOS;

typedef struct KILLPARTS_BIKE { // size 0x34
    SPLINEPOS spline_position;  // 0x00
    u8 active;                  // 0x20
    u8 unknown_21[3];           // 0x21
    struct gameobject_s *rider; // 0x24
    NUVEC rider_position;       // 0x28
} KILLPARTS_BIKE;

KILLPARTS_BIKE KillPartsBikes[4] = {0};

void InitBikeParts(void) {
    memset(KillPartsBikes, 0, sizeof(KillPartsBikes));
}

i32 FindFreeBikePart(void) {
    i32 index;
    for (index = 0; index < 4; ++index) {
        if (KillPartsBikes[index].active == 0) {
            return index;
        }
    }
    return -1;
}

struct BIKECAMERA_s {
    u8 pad0[0x68];
    nuvec_s position; // 0x68
};

struct BIKERIDER_s {
    u8 pad0[0x5c];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x1fc - 0x74];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 in_use : 1; // 0x1fc
            u32 : 11;
            u32 active : 1; // 0x1fc bit 12
            u32 : 19;
        };
    };

    u8 pad200[0x22c - 0x200];
    f32 horizontal_speed; // 0x22c
    u8 pad230[0x244 - 0x230];
    u16 x_rotation; // 0x244
    u16 y_rotation; // 0x246
    u16 z_rotation; // 0x248
    u8 pad24a[0x828 - 0x24a];
    f32 f828; // 0x828
    f32 f82c; // 0x82c
    f32 f830; // 0x830
    f32 f834; // 0x834
    f32 f838; // 0x838
    f32 f83c; // 0x83c
    u8 pad840[0x1374 - 0x840];
    u32 flags1374; // 0x1374
    u32 flags1378; // 0x1378
    u8 pad137c[0x1560 - 0x137c];
    nuvec_s last_position; // 0x1560
};

struct BIKEPART_s {
    union {
        numtx_s matrix; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    u8 pad40[0x80 - 0x40];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x100 - 0x8c];
    f32 time_remaining; // 0x100
    f32 duration;       // 0x104
    u8 pad108[0x13c - 0x108];
    u16 x_rotation; // 0x13c
    u16 y_rotation; // 0x13e
    u16 z_rotation; // 0x140
    u8 pad142[0x21c - 0x142];
    f32 bike; // 0x21c
};

struct BIKEFX_s {
    u8 pad0[0x7bc];
    i32 f7bc; // 0x7bc
};

struct BIKELEVEL_s {
    u8 pad0[8];
    BIKEFX_s *debris; // 0x08
};

struct BIKEWORLD_s {
    u8 pad0[0x138];
    BIKELEVEL_s *level_data; // 0x138
};

extern struct GAMECAMERA_s *GameCam;
extern "C" GameObject_s *Player[8];
extern nuvec_s v001;
u16 SeekRot(u16 current, u16 target, f32 rate);
extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);
void MoveSplinePosition(SPLINEPOS *position, f32 distance);
extern "C" void PointAlongSpline(struct nugspline_s *spline, f32 along, nuvec_s *position, u16 *y_rotation, u16 *x_rotation, i32 looping);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

// Moves the last part of an exploding bike: along its spline, or behind the player while it points up.
void FUN_00438970(BIKEPART_s *part) {
    numtx_s matrix;
    nuvec_s point;
    nuvec_s position;
    nuvec_s velocity;
    i32 x_rotation;
    i32 y_rotation;
    f32 distance = ((BIKERIDER_s *)Player[0])->horizontal_speed * FRAMETIME * 1.1f;
    f32 ratio = part->time_remaining / part->duration;
    KILLPARTS_BIKE *bike = &KillPartsBikes[(i32)part->bike];
    nuvec_s *camera = &((BIKECAMERA_s *)GameCam)->position;
    if (bike->spline_position.spline != NULL) {
        f32 swing;
        position = *(nuvec_s *)&bike->spline_position.position;
        MoveSplinePosition(&bike->spline_position, distance);
        PointAlongSpline(bike->spline_position.spline, bike->spline_position.along, &point, (u16 *)&y_rotation, (u16 *)&x_rotation, 1);
        y_rotation += 0x8000;
        if (distance < 0.0f) {
            y_rotation += 0x8000;
            x_rotation = (u16)-x_rotation;
        }
        swing = NuFabs(NuCosApprox(-(i32)(-(ratio * 32768.0))));
        part->x_rotation =
            SeekRot(part->x_rotation, -x_rotation - (u16)((1.0 - (NuCosApprox((i32)(ratio * 32768.0)) + 1.0) * 0.5) * 5461.0), 10.0f);
        part->y_rotation = SeekRot(part->y_rotation, y_rotation - (u16)((1.0 - swing) * 5461.0 - 2730.0), 10.0f);
        part->z_rotation =
            SeekRot(part->z_rotation, y_rotation - (u16)((NuCosApprox((i32)(ratio * 16384.0 + 32768.0)) + 1.0) * -196608.0), 10.0f);
        GameShadow(0, (nuvec_s *)&bike->spline_position.position, 3.0f, 0);
        NuMtxSetIdentity(&matrix);
        NuMtxPreRotateX(&matrix, part->x_rotation);
        NuMtxPreRotateY(&matrix, part->y_rotation);
        NuMtxPreRotateZ(&matrix, part->z_rotation);
        NuMtxTranslate(&matrix, (nuvec_s *)&bike->spline_position.position);
        part->matrix = matrix;
        NuVecSub(&velocity, (nuvec_s *)&bike->spline_position.position, &position);
        NuVecScale(&velocity, &velocity, 1.0f / FRAMETIME);
        part->velocity = velocity;
        AddVariableShotDebrisEffectTimed1(((BIKEWORLD_s *)WORLD)->level_data->debris->f7bc,
                                          (f32 *)&KillPartsBikes[(i32)part->bike].spline_position.position, 5, FRAMETIME, x_rotation,
                                          y_rotation, 0);
    } else {
        f32 swing;
        position.x = part->position.x;
        position.y = part->position.y;
        position.z = part->position.z;
        swing = NuFabs(NuCosApprox(-(i32)(ratio * -32768.0)));
        part->x_rotation = SeekRot(part->x_rotation, 0xd556, 10.0f);
        part->y_rotation = SeekRot(part->y_rotation, ((BIKERIDER_s *)Player[0])->y_rotation + 0x4000, 10.0f);
        part->z_rotation = SeekRot(part->z_rotation, (u16)((NuCosApprox((i32)(ratio * 16384.0 + 32768.0)) + 1.0) * 196608.0), 10.0f);
        GameShadow(0, &position, 3.0f, 0);
        velocity = v001;
        NuVecRotateY(&velocity, &velocity, (u16)(2730.0 - (1.0 - swing) * 5461.0));
        NuVecScale(&velocity, &velocity, ((BIKERIDER_s *)Player[0])->horizontal_speed / FRAMETIME);
        velocity.y = 1.0 / NuCosApprox(part->x_rotation);
        point.x = SeekLinearF(position.x, camera->x, FRAMETIME * 1.8f);
        point.y = SeekLinearF(position.y, camera->y, FRAMETIME * 1.8f);
        point.z = SeekLinearF(position.z, camera->z, FRAMETIME * 1.8f);
        NuVecAdd(&point, &point, &velocity);
        NuMtxSetIdentity(&matrix);
        NuMtxPreRotateX(&matrix, part->x_rotation);
        NuMtxPreRotateY(&matrix, part->y_rotation);
        NuMtxPreRotateZ(&matrix, part->z_rotation);
        NuMtxTranslate(&matrix, &point);
        part->matrix = matrix;
        AddVariableShotDebrisEffectTimed1(((BIKEWORLD_s *)WORLD)->level_data->debris->f7bc, &point.x, 5, FRAMETIME, part->z_rotation,
                                          part->x_rotation, 0);
    }
    if (bike->rider != NULL && ((BIKERIDER_s *)bike->rider)->in_use && ((BIKERIDER_s *)bike->rider)->active) {
        ((BIKERIDER_s *)bike->rider)->flags1374 |= 0x1000000;
        ((BIKERIDER_s *)bike->rider)->flags1fc |= 0x20;
        ((BIKERIDER_s *)bike->rider)->flags1378 |= 0x40;
        bike->rider_position.x = SeekLinearF(bike->rider_position.x, camera->x, FRAMETIME);
        bike->rider_position.y = SeekLinearF(bike->rider_position.y, camera->y - 2.0, FRAMETIME * 1.5);
        bike->rider_position.z = SeekLinearF(bike->rider_position.z, camera->z, FRAMETIME);
        ((BIKERIDER_s *)bike->rider)->position = *(nuvec_s *)&bike->rider_position;
        ((BIKERIDER_s *)bike->rider)->last_position = ((BIKERIDER_s *)bike->rider)->position;
        ((BIKERIDER_s *)bike->rider)->velocity = velocity;
        ((BIKERIDER_s *)bike->rider)->x_rotation += (u16)(NuFloatRand(&GAMERAND) * 2730.0);
        ((BIKERIDER_s *)bike->rider)->y_rotation += (u16)(NuFloatRand(&GAMERAND) * 2730.0);
        ((BIKERIDER_s *)bike->rider)->z_rotation += (u16)(NuFloatRand(&GAMERAND) * 2730.0);
        ((BIKERIDER_s *)bike->rider)->f828 = 1.0f;
        ((BIKERIDER_s *)bike->rider)->f82c = 1.0f;
        ((BIKERIDER_s *)bike->rider)->f830 = 1.0f;
        ((BIKERIDER_s *)bike->rider)->f834 = 1.0f;
        ((BIKERIDER_s *)bike->rider)->f838 = 1.0f;
        ((BIKERIDER_s *)bike->rider)->f83c = 1.0f;
    } else if (bike->rider != NULL) {
        bike->rider = NULL;
    }
}

// from lb1 legogame/unk_00431950.cpp
i32 Unk_00439450(void) {
    return 1;
}

void Unk_004381c0(PART_s *part);
struct Obj00438190;
void FUN_00438190(Obj00438190 *obj);
i32 PartDraw_Flickerer(PART_s *part);
PART_s *AddPart(AddPartParams *params);

void FUN_00439460(AddPartParams *params, i32 unused, i32 settled) {
    PART_s *part;
    params->flags = settled != 0 ? 0x110 : 0x500;
    params->velocity->z = 0.0f;
    params->velocity->y = 0.0f;
    params->velocity->x = 0.0f;
    params->update_fn = Unk_004381c0;
    params->stop_fn = (PART_ACTION)FUN_00438190;
    params->draw_fn = PartDraw_Flickerer;
    part = AddPart(params);
    if (part != NULL) {
        *(f32 *)((u8 *)part + 0x100) = g_unk00822bc8;
    }
}

struct KpRenderPart {
    u32 pad0;
    void **specials; // 0x04
    u32 pad8[3];
};

struct KpHierarchy {
    u32 pad0[0x168 / 4];
    i32 joint_count; // 0x168
    u32 pad16c[(0x194 - 0x16c) / 4];
    KpRenderPart *render_parts; // 0x194
};

struct KpModel {
    u32 pad0;
    KpHierarchy *hier; // 0x04
};

struct KpGameChar {
    void *make_layer_list; // 0x00
    u32 pad04[(0x64 - 4) / 4];
    f32 f64; // 0x64
    u32 pad68[(0xf8 - 0x68) / 4];
    u32 flagsf8; // 0xf8
    u32 padfc[(0x114 - 0xfc) / 4];
    i32 layer_mask_dead; // 0x114
};

struct KpCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad08[(0x24 - 8) / 4];
    KpGameChar *gc; // 0x24
};

struct KpMtx {
    f32 m[16];
};

struct KpObj {
    u32 pad0[2];
    u32 packet[(0x50 - 8) / 4];
    KpModel *model;
    KpCharData *cd;
    u32 pad58[(0x68 - 0x58) / 4];
    f32 vx, vy, vz;
    u32 pad74[(0xb8 - 0x74) / 4];
    KpMtx world;
    u32 pad0f8[(0x530 - 0xf8) / 4];
    u32 light_data[1];
    u32 pad534[(0x9d8 - 0x534) / 4];
    u16 pad9d8;
    u8 pad9da[0x9db - 0x9da];
    i8 b9db;
    u32 pad9dc[(0x1258 - 0x9dc) / 4];
    f32 rvx, rvy, rvz;
    u32 pad1298[(0x14e8 - 0x1298) / 4];
    u8 pad14b4[0x14e8 - 0x14b4];
    u32 layers1584;
};

struct KpPartParams {
    KpMtx *matrix;            // 0x00
    u32 pad04;                // 0x04
    nuvec_s *velocity;        // 0x08
    u32 pad0c[2];             // 0x0c
    f32 f14;                  // 0x14
    f32 f18;                  // 0x18
    f32 gravity;              // 0x1c
    u32 pad20;                // 0x20
    void *special;            // 0x24
    u32 pad28;                // 0x28
    u32 flags;                // 0x2c
    u32 pad30[3];             // 0x30
    void (*impact)(PART_s *); // 0x3c
    u32 pad40[4];             // 0x40
    void (*stop)(PART_s *);   // 0x50
    u32 pad54;                // 0x54
    i32 (*draw)(PART_s *);    // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;  // 0x9c
    u32 pada0;      // 0xa0
    void *lighting; // 0xa4
    u32 pada8[(0xd4 - 0xa8) / 4];
    u8 bd4; // 0xd4
    u8 padd5;
    u16 padd6;
};

extern i32 MakeLayerList;
struct CHARACTER_MODEL_LAYERS;
void EvalModelAnim(CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, numtx_s *world_matrix, numtx_s *joint_matrices, void ***dwa_output,
                   nuvec_s *locator_positions, numtx_s *locator_matrices, u32 layer_mask);
extern AddPartParams Default_ADDPART;
extern i32 g_unk00933cec;
i32 Cheats_CheckFlags(u32 flags);
extern char ZeroRTL[];

// from lb1 gameapi/unk_005f7790.cpp
void FUN_004394e0(KpObj *obj, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp,
                  u8 arg28) {
    u32 layers;
    nuvec_s momentum;
    KpPartParams params;
    KpMtx matrix;
    KpMtx joints[256];
    i16 render_indices[32];
    i32 count;
    i32 k;
    KpGameChar *gc = obj->cd->gc;
    if (!(gc->flagsf8 & 0x100000) && !(gc->flagsf8 & 0x40)) {
        u32 mask = gc->layer_mask_dead;
        layers = FUN_004227a0(mask, (GameObject_s *)obj);
    } else {
        layers = obj->layers1584;
    }
    if (animation != -1) {
        layers = 1u << animation;
    } else if (excluded != -1) {
        layers &= ~(1u << excluded);
    }
    (*(void **)&MakeLayerList) = obj->cd->gc->make_layer_list;
    EvalModelAnim((CHARACTER_MODEL_LAYERS *)obj->model, (ANIMPACKET_s *)obj->packet, (numtx_s *)&obj->world, (numtx_s *)joints, 0, 0, 0,
                  layers);
    count = ((i32(*)(KpModel *, i16 *, u32))obj->cd->gc->make_layer_list)(obj->model, render_indices, layers);
    for (k = 0; k < count; k++) {
        i16 layer = render_indices[k];
        if (layer == -1) {
            continue;
        }
        if (animation != -1 && layer != animation) {
            continue;
        }
        if (excluded != -1 && layer == excluded) {
            continue;
        }
        KpRenderPart *rp = &obj->model->hier->render_parts[layer];
        if (rp->specials == 0) {
            continue;
        }
        for (i32 joint = 0; joint < obj->model->hier->joint_count; joint++) {
            if (rp->specials[joint] == 0) {
                continue;
            }
            {
                PART_s *part;
                if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) && obj->cd->gc->f64 > 0.0f) {
                    NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint], (numtx_s *)&obj->world);
                    SetKillPartMom(&momentum);
                    NuVecScale(&momentum, &momentum, 4.0f);
                    momentum.y += 6.0;
                    params = (*(KpPartParams *)&Default_ADDPART);
                    momentum.x += obj->vx * 0.75;
                    momentum.y += obj->vy * 0.75;
                    momentum.z += obj->vz * 0.75;
                    params.matrix = &matrix;
                    params.velocity = &momentum;
                    params.f14 = 0.4f;
                    params.f18 = 0.4f;
                    params.gravity = -10.0f;
                } else {
                    SetKillPartMom(&momentum);
                    momentum.y += vertical_scale;
                    if (animation != -1) {
                        momentum.y += 1.0;
                    }
                    if (obj->cd->model_flags & 0x2000) {
                        momentum.x += obj->vx * 0.75;
                        momentum.y += obj->vy * 0.75;
                        momentum.z += obj->vz * 0.75;
                    } else if (use_reset_velocity != 0) {
                        momentum.x += obj->rvx * 0.75;
                        momentum.y += obj->rvy * 0.75;
                        momentum.z += obj->rvz * 0.75;
                    } else if (angle != 0) {
                        momentum.x += NuSinApprox(*angle) * amp;
                        momentum.z += NuCosApprox(*angle) * amp;
                    }
                    NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint], (numtx_s *)&obj->world);
                    params = (*(KpPartParams *)&Default_ADDPART);
                    params.matrix = &matrix;
                    params.velocity = &momentum;
                    params.f14 = 0.1f;
                    params.f18 = 0.1f;
                    params.gravity = -5.0f;
                }
                params.special = rp->specials[joint];
                params.flags = 0;
                if (Cheats_CheckFlags(1)) {
                    params.lighting = &ZeroRTL;
                } else {
                    params.lighting = obj->light_data;
                }
                if (mode != 0) {
                    params.flags |= 0x90;
                } else {
                    params.flags |= 0x480;
                }
                params.time_step = FRAMETIME;
                params.bd4 = arg28;
                params.stop = PartStop_Flickerer;
                params.draw = (i32(*)(PART_s *))PartDraw_Flickerer;
                params.impact = PartImpact_Brick;
                part = AddPart((AddPartParams *)&params);
                if (part != 0) {
                    part->f100 = qrand() * (1.0f / 65535.0f) * 2.0f + 7.0f;
                }
            }
        }
    }
}

struct KITPIECE_s {
    nuhspecial_s special; // 0x00
    numtx_s matrix;       // 0x0c
    u8 pad4c[0x68 - 0x4c];
};

struct MINIKITDEF_s {
    u32 pad0;
    KITPIECE_s *pieces; // 0x04
    u8 count;           // 0x08
};

struct KILLCHARACTER_s {
    u8 pad0[0x14];
    nuhspecial_s icon_special; // 0x14
    u8 pad20[0x64 - 0x20];
    f32 hover_height; // 0x64
    u8 pad68[0xf0 - 0x68];
    u32 flagsf0; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flagsf8; // 0xf8
    u8 padfc[0x19f - 0xfc];
    i8 hat_layer; // 0x19f
    u8 b1a0;      // 0x1a0
};

struct KILLCHARDATA_s {
    u32 pad0;
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 0x8];
    KILLCHARACTER_s *game_character; // 0x24
};

struct KILLOBJ_s {
    u8 pad0[0x54];
    KILLCHARDATA_s *character_data; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0xb8 - 0x8c];
    numtx_s world; // 0xb8
    u8 padf8[0x530 - 0xf8];
    u32 lighting_packet[1]; // 0x530
    u8 pad534[0x14d8 - 0x534];
    void *hat; // 0x14d8
    u8 pad14dc[0x150c - 0x14dc];
    i16 character_id; // 0x150c
};

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
extern MINIKITDEF_s **Char_MiniKit;
void *CharScene_FindHSpecial(WORLDINFO_s *world, i32 id);
void FUN_005f4130(KILLOBJ_s *obj, i32 animation, i32 mode, f32 vertical_scale);

// from lb1 gameapi/unk_005f7790.cpp
extern "C" void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                          f32 amp) {
    KILLOBJ_s *obj = (KILLOBJ_s *)go;
    KpPartParams params;
    numtx_s matrix;
    nuvec_s momentum;
    if ((obj->character_data->model_flags & 0x2000000) != 0 || (obj->character_data->game_character->flagsf0 & 0x8000) != 0) {
        return;
    }
    GameAudio_PlaySfx(0x60, &obj->collision_position, 0, 0);
    if ((obj->character_data->model_flags & 0x4000000) != 0) {
        MINIKITDEF_s *kit = Char_MiniKit[obj->character_id];
        if (kit != 0) {
            for (i32 k = 0; k < kit->count; k++) {
                PART_s *part;
                if (NuSpecialExistsFn(&kit->pieces[k].special)) {
                    matrix = kit->pieces[k].matrix;
                    NuMtxMul(&matrix, &matrix, &obj->world);
                    SetKillPartMom(&momentum);
                    NuVecScale(&momentum, &momentum, 3.0f);
                    momentum.y += 5.0;
                    params = (*(KpPartParams *)&Default_ADDPART);
                    momentum.x += obj->velocity.x * 0.75;
                    momentum.y += obj->velocity.y * 0.75;
                    momentum.z += obj->velocity.z * 0.75;
                    params.matrix = (KpMtx *)&matrix;
                    params.velocity = &momentum;
                    params.f18 = params.f14 = 0.2f;
                    params.gravity = -10.0f;
                    params.special = &kit->pieces[k];
                    if (Cheats_CheckFlags(1)) {
                        params.lighting = &ZeroRTL;
                    } else {
                        params.lighting = obj->lighting_packet;
                    }
                    params.time_step = FRAMETIME;
                    params.flags = mode == 0 ? 0x480 : 0x90;
                    params.bd4 = 1;
                    params.stop = PartStop_Flickerer;
                    params.draw = (i32(*)(PART_s *))PartDraw_Flickerer;
                    params.impact = PartImpact_Brick;
                    part = AddPart((AddPartParams *)&params);
                    if (part != 0) {
                        part->f100 = qrand() * (1.0f / 65535.0f) * 2.0f + 7.0f;
                    }
                }
            }
        }
        return;
    }
    if (obj->hat != 0 || NuSpecialExistsFn(&obj->character_data->game_character->icon_special)) {
        excluded = obj->character_data->game_character->hat_layer;
    }
    FUN_004394e0((KpObj *)obj, animation, excluded, mode, vertical_scale, use_reset_velocity, angle, amp, 1);
    if ((obj->character_data->game_character->flagsf8 & 1) != 0 && VehicleArea != 0 && (obj->character_data->model_flags & 0x2000) != 0 &&
        obj->character_data->game_character->hover_height > 0.0f) {
        void *special = CharScene_FindHSpecial(WORLD, obj->character_id);
        if (special != 0) {
            PART_s *part;
            matrix = obj->world;
            SetKillPartMom(&momentum);
            NuVecScale(&momentum, &momentum, 4.0f);
            momentum.y += 6.0;
            params = (*(KpPartParams *)&Default_ADDPART);
            momentum.x += obj->velocity.x * 0.75;
            momentum.y += obj->velocity.y * 0.75;
            momentum.z += obj->velocity.z * 0.75;
            params.matrix = (KpMtx *)&matrix;
            params.velocity = &momentum;
            params.f14 = 0.8f;
            params.f18 = 0.4f;
            params.gravity = -10.0f;
            params.special = special;
            if (Cheats_CheckFlags(1)) {
                params.lighting = &ZeroRTL;
            } else {
                params.lighting = obj->lighting_packet;
            }
            params.time_step = FRAMETIME;
            params.flags = mode == 0 ? 0x480 : 0x90;
            params.bd4 = 1;
            params.stop = PartStop_Flickerer;
            params.draw = (i32(*)(PART_s *))PartDraw_Flickerer;
            params.impact = PartImpact_Brick;
            part = AddPart((AddPartParams *)&params);
            if (part != 0) {
                part->f100 = qrand() * (1.0f / 65535.0f) * 2.0f + 3.0f;
            }
        }
    }
    if (obj->character_data->game_character->b1a0 == 0) {
        FUN_005f4130(obj, animation, mode, vertical_scale);
    }
}

extern i16 g_unk009087b0;
extern "C" void KillParts(GameObject_s *obj, i32 a, i32 b, i32 c, f32 d, i32 e, u16 *f, f32 g);

void FUN_0043a0b0(GameObject_s *object, i32 reason, f32 delay) {
    i32 type;
    if (*(i16 *)((u8 *)object + 0x150c) == g_unk009087b0 && *(i8 *)((u8 *)object + 0x1523) <= 1) {
        type = 4;
    } else {
        type = -1;
    }
    KillParts(object, -1, type, reason, delay, 0, 0, 0.0f);
}

void Unk00491050(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

// from lb1 gameapi/losehat_unk.cpp
void LoseHat(GameObject_s *object) {
    i32 locator;
    if (object->hat == 0) {
        return;
    }
    if (((locator = object->p54->p24->hat_locator) != -1 && object->p50->locator_present[locator] != 0) ||
        ((locator = object->p54->p24->hat_locator2) != -1 && object->p50->locator_present[locator] != 0)) {
        Unk00491050(&object->locator_mtx[locator], 0, object, 1);
    }
    object->hat = 0;
}

struct Unk43a190Obj {
    u8 pad0[0x54];
    Unk440fd0CharacterData *character_data; // 0x54
    u8 pad58[0x24c - 0x58];
    i8 player_index; // 0x24c
    u8 pad24d[0x9c5 - 0x24d];
    i8 context; // 0x9c5
    u8 pad9c6[0x1370 - 0x9c6];
    u32 flags1370; // 0x1370
    u8 pad1374[0x137c - 0x1374];
    u32 flags137c; // 0x137c
};

struct Unk43a190Character {
    u8 pad0[0xd4];
    f32 deflect_chance; // 0xd4
};

extern i32 g_unk00933cf0;

// from lb1 batman/players_unk.cpp
i32 FUN_0043a190(u32 flags, GameObject_s *object, GameObject_s *target) {
    Unk43a190Obj *o = (Unk43a190Obj *)object;
    Unk43a190Obj *t = (Unk43a190Obj *)target;
    if (t != NULL && (flags & 0x40) && o->player_index == -1 && !(o->flags1370 & 0x20000000) && o->context != 0x30 &&
        !(o->flags137c & 0x1000) && (g_unk00933cf0 == -1 || o->context != g_unk00933cf0)) {
        f32 roll = qrand() * (1.0f / 65536.0f) * 100.0f;
        if (!(roll > ((Unk43a190Character *)t->character_data->game_character)->deflect_chance)) {
            return 1;
        }
    }
    return 0;
}

extern "C" void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *position);
i32 GameAudio_GetPlrSfxBits(void *object);
extern "C" void TakeHitRumble(GameObject_s *object, f32 strength);
extern i32 MiniCutCam;
i32 Player_HasInvincibility(GameObject_s *object);
extern f32 g_unk00916754;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

// from lb1 legogame/players_unk.cpp
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage, BOLT_s *bolt) {
    i32 health;
    f32 first_rumble;
    f32 second_rumble;
    char *a = (char *)attacker;
    char *t = (char *)target;
    if (a != 0 && !(a[0x1fc] & 1)) {
        a = 0;
    }
    if (*(f32 *)(t + 0x1198) == 1.0f && *(f32 *)(t + 0x119c) > 0.0f) {
        if (a != 0 && !(a[0x1fc] & 0x80) && *(i8 *)(a + 0x9c5) != 0x39) {
            damage = 0;
        }
    }
    if (a != 0 && (a[0x1fc] & 0x80)) {
        AlertSurroundingCreatures((GameObject_s *)a, (nuvec_s *)(a + 0x80));
    }
    GameAudio_PlaySfx(0x4c, (nuvec_s *)(t + 0x80), GameAudio_GetPlrSfxBits(a), 0);
    if (t[0x1fc] & 0x80) {
        TakeHitRumble((GameObject_s *)t, 0.6f);
    }
    if (MiniCutCam != 0 && (t[0x1fc] & 0x80)) {
        damage = 0;
    }
    if (*(u8 *)(t + 0x129d) > 0 && damage > 0) {
        if ((t[0x1fc] & 0x80) && Player_HasInvincibility((GameObject_s *)t)) {
            damage = 0;
        }
        health = *(u8 *)(t + 0x129d) - damage;
        if (health <= 0) {
            PlaySfx("DDekaFlicker", (nuvec_s *)(t + 0x80));
            *(f32 *)(t + 0x119c) = 0.5f;
            *(u8 *)(t + 0x129d) = 0;
            *(f32 *)(t + 0x1198) = 0.0f;
            first_rumble = 0.8f;
            second_rumble = 0.3f;
        } else {
            PlaySfx("DDekaHit", (nuvec_s *)(t + 0x80));
            first_rumble = 0.5f;
            *(u8 *)(t + 0x129d) = (u8)health;
            second_rumble = 0.0f;
            *(f32 *)(t + 0x119c) = g_unk00916754;
        }
        if (a != 0) {
            if (first_rumble > 0.0f) {
                NewRumble(**(nupad_s ***)(a + 0x1114), first_rumble, 0);
            }
            if (second_rumble > 0.0f) {
                NewRumble(**(nupad_s ***)(a + 0x1114), second_rumble, 0);
            }
        }
        return;
    }
    if (a != 0) {
        NewBuzz(**(nupad_s ***)(a + 0x1114), 0.1f, 0);
    }
}

struct ADDGAMEMSG_s {
    char *text;                         // 0x00
    nuvec_s *position;                  // 0x04
    nuvec_s *target_position;           // 0x08
    f32 scale;                          // 0x0c
    f32 target_scale;                   // 0x10
    u8 red;                             // 0x14
    u8 green;                           // 0x15
    u8 blue;                            // 0x16
    u8 alpha;                           // 0x17
    u32 flags;                          // 0x18
    f32 duration;                       // 0x1c
    f32 delay;                          // 0x20
    u16 field_0x24;                     // 0x24
    i16 icon;                           // 0x26
    nuhspecial_s *special;              // 0x28
    u32 score;                          // 0x2c
    f32 c4;                             // 0x30
    f32 c8;                             // 0x34
    void (*delay_fn)(GAMEMESSAGE_s *);  // 0x38
    void (*tick_fn)(GAMEMESSAGE_s *);   // 0x3c
    void (*update_fn)(GAMEMESSAGE_s *); // 0x40
    void *draw_fn;                      // 0x44
    void (*end_fn)(GAMEMESSAGE_s *);    // 0x48
    i8 player;                          // 0x4c
    u8 allow_temp;                      // 0x4d
    u8 b4e;                             // 0x4e
    u8 b4f;                             // 0x4f
};
typedef struct ADDGAMEMSG_s ADDGAMEMSG;
extern "C" GameObject_s *Player[8];
extern i8 g_unklb1x009cd749;
extern i8 g_unklb1x009cd74a;
extern f32 g_unk00aadfa0;
extern f32 g_unklb1x00ab270c;
extern f32 g_unk00ace848[2];
extern "C" void SetPlayer(void);
extern f32 g_unk0090d4e4;
extern GameObject_s *g_unklb1x009ce40c;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00909c28;
extern "C" i8 (*adtab)[4];

struct ADAPTIVEDIFFICULTY {
    i32 level;        // 0x00
    f32 accumulator;  // 0x04
    f32 time_elapsed; // 0x08
};

extern ADAPTIVEDIFFICULTY adaptivedifficulty;
extern f32 g_unk00938490;
f32 SeekLinearF(f32 current, f32 target, f32 rate);
extern f32 g_unk00938494;
extern i32 g_unklb1x00ac9208;
extern CHARCONTEXTINFO *CInfo;
struct TECHNO_s;
extern "C" TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);
struct FLOWBOX;
struct AIPATH_s;
struct AIPATHCNX_s;

struct AIPATHINFO_s {
    AIPATH_s *path;          // 0x00
    AIPATHCNX_s *connection; // 0x04
    u8 direction;            // 0x08
    u8 path_index;           // 0x09
    u16 game_flags;          // 0x0a
    u16 next_check;          // 0x0c

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        u8 flags;
    }; // 0x0e

    f32 distance;                     // 0x10
    f32 width;                        // 0x14
    AIPATHCNX_s *weighted_connection; // 0x18
};
typedef struct AIPATHINFO_s AIPATHINFO;

struct AILOCATOR_s {
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[0x44 - 0x40];
};

struct AITRIGGERSET_s {
    FLOWBOX *flowbox;       // 0x00
    GIZMO_s *triggers[8];   // 0x04
    AILOCATOR_s targets[8]; // 0x24
    i8 trigger_indices[8];  // 0x244
    u8 trigger_count;       // 0x24c
    u8 pad24d[0x24e - 0x24d];
    u16 occupied; // 0x24e
    u16 flags;    // 0x250
};
struct KillGroupMember;
extern "C" void GameAntinode_Update(void *sys);
void FUN_00445e60(void);
extern "C" void MovePlayer_NETWORK(GameObject_s *object);
void FUN_0041c200(GameObject_s *object);
extern "C" void MovePlayer(GameObject_s *object);
extern "C" i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *position);
extern f32 g_unk009bbe78;
extern f32 g_unk009bbe7c;
void PowerupTimerTick(GameObject_s *object);
void RegenerateHearts(GameObject_s *obj);

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};

extern "C" void UpdateRumble(RUMBLE_PACKET_RESOURCE *rumble);
void FUN_005b29e0(GameObject_s *object, i32 direction, i32 sound);
extern i32 FreePlay;
extern f32 g_unk009c4660;
extern "C" void AveragePlayerCurrentSpeedMul(void);
void TerrainPlayer(GameObject_s *object);
void FUN_004b8c70(GameObject_s *object);
void FUN_004dc920(GameObject_s *object);
void FUN_00420570(GameObject_s *object);

struct SOCKSEGMENT_s {
    NUVEC min;               // 0x00
    NUVEC max;               // 0x0c
    NUVEC planes[6];         // 0x18
    NUVEC midpoint;          // 0x60
    NUVEC next_midpoint;     // 0x6c
    f32 length;              // 0x78
    f32 distance_from_start; // 0x7c
};
typedef struct SOCKSEGMENT_s SOCKSEGMENT;
struct SockObject;

struct SOCK_s {
    struct nugspline_s *cam;     // 0x00
    struct nugspline_s *a;       // 0x04
    struct nugspline_s *b;       // 0x08
    struct nugspline_s *c;       // 0x0c
    struct nugspline_s *d;       // 0x10
    struct nugspline_s *mid;     // 0x14
    struct nugspline_s *left;    // 0x18
    struct nugspline_s *right;   // 0x1c
    struct nugspline_s *look;    // 0x20
    struct nugspline_s *lateral; // 0x24
    struct nugspline_s *trackin; // 0x28
    struct nugspline_s *limit;   // 0x2c
    u16 length;                  // 0x30
    u8 valid;                    // 0x32

    union {
        u8 looped;
        u8 looping; // 0x33
    }; // 0x33

    SOCKSEGMENT *segments;  // 0x34
    SOCKROT *cam_rotations; // 0x38
    SOCKROT *mid_rotations; // 0x3c
    NUVEC min;              // 0x40
    NUVEC max;              // 0x4c
    NUVEC center;           // 0x58
    f32 extent;             // 0x64
    u16 flags;              // 0x68
    u16 player_flags;       // 0x6a
    u8 pad6c;               // 0x6c
    u8 look_ahead_segments; // 0x6d
    u16 input_yaw;          // 0x6e
    u8 pad70[0x74 - 0x70];
    f32 mid_force_inner_radius;     // 0x74
    f32 mid_force_outer_radius;     // 0x78
    f32 look_scale;                 // 0x7c
    f32 look_width;                 // 0x80
    f32 look_height;                // 0x84
    f32 look_ratio_xz;              // 0x88
    f32 look_ratio_y;               // 0x8c
    f32 camera_position_seek;       // 0x90
    f32 camera_angle_seek;          // 0x94
    f32 loop_length;                // 0x98
    f32 camera_local_x_ratio;       // 0x9c
    f32 camera_vertical_ratio;      // 0xa0
    f32 camera_lateral_ratio;       // 0xa4
    NUVEC camera_arena_offset;      // 0xa8
    f32 camera_rail_offset;         // 0xb4
    NUVEC camera_arena_blend;       // 0xb8
    f32 camera_distance_to_target;  // 0xc4
    f32 camera_pullback_ratio;      // 0xc8
    f32 single_player_pullback;     // 0xcc
    f32 two_player_pullback;        // 0xd0
    f32 camera_height_above_ground; // 0xd4
    f32 camera_shake;               // 0xd8
    u32 overlap_exclusion_mask[1];  // 0xdc
    char name[0x10];                // 0xe0
    f32 overlap_blend_ratio;        // 0xf0
    struct SockObject *objects;     // 0xf4
    u16 object_count;               // 0xf8

    struct {
        u8 value;
        i8 edge;
    }; // 0xfa

    struct {
        u8 value;
        i8 edge;
    } blend_entries[4]; // 0xfc

    i32 blend_count;              // 0x104
    f32 f108;                     // 0x108
    f32 f10c;                     // 0x10c
    f32 f110;                     // 0x110
    f32 f114;                     // 0x114
    f32 f118;                     // 0x118
    f32 f11c;                     // 0x11c
    f32 camera_tilt_angle_change; // 0x120
    f32 camera_tilt_angle_rate;   // 0x124
    f32 f128;                     // 0x128
    i32 f12c;                     // 0x12c
    f32 f130;                     // 0x130
    i32 f134;                     // 0x134
    i32 f138;                     // 0x138
    u8 pad13c[0x184 - 0x13c];
};
typedef struct SOCK_s SOCK;

struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
};
typedef struct SOCKSYS_s SOCKSYS;
void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);
void ComplexSockAngles(SOCKROT *angles);
void UpdateLastSafePosition(GameObject_s *object);
extern "C" i32 KillGameObject(GameObject_s *object, i32 reason, i32 unused);
extern "C" void ScaleGameObject(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
u32 Techno_GetFlag25(GameObject_s *t);
struct GIZMOPICKUP_s;
extern "C" GIZMOPICKUP_s *GizmoPickups_Collide(WORLDINFO_s *world, GameObject_s *object, i32 unused);
void FUN_00435570(GameObject_s *object);
void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix);
void FUN_00437e30(GameObject_s *object);
extern "C" f32 CurrentSpeed;
extern f32 g_unk009180f4;
extern nuvec_s plr_lastpos;
void FUN_0041bc10(GameObject_s *object);
void Doors_Check(WORLDINFO_s *world, GameObject_s *object);

struct FADEINFO_s {
    i32 mask;  // 0x00
    f32 fade;  // 0x04
    f32 rate;  // 0x08
    i32 busy;  // 0x0c
    u32 flags; // 0x10
};
class FadeBase;

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
i32 FUN_004df5e0(GameObject_s *object);
extern "C" i32 DoubleScore;
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void ResetCoinPacket(COINPACKET_s *packet);
void FUN_00434d40(GameObject_s *object);

struct main_frame_counters_s {
    i8 warmup_frame;    // 0x00
    i8 every_frame;     // 0x01
    i8 alternate_frame; // 0x02
    i8 third_frame;     // 0x03
    i8 fourth_frame;    // 0x04
};
typedef struct main_frame_counters_s MAINFRAMECOUNTERS;
extern MAINFRAMECOUNTERS MainFrameCounters;
struct LgoObj;
void LightGameObject(LgoObj *object, void *lights);
struct RTL_SET;
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern char *g_unk0090995c[5];
extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);
void CollideGameObjects(WORLDINFO_s *world);
extern i32 g_unk009c3090;
extern LEVELDATA_s *g_unk009c3b3c;
extern LEVELDATA_s *g_unk009c3874;
extern GameObject_s *g_unk009c3084;
extern GameObject_s *g_unk009c3088;
i32 TagCode(GameObject_s *to, GameObject_s *from, i32 a, i32 b, i32 c);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
extern f32 g_unk009c308c;
struct Unk62c8b0Rgb;
extern Unk62c8b0Rgb g_unk00933dd0[];
extern MISSIONSYS *MissionSys;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
extern "C" void CheckMissionEnd(MISSIONSYS_s *self);

struct GameObjectFlags1370 {
    u32 : 16;
    u32 follows_sock : 1; // bit 16
};

// from lb1 batman/players_unk.cpp
void UpdateGameObjects(WORLDINFO_s *world) {
    nuvec_s position;
    nuvec_s delta;
    ADDGAMEMSG message;
    char text[128];
    GameObject_s *object;
    f32 frame_time;
    i32 i;
    i32 found = 0;

    for (i = 0; i < 8; i++) {
        if (Player[i] != 0 && (((struct CHARACTERDATA *)Player[i]->p54)->game_character->flags13c & 0x1000000)) {
            found = 1;
            break;
        }
    }
    if (found) {
        if (g_unk00aadfa0 < 1.0f) {
            g_unk00aadfa0 += FRAMETIME;
            if (g_unk00aadfa0 > 1.0f) {
                g_unk00aadfa0 = 1.0f;
            }
        }
    } else if (g_unk00aadfa0 > 0.0f) {
        g_unk00aadfa0 -= FRAMETIME;
        if (g_unk00aadfa0 < 0.0f) {
            g_unk00aadfa0 = 0.0f;
        }
    }
    g_unk00ace848[0] = g_unk00ace848[1] = 0.0f;

    SetPlayer();
    g_unk0090d4e4 = 1.0f;
    if (Cheat_IsOn(&g_unk00909c28)) {
        i32 setting = adtab[adaptivedifficulty.level][3];
        if (setting == 1) {
            g_unk0090d4e4 *= 0.5;
        } else if (setting == -1) {
            g_unk0090d4e4 *= 2.0;
        }
    }
    g_unk00938490 = SeekLinearF(g_unk00938490, (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.75), (f32)(FRAMETIME * 2.0));
    if (g_unk00938490 == g_unk00938494) {
        g_unk00938494 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.75);
    }

    object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if (!object->b1fc_0 || !object->is_character) {
            continue;
        }
        if (object->flags1414 & 0x10) {
            object->ai_elapsed_time = 0.0f;
        }
        object->ai_elapsed_time += FRAMETIME;
        u32 interval = 1;
        if (g_unk0090d3c8 != 0 && object->creature) {
            if ((object->flags140c & 0x20000000) || (object->flags1414 & 0x40) || (CInfo[object->b9db].flags & 0x200) ||
                object->supporting_platform_id != -1) {
                interval = 1;
            } else if (object->p1158 != 0 && object->b9db == 0x3b) {
                interval = 1;
            } else if (Technos_FindControllingTechno(object) != 0) {
                interval = 1;
            } else if (object->active_trigger_set != 0 && (object->active_trigger_set->flags & 2)) {
                interval = 1;
            } else if (object->group != 0 && (object->group->flags & 8)) {
                interval = 1;
            } else if (world->p2ad8[object->room] == 0 || object->b254 == 0) {
                interval = 10;
            } else if (object->b24d == 0) {
                interval = 1;
            } else {
                f32 distance = NuVecDistSqr(&object->v80, &GameCam->position, &delta);
                for (i32 tier = 0; tier < 4; ++tier) {
                    if (((struct CHARACTERDATA *)object->p54)->game_character->ai_update_interval[tier] == 0) {
                        break;
                    }
                    if (((struct CHARACTERDATA *)object->p54)->game_character->ai_update_distance[tier] *
                            ((struct CHARACTERDATA *)object->p54)->game_character->ai_update_distance[tier] <
                        distance) {
                        interval = ((struct CHARACTERDATA *)object->p54)->game_character->ai_update_interval[tier];
                        break;
                    }
                }
            }
        }
        if (interval == 1) {
            object->flags1414 |= 0x20;
        } else {
            object->flags1414 &= ~0x20;
        }
        if ((object->b259 + (*(u32 *)&GameTimer.update_count)) % interval == 0) {
            object->flags1414 |= 0x10;
            if (object->creature && !object->network_controlled) {
                object->position = object->saved_position;
            }
        } else {
            object->flags1414 &= ~0x10;
        }
    }

    GameAntinode_Update(world->game_antinode_sys);
    FUN_00445e60();

    object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if (!object->b1fc_0 || !object->is_character || !object->creature) {
            continue;
        }
        object->jumping = object->b9db == 0;
        object->flicker_time -= FRAMETIME;
        if (object->flicker_time < -1.0f) {
            SetFlicker(object, 0.0f);
        }
        if (object->f11d0 > 0.0f) {
            object->f11d0 -= FRAMETIME;
        }
        if (object->f11bc > 0.0f) {
            object->f11bc -= FRAMETIME;
        }
        object->seek_scale133c = 1.0f;
        if (object->network_controlled) {
            MovePlayer_NETWORK(object);
        } else if (object->flags1414 & 0x10) {
            frame_time = FRAMETIME;
            FRAMETIME = object->ai_elapsed_time;
            object->flags130c &= ~0x20;
            if (object->f1534 > 0.0f) {
                object->f1534 -= FRAMETIME;
            }
            object->f1278 = 0.0f;
            if (object->move_callback != 0) {
                ((void (*)(GameObject_s *))object->move_callback)(object);
            } else if (object->movement_spline != 0) {
                FUN_0041c200(object);
            } else {
                MovePlayer(object);
            }
            if ((object->flags140c & 0x1000000) && !object->b1fc_2) {
                object->room = -1;
                if ((object->flags140c & 0x2000000) && world->scn140 != 0) {
                    object->room = NuPortalWhichRoom(world->scn140, &object->v80);
                }
            }
            FRAMETIME = frame_time;
        }
        if (((struct CHARACTERDATA *)object->p54)->game_character->hover_fall_mode == 10) {
            if (object->b254 != 0) {
                if (!(object->flags1414 & 0x200) && g_unk009bbe78 <= 0.0f) {
                    PlaySfx("veh_tie_by", &object->v80);
                    g_unk009bbe78 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.5);
                }
            } else if ((object->flags1414 & 0x200) && g_unk009bbe7c <= 0.0f) {
                PlaySfx("veh_tie_by", &object->v80);
                g_unk009bbe7c = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.5);
            }
        }
    }

    for (i = 0; i < 8; i++) {
        object = Player[i];
        if (object == 0 || !object->b1fc_0 || !object->is_character) {
            continue;
        }
        object->update_skipped = VehicleArea != 0 && (object->b24c == 0 || object->b24c == 1) && !object->player_active;
        if (object->f120c > 0.0f) {
            object->f120c -= FRAMETIME;
        }
        if (object->f9e8 > 0.0f) {
            object->f9e8 -= FRAMETIME;
        }
        if (object->f1534 > 0.0f) {
            object->f1534 -= FRAMETIME;
        }
        PowerupTimerTick(object);
        if (object->player_active && (Cheats_CheckFlags(0x1000) || object->f1278 > 0.0f)) {
            RegenerateHearts(object);
        }
        object->flags1414 &= ~0x10000000;
        if (object->seek_scale133c < 1.0f) {
            object->seek_scale133c = SeekLinearF(object->seek_scale133c, 1.0f, FRAMETIME);
        }
        f32 decay = 1.0f;
        if (object->flicker_time > 0.0f && object->player_active && Cheat_IsOn(&g_unk00909c28)) {
            i32 setting = adtab[adaptivedifficulty.level][2];
            if (setting == 1) {
                decay = 2.0f;
            } else if (setting == -1) {
                decay = 0.5f;
            }
        }
        object->flicker_time -= FRAMETIME * decay;
        if (object->flicker_time < -1.0f) {
            SetFlicker(object, 0.0f);
        }
        if (object->f11d0 > 0.0f) {
            object->f11d0 -= FRAMETIME;
        }
        if (object->f11bc > 0.0f) {
            object->f11bc -= FRAMETIME;
        }
        object->jumping = object->b9db == 0;
        if (object->network_controlled) {
            MovePlayer_NETWORK(object);
        } else {
            if (object->player_active) {
                if (((struct GAMEPAD_s *)object->p112c)->bound_pad != 0) {
                    UpdateRumble(&((struct GAMEPAD_s *)object->p112c)->rumble);
                    FUN_005b29e0(object, 0, 1);
                }
            } else if (FreePlay != 0) {
                FUN_005b29e0(object, 0, 0);
            }
            if (object->move_callback != 0) {
                ((void (*)(GameObject_s *))object->move_callback)(object);
            } else if (object->movement_spline != 0) {
                FUN_0041c200(object);
            } else {
                MovePlayer(object);
            }
        }
        if ((object->flags140c & 0x1000000) && !object->b1fc_2) {
            object->room = -1;
            if ((object->flags140c & 0x2000000) && world->scn140 != 0) {
                object->room = NuPortalWhichRoom(world->scn140, &object->v80);
            }
        }
    }
    g_unk009c4660 = -1000.0f;
    AveragePlayerCurrentSpeedMul();

    object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if (object->b1fc_0 && object->is_character && object->creature) {
            if (!(object->flags1418 & 0x4000)) {
                if (object->flags1414 & 0x10) {
                    frame_time = FRAMETIME;
                    FRAMETIME = object->ai_elapsed_time;
                    TerrainPlayer(object);
                    object->saved_position = object->position;
                    object->f156c = NuFdiv(object->position.y - object->v8c.y, object->ai_elapsed_time);
                    FRAMETIME = frame_time;
                } else {
                    FUN_004b8c70(object);
                    FUN_004dc920(object);
                    if (!object->network_controlled) {
                        object->position.x += object->velocity.x * FRAMETIME;
                        object->position.y += object->f156c * FRAMETIME;
                        object->position.z += object->velocity.z * FRAMETIME;
                    } else {
                        GameObjectOrigin(object);
                    }
                }
            }
            FUN_00420570(object);
            object->context_target_position = 0;
            if (world->sock_sys != 0 && ((GameObjectFlags1370 *)&object->flags140c)->follows_sock) {
                ComplexSockPosition(world->sock_sys, &object->position, (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index,
                                    (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment,
                                    &(*(struct SOCKPOSITION_s *)&object->sock_pos870));
                ComplexSockAngles(&(*(struct SOCKROT_s *)&object->sock_angles));
            } else {
                (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment = -1;
                (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index = -1;
            }
            UpdateLastSafePosition(object);
            object->f152c = object->b257 == 1 ? 1.0f - object->f153c / object->death_delay : 1.0f;
            if (object->scale_override != 1000000000.0f) {
                object->f152c = object->scale_override;
            }
            object->scale = ((struct CHARACTERDATA *)object->p54)->model_scale * object->f152c;
            ScaleGameObject(object);
            GameObjectDimensions(object);
            FUN_00435570(object);
            if (object->b15c1 < 0xff) {
                object->b15c1++;
            }
            NuCameraTransformScreenClip(&object->camera_screen_position, &object->v80, 1, 0);
            FUN_00437e30(object);
        }
        object->flags140c &= ~7;
        if (object->f13e4 > 0.0f) {
            object->f13e4 -= FRAMETIME;
        }
    }

    CurrentSpeed = 0.0f;
    for (i = 0; i < 8; i++) {
        object = Player[i];
        if (object == 0 || !object->b1fc_0 || !object->is_character) {
            continue;
        }
        if (VehicleArea != 0 || (((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000)) {
            object->reset_velocity = object->velocity;
            object->f1250_1250 =
                NuFsqrt(object->reset_velocity.x * object->reset_velocity.x + object->reset_velocity.y * object->reset_velocity.y +
                        object->reset_velocity.z * object->reset_velocity.z);
        }
        if (!(object->flags1418 & 0x4000)) {
            TerrainPlayer(object);
            object->saved_position = object->position;
            object->f156c = NuFdiv(object->position.y - object->v8c.y, object->ai_elapsed_time);
        }
        FUN_00420570(object);
        object->context_target_position = 0;
        if (VehicleArea != 0 || (((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000)) {
            object->f1254_1254 = NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.y * object->velocity.y +
                                         object->velocity.z * object->velocity.z);
        }
        if (object->previous_sock != 0) {
            *object->previous_sock = (*(struct SOCKPOSITION_s *)&object->sock_pos870);
        }
        if (world->sock_sys != 0 && (object->player_active || VehicleArea != 0 || world->current_level == g_unk009c3874)) {
            ComplexSockPosition(world->sock_sys, &object->position, (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index,
                                (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment,
                                &(*(struct SOCKPOSITION_s *)&object->sock_pos870));
            ComplexSockAngles(&(*(struct SOCKROT_s *)&object->sock_angles));
        } else {
            (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment = -1;
            (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index = -1;
            if (object->previous_sock != 0) {
                object->previous_sock->segment = -1;
                object->previous_sock->sock_index = -1;
            }
        }
        if (object == Player[0]) {
            if ((*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index != -1) {
                CurrentSpeed =
                    *(f32 *)((u8 *)world->sock_sys->socks + (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index * 0x184 + 0x70);
            }
            g_unk009180f4 = CurrentSpeed;
            if (g_unk009c4660 != -1000.0f) {
                CurrentSpeed = g_unk009c4660;
            }
        }
        UpdateLastSafePosition(object);
        if ((*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index != -1) {
            plr_lastpos = object->v8c;
            if (object->previous_sock != 0 && object->previous_sock->sock_index == -1) {
                *object->previous_sock = (*(struct SOCKPOSITION_s *)&object->sock_pos870);
            }
        } else {
            plr_lastpos = object->position;
        }
        FUN_0041bc10(object);
        Doors_Check(world, object);
        object->f152c = object->b257 == 1 ? 1.0f - object->f153c / object->death_delay : 1.0f;
        if (object->scale_override != 1000000000.0f) {
            object->f152c = object->scale_override;
        }
        object->scale = ((struct CHARACTERDATA *)object->p54)->model_scale * object->f152c;
        ScaleGameObject(object);
        GameObjectDimensions(object);
        if (object->player_active && FadeSys.fade == 0.0f && FUN_004df5e0(object)) {
            DoubleScore |= 1 << object->b24c;
        }
        UpdateCoinPacket(((struct COINPACKET_s *)object->score_multiplier), object->player_active, object->b24c);
        if (object->player_active && object->b257 == 0 &&
            (object->b9db != 0x2b && !(object->b9db == 0xf && object->b9d9 == 1) && !(object->b9db == 0x68 && object->b9d9 == 1))) {
            GizmoPickups_Collide(world, object, 1);
        } else {
            ResetCoinPacket(((struct COINPACKET_s *)object->score_multiplier));
        }
        FUN_00435570(object);
        FUN_00434d40(object);
        if (object->b15c1 < 0xff) {
            object->b15c1++;
        }
        NuCameraTransformScreenClip(&object->camera_screen_position, &object->v80, 1, 0);
        FUN_00437e30(object);
    }

    i32 start;
    if (MainFrameCounters.third_frame == -1) {
        start = 0;
    } else {
        start = MainFrameCounters.third_frame * HIGHGAMEOBJECT / 3;
    }
    object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if (world->p2ad8[object->room] == 0 || !object->b1fc_0 || !object->is_character) {
            continue;
        }
        f32 target = (object->flags1310 & 1) ? 1.0f : 0.0f;
        object->f1224 = SeekLinearF(object->f1224, target, FRAMETIME + FRAMETIME);
        if (object->b254 == 0) {
            continue;
        }
        if (i >= start && i < HIGHGAMEOBJECT) {
            LightGameObject((LgoObj *)object, world->rtl_set);
        }
        if (object->f1224 > 0.0f) {
            i32 locator = ((struct CHARACTERDATA *)object->p54)->game_character->ride_locator;
            if (locator != -1 && ((struct CHARACTERMODEL_s *)object->p50)->points_of_interest[locator] != 0) {
                position = *(nuvec_s *)&(*(numtx_s(*)[20]) & object->locator_mtx)[locator].m30;
            } else {
                position = object->upper_position;
            }
            f32 arrow_offset = (f32)(object->height * 0.5);
            if (arrow_offset < (f64)0.21f) {
                arrow_offset = 0.21f;
            }
            position.y += arrow_offset;
            u8 id = object->b259 & 7;
            u16 phase_base = (u16)(id << 13);
            arrow_offset = (f32)(object->radius * 0.05f);
            position.x =
                NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + phase_base) * arrow_offset + position.x;
            position.y = NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) / (f64)1.174f * 65536.0) + phase_base) *
                             (arrow_offset * 0.75) +
                         position.y;
            position.z =
                NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / (f64)1.259f * 65536.0) + phase_base) * arrow_offset +
                position.z;
            NuStrCpy(text, g_unk0090995c[1]);
            message = AddGameMsg_Default;
            message.scale = g_unk0090d3d0;
            message.text = text;
            message.position = &position;
            message.alpha =
                (u8)(i32)((NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 24.0 + 104.0) *
                          object->f1224);
            message.flags = 0x1083;
            message.b4f = 4;
            AddGameMsg(&message);
        }
    }
    CollideGameObjects(world);

    if (g_unk009c3090 != 0) {
        i32 result = 0;
        GameObject_s *to = g_unk009c3084;
        GameObject_s *from;
        if (to != 0 && (from = g_unk009c3088) != 0 && to != from && to->b1fc_0 && to->is_character && to->b257 == 0 &&
            !((*(u8 *)((u8 *)to + 0x9d5)) & 2) && from->b1fc_0 && from->is_character && from->b257 == 0 &&
            !((*(u8 *)((u8 *)from + 0x9d5)) & 2)) {
            result = TagCode(to, from, 0, 0, 1);
            if (result == 1) {
                GameAudio_PlaySfx(0x2b, &g_unk009c3084->v80, 0, 0);
                GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
                RememberPlayerIDs(0, Player[0] != 0 ? Player[0]->type15b0 : -1, Player[1] != 0 ? Player[1]->type15b0 : -1);
                g_unk009c3084->f120c = 2.0f;
                g_unk009c3088->f120c = 2.0f;
            }
        }
        if (result != 2) {
            g_unk009c3084 = 0;
            g_unk009c308c = 0.0f;
            g_unk009c3088 = 0;
            g_unk009c3090 = 0;
        }
    } else if (g_unk009c308c > 0.0f) {
        g_unk009c308c -= FRAMETIME;
        if (g_unk009c308c < 0.0f || g_unk009c3084 == 0 || g_unk009c3088 == 0 || !(g_unk009c3084)->b1fc_0 ||
            !(g_unk009c3084)->is_character || g_unk009c3084->b257 != 0 || ((*(u8 *)((u8 *)g_unk009c3084 + 0x9d5)) & 2) ||
            !(g_unk009c3088)->b1fc_0 || !(g_unk009c3088)->is_character || g_unk009c3088->b257 != 0 ||
            ((*(u8 *)((u8 *)g_unk009c3088 + 0x9d5)) & 2)) {
            g_unk009c308c = 0.0f;
            g_unk009c3084 = 0;
            g_unk009c3088 = 0;
            g_unk009c3090 = 0;
        }
    }

    i32 show[2];
    show[0] = show[1] = 0;
    if ((VehicleArea != 0 || (WORLD->area != 0 && ((WORLD->area->flags & 4) | 0x100) == 4) ||
         (WORLD->current_level == g_unk009c3b3c && disable_narrow_socks == 0)) &&
        Player[0] != 0 && Player[0]->player_active && Player[1] != 0 && Player[1]->player_active) {
        show[0] = show[1] = 1;
    }
    for (i = 0; i < 2; ++i) {
        object = Player[i];
        if (object == 0 || show[i] == 0 || object->b257 != 0) {
            continue;
        }
        if (object->f120c > 0.0f && VehicleArea == 0) {
            continue;
        }
        if (show[i] == 2) {
            i32 locator = ((struct CHARACTERDATA *)object->p54)->game_character->ride_locator;
            if (locator != -1 && ((struct CHARACTERMODEL_s *)object->p50)->points_of_interest[locator] != 0) {
                position = *(nuvec_s *)&(*(numtx_s(*)[20]) & object->locator_mtx)[locator].m30;
            } else {
                position = object->upper_position;
            }
            position.y = (f32)(object->height * 0.5 + position.y);
        } else {
            position.x = object->v80.x;
            position.y = (f32)(object->height * 1.5 + object->v80.y);
            position.z = object->v80.z;
        }
        message = AddGameMsg_Default;
        message.scale = 0.666f;
        message.text = g_unk0090995c[1];
        message.position = &position;
        message.red = ((u8(*)[3])g_unk00933dd0)[i][0];
        message.green = ((u8(*)[3])g_unk00933dd0)[i][1];
        message.blue = ((u8(*)[3])g_unk00933dd0)[i][2];
        u16 phase = (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0);
        message.alpha = (u8)(i32)(NuSinApprox(phase) * 48.0 + 80.0);
        message.flags = 0x83;
        message.b4f = 4;
        AddGameMsg(&message);
    }
    if (MissionSys != 0 && Mission_Active(MissionSys) != 0 && *(i32 *)((u8 *)MissionSys + 4) != 0) {
        CheckMissionEnd(MissionSys);
    }
}

extern i32 g_unk0090d3d4;
extern "C" i32 AreaGlobals;
extern i32 g_unk009c3d14;
extern "C" void NuSound3ClearLoopHold(nuvec_s *position, i32 hold);
struct GRAPPLE_s;
GRAPPLE_s *DynamicGrapple_Detach(void *object);
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *obj);
void Move_CANNON(GameObject_s *object);
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration, float speed);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);
extern "C" f32 AreaPickupScale;
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00909a24;
extern i16 g_unk00908850;
void FUN_00595b80(GameObject_s *object);
void DieRumble(GameObject_s *object);
i32 AddGameDebrisMomentum(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, nuvec_s *emitter_momentum, nuvec_s *particle_momentum);
struct SnakeObject_s;
extern "C" void BlowUpSnakeBody(SnakeObject_s *object);
void DestroySnakeBody(GameObject_s *object);
struct LEVELDATA_s;
extern LEVELDATA_s *g_unk009c3b3c;

struct GIZAIMESSAGE_s {
    u8 pad0[0x28];
    f32 value; // 0x28
};
struct GIZAIMESSAGESYS_s;
extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);
extern GIZAIMESSAGESYS_s *gizaimessagesys;
void FUN_005d96c0(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Lever_Release(GameObject_s *object);
void FUN_0062f620(GameObject_s *object);
void Player_ResetContexts(GameObject_s *object);
extern i32 disable_narrow_socks;
extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void Obj_GetSlotPos_004a5e10(GameObject_s *o, nuvec_s *out);
void SetToLastSafePos(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
void AIScriptProcess(AISYS_s *system_, GameObject_s *object, AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor, f32 elapsed);
extern f32 g_unk009b55d8;
extern void (*g_unk00ab08a0)(GameObject_s *object);
i32 FUN_0060c120(GameObject_s *object);
void ReleaseEat(GameObject_s *object);
void ReleaseBuildIt(GameObject_s *object, i32 mode);
void FUN_0062dfd0(GameObject_s *object);
void FUN_004c5b50(GameObject_s *obj_, i32 arg);
extern "C" PART_s *Part;
extern i32 MAXPARTS;
extern "C" bolt_s Bolt[32];

struct EXPLOSION {       // size 0x38
    u64 hit_mask;        // 0x00
    GameObject_s *owner; // 0x08
    u8 padc[0x1c - 0xc];
    f32 time;     // 0x1c
    f32 duration; // 0x20
    u8 pad24[0x38 - 0x24];
};

extern EXPLOSION Explosions[8];
extern u8 g_unk009a5689;
void FreeTorpedoPacket(TORPEDOPACKET_s **packet);

struct KillDebris { // size 0x14
    i32 effect;
    u8 pad4[0x14 - 0x4];
};

struct KillDebrisSys {
    u8 pad0[0x8];
    KillDebris *entries; // 0x08
};

struct KillTechno {
    u8 pad0[0x68];
    u16 flags; // 0x68
};

struct KillGroupMember {
    GameObject_s *obj; // 0x00
};

// A creature of the level's AI file, the part that says how it comes back.
struct KillCreature { // size 0xa8
    u8 pad0[0x85];
    i8 min_respawn_count; // 0x85
    i8 max_respawn_count; // 0x86
    u8 pad87[0x88 - 0x87];
    f32 min_respawn_time; // 0x88
    f32 max_respawn_time; // 0x8c
    u8 pad90[0xa8 - 0x90];
};

struct KillAISys {
    u8 pad0[0x224];
    KillCreature *creatures; // 0x224
};

// from lb1 batman/players_unk.cpp
extern "C" i32 KillGameObject(GameObject_s *object, i32 reason, i32 unused) {
    nuvec_s momentum;
    nuvec_s position;
    i32 debris[4];
    i32 requested_reason;
    i32 terminal_kill;
    GameObject_s *rider;
    AIGROUP_s *group;
    GameObject_s *candidate;
    PART_s *part;
    i32 i;
    terminal_kill = 0;
    if (g_unk0090d3d4) {
        requested_reason = reason;
        if (reason == 5) {
            reason = 4;
        }
        if (object->b1fc & 0x80) {
            ++AreaGlobals;
            ++g_unk009c3d14;
        }
        NuSound3ClearLoopHold(&object->upper_position, 0);
        NuSound3ClearLoopHold(&object->v80, 0);
        NuSound3ClearLoopHold(&object->lower_position, 0);
        DynamicGrapple_Detach(object);
        Shards_HandleLostObj(WORLD, object);
        for (i = 0; i < 4; ++i) {
            debris[i] = -1;
        }
        i32 part_debris = -1;
        if (reason != 4) {
            if (((struct CHARACTERDATA *)object->p54)->model_flags & 0x4000000) {
                debris[0] = 0x4b;
                debris[1] = 0x4c;
                debris[2] = 0x4d;
            } else if (((struct CHARACTERDATA *)object->p54)->move_fn == Move_CANNON) {
                debris[0] = 0x4d;
                debris[1] = 0x78;
            } else if (object->type15b0 == g_unk00908850) {
                GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
                NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
                AddExplosion(&object->v80, AreaPickupScale * (f64)0.6f, 0.5f, NULL, -1, 0x807);
                if (Cheat_IsOn(&g_unk00909a24)) {
                    debris[0] = 0x80;
                    debris[1] = 0x81;
                    PlaySfx("exp_thermalDet", &object->v80);
                } else {
                    debris[0] = 0x55;
                    debris[1] = 0x56;
                    debris[2] = 0x57;
                    part_debris = 3;
                    PlaySfx("exp_thermalDet", &object->v80);
                }
            }
            if (object->b9db != 0x2b) {
                FUN_00595b80(object);
            }
            if (object->b1fc & 0x80) {
                DieRumble(object);
            }
            if (((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000) {
                momentum.x = object->velocity.x * 0.5;
                momentum.y = object->velocity.y * 0.5;
                momentum.z = object->velocity.z * 0.5;
            } else {
                momentum = v000;
            }
            for (i = 0; i < 4; ++i) {
                if (debris[i] != -1) {
                    if (((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000) {
                        AddGameDebrisMomentum((APIDEBRISSYS_s *)WORLD->p138, debris[i], &object->v80, &momentum, &momentum);
                    } else {
                        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, debris[i], &object->v80);
                    }
                }
            }
            if (part_debris != -1) {
                AddPartDebris((partdebrissys_s *)WORLD->p13c, part_debris, &object->v80);
            }
            BlowUpSnakeBody((SnakeObject_s *)object);
        } else {
            DestroySnakeBody(object);
        }
        if (object->b9db == 0x2b) {
            object->b9db = -1;
        }
        if (reason == 4) {
            reason = 2;
            terminal_kill = 1;
        } else if (WORLD->current_level == g_unk009c3b3c && object->creature_set == 2) {
            GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, "SpeedersKilled", NULL);
            if (message != NULL) {
                message->value += 1.0f;
            }
        }
        if (!(((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000)) {
            object->velocity.x = 0.0f;
            object->velocity.z = 0.0f;
        } else {
            object->velocity.x = object->velocity.x * 0.5;
            object->velocity.y = object->velocity.y * 0.5;
            object->velocity.z = object->velocity.z * 0.5;
        }
        if (reason == 3) {
            reason = 2;
        }
        object->b257 = (u8)reason;
        object->current_hp = 0;
        if (object->b9db == 7 || object->weapon_scale_state == 1) {
            object->flags130c |= 0x40000;
        } else if (object->b9db == 6 || object->weapon_scale_state == 2) {
            object->flags130c &= ~0x40000;
        }
        LoseHat(object);
        FUN_005d96c0(object);
        rider = object->p1158;
        Player_ClearContext(object, 1);
        if (rider != NULL && terminal_kill != 0) {
            KillGameObject(rider, 4, 0);
        }
        Lever_Release(object);
        FUN_0062f620(object);
        Player_ResetContexts(object);
        if (object->b1fc & 0x80) {
            if (object->torpedo != NULL) {
                while (object->torpedo->count > 0) {
                    AddVariableShotDebrisEffect(((KillDebrisSys *)WORLD->p138)->entries[71].effect,
                                                &object->torpedo->pickup_positions[object->torpedo->count], 30, 0, 0);
                    --object->torpedo->count;
                }
            }
            if (object->b257 == 0 || (object->b1fc & 0x80) == 0 || (((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000) == 0 ||
                (WORLD->current_level == g_unk009c3b3c && disable_narrow_socks == 0)) {
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            }
            if (!(object->flags1f8 & 0x40000)) {
                if (object->last_takeover != NULL && (object->last_takeover->p1158 == NULL || object->last_takeover->p1158 == object)) {
                    Obj_GetSlotPos_004a5e10(object->last_takeover, &position);
                    object->saved_position = object->position = object->v8c = position;
                } else {
                    SetToLastSafePos(object);
                }
            }
            GameObjectOrigin(object);
            AISysGetCharacterPathPos(WORLD->aiSys2bf8, object, (AIPACKET_s *)object->process290, 0xff, 1);
        }
        object->f153c = 0.0f;
        if (object->b257 != 2) {
            object->b257 = 1;
        }
        if (object->b257 != 2) {
            object->b257 = 1;
        }
        if (object->b257 == 1) {
            object->v8c = object->position;
        }
        switch ((i8)object->b257) {
            case 2:
                object->death_delay = 0.0f;
                break;
            default:
                object->death_delay = 0.5f;
                break;
        }
        if (object->death_delay <= 0.0f) {
            object->movement_lean_angle = 0;
        }
        if (terminal_kill == 0 && AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)object->process290, "BeenKilled")) {
            AIScriptProcess(WORLD->aiSys2bf8, object, (AIPACKET_s *)object->process290, (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
        }
        group = object->group;
        if (group != NULL) {
            group->member_is_alive &= ~(u32)((u64)1 << object->group_member_index);
            KillGroupRow *row = &object->group->rows[object->group_row];
            row->is_alive &= ~(u8)((u64)1 << (object->group_member_index - object->group_row * object->group->count_across));
            if (object->group->leader == (KillGroupMember *)object) {
                object->group->leader = NULL;
                if (object->group->flags & 4) {
                    for (i = object->group->member_count - 1; i >= 0; --i) {
                        if (object->group->members[i] != NULL) {
                            candidate = object->group->members[i]->obj;
                            if (object != candidate && (candidate->flags1fc & 1) != 0 && (candidate->flags1fc & 0x1000) != 0 &&
                                candidate->b257 == 0) {
                                object->group->leader = (KillGroupMember *)candidate;
                                break;
                            }
                        }
                    }
                } else {
                    for (i = 0; i < object->group->member_count; ++i) {
                        if (object->group->members[i] == NULL) {
                            continue;
                        }
                        candidate = object->group->members[i]->obj;
                        if (candidate != NULL) {
                            if (object != candidate && (candidate->flags1fc & 1) != 0 && (candidate->flags1fc & 0x1000) != 0 &&
                                candidate->b257 == 0) {
                                object->group->leader = (KillGroupMember *)candidate;
                                break;
                            }
                        } else {
                            object->group->members[i] = NULL;
                        }
                    }
                }
            }
        }
        object->flags480 &= ~0x1000;
        object->pending_nearest_metric = 1000000000.0f;
        object->pending_opponent_metric = 1000000000.0f;
        object->nearest_opponent = 0;
        object->pending_nearest_opponent = 0;
        object->pending_opponent = 0;
        object->mask270 = 0;
        object->mask13c8 = 0;
        object->opponent = 0;
        if ((object->b1fc & 0x80) && object->p374 != 0) {
            g_unk009b55d8 = 2.5f;
        }
        object->flags480 &= ~0x4000;
        object->alert_target_timer = 0.0f;
        object->p374 = 0;
        object->alert_target = 0;
        if (object->takeover_target != NULL) {
            object->takeover_target->takeover_target = NULL;
            object->takeover_target = NULL;
        }
        if (object->b9db == 0x47 && object->techno != NULL) {
            ((KillTechno *)object->techno)->flags &= ~0x100;
            object->techno = NULL;
        }
        if (g_unk00ab08a0 != NULL) {
            g_unk00ab08a0(object);
        }
        FUN_0060c120(object);
        ReleaseEat(object);
        ReleaseBuildIt(object, 0);
        FUN_0062dfd0(object);
        candidate = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
            if ((candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x1000) == 0 || candidate == object) {
                continue;
            }
            if (candidate->b9db == 0x1b && candidate->force_target == object) {
                FUN_004c5b50(candidate, 0);
            }
            if (candidate->force_target == object) {
                candidate->force_target = NULL;
            }
            if (candidate->airborne_collision_target == object) {
                candidate->airborne_collision_target = NULL;
            }
        }
        FUN_004c5b50(object, 0);
        if (object->b24c == -1) {
            bolt_s *bolt = Bolt;
            for (i = 0; i < 32; ++i, ++bolt) {
                if (bolt->active != 0 && bolt->owner == object) {
                    bolt->owner = NULL;
                }
            }
            part = Part;
            for (i = 0; i < MAXPARTS; ++i, ++part) {
                if ((part->flags148 & 1) != 0 && part->objd4 == object) {
                    part->objd4 = NULL;
                }
            }
            if (Explosions[0].time < Explosions[0].duration && Explosions[0].owner == object) {
                Explosions[0].owner = NULL;
            }
            if (Explosions[1].time < Explosions[1].duration && Explosions[1].owner == object) {
                Explosions[1].owner = NULL;
            }
            if (Explosions[2].time < Explosions[2].duration && Explosions[2].owner == object) {
                Explosions[2].owner = NULL;
            }
            if (Explosions[3].time < Explosions[3].duration && Explosions[3].owner == object) {
                Explosions[3].owner = NULL;
            }
            if (Explosions[4].time < Explosions[4].duration && Explosions[4].owner == object) {
                Explosions[4].owner = NULL;
            }
            if (Explosions[5].time < Explosions[5].duration && Explosions[5].owner == object) {
                Explosions[5].owner = NULL;
            }
            if (Explosions[6].time < Explosions[6].duration && Explosions[6].owner == object) {
                Explosions[6].owner = NULL;
            }
            if (Explosions[7].time < Explosions[7].duration && Explosions[7].owner == object) {
                Explosions[7].owner = NULL;
            }
        }
        if (terminal_kill != 0 && object->b24c == -1) {
            KillCreature *creature;
            i32 respawn;
            i32 persistent = 0;
            if (requested_reason != 5) {
                persistent = object->respawnable;
                respawn = 0;
                creature = NULL;
                if ((object->flags1f8 & 0x4000) != 0 && (object->flags1f8 & 0x400) != 0) {
                    creature = &((KillAISys *)WORLD->aiSys2bf8)->creatures[object->b3c8];
                    respawn = object->respawn_at_origin;
                    if (!persistent) {
                        u32 limit;
                        if (creature->max_respawn_count != -1 && object->respawn_locator == NULL) {
                            limit = creature->min_respawn_count +
                                    ((creature->max_respawn_count - creature->min_respawn_count) * (g_unk009a5689 - 1)) / 9 + 1;
                        } else {
                            limit = object->respawn_count + 1;
                        }
                        if (object->respawn_count < limit) {
                            persistent = 1;
                            respawn = 1;
                        }
                    }
                }
            }
            if (persistent) {
                if (respawn && creature != NULL) {
                    object->flags1fc &= ~0x1000;
                    object->b3ce = 1;
                    f32 delay = (f32)(1.0 - ((f64)g_unk009a5689 - 1.0) / 9.0);
                    object->spawn_delay = delay;
                    if (creature->min_respawn_time > 0.0f && creature->max_respawn_time > 0.0f) {
                        object->spawn_delay = creature->max_respawn_time * delay + creature->min_respawn_time * (1.0f - delay);
                    } else {
                        object->spawn_delay = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 2.0 * (f64)object->spawn_delay);
                    }
                } else {
                    object->f1544 = 1.0f;
                }
            } else {
                object->flags1fc &= ~0x1000;
                object->b3ce = 4;
            }
        }
        if (object->torpedo != NULL && (u8)object->b24c == 0xff) {
            FreeTorpedoPacket(&object->torpedo);
            object->torpedo = NULL;
        }
        return 1;
    }
    return 1;
}

i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj);
int ReturnZero_0042dfd0(i32 character_id);
struct CHARACTERANIM_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

struct SGO_Action_s {
    char *name; // 0x00
    u32 flags;  // 0x04
};

extern "C" SGO_Action_s *PlayerBlockActionInfo;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

struct CHARACTERANIM_s {
    char *name; // 0x00

    union {
        u32 flags; // 0x04
        u8 b4;     // 0x04 low byte
    }; // 0x04

    i16 animation_id;       // 0x08
    u8 locator;             // 0x0a
    u8 stop_frame;          // 0x0b
    u8 minimum_repetitions; // 0x0c
    u8 maximum_repetitions; // 0x0d
    i8 playback_rate;       // 0x0e
    i8 movement_rate_cap;   // 0x0f
    f32 blend_in_time;      // 0x10
    f32 blend_out_time;     // 0x14
    f32 movement_speed;     // 0x18
    f32 speed_x;            // 0x1c
    f32 action_speed;       // 0x20
    u8 event_frames[4];     // 0x24
};

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);

extern i16 id_UBOATCANNON;
extern i16 g_unk00908a10;

// from lb1 batman/players_unk.cpp
i32 StunGameObject(GameObject_s *obj, GameObject_s *att, float duration, i32 flags) {
    GameObject_s *object = obj;
    GameObject_s *attacker = att;
    i32 list[32];
    i32 n = 0;
    i32 animation = -1;
    if (object == NULL) {
        return 0;
    }
    if (object->flags1418 & 0x1000) {
        return 0;
    }
    if (g_unk00933cf0 != -1 && object->b9db == g_unk00933cf0) {
        return 0;
    }
    if (flags & 0x10000) {
        return 0;
    }
    if (object->type15b0 == id_UBOATCANNON || object->type15b0 == g_unk00908a10) {
        return 0;
    }
    if (SpecialMove_VictimIgnoreAttacks(object)) {
        return 0;
    }
    if (ReturnZero_0042dfd0(object->type15b0)) {
        return 0;
    }
    if (object->b24c == -1 || (flags & 0x80000)) {
        if (flags & 0x8000) {
            if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0x1a0] != 0) {
                list[n++] = 0x1a0;
            }
        } else if (attacker != NULL && (attacker->b1fc & 0x80) && !(flags & 0x200) &&
                   NuRandFloat() < ((struct CHARACTERDATA *)object->p54)->game_character->stun_die_chance) {
            if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xba] != 0) {
                list[n++] = 0xba;
            }
            if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0x11e] != 0) {
                list[n++] = 0x11e;
            }
            if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0x11f] != 0) {
                list[n++] = 0x11f;
            }
        }
        if (animation == -1) {
            if (n == 0) {
                if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xa7] != 0 &&
                    ((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xaa] != 0) {
                    list[n++] = 0xa7;
                } else if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xa7] != 0) {
                    list[n++] = 0xa7;
                } else if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xaa] != 0) {
                    list[n++] = 0xaa;
                }
                if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xa8] != 0 &&
                    ((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xab] != 0) {
                    list[n++] = 0xa8;
                } else if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xa8] != 0) {
                    list[n++] = 0xa8;
                } else if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xab] != 0) {
                    list[n++] = 0xab;
                }
                if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xa9] != 0 &&
                    ((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xac] != 0) {
                    list[n++] = 0xa9;
                } else if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xa9] != 0) {
                    list[n++] = 0xa9;
                } else if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0xac] != 0) {
                    list[n++] = 0xac;
                }
                if (!(flags & 0x200) && ((struct CHARACTERMODEL_s *)object->p50)->model_data_b[0x3d] != 0) {
                    list[n++] = 0x3d;
                }
            }
            if (n > 1) {
                animation = list[qrand() / (0xffff / n + 1)];
            } else if (n == 1) {
                animation = list[0];
            } else {
                animation = object->s162c;
            }
        }
        if (animation != -1) {
            i32 saved = object->b131c;
            object->s9d0 = (i16)animation;
            f32 speed = AnimSpeedZ(((struct CHARACTERMODEL_s *)object->p50), object->s9d0);
            object->external_force.z = speed;
            if (!(PlayerBlockActionInfo[object->s9d0].flags & 0x20) && object->s9d0 != 0x3d) {
                if (speed <= 0.0f) {
                    object->external_force.z = 1.0f;
                } else if (speed <= (f64)0.8f) {
                    object->external_force.z = 0.8f;
                }
            }
            if (PlayerBlockActionInfo[object->s9d0].flags & 0x20) {
                LoseHat(obj);
            }
            ResetAnimPacket((ANIMPACKET_s *)&(*(f32 *)&object->anim_packet), -1);
            Player_ClearContext(obj, 1);
            Player_ResetContexts(obj);
            object->f988 = duration;
            object->b9db = 0x5a;
            if (PlayerBlockActionInfo[object->s9d0].flags & 0x100) {
                object->b9d9 = 1;
                if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[object->s9d0] != 0 &&
                    !(((struct CHARACTERANIM_s **)((struct CHARACTERMODEL_s *)object->p50)->model_data_a)[object->s9d0]->flags & 2)) {
                    object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                } else {
                    object->f98c = duration;
                }
            } else {
                object->b9d9 = 0;
                if (attacker != NULL) {
                    object->yaw58 = (*(u16 *)&object->facing_angle) = object->u246 =
                        (i16)NuAtan2D(attacker->v80.x - object->v80.x, attacker->v80.z - object->v80.z);
                }
                if (((struct CHARACTERMODEL_s *)object->p50)->model_data_b[object->s9d0] != 0 &&
                    (((struct CHARACTERANIM_s **)((struct CHARACTERMODEL_s *)object->p50)->model_data_a)[object->s9d0]->flags & 2)) {
                    if (object->f988 > 0.0f) {
                        object->f98c = object->f988;
                    } else {
                        object->f98c = qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.0;
                    }
                } else {
                    f32 length =
                        AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, !((PlayerBlockActionInfo[object->s9d0].flags >> 5) & 1));
                    object->f98c = length;
                    if (length <= 0.0f) {
                        object->f98c = 0.6f;
                    }
                }
                if (attacker != NULL) {
                    f32 dx = object->v80.x - attacker->v80.x;
                    f32 dz = object->v80.z - attacker->v80.z;
                    (*(u16 *)&object->facing_angle) = (i16)NuAtan2D(-dx, -dz);
                }
            }
            object->b131c = (u8)saved;
            if (PlayerBlockActionInfo[object->s9d0].flags & 0x20) {
                return 2;
            }
            return 1;
        }
    }
    return 0;
}

extern i32 Arcade;
extern "C" GameObject_s *Player[8];
void Arcade_PlayerKilled(i32 player, i32 flag);
extern "C" i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

// from lb1 legogame/players_unk.cpp
i32 KillPlayer(GameObject_s *obj, i32 a, i32 force, nuvec_s *pos) {
    if (obj->b257) {
        return 0;
    }
    if (force) {
        obj->f1534 = 0.0f;
    } else if (obj->f1534 > 0.0f) {
        return 0;
    }
    if (Arcade) {
        i32 flag = 0;
        i32 other = obj->b24c == 0 ? 1 : (obj->b24c == 1 ? 0 : -1);
        if (Player[other] && (Player[other]->flags1f8 & 0x40000)) {
            flag = 1;
        }
        if (other != -1) {
            Arcade_PlayerKilled(other, flag);
        }
    }
    return KillGameObject(obj, a, 0);
}

struct Unk43dd30Obj {
    u8 pad0[0x5c];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x1140 - 0x74];
    Unk43dd30Obj *rider; // 0x1140
    u8 pad1144[0x12e4 - 0x1144];
    SPLINEPOS spline_position; // 0x12e4
};

struct Unk43dd30Part {
    u8 pad0[0x80];
    nuvec_s v80; // 0x80
    u8 pad8c[0x100 - 0x8c];
    f32 f100; // 0x100
    f32 f104; // 0x104
    u8 pad108[0x13c - 0x108];
    u16 x_rotation; // 0x13c
    u16 y_rotation; // 0x13e
    u16 z_rotation; // 0x140
    u8 pad142[0x21c - 0x142];
    f32 bike; // 0x21c
};

struct Unk43dbf0Part;
void FUN_0043dbf0(Unk43dbf0Part *part);
i32 Unk_00439450(void);
void KillPart(PART_s *part, i32 mode);
extern "C" void PointAlongSpline(struct nugspline_s *spline, f32 along, nuvec_s *position, u16 *y_rotation, u16 *x_rotation, i32 looping);

// An exploding bike of a spline: its last part drives on along the spline.
void FUN_0043dd30(AddPartParams *params, i32 unused1, i32 unused2, GameObject_s *object, i32 unused4) {
    Unk43dd30Obj *obj = (Unk43dd30Obj *)object;
    Unk43dd30Part *part;
    nuvec_s velocity;
    params->flags = 0x400;
    velocity.x = obj->velocity.x * 1.5;
    velocity.y = 0.0f;
    velocity.z = obj->velocity.z * 1.5;
    params->kill_fn = (PART_KILL)FUN_0043dbf0;
    params->update_fn = (PART_ACTION)FUN_00438970;
    params->draw_fn = (PART_DRAW)Unk_00439450;
    params->velocity = &velocity;
    part = (Unk43dd30Part *)AddPart(params);
    if (part != NULL) {
        part->f100 = 1.5f;
        part->f104 = 1.5f;
        part->bike = (f32)FindFreeBikePart();
        if (part->bike == -1.0f || obj->spline_position.spline == NULL) {
            KillPart((PART_s *)part, 0);
            return;
        }
        nuvec_s position;
        u16 x_rotation;
        u16 y_rotation;
        f32 distance = NuVecMag(&part->v80) * FRAMETIME;
        KillPartsBikes[(i32)part->bike].active = 1;
        KillPartsBikes[(i32)part->bike].spline_position = obj->spline_position;
        if (obj->rider != NULL) {
            KillPartsBikes[(i32)part->bike].rider = (struct gameobject_s *)obj->rider;
            ((Unk43dd30Obj *)KillPartsBikes[(i32)part->bike].rider)->velocity = velocity;
            ((Unk43dd30Obj *)KillPartsBikes[(i32)part->bike].rider)->velocity.y += 1.5;
            KillPartsBikes[(i32)part->bike].rider_position = *(NUVEC *)&obj->position;
        } else {
            KillPartsBikes[(i32)part->bike].rider = NULL;
        }
        PointAlongSpline(KillPartsBikes[(i32)part->bike].spline_position.spline, KillPartsBikes[(i32)part->bike].spline_position.along,
                         &position, &y_rotation, &x_rotation, 1);
        y_rotation += 0x8000;
        if (distance < 0.0f) {
            y_rotation += 0x8000;
            x_rotation = -x_rotation;
        }
        part->x_rotation = -x_rotation;
        part->y_rotation = y_rotation;
        part->z_rotation = 0;
    }
}

extern i32 g_unk00acc978;
extern i32 g_unk00acc2cc;
extern u16 *g_unk00acc2d8;
extern bolt_s *g_unk00acc2c4;
i32 Unk_00496bd0(void);
extern "C" i32 LEGOCONTEXT_SPECIALMOVE_ATTACKER;
extern "C" i32 ObstacleCamHoldUntilPlayersMove;
extern i32 g_unk00933c94;
extern i32 g_unk00933c90;
i32 RotDiff(u16 current, u16 target);
extern "C" i32 LEGOCONTEXT_COMBO;
extern i32 LEGOCONTEXT_HOLD;
i32 NewBlockAction(GameObject_s *obj);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlayHurtSfx(GameObject_s *object);
i32 GetUnk009084e0(void);
extern "C" i32 StartupGameFlag1;

PLAYERITEM_s *PlayerItems_CurrentItem(GameObject_s *obj);
u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);
struct GIZBUILDIT_s;
void GizBuildIt_SetToStart(GIZBUILDIT_s *obj, i32 a, i32 b);
extern i32 StartupGameFlag0;
u32 FUN_0048bf00(GameObject_s *obj, i32 type);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_type, i32 bonus);
void FUN_004bf1b0(GameObject_s *object);
extern f32 CombatReactionHorizontalScale;
extern f32 CombatReactionVerticalScale;
extern i32 g_unk00aab22c;
extern f32 BuildUpScale;
extern "C" f32 DrawBuildUpTime;
extern f32 builduptime;
i32 ReleaseHearts(void);
extern "C" void DropTorpedoPickups(TORPEDOPACKET_s *packet, i32 count);
extern f32 g_unk00acc2bc;
extern f32 g_unk00acc2c0;
f32 FUN_0042c710(ADAPTIVEDIFFICULTY *c, f32 delta);
extern f32 g_unk0090992c;
extern f32 g_unk00909930;
void Arcade_Kill(i32 player_index, i32 killed_player);

i32 FUN_005b3250(GameObject_s *object);
i32 FUN_005b3210(GameObject_s *object);

struct PLAYERITEMTYPE_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xe8 - 0x38];
    i16 sfx_bash; // 0xe8
};

extern i32 g_unk00acc2c8;
extern i32 g_unk00acc2d0;
extern i32 g_unk00acc2d4;
extern u32 g_unk009bc550;
extern u8 g_unk00909ab4[];
extern i16 id_snake;
extern i16 g_unk00908a40;
extern LEVELDATA_s *g_unk009c38f0;
extern i32 g_unk009c4648;
void FUN_00619510(GameObject_s *object);
extern "C" void KillRumble(GameObject_s *object);

const f32 g_unk00822bcc = 0.75f;

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 ignored) {
    i32 result;
    i32 reaction_trigger;
    i32 no_hurt;
    i32 no_impact;
    i32 no_rumble;
    i32 capes;
    i32 original_damage; // before the rules below change it
    i32 sabre;
    i32 stun;
    i32 unkillable;
    i32 health;
    i32 coins;
    i32 hearts;
    i32 reaction_result;
    u16 *parts_angle;
    bolt_s *bolt;
    f32 random_unit;
    f32 amplitude;

    if (!target || !(target->flags1fc & 1) || !(target->flags1fc & 0x1000) || target->b257 || target->f1544 > 0.0f) {
        return 0;
    }
    if (g_unk00acc978) {
        return 0;
    }
    result = 0;
    reaction_trigger = 0;
    no_hurt = g_unk00acc2c8;
    no_impact = g_unk00acc2cc;
    no_rumble = g_unk00acc2d0;
    capes = g_unk00acc2d4;
    parts_angle = g_unk00acc2d8;
    random_unit = qrand() * 1.5259021893143654e-05;
    original_damage = damage;
    g_unk00acc2c8 = 0;
    g_unk00acc2cc = 0;
    g_unk00acc2d0 = 0;
    g_unk00acc2d4 = 0;
    g_unk00acc2d8 = NULL;
    bolt = g_unk00acc2c4;
    g_unk00acc2c4 = NULL;
    amplitude = 0.0f;
    if (!flags) {
        flags = ObjHitObj_Flags(attacker);
    }
    if (Unk_00496bd0() && (target->flags1fc & 0x80)) {
        return 0;
    }
    if (((struct CHARACTERDATA *)target->p54)->game_character->flags13c & 0x8000) {
        return 0;
    }
    if (target->b9db == 0x5f || target->b9db == 0x60) {
        return 0;
    }
    if (!(damage == -1 && (flags & 0x200))) {
        if (target->b9db == 0 && (target->b9df == 4 || target->b9df == 3)) {
            return 0;
        }
        if (target->b9db == 0xe || target->b9db == 0xd) {
            return 0;
        }
    }
    if (LEGOCONTEXT_SPECIALMOVE_ATTACKER != -1 && (target->flags1fc & 0x80) && target->b9db == LEGOCONTEXT_SPECIALMOVE_ATTACKER &&
        target->special_move != -1) {
        return 0;
    }
    if (CInfo[target->b9db].flags & 0x400000000ULL) {
        return 0;
    }
    if (attacker && !(attacker->flags1fc & 1)) {
        attacker = NULL;
    }
    if (target->b24c != -1) {
        ObstacleCamHoldUntilPlayersMove = 0;
    }
    if (g_unk009b5598) {
        if (target->b9db == 0x51 || target->b9db == 0x4c) {
            damage = 0;
        }
    }
    if (attacker && (attacker->flags1fc & 0x80)) {
        AlertSurroundingCreatures(attacker, &target->v80);
    }
    if (damage > 0 || damage == -1) {
        target->flags140c |= 1;
    }
    if ((flags & 0x20000) && target->b24c == -1) {
        g_unk009bc550 &= ~4;
    }
    sabre = flags & 0x100;
    if (sabre &&
        ((CInfo[target->b9db].flags & 0x4000000) ||
         (target->b9db != -1 && (target->b9db == g_unk00933c94 || target->b9db == g_unk00933c90))) &&
        abs(RotDiff((*(u16 *)&attacker->facing_angle), (*(u16 *)&target->facing_angle))) > 0x4000 &&
        !(LEGOCONTEXT_COMBO != -1 && attacker->b9db == LEGOCONTEXT_COMBO && attacker->b9d4 == 6)) {
        if (target->flags1fc & 0x80) {
            NewRumble((nupad_s *)((struct GAMEPAD_s *)target->p112c)->bound_pad, g_unk00822bcc, 0);
        }
        if (LEGOCONTEXT_HOLD != -1 && target->b9db == LEGOCONTEXT_HOLD) {
            NewBlockAction(target);
        }
        return 0;
    }
    stun = flags & 0x40000;
    if (!stun && target->f11cc >= 1.0f) {
        ObjHitShield(attacker, target,
                     sabre ? (damage == -1 || (LEGOCONTEXT_COMBO != -1 && attacker->b9db == LEGOCONTEXT_COMBO && attacker->b9d4 == 6)
                                  ? target->shield_hitpoints
                                  : original_damage)
                           : 0,
                     (struct BOLT_s *)bolt);
        return 0;
    }
    unkillable = (target->flags140c >> 29) & 1;
    if (unkillable) {
        if (damage > 1 || damage < 0) {
            damage = 1;
        }
    } else if (attacker && sabre && attacker->b9db == 5 && attacker->b9d4 == 6) {
        if (target->b24c == -1) {
            damage = -1;
        }
    } else if ((target->flags1418 & 0x1000) || (g_unk00933cf0 != -1 && target->b9db == g_unk00933cf0)) {
        damage = -1;
    }
    if (stun) {
        if (!StunGameObject(target, attacker, g_unk0090d3e0, flags)) {
            return 0;
        }
        SetFlicker(target, 0.4f);
        if (attacker && (attacker->flags1fc & 0x80)) {
            NewBuzzFrames((nupad_s *)((struct GAMEPAD_s *)attacker->p112c)->bound_pad, 2, 0);
        }
        PlayHurtSfx(target);
        damage = 0;
        no_impact = 1;
        result = 1;
    } else if ((target->flags140c & 0x200000) && (flags & 0x80)) {
        damage = 0;
    } else if (WORLD->current_level == g_unk009c3b3c && !disable_narrow_socks && (flags & 4) && (target->flags1fc & 0x80)) {
        damage = 0;
    } else if (!(flags & 1)) {
        if ((flags & 2) && !(target->flags1fc & 0x80) && !(WORLD->current_level->flags & 0x1000000)) {
            if (!StartupGameFlag1 && !unkillable && !(flags & 0x10000) && g_unk0090d3dc != 0 && attacker && attacker->b24c != -1 &&
                target->b24c == -1 && !(target->flags1fc & 2) && target->b9db != 0x5a) {
                if (flags & 0x80) {
                    reaction_trigger = 1;
                } else {
                    (*(u8 *)((u8 *)attacker + 0x1527)) = ((*(u8 *)((u8 *)attacker + 0x1527)) + 1) % g_unk0090d3dc;
                    if ((*(u8 *)((u8 *)attacker + 0x1527)) == 0) {
                        reaction_trigger = 1;
                    } else {
                        damage = 0;
                    }
                }
            } else {
                damage = 0;
            }
        } else if ((flags & 4) && (target->flags1f8 & 0x400) && !(target->flags1f8 & 0x10005) &&
                   !(WORLD->current_level->flags & 0x1000000) && target->f135c == 0.0f) {
            damage = 0;
        } else if ((flags & 8) && !(flags & 4) && (target->flags1fc & 0x80) && !(WORLD->current_level->flags & 0x1000000)) {
            damage = 0;
        } else if (MiniCutCam && (target->flags1fc & 0x80)) {
            damage = 0;
        } else if ((i32)((struct GAMEPAD_s *)target->p112c) == GetUnk009084e0()) {
            damage = 0;
        } else if ((((struct CHARACTERDATA *)target->p54)->model_flags & 0x20000000) && !target->p1158) {
            damage = 0;
        } else if ((flags & 4) && !(target->flags1fc & 0x80) && (!(target->flags140c & 0x20000000) || (flags & 0x8000)) &&
                   (!attacker || !(((struct CHARACTERDATA *)attacker->p54)->game_character->flags13c & 0x800000)) && !StartupGameFlag1 &&
                   g_unk0090d3dc != 0 && !(flags & 0x10000) && attacker && (!(target->flags1fc & 2) || (flags & 0x8000)) &&
                   target->b9db != 0x5a) {
            if (flags & 0x8000) {
                reaction_trigger = 1;
            } else {
                (*(u8 *)((u8 *)attacker + 0x1527)) = ((*(u8 *)((u8 *)attacker + 0x1527)) + 1) % g_unk0090d3dc;
                if ((*(u8 *)((u8 *)attacker + 0x1527)) == 0) {
                    reaction_trigger = 1;
                }
            }
        }
    }
    if (attacker) {
        target->last_attacker = attacker;
    }
    if (attacker && (attacker->flags1fc & 0x80) &&
        AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&(*(u32 *)&target->process290), "TakenHitFromPlayer")) {
        AIScriptProcess(WORLD->aiSys2bf8, target, (AIPACKET_s *)&(*(u32 *)&target->process290),
                        (AISCRIPTPROCESS_s *)&(*(u32 *)&target->process290), FRAMETIME);
    } else if (AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&(*(u32 *)&target->process290), "TakenHit")) {
        AIScriptProcess(WORLD->aiSys2bf8, target, (AIPACKET_s *)&(*(u32 *)&target->process290),
                        (AISCRIPTPROCESS_s *)&(*(u32 *)&target->process290), FRAMETIME);
    }
    if (!stun) {
        if (!no_impact && !bolt) {
            PLAYERITEM_s *item = NULL;
            if (attacker && (flags & 0x2100)) {
                item = PlayerItems_CurrentItem(attacker);
                if (!(sabre ? item->type->flags & 0x100000000ULL : item->type->flags & 4)) {
                    item = NULL;
                }
            }
            if (VehicleArea || (WORLD->current_level == g_unk009c3b3c && !disable_narrow_socks)) {
                GameAudio_PlaySfx(0x31, &target->v80, (attacker && (attacker->b24c == 0 || attacker->b24c == 1) ? 1 << attacker->b24c : 0),
                                  0);
            } else if (item && item->type->sfx_bash != -1) {
                GameAudio_PlaySfxById(item->type->sfx_bash, &target->v80, 0, 0);
            } else if (flags & 0x40) {
                if (attacker && attacker->b9db == 0x26 &&
                    (AnimFlags(((struct CHARACTERMODEL_s *)attacker->p50), attacker->s9d0) & 0x1000000)) {
                    GameAudio_PlaySfx(0x5e, &target->v80, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x5b, &target->v80,
                                      (attacker && (attacker->b24c == 0 || attacker->b24c == 1) ? 1 << attacker->b24c : 0), 0);
                }
            } else if (attacker) {
                if (((struct CHARACTERDATA *)attacker->p54)->model_flags & 8) {
                    GameAudio_PlaySfx(0x4c, &target->v80, GameAudio_GetPlrSfxBits(attacker), 0);
                } else {
                    GameAudio_PlaySfx(0x5b, &target->v80, 0, 0);
                }
            }
        }
        if (target->f1534 > 0.0f || (target->invulnerable && !(target->invulnerable_except & flags))) {
            if (target->flags1410 & 0x4000) {
                PlayerTakeHit(target, attacker);
            }
        } else if (target->b9db == 0x15 && (target->flags140c & 0x20000000)) {
            target->f1534 = 2.5f;
        } else if ((((struct CHARACTERDATA *)target->p54)->model_flags & 0x10) && !target->current_hp && (flags & 0x40) &&
                   random_unit > 0.75f) {
            DeactivatePlayer(target, 5.0f, NULL);
        } else if (damage == -1 || target->flicker_time <= 0.0f || (attacker && (attacker->flags1fc & 0x80))) {
            if (target->b9db == 0x2d && !FUN_005b3250(target)) {
                GizBuildIt_SetToStart((GIZBUILDIT_s *)target->techno, 1, 1);
            }
            Player_ClearContext(target, 0);
            FUN_004c5b50(target, 1);
            if (!StartupGameFlag0) {
                LoseHat(target);
            }
            if (damage != -1 && (!target->current_hp || ((target->flags1fc & 0x80) && FUN_005b3210(target)))) {
                PlayerTakeHit(target, attacker);
                if (target->flags1fc & 0x80) {
                    TakeHitRumble(target, 0.666f);
                }
            } else {
                if (damage == -1) {
                    health = 0;
                } else {
                    health = target->current_hp - damage;
                }
                if (health <= 0 && (((struct CHARACTERDATA *)target->p54)->model_flags & 0x20000000)) {
                    coins = 0;
                    if ((target->flags1fc & 0x80) && ((struct COINPACKET_s *)target->score_multiplier) &&
                        ((struct COINPACKET_s *)target->score_multiplier)->coins > 0 && BonusWinner == -1) {
                        coins = FUN_0048bf00(target, 1);
                    }
                    AddPickups(coins, 0, 0, 0, &target->v80, NULL, 2.0f, attacker ? attacker->b24c : -1, 1.0f, 2000000.0f, attacker, 1, 0);
                    DeactivatePlayer(target, 1000000000.0f, NULL);
                    target->current_hp = target->hitpoints;
                    SetFlicker(target, 0.4f);
                } else if (((((struct CHARACTERDATA *)target->p54)->model_flags & 0x40000000) ||
                            (((struct CHARACTERDATA *)target->p54)->game_character->flags100 & 0x8)) &&
                           (health <= 0 || target->b9db == 0x17)) {
                    coins = 0;
                    if ((target->flags1fc & 0x80) && ((struct COINPACKET_s *)target->score_multiplier) &&
                        ((struct COINPACKET_s *)target->score_multiplier)->coins > 0 && BonusWinner == -1) {
                        coins = FUN_0048bf00(target, 1);
                    }
                    AddPickups(coins, 0, 0, 0, &target->v80, NULL, 2.0f, attacker ? attacker->b24c : -1, 1.0f, 2000000.0f, attacker, 1, 0);
                    if (target->b9db != 0x17) {
                        SetFlicker(target, 0.4f);
                    }
                    Player_ClearContext(target, 1);
                    target->current_hp = target->hitpoints;
                } else if (health <= 0 && !(target->flags140c & 0x20000000)) {
                    if (probe) {
                        result = 2;
                    } else if (target->b9db == 0x5d) {
                        FUN_004bf1b0(target);
                        target->current_hp = 1;
                    } else if (g_unk009c4648 && FUN_0043a190(flags, target, attacker)) {
                        f32 speed;
                        u16 turn;
                        LoseHat(target);
                        target->b9db = 0x5f;
                        target->s9d0 = 0xb9;
                        if (((struct CHARACTERMODEL_s *)target->p50)->model_data_b[0xb9] == NULL) {
                            target->s9d0 = 5;
                        }
                        target->f98c = 0.0f;
                        target->current_hp = 1;
                        target->f998 = 2.0f;
                        turn = NuAtan2D(target->v80.x - attacker->v80.x, target->v80.z - attacker->v80.z);
                        speed = (qrand() * 1.5259021893143654e-05 * 0.4f + 0.8f) * CombatReactionHorizontalScale;
                        target->external_force.x = NuSinApprox(turn) * speed;
                        target->external_force.z = NuCosApprox(turn) * speed;
                        (*(u16 *)&target->facing_angle) = turn + 0x8000;
                        if (attacker->b24c == 0 || attacker->b24c == 1) {
                            (*(i8 *)&target->hit_variant) = attacker->b24c;
                        } else {
                            (*(i8 *)&target->hit_variant) = 0xff;
                        }
                        if (qrand() < 0x5555) {
                            target->flags9e4 |= 0x200;
                            target->velocity.y = (qrand() * 1.5259021893143654e-05 * 0.3f + 0.2f) * CombatReactionVerticalScale;
                            target->external_force.x *= 2.0;
                            target->external_force.z *= 2.0;
                        } else {
                            target->flags9e4 &= ~0x200;
                            target->velocity.y = (qrand() * 1.5259021893143654e-05 * 0.4f + 0.8f) * CombatReactionVerticalScale;
                        }
                        ResetAnimPacket((ANIMPACKET_s *)&(*(f32 *)&target->anim_packet), -1);
                        SetFlicker(target, 0.4f);
                        if ((attacker->flags1fc & 0x80) && !no_rumble) {
                            KillRumble(attacker);
                        }
                    } else if (!StartupGameFlag1 && reaction_trigger &&
                               (reaction_result = StunGameObject(target, attacker, g_unk0090d3e0, flags)) != 0) {
                        target->current_hp = 1;
                        SetFlicker(target, 0.4f);
                        if (reaction_result == 2 && attacker && (attacker->flags1fc & 0x80) && !no_rumble) {
                            KillRumble(attacker);
                        }
                    } else {
                        target->current_hp = 0;
                        u16 angle;
                        hearts = 0;
                        coins = 0;
                        if (target->b24c != -1) {
                            if ((target->flags1fc & 0x80) && ((struct COINPACKET_s *)target->score_multiplier) &&
                                ((struct COINPACKET_s *)target->score_multiplier)->coins > 0 && BonusWinner == -1) {
                                coins = FUN_0048bf00(target, 1);
                            }
                            if (target->flags1fc & 0x80) {
                                if (!g_unk00aab22c) {
                                    BuildUpScale = 1.5f;
                                }
                                DrawBuildUpTime = 1.0f;
                                builduptime = 1.0f;
                            }
                        } else if (!(target->flags1fc & 0x80)) {
                            if (BonusArea) {
                                coins = (*(u16 *)((u8 *)((struct CHARACTERDATA *)target->p54)->game_character + 0x17a));
                            } else {
                                coins = Cheat_IsOn((CHEAT_s *)g_unk00909ab4) ? 350 : 0;
                            }
                            hearts = ReleaseHearts();
                        }
                        if (coins > 0 || hearts) {
                            AddPickups(coins, hearts, 0, 0, &target->v80, NULL, 2.0f, -1, 1.0f, 2000000.0f, attacker,
                                       !BonusArea && coins < 2500, BonusArea ? 1 : 0);
                        }
                        if (target->torpedo && (!WORLD->area || !(WORLD->area->flags & 4))) {
                            DropTorpedoPickups(target->torpedo, target->torpedo->count);
                        }
                        if (parts_angle) {
                            amplitude = 2.0f;
                        } else if (attacker && (flags & 0x40) && g_unk00acc2bc != 0.0f) {
                            angle = NuAtan2D(target->position.x - attacker->position.x, target->position.z - attacker->position.z);
                            parts_angle = &angle;
                            amplitude = g_unk00acc2bc;
                        } else if (attacker && (flags & 0x200) && g_unk00acc2c0 != 0.0f) {
                            angle = NuAtan2D(target->position.x - attacker->position.x, target->position.z - attacker->position.z);
                            parts_angle = &angle;
                            amplitude = g_unk00acc2c0;
                        } else {
                            parts_angle = NULL;
                        }
                        KillParts(target, -1, target->type15b0 == g_unk009087b0 ? 4 : -1, 1, capes ? 1.0f : 0.0f, 0, parts_angle,
                                  amplitude);
                        KillGameObject(target, 2, 0);
                        if (target->flags1fc & 0x80) {
                            GameCam_Judder(GameCam, 0.2f, 0, NULL);
                        }
                        if (attacker && (attacker->flags1fc & 0x80) && (target->flags1f8 & 1) &&
                            !(((struct CHARACTERDATA *)target->p54)->model_flags & 0x80000) && (flags & 4)) {
                            FUN_0042c710(&adaptivedifficulty, g_unk0090992c);
                        } else if ((target->flags1fc & 0x80) && (flags & 2)) {
                            FUN_0042c710(&adaptivedifficulty, g_unk00909930);
                        }
                        result = 2;
                    }
                } else {
                    if (target->flags1fc & 0x80) {
                        TakeHitRumble(target, 0.666f);
                    }
                    target->current_hp = health;
                    if (damage) {
                        if (AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&(*(u32 *)&target->process290), "LostHitPoints")) {
                            AIScriptProcess(WORLD->aiSys2bf8, target, (AIPACKET_s *)&(*(u32 *)&target->process290),
                                            (AISCRIPTPROCESS_s *)&(*(u32 *)&target->process290), FRAMETIME);
                        }
                        SetFlicker(target, 0.4f);
                        if (target->type15b0 == id_snake) {
                            FUN_00619510(target);
                        }
                    }
                    result = 1;
                    PlayerTakeHit(target, attacker);
                    if (target->b24c != -1 && damage > 0) {
                        target->shield_state -= damage;
                        if (target->shield_state < 1) {
                            target->shield_state = 1;
                        }
                        if ((((struct CHARACTERDATA *)target->p54)->model_flags & 0x20) && target->b258) {
                            i32 index = target->shield_state - 1;
                            if (index > 2) {
                                index = 2;
                            }
                            index = g_unk0090d4d0[2 - index];
                            if (((struct CHARACTERMODEL_s *)target->p50)->points_of_interest[index]) {
                                AddGameDebris((struct APIDEBRISSYS_s *)WORLD->p138, 0x74,
                                              (nuvec_s *)&(*(numtx_s(*)[20]) & target->locator_mtx)[index].m30);
                            }
                        }
                    }
                    if (target->type15b0 == g_unk009087b0 && target->current_hp == 1) {
                        KillParts(target, 4, -1, 1, 0.0f, 0, 0, 0.0f);
                    }
                    if (WORLD->current_level == g_unk009c38f0 && target->type15b0 == g_unk00908a40 && !StartupGameFlag1 &&
                        reaction_trigger && (flags & 0x8000)) {
                        StunGameObject(target, attacker, g_unk0090d3e0, flags);
                    }
                }
            }
            if (!no_hurt && result != 2 && target->b9db != 0x17) {
                PlayHurtSfx(target);
            }
        }
        if (attacker && (attacker->flags1fc & 0x80)) {
            if (!no_rumble) {
                if (result == 2) {
                    KillRumble(attacker);
                } else {
                    HitRumble(attacker);
                }
            }
            if (!(flags & 0x4000) && result == 2 && (attacker->b24c == 0 || attacker->b24c == 1) && Arcade) {
                Arcade_Kill(attacker->b24c, target->b24c);
            }
        }
    }
    return result;
}

struct Unk43dbf0Object {
    u8 pad0[0x1fc];
    u32 in_use : 1; // 0x1fc
    u32 : 11;
    u32 active : 1; // 0x1fc bit 12
    u32 : 19;
    u8 pad200[0x1374 - 0x200];
    u32 flags1374; // 0x1374
};

struct Unk43dbf0Part {
    u8 pad0[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x21c - 0x3c];
    f32 bike; // 0x21c
};

extern "C" void KillParts(GameObject_s *object, i32 a, i32 b, i32 c, f32 d, i32 e, u16 *f, f32 g);
extern "C" i32 KillGameObject(GameObject_s *object, i32 a, i32 b);

// The last part of an exploding bike: takes its rider with it.
void FUN_0043dbf0(Unk43dbf0Part *part) {
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x6d, &part->position);
    if (part->bike != -1.0f) {
        if (KillPartsBikes[(i32)part->bike].rider != NULL && ((Unk43dbf0Object *)KillPartsBikes[(i32)part->bike].rider)->in_use &&
            ((Unk43dbf0Object *)KillPartsBikes[(i32)part->bike].rider)->active) {
            ((Unk43dbf0Object *)KillPartsBikes[(i32)part->bike].rider)->flags1374 &= ~0x1000000;
            KillParts((GameObject_s *)KillPartsBikes[(i32)part->bike].rider, -1, -1, 1, 0.0f, 0, 0, 0.0f);
            KillGameObject((GameObject_s *)KillPartsBikes[(i32)part->bike].rider, 2, 0);
        }
        memset(&KillPartsBikes[(i32)part->bike], 0, sizeof(KILLPARTS_BIKE));
    }
}

// from lb1 legogame/players_unk.cpp
void Unk_0043fa10(void) {
}
