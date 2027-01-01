// legogame/gizmopickup.cpp: ported from saga-pc.
#include <new>
#include <stdio.h>
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include <string.h>
#include <float.h>
#include "legoapi/gizmos/object/gizobstacle.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gizmoblowup_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern GIZMO_PICKUP_TYPE GizmoPickupType[10];
u8 CoinTab[4] = {0, 1, 2, 3};

void PartStop_Coin(PART *part) {
    GIZMOPICKUPRUNTIMESYS_s *system;
    GIZMOPICKUP *pickup;
    if (netclient != 0) {
        part->active &= ~PART_IN_USE;
        return;
    }
    system = WORLD->pickup_runtime_sys;
    pickup = &system->temporary_pickups[system->temporary_cursor];
    ++system->temporary_cursor;
    if (WORLD->pickup_runtime_sys->temporary_cursor >= 64) {
        WORLD->pickup_runtime_sys->temporary_cursor = 0;
    }
    if ((pickup->flags & GIZMOPICKUP_STATE_ACTIVE) != 0) {
        GizmoPickup_CollectCoin(WORLD, &pickup->position, pickup->type_index, pickup->model_variant, NULL, 1);
    }
    SetCoinType(part->part_id, pickup);
    pickup->flags =
        (pickup->flags & 0xf7) | GIZMOPICKUP_STATE_ACTIVE | GIZMOPICKUP_STATE_ENABLED | GIZMOPICKUP_STATE_VISIBLE | GIZMOPICKUP_STATE_DRAWN;
    pickup->position = part->position;
    pickup->rotation = 0;
    pickup->room = WORLD->current_gscn != NULL ? NuPortalWhichRoom(WORLD->current_gscn, &pickup->position) : -1;
    pickup->floor = 2000000.0f;
    pickup->timer = 5.0f;
    pickup->shadow_x = 0;
    pickup->shadow_z = 0;
    pickup->flags = (pickup->flags | GIZMOPICKUP_STATE_DRAW_VISIBLE) & ~GIZMOPICKUP_STATE_ALTERNATE_TYPE;
    part->active &= ~PART_IN_USE;
}

struct Unk48d2c0Add {
    u32 pad0;
    void *matrix;
    void *velocity;
    u32 padc[(0x14 - 0xc) / 4];
    f32 f14;
    f32 f18;
    f32 gravity;
    u32 pad20;
    void *special;
    i32 f28;
    u32 flags;
    u32 f30;
    u32 f34;
    u32 pad38;
    void *f3c;
    void *f40;
    u32 pad44[(0x4c - 0x44) / 4];
    u32 f4c;
    void *f50;
    u32 f54;
    void *f58;
    u32 pad5c[(0x98 - 0x5c) / 4];
    f32 f98;
    f32 time_step;
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fade_time;
    u32 padb8[(0xd0 - 0xb8) / 4];
    f32 fd0;
    u32 padd4;
};

struct Unk0093e348 {
    char *name;
    char *model_name;
    char *appear_sfx;
    u8 code;
    u8 random_model_count;
    u8 flags;
    u8 disabled;
    i16 first_model_id;
    u16 score;
    f32 radius;
    f32 f18;
    f32 f1c;
    f32 f20;
    void *f24;
    void *collect;
    i16 f2c;
    i16 f2e;
    i16 f30;
    i16 pad32;
    f32 height;
    u32 f38;
};

extern Unk0093e348 g_unk0093e348[10];
void FUN_0048cf20(char *part);
void FUN_0048cf50(char *part);
void FUN_0048e510(char *obj);
extern f32 FRAMETIME;

struct CoinPartView {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x142 - 0x3c];
    i16 part_id; // 0x142
    char pad144[4];
    u32 active; // 0x148
};

void FUN_0048e620(CoinPartView *part);

struct GameObject_s {
    u8 pad0[0x5c - 0x0];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0xa8 - 0x74];
    f32 scale; // 0xa8
    u8 padac[0x15b0 - 0xac];
};

// The blow-up an item was picked up from (FUN_005edb90, FUN_005edc20).
struct BLOWUPREF_s { // size 0x8
    u32 flags;       // 0x0, level 10 bits, index 10 bits, 0x100000 = set
    u32 plug_flags;  // 0x4
};

// Where an item sits on the character: in the hand or put away.
struct PLAYERITEMPLACE_s {
    i16 id;
    u16 mask;
    f32 off0, off1, off2;
    i32 rot0, rot1, rot2;
    f32 scale;
    u8 flags;
    u8 pad21, pad22, pad23;
};

