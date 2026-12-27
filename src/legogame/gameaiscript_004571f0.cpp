// legogame/gameaiscript_004571f0.cpp: ported from saga-pc (tools/mapping/port.py).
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
NUGSPLINE *script_spline_selected = 0;
const f64 MoveSplineRunSpeedSentinel = 1000000000.0;

/* The SDK's inline NuFabs: the float with its sign bit cleared. */
static f32 GameaiscriptFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

struct AISYS_s;

struct AISYS_s;

extern "C" i32 Action_Launch(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                             f32 elapsed) {
    if (first_time != 0 && packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        StartLaunch(packet->owner->objptr);
    }
    return 1;
}

extern "C" i32 Action_SelectRandomSpline(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed) {
    i32 index;
    NUGSPLINE *splines[32];
    NUGSPLINE *unused_splines[32];
    i32 count = 0;
    i32 unused = 0;
    char *value;
    NUGSPLINE *spline;
    GAMEOBJECT *object;
    i32 unused_count = 0;
    if (first_time) {
        script_spline_selected = NULL;
        for (index = 0; index < param_count; ++index) {
            value = NuStrIStr(params[index], "splines=");
            if (value != NULL) {
                count += NuSplineFindAllBeg(WORLD->current_gscn, value + 8, &splines[count], 32 - count);
            } else if ((value = NuStrIStr(params[index], "spline=")) != NULL) {
                spline = NuSplineFind(WORLD->current_gscn, value + 7);
                if (spline != NULL && count < 32) {
                    splines[count++] = spline;
                }
            } else if (NuStrIStr(params[index], "unused") != NULL) {
                unused = 1;
            }
        }
        if (count != 0) {
            if (unused) {
                object = Obj;
                for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
                    if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) &&
                        object->dead == 0 && object->movement_spline_position.spline != NULL) {
                        object->movement_spline_position.spline->length |= 0x8000;
                    }
                }
                for (index = 0; index < count; ++index) {
                    if (!(splines[index]->length & 0x8000)) {
                        unused_splines[unused_count++] = splines[index];
                    }
                }
                object = Obj;
                for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
                    if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) &&
                        object->dead == 0 && object->movement_spline_position.spline != NULL) {
                        object->movement_spline_position.spline->length &= 0x7fff;
                    }
                }
                if (unused_count != 0) {
                    script_spline_selected = unused_splines[qrand() / (0xffff / unused_count + 1)];
                }
            } else {
                script_spline_selected = splines[qrand() / (0xffff / count + 1)];
            }
        }
    }
    return 1;
}

i32 Action_SetCurrentSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                           f32 elapsed) {
    i32 i;
    GAMEOBJECT *object;
    i32 speed_mode;
    f32 speed;
    char *value;
    APIOBJECT *named;

    speed = 0.0f;
    speed_mode = -1;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (!first_time) {
        return 1;
    }
    for (i = 0; i < num_params; i++) {
        value = NuStrIStr(params[i], "character=");
        if (value != NULL) {
            named = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(sys, value + 10) : NULL;
            object = named != NULL ? named->owner : NULL;
        } else if (NuStrICmp("speed=TIPTOE", params[i]) == 0) {
            speed_mode = 2;
        } else if (NuStrICmp("speed=WALK", params[i]) == 0) {
            speed_mode = 1;
        } else if (NuStrICmp("speed=RUN", params[i]) == 0) {
            speed_mode = 0;
        } else {
            speed = AIParamToFloat(processor, params[i]);
        }
    }
    if (object != NULL) {
        if (speed_mode == 2) {
            speed = object->character_data->game_character->tiptoe_speed;
        } else if (speed_mode == 1) {
            speed = object->character_data->game_character->walk_speed;
        } else if (speed_mode == 0) {
            speed = object->character_data->game_character->run_speed;
            object->player.speed_boost = 1.0f;
        }
        object->velocity.x = 0.0f;
        object->velocity.y = 0.0f;
        object->velocity.z = speed;
        NuVecRotateY(&object->velocity, &object->velocity, object->facing_angle);
    }
    return 1;
}

