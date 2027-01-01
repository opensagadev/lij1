// gameapi/area_unk.cpp: ported from lb1.

#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>

typedef struct nugscn_s NUGSCN;

#include "lb1/legogame/leveldata_unk.h"

struct PART_s {
    u32 pad0[0x100 / 4];
    f32 f100; // 0x100
    u8 pad104[0x21a - 0x104];
    u8 b21a; // 0x21a
    u8 pad21b[0x22c - 0x21b];
    f32 f22c;
};
struct nupad_s;

struct AreaCharInfoView {
    u8 pad000[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x236 - 0x140];
    i8 b236; // 0x236
};

struct AreaCharDataView {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    AreaCharInfoView *p24; // 0x24
};

struct AreaPadView {
    nupad_s *pad0;
};

struct AreaDeflectView {
    u8 pad00[0x14];
    u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
    u8 pad000[0x54];
    AreaCharDataView *p54; // 0x54
    u8 pad058[0x80 - 0x58];
    nuvec_s v80; // 0x80
    u8 pad08c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[4];
    u64 collide_mask; // 0x1e8
    u8 pad1f0[8];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc
        u8 b1fc;
    };

    f32 f200; // 0x200
    u8 pad204[4];
    f32 f208; // 0x208
    u8 pad20c[0x24c - 0x20c];
    char b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 b9db; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    AreaPadView *p112c; // 0x112c
    u8 gap1130[0x1138 - 0x1130];
    struct GameObject_s *target1150;
    u8 pad113c[0x1144 - 0x113c];
    AreaDeflectView *p1144; // 0x1144
    u8 pad1148[0x11cc - 0x1148];
    f32 f11cc; // 0x11cc
    u8 plb1x_ad1_1d0[0x1321 - 0x11d0];
    u8 shield_hitpoints; // 0x1321
    u8 pad1322[0x140c - 0x1322];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u8 pad1414[0x142c - 0x1414];
    u32 invulnerable_except; // 0x142c
    u8 pad1430[0x1534 - 0x1430];
    f32 f1534; // 0x1534
    u8 pad1538[0x154c - 0x1538];
    f32 flicker_time; // 0x154c
    u8 pad1550[0x15c7 - 0x1550];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x1648 - 0x15c8];
};

struct EXPLOSION {
    union {
        struct {
            i32 field_0x00;
            i32 field_0x04;
        };

        u64 hit_mask; // collide_mask bits already hit
    };

    GameObject_s *object;
    nuvec_s position;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    i32 field_0x24;
    i32 field_0x28;
    u16 field_0x2c;
    u16 field_0x2e;
    u16 field_0x30;
    u8 field_0x32;
    u8 field_0x33;
    u8 field_0x34;
    u8 pad35[3];
};

#include <string.h>
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nutrig.h"

struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x84]; // 0x80
    variptr_u giz_buffer;   // 0x104
    variptr_u giz_end;      // 0x108
    u8 pad10c[0x12c - 0x10c];
    LEVELDATA *current_level; // 0x12c
    u8 pad130[0x13c - 0x130];
    void *part_debris_sys; // 0x13c
    void *current_gscn;    // 0x140
    u8 pad144[0x2aac - 0x144];
    i32 page_pp;   // 0x2aac
    i32 page_part; // 0x2ab0
};

struct Unklb1x_5f6_eb0Player {
    void *pad;
};

struct Unklb1x_5f6_eb0Inner {
    char pad0[0x112c];
    Unklb1x_5f6_eb0Player *player;
};

struct Unklb1x_5f6_eb0Obj {
    char pad0[8];
    Unklb1x_5f6_eb0Inner *inner;
    char pad0c[0x24 - 0xc];
    u32 flags;
};

typedef struct bolt_s BOLT;

extern "C" i32 qrand(void);

struct ExplOwner5db710 {
    char pad0[0x1fc];
    u32 flags_1fc;
};

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
extern "C" i32 part_debris_count;

