// gameapi/gizmoblowups_unk.cpp: ported from lb1.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/gameapi/gameapi_types.h"
i32 g_unk00934598 = 60;

void GizmoBlowUp_PlaySfx(struct GIZMOBLOWUP_s *, struct nuvec_s *);

void (*g_unk009346b0)(GIZMOBLOWUP_s *blowup, nuvec_s *position) = GizmoBlowUp_PlaySfx;

extern "C" void PlatOnOff(i32 id, i32 on);

struct GIZMOBLOWUPTYPE_s {
    nuhspecial_s emit_specials[4]; // 0x00
    nuhspecial_s animated_special; // 0x30
    nuhspecial_s decal_special;    // 0x3c
    nuhspecial_s shadow_special;   // 0x48
    nuhspecial_s burst_special;    // 0x54
    u8 pad60[0x78 - 0x60];
    f32 f78;                   // 0x78
    u32 animation_flags;       // 0x7c
    i32 effect_flags;          // 0x80
    f32 f84;                   // 0x84
    f32 animation_start_frame; // 0x88
    f32 animation_end_frame;   // 0x8c
    f32 animation_base_frame;  // 0x90
    f32 f94;                   // 0x94
    f32 f98;                   // 0x98
    f32 f9c;                   // 0x9c
    u8 pada0[0xa4 - 0xa0];
    i16 particle_types[9];          // 0xa4
    u16 count;                      // 0xb6
    u8 anti_node_data[0xdc - 0xb8]; // 0xb8
    char name[0x20];                // 0xdc
    u8 bfc;                         // 0xfc
    u8 bfd;                         // 0xfd
    u8 bfe;                         // 0xfe
    i8 bff;                         // 0xff
    u8 b100;                        // 0x100
    u8 pad101[0x102 - 0x101];
    i16 sfx0; // 0x102
    i16 sfx1; // 0x104
    i8 b106;  // 0x106
    u8 pad107[0x10c - 0x107];
};

typedef struct NUINSTANIM_UNK_s {
    u8 pad0[0x40];
    f32 tfactor; // 0x40
    f32 tfirst;  // 0x44
    u8 pad48[0x4c - 0x48];
    f32 ltime;         // 0x4c
    u32 playing : 1;   // 0x50
    u32 bits1 : 2;     // 0x50 bits 1-2
    u32 repeating : 1; // 0x50 bit 3
    f32 fparam1;       // 0x54
    u8 pad58[0x5c - 0x58];
    u16 anim_ix; // 0x5c
} NUINSTANIM_UNK;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

typedef struct UNK005d2350_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 blowup_sfx; // 0xec
} UNK005d2350;

UNK005d2350 *Unk005d2350(i32 id);

void Blowup_Reset(GIZMOBLOWUP_s *blowup);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern i32 g_unk0093994c; // default explosion debris type, -1 = none
struct APIDEBRISSYS_s;
struct nuvec_s;

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern f32 g_unklb1x009ca98c;

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

f32 GizmoBlowup_SetAutoSetReflectY(GIZMOBLOWUP_s *blowup, nuvec_s *position) {
    if (blowup == NULL) {
        return 0.0f;
    }
    if (blowup->platform_id) {
        PlatOnOff(blowup->platform_id, 0);
    }
    f32 ground = GameShadow(NULL, position, g_unklb1x009ca98c, -1);
    if (blowup->platform_id) {
        PlatOnOff(blowup->platform_id, 1);
    }
    if (ground != 2000000.0) {
        return ground - 0.0f;
    }
    return 0.0f;
}

struct Unk5d9560Buf {
    char d[0x128];
};

// from lb1 gameapi/gizmoblowups_unk.cpp
void SwapUnk5d9560(Unk5d9560Buf *a, Unk5d9560Buf *b) {
    Unk5d9560Buf tmp = *a;
    *a = *b;
    *b = tmp;
}

struct Unk5d9580Buf {
    u8 pad0[0x128 - 0x0];
};

struct Unk5d95e0Obj {
    u8 pad0[0x12c - 0x0];

    struct {
        char pad[0xf0];
        u16 f0;
    } *p12c;

    u8 pad130[0x51b4 - 0x130];
    i32 n51b4;
    i32 n51b8;
    char *p51bc;
    Unk5d9580Buf *arr51c0;
    u8 pad51c4[0x51e8 - 0x51c4];
    i32 n51e8;
};

struct Unk5d95e0Elem {
    u8 pad0[0xb0 - 0x0];
    char *key;
    u8 padb4[0x128 - 0xb4];
};

// from lb1 gameapi/gizmoblowups_unk.cpp
void Unk5d95e0_SortByKey(Unk5d95e0Obj *obj) {
    i32 i;
    i32 k = 0;
    char *key = obj->p51bc;
    for (i = 0; i < obj->n51b4; i++) {
        for (i = 0; i < obj->p12c->f0 + obj->n51e8; i++, key += 0x10c) {
            for (; k < obj->n51b8; k++) {
                Unk5d95e0Elem *e = (Unk5d95e0Elem *)obj->arr51c0 + k;
                if (e->key != key) {
                    Unk5d95e0Elem *f = e + 1;
                    Unk5d95e0Elem *end = (Unk5d95e0Elem *)obj->arr51c0 + obj->n51b8;
                    for (;; f++) {
                        if (f == end) {
                            goto done;
                        }
                        if (f->key == key) {
                            break;
                        }
                    }
                    Unk5d9580Buf tmp = *(Unk5d9580Buf *)e;
                    *(Unk5d9580Buf *)e = *(Unk5d9580Buf *)f;
                    *(Unk5d9580Buf *)f = tmp;
                }
            }
        done:;
        }
        key += 0x10c;
    }
}

void BlowupObjEmit_Stop(void *part) {
}

typedef struct UNK005EE1A0_s {
    u8 gap0[0x30 - 0x0];
    u64 flags;
    u8 gap38[0xe0 - 0x38];
    i16 blowup_sfx;
    u8 pade2[0xe4 - 0xe2];
} UNK005EE1A0;

struct Unk5d87d0Vec {
    i32 x;
    i32 y;
    i32 z;
};

struct PLAYERITEMTYPE_s {
    u8 pad0[0x30 - 0x0];
    u64 flags;
    u8 pad38[0xf4 - 0x38];
    Unk5d87d0Vec v0f4;
    u8 pad100[0x10c - 0x100];
};

PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowUp_PlaySfx(GIZMOBLOWUP_s *blowup, nuvec_s *position) {
    if (blowup == NULL || blowup->type == NULL || position == NULL) {
        return;
    }
    if (blowup->type->b106 != -1) {
        UNK005EE1A0 *info = (UNK005EE1A0 *)PlayerItemType_FindFromIx(blowup->type->b106);
        if (info != NULL && info->blowup_sfx != -1) {
            GameAudio_PlaySfxById(info->blowup_sfx, position, 0, 0);
            return;
        }
    }
    if (blowup->type->sfx0 != -1) {
        GameAudio_PlaySfxById(blowup->type->sfx0, position, 0, 0);
    } else {
        GameAudio_PlaySfx(0x3c, position, 0, 0);
    }
}

void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position) {
    if (g_unk0093994c != -1) {
        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, g_unk0093994c, position);
    }
}

