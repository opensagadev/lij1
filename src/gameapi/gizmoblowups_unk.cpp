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

extern i32 g_unk00ad10a4;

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

extern i32 g_unk00ac7394;
extern u8 *g_unk00ac7398;
extern i32 g_unk00960e1c;
HINT *Hint_FindHint(i32 id);
extern GameObject_s *player;
extern const f32 BlowupDetectRange;
extern GameObject_s *player2;
extern ADDGAMEMSG AddGameMsg_Default;
extern f32 AreaPickupScale;
extern char *g_unk00a95800;
extern f32 g_unk00960c94;
void FUN_005d4220(struct FancyView_005d4480 *v, nuvec_s *pos, f32 scale);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);
GameObject_s *Transform_TargettedByObj(void *blowup);
u64 Cheats_CheckFlags(u64 flags);
extern AREASAVE_s *Game_AreaSave;
extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;
void MiniKitDetector(nuvec_s *position);
extern GIZMOBLOWUPTYPE_s *g_unk00ac73a0;
extern i32 VehicleArea;
extern i32 g_unk0096662c;
extern i32 g_unk00966628;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 g_unk00961224;
extern "C" i32 NewShadowOnPlatform(void);
extern void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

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
