// legogame/gameaiscript_00452ce0.cpp: ported from saga-pc (tools/mapping/port.py).
#define _CRT_SECURE_NO_DEPRECATE // NOLINT(readability-identifier-naming): VC8 CRT selector.
#include "gameapi/ai/aisys/gameaiscript.h"
#include "gameapi/part.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/starwars_gameai.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/cutscenes/cutscenes.h"
#include "legoapi/cutscenes/gcutscn.h"
#include "legoapi/cutscenes/minicamcut.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizflow.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmo/object/takeoverobjects.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nulist.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/actions/character/speederchase.h"
#include "legoapi/world/levels/episodeIII.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

static GAMEOBJECT *GetNamedGameObject(void *sys, char *name) {
    APIOBJECT *result;
    if (GetNamedGameObjectCallback != NULL) {
        result = GetNamedGameObjectCallback(sys, name);
        if (result != NULL) {
            return result->owner;
        }
    }
    return NULL;
}

struct AISYS_s;

struct AISYS_s;

i32 Action_SnapToOrigin(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5, f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    i32 check_terrain;
    char *value;
    AICREATURE *creature;

    object = NULL;
    check_terrain = 1;
    if (param_5 == 0) {
        return 1;
    }

    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < param_4; ++index) {
        value = NuStrIStr(params[index], "character");
        if (value != NULL) {
            object = GetNamedGameObject(sys, value + 10);
        } else if (NuStrIStr(params[index], "dont_check_terrain") != NULL) {
            check_terrain = 0;
        }
    }

    if (object == NULL || !object->creature || object->ai_packet.creature_index == AIPACKET_NO_CREATURE) {
        return 1;
    }

    creature = &sys->creatures[object->ai_packet.creature_index];
    object->position = creature->position;
    object->movement_angle = (u16)creature->y_rotation;
    object->facing_angle = (u16)creature->y_rotation;
    object->movement_facing_angle = (u16)creature->y_rotation;
    object->ai_packet.path_info.flags_word &= ~1u;
    object->collision_position = object->position;
    object->initial_position = object->position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->respawn_position = object->position;
    object->last_safe_position = object->position;
    object->ai_update_position = object->position;
    object->velocity = v000;
    InitSurfaceInfo(object);
    if (check_terrain != 0) {
        SetObjOnSurface(object, 0);
    }
    return 1;
}

i32 Action_SnapToSockPosition(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                              f32 elapsed) {
    GAMEOBJECT *object = NULL;
    SOCKPOSITION sock_position;
    NUVEC offset = {0.0f, 0.0f, 0.0f};
    NUVEC ring_offset;
    f32 distance = 0.0f;
    i32 party = 0;
    i32 from_end = 0;
    i32 sock_index = 0;
    i32 index;
    i32 spread;
    i32 random_angle;
    i32 heading;
    f64 weighted_term;
    f32 base_dx;
    f32 base_dy;
    f32 dx;
    f32 dy;
    char *value;

    if (first_time != 0) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }
        for (index = 0; index < count; ++index) {
            if (NuStrIStr(params[index], "player1") != NULL || NuStrIStr(params[index], "player") != NULL) {
                object = player;
            } else if (NuStrIStr(params[index], "player2") != NULL) {
                object = player2;
            } else if (NuStrIStr(params[index], "party") != NULL) {
                party = 1;
            } else if ((value = NuStrIStr(params[index], "roty")) != NULL) {
                AIParamToFloat(processor, value + 5);
            } else if ((value = NuStrIStr(params[index], "distance_from_end")) != NULL) {
                distance = AIParamToFloat(processor, value + 18);
                from_end = 1;
            } else if ((value = NuStrIStr(params[index], "distance")) != NULL) {
                distance = AIParamToFloat(processor, value + 9);
            } else if ((value = NuStrIStr(params[index], "sock")) != NULL) {
                sock_index = (i32)AIParamToFloat(processor, value + 5);
            } else if ((value = NuStrIStr(params[index], "dx")) != NULL) {
                AIParamToFloat(processor, value + 3);
            } else if ((value = NuStrIStr(params[index], "dy")) != NULL) {
                AIParamToFloat(processor, value + 3);
            }
        }
        if (from_end != 0) {
            sock_position.sock_index = -1;
            if (WORLD->sock_sys != NULL && (u32)sock_index <= 31u) {
                SetSockPostion(WORLD->sock_sys, &sock_position, sock_index, WORLD->sock_sys->socks[sock_index].length - 1, 1.0f);
            }
            if (sock_position.sock_index == -1) {
                return 1;
            }
        } else {
            SetSockPostion(WORLD->sock_sys, &sock_position, sock_index, 0, 0.0f);
            if (sock_position.sock_index == -1) {
                return 1;
            }
        }
        MoveSockPosition(WORLD->sock_sys, &sock_position, distance, &sock_position);
        weighted_term = (1.0 - (f64)NuRandFloat()) * ActionSnapWeightedRandomZero;
        base_dx = NuRandFloat() * ActionSnapWeightedRandomZero + weighted_term;
        weighted_term = (1.0 - (f64)NuRandFloat()) * ActionSnapWeightedRandomZero;
        base_dy = NuRandFloat() * ActionSnapWeightedRandomZero + weighted_term;
        heading = sock_position.heading;
        random_angle = NuRand(NULL) % 65536;
        for (index = 0, spread = 0; index < 8; ++index, spread += 65536) {
            if (party != 0) {
                object = Player[index];
            }
            if (object != NULL && (object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0 &&
                (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) != 0) {
                dx = base_dx;
                dy = base_dy;
                if (index > 1) {
                    ring_offset.x = 1.0f;
                    ring_offset.y = 0.0f;
                    ring_offset.z = 0.0f;
                    NuVecRotateZ(&ring_offset, &ring_offset, NuAngAdd(random_angle, spread / 3));
                    dx = ring_offset.x + base_dx;
                    dy = ring_offset.y + base_dy;
                }
                if (dx != 0.0f || dy != 0.0f) {
                    offset.x = dx;
                    offset.y = dy;
                    offset.z = 0.0f;
                    NuVecRotateX(&offset, &offset, sock_position.midpoint_pitch);
                    NuVecRotateY(&offset, &offset, NuAngAdd(heading, 0x8000));
                } else {
                    offset.x = offset.y = offset.z = 0.0f;
                }
                NuVecAdd(&offset, &offset, &sock_position.midpoint);
                object->position = offset;
                object->movement_angle = heading;
                object->facing_angle = heading;
                object->movement_facing_angle = heading;
                object->collision_position = object->position;
                object->initial_position = object->position;
                plr_lastpos = object->collision_position;
                object->start_position = object->collision_position;
                object->respawn_position = object->position;
                object->last_safe_position = object->position;
                object->ai_update_position = object->position;
                object->velocity = v000;
                InitSurfaceInfo(object);
                SetObjOnSurface(object, 0);
            }
            if (party == 0) {
                break;
            }
        }
    }
    return 1;
}