extern LEVELDATA_s *g_unk009c38e4;
extern LEVELDATA_s *g_unk009c38e8;
extern "C" GameObject_s *Player[8];
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
i32 ReleaseHearts(void);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 extra);
extern GAMECAMERA_s *GameCam;
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
i32 PartDraw_Flickerer(PART_s *part);
void PartStop_Flickerer(PART_s *part);
PART_s *AddPart(AddPartParams *parameters);
struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count, i32 flags, GameObject_s *object) {
    GIZMOBLOWUPTYPE_s *type = blowup->type;
    nuvec_s effect_position = *position;
    nuvec_s direction;
    nuvec_s velocity;
    numtx_s matrix;
    AddPartParams part;
    i32 key;
    i32 i;
    if (count) {
        effect_position.x += blowup->f88.x;
        effect_position.y += blowup->f88.y;
        effect_position.z += blowup->f88.z;
    }
    if (flags & 1) {
        for (i = 4; i < 7; ++i) {
            if (type->particle_types[i] != -1) {
                key = -1;
                AddFiniteShotDebrisEffect(&key, type->particle_types[i], &effect_position, 1);
            }
        }
    }
    if (flags & 2) {
        for (i = 0; i < 2; ++i) {
            if (type->particle_types[i] != -1) {
                AddFiniteShotPART(type->particle_types[i], &effect_position, 1);
            }
        }
    }
    if ((flags & 4) && blowup->sa8 == 0) {
        i32 coins = blowup->score_mult * blowup->score;
        direction = v010;
        NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
        NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
        if (WORLD->current_level == g_unk009c38e8 || WORLD->current_level == g_unk009c38e4) {
            i32 player = -1;
            if (object != NULL) {
                if (object == Player[0]) {
                    player = 0;
                } else if (object == Player[1]) {
                    player = 1;
                }
            }
            AddPickups(coins, coins > 0 ? ReleaseHearts() : 0, 0, (blowup->draw_flags >> 8) & 1, position, &direction, 0.0f, player, 1.5f,
                       2000000.0f, object, 1, 1);
        } else {
            AddPickups(coins, coins > 0 ? ReleaseHearts() : 0, 0, (blowup->draw_flags >> 8) & 1, position, &direction, 0.0f, -1, 1.5f,
                       2000000.0f, NULL, 1, 1);
        }
    }
    if (flags & 0x10) {
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
    }
    if (((blowup->draw_flags & 0x80000000) && blowup->b11c > 0) || blowup->b11c <= 0) {
        for (i = 0; i < 4; ++i) {
            if (!NuSpecialExistsFn(&type->emit_specials[i])) {
                continue;
            }
            for (i32 j = 0; j < type->bfe; ++j) {
                NuMtxSetIdentity(&matrix);
                (*(nuvec_s *)&matrix.m30) = *position;
                velocity = v010;
                NuVecRotateX(&velocity, &velocity,
                             blowup->pickup_x_rotation + (i16)(qrand() * (1.0f / 65535.0f) * ((g_unk00934598 << 16) / 360) -
                                                               ((i16)(g_unk00934598 * 0.5) << 16) / 360));
                NuVecRotateY(&velocity, &velocity,
                             blowup->pickup_y_rotation + (i16)(qrand() * (1.0f / 65535.0f) * ((g_unk00934598 << 16) / 360) -
                                                               ((i16)(g_unk00934598 * 0.5) << 16) / 360));
                NuVecScale(&velocity, &velocity, type->f98);
                if (object != NULL) {
                    nuvec_s *speed = &object->velocity;
                    velocity.x += 0.75 * speed->x;
                    velocity.y += 0.75 * speed->y;
                    velocity.z += 0.75 * speed->z;
                }
                part = Default_ADDPART;
                part.time_step = FRAMETIME;
                part.matrix = &matrix;
                part.velocity = &velocity;
                part.flicker_flags = 1;
                part.draw_fn = PartDraw_Flickerer;
                part.stop_fn = PartStop_Flickerer;
                part.gravity = type->f94;
                part.flags |= 0x80;
                part.special = &type->emit_specials[i];
                AddPart(&part);
            }
        }
    }
    if (g_unk009346b0 != NULL) {
        g_unk009346b0(blowup, position);
    } else {
        GizmoBlowUp_PlaySfx(blowup, position);
    }
    if (flags & 8) {
        u32 draw = blowup->draw_flags;
        i32 explosion_flags = ((u8)draw & 0x40) ? 0x122 : 0x27;
        if (draw & 0x10000000) {
            explosion_flags |= 8;
        }
        AddExplosion(position, blowup->fbc, 0.5f, NULL, -1, explosion_flags);
    }
}

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
i32 ReleaseHearts(void);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 extra);
extern GAMECAMERA_s *GameCam;
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
extern i32 g_unk00961108;
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
i32 PartDraw_Flickerer(PART_s *part);
void PartStop_Flickerer(PART_s *part);
PART_s *AddPart(AddPartParams *parameters);
extern void (*g_unk00961220)(GIZMOBLOWUP_s *blowup, nuvec_s *position);
struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);

void Blowup_ResetAtMtx(GIZMOBLOWUP_s *blowup, numtx_s *mtx) {
    if (blowup != NULL && mtx != NULL) {
        Blowup_Reset(blowup);
        *(numtx_s *)blowup = *mtx;
    }
}

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c, i32 context);
extern GameObject_s *Player[8];
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup);
extern void *g_unk00ac738c;
extern void (*g_unk00ab08a0)(GameObject_s *object);
void GameAntinode_UnregisterAntiNode(void *sys, void *node);
struct SpinnerAntiNode;
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count, i32 flags, GameObject_s *object);

extern i32 g_unk009c48d4;

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context) {
    i32 destroyed = 0;
    i32 effect_flags = 0;
    i32 shake = 0;
    if (blowup == NULL) {
        return 0;
    }
    if (!(blowup->flags & 0x800000)) {
        return 0;
    }
    if ((blowup->draw_flags & 0x20) && g_unk009c48d4 == 0) {
        return 0;
    }
    NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
    if (anim != NULL) {
        GIZMOBLOWUPTYPE_s *t = blowup->type;
        if (t->animation_start_frame != t->animation_end_frame) {
            if (!(t->animation_flags & 0x2000) && !(blowup->flags & 0x400000)) {
                if (!(blowup->draw_flags & 0x208)) {
                    if (!(blowup->flags & 0x80000) && blowup->fc8 < t->animation_end_frame) {
                        blowup->flags |= 0x80000;
                        return 0;
                    }
                    blowup->flags &= ~0x80000;
                }
            } else if (blowup->draw_flags & 0x800000) {
                if (anim->ltime < t->animation_start_frame || anim->ltime > t->animation_end_frame) {
                    return 0;
                }
            } else {
                if (blowup->fc8 < t->animation_start_frame || blowup->fc8 > t->animation_end_frame) {
                    return 0;
                }
            }
        }
    }
    GIZMOBLOWUPTYPE_s *type = blowup->type;
    switch (hit_type) {
        case 1:
            blowup->flags |= 2;
            break;
        case 2:
            blowup->flags |= 4;
            break;
        case 3:
            blowup->flags |= 8;
            break;
        case 4:
            blowup->flags |= 0x20;
            break;
        case 5:
            blowup->flags |= 0x10;
            break;
        case 6:
            blowup->flags |= 0x40;
            break;
        case 7:
            blowup->flags |= 0x80;
            break;
        case 8:
            blowup->flags |= 0x100;
            break;
        case 9:
            blowup->flags |= 0x200;
            break;
        case 10:
            blowup->flags |= 0x400;
            break;
        case 11:
            blowup->flags |= 0x800;
            break;
        case 12:
            blowup->flags |= 0x1000;
            break;
        case 13:
            blowup->flags |= 0x2000;
            break;
        case 14:
            blowup->b122 |= 0x40;
            break;
    }
    i32 has_burst = NuSpecialExistsFn(&type->burst_special);
    if (blowup->b122 & 0x40) {
        return 0;
    }
    if (has_burst) {
        NUINSTANIM_UNK *burst = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&type->burst_special);
        if (burst != NULL) {
            burst->playing = 1;
        }
    }
    if (damage != -1) {
        blowup->b11c -= damage;
    }
    if (damage == -1 || blowup->b11c <= 0) {
        blowup->b11c = 0;
        destroyed = 1;
        if ((blowup->type->animation_flags & 0x2000) && (blowup->draw_flags & 0x800000)) {
            NuSpecialSetVisibility(&type->animated_special, 0);
        }
        blowup->flags = (blowup->flags & 0xfe733fff) | 1;
        blowup->fc8 = 1.0f;
        if (object != NULL) {
            if (blowup->b11a) {
                ObjHitObj(NULL, object, blowup->b11a, 1, 0, hit_context);
            }
        } else if (((blowup->draw_flags & 8) || (blowup->draw_flags & 0x200)) && blowup->b11a > 0 &&
                   !(blowup->fb8 <= 0.0f && blowup->fbc > 0.0f)) {
            f32 radius_sq = blowup->fb8 * blowup->fb8;
            for (i32 i = 0; i < 8; i++) {
                GameObject_s *p = Player[i];
                if (p != NULL && (p->flags1fc & 1) && (p->flags1fc & 0x1000) && p->b257 == 0 && !(p->f1544 > 0.0f)) {
                    f32 x = blowup->mid_position.x - p->v80.x;
                    f32 y = blowup->mid_position.y - p->v80.y;
                    f32 z = blowup->mid_position.z - p->v80.z;
                    if (x * x + y * y + z * z < radius_sq) {
                        ObjHitObj(NULL, p, blowup->b11a, 1, 0, hit_context);
                    }
                }
            }
        }
        if (blowup->platform_id != -1) {
            if (!has_burst) {
                PlatOnOff(blowup->platform_id, 0);
            } else {
                PlatOnOff(blowup->platform_id, 0);
                if (blowup->platform_id2 != -1) {
                    PlatOnOff(blowup->platform_id2, 1);
                }
            }
            if (type->animation_flags & 0x2000) {
                NuSpecialSetVisibility(&type->animated_special, 0);
            }
        }
        if (!(blowup->draw_flags & 0x400) && NuSpecialExistsFn(&blowup->type->decal_special)) {
            blowup->fc8 = 0.1f;
            blowup->flags |= 0x20000;
        }
        if (blowup->draw_flags & 0x800) {
            GizmoBlowupCreateStuff(blowup);
        }
        if ((*(void (*(*))(GIZMOBLOWUP_s *blowup)) & g_unk00ac738c) != NULL) {
            (*(void (*(*))(GIZMOBLOWUP_s *blowup)) & g_unk00ac738c)(blowup);
        }
        if ((blowup->flags & 1) && (*(void (*(*))(GIZMOBLOWUP_s *blowup)) & g_unk00ab08a0) != NULL) {
            (*(void (*(*))(GIZMOBLOWUP_s *blowup)) & g_unk00ab08a0)(blowup);
        }
        if (blowup->type->b106 != -1 && (blowup->sa8 & 4)) {
            blowup->respawn_timer = 5.0f;
            blowup->position = blowup->initial_position;
        } else if (blowup->fdc > 0.0f) {
            blowup->respawn_timer = blowup->fdc;
            blowup->position = blowup->initial_position;
        }
        effect_flags = 3;
        if (blowup->draw_flags & 0x40000) {
            effect_flags = 0x13;
        }
        if (blowup->antinode != NULL) {
            GameAntinode_UnregisterAntiNode(WORLD->game_antinode_sys, (SpinnerAntiNode *)blowup->antinode);
            blowup->antinode = NULL;
        }
        shake = 1;
    } else if (blowup->b21) {
        shake = 1;
    }
    if (!destroyed && !blowup->b21) {
        effect_flags = 1;
    }
    if (shake) {
        effect_flags |= 4;
    }
    if (blowup->fbc > 0.0f && destroyed) {
        effect_flags |= 8;
    }
    if (hit_type != 8 && effects) {
        GizmoBlowUp_AddEffects(&blowup->mid_position, blowup, 1, effect_flags, object);
    }
    return 1;
}

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

