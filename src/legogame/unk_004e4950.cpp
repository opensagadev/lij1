// legogame/unk_004e4950.cpp: ported from lb1.
#include <new>
#include "nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/gameapi_types.h"
i32 g_unk00918c64 = 60;
i32 g_unk00918c68 = 5;
i32 g_unk00918c6c = 30;
i32 g_unk00918c70 = 30;
f32 g_unk00918c74 = 1.0f;
f32 g_unk00918c78[18] = {0.0f, 0.35f, 0.08f, 0.0f, 0.26f, 0.0f, 1.5f, 0.0f, 0.35f, 0.0f, 1.5f, 0.0f, 0.135f, 0.16f, 1.0f};

SAGA_DEFINE_VUVEC_CONSTANTS()

extern char g_Unk_009c475c_bytes[2];

f32 Unk_InlineUser_004e4830(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_004e48f0(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/unk_004e26d0.cpp
void Unk_ClearShort_004e4940(void) {
    (*(i16 *)g_Unk_009c475c_bytes) = 0;
}

void Unk_Shift_004e4950(void) {
    g_Unk_009c475c_bytes[0] = g_Unk_009c475c_bytes[1];
    g_Unk_009c475c_bytes[1] = 0;
}

struct PLAYERITEMTYPE_s {
    char name[0x20];      // 0x00
    char bolt_type[0x10]; // 0x20
    u64 flags;            // 0x30
    u8 pad38[0x40 - 0x38];
    f32 lifetime;           // 0x40
    nuvec_s special_offset; // 0x44
    u8 pad50[0xbc - 0x50];
    i16 level_object; // 0xbc
    u8 padbe[0xe0 - 0xbe];
    i16 sfx_smash;  // 0xe0
    i16 sfx_update; // 0xe2
    u8 pade4[0x100 - 0xe4];
    i16 gdeb_kill[3]; // 0x100
    i16 pdeb_kill[3]; // 0x106
};

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x9099e8, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};

i32 ObjHitObj_Flags(GameObject_s *object);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

struct AiAlertObj;

struct Unk_004e4b40_Info {
    u8 pad0[0x30];
    u64 flags; // 0x30
};

struct Unk_004e4b40_Obj {
    u8 pad0[0x30];
    u8 pos[0xd4 - 0x30]; // 0x30
    AiAlertObj *alert;   // 0xd4
    u8 padd8[0x148 - 0xd8];
    u32 f148; // 0x148
    u8 pad14c[0x210 - 0x14c];
    i32 platform_id; // 0x210
    u8 pad214[0x21a - 0x214];
    u8 f21a; // 0x21a
    u8 pad21b[0x230 - 0x21b];
    u32 item_blowup[5];      // 0x230
    Unk_004e4b40_Info *info; // 0x244
};

void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos);

struct Unk_004e4b40_Type {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct Unk_004e4b40_Blowup {
    u8 pad0[0xa4];
    u32 flags; // 0xa4
    u8 pada8[0xb0 - 0xa8];
    Unk_004e4b40_Type *type; // 0xb0
};

GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
extern i32 g_unk00909924;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
extern void *g_unk00acc0bc;
void PlayerItem_ReleaseBlowup(nuvec_s *pos, u32 flag);

extern LEVELDATA_s *g_unk009c3950;

// from lb1 legogame/unk_004e26d0.cpp
void FUN_004e4b40(Unk_004e4b40_Obj *obj) {
    if (obj == NULL) {
        return;
    }
    Unk_004e4b40_Info *info = obj->info;
    AiAlertObj *alert = obj->alert;
    if ((obj->f21a & 8) != 0) {
        if (alert != NULL) {
            AlertSurroundingCreatures((GameObject_s *)alert, (nuvec_s *)obj->pos);
        }
        if (info != NULL) {
            if (obj->platform_id != -1) {
                Unk_004e4b40_Blowup *blowup = (Unk_004e4b40_Blowup *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD, obj->platform_id);
                if (blowup != NULL) {
                    i32 blowable = (g_unk00909924 != 0 && (blowup->flags & 0x42)) || (g_unk00909924 == 0 && (blowup->flags & 2));
                    if ((blowable && (info->flags & 0x800000)) ||
                        (!(g_unk00909924 != 0 && (blowup->flags & 0x42)) && (blowup->type->flags & 0x8080) && (info->flags & 2))) {
                        GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, -1, 0, NULL, 0);
                    }
                }
            }
            if ((*(void (*(*))(Unk_004e4b40_Info *, Unk_004e4b40_Obj *, AiAlertObj *)) & g_unk00acc0bc) != NULL) {
                (*(void (*(*))(Unk_004e4b40_Info *, Unk_004e4b40_Obj *, AiAlertObj *)) & g_unk00acc0bc)(info, obj, alert);
            }
        }
    }
    PlayerItem_ReleaseBlowup((nuvec_s *)obj->item_blowup, 1);
    obj->f148 &= ~1;
    if (WORLD->current_level == g_unk009c3950 && info != NULL && (info->flags & 0x20000) != 0) {
        obj->f148 |= 1;
    }
}

