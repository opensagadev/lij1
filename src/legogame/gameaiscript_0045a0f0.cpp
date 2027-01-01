// legogame/gameaiscript_0045a0f0.cpp: ported from saga-pc (tools/mapping/port.py).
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

typedef union AI_ACTION_FLAGS_EF4 { // size 0x4
    u32 word;

    struct {                   // size 0x4
        u32 unused0 : 25;      // 0x0:0
        u32 no_idle_speed : 1; // 0x0:25
        u32 unused26 : 6;      // 0x0:26
    } bits;
} AI_ACTION_FLAGS_EF4;

extern const f64 MoveSplineRunSpeedSentinel;

struct AISYS_s;

struct AISYS_s;

extern "C" i32 Action_SetHoverPhase(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if ((object->character_data->game_character)->hover_fall_mode != 2) {
        return 1;
    }

    if (param_5 != 0) {
        processor->action_data_1 = 1;
        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], "FALSE") == 0) {
                processor->action_data_1 = 0;
            }
        }
    }

    if (processor->action_data_1 != 0) {
        if (object->player.jump_variant_state != 1) {
            object->player.pad->buttons_pressed |= GAMEPAD_JUMP;
            return 0;
        }
    } else if (object->player.jump_variant_state == 1) {
        object->player.pad->buttons_pressed |= GAMEPAD_JUMP;
        return 0;
    }
    return 1;
}

i32 Action_UseCurrentSpeed(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                           f32 elapsed) {
    GAMEOBJECT *object;
    char *value;
    i32 snap;
    i32 index;

    snap = 0;
    index = 0;
    if (packet != NULL && packet->owner != NULL && ((APIOBJECT *)packet->owner)->owner != NULL) {
        object = ((APIOBJECT *)packet->owner)->owner;
        if (first_time) {
            object->flags_ef4 |= APIOBJECT_USE_CURRENT_SPEED;
            object->movement_speed_scale = 1.0f;
            for (; index < num_params; index++) {
                if (NuStrICmp(params[index], "FALSE") == 0) {
                    object->flags_ef4 &= ~APIOBJECT_USE_CURRENT_SPEED;
                } else if ((value = NuStrIStr(params[index], "multiplier")) != NULL) {
                    object->movement_speed_scale = AIParamToFloat(processor, value + 11);
                } else if (NuStrICmp(params[index], "snaptospeed") == 0) {
                    snap = 1;
                }
            }
            if ((object->flags_ef4 & APIOBJECT_USE_CURRENT_SPEED) != 0 && (object->portal_flags & 0x10000) == 0) {
                object->portal_flags |= 0x10000;
                if (snap) {
                    ComplexSockPosition(WORLD->sock_sys, &object->position, object->sock_position.sock_index, object->sock_position.segment,
                                        &object->sock_position);
                    ComplexSockAngles(&object->player.sock_angles);
                }
            }
            if (snap) {
                CurrentStart(object, 1, 1);
            }
        }
    }
    return 1;
}

f32 DEFAULT_MOVE_RANGE = 0;