struct Unklb1x005f7b30View {
    char pad0[0x2ae0];
    i32 page;
};

// from saga-pc legoapi/parts.c
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position) {
    i32 effect;

    if (sys == NULL || index < 0 || index >= part_debris_count) {
        return;
    }
    effect = sys->entries[index].id;
    if (effect == -1) {
        return;
    }
    AddFiniteShotPART(effect, position, 1);
}

extern nuvec_s g_unk0099d6fc;
extern f32 g_unk00935338;
extern "C" void KillPart(PART_s *part, i32 reason);
extern f32 brickimpactwait;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

// from lb1 gameapi/unk_005f7790.cpp
extern "C" void PartImpact_Brick(PART_s *part) {
    f32 t = NuVecMagSqr(&g_unk0099d6fc);
    nuvec_s *v80;
    if (t > 0.0f) {
        part->f22c = part->f22c + 1.0;
        if (g_unk00935338 < part->f22c) {
            KillPart(part, 0);
        }
    }
    v80 = (nuvec_s *)((char *)part + 0x80);
    if (NuVecMagSqr(v80) < t) {
        NuVecAdd(v80, &g_unk0099d6fc, v80);
    }
    if (brickimpactwait <= 0.0f) {
        f32 m = NuVecMag(v80);
        if (m > 0.0f) {
            if (m > 1.0f) {
                m = 1.0f;
            }
            GameAudio_PlaySfxAndSetVolume(0x46, (nuvec_s *)((char *)part + 0x30), NuSinApprox(0x4000 - (i32)((1.0f - m) * -16384.0)));
            brickimpactwait = 0.1f;
        }
    }
}

extern "C" void PartStop_Flickerer(PART_s *part) {
    part->f100 = 5.0f;
    if ((part->b21a & 1) != 0) {
        part->f100 = 2.5f;
    } else if ((part->b21a & 2) != 0) {
        part->f100 = 10.0f;
    }
}
struct nuhspecial_s;

extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern i32 MAXPARTS;

struct Part8380 {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0xd4 - 0x8c];
    void *owner; // 0xd4
    char padd8[0x10c - 0xd8];
    u32 flags10c; // 0x10c
    char pad110[0x148 - 0x110];
    u8 flags148;
    char pad149[7];
    char special150[0x250 - 0x150];
};

extern "C" Part8380 *Part;
extern u32 PickupFlickerFrame;

extern "C" i32 PartDraw_Flickerer(PART_s *part) {
    i32 result = 1;
    if (part->f100 > 0.0f && PickupFlickerFrame % 6 >= 3) {
        u8 b = part->b21a;
        if (b & 0x40) {
            if (((Part8380 *)part)->flags148 & 2) {
                result = 0;
            }
        } else {
            f32 limit = 2.0f;
            if (b & 1) {
                limit = 1.0f;
            } else if (b & 2) {
                limit = 4.0f;
            }
            if (part->f100 < limit) {
                result = 0;
            }
        }
    }
    return result;
}

extern "C" i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared, f32 *distance_squared);

extern "C" Part8380 *FUN_005dbd90(void *owner, nuvec_s *position, f32 radius, u32 flags, f32 range) {
    f32 radius_squared = radius * radius;
    Part8380 *nearest = 0;
    Part8380 *part = Part;
    f32 nearest_distance = range > 0.0f ? range : 100.0f;
    f32 distance;
    i32 i;
    for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) == 0 || part->owner == owner || (part->flags10c & flags) != flags) {
            continue;
        }
        if (range > 0.0f) {
            distance = NuVecDistSqr(&part->position, position, 0);
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest = part;
            }
        } else {
            f32 speed = NuVecMag(&part->velocity);
            if (speed != 0.0f) {
                nuvec_s direction;
                f32 reciprocal = 1.0f / speed;
                f32 half_speed;
                f32 limit;
                NuVecScale(&direction, &part->velocity, reciprocal);
                half_speed = speed * 0.5;
                distance = NuVecDistSqr(&part->position, position, 0);
                limit = half_speed * half_speed;
                if (distance < limit && LineIntersectSphere(&part->position, &direction, position, radius_squared, 0)) {
                    nearest_distance = distance;
                    nearest = part;
                }
            }
        }
    }
    return nearest;
}