// One "item_type" of the items file (PlayerItemTypeSys_Load).
struct PLAYERITEMTYPE_s {
    char name[0x20];              // 0x00
    char bolt_type[0x10];         // 0x20
    u64 flags;                    // 0x30
    f32 hold_time;                // 0x38
    f32 respawn_time;             // 0x3c
    f32 lifetime;                 // 0x40
    nuvec_s special_offset;       // 0x44
    nuvec_s shoot_offset;         // 0x50
    PLAYERITEMPLACE_s hold;       // 0x5c
    PLAYERITEMPLACE_s putaway[2]; // 0x80
    i16 level_object;             // 0xc8
    i16 throw_action;
    i16 bash_action;
    i16 idle_action;
    i16 in_action;
    i16 out_action;
    i16 shoot_action;
    i16 shootback_action;
    i16 shootleft_action;
    i16 shootright_action;
    i16 run_action;
    i16 walk_action;
    i16 tiptoe_action;
    i16 jump_action;
    i16 land_action; // 0xe4
    i16 sfx_pickup;
    i16 sfx_putdown;
    i16 sfx_shoot;
    i16 sfx_smash;
    i16 sfx_update;
    i16 sfx_putaway;
    i16 sfx_takeout;
    i16 sfx_bash;     // 0xf4
    u16 plug_mask;    // 0xf6
    i16 terrain_id;   // 0xf8
    u8 max_ammo;      // 0xfa
    u8 bolt_id;       // 0xfb
    i8 rating;        // 0xfc
    i8 putaway_count; // 0xfd
    u8 index;         // 0xfe
    u8 padff;
    nuhspecial_s special; // 0x100
    i16 gdeb_kill[3];     // 0x10c
    i16 pdeb_kill[3];     // 0x112
};

// PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    numtx_s previous_transform; // 0x40
    nuvec_s velocity;           // 0x80
    nuvec_s collision_min;      // 0x8c
    nuvec_s collision_max;      // 0x98
    nuvec_s impact_position;    // 0xa4
    nuvec_s impact_normal;      // 0xb0
    nuvec_s guided_target;      // 0xbc
    nuvec_s previous_position;  // 0xc8
    GameObject_s *owner;        // 0xd4
    GameObject_s *recipient;    // 0xd8
    f32 radius;                 // 0xdc
    f32 glow_radius;            // 0xe0
    f32 collision_radius;       // 0xe4
    f32 gravity;                // 0xe8
    f32 bounce;                 // 0xec
    f32 cutoff_height;          // 0xf0
    f32 time_of_impact;         // 0xf4
    f32 time_step;              // 0xf8
    f32 scale_time;             // 0xfc
    f32 time_remaining;         // 0x100, ThermalDetonator: beep while in (0, 1)
    f32 initial_time;           // 0x104
    u8 pad108[0x10c - 0x108];
    u32 flags10c;     // 0x10c, KillPart: 0x20000 = owns debris
    i32 pickup_data;  // 0x110
    i32 pickup_flags; // 0x114
    u8 pad118[0x134 - 0x118];
    i32 spin_rate; // 0x134
    u8 pad138[0x13c - 0x138];
    u16 rotation_x; // 0x13c
    u16 rotation_y; // 0x13e
    u16 rotation_z; // 0x140
    i16 type;       // 0x142
    u8 pad144[0x148 - 0x144];

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte
    };
    struct nuhspecial_s *source_special; // 0x14c
    nuhspecial_s special;                // 0x150
    u8 pad15c[0x1b4 - 0x15c];
    void *move_callback;                                    // 0x1b4
    void (*deflect_callback)(struct PART_s *part);          // 0x1b8
    void *impact_callback;                                  // 0x1bc
    i32 i1c0;                                               // 0x1c0
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
    u8 pad1c8[0x1d0 - 0x1c8];
    void (*stop_callback)(struct PART_s *part); // 0x1d0
    u8 pad1d4[0x1e0 - 0x1d4];
    void *debris_key;       // 0x1e0
    i32 *lighting_template; // 0x1e4
    u8 pad1e8[0x1fc - 0x1e8];
    i32 kill_effect; // 0x1fc
    u8 pad200[0x20c - 0x200];
    f32 kill_effect_scale; // 0x20c
    u8 pad210[0x214 - 0x210];
    u16 damage;           // 0x214
    i8 force_player_mask; // 0x216
    i8 hostility;         // 0x217
    u8 pad218[0x219 - 0x218];
    u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
    u8 b21a;       // 0x21a, PartDraw_Flickerer: bits 0 and 1
    u8 pad21b;
    f32 item_lifetime;                    // 0x21c
    struct GIZMOBLOWUP_s *carried_blowup; // 0x220, dropped by a grabber
    u8 pad224[0x228 - 0x224];

    union {
        i32 force_flags;                     // 0x228
        struct GIZMOBLOWUP_s *thrown_blowup; // 0x228, what a super carry throws (FUN_00643ec0)
    };

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    };

    BLOWUPREF_s blowup; // 0x230, of a dropped item
    void *target;       // 0x238
    u8 target_kind;     // 0x23c, 1 character, 2 blow-up, 3 plug
    u8 b23d;            // 0x23d
    u8 pad23e[0x244 - 0x23e];
    PLAYERITEMTYPE_s *item_type; // 0x244
    f32 item_timer;              // 0x248
    u8 pad24c[0x250 - 0x24c];
};