void *GameAntinode_RegisterAntiNodeUsingData(void *sys, nuvec_s *pos, u16 rot, void *data, f32 f, i32 flag);

extern WORLDINFO_s *WORLD;

// from lb1 gameapi/gizmoblowups_unk.cpp
void UpdateMidPos(GIZMOBLOWUP_s *blowup) {
    nuvec_s min = v000;
    nuvec_s max = v000;
    if (blowup->draw_flags & 0x1000) {
        blowup->mid_position = blowup->position;
    }
    if (blowup->antinode == NULL || !(blowup->draw_flags & 0x1000)) {
        NuSpecialGetBounds(&blowup->type->animated_special, &min, &max);
        nuvec_s corners[8] = {
            {min.x, min.y, min.z}, {max.x, min.y, min.z}, {max.x, min.y, max.z}, {min.x, min.y, max.z},
            {min.x, max.y, min.z}, {max.x, max.y, min.z}, {max.x, max.y, max.z}, {min.x, max.y, max.z},
        };
        NuVecMtxTransform(&min, &min, &(*(struct numtx_s *)((u8 *)blowup + 0x0)));
        NuVecMtxTransform(&max, &max, &(*(struct numtx_s *)((u8 *)blowup + 0x0)));
        nuvec_s lo;
        nuvec_s hi;
        lo.x = 1000000000.0f;
        lo.y = 1000000000.0f;
        lo.z = 1000000000.0f;
        hi.x = -1000000000.0f;
        hi.y = -1000000000.0f;
        hi.z = -1000000000.0f;
        for (i32 i = 0; i < 8; i++) {
            NuVecMtxTransform(&corners[i], &corners[i], &(*(struct numtx_s *)((u8 *)blowup + 0x0)));
            f32 x = corners[i].x;
            f32 y = corners[i].y;
            f32 z = corners[i].z;
            if (x < lo.x) {
                lo.x = x;
            }
            if (x > hi.x) {
                hi.x = x;
            }
            if (y < lo.y) {
                lo.y = y;
            }
            if (y > hi.y) {
                hi.y = y;
            }
            if (z < lo.z) {
                lo.z = z;
            }
            if (z > hi.z) {
                hi.z = z;
            }
        }
        blowup->bounds_min = lo;
        blowup->bounds_max = hi;
        if (!(blowup->draw_flags & 0x1000)) {
            blowup->mid_position.x = (max.x - min.x) * 0.5f + min.x;
            blowup->mid_position.y = (max.y - min.y) * 0.5f + min.y;
            blowup->mid_position.z = (max.z - min.z) * 0.5f + min.z;
        }
    }
    if (blowup->antinode == NULL && (blowup->flags & 0x4000)) {
        blowup->antinode =
            GameAntinode_RegisterAntiNodeUsingData(WORLD->game_antinode_sys, &blowup->mid_position, blowup->rot_z + blowup->rot_y,
                                                   blowup->type->anti_node_data, 0.0f, blowup->draw_flags & 0x4000);
    }
    nuvec_s d;
    d.x = max.x - blowup->mid_position.x;
    d.y = max.y - blowup->mid_position.y;
    d.z = max.z - blowup->mid_position.z;
    if (!(blowup->draw_flags & 0x1000)) {
        f32 m = d.x * d.x + d.y * d.y + d.z * d.z;
        blowup->fb4 = NuFsqrt(m);
    }
    blowup->b16 = 0;
}

extern u32 PickupFlickerFrame;

typedef struct BLOWUPPLUG_s {
    u8 gap0[0x28 - 0x0];
    i32 blowup_ix;
    u8 gap2c[0x40 - 0x2c];
} BLOWUPPLUG;

typedef struct BLOWUPPLUGSYS_s {
    BLOWUPPLUG *plugs; // 0x00
    i32 count;         // 0x04
} BLOWUPPLUGSYS;

void GizBlowup_Respawn(GIZMOBLOWUP_s *blowup);
void PushAway(nuvec_s *position, f32 radius, nuvec_s *minimum, nuvec_s *maximum, GameObject_s *object, GameObject_s *excluded, f32 speed,
              u32 flags);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
