// legogame/gameaiscript_0044ebc0.cpp: ported from saga-pc (tools/mapping/port.py).
#define _CRT_SECURE_NO_DEPRECATE
#include "gameapi/ai/aisys/gameaiscript.h"
#include "gameapi/part.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/creature.h"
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

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_Activate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    i32 set = 0;
    GAMEOBJECT *obj = NULL;
    if (flags == 0) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        obj = packet->owner->objptr;
    }
    for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "character=");
        if (value != NULL) {
            obj = GetNamedGameObjectInl(sys, value + 10);
        } else if ((value = NuStrIStr(args[i], "set=")) != NULL) {
            set = (i32)AIParamToFloat(process, value + 4);
            if (set < 0 || set > 16) {
                set = 0;
            }
        }
    }
    if (set != 0) {
        GAMEOBJECT *o = Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            if ((o->flags_1fc_word & 1) && o->ai_packet.script_processor.creature_set == set) {
                if (o->ai_packet.creature_index == 0xff) {
                    o->flags_1fc_word |= APIOBJECT_FLAG_CHARACTER;
                    if (SetPlayerControlFn != NULL) {
                        SetPlayerControlFn(o);
                    } else {
                        AIScriptSetBaseScriptStateByName(&o->ai_packet.script_processor, "Base");
                    }
                } else {
                    ResetAICreature(o, sys);
                }
                aicreature_sets_alive[set - 1]++;
            }
        }
        return 1;
    }
    if (obj != NULL) {
        if (obj->ai_packet.creature_index == 0xff) {
            obj->flags_1fc_word |= APIOBJECT_FLAG_CHARACTER;
            if (SetPlayerControlFn != NULL) {
                SetPlayerControlFn(obj);
            } else {
                AIScriptSetBaseScriptStateByName(&obj->ai_packet.script_processor, "Base");
            }
        } else {
            ResetAICreature(obj, sys);
        }
        if (obj->ai_packet.script_processor.creature_set != 0 && obj->ai_packet.script_processor.creature_set <= 16) {
            aicreature_sets_alive[obj->ai_packet.script_processor.creature_set - 1]++;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DeActivate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 set = 0;
    if (flags == 0) {
        return 1;
    }
    if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
        obj = packet->owner->objptr;
    }
    for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0) {
            obj = GetNamedGameObjectInl(sys, s + 10);
        } else if ((s = NuStrIStr(args[i], "set=")) != 0) {
            set = (i32)AIParamToFloat(process, s + 4);
            if (set < 0 || set > 16) {
                set = 0;
            }
        }
    }
    if (set != 0) {
        GAMEOBJECT *o = Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            if ((o->flags_1fc_word & 1) != 0 && (o->flags_1fc_word & 0x1000) != 0 && o->ai_packet.script_processor.creature_set == set) {
                DeactivateGameObject(o);
            }
        }
    } else if (obj != 0) {
        DeactivateGameObject(obj);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanDefend(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_CAN_DEFEND;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_CAN_DEFEND;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DontAimAt(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef4 |= APIOBJECT_DONT_AIM_AT;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->flags_ef4 &= ~APIOBJECT_DONT_AIM_AT;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_ImmuneToKillTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                          f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_IMMUNE_TO_KILL_TERRAIN;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_IMMUNE_TO_KILL_TERRAIN;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_ImmuneToBolts(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_IMMUNE_TO_BOLTS;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_IMMUNE_TO_BOLTS;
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

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanUseWeapon(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_CAN_USE_WEAPON;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_CAN_USE_WEAPON;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetBoss(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_BOSS;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_BOSS;
            }
        }
    }
    return 1;
}

// from saga-pc src/legogame/gameaiscript.cpp
extern "C" i32 Action_SetSide(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6) {
    char *value;
    GAMEOBJECT *object;
    i32 side;
    f32 range_squared;
    i32 type_ids[10];
    i32 type_count;
    i32 local_type;
    i32 global_type;
    u32 old_side;
    AICREATURE *creature;
    f32 distance_squared;
    GAMEOBJECT *candidate;
    i32 type_matches;
    NUVEC offset;
    i32 index;
    i32 type_index;

    range_squared = 0.0f;
    distance_squared = 0.0f;
    side = AISIDE_NEUTRAL;
    type_count = 0;
    object = NULL;
    if (param_5 != 0) {
        if (packet != NULL && packet->owner != NULL && (packet->owner->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 &&
            packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }

        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], "neutral") == 0) {
                side = AISIDE_NEUTRAL;
            } else if (NuStrICmp(params[index], "goodie") == 0 || NuStrICmp(params[index], "goody") == 0) {
                side = AISIDE_GOODIE;
            } else if (NuStrICmp(params[index], "baddie") == 0 || NuStrICmp(params[index], "baddy") == 0) {
                side = AISIDE_BADDIE;
            } else if (NuStrICmp(params[index], "goodiebaddie") == 0 || NuStrICmp(params[index], "goodybaddy") == 0) {
                side = AISIDE_GOODIE_BADDIE;
            } else if (NuStrICmp(params[index], "default") == 0) {
                side = AISIDE_DEFAULT;
            } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
                if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                    local_type = LevelCharacterTypeIDFn(value + 5);
                    if (local_type != 0xff) {
                        global_type = LevelCharacterGlobalIDFn(local_type);
                        if (global_type != -1 && type_count < 10) {
                            type_ids[type_count++] = global_type;
                        }
                    }
                }
            } else if ((value = NuStrIStr(params[index], "character=")) != NULL) {
                object = GetNamedGameObject(sys, value + 10);
            } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
                range_squared = AIParamToFloat(processor, value + 6);
                range_squared *= range_squared;
            }
        }

        if (type_count <= 0 && !(range_squared > 0.0f)) {
            if (object != NULL) {
                old_side = object->flags_1f8 & (APIOBJECT_SIDE_BADDIE | APIOBJECT_SIDE_NEUTRAL | APIOBJECT_SIDE_GOODIE_BADDIE);
                object->flags_1f8 &= 0xfffefffau;
                switch (side) {
                    case AISIDE_NEUTRAL:
                        object->flags_1f8 |= APIOBJECT_SIDE_NEUTRAL;
                        break;
                    case AISIDE_BADDIE:
                        object->flags_1f8 |= APIOBJECT_SIDE_BADDIE;
                        break;
                    case AISIDE_GOODIE_BADDIE:
                        object->flags_1f8 |= APIOBJECT_SIDE_GOODIE_BADDIE;
                        break;
                    case AISIDE_DEFAULT:
                        if (object->creature && object->ai_packet.creature_index != AIPACKET_NO_CREATURE) {
                            creature = sys->creatures + object->ai_packet.creature_index;
                            if ((apicharsys->char_data[creature->type].model_flags & 0x200) != 0) {
                                object->flags_1f8 |= APIOBJECT_SIDE_NEUTRAL;
                            } else if ((apicharsys->char_data[creature->type].model_flags & 4) != 0) {
                                object->flags_1f8 |= APIOBJECT_SIDE_BADDIE;
                            }
                        }
                        break;
                }

                object->ai_packet.capabilities &= ~(LEGO_AIPATHCNX_FORBADDIES | LEGO_AIPATHCNX_FORGOODIES);
                if ((object->flags_1f8 & APIOBJECT_SIDE_BADDIE) != 0) {
                    object->ai_packet.capabilities |= LEGO_AIPATHCNX_FORBADDIES;
                } else if ((object->flags_1f8 & APIOBJECT_SIDE_NEUTRAL) == 0) {
                    object->ai_packet.capabilities |= LEGO_AIPATHCNX_FORGOODIES;
                }

                if ((old_side & object->flags_1f8) == 0) {
                    object->ai_packet.opponent = NULL;
                    object->ai_packet.flags &= ~AIPACKET_OPPONENT_IS_A_THREAT;
                    object->alert_target = NULL;
                    object->alert_timer = 0.0f;
                }
            }
        } else {
            for (index = 0; index < HIGHGAMEOBJECT; ++index) {
                candidate = &Obj[index];
                type_matches = 0;
                if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 ||
                    (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 || !candidate->creature) {
                    continue;
                }

                for (type_index = 0; type_index < type_count; ++type_index) {
                    if (candidate->id == type_ids[type_index]) {
                        type_matches = 1;
                    }
                }
                if (range_squared > 0.0f && object != NULL) {
                    NuVecSub(&offset, &object->position, &candidate->position);
                    distance_squared = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
                }
                if ((type_matches == 1 && (distance_squared < range_squared || range_squared == 0.0f)) ||
                    (type_count == 0 && distance_squared < range_squared)) {
                    old_side = candidate->flags_1f8 & (APIOBJECT_SIDE_BADDIE | APIOBJECT_SIDE_NEUTRAL | APIOBJECT_SIDE_GOODIE_BADDIE);
                    candidate->flags_1f8 &= 0xfffefffau;
                    switch (side) {
                        case AISIDE_NEUTRAL:
                            candidate->flags_1f8 |= APIOBJECT_SIDE_NEUTRAL;
                            break;
                        case AISIDE_BADDIE:
                            candidate->flags_1f8 |= APIOBJECT_SIDE_BADDIE;
                            break;
                        case AISIDE_GOODIE_BADDIE:
                            candidate->flags_1f8 |= APIOBJECT_SIDE_GOODIE_BADDIE;
                            break;
                        case AISIDE_DEFAULT:
                            if (candidate->creature && candidate->ai_packet.creature_index != AIPACKET_NO_CREATURE) {
                                creature = sys->creatures + candidate->ai_packet.creature_index;
                                if ((apicharsys->char_data[creature->type].model_flags & 0x200) != 0) {
                                    candidate->flags_1f8 |= APIOBJECT_SIDE_NEUTRAL;
                                } else if ((apicharsys->char_data[creature->type].model_flags & 4) != 0) {
                                    candidate->flags_1f8 |= APIOBJECT_SIDE_BADDIE;
                                }
                            }
                            break;
                    }

                    candidate->ai_packet.capabilities &= ~(LEGO_AIPATHCNX_FORBADDIES | LEGO_AIPATHCNX_FORGOODIES);
                    if ((candidate->flags_1f8 & APIOBJECT_SIDE_BADDIE) != 0) {
                        candidate->ai_packet.capabilities |= LEGO_AIPATHCNX_FORBADDIES;
                    } else if ((candidate->flags_1f8 & APIOBJECT_SIDE_NEUTRAL) == 0) {
                        candidate->ai_packet.capabilities |= LEGO_AIPATHCNX_FORGOODIES;
                    }

                    if ((old_side & candidate->flags_1f8) == 0) {
                        candidate->ai_packet.opponent = NULL;
                        candidate->ai_packet.flags &= ~AIPACKET_OPPONENT_IS_A_THREAT;
                        candidate->alert_target = NULL;
                        candidate->alert_timer = 0.0f;
                    }
                }
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetStateArea(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                   f32 dt) {
    f32 range_sq = 0.0f;
    char *state_name = NULL;
    i32 types[10];
    i32 type_count = 0;
    NUVEC origin;
    GAMEOBJECT *src;
    if (!first_time) {
        return 1;
    }
    {
        for (i32 index = 0; index < param_count; index++) {
            char *value = NuStrIStr(params[index], "range=");
            if (value != NULL) {
                range_sq = AIParamToFloat(process, value + 6);
                range_sq *= range_sq;
            } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
                if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                    i32 local_type = LevelCharacterTypeIDFn(value + 5);
                    if (local_type != 0xff) {
                        i32 global_type = LevelCharacterGlobalIDFn(local_type);
                        if (global_type != -1 && type_count < 10) {
                            types[type_count++] = global_type;
                        }
                    }
                }
            } else if ((value = NuStrIStr(params[index], "State=")) != NULL) {
                state_name = value + 6;
            }
        }
        if (state_name == NULL || (type_count <= 0 && !(range_sq > 0.0f))) {
            process->next_state = AIStateFind(state_name, process->script);
            return 1;
        }
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            src = packet->owner->objptr;
            origin = src->collision_position;
        }
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
            GAMEOBJECT *obj = &Obj[i];
            if (!(obj->flags_1fc_word & 1) || !(obj->flags_1fc_word & 0x1000) || !(obj->flags_1f8 & 0x400)) {
                continue;
            }
            NUVEC diff;
            NuVecSub(&diff, &origin, &obj->position);
            f32 dist = NuVecMagSqr(&diff);
            if (type_count != 0) {
                i32 match = 0;
                for (i32 j = 0; j < type_count; j++) {
                    if (obj->id == types[j]) {
                        match = 1;
                    }
                }
                if (match && (range_sq == 0.0f || dist < range_sq)) {
                    obj->ai->next_state = AIStateFind(state_name, obj->ai->script);
                }
            } else if (range_sq > dist) {
                obj->ai->next_state = AIStateFind(state_name, obj->ai->script);
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_UpdateSockPos(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_UPDATE_SOCK_POS;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_UPDATE_SOCK_POS;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_Kill(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = NULL;
    GAMEOBJECT *excluded = NULL;
    GAMEOBJECT *takeover = NULL;
    i32 respawn = 0;
    i32 respawn_at_origin = 0;
    i32 all_ai = 0;
    i32 explosion = 0;
    i32 debris = 0;
    i32 parts_on = 0;
    i32 creature_set = 0;
    i32 check_if_dead = 0;
    AIAREA *area = NULL;
    if (flags != 0) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *value = NuStrIStr(args[i], "character");
            if (value != NULL) {
                obj = GetNamedGameObjectInl(sys, value + 10);
            } else if (NuStrIStr(args[i], "opponent") != NULL) {
                if (packet->opponent != NULL) {
                    obj = packet->opponent->owner;
                }
            } else if (NuStrIStr(args[i], "lastTakeOverObject") != NULL) {
                if (obj != NULL) {
                    takeover = obj->player.takeover_owner;
                }
            } else if (NuStrICmp(args[i], "respawn") == 0) {
                respawn = 1;
            } else if (NuStrICmp(args[i], "respawn_at_origin") == 0) {
                respawn = 1;
                respawn_at_origin = 1;
            } else if ((value = NuStrIStr(args[i], "all_ai_except")) != NULL) {
                excluded = GetNamedGameObject(sys, value + 14);
                all_ai = 1;
            } else if (NuStrICmp(args[i], "all_ai") == 0) {
                all_ai = 1;
            } else if (NuStrICmp(args[i], "check_if_dead") == 0) {
                check_if_dead = 1;
            } else if (NuStrICmp(args[i], "debris") == 0) {
                debris = 1;
            } else if (NuStrICmp(args[i], "parts_on") == 0) {
                parts_on = 1;
            } else if (NuStrICmp(args[i], "explosion") == 0) {
                explosion = GizmoBlowupTypeGetIndexFromName(WORLD, value + 10);
            } else if ((value = NuStrIStr(args[i], "set=")) != NULL) {
                creature_set = (i32)AIParamToFloat(process, value + 4);
                if (creature_set < 0 || creature_set > 16) {
                    creature_set = 0;
                }
            } else if ((value = NuStrIStr(args[i], "area=")) != NULL) {
                area = AISysFindArea(WORLD->ai_sys, value + 5);
            }
        }
        if (all_ai) {
            GAMEOBJECT *candidate = Obj;
            for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
                if ((candidate->flags_1fc_word & 1) && (candidate->flags_1fc_word & 0x1000) && (candidate->flags_1f8 & 0x400) &&
                    candidate != excluded && (!check_if_dead || (candidate->dead == 0 && candidate->invulnerable_timer <= 0.0f))) {
                    candidate->respawnable = respawn;
                    candidate->respawn_at_origin = respawn_at_origin;
                    if (parts_on) {
                        KillParts(candidate, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
                    }
                    if (debris) {
                        KillGameObject(candidate, 2, 0);
                    } else {
                        KillGameObject(candidate, 4, 0);
                    }
                }
            }
        } else if (takeover != NULL) {
            if (takeover->player.takeover_source != NULL) {
                takeover->player.takeover_source->player.takeover_owner = NULL;
                ReleaseTakeOver(takeover, 0);
            }
            if (parts_on) {
                KillParts(takeover, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
            }
            if (explosion) {
                GizmoBlowUpTypeBlowUp(WORLD, explosion, &takeover->collision_position);
            }
            KillGameObject(takeover, 5, 0);
        } else if (creature_set != 0) {
            GAMEOBJECT *candidate = Obj;
            for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
                if ((candidate->flags_1fc_word & 1) && (candidate->flags_1fc_word & 0x1000) &&
                    ((AISCRIPTPROCESS *)&candidate->ai_packet)->creature_set == creature_set &&
                    (!check_if_dead || (candidate->dead == 0 && candidate->invulnerable_timer <= 0.0f))) {
                    candidate->respawnable = respawn;
                    candidate->respawn_at_origin = respawn_at_origin;
                    if (parts_on) {
                        KillParts(candidate, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
                    }
                    if (debris) {
                        KillGameObject(candidate, 2, 0);
                    } else {
                        KillGameObject(candidate, 4, 0);
                    }
                }
            }
        } else if (area != NULL) {
            GAMEOBJECT *candidate = Obj;
            for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
                if (candidate != NULL && (candidate->flags_1fc_word & 1) && (candidate->flags_1fc_word & 0x1000) &&
                    (candidate->ai_area_bits & ((u64)1 << (area - area->system->areas))) &&
                    (!check_if_dead || (candidate->dead == 0 && candidate->invulnerable_timer <= 0.0f))) {
                    candidate->respawnable = respawn;
                    candidate->respawn_at_origin = respawn_at_origin;
                    if (parts_on) {
                        KillParts(candidate, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
                    }
                    if (!debris) {
                        KillGameObject(candidate, 4, 0);
                    } else {
                        KillGameObject(candidate, 2, 0);
                    }
                }
            }
        } else if (obj != NULL && (!check_if_dead || (obj->dead == 0 && obj->invulnerable_timer <= 0.0f))) {
            obj->respawnable = respawn;
            obj->respawn_at_origin = respawn_at_origin;
            if (parts_on) {
                KillParts(obj, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
            }
            if (!debris) {
                KillGameObject(obj, 4, 0);
            } else {
                KillGameObject(obj, 2, 0);
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_Explode(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet != NULL && packet->owner != NULL) {
        Detonate(&packet->owner->position, 0, 0.75f);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetScriptState(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    i32 set = 0;
    char *state_name = 0;
    APIOBJECT *target = 0;
    AISTATE *state;
    char *s;
    i32 i;
    if (flags) {
        if (packet && packet->owner) {
            target = (APIOBJECT *)packet->owner;
        }
        for (i = 0; i < argc; i++) {
            if ((s = NuStrIStr(args[i], "character="))) {
                if (GetNamedGameObjectCallback) {
                    target = GetNamedGameObjectCallback(sys, s + 10);
                }
            } else if ((s = NuStrIStr(args[i], "set="))) {
                set = (i32)AIParamToFloat(process, s + 4);
                if (set < 0 || set > 16) {
                    set = 0;
                }
            } else if ((s = NuStrIStr(args[i], "state="))) {
                state_name = s + 6;
            }
        }
        if (state_name != 0) {
            if (set != 0) {
                GAMEOBJECT *object = Obj;
                for (i = 0; i < HIGHGAMEOBJECT; i++, object++) {
                    APIOBJECT *obj = (APIOBJECT *)object;
                    if ((object->flags_1fc_word & 1) && (object->flags_1fc_word & 0x1000) &&
                        object->ai_packet.script_processor.creature_set == set) {
                        state = AIStateFind(state_name, obj->ai->base_script);
                        if (state != 0) {
                            obj->ai->active_ref_count = 0;
                            AIScriptProcessorInit(sys, obj->ai, &obj->ai->script_processor, 0, 0, 0, 0, obj->ai->base_script, state);
                        }
                    }
                }
            } else if (target && target->ai && target->ai->base_script) {
                state = AIStateFind(state_name, target->ai->base_script);
                if (state != 0) {
                    target->ai->active_ref_count = 0;
                    AIScriptProcessorInit(sys, target->ai, &target->ai->script_processor, 0, 0, 0, 0, target->ai->base_script, state);
                }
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

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetDontMove(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp("FALSE", args[i]) == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->dont_move = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DontTargetOthersOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                               f32 time) {
    i32 on = 1;
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *obj = packet->owner->objptr;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp("FALSE", args[i]) == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->dont_target_others_opponent = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DontSetStoppedFlag(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                         f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp("FALSE", args[0]) == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->dont_set_stopped = on;
        }
    }
    return 1;
}