void PartImpact_Coin(PART_s *part);
struct AddPartParams;
void FUN_0048cf80(PART_s *part, f32 timestep);

// from lb1 legogame/powerup_unk.cpp
void FUN_0048c6f0(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime, f32 scale, i32 unused) {
    Unk48d2c0Add params;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    Unk0093e348 *type = &g_unk0093e348[type_id];
    i32 model = type->first_model_id;
    if (type->random_model_count > 0) {
        model += qrand() / (0xffff / type->random_model_count + 1);
    }
    if (world->level_objects[model].active == 0) {
        return;
    }
    params = (*(Unk48d2c0Add *)&Default_ADDPART);
    params.matrix = position;
    params.velocity = velocity;
    params.f28 = model;
    params.f14 = type->radius * scale;
    params.f18 = type->height * scale;
    params.gravity = AreaPickupGravity;
    params.special = &world->level_objects[model].special;
    params.flags = 0x56;
    if (params.f28 >= 0x102 && params.f28 <= 0x105) {
        params.flags = 0x256;
    } else if (params.f28 >= 0xf1 && params.f28 <= 0xf4) {
        params.flags = 0x256;
        params.f30 = (u32)FUN_0048cf20;
    } else if (params.f28 >= 0x102 && params.f28 <= 0x105) {
        params.flags = 0x256;
        params.f30 = (u32)FUN_0048cf50;
    } else {
        params.f54 = (u32)FUN_0048e510;
    }
    params.f98 = lifetime;
    params.f40 = (void *)PartCollide_2D;
    if (VehicleArea == 0) {
        params.f40 = (void *)PartCollide_3D;
    }
    params.time_step = FRAMETIME;
    params.f50 = (void *)FUN_0048e620;
    params.fd0 = scale;
    params.f3c = (void *)PartImpact_Coin;
    PART_s *part = (PART_s *)AddPart((ADDPART *)&params);
    if (part != 0) {
        part->time_remaining = 30.0f;
        if (params.gravity == 0.0f) {
            part->move_callback = (void *)FUN_0048cf80;
            part->initial_time = (f32)(qrand() * (f64)(1.0f / 65535.0f) + 4.0);
        }
    }
}

f32 AddCoinDelay[2] = {0};

