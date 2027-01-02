// legogame/unk_004442e0.cpp: ported from lb1.

#include <new>

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/gameapi/ai/aisys_alloc.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0090d4e4 = 1.0f;
f32 g_unk0090d4f0 = 0.75f;
f32 g_unk0090d4f4 = 0.75f;
f32 g_unk0090d4f8 = 10.0f;
i32 GameAiLosDivisor = 2;
extern "C" {
    f32 DEFENDTIME = 4.0f;
}
f32 g_unk0090d504 = 2.0f;
f32 g_unk0090d508 = 1.0f;
f32 g_unk0090d50c = 0.1f;
f32 draw_attention_distance = 2.0f;
static f32 g_unk0090d514 = 0.2f;
f32 g_unk0090d518 = -0.7f;
f32 g_unk0090d51c = 0.5f;
f32 g_unk0090d520 = 1.0f;
char *g_unk0090d524[7] = {"Batman", "Robin", "Glide_Pack"};
f32 g_unk0090d614 = 0.5f;
char AIProcessor_OutputName[92] = {'P', 'r', 'o', 'c', 'e', 's', 's', 'i', 'n', 'g', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, -92, -31, -127};
i32 g_unk0090d674 = -1;
i32 g_unk0090d678 = -1;
extern "C" {
    f32 g_unk0090d67c = 2.0f;
    f32 g_unk0090d680 = 1.0f;
    f32 idealgoalrange = 1.5f;
    f32 engagefiretime = 1.5f;
    f32 aitol = 0.5f;
    f32 direction_scale = 1e+02f;
}
f32 test_missile_scale = 8.0f;
f32 g_unk0090d6b4 = 0.1f;

struct GameObject_s;
extern GameObject_s *Player[8];
extern nuvec_s g_unk009bc360;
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
            char pad0[0xf0];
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
    u32 : 13;
    u32 made_noise : 1; // 0x1370 bit 13
    u32 : 12;
    u32 players_only : 1; // 0x1370 bit 26
    u32 : 5;
    u32 prefers_players : 1; // 0x1374 bit 0
    u32 : 2;
    u32 cannot_be_seen : 1; // 0x1374 bit 3
    u32 : 28;
    u8 pad1378[0x137c - 0x1378];
    u32 : 5;
    u32 shares_opponents : 1; // 0x137c bit 5
    u32 : 26;
    u8 pad1380[0x150c - 0x1380];
    i16 id;
    u8 pad150e[0x1512 - 0x150e];
    i16 portal_room;
    u8 pad1514[0x1548 - 0x1514];
    struct AiAlertObj *forced_opponent;
    u8 pad154c[0x1550 - 0x154c];
};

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

struct AiSelectSys {
    char pad0[0x1691];
    u8 goody_idx;    // 0x1691
    i16 reset_flags; // 0x1692
};

#define AI_SELECT_WORLD ((AiSelectWorld *)WORLD)
extern AiAlertObj *g_unk009bc380;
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

struct AILOSDATA_s {
    u32 pad0;        // 0x00
    u32 model_flags; // 0x04
};

struct AILOSITEM_s {
    u32 pad0;
    u32 flags; // 0x04
};

struct AILOSOBJ_s {
    u8 pad0[0x54];
    AILOSDATA_s *character_data; // 0x54
    u8 pad58[0x1f8 - 0x58];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    u8 pad200[0x257 - 0x200];
    i8 dead; // 0x257
    u8 pad258;
    u8 slot; // 0x259
    u8 pad25a[0x270 - 0x25a];
    u64 can_see; // 0x270
    u8 pad278[0x364 - 0x278];
    void *nearest_opponent;      // 0x364
    f32 nearest_metric;          // 0x368
    void *pending_nearest;       // 0x36c
    f32 pending_nearest_metric;  // 0x370
    void *opponent;              // 0x374
    f32 opponent_metric;         // 0x378
    void *pending_opponent;      // 0x37c
    f32 pending_opponent_metric; // 0x380
    u8 pad384[0x480 - 0x384];
    u32 packet_flags; // 0x480
    u8 pad484[0x1140 - 0x484];
    i32 f1140; // 0x1140
    u8 pad1144[0x1330 - 0x1144];
    u64 f1330; // 0x1330
    u8 pad1338[0x1340 - 0x1338];
    i32 f1340; // 0x1340
    u8 pad1344[0x1374 - 0x1344];
    u32 flags1374; // 0x1374
    u8 pad1378[0x14d8 - 0x1378];
    AILOSITEM_s *item; // 0x14d8
    u8 pad14dc[0x150c - 0x14dc];
    i16 character_id; // 0x150c
    u8 pad150e[0x15b0 - 0x150e];
};

struct AILOSTABLE_s {
    u8 pad0[8];
    u64 masks[64]; // 0x08
};

struct AILOSLEVEL_s {
    u8 pad0[0x64];
    u32 flags; // 0x64
};

struct AILOSWORLD_s {
    u8 pad0[0x12c];
    AILOSLEVEL_s *level; // 0x12c
    u8 pad130[0x29a0 - 0x130];
    AILOSTABLE_s *los; // 0x29a0
};

extern i32 HIGHGAMEOBJECT;
extern AILOSOBJ_s *g_unklb1x00ab364c;
extern "C" i32 StartupGameFlag0;
extern i32 FreePlay;
extern i32 party_under_cover;
extern i32 party_cant_be_under_cover;
extern f32 g_unk009bc384;
extern i16 g_unk009089ec;

void FUN_00440fc0(i32 check_los) {
    i32 ai_count = 0;
    i32 party_count = 0;
    AILOSOBJ_s *ai_objects[64];
    AILOSOBJ_s *party_objects[64];
    AILOSOBJ_s **ai = ai_objects;
    AILOSOBJ_s **party = party_objects;
    AILOSOBJ_s *object;
    AILOSWORLD_s *world;
    i32 i;
    i32 j;

    object = g_unklb1x00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++, object++) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->dead == 0) {
            if (object->flags1f8 & 1) {
                party_count++;
                *party++ = object;
            } else if (!(object->flags1f8 & 4)) {
                ai_count++;
                *ai++ = object;
            }
        }
    }
    world = (AILOSWORLD_s *)WORLD;
    if (check_los != 0) {
        for (i = 0; i < ai_count; i++) {
            for (j = 0; j < party_count; j++) {
                u64 bit = (u64)1 << ai_objects[i]->slot;
                if ((party_objects[j]->can_see & bit) && (world->los->masks[party_objects[j]->slot] & bit)) {
                    return;
                }
            }
        }
    }
    for (i = 0; i < ai_count; i++) {
        for (j = 0; j < party_count; j++) {
            party_objects[j]->can_see &= ~((u64)1 << ai_objects[i]->slot);
            ai_objects[i]->can_see &= ~((u64)1 << party_objects[j]->slot);
        }
    }
    object = g_unklb1x00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++, object++) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->dead == 0) {
            object->packet_flags &= ~0x5800;
            object->opponent = NULL;
            object->opponent_metric = 1e9f;
            object->nearest_opponent = NULL;
            object->nearest_metric = 1e9f;
            object->pending_nearest = NULL;
            object->pending_nearest_metric = 1e9f;
            object->pending_opponent = NULL;
            object->pending_opponent_metric = 1e9f;
            object->can_see = 0;
            object->f1330 = 0;
            object->f1340 = 0;
        }
    }
    world = (AILOSWORLD_s *)WORLD;
    party_under_cover = 0;
    g_unk009bc380 = NULL;
    g_unk009bc384 = 0.0f;
    if (StartupGameFlag0 != 0 && party_cant_be_under_cover == 0) {
        i32 covered = 1;
        for (i = 0; i < 8; i++) {
            AILOSOBJ_s *player = (AILOSOBJ_s *)Player[i];
            if (player != NULL && (player->flags1fc & 1) && (player->flags1fc & 0x1000) && player->dead == 0 &&
                !(player->flags1374 & 0x4000000)) {
                if ((player->item != NULL && (player->item->flags & 0x204)) || player->character_id == g_unk009089ec ||
                    ((FreePlay != 0 || (world->level->flags & 0x1000000)) && (player->character_data->model_flags & 0x204) &&
                     player->f1140 == 0)) {
                    party_under_cover = 1;
                }
                if (!(player->character_data->model_flags & 0x80000)) {
                    covered = 0;
                }
            }
        }
        if (covered != 0) {
            party_under_cover = 1;
        }
    }
}

struct Unk0043fca0Def {
    u8 pad00[0xf0];
    u32 flags_f0; // 0xf0
};

struct Unk0043fca0Type {
    u8 pad00[0x24];
    Unk0043fca0Def *unk_24; // 0x24
};

struct Unk0043fca0Object {
    u8 pad000[0x54];
    Unk0043fca0Type *unk_54; // 0x54
    u8 pad058[0x1f8 - 0x58];
    u8 flags_1f8; // 0x1f8
    u8 pad1f9[3];
    u32 flags_1fc; // 0x1fc
};

void FUN_0043fca0(Unk0043fca0Object *object, nuvec_s *position) {
    if (object == NULL || ((object->flags_1fc & 1) && (object->flags_1fc & 0x1000) && !(object->flags_1f8 & 5) &&
                           !(object->unk_54->unk_24->flags_f0 & 0x8000))) {
        g_unk009bc380 = (AiAlertObj *)object;
        g_unk009bc360 = *position;
        g_unk009bc384 = g_unk0090d4f8;
    }
}

extern f32 FRAMETIME;
extern "C" GameObject_s *player;
extern GameObject_s *player2;
extern i32 nbaddies_can_see_players;
extern i16 g_unk00908850;
extern f32 g_unk0090d614;
extern i32 g_unk009bbeec;
extern i32 g_unk009bbee4;

// from lb1 batman/gameai_unk.cpp
void FUN_0043fd20(AiSelectSys *system, i32 count, GameObject_s **objects_, i32 goody_count, GameObject_s **goodies_, i32 baddy_count,
                  GameObject_s **baddies_, u64 awareness, f32 unused) {
    i32 i;
    i32 j;
    f32 distance;
    i32 complete;
    AiAlertObj *object;
    i32 budget;
    AiAlertObj *goody;
    f32 best_distance;
    AiAlertObj *best_baddy;
    AiAlertObj *baddy;
    i32 have_distance;
    AiAlertObj *baddy_object;
    AiAlertObj *other;
    f32 metric;
    u64 bit;
    u64 known;
    u64 known2;
    AiAlertObj **objects = (AiAlertObj **)objects_;
    AiAlertObj **goodies = (AiAlertObj **)goodies_;
    AiAlertObj **baddies = (AiAlertObj **)baddies_;
    nuvec_s difference = {0.0f, 0.0f, 0.0f};
    distance = 0.0f;
    budget = 32;
    complete = 0;
    if (system == NULL) {
        return;
    }
    if (goody_count == 0) {
        return;
    }
    if (baddy_count == 0) {
        complete = 1;
    }
    if (g_unk009bc380 != NULL && g_unk009bc380->is_character && (g_unk009bc380->flags1f8 & 5) == 0 &&
        (g_unk009bc380->p54->p->flags & 0x8000) == 0) {
        i = 0;
        if (baddy_count > 0) {
            do {
                baddy = baddies[i];
                if ((((u64)1 << g_unk009bc380->object_id) & baddy->awareness) != 0) {
                    baddy->owner->alert_target = g_unk009bc380;
                    baddy->owner->alert_timer = 5.0f;
                } else if (AI_SELECT_WORLD->rooms_visible_ptr[baddy->owner->portal_room] != 0) {
                    difference.x = g_unk009bc360.x - baddy->collision_position.x;
                    if (difference.x < baddy->hear_distance) {
                        difference.z = g_unk009bc360.z - baddy->collision_position.z;
                        if (difference.z < baddy->hear_distance) {
                            difference.y = g_unk009bc360.y - baddy->collision_position.y;
                            if (difference.y < baddy->max_view_height && difference.y > baddy->min_view_height) {
                                distance = difference.x * difference.x + difference.z * difference.z;
                                if (distance < baddy->hear_distance * baddy->hear_distance &&
                                    ((AI_SELECT_WORLD->object_sys->line_of_sight[baddy->object_id] &
                                      ((u64)1 << g_unk009bc380->object_id)) ||
                                     (g_unk009bc380->collision_position.x - baddy->collision_position.x) *
                                                 (g_unk009bc380->collision_position.x - baddy->collision_position.x) +
                                             (g_unk009bc380->collision_position.z - baddy->collision_position.z) *
                                                 (g_unk009bc380->collision_position.z - baddy->collision_position.z) >
                                         baddy->view_distance * baddy->view_distance)) {
                                    baddy->owner->alert_target = g_unk009bc380;
                                    baddy->awareness |= (u64)1 << g_unk009bc380->object_id;
                                    awareness |= baddy->awareness;
                                    baddy->owner->alert_timer = 5.0f;
                                }
                            }
                        }
                    }
                }
            } while (++i < baddy_count);
        }
        g_unk009bc384 -= FRAMETIME;
        if (g_unk009bc384 <= 0.0f) {
            g_unk009bc380 = NULL;
        }
    }
    if (system->goody_idx >= goody_count) {
        system->goody_idx = 0;
    }
    // Pending choices survive budget exhaustion. Publish only after a pass
    // finishes without changing the baddies' assignments.
    do {
        if (complete) {
            break;
        }
        while (system->goody_idx < goody_count && budget > 0) {
            best_distance = 1.0e9f;
            goody = goodies[system->goody_idx];
            best_baddy = NULL;
            i = 0;
            if (baddy_count > 0) {
                budget -= baddy_count;
                do {
                    baddy = baddies[i];
                    have_distance = 0;
                    if (baddy == goody || baddy->ai->pending_opponent == goody) {
                        continue;
                    }
                    baddy_object = baddy->owner;
                    if (baddy_object->character_context == 0x6d) {
                        goody->awareness &= ~((u64)1 << baddy->object_id);
                    } else if (baddy_object->cannot_be_seen) {
                        goody->awareness &= ~((u64)1 << baddy->object_id);
                    } else if (goody->awareness & ((u64)1 << baddy->object_id)) {
                        distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        have_distance = 1;
                        if (distance >= goody->view_distance + baddy->ai_visibility_extension) {
                            goody->awareness &= ~((u64)1 << baddy->object_id);
                        }
                    } else if (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] & ((u64)1 << baddy->object_id)) {
                        distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        have_distance = 1;
                        if (FUN_0043fb30((GameObject_s *)goody, (GameObject_s *)baddy, distance, awareness, difference.x, difference.z)) {
                            goody->awareness |= (u64)1 << baddy->object_id;
                            awareness |= goody->awareness;
                        }
                    }
                    if (goody->owner->character_context == 0x6d || goody->owner->cannot_be_seen) {
                        baddy->awareness &= ~((u64)1 << goody->object_id);
                    } else if (baddy->owner->alert_target == goody) {
                        baddy->awareness |= (u64)1 << goody->object_id;
                        awareness |= baddy->awareness;
                    } else if (baddy->awareness & ((u64)1 << goody->object_id)) {
                        if (!have_distance) {
                            distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        }
                        have_distance = 1;
                        if (distance >= goody->ai_visibility_extension + baddy->view_distance) {
                            baddy->awareness &= ~((u64)1 << goody->object_id);
                        }
                    } else if (AI_SELECT_WORLD->object_sys->line_of_sight[baddy->object_id] & ((u64)1 << goody->object_id)) {
                        if (!have_distance) {
                            distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        }
                        have_distance = 1;
                        if (FUN_0043fb30((GameObject_s *)baddy, (GameObject_s *)goody, distance, awareness, -difference.x, -difference.z)) {
                            baddy->awareness |= (u64)1 << goody->object_id;
                            awareness |= baddy->awareness;
                        }
                    }
                    if (!(goody->awareness & ((u64)1 << baddy->object_id)) && !(baddy->awareness & ((u64)1 << goody->object_id))) {
                        continue;
                    }
                    if (!have_distance) {
                        distance = NuVecDist(&baddy->position, &goody->position, &difference);
                    }
                    baddy_object = baddy->owner;
                    if (goody->p54->untargetable) {
                        baddy->owner->excluded_opponents |= (u64)1 << goody->object_id;
                    } else if ((baddy->owner->players_only && goody->owner != (AiAlertObj *)player &&
                                goody->owner != (AiAlertObj *)player2) ||
                               goody->owner->id == g_unk00908850) {
                        baddy->owner->excluded_opponents |= (u64)1 << goody->object_id;
                    }
                    if (!(baddy->owner->excluded_opponents & ((u64)1 << goody->object_id))) {
                        if (baddy->ai->pending_nearest_metric > distance) {
                            baddy->ai->pending_nearest_opponent = goody;
                            baddy->ai->pending_nearest_metric = distance;
                        }
                        if (baddy->ai->opponent == goody) {
                            metric = distance - g_unk0090d614;
                        } else {
                            metric = distance;
                        }
                        if (baddy->awareness & ((u64)1 << goody->object_id)) {
                            if (baddy->ai->pending_opponent != NULL) {
                                if (goody->is_player && baddy->owner->prefers_players) {
                                    if (!baddy->ai->pending_opponent->is_player || metric < baddy->ai->pending_opponent_metric) {
                                        best_distance = distance;
                                        best_baddy = baddy;
                                    }
                                }
                            } else if (!baddy->ai->needs_line_of_sight ||
                                       (AI_SELECT_WORLD->object_sys->line_of_sight[baddy->object_id] & ((u64)1 << goody->object_id)) ||
                                       baddy->owner->alert_target == goody) {
                                if (metric < best_distance) {
                                    best_distance = distance;
                                    best_baddy = baddy;
                                }
                            }
                        }
                    }
                    if (baddy->p54->untargetable) {
                        goody->owner->excluded_opponents |= (u64)1 << baddy->object_id;
                    }
                    if (!(goody->owner->excluded_opponents & ((u64)1 << baddy->object_id))) {
                        other = NULL;
                        if (Player[0] != NULL && Player[1] != NULL) {
                            if (goody->owner == (AiAlertObj *)Player[0]) {
                                other = (AiAlertObj *)Player[1];
                            } else if (goody->owner == (AiAlertObj *)Player[1]) {
                                other = (AiAlertObj *)Player[0];
                            }
                        }
                        if (goody->ai->pending_nearest_metric > distance) {
                            goody->ai->pending_nearest_opponent = baddy;
                            goody->ai->pending_nearest_metric = distance;
                        }
                        if (goody->ai->opponent == baddy) {
                            metric = distance - g_unk0090d614;
                        } else if (goody->owner->shares_opponents && baddy->ai->opponent == other) {
                            metric = 1.0e9f;
                        } else {
                            metric = distance;
                        }
                        if ((goody->awareness & ((u64)1 << baddy->object_id)) &&
                            (!goody->ai->needs_line_of_sight ||
                             (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] & ((u64)1 << baddy->object_id)))) {
                            if (goody->ai->pending_opponent != NULL && goody->ai->pending_opponent->owner != NULL) {
                                if (baddy->owner->character_context == 0x5a) {
                                    if (goody->ai->pending_opponent->owner->character_context != 0x5a) {
                                        continue;
                                    }
                                } else if (goody->ai->pending_opponent->owner->character_context == 0x5a) {
                                    goto choose;
                                }
                                if (!(metric < goody->ai->pending_opponent_metric)) {
                                    continue;
                                }
                            }
                        choose:
                            goody->ai->pending_opponent = baddy;
                            goody->ai->pending_opponent_metric = distance;
                        }
                    }
                } while (++i < baddy_count);
            }
            if (best_baddy != NULL && best_baddy->ai->pending_opponent != goody) {
                best_baddy->ai->pending_opponent = goody;
                best_baddy->ai->pending_opponent_metric = best_distance;
                system->reset_flags |= 2;
                if (!(goody->owner->excluded_opponents & ((u64)1 << best_baddy->object_id)) &&
                    (goody->awareness & ((u64)1 << best_baddy->object_id))) {
                    if (!goody->ai->pending_opponent_is_a_threat || goody->ai->pending_opponent_metric > best_distance) {
                        goody->ai->pending_opponent = best_baddy;
                        goody->ai->pending_opponent_metric = best_distance;
                        goody->ai->pending_opponent_is_a_threat = 1;
                    }
                }
            }
            ++system->goody_idx;
            if (system->goody_idx >= goody_count) {
                system->goody_idx = 0;
                if (system->reset_flags & 2) {
                    system->reset_flags &= ~2;
                    complete = 0;
                } else {
                    complete = 1;
                }
            }
        }
    } while (budget > 0);
    if (!complete) {
        return;
    }
    system->goody_idx = 0;
    nbaddies_can_see_players = 0;
    g_unk009bbeec = 0;
    g_unk009bbee4 = 0;
    // Losing LOS alone does not erase the seen history; losing awareness does.
    for (j = 0; j < goody_count; ++j) {
        goody = goodies[j];
        for (i = 0; i < baddy_count; ++i) {
            baddy = baddies[i];
            bit = (u64)1 << baddy->object_id;
            known = bit & goody->awareness;
            if (known != 0 && (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] & bit) != 0) {
                goody->owner->seen_opponents |= bit;
            } else {
                other = goody->owner;
                if ((other->seen_opponents & bit) != 0 && known == 0) {
                    other->seen_opponents &= ~bit;
                }
            }
            bit = (u64)1 << goody->object_id;
            known2 = baddy->awareness & bit;
            if (known2 != 0 && (AI_SELECT_WORLD->object_sys->line_of_sight[baddy->object_id] & bit) != 0) {
                baddy->owner->seen_opponents |= bit;
            } else {
                other = baddy->owner;
                if ((other->seen_opponents & bit) != 0 && known2 == 0) {
                    other->seen_opponents &= ~bit;
                }
            }
        }
    }
    for (i = 0; i < count; ++i) {
        object = objects[i];
        object->ai->opponent = object->ai->pending_opponent;
        object->ai->opponent_metric = object->ai->pending_opponent_metric;
        object->ai->opponent_is_a_threat = object->ai->pending_opponent_is_a_threat;
        object->ai->nearest_opponent = object->ai->pending_nearest_opponent;
        object->ai->nearest_opponent_metric = object->ai->pending_nearest_metric;
        object->ai->pending_nearest_opponent = NULL;
        object->ai->pending_nearest_metric = 1.0e9f;
        object->ai->pending_opponent = NULL;
        object->ai->pending_opponent_metric = 1.0e9f;
        object->ai->pending_opponent_is_a_threat = 0;
        if (awareness & ((u64)1 << object->object_id)) {
            object->ai->draws_attention = 1;
        } else {
            object->ai->draws_attention = 0;
        }
        object->owner->made_noise = 0;
        object->owner->excluded_opponents = 0;
        if (player != NULL && (object->owner->seen_opponents & ((u64)1 << player->b259))) {
            ++nbaddies_can_see_players;
            ++g_unk009bbeec;
        } else if (player2 != NULL && (object->owner->seen_opponents & ((u64)1 << player2->b259))) {
            ++nbaddies_can_see_players;
            ++g_unk009bbee4;
        }
        if (object->owner->forced_opponent != NULL) {
            object->ai->opponent = object->owner->forced_opponent;
            object->ai->opponent_metric = NuVecDist(&object->ai->opponent->position, &object->position, &difference);
            if (object->ai->opponent->ai->opponent == object) {
                object->ai->opponent_is_a_threat = 1;
            } else {
                object->ai->opponent_is_a_threat = 0;
            }
        }
    }
}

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
extern i16 id_DRAGBOMBAIR;
extern f32 g_unk0093b0a4;
extern i32 g_unk009c5b54;
extern i32 g_unk009c5b4c;

// from lb1 legogame/gameai_unk.cpp
// Ages who is aware of whom and picks an opponent for every creature
// (saga-pc GameCreatureOpponentSelection).

// from lb1 legogame/gameai_unk.cpp
void Unk_004415e0(void) {
}

struct SuitRouteRecord {
    u8 pad0[0x4 - 0x0];
    char *name;
    u8 pad8[0x44 - 0x8];
};

struct SuitRouteList {
    SuitRouteRecord *items;
    i32 count;
};

extern SuitRouteList *g_itemTable;

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
    i16 model_id;                        // 0x0
    i16 count;                           // 0x2
} APICHARACTERMODELLIST;
extern struct apicharactermodellist_s *CurrentStoryCList;

struct UnkAIArea {
    u8 pad[0x10];
    NUVEC position;
    f32 half_width;
    f32 height;
    f32 half_depth;
    i16 rotation;
};

struct AiMaskEntry {
    u32 cur0;
    u32 cur1;
    u32 src0;
    u32 src1;
    char pad10[0x28 - 0x10];
};

struct AiMaskGroup {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    AiMaskEntry *entries;
};

struct AiMaskList {
    u8 count;
    AiMaskGroup **groups;
};

struct AiMaskOwner {
    char pad0[0x21c];
    AiMaskList *list;
};

extern u32 g_aiMask;
struct AiAlertObj;

// TCS layout, from saga-pc AIPACKET

// The name the helpers below are recorded with; elsewhere it is WORLD.
extern WORLDINFO_s *WORLD;

extern GameObject_s *Player[8];

struct Ai445230Data {
    u32 f0;
    u32 f4;
};

// Local views of APIOBJECT and its AI packet for the 2D creature separation
// (offsets from the disassembly).
struct Ai2DPacket {
    u8 pad0[0x104];
    f32 destination_x; // 0x104
    f32 destination_y; // 0x108
    f32 destination_z; // 0x10c
    u8 pad110[4];
    f32 position_x;   // 0x114
    f32 position_y;   // 0x118
    f32 position_z;   // 0x11c
    f32 mover_height; // 0x120
    u8 pad124[0x190 - 0x124];
    f32 antinode_timer; // 0x190
    u8 pad194[0x1f0 - 0x194];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 : 14;
            u32 draws_attention : 1; // bit 14
            u32 clockwise : 1;       // bit 15
        };
    };
};

struct Ai2DObj {
    u8 pad0[4];
    Ai2DPacket *ai; // 0x4
    u8 pad8[0x5c - 8];
    nuvec_s position; // 0x5c
    u8 pad68[0x17c - 0x68];
    f32 min_y; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 max_y; // 0x188
    u8 pad18c[0x1f8 - 0x18c];
    u32 motion_flags; // 0x1f8
    u32 flags_low;    // 0x1fc
    u8 pad200[0x25e - 0x200];
    u16 priority;          // 0x25e
    u16 resolved_priority; // 0x260
    u8 pad262[2];
    Ai2DObj *collision_link; // 0x264
};

extern "C" i32 NuAngSub(i32 a, i32 b);

extern "C" i32 NuAngAdd(i32 a, i32 b);
extern "C" f32 ai_moveradius;

static void CreatureInteractionOrbit(Ai2DObj *object, nuvec_s *difference, Ai2DObj *centre, f32 radius) {
    f32 fraction;
    i32 turn;
    nuvec_s *difference_local = difference;
    Ai2DObj *object_local = object;
    i32 limit;
    i32 angle;
    f32 radius_local = radius;
    f32 squared_distance;
    squared_distance = (difference_local->z * difference_local->z) + (difference_local->x * difference_local->x);
    if (squared_distance < (f64)radius_local * radius_local) {
        f32 centre_x;
        difference_local->x = object_local->position.x - centre->position.x;
        difference_local->z = object_local->position.z - centre->position.z;
        angle = NuAtan2D(difference_local->x, difference_local->z);
        centre_x = centre->position.x;
        difference_local->x = object_local->ai->destination_x - centre_x;
        difference_local->z = object_local->ai->destination_z - centre->position.z;
        i32 a2 = NuAtan2D(difference_local->x, difference_local->z);
        turn = NuAngSub(a2, angle);
        fraction = ai_moveradius / radius_local;
        limit = (i32)(fraction * (f64)10430.378f);
        if (turn > limit) {
            turn = limit;
        } else if (turn < -limit) {
            turn = -limit;
        }
        angle = NuAngAdd(angle, turn);
        difference_local->x = 0.0f;
        difference_local->y = 0.0f;
        difference_local->z = radius_local;
        NuVecRotateY(difference_local, difference_local, angle);
        object_local->ai->position_x = difference_local->x + centre->position.x;
        object_local->ai->position_y = object_local->ai->destination_y;
        object_local->ai->position_z = centre->position.z + difference_local->z;
    }
}

extern f32 g_unk0096f780; // antinode_time

void FUN_0067f990(void *system, i32 count, Ai2DObj **objects, i32 *immovable);

