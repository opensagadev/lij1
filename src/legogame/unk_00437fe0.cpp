// legogame/unk_00437fe0.cpp: ported from lb1.
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "lb1/gameapi/gameapi_types.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/addpart_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

struct Unklb1x_43d_5b0 {
    char pad0[0x50];
    char **p50;
    char pad54[0x98c - 0x54];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 s9d0;
    char pad9d2[0x9db - 0x9d2];
    char c9db;
    char pad9dc[0x15b0 - 0x9dc];
    i16 s15b0;
};

struct Unklb1x_43d_630Obj {
    char pad0[0x1fc];
    u8 pad1fc : 7;
    u8 player_controlled : 1; // 0x1fc bit 7
    char pad1fd[0x11d8 - 0x1fd];
    f32 weapon_scale; // 0x11d8
    char pad11dc[0x130c - 0x11dc];
    u32 pad130c : 19;
    u32 weapon_animation : 1; // 0x130c bit 19
    char pad1310[0x13e4 - 0x1310];
    f32 timer; // 0x13e4
};
struct GameObject_s;

struct Unklb1x_43d_6a0GameChar {
    char pad0[0x144];
    u32 flags144;
    char pad148[0x158 - 0x148];
    u32 layer_mask;
    u32 layer_mask_medium;
    u32 layer_mask_low;
    u32 layer_mask_dead;
    char pad168[4];
    f32 layer_distance_medium;
    f32 layer_distance_low;
};

struct Unk43d6a0Data {
    char pad0[0x24];
    Unklb1x_43d_6a0GameChar *gc;
    char pad28[0x48 - 0x28];
};

struct Unk43d6a0CharSys {
    char pad0[0x20];
    Unk43d6a0Data *char_data;
};

struct Unklb1x_43d_6a0Level {
    char pad0[0xd9];
    u8 blob_shadow_fade_near;
    u8 blob_shadow_fade_far;
};

struct Unklb1x_43d_6a0Obj {
    char pad0[0x50];
    i16 *model;
    Unk43d6a0Data *data;
    char pad58[0x257 - 0x58];
    u8 dead;
    char pad258[0x1550 - 0x258];
    f32 distance;
    f32 shadow_opacity;
    char pad1558[0x1584 - 0x1558];
    u32 layers;
    u32 extra_layers;
    u32 hidden_layers;
    u8 lod;
};

struct Unk43d6a0Obj {
    u8 gap0[0x50 - 0x0];
    i16 *model;
    Unk43d6a0Data *data;
    u8 gap58[0x257 - 0x58];
    u8 dead;
    u8 gap258[0x14b4 - 0x258];
    f32 distance;
    f32 shadow_opacity;
    u8 pad14bc[0x14e8 - 0x14bc];
    u32 layers;
    u32 extra_layers;
    u32 hidden_layers;
    u8 lod;
    u8 pad14f5[0x14f8 - 0x14f5];
};

struct Unk43d6a0GameChar {
    u8 gap0[0xf8 - 0x0];
    u32 flags144;
    u8 padfc[0x108 - 0xfc];
    u32 layer_mask;
    u32 layer_mask_medium;
    u32 layer_mask_low;
    u32 layer_mask_dead;
    u8 pad118[0x11c - 0x118];
    f32 layer_distance_medium;
    f32 layer_distance_low;
};

struct Unk43d6a0Level {
    char pad0[0xd9];
    u8 blob_shadow_fade_near;
    u8 blob_shadow_fade_far;
};
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
u32 FUN_004269a0(u32 bits, struct Unk4269a0Obj *obj);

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