void AddCoinsToPanel(i32 coins, NUVEC *position, i32 player, f32 unused, GAMEOBJECT *owner, i32 random_types, i32 panel) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 remainder;
    i32 remaining;
    i32 left;
    i32 type;
    i32 score;
    i32 i;
    i32 base_model;
    i32 model;
    i32 main_total;
    i32 j;
    u8 counts[10];
    NUVEC target;
    f32 target_scale;
    GIZMO_PICKUP_TYPE *pickup;
    ADD_GAME_MESSAGE message;
    if (coins == 0) {
        return;
    }
    if (ChallengeMode != CHALLENGE_OFF || Mission_Active(NULL) != NULL) {
        coins = 0;
    }
    memset(counts, 0, sizeof(counts));
    remainder = coins % 10;
    if (remainder > 0) {
        coins -= remainder;
    }
    if (coins > 512000) {
        coins = 512000;
    }
    if (coins > 0) {
        PlaySfx("CoinsLand", position);
    }
    remaining = coins;
    if (random_types) {
        while (remaining > 0) {
            do {
                type = CoinTab[qrand() / 16384];
                score = GizmoPickupType[type].score;
            } while (remaining - score < 0);
            ++counts[type];
            remaining -= score;
        }
    } else if (remaining > 0) {
        for (i = 3; remaining > 0; --i) {
            type = CoinTab[i];
            score = GizmoPickupType[type].score;
            for (left = remaining - score; left >= 0; left -= score) {
                remaining = left;
                ++counts[type];
            }
        }
    }
    if (player != 0 && player != 1) {
        player = -1;
    }
    target.x = player == 1 ? PANEL_COINX : -PANEL_COINX;
    if (CoinsGoToMainTotal()) {
        main_total = 1;
        target.y = STATSPOSY;
        target_scale = COINTOTAL_COINSIZE;
    } else {
        main_total = 0;
        target.y = STATSPOSY + PANEL_COINY;
        target_scale = PANEL_COINSCALE_END;
    }
    target.z = 1.0f;
    DrawBuildUpTime = (f32)(COINMSGTIME + 1.0);
    for (i = 0; i < 4; ++i) {
        type = CoinTab[i];
        pickup = &GizmoPickupType[type];
        base_model = pickup->first_model_id;
        for (j = 0; j < counts[type]; ++j) {
            model = base_model;
            if (pickup->random_model_count > 0) {
                model += qrand() / (65535 / pickup->random_model_count + 1);
            }
            if (world->level_objects[model].active == 0 || player == -1) {
                continue;
            }
            message = AddGameMsg_Default;
            message.scale = 1.0f;
            message.target_scale = target_scale;
            message.position = position;
            message.target_position = &target;
            message.icon = (i16)model;
            message.special = &world->level_objects[message.icon];
            message.player_index = (i8)player;
            message.score = pickup->score;
            message.end_fn = EndScoreMessage;
            message.allow_temporary = 1;
            message.delay = AddCoinDelay[player];
            message.flags = GAMEMSG_WORLD_POSITION | GAMEMSG_WORLD_SCALE | GAMEMSG_DRAW_MOVE | GAMEMSG_DRAW_SCALE | GAMEMSG_EASE_IN;
            message.duration = COINMSGTIME;
            if (main_total) {
                message.target_is_coin_total = 1;
                message.update_fn = GameMsg_DrawAdjustNewPos_CoinToTotal;
            }
            AddGameMsg(&message);
            AddCoinDelay[player] = (f32)(AddCoinDelay[player] + 0.10000000149011612);
        }
    }
}

struct PICKUPOWNER_s {
    u8 pad0[0x1fc];
    u32 flags1fc; // 0x1fc
};

i32 Arcade_GetMode(u32 *flags);
extern "C" i32 netclient;
extern i32 VehicleArea;
extern "C" f32 AreaPickupScale;
void FUN_0048b510(void *recipient, void *position, void *velocity, f32 scale, f32 lifetime, i32 unused);
void FUN_0048b320(void *position, void *velocity, f32 scale, f32 lifetime, i32 unused);
void FUN_0048b8e0(void *position, void *velocity, f32 scale, f32 lifetime, i32 unused);