extern "C" nuvec_s v010;
static i32 g_unk009353e0 = 30;
extern i16 temp_zrot;
extern i16 temp_xrot;
extern "C" f32 AreaPickupScale;
extern f32 AreaPickupGravity;

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

void MakePartVector(nuvec_s *out, nuvec_s *normal, f32 scale) {
    if (normal != 0) {
        i32 spread;
        u16 z_random;
        u16 x_random;
        FindAnglesZX(normal, 0, 0);
        *out = v010;
        spread = g_unk009353e0 * 2 + 1;
        z_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((g_unk009353e0 << 16) / 360));
        x_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((g_unk009353e0 << 16) / 360));
        NuVecRotateZ(out, out, (u16)(z_random + temp_zrot));
        NuVecRotateX(out, out, (u16)(x_random + temp_xrot));
        NuVecScale(out, out, scale);
    } else {
        f64 random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        out->x = (f32)(random + random - 1.0);
        if (AreaPickupGravity == 0.0f) {
            out->y = 0.0f;
        } else {
            out->y = (f64)qrand() * (1.0f / 65535.0f) + 1.0;
        }
        random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        out->z = (f32)(random + random - 1.0);
        NuVecScale(out, out, AreaPickupScale);
    }
}

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;
    void (*fn[5])(struct bolt_s *);
    u8 pad58[0x60 - 0x58];
    unsigned __int64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
extern WORLDINFO_s *WORLD;

// from lb1 gameapi/unk_005f7790.cpp
extern f32 g_unk009c31e0;
extern u16 g_unk009c3214;
extern f32 g_unk009c3314;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;

Part8380 *FUN_005dc0c0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                       i32 bolt_id) {
    GameObject_s *object = object_;
    Part8380 *previous = 0;
    nuvec_s aim = *direction;
    nuvec_s delta;
    nuvec_s minimum;
    nuvec_s maximum;
    BoltTypeKw_s *bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    Part8380 *part = (Part8380 *)Part;
    Part8380 *best = 0;
    f32 nearest_distance = range_squared;
    f32 distance;
    f32 dot;
    u16 angle;
    i32 i;
    minimum.x = position->x - radius;
    minimum.z = position->z - radius;
    maximum.x = position->x + radius;
    maximum.z = position->z + radius;
    if (directional != 0) {
        aim = *direction;
        if ((bolt->flags & 0x20000) != 0) {
            aim.y = 0.0f;
            NuVecNorm(&aim, &aim);
        }
    }
    for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) == 0 || ((part->flags10c & 0x8000000) == 0 && (part->flags10c & 0xa) != 0xa)) {
            continue;
        }
        if (part->position.x < minimum.x || part->position.x > maximum.x || part->position.z < minimum.z || part->position.z > maximum.z) {
            continue;
        }
        distance = NuVecDistSqr(&part->position, position, &delta);
        if (!(distance < range_squared)) {
            continue;
        }
        if (directional == 0) {
            NuVecRotateY(&aim, &v001, NuAtan2D(part->position.x - position->x, part->position.z - position->z));
        }
        if ((bolt->flags & 0x20000) != 0) {
            delta.y = 0.0f;
        }
        NuVecNorm(&delta, &delta);
        dot = NuVecDot(&delta, &aim);
        if (distance < g_unk009c31e0 && directional != 0) {
            angle = g_unk009c3214;
        } else if (distance < g_unk009c3314) {
            angle = g_unk009c30ec;
        } else {
            angle = g_unk009c30f0;
        }
        if (!(dot > NuCosApprox(angle)) || !(distance < nearest_distance)) {
            continue;
        }
        if (part == (Part8380 *)object->target1150) {
            previous = part;
        } else {
            nearest_distance = distance;
            best = part;
        }
    }
    if (best == 0 && previous != 0) {
        best = previous;
    }
    return best;
}