extern struct LEVELDATA_s *TITLES_LDATA;
extern "C" i32 NuStrICmp(const char *a, const char *b);

struct PlayerItemType_004e58c0 {
    u8 pad0[0x8];
    char *name; // 0x8
};

struct GameObject_004e58c0 {
    u8 pad0[0xb08];
    PlayerItemType_004e58c0 *item; // 0xb08
};

i32 FUN_004e58c0(GameObject_004e58c0 *object) {
    if (WORLD->current_level == TITLES_LDATA && object != NULL && object->item != NULL &&
        NuStrICmp(object->item->name, "diamond_p_up") == 0) {
        return 1;
    }
    return 0;
}

__int64 PlayerItems_GetField64(char *p);
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position, nuvec_s *momentum, nuvec_s *delta, i32 count, f32 duration,
                                       numtx_s *emitter, numtx_s *particle, u16 priority, i8 flags);
#define DEBRIS_FX(off) (*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + (off)))
extern i32 g_unk009439c4;
extern f32 FRAMETIME;
extern i32 g_unk009439c8;
extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i16 a, i16 b, numtx_s *c);
extern i32 g_unk009439cc;
extern i32 g_unk00963230;
extern i32 g_unk009439d0;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 g_unk009439d4;
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

#define DEBRIS_FX(off) (*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + (off)))

void FUN_004a44e0(GameObject_s *object, nuvec_s *position, f32 radius);

// from lb1 batman/unk_004e26d0.cpp
void FUN_004e4970(PLAYERITEMTYPE_s *desc, PART_s *target, GameObject_s *owner) {
    if (desc != NULL && target != NULL) {
        i32 i;
        for (i = 0; i < 3; i++) {
            u16 e = (u16)desc->gdeb_kill[i];
            i32 handle = -1;
            if (e != 0xffff) {
                AddFiniteShotDebrisEffect(&handle, (i16)e, &target->pos, 1);
            }
            e = (u16)desc->pdeb_kill[i];
            if (e != 0xffff) {
                AddFiniteShotPART((i16)e, &target->pos, 1);
            }
        }
        u16 s = (u16)desc->sfx_smash;
        if (s != 0xffff) {
            GameAudio_PlaySfxById((i16)s, &target->pos, 0, 0);
        } else if ((desc->flags & 0x100) == 0) {
            GameAudio_PlaySfx(0x47, &target->pos, 0, 0);
        }
        if ((u16)desc->level_object == 0x7e) {
            FUN_004a44e0(owner, &target->pos, 2.0f);
            return;
        }
        if ((desc->flags & 0x1000) != 0) {
            i32 flags = 0;
            if ((u16)desc->level_object == 0x6f) {
                if (owner != NULL) {
                    flags = 0x200;
                    if ((owner->flags1fc & 0x80) && Cheat_IsOn(&g_unk009099e8[CHEAT_SUPERTHERMALDETONATOR])) {
                        flags = 0x1200;
                    }
                } else {
                    flags = 0x200;
                }
            }
            if (owner != NULL) {
                flags |= ObjHitObj_Flags(owner);
            }
            u8 *r = (u8 *)Detonate(&target->pos, flags, 0.5f);
            if (r != NULL && owner != NULL) {
                u8 c = (u8)owner->b24c;
                if (c == 0 || c == 1) {
                    r[0x33] = c;
                }
            }
        }
    }
}