extern "C" f32 NuAnimEndFrameOld(void *anim);
extern "C" void EvalAnim(nuhspecial_s *special, f32 time, numtx_s *matrix, i32 mode);
i32 IsSfxLooping(i32 sfx);
extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                              numtx_s *particle_orientation);
extern void (*g_unklb1x00aca000)(i32, i32, void *, void *, f32, i32, i32);

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowupEarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    GIZMOBLOWUP_s *blowup = world->gizmo_blowups;
    if (blowup == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
        if (blowup->blown_up && (blowup->flags & 0x30000000) == 0 && blowup->b122_5 &&
            (blowup->respawn_timer > 0.0f || (blowup->sa8 & 5))) {
            if (blowup->respawn_timer > 0.0f) {
                blowup->respawn_timer -= FRAMETIME;
            }
            f32 limit = (blowup->type->b106 == -1 && !(blowup->sa8 & 1)) ? 2.0f : 1.0f;
            i32 plugged = 0;
            BLOWUPPLUGSYS *plugs = (BLOWUPPLUGSYS *)world->plug_sys;
            if (plugs != NULL && plugs->plugs != NULL) {
                BLOWUPPLUG *plug = plugs->plugs;
                for (i32 j = 0; j < plugs->count; j++, plug++) {
                    if (plug->blowup_ix != -1 && plug->blowup_ix < world->gizmo_blowup_count &&
                        blowup == &world->gizmo_blowups[plug->blowup_ix]) {
                        plugged = 1;
                        break;
                    }
                }
            }
            if (blowup->respawn_timer <= limit && !plugged) {
                blowup->visible = 1;
                if (blowup->respawn_timer <= 0.0f) {
                    GizBlowup_Respawn(blowup);
                } else if (PickupFlickerFrame % 6 >= 3) {
                    blowup->visible = 0;
                }
                f32 rx = (blowup->bounds_max.x - blowup->bounds_min.x) * 0.5f;
                f32 rz = (blowup->bounds_max.z - blowup->bounds_min.z) * 0.5f;
                if (rz > rx) {
                    rx = rz;
                }
                PushAway(&blowup->mid_position, rx, &blowup->bounds_min, &blowup->bounds_max, NULL, NULL, 1.0f, 4);
            }
        }

        NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
        u32 activated = blowup->activated;
        if (!((activated && !blowup->blown_up) || (blowup->flags & 0x20000))) {
            if (!activated && anim != NULL && anim->playing) {
                anim->playing = 0;
            }
        } else {
            if (blowup->draw_flags & 0x400000) {
                *(numtx_s *)blowup = *NuSpecialGetInstanceMtx(&blowup->type->animated_special);
                blowup->b16 = 1;
            }
            if (blowup->sa8 != 0) {
                blowup->b16 = 1;
            }
            if (blowup->b16) {
                UpdateMidPos(blowup);
            }
            if (anim != NULL) {
                f32 end_frame = NuAnimEndFrameOld(blowup->type->animated_special.scene->instance_animation_data[anim->anim_ix]);
                if (blowup->b19) {
                    if (!(blowup->type->b100 & 1) && ((blowup->type->animation_flags & 0x2000) || blowup->b22)) {
                        blowup->type->animation_base_frame += FRAMETIME * 60.0f * anim->tfactor;
                        blowup->b16 = 1;
                        if (blowup->type->animation_base_frame >= end_frame) {
                            if (anim->repeating) {
                                blowup->type->animation_base_frame = 1.0f;
                            } else {
                                blowup->b24 = 1;
                            }
                        }
                        blowup->type->b100 |= 1;
                    }
                    blowup->b16 = 1;
                    blowup->fc8 += FRAMETIME * 60.0f * anim->tfactor;
                    numtx_s m;
                    EvalAnim(&blowup->type->animated_special, blowup->fc8, &m, 0);
                    blowup->mid_position.x = blowup->position.x + m.m30;
                    blowup->mid_position.y = blowup->position.y + m.m31;
                    blowup->mid_position.z = blowup->position.z + m.m32;
                    if (blowup->fc8 >= end_frame) {
                        if (!anim->repeating) {
                            blowup->fc8 = blowup->type->animation_start_frame;
                            blowup->b24 = 1;
                        } else {
                            blowup->fc8 = 0.0f;
                        }
                    }
                }
            }
            if (blowup->type->sfx1 != -1 && IsSfxLooping(blowup->type->sfx1) == 1) {
                GameAudio_PlaySfxById(blowup->type->sfx1, &blowup->mid_position, 0, 0);
            }
            if (blowup->b18) {
                if (blowup->fc0 > 0.0f) {
                    if ((blowup->fc0 -= FRAMETIME) <= 0.0f) {
                        if (anim == NULL || blowup->b19) {
                            blowup->b24 = 1;
                        } else {
                            blowup->b19 = 1;
                        }
                        blowup->b18 = 0;
                    }
                }
            } else if (blowup->flags & 0x20000) {
                if (blowup->fc8 > 0.0f) {
                    blowup->fc8 -= FRAMETIME;
                } else {
                    blowup->flags &= ~0x20000;
                }
            }
            if (blowup->b24) {
                GizmoBlowupBlowup(blowup, 1, -1, 1, NULL, 1);
            }
            for (i32 k = 7; k < 9; k++) {
                if (blowup->type->particle_types[k] != -1) {
                    AddVariableShotDebrisEffectTimed1(blowup->type->particle_types[k], &blowup->mid_position, 60, FRAMETIME, 0, 0, NULL);
                }
            }
            if (g_unklb1x00aca000 != NULL && blowup->type->b106 != -1) {
                PLAYERITEMTYPE_s *info = PlayerItemType_FindFromIx(blowup->type->b106);
                if (info != NULL) {
                    g_unklb1x00aca000(0, 0, blowup, info, 1000000000.0f, 0, i);
                }
                if ((info->flags & 0x20000000000ULL) && blowup->platform_id == -1) {
                    f32 r = blowup->fb4 * 0.5f;
                    PushAway(&blowup->mid_position, r, NULL, NULL, NULL, NULL, 3.0f, 5);
                }
            }
            blowup->flags &= 0x7fffffff;
            blowup->b122_7 = 0;
        }
    }
}

extern i32 g_unk00ad10a4;

void GizBlowup_Respawn(GIZMOBLOWUP_s *blowup);
void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum, i32 object_, i32 excluded, i32 excluded_count, f32 speed_multiplier,
              i32 flags);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
void UpdateMidPos(GIZMOBLOWUP_s *blowup);
extern "C" f32 NuAnimEndFrameOld(void *anim);
void EvaluateBlowupAnimToMtx(GIZMOBLOWUP_s *blowup, GIZMOBLOWUPTYPE_s *type, f32 base_frame, numtx_s *m, NUINSTANIM_UNK *anim,
                             f32 end_frame);
i32 IsSfxLooping(i32 sfx);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                              numtx_s *particle_orientation);
extern void *g_unk00aca000;
void *GameAntinode_UpdateAntiNodeUsingData(void *opaque_system, struct antinode_s *node, NUVEC *position, u16 angle, void *opaque_data,
                                           f32 duration, i32 disabled);
void *GameAntinode_RegisterAntiNodeUsingData(void *sys, nuvec_s *pos, u16 rot, void *data, f32 f, i32 flag);
void GameAntinode_UnregisterAntiNode(void *sys, void *node);

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c, i32 context);

typedef struct BLOWUPHITOBJ_s {
    u8 gap0[0x80 - 0x0];
    nuvec_s pos;
    u8 gap8c[0x1fc - 0x8c];
    u32 flags;
    u8 gap200[0x257 - 0x200];
    u8 b257;
    u8 gap258[0x14a8 - 0x258];
    f32 f14a8;
} BLOWUPHITOBJ;

extern GameObject_s *Player[8];
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup);
extern void *g_unk00ac738c;
extern void (*g_unk00ab08a0)(GameObject_s *object);
void GameAntinode_UnregisterAntiNode(void *sys, void *node);
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count, i32 flags, GameObject_s *object);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern "C" nuvec_s v000;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

#define CABLE_P4(p) (*(u8 **)((u8 *)(p)->cable157c + 4))
#define CABLE_FLAGS(c) ((*(u8 **)(*(u8 **)((c) + 0x54) + 0x24))[0x144])

extern "C" void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

void PlayAnim(NUINSTANIM_UNK *animation, f32 *playback, f32 speed, i32 backwards) {
    animation->playing = 1;
    if (speed >= 0.0f) {
        *playback = SeekLinearF(*playback, backwards ? 1.0f : -1.0f, speed);
    }
    animation->tfactor = *playback * animation->fparam1;
}

