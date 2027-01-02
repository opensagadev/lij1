// legogame/creaturecrate_unk.cpp: ported from lb1.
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

SAGA_DEFINE_VUVEC_CONSTANTS()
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
struct GAMECAMERA;
extern "C" GAMECAMERA *GameCam;
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

f32 Unk_InlineUser_00435c10(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_00435c30(f32 a, f32 b) {
    return NuFdiv(a, b);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_00435c80(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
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

struct AddPartParams {
    NUMTX *matrix;                   // 0x00
    NUVEC *position;                 // 0x04
    NUVEC *velocity;                 // 0x08
    struct GameObject_s *owner;      // 0x0c
    struct GameObject_s *recipient;  // 0x10
    f32 start_radius;                // 0x14
    f32 end_radius;                  // 0x18
    f32 gravity;                     // 0x1c
    f32 bounce;                      // 0x20
    nuhspecial_s *special;           // 0x24
    i32 part_id;                     // 0x28
    u32 flags;                       // 0x2c
    PART_ACTION callback_30;         // 0x30
    PART_MOVE move_fn;               // 0x34
    PART_ACTION deflect_fn;          // 0x38
    PART_ACTION impact_fn;           // 0x3c
    PART_ACTION collision_fn;        // 0x40
    PART_KILL kill_fn;               // 0x44
    PART_ACTION unknown_fn_48;       // 0x48
    PART_ACTION update_fn;           // 0x4c
    PART_ACTION stop_fn;             // 0x50
    PART_ACTION destroy_fn;          // 0x54
    PART_DRAW draw_fn;               // 0x58
    i32 effect_id_5c;                // 0x5c
    i32 *debris_handle;              // 0x60
    i32 trail_effect_a;              // 0x64
    i32 trail_effect_b;              // 0x68
    f32 trail_rate_a;                // 0x6c
    f32 trail_rate_b;                // 0x70
    i32 impact_effect;               // 0x74
    i32 impact_part;                 // 0x78
    i32 kill_effect;                 // 0x7c
    f32 effect_scale;                // 0x80
    i32 word_84;                     // 0x84
    i32 word_88;                     // 0x88
    f32 float_8c;                    // 0x8c
    i32 *lighting_handle;            // 0x90
    i32 lighting_id;                 // 0x94
    f32 lifetime;                    // 0x98
    f32 time_step;                   // 0x9c
    u32 hostility_group;             // 0xa0
    AddPartLightData *lighting_data; // 0xa4
    f32 lighting_scale_x;            // 0xa8
    f32 lighting_scale_y;            // 0xac
    f32 lighting_scale_z;            // 0xb0
    f32 fade_time;                   // 0xb4
    u32 rotation_parameters[6];      // 0xb8
    f32 model_scale;                 // 0xd0
    u8 flicker_flags;                // 0xd4
};

extern i32 g_unk009b5598;
int NuSpecialExistsFn(nuhspecial_s *sp);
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

struct AREADATA_s {
    char dir[0x40];                                    // 0x00
    char file[0x20];                                   // 0x40
    i16 levels[0xc];                                   // 0x60
    i16 name_id;                                       // 0x78
    u8 minikits_required;                              // 0x7a
    u8 pad7b;                                          // 0x7b
    u32 flags;                                         // 0x7c
    u8 index;                                          // 0x80
    u8 level_count;                                    // 0x81
    i8 cheat;                                          // 0x82
    u8 super_counter_count;                            // 0x83
    struct SUPERCOUNTER *super_counters;               // 0x84
    u16 challenge_trial_time;                          // 0x88
    i8 episode_index;                                  // 0x8a
    u8 area_index;                                     // 0x8b
    i16 s8c;                                           // 0x8c
    i16 minikit_id;                                    // 0x8e
    u32 true_hero_targets[2];                          // 0x90
    i16 text_id;                                       // 0x98
    u8 text_line_count;                                // 0x9a
    u8 cutscene_character_count;                       // 0x9b
    struct AREACUTSCENECHARACTER *cutscene_characters; // 0x9c
    struct APICHARACTERMODELLIST_s *player_model_list; // 0xa0
    struct APICHARACTERMODELLIST_s *hub_model_list;    // 0xa4
    struct PLAYERITEMTYPESYS_s *player_item_types;     // 0xa8
    u32 coin_total;                                    // 0xac
    f32 icon_scale;                                    // 0xb0
};

struct Unk440960Flags {
    u32 pad0 : 3;
    u32 explodes : 1;
    u32 pad4 : 3;
    u32 crushes : 1;
};
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4]; // 0x180
    u8 pad184[0x1f0 - 0x184];
    i8 weapon_shoot_locator[4]; // 0x1f0
    i8 streak_col[4];           // 0x1f4
    i8 streak_joints[4][2];     // 0x1f8
    i8 hand_locators[2];        // 0x200
    i8 grapple_locator[2];      // 0x202
    i8 shield_locator;          // 0x204
    i8 head_locator;            // 0x205
    i8 collision_locator;       // 0x206
    i8 thingy_locator;          // 0x207
    i8 helmet_locator;          // 0x208
    i8 hat_locator;             // 0x209
    i8 throw_locator;           // 0x20a
    i8 ride_locator;            // 0x20b
    i8 poo_locator;             // 0x20c

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x20d

    u8 pad20e[0x22c - 0x20e];
    i8 backpack_layers[4]; // 0x22c
    u8 wheel_pivot;        // 0x230
    u8 pad231;             // 0x231
    u8 phobias;            // 0x232
    u8 chatter_delay;      // 0x233
    i8 security_guard;     // 0x234
    u8 layer_count;        // 0x235
};
struct CHARACTERANIM_s;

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

struct SGO_Action_s {
    i32 f0;
    u32 flags;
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

const f32 g_unk00822bc8 = 10.0f;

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