// from lb1 batman/unk_004e26d0.cpp
void FUN_004e4cc0(GameObject_s *owner, numtx_s *src, PLAYERITEMTYPE_s *hit, f32 scale) {
    numtx_s m;
    if (hit == NULL || src == NULL) {
        return;
    }
    u64 fl = hit->flags;
    if ((fl & 0x80) != 0) {
        if (!(scale > 0.0f)) {
            return;
        }
        m = *src;
        NuMtxPreTranslate(&m, &hit->special_offset);
        if (owner != NULL) {
            if ((PlayerItems_GetField64((char *)owner) & 0x80) != 0) {
                AddVariableShotDebrisEffectTimed5(((APIDEBRISSYS_s *)WORLD->p138)->entries[164].effect, (nuvec_s *)&m.m30, &owner->velocity,
                                                  NULL, g_unk00918c64, FRAMETIME, NULL, NULL, 0, 0);
                AddVariableShotDebrisEffectTimed5(((APIDEBRISSYS_s *)WORLD->p138)->entries[165].effect, (nuvec_s *)&m.m30, &owner->velocity,
                                                  NULL, g_unk00918c68, FRAMETIME, NULL, NULL, 0, 0);
            }
        } else {
            AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[164].effect, (nuvec_s *)&m.m30, g_unk00918c64,
                                              FRAMETIME, 0, 0, 0);
            AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[165].effect, (nuvec_s *)&m.m30, g_unk00918c68,
                                              FRAMETIME, 0, 0, 0);
        }
        AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[166].effect, (nuvec_s *)&m.m30, g_unk00918c6c, FRAMETIME,
                                          0, 0, 0);
        return;
    }
    u16 type = (u16)hit->level_object;
    if (type == 0x80) {
        if (!(scale > 0.0f) || !(scale < 1e9)) {
            return;
        }
        m = *src;
        NuMtxPreTranslate(&m, &hit->special_offset);
        if (owner != NULL) {
            if (scale > 2.0f) {
                AddVariableShotDebrisEffectTimed5(((APIDEBRISSYS_s *)WORLD->p138)->entries[164].effect, (nuvec_s *)&m.m30, &owner->velocity,
                                                  NULL, g_unk00918c64, FRAMETIME, NULL, NULL, 0, 0);
                AddVariableShotDebrisEffectTimed5(((APIDEBRISSYS_s *)WORLD->p138)->entries[165].effect, (nuvec_s *)&m.m30, &owner->velocity,
                                                  NULL, g_unk00918c68, FRAMETIME, NULL, NULL, 0, 0);
            } else {
                AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[166].effect, (nuvec_s *)&m.m30, g_unk00918c6c,
                                                  FRAMETIME, 0, 0, 0);
            }
        } else {
            if (scale > 2.0f) {
                AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[164].effect, (nuvec_s *)&m.m30, g_unk00918c64,
                                                  FRAMETIME, 0, 0, 0);
                AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[165].effect, (nuvec_s *)&m.m30, g_unk00918c68,
                                                  FRAMETIME, 0, 0, 0);
            } else {
                AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[166].effect, (nuvec_s *)&m.m30, g_unk00918c6c,
                                                  FRAMETIME, 0, 0, 0);
            }
        }
        return;
    }
    if (type == 0x7e) {
        m = *src;
        NuMtxPreTranslate(&m, &hit->special_offset);
        if (g_unk00918c70 == 0) {
            return;
        }
        AddVariableShotDebrisEffectTimed1(((APIDEBRISSYS_s *)WORLD->p138)->entries[152].effect, (nuvec_s *)&m.m30, g_unk00918c70, FRAMETIME,
                                          0, 0, 0);
        return;
    }
    if ((fl & 0x4000000000ULL) == 0) {
        return;
    }
    if (hit->gdeb_kill[0] == -1) {
        return;
    }
    i32 n = ParticlesPerSecond(g_unk00918c74, FRAMETIME);
    m = *src;
    NuMtxPreTranslate(&m, &hit->special_offset);
    AddVariableShotDebrisEffect(hit->gdeb_kill[0], (nuvec_s *)&m.m30, n, 0, 0);
}

struct GameObject_s;
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;
extern "C" i32 MAXPARTS;
extern i32 g_playeritem_lb1x_960_550;
extern i16 id_MONKEY;
extern struct LEVELDATA_s *TITLES_LDATA;
extern "C" i32 NuStrICmp(const char *a, const char *b);

struct HudIcon_004e5740 {
    u8 pad0[0x28];
    f32 alpha; // 0x28
};

extern GameObject_s *g_unk009c9c38[4];
extern HudIcon_004e5740 *g_unk009c9c48[4];
extern "C" PART_s *Part;

i32 FUN_004e5740(GameObject_s *object, GameObject_s *target) {
    if (WORLD->current_level == TITLES_LDATA && object != NULL && object->current_item != NULL) {
        if (NuStrICmp(object->current_item->type->name, "diamond_p_up") != 0) {
            return 0;
        }
        for (i32 i = 0; i < 4; i++) {
            if (g_unk009c9c48[i]->alpha == 1.0f && g_unk009c9c38[i] == target) {
                GameObject_s *other = object == player ? player2 : player;
                if (other != NULL && other->b9db == g_playeritem_lb1x_960_550 && other->b9d9 == 2 && other->force_target == target) {
                    return 1;
                }
                for (i32 k = 0; k < MAXPARTS; k++) {
                    if ((Part[k].flags148 & 1) != 0 && *(GameObject_s **)((u8 *)&Part[k] + 0xd8) == g_unk009c9c38[i] &&
                        target == *(GameObject_s **)((u8 *)&Part[k] + 0xd8)) {
                        return 1;
                    }
                }
                return 0;
            }
        }
        return 1;
    }
    if (object != NULL && (PlayerItems_GetAllCarriedItemFlags(object) & 0x100) != 0 && target->type15b0 != id_MONKEY) {
        return 1;
    }
    return 0;
}