extern i32 g_unk00ac9394;
extern i32 g_unk009369bc;
extern HINT *g_unk00ac9398;
extern f32 g_unk0091a784;
extern f32 g_unk009346b4;
extern i32 g_unk00939950;
extern GIZMOBLOWUPTYPE_s *g_unk00ac939c;
extern GIZMOBLOWUPTYPE_s *g_unk00ac93a0;
extern struct LEVELDATA_s *g_unk009c3908;
extern i32 Cheats_CheckFlags(u32 flags);
HINT *Hint_FindHint(i32 id);
extern GameObject_s *player;
extern GameObject_s *player2;
GameObject_s *Transform_TargettedByObj(void *blowup);
extern AREASAVE_s *Game_AreaSave;
void MiniKitDetector(nuvec_s *position);
extern i32 VehicleArea;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" i32 NewShadowOnPlatform(void);
extern void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 height, i32 flags);

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowupLateUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    i32 ncand;
    nuvec_s v;
    nuvec_s mn[2];
    nuvec_s mx[2];
    i16 cand[512];

    g_unk00ac9394 = 0;
    if (world == NULL) {
        return;
    }
    ncand = 0;
    GIZMOBLOWUPTYPE_s *type = world->gizmo_blowup_types;
    for (i32 i = 0; i < world->gizmo_blowup_type_count; i++, type++) {
        if (NuSpecialExistsFn(&type->animated_special) && NuSpecialGetInstAnim(&type->animated_special) != NULL && (type->b100 & 1)) {
            type->b100 &= ~1;
        }
    }
    if (g_unk00ac9398 == NULL && g_unk009369bc != -1) {
        g_unk00ac9398 = Hint_FindHint(g_unk009369bc);
    }
    if (g_unk00ac9398 != NULL && g_unk00ac9398->unknown_15[1] == 0) {
        if (player != NULL) {
            mn->x = player->v80.x - g_unk0091a784;
            mn->y = player->v80.y - g_unk0091a784;
            mn->z = player->v80.z - g_unk0091a784;
            mx->x = player->v80.x + g_unk0091a784;
            mx->y = player->v80.y + g_unk0091a784;
            mx->z = player->v80.z + g_unk0091a784;
        }
        if (player2 != NULL) {
            mn[1].x = player2->v80.x - g_unk0091a784;
            mn[1].y = player2->v80.y - g_unk0091a784;
            mn[1].z = player2->v80.z - g_unk0091a784;
            mx[1].x = player2->v80.x + g_unk0091a784;
            mx[1].y = player2->v80.y + g_unk0091a784;
            mx[1].z = player2->v80.z + g_unk0091a784;
        }
    }
    GIZMOBLOWUP_s *blowup = world->gizmo_blowups;
    for (i32 i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
        if (blowup->b15 && blowup->activated && blowup->visible && !blowup->blown_up) {
            if ((blowup->draw_flags & 0x40) && g_unk00ac9398 != NULL && g_unk00ac9398->unknown_15[1] == 0) {
                if (player != NULL && blowup->mid_position.x > mn->x && blowup->mid_position.x < mx->x && blowup->mid_position.z > mn->z &&
                    blowup->mid_position.z < mx->z && blowup->mid_position.y > mn->y && blowup->mid_position.y < mx->y &&
                    NuVecDistSqr(&blowup->mid_position, &player->v80, NULL) < g_unk0091a784 * g_unk0091a784) {
                    g_unk00ac9394++;
                } else if (player2 != NULL && blowup->mid_position.x > mn[1].x && blowup->mid_position.x < mx[1].x &&
                           blowup->mid_position.z > mn[1].z && blowup->mid_position.z < mx[1].z && blowup->mid_position.y > mn[1].y &&
                           blowup->mid_position.y < mx[1].y &&
                           NuVecDistSqr(&blowup->mid_position, &player2->v80, NULL) < g_unk0091a784 * g_unk0091a784) {
                    g_unk00ac9394++;
                }
            }
            u32 df = blowup->draw_flags & 0x18083;
            if (df == 2 || df == 0x8002) {
                cand[ncand++] = i;
            }
        }
        if (blowup->draw_flags & 0x10) {
            if (Transform_TargettedByObj(blowup)) {
                blowup->flags |= 0x80000000;
            } else if (blowup->scale < 1.0f) {
                blowup->scale = SeekLinearF(blowup->scale, 1.0f, FRAMETIME);
            }
        }
        if (Cheats_CheckFlags(0x40000) && (world->i124 == -1 || Game_AreaSave == NULL || !(Game_AreaSave[world->i124].flags7 & 1))) {
            if (world->current_level != g_unk009c3908) {
                if (blowup->type == g_unk00ac939c && !blowup->b29) {
                    MiniKitDetector(&blowup->position);
                }
            } else if (blowup->type == g_unk00ac939c && !blowup->b29) {
                if (blowup->visible) {
                    MiniKitDetector(&blowup->position);
                }
            } else if (blowup->type == g_unk00ac93a0 && !blowup->blown_up) {
                MiniKitDetector(&blowup->position);
            }
        }
    }

    if (ncand > 0) {
        if (g_unk00939950 != -1) {
            GIZMOBLOWUP_s *b = &world->gizmo_blowups[cand[qrand() / (0xffff / ncand + 1)]];
            if (ParticlesPerSecond(ncand * g_unk009346b4, FRAMETIME) > 0) {
                v.x = v.y = 0.0f;
                v.z = qrand() * (1.0f / 65535.0f) * b->fb4;
                NuVecRotateY(&v, &v, qrand());
                NuVecAdd(&v, &v, &b->mid_position);
                f32 h = GameShadow(NULL, &v, 2.0f, -1);
                if (h != 2000000.0) {
                    i32 plat = NewShadowOnPlatform();
                    if (plat != -1 && plat == b->platform_id) {
                        v.y = h;
                        AddVariableShotDebrisEffect(((APIDEBRISSYS_s *)world->p138)->entries[g_unk00939950].effect, &v, 1, 0, 0);
                    }
                }
            }
        }
    }
}

extern i32 g_unk00ac7394;
extern u8 *g_unk00ac7398;
extern i32 g_unk00960e1c;

