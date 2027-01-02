// nu2api/PCInput.cpp: from saga-pc's file of that name.
#define _WIN32_WINNT 0x0501
#include <WbemIdl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/platform_files.h"
#include "pc_fmv_native.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/world/world.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/parts.h"

struct TransformConfigBits {
    u32 : 15;
    u32 transform_type : 2;
};

struct TransformBlowupBits {
    u8 : 1;
    u8 transform_type : 2;
};

SAGA_DEFINE_VUVEC_CONSTANTS()

struct TRANSFORMTYPENAME {
    char *name;
    i8 *type;
};

extern i8 Transform_Freeze;
extern i8 Transform_Plant;
TRANSFORMTYPENAME g_unk0091c614[3] = {{"Transform_Freeze", &Transform_Freeze}, {"Transform_Plant", &Transform_Plant}, {0}};
f32 Transform_LaserWidth = 0.1f;
f32 Transform_LaserSegment = 0.01f;
f32 Transform_LaserWobble = 0.1f;
// Uncompiled PC control-flow reconstruction. All indexed records require native initialized domains.
extern u8 PcMouseAxisModes[8];
extern "C" const char *PcKeyboardLayoutNames[256];
extern "C" char PcKeyboardLayoutText[512];

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 PCInputFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" {
    extern u8 PcMouseAxisModes[8];
}

extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 player_index);

extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *position);

extern "C" GAMECAMERA *GameCam;

extern "C" i32 qrand(void);

extern "C" void TorpedoHitTarget(BOLT *bolt);