extern "C" GameObject_s *Obj;
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
extern "C" f32 NuFmin(f32 a, f32 b);
u32 FUN_005d6ac0(i32 index);
void Unk_005d68d0(Unk5f3600Set *set, f32 *position, f32 radius, u32 color);
void FUN_0060cd40(f32 *position, f32 radius);
void FUN_004b76b0(GameObject_s *object, GameObject_s *thrower);
void KillPart(PART_s *part, i32 unk);
void Hint_SetComplete(i32 id);

struct PartItemView {
    u8 pad0[0x214];
    i16 s214; // 0x214
    u8 pad216[0x230 - 0x216];
    u32 blowup_id; // 0x230
    u8 pad234[0x23c - 0x234];
    u8 b23c; // 0x23c
};

struct GizmoBlowupFlagsView { // size 0x128
    u8 pad0[0x11f];
    u8 pad11f : 5;
    u8 hidden : 1; // 0x11f bit 5
    u8 pad120[0x128 - 0x120];
};

void PlayerItem_Update(GameObject_s *object, PLAYERITEM_s *item, numtx_s *matrix, PLAYERITEMTYPE_s *type, f32 time, PART_s *part,
                       i32 index) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    nuvec_s delta;
    if (type == NULL) {
        return;
    }
    if (matrix != NULL && type->sfx_update != -1 && (time > 0.0f || type->lifetime == 0.0f)) {
        GameAudio_PlaySfxById(type->sfx_update, (nuvec_s *)&matrix->m30, 0, 0);
    }
    if ((type->flags & 0x2000000) != 0) {
        g_Unk_009c475c_bytes[1]++;
        return;
    }
    if ((type->flags & 0x80) != 0) {
        f32 timer = part != NULL && part->f100 > 0.0f ? NuFmin(part->f100, time) : time;
        f32 scale;
        if (timer < 2.0f) {
            scale = NuCosApprox((i32)(timer * 0.5 * 16384.0 + 49152.0));
        } else {
            scale = 1.0f;
        }
        if (object != NULL && item != NULL) {
            if ((item->flags & 4) == 0 && item->state != 0) {
                i32 locator = *((i8 *)object->p54->p24 + 0x190);
                if (locator != -1 && object->p50->locator_present[locator] != 0) {
                    Unk_005d68d0(world->f5324, &((numtx_s *)object->locator_mtx)[locator].m30, scale, FUN_005d6ac0((object - Obj) % 4));
                } else {
                    Unk_005d68d0(world->f5324, &object->v80.x, scale, FUN_005d6ac0((object - Obj) % 4));
                }
                return;
            }
            item->flags &= ~4;
        } else if (matrix != NULL) {
            FUN_0060cd40(&matrix->m30, 1.0f);
            if (item != NULL && (item->flags & 4) != 0) {
                item->flags &= ~4;
                return;
            }
            Unk_005d68d0(world->f5324, &matrix->m30, scale, FUN_005d6ac0(index % 4));
        }
        return;
    }
    if ((type->flags & 0x100) != 0) {
        if (part != NULL) {
            GameObject_s *recipient = part->recipient;
            if (recipient != NULL && ((PartItemView *)part)->b23c == 1) {
                ((PartItemView *)part)->s214 = 0;
                if (recipient->type15b0 == id_MONKEY) {
                    f32 distance = NuVecXZDistSqr(&part->pos, &recipient->v80, &delta);
                    f32 reach = recipient->radius + part->collision_radius + 0.25;
                    if (distance < reach * reach) {
                        FUN_004b76b0(recipient, part->objd4);
                        Hint_SetComplete(0x398);
                        KillPart(part, 0);
                    }
                }
            }
        }
        return;
    }
    if (part != NULL && WORLD->current_level == TITLES_LDATA && NuStrICmp(type->name, "diamond_p_up") == 0) {
        for (i32 i = 0; i < 4; i++) {
            GameObject_s *recipient;
            if (g_unk009c9c48[i]->alpha == 1.0f && (recipient = part->recipient) != NULL && recipient == g_unk009c9c38[i]) {
                if (NuVecXZDistSqr(&part->pos, &recipient->v80, &delta) < 4.0f) {
                    g_unk009c9c48[i]->alpha = 2.0f;
                    i32 blowup = (((PartItemView *)part)->blowup_id >> 10) & 0x3ff;
                    if (blowup != -1) {
                        GizmoBlowupFlagsView *view = (GizmoBlowupFlagsView *)WORLD->gizmo_blowups + blowup;
                        view->hidden = 0;
                        KillPart(part, 0);
                    }
                }
                return;
            }
        }
    }
}
