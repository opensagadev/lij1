// gameapi/unk_0063b9b0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct GIZTURRET_s {
    u32 pad0[2];
    char name[0x10];                    // 0x08
    void *parts;                        // 0x18
    char *anim1c;                       // 0x1c, primary anim object (special at +4)
    char *anim20;                       // 0x20, secondary anim object
    nuvec_s position;                   // 0x24
    nuvec_s v30;                        // 0x30
    nuvec_s v3c;                        // 0x3c
    nuvec_s v48;                        // 0x48
    i32 pitch;                          // 0x54
    i32 i58;                            // 0x58
    i32 i5c;                            // 0x5c
    i32 yaw;                            // 0x60
    i32 i64;                            // 0x64
    i32 i68;                            // 0x68
    i32 i6c;                            // 0x6c
    i32 i70;                            // 0x70
    nuvec_s v74[4];                     // 0x74, muzzle offsets
    numtx_s mtxa4;                      // 0xa4, primary relative to secondary
    void *opponent;                     // 0xe4
    struct TurretCandidate *controller; // 0xe8
    f32 fec;                            // 0xec
    f32 ff0;                            // 0xf0
    f32 ff4;                            // 0xf4
    f32 fire_cooldown;                  // 0xf8
    f32 ffc;                            // 0xfc
    f32 f100;                           // 0x100
    f32 f104;                           // 0x104
    u32 flags108;                       // 0x108
    i16 s10c;                           // 0x10c
    u8 pad10e[0x110 - 0x10e];
    i16 s110;         // 0x110
    i16 s112;         // 0x112
    nuvec_s v114;     // 0x114
    f32 f120;         // 0x120
    i16 s124;         // 0x124, resolved in PostLoad when flags bit 8 is set
    i16 sfx126;       // 0x126
    i16 s128;         // 0x128
    i16 sfx12a;       // 0x12a
    i8 opponent_type; // 0x12c
    char b12d;        // 0x12d
    u8 b12e;          // 0x12e
    u8 b12f;          // 0x12f
    u8 b130;          // 0x130
    u8 shots;         // 0x131
    u8 fired;         // 0x132
    u8 pad133;
    i16 s134; // 0x134
    u8 pad136[0x138 - 0x136];
    i16 sfx138; // 0x138
    u16 b0 : 1;
    u16 active : 1;  // 0x13a bit 1
    u16 visible : 1; // 0x13a bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 b8 : 1;
    u16 b9 : 1;
    u16 b10 : 1;
    u16 b11 : 1;
    u16 b12 : 1;
    u16 b13 : 1;
} GIZTURRET_s;

typedef struct GIZTURRETSYS_s {
    GIZTURRET_s *turrets; // 0x00
    void *pool;           // 0x04
    u16 count;            // 0x08
    u16 max;              // 0x0a
    i8 opponent_cursor;   // 0x0c
} GIZTURRETSYS_s;

typedef struct GIZTURRETPROGRESS_s {
    u32 active[2];  // 0x00
    u32 visible[2]; // 0x08
    u32 a10[2];     // 0x10
    u32 a18[2];     // 0x18
    u32 a20[2];     // 0x20
    u32 a28[2];     // 0x28
    u8 shots[0x40]; // 0x30
} GIZTURRETPROGRESS;

void GameAnimSet_SetVisibility(void *parts, i32 visible);

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
struct GAMEANIMSET_s;

void Unk_lb1x0065fa80(numtx_s *m, i32 x, i32 y);

i32 GizTurrets_Load(void *world_ptr, void *sys_ptr);

void GizTurrets_PostLoad(void *world, void *sys_ptr);

void GizTurrets_AddLevelSfx(void *, void *system_ptr, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void GizTurret_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
        turret->active = active != 0;
        if (turret->active) {
            turret->b4 = 0;
            turret->b5 = 0;
            turret->fired = 0;
            turret->b12e = turret->b12f;
        }
    }
}

i32 GizTurret_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

void GizTurret_SetVisibility(GIZMO *gizmo, i32 visible);