// from saga-pc legogame/game_obj.cpp (TiePart_Move)
void FUN_00438670(Unk4380d0Obj *o, f32 f) {
    *(i32 *)((char *)o + 0x134) = -32768;
    o->f140 = (u16)(i32)(-32768.0 * FRAMETIME);
    FUN_004380d0(o, f);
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
i32 PartDraw_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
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

#include <stdlib.h>
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/anim_unk.h"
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

struct Unk440960Flags {
    u32 pad0 : 3;
    u32 explodes : 1; // kills instead of exploding
    u32 pad4 : 3;
    u32 crushes : 1;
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

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
    u8 pad0[0x58 - 0x0];
    f32 run_speed;
    u8 pad5c[0xd0 - 0x5c];
    f32 stun_die_chance;
    f32 die_air_punch_chance;
    u8 padd8[0xf0 - 0xd8];
    u32 flags13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u8 b0f8;
    u8 padf9[0x100 - 0xf9];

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
    u8 pad1a1[0x1cb - 0x1a1];
    u8 transformatron_type;
    u8 pad1cc[0x1df - 0x1cc];
    i8 weapon22b; // 0x1df
    u8 pad1e0[0x1f4 - 0x1e0];
} GCDATA;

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

// from lb1 legogame/unk_00431950.cpp
i32 Unk_00439450(void) {
    return 1;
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
    void *make_layer_list;
    u32 pad04[(0xbc - 4) / 4];
    f32 fbc;
    u8 padc0[0xf4 - 0xc0];
    u32 flags144;
    u32 pad148;
    u32 flags14c;
    u32 pad150[(0x164 - 0x150) / 4];
    i32 layer_mask_dead;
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
u64 Cheats_CheckFlags(u64 flags);
extern char ZeroRTL[];

// from lb1 gameapi/unk_005f7790.cpp
static void FUN_004394e0(KpObj *obj, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp,
                         u8 arg28) {
    u32 layers;
    nuvec_s momentum;
    KpPartParams params;
    KpMtx matrix;
    KpMtx joints[64];
    i16 render_indices[32];
    i32 count;
    i32 k;
    KpGameChar *gc = obj->cd->gc;
    if (!(gc->flags144 & 0x40010000)) {
        u32 mask = gc->layer_mask_dead;
        layers = FUN_004269a0(mask, (Unk4269a0Obj *)obj);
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
                if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) && obj->cd->gc->fbc > 0.0f) {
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
                } else if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) && (obj->cd->gc->flags14c & 0x2000) &&
                           obj->b9db == g_unk00933cec) {
                    NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint], (numtx_s *)&obj->world);
                    SetKillPartMom(&momentum);
                    NuVecScale(&momentum, &momentum, 4.0f);
                    momentum.y += 2.0;
                    params = (*(KpPartParams *)&Default_ADDPART);
                    momentum.x += obj->vx * 0.75;
                    momentum.y += obj->vy * 0.75;
                    momentum.z += obj->vz * 0.75;
                    params.matrix = &matrix;
                    params.velocity = &momentum;
                    params.flags = 0x100;
                    params.f14 = 0.4f;
                    params.f18 = 0.4f;
                    params.gravity = -5.0f;
                } else if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000)) {
                    NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint], (numtx_s *)&obj->world);
                    SetKillPartMom(&momentum);
                    NuVecScale(&momentum, &momentum, 4.0f);
                    momentum.y += 2.0;
                    params = (*(KpPartParams *)&Default_ADDPART);
                    momentum.x += obj->vx * 0.75;
                    momentum.y += obj->vy * 0.75;
                    momentum.z += obj->vz * 0.75;
                    params.matrix = &matrix;
                    params.velocity = &momentum;
                    params.f14 = 0.4f;
                    params.f18 = 0.4f;
                    params.gravity = -5.0f;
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

void Unk_InlineUser_004394e0(KpObj *obj, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                             f32 amp, u8 arg28) {
    FUN_004394e0(obj, animation, excluded, mode, vertical_scale, use_reset_velocity, angle, amp, arg28);
}

