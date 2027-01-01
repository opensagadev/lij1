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

f32 AddCoinDelay[2] = {0};

void AddCoinsToPanel(i32 coins, NUVEC *position, i32 player, f32 unused, GAMEOBJECT *owner, i32 random_types) {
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

struct GameObject_s {
    u8 pad0[0x5c - 0x0];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0xa8 - 0x74];
    f32 scale; // 0xa8
    u8 padac[0x15b0 - 0xac];
};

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
