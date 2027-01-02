// gameapi/unk_005dae00.cpp: ported from lb1.

#include <new>
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

f32 Unk_InlineUser_005dadd0(i32 angle) {
    return NuCosApprox(angle);
}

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
    u8 pad000[0xf0];
    u32 flagsf0; // 0xf0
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

struct GameObject_s { // size 0x15b0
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
    u8 pad258[0x9c5 - 0x258];
    i8 b9c5; // 0x9c5
    u8 pad9c6[0x1114 - 0x9c6];
    AreaPadView *p1114; // 0x1114
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c;
    u8 pad1130[0x1198 - 0x1130];
    f32 f1198; // 0x1198
    u8 pad119c[0x129d - 0x119c];
    u8 shield_hitpoints; // 0x129d
    u8 pad129e[0x1370 - 0x129e];
    u32 flags1370; // 0x1370

    union {
        struct {
            u8 pad1374[3];
            u8 b1377;
        };

        u32 flags1374;
    }; // 0x1377

    u8 pad1378[0x1390 - 0x1378];
    u32 invulnerable_except; // 0x1390
    u8 pad1394[0x1498 - 0x1394];
    f32 f1498; // 0x1498
    u8 pad149c[0x14b0 - 0x149c];
    f32 flicker_time; // 0x14b0
    u8 pad14b4[0x1523 - 0x14b4];
    i8 current_hp; // 0x1523
    u8 pad1524[0x15b0 - 0x1524];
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

extern i32 i_explosion;

i32 ObjHitObj_Flags(GameObject_s *object);

#include <string.h>
extern EXPLOSION Explosions[8];

// from saga-pc legoapi/explosions.cpp
void ResetExplosions(void) {
    memset(Explosions, 0, sizeof(Explosions));
    i_explosion = 0;
}

extern EXPLOSION Explosions[8];
extern "C" i32 qrand(void);

// from lb1 gameapi/area_unk.cpp
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags) {
    EXPLOSION *explosion = &Explosions[i_explosion];
    explosion->position = *position;
    explosion->field_0x18 = radius;
    explosion->field_0x1c = 0;
    explosion->field_0x20 = strength;
    explosion->object = object;
    explosion->field_0x00 = 0;
    explosion->field_0x04 = 0;
    explosion->field_0x2c = qrand();
    explosion->field_0x2e = effect;
    explosion->field_0x24 = flags;
    explosion->field_0x28 = ObjHitObj_Flags(object);
    explosion->field_0x30 = 0;
    explosion->field_0x32 = 1;
    explosion->field_0x33 = 0xff;
    if (++i_explosion == 8) {
        i_explosion = 0;
    }
    return explosion;
}

struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x84]; // 0x80
    variptr_u giz_buffer;   // 0x104
    variptr_u giz_end;      // 0x108
    u8 pad10c[0x12c - 0x10c];
    LEVELDATA *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    struct APIDEBRISSYS_s *debris_sys;
    void *part_debris_sys; // 0x13c
    void *current_gscn;    // 0x140
    u8 pad144[0x2aac - 0x144];
    i32 page_pp;   // 0x2aac
    i32 page_part; // 0x2ab0
};

void DrawExplosions(void) {
}

struct Unk5daee0Player {
    void *pad;
};

struct Unk5daee0Inner {
    char pad0[0x1114];
    Unk5daee0Player *player;
};

struct Unk5daee0Obj {
    char pad0[8];
    Unk5daee0Inner *inner;
    char pad0c[0x24 - 0xc];
    u32 flags;
};

extern "C" void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

extern "C" void GameCam_HitJudder(void);

static void FUN_005daee0(Unk5daee0Obj *o) {
    if (o->flags & 0x40) {
        NewRumbleAllPlayers(0.5f, 0.1f, 0, 0);
        GameCam_HitJudder();
    } else if (o->inner != 0) {
        NewBuzz((nupad_s *)o->inner->player->pad, 0.1f, 0);
    }
}

extern "C" f32 FRAMETIME;
extern CHARCONTEXTINFO_s *CInfo;
extern "C" i32 HIGHGAMEOBJECT;
extern "C" GameObject_s *Obj;
extern "C" GameObject_s *Player[8];
extern "C" i32 Arcade;
static f32 g_unk00935284 = 2.0f;
struct APIDEBRISSYS_s;
struct BoltTypeKw_s;
struct BTWorld_s;

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
extern "C" WORLDINFO_s *WORLD;
struct BoltObj_s;
struct BOLT_s;

typedef struct bolt_s BOLT;
struct BoltPart_s;

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

extern "C" i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation);

extern "C" void NewRumble(nupad_s *pad, float strength, i32);

extern "C" i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b,
                                         float y_radius_b);

extern "C" f32 NuFsqrt(f32 f);

extern "C" i32 qrand(void);

i32 Arcade_GetMode(u32 *flags);

void Arcade_PlayerKilled(i32 player_index, i32 extra);

void Arcade_PadLight(i32 p);