extern "C" i32 Action_SetRunSpeed(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                  i32 first_time, f32 elapsed) {
    GAMEOBJECT *object;
    i32 i;
    char *value;
    f32 multiplier = 1.0f;
    f32 maximum = 1000000000.0f;
    f32 speed;
    i32 multiply = 0;
    f32 minimum = 0.0f;

    if (packet == NULL || packet->owner == NULL || ((APIOBJECT *)packet->owner)->owner == NULL) {
        return 1;
    }
    object = ((APIOBJECT *)packet->owner)->owner;
    if (first_time) {
        speed = 1000000000.0f;
        if (num_params != 0) {
            for (i = 0; i < num_params; i++) {
                value = NuStrIStr(params[i], "multiply=");
                if (value != NULL) {
                    multiplier = AIParamToFloat(processor, value + 9);
                    multiply = 1;
                } else if (NuStrICmp(params[i], "max=default") == 0) {
                    maximum = object->character_data->game_character->run_speed;
                } else if (NuStrICmp(params[i], "default") == 0) {
                    speed = object->character_data->game_character->run_speed;
                } else if (NuStrICmp(params[i], "clear") == 0) {
                } else if ((value = NuStrIStr(params[i], "max=")) != NULL) {
                    maximum = AIParamToFloat(processor, value + 4);
                } else if ((value = NuStrIStr(params[i], "min=")) != NULL) {
                    minimum = AIParamToFloat(processor, value + 4);
                } else if ((value = NuStrIStr(params[i], "seek=")) != NULL) {
                    processor->action_data_4 = AIParamToFloat(processor, value + 5);
                } else if (NuStrIStr(params[i], "player_run_speed") != NULL) {
                    speed = player->character_data->game_character->run_speed;
                } else {
                    speed = AIParamToFloat(processor, params[i]);
                }
            }
        }
        minimum = GameaiscriptFabs(minimum);
        maximum = GameaiscriptFabs(maximum);
        if (processor->action_data_4 == 0.0f) {
            if (multiply) {
                if (object->run_speed_override == MoveSplineRunSpeedSentinel) {
                    object->run_speed_override = object->character_data->game_character->run_speed;
                }
                object->run_speed_override = multiplier * object->run_speed_override;
                if (object->run_speed_override < 0.0f) {
                    if (object->run_speed_override < -maximum) {
                        object->run_speed_override = -maximum;
                    } else if (maximum > minimum && object->run_speed_override > -minimum) {
                        object->run_speed_override = -minimum;
                    }
                } else {
                    if (object->run_speed_override > maximum) {
                        object->run_speed_override = maximum;
                    } else if (maximum > minimum && object->run_speed_override < minimum) {
                        object->run_speed_override = minimum;
                    }
                }
            } else {
                object->run_speed_override = speed;
            }
            return 1;
        }
        if (multiply) {
            if (object->run_speed_override == MoveSplineRunSpeedSentinel) {
                processor->action_data_5 = object->character_data->game_character->run_speed;
            }
            processor->action_data_5 *= multiplier;
            if (processor->action_data_5 < 0.0f) {
                if (processor->action_data_5 < -maximum) {
                    processor->action_data_5 = -maximum;
                } else if (maximum > minimum && processor->action_data_5 > -minimum) {
                    processor->action_data_5 = -minimum;
                }
            } else {
                if (processor->action_data_5 > maximum) {
                    processor->action_data_5 = maximum;
                } else if (maximum > minimum && processor->action_data_5 < minimum) {
                    processor->action_data_5 = minimum;
                }
            }
        } else {
            processor->action_data_5 = speed;
        }
    }
    if (processor->action_data_4 > 0.0f && object->run_speed_override < MoveSplineRunSpeedSentinel) {
        object->run_speed_override = SeekValF(object->run_speed_override, processor->action_data_5, processor->action_data_4);
        if (GameaiscriptFabs(object->run_speed_override - processor->action_data_5) < 0.01f) {
            object->run_speed_override = processor->action_data_5;
            return 1;
        }
        return 0;
    }
    return 1;
}

extern "C" i32 Action_SetWalkSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                                   f32 elapsed) {
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (first_time) {
        object->walk_speed_override = 1000000000.0f;
        if (num_params != 0 && NuStrICmp(params[0], "default") != 0) {
            object->walk_speed_override = AIParamToFloat(processor, params[0]);
        }
    }
    return 1;
}

extern "C" i32 Action_SetShieldHitPoints(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed) {
    i32 index;
    APIOBJECT *lookup;
    GAMEOBJECT *object;
    i32 hit_points;
    char *value;

    object = NULL;
    hit_points = -1;
    if (first_time == 0) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < param_count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            lookup = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
            object = lookup != NULL ? lookup->owner : NULL;
        } else {
            hit_points = (i32)(AIParamToFloat(processor, params[index]));
        }
    }
    if (object != NULL) {
        if (hit_points == -1) {
            hit_points = object->character_data->game_character->shield_hitpoints;
        }
        object->player.shield_hitpoints = (u8)(hit_points);
    }
    return 1;
}

extern "C" i32 Action_SetMessage(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *unused2, char **params, i32 count, i32 first_time,
                                 f32 unused6) {
    char *name = NULL;
    i32 operation = 0;
    f32 amount = 0.0f;
    i32 index;
    char *value;
    GIZAIMESSAGE *message;
    if (first_time != 0 && gizaimessagesys != NULL && count > 0) {
        for (index = 0; index < count; ++index) {
            value = NuStrIStr(params[index], "name=");
            if (value != NULL) {
                name = value + 5;
            } else if ((value = NuStrIStr(params[index], "value=")) != NULL) {
                amount = AIParamToFloat(processor, value + 6);
            } else if ((value = NuStrIStr(params[index], "increment=")) != NULL) {
                amount = AIParamToFloat(processor, value + 10);
                operation = 1;
            } else if ((value = NuStrIStr(params[index], "decrement=")) != NULL) {
                amount = AIParamToFloat(processor, value + 10);
                operation = -1;
            }
        }
        if (name != NULL) {
            message = CheckGizAIMessage(gizaimessagesys, name, NULL);
            if (message != NULL) {
                switch (operation) {
                    case -1:
                        message->value -= amount;
                        break;
                    case 0:
                        message->value = amount;
                        break;
                    case 1:
                        message->value = message->value + amount;
                        break;
                }
            }
        }
    }
    return 1;
}