nuvec_s *GizTurret_GetPos(GIZMO *gizmo);
struct numtx_s;
extern i32 g_unk00939f6c;

static f32 NuSinApprox(i32 angle);
extern char *g_unklb1x00ab364c;
struct nuhspecial_s;

i32 NuSpecialExistsFn(nuhspecial_s *sp);
struct nuvec_s;

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

char *GizTurret_FindTargetObject(void *unused, char *turret);

extern void *GameCam;

void GizTurret_CalculateInterceptVector(nuvec_s *origin, numtx_s *matrix, nuvec_s *target, nuvec_s *velocity, f32 speed,
                                        nuvec_s *intercept_out, nuvec_s *velocity_out, u32 fallback);

struct TurretPad {
    u8 pad0[4];
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
    u8 padc[0x2c - 0xc];
    f32 input_direction_z; // 0x2c
    f32 input_direction_x; // 0x30
};

struct TurretCandidateData {
    u32 pad0;
    u32 model_flags; // 0x04
};

struct TurretCandidate {
    u8 pad0[0x54];
    TurretCandidateData *data; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u32 b0_6 : 7; // 0x1fc
    u32 player_active : 1;
    u8 pad200[0x254 - 0x200];
    u8 model_draw_result; // 0x254
    u8 pad255[0x112c - 0x255];
    TurretPad *pad; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    void *rider; // 0x1158
};
struct BTWorld_s;
struct BoltTypeKw_s;
struct BoltObj_s;
struct BOLT_s;

struct TurretUpdateBoltType {
    u8 pad0[0x10];
    f32 speed; // 0x10
    u8 pad14[0x3c - 0x14];
    i32 spread; // 0x3c
};

struct TurretBolt {
    u8 pad0[0xf0];
    unsigned __int64 flags; // 0xf0
};

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
struct bolt_s;
struct nuvec_s;

bolt_s *Bolt_Add(BoltObj_s *owner, nuvec_s *position, numtx_s *matrix, i32 type_id, u32 hit_flags);

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

i32 NuSpecialGetOnScreenFn(nuhspecial_s *special);

void NuSpecialUpdate(nuhspecial_s *special);

f32 NuRandFloat(void);

f32 NuAtan2(f32 x, f32 y);

i32 NuAngAdd(i32 a, i32 b);

i32 qrand(void);

u16 SeekRot(u16 current, u16 target, f32 rate);

void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

i32 IsSfxLooping(i32 id);

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);
extern u32 g_unk0093312c;
extern f32 g_unklb1x00967a20;
extern u16 g_unklb1x00967ad0;
extern i32 MiniCutCam;
extern u16 temp_xrot;
extern u16 temp_yrot;
extern TurretCandidate *player;
extern TurretCandidate *player2;
extern i32 g_unklb1x00ac9ccc;

void GizTurrets_Update(void *context, void *system_ptr, f32 frame_time);

i32 GizTurrets_GetMaxGizmos(void *world_ptr);

void GizTurrets_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr);

char *GizTurret_GetGizmoName(GIZMO *gizmo);

i32 GizTurret_GetOutput(GIZMO *gizmo, i32 output, i32 b);

char *GizTurret_GetOutputName(GIZMO *gizmo, i32 output);

i32 GizTurret_GetNumOutputs(GIZMO *gizmo);

void *GizTurrets_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);

void GizTurrets_ClearProgress(void *world, void *progress_ptr);

#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

void GizTurrets_StoreProgress(void *world_ptr, void *data, void *progress_ptr);

struct Unklb1x_661_d60Obj {
    Unklb1x_661_d60Obj *next;
    char pad4[0x20];
    char *data;
};

struct Unklb1x_661_d60Set {
    char pad0[0x24];
    Unklb1x_661_d60Obj *objects;
};

struct Unklb1x_661_d60Pad {
    void *bound_pad;
};

struct Unklb1x_661_d60Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x112c - 0x200];
    Unklb1x_661_d60Pad *pad;
};

extern "C" i32 FUN_005a0050(void);

