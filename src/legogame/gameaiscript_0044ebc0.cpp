// legogame/gameaiscript_0044ebc0.cpp: ported from saga-pc (tools/mapping/port.py).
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

struct AISYS_s;

struct AISYS_s;

extern "C" i32 Action_ClearTakeOverTarget(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                          i32 first_time, f32 elapsed) {
    GAMEOBJECT *object;
    GAMEOBJECT *target;
    if (first_time) {
        object = packet->owner->objptr;
        if (object != NULL) {
            target = object->takeover_target;
            if (target != NULL) {
                object->takeover_target = NULL;
                target->takeover_target = NULL;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_Respawnable(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                  f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (param_5 != 0) {
        object->portal_flags = (object->portal_flags & ~APIOBJECT_RESPAWN_AT_ORIGIN) | APIOBJECT_RESPAWNABLE;
        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], "origin") == 0) {
                object->portal_flags |= APIOBJECT_RESPAWN_AT_ORIGIN;
            } else if (NuStrICmp(params[index], (char *)AIScriptFalse) == 0) {
                object->portal_flags &= ~APIOBJECT_RESPAWNABLE;
            }
        }
    }
    return 1;
}

i32 Action_SetAIOverrideControl(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                f32 elapsed) {
    i32 index;
    APIOBJECT *object;
    i32 enabled;
    char *value;
    GAMEOBJECT *character;

    object = NULL;
    enabled = 1;
    if (first_time) {
        if (packet != NULL && packet->owner != NULL) {
            object = (APIOBJECT *)packet->owner;
        }
        for (index = 0; index < param_count; ++index) {
            value = NuStrIStr(params[index], "character");
            if (value != NULL) {
                if (GetNamedGameObjectCallback != NULL) {
                    object = GetNamedGameObjectCallback(system, value + 10);
                }
            } else if (NuStrICmp("FALSE", params[index]) == 0) {
                enabled = 0;
            }
        }
        processor->action_data_3 = object;
    }
    object = (APIOBJECT *)processor->action_data_3;
    if (object != NULL) {
        if (enabled) {
            character = object->owner;
            if (character != NULL) {
                {
                    character->invulnerable_timer = 0.0f;
                    character->death_timer = 0;
                    if (character->dead != 0) {
                        character->dead = 0;
                        character->current_hp = character->max_hitpoints;
                        character->player.shield_hitpoints = character->character_data->game_character->shield_hitpoints;
                        character->player.saved_hitpoints = 4;
                    }
                }
                if (character->player.takeover_source != NULL) {
                    character->player.takeover_source->invulnerable_timer = 0.0f;
                    character->player.takeover_source->death_timer = 0;
                    if (character->player.takeover_source->dead != 0) {
                        character->player.takeover_source->dead = 0;
                        character->player.takeover_source->current_hp = character->player.takeover_source->max_hitpoints;
                        character->player.takeover_source->player.shield_hitpoints =
                            character->player.takeover_source->character_data->game_character->shield_hitpoints;
                        character->player.takeover_source->player.saved_hitpoints = 4;
                    }
                }
            }
        }
        object->flags_low = (object->flags_low & ~0x100u) | ((enabled & 1) << 8);
    }
    return 1;
}

extern "C" i32 Action_SetLastSafePathPos(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed) {
    i32 index;
    APIOBJECT *object;
    char *value;
    object = NULL;
    if (first_time != 0) {
        if (packet != NULL && packet->owner != NULL) {
            object = (APIOBJECT *)packet->owner;
        }
        for (index = 0; index < param_count; ++index) {
            value = NuStrIStr(params[index], "character");
            if (value != NULL) {
                if (GetNamedGameObjectCallback != NULL) {
                    object = GetNamedGameObjectCallback(system, value + 10);
                }
            } else {
                NuStrICmp("FALSE", params[index]);
            }
        }
        if (object != NULL) {
            object->respawn_position = object->position;
            object->last_safe_position = object->position;
        }
    }
    return 1;
}