// from lb1 gameapi/unk_006334c0.cpp
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    f32 scale = AreaPickupScale;
    u32 arcade_flags;
    Arcade_GetMode(&arcade_flags);
    if (arcade_flags & 0x10) {
        coins = torpedoes = 0;
    }
    if (world->area && (world->area->flags & 0x104) == 4) {
        random_types = 0;
    }
    i32 to_panel;
    if (world->current_level->flags & 0x80000) {
        to_panel = 1;
        if (player_id == -1) {
            if (player2) {
                player_id = qrand() / 32768;
            } else if (Player[0] && (((PICKUPOWNER_s *)Player[0])->flags1fc & 0x80)) {
                player_id = 0;
            } else {
                player_id = 1;
            }
        }
    } else if (world->area && (world->area->flags & 0x100)) {
        player_id = qrand() / 32768;
        to_panel = 1;
    } else {
        to_panel = player_id == -1 ? 0 : panel;
    }
    if (ChallengeMode || Mission_Active(NULL)) {
        coins = 0;
    }
    if (speed == 1.0f) {
        speed *= scale;
    }
    u8 counts[10];
    memset(counts, 0, sizeof(counts));
    if (netclient) {
        return;
    }
    i32 remainder = coins % 10;
    if (remainder > 0) {
        coins -= remainder;
    }
    if (coins > 512000) {
        coins = 512000;
    }
    if (coins > 0) {
        PlaySfx("CoinsLand", position);
    }
    i32 remaining = coins;
    i32 type;
    i32 score;
    i32 left;
    i32 i;
    if (random_types) {
        while (remaining > 0) {
            do {
                type = CoinTab[qrand() / 16384];
                score = GizmoPickupType[type].score;
            } while (remaining - score < 0);
            ++counts[type];
            remaining -= score;
        }
    } else {
        for (i = 3; remaining > 0; --i) {
            type = CoinTab[i];
            score = GizmoPickupType[type].score;
            for (left = remaining - score; left >= 0; left -= score) {
                remaining = left;
                ++counts[type];
            }
        }
    }
    if (player_id != 0 && player_id != 1) {
        player_id = -1;
    }
    nuvec_s velocity;
    if (to_panel) {
        if (coins > 0) {
            DrawBuildUpTime = (f32)(COINMSGTIME + 1.0);
        }
        AddCoinsToPanel(coins, (NUVEC *)position, player_id, speed, (GAMEOBJECT *)owner, random_types, 1);
    } else {
        for (i = 0; i < 4; i++) {
            type = CoinTab[i];
            for (i32 j = 0; j < counts[type]; j++) {
                MakePartVector((NUVEC *)&velocity, (NUVEC *)direction, speed);
                FUN_0048c6f0(type, position, &velocity, lifetime, scale, 1);
            }
        }
    }
    i32 both_players;
    if (hearts > 0 && VehicleArea && Player[0] && (((PICKUPOWNER_s *)Player[0])->flags1fc & 0x80) && Player[1] &&
        (((PICKUPOWNER_s *)Player[1])->flags1fc & 0x80)) {
        hearts = 2;
        both_players = 1;
    } else {
        both_players = 0;
    }
    for (i = 0; i < hearts; i++) {
        if (to_panel) {
            velocity = *(nuvec_s *)&v000;
        } else {
            MakePartVector((NUVEC *)&velocity, (NUVEC *)direction, speed);
        }
        void *recipient = NULL;
        if (both_players) {
            recipient = i == 0 ? Player[0] : Player[1];
        } else if (owner) {
            recipient = owner;
        } else {
            void *eligible[2];
            i32 count = 0;
            if (Player[0] && (((PICKUPOWNER_s *)Player[0])->flags1fc & 0x80)) {
                eligible[count++] = Player[0];
            }
            if (Player[1] && (((PICKUPOWNER_s *)Player[1])->flags1fc & 0x80)) {
                eligible[count++] = Player[1];
            }
            if (count > 0) {
                recipient = eligible[count == 1 ? 0 : qrand() / 32768];
            }
        }
        FUN_0048b510(recipient, position, &velocity, scale, lifetime, 1);
    }
    for (i = 0; i < torpedoes; i++) {
        MakePartVector((NUVEC *)&velocity, (NUVEC *)direction, speed);
        FUN_0048b320(position, &velocity, scale, lifetime, 1);
    }
    if (!(world->current_level->flags & 0x80000)) {
        for (i = 0; i < powerups; i++) {
            MakePartVector((NUVEC *)&velocity, (NUVEC *)direction, speed);
            FUN_0048b8e0(position, &velocity, scale, lifetime, 1);
        }
    }
}

struct PickV1 {
    char pad0[0x64];
    u32 flags;
};

struct PickV2 {
    char pad0[0x7c];
    u32 flags;
};

struct PickV {
    u8 gap0[0x128 - 0x0];
    PickV1 *a;
    PickV2 *b;
};

i32 Arcade_GetMode(u32 *flags);
extern i32 g_unk00aca57c;
i32 FUN_006338d0(PickV *o);
extern i32 (*g_unk00acd9ac)(void);

struct PickupValue00633910 {
    i16 icon;
    u16 score;
    char pad4[0x3c - 4];
};
struct Unk0093e348;
extern Unk0093e348 g_unk00910d28[];
extern void *g_unk00acd9b0;
extern f32 g_unk009652c8;
void FUN_0048e9e0(i32 coins, nuvec_s *position, i32 player, f32 unused, void *owner, i32 random_types, i32 panel);
extern void *g_unk00acd9b4;
void FUN_0048d480(void *a, void *b, void *c, f32 d, f32 e, i32 f);
void FUN_0048d2c0(void *a, void *b, f32 c, f32 d, i32 e);
void FUN_0048d870(void *a, void *b, f32 c, f32 d, i32 e);
