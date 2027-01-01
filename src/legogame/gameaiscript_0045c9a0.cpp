// legogame/gameaiscript_0045c9a0.cpp: ported from saga-pc (tools/mapping/port.py).
#define _CRT_SECURE_NO_DEPRECATE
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

struct AISYS_s;

struct AISYS_s;

i32 Action_SetPath(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5, f32 param_6) {
    AIPATHSYS *path_system;
    GAMEOBJECT *object;
    AIPATH *path;
    char *value;
    APIOBJECT *named;
    i32 index;
    i32 path_index;

    path = NULL;
    object = NULL;
    if (param_5 != 0 && sys != NULL && sys->path_sys != NULL) {
        path_system = sys->path_sys;
        if (packet != NULL && packet->owner != NULL) {
            object = packet->owner->objptr;
        }
        if (param_4 != 0) {
            for (index = 0; index < param_4; ++index) {
                value = NuStrIStr(params[index], "character=");
                if (value != NULL) {
                    named = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(sys, value + 10) : NULL;
                    object = named != NULL ? named->owner : NULL;
                } else if (NuStrIStr(params[index], "path=LevelPath") != NULL) {
                    path = sys->path_sys->active_path;
                } else if ((value = NuStrIStr(params[index], "path")) != NULL) {
                    value += 5;
                    for (path_index = 0; path_index < path_system->path_count; ++path_index) {
                        if (NuStrICmp(path_system->paths[path_index]->name, value) == 0) {
                            path = path_system->paths[path_index];
                            break;
                        }
                    }
                }
            }
        }
        if (object != NULL && path != NULL) {
            AISysCharacterSetPath(&object->ai_packet, path);
            AISysGetCharacterPathPos(WORLD->ai_sys, (APIOBJECT *)object, &object->ai_packet, 0xff, 1);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_GoToLevelPath(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0) {
        return 1;
    }
    if (flags != 0) {
        if (sys != 0 && packet->path_info.path != 0 && packet->path_info.connection != 0) {
            AIPATH *active = sys->path_sys->active_path;
            if (packet->path_info.path != active) {
                AISysCharacterSetPath(packet, active);
                AISysGetCharacterPathPos(WORLD->ai_sys, (APIOBJECT *)packet->owner, packet, 0xff, 1);
            }
            return 1;
        }
    } else {
        AIPATHNODE *node = (AIPATHNODE *)process->action_data_3;
        if (node != 0) {
            NUVEC d;
            f32 dist = NuVecXZDistSqr(&packet->owner->position, &node->position, &d);
            if (dist < node->radius_squared) {
                memset(&packet->path_info.path, 0, 0x1c);
                AISysCharacterSetPath(packet, sys->path_sys->active_path);
                if ((node->runtime_flags & 1) != 0) {
                    AISysCharacterSetPathCnx(packet, &packet->owner->position, &packet->path_info.path->connections[node->path_flags], 0);
                }
                return 1;
            }
            AIMoveInstruction(packet, &node->position, 0.0f, &process->path_info, 1, packet->movement_instruction_parameter);
        }
    }
    return 0;
}

i32 Action_MoveAwayFromLastAttacker(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                    i32 first_time, f32 elapsed) {
    i32 index;
    GAMEOBJECT *object;

    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;

    if (first_time != 0) {
        for (index = 0; index < param_count; ++index) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[index], "face") == 0) {
                processor->action_data_1 = 1;
            } else {
                packet->movement_instruction_parameter = AIParamToFloat(processor, params[index]);
            }
        }
    }

    if (object != NULL && object->last_attacker != NULL) {
        AIMoveInstruction(packet, &object->last_attacker->ai_packet.last_path_position, object->last_attacker->ai_packet.mover_height,
                          &object->last_attacker->ai_packet.path_info, AIMOVE_RETREAT, packet->movement_instruction_parameter);
        if (processor->action_data_1 != 0) {
            packet->movement_look_target = &object->last_attacker->position;
        }
    }
    return 0;
}