void GameCam_Judder(void *camera, f32 amount, i32 axis, nuvec_s *source);

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *a, f32 *b, f32 *c, i32 d, i32 e, i32 f);

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);

void Hint_SetComplete(i32 id);

void NewBuzz(nupad_s *pad, f32 duration, i32 a);
extern nuvec_s g_unk009334b0;
extern i32 g_unklb1x00960d98;
extern Unklb1x_661_d60Player *Player[];

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage) {
    f32 judder;
    Unklb1x_661_d60Obj *object;
    nuvec_s centre;
    nuvec_s position;
    nuvec_s direction;
    char *t = (char *)turret;
    if ((*(u16 *)(t + 0x13a) & 2) == 0) {
        return 1;
    }
    if (damage != 0 && (i8)t[0x12e] > 0) {
        if (damage == -1) {
            t[0x12e] = 0;
        } else {
            t[0x12e] = (u8)(t[0x12e] - (u8)damage);
        }
    } else {
        return 0;
    }
    if ((i8)t[0x12e] <= 0) {
        t[0x12e] = 0;
        judder = FUN_005a0050() < 0x8000 ? 0.4f : -0.4f;
        GameCam_Judder(GameCam, judder, 2, NULL);
        NewRumbleAllPlayers(1.0f, 0.0f, 0, 0);
        if (*(u32 *)(t + 0x108) & 0x2000) {
            *(u16 *)(t + 0x13a) |= 0x10;
        } else {
            *(u16 *)(t + 0x13a) |= 0x20;
            GameAnimSet_SetVisibility(*(void **)(t + 0x18), 0);
            Unklb1x_661_d60Set *set = *(Unklb1x_661_d60Set **)(t + 0x18);
            if (set != NULL) {
                for (object = set->objects; object != NULL; object = object->next) {
                    if (object->data[1] == 3) {
                        NuSpecialSetVisibility((char *)object + 4, 1);
                    }
                }
            }
        }
        if (*(i16 *)(t + 0x124) != -1) {
            GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, *(i16 *)(t + 0x124),
                                  NuSpecialGetDrawPos((nuhspecial_s *)(*(char **)(t + 0x1c) + 4)));
        }
        centre = *(nuvec_s *)(t + 0x24);
        GameAnimSet_GetCentreAndRadius((GAMEANIMSET_s *)(*(void **)(t + 0x18)), &centre, NULL, 0, 2, 1, 1);
        if (*(u16 *)(t + 0x138) != 0xffff) {
            GameAudio_PlaySfxById(*(i16 *)(t + 0x138), &centre, 0, 0);
        }
        if (*(u16 *)(t + 0x10c) != 0 && ((*(u16 *)(t + 0x13a) & 0x400) == 0 || (*(u32 *)(t + 0x108) & 0x40000) != 0)) {
            NuVecAdd(&position, &centre, (nuvec_s *)(t + 0x114));
            NuVecRotateX(&direction, &g_unk009334b0, *(u16 *)(t + 0x110));
            NuVecRotateY(&direction, &direction, *(u16 *)(t + 0x112));
            AddPickups(*(u16 *)(t + 0x10c), 0, 0, 0, &position, &direction, 2.0f, -1, *(f32 *)(t + 0x120), 2000000.0f, NULL, 1, 0);
            *(u16 *)(t + 0x13a) |= 0x400;
        }
        if ((*(u32 *)(t + 0x108) & 0x4000) && !(*(u32 *)(t + 0x108) & 0x10) && g_unklb1x00960d98 != -1) {
            Hint_SetComplete(g_unklb1x00960d98);
        }
    } else if (player != -1 && (Player[player]->flags & 0x80) != 0) {
        NewBuzz((nupad_s *)Player[player]->pad->bound_pad, 0.1f, 0);
    }
    return 1;
}

struct TurretTargetSet {
    i32 pad0;
    i32 count; // 0x04
    i32 pad8;
    GIZMO *gizmos; // 0x0c
};