void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage, BOLT_s *bolt);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
struct Objlb1x005dfb50;

i32 CannotKill(Objlb1x005dfb50 *obj);

i32 Player_HasInvincibility(GameObject_s *object);

i32 GizmoBlowUp_Hit(BoltObj_s *owner, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

BoltPart_s *Bolt_HitParts(BOLT *bolt, nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum, f32 radius, i32 reason);

void UpdateExplosion_Generic(EXPLOSION *explosion) {
    f32 progress;
    f32 radius;
    f32 inverse;
    f64 vertical_offset;
    f32 squared;
    f32 normalized;
    u16 angle;
    u32 hit_flags;
    i32 i;
    i32 count;
    i32 hit_character = 0;
    i32 damage;
    i32 vulnerable;
    u32 hit_type;
    nuvec_s position;
    nuvec_s maximum;
    nuvec_s minimum;
    nuvec_s points[3];
    GameObject_s *target;
    GameObject_s *object;
    GameObject_s *source;
    BOLT bolt;
    f32 x;
    f32 z;
    progress = explosion->field_0x1c / explosion->field_0x20;
    radius = explosion->field_0x18 * progress;
    angle = explosion->field_0x2c;
    if ((explosion->field_0x24 & 0x10) != 0) {
        vertical_offset = (f64)progress * (f64)0.1f;
        for (i = 0; i < 5; ++i) {
            count = ParticlesPerSecond(40.0f, FRAMETIME);
            f32 centre_x = explosion->position.x;
            f32 centre_y = explosion->position.y;
            f32 centre_z = explosion->position.z;
            f64 rim_x = radius * NuSinApprox(angle) + centre_x;
            f64 rim_z = radius * NuSinApprox(angle + 0x4000);
            rim_z += centre_z;
            position.x = rim_x;
            position.y = vertical_offset + centre_y;
            position.z = rim_z;
            AddGameDebrisRot(*(APIDEBRISSYS_s **)((u8 *)WORLD + 0x138), (i16)explosion->field_0x2e, &position, count, 0, 0);
            angle += 0x3333;
        }
    }
    minimum.x = explosion->position.x - radius;
    minimum.z = explosion->position.z - radius;
    maximum.x = radius + explosion->position.x;
    maximum.z = radius + explosion->position.z;
    minimum.y = explosion->position.y - radius;
    maximum.y = radius + explosion->position.y;
    if ((explosion->field_0x24 & 0x100) == 0) {
        target = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
            object = target;
            if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 || object->b257 != 0) {
                continue;
            }
            if ((CInfo[target->b9c5].flags & 0x8000) != 0 || (CInfo[target->b9c5].flags & 0x20000000) != 0) {
                continue;
            }
            if ((object->p54->p24->flagsf0 & 0x8000) != 0) {
                continue;
            }
            if ((explosion->field_0x24 & 0x80) != 0 && (object->p54->model_flags & 0x10) != 0) {
                continue;
            }
            if ((explosion->field_0x24 & 0x4000) != 0 && object->b24c != -1) {
                continue;
            }
            if ((explosion->field_0x24 & 8) == 0 && ((object->collide_mask & explosion->hit_mask) != 0 || explosion->object == target)) {
                continue;
            }
            if (object->collision_min.x > maximum.x || object->collision_max.x < minimum.x || object->collision_min.y > maximum.y ||
                object->collision_max.y < minimum.y || object->collision_min.z > maximum.z || object->collision_max.z < minimum.z) {
                continue;
            }
            if (!SphereSphereOverlapScaleY(&object->v80, object->radius, object->height, &explosion->position, radius, radius)) {
                continue;
            }
            if ((explosion->field_0x24 & 8) != 0) {
                x = object->v80.x - explosion->position.x;
                z = object->v80.z - explosion->position.z;
                if (x == 0.0f && z == 0.0f) {
                    x = qrand() * (1.0f / 65535.0f) - 0.5;
                    z = qrand() * (1.0f / 65535.0f) - 0.5;
                }
                squared = x * x + z * z;
                inverse = 1.0f / NuFsqrt(squared);
                normalized = x * inverse;
                object->f200 = normalized * g_unk00935284;
                normalized = z * inverse;
                object->f208 = normalized * g_unk00935284;
            }
            if (hit_character || (explosion->field_0x24 & 1) == 0) {
                continue;
            }
            if ((object->collide_mask & explosion->hit_mask) != 0 || target == explosion->object || target->f1498 > 0.0f ||
                ((target->b1377 & 1) != 0 && (target->invulnerable_except & 0x200) == 0)) {
                continue;
            }
            if (object->b24c != -1 && !(target->flicker_time <= 0.0f) && (explosion->field_0x24 & 0x2000) == 0) {
                continue;
            }
            if (explosion->object != 0 && (Arcade_GetMode(0) != 0 || (explosion->field_0x24 & 0x10010) == 0) &&
                (object->b24c != -1 || explosion->object->b24c == -1) &&
                (object->b24c == -1 || (explosion->object->b24c != -1 && target->f1198 != 1.0f)) &&
                ((explosion->object->flags1f8 ^ object->flags1f8) & 1) == 0) {
                continue;
            }
            explosion->hit_mask |= object->collide_mask;
            vulnerable = 1;
            if ((f64)target->f1198 >= (f64)0.99f) {
                ObjHitShield(explosion->object, target, target->shield_hitpoints, 0);
                if ((explosion->field_0x24 & 0x20) == 0) {
                    vulnerable = 0;
                }
            }
            if (vulnerable && !CannotKill((Objlb1x005dfb50 *)target)) {
                if ((object->b1fc & 0x80) != 0 && Player_HasInvincibility(target)) {
                    damage = 0;
                } else if ((explosion->field_0x24 & 0x800) != 0 && (target->flags1370 & 0x20000000) == 0) {
                    damage = -1;
                } else if ((explosion->field_0x24 & 0x20) != 0 && (target->flags1370 & 0x20000000) == 0 && target->current_hp > 0) {
                    damage = -1;
                } else {
                    damage = explosion->field_0x32;
                }
                source = explosion->object;
                if (source == 0) {
                    if (explosion->field_0x33 == 0) {
                        source = Player[0];
                    } else if (explosion->field_0x33 == 1) {
                        source = Player[1];
                    }
                }
                hit_flags = explosion->field_0x28 | 0x200;
                if (source != 0) {
                    hit_flags |= ObjHitObj_Flags(source);
                }
                if ((explosion->field_0x24 & 0x200) != 0) {
                    hit_flags |= 0x4000;
                }
                if (ObjHitObj(source, target, damage, hit_flags, 0, 1) == 2) {
                    if (source != 0) {
                        NewRumble(source->p1114->pad0, 0.5f, 0);
                    }
                    ++explosion->field_0x30;
                    if ((explosion->field_0x24 & 0x200) != 0 && (explosion->field_0x33 == 0 || explosion->field_0x33 == 1) && Arcade != 0) {
                        if (object->b24c == 0 || object->b24c == 1) {
                            Arcade_PlayerKilled(object->b24c == 0, 0);
                        } else if (object->b24c == -1) {
                            Arcade_PadLight((i8)explosion->field_0x33);
                        }
                    }
                }
                FUN_005daee0((Unk5daee0Obj *)explosion);
            }
            hit_character = 1;
        }
    }
    if (!hit_character && (explosion->field_0x24 & 2) != 0) {
        if ((explosion->field_0x24 & 0x10) != 0) {
            hit_type = 3;
        } else if ((explosion->field_0x24 & 0x100) != 0) {
            hit_type = 7;
        } else if ((explosion->field_0x24 & 0x200) != 0) {
            hit_type = 8;
        } else {
            hit_type = (explosion->field_0x24 & 0x8000) != 0 ? 9 : 2;
        }
        if (GizmoBlowUp_Hit((BoltObj_s *)explosion->object, &explosion->position, 1, radius, &minimum, &maximum, 0, hit_type, 0)) {
            FUN_005daee0((Unk5daee0Obj *)explosion);
            return;
        }
    }
    if (!((explosion->field_0x24 & 0x100) == 0 && (explosion->field_0x24 & 4) != 0)) {
        return;
    }
    bolt.owner = (BoltObj_s *)explosion->object;
    bolt.active = 0;
    bolt.flags = 0x200;
    points[1] = explosion->position;
    bolt.position = explosion->position;
    bolt.type_id = 1;
    bolt.type = BoltType_FindByID(1, (BTWorld_s *)WORLD);
    if (Bolt_HitParts(&bolt, points, &minimum, &maximum, radius, 0) != 0) {
        FUN_005daee0((Unk5daee0Obj *)explosion);
    }
}

struct ExplOwner5db710 {
    char pad0[0x1fc];
    u32 flags_1fc;
};

void UpdateExplosions(void) {
    i32 i;
    EXPLOSION *explosion = Explosions;
    f32 time;
    for (i = 0; i < 8; ++i, ++explosion) {
        if (explosion->field_0x1c < explosion->field_0x20) {
            time = FRAMETIME + explosion->field_0x1c;
            explosion->field_0x1c = time;
            if (explosion->field_0x1c >= explosion->field_0x20) {
                explosion->field_0x1c = explosion->field_0x20;
            } else {
                if (explosion->object != 0 && (((ExplOwner5db710 *)explosion->object)->flags_1fc & 1) == 0) {
                    explosion->object = 0;
                }
                UpdateExplosion_Generic(explosion);
            }
        }
    }
}

struct Unklb1x005f7b30View {
    char pad0[0x2ae0];
    i32 page;
};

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
    i8 b9c5; // 0x9db
    u8 pad9dc[0x1258 - 0x9dc];
    f32 rvx, rvy, rvz; // 0x1260
    u8 pad1264[0x14e8 - 0x1264];
    u32 layers1584; // 0x14e8
};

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