void GameCreatureInteraction2D(void *system, i32 object_count, Ai2DObj **objects, i32 *immovable, f32 delta_time) {
    i32 index;
    i32 first_index;
    i32 second_index;
    i32 first_fixed;
    i32 second_fixed;
    Ai2DObj *first;
    Ai2DObj *second;
    nuvec_s difference;
    f32 radius;
    f32 minimum;
    for (index = 0; index < object_count; ++index) {
        first = objects[index];
        first->ai->antinode_timer -= delta_time;
        if (first->ai->antinode_timer < 0.0f) {
            first->ai->antinode_timer = 0.0f;
        }
    }
    for (first_index = 0; first_index < object_count - 1; ++first_index) {
        first = objects[first_index];
        for (second_index = first_index + 1; second_index < object_count; ++second_index) {
            second = objects[second_index];
            radius = first->ai->mover_height + second->ai->mover_height;
            difference.x = first->ai->position_x - second->ai->position_x;
            if (difference.x > radius || (minimum = -radius) > difference.x) {
                continue;
            }
            difference.z = first->ai->position_z - second->ai->position_z;
            if (difference.z > radius || difference.z < minimum) {
                continue;
            }
            if (first->min_y > second->max_y || second->min_y > first->max_y) {
                continue;
            }
            if (first->collision_link == second || second->collision_link == first) {
                continue;
            }
            if (immovable != NULL) {
                first_fixed = immovable[first_index];
                second_fixed = immovable[second_index];
            } else {
                first_fixed = 0;
                second_fixed = 0;
            }
            if (first->flags_low & 0x80) {
                first_fixed = 1;
            }
            if (second->flags_low & 0x80) {
                second_fixed = 1;
            }
            if (second->priority < first->priority) {
                first_fixed = 1;
            } else if (second->priority > first->priority) {
                second_fixed = 1;
            } else {
                continue;
            }
            if (first_fixed && second_fixed) {
                continue;
            }
            if (!(NuFsqrt(difference.x * difference.x + difference.z * difference.z) < radius)) {
                continue;
            }
            difference.y = 0.0f;
            if (first_fixed) {
                if (first->priority > second->resolved_priority) {
                    second->resolved_priority = first->priority;
                    difference.x = -difference.x;
                    difference.z = -difference.z;
                    CreatureInteractionOrbit(second, &difference, first, radius);
                }
            } else if (second_fixed) {
                if (second->priority > first->resolved_priority) {
                    first->resolved_priority = second->priority;
                    CreatureInteractionOrbit(first, &difference, second, radius);
                }
            } else {
                first->resolved_priority = second->priority;
                difference.x = -difference.x;
                difference.z = -difference.z;
                CreatureInteractionOrbit(second, &difference, first, radius);
            }
            if (first->ai->antinode_timer > g_unk0096f780 && second->ai->antinode_timer > g_unk0096f780) {
                if (first->ai->antinode_timer > second->ai->antinode_timer) {
                    second->ai->antinode_timer = first->ai->antinode_timer;
                    second->ai->clockwise = first->ai->clockwise;
                } else {
                    first->ai->antinode_timer = second->ai->antinode_timer;
                    first->ai->clockwise = second->ai->clockwise;
                }
            } else if (second->ai->antinode_timer > g_unk0096f780) {
                first->ai->antinode_timer = second->ai->antinode_timer;
                first->ai->clockwise = second->ai->clockwise;
            } else if (first->ai->antinode_timer > 0.0f) {
                second->ai->antinode_timer = first->ai->antinode_timer;
                second->ai->clockwise = first->ai->clockwise;
            }
            if ((first->motion_flags ^ second->motion_flags) & 1) {
                first->ai->draws_attention = 1;
                second->ai->draws_attention = 1;
            }
        }
    }
    FUN_0067f990(system, object_count, objects, immovable);
}

struct Ai445Entry {
    char pad0[0xe];
    u8 b0e;
};

struct Ai445Obj {
    u8 gap0[0x190 - 0x0];
    f32 x190;
    f32 y194;
    f32 z198;
    u8 gap19c[0x246 - 0x19c];
    u16 u246;
    u8 gap248[0x3a4 - 0x248];
    f32 x3a4;
    f32 y3a8;
    f32 z3ac;
    u8 gap3b0[0x3ec - 0x3b0];
    i32 f3ec;
    u8 f3f0;
    u8 gap3f1[0x1530 - 0x3f1];
    Ai445Entry *p1530;
};

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter);
extern "C++" i32 FUN_005c5990(Ai445Obj *p, u8 v);
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;
extern "C++" Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, Ai445Obj *p, i32 id, u8 a, u8 b,
                                      i32 (*cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8));

struct Ai445World {
    u8 gap0[0x4750 - 0x0];
    void *tbl;
};

// from lb1 legogame/gameai_unk.cpp
static i32 FUN_00441d80(Ai445Obj *o) {
    GameObjectSetCanUse((GameObject_s *)o, 0, 6, 0, 1.0f);
    NUVEC d;
    d.x = o->x3a4 - o->x190;
    d.y = 0.0f;
    d.z = o->z3ac - o->z198;
    f32 mag = NuVecMag(&d);
    if (o->p1530 != 0) {
        i32 r = FUN_005c5990(o, 2);
        if (r == 0) {
            o->p1530 = 0;
        }
    }
    if (o->p1530 == 0) {
        o->p1530 = FUN_005c58f0((Unk5e2220Table *)((Ai445World *)WORLD)->tbl, o, o->f3ec, o->f3f0, 2, 0);
    }
    i32 c;
    if ((o->p1530 != NULL) ? o->p1530->b0e : 0) {
        c = o->f3f0;
    } else {
        c = o->f3f0 == 0;
    }
    NUVEC v;
    v.x = c ? mag : -mag;
    v.y = 0.0f;
    v.z = 0.0f;
    NuVecRotateY(&d, &v, o->u246);
    o->x3a4 = d.x + o->x190;
    o->y3a8 = o->y194;
    o->z3ac = d.z + o->z198;
    return 1;
}

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern u32 g_unk00935634;
extern u32 g_unk00acc314;

struct AIPATHCNX_s {                 // size 0x28
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    f32 extra_cost;                  // 0x24
};

struct AIPATHROUTE_s {     // size 0x28
    char *name;            // 0x00
    u8 *node_routes;       // 0x04
    u8 *node_directions;   // 0x08
    u8 *exit_nodes;        // 0x0c
    u8 route_count;        // 0x10
    u8 exit_node_count;    // 0x11
    u8 pad_12[2];          // 0x12
    u8 **route_nodes;      // 0x14
    u32 character_mask[4]; // 0x18
};

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {    // size 0x4
    u8 node_index;           // 0x0
    u8 unknown_1;            // 0x1
    i16 special_route_index; // 0x2
};

struct AIPATH_s {                     // size 0xa8
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

// from lb1 legogame/gameai_unk.cpp
static i32 GameAIWallShuffle(GameObject_s *object) {
    nuvec_s wall_direction = {0.0f, 0.0f, 0.0f};
    nuvec_s lateral;
    nuvec_s ray;
    nuvec_s opposite;
    nuvec_s movement;
    f32 first_distance;
    f32 second_distance;
    f32 distance;
    f32 scale;
    u16 angle;
    u8 *other_node;
    u8 *node;

    object->flags1414 |= 0x10000;
    other_node = (u8 *)object->path->nodes + object->path_connection->node_indices[object->path_direction == 0] * 0x5c;
    node = (u8 *)object->path->nodes + object->path_connection->node_indices[object->path_direction] * 0x5c;
    if (object->b9db == 0x45) {
        angle = object->start_angle;
        wall_direction.x = 0.0f;
        wall_direction.y = 0.0f;
        wall_direction.z = 1.0f;
        NuVecRotateY(&wall_direction, &wall_direction, angle);
    } else {
        NuVecSub(&lateral, (nuvec_s *)(other_node + 4), (nuvec_s *)(node + 4));
        lateral.y = 0.0f;
        NuVecNorm(&lateral, &lateral);
        NuVecRotateY(&lateral, &lateral, 0x4000);
        opposite.x = -lateral.x;
        opposite.y = 0.0f;
        opposite.z = -lateral.z;
        ray = lateral;
        if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f) != 0) {
            first_distance = NuVecMag(&ray);
        } else {
            first_distance = 1e9f;
        }
        ray = opposite;
        if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f) != 0) {
            second_distance = NuVecMag(&ray);
        } else {
            second_distance = 1e9f;
        }
        if (first_distance < 1e9 || second_distance < 1e9) {
            if (second_distance > first_distance) {
                wall_direction = lateral;
            } else {
                wall_direction = opposite;
            }
        }
        angle = (u16)NuAtan2D(wall_direction.x, wall_direction.z);
    }
    movement.x = (*(nuvec_s *)((u8 *)(object) + 0x3a4)).x - object->position.x;
    movement.y = 0.0f;
    movement.z = (*(nuvec_s *)((u8 *)(object) + 0x3a4)).z - object->position.z;
    distance = NuVecMag(&movement);
    if (distance > ai_moveradius) {
        scale = ai_moveradius / distance;
        scale = scale * 2.0;
        NuVecScale(&movement, &movement, scale);
    }
    NuVecRotateY(&movement, &movement, -angle);
    movement.z = 0.0f;
    NuVecRotateY(&movement, &movement, angle);
    NuVecScale(&wall_direction, &wall_direction, ai_moveradius);
    NuVecAdd(&movement, &movement, &wall_direction);
    (*(nuvec_s *)((u8 *)(object) + 0x3a4)).x = object->position.x + movement.x;
    (*(nuvec_s *)((u8 *)(object) + 0x3a4)).y = object->position.y;
    (*(nuvec_s *)((u8 *)(object) + 0x3a4)).z = object->position.z + movement.z;
    return 1;
}

struct CLIMBSLOT_s {
    f32 impact_x; // 0x00
    u8 pad4[0x8 - 0x4];
    f32 impact_z;                  // 0x08
    f32 normal_x;                  // 0x0c
    f32 normal_z;                  // 0x10
    struct CLIMBCNX_s *connection; // 0x14
};

struct CLIMBNODE_s {
    u8 pad0[4];
    nuvec_s position; // 0x04
    u8 pad10[0x5c - 0x10];
};

struct CLIMBPATH_s {
    u8 pad0[0x7c];
    CLIMBNODE_s *nodes; // 0x7c
};

struct CLIMBSPLINE_s {
    i16 length; // 0x00
    u8 pad2[0x8 - 0x2];
    nuvec_s *pts; // 0x08
};

struct CLIMBCNX_s {
    u8 pad0[0x10];
    u8 node_indices[2]; // 0x10
};

struct CLIMBOBJ_s {
    u8 pad0[0x60];
    f32 f60; // 0x60
    u8 pad64[0x80 - 0x64];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x394 - 0x8c];
    nuvec_s goal;     // 0x394
    f32 f3a0;         // 0x3a0
    nuvec_s goal_3a4; // 0x3a4
    u8 pad3b0[0x3e8 - 0x3b0];
    CLIMBPATH_s *path;      // 0x3e8
    CLIMBCNX_s *connection; // 0x3ec
    u8 direction;           // 0x3f0
    u8 pad3f1[0x14dc - 0x3f1];
    CLIMBSPLINE_s **spline; // 0x14dc
    u8 pad14e0[0x1558 - 0x14e0];
    CLIMBSLOT_s *climb; // 0x1558
};

CLIMBSLOT_s *FindClimbObject(void *system, CLIMBCNX_s *connection);
f32 FUN_00638800(CLIMBSPLINE_s *spline, nuvec_s *point, nuvec_s *nearest, i32 *point_1, i32 *point_2);

struct CLIMBWORLD_s {
    u8 pad0[0x4758];
    void *climb_sys; // 0x4758
};

// from lb1 legogame/gameai_unk.cpp
static void FUN_004422f0(CLIMBOBJ_s *o) {
    i32 near_a;
    i32 near_b;
    i32 near_from;
    nuvec_s *p;
    if (o->climb == NULL || o->climb->connection != o->connection) {
        o->climb = FindClimbObject(((CLIMBWORLD_s *)WORLD)->climb_sys, o->connection);
        return;
    }
    if (o->spline != NULL) {
        CLIMBNODE_s *an = &o->path->nodes[o->connection->node_indices[o->direction == 0]];
        CLIMBNODE_s *bn = &o->path->nodes[o->connection->node_indices[o->direction]];
        FUN_00638800(*o->spline, &an->position, NULL, &near_a, NULL);
        FUN_00638800(*o->spline, &bn->position, NULL, &near_b, NULL);
        FUN_00638800(*o->spline, &o->collision_position, NULL, &near_from, NULL);
        p = NULL;
        if (near_a > near_b) {
            if (near_from < (*o->spline)->length - 1) {
                p = &(*o->spline)->pts[near_from + 1];
            }
        } else if (near_from > 0) {
            p = &(*o->spline)->pts[near_from - 1];
        }
        if (p != NULL) {
            o->goal_3a4.x = p->x;
            o->goal_3a4.y = p->y;
            o->goal_3a4.z = p->z;
            o->f3a0 = 0.0f;
        }
    } else {
        nuvec_s *d = &o->goal;
        d->x = o->climb->normal_x + o->climb->impact_x;
        d->y = o->f60;
        d->z = o->climb->normal_z + o->climb->impact_z;
        o->f3a0 = 0.0f;
    }
}

void AiApplyMask(AiMaskOwner *owner) {
    AiMaskList *list = owner->list;
    if (list == 0) {
        return;
    }
    for (i32 i = 0; i < list->count; i++) {
        AiMaskGroup *g = list->groups[i];
        for (i32 j = 0; j < g->count; j++) {
            AiMaskEntry *e = &g->entries[j];
            e->cur0 = e->src0;
            if (g_aiMask != 0) {
                e->cur0 = ~g_aiMask & e->src0;
            }
            u32 v = e->src1;
            e->cur1 = v;
            if (g_aiMask != 0) {
                e->cur1 = ~g_aiMask & v;
            }
        }
        list = owner->list;
    }
}

struct Unk4467c0Area {
    char pad0[0x10];
    NUVEC pos;
    f32 w;
    f32 h;
    f32 d;
    i16 rot;
    u8 flags;
    char pad2b[0x40 - 0x2b];
};

struct Unk4467c0Sub {
    char pad0[0x244];
    Unk4467c0Area *areas;
};

struct Unk4467c0World {
    u8 gap0[0x2bc4 - 0x0];
    Unk4467c0Sub *sub;
};

struct Unk4467c0Obj {
    u8 gap0[0x5c - 0x0];
    NUVEC pos;
    u8 gap68[0x1f8 - 0x68];
    u32 f1f8;
    u32 f1fc;
    u8 gap200[0x257 - 0x200];
    u8 b257;
    u8 gap258[0x278 - 0x258];
    u64 mask;
    u8 gap280[0x14a8 - 0x280];
    f32 f14a8;
    u8 pad14ac[0x15b0 - 0x14ac];
};

struct Unk449f70Inner {
    u8 gap0[0xf0 - 0x0];
    u8 f0f0;
    u8 padf1[0x17a - 0xf1];
    u16 f17a;
};

struct Unk449f70Mid {
    char pad0[0x24];
    Unk449f70Inner *inner;
};

struct Unk449f70Obj {
    u8 gap0[0x54 - 0x0];
    Unk449f70Mid *mid;
    u8 gap58[0x1f8 - 0x58];
    u32 f1f8;
    u8 f1fc;
    u8 gap1fd[0x3c8 - 0x1fd];
    u8 f3c8;
    u8 gap3c9[0x15b0 - 0x3c9];
};

// from lb1 legogame/gameai_unk.cpp
static void GameAIUpdateArea(Unk4467c0Area *area) {
    i32 idx = area - ((Unk4467c0World *)WORLD)->sub->areas;
    area->flags &= 0xf8;
    Unk4467c0Obj *o = (Unk4467c0Obj *)(struct Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x1000)) {
            if (o->b257 != 0 && !(o->f14a8 > 0.0f) && !(o->f1fc & 0x80)) {
                continue;
            }
            NUVEC d;
            NuVecSub(&d, &o->pos, &area->pos);
            NuVecRotateY(&d, &d, -area->rot);
            if (d.x >= -area->w && (f64)d.y >= (f64)-0.1f && d.z >= -area->d && d.x <= area->w && d.y <= area->h && d.z <= area->d) {
                o->mask |= (u64)1 << idx;
                if (o->f1fc & 0x80) {
                    area->flags |= 1;
                }
                if (o->f1f8 & 1) {
                    area->flags |= 4;
                } else if (!(o->f1f8 & 4)) {
                    area->flags |= 2;
                }
            } else {
                o->mask &= ~((u64)1 << idx);
            }
        }
    }
}

struct Ai446990Path {
    u8 pad0[0x12];
    u16 connection_count; // 0x12
    u8 pad14[0x18 - 0x14];
    u32 updated_node_bits[8];    // 0x18
    u32 previous_inside_bits[8]; // 0x38
    u32 inside_bits[8];          // 0x58
    u8 pad78[0x7c - 0x78];
    u8 *nodes;       // 0x7c, stride 0x5c
    u8 *connections; // 0x80, stride 0x28, node indices at +0x10/+0x11
};

struct Ai446990PathSys {
    u8 count;
    u8 pad1[3];
    Ai446990Path **paths; // 0x4
};

struct Ai446990Sys {
    u8 pad0[0x21c];
    Ai446990PathSys *path_sys; // 0x21c
    u8 pad220[0x240 - 0x220];
    i32 area_count;  // 0x240
    AIAREA_s *areas; // 0x244
    u8 pad248[0x1690 - 0x248];
    u8 next_area_check; // 0x1690
};

struct AIPATHNODE_s {            // size 0x5c
    char *name;                  // 0x00
    NUVEC position;              // 0x04
    f32 radius;                  // 0x10
    f32 radius_squared;          // 0x14
    f32 min_height;              // 0x18
    f32 min_height_offset;       // 0x1c
    f32 max_height;              // 0x20
    f32 max_height_offset;       // 0x24
    u8 connection_count;         // 0x28
    u8 flags;                    // 0x29
    u8 has_special;              // 0x2a
    u8 runtime_flags;            // 0x2b
    i16 path_flags;              // 0x2c
    u8 distance_cache_nodes[2];  // 0x2e
    u8 special_route_index;      // 0x30
    u8 pad_31[3];                // 0x31
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

void NuMemCpy(void *destination, const void *source, u32 count);
void AIPathNodeUpdatePos(AISYS_s *system, AIPATH_s *path, AIPATHNODE_s *node);
extern f32 FRAMETIME;

// from lb1 legogame/gameai_unk.cpp
void GameAISysStartFrame(Ai446990Sys *system) {
    i32 path_index;
    i32 connection_index;
    i32 script_index;
    Ai446990Path *path;
    u8 *connection;
    AIPATHNODE_s *node;

    if (system == NULL || netclient != 0) {
        return;
    }
    if (system->path_sys != NULL) {
        for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
            memset(system->path_sys->paths[path_index]->updated_node_bits, 0, 0x20);
            NuMemCpy(system->path_sys->paths[path_index]->previous_inside_bits, system->path_sys->paths[path_index]->inside_bits, 0x20);
            memset(system->path_sys->paths[path_index]->inside_bits, 0, 0x20);
        }
        for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
            for (connection_index = 0; connection_index < system->path_sys->paths[path_index]->connection_count; ++connection_index) {
                path = system->path_sys->paths[path_index];
                connection = path->connections + connection_index * 0x28;
                node = (AIPATHNODE_s *)(system->path_sys->paths[path_index]->nodes + connection[0x10] * 0x5c);
                if (node->has_special != 0) {
                    AIPathNodeUpdatePos((AISYS_s *)system, (AIPATH_s *)system->path_sys->paths[path_index], node);
                }
                path = system->path_sys->paths[path_index];
                node = (AIPATHNODE_s *)(path->nodes + connection[0x11] * 0x5c);
                if (node->has_special != 0) {
                    AIPathNodeUpdatePos((AISYS_s *)system, (AIPATH_s *)path, node);
                }
            }
        }
    }
    if (system->next_area_check < system->area_count) {
        GameAIUpdateArea((Unk4467c0Area *)&system->areas[system->next_area_check]);
        ++system->next_area_check;
        if (system->next_area_check >= system->area_count) {
            system->next_area_check = 0;
        }
    }
    for (script_index = 0; script_index < WORLD->processor_count; ++script_index) {
        u8 *processor = WORLD->processors + script_index * 0xdc;
        if ((processor[0x60] & 2) == 0) {
            AIScriptProcess((AISYS_s *)system, NULL, NULL, (AISCRIPTPROCESS_s *)(processor + 0x10), FRAMETIME);
        }
    }
}

void Unk_InlineUser_00442590(Unk4467c0Area *area) {
    GameAIUpdateArea(area);
}
struct Unk445de0Obj;
struct WORLDINFO_s;

i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
    NUVEC local_position;
    if (area == NULL || position == NULL) {
        return 0;
    }

    NuVecSub(&local_position, position, &area->position);
    NuVecRotateY(&local_position, &local_position, -area->rotation);

    return local_position.x + tolerance >= -area->half_width && local_position.y + tolerance >= -0.1f &&
           local_position.z + tolerance >= -area->half_depth && local_position.x - tolerance <= area->half_width &&
           local_position.y - tolerance <= area->height && local_position.z - tolerance <= area->half_depth;
}

struct CharRangeView {
    u8 pad0[0xa0 - 0x0];
    f32 view_range;      // 0xa0
    f32 hear_distance;   // 0xa4
    f32 max_view_height; // 0xa8
    f32 min_view_height; // 0xac
};

struct CharNameView {
    char pad0[0xc];
    char *name;
    char pad10[0x24 - 0x10];
    CharRangeView *range; // 0x24
    char pad28[0x48 - 0x28];
};

struct CharModelView {
    char pad0[4];
    void *hierarchy;
    char pad8[0x6c - 8];
};

struct CharSysNameView {
    i32 count;
    char pad4[0x18 - 4];
    CharModelView *models; // 0x18
    i16 *model_index;      // 0x1c
    CharNameView *chars;   // 0x20
};

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;

char FindStoryCharByName(char *name) {
    if (NuStrICmp(name, "Everyone") == 0) {
        return 0x40;
    }
    if (CurrentStoryCList != NULL) {
        i32 i = 0;
        while (CurrentStoryCList[i].model_id != -1 && i < 0x40) {
            if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[i].model_id].name) == 0) {
                return (char)i;
            }
            i++;
        }
    }
    return -1;
}

// from saga-pc legogame/gameai.cpp (LevelCharacterName)
extern char *g_unk0090d524[];