struct TurretTargetBoltType {
    u8 pad0[0x58];
    unsigned __int64 flags; // 0x58
    u8 pad60[0x64 - 0x60];
    f32 near_distance; // 0x64
    f32 mid_distance;  // 0x68
    u16 near_angle;    // 0x6c
    u16 mid_angle;     // 0x6e
    u16 far_angle;     // 0x70
};

struct TurretTargetObject {
    u8 pad0[0x1150];
    GIZMO *collision_target; // 0x1150
};
struct BTWorld_s;
struct BoltTypeKw_s;

extern nuvec_s v001;

struct BoltHitPad {
    nupad_s *bound_pad;
};

struct BoltHitOwner {
    u8 pad0[0x1fc];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player_index; // 0x24c
    u8 pad24d[0x112c - 0x24d];
    BoltHitPad *pad; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    i32 f1158; // 0x1158
};

struct BoltHitBolt {
    u8 pad0[4];
    BoltHitOwner *owner; // 0x04
    u8 pad8[0x88 - 8];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0xf0 - 0xb8];
    unsigned __int64 flags; // 0xf0
    u8 padf8[0x100 - 0xf8];
    u16 platform_id; // 0x100
    u8 pad102;
    u8 type_id; // 0x103
    u8 pad104[0x120 - 0x104];
    nuvec_s normal; // 0x120
};

struct BoltHitBoltType {
    u8 pad0[0x3a];
    u8 damage; // 0x3a
};
struct bolt_s;

void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

void GameCam_HitJudder(void);

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