extern "C" i32 Action_SetMaxMovementRange(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                          i32 first_time, f32 elapsed) {
    i32 index;
    i32 range_type;
    f32 range;
    i32 all_non_party;
    GAMEOBJECT *object;
    range = 0.0f;
    all_non_party = 0;
    range_type = AIRANGE_CREATURE;
    if (first_time != 0) {
        for (index = 0; index < count; index++) {
            if (NuStrICmp("Default", params[index]) == 0) {
                range = DEFAULT_MOVE_RANGE;
            } else if (NuStrICmp("All_Non_Party", params[index]) == 0) {
                all_non_party = 1;
            } else if (NuStrICmp("Locator", params[index]) == 0) {
                range_type = AIRANGE_LOCATOR;
            } else {
                range = AIParamToFloat(processor, params[index]);
            }
        }
        if (all_non_party != 0) {
            object = Obj;
            for (index = 0; index < HIGHGAMEOBJECT; index++, object++) {
                if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0 && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) != 0 &&
                    object->creature) {
                    object->ai_packet.movement_target_radius = range;
                    if (range > 0.0f) {
                        object->ai_packet.flags = (object->ai_packet.flags & ~AIPACKET_RANGE_LOCATOR) | AIPACKET_RANGE_CREATURE;
                    } else {
                        object->ai_packet.flags &= ~AIPACKET_RANGE_MASK;
                    }
                }
            }
        } else if (packet != NULL && packet->owner != NULL && ((APIOBJECT *)packet->owner)->owner != NULL) {
            object = ((APIOBJECT *)packet->owner)->owner;
            object->ai_packet.movement_target_radius = range;
            if (range > 0.0f) {
                object->ai_packet.flags = (object->ai_packet.flags & ~AIPACKET_RANGE_MASK) | ((range_type & 3) << AIPACKET_RANGE_SHIFT);
            } else {
                object->ai_packet.flags &= ~AIPACKET_RANGE_MASK;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_SetDefaultMovementRange(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                              i32 first_time, f32 elapsed) {
    i32 index;
    if (first_time != 0) {
        for (index = 0; index < count; index++) {
            DEFAULT_MOVE_RANGE = AIParamToFloat(processor, params[index]);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetGravityHeight(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    f32 minimum = 1000000000.0f;
    f32 maximum = 1000000000.0f;
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *obj = packet->owner->objptr;
    if (flags != 0) {
        obj->flags_ef0 &= ~2;
        obj->hover_height_override = 1000000000.0f;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "reset") == 0) {
                continue;
            }
            char *s = NuStrIStr(args[i], "min=");
            if (s != 0) {
                minimum = AIParamToFloat(process, s + 4);
            } else if ((s = NuStrIStr(args[i], "max=")) != 0) {
                maximum = AIParamToFloat(process, s + 4);
            } else {
                obj->hover_height_override = AIParamToFloat(process, args[i]);
            }
        }
        if (minimum != 1000000000.0 && maximum != 1000000000.0) {
            f32 r = NuRandFloat();
            obj->hover_height_override = (1.0f - r) * minimum + maximum * r;
        }
    }
    return 1;
}

i32 Action_SetScaleOverride(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                            f32 elapsed) {
    GAMEOBJECT *object;
    f32 minimum;
    f32 maximum;
    f32 target;
    f32 time;
    f32 random;
    char *value;
    i32 index;

    minimum = 1000000000.0f;
    maximum = 1000000000.0f;
    time = 0.0f;
    target = 1000000000.0f;
    if (packet == NULL || packet->owner == NULL || ((APIOBJECT *)packet->owner)->owner == NULL) {
        return 1;
    }
    object = ((APIOBJECT *)packet->owner)->owner;
    if (first_time) {
        for (index = 0; index < num_params; index++) {
            if (NuStrICmp(params[index], "reset") == 0) {
                target = 1000000000.0f;
            } else if ((value = NuStrIStr(params[index], "min=")) != NULL) {
                minimum = AIParamToFloat(processor, value + 4);
            } else if ((value = NuStrIStr(params[index], "max=")) != NULL) {
                maximum = AIParamToFloat(processor, value + 4);
            } else if ((value = NuStrIStr(params[index], "time")) != NULL) {
                value += NuStrLen("time") + 1;
                time = AIParamToFloat(processor, value);
            } else {
                target = AIParamToFloat(processor, params[index]);
            }
        }
        if (time != 0.0f) {
            if (minimum != MoveSplineRunSpeedSentinel && maximum != MoveSplineRunSpeedSentinel) {
                random = NuRandFloat();
                target = (1.0f - random) * minimum + random * maximum;
            }
            processor->action_data_4 = time;
            processor->action_data_5 = (target - object->collision_scale_override) / time;
        } else {
            if (minimum != MoveSplineRunSpeedSentinel && maximum != MoveSplineRunSpeedSentinel) {
                random = NuRandFloat();
                object->collision_scale_override = (1.0f - random) * minimum + random * maximum;
            } else {
                object->collision_scale_override = target;
            }
            return 1;
        }
    }
    if (processor->action_data_4 > 0.0f) {
        if (processor->action_data_4 > FRAMETIME) {
            object->collision_scale_override += FRAMETIME * processor->action_data_5;
            processor->action_data_4 -= FRAMETIME;
            return 0;
        }
        object->collision_scale_override += processor->action_data_5 * processor->action_data_4;
        processor->action_data_4 = 0.0f;
        return 1;
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_ApplyGravity(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef0 &= ~APIOBJECT_NO_GRAVITY;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef0 |= APIOBJECT_NO_GRAVITY;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_ConveyorOverride(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef8_word |= APIOBJECT_CONVEYOR_OVERRIDE;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef8_word &= ~APIOBJECT_CONVEYOR_OVERRIDE;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_IgnoreShoveSystem(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef0 |= APIOBJECT_IGNORE_SHOVE_SYSTEM;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef0 &= ~APIOBJECT_IGNORE_SHOVE_SYSTEM;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CannotBeForcedBack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                         f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef0 |= APIOBJECT_CANNOT_BE_FORCED_BACK;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef0 &= ~APIOBJECT_CANNOT_BE_FORCED_BACK;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanTurn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef0 |= APIOBJECT_CAN_TURN;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef0 &= ~APIOBJECT_CAN_TURN;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_NoIdleSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                  f32 param_6) {
    i32 index;
    APIOBJECT *lookup;
    GAMEOBJECT *object;
    i32 enabled = 1;
    char *name;

    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (param_5 != 0) {
        for (index = 0; index < param_4; ++index) {
            name = NuStrIStr(params[index], "character=");
            if (name != NULL) {
                {
                    lookup = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(sys, name + 10) : NULL;
                    object = lookup != NULL ? lookup->owner : NULL;
                }
            } else if (NuStrICmp(params[index], "FALSE") == 0) {
                enabled = 0;
            }
        }
        if (object != NULL) {
            ((AI_ACTION_FLAGS_EF4 *)&object->flags_ef4)->bits.no_idle_speed = enabled;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CannotBeSeen(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef0 |= APIOBJECT_CANNOT_BE_SEEN;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef0 &= ~APIOBJECT_CANNOT_BE_SEEN;
            }
        }
    }
    return 1;
}