i32 GizmoBlowupTypeNameBlank(char *name) {
    for (i32 i = 0; i < 8; i++) {
        if (((i32 *)name)[i] != 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *special);

typedef struct UNK005EE030_s {
    u8 gap0[0xec - 0x0];
    i16 pickup_type;
} UNK005EE030;

u8 *PlayerItemType_FindFromSpecial(nuhspecial_s *special);
extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" i16 NewPlatInst(void *object, i32 instance);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 GizBlowup_InitSingleTerrain(GIZMOBLOWUP_s *blowup) {
    if (blowup != NULL && (!blowup->blown_up || blowup->sa8 != 0) && (blowup->draw_flags & 4)) {
        if (blowup->platform_id == -1) {
            i32 instance = NuSpecialGetInstanceix(&blowup->type->animated_special);
            UNK005EE030 *info = (UNK005EE030 *)PlayerItemType_FindFromSpecial(&blowup->type->animated_special);
            if (info != NULL) {
                if (blowup->type->b106 != -1 && info->pickup_type != -1) {
                    blowup->platform_id = NewPlatPickupInst(blowup, info->pickup_type);
                }
            } else if ((blowup->draw_flags & 0x2000) && !(blowup->draw_flags & 0x800000)) {
                blowup->platform_id = NewPlatInst(blowup, instance);
            } else if (blowup->draw_flags & 0x20000000) {
                blowup->platform_id = FindPlatInst(instance);
            } else {
                blowup->platform_id = NewPlatInst(blowup, instance);
            }
            if (blowup->platform_id == -1) {
                return 0;
            }
            if (!blowup->visible) {
                PlatOnOff(blowup->platform_id, 0);
            }
        }
        PlatInstRotate(blowup->platform_id, 1);
        if (blowup->platform_id2 == -1 && NuSpecialExistsFn(&blowup->type->burst_special)) {
            blowup->platform_id2 = NewPlatInst(blowup, NuSpecialGetInstanceix(&blowup->type->burst_special));
            if (blowup->platform_id2 == -1) {
                return -1;
            }
        }
        PlatInstRotate(blowup->platform_id2, 1);
        return 1;
    }
    return 0;
}

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizBlowup_InitTerrain() {
    if (WORLD->gizmo_blowups != NULL && WORLD->gizmo_blowup_count > 0) {
        GIZMOBLOWUP_s *blowup = WORLD->gizmo_blowups;
        for (i32 i = 0; i < WORLD->gizmo_blowup_count; i++, blowup++) {
            blowup->platform_id = -1;
            blowup->platform_id2 = -1;
            if (blowup->draw_flags & 4) {
                GizBlowup_InitSingleTerrain(blowup);
            }
        }
    }
}

extern "C" i32 DeletePlatinst(i32 index);

void GizBlowup_DeleteSingleTerrain(GIZMOBLOWUP_s *blowup) {
    if (blowup == NULL) {
        return;
    }
    if (blowup->platform_id != -1) {
        DeletePlatinst(blowup->platform_id);
        blowup->platform_id = -1;
    }
    if (blowup->platform_id2 != -1) {
        DeletePlatinst(blowup->platform_id2);
        blowup->platform_id2 = -1;
    }
}

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizBlowup_DeleteTerrain() {
    if (WORLD->gizmo_blowups != NULL && WORLD->gizmo_blowup_count > 0) {
        GIZMOBLOWUP_s *blowup = WORLD->gizmo_blowups;
        for (i32 i = 0; i < WORLD->gizmo_blowup_count; i++, blowup++) {
            GizBlowup_DeleteSingleTerrain(blowup);
        }
    }
}

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern nuvec_s g_unk009334c8;

// the third angle goes through NuMtxPreRotateY here and in the decal/shadow
// matrices (0x686180 in all three)
extern "C" void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup) {
    if (blowup == NULL || blowup->type == NULL || !NuSpecialExistsFn(&blowup->type->animated_special)) {
        return;
    }
    nuvec_s position = blowup->position;
    *(numtx_s *)blowup = *NuSpecialGetDrawMtx(&blowup->type->animated_special);
    blowup->position = v000;
    NuMtxRotateY((numtx_s *)blowup, blowup->rot_y);
    NuMtxPreRotateX((numtx_s *)blowup, blowup->rot_x);
    NuMtxPreRotateY((numtx_s *)blowup, blowup->rot_z);
    NuMtxTranslate((numtx_s *)blowup, &position);
}

void GizmoBlowupGenDecalMatrix(GIZMOBLOWUP_s *blowup, numtx_s *m, i32 alternate) {
    if (blowup == NULL) {
        return;
    }
    NuMtxSetIdentity(m);
    if (alternate != 0) {
        NuMtxScaleU(m, blowup->decal_scale);
    } else {
        NuMtxScaleU(m, (1.0f - 10.0f * blowup->fc8) * blowup->decal_scale);
    }
    m->m32 = m->m31 = m->m30 = 0.0f;
    NuMtxRotateY(m, blowup->decal_rot_y);
    NuMtxPreRotateX(m, blowup->decal_rot_x);
    NuMtxPreRotateY(m, blowup->decal_rot_z);
    nuvec_s v;
    v.x = blowup->decal_offset.x + blowup->position.x;
    v.y = blowup->decal_offset.y + blowup->position.y;
    v.z = blowup->decal_offset.z + blowup->position.z;
    NuMtxTranslate(m, &v);
}

void GizmoBlowupGenShadowMatrix(GIZMOBLOWUP_s *blowup, numtx_s *m) {
    if (blowup == NULL) {
        return;
    }
    NuMtxSetIdentity(m);
    NuMtxSetScale(m, &g_unk009334c8);
    m->m32 = m->m31 = m->m30 = 0.0f;
    NuMtxRotateY(m, blowup->shadow_rot_y);
    NuMtxPreRotateX(m, blowup->shadow_rot_x);
    NuMtxPreRotateY(m, blowup->shadow_rot_z);
    nuvec_s v;
    v.x = blowup->shadow_offset.x + blowup->position.x;
    v.y = blowup->shadow_offset.y + blowup->position.y;
    v.z = blowup->shadow_offset.z + blowup->position.z;
    NuMtxTranslate(m, &v);
}

// from lb1 gameapi/gizmoblowups_unk.cpp
GIZMOBLOWUPTYPE_s *GizmoBlowup_FindType(char *name, WORLDINFO_s *world) {
    if (world == NULL) {
        return NULL;
    }
    if (world->gizmo_blowup_types == NULL) {
        return NULL;
    }
    if (world->gizmo_blowup_type_count == 0 && world->gizmo_blowup_extra_types == 0) {
        return NULL;
    }
    if (name != NULL) {
        for (i32 i = 0; i < world->current_level->max_gizmoblowuptypes + world->gizmo_blowup_extra_types; i++) {
            if (NuStrICmp(world->gizmo_blowup_types[i].name, name) == 0) {
                return &world->gizmo_blowup_types[i];
            }
        }
    }
    return NULL;
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name, i32 flag, GIZMOSYS_s *sys, char *label, char *type_name);
i32 PARTLookupTypePageOnly(char *name, i32 page);
i32 PARTLookupType(char *name);
extern "C" i16 EdFileReadShort(void);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
i32 LookupDebrisEffect(char *name);
extern "C" f32 EdFileReadFloat(void);
extern nugscn_s *things_scene;
extern "C" void GameAntiNodeData_Read(void *data);
extern "C" void GameAntiNodeData_Init(void *data, nuhspecial_s *special);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern i32 g_unk0093af64;
i32 GizmoFileReadName(char *name);
extern i32 NumTransformTypes;

struct TRANSFORM_TYPE_s {
    char *name; // 0x00
    u8 *id;     // 0x04
};