i32 GizTurrets_BoltHitPlat(void *world, void *system_ptr, BOLT_s *bolt_in, u8 *hit_flags) {
    BoltHitBolt *bolt = (BoltHitBolt *)bolt_in;
    GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_ptr;
    if (system != 0) {
        GIZTURRET_s *turret = system->turrets;
        for (i32 index = 0; index < system->count; ++index, ++turret) {
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || !turret->b9) {
                continue;
            }
            Unklb1x_661_d60Set *set = (Unklb1x_661_d60Set *)turret->parts;
            for (Unklb1x_661_d60Obj *object = set->objects; object != 0; object = object->next) {
                if (*(u16 *)(object->data + 2) == bolt->platform_id) {
                    BoltHitBoltType *type = (BoltHitBoltType *)BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
                    i32 damage;
                    if (turret->flags108 & 0x100000) {
                        damage = 0;
                    } else if ((turret->flags108 & 0x80000) && !(bolt->flags & 0x400000000ui64)) {
                        damage = 0;
                    } else if (bolt->owner != 0 && (turret->flags108 & 0x10000) && bolt->owner->f1158 == 0) {
                        damage = 0;
                    } else if (bolt->owner != 0 && (turret->flags108 & 0x20000) && !(bolt->owner->flags1fc & 0x80)) {
                        damage = 0;
                    } else {
                        damage = type->damage;
                    }
                    if (GizTurrets_Hit(world, turret, &bolt->position, bolt->owner != 0 ? bolt->owner->player_index : -1, damage) != 0) {
                        if (bolt->owner != 0 && (bolt->owner->flags1fc & 0x80)) {
                            NewRumble(bolt->owner->pad->bound_pad, 0.4f, 0);
                            GameCam_HitJudder();
                            return 1;
                        }
                    } else {
                        Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &bolt->normal, 0);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

GIZMO *GizTurrets_GetBestBoltTarget(TurretTargetSet *set, f32 *output_distance, nuvec_s *output_position, nuvec_s *output_velocity,
                                    TurretTargetObject *object, nuvec_s *origin, nuvec_s *direction, f32 radius, f32 range_squared,
                                    i32 directional, i32 planar, i32 bolt_id) {
    TurretTargetBoltType *type = (TurretTargetBoltType *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    nuvec_s *previous_position = 0;
    nuvec_s *best_position = 0;
    GIZMO *gizmo;
    GIZTURRET_s *turret;
    nuvec_s *position;
    GIZMO *best;
    GIZMO *previous;
    f32 best_distance;
    nuvec_s direction_copy;
    nuvec_s delta;
    nuvec_s minimum;
    nuvec_s maximum;
    f32 distance;
    f32 dot;
    u16 target_angle;
    i32 index;
    if (set != 0 && type != 0) {
        best_distance = 1000000000.0f;
        best = 0;
        previous = 0;
        direction_copy = *direction;
        minimum.x = origin->x - radius;
        minimum.z = origin->z - radius;
        maximum.x = origin->x + radius;
        maximum.z = origin->z + radius;
        if (directional != 0 && (type->flags & 0x20000) != 0) {
            direction_copy.y = 0.0f;
            NuVecNorm(&direction_copy, &direction_copy);
        }
        gizmo = set->gizmos;
        for (index = 0; index < set->count; ++index, ++gizmo) {
            turret = (GIZTURRET_s *)gizmo->object;
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || turret->anim1c == 0 || (turret->flags108 & 0x280000)) {
                continue;
            }
            position = NuSpecialGetDrawPos((nuhspecial_s *)(turret->anim1c + 4));
            if (position == 0) {
                continue;
            }
            if (position->x < minimum.x || position->x > maximum.x || position->z < minimum.z || position->z > maximum.z) {
                continue;
            }
            if (planar == 0) {
                distance = NuVecDistSqr(position, origin, &delta);
            } else {
                distance = NuVecXZDistSqr(position, origin, &delta);
            }
            if (!(distance < range_squared)) {
                continue;
            }
            if (directional == 0) {
                NuVecRotateY(&direction_copy, &v001, NuAtan2D(position->x - origin->x, position->z - origin->z));
            }
            if ((type->flags & 0x20000) != 0) {
                delta.y = 0.0f;
            }
            NuVecNorm(&delta, &delta);
            dot = NuVecDot(&delta, &direction_copy);
            if (distance < type->near_distance && directional != 0) {
                target_angle = type->near_angle;
            } else if (type->mid_distance > distance) {
                target_angle = type->mid_angle;
            } else {
                target_angle = type->far_angle;
            }
            if (!(dot > NuSinApprox(target_angle + 0x4000)) || !(distance < best_distance)) {
                continue;
            }
            if (object != 0 && gizmo == object->collision_target) {
                previous = gizmo;
                previous_position = position;
            } else {
                best_distance = distance;
                best = gizmo;
                best_position = position;
            }
        }
        if (best != 0) {
            *output_position = *best_position;
            *output_distance = best_distance;
            output_velocity->x = 0.0f;
            output_velocity->y = 0.0f;
            output_velocity->z = 0.0f;
            return best;
        }
        if (previous != 0) {
            *output_position = *previous_position;
            *output_distance = 1000000000.0f;
            output_velocity->x = 0.0f;
            output_velocity->y = 0.0f;
            output_velocity->z = 0.0f;
            return previous;
        }
    }
    return 0;
}

struct BoltHitObject {
    u8 pad0[0x80];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x112c - 0x8c];
    BoltHitPad *pad; // 0x112c
};

struct GizTurretBoltSys {
    u8 pad0[0xc];
    void (*stop_targeting)(void *object, nuvec_s *points, i32 a); // 0x0c
};

extern GizTurretBoltSys *BoltSys;
struct BTWorld_s;
struct bolt_s;
struct BoltTypeKw_s;

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);

f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);

i32 GizTurrets_BoltHit(void *world, GIZTURRETSYS_s *system, BoltHitObject *object, nuvec_s *points, i32 point_count, f32 radius,
                       nuvec_s *minimum, nuvec_s *maximum, BoltHitBolt *bolt, i32 hit_type, u8 *hit_flags) {
    GIZTURRET_s *turret;
    GIZTURRET_s *best = 0;
    nuvec_s *centre;
    nuvec_s normal;
    f32 turret_radius;
    f32 distance;
    f32 best_distance = 1000000000.0f;
    i32 index;
    i32 point;
    i32 damage;
    if (system != 0) {
        turret = system->turrets;
        for (index = 0; index < system->count; ++index, ++turret) {
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || turret->anim1c == 0 || turret->b9) {
                continue;
            }
            turret_radius = NuSpecialGetOriginRadius((nuhspecial_s *)(turret->anim1c + 4));
            centre = NuSpecialGetDrawPos((nuhspecial_s *)(turret->anim1c + 4));
            if (maximum->x < centre->x - turret_radius) {
                continue;
            }
            if (minimum->x > centre->x + turret_radius) {
                continue;
            }
            if (maximum->z < centre->z - turret_radius) {
                continue;
            }
            if (minimum->z > centre->z + turret_radius) {
                continue;
            }
            if (maximum->y < centre->y - turret_radius) {
                continue;
            }
            if (minimum->y > centre->y + turret_radius) {
                continue;
            }
            for (point = point_count - 1; point >= 0; --point) {
                if (SphereSphereOverlap(centre, turret_radius, &points[point], radius) != 0) {
                    distance = NuVecDistSqr(object != 0 ? &object->collision_position : &points[point], centre, 0);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best = turret;
                    }
                    break;
                }
            }
        }
    }
    if (best != 0) {
        if (best->flags108 & 0x100000) {
            damage = 0;
        } else if ((best->flags108 & 0x80000) && !(bolt->flags & 0x400000000ui64)) {
            damage = 0;
        } else if (hit_type == 2 || hit_type == 7) {
            damage = -1;
        } else {
            damage = 1;
            if (bolt != 0) {
                damage = ((BoltHitBoltType *)BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD))->damage;
                if (Cheats_CheckFlags(2) && (bolt->flags & 3)) {
                    damage *= 2;
                }
            }
        }
        BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
        if (GizTurrets_Hit(world, best, &bolt->position, bolt->owner != 0 ? bolt->owner->player_index : -1, damage) != 0) {
            if (object != 0) {
                NewRumble(object->pad->bound_pad, 0.4f, 0);
                GameCam_HitJudder();
            }
        } else {
            NuVecSub(&normal, &best->position, &bolt->position);
            NuVecNorm(&normal, &normal);
            Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
        }
        if (BoltSys->stop_targeting != 0) {
            BoltSys->stop_targeting(object, points, 1);
        }
        return 1;
    }
    return 0;
}

