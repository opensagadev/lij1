// legogame/gameaiscript_004668b0.cpp: ported from saga-pc (tools/mapping/port.py).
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

extern "C" i32 Action_SetLayer(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first_time,
                               f32 delta_time) {
    GAMEOBJECT *object = NULL;
    APIOBJECT *api_object;
    i32 index;
    i32 layer;
    char *value;
    u32 set_layers = 0;
    u32 clear_layers = 0;
    if (first_time == 0) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            if (GetNamedGameObjectCallback != NULL) {
                api_object = GetNamedGameObjectCallback(system, value + 10);
                object = api_object != NULL ? api_object->owner : NULL;
            } else {
                object = NULL;
            }
            continue;
        }
        value = NuStrIStr(params[index], "set_layer=");
        if (value != NULL) {
            layer = (i32)AIParamToFloat(process, value + 10);
            if (layer >= 1 && layer <= 32) {
                set_layers |= 1u << (layer - 1);
            }
            continue;
        }
        value = NuStrIStr(params[index], "clear_layer=");
        if (value != NULL) {
            layer = (i32)AIParamToFloat(process, value + 12);
            if (layer >= 1 && layer <= 32) {
                clear_layers |= 1u << (layer - 1);
            }
        }
    }
    if (object != NULL) {
        object->extra_layer_mask = (object->extra_layer_mask | set_layers) & ~clear_layers;
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CreateRider(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                  f32 dt) {
    NUVEC pos;
    i32 type = -1;
    i32 takeover_type = -1;
    GAMEOBJECT *obj = NULL;
    char *script = "default";
    char *takeover_script = "default";
    i32 set = 0;
    i32 keep = 0;
    AILOCATOR *locator = NULL;
    AILOCATOR *locator_after = NULL;
    u16 angle = 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        obj = packet->owner->objptr;
    }
    if (first_time) {
        for (i32 i = 0; i < param_count; i++) {
            char *value;
            if ((value = NuStrIStr(params[i], "setlocator_afterspawn")) != NULL) {
                locator_after = AIPathFindLocator(sys, value + 22);
            } else if ((value = NuStrIStr(params[i], "locator")) != NULL) {
                locator = AIPathFindLocator(sys, value + 8);
            } else if (NuStrIStr(params[i], "keepLastTakeOver") != NULL) {
                keep = 1;
            } else if ((value = NuStrIStr(params[i], "TakeOverType")) != NULL) {
                if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                    takeover_type = LevelCharacterTypeIDFn(value + 13);
                    if (takeover_type != 0xff) {
                        takeover_type = LevelCharacterGlobalIDFn(takeover_type);
                    }
                }
            } else if ((value = NuStrIStr(params[i], "TakeOverScript")) != NULL) {
                takeover_script = value + 15;
            } else if ((value = NuStrIStr(params[i], "type")) != NULL) {
                if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                    type = LevelCharacterTypeIDFn(value + 5);
                    if (type != 0xff) {
                        type = LevelCharacterGlobalIDFn(type);
                    }
                }
            } else if ((value = NuStrIStr(params[i], "script")) != NULL) {
                script = value + 7;
            } else if ((value = NuStrIStr(params[i], "addtoset")) != NULL) {
                set = (i32)AIParamToFloat(process, value + 9);
            }
        }
    }
    if (locator != NULL) {
        pos = *(NUVEC *)((u8 *)locator + 0x10);
        angle = *(u16 *)((u8 *)locator + 0x1c);
    } else {
        if (packet != NULL && packet->owner != NULL) {
            pos = packet->owner->position;
        }
    }
    if (takeover_type != -1) {
        obj = AddDynamicCreature(takeover_type, &pos, angle, takeover_script, NULL, NULL, 0, NULL, NULL, 0, 0, NULL);
        if (obj != NULL) {
            if (locator_after != NULL) {
                obj->ai_packet.script_processor.locator = locator_after;
            } else if (locator != NULL) {
                obj->ai_packet.script_processor.locator = locator;
            }
        }
    }
    if (type != -1 && obj != NULL && obj->player.takeover_source == NULL) {
        GAMEOBJECT *rider = AddDynamicCreature(type, &obj->collision_position, 0, script, NULL, NULL, 0, NULL, NULL, 0, set, NULL);
        if (rider != NULL) {
            if (locator_after != NULL) {
                rider->ai_packet.script_processor.locator = locator_after;
            } else if (locator != NULL) {
                rider->ai_packet.script_processor.locator = locator;
            }
            if (keep == 1) {
                rider->flags_1044 |= 8;
            }
            TakeOverGameObject(rider, obj, 0, 1);
        }
    }
    return 1;
}

