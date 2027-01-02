// legoapi/simpletons.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/players.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/levels/levels.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00939c54 = 1;
i32 g_unk00939c58 = 2;
i32 g_unk00939c5c = 1;

// The VuMtx helpers as this file has them: whole rows are copied with NuVec4Copy.
extern numtx_s vumtx_identity;
extern "C" NUANG NuAtan2D(f32 dx, f32 dy);

static void NuMtxSetRotationXInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = NuSinApprox(a);
    NuVec4Copy(m, id);
    m[4] = 0.0f;
    m[5] = c;
    m[6] = s;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = -s;
    m[10] = c;
    m[11] = 0.0f;
    NuVec4Copy(m + 12, id + 12);
}

static void NuMtxSetRotationYInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = NuSinApprox(a);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    NuVec4Copy(m + 4, id + 4);
    m[8] = s;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[10] = c;
    NuVec4Copy(m + 12, id + 12);
}

static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

extern u32 PickupFlickerFrame;
extern f32 g_unk00939d34;
extern i32 g_unk00939d38;

extern "C" {
    i32 droid_hack = 0;
    nuhspecial_s *hothtroopers = 0;
    static i32 trooperteamcount = 0;
    static f32 trooperspeedtab[4] = {0.3f, 0.4f, 0.5f, 0.6f};
    i32 TrooperGameDebris[4] = {-1, -1, -1, -1};
    f32 MiniTrooperTurnRate = 3.0f;

    static minitrooperteam_s *MiniTrooperFindTargetTeam(WORLDINFO *world, minitrooperteam_s *team, i32 team_index, f32 *distance) {
        f32 nearest = 1.0e9f;
        minitrooperteam_s *result = NULL;
        *distance = 0.0f;
        i32 count = trooperteamcount;
        for (i32 i = 0; i < count; ++i) {
            if (i != team_index) {
                minitrooperteam_s *candidate = &world->mini_trooper_teams[i];
                if ((candidate->state_flags & 1) != 0 && (team->team_side != 0 || candidate->team_side != 0) &&
                    (team->team_side != 1 || candidate->team_side == 0)) {
                    NUVEC delta;
                    delta.x = candidate->position.x - team->position.x;
                    delta.z = candidate->position.z - team->position.z;
                    f32 squared = delta.z * delta.z + delta.x * delta.x;
                    if (squared < nearest) {
                        nearest = squared;
                        result = candidate;
                        team->target_index = i;
                    }
                }
            }
        }
        *distance = nearest;
        return result;
    }

    static i32 MiniTrooperCheckFormation(minitrooperteam_s *team, minisnowtrooper_s *trooper) {
        NUVEC delta;
        delta.x = trooper->shot_position.x - (team->origin_x + team->troopers[trooper->formation_index].formation_x);
        delta.z = trooper->shot_position.z - (team->origin_z + team->troopers[trooper->formation_index].formation_z);
        if ((f64)(delta.x * delta.x + delta.z * delta.z) <= (f64)(0.2f * 0.2f)) {
            trooper->stopped = 1;
            return 1;
        }
        return 0;
    }

    static void MiniTrooperMove(minisnowtrooper_s *trooper) {
        if (trooper->stopped == 0) {
            NUVEC movement = v001;
            movement.z = trooperspeedtab[trooper->slot] * (movement.z * FRAMETIME);
            NuVecRotateY(&movement, &movement, trooper->rotation);
            trooper->shot_position.x += movement.x;
            trooper->shot_position.z += movement.z;
        }
    }

    static void MiniTrooperStep(minisnowtrooper_s *trooper) {
        f32 step_time = 1.0f / (f32)(i32)trooper->speed_divisor;
        if (trooper->timer >= step_time) {
            trooper->step_frame = trooper->step_frame + 1;
            if (trooper->step_frame > 3) {
                trooper->step_frame = 0;
            }
            trooper->timer = 0.0f;
        }
        trooper->timer += FRAMETIME;
    }

    static void MiniTrooperDebris(WORLDINFO *world, minitrooperteam_s *team, i32 trooper_index) {
        if (team->state_flags & 1) {
            NUVEC position = {team->troopers[trooper_index].shot_position.x, team->height, team->troopers[trooper_index].shot_position.z};
            i32 effect_index = TrooperGameDebris[0];
            if (effect_index >= 0 && effect_index < world->game_debris_sys->capacity &&
                world->game_debris_sys->entries[effect_index].effect != -1) {
                AddVariableShotDebrisEffect(world->game_debris_sys->entries[effect_index].effect, &position, 80, 0, 0);
            }
            AddGameDebris(world->game_debris_sys, TrooperGameDebris[1], &position);
            AddGameDebris(world->game_debris_sys, TrooperGameDebris[2], &position);
            AddGameDebris(world->game_debris_sys, TrooperGameDebris[3], &position);
        }
        team->debris_timer = (f32)qrand() * (4.0f / 65535.0f) + 2.0f;
    }

    static GAMEOBJECT *MiniTrooperNearestPlayer(minitrooperteam_s *team) {
        if (player != NULL) {
            NUVEC second;
            NUVEC first;
            first.x = player->collision_position.x - team->position.x;
            first.z = player->collision_position.z - team->position.z;
            if (player2 != NULL) {
                second.x = player2->collision_position.x - team->position.x;
                second.z = player2->collision_position.z - team->position.z;
                if (first.x < second.x && first.z < second.z) {
                    return player2;
                }
            }
            return player;
        }
        return NULL;
    }

    static void GenerateTrooperTeamShape(minitrooperteam_s *team, i32 initialize_rotation) {
        NUVEC width;
        NUVEC depth;
        NUVEC position;
        minisnowtrooper_s *trooper;
        const i32 row_count = team->trooper_count >> 2;

        switch (team->formation_shape) {
            case 0: {
                width.x = team->formation_width;
                width.z = 0.0f;
                NuVecRotateY(&width, &width, team->facing_angle);
                depth.x = 0.0f;
                depth.z = team->formation_depth;
                NuVecRotateY(&depth, &depth, team->facing_angle);

                trooper = team->troopers;
                for (i32 i = 0; i < team->trooper_count; ++i, ++trooper) {
                    trooper->formation_x = width.x * (static_cast<f32>(qrand()) * (2.0f / 65535.0f) - 1.0f) +
                                           depth.x * (static_cast<f32>(qrand()) * (2.0f / 65535.0f) - 1.0f);
                    trooper->formation_z = width.z * (static_cast<f32>(qrand()) * (2.0f / 65535.0f) - 1.0f) +
                                           depth.z * (static_cast<f32>(qrand()) * (2.0f / 65535.0f) - 1.0f);
                }
                break;
            }
            case 4: {
                const u16 angle = static_cast<u16>(team->facing_angle + 0x8000);
                NUVEC formation;
                NUVEC rotated;
                formation.y = 0.0f;
                trooper = team->troopers;
                for (i32 i = 0; i < team->trooper_count; ++i, ++trooper) {
                    formation.x = trooper->formation_x;
                    formation.z = trooper->formation_z;
                    NuVecRotateY(&rotated, &formation, angle);
                    trooper->formation_x = formation.x;
                    trooper->formation_z = formation.z;
                }
                break;
            }
            default:
                trooper = team->troopers;
                for (i32 i = 0; i < team->trooper_count; ++i, ++trooper) {
                    width.x = 0.0f;
                    width.z = static_cast<f32>(qrand()) * (1.0f / 65535.0f) * team->formation_width;
                    NuVecRotateY(&width, &width, qrand());
                    trooper->formation_x = width.x;
                    trooper->formation_z = width.z;
                }
                break;
            case 1: {
                const f32 rows = static_cast<f32>(row_count);
                width.x = team->formation_width / rows;
                width.z = 0.0f;
                depth.x = 0.0f;
                depth.z = team->formation_depth * 0.25f;
                position.x = -(rows * 0.5f * width.x);
                position.z = -(depth.z + depth.z);
                NuVecRotateY(&width, &width, team->facing_angle + 0x8000);
                NuVecRotateY(&depth, &depth, team->facing_angle + 0x8000);
                NuVecRotateY(&position, &position, team->facing_angle + 0x8000);

                trooper = team->troopers;
                for (i32 column = 0; column < 4; ++column) {
                    if (droid_hack != 0 && column != 0 && column % 2 == 0) {
                        position.x += depth.x;
                        position.z += depth.z;
                    }

                    NUVEC row_position = position;
                    for (i32 row = 0; row < row_count; ++row, ++trooper) {
                        trooper->formation_x = row_position.x;
                        trooper->formation_z = row_position.z;
                        row_position.x += width.x;
                        row_position.z += width.z;
                        if (initialize_rotation != 0) {
                            trooper->rotation = team->facing_angle;
                            trooper->target_rotation = team->facing_angle;
                        } else {
                            trooper->target_rotation = team->facing_angle;
                        }
                    }

                    position.x += depth.x;
                    position.z += depth.z;
                }
                break;
            }
        }
    }

    static i16 trooperteambolts[2];
    static i8 trooperteamsides[12];
    static f32 trooperrange;

    // from lsw2 legogame/game.cpp
    void InitMiniSnowTroopers(WORLDINFO *world, i32 team_count, i32 team_size, i32 droids) {
        NUVEC shadow_position = v000;
        char name[16];
        minitrooperteam_s *team;
        NUVEC delta;
        i32 i;
        i32 k;

        droid_hack = droids;
        if (world != NULL) {
            trooperteamcount = team_count;
            if (world->mini_trooper_teams == NULL) {
                world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
                world->mini_trooper_teams = (minitrooperteam_s *)world->giz_buffer.void_ptr;
                world->giz_buffer.addr = (world->giz_buffer.addr + trooperteamcount * sizeof(minitrooperteam_s) + 3) & ~3;
            }
            if (world->mini_trooper_packets == NULL) {
                world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
                for (i = 0; i < trooperteamcount; i++) {
                    world->mini_trooper_packets = world->giz_buffer.void_ptr;
                    world->mini_trooper_teams[i].troopers = (minisnowtrooper_s *)world->giz_buffer.void_ptr;
                    world->giz_buffer.addr += team_size * sizeof(minisnowtrooper_s);
                }
                world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
            }
            if (world->mini_trooper_storage == NULL) {
                world->giz_buffer.addr = (world->giz_buffer.addr + 63) & ~63;
                world->mini_trooper_storage = (numtx_s *)world->giz_buffer.void_ptr;
                world->giz_buffer.addr = (world->giz_buffer.addr + trooperteamcount * team_size * 3 * sizeof(NUMTX) + 63) & ~63;
            }
            for (k = 0; k < trooperteamcount; k++) {
                team = &world->mini_trooper_teams[k];
                team->waypoint_count = 0;
            }
            for (i32 j = 0; j < trooperteamcount; j++) {
                minitrooperteam_s *team = &world->mini_trooper_teams[j];
                team->reserved_02c = 2000000.0f;
                team->trooper_count = team_size;
                team->team_side = trooperteamsides[j];
                team->bolt_type = trooperteambolts[team->team_side];
                team->debris_timer = (f32)qrand() * (10.0f / 65535.0f) + 4.0f;
                sprintf(name, "group%d", j + 1);
                team->path = (nugspline_s *)edSpline_SplineFind((NUGSCN_s *)world, name);
                if (team->path != NULL) {
                    team->state_flags |= 4;
                    team->waypoint_count = team->path->length;
                    team->route_index = j % 5;
                    team->origin_x = team->path->pts[0].x;
                    team->origin_z = team->path->pts[0].z;
                    team->route_point = &team->path->pts[0];
                    team->formation_width = (f32)(team->trooper_count >> 2) * 0.875f;
                    team->formation_depth = 3.5f;
                    team->state_flags |= 1;
                    if (droid_hack != 0) {
                        NUVEC direction;
                        NuVecSub(&direction, &team->path->pts[0], &team->path->pts[1]);
                        team->facing_angle = NuAtan2D(direction.x, direction.z);
                        team->formation_shape = 1;
                    } else {
                        team->facing_angle = qrand();
                        team->formation_shape = qrand() / (0xffff / 3 + 1);
                    }
                    GenerateTrooperTeamShape(team, 1);
                    switch (team->formation_shape) {
                        case 0:
                        case 2:
                            team->formation_mode = 3;
                            break;
                        case 1:
                            team->formation_mode = 0;
                            team->state_timer = (f32)qrand() * (10.0f / 65535.0f);
                            break;
                    }
                    team->formation_mode = 3;
                    shadow_position.x = team->route_point->x;
                    shadow_position.z = team->route_point->z;
                    shadow_position.y = 10.0f;
                    team->reserved_02c = GameShadow(NULL, &shadow_position, 5.0f, -1);
                    if (team->reserved_02c == 2000000.0f) {
                        team->reserved_02c = 0.0f;
                        for (i = 0; i < team->path->length; i++) {
                            team->reserved_02c += team->path->pts[i].y;
                        }
                        team->reserved_02c /= team->path->length;
                    } else {
                        team->reserved_02c = 2000000.0f;
                    }
                    shadow_position.y = team->reserved_02c;
                    for (i = 0; i < team->trooper_count; i++) {
                        team->troopers[i].slot = qrand() / (0xffff / 3 + 1) + 1;
                        team->troopers[i].step_frame = 0;
                        team->troopers[i].speed_divisor = 6;
                        if (team->formation_shape != 1) {
                            team->troopers[i].timer = i * (1.0f / team->trooper_count);
                            team->troopers[i].rotation = team->facing_angle;
                        } else {
                            team->troopers[i].timer = 0.0f;
                        }
                        team->troopers[i].shot_position.x = team->troopers[i].formation_x + team->route_point->x;
                        shadow_position.x = team->troopers[i].shot_position.x;
                        team->troopers[i].shot_position.z = team->troopers[i].formation_z + team->route_point->z;
                        shadow_position.z = team->troopers[i].shot_position.z;
                        if (team->reserved_02c == 2000000.0f) {
                            shadow_position.y = 10.0f;
                            shadow_position.y = GameShadow(NULL, &shadow_position, 5.0f, -1);
                        }
                        team->troopers[i].shot_position.y = shadow_position.y;
                    }
                    minisnowtrooper_s *trooper = team->troopers;
                    for (i32 k = 0; k < team->trooper_count; k++, trooper++) {
                        trooper->formation_index = k;
                        delta.x = trooper->shot_position.x - (team->troopers[trooper->formation_index].formation_x + team->route_point->x);
                        delta.z = trooper->shot_position.z - (team->troopers[trooper->formation_index].formation_z + team->route_point->z);
                        team->troopers->target_rotation = NuAtan2D(delta.x, delta.z);
                    }
                } else {
                    team->state_flags &= ~4;
                }
            }
        }
        trooperrange = 120.0f;
    }

    static void TrooperTeamSetStateCode(minitrooperteam_s *team) {
        team->route_index = team->waypoint_index;
        team->waypoint_index = qrand() / (0xffff / team->waypoint_count + 1);

        team->route_point = &team->path->pts[team->route_index];
        team->formation_mode = qrand() / 0x4000;
        team->state_timer = static_cast<f32>(qrand()) * (4.0f / 65535.0f) + 1.0f;

        NUVEC delta;
        delta.x = team->path->pts[team->waypoint_index].x - team->path->pts[team->route_index].x;
        delta.z = team->path->pts[team->waypoint_index].z - team->path->pts[team->route_index].z;
        team->facing_angle = NuAtan2D(delta.x, delta.z);

        if (droid_hack == 0) {
            if (team->formation_mode != 1) {
                team->formation_shape = qrand() / (0xffff / 3 + 1);
            } else {
                team->formation_shape = 1;
            }
        } else {
            team->formation_shape = 4;
        }

        GenerateTrooperTeamShape(team, 0);
        minisnowtrooper_s *trooper = team->troopers;
        for (i32 i = 0; i < team->trooper_count; ++i, ++trooper) {
            trooper->stopped = 0;
            if (droid_hack == 0) {
                trooper->slot = qrand() / (0xffff / 3 + 1) + 1;
            } else {
                trooper->slot = 2;
            }
            trooper->formation_index = static_cast<u8>(i);
        }
        team->mode_changed = 1;
    }

    i32 TrooperShoot(WORLDINFO *world, minitrooperteam_s *team, minisnowtrooper_s *trooper, u16 *shot_angle, i32 team_index) {
        f32 nearest_distance_squared = 1.0e9f;
        NUVEC shot_position;
        shot_position.x = trooper->shot_position.x;
        shot_position.y = trooper->shot_position.y;
        shot_position.z = trooper->shot_position.z;
        NUVEC direction;

        if (droid_hack == 0) {
            minitrooperteam_s *target = MiniTrooperFindTargetTeam(world, team, team_index, &nearest_distance_squared);
            if (!(nearest_distance_squared < (f64)1.0e9f) || target == NULL || nearest_distance_squared == (f64)1.0e9f) {
                goto fail;
            }
            NuVecSub(&direction, &target->position, &shot_position);
        } else {
            f32 second_distance;
            f32 first_distance;
            first_distance = 9999.0f;
            second_distance = 9999.0f;
            if (Player[0]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) {
                first_distance = NuVecDist(&Player[0]->position, &shot_position, NULL);
            }
            if (Player[1]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) {
                second_distance = NuVecDist(&Player[1]->position, &shot_position, NULL);
            }

            if (first_distance < second_distance && first_distance < 60.0) {
                NuVecSub(&direction, &Player[0]->position, &shot_position);
            } else if (60.0 > second_distance) {
                NuVecSub(&direction, &Player[1]->position, &shot_position);
            } else {
                goto fail;
            }
        }

        *shot_angle = static_cast<u16>(NuAtan2D(direction.x, direction.z) + qrand() / 37 - 0x38e);
        u16 pitch;
        FindAnglesXY(&direction, &pitch, shot_angle);

        NUMTX matrix;
        NuMtxSetRotationXInline(&matrix.m00, pitch);
        NuMtxRotateYInline(&matrix.m00, *shot_angle);

        BOLT *bolt = Bolt_Add(NULL, &shot_position, &matrix, team->bolt_type, 0);
        if (bolt != NULL) {
            Bolt[bolt->index].flags &= ~BOLT_NO_TERRAIN;
        }
        return 1;
    fail:
        return 0;
    }

    void UpdateMiniSnowTroopers(WORLDINFO *world) {
        if (hothtroopers == NULL) {
            return;
        }

        NUVEC camera_dir = GameCam->dir;
        NUVEC camera_position = GameCam->position;
        for (i32 team_index = 0; team_index < trooperteamcount; ++team_index) {
            minitrooperteam_s *teams = world->mini_trooper_teams;
            minitrooperteam_s *team = &teams[team_index];
            u32 flags = team->state_flags;
            if ((flags & 4) == 0) {
                continue;
            }

            i32 shot = 0;
            NUVEC total = v000;
            team->fire_timer -= FRAMETIME;
            i32 shoot_due = 0;
            if ((team->fire_timer <= 0.0f)) {
                if (flags & 1) {
                    shoot_due = 1;
                }
                if (team->team_side == 0) {
                    team->fire_timer = 1.0f;
                } else {
                    team->fire_timer = 0.5f;
                }
            }

            u8 stopped_count = 0;
            u8 aligned_count = 0;
            team->origin_x = team->route_point->x;
            team->origin_z = team->route_point->z;

            NUVEC delta;
            delta.x = team->position.x - camera_position.x;
            delta.z = team->position.z - camera_position.z;
            f32 camera_dot = delta.z * camera_dir.z + delta.x * camera_dir.x;
            if (camera_dot <= (f64)0.1f) {
                flags &= ~1;
            } else {
                flags |= 1;
            }
            team->state_flags = flags;

            if (team->previous_mode != team->formation_mode) {
                team->mode_changed = 1;
            } else {
                team->mode_changed = 0;
            }
            if (droid_hack != 0) {
                if (team->formation_mode == 3 || team->formation_mode == 2) {
                    team->formation_mode = 1;
                }
                GAMEOBJECT *nearest = MiniTrooperNearestPlayer(team);
                if (nearest != NULL && NuVecDist(team->route_point, &nearest->collision_position, NULL) < 40.0f) {
                    team->formation_mode = 0;
                }
            }

            minisnowtrooper_s *trooper = team->troopers;
            u16 shot_angle;
            i32 i;
            i32 selected;
            switch (team->formation_mode) {
                case 0: {
                    selected = qrand() / (0xffff / team->trooper_count + 1);
                    for (i = 0; i < team->trooper_count; ++i, ++trooper) {
                        if (i == selected && shoot_due != 0) {
                            shot = TrooperShoot(world, team, trooper, &shot_angle, team_index);
                        }

                        trooper->step_frame = 1;
                        trooper->rotation =
                            SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                        if (trooper->rotation - trooper->target_rotation <= 0x16c) {
                            if (shot != 0) {
                                trooper->target_rotation = (u16)(qrand() / 73 + shot_angle);
                            } else {
                                trooper->target_rotation = (u16)qrand();
                            }
                        }

                        total.x += trooper->shot_position.x;
                        total.z += trooper->shot_position.z;
                    }
                    team->state_timer -= FRAMETIME;
                    if (team->state_timer <= 0.0f) {
                        TrooperTeamSetStateCode(team);
                    }
                    break;
                }
                case 1: {
                    selected = qrand() / (0xffff / team->trooper_count + 1);
                    if (team->mode_changed) {
                        team->mode_changed = 0;
                        if (team->path != NULL) {
                            team->waypoint_current = team->waypoint_index;
                            const NUVEC &point = team->path->pts[team->waypoint_current];
                            delta.x = point.x - team->origin_x;
                            delta.z = point.z - team->origin_z;
                            team->facing_angle = NuAtan2D(delta.x, delta.z);
                            if (droid_hack == 0) {
                                team->formation_shape = 1;
                            } else {
                                team->formation_shape = 4;
                            }
                            GenerateTrooperTeamShape(team, 0);
                            trooper = team->troopers;
                            for (i = 0; i < team->trooper_count; ++i, ++trooper) {
                                trooper->formation_index = static_cast<u8>(i);
                            }
                        }
                    }

                    for (i = 0; i < team->trooper_count; ++i, ++trooper) {
                        if (i == selected && shoot_due != 0) {
                            shot = TrooperShoot(world, team, trooper, &shot_angle, team_index);
                        }

                        if (trooper->stopped == 0) {
                            if (MiniTrooperCheckFormation(team, trooper)) {
                                ++stopped_count;
                            }
                        } else {
                            ++stopped_count;
                            trooper->rotation =
                                SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                            if (trooper->rotation - trooper->target_rotation <= 0x16c) {
                                if (shot != 0) {
                                    trooper->target_rotation = (u16)(qrand() / 73 + shot_angle);
                                } else {
                                    trooper->target_rotation = (u16)qrand();
                                }
                            }
                        }

                        if (trooper->stopped == 0) {
                            delta.x = (team->origin_x + team->troopers[trooper->formation_index].formation_x) - trooper->shot_position.x;
                            delta.z = (team->origin_z + team->troopers[trooper->formation_index].formation_z) - trooper->shot_position.z;
                            trooper->target_rotation = NuAtan2D(delta.x, delta.z);
                            trooper->rotation =
                                SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                        }

                        if (trooper->aligned != 0) {
                            ++aligned_count;
                        } else if (trooper->stopped != 0) {
                            if (abs(static_cast<i16>(trooper->rotation - team->facing_angle)) <= 0x16c) {
                                trooper->aligned = 1;
                                ++aligned_count;
                            }
                        }

                        if (trooper->stopped == 0) {
                            MiniTrooperMove(trooper);
                            MiniTrooperStep(trooper);
                        }
                        total.x += trooper->shot_position.x;
                        total.z += trooper->shot_position.z;
                    }
                    if (aligned_count == team->trooper_count && stopped_count == team->trooper_count) {
                        TrooperTeamSetStateCode(team);
                    }
                    break;
                }
                case 2: {
                    selected = qrand() / (0xffff / team->trooper_count + 1);
                    for (i = 0; i < team->trooper_count; ++i, ++trooper) {
                        if (i == selected && shoot_due != 0) {
                            shot = TrooperShoot(world, team, trooper, &shot_angle, team_index);
                        }

                        if (trooper->stopped == 0) {
                            if (MiniTrooperCheckFormation(team, trooper)) {
                                ++stopped_count;
                            }
                        } else {
                            ++stopped_count;
                            trooper->rotation =
                                SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                            if (trooper->rotation - trooper->target_rotation <= 0x16c) {
                                if (shot != 0) {
                                    trooper->target_rotation = (u16)(qrand() / 73 + shot_angle);
                                } else {
                                    trooper->target_rotation = (u16)qrand();
                                }
                            }
                        }
                        if (trooper->stopped == 0) {
                            delta.x = (team->origin_x + team->troopers[trooper->formation_index].formation_x) - trooper->shot_position.x;
                            delta.z = (team->origin_z + team->troopers[trooper->formation_index].formation_z) - trooper->shot_position.z;
                            trooper->target_rotation = NuAtan2D(delta.x, delta.z);
                            trooper->rotation =
                                SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                            if (trooper->stopped == 0) {
                                MiniTrooperMove(trooper);
                                MiniTrooperStep(trooper);
                            }
                        }
                        total.x += trooper->shot_position.x;
                        total.z += trooper->shot_position.z;
                    }
                    if (stopped_count == team->trooper_count) {
                        TrooperTeamSetStateCode(team);
                    }
                    break;
                }
                default: {
                    selected = qrand() / (0xffff / team->trooper_count + 1);
                    for (i = 0; i < team->trooper_count; ++i, ++trooper) {
                        if (i == selected && shoot_due != 0) {
                            shot = TrooperShoot(world, team, trooper, &shot_angle, team_index);
                        }

                        delta.x = trooper->shot_position.x - (team->origin_x + team->troopers[trooper->formation_index].formation_x);
                        delta.z = trooper->shot_position.z - (team->origin_z + team->troopers[trooper->formation_index].formation_z);
                        if (delta.x * delta.x + delta.z * delta.z <= 0.2f * 0.2f) {
                            trooper->formation_index = static_cast<u8>((qrand() / (0xffff / team->trooper_count + 1)));
                            trooper->slot = qrand() / (0xffff / 3 + 1) + 1;
                        }

                        delta.x = (team->origin_x + team->troopers[trooper->formation_index].formation_x) - trooper->shot_position.x;
                        delta.z = (team->origin_z + team->troopers[trooper->formation_index].formation_z) - trooper->shot_position.z;
                        trooper->target_rotation = NuAtan2D(delta.x, delta.z);
                        trooper->rotation =
                            SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                        if (trooper->stopped == 0) {
                            MiniTrooperMove(trooper);
                            MiniTrooperStep(trooper);
                        } else {
                            trooper->rotation =
                                SeekRot(trooper->rotation, trooper->target_rotation, ((f32)qrand() * (MiniTrooperTurnRate / 65535.0f)));
                            if (trooper->rotation - trooper->target_rotation <= 0x16c) {
                                if (shot != 0) {
                                    trooper->target_rotation = (u16)(qrand() / 73 + shot_angle);
                                } else {
                                    trooper->target_rotation = (u16)qrand();
                                }
                            }
                        }

                        total.x += trooper->shot_position.x;
                        total.z += trooper->shot_position.z;
                    }
                    team->state_timer -= FRAMETIME;
                    if (team->state_timer <= 0.0f) {
                        TrooperTeamSetStateCode(team);
                    }
                    break;
                }
            }

            total.x /= static_cast<f32>(static_cast<i32>(team->trooper_count));
            total.z /= static_cast<f32>(static_cast<i32>(team->trooper_count));
            team->position = total;

            if (team->debris_timer > 0.0f && droid_hack == 0) {
                team->debris_timer -= FRAMETIME;
                if (team->debris_timer <= 0.0f) {
                    const i32 debris_trooper = qrand() / (0xffff / team->trooper_count + 1);
                    MiniTrooperDebris(world, team, debris_trooper);
                }
            }

            team->previous_mode = team->formation_mode;
        }
    }

    void DrawMiniSnowTroopers(WORLDINFO *world) {
        if (hothtroopers == NULL) {
            return;
        }
        i32 max_count = world->mini_trooper_teams[0].trooper_count * trooperteamcount;
        NUMTX *next[3];
        i32 total[3];
        i32 shared[3];
        NUMTX *matrices[3];
        NUMTX **ends = matrices;
        NUMTX *second = world->mini_trooper_storage;
        ends[0] = second;
        second += max_count;
        ends[2] = second + max_count;
        total[0] = total[1] = total[2] = 0;
        next[0] = ends[0];
        next[1] = second;
        next[2] = ends[2];
        shared[0] = 0;
        shared[1] = 0;
        shared[2] = 0;
        for (i32 team_index = 0; team_index < trooperteamcount; ++team_index) {
            minitrooperteam_s *team = &world->mini_trooper_teams[team_index];
            if (!(team->state_flags & 4) || !(team->state_flags & 1)) {
                continue;
            }
            minisnowtrooper_s *trooper = team->troopers;
            team->height = 0.0f;
            for (i32 i = 0; i < team->trooper_count; ++i, ++trooper) {
                NUVEC position;
                position.x = trooper->shot_position.x;
                position.z = trooper->shot_position.z;
                if (((PickupFlickerFrame + i) & g_unk00939d38) == 0) {
                    if (team->reserved_02c == 2000000.0) {
                        position.y = 10.0f;
                        position.y = GameShadow(NULL, &position, 5.0f, -1);
                        trooper->shot_position.y = position.y;
                    } else {
                        position.y = team->reserved_02c;
                        trooper->shot_position.y = position.y;
                    }
                } else {
                    position.y = trooper->shot_position.y;
                }
                team->height = trooper->shot_position.y + team->height;
                i32 model = (&g_unk00939c54)[trooper->step_frame];
                NUMTX *matrix = next[model];
                NuMtxSetRotationYInline(&matrix->m00, trooper->rotation + 0x8000);
                f32 period = 1.0f / trooper->speed_divisor;
                f32 wave = NuSinApprox(
                    (u16)((1.0 - (NuSinApprox(0x4000 - (i32)(trooper->timer * (1.0f / period) * -32768.0)) + 1.0) * 0.5) * 16384.0 +
                          (u16)(trooper->step_frame << 14)));
                f32 magnitude = NuFabs(wave);
                position.y += magnitude * g_unk00939d34;
                NuMtxTranslate(matrix, &position);
                ++total[model];
                next[model] = matrix + 1;
                if (team->team_side == 0) {
                    ++shared[model];
                }
            }
            team->height /= team->trooper_count;
        }
        next[0] = ends[0];
        next[1] = second;
        next[2] = ends[2];
        NUMTX *second_side[3];
        for (i32 i = 0; i < 3; ++i) {
            NuSpecialBurstDrawAt(&hothtroopers[i], shared[i], next[i], 1);
            second_side[i] = next[i] + shared[i];
        }
        for (i32 i = 0; i < 3; ++i) {
            NuSpecialBurstDrawAt(&hothtroopers[i + 3], total[i] - shared[i], second_side[i], 1);
        }
    }
}