void Torpedo_EndBolt(BOLT *bolt) {
    f32 judder;
    TorpedoHitTarget(bolt);
    judder = qrand() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, judder, 2, NULL);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_00503540(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_00503600(i32 angle) {
    return NuCosApprox(angle);
}

static void NuMtxRotateZInline_00503650(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

extern i8 Transform_Freeze;
extern "C" f32 FRAMETIME;
extern i8 Transform_Plant;
extern i32 Transform_LaserType;
extern f32 Transform_LaserEndWidth;

void Transform_DrawBeam(GAMEOBJECT *object, NUVEC *target) {
    NUVEC *start;
    NUVEC delta;
    f32 distance;
    i32 type;
    if (object->character_data->game_character->weapon_shoot_joints[0] != -1) {
        start = (NUVEC *)&object->player.locator_matrices[object->character_data->game_character->weapon_shoot_joints[0]].m30;
    } else {
        start = &object->collision_position;
    }
    distance = NuVecDist(target, start, &delta);
    type = ((TransformConfigBits *)object->character_data->game_character->flags_098)->transform_type;
    if (type == Transform_Freeze) {
        NuLgtLaser(Transform_LaserType, 0.02f, Transform_LaserWidth, Transform_LaserSegment, start, &delta, 0xff804000,
                   Transform_LaserWobble, distance);
        AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[157].effect, target, 18, FRAMETIME, 0, 0, NULL);
    } else if (type == Transform_Plant) {
        AddVariableShotDebrisEffectTimed5(WORLD->game_debris_sys->entries[79].effect, start, &delta, NULL, 5, FRAMETIME, 0, 0, 0, 0);
    }
}

extern i8 Transform_Freeze;

// from lb1 batman/unk_004ff120.cpp
GIZOBSTACLE *Transform_FindNearestObstacle(WORLDINFO *world, GAMEOBJECT *object, f32 *range) {
    GIZOBSTACLE *found = NULL;
    GIZOBSTACLE *item;
    NUVEC direction;
    NUVEC delta;
    NUVEC low;
    NUVEC high;
    f32 distance;
    i32 i;
    if (range == NULL) {
        return NULL;
    }
    item = world->giz_obstacle_sys->obstacles;
    NuVecRotateY(&direction, &v001, object->movement_facing_angle);
    low.x = object->collision_position.x - 2.0;
    low.y = object->collision_position.y - 2.0;
    low.z = object->collision_position.z - 2.0;
    high.x = object->collision_position.x + 2.0;
    high.y = object->collision_position.y + 2.0;
    high.z = object->collision_position.z + 2.0;
    for (i = 0; i < world->giz_obstacle_sys->count; i++) {
        if ((item->runtime_flags & 1) != 0 && (item->runtime_flags & 2) != 0 && (item->exclude_flags & 2) != 0 &&
            ((TransformConfigBits *)object->character_data->game_character->flags_098)->transform_type == Transform_Freeze &&
            item->anim_set->state != 2 && !(item->evaluated_position.x < low.x) && !(item->evaluated_position.x > high.x) &&
            !(item->evaluated_position.z < low.z) && !(item->evaluated_position.z > high.z) && !(item->evaluated_position.y < low.y) &&
            !(item->evaluated_position.y > high.y)) {
            distance = NuVecDistSqr(&item->evaluated_position, &object->collision_position, &delta);
            if (distance < *range) {
                if (delta.x * direction.x + delta.z * direction.z > 0.0) {
                    *range = distance;
                    found = item;
                }
            }
        }
        item = (GIZOBSTACLE *)((u8 *)item + 0xc8);
    }
    return found;
}

extern i32 g_unk009c48d4;

// from lb1 batman/unk_004ff120.cpp
GIZMOBLOWUP *Transform_FindNearestBlowup(WORLDINFO *world, GAMEOBJECT *object, f32 *range) {
    GIZMOBLOWUP *found = NULL;
    GIZMOBLOWUP *item;
    NUVEC direction;
    NUVEC delta;
    NUVEC low;
    NUVEC high;
    f32 distance;
    i32 i;
    if (range == NULL) {
        return NULL;
    }
    item = world->gizmo_blowups;
    NuVecRotateY(&direction, &v001, object->movement_facing_angle);
    if (item != NULL) {
        NuVecRotateY(&direction, &v001, object->movement_facing_angle);
        low.x = object->collision_position.x - 2.0;
        low.y = object->collision_position.y - 2.0;
        low.z = object->collision_position.z - 2.0;
        high.x = object->collision_position.x + 2.0;
        high.y = object->collision_position.y + 2.0;
        high.z = object->collision_position.z + 2.0;
        for (i = 0; i < world->gizmo_blowup_count; i++) {
            if ((item->status_flags & 1) == 0 && (item->status_flags & 0x800000) != 0 && (item->status_flags & 0x8000) != 0 &&
                (item->draw_flags & 0x10) != 0 &&
                (((TransformBlowupBits *)((u8 *)item + 0x11f))->transform_type == 0 ||
                 ((TransformBlowupBits *)((u8 *)item + 0x11f))->transform_type ==
                     ((TransformConfigBits *)object->character_data->game_character->flags_098)->transform_type) &&
                ((item->draw_flags & 0x20) == 0 || g_unk009c48d4 != 0) && !(item->mid_position.x < low.x) &&
                !(item->mid_position.x > high.x) && !(item->mid_position.z < low.z) && !(item->mid_position.z > high.z) &&
                !(item->mid_position.y < low.y) && !(item->mid_position.y > high.y)) {
                distance = NuVecDistSqr(&item->mid_position, &object->collision_position, &delta);
                if (distance < *range) {
                    if (delta.x * direction.x + delta.z * direction.z > 0.0) {
                        *range = distance;
                        found = item;
                    }
                }
            }
            item++;
        }
    }
    return found;
}

void Unk_InlineUser_00503650(f32 *m, i32 a) {
    NuMtxRotateZInline_00503650(m, a);
}

// from lb1 legogame/unk_004ff120.cpp
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *blowup) {
    if (!(blowup->flags & 0x80000000) && (blowup->b122 & 6)) {
        Transform_DrawTarget((blowup->b122 >> 1) & 3, 0, &blowup->mid_position, blowup->fb4 * 1.4f, 0.4f);
    }
}

extern const char *PcInputBindingKindNames[14];

extern "C" {
    extern const char *PcKeyboardLayoutNames[256];
    extern char PcKeyboardLayoutText[512];
}

inline NuKeyboardOwner::~NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_count = 0;
    rescan_timer = 0.0f;
    device_count = 0;
}

extern "C" {
    extern PC_DI_MOUSE_STATE PcMouseSamples[2];
    static i32 nu_keyboard_device_flags = 0;
    extern i8 PcMouseSampleIndex;
}

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

class InputRemapClass;

#include "nu2api/numath/nutrig.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/gizmos/object/gizobstacles.h"

struct CHARACTERMODEL_s;
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

struct TransformBlowupSize {
    u8 pad0[0x124];
    f32 radius; // 0x124
};