struct BoltTypeTargetView {
    u8 pad0[0x60 - 0x0];
    u64 flags58; // 0x60
    u8 pad68[0x6c - 0x68];
    f32 near_dist;  // 0x6c
    f32 mid_dist;   // 0x70
    u16 near_angle; // 0x74
    u16 mid_angle;  // 0x76
    u16 far_angle;  // 0x78
    u8 pad7a[0x80 - 0x7a];
};

struct TargeterView {
    u8 pad0[0x1138 - 0x0];
    Part8380 *collision_target; // 0x1138
};

Part8380 *FindPartBySpecial(nuhspecial_s *special) {
    if (special == 0) {
        return 0;
    }
    Part8380 *p = Part;
    for (i32 i = 0; i < MAXPARTS; i++, p++) {
        if ((p->flags148 & 1) && NuSpecialCompare((nuhspecial_s *)p->special150, special) != 0) {
            return p;
        }
    }
    return 0;
}

struct KpMtx {
    f32 m[16];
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

struct KpGameChar {
    void *make_layer_list; // 0x00
    u32 pad04[(0xbc - 4) / 4];
    f32 fbc; // 0xbc
    u8 padc0[0xf4 - 0xc0];
    u32 flags144; // 0xf4
    u32 pad0f8;
    u32 flags14c; // 0xfc
    u32 pad100[(0x164 - 0x150) / 4];
    i32 layer_mask_dead; // 0x114
};

struct KpCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad08[(0x24 - 8) / 4];
    KpGameChar *gc; // 0x24
};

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

struct KpObj {
    u32 pad0[2];
    u32 packet[(0x50 - 8) / 4];
    KpModel *model; // 0x50
    KpCharData *cd; // 0x54
    u32 pad58[(0x68 - 0x58) / 4];
    f32 vx, vy, vz; // 0x70
    u32 pad74[(0xb8 - 0x74) / 4];
    KpMtx world; // 0xb8
    u32 pad0f8[(0x530 - 0xf8) / 4];
    u32 light_data[1]; // 0x530
    u32 pad534[(0x9d8 - 0x534) / 4];
    u16 pad9d8;
    u8 pad9da[0x9db - 0x9da];
    i8 b9db; // 0x9db
    u8 pad9dc[0x1258 - 0x9dc];
    f32 rvx, rvy, rvz; // 0x1260
    u8 pad1264[0x14e8 - 0x1264];
    u32 layers1584; // 0x14e8
};

extern "C" {}

typedef struct AREAFIXUP {
    char *name;
    AREADATA **area;
} AREAFIXUP;

struct AreaExtraModel {
    i16 *model_list; // 0x0
    i32 type;        // 0x4
    i16 *extra_id;   // 0x8
};

struct AreaGCDataView {
    u8 pad0[0x1a0 - 0x0];
    i8 movement_type; // 0x1a0
    u8 pad1a1[0x1b5 - 0x1a1];
};

typedef struct AreaModelEntry {
    i16 id;
    u8 flag;
    u8 attr;
} AreaModelEntry;

typedef struct SUPERCOUNTER {
    u8 pad0[0x210 - 0x0];
} SUPERCOUNTER;