void Unk00491050(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

// from lb1 gameapi/losehat_unk.cpp
void LoseHat(GameObject_s *object) {
    if (object->hat == 0) {
        return;
    }
    i32 locator = object->p54->p24->hat_locator;
    if (locator != -1 && object->p50->locator_present[locator] != 0) {
        Unk00491050(&object->locator_mtx[locator], 0, object, 1);
        object->hat = 0;
        return;
    }
    locator = object->p54->p24->hat_locator2;
    if (locator != -1 && object->p50->locator_present[locator] != 0) {
        Unk00491050(&object->locator_mtx[locator], 0, object, 1);
    }
    object->hat = 0;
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

// from lb1 legogame/players_unk.cpp
void Unk_0043fa10(void) {
}

extern i32 party_under_cover;

struct Unk443cf0World {
    u8 gap0[0x29a0 - 0x0];

    struct {
        u32 a;
        u32 b;
        u64 mask;
    } *f29a0;
};

// from lb1 legogame/gameai_unk.cpp
i32 FUN_0043fb30(GameObject_s *a, GameObject_s *b, f32 dist, u64 mask, f32 dx, f32 dz) {
    if (party_under_cover != 0 && !(a->p54->p24->flags14c & 4) && !(b->p54->p24->flags14c & 4) && !(a->objptr->flags140c & 0x20000000) &&
        !(b->objptr->flags140c & 0x20000000) && (!(a->flags1f8 & 0x400) || !(b->flags1f8 & 0x400))) {
        return 0;
    }
    if (((1ULL << b->b259) & mask) != 0) {
        return 1;
    }
    if ((((u64 *)((Unk443cf0World *)WORLD)->f29a0)[a->b259 + 1] & (1ULL << b->b259)) == 0) {
        return 0;
    }
    if (a->flags1fc & 0x800) {
        return 1;
    }
    f32 dot = a->objptr->facing_direction.x * dx + a->objptr->facing_direction.z * dz;
    if (dot >= 0.0f) {
        return 1;
    }
    if (dist < a->hear_distance && (b->objptr->flags140c & 0x2000)) {
        return 1;
    }
    return 0;
}

struct AiSelectSys {
    char pad0[0x1691];
    u8 goody_idx;    // 0x1691
    i16 reset_flags; // 0x1692
};
struct AiAlertObj;

// TCS layout, from saga-pc AIPACKET
struct AiAlertPacket {
    char pad0[0xd4];
    struct AiAlertObj *nearest_opponent;         // 0xd4
    f32 nearest_opponent_metric;                 // 0xd8
    struct AiAlertObj *pending_nearest_opponent; // 0xdc
    f32 pending_nearest_metric;                  // 0xe0
    struct AiAlertObj *opponent;                 // 0xe4
    f32 opponent_metric;                         // 0xe8
    struct AiAlertObj *pending_opponent;         // 0xec
    f32 pending_opponent_metric;                 // 0xf0
    char padf4[0x1f0 - 0xf4];
    u32 : 11;
    u32 opponent_is_a_threat : 1;         // 0x1f0 bit 11
    u32 pending_opponent_is_a_threat : 1; // 0x1f0 bit 12
    u32 : 1;
    u32 draws_attention : 1; // 0x1f0 bit 14
    u32 : 2;
    u32 needs_line_of_sight : 1; // 0x1f0 bit 17
    u32 : 14;
};

struct AiAlertObj {
    struct AiAlertObj *owner;
    struct AiAlertPacket *ai;
    u8 gap8[0x54 - 0x8];

    struct {
        char pad0[4];
        u32 : 19;
        u32 untargetable : 1;
        u32 : 12;
        char pad8[0x24 - 8];

        struct {
            char pad0[0x13c];
            u32 flags;
        } *p;
    } *p54;

    u8 gap58[0x5c - 0x58];
    nuvec_s position;
    u8 gap68[0x80 - 0x68];
    nuvec_s collision_position;
    u8 gap8c[0x1f8 - 0x8c];
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 is_player : 1;
            u32 : 4;
            u32 is_character : 1;
            u32 : 19;
        };
    };

    u8 gap200[0x230 - 0x200];
    f32 view_distance;
    f32 hear_distance;
    f32 max_view_height;
    f32 min_view_height;
    f32 ai_visibility_extension;
    u8 gap244[0x259 - 0x244];
    u8 object_id;
    u8 gap25a[0x270 - 0x25a];
    u64 awareness;
    u8 gap278[0x9c5 - 0x278];
    u8 character_context;
    u8 pad9c6[0x1330 - 0x9c6];
    u64 seen_opponents;
    u64 excluded_opponents;
    struct AiAlertObj *alert_target;
    f32 alert_timer;
    u8 pad1348[0x1370 - 0x1348];
    u32 : 15;
    u32 made_noise : 1;
    u32 : 12;
    u32 players_only : 1;
    u32 : 2;
    u32 sees_hidden : 1;
    u32 : 2;
    u32 prefers_players : 1;
    u32 : 2;
    u32 cannot_be_seen : 1;
    u32 : 26;
    u8 pad1378[0x137c - 0x1378];
    u32 : 7;
    u32 shares_opponents : 1;
    u32 : 24;
    u8 pad1380[0x150c - 0x1380];
    i16 id;
    u8 pad150e[0x1512 - 0x150e];
    i16 portal_room;
    u8 pad1514[0x1548 - 0x1514];
    struct AiAlertObj *forced_opponent;
    u8 pad154c[0x1550 - 0x154c];
};

extern AiAlertObj *g_alertObjB;
extern f32 g_alertTimerB;
extern AiAlertObj *g_alertObjA;

struct AiSelectWorld {
    u8 gap0[0x29a0 - 0x0];

    struct {
        u32 f0;
        u32 f4;
        u64 line_of_sight[64];
    } *object_sys;

    u8 pad29a4[0x2aa8 - 0x29a4];
    u8 *rooms_visible_ptr;
};

#define AI_SELECT_WORLD ((AiSelectWorld *)WORLD)
extern nuvec_s g_unk009c5fc8;
extern f32 g_unk009c5ffc;

struct Unk443cf0Obj {
    u8 gap0[0x13d4 - 0x0];

    struct Mid {
        char pad0[0x24];

        struct {
            char pad0[0x14c];
            u32 f14c;
        } *p24;
    };
    struct Inner *p0;
    u8 pad1400[0x1450 - 0x1400];
    struct Mid *p54;
    u8 pad1454[0x1690 - 0x1454];
    u32 f1f8;
    u32 f1fc;
    u8 pad1698[0x16cc - 0x1698];
    f32 f234;
    u8 pad16d0[0x16f1 - 0x16d0];
    u8 f259;
    u8 pad16f2[0x16f4 - 0x16f2];
};

i32 FUN_00443cf0(Unk443cf0Obj *a, Unk443cf0Obj *b, f32 dist, u64 mask, f32 dx, f32 dz);
extern i32 (*g_unk009c5ff0)(AiAlertObj *object);
extern GameObject_s *player;
extern GameObject_s *player2;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;
extern i16 id_PENG_MINES;
extern f32 g_unk0093b0a4;
extern i32 nbaddies_can_see_players;
extern i32 g_unk009c5b54;
extern i32 g_unk009c5b4c;

// from lb1 legogame/gameai_unk.cpp
// Ages who is aware of whom and picks an opponent for every creature
// (saga-pc GameCreatureOpponentSelection).

// from lb1 legogame/gameai_unk.cpp
void Unk_004415e0(void) {
}