// from lb1 batman/unk_004ff120.cpp
void Transform_Code(WORLDINFO *world, GAMEOBJECT *object) {
    GIZMOBLOWUP *blowup;
    GIZOBSTACLE *obstacle;
    f32 range;

    if (object->player.character_context == 0x56) {
        f32 *playing = NULL;
        i32 reached = 0;
        f32 time;
        if (object->character_model->action_animations[object->player.context_animation] != NULL) {
            playing = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
            if (playing == NULL) {
                return;
            }
        }
        i32 done = 0;
        if (playing != NULL && (object->player.context_variant_flags & 0x40) == 0) {
            f32 frame = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->player.context_animation, 0);
            if (frame >= 1.0f && *playing >= frame) {
                done = 1;
            }
        }
        f64 timer = object->player.context_timer;
        if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
            object->player.context_timer = timer + FRAMETIME;
            if (object->player.context_duration <= object->player.context_timer && object->player.context_phase == 4) {
                reached = 1;
                if ((object->player.context_variant_flags & 0x40) == 0) {
                    done = 1;
                }
            }
        } else {
            object->player.context_timer = timer - FRAMETIME;
            object->player.character_context = -1;
        }
        if (object->player.context_phase == 4) {
            blowup = object->player.carried_blowup;
            object->player.glow_radius = ((TransformBlowupSize *)blowup)->radius * blowup->target_scale;
            if (done != 0) {
                object->player.context_variant_flags |= 0x40;
                NewRumble(object->player.pad->bound_pad, 0.7f, 0);
                GameCam_Judder(GameCam, 1.25f, 3, &object->player.carried_blowup->mid_position);
                GizmoBlowupBlowup(object->player.carried_blowup, 1, 8, 1, NULL, 1);
                goto retarget;
            }
        } else if (object->player.context_phase == 5) {
            obstacle = object->player.push_obstacle;
            object->player.glow_radius = obstacle->evaluated_radius * obstacle->evaluated_radius;
            GizObstacle_PlayForwards(obstacle);
            if (object->player.push_obstacle->anim_set->state == 2) {
                if ((object->player.context_variant_flags & 0x40) == 0) {
                    object->player.context_timer = 0.0f;
                    object->player.context_variant_flags |= 0x40;
                } else if (object->player.context_timer > (f64)0.03f) {
                    goto retarget;
                }
            }
        }
        if (reached == 0) {
            return;
        }
    retarget:
        range = 4.0f;
        blowup = Transform_FindNearestBlowup(world, object, &range);
        obstacle = Transform_FindNearestObstacle(world, object, &range);
        if (obstacle != NULL) {
            object->player.context_variant_flags &= ~0x40;
            object->player.context_timer = 0.0f;
            object->player.push_obstacle = obstacle;
            object->player.glow_object = obstacle;
            object->player.glow_position = obstacle->evaluated_position;
            object->player.glow_radius = obstacle->evaluated_radius * obstacle->evaluated_radius;
            return;
        }
        if (blowup != NULL) {
            object->player.context_variant_flags &= ~0x40;
            object->player.context_timer = 0.0f;
            object->player.carried_blowup = blowup;
            object->player.glow_object = blowup;
            object->player.context_phase = 4;
            object->player.glow_kind = 4;
            object->player.glow_position = blowup->mid_position;
            object->player.glow_radius = ((TransformBlowupSize *)blowup)->radius * blowup->target_scale;
            return;
        }
        object->player.context_variant_flags |= 0x40;
        object->player.character_context = -1;
        NewRumble(object->player.pad->bound_pad, 0.7f, 0);
        GameCam_Judder(GameCam, 1.25f, 3, &object->player.push_obstacle->evaluated_position);
        return;
    }
    if ((object->character_data->game_character->flags_090 & 0x1000000) == 0 || (object->flags_1fc & 0x80) == 0 ||
        object->ground_flags == 0 || ObjLandReady(object) == 0) {
        return;
    }
    range = 4.0f;
    blowup = Transform_FindNearestBlowup(world, object, &range);
    obstacle = Transform_FindNearestObstacle(world, object, &range);
    if (obstacle == NULL && blowup != NULL) {
        object->player.glow_kind = 4;
        object->player.glow_object = blowup;
        object->player.glow_position = blowup->mid_position;
        object->player.glow_radius = ((TransformBlowupSize *)blowup)->radius * blowup->target_scale;
        object->player.glow_alpha += FRAMETIME * 4.0;
        if (object->player.glow_alpha > 1.0f) {
            object->player.glow_alpha = 1.0f;
        }
        if ((object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
            object->player.context_variant_flags &= ~0x40;
            object->player.context_timer = 0.0f;
            object->player.character_context = 0x56;
            object->player.carried_blowup = blowup;
            object->player.context_animation = 0xa0;
            object->player.context_phase = 4;
            if (object->character_model->animation_configs[0xa0] != NULL &&
                (object->character_model->animation_configs[0xa0]->flags & 2) == 0) {
                object->player.context_duration = AnimDuration(object->id, 0xa0, 0.0f, 0.0f, 1);
            } else {
                object->player.context_duration = 2.0f;
            }
            if (object->player.context_duration <= 0.0f) {
                object->player.context_duration = 2.0f;
            }
            object->movement_facing_angle = NuAtan2D(object->player.carried_blowup->mid_position.x - object->collision_position.x,
                                                     object->player.carried_blowup->mid_position.z - object->collision_position.z);
        }
    } else if (obstacle != NULL) {
        object->player.glow_object = obstacle;
        object->player.glow_kind = 5;
        object->player.glow_position = obstacle->evaluated_position;
        object->player.glow_radius = obstacle->evaluated_radius * obstacle->evaluated_radius;
        object->player.glow_alpha += FRAMETIME * 4.0;
        *(u32 *)((u8 *)obstacle + 0x94) |= 1;
        if (object->player.glow_alpha > 1.0f) {
            object->player.glow_alpha = 1.0f;
        }
        if ((object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
            object->player.context_variant_flags &= ~0x40;
            object->player.push_obstacle = obstacle;
            object->player.context_timer = 0.0f;
            object->player.character_context = 0x56;
            object->player.context_animation = 0xa0;
            object->player.context_phase = 5;
            if (object->character_model->animation_configs[0xa0] != NULL &&
                (object->character_model->animation_configs[0xa0]->flags & 2) == 0) {
                object->player.context_duration = AnimDuration(object->id, 0xa0, 0.0f, 0.0f, 1);
            } else {
                object->player.context_duration = 2.0f;
            }
            if (object->player.context_duration <= 0.0f) {
                object->player.context_duration = 2.0f;
            }
        }
    } else {
        object->player.glow_alpha -= FRAMETIME;
        if (object->player.glow_alpha < 0.0f) {
            object->player.glow_alpha = 0.0f;
        }
    }
}

#include "legoapi/world/level.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "legoapi/menus/core/gamemessage.h"

extern "C" TIMER GameTimer;
extern f32 g_unk00aadfa0;

// from lb1 batman/unk_004ff120.cpp
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    NUVEC p;
    NUVEC dir;
    NUVEC scale;
    NUMTX mtx;
    f32 distance;
    f32 offset;
    f32 alpha;
    f32 old_alpha;

    NuVecSub(&dir, pos, (NUVEC *)((u8 *)pNuCam + 0x30));
    offset = NuFsqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    distance = offset;
    NuVecNorm(&dir, &dir);
    if (a < offset - 0.2f) {
        offset = a;
    } else if (offset < 0.2f) {
        offset = 0.0f;
    } else {
        offset = offset - 0.2f;
    }
    NuVecScale(&dir, &dir, offset);
    NuVecSub(&p, pos, &dir);
    if (offset == 0.0f) {
        scale.x = a;
    } else {
        scale.x = (distance - offset) / distance * a;
    }
    scale.y = scale.z = scale.x;
    if (type == Transform_Freeze) {
        if (g_unk00aadfa0 < 1.0f) {
            AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[155].effect, &p, (i32)((1.0f - g_unk00aadfa0) * 67.0),
                                              FRAMETIME, 0, 0, NULL);
        }
        if (g_unk00aadfa0 > 0.0f) {
            if (flag == 0) {
                AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[156].effect, &p, (i32)(g_unk00aadfa0 * 59.0), FRAMETIME,
                                                  0, 0, NULL);
            } else {
                AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[156].effect, &p, (i32)(g_unk00aadfa0 * 59.0), FRAMETIME,
                                                  0, 0, NULL);
                AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[157].effect, &p, (i32)(g_unk00aadfa0 * 18.0), FRAMETIME,
                                                  0, 0, NULL);
            }
        }
        if (world->game_debris_sys->entries[155].effect == -1 && world->game_debris_sys->entries[156].effect == -1 &&
            world->game_debris_sys->entries[157].effect == -1) {
            NUVEC q;
            q.x = (NuFloatRand(&GAMERAND) - 0.5) * 0.15f + pos->x;
            q.y = (NuFloatRand(&GAMERAND) - 0.5) * 0.15f + pos->y;
            q.z = (NuFloatRand(&GAMERAND) - 0.5) * 0.15f + pos->z;
            AddGameMessage("!!snow!!!", &q, 1.0f, NULL, 0.0f, 200, 200, 200, 0x87, 0.0f);
        }
    } else if (type == Transform_Plant) {
        if (g_unk00aadfa0 < 1.0f) {
            AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[158].effect, &p, (i32)((1.0f - g_unk00aadfa0) * 14.0),
                                              FRAMETIME, 0, 0, NULL);
        }
        if (g_unk00aadfa0 > 0.0f) {
            if (flag == 0) {
                AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[159].effect, &p, (i32)(g_unk00aadfa0 * 9.0), FRAMETIME, 0,
                                                  0, NULL);
            } else {
                AddVariableShotDebrisEffectTimed1(world->game_debris_sys->entries[160].effect, &p, (i32)(g_unk00aadfa0 * 17.0), FRAMETIME,
                                                  0, 0, NULL);
            }
        }
        if (world->game_debris_sys->entries[158].effect == -1 && world->game_debris_sys->entries[159].effect == -1 &&
            world->game_debris_sys->entries[160].effect == -1) {
            NUVEC q;
            q.x = (NuFloatRand(&GAMERAND) - 0.5) * 0.15f + pos->x;
            q.y = (NuFloatRand(&GAMERAND) - 0.5) * 0.15f + pos->y;
            q.z = (NuFloatRand(&GAMERAND) - 0.5) * 0.15f + pos->z;
            AddGameMessage("!!leaf!!!", &q, 1.0f, NULL, 0.0f, 0, 200, 0, 0x87, 0.0f);
        }
    } else {
        old_alpha = 1.0f - g_unk00aadfa0;
        alpha = g_unk00aadfa0;
        if (g_unk00aadfa0 < 1.0f && WORLD->level_objects[278].active) {
            NuMtxSetScale(&mtx, &scale);
            NuMtxRotateZInline_00503650((f32 *)&mtx, -(u16)(i32)(NuFmod(GameTimer.time_elapsed, 7.31f) / (f64)7.31f * 65536.0));
            NuMtxMulR(&mtx, &mtx, &GameCam->render_mtx);
            NuMtxTranslate(&mtx, &p);
            NuSpecialDrawAtAlpha(&WORLD->level_objects[278].special, &mtx, old_alpha);
            NuMtxSetScale(&mtx, &scale);
            NuMtxRotateZInline_00503650((f32 *)&mtx, -(u16)(i32)(NuFmod(GameTimer.time_elapsed, 9.875f) / (f64)9.875f * 65536.0));
            NuMtxMulR(&mtx, &mtx, &GameCam->render_mtx);
            NuMtxTranslate(&mtx, &p);
            NuSpecialDrawAtAlpha(&WORLD->level_objects[278].special, &mtx, old_alpha);
        }
        if (g_unk00aadfa0 > 0.0f) {
            if (WORLD->level_objects[276].active) {
                NuMtxSetScale(&mtx, &scale);
                NuMtxRotateZInline_00503650((f32 *)&mtx, -(u16)(i32)(NuFmod(GameTimer.time_elapsed, 7.31f) / (f64)7.31f * 65536.0));
                NuMtxMulR(&mtx, &mtx, &GameCam->render_mtx);
                NuMtxTranslate(&mtx, &p);
                NuSpecialDrawAtAlpha(&WORLD->level_objects[276].special, &mtx, alpha);
            }
            if (WORLD->level_objects[277].active) {
                NuMtxSetScale(&mtx, &scale);
                NuMtxRotateZInline_00503650((f32 *)&mtx, -(u16)(i32)(NuFmod(GameTimer.time_elapsed, 9.875f) / (f64)9.875f * 65536.0));
                NuMtxMulR(&mtx, &mtx, &GameCam->render_mtx);
                NuMtxTranslate(&mtx, &p);
                NuSpecialDrawAtAlpha(&WORLD->level_objects[277].special, &mtx, alpha);
            }
        }
    }
}