extern TRANSFORM_TYPE_s *TransformTypes;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// from lb1 gameapi/gizmoblowups_unk.cpp
i32 gizmoblowup_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZMOBLOWUP_s *dst_blowup = NULL;
    i32 ntypes = 0;
    i32 count = 0;
    i32 version;
    i32 ninst;
    i32 missing;
    nuvec_s p;
    GIZMOBLOWUPTYPE_s *t;
    i32 j;
    i32 i;
    GIZMOBLOWUPTYPE_s *dst_type;
    nuvec_s pos;
    GIZMOBLOWUP_s blowup;
    GIZMOBLOWUPTYPE_s type;
    char text[0x100];
    char dbuf[0x100];
    char pbuf[0x100];
    char nbuf[0x100];
    char len;

    world->f525c = 100.0f;
    if (world->gizmo_blowup_types == NULL) {
        return 0;
    }
    if (world->gizmo_blowups == NULL) {
        return 0;
    }
    memset(world->gizmo_blowup_types, 0, world->current_level->max_gizmoblowuptypes * sizeof(GIZMOBLOWUPTYPE_s));
    dst_type = world->gizmo_blowup_types;
    for (i = 0; i < world->current_level->max_gizmoblowuptypes; i++, dst_type++) {
        dst_type->b106 = -1;
    }
    if (world->gizmo_blowup_count == 0) {
        version = EdFileReadInt();
        if (version >= 2) {
            ntypes = EdFileReadInt();
        }
        ninst = EdFileReadInt();
        if (version >= 2) {
            dst_type = world->gizmo_blowup_types;
            for (i = 0; i < ntypes; i++) {
                missing = 0;
                memset(&type, 0, sizeof(type));
                type.b106 = -1;
                len = EdFileReadChar();
                EdFileRead(text, len);
                NuStrCpy(type.name, text);
                len = EdFileReadChar();
                EdFileRead(text, len);
                Gizmo_FindNuSpecial(world->scn140, &type.animated_special, text, 1, world->gizmoSys2b0c, "BlowUp", type.name);
                if (!NuSpecialExistsFn(&type.animated_special)) {
                    missing = 1;
                }
                for (j = 0; j < 2; j++) {
                    type.particle_types[j] = -1;
                }
                if (version >= 17) {
                    for (j = 0; j < 2; j++) {
                        len = EdFileReadChar();
                        if (len > 0) {
                            EdFileRead(pbuf, len);
                            type.particle_types[j] = -1;
                            type.particle_types[j] = PARTLookupTypePageOnly(pbuf, world->page_part);
                        }
                    }
                } else if (version >= 5) {
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(pbuf, len);
                        type.particle_types[0] = PARTLookupType(pbuf);
                    }
                } else {
                    type.particle_types[0] = EdFileReadShort();
                }
                for (j = 0; j < 3; j++) {
                    type.particle_types[j + 4] = -1;
                }
                for (j = 0; j < 2; j++) {
                    type.particle_types[j + 2] = -1;
                }
                for (j = 0; j < 2; j++) {
                    type.particle_types[j + 7] = -1;
                }
                if (version >= 4) {
                    for (j = 0; j < 3; j++) {
                        len = EdFileReadChar();
                        if (len > 0) {
                            EdFileRead(dbuf, len);
                            type.particle_types[j + 4] = -1;
                            type.particle_types[j + 4] = LookupDebrisEffectPageOnly(dbuf, (char)world->page_pp);
                        }
                    }
                }
                if (version >= 26) {
                    for (j = 0; j < 2; j++) {
                        len = EdFileReadChar();
                        if (len > 0) {
                            EdFileRead(dbuf, len);
                            type.particle_types[j + 2] = -1;
                            type.particle_types[j + 2] = LookupDebrisEffect(dbuf);
                        }
                    }
                }
                if (version >= 27) {
                    for (j = 0; j < 2; j++) {
                        len = EdFileReadChar();
                        if (len > 0) {
                            EdFileRead(dbuf, len);
                            type.particle_types[j + 7] = -1;
                            type.particle_types[j + 7] = LookupDebrisEffect(dbuf);
                        }
                    }
                }
                type.animation_flags = EdFileReadInt();
                if (version >= 7) {
                    type.effect_flags = EdFileReadInt();
                    type.bff = EdFileReadChar();
                    if (type.bff <= 0) {
                        type.bff = 1;
                    }
                } else {
                    type.effect_flags = 100;
                    type.bff = 1;
                }
                if (version >= 8) {
                    type.f78 = EdFileReadFloat();
                } else {
                    type.f78 = 0.0f;
                }
                if (version >= 9) {
                    memset(text, 0, sizeof(text));
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(text, len);
                        if (!Gizmo_FindNuSpecial(world->scn140, &type.decal_special, text, 1, world->gizmoSys2b0c, "BlowUpDecal",
                                                 type.name)) {
                            Gizmo_FindNuSpecial(things_scene, &type.decal_special, text, 1, world->gizmoSys2b0c, "BlowUpDecal", type.name);
                        }
                    }
                }
                if (version >= 14) {
                    type.animation_start_frame = EdFileReadFloat();
                    type.animation_end_frame = EdFileReadFloat();
                } else {
                    type.animation_start_frame = 1.0f;
                    NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&type.animated_special);
                    if (anim != NULL) {
                        type.animation_end_frame = NuAnimEndFrameOld(type.animated_special.scene->instance_animation_data[anim->anim_ix]);
                    } else {
                        type.animation_end_frame = 1.0f;
                    }
                }
                if (version >= 15) {
                    type.bfc = EdFileReadChar();
                    type.bfd = EdFileReadChar();
                } else {
                    type.bfc = 0;
                    type.bfd = 0;
                }
                if (version >= 16) {
                    GameAntiNodeData_Read(type.anti_node_data);
                } else if (NuSpecialExistsFn(&type.animated_special)) {
                    GameAntiNodeData_Init(type.anti_node_data, &type.animated_special);
                }
                if (version >= 22) {
                    for (j = 0; j < 4; j++) {
                        memset(text, 0, sizeof(text));
                        len = EdFileReadChar();
                        if (len > 0) {
                            EdFileRead(text, len);
                            Gizmo_FindNuSpecial(world->scn140, &type.emit_specials[j], text, 1, world->gizmoSys2b0c, "BlowUpEmitObj",
                                                type.name);
                        }
                    }
                    type.bfe = EdFileReadChar();
                    type.f94 = EdFileReadFloat();
                    type.f98 = EdFileReadFloat();
                } else if (version >= 18) {
                    memset(text, 0, sizeof(text));
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(text, len);
                        Gizmo_FindNuSpecial(world->scn140, &type.emit_specials[0], text, 1, world->gizmoSys2b0c, "BlowUpEmitObj",
                                            type.name);
                    }
                    type.bfe = EdFileReadChar();
                    type.f94 = EdFileReadFloat();
                    type.f98 = EdFileReadFloat();
                } else {
                    type.f94 = -10.0f;
                    type.bfe = 0;
                    type.f98 = 1.0f;
                }
                if (version >= 19) {
                    memset(text, 0, 16);
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(text, len);
                        text[16] = 0;
                        Gizmo_FindNuSpecial(world->scn140, &type.shadow_special, text, 1, world->gizmoSys2b0c, "BlowUpShadow", type.name);
                    }
                }
                if (version >= 20) {
                    memset(text, 0, 16);
                    memset(&type.burst_special, 0, sizeof(type.burst_special));
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(text, len);
                        Gizmo_FindNuSpecial(world->scn140, &type.burst_special, text, 1, world->gizmoSys2b0c, "BlowUpSwap", type.name);
                    }
                }
                if (version >= 23) {
                    type.f9c = EdFileReadFloat();
                }
                if (version >= 24) {
                    type.f84 = EdFileReadFloat();
                }
                type.sfx0 = -1;
                if (version >= 33) {
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(text, len);
                        type.sfx0 = GetSfxId(text);
                    }
                }
                type.sfx1 = -1;
                if (version >= 38) {
                    len = EdFileReadChar();
                    if (len > 0) {
                        EdFileRead(text, len);
                        type.sfx1 = GetSfxId(text);
                    }
                }
                if (!missing) {
                    count++;
                    (*(dst_type++)) = type;
                }
            }
            world->gizmo_blowup_type_count = count;
        }

        for (i = 0; i < ninst; i++) {
            missing = 0;
            memset(&blowup, 0, sizeof(blowup));
            len = EdFileReadChar();
            EdFileRead(text, len);
            if (version >= 2) {
                len = EdFileReadChar();
                EdFileRead(blowup.name, len);
                *(blowup.name + 16) = 0;
            }
            t = GizmoBlowup_FindType(text, world);
            if (t != NULL) {
                dst_blowup = &world->gizmo_blowups[world->gizmo_blowup_count];
                blowup.type = t;
                world->gizmo_blowup_count++;
            } else {
                missing = 1;
            }
            EdFileReadNuVec(&pos);
            blowup.rot_x = EdFileReadShort();
            blowup.rot_y = EdFileReadShort();
            blowup.rot_z = EdFileReadShort();
            blowup.score = 0;
            blowup.score_mult = 1;
            blowup.b118 = 0;
            if (version >= 2) {
                if (version < 20) {
                    blowup.draw_flags = 0;
                    blowup.draw_flags = EdFileReadShort();
                } else if (version < 28) {
                    blowup.draw_flags = 0;
                    blowup.draw_flags = EdFileReadInt();
                } else if (version < 29) {
                    blowup.draw_flags = 0;
                    i32 df = EdFileReadInt();
                    EdFileReadInt();
                    blowup.draw_flags = df;
                } else {
                    blowup.draw_flags = 0;
                    blowup.draw_flags = EdFileReadInt();
                }
                blowup.sa8 = 0;
                if (version < 30) {
                    if (blowup.draw_flags & 0x100) {
                        blowup.sa8 = 1;
                        blowup.draw_flags &= ~0x100;
                    }
                    if (blowup.draw_flags & 0x40000000) {
                        blowup.sa8 |= 4;
                        blowup.draw_flags &= ~0x40000000;
                    }
                } else if (version >= 34) {
                    blowup.sa8 = EdFileReadShort();
                    blowup.saa = EdFileReadShort();
                } else {
                    u32 v = EdFileReadInt();
                    blowup.sa8 = v;
                    blowup.saa = v >> 16;
                }
                if (version == 2) {
                    blowup.draw_flags |= 5;
                }
                blowup.score = EdFileReadInt();
                blowup.score_mult = EdFileReadChar();
                blowup.b118 = EdFileReadChar();
                if (version >= g_unk0093af64 + 1) {
                } else {
                    blowup.scale = 1.0f;
                }
            }
            blowup.b11b = 0;
            if (version >= 4) {
                blowup.b11b = EdFileReadChar();
            }
            blowup.fb8 = 0.0f;
            if (version >= 6) {
                blowup.fb8 = EdFileReadFloat();
            }
            if (version >= 8) {
                blowup.fbc = EdFileReadFloat();
                blowup.fc4 = EdFileReadFloat();
            } else {
                blowup.fbc = 0.0f;
                blowup.fc4 = 0.0f;
            }
            if (version >= 9) {
                blowup.decal_rot_x = EdFileReadShort();
                blowup.decal_rot_y = EdFileReadShort();
                blowup.decal_rot_z = EdFileReadShort();
                blowup.decal_offset.x = EdFileReadFloat();
                blowup.decal_offset.y = EdFileReadFloat();
                blowup.decal_offset.z = EdFileReadFloat();
            }
            if (version >= 10) {
                blowup.decal_scale = EdFileReadFloat();
            } else {
                blowup.decal_scale = 1.0f;
            }
            if (version >= 11) {
                blowup.f88.x = EdFileReadFloat();
                blowup.f88.y = EdFileReadFloat();
                blowup.f88.z = EdFileReadFloat();
            } else {
                blowup.f88.x = 0.0f;
                blowup.f88.y = 0.0f;
                blowup.f88.z = 0.0f;
            }
            if (version >= 12) {
                len = EdFileReadChar();
                blowup.b11c = blowup.b11d = len;
            } else {
                blowup.b11c = blowup.b11d = 1;
            }
            if (version >= 13) {
                blowup.pickup_x_rotation = EdFileReadShort();
                blowup.pickup_y_rotation = EdFileReadShort();
            } else {
                blowup.pickup_x_rotation = 0;
                blowup.pickup_y_rotation = 0;
            }
            if (version >= 19) {
                blowup.shadow_rot_x = EdFileReadShort();
                blowup.shadow_rot_y = EdFileReadShort();
                blowup.shadow_rot_z = EdFileReadShort();
                blowup.shadow_offset.x = EdFileReadFloat();
                blowup.shadow_offset.y = EdFileReadFloat();
                blowup.shadow_offset.z = EdFileReadFloat();
                blowup.fd0 = EdFileReadFloat();
            }
            blowup.fd4 = 0.0f;
            if (version >= 21) {
                blowup.fd4 = EdFileReadFloat();
            }
            if (version >= 23) {
                blowup.fdc = EdFileReadFloat();
            }
            if (version >= 31) {
                blowup.reflect_y = EdFileReadFloat();
            }
            if (version >= 32) {
                (*(i8 *)&blowup.b11e) = EdFileReadChar();
            } else {
                (*(i8 *)&blowup.b11e) = -1;
            }
            if (version < 35) {
                blowup.saa |= (*(i8 *)&blowup.b11e) & 0xf;
                (*(i8 *)&blowup.b11e) = -1;
            }
            if (version >= 36) {
                blowup.transform_type = 0;
                blowup.draw_flags &= ~0x10;
                if (GizmoFileReadName(nbuf)) {
                    for (j = 0; j < NumTransformTypes; j++) {
                        if (NuStrICmp(nbuf, TransformTypes[j].name) == 0) {
                            blowup.transform_type = j + 1;
                            blowup.draw_flags |= 0x1010;
                        }
                    }
                }
            } else {
                blowup.transform_type = 0;
                blowup.draw_flags &= ~0x10;
            }
            blowup.b122_3 = 0;
            if (version >= 37) {
                blowup.b122_3 = EdFileReadChar() & 1;
            }
            blowup.b122_4 = 0;
            if (version >= 38) {
                blowup.b122_4 = EdFileReadChar() & 1;
            }
            blowup.b122_8 = 0;
            if (version >= 40) {
                blowup.b122_8 = EdFileReadChar() & 1;
            }
            if (!missing) {
                *dst_blowup = blowup;
                dst_blowup->position = pos;
            }
        }

        if (version >= 39) {
            world->f525c = EdFileReadFloat();
        } else {
            world->f525c = 100.0f;
        }
        for (i32 i = 0; i < world->gizmo_blowup_type_count; i++) {
            t = &world->gizmo_blowup_types[i];
            t->count = 0;
            for (j = 0; j < world->gizmo_blowup_count; j++) {
                if (world->gizmo_blowups[j].type == t) {
                    t->count++;
                }
            }
        }
        for (i32 i = world->current_level->max_gizmoblowuptypes;
             i < world->current_level->max_gizmoblowuptypes + world->gizmo_blowup_extra_types; i++) {
            t = &world->gizmo_blowup_types[i];
            t->count = 0;
            for (j = 0; j < world->gizmo_blowup_count; j++) {
                if (world->gizmo_blowups[j].type == t) {
                    t->count++;
                }
            }
        }
        for (i32 i = 0; i < world->gizmo_blowup_count; i++) {
            dst_blowup = &world->gizmo_blowups[i];
            if (NuSpecialExistsFn(&dst_blowup->type->animated_special) && dst_blowup->type != NULL) {
                p = *NuSpecialGetDrawPos(&dst_blowup->type->animated_special);
                if (dst_blowup->position.x == p.x && dst_blowup->position.y == p.y && dst_blowup->position.z == p.z) {
                    dst_blowup->type->animation_flags |= 0x2000;
                }
                dst_blowup->platform_id2 = dst_blowup->platform_id = -1;
                if (!(dst_blowup->draw_flags & 0x40000000)) {
                    dst_blowup->reflect_y = 0.0f;
                }
            }
        }
        for (i32 i = 0; i < world->gizmo_blowup_count; i++) {
            dst_blowup = &world->gizmo_blowups[i];
            if (dst_blowup->type->animation_flags & 0x2000) {
                dst_blowup->initial_position = *NuSpecialGetDrawPos(&dst_blowup->type->animated_special);
            } else {
                dst_blowup->initial_position = dst_blowup->position;
            }
        }
        return 1;
    }
    return 0;
}