typedef struct GIZMOSYS_s GIZMOSYS;

void GizTurrets_Draw(void *world, void *sys, f32 dt);

void GizTurrets_Reset(void *world, void *sys, void *progress);

void *GizTurrets_ReserveBufferSpace(void *world);

i32 turret_gizmotype_id = -1;

ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id) {
    static char *name = "GizTurret";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZTURRETPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizTurrets_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizTurrets_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizTurrets_Update;
    addtype.fns.draw_fn = GizTurrets_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizTurret_GetGizmoName;
    addtype.fns.get_output_fn = GizTurret_GetOutput;
    addtype.fns.get_output_name_fn = GizTurret_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizTurret_GetNumOutputs;
    addtype.fns.activate_fn = GizTurret_Activate;
    addtype.fns.activate_rev_fn = GizTurret_ActivateRev;
    addtype.fns.set_visibility_fn = GizTurret_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizTurret_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = GizTurrets_BoltHitPlat;
    addtype.fns.get_best_bolt_target_fn = (void *)GizTurrets_GetBestBoltTarget;
    addtype.fns.bolt_hit_fn = (void *)GizTurrets_BoltHit;
    addtype.fns.allocate_progress_data_fn = GizTurrets_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizTurrets_ClearProgress;
    addtype.fns.store_progress_fn = GizTurrets_StoreProgress;
    addtype.fns.reset_fn = GizTurrets_Reset;
    addtype.fns.reserve_buffer_space_fn = GizTurrets_ReserveBufferSpace;
    addtype.fns.load_fn = GizTurrets_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizTurrets_PostLoad;
    addtype.fns.add_level_sfx_fn = GizTurrets_AddLevelSfx;
    turret_gizmotype_id = type_id;
    return &addtype;
}