// from saga-pc src/legogame/gameaiscript.cpp
extern "C" i32 Action_ThrowDetonator(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 elapsed) {
    GAMEOBJECT *object;
    CHARACTER_MODEL_LAYERS *model;
    if (packet == NULL || packet->owner == NULL) {
        return 1;
    }
    object = ((APIOBJECT *)packet->owner)->owner;
    object->player.character_context = CHARACTER_CONTEXT_THROW_DETONATOR;
    if (object->player.jump_variant_state == 1) {
        object->player.context_animation = ACTION_THROW3;
    } else if ((object->player.flags_e20 & APIOBJECT_WEAPON_OUT) != 0) {
        object->player.context_animation = ACTION_THROW2;
    } else {
        object->player.context_animation = ACTION_THROW;
    }
    model = object->character_model;
    if (model->model_data_b[object->player.context_animation] == NULL) {
        object->player.context_animation = ACTION_THROW;
    }
    object->player.context_variant_flags &= ~APIOBJECT_CONTEXT_EVENT_DONE;
    if (model->model_data_b[object->player.context_animation] != NULL) {
        object->player.context_timer = AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 1);
    } else {
        object->player.context_timer = 1.0f;
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_UseTimeBasedUpdate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                         f32 time) {
    i32 enabled = 0;
    if (packet != NULL && packet->owner != NULL) {
        GAMEOBJECT *obj = packet->owner->objptr;
        if (flags) {
            i32 i;
            for (i = 0; i < argc; i++) {
                if (NuStrICmp(args[i], "TRUE") == 0) {
                    enabled = 1;
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    enabled = 0;
                }
            }
        }
        obj->no_time_based_update = enabled == 0;
    }
    return 1;
}

extern "C" i32 Action_WalkBackwards(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6) {
    i32 index;
    APIOBJECT *opponent;
    GAMEOBJECT *owner;
    if (packet == NULL) {
        return 1;
    }
    if (param_5 != 0) {
        packet->movement_instruction_parameter = 1.0f;
        for (index = 0; index < param_4; ++index) {
            if (AIActionParseSpeedFn == NULL || AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) == 0) {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
            }
        }
    }

    opponent = packet->opponent;
    if (opponent != NULL && opponent->ai != NULL) {
        owner = packet->owner->objptr;
        AIMoveInstruction(packet, &opponent->ai->last_path_position, opponent->ai->mover_height, &opponent->ai->path_info, AIMOVE_RETREAT,
                          packet->movement_instruction_parameter);
        owner->flags_ef0 |= APIOBJECT_WALK_BACKWARDS;
        owner->ai_packet.goal_speed_mode = 1;
    }
    return 0;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_AddScriptProcessor(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                         i32 first_time, f32 elapsed) {
    i32 set = 0;
    char *script_name = NULL;
    char *name = NULL;
    AILOCATORSET *locator_set = NULL;
    AILOCATOR *locator = NULL;
    AIAREA *area = NULL;
    struct nugspline_s *spline = NULL;
    i32 override_count = 0;
    char override_names[4][32];
    f32 override_values[4];
    i32 index;
    i32 slot;
    char *value;
    char *separator;
    AISCRIPTPROCESS *created;
    if (first_time != 0) {
        for (index = 0; index < count; ++index) {
            if ((value = NuStrIStr(params[index], "script=")) != NULL) {
                value += 7;
                if (AIScriptFind(WORLD->ai_sys, value, 0, 1, 1) != NULL) {
                    script_name = value;
                }
            } else if ((value = NuStrIStr(params[index], "name=")) != NULL) {
                name = value + 5;
            } else if ((value = NuStrIStr(params[index], "area=")) != NULL) {
                area = AISysFindArea(system, value + 5);
            } else if ((value = NuStrIStr(params[index], "locator_set=")) != NULL) {
                locator_set = AIPathFindLocatorSet(system, value + 12);
            } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
                locator = AIPathFindLocator(system, value + 8);
            } else if ((value = NuStrIStr(params[index], "set=")) != NULL) {
                set = (i32)AIParamToFloat(processor, value + 4);
                if (set < 0 || set > 16) {
                    set = 0;
                }
            } else if ((value = NuStrIStr(params[index], "spline=")) != NULL) {
                spline = NuSplineFind(WORLD->current_gscn, value + 7);
            } else if ((value = NuStrIStr(params[index], "param")) != NULL) {
                if (override_count < 4) {
                    NuStrNCpy(override_names[override_count], value + 6, sizeof(override_names[override_count]));
                    separator = NuStrIStr(override_names[override_count], "=");
                    if (separator != NULL) {
                        override_values[override_count] = AIParamToFloat(processor, separator + 1);
                        *separator = '\0';
                        ++override_count;
                    }
                }
            }
        }
        if (script_name != NULL && WORLD->script_processor_count < 32) {
            created = &WORLD->script_processors[WORLD->script_processor_count].processor;
            AIScriptProcessorInit(system, NULL, created, NULL, script_name, NULL, 0, NULL, NULL);
            created->locator_set = locator_set;
            created->locator = locator;
            created->trigger_area = area;
            created->creature_set = (u8)set;
            created->myspline = spline;
            if (name != NULL) {
                NuStrCpy(WORLD->script_processors[WORLD->script_processor_count].name, name);
            }
            LevelScriptReStoreProgress(WORLD, &WORLD->script_processors[WORLD->script_processor_count]);
            if (override_count != 0 && created->script != NULL) {
                for (index = 0; index < override_count; ++index) {
                    for (slot = 0; slot < 4; ++slot) {
                        if (NuStrICmp(override_names[index], created->script->params[slot].name) == 0) {
                            created->params[slot] = override_values[index];
                            break;
                        }
                    }
                }
            }
            ++WORLD->script_processor_count;
            GizmoSysAddGizmos(WORLD->gizmo_sys, WORLD->giz_flow, WORLD);
        }
    }
    return 1;
}