typedef struct BlowupOpponentObj_s {
    u8 gap0[0x50 - 0x0];
    void *anims;
    u8 gap54[0x5a - 0x54];
    u16 angle;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s pos;
    u8 gap8c[0x188 - 0x8c];
    f32 top;
    u8 gap18c[0x194 - 0x18c];
    f32 bottom;
    u8 pad198[0x1dc - 0x198];
    f32 radius;
    u8 gap1e0[0x1fc - 0x1e0];
    u8 b1fc;
    u8 gap1fd[0x24a - 0x1fd];
    i16 platform;
    u8 b24c;
    u8 gap24d[0x1514 - 0x24d];
    i16 platform2;
    u8 pad1516[0x1518 - 0x1516];
} BlowupOpponentObj;

extern i32 g_unk00ac7380;
extern i32 g_unk00ac7390;
extern i16 g_unk009618e0;
extern f32 g_unk00ac9384;

typedef struct BlowupBoltType_s {
    u8 pad0[0x3a];
    u8 damage; // 0x3a
    u8 pad3b[0x58 - 0x3b];
    u64 flags; // 0x58
} BlowupBoltType;

typedef struct BlowupBolt_s {
    BlowupBoltType *type; // 0x00
    u8 pad04[0x88 - 0x04];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0xf0 - 0xb8];
    u64 flags; // 0xf0
} BlowupBolt;

i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);
u64 Cheats_CheckFlags(u64 flags);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960e2c;
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
void GameCam_HitJudder(void);
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

typedef struct GizForceBoltSys {
    u8 gap0[0x8 - 0x0];
    void (*stop_targeting)(void *owner, nuvec_s *points, i32 flag);
} GizForceBoltSys;

extern GizForceBoltSys *BoltSys;

#define CAM_F(o) (*(f32 *)((u8 *)GameCam + (o)))
struct GameObject_s;