// from lb1 legogame/aiconditions_unk.cpp
static i32 IsSpecialRouteCharacterSkipped(char *name) {
    for (i32 i = 0; g_unk0090d524[i] != NULL; ++i) {
        if (NuStrICmp(name, g_unk0090d524[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

extern char *g_unk0090d524[];
extern SuitRouteList *g_itemTable;

// from lb1 batman/gameai_unk.cpp
char SpecialRouteCharacterTypeID(char *name) {
    i32 skipped = 0;
    if (NuStrICmp(name, "Everyone") == 0) {
        return 0x40;
    }
    if (g_itemTable->items != NULL) {
        for (i32 suit = 0; suit < g_itemTable->count; ++suit) {
            if (NuStrICmp(name, g_itemTable->items[suit].name) == 0) {
                return (char)suit;
            }
        }
    }
    if (CurrentStoryCList != NULL) {
        i32 route = 0;
        while (CurrentStoryCList[route].model_id != -1 && route < 0x40) {
            if (IsSpecialRouteCharacterSkipped(((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name)) {
                ++skipped;
            } else {
                if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name) == 0) {
                    return (char)(route + 10);
                }
                ++route;
            }
        }
    }
    return -1;
}

i32 Unk_InlineUser_00442bb0(char *a, char *b, char *c) {
    return IsSpecialRouteCharacterSkipped(a) + IsSpecialRouteCharacterSkipped(b) + IsSpecialRouteCharacterSkipped(c);
}

char *FUN_00442d90(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL && CurrentStoryCList[index].model_id != -1) {
        return ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[index].model_id].name;
    }
    return NULL;
}

// from lb1 legogame/gameai_unk.cpp
char *FUN_00442de0(u8 id) {
    i32 skipped = 0;
    if (id != 0xff) {
        if (g_itemTable->items != NULL && id < g_itemTable->count) {
            return g_itemTable->items[id].name;
        }
        i32 route = 0;
        while (CurrentStoryCList[route + skipped].model_id != -1 && route + skipped < 0x40) {
            if (IsSpecialRouteCharacterSkipped(((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name)) {
                ++skipped;
            } else {
                if (10 + route == id) {
                    return ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name;
                }
                ++route;
            }
        }
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp
extern "C" i32 LevelCharacterGlobalID(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL) {
        return CurrentStoryCList[index].model_id;
    }
    return -1;
}

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

struct CharItemsView {
    u8 pad0[0x16e - 0x0];
    i16 items[5];
};

struct CharItemsEntry {
    char pad0[0x24];
    CharItemsView *data;
    char pad28[0x48 - 0x28];
};

struct CharItemsSys {
    char pad0[0x20];
    CharItemsEntry *chars;
};

// from lb1 legogame/gameai_unk.cpp
// Name of one of a character's items (the item type starts with its name).
const char *FUN_00442f30(i32 charidx, i16 item) {
    if (item == -1) {
        return "NONE";
    }
    if (charidx < CHARCOUNT && item < 5) {
        const char *name = (const char *)PlayerItemType_Get005d2350(((CharItemsSys *)apicharsys)->chars[charidx].data->items[item]);
        if (name != NULL) {
            return name;
        }
    }
    return NULL;
}

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

// from lb1 legogame/gameai_unk.cpp
i16 FindCharItemByName(i32 charidx, const char *name) {
    if (NuStrICmp("NONE", name) == 0) {
        return -1;
    }
    if (charidx < CHARCOUNT && name != NULL) {
        i16 i = 0;
        do {
            const char *temp4 = (const char *)PlayerItemType_Get005d2350(((CharItemsSys *)apicharsys)->chars[charidx].data->items[i]);
            if (NuStrICmp(name, temp4) == 0) {
                return i;
            }
            i++;
        } while (i < 5);
    }
    return 0;
}

struct Unk443050Character {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

struct Unk443050CharSys {
    i32 count; // 0x00
    u8 pad4[0x20 - 0x4];
    Unk443050Character *characters; // 0x20
};

i32 FUN_00443050(char *name) {
    i32 i;
    if (StartupGameFlag0 != 0) {
        char *aliases[][2] = {
            {"GermanGoon_Cairo", "EnemyGoon_Cairo"},
            {"Arab_Digger", "Desert_Digger"},
            {"Arab_Masked", "Desert_Masked"},
            {"Arab_Monkeyman", "Desert_MonkeyMan"},
            {"Arab_Swordsman", "Desert_Swordsman"},
            {"Salah_Arab", "Salah_Desert"},
            {"IndianaJones_Arab", "IndianaJones_Disguised"},
            {"indianajones_GermanArmy", "indianajones_EnemyArmy"},
            {NULL, NULL},
        };
        for (i = 0; aliases[i][0] != NULL && aliases[i][1] != NULL; ++i) {
            if (NuStrICmp(aliases[i][0], name) == 0) {
                return FUN_00443050(aliases[i][1]);
            }
        }
    }
    for (i = 0; i < ((Unk443050CharSys *)apicharsys)->count; ++i) {
        if (NuStrICmp(name, ((Unk443050CharSys *)apicharsys)->characters[i].file) == 0) {
            return i;
        }
    }
    return -1;
}
struct GameObject_s;

char *FUN_004431d0(i32 id) {
    if (id != -1 && id < ((CharSysNameView *)apicharsys)->count) {
        return ((CharSysNameView *)apicharsys)->chars[id].name;
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterHGobj)
void *FUN_00443200(i32 id) {
    if (id != -1) {
        i16 model = ((CharSysNameView *)apicharsys)->model_index[id];
        if (model != -1) {
            return ((CharSysNameView *)apicharsys)->models[model].hierarchy;
        }
    }
    return NULL;
}

extern "C" i32 GameAIActionParseSpeed(char *name, u8 *speed) {
    if (NuStrICmp(name, "RUN") == 0) {
        *speed = 0;
        return 1;
    }
    if (NuStrICmp(name, "WALK") == 0) {
        *speed = 1;
        return 1;
    }
    if (NuStrICmp(name, "TIPTOE") == 0) {
        *speed = 2;
        return 1;
    }
    return 0;
}

struct GoalSpeedGameChar {
    u8 pad0[0x50 - 0x0];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    f32 run_speed;    // 0x58
};

struct GoalSpeedCharData {
    u8 pad0[0x24];
    GoalSpeedGameChar *game_character; // 0x24
};

struct GoalSpeedAI {
    u8 pad0[0x13f];
    u8 goal_speed_mode; // 0x13f
    u8 pad140[0x166 - 0x140];
    u8 path_flags; // 0x166
};

struct GoalSpeedObj {
    u8 pad0[4];
    GoalSpeedAI *ai; // 0x4
    u8 pad8[0x54 - 8];
    GoalSpeedCharData *character_data; // 0x54
};

extern "C" f32 GetCharacterGoalSpeed(GoalSpeedObj *object) {
    if (object == NULL || object->ai == NULL) {
        return 0.0f;
    }
    switch (object->ai->goal_speed_mode) {
        case 0:
            return object->character_data->game_character->run_speed * FRAMETIME;
        case 1:
            return object->character_data->game_character->walk_speed * FRAMETIME;
        case 2:
            return object->character_data->game_character->tiptoe_speed * FRAMETIME;
        default:
            return 0.0f;
    }
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_00443360(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->view_range;
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_00443390(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->hear_distance;
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_004433c0(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->max_view_height;
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_004433f0(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->min_view_height;
}

struct AISYS_s {
    u8 pad0[0x4];
    VARIPTR storage_end; // 0x04
    u8 pad8[0x21c - 0x8];
    struct AIPATHSYS_s *path_sys; // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    u8 pad228[0x1694 - 0x228];
    void *level_data; // 0x1694, "LEGO" block of the AI file
    u8 pad1698[0x16a0 - 0x1698];
    nugscn_s *scene; // 0x16a0
};

extern "C" GameObject_s *player;

// from saga-pc legogame/gameai.cpp
extern "C" GameObject_s *GetNamedAPIObject(AISYS_s *system_pointer, char *name) {
    AISYS_s *system;
    GameObject_s *object;
    AICREATURE_s *creature;
    i32 index;
    char player_name[64];
    system = system_pointer;
    object = NULL;
    if (system != NULL) {
        for (index = 0; index < HIGHGAMEOBJECT; index++) {
            if ((Obj[index].flags1fc & 1) == 0) {
                continue;
            }
            if (Obj[index].creature && Obj[index].b3c8 != 0xff) {
                creature = &system->creatures[Obj[index].b3c8];
                if (creature != NULL && NuStrICmp(creature->name, name) == 0) {
                    object = &Obj[index];
                    break;
                }
            }
            if (NuStrICmp(Obj[index].p54->file, name) == 0) {
                object = &Obj[index];
                break;
            }
        }
    }
    if (object != NULL) {
        return object;
    }
    if (NuStrICmp(name, "player") == 0) {
        object = player;
    } else if (NuStrICmp(name, "player_2") == 0) {
        object = player != Player[0] ? Player[0] : Player[1];
    } else {
        for (index = 0; index < 8; index++) {
            if (Player[index] == NULL) {
                continue;
            }
            sprintf(player_name, "Player%d", index);
            if (NuStrICmp(player_name, name) == 0) {
                object = Player[index];
                break;
            }
        }
    }
    if (object != NULL) {
        return object;
    }
    return NULL;
}

NUVEC *FUN_00443600(char *ctx, char *obj) {
    if (ctx == NULL || obj == NULL) {
        return NULL;
    }
    u8 idx = *(u8 *)(obj + 0x138);
    if (idx == 0xff) {
        return NULL;
    }
    if ((*(u32 *)(obj + 0x1f4) & 8) == 0) {
        char *e = *(char **)(ctx + 0x224) + idx * 0xa8;
        u8 b = *(u8 *)(obj + 0x149);
        NUVEC v;
        v.x = (f32)((b + 1) / 2) * *(f32 *)(e + 0x5c);
        if (b & 1) {
            v.x = -v.x;
        }
        v.y = 0.0f;
        v.z = (f32) * (u8 *)(obj + 0x14a) * -*(f32 *)(e + 0x60);
        NuVecRotateY(&v, &v, *(i32 *)(e + 0x2c));
        NuVecAdd((NUVEC *)(obj + 0xf8), &v, (NUVEC *)(e + 0x20));
        *(u32 *)(obj + 0x1f4) |= 8;
    }
    return (NUVEC *)(obj + 0xf8);
}

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

void FUN_00443710(char *obj, i32 version) {
    char tag[8];
    VARIPTR cursor;
    i32 i;
    i32 j;
    i32 k;
    if (version <= 11 && *(u8 **)(obj + 0x21c) != NULL) {
        for (i = 0; i < **(u8 **)(obj + 0x21c); i++) {
            char *ent = (*(char ***)(*(char **)(obj + 0x21c) + 4))[i];
            for (j = 0; j < *(u16 *)(ent + 0x12); j++) {
                i32 *slot = (i32 *)(*(char **)(ent + 0x80) + j * 0x28);
                for (k = 0; k < 2; k++) {
                    slot[k] = 0;
                    slot[k + 2] = 0;
                }
            }
        }
    }
    i32 len = EdFileReadChar();
    if (len != 0 && len <= 8) {
        EdFileRead(tag, len);
        if (NuStrICmp(tag, "LEGO") == 0) {
            EdFileReadInt();
            *(void **)(obj + 0x1694) = AISysBufferAlloc(&cursor, (VARIPTR *)(obj + 4), 4);
        }
    }
}

extern "C++" i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern "C++" void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle, struct AIPATHINFO_s *path_info, i32 set_on_surface);
void ResetPlayerMoves(GameObject_s *object_);

// from lb1 batman/gameai_unk.cpp
i32 FUN_00443850(GameObject_s *ai) {
    if (ai->b257 == 0 && !(((GoalSpeedObj *)ai)->ai->path_flags & 1) && (ai->flags1fc & 0x2000) && !(ai->p54->model_flags & 0x400000)) {
        if ((u8)ai->objptr->b9db != 0x2b && ai->objptr->p1158 == 0 && ai->respawn_timer > 2.0f) {
            if (!(ai->p54->model_flags & 0x200000)) {
                StartBigJump(ai->objptr, &ai->respawn_position, 0, 0.5f, 1.0f, 0, 0);
                return 0;
            }
            ai->v8c = ai->respawn_position;
            ai->position = ai->respawn_position;
            ai->velocity = v000;
            ResetPlayerMoves(ai->objptr);
            ai->respawn_timer = 0.0f;
        }
    }
    return 0;
}

// from lb1 batman/gameai_unk.cpp
i32 AIBigJumpToDestination(GameObject_s *ai, nuvec_s *destination) {
    if (destination != NULL && ai != NULL && ai->objptr != NULL && ai->b257 == 0 && (u8)ai->objptr->b9db != 0x2b) {
        if (ai->objptr->p1158 != 0) {
            SnapCreaturePos(ai->objptr, destination, 0, NULL, 0);
        } else if (!(ai->p54->model_flags & 0x200000)) {
            StartBigJump(ai->objptr, destination, 0, 0.5f, 1.0f, 0, 0);
        } else {
            ai->v8c = *destination;
            ai->position = *destination;
            ai->velocity = v000;
            ResetPlayerMoves(ai->objptr);
            ai->respawn_timer = 0.0f;
        }
    }
    return 1;
}

extern "C" i32 EquivalentObject_Find(WORLDINFO_s *world, nuhspecial_s *special);

// from saga-pc legogame/gameai.cpp
extern "C" i32 GameFindAlternativeSpecialObject(AISYS_s *system, nuhspecial_s *special) {
    return EquivalentObject_Find(WorldInfo_CurrentlyActive(), special);
}

// from saga-pc legogame/gameai.cpp
extern "C" GameObject_s *GameAPIOBJECTFromObjID(u8 object_id) {
    GameObject_s *object;
    u32 flags;
    if (object_id < HIGHGAMEOBJECT) {
        object = &Obj[object_id];
        flags = object->flags1fc;
        if ((flags & 1) == 0) {
            return NULL;
        }
        if ((flags & 0x1000) == 0 && object->b3ce != 3) {
            return NULL;
        }
        if (object->b257 != 0 && !(object->f1544 > 0.0f)) {
            return NULL;
        }
        return object;
    }
    return NULL;
}

extern "C" i32 StartupGameFlag1;
extern "C" i32 (*AIPathCnxHelperSysInitFn)(void *);
extern "C" void Indy_GameAISysInit(void);
extern "C" void StarWars_GameAISysInit(void);
extern "C" void Batman_GameAISysInit(void);

// from saga-pc legogame/gameai.cpp
extern "C" void GameAISysSetGame(void) {
    AIPathCnxHelperSysInitFn = NULL;
    if (StartupGameFlag0 != 0) {
        Indy_GameAISysInit();
    } else if (StartupGameFlag1 != 0) {
        StarWars_GameAISysInit();
    } else {
        Batman_GameAISysInit();
    }
}

struct AISYS;
struct APIOBJECT;
struct AIPACKET;

typedef struct AIACTIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    u8 pad8;       // 0x8
    u8 registered; // 0x9
    u16 id;        // 0xa
} AIACTIONENTRY;

typedef struct AICONDITIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    void *init_fn; // 0x8
} AICONDITIONENTRY;

struct Packet_448f20;
f32 Condition_GlynTest(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *str, void *data);
f32 Condition_Active(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GotGun(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_PrefersBrawling(void *system, void *process, Packet_448f20 *packet, char *name, void *argument);
f32 Condition_IsAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsAliveInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IsOnScreen(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsOnScreenInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OffScreenTimer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OffScreenTimerInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnObjectInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnSameObjectAsPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerOnObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerOnObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerLocatorRangeXZ(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Batman_Condition_LocatorRangeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnGround(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InMud(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerOnElephantInWater(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_RidingElephantInWaterInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenAlerted(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerOnGround(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_SpawnCount(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BehindCamera(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_LocatorOnScreen(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_LocatorOnScreenInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_Blocking(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeenHit(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenHitInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenHitByBatarang(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenHitByBatarangInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenHitByWhip(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenHitByWhipInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_HoverPhase(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HitPoints(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_HitPointsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnDynamicGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnDynamicGrappleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnGrappleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_XPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_XYZPosInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_YPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ZPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerXPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerYPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerZPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CollidingWithOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CollidingWithObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Colliding(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstacleAtStart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ObstacleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ObstacleAtEnd(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstaclePlaying(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ObstaclePlayingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
void *Condition_GizSpecialInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ObstacleLockedOpen(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ObstacleOpenedByPlayerInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ObstacleLockedShut(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForceAtStart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ForceInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ForceAtEnd(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstacleOpenedByPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstacleOpenedByEitherPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NearestPartyRangeToOrigin(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AnimationFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AnimationFinishedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerPullingLever(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerUsingPanel(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerUsingTechno(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerWearingHelmet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PartyUnderCover(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NumBaddiesThatCanSeePlayers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerUsingForce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_UsingForceInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerUsingForce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_UsingForce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OnForcePlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnForcePlatformInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerOnForcePlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerOnForcePlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForceBeingUsed(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForcePushing(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ForcePushingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_TurretAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_TurretAliveInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerDeflectingPart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForceComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ForceCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ForceFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_BuildItComplete(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
void *Condition_BuildItCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_DigComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_DigCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BlowupBlownup(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BlowupInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BlowupBeenPickedUp(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BlowupBeenPickedUpInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IAmA(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IAmAInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OpponentIsA(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OpponentIsAInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OpponentIsAThreat(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentJustPickedUpWeapon(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeenHitBy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_BeenHitByInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IAmAGoody(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmABaddy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmANeutral(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmAGoodieBaddie(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmAPartyCharacter(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerIs(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_EitherPlayerIsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_Player1Is(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Player2Is(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IsSetAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsSetAliveInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_NumInSetAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Context(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_InContextInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerInContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InLayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_InLayerInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OpponentInLayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Player2Active(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_NumBaddies(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
void *Condition_NumBaddiesInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
extern "C" f32 Condition_NumForceObjects(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_NumForceObjectsInit(AISYS *system, char *name, AISCRIPT *unused2);
extern "C" f32 Condition_BeenToLevel(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_BeenToLevelInit(AISYS *system, char *name, AISCRIPT *script);
extern "C" f32 Condition_LastLevel(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_LastLevelInit(AISYS *system, char *name, AISCRIPT *unused2);
extern "C" f32 Condition_Message(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_MessageInit(AISYS *system, char *name, AISCRIPT *script);
f32 Condition_ScriptParam(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ScriptParamInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutSceneStarted(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutSceneStartedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutSceneFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutSceneFinishedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutSceneExists(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutSceneExistsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerInSock(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_PlayerInSockInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutScenePlaying(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutScenePlayingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_RigidAnimFrame(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_RigidAnimFrameInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_SockDistanceToPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_SockDistanceToOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_SockXDistanceToPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerDistanceAlongSock(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_FurthestPlayerDistanceAlongSock(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_FinishedSpline(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CurrentHintId(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HintAvailable(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_HintAvailableInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_HintComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_Freeplay(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" f32 Condition_Indy(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
f32 Condition_MissionMode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_MissionWon(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ChallengeMode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PSP(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AIOverrideControl(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AIOverrideControlInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BoltsDontGetDeflectedBack(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CheatProgress(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BigJumpComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_RespawnLocatorIs(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_RespawnLocatorIsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
extern "C" f32 Condition_InMiniCut(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
f32 Condition_MaulShouldRunAway(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_DropBackInTimer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HelpWithTriggers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HelpWithCarry(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerPushingSpinner(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" void *Condition_EitherPlayerPushingSpinnerInit(AISYS *system, char *name, AISCRIPT *script);
f32 Condition_CharacterRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CharacterRangeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenSpawned(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_LastAttackerRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_LastAttackerIsActivePlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PartyContainsDroids(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CannotReachDestination(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_TakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_TakenOverInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeenTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenTakenOverInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnSpeederBike(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnSpeederBikeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_UnderPlayerControl(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_UnderPlayerControlInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CharacterExists(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CharacterExistsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CharacterTypeExists(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CharacterTypeExistsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_GotLocatorInSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_GotLocatorInSetInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_LocatorIsFirstInSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GotOpponentLOS(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EmptyTakeOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HasTakeOverTarget(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_TakeOverRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_TakeOverTargetInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_TakeOverTargetInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerInMyTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GotVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IsVisible(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsVisibleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_MySet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ScreenWipe(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmPlayer2(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HeadTurnRestricted(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ShopActive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Side(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_SideInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_NearestPartyRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NearestPartyXZRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentToPlayerRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentPathPosRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentRangeY(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GizmoOutput0(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_GizmoOutputInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_GizmoOutput1(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GizmoOutput2(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_GizmoOutput3(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" f32 Condition_GizmoVisibility(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_GizmoVisibilityInit(AISYS *system, char *name, AISCRIPT *script);
extern "C" f32 Condition_AngleAboutMyLocatorToPlayer(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char *unused3,
                                                     void *argument);
extern "C" void *Condition_AngleAboutMyLocatorToPlayerInit(AISYS *unused0, char *name, AISCRIPT *unused2);
extern "C" f32 Condition_AnimSpeedMul(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" f32 Condition_PickupBeenTurnedOn(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_PickupBeenTurnedOnInit(AISYS *system, char *name, AISCRIPT *script);
extern "C" f32 Condition_FlowBoxComplete(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_FlowBoxCompleteInit(AISYS *system, char *name, AISCRIPT *script);
f32 Condition_CanHearRadio(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeingTowed(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_MusicOn(void *system, void *process, void *packet, char *name, void *argument);
extern "C" f32 Condition_CharacterLoaded(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
void *Condition_CharacterLoadedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_AreaComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AreaCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ShouldAttackOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InSwamp(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InSameTriggerAreaAsNearestPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NetworkGameOnGoing(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InHubArea(struct AISYS_s *, void *, struct AIPACKET_s *, char *, i32);
void *Condition_InHubAreaInit(struct AISYS *, char *, struct AISCRIPT_s *);
f32 Condition_BandDoor(struct AISYS_s *, void *, struct AIPACKET_s *, char *, i32);
i32 FUN_004a50e0(char *, char *);
f32 Condition_EitherPlayerSuperCarrying(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_EitherPlayerSuperCarryingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IsContextAnimationFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ContextAnimationFrame(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OnRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AnyPartyOnRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NumberOfActiveSwords(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_MonkeyHasBanana(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IsCarryingPlayerItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsCarryingPlayerItemInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 FUN_0044e040(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AnyPartyInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AnyPartyInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IAmWoozy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ImAGirl(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CanGetToNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CanGetToNodeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerCanGetToNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);

AICONDITIONENTRY_s g_unk0090d6b8[203] = {
    {"GlynTest", (void *)Condition_GlynTest},
    {"Debug", (void *)Condition_Debug},
    {"Active", (void *)Condition_Active},
    {"GotGun", (void *)Condition_GotGun},
    {"PrefersBrawling", (void *)Condition_PrefersBrawling},
    {"IsAlive", (void *)Condition_IsAlive, (void *)Condition_IsAliveInit},
    {"IsOnScreen", (void *)Condition_IsOnScreen, (void *)Condition_IsOnScreenInit},
    {"OffScreenTimer", (void *)Condition_OffScreenTimer, (void *)Condition_OffScreenTimerInit},
    {"OnObject", (void *)Condition_OnObject, (void *)Condition_OnObjectInit},
    {"OnSameObjectAsPlayer", (void *)Condition_OnSameObjectAsPlayer},
    {"PlayerOnObject", (void *)Condition_PlayerOnObject, (void *)Condition_OnObjectInit},
    {"EitherPlayerOnObject", (void *)Condition_EitherPlayerOnObject, (void *)Condition_OnObjectInit},
    {"EitherPlayerLocatorRangeXZ", (void *)Condition_EitherPlayerLocatorRangeXZ, (void *)Batman_Condition_LocatorRangeInit},
    {"OnGround", (void *)Condition_OnGround},
    {"InMud", (void *)Condition_InMud},
    {"RidingElephantInWater", (void *)Condition_PlayerOnElephantInWater, (void *)Condition_RidingElephantInWaterInit},
    {"BeenAlerted", (void *)Condition_BeenAlerted},
    {"PlayerOnGround", (void *)Condition_PlayerOnGround},
    {"SpawnCount", (void *)Condition_SpawnCount},
    {"BehindCamera", (void *)Condition_BehindCamera},
    {"LocatorOnScreen", (void *)Condition_LocatorOnScreen, (void *)Condition_LocatorOnScreenInit},
    {"Blocking", (void *)Condition_Blocking},
    {"BeenHit", (void *)Condition_BeenHit, (void *)Condition_BeenHitInit},
    {"BeenHitByBatarang", (void *)Condition_BeenHitByBatarang, (void *)Condition_BeenHitByBatarangInit},
    {"BeenHitByWhip", (void *)Condition_BeenHitByWhip, (void *)Condition_BeenHitByWhipInit},
    {"HoverPhase", (void *)Condition_HoverPhase},
    {"HitPoints", (void *)Condition_HitPoints, (void *)Condition_HitPointsInit},
    {"OnDynamicGrapple", (void *)Condition_OnDynamicGrapple, (void *)Condition_OnDynamicGrappleInit},
    {"OnGrapple", (void *)Condition_OnGrapple, (void *)Condition_OnGrappleInit},
    {"XPos", (void *)Condition_XPos, (void *)Condition_XYZPosInit},
    {"YPos", (void *)Condition_YPos, (void *)Condition_XYZPosInit},
    {"ZPos", (void *)Condition_ZPos, (void *)Condition_XYZPosInit},
    {"PlayerXPos", (void *)Condition_PlayerXPos},
    {"PlayerYPos", (void *)Condition_PlayerYPos},
    {"PlayerZPos", (void *)Condition_PlayerZPos},
    {"CollidingWithOpponent", (void *)Condition_CollidingWithOpponent},
    {"CollidingWithObject", (void *)Condition_CollidingWithObject},
    {"Colliding", (void *)Condition_Colliding},
    {"ObstacleAtStart", (void *)Condition_ObstacleAtStart, (void *)Condition_ObstacleInit},
    {"ObstacleAtEnd", (void *)Condition_ObstacleAtEnd, (void *)Condition_ObstacleInit},
    {"ObstaclePlaying", (void *)Condition_ObstaclePlaying, (void *)Condition_ObstaclePlayingInit},
    {"SpecialAtStart", (void *)Condition_ObstacleAtStart, (void *)Condition_GizSpecialInit},
    {"SpecialAtEnd", (void *)Condition_ObstacleAtEnd, (void *)Condition_GizSpecialInit},
    {"ObstacleLockedOpen", (void *)Condition_ObstacleLockedOpen, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ObstacleLockedShut", (void *)Condition_ObstacleLockedShut, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ForceAtStart", (void *)Condition_ForceAtStart, (void *)Condition_ForceInit},
    {"ForceAtEnd", (void *)Condition_ForceAtEnd, (void *)Condition_ForceInit},
    {"ObstacleOpenedByPlayer", (void *)Condition_ObstacleOpenedByPlayer, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ObstacleOpenedByEitherPlayer", (void *)Condition_ObstacleOpenedByEitherPlayer, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"NearestPartyRangeToOrigin", (void *)Condition_NearestPartyRangeToOrigin},
    {"AnimationFinished", (void *)Condition_AnimationFinished, (void *)Condition_AnimationFinishedInit},
    {"EitherPlayerPullingLever", (void *)Condition_EitherPlayerPullingLever},
    {"EitherPlayerUsingPanel", (void *)Condition_EitherPlayerUsingPanel},
    {"EitherPlayerUsingTechno", (void *)Condition_EitherPlayerUsingTechno},
    {"EitherPlayerWearingHelmet", (void *)Condition_EitherPlayerWearingHelmet},
    {"PartyUnderCover", (void *)Condition_PartyUnderCover},
    {"NumBaddiesThatCanSeePlayers", (void *)Condition_NumBaddiesThatCanSeePlayers},
    {"PlayerUsingForce", (void *)Condition_PlayerUsingForce, (void *)Condition_UsingForceInit},
    {"EitherPlayerUsingForce", (void *)Condition_EitherPlayerUsingForce, (void *)Condition_UsingForceInit},
    {"UsingForce", (void *)Condition_UsingForce, (void *)Condition_UsingForceInit},
    {"OnForcePlatform", (void *)Condition_OnForcePlatform, (void *)Condition_OnForcePlatformInit},
    {"PlayerOnForcePlatform", (void *)Condition_PlayerOnForcePlatform, (void *)Condition_OnForcePlatformInit},
    {"EitherPlayerOnForcePlatform", (void *)Condition_EitherPlayerOnForcePlatform, (void *)Condition_OnForcePlatformInit},
    {"ForceBeingUsed", (void *)Condition_ForceBeingUsed, (void *)Condition_UsingForceInit},
    {"ForcePushing", (void *)Condition_ForcePushing, (void *)Condition_ForcePushingInit},
    {"TurretAlive", (void *)Condition_TurretAlive, (void *)Condition_TurretAliveInit},
    {"PlayerDeflectingPart", (void *)Condition_PlayerDeflectingPart},
    {"ForceComplete", (void *)Condition_ForceComplete, (void *)Condition_ForceCompleteInit},
    {"ForceFinished", (void *)Condition_ForceFinished, (void *)Condition_ForceCompleteInit},
    {"BuildItComplete", (void *)Condition_BuildItComplete, (void *)Condition_BuildItCompleteInit},
    {"DigComplete", (void *)Condition_DigComplete, (void *)Condition_DigCompleteInit},
    {"BlowupBlownup", (void *)Condition_BlowupBlownup, (void *)Condition_BlowupInit},
    {"BlowupBeenPickedUp", (void *)Condition_BlowupBeenPickedUp, (void *)Condition_BlowupBeenPickedUpInit},
    {"IAmA", (void *)Condition_IAmA, (void *)Condition_IAmAInit},
    {"OpponentIsA", (void *)Condition_OpponentIsA, (void *)Condition_OpponentIsAInit},
    {"OpponentIsAThreat", (void *)Condition_OpponentIsAThreat},
    {"OpponentJustPickedUpWeapon", (void *)Condition_OpponentJustPickedUpWeapon},
    {"BeenHitBy", (void *)Condition_BeenHitBy, (void *)Condition_BeenHitByInit},
    {"IAmAGoody", (void *)Condition_IAmAGoody},
    {"IAmABaddy", (void *)Condition_IAmABaddy},
    {"IAmANeutral", (void *)Condition_IAmANeutral},
    {"IAmAGoodyBaddy", (void *)Condition_IAmAGoodieBaddie},
    {"IAmAPartyCharacter", (void *)Condition_IAmAPartyCharacter},
    {"EitherPlayerIs", (void *)Condition_EitherPlayerIs, (void *)Condition_EitherPlayerIsInit},
    {"Player1Is", (void *)Condition_Player1Is, (void *)Condition_EitherPlayerIsInit},
    {"Player2Is", (void *)Condition_Player2Is, (void *)Condition_EitherPlayerIsInit},
    {"IsSetAlive", (void *)Condition_IsSetAlive, (void *)Condition_IsSetAliveInit},
    {"NumInSetAlive", (void *)Condition_NumInSetAlive, (void *)Condition_IsSetAliveInit},
    {"Context", (void *)Condition_Context},
    {"InContext", (void *)Condition_InContext, (void *)Condition_InContextInit},
    {"EitherPlayerInContext", (void *)Condition_EitherPlayerInContext, (void *)Condition_InContextInit},
    {"OpponentContext", (void *)Condition_OpponentContext, (void *)Condition_InContextInit},
    {"InLayer", (void *)Condition_InLayer, (void *)Condition_InLayerInit},
    {"OpponentInLayer", (void *)Condition_OpponentInLayer, (void *)Condition_InLayerInit},
    {"Player2Active", (void *)Condition_Player2Active},
    {"NumBaddies", (void *)Condition_NumBaddies, (void *)Condition_NumBaddiesInit},
    {"NumForceObjects", (void *)Condition_NumForceObjects, (void *)Condition_NumForceObjectsInit},
    {"BeenToLevel", (void *)Condition_BeenToLevel, (void *)Condition_BeenToLevelInit},
    {"LastLevel", (void *)Condition_LastLevel, (void *)Condition_LastLevelInit},
    {"Message", (void *)Condition_Message, (void *)Condition_MessageInit},
    {"ScriptParam", (void *)Condition_ScriptParam, (void *)Condition_ScriptParamInit},
    {"CutSceneStarted", (void *)Condition_CutSceneStarted, (void *)Condition_CutSceneStartedInit},
    {"CutSceneFinished", (void *)Condition_CutSceneFinished, (void *)Condition_CutSceneFinishedInit},
    {"CutSceneExists", (void *)Condition_CutSceneExists, (void *)Condition_CutSceneExistsInit},
    {"PlayerInSock", (void *)Condition_PlayerInSock, (void *)Condition_PlayerInSockInit},
    {"CutScenePlaying", (void *)Condition_CutScenePlaying, (void *)Condition_CutScenePlayingInit},
    {"RigidAnimFrame", (void *)Condition_RigidAnimFrame, (void *)Condition_RigidAnimFrameInit},
    {"SockDistanceToPlayer", (void *)Condition_SockDistanceToPlayer},
    {"SockDistanceToOpponent", (void *)Condition_SockDistanceToOpponent},
    {"SockXDistanceToPlayer", (void *)Condition_SockXDistanceToPlayer},
    {"PlayerDistanceAlongSock", (void *)Condition_PlayerDistanceAlongSock},
    {"FurthestPlayerDistanceAlongSock", (void *)Condition_FurthestPlayerDistanceAlongSock},
    {"FinishedSpline", (void *)Condition_FinishedSpline},
    {"CurrentHintId", (void *)Condition_CurrentHintId},
    {"HintAvailable", (void *)Condition_HintAvailable, (void *)Condition_HintAvailableInit},
    {"HintComplete", (void *)Condition_HintComplete, (void *)Condition_HintAvailableInit},
    {"Freeplay", (void *)Condition_Freeplay},
    {"Indy", (void *)Condition_Indy},
    {"MissionMode", (void *)Condition_MissionMode},
    {"MissionWon", (void *)Condition_MissionWon},
    {"ChallengeMode", (void *)Condition_ChallengeMode},
    {"PSP", (void *)Condition_PSP},
    {"AIOverrideControl", (void *)Condition_AIOverrideControl, (void *)Condition_AIOverrideControlInit},
    {"BoltsDontGetDeflectedBack", (void *)Condition_BoltsDontGetDeflectedBack},
    {"CheatProgress", (void *)Condition_CheatProgress},
    {"BigJumpComplete", (void *)Condition_BigJumpComplete},
    {"RespawnLocatorIs", (void *)Condition_RespawnLocatorIs, (void *)Condition_RespawnLocatorIsInit},
    {"InMiniCut", (void *)Condition_InMiniCut},
    {"MaulShouldRunAway", (void *)Condition_MaulShouldRunAway},
    {"DropBackInTimer", (void *)Condition_DropBackInTimer},
    {"HelpWithTriggers", (void *)Condition_HelpWithTriggers},
    {"HelpWithCarry", (void *)Condition_HelpWithCarry},
    {"EitherPlayerPushingSpinner", (void *)Condition_EitherPlayerPushingSpinner, (void *)Condition_EitherPlayerPushingSpinnerInit},
    {"CharacterRange", (void *)Condition_CharacterRange, (void *)Condition_CharacterRangeInit},
    {"BeenSpawned", (void *)Condition_BeenSpawned},
    {"LastAttackerRange", (void *)Condition_LastAttackerRange},
    {"LastAttackerIsActivePlayer", (void *)Condition_LastAttackerIsActivePlayer},
    {"PartyContainsDroids", (void *)Condition_PartyContainsDroids},
    {"CannotReachDestination", (void *)Condition_CannotReachDestination},
    {"TakenOver", (void *)Condition_TakenOver, (void *)Condition_TakenOverInit},
    {"PlayerTakenOver", (void *)Condition_PlayerTakenOver},
    {"EitherPlayerTakenOver", (void *)Condition_EitherPlayerTakenOver},
    {"BeenTakenOver", (void *)Condition_BeenTakenOver, (void *)Condition_BeenTakenOverInit},
    {"OnSpeederBike", (void *)Condition_OnSpeederBike, (void *)Condition_OnSpeederBikeInit},
    {"UnderPlayerControl", (void *)Condition_UnderPlayerControl, (void *)Condition_UnderPlayerControlInit},
    {"CharacterExists", (void *)Condition_CharacterExists, (void *)Condition_CharacterExistsInit},
    {"CharacterTypeExists", (void *)Condition_CharacterTypeExists, (void *)Condition_CharacterTypeExistsInit},
    {"GotLocatorInSet", (void *)Condition_GotLocatorInSet, (void *)Condition_GotLocatorInSetInit},
    {"LocatorIsFirstInSet", (void *)Condition_LocatorIsFirstInSet},
    {"GotOpponentLOS", (void *)Condition_GotOpponentLOS},
    {"EmptyTakeOver", (void *)Condition_EmptyTakeOver},
    {"HasTakeOverTarget", (void *)Condition_HasTakeOverTarget},
    {"TakeOverRange", (void *)Condition_TakeOverRange},
    {"TakeOverTargetInTriggerArea", (void *)Condition_TakeOverTargetInTriggerArea, (void *)Condition_TakeOverTargetInTriggerAreaInit},
    {"EitherPlayerInMyTriggerArea", (void *)Condition_EitherPlayerInMyTriggerArea},
    {"GotVictim", (void *)Condition_GotVictim},
    {"IsVisible", (void *)Condition_IsVisible, (void *)Condition_IsVisibleInit},
    {"MySet", (void *)Condition_MySet},
    {"ScreenWipe", (void *)Condition_ScreenWipe},
    {"IAmPlayer2", (void *)Condition_IAmPlayer2},
    {"HeadTurnRestricted", (void *)Condition_HeadTurnRestricted},
    {"ShopActive", (void *)Condition_ShopActive},
    {"Side", (void *)Condition_Side, (void *)Condition_SideInit},
    {"NearestPartyRange", (void *)Condition_NearestPartyRange},
    {"NearestPartyXZRange", (void *)Condition_NearestPartyXZRange},
    {"OpponentToPlayerRange", (void *)Condition_OpponentToPlayerRange},
    {"OpponentPathPosRange", (void *)Condition_OpponentPathPosRange},
    {"OpponentRangeY", (void *)Condition_OpponentRangeY},
    {"GizmoOutput0", (void *)Condition_GizmoOutput0, (void *)Condition_GizmoOutputInit},
    {"GizmoOutput1", (void *)Condition_GizmoOutput1, (void *)Condition_GizmoOutputInit},
    {"GizmoOutput2", (void *)Condition_GizmoOutput2, (void *)Condition_GizmoOutputInit},
    {"GizmoOutput3", (void *)Condition_GizmoOutput3, (void *)Condition_GizmoOutputInit},
    {"GizmoVisibility", (void *)Condition_GizmoVisibility, (void *)Condition_GizmoVisibilityInit},
    {"AngleAboutMyLocatorToPlayer", (void *)Condition_AngleAboutMyLocatorToPlayer, (void *)Condition_AngleAboutMyLocatorToPlayerInit},
    {"AnimSpeedMul", (void *)Condition_AnimSpeedMul},
    {"PickupBeenTurnedOn", (void *)Condition_PickupBeenTurnedOn, (void *)Condition_PickupBeenTurnedOnInit},
    {"FlowBoxComplete", (void *)Condition_FlowBoxComplete, (void *)Condition_FlowBoxCompleteInit},
    {"CanHearRadio", (void *)Condition_CanHearRadio},
    {"BeingTowed", (void *)Condition_BeingTowed},
    {"MusicOn", (void *)Condition_MusicOn},
    {"CharacterLoaded", (void *)Condition_CharacterLoaded, (void *)Condition_CharacterLoadedInit},
    {"AreaComplete", (void *)Condition_AreaComplete, (void *)Condition_AreaCompleteInit},
    {"ShouldAttackOpponent", (void *)Condition_ShouldAttackOpponent},
    {"InSwamp", (void *)Condition_InSwamp},
    {"InSameTriggerAreaAsNearestPlayer", (void *)Condition_InSameTriggerAreaAsNearestPlayer},
    {"NetworkGameOnGoing", (void *)Condition_NetworkGameOnGoing},
    {"InHubArea", (void *)Condition_InHubArea, (void *)Condition_InHubAreaInit},
    {"INDY_InHubArea", (void *)Condition_BandDoor, (void *)FUN_004a50e0},
    {"EitherPlayerSuperCarrying", (void *)Condition_EitherPlayerSuperCarrying, (void *)Condition_EitherPlayerSuperCarryingInit},
    {"IsContextAnimationFinished", (void *)Condition_IsContextAnimationFinished},
    {"ContextAnimationFrame", (void *)Condition_ContextAnimationFrame},
    {"OnRideObject", (void *)Condition_OnRideObject},
    {"AnyPartyOnRideObject", (void *)Condition_AnyPartyOnRideObject},
    {"NumberOfActiveSwords", (void *)Condition_NumberOfActiveSwords},
    {"MonkeyHasBanana", (void *)Condition_MonkeyHasBanana},
    {"IsCarryingPlayerItem", (void *)Condition_IsCarryingPlayerItem, (void *)Condition_IsCarryingPlayerItemInit},
    {"MonkeyBeenUsed", (void *)FUN_0044e040},
    {"AnyPartyInTriggerArea", (void *)Condition_AnyPartyInTriggerArea, (void *)Condition_AnyPartyInTriggerAreaInit},
    {"IAmWoozy", (void *)Condition_IAmWoozy},
    {"ImAGirl", (void *)Condition_ImAGirl},
    {"CanGetToNode", (void *)Condition_CanGetToNode, (void *)Condition_CanGetToNodeInit},
    {"PlayerCanGetToNode", (void *)Condition_PlayerCanGetToNode, (void *)Condition_CanGetToNodeInit},
    {0}};

extern "C" i32 Action_CameraCut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                f32 dt);
extern "C" i32 Action_EndCameraCut(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                   i32 first_time, f32 dt);
extern "C" i32 Action_Activate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DeActivate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_GoToLevelPath(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetPath(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6);
i32 Action_GoToOriginalPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SnapToLocator(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                    f32 dt);
i32 Batman_Action_SetLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetLocatorSet(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SnapToOrigin(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
extern "C" i32 Action_BigJumpToLocator(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6);
extern "C" i32 Action_BigJump(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetDoomedEscapeLocator(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                             i32 first_time, f32 elapsed);
extern "C" i32 Action_SnapToPosition(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SnapToSockPosition(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_ContextSetAnimation(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_AnimTimeRandom(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 delta);
extern "C" i32 Action_CanOpenDoors(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanShootOffScreen(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                        i32 first_time, f32 elapsed);
extern "C" i32 Action_KeepWeaponOut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SnapWeaponOut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_ResetContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_PrefersPlayers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetBoltsDontGetDeflectedBack(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanShootObstructions(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UseBigJumpToJump(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetTaggable(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                  f32 delta);
extern "C" i32 Action_CatchUpForbidden(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CannotDropIn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanAttack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_NotWithParty(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_TakeDamage(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                 f32 dt);
extern "C" i32 Action_TagCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                   f32 delta);
extern "C" i32 Action_CanHitForceObjects(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                         f32 param_6);
extern "C" i32 Action_AlwaysBackFlip(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_PlayerSpeederHack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetAnimSpeedMul(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                      i32 first_time, f32 elapsed);
extern "C" i32 Action_SetSide(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6);
extern "C" i32 Action_SetStateArea(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                   f32 dt);
extern "C" i32 Action_SetOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_AttackOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_EngageOpponent(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6);
extern "C" i32 Action_ShootAtOpponent(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_EngageObject(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
i32 Action_GrabVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_EatVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ReleaseVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_CanDefend(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DontAimAt(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanUseWeapon(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetBoss(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_UpdateSockPos(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_UseForce(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first, f32 dt);
extern "C" i32 Action_TriggerBlowUp(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6);
extern "C" i32 Action_ForcePush(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DeflectPlayersPart(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_Kill(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_Explode(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetScriptState(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetAIOverrideControl(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                           i32 first_time, f32 elapsed);
extern "C" i32 Action_SetLastSafePathPos(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_SetDontMove(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DontSetStoppedFlag(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_PressSpecialButton(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_PressTagButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_PressActionButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_UseWeapon(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetIgnorePlayerItemsTargetting(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc,
                                                     i32 flags, f32 time);
extern "C" i32 Action_SetInvulnerable(struct AISYS *sys_, struct AISCRIPTPROCESS_s *process_, struct AIPACKET *packet_, char **args,
                                      i32 argc, i32 flags, f32 time);
extern "C" i32 Action_GameDontPush(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
extern "C" i32 Action_DontAvoidCharacter(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_PressJumpButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_AddToSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetSpline(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetControlSystem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetZeroAcceleration(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_FollowDirection(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                      f32 elapsed);
i32 Action_BreakFormation(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_FormationMove(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SelectRandomSpline(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_CreateSplineCreatures(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_Launch(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                             f32 elapsed);
extern "C" i32 Action_SetCurrentSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                      i32 first_time, f32 elapsed);
extern "C" i32 Action_SetRunSpeed(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                  i32 first_time, f32 elapsed);
extern "C" i32 Action_SetWalkSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                                   f32 elapsed);
extern "C" i32 Action_SetHitPoints(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                   f32 dt);
extern "C" i32 Action_SetShieldHitPoints(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_SetMessage(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *unused2, char **params, i32 count, i32 first_time,
                                 f32 unused6);
i32 Action_CopyMessage(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetScriptParam(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddPart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddPartDebris(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddExplosion(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_LaunchGuidedMissile(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetHoverPhase(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6);
extern "C" i32 Action_UseCurrentSpeed(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                      i32 first_time, f32 elapsed);
extern "C" i32 Action_SetMaxMovementRange(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                          i32 first_time, f32 elapsed);
extern "C" i32 Action_SetDefaultMovementRange(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                              i32 first_time, f32 elapsed);
extern "C" i32 Action_SetGravityHeight(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_ApplyGravity(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_ConveyorOverride(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_IgnoreShoveSystem(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CannotBeSeen(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CannotBeForcedBack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_CanTurn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_NoIdleSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                  f32 param_6);
i32 Action_SetVisibility(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SpecialObjSetPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_EnableSock(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                 f32 param_6);
extern "C" i32 Action_AddDebris(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                f32 param_6);
extern "C" i32 Action_JudderGameCamera(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6);
i32 Action_CameraShake(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_ResetGameCamera(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_PlayCutScene(AISYS *unused0, AISCRIPTPROCESS *unused1, AIPACKET *unused2, char **params, i32 param_count,
                                   i32 first_time, f32 unused6);
extern "C" i32 Action_SetLevelPath(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
extern "C" i32 Action_ImmuneToKillTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_ImmuneToBolts(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_Respawnable(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                  f32 param_6);
extern "C" i32 Action_SetPathCnxFlag(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                     i32 first_time, f32 param_6);
extern "C" i32 Action_SetHint(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6);
extern "C" i32 Action_SetHintComplete(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_CancelHint(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                 f32 param_6);
i32 Action_CnxController(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CnxHelper(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_PlaySfx(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                              f32 delta_time);
void FUN_004608d0(void);
extern "C" i32 Action_DontRaycastLOS(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6);
extern "C" i32 Action_SetForceBack(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
i32 Action_FaceCamera(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_FaceCharacter(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SpinOnSpot(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_FollowCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                      f32 elapsed);
i32 Action_GameFollowPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_MoveForward(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetFormationCommander(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_RemoveThrownForceObjects(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_AlwaysTriggerObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_CanTriggerObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_StopObstacleLooping(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_PlayGizObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_PlayGizSpecial(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6);
extern "C" i32 Action_SetObstacleToEnd(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6);
extern "C" i32 Action_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, i32 argc, i32 flags,
                                       f32 time);
i32 FUN_00463400(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *);
extern "C" i32 Action_UseTriggerSet(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                    f32 elapsed);
i32 Action_PullLever(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UsePanel(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UseTechno(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UseGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_PickUpItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ReleaseLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AssignLocatorInSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GetLocatorFromSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_MoveAwayFromLastAttacker(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                               i32 first_time, f32 elapsed);
i32 Action_ProbeDroid(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_AlertCreatures(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 delta);
extern "C" i32 Action_SetLastAttacker(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_LinkTurretToController(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                             i32 first_time, f32 elapsed);
extern "C" i32 Action_TakeOver(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_ReleaseTakeOver(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_RegisterTakeOverObject(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                             i32 first_time, f32 delta);
i32 Action_SetTakeOverTarget(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_ClearTakeOverTarget(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                          i32 first_time, f32 elapsed);
extern "C" i32 Action_AddGameMsgCount(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                      i32 first_time, f32 unused6);
i32 Action_AddMiscPickups(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_CanBeCarried(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanBeTargettedByCable(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_IgnoreLastSafePathPos(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                            i32 first_time, f32 elapsed);
extern "C" i32 Action_AwkwardShapeOverride(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                           f32 time);
extern "C" i32 Action_IgnoreSlideTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_SplineFollowTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_SetLayer(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first_time,
                               f32 delta_time);
extern "C" i32 Action_CreateRider(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                  f32 dt);
extern "C" i32 Action_AddTorpedoPacket(AISYS *unused0, AISCRIPTPROCESS *unused1, AIPACKET *packet, char **params, i32 param_count,
                                       i32 first_time, f32 unused6);
extern "C" i32 Action_ThrowDetonator(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 elapsed);
extern "C" i32 Action_SetScaleOverride(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                       i32 first_time, f32 elapsed);
extern "C" i32 Action_DisableNarrowSocks(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_UseTimeBasedUpdate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
i32 Action_ForceLightning(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_WalkBackwards(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6);
extern "C" i32 Action_AddScriptProcessor(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                         i32 first_time, f32 elapsed);
i32 Action_SetUseOneAtOnce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_MaxAttackers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_AttackersPerRow(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_RowDist(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_InitRowDist(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetTechnoComplete(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                        i32 first_time, f32 elapsed);
extern "C" i32 Action_LetGoOfBalloon(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 elapsed);
extern "C" i32 Action_DrawBossHitPoints(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CompleteLevel(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_GoToNewLevel(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_CircleLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GizmoActivate(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GizmoSetVisibility(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_TurnOnPickup(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_OnlyActiveWhenTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_IgnoreTriggerSet(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanCollideWithObjects(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_SetShootOpponents(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_PartyCanBeUnderCover(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_IgnoreTurnAroundSpline(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanMoveWhenDeactivated(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ProcessScriptWhenDeactivated(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_DontAttack(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanPullLevers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_DontTargetOthersOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                               f32 time);
i32 Action_AttachToDynamicGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetDeflectBolts(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_TagHint(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_StunOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_MoveNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetCanBeMindControlled(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ThrowItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetGenericGoon(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_DropCurrentItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetWoozy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ForceDropSuperCarryItems(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_AIScriptAnimContextReset(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                               f32 time);
i32 Action_CreateRailCreature(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ResetContextAIAnimation(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_BlowupSuperCarryItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetCapability(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanUseSupercarry(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_IgnorePhobia(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 FUN_0046a690(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetFlockAntinodeActive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AttachNodeToPlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_PlayerItemIgnoreLOS(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_NoFightingZone(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetHeadlights(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 FUN_0046aa80(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetDontDrawNumFrames(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 FUN_00464390(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CreateCreatures(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_DisableWhip(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
void FUN_00461e00(void);
i32 Action_PlayOverlay(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GetOutRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GetInRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);

AIACTIONENTRY_s g_unk0090e040[244] = {{"Activate", (void *)Action_Activate, 1},
                                      {"DeActivate", (void *)Action_DeActivate, 1},
                                      {"GoToLevelPath", (void *)Action_GoToLevelPath},
                                      {"SetPath", (void *)Action_SetPath},
                                      {"GoToOriginalPath", (void *)Action_GoToOriginalPath},
                                      {"SnapToLocator", (void *)Action_SnapToLocator, 1},
                                      {"SetLocator", (void *)Batman_Action_SetLocator, 1},
                                      {"SetLocatorSet", (void *)Action_SetLocatorSet},
                                      {"SnapToOrigin", (void *)Action_SnapToOrigin, 1},
                                      {"BigJumpToLocator", (void *)Action_BigJumpToLocator},
                                      {"BigJump", (void *)Action_BigJump},
                                      {"SetDoomedEscapeLocator", (void *)Action_SetDoomedEscapeLocator},
                                      {"SnapToPosition", (void *)Action_SnapToPosition, 1},
                                      {"SnapToSockPosition", (void *)Action_SnapToSockPosition, 1},
                                      {"ContextSetAnimation", (void *)Action_ContextSetAnimation},
                                      {"AnimTimeRandom", (void *)Action_AnimTimeRandom},
                                      {"CanOpenDoors", (void *)Action_CanOpenDoors},
                                      {"CanShootOffScreen", (void *)Action_CanShootOffScreen},
                                      {"KeepWeaponOut", (void *)Action_KeepWeaponOut},
                                      {"SnapWeaponOut", (void *)Action_SnapWeaponOut, 1},
                                      {"ResetContext", (void *)Action_ResetContext},
                                      {"PrefersPlayers", (void *)Action_PrefersPlayers},
                                      {"SetBoltsDontGetDeflectedBack", (void *)Action_SetBoltsDontGetDeflectedBack},
                                      {"CanShootObstructions", (void *)Action_CanShootObstructions},
                                      {"UseBigJumpToJump", (void *)Action_UseBigJumpToJump},
                                      {"SetTaggable", (void *)Action_SetTaggable, 1},
                                      {"CatchUpForbidden", (void *)Action_CatchUpForbidden},
                                      {"CannotDropIn", (void *)Action_CannotDropIn, 1},
                                      {"CanAttack", (void *)Action_CanAttack},
                                      {"NotWithParty", (void *)Action_NotWithParty, 1},
                                      {"TakeDamage", (void *)Action_TakeDamage},
                                      {"TagCharacter", (void *)Action_TagCharacter, 1},
                                      {"CanHitForceObjects", (void *)Action_CanHitForceObjects},
                                      {"AlwaysBackFlip", (void *)Action_AlwaysBackFlip},
                                      {"PlayerSpeederHack", (void *)Action_PlayerSpeederHack},
                                      {"SetAnimSpeedMul", (void *)Action_SetAnimSpeedMul},
                                      {"SetSide", (void *)Action_SetSide, 1},
                                      {"SetStateArea", (void *)Action_SetStateArea},
                                      {"SetOpponent", (void *)Action_SetOpponent},
                                      {"AttackOpponent", (void *)Action_AttackOpponent},
                                      {"EngageOpponent", (void *)Action_EngageOpponent},
                                      {"ShootAtOpponent", (void *)Action_ShootAtOpponent},
                                      {"EngageObject", (void *)Action_EngageObject},
                                      {"GrabVictim", (void *)Action_GrabVictim},
                                      {"EatVictim", (void *)Action_EatVictim},
                                      {"ReleaseVictim", (void *)Action_ReleaseVictim},
                                      {"CanDefend", (void *)Action_CanDefend},
                                      {"DontAimAt", (void *)Action_DontAimAt},
                                      {"CanUseWeapon", (void *)Action_CanUseWeapon},
                                      {"SetBoss", (void *)Action_SetBoss},
                                      {"UpdateSockPos", (void *)Action_UpdateSockPos},
                                      {"UseForce", (void *)Action_UseForce},
                                      {"TriggerBlowUp", (void *)Action_TriggerBlowUp},
                                      {"ForcePush", (void *)Action_ForcePush},
                                      {"DeflectPlayersPart", (void *)Action_DeflectPlayersPart},
                                      {"Kill", (void *)Action_Kill, 1},
                                      {"Explode", (void *)Action_Explode},
                                      {"SetScriptState", (void *)Action_SetScriptState},
                                      {"SetAIOverrideControl", (void *)Action_SetAIOverrideControl},
                                      {"SetLastSafePathPos", (void *)Action_SetLastSafePathPos},
                                      {"SetDontMove", (void *)Action_SetDontMove},
                                      {"DontSetStoppedFlag", (void *)Action_DontSetStoppedFlag},
                                      {"PressSpecialButton", (void *)Action_PressSpecialButton},
                                      {"PressTagButton", (void *)Action_PressTagButton},
                                      {"PressActionButton", (void *)Action_PressActionButton},
                                      {"UseWeapon", (void *)Action_UseWeapon},
                                      {"SetIgnorePlayerItemsTargetting", (void *)Action_SetIgnorePlayerItemsTargetting},
                                      {"SetInvulnerable", (void *)Action_SetInvulnerable},
                                      {"DontPush", (void *)Action_GameDontPush},
                                      {"DontAvoidCharacter", (void *)Action_DontAvoidCharacter},
                                      {"PressJumpButton", (void *)Action_PressJumpButton},
                                      {"AddToSet", (void *)Action_AddToSet},
                                      {"SetSpline", (void *)Action_SetSpline},
                                      {"SetControlSystem", (void *)Action_SetControlSystem},
                                      {"SetZeroAcceleration", (void *)Action_SetZeroAcceleration},
                                      {"FollowDirection", (void *)Action_FollowDirection},
                                      {"BreakFormation", (void *)Action_BreakFormation},
                                      {"FormationMove", (void *)Action_FormationMove},
                                      {"CreateCreatures", (void *)Action_CreateCreatures},
                                      {"SelectRandomSpline", (void *)Action_SelectRandomSpline},
                                      {"CreateSplineCreatures", (void *)Action_CreateSplineCreatures},
                                      {"Launch", (void *)Action_Launch},
                                      {"SetCurrentSpeed", (void *)Action_SetCurrentSpeed},
                                      {"SetRunSpeed", (void *)Action_SetRunSpeed},
                                      {"SetWalkSpeed", (void *)Action_SetWalkSpeed},
                                      {"SetHitPoints", (void *)Action_SetHitPoints, 1},
                                      {"SetShieldHitPoints", (void *)Action_SetShieldHitPoints, 1},
                                      {"SetMessage", (void *)Action_SetMessage, 1},
                                      {"CopyMessage", (void *)Action_CopyMessage},
                                      {"SetScriptParam", (void *)Action_SetScriptParam},
                                      {"AddPart", (void *)Action_AddPart},
                                      {"AddPartDebris", (void *)Action_AddPartDebris},
                                      {"AddExplosion", (void *)Action_AddExplosion},
                                      {"LaunchGuidedMissile", (void *)Action_LaunchGuidedMissile},
                                      {"SetHoverPhase", (void *)Action_SetHoverPhase},
                                      {"UseCurrentSpeed", (void *)Action_UseCurrentSpeed},
                                      {"SetMaxMovementRange", (void *)Action_SetMaxMovementRange},
                                      {"SetDefaultMovementRange", (void *)Action_SetDefaultMovementRange},
                                      {"SetGravityHeight", (void *)Action_SetGravityHeight},
                                      {"ApplyGravity", (void *)Action_ApplyGravity},
                                      {"ConveyorOverride", (void *)Action_ConveyorOverride},
                                      {"IgnoreShoveSystem", (void *)Action_IgnoreShoveSystem},
                                      {"CannotBeSeen", (void *)Action_CannotBeSeen},
                                      {"CannotBeForcedBack", (void *)Action_CannotBeForcedBack},
                                      {"CanTurn", (void *)Action_CanTurn},
                                      {"NoIdleSpeed", (void *)Action_NoIdleSpeed},
                                      {"SetVisibility", (void *)Action_SetVisibility, 1},
                                      {"SetVisibility", (void *)Action_SetVisibility, 1},
                                      {"SpecialObjSetPos", (void *)Action_SpecialObjSetPos, 1},
                                      {"EnableSock", (void *)Action_EnableSock, 1},
                                      {"AddDebris", (void *)Action_AddDebris},
                                      {"JudderGameCamera", (void *)Action_JudderGameCamera},
                                      {"CameraShake", (void *)Action_CameraShake},
                                      {"ResetGameCamera", (void *)Action_ResetGameCamera, 1},
                                      {"PlayCutScene", (void *)Action_PlayCutScene, 1},
                                      {"SetLevelPath", (void *)Action_SetLevelPath},
                                      {"ImmuneToKillTerrain", (void *)Action_ImmuneToKillTerrain},
                                      {"ImmuneToBolts", (void *)Action_ImmuneToBolts},
                                      {"Respawnable", (void *)Action_Respawnable},
                                      {"SetPathCnxFlag", (void *)Action_SetPathCnxFlag, 1},
                                      {"SetHint", (void *)Action_SetHint},
                                      {"SetHintComplete", (void *)Action_SetHintComplete},
                                      {"CancelHint", (void *)Action_CancelHint},
                                      {"CnxController", (void *)Action_CnxController},
                                      {"CnxHelper", (void *)Action_CnxHelper},
                                      {"PlaySfx", (void *)Action_PlaySfx},
                                      {"CameraCut", (void *)Action_CameraCut, 1},
                                      {"DynamicCameraCut", FUN_004608d0, 1},
                                      {"EndCameraCut", (void *)Action_EndCameraCut, 1},
                                      {"DontRaycastLOS", (void *)Action_DontRaycastLOS},
                                      {"SetForceBack", (void *)Action_SetForceBack, 1},
                                      {"FaceCamera", (void *)Action_FaceCamera},
                                      {"FaceCharacter", (void *)Action_FaceCharacter},
                                      {"SpinOnSpot", (void *)Action_SpinOnSpot},
                                      {"FollowCharacter", (void *)Action_FollowCharacter},
                                      {"FollowPlayer", (void *)Action_GameFollowPlayer},
                                      {"MoveForward", (void *)Action_MoveForward},
                                      {"SetFormationCommander", (void *)Action_SetFormationCommander},
                                      {"RemoveThrownForceObjects", (void *)Action_RemoveThrownForceObjects},
                                      {"AlwaysTriggerObstacle", (void *)Action_AlwaysTriggerObstacle},
                                      {"CanTriggerObstacle", (void *)Action_CanTriggerObstacle},
                                      {"StopObstacleLooping", (void *)Action_StopObstacleLooping},
                                      {"PlayGizObstacle", (void *)Action_PlayGizObstacle, 1},
                                      {"PlayObstacle", (void *)Action_PlayGizObstacle, 1},
                                      {"PlayGizSpecial", (void *)Action_PlayGizSpecial, 1},
                                      {"SetObstacleToEnd", (void *)Action_SetObstacleToEnd, 1},
                                      {"HelpWithTriggers", (void *)Action_HelpWithTriggers},
                                      {"HelpWithCarry", (void *)FUN_00463400},
                                      {"UseTriggerSet", (void *)Action_UseTriggerSet},
                                      {"PullLever", (void *)Action_PullLever},
                                      {"UsePanel", (void *)Action_UsePanel},
                                      {"UseTechno", (void *)Action_UseTechno},
                                      {"UseGrapple", (void *)Action_UseGrapple},
                                      {"PickUpItem", (void *)Action_PickUpItem},
                                      {"InitMonkeyItem", (void *)FUN_00464390},
                                      {"ReleaseLocator", (void *)Action_ReleaseLocator},
                                      {"AssignLocator", (void *)Action_AssignLocatorInSet},
                                      {"GetLocatorFromSet", (void *)Action_GetLocatorFromSet},
                                      {"MoveAwayFromLastAttacker", (void *)Action_MoveAwayFromLastAttacker},
                                      {"ProbeDroid", (void *)Action_ProbeDroid},
                                      {"AlertCreatures", (void *)Action_AlertCreatures},
                                      {"SetLastAttacker", (void *)Action_SetLastAttacker},
                                      {"LinkTurretToController", (void *)Action_LinkTurretToController},
                                      {"TakeOver", (void *)Action_TakeOver, 1},
                                      {"ReleaseTakeOver", (void *)Action_ReleaseTakeOver, 1},
                                      {"RegisterTakeOverObject", (void *)Action_RegisterTakeOverObject},
                                      {"SetTakeOverTarget", (void *)Action_SetTakeOverTarget},
                                      {"ClearTakeOverTarget", (void *)Action_ClearTakeOverTarget},
                                      {"AddGameMsgCount", (void *)Action_AddGameMsgCount, 1},
                                      {"AddMiscPickups", (void *)Action_AddMiscPickups},
                                      {"CanBeCarried", (void *)Action_CanBeCarried, 1},
                                      {"CanBeTargettedByCable", (void *)Action_CanBeTargettedByCable, 1},
                                      {"IgnoreLastSafePathPos", (void *)Action_IgnoreLastSafePathPos},
                                      {"AwkwardShapeOverride", (void *)Action_AwkwardShapeOverride},
                                      {"IgnoreSlideTerrain", (void *)Action_IgnoreSlideTerrain},
                                      {"SplineFollowTerrain", (void *)Action_SplineFollowTerrain},
                                      {"SetLayer", (void *)Action_SetLayer},
                                      {"CreateRider", (void *)Action_CreateRider},
                                      {"AddTorpedoPacket", (void *)Action_AddTorpedoPacket, 1},
                                      {"ThrowDetonator", (void *)Action_ThrowDetonator},
                                      {"SetScaleOverride", (void *)Action_SetScaleOverride},
                                      {"DisableNarrowSocks", (void *)Action_DisableNarrowSocks, 1},
                                      {"UseTimeBasedUpdate", (void *)Action_UseTimeBasedUpdate},
                                      {"ForceLightning", (void *)Action_ForceLightning},
                                      {"WalkBackwards", (void *)Action_WalkBackwards},
                                      {"AddScriptProcessor", (void *)Action_AddScriptProcessor},
                                      {"SetUseOneAtOnce", (void *)Action_SetUseOneAtOnce},
                                      {"SetAO_MaxAttackers", (void *)Action_SetAO_MaxAttackers},
                                      {"SetAO_AttackersPerRow", (void *)Action_SetAO_AttackersPerRow},
                                      {"SetAO_RowDist", (void *)Action_SetAO_RowDist},
                                      {"SetAO_InitRowDist", (void *)Action_SetAO_InitRowDist},
                                      {"SetTechnoComplete", (void *)Action_SetTechnoComplete},
                                      {"LetGoOfBalloon", (void *)Action_LetGoOfBalloon},
                                      {"DrawBossHitPoints", (void *)Action_DrawBossHitPoints, 1},
                                      {"CompleteLevel", (void *)Action_CompleteLevel, 1},
                                      {"GoToNewLevel", (void *)Action_GoToNewLevel},
                                      {"CircleLocator", (void *)Action_CircleLocator},
                                      {"GizmoActivate", (void *)Action_GizmoActivate},
                                      {"GizmoSetVisibility", (void *)Action_GizmoSetVisibility},
                                      {"TurnOnPickup", (void *)Action_TurnOnPickup},
                                      {"CanHelpWithTriggers", (void *)Action_OnlyActiveWhenTakenOver},
                                      {"IgnoreTriggerSet", (void *)Action_IgnoreTriggerSet},
                                      {"CanCollideWithObjects", (void *)Action_CanCollideWithObjects},
                                      {"SetShootOpponents", (void *)Action_SetShootOpponents},
                                      {"PartyCanBeUnderCover", (void *)Action_PartyCanBeUnderCover},
                                      {"IgnoreTurnAroundSpline", (void *)Action_IgnoreTurnAroundSpline},
                                      {"CanMoveWhenDeactivated", (void *)Action_CanMoveWhenDeactivated},
                                      {"ProcessScriptWhenDeactivated", (void *)Action_ProcessScriptWhenDeactivated},
                                      {"DontAttack", (void *)Action_DontAttack},
                                      {"CanPullLevers", (void *)Action_CanPullLevers},
                                      {"DontTargetOthersOpponent", (void *)Action_DontTargetOthersOpponent},
                                      {"AttachToDynamicGrapple", (void *)Action_AttachToDynamicGrapple},
                                      {"SetDeflectBolts", (void *)Action_SetDeflectBolts},
                                      {"AddItem", (void *)Action_AddItem},
                                      {"TagHint", (void *)Action_TagHint},
                                      {"StunOpponent", (void *)Action_StunOpponent},
                                      {"MoveNode", (void *)Action_MoveNode},
                                      {"SetCanBeMindControlled", (void *)Action_SetCanBeMindControlled},
                                      {"ThrowItem", (void *)Action_ThrowItem},
                                      {"SetGenericGoon", (void *)Action_SetGenericGoon},
                                      {"DropCurrentItem", (void *)Action_DropCurrentItem},
                                      {"SetWoozy", (void *)Action_SetWoozy},
                                      {"ForceDropSuperCarryItems", (void *)Action_ForceDropSuperCarryItems},
                                      {"AIScriptAnimContextReset", (void *)Action_AIScriptAnimContextReset},
                                      {"CreateRailCreature", (void *)Action_CreateRailCreature},
                                      {"ResetContextAIAnimation", (void *)Action_ResetContextAIAnimation},
                                      {"BlowupSuperCarryItem", (void *)Action_BlowupSuperCarryItem},
                                      {"SetCapability", (void *)Action_SetCapability},
                                      {"CanUseSupercarry", (void *)Action_CanUseSupercarry},
                                      {"IgnorePhobia", (void *)Action_IgnorePhobia},
                                      {"ResetMonkeyBanana", (void *)FUN_0046a690},
                                      {"SetFlockAntinodeActive", (void *)Action_SetFlockAntinodeActive},
                                      {"AttachNodeToPlatform", (void *)Action_AttachNodeToPlatform},
                                      {"PlayerItemIgnoreLOS", (void *)Action_PlayerItemIgnoreLOS},
                                      {"NoFightingZone", (void *)Action_NoFightingZone},
                                      {"SetHeadlights", (void *)Action_SetHeadlights},
                                      {"AllowFightingInMiniCut", (void *)FUN_0046aa80},
                                      {"SetDontDrawNumFrames", (void *)Action_SetDontDrawNumFrames},
                                      {"DisableWhip", (void *)Action_DisableWhip},
                                      {"TurnToFaceOpponent", FUN_00461e00},
                                      {"PlayOverlay", (void *)Action_PlayOverlay},
                                      {"GetOutRideObject", (void *)Action_GetOutRideObject},
                                      {"GetInRideObject", (void *)Action_GetInRideObject},
                                      {0}};

void RegisterAIScriptActions(AIACTIONENTRY_s *);
void FUN_00678ea0(AICONDITIONENTRY_s *entries);
void FUN_0067d570(u8 (*function)(char *));
void FUN_0067d580(void *function);
void FUN_0067d590(void *function);
void FUN_0067d5a0(void *function);
void FUN_0067d5b0(void *function);
void FUN_0067d5c0(void *function);
void FUN_0067d5d0(void *function);
void FUN_0067d5f0(void *function);
void FUN_0067d600(void *function);
void FUN_0067d610(void *function);
void FUN_0067d6a0(void *function);
void FUN_0067d6b0(void *function);
void FUN_0067d6c0(void *function);
void FUN_0067d6d0(void *function);
void FUN_0067d640(void *function);
void FUN_0067d670(void *function);
void FUN_0067d680(void *function);
void FUN_0067d690(void *function);
void FUN_0067d620(void *function);
void FUN_0067d630(void *function);
void SetUnk00ad78b8(i32 function);
void SetUnk00ad78bc(i32 function);
extern "C" void ClearAICreatures(void);
extern const char *(*g_unk00ad78a4)(i32, i16);
extern i32 (*g_unk00ad78a8)(i32, char *);
extern i32 g_unk009b5598;
extern i32 g_unk00935184;
extern "C" f32 default_path_heighttol;
extern "C" u8 AiLoadActivationDifficulty;
extern "C" i8 AiLoadMinimumRespawnCount;
extern "C" i8 AiLoadMaximumRespawnCount;
extern f32 AiLoadMinimumRespawnTime;
extern f32 AiLoadMaximumRespawnTime;

void FUN_004e6fc0(void);
extern "C" void SetScriptErrorLevel(u32);

void FUN_00443bb0(void) {
    RegisterAIScriptActions(g_unk0090e040);
    FUN_00678ea0(g_unk0090d6b8);
    FUN_0067d570((u8(*)(char *))FindStoryCharByName);
    if (g_unk009b5598 != 0) {
        FUN_0067d580(SpecialRouteCharacterTypeID);
    }
    FUN_0067d590(FUN_00442d90);
    if (g_unk009b5598 != 0) {
        FUN_0067d5a0(FUN_00442de0);
    }
    FUN_0067d5b0(LevelCharacterGlobalID);
    FUN_0067d5c0(FUN_00443050);
    FUN_0067d5d0(FUN_004431d0);
    FUN_0067d5f0(FUN_00443200);
    FUN_0067d600(ClearAICreatures);
    FUN_0067d610(GetCharacterGoalSpeed);
    FUN_0067d6a0(FUN_00443360);
    FUN_0067d6b0(FUN_00443390);
    FUN_0067d6c0(FUN_004433c0);
    FUN_0067d6d0(FUN_004433f0);
    FUN_0067d640(FUN_00443710);
    FUN_0067d670(GameAIActionParseSpeed);
    FUN_0067d680(FUN_00443850);
    FUN_0067d690(AIBigJumpToDestination);
    FUN_0067d620(GameFindAlternativeSpecialObject);
    FUN_0067d630(GameAPIOBJECTFromObjID);
    SetUnk00ad78b8((i32)GetNamedAPIObject);
    SetUnk00ad78bc((i32)FUN_00443600);
    if (g_unk00935184 != 0) {
        g_unk00ad78a4 = FUN_00442f30;
        g_unk00ad78a8 = (i32(*)(i32, char *))FindCharItemByName;
    }
    default_path_heighttol = 0.2f;
    AiLoadActivationDifficulty = 1;
    AiLoadMinimumRespawnCount = 0;
    AiLoadMinimumRespawnTime = 0.0f;
    AiLoadMaximumRespawnCount = 0;
    AiLoadMaximumRespawnTime = 0.0f;
    SetScriptErrorLevel(1);
    AIPathCnxHelperSysInitFn = NULL;
    if (StartupGameFlag0 != 0) {
        Indy_GameAISysInit();
    } else if (StartupGameFlag1 != 0) {
        StarWars_GameAISysInit();
    } else {
        Batman_GameAISysInit();
    }
    FUN_004e6fc0();
}

extern f32 drop_back_in_timer;
extern i16 id_DUMMYCHAR;
extern i16 id_DUMMYCHARB;
extern i16 id_DUMMYCHARC;
extern nuvec_s plr_lastpos;

typedef struct ai_control_slot_s { // size 0xa8
    NULISTLNK links;               // 0x00

    union {
        u8 unknown_08[0xa0];

        struct {
            struct AIPATHCNX_s *connection; // 0x08
            f32 xz_range;
            u8 pad10_18[0x8];
            i32 gizmo_output;
            u32 on_flags;
            u32 off_flags;
            i32 on_frames[32];
            u8 target_type;
            u8 path_index;
            u16 flags_word;
        };

        struct {
            u8 pad8_c_2[0x4];
            i32 fake_animation_id;
        };

        struct {
            u8 pad8_c_3[0x4];
            struct FLOWBOX *flowbox;
        };

        struct {
            u8 pad8_c_4[0x4];
            struct GIZBUILDIT_s *buildit;
        };

        struct {
            u8 pad8_c_5[0x4];
            struct GIZDIG_s *dig;
        };

        struct {
            u8 pad8_c_6[0x4];
            struct GIZFORCE_s *force;
        };

        struct {
            u8 pad8_c_7[0x4];
            struct GIZMOBLOWUP_s *blowup;
        };

        struct {
            u8 pad8_c_8[0x4];
            struct GIZMO_s *gizmo;
        };

        struct {
            u8 pad8_c_9[0x4];
            struct GIZOBSTACLE_s *obstacle;
        };

        struct {
            u8 pad8_c_10[0x4];
            struct GRAPPLE_s *grapple;
        };

        struct {
            u8 pad8_c_11[0x4];
            struct ZIPUP_s *zipup;
        };

        struct {
            u8 pad8_c_12[0x4];
            struct instnugcutscene_s *cutscene;
        };

        struct {
            u8 pad8_c_13[0x4];
            nuhspecial_s special;
        };

        struct {
            u8 pad8_c_14[0x4];
            void *target;
        };

        struct {
            u8 pad8_a6[0x9e];
            u16 direction : 1;
        };
    }; // 0x08
} AI_CONTROL_SLOT;

typedef struct ai_control_system_s { // size 0x18
    i32 capacity;                    // 0x00
    AI_CONTROL_SLOT *controllers;    // 0x04
    NULISTHDR available;             // 0x08
    NULISTHDR active;                // 0x10
} AI_CONTROL_SYSTEM;

static i32 AtOnce_maxAttackers = 1;
struct AiAlertObj;

// TCS layout, from saga-pc AIPACKET
// The name the helpers below are recorded with; elsewhere it is WORLD.
extern WORLDINFO_s *WORLD;

#define AI_SELECT_WORLD ((AiSelectWorld *)WORLD)

struct Unk445de0Obj;
struct WORLDINFO_s;
struct GameObject_s;
struct GameObject_s;
struct nuvec_s;
struct AISYS_s;
struct GoalSpeedObj;

struct GameObject_s;
struct AISYS_s;

struct UnkAIResetView {
    u8 pad0[0x418];
    AIPATHNODE_s *special_move_node; // 0x418
    u8 pad41c[0x152a - 0x41c];
    u8 helper_type; // 0x152a
    u8 helper_wait; // 0x152b
    u8 pad152c[0x1534 - 0x152c];
    f32 special_move_timer;            // 0x1534
    AIPATHNODE_s *special_move_source; // 0x1538
};

// from saga-pc legogame/gameai.cpp
extern "C" void SetSpecialMove(UnkAIResetView *object, AIPATHNODE_s *node, AIPATHNODE_s *source, i8 type) {
    object->special_move_timer = 0.0f;
    object->special_move_node = node;
    object->helper_type = (u8)type;
    object->helper_wait = 0;
    object->special_move_source = source;
}

// from lb1 legogame/gameai_unk.cpp
void ClearSpecialMove(UnkAIResetView *o) {
    o->special_move_timer = 1.0f;
    o->special_move_node = NULL;
    o->helper_type = 0;
    o->helper_wait = 0;
    o->special_move_source = NULL;
}

extern "C" void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node);

// from saga-pc legogame/gameai.cpp
extern "C" void AIPathCnxControlSysReset(AI_CONTROL_SYSTEM *system) {
    i32 index;
    if (system == NULL) {
        return;
    }
    memset(&system->available, 0, sizeof(system->available));
    memset(&system->active, 0, sizeof(system->active));
    memset(system->controllers, 0, (u32)system->capacity * sizeof(AI_CONTROL_SLOT));
    for (index = 0; index < system->capacity; ++index) {
        NuLinkedListAppend(&system->available, &system->controllers[index].links);
    }
}

extern "C" AIPATHCNX_s *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name, char *to_name, i32 *direction);
struct cutsys_s;
void *CutScene_FindInst(cutsys_s *system, char *name);
struct Unk005cab70Obj;
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name);
struct GIZDIG_s;
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name);
struct FLOWBOX *FlowBoxFindByName(struct GIZFLOW *system, char *name);
i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" i32 force_gizmotype_id;
extern "C" i32 obstacle_gizmotype_id;
extern "C" i32 blowup_gizmotype_id;
extern "C" i32 zipup_gizmotype_id;
extern i32 grapple_gizmotype_id;
NULISTLNK *NuListGetHead(NULISTHDR *list);

struct AIPATHSYS_s {
    u8 path_count; // 0x0
    u8 pad1[3];
    AIPATH_s **paths; // 0x4
};

// from lb1 legogame/gameai_unk.cpp
AI_CONTROL_SLOT *FUN_00443eb0(AI_CONTROL_SYSTEM *system, AISYS_s *ai, AIPATH_s *path, char *from, char *to, i32 target_type,
                              char *target_name, i32 fake_animation_id, i32 gizmo_output) {
    nuhspecial_s special;
    AI_CONTROL_SLOT *controller = NULL;
    void *target = NULL;
    AIPATHCNX_s *connection;
    GIZMO_s *gizmo;
    i32 direction;
    u8 index;

    memset(&special, 0, sizeof(special));
    if (system != NULL && from != NULL && to != NULL) {
        connection = AIPAthFindPathCnx(ai, path, from, to, &direction);
        if (connection != NULL) {
            switch (target_type) {
                case 0:
                    if (target_name != NULL) {
                        NuSpecialFind(ai->scene, &special, target_name, 1);
                    }
                    break;
                case 1:
                    target = CutScene_FindInst((cutsys_s *)WORLD->cutscene_sys, target_name);
                    break;
                case 2:
                    target = FUN_005cab70((Unk005cab70Obj *)WORLD, target_name);
                    break;
                case 11:
                    target = GizDigs_FindDig(WORLD, target_name);
                    break;
                case 3:
                    target = GizmoFindByName(WORLD->gizmoSys2b0c, -1, target_name);
                    break;
                case 4:
                    gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 5:
                    if (fake_animation_id < 0 || fake_animation_id >= 1) {
                        return NULL;
                    }
                    break;
                case 6:
                    target = (void *)FlowBoxFindByName((struct GIZFLOW *)WORLD->p2b10, target_name);
                    break;
                case 7:
                    gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 8:
                    gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, obstacle_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 9:
                    gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, zipup_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 10:
                    gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, grapple_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
            }
        }
        if (target != NULL || NuSpecialExistsFn(&special) != 0 || target_type == 5) {
            controller = (AI_CONTROL_SLOT *)NuListGetHead(&system->available);
            if (controller != NULL) {
                NuLinkedListRemove(&system->available, &controller->links);
                NuLinkedListAppend(&system->active, &controller->links);
                for (index = 0; index < ai->path_sys->path_count; ++index) {
                    if (ai->path_sys->paths[index] == path) {
                        controller->path_index = index;
                        break;
                    }
                }
                controller->connection = connection;
                controller->direction = direction;
                controller->gizmo_output = gizmo_output;
                if (target != NULL) {
                    controller->target = target;
                } else if (NuSpecialExistsFn(&special) != 0) {
                    controller->special = special;
                } else {
                    controller->fake_animation_id = fake_animation_id;
                }
                controller->target_type = (u8)target_type;
            }
        }
    }
    return controller;
}

// from saga-pc legogame/gameai.cpp
extern "C" void AIPathCnxControllerDestroy(AI_CONTROL_SYSTEM *system, AI_CONTROL_SLOT *controller) {
    if (system != NULL && controller != NULL) {
        NuLinkedListRemove(&system->active, &controller->links);
        memset(controller, 0, sizeof(*controller));
        NuLinkedListAppend(&system->available, &controller->links);
    }
}

struct Unk4442e0Special {
    u8 pad0[0x54];
    void **anims;
    void *p58;
};

struct Unk4483e0Anim {
    u8 pad0[0x5c];
    u16 index;
};

extern "C++" void *NuSpecialGetInstAnim(void *sp);

extern "C" float NuAnimEndFrameOld(void *animation_data);
extern float g_unk009bbee8[];

void FUN_004442e0(char *o, i32 first, i32 last) {
    if (o == NULL) {
        return;
    }
    i32 n = 1;
    switch (*(u8 *)(o + 0xa4)) {
        case 2:
        case 3:
        case 4:
        case 6:
        case 11:
            return;
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        case 0: {
            Unk4442e0Special **sp = (Unk4442e0Special **)(o + 0xc);
            Unk4483e0Anim *anim = (Unk4483e0Anim *)NuSpecialGetInstAnim(sp);
            if (anim != NULL) {
                void *data = (*sp)->anims[anim->index];
                if (data != NULL) {
                    n = (i32)NuAnimEndFrameOld(data);
                    if (n > 0x400) {
                        n = 0x400;
                    }
                }
            }
            break;
        }
        case 1:
            n = (i32) * (float *)((char *)(*(Unk4442e0Special **)(o + 0xc))->p58 + 8);
            if (n > 0x400) {
                n = 0x400;
            }
            break;
        case 5:
            n = (i32)g_unk009bbee8[*(i32 *)(o + 0xc)];
            if (n > 0x400) {
                n = 0x400;
            }
            break;
    }
    if (first == -1) {
        first = n;
    } else if (first == -2) {
        first = n - 1;
    }
    if (last == -1) {
        last = n;
    } else if (last == -2) {
        last = n - 1;
    }
    if (first < 1) {
        first = 1;
    }
    if (last > n) {
        last = n;
    }
    last--;
    for (i32 i = first - 1; i <= last; i++) {
        ((u32 *)(o + 0x24))[i / 32] |= 1 << (i % 32);
    }
}

struct GIZFORCE_s;
struct instnugcutscene_s;
struct cut_scene_load_s;
typedef struct cut_scene_load_s CUT_SCENE_LOAD;

struct cut_load_camera_target_s {
    NUVEC *target;   // 0x00
    f32 start_frame; // 0x04
    f32 duration;    // 0x08
    i8 target_index; // 0x0c
    u8 unknown_d[3]; // 0x0d
};
typedef struct cut_load_camera_target_s CUT_LOAD_CAMERA_TARGET;

struct cut_load_camera_state_s {
    u8 flags;        // 0x00
    u8 event_index;  // 0x01
    u8 unknown_2[2]; // 0x02
};
typedef struct cut_load_camera_state_s CUT_LOAD_CAMERA_STATE;

struct cut_load_camera_instance_s {
    CUT_LOAD_CAMERA_TARGET *targets; // 0x00
    CUT_LOAD_CAMERA_STATE *states;   // 0x04
    u8 state_index;                  // 0x08
    i8 camera_index;                 // 0x09
    u8 next_target_index;            // 0x0a
    u8 target_capacity;              // 0x0b
    u8 target_count;                 // 0x0c
    u8 focus_state_index;            // 0x0d
    i8 focus_index;                  // 0x0e
    u8 unknown_f;                    // 0x0f
};
typedef struct cut_load_camera_instance_s CUT_LOAD_CAMERA_INSTANCE;

struct cut_load_rigid_instance_s {
    nuhspecial_s special; // 0x00
    u8 state_index;       // 0x0c
    u8 visible;           // 0x0d
    u8 unknown_e[2];      // 0x0e
};
typedef struct cut_load_rigid_instance_s CUT_LOAD_RIGID_INSTANCE;

struct cut_load_rigid_instance_system_s {
    CUT_LOAD_RIGID_INSTANCE *rigids; // 0x00
};
typedef struct cut_load_rigid_instance_system_s CUT_LOAD_RIGID_INSTANCE_SYSTEM;
struct cut_load_character_instance_s;
typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;

struct cut_load_character_instance_system_s {
    CUT_LOAD_CHARACTER_INSTANCE *characters; // 0x00
};
typedef struct cut_load_character_instance_system_s CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;
struct cut_load_locator_instance_system_s;

struct cut_load_trigger_entry_s {
    char *name;         // 0x00
    u8 unknown_4[0x30]; // 0x04
};
typedef struct cut_load_trigger_entry_s CUT_LOAD_TRIGGER_ENTRY;

struct cut_load_trigger_flag_s {
    u16 unknown_0; // 0x00
    u8 flags;      // 0x02
    u8 unknown_3;  // 0x03
};
typedef struct cut_load_trigger_flag_s CUT_LOAD_TRIGGER_FLAG;

struct cut_load_trigger_owner_s {
    u8 unknown_0[8]; // 0x00
    i32 count;       // 0x08

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRY *entries;
        CUT_LOAD_TRIGGER_FLAG *trigger_states;
    }; // 0x0c
};
typedef struct cut_load_trigger_owner_s CUT_LOAD_TRIGGER_OWNER;

struct cut_load_trigger_state_s {
    u8 state_index;  // 0x00
    u8 unknown_1[3]; // 0x01
};
typedef struct cut_load_trigger_state_s CUT_LOAD_TRIGGER_STATE;

struct cut_load_trigger_instance_s {
    CUT_LOAD_TRIGGER_OWNER *owner;  // 0x00
    CUT_LOAD_TRIGGER_STATE *states; // 0x04
};
typedef struct cut_load_trigger_instance_s CUT_LOAD_TRIGGER_INSTANCE;

struct instnugcutscene_s {
    struct instnugcutscene_s *next;     // 0x00
    struct instnugcutscene_s *previous; // 0x04
    char name[16];                      // 0x08
    NUMTX matrix;                       // 0x18
    CUT_SCENE_LOAD *scene;              // 0x58
    CUT_SCENE_LOAD *saved_scene;        // 0x5c
    NUVEC center;                       // 0x60
    NUVEC bounds_min;                   // 0x6c
    NUVEC bounds_max;                   // 0x78
    f32 radius_squared;                 // 0x84

    union {
        u32 flags_88; // CutInstFlag_e

        struct {
            u32 advancing : 1;        // 0x1
            u32 playing : 1;          // 0x2
            u32 paused : 1;           // 0x4
            u32 loop : 1;             // 0x8
            u32 ping_pong : 1;        // 0x10
            u32 hold_first_frame : 1; // 0x20
            u32 auto_start : 1;       // 0x40
            u32 flags_88_bits_7_9 : 3;
            u32 visible : 1;              // 0x400
            u32 suspended : 1;            // 0x800
            u32 ended : 1;                // 0x1000
            i32 repeat_count : 5;         // 0x88:13
            u32 reverse : 1;              // 0x40000
            u32 synchro : 8;              // 0x88:19
            u32 next_stream_ready : 1;    // 0x8000000
            i32 active_stream_buffer : 1; // 0x88:28
            u32 streamed : 1;             // 0x20000000
            u32 skipping : 1;             // 0x40000000
            u32 flags_88_bit_31 : 1;
        };
    }; // 0x88

    union {
        u32 flags_8c; // CutPlayFlag_e

        struct {
            i32 skip_frames : 4;
            u32 skippable : 1;       // 0x10
            u32 sfx_fixup : 1;       // 0x20
            u32 hold_last_frame : 1; // 0x40
            u32 stream_loading : 1;  // 0x80
            u32 flags_8c_bit_8 : 1;
            u32 lock_player : 1; // 0x200
            u32 stream_skip : 1; // 0x400
            u32 flags_8c_bit_11 : 1;
            u32 camera_changed : 1; // 0x1000
            i32 flags_8c_bit_13 : 1;
            u32 flags_8c_bit_14 : 1;
        };
    }; // 0x8c

    f32 current_frame;                                           // 0x90
    f32 render_frame;                                            // 0x94
    f32 rate;                                                    // 0x98
    CUT_LOAD_CAMERA_INSTANCE *camera_instance;                   // 0x9c
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xa0
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xa4
    struct cut_load_locator_instance_system_s *locator_instance; // 0xa8
    CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xac
    struct instnugcutscene_s *chained_instance;                  // 0xb0
    void (*end_callback)(struct instnugcutscene_s *);            // 0xb4
    u32 unknown_b8;                                              // 0xb8

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    }; // 0xbc
    struct nugscn_s *scene_owner;                     // 0xc4
    CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;        // 0xc8
    u8 unknown_cc[12];                                // 0xcc
    u16 skip_countdown;                               // 0xd8
    u8 unknown_da[5];                                 // 0xda
    u8 stream_index;                                  // 0xdf
    f32 accumulated_duration;                         // 0xe0
    f32 elapsed;                                      // 0xe4
    f32 alpha;                                        // 0xe8
    volatile VARIPTR pending_stream;                  // 0xec
    u32 allocation_size;                              // 0xf0
    struct instnugcutscene_s *queued_stream_instance; // 0xf4
};

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);

struct cut_load_camera_s {
    NUMTX matrix;      // 0x00
    u8 flags;          // 0x40
    u8 unknown_41;     // 0x41
    u8 animation_node; // 0x42
    u8 focus_flags;    // 0x43
    f32 focal_length;  // 0x44
    f32 f_stop;        // 0x48
    u8 unknown_4c[4];  // 0x4c
};
typedef struct cut_load_camera_s CUT_LOAD_CAMERA;

struct state_anim_s {
    u16 count;        // 0x00
    u16 unknown_0002; // 0x02
    f32 *times;       // 0x04
    u8 *values;       // 0x08
};
typedef struct state_anim_s STATE_ANIM;

struct cut_load_camera_system_s {
    i32 count;                         // 0x00
    CUT_LOAD_CAMERA *cameras;          // 0x04
    void *animation;                   // 0x08
    STATE_ANIM *state_animation;       // 0x0c
    i8 starting_camera;                // 0x10
    i8 target_camera_map[11];          // 0x11
    void *focus_animation;             // 0x1c
    STATE_ANIM *focus_state_animation; // 0x20
};
typedef struct cut_load_camera_system_s CUT_LOAD_CAMERA_SYSTEM;
struct NUANIMDATA2_SKELETAL;

struct cut_load_locator_s {
    NUMTX matrix;                           // 0x00
    NUVEC pivot;                            // 0x40
    f32 scale;                              // 0x4c
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u32 unknown_54;                         // 0x54
    u8 flags;                               // 0x58
    u8 type_index;                          // 0x59
    u8 joint_index;                         // 0x5a
    u8 tracks_self;                         // 0x5b
    u8 unknown_5c[8];                       // 0x5c
};
typedef struct cut_load_locator_s CUT_LOAD_LOCATOR;

struct cut_load_rigid_s {
    NUMTX matrix;                           // 0x00
    char *name;                             // 0x40
    struct nugscn_s *scene;                 // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIM *state_animation;            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    }; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 unknown_5b;    // 0x5b
};
typedef struct cut_load_rigid_s CUT_LOAD_RIGID;

struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids; // 0x00
    u16 count;              // 0x04
    u16 unused;             // 0x06
};
typedef struct cut_load_rigid_system_s CUT_LOAD_RIGID_SYSTEM;
struct cut_load_character_s;
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters; // 0x00
    u16 count;                      // 0x04
};
typedef struct cut_load_character_system_s CUT_LOAD_CHARACTER_SYSTEM;

struct cut_load_locator_type_s {
    char *name;         // 0x00
    u8 flags;           // 0x04
    u8 unknown_5;       // 0x05
    u16 function_index; // 0x06
    u32 unknown_8;      // 0x08
};
typedef struct cut_load_locator_type_s CUT_LOAD_LOCATOR_TYPE;

struct cut_load_locator_system_s {
    CUT_LOAD_LOCATOR *locators;   // 0x00
    CUT_LOAD_LOCATOR_TYPE *types; // 0x04
    u8 count;                     // 0x08
    u8 type_count;                // 0x09
    u8 unknown_a[2];              // 0x0a
};
typedef struct cut_load_locator_system_s CUT_LOAD_LOCATOR_SYSTEM;

struct cut_load_trigger_event_s {
    i16 index;                   // 0x00
    u16 unknown_2;               // 0x02
    char *name;                  // 0x04
    STATE_ANIM *state_animation; // 0x08
};
typedef struct cut_load_trigger_event_s CUT_LOAD_TRIGGER_EVENT;

struct cut_load_trigger_system_s {
    i32 count;                      // 0x00
    CUT_LOAD_TRIGGER_EVENT *events; // 0x04
};
typedef struct cut_load_trigger_system_s CUT_LOAD_TRIGGER_SYSTEM;
struct cut_load_character_animation_s;

struct cut_scene_load_s {
    i32 version;                                                 // 0x00
    i32 string_delta;                                            // 0x04
    f32 duration;                                                // 0x08
    char *strings;                                               // 0x0c
    CUT_LOAD_CAMERA_SYSTEM *camera_system;                       // 0x10
    CUT_LOAD_RIGID_SYSTEM *rigid_system;                         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system;                 // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;                     // 0x1c
    CUT_LOAD_BOUNDS *bounds;                                     // 0x20
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system;                     // 0x24
    i32 relocation_delta;                                        // 0x28
    char *filename;                                              // 0x2c
    void *stream_buffer_0;                                       // 0x30
    void *stream_buffer_1;                                       // 0x34
    u32 flags;                                                   // 0x38
    i32 stream_buffer_size;                                      // 0x3c
    u8 last_stream;                                              // 0x40
    u8 unknown_41;                                               // 0x41
    u16 total_stream_frames;                                     // 0x42
    struct nugscn_s *scene;                                      // 0x44
    void *extra_scene;                                           // 0x48
    u32 stream_buffer_offset;                                    // 0x4c
    struct cut_load_character_animation_s *character_animations; // 0x50
    u16 *focus_indices;                                          // 0x54
    i32 loaded_size;                                             // 0x58
};

struct GIZBUILDIT_s {
    u8 pad0[0x6d];
    u8 build_state; // 0x6d
};

struct GIZDIG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u8 pad1c[0x28 - 0x1c];
    nuvec_s v28;             // 0x28
    GAMEANIMSET_s *anim_set; // 0x34
    void *p38;               // 0x38
    void *p3c;               // 0x3c
    void *p40;               // 0x40
    f32 f44;                 // 0x44
    f32 f48;                 // 0x48
    f32 f4c;                 // 0x4c
    u8 pad50[0x58 - 0x50];
    u32 flags58; // 0x58
    u8 pad5c[0x6c - 0x5c];
    f32 f6c; // 0x6c
    u16 u70; // 0x70
    u16 u72; // 0x72
    u16 u74; // 0x74
    u16 u76; // 0x76
    u8 pad78[0x7a - 0x78];
    i16 sfx_process; // 0x7a
    i16 s7c;         // 0x7c
    u16 score;       // 0x7e
    i16 s80;         // 0x80
    i16 s82;         // 0x82
    nuvec_s v84;     // 0x84
    f32 f90;         // 0x90
    u8 pad94[0x98 - 0x94];
    u8 b98; // 0x98
    u8 pad99[0x9c - 0x99];

    union {
        u32 flags; // 0x9c

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 : 8;
            u32 b10 : 1;
            u32 : 1;
            u32 b12 : 1;
            u32 : 2;
            u32 b15 : 1;
            u32 : 5;
            u32 b21 : 1;
        };
    }; // 0x9c
};

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
    union {
        numtx_s matrix; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    nuvec_s initial_position; // 0x40
    nuvec_s screen_pos;       // 0x4c
    nuvec_s mid_position;     // 0x58
    nuvec_s bounds_min;       // 0x64
    nuvec_s bounds_max;       // 0x70
    nuvec_s decal_offset;     // 0x7c
    nuvec_s f88;              // 0x88
    nuvec_s shadow_offset;    // 0x94

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    }; // 0xa0

    u32 draw_flags;                 // 0xa4
    u16 sa8;                        // 0xa8
    u16 saa;                        // 0xaa
    i32 score;                      // 0xac
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    f32 fb8;                        // 0xb8
    f32 fbc;                        // 0xbc
    f32 fc0;                        // 0xc0
    f32 fc4;                        // 0xc4
    f32 fc8;                        // 0xc8
    f32 decal_scale;                // 0xcc
    f32 fd0;                        // 0xd0
    f32 fd4;                        // 0xd4
    f32 respawn_timer;              // 0xd8
    f32 fdc;                        // 0xdc
    f32 reflect_y;                  // 0xe0
    void *antinode;                 // 0xe4
    u16 decal_rot_x;                // 0xe8
    u16 decal_rot_y;                // 0xea
    u16 decal_rot_z;                // 0xec
    u16 shadow_rot_x;               // 0xee
    u16 shadow_rot_y;               // 0xf0
    u16 shadow_rot_z;               // 0xf2
    u16 rot_x;                      // 0xf4
    u16 rot_y;                      // 0xf6
    u16 rot_z;                      // 0xf8
    u16 pickup_x_rotation;          // 0xfa
    u16 pickup_y_rotation;          // 0xfc
    char name[0x10];                // 0xfe
    i16 platform_id;                // 0x10e
    i16 platform_id2;               // 0x110
    u8 pad112[0x118 - 0x112];
    u8 b118;         // 0x118
    i8 score_mult;   // 0x119
    u8 b11a;         // 0x11a
    u8 b11b;         // 0x11b
    i8 b11c;         // 0x11c
    u8 b11d;         // 0x11d
    i8 throw_spin_x; // 0x11e

    union {
        struct {
            u16 b122_0 : 1;         // 0x122
            u16 transform_type : 2; // 0x122 bits 1-2
            u16 b122_3 : 1;         // 0x122 bit 3
            u16 b122_4 : 1;         // 0x122 bit 4
            u16 b122_5 : 1;         // 0x122 bit 5
            u16 b122_6 : 1;         // 0x122 bit 6
            u16 b122_7 : 1;         // 0x122 bit 7
            u16 b122_8 : 1;         // 0x122 bit 8
            u16 b122_9 : 1;         // 0x122 bit 9
            u16 b122_10 : 1;        // 0x122 bit 10
        };

        u16 b122; // 0x122
    }; // 0x11f

    u8 b121; // 0x121
    u16 torpedo_type : 3;
    f32 scale; // 0x124
};
struct FLOWBOXACTION_s;

struct FLOWBOX {
    u8 parent_count;      // 0x00
    u8 loop_parent_count; // 0x01
    u8 child_count;       // 0x02
    u8 type;              // 0x03

    union { // size 0x4
        i32 runtime_id;

        struct {                            // size 0x4
            u8 ai_trigger_group;            // 0x04
            u8 unknown_05_trigger_group[3]; // 0x05
        };
    }; // 0x04

    u8 last_process_frame; // 0x08
    u8 loop_checksum;      // 0x09

    union { // size 0x2
        u16 state_flags;

        struct {                       // size 0x2
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
            u16 unk0b : 1;             // 0x0a:11
            u16 output_only : 1;       // 0x0a:12
            u16 story_mode : 1;        // 0x0a:13
            u16 freeplay : 1;          // 0x0a:14
        };
    }; // 0x0a

    union {
        void *data;                      // 0x0c
        u8 *condition_data;              // 0x0c
        struct FLOWBOXACTION_s *actions; // 0x0c
    }; // 0x0c

    FLOWBOX **parents;  // 0x10
    FLOWBOX **children; // 0x14
    u8 *output_indices; // 0x18
    char *name;         // 0x1c
};

extern float g_unk009bc36c[1];
struct Giz00485520;
i32 GizForce_Complete(Giz00485520 *g);
struct Giz00485520;

struct ZIPUP_s {
    char name[0x10];               // 0x00
    nuvec_s lower_position;        // 0x10
    nuvec_s hook_origin;           // 0x1c
    nuvec_s upper_position;        // 0x28
    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    nuvec_s hook_position;         // 0x38
    nuvec_s rider_start_offset;    // 0x44
    nuvec_s rider_target_position; // 0x50
    GameObject_s *occupant;        // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 pad66[0x68 - 0x66];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1;
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;
    u16 visible : 1;
    u16 in_use : 1;
    u16 b9 : 1;
    u16 b10 : 1;
    u8 pad6a[0x6c - 0x6a];
    f32 lower_ground_height; // 0x6c
    f32 upper_ground_height; // 0x70
    u16 lower_x_rotation;    // 0x74
    u16 upper_x_rotation;    // 0x76
    u16 lower_z_rotation;    // 0x78
    u16 upper_z_rotation;    // 0x7a
    i16 lower_sfx;           // 0x7c
    i16 upper_sfx;           // 0x7e
    u8 lower_b100;           // 0x80
    u8 upper_b101;           // 0x81
};

struct GRAPPLEROPEPOINT_s {
    nuvec_s pos; // 0x00
    u8 padc[0x24 - 0xc];
};
typedef struct GRAPPLEROPEPOINT_s GRAPPLEROPEPOINT;

struct GRAPPLE_s {
    char name[0x10];         // 0x00
    nuvec_s position;        // 0x10
    u8 has_terrain_platform; // 0x1c
    u8 b1d;                  // 0x1d

    union {
        u8 b1e; // 0x1e, the low byte of the flags

        struct {
            u16 active : 1;     // 0x1e
            u16 visible : 1;    // 0x1e bit 1
            u16 disabled : 1;   // 0x1e bit 2
            u16 reversed : 1;   // 0x1e bit 3
            u16 b4 : 1;         // 0x1e bit 4
            u16 no_special : 1; // 0x1e bit 5
            u16 b6 : 2;         // 0x1e bits 6-7
            u16 b8 : 8;         // 0x1f
        };
    }; // 0x1e

    u16 y_rotation;                  // 0x20
    u16 x_rotation;                  // 0x22
    nuvec_s ground_position;         // 0x24
    nuvec_s hook_position;           // 0x30
    nuvec_s shadow_probe_position;   // 0x3c
    u16 ground_x_rotation;           // 0x48
    u16 ground_z_rotation;           // 0x4a
    f32 f4c;                         // 0x4c
    f32 rope_length;                 // 0x50
    void *attached_object;           // 0x54
    f32 f58;                         // 0x58
    GRAPPLEROPEPOINT rope_points[6]; // 0x5c
    nuvec_s target_rope_points[6];   // 0x134
    nuhspecial_s display_special;    // 0x17c
    char name2[0x10];                // 0x188
    struct GIZMO_s *gizmo;           // 0x198
};

// from lb1 batman/gameai_unk.cpp
void FUN_00444440(AI_CONTROL_SYSTEM *system) {
    AI_CONTROL_SLOT *controller;
    i32 end;
    i32 frame;
    nuinstanim_s *animation;
    instnugcutscene_s *cut;
    i32 active;
    u16 flags;
    if (system == NULL) {
        return;
    }
    controller = (AI_CONTROL_SLOT *)NuLinkedListGetHead(&system->active);
    while (controller != NULL) {
        controller->flags_word &= (u16)~0x20u;
        active = 1;
        switch (controller->target_type) {
            case 0: {
                if ((controller->flags_word & 4) != 0 && NuSpecialGetVisibilityFn(&controller->special) == 0) {
                    active = 0;
                    break;
                }
                nuhspecial_s *sp = &controller->special;
                animation = (struct nuinstanim_s *)NuSpecialGetInstAnim(sp);
                if (animation != NULL && sp->scene->instance_animation_data[animation->anim_ix] != NULL) {
                    void *data = sp->scene->instance_animation_data[animation->anim_ix];
                    end = (i32)NuAnimEndFrameOld(data);
                    if (end > 1024) {
                        end = 1024;
                    }
                    frame = (i32)animation->ltime;
                    if (frame < 1) {
                        frame = 1;
                    } else if (frame > end) {
                        frame = end;
                    }
                } else {
                    frame = 1;
                }
                --frame;
                active = controller->on_frames[frame / 32] & (1 << (frame % 32));
                break;
            }
            case 1:
                cut = controller->cutscene;
                end = (i32)cut->scene->duration;
                if (end > 1024) {
                    end = 1024;
                }
                frame = (i32)cut->current_frame;
                if (frame < 1) {
                    frame = 1;
                } else if (frame > end) {
                    frame = end;
                }
                --frame;
                active = controller->on_frames[frame / 32] & (1 << (frame % 32));
                break;
            case 2:
                if (controller->buildit->build_state != 2) {
                    active = 0;
                }
                break;
            case 11:
                if (controller->dig->u70 != 1) {
                    active = 0;
                }
                break;
            case 3:
                if (GizmoGetOutput(WORLD->gizmoSys2b0c, controller->gizmo, controller->gizmo_output, 1) == 0) {
                    active = 0;
                }
                break;
            case 4:
                if ((controller->blowup->output_flags & 1) != 0) {
                    active = 0;
                } else {
                    active = 1;
                }
                break;
            case 6:
                if (controller->flowbox->finished == 0) {
                    active = 0;
                }
                break;
            case 5:
                end = (i32)g_unk009bbee8[controller->fake_animation_id];
                if (end > 1024) {
                    end = 1024;
                }
                frame = (i32)g_unk009bc36c[controller->fake_animation_id];
                if (frame < 1) {
                    frame = 1;
                } else if (frame > end) {
                    frame = end;
                }
                --frame;
                active = controller->on_frames[frame / 32] & (1 << (frame % 32));
                break;
            case 7:
                if (GizForce_Complete((struct Giz00485520 *)controller->force) == 0) {
                    active = 0;
                }
                break;
            case 8:
                if (controller->obstacle->parts->state != 2) {
                    active = 0;
                }
                break;
            case 9: {
                if (!controller->zipup->active || !controller->zipup->visible) {
                    active = 0;
                }
                break;
            }
            case 10: {
                if (!controller->grapple->active || !controller->grapple->visible) {
                    active = 0;
                }
                break;
            }
        }
        if (active != 0) {
            controller->flags_word |= 0x20;
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->open = (u8)((controller->flags_word >> 3) & 1);
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] &= ~controller->off_flags;
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] |= controller->on_flags;
            flags = controller->flags_word;
            if ((flags & 2) != 0) {
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~flags & 1] &= ~controller->off_flags;
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~controller->flags_word & 1] |= controller->on_flags;
            }
        } else {
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->open = (u8)((controller->flags_word >> 4) & 1);
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] &= ~controller->on_flags;
            (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[controller->flags_word & 1] |= controller->off_flags;
            flags = controller->flags_word;
            if ((flags & 2) != 0) {
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~flags & 1] &= ~controller->on_flags;
                (*(struct AIPATHCNX_s **)&controller->unknown_08)->traversal_flags[(u8)~controller->flags_word & 1] |=
                    controller->off_flags;
            }
        }
        controller = (AI_CONTROL_SLOT *)NuLinkedListGetNext(&system->active, &controller->links);
    }
}

// from lb1 batman/gameai_unk.cpp
extern "C" i32 oneAtOnce_CanAttack(GameObject_s *obj, GameObject_s *target) {
    if (obj == NULL) {
        return 0;
    }
    if ((*(u32 *)((u8 *)obj + 0x1378) & 0x4000) == 0) {
        return 1;
    }
    if (obj->b1528 == 0xff) {
        return 0;
    }
    return Player[obj->b1528] == target;
}

struct Unk448a10Inner {
    char pad0[0x24c];
    i8 group;
};

struct Unk448a10Owner {
    char pad0[0x374];
    Unk448a10Inner *inner;
};
struct Unk448a10Api;

struct Unklb1x_448_a10Obj {
    u8 pad0[0x80 - 0x0];
    nuvec_s collision_position;
    u8 pad8c[0x1fc - 0x8c];
    u32 flags_1fc;
    u8 pad200[0x374 - 0x200];
    Unk448a10Api *opponent;
    u8 pad378[0x1416 - 0x378];
    u8 flags_1416;
    u8 pad1417[0x1528 - 0x1417];
    u8 slot;
    u8 pad1529[0x15a8 - 0x1529];
};

struct Unk448a10Api {
    Unklb1x_448_a10Obj *owner; // 0x0
};

struct Unk448a10Obj {
    u8 pad0[0x80 - 0x0];
    nuvec_s collision_position;
    u8 pad8c[0x1fc - 0x8c];
    u32 flags_1fc;
    u8 pad200[0x374 - 0x200];
    Unk448a10Api *opponent;
    u8 pad378[0x1378 - 0x378];
    u32 flags_1416; // 0x1378
    u8 pad137c[0x1528 - 0x137c];
    u8 slot;
    u8 pad1529[0x15b0 - 0x1529];
};

struct Unk448a10Ent {
    Unk448a10Obj *obj;
    f32 distance;
};

struct Unk448a10Row {
    Unk448a10Ent ents[17];
};

extern Unk448a10Row g_unk009bbf00[8];
extern f32 g_unk0090d4f0;
extern f32 g_unk0090d4f4;
extern i32 AtOnce_attackersPerRow;

// from lb1 legogame/gameai_unk.cpp
extern "C" f32 oneAtOnce_GetHoldRange(GameObject_s *owner_) {
    Unk448a10Owner *owner = (Unk448a10Owner *)owner_;
    i32 n = 0;
    i32 row = 0;
    i32 group = owner->inner->group;
    if ((u32)group <= 8) {
        i32 j = 0;
        Unk448a10Obj *o = g_unk009bbf00[group].ents[0].obj;
        while (o != 0 && j < 17) {
            if ((void *)o == (void *)owner) {
                return (f32)row * g_unk0090d4f0 + g_unk0090d4f4;
            }
            if (o->slot == 0xff) {
                n++;
            }
            if (n >= AtOnce_attackersPerRow) {
                row++;
                n = 0;
            }
            j++;
            o = g_unk009bbf00[group].ents[j].obj;
        }
        return g_unk0090d4f4;
    }
    return 0.75f;
}
struct GIZMOSYS_s;
struct GIZMO_s;
struct Giz00485520;

i32 GizForce_Complete(Giz00485520 *g);
struct Unklb1x_448_a10Obj;

extern f32 g_unk0090d4f0;
extern f32 g_unk0090d4f4;

// from saga-pc legogame/gameai.cpp
void oneAtOnce_SetNumAttackers(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    if (attackers > 4) {
        attackers = 4;
    }
    AtOnce_maxAttackers = attackers;
}

static i32 AtOnce_attackersPerRow = 32;

// from saga-pc legogame/gameai.cpp
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    AtOnce_attackersPerRow = attackers;
}

// TCS layout, from saga-pc nu2api/nucore/nulist.h

// TCS layout, from saga-pc legoapi/ai/core/gameai.h

void UnkSetClampedF32(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0090d4f0 = x;
}

void UnkSetClampedF32B(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0090d4f4 = x;
}

extern Unk448a10Row g_unk009bbf00[8];

// from lb1 legogame/gameai_unk.cpp
void oneAtOnce_MaintainArray(void) {
    Unk448a10Obj *previous_attackers[8][4];
    i32 attacker_count[8] = {0, 0, 0, 0};
    i32 previous_count[8] = {0, 0, 0, 0};
    Unk448a10Obj *object;
    i32 index;
    i32 player_index;
    i32 slot;
    i32 previous;
    i32 sort_slot;
    u8 old_player;
    f32 distance;

    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        object = &((Unk448a10Obj *)Obj)[index];
        if (object == NULL || (object->flags_1fc & 1) == 0 || (object->flags_1fc & 0x1000) == 0 || object->opponent == NULL ||
            (object->flags_1416 & 0x4000) == 0) {
            continue;
        }
        old_player = object->slot;
        if (old_player != 0xff) {
            previous_attackers[old_player][previous_count[old_player]++] = object;
        }
        object->slot = 0xff;
        for (player_index = 0; player_index < 8; ++player_index) {
            if (Player[player_index] != NULL && object->opponent->owner == (Unklb1x_448_a10Obj *)Player[player_index]) {
                slot = attacker_count[player_index];
                g_unk009bbf00[player_index].ents[slot].obj = object;
                g_unk009bbf00[player_index].ents[slot].distance =
                    NuVecDistSqr(&((Unk448a10Obj *)Player[player_index])->collision_position, &object->collision_position, NULL);
                ++attacker_count[player_index];
                break;
            }
        }
    }
    for (player_index = 0; player_index < 8; ++player_index) {
        g_unk009bbf00[player_index].ents[attacker_count[player_index]].obj = NULL;
        g_unk009bbf00[player_index].ents[attacker_count[player_index]].distance = 1e9f;
    }
    for (player_index = 0; player_index < 8; ++player_index) {
        if (Player[player_index] == NULL) {
            continue;
        }
        for (slot = 0; g_unk009bbf00[player_index].ents[slot].obj != NULL; ++slot) {
            for (previous = 0; previous < 4; ++previous) {
                if (previous_attackers[player_index][previous] == g_unk009bbf00[player_index].ents[slot].obj) {
                    g_unk009bbf00[player_index].ents[slot].distance = (f32)((f64)g_unk009bbf00[player_index].ents[slot].distance * 0.75);
                }
            }
            for (sort_slot = 0; sort_slot < attacker_count[player_index] - slot; ++sort_slot) {
                if (g_unk009bbf00[player_index].ents[sort_slot].distance > g_unk009bbf00[player_index].ents[sort_slot + 1].distance) {
                    distance = g_unk009bbf00[player_index].ents[sort_slot].distance;
                    object = g_unk009bbf00[player_index].ents[sort_slot].obj;
                    g_unk009bbf00[player_index].ents[sort_slot].obj = g_unk009bbf00[player_index].ents[sort_slot + 1].obj;
                    g_unk009bbf00[player_index].ents[sort_slot].distance = g_unk009bbf00[player_index].ents[sort_slot + 1].distance;
                    g_unk009bbf00[player_index].ents[sort_slot + 1].obj = object;
                    g_unk009bbf00[player_index].ents[sort_slot + 1].distance = distance;
                }
            }
        }
        for (slot = 0; slot < AtOnce_maxAttackers && g_unk009bbf00[player_index].ents[slot].obj != NULL; ++slot) {
            g_unk009bbf00[player_index].ents[slot].obj->slot = (u8)player_index;
        }
    }
}

struct AIGROUP_s;

struct AIROW_s {
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[0x34 - 0x32];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    }; // 0x34
};

struct AIGROUP_s {
    APIOBJECT_s *leader; // 0x00
    i16 rotation_speed;  // 0x04
    u8 row_count;        // 0x06
    u8 member_count;     // 0x07
    u8 count_across;     // 0x08
    u8 pad9[0xc - 0x9];
    APIOBJECT_s *members[16]; // 0x0c
    i32 member_is_alive;      // 0x4c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    }; // 0x50

    AIROW_s rows[4]; // 0x54
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct PLAYERITEMPLACE_s {
    i16 id;    // 0x00
    u16 mask;  // 0x02
    f32 off0;  // 0x04
    f32 off1;  // 0x08
    f32 off2;  // 0x0c
    i32 rot0;  // 0x10
    i32 rot1;  // 0x14
    i32 rot2;  // 0x18
    f32 scale; // 0x1c
    u8 flags;  // 0x20
    u8 pad21;  // 0x21
    u8 pad22;  // 0x22
    u8 pad23;  // 0x23
};

struct PLAYERITEMTYPE_s {
    char name[0x20];              // 0x00
    char bolt_type[0x10];         // 0x20
    u64 flags;                    // 0x30
    f32 hold_time;                // 0x38
    f32 respawn_time;             // 0x3c
    f32 lifetime;                 // 0x40
    nuvec_s shoot_offset;         // 0x44
    PLAYERITEMPLACE_s hold;       // 0x50
    PLAYERITEMPLACE_s putaway[2]; // 0x74
    i16 level_object;             // 0xbc
    i16 throw_action;             // 0xbe
    i16 bash_action;              // 0xc0
    i16 idle_action;              // 0xc2
    i16 in_action;                // 0xc4
    i16 out_action;               // 0xc6
    i16 shoot_action;             // 0xc8
    i16 shootback_action;         // 0xca
    i16 shootleft_action;         // 0xcc
    i16 shootright_action;        // 0xce
    i16 run_action;               // 0xd0
    i16 walk_action;              // 0xd2
    i16 tiptoe_action;            // 0xd4
    i16 jump_action;              // 0xd6
    i16 land_action;              // 0xd8
    i16 sfx_pickup;               // 0xda
    i16 sfx_putdown;              // 0xdc
    i16 sfx_shoot;                // 0xde
    i16 sfx_smash;                // 0xe0
    i16 sfx_update;               // 0xe2
    i16 sfx_putaway;              // 0xe4
    i16 sfx_takeout;              // 0xe6
    i16 sfx_bash;                 // 0xe8
    u16 plug_mask;                // 0xea
    i16 terrain_id;               // 0xec
    u8 max_ammo;                  // 0xee
    u8 bolt_id;                   // 0xef
    i8 rating;                    // 0xf0
    i8 putaway_count;             // 0xf1
    u8 index;                     // 0xf2
    u8 padff;                     // 0xf3
    nuhspecial_s special;         // 0xf4
    i16 gdeb_kill[3];             // 0x100
    i16 pdeb_kill[3];             // 0x106
};

extern i32 g_unk009c4198;
i32 Arcade_GetMode(u32 *flags);
struct CHARACTERMODEL_s;
struct CHARACTERDATA;
struct APIANIMATION_s;

struct APICHARSYS_s {
    i32 character_count;        // 0x00
    i32 model_capacity;         // 0x04
    i32 model_id_capacity;      // 0x08
    i32 permanent_model_count;  // 0x0c
    i32 loaded_model_count;     // 0x10
    i32 animation_capacity;     // 0x14
    CHARACTERMODEL_s *models;   // 0x18
    i16 *playermodelids;        // 0x1c
    CHARACTERDATA *char_data;   // 0x20
    APIANIMATION_s *animations; // 0x24
    i32 i28;                    // 0x28
    i32 animation_count;        // 0x2c
    i32 i30;                    // 0x30
    void *set_creature_lights;  // 0x34
};

extern APICHARSYS_s *apicharsys;
GameObject_s *AddCreature(u32 idx, void *arg);
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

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

struct GAMECHARACTERDATA_s {
    u8 pad0[0x50];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    u8 pad58[0xa0 - 0x58];
    f32 viewrange;      // 0xa0
    f32 heardistance;   // 0xa4
    f32 max_viewheight; // 0xa8
    f32 min_viewheight; // 0xac
    u8 padb0[0xf0 - 0xb0];
    u32 flagsf0; // 0xf0
    u32 flagsf4; // 0xf4
    u32 flagsf8; // 0xf8
    u32 flagsfc; // 0xfc
    u8 pad100[0x17c - 0x100];
    u8 hit_points;        // 0x17c
    u8 shield_hit_points; // 0x17d
};

void InitPlayerAI(GameObject_s *object_);
struct PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, struct PLAYERITEMTYPE_s *type, struct GIZMOBLOWUP_s *blowup, i32 held,
                                         i32 current, i32 def, f32 f);
void FUN_005d9300(GameObject_s *obj, i32 current);
struct SPLINEPOS_s;
extern "C" void InitSplinePosition(struct SPLINEPOS_s *position, struct nugspline_s *spline, f32 distance, i32 looping);

struct SPLINEPOS_s {
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

extern "C" void PointAlongSpline(struct nugspline_s *spline, f32 along, NUVEC *position, u16 *angle, u16 *pitch, i32 looping);
void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);
void ResetPlayerMoves(GameObject_s *object_);
void GetTopBot(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
struct RUMBLE_PACKET_RESOURCE;
void ResetRumble(struct RUMBLE_PACKET_RESOURCE *packet);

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
struct RTL_DATA;
void FUN_00613220(void *c, RTL_DATA *b, void *a);
struct RTL_SET;

struct SOCKROT_s {
    u16 x; // 0x00
    u16 y; // 0x02
};
typedef struct SOCKROT_s SOCKROT;

struct SOCKPOSITION_s {
    u8 unknown_0;              // 0x00
    i8 sock_index;             // 0x01
    i16 segment;               // 0x02
    f32 ratio;                 // 0x04
    NUVEC midpoint;            // 0x08
    NUVEC camera_position;     // 0x14
    SOCKROT camera_rotation;   // 0x20
    SOCKROT midpoint_rotation; // 0x24
    i16 next_segment;          // 0x28
    i8 candidate_count;        // 0x2a
    u8 flags;                  // 0x2b
    f32 distance;              // 0x2c
    f32 normalized_distance;   // 0x30
    u32 candidate_mask;        // 0x34
};

extern i32 Door_NextSock;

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

extern i32 complexsockposition_forcesock;
typedef struct SOCKSYS_s SOCKSYS;
typedef struct SOCKPOSITION_s SOCKPOSITION;
void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);
void ComplexSockAngles(SOCKROT *angles);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room, i16 room, struct nugscn_s *scene);
extern "C" i32 reset_restart;
struct AIPACKET;
struct AIPATH;
void AISysCharacterSetPath(struct AIPACKET *packet, struct AIPATH *path);
struct AIPACKET;
struct AIPATH;
void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position, AIPATHCNX_s *connection, i32 direction);
struct AISYS;
struct APIOBJECT;
struct AIPACKET;
void AISysGetCharacterPathPos(struct AISYS *system, struct APIOBJECT *object, struct AIPACKET *packet, i32 checks, i32 ground);
struct AISYS;
struct APIOBJECT;
struct AIPACKET;
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);
void FUN_004b8c70(GameObject_s *obj);
void FUN_004dc920(GameObject_s *o_);
void GameObjectOrigin(GameObject_s *object);
extern u8 aicreature_sets_alive[16];
int rtlDynamicAlloc(void);
i32 rtlDynamicSetType(i32 id, i32 type);
i32 rtlDynamicEnable(i32 id, i32 enabled);

extern i16 g_unk00908850;

// from lb1 batman/gameai_unk.cpp
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, AIPATHINFO_s *path_info_, AIGROUP_s *group,
                                 i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item) {
    AIPATHINFO_s *path_info = path_info_;
    GameObject_s *obj;
    GameObject_s *object;
    NUVEC point;
    NUVEC offset;
    u16 yaw;
    i32 pitch;
    AIROW_s *row;
    u32 column;
    if (position == NULL && spline == NULL) {
        return NULL;
    }
    if (g_unk009c4198 != 0 && model != g_unk00908850) {
        return NULL;
    }
    if (Arcade_GetMode(NULL) == 0 || (u32)model > 0x153 || apicharsys->playermodelids[model] == -1) {
        return NULL;
    }
    obj = AddCreature(model, NULL);
    object = obj;
    if (object != NULL) {
        object->flags1f8 |= 0x400;
        if (WORLD->area != NULL && (WORLD->area->flags & 0x8000) != 0) {
            if ((apicharsys->char_data[model].model_flags & 0x200) != 0) {
                object->flags1f8 |= 4;
            } else if ((apicharsys->char_data[model].model_flags & 4) == 0) {
                object->flags1f8 |= 1;
            }
        } else {
            if ((apicharsys->char_data[model].model_flags & 0x200) != 0) {
                object->flags1f8 |= 4;
            } else if ((apicharsys->char_data[model].model_flags & 4) != 0) {
                object->flags1f8 |= 1;
            }
        }
        object->flags1580 |= 1;
        if ((apicharsys->char_data[model].model_flags & 0x1000) != 0) {
            object->flags1580 |= 4;
        }
        object->view_distance = apicharsys->char_data[model].game_character->viewrange;
        object->hear_distance = apicharsys->char_data[model].game_character->heardistance;
        object->max_view_height = apicharsys->char_data[model].game_character->max_viewheight;
        object->min_view_height = apicharsys->char_data[model].game_character->min_viewheight;
        object->flags480 &= ~0x5000;
        object->flags140c &= ~0x2007;
        object->nearest_opponent = NULL;
        object->antinode_timer = 0.0f;
        object->pending_nearest_opponent = NULL;
        object->pending_nearest_metric = 1000000000.0f;
        (*(struct GameObject_s **)&object->p374) = NULL;
        object->pending_opponent = NULL;
        object->pending_opponent_metric = 1000000000.0f;
        object->mask270 = 0;
        object->mask13c8 = 0;
        object->alert_target_timer = 0.0f;
        object->f13e4 = 0.0f;
        object->alert_target = NULL;
        InitPlayerAI(obj);
        if (item != NULL) {
            if (item != (struct PLAYERITEMTYPE_s *)-1) {
                PlayerItems_AddItem(obj, item, NULL, 1, 1, 1, item->lifetime);
            }
        } else {
            FUN_005d9300(obj, 1);
        }
        if (spline != NULL) {
            InitSplinePosition(&(*(struct SPLINEPOS_s *)&object->movement_spline), spline, 0.0f, spline_mode);
            PointAlongSpline((*(struct SPLINEPOS_s *)&object->movement_spline).spline,
                             (*(struct SPLINEPOS_s *)&object->movement_spline).along, &point, &yaw, (u16 *)&pitch,
                             (*(struct SPLINEPOS_s *)&object->movement_spline).looping);
            object->u246 = object->yaw58 = (*(u16 *)&object->facing_angle) = yaw;
            object->pitch_angle = (u16)-pitch;
            if (spline_offset != NULL) {
                object->movement_spline_offset = *spline_offset;
                if (object->movement_spline_offset.x != 0.0f || object->movement_spline_offset.y != 0.0f ||
                    object->movement_spline_offset.z != 0.0f) {
                    NuVecRotateX(&offset, &object->movement_spline_offset, object->pitch_angle);
                    NuVecRotateY(&offset, &offset, object->u246);
                    NuVecAdd(&point, &point, &offset);
                }
            }
            object->position = point;
        } else {
            object->position = *position;
            (*(u16 *)&object->facing_angle) = object->yaw58 = object->u246 = (u16)angle;
            if (group != NULL) {
                AddToAIGroup(group, (APIOBJECT_s *)object);
                offset.x = ((object->group_column + 1) / 2) * group->x_spacing;
                if ((object->group_column & 1) != 0) {
                    offset.x = -offset.x;
                }
                offset.y = 0.0f;
                offset.z = -group->z_spacing * object->group_row;
                NuVecRotateY(&offset, &offset, angle);
                NuVecAdd(&object->position, &object->position, &offset);
            }
        }
        ResetPlayerMoves(object);
        object->v80 = object->position;
        object->v98 = object->v80;
        plr_lastpos = object->v80;
        object->v8c = object->v80;
        object->velocity = v000;
        GetTopBot(obj);
        GameObjectDimensions(obj);
        ResetRumble(&((struct GAMEPAD_s *)object->p112c)->rumble);
        FUN_00613220(&object->position, (RTL_DATA *)&object->lighting_packet, ((struct RTL_SET *)WORLD->rtl_set));
        (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index = -1;
        (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment = -1;
        if (WORLD->sock_sys != NULL) {
            if (Door_NextSock != -1 && WORLD->sock_sys->socks[Door_NextSock].valid != 0) {
                complexsockposition_forcesock = Door_NextSock;
            }
            ComplexSockPosition(WORLD->sock_sys, &object->position, (*(struct SOCKPOSITION_s *)&object->sock_pos870).sock_index,
                                (*(struct SOCKPOSITION_s *)&object->sock_pos870).segment,
                                &(*(struct SOCKPOSITION_s *)&object->sock_pos870));
            ComplexSockAngles(&(*(struct SOCKROT_s *)&object->sock_angles));
        }
        NuVecSinCosScale(&object->facing_direction.x, 1.0f, object->u246);
        object->flags1410 &= ~0x100000;
        object->b254 = 1;
        object->b15c1 = 0;
        object->b258 = 0;
        if (spline == NULL) {
            InitSurfaceInfo(obj);
            if (set_on_surface != 0) {
                SetObjOnSurface(obj, 0);
            }
        }
        PortalGameObject(obj, 1, 1, -1, WORLD->scn140);
        if (reset_restart != 0) {
            object->current_hp = object->hitpoints = ((struct CHARACTERDATA *)object->p54)->game_character->hit_points;
            object->shield_hitpoints = ((struct CHARACTERDATA *)object->p54)->game_character->shield_hit_points;
            object->shield_state = 4;
        }
        object->flags1fc &= ~4;
        object->f152c = 1.0f;
        object->b257 = 0;
        object->b9db = 0xff;
        object->effect_flags = 0;
        object->flags1f8 |= 0x100;
        object->flags1f8 ^= 0x100;
        memset(&(*(struct AIPATHINFO_s *)&object->path), 0, sizeof((*(struct AIPATHINFO_s *)&object->path)));
        object->s3b4 = -1;
        object->b3cc = 0xff;
        object->b3cd = 0;
        if (spline == NULL) {
            if (path_info != NULL) {
                AISysCharacterSetPath((struct AIPACKET *)(AIPACKET_s *)&(*(u32 *)&object->process290), (struct AIPATH *)path_info->path);
                AISysCharacterSetPathCnx((AIPACKET_s *)&(*(u32 *)&object->process290), &object->position, path_info->connection,
                                         path_info->direction);
            }
            if (object->path_connection == NULL) {
                AISysGetCharacterPathPos((struct AISYS *)WORLD->aiSys2bf8, (struct APIOBJECT *)object,
                                         (struct AIPACKET *)(AIPACKET_s *)&(*(u32 *)&object->process290), 0xff, object->b24d);
            }
        }
        AIScriptProcessorInit(WORLD->aiSys2bf8, (AIPACKET_s *)&(*(u32 *)&object->process290),
                              (AISCRIPTPROCESS_s *)&(*(u32 *)&object->process290), 0, (char *)((int)script_name), 0, 1, NULL, NULL);
        object->previous_floor_height = 2000000.0f;
        if (object->group != NULL) {
            object->group->member_is_alive |= (u32)((u64)1 << object->group_member_index);
            row = &object->group->rows[object->group_row];
            column = object->group_member_index - object->group_row * object->group->count_across;
            row->is_alive |= (u8)((u64)1 << column);
            if (object->group_column == 0) {
                row->position = object->position;
                row->path_info = (*(struct AIPATHINFO_s *)&object->path);
                row->rotation = object->u246;
                row->next_connection = NULL;
                row->flags &= ~2;
            }
        }
        FUN_004b8c70(obj);
        FUN_004dc920(obj);
        GameObjectOrigin(obj);
        object->saved_position = object->last_safe_position = object->position;
        if ((u32)(creature_set - 1) <= 15) {
            object->creature_set = (u8)creature_set;
            ++aicreature_sets_alive[creature_set - 1];
        }
        object->dynamic_light_id = rtlDynamicAlloc();
        if (object->dynamic_light_id != -1) {
            rtlDynamicSetType(object->dynamic_light_id, 2);
            rtlDynamicEnable(object->dynamic_light_id, 0);
        }
    }
    return obj;
}

struct Unk445de0Inner {
    char pad0[0x13c];
    u8 f13c;
    char pad13d[0x1d8 - 0x13d];
    u16 f1d8;
};

struct Unk445de0Mid {
    char pad0[0x24];
    Unk445de0Inner *inner;
};

struct Unk445de0Obj {
    char pad0[0x54];
    Unk445de0Mid *mid;
    char pad58[0x1f8 - 0x58];
    u32 f1f8;
    u8 f1fc;
    char pad1fd[0x3c8 - 0x1fd];
    u8 f3c8;
    char pad3c9[0x1648 - 0x3c9];
};

// from saga-pc legogame/gameai.cpp
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count) {
    AI_CONTROL_SYSTEM *system = (AI_CONTROL_SYSTEM *)AISysBufferAlloc(buffer, end, sizeof(*system));
    if (system != NULL) {
        memset(system, 0, sizeof(*system));
        system->controllers = (AI_CONTROL_SLOT *)AISysBufferAlloc(buffer, end, (u32)count * sizeof(AI_CONTROL_SLOT));
        if (system->controllers != NULL) {
            system->capacity = count;
            AIPathCnxControlSysReset(system);
        }
    }
    return system;
}

void Unk_00448220(void) {
}

struct LevelScriptView {
    u8 pad0[8];
    char *name; // 0x8
};

struct LEVELSCRIPTPROCESS_s {
    char name[0x10];         // 0x00
    u8 processor[4];         // 0x10, AISCRIPTPROCESS
    LevelScriptView *script; // 0x14
    u8 pad18[0xb4 - 0x18];
    char *trigger_area; // 0xb4
    char *locator;      // 0xb8
    char *locator_set;  // 0xbc
    u8 padc0[0xdc - 0xc0];
};

// AIProcessor gizmo callbacks (RegisterGizmo 0x449e50, prefix "ai_"): one
// gizmo per level script processor.

typedef struct AIPROCESSORGIZMO_s {
    u8 pad0[0x60];
    u32 b0 : 1;
    u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

extern "C++" void AISysCharacterSetPath(struct AIPACKET *packet, struct AIPATH *path);

extern "C++" void AISysGetCharacterPathPos(struct AISYS *system, struct APIOBJECT *object, struct AIPACKET *packet, i32 checks, i32 ground);

struct PathPosBlk4 {
    u32 a;
};

struct PathPosBlk8 {
    PathPosBlk4 a, b;
};

struct PathPosBlk16 {
    PathPosBlk8 a, b;
};

struct PathPosBlk32 {
    PathPosBlk16 a, b;
};

struct PathPosBlk64 {
    PathPosBlk32 a, b;
};

struct PathPosBlk128 {
    PathPosBlk64 a, b;
};

struct PathPosBlk256 {
    PathPosBlk128 a, b;
};

struct PathPosObject {
    u32 pad0;
    void *ai; // 0x04
    PathPosBlk64 pad8;
    PathPosBlk16 pad48;
    PathPosBlk4 pad58;
    nuvec_s position; // 0x5c
    PathPosBlk256 pad68;
    PathPosBlk256 pad168;
    PathPosBlk16 pad268;
    PathPosBlk8 pad278;
};

struct PathPosPacket {
    u8 pad0[0x14c];
    nuvec_s terrain_origin;     // 0x14c
    u8 path_info[0x1c];         // 0x158
    nuvec_s last_path_position; // 0x174
    u8 pad180[0x2a0 - 0x180];
};

extern "C" void AISysGetPathPos2(struct AISYS *system, nuvec_s *position, void *path_info, nuvec_s *path_position, struct AIPATH *path) {
    if (system != NULL && position != NULL && path_info != NULL) {
        PathPosPacket packet;
        PathPosObject object;
        memset(&object, 0, sizeof(object));
        memset(&packet, 0, sizeof(packet));
        object.ai = &packet;
        object.position = *position;
        packet.terrain_origin = *position;
        if (path != NULL) {
            AISysCharacterSetPath((struct AIPACKET *)&packet, path);
        }
        AISysGetCharacterPathPos(system, (struct APIOBJECT *)&object, (struct AIPACKET *)&packet, 0xff, 1);
        memcpy(path_info, packet.path_info, 0x1c);
        if (path_position != NULL) {
            *path_position = packet.last_path_position;
        }
    }
}

static i32 AIProcessor_GetMaxGizmos(void *world) {
    return 0x20;
}

struct LevelScriptProcessView_s {
    char name[0x10];         // 0x00
    u8 processor[4];         // 0x10, AISCRIPTPROCESS
    LevelScriptView *script; // 0x14
    u8 pad18[0xb4 - 0x18];
    char *trigger_area; // 0xb4
    char *locator;      // 0xb8
    char *locator_set;  // 0xbc
    u8 padc0[0xdc - 0xc0];
};

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 legogame/gameai_unk.cpp
static void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    i32 i;
    LevelScriptProcessView_s *item = (LevelScriptProcessView_s *)((WORLDINFO_s *)world_ptr)->processors;
    if (item == NULL) {
        return;
    }
    for (i = 0; i < ((WORLDINFO_s *)world_ptr)->processor_count; ++i) {
        AddGizmo(gizmo_sys, type_id, NULL, &item[i]);
    }
}

void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused);

static char g_unk009bc494[0x10];

static char *AIProcessor_GetGizmoName(GIZMO_s *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    LEVELSCRIPTPROCESS_s *process = (LEVELSCRIPTPROCESS_s *)gizmo->object;
    if (NuStrLen(process->name) != 0) {
        return process->name;
    }
    if (process->script != NULL && process->script->name != NULL) {
        NuStrNCpy(g_unk009bc494, process->script->name, sizeof(g_unk009bc494));
    } else {
        NuStrCpy(g_unk009bc494, "");
    }
    i8 length = (i8)NuStrLen(g_unk009bc494);
    if (process->locator_set != NULL) {
        length += (i8)NuStrLen("()");
        length += (i8)NuStrLen(process->locator_set);
        if (length < 16) {
            NuStrCat(g_unk009bc494, "(");
            NuStrCat(g_unk009bc494, process->locator_set);
            NuStrCat(g_unk009bc494, ")");
        }
    } else if (process->locator != NULL) {
        length += (i8)NuStrLen("()");
        length += (i8)NuStrLen(process->locator);
        if (length < 16) {
            NuStrCat(g_unk009bc494, "(");
            NuStrCat(g_unk009bc494, process->locator);
            NuStrCat(g_unk009bc494, ")");
        }
    } else if (process->trigger_area != NULL) {
        length += (i8)NuStrLen("()");
        length += (i8)NuStrLen(process->trigger_area);
        if (length < 16) {
            NuStrCat(g_unk009bc494, "(");
            NuStrCat(g_unk009bc494, process->trigger_area);
            NuStrCat(g_unk009bc494, ")");
        }
    }
    return g_unk009bc494;
}

static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
    }
    return 0;
}

static i32 AIProcessor_GetNumOutputs(GIZMO_s *gizmo) {
    return 1;
}

char *AIProcessor_GetOutputName(GIZMO_s *gizmo, i32 output) {
    return AIProcessor_OutputName;
}

void AIProcessor_Activate(GIZMO_s *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        ((AIPROCESSORGIZMO *)gizmo->object)->disabled = active == 0;
    }
}

ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.progress_size = 0;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = NULL;
    addtype.fns.reserve_buffer_space_fn = NULL;
    addtype.fns.load_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    addtype.name = "AIProcessor";
    addtype.prefix = "ai_";
    addtype.fns.get_max_gizmos_fn = AIProcessor_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = AIProcessor_AddGizmos;
    addtype.fns.get_gizmo_name_fn = AIProcessor_GetGizmoName;
    addtype.fns.get_output_fn = AIProcessor_GetOutput;
    addtype.fns.get_output_name_fn = AIProcessor_GetOutputName;
    addtype.fns.get_num_outputs_fn = AIProcessor_GetNumOutputs;
    addtype.fns.activate_fn = AIProcessor_Activate;
    return &addtype;
}

// from lb1 legogame/gameai_unk.cpp
i32 FUN_00445de0() {
    i32 sum = 0;
    Unk449f70Obj *o = (Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1f8 & 0x400) && o->f3c8 != 0xff && (o->mid->inner->f0f0 & 0x40) == 0) {
            sum += o->mid->inner->f17a;
        }
    }
    return sum;
}

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
struct BoltTypeKw_s;
struct bolt_s;

struct BoltTypeKw_s {
    char name[16];     // 0x00
    f32 speed;         // 0x10
    f32 duration;      // 0x14
    f32 gravity;       // 0x18
    f32 radius;        // 0x1c
    f32 scale;         // 0x20
    f32 scaletime;     // 0x24
    i16 debris_shoot;  // 0x28
    i16 debris_hit[3]; // 0x2a
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];       // 0x32
    u16 debris_moving_count[2]; // 0x36
    i16 part_hit;               // 0x3a
    u8 damage;                  // 0x3c
    i8 reflect_type;            // 0x3d
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;                 // 0x40
    void (*fn[5])(struct bolt_s *); // 0x44
    u8 pad58[0x60 - 0x58];
    u64 flags;                 // 0x60
    i16 sfx_shoot;             // 0x68
    i16 sfx_hit;               // 0x6a
    f32 target_dist_near;      // 0x6c
    f32 target_dist_mid;       // 0x70
    u16 target_deg_near;       // 0x74
    u16 target_deg_far;        // 0x76
    nuhspecial_s obj;          // 0x78
    nuhspecial_s glow_obj;     // 0x84
    nuhspecial_s ref_obj;      // 0x90
    nuhspecial_s ref_glow_obj; // 0x9c
    nuhspecial_s shadow_obj;   // 0xa8
};

extern "C" i32 ai_fighting;
extern GameObject_s *player;
extern GameObject_s *player2;
void FUN_0067e880(AISYS_s *system, APIOBJECT_s *player_1, APIOBJECT_s *player_2);
extern f32 draw_attention_distance;
extern i32 MiniCutCam;
extern "C" u32 GAMEPAD_START;
extern i32 active_neutral_count;
extern i32 party_under_cover;
extern i16 g_unk009089ec;
extern i32 party_cant_be_under_cover;
extern i32 FreePlay;
extern "C" f32 party_follow_offsets[8];
struct AITRIGGERSETSYS_s;
void FUN_004094b0(AITRIGGERSETSYS_s *sys);
extern CHARCONTEXTINFO *CInfo;
extern i32 g_unk00960494;
extern i32 g_unk00933cf0;
void FUN_00693560(AISYS_s *system, APIOBJECT_s *object, AIPACKET_s *packet, i32 ground, f32 elapsed);
struct Unk00445e60Object;
struct GameAIConnection;

struct Unk00445e60Packet {
    u8 pad0[0xd4];
    Unk00445e60Object *nearest_opponent;         // 0xd4
    f32 nearest_opponent_metric;                 // 0xd8
    Unk00445e60Object *pending_nearest_opponent; // 0xdc
    f32 pending_nearest_metric;                  // 0xe0
    Unk00445e60Object *opponent;                 // 0xe4
    f32 opponent_metric;                         // 0xe8
    Unk00445e60Object *pending_opponent;         // 0xec
    f32 pending_opponent_metric;                 // 0xf0
    u8 padf4[0x108 - 0xf4];
    f32 movement_destination_y; // 0x108
    u8 pad10c[0x120 - 0x10c];
    f32 mover_height; // 0x120
    u8 pad124[0x139 - 0x124];
    u8 path_update_flag; // 0x139
    u8 pad13a[0x13c - 0x13a];
    u8 current_route; // 0x13c
    u8 next_route;    // 0x13d
    u8 pad13e[0x15c - 0x13e];
    GameAIConnection *connection; // 0x15c
    u8 direction;                 // 0x160
    u8 pad161[0x166 - 0x161];
    u8 path_flags; // 0x166
    u8 pad167[0x1b8 - 0x167];
    nuvec_s fallback_destination; // 0x1b8
    u8 pad1c4[0x1c8 - 0x1c4];
    f32 movement_parameter; // 0x1c8
    u8 pad1cc[0x1f0 - 0x1cc];
    u32 flags;            // 0x1f0
    u32 navigation_flags; // 0x1f4
    u8 pad1f8[0x1fc - 0x1f8];
    u32 capabilities; // 0x1fc
    u32 frame_state;  // 0x200
};

extern u32 LEGO_AIPATHCNX_UNK8;
extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;
void AISysProcessCharacter(AISYS_s *system, APIOBJECT_s *object, AIPACKET_s *packet, i32 ground, f32 elapsed, i32 use_three_dimensions,
                           i32 process_ai);
void SetBallooningHeight(GameObject_s *p, f32 v);
extern u32 LEGO_AIPATHCNX_R2D2GLIDE;
i32 Unk_00631a40(GameObject_s *obj);
extern "C" u32 GAMEPAD_SPECIAL;
extern u32 g_unk00aab1e4;
extern u32 g_unk00aab1dc;
extern i32 g_unk00933c0c;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;
extern u32 g_unk00aab1e0;
extern f32 jump_stuck_time;
extern "C" u32 GAMEPAD_ACTION;
void FUN_005b29e0(GameObject_s *object, i32 direction, i32 sound);
extern u32 LEGO_AIPATHCNX_JUMP;
extern "C" u32 GAMEPAD_JUMP;
extern i32 g_unk00909754;
extern i32 VehicleArea;
extern i32 Arcade;
extern i32 g_unk00909758;
i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern u32 LEGO_AIPATHCNX_DONTTOGGLE;
struct SUIT_s;
i32 Unk_FindItemIndex(SUIT_s *item);
void AISysFindRoute(AIPACKET_s *packet);
extern u32 g_unk0093313c;
extern i32 g_unk00935184;
i32 FUN_00413190(GameObject_s *obj, i32 fallback);
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, struct BTWorld_s *world);
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 priority, f32 weight, f32 a, f32 b);
extern i32 debug_ignore_players;
i32 Unk_00496bd0();
extern i32 WALKSTEALTH;
extern i32 active_goody_count;
extern i32 active_baddy_count;
extern i32 GameAiLosDivisor;
extern f32 timetogetlos;
struct APIOBJECTSYS_s;
void APIObjectLOSChecks(struct APIOBJECTSYS_s *system, i32 checks, i32 source_count, APIOBJECT_s **sources, i32 target_count,
                        APIOBJECT_s **targets, f32 ray_step);
extern i32 test_new_interaction;
struct AIPATHSYS_s;
struct AIANTINODE;
void FUN_006800a0(AISYS_s *system, i32 object_count, APIOBJECT_s **objects, i32 *immovable, f32 delta_time);
struct AiSelectSys;
void FUN_0043fd20(AiSelectSys *system, i32 count, GameObject_s **objects, i32 goody_count, GameObject_s **goodies, i32 baddy_count,
                  GameObject_s **baddies, u64 awareness, f32 unused);
struct GIZTURRETSYS_s;
struct TurretApiObject;
extern "C" void GizTurrets_OpponentSelection(struct GIZTURRETSYS_s *system, i32 goody_count, struct TurretApiObject **goodies,
                                             i32 baddy_count, struct TurretApiObject **baddies);

// from lb1 batman/gameai_unk.cpp
void FUN_00445e60(void) {
    i32 index;
    u16 angle;
    GameObject_s *object;
    f32 frame_time;
    f32 follow_offset;
    i32 all_under_cover;
    GameObject_s *neutral_objects[64];
    GameObject_s *interactive_objects[64];
    GameObject_s *goodies[64];
    GameObject_s *baddies[64];
    i32 neutral_count;
    i32 interactive_count;
    i32 goody_count;
    i32 baddy_count;
    GameObject_s **neutral_cursor;
    GameObject_s **goody_cursor;
    u64 awareness;
    nuvec_s direction;
    nuvec_s forward;
    u32 combat_flags;
    u32 saved_ai_flags;
    GameObject_s **interactive_cursor;
    GameObject_s **baddy_cursor;
    i32 ground_checks;
    u32 update_now;
    i32 defend;
    i32 bolt_id;
    BoltTypeKw_s *bolt;
    f32 scale;
    f32 dot;
    f32 threshold;
    AIPATHCNX_s *connection;
    nuvec_s position;
    i32 los_count;
    GameObject_s *first_player;
    GameObject_s *second_player;
    f32 hold_time;
    u32 traversal;

    interactive_count = 0;
    goody_count = 0;
    baddy_count = 0;
    neutral_count = 0;
    awareness = 0;
    ai_fighting = 0;
    first_player = NULL;
    second_player = NULL;
    if (player != NULL) {
        first_player = player;
    }
    if (player2 != NULL) {
        second_player = player2;
    }
    FUN_0067e880(WORLD->aiSys2bf8, (APIOBJECT_s *)first_player, (APIOBJECT_s *)second_player);

    object = Obj;
    for (index = 0; index < HIGHGAMEOBJECT; ++object, ++index) {
        if (!((object->flags1fc & 0x1000) != 0 && object->b257 == 0)) {
            continue;
        }
        object->flags1410 &= ~0x20000;
        object->flags1414 &= 0xfffc7fff;
        object->ai_frame_event = 0;
        if (object->use_action2 != 0) {
            --object->use_action2;
        } else if (object->use_action_parameter > 0.0f) {
            if (object->use_action_parameter != 1.0e9f) {
                object->use_action_parameter -= FRAMETIME;
            }
        } else {
            object->can_use_object = NULL;
            object->use_action = 0;
        }
        if (object->b15cc != 0) {
            --object->b15cc;
        }
        if ((object->flags480 & 0x4000) != 0) {
            object->ai_visibility_extension = draw_attention_distance;
        } else {
            object->ai_visibility_extension = 0.0f;
        }
        if (MiniCutCam != 0 && (object->flags1fc & 0x100) != 0) {
            ((GAMEPAD_s *)object->p112c)->buttons_held &= GAMEPAD_START;
            ((GAMEPAD_s *)object->p112c)->buttons_pressed &= GAMEPAD_START;
        }
        if (object->alert_target != NULL) {
            frame_time = object->alert_target_timer - FRAMETIME;
            object->alert_target_timer = frame_time;
            if (frame_time <= 0.0f) {
                object->alert_target_timer = 0.0f;
                object->alert_target = NULL;
            }
        }
    }
    interactive_cursor = interactive_objects;
    active_neutral_count = 0;
    goody_cursor = goodies;
    baddy_cursor = baddies;
    neutral_cursor = neutral_objects;
    party_under_cover = 0;
    all_under_cover = 1;
    for (index = 0; index < 8; ++index) {
        object = Player[index];
        if (object != NULL && (object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0 &&
            (object->b257 == 0 || object->f1544 > 0.0f) && (object->flags1410 & 0x4000000) == 0 && StartupGameFlag0 != 0 &&
            party_cant_be_under_cover == 0) {
            if ((object->hat != NULL && (((CHARACTERDATA *)object->hat)->model_flags & 0x204) != 0) || object->type15b0 == g_unk009089ec ||
                ((FreePlay != 0 || (WORLD->current_level->flags & 0x1000000) != 0) &&
                 (((CHARACTERDATA *)object->p54)->model_flags & 0x204) != 0 && object->p1158 == NULL)) {
                if (g_unk009bc380 == NULL || ((GameObject_s *)g_unk009bc380)->b24c == -1 ||
                    (((GameObject_s *)g_unk009bc380)->flags1410 & 0x4000000) != 0) {
                    party_under_cover = 1;
                }
            }
            if ((((CHARACTERDATA *)object->p54)->model_flags & 0x80000) == 0) {
                all_under_cover = 0;
            }
        }
        party_follow_offsets[index] = 0.5f;
    }
    if (StartupGameFlag0 != 0 && all_under_cover != 0 && party_cant_be_under_cover == 0) {
        party_under_cover = 1;
    }
    FUN_004094b0(WORLD->ai_trigger_set_sys);

    follow_offset = 0.0f * g_unk0090d514 + 0.0f;
    for (index = 0; index < 8; ++index) {
        if (index < 2 && player == Player[1]) {
            if (index != 0) {
                object = Player[0];
            } else {
                object = Player[1];
            }
        } else {
            object = Player[index];
        }
        if (object != NULL && (object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0 &&
            (object->b257 == 0 || object->f1544 > 0.0f) && object->b9db != 0x17 && object->b9db != 0x5a) {
            if (party_under_cover != 0 && (object->flags480 & 0x4000) != 0) {
                party_under_cover = 0;
            }
            if (!(object->camera_screen_position.x > -0.85f && object->camera_screen_position.x < 0.85f &&
                  object->camera_screen_position.y > -0.85f && object->camera_screen_position.y < 0.85f) &&
                object->tag_disabled == 0 && drop_back_in_timer > 0.0f) {
                object->flags480 &= ~0x1000;
                object->pending_nearest_metric = 1.0e9f;
                object->pending_opponent_metric = 1.0e9f;
                object->nearest_opponent = NULL;
                object->pending_nearest_opponent = NULL;
                object->p374 = NULL;
                object->pending_opponent = NULL;
            } else if ((object->flags1f8 & 1) != 0) {
                ++baddy_count;
                *baddy_cursor++ = object;
            } else if ((object->flags1f8 & 4) != 0) {
                ++neutral_count;
                *neutral_cursor++ = object;
            } else {
                ++goody_count;
                *goody_cursor++ = object;
            }
        }
        object = Player[index];
        if (object != NULL && (object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0 &&
            (object->b257 == 0 || object->f1544 > 0.0f) && (object->flags1410 & 0x4000000) == 0 && (object->flags1fc & 0x80) == 0) {
            party_follow_offsets[object->b24c] = follow_offset;
            follow_offset += g_unk0090d514;
        }
    }
    object = Obj;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        object->active_trigger_set = NULL;
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 || object->b257 != 0 || object->b9db == 0x3b ||
            object->b9db == 0x6a) {
            goto interaction;
        }

        ground_checks = object->b24d != 0 || (((CHARACTERDATA *)object->p54)->model_flags & 0x2000) != 0 ||
                        (CInfo[object->b9db].flags & 0x4000000000) != 0;
        if ((g_unk009b5598 != 0 || StartupGameFlag0 != 0) &&
            ((object->b9db == 0x17 && (object->flags1418 & 2) == 0) || (object->flags1418 & 0x1000) != 0 ||
             (g_unk00933cf0 != -1 && object->b9db == g_unk00933cf0))) {
            if ((object->flags1414 & 0x10) != 0) {
                FUN_00693560(WORLD->aiSys2bf8, (APIOBJECT_s *)object, (AIPACKET_s *)object->process290, ground_checks,
                             object->ai_elapsed_time);
            }
            continue;
        }

        if ((object->flags1f8 & 0x400) != 0) {
            if ((object->flags1f8 & 0x10000) != 0) {
                ++baddy_count;
                *baddy_cursor++ = object;
                ++goody_count;
                *goody_cursor++ = object;
            } else if ((object->flags1f8 & 1) != 0) {
                ++baddy_count;
                *baddy_cursor++ = object;
            } else if ((object->flags1f8 & 4) != 0) {
                ++neutral_count;
                *neutral_cursor++ = object;
            } else {
                ++goody_count;
                *goody_cursor++ = object;
            }
        }
        if ((object->flags1f8 & 0x40000) != 0) {
            if ((object->flags1fc & 0x1000) != 0 && object->b257 == 0 && object->context_target_position == NULL &&
                (((CHARACTERDATA *)object->p54)->game_character->flagsf0 & 0x8000) == 0) {
                ++interactive_count;
                *interactive_cursor++ = object;
                object->collision_priority = HIGHGAMEOBJECT - object->b259;
                object->resolved_collision_priority = 0;
                object->flags480 |= 0x2000;
            } else if (object->f1544 > 0.0f) {
                object->flags480 |= 0x2000;
            } else {
                object->flags480 &= ~0x2000;
                object->nearest_opponent = NULL;
                object->p374 = NULL;
            }
            if (object->opponent != NULL && (object->opponent->flags1fc & 1) == 0) {
                object->opponent = NULL;
            }
            if (object->p374 != NULL && ((((GameObject_s *)object->p374)->flags1fc & 1) == 0 ||
                                         (((Unk00445e60Packet *)((GameObject_s *)object->p374)->p4)->flags & 0x2000) == 0)) {
                object->ai_opponent_metric = 1.0e9f;
                object->p374 = NULL;
            }
            if ((object->flags1414 & 0x10) != 0) {
                FUN_00693560(WORLD->aiSys2bf8, (APIOBJECT_s *)object, (AIPACKET_s *)object->process290, ground_checks,
                             object->ai_elapsed_time);
            }
            continue;
        }
        if (((GAMEPAD_s *)object->p112c)->bound_pad == NULL) {
            ((GAMEPAD_s *)object->p112c)->left_held = 0;
            ((GAMEPAD_s *)object->p112c)->left_pressed = 0;
            ((GAMEPAD_s *)object->p112c)->left_previous = 0;
            ((GAMEPAD_s *)object->p112c)->right_held = 0;
            ((GAMEPAD_s *)object->p112c)->right_pressed = 0;
            ((GAMEPAD_s *)object->p112c)->right_previous = 0;
            ((GAMEPAD_s *)object->p112c)->buttons_held = 0;
            ((GAMEPAD_s *)object->p112c)->buttons_pressed = 0;
        }
        awareness |= object->mask270;
        update_now = (object->flags1414 >> 4) & 1;
        if (update_now != 0) {
            combat_flags = object->flags140c;
            combat_flags = (combat_flags & ~0x1080u) | ((combat_flags & 0x800u) << 1);
            object->flags140c = combat_flags;
            object->fire_target13b8 = NULL;
            if ((combat_flags & 0x20000u) != 0) {
                object->flags140c = combat_flags & ~0x20000u;
                object->previous_script_target_position = object->aim_target;
            }
            object->flags140c &= ~0xc0000u;
        }
        if (LEGO_AIPATHCNX_UNK8 != 0 && (object->flags1fc & 0x80) != 0 && object->b9db != g_unk00933c5c && object->b9db != g_unk00933c60 &&
            object->b9db != g_unk00933c64) {
            saved_ai_flags = object->capabilities;
            object->capabilities = saved_ai_flags & ~LEGO_AIPATHCNX_UNK8;
            AISysProcessCharacter(WORLD->aiSys2bf8, (APIOBJECT_s *)object, (AIPACKET_s *)object->process290, ground_checks,
                                  object->ai_elapsed_time, 0, update_now);
            object->capabilities = saved_ai_flags;
        } else {
            AISysProcessCharacter(WORLD->aiSys2bf8, (APIOBJECT_s *)object, (AIPACKET_s *)object->process290, ground_checks,
                                  object->ai_elapsed_time, 0, update_now);
        }
        if ((object->flags1fc & 0x80) != 0) {
            if ((object->flags1418 & 0x2000) != 0) {
                AIScriptProcess(WORLD->aiSys2bf8, object, (AISCRIPTPROCESS_s *)object->process290, (AISCRIPTPROCESS_s *)object->process290,
                                FRAMETIME);
            }
        } else {
            if (object->b9db == 0x5d) {
                SetBallooningHeight(object, object->movement_destination.y);
            }
            if (object->b24c != -1 && object->b131c != 0 && (object->capabilities & LEGO_AIPATHCNX_R2D2GLIDE) == 0) {
                object->b131c = 0;
            }
            if (object->b9db == 0x4b && Unk_00631a40(object) != 0) {
                ((GAMEPAD_s *)object->p112c)->buttons_held |= GAMEPAD_SPECIAL;
            }
            connection = object->path_connection;
            traversal = connection != NULL ? connection->traversal_flags[object->path_direction] & object->capabilities : 0;
            if ((traversal & g_unk00aab1e4) != 0) {
                GameAIWallShuffle(object);
            } else if ((traversal & g_unk00aab1dc) != 0 && object->b9db == g_unk00933c0c) {
                FUN_00441d80((Ai445Obj *)object);
            } else if ((traversal & LEGO_AIPATHCNX_VARIANT_FLAG1) != 0 && object->b9db == g_unk00960494) {
                FUN_004422f0((CLIMBOBJ_s *)object);
            } else if ((traversal & g_unk00aab1e0) == 0 && object->path_update_flag == 0 &&
                       (((AIPATHINFO_s *)&object->path)->flags & 1) != 0 && object->respawn_timer > jump_stuck_time) {
                if (object->supporting_platform_id != -1 && connection != NULL &&
                    (connection->original_traversal_flags[0] & g_aiMask) != 0) {
                    if ((((CHARACTERDATA *)object->p54)->model_flags & 0x88) != 0) {
                        ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_ACTION;
                        object->respawn_timer = 0.0f;
                        GameObjectSetCanUse(object, NULL, 5, 0, 1.0f);
                    } else if (FreePlay != 0) {
                        hold_time = object->f1234 - FRAMETIME;
                        object->f1234 = hold_time;
                        if (hold_time <= 0.0f) {
                            FUN_005b29e0(object, 1, 0);
                            if (object->type15b0 == -1) {
                                FUN_005b29e0(object, 1, 0);
                            }
                            if (object->b254 != 0) {
                                object->f1234 = 0.25f;
                            } else {
                                object->f1234 = 0.0f;
                            }
                        }
                    }
                } else if ((object->capabilities & (LEGO_AIPATHCNX_JUMP | LEGO_AIPATHCNX_R2D2GLIDE)) != 0 && object->b131c == 0) {
                    ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                    object->respawn_timer = 0.0f;
                } else {
                    object->flags480 |= 0x400000;
                }
            }
        }
        if (FreePlay != 0 && (object->flags1f8 & 0x400) == 0) {
            if ((object->flags1fc & 0x80) == 0 && object->b9db != 0xb) {
                if (g_unk00909754 == 1 && VehicleArea == 0 && (Arcade != 0 || g_unk00909758 != 0) && object->b254 == 0 &&
                    object->tag_disabled == 0 && drop_back_in_timer > 0.0f) {
                    position = player->last_safe_position;
                    if (position.x == player->position.x && position.y == player->position.y && position.z == player->position.z) {
                        position.z += 0.01f;
                    }
                    object->v8c = position;
                    object->position = object->v8c;
                    object->velocity = v000;
                    object->u246 = player->u246;
                    ResetPlayerMoves(object);
                    object->respawn_timer = 0.0f;
                    InitSurfaceInfo(object);
                    SetObjOnSurface(object, 1);
                    GameObjectOrigin(object);
                    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x5f, &object->v80);
                } else if ((object->flags480 & 0x100000) != 0) {
                    object->b3cc = 0xff;
                    object->route_character_id = -1;
                    object->u1428 = 0;
                } else if ((object->flags480 & 0x400000) != 0 &&
                           ((object->flags480 & 0x200000) != 0 ||
                            (object->path_connection != NULL && object->path_connection->route_mask != 0))) {
                    if ((object->flags1410 & 0x100) != 0) {
                        if (object->u1428 != object->u490) {
                            object->route_character_id = -1;
                            object->route_item_index = -1;
                            object->flags1410 &= ~0x100;
                            object->u1428 = 0;
                        }
                    } else if ((object->u490 & LEGO_AIPATHCNX_DONTTOGGLE) == 0) {
                        if (object->route_character_id == -1 || object->u1428 != object->u490) {
                            object->route_character_id = object->type15b0;
                            if (object->p1144 != NULL) {
                                object->route_item_index = Unk_FindItemIndex((SUIT_s *)object->p1144);
                            } else {
                                object->route_item_index = -1;
                            }
                            object->route_start_index = object->b3cd;
                            object->f1234 = 0.0f;
                            object->u1428 = object->u490;
                            object->route_search_index = object->b3cd;
                        }
                        hold_time = object->f1234 - FRAMETIME;
                        object->f1234 = hold_time;
                        if (hold_time <= 0.0f) {
                            FUN_005b29e0(object, 1, 0);
                            if (object->type15b0 == -1) {
                                FUN_005b29e0(object, 1, 0);
                            }
                            if (object->b254 != 0) {
                                object->f1234 = 0.25f;
                            } else {
                                object->f1234 = 0.0f;
                            }
                            if (object->route_character_id == object->type15b0 &&
                                object->route_item_index == Unk_FindItemIndex((SUIT_s *)object->p1144)) {
                                FUN_005b29e0(object, -1, 0);
                                if (object->type15b0 == -1) {
                                    FUN_005b29e0(object, -1, 0);
                                }
                                object->route_character_id = object->type15b0;
                                object->route_item_index = Unk_FindItemIndex((SUIT_s *)object->p1144);
                                object->b3cd = object->route_search_index;
                                AISysFindRoute((AIPACKET_s *)object->process290);
                                object->route_search_index = object->b3cd;
                                if (object->route_start_index == object->route_search_index) {
                                    object->flags1410 |= 0x100;
                                }
                            }
                        }
                    }
                } else {
                    object->route_character_id = -1;
                    object->route_item_index = -1;
                    object->flags1410 &= ~0x100;
                    object->u1428 = 0;
                    object->route_search_index = 0;
                }
            }
        } else if ((object->flags480 & 0x400000) != 0) {
            AISysFindRoute((AIPACKET_s *)object->process290);
        }
        if ((object->flags1fc & 0x80) != 0 && (object->flags1fc & 0x100) == 0) {
            if ((((CHARACTERDATA *)object->p54)->model_flags & 0x10000000) != 0) {
                object->flags1fc |= 0x200;
            } else {
                object->flags1fc &= ~0x200;
            }
            object->flags1410 &= ~0x10;
        } else {
            defend = 0;
            if (FreePlay != 0 && (object->flags1f8 & 0x400) == 0 && object->type15b0 == -1) {
                ((GAMEPAD_s *)object->p112c)->buttons_pressed |= g_unk0093313c;
            }
            object->flags1fc &= ~0x200;
            if (g_unk00935184 == 0) {
                if ((object->flags140c & 0x200) != 0 && object->p374 != NULL) {
                    if ((((CHARACTERDATA *)object->p54)->model_flags & 0x4000000) != 0) {
                        bolt_id = FUN_00413190(object, 0x15);
                    } else if (StartupGameFlag1 != 0) {
                        bolt_id = FUN_00413190(object, 5);
                    } else {
                        bolt_id = FUN_00413190(object, 0x2d);
                    }
                    bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
                    defend = 1;
                    if (object->ai_opponent_metric < bolt->speed * bolt->duration) {
                        NuVecSub(&direction, &((GameObject_s *)object->p374)->v80, &object->v80);
                        scale = object->ai_opponent_metric != 0.0f ? 1.0f / object->ai_opponent_metric : 0.0f;
                        NuVecScale(&direction, &direction, scale);
                        if ((((CHARACTERDATA *)object->p54)->game_character->flagsfc & 0x1000) != 0) {
                            NuVecRotateY(&forward, &v001, (u16)object->facing_angle + 0x8000);
                        } else {
                            NuVecRotateY(&forward, &v001, (u16)object->facing_angle);
                        }
                        dot = NuVecDot(&direction, &forward);
                        angle = object->ai_opponent_metric < 0.5f ? 0x3555 : object->ai_opponent_metric < 1.0f ? 0x2000 : 0xaaa;
                        if (dot > NuCosApprox(angle)) {
                            ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_ACTION;
                            object->fire_target13b8 = ((GameObject_s *)object->p374)->objptr;
                        }
                    }
                }
                if ((object->flags140c & 0x80000000) != 0) {
                    defend = 1;
                    if ((object->flags130c & 0x40000) != 0) {
                        ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_ACTION;
                        object->flags140c &= ~0x80000000;
                    }
                }
                if ((object->flags140c & 0x20) != 0 && (defend != 0 || (object->flags140c & 0xc0) != 0)) {
                    if ((object->flags130c & 0x40000) == 0 && object->b9db != 7 && object->weapon_scale_state == 0) {
                        ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_ACTION;
                    }
                } else if ((((GAMEPAD_s *)object->p112c)->buttons_pressed & GAMEPAD_ACTION) == 0 && (object->flags130c & 0x40000) != 0 &&
                           object->b9db != 6 && object->weapon_scale_state == 0) {
                    ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
                }
            }
        }
        if ((((CHARACTERDATA *)object->p54)->game_character->flagsf8 & 0x40000000) != 0 && (object->flags1fc & 0x80) == 0) {
            threshold = ((CHARACTERDATA *)object->p54)->game_character->walk_speed - 0.01f;
            if (object->b131c == 1) {
                if (((GAMEPAD_s *)object->p112c)->input_magnitude <= threshold) {
                    object->f1274 += FRAMETIME;
                    if (object->f1274 > 0.1f) {
                        ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                        object->f1274 = 0.0f;
                    }
                } else {
                    object->f1274 = 0.0f;
                }
            } else if (((GAMEPAD_s *)object->p112c)->input_magnitude > threshold) {
                object->f1274 += FRAMETIME;
                if (object->f1274 > 1.0f) {
                    ((GAMEPAD_s *)object->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                    object->f1274 = 0.0f;
                }
            } else {
                object->f1274 = 0.0f;
            }
        }
        if (object->p374 != NULL) {
            SetObjAsHeadTarget(object, ((GameObject_s *)object->p374)->objptr, 3, 1.0f, 0.0f, 0.0f);
        }
    interaction:
        if ((object->flags1fc & 0x1000) != 0 && object->b257 == 0 && object->context_target_position == NULL &&
            (((CHARACTERDATA *)object->p54)->game_character->flagsf0 & 0x8000) == 0) {
            ++interactive_count;
            *interactive_cursor++ = object;
            object->collision_priority = HIGHGAMEOBJECT - object->b259;
            object->resolved_collision_priority = 0;
            if ((object->flags1fc & 2) != 0 || (object->flags1414 & 1) != 0) {
                object->collision_priority = 0x8000;
            } else if ((object->flags1fc & 0x80) == 0) {
                if ((object->flags480 & 0x80000000) != 0) {
                    object->collision_priority |= 0x4000;
                }
                if ((object->flags480 & 0x40000000) != 0) {
                    object->collision_priority |= 0x2000;
                }
                if ((object->navigation_flags & 1) != 0) {
                    object->collision_priority |= 0x1000;
                }
                if ((((GAMEPAD_s *)object->p112c)->b5a & 2) != 0) {
                    object->collision_priority |= 0x800;
                }
                if ((((AIPATHINFO_s *)&object->path)->flags & 1) == 0 || object->path_connection == NULL) {
                    object->collision_priority |= 0x400;
                }
                if (object->movement_parameter == 0.0f) {
                    direction.x = object->fallback_destination.x - object->position.x;
                    direction.z = object->fallback_destination.z - object->position.z;
                    if (direction.x * direction.x + direction.z * direction.z <
                        (object->mover_height + 1.0) * (object->mover_height + 1.0)) {
                        object->collision_priority |= 0x200;
                    }
                }
            }
            object->flags480 |= 0x2000;
            if (object->opponent != NULL && (object->opponent->flags1fc & 1) == 0) {
                object->opponent = NULL;
            }
            if (object->p374 != NULL && ((((GameObject_s *)object->p374)->flags1fc & 1) == 0 ||
                                         (((Unk00445e60Packet *)((GameObject_s *)object->p374)->p4)->flags & 0x2000) == 0)) {
                object->p374 = NULL;
                object->ai_opponent_metric = 1.0e9f;
            }
            if ((object->flags1410 & 0x20000000) != 0 || debug_ignore_players != 0 || Unk_00496bd0() != 0) {
                object->mask13d0 |= (u64)1 << player->b259;
                if (player2 != NULL) {
                    object->mask13d0 |= (u64)1 << player2->b259;
                }
            }
            if ((object->flags1fc & 0x80) != 0) {
                if (WALKSTEALTH != 0) {
                    if (object->b24d != 0 &&
                        ((GAMEPAD_s *)object->p112c)->input_magnitude > ((CHARACTERDATA *)object->p54)->game_character->walk_speed) {
                        object->flags140c |= 0x2000;
                    }
                } else if (object->b24d != 0 &&
                           ((GAMEPAD_s *)object->p112c)->input_magnitude > ((CHARACTERDATA *)object->p54)->game_character->tiptoe_speed) {
                    object->flags140c |= 0x2000;
                }
            }
        } else if (object->f1544 > 0.0f) {
            object->flags480 |= 0x2000;
        } else {
            object->flags480 &= ~0x2000;
            object->nearest_opponent = NULL;
            object->p374 = NULL;
        }
    }
    active_goody_count = goody_count;
    active_baddy_count = baddy_count;
    active_neutral_count = neutral_count;
    los_count = baddy_count;
    for (index = 0; index < neutral_count; ++index) {
        baddies[los_count++] = neutral_objects[index];
    }
    if (GameAiLosDivisor != 0) {
        timetogetlos = (f32)(los_count * los_count) * FRAMETIME / GameAiLosDivisor;
    } else {
        timetogetlos = 1.0e9f;
    }
    APIObjectLOSChecks((APIOBJECTSYS_s *)WORLD->api_object_sys, GameAiLosDivisor, goody_count, (APIOBJECT_s **)goodies, los_count,
                       (APIOBJECT_s **)baddies, (f32)WORLD->current_level->raycaststep);
    if (test_new_interaction != 0) {
        GameCreatureInteraction2D(WORLD->aiSys2bf8, interactive_count, (Ai2DObj **)interactive_objects, NULL, FRAMETIME);
    } else {
        FUN_006800a0(WORLD->aiSys2bf8, interactive_count, (APIOBJECT_s **)interactive_objects, NULL, FRAMETIME);
    }
    if (party_under_cover != 0) {
        for (index = 0; index < 8; ++index) {
            if (Player[index] != NULL) {
                Player[index]->flags480 &= ~0x4000u;
            }
        }
    }
    FUN_0043fd20((AiSelectSys *)WORLD->aiSys2bf8, interactive_count, (GameObject_s **)interactive_objects, goody_count,
                 (GameObject_s **)goodies, baddy_count, (GameObject_s **)baddies, awareness, FRAMETIME);
    GizTurrets_OpponentSelection(WORLD->giz_turret_sys, goody_count, (struct TurretApiObject **)goodies, baddy_count,
                                 (struct TurretApiObject **)baddies);
    oneAtOnce_MaintainArray();
}

extern "C" i32 AISysSetLevelPath(AISYS_s *sys, const char *name);
struct AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);
void LevelScriptReStoreProgress(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *process);
void AiApplyMask(AISYS_s *sys);
void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, struct Unk5e2130Buf *b);
void InitAICreatures(AISYS_s *sys);
extern "C" void ResetAICreatures(AISYS_s *sys);
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, struct GIZFLOW_s *giz_flow, WORLDINFO_s *world);

// from lb1 legogame/gameai_unk.cpp
void GameAISysReset(AISYS_s *system) {
    if (system == NULL) {
        return;
    }

    AISysSetLevelPath(system, NULL);

    WORLD->processor_count = 0;
    for (i32 script_index = 0; script_index < 32; ++script_index) {
        char script_name[32];
        if (script_index != 0) {
            sprintf(script_name, "Level%d", script_index);
        } else {
            sprintf(script_name, "Level");
        }

        if (AIScriptFind(WORLD->aiSys2bf8, script_name, 0, 1, 0) == NULL) {
            continue;
        }

        AIScriptProcessorInit(system, NULL,
                              (AISCRIPTPROCESS_s *)(&((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count].processor), NULL,
                              script_name, NULL, 0, NULL, NULL);
        NuStrCpy(((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count].name, script_name);
        LevelScriptReStoreProgress(WORLD, &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]);
        ++WORLD->processor_count;
    }

    AiApplyMask(system);
    AIPathCnxControlSysReset((ai_control_system_s *)WORLD->ai_path_cnx_control_sys);
    AIPathCnxHelperSysReset(WORLD, (struct Unk5e2130Buf *)WORLD->ai_path_cnx_helper_sys);
    InitAICreatures(system);
    ResetAICreatures(system);
    if (WORLD->processor_count != 0) {
        GizmoSysAddGizmos(WORLD->gizmoSys2b0c, (struct GIZFLOW_s *)WORLD->p2b10, WORLD);
    }
    g_unk0090d678 = g_unk0090d674 = -1;
}

extern f32 g_unk0090d508;
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);
void ClearSpecialMove(GameObject_s *o);
i32 FUN_00630d10(GameObject_s *obj, nuvec_s *pos);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

// from lb1 batman/gameai_unk.cpp
i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *)) {
    i32 i;
    if (object->b9db == 0x58) {
        return 0;
    }
    for (i = 0; i < node->connection_count; i++) {
        AIPATHCNX_s *connection = node->connections[i];
        if ((connection->traversal_flags[0] & 0x4000) != 0 || (connection->traversal_flags[1] & 0x4000) != 0) {
            return 0;
        }
    }
    if ((object->flags1f8 & 0x400) != 0) {
        return 0;
    }
    if ((((struct AIPATHINFO_s *)&object->path)->flags & 1) == 0) {
        return 0;
    }
    if (!(object->off_screen_timer >= g_unk0090d508)) {
        if (object->b254 != 0 || object->tag_disabled || !(drop_back_in_timer > 0.0f)) {
            return 0;
        }
    }
    nuvec_s position = node->position;
    f32 *height = &object->height;
    position.y += *height;
    if (NuCameraClipTestSphere(&position, *height, &numtx_identity) != 0) {
        if (callback != NULL && callback(object) != 0) {
            ClearSpecialMove(object);
            return 1;
        }
        if (tightrope != 0) {
            if (FUN_00630d10(object, &node->position) != 0) {
                object->f15d4 = 0.0f;
                object->b15ca = 0;
                object->b15cb = 0;
                object->path_update_flag = 0;
                return 1;
            }
        } else {
            object->ai_owner->position = node->position;
            object->v98 = object->ai_owner->position;
            object->v80 = object->ai_owner->position;
            plr_lastpos = object->v80;
            object->v8c = object->v80;
            object->velocity = v000;
            InitSurfaceInfo(object);
            SetObjOnSurface(object, 0);
            object->f15d4 = 0.0f;
            object->b15ca = 0;
            object->b15cb = 0;
            object->path_update_flag = 0;
            if (object->p1158 == NULL) {
                Player_ClearContext(object, 0);
                Player_ResetContexts(object);
            }
            return 1;
        }
    }
    return 0;
}

struct TeleportNodeView {
    u8 pad0[4];
    nuvec_s position; // 0x04
    u8 pad10[0x28 - 0x10];
    u8 count28; // 0x28
    u8 pad29[0x34 - 0x29];
    u32 **flags_list; // 0x34, entries whose words 0 and 1 may carry bit 0x4000
};

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))
extern i32 g_unk009ca7dc;
extern f32 g_unk0093af9c;
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

extern "C++" i32 FUN_0064b500(GameObject_s *obj, nuvec_s *pos);
extern "C++" void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

// Local views for GameAIProcess (offsets from the disassembly).
struct GameAIPad {
    void *bound_pad;     // 0x0
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    i32 left_held;       // 0xc
    i32 left_pressed;    // 0x10
    i32 left_previous;   // 0x14
    i32 right_held;      // 0x18
    i32 right_pressed;   // 0x1c
    i32 right_previous;  // 0x20
    u8 pad24[4];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x5a - 0x2c];
    u8 runtime_flags; // 0x5a
};

struct GameAICharacter {
    u8 pad0[0x50 - 0x0];
    f32 tiptoe_speed; // 0x50
    f32 walk_speed;   // 0x54
    u8 pad58[0xf0 - 0x58];
    u32 flags_13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags_148; // 0xf8
    u32 flags_14c; // 0xfc
};

struct GameAICharacterData {
    u8 pad0[4];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 8];
    GameAICharacter *game_character; // 0x24
};

struct GameAIConnection {
    u32 traversal_flags[2];          // 0x0, per direction
    u32 original_traversal_flags[2]; // 0x8
    u8 pad10[4];
    u16 route_mask; // 0x14
};
struct GameAIObj;

struct GameAIPacket {
    u8 pad0[0xd4];
    GameAIObj *nearest_opponent;         // 0xd4
    f32 nearest_opponent_metric;         // 0xd8
    GameAIObj *pending_nearest_opponent; // 0xdc
    f32 pending_nearest_metric;          // 0xe0
    GameAIObj *opponent;                 // 0xe4
    f32 opponent_metric;                 // 0xe8
    GameAIObj *pending_opponent;         // 0xec
    f32 pending_opponent_metric;         // 0xf0
    u8 padf4[0x108 - 0xf4];
    f32 movement_destination_y; // 0x108
    u8 pad10c[0x120 - 0x10c];
    f32 mover_height; // 0x120
    u8 pad124[0x139 - 0x124];
    u8 path_update_flag; // 0x139
    u8 pad13a[0x13c - 0x13a];
    u8 current_route; // 0x13c
    u8 next_route;    // 0x13d
    u8 pad13e[0x15c - 0x13e];
    GameAIConnection *connection; // 0x15c
    u8 direction;                 // 0x160
    u8 pad161[0x166 - 0x161];
    u8 path_flags; // 0x166
    u8 pad167[0x1b8 - 0x167];
    nuvec_s fallback_destination; // 0x1b8
    u8 pad1c4[0x1c8 - 0x1c4];
    f32 movement_parameter; // 0x1c8
    u8 pad1cc[0x1f0 - 0x1cc];
    u32 flags;            // 0x1f0
    u32 navigation_flags; // 0x1f4
    u8 pad1f8[0x1fc - 0x1f8];
    u32 capabilities; // 0x1fc
    u32 frame_state;  // 0x200
};

struct GameAIObj {
    GameAIObj *owner; // 0x00, the object itself
    GameAIPacket *ai; // 0x04
    u8 pad8[0x54 - 0x8];
    GameAICharacterData *character_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    u8 pad98[0x1b4 - 0x98];
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0x1d8 - 0x1c0];
    f32 respawn_timer; // 0x1d8
    u8 pad1dc[0x1f8 - 0x1dc];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x240 - 0x200];
    f32 ai_visibility_extension; // 0x240
    u8 pad244[0x246 - 0x244];
    u16 movement_angle; // 0x246
    u8 pad248[0x24a - 0x248];
    i16 supporting_platform_id; // 0x24a
    i8 player_index;            // 0x24c
    u8 ground_flags;            // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x259 - 0x258];
    u8 object_id; // 0x259
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;          // 0x25e
    u16 resolved_collision_priority; // 0x260
    u8 pad262[0x270 - 0x262];
    u64 awareness; // 0x270
    u8 pad278[0x290 - 0x278];
    GameAIPacket ai_packet; // 0x290
    u8 pad494[0x9c5 - 0x494];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x9c7 - 0x9c6];
    i8 context_variant; // 0x9c7
    u8 pad9c8[0x9d5 - 0x9c8];
    u8 tag_flags; // 0x9d5
    u8 pad9d6[0x10d8 - 0x9d6];
    nuvec_s camera_screen_position; // 0x10d8
    u8 pad10e4[0x1114 - 0x10e4];
    GameAIPad *pad; // 0x1114
    u8 pad1118[0x112c - 0x1118];
    char *item; // 0x112c
    u8 pad1130[0x1140 - 0x1130];
    void *takeover_source; // 0x1140
    u8 pad1144[0x11f4 - 0x1144];
    f32 input_toggle_hold_time; // 0x11f4
    u8 pad11f8[0x1238 - 0x11f8];
    f32 ai_hop_timer; // 0x1238
    u8 plb1x_ad1_278[0x127c - 0x1278];
    f32 timer_127c; // 0x1240
    u8 pad1244[0x1288 - 0x1244];
    u32 flags_130c; // 0x1288
    u8 pad128c[0x1298 - 0x128c];
    u8 jump_variant_state; // 0x1298
    u8 weapon_draw_state;  // 0x1299
    u8 pad129a[0x12cc - 0x129a];
    nuvec_s script_target_position;          // 0x12cc
    nuvec_s previous_script_target_position; // 0x12d8
    u8 pad12e4[0x1320 - 0x12e4];
    GameAIObj *script_fire_target; // 0x1320
    u8 pad1324[0x132c - 0x1324];
    void *context_target_position; // 0x132c
    u8 pad1330[0x1338 - 0x1330];
    u64 excluded_opponents; // 0x1338
    void *alert_target;     // 0x1340
    f32 alert_timer;        // 0x1344
    u8 pad1348[0x1370 - 0x1348];
    u32 flags_140c;       // 0x1370
    u32 flags_1410;       // 0x1374
    u32 flags_1414;       // 0x1378
    u32 flags_1418;       // 0x137c
    void *can_use_object; // 0x1380
    u8 use_action;        // 0x1384
    u8 use_action_frames; // 0x1385
    u8 pad1386[0x1388 - 0x1386];
    f32 use_action_parameter; // 0x1388
    u32 route_frame_state;    // 0x138c
    u8 pad1390[0x14a8 - 0x1390];
    f32 invulnerable_timer; // 0x14a8
    u8 pad14ac[0x14d8 - 0x14ac];
    Ai445230Data *disguise; // 0x14d8
    u8 pad14dc[0x14f6 - 0x14dc];
    u8 route_start_index; // 0x14f6
    u8 pad14f7[0x150c - 0x14f7];
    i16 id;                 // 0x150c
    i16 route_character_id; // 0x150e
    i16 route_item_index;   // 0x1510
    u8 pad1512[0x151a - 0x1512];
    u8 ai_frame_event; // 0x151a
    u8 pad151b[0x1528 - 0x151b];
    u8 helper_retry_delay; // 0x1528
    u8 pad1529[0x152d - 0x1529];
    u8 route_search_index; // 0x152d
    u8 pad152e[0x1548 - 0x152e];
    GameAIObj *opponent; // 0x1548
    u8 pad154c[0x155c - 0x154c];
    f32 ai_elapsed_time; // 0x155c
    u8 pad1560[0x1580 - 0x1560];
    void *active_trigger_set; // 0x1580
    u8 pad1584[0x15b0 - 0x1584];
};

struct GameAILevel {
    u8 pad0[0x64];
    u32 flags_64; // 0x64
    u8 pad68[0xde - 0x68];
    u8 raycast_step; // 0xde
};

struct GameAIWorld {
    u8 pad0[0x12c - 0x0];
    GameAILevel *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    struct APIDEBRISSYS_s *game_debris_sys; // 0x138
    u8 pad13c[0x29a0 - 0x13c];
    struct APIOBJECTSYS_s *object_sys; // 0x29a0
    u8 pad29a4[0x2bc4 - 0x29a4];
    struct AISYS *ai_sys; // 0x2bc4
    u8 pad2bc8[0x4754 - 0x2bc8];
    char *ai_trigger_set; // 0x4754
    u8 pad4758[0x4798 - 0x4758];
    struct GIZTURRETSYS_s *giz_turret_sys; // 0x4798
};

#define GAME_AI_WORLD ((GameAIWorld *)WORLD)
#define GAME_AI_PLAYER(index) ((GameAIObj *)Player[index])

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))