struct AreaConfigView {
    char dir[0x40];  // 0x00
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60
    u32 flags;       // 0x7c
    u8 index;        // 0x80
    u8 level_count;  // 0x81
    u8 pad82[0x83 - 0x82];
    u8 super_counter_count;   // 0x83
    void *super_counters;     // 0x84
    u16 challenge_trial_time; // 0x88
    u8 pad8a[0x8c - 0x8a];
    i16 area_music; // 0x8c
    u8 pad8e[0x94 - 0x8e];
    i32 story_coins; // 0x94
    u8 pad98[0x9b - 0x98];
    u8 alternative_count; // 0x9b
    void *alternatives;   // 0x9c
    u8 pada0[0xa8 - 0xa0];
    f32 icon_scale; // 0xa8
};

#define AreaList ((AreaConfigView *)ADataList)

struct AreaLevelLoad {
    i16 level;  // 0x0
    i16 first;  // 0x2
    i16 second; // 0x4
    u8 story : 1;
    u8 freeplay : 1;
};

struct AreaAlternative {
    i16 character;
    i16 alternative;
};

struct AreaMissionData {
    i16 find_character;
};

struct AreaMissionSys {
    u32 pad0;
    AreaMissionData *mission; // 0x4
    u8 pad8[0x1f - 8];
    u8 party_count; // 0x1f
    i16 party[1];   // 0x20
};

struct GIZAIMESSAGE_s {
    u8 pad0[0x2c];
    i8 output_values[8]; // 0x2c
    i8 output_count;     // 0x34
    u8 pad35;
    u16 flags; // 0x36
};

struct AreaBuildUpSave {
    u8 true_hero_complete[2]; // 0x0
    u8 pad2[0xc - 2];
};

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
    i16 model_id;                        // 0x0
    i16 count;                           // 0x2
} APICHARACTERMODELLIST;

struct AreaViewlb1x_5fc_bd0 {
    char pad0[0x7a];
    u8 req7a;
    char pad7b[0xbc - 0x7b];
};

struct AreaSaveViewlb1x_5fc_bd0 {
    char pad0[2];
    u8 f2;
    char pad3[9];
};

struct AreaPosViewlb1x_5fc_4d0 {
    char pad0[8];
    i16 s8;
    i16 sa;
    i16 sc;
    i16 se;
    i16 s10;
    i16 s12;
    char pad14[0xdc - 0x14];
    i32 fdc;
};

struct AreaEntViewlb1x_5fc_4d0 {
    char pad0[0x60];
    i16 s60[1];
    char pad62[0x85 - 0x62];
    u8 b85;
    char pad86[0xbc - 0x86];
};

struct AreaWorldInnerlb1x_5fc_4d0 {
    char pad0[0xab];
    i8 bab;
};

struct AreaWorld5fc4d0 {
    char pad0[0x120];
    i32 f120;
    char pad124[8];
    AreaWorldInnerlb1x_5fc_4d0 *p12c;
};

struct AreaMenuViewlb1x_5fc_600 {
    char pad0[8];
    i16 s8;
    i16 sa;
    u16 sc;
    u16 se;
    char pad10[0x34 - 0x10];
    i32 f34;
    i32 f38;
    char pad3c[0x64 - 0x3c];
    i32 f64;
    i32 f68;
};

struct MENU_s {
    char pad0[8];
    i16 selected_column; // 0x08
    i16 selected_row;    // 0x0a
    i16 first_column;    // 0x0c
    i16 first_row;       // 0x0e
    i16 last_column;     // 0x10
    char pad12[0x90 - 0x12];
    f32 f90;
    f32 x; // 0x94
    f32 y; // 0x98
    f32 f9c;
    f32 col_step; // 0xa0
    f32 row_step; // 0xa4
};

struct AreaDrawlb1x_5fc_730 {
    char pad0[0x40];
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60
    u32 flags;       // 0x7c
    char pad80[4];
    u8 index;       // 0x84
    u8 level_count; // 0x85
    char pad86[9];
    i8 area_no; // 0x8f
};

struct AreaMarklb1x_5fc_730 {
    u8 b0, b1, b2, b3;
    u32 pad4[2];
};
